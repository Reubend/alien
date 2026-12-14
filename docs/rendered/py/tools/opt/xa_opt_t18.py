# [Alien pure view (python) | 37 fns, 0 structs | 0 effectful]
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
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# True when `pat` is a `(record ...)` pattern form.
def xao_t18_rec_pat_p(pat) -> bool:
    return (
        (
            (
                al_equal(string_downcase(str(head(pat))), "record")
                if al_truthy(xao_non_nil_sym_p(head(pat)))
                else None
            )
            if al_truthy(xao_proper_list_p(pat))
            else None
        )
        if pairp(pat)
        else None
    )

# True when `pat` is a `(: ...)` type pattern form.
def xao_t18_ty_pat_p(pat) -> bool:
    return (
        (
            (
                al_equal(string_downcase(str(head(pat))), ":")
                if al_truthy(xao_non_nil_sym_p(head(pat)))
                else None
            )
            if al_truthy(xao_proper_list_p(pat))
            else None
        )
        if pairp(pat)
        else None
    )

# True when `x` is the keyword symbol `:opt` (case-insensitive).
def xao_t18_opt_kw_p(x) -> bool:
    return (al_equal(string_downcase(str(x)), ":opt") if al_truthy(xao_non_nil_sym_p(x)) else None)

# True when `x` is a keyword symbol (`:foo`, length >= 2).
def xao_t18_kw_sym_p(x) -> bool:
    return (
        (lambda s: (al_bool((al_len(s) > 1)) and al_bool(al_num_eq(al_at(s, 0), 58))))(str(x))
        if al_truthy(xao_non_nil_sym_p(x))
        else None
    )

# Extracts the bound variable symbol from a pun key `:host` -> `host`, or nil for `:_`/`:t`/`:nil`.
def xao_t18_pun_sym(k):
    if (not al_truthy(xao_t18_kw_sym_p(k))):
        return None
    else:
        ks = str(k)
        bstr = al_sub(ks, 1, al_len(ks))
        blow = string_downcase(bstr)
        if (al_equal(blow, "_") or al_equal(blow, "t") or al_equal(blow, "nil")):
            return None
        else:
            return string_to_symbol(bstr)

# True when `x` is a valid non-nil, non-t, non-keyword variable symbol for binding forms.
def xao_t18_valid_var_sym_p(x) -> bool:
    if ((not al_truthy(xao_non_nil_sym_p(x))) or al_eq(x, True)):
        return None
    else:
        s = string_downcase(str(x))
        return (
            al_bool((not al_equal(s, "nil"))) and
            (al_bool((not al_equal(s, "t"))) and al_bool((not al_truthy(xao_t18_kw_sym_p(x)))))
        )

# Collects bound variables from `(record fpat ... [&open])` args: puns, sub-pattern binders, and default binders
# (never keys, `:opt`, `&open`, or default expressions).
def xao_t18_collect_rec_pat_vars(args, acc):
    if (not pairp(args)):
        return acc
    else:
        el = head(args)
        return xao_t18_collect_rec_pat_vars(tail(args), (
            (
                lambda n:
                    ((lambda bs: (acc if (bs is None) else cons(bs, acc)))(xao_t18_pun_sym(head(el))) if al_num_eq(n, 1) else (xao_collect_match_subpat_vars(head(tail(el)), acc) if (al_num_eq(n, 2) and (not al_truthy(xao_t18_opt_kw_p(head(tail(el)))))) else (xao_collect_match_subpat_vars(nth(2, el), acc) if (al_num_eq(n, 3) and al_truthy(xao_t18_opt_kw_p(head(tail(el))))) else ((
                        lambda bx:
                            (
                                lambda blow:
                                    (
                                        acc
                                        if (al_equal(blow, "_") or al_equal(blow, "t") or al_equal(blow, "nil"))
                                        else cons(bx, acc)
                                    )
                            )(string_downcase(str(bx)))
                    )(nth(2, el)) if (al_num_eq(n, 4) and
                        al_truthy(xao_t18_opt_kw_p(head(tail(el)))) and
                        al_truthy(xao_non_nil_sym_p(nth(2, el)))) else acc))))
            )(xao_proper_list_len(el))
            if (pairp(el) and al_truthy(xao_proper_list_p(el)))
            else acc
        ))

# Collects every record default expression nested inside `pat`, skipping quoted data, types in `(: p T)`, and keys.
def xao_t18_collect_pat_dflts(pat, acc):
    if (not (pairp(pat) and al_truthy(xao_proper_list_p(pat)) and al_truthy(xao_non_nil_sym_p(head(pat))))):
        return acc
    elif (al_eq(head(pat), sym("quote")) or al_eq(head(pat), sym("__xa_vec_lit"))):
        return acc
    elif al_truthy(xao_t18_ty_pat_p(pat)):
        if (pairp(tail(pat)) and pairp(tail(tail(pat)))):
            return xao_t18_collect_pat_dflts(head(tail(pat)), acc)
        else:
            return acc
    elif al_truthy(xao_t18_rec_pat_p(pat)):
        return xao_t18_collect_rec_dflts(tail(pat), acc)
    else:
        return xao_t18_collect_pats_dflts(tail(pat), acc)

# Helper collecting default expressions from record field patterns.
# local
def xao_t18_collect_rec_dflts(args, acc):
    if (not pairp(args)):
        return acc
    else:
        el = head(args)
        return xao_t18_collect_rec_dflts(tail(args), (
            (
                lambda n:
                    (xao_t18_collect_pat_dflts(head(tail(el)), acc) if (al_num_eq(n, 2) and (not al_truthy(xao_t18_opt_kw_p(head(tail(el)))))) else (xao_t18_collect_pat_dflts(nth(2, el), acc) if (al_num_eq(n, 3) and al_truthy(xao_t18_opt_kw_p(head(tail(el))))) else (cons(nth(3, el), acc) if (al_num_eq(n, 4) and al_truthy(xao_t18_opt_kw_p(head(tail(el))))) else acc)))
            )(xao_proper_list_len(el))
            if (pairp(el) and al_truthy(xao_proper_list_p(el)))
            else acc
        ))

# Helper collecting default expressions across a list of sub-patterns.
# local
def xao_t18_collect_pats_dflts(ps, acc):
    if (not pairp(ps)):
        return acc
    else:
        return xao_t18_collect_pats_dflts(tail(ps), xao_t18_collect_pat_dflts(head(ps), acc))

# Verifies every binding in a multi-binding `if-some`/`when-some` list has a valid variable symbol.
# local
def xao_t18_some_bnds_vars_ok_p(bnds) -> bool:
    if (bnds is None):
        return True
    else:
        b = head(bnds)
        v = xao_bind_var_sym(b)
        if al_truthy(xao_t18_valid_var_sym_p(v)):
            return xao_t18_some_bnds_vars_ok_p(tail(bnds))
        else:
            return None

# Parses `(if-some bnds then [else])` or `(when-some bnds body ...)` into
# `#(is-single norm-bnds body-list has-else else-expr)`, or nil if malformed.
def xao_t18_parse_some(expr, tctx):
    if (not (pairp(expr) and
        al_truthy(xao_proper_list_p(expr)) and
        al_truthy(xao_non_nil_sym_p(head(expr))))):
        return None
    else:
        hd = head(expr)
        is_if = al_eq(hd, sym("if-some"))
        is_wh = al_eq(hd, sym("when-some"))
        args = tail(expr)
        n = xao_proper_list_len(args)
        if (not (al_truthy(is_if) or al_truthy(is_wh))):
            return None
        elif (al_truthy(is_if) and ((n < 2) or (n > 3))):
            return None
        elif (al_truthy(is_wh) and (n < 2)):
            return None
        else:
            bnds = head(args)
            if (not (pairp(bnds) and al_truthy(xao_proper_list_p(bnds)))):
                return None
            else:
                nb = ((
                    cons(True, [[head(bnds), head(tail(bnds))]])
                    if (al_num_eq(xao_proper_list_len(bnds), 2) and al_truthy(xao_t18_valid_var_sym_p(head(bnds))))
                    else None
                ) if symbolp(head(bnds)) else ((
                    cons(None, bnds)
                    if (al_truthy(xao_valid_let_binds_with_p(bnds, None, tctx)) and
                        al_truthy(xao_t18_some_bnds_vars_ok_p(bnds)))
                    else None
                ) if pairp(head(bnds)) else None))
                if (nb is None):
                    return None
                elif al_truthy(is_if):
                    return [
                        head(nb),
                        tail(nb),
                        [head(tail(args))],
                        al_bool(al_num_eq(n, 3)),
                        (nth(2, args) if al_num_eq(n, 3) else None)
                    ]
                else:
                    return [head(nb), tail(nb), tail(args), None, None]

# Parses `(if-match pat e then [else])` or `(when-match pat e body ...)` into
# `#(pat e body-list has-else else-expr)`, or nil if malformed.
def xao_t18_parse_ifmatch(expr):
    if (not (pairp(expr) and
        al_truthy(xao_proper_list_p(expr)) and
        al_truthy(xao_non_nil_sym_p(head(expr))))):
        return None
    else:
        hd = head(expr)
        is_if = al_eq(hd, sym("if-match"))
        is_wh = al_eq(hd, sym("when-match"))
        args = tail(expr)
        n = xao_proper_list_len(args)
        if (not (al_truthy(is_if) or al_truthy(is_wh))):
            return None
        elif (al_truthy(is_if) and ((n < 3) or (n > 4))):
            return None
        elif (al_truthy(is_wh) and (n < 3)):
            return None
        elif al_truthy(is_if):
            return [
                head(args),
                head(tail(args)),
                [nth(2, args)],
                al_bool(al_num_eq(n, 4)),
                (nth(3, args) if al_num_eq(n, 4) else None)
            ]
        else:
            return [head(args), head(tail(args)), tail(tail(args)), None, None]

# Pushes record default expressions from `pat` onto `xao-improper-loop`'s worklist at depth 0.
def xao_t18_improper_push_pat(pat, stk):
    return xao_improper_push(xao_t18_collect_pat_dflts(pat, None), 0, stk)

# Validates `->>` steps inside record pattern default expressions of `pat`.
def xao_t18_check_thread_pat(pat, macros: Any):
    return xao_check_thread_list(xao_t18_collect_pat_dflts(pat, None), macros)

# Validates `->>` steps across `if-some`/`when-some` initializers and branch bodies.
def xao_t18_check_thread_some(args, macros: Any):
    if (not (pairp(args) and pairp(tail(args)))):
        return None
    else:
        bnds = head(args)
        err = (None if (not (pairp(bnds) and al_truthy(xao_proper_list_p(bnds)))) else ((xao_check_thread_expr(head(tail(bnds)), macros) if pairp(tail(bnds)) else None) if symbolp(head(bnds)) else xao_check_thread_bnds(bnds, macros)))
        if (err is None):
            return xao_check_thread_list(tail(args), macros)
        else:
            return err

# Validates `->>` steps across `if-match`/`when-match` scrutinee, pattern defaults, and branch bodies.
def xao_t18_check_thread_ifmatch(args, macros: Any):
    if (not (pairp(args) and pairp(tail(args)))):
        return None
    else:
        e0 = xao_t18_check_thread_pat(head(args), macros)
        if (not (e0 is None)):
            return e0
        else:
            e1 = xao_check_thread_expr(head(tail(args)), macros)
            if (e1 is None):
                return xao_check_thread_list(tail(tail(args)), macros)
            else:
                return e1

# Pushes record defaults inside `pat` paired with enclosing `sh` onto the purity worklist.
def xao_t18_push_pat_dflts_sh(pat, sh, stk):
    return xao_push_exprs_sh(xao_t18_collect_pat_dflts(pat, None), sh, stk)

# Purity worklist expansion for `if-some`/`when-some` (sequential binders over then/body; enclosing `sh` for else).
def xao_t18_push_some_sh(expr, sh, rem, tctx):
    sp = xao_t18_parse_some(expr, tctx)
    if (sp is None):
        return None
    else:
        __th_1 = (cons(cons(al_at(sp, 4), sh), rem) if al_truthy(al_at(sp, 3)) else rem)
        __th_2 = xao_push_letstar_sh(al_at(sp, 1), sh, al_at(sp, 2), __th_1)
        return cons(True, __th_2)

# Purity worklist expansion for `if-match`/`when-match` (pat binders over then/body; enclosing `sh` for e, defaults, else).
def xao_t18_push_ifmatch_sh(expr, sh, rem):
    sp = xao_t18_parse_ifmatch(expr)
    if (sp is None):
        return None
    else:
        pat = al_at(sp, 0)
        pvars = xao_collect_match_pat_vars(pat, None)
        csh = xao_shadow_add_syms(pvars, sh)
        __th_1 = (cons(cons(al_at(sp, 4), sh), rem) if al_truthy(al_at(sp, 3)) else rem)
        __th_2 = xao_push_exprs_sh(al_at(sp, 2), csh, __th_1)
        __th_3 = xao_t18_push_pat_dflts_sh(pat, sh, __th_2)
        __th_4 = cons(cons(al_at(sp, 1), sh), __th_3)
        return cons(True, __th_4)

# Walks a `(record ...)` pattern in `xao-pat-walk`: puns and default binders taint as `'num`; sub-patterns walk with
# unknown field type (fail-closed); keys and default expressions are never binders.
def xao_t18_pat_walk_rec(args, ctors, aliases, acc):
    if (not pairp(args)):
        return acc
    else:
        el = head(args)
        return xao_t18_pat_walk_rec(tail(args), ctors, aliases, (
            (
                lambda n:
                    ((
                        lambda bs:
                            (acc if (bs is None) else xao_pat_acc_put(acc, bs, sym("num")))
                    )(xao_t18_pun_sym(head(el))) if al_num_eq(n, 1) else (xao_pat_walk(head(tail(el)), None, None, None, None, ctors, aliases, acc) if (al_num_eq(n, 2) and (not al_truthy(xao_t18_opt_kw_p(head(tail(el)))))) else (xao_pat_walk(nth(2, el), None, None, None, None, ctors, aliases, acc) if (al_num_eq(n, 3) and al_truthy(xao_t18_opt_kw_p(head(tail(el))))) else ((
                        lambda bx:
                            (
                                lambda blow:
                                    (
                                        acc
                                        if (al_equal(blow, "_") or al_equal(blow, "t") or al_equal(blow, "nil"))
                                        else xao_pat_acc_put(acc, bx, sym("num"))
                                    )
                            )(string_downcase(str(bx)))
                    )(nth(2, el)) if (al_num_eq(n, 4) and
                        al_truthy(xao_t18_opt_kw_p(head(tail(el)))) and
                        al_truthy(xao_non_nil_sym_p(nth(2, el)))) else acc))))
            )(xao_proper_list_len(el))
            if (pairp(el) and al_truthy(xao_proper_list_p(el)))
            else acc
        ))

# Walks a `(: p T)` pattern in `xao-pat-walk`: only `p` is walked (under type `T`); `T` is never a binder.
def xao_t18_pat_walk_ty(args, ctors, aliases, acc):
    if (pairp(args) and pairp(tail(args)) and (tail(tail(args)) is None)):
        return xao_pat_walk(head(args), head(tail(args)), aliases, None, None, ctors, aliases, acc)
    else:
        return acc

# Pushes record defaults inside `pat` paired with enclosing `iv0` onto the taint worklist.
def xao_t18_taint_push_pat_dflts(pat, iv0, stk):
    return xao_taint_push_list(xao_t18_collect_pat_dflts(pat, None), iv0, stk)

# Pushes `if-some`/`when-some` initializers, then/body, and optional else onto the taint worklist.
def xao_t18_taint_push_some(e, shadow, iv, tctx, rem):
    sp = xao_t18_parse_some(e, tctx)
    if (sp is None):
        return cons(cons(head(e), iv), cons(cons(tail(e), iv), rem))
    else:
        bnds = al_at(sp, 1)
        body = al_at(sp, 2)
        all_es = (cons(al_at(sp, 4), body) if al_truthy(al_at(sp, 3)) else body)
        muts = xao_collect_setq_vars_list(all_es, xao_binds_rhs_setq_syms(bnds, None))
        iv0 = xao_intvars_del_mut_syms(muts, iv)
        stk0 = (cons(cons(al_at(sp, 4), iv0), rem) if al_truthy(al_at(sp, 3)) else rem)
        return xao_taint_push_letstar(bnds, body, shadow, iv0, muts, tctx, stk0)

# Pushes `if-match`/`when-match` scrutinee, defaults, then/body, and optional else onto the taint worklist.
def xao_t18_taint_push_ifmatch(e, shadow, iv, tctx, rem):
    sp = xao_t18_parse_ifmatch(e)
    if (sp is None):
        return cons(cons(head(e), iv), cons(cons(tail(e), iv), rem))
    else:
        pat = al_at(sp, 0)
        scrut = al_at(sp, 1)
        scrut_k = xao_scrutinee_pvar_kind_ctx(
            scrut,
            xao_expr_may_be_non_int_ctx_p(scrut, shadow, iv, tctx),
            shadow,
            iv,
            tctx
        )
        iv0 = xao_intvars_del_mut_syms(xao_collect_setq_vars(scrut, None), iv)
        civ = xao_match_clause_iv(pat, scrut, scrut_k, shadow, iv0, tctx)
        __th_1 = (cons(cons(al_at(sp, 4), iv0), rem) if al_truthy(al_at(sp, 3)) else rem)
        __th_2 = xao_taint_push_list(al_at(sp, 2), civ, __th_1)
        __th_3 = xao_t18_taint_push_pat_dflts(pat, iv0, __th_2)
        return cons(cons(scrut, iv), __th_3)

# Non-int branch push for `if-some`/`when-some` (`when-some` and 2-arg `if-some` may return nil, hence non-int).
def xao_t18_ni_push_some(e, sh, iv, tctx, rem):
    sp = xao_t18_parse_some(e, tctx)
    if ((sp is None) or (not al_truthy(al_at(sp, 3)))):
        return cons(None, None)
    else:
        bnds = al_at(sp, 1)
        then_e = head(al_at(sp, 2))
        else_e = al_at(sp, 4)
        muts = xao_collect_setq_vars_list([then_e, else_e], xao_binds_rhs_setq_syms(bnds, None))
        iv0 = xao_intvars_del_mut_syms(muts, iv)
        bsh, biv = xao_letstar_final_envs_ctx(bnds, sh, iv0, muts, tctx)
        return cons(True, cons([then_e, bsh, biv], cons([else_e, sh, iv0], rem)))

# Non-int branch push for `if-match`/`when-match` (`when-match` and 3-arg `if-match` may return nil, hence non-int).
def xao_t18_ni_push_ifmatch(e, sh, iv, tctx, rem):
    sp = xao_t18_parse_ifmatch(e)
    if ((sp is None) or (not al_truthy(al_at(sp, 3)))):
        return cons(None, None)
    else:
        pat = al_at(sp, 0)
        scrut = al_at(sp, 1)
        then_e = head(al_at(sp, 2))
        else_e = al_at(sp, 4)
        scrut_k = xao_scrutinee_pvar_kind_ctx(scrut, xao_expr_may_be_non_int_ctx_p(scrut, sh, iv, tctx), sh, iv, tctx)
        iv0 = xao_intvars_del_mut_syms(xao_collect_setq_vars(scrut, None), iv)
        pvars = xao_collect_match_pat_vars(pat, None)
        csh = xao_shadow_add_syms(pvars, sh)
        civ = xao_match_clause_iv(pat, scrut, scrut_k, sh, iv0, tctx)
        return cons(True, cons([then_e, csh, civ], cons([else_e, sh, iv0], rem)))

# Depth-bounded pattern default optimizer (capped at depth 256 so hostile deep patterns stay untouched without stack overflow).
def xao_t18_opt_pat_d(pat, laws, max_iters: int, node_cap: int, impure_fns, shadow, int_vars, has_setq: bool, epset, depth: int):
    if (depth >= 256):
        return (pat, True, None, None)
    elif (not (pairp(pat) and al_truthy(xao_proper_list_p(pat)) and al_truthy(xao_non_nil_sym_p(head(pat))))):
        return (pat, True, None, None)
    elif (al_eq(head(pat), sym("quote")) or al_eq(head(pat), sym("__xa_vec_lit"))):
        return (pat, True, None, None)
    elif al_truthy(xao_t18_ty_pat_p(pat)):
        if (pairp(tail(pat)) and pairp(tail(tail(pat)))):
            op, ok, chg, certs = xao_t18_opt_pat_d(head(tail(pat)), laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, al_wrap((depth + 1)))
            return ((cons(head(pat), cons(op, tail(tail(pat)))) if al_truthy(chg) else pat), ok, chg, certs)
        else:
            return (pat, True, None, None)
    elif al_truthy(xao_t18_rec_pat_p(pat)):
        oflds, ok, chg, certs = xao_t18_opt_rec_fields(tail(pat), laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, al_wrap((depth + 1)), None, None, True, None)
        return ((cons(head(pat), oflds) if al_truthy(chg) else pat), ok, chg, certs)
    else:
        osubs, ok, chg, certs = xao_t18_opt_pat_list(tail(pat), laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, al_wrap((depth + 1)), None, None, True, None)
        return ((cons(head(pat), osubs) if al_truthy(chg) else pat), ok, chg, certs)

# Optimizes ONLY default expressions `dflt` inside `(:k :opt x dflt)` anywhere in `pat`, using the enclosing
# `shadow` and `int-vars`; never rewrites inside `T` of `(: p T)`, record keys, or binders.
def xao_t18_opt_pat(pat, laws, max_iters: int, node_cap: int, impure_fns, shadow, int_vars, has_setq: bool, epset):
    return xao_t18_opt_pat_d(pat, laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, 0)

# Helper optimizing default expressions and nested sub-patterns across `(record ...)` field patterns.
# local
def xao_t18_opt_rec_fields(xs, laws, max_iters: int, node_cap: int, impure_fns, shadow, int_vars, has_setq: bool, epset, depth: int, acc, certs, all_ok: bool, any_chg: bool):
    if (xs is None):
        return (reverse(acc), all_ok, any_chg, certs)
    else:
        el = head(xs)
        nel, ok, chg, lcerts = (
    (
        lambda n:
            ((
                lambda op, ok1, chg1, cs1:
                    (([head(el), op] if al_truthy(chg1) else el), ok1, chg1, cs1)
            )(*(xao_t18_opt_pat_d(head(tail(el)), laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, depth))) if (al_num_eq(n, 2) and (not al_truthy(xao_t18_opt_kw_p(head(tail(el)))))) else ((
                lambda op, ok1, chg1, cs1:
                    (([head(el), head(tail(el)), op] if al_truthy(chg1) else el), ok1, chg1, cs1)
            )(*(xao_t18_opt_pat_d(nth(2, el), laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, depth))) if (al_num_eq(n, 3) and al_truthy(xao_t18_opt_kw_p(head(tail(el))))) else ((
                lambda od, _ds, ok1, chg1, pc1:
                    (([head(el), head(tail(el)), nth(2, el), od] if al_truthy(chg1) else el), ok1, chg1, ([pc1] if al_truthy(chg1) else None))
            )(*(xao_optimize_expr_rec_d(
                    nth(3, el),
                    laws,
                    max_iters,
                    node_cap,
                    impure_fns,
                    shadow,
                    int_vars,
                    has_setq,
                    epset,
                    depth
                ))) if (al_num_eq(n, 4) and al_truthy(xao_t18_opt_kw_p(head(tail(el))))) else (el, True, None, None))))
    )(xao_proper_list_len(el))
    if (pairp(el) and al_truthy(xao_proper_list_p(el)))
    else (el, True, None, None)
)
        return xao_t18_opt_rec_fields(tail(xs), laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, depth, cons(nel, acc), xao_append_fast(lcerts, certs), (ok if al_truthy(all_ok) else None), (any_chg if al_truthy(any_chg) else chg))

# Helper mapping `xao-t18-opt-pat-d` across sub-patterns of a compound pattern.
# local
def xao_t18_opt_pat_list(xs, laws, max_iters: int, node_cap: int, impure_fns, shadow, int_vars, has_setq: bool, epset, depth: int, acc, certs, all_ok: bool, any_chg: bool):
    if (xs is None):
        return (reverse(acc), all_ok, any_chg, certs)
    else:
        op, ok, chg, lcerts = xao_t18_opt_pat_d(head(xs), laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, depth)
        return xao_t18_opt_pat_list(tail(xs), laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, depth, cons(op, acc), xao_append_fast(lcerts, certs), (ok if al_truthy(all_ok) else None), (any_chg if al_truthy(any_chg) else chg))

# Optimizes `(if-some bnds then [else])` or `(when-some bnds body ...)` with sequential binder scoping.
def xao_t18_opt_some(hd, expr, laws, max_iters: int, node_cap: int, impure_fns, shadow, int_vars, has_setq: bool, epset, depth: int):
    sp = xao_t18_parse_some(expr, epset)
    if (sp is None):
        return (expr, None, True, None, None)
    else:
        is_single = al_at(sp, 0)
        bnds = al_at(sp, 1)
        body = al_at(sp, 2)
        has_else = al_at(sp, 3)
        else_e = al_at(sp, 4)
        all_es = (cons(else_e, body) if al_truthy(has_else) else body)
        muts = (
            xao_collect_setq_vars_list(all_es, xao_binds_rhs_setq_syms(bnds, None))
            if al_truthy(has_setq)
            else None
        )
        iv0 = (int_vars if (muts is None) else xao_intvars_del_mut_syms(muts, int_vars))
        obnds, bsh, biv, binfo = xao_opt_letstar_bindings(
    bnds,
    laws,
    max_iters,
    node_cap,
    impure_fns,
    shadow,
    iv0,
    has_setq,
    epset,
    muts,
    depth,
    None,
    None,
    True,
    None
)
        ok1 = al_at(binfo, 0)
        chg1 = al_at(binfo, 1)
        bcerts = al_at(binfo, 2)
        obody, ok2, chg2, body_certs = xao_opt_expr_list_d(
    body,
    laws,
    max_iters,
    node_cap,
    impure_fns,
    bsh,
    biv,
    has_setq,
    epset,
    depth,
    None,
    None,
    True,
    None
)
        oelse, ok3, chg3, ecert = (
    (
        lambda oe, _es, okc, chgc, epc:
            (oe, okc, chgc, [epc])
    )(*(xao_optimize_expr_rec_d(
            else_e,
            laws,
            max_iters,
            node_cap,
            impure_fns,
            shadow,
            iv0,
            has_setq,
            epset,
            depth
        )))
    if al_truthy(has_else)
    else (None, True, None, None)
)
        anyc = (chg1 if al_truthy(chg1) else (chg2 if al_truthy(chg2) else chg3))
        rbnds = (head(obnds) if al_truthy(is_single) else obnds)
        tail_2 = ([head(obody), oelse] if al_truthy(has_else) else obody)
        out = (cons(hd, cons(rbnds, tail_2)) if al_truthy(anyc) else expr)
        certs = xao_append_fast(xao_bcerts_pcerts(bcerts, None), xao_append_fast(body_certs, ecert))
        return (out, None, ((ok3 if al_truthy(ok2) else None) if al_truthy(ok1) else None), anyc, ([sym("opaque"), certs] if al_truthy(anyc) else None))

# Optimizes `(if-match pat e then [else])` or `(when-match pat e body ...)` with pattern scoping over then/body only.
def xao_t18_opt_ifmatch(hd, expr, laws, max_iters: int, node_cap: int, impure_fns, shadow, int_vars, has_setq: bool, epset, depth: int):
    sp = xao_t18_parse_ifmatch(expr)
    if (sp is None):
        return (expr, None, True, None, None)
    else:
        pat = al_at(sp, 0)
        scrut = al_at(sp, 1)
        body = al_at(sp, 2)
        has_else = al_at(sp, 3)
        else_e = al_at(sp, 4)
        oscrut, _ss, ok0, chg0, spc = xao_optimize_expr_rec_d(
    scrut,
    laws,
    max_iters,
    node_cap,
    impure_fns,
    shadow,
    int_vars,
    has_setq,
    epset,
    depth
)
        scrut_k = xao_scrutinee_pvar_kind_ctx(
            scrut,
            xao_expr_may_be_non_int_ctx_p(scrut, shadow, int_vars, epset),
            shadow,
            int_vars,
            epset
        )
        iv0 = xao_drop_setq_iv(scrut, has_setq, int_vars)
        opat, ok1, chg1, pcerts = xao_t18_opt_pat_d(pat, laws, max_iters, node_cap, impure_fns, shadow, iv0, has_setq, epset, depth)
        iv1 = xao_drop_setq_iv_list(xao_t18_collect_pat_dflts(pat, None), has_setq, iv0)
        pvars = xao_collect_match_pat_vars(pat, None)
        csh = xao_shadow_add_syms(pvars, shadow)
        civ = xao_match_clause_iv(pat, scrut, scrut_k, shadow, iv1, epset)
        obody, ok2, chg2, bcerts = xao_opt_expr_list_d(
    body,
    laws,
    max_iters,
    node_cap,
    impure_fns,
    csh,
    civ,
    has_setq,
    epset,
    depth,
    None,
    None,
    True,
    None
)
        oelse, ok3, chg3, ecert = (
    (
        lambda oe, _es, okc, chgc, epc:
            (oe, okc, chgc, [epc])
    )(*(xao_optimize_expr_rec_d(
            else_e,
            laws,
            max_iters,
            node_cap,
            impure_fns,
            shadow,
            iv0,
            has_setq,
            epset,
            depth
        )))
    if al_truthy(has_else)
    else (None, True, None, None)
)
        anyc = (
            chg0
            if al_truthy(chg0)
            else (chg1 if al_truthy(chg1) else (chg2 if al_truthy(chg2) else chg3))
        )
        tail_2 = ([head(obody), oelse] if al_truthy(has_else) else obody)
        out = (cons(hd, cons(opat, cons(oscrut, tail_2))) if al_truthy(anyc) else expr)
        certs = cons(spc, xao_append_fast(pcerts, xao_append_fast(bcerts, ecert)))
        return (out, None, (((ok3 if al_truthy(ok2) else None) if al_truthy(ok1) else None) if al_truthy(ok0) else None), anyc, ([sym("opaque"), certs] if al_truthy(anyc) else None))

# Verifies that two patterns `p1` and `p2` differ ONLY in one record default expression, justified in enclosing `shadow`/`int-vars`.
def xao_t18_vstep_pat(p1, p2, rule_name, dir, law_map, impure_fns, shadow, int_vars, tctx) -> bool:
    if al_equal(p1, p2):
        return None
    elif (not (pairp(p1) and
        pairp(p2) and
        al_truthy(xao_proper_list_p(p1)) and
        al_truthy(xao_proper_list_p(p2)) and
        al_truthy(xao_non_nil_sym_p(head(p1))) and
        al_eq(head(p1), head(p2)) and
        al_truthy(xao_list_len_eq(p1, xao_proper_list_len(p2))))):
        return None
    elif (al_eq(head(p1), sym("quote")) or al_eq(head(p1), sym("__xa_vec_lit"))):
        return None
    elif al_truthy(xao_t18_ty_pat_p(p1)):
        return (
            (
                xao_t18_vstep_pat(head(tail(p1)), head(tail(p2)), rule_name, dir, law_map, impure_fns, shadow, int_vars, tctx)
                if al_equal(nth(2, p1), nth(2, p2))
                else None
            )
            if al_truthy(xao_list_len_eq(p1, 3))
            else None
        )
    elif al_truthy(xao_t18_rec_pat_p(p1)):
        d = xao_find_single_diff_loop(tail(p1), tail(p2), None)
        return (
            xao_t18_vstep_rec_field(head(tail(d)), tail(tail(d)), rule_name, dir, law_map, impure_fns, shadow, int_vars, tctx)
            if (not (d is None))
            else None
        )
    else:
        d = xao_find_single_diff_loop(tail(p1), tail(p2), None)
        return (
            xao_t18_vstep_pat(head(tail(d)), tail(tail(d)), rule_name, dir, law_map, impure_fns, shadow, int_vars, tctx)
            if (not (d is None))
            else None
        )

# Verifies a single-field difference in a `(record ...)` pattern: only sub-patterns or the default expression may differ
# (keys, `:opt`, and binders must match verbatim).
# local
def xao_t18_vstep_rec_field(f1, f2, rule_name, dir, law_map, impure_fns, shadow, int_vars, tctx) -> bool:
    if (not (pairp(f1) and
        pairp(f2) and
        al_truthy(xao_proper_list_p(f1)) and
        al_truthy(xao_proper_list_p(f2)) and
        al_truthy(xao_list_len_eq(f1, xao_proper_list_len(f2))) and
        al_equal(head(f1), head(f2)))):
        return None
    else:
        n = xao_proper_list_len(f1)
        if (al_num_eq(n, 2) and (not al_truthy(xao_t18_opt_kw_p(head(tail(f1)))))):
            return xao_t18_vstep_pat(head(tail(f1)), head(tail(f2)), rule_name, dir, law_map, impure_fns, shadow, int_vars, tctx)
        elif (al_num_eq(n, 3) and
            al_truthy(xao_t18_opt_kw_p(head(tail(f1)))) and
            al_equal(head(tail(f1)), head(tail(f2)))):
            return xao_t18_vstep_pat(nth(2, f1), nth(2, f2), rule_name, dir, law_map, impure_fns, shadow, int_vars, tctx)
        elif (al_num_eq(n, 4) and
            al_truthy(xao_t18_opt_kw_p(head(tail(f1)))) and
            al_equal(head(tail(f1)), head(tail(f2))) and
            al_equal(nth(2, f1), nth(2, f2))):
            return xao_verify_one_step_ctx_eff(
                nth(3, f1),
                nth(3, f2),
                rule_name,
                dir,
                law_map,
                impure_fns,
                shadow,
                int_vars,
                tctx
            )
        else:
            return None

# Congruence step verifier for `if-some` and `when-some` (bindings sequentially, then/body under final envs, else under enclosing envs).
def xao_t18_vstep_some(hd, from_, to, rule_name, dir, law_map, impure_fns, shadow, int_vars, tctx) -> bool:
    sp1 = xao_t18_parse_some(from_, tctx)
    sp2 = xao_t18_parse_some(to, tctx)
    if ((sp1 is None) or
        (sp2 is None) or
        (not al_eq(al_at(sp1, 0), al_at(sp2, 0))) or
        (not al_eq(al_at(sp1, 3), al_at(sp2, 3)))):
        return None
    else:
        b1 = al_at(sp1, 1)
        b2 = al_at(sp2, 1)
        bd1 = al_at(sp1, 2)
        bd2 = al_at(sp2, 2)
        has_else = al_at(sp1, 3)
        el1 = al_at(sp1, 4)
        el2 = al_at(sp2, 4)
        all_es = (cons(el1, bd1) if al_truthy(has_else) else bd1)
        muts = xao_collect_setq_vars_list(all_es, xao_binds_rhs_setq_syms(b1, None))
        iv0 = xao_intvars_del_mut_syms(muts, int_vars)
        if (al_equal(b1, b2) and al_equal(bd1, bd2) and al_truthy(has_else)):
            return xao_verify_one_step_ctx_eff(el1, el2, rule_name, dir, law_map, impure_fns, shadow, iv0, tctx)
        elif (al_equal(b1, b2) and al_equal(el1, el2)):
            bsh, biv = xao_letstar_final_envs_ctx(b1, shadow, iv0, muts, tctx)
            d = xao_find_single_diff_prefix(bd1, bd2, biv, None)
            return (
                (
                    lambda rec:
                        xao_verify_one_step_ctx_eff(
                            al_at(rec, 0),
                            al_at(rec, 1),
                            rule_name,
                            dir,
                            law_map,
                            impure_fns,
                            bsh,
                            al_at(rec, 2),
                            tctx
                        )
                )(tail(d))
                if (not (d is None))
                else None
            )
        elif (al_equal(bd1, bd2) and al_equal(el1, el2)):
            d = xao_find_letstar_bind_diff_ctx(b1, b2, shadow, iv0, muts, None, tctx)
            return (
                (
                    lambda rec:
                        xao_verify_one_step_ctx_eff(
                            al_at(rec, 0),
                            al_at(rec, 1),
                            rule_name,
                            dir,
                            law_map,
                            impure_fns,
                            al_at(rec, 2),
                            al_at(rec, 3),
                            tctx
                        )
                )(tail(d))
                if (not (d is None))
                else None
            )
        else:
            return None

# Congruence step verifier for `if-match` and `when-match`.
def xao_t18_vstep_ifmatch(hd, from_, to, rule_name, dir, law_map, impure_fns, shadow, int_vars, tctx) -> bool:
    sp1 = xao_t18_parse_ifmatch(from_)
    sp2 = xao_t18_parse_ifmatch(to)
    if ((sp1 is None) or (sp2 is None) or (not al_eq(al_at(sp1, 3), al_at(sp2, 3)))):
        return None
    else:
        p1 = al_at(sp1, 0)
        p2 = al_at(sp2, 0)
        s1 = al_at(sp1, 1)
        s2 = al_at(sp2, 1)
        bd1 = al_at(sp1, 2)
        bd2 = al_at(sp2, 2)
        has_else = al_at(sp1, 3)
        el1 = al_at(sp1, 4)
        el2 = al_at(sp2, 4)
        iv0 = xao_intvars_del_mut_syms(xao_collect_setq_vars(s1, None), int_vars)
        if (al_equal(p1, p2) and al_equal(bd1, bd2) and al_equal(el1, el2)):
            return xao_verify_one_step_ctx_eff(s1, s2, rule_name, dir, law_map, impure_fns, shadow, int_vars, tctx)
        elif (al_equal(s1, s2) and al_equal(bd1, bd2) and al_equal(el1, el2)):
            return xao_t18_vstep_pat(p1, p2, rule_name, dir, law_map, impure_fns, shadow, iv0, tctx)
        elif (al_equal(p1, p2) and al_equal(s1, s2) and al_equal(bd1, bd2) and al_truthy(has_else)):
            return xao_verify_one_step_ctx_eff(el1, el2, rule_name, dir, law_map, impure_fns, shadow, iv0, tctx)
        elif (al_equal(p1, p2) and al_equal(s1, s2) and al_equal(el1, el2)):
            pvars = xao_collect_match_pat_vars(p1, None)
            csh = xao_shadow_add_syms(pvars, shadow)
            iv1 = xao_intvars_del_mut_syms(xao_collect_setq_vars_list(xao_t18_collect_pat_dflts(p1, None), None), iv0)
            scrut_k = xao_scrutinee_pvar_kind_ctx(
                s1,
                xao_expr_may_be_non_int_ctx_p(s1, shadow, int_vars, tctx),
                shadow,
                int_vars,
                tctx
            )
            civ = xao_match_clause_iv(p1, s1, scrut_k, shadow, iv1, tctx)
            d = xao_find_single_diff_prefix(bd1, bd2, civ, None)
            return (
                (
                    lambda rec:
                        xao_verify_one_step_ctx_eff(
                            al_at(rec, 0),
                            al_at(rec, 1),
                            rule_name,
                            dir,
                            law_map,
                            impure_fns,
                            csh,
                            al_at(rec, 2),
                            tctx
                        )
                )(tail(d))
                if (not (d is None))
                else None
            )
        else:
            return None

