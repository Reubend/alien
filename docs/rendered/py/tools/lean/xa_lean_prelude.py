# [Alien pure view (python) | 129 fns, 0 structs | 0 effectful]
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
def al_list_head_or(xs, d):  # head of list or default when empty
    if xs is None: return d
    if not isinstance(xs, (list, tuple)): raise TypeError("list-head-or: expected list")
    return d if len(xs) == 0 else xs[0]
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Expands type aliases in one type expression with a shared step/node budget, rejecting cycles, arity errors, and DoS blowups.
def xal_ta_expand_type_budget(ty, taenv, subst, active, depth, budget):
    amap = (head(taenv) if pairp(taenv) else taenv)
    tmap = (tail(taenv) if pairp(taenv) else None)
    if (budget <= 0):
        return cons(None, "Type error: type alias expansion limit exceeded")
    elif (depth <= 0):
        return cons(None, "Type error: type alias expansion depth exceeded")
    elif (ty is None):
        return cons(True, cons(None, al_wrap((budget - 1))))
    elif symbolp(ty):
        b1 = al_wrap((budget - 1))
        if ((not (subst is None)) and (ty in subst)):
            val = subst.get(ty)
            b2 = xal_ta_charge_size([val], b1)
            if (b2 < 0):
                return cons(None, "Type error: type alias expansion limit exceeded")
            else:
                return cons(True, cons(val, b2))
        elif ((not (amap is None)) and (ty in amap)):
            arec = amap.get(ty)
            atps = al_at(arec, 1)
            atarget = al_at(arec, 2)
            if (not (atps is None)):
                return cons(
                    None,
                    ("Type error: type alias " + str(ty) + " expects " + str(xal_proper_list_len(atps)) + " type arguments, got 0")
                )
            elif (ty in active):
                return cons(None, ("Type error: cyclic type alias involving " + str(ty)))
            else:
                return xal_ta_expand_type_budget(atarget, taenv, {}, map_put(active, ty, True), al_wrap((depth - 1)), b1)
        else:
            return cons(True, cons(ty, b1))
    elif (pairp(ty) and
        al_truthy(xal_proper_list_p(ty)) and
        symbolp(head(ty)) and
        (not (head(ty) is None)) and
        (not al_truthy(xaln_tag_p(ty, True)))):
        hd = head(ty)
        args = tail(ty)
        n = xal_proper_list_len(args)
        s = xal_unbang_type_str(hd)
        b1 = al_wrap((budget - 1))
        if (al_eq(hd, sym("quote")) or al_truthy(xal_t18_ctr_type_p(ty))):
            return cons(True, cons(ty, b1))
        elif al_truthy(xal_t14_ref_type_p(ty)):
            return xal_let_ok(
                (er(xal_ta_expand_type_budget(head(tail(ty)), taenv, subst, active, depth, b1)))(),
                cons(True, cons(cons(hd, cons(head(er), tail(tail(ty)))), tail(er)))
            )
        elif al_equal(s, "?"):
            if (not al_num_eq(n, 1)):
                return cons(None, ("Type error: nullable type ? expects 1 type argument, got " + str(n)))
            else:
                return xal_let_ok(
                    (er(xal_ta_expand_type_budget(head(args), taenv, subst, active, depth, b1)))(),
                    cons(True, cons(xal_ta_make_opt(head(er)), tail(er)))
                )
        elif al_equal(s, "pid"):
            if (not al_num_eq(n, 1)):
                return cons(None, ("Type error: pid type expects 1 type argument, got " + str(n)))
            else:
                return xal_let_ok(
                    (er(xal_ta_expand_type_budget(head(args), taenv, subst, active, depth, b1)))(),
                    cons(True, cons([sym("pid"), head(er)], tail(er)))
                )
        elif al_equal(s, "or"):
            if (n < 2):
                return cons(None, ("Type error: union type or expects at least 2 type arguments, got " + str(n)))
            else:
                return xal_let_ok(
                    (eargs(xal_ta_expand_type_list_budget(args, taenv, subst, active, depth, b1, None)))(flat(xal_ta_flatten_or(head(eargs), None, None))),
                    (
                        lambda has_nil, mems:
                            (cons(None, "Type error: union type or cannot contain only nil") if (mems is None) else ((
                                cons(True, cons(xal_ta_make_opt(head(mems)), tail(eargs)))
                                if (tail(mems) is None)
                                else cons(True, cons([sym("?"), cons(sym("or"), mems)], tail(eargs)))
                            ) if al_truthy(has_nil) else (cons(True, cons(head(mems), tail(eargs))) if (tail(mems) is None) else cons(True, cons(cons(sym("or"), mems), tail(eargs))))))
                    )(head(flat), tail(flat))
                )
        elif al_equal(s, "tuple"):
            if (n < 1):
                return cons(None, "Type error: tuple type expects at least 1 type argument")
            else:
                return xal_let_ok(
                    (eargs(xal_ta_expand_type_list_budget(args, taenv, subst, active, depth, b1, None)))(),
                    cons(True, cons(cons(hd, head(eargs)), tail(eargs)))
                )
        elif al_equal(s, "values"):
            if (n < 1):
                return cons(None, "Type error: values type expects at least 1 type argument")
            else:
                return xal_let_ok(
                    (eargs(xal_ta_expand_type_list_budget(args, taenv, subst, active, depth, b1, None)))(),
                    cons(True, cons(cons(hd, head(eargs)), tail(eargs)))
                )
        elif al_equal(s, "future"):
            if (not al_num_eq(n, 1)):
                return cons(None, ("Type error: future type expects 1 type argument, got " + str(n)))
            else:
                return xal_let_ok(
                    (er(xal_ta_expand_type_budget(head(args), taenv, subst, active, depth, b1)))(),
                    cons(True, cons([hd, head(er)], tail(er)))
                )
        elif (al_equal(s, "fn") or al_equal(s, "function")):
            if ((al_num_eq(n, 2) or al_num_eq(n, 3)) and al_truthy(xal_proper_list_p(head(args)))):
                return xal_let_ok(
                    (ep(xal_ta_expand_type_list_budget(head(args), taenv, subst, active, depth, b1, None)))(er(xal_ta_expand_type_budget(head(tail(args)), taenv, subst, active, depth, tail(ep)))),
                    (
                        cons(True, cons([hd, head(ep), head(er)], tail(er)))
                        if al_num_eq(n, 2)
                        else (
                            lambda se:
                                (
                                    lambda b2:
                                        (
                                            cons(None, "Type error: type alias expansion limit exceeded")
                                            if (b2 < 0)
                                            else cons(True, cons([hd, head(ep), head(er), se], b2))
                                        )
                                )(xal_ta_charge_size([se], tail(er)))
                        )(xal_ta_subst_eff(nth(2, args), subst))
                    )
                )
            else:
                return cons(None, ("Type error: malformed function type " + format_sexp(ty)))
        elif ((not (subst is None)) and (hd in subst)):
            return cons(None, ("Type error: type parameter " + str(hd) + " cannot take type arguments"))
        elif ((not (amap is None)) and (hd in amap)):
            arec = amap.get(hd)
            atps = al_at(arec, 1)
            atarget = al_at(arec, 2)
            expected = xal_proper_list_len(atps)
            if al_num_eq(expected, 0):
                return cons(None, ("Type error: type alias " + str(hd) + " takes no type arguments"))
            elif (not al_num_eq(n, expected)):
                return cons(
                    None,
                    ("Type error: type alias " + str(hd) + " expects " + str(expected) + " type arguments, got " + str(n))
                )
            elif (hd in active):
                return cons(None, ("Type error: cyclic type alias involving " + str(hd)))
            else:
                return xal_let_ok(
                    (eargs(
                        xal_ta_expand_app_args_budget(
                            args,
                            xal_tmap_entry_from_params(atps),
                            taenv,
                            subst,
                            active,
                            al_wrap((depth - 1)),
                            b1,
                            None
                        )
                    ))(),
                    (
                        lambda subst2:
                            xal_ta_expand_type_budget(atarget, taenv, subst2, map_put(active, hd, True), al_wrap((depth - 1)), tail(eargs))
                    )(xal_ta_bind_subst(atps, head(eargs), {}))
                )
        else:
            ent = (None if (tmap is None) else tmap.get(hd))
            if (pairp(ent) and al_num_eq(n, xal_proper_list_len(ent))):
                return xal_let_ok(
                    (eargs(xal_ta_expand_app_args_budget(args, ent, taenv, subst, active, depth, b1, None)))(),
                    cons(True, cons(cons(hd, xal_t14_store_adt_args(hd, head(eargs), amap)), tail(eargs)))
                )
            else:
                return xal_let_ok(
                    (eargs(xal_ta_expand_type_list_budget(args, taenv, subst, active, depth, b1, None)))(),
                    cons(True, cons(cons(hd, head(eargs)), tail(eargs)))
                )
    else:
        return cons(True, cons(ty, al_wrap((budget - 1))))

# Expands type aliases in one type expression under a fresh 4096-node expansion budget.
def xal_ta_expand_type(ty, amap, subst, active, depth):
    return xal_let_ok(
        (r(xal_ta_expand_type_budget(ty, amap, subst, active, depth, 4096)))(),
        cons(True, head(r))
    )

# Expands type aliases across parameter annotations and refinement predicates of a function or lambda header.
def xal_ta_expand_params(ps, amap, subst, depth, acc):
    if (ps is None):
        return cons(True, reverse(acc))
    elif (not pairp(ps)):
        return cons(True, xal_append_fast(reverse(acc), ps))
    else:
        p = head(ps)
        if (pairp(p) and
            al_truthy(xal_proper_list_p(p)) and
            al_num_eq(xal_proper_list_len(p), 2) and
            symbolp(head(p))):
            return xal_let_ok(
                (et(xal_ta_expand_type(head(tail(p)), amap, subst, {}, depth)))(),
                xal_ta_expand_params(tail(ps), amap, subst, depth, cons([head(p), et], acc))
            )
        elif (pairp(p) and
            al_truthy(xal_proper_list_p(p)) and
            al_num_eq(xal_proper_list_len(p), 3) and
            symbolp(head(p))):
            return xal_let_ok(
                (et(xal_ta_expand_type(head(tail(p)), amap, subst, {}, depth)))(ep(xal_ta_expand_expr(nth(2, p), amap, subst, depth))),
                xal_ta_expand_params(tail(ps), amap, subst, depth, cons([head(p), et, ep], acc))
            )
        else:
            return xal_ta_expand_params(tail(ps), amap, subst, depth, cons(p, acc))

# Expands type aliases inside typed `let`/`let*`/`par-let` bindings and their initializer expressions.
def xal_ta_expand_let_binds(bnds, amap, subst, depth, acc):
    if (bnds is None):
        return cons(True, reverse(acc))
    else:
        b = head(bnds)
        if (pairp(b) and al_truthy(xal_proper_list_p(b)) and al_num_eq(xal_proper_list_len(b), 2)):
            lhs = head(b)
            rhs = head(tail(b))
            return xal_let_ok(
                (elhs(
                    (
                        xal_let_ok(
                            (et(xal_ta_expand_type(head(tail(lhs)), amap, subst, {}, depth)))(),
                            cons(True, [head(lhs), et])
                        )
                        if (pairp(lhs) and
                            al_truthy(xal_proper_list_p(lhs)) and
                            al_num_eq(xal_proper_list_len(lhs), 2) and
                            symbolp(head(lhs)))
                        else cons(True, lhs)
                    )
                ))(erhs(xal_ta_expand_expr(rhs, amap, subst, depth))),
                xal_ta_expand_let_binds(tail(bnds), amap, subst, depth, cons([elhs, erhs], acc))
            )
        else:
            return xal_ta_expand_let_binds(tail(bnds), amap, subst, depth, cons(b, acc))

# Expands type aliases inside typed `bind`/`mv-let` binder lists while leaving bare variable symbols intact.
def xal_ta_expand_mv_binders(bnds, amap, subst, depth, acc):
    if (bnds is None):
        return cons(True, reverse(acc))
    else:
        b = head(bnds)
        if (pairp(b) and
            al_truthy(xal_proper_list_p(b)) and
            al_num_eq(xal_proper_list_len(b), 2) and
            symbolp(head(b))):
            return xal_let_ok(
                (et(xal_ta_expand_type(head(tail(b)), amap, subst, {}, depth)))(),
                xal_ta_expand_mv_binders(tail(bnds), amap, subst, depth, cons([head(b), et], acc))
            )
        else:
            return xal_ta_expand_mv_binders(tail(bnds), amap, subst, depth, cons(b, acc))

# Expands type annotations nested inside `cond` clause tests and bodies.
def xal_ta_expand_cond_cls(cls, amap, subst, depth, acc):
    if (cls is None):
        return cons(True, reverse(acc))
    else:
        cl = head(cls)
        if (pairp(cl) and al_truthy(xal_proper_list_p(cl))):
            return xal_let_ok(
                (ecl(xal_ta_expand_expr_list(cl, amap, subst, depth, None)))(),
                xal_ta_expand_cond_cls(tail(cls), amap, subst, depth, cons(ecl, acc))
            )
        else:
            return xal_ta_expand_cond_cls(tail(cls), amap, subst, depth, cons(cl, acc))

# Expands type annotations nested inside `case` clause bodies while leaving datum keys intact.
def xal_ta_expand_case_cls(cls, amap, subst, depth, acc):
    if (cls is None):
        return cons(True, reverse(acc))
    else:
        cl = head(cls)
        if (pairp(cl) and al_truthy(xal_proper_list_p(cl)) and pairp(tail(cl))):
            return xal_let_ok(
                (eb(xal_ta_expand_expr_list(tail(cl), amap, subst, depth, None)))(),
                xal_ta_expand_case_cls(tail(cls), amap, subst, depth, cons(cons(head(cl), eb), acc))
            )
        else:
            return xal_ta_expand_case_cls(tail(cls), amap, subst, depth, cons(cl, acc))

# Expands type annotations nested inside `match` `:when` guards and arm bodies while preserving patterns.
def xal_ta_expand_match_cls(cls, amap, subst, depth, acc):
    if (cls is None):
        return cons(True, reverse(acc))
    else:
        cl = head(cls)
        sr = xal_split_match_clause(cl)
        if (al_at(sr, 0) is None):
            return xal_ta_expand_match_cls(tail(cls), amap, subst, depth, cons(cl, acc))
        else:
            pat = al_at(sr, 1)
            hasg = al_at(sr, 2)
            guard = al_at(sr, 3)
            body = al_at(sr, 4)
            return xal_let_ok(
                (eg((xal_ta_expand_expr(guard, amap, subst, depth) if al_truthy(hasg) else cons(True, None))))(eb(xal_ta_expand_expr_list(body, amap, subst, depth, None))),
                (
                    lambda ncl:
                        xal_ta_expand_match_cls(tail(cls), amap, subst, depth, cons(ncl, acc))
                )((cons(pat, cons(sym(":when"), cons(eg, eb))) if al_truthy(hasg) else cons(pat, eb)))
            )

# Expands type aliases across a list of expressions.
def xal_ta_expand_expr_list(xs, amap, subst, depth, acc):
    if (xs is None):
        return cons(True, reverse(acc))
    else:
        return xal_let_ok(
            (ex(xal_ta_expand_expr(head(xs), amap, subst, depth)))(),
            xal_ta_expand_expr_list(tail(xs), amap, subst, depth, cons(ex, acc))
        )

# Recursively expands type aliases inside typed `let`/`lambda` annotations within an expression without altering quoted datums.
def xal_ta_expand_expr(expr, amap, subst, depth):
    if ((not pairp(expr)) or (not al_truthy(xal_proper_list_p(expr)))):
        return cons(True, expr)
    elif (not symbolp(head(expr))):
        return xal_ta_expand_expr_list(expr, amap, subst, depth, None)
    else:
        hd = head(expr)
        args = tail(expr)
        if (al_eq(hd, sym("quote")) or al_eq(hd, sym("__xa_vec_lit"))):
            return cons(True, expr)
        elif ((al_eq(hd, sym("let")) or al_eq(hd, sym("let*")) or al_eq(hd, sym("par-let"))) and
            pairp(args) and
            al_truthy(xal_proper_list_p(head(args)))):
            return xal_let_ok(
                (eb(xal_ta_expand_let_binds(head(args), amap, subst, depth, None)))(ebd(xal_ta_expand_expr_list(tail(args), amap, subst, depth, None))),
                cons(True, cons(hd, cons(eb, ebd)))
            )
        elif ((al_eq(hd, sym("mv-let")) or al_eq(hd, sym("bind"))) and pairp(args) and pairp(tail(args))):
            return xal_let_ok(
                (eb(
                    (
                        xal_ta_expand_mv_binders(head(args), amap, subst, depth, None)
                        if al_truthy(xal_proper_list_p(head(args)))
                        else cons(True, head(args))
                    )
                ))(
                    ep(xal_ta_expand_expr(head(tail(args)), amap, subst, depth)),
                    ebd(xal_ta_expand_expr_list(tail(tail(args)), amap, subst, depth, None))
                ),
                cons(True, cons(hd, cons(eb, cons(ep, ebd))))
            )
        elif (al_eq(hd, sym("lambda")) and pairp(args) and al_truthy(xal_proper_list_p(head(args)))):
            return xal_let_ok(
                (ep(xal_ta_expand_params(head(args), amap, subst, depth, None)))(),
                (
                    lambda rest:
                        (
                            xal_let_ok(
                                (ert(xal_ta_expand_type(head(tail(rest)), amap, subst, {}, depth)))(ebd(xal_ta_expand_expr_list(tail(tail(rest)), amap, subst, depth, None))),
                                cons(True, cons(hd, cons(ep, cons(head(rest), cons(ert, ebd)))))
                            )
                            if (pairp(rest) and
                                al_truthy(xal_arrow_sym_p(head(rest))) and
                                pairp(tail(rest)) and
                                pairp(tail(tail(rest))))
                            else xal_let_ok(
                                (ebd(xal_ta_expand_expr_list(rest, amap, subst, depth, None)))(),
                                cons(True, cons(hd, cons(ep, ebd)))
                            )
                        )
                )(tail(args))
            )
        elif al_eq(hd, sym("cond")):
            return xal_let_ok((ec(xal_ta_expand_cond_cls(args, amap, subst, depth, None)))(), cons(True, cons(hd, ec)))
        elif (al_eq(hd, sym("case")) and pairp(args)):
            return xal_let_ok(
                (es(xal_ta_expand_expr(head(args), amap, subst, depth)))(ec(xal_ta_expand_case_cls(tail(args), amap, subst, depth, None))),
                cons(True, cons(hd, cons(es, ec)))
            )
        elif (al_eq(hd, sym("match")) and pairp(args)):
            return xal_let_ok(
                (es(xal_ta_expand_expr(head(args), amap, subst, depth)))(ec(xal_ta_expand_match_cls(tail(args), amap, subst, depth, None))),
                cons(True, cons(hd, cons(es, ec)))
            )
        else:
            return xal_let_ok(
                (ea(xal_ta_expand_expr_list(args, amap, subst, depth, None)))(),
                cons(True, cons(hd, ea))
            )

# Expands type aliases across field type annotations of a `struct` or `data` variant.
def xal_ta_expand_struct_fields(fields, amap, subst, depth, acc):
    if (fields is None):
        return cons(True, reverse(acc))
    else:
        fld = head(fields)
        if (pairp(fld) and
            al_truthy(xal_proper_list_p(fld)) and
            al_num_eq(xal_proper_list_len(fld), 2) and
            symbolp(head(fld))):
            return xal_let_ok(
                (et(xal_ta_expand_type(head(tail(fld)), amap, subst, {}, depth)))(),
                xal_ta_expand_struct_fields(tail(fields), amap, subst, depth, cons([head(fld), et], acc))
            )
        else:
            return xal_ta_expand_struct_fields(tail(fields), amap, subst, depth, cons(fld, acc))

# Expands type aliases across all variant field types of a `data` declaration.
def xal_ta_expand_data_vars(vs, amap, subst, depth, acc):
    if (vs is None):
        return cons(True, reverse(acc))
    else:
        v = head(vs)
        if (pairp(v) and al_truthy(xal_proper_list_p(v)) and symbolp(head(v))):
            return xal_let_ok(
                (ef(xal_ta_expand_struct_fields(tail(v), amap, subst, depth, None)))(),
                xal_ta_expand_data_vars(tail(vs), amap, subst, depth, cons(cons(head(v), ef), acc))
            )
        else:
            return xal_ta_expand_data_vars(tail(vs), amap, subst, depth, cons(v, acc))

# Pre-scans top-level forms to validate `def`/`type` headers and index type aliases, `struct`/`data` param kinds, and Wave 1 tparams.
def xal_ta_collect_loop(forms, amap, aorder, base_tmap, all_tmap, sd_tparams):
    if (forms is None):
        return cons(
            True,
            [amap, reverse(aorder), base_tmap, all_tmap, xal_tmap_with_tparams(all_tmap, sd_tparams)]
        )
    else:
        f = head(forms)
        if (pairp(f) and symbolp(head(f)) and (not (head(f) is None))):
            hn = string_downcase(str(head(f)))
            if al_equal(hn, "type"):
                if (not (al_truthy(xal_proper_list_p(f)) and al_num_eq(xal_proper_list_len(f), 3))):
                    return cons(
                        None,
                        "Type error: malformed type alias (expected (type Name Target) or (type (Name tp1 ...) Target))"
                    )
                else:
                    return xal_let_ok(
                        hr(xal_parse_type_alias_header_checked(head(tail(f))))(),
                        (
                            lambda aname:
                                (
                                    lambda all_ps:
                                        (
                                            lambda vtps:
                                                (
                                                    lambda eps:
                                                        (
                                                            lambda ar:
                                                                (cons(None, ("Type error: duplicate type alias " + str(aname))) if (aname in amap) else (cons(None, ("Type error: type alias " + str(aname) + " conflicts with type declaration")) if (aname in base_tmap) else xal_ta_collect_loop(tail(forms), map_put(amap, aname, [aname, all_ps, nth(2, f), vtps, eps]), cons(aname, aorder), base_tmap, map_put(all_tmap, aname, ar), sd_tparams)))
                                                        )(xal_tmap_entry_from_params(all_ps))
                                                )(al_at(hr, 3))
                                        )(al_at(hr, 2))
                                )(al_at(hr, 1))
                        )(al_at(hr, 0))
                    )
            elif (al_equal(hn, "struct") or al_equal(hn, "defstruct") or al_equal(hn, "data")):
                if (al_truthy(xal_proper_list_p(f)) and (xal_proper_list_len(f) >= 2)):
                    hdr = xal_parse_type_header(head(tail(f)))
                    if (hdr is None):
                        return cons(None, ("Type error: invalid " + hn + " header " + format_sexp(head(tail(f)))))
                    else:
                        tn = al_at(hdr, 0)
                        tps = al_at(hdr, 2)
                        ar = xal_tmap_entry_from_params(al_at(hdr, 1))
                        if (tn in amap):
                            return cons(None, ("Type error: type alias " + str(tn) + " conflicts with type declaration"))
                        else:
                            return xal_ta_collect_loop(tail(forms), amap, aorder, map_put(base_tmap, tn, ar), map_put(all_tmap, tn, ar), xal_rev_append(tps, sd_tparams))
                else:
                    return xal_ta_collect_loop(tail(forms), amap, aorder, base_tmap, all_tmap, sd_tparams)
            elif (al_equal(hn, "def") or
                al_equal(hn, "def-") or
                al_equal(hn, "defun") or
                al_equal(hn, "defun-local")):
                if (al_truthy(xal_proper_list_p(f)) and (xal_proper_list_len(f) >= 2)):
                    return xal_let_ok(
                        _hr(xal_parse_defun_header_checked(head(tail(f))))(),
                        xal_ta_collect_loop(tail(forms), amap, aorder, base_tmap, all_tmap, sd_tparams)
                    )
                else:
                    return xal_ta_collect_loop(tail(forms), amap, aorder, base_tmap, all_tmap, sd_tparams)
            else:
                return xal_ta_collect_loop(tail(forms), amap, aorder, base_tmap, all_tmap, sd_tparams)
        else:
            return xal_ta_collect_loop(tail(forms), amap, aorder, base_tmap, all_tmap, sd_tparams)

# Validates every declared type alias for direct/mutual cycles, arity errors, undeclared effect vars, and well-formed expanded targets.
def xal_ta_validate_all(aorder, amap, base_tmap, all_tmap):
    if (aorder is None):
        return cons(True, None)
    else:
        aname = head(aorder)
        arec = amap.get(aname)
        all_ps = al_at(arec, 1)
        atarget = al_at(arec, 2)
        vtps = al_at(arec, 3)
        eps = al_at(arec, 4)
        epset = (None if (eps is None) else xal_mod_str_list_to_map(eps, {}))
        id_subst = xal_ta_id_subst(all_ps, {})
        taenv = cons(amap, all_tmap)
        return xal_let_ok(
            (et(xal_ta_expand_type(atarget, taenv, id_subst, map_put({}, aname, True), 64)))(),
            (
                xal_ta_validate_all(tail(aorder), amap, base_tmap, all_tmap)
                if ((not (et is None)) and
                    (not al_eq(et, True)) and
                    (not al_eq(et, sym("_"))) and
                    al_truthy(xal_type_expr_p_with_eff(et, xal_tmap_with_tparams(base_tmap, vtps), epset, True, None)))
                else cons(None, ("Type error: invalid target type in type alias " + str(aname)))
            )
        )

# Rewrites all top-level declarations and expressions with type aliases expanded, dropping `(type ...)` forms.
def xal_ta_rw_forms_loop(forms, amap, all_tmap, wave1_tmap, acc):
    if (forms is None):
        return cons(True, reverse(acc))
    else:
        f = head(forms)
        taenv = cons(amap, all_tmap)
        if (pairp(f) and al_truthy(xal_proper_list_p(f)) and symbolp(head(f)) and (not (head(f) is None))):
            hn = string_downcase(str(head(f)))
            if al_equal(hn, "type"):
                return xal_ta_rw_forms_loop(tail(forms), amap, all_tmap, wave1_tmap, acc)
            elif al_equal(hn, "export"):
                return xal_ta_rw_forms_loop(tail(forms), amap, all_tmap, wave1_tmap, cons(f, acc))
            elif (al_equal(hn, "struct") or al_equal(hn, "defstruct")):
                hdr = (xal_parse_type_header(head(tail(f))) if pairp(tail(f)) else None)
                if (hdr is None):
                    return xal_ta_rw_forms_loop(tail(forms), amap, all_tmap, wave1_tmap, cons(f, acc))
                else:
                    all_ps = al_at(hdr, 1)
                    tparams = al_at(hdr, 2)
                    subst = xal_ta_id_subst(all_ps, {})
                    fields = xal_defstruct_raw_fields_with(tail(tail(f)), all_tmap, tparams)
                    return xal_let_ok(
                        (ef(xal_ta_expand_struct_fields(fields, taenv, subst, 64, None)))(),
                        (
                            lambda nf:
                                xal_ta_rw_forms_loop(tail(forms), amap, all_tmap, wave1_tmap, cons(nf, acc))
                        )((
                                [head(f), head(tail(f)), ef]
                                if (pairp(ef) and (tail(ef) is None) and pairp(head(ef)))
                                else cons(head(f), cons(head(tail(f)), ef))
                            ))
                    )
            elif al_equal(hn, "data"):
                hdr = (xal_parse_type_header(head(tail(f))) if pairp(tail(f)) else None)
                if (hdr is None):
                    return xal_ta_rw_forms_loop(tail(forms), amap, all_tmap, wave1_tmap, cons(f, acc))
                else:
                    subst = xal_ta_id_subst(al_at(hdr, 1), {})
                    return xal_let_ok(
                        (ev(xal_ta_expand_data_vars(tail(tail(f)), taenv, subst, 64, None)))(),
                        xal_ta_rw_forms_loop(tail(forms), amap, all_tmap, wave1_tmap, cons(cons(sym("data"), cons(head(tail(f)), ev)), acc))
                    )
            elif (al_equal(hn, "def") or
                al_equal(hn, "def-") or
                al_equal(hn, "defun") or
                al_equal(hn, "defun-local")):
                if ((xal_proper_list_len(f) < 4) or (not al_truthy(xal_proper_list_p(nth(2, f))))):
                    return xal_ta_rw_forms_loop(tail(forms), amap, all_tmap, wave1_tmap, cons(f, acc))
                else:
                    return xal_let_ok(
                        hr(xal_parse_defun_header_checked(head(tail(f))))(),
                        (
                            lambda tparams:
                                (
                                    lambda eparams:
                                        (
                                            lambda epset:
                                                (
                                                    lambda subst:
                                                        (
                                                            lambda tmap_fn:
                                                                (
                                                                    lambda res_is_tp:
                                                                        xal_let_ok(
                                                                            (ep(xal_ta_expand_params(nth(2, f), taenv, subst, 64, None)))(),
                                                                            (
                                                                                lambda sig:
                                                                                    (
                                                                                        lambda hasret:
                                                                                            (
                                                                                                lambda hascap:
                                                                                                    (
                                                                                                        lambda rawcap:
                                                                                                            xal_let_ok(
                                                                                                                (er(
                                                                                                                    (
                                                                                                                        (
                                                                                                                            lambda rr:
                                                                                                                                (
                                                                                                                                    lambda rt0:
                                                                                                                                        (
                                                                                                                                            lambda rp0:
                                                                                                                                                xal_let_ok(
                                                                                                                                                    (ert(xal_ta_expand_type(rt0, taenv, subst, {}, 64)))(),
                                                                                                                                                    (
                                                                                                                                                        cons(True, ert)
                                                                                                                                                        if (rp0 is None)
                                                                                                                                                        else xal_let_ok((erp(xal_ta_expand_expr(rp0, taenv, subst, 64)))(), cons(True, [ert, erp]))
                                                                                                                                                    )
                                                                                                                                                )
                                                                                                                                        )(tail(rr))
                                                                                                                                )(head(rr))
                                                                                                                        )(xal_split_ret_refinement_in(al_at(sig, 1), tmap_fn, epset, res_is_tp))
                                                                                                                        if al_truthy(hasret)
                                                                                                                        else cons(True, None)
                                                                                                                    )
                                                                                                                ))(eb(xal_ta_expand_expr_list(al_at(sig, 4), taenv, subst, 64, None))),
                                                                                                                (
                                                                                                                    lambda withcap:
                                                                                                                        (
                                                                                                                            lambda nrest:
                                                                                                                                (
                                                                                                                                    lambda nf:
                                                                                                                                        xal_ta_rw_forms_loop(tail(forms), amap, all_tmap, wave1_tmap, cons(nf, acc))
                                                                                                                                )(cons(head(f), cons(head(tail(f)), cons(ep, nrest))))
                                                                                                                        )((cons(sym("->"), cons(er, withcap)) if al_truthy(hasret) else withcap))
                                                                                                                )((cons(rawcap, eb) if al_truthy(hascap) else eb))
                                                                                                            )
                                                                                                    )(al_at(sig, 3))
                                                                                            )(al_at(sig, 2))
                                                                                    )(al_at(sig, 0))
                                                                            )(xal_mod_split_defun_sig(tail(tail(tail(f)))))
                                                                        )
                                                                )(xal_tparams_has_name_p(tparams, "result"))
                                                        )((wave1_tmap if (tparams is None) else xal_tmap_with_tparams(all_tmap, tparams)))
                                                )(xal_ta_id_subst(xal_append_fast(tparams, eparams), {}))
                                        )((None if (eparams is None) else xal_mod_str_list_to_map(eparams, {})))
                                )(al_at(hr, 2))
                        )(al_at(hr, 1))
                    )
            elif (al_equal(hn, "law") or al_equal(hn, "bidi-law") or al_equal(hn, "verify-theorem")):
                if al_truthy(xal_law_form_valid_p(f)):
                    return xal_let_ok(
                        (el(xal_ta_expand_expr(nth(3, f), taenv, {}, 64)))(er(xal_ta_expand_expr(nth(4, f), taenv, {}, 64))),
                        xal_ta_rw_forms_loop(tail(forms), amap, all_tmap, wave1_tmap, cons([head(f), head(tail(f)), nth(2, f), el, er], acc))
                    )
                else:
                    return xal_ta_rw_forms_loop(tail(forms), amap, all_tmap, wave1_tmap, cons(f, acc))
            else:
                return xal_let_ok(
                    (ex(xal_ta_expand_expr(f, taenv, {}, 64)))(),
                    xal_ta_rw_forms_loop(tail(forms), amap, all_tmap, wave1_tmap, cons(ex, acc))
                )
        else:
            return xal_ta_rw_forms_loop(tail(forms), amap, all_tmap, wave1_tmap, cons(f, acc))

# Fast worklist scan checking whether a target symbol appears anywhere in a parsed form list.
def xal_has_sym_loop(stk, target):
    if (stk is None):
        return None
    else:
        e = head(stk)
        rem = tail(stk)
        if al_eq(e, target):
            return True
        elif pairp(e):
            return xal_has_sym_loop(cons(head(e), cons(tail(e), rem)), target)
        else:
            return xal_has_sym_loop(rem, target)

# Fast worklist scan checking whether `?`, `or`, or `pid` (case-insensitively) appears anywhere in a parsed form list.
def xal_has_norm_type_sym_loop(stk):
    if (stk is None):
        return None
    else:
        e = head(stk)
        rem = tail(stk)
        if (al_eq(e, sym("?")) or al_eq(e, sym("or")) or al_eq(e, sym("pid"))):
            return True
        elif (symbolp(e) and (not (e is None)) and (not al_eq(e, True))):
            s = str(e)
            if ((al_len(s) <= 3) and
                al_truthy((lambda low: (al_equal(low, "or") or al_equal(low, "pid")))(string_downcase(s)))):
                return True
            else:
                return xal_has_norm_type_sym_loop(rem)
        elif pairp(e):
            return xal_has_norm_type_sym_loop(cons(head(e), cons(tail(e), rem)))
        else:
            return xal_has_norm_type_sym_loop(rem)

# Validates function type-parameter headers, expands `(type ...)` aliases, and normalizes `(? (? T))`, `(or ...)`, and `(pid M)` before purity/type checks.
def xal_expand_type_aliases(forms):
    return xal_let_ok(
        (col(xal_ta_collect_loop(forms, {}, None, {}, {}, None)))(),
        (
            lambda amap, aorder, base_tmap, all_tmap, wave1_tmap:
                (
                    cons(True, forms)
                    if ((aorder is None) and (not al_truthy(xal_has_norm_type_sym_loop([forms]))))
                    else xal_let_ok(
                        (_ok(xal_ta_validate_all(aorder, amap, base_tmap, all_tmap)))(),
                        xal_ta_rw_forms_loop(forms, amap, all_tmap, wave1_tmap, None)
                    )
                )
        )(map_put(al_at(col, 0), 0, xal_t14_data_names(forms, {})), al_at(col, 1), al_at(col, 2), al_at(col, 3), al_at(col, 4))
    )

# Enforce Lean-extraction purity and type-annotation validity across pre-parsed `defun`, `struct`, `data`, laws, and top-level forms.
def xal_verify_purity_with_parsed(parsed, tmap, fn_tmap, allowed, effects, vmap):
    if (parsed is None):
        return cons(True, None)
    else:
        it = head(parsed)
        tag = al_at(it, 0)
        f = al_at(it, 1)
        if al_eq(tag, sym("defun")):
            drec = al_at(it, 2)
            ftps = al_at(drec, 12)
            feps = al_at(drec, 13)
            has_rest = al_at(drec, 14)
            rest_name = al_at(drec, 15)
            rest_ty = al_at(drec, 16)
            epset = (None if (feps is None) else xal_mod_str_list_to_map(feps, {}))
            local_fn_tmap = (fn_tmap if (ftps is None) else xal_tmap_with_tparams(tmap, ftps))
            if (not (al_at(drec, 10) is None)):
                return cons(None, al_at(drec, 10))
            elif (not (al_truthy(xal_check_opt_types_valid_eff_p(al_at(drec, 3), local_fn_tmap, epset, True, None)) and
                ((al_at(drec, 4) is None) or
                    al_truthy(xal_type_expr_p_with_eff(al_at(drec, 4), local_fn_tmap, epset, True, None))))):
                return cons(None, ("invalid type annotation in defun " + str(al_at(drec, 0))))
            elif (al_truthy(has_rest) and
                al_truthy(xal_tparams_has_name_p(al_at(drec, 1), string_downcase(str(rest_name))))):
                return cons(
                    None,
                    ("Type error: duplicate &rest parameter " + str(rest_name) + " in defun " + str(al_at(drec, 0)))
                )
            elif (al_truthy(has_rest) and
                (not (rest_ty is None)) and
                (not al_truthy(xal_rest_list_type_p(rest_ty, local_fn_tmap, epset)))):
                return cons(None, ("Type error: invalid &rest parameter type in defun " + str(al_at(drec, 0))))
            elif al_eq(al_at(drec, 9), sym("effect")):
                if ((not (al_at(drec, 6) is None)) or
                    (not (al_at(drec, 7) is None)) or
                    (not (al_at(drec, 8) is None))):
                    return cons(
                        None,
                        ("Lean verify error: effectful function " + str(al_at(drec, 0)) + " cannot have requires/ensures/decreases contracts")
                    )
                else:
                    return xal_verify_purity_with_parsed(tail(parsed), tmap, fn_tmap, allowed, effects, vmap)
            elif al_truthy(has_rest):
                return cons(
                    None,
                    ("Lean verify error: variadic &rest parameter in defun " + str(al_at(drec, 0)) + " is unsupported in pure Lean extraction")
                )
            elif (not (al_truthy(xal_opt_types_pure_ok_p(al_at(drec, 3))) and
                ((al_at(drec, 4) is None) or al_truthy(xal_type_pure_ok_p(al_at(drec, 4)))))):
                return cons(
                    None,
                    ("purity violation in defun " + str(al_at(drec, 0)) + ": impure concurrency or effectful function type is unsupported in pure Lean extraction")
                )
            else:
                fname = str(al_at(drec, 0))
                bnd0 = xal_t18_pure_add_typed_params(al_at(drec, 1), al_at(drec, 3), {})
                ens_bnd = map_put(bnd0, sym("result"), True)
                stk0 = xal_pure_push(reverse(al_at(drec, 2)), bnd0, None)
                stk1 = xal_pure_push(reverse(al_at(drec, 8)), bnd0, stk0)
                stk2 = xal_pure_push(reverse(al_at(drec, 7)), ens_bnd, stk1)
                stk3 = xal_pure_push(reverse(al_at(drec, 6)), bnd0, stk2)
                return xal_let_ok(
                    (res(xal_check_expr_pure_loop(stk3, ("defun " + fname), allowed, effects, vmap, local_fn_tmap, epset)))(),
                    xal_verify_purity_with_parsed(tail(parsed), tmap, fn_tmap, allowed, effects, vmap)
                )
        elif al_eq(tag, sym("struct")):
            srec = al_at(it, 2)
            tm2 = xal_tmap_with_tparams(tmap, al_at(srec, 4))
            seps = (al_at(srec, 5) if (al_len(srec) >= 6) else None)
            sepset = (None if (seps is None) else xal_mod_str_list_to_map(seps, {}))
            if (not al_truthy(xal_check_opt_types_valid_eff_p(al_at(srec, 2), tm2, sepset, None, None))):
                return cons(None, ("invalid type annotation in struct " + str(al_at(srec, 0))))
            elif (not al_truthy(xal_opt_types_pure_ok_p(al_at(srec, 2)))):
                return cons(
                    None,
                    ("purity violation in struct " + str(al_at(srec, 0)) + ": impure concurrency or effectful function type is unsupported in pure Lean extraction")
                )
            else:
                return xal_verify_purity_with_parsed(tail(parsed), tmap, fn_tmap, allowed, effects, vmap)
        elif al_eq(tag, sym("data")):
            darec = al_at(it, 2)
            tm2 = xal_tmap_with_tparams(tmap, al_at(darec, 2))
            deps = (al_at(darec, 3) if (al_len(darec) >= 4) else None)
            depset = (None if (deps is None) else xal_mod_str_list_to_map(deps, {}))
            if (not al_truthy(xal_check_variants_types_valid_eff_p(al_at(darec, 1), tm2, depset))):
                return cons(None, ("invalid type annotation in data " + str(al_at(darec, 0))))
            elif (not al_truthy(xal_variants_types_pure_ok_p(al_at(darec, 1)))):
                return cons(
                    None,
                    ("purity violation in data " + str(al_at(darec, 0)) + ": impure concurrency or effectful function type is unsupported in pure Lean extraction")
                )
            else:
                return xal_verify_purity_with_parsed(tail(parsed), tmap, fn_tmap, allowed, effects, vmap)
        elif (not pairp(f)):
            if (vecp(f) or symbolp(f)):
                return xal_let_ok(
                    (res(xal_check_expr_pure_loop([cons(f, {})], "top-level", allowed, effects, vmap, tmap, None)))(),
                    xal_verify_purity_with_parsed(tail(parsed), tmap, fn_tmap, allowed, effects, vmap)
                )
            else:
                return xal_verify_purity_with_parsed(tail(parsed), tmap, fn_tmap, allowed, effects, vmap)
        else:
            hd = head(f)
            if al_truthy(xal_impure_op_p(hd)):
                return cons(None, ("purity violation at top level: forbidden impure form (" + str(hd) + " ...)"))
            elif (al_eq(hd, sym("export")) or al_eq(hd, sym("extern-c")) or al_eq(hd, sym("export-c"))):
                return xal_verify_purity_with_parsed(tail(parsed), tmap, fn_tmap, allowed, effects, vmap)
            elif (al_eq(hd, sym("law")) or al_eq(hd, sym("bidi-law")) or al_eq(hd, sym("verify-theorem"))):
                if al_truthy(xal_law_form_valid_p(f)):
                    lname = str(head(tail(f)))
                    lbnd = xal_pure_add_syms(nth(2, f), {})
                    stk0 = xal_pure_push([nth(4, f), nth(3, f)], lbnd, None)
                    return xal_let_ok(
                        (res(xal_check_expr_pure_loop(stk0, ("law " + lname), allowed, effects, vmap, tmap, None)))(),
                        xal_verify_purity_with_parsed(tail(parsed), tmap, fn_tmap, allowed, effects, vmap)
                    )
                else:
                    return xal_malformed_law(f)
            else:
                return xal_let_ok(
                    (res(xal_check_expr_pure_loop([cons(f, {})], "top-level", allowed, effects, vmap, tmap, None)))(),
                    xal_verify_purity_with_parsed(tail(parsed), tmap, fn_tmap, allowed, effects, vmap)
                )

# Detects top-level declarations that shadow a modeled builtin or special form, which would break soundness.
def xal_modeled_name_conflict(names):
    if (names is None):
        return None
    else:
        name = head(names)
        if (al_truthy(xal_pure_builtin_p(name)) or
            al_truthy(xal_pure_special_p(name)) or
            al_truthy(xal_unmodeled_bytes_p(name))):
            return name
        else:
            return xal_modeled_name_conflict(tail(names))

# Single-pass purity gate and top-level parser that expands type aliases, rejects shadowed modeled operators, verifies purity in a scratch arena, and returns parsed records.
def xal_verify_purity_and_parse(forms0):
    return xal_let_ok(
        t12forms(xal_t12_desugar_forms(forms0))(forms(xal_expand_type_aliases(t12forms))),
        (
            lambda tmap:
                (
                    lambda ae:
                        (
                            lambda allowed:
                                (
                                    lambda effects:
                                        (
                                            lambda parsed:
                                                (
                                                    lambda vmap:
                                                        (
                                                            lambda fn_tmap:
                                                                (
                                                                    lambda conflict:
                                                                        (
                                                                            (
                                                                                lambda ok_r:
                                                                                    (ok_r if (head(ok_r) is None) else cons(True, cons(tmap, parsed)))
                                                                            )(xal_verify_purity_with_parsed(parsed, tmap, fn_tmap, allowed, effects, vmap))
                                                                            if (conflict is None)
                                                                            else cons(None, ("Lean verify error: declaration shadows modeled operator " + str(conflict)))
                                                                        )
                                                                )(al_or(
                                                                        xal_modeled_name_conflict(map_keys(allowed)),
                                                                        lambda: xal_modeled_name_conflict(map_keys(effects))
                                                                    ))
                                                        )(xal_collect_all_tparams_tmap(parsed, tmap))
                                                )(xal_collect_vmap_from_parsed(parsed, {}))
                                        )(al_at(ae, 2))
                                )(al_at(ae, 1))
                        )(al_at(ae, 0))
                )(xal_collect_allowed_ops_loop(forms, tmap, {}, {}, None))
        )(xal_collect_type_names_loop(forms, {}))
    )

# Top-level purity-verification pass: collects type/op tables, rejects builtin shadowing, and checks all forms.
def xal_verify_purity_loop(forms):
    r = xal_verify_purity_and_parse(forms)
    if (head(r) is None):
        return r
    else:
        return cons(True, None)

# Inserts each variant of a `data` declaration into the extractor's variant metadata map.
def xal_reg_variants_loop(tname: str, vs: list[Any], tparams: XalSymlist, vmap: XalSymanyumap) -> XalSymanyumap:
    if (vs is None):
        return vmap
    else:
        v = head(vs)
        vname = al_at(v, 0)
        fields = al_at(v, 1)
        ftypes = al_at(v, 2)
        return xal_reg_variants_loop(tname, tail(vs), tparams, map_put(vmap, vname, [tname, vname, fields, ftypes, tparams]))

# Registers typed struct field getters and functional updaters in the struct-op dispatch table.
def xal_reg_struct_ops_fields(sn: str, fields: XalSymlist, ftypes: list[Any], tparams: XalSymlist, sop_map: XalSymanyumap) -> XalSymanyumap:
    if (fields is None):
        return sop_map
    else:
        fn = head(fields)
        ft = al_list_head_or(ftypes, None)
        gsym = xal_struct_op_sym_get(sn, fn)
        ssym = xal_struct_op_sym_set(sn, fn)
        m1: XalSymanyumap = map_put(sop_map, gsym, [sym("get"), sn, fn, ft, tparams])
        m2: XalSymanyumap = map_put(m1, ssym, [sym("set"), sn, fn, ft, tparams])
        return xal_reg_struct_ops_fields(sn, tail(fields), (tail(ftypes) if pairp(ftypes) else None), tparams, m2)

# Registers constructor and field ops for typed structs so the typed Lean emitter can lower them directly.
def xal_reg_struct_ops(srec: list[Any], sop_map: XalSymanyumap) -> XalSymanyumap:
    if (al_at(srec, 3) is None):
        return sop_map
    else:
        sn = al_at(srec, 0)
        fields = al_at(srec, 1)
        ftypes = al_at(srec, 2)
        tparams = al_at(srec, 4)
        mksym = xal_struct_op_sym_make(sn)
        m1: XalSymanyumap = map_put(sop_map, mksym, [sym("make"), sn, fields, ftypes, tparams])
        return xal_reg_struct_ops_fields(sn, fields, ftypes, tparams, m1)

# Partition pre-parsed top-level records into pure defuns, type declarations, laws, and other expressions while indexing def/struct/data/variant/struct-op maps.
def xal_collect_parsed_loop(parsed: list[Any], defuns: list[Any], tdecls: list[Any], laws: list[Any], top_other: list[Any], def_map: XalSymanyumap, struct_map: XalSymanyumap, data_map: XalSymanyumap, variant_map: XalSymanyumap, sop_map: XalSymanyumap):
    if (parsed is None):
        return (reverse(defuns), reverse(tdecls), reverse(laws), def_map, [struct_map, data_map, variant_map, sop_map], reverse(top_other))
    else:
        it = head(parsed)
        tag = al_at(it, 0)
        f = al_at(it, 1)
        if al_eq(tag, sym("defun")):
            drec = al_at(it, 2)
            if al_eq(al_at(drec, 9), sym("effect")):
                return xal_collect_parsed_loop(tail(parsed), defuns, tdecls, laws, top_other, def_map, struct_map, data_map, variant_map, sop_map)
            else:
                nm = al_at(drec, 0)
                return xal_collect_parsed_loop(tail(parsed), cons(drec, defuns), tdecls, laws, top_other, map_put(def_map, nm, drec), struct_map, data_map, variant_map, sop_map)
        elif al_eq(tag, sym("struct")):
            srec = al_at(it, 2)
            sn = al_at(srec, 0)
            return xal_collect_parsed_loop(tail(parsed), defuns, cons(cons(sym("struct"), srec), tdecls), laws, top_other, def_map, map_put(struct_map, sn, srec), data_map, variant_map, xal_reg_struct_ops(srec, sop_map))
        elif al_eq(tag, sym("data")):
            darec = al_at(it, 2)
            tn = al_at(darec, 0)
            vs = al_at(darec, 1)
            tps = al_at(darec, 2)
            return xal_collect_parsed_loop(tail(parsed), defuns, cons(cons(sym("data"), darec), tdecls), laws, top_other, def_map, struct_map, map_put(data_map, tn, darec), xal_reg_variants_loop(tn, vs, tps, variant_map), sop_map)
        elif (pairp(f) and
            (al_truthy(xaln_tag_p(f, sym("law"))) or
                al_truthy(xaln_tag_p(f, sym("bidi-law"))) or
                al_truthy(xaln_tag_p(f, sym("verify-theorem")))) and
            (xal_proper_list_len(f) >= 5) and
            symbolp(head(tail(f)))):
            return xal_collect_parsed_loop(tail(parsed), defuns, tdecls, cons(f, laws), top_other, def_map, struct_map, data_map, variant_map, sop_map)
        elif (pairp(f) and
            (al_truthy(xaln_tag_p(f, sym("export"))) or
                al_truthy(xaln_tag_p(f, sym("extern-c"))) or
                al_truthy(xaln_tag_p(f, sym("export-c"))))):
            return xal_collect_parsed_loop(tail(parsed), defuns, tdecls, laws, top_other, def_map, struct_map, data_map, variant_map, sop_map)
        else:
            return xal_collect_parsed_loop(tail(parsed), defuns, tdecls, laws, cons(f, top_other), def_map, struct_map, data_map, variant_map, sop_map)

# Prepends an element to a small list only if it is not already present.
def xal_add_uniq[A](x: A, xs: list[A]) -> list[A]:
    if al_truthy(member(x, xs)):
        return xs
    else:
        return cons(x, xs)

# Walks an expression worklist to collect all distinct user-defined functions called in a body.
def xal_collect_calls_loop(stk, def_map, acc):
    if (stk is None):
        return acc
    else:
        expr = head(stk)
        rem = tail(stk)
        if (not pairp(expr)):
            return xal_collect_calls_loop(rem, def_map, acc)
        else:
            hd = head(expr)
            if (not symbolp(hd)):
                return xal_collect_calls_loop(xal_rev_append(expr, rem), def_map, acc)
            elif al_eq(hd, sym("quote")):
                return xal_collect_calls_loop(rem, def_map, acc)
            elif ((al_eq(hd, sym("let")) or al_eq(hd, sym("par-let")) or al_eq(hd, sym("let*"))) and
                pairp(tail(expr))):
                binds = head(tail(expr))
                body = tail(tail(expr))
                stk1 = xal_rev_append(body, rem)
                stk2 = (xal_push_bind_vals(binds, stk1) if al_truthy(xal_proper_list_p(binds)) else stk1)
                return xal_collect_calls_loop(stk2, def_map, acc)
            elif ((al_eq(hd, sym("mv-let")) or al_eq(hd, sym("bind"))) and
                pairp(tail(expr)) and
                pairp(tail(tail(expr)))):
                return xal_collect_calls_loop(xal_rev_append(tail(tail(expr)), rem), def_map, acc)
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
                return xal_collect_calls_loop(xal_rev_append(body, rem), def_map, acc)
            elif al_eq(hd, sym("cond")):
                return xal_collect_calls_loop(xal_push_cond_clauses(tail(expr), rem), def_map, acc)
            elif (al_eq(hd, sym("case")) and pairp(tail(expr))):
                scrut = head(tail(expr))
                stk1 = xal_push_case_clauses(tail(tail(expr)), rem)
                return xal_collect_calls_loop(cons(scrut, stk1), def_map, acc)
            elif (al_eq(hd, sym("match")) and pairp(tail(expr))):
                scrut = head(tail(expr))
                mr = xal_push_match_clauses(tail(tail(expr)), rem)
                stk1 = (tail(mr) if al_truthy(head(mr)) else xal_push_case_clauses(tail(tail(expr)), rem))
                return xal_collect_calls_loop(cons(scrut, stk1), def_map, acc)
            else:
                acc1 = (xal_add_uniq(hd, acc) if (hd in def_map) else acc)
                if al_truthy(xal_proper_list_p(tail(expr))):
                    return xal_collect_calls_loop(xal_rev_append(tail(expr), rem), def_map, acc1)
                else:
                    return xal_collect_calls_loop(rem, def_map, acc1)

# Omit functions without callees so the SCC pass can skip terminal edges.
def xal_build_callgraph_loop(defuns: list[Any], def_map, cg: XalSymlistumap) -> XalSymlistumap:
    if (defuns is None):
        return cg
    else:
        d = head(defuns)
        nm = al_at(d, 0)
        body = al_at(d, 2)
        callees = xal_collect_calls_loop(body, def_map, None)
        return xal_build_callgraph_loop(tail(defuns), def_map, (cg if (callees is None) else map_put(cg, nm, callees)))

# Strips direct self-edges from the call graph to isolate cross-function dependencies.
def xal_build_noself_cg_loop(defuns, cg, acc):
    if (defuns is None):
        return acc
    else:
        nm = al_at(head(defuns), 0)
        callees = xal_remove_sym(nm, cg.get(nm), None)
        return xal_build_noself_cg_loop(tail(defuns), cg, map_put(acc, nm, callees))

# Gabow's SCC walk keeps pending edge lists and symbol finish markers on
# the DFS stack. Active vertices retain their preorder until their component
# closes. Candidates contains the possible roots in descending preorder.
# Pops Gabow SCC root candidates with higher preorder numbers when a back-edge merges components.
def xal_scc_trim(candidates, preorder):
    if (cdar(candidates) > preorder):
        return xal_scc_trim(tail(candidates), preorder)
    else:
        return candidates

# Pops vertices of a multi-node strongly connected component and marks every member as mutually recursive.
def xal_scc_close(active, root, seen, cyclic):
    fn = caar(active)
    rest = tail(active)
    seen1 = map_put(seen, fn, sym("done"))
    cyclic1 = map_put(cyclic, fn, sym("mutual"))
    if al_eq(fn, root):
        return [rest, seen1, cyclic1]
    else:
        return xal_scc_close(rest, root, seen1, cyclic1)

# Tail-recursive Gabow DFS pass over the call graph identifying self-recursive and mutually recursive fns.
def xal_scc_scan(stack, cg, seen, active, candidates, preorder, cyclic):
    item = head(stack)
    rest = tail(stack)
    if (stack is None):
        return cons(seen, cyclic)
    elif (item is None):
        return xal_scc_scan(rest, cg, seen, active, candidates, preorder, cyclic)
    elif symbolp(item):
        if (not al_eq(item, caar(candidates))):
            return xal_scc_scan(rest, cg, seen, active, candidates, preorder, cyclic)
        elif al_eq(item, caar(active)):
            return xal_scc_scan(rest, cg, map_put(seen, item, sym("done")), tail(active), tail(candidates), preorder, (map_put(cyclic, item, sym("self")) if al_truthy(member(item, cg.get(item))) else cyclic))
        else:
            closed = xal_scc_close(active, item, seen, cyclic)
            return xal_scc_scan(rest, cg, al_at(closed, 1), al_at(closed, 0), tail(candidates), preorder, al_at(closed, 2))
    else:
        fn = head(item)
        pending = (rest if (tail(item) is None) else cons(tail(item), rest))
        index = seen.get(fn)
        if numberp(index):
            return xal_scc_scan(pending, cg, seen, active, xal_scc_trim(candidates, index), preorder, cyclic)
        elif (index is None):
            outgoing = cg.get(fn)
            if (outgoing is None):
                return xal_scc_scan(pending, cg, seen, active, candidates, preorder, cyclic)
            else:
                entry = cons(fn, preorder)
                return xal_scc_scan(cons(outgoing, cons(fn, pending)), cg, map_put(seen, fn, preorder), cons(entry, active), cons(entry, candidates), al_wrap((preorder + 1)), cyclic)
        else:
            return xal_scc_scan(pending, cg, seen, active, candidates, preorder, cyclic)

# A root whose callees are all leaves cannot be in a component with a cycle.
def xal_scc_nonterminal_edge_p(edges, cg):
    return (
        (True if (head(edges) in cg) else xal_scc_nonterminal_edge_p(tail(edges), cg))
        if (not (edges is None))
        else None
    )

# Launches Gabow SCC scans from each unvisited function that has at least one non-leaf callee.
def xal_find_cycles_loop(defuns, cg, seen, cyclic):
    if (defuns is None):
        return cyclic
    else:
        fn = al_at(head(defuns), 0)
        outgoing = cg.get(fn)
        if ((not (fn in seen)) and al_truthy(xal_scc_nonterminal_edge_p(outgoing, cg))):
            entry = cons(fn, 1)
            scan = xal_scc_scan([outgoing, fn], cg, map_put(seen, fn, 1), [entry], [entry], 2, cyclic)
            return xal_find_cycles_loop(tail(defuns), cg, head(scan), tail(scan))
        else:
            return xal_find_cycles_loop(tail(defuns), cg, seen, cyclic)

# Computes the map of all self-recursive and mutually recursive functions requiring termination fuel or wf.
def xal_find_cycles(defuns, cg):
    return xal_find_cycles_loop(defuns, cg, {}, {})

# Add a caller to each callee's reverse edge list, used only when a recursive component exists.
# local
def xal_add_caller(deps: XalSymlist, caller: str, rev: XalSymlistumap) -> XalSymlistumap:
    if (deps is None):
        return rev
    else:
        callee = head(deps)
        callers = rev.get(callee)
        return xal_add_caller(tail(deps), caller, map_put(rev, callee, cons(caller, callers)))

# Reverse the call graph so needs-fuel reaches callers without rescanning unrelated definitions.
# local
def xal_reverse_callgraph(fns: XalSymlist, cg, rev: XalSymlistumap) -> XalSymlistumap:
    if (fns is None):
        return rev
    else:
        caller = head(fns)
        return xal_reverse_callgraph(tail(fns), cg, xal_add_caller(cg.get(caller), caller, rev))

# Seed a reachability worklist with the neighbors of already-marked recursive definitions.
# local
def xal_fuel_seed(roots: XalSymlist, edges, work: XalSymlist) -> XalSymlist:
    if (roots is None):
        return work
    else:
        return xal_fuel_seed(tail(roots), edges, xal_rev_append(edges.get(head(roots)), work))

# Visit each reached definition once; a non-nil domain limits the walk to fuel-taking functions.
# local
def xal_fuel_reach(work: XalSymlist, edges, domain, marked):
    if (work is None):
        return marked
    else:
        name = head(work)
        rest = tail(work)
        if ((name in marked) or ((not (domain is None)) and (not (name in domain)))):
            return xal_fuel_reach(rest, edges, domain, marked)
        else:
            return xal_fuel_reach(xal_rev_append(edges.get(name), rest), edges, domain, map_put(marked, name, True))

# Partition defuns:
#  1) pure-nonfuel: not in nf (emitted in topological order, NO fuel arg)
#  2) mutual-fuel: in cyc-map OR (in nf and called by some mutual-fuel fn)
#  3) wrapper-fuel: in nf and not in mutual-fuel (emitted after mutual block)
# Compute both fuel closures without changing function emission order or the SCC classification.
# local
def xal_fuel_closures(cg, cyc):
    if al_num_eq(al_len(cyc), 0):
        return (cyc, cyc)
    else:
        roots = map_keys(cyc)
        rev = xal_reverse_callgraph(map_keys(cg), cg, {})
        nf = xal_fuel_reach(xal_fuel_seed(roots, rev, None), rev, None, cyc)
        mut = xal_fuel_reach(xal_fuel_seed(roots, cg, None), cg, nf, cyc)
        return (nf, mut)

# Topological sort for acyclic subsets of defuns
# Checks whether all tracked dependencies of a function or type have already been emitted.
def xal_deps_ready_p[K, V](deps: list[K], allowed: dict[K, V], emitted: dict[K, V]) -> bool:
    if (deps is None):
        return True
    else:
        d = head(deps)
        if ((d in allowed) and (not (d in emitted))):
            return None
        else:
            return xal_deps_ready_p(tail(deps), allowed, emitted)

# Selects the first remaining function whose in-subset callees are already emitted, preserving source order.
def xal_topo_pick(rem, allowed, emitted, cg, skipped):
    if (rem is None):
        return cons(None, reverse(skipped))
    else:
        d = head(rem)
        nm = al_at(d, 0)
        if al_truthy(xal_deps_ready_p(cg.get(nm), allowed, emitted)):
            return cons(d, xal_append_fast(reverse(skipped), tail(rem)))
        else:
            return xal_topo_pick(tail(rem), allowed, emitted, cg, cons(d, skipped))

# Repeatedly picks ready definitions to topologically sort an acyclic subset of functions.
def xal_topo_sort_loop(rem, allowed, emitted, cg, acc):
    if (rem is None):
        return reverse(acc)
    else:
        d0 = head(rem)
        nm0 = al_at(d0, 0)
        if al_truthy(xal_deps_ready_p(cg.get(nm0), allowed, emitted)):
            return xal_topo_sort_loop(tail(rem), allowed, map_put(emitted, nm0, True), cg, cons(d0, acc))
        else:
            pick = xal_topo_pick(tail(rem), allowed, emitted, cg, [d0])
            if (head(pick) is None):
                return xal_append_fast(reverse(acc), rem)
            else:
                d = head(pick)
                nm = al_at(d, 0)
                return xal_topo_sort_loop(tail(pick), allowed, map_put(emitted, nm, True), cg, cons(d, acc))

# Indexes the names of a defun subset into a fast membership map for topological sorting.
def xal_build_allowed_map(defuns: list[Any], m: XalSymuset) -> XalSymuset:
    if (defuns is None):
        return m
    else:
        return xal_build_allowed_map(tail(defuns), map_put(m, al_at(head(defuns), 0), True))

# Emits an acyclic list of functions in callee-before-caller order required by Lean 4.
def xal_topo_sort(defuns, cg):
    return xal_topo_sort_loop(defuns, xal_build_allowed_map(defuns, {}), {}, cg, None)

# Type Declaration Validation (duplicate variant / type names) & Dependency Topo-Sort
# Rejects duplicate constructor names across `data` declarations to prevent ambiguous tag/pattern lowering.
def xal_check_dup_variants_in_vs(tname, vs, seen):
    if (vs is None):
        return cons(True, seen)
    else:
        vn = al_at(head(vs), 0)
        if (vn in seen):
            return cons(
                None,
                ("duplicate data variant '" + str(vn) + "' in data " + str(tname) + " (already declared in " + str(seen.get(vn)) + ")")
            )
        else:
            return xal_check_dup_variants_in_vs(tname, tail(vs), map_put(seen, vn, tname))

# Validates that all struct/data type names and ADT constructor names are globally unique.
def xal_check_dup_tdecls_loop(tdecls, seen_types, seen_variants):
    if (tdecls is None):
        return cons(True, None)
    else:
        td = head(tdecls)
        kind = head(td)
        rec = tail(td)
        tname = al_at(rec, 0)
        if (tname in seen_types):
            return cons(None, ("duplicate type declaration: " + str(tname)))
        else:
            st2 = map_put(seen_types, tname, True)
            if al_eq(kind, sym("data")):
                return xal_let_ok(
                    (vr(xal_check_dup_variants_in_vs(tname, al_at(rec, 1), seen_variants)))(),
                    xal_check_dup_tdecls_loop(tail(tdecls), st2, vr)
                )
            else:
                return xal_check_dup_tdecls_loop(tail(tdecls), st2, seen_variants)

# Extracts the declared type name from a tagged `(struct . rec)` or `(data . rec)` declaration.
def xal_tdecl_name(td):
    return al_at(tail(td), 0)

# Maps every declared struct/data type name to t for type-dependency resolution.
def xal_build_tdecl_name_map(tdecls: list[Any], m: XalSymuset) -> XalSymuset:
    if (tdecls is None):
        return m
    else:
        return xal_build_tdecl_name_map(tail(tdecls), map_put(m, xal_tdecl_name(head(tdecls)), True))

# Collects non-self references to user-declared types inside a single type expression.
def xal_collect_ty_deps(ty, self_name, tmap, acc):
    if symbolp(ty):
        if ((not al_eq(ty, self_name)) and (ty in tmap)):
            return xal_add_uniq(ty, acc)
        else:
            return acc
    elif (pairp(ty) and al_truthy(xal_proper_list_p(ty))):
        return xal_collect_tylist_deps(ty, self_name, tmap, acc)
    else:
        return acc

# Collects user-type dependencies across a list of field or argument type expressions.
def xal_collect_tylist_deps(tys, self_name, tmap, acc):
    if (tys is None):
        return acc
    else:
        return xal_collect_tylist_deps(tail(tys), self_name, tmap, xal_collect_ty_deps(head(tys), self_name, tmap, acc))

# Collects user-type dependencies referenced across all variants of a `data` declaration.
def xal_collect_variants_deps(vs, self_name, tmap, acc):
    if (vs is None):
        return acc
    else:
        return xal_collect_variants_deps(tail(vs), self_name, tmap, xal_collect_tylist_deps(al_at(head(vs), 2), self_name, tmap, acc))

# Constructs the dependency graph among user-declared struct and data types for emission ordering.
def xal_build_tdecl_deps(tdecls: list[Any], tmap: XalSymset, depmap: XalSymlistumap) -> XalSymlistumap:
    if (tdecls is None):
        return depmap
    else:
        td = head(tdecls)
        kind = head(td)
        rec = tail(td)
        tn = al_at(rec, 0)
        deps = (
            xal_collect_variants_deps(al_at(rec, 1), tn, tmap, None)
            if al_eq(kind, sym("data"))
            else xal_collect_tylist_deps(al_at(rec, 2), tn, tmap, None)
        )
        return xal_build_tdecl_deps(tail(tdecls), tmap, map_put(depmap, tn, deps))

# Picks the next struct/data declaration whose referenced user types have already been emitted.
def xal_tdecl_topo_pick(rem, allowed, emitted, depmap, skipped):
    if (rem is None):
        return cons(None, reverse(skipped))
    else:
        td = head(rem)
        tn = xal_tdecl_name(td)
        if al_truthy(xal_deps_ready_p(depmap.get(tn), allowed, emitted)):
            return cons(td, xal_append_fast(reverse(skipped), tail(rem)))
        else:
            return xal_tdecl_topo_pick(tail(rem), allowed, emitted, depmap, cons(td, skipped))

# Topologically sorts type declarations and fails closed on cyclic mutual type dependencies.
def xal_tdecl_topo_sort_loop(rem, allowed, emitted, depmap, acc):
    if (rem is None):
        return cons(True, reverse(acc))
    else:
        pick = xal_tdecl_topo_pick(rem, allowed, emitted, depmap, None)
        if (head(pick) is None):
            return cons(None, ("cyclic type dependency involving: " + str(xal_tdecl_name(head(rem)))))
        else:
            td = head(pick)
            tn = xal_tdecl_name(td)
            return xal_tdecl_topo_sort_loop(tail(pick), allowed, map_put(emitted, tn, True), depmap, cons(td, acc))

# Orders struct and data declarations so Lean sees every referenced type before its dependents.
def xal_topo_sort_tdecls(tdecls):
    tmap = xal_build_tdecl_name_map(tdecls, {})
    depmap = xal_build_tdecl_deps(tdecls, tmap, {})
    return xal_tdecl_topo_sort_loop(tdecls, tmap, {}, depmap, None)

# Pure-Int Expression Detector (for optional unboxed Int -> Int sibling emission)
# Returns the 61-bit fixnum wrap modulus 2^61 computed via bigints to avoid fixnum overflow.
def xal_fx_mod_const():
    return ((1048576 * 1048576) * 2097152)

# Returns the signed 61-bit fixnum half-range 2^60.
def xal_fx_half_const():
    return ((1048576 * 1048576) * 1048576)

# Recognizes division and modulo operators that require nonzero divisors for total Int companions.
def xal_div_op_p(op):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("/")):
        return True
    elif al_equal(__xar_case_k, sym("mod")):
        return True
    elif al_equal(__xar_case_k, sym("fx/")):
        return True
    elif al_equal(__xar_case_k, sym("fxmod")):
        return True
    else:
        return None

# Distinguishes fixnum division/modulo (whose divisor wraps mod 2^61) from unbounded division.
def xal_fx_div_op_p(op):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("fx/")):
        return True
    elif al_equal(__xar_case_k, sym("fxmod")):
        return True
    else:
        return None

# Tests whether a literal divisor evaluates to zero (including multiples of 2^61 for fixnum ops).
def xal_zero_lit_p(expr, is_fx):
    return (
        (
            al_bool(al_num_eq((expr % xal_fx_mod_const()), 0))
            if al_truthy(is_fx)
            else al_bool(al_num_eq(expr, 0))
        )
        if numberp(expr)
        else None
    )

# Confirms a divisor is a compile-time nonzero integer literal so unboxed Int lowering cannot divide by zero.
def xal_nonzero_lit_p(expr, is_fx):
    return (numberp(expr) and al_bool((not al_truthy(xal_zero_lit_p(expr, is_fx)))))

# Recognizes integer arithmetic/bitwise operators that strictly accept two arguments.
def xal_int_bin_only_op_p(op):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("/")):
        return True
    elif al_equal(__xar_case_k, sym("mod")):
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
    else:
        return None

# Recognizes integer arithmetic and bitwise operators eligible for unboxed Lean `Int` companion emission.
def xal_int_arith_op_p(op):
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
    else:
        return None

# Recognizes numeric comparison operators eligible as conditions inside unboxed `Int` expressions.
def xal_int_cmp_op_p(op):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("<")):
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
    else:
        return None

# Checks whether an `if` test is a binary integer comparison over pure-Int subexpressions.
def xal_pure_int_cond_p(expr, vars):
    return (
        (
            (
                (
                    (
                        xal_pure_int_expr_p(nth(2, expr), vars)
                        if al_truthy(xal_pure_int_expr_p(nth(1, expr), vars))
                        else None
                    )
                    if al_num_eq(xal_proper_list_len(expr), 3)
                    else None
                )
                if al_truthy(xal_int_cmp_op_p(head(expr)))
                else None
            )
            if symbolp(head(expr))
            else None
        )
        if pairp(expr)
        else None
    )

# Verifies that every argument expression in an integer operator call is pure-Int.
def xal_pure_int_args_p(args, vars):
    if (args is None):
        return True
    elif al_truthy(xal_pure_int_expr_p(head(args), vars)):
        return xal_pure_int_args_p(tail(args), vars)
    else:
        return None

# Checks that all let/let* bindings in a pure-Int function have integer-compatible types and values.
def xal_pure_int_binds_p(binds, vars, seq_p):
    if (binds is None):
        return cons(True, vars)
    else:
        b = head(binds)
        lp = (xal_let_lhs_parts(head(b)) if (pairp(b) and al_num_eq(xal_proper_list_len(b), 2)) else None)
        if ((not (lp is None)) and
            ((al_at(lp, 1) is None) or al_eq(xal_scalar_kind(al_at(lp, 2)), sym("int"))) and
            al_truthy(xal_pure_int_expr_p(head(tail(b)), vars))):
            return xal_pure_int_binds_p(tail(binds), (cons(al_at(lp, 0), vars) if al_truthy(seq_p) else vars), seq_p)
        else:
            return cons(None, None)

# Extracts bound variable names from a let binding list to extend the pure-Int variable environment.
def xal_bind_names(binds, acc):
    if (binds is None):
        return acc
    else:
        b = head(binds)
        vsym = (xal_let_lhs_sym(head(b)) if pairp(b) else None)
        return xal_bind_names(tail(binds), (acc if (vsym is None) else cons(vsym, acc)))

# Decides whether an expression stays strictly within total unboxed `Int` arithmetic for companion emission.
def xal_pure_int_expr_p(expr, vars):
    if numberp(expr):
        return True
    elif symbolp(expr):
        return al_bool((not (member(expr, vars) is None)))
    elif (not pairp(expr)):
        return None
    elif (not symbolp(head(expr))):
        return None
    elif (not al_truthy(xal_proper_list_p(expr))):
        return None
    else:
        hd = head(expr)
        len_2 = xal_proper_list_len(expr)
        if al_truthy(xal_div_op_p(hd)):
            return (
                (
                    xal_pure_int_expr_p(nth(1, expr), vars)
                    if al_truthy(xal_nonzero_lit_p(nth(2, expr), xal_fx_div_op_p(hd)))
                    else None
                )
                if al_num_eq(len_2, 3)
                else None
            )
        elif al_truthy(xal_int_bin_only_op_p(hd)):
            return (xal_pure_int_args_p(tail(expr), vars) if al_num_eq(len_2, 3) else None)
        elif al_truthy(xal_int_arith_op_p(hd)):
            return (xal_pure_int_args_p(tail(expr), vars) if (len_2 >= 2) else None)
        elif (al_eq(hd, sym("if")) and al_num_eq(len_2, 4)):
            return (
                (
                    xal_pure_int_expr_p(nth(3, expr), vars)
                    if al_truthy(xal_pure_int_expr_p(nth(2, expr), vars))
                    else None
                )
                if al_truthy(xal_pure_int_cond_p(nth(1, expr), vars))
                else None
            )
        elif ((al_eq(hd, sym("let")) or al_eq(hd, sym("par-let"))) and
            al_num_eq(len_2, 3) and
            al_truthy(xal_proper_list_p(head(tail(expr))))):
            return (
                (
                    lambda rb:
                        (
                            xal_pure_int_expr_p(nth(2, expr), xal_bind_names(head(tail(expr)), vars))
                            if al_truthy(head(rb))
                            else None
                        )
                )(xal_pure_int_binds_p(head(tail(expr)), vars, None))
                if al_truthy(xal_let_binds_no_dup_p(head(tail(expr)), {}))
                else None
            )
        elif (al_eq(hd, sym("let*")) and
            al_num_eq(len_2, 3) and
            al_truthy(xal_proper_list_p(head(tail(expr))))):
            rb = xal_pure_int_binds_p(head(tail(expr)), vars, True)
            return (xal_pure_int_expr_p(nth(2, expr), tail(rb)) if al_truthy(head(rb)) else None)
        else:
            return None

# Tests whether a function has a single-expression pure-Int body eligible for an unboxed `_int` sibling.
def xal_defun_pure_int_p(d):
    params = al_at(d, 1)
    body = al_at(d, 2)
    return (xal_pure_int_expr_p(head(body), params) if al_num_eq(xal_proper_list_len(body), 1) else None)

# Identifies Lean 4 reserved words, tactics, and kernel axioms that must be suffixed when sanitizing names.
def xal_lean_keyword_p(s):
    n = al_len(s)
    if ((n < 2) or (n > 13)):
        return None
    else:
        __xar_case_k = al_at(s, 0)
        if al_equal(__xar_case_k, 97):
            return (
                al_equal(s, "abbrev") or
                (al_equal(s, "axiom") or (al_equal(s, "at") or (al_equal(s, "as") or al_equal(s, "admit"))))
            )
        elif al_equal(__xar_case_k, 98):
            return al_equal(s, "by")
        elif al_equal(__xar_case_k, 99):
            return (al_equal(s, "class") or (al_equal(s, "calc") or al_equal(s, "casesOn")))
        elif al_equal(__xar_case_k, 100):
            return (al_equal(s, "def") or (al_equal(s, "do") or al_equal(s, "deriving")))
        elif al_equal(__xar_case_k, 101):
            return (
                al_equal(s, "end") or
                (
                    al_equal(s, "else") or
                    (
                        al_equal(s, "example") or
                        (al_equal(s, "extends") or (al_equal(s, "exists") or al_equal(s, "export")))
                    )
                )
            )
        elif al_equal(__xar_case_k, 102):
            return (
                al_equal(s, "fun") or
                (
                    al_equal(s, "for") or
                    (
                        al_equal(s, "from") or
                        (al_equal(s, "fuel") or (al_equal(s, "false") or al_equal(s, "forall")))
                    )
                )
            )
        elif al_equal(__xar_case_k, 104):
            return (al_equal(s, "have") or al_equal(s, "hiding"))
        elif al_equal(__xar_case_k, 105):
            return (
                al_equal(s, "if") or
                (
                    al_equal(s, "in") or
                    (
                        al_equal(s, "import") or
                        (al_equal(s, "inductive") or (al_equal(s, "instance") or al_equal(s, "is")))
                    )
                )
            )
        elif al_equal(__xar_case_k, 108):
            return (al_equal(s, "let") or al_equal(s, "lemma"))
        elif al_equal(__xar_case_k, 109):
            return (al_equal(s, "match") or (al_equal(s, "mutual") or al_equal(s, "macro")))
        elif al_equal(__xar_case_k, 110):
            return (al_equal(s, "namespace") or (al_equal(s, "noncomputable") or al_equal(s, "noConfusion")))
        elif al_equal(__xar_case_k, 111):
            return (al_equal(s, "open") or (al_equal(s, "opaque") or al_equal(s, "of")))
        elif al_equal(__xar_case_k, 112):
            return (
                al_equal(s, "partial") or
                (al_equal(s, "private") or (al_equal(s, "protected") or al_equal(s, "prop")))
            )
        elif al_equal(__xar_case_k, 114):
            return (al_equal(s, "return") or (al_equal(s, "rec") or al_equal(s, "renaming")))
        elif al_equal(__xar_case_k, 115):
            return (
                al_equal(s, "structure") or
                (
                    al_equal(s, "section") or
                    (
                        al_equal(s, "show") or
                        (
                            al_equal(s, "syntax") or
                            (al_equal(s, "set_option") or (al_equal(s, "sorry") or al_equal(s, "sorryAx")))
                        )
                    )
                )
            )
        elif al_equal(__xar_case_k, 116):
            return (
                al_equal(s, "then") or
                (
                    al_equal(s, "theorem") or
                    (al_equal(s, "try") or (al_equal(s, "true") or (al_equal(s, "type") or al_equal(s, "to"))))
                )
            )
        elif al_equal(__xar_case_k, 117):
            return (al_equal(s, "universe") or al_equal(s, "using"))
        elif al_equal(__xar_case_k, 118):
            return al_equal(s, "variable")
        elif al_equal(__xar_case_k, 119):
            return (al_equal(s, "with") or al_equal(s, "where"))
        else:
            return None

# Checks whether a byte is an ASCII alphanumeric or underscore allowed directly in Lean identifiers.
def xal_is_ident_char(c):
    return (
        (al_bool((c >= 97)) and al_bool((c <= 122))) or
        (
            (al_bool((c >= 65)) and al_bool((c <= 90))) or
            ((al_bool((c >= 48)) and al_bool((c <= 57))) or al_bool(al_num_eq(c, 95)))
        )
    )

# Translates Alien punctuation characters (`-`, `?`, `!`, `+`, etc.) into readable Lean identifier fragments.
def xal_san_char(c):
    if al_num_eq(c, 45):
        return "_"
    elif al_num_eq(c, 46):
        return "_"
    elif al_num_eq(c, 47):
        return "_"
    elif al_num_eq(c, 63):
        return "_p"
    elif al_num_eq(c, 33):
        return "_bang"
    elif al_num_eq(c, 43):
        return "_plus"
    elif al_num_eq(c, 42):
        return "_star"
    elif al_num_eq(c, 61):
        return "_eq"
    elif al_num_eq(c, 60):
        return "_lt"
    elif al_num_eq(c, 62):
        return "_gt"
    else:
        return ("_c" + str(c) + "_")

# Sanitizes each byte of a symbol name into a Lean-safe identifier string.
def xal_san_loop(s, i, n, start, acc):
    if (i >= n):
        if ((acc is None) and al_num_eq(start, 0)):
            return s
        else:
            acc1 = (cons(al_sub(s, start, n), acc) if (start < n) else acc)
            return bytes_concat(reverse(acc1))
    else:
        c = al_at(s, i)
        if al_truthy(xal_is_ident_char(c)):
            return xal_san_loop(s, al_wrap((i + 1)), n, start, acc)
        else:
            acc1 = (cons(al_sub(s, start, i), acc) if (i > start) else acc)
            return xal_san_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons(xal_san_char(c), acc1))

# Maps an Alien top-level or type symbol to a Lean 4 identifier while avoiding keywords and reserved prefixes.
def xal_lean_ident(sym_2):
    raw = (str(sym_2) if symbolp(sym_2) else sym_2)
    san = xal_san_loop(raw, 0, al_len(raw), 0, None)
    san1 = ("v_empty" if al_num_eq(al_len(san), 0) else san)
    c0 = al_at(san1, 0)
    san2 = (("v_" + san1) if ((c0 >= 48) and (c0 <= 57)) else san1)
    san3 = (
        (
            ("u" + san2)
            if (al_truthy(xal_str_starts_with_p(san2, "__xal_")) or
                al_truthy(xal_str_starts_with_p(san2, "_xa_result")) or
                al_truthy(xal_str_starts_with_p(san2, "_h_req")) or
                al_equal(san2, "_h") or
                al_equal(san2, "_"))
            else san2
        )
        if al_num_eq(al_at(san2, 0), 95)
        else san2
    )
    if al_truthy(xal_lean_keyword_p(san3)):
        return (san3 + "_v")
    else:
        return san3

# Encode lexical identifiers injectively in a namespace reserved by
# xal-lean-ident. A local cannot capture a different local or an emitted helper.
def xal_var_encode_loop(raw, i, n, start, acc):
    if (i >= n):
        if ((acc is None) and al_num_eq(start, 0)):
            return raw
        else:
            acc1 = (cons(al_sub(raw, start, n), acc) if (start < n) else acc)
            return bytes_concat(reverse(acc1))
    else:
        byte = al_at(raw, i)
        if (al_truthy(xal_is_ident_char(byte)) and (not al_num_eq(byte, 95))):
            return xal_var_encode_loop(raw, al_wrap((i + 1)), n, start, acc)
        else:
            acc1 = (cons(al_sub(raw, start, i), acc) if (i > start) else acc)
            return xal_var_encode_loop(raw, al_wrap((i + 1)), n, al_wrap((i + 1)), cons(("_" + str(byte) + "_"), acc1))

# Encodes a local variable name injectively into the `__xal_var_` namespace so locals cannot clash or shadow helpers.
def xal_lean_var(sym_2):
    raw = str(sym_2)
    return ("__xal_var_" + xal_var_encode_loop(raw, 0, al_len(raw), 0, None))

# Escapes quotes, backslashes, and control characters for Lean 4 string literals.
def xal_esc_loop(s, i, n, start, acc):
    if (i >= n):
        if ((acc is None) and al_num_eq(start, 0)):
            return s
        else:
            acc1 = (cons(al_sub(s, start, n), acc) if (start < n) else acc)
            return bytes_concat(reverse(acc1))
    else:
        c = al_at(s, i)
        esc = (lambda __xar_k: ("\\\"" if al_equal(__xar_k, 34) else ("\\\\" if al_equal(__xar_k, 92) else ("\\n" if al_equal(__xar_k, 10) else ("\\r" if al_equal(__xar_k, 13) else ("\\t" if al_equal(__xar_k, 9) else None))))))(c)
        if (esc is None):
            return xal_esc_loop(s, al_wrap((i + 1)), n, start, acc)
        else:
            acc1 = (cons(al_sub(s, start, i), acc) if (i > start) else acc)
            return xal_esc_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons(esc, acc1))

# Wraps an Alien string in escaped double quotes for Lean 4 source emission.
def xal_lean_str(s):
    return ("\"" + xal_esc_loop(s, 0, al_len(s), 0, None) + "\"")

# Injective model tag of a data variant: the length-prefixed type name fixes the type/variant boundary, so
# (data a_b (c)) and (data a (b_c)) get distinct tags (__data_3:a_b:c vs __data_1:a:b_c).  Only this prefix ever
# starts a tag; every other AVal.err message is a short fixed word (type, div0, not-fixnum, ...).
def xal_data_tag(ty, variant):
    return ("__data_" + str(al_len(str(ty))) + ":" + str(ty) + ":" + str(variant))

# Formats a Lean 4 integer literal, parenthesizing negative numbers to prevent application precedence bugs.
def xal_lean_int(n):
    if (n < 0):
        return ("(" + str(n) + ")")
    else:
        return str(n)

# Lists wildcard patterns for every `AVal` constructor to auto-generate off-diagonal `decAVal` branches.
def xal_aval_ctor_pats():
    return [
        ".nil",
        ".int _",
        ".float _",
        ".str _",
        ".sym _",
        ".pair _ _",
        ".vec _",
        ".rawStruct _ _ _",
        ".i64vec _",
        ".f64vec _",
        ".f32vec _",
        ".i32vec _",
        ".u8vec _",
        ".map _",
        ".err _",
        ".strbuf _"
    ]

# Prebuild the two fixed fragments of each disequality clause, sharing them across the matrix.
def xal_decaval_fragments(ps, acc):
    if (ps is None):
        return reverse(acc)
    else:
        p = head(ps)
        return xal_decaval_fragments(tail(ps), cons(cons(("  | " + p + ", "), (p + " => isFalse (by intro h; cases h)\n")), acc))

# Emit the off-diagonal clauses in constructor order, omitting the shared diagonal entry.
def xal_decaval_offdiag_inner(p1, all, acc):
    if (all is None):
        return acc
    else:
        p2 = head(all)
        return xal_decaval_offdiag_inner(p1, tail(all), (acc if al_eq(p1, p2) else cons(tail(p2), cons(head(p1), acc))))

# Assemble the complete matrix in one final join to keep Lean branch order stable.
def xal_decaval_offdiag_loop(ps, all, acc):
    if (ps is None):
        return bytes_concat(reverse(acc))
    else:
        return xal_decaval_offdiag_loop(tail(ps), all, xal_decaval_offdiag_inner(head(ps), all, acc))

# Generate every distinct constructor case so `DecidableEq AVal` needs no overlapping catch-all.
def xal_emit_decaval_offdiag():
    ps = xal_decaval_fragments(xal_aval_ctor_pats(), None)
    return xal_decaval_offdiag_loop(ps, ps, None)

# Wave-T11 `fixnump` prelude chunk: `t` exactly for an exact integer inside Alien's 61-bit tagged-fixnum range
# [-2^60, 2^60 - 1], so a wider BigInt, a float and every non-number are nil and a true `fixnump` test soundly
# narrows an `int` or `num` value into the `i64` domain.
# local
def xal_emit_prelude_fix61() -> str:
    return bytes_concat(
        [
            "@[simp] def aIsFix61 : AVal -> AVal\n",
            "  | AVal.int n => if decide (-1152921504606846976 ≤ n ∧ n ≤ 1152921504606846975) then aTrue else AVal.nil\n",
            "  | _ => AVal.nil\n"
        ]
    )

# Declare the boxed value type shared by the model and the generated definitions.
# local
def xal_emit_prelude_aval() -> str:
    return bytes_concat(
        [
            "set_option linter.unusedVariables false\n",
            "set_option linter.unusedSectionVars false\n\n",
            "inductive AVal where\n",
            "  | nil : AVal\n",
            "  | int : Int -> AVal\n",
            "  | float : UInt64 -> AVal\n",
            "  | str : List UInt8 -> AVal\n",
            "  | sym : String -> AVal\n",
            "  | pair : AVal -> AVal -> AVal\n",
            "  | vec : List AVal -> AVal\n",
            "  | rawStruct : Nat -> String -> List AVal -> AVal\n",
            "  | i64vec : List Int -> AVal\n",
            "  | f64vec : List UInt64 -> AVal\n",
            "  | f32vec : List UInt32 -> AVal\n",
            "  | i32vec : List Int -> AVal\n",
            "  | u8vec : List Int -> AVal\n",
            "  | map : List (AVal × AVal) -> AVal\n",
            "  | err : String -> AVal\n",
            "  | strbuf : List UInt8 -> AVal\n",
            "  deriving Repr, BEq\n\n"
        ]
    )

# Emit structural DecidableEq for AVal separately from runtime value equality.
# local
def xal_emit_prelude_decidable_equality() -> str:
    return bytes_concat(
        [
            "mutual\n",
            "def decAVal : (a b : AVal) -> Decidable (a = b)\n",
            "  | .nil, .nil => isTrue rfl\n",
            "  | .int a, .int b => if h : a = b then isTrue (by subst h; rfl) else isFalse (by intro he; cases he; exact h rfl)\n",
            "  | .float a, .float b => if h : a = b then isTrue (by subst h; rfl) else isFalse (by intro he; cases he; exact h rfl)\n",
            "  | .str a, .str b => if h : a = b then isTrue (by subst h; rfl) else isFalse (by intro he; cases he; exact h rfl)\n",
            "  | .sym a, .sym b => if h : a = b then isTrue (by subst h; rfl) else isFalse (by intro he; cases he; exact h rfl)\n",
            "  | .pair a1 a2, .pair b1 b2 =>\n",
            "    match decAVal a1 b1, decAVal a2 b2 with\n",
            "    | isTrue h1, isTrue h2 => isTrue (by subst h1; subst h2; rfl)\n",
            "    | isFalse h1, _ => isFalse (by intro he; cases he; exact h1 rfl)\n",
            "    | _, isFalse h2 => isFalse (by intro he; cases he; exact h2 rfl)\n",
            "  | .vec xs, .vec ys =>\n",
            "    match decAValList xs ys with\n",
            "    | isTrue h => isTrue (by subst h; rfl)\n",
            "    | isFalse h => isFalse (by intro he; cases he; exact h rfl)\n",
            "  | .rawStruct k1 t1 xs, .rawStruct k2 t2 ys =>\n",
            "    if hk : k1 = k2 then\n",
            "      if ht : t1 = t2 then\n",
            "        match decAValList xs ys with\n",
            "        | isTrue h => isTrue (by subst hk; subst ht; subst h; rfl)\n",
            "        | isFalse h => isFalse (by intro he; cases he; exact h rfl)\n",
            "      else isFalse (by intro he; cases he; exact ht rfl)\n",
            "    else isFalse (by intro he; cases he; exact hk rfl)\n",
            "  | .i64vec xs, .i64vec ys => if h : xs = ys then isTrue (by subst h; rfl) else isFalse (by intro he; cases he; exact h rfl)\n",
            "  | .f64vec xs, .f64vec ys => if h : xs = ys then isTrue (by subst h; rfl) else isFalse (by intro he; cases he; exact h rfl)\n",
            "  | .f32vec xs, .f32vec ys => if h : xs = ys then isTrue (by subst h; rfl) else isFalse (by intro he; cases he; exact h rfl)\n",
            "  | .i32vec xs, .i32vec ys => if h : xs = ys then isTrue (by subst h; rfl) else isFalse (by intro he; cases he; exact h rfl)\n",
            "  | .u8vec xs, .u8vec ys => if h : xs = ys then isTrue (by subst h; rfl) else isFalse (by intro he; cases he; exact h rfl)\n",
            "  | .map xs, .map ys =>\n",
            "    match decAValPairs xs ys with\n",
            "    | isTrue h => isTrue (by subst h; rfl)\n",
            "    | isFalse h => isFalse (by intro he; cases he; exact h rfl)\n",
            "  | .err a, .err b => if h : a = b then isTrue (by subst h; rfl) else isFalse (by intro he; cases he; exact h rfl)\n",
            "  | .strbuf a, .strbuf b => if h : a = b then isTrue (by subst h; rfl) else isFalse (by intro he; cases he; exact h rfl)\n",
            xal_emit_decaval_offdiag(),
            "def decAValList : (xs ys : List AVal) -> Decidable (xs = ys)\n",
            "  | [], [] => isTrue rfl\n",
            "  | x :: xs, y :: ys =>\n",
            "    match decAVal x y, decAValList xs ys with\n",
            "    | isTrue h1, isTrue h2 => isTrue (by subst h1; subst h2; rfl)\n",
            "    | isFalse h1, _ => isFalse (by intro he; cases he; exact h1 rfl)\n",
            "    | _, isFalse h2 => isFalse (by intro he; cases he; exact h2 rfl)\n",
            "  | [], _ :: _ | _ :: _, [] => isFalse (by intro h; cases h)\n",
            "def decAValPairs : (xs ys : List (AVal × AVal)) -> Decidable (xs = ys)\n",
            "  | [], [] => isTrue rfl\n",
            "  | (k1, v1) :: xs, (k2, v2) :: ys =>\n",
            "    match decAVal k1 k2, decAVal v1 v2, decAValPairs xs ys with\n",
            "    | isTrue hk, isTrue hv, isTrue hr => isTrue (by subst hk; subst hv; subst hr; rfl)\n",
            "    | isFalse hk, _, _ => isFalse (by intro he; cases he; exact hk rfl)\n",
            "    | _, isFalse hv, _ => isFalse (by intro he; cases he; exact hv rfl)\n",
            "    | _, _, isFalse hr => isFalse (by intro he; cases he; exact hr rfl)\n",
            "  | [], _ :: _ | _ :: _, [] => isFalse (by intro h; cases h)\n",
            "end\n\n",
            "instance : DecidableEq AVal := decAVal\n\n"
        ]
    )

# Declare the abstract interpreter for unmodelled values and the basic truth predicates.
# local
def xal_emit_prelude_interpretation() -> str:
    return bytes_concat(
        [
            "instance : Inhabited AVal := ⟨AVal.nil⟩\n",
            "-- Unspecified operations take an explicit interpretation, with no global instance or default result.\n",
            "class AValModel where\n",
            "  unmodelled : String -> AVal -> AVal\n",
            "  isPid : AVal -> Bool\n",
            "  isUnmodelledTag : String -> AVal -> Bool\n\n",
            "variable [AValModel]\n\n",
            "def aUnmodelled (tag : String) (v : AVal) : AVal := AValModel.unmodelled tag v\n\n",
            "-- Arithmetic over two UNVALIDATED ints could operate on floats at runtime; leave its result unspecified.\n",
            "def aUtdInt (op : String) (a b : Int) : Int :=\n",
            "  match aUnmodelled op (AVal.pair (AVal.int a) (AVal.int b)) with\n",
            "  | AVal.int n => n\n",
            "  | _ => 0\n\n",
            "abbrev aTrue : AVal := AVal.sym \"t\"\n",
            "@[simp] def aBool (b : Bool) : AVal := if b then aTrue else AVal.nil\n",
            "@[simp] def aTruth : AVal -> Bool | AVal.nil => false | _ => true\n",
            "@[simp] def aIsErr : AVal -> Bool | AVal.err _ => true | _ => false\n",
            "@[simp] theorem aTruth_aBool (b : Bool) : aTruth (aBool b) = b := by cases b <;> rfl\n\n"
        ]
    )

# Emit exact arithmetic, wrapped fixnum operations, and scalar comparisons.
# local
def xal_emit_prelude_numbers() -> str:
    return bytes_concat(
        [
            "@[simp] def aAdd : AVal -> AVal -> AVal | AVal.int a, AVal.int b => AVal.int (a + b) | AVal.float a, AVal.float b => AVal.float (Float.ofBits a + Float.ofBits b).toBits | _, _ => AVal.err \"type\"\n",
            "@[simp] def aSub : AVal -> AVal -> AVal | AVal.int a, AVal.int b => AVal.int (a - b) | AVal.float a, AVal.float b => AVal.float (Float.ofBits a - Float.ofBits b).toBits | _, _ => AVal.err \"type\"\n",
            "@[simp] def aMul : AVal -> AVal -> AVal | AVal.int a, AVal.int b => AVal.int (a * b) | AVal.float a, AVal.float b => AVal.float (Float.ofBits a * Float.ofBits b).toBits | _, _ => AVal.err \"type\"\n",
            "@[simp] def aDiv : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if b == 0 then AVal.err \"div0\" else AVal.int (Int.fdiv a b) | AVal.float a, AVal.float b => AVal.float (Float.ofBits a / Float.ofBits b).toBits | _, _ => AVal.err \"type\"\n",
            "@[simp] def aMod : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if b == 0 then AVal.err \"div0\" else AVal.int (Int.fmod a b) | _, _ => AVal.err \"type\"\n",
            "abbrev aFxModVal : Int := 2305843009213693952\n",
            "abbrev aFxHalf   : Int := 1152921504606846976\n",
            "@[simp] def aIsFix (n : Int) : Bool := decide (n >= -aFxHalf ∧ n < aFxHalf)\n",
            "@[simp] def aFxWrap (n : Int) : Int :=\n",
            "  let m := Int.emod n aFxModVal\n",
            "  if m >= aFxHalf then m - aFxModVal else m\n",
            "@[simp] def aFxAddInt (a b : Int) : Int := aFxWrap (aFxWrap a + aFxWrap b)\n",
            "@[simp] def aFxSubInt (a b : Int) : Int := aFxWrap (aFxWrap a - aFxWrap b)\n",
            "@[simp] def aFxMulInt (a b : Int) : Int := aFxWrap (aFxWrap a * aFxWrap b)\n",
            "-- rt_b_fxmulhi: floor(a * b / 2^60) of the exact product, wrapped like fx* (only -2^60 * -2^60 wraps).\n",
            "@[simp] def aFxMulHiInt (a b : Int) : Int := aFxWrap (Int.fdiv (aFxWrap a * aFxWrap b) aFxHalf)\n",
            "@[simp] def aFxDivInt (a b : Int) : Int :=\n",
            "  let b' := aFxWrap b\n",
            "  if b' == 0 then 0 else aFxWrap (Int.fdiv (aFxWrap a) b')\n",
            "private theorem aFxWrap_of_bounds {n : Int} (h1 : -aFxHalf ≤ n) (h2 : n < aFxHalf) : aFxWrap n = n := by\n",
            "  simp only [aFxWrap, aFxModVal, aFxHalf] at *\n",
            "  by_cases hn : 0 ≤ n\n",
            "  · have hm : Int.emod n 2305843009213693952 = n := Int.emod_eq_of_lt hn (by omega)\n",
            "    rw [hm]; split <;> omega\n",
            "  · have hm : Int.emod n 2305843009213693952 = n + 2305843009213693952 := by\n",
            "      have h1 : Int.emod (n + 2305843009213693952) 2305843009213693952 = Int.emod n 2305843009213693952 :=\n",
            "        Int.add_emod_right n 2305843009213693952\n",
            "      rw [← h1]; exact Int.emod_eq_of_lt (by omega) (by omega)\n",
            "    rw [hm]; split <;> omega\n",
            "private theorem aFxWrap_bound_lo (n : Int) : -aFxHalf ≤ aFxWrap n := by\n",
            "  simp only [aFxWrap, aFxModVal, aFxHalf]\n",
            "  have h0 : 0 ≤ Int.emod n 2305843009213693952 := Int.emod_nonneg n (by omega)\n",
            "  have h1 : Int.emod n 2305843009213693952 < 2305843009213693952 := Int.emod_lt_of_pos n (by omega)\n",
            "  split <;> omega\n",
            "private theorem aFxWrap_bound_hi (n : Int) : aFxWrap n < aFxHalf := by\n",
            "  simp only [aFxWrap, aFxModVal, aFxHalf]\n",
            "  have h0 : 0 ≤ Int.emod n 2305843009213693952 := Int.emod_nonneg n (by omega)\n",
            "  have h1 : Int.emod n 2305843009213693952 < 2305843009213693952 := Int.emod_lt_of_pos n (by omega)\n",
            "  split <;> omega\n",
            "private theorem aFxWrap_idem (n : Int) : aFxWrap (aFxWrap n) = aFxWrap n :=\n",
            "  aFxWrap_of_bounds (aFxWrap_bound_lo n) (aFxWrap_bound_hi n)\n",
            "private theorem aFxWrap_aFxAddInt (a b : Int) : aFxWrap (aFxAddInt a b) = aFxAddInt a b := aFxWrap_idem _\n",
            "private theorem aFxWrap_aFxSubInt (a b : Int) : aFxWrap (aFxSubInt a b) = aFxSubInt a b := aFxWrap_idem _\n",
            "private theorem aFxWrap_aFxMulInt (a b : Int) : aFxWrap (aFxMulInt a b) = aFxMulInt a b := aFxWrap_idem _\n",
            "private theorem aFxWrap_aFxDivInt (a b : Int) : aFxWrap (aFxDivInt a b) = aFxDivInt a b := by\n",
            "  simp only [aFxDivInt]; split\n",
            "  · exact aFxWrap_of_bounds (by simp only [aFxHalf]; omega) (by simp only [aFxHalf]; omega)\n",
            "  · exact aFxWrap_idem _\n",
            "private theorem aFxMulInt_of_small {a b : Int} (ha0 : -1000000000 ≤ a) (ha1 : a ≤ 1000000000) (hb0 : -1000000000 ≤ b) (hb1 : b ≤ 1000000000) : aFxMulInt a b = a * b := by\n",
            "  have hwa : aFxWrap a = a := aFxWrap_of_bounds (by simp only [aFxHalf]; omega) (by simp only [aFxHalf]; omega)\n",
            "  have hwb : aFxWrap b = b := aFxWrap_of_bounds (by simp only [aFxHalf]; omega) (by simp only [aFxHalf]; omega)\n",
            "  have h1 : 0 ≤ (1000000000 + a) * (1000000000 - b) := Int.mul_nonneg (by omega) (by omega)\n",
            "  have h2 : 0 ≤ (1000000000 - a) * (1000000000 + b) := Int.mul_nonneg (by omega) (by omega)\n",
            "  have h3 : (1000000000 + a) * (1000000000 - b) + (1000000000 - a) * (1000000000 + b) = 2000000000000000000 - 2 * (a * b) := by grind\n",
            "  have h4 : 0 ≤ (1000000000 + a) * (1000000000 + b) := Int.mul_nonneg (by omega) (by omega)\n",
            "  have h5 : 0 ≤ (1000000000 - a) * (1000000000 - b) := Int.mul_nonneg (by omega) (by omega)\n",
            "  have h6 : (1000000000 + a) * (1000000000 + b) + (1000000000 - a) * (1000000000 - b) = 2000000000000000000 + 2 * (a * b) := by grind\n",
            "  have hp1 : -aFxHalf ≤ a * b := by simp only [aFxHalf]; omega\n",
            "  have hp2 : a * b < aFxHalf := by simp only [aFxHalf]; omega\n",
            "  simp only [aFxMulInt, hwa, hwb, aFxWrap_of_bounds hp1 hp2]\n",
            "@[simp] def aFxModInt (a b : Int) : Int :=\n",
            "  let b' := aFxWrap b\n",
            "  if b' == 0 then 0 else aFxWrap (Int.fmod (aFxWrap a) b')\n",
            "@[simp] def aFxAndInt (a b : Int) : Int :=\n",
            "  aFxWrap (Int.ofNat ((Int.emod a aFxModVal).toNat &&& (Int.emod b aFxModVal).toNat))\n",
            "@[simp] def aFxOrInt (a b : Int) : Int :=\n",
            "  aFxWrap (Int.ofNat ((Int.emod a aFxModVal).toNat ||| (Int.emod b aFxModVal).toNat))\n",
            "@[simp] def aFxXorInt (a b : Int) : Int :=\n",
            "  aFxWrap (Int.ofNat ((Int.emod a aFxModVal).toNat ^^^ (Int.emod b aFxModVal).toNat))\n",
            "@[simp] def aFxShlInt (a b : Int) : Int :=\n",
            "  let s := (Int.emod (aFxWrap b) 64).toNat\n",
            "  aFxWrap (Int.ofNat ((Int.emod a aFxModVal).toNat <<< s))\n",
            "@[simp] def aFxShrInt (a b : Int) : Int :=\n",
            "  let s := (Int.emod (aFxWrap b) 64).toNat\n",
            "  aFxWrap (Int.fdiv (aFxWrap a) ((2 : Int) ^ s))\n",
            "@[simp] def aFxAdd : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then AVal.int (aFxAddInt a b) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
            "@[simp] def aFxSub : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then AVal.int (aFxSubInt a b) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
            "@[simp] def aFxMul : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then AVal.int (aFxMulInt a b) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
            "@[simp] def aFxMulHi : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then AVal.int (aFxMulHiInt a b) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
            "@[simp] def aFxDiv : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if !(aIsFix a && aIsFix b) then AVal.err \"not-fixnum\" else if b == 0 then AVal.err \"div0\" else AVal.int (aFxWrap (Int.fdiv a b)) | _, _ => AVal.err \"not-fixnum\"\n",
            "@[simp] def aFxMod : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if !(aIsFix a && aIsFix b) then AVal.err \"not-fixnum\" else if b == 0 then AVal.err \"div0\" else AVal.int (aFxWrap (Int.fmod a b)) | _, _ => AVal.err \"not-fixnum\"\n",
            "@[simp] def aFxAnd : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then AVal.int (aFxAndInt a b) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
            "@[simp] def aFxOr  : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then AVal.int (aFxOrInt a b) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
            "@[simp] def aFxXor : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then AVal.int (aFxXorInt a b) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
            "@[simp] def aFxShl : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then AVal.int (aFxShlInt a b) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
            "@[simp] def aFxShr : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then AVal.int (aFxShrInt a b) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
            "@[simp] def aFxShlLit : AVal -> Int -> AVal | AVal.int a, k => if aIsFix a then AVal.int (aFxShlInt a k) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
            "@[simp] def aFxShrLit : AVal -> Int -> AVal | AVal.int a, k => if aIsFix a then AVal.int (aFxShrInt a k) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
            "@[simp] def aLt : AVal -> AVal -> AVal | AVal.int a, AVal.int b => aBool (decide (a < b)) | AVal.float a, AVal.float b => aBool (Float.ofBits a < Float.ofBits b) | _, _ => AVal.err \"type\"\n",
            "@[simp] def aGt : AVal -> AVal -> AVal | AVal.int a, AVal.int b => aBool (decide (a > b)) | AVal.float a, AVal.float b => aBool (Float.ofBits b < Float.ofBits a) | _, _ => AVal.err \"type\"\n",
            "@[simp] def aLe : AVal -> AVal -> AVal | AVal.int a, AVal.int b => aBool (decide (a <= b)) | _, _ => AVal.err \"type\"\n",
            "@[simp] def aGe : AVal -> AVal -> AVal | AVal.int a, AVal.int b => aBool (decide (a >= b)) | _, _ => AVal.err \"type\"\n",
            "@[simp] def aNumEq : AVal -> AVal -> AVal | AVal.int a, AVal.int b => aBool (decide (a = b)) | AVal.float a, AVal.float b => aBool (Float.ofBits a == Float.ofBits b) | _, _ => AVal.err \"type\"\n",
            "@[simp] def aFxLt : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then aBool (decide (a < b)) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
            "@[simp] def aFxGt : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then aBool (decide (a > b)) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
            "@[simp] def aFxLe : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then aBool (decide (a <= b)) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
            "@[simp] def aFxGe : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then aBool (decide (a >= b)) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
            "@[simp] def aFxEq : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then aBool (decide (a = b)) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
            "@[simp] def aEq : AVal -> AVal -> AVal\n",
            "  | AVal.nil, AVal.nil => aTrue\n",
            "  | AVal.sym a, AVal.sym b => aBool (decide (a = b))\n",
            "  | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then aBool (decide (a = b)) else if aIsFix a || aIsFix b then AVal.nil else AVal.err \"eq-bigint\"\n",
            "  | AVal.nil, _ | _, AVal.nil | AVal.sym _, _ | _, AVal.sym _ => AVal.nil\n",
            "  | AVal.int a, _ => if aIsFix a then AVal.nil else AVal.err \"eq-bigint\"\n",
            "  | _, AVal.int b => if aIsFix b then AVal.nil else AVal.err \"eq-bigint\"\n",
            "  | _, _ => AVal.err \"eq-heap\"\n"
        ]
    )

# Emit recursive value equality and the NaN scans used by equality and map operations.
# local
def xal_emit_prelude_value_equality() -> str:
    return bytes_concat(
        [
            "@[simp] def aPairListAny (p : AVal × AVal -> Bool) : List (AVal × AVal) -> Bool\n",
            "  | [] => false\n",
            "  | hd :: tl => p hd || aPairListAny p tl\n",
            "@[simp] def aPairListAll (p : AVal × AVal -> Bool) : List (AVal × AVal) -> Bool\n",
            "  | [] => true\n",
            "  | hd :: tl => p hd && aPairListAll p tl\n",
            "@[simp] def aF64ListEq : List UInt64 -> List UInt64 -> Bool\n",
            "  | [], [] => true\n",
            "  | x :: xs, y :: ys => (Float.ofBits x == Float.ofBits y) && aF64ListEq xs ys\n",
            "  | _, _ => false\n",
            "@[simp] def aF32ListEq : List UInt32 -> List UInt32 -> Bool\n",
            "  | [], [] => true\n",
            "  | x :: xs, y :: ys => ((Float32.ofBits x).toFloat == (Float32.ofBits y).toFloat) && aF32ListEq xs ys\n",
            "  | _, _ => false\n",
            "mutual\n",
            "@[simp] def aValEq : AVal -> AVal -> Bool\n",
            "  | .nil, .nil => true\n",
            "  | .int a, .int b => decide (a = b)\n",
            "  | .float a, .float b => Float.ofBits a == Float.ofBits b\n",
            "  | .str a, .str b => decide (a = b)\n",
            "  | .sym a, .sym b => decide (a = b)\n",
            "  | .pair a1 a2, .pair b1 b2 => aValEq a1 b1 && aValEq a2 b2\n",
            "  | .vec xs, .vec ys => aValListEq xs ys\n",
            "  | .rawStruct k1 t1 xs, .rawStruct k2 t2 ys => decide (k1 = k2 ∧ t1 = t2) && aValListEq xs ys\n",
            "  | .rawStruct _ t xs, .vec (.sym t' :: ys) => decide (t = t') && aValListEq xs ys\n",
            "  | .vec (.sym t' :: xs), .rawStruct _ t ys => decide (t' = t) && aValListEq xs ys\n",
            "  | .i64vec xs, .i64vec ys => decide (xs = ys)\n",
            "  | .f64vec xs, .f64vec ys => aF64ListEq xs ys\n",
            "  | .f32vec xs, .f32vec ys => aF32ListEq xs ys\n",
            "  | .i32vec xs, .i32vec ys => decide (xs = ys)\n",
            "  | .u8vec xs, .u8vec ys => decide (xs = ys)\n",
            "  | .map xs, .map ys => aMapFwdEq xs ys && aPairListAll (fun q => aMapMemEq xs q.1 q.2) ys\n",
            "  | .err a, .err b => decide (a = b)\n",
            "  | _, _ => false\n",
            "@[simp] def aValListEq : List AVal -> List AVal -> Bool\n",
            "  | [], [] => true\n",
            "  | x :: xs, y :: ys => aValEq x y && aValListEq xs ys\n",
            "  | _, _ => false\n",
            "@[simp] def aMapFwdEq : List (AVal × AVal) -> List (AVal × AVal) -> Bool\n",
            "  | [], _ => true\n",
            "  | (k, v) :: rest, ys => aPairListAny (fun q => aValEq k q.1 && aValEq v q.2) ys && aMapFwdEq rest ys\n",
            "@[simp] def aMapMemEq : List (AVal × AVal) -> AVal -> AVal -> Bool\n",
            "  | [], _, _ => false\n",
            "  | (k, v) :: rest, k', v' => (aValEq k k' && aValEq v v') || aMapMemEq rest k' v'\n",
            "end\n",
            "@[simp] def aF64IsNaN (b : UInt64) : Bool :=\n",
            "  ((b &&& (0x7FF0000000000000 : UInt64)) == (0x7FF0000000000000 : UInt64)) &&\n",
            "  ((b &&& (0x000FFFFFFFFFFFFF : UInt64)) != (0 : UInt64))\n",
            "@[simp] def aF32IsNaN (b : UInt32) : Bool :=\n",
            "  ((b &&& (0x7F800000 : UInt32)) == (0x7F800000 : UInt32)) &&\n",
            "  ((b &&& (0x007FFFFF : UInt32)) != (0 : UInt32))\n",
            "@[simp] def aF64ListHasNaN : List UInt64 -> Bool\n",
            "  | [] => false\n",
            "  | x :: xs => aF64IsNaN x || aF64ListHasNaN xs\n",
            "@[simp] def aF32ListHasNaN : List UInt32 -> Bool\n",
            "  | [] => false\n",
            "  | x :: xs => aF32IsNaN x || aF32ListHasNaN xs\n",
            "mutual\n",
            "-- A builder is also opaque here: runtime `equal` on a strbuf is unspecified, so every comparison with one\n",
            "-- (equal, case, assoc, member, map keys) stays model-dependent.\n",
            "@[simp] def aHasNaN : AVal -> Bool\n",
            "  | .float b => aF64IsNaN b\n",
            "  | .strbuf _ => true\n",
            "  | .f64vec xs => aF64ListHasNaN xs\n",
            "  | .f32vec xs => aF32ListHasNaN xs\n",
            "  | .pair a b => aHasNaN a || aHasNaN b\n",
            "  | .vec xs => aHasNaNList xs\n",
            "  | .rawStruct _ _ xs => aHasNaNList xs\n",
            "  | .map xs => aHasNaNPairs xs\n",
            "  | _ => false\n",
            "@[simp] def aHasNaNList : List AVal -> Bool\n",
            "  | [] => false\n",
            "  | x :: xs => aHasNaN x || aHasNaNList xs\n",
            "@[simp] def aHasNaNPairs : List (AVal × AVal) -> Bool\n",
            "  | [] => false\n",
            "  | (k, v) :: xs => aHasNaN k || aHasNaN v || aHasNaNPairs xs\n",
            "end\n"
        ]
    )

# Recognize the length-prefixed marker used for runtime ADT tags.
# local
def xal_emit_prelude_data_tag_marker() -> str:
    return bytes_concat(
        [
            "@[simp] def aIsDataTagStr (s : String) : Bool :=\n",
            "  match s.toList with\n",
            "  | '_' :: '_' :: 'd' :: 'a' :: 't' :: 'a' :: '_' :: _ => true\n",
            "  | _ => false\n"
        ]
    )

# Emit guarded equality, pattern matching, and basic pair and predicate operations.
# local
def xal_emit_prelude_matching() -> str:
    return bytes_concat(
        [
            "mutual\n",
            "@[simp] def aHasDataTagIntCmp : AVal -> AVal -> Bool\n",
            "  | .err s, .int _ => aIsDataTagStr s\n",
            "  | .int _, .err s => aIsDataTagStr s\n",
            "  | .pair a1 a2, .pair b1 b2 => aHasDataTagIntCmp a1 b1 || aHasDataTagIntCmp a2 b2\n",
            "  | .vec xs, .vec ys => decide (xs.length = ys.length) && aHasDataTagIntCmpList xs ys\n",
            "  | .rawStruct _ t xs, .vec (.sym t' :: ys) => decide (t = t' ∧ xs.length = ys.length) && aHasDataTagIntCmpList xs ys\n",
            "  | .vec (.sym t' :: xs), .rawStruct _ t ys => decide (t' = t ∧ xs.length = ys.length) && aHasDataTagIntCmpList xs ys\n",
            "  | .rawStruct k1 t1 xs, .rawStruct k2 t2 ys => decide (k1 = k2 ∧ t1 = t2 ∧ xs.length = ys.length) && aHasDataTagIntCmpList xs ys\n",
            "  | .map xs, .map ys => aHasDataTagIntCmpMap xs ys\n",
            "  | _, _ => false\n",
            "@[simp] def aHasDataTagIntCmpList : List AVal -> List AVal -> Bool\n",
            "  | [], [] => false\n",
            "  | x :: xs, y :: ys => aHasDataTagIntCmp x y || aHasDataTagIntCmpList xs ys\n",
            "  | _, _ => false\n",
            "@[simp] def aHasDataTagIntCmpMap : List (AVal × AVal) -> List (AVal × AVal) -> Bool\n",
            "  | [], _ => false\n",
            "  | (k, v) :: rest, ys => aPairListAny (fun q => aHasDataTagIntCmp k q.1 || aHasDataTagIntCmp v q.2) ys || aHasDataTagIntCmpMap rest ys\n",
            "end\n",
            "@[simp] def aEqual (a b : AVal) : AVal :=\n",
            "  if aHasNaN a || aHasNaN b then aUnmodelled \"equal-nan\" (AVal.pair a b)\n",
            "  else if aHasDataTagIntCmp a b then aUnmodelled \"equal-data-tag\" (AVal.pair a b)\n",
            "  else aBool (aValEq a b)\n",
            "-- An undecidable key comparison yields a marker over the scrutinee AND every remaining key: a 1-element list\n",
            "-- keeps the single-key \"case-opaque\" form expected by `alien-fuzz`'s `aCaseHit_int`, while multi-key lists use\n",
            "-- \"case-opaque-list\" over the remaining vector so neither later keys nor a 1-key vector can collide.\n",
            "@[simp] def aCaseHit (sc : AVal) : List AVal -> AVal\n",
            "  | [] => AVal.nil\n",
            "  | [k] =>\n",
            "    if aHasNaN sc || aHasNaN k || aHasDataTagIntCmp sc k then aUnmodelled \"case-opaque\" (AVal.pair sc k)\n",
            "    else if aValEq sc k then aTrue\n",
            "    else AVal.nil\n",
            "  | k :: k2 :: rest =>\n",
            "    if aHasNaN sc || aHasNaN k || aHasDataTagIntCmp sc k then aUnmodelled \"case-opaque-list\" (AVal.pair sc (AVal.vec (k :: k2 :: rest)))\n",
            "    else if aValEq sc k then aTrue\n",
            "    else aCaseHit sc (k2 :: rest)\n",
            "@[simp] def aPatEq (a b : AVal) : Option Bool :=\n",
            "  if aHasNaN a || aHasNaN b || aHasDataTagIntCmp a b then none else some (aValEq a b)\n",
            "@[simp] def aPatAnd : Option Bool -> Option Bool -> Option Bool\n",
            "  | some false, _ => some false\n",
            "  | some true, b => b\n",
            "  | none, some false => some false\n",
            "  | none, _ => none\n",
            "@[simp] def aPatOr : Option Bool -> Option Bool -> Option Bool\n",
            "  | some true, _ => some true\n",
            "  | some false, b => b\n",
            "  | none, _ => none\n",
            "-- Selects a `match` arm from its pattern test: a decided test picks the arm or the fallthrough outright, while\n",
            "-- an undecidable (none) test yields the model-dependent marker u, so BOTH the arm body and the fallthrough stay\n",
            "-- live under `if aTruth ...` and neither side's free variables can be discarded by the model.\n",
            "@[simp] def aPatTake : Option Bool -> AVal -> AVal\n",
            "  | some true, _ => aTrue\n",
            "  | some false, _ => AVal.nil\n",
            "  | none, u => u\n\n",
            "@[simp] def aCons (h t : AVal) : AVal := AVal.pair h t\n",
            "@[simp] def aCar : AVal -> AVal | AVal.pair h _ => h | _ => AVal.nil\n",
            "@[simp] def aListHeadOr : AVal -> AVal -> AVal | AVal.pair h _, _ => h | AVal.nil, d => d | _, _ => AVal.err \"list-head-or\"\n",
            "@[simp] def aCdr : AVal -> AVal | AVal.pair _ t => t | _ => AVal.nil\n",
            "@[simp] def aCadr (x : AVal) : AVal := aCar (aCdr x)\n",
            "@[simp] def aCddr (x : AVal) : AVal := aCdr (aCdr x)\n",
            "@[simp] def aCaar (x : AVal) : AVal := aCar (aCar x)\n",
            "@[simp] def aCdar (x : AVal) : AVal := aCdr (aCar x)\n",
            "@[simp] def aList : List AVal -> AVal | [] => AVal.nil | h :: t => AVal.pair h (aList t)\n",
            "@[simp] def aNull : AVal -> AVal | AVal.nil => aTrue | _ => AVal.nil\n",
            "@[simp] def aNot (x : AVal) : AVal := aBool (!aTruth x)\n",
            "@[simp] def aPairp : AVal -> AVal | AVal.pair _ _ => aTrue | _ => AVal.nil\n",
            "@[simp] def aNumP : AVal -> AVal | AVal.int _ => aTrue | _ => AVal.nil\n",
            xal_emit_prelude_fix61(),
            "@[simp] def aSymP : AVal -> AVal | AVal.sym _ => aTrue | _ => AVal.nil\n",
            "@[simp] def aStrP : AVal -> AVal | AVal.str _ => aTrue | _ => AVal.nil\n",
            "@[simp] def aVecP : AVal -> AVal | AVal.vec _ => aTrue | AVal.rawStruct _ _ _ => aTrue | _ => AVal.nil\n",
            "@[simp] def aI64VecP : AVal -> AVal | AVal.i64vec _ => aTrue | _ => AVal.nil\n",
            "@[simp] def aF64VecP : AVal -> AVal | AVal.f64vec _ => aTrue | _ => AVal.nil\n",
            "@[simp] def aF32VecP : AVal -> AVal | AVal.f32vec _ => aTrue | _ => AVal.nil\n",
            "@[simp] def aI32VecP : AVal -> AVal | AVal.i32vec _ => aTrue | _ => AVal.nil\n",
            "@[simp] def aU8VecP : AVal -> AVal | AVal.u8vec _ => aTrue | _ => AVal.nil\n",
            "@[simp] def aMapP : AVal -> AVal | AVal.map _ => aTrue | _ => AVal.nil\n\n"
        ]
    )

# Emit map operations and the disjoint-key rewrite laws in the equality stage.
# local
def xal_emit_prelude_maps() -> str:
    return bytes_concat(
        [
            "-- Keep common scalar keys reducible in kernel computations. Compound keys use native structural equality.\n",
            "@[simp] def aKeyEq : AVal -> AVal -> Bool\n",
            "  | .sym x, .sym y => decide (x = y)\n",
            "  | .str x, .str y => decide (x = y)\n",
            "  | .int x, .int y => decide (x = y)\n",
            "  | .nil, .nil => true\n",
            "  | x, y => aValEq x y\n",
            "@[simp] def aMapEmpty : AVal := AVal.map []\n",
            "@[simp] def aMapAnyDataTagCmp (k : AVal) : List (AVal × AVal) -> Bool\n",
            "  | [] => false\n",
            "  | (k', _) :: rest => aHasDataTagIntCmp k k' || aMapAnyDataTagCmp k rest\n",
            "@[simp] theorem aMapAnyDataTagCmp_sym (s : String) (kvs : List (AVal × AVal)) :\n",
            "    aMapAnyDataTagCmp (AVal.sym s) kvs = false := by\n",
            "  induction kvs with | nil => rfl | cons hd tl ih => simp [aMapAnyDataTagCmp, aHasDataTagIntCmp, ih]\n",
            "@[simp] theorem aMapAnyDataTagCmp_str (s : List UInt8) (kvs : List (AVal × AVal)) :\n",
            "    aMapAnyDataTagCmp (AVal.str s) kvs = false := by\n",
            "  induction kvs with | nil => rfl | cons hd tl ih => simp [aMapAnyDataTagCmp, aHasDataTagIntCmp, ih]\n",
            "@[simp] theorem aMapAnyDataTagCmp_nil (kvs : List (AVal × AVal)) :\n",
            "    aMapAnyDataTagCmp AVal.nil kvs = false := by\n",
            "  induction kvs with | nil => rfl | cons hd tl ih => simp [aMapAnyDataTagCmp, aHasDataTagIntCmp, ih]\n",
            "@[simp] def aMapGetList (k : AVal) : List (AVal × AVal) -> AVal\n",
            "  | [] => AVal.nil\n",
            "  | (k', v') :: rest => if aKeyEq k k' then v' else aMapGetList k rest\n",
            "@[simp] def aMapGet : AVal -> AVal -> AVal\n",
            "  | AVal.map kvs, k => if aHasNaN k then aUnmodelled \"map-get-nan\" (AVal.pair (AVal.map kvs) k) else if aMapAnyDataTagCmp k kvs then aUnmodelled \"map-get-data-tag\" (AVal.pair (AVal.map kvs) k) else aMapGetList k kvs\n",
            "  | _, _ => AVal.nil\n",
            "@[simp] def aMapGetOrList (k d : AVal) : List (AVal × AVal) -> AVal\n",
            "  | [] => d\n",
            "  | (k', v') :: rest => if aKeyEq k k' then v' else aMapGetOrList k d rest\n",
            "-- Wave-T15: call-by-value `map-get-or` evaluates all three arguments, so an error in any of them propagates\n",
            "-- even when the key is present (a trapping default is never discarded).\n",
            "@[simp] def aMapGetOr : AVal -> AVal -> AVal -> AVal\n",
            "  | AVal.err e, _, _ => AVal.err e\n",
            "  | _, AVal.err e, _ => AVal.err e\n",
            "  | _, _, AVal.err e => AVal.err e\n",
            "  | AVal.map kvs, k, d => if aHasNaN k then aUnmodelled \"map-get-or-nan\" (AVal.pair (AVal.map kvs) k) else if aMapAnyDataTagCmp k kvs then aUnmodelled \"map-get-or-data-tag\" (AVal.pair (AVal.map kvs) k) else aMapGetOrList k d kvs\n",
            "  | _, _, _ => AVal.err \"map-get-or\"\n",
            "@[simp] def aMapRemoveList (k : AVal) : List (AVal × AVal) -> List (AVal × AVal)\n",
            "  | [] => []\n",
            "  | (k', v') :: rest => if aKeyEq k k' then aMapRemoveList k rest else (k', v') :: aMapRemoveList k rest\n",
            "@[simp] def aMapPut : AVal -> AVal -> AVal -> AVal\n",
            "  | AVal.map kvs, k, v => if aHasNaN k then aUnmodelled \"map-put-nan\" (AVal.pair (AVal.map kvs) (AVal.pair k v)) else if aMapAnyDataTagCmp k kvs then aUnmodelled \"map-put-data-tag\" (AVal.pair (AVal.map kvs) (AVal.pair k v)) else AVal.map ((k, v) :: aMapRemoveList k kvs)\n",
            "  | m, k, v => if aHasNaN k then aUnmodelled \"map-put-nan\" (AVal.pair m (AVal.pair k v)) else AVal.map [(k, v)]\n",
            "@[simp] def aMapHasList (k : AVal) : List (AVal × AVal) -> Bool\n",
            "  | [] => false\n",
            "  | (k', _) :: rest => if aKeyEq k k' then true else aMapHasList k rest\n",
            "@[simp] def aMapHas : AVal -> AVal -> AVal\n",
            "  | AVal.map kvs, k => if aHasNaN k then aUnmodelled \"map-has-nan\" (AVal.pair (AVal.map kvs) k) else if aMapAnyDataTagCmp k kvs then aUnmodelled \"map-has-data-tag\" (AVal.pair (AVal.map kvs) k) else aBool (aMapHasList k kvs)\n",
            "  | _, _ => AVal.nil\n",
            "@[simp] def aMapDel : AVal -> AVal -> AVal\n",
            "  | AVal.map kvs, k => if aHasNaN k then aUnmodelled \"map-del-nan\" (AVal.pair (AVal.map kvs) k) else if aMapAnyDataTagCmp k kvs then aUnmodelled \"map-del-data-tag\" (AVal.pair (AVal.map kvs) k) else AVal.map (aMapRemoveList k kvs)\n",
            "  | _, _ => AVal.map []\n",
            "@[simp] def aMapLen : AVal -> AVal | AVal.map kvs => AVal.int kvs.length | _ => AVal.nil\n",
            "-- Wave-T15 record predicates: boolean presence, no duplicate keys, and the entry count as a Nat.\n",
            "@[simp] def aMapHasB : AVal -> AVal -> Bool | AVal.map kvs, k => aMapHasList k kvs | _, _ => false\n",
            "@[simp] def aMapNoDupList : List (AVal × AVal) -> Bool\n",
            "  | [] => true\n",
            "  | (k, _) :: rest => !(aMapHasList k rest) && aMapNoDupList rest\n",
            "@[simp] def aMapNoDup : AVal -> Bool | AVal.map kvs => aMapNoDupList kvs | _ => false\n",
            "@[simp] def aMapLenN : AVal -> Nat | AVal.map kvs => kvs.length | _ => 0\n",
            "-- Distinct key classes share no matching stored key.\n",
            "def aKeysDisjoint (k1 k2 : AVal) : Prop :=\n",
            "  aKeyEq k2 k1 = false ∧ ∀ key, aKeyEq k1 key = true → aKeyEq k2 key = false\n",
            "@[simp] theorem aMapGetList_remove_ne (k1 k2 : AVal) (kvs : List (AVal × AVal)) (h : aKeysDisjoint k1 k2) :\n",
            "    aMapGetList k2 (aMapRemoveList k1 kvs) = aMapGetList k2 kvs := by\n",
            "  induction kvs with\n",
            "  | nil => rfl\n",
            "  | cons hd tl ih =>\n",
            "    obtain ⟨k, v⟩ := hd\n",
            "    cases hk : aKeyEq k1 k with\n",
            "    | false => simp [-aKeyEq, aMapGetList, aMapRemoveList, hk, ih]\n",
            "    | true => simp [-aKeyEq, aMapGetList, aMapRemoveList, hk, h.2 k hk, ih]\n",
            "@[simp] theorem aMapGetOrList_remove_ne (k1 k2 d : AVal) (kvs : List (AVal × AVal)) (h : aKeysDisjoint k1 k2) :\n",
            "    aMapGetOrList k2 d (aMapRemoveList k1 kvs) = aMapGetOrList k2 d kvs := by\n",
            "  induction kvs with\n",
            "  | nil => rfl\n",
            "  | cons hd tl ih =>\n",
            "    obtain ⟨k, v⟩ := hd\n",
            "    cases hk : aKeyEq k1 k with\n",
            "    | false => simp [-aKeyEq, aMapGetOrList, aMapRemoveList, hk, ih]\n",
            "    | true => simp [-aKeyEq, aMapGetOrList, aMapRemoveList, hk, h.2 k hk, ih]\n",
            "@[simp] theorem aMapHasList_remove_ne (k1 k2 : AVal) (kvs : List (AVal × AVal)) (h : aKeysDisjoint k1 k2) :\n",
            "    aMapHasList k2 (aMapRemoveList k1 kvs) = aMapHasList k2 kvs := by\n",
            "  induction kvs with\n",
            "  | nil => rfl\n",
            "  | cons hd tl ih =>\n",
            "    obtain ⟨k, v⟩ := hd\n",
            "    cases hk : aKeyEq k1 k with\n",
            "    | false => simp [-aKeyEq, aMapHasList, aMapRemoveList, hk, ih]\n",
            "    | true => simp [-aKeyEq, aMapHasList, aMapRemoveList, hk, h.2 k hk, ih]\n"
        ]
    )

# Emit vector reads and runtime shape guards for typed values.
# local
def xal_emit_prelude_shapes() -> str:
    return bytes_concat(
        [
            "-- aVecRaw: raw element read (used only by data-constructor tag tests). A data-constructor tag is a runtime-assigned\n",
            "-- numeric id (compilation dependent, printed as a number), modelled by the err marker `AVal.err tag`; aVecRef therefore\n",
            "-- returns the model-dependent aUnmodelled for any err element (a data tag, or the product of a trap).\n",
            "@[simp] def aVecRaw : AVal -> AVal -> AVal\n",
            "  | AVal.err e, _ => AVal.err e\n",
            "  | AVal.vec xs, AVal.int i =>\n",
            "    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
            "    if ridx < 0 then AVal.nil else (xs[ridx.toNat]?.getD AVal.nil)\n",
            "  | AVal.rawStruct _ tag fs, AVal.int i =>\n",
            "    let xs := AVal.sym tag :: fs\n",
            "    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
            "    if ridx < 0 then AVal.nil else (xs[ridx.toNat]?.getD AVal.nil)\n",
            "  | _, _ => AVal.nil\n",
            "@[simp] def aVecRef (v i : AVal) : AVal :=\n",
            "  match aVecRaw v i with\n",
            "  | AVal.err _ => aUnmodelled \"vec-ref-err\" (AVal.pair v i)\n",
            "  | x => x\n",
            "@[simp] def aPatDataTag (sv : AVal) (tag : String) : Option Bool :=\n",
            "  match aVecRaw sv (AVal.int 0) with\n",
            "  | AVal.err t => if aIsDataTagStr t then some (decide (t = tag)) else some false\n",
            "  | AVal.int _ => none\n",
            "  | _ => some false\n",
            "@[simp] def aVecGetOr (v i d : AVal) : AVal :=\n",
            "  match v, i with\n",
            "  | AVal.err _, _ => aUnmodelled \"vec-get-or-err\" (AVal.pair v i)\n",
            "  | AVal.vec xs, AVal.int idx =>\n",
            "    let ridx := if idx < 0 then idx + Int.ofNat xs.length else idx\n",
            "    if ridx < 0 then d\n",
            "    else match xs[ridx.toNat]? with\n",
            "      | none => d\n",
            "      | some (AVal.err _) => aUnmodelled \"vec-get-or-err\" (AVal.pair v i)\n",
            "      | some x => x\n",
            "  | AVal.vec _, _ => AVal.err \"vec-get-or-index\"\n",
            "  | AVal.rawStruct _ tag fs, AVal.int idx =>\n",
            "    let xs := AVal.sym tag :: fs\n",
            "    let ridx := if idx < 0 then idx + Int.ofNat xs.length else idx\n",
            "    if ridx < 0 then d\n",
            "    else match xs[ridx.toNat]? with\n",
            "      | none => d\n",
            "      | some (AVal.err _) => aUnmodelled \"vec-get-or-err\" (AVal.pair v i)\n",
            "      | some x => x\n",
            "  | AVal.rawStruct _ _ _, _ => AVal.err \"vec-get-or-index\"\n",
            "  | _, _ => AVal.err \"vec-get-or-vec\"\n",
            "@[simp] def aVecLen : AVal -> AVal\n",
            "  | AVal.vec xs => AVal.int xs.length\n",
            "  | AVal.rawStruct _ _ fs => AVal.int (fs.length + 1)\n",
            "  | _ => AVal.nil\n",
            "-- Typed i64 range guards (runtime: a typed i64 parameter / return / struct or data field outside the 61-bit fixnum range\n",
            "-- raises \"i64 overflow\"; all-i64 (raw) struct fields accept the full signed 64-bit range; a non-integer raises a type\n",
            "-- error).  A violated guard yields the unspecified-behaviour marker AVal.err or model-dependent aUnmodelled.\n",
            "@[simp] def aIn61 : AVal -> Bool\n",
            "  | AVal.int n => decide (-1152921504606846976 <= n ∧ n <= 1152921504606846975)\n",
            "  | _ => false\n",
            "@[simp] def aIn64 : AVal -> Bool\n",
            "  | AVal.int n => decide (-9223372036854775808 <= n ∧ n <= 9223372036854775807)\n",
            "  | _ => false\n",
            "-- Wave-T11 exact `int` and numeric `num`: an `int` is an arbitrary-precision mathematical integer with NO\n",
            "-- fix61 range (a typed `int` parameter / return / field only has to BE an integer at runtime), and a `num`\n",
            "-- is the numeric union i64 | int | f64.  Neither carries a 61-bit assumption, so no fx wrap/trap fact is\n",
            "-- ever available from them; the extractor fails closed on every fx op over `int` and on all arithmetic\n",
            "-- over `num` instead of modelling it.\n",
            "@[simp] def aIsInt : AVal -> Bool | AVal.int _ => true | _ => false\n",
            "@[simp] def aIsNum : AVal -> Bool | AVal.int _ => true | AVal.float _ => true | _ => false\n",
            "@[simp] def aGuard (ok : Bool) (v : AVal) : AVal := if ok then v else AVal.err \"i64-range\"\n",
            "@[simp] def aRet61 (v : AVal) : AVal := if aIn61 v then v else AVal.err \"i64-range\"\n",
            "@[simp] def aGuardTy (ok : Bool) (x v : AVal) : AVal := if ok then v else aUnmodelled \"type\" (AVal.pair x v)\n",
            "@[simp] def aGuardUnion (ok : Bool) (x v : AVal) : AVal := if ok then v else aUnmodelled \"union\" (AVal.pair x v)\n",
            "@[simp] def aGuardUnmodelled (tag : String) (x v : AVal) : AVal := aUnmodelled tag (AVal.pair x v)\n",
            "@[simp] def aGuardOptUnmodelled (tag : String) (x v : AVal) : AVal :=\n",
            "  match x with\n",
            "  | AVal.nil => v\n",
            "  | _ => aUnmodelled tag (AVal.pair x v)\n",
            "def aIsPid (v : AVal) : Bool := AValModel.isPid v\n"
        ]
    )

# Connect the truth predicate to the canonical true and nil values.
# local
def xal_emit_prelude_truth_if() -> str:
    return bytes_concat(["@[simp] theorem aTruth_if_true_nil (b : Bool) : (match (if b = true then aTrue else AVal.nil) with | AVal.nil => false | _ => true) = b := by cases b <;> rfl\n"])

# Emit vector writes and the remaining typed container and data guards.
# local
def xal_emit_prelude_shape_predicates() -> str:
    return bytes_concat(
        [
            "def aIsUnmodelledTag (tag : String) (v : AVal) : Bool := AValModel.isUnmodelledTag tag v\n",
            "@[simp] def aIsBoolMember : AVal -> Bool\n",
            "  | AVal.nil => true\n",
            "  | AVal.sym \"t\" => true\n",
            "  | v => aIsUnmodelledTag \"bool\" v\n",
            "@[simp] def aIsUnion : List (AVal -> Bool) -> AVal -> Bool\n",
            "  | [], _ => false\n",
            "  | p :: ps, v => p v || aIsUnion ps v\n",
            "@[simp] def aIsFloat : AVal -> Bool | AVal.float _ => true | _ => false\n",
            "@[simp] def aVecSet : AVal -> AVal -> AVal -> AVal\n",
            "  | AVal.vec xs, AVal.int i, v =>\n",
            "    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
            "    if ridx < 0 then AVal.vec xs else AVal.vec (xs.set ridx.toNat v)\n",
            "  | AVal.rawStruct k tag fs, AVal.int i, v =>\n",
            "    let n := fs.length + 1\n",
            "    let ridx := if i < 0 then i + Int.ofNat n else i\n",
            "    if ridx < 0 || ridx >= Int.ofNat n then AVal.err \"oob\"\n",
            "    else if ridx == 0 then AVal.vec (v :: fs)\n",
            "    else\n",
            "      let fs' := fs.set (ridx - 1).toNat v\n",
            "      if k == 0 && aIn64 v then AVal.rawStruct 0 tag fs'\n",
            "      else if k == 1 && aIsFloat v then AVal.rawStruct 1 tag fs'\n",
            "      else AVal.vec (AVal.sym tag :: fs')\n",
            "  | AVal.rawStruct _ _ _, _, _ => AVal.err \"oob\"\n",
            "  | x, _, _ => x\n",
            "@[simp] def aIsStr : AVal -> Bool | AVal.str _ => true | _ => false\n",
            "@[simp] def aIsSym : AVal -> Bool | AVal.sym _ => true | _ => false\n",
            "@[simp] def aIsPair : AVal -> Bool | AVal.pair _ _ => true | _ => false\n",
            "@[simp] def aIsList : AVal -> Bool | AVal.nil => true | AVal.pair _ _ => true | _ => false\n",
            "@[simp] def aIsVec : AVal -> Bool | AVal.vec _ => true | AVal.rawStruct _ _ _ => true | _ => false\n",
            "@[simp] def aIsPvec : AVal -> Bool\n",
            "  | AVal.vec [AVal.sym \"__pvec\", AVal.int cnt, AVal.int sh, root, AVal.vec tail] =>\n",
            "    decide (0 <= cnt ∧ cnt <= 1152921504606846975 ∧ 5 <= sh ∧ sh <= 60 ∧ sh % 5 = 0 ∧ tail.length = 32) &&\n",
            "    (match root with | AVal.nil => true | AVal.vec r => decide (r.length = 32) | _ => false)\n",
            "  | _ => false\n",
            "@[simp] def aIsMap : AVal -> Bool | AVal.map _ => true | _ => false\n",
            "@[simp] def aIsI64Vec : AVal -> Bool | AVal.i64vec _ => true | _ => false\n",
            "@[simp] def aIsF64Vec : AVal -> Bool | AVal.f64vec _ => true | _ => false\n",
            "@[simp] def aIsF32Vec : AVal -> Bool | AVal.f32vec _ => true | _ => false\n",
            "@[simp] def aIsI32Vec : AVal -> Bool | AVal.i32vec _ => true | _ => false\n",
            "@[simp] def aIsU8Vec : AVal -> Bool | AVal.u8vec _ => true | _ => false\n",
            "@[simp] def aIsOpt (p : AVal -> Bool) : AVal -> Bool\n",
            "  | AVal.nil => true\n",
            "  | v => p v\n",
            "@[simp] def aIsTuple (n : Nat) : AVal -> Bool\n",
            "  | AVal.vec xs => decide (xs.length = n)\n",
            "  | _ => false\n",
            "-- Plain-vec length guard matching AOT's subtag-104 check (rejects rawStruct subtags 120/152;\n",
            "-- boxed structs are subtag-104 vectors of nf + 1 elements incl. their slot-0 tag, matching aIsTuple and vec-len).\n",
            "@[simp] def aIsVecLen (n : Nat) : AVal -> Bool\n",
            "  | AVal.vec xs => decide (xs.length = n)\n",
            "  | _ => false\n",
            "@[simp] def aIsI64VecLen (n : Nat) : AVal -> Bool\n",
            "  | AVal.i64vec xs => decide (xs.length = n)\n",
            "  | _ => false\n",
            "@[simp] def aIsI32VecLen (n : Nat) : AVal -> Bool\n",
            "  | AVal.i32vec xs => decide (xs.length = n)\n",
            "  | _ => false\n",
            "@[simp] def aIsU8VecLen (n : Nat) : AVal -> Bool\n",
            "  | AVal.u8vec xs => decide (xs.length = n)\n",
            "  | _ => false\n",
            "@[simp] def aIsF64VecLen (n : Nat) : AVal -> Bool\n",
            "  | AVal.f64vec xs => decide (xs.length = n)\n",
            "  | _ => false\n",
            "@[simp] def aIsF32VecLen (n : Nat) : AVal -> Bool\n",
            "  | AVal.f32vec xs => decide (xs.length = n)\n",
            "  | _ => false\n",
            "@[simp] def aIsRawStruct (kind : Nat) (tag : String) (nf : Nat) : AVal -> Bool\n",
            "  | AVal.rawStruct k t fs => decide (k = kind ∧ t = tag ∧ fs.length = nf)\n",
            "  | _ => false\n",
            "@[simp] def aIsBoxedStruct (tag : String) (nf : Nat) : AVal -> Bool\n",
            "  | AVal.vec (AVal.sym t :: fs) => decide (t = tag ∧ fs.length = nf)\n",
            "  | _ => false\n",
            "@[simp] def aIsDataTag (tag : String) : AVal -> Bool\n",
            "  | AVal.vec (AVal.err t :: _) => if aIsDataTagStr t then decide (t = tag) else false\n",
            "  | AVal.vec (AVal.int k :: rest) => aIsUnmodelledTag (\"data:\" ++ tag) (AVal.vec (AVal.int k :: rest))\n",
            "  | _ => false\n"
        ]
    )

# Emit lane-specific vector models without changing the staged module boundary.
# local
def xal_emit_prelude_vectors() -> str:
    return bytes_concat(
        [
            "@[simp] def aI64VecMake : AVal -> AVal -> AVal\n",
            "  | AVal.int n, AVal.int v => if n < 0 then AVal.nil else AVal.i64vec (List.replicate n.toNat v)\n",
            "  | _, _ => AVal.err \"type\"\n",
            "@[simp] def aPairListToInts : AVal -> List Int\n",
            "  | AVal.pair (AVal.int h) t => h :: aPairListToInts t\n",
            "  | AVal.pair _ t => 0 :: aPairListToInts t\n",
            "  | _ => []\n",
            "@[simp] def aI64VecFromList (xs : AVal) : AVal := AVal.i64vec (aPairListToInts xs)\n",
            "@[simp] def aI64VecLen : AVal -> AVal | AVal.i64vec xs => AVal.int xs.length | _ => AVal.err \"type\"\n",
            "@[simp] def aI64VecRef : AVal -> AVal -> AVal\n",
            "  | AVal.i64vec xs, AVal.int i =>\n",
            "    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
            "    if ridx < 0 then AVal.nil\n",
            "    else match xs[ridx.toNat]? with\n",
            "      | some v => AVal.int v\n",
            "      | none => AVal.nil\n",
            "  | _, _ => AVal.err \"type\"\n",
            "@[simp] def aI64VecSet : AVal -> AVal -> AVal -> AVal\n",
            "  | AVal.i64vec xs, AVal.int i, AVal.int v =>\n",
            "    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
            "    if ridx < 0 then AVal.i64vec xs else AVal.i64vec (xs.set ridx.toNat v)\n",
            "  | x, _, _ => x\n",
            "@[simp] def aSumInts : List Int -> Int\n",
            "  | [] => 0\n",
            "  | n :: rest => n + aSumInts rest\n",
            "@[simp] def aI64VecSum : AVal -> AVal | AVal.i64vec xs => AVal.int (aSumInts xs) | _ => AVal.err \"type\"\n",
            "@[simp] def aI64VecLenTyped (xs : List Int) : Int := Int.ofNat xs.length\n",
            "@[simp] def aI64VecMakeTyped (n v : Int) : List Int := if n < 0 then [] else List.replicate n.toNat v\n",
            "@[simp] def aI64VecRefTyped (xs : List Int) (i : Int) : Int :=\n",
            "  let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
            "  if ridx < 0 then 0 else (xs[ridx.toNat]?.getD 0)\n",
            "@[simp] def aI64VecSetTyped (xs : List Int) (i v : Int) : List Int :=\n",
            "  let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
            "  if ridx < 0 then xs else xs.set ridx.toNat v\n",
            "@[simp] theorem aI64VecLenTyped_set (xs : List Int) (i v : Int) :\n",
            "    aI64VecLenTyped (aI64VecSetTyped xs i v) = aI64VecLenTyped xs := by\n",
            "  unfold aI64VecLenTyped aI64VecSetTyped; dsimp only; repeat (first | rfl | split | simp)\n",
            "@[simp] def aValToFloat : AVal -> Float\n",
            "  | AVal.float bits => Float.ofBits bits\n",
            "  | AVal.int n => Int.toFloat n\n",
            "  | _ => 0.0\n",
            "@[simp] def aValToF64Bits (v : AVal) : UInt64 := (aValToFloat v).toBits\n",
            "@[simp] def aF64VecRef : AVal -> AVal -> AVal\n",
            "  | AVal.f64vec xs, AVal.int i =>\n",
            "    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
            "    if ridx < 0 then AVal.nil\n",
            "    else match xs[ridx.toNat]? with\n",
            "      | some b => AVal.float b\n",
            "      | none => AVal.nil\n",
            "  | _, _ => AVal.err \"type\"\n",
            "@[simp] def aF64VecSet : AVal -> AVal -> AVal -> AVal\n",
            "  | AVal.f64vec xs, AVal.int i, v =>\n",
            "    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
            "    if ridx < 0 then AVal.f64vec xs else AVal.f64vec (xs.set ridx.toNat (aValToF64Bits v))\n",
            "  | x, _, _ => x\n",
            "-- Round an integer's magnitude directly to f32, using the significand's low bit for ties.\n",
            "@[simp] def aIntToF32Bits (n : Int) : UInt32 :=\n",
            "  let mag := n.natAbs\n",
            "  let e := mag.log2\n",
            "  let sign : Nat := if n < 0 then 2147483648 else 0\n",
            "  if mag = 0 then 0\n",
            "  else if e > 127 then UInt32.ofNat (sign + 2139095040)\n",
            "  else\n",
            "    let step := 2 ^ (e - 23)\n",
            "    let q := mag / step\n",
            "    let r := mag % step\n",
            "    let mant := if e < 23 then q * 2 ^ (23 - e)\n",
            "                else if 2 * r > step ∨ (2 * r = step ∧ q % 2 = 1) then q + 1 else q\n",
            "    UInt32.ofNat (sign + (e + 126) * 8388608 + mant)\n",
            "@[simp] def aIntToF32Float (n : Int) : Float := (Float32.ofBits (aIntToF32Bits n)).toFloat\n",
            "@[simp] def aValToF32Bits : AVal -> UInt32\n",
            "  | AVal.int n => aIntToF32Bits n\n",
            "  | v => (aValToFloat v).toFloat32.toBits\n",
            "@[simp] def aI32Wrap (n : Int) : Int :=\n",
            "  let m := n % 4294967296\n",
            "  if m >= 2147483648 then m - 4294967296 else m\n",
            "@[simp] def aU8Wrap (n : Int) : Int := n % 256\n",
            "@[simp] def aF32VecMake : AVal -> AVal -> AVal\n",
            "  | AVal.int n, v => if n < 0 then AVal.nil else AVal.f32vec (List.replicate n.toNat (aValToF32Bits v))\n",
            "  | _, _ => AVal.err \"type\"\n",
            "@[simp] def aPairListToF32Bits : AVal -> List UInt32\n",
            "  | AVal.pair h t => aValToF32Bits h :: aPairListToF32Bits t\n",
            "  | _ => []\n",
            "@[simp] def aF32VecFromList (xs : AVal) : AVal := AVal.f32vec (aPairListToF32Bits xs)\n",
            "@[simp] def aF32VecLen : AVal -> AVal | AVal.f32vec xs => AVal.int xs.length | _ => AVal.err \"type\"\n",
            "@[simp] def aF32VecRef : AVal -> AVal -> AVal\n",
            "  | AVal.f32vec xs, AVal.int i =>\n",
            "    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
            "    if ridx < 0 then AVal.nil\n",
            "    else match xs[ridx.toNat]? with\n",
            "      | some b => AVal.float (Float32.ofBits b).toFloat.toBits\n",
            "      | none => AVal.nil\n",
            "  | _, _ => AVal.err \"type\"\n",
            "@[simp] def aF32VecSet : AVal -> AVal -> AVal -> AVal\n",
            "  | AVal.f32vec xs, AVal.int i, v =>\n",
            "    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
            "    if ridx < 0 then AVal.f32vec xs else AVal.f32vec (xs.set ridx.toNat (aValToF32Bits v))\n",
            "  | x, _, _ => x\n",
            "@[simp] def aF32VecAdd : AVal -> AVal -> AVal\n",
            "  | AVal.f32vec xs, AVal.f32vec ys =>\n",
            "    if xs.length != ys.length then AVal.err \"pvec-len\"\n",
            "    else AVal.f32vec (List.zipWith (fun a b => (Float32.ofBits a + Float32.ofBits b).toBits) xs ys)\n",
            "  | _, _ => AVal.err \"type\"\n",
            "@[simp] def aF32VecScale : AVal -> AVal -> AVal\n",
            "  | AVal.f32vec xs, s =>\n",
            "    let sb := aValToF32Bits s\n",
            "    AVal.f32vec (xs.map (fun a => (Float32.ofBits a * Float32.ofBits sb).toBits))\n",
            "  | _, _ => AVal.err \"type\"\n",
            "@[simp] def aF32VecDot : AVal -> AVal -> AVal\n",
            "  | AVal.f32vec xs, AVal.f32vec ys =>\n",
            "    if xs.length != ys.length then AVal.err \"pvec-len\"\n",
            "    else AVal.float (List.foldl (fun acc p => acc + (Float32.ofBits p.1).toFloat * (Float32.ofBits p.2).toFloat) 0.0 (xs.zip ys)).toBits\n",
            "  | _, _ => AVal.err \"type\"\n",
            "@[simp] def aF32VecSum : AVal -> AVal\n",
            "  | AVal.f32vec xs => AVal.float (xs.foldl (fun acc b => acc + (Float32.ofBits b).toFloat) 0.0).toBits\n",
            "  | _ => AVal.err \"type\"\n"
        ]
    )

# Emit narrow integer vectors and the typed lane helpers in their original order.
# local
def xal_emit_prelude_small_vectors() -> str:
    return bytes_concat(
        [
            "@[simp] def aI32VecMake : AVal -> AVal -> AVal\n",
            "  | AVal.int n, AVal.int v => if n < 0 then AVal.nil else AVal.i32vec (List.replicate n.toNat (aI32Wrap v))\n",
            "  | _, _ => AVal.err \"type\"\n",
            "@[simp] def aPairListToI32s : AVal -> List Int\n",
            "  | AVal.pair (AVal.int h) t => aI32Wrap h :: aPairListToI32s t\n",
            "  | AVal.pair _ t => 0 :: aPairListToI32s t\n",
            "  | _ => []\n",
            "@[simp] def aI32VecFromList (xs : AVal) : AVal := AVal.i32vec (aPairListToI32s xs)\n",
            "@[simp] def aI32VecLen : AVal -> AVal | AVal.i32vec xs => AVal.int xs.length | _ => AVal.err \"type\"\n",
            "@[simp] def aI32VecRef : AVal -> AVal -> AVal\n",
            "  | AVal.i32vec xs, AVal.int i =>\n",
            "    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
            "    if ridx < 0 then AVal.nil\n",
            "    else match xs[ridx.toNat]? with\n",
            "      | some v => AVal.int (aI32Wrap v)\n",
            "      | none => AVal.nil\n",
            "  | _, _ => AVal.err \"type\"\n",
            "@[simp] def aI32VecSet : AVal -> AVal -> AVal -> AVal\n",
            "  | AVal.i32vec xs, AVal.int i, AVal.int v =>\n",
            "    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
            "    if ridx < 0 then AVal.i32vec xs else AVal.i32vec (xs.set ridx.toNat (aI32Wrap v))\n",
            "  | x, _, _ => x\n",
            "@[simp] def aI32VecAdd : AVal -> AVal -> AVal\n",
            "  | AVal.i32vec xs, AVal.i32vec ys =>\n",
            "    if xs.length != ys.length then AVal.err \"pvec-len\"\n",
            "    else AVal.i32vec (List.zipWith (fun a b => aI32Wrap (a + b)) xs ys)\n",
            "  | _, _ => AVal.err \"type\"\n",
            "@[simp] def aI32VecDot : AVal -> AVal -> AVal\n",
            "  | AVal.i32vec xs, AVal.i32vec ys =>\n",
            "    if xs.length != ys.length then AVal.err \"pvec-len\"\n",
            "    else AVal.int (List.foldl (fun acc p => acc + aI32Wrap p.1 * aI32Wrap p.2) 0 (xs.zip ys))\n",
            "  | _, _ => AVal.err \"type\"\n",
            "@[simp] def aI32VecSum : AVal -> AVal | AVal.i32vec xs => AVal.int (aSumInts (xs.map aI32Wrap)) | _ => AVal.err \"type\"\n",
            "@[simp] def aU8VecMake : AVal -> AVal -> AVal\n",
            "  | AVal.int n, AVal.int v => if n < 0 then AVal.nil else AVal.u8vec (List.replicate n.toNat (aU8Wrap v))\n",
            "  | _, _ => AVal.err \"type\"\n",
            "@[simp] def aPairListToU8s : AVal -> List Int\n",
            "  | AVal.pair (AVal.int h) t => aU8Wrap h :: aPairListToU8s t\n",
            "  | AVal.pair _ t => 0 :: aPairListToU8s t\n",
            "  | _ => []\n",
            "@[simp] def aU8VecFromList (xs : AVal) : AVal := AVal.u8vec (aPairListToU8s xs)\n",
            "@[simp] def aU8VecLen : AVal -> AVal | AVal.u8vec xs => AVal.int xs.length | _ => AVal.err \"type\"\n",
            "@[simp] def aU8VecRef : AVal -> AVal -> AVal\n",
            "  | AVal.u8vec xs, AVal.int i =>\n",
            "    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
            "    if ridx < 0 then AVal.nil\n",
            "    else match xs[ridx.toNat]? with\n",
            "      | some v => AVal.int (aU8Wrap v)\n",
            "      | none => AVal.nil\n",
            "  | _, _ => AVal.err \"type\"\n",
            "@[simp] def aU8VecSet : AVal -> AVal -> AVal -> AVal\n",
            "  | AVal.u8vec xs, AVal.int i, AVal.int v =>\n",
            "    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
            "    if ridx < 0 then AVal.u8vec xs else AVal.u8vec (xs.set ridx.toNat (aU8Wrap v))\n",
            "  | x, _, _ => x\n",
            "@[simp] def aU8FindList (target : Int) (idx : Int) : List Int -> Int\n",
            "  | [] => -1\n",
            "  | x :: xs => if x == target then idx else aU8FindList target (idx + 1) xs\n",
            "@[simp] def aU8VecFind : AVal -> AVal -> AVal -> AVal\n",
            "  | AVal.u8vec xs, AVal.int ch, AVal.int start =>\n",
            "    if start < 0 || start > Int.ofNat xs.length then AVal.err \"oob\"\n",
            "    else AVal.int (aU8FindList (aU8Wrap ch) start (xs.drop start.toNat))\n",
            "  | _, _, _ => AVal.err \"type\"\n",
            "@[simp] def aU8VecSum : AVal -> AVal | AVal.u8vec xs => AVal.int (aSumInts (xs.map aU8Wrap)) | _ => AVal.err \"type\"\n",
            "@[simp] def aI32VecLenTyped (xs : List Int) : Int := Int.ofNat xs.length\n",
            "@[simp] def aI32VecMakeTyped (n v : Int) : List Int := if n < 0 then [] else List.replicate n.toNat (aI32Wrap v)\n",
            "@[simp] def aI32VecRefTyped (xs : List Int) (i : Int) : Int :=\n",
            "  let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
            "  if ridx < 0 then 0 else aI32Wrap (xs[ridx.toNat]?.getD 0)\n",
            "@[simp] def aI32VecSetTyped (xs : List Int) (i v : Int) : List Int :=\n",
            "  let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
            "  if ridx < 0 then xs else xs.set ridx.toNat (aI32Wrap v)\n",
            "@[simp] def aI32VecAddTyped (xs ys : List Int) : List Int := List.zipWith (fun a b => aI32Wrap (a + b)) xs ys\n",
            "@[simp] def aI32VecDotTyped (xs ys : List Int) : Int :=\n",
            "  List.foldl (fun acc p => acc + aI32Wrap p.1 * aI32Wrap p.2) 0 (xs.zip ys)\n",
            "@[simp] def aI32VecSumTyped (xs : List Int) : Int := aSumInts (xs.map aI32Wrap)\n",
            "@[simp] theorem aI32VecLenTyped_set (xs : List Int) (i v : Int) :\n",
            "    aI32VecLenTyped (aI32VecSetTyped xs i v) = aI32VecLenTyped xs := by\n",
            "  unfold aI32VecLenTyped aI32VecSetTyped; dsimp only; repeat (first | rfl | split | simp)\n",
            "@[simp] def aU8VecLenTyped (xs : List Int) : Int := Int.ofNat xs.length\n",
            "@[simp] def aU8VecMakeTyped (n v : Int) : List Int := if n < 0 then [] else List.replicate n.toNat (aU8Wrap v)\n",
            "@[simp] def aU8VecRefTyped (xs : List Int) (i : Int) : Int :=\n",
            "  let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
            "  if ridx < 0 then 0 else aU8Wrap (xs[ridx.toNat]?.getD 0)\n",
            "@[simp] def aU8VecSetTyped (xs : List Int) (i v : Int) : List Int :=\n",
            "  let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
            "  if ridx < 0 then xs else xs.set ridx.toNat (aU8Wrap v)\n",
            "@[simp] theorem aU8VecLenTyped_set (xs : List Int) (i v : Int) :\n",
            "    aU8VecLenTyped (aU8VecSetTyped xs i v) = aU8VecLenTyped xs := by\n",
            "  unfold aU8VecLenTyped aU8VecSetTyped; dsimp only; repeat (first | rfl | split | simp)\n",
            "@[simp] def aU8VecFindTyped (xs : List Int) (ch start : Int) : Int :=\n",
            "  if start < 0 || start >= Int.ofNat xs.length then -1\n",
            "  else aU8FindList (aU8Wrap ch) start (xs.drop start.toNat)\n",
            "@[simp] def aF32Cast (x : Float) : Float := x.toFloat32.toFloat\n",
            "@[simp] def aF32VecLenTyped (xs : List Float) : Int := Int.ofNat xs.length\n",
            "@[simp] def aF32VecMakeTyped (n : Int) (v : Float) : List Float := if n < 0 then [] else List.replicate n.toNat (aF32Cast v)\n",
            "@[simp] def aF32VecRefTyped (xs : List Float) (i : Int) : Float :=\n",
            "  let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
            "  if ridx < 0 then 0.0 else aF32Cast (xs[ridx.toNat]?.getD 0.0)\n",
            "@[simp] def aF32VecSetTyped (xs : List Float) (i : Int) (v : Float) : List Float :=\n",
            "  let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
            "  if ridx < 0 then xs else xs.set ridx.toNat (aF32Cast v)\n",
            "@[simp] theorem aF32VecLenTyped_set (xs : List Float) (i : Int) (v : Float) :\n",
            "    aF32VecLenTyped (aF32VecSetTyped xs i v) = aF32VecLenTyped xs := by\n",
            "  unfold aF32VecLenTyped aF32VecSetTyped; dsimp only; repeat (first | rfl | split | simp)\n",
            "@[simp] def aF32VecAddTyped (xs ys : List Float) : List Float :=\n",
            "  List.zipWith (fun a b => (a.toFloat32 + b.toFloat32).toFloat) xs ys\n",
            "@[simp] def aF32VecScaleTyped (xs : List Float) (s : Float) : List Float :=\n",
            "  let s32 := s.toFloat32\n",
            "  xs.map (fun a => (a.toFloat32 * s32).toFloat)\n",
            "@[simp] theorem aF32VecLenTyped_scale (xs : List Float) (s : Float) :\n",
            "    aF32VecLenTyped (aF32VecScaleTyped xs s) = aF32VecLenTyped xs := by\n",
            "  simp [aF32VecLenTyped, aF32VecScaleTyped]\n",
            "@[simp] def aF32VecDotTyped (xs ys : List Float) : Float :=\n",
            "  List.foldl (fun acc p => acc + (p.1.toFloat32.toFloat * p.2.toFloat32.toFloat)) 0.0 (xs.zip ys)\n",
            "@[simp] def aF32VecSumTyped (xs : List Float) : Float :=\n",
            "  xs.foldl (fun acc x => acc + x.toFloat32.toFloat) 0.0\n"
        ]
    )

# Emit list access and the runtime equality semantics of association and membership.
# local
def xal_emit_prelude_list_operations() -> str:
    return bytes_concat(
        [
            "@[simp] def aAppend : AVal -> AVal -> AVal | AVal.pair h t, b => AVal.pair h (aAppend t b) | _, b => b\n",
            "@[simp] def aRevAcc : AVal -> AVal -> AVal | AVal.pair h t, acc => aRevAcc t (AVal.pair h acc) | _, acc => acc\n",
            "@[simp] def aReverse (xs : AVal) : AVal := aRevAcc xs AVal.nil\n",
            "@[simp] def aLenAcc : AVal -> Int -> Int | AVal.pair _ t, n => aLenAcc t (n + 1) | _, n => n\n",
            "-- runtime `length`: pair chain length; vector element count; string byte count; 0 for every other value (incl. typed vectors, maps, atoms)\n",
            "@[simp] def aLength : AVal -> AVal | AVal.vec xs => AVal.int xs.length | AVal.rawStruct _ _ fs => AVal.int (fs.length + 1) | AVal.str s => AVal.int (Int.ofNat s.length) | xs => AVal.int (aLenAcc xs 0)\n",
            "@[simp] def aNthNat : Nat -> AVal -> AVal\n",
            "  | 0, AVal.pair h _ => h\n",
            "  | n + 1, AVal.pair _ t => aNthNat n t\n",
            "  | _, _ => AVal.nil\n",
            "@[simp] def aNth : AVal -> AVal -> AVal\n",
            "  | AVal.int i, xs => if i < 0 then AVal.nil else aNthNat i.toNat xs\n",
            "  | _, _ => AVal.nil\n",
            "-- A key whose comparison with an element pairs a data-constructor tag with an integer (equal at runtime when the\n",
            "-- integer is the tag's numeric id) makes the rest of the search kernel-opaque, exactly like `equal` and `case`.\n",
            "@[simp] def aAssocList (k : AVal) : AVal -> AVal\n",
            "  | AVal.pair (AVal.pair k' v') rest =>\n",
            "    if aHasDataTagIntCmp k k' then aUnmodelled \"assoc-data-tag\" (AVal.pair k (AVal.pair (AVal.pair k' v') rest))\n",
            "    else if aKeyEq k k' then AVal.pair k' v' else aAssocList k rest\n",
            "  | AVal.pair _ rest => aAssocList k rest\n",
            "  | _ => AVal.nil\n",
            "@[simp] def aAssoc (k xs : AVal) : AVal :=\n",
            "  if aHasNaN k then aUnmodelled \"assoc-nan\" (AVal.pair k xs) else aAssocList k xs\n",
            "@[simp] def aMemberList (x : AVal) : AVal -> AVal\n",
            "  | AVal.pair h t =>\n",
            "    if aHasDataTagIntCmp x h then aUnmodelled \"member-data-tag\" (AVal.pair x (AVal.pair h t))\n",
            "    else if aKeyEq x h then AVal.pair h t else aMemberList x t\n",
            "  | _ => AVal.nil\n",
            "@[simp] def aMember (x xs : AVal) : AVal :=\n",
            "  if aHasNaN x then aUnmodelled \"member-nan\" (AVal.pair x xs) else aMemberList x xs\n"
        ]
    )

# Emit byte-aware string access, symbol folding, and basic text conversions.
# local
def xal_emit_prelude_strings() -> str:
    return bytes_concat(
        [
            "@[simp] def aStrLen : AVal -> AVal | AVal.str s => AVal.int (Int.ofNat s.length) | _ => AVal.err \"not-str\"\n",
            "@[simp] def aStrAppend : AVal -> AVal -> AVal | AVal.str a, AVal.str b => AVal.str (a ++ b) | _, _ => AVal.err \"not-str\"\n",
            "-- Runtime interns symbols from strings with ASCII-only case folding (A-Z -> a-z; bytes >= 0x80 untouched).\n",
            "@[simp] def aFoldSym (s : String) : String := String.ofList (s.toList.map Char.toLower)\n",
            "-- A symbol name is text: interning a byte string that is not UTF-8 is model-dependent.\n",
            "@[simp] def aBytesToSym (bs : List UInt8) : AVal :=\n",
            "  match aDecodeUtf8 bs with\n",
            "  | some s => AVal.sym (aFoldSym s)\n",
            "  | none => aUnmodelled \"non-utf8-sym\" (AVal.str bs)\n",
            "@[simp] def aSymToStr : AVal -> AVal | AVal.sym s => AVal.str (aUtf8 s) | AVal.nil => AVal.str (aUtf8 \"nil\") | _ => AVal.err \"not-sym\"\n",
            "@[simp] def aStrToSym : AVal -> AVal | AVal.str s => aBytesToSym s | _ => AVal.err \"not-str\"\n",
            "@[simp] def aNumToStr : AVal -> AVal\n",
            "  | AVal.int n => AVal.str (aUtf8 (toString n))\n",
            "  | AVal.float b => aUnmodelled \"number-to-string-float\" (AVal.float b)\n",
            "  | _ => AVal.err \"not-num\"\n"
        ]
    )

# Emit generic indexed operations after their specialized container models are available.
# local
def xal_emit_prelude_indexed_containers() -> str:
    return bytes_concat(
        [
            "@[simp] def aLen : AVal -> AVal\n",
            "  | AVal.str s => AVal.int (Int.ofNat s.length)\n",
            "  | AVal.vec xs => AVal.int xs.length\n",
            "  | AVal.rawStruct _ _ fs => AVal.int (fs.length + 1)\n",
            "  | AVal.i64vec xs => AVal.int xs.length\n",
            "  | AVal.f64vec xs => AVal.int xs.length\n",
            "  | AVal.f32vec xs => AVal.int xs.length\n",
            "  | AVal.i32vec xs => AVal.int xs.length\n",
            "  | AVal.u8vec xs => AVal.int xs.length\n",
            "  | AVal.map kvs => AVal.int kvs.length\n",
            "  | AVal.pair h t => AVal.int (aLenAcc (AVal.pair h t) 0)\n",
            "  | AVal.nil => AVal.int 0\n",
            "  | _ => AVal.err \"type\"\n",
            "@[simp] def aAt : AVal -> AVal -> AVal\n",
            "  | AVal.vec xs, AVal.int i => aVecRef (AVal.vec xs) (AVal.int i)\n",
            "  | AVal.rawStruct k tag fs, AVal.int i => aVecRef (AVal.rawStruct k tag fs) (AVal.int i)\n",
            "  | AVal.i64vec xs, AVal.int i => aI64VecRef (AVal.i64vec xs) (AVal.int i)\n",
            "  | AVal.f64vec xs, AVal.int i => aF64VecRef (AVal.f64vec xs) (AVal.int i)\n",
            "  | AVal.f32vec xs, AVal.int i => aF32VecRef (AVal.f32vec xs) (AVal.int i)\n",
            "  | AVal.i32vec xs, AVal.int i => aI32VecRef (AVal.i32vec xs) (AVal.int i)\n",
            "  | AVal.u8vec xs, AVal.int i => aU8VecRef (AVal.u8vec xs) (AVal.int i)\n",
            "  | AVal.str s, AVal.int i => aCharCodeAt (AVal.str s) (AVal.int i)\n",
            "  | AVal.pair h t, AVal.int i => aNth (AVal.int i) (AVal.pair h t)\n",
            "  | AVal.nil, AVal.int _ => AVal.nil\n",
            "-- Map indexing differs across runtimes. Preserve both operands in the model-dependent result.\n",
            "  | AVal.map kvs, k => aUnmodelled \"at-map\" (AVal.pair (AVal.map kvs) k)\n",
            "  | _, _ => AVal.err \"type\"\n",
            "@[simp] def aPut : AVal -> AVal -> AVal -> AVal\n",
            "  | AVal.map kvs, k, v => aMapPut (AVal.map kvs) k v\n",
            "  | AVal.vec xs, AVal.int i, v => aVecSet (AVal.vec xs) (AVal.int i) v\n",
            "  | AVal.rawStruct k tag fs, i, v => aVecSet (AVal.rawStruct k tag fs) i v\n",
            "  | AVal.i64vec xs, AVal.int i, v => aI64VecSet (AVal.i64vec xs) (AVal.int i) v\n",
            "  | AVal.f64vec xs, AVal.int i, v => aF64VecSet (AVal.f64vec xs) (AVal.int i) v\n",
            "  | AVal.f32vec xs, AVal.int i, v => aF32VecSet (AVal.f32vec xs) (AVal.int i) v\n",
            "  | AVal.i32vec xs, AVal.int i, v => aI32VecSet (AVal.i32vec xs) (AVal.int i) v\n",
            "  | AVal.u8vec xs, AVal.int i, v => aU8VecSet (AVal.u8vec xs) (AVal.int i) v\n",
            "  | _, k, v => AVal.map [(k, v)]\n"
        ]
    )

# Emit the runtime printer, symbol escaping, and lenient integer parsing.
# local
def xal_emit_prelude_printing() -> str:
    return bytes_concat(
        [
            "-- Runtime printer (str of compound values). Escapes only \\t \\n \\r \" \\ inside strings; (quote x) prints as 'x;\n",
            "-- vectors print without a fixed depth cutoff (bounded by runtime stack trap); typed vectors / maps print as #<kind:N>.\n",
            "@[simp] def aEscList : List Char -> List Char\n",
            "  | [] => []\n",
            "  | c :: t => (if c = '\\n' then ['\\\\', 'n'] else if c = '\\t' then ['\\\\', 't'] else if c = '\\r' then ['\\\\', 'r'] else if c = '\"' then ['\\\\', '\"'] else if c = '\\\\' then ['\\\\', '\\\\'] else [c]) ++ aEscList t\n",
            "@[simp] def aIsQuoteSym : AVal -> Bool | AVal.sym s => decide (s = \"quote\") | _ => false\n",
            "-- Symbols print as their name unless the plain name would not read back (empty, nil, integer-like, \".\", leading #, ASCII A-Z, or any of whitespace ( ) ; ' \" ` , | \\): then |name| with | and \\ escaped.\n",
            "@[simp] def aSymBadChar (c : Char) : Bool := c = ' ' || c = '\\t' || c = '\\n' || c = '\\r' || c = '(' || c = ')' || c = ';' || c = '\\'' || c = '\"' || c = '`' || c = ',' || c = '|' || c = '\\\\' || (decide ('A' ≤ c) && decide (c ≤ 'Z'))\n",
            "@[simp] def aAllDigits : List Char -> Bool\n",
            "  | [] => true\n",
            "  | c :: t => decide ('0' ≤ c) && decide (c ≤ '9') && aAllDigits t\n",
            "@[simp] def aIntLike : List Char -> Bool\n",
            "  | [] => false\n",
            "  | c :: t => if c = '-' then (!t.isEmpty && aAllDigits t) else aAllDigits (c :: t)\n",
            "-- f64-literal-like names ([+-]? D+ (. D+)? ([eE] [+-]? D+)? with a fraction or exponent) also print as |name|: the readers turn them into floats.\n",
            "@[simp] def aSpanDig : List Char -> Nat × List Char\n",
            "  | [] => (0, [])\n",
            "  | c :: t => if decide ('0' ≤ c) && decide (c ≤ '9') then ((aSpanDig t).1 + 1, (aSpanDig t).2) else (0, c :: t)\n",
            "@[simp] def aSkipSign : List Char -> List Char\n",
            "  | [] => []\n",
            "  | c :: t => if c = '-' || c = '+' then t else c :: t\n",
            "@[simp] def aFloatTail (hasFrac : Bool) : List Char -> Bool\n",
            "  | [] => hasFrac\n",
            "  | c :: t => if c = 'e' || c = 'E' then (decide (0 < (aSpanDig (aSkipSign t)).1) && (aSpanDig (aSkipSign t)).2.isEmpty) else false\n",
            "@[simp] def aFloatFrac : List Char -> Bool\n",
            "  | '.' :: t => decide (0 < (aSpanDig t).1) && aFloatTail true (aSpanDig t).2\n",
            "  | l => aFloatTail false l\n",
            "@[simp] def aFloatLike (l : List Char) : Bool := decide (0 < (aSpanDig (aSkipSign l)).1) && aFloatFrac (aSpanDig (aSkipSign l)).2\n",
            "@[simp] def aSymNeedsBar (s : String) : Bool := s.isEmpty || decide (s = \"nil\") || decide (s = \".\") || decide (s.toList.head? = some '#') || aIntLike s.toList || aFloatLike s.toList || s.toList.any aSymBadChar\n",
            "@[simp] def aBarEsc : List Char -> List Char\n",
            "  | [] => []\n",
            "  | c :: t => (if c = '|' then ['\\\\', '|'] else if c = '\\\\' then ['\\\\', '\\\\'] else [c]) ++ aBarEsc t\n",
            "@[simp] def aSymRepr (s : String) : String := if aSymNeedsBar s then \"|\" ++ String.ofList (aBarEsc s.toList) ++ \"|\" else s\n",
            "mutual\n",
            "@[simp] def aHasUnprintable : AVal -> Bool\n",
            "  | .float _ => true\n",
            "  | .err _ => true\n",
            "  | .strbuf _ => true\n",
            "  | .str s => (aDecodeUtf8 s).isNone\n",
            "  | .pair a b => aHasUnprintable a || aHasUnprintable b\n",
            "  | .vec xs => aHasUnprintableList xs\n",
            "  | .rawStruct k _ xs => k == 1 || aHasUnprintableList xs\n",
            "  | _ => false\n",
            "@[simp] def aHasUnprintableList : List AVal -> Bool\n",
            "  | [] => false\n",
            "  | x :: xs => aHasUnprintable x || aHasUnprintableList xs\n",
            "end\n",
            "mutual\n",
            "@[simp] def aPrint : AVal -> String\n",
            "  | .nil => \"nil\"\n",
            "  | .int n => toString n\n",
            "  | .float _ => \"#<float>\"\n",
            "  | .str s => match aDecodeUtf8 s with | some t => \"\\\"\" ++ String.ofList (aEscList t.toList) ++ \"\\\"\" | none => \"#<bytes>\"\n",
            "  | .sym s => aSymRepr s\n",
            "  | .pair (.sym \"quote\") (.pair x .nil) => \"'\" ++ aPrint x\n",
            "  | .pair h t => \"(\" ++ aPrint h ++ aPrintTail t ++ \")\"\n",
            "  | .vec xs => \"#(\" ++ aPrintItems xs ++ \")\"\n",
            "  | .rawStruct _ tag xs => \"#(\" ++ aSymRepr tag ++ aPrintItemsTail xs ++ \")\"\n",
            "  | .i64vec xs => \"#<i64-vec:\" ++ toString xs.length ++ \">\"\n",
            "  | .f64vec xs => \"#<f64-vec:\" ++ toString xs.length ++ \">\"\n",
            "  | .f32vec xs => \"#<f32-vec:\" ++ toString xs.length ++ \">\"\n",
            "  | .i32vec xs => \"#<i32-vec:\" ++ toString xs.length ++ \">\"\n",
            "  | .u8vec xs => \"#<u8-vec:\" ++ toString xs.length ++ \">\"\n",
            "  | .map kvs => \"#<map:\" ++ toString kvs.length ++ \">\"\n",
            "  | .err _ => \"#<err>\"\n",
            "  | .strbuf _ => \"#<strbuf>\"\n",
            "@[simp] def aPrintTail : AVal -> String\n",
            "  | .nil => \"\"\n",
            "  | .pair h t => \" \" ++ aPrint h ++ aPrintTail t\n",
            "  | x => \" . \" ++ aPrint x\n",
            "@[simp] def aPrintItems : List AVal -> String\n",
            "  | [] => \"\"\n",
            "  | x :: xs => aPrint x ++ aPrintItemsTail xs\n",
            "@[simp] def aPrintItemsTail : List AVal -> String\n",
            "  | [] => \"\"\n",
            "  | x :: xs => \" \" ++ aPrint x ++ aPrintItemsTail xs\n",
            "end\n",
            "@[simp] def aStr : AVal -> AVal\n",
            "  | AVal.str s => AVal.str s\n",
            "  | AVal.sym s => AVal.str (aUtf8 s)\n",
            "  | AVal.int n => AVal.str (aUtf8 (toString n))\n",
            "  | AVal.nil => AVal.str (aUtf8 \"nil\")\n",
            "  | v => if aHasUnprintable v then aUnmodelled \"str\" v else AVal.str (aUtf8 (aPrint v))\n",
            "@[simp] def aSym : AVal -> AVal\n",
            "  | AVal.sym s => AVal.sym s\n",
            "  | AVal.str s => aBytesToSym s\n",
            "  | _ => AVal.err \"type\"\n",
            "-- Runtime integer parse (int / string-to-number on strings): skip leading ASCII blanks (9 10 13 32 only),\n",
            "-- optional single '+'/'-', then the maximal run of ASCII digits (value 0 if none); trailing text ignored; arbitrary precision.\n",
            "@[simp] def aSkipWs : List UInt8 -> List UInt8\n",
            "  | c :: t => if c = 32 || c = 10 || c = 13 || c = 9 then aSkipWs t else c :: t\n",
            "  | [] => []\n",
            "@[simp] def aDigitsAcc : List UInt8 -> Int -> Int\n",
            "  | c :: t, acc => if 48 <= c.toNat && c.toNat <= 57 then aDigitsAcc t (acc * 10 + Int.ofNat (c.toNat - 48)) else acc\n",
            "  | [], acc => acc\n",
            "@[simp] def aParseIntChars : List UInt8 -> Int\n",
            "  | 45 :: t => - aDigitsAcc t 0\n",
            "  | 43 :: t => aDigitsAcc t 0\n",
            "  | t => aDigitsAcc t 0\n",
            "@[simp] def aInt : AVal -> AVal\n",
            "  | AVal.int n => AVal.int n\n",
            "  | AVal.str s => AVal.int (aParseIntChars (aSkipWs s))\n",
            "  | AVal.float b => aUnmodelled \"int-float\" (AVal.float b)\n",
            "  | _ => AVal.err \"not-num\"\n",
            "\n"
        ]
    )

# Generate one source of truth for standalone extraction and the self-test module build.
# Chunks carry their self-test module suffix, but standalone extraction concatenates them in source order.
# local
def xal_emit_prelude_parts() -> list[tuple[str, str]]:
    return [
        cons("Core", (xal_emit_prelude_aval() + xal_emit_prelude_bytes_core())),
        cons("Dec", xal_emit_prelude_decidable_equality()),
        cons("Core", xal_emit_prelude_interpretation()),
        cons("Numbers", xal_emit_prelude_numbers()),
        cons("Equality", xal_emit_prelude_value_equality()),
        cons("Core", xal_emit_prelude_data_tag_marker()),
        cons("Equality", (xal_emit_prelude_matching() + xal_emit_prelude_maps())),
        cons("Shape", xal_emit_prelude_shapes()),
        cons("Core", xal_emit_prelude_truth_if()),
        cons("Shape", xal_emit_prelude_shape_predicates()),
        cons("Vectors", (xal_emit_prelude_vectors() + xal_emit_prelude_small_vectors())),
        cons("Equality", xal_emit_prelude_list_operations()),
        cons("Text", xal_emit_prelude_strings()),
        cons("", (xal_emit_prelude_bytes() + xal_emit_prelude_indexed_containers())),
        cons("Text", xal_emit_prelude_printing()),
        cons("", xal_emit_prelude_t18()),
        cons("", xal_emit_prelude_t21c())
    ]

# Emit the full prelude in its original declaration order for ordinary extraction.
def xal_emit_prelude_body() -> str:
    return bytes_concat(xal_list_map((lambda p: tail(p)), xal_emit_prelude_parts()))

# Alien's Minimal Formal Core Prelude (pure Lean 4 Init only, ZERO Mathlib, ZERO sorry, exact DecidableEq)
def xal_emit_prelude(mod_name):
    return bytes_concat(
        [
            "-- Mechanically extracted from pure Alien by alien-lean (Lean 4 Init only)\n",
            "namespace ",
            mod_name,
            "\n\n",
            xal_emit_prelude_body()
        ]
    )

# Emits the standalone shared AlienPrelude.lean module compiled once and imported by extracted bridges.
def xal_emit_prelude_standalone() -> str:
    return (xal_emit_prelude("AlienPrelude") + "\nend AlienPrelude\n")

# Emits a proof-gate-compliant header importing AlienPrelude without `export` (valid under run_verify.aln).
def xal_emit_prelude_open(mod_name) -> str:
    return bytes_concat(
        [
            "-- Mechanically extracted from pure Alien by alien-lean (Lean 4 Init only)\n",
            "import AlienPrelude\n\n",
            "namespace ",
            mod_name,
            "\n\n",
            "set_option linter.unusedVariables false\n",
            "set_option linter.unusedSectionVars false\n\n",
            "open AlienPrelude\n",
            "variable [AValModel]\n\n"
        ]
    )

# Returns the space-separated export list of all AlienPrelude declarations re-exported into each self-test namespace.
def xal_emit_prelude_exports():
    return bytes_concat(
        [
            "AVal AValModel decAVal decAValList decAValPairs aUnmodelled aUtdInt aTrue aBool aTruth aIsErr aTruth_aBool ",
            "aAdd aSub aMul aDiv aMod aFxModVal aFxHalf aIsFix aFxWrap aFxAddInt ",
            "aFxSubInt aFxMulInt aFxMulHiInt aFxDivInt aFxModInt aFxAndInt aFxOrInt aFxXorInt aFxShlInt aFxShrInt aFxAdd ",
            "aFxSub aFxMul aFxMulHi aFxDiv aFxMod aFxAnd aFxOr aFxXor aFxShl aFxShr aFxShlLit ",
            "aFxShrLit aLt aGt aLe aGe aNumEq aFxLt aFxGt aFxLe aFxGe ",
            "aFxEq aEq aPairListAny aPairListAll aF64ListEq aF32ListEq aValEq aValListEq aMapFwdEq aMapMemEq ",
            "aF64IsNaN aF32IsNaN aF64ListHasNaN aF32ListHasNaN aHasNaN aHasNaNList aHasNaNPairs aIsDataTagStr aHasDataTagIntCmp aHasDataTagIntCmpList aHasDataTagIntCmpMap aEqual aCaseHit aPatEq aPatAnd aPatOr aPatTake aPatDataTag aCons ",
            "aCar aListHeadOr aCdr aCadr aCddr aCaar aCdar aList aNull aNot ",
            "aPairp aNumP aIsFix61 aSymP aStrP aVecP aI64VecP aF64VecP aF32VecP aI32VecP aU8VecP ",
            "aMapP aKeyEq aMapEmpty aMapAnyDataTagCmp aMapAnyDataTagCmp_sym aMapAnyDataTagCmp_str aMapAnyDataTagCmp_nil aMapGetList aMapGet aMapGetOrList aMapGetOr aMapRemoveList aMapPut aMapHasList ",
            "aMapHas aMapDel aMapLen aMapHasB aMapNoDupList aMapNoDup aMapLenN aKeysDisjoint aMapGetList_remove_ne aMapGetOrList_remove_ne aMapHasList_remove_ne aVecRaw aVecRef aVecGetOr ",
            "aVecSet aVecLen aIn61 aIn64 aIsInt aIsNum aGuard aRet61 aGuardTy aGuardUnion aGuardUnmodelled aGuardOptUnmodelled aIsPid aTruth_if_true_nil aIsUnmodelledTag aIsBoolMember aIsUnion aIsFloat aIsStr aIsSym aIsPair aIsList aIsVec aIsPvec aIsMap aIsI64Vec aIsF64Vec aIsF32Vec aIsI32Vec aIsU8Vec aIsOpt aIsTuple aIsVecLen aIsI64VecLen aIsI32VecLen aIsU8VecLen aIsF64VecLen aIsF32VecLen aIsRawStruct aIsBoxedStruct aIsDataTag aI64VecMake aPairListToInts aI64VecFromList aI64VecLen ",
            "aI64VecRef aI64VecSet aSumInts aI64VecSum aI64VecLenTyped aI64VecMakeTyped aI64VecRefTyped aI64VecSetTyped aI64VecLenTyped_set aValToFloat ",
            "aValToF64Bits aF64VecRef aF64VecSet aIntToF32Bits aIntToF32Float aValToF32Bits aI32Wrap aU8Wrap aF32VecMake aPairListToF32Bits ",
            "aF32VecFromList aF32VecLen aF32VecRef aF32VecSet aF32VecAdd aF32VecScale aF32VecDot aF32VecSum aI32VecMake aPairListToI32s ",
            "aI32VecFromList aI32VecLen aI32VecRef aI32VecSet aI32VecAdd aI32VecDot aI32VecSum aU8VecMake aPairListToU8s aU8VecFromList ",
            "aU8VecLen aU8VecRef aU8VecSet aU8FindList aU8VecFind aU8VecSum aI32VecLenTyped aI32VecMakeTyped aI32VecRefTyped aI32VecSetTyped ",
            "aI32VecAddTyped aI32VecDotTyped aI32VecSumTyped aI32VecLenTyped_set aU8VecLenTyped aU8VecMakeTyped aU8VecRefTyped aU8VecSetTyped aU8VecLenTyped_set aU8VecFindTyped ",
            "aF32Cast aF32VecLenTyped aF32VecMakeTyped aF32VecRefTyped aF32VecSetTyped aF32VecLenTyped_set aF32VecAddTyped aF32VecScaleTyped aF32VecLenTyped_scale aF32VecDotTyped ",
            "aF32VecSumTyped aAppend aRevAcc aReverse aLenAcc aLength aNthNat aNth aAssocList aAssoc ",
            "aMemberList aMember aStrLen aStrAppend aFoldSym aSymToStr aStrToSym aNumToStr aSubstring aCharCodeAt ",
            "aLen aAt aPut aEscList aIsQuoteSym aSymBadChar aAllDigits aIntLike aSpanDig aSkipSign ",
            "aFloatTail aFloatFrac aFloatLike aSymNeedsBar aBarEsc aSymRepr aHasUnprintable aHasUnprintableList aPrint aPrintTail ",
            "aPrintItems aPrintItemsTail aStr aSym aSkipWs aDigitsAcc aParseIntChars aInt aBytesToSym ",
            xal_emit_prelude_bytes_exports(),
            xal_emit_prelude_t18_exports(),
            xal_emit_prelude_t21c_exports()
        ]
    )

# Emits a self-test header importing the precompiled AlienPrelude .olean and re-exporting all prelude names into mod-name.
def xal_emit_prelude_import(mod_name):
    return bytes_concat(
        [
            "-- Mechanically extracted from pure Alien by alien-lean (Lean 4 Init only)\n",
            "import AlienPrelude\n\n",
            "namespace ",
            mod_name,
            "\n\n",
            "set_option linter.unusedVariables false\n\n",
            "open AlienPrelude\n",
            "export AlienPrelude (",
            xal_emit_prelude_exports(),
            ")\n",
            "namespace AVal\n",
            "export AlienPrelude.AVal (nil int float str sym pair vec rawStruct i64vec f64vec f32vec i32vec u8vec map err strbuf)\n",
            "end AVal\n\n",
            "set_option linter.unusedSectionVars false\n",
            "variable [AValModel]\n\n"
        ]
    )

# Extracts the struct-declaration map from the translator's 4-slot type environment vector.
def xal_tenv_smap(tenv):
    if (tenv is None):
        return None
    else:
        return al_at(tenv, 0)

# Extracts the `data` ADT declaration map from the translator's type environment vector.
def xal_tenv_dmap(tenv):
    if (tenv is None):
        return None
    else:
        return al_at(tenv, 1)

# Extracts the constructor-variant lookup map from the translator's type environment vector.
def xal_tenv_vmap(tenv):
    if (tenv is None):
        return None
    else:
        return al_at(tenv, 2)

# Extracts the typed struct-operation dispatch map from the translator's type environment vector.
def xal_tenv_sop(tenv):
    if (tenv is None):
        return None
    else:
        return al_at(tenv, 3)

# Extracts the Wave-T15 structural record shape registry from slot 5 of `tenv`, or nil when absent.
def xal_tenv_rmap(tenv):
    if ((not (tenv is None)) and (al_len(tenv) >= 6)):
        return al_at(tenv, 5)
    else:
        return None

# Returns a copy of `tenv` carrying the structural record shape registry `rmap` in slot 5.
def xal_tenv_with_rmap(tenv, rmap):
    if (tenv is None):
        return None
    else:
        return [
            al_at(tenv, 0),
            al_at(tenv, 1),
            al_at(tenv, 2),
            al_at(tenv, 3),
            (al_at(tenv, 4) if (al_len(tenv) >= 5) else None),
            rmap
        ]

# Emits a list of quoted S-expression elements as Lean `AVal` datum expressions.
def xal_emit_datum_list(xs, acc):
    if (xs is None):
        return reverse(acc)
    else:
        return xal_emit_datum_list(tail(xs), cons(xal_emit_datum(head(xs)), acc))

# Translates a quoted Alien datum (scalar, symbol, vector literal, or pair tree) into a Lean `AVal` literal.
def xal_emit_datum(d):
    if (d is None):
        return "AVal.nil"
    elif al_eq(d, True):
        return "aTrue"
    elif numberp(d):
        return ("(AVal.int " + xal_lean_int(d) + ")")
    elif stringp(d):
        return ("(AVal.str " + xal_lean_bytes(d) + ")")
    elif symbolp(d):
        return ("(AVal.sym " + xal_lean_str(str(d)) + ")")
    elif vecp(d):
        return ("(AVal.vec [" + xal_join(xal_emit_datum_list(xal_vec_to_list(d), None), ", ") + "])")
    elif (pairp(d) and al_eq(head(d), sym("__xa_vec_lit")) and al_truthy(xal_proper_list_p(tail(d)))):
        return ("(AVal.vec [" + xal_join(xal_emit_datum_list(tail(d), None), ", ") + "])")
    elif pairp(d):
        return ("(AVal.pair " + xal_emit_datum(head(d)) + " " + xal_emit_datum(tail(d)) + ")")
    else:
        return "AVal.nil"

# Translates a list of argument expressions into Lean `AVal` expressions in source order.
def xal_emit_expr_list(xs, nf, int_vars, tenv, bvars, acc):
    if (xs is None):
        return reverse(acc)
    else:
        return xal_emit_expr_list(tail(xs), nf, int_vars, tenv, bvars, cons(xal_emit_expr(head(xs), nf, int_vars, tenv, bvars), acc))

# Left-folds a binary Lean function name over emitted argument strings for variadic operators.
def xal_fold_left(op, items, acc):
    if (items is None):
        return acc
    else:
        return xal_fold_left(op, tail(items), ("(" + op + " " + acc + " " + head(items) + ")"))

# Right-folds a binary Lean function name (such as `aAppend`) over a reversed argument list.
def xal_fold_right_rev(op, ritems, acc):
    if (ritems is None):
        return acc
    else:
        return xal_fold_right_rev(op, tail(ritems), ("(" + op + " " + head(ritems) + " " + acc + ")"))

# Emits sequential `progn`/`with-arena` expressions via chained Lean `let _ := ...;` bindings.
def xal_emit_progn(exprs, nf, int_vars, tenv, bvars):
    if (exprs is None):
        return "AVal.nil"
    elif (tail(exprs) is None):
        return xal_emit_expr(head(exprs), nf, int_vars, tenv, bvars)
    else:
        return ("(let _ := " + xal_emit_expr(head(exprs), nf, int_vars, tenv, bvars) + "; " + xal_emit_progn(tail(exprs), nf, int_vars, tenv, bvars) + ")")

# Emits short-circuiting `and` using `aTruth`, returning the final value or `AVal.nil`.
def xal_emit_and(args, nf, int_vars, tenv, bvars):
    if (args is None):
        return "aTrue"
    elif (tail(args) is None):
        return xal_emit_expr(head(args), nf, int_vars, tenv, bvars)
    else:
        return ("(if aTruth " + xal_emit_expr(head(args), nf, int_vars, tenv, bvars) + " then " + xal_emit_and(tail(args), nf, int_vars, tenv, bvars) + " else AVal.nil)")

# Emits short-circuiting `or`, binding each test to `__xal_or` so truthy operands evaluate once.
def xal_emit_or(args, nf, int_vars, tenv, bvars):
    if (args is None):
        return "AVal.nil"
    elif (tail(args) is None):
        return xal_emit_expr(head(args), nf, int_vars, tenv, bvars)
    else:
        return ("(let __xal_or := " + xal_emit_expr(head(args), nf, int_vars, tenv, bvars) + "; if aTruth __xal_or then __xal_or else " + xal_emit_or(tail(args), nf, int_vars, tenv, bvars) + ")")

# Recognizes an unshadowed `t` cond clause as an unconditional fallback branch.
def xal_emit_cond_default_p(test, int_vars, tenv, bvars):
    return (
        al_eq(test, True) and
        (
            al_bool((not al_truthy(member(test, bvars)))) and
            al_bool((not al_truthy(member(test, int_vars))))
        )
    )

# Translates `cond` clauses into nested Lean `if aTruth ... then ... else ...` expressions.
def xal_emit_cond(clauses, nf, int_vars, tenv, bvars):
    if (clauses is None):
        return "AVal.nil"
    else:
        cl = head(clauses)
        test = head(cl)
        body = tail(cl)
        is_def = xal_emit_cond_default_p(test, int_vars, tenv, bvars)
        bstr = (("aTrue" if al_truthy(is_def) else xal_emit_expr(test, nf, int_vars, tenv, bvars)) if (body is None) else xal_emit_progn(body, nf, int_vars, tenv, bvars))
        if al_truthy(is_def):
            return bstr
        else:
            return ("(if aTruth " + xal_emit_expr(test, nf, int_vars, tenv, bvars) + " then " + bstr + " else " + xal_emit_cond(tail(clauses), nf, int_vars, tenv, bvars) + ")")

