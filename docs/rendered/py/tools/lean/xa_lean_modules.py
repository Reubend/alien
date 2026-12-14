# [Alien pure view (python) | 174 fns, 0 structs | 1 effectful]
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
def al_list_head_or(xs, d):  # head of list or default when empty
    if xs is None: return d
    if not isinstance(xs, (list, tuple)): raise TypeError("list-head-or: expected list")
    return d if len(xs) == 0 else xs[0]
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Recursively verifies that every typed-vector op (`i64`/`i32`/`u8`/`f32`) has provable bounds, ranges, or matching lengths.
def xal_check_i64vec_expr(expr, vt, fn_name, vmap):
    if vecp(expr):
        return cons(True, None)
    elif (not pairp(expr)):
        return cons(True, None)
    else:
        hd = head(expr)
        if (not symbolp(hd)):
            if al_truthy(xal_proper_list_p(expr)):
                return xal_check_i64vec_list(expr, vt, fn_name, vmap)
            else:
                return cons(True, None)
        elif (al_eq(hd, sym("quote")) or al_eq(hd, sym("__xa_vec_lit"))):
            return cons(True, None)
        elif ((al_eq(hd, sym("let")) or al_eq(hd, sym("par-let")) or al_eq(hd, sym("let*"))) and
            pairp(tail(expr)) and
            al_truthy(xal_proper_list_p(head(tail(expr))))):
            return xal_let_ok(
                (rb(xal_check_i64vec_let_binds(head(tail(expr)), vt, vt, al_eq(hd, sym("let*")), fn_name, vmap)))(),
                xal_check_i64vec_list(tail(tail(expr)), rb, fn_name, vmap)
            )
        elif ((al_eq(hd, sym("mv-let")) or al_eq(hd, sym("bind"))) and
            pairp(tail(expr)) and
            pairp(tail(tail(expr)))):
            return xal_let_ok(
                (rv(xal_check_i64vec_expr(nth(2, expr), vt, fn_name, vmap)))(),
                (
                    lambda vt1:
                        xal_check_i64vec_list(tail(tail(tail(expr))), vt1, fn_name, vmap)
                )((
                        xal_vt_clear_syms(vt, xal_extract_bind_syms(head(tail(expr)), None))
                        if al_truthy(xal_proper_list_p(head(tail(expr))))
                        else vt
                    ))
            )
        elif (al_eq(hd, sym("lambda")) and pairp(tail(expr))):
            vt1 = (
                xal_bind_lambda_vlen_params(
                    head(tail(expr)),
                    xal_vt_clear_syms(vt, xal_extract_bind_syms(head(tail(expr)), None))
                )
                if al_truthy(xal_proper_list_p(head(tail(expr))))
                else vt
            )
            rest = tail(tail(expr))
            body = (
                tail(tail(rest))
                if (pairp(rest) and
                    al_truthy(xal_arrow_sym_p(head(rest))) and
                    pairp(tail(rest)) and
                    pairp(tail(tail(rest))))
                else rest
            )
            return xal_check_i64vec_list(body, vt1, fn_name, vmap)
        elif (al_eq(hd, sym("if")) and
            al_truthy(xal_proper_list_p(expr)) and
            (al_num_eq(xal_proper_list_len(expr), 3) or al_num_eq(xal_proper_list_len(expr), 4))):
            cond_e = nth(1, expr)
            return xal_let_ok(
                (rc(xal_check_i64vec_expr(cond_e, vt, fn_name, vmap)))(),
                (
                    lambda rt:
                        (rt if (head(rt) is None) else (xal_check_i64vec_expr(nth(3, expr), xal_vt_add_nz_from_pred([sym("not"), cond_e], vt), fn_name, vmap) if al_num_eq(xal_proper_list_len(expr), 4) else cons(True, None)))
                )(xal_check_i64vec_expr(nth(2, expr), xal_vt_add_nz_from_pred(cond_e, vt), fn_name, vmap))
            )
        elif al_eq(hd, sym("cond")):
            return xal_check_i64vec_cond(tail(expr), vt, fn_name, vmap)
        elif ((al_eq(hd, sym("match")) or al_eq(hd, sym("case"))) and pairp(tail(expr))):
            return xal_let_ok(
                (rs(xal_check_i64vec_expr(head(tail(expr)), vt, fn_name, vmap)))(),
                xal_check_i64vec_match_clauses(tail(tail(expr)), vt, al_eq(hd, sym("match")), fn_name, vmap)
            )
        elif al_truthy(xal_t21c_vecx_op_p(hd)):
            args = tail(expr)
            ra = (
                xal_check_i64vec_list(args, vt, fn_name, vmap)
                if al_truthy(xal_proper_list_p(args))
                else cons(True, None)
            )
            if (head(ra) is None):
                return ra
            else:
                return xal_t21c_audit_vecx_expr(hd, args, vt, fn_name)
        elif al_truthy(xal_vec_safe_op_p(hd)):
            args = tail(expr)
            ra = (
                xal_check_i64vec_list(args, vt, fn_name, vmap)
                if al_truthy(xal_proper_list_p(args))
                else cons(True, None)
            )
            if (head(ra) is None):
                return ra
            elif (al_truthy(xal_proper_list_p(args)) and al_truthy(xal_vec_safe_p(hd, args, vt))):
                return cons(True, None)
            else:
                return cons(
                    None,
                    ("Lean verify error: unsafe " + str(hd) + " in " + fn_name + " (missing provable bounds, range, or matching length guard)")
                )
        else:
            if al_truthy(xal_proper_list_p(tail(expr))):
                return xal_check_i64vec_list(tail(expr), vt, fn_name, vmap)
            else:
                return cons(True, None)

# Audits `requires` clauses for typed-vector safety while accumulating their predicate facts into `vt`.
def xal_check_i64vec_reqs(reqs, vt, fn_name, vmap):
    if (reqs is None):
        return cons(True, vt)
    else:
        return xal_let_ok(
            (r(xal_check_i64vec_expr(head(reqs), vt, fn_name, vmap)))(),
            xal_check_i64vec_reqs(tail(reqs), xal_vt_add_nz_from_pred(head(reqs), vt), fn_name, vmap)
        )

# Worklist scan checking whether any expression references a typed-vector safe op so top-level i64-vec checking can skip irrelevant forms.
def xal_has_vec_safe_op_loop(stk):
    if (stk is None):
        return None
    else:
        expr = head(stk)
        rem = tail(stk)
        if pairp(expr):
            hd = head(expr)
            tl = tail(expr)
            if symbolp(hd):
                if (al_truthy(xal_vec_safe_op_p(hd)) or al_truthy(xal_t21c_vecx_op_p(hd))):
                    return True
                else:
                    return xal_has_vec_safe_op_loop((rem if (tl is None) else cons(tl, rem)))
            elif pairp(hd):
                return xal_has_vec_safe_op_loop((cons(hd, rem) if (tl is None) else cons(hd, cons(tl, rem))))
            else:
                return xal_has_vec_safe_op_loop((rem if (tl is None) else cons(tl, rem)))
        elif vecp(expr):
            return xal_has_vec_safe_op_loop(rem)
        else:
            return xal_has_vec_safe_op_loop(rem)

# One pass verifying non-recursive zero-`requires` defuns whose bodies statically match their declared packed-vector return length.
# local
def xal_collect_defun_ret_vlens_pass(defuns, smap, dmap, acc, changed):
    if (defuns is None):
        return cons(changed, acc)
    else:
        d = head(defuns)
        nm = al_at(d, 0)
        vl = xal_packed_vec_type_len(al_at(d, 4))
        if ((vl is None) or (nm in acc) or (not (al_at(d, 6) is None)) or (not (al_at(d, 12) is None))):
            return xal_collect_defun_ret_vlens_pass(tail(defuns), smap, dmap, acc, changed)
        else:
            vt0a = xal_bind_i64_params_only(al_at(d, 1), al_at(d, 3), {}, smap, dmap, None)
            vt0 = (vt0a if (map_keys(acc) is None) else map_put(vt0a, 14, acc))
            if al_equal(xal_progn_exact_vec_len(al_at(d, 2), vt0, None), vl):
                return xal_collect_defun_ret_vlens_pass(tail(defuns), smap, dmap, map_put(acc, nm, cons(vl, xal_param_vlens_list(al_at(d, 3), None))), True)
            else:
                return xal_collect_defun_ret_vlens_pass(tail(defuns), smap, dmap, acc, changed)

# Fixed-point collection of `{fn-sym -> (ret-len . param-vlens)}` only for zero-`requires` defuns with verified body length.
# local
def xal_collect_defun_ret_vlens(defuns, smap, dmap, acc):
    res = xal_collect_defun_ret_vlens_pass(defuns, smap, dmap, acc, None)
    if al_truthy(head(res)):
        return xal_collect_defun_ret_vlens(defuns, smap, dmap, tail(res))
    else:
        return tail(res)

# Runs the typed-vector soundness audit across every pure function's preconditions, body, postconditions, and measures.
# local
def xal_check_i64vec_defuns_loop(defuns, smap, dmap, vmap, fn_vlens):
    if (defuns is None):
        return cons(True, None)
    else:
        d = head(defuns)
        body = al_at(d, 2)
        reqs = al_at(d, 6)
        ens = al_at(d, 7)
        decs = al_at(d, 8)
        stk = xal_rev_append(reqs, xal_rev_append(ens, xal_rev_append(decs, body)))
        if (not al_truthy(xal_has_vec_safe_op_loop(stk))):
            return xal_check_i64vec_defuns_loop(tail(defuns), smap, dmap, vmap, fn_vlens)
        else:
            nm = str(al_at(d, 0))
            params = al_at(d, 1)
            ptypes = al_at(d, 3)
            ret_ty = al_at(d, 4)
            fn_tparams = al_at(d, 12)
            smap1 = xal_map_del_syms(smap, fn_tparams)
            dmap1 = xal_map_del_syms(dmap, fn_tparams)
            ret_k = xal_type_kind(ret_ty, smap1, dmap1)
            allow_big = (xaln_tag_p(ret_k, sym("struct")) if pairp(ret_k) else None)
            vt0a = xal_bind_i64_params_only(params, ptypes, {}, smap1, dmap1, allow_big)
            vt0 = (vt0a if (map_keys(fn_vlens) is None) else map_put(vt0a, 14, fn_vlens))
            return xal_let_ok(
                (vt(xal_check_i64vec_reqs(reqs, vt0, nm, vmap)))(
                    rb(xal_check_i64vec_list(body, vt, nm, vmap)),
                    re(xal_check_i64vec_list(ens, vt, nm, vmap)),
                    rd(xal_check_i64vec_list(decs, vt, nm, vmap))
                ),
                xal_check_i64vec_defuns_loop(tail(defuns), smap, dmap, vmap, fn_vlens)
            )

# Entry point running the typed-vector soundness audit across all pure functions with verified return-length propagation.
def xal_check_i64vec_defuns(defuns, smap, dmap, vmap):
    return xal_check_i64vec_defuns_loop(defuns, smap, dmap, vmap, xal_collect_defun_ret_vlens(defuns, smap, dmap, {}))

# Verify typed-vector safety across both sides of every parsed `law`, `bidi-law`, or `verify-theorem`.
def xal_check_i64vec_laws(laws, vmap):
    if (laws is None):
        return cons(True, None)
    else:
        f = head(laws)
        return xal_let_ok(
            (r(xal_check_i64vec_list([nth(3, f), nth(4, f)], {}, ("law " + str(head(tail(f)))), vmap)))(),
            xal_check_i64vec_laws(tail(laws), vmap)
        )

# Verify typed-vector safety for non-declaration top-level expressions when a vector-safe op is present.
def xal_check_i64vec_top_other(top_other, vmap):
    if (top_other is None):
        return cons(True, None)
    else:
        return xal_let_ok(
            (r(xal_check_i64vec_expr(head(top_other), {}, "top-level", vmap)))(),
            xal_check_i64vec_top_other(tail(top_other), vmap)
        )

# Run typed-vector safety verification across pre-parsed defuns, laws, and (when vector-safe ops appear) other top-level expressions.
def xal_check_i64vec_parsed(defuns, laws, top_other, tenv):
    smap = xal_tenv_smap(tenv)
    dmap = xal_tenv_dmap(tenv)
    vmap = xal_tenv_vmap(tenv)
    return xal_let_ok(
        (rd(xal_check_i64vec_defuns(defuns, smap, dmap, vmap)))(rl((cons(True, None) if (laws is None) else xal_check_i64vec_laws(laws, vmap)))),
        (
            cons(True, None)
            if ((top_other is None) or (not al_truthy(xal_has_vec_safe_op_loop(top_other))))
            else xal_check_i64vec_top_other(top_other, vmap)
        )
    )

# Classifies a type annotation as the exact `int` ('intx), the numeric union `num` ('num), or neither,
# looking through `(? T)` and `(or ...)` so an optional or union-typed value keeps its tag.
def xal_in_tag_of_type(ty):
    if al_truthy(xal_int_exact_type_p(ty)):
        return sym("intx")
    elif al_truthy(xal_num_type_p(ty)):
        return sym("num")
    elif (not (pairp(ty) and
        al_truthy(xal_proper_list_p(ty)) and
        symbolp(head(ty)) and
        (not (head(ty) is None)))):
        return None
    else:
        h = xal_unbang_type_str(head(ty))
        if (al_equal(h, "?") and al_num_eq(xal_proper_list_len(tail(ty)), 1)):
            return xal_in_tag_of_type(head(tail(ty)))
        elif al_equal(h, "or"):
            return xal_in_tag_of_list(tail(ty), None)
        else:
            return None

# Joins the tags of a union's members: `num` dominates, then `intx`.
def xal_in_tag_of_list(tys, acc):
    if (not pairp(tys)):
        return acc
    else:
        tg = xal_in_tag_of_type(head(tys))
        return xal_in_tag_of_list(tail(tys), (acc if al_eq(acc, sym("num")) else (acc if (tg is None) else tg)))

# Element type of a container type, the type a `car`, `at`, `nth` or `vec-ref` read yields.
def xal_in_elem_ty(ty):
    if (not (pairp(ty) and
        al_truthy(xal_proper_list_p(ty)) and
        symbolp(head(ty)) and
        (not (head(ty) is None)))):
        return None
    else:
        h = xal_unbang_type_str(head(ty))
        n = xal_proper_list_len(tail(ty))
        if ((al_equal(h, "list") or al_equal(h, "pvec")) and al_num_eq(n, 1)):
            return head(tail(ty))
        elif (al_equal(h, "vec") and (n >= 1)):
            return head(tail(ty))
        elif (al_equal(h, "pair") and al_num_eq(n, 2)):
            return head(tail(ty))
        elif (al_equal(h, "?") and al_num_eq(n, 1)):
            return xal_in_elem_ty(head(tail(ty)))
        else:
            return None

# Recognizes every fixnum-only (`fx`-prefixed) operator, whose wrap/trap semantics need a proved fix61 range.
def xal_in_fx_op_p(op):
    return (
        (
            (
                (
                    lambda s:
                        (
                            al_bool((al_len(s) >= 3)) and
                            (al_bool(al_num_eq(al_at(s, 0), 102)) and al_bool(al_num_eq(al_at(s, 1), 120)))
                        )
                )(string_downcase(str(op)))
                if (not al_eq(op, True))
                else None
            )
            if (not (op is None))
            else None
        )
        if symbolp(op)
        else None
    )

# Recognizes the arithmetic and comparison operators that have no faithful model over the `num` union.
def xal_in_arith_op_p(op):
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
    elif al_equal(__xar_case_k, sym("rem")):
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
    elif al_equal(__xar_case_k, sym("eq")):
        return True
    elif al_equal(__xar_case_k, sym("equal")):
        return True
    else:
        return xal_in_fx_op_p(op)

# Recognizes the integer arithmetic heads whose result type is the join of their operand types.
def xal_in_arith_head_p(op):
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
    elif al_equal(__xar_case_k, sym("rem")):
        return True
    else:
        return None

# Recognizes the reads that yield a container's element type.
def xal_in_elem_read_p(op):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("car")):
        return True
    elif al_equal(__xar_case_k, sym("cadr")):
        return True
    elif al_equal(__xar_case_k, sym("at")):
        return True
    elif al_equal(__xar_case_k, sym("nth")):
        return True
    elif al_equal(__xar_case_k, sym("vec-ref")):
        return True
    elif al_equal(__xar_case_k, sym("pvec-ref")):
        return True
    elif al_equal(__xar_case_k, sym("list-head-or")):
        return True
    elif al_equal(__xar_case_k, sym("vec-get-or")):
        return True
    elif al_equal(__xar_case_k, sym("pvec-get-or")):
        return True
    else:
        return None

# Recognizes the packed-vector operations whose element argument the runtime range-checks as `i64` or `f32`.
def xal_in_packed_op_p(op):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("i64-vec-make")):
        return True
    elif al_equal(__xar_case_k, sym("i64-vec-set")):
        return True
    elif al_equal(__xar_case_k, sym("i32-vec-make")):
        return True
    elif al_equal(__xar_case_k, sym("i32-vec-set")):
        return True
    elif al_equal(__xar_case_k, sym("u8-vec-make")):
        return True
    elif al_equal(__xar_case_k, sym("u8-vec-set")):
        return True
    elif al_equal(__xar_case_k, sym("f32-vec-make")):
        return True
    elif al_equal(__xar_case_k, sym("f32-vec-set")):
        return True
    elif al_equal(__xar_case_k, sym("f32-vec-scale")):
        return True
    elif al_equal(__xar_case_k, sym("f64-vec-make")):
        return True
    elif al_equal(__xar_case_k, sym("f64-vec-set")):
        return True
    else:
        return None

# Joins two static types at a control-flow merge for tag purposes: the more dangerous tag wins.
def xal_in_join_ty(a, b):
    ta = xal_in_tag_of_type(a)
    tb = xal_in_tag_of_type(b)
    if (al_eq(ta, sym("num")) or al_eq(tb, sym("num"))):
        return sym("num")
    elif al_eq(ta, sym("intx")):
        return a
    elif al_eq(tb, sym("intx")):
        return b
    else:
        return None

# Joins the static types of a list of alternatives.
def xal_in_join_list(es, env, acc):
    if (not pairp(es)):
        return acc
    else:
        return xal_in_join_list(tail(es), env, xal_in_join_ty(acc, xal_in_ty_of(head(es), env)))

# Static type of the last expression of a body, the value a `let`, `progn` or clause produces.
def xal_in_last_ty(es, env):
    if (not pairp(es)):
        return None
    elif (not pairp(tail(es))):
        return xal_in_ty_of(head(es), env)
    else:
        return xal_in_last_ty(tail(es), env)

# Static types of the bodies of `cond`, `case` or `match` clauses, joined.
def xal_in_clauses_ty(cls, env, skip, acc):
    if (not pairp(cls)):
        return acc
    else:
        cl = head(cls)
        return xal_in_clauses_ty(tail(cls), env, skip, (
            xal_in_join_ty(acc, xal_in_last_ty((tail(cl) if al_truthy(skip) else cl), env))
            if (pairp(cl) and al_truthy(xal_proper_list_p(cl)))
            else acc
        ))

# Extends the variable-type environment with one `let`/`let*` binding list.
def xal_in_bind_env(binds, env, cur, seq_p):
    if (not pairp(binds)):
        return cur
    else:
        b = head(binds)
        if (not (pairp(b) and al_num_eq(xal_proper_list_len(b), 2))):
            return xal_in_bind_env(tail(binds), env, cur, seq_p)
        else:
            lp = xal_let_lhs_parts(head(b))
            return xal_in_bind_env(tail(binds), env, (
                cur
                if (lp is None)
                else xal_in_env_put(cur, al_at(lp, 0), (
                    al_at(lp, 2)
                    if al_truthy(al_at(lp, 1))
                    else xal_in_ty_of(head(tail(b)), (cur if al_truthy(seq_p) else env))
                ))
            ), seq_p)

# Records one variable's static type (nil clears a shadowed outer binding).
def xal_in_env_put(env, nm, ty):
    if (symbolp(nm) and (not (nm is None)) and (not al_eq(nm, True))):
        return [map_put(al_at(env, 0), nm, ty), al_at(env, 1), al_at(env, 2), al_at(env, 3), al_at(env, 4)]
    else:
        return env

# Clears a list of binder names so an inner binder never inherits an outer type.
def xal_in_env_clear(env, names):
    if (names is None):
        return env
    else:
        return xal_in_env_clear(xal_in_env_put(env, head(names), None), tail(names))

# Extends the environment with a typed parameter list (`(x int)` annotations; bare names clear).
def xal_in_env_params(ps, env):
    if (not pairp(ps)):
        return env
    else:
        p = head(ps)
        nm = (head(p) if pairp(p) else p)
        ty = (head(tail(p)) if (pairp(p) and (xal_proper_list_len(p) >= 2)) else None)
        return xal_in_env_params(tail(ps), xal_in_env_put(env, nm, ty))

# Binds a `match` pattern: a bare variable takes the scrutinee's type, a data-variant pattern binds each
# field to its declared field type, and every other binder is cleared.
def xal_in_bind_pat(pat, sty, env):
    vmap = al_at(env, 2)
    env0 = xal_in_env_clear(env, xal_collect_pat_vars(pat, vmap, None))
    if (symbolp(pat) and (not (pat is None)) and (not al_eq(pat, True)) and (not (pat in vmap))):
        return xal_in_env_put(env0, pat, sty)
    else:
        return xal_in_bind_pat_fields(pat, env0, vmap)

# Binds the positional fields of a data-variant pattern to their declared field types, at any depth.
def xal_in_bind_pat_fields(pat, env, vmap):
    if (not (pairp(pat) and al_truthy(xal_proper_list_p(pat)))):
        return env
    elif (symbolp(head(pat)) and (not (head(pat) is None)) and (head(pat) in vmap)):
        return xal_in_bind_pat_args(tail(pat), al_at(vmap.get(head(pat)), 3), env, vmap)
    else:
        return xal_in_bind_pat_list(pat, env, vmap)

# Binds one data-variant pattern's arguments to the variant's declared field types.
def xal_in_bind_pat_args(args, ftypes, env, vmap):
    if (not pairp(args)):
        return env
    else:
        a = head(args)
        ft = al_list_head_or(ftypes, None)
        env1 = (
            xal_in_env_put(env, a, ft)
            if (symbolp(a) and (not (a is None)) and (not al_eq(a, True)))
            else xal_in_bind_pat_fields(a, env, vmap)
        )
        return xal_in_bind_pat_args(tail(args), (tail(ftypes) if pairp(ftypes) else None), env1, vmap)

# Walks a sub-pattern list rebinding every nested data-variant pattern it contains.
def xal_in_bind_pat_list(xs, env, vmap):
    if (not pairp(xs)):
        return env
    else:
        return xal_in_bind_pat_list(tail(xs), xal_in_bind_pat_fields(head(xs), env, vmap), vmap)

# Static types of a `match`/`recv-match` arm body list, joined, with pattern binders bound.
def xal_in_match_ty(cls, sty, env, acc):
    if (not pairp(cls)):
        return acc
    else:
        cl = head(cls)
        if (not (pairp(cl) and al_truthy(xal_proper_list_p(cl)))):
            return xal_in_match_ty(tail(cls), sty, env, acc)
        else:
            sr = xal_split_match_clause(cl)
            if (al_at(sr, 0) is None):
                return xal_in_match_ty(tail(cls), sty, env, acc)
            else:
                return xal_in_match_ty(tail(cls), sty, env, xal_in_join_ty(acc, xal_in_last_ty(al_at(sr, 4), xal_in_bind_pat(al_at(sr, 1), sty, env))))

# Binds the targets of a `bind`/`mv-let` to the component types of a direct `(values ...)` producer.
def xal_in_bind_mv(vars, prod, env):
    vs = xal_mv_binder_syms(vars, None)
    if (pairp(prod) and
        al_truthy(xaln_tag_p(prod, sym("values"))) and
        al_truthy(xal_proper_list_p(prod))):
        return xal_in_bind_mv_loop(vs, tail(prod), env)
    else:
        return xal_in_env_clear(env, vs)

# Binds each `bind` target to the static type of the matching `(values ...)` component.
def xal_in_bind_mv_loop(vs, es, env):
    if (vs is None):
        return env
    else:
        return xal_in_bind_mv_loop(tail(vs), (tail(es) if pairp(es) else None), xal_in_env_put(env, head(vs), (xal_in_ty_of(head(es), env) if pairp(es) else None)))

# Static type of an applied lambda `((lambda (p ...) body) arg ...)`, with its parameters bound to the
# argument types so a value passed into an untyped lambda keeps its type.
def xal_in_lambda_app_ty(hd, args, env):
    if (not (al_truthy(xal_proper_list_p(hd)) and
        (xal_proper_list_len(hd) >= 3) and
        al_truthy(xal_proper_list_p(head(tail(hd)))))):
        return None
    else:
        return xal_in_last_ty(tail(tail(hd)), xal_in_lambda_env(head(tail(hd)), args, env))

# Binds an applied lambda's parameters to the static types of the arguments at the call.
def xal_in_lambda_env(ps, args, env):
    if (not pairp(ps)):
        return env
    else:
        p = head(ps)
        nm = (head(p) if pairp(p) else p)
        dty = (head(tail(p)) if (pairp(p) and (xal_proper_list_len(p) >= 2)) else None)
        aty = (xal_in_ty_of(head(args), env) if pairp(args) else None)
        return xal_in_lambda_env(tail(ps), (tail(args) if pairp(args) else None), xal_in_env_put(env, nm, (aty if (dty is None) else dty)))

# Static type of an expression: tracked variables, callee results, struct and variant field reads, element
# reads, arithmetic joins and every control-flow merge.  nil means "not tracked", never "safe to wrap".
def xal_in_ty_of(e, env):
    if numberp(e):
        return None
    elif (symbolp(e) and (not (e is None)) and (not al_eq(e, True))):
        return al_map_get_or(al_at(env, 0), e, None)
    elif (not (pairp(e) and al_truthy(xal_proper_list_p(e)))):
        return None
    elif (pairp(head(e)) and al_eq(head(head(e)), sym("lambda"))):
        return xal_in_lambda_app_ty(head(e), tail(e), env)
    elif (not (symbolp(head(e)) and (not (head(e) is None)))):
        return None
    elif (head(e) in al_at(env, 0)):
        return None
    else:
        hd = head(e)
        args = tail(e)
        n = xal_proper_list_len(tail(e))
        if (al_eq(hd, sym("quote")) or al_eq(hd, sym("quasiquote"))):
            return None
        elif (al_eq(hd, sym("if")) and (n >= 3)):
            return xal_in_join_ty(xal_in_ty_of(nth(2, e), env), xal_in_ty_of(nth(3, e), env))
        elif (al_eq(hd, sym("if")) and al_num_eq(n, 2)):
            return xal_in_ty_of(nth(2, e), env)
        elif al_eq(hd, sym("progn")):
            return xal_in_last_ty(args, env)
        elif ((al_eq(hd, sym("let")) or al_eq(hd, sym("let*")) or al_eq(hd, sym("par-let"))) and
            (n >= 1) and
            al_truthy(xal_proper_list_p(head(args)))):
            return xal_in_last_ty(tail(args), xal_in_bind_env(head(args), env, env, al_bool((not al_eq(hd, sym("let"))))))
        elif al_eq(hd, sym("cond")):
            return xal_in_clauses_ty(args, env, True, None)
        elif (al_eq(hd, sym("case")) and (n >= 1)):
            return xal_in_clauses_ty(tail(args), env, True, None)
        elif ((al_eq(hd, sym("match")) or al_eq(hd, sym("recv-match"))) and (n >= 1)):
            return xal_in_match_ty(tail(args), xal_in_ty_of(head(args), env), env, None)
        elif ((al_eq(hd, sym("bind")) or al_eq(hd, sym("mv-let"))) and
            (n >= 2) and
            al_truthy(xal_proper_list_p(head(args)))):
            return xal_in_last_ty(tail(tail(args)), xal_in_bind_mv(head(args), nth(1, args), env))
        elif (al_eq(hd, sym("with-arena")) and (n >= 1)):
            return xal_in_last_ty(args, env)
        elif (al_eq(hd, sym("catch-return")) and (n >= 1)):
            return xal_in_last_ty(args, env)
        elif al_truthy(xal_in_arith_head_p(hd)):
            return xal_in_join_list(args, env, None)
        elif (al_truthy(xal_in_elem_read_p(hd)) and (n >= 1)):
            return xal_in_elem_ty(xal_in_ty_of((nth(2, e) if al_eq(hd, sym("nth")) else head(args)), env))
        elif (hd in al_at(env, 3)):
            rec = (al_at(env, 3)).get(hd)
            if al_eq(al_at(rec, 0), sym("get")):
                return al_at(rec, 3)
            elif al_eq(al_at(rec, 0), sym("make")):
                return al_at(rec, 1)
            else:
                return None
        elif (hd in al_at(env, 1)):
            return (al_at(env, 1)).get(hd)
        else:
            return None

# The static tag of an expression: the only two tags this pass acts on.
def xal_in_tag(e, env):
    return xal_in_tag_of_type(xal_in_ty_of(e, env))

# Reports the first argument carrying a rejected tag, or nil when every argument is acceptable.
def xal_in_bad_arg(args, env, want_num_only):
    if (not pairp(args)):
        return None
    else:
        tg = xal_in_tag(head(args), env)
        if (al_eq(tg, sym("num")) or ((not al_truthy(want_num_only)) and al_eq(tg, sym("intx")))):
            return cons(tg, head(args))
        else:
            return xal_in_bad_arg(tail(args), env, want_num_only)

# Rejects an operator application whose operand is statically `int` (fx ops) or `num` (all arithmetic).
def xal_in_check_op(hd, args, env, where):
    is_fx = xal_in_fx_op_p(hd)
    is_ar = xal_in_arith_op_p(hd)
    if (not (al_truthy(is_fx) or al_truthy(is_ar))):
        return cons(True, None)
    else:
        bad = xal_in_bad_arg(args, env, al_bool((not al_truthy(is_fx))))
        if (bad is None):
            return cons(True, None)
        elif al_eq(head(bad), sym("intx")):
            return cons(
                None,
                ("Type error: fixnum-only operator " + str(hd) + " applied to the exact integer " + format_sexp(tail(bad)) + " in " + where + ": an int carries no 61-bit fixnum range")
            )
        else:
            return cons(
                None,
                ("Type error: operator " + str(hd) + " applied to the num value " + format_sexp(tail(bad)) + " in " + where + ": arithmetic over num is unmodelled float arithmetic")
            )

# Rejects an `int` or `num` value flowing into a position the runtime range-checks as `i64`: narrowing is
# never free, so it fails closed instead of extracting an unchecked boundary.
def xal_in_check_narrow(ty, e, env, where, what):
    tg = xal_in_tag(e, env)
    if ((tg is None) or (not (al_truthy(xal_i64_type_p(ty)) or al_truthy(xal_f64_type_p(ty))))):
        return cons(True, None)
    else:
        return cons(
            None,
            ("Type error: " + ("exact integer " if al_eq(tg, sym("intx")) else "num value ") + format_sexp(e) + " flows into the " + xal_unbang_type_str(ty) + " " + what + " in " + where + ": narrowing needs a proved 61-bit fixnum range")
        )

# Checks every argument of a call against the callee's declared parameter types.
def xal_in_check_args(args, ptypes, env, where, callee):
    if ((not pairp(args)) or (not pairp(ptypes))):
        return cons(True, None)
    else:
        return xal_let_ok(
            (r(xal_in_check_narrow(head(ptypes), head(args), env, where, ("parameter of " + callee))))(),
            xal_in_check_args(tail(args), tail(ptypes), env, where, callee)
        )

# Checks the element arguments of a packed-vector operation, whose values the runtime range-checks.
def xal_in_check_packed(args, env, where, op):
    if (not pairp(args)):
        return cons(True, None)
    else:
        tg = xal_in_tag(head(args), env)
        if (tg is None):
            return xal_in_check_packed(tail(args), env, where, op)
        else:
            return cons(
                None,
                ("Type error: " + ("exact integer " if al_eq(tg, sym("intx")) else "num value ") + format_sexp(head(args)) + " passed to " + str(op) + " in " + where + ": a packed vector element needs a proved 61-bit fixnum range")
            )

# Threads the audit across a list of expressions, stopping at the first rejection.
def xal_in_check_list(es, env, where):
    if (not pairp(es)):
        return cons(True, None)
    else:
        return xal_let_ok((r(xal_in_check_expr(head(es), env, where)))(), xal_in_check_list(tail(es), env, where))

# Checks one `let`/`let*` binding list and returns the extended environment.
def xal_in_check_binds(binds, env, cur, seq_p, where):
    if (not pairp(binds)):
        return cons(True, cur)
    else:
        b = head(binds)
        if (not (pairp(b) and al_num_eq(xal_proper_list_len(b), 2))):
            return xal_in_check_binds(tail(binds), env, cur, seq_p, where)
        else:
            ev = (cur if al_truthy(seq_p) else env)
            lp = xal_let_lhs_parts(head(b))
            return xal_let_ok(
                (r(xal_in_check_expr(head(tail(b)), ev, where)))(
                    _n(
                        (
                            xal_in_check_narrow(al_at(lp, 2), head(tail(b)), ev, where, "binder")
                            if ((not (lp is None)) and al_truthy(al_at(lp, 1)))
                            else cons(True, None)
                        )
                    )
                ),
                xal_in_check_binds(tail(binds), env, (
                    cur
                    if (lp is None)
                    else xal_in_env_put(cur, al_at(lp, 0), (al_at(lp, 2) if al_truthy(al_at(lp, 1)) else xal_in_ty_of(head(tail(b)), ev)))
                ), seq_p, where)
            )

# Audits every arm of a `match`/`recv-match` with its pattern binders bound.
def xal_in_check_match(cls, sty, env, where):
    if (not pairp(cls)):
        return cons(True, None)
    else:
        cl = head(cls)
        if (not (pairp(cl) and al_truthy(xal_proper_list_p(cl)))):
            return xal_in_check_match(tail(cls), sty, env, where)
        else:
            sr = xal_split_match_clause(cl)
            if (al_at(sr, 0) is None):
                return xal_in_check_match(tail(cls), sty, env, where)
            else:
                env2 = xal_in_bind_pat(al_at(sr, 1), sty, env)
                return xal_let_ok(
                    (rg((xal_in_check_expr(al_at(sr, 3), env2, where) if al_truthy(al_at(sr, 2)) else cons(True, None))))(rb(xal_in_check_list(al_at(sr, 4), env2, where))),
                    xal_in_check_match(tail(cls), sty, env, where)
                )

# Audits `case` clause bodies only: a clause head holds literal keys, never an applied operator.
def xal_in_check_case(cls, env, where):
    if (not pairp(cls)):
        return cons(True, None)
    else:
        cl = head(cls)
        if (not (pairp(cl) and al_truthy(xal_proper_list_p(cl)))):
            return xal_in_check_case(tail(cls), env, where)
        else:
            return xal_let_ok(
                (rb(xal_in_check_list(tail(cl), env, where)))(),
                xal_in_check_case(tail(cls), env, where)
            )

# Collects the binder names of a parameter list so they shadow any outer binding.
def xal_in_param_syms(ps, acc):
    if (not pairp(ps)):
        return reverse(acc)
    else:
        nm = (head(head(ps)) if pairp(head(ps)) else head(ps))
        return xal_in_param_syms(tail(ps), (cons(nm, acc) if (symbolp(nm) and (not (nm is None)) and (not al_eq(nm, True))) else acc))

# Recognizes `(fixnump x)` on a tracked variable: the Wave-T11 test whose true branch proves the value
# is an exact integer inside the 61-bit fixnum range, so an `int` or `num` receiver narrows to `i64` there.
def xal_in_fixnump_test_p(e, env) -> bool:
    return (
        (
            (
                al_bool(al_num_eq(xal_proper_list_len(e), 2)) and
                (
                    al_eq(head(e), sym("fixnump")) and
                    (
                        al_bool((not (sym("fixnump") in al_at(env, 0)))) and
                        (
                            symbolp(head(tail(e))) and
                            (al_bool((not (head(tail(e)) is None))) and al_bool((not al_eq(head(tail(e)), True))))
                        )
                    )
                )
            )
            if al_truthy(xal_proper_list_p(e))
            else None
        )
        if pairp(e)
        else None
    )

# Recursively audits one expression for every Wave-T11 fail-closed rule.
def xal_in_check_expr(e, env, where):
    if (not (pairp(e) and al_truthy(xal_proper_list_p(e)))):
        return cons(True, None)
    elif (pairp(head(e)) and al_eq(head(head(e)), sym("lambda"))):
        return xal_let_ok(
            (ra(xal_in_check_list(tail(e), env, where)))(),
            xal_in_check_list(tail(tail(head(e))), xal_in_lambda_env(head(tail(head(e))), tail(e), env), where)
        )
    else:
        hd = head(e)
        args = tail(e)
        n = xal_proper_list_len(tail(e))
        if (al_eq(hd, sym("quote")) or al_eq(hd, sym("quasiquote"))):
            return cons(True, None)
        elif ((al_eq(hd, sym("let")) or al_eq(hd, sym("let*")) or al_eq(hd, sym("par-let"))) and
            (n >= 1) and
            al_truthy(xal_proper_list_p(head(args)))):
            return xal_let_ok(
                (env2(xal_in_check_binds(head(args), env, env, al_bool((not al_eq(hd, sym("let")))), where)))(),
                xal_in_check_list(tail(args), env2, where)
            )
        elif (al_eq(hd, sym("lambda")) and (n >= 1) and al_truthy(xal_proper_list_p(head(args)))):
            return xal_in_check_list(tail(args), xal_in_env_params(head(args), xal_in_env_clear(env, xal_in_param_syms(head(args), None))), where)
        elif (al_eq(hd, sym("if")) and (n >= 2) and al_truthy(xal_in_fixnump_test_p(head(args), env))):
            return xal_let_ok(
                (rc(xal_in_check_expr(head(args), env, where)))(rt(xal_in_check_expr(nth(1, args), xal_in_env_put(env, head(tail(head(args))), sym("i64")), where))),
                xal_in_check_list(tail(tail(args)), env, where)
            )
        elif ((al_eq(hd, sym("match")) or al_eq(hd, sym("recv-match"))) and (n >= 1)):
            return xal_let_ok(
                (rs(xal_in_check_expr(head(args), env, where)))(
                    rn(
                        (
                            cons(True, None)
                            if al_truthy(xal_in_pats_all_var_p(tail(args)))
                            else xal_in_check_no_num(head(args), env, where, "match")
                        )
                    )
                ),
                xal_in_check_match(tail(args), xal_in_ty_of(head(args), env), env, where)
            )
        elif (al_eq(hd, sym("case")) and (n >= 1)):
            return xal_let_ok(
                (rs(xal_in_check_expr(head(args), env, where)))(rn(xal_in_check_no_num(head(args), env, where, "case"))),
                xal_in_check_case(tail(args), env, where)
            )
        elif ((al_eq(hd, sym("bind")) or al_eq(hd, sym("mv-let"))) and
            (n >= 2) and
            al_truthy(xal_proper_list_p(head(args)))):
            return xal_let_ok(
                (rp(xal_in_check_expr(nth(1, args), env, where)))(),
                xal_in_check_list(tail(tail(args)), xal_in_bind_mv(head(args), nth(1, args), env), where)
            )
        elif (not (symbolp(hd) and (not (hd is None)) and (not al_eq(hd, True)))):
            return xal_in_check_list(e, env, where)
        elif (hd in al_at(env, 0)):
            return xal_in_check_list(args, env, where)
        else:
            return xal_let_ok(
                (ro(xal_in_check_op(hd, args, env, where)))(
                    rp(
                        (
                            xal_in_check_packed(tail(args), env, where, hd)
                            if al_truthy(xal_in_packed_op_p(hd))
                            else cons(True, None)
                        )
                    ),
                    rc(
                        (
                            xal_in_check_args(args, (al_at(env, 4)).get(hd), env, where, str(hd))
                            if (hd in al_at(env, 4))
                            else cons(True, None)
                        )
                    ),
                    rs(
                        (
                            xal_in_check_sop((al_at(env, 3)).get(hd), args, env, where, hd)
                            if (hd in al_at(env, 3))
                            else cons(True, None)
                        )
                    ),
                    rv(
                        (
                            xal_in_check_args(args, al_at((al_at(env, 2)).get(hd), 3), env, where, str(hd))
                            if (hd in al_at(env, 2))
                            else cons(True, None)
                        )
                    )
                ),
                xal_in_check_list(args, env, where)
            )

# Rejects dispatching on a `num` scrutinee: a literal key is compared with the runtime's `equal`, which
# parts company with the model on a float value.
def xal_in_check_no_num(e, env, where, what):
    if (not al_eq(xal_in_tag(e, env), sym("num"))):
        return cons(True, None)
    else:
        return cons(
            None,
            ("Type error: " + what + " dispatches on the num value " + format_sexp(e) + " in " + where + ": a num key comparison is unmodelled float equality")
        )

# True when every pattern of a `match` is a plain binder, which never compares the scrutinee.
def xal_in_pats_all_var_p(cls):
    if (not pairp(cls)):
        return True
    elif (not (pairp(head(cls)) and al_truthy(xal_proper_list_p(head(cls))))):
        return True
    else:
        sr = xal_split_match_clause(head(cls))
        return (
            xal_in_pats_all_var_p(tail(cls))
            if al_truthy((
                True
                if (al_at(sr, 0) is None)
                else (lambda pat: (symbolp(pat) and al_bool((not (pat is None)))))(al_at(sr, 1))
            ))
            else None
        )

# Checks a struct constructor or `-with-` updater argument against the declared field type.
def xal_in_check_sop(rec, args, env, where, op):
    if al_eq(al_at(rec, 0), sym("make")):
        return xal_in_check_args(args, al_at(rec, 3), env, where, str(op))
    elif al_eq(al_at(rec, 0), sym("set")):
        if (pairp(args) and pairp(tail(args))):
            return xal_in_check_narrow(al_at(rec, 3), nth(1, args), env, where, ("field of " + str(op)))
        else:
            return cons(True, None)
    else:
        return cons(True, None)

# Indexes every pure function's declared return type and parameter types, so a callee result keeps its tag
# and an argument is checked against the parameter the runtime range-checks.
def xal_in_collect_sigs(defuns, rets, ptys):
    if (defuns is None):
        return cons(rets, ptys)
    else:
        return xal_in_collect_sigs(tail(defuns), (
            lambda rt:
                (rets if (rt is None) else map_put(rets, al_at(head(defuns), 0), rt))
        )(al_at(head(defuns), 4)), map_put(ptys, al_at(head(defuns), 0), al_at(head(defuns), 3)))

# Rebuilds `(name type)` pairs from a parsed defun's parallel parameter and parameter-type lists.
def xal_in_zip_params(names, types, acc):
    if (not pairp(names)):
        return reverse(acc)
    else:
        return xal_in_zip_params(tail(names), (tail(types) if pairp(types) else None), cons([head(names), al_list_head_or(types, None)], acc))

# Audits one function: its body, its contracts (where `result` carries the declared return type), its
# termination measures, and the narrowing its own return position performs.
def xal_in_check_defuns(defuns, env):
    if (defuns is None):
        return cons(True, None)
    else:
        d = head(defuns)
        nm = ("function " + str(al_at(d, 0)))
        ret = al_at(d, 4)
        env1 = xal_in_env_params(xal_in_zip_params(al_at(d, 1), al_at(d, 3), None), env)
        env2 = xal_in_env_put(env1, sym("result"), ret)
        return xal_let_ok(
            (rb(xal_in_check_list(al_at(d, 2), env1, nm)))(
                rr(
                    (
                        cons(True, None)
                        if (ret is None)
                        else xal_in_check_narrow(ret, xal_in_body_expr(al_at(d, 2)), env1, nm, "return")
                    )
                ),
                rq(xal_in_check_list(al_at(d, 6), env2, nm)),
                re(xal_in_check_list(al_at(d, 7), env2, nm)),
                rd(xal_in_check_list(al_at(d, 8), env2, nm))
            ),
            xal_in_check_defuns(tail(defuns), env)
        )

# The expression a function's body returns, the one its declared return type range-checks.
def xal_in_body_expr(body):
    if (not pairp(body)):
        return None
    elif (not pairp(tail(body))):
        return head(body)
    else:
        return xal_in_body_expr(tail(body))

# Audits both sides of every law under its quantified binders.
def xal_in_check_laws(laws, env):
    if (laws is None):
        return cons(True, None)
    else:
        f = head(laws)
        env2 = xal_in_env_params(nth(2, f), xal_in_env_clear(env, xal_in_param_syms(nth(2, f), None)))
        return xal_let_ok(
            (r(xal_in_check_list([nth(3, f), nth(4, f)], env2, ("law " + str(head(tail(f)))))))(),
            xal_in_check_laws(tail(laws), env)
        )

# Entry point of the Wave-T11 exact-int / num audit over all parsed defuns, laws and top-level forms.
def xal_check_intnum_parsed(defuns, laws, top_other, tenv):
    sigs = xal_in_collect_sigs(defuns, {}, {})
    env = [{}, head(sigs), xal_tenv_vmap(tenv), xal_tenv_sop(tenv), tail(sigs)]
    return xal_let_ok(
        (rd(xal_in_check_defuns(defuns, env)))(rl(xal_in_check_laws(laws, env))),
        xal_in_check_list(top_other, env, "top-level")
    )

# Checks whether a byte is an ASCII letter or underscore allowed to start a module path segment.
def xal_mod_seg_start_p(c):
    return (
        (al_bool((c >= 65)) and al_bool((c <= 90))) or
        ((al_bool((c >= 97)) and al_bool((c <= 122))) or al_bool(al_num_eq(c, 95)))
    )

# Checks whether a byte is allowed inside a module path segment (alphanumeric, `_`, or `-`).
def xal_mod_seg_char_p(c):
    return al_or(
        xal_mod_seg_start_p(c),
        lambda: ((al_bool((c >= 48)) and al_bool((c <= 57))) or al_bool(al_num_eq(c, 45)))
    )

# Verifies that every trailing character of a module segment satisfies `xal-mod-seg-char-p`.
def xal_mod_valid_seg_loop(s, i, n):
    if (i >= n):
        return True
    elif al_truthy(xal_mod_seg_char_p(al_at(s, i))):
        return xal_mod_valid_seg_loop(s, al_wrap((i + 1)), n)
    else:
        return None

# Validates a single module alias or segment name (1–64 chars, valid start and body characters).
def xal_mod_valid_seg_p(s):
    return (
        (
            (
                (
                    xal_mod_valid_seg_loop(s, 1, al_len(s))
                    if al_truthy(xal_mod_seg_start_p(al_at(s, 0)))
                    else None
                )
                if (al_len(s) <= 64)
                else None
            )
            if (al_len(s) >= 1)
            else None
        )
        if stringp(s)
        else None
    )

# Validates a dot-separated module path, enforcing non-empty segments and at most 8 segments.
def xal_mod_valid_name_loop(s, i, n, seg_len, seg_cnt):
    if (i >= n):
        return (al_bool((seg_len > 0)) and al_bool((seg_cnt <= 8)))
    else:
        c = al_at(s, i)
        if al_num_eq(c, 46):
            if (al_num_eq(seg_len, 0) or (seg_cnt >= 8)):
                return None
            else:
                return xal_mod_valid_name_loop(s, al_wrap((i + 1)), n, 0, al_wrap((seg_cnt + 1)))
        elif al_num_eq(seg_len, 0):
            if al_truthy(xal_mod_seg_start_p(c)):
                return xal_mod_valid_name_loop(s, al_wrap((i + 1)), n, 1, seg_cnt)
            else:
                return None
        elif al_truthy(xal_mod_seg_char_p(c)):
            return xal_mod_valid_name_loop(s, al_wrap((i + 1)), n, al_wrap((seg_len + 1)), seg_cnt)
        else:
            return None

# Validates a full dotted module name (1–64 chars, <= 8 segments) matching the compiler's module grammar.
def xal_mod_valid_name_p(s):
    return (
        (
            (xal_mod_valid_name_loop(s, 0, al_len(s), 0, 1) if (al_len(s) <= 64) else None)
            if (al_len(s) >= 1)
            else None
        )
        if stringp(s)
        else None
    )

# Fast pre-check detecting whether a file contains any top-level `(module ...)` or `(import ...)` forms.
def xal_mod_has_forms_p(forms):
    if (forms is None):
        return None
    else:
        f = head(forms)
        if (pairp(f) and
            symbolp(head(f)) and
            (not (head(f) is None)) and
            (not al_truthy(xaln_tag_p(f, True)))):
            hn = string_downcase(str(head(f)))
            if (al_equal(hn, "module") or al_equal(hn, "import")):
                return True
            else:
                return xal_mod_has_forms_p(tail(forms))
        else:
            return xal_mod_has_forms_p(tail(forms))

# Ensures a module-local declaration/export symbol contains no `/` and returns its lowercased name.
def xal_mod_check_no_slash_sym(sym_2, what):
    if ((not symbolp(sym_2)) or (sym_2 is None) or al_eq(sym_2, True)):
        return cons(None, ("Module error: expected identifier for " + what))
    else:
        s = str(sym_2)
        if (xal_last_slash_loop(s, 0, -1) >= 0):
            return cons(None, ("Module error: identifier cannot contain '/': " + s))
        else:
            return cons(True, string_downcase(s))

# Converts a list of symbols/strings into a lowercased membership map (e.g. generic type params).
def xal_mod_str_list_to_map(xs, m):
    if (xs is None):
        return m
    else:
        return xal_mod_str_list_to_map(tail(xs), map_put(m, string_downcase(str(head(xs))), True))

# Adds bare or `(name type)` parameter symbols (ignoring `&rest`) into a lowercased lexical-scope map.
def xal_mod_sym_list_to_str_map(xs, m):
    if (xs is None):
        return m
    else:
        nm = (head(head(xs)) if pairp(head(xs)) else head(xs))
        return xal_mod_sym_list_to_str_map(tail(xs), (
            map_put(m, string_downcase(str(nm)), True)
            if (symbolp(nm) and (not al_truthy(xal_rest_sym_p(nm))))
            else m
        ))

# Copies key-value entries from a source map into a destination map.
def xal_mod_merge_maps(dst, src_keys, src):
    if (src_keys is None):
        return dst
    else:
        return xal_mod_merge_maps(map_put(dst, head(src_keys), src.get(head(src_keys))), tail(src_keys), src)

# Pre-scans a module body for `struct`/`defstruct`/`data`/`type` declarations to map local type names to generic arity.
def xal_mod_collect_body_tnames(body, tmap):
    if (body is None):
        return tmap
    else:
        f = head(body)
        if (pairp(f) and symbolp(head(f)) and (not (head(f) is None)) and (xal_proper_list_len(f) >= 2)):
            hn = string_downcase(str(head(f)))
            if (al_equal(hn, "struct") or
                al_equal(hn, "defstruct") or
                al_equal(hn, "data") or
                al_equal(hn, "type")):
                hdr = xal_parse_type_header(head(tail(f)))
                if (not (hdr is None)):
                    return xal_mod_collect_body_tnames(tail(body), map_put(tmap, al_at(hdr, 0), xal_tmap_entry_from_params(al_at(hdr, 1))))
                else:
                    return xal_mod_collect_body_tnames(tail(body), tmap)
            else:
                return xal_mod_collect_body_tnames(tail(body), tmap)
        else:
            return xal_mod_collect_body_tnames(tail(body), tmap)

# Extracts the field name symbol from either a bare field or typed `(field type)` specifier.
def xal_mod_field_name_sym(spec):
    if pairp(spec):
        return head(spec)
    else:
        return spec

# Registers a module struct's generated getter (`S-f`) and updater (`S-with-f`) names in the module defmap.
def xal_mod_add_struct_defs(nstr, fields, defmap):
    if (fields is None):
        return cons(True, defmap)
    else:
        return xal_let_ok(
            (fnm(xal_mod_check_no_slash_sym(xal_mod_field_name_sym(head(fields)), ("field of struct " + nstr))))(),
            (
                lambda d1:
                    (
                        lambda d2:
                            xal_mod_add_struct_defs(nstr, tail(fields), d2)
                    )(map_put(d1, (nstr + "-with-" + fnm), True))
            )(map_put(defmap, (nstr + "-" + fnm), True))
        )

# Registers a module ADT variant's generated field accessor names (`V-f`) in the module defmap.
def xal_mod_add_data_var_defs(vn, fspecs, defmap):
    if (fspecs is None):
        return cons(True, defmap)
    else:
        return xal_let_ok(
            (fr(xal_mod_check_no_slash_sym(xal_mod_field_name_sym(head(fspecs)), ("field of variant " + vn))))(),
            xal_mod_add_data_var_defs(vn, tail(fspecs), map_put(defmap, (vn + "-" + fr), True))
        )

# Registers all variant constructors, predicates, field getters, and nullary/ctor tags for a module `data` form.
def xal_mod_add_data_vars(tname, vars, defmap, adtset, mname):
    if (vars is None):
        return cons(True, cons(defmap, adtset))
    else:
        v = head(vars)
        vsym = (v if symbolp(v) else (head(v) if pairp(v) else None))
        return xal_let_ok(
            (vn(xal_mod_check_no_slash_sym(vsym, ("variant of " + tname))))(),
            (
                lambda fspecs:
                    (
                        lambda d1:
                            xal_let_ok(
                                (dr(xal_mod_add_data_var_defs(vn, fspecs, d1)))(),
                                (
                                    lambda a1:
                                        xal_mod_add_data_vars(tname, tail(vars), dr, a1, mname)
                                )(map_put(adtset, vn, (sym("nullary") if (fspecs is None) else sym("ctor"))))
                            )
                    )(map_put(map_put(defmap, (vn + "-p"), True), vn, True))
            )((None if symbolp(v) else (tail(v) if al_truthy(xal_proper_list_p(tail(v))) else None)))
        )

# Validates and collects exported symbol names from an `(export ...)` form inside a module.
def xal_mod_add_exports_loop(syms, mname, exps):
    if (syms is None):
        return cons(True, exps)
    else:
        return xal_let_ok(
            (sr(xal_mod_check_no_slash_sym(head(syms), ("export in module " + mname))))(),
            xal_mod_add_exports_loop(tail(syms), mname, cons(sr, exps))
        )

# Registers every member name of a module-scoped trait (bodyless specs, default `def` methods and Wave-T15
# `(:type Elem)` associated types) in the module defmap, so they qualify to `m/cmp` / `m/elem` and can be exported.
def xal_mod_scan_trait_methods(xs, mname, defmap):
    if (xs is None):
        return cons(True, defmap)
    elif (not pairp(xs)):
        return cons(None, ("Trait error: malformed trait body in module " + mname))
    elif al_truthy(xal_mod_super_kw_p(head(xs))):
        if (not pairp(tail(xs))):
            return cons(None, ("Trait error: :super needs a supertrait list in module " + mname))
        else:
            return xal_mod_scan_trait_methods(tail(tail(xs)), mname, defmap)
    elif (not (pairp(head(xs)) and al_truthy(xal_proper_list_p(head(xs))) and pairp(tail(head(xs))))):
        return cons(None, ("Trait error: malformed method spec in module " + mname))
    else:
        m = head(xs)
        h = (string_downcase(str(head(m))) if symbolp(head(m)) else "")
        is_def = (al_equal(h, "def") or al_equal(h, "defun"))
        nm = (head(tail(m)) if (al_truthy(is_def) or al_equal(h, ":type")) else head(m))
        return xal_let_ok(
            (hr((xal_parse_defun_header_checked(nm) if al_truthy(is_def) else cons(True, [nm, None]))))(nr(xal_mod_check_no_slash_sym((al_at(hr, 0) if al_truthy(is_def) else nm), ("trait method in module " + mname)))),
            xal_mod_scan_trait_methods(tail(xs), mname, map_put(defmap, nr, True))
        )

# Returns (cons t (vec (reverse exps) defmap typmap adtset (reverse imps))) or (cons nil err)
def xal_mod_scan_body(body, mname, body_tmap, exps, defmap, typmap, adtset, imps):
    if (body is None):
        return cons(True, [reverse(exps), defmap, typmap, adtset, reverse(imps)])
    else:
        f = head(body)
        if (pairp(f) and symbolp(head(f)) and (not (head(f) is None))):
            hn = string_downcase(str(head(f)))
            if al_equal(hn, "module"):
                return cons(None, "Module error: nested modules are not allowed")
            elif al_equal(hn, "import"):
                imps1 = (
                    cons(string_downcase(str(head(tail(f)))), imps)
                    if (al_truthy(xal_proper_list_p(f)) and
                        pairp(tail(f)) and
                        symbolp(head(tail(f))) and
                        (not (head(tail(f)) is None)) and
                        (not al_eq(head(tail(f)), True)))
                    else imps
                )
                return xal_mod_scan_body(tail(body), mname, body_tmap, exps, defmap, typmap, adtset, imps1)
            elif al_equal(hn, "export"):
                if (not al_truthy(xal_proper_list_p(f))):
                    return cons(None, ("Module error: invalid export form in module " + mname))
                else:
                    return xal_let_ok(
                        (er(xal_mod_add_exports_loop(tail(f), mname, exps)))(),
                        xal_mod_scan_body(tail(body), mname, body_tmap, er, defmap, typmap, adtset, imps)
                    )
            elif (al_equal(hn, "def") or
                al_equal(hn, "def-") or
                al_equal(hn, "defun") or
                al_equal(hn, "defun-local")):
                if (not (al_truthy(xal_proper_list_p(f)) and (xal_proper_list_len(f) >= 2))):
                    return cons(None, ("Module error: malformed " + hn + " in module " + mname))
                elif (al_truthy(xal_mod_where_def_p(f)) or al_truthy(xal_mod_constrained_def_p(f))):
                    return xal_let_ok(
                        (nr(xal_mod_check_no_slash_sym(head(head(tail(f))), (hn + " in module " + mname))))(),
                        xal_mod_scan_body(tail(body), mname, body_tmap, exps, map_put(defmap, nr, True), typmap, adtset, imps)
                    )
                else:
                    return xal_let_ok(
                        hr(xal_parse_defun_header_checked(head(tail(f))))(nr(xal_mod_check_no_slash_sym(al_at(hr, 0), (hn + " in module " + mname)))),
                        xal_mod_scan_body(tail(body), mname, body_tmap, exps, map_put(defmap, nr, True), typmap, adtset, imps)
                    )
            elif al_equal(hn, "defvar"):
                if (not (al_truthy(xal_proper_list_p(f)) and (xal_proper_list_len(f) >= 2))):
                    return cons(None, ("Module error: malformed " + hn + " in module " + mname))
                else:
                    return xal_let_ok(
                        (nr(xal_mod_check_no_slash_sym(head(tail(f)), (hn + " in module " + mname))))(),
                        xal_mod_scan_body(tail(body), mname, body_tmap, exps, map_put(defmap, nr, True), typmap, adtset, imps)
                    )
            elif al_equal(hn, "type"):
                if (not (al_truthy(xal_proper_list_p(f)) and al_num_eq(xal_proper_list_len(f), 3))):
                    return cons(None, ("Type error: malformed type alias in module " + mname))
                else:
                    return xal_let_ok(
                        hr(xal_parse_type_alias_header_checked(head(tail(f))))(aname(xal_mod_check_no_slash_sym(al_at(hr, 0), ("type alias in module " + mname)))),
                        xal_mod_scan_body(tail(body), mname, body_tmap, exps, map_put(defmap, aname, True), map_put(typmap, aname, xal_tmap_entry_from_params(al_at(hr, 1))), adtset, imps)
                    )
            elif (al_equal(hn, "law") or al_equal(hn, "bidi-law") or al_equal(hn, "verify-theorem")):
                if (al_truthy(xal_proper_list_p(f)) and (xal_proper_list_len(f) >= 5)):
                    return xal_let_ok(
                        (nr(xal_mod_check_no_slash_sym(head(tail(f)), (hn + " in module " + mname))))(),
                        xal_mod_scan_body(tail(body), mname, body_tmap, exps, defmap, typmap, adtset, imps)
                    )
                else:
                    return xal_mod_scan_body(tail(body), mname, body_tmap, exps, defmap, typmap, adtset, imps)
            elif al_equal(hn, "trait"):
                if (not (al_truthy(xal_proper_list_p(f)) and
                    (xal_proper_list_len(f) >= 3) and
                    pairp(head(tail(f))) and
                    al_truthy(xal_proper_list_p(head(tail(f)))))):
                    return cons(None, ("Trait error: malformed trait in module " + mname))
                else:
                    return xal_let_ok(
                        (tn(xal_mod_check_no_slash_sym(head(head(tail(f))), ("trait in module " + mname))))(dr(xal_mod_scan_trait_methods(tail(tail(f)), mname, map_put(defmap, tn, True)))),
                        xal_mod_scan_body(tail(body), mname, body_tmap, exps, dr, xal_mod_assoc_typmap(tail(tail(f)), xal_proper_list_len(tail(head(tail(f)))), typmap), adtset, imps)
                    )
            elif al_equal(hn, "impl"):
                return xal_mod_scan_body(tail(body), mname, body_tmap, exps, defmap, typmap, adtset, imps)
            elif (al_equal(hn, "struct") or al_equal(hn, "defstruct")):
                if (not (al_truthy(xal_proper_list_p(f)) and pairp(tail(f)))):
                    return cons(None, ("Module error: invalid struct in module " + mname))
                else:
                    hdr = xal_parse_type_header(head(tail(f)))
                    if (hdr is None):
                        return cons(None, ("Module error: invalid struct header in module " + mname))
                    else:
                        return xal_let_ok(
                            (sname(xal_mod_check_no_slash_sym(al_at(hdr, 0), ("struct in module " + mname))))(),
                            (
                                lambda tparams:
                                    (
                                        lambda fields:
                                            (
                                                lambda pres:
                                                    (
                                                        cons(None, ("Module error: invalid struct fields in " + sname))
                                                        if ((head(pres) is None) or (not (al_at(tail(pres), 3) is None)))
                                                        else (
                                                            lambda d0:
                                                                xal_let_ok(
                                                                    (dr(xal_mod_add_struct_defs(sname, fields, d0)))(),
                                                                    xal_mod_scan_body(tail(body), mname, body_tmap, exps, dr, map_put(typmap, sname, xal_tmap_entry_from_params(al_at(hdr, 1))), adtset, imps)
                                                                )
                                                        )(map_put(map_put(map_put(defmap, (sname + "-p"), True), ("make-" + sname), True), sname, True))
                                                    )
                                            )(xal_parse_param_list(fields))
                                    )(xal_defstruct_raw_fields_with(tail(tail(f)), body_tmap, tparams))
                            )(al_at(hdr, 2))
                        )
            elif al_equal(hn, "data"):
                if (not (al_truthy(xal_proper_list_p(f)) and pairp(tail(f)))):
                    return cons(None, ("Module error: invalid data type in module " + mname))
                else:
                    hdr = xal_parse_type_header(head(tail(f)))
                    if (hdr is None):
                        return cons(None, ("Module error: invalid data header in module " + mname))
                    else:
                        return xal_let_ok(
                            (tname(xal_mod_check_no_slash_sym(al_at(hdr, 0), ("data type in module " + mname))))(),
                            (
                                lambda d0:
                                    xal_let_ok(
                                        (vr(xal_mod_add_data_vars(tname, tail(tail(f)), d0, adtset, mname)))(),
                                        xal_mod_scan_body(tail(body), mname, body_tmap, exps, head(vr), map_put(typmap, tname, xal_tmap_entry_from_params(al_at(hdr, 1))), tail(vr), imps)
                                    )
                            )(map_put(map_put(defmap, (tname + "-p"), True), tname, True))
                        )
            else:
                return xal_mod_scan_body(tail(body), mname, body_tmap, exps, defmap, typmap, adtset, imps)
        else:
            return xal_mod_scan_body(tail(body), mname, body_tmap, exps, defmap, typmap, adtset, imps)

# Collects each module-scoped trait's method names, so exporting the trait exports its methods too (a trait
# is useless to an importer without them, and the compiler exports them with it).
def xal_mod_trait_methods_map(body, acc):
    if (not pairp(body)):
        return acc
    else:
        f = head(body)
        if (pairp(f) and
            al_truthy(xal_proper_list_p(f)) and
            symbolp(head(f)) and
            (not (head(f) is None)) and
            al_equal(string_downcase(str(head(f))), "trait") and
            pairp(tail(f)) and
            pairp(head(tail(f))) and
            symbolp(head(head(tail(f))))):
            return xal_mod_trait_methods_map(tail(body), map_put(acc, string_downcase(str(head(head(tail(f))))), xal_mod_trait_method_names(tail(tail(f)), None)))
        else:
            return xal_mod_trait_methods_map(tail(body), acc)

# Member names declared by one trait body: bodyless specs, default `def` methods and, as in the compiler's
# module pass, associated types, so exporting a trait exports its `m/Elem` with it.
def xal_mod_trait_method_names(xs, acc):
    if (not pairp(xs)):
        return reverse(acc)
    elif al_truthy(xal_mod_super_kw_p(head(xs))):
        if pairp(tail(xs)):
            return xal_mod_trait_method_names(tail(tail(xs)), acc)
        else:
            return reverse(acc)
    elif (pairp(head(xs)) and
        al_truthy(xal_proper_list_p(head(xs))) and
        pairp(tail(head(xs))) and
        symbolp(head(head(xs))) and
        (not (head(head(xs)) is None))):
        m = head(xs)
        h = string_downcase(str(head(m)))
        nm = ((head(head(tail(m))) if pairp(head(tail(m))) else head(tail(m))) if (al_equal(h, "def") or al_equal(h, "defun")) else (head(tail(m)) if al_equal(h, ":type") else head(m)))
        return xal_mod_trait_method_names(tail(xs), (cons(string_downcase(str(nm)), acc) if (symbolp(nm) and (not (nm is None))) else acc))
    else:
        return xal_mod_trait_method_names(tail(xs), acc)

# Adds the method names of every exported trait to a module's export map.
def xal_mod_add_trait_exports(keys, tmeths, exps):
    if (keys is None):
        return exps
    else:
        return xal_mod_add_trait_exports(tail(keys), tmeths, (xal_mod_str_list_to_map(tmeths.get(head(keys)), exps) if (head(keys) in tmeths) else exps))

# Verifies that every symbol listed in a module's `(export ...)` clauses is actually defined in that module.
def xal_mod_verify_exports(exps, defmap, mname, acc):
    if (exps is None):
        return cons(True, acc)
    else:
        e = head(exps)
        if (not (e in defmap)):
            return cons(None, ("Module error: exported symbol " + e + " is not defined in module " + mname))
        else:
            return xal_mod_verify_exports(tail(exps), defmap, mname, map_put(acc, e, True))

# Module record in modmap: (vec expmap defmap typmap adtset imps)
def xal_mod_collect_loop(forms, top_sym_tmap, modmap, mod_order, topdefs, toptypes, topadt):
    if (forms is None):
        return cons(True, [modmap, reverse(mod_order), topdefs, toptypes, topadt])
    else:
        f = head(forms)
        if (pairp(f) and symbolp(head(f)) and (not (head(f) is None))):
            hn = string_downcase(str(head(f)))
            if al_equal(hn, "module"):
                if ((not al_truthy(xal_proper_list_p(f))) or
                    (not pairp(tail(f))) or
                    (not symbolp(head(tail(f)))) or
                    (head(tail(f)) is None) or
                    al_eq(head(tail(f)), True)):
                    return cons(None, "Module error: expected (module name ...)")
                else:
                    mname = string_downcase(str(head(tail(f))))
                    if (not al_truthy(xal_mod_valid_name_p(mname))):
                        return cons(None, ("Module error: invalid module name " + str(head(tail(f)))))
                    elif (mname in modmap):
                        return cons(None, ("Module error: duplicate module " + mname))
                    else:
                        body = tail(tail(f))
                        body_tmap = xal_mod_collect_body_tnames(body, top_sym_tmap)
                        return xal_let_ok(
                            (sc(xal_mod_scan_body(body, mname, body_tmap, None, {}, {}, {}, None)))(),
                            (
                                lambda exps:
                                    (
                                        lambda defmap:
                                            (
                                                lambda typmap:
                                                    (
                                                        lambda adtset:
                                                            (
                                                                lambda imps:
                                                                    xal_let_ok(
                                                                        (vr0(xal_mod_verify_exports(exps, defmap, mname, {})))(),
                                                                        (
                                                                            lambda tmeths:
                                                                                (
                                                                                    lambda vr:
                                                                                        (
                                                                                            lambda mrec:
                                                                                                xal_mod_collect_loop(tail(forms), top_sym_tmap, map_put(modmap, mname, mrec), cons(mname, mod_order), topdefs, toptypes, topadt)
                                                                                        )([vr, defmap, typmap, adtset, imps])
                                                                                )(xal_mod_add_trait_exports(map_keys(vr0), tmeths, vr0))
                                                                        )(xal_mod_trait_methods_map(body, {}))
                                                                    )
                                                            )(al_at(sc, 4))
                                                    )(al_at(sc, 3))
                                            )(al_at(sc, 2))
                                    )(al_at(sc, 1))
                            )(al_at(sc, 0))
                        )
            elif (al_equal(hn, "def") or
                al_equal(hn, "def-") or
                al_equal(hn, "defun") or
                al_equal(hn, "defun-local")):
                if (not (al_truthy(xal_proper_list_p(f)) and (xal_proper_list_len(f) >= 2))):
                    return xal_mod_collect_loop(tail(forms), top_sym_tmap, modmap, mod_order, topdefs, toptypes, topadt)
                elif (al_truthy(xal_mod_where_def_p(f)) or al_truthy(xal_mod_constrained_def_p(f))):
                    return xal_let_ok(
                        (nr(xal_mod_check_no_slash_sym(head(head(tail(f))), hn)))(),
                        xal_mod_collect_loop(tail(forms), top_sym_tmap, modmap, mod_order, map_put(topdefs, nr, True), toptypes, topadt)
                    )
                else:
                    return xal_let_ok(
                        hr(xal_parse_defun_header_checked(head(tail(f))))(nr(xal_mod_check_no_slash_sym(al_at(hr, 0), hn))),
                        xal_mod_collect_loop(tail(forms), top_sym_tmap, modmap, mod_order, map_put(topdefs, nr, True), toptypes, topadt)
                    )
            elif al_equal(hn, "defvar"):
                if (not (al_truthy(xal_proper_list_p(f)) and (xal_proper_list_len(f) >= 2))):
                    return xal_mod_collect_loop(tail(forms), top_sym_tmap, modmap, mod_order, topdefs, toptypes, topadt)
                else:
                    return xal_let_ok(
                        (nr(xal_mod_check_no_slash_sym(head(tail(f)), hn)))(),
                        xal_mod_collect_loop(tail(forms), top_sym_tmap, modmap, mod_order, map_put(topdefs, nr, True), toptypes, topadt)
                    )
            elif al_equal(hn, "type"):
                if (not (al_truthy(xal_proper_list_p(f)) and al_num_eq(xal_proper_list_len(f), 3))):
                    return cons(None, "Type error: malformed type alias")
                else:
                    return xal_let_ok(
                        hr(xal_parse_type_alias_header_checked(head(tail(f))))(aname(xal_mod_check_no_slash_sym(al_at(hr, 0), "type alias"))),
                        xal_mod_collect_loop(tail(forms), top_sym_tmap, modmap, mod_order, topdefs, map_put(toptypes, aname, xal_tmap_entry_from_params(al_at(hr, 1))), topadt)
                    )
            elif (al_equal(hn, "struct") or al_equal(hn, "defstruct")):
                if (not (al_truthy(xal_proper_list_p(f)) and pairp(tail(f)))):
                    return xal_mod_collect_loop(tail(forms), top_sym_tmap, modmap, mod_order, topdefs, toptypes, topadt)
                else:
                    hdr = xal_parse_type_header(head(tail(f)))
                    if (hdr is None):
                        return xal_mod_collect_loop(tail(forms), top_sym_tmap, modmap, mod_order, topdefs, toptypes, topadt)
                    else:
                        return xal_let_ok(
                            (sr(xal_mod_check_no_slash_sym(al_at(hdr, 0), "struct")))(),
                            xal_mod_collect_loop(tail(forms), top_sym_tmap, modmap, mod_order, topdefs, map_put(toptypes, sr, xal_tmap_entry_from_params(al_at(hdr, 1))), topadt)
                        )
            elif al_equal(hn, "data"):
                if (not (al_truthy(xal_proper_list_p(f)) and pairp(tail(f)))):
                    return xal_mod_collect_loop(tail(forms), top_sym_tmap, modmap, mod_order, topdefs, toptypes, topadt)
                else:
                    hdr = xal_parse_type_header(head(tail(f)))
                    if (hdr is None):
                        return xal_mod_collect_loop(tail(forms), top_sym_tmap, modmap, mod_order, topdefs, toptypes, topadt)
                    else:
                        return xal_let_ok(
                            (tr(xal_mod_check_no_slash_sym(al_at(hdr, 0), "data")))(vr(xal_mod_add_data_vars(tr, tail(tail(f)), topdefs, topadt, ""))),
                            xal_mod_collect_loop(tail(forms), top_sym_tmap, modmap, mod_order, head(vr), map_put(toptypes, tr, xal_tmap_entry_from_params(al_at(hdr, 1))), tail(vr))
                        )
            else:
                return xal_mod_collect_loop(tail(forms), top_sym_tmap, modmap, mod_order, topdefs, toptypes, topadt)
        else:
            return xal_mod_collect_loop(tail(forms), top_sym_tmap, modmap, mod_order, topdefs, toptypes, topadt)

# Formats a circular module import path (`a -> b -> a`) from the DFS active stack for error reporting.
def xal_mod_fmt_cycle_loop(active, target, acc):
    if (active is None):
        return xal_join(cons(target, acc), " -> ")
    else:
        m = head(active)
        if al_equal(m, target):
            return xal_join(cons(m, acc), " -> ")
        else:
            return xal_mod_fmt_cycle_loop(tail(active), target, cons(m, acc))

# Pushes known imported module names onto the cycle-detection DFS stack.
def xal_mod_push_cycle_deps(imps, modmap, stk):
    if (imps is None):
        return stk
    else:
        imp = head(imps)
        if (imp in modmap):
            return xal_mod_push_cycle_deps(tail(imps), modmap, cons(cons(sym("visit"), imp), stk))
        else:
            return xal_mod_push_cycle_deps(tail(imps), modmap, stk)

# Tail-recursive 3-color DFS over module imports that fails closed on circular module dependencies.
def xal_mod_cycle_dfs_loop(stk, visiting, active, visited, modmap):
    if (stk is None):
        return cons(True, None)
    else:
        fr = head(stk)
        rem = tail(stk)
        tag = head(fr)
        mname = tail(fr)
        if al_eq(tag, sym("finish")):
            return xal_mod_cycle_dfs_loop(rem, map_del(visiting, mname), tail(active), map_put(visited, mname, True), modmap)
        elif (mname in visited):
            return xal_mod_cycle_dfs_loop(rem, visiting, active, visited, modmap)
        elif (mname in visiting):
            return cons(
                None,
                ("Module error: circular import detected: " + xal_mod_fmt_cycle_loop(active, mname, [mname]))
            )
        else:
            imps = al_at(modmap.get(mname), 4)
            st1 = cons(cons(sym("finish"), mname), rem)
            st2 = xal_mod_push_cycle_deps(reverse(imps), modmap, st1)
            return xal_mod_cycle_dfs_loop(st2, map_put(visiting, mname, True), cons(mname, active), visited, modmap)

# Builds the initial DFS worklist of `(visit . mod-name)` frames in module declaration order.
def xal_mod_init_cycle_stk(mod_order, acc):
    if (mod_order is None):
        return reverse(acc)
    else:
        return xal_mod_init_cycle_stk(tail(mod_order), cons(cons(sym("visit"), head(mod_order)), acc))

# Checks the entire module dependency graph for circular imports before flattening.
def xal_mod_check_cycles(mod_order, modmap):
    return xal_mod_cycle_dfs_loop(xal_mod_init_cycle_stk(mod_order, None), {}, None, {}, modmap)

# Validates every symbol in an `(import mod :only (...))` list against the target module's export map.
def xal_mod_parse_only_list(syms, tname, expmap, onlyset):
    if (syms is None):
        return cons(True, onlyset)
    else:
        return xal_let_ok(
            (s(xal_mod_check_no_slash_sym(head(syms), (":only import of " + tname))))(),
            (
                cons(None, ("Module error: symbol " + s + " is not exported by module " + tname))
                if (not (s in expmap))
                else xal_mod_parse_only_list(tail(syms), tname, expmap, map_put(onlyset, s, True))
            )
        )

# Parses `:as` alias and `:only` filter options on an `(import ...)` declaration, rejecting duplicates/unknowns.
def xal_mod_parse_imp_opts(opts, tname, expmap, alias, onlyset, hasonly):
    if (opts is None):
        return cons(True, [alias, onlyset, hasonly])
    else:
        kw = head(opts)
        if (not symbolp(kw)):
            return cons(None, ("Module error: invalid import option in import of " + tname))
        else:
            ks = string_downcase(str(kw))
            if al_equal(ks, ":as"):
                if (not (alias is None)):
                    return cons(None, ("Module error: duplicate :as option in import of " + tname))
                elif ((not pairp(tail(opts))) or
                    (not symbolp(head(tail(opts)))) or
                    (head(tail(opts)) is None) or
                    al_eq(head(tail(opts)), True)):
                    return cons(None, ("Module error: invalid :as option in import of " + tname))
                else:
                    al = string_downcase(str(head(tail(opts))))
                    if (not al_truthy(xal_mod_valid_seg_p(al))):
                        return cons(None, ("Module error: invalid import alias " + str(head(tail(opts)))))
                    else:
                        return xal_mod_parse_imp_opts(tail(tail(opts)), tname, expmap, al, onlyset, hasonly)
            elif al_equal(ks, ":only"):
                if (al_truthy(hasonly) or
                    (not pairp(tail(opts))) or
                    (not al_truthy(xal_proper_list_p(head(tail(opts)))))):
                    return cons(None, ("Module error: invalid :only option in import of " + tname))
                else:
                    return xal_let_ok(
                        (xal_mod_parse_only_list(head(tail(opts)), tname, expmap, {}))(),
                        xal_mod_parse_imp_opts(tail(tail(opts)), tname, expmap, alias, or_, True)
                    )
            else:
                return cons(None, ("Module error: unknown import option " + ks))

# Binds unqualified imported names in scope while rejecting conflicts with local defs or other imports.
def xal_mod_bind_unqual_keys(keys, tname, curmod, localdefs, unqual):
    if (keys is None):
        return cons(True, unqual)
    else:
        k = head(keys)
        if ((not (curmod is None)) and (k in localdefs)):
            return cons(
                None,
                ("Module error: ambiguous import of " + k + " conflicts with local definition in " + curmod)
            )
        else:
            prev = unqual.get(k)
            nq = (tname + "/" + k)
            if ((not (prev is None)) and (not al_equal(tail(prev), nq))):
                return cons(
                    None,
                    ("Module error: ambiguous unqualified import of " + k + " from " + head(prev) + " and " + tname)
                )
            else:
                return xal_mod_bind_unqual_keys(tail(keys), tname, curmod, localdefs, map_put(unqual, k, cons(tname, nq)))

# Validates an `(import ...)` form (self-import, unknown module, alias clash) and updates unqualified/alias maps.
def xal_mod_process_import(impform, curmod, localdefs, unqual, aliases, modmap):
    if ((not al_truthy(xal_proper_list_p(impform))) or
        (not pairp(tail(impform))) or
        (not symbolp(head(tail(impform)))) or
        (head(tail(impform)) is None) or
        al_eq(head(tail(impform)), True)):
        return cons(None, "Module error: invalid import declaration")
    else:
        tname = string_downcase(str(head(tail(impform))))
        if (not al_truthy(xal_mod_valid_name_p(tname))):
            return cons(None, ("Module error: invalid module name " + str(head(tail(impform)))))
        elif ((not (curmod is None)) and al_equal(tname, curmod)):
            return cons(None, ("Module error: module cannot import itself: " + curmod))
        elif (not (tname in modmap)):
            return cons(None, ("Module error: unknown module " + tname))
        else:
            mrec = modmap.get(tname)
            expmap = al_at(mrec, 0)
            return xal_let_ok(
                (op(xal_mod_parse_imp_opts(tail(tail(impform)), tname, expmap, None, {}, None)))(),
                (
                    lambda alias:
                        (
                            lambda onlyset:
                                (
                                    lambda hasonly:
                                        (
                                            lambda allowed:
                                                (
                                                    lambda qallowed:
                                                        (
                                                            lambda apfx:
                                                                (
                                                                    lambda aprev:
                                                                        (
                                                                            cons(None, ("Module error: duplicate import alias " + apfx))
                                                                            if ((not (aprev is None)) and (not al_equal(al_at(aprev, 0), tname)))
                                                                            else (
                                                                                lambda naliases:
                                                                                    (
                                                                                        xal_let_ok(
                                                                                            (ur(xal_mod_bind_unqual_keys(map_keys(allowed), tname, curmod, localdefs, unqual)))(),
                                                                                            cons(True, cons(ur, naliases))
                                                                                        )
                                                                                        if (alias is None)
                                                                                        else cons(True, cons(unqual, naliases))
                                                                                    )
                                                                            )(map_put(aliases, apfx, [tname, qallowed, expmap]))
                                                                        )
                                                                )(aliases.get(apfx))
                                                        )((tname if (alias is None) else alias))
                                                )((expmap if (alias is None) else allowed))
                                        )((onlyset if al_truthy(hasonly) else expmap))
                                )(al_at(op, 2))
                        )(al_at(op, 1))
                )(al_at(op, 0))
            )

# env = (vec curmod defmap typmap adtset unqual aliases modmap tpset toptypes)
# Returns the generic arity of an exported type in a target module, or nil if absent or unexported.
def xal_mod_type_arity_in_mod(tmod, nm, modmap):
    if (not (tmod in modmap)):
        return None
    else:
        mrec = modmap.get(tmod)
        expmap = al_at(mrec, 0)
        typmap = al_at(mrec, 2)
        if ((nm in expmap) and (nm in typmap)):
            return typmap.get(nm)
        else:
            return None

# Tests whether a name is an exported `struct` or `data` type of a given module.
def xal_mod_is_exported_type_p(tmod, nm, modmap):
    return al_bool((not (xal_mod_type_arity_in_mod(tmod, nm, modmap) is None)))

# Tests whether a symbol name is recorded as a nullary ADT constructor in an `adtset` map.
def xal_mod_is_nullary_adt_p(nm, adtset):
    return (
        al_bool((not (adtset is None))) and
        (al_bool((nm in adtset)) and al_eq(adtset.get(nm), sym("nullary")))
    )

# Checks whether an unqualified match-pattern symbol resolves to a local or imported nullary ADT constructor.
def xal_mod_is_adt_ctor_p(nm, unqual, env):
    curmod = al_at(env, 0)
    adtset = al_at(env, 3)
    modmap = al_at(env, 6)
    if ((not (curmod is None)) and al_truthy(xal_mod_is_nullary_adt_p(nm, adtset))):
        return True
    elif ((unqual is None) or (not (nm in unqual))):
        return None
    else:
        tmod = head(unqual.get(nm))
        if (not (tmod in modmap)):
            return None
        else:
            mrec = modmap.get(tmod)
            return (xal_mod_is_nullary_adt_p(nm, al_at(mrec, 3)) if (nm in al_at(mrec, 0)) else None)

# Rewrites a value or type symbol to its canonical `mod/name` form, enforcing export/import visibility rules.
def xal_mod_rw_sym(s, lex, istype, env):
    if ((not symbolp(s)) or (s is None) or al_eq(s, True)):
        return cons(True, s)
    else:
        nm = string_downcase(str(s))
        if (al_equal(nm, "/") or al_equal(nm, "fx/") or al_equal(nm, "f64/")):
            return cons(True, s)
        elif ((not (lex is None)) and (nm in lex)):
            return cons(True, s)
        else:
            curmod = al_at(env, 0)
            defmap = al_at(env, 1)
            typmap = al_at(env, 2)
            unqual = al_at(env, 4)
            aliases = al_at(env, 5)
            modmap = al_at(env, 6)
            sl = xal_last_slash_loop(nm, 0, -1)
            if (sl >= 0):
                pfx = al_sub(nm, 0, sl)
                mem = al_sub(nm, al_wrap((sl + 1)), al_len(nm))
                if (al_num_eq(al_len(pfx), 0) or al_num_eq(al_len(mem), 0)):
                    return cons(None, ("Module error: invalid qualified symbol " + nm))
                elif (not (pfx in aliases)):
                    if (not (pfx in modmap)):
                        return cons(None, ("Module error: undefined alias " + pfx + " in " + nm))
                    else:
                        expmap = al_at(modmap.get(pfx), 0)
                        if (not (mem in expmap)):
                            return cons(None, ("Module error: symbol " + mem + " is not exported by module " + pfx))
                        else:
                            return cons(None, ("Module error: module " + pfx + " is not imported for " + nm))
                else:
                    arec = aliases.get(pfx)
                    tm = al_at(arec, 0)
                    imp_allowed = al_at(arec, 1)
                    exp_allowed = al_at(arec, 2)
                    if (not (mem in exp_allowed)):
                        return cons(None, ("Module error: symbol " + mem + " is not exported by module " + tm))
                    elif (not (mem in imp_allowed)):
                        return cons(None, ("Module error: symbol " + mem + " is not imported from module " + tm))
                    else:
                        return cons(True, string_to_symbol((tm + "/" + mem)))
            elif al_truthy(istype):
                if ((not (curmod is None)) and (not (typmap is None)) and (nm in typmap)):
                    return cons(True, string_to_symbol((curmod + "/" + nm)))
                elif ((not (unqual is None)) and (nm in unqual)):
                    uhit = unqual.get(nm)
                    if al_truthy(xal_mod_is_exported_type_p(head(uhit), nm, modmap)):
                        return cons(True, string_to_symbol(tail(uhit)))
                    else:
                        return cons(True, s)
                else:
                    return cons(True, s)
            elif ((not (curmod is None)) and (not (defmap is None)) and (nm in defmap)):
                return cons(True, string_to_symbol((curmod + "/" + nm)))
            elif ((not (unqual is None)) and (nm in unqual)):
                return cons(True, string_to_symbol(tail(unqual.get(nm))))
            else:
                return cons(True, s)

# Adds unqualified imported exported types and their generic arities to the active type-arity map.
def xal_mod_collect_typs_unqual(ks, unqual, modmap, acc):
    if (ks is None):
        return acc
    else:
        k = head(ks)
        tmod = head(unqual.get(k))
        ar = xal_mod_type_arity_in_mod(tmod, k, modmap)
        return xal_mod_collect_typs_unqual(tail(ks), unqual, modmap, (acc if (ar is None) else map_put(acc, k, ar)))

# Combines top-level types, current-module types, and unqualified imported types into a unified type-arity map.
def xal_mod_all_types_env(env):
    typmap = al_at(env, 2)
    unqual = al_at(env, 4)
    modmap = al_at(env, 6)
    toptypes = al_at(env, 8)
    base0 = ({} if (toptypes is None) else toptypes)
    base1 = (base0 if (typmap is None) else xal_mod_merge_maps(base0, map_keys(typmap), typmap))
    return xal_mod_collect_typs_unqual((None if (unqual is None) else map_keys(unqual)), unqual, modmap, base1)

# Converts a string-keyed type-arity map into a symbol-keyed map for `xal-defstruct-raw-fields-with`.
def xal_mod_to_sym_tmap(keys, m, acc):
    if (keys is None):
        return acc
    else:
        k = head(keys)
        return xal_mod_to_sym_tmap(tail(keys), m, map_put(acc, string_to_symbol(k), m.get(k)))

# Resolves the generic arity of a local, unqualified-imported, top-level, or alias-qualified type symbol.
def xal_mod_type_arity_sym(t0, env):
    if ((not symbolp(t0)) or (t0 is None) or al_eq(t0, True)):
        return None
    else:
        nm = string_downcase(str(t0))
        sl = xal_last_slash_loop(nm, 0, -1)
        modmap = al_at(env, 6)
        if (sl >= 0):
            pfx = al_sub(nm, 0, sl)
            mem = al_sub(nm, al_wrap((sl + 1)), al_len(nm))
            aliases = al_at(env, 5)
            if ((al_len(pfx) > 0) and (al_len(mem) > 0) and (not (aliases is None)) and (pfx in aliases)):
                arec = aliases.get(pfx)
                tm = al_at(arec, 0)
                if (mem in al_at(arec, 1)):
                    return xal_mod_type_arity_in_mod(tm, mem, modmap)
                else:
                    return None
            else:
                return None
        else:
            tpset = al_at(env, 7)
            typmap = al_at(env, 2)
            unqual = al_at(env, 4)
            toptypes = al_at(env, 8)
            if ((not (tpset is None)) and (nm in tpset)):
                return 0
            elif ((not (typmap is None)) and (nm in typmap)):
                return typmap.get(nm)
            elif ((not (unqual is None)) and (nm in unqual)):
                return xal_mod_type_arity_in_mod(head(unqual.get(nm)), nm, modmap)
            elif ((not (toptypes is None)) and (nm in toptypes)):
                return toptypes.get(nm)
            else:
                return None

# Validates a list of type arguments against the module flattener's visibility environment.
def xal_mod_type_expr_list_p(xs, env, allow_bang):
    if (xs is None):
        return True
    elif (pairp(xs) and al_truthy(xal_mod_type_expr_p_with(head(xs), env, allow_bang, True))):
        return xal_mod_type_expr_list_p(tail(xs), env, allow_bang)
    else:
        return None

# Validates union `(or T1 T2 ...)` members in module-flattening visibility: forbids `!unique` and all-nil unions.
def xal_mod_or_member_list_p(xs, env, has_non_nil):
    if (xs is None):
        return has_non_nil
    elif (not pairp(xs)):
        return None
    elif (head(xs) is None):
        return xal_mod_or_member_list_p(tail(xs), env, has_non_nil)
    elif al_truthy(xal_mod_type_expr_p_with(head(xs), env, None, True)):
        return xal_mod_or_member_list_p(tail(xs), env, True)
    else:
        return None

# Validates positional type and effect arguments in module-flattening visibility against a declaration's param-kind list.
# local
def xal_mod_check_type_app_args_p(args, kinds, env):
    if ((args is None) and (kinds is None)):
        return True
    elif ((args is None) or (kinds is None) or (not pairp(args)) or (not pairp(kinds))):
        return None
    elif al_eq(head(kinds), sym("eff")):
        if al_truthy(xal_fn_eff_spec_shape_p(head(args))):
            return xal_mod_check_type_app_args_p(tail(args), tail(kinds), env)
        else:
            return None
    elif al_truthy(xal_mod_type_expr_p_with(head(args), env, None, True)):
        return xal_mod_check_type_app_args_p(tail(args), tail(kinds), env)
    else:
        return None

# Recognizes built-in and module-visible user type expressions while enforcing `!` and type-arg placement rules.
def xal_mod_type_expr_p_with(expr, env, allow_bang, in_arg):
    if (expr is None):
        return al_bool((in_arg is None))
    elif symbolp(expr):
        if (al_eq(expr, True) or al_eq(expr, sym("_"))):
            return al_bool((in_arg is None))
        elif al_truthy(xal_sym_bang_p(expr)):
            return (xal_known_type_sym_p(expr) if al_truthy(allow_bang) else None)
        else:
            ar = xal_mod_type_arity_sym(expr, env)
            return al_or(xal_known_type_sym_p(expr), lambda: xal_tmap_entry_is_zero_p(ar))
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
        if al_truthy(has_bang):
            return (
                ((xal_mod_type_expr_p_with(head(args), env, None, True) if al_num_eq(n, 1) else ((
                    xal_t21c_len_slot_k_p(head(tail(args)))
                    if al_truthy(xal_mod_type_expr_p_with(head(args), env, None, True))
                    else None
                ) if al_num_eq(n, 2) else None)) if al_equal(s, "vec") else ((xal_t21c_len_slot_k_p(head(args)) if al_num_eq(n, 1) else None) if al_truthy(xal_packed_vec_base_p(s)) else ((xal_mod_type_expr_list_p(args, env, None) if al_num_eq(n, 2) else None) if al_equal(s, "map") else None)))
                if al_truthy(allow_bang)
                else None
            )
        elif al_equal(s, "vec"):
            if al_num_eq(n, 1):
                return xal_mod_type_expr_p_with(head(args), env, None, True)
            elif al_num_eq(n, 2):
                return (
                    xal_t21c_len_slot_k_p(head(tail(args)))
                    if al_truthy(xal_mod_type_expr_p_with(head(args), env, None, True))
                    else None
                )
            else:
                return None
        elif al_truthy(xal_packed_vec_base_p(s)):
            return (xal_t21c_len_slot_k_p(head(args)) if al_num_eq(n, 1) else None)
        elif (al_equal(s, "list") or
            al_equal(s, "pvec") or
            al_equal(s, "?") or
            al_equal(s, "future") or
            al_equal(s, "pid")):
            return (xal_mod_type_expr_p_with(head(args), env, None, True) if al_num_eq(n, 1) else None)
        elif al_equal(s, "or"):
            return (xal_mod_or_member_list_p(args, env, None) if (n >= 2) else None)
        elif (al_equal(s, "map") or al_equal(s, "pair")):
            return (xal_mod_type_expr_list_p(args, env, None) if al_num_eq(n, 2) else None)
        elif al_equal(s, "tuple"):
            return (xal_mod_type_expr_list_p(args, env, None) if (n >= 1) else None)
        elif al_equal(s, "values"):
            return (
                (xal_mod_type_expr_list_p(args, env, None) if (n >= 1) else None)
                if (in_arg is None)
                else None
            )
        elif al_equal(s, "struct"):
            return (
                (
                    (
                        (
                            (
                                xal_tmap_entry_is_zero_p(xal_mod_type_arity_sym(head(args), env))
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
                            (True if al_num_eq(n, 2) else xal_fn_eff_spec_shape_p(nth(2, args)))
                            if al_truthy(xal_mod_type_expr_p_with(head(tail(args)), env, None, True))
                            else None
                        )
                        if al_truthy(xal_mod_type_expr_list_p(head(args), env, None))
                        else None
                    )
                    if al_truthy(xal_proper_list_p(head(args)))
                    else None
                )
                if (al_num_eq(n, 2) or al_num_eq(n, 3))
                else None
            )
        else:
            ar = xal_mod_type_arity_sym(hd, env)
            return (
                (
                    xal_mod_check_type_app_args_p(args, ar, env)
                    if al_num_eq(n, xal_proper_list_len(ar))
                    else None
                )
                if pairp(ar)
                else None
            )
    else:
        return None

# Tail-recursive type rewriter: returns (cons t new-type) or (cons nil err)
# CPS helper initiating tail-recursive rewriting over a list of type-expression components.
def xal_mod_rw_type_list(xs, tpset, env, kstk):
    if (xs is None):
        return xal_mod_rw_type_cont(cons(True, None), tpset, env, kstk)
    else:
        return xal_mod_rw_type_eval(head(xs), tpset, env, cons([None, tail(xs)], kstk))

# CPS evaluator rewriting type symbols in a type expression while leaving `!`-prefixed linear types intact.
def xal_mod_rw_type_eval(texpr, tpset, env, kstk):
    if symbolp(texpr):
        if ((texpr is None) or al_eq(texpr, True)):
            return xal_mod_rw_type_cont(cons(True, texpr), tpset, env, kstk)
        else:
            s = str(texpr)
            if (((al_len(s) > 0) and al_num_eq(al_at(s, 0), 33)) or
                al_equal(string_downcase(s), "dyn") or
                al_equal(s, "=")):
                return xal_mod_rw_type_cont(cons(True, texpr), tpset, env, kstk)
            else:
                return xal_mod_rw_type_cont(xal_mod_rw_sym(texpr, tpset, True, env), tpset, env, kstk)
    elif al_truthy(xal_t21_dyn_type_p(texpr)):
        return xal_mod_rw_type_cont(xal_t21_rw_dyn_type(texpr, tpset, env), tpset, env, kstk)
    elif (pairp(texpr) and al_truthy(xal_proper_list_p(texpr))):
        return xal_mod_rw_type_list(texpr, tpset, env, kstk)
    else:
        return xal_mod_rw_type_cont(cons(True, texpr), tpset, env, kstk)

# CPS continuation reconstructing rewritten compound type lists without recursion depth limits.
def xal_mod_rw_type_cont(res, tpset, env, kstk):
    if (head(res) is None):
        return res
    elif (kstk is None):
        return res
    else:
        fr = head(kstk)
        rem = tail(kstk)
        ndone = cons(tail(res), al_at(fr, 0))
        todo = al_at(fr, 1)
        if (todo is None):
            return xal_mod_rw_type_cont(cons(True, reverse(ndone)), tpset, env, rem)
        else:
            return xal_mod_rw_type_eval(head(todo), tpset, env, cons([ndone, tail(todo)], rem))

# Rewrites all module-local and imported type names inside a type expression into qualified `mod/type` symbols.
def xal_mod_rw_type(texpr, tpset, env):
    eff_tp = (al_at(env, 7) if (tpset is None) else tpset)
    return xal_mod_rw_type_eval(texpr, eff_tp, env, None)

# Tail-recursive match-pattern rewriter: returns (cons t (cons new-pat pvars)) or (cons nil err)
def xal_mod_pat_eval(pat, headp, env, pvars, kstk):
    if ((pat is None) or al_eq(pat, True) or numberp(pat) or stringp(pat)):
        return xal_mod_pat_cont(cons(True, pat), pvars, env, kstk)
    elif symbolp(pat):
        sn = string_downcase(str(pat))
        if al_equal(sn, "_"):
            return xal_mod_pat_cont(cons(True, pat), pvars, env, kstk)
        elif al_truthy(headp):
            return xal_mod_pat_cont(xal_mod_rw_sym(pat, None, None, env), pvars, env, kstk)
        elif ((xal_last_slash_loop(sn, 0, -1) >= 0) or
            al_truthy(xal_mod_is_adt_ctor_p(sn, al_at(env, 4), env))):
            return xal_mod_pat_cont(xal_mod_rw_sym(pat, None, None, env), pvars, env, kstk)
        else:
            return xal_mod_pat_cont(cons(True, pat), map_put(pvars, sn, True), env, kstk)
    elif ((not pairp(pat)) or (not al_truthy(xal_proper_list_p(pat)))):
        return xal_mod_pat_cont(cons(True, pat), pvars, env, kstk)
    else:
        hd = head(pat)
        if ((not symbolp(hd)) or (hd is None) or al_eq(hd, True)):
            return xal_mod_pat_cont(cons(True, pat), pvars, env, kstk)
        else:
            hn = string_downcase(str(hd))
            if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
                return xal_mod_pat_cont(cons(True, pat), pvars, env, kstk)
            else:
                return xal_let_ok(
                    (hdr(
                        (
                            cons(True, hd)
                            if (al_equal(hn, "cons") or al_equal(hn, "vec") or al_equal(hn, "list") or al_equal(hn, "or"))
                            else xal_mod_rw_sym(hd, None, None, env)
                        )
                    ))(),
                    xal_mod_pat_list(tail(pat), env, pvars, cons([0, hdr, None], kstk))
                )

# CPS helper rewriting sub-patterns of a compound `match` pattern while collecting bound pattern vars.
def xal_mod_pat_list(xs, env, pvars, kstk):
    if (xs is None):
        return xal_mod_pat_cont(cons(True, None), pvars, env, kstk)
    else:
        return xal_mod_pat_eval(head(xs), None, env, pvars, cons([1, None, tail(xs)], kstk))

# CPS continuation reassembling rewritten `match` patterns and threading collected pattern variables.
def xal_mod_pat_cont(res, pvars, env, kstk):
    if (head(res) is None):
        return res
    elif (kstk is None):
        return cons(True, cons(tail(res), pvars))
    else:
        fr = head(kstk)
        rem = tail(kstk)
        tag = al_at(fr, 0)
        if al_num_eq(tag, 0):
            return xal_mod_pat_cont(cons(True, cons(al_at(fr, 1), tail(res))), pvars, env, rem)
        else:
            ndone = cons(tail(res), al_at(fr, 1))
            todo = al_at(fr, 2)
            if (todo is None):
                return xal_mod_pat_cont(cons(True, reverse(ndone)), pvars, env, rem)
            else:
                return xal_mod_pat_eval(head(todo), None, env, pvars, cons([1, ndone, tail(todo)], rem))

# Rewrites type annotations on typed `bind`/`mv-let` binders `(x T)` while preserving bare variable symbols.
def xal_mod_rw_mv_binders(bnds, tpset, env, acc):
    if (bnds is None):
        return cons(True, reverse(acc))
    else:
        b = head(bnds)
        if (pairp(b) and
            al_truthy(xal_proper_list_p(b)) and
            al_num_eq(xal_proper_list_len(b), 2) and
            symbolp(head(b))):
            return xal_let_ok(
                (tr(xal_mod_rw_type(head(tail(b)), tpset, env)))(),
                xal_mod_rw_mv_binders(tail(bnds), tpset, env, cons([head(b), tr], acc))
            )
        else:
            return xal_mod_rw_mv_binders(tail(bnds), tpset, env, cons(b, acc))

# Rewrites any type annotation on a `let`/`let*` binding LHS `(x ty)` without qualifying the bound variable name.
def xal_mod_rw_bnd_pair(b, tpset, env):
    if (not pairp(b)):
        return cons(True, b)
    else:
        lhs = head(b)
        if (pairp(lhs) and
            al_truthy(xal_proper_list_p(lhs)) and
            pairp(tail(lhs)) and
            (tail(tail(lhs)) is None)):
            return xal_let_ok((tr(xal_mod_rw_type(head(tail(lhs)), tpset, env)))(), cons(True, [head(lhs), tr]))
        else:
            return cons(True, lhs)

# Extracts the lowercased bound variable name from a bare or typed `let` binding LHS.
def xal_mod_bnd_var_name(lhs):
    s = (head(lhs) if pairp(lhs) else lhs)
    if (symbolp(s) and (not (s is None)) and (not al_eq(s, True))):
        return string_downcase(str(s))
    else:
        return None

# Adds all variable names from a parallel `let` binding list into the lexical-shadowing map.
def xal_mod_add_bnds_lex(bnds, lex):
    if (bnds is None):
        return lex
    else:
        b = head(bnds)
        vn = (xal_mod_bnd_var_name(head(b)) if pairp(b) else None)
        return xal_mod_add_bnds_lex(tail(bnds), (lex if (vn is None) else map_put(lex, vn, True)))

# Rewrites parameter type annotations and refinement predicates in a function or lambda parameter list.
def xal_mod_rw_params_loop(ps, lex, env, acc):
    if (ps is None):
        return cons(True, cons(reverse(acc), lex))
    elif (not pairp(ps)):
        return cons(None, "Module error: malformed parameter list")
    else:
        p = head(ps)
        if symbolp(p):
            return xal_mod_rw_params_loop(tail(ps), lex, env, cons(p, acc))
        elif (pairp(p) and al_truthy(xal_proper_list_p(p)) and al_num_eq(xal_proper_list_len(p), 2)):
            return xal_let_ok(
                (tr(xal_mod_rw_type(head(tail(p)), None, env)))(),
                xal_mod_rw_params_loop(tail(ps), lex, env, cons([head(p), tr], acc))
            )
        elif (pairp(p) and al_truthy(xal_proper_list_p(p)) and al_num_eq(xal_proper_list_len(p), 3)):
            return xal_let_ok(
                (tr(xal_mod_rw_type(head(tail(p)), None, env)))(pr(xal_mod_rw_expr_eval(nth(2, p), lex, env, None))),
                xal_mod_rw_params_loop(tail(ps), lex, env, cons([head(p), tr, pr], acc))
            )
        else:
            return xal_mod_rw_params_loop(tail(ps), lex, env, cons(p, acc))

# Extends lexical scope with parameter names before rewriting their type annotations and refinement clauses.
def xal_mod_rw_params(ps, lex, env):
    nlex = (xal_mod_sym_list_to_str_map(ps, ({} if (lex is None) else lex)) if al_truthy(xal_proper_list_p(ps)) else ({} if (lex is None) else lex))
    return xal_mod_rw_params_loop(ps, nlex, env, None)

# Tail-recursive expression rewriter: returns (cons t new-expr) or (cons nil err)
# CPS helper rewriting a list of expressions under a shared lexical environment.
def xal_mod_rw_expr_list(xs, lex, env, kstk):
    if (xs is None):
        return xal_mod_rw_expr_cont(cons(True, None), lex, env, kstk)
    else:
        return xal_mod_rw_expr_eval(head(xs), lex, env, cons([0, None, tail(xs), lex], kstk))

# CPS helper rewriting each `cond` clause's test and body expressions in sequence.
def xal_mod_rw_cond_step(cls, ndone, lex, env, kstk):
    if (cls is None):
        return xal_mod_rw_expr_cont(cons(True, reverse(ndone)), lex, env, kstk)
    else:
        cl0 = head(cls)
        if (pairp(cl0) and al_truthy(xal_proper_list_p(cl0))):
            return xal_mod_rw_expr_list(cl0, lex, env, cons([5, ndone, tail(cls), lex], kstk))
        else:
            return cons(None, "Module error: malformed cond clause")

# CPS helper rewriting `case` clause bodies while leaving quoted datum key lists untouched.
def xal_mod_rw_case_step(cls, ndone, lex, env, kstk):
    if (cls is None):
        return xal_mod_rw_expr_cont(cons(True, reverse(ndone)), lex, env, kstk)
    else:
        cl0 = head(cls)
        if (pairp(cl0) and al_truthy(xal_proper_list_p(cl0))):
            return xal_mod_rw_expr_list(tail(cl0), lex, env, cons([7, ndone, tail(cls), head(cl0), lex], kstk))
        else:
            return cons(None, "Module error: malformed case clause")

# CPS helper rewriting `match` arm patterns, optional `:when` guards, and bodies under pattern-extended lexical scope.
def xal_mod_rw_match_step(cls, ndone, lex, env, kstk):
    if (cls is None):
        return xal_mod_rw_expr_cont(cons(True, reverse(ndone)), lex, env, kstk)
    else:
        cl0 = head(cls)
        sr = xal_split_match_clause(cl0)
        if (al_at(sr, 0) is None):
            return cons(None, "Module error: malformed match clause")
        else:
            pat = al_at(sr, 1)
            hasg = al_at(sr, 2)
            guard = al_at(sr, 3)
            body = al_at(sr, 4)
            return xal_let_ok(
                (pr(xal_mod_pat_eval(pat, None, env, ({} if (lex is None) else lex), None)))(),
                (
                    lambda npat:
                        (
                            lambda clex:
                                (
                                    xal_mod_rw_expr_eval(guard, clex, env, cons([9, ndone, tail(cls), npat, body, clex, lex], kstk))
                                    if al_truthy(hasg)
                                    else xal_mod_rw_expr_list(body, clex, env, cons([8, ndone, tail(cls), npat, None, None, lex], kstk))
                                )
                        )(tail(pr))
                )(head(pr))
            )

# CPS expression rewriter qualifying module/imported references while respecting lexical shadowing and special forms.
def xal_mod_rw_expr_eval(expr, lex, env, kstk):
    if vecp(expr):
        return xal_mod_rw_expr_cont(cons(True, expr), lex, env, kstk)
    elif (not pairp(expr)):
        if symbolp(expr):
            return xal_mod_rw_expr_cont(xal_mod_rw_sym(expr, lex, None, env), lex, env, kstk)
        else:
            return xal_mod_rw_expr_cont(cons(True, expr), lex, env, kstk)
    elif (not al_truthy(xal_proper_list_p(expr))):
        return xal_mod_rw_expr_cont(cons(True, expr), lex, env, kstk)
    else:
        hd = head(expr)
        args = tail(expr)
        if ((not symbolp(hd)) or (hd is None) or al_eq(hd, True)):
            return xal_mod_rw_expr_list(expr, lex, env, kstk)
        else:
            hn = string_downcase(str(hd))
            if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
                return xal_mod_rw_expr_cont(cons(True, expr), lex, env, kstk)
            elif al_equal(hn, "module"):
                return cons(None, "Module error: module must be at top level")
            elif (al_equal(hn, "let") or al_equal(hn, "par-let") or al_equal(hn, "let*")):
                if ((not pairp(args)) or (not al_truthy(xal_proper_list_p(head(args))))):
                    return xal_mod_rw_expr_cont(cons(True, expr), lex, env, kstk)
                else:
                    bnds = head(args)
                    body = tail(args)
                    if (bnds is None):
                        return xal_mod_rw_expr_list(body, lex, env, cons([1, [hd, None]], kstk))
                    else:
                        b0 = head(bnds)
                        if (not (pairp(b0) and al_truthy(xal_proper_list_p(b0)) and al_num_eq(xal_proper_list_len(b0), 2))):
                            return xal_mod_rw_expr_cont(cons(True, expr), lex, env, kstk)
                        else:
                            return xal_let_ok(
                                (lr(xal_mod_rw_bnd_pair(b0, None, env)))(),
                                xal_mod_rw_expr_eval(head(tail(b0)), lex, env, cons([2, hd, None, tail(bnds), body, lr, lex, al_equal(hn, "let*"), lex], kstk))
                            )
            elif (al_equal(hn, "mv-let") or al_equal(hn, "bind")):
                if ((not pairp(args)) or (not pairp(tail(args))) or (not al_truthy(xal_proper_list_p(head(args))))):
                    return xal_mod_rw_expr_cont(cons(True, expr), lex, env, kstk)
                else:
                    return xal_let_ok(
                        (nbnds(xal_mod_rw_mv_binders(head(args), None, env, None)))(),
                        (
                            lambda nlex:
                                xal_mod_rw_expr_eval(head(tail(args)), lex, env, cons([3, hd, nbnds, tail(tail(args)), nlex], kstk))
                        )(xal_mod_sym_list_to_str_map(nbnds, ({} if (lex is None) else lex)))
                    )
            elif al_equal(hn, "lambda"):
                if (not pairp(args)):
                    return xal_mod_rw_expr_cont(cons(True, expr), lex, env, kstk)
                else:
                    return xal_let_ok(
                        (pr(xal_mod_rw_params(head(args), lex, env)))(),
                        (
                            lambda nparams, nlex, rest:
                                (
                                    xal_let_ok(
                                        (rt(xal_mod_rw_type(head(tail(rest)), None, env)))(),
                                        xal_mod_rw_expr_list(tail(tail(rest)), nlex, env, cons([1, [hd, nparams, head(rest), rt]], kstk))
                                    )
                                    if (pairp(rest) and
                                        al_truthy(xal_arrow_sym_p(head(rest))) and
                                        pairp(tail(rest)) and
                                        pairp(tail(tail(rest))))
                                    else xal_mod_rw_expr_list(rest, nlex, env, cons([1, [hd, nparams]], kstk))
                                )
                        )(head(pr), tail(pr), tail(args))
                    )
            elif al_equal(hn, "case"):
                if (not pairp(args)):
                    return xal_mod_rw_expr_cont(cons(True, expr), lex, env, kstk)
                else:
                    return xal_mod_rw_expr_eval(head(args), lex, env, cons([4, hd, tail(args), lex], kstk))
            elif al_equal(hn, "cond"):
                return xal_mod_rw_cond_step(args, None, lex, env, cons([1, [hd]], kstk))
            elif al_equal(hn, "match"):
                if (not pairp(args)):
                    return xal_mod_rw_expr_cont(cons(True, expr), lex, env, kstk)
                else:
                    return xal_mod_rw_expr_eval(head(args), lex, env, cons([6, hd, tail(args), lex], kstk))
            elif (al_equal(hn, "pack-dyn") and al_num_eq(xal_proper_list_len(args), 2)):
                return xal_let_ok(
                    (sp(xal_t21_rw_dyn_spec(head(args), None, env)))(),
                    xal_mod_rw_expr_list(tail(args), lex, env, cons([1, [hd, sp]], kstk))
                )
            elif (al_equal(hn, "if") or
                al_equal(hn, "and") or
                al_equal(hn, "or") or
                al_equal(hn, "progn") or
                al_equal(hn, "while") or
                al_equal(hn, "with-arena") or
                al_equal(hn, "values") or
                al_equal(hn, "future") or
                al_equal(hn, "->>")):
                return xal_mod_rw_expr_list(args, lex, env, cons([1, [hd]], kstk))
            elif (al_equal(hn, "setq") or al_equal(hn, "defvar")):
                if (not pairp(args)):
                    return xal_mod_rw_expr_cont(cons(True, expr), lex, env, kstk)
                else:
                    return xal_let_ok(
                        (vr(xal_mod_rw_sym(head(args), lex, None, env)))(),
                        xal_mod_rw_expr_list(tail(args), lex, env, cons([1, [hd, vr]], kstk))
                    )
            else:
                return xal_let_ok(
                    (hr(xal_mod_rw_sym(hd, lex, None, env)))(),
                    xal_mod_rw_expr_list(args, lex, env, cons([1, [hr]], kstk))
                )

# CPS continuation machine reassembling rewritten expressions across list, `let`/`let*`, `bind`, `case`, `cond`, and `match` frames.
def xal_mod_rw_expr_cont(res, lex, env, kstk):
    if (head(res) is None):
        return res
    elif (kstk is None):
        return res
    else:
        val = tail(res)
        fr = head(kstk)
        rem = tail(kstk)
        kind = al_at(fr, 0)
        __xar_case_k = kind
        if al_equal(__xar_case_k, 0):
            ndone = cons(val, al_at(fr, 1))
            todo = al_at(fr, 2)
            clex = al_at(fr, 3)
            if (todo is None):
                return xal_mod_rw_expr_cont(cons(True, reverse(ndone)), lex, env, rem)
            else:
                return xal_mod_rw_expr_eval(head(todo), clex, env, cons([0, ndone, tail(todo), clex], rem))
        elif al_equal(__xar_case_k, 1):
            return xal_mod_rw_expr_cont(cons(True, xal_append_fast(al_at(fr, 1), val)), lex, env, rem)
        elif al_equal(__xar_case_k, 2):
            hd = al_at(fr, 1)
            ndone = cons([al_at(fr, 5), val], al_at(fr, 2))
            btodo = al_at(fr, 3)
            body = al_at(fr, 4)
            curlex = al_at(fr, 6)
            isstar = al_at(fr, 7)
            baselex = al_at(fr, 8)
            vn = xal_mod_bnd_var_name(al_at(fr, 5))
            nextlex = (
                map_put(({} if (curlex is None) else curlex), vn, True)
                if (al_truthy(isstar) and (not (vn is None)))
                else curlex
            )
            if (btodo is None):
                rbnds = reverse(ndone)
                flex = (
                    nextlex
                    if al_truthy(isstar)
                    else xal_mod_add_bnds_lex(rbnds, ({} if (baselex is None) else baselex))
                )
                return xal_mod_rw_expr_list(body, flex, env, cons([1, [hd, rbnds]], rem))
            else:
                bn = head(btodo)
                if (not (pairp(bn) and al_truthy(xal_proper_list_p(bn)) and al_num_eq(xal_proper_list_len(bn), 2))):
                    return cons(None, "Module error: malformed let/let* binding")
                else:
                    return xal_let_ok(
                        (lr(xal_mod_rw_bnd_pair(bn, None, env)))(),
                        xal_mod_rw_expr_eval(head(tail(bn)), nextlex, env, cons([2, hd, ndone, tail(btodo), body, lr, nextlex, isstar, baselex], rem))
                    )
        elif al_equal(__xar_case_k, 3):
            return xal_mod_rw_expr_list(al_at(fr, 3), al_at(fr, 4), env, cons([1, [al_at(fr, 1), al_at(fr, 2), val]], rem))
        elif al_equal(__xar_case_k, 4):
            return xal_mod_rw_case_step(al_at(fr, 2), None, al_at(fr, 3), env, cons([1, [al_at(fr, 1), val]], rem))
        elif al_equal(__xar_case_k, 5):
            return xal_mod_rw_cond_step(al_at(fr, 2), cons(val, al_at(fr, 1)), al_at(fr, 3), env, rem)
        elif al_equal(__xar_case_k, 6):
            return xal_mod_rw_match_step(al_at(fr, 2), None, al_at(fr, 3), env, cons([1, [al_at(fr, 1), val]], rem))
        elif al_equal(__xar_case_k, 7):
            ncl = cons(al_at(fr, 3), val)
            return xal_mod_rw_case_step(al_at(fr, 2), cons(ncl, al_at(fr, 1)), al_at(fr, 4), env, rem)
        elif al_equal(__xar_case_k, 8):
            npat = al_at(fr, 3)
            hasg = al_at(fr, 4)
            gval = al_at(fr, 5)
            ncl = (cons(npat, cons(sym(":when"), cons(gval, val))) if al_truthy(hasg) else cons(npat, val))
            return xal_mod_rw_match_step(al_at(fr, 2), cons(ncl, al_at(fr, 1)), al_at(fr, 6), env, rem)
        elif al_equal(__xar_case_k, 9):
            return xal_mod_rw_expr_list(al_at(fr, 4), al_at(fr, 5), env, cons([8, al_at(fr, 1), al_at(fr, 2), al_at(fr, 3), True, val, al_at(fr, 6)], rem))
        else:
            return xal_mod_rw_expr_cont(cons(True, vec(*val)), lex, env, rem)

# Entry point rewriting all module-qualified and imported references inside a single expression.
def xal_mod_rw_expr(expr, lex, env):
    return xal_mod_rw_expr_eval(expr, lex, env, None)

# Rewrites a list of top-level or contract expressions sequentially under a lexical environment.
def xal_mod_rw_exprs_loop(xs, lex, env, acc):
    if (xs is None):
        return cons(True, reverse(acc))
    else:
        return xal_let_ok(
            (er(xal_mod_rw_expr(head(xs), lex, env)))(),
            xal_mod_rw_exprs_loop(tail(xs), lex, env, cons(er, acc))
        )

# Decides whether a 2-element module return spec `(t0 p0)` is a return refinement `(ty pred)` vs a compound type.
def xal_mod_ret_is_refinement_p(rawret, env):
    t0 = head(rawret)
    p0 = head(tail(rawret))
    tpset = al_at(env, 7)
    res_is_tp = (al_bool((not (tpset is None))) and al_bool(("result" in tpset)))
    if (al_eq(p0, sym("result")) and
        (not al_truthy(res_is_tp)) and
        (not al_truthy(xal_mod_type_expr_p_with(p0, env, None, True)))):
        return True
    elif (not pairp(p0)):
        return None
    elif symbolp(t0):
        ts = string_downcase(str(t0))
        mres = (xal_ret_mentions_result_p(p0) if (not al_truthy(res_is_tp)) else None)
        if (al_equal(ts, "values") or
            al_equal(ts, "fn") or
            al_equal(ts, "function") or
            al_equal(ts, "struct") or
            al_equal(ts, "?") or
            al_equal(ts, "tuple") or
            al_equal(ts, "or")):
            return None
        elif (al_equal(ts, "list") or
            al_equal(ts, "vec") or
            al_equal(ts, "pvec") or
            al_equal(ts, "!vec") or
            al_equal(ts, "map") or
            al_equal(ts, "!map") or
            al_equal(ts, "pair") or
            al_equal(ts, "future") or
            al_equal(ts, "pid")):
            if ((not al_truthy(mres)) and
                symbolp(head(p0)) and
                al_equal(string_downcase(str(head(p0))), "or") and
                al_truthy(xal_mod_type_expr_p_with(p0, env, None, True))):
                return None
            else:
                return (mres if al_truthy(mres) else xal_ret_pred_head_p(p0))
        else:
            ent = xal_mod_type_arity_sym(t0, env)
            ar = xal_tmap_entry_arity(ent)
            if (ar > 0):
                if (al_num_eq(ar, 1) and
                    (not al_truthy(mres)) and
                    pairp(ent) and
                    al_truthy((
                        xal_fn_eff_spec_shape_p(p0)
                        if al_eq(head(ent), sym("eff"))
                        else xal_mod_type_expr_p_with(p0, env, None, True)
                    ))):
                    return None
                elif al_truthy(mres):
                    return True
                else:
                    return None
            else:
                return True
    else:
        return True

# Rewrites a function's return type and optional `(ty pred)` refinement predicate (with `result` in lexical scope).
def xal_mod_rw_ret_sig(rawret, lex, env):
    if (pairp(rawret) and
        al_truthy(xal_proper_list_p(rawret)) and
        al_num_eq(xal_proper_list_len(rawret), 2) and
        al_truthy(xal_mod_ret_is_refinement_p(rawret, env))):
        t0 = head(rawret)
        p0 = head(tail(rawret))
        return xal_let_ok(
            (tr(xal_mod_rw_type(t0, None, env)))(),
            (
                lambda elex:
                    xal_let_ok((pr(xal_mod_rw_expr(p0, elex, env)))(), cons(True, [tr, pr]))
            )(map_put(({} if (lex is None) else lex), "result", True))
        )
    else:
        return xal_mod_rw_type(rawret, None, env)

# Splits the tail of a `def`/`defun` after parameters into optional `-> ret`, optional `!cap`, and body forms.
def xal_mod_split_defun_sig(rest):
    hasret = (
        (
            (pairp(tail(rest)) and pairp(tail(tail(rest))))
            if al_truthy(xal_arrow_sym_p(head(rest)))
            else None
        )
        if pairp(rest)
        else None
    )
    rawret = (head(tail(rest)) if al_truthy(hasret) else None)
    afterret = (tail(tail(rest)) if al_truthy(hasret) else rest)
    hascap = (
        (xal_cap_form_p(head(afterret)) if pairp(tail(afterret)) else None)
        if pairp(afterret)
        else None
    )
    rawcap = (head(afterret) if al_truthy(hascap) else None)
    bforms = (tail(afterret) if al_truthy(hascap) else afterret)
    return [hasret, rawret, hascap, rawcap, bforms]

# Rewrites leading `requires`/`ensures`/`decreases` clauses (adding `result` for `ensures`) followed by body expressions.
def xal_mod_rw_contracts_body(xs, lex, env, acc):
    if (xs is None):
        return cons(True, reverse(acc))
    else:
        f = head(xs)
        if (pairp(f) and symbolp(head(f)) and (not (head(f) is None))):
            hn = string_downcase(str(head(f)))
            if al_equal(hn, "ensures"):
                elex = map_put(({} if (lex is None) else lex), "result", True)
                return xal_let_ok(
                    (er(xal_mod_rw_exprs_loop(tail(f), elex, env, None)))(),
                    xal_mod_rw_contracts_body(tail(xs), lex, env, cons(cons(head(f), er), acc))
                )
            elif (al_equal(hn, "requires") or al_equal(hn, "decreases")):
                return xal_let_ok(
                    (er(xal_mod_rw_exprs_loop(tail(f), lex, env, None)))(),
                    xal_mod_rw_contracts_body(tail(xs), lex, env, cons(cons(head(f), er), acc))
                )
            else:
                return xal_let_ok(
                    (er(xal_mod_rw_exprs_loop(xs, lex, env, None)))(),
                    cons(True, xal_append_fast(reverse(acc), er))
                )
        else:
            return xal_let_ok(
                (er(xal_mod_rw_exprs_loop(xs, lex, env, None)))(),
                cons(True, xal_append_fast(reverse(acc), er))
            )

# Rewrites field type annotations inside a `struct` or `data` variant definition under its generic type parameters.
def xal_mod_rw_struct_fields(fields, tpset, env, acc):
    if (fields is None):
        return cons(True, reverse(acc))
    else:
        sp = head(fields)
        if (pairp(sp) and pairp(tail(sp))):
            return xal_let_ok(
                (tr(xal_mod_rw_type(head(tail(sp)), tpset, env)))(),
                xal_mod_rw_struct_fields(tail(fields), tpset, env, cons([head(sp), tr], acc))
            )
        else:
            return xal_mod_rw_struct_fields(tail(fields), tpset, env, cons(sp, acc))

# Qualifies every variant constructor name of a module `data` declaration and rewrites its field types.
def xal_mod_rw_data_vars(vars, curmod, tpset, env, acc):
    if (vars is None):
        return cons(True, reverse(acc))
    else:
        v = head(vars)
        if symbolp(v):
            nv = (v if (curmod is None) else string_to_symbol((curmod + "/" + string_downcase(str(v)))))
            return xal_mod_rw_data_vars(tail(vars), curmod, tpset, env, cons(nv, acc))
        elif pairp(v):
            vn = string_downcase(str(head(v)))
            nv = (head(v) if (curmod is None) else string_to_symbol((curmod + "/" + vn)))
            return xal_let_ok(
                (fr(xal_mod_rw_struct_fields(tail(v), tpset, env, None)))(),
                xal_mod_rw_data_vars(tail(vars), curmod, tpset, env, cons(cons(nv, fr), acc))
            )
        else:
            return xal_mod_rw_data_vars(tail(vars), curmod, tpset, env, cons(v, acc))

# Qualifies a `struct` or `data` header type name with `curmod/` while preserving generic type parameters.
def xal_mod_rw_top_hdr(hdr, curmod):
    if (curmod is None):
        return hdr
    elif symbolp(hdr):
        return string_to_symbol((curmod + "/" + string_downcase(str(hdr))))
    else:
        return cons(string_to_symbol((curmod + "/" + string_downcase(str(head(hdr))))), tail(hdr))

# Qualifies a module `def`/`defun` name (preserving explicit type parameters) and rewrites its parameters, return signature, contracts, and body.
def xal_mod_rw_def_form(f, env):
    if ((not al_truthy(xal_proper_list_p(f))) or (xal_proper_list_len(f) < 4)):
        return cons(True, f)
    else:
        return xal_let_ok(
            hr(xal_parse_defun_header_checked(head(tail(f))))(),
            (
                lambda curmod:
                    (
                        lambda fnm:
                            (
                                lambda tparams:
                                    (
                                        lambda nfnm:
                                            (
                                                lambda nhdr:
                                                    (
                                                        lambda tpset:
                                                            (
                                                                lambda env2:
                                                                    xal_let_ok(
                                                                        (pr(xal_mod_rw_params(nth(2, f), None, env2)))(),
                                                                        (
                                                                            lambda nparams:
                                                                                (
                                                                                    lambda lex0:
                                                                                        (
                                                                                            lambda sig:
                                                                                                (
                                                                                                    lambda hasret:
                                                                                                        xal_let_ok(
                                                                                                            (rr((xal_mod_rw_ret_sig(al_at(sig, 1), lex0, env2) if al_truthy(hasret) else cons(True, None))))(),
                                                                                                            (
                                                                                                                lambda hascap:
                                                                                                                    (
                                                                                                                        lambda rawcap:
                                                                                                                            xal_let_ok(
                                                                                                                                (br(xal_mod_rw_contracts_body(al_at(sig, 4), lex0, env2, None)))(),
                                                                                                                                (
                                                                                                                                    lambda withcap:
                                                                                                                                        (
                                                                                                                                            lambda nrest:
                                                                                                                                                cons(True, cons(head(f), cons(nhdr, cons(nparams, nrest))))
                                                                                                                                        )((cons(sym("->"), cons(rr, withcap)) if al_truthy(hasret) else withcap))
                                                                                                                                )((cons(rawcap, br) if al_truthy(hascap) else br))
                                                                                                                            )
                                                                                                                    )(al_at(sig, 3))
                                                                                                            )(al_at(sig, 2))
                                                                                                        )
                                                                                                )(al_at(sig, 0))
                                                                                        )(xal_mod_split_defun_sig(tail(tail(tail(f)))))
                                                                                )(tail(pr))
                                                                        )(head(pr))
                                                                    )
                                                            )((
                                                                    env
                                                                    if (tpset is None)
                                                                    else [
                                                                        al_at(env, 0),
                                                                        al_at(env, 1),
                                                                        al_at(env, 2),
                                                                        al_at(env, 3),
                                                                        al_at(env, 4),
                                                                        al_at(env, 5),
                                                                        al_at(env, 6),
                                                                        tpset,
                                                                        al_at(env, 8)
                                                                    ]
                                                                ))
                                                    )((None if (tparams is None) else xal_mod_str_list_to_map(tparams, {})))
                                            )((nfnm if symbolp(head(tail(f))) else cons(nfnm, tail(head(tail(f))))))
                                    )((fnm if (curmod is None) else string_to_symbol((curmod + "/" + string_downcase(str(fnm))))))
                            )(al_at(hr, 1))
                    )(al_at(hr, 0))
            )(al_at(env, 0))
        )

# Qualifies a module `law`/`bidi-law`/`verify-theorem` name and rewrites its LHS/RHS under its quantified vars.
def xal_mod_rw_law_form(f, env):
    if (not al_truthy(xal_law_form_valid_p(f))):
        return xal_malformed_law(f)
    else:
        curmod = al_at(env, 0)
        lnm = head(tail(f))
        nlnm = (lnm if (curmod is None) else string_to_symbol((curmod + "/" + string_downcase(str(lnm)))))
        vars = nth(2, f)
        lex = xal_mod_sym_list_to_str_map(vars, {})
        return xal_let_ok(
            (lr(xal_mod_rw_expr(nth(3, f), lex, env)))(rr(xal_mod_rw_expr(nth(4, f), lex, env))),
            cons(True, [head(f), nlnm, vars, lr, rr])
        )

# Qualifies a module-scoped trait or trait-method name with `curmod/`, leaving a top-level name untouched.
def xal_mod_qual_name(nm, curmod):
    if (curmod is None):
        return nm
    else:
        return string_to_symbol((curmod + "/" + string_downcase(str(nm))))

# Builds the module rewriting env with one trait or impl type-variable set in scope.
def xal_mod_env_with_tpset(env, tpset):
    return [
        al_at(env, 0),
        al_at(env, 1),
        al_at(env, 2),
        al_at(env, 3),
        al_at(env, 4),
        al_at(env, 5),
        al_at(env, 6),
        tpset,
        al_at(env, 8)
    ]

# Recognizes the `:super` trait-header keyword in any ASCII case.
def xal_mod_super_kw_p(x):
    return (symbolp(x) and (al_bool((not (x is None))) and al_equal(string_downcase(str(x)), ":super")))

# Resolves one supertrait reference `(Eq a)` or `Eq` to its qualified trait name under import visibility.
def xal_mod_rw_super_one(s, env):
    if (pairp(s) and al_truthy(xal_proper_list_p(s)) and symbolp(head(s)) and (not (head(s) is None))):
        return xal_let_ok((tr(xal_mod_rw_sym(head(s), None, None, env)))(), cons(True, cons(tr, tail(s))))
    elif (symbolp(s) and (not (s is None))):
        return xal_mod_rw_sym(s, None, None, env)
    else:
        return cons(None, "Trait error: malformed supertrait reference")

# Resolves every supertrait of a `:super ((Eq a) (Show a))` list.
def xal_mod_rw_super_many(ss, env, acc):
    if (ss is None):
        return cons(True, reverse(acc))
    else:
        return xal_let_ok(
            (sr(xal_mod_rw_super_one(head(ss), env)))(),
            xal_mod_rw_super_many(tail(ss), env, cons(sr, acc))
        )

# Resolves a `:super` argument, accepting one supertrait application or a list of them.
def xal_mod_rw_super_list(ss, env):
    if (pairp(ss) and
        al_truthy(xal_proper_list_p(ss)) and
        symbolp(head(ss)) and
        (not (head(ss) is None))):
        return xal_mod_rw_super_one(ss, env)
    elif (pairp(ss) and al_truthy(xal_proper_list_p(ss))):
        return xal_mod_rw_super_many(ss, env, None)
    else:
        return cons(None, "Trait error: malformed :super supertrait list")

# Rejects a trait or trait-method name that another name already owns in this scope: the flattener rewrites
# call sites by name, so a trait method shadowed by an unqualified import would be silently uncallable.
def xal_mod_check_trait_name(nm, curmod, env, what):
    want = xal_mod_qual_name(nm, curmod)
    return xal_let_ok(
        (got(xal_mod_rw_sym(nm, None, None, env)))(),
        (
            cons(True, want)
            if al_eq(got, want)
            else cons(
                None,
                ("Trait error: " + what + " " + string_downcase(str(nm)) + " collides with the imported name " + string_downcase(str(got)))
            )
        )
    )

# Rewrites one bodyless trait method spec, qualifying its name and rewriting its types and contracts.
def xal_mod_rw_trait_spec(m, curmod, env2):
    if (not (pairp(m) and
        al_truthy(xal_proper_list_p(m)) and
        (xal_proper_list_len(m) >= 4) and
        symbolp(head(m)) and
        (not (head(m) is None)) and
        al_eq(nth(2, m), sym("->")))):
        return cons(None, "Trait error: malformed method spec in a module trait")
    else:
        return xal_let_ok(
            (_n(xal_mod_check_no_slash_sym(head(m), "trait method")))(
                nnm(xal_mod_check_trait_name(head(m), curmod, env2, "trait method")),
                pr(xal_mod_rw_params(head(tail(m)), None, env2))
            ),
            (
                lambda lex0:
                    (
                        lambda tail0:
                            (
                                lambda has_cap:
                                    (
                                        lambda tail1:
                                            xal_let_ok(
                                                (rr(xal_mod_rw_ret_sig(nth(3, m), lex0, env2)))(cr(xal_mod_rw_contracts_body(tail1, lex0, env2, None))),
                                                (
                                                    lambda tail2:
                                                        cons(True, cons(nnm, cons(head(pr), cons(sym("->"), cons(rr, tail2)))))
                                                )((cons(head(tail0), cr) if al_truthy(has_cap) else cr))
                                            )
                                    )((tail(tail0) if al_truthy(has_cap) else tail0))
                            )((
                                    al_or(
                                        xal_sym_bang_p(head(tail0)),
                                        lambda: (xal_sym_bang_p(head(head(tail0))) if pairp(head(tail0)) else None)
                                    )
                                    if pairp(tail0)
                                    else None
                                ))
                    )(tail(tail(tail(tail(m)))))
            )(tail(pr))
        )

# Rewrites a trait body: `:super` options, associated types, bodyless method specs and default-method `def` forms.
def xal_mod_rw_trait_body(xs, curmod, env2, acc):
    if (xs is None):
        return cons(True, reverse(acc))
    elif (not pairp(xs)):
        return cons(None, "Trait error: malformed trait body")
    elif al_truthy(xal_mod_super_kw_p(head(xs))):
        if (not pairp(tail(xs))):
            return cons(None, "Trait error: :super needs a supertrait list")
        else:
            return xal_let_ok(
                (sr(xal_mod_rw_super_list(head(tail(xs)), env2)))(),
                xal_mod_rw_trait_body(tail(tail(xs)), curmod, env2, cons(sr, cons(head(xs), acc)))
            )
    elif al_truthy(xal_mod_assoc_entry_p(head(xs))):
        return xal_let_ok(
            (ar(xal_mod_rw_assoc_decl(head(xs), curmod, env2)))(),
            xal_mod_rw_trait_body(tail(xs), curmod, env2, cons(ar, acc))
        )
    elif (pairp(head(xs)) and
        al_truthy(xal_proper_list_p(head(xs))) and
        symbolp(head(head(xs))) and
        (not (head(head(xs)) is None)) and
        al_truthy((lambda h: (al_equal(h, "def") or al_equal(h, "defun")))(string_downcase(str(head(head(xs))))))):
        return xal_let_ok(
            hr(xal_parse_defun_header_checked(head(tail(head(xs)))))(
                _c(xal_mod_check_trait_name(al_at(hr, 0), curmod, env2, "trait default method")),
                dr(xal_mod_rw_def_form(head(xs), env2))
            ),
            xal_mod_rw_trait_body(tail(xs), curmod, env2, cons(dr, acc))
        )
    else:
        return xal_let_ok(
            (mr(xal_mod_rw_trait_spec(head(xs), curmod, env2)))(),
            xal_mod_rw_trait_body(tail(xs), curmod, env2, cons(mr, acc))
        )

# True when every entry of a trait header's parameter list is a non-nil symbol; distinctness, keywords and
# reserved spellings are still checked by the trait passes after flattening, as for a top-level trait.
def xal_mod_tyvar_list_p(xs):
    if (xs is None):
        return True
    elif (not (pairp(xs) and symbolp(head(xs)) and (not (head(xs) is None)) and (not al_eq(head(xs), True)))):
        return None
    else:
        return xal_mod_tyvar_list_p(tail(xs))

# A Wave-T15 associated type entry `(:type Name ...)` of a trait or impl body.
def xal_mod_assoc_entry_p(e):
    return (
        pairp(e) and
        (
            symbolp(head(e)) and
            (al_bool((not (head(e) is None))) and al_equal(string_downcase(str(head(e))), ":type"))
        )
    )

# Records every associated type a module trait declares in the module typmap with the trait's arity, as the
# compiler's module scan does, so `Elem` and `(Elem c)` resolve to `m/elem` in the module's type scope.
def xal_mod_assoc_typmap(xs, n, typmap):
    if (not pairp(xs)):
        return typmap
    elif (al_truthy(xal_mod_assoc_entry_p(head(xs))) and
        pairp(tail(head(xs))) and
        symbolp(head(tail(head(xs)))) and
        (not (head(tail(head(xs))) is None))):
        return xal_mod_assoc_typmap(tail(xs), n, map_put(typmap, string_downcase(str(head(tail(head(xs))))), n))
    else:
        return xal_mod_assoc_typmap(tail(xs), n, typmap)

# Rewrites a trait's `(:type Name Bound ...)` declaration: the name becomes the member `m/name` (the spelling
# the module's type scope resolves it to) and each bound resolves as a trait name.
def xal_mod_rw_assoc_decl(e, curmod, env):
    if (not (al_truthy(xal_proper_list_p(e)) and pairp(tail(e)))):
        return cons(None, "Trait error: malformed associated type declaration, expected (:type Name Bound ...)")
    else:
        return xal_let_ok(
            (_n(xal_mod_check_no_slash_sym(head(tail(e)), "associated type")))(bs(xal_mod_rw_super_many(tail(tail(e)), env, None))),
            cons(True, cons(head(e), cons(xal_mod_qual_name(head(tail(e)), curmod), bs)))
        )

# Rewrites an impl's `(:type Name T)` binding: the name resolves through the module's type scope and imports
# to the trait's `m/name` member (an unresolvable one stays bare and the trait pass refuses it), `T` as a type.
def xal_mod_rw_assoc_bind(e, env, tpset):
    if (not (al_truthy(xal_proper_list_p(e)) and
        al_num_eq(xal_proper_list_len(e), 3) and
        symbolp(head(tail(e))) and
        (not (head(tail(e)) is None)))):
        return cons(None, "Trait error: malformed associated type binding, expected (:type Name T)")
    else:
        return xal_let_ok(
            (nr(xal_mod_rw_sym(head(tail(e)), None, True, env)))(tr(xal_mod_rw_type(nth(2, e), tpset, env))),
            cons(True, [head(e), nr, tr])
        )

# Flattens one `(trait (Ord a ...) ...)` declaration, qualifying the trait and all of its method and associated
# type names. A Wave-T15 trait may take several type parameters; all of them stay unqualified in its members.
def xal_mod_rw_trait_form(f, env):
    curmod = al_at(env, 0)
    hdr = (head(tail(f)) if (al_truthy(xal_proper_list_p(f)) and pairp(tail(f))) else None)
    if (not (pairp(hdr) and
        al_truthy(xal_proper_list_p(hdr)) and
        (xal_proper_list_len(hdr) >= 2) and
        symbolp(head(hdr)) and
        (not (head(hdr) is None)) and
        (not al_eq(head(hdr), True)) and
        al_truthy(xal_mod_tyvar_list_p(tail(hdr))))):
        return cons(None, "Trait error: malformed trait header, expected (TraitName tyvar ...)")
    else:
        return xal_let_ok(
            (_n(xal_mod_check_no_slash_sym(head(hdr), "trait name")))(ntn(xal_mod_check_trait_name(head(hdr), curmod, env, "trait"))),
            (
                lambda tvs:
                    (
                        lambda tpset:
                            (
                                lambda env2:
                                    (
                                        lambda nhdr:
                                            xal_let_ok(
                                                (mr(xal_mod_rw_trait_body(tail(tail(f)), curmod, env2, None)))(),
                                                cons(True, cons(head(f), cons(nhdr, mr)))
                                            )
                                    )(cons(ntn, tvs))
                            )(xal_mod_env_with_tpset(env, tpset))
                    )(xal_mod_str_list_to_map(tvs, {}))
            )(tail(hdr))
        )

# Rewrites one impl member `def`, renaming it to the trait method it implements (resolved through imports).
def xal_mod_rw_impl_member(f, env, tpfx):
    if (not (pairp(f) and
        al_truthy(xal_proper_list_p(f)) and
        (xal_proper_list_len(f) >= 4) and
        symbolp(head(f)) and
        (not (head(f) is None)))):
        return cons(None, "Trait error: an impl member must be a (def name params -> type body) form")
    else:
        hn = string_downcase(str(head(f)))
        if (not (al_equal(hn, "def") or al_equal(hn, "defun"))):
            return cons(None, ("Trait error: unsupported form (" + hn + ") inside an impl block"))
        else:
            return xal_let_ok(
                hr(xal_parse_defun_header_checked(head(tail(f))))(
                    mn(xal_mod_check_no_slash_sym(al_at(hr, 0), "impl member")),
                    dr(xal_mod_rw_def_form(f, env))
                ),
                cons(True, cons(head(dr), cons(xal_sym_perm((tpfx + mn)), tail(tail(dr)))))
            )

# Rewrites every member of an impl block in source order under the trait's own module prefix; an associated
# type binding resolves its name in the type scope instead.
def xal_mod_rw_impl_members(ms, env, tpfx, acc):
    if (ms is None):
        return cons(True, reverse(acc))
    else:
        return xal_let_ok(
            (mr(
                (
                    xal_mod_rw_assoc_bind(head(ms), env, al_at(env, 7))
                    if al_truthy(xal_mod_assoc_entry_p(head(ms)))
                    else xal_mod_rw_impl_member(head(ms), env, tpfx)
                )
            ))(),
            xal_mod_rw_impl_members(tail(ms), env, tpfx, cons(mr, acc))
        )

# Module prefix (`m/` or the empty string) of a resolved trait symbol, the prefix its methods carry.
def xal_mod_trait_prefix(tr):
    return head(xal_mod_split_prefix(tr))

# Rewrites an `(Ord T ...)` impl head: the trait name through import visibility, every type (one per
# Wave-T15 trait parameter) as a type expression.
def xal_mod_rw_impl_head(hdr, env, tpset):
    if (not (pairp(hdr) and
        al_truthy(xal_proper_list_p(hdr)) and
        (xal_proper_list_len(hdr) >= 2) and
        symbolp(head(hdr)) and
        (not (head(hdr) is None)) and
        (not al_eq(head(hdr), True)))):
        return cons(None, "Trait error: malformed impl header, expected (TraitName ConcreteType ...)")
    else:
        return xal_let_ok(
            (tr(xal_mod_rw_sym(head(hdr), None, None, env)))(tys(xal_mod_rw_type_all(tail(hdr), tpset, env, None))),
            cons(True, cons(tr, tys))
        )

# Rewrites every type of a list as a type expression.
def xal_mod_rw_type_all(ts, tpset, env, acc):
    if (ts is None):
        return cons(True, reverse(acc))
    else:
        return xal_let_ok(
            (r(xal_mod_rw_type(head(ts), tpset, env)))(),
            xal_mod_rw_type_all(tail(ts), tpset, env, cons(r, acc))
        )

# Collects the type variables of a parameterized impl's `((a Ord) b !e :where ...)` parameter list.
def xal_mod_impl_cstr_tvs(cs, acc):
    if (not pairp(cs)):
        return acc
    elif al_eq(head(cs), sym(":where")):
        return acc
    else:
        return xal_mod_impl_cstr_tvs(tail(cs), (map_put(acc, string_downcase(str(head(head(cs)))), True) if (pairp(head(cs)) and symbolp(head(head(cs)))) else (map_put(acc, string_downcase(str(head(cs))), True) if (symbolp(head(cs)) and (not (head(cs) is None)) and (not al_truthy(xal_sym_bang_p(head(cs))))) else acc)))

# Resolves the trait names inside a parameterized impl's parameter list `((a Ord) b !e :where ...)`.
def xal_mod_rw_impl_cstrs(cs, env, acc):
    if (cs is None):
        return cons(True, reverse(acc))
    elif (not pairp(cs)):
        return cons(None, "Trait error: malformed impl constraint list")
    elif al_eq(head(cs), sym(":where")):
        return xal_let_ok(
            (wr(xal_mod_rw_where_cons(tail(cs), env, None)))(),
            cons(True, xal_mod_rev_onto(acc, cons(head(cs), wr)))
        )
    elif (symbolp(head(cs)) and (not (head(cs) is None)) and (not al_eq(head(cs), True))):
        return xal_mod_rw_impl_cstrs(tail(cs), env, cons(head(cs), acc))
    elif (not (pairp(head(cs)) and
        al_truthy(xal_proper_list_p(head(cs))) and
        (xal_proper_list_len(head(cs)) >= 2))):
        return cons(None, "Trait error: malformed impl constraint, expected (tyvar Trait ...)")
    else:
        return xal_let_ok(
            (br(xal_mod_rw_super_many(tail(head(cs)), env, None)))(),
            xal_mod_rw_impl_cstrs(tail(cs), env, cons(cons(head(head(cs)), br), acc))
        )

# Flattens one `(impl ...)` block, plain or parameterized, qualifying its trait, types and member names.
def xal_mod_rw_impl_form(f, env):
    if (not (al_truthy(xal_proper_list_p(f)) and (xal_proper_list_len(f) >= 2))):
        return cons(None, "Trait error: malformed impl block")
    else:
        a1 = head(tail(f))
        if al_truthy(xal_t15_pimpl_p(f)):
            if (not (al_truthy(xal_proper_list_p(f)) and (xal_proper_list_len(f) >= 3))):
                return cons(None, "Trait error: a parameterized impl needs a trait head after its constraints")
            else:
                tpset = xal_mod_impl_cstr_tvs(a1, {})
                env2 = xal_mod_env_with_tpset(env, tpset)
                return xal_let_ok(
                    (cr(xal_mod_rw_impl_cstrs(a1, env2, None)))(hr(xal_mod_rw_impl_head(nth(2, f), env2, tpset))),
                    xal_let_ok(
                        (mr(xal_mod_rw_impl_members(tail(tail(tail(f))), env2, xal_mod_trait_prefix(head(hr)), None)))(),
                        cons(True, cons(head(f), cons(cr, cons(hr, mr))))
                    )
                )
        else:
            return xal_let_ok(
                (hr(xal_mod_rw_impl_head(a1, env, {})))(),
                xal_let_ok(
                    (mr(xal_mod_rw_impl_members(tail(tail(f)), env, xal_mod_trait_prefix(head(hr)), None)))(),
                    cons(True, cons(head(f), cons(hr, mr)))
                )
            )

# Rewrites the type-parameter list of a module-scoped constrained generic, resolving every trait name through
# import visibility; `!e` effect binders are carried through unchanged. In a Wave-T15 `:where` header (`wm`) a
# bare type variable is allowed before `:where` and the constraint tail is rewritten by `xal-mod-rw-where-cons`.
def xal_mod_rw_gen_hdr(xs, env, wm, acc):
    if (xs is None):
        return cons(True, reverse(acc))
    elif (not pairp(xs)):
        return cons(None, "Trait error: malformed constrained generic header")
    elif (al_truthy(wm) and al_eq(head(xs), sym(":where"))):
        return xal_let_ok(
            (wr(xal_mod_rw_where_cons(tail(xs), env, None)))(),
            cons(True, xal_mod_rev_onto(acc, cons(head(xs), wr)))
        )
    elif al_truthy(xal_sym_bang_p(head(xs))):
        return xal_mod_rw_gen_hdr(tail(xs), env, wm, cons(head(xs), acc))
    elif (al_truthy(wm) and symbolp(head(xs)) and (not (head(xs) is None))):
        return xal_mod_rw_gen_hdr(tail(xs), env, wm, cons(head(xs), acc))
    elif (not (pairp(head(xs)) and
        al_truthy(xal_proper_list_p(head(xs))) and
        (xal_proper_list_len(head(xs)) >= 2) and
        symbolp(head(head(xs))))):
        return cons(
            None,
            "Trait error: every type parameter of a constrained generic must be a (tyvar Trait ...) constraint"
        )
    else:
        return xal_let_ok(
            (br(xal_mod_rw_super_many(tail(head(xs)), env, None)))(),
            xal_mod_rw_gen_hdr(tail(xs), env, wm, cons(cons(head(head(xs)), br), acc))
        )

# Prepends the reverse of `acc` onto `tail`.
def xal_mod_rev_onto(acc, tail_2):
    if (acc is None):
        return tail_2
    else:
        return xal_mod_rev_onto(tail(acc), cons(head(acc), tail_2))

# Rewrites the constraints of a Wave-T15 `:where` tail exactly as the compiler's module pass does: each trait
# name resolves through import visibility, and every type argument and both sides of an `(= (m/Elem c) T)`
# equality are rewritten as types with the header's type variables (in `env`'s type-parameter set) kept.
def xal_mod_rw_where_cons(cs, env, acc):
    if (cs is None):
        return cons(True, reverse(acc))
    elif (not pairp(cs)):
        return cons(None, "Trait error: malformed :where constraint list")
    else:
        c = head(cs)
        if (pairp(c) and al_truthy(xal_proper_list_p(c)) and al_eq(head(c), sym("="))):
            return xal_let_ok(
                (r(xal_mod_rw_type_all(tail(c), al_at(env, 7), env, None)))(),
                xal_mod_rw_where_cons(tail(cs), env, cons(cons(head(c), r), acc))
            )
        elif (pairp(c) and
            al_truthy(xal_proper_list_p(c)) and
            symbolp(head(c)) and
            (not (head(c) is None)) and
            (not al_eq(head(c), True))):
            return xal_let_ok(
                (tn(xal_mod_rw_sym(head(c), None, None, env)))(r(xal_mod_rw_type_all(tail(c), al_at(env, 7), env, None))),
                xal_mod_rw_where_cons(tail(cs), env, cons(cons(tn, r), acc))
            )
        else:
            return xal_mod_rw_where_cons(tail(cs), env, cons(c, acc))

# Collects the type variables bound by a constrained generic header (bare or `(tyvar Trait ...)`, up to a
# `:where` tail) so its parameter types and constraints resolve locally.
def xal_mod_gen_tvs(xs, acc):
    if (not pairp(xs)):
        return acc
    elif al_eq(head(xs), sym(":where")):
        return acc
    elif (pairp(head(xs)) and symbolp(head(head(xs)))):
        return xal_mod_gen_tvs(tail(xs), map_put(acc, string_downcase(str(head(head(xs)))), True))
    elif (symbolp(head(xs)) and (not (head(xs) is None)) and (not al_truthy(xal_sym_bang_p(head(xs))))):
        return xal_mod_gen_tvs(tail(xs), map_put(acc, string_downcase(str(head(xs))), True))
    else:
        return xal_mod_gen_tvs(tail(xs), acc)

# Flattens a module-scoped constrained generic `(def (f (a Ord)) ...)` or Wave-T15 `(def (f a b :where ...) ...)`:
# the function name is qualified and every trait bound and constraint is resolved, so the trait passes see an
# ordinary top-level generic over `m/ord`.
def xal_mod_rw_generic_def(f, env):
    curmod = al_at(env, 0)
    hdr = head(tail(f))
    fnm = head(hdr)
    wm = xal_mod_where_def_p(f)
    env2 = xal_mod_env_with_tpset(env, xal_mod_gen_tvs(tail(hdr), {}))
    return xal_let_ok(
        (_n(xal_mod_check_no_slash_sym(fnm, "constrained generic")))(
            nf(xal_mod_check_trait_name(fnm, curmod, env, "constrained generic")),
            cr(xal_mod_rw_gen_hdr(tail(hdr), env2, wm, None))
        ),
        xal_let_ok(
            (pr(xal_mod_rw_params(nth(2, f), None, env2)))(),
            (
                lambda lex0:
                    (
                        lambda sig:
                            (
                                lambda hasret:
                                    xal_let_ok(
                                        (rr((xal_mod_rw_ret_sig(al_at(sig, 1), lex0, env2) if al_truthy(hasret) else cons(True, None))))(br(xal_mod_rw_contracts_body(al_at(sig, 4), lex0, env2, None))),
                                        (
                                            lambda withcap:
                                                (
                                                    lambda nrest:
                                                        cons(True, cons(head(f), cons(cons(nf, cr), cons(head(pr), nrest))))
                                                )((cons(sym("->"), cons(rr, withcap)) if al_truthy(hasret) else withcap))
                                        )((cons(al_at(sig, 3), br) if al_truthy(al_at(sig, 2)) else br))
                                    )
                            )(al_at(sig, 0))
                    )(xal_mod_split_defun_sig(tail(tail(tail(f)))))
            )(tail(pr))
        )
    )

# True for a `def` whose generic header carries a Wave-T15 `:where` constraint tail.
def xal_mod_where_def_p(f):
    return (
        (
            (
                (
                    (
                        symbolp(head(head(tail(f)))) and
                        (
                            al_bool((not (head(head(tail(f))) is None))) and
                            al_bool((not (member(sym(":where"), tail(head(tail(f)))) is None)))
                        )
                    )
                    if al_truthy(xal_proper_list_p(head(tail(f))))
                    else None
                )
                if pairp(head(tail(f)))
                else None
            )
            if pairp(tail(f))
            else None
        )
        if al_truthy(xal_proper_list_p(f))
        else None
    )

# True for a `def` whose header carries a `(tyvar Trait ...)` trait constraint.
def xal_mod_constrained_def_p(f):
    return (
        (
            (
                (
                    (
                        (xal_t9c_has_constraint_p(tail(head(tail(f)))) if (not (head(head(tail(f))) is None)) else None)
                        if symbolp(head(head(tail(f))))
                        else None
                    )
                    if al_truthy(xal_proper_list_p(head(tail(f))))
                    else None
                )
                if pairp(head(tail(f)))
                else None
            )
            if pairp(tail(f))
            else None
        )
        if al_truthy(xal_proper_list_p(f))
        else None
    )

# Flattens `(module ...)` blocks and `(import ...)` forms into qualified top-level forms matching compiler semantics.
def xal_mod_rw_top_list(forms, env, stk, acc):
    if (forms is None):
        if (stk is None):
            return cons(True, reverse(acc))
        else:
            top = head(stk)
            return xal_mod_rw_top_list(tail(top), head(top), tail(stk), acc)
    else:
        f = head(forms)
        curmod = al_at(env, 0)
        if (pairp(f) and symbolp(head(f)) and (not (head(f) is None))):
            hn = string_downcase(str(head(f)))
            if al_equal(hn, "module"):
                mname = string_downcase(str(head(tail(f))))
                mrec = (al_at(env, 6)).get(mname)
                menv = [mname, al_at(mrec, 1), al_at(mrec, 2), al_at(mrec, 3), {}, {}, al_at(env, 6), None, al_at(env, 8)]
                return xal_mod_rw_top_list(tail(tail(f)), menv, cons(cons(env, tail(forms)), stk), acc)
            elif al_equal(hn, "import"):
                return xal_let_ok(
                    (ir(xal_mod_process_import(f, curmod, al_at(env, 1), al_at(env, 4), al_at(env, 5), al_at(env, 6))))(),
                    (
                        lambda nenv:
                            xal_mod_rw_top_list(tail(forms), nenv, stk, acc)
                    )([
                            curmod,
                            al_at(env, 1),
                            al_at(env, 2),
                            al_at(env, 3),
                            head(ir),
                            tail(ir),
                            al_at(env, 6),
                            None,
                            al_at(env, 8)
                        ])
                )
            elif al_equal(hn, "export"):
                if (curmod is None):
                    return xal_mod_rw_top_list(tail(forms), env, stk, cons(f, acc))
                else:
                    return xal_mod_rw_top_list(tail(forms), env, stk, acc)
            elif al_equal(hn, "type"):
                if (not (al_truthy(xal_proper_list_p(f)) and al_num_eq(xal_proper_list_len(f), 3))):
                    return cons(None, "Type error: malformed type alias")
                else:
                    return xal_let_ok(
                        hr(xal_parse_type_alias_header_checked(head(tail(f))))(),
                        (
                            lambda tpset:
                                (
                                    lambda nhdr:
                                        xal_let_ok(
                                            (tr(xal_mod_rw_type(nth(2, f), tpset, env)))(),
                                            xal_mod_rw_top_list(tail(forms), env, stk, cons([sym("type"), nhdr, tr], acc))
                                        )
                                )(xal_mod_rw_top_hdr(head(tail(f)), curmod))
                        )(xal_mod_str_list_to_map(al_at(hr, 2), {}))
                    )
            elif (al_equal(hn, "def") or
                al_equal(hn, "def-") or
                al_equal(hn, "defun") or
                al_equal(hn, "defun-local")):
                if (al_truthy(xal_mod_where_def_p(f)) or al_truthy(xal_mod_constrained_def_p(f))):
                    return xal_let_ok(
                        (gr(xal_mod_rw_generic_def(f, env)))(),
                        xal_mod_rw_top_list(tail(forms), env, stk, cons(gr, acc))
                    )
                else:
                    return xal_let_ok(
                        (dr(xal_mod_rw_def_form(f, env)))(),
                        xal_mod_rw_top_list(tail(forms), env, stk, cons(dr, acc))
                    )
            elif (al_equal(hn, "law") or al_equal(hn, "bidi-law") or al_equal(hn, "verify-theorem")):
                return xal_let_ok(
                    (lr(xal_mod_rw_law_form(f, env)))(),
                    xal_mod_rw_top_list(tail(forms), env, stk, cons(lr, acc))
                )
            elif al_equal(hn, "trait"):
                return xal_let_ok(
                    (tr(xal_mod_rw_trait_form(f, env)))(),
                    xal_mod_rw_top_list(tail(forms), env, stk, cons(tr, acc))
                )
            elif al_equal(hn, "impl"):
                return xal_let_ok(
                    (ir(xal_mod_rw_impl_form(f, env)))(),
                    xal_mod_rw_top_list(tail(forms), env, stk, cons(ir, acc))
                )
            elif (al_equal(hn, "struct") or al_equal(hn, "defstruct")):
                hdr = (xal_parse_type_header(head(tail(f))) if pairp(tail(f)) else None)
                if (hdr is None):
                    return cons(None, "Module error: invalid struct definition")
                else:
                    tparams = al_at(hdr, 2)
                    tpset = xal_mod_str_list_to_map(tparams, {})
                    all_tm = xal_mod_all_types_env(env)
                    sym_tm = xal_mod_to_sym_tmap(map_keys(all_tm), all_tm, {})
                    fields = xal_defstruct_raw_fields_with(tail(tail(f)), sym_tm, tparams)
                    nhdr = xal_mod_rw_top_hdr(head(tail(f)), curmod)
                    return xal_let_ok(
                        (fr(xal_mod_rw_struct_fields(fields, tpset, env, None)))(),
                        xal_mod_rw_top_list(tail(forms), env, stk, cons(cons(head(f), cons(nhdr, fr)), acc))
                    )
            elif al_equal(hn, "data"):
                hdr = (xal_parse_type_header(head(tail(f))) if pairp(tail(f)) else None)
                if (hdr is None):
                    return cons(None, "Module error: invalid data definition")
                else:
                    tpset = xal_mod_str_list_to_map(al_at(hdr, 2), {})
                    nhdr = xal_mod_rw_top_hdr(head(tail(f)), curmod)
                    return xal_let_ok(
                        (vr(xal_mod_rw_data_vars(tail(tail(f)), curmod, tpset, env, None)))(),
                        xal_mod_rw_top_list(tail(forms), env, stk, cons(cons(sym("data"), cons(nhdr, vr)), acc))
                    )
            elif al_equal(hn, "defvar"):
                if (not al_num_eq(xal_proper_list_len(f), 3)):
                    return xal_mod_rw_top_list(tail(forms), env, stk, cons(f, acc))
                else:
                    nv = (
                        head(tail(f))
                        if (curmod is None)
                        else string_to_symbol((curmod + "/" + string_downcase(str(head(tail(f))))))
                    )
                    return xal_let_ok(
                        (rr(xal_mod_rw_expr(nth(2, f), None, env)))(),
                        xal_mod_rw_top_list(tail(forms), env, stk, cons([head(f), nv, rr], acc))
                    )
            else:
                return xal_let_ok(
                    (er(xal_mod_rw_expr(f, None, env)))(),
                    xal_mod_rw_top_list(tail(forms), env, stk, cons(er, acc))
                )
        else:
            return xal_let_ok(
                (er(xal_mod_rw_expr(f, None, env)))(),
                xal_mod_rw_top_list(tail(forms), env, stk, cons(er, acc))
            )

# Top-level module flattener: collects modules, checks import cycles, validates exports, and rewrites all forms.
def xal_expand_modules(forms):
    if (not al_truthy(xal_mod_has_forms_p(forms))):
        return cons(True, forms)
    else:
        top_sym_tmap = xal_mod_collect_body_tnames(forms, {})
        return xal_let_ok(
            (col(xal_mod_collect_loop(forms, top_sym_tmap, {}, None, {}, {}, {})))(_cyc(xal_mod_check_cycles(al_at(col, 1), al_at(col, 0)))),
            (
                lambda env0:
                    xal_mod_rw_top_list(forms, env0, None, None)
            )([None, al_at(col, 2), al_at(col, 3), al_at(col, 4), {}, {}, al_at(col, 0), None, al_at(col, 3)])
        )

# True for an exact borrow head name (lowercased), never a prefix: `&rest` and `&open` are not borrows.
def xal_t18c_lean_bor_head_p(s) -> bool:
    return (
        stringp(s) and
        (
            al_equal(s, "&vec") or
            (
                al_equal(s, "&map") or
                (
                    al_equal(s, "&record") or
                    (
                        al_equal(s, "&strbuf") or
                        (
                            al_equal(s, "&i64-vec") or
                            (
                                al_equal(s, "&f64-vec") or
                                (al_equal(s, "&f32-vec") or (al_equal(s, "&i32-vec") or al_equal(s, "&u8-vec")))
                            )
                        )
                    )
                )
            )
        )
    )

# The base type of a borrow type (`(&vec T)` -> `(vec T)`, `&strbuf` -> `strbuf`); any other type unchanged.
def xal_t18c_lean_erase_type(ty):
    if (symbolp(ty) and
        (not (ty is None)) and
        al_truthy(xal_t18c_lean_bor_head_p(string_downcase(str(ty))))):
        return string_to_symbol(al_sub(str(ty), 1, al_len(str(ty))))
    elif (pairp(ty) and
        symbolp(head(ty)) and
        (not (head(ty) is None)) and
        al_truthy(xal_t18c_lean_bor_head_p(string_downcase(str(head(ty)))))):
        return cons(string_to_symbol(al_sub(str(head(ty)), 1, al_len(str(head(ty))))), tail(ty))
    else:
        return ty

# Reverses `acc` in front of an (improper) tail.
def xal_t18c_lean_rev_tail(acc, tail_2):
    if (acc is None):
        return tail_2
    else:
        return xal_t18c_lean_rev_tail(tail(acc), cons(head(acc), tail_2))

# A parameter list with the top-level type of every `(name Type ...)` parameter erased.
def xal_t18c_lean_erase_params(ps, acc):
    if (not pairp(ps)):
        return xal_t18c_lean_rev_tail(acc, ps)
    else:
        p = head(ps)
        return xal_t18c_lean_erase_params(tail(ps), cons(
            (
                cons(head(p), cons(xal_t18c_lean_erase_type(head(tail(p))), tail(tail(p))))
                if (pairp(p) and pairp(tail(p)))
                else p
            ),
            acc
        ))

# One top-level form with borrow parameter types erased (`def` / `def-` and long forms; `module` bodies).
def xal_t18c_lean_erase_form(f):
    if (not (pairp(f) and symbolp(head(f)) and (not (head(f) is None)) and pairp(tail(f)))):
        return f
    else:
        h = string_downcase(str(head(f)))
        if ((al_equal(h, "def") or
                al_equal(h, "def-") or
                al_equal(h, "defun") or
                al_equal(h, "defun-local")) and
            pairp(tail(tail(f)))):
            return cons(
                head(f),
                cons(
                    head(tail(f)),
                    cons(xal_t18c_lean_erase_params(head(tail(tail(f))), None), tail(tail(tail(f))))
                )
            )
        elif al_equal(h, "module"):
            return cons(head(f), cons(head(tail(f)), xal_t18c_lean_erase_forms(tail(tail(f)), None)))
        else:
            return f

# Every top-level form with borrow parameter types erased.
def xal_t18c_lean_erase_forms(forms, acc):
    if (not pairp(forms)):
        return xal_t18c_lean_rev_tail(acc, forms)
    else:
        return xal_t18c_lean_erase_forms(tail(forms), cons(xal_t18c_lean_erase_form(head(forms)), acc))

# Self-test source using `&` borrow parameters (`bor` t) or the same program with plain base types (`bor` nil).
def xal_t18c_lean_st_src(bor: bool) -> str:
    return ("(def rd ((v " + ("(&vec i64)" if al_truthy(bor) else "(vec i64)") + ") (m " + ("(&map str i64)" if al_truthy(bor) else "(map str i64)") + ")) -> i64\n" + "  (+ (len v) (map-get-or m \"k\" 0)))\n" + "(def- tot ((v " + ("(&vec i64)" if al_truthy(bor) else "(vec i64)") + ") (i i64) (acc i64)) -> i64\n" + "  (if (>= i (len v)) acc (tot v (+ i 1) (+ acc 1))))\n")

# Wave-T18 self-check: extracting a program with `&` borrow parameters gives byte-identical Lean to the same program
# with plain base types (the erasure is exact), and a borrow type outside a parameter fails closed.
# !caps: !io
def xal_st_t18c_lean_erasure() -> bool:
    pb = xal_parse_lisp_guarded(xal_t18c_lean_st_src(True))
    pp = xal_parse_lisp_guarded(xal_t18c_lean_st_src(None))
    pf = xal_parse_lisp_guarded("(struct S (a (&vec i64)))\n(def f ((s S)) -> i64 1)\n")
    ok = (
        (
            (
                (
                    lambda ok1, r1, _d1, _l1:
                        (
                            lambda ok2, r2, _d2, _l2:
                                (
                                    lambda ok3, _r3, _d3, _l3:
                                        (
                                            ((al_equal(r1, r2) and al_bool((ok3 is None))) if al_truthy(ok2) else None)
                                            if al_truthy(ok1)
                                            else None
                                        )
                                )(*(xal_translate_program_roots(xal_t18c_lean_erase_forms(tail(pf), None), "T18c", None, None)))
                        )(*(xal_translate_program_roots(tail(pp), "T18c", None, None)))
                )(*(xal_translate_program_roots(xal_t18c_lean_erase_forms(tail(pb), None), "T18c", None, None)))
                if al_truthy(head(pf))
                else None
            )
            if al_truthy(head(pp))
            else None
        )
        if al_truthy(head(pb))
        else None
    )
    print((("[PASS] " if al_truthy(ok) else "[FAIL] ") + "Wave-T18 & borrow erasure: borrow program extracts byte-identically to its base-type twin; a borrow field fails closed"))
    return ok

