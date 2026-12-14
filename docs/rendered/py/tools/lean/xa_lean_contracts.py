# [Alien pure view (python) | 138 fns, 0 structs | 0 effectful]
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
def al_list_head_or(xs, d):  # head of list or default when empty
    if xs is None: return d
    if not isinstance(xs, (list, tuple)): raise TypeError("list-head-or: expected list")
    return d if len(xs) == 0 else xs[0]
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Runtime `equal` compares maps order-insensitively and floats numerically, but Lean's derived structural `=` does not.
# A typed `equal` may therefore be emitted as `=` only when the compared kind contains no AVal / float / generic
# payload (those compare through aEqual/aValEq in the untyped path instead).
# Checks whether a type expression contains no `AVal`, float, or generic payload so Lean `=` matches runtime `equal`.
def xal_type_avalfree_p_with(ty, tpset, smap, dmap, depth):
    if (depth <= 0):
        return None
    elif (ty is None):
        return None
    elif symbolp(ty):
        if ((not (tpset is None)) and (not (member(ty, tpset) is None))):
            return None
        else:
            s = xal_unbang_type_str(ty)
            if (al_equal(s, "i64") or
                al_equal(s, "int") or
                al_equal(s, "integer") or
                al_equal(s, "fixnum") or
                al_equal(s, "bool") or
                al_equal(s, "str") or
                al_equal(s, "string") or
                al_equal(s, "i64-vec") or
                al_equal(s, "i32-vec") or
                al_equal(s, "u8-vec")):
                return True
            elif ((not (smap is None)) and
                (ty in smap) and
                al_truthy(al_at(smap.get(ty), 3)) and
                (al_at(smap.get(ty), 4) is None)):
                return xal_all_avalfree_p_with(al_at(smap.get(ty), 2), None, smap, dmap, al_wrap((depth - 1)))
            elif ((not (dmap is None)) and (ty in dmap) and (al_at(dmap.get(ty), 2) is None)):
                return xal_data_avalfree_p_with(al_at(dmap.get(ty), 1), None, smap, dmap, al_wrap((depth - 1)))
            else:
                return None
    elif (pairp(ty) and al_truthy(xal_proper_list_p(ty)) and symbolp(head(ty))):
        hd = head(ty)
        targs = tail(ty)
        tlen = xal_proper_list_len(tail(ty))
        hs = xal_unbang_type_str(head(ty))
        if (al_equal(string_downcase(str(hd)), "list") and al_num_eq(tlen, 1)):
            return xal_type_avalfree_p_with(head(targs), tpset, smap, dmap, al_wrap((depth - 1)))
        elif (((al_equal(hs, "vec") or al_equal(hs, "pvec") or al_equal(hs, "?") or al_equal(hs, "pid")) and
                al_num_eq(tlen, 1)) or
            ((al_equal(hs, "map") or al_equal(hs, "pair")) and al_num_eq(tlen, 2)) or
            ((al_equal(hs, "tuple") or al_equal(hs, "values")) and (tlen >= 1)) or
            (al_equal(hs, "or") and (tlen >= 2))):
            return None
        elif ((not (smap is None)) and
            (hd in smap) and
            al_truthy(al_at(smap.get(hd), 3)) and
            al_num_eq(tlen, xal_proper_list_len(al_at(smap.get(hd), 4)))):
            return (
                xal_all_avalfree_p_with(targs, tpset, smap, dmap, al_wrap((depth - 1)))
                if al_truthy(xal_all_avalfree_p_with(al_at(smap.get(hd), 2), al_at(smap.get(hd), 4), smap, dmap, al_wrap((depth - 1))))
                else None
            )
        elif ((not (dmap is None)) and
            (hd in dmap) and
            al_num_eq(tlen, xal_proper_list_len(al_at(dmap.get(hd), 2)))):
            return (
                xal_all_avalfree_p_with(targs, tpset, smap, dmap, al_wrap((depth - 1)))
                if al_truthy(xal_data_avalfree_p_with(al_at(dmap.get(hd), 1), al_at(dmap.get(hd), 2), smap, dmap, al_wrap((depth - 1))))
                else None
            )
        else:
            return None
    else:
        return None

# Verifies `AVal`/float-freedom across all field types of a struct or variant.
def xal_all_avalfree_p_with(ftypes, tpset, smap, dmap, depth):
    if (ftypes is None):
        return True
    elif al_truthy(xal_type_avalfree_p_with(head(ftypes), tpset, smap, dmap, depth)):
        return xal_all_avalfree_p_with(tail(ftypes), tpset, smap, dmap, depth)
    else:
        return None

# Verifies `AVal`/float-freedom across all variants of a `data` declaration.
def xal_data_avalfree_p_with(vs, tpset, smap, dmap, depth):
    if (vs is None):
        return True
    elif al_truthy(xal_all_avalfree_p_with(al_at(head(vs), 2), tpset, smap, dmap, depth)):
        return xal_data_avalfree_p_with(tail(vs), tpset, smap, dmap, depth)
    else:
        return None

# Checks that every instantiated type-argument kind in a list is free of `AVal` and floats.
def xal_kind_list_avalfree_p(ks, smap, dmap):
    if (ks is None):
        return True
    elif al_truthy(xal_kind_avalfree_p(head(ks), smap, dmap)):
        return xal_kind_list_avalfree_p(tail(ks), smap, dmap)
    else:
        return None

# Determines whether an internal type kind is free of `AVal`/float payloads for sound Lean `=` lowering.
def xal_kind_avalfree_p(k, smap, dmap):
    if (al_eq(k, sym("int")) or
        al_eq(k, sym("bool")) or
        al_eq(k, sym("str")) or
        al_eq(k, sym("i64vec")) or
        al_eq(k, sym("i32vec")) or
        al_eq(k, sym("u8vec"))):
        return True
    elif al_truthy(xal_list_kind_p(k)):
        return xal_kind_avalfree_p(head(tail(k)), smap, dmap)
    elif (pairp(k) and al_eq(head(k), sym("struct"))):
        sn = head(tail(k))
        targs = xal_kind_targs(k)
        if ((not (smap is None)) and (sn in smap)):
            return (
                xal_kind_list_avalfree_p(targs, smap, dmap)
                if al_truthy(xal_all_avalfree_p_with(al_at(smap.get(sn), 2), al_at(smap.get(sn), 4), smap, dmap, 16))
                else None
            )
        else:
            return None
    elif (pairp(k) and al_eq(head(k), sym("data"))):
        tn = head(tail(k))
        targs = xal_kind_targs(k)
        if ((not (dmap is None)) and (tn in dmap)):
            return (
                xal_kind_list_avalfree_p(targs, smap, dmap)
                if al_truthy(xal_data_avalfree_p_with(al_at(dmap.get(tn), 1), al_at(dmap.get(tn), 2), smap, dmap, 16))
                else None
            )
        else:
            return None
    else:
        return None

# Checks whether `eq`, `equal` or a numeric comparison is faithfully modelled by Lean's relation on a kind; `equal`
# on lists/structs/ADTs is excluded (unchecked elements and payloads can make it non-reflexive, V-01/V-05), except a
# newtype over an `i64`, `str` or `bool` base (`xal-t21a-nt-cmp-kind-p`).
def xal_comparison_kind_p(op, kind, tenv):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("eq")):
        return al_eq(kind, sym("bool"))
    elif al_equal(__xar_case_k, sym("equal")):
        return al_or(
            (
                (
                    xal_kind_avalfree_p(kind, xal_tenv_smap(tenv), xal_tenv_dmap(tenv))
                    if al_truthy(xal_kind_decidable_eq_p(kind, xal_tenv_smap(tenv), xal_tenv_dmap(tenv)))
                    else None
                )
                if (al_eq(kind, sym("int")) or
                    al_eq(kind, sym("str")) or
                    al_eq(kind, sym("bool")) or
                    al_eq(kind, sym("i64vec")) or
                    al_eq(kind, sym("i32vec")) or
                    al_eq(kind, sym("u8vec")))
                else None
            ),
            lambda: xal_t21a_nt_cmp_kind_p(sym("equal"), kind, tenv)
        )
    else:
        return al_eq(kind, sym("int"))

# Maps Alien comparison and equality operators to Lean `Prop` relation symbols (`≤`, `<`, `≥`, `>`, `=`).
def xal_contract_cmp_prop_op(op):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("<=")):
        return "≤"
    elif al_equal(__xar_case_k, sym("fx<=")):
        return "≤"
    elif al_equal(__xar_case_k, sym("<")):
        return "<"
    elif al_equal(__xar_case_k, sym("fx<")):
        return "<"
    elif al_equal(__xar_case_k, sym(">=")):
        return "≥"
    elif al_equal(__xar_case_k, sym("fx>=")):
        return "≥"
    elif al_equal(__xar_case_k, sym(">")):
        return ">"
    elif al_equal(__xar_case_k, sym("fx>")):
        return ">"
    elif al_equal(__xar_case_k, sym("=")):
        return "="
    elif al_equal(__xar_case_k, sym("fx=")):
        return "="
    elif al_equal(__xar_case_k, sym("eq")):
        return "="
    elif al_equal(__xar_case_k, sym("equal")):
        return "="
    else:
        return None

# Translates a list of contract subterms, optionally checking each against an expected kind.
def xal_contract_term_list(args, vt, tsigs, tenv, expected_k, acc):
    if (args is None):
        return cons(True, reverse(acc))
    else:
        r = xal_contract_term(head(args), vt, tsigs, tenv, expected_k)
        if ((r is None) or ((not (expected_k is None)) and (not al_equal(head(r), expected_k)))):
            return cons(None, None)
        else:
            return xal_contract_term_list(tail(args), vt, tsigs, tenv, expected_k, cons(tail(r), acc))

# Translates int-operator operands inside a contract (same admissibility as xal-int-args-typed).
def xal_int_args_contract(args, vt, tsigs, tenv, ks, ss):
    if (args is None):
        return cons(True, cons(reverse(ks), reverse(ss)))
    else:
        r = xal_contract_term(head(args), vt, tsigs, tenv, sym("int"))
        if ((r is None) or (not (al_eq(head(r), sym("int")) or al_truthy(xal_utd_int_p(head(r)))))):
            return cons(None, None)
        else:
            return xal_int_args_contract(tail(args), vt, tsigs, tenv, cons(head(r), ks), cons(tail(r), ss))

# Translates function call arguments inside a contract against a typed callee's parameter kinds.
def xal_contract_call_args(args, param_kinds, vt, tsigs, tenv, acc):
    if ((args is None) and (param_kinds is None)):
        return cons(True, reverse(acc))
    elif ((args is None) or (param_kinds is None)):
        return cons(None, None)
    else:
        storage = head(param_kinds)
        base = xal_t14_value_kind(storage)
        r = xal_contract_term(head(args), vt, tsigs, tenv, base)
        if ((r is None) or (not al_truthy(xal_kind_boundary_ok_p(head(r), base, True)))):
            return cons(None, None)
        else:
            return xal_contract_call_args(tail(args), tail(param_kinds), vt, tsigs, tenv, cons(xal_t14_pack(storage, tail(r)), acc))

# Translates `let`/`let*` bindings inside contracts, handling shadowing of the special `result` postcondition symbol.
def xal_contract_let_binds_in(binds, vt, tsigs, tenv, seq_p, bound_set, pnames, vstrs, vt_cur):
    if (binds is None):
        return cons(True, [reverse(pnames), reverse(vstrs), vt_cur])
    else:
        b = head(binds)
        lp = (xal_let_lhs_parts(head(b)) if (pairp(b) and al_num_eq(xal_proper_list_len(b), 2)) else None)
        if (not (lp is None)):
            vsym = al_at(lp, 0)
            has_ty = al_at(lp, 1)
            vty = al_at(lp, 2)
            ek = (None if (has_ty is None) else xal_type_kind(vty, xal_tenv_smap(tenv), xal_tenv_dmap(tenv)))
            if (al_truthy(has_ty) and (ek is None)):
                return cons(None, None)
            else:
                ev_vt = (vt_cur if al_truthy(seq_p) else vt)
                r = xal_contract_term(head(tail(b)), ev_vt, tsigs, tenv, ek)
                if ((r is None) or ((not (ek is None)) and (not al_equal(head(r), ek)))):
                    return cons(None, None)
                else:
                    vt1 = xal_vt_put_var(vt_cur, vsym, head(r))
                    vt1f = (
                        xal_vt_mark_fix(vt1, vsym)
                        if (al_truthy(xaln_tag_p(r, sym("int"))) and al_truthy(xal_fix61_expr_p(head(tail(b)), ev_vt)))
                        else vt1
                    )
                    vt1v = xal_vt_bind_i64vec_info_in(vt1f, vsym, head(tail(b)), ev_vt, bound_set)
                    vt2 = (map_put(vt1v, 8, xal_lean_var(vsym)) if al_eq(vsym, sym("result")) else vt1v)
                    return xal_contract_let_binds_in(tail(binds), vt, tsigs, tenv, seq_p, bound_set, cons(xal_lean_var(vsym), pnames), cons(tail(r), vstrs), vt2)
        else:
            return cons(None, None)

# Evaluates a non-empty sequence of pure contract body expressions, returning the final term and discarding prefixes.
def xal_contract_progn_term(exprs, vt, tsigs, tenv, expected_k):
    if (exprs is None):
        return None
    elif (tail(exprs) is None):
        return xal_contract_term(head(exprs), vt, tsigs, tenv, expected_k)
    else:
        r0 = xal_contract_term(head(exprs), vt, tsigs, tenv, None)
        if (r0 is None):
            return None
        else:
            rr = xal_contract_progn_term(tail(exprs), vt, tsigs, tenv, expected_k)
            if (rr is None):
                return None
            else:
                return cons(head(rr), ("(let _ := " + tail(r0) + "; " + tail(rr) + ")"))

# Evaluates a non-empty sequence of pure contract body expressions, returning the final Prop and discarding prefixes.
def xal_contract_progn_prop(exprs, vt, tsigs, tenv):
    if (exprs is None):
        return None
    elif (tail(exprs) is None):
        return xal_contract_prop(head(exprs), vt, tsigs, tenv)
    else:
        r0 = xal_contract_term(head(exprs), vt, tsigs, tenv, None)
        if (r0 is None):
            return None
        else:
            pr = xal_contract_progn_prop(tail(exprs), vt, tsigs, tenv)
            if (pr is None):
                return None
            else:
                return ("(let _ := " + tail(r0) + "; " + pr + ")")

# Wrapper around `xal-contract-let-binds-in` collecting the bound-variable set for parallel `let` blocks.
def xal_contract_let_binds(binds, vt, tsigs, tenv, seq_p, pnames, vstrs, vt_cur):
    bound_set = (None if al_truthy(seq_p) else xal_collect_let_bound_set(binds, {}))
    return xal_contract_let_binds_in(binds, vt, tsigs, tenv, seq_p, bound_set, pnames, vstrs, vt_cur)

# Resolves a variable name in contract context, mapping `result` to the theorem's `_xa_result` binding unless shadowed.
def xal_contract_var(sym_2, vt):
    result_name = vt.get(8)
    if (al_eq(sym_2, sym("result")) and (not (result_name is None))):
        return result_name
    else:
        return xal_lean_var(sym_2)

# Translates a contract's f32 input using the same direct integer rounding as the runtime model.
def xal_contract_as_float(expr, vt, tsigs, tenv):
    r = xal_contract_term(expr, vt, tsigs, tenv, sym("float"))
    if (r is None):
        return None
    elif al_truthy(xaln_tag_p(r, sym("float"))):
        return tail(r)
    elif al_truthy(xaln_tag_p(r, sym("int"))):
        return ("(aIntToF32Float " + tail(r) + ")")
    else:
        return None

# Translates literal float-vector element terms inside contracts, rounding each with `aF32Cast`.
def xal_contract_float_list(xs, vt, tsigs, tenv, acc):
    if (xs is None):
        return cons(True, reverse(acc))
    else:
        s = xal_contract_as_float(head(xs), vt, tsigs, tenv)
        if (s is None):
            return cons(None, None)
        else:
            return xal_contract_float_list(tail(xs), vt, tsigs, tenv, cons(("(aF32Cast " + s + ")"), acc))

# Translates literal `i32`/`u8` vector element terms inside contracts with optional width wrapping.
def xal_contract_int_list(xs, vt, tsigs, tenv, wrap_fn, acc):
    if (xs is None):
        return cons(True, reverse(acc))
    else:
        r = xal_contract_term(head(xs), vt, tsigs, tenv, sym("int"))
        if ((r is None) or (not al_truthy(xaln_tag_p(r, sym("int"))))):
            return cons(None, None)
        else:
            return xal_contract_int_list(tail(xs), vt, tsigs, tenv, wrap_fn, cons((tail(r) if (wrap_fn is None) else ("(" + wrap_fn + " " + tail(r) + ")")), acc))

# Translates an Alien expression inside a contract (`requires`/`ensures`/`decreases`) and taints untrusted bools.
def xal_contract_term(expr, vt, tsigs, tenv, expected_k):
    ek = xal_strip_utd(expected_k)
    return xal_opt_coerce_res(
        xal_taint_result(expr, tsigs, xal_contract_term_core(expr, vt, tsigs, tenv, ek)),
        ek
    )

# Verify argument kinds and emit the selected ADT constructor.
# local
def xal_contract_term_adt(hd, args, len_2, vt, tsigs, tenv, expected_k, vmap, smap, dmap):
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
                (astrs(xal_contract_call_args(args, fkinds, vt, tsigs, tenv, None)))(),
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
                    (astrs(xal_contract_call_args(args, fkinds, vt, tsigs, tenv, None)))(),
                    (
                        lambda app:
                            cons(expected_k, ("(" + app + " : " + xal_kind_lean_type(expected_k) + ")"))
                    )((cname if (astrs is None) else (cname + " " + xal_join(astrs, " "))))
                )
        else:
            ir = xal_contract_infer_ctor_args(args, ftypes, tps, {}, vt, tsigs, tenv, None)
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
def xal_contract_term_struct(hd, args, len_2, vt, tsigs, tenv, expected_k, sop, smap, dmap):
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
                    (astrs(xal_contract_call_args(args, fkinds, vt, tsigs, tenv, None)))(),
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
                        (astrs(xal_contract_call_args(args, fkinds, vt, tsigs, tenv, None)))(),
                        (
                            lambda app:
                                cons(expected_k, ("(" + app + " : " + xal_kind_lean_type(expected_k) + ")"))
                        )((mkname if (astrs is None) else (mkname + " " + xal_join(astrs, " "))))
                    )
            else:
                ir = xal_contract_infer_ctor_args(args, ftypes, tps, {}, vt, tsigs, tenv, None)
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
        r0 = xal_contract_term(head(args), vt, tsigs, tenv, None)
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
        r0 = xal_contract_term(nth(0, args), vt, tsigs, tenv, None)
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
                r1 = xal_contract_term(nth(1, args), vt, tsigs, tenv, fk)
                if ((not (r1 is None)) and al_truthy(xal_kind_boundary_ok_p(head(r1), fk, True))):
                    return cons(
                        xal_strip_utd(head(r0)),
                        ("{ " + tail(r0) + " with " + xal_lean_ident(al_at(opinfo, 2)) + " := " + tail(r1) + " }")
                    )
                else:
                    return None
    else:
        return None

# Check i64-vector operations against index, length, and element facts in contracts.
# local
def xal_contract_term_i64_vectors(hd, args, len_2, vt, tsigs, tenv, expected_k, vmap, sop, smap, dmap):
    if al_truthy(xal_t21c_vecx_op_p(hd)):
        return xal_t21c_typed_expr(hd, args, len_2, vt, tsigs, tenv, True)
    elif (al_eq(hd, sym("i64-vec-len")) and al_num_eq(len_2, 1)):
        r = xal_contract_term(head(args), vt, tsigs, tenv, sym("i64vec"))
        if ((not (r is None)) and al_truthy(xaln_tag_p(r, sym("i64vec")))):
            return cons(sym("int"), ("(aI64VecLenTyped " + tail(r) + ")"))
        else:
            return None
    elif (al_eq(hd, sym("i64-vec-make")) and al_num_eq(len_2, 2)):
        if (not al_truthy(xal_i64vec_safe_p(sym("i64-vec-make"), args, vt))):
            return None
        else:
            r0 = xal_contract_term(nth(0, args), vt, tsigs, tenv, sym("int"))
            r1 = xal_contract_term(nth(1, args), vt, tsigs, tenv, sym("int"))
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
            r0 = xal_contract_term(nth(0, args), vt, tsigs, tenv, sym("i64vec"))
            r1 = xal_contract_term(nth(1, args), vt, tsigs, tenv, sym("int"))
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
            r0 = xal_contract_term(nth(0, args), vt, tsigs, tenv, sym("i64vec"))
            r1 = xal_contract_term(nth(1, args), vt, tsigs, tenv, sym("int"))
            r2 = xal_contract_term(nth(2, args), vt, tsigs, tenv, sym("int"))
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
        r = xal_contract_term(head(args), vt, tsigs, tenv, sym("i64vec"))
        if ((not (r is None)) and al_truthy(xaln_tag_p(r, sym("i64vec")))):
            return cons(sym("int"), ("(aSumInts " + tail(r) + ")"))
        else:
            return None
    else:
        return xal_contract_term_f32_vectors(hd, args, len_2, vt, tsigs, tenv, expected_k, vmap, sop, smap, dmap)

# Check f32-vector construction and typed lane operations in contracts.
# local
def xal_contract_term_f32_vectors(hd, args, len_2, vt, tsigs, tenv, expected_k, vmap, sop, smap, dmap):
    if (al_eq(hd, sym("f32-vec-len")) and al_num_eq(len_2, 1)):
        r = xal_contract_term(head(args), vt, tsigs, tenv, sym("f32vec"))
        if ((not (r is None)) and al_truthy(xaln_tag_p(r, sym("f32vec")))):
            return cons(sym("int"), ("(aF32VecLenTyped " + tail(r) + ")"))
        else:
            return None
    elif (al_eq(hd, sym("f32-vec-make")) and al_num_eq(len_2, 2)):
        if (not al_truthy(xal_vec_safe_p(sym("f32-vec-make"), args, vt))):
            return None
        else:
            r0 = xal_contract_term(nth(0, args), vt, tsigs, tenv, sym("int"))
            s1 = xal_contract_as_float(nth(1, args), vt, tsigs, tenv)
            if ((not (r0 is None)) and al_truthy(xaln_tag_p(r0, sym("int"))) and (not (s1 is None))):
                return cons(sym("f32vec"), ("(aF32VecMakeTyped " + tail(r0) + " " + s1 + ")"))
            else:
                return None
    elif (al_eq(hd, sym("f32-vec-from-list")) and al_num_eq(len_2, 1)):
        if (not al_truthy(xal_vec_safe_p(sym("f32-vec-from-list"), args, vt))):
            return None
        else:
            return xal_let_ok_nil(
                lr(xal_literal_list_elems(head(args)))(fr(xal_contract_float_list(lr, vt, tsigs, tenv, None))),
                cons(sym("f32vec"), ("[" + xal_join(fr, ", ") + "]"))
            )
    elif (al_eq(hd, sym("f32-vec-ref")) and al_num_eq(len_2, 2)):
        if (not al_truthy(xal_vec_safe_p(sym("f32-vec-ref"), args, vt))):
            return None
        else:
            return xaln_emit_binop(
                xal_contract_term(nth(0, args), vt, tsigs, tenv, sym("f32vec")),
                xal_contract_term(nth(1, args), vt, tsigs, tenv, sym("int")),
                sym("f32vec"),
                sym("int"),
                sym("float"),
                "(aF32VecRefTyped "
            )
    elif (al_eq(hd, sym("f32-vec-set")) and al_num_eq(len_2, 3)):
        if (not al_truthy(xal_vec_safe_p(sym("f32-vec-set"), args, vt))):
            return None
        else:
            r0 = xal_contract_term(nth(0, args), vt, tsigs, tenv, sym("f32vec"))
            r1 = xal_contract_term(nth(1, args), vt, tsigs, tenv, sym("int"))
            s2 = xal_contract_as_float(nth(2, args), vt, tsigs, tenv)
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
                xal_contract_term(nth(0, args), vt, tsigs, tenv, sym("f32vec")),
                xal_contract_term(nth(1, args), vt, tsigs, tenv, sym("f32vec")),
                sym("f32vec"),
                sym("f32vec"),
                sym("f32vec"),
                "(aF32VecAddTyped "
            )
    elif (al_eq(hd, sym("f32-vec-scale")) and al_num_eq(len_2, 2)):
        if (not al_truthy(xal_vec_safe_p(sym("f32-vec-scale"), args, vt))):
            return None
        else:
            r0 = xal_contract_term(nth(0, args), vt, tsigs, tenv, sym("f32vec"))
            s1 = xal_contract_as_float(nth(1, args), vt, tsigs, tenv)
            if ((not (r0 is None)) and al_truthy(xaln_tag_p(r0, sym("f32vec"))) and (not (s1 is None))):
                return cons(sym("f32vec"), ("(aF32VecScaleTyped " + tail(r0) + " " + s1 + ")"))
            else:
                return None
    elif (al_eq(hd, sym("f32-vec-dot")) and al_num_eq(len_2, 2)):
        if (not al_truthy(xal_vec_safe_p(sym("f32-vec-dot"), args, vt))):
            return None
        else:
            return xaln_emit_binop(
                xal_contract_term(nth(0, args), vt, tsigs, tenv, sym("f32vec")),
                xal_contract_term(nth(1, args), vt, tsigs, tenv, sym("f32vec")),
                sym("f32vec"),
                sym("f32vec"),
                sym("float"),
                "(aF32VecDotTyped "
            )
    elif (al_eq(hd, sym("f32-vec-sum")) and al_num_eq(len_2, 1)):
        r = xal_contract_term(head(args), vt, tsigs, tenv, sym("f32vec"))
        if ((not (r is None)) and al_truthy(xaln_tag_p(r, sym("f32vec")))):
            return cons(sym("float"), ("(aF32VecSumTyped " + tail(r) + ")"))
        else:
            return None
    else:
        return xal_contract_term_i32_vectors(hd, args, len_2, vt, tsigs, tenv, expected_k, vmap, sop, smap, dmap)

# Check signed narrow-vector operations in the contract model.
# local
def xal_contract_term_i32_vectors(hd, args, len_2, vt, tsigs, tenv, expected_k, vmap, sop, smap, dmap):
    if (al_eq(hd, sym("i32-vec-len")) and al_num_eq(len_2, 1)):
        r = xal_contract_term(head(args), vt, tsigs, tenv, sym("i32vec"))
        if ((not (r is None)) and al_truthy(xaln_tag_p(r, sym("i32vec")))):
            return cons(sym("int"), ("(aI32VecLenTyped " + tail(r) + ")"))
        else:
            return None
    elif (al_eq(hd, sym("i32-vec-make")) and al_num_eq(len_2, 2)):
        if (not al_truthy(xal_vec_safe_p(sym("i32-vec-make"), args, vt))):
            return None
        else:
            return xaln_emit_binop(
                xal_contract_term(nth(0, args), vt, tsigs, tenv, sym("int")),
                xal_contract_term(nth(1, args), vt, tsigs, tenv, sym("int")),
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
                lr(xal_literal_list_elems(head(args)))(ir(xal_contract_int_list(lr, vt, tsigs, tenv, "aI32Wrap", None))),
                cons(sym("i32vec"), ("[" + xal_join(ir, ", ") + "]"))
            )
    elif (al_eq(hd, sym("i32-vec-ref")) and al_num_eq(len_2, 2)):
        if (not al_truthy(xal_vec_safe_p(sym("i32-vec-ref"), args, vt))):
            return None
        else:
            return xaln_emit_binop(
                xal_contract_term(nth(0, args), vt, tsigs, tenv, sym("i32vec")),
                xal_contract_term(nth(1, args), vt, tsigs, tenv, sym("int")),
                sym("i32vec"),
                sym("int"),
                sym("int"),
                "(aI32VecRefTyped "
            )
    elif (al_eq(hd, sym("i32-vec-set")) and al_num_eq(len_2, 3)):
        if (not al_truthy(xal_vec_safe_p(sym("i32-vec-set"), args, vt))):
            return None
        else:
            r0 = xal_contract_term(nth(0, args), vt, tsigs, tenv, sym("i32vec"))
            r1 = xal_contract_term(nth(1, args), vt, tsigs, tenv, sym("int"))
            r2 = xal_contract_term(nth(2, args), vt, tsigs, tenv, sym("int"))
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
                xal_contract_term(nth(0, args), vt, tsigs, tenv, sym("i32vec")),
                xal_contract_term(nth(1, args), vt, tsigs, tenv, sym("i32vec")),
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
                xal_contract_term(nth(0, args), vt, tsigs, tenv, sym("i32vec")),
                xal_contract_term(nth(1, args), vt, tsigs, tenv, sym("i32vec")),
                sym("i32vec"),
                sym("i32vec"),
                sym("int"),
                "(aI32VecDotTyped "
            )
    elif (al_eq(hd, sym("i32-vec-sum")) and al_num_eq(len_2, 1)):
        r = xal_contract_term(head(args), vt, tsigs, tenv, sym("i32vec"))
        if ((not (r is None)) and al_truthy(xaln_tag_p(r, sym("i32vec")))):
            return cons(sym("int"), ("(aSumInts ((" + tail(r) + ").map aI32Wrap))"))
        else:
            return None
    else:
        return xal_contract_term_u8_vectors(hd, args, len_2, vt, tsigs, tenv, expected_k, vmap, sop, smap, dmap)

# Check byte-vector operations, including the bounded start index of a search.
# local
def xal_contract_term_u8_vectors(hd, args, len_2, vt, tsigs, tenv, expected_k, vmap, sop, smap, dmap):
    if (al_eq(hd, sym("u8-vec-len")) and al_num_eq(len_2, 1)):
        r = xal_contract_term(head(args), vt, tsigs, tenv, sym("u8vec"))
        if ((not (r is None)) and al_truthy(xaln_tag_p(r, sym("u8vec")))):
            return cons(sym("int"), ("(aU8VecLenTyped " + tail(r) + ")"))
        else:
            return None
    elif (al_eq(hd, sym("u8-vec-make")) and al_num_eq(len_2, 2)):
        if (not al_truthy(xal_vec_safe_p(sym("u8-vec-make"), args, vt))):
            return None
        else:
            return xaln_emit_binop(
                xal_contract_term(nth(0, args), vt, tsigs, tenv, sym("int")),
                xal_contract_term(nth(1, args), vt, tsigs, tenv, sym("int")),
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
                lr(xal_literal_list_elems(head(args)))(ir(xal_contract_int_list(lr, vt, tsigs, tenv, "aU8Wrap", None))),
                cons(sym("u8vec"), ("[" + xal_join(ir, ", ") + "]"))
            )
    elif (al_eq(hd, sym("u8-vec-ref")) and al_num_eq(len_2, 2)):
        if (not al_truthy(xal_vec_safe_p(sym("u8-vec-ref"), args, vt))):
            return None
        else:
            return xaln_emit_binop(
                xal_contract_term(nth(0, args), vt, tsigs, tenv, sym("u8vec")),
                xal_contract_term(nth(1, args), vt, tsigs, tenv, sym("int")),
                sym("u8vec"),
                sym("int"),
                sym("int"),
                "(aU8VecRefTyped "
            )
    elif (al_eq(hd, sym("u8-vec-set")) and al_num_eq(len_2, 3)):
        if (not al_truthy(xal_vec_safe_p(sym("u8-vec-set"), args, vt))):
            return None
        else:
            r0 = xal_contract_term(nth(0, args), vt, tsigs, tenv, sym("u8vec"))
            r1 = xal_contract_term(nth(1, args), vt, tsigs, tenv, sym("int"))
            r2 = xal_contract_term(nth(2, args), vt, tsigs, tenv, sym("int"))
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
            r0 = xal_contract_term(nth(0, args), vt, tsigs, tenv, sym("u8vec"))
            r1 = xal_contract_term(nth(1, args), vt, tsigs, tenv, sym("int"))
            r2 = xal_contract_term(nth(2, args), vt, tsigs, tenv, sym("int"))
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
        r = xal_contract_term(head(args), vt, tsigs, tenv, sym("u8vec"))
        if ((not (r is None)) and al_truthy(xaln_tag_p(r, sym("u8vec")))):
            return cons(sym("int"), ("(aSumInts ((" + tail(r) + ").map aU8Wrap))"))
        else:
            return None
    else:
        return xal_contract_term_control(hd, args, len_2, vt, tsigs, tenv, expected_k, vmap, sop, smap, dmap)

# Lower null, lengths, branches and scoped contract bindings after primitive dispatch.
# local
def xal_contract_term_control(hd, args, len_2, vt, tsigs, tenv, expected_k, vmap, sop, smap, dmap):
    if (al_eq(hd, sym("null")) and al_num_eq(len_2, 1)):
        r = xal_contract_term(head(args), vt, tsigs, tenv, None)
        if (r is None):
            return None
        elif al_truthy(xal_list_kind_p(head(r))):
            return cons(sym("bool"), ("(" + tail(r) + ").isEmpty"))
        elif al_truthy(xal_opt_kind_p(head(r))):
            return cons(sym("bool"), ("(" + tail(r) + ").isNone"))
        elif (pairp(head(r)) and al_eq(head(head(r)), sym("rlist"))):
            return cons(sym("bool"), ("(decide (" + tail(r) + " = AVal.nil))"))
        else:
            return None
    elif ((al_eq(hd, sym("length")) or
            al_eq(hd, sym("len")) or
            al_eq(hd, sym("string-length")) or
            al_eq(hd, sym("vec-len"))) and
        al_num_eq(len_2, 1)):
        r = xal_contract_term(head(args), vt, tsigs, tenv, None)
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
            return xal_t18_expr_dispatch(hd, args, len_2, vt, tsigs, tenv, None, expected_k, True)
        else:
            return None
    elif (al_eq(hd, sym("if")) and al_num_eq(len_2, 3)):
        cond_e = nth(0, args)
        ov = xal_opt_if_var(cond_e, vt)
        if (not (ov is None)):
            v = al_at(ov, 0)
            ik = al_at(ov, 1)
            null_then = al_at(ov, 2)
            lv = xal_contract_var(v, vt)
            e_none = (nth(1, args) if al_truthy(null_then) else nth(2, args))
            e_some = (nth(2, args) if al_truthy(null_then) else nth(1, args))
            vt_some = map_put(vt, v, ik)
            rn0 = xal_contract_term(e_none, vt, tsigs, tenv, expected_k)
            exp_s = (expected_k if (not (expected_k is None)) else (None if (rn0 is None) else head(rn0)))
            rs = xal_contract_term(e_some, vt_some, tsigs, tenv, exp_s)
            rn = (
                xal_contract_term(e_none, vt, tsigs, tenv, head(rs))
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
            pc = xal_contract_prop(cond_e, vt, tsigs, tenv)
            vt_t = xal_vt_add_nz_from_pred(cond_e, vt)
            vt_f = xal_vt_add_nz_from_pred([sym("not"), cond_e], vt)
            rt0 = xal_contract_term(nth(1, args), vt_t, tsigs, tenv, expected_k)
            exp_b = (expected_k if (not (expected_k is None)) else (None if (rt0 is None) else head(rt0)))
            rf = xal_contract_term(nth(2, args), vt_f, tsigs, tenv, exp_b)
            rt = (
                xal_contract_term(nth(1, args), vt_t, tsigs, tenv, head(rf))
                if ((rt0 is None) and (not (rf is None)) and (expected_k is None))
                else rt0
            )
            if ((not (pc is None)) and
                (not (rt is None)) and
                (not (rf is None)) and
                (not (xal_kind_join(head(rt), head(rf)) is None))):
                return cons(
                    xal_kind_join(head(rt), head(rf)),
                    ("(if _h : " + pc + " then " + tail(rt) + " else " + tail(rf) + ")")
                )
            else:
                return None
    elif ((al_eq(hd, sym("let")) or al_eq(hd, sym("par-let")) or al_eq(hd, sym("let*"))) and
        (len_2 >= 2) and
        al_truthy(xal_proper_list_p(head(args)))):
        seq_p = al_eq(hd, sym("let*"))
        return xal_let_ok_nil(
            (info(xal_contract_let_binds(head(args), vt, tsigs, tenv, seq_p, None, None, vt)))(),
            (
                lambda pnames:
                    (
                        lambda vstrs:
                            (
                                lambda vt2:
                                    (
                                        lambda rbody:
                                            (None if (rbody is None) else (cons(head(rbody), xal_typed_let_star_emit(pnames, vstrs, tail(rbody))) if (al_truthy(seq_p) or (pnames is None) or (tail(pnames) is None)) else cons(head(rbody), xal_emit_par_let_temps(pnames, vstrs, tail(rbody), 0, None))))
                                    )(xal_contract_progn_term(tail(args), vt2, tsigs, tenv, expected_k))
                            )(al_at(info, 2))
                    )(al_at(info, 1))
            )(al_at(info, 0))
        )
    else:
        return xal_contract_term_call(hd, args, len_2, vt, tsigs, tenv, expected_k, vmap, sop, smap, dmap)

# Resolve a constructor, structure operation, or declared function signature in a contract.
# local
def xal_contract_term_call(hd, args, len_2, vt, tsigs, tenv, expected_k, vmap, sop, smap, dmap):
    if ((not (vmap is None)) and (hd in vmap)):
        return xal_contract_term_adt(hd, args, len_2, vt, tsigs, tenv, expected_k, vmap, smap, dmap)
    elif ((not (sop is None)) and (hd in sop)):
        return xal_contract_term_struct(hd, args, len_2, vt, tsigs, tenv, expected_k, sop, smap, dmap)
    elif (hd in tsigs):
        sig = tsigs.get(hd)
        rk = al_at(sig, 0)
        pks = al_at(sig, 1)
        pvlens = al_at(sig, 2)
        if (not al_truthy(xal_call_vlens_ok_p(args, pvlens, vt, tsigs))):
            return None
        else:
            return xal_let_ok_nil(
                (ra(xal_contract_call_args(args, pks, vt, tsigs, tenv, None)))(),
                (
                    lambda cname, astrs:
                        cons(rk, (cname if (astrs is None) else ("(" + cname + " " + xal_join(astrs, " ") + ")")))
                )((xal_lean_ident(hd) + "_typed"), ra)
            )
    else:
        return xal_t18_expr_dispatch(hd, args, len_2, vt, tsigs, tenv, None, expected_k, True)

# Core contract term translator lowering arithmetic, vectors, structs, ADTs, and typed calls into Lean terms.
def xal_contract_term_core(expr, vt, tsigs, tenv, expected_k):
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
            return cons(k, xal_contract_var(expr, vt))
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
        aop = xal_contract_arith_op(hd)
        fxop = xal_fx_bin_int_fn(hd)
        cop = xal_contract_cmp_prop_op(hd)
        vmap = xal_tenv_vmap(tenv)
        sop = xal_tenv_sop(tenv)
        smap = xal_tenv_smap(tenv)
        dmap = xal_tenv_dmap(tenv)
        if (not (aop is None)):
            if (al_equal(aop, "Int.fdiv") or al_equal(aop, "Int.fmod")):
                if ((not al_num_eq(len_2, 2)) or (not al_truthy(xal_div_divisor_safe_p(nth(1, args), vt, None)))):
                    return None
                else:
                    return xal_let_ok_nil(
                        (ir(xal_int_args_contract(args, vt, tsigs, tenv, None, None)))(),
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
                r = xal_contract_term(head(args), vt, tsigs, tenv, sym("int"))
                if ((r is None) or
                    (not (al_truthy(xaln_tag_p(r, sym("int"))) or al_truthy(xal_utd_int_p(head(r)))))):
                    return None
                elif al_equal(aop, "-"):
                    return cons(sym("int"), ("(0 - " + tail(r) + ")"))
                else:
                    return r
            else:
                return xal_let_ok_nil(
                    (ir(xal_int_args_contract(args, vt, tsigs, tenv, None, None)))(),
                    cons(xal_int_arith_kind(head(ir)), xal_int_arith_term(aop, head(ir), tail(ir)))
                )
        elif (not (fxop is None)):
            if (not al_truthy(xal_fix61_expr_list_p(args, vt))):
                return None
            elif (al_eq(hd, sym("fx-")) and al_num_eq(len_2, 1)):
                r = xal_contract_term(head(args), vt, tsigs, tenv, sym("int"))
                if ((r is None) or (not al_truthy(xaln_tag_p(r, sym("int"))))):
                    return None
                else:
                    return cons(sym("int"), ("(aFxSubInt 0 " + tail(r) + ")"))
            elif ((al_eq(hd, sym("fx+")) or al_eq(hd, sym("fx*"))) and al_num_eq(len_2, 1)):
                r = xal_contract_term(head(args), vt, tsigs, tenv, sym("int"))
                if ((r is None) or (not al_truthy(xaln_tag_p(r, sym("int"))))):
                    return None
                else:
                    return cons(sym("int"), ("(aFxWrap " + tail(r) + ")"))
            elif al_truthy(xal_fx_div_op_p(hd)):
                if ((not al_num_eq(len_2, 2)) or (not al_truthy(xal_div_divisor_safe_p(nth(1, args), vt, True)))):
                    return None
                else:
                    return xal_let_ok_nil(
                        (rs(xal_contract_term_list(args, vt, tsigs, tenv, sym("int"), None)))(),
                        cons(sym("int"), xal_fold_left(fxop, tail(rs), head(rs)))
                    )
            elif al_truthy((
                al_bool(al_num_eq(len_2, 2))
                if al_truthy(xal_int_bin_only_op_p(hd))
                else al_bool((len_2 >= 2))
            )):
                return xal_let_ok_nil(
                    (rs(xal_contract_term_list(args, vt, tsigs, tenv, sym("int"), None)))(),
                    cons(sym("int"), xal_fold_left(fxop, tail(rs), head(rs)))
                )
            else:
                return None
        elif (not (cop is None)):
            p = xal_contract_prop(expr, vt, tsigs, tenv)
            if (p is None):
                return None
            else:
                return cons(sym("bool"), ("(decide (" + p + "))"))
        elif (al_eq(hd, sym("and")) or al_eq(hd, sym("or")) or al_eq(hd, sym("not"))):
            p = xal_contract_prop(expr, vt, tsigs, tenv)
            ko = (
                cons(True, [sym("bool")])
                if al_eq(hd, sym("not"))
                else xal_contract_bool_operands(args, vt, tsigs, tenv, None)
            )
            if ((p is None) or (head(ko) is None)):
                return None
            else:
                return cons(
                    (sym("bool") if al_eq(hd, sym("not")) else xal_andor_kind(hd, tail(ko))),
                    ("(decide (" + p + "))")
                )
        else:
            return xal_contract_term_i64_vectors(hd, args, len_2, vt, tsigs, tenv, expected_k, vmap, sop, smap, dmap)

# Translates a list of contract predicates into Lean `Prop` strings without threading refinements between siblings.
def xal_contract_prop_list(args, vt, tsigs, tenv, acc):
    if (args is None):
        return cons(True, reverse(acc))
    else:
        p = xal_contract_prop(head(args), vt, tsigs, tenv)
        if (p is None):
            return cons(None, None)
        else:
            return xal_contract_prop_list(tail(args), vt, tsigs, tenv, cons(p, acc))

# Translates a conjunction of contract predicates left-to-right, threading earlier facts into `vt` for later conjuncts.
def xal_contract_prop_and_list(args, vt, tsigs, tenv, acc):
    if (args is None):
        return cons(True, reverse(acc))
    else:
        p = xal_contract_prop(head(args), vt, tsigs, tenv)
        if (p is None):
            return cons(None, None)
        else:
            return xal_contract_prop_and_list(tail(args), xal_vt_add_nz_from_pred(head(args), vt), tsigs, tenv, cons(p, acc))

# Emits contract `and` via nested dependent `if _h : ... then ... else False` when later clauses call typed functions.
def xal_contract_prop_and_dep(args, vt, tsigs, tenv):
    if (args is None):
        return "True"
    elif (tail(args) is None):
        return xal_contract_prop(head(args), vt, tsigs, tenv)
    else:
        p1 = xal_contract_prop(head(args), vt, tsigs, tenv)
        if (p1 is None):
            return None
        else:
            vt1 = xal_vt_add_nz_from_pred(head(args), vt)
            p2 = xal_contract_prop_and_dep(tail(args), vt1, tsigs, tenv)
            if (p2 is None):
                return None
            else:
                return ("(if _h : " + p1 + " then " + p2 + " else False)")

# Emits contract `or` via nested dependent `if _h : ... then True else ...` so negated earlier clauses refine later calls.
def xal_contract_prop_or_dep(args, vt, tsigs, tenv):
    if (args is None):
        return "False"
    elif (tail(args) is None):
        return xal_contract_prop(head(args), vt, tsigs, tenv)
    else:
        p1 = xal_contract_prop(head(args), vt, tsigs, tenv)
        if (p1 is None):
            return None
        else:
            vt1 = xal_vt_add_nz_from_pred([sym("not"), head(args)], vt)
            p2 = xal_contract_prop_or_dep(tail(args), vt1, tsigs, tenv)
            if (p2 is None):
                return None
            else:
                return ("(if _h : " + p1 + " then True else " + p2 + ")")

# Translates a boolean contract formula (`requires`/`ensures`) into a Lean 4 `Prop` expression.
def xal_contract_prop(expr, vt, tsigs, tenv):
    if al_eq(expr, True):
        return "True"
    elif (expr is None):
        return "False"
    elif symbolp(expr):
        k = vt.get(expr)
        if (al_eq(k, sym("bool")) or al_eq(k, sym("tbool"))):
            return (xal_contract_var(expr, vt) + " = true")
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
        cop = xal_contract_cmp_prop_op(hd)
        if al_eq(hd, sym("__xal_t18_all")):
            return xal_t18_all_prop(args, vt, tsigs, tenv)
        elif al_eq(hd, sym("__xal_t18_rec")):
            return xal_t18_rec_prop(args, vt, tsigs, tenv)
        elif (al_eq(hd, sym("null")) and al_num_eq(len_2, 1)):
            r = xal_contract_term(head(args), vt, tsigs, tenv, None)
            if (r is None):
                return None
            elif (pairp(head(r)) and al_eq(head(head(r)), sym("rlist"))):
                return ("(" + tail(r) + " = AVal.nil)")
            elif al_truthy(xal_list_kind_p(head(r))):
                return ("(" + tail(r) + ").isEmpty = true")
            elif al_truthy(xal_opt_kind_p(head(r))):
                return ("(" + tail(r) + ").isNone = true")
            else:
                return None
        elif (not (cop is None)):
            if ((not al_num_eq(len_2, 2)) or
                (al_truthy(xal_fx_cmp_op_p(hd)) and (not al_truthy(xal_fix61_expr_list_p(args, vt))))):
                return None
            else:
                r0a = xal_contract_term(nth(0, args), vt, tsigs, tenv, None)
                r1 = (
                    xal_contract_term(nth(1, args), vt, tsigs, tenv, head(r0a))
                    if (not (r0a is None))
                    else xal_contract_term(nth(1, args), vt, tsigs, tenv, None)
                )
                r0 = (
                    xal_contract_term(nth(0, args), vt, tsigs, tenv, head(r1))
                    if ((r0a is None) and (not (r1 is None)))
                    else r0a
                )
                if ((not (r0 is None)) and
                    (not (r1 is None)) and
                    al_truthy((
                        al_or(
                            xal_t12_sym_cmp_ok_p(head(r0), head(r1)),
                            lambda: (xal_comparison_kind_p(hd, head(r0), tenv) if al_equal(head(r0), head(r1)) else None)
                        )
                        if (al_eq(hd, sym("eq")) or al_eq(hd, sym("equal")))
                        else al_or(
                            xal_int_operand_pair_ok_p(head(r0), head(r1), xal_fx_cmp_op_p(hd)),
                            lambda: (xal_t21a_nt_cmp_kind_p(hd, head(r0), tenv) if al_equal(head(r0), head(r1)) else None)
                        )
                    ))):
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
                    return (s0 + " " + cop + " " + s1)
                else:
                    return None
        elif ((al_eq(hd, sym("let")) or al_eq(hd, sym("par-let")) or al_eq(hd, sym("let*"))) and
            (len_2 >= 2) and
            al_truthy(xal_proper_list_p(head(args)))):
            seq_p = al_eq(hd, sym("let*"))
            return xal_let_ok_nil(
                (info(xal_contract_let_binds(head(args), vt, tsigs, tenv, seq_p, None, None, vt)))(),
                (
                    lambda pnames:
                        (
                            lambda vstrs:
                                (
                                    lambda vt2:
                                        (
                                            lambda pbody:
                                                (None if (pbody is None) else (xal_typed_let_star_emit(pnames, vstrs, pbody) if (al_truthy(seq_p) or (pnames is None) or (tail(pnames) is None)) else xal_emit_par_let_temps(pnames, vstrs, pbody, 0, None)))
                                        )(xal_contract_progn_prop(tail(args), vt2, tsigs, tenv))
                                )(al_at(info, 2))
                        )(al_at(info, 1))
                )(al_at(info, 0))
            )
        elif al_eq(hd, sym("and")):
            if al_num_eq(len_2, 0):
                return "True"
            elif al_num_eq(len_2, 1):
                return xal_contract_prop(head(args), vt, tsigs, tenv)
            elif al_truthy(xal_expr_has_tsigs_call_p(tail(args), tsigs)):
                return xal_contract_prop_and_dep(args, vt, tsigs, tenv)
            else:
                return xal_let_ok_nil(
                    (ps(xal_contract_prop_and_list(args, vt, tsigs, tenv, None)))(),
                    xal_fold_infix("∧", tail(ps), head(ps))
                )
        elif al_eq(hd, sym("or")):
            if al_num_eq(len_2, 0):
                return "False"
            elif al_num_eq(len_2, 1):
                return xal_contract_prop(head(args), vt, tsigs, tenv)
            elif al_truthy(xal_expr_has_tsigs_call_p(tail(args), tsigs)):
                return xal_contract_prop_or_dep(args, vt, tsigs, tenv)
            else:
                return xal_let_ok_nil(
                    (ps(xal_contract_prop_list(args, vt, tsigs, tenv, None)))(),
                    xal_fold_infix("∨", tail(ps), head(ps))
                )
        elif al_eq(hd, sym("not")):
            if (not al_num_eq(len_2, 1)):
                return None
            else:
                p = xal_contract_prop(head(args), vt, tsigs, tenv)
                if (p is None):
                    return None
                else:
                    return ("(¬ (" + p + "))")
        elif (al_eq(hd, sym("if")) and al_num_eq(len_2, 3)):
            cond_e = nth(0, args)
            ov = xal_opt_if_var(cond_e, vt)
            if (not (ov is None)):
                v = al_at(ov, 0)
                ik = al_at(ov, 1)
                null_then = al_at(ov, 2)
                lv = xal_contract_var(v, vt)
                e_none = (nth(1, args) if al_truthy(null_then) else nth(2, args))
                e_some = (nth(2, args) if al_truthy(null_then) else nth(1, args))
                pn = xal_contract_prop(e_none, vt, tsigs, tenv)
                ps = xal_contract_prop(e_some, map_put(vt, v, ik), tsigs, tenv)
                if ((not (pn is None)) and (not (ps is None))):
                    return ("(match " + lv + " with | none => " + pn + " | some " + lv + " => " + ps + ")")
                else:
                    return None
            else:
                pc = xal_contract_prop(cond_e, vt, tsigs, tenv)
                vt_t = xal_vt_add_nz_from_pred(cond_e, vt)
                vt_f = xal_vt_add_nz_from_pred([sym("not"), cond_e], vt)
                pt = xal_contract_prop(nth(1, args), vt_t, tsigs, tenv)
                pf = xal_contract_prop(nth(2, args), vt_f, tsigs, tenv)
                if ((not (pc is None)) and (not (pt is None)) and (not (pf is None))):
                    return ("(if _h : " + pc + " then " + pt + " else " + pf + ")")
                else:
                    return None
        else:
            rt = xal_contract_term(expr, vt, tsigs, tenv, sym("bool"))
            if al_truthy(xal_boolish_p(rt)):
                return (tail(rt) + " = true")
            else:
                return None

# Emits `(_h_reqN : Prop)` hypothesis binders for a `<name>_spec` theorem while threading preconditions into `vt`.
def xal_contract_req_params(reqs, idx, vt, tsigs, tenv, acc):
    if (reqs is None):
        return cons(True, reverse(acc))
    else:
        p = xal_contract_prop(head(reqs), vt, tsigs, tenv)
        if (p is None):
            return cons(None, None)
        else:
            return xal_contract_req_params(tail(reqs), al_wrap((idx + 1)), xal_vt_add_nz_from_pred(head(reqs), vt), tsigs, tenv, cons(("(_h_req" + str(idx) + " : " + p + ")"), acc))

# Emits auto-discharged `(_h_reqN : Prop := by ...)` precondition binders on recursive/contracted `_typed` functions.
def xal_rec_req_binders(reqs, idx, vt, tsigs, tenv, acc):
    if (reqs is None):
        return cons(True, reverse(acc))
    else:
        p = xal_contract_prop(head(reqs), vt, tsigs, tenv)
        if (p is None):
            return cons(None, None)
        else:
            return xal_rec_req_binders(tail(reqs), al_wrap((idx + 1)), xal_vt_add_nz_from_pred(head(reqs), vt), tsigs, tenv, cons(("(_h_req" + str(idx) + " : " + p + " := " + xal_t18_req_tac(tenv) + ")"), acc))

# Generates the ordered list of `_h_req0`, `_h_req1`, ... hypothesis names passed to a `_typed` call in its spec theorem.
def xal_rec_req_names(reqs, idx, acc):
    if (reqs is None):
        return reverse(acc)
    else:
        return xal_rec_req_names(tail(reqs), al_wrap((idx + 1)), cons(("_h_req" + str(idx)), acc))

# Formats encoded Lean parameter variable names separated by spaces for function application.
def xal_fmt_param_names(params, acc):
    if (params is None):
        return xal_join(reverse(acc), " ")
    else:
        return xal_fmt_param_names(tail(params), cons(xal_lean_var(head(params)), acc))

# Iteratively checks whether any expression in a worklist mentions a target symbol (e.g. `result` in `ensures`).
def xal_expr_mentions_sym_work(work, target):
    if (work is None):
        return None
    else:
        cur = head(work)
        rem = tail(work)
        if symbolp(cur):
            if al_eq(cur, target):
                return True
            else:
                return xal_expr_mentions_sym_work(rem, target)
        elif pairp(cur):
            return xal_expr_mentions_sym_work(cons(head(cur), cons(tail(cur), rem)), target)
        else:
            return xal_expr_mentions_sym_work(rem, target)

# Collects transitive non-recursive `_typed` callees so non-recursive spec theorems can unfold them via `dsimp only`.
def xal_collect_typed_callees_loop(work, cg, nf, tsigs, visited, acc):
    if (work is None):
        return reverse(acc)
    else:
        cur = head(work)
        rem = tail(work)
        if (cur in visited):
            return xal_collect_typed_callees_loop(rem, cg, nf, tsigs, visited, acc)
        else:
            visited1 = map_put(visited, cur, True)
            callees = cg.get(cur)
            work1 = xal_append_fast(callees, rem)
            acc1 = (cons((xal_lean_ident(cur) + "_typed"), acc) if ((cur in tsigs) and (not (cur in nf))) else acc)
            return xal_collect_typed_callees_loop(work1, cg, nf, tsigs, visited1, acc1)

# Builds a chain of guarded per-callee `(try unfold <c> at *);` tactic fragments in O(N) time.
# local
def xal_fmt_try_unfolds_loop(callees: XalStrlist, acc) -> str:
    if (callees is None):
        return bytes_concat(reverse(acc))
    else:
        return xal_fmt_try_unfolds_loop(tail(callees), cons(("(try unfold " + head(callees) + " at *); "), acc))

# Builds a chain of guarded per-callee `(try unfold <c> at *);` tactic fragments.
# `unfold` in Lean 4 is strict and aborts when any listed identifier is absent from
# the goal, so we must guard each callee individually (a helper called only inside
# `(requires ...)` lives in `_h_req*` hypotheses, not the goal; `at *` reaches them).
# local
def xal_fmt_try_unfolds(callees: XalStrlist, acc: str) -> str:
    if (callees is None):
        return acc
    else:
        return (acc + xal_fmt_try_unfolds_loop(callees, None))

# Wave-T11 `i64 <: int` widening: reports whether any type in a list is the fix61-ranged `i64`/`fixnum`.
def xal_any_i64_type_p(tys):
    if (not pairp(tys)):
        return None
    elif al_truthy(xal_i64_type_p(head(tys))):
        return True
    else:
        return xal_any_i64_type_p(tail(tys))

# Reports whether any type in a list is the exact arbitrary-precision `int`.
def xal_any_int_exact_type_p(tys):
    if (not pairp(tys)):
        return None
    elif al_truthy(xal_int_exact_type_p(head(tys))):
        return True
    else:
        return xal_any_int_exact_type_p(tail(tys))

# True exactly where a function widens `i64` into an exact `int` position (an `i64` parameter together with
# an exact `int` parameter or return type), the only signatures that need the widened fix61 range facts.
def xal_widens_i64_to_int_p(ptypes, ret_ty):
    return (
        al_or(xal_int_exact_type_p(ret_ty), lambda: xal_any_int_exact_type_p(ptypes))
        if al_truthy(xal_any_i64_type_p(ptypes))
        else None
    )

# Emits `(_h_fix61_N : -2^60 <= x /\ x <= 2^60-1)` hypothesis binders carrying each `i64` parameter's runtime
# range into a `_spec` theorem, so a value widened to the exact `int` keeps its fix61 bounds.  The runtime
# `aIn61` parameter guard rejects every out-of-range argument before the body runs, so the hypothesis holds
# on exactly the runs the partial-correctness statement is about.
def xal_fix61_spec_binders(params, ptypes, idx, acc):
    if ((params is None) or (not pairp(ptypes))):
        return reverse(acc)
    else:
        p = head(params)
        ty = head(ptypes)
        return xal_fix61_spec_binders(tail(params), tail(ptypes), al_wrap((idx + 1)), (
            cons(
                ("(_h_fix61_" + str(idx) + " : -1152921504606846976 ≤ " + xal_lean_var(p) + " ∧ " + xal_lean_var(p) + " ≤ 1152921504606846975)"),
                acc
            )
            if al_truthy(xal_i64_type_p(ty))
            else acc
        ))

# Emits a Lean `<name>_spec` theorem (plus `#print axioms`) proving a function's `ensures` contract under its length, record, and `requires` hypotheses.
def xal_try_emit_spec_theorem(lname, nm, params, pkinds, ptypes, ret_ty, vfacts, rfacts, reqs, ens, ret_k, vt0, tsigs, tenv, cg, nf, is_rec, has_reqs):
    if (ens is None):
        return ""
    else:
        rparams = xal_contract_req_params(reqs, 0, vt0, tsigs, tenv, None)
        if (head(rparams) is None):
            return ""
        else:
            res_binder = "__xal_result"
            let_binder = (res_binder if al_truthy(xal_expr_mentions_sym_work(ens, sym("result"))) else "_")
            vt_req = xal_vt_add_nz_from_preds(reqs, vt0)
            vt_ens = map_put(xal_vt_put_var(vt_req, sym("result"), ret_k), 8, res_binder)
            ep_res = xal_contract_prop_list(ens, vt_ens, tsigs, tenv, None)
            if (head(ep_res) is None):
                return ""
            else:
                eprops = tail(ep_res)
                ens_prop = (head(eprops) if (tail(eprops) is None) else xal_fold_infix("∧", tail(eprops), head(eprops)))
                tpstr = xal_fmt_typed_params_loop(params, pkinds, None)
                vlstrs = xal_vlen_spec_binders(vfacts, 0, None)
                rcstrs = xal_t18_rec_spec_binders(rfacts, 0, None)
                fixstrs = (
                    xal_fix61_spec_binders(params, ptypes, 0, None)
                    if (al_truthy(xal_widens_i64_to_int_p(ptypes, ret_ty)) or
                        al_truthy(xal_t18_needs_fix61_p(ptypes, ret_ty, xal_tenv_rmap(tenv))))
                    else None
                )
                rstrs = xal_append_fast(vlstrs, xal_append_fast(rcstrs, xal_append_fast(tail(rparams), fixstrs)))
                all_binders = (tpstr if (rstrs is None) else (xal_join(rstrs, " ") if al_num_eq(al_len(tpstr), 0) else (tpstr + " " + xal_join(rstrs, " "))))
                pnames = xal_fmt_param_names(params, None)
                vlnames = xal_vlen_arg_names(vfacts, 0, None)
                rcnames = xal_t18_rec_arg_names(rfacts, 0, None)
                reqnames = (xal_rec_req_names(reqs, 0, None) if al_truthy(has_reqs) else None)
                rnames = xal_join(xal_append_fast(vlnames, xal_append_fast(rcnames, reqnames)), " ")
                call_args = ("" if (al_num_eq(al_len(pnames), 0) and al_num_eq(al_len(rnames), 0)) else (rnames if al_num_eq(al_len(pnames), 0) else (pnames if al_num_eq(al_len(rnames), 0) else (pnames + " " + rnames))))
                call_rhs = ((lname + "_typed") if al_num_eq(al_len(call_args), 0) else (lname + "_typed " + call_args))
                sig_binders = ("" if al_num_eq(al_len(all_binders), 0) else (" " + all_binders))
                unfold_callees = (
                    [(lname + "_typed")]
                    if (al_truthy(is_rec) or (cg is None))
                    else (
                        lambda c_extra:
                            xal_collect_typed_callees_loop(xal_append_fast(cg.get(nm), c_extra), cg, nf, tsigs, map_put({}, nm, True), [(lname + "_typed")])
                    )(xal_collect_calls_loop(xal_append_fast(reqs, ens), tsigs, None))
                )
                gargs = xal_t18_grind_args(tenv)
                proof_tac = (
                    ("  fun_induction " + call_rhs + " <;> (try simp_all +zetaDelta) <;>\n" + "    (repeat (first | rfl | omega | apply And.intro | (split <;> try dsimp only) | simp_all +zetaDelta | (simp only [Int.fdiv_eq_ediv, Int.fmod_eq_emod]; omega) | (apply Int.mul_pos <;> omega) | (apply Int.mul_nonneg <;> omega) | decide | grind [" + gargs + "]));\n" + "    all_goals (try omega); all_goals (try (simp_all +zetaDelta; omega)); all_goals (try decide); all_goals (try grind [" + gargs + "])\n")
                    if al_truthy(is_rec)
                    else ("  " + xal_fmt_try_unfolds(unfold_callees, "") + "\n" + "    first\n" + "    | rfl\n" + "    | omega\n" + "    | (simp only [aFxWrap, aFxModVal, aFxHalf] at *; omega)\n" + "    | (simp only [aFxWrap, aFxModVal, aFxHalf]; decide)\n" + "    | grind (splits := 32)\n" + "    | grind [" + gargs + "]\n" + "    | (dsimp only; grind [aFxWrap_of_bounds, aFxWrap_aFxMulInt, aFxWrap_aFxAddInt, aFxWrap_aFxSubInt, aFxWrap_aFxDivInt, aFxAddInt, aFxSubInt, aFxMulInt_of_small])\n" + "    | ((repeat (first | rfl | omega | apply And.intro | (split <;> try dsimp only) | simp_all | (simp only [Int.fdiv_eq_ediv, Int.fmod_eq_emod]; omega) | (apply Int.mul_pos <;> omega) | (apply Int.mul_nonneg <;> omega) | decide | grind [" + gargs + "]));\n" + "       all_goals (try omega); all_goals (try (simp_all; omega)); all_goals (try decide); all_goals (try grind [" + gargs + "]))\n")
                )
                return ("set_option linter.unusedSimpArgs false in\n" + "theorem " + lname + "_spec" + sig_binders + " :\n" + "    let " + let_binder + " := " + call_rhs + "\n" + "    " + ens_prop + " := by\n" + proof_tac + "#print axioms " + lname + "_spec\n\n")

# Emits a `@[simp] private theorem __xal_vlen_<name>` recording the exact return length of a non-recursive length-indexed vector helper.
# local
def xal_try_emit_vlen_theorem(lname, nm, params, pkinds, vfacts, reqs, ret_vlen, vt0, tsigs, tenv, cg, nf, has_reqs):
    rparams = xal_contract_req_params(reqs, 0, vt0, tsigs, tenv, None)
    if (head(rparams) is None):
        return ""
    else:
        tpstr = xal_fmt_typed_params_loop(params, pkinds, None)
        vlstrs = xal_vlen_spec_binders(vfacts, 0, None)
        rstrs = xal_append_fast(vlstrs, tail(rparams))
        all_binders = (tpstr if (rstrs is None) else (xal_join(rstrs, " ") if al_num_eq(al_len(tpstr), 0) else (tpstr + " " + xal_join(rstrs, " "))))
        pnames = xal_fmt_param_names(params, None)
        vlnames = xal_vlen_arg_names(vfacts, 0, None)
        reqnames = (xal_rec_req_names(reqs, 0, None) if al_truthy(has_reqs) else None)
        rnames = xal_join(xal_append_fast(vlnames, reqnames), " ")
        call_args = ("" if (al_num_eq(al_len(pnames), 0) and al_num_eq(al_len(rnames), 0)) else (rnames if al_num_eq(al_len(pnames), 0) else (pnames if al_num_eq(al_len(rnames), 0) else (pnames + " " + rnames))))
        call_rhs = ((lname + "_typed") if al_num_eq(al_len(call_args), 0) else (lname + "_typed " + call_args))
        sig_binders = ("" if al_num_eq(al_len(all_binders), 0) else (" " + all_binders))
        unfold_callees = (
            [(lname + "_typed")]
            if (cg is None)
            else xal_collect_typed_callees_loop(cg.get(nm), cg, nf, tsigs, map_put({}, nm, True), [(lname + "_typed")])
        )
        return ("set_option linter.unusedSimpArgs false in\n" + "@[simp] private theorem __xal_vlen_" + lname + sig_binders + " :\n" + "    (" + call_rhs + ").length = " + str(ret_vlen) + " := by\n" + "  dsimp only [" + xal_join(unfold_callees, ", ") + "]; repeat (first | rfl | (split <;> try dsimp only) | omega | simp_all)\n\n")

# Translates a single `decreases` expression into a Lean well-founded termination measure (`.toNat` or `sizeOf`).
def xal_dec_atom(expr, vt, tsigs, tenv):
    r = xal_typed_expr(expr, vt, tsigs, tenv, None, None)
    if (r is None):
        return None
    else:
        k = head(r)
        s = tail(r)
        if al_eq(k, sym("int")):
            if numberp(expr):
                return ("Int.toNat " + s)
            else:
                return (s + ".toNat")
        elif (al_eq(k, sym("i64vec")) or
            al_eq(k, sym("i32vec")) or
            al_eq(k, sym("u8vec")) or
            al_eq(k, sym("f32vec")) or
            al_eq(k, sym("f64vec")) or
            al_eq(k, sym("bvec")) or
            al_truthy(xal_list_kind_p(k)) or
            (pairp(k) and al_truthy(xaln_tag_p(k, sym("data"))))):
            return ("sizeOf " + s)
        else:
            return None

# `(>= m 0)` obligations for every int-kinded `decreases` measure (list/vector/ADT sizes are never negative).
def xal_dec_nonneg_obligations(decs, vt, tsigs, tenv, acc):
    if (decs is None):
        return reverse(acc)
    else:
        r = xal_typed_expr(head(decs), vt, tsigs, tenv, None, None)
        return xal_dec_nonneg_obligations(tail(decs), vt, tsigs, tenv, (
            cons([sym(">="), head(decs), 0], acc)
            if ((not (r is None)) and al_eq(head(r), sym("int")))
            else acc
        ))

# Translates all expressions in a `(decreases ...)` clause into Lean termination measure components.
def xal_dec_list(decs, vt, tsigs, tenv, acc):
    if (decs is None):
        return cons(True, reverse(acc))
    else:
        a = xal_dec_atom(head(decs), vt, tsigs, tenv)
        if (a is None):
            return cons(None, None)
        else:
            return xal_dec_list(tail(decs), vt, tsigs, tenv, cons(a, acc))

# Emits Lean `termination_by` and `decreasing_by` clauses from a function's `decreases` measure expressions.
def xal_emit_termination_by(decs, vt, tsigs, tenv):
    return xal_let_ok_nil(
        (ms(xal_dec_list(decs, vt, tsigs, tenv, None)))(),
        (
            None
            if (ms is None)
            else (
                lambda meas:
                    ("\ntermination_by " + meas + "\ndecreasing_by all_goals (try simp_wf); first | omega | simp_all | (simp_all; omega)")
            )((head(ms) if (tail(ms) is None) else ("(" + xal_join(ms, ", ") + ")")))
        )
    )

# Checks whether any parameter has an inductive `data` type, enabling structural recursion without `decreases`.
def xal_has_data_param_p(pkinds):
    if (pkinds is None):
        return None
    else:
        k = head(pkinds)
        if (pairp(k) and al_truthy(xaln_tag_p(k, sym("data")))):
            return True
        else:
            return xal_has_data_param_p(tail(pkinds))

# Removes a list of shadowed type-parameter symbols from a struct/data declaration map.
def xal_map_del_syms(m, syms):
    if ((syms is None) or (m is None)):
        return m
    else:
        return xal_map_del_syms((map_del(m, head(syms)) if (head(syms) in m) else m), tail(syms))

# Extracts a `{fn-sym -> (ret-len . param-vlens)}` map from `tsigs` for return-length propagation in `vt` key 14.
# local
def xal_tsigs_ret_vlens_loop(ks, tsigs, acc):
    if (ks is None):
        return acc
    else:
        k = head(ks)
        sig = tsigs.get(k)
        vl = al_at(sig, 3)
        return xal_tsigs_ret_vlens_loop(tail(ks), tsigs, (acc if (vl is None) else map_put(acc, k, cons(vl, al_at(sig, 2)))))

# Extracts the set of `tsigs` functions declared to return `i64` for `vt` key 15: their results are runtime
# range-guarded fixnums, so an `fx*` operand may be a call to one.  A function declared `-> int` shares the
# `'int` KIND but returns an EXACT integer with no 61-bit guard, so entry 4 of its signature marks it exact
# and it is excluded here.
# local
def xal_tsigs_fix61_fns_loop(ks, tsigs, acc):
    if (ks is None):
        return acc
    else:
        k = head(ks)
        sig = tsigs.get(k)
        return xal_tsigs_fix61_fns_loop(tail(ks), tsigs, (
            map_put(acc, k, True)
            if (al_eq(al_at(sig, 0), sym("int")) and (not al_truthy(xal_tsig_ret_exact_p(sig))))
            else acc
        ))

# True when a `tsigs` entry records an exact arbitrary-precision `int` return type.
# local
def xal_tsig_ret_exact_p(sig):
    return (al_bool((al_len(sig) >= 5)) and al_bool((not (al_at(sig, 4) is None))))

# Build the `(fn-vlens . fn-fix61)` incremental cache once from an existing `tsigs` map.
# local
def xal_tsigs_make_cache(tsigs):
    if ((tsigs is None) or al_num_eq(al_len(tsigs), 0)):
        return cons({}, {})
    else:
        ks = map_keys(tsigs)
        return cons(xal_tsigs_ret_vlens_loop(ks, tsigs, {}), xal_tsigs_fix61_fns_loop(ks, tsigs, {}))

# Update the `(fn-vlens . fn-fix61)` cache in O(1) when one new typed signature is registered.
# local
def xal_tsigs_cache_add(cache, nm, sig):
    vl = al_at(sig, 3)
    vlens = (head(cache) if (vl is None) else map_put(head(cache), nm, cons(vl, al_at(sig, 2))))
    fix61 = (
        map_put(tail(cache), nm, True)
        if (al_eq(al_at(sig, 0), sym("int")) and (not al_truthy(xal_tsig_ret_exact_p(sig))))
        else tail(cache)
    )
    return cons(vlens, fix61)

# Emits a native `<name>_typed` companion using pre-indexed `tcache = (fn-vlens . fn-fix61)` in O(1) per defun.
# local
def xal_try_emit_typed_defun_c(d, tsigs, tcache, tenv, cg, nf, is_rec, in_mutual):
    nm = al_at(d, 0)
    lname = xal_lean_ident(nm)
    params = al_at(d, 1)
    body = al_at(d, 2)
    ptypes = al_at(d, 3)
    ret_ty = al_at(d, 4)
    reqs = al_at(d, 6)
    ens = al_at(d, 7)
    decs = al_at(d, 8)
    fn_tparams = al_at(d, 12)
    has_ens = al_bool((not (ens is None)))
    has_contract = (
        True
        if (not (reqs is None))
        else (has_ens if al_truthy(has_ens) else al_bool((not (decs is None))))
    )
    fail_msg = ("Lean verify error: cannot extract contract for " + str(nm))
    smap = xal_map_del_syms(xal_tenv_smap(tenv), fn_tparams)
    dmap = xal_map_del_syms(xal_tenv_dmap(tenv), fn_tparams)
    tenv1 = (
        tenv
        if (fn_tparams is None)
        else [smap, dmap, xal_tenv_vmap(tenv), xal_tenv_sop(tenv), None, xal_tenv_rmap(tenv)]
    )
    ret_k = (
        None
        if ((not (fn_tparams is None)) and (not al_truthy(has_contract)))
        else xal_type_kind(ret_ty, smap, dmap)
    )
    if ((ret_k is None) or (body is None) or (al_truthy(is_rec) and al_truthy(in_mutual))):
        if al_truthy(has_contract):
            return [None, fail_msg, tsigs]
        else:
            return [True, "", tsigs]
    else:
        pks_res = xal_typed_param_kinds(ptypes, smap, dmap, None)
        if (head(pks_res) is None):
            if al_truthy(has_contract):
                return [None, fail_msg, tsigs]
            else:
                return [True, "", tsigs]
        else:
            pkinds = tail(pks_res)
            rec_ok = (
                True
                if (not al_truthy(is_rec))
                else (True if (not (decs is None)) else xal_has_data_param_p(pkinds))
            )
            if (not al_truthy(rec_ok)):
                if al_truthy(has_contract):
                    return [None, fail_msg, tsigs]
                else:
                    return [True, "", tsigs]
            else:
                allow_big = (
                    (
                        al_bool((not al_truthy(xal_mv_all_i64_p(ptypes))))
                        if al_truthy(xaln_tag_p(ret_k, sym("struct")))
                        else None
                    )
                    if pairp(ret_k)
                    else None
                )
                vfacts = xal_vlen_param_facts(params, ptypes, None)
                rfacts = xal_t18_rec_param_facts(params, ptypes, xal_tenv_rmap(tenv1), None)
                param_vlens = xal_param_vlens_list(ptypes, None)
                ret_vlen = xal_packed_vec_type_len(ret_ty)
                fn_vlens = ({} if (tcache is None) else head(tcache))
                fn_fix61 = ({} if ((tcache is None) or (not (allow_big is None))) else tail(tcache))
                vt0a = xal_vt_mark_vlen_params(vfacts, xal_typed_bind_vars(params, pkinds, ptypes, {}, allow_big))
                vt0b = (vt0a if al_num_eq(al_len(fn_vlens), 0) else map_put(vt0a, 14, fn_vlens))
                vt0 = (vt0b if al_num_eq(al_len(fn_fix61), 0) else map_put(vt0b, 15, fn_fix61))
                has_reqs = al_bool((not (reqs is None)))
                rr_res = (
                    xal_rec_req_binders(reqs, 0, vt0, tsigs, tenv1, None)
                    if al_truthy(has_reqs)
                    else cons(True, None)
                )
                if (head(rr_res) is None):
                    if al_truthy(has_contract):
                        return [None, fail_msg, tsigs]
                    else:
                        return [True, "", tsigs]
                else:
                    vt = xal_vt_add_nz_from_preds(reqs, vt0)
                    tsigs_body = map_put(tsigs, nm, [ret_k, pkinds, param_vlens, ret_vlen, xal_int_exact_type_p(ret_ty)])
                    bres = xal_typed_progn(body, vt, tsigs_body, tenv1, ret_k)
                    if ((bres is None) or
                        (not al_truthy(xal_kind_boundary_ok_p(head(bres), ret_k, None))) or
                        ((not (ret_vlen is None)) and
                            (not al_equal(xal_progn_exact_vec_len(body, vt, tsigs_body), ret_vlen)))):
                        if al_truthy(has_contract):
                            return [None, fail_msg, tsigs]
                        else:
                            return [True, "", tsigs]
                    else:
                        measure = ("" if (decs is None) else xal_emit_termination_by(decs, vt, tsigs_body, tenv1))
                        term_str = (measure if al_truthy(is_rec) else "")
                        if (measure is None):
                            if al_truthy(has_contract):
                                return [None, fail_msg, tsigs]
                            else:
                                return [True, "", tsigs]
                        else:
                            tpstr = xal_fmt_typed_params_loop(params, pkinds, None)
                            vlstrs = xal_vlen_typed_binders(vfacts, 0, None)
                            rcstrs = xal_t18_rec_typed_binders(rfacts, 0, tenv1, None)
                            rrstrs = xal_append_fast(vlstrs, xal_append_fast(rcstrs, tail(rr_res)))
                            all_pstr = (tpstr if (rrstrs is None) else (xal_join(rrstrs, " ") if al_num_eq(al_len(tpstr), 0) else (tpstr + " " + xal_join(rrstrs, " "))))
                            rstr = xal_kind_lean_type(ret_k)
                            emit_body = tail(bres)
                            mens = xal_dec_nonneg_obligations(decs, vt0, tsigs_body, tenv1, None)
                            spec_ens = xal_append_fast(ens, mens)
                            single_inv = (
                                (
                                    (xal_t18_contract_head_p(head(head(ens))) if pairp(head(ens)) else None)
                                    if al_num_eq(xal_proper_list_len(ens), 1)
                                    else None
                                )
                                if (mens is None)
                                else None
                            )
                            inv_thm = (
                                xal_t18_emit_inv_theorem(
                                    lname,
                                    params,
                                    pkinds,
                                    ptypes,
                                    ret_ty,
                                    ret_k,
                                    vfacts,
                                    rfacts,
                                    reqs,
                                    vt0,
                                    tsigs_body,
                                    tenv1,
                                    has_reqs,
                                    single_inv
                                )
                                if ((not al_truthy(is_rec)) and
                                    (not al_truthy(xal_str_contains_p(emit_body, "aVecSetChecked"))) and
                                    (not al_truthy(xal_str_contains_p(emit_body, "aMapPutChecked"))) and
                                    (not al_truthy(xal_t21c_checked_body_p(emit_body))))
                                else ""
                            )
                            tsimp_attr = (
                                "@[simp] "
                                if ((not al_truthy(is_rec)) and
                                    (al_len(emit_body) < 512) and
                                    al_num_eq(al_len(inv_thm), 0) and
                                    (not al_truthy(xal_str_contains_p(emit_body, "aVecSetChecked"))) and
                                    (not al_truthy(xal_str_contains_p(emit_body, "aMapPutChecked"))) and
                                    (not al_truthy(xal_t21c_checked_body_p(emit_body))))
                                else ""
                            )
                            tdef = (
                                (tsimp_attr + "def " + lname + "_typed : " + rstr + " :=\n  " + emit_body + term_str + "\n\n")
                                if al_num_eq(al_len(all_pstr), 0)
                                else (tsimp_attr + "def " + lname + "_typed " + all_pstr + " : " + rstr + " :=\n  " + emit_body + term_str + "\n\n")
                            )
                            vlen_thm = (
                                xal_try_emit_vlen_theorem(lname, nm, params, pkinds, vfacts, reqs, ret_vlen, vt0, tsigs_body, tenv1, cg, nf, has_reqs)
                                if ((not al_truthy(is_rec)) and (not al_truthy(has_reqs)) and (not (ret_vlen is None)))
                                else ""
                            )
                            spec_thm = xal_try_emit_spec_theorem(lname, nm, params, pkinds, ptypes, ret_ty, vfacts, rfacts, reqs, spec_ens, ret_k, vt0, tsigs_body, tenv1, cg, nf, is_rec, has_reqs)
                            tsigs_out = (
                                map_put(tsigs, nm, [ret_k, pkinds, param_vlens, None])
                                if ((not (ret_vlen is None)) and al_num_eq(al_len(vlen_thm), 0))
                                else tsigs_body
                            )
                            if ((not (spec_ens is None)) and al_num_eq(al_len(spec_thm), 0)):
                                return [None, fail_msg, tsigs]
                            else:
                                return [True, (tdef + vlen_thm + spec_thm + inv_thm), tsigs_out]

# Emits a native `<name>_typed` companion (and optional `<name>_spec` theorem); fails closed if a contracted fn cannot lower.
def xal_try_emit_typed_defun(d, tsigs, tenv, cg, nf, is_rec, in_mutual):
    return xal_try_emit_typed_defun_c(d, tsigs, xal_tsigs_make_cache(tsigs), tenv, cg, nf, is_rec, in_mutual)

# Attaches (or clears) a declaration's generic type-parameter list in `tenv` so only in-scope type params skip guards.
def xal_tenv_with_tparams(tenv, tps):
    if (tenv is None):
        return None
    else:
        return [al_at(tenv, 0), al_at(tenv, 1), al_at(tenv, 2), al_at(tenv, 3), tps, xal_tenv_rmap(tenv)]

# Emits a non-recursive `AVal` function plus optional `_int`, `_typed`, and `_spec` companions using cached `tcache`.
# local
def xal_emit_nonfuel_defun_c(d, nf, tsigs, tcache, tenv, cg):
    tres = xal_try_emit_typed_defun_c(d, tsigs, tcache, tenv, cg, nf, None, None)
    if (al_at(tres, 0) is None):
        return tres
    else:
        nm = al_at(d, 0)
        lname = xal_lean_ident(nm)
        params = al_at(d, 1)
        body = al_at(d, 2)
        smap = xal_tenv_smap(tenv)
        dmap = xal_tenv_dmap(tenv)
        tenv_fn = xal_tenv_with_tparams(tenv, al_at(d, 12))
        doc = xal_emit_defun_doc(d, smap, dmap)
        pstr = xal_fmt_params_loop(params, "AVal", None)
        bstr = xal_fn_i64_guard(d, xal_emit_progn(body, nf, None, tenv_fn, params), tenv_fn)
        head_2 = (doc + (
            ("def " + lname + " : AVal :=\n  " + bstr + "\n\n")
            if al_num_eq(al_len(pstr), 0)
            else ("def " + lname + " " + pstr + " : AVal :=\n  " + bstr + "\n\n")
        ))
        ihead = (
            (
                lambda ipstr:
                    (
                        lambda ibstr:
                            (
                                ("def " + lname + "_int : Int :=\n  " + ibstr + "\n\n")
                                if al_num_eq(al_len(ipstr), 0)
                                else ("def " + lname + "_int " + ipstr + " : Int :=\n  " + ibstr + "\n\n")
                            )
                    )(xal_emit_int_expr(head(body)))
            )(xal_fmt_params_loop(params, "Int", None))
            if al_truthy(xal_defun_pure_int_p(d))
            else ""
        )
        return [True, (head_2 + ihead + al_at(tres, 1)), al_at(tres, 2)]

# Emits a non-recursive `AVal` function (with AOT-faithful guards) plus optional `_int`, `_typed`, and `_spec` companions.
def xal_emit_nonfuel_defun(d, nf, tsigs, tenv, cg):
    return xal_emit_nonfuel_defun_c(d, nf, tsigs, xal_tsigs_make_cache(tsigs), tenv, cg)

# Emits a fuel-indexed recursive `AVal` function matching `fuel` (`0 => AVal.nil | fuel + 1 => ...`) for a `mutual` block.
def xal_emit_mutual_defun(d, nf, tenv):
    nm = al_at(d, 0)
    lname = xal_lean_ident(nm)
    params = al_at(d, 1)
    body = al_at(d, 2)
    smap = xal_tenv_smap(tenv)
    dmap = xal_tenv_dmap(tenv)
    tenv_fn = xal_tenv_with_tparams(tenv, al_at(d, 12))
    doc = xal_emit_defun_doc(d, smap, dmap)
    pstr = xal_fmt_params_loop(params, "AVal", None)
    bstr = xal_fn_i64_guard(d, xal_emit_progn(body, nf, None, tenv_fn, params), tenv_fn)
    sig = ("(fuel : Nat)" if al_num_eq(al_len(pstr), 0) else ("(fuel : Nat) " + pstr))
    return (doc + "def " + lname + " " + sig + " : AVal :=\n" + "  match fuel with\n" + "  | 0 => AVal.nil\n" + "  | fuel + 1 =>\n" + "    " + bstr + "\n\n")

# Emits a non-cyclic `AVal` wrapper function that forwards `(fuel : Nat)` to recursive callees without decrementing it.
def xal_emit_wrapper_defun(d, nf, tenv):
    nm = al_at(d, 0)
    lname = xal_lean_ident(nm)
    params = al_at(d, 1)
    body = al_at(d, 2)
    smap = xal_tenv_smap(tenv)
    dmap = xal_tenv_dmap(tenv)
    tenv_fn = xal_tenv_with_tparams(tenv, al_at(d, 12))
    doc = xal_emit_defun_doc(d, smap, dmap)
    pstr = xal_fmt_params_loop(params, "AVal", None)
    bstr = xal_fn_i64_guard(d, xal_emit_progn(body, nf, None, tenv_fn, params), tenv_fn)
    sig = ("(fuel : Nat)" if al_num_eq(al_len(pstr), 0) else ("(fuel : Nat) " + pstr))
    return (doc + "def " + lname + " " + sig + " : AVal :=\n  " + bstr + "\n\n")

# Emit one non-fuel Lean definition inside a scratch arena using cached `tcache`.
# local
def xal_emit_nonfuel_defun_arena_c(d, nf, tsigs, tcache, tenv, cg):
    # with-arena
    res = xal_emit_nonfuel_defun_c(d, nf, tsigs, tcache, tenv, cg)
    if (al_at(res, 0) is None):
        return [None, al_at(res, 1), None]
    else:
        nm = al_at(d, 0)
        ts2 = al_at(res, 2)
        sig = (cons(nm, ts2.get(nm)) if ((not al_eq(ts2, tsigs)) and (nm in ts2)) else None)
        return [True, al_at(res, 1), sig]

# Emit one non-fuel Lean definition inside a scratch arena and return its Lean text plus any newly registered typed signature entry.
def xal_emit_nonfuel_defun_arena(d, nf, tsigs, tenv, cg):
    return xal_emit_nonfuel_defun_arena_c(d, nf, tsigs, xal_tsigs_make_cache(tsigs), tenv, cg)

# Thread `tcache` across non-fuel defuns so `fn-vlens` and `fn-fix61` update in O(1) per defun.
# local
def xal_emit_nonfuel_defuns_loop_c(defuns, nf, tsigs, tcache, tenv, cg, acc):
    if (defuns is None):
        return [True, bytes_concat(reverse(acc)), tsigs]
    else:
        res = xal_emit_nonfuel_defun_arena_c(head(defuns), nf, tsigs, tcache, tenv, cg)
        if (al_at(res, 0) is None):
            return [None, al_at(res, 1), tsigs]
        else:
            sig = al_at(res, 2)
            tsigs2 = (tsigs if (sig is None) else map_put(tsigs, head(sig), tail(sig)))
            tcache2 = (tcache if (sig is None) else xal_tsigs_cache_add(tcache, head(sig), tail(sig)))
            return xal_emit_nonfuel_defuns_loop_c(tail(defuns), nf, tsigs2, tcache2, tenv, cg, cons(al_at(res, 1), acc))

# Emits all acyclic non-fuel definitions in topological order while accumulating typed signatures in `tsigs`.
def xal_emit_nonfuel_defuns_loop(defuns, nf, tsigs, tenv, cg, acc):
    return xal_emit_nonfuel_defuns_loop_c(defuns, nf, tsigs, xal_tsigs_make_cache(tsigs), tenv, cg, acc)

# Emits either a mutual-block (`kind=2`) or wrapper-block list of fuel-indexed `AVal` functions.
def xal_emit_defuns_loop(defuns, kind, nf, tenv, acc):
    if (defuns is None):
        return bytes_concat(reverse(acc))
    else:
        s = (lambda __xar_k: (xal_emit_mutual_defun(head(defuns), nf, tenv) if al_equal(__xar_k, 2) else xal_emit_wrapper_defun(head(defuns), nf, tenv)))(kind)
        return xal_emit_defuns_loop(tail(defuns), kind, nf, tenv, cons(s, acc))

# Attempt typed Lean emission for a recursive or mutual function inside a scratch arena using cached `tcache`.
# local
def xal_emit_rec_typed_arena_c(d, cyc, cg, nf, tsigs, tcache, tenv):
    # with-arena
    nm = al_at(d, 0)
    is_rec = al_bool((nm in cyc))
    in_mut = al_eq(cyc.get(nm), sym("mutual"))
    res = xal_try_emit_typed_defun_c(d, tsigs, tcache, tenv, cg, nf, is_rec, in_mut)
    if (al_at(res, 0) is None):
        return [None, al_at(res, 1), None]
    else:
        ts2 = al_at(res, 2)
        sig = (cons(nm, ts2.get(nm)) if ((not al_eq(ts2, tsigs)) and (nm in ts2)) else None)
        return [True, al_at(res, 1), sig]

# Attempt typed Lean emission for a recursive or mutual function inside a scratch arena, returning its Lean text and newly registered signature if accepted.
def xal_emit_rec_typed_arena(d, cyc, cg, nf, tsigs, tenv):
    return xal_emit_rec_typed_arena_c(d, cyc, cg, nf, tsigs, xal_tsigs_make_cache(tsigs), tenv)

# Thread `tcache` across fuel-indexed defuns so `fn-vlens` and `fn-fix61` update in O(1) per defun.
# local
def xal_emit_rec_typed_loop_c(defuns, cyc, cg, nf, tsigs, tcache, tenv, acc):
    if (defuns is None):
        return [True, bytes_concat(reverse(acc)), tsigs]
    else:
        res = xal_emit_rec_typed_arena_c(head(defuns), cyc, cg, nf, tsigs, tcache, tenv)
        if (al_at(res, 0) is None):
            return [None, al_at(res, 1), tsigs]
        else:
            sig = al_at(res, 2)
            tsigs2 = (tsigs if (sig is None) else map_put(tsigs, head(sig), tail(sig)))
            tcache2 = (tcache if (sig is None) else xal_tsigs_cache_add(tcache, head(sig), tail(sig)))
            return xal_emit_rec_typed_loop_c(tail(defuns), cyc, cg, nf, tsigs2, tcache2, tenv, cons(al_at(res, 1), acc))

# Attempts to emit native `_typed` companions and `_spec` theorems for fuel-indexed functions (via `decreases` or structural ADT).
def xal_emit_rec_typed_loop(defuns, cyc, cg, nf, tsigs, tenv, acc):
    return xal_emit_rec_typed_loop_c(defuns, cyc, cg, nf, tsigs, xal_tsigs_make_cache(tsigs), tenv, acc)

# Law / verify-theorem emission
# Checks whether both sides of a `law`/`verify-theorem` stay within pure-Int arithmetic to select `Int` vs `AVal` binders.
def xal_law_is_int_p(vars, lhs, rhs):
    return (xal_pure_int_expr_p(rhs, vars) if al_truthy(xal_pure_int_expr_p(lhs, vars)) else None)

# Collects transitive non-fuel user-defined function names called by a law so Lean's `simp` can unfold them safely.
def xal_law_callees_bfs(work, cg, nf, seen, acc):
    if (work is None):
        return reverse(acc)
    else:
        fn = head(work)
        rem = tail(work)
        if ((fn in seen) or (fn in nf)):
            return xal_law_callees_bfs(rem, cg, nf, seen, acc)
        else:
            next = cg.get(fn)
            return xal_law_callees_bfs(xal_rev_append(next, rem), cg, nf, map_put(seen, fn, True), cons(xal_lean_ident(fn), acc))

# Emits a `theorem law_<name>` equality proof (with `#print axioms`) over either unboxed `Int` or `AVal` parameters.
def xal_emit_law(form, nf, def_map, cg, tenv):
    lname = xal_lean_ident(nth(1, form))
    vars = nth(2, form)
    lhs = nth(3, form)
    rhs = nth(4, form)
    is_int = (
        (xal_law_is_int_p(vars, lhs, rhs) if al_truthy(xal_all_symbols_p(vars)) else None)
        if al_truthy(xal_proper_list_p(vars))
        else None
    )
    if al_truthy(is_int):
        pstr = xal_fmt_params_loop(vars, "Int", None)
        lstr = xal_emit_expr(lhs, nf, vars, tenv, vars)
        rstr = xal_emit_expr(rhs, nf, vars, tenv, vars)
        return ("set_option linter.unusedSimpArgs false in\n" + "theorem law_" + lname + " " + pstr + " :\n" + "    " + lstr + " = " + rstr + " := by\n" + "  first\n" + "  | simp [Int.mul_add, Int.add_mul, Int.add_assoc, Int.add_comm, Int.mul_comm, Int.mul_assoc]\n" + "  | (simp; omega)\n" + "#print axioms law_" + lname + "\n\n")
    else:
        pstr = xal_fmt_params_loop(vars, "AVal", None)
        lstr = xal_emit_expr(lhs, nf, None, tenv, vars)
        rstr = xal_emit_expr(rhs, nf, None, tenv, vars)
        direct = xal_collect_calls_loop([lhs, rhs], def_map, None)
        unfolds = (None if (direct is None) else xal_law_callees_bfs(direct, cg, nf, {}, None))
        if (unfolds is None):
            return ("theorem law_" + lname + " " + pstr + " :\n" + "    " + lstr + " = " + rstr + " := by\n" + "  simp\n" + "#print axioms law_" + lname + "\n\n")
        else:
            return ("set_option linter.unusedSimpArgs false in\n" + "theorem law_" + lname + " " + pstr + " :\n" + "    " + lstr + " = " + rstr + " := by\n" + "  simp [" + xal_join(unfolds, ", ") + "]\n" + "#print axioms law_" + lname + "\n\n")

# Emits Lean theorem blocks for all collected `law`, `bidi-law`, and `verify-theorem` declarations.
def xal_emit_laws_loop(laws, nf, def_map, cg, tenv, acc):
    if (laws is None):
        return bytes_concat(reverse(acc))
    else:
        return xal_emit_laws_loop(tail(laws), nf, def_map, cg, tenv, cons(xal_emit_law(head(laws), nf, def_map, cg, tenv), acc))

# Partitions functions into non-fuel, mutual-fuel, and wrapper-fuel buckets for Lean emission ordering.
def xal_split_defuns_loop(defuns, nf, mut, nonf, mutf, wrapf):
    if (defuns is None):
        return (reverse(nonf), reverse(mutf), reverse(wrapf))
    else:
        d = head(defuns)
        nm = al_at(d, 0)
        if (not (nm in nf)):
            return xal_split_defuns_loop(tail(defuns), nf, mut, cons(d, nonf), mutf, wrapf)
        elif (nm in mut):
            return xal_split_defuns_loop(tail(defuns), nf, mut, nonf, cons(d, mutf), wrapf)
        else:
            return xal_split_defuns_loop(tail(defuns), nf, mut, nonf, mutf, cons(d, wrapf))

# F6 Audit Validation: Duplicate Match Pattern Vars & Post-Sanitization Identifier Collisions
# Validates each arm of an `(or ...)` pattern independently against outer pattern variables for duplicates.
def xal_check_dup_pvars_or(arms, seen, vmap, smap):
    if (arms is None):
        return cons(True, seen)
    else:
        return xal_let_ok(
            (r(xal_check_dup_pvars_pat(head(arms), seen, vmap, smap)))(),
            xal_check_dup_pvars_or(tail(arms), seen, vmap, smap)
        )

# Collects the variables one `or` alternative binds (a nested `or` contributes its first alternative), mirroring
# the compiler's binder-consistency rule.
def xal_or_alt_vars(pat, vmap, acc):
    if ((pat is None) or al_eq(pat, True) or numberp(pat) or stringp(pat)):
        return acc
    elif symbolp(pat):
        if (al_eq(pat, sym("_")) or
            ((not (vmap is None)) and (pat in vmap) and (al_at(vmap.get(pat), 2) is None))):
            return acc
        else:
            return map_put(acc, pat, True)
    elif (pairp(pat) and al_truthy(xal_proper_list_p(pat)) and symbolp(head(pat))):
        if (al_eq(head(pat), sym("quote")) or al_eq(head(pat), sym("__xa_vec_lit"))):
            return acc
        elif al_eq(head(pat), sym("or")):
            if pairp(tail(pat)):
                return xal_or_alt_vars(head(tail(pat)), vmap, acc)
            else:
                return acc
        else:
            return xal_or_alt_vars_list(tail(pat), vmap, acc)
    else:
        return acc

# Folds `xal-or-alt-vars` over the sub-patterns of a compound pattern.
def xal_or_alt_vars_list(pats, vmap, acc):
    if pairp(pats):
        return xal_or_alt_vars_list(tail(pats), vmap, xal_or_alt_vars(head(pats), vmap, acc))
    else:
        return acc

# Tests whether every key of a variable list is present in a variable map.
def xal_keys_in_p(ks, m):
    if (ks is None):
        return True
    elif (head(ks) in m):
        return xal_keys_in_p(tail(ks), m)
    else:
        return None

# Rejects an empty `(or)` and `or` alternatives that bind different variables (the compiler's compile errors), so
# an alternative's body can never silently read an outer binding.
def xal_check_or_alts_sym(arms, vmap):
    if (arms is None):
        return cons(None, "Match error: invalid or-pattern")
    else:
        ref = xal_or_alt_vars(head(arms), vmap, {})
        return xal_check_or_alts_sym_loop(tail(arms), vmap, ref)

# Compares each remaining `or` alternative's bound-variable set with the first alternative's.
def xal_check_or_alts_sym_loop(arms, vmap, ref):
    if (arms is None):
        return cons(True, None)
    else:
        vs = xal_or_alt_vars(head(arms), vmap, {})
        if (al_num_eq(al_len(vs), al_len(ref)) and al_truthy(xal_keys_in_p(map_keys(vs), ref))):
            return xal_check_or_alts_sym_loop(tail(arms), vmap, ref)
        else:
            return cons(None, "Match error: or-pattern alternatives must bind identical variables")

# Checks a sequence of sub-patterns for duplicate variable bindings after Lean identifier sanitization.
def xal_check_dup_pvars_list(pats, seen, vmap, smap):
    if (pats is None):
        return cons(True, seen)
    else:
        return xal_let_ok(
            (r(xal_check_dup_pvars_pat(head(pats), seen, vmap, smap)))(),
            xal_check_dup_pvars_list(tail(pats), r, vmap, smap)
        )

# Rejects duplicate pattern variables (including post-sanitization Lean ident collisions) within a single `match` pattern.
def xal_check_dup_pvars_pat(pat, seen, vmap, smap):
    if ((pat is None) or al_eq(pat, True) or numberp(pat) or stringp(pat)):
        return cons(True, seen)
    elif symbolp(pat):
        if (al_eq(pat, sym("_")) or
            ((not (vmap is None)) and (pat in vmap) and (al_at(vmap.get(pat), 2) is None))):
            return cons(True, seen)
        else:
            lid = xal_lean_ident(pat)
            if (lid in seen):
                return cons(
                    None,
                    ("Match error: duplicate pattern variable '" + str(pat) + "' (Lean ident '" + lid + "')")
                )
            else:
                return cons(True, map_put(seen, lid, str(pat)))
    elif (pairp(pat) and al_truthy(xal_proper_list_p(pat)) and symbolp(head(pat))):
        hd = head(pat)
        args = tail(pat)
        if (al_eq(hd, sym("quote")) or al_eq(hd, sym("__xa_vec_lit"))):
            return cons(True, seen)
        elif al_eq(hd, sym("or")):
            return xal_let_ok(
                (_sym(xal_check_or_alts_sym(args, vmap)))(),
                xal_check_dup_pvars_or(args, seen, vmap, smap)
            )
        else:
            return xal_check_dup_pvars_list(args, seen, vmap, smap)
    else:
        return cons(True, seen)

# Flattens `(or ...)` patterns in `match` clauses into `(vec pat has-guard from-or)` entries for exhaustiveness checking.
def xal_expand_match_clauses_chk_work(work, acc):
    if (work is None):
        return cons(True, reverse(acc))
    else:
        item = head(work)
        cl = al_at(item, 0)
        from_or = al_at(item, 1)
        sr = xal_split_match_clause(cl)
        if (al_at(sr, 0) is None):
            return cons(None, None)
        else:
            pat = al_at(sr, 1)
            hasg = al_at(sr, 2)
            top_or = (
                (xaln_tag_p(pat, sym("or")) if al_truthy(xal_proper_list_p(pat)) else None)
                if pairp(pat)
                else None
            )
            nested_or = (xal_pat_has_or_p(pat) if (not al_truthy(top_or)) else None)
            if (al_truthy(top_or) or al_truthy(nested_or)):
                alts = (tail(pat) if al_truthy(top_or) else xal_dist_pat_or(pat, 64))
                if (alts is None):
                    return cons(None, None)
                else:
                    return xal_expand_match_clauses_chk_work(xal_match_expand_or_tagged_rev(reverse(alts), tail(cl), tail(work)), acc)
            else:
                return xal_expand_match_clauses_chk_work(tail(work), cons([pat, hasg, from_or], acc))

# Tags and expands raw `match` clauses before running the static exhaustiveness check.
def xal_expand_match_clauses_chk(clauses, acc):
    return xal_expand_match_clauses_chk_work(xal_tag_match_clauses(clauses, None, None), acc)

# Tests whether a pattern matches a literal boolean (`t`, `nil`, `'t`, or `'nil`).
def xal_pat_bool_lit_p(pat):
    return (
        True
        if (pat is None)
        else (
            True
            if al_eq(pat, True)
            else (
                (
                    (
                        (
                            al_bool(al_num_eq(xal_proper_list_len(pat), 2)) and
                            (al_bool((head(tail(pat)) is None)) or al_eq(head(tail(pat)), True))
                        )
                        if al_truthy(xaln_tag_p(pat, sym("quote")))
                        else None
                    )
                    if al_truthy(xal_proper_list_p(pat))
                    else None
                )
                if pairp(pat)
                else None
            )
        )
    )

# Structural pattern heads the AVal model lowers itself; they are never ADT constructors, so an unknown-head
# check must not flag them.
def xal_pat_builtin_head_p(hd):
    return (
        al_eq(hd, sym("quote")) or
        (
            al_eq(hd, sym("__xa_vec_lit")) or
            (
                al_eq(hd, sym("or")) or
                (al_eq(hd, sym("list")) or (al_eq(hd, sym("cons")) or al_eq(hd, sym("vec"))))
            )
        )
    )

# Validates one `match` pattern head against the declared `data` constructor table (existence and field arity),
# mirroring the macro expander so a source the Alien compiler refuses cannot be extracted at all.
def xal_check_one_adt_pat(pat, has_adt, vmap, smap):
    if (vmap is None):
        return cons(True, None)
    elif (symbolp(pat) and
        (not (pat is None)) and
        (not al_eq(pat, True)) and
        (not al_eq(pat, sym("_"))) and
        (not al_eq(pat, sym("else"))) and
        (pat in vmap) and
        (not (al_at(vmap.get(pat), 2) is None))):
        return cons(
            None,
            ("Lean verify error: match variant " + str(pat) + " expects " + str(xal_proper_list_len(al_at(vmap.get(pat), 2))) + " fields, got 0")
        )
    elif (pairp(pat) and
        al_truthy(xal_proper_list_p(pat)) and
        symbolp(head(pat)) and
        (head(pat) in vmap)):
        k = xal_proper_list_len(al_at(vmap.get(head(pat)), 2))
        got = xal_proper_list_len(tail(pat))
        if al_num_eq(got, k):
            return cons(True, None)
        else:
            return cons(
                None,
                ("Lean verify error: match variant " + str(head(pat)) + " expects " + str(k) + " fields, got " + str(got))
            )
    elif (al_truthy(has_adt) and
        pairp(pat) and
        al_truthy(xal_proper_list_p(pat)) and
        symbolp(head(pat)) and
        (not al_truthy(xal_pat_builtin_head_p(head(pat)))) and
        ((smap is None) or (not (head(pat) in smap)))):
        return cons(None, ("Lean verify error: unknown match constructor " + str(head(pat))))
    else:
        return cons(True, None)

# Audits every expanded `match` arm, including arms earlier clauses already make unreachable, so a malformed or
# wrong-arity constructor pattern fails closed instead of being silently dropped from the emitted Lean match.
def xal_check_adt_pat_wf(items, has_adt, vmap, smap):
    if (items is None):
        return cons(True, None)
    else:
        r = xal_check_one_adt_pat(al_at(head(items), 0), has_adt, vmap, smap)
        if (head(r) is None):
            return r
        else:
            return xal_check_adt_pat_wf(tail(items), has_adt, vmap, smap)

# Identifies the parent `data` type name if a pattern matches a declared ADT constructor.
def xal_pat_adt_type(pat, vmap):
    if (symbolp(pat) and (not (vmap is None)) and (pat in vmap) and (al_at(vmap.get(pat), 2) is None)):
        return al_at(vmap.get(pat), 0)
    elif (pairp(pat) and
        al_truthy(xal_proper_list_p(pat)) and
        symbolp(head(pat)) and
        (not (vmap is None)) and
        (head(pat) in vmap)):
        return al_at(vmap.get(head(pat)), 0)
    else:
        return None

# Walks expanded `match` arms to enforce exhaustiveness for ADTs (including nested multi-field ADTs), booleans, and `:when`-guarded matches.
def xal_match_exhaust_step(cls, has_adt, cov_wild, ung_bt, ung_bf, saw_guard, prev_cov, adt_type, mixed_adt, ung_adts, ung_pats, only_bool, tenv):
    if (cls is None):
        vmap = xal_tenv_vmap(tenv)
        dmap = xal_tenv_dmap(tenv)
        adt_cov = (
            (
                (
                    (
                        al_or(
                            xal_all_variants_covered_p(al_at(dmap.get(adt_type), 1), ung_adts),
                            lambda: xal_adt_pats_exhaustive_p(adt_type, reverse(ung_pats), tenv)
                        )
                        if (adt_type in dmap)
                        else None
                    )
                    if (not (dmap is None))
                    else None
                )
                if (not al_truthy(mixed_adt))
                else None
            )
            if (not (adt_type is None))
            else None
        )
        bool_cov = ((ung_bf if al_truthy(ung_bt) else None) if al_truthy(only_bool) else None)
        if al_truthy(saw_guard):
            if (al_truthy(cov_wild) or al_truthy(adt_cov) or al_truthy(bool_cov)):
                return cons(True, None)
            else:
                return cons(None, "Lean verify error: non-exhaustive match (guarded arm requires unguarded fallback)")
        elif (al_truthy(has_adt) and (not al_truthy(cov_wild)) and (not al_truthy(adt_cov))):
            return cons(None, "Lean verify error: non-exhaustive ADT match")
        elif (al_truthy(only_bool) and
            (al_truthy(ung_bt) or al_truthy(ung_bf)) and
            (not al_truthy(cov_wild)) and
            (not al_truthy(bool_cov))):
            return cons(None, "Lean verify error: non-exhaustive Bool match")
        else:
            return cons(True, None)
    else:
        item = head(cls)
        pat = al_at(item, 0)
        hasg = al_at(item, 1)
        from_or = al_at(item, 2)
        is_or_t_else = (xal_pat_or_lit_t_p(pat) if al_truthy(from_or) else None)
        if (al_truthy(has_adt) and al_truthy(is_or_t_else)):
            return cons(None, "Lean verify error: t inside (or ...) is not an ADT wildcard")
        else:
            is_last = al_bool((tail(cls) is None))
            vmap = xal_tenv_vmap(tenv)
            dmap = xal_tenv_dmap(tenv)
            irref = (None if al_truthy(is_or_t_else) else xal_pat_irrefutable_p(pat, tenv))
            atp = xal_pat_adt_type(pat, vmap)
            nadt = (atp if (adt_type is None) else adt_type)
            nmixed = (
                mixed_adt
                if al_truthy(mixed_adt)
                else (
                    al_bool((not (adt_type is None))) and
                    (al_bool((not (atp is None))) and al_bool((not al_eq(adt_type, atp))))
                )
            )
            adt_done = (
                (
                    (
                        (
                            al_or(
                                xal_all_variants_covered_p(al_at(dmap.get(nadt), 1), ung_adts),
                                lambda: xal_adt_pats_exhaustive_p(nadt, reverse(ung_pats), tenv)
                            )
                            if (nadt in dmap)
                            else None
                        )
                        if (not (dmap is None))
                        else None
                    )
                    if (not al_truthy(nmixed))
                    else None
                )
                if (not (nadt is None))
                else None
            )
            now_prev = (
                prev_cov
                if al_truthy(prev_cov)
                else (
                    cov_wild
                    if al_truthy(cov_wild)
                    else (
                        adt_done
                        if al_truthy(adt_done)
                        else ((ung_bf if al_truthy(ung_bt) else None) if al_truthy(only_bool) else None)
                    )
                )
            )
            if al_truthy(hasg):
                if (al_truthy(is_last) and (not al_truthy(now_prev))):
                    return cons(None, "Lean verify error: non-exhaustive match (guarded arm requires unguarded fallback)")
                else:
                    nb = ((irref if al_truthy(irref) else xal_pat_bool_lit_p(pat)) if al_truthy(only_bool) else None)
                    return xal_match_exhaust_step(tail(cls), has_adt, cov_wild, ung_bt, ung_bf, True, now_prev, nadt, nmixed, ung_adts, ung_pats, nb, tenv)
            else:
                is_wc = (
                    irref
                    if al_truthy(irref)
                    else ((al_bool((not al_truthy(from_or))) and al_eq(pat, True)) if al_truthy(has_adt) else None)
                )
                bl = xal_pat_bool_lit(pat)
                nbt = (ung_bt if al_truthy(ung_bt) else al_eq(bl, sym("bool_true")))
                nbf = (ung_bf if al_truthy(ung_bf) else al_eq(bl, sym("bool_false")))
                cv = xal_pat_top_ctor_covered(pat, tenv)
                nuadts = (ung_adts if (cv is None) else map_put(ung_adts, cv, True))
                nb = ((is_wc if al_truthy(is_wc) else al_bool((not (bl is None)))) if al_truthy(only_bool) else None)
                return xal_match_exhaust_step(tail(cls), has_adt, (cov_wild if al_truthy(cov_wild) else is_wc), nbt, nbf, saw_guard, now_prev, nadt, nmixed, nuadts, cons(pat, ung_pats), nb, tenv)

# Proves two patterns can never match the same value (different constructors, literals or vector arities at some
# common position); nil means they may overlap.
def xal_pats_disjoint_p(p1, p2, vmap):
    c1 = xal_pat_ctor_name(p1, vmap)
    c2 = xal_pat_ctor_name(p2, vmap)
    if ((not (c1 is None)) and (not (c2 is None))):
        if al_eq(c1, c2):
            return (
                (xal_pats_disjoint_list_p(tail(p1), tail(p2), vmap) if pairp(p2) else None)
                if pairp(p1)
                else None
            )
        else:
            return True
    elif (numberp(p1) and numberp(p2)):
        return al_bool((not al_equal(p1, p2)))
    elif (stringp(p1) and stringp(p2)):
        return al_bool((not al_equal(p1, p2)))
    elif (((p1 is None) and al_eq(p2, True)) or (al_eq(p1, True) and (p2 is None))):
        return True
    elif (pairp(p1) and
        pairp(p2) and
        al_eq(head(p1), sym("cons")) and
        al_eq(head(p2), sym("cons")) and
        al_num_eq(xal_proper_list_len(p1), 3) and
        al_num_eq(xal_proper_list_len(p2), 3)):
        return xal_pats_disjoint_list_p(tail(p1), tail(p2), vmap)
    elif (pairp(p1) and
        pairp(p2) and
        al_eq(head(p1), sym("vec")) and
        al_eq(head(p2), sym("vec")) and
        al_truthy(xal_proper_list_p(p1)) and
        al_truthy(xal_proper_list_p(p2))):
        if al_num_eq(xal_proper_list_len(p1), xal_proper_list_len(p2)):
            return xal_pats_disjoint_list_p(tail(p1), tail(p2), vmap)
        else:
            return True
    elif (pairp(p1) and
        pairp(p2) and
        al_eq(head(p1), sym("list")) and
        al_eq(head(p2), sym("list")) and
        al_truthy(xal_proper_list_p(p1)) and
        al_truthy(xal_proper_list_p(p2))):
        if al_num_eq(xal_proper_list_len(p1), xal_proper_list_len(p2)):
            return xal_pats_disjoint_list_p(tail(p1), tail(p2), vmap)
        else:
            return True
    elif ((al_truthy(xal_pat_seq_kind_p(p1, sym("list"))) and
            al_truthy(xal_pat_seq_kind_p(p2, sym("vec")))) or
        (al_truthy(xal_pat_seq_kind_p(p1, sym("vec"))) and
            al_truthy(xal_pat_seq_kind_p(p2, sym("list"))))):
        return True
    else:
        return None

# Classifies a pattern as matching only lists (`cons`/`list`) or only vectors (`vec`), so the two never overlap.
def xal_pat_seq_kind_p(p, kind):
    return (
        (
            (
                al_eq(head(p), sym("vec"))
                if al_eq(kind, sym("vec"))
                else (al_eq(head(p), sym("cons")) or al_eq(head(p), sym("list")))
            )
            if symbolp(head(p))
            else None
        )
        if pairp(p)
        else None
    )

# Tests whether some pair of corresponding sub-patterns is disjoint.
def xal_pats_disjoint_list_p(ps1, ps2, vmap):
    if ((not pairp(ps1)) or (not pairp(ps2))):
        return None
    elif al_truthy(xal_pats_disjoint_p(head(ps1), head(ps2), vmap)):
        return True
    else:
        return xal_pats_disjoint_list_p(tail(ps1), tail(ps2), vmap)

# Returns the ADT constructor a pattern requires (nullary symbol or constructor head), or nil.
def xal_pat_ctor_name(pat, vmap):
    if (vmap is None):
        return None
    elif (symbolp(pat) and (not (pat is None)) and (pat in vmap) and (al_at(vmap.get(pat), 2) is None)):
        return pat
    elif (pairp(pat) and symbolp(head(pat)) and (head(pat) in vmap)):
        return head(pat)
    else:
        return None

# Tests whether an alternative is disjoint from every alternative in a list.
def xal_pat_disjoint_all_p(p, ps, vmap):
    if (ps is None):
        return True
    elif al_truthy(xal_pats_disjoint_p(p, head(ps), vmap)):
        return xal_pat_disjoint_all_p(p, tail(ps), vmap)
    else:
        return None

# Tests whether the alternatives of an `or` pattern are pairwise disjoint.
def xal_or_alts_disjoint_p(alts, vmap):
    if (alts is None):
        return True
    elif al_truthy(xal_pat_disjoint_all_p(head(alts), tail(alts), vmap)):
        return xal_or_alts_disjoint_p(tail(alts), vmap)
    else:
        return None

# A guarded `or` arm tests its guard only with the first matching alternative (the per-alternative expansion would
# retry later ones), so a variable-binding guarded `or` must have pairwise disjoint alternatives or fail closed.
def xal_check_guarded_or(pat, hasg, vmap):
    if (al_truthy(hasg) and
        pairp(pat) and
        al_truthy(xal_proper_list_p(pat)) and
        al_truthy(xaln_tag_p(pat, sym("or"))) and
        (al_len(xal_or_alt_vars(pat, vmap, {})) > 0) and
        (not al_truthy(xal_or_alts_disjoint_p(tail(pat), vmap)))):
        return cons(
            None,
            "Lean verify error: guarded or-pattern alternatives that bind variables must be disjoint"
        )
    else:
        return cons(True, None)

# Checks every arm of a `match` for duplicate pattern variables and queues guards and bodies for nested match checks.
def xal_check_match_dups_clauses(clauses, vmap, smap, stk, tenv):
    if (clauses is None):
        return cons(True, stk)
    else:
        cl = head(clauses)
        if (not pairp(cl)):
            return xal_check_match_dups_clauses(tail(clauses), vmap, smap, stk, tenv)
        else:
            sr = xal_split_match_clause(cl)
            pat = (al_at(sr, 1) if al_truthy(al_at(sr, 0)) else head(cl))
            hasg = (al_at(sr, 2) if al_truthy(al_at(sr, 0)) else None)
            guard = al_at(sr, 3)
            body = (al_at(sr, 4) if al_truthy(al_at(sr, 0)) else tail(cl))
            return xal_let_ok(
                (pr(xal_check_dup_pvars_pat(pat, {}, vmap, smap)))(),
                (
                    lambda stk0:
                        (
                            lambda stk1:
                                xal_check_match_dups_clauses(tail(clauses), vmap, smap, stk1, tenv)
                        )((xal_rev_append(body, stk0) if al_truthy(xal_proper_list_p(body)) else stk0))
                )((cons(guard, stk) if al_truthy(hasg) else stk))
            )

# Iteratively audits all `match` expressions in a worklist for exhaustiveness and duplicate pattern variables.
def xal_check_match_dups_loop(stk, tenv):
    if (stk is None):
        return cons(True, None)
    else:
        expr = head(stk)
        rem = tail(stk)
        if (not pairp(expr)):
            return xal_check_match_dups_loop(rem, tenv)
        else:
            hd = head(expr)
            vmap = xal_tenv_vmap(tenv)
            smap = xal_tenv_smap(tenv)
            if (not symbolp(hd)):
                stk1 = (xal_rev_append(expr, rem) if al_truthy(xal_proper_list_p(expr)) else rem)
                return xal_check_match_dups_loop(stk1, tenv)
            elif (al_eq(hd, sym("quote")) or al_eq(hd, sym("__xa_vec_lit"))):
                return xal_check_match_dups_loop(rem, tenv)
            elif ((al_eq(hd, sym("let")) or al_eq(hd, sym("par-let")) or al_eq(hd, sym("let*"))) and
                pairp(tail(expr))):
                binds = head(tail(expr))
                body = tail(tail(expr))
                stk1 = (xal_rev_append(body, rem) if al_truthy(xal_proper_list_p(body)) else rem)
                stk2 = (xal_push_bind_vals(binds, stk1) if al_truthy(xal_proper_list_p(binds)) else stk1)
                return xal_check_match_dups_loop(stk2, tenv)
            elif ((al_eq(hd, sym("mv-let")) or al_eq(hd, sym("bind"))) and
                pairp(tail(expr)) and
                pairp(tail(tail(expr)))):
                stk1 = (
                    xal_rev_append(tail(tail(expr)), rem)
                    if al_truthy(xal_proper_list_p(tail(tail(expr))))
                    else rem
                )
                return xal_check_match_dups_loop(stk1, tenv)
            elif (al_eq(hd, sym("lambda")) and pairp(tail(expr)) and pairp(tail(tail(expr)))):
                rest = tail(tail(expr))
                body = (
                    tail(tail(rest))
                    if (pairp(rest) and
                        al_truthy(xal_arrow_sym_p(head(rest))) and
                        pairp(tail(rest)) and
                        pairp(tail(tail(rest))))
                    else rest
                )
                stk1 = (xal_rev_append(body, rem) if al_truthy(xal_proper_list_p(body)) else rem)
                return xal_check_match_dups_loop(stk1, tenv)
            elif (al_eq(hd, sym("match")) and al_truthy(xal_proper_list_p(expr)) and pairp(tail(expr))):
                cls = tail(tail(expr))
                er = xal_expand_match_clauses_chk(cls, None)
                if (head(er) is None):
                    return cons(None, "Lean verify error: malformed match clause")
                else:
                    hadt = xal_match_has_adt_p(cls, vmap)
                    return xal_let_ok(
                        (wfr(
                            (
                                cons(True, None)
                                if al_truthy(xal_t18a_typed_cls_p(cls))
                                else xal_check_adt_pat_wf(tail(er), hadt, vmap, smap)
                            )
                        ))(
                            exr(
                                (
                                    cons(True, None)
                                    if al_truthy(xal_t18a_typed_cls_p(cls))
                                    else xal_match_exhaust_step(tail(er), hadt, None, None, None, None, None, None, None, {}, None, True, tenv)
                                )
                            )
                        ),
                        (
                            lambda stk1:
                                xal_let_ok(
                                    (cr(xal_check_match_dups_clauses(cls, vmap, smap, stk1, tenv)))(),
                                    xal_check_match_dups_loop(cr, tenv)
                                )
                        )(cons(head(tail(expr)), rem))
                    )
            else:
                stk1 = (xal_rev_append(tail(expr), rem) if al_truthy(xal_proper_list_p(tail(expr))) else rem)
                return xal_check_match_dups_loop(stk1, tenv)

# Collects all pure function bodies, contracts, law sides, and top-level expressions into a uniform audit worklist.
def xal_collect_match_stk_loop(forms, tmap, acc):
    if (forms is None):
        return acc
    else:
        f = head(forms)
        drec = xal_parse_defun_form_with(f, tmap)
        if (not (drec is None)):
            if al_eq(al_at(drec, 9), sym("effect")):
                return xal_collect_match_stk_loop(tail(forms), tmap, acc)
            else:
                acc1 = xal_rev_append(
                    al_at(drec, 6),
                    xal_rev_append(al_at(drec, 7), xal_rev_append(al_at(drec, 8), xal_rev_append(al_at(drec, 2), acc)))
                )
                return xal_collect_match_stk_loop(tail(forms), tmap, acc1)
        elif ((not (xal_parse_defstruct_form_with(f, tmap) is None)) or
            (not (xal_parse_data_form(f) is None)) or
            (pairp(f) and
                (al_truthy(xaln_tag_p(f, sym("export"))) or
                    al_truthy(xaln_tag_p(f, sym("type"))) or
                    al_truthy(xaln_tag_p(f, sym("extern-c"))) or
                    al_truthy(xaln_tag_p(f, sym("export-c")))))):
            return xal_collect_match_stk_loop(tail(forms), tmap, acc)
        elif (pairp(f) and
            (al_truthy(xaln_tag_p(f, sym("law"))) or
                al_truthy(xaln_tag_p(f, sym("bidi-law"))) or
                al_truthy(xaln_tag_p(f, sym("verify-theorem")))) and
            (xal_proper_list_len(f) >= 5) and
            symbolp(head(tail(f)))):
            return xal_collect_match_stk_loop(tail(forms), tmap, cons(nth(3, f), cons(nth(4, f), acc)))
        else:
            return xal_collect_match_stk_loop(tail(forms), tmap, cons(f, acc))

# Top-level entry running pattern-variable uniqueness and match-exhaustiveness audits across a whole program.
def xal_check_match_dups_forms(forms, tmap, tenv):
    return xal_check_match_dups_loop(xal_collect_match_stk_loop(forms, tmap, None), tenv)

# Ensures a list of parameter, field, or law variable symbols remains pairwise distinct after Lean identifier sanitization.
def xal_check_unique_sanitized_syms(syms, seen, ctx):
    if (syms is None):
        return cons(True, None)
    else:
        s = head(syms)
        lid = xal_lean_ident(s)
        if (lid in seen):
            return cons(
                None,
                ("Lean identifier collision in " + ctx + ": '" + str(s) + "' -> '" + lid + "' (conflicts with '" + str(seen.get(lid)) + "')")
            )
        else:
            return xal_check_unique_sanitized_syms(tail(syms), map_put(seen, lid, s), ctx)

# Registers a sanitized top-level Lean name and rejects collisions with earlier top-level or generated sibling names.
def xal_reg_top_name(lid, desc, seen_top, seen_sibs):
    if (lid in seen_top):
        return cons(
            None,
            ("Lean identifier collision: '" + lid + "' (" + desc + " conflicts with " + seen_top.get(lid) + ")")
        )
    elif ((not (seen_sibs is None)) and (lid in seen_sibs)):
        return cons(
            None,
            ("Lean identifier collision: '" + lid + "' (" + desc + " conflicts with generated " + seen_sibs.get(lid) + ")")
        )
    else:
        return cons(True, map_put(seen_top, lid, desc))

# Verifies that every generated struct getter and `-with-` updater sanitizes to a unique top-level Lean name.
def xal_check_struct_op_names(sn, fields, seen_top):
    if (fields is None):
        return cons(True, seen_top)
    else:
        fn = head(fields)
        an = xal_lean_ident(xal_struct_op_sym_get(sn, fn))
        un = xal_lean_ident(xal_struct_op_sym_set(sn, fn))
        sl = xal_lean_ident(sn)
        fl = xal_lean_ident(fn)
        return xal_let_ok(
            (r1(xal_reg_top_name(an, ("struct accessor " + sl + "." + fl), seen_top, None)))(r2(xal_reg_top_name(un, ("struct updater " + sl + "." + fl), r1, None))),
            xal_check_struct_op_names(sn, tail(fields), r2)
        )

# Checks that all ADT constructor names and their field names stay collision-free after Lean sanitization,
# registering each variant name in `seen-top` so collisions with `def` or struct ops fail closed.
def xal_check_variants_sanitized(tname, vs, seen_vars, seen_top):
    if (vs is None):
        return [True, seen_vars, seen_top]
    else:
        v = head(vs)
        vn = al_at(v, 0)
        lv = xal_lean_variant_ident(vn)
        if (lv in seen_vars):
            prev = seen_vars.get(lv)
            return [
                None,
                ("Lean identifier collision for data variant '" + str(vn) + "' -> '" + lv + "' (conflicts with '" + str(tail(prev)) + "' in " + str(head(prev)) + ")"),
                None
            ]
        else:
            return xal_let_ok_or(
                xal_fail_vec3,
                (_fr(xal_check_unique_sanitized_syms(al_at(v, 1), {}, ("variant " + str(vn) + " field"))))(top1(xal_reg_top_name(lv, ("data variant " + str(vn) + " of " + str(tname)), seen_top, None))),
                xal_check_variants_sanitized(tname, tail(vs), map_put(seen_vars, lv, cons(tname, vn)), top1)
            )

# Audits all struct and data declarations for post-sanitization collisions among types, variants, fields, and struct ops.
def xal_check_tdecls_collisions(tdecls, seen_types, seen_vars, seen_top):
    if (tdecls is None):
        return [True, seen_top]
    else:
        td = head(tdecls)
        kind = head(td)
        rec = tail(td)
        tn = al_at(rec, 0)
        lt = xal_lean_type_ident(tn)
        if ((lt in seen_types) or (lt in seen_top)):
            return [None, ("Lean identifier collision for type '" + str(tn) + "' -> '" + lt + "'"), None]
        else:
            st1 = map_put(seen_types, lt, tn)
            top1 = map_put(seen_top, lt, ("type " + str(tn)))
            if al_eq(kind, sym("data")):
                vr = xal_check_variants_sanitized(tn, al_at(rec, 1), seen_vars, top1)
                if (al_at(vr, 0) is None):
                    return vr
                else:
                    return xal_check_tdecls_collisions(tail(tdecls), st1, al_at(vr, 1), al_at(vr, 2))
            else:
                fields = al_at(rec, 1)
                return xal_let_ok_or(
                    xal_fail_vec3,
                    (fr(xal_check_unique_sanitized_syms(fields, {}, ("struct " + str(tn) + " field"))))(),
                    (
                        lambda mk_ln:
                            (
                                lambda p_ln:
                                    xal_let_ok_or(
                                        xal_fail_vec3,
                                        (r1(xal_reg_top_name(mk_ln, ("struct " + mk_ln), top1, None)))(
                                            r2(xal_reg_top_name(p_ln, ("struct " + p_ln), r1, None)),
                                            r3(xal_check_struct_op_names(tn, fields, r2))
                                        ),
                                        xal_check_tdecls_collisions(tail(tdecls), st1, seen_vars, r3)
                                    )
                            )(xal_lean_ident(xal_struct_op_sym_pred(tn)))
                    )(xal_lean_ident(xal_struct_op_sym_make(tn)))
                )

# Reserves a generated `_int`, `_typed`, or `_spec` sibling identifier and rejects clashes with any declaration.
def xal_reg_sibling_name(sib, desc, seen_top, seen_sibs):
    if (sib in seen_top):
        return cons(
            None,
            ("Lean identifier collision: generated " + desc + " '" + sib + "' conflicts with " + seen_top.get(sib))
        )
    elif (sib in seen_sibs):
        return cons(
            None,
            ("Lean identifier collision: generated " + desc + " '" + sib + "' conflicts with " + seen_sibs.get(sib))
        )
    else:
        return cons(True, map_put(seen_sibs, sib, desc))

# Checks all functions for parameter shadowing of `t`, duplicate sanitized params, and top-level/sibling name clashes.
def xal_check_defuns_collisions(defuns, seen_top, seen_sibs):
    if (defuns is None):
        return [True, seen_top, seen_sibs]
    else:
        d = head(defuns)
        nm = al_at(d, 0)
        lname = xal_lean_ident(nm)
        params = al_at(d, 1)
        return xal_let_ok_or(
            xal_fail_vec3,
            (pr(
                (
                    cons(None, ("Lean verify error: parameter shadows t in " + str(nm)))
                    if al_truthy(member(True, params))
                    else xal_check_unique_sanitized_syms(params, {}, ("defun " + str(nm) + " parameter"))
                )
            ))(
                top1(xal_reg_top_name(lname, ("defun " + str(nm)), seen_top, seen_sibs)),
                sib1(
                    (
                        xal_reg_sibling_name((lname + "_int"), ("unboxed " + str(nm) + "_int"), top1, seen_sibs)
                        if al_truthy(xal_defun_pure_int_p(d))
                        else cons(True, seen_sibs)
                    )
                ),
                sib2(
                    (
                        xal_reg_sibling_name((lname + "_typed"), ("typed " + str(nm) + "_typed"), top1, sib1)
                        if (((al_at(d, 12) is None) or
                                (not (al_at(d, 6) is None)) or
                                (not (al_at(d, 7) is None)) or
                                (not (al_at(d, 8) is None))) and
                            ((not (al_at(d, 4) is None)) or
                                (not (al_at(d, 6) is None)) or
                                (not (al_at(d, 7) is None)) or
                                (not (al_at(d, 8) is None))))
                        else cons(True, sib1)
                    )
                ),
                sib3(
                    (
                        xal_reg_sibling_name(("__xal_vlen_" + lname), ("vlen lemma __xal_vlen_" + str(nm)), top1, sib2)
                        if (((al_at(d, 12) is None) or
                                (not (al_at(d, 6) is None)) or
                                (not (al_at(d, 7) is None)) or
                                (not (al_at(d, 8) is None))) and
                            (not (xal_packed_vec_type_len(al_at(d, 4)) is None)))
                        else cons(True, sib2)
                    )
                ),
                r3(
                    (
                        xal_reg_sibling_name((lname + "_spec"), ("spec theorem " + str(nm) + "_spec"), top1, sib3)
                        if (not (al_at(d, 7) is None))
                        else cons(True, sib3)
                    )
                )
            ),
            xal_check_defuns_collisions(tail(defuns), top1, r3)
        )

# Checks all `law`/`verify-theorem` names (`law_<id>`) and binder lists for post-sanitization Lean collisions.
def xal_check_laws_collisions(laws, seen_top, seen_sibs):
    if (laws is None):
        return cons(True, None)
    else:
        f = head(laws)
        lnm = nth(1, f)
        vars = nth(2, f)
        lname = ("law_" + xal_lean_ident(lnm))
        r0 = xal_reg_top_name(lname, ("law " + str(lnm)), seen_top, seen_sibs)
        if (head(r0) is None):
            return r0
        elif (al_truthy(xal_proper_list_p(vars)) and al_truthy(xal_all_symbols_p(vars))):
            return xal_let_ok(
                (vr(xal_check_unique_sanitized_syms(vars, {}, ("law " + str(lnm) + " variable"))))(),
                xal_check_laws_collisions(tail(laws), tail(r0), seen_sibs)
            )
        else:
            return xal_check_laws_collisions(tail(laws), tail(r0), seen_sibs)

# The extractor has a first-order model. Resolve lexical call heads before
# recognizing operators so an indirect call cannot be modeled as a builtin.
# Pushes a list of expressions paired with the active lexical variable list onto the first-order scope worklist.
def xal_scope_push(exprs, vars, work):
    if (exprs is None):
        return work
    else:
        return xal_scope_push(tail(exprs), vars, cons(cons(head(exprs), vars), work))

# Queues `let`/`let*` initializer expressions for call-head scope checking, extending lexical vars sequentially for `let*`.
def xal_scope_let(binds, vars, sequential, work):
    if (binds is None):
        return work
    else:
        binding = head(binds)
        vsym = (xal_let_lhs_sym(head(binding)) if pairp(binding) else None)
        next_vars = (cons(vsym, vars) if (al_truthy(sequential) and (not (vsym is None))) else vars)
        return xal_scope_let(tail(binds), next_vars, sequential, cons(cons(head(tail(binding)), vars), work))

# Adds non-wildcard, non-nullary-ctor variables bound by a `match` pattern to the lexical variable list.
def xal_scope_pattern_vars(pat, vars, vmap):
    if (symbolp(pat) and
        (not (pat is None)) and
        (not al_eq(pat, True)) and
        (not al_eq(pat, sym("_"))) and
        (not ((pat in vmap) and (al_at(vmap.get(pat), 2) is None)))):
        return cons(pat, vars)
    elif (pairp(pat) and
        (not al_truthy(xaln_tag_p(pat, sym("quote")))) and
        al_truthy(xal_proper_list_p(pat))):
        return xal_scope_pattern_list(tail(pat), vars, vmap)
    else:
        return vars

# Extends a lexical variable list across a list of `match` sub-patterns.
def xal_scope_pattern_list(pats, vars, vmap):
    if (pats is None):
        return vars
    else:
        return xal_scope_pattern_list(tail(pats), xal_scope_pattern_vars(head(pats), vars, vmap), vmap)

# Queues `case` or `match` arm guards and bodies with their lexical pattern bindings for call-head checking.
def xal_scope_clauses(clauses, kind, vars, vmap, work):
    if (clauses is None):
        return work
    else:
        clause = head(clauses)
        if al_eq(kind, sym("match")):
            sr = xal_split_match_clause(clause)
            pat = (al_at(sr, 1) if al_truthy(al_at(sr, 0)) else head(clause))
            hasg = (al_at(sr, 2) if al_truthy(al_at(sr, 0)) else None)
            guard = al_at(sr, 3)
            body = (al_at(sr, 4) if al_truthy(al_at(sr, 0)) else tail(clause))
            arm_vars = xal_scope_pattern_vars(pat, vars, vmap)
            w1 = (cons(cons(guard, arm_vars), work) if al_truthy(hasg) else work)
            return xal_scope_clauses(tail(clauses), kind, vars, vmap, xal_scope_push(body, arm_vars, w1))
        else:
            return xal_scope_clauses(tail(clauses), kind, vars, vmap, xal_scope_push(tail(clause), vars, work))

# Queues `cond` clauses for scope checking and rejects unbound `else` (Alien `cond` uses `t` as default).
def xal_scope_cond_clauses(clauses, vars, work):
    if (clauses is None):
        return cons(True, work)
    else:
        clause = head(clauses)
        test = head(clause)
        if al_eq(test, True):
            return cons(True, xal_scope_push(tail(clause), vars, work))
        elif (al_eq(test, sym("else")) and (not al_truthy(member(sym("else"), vars)))):
            return cons(None, "Lean verify error: cond requires a binding for else. Use t for the default clause")
        else:
            return xal_scope_cond_clauses(tail(clauses), vars, xal_scope_push(clause, vars, work))

# Rejects indirect calls where a lexically bound variable appears in call-head position (unsupported in first-order model).
def xal_check_call_scope_loop(work, vmap):
    if (work is None):
        return cons(True, None)
    else:
        expr = head(head(work))
        vars = tail(head(work))
        rest = tail(work)
        if vecp(expr):
            return xal_check_call_scope_loop(rest, vmap)
        elif (not pairp(expr)):
            return xal_check_call_scope_loop(rest, vmap)
        else:
            op = head(expr)
            args = tail(expr)
            if al_eq(op, sym("quote")):
                return xal_check_call_scope_loop(rest, vmap)
            elif (al_eq(op, sym("let")) or al_eq(op, sym("par-let")) or al_eq(op, sym("let*"))):
                binds = head(args)
                rhs = xal_scope_let(binds, vars, al_eq(op, sym("let*")), rest)
                next = xal_scope_push(tail(args), xal_bind_names(binds, vars), rhs)
                return xal_check_call_scope_loop(next, vmap)
            elif (al_eq(op, sym("bind")) or al_eq(op, sym("mv-let"))):
                return xal_check_call_scope_loop(xal_scope_push(tail(tail(args)), xal_append_fast(xal_mv_binder_syms(head(args), None), vars), cons(cons(head(tail(args)), vars), rest)), vmap)
            elif al_eq(op, sym("lambda")):
                li = xal_parse_lambda_form(expr)
                if (li is None):
                    return xal_check_call_scope_loop(rest, vmap)
                else:
                    return xal_check_call_scope_loop(xal_scope_push(al_at(li, 4), xal_append_fast(al_at(li, 0), vars), rest), vmap)
            elif (pairp(op) and al_eq(head(op), sym("lambda"))):
                return xal_check_call_scope_loop(cons(cons(op, vars), xal_scope_push(args, vars, rest)), vmap)
            elif al_eq(op, sym("cond")):
                res = xal_scope_cond_clauses(args, vars, rest)
                if al_truthy(head(res)):
                    return xal_check_call_scope_loop(tail(res), vmap)
                else:
                    return res
            elif (al_eq(op, sym("case")) or al_eq(op, sym("match"))):
                return xal_check_call_scope_loop(xal_scope_clauses(tail(args), op, vars, vmap, cons(cons(head(args), vars), rest)), vmap)
            elif (al_truthy(member(op, vars)) and (not al_truthy(xal_pure_special_p(op)))):
                return cons(None, ("Lean verify error: indirect call to local binding " + str(op)))
            else:
                return xal_check_call_scope_loop(xal_scope_push(args, vars, rest), vmap)

# Runs first-order call-head scope auditing across every pure function's body and contracts.
def xal_check_defun_scopes(defuns, vmap):
    if (defuns is None):
        return cons(True, None)
    else:
        d = head(defuns)
        params = al_at(d, 1)
        work = xal_scope_push(al_at(d, 2), params, xal_scope_push(al_at(d, 6), params, xal_scope_push(al_at(d, 7), cons(sym("result"), params), xal_scope_push(al_at(d, 8), params, None))))
        return xal_let_ok(
            (res(xal_check_call_scope_loop(work, vmap)))(),
            xal_check_defun_scopes(tail(defuns), vmap)
        )

# Validates law variable lists and runs first-order call-head scope auditing across both sides of every law.
def xal_check_law_scopes(laws, vmap):
    if (laws is None):
        return cons(True, None)
    else:
        f = head(laws)
        vars = nth(2, f)
        return xal_let_ok(
            (res(
                (
                    xal_check_call_scope_loop(xal_scope_push([nth(3, f), nth(4, f)], vars, None), vmap)
                    if (al_truthy(xal_proper_list_p(vars)) and (not al_truthy(member(True, vars))))
                    else cons(None, "Lean verify error: invalid law variables")
                )
            ))(),
            xal_check_law_scopes(tail(laws), vmap)
        )

# Master hygiene audit checking prelude/type/defun/sibling/law name collisions and lexical call-head shadowing.
def xal_check_lean_collisions(tdecls, defuns, laws, tenv):
    init_top = map_put(map_put({}, "AVal", "prelude type AVal"), "aTrue", "prelude abbrev aTrue")
    tr = xal_check_tdecls_collisions(tdecls, {}, {}, init_top)
    if (al_at(tr, 0) is None):
        return cons(None, al_at(tr, 1))
    else:
        dr = xal_check_defuns_collisions(defuns, al_at(tr, 1), {})
        if (al_at(dr, 0) is None):
            return cons(None, al_at(dr, 1))
        else:
            lr = xal_check_laws_collisions(laws, al_at(dr, 1), al_at(dr, 2))
            vmap = xal_tenv_vmap(tenv)
            return xal_let_ok(
                (dr_scope((lr if (head(lr) is None) else xal_check_defun_scopes(defuns, vmap))))(),
                xal_check_law_scopes(laws, vmap)
            )

# Checks whether an `eq` operand is a runtime immediate literal (nil, t, symbol, or 61-bit fixnum) with portable pointer identity.
def xal_safe_eq_imm_p(e):
    return (
        True
        if (e is None)
        else (
            True
            if al_eq(e, True)
            else al_or(
                xal_safe_const_for_cmp(e, True),
                lambda: (
                    (
                        (
                            (
                                (
                                    lambda q:
                                        (True if (q is None) else (True if symbolp(q) else xal_safe_const_for_cmp(q, True)))
                                )(head(tail(e)))
                                if (tail(tail(e)) is None)
                                else None
                            )
                            if pairp(tail(e))
                            else None
                        )
                        if al_truthy(xaln_tag_p(e, sym("quote")))
                        else None
                    )
                    if pairp(e)
                    else None
                )
            )
        )
    )

# Static literal division/mod by zero & non-immediate eq check across all expressions and contracts
def xal_check_div0_loop(stk):
    if (stk is None):
        return cons(True, None)
    else:
        expr = head(stk)
        rem = tail(stk)
        if vecp(expr):
            return xal_check_div0_loop(rem)
        elif (not pairp(expr)):
            return xal_check_div0_loop(rem)
        else:
            hd = head(expr)
            if (not symbolp(hd)):
                stk1 = (xal_rev_append(expr, rem) if al_truthy(xal_proper_list_p(expr)) else rem)
                return xal_check_div0_loop(stk1)
            elif (al_eq(hd, sym("quote")) or al_eq(hd, sym("__xa_vec_lit"))):
                return xal_check_div0_loop(rem)
            elif ((al_eq(hd, sym("let")) or al_eq(hd, sym("par-let")) or al_eq(hd, sym("let*"))) and
                pairp(tail(expr))):
                binds = head(tail(expr))
                body = tail(tail(expr))
                stk1 = (xal_rev_append(body, rem) if al_truthy(xal_proper_list_p(body)) else rem)
                stk2 = (xal_push_bind_vals(binds, stk1) if al_truthy(xal_proper_list_p(binds)) else stk1)
                return xal_check_div0_loop(stk2)
            elif ((al_eq(hd, sym("mv-let")) or al_eq(hd, sym("bind"))) and
                pairp(tail(expr)) and
                pairp(tail(tail(expr)))):
                stk1 = (
                    xal_rev_append(tail(tail(expr)), rem)
                    if al_truthy(xal_proper_list_p(tail(tail(expr))))
                    else rem
                )
                return xal_check_div0_loop(stk1)
            elif (al_eq(hd, sym("lambda")) and pairp(tail(expr)) and pairp(tail(tail(expr)))):
                rest = tail(tail(expr))
                body = (
                    tail(tail(rest))
                    if (pairp(rest) and
                        al_truthy(xal_arrow_sym_p(head(rest))) and
                        pairp(tail(rest)) and
                        pairp(tail(tail(rest))))
                    else rest
                )
                stk1 = (xal_rev_append(body, rem) if al_truthy(xal_proper_list_p(body)) else rem)
                return xal_check_div0_loop(stk1)
            elif al_eq(hd, sym("cond")):
                return xal_check_div0_loop(xal_push_cond_clauses(tail(expr), rem))
            elif (al_eq(hd, sym("case")) and pairp(tail(expr))):
                scrut = head(tail(expr))
                stk1 = xal_push_case_clauses(tail(tail(expr)), rem)
                return xal_check_div0_loop(cons(scrut, stk1))
            elif (al_eq(hd, sym("match")) and pairp(tail(expr))):
                scrut = head(tail(expr))
                mr = xal_push_match_clauses(tail(tail(expr)), rem)
                stk1 = (tail(mr) if al_truthy(head(mr)) else xal_push_case_clauses(tail(tail(expr)), rem))
                return xal_check_div0_loop(cons(scrut, stk1))
            elif (al_truthy(xal_div_op_p(hd)) and
                al_num_eq(xal_proper_list_len(expr), 3) and
                al_truthy(xal_zero_lit_p(nth(2, expr), xal_fx_div_op_p(hd)))):
                return cons(None, "Lean verify error: division/mod by zero")
            elif (al_eq(hd, sym("eq")) and
                al_num_eq(xal_proper_list_len(expr), 3) and
                (not (al_truthy(xal_safe_eq_imm_p(nth(1, expr))) or al_truthy(xal_safe_eq_imm_p(nth(2, expr)))))):
                return cons(
                    None,
                    "Lean verify error: eq requires at least one immediate literal (sym/nil/t/fixnum); use = or equal"
                )
            else:
                stk1 = (xal_rev_append(tail(expr), rem) if al_truthy(xal_proper_list_p(tail(expr))) else rem)
                return xal_check_div0_loop(stk1)

# Top-level entry running literal div-by-zero and immediate-`eq` checks across all pure forms and contracts.
def xal_check_div0_forms(forms, tmap):
    return xal_check_div0_loop(xal_collect_match_stk_loop(forms, tmap, None))

# Soundness audit for i64-vec-make / i64-vec-ref / i64-vec-set across BOTH typed & untyped defs
# Seeds `vt` with known parameter types, 61-bit fixnum facts, and length-indexed vector lengths for the standalone typed-vector safety audit.
def xal_bind_i64_params_only(params: XalSymlist, ptypes: list[Any], vt: dict[Any, Any], smap, dmap, allow_big: bool) -> dict[Any, Any]:
    if (params is None):
        return vt
    else:
        p = head(params)
        pt = al_list_head_or(ptypes, None)
        k = (None if (pt is None) else xal_type_kind(pt, smap, dmap))
        vt0 = (vt if (k is None) else map_put(vt, p, k))
        vt1 = (xal_vt_mark_exact_int(vt0, p) if (al_eq(k, sym("int")) and al_truthy(xal_int_exact_type_p(pt))) else (xal_vt_mark_fix(vt0, p) if (al_eq(k, sym("int")) and (allow_big is None)) else vt0))
        vlen = (None if (pt is None) else xal_packed_vec_type_len(pt))
        vt2 = (vt1 if (vlen is None) else xal_vt_mark_vlen_exact(vt1, p, vlen))
        return xal_bind_i64_params_only(tail(params), (tail(ptypes) if pairp(ptypes) else None), vt2, smap, dmap, allow_big)

# Seeds length-indexed packed-vector facts for typed `lambda` parameters during the typed-vector safety audit.
# local
def xal_bind_lambda_vlen_params(raw, vt):
    if (raw is None):
        return vt
    else:
        p = head(raw)
        if (pairp(p) and
            al_truthy(xal_proper_list_p(p)) and
            al_num_eq(xal_proper_list_len(p), 2) and
            symbolp(head(p))):
            vl = xal_packed_vec_type_len(head(tail(p)))
            return xal_bind_lambda_vlen_params(tail(raw), (vt if (vl is None) else xal_vt_mark_vlen_exact(vt, head(p), vl)))
        else:
            return xal_bind_lambda_vlen_params(tail(raw), vt)

# Collects all bound variable symbols from a list of `match` sub-patterns so stale `vt` facts can be cleared.
def xal_collect_pat_vars_list(pats, vmap, acc):
    if (pats is None):
        return acc
    else:
        return xal_collect_pat_vars_list(tail(pats), vmap, xal_collect_pat_vars(head(pats), vmap, acc))

# Collects variable symbols introduced by a `match` pattern (skipping wildcards, quotes, and nullary constructors).
def xal_collect_pat_vars(pat, vmap, acc):
    if ((pat is None) or al_eq(pat, True) or numberp(pat) or stringp(pat)):
        return acc
    elif symbolp(pat):
        if (al_eq(pat, sym("_")) or
            ((not (vmap is None)) and (pat in vmap) and (al_at(vmap.get(pat), 2) is None))):
            return acc
        else:
            return cons(pat, acc)
    elif (pairp(pat) and al_truthy(xal_proper_list_p(pat)) and symbolp(head(pat))):
        if (al_truthy(xaln_tag_p(pat, sym("quote"))) or al_eq(head(pat), sym("__xa_vec_lit"))):
            return acc
        else:
            return xal_collect_pat_vars_list(tail(pat), vmap, acc)
    else:
        return acc

# Extracts bare or type-annotated binder symbols from `mv-let`/`bind`/`lambda` parameter lists.
def xal_extract_bind_syms(raw, acc):
    if (raw is None):
        return acc
    else:
        p = head(raw)
        if symbolp(p):
            return xal_extract_bind_syms(tail(raw), cons(p, acc))
        elif (pairp(p) and symbolp(head(p))):
            return xal_extract_bind_syms(tail(raw), cons(head(p), acc))
        else:
            return xal_extract_bind_syms(tail(raw), acc)

# Runs the typed-vector bounds and domain safety audit over a list of expressions.
def xal_check_i64vec_list(exprs, vt, fn_name, vmap):
    if (exprs is None):
        return cons(True, None)
    else:
        return xal_let_ok(
            (r(xal_check_i64vec_expr(head(exprs), vt, fn_name, vmap)))(),
            xal_check_i64vec_list(tail(exprs), vt, fn_name, vmap)
        )

# Infers lightweight `'int`/`'float` result kinds for untyped `let` bindings during the typed-vector safety audit.
def xal_audit_infer_val_kind(rhs, vt):
    if symbolp(rhs):
        return vt.get(rhs)
    elif (pairp(rhs) and al_truthy(xal_proper_list_p(rhs)) and symbolp(head(rhs))):
        hd = head(rhs)
        if (al_eq(hd, sym("f32-vec-ref")) or
            al_eq(hd, sym("f32-vec-dot")) or
            al_eq(hd, sym("f32-vec-sum"))):
            return sym("float")
        elif (al_eq(hd, sym("i32-vec-ref")) or
            al_eq(hd, sym("i32-vec-dot")) or
            al_eq(hd, sym("i32-vec-sum")) or
            al_eq(hd, sym("u8-vec-ref")) or
            al_eq(hd, sym("u8-vec-find")) or
            al_eq(hd, sym("u8-vec-sum")) or
            al_eq(hd, sym("i64-vec-ref")) or
            al_eq(hd, sym("i64-vec-sum")) or
            al_eq(hd, sym("i32-vec-len")) or
            al_eq(hd, sym("u8-vec-len")) or
            al_eq(hd, sym("f32-vec-len")) or
            al_eq(hd, sym("i64-vec-len")) or
            al_eq(hd, sym("+")) or
            al_eq(hd, sym("-")) or
            al_eq(hd, sym("*")) or
            al_eq(hd, sym("/")) or
            al_eq(hd, sym("mod"))):
            return sym("int")
        else:
            return None
    else:
        return None

# Audits `let`/`let*` initializers for safe typed-vector ops while propagating fix61, length, and interval facts.
def xal_check_i64vec_let_binds_in(binds, vt, vt_cur, seq_p, bound_set, fn_name, vmap):
    if (binds is None):
        return cons(True, vt_cur)
    else:
        b = head(binds)
        if (pairp(b) and al_num_eq(xal_proper_list_len(b), 2)):
            ev_vt = (vt_cur if al_truthy(seq_p) else vt)
            vs = (head(b) if symbolp(head(b)) else (head(head(b)) if (pairp(head(b)) and symbolp(head(head(b)))) else None))
            rhs = head(tail(b))
            return xal_let_ok(
                (r(xal_check_i64vec_expr(rhs, ev_vt, fn_name, vmap)))(),
                (
                    lambda vt1:
                        (
                            lambda rk:
                                (
                                    lambda vt1b:
                                        (
                                            lambda vt2:
                                                (
                                                    lambda vt3:
                                                        xal_check_i64vec_let_binds_in(tail(binds), vt, vt3, seq_p, bound_set, fn_name, vmap)
                                                )((vt2 if (vs is None) else xal_vt_bind_i64vec_info_in(vt2, vs, rhs, ev_vt, bound_set)))
                                        )((
                                                xal_vt_mark_fix(vt1b, vs)
                                                if ((not (vs is None)) and al_truthy(xal_fix61_expr_p(rhs, ev_vt)))
                                                else vt1b
                                            ))
                                )((vt1 if (rk is None) else map_put(vt1, vs, rk)))
                        )((None if (vs is None) else xal_audit_infer_val_kind(rhs, ev_vt)))
                )((vt_cur if (vs is None) else xal_vt_clear_nz(vt_cur, vs)))
            )
        else:
            return xal_check_i64vec_let_binds_in(tail(binds), vt, vt_cur, seq_p, bound_set, fn_name, vmap)

# Wrapper around `xal-check-i64vec-let-binds-in` computing the parallel bound-variable set for non-sequential `let`.
def xal_check_i64vec_let_binds(binds, vt, vt_cur, seq_p, fn_name, vmap):
    bound_set = (None if al_truthy(seq_p) else xal_collect_let_bound_set(binds, {}))
    return xal_check_i64vec_let_binds_in(binds, vt, vt_cur, seq_p, bound_set, fn_name, vmap)

# Audits `cond` clauses for typed-vector safety, refining `vt` with each branch predicate and its negation.
def xal_check_i64vec_cond(clauses, vt, fn_name, vmap):
    if (clauses is None):
        return cons(True, None)
    else:
        cl = head(clauses)
        if (not (pairp(cl) and al_truthy(xal_proper_list_p(cl)))):
            return xal_check_i64vec_cond(tail(clauses), vt, fn_name, vmap)
        else:
            test = head(cl)
            body = tail(cl)
            is_else = al_eq(test, True)
            return xal_let_ok(
                (rt((cons(True, None) if al_truthy(is_else) else xal_check_i64vec_expr(test, vt, fn_name, vmap))))(),
                (
                    lambda vt_then:
                        (
                            lambda rb:
                                (rb if (head(rb) is None) else (cons(True, None) if al_truthy(is_else) else xal_check_i64vec_cond(tail(clauses), xal_vt_add_nz_from_pred([sym("not"), test], vt), fn_name, vmap)))
                        )(xal_check_i64vec_list(body, vt_then, fn_name, vmap))
                )((vt if al_truthy(is_else) else xal_vt_add_nz_from_pred(test, vt)))
            )

# Audits `case` and `match` arm guards and bodies for typed-vector safety while clearing shadowed pattern vars.
def xal_check_i64vec_match_clauses(clauses, vt, is_match, fn_name, vmap):
    if (clauses is None):
        return cons(True, None)
    else:
        cl = head(clauses)
        if (not (pairp(cl) and al_truthy(xal_proper_list_p(cl)))):
            return xal_check_i64vec_match_clauses(tail(clauses), vt, is_match, fn_name, vmap)
        elif al_truthy(is_match):
            sr = xal_split_match_clause(cl)
            if (al_at(sr, 0) is None):
                return xal_check_i64vec_match_clauses(tail(clauses), vt, is_match, fn_name, vmap)
            else:
                pat = al_at(sr, 1)
                hasg = al_at(sr, 2)
                guard = al_at(sr, 3)
                body = al_at(sr, 4)
                vt_arm = xal_vt_clear_syms(vt, xal_collect_pat_vars(pat, vmap, None))
                return xal_let_ok(
                    (rg((xal_check_i64vec_expr(guard, vt_arm, fn_name, vmap) if al_truthy(hasg) else cons(True, None))))(),
                    (
                        lambda vt_body:
                            xal_let_ok(
                                (rb(xal_check_i64vec_list(body, vt_body, fn_name, vmap)))(),
                                xal_check_i64vec_match_clauses(tail(clauses), vt, is_match, fn_name, vmap)
                            )
                    )((xal_vt_add_nz_from_pred(guard, vt_arm) if al_truthy(hasg) else vt_arm))
                )
        else:
            return xal_let_ok(
                (rb(xal_check_i64vec_list(tail(cl), vt, fn_name, vmap)))(),
                xal_check_i64vec_match_clauses(tail(clauses), vt, is_match, fn_name, vmap)
            )

