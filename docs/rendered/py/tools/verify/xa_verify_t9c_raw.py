# [Alien pure view (python) | 51 fns, 0 structs | 0 effectful]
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
def al_map_get_or(m, k, d):  # preserves nil values when key is present
    if not isinstance(m, dict): raise TypeError("map-get-or: expected map")
    return m[k] if k in m else d

# Declared parameter-type lists of plain defs and struct/data operations, keyed by lowercase name.
def xan_t9c_gt_pmap(gt):
    return al_at(gt, 10)

# Insert every symbol in `syms` (lowercased) into map `acc` mapped to `val`.
def xan_t9c_put_sym_keys(syms, val, acc):
    if (not pairp(syms)):
        return acc
    else:
        return xan_t9c_put_sym_keys(tail(syms), val, map_put(acc, xan_t9c_lc(head(syms)), val))

# True when any element of `xs` satisfies `xan-t9c-dynamic-ann-p`.
def xan_t9c_any_list_p(xs):
    if (not pairp(xs)):
        return None
    elif al_truthy(xan_t9c_dynamic_ann_p(head(xs))):
        return True
    else:
        return xan_t9c_any_list_p(tail(xs))

# Identifies dynamic slots for the tag-only fallback. xat9-audit checks structural compatibility first.
def xan_t9c_dynamic_ann_p(ann):
    if (symbolp(ann) and (not (ann is None)) and al_equal(xan_t9c_lc(ann), "any")):
        return True
    elif (not (pairp(ann) and
        al_truthy(xan_proper_list_p(ann)) and
        symbolp(head(ann)) and
        (not (head(ann) is None)))):
        return None
    else:
        h = xan_t9c_lc(head(ann))
        n = xan_proper_list_len(ann)
        if (al_num_eq(n, 2) and
            (al_equal(h, "list") or al_equal(h, "vec") or al_equal(h, "pvec") or al_equal(h, "?"))):
            return xan_t9c_dynamic_ann_p(nth(1, ann))
        elif (al_num_eq(n, 3) and al_equal(h, "vec") and numberp(nth(2, ann))):
            return xan_t9c_dynamic_ann_p(nth(1, ann))
        elif (al_num_eq(n, 3) and (al_equal(h, "pair") or al_equal(h, "map"))):
            return (xan_t9c_dynamic_ann_p(nth(2, ann)) if al_truthy(xan_t9c_dynamic_ann_p(nth(1, ann))) else None)
        elif ((n >= 3) and (al_equal(h, "fn") or al_equal(h, "function"))):
            return xan_t9c_dynamic_ann_p(nth(2, ann))
        elif al_equal(h, "or"):
            return xan_t9c_any_list_p(tail(ann))
        else:
            return None

# True when every caller type variable in `tvs` appears in `allowed`.
def xan_t9c_tvs_subset_p(tvs, allowed):
    if (tvs is None):
        return True
    elif (not al_truthy(xan_type_member_p(head(tvs), allowed))):
        return None
    else:
        return xan_t9c_tvs_subset_p(tail(tvs), allowed)

# Lowercase name list of type-variable symbols `gtvs`.
def xan_t9c_tvs_lc(gtvs, acc):
    if (not pairp(gtvs)):
        return acc
    else:
        return xan_t9c_tvs_lc(tail(gtvs), cons(xan_t9c_lc(head(gtvs)), acc))

# True when symbol `s` matches one of the type-variable symbols in `gtvs` (case-insensitively).
def xan_t9c_sym_mem_lc_p(s, gtvs):
    return xan_type_member_p(xan_t9c_lc(s), xan_t9c_tvs_lc(gtvs, None))

# Checks a list of join-branch expressions `es`, returning `t` if they mix a caller-TV branch with a non-nil concrete branch.
def xan_t9c_mixed_arms_p(es, tvenv, gt, has_tv, has_conc):
    if (al_truthy(has_tv) and al_truthy(has_conc)):
        return True
    elif (not pairp(es)):
        return None
    else:
        arm = head(es)
        if al_truthy(xan_t9c_mixed_join_p(arm, tvenv, gt)):
            return True
        else:
            tvs = xan_t9c_tvs_of(arm, tvenv, gt)
            nt = (has_tv if al_truthy(has_tv) else al_bool((not (tvs is None))))
            nc = (has_conc if al_truthy(has_conc) else (al_bool((tvs is None)) and al_bool((not (arm is None)))))
            return xan_t9c_mixed_arms_p(tail(es), tvenv, gt, nt, nc)

# Extracts result expressions from `cond` clauses for gradual-join and return checks.
def xan_t9c_cond_results(cls, acc):
    if (not pairp(cls)):
        return reverse(acc)
    else:
        c = head(cls)
        r = (xan_t9c_last_expr(c) if (pairp(c) and al_truthy(xan_proper_list_p(c))) else None)
        return xan_t9c_cond_results(tail(cls), (cons(r, acc) if pairp(c) else acc))

# Extracts body result expressions from `case` clauses for gradual-join and return checks.
def xan_t9c_case_results(cls, acc):
    if (not pairp(cls)):
        return reverse(acc)
    else:
        c = head(cls)
        r = (
            xan_t9c_last_expr(tail(c))
            if (pairp(c) and al_truthy(xan_proper_list_p(c)) and pairp(tail(c)))
            else None
        )
        return xan_t9c_case_results(tail(cls), (cons(r, acc) if (pairp(c) and pairp(tail(c))) else acc))

# Detects a gradual match join using each arm's own pattern bindings.
def xan_t9c_mixed_match_p(cls, stags, tvenv, gt, has_tv, has_conc):
    if (al_truthy(has_tv) and al_truthy(has_conc)):
        return True
    elif (not pairp(cls)):
        return None
    else:
        c = head(cls)
        if (not (pairp(c) and pairp(tail(c)))):
            return xan_t9c_mixed_match_p(tail(cls), stags, tvenv, gt, has_tv, has_conc)
        else:
            ntv = xan_t9c_tag_pat(head(c), stags, tvenv)
            r = xan_t9c_last_expr(tail(c))
            tagged = al_bool((not (xan_t9c_tvs_of(r, ntv, gt) is None)))
            return al_or(
                xan_t9c_mixed_join_p(r, ntv, gt),
                lambda: xan_t9c_mixed_match_p(tail(cls), stags, tvenv, gt, (has_tv if al_truthy(has_tv) else tagged), (has_conc if al_truthy(has_conc) else al_bool((not al_truthy(tagged)))))
            )

# True when a `cond` clause list includes a `t`, `else`, or `otherwise` catch-all arm.
def xan_t9c_cond_has_def_p(cls):
    if (not pairp(cls)):
        return None
    else:
        c = head(cls)
        if (pairp(c) and
            symbolp(head(c)) and
            (al_eq(head(c), True) or al_eq(head(c), sym("else")) or al_eq(head(c), sym("otherwise")))):
            return True
        else:
            return xan_t9c_cond_has_def_p(tail(cls))

# True when a `case` clause list includes an `else` or `t` default arm with a body.
def xan_t9c_case_has_def_p(cls):
    if (not pairp(cls)):
        return None
    else:
        c = head(cls)
        if (pairp(c) and
            pairp(tail(c)) and
            symbolp(head(c)) and
            (al_eq(head(c), sym("else")) or al_eq(head(c), True))):
            return True
        else:
            return xan_t9c_case_has_def_p(tail(cls))

# True when expanded parameter annotation `epty` is a function type or nullable function type.
def xan_t9c_fn_slot_p(epty):
    return al_or(
        xat9_fn_type_p(epty),
        lambda: (
            (
                (xat9_fn_type_p(head(tail(epty))) if pairp(tail(epty)) else None)
                if al_eq(head(epty), sym("?"))
                else None
            )
            if pairp(epty)
            else None
        )
    )

# True when `arg` is a gradual join that the compiler accepts at `epty` (never a tail-lambda join at a fn slot).
def xan_t9c_arg_mixed_ok_p(epty, arg, tvenv, gt):
    return (
        al_bool((not (al_truthy(xan_t9c_fn_slot_p(epty)) and al_truthy(xat9_tail_lambda_p(arg)))))
        if al_truthy(xan_t9c_mixed_join_p(arg, tvenv, gt))
        else None
    )

# True when `xat9-type` infers a definite, caller-TV-free type for `e` under `xenv`.
def xan_t9c_gradual_p(e, xenv, xctx):
    return xat9_gradual_free_p(e, xenv, al_at(xctx, 1), al_at(xctx, 0))

# True when `arg` is a gradual-join form (`if`, `cond`, `case`, `or`, nested `if`, or wrapper) mixing a caller-TV
# branch with a non-nil concrete branch, so the compiler infers `any` at a plain callee parameter.
def xan_t9c_mixed_join_p(arg, tvenv, gt):
    if (not (pairp(arg) and
        al_truthy(xan_proper_list_p(arg)) and
        symbolp(head(arg)) and
        (not (head(arg) is None)))):
        return None
    else:
        hn = xan_t9c_lc(head(arg))
        n = xan_proper_list_len(arg)
        if (al_equal(hn, "if") and al_num_eq(n, 4)):
            a = nth(2, arg)
            b = nth(3, arg)
            if ((a is None) or (b is None)):
                return al_bool((not (xan_t9c_tvs_of((a if al_truthy(a) else b), tvenv, gt) is None)))
            else:
                return xan_t9c_mixed_arms_p([a, b], tvenv, gt, None, None)
        elif al_equal(hn, "cond"):
            return (
                True
                if (not al_truthy(xan_t9c_cond_has_def_p(tail(arg))))
                else xan_t9c_mixed_arms_p(xan_t9c_cond_results(tail(arg), None), tvenv, gt, None, None)
            )
        elif (al_equal(hn, "case") and (n >= 2)):
            return (
                True
                if (not al_truthy(xan_t9c_case_has_def_p(tail(tail(arg)))))
                else xan_t9c_mixed_arms_p(xan_t9c_case_results(tail(tail(arg)), None), tvenv, gt, None, None)
            )
        elif (al_equal(hn, "match") and (n >= 2)):
            return xan_t9c_mixed_match_p(tail(tail(arg)), xan_t9c_tvs_of(head(tail(arg)), tvenv, gt), tvenv, gt, None, None)
        elif al_equal(hn, "or"):
            return xan_t9c_mixed_arms_p(tail(arg), tvenv, gt, None, None)
        elif ((al_equal(hn, "progn") or al_equal(hn, "with-arena")) and pairp(tail(arg))):
            return xan_t9c_mixed_join_p(xan_t9c_last_expr(tail(arg)), tvenv, gt)
        elif ((al_equal(hn, "let") or al_equal(hn, "let*") or al_equal(hn, "par-let")) and
            (n >= 3) and
            al_truthy(xan_proper_list_p(head(tail(arg))))):
            return xan_t9c_mixed_join_p(xan_t9c_last_expr(tail(tail(arg))), xan_t9c_tvs_binds(head(tail(arg)), al_equal(hn, "let*"), tvenv, tvenv, gt), gt)
        else:
            return None

# Builtins whose operands require a concrete numeric or string type and reject a caller type variable.
def xan_t9c_operand_op_p(hlc):
    return (
        True
        if al_equal(hlc, "fx+")
        else (
            True
            if al_equal(hlc, "fx-")
            else (
                True
                if al_equal(hlc, "fx*")
                else (
                    True
                    if al_equal(hlc, "fxand")
                    else (
                        True
                        if al_equal(hlc, "fxor")
                        else (
                            True
                            if al_equal(hlc, "fxxor")
                            else (
                                True
                                if al_equal(hlc, "fxshl")
                                else (
                                    True
                                    if al_equal(hlc, "fxshr")
                                    else (
                                        True
                                        if al_equal(hlc, "fx=")
                                        else (
                                            True
                                            if al_equal(hlc, "fx<")
                                            else (
                                                True
                                                if al_equal(hlc, "fx>")
                                                else (
                                                    True
                                                    if al_equal(hlc, "fx<=")
                                                    else (
                                                        True
                                                        if al_equal(hlc, "fx>=")
                                                        else (
                                                            True
                                                            if al_equal(hlc, "+")
                                                            else (
                                                                True
                                                                if al_equal(hlc, "-")
                                                                else (
                                                                    True
                                                                    if al_equal(hlc, "*")
                                                                    else (
                                                                        True
                                                                        if al_equal(hlc, "<")
                                                                        else (
                                                                            True
                                                                            if al_equal(hlc, ">")
                                                                            else (
                                                                                True
                                                                                if al_equal(hlc, "<=")
                                                                                else (
                                                                                    True
                                                                                    if al_equal(hlc, ">=")
                                                                                    else (
                                                                                        True
                                                                                        if al_equal(hlc, "cat")
                                                                                        else (
                                                                                            True
                                                                                            if al_equal(hlc, "string-append")
                                                                                            else (True if al_equal(hlc, "string-length") else xat9_numeric_op_p(hlc))
                                                                                        )
                                                                                    )
                                                                                )
                                                                            )
                                                                        )
                                                                    )
                                                                )
                                                            )
                                                        )
                                                    )
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# Parameter-type list of one plain def or struct/data field list, preserving each declared type (or nil if untyped).
def xan_t9c_pmap_params(ps, acc):
    if (not pairp(ps)):
        return reverse(acc)
    else:
        return xan_t9c_pmap_params(tail(ps), cons(xan_t9c_param_type(head(ps)), acc))

# Record struct constructor/accessor/updater parameter types into `acc`.
def xan_t9c_pmap_sfields(nlc, self, fs, acc):
    if (not pairp(fs)):
        return acc
    else:
        fd = head(fs)
        ok = (pairp(fd) and (pairp(tail(fd)) and (symbolp(head(fd)) and al_bool((not (head(fd) is None))))))
        fnm = (xan_t9c_lc(head(fd)) if al_truthy(ok) else "")
        return xan_t9c_pmap_sfields(nlc, self, tail(fs), (
            acc
            if (not al_truthy(ok))
            else map_put(map_put(acc, (nlc + "-" + fnm), [self]), (nlc + "-with-" + fnm), [self, nth(1, fd)])
        ))

# Record data variant constructor and field-accessor parameter types into `acc`.
def xan_t9c_pmap_vfields(vlc, self, fs, acc):
    if (not pairp(fs)):
        return acc
    else:
        fd = head(fs)
        ok = (pairp(fd) and (pairp(tail(fd)) and (symbolp(head(fd)) and al_bool((not (head(fd) is None))))))
        return xan_t9c_pmap_vfields(vlc, self, tail(fs), (acc if (not al_truthy(ok)) else map_put(acc, (vlc + "-" + xan_t9c_lc(head(fd))), [self])))

# Walk all variants of a `data` declaration into the plain parameter-type table.
def xan_t9c_pmap_vars(self, vars, acc):
    if (not pairp(vars)):
        return acc
    else:
        v = head(vars)
        return xan_t9c_pmap_vars(self, tail(vars), (
            (
                lambda vlc:
                    xan_t9c_pmap_vfields(vlc, self, tail(v), map_put(acc, vlc, xan_t9c_pmap_params(tail(v), None)))
            )(xan_t9c_lc(head(v)))
            if (pairp(v) and symbolp(head(v)) and (not (head(v) is None)))
            else acc
        ))

# Collect declared parameter-type lists of plain (non-parameterized) defs and struct/data operations (including
# module-flattened `mod__make-S` constructors) so a generic body cannot pass a caller TV to a concrete parameter.
def xan_t9c_pmap(forms, acc):
    if (not pairp(forms)):
        return acc
    else:
        f = head(forms)
        ok = (
            ((symbolp(head(f)) and pairp(tail(f))) if al_truthy(xan_proper_list_p(f)) else None)
            if pairp(f)
            else None
        )
        hd = (head(f) if al_truthy(ok) else None)
        hdr = (head(tail(f)) if al_truthy(ok) else None)
        if (not al_truthy(ok)):
            return xan_t9c_pmap(tail(forms), acc)
        elif (al_truthy(xan_def_head_p(hd)) and
            symbolp(hdr) and
            (not (hdr is None)) and
            (not al_eq(hdr, True)) and
            (xan_proper_list_len(f) >= 4) and
            al_truthy(xan_proper_list_p(nth(2, f)))):
            return xan_t9c_pmap(tail(forms), map_put(acc, xan_t9c_lc(hdr), xan_t9c_pmap_params(nth(2, f), None)))
        elif ((al_eq(hd, sym("struct")) or al_eq(hd, sym("defstruct"))) and
            symbolp(hdr) and
            (not (hdr is None)) and
            (not al_eq(hdr, True))):
            nlc = xan_t9c_lc(hdr)
            fps = xan_t9c_pmap_params(tail(tail(f)), None)
            return xan_t9c_pmap(tail(forms), xan_t9c_pmap_sfields(nlc, hdr, tail(tail(f)), xan_t9c_put_sym_keys(xan_struct_make_syms(hdr), fps, acc)))
        elif (al_eq(hd, sym("data")) and symbolp(hdr) and (not (hdr is None)) and (not al_eq(hdr, True))):
            return xan_t9c_pmap(tail(forms), xan_t9c_pmap_vars(hdr, tail(tail(f)), acc))
        else:
            return xan_t9c_pmap(tail(forms), acc)

# Record lowercase local binder names from parameter list `ps` into `locs`.
def xan_t9c_add_locals(ps, locs):
    if (not pairp(ps)):
        return locs
    else:
        p = head(ps)
        nm = (head(p) if (pairp(p) and symbolp(head(p)) and (not (head(p) is None))) else (p if (symbolp(p) and (not (p is None))) else None))
        return xan_t9c_add_locals(tail(ps), (locs if (nm is None) else map_put(locs, xan_t9c_lc(nm), True)))

# Record lowercase symbol names from pattern tree `pat` into `locs`.
def xan_t9c_add_pat_locals(pat, locs):
    if (symbolp(pat) and (not (pat is None)) and (not al_eq(pat, True))):
        return map_put(locs, xan_t9c_lc(pat), True)
    elif pairp(pat):
        return xan_t9c_add_pat_locals(tail(pat), xan_t9c_add_pat_locals(head(pat), locs))
    else:
        return locs

# Remove pattern variable names in `pat` from map `env`.
def xan_t9c_drop_pat_env(pat, env):
    if (symbolp(pat) and (not (pat is None)) and (not al_eq(pat, True))):
        return map_del(env, xan_t9c_lc(pat))
    elif pairp(pat):
        return xan_t9c_drop_pat_env(tail(pat), xan_t9c_drop_pat_env(head(pat), env))
    else:
        return env

# Check arguments of a call to a plain def/lambda/struct/data op against concrete params.
def xan_t9c_raw_check_pargs(hn, ps, args, tvenv, xenv, xctx, gt, ctx):
    if ((ps is None) or (args is None)):
        return cons(True, None)
    else:
        epty = xat9_expand_ann(head(ps), al_at(gt, 11), {})
        if al_eq(epty, sym("__xat9_budget_err")):
            return cons(None, "Type alias expansion size limit exceeded")
        elif ((not (head(ps) is None)) and
            (not al_truthy(xan_t9c_dynamic_ann_p(epty))) and
            (not (xan_t9c_tvs_of(head(args), tvenv, gt) is None)) and
            (not (al_truthy(xat9_slot_ok_p(epty, head(args), xenv, al_at(xctx, 0))) and
                (not (al_truthy(xan_t9c_fn_slot_p(epty)) and al_truthy(xat9_tail_lambda_p(head(args))))))) and
            (not al_truthy(xan_t9c_arg_mixed_ok_p(epty, head(args), tvenv, gt)))):
            return cons(
                None,
                ("Unconstrained caller type variable passed to concrete parameter of " + (hn + (" in " + ctx)))
            )
        else:
            return xan_t9c_raw_check_pargs(hn, tail(ps), tail(args), tvenv, xenv, xctx, gt, ctx)

# Reject any operand carrying a caller type variable at an operand-typed numeric or string builtin.
def xan_t9c_raw_check_op_args(hn, args, tvenv, xenv, xctx, gt, ctx):
    if (args is None):
        return cons(True, None)
    elif ((not (xan_t9c_tvs_of(head(args), tvenv, gt) is None)) and
        (not al_truthy(xan_t9c_gradual_p(head(args), xenv, xctx)))):
        return cons(None, ("Unconstrained caller type variable passed to " + (hn + (" in " + ctx))))
    else:
        return xan_t9c_raw_check_op_args(hn, tail(args), tvenv, xenv, xctx, gt, ctx)

# Check typed binders of `bind` / `mv-let` against their producer values, refusing concrete relabeling.
def xan_t9c_raw_check_bind_ps(ps, vs, prod, ptvs, gtvs, tvenv, xenv, xctx, gt, ctx):
    if (not pairp(ps)):
        return cons(True, None)
    else:
        p = head(ps)
        typed = (
            (
                (al_bool(al_num_eq(xan_proper_list_len(p), 2)) and symbolp(head(p)))
                if al_truthy(xan_proper_list_p(p))
                else None
            )
            if pairp(p)
            else None
        )
        dty = (xat9_expand_ann(nth(1, p), al_at(gt, 11), al_at(xctx, 1)) if al_truthy(typed) else None)
        vexpr = (head(vs) if pairp(vs) else prod)
        itvs = (ptvs if (vs is None) else (xan_t9c_tvs_of(head(vs), tvenv, gt) if pairp(vs) else None))
        if al_eq(dty, sym("__xat9_budget_err")):
            return cons(None, "Type alias expansion size limit exceeded")
        elif (al_truthy(typed) and
            (not al_truthy(xan_t9c_dynamic_ann_p(dty))) and
            (not al_truthy(xan_t9c_tvs_subset_p(itvs, xan_t9c_ty_tvs(dty, gtvs, None)))) and
            (not (al_truthy(xat9_slot_ok_p(dty, vexpr, xenv, al_at(xctx, 0))) and
                (not (al_truthy(xan_t9c_fn_slot_p(dty)) and al_truthy(xat9_tail_lambda_p(vexpr))))))):
            return cons(None, ("Unconstrained typed bind relabels caller type variable in " + ctx))
        else:
            return xan_t9c_raw_check_bind_ps(tail(ps), (tail(vs) if pairp(vs) else None), prod, ptvs, gtvs, tvenv, xenv, xctx, gt, ctx)

# Walk raw (pre-substitution) let/let*/par-let bindings inside a constrained generic body, refusing typed binders
# that relabel a caller type variable to an incompatible type.
def xan_t9c_raw_check_binds(bs, seq, itv, ctv, iloc, cloc, ix, cx, xctx, gtvs, gt, ctx):
    if (bs is None):
        return cons(True, [ctv, cloc, cx])
    else:
        b = head(bs)
        ut = (ctv if al_truthy(seq) else itv)
        ul = (cloc if al_truthy(seq) else iloc)
        ux = (cx if al_truthy(seq) else ix)
        if (not (pairp(b) and al_truthy(xan_proper_list_p(b)) and al_num_eq(xan_proper_list_len(b), 2))):
            return xan_t9c_raw_check_binds(tail(bs), seq, itv, ctv, iloc, cloc, ix, cx, xctx, gtvs, gt, ctx)
        else:
            ir = xan_t9c_raw_check_expr(nth(1, b), ut, ul, ux, xctx, gtvs, gt, ctx)
            if (head(ir) is None):
                return ir
            else:
                bv = head(b)
                typed = (
                    (
                        (al_bool(al_num_eq(xan_proper_list_len(bv), 2)) and symbolp(head(bv)))
                        if al_truthy(xan_proper_list_p(bv))
                        else None
                    )
                    if pairp(bv)
                    else None
                )
                nm = (head(bv) if al_truthy(typed) else bv)
                dty = (xat9_expand_ann(nth(1, bv), al_at(gt, 11), al_at(xctx, 1)) if al_truthy(typed) else None)
                itvs = xan_t9c_tvs_of(nth(1, b), ut, gt)
                if al_eq(dty, sym("__xat9_budget_err")):
                    return cons(None, "Type alias expansion size limit exceeded")
                elif (al_truthy(typed) and
                    (not al_truthy(xan_t9c_dynamic_ann_p(dty))) and
                    (not al_truthy(xan_t9c_tvs_subset_p(itvs, xan_t9c_ty_tvs(dty, gtvs, None)))) and
                    (not (al_truthy(xat9_slot_ok_p(dty, nth(1, b), ux, al_at(xctx, 0))) and
                        (not (al_truthy(xan_t9c_fn_slot_p(dty)) and al_truthy(xat9_tail_lambda_p(nth(1, b)))))))):
                    return cons(None, ("Unconstrained typed let binding relabels caller type variable in " + ctx))
                else:
                    rty = xat9_type(nth(1, b), ux, al_at(xctx, 0))
                    if al_truthy(xat9_budget_err_msg(rty)):
                        return cons(None, xat9_budget_err_msg(rty))
                    else:
                        ntv = (ctv if (not symbolp(nm)) else (map_del(ctv, xan_t9c_lc(nm)) if (itvs is None) else map_put(ctv, xan_t9c_lc(nm), itvs)))
                        nloc = (map_put(cloc, xan_t9c_lc(nm), True) if symbolp(nm) else cloc)
                        nx = xat9_let_bind_one(bv, rty, cx, al_at(xctx, 0), al_at(xctx, 1))
                        return xan_t9c_raw_check_binds(tail(bs), seq, itv, ntv, iloc, nloc, ix, nx, xctx, gtvs, gt, ctx)

# Walk a list of raw expressions inside a constrained generic body.
def xan_t9c_raw_check_items(es, tvenv, locs, xenv, xctx, gtvs, gt, ctx):
    if (es is None):
        return cons(True, None)
    else:
        r = xan_t9c_raw_check_expr(head(es), tvenv, locs, xenv, xctx, gtvs, gt, ctx)
        if (head(r) is None):
            return r
        else:
            return xan_t9c_raw_check_items(tail(es), tvenv, locs, xenv, xctx, gtvs, gt, ctx)

# Walk raw match clauses inside a constrained generic body, tagging pattern binders with the scrutinee's TVs.
def xan_t9c_raw_check_match(cls, stags, sty, tvenv, locs, xenv, xctx, gtvs, gt, ctx):
    if (cls is None):
        return cons(True, None)
    else:
        c = head(cls)
        if (not (pairp(c) and al_truthy(xan_proper_list_p(c)) and pairp(tail(c)))):
            return xan_t9c_raw_check_match(tail(cls), stags, sty, tvenv, locs, xenv, xctx, gtvs, gt, ctx)
        else:
            r = xan_t9c_raw_check_items(tail(c), xan_t9c_tag_pat(head(c), stags, tvenv), xan_t9c_add_pat_locals(head(c), locs), xat9_pattern_types(head(c), sty, xenv, al_at(xctx, 0)), xctx, gtvs, gt, ctx)
            if (head(r) is None):
                return r
            else:
                return xan_t9c_raw_check_match(tail(cls), stags, sty, tvenv, locs, xenv, xctx, gtvs, gt, ctx)

# Walk raw case clauses inside a constrained generic body, skipping literal keys.
def xan_t9c_raw_check_case(cls, tvenv, locs, xenv, xctx, gtvs, gt, ctx):
    if (cls is None):
        return cons(True, None)
    else:
        c = head(cls)
        if (not (pairp(c) and al_truthy(xan_proper_list_p(c)) and pairp(tail(c)))):
            return xan_t9c_raw_check_case(tail(cls), tvenv, locs, xenv, xctx, gtvs, gt, ctx)
        else:
            r = xan_t9c_raw_check_items(tail(c), tvenv, locs, xenv, xctx, gtvs, gt, ctx)
            if (head(r) is None):
                return r
            else:
                return xan_t9c_raw_check_case(tail(cls), tvenv, locs, xenv, xctx, gtvs, gt, ctx)

# Walk raw cond clauses while threading flow narrowing into `xenv`.
def xan_t9c_raw_check_cond(cls, tvenv, locs, xenv, xctx, gtvs, gt, ctx):
    if (cls is None):
        return cons(True, None)
    else:
        c = head(cls)
        if (not (pairp(c) and al_truthy(xan_proper_list_p(c)))):
            return xan_t9c_raw_check_cond(tail(cls), tvenv, locs, xenv, xctx, gtvs, gt, ctx)
        else:
            tr = xan_t9c_raw_check_expr(head(c), tvenv, locs, xenv, xctx, gtvs, gt, ctx)
            if (head(tr) is None):
                return tr
            else:
                br = xan_t9c_raw_check_items(tail(c), tvenv, locs, xat9_narrow(head(c), True, xenv, al_at(xctx, 0)), xctx, gtvs, gt, ctx)
                if (head(br) is None):
                    return br
                else:
                    return xan_t9c_raw_check_cond(tail(cls), tvenv, locs, xat9_narrow(head(c), None, xenv, al_at(xctx, 0)), xctx, gtvs, gt, ctx)

# Check a direct lambda call `((lambda ps ...) args...)` or ordinary non-symbol-headed form.
def xan_t9c_raw_check_non_sym(e, tvenv, locs, xenv, xctx, gtvs, gt, ctx):
    hd = head(e)
    is_lam = (
        (
            (
                (xan_proper_list_p(head(tail(hd))) if al_eq(head(hd), sym("lambda")) else None)
                if (xan_proper_list_len(hd) >= 3)
                else None
            )
            if al_truthy(xan_proper_list_p(hd))
            else None
        )
        if pairp(hd)
        else None
    )
    lr = (
        xan_t9c_raw_check_pargs("lambda", xan_t9c_pmap_params(head(tail(hd)), None), tail(e), tvenv, xenv, xctx, gt, ctx)
        if al_truthy(is_lam)
        else cons(True, None)
    )
    if (head(lr) is None):
        return lr
    else:
        return xan_t9c_raw_check_items(e, tvenv, locs, xenv, xctx, gtvs, gt, ctx)

# Pre-substitution audit of one raw expression inside a constrained generic body: refuses typed let/bind
# relabeling, operand-typed builtin misuse, and concrete-parameter calls on caller type variables.
def xan_t9c_raw_check_expr(e, tvenv, locs, xenv, xctx, gtvs, gt, ctx):
    if (not pairp(e)):
        return cons(True, None)
    elif (not al_truthy(xan_proper_list_p(e))):
        return cons(True, None)
    elif (not symbolp(head(e))):
        return xan_t9c_raw_check_non_sym(e, tvenv, locs, xenv, xctx, gtvs, gt, ctx)
    elif (al_eq(head(e), sym("quote")) or
        al_eq(head(e), sym("__xa_vec_lit")) or
        al_eq(head(e), sym("__xan_float"))):
        return cons(True, None)
    elif (al_eq(head(e), sym("if")) and (xan_proper_list_len(e) >= 3)):
        cr = xan_t9c_raw_check_expr(head(tail(e)), tvenv, locs, xenv, xctx, gtvs, gt, ctx)
        if (head(cr) is None):
            return cr
        else:
            tr = xan_t9c_raw_check_expr(nth(2, e), tvenv, locs, xat9_narrow(head(tail(e)), True, xenv, al_at(xctx, 0)), xctx, gtvs, gt, ctx)
            if ((head(tr) is None) or (xan_proper_list_len(e) < 4)):
                return tr
            else:
                return xan_t9c_raw_check_expr(nth(3, e), tvenv, locs, xat9_narrow(head(tail(e)), None, xenv, al_at(xctx, 0)), xctx, gtvs, gt, ctx)
    elif ((al_eq(head(e), sym("when")) or al_eq(head(e), sym("unless"))) and
        (xan_proper_list_len(e) >= 2)):
        cr = xan_t9c_raw_check_expr(head(tail(e)), tvenv, locs, xenv, xctx, gtvs, gt, ctx)
        if (head(cr) is None):
            return cr
        else:
            return xan_t9c_raw_check_items(tail(tail(e)), tvenv, locs, xat9_narrow(head(tail(e)), al_eq(head(e), sym("when")), xenv, al_at(xctx, 0)), xctx, gtvs, gt, ctx)
    elif al_eq(head(e), sym("cond")):
        return xan_t9c_raw_check_cond(tail(e), tvenv, locs, xenv, xctx, gtvs, gt, ctx)
    elif ((al_eq(head(e), sym("let")) or al_eq(head(e), sym("let*")) or al_eq(head(e), sym("par-let"))) and
        (xan_proper_list_len(e) >= 3) and
        al_truthy(xan_proper_list_p(head(tail(e))))):
        br = xan_t9c_raw_check_binds(head(tail(e)), al_eq(head(e), sym("let*")), tvenv, tvenv, locs, locs, xenv, xenv, xctx, gtvs, gt, ctx)
        if (head(br) is None):
            return br
        else:
            return xan_t9c_raw_check_items(tail(tail(e)), al_at(tail(br), 0), al_at(tail(br), 1), al_at(tail(br), 2), xctx, gtvs, gt, ctx)
    elif ((al_eq(head(e), sym("bind")) or al_eq(head(e), sym("mv-let"))) and
        (xan_proper_list_len(e) >= 4) and
        al_truthy(xan_proper_list_p(head(tail(e))))):
        ps = head(tail(e))
        prod = nth(2, e)
        vs = (
            tail(prod)
            if (pairp(prod) and al_truthy(xan_proper_list_p(prod)) and al_eq(head(prod), sym("values")))
            else None
        )
        ptvs = xan_t9c_tvs_of(prod, tvenv, gt)
        base = xan_t9c_drop_params(ps, tvenv)
        ntv = (
            xan_t9c_tvs_bind_all(ps, ptvs, base)
            if (vs is None)
            else xan_t9c_tvs_bind_vals(ps, vs, tvenv, base, gt)
        )
        nloc = xan_t9c_add_locals(ps, locs)
        vts = xat9_values_types(prod, xenv, al_at(xctx, 0))
        pr = (
            cons(None, xat9_budget_err_msg(vts))
            if al_truthy(xat9_budget_err_msg(vts))
            else xan_t9c_raw_check_expr(prod, tvenv, locs, xenv, xctx, gtvs, gt, ctx)
        )
        if (head(pr) is None):
            return pr
        else:
            cr = xan_t9c_raw_check_bind_ps(ps, vs, prod, ptvs, gtvs, tvenv, xenv, xctx, gt, ctx)
            if (head(cr) is None):
                return cr
            else:
                return xan_t9c_raw_check_items(tail(tail(tail(e))), ntv, nloc, xat9_bind_types(ps, vts, xenv, al_at(xctx, 0), al_at(xctx, 1)), xctx, gtvs, gt, ctx)
    elif (al_eq(head(e), sym("lambda")) and
        (xan_proper_list_len(e) >= 3) and
        al_truthy(xan_proper_list_p(head(tail(e))))):
        return xan_t9c_raw_check_items(tail(tail(e)), xan_t9c_drop_params(head(tail(e)), tvenv), xan_t9c_add_locals(head(tail(e)), locs), xat9_bind_types(head(tail(e)), None, xenv, al_at(xctx, 0), al_at(xctx, 1)), xctx, gtvs, gt, ctx)
    elif ((al_eq(head(e), sym("match")) or al_eq(head(e), sym("recv-match"))) and
        (xan_proper_list_len(e) >= 2)):
        sr = xan_t9c_raw_check_expr(head(tail(e)), tvenv, locs, xenv, xctx, gtvs, gt, ctx)
        if (head(sr) is None):
            return sr
        else:
            sty = (xat9_type(head(tail(e)), xenv, al_at(xctx, 0)) if al_eq(head(e), sym("match")) else None)
            if al_truthy(xat9_budget_err_msg(sty)):
                return cons(None, xat9_budget_err_msg(sty))
            else:
                return xan_t9c_raw_check_match(tail(tail(e)), (xan_t9c_tvs_of(head(tail(e)), tvenv, gt) if al_eq(head(e), sym("match")) else None), sty, tvenv, locs, xenv, xctx, gtvs, gt, ctx)
    elif (al_eq(head(e), sym("case")) and (xan_proper_list_len(e) >= 2)):
        sr = xan_t9c_raw_check_expr(head(tail(e)), tvenv, locs, xenv, xctx, gtvs, gt, ctx)
        if (head(sr) is None):
            return sr
        else:
            return xan_t9c_raw_check_case(tail(tail(e)), tvenv, locs, xenv, xctx, gtvs, gt, ctx)
    else:
        hlc = xan_t9c_lc(head(e))
        pr = (cons(True, None) if (hlc in locs) else (xan_t9c_raw_check_pargs(hlc, xan_t9c_gt_pmap(gt).get(hlc), tail(e), tvenv, xenv, xctx, gt, ctx) if (hlc in xan_t9c_gt_pmap(gt)) else (xan_t9c_raw_check_op_args(hlc, tail(e), tvenv, xenv, xctx, gt, ctx) if al_truthy(xan_t9c_operand_op_p(hlc)) else cons(True, None))))
        if (head(pr) is None):
            return pr
        else:
            return xan_t9c_raw_check_items(tail(e), tvenv, locs, xenv, xctx, gtvs, gt, ctx)

# Skip leading capability and contract clauses in a def tail to locate the body expression forms.
def xan_t9c_body_exprs(es):
    if (es is None):
        return None
    elif al_truthy((
        lambda e:
            al_or(
                (xan_sym_bang_p(e) if symbolp(e) else None),
                lambda: (
                    (
                        (
                            al_or(
                                xan_sym_bang_p(head(e)),
                                lambda: (
                                    lambda h:
                                        (al_equal(h, "requires") or (al_equal(h, "ensures") or al_equal(h, "decreases")))
                                )(xan_t9c_lc(head(e)))
                            )
                            if symbolp(head(e))
                            else None
                        )
                        if al_truthy(xan_proper_list_p(e))
                        else None
                    )
                    if pairp(e)
                    else None
                )
            )
    )(head(es))):
        return xan_t9c_body_exprs(tail(es))
    else:
        return es

# Seed known-concrete (non-TV, non-`any`) parameter names from generic parameter list `ps`.
def xan_t9c_param_cenv(ps, gtvs, acc):
    if (not pairp(ps)):
        return acc
    else:
        p = head(ps)
        nm = (head(p) if (pairp(p) and symbolp(head(p)) and (not (head(p) is None))) else (p if (symbolp(p) and (not (p is None))) else None))
        pty = xan_t9c_param_type(p)
        conc = (
            al_bool((not (nm is None))) and
            (
                al_bool((not (pty is None))) and
                (
                    al_bool((not al_truthy(xan_t9c_dynamic_ann_p(pty)))) and
                    al_bool((xan_t9c_ty_tvs(pty, gtvs, None) is None))
                )
            )
        )
        return xan_t9c_param_cenv(tail(ps), gtvs, (map_put(acc, xan_t9c_lc(nm), True) if al_truthy(conc) else acc))

# Classify a TV-mentioning return type as `'bare`, `'opt`, `'list`, `'vec`, or nil if concrete arms are permitted.
def xan_t9c_ret_tv_kind(raw_ret, gtvs):
    if (symbolp(raw_ret) and
        (not (raw_ret is None)) and
        al_truthy(xan_t9c_sym_mem_lc_p(raw_ret, gtvs))):
        return sym("bare")
    elif (not (pairp(raw_ret) and
        al_truthy(xan_proper_list_p(raw_ret)) and
        symbolp(head(raw_ret)) and
        (not (head(raw_ret) is None)))):
        return None
    else:
        h = xan_t9c_lc(head(raw_ret))
        n = xan_proper_list_len(raw_ret)
        if (al_num_eq(n, 2) and al_equal(h, "?")):
            if (not (xan_t9c_ret_tv_kind(nth(1, raw_ret), gtvs) is None)):
                return sym("opt")
            else:
                return None
        elif (al_num_eq(n, 2) and al_equal(h, "list")):
            if (not (xan_t9c_ret_tv_kind(nth(1, raw_ret), gtvs) is None)):
                return sym("list")
            else:
                return None
        elif ((al_num_eq(n, 2) or al_num_eq(n, 3)) and (al_equal(h, "vec") or al_equal(h, "pvec"))):
            if (not (xan_t9c_ret_tv_kind(nth(1, raw_ret), gtvs) is None)):
                return sym("vec")
            else:
                return None
        elif (al_num_eq(n, 3) and al_equal(h, "pair")):
            if ((not (xan_t9c_ret_tv_kind(nth(1, raw_ret), gtvs) is None)) or
                (not (xan_t9c_ret_tv_kind(nth(2, raw_ret), gtvs) is None))):
                return sym("bare")
            else:
                return None
        elif (al_num_eq(n, 2) and pairp(nth(1, raw_ret))):
            return xan_t9c_ret_tv_kind(head(raw_ret), gtvs)
        else:
            return None

# True for builtins that always return a concrete scalar type (i64/bool/str), never `any` or a caller TV.
def xan_t9c_conc_builtin_p(hlc):
    return al_or(
        xan_t9c_poly_scalar_builtin_p(hlc),
        lambda: al_or(
            xan_t9c_operand_op_p(hlc),
            lambda: (
                al_equal(hlc, "/") or
                (al_equal(hlc, "mod") or (al_equal(hlc, "=") or al_equal(hlc, "char-code")))
            )
        )
    )

# True when expression `e` (with no caller TVs) definitely has a concrete non-`any` static type.
def xan_t9c_expr_concrete_p(e, tvenv, cenv, locs, gt):
    if (e is None):
        return None
    elif (numberp(e) or stringp(e) or al_eq(e, True)):
        return True
    elif symbolp(e):
        return al_map_get_or(cenv, xan_t9c_lc(e), None)
    elif (not (pairp(e) and al_truthy(xan_proper_list_p(e)) and symbolp(head(e)) and (not (head(e) is None)))):
        return None
    else:
        hlc = xan_t9c_lc(head(e))
        if (al_equal(hlc, "quote") or al_equal(hlc, "__xa_vec_lit") or al_equal(hlc, "__xan_float")):
            return True
        elif (al_equal(hlc, "list") or al_equal(hlc, "vec")):
            return pairp(tail(e))
        elif (al_equal(hlc, "cons") or
            al_equal(hlc, "tuple") or
            al_equal(hlc, "map") or
            al_equal(hlc, "make-map")):
            return True
        elif ((al_equal(hlc, "car") or
                al_equal(hlc, "cdr") or
                al_equal(hlc, "at") or
                al_equal(hlc, "vec-ref")) and
            pairp(tail(e))):
            return xan_t9c_expr_concrete_p(head(tail(e)), tvenv, cenv, locs, gt)
        elif (al_equal(hlc, "nth") and pairp(tail(e)) and pairp(tail(tail(e)))):
            return xan_t9c_expr_concrete_p(nth(2, e), tvenv, cenv, locs, gt)
        elif ((al_equal(hlc, "progn") or al_equal(hlc, "with-arena")) and pairp(tail(e))):
            return xan_t9c_expr_concrete_p(xan_t9c_last_expr(tail(e)), tvenv, cenv, locs, gt)
        elif (hlc in locs):
            return None
        elif al_truthy(xan_t9c_conc_builtin_p(hlc)):
            return True
        elif (hlc in xan_t9c_gt_mmap(gt)):
            trec = xan_t9c_gt_traits(gt).get(xan_t9c_gt_mmap(gt).get(hlc))
            mrec = xan_t9c_find_method(al_at(trec, 2), hlc)
            return (
                al_bool((not (mrec is None))) and
                (
                    al_bool((not al_truthy(xan_t9c_dynamic_ann_p(al_at(mrec, 2))))) and
                    al_bool((xan_t9c_ty_tvs(al_at(mrec, 2), [al_at(trec, 1)], None) is None))
                )
            )
        elif (hlc in xan_t9c_gt_gmap(gt)):
            g = xan_t9c_gt_gmap(gt).get(hlc)
            gr = xan_t9c_gret(g, xan_t9c_gt_mts(gt))
            return (
                al_bool((not (gr is None))) and
                (
                    al_bool((not al_truthy(xan_t9c_dynamic_ann_p(gr)))) and
                    al_bool((xan_t9c_ty_tvs(gr, al_at(g, 2), None) is None))
                )
            )
        elif (hlc in xan_t9c_gt_rmap(gt)):
            rt = xan_t9c_gt_rmap(gt).get(hlc)
            return (al_bool((not (rt is None))) and al_bool((not al_truthy(xan_t9c_dynamic_ann_p(rt)))))
        else:
            return None

# Thread `tvenv`, `cenv`, and `locs` through `let`/`let*`/`par-let` bindings for return-position checks.
def xan_t9c_ret_binds(bs, seq, itv, ctv, ic, cc, iloc, cloc, gtvs, gt):
    if (not pairp(bs)):
        return [ctv, cc, cloc]
    else:
        b = head(bs)
        ut = (ctv if al_truthy(seq) else itv)
        uc = (cc if al_truthy(seq) else ic)
        ul = (cloc if al_truthy(seq) else iloc)
        if (not (pairp(b) and al_truthy(xan_proper_list_p(b)) and al_num_eq(xan_proper_list_len(b), 2))):
            return xan_t9c_ret_binds(tail(bs), seq, itv, ctv, ic, cc, iloc, cloc, gtvs, gt)
        else:
            bv = head(b)
            typed = (
                (
                    (al_bool(al_num_eq(xan_proper_list_len(bv), 2)) and symbolp(head(bv)))
                    if al_truthy(xan_proper_list_p(bv))
                    else None
                )
                if pairp(bv)
                else None
            )
            nm = (head(bv) if al_truthy(typed) else bv)
            dty = (xat9_expand_ann(nth(1, bv), al_at(gt, 11), xat9_vars(gtvs, {})) if al_truthy(typed) else None)
            itvs = xan_t9c_tvs_of(nth(1, b), ut, gt)
            iconc = (
                (
                    al_bool((not al_truthy(xan_t9c_dynamic_ann_p(dty)))) and
                    al_bool((xan_t9c_ty_tvs(dty, gtvs, None) is None))
                )
                if (al_truthy(typed) and (not (dty is None)) and (not al_eq(dty, sym("any"))))
                else (xan_t9c_expr_concrete_p(nth(1, b), ut, uc, ul, gt) if (itvs is None) else None)
            )
            ntv = (ctv if (not symbolp(nm)) else (map_del(ctv, xan_t9c_lc(nm)) if (itvs is None) else map_put(ctv, xan_t9c_lc(nm), itvs)))
            nc = (cc if (not symbolp(nm)) else (map_put(cc, xan_t9c_lc(nm), True) if al_truthy(iconc) else map_del(cc, xan_t9c_lc(nm))))
            nloc = (map_put(cloc, xan_t9c_lc(nm), True) if symbolp(nm) else cloc)
            return xan_t9c_ret_binds(tail(bs), seq, itv, ntv, ic, nc, iloc, nloc, gtvs, gt)

# Check every expression in `es` at a TV-typed return position.
def xan_t9c_check_ret_list(es, rkind, tvenv, cenv, locs, gtvs, gt, ctx):
    if (not pairp(es)):
        return cons(True, None)
    else:
        r = xan_t9c_check_ret_tv(head(es), rkind, tvenv, cenv, locs, gtvs, gt, ctx)
        if (head(r) is None):
            return r
        else:
            return xan_t9c_check_ret_list(tail(es), rkind, tvenv, cenv, locs, gtvs, gt, ctx)

# Check every `match` clause body result at a TV-typed return position.
def xan_t9c_check_ret_match(cls, stags, rkind, tvenv, cenv, locs, gtvs, gt, ctx):
    if (not pairp(cls)):
        return cons(True, None)
    else:
        c = head(cls)
        if ((not (pairp(c) and al_truthy(xan_proper_list_p(c)) and pairp(tail(c)))) or
            al_eq(head(c), sym("__xt18a_end"))):
            return xan_t9c_check_ret_match(tail(cls), stags, rkind, tvenv, cenv, locs, gtvs, gt, ctx)
        else:
            r = xan_t9c_check_ret_tv(xan_t9c_last_expr(tail(c)), rkind, xan_t9c_tag_pat(head(c), stags, tvenv), xan_t9c_drop_pat_env(head(c), cenv), xan_t9c_add_pat_locals(head(c), locs), gtvs, gt, ctx)
            if (head(r) is None):
                return r
            else:
                return xan_t9c_check_ret_match(tail(cls), stags, rkind, tvenv, cenv, locs, gtvs, gt, ctx)

# Walk every result position of `e` when a constrained generic declares a TV-typed return (`rkind`),
# rejecting concrete values (and `nil` at non-nullable returns) that cannot inhabit the caller type variable.
def xan_t9c_check_ret_tv(e, rkind, tvenv, cenv, locs, gtvs, gt, ctx):
    err = cons(None, ("Unconstrained concrete return value at caller type variable in " + ctx))
    if (e is None):
        if (al_eq(rkind, sym("opt")) or al_eq(rkind, sym("list"))):
            return cons(True, None)
        else:
            return err
    elif (not (pairp(e) and al_truthy(xan_proper_list_p(e)) and symbolp(head(e)) and (not (head(e) is None)))):
        etvs = xan_t9c_tvs_of(e, tvenv, gt)
        if ((etvs is None) and al_truthy(xan_t9c_expr_concrete_p(e, tvenv, cenv, locs, gt))):
            return err
        else:
            return cons(True, None)
    else:
        hlc = xan_t9c_lc(head(e))
        n = xan_proper_list_len(e)
        if (al_equal(hlc, "list") and al_num_eq(n, 1)):
            if al_eq(rkind, sym("list")):
                return cons(True, None)
            else:
                return err
        elif (al_equal(hlc, "vec") and al_num_eq(n, 1)):
            if al_eq(rkind, sym("vec")):
                return cons(True, None)
            else:
                return err
        elif ((al_equal(hlc, "progn") or al_equal(hlc, "with-arena")) and pairp(tail(e))):
            return xan_t9c_check_ret_tv(xan_t9c_last_expr(tail(e)), rkind, tvenv, cenv, locs, gtvs, gt, ctx)
        elif (al_equal(hlc, "if") and al_num_eq(n, 4)):
            return xan_t9c_check_ret_list([nth(2, e), nth(3, e)], rkind, tvenv, cenv, locs, gtvs, gt, ctx)
        elif (al_equal(hlc, "if") and al_num_eq(n, 3)):
            return xan_t9c_check_ret_list([nth(2, e), None], rkind, tvenv, cenv, locs, gtvs, gt, ctx)
        elif ((al_equal(hlc, "when") or al_equal(hlc, "unless")) and pairp(tail(e))):
            return xan_t9c_check_ret_list([xan_t9c_last_expr(tail(e)), None], rkind, tvenv, cenv, locs, gtvs, gt, ctx)
        elif al_equal(hlc, "cond"):
            return xan_t9c_check_ret_list(xan_t9c_cond_results(tail(e), None), rkind, tvenv, cenv, locs, gtvs, gt, ctx)
        elif (al_equal(hlc, "case") and (n >= 2)):
            return xan_t9c_check_ret_list(xan_t9c_case_results(tail(tail(e)), None), rkind, tvenv, cenv, locs, gtvs, gt, ctx)
        elif ((al_equal(hlc, "match") or al_equal(hlc, "recv-match")) and (n >= 2)):
            return xan_t9c_check_ret_match(tail(tail(e)), (xan_t9c_tvs_of(head(tail(e)), tvenv, gt) if al_equal(hlc, "match") else None), rkind, tvenv, cenv, locs, gtvs, gt, ctx)
        elif al_equal(hlc, "or"):
            if (tail(e) is None):
                return xan_t9c_check_ret_tv(None, rkind, tvenv, cenv, locs, gtvs, gt, ctx)
            elif (tail(tail(e)) is None):
                return xan_t9c_check_ret_tv(head(tail(e)), rkind, tvenv, cenv, locs, gtvs, gt, ctx)
            else:
                etvs = xan_t9c_tvs_of(e, tvenv, gt)
                if ((etvs is None) and
                    al_truthy(xan_t9c_expr_concrete_p(xan_t9c_last_expr(tail(e)), tvenv, cenv, locs, gt))):
                    return err
                else:
                    return cons(True, None)
        elif (al_equal(hlc, "and") and pairp(tail(e))):
            return xan_t9c_check_ret_list(([xan_t9c_last_expr(tail(e)), None] if (n > 2) else tail(e)), rkind, tvenv, cenv, locs, gtvs, gt, ctx)
        elif ((al_equal(hlc, "let") or al_equal(hlc, "let*") or al_equal(hlc, "par-let")) and
            (n >= 3) and
            al_truthy(xan_proper_list_p(head(tail(e))))):
            br = xan_t9c_ret_binds(head(tail(e)), al_equal(hlc, "let*"), tvenv, tvenv, cenv, cenv, locs, locs, gtvs, gt)
            return xan_t9c_check_ret_tv(xan_t9c_last_expr(tail(tail(e))), rkind, al_at(br, 0), al_at(br, 1), al_at(br, 2), gtvs, gt, ctx)
        elif ((al_equal(hlc, "bind") or al_equal(hlc, "mv-let")) and
            (n >= 4) and
            al_truthy(xan_proper_list_p(head(tail(e))))):
            ps = head(tail(e))
            prod = nth(2, e)
            vs = (
                tail(prod)
                if (pairp(prod) and al_truthy(xan_proper_list_p(prod)) and al_eq(head(prod), sym("values")))
                else None
            )
            base = xan_t9c_drop_params(ps, tvenv)
            ntv = (
                xan_t9c_tvs_bind_all(ps, xan_t9c_tvs_of(prod, tvenv, gt), base)
                if (vs is None)
                else xan_t9c_tvs_bind_vals(ps, vs, tvenv, base, gt)
            )
            return xan_t9c_check_ret_tv(xan_t9c_last_expr(tail(tail(tail(e)))), rkind, ntv, xan_t9c_drop_params(ps, cenv), xan_t9c_add_locals(ps, locs), gtvs, gt, ctx)
        else:
            etvs = xan_t9c_tvs_of(e, tvenv, gt)
            if ((etvs is None) and al_truthy(xan_t9c_expr_concrete_p(e, tvenv, cenv, locs, gt))):
                return err
            else:
                return cons(True, None)

# Caller TVs of a generic's return expression `e`: a call to a plain def whose declared return type in `rmap`
# is concrete (not `any`) produces that concrete type (its arguments were already audited by `xan-t9c-raw-check-expr`).
def xan_t9c_ret_tvs_of(e, tvenv, locs, gt):
    if (pairp(e) and al_truthy(xan_proper_list_p(e)) and symbolp(head(e)) and (not (head(e) is None))):
        hlc = xan_t9c_lc(head(e))
        rty = al_map_get_or(xan_t9c_gt_rmap(gt), hlc, None)
        if ((not (hlc in locs)) and
            (hlc in xan_t9c_gt_pmap(gt)) and
            (not (rty is None)) and
            (not al_truthy(xan_t9c_dynamic_ann_p(rty)))):
            return None
        else:
            return xan_t9c_tvs_of(e, tvenv, gt)
    else:
        return xan_t9c_tvs_of(e, tvenv, gt)

# Pre-substitution type-variable check of one constrained generic before monomorphization: refuses typed let/bind
# relabeling, concrete-parameter plain calls, and return values incompatible with declared return types.
def xan_t9c_check_generic_raw(g, gt):
    gtvs = al_at(g, 2)
    tvenv = xan_t9c_param_tvenv(al_at(g, 5), gtvs, {})
    cenv = xan_t9c_param_cenv(al_at(g, 5), gtvs, {})
    locs = xan_t9c_add_locals(al_at(g, 5), {})
    tail_2 = al_at(g, 6)
    has_ret = (
        (pairp(tail(tail_2)) if al_truthy(xan_arrow_sym_p(head(tail_2))) else None)
        if pairp(tail_2)
        else None
    )
    raw_ret = (head(tail(tail_2)) if al_truthy(has_ret) else None)
    rest = (tail(tail(tail_2)) if al_truthy(has_ret) else tail_2)
    bexprs = xan_t9c_body_exprs(rest)
    blast = xan_t9c_last_expr(bexprs)
    gret = xan_t9c_gret(g, xan_t9c_gt_mts(gt))
    ret_tvs = xan_t9c_ty_tvs((raw_ret if (gret is None) else gret), gtvs, None)
    ctx = ("constrained generic " + str(al_at(g, 1)))
    vars = xat9_vars(gtvs, {})
    esigs = map_put(al_at(gt, 11), sym("__xat9_vars"), vars)
    xctx = [esigs, vars]
    xenv = xat9_bind_types(al_at(g, 5), None, {}, esigs, vars)
    shape_error = xat9_audit(str(al_at(g, 1)), vars, al_at(g, 5), bexprs, raw_ret, al_at(gt, 11))
    br = (
        cons(None, ("Unconstrained caller type variable: " + shape_error))
        if al_truthy(shape_error)
        else xan_t9c_raw_check_items(bexprs, tvenv, locs, xenv, xctx, gtvs, gt, ctx)
    )
    if (head(br) is None):
        return br
    else:
        exp_ret = (xat9_expand_ann(raw_ret, al_at(gt, 11), vars) if al_truthy(has_ret) else None)
        btvs = (None if (blast is None) else xan_t9c_ret_tvs_of(blast, tvenv, locs, gt))
        rkind = (
            xan_t9c_ret_tv_kind(exp_ret, gtvs)
            if (al_truthy(has_ret) and
                (not (ret_tvs is None)) and
                (not al_truthy(xan_t9c_dynamic_ann_p(exp_ret))))
            else None
        )
        if al_eq(exp_ret, sym("__xat9_budget_err")):
            return cons(None, "Type alias expansion size limit exceeded")
        elif (al_truthy(has_ret) and
            (not al_truthy(xan_t9c_dynamic_ann_p(exp_ret))) and
            (not (blast is None)) and
            (not al_truthy(xan_t9c_tvs_subset_p(btvs, ret_tvs))) and
            (not (al_truthy(xat9_slot_ok_p(exp_ret, blast, xenv, al_at(xctx, 0))) and
                (not (al_truthy(xan_t9c_fn_slot_p(exp_ret)) and al_truthy(xat9_tail_lambda_p(blast))))))):
            return cons(None, ("Unconstrained return value of caller type variable in " + ctx))
        elif ((not (rkind is None)) and pairp(bexprs)):
            return xan_t9c_check_ret_tv(blast, rkind, tvenv, cenv, locs, gtvs, gt, ctx)
        else:
            return cons(True, None)

# Round 53/55/57 T9C soundness negative cases for alien-verify self-test (kept in shard under file/fn ratchet caps).
def xan_st_t9c_r55_launder_srcs(sink):
    return [
        (sink + " (trait (Ord2 a) (cmp2 ((x a) (k i64)) -> i64))" + " (impl (Ord2 i64) (def cmp2 ((x i64) (k i64)) -> i64 k))" + " (def (bad (b Sh)) ((x b)) -> i64 (cmp2 1 x)) (def top () -> i64 (bad 5))"),
        (sink + " (def (gk (a Ord)) ((x a) (k i64)) -> i64 (cmp x x))" + " (def (bad (b Sh)) ((x b)) -> i64 (gk 1 x)) (def top () -> i64 (bad 5))"),
        (sink + " (def h ((v i64)) -> i64 v) (def (bad (b Sh)) ((x b)) -> i64 (h x))" + " (def top () -> i64 (bad 5))"),
        (sink + " (def (bad (b Sh)) ((x b)) -> i64 (let (((u i64) x)) u))" + " (def top () -> i64 (bad 5))"),
        (sink + " (def (bad (b Sh)) ((x b)) -> i64 x) (def top () -> i64 (bad 5))"),
        (sink + " (def (bad (b Sh)) ((x b) (c bool)) -> i64 (if c x 0)) (def top () -> i64 (bad 5 t))"),
        (sink + " (def (bad (b Sh)) ((x b)) -> b 0) (def top () -> i64 (bad 5))"),
        (sink + " (def (bad (b Sh)) ((x b)) -> i64 (if (fx< x 1) 1 0)) (def top () -> i64 (bad 5))"),
        (sink + " (def (bad (b Sh)) ((x b)) -> b (progn 0)) (def top () -> i64 (bad 5))"),
        (sink + " (def (bad (b Sh)) ((x b)) -> b (fx+ 0 0)) (def top () -> i64 (bad 5))"),
        (sink + " (def (bad (b Sh)) ((x b)) -> (list b) (list 0)) (def top () -> i64 (len (bad 5)))"),
        (sink + " (def (bad (b Sh)) ((x b) (c bool)) -> b (if c x 0)) (def top () -> i64 (bad 5 t))"),
        (sink + " (module mm (export h) (def h ((v i64)) -> i64 v)) (import mm)" + " (def (bad (b Sh)) ((x b)) -> i64 (progn (mm/h x) 0)) (def top () -> i64 (bad 5))"),
        (sink + " (module mm (export Pt make-Pt Pt-x) (struct Pt (x i64))) (import mm)" + " (def (bad (b Sh)) ((x b)) -> i64 (progn (mm/make-Pt x) 0)) (def top () -> i64 (bad 5))"),
        (sink + " (def hf ((f (fn () i64))) -> i64 0)" + " (def (bad (b Sh)) ((x b) (c bool)) -> i64 (hf (if c (lambda () x) (lambda () 0)))) (def top () -> i64 (bad 5 t))"),
        (sink + " (def hf ((f (fn (i64) i64))) -> i64 0)" + " (def (bad (b Sh)) ((x b) (c bool)) -> i64 (hf (if c (lambda ((y b)) 0) (lambda ((y i64)) 0)))) (def top () -> i64 (bad 5 t))"),
        (sink + " (def (bad (b Sh)) ((x b) (c bool)) -> (fn () b) (lambda () (if c x 0)))" + " (def top () -> i64 (progn (bad 5 t) 0))"),
        (sink + " (def (bad (b Sh)) ((x b) (k i64)) -> b (case k (1 x))) (def top () -> i64 (bad 5 1))"),
        (sink + " (def (bad (b Sh)) ((x b)) -> i64 (progn (list-head-or x 0) 0)) (def top () -> i64 (bad 5))"),
        (sink + " (def h ((v i64)) -> i64 v) (def (bad (b Sh)) ((x b)) -> i64 (let (((u any) x)) (h u))) (def top () -> i64 (bad 5))"),
        (sink + " (def h ((v i64)) -> i64 v) (def (bad (b Sh)) ((x b)) -> i64 (let (((u (? any)) x)) (h u))) (def top () -> i64 (bad 5))"),
        (sink + " (type AnyT any) (def h ((v i64)) -> i64 v) (def (bad (b Sh)) ((x b)) -> i64 (let (((u AnyT) x)) (h u))) (def top () -> i64 (bad 5))"),
        (sink + " (def (bad (b Sh)) ((x b)) -> b (let (((u any) 0)) u)) (def top () -> i64 (bad 5))"),
        (sink + " (def hlf ((fs (list (fn () i64)))) -> i64 0) (def (bad (b Sh)) ((x b)) -> i64 (hlf (list (lambda () x) (lambda () 0)))) (def top () -> i64 (bad 5))"),
        (sink + " (def hvf ((fs (vec (fn () i64)))) -> i64 0) (def (bad (b Sh)) ((x b)) -> i64 (hvf (vec (lambda () x) (lambda () 0)))) (def top () -> i64 (bad 5))"),
        (sink + " (def htf ((p (tuple (fn () i64) (fn () i64)))) -> i64 0) (def (bad (b Sh)) ((x b)) -> i64 (htf (vec (lambda () x) (lambda () 0)))) (def top () -> i64 (bad 5))"),
        (sink + " (def hli ((xs (list i64))) -> i64 0) (def (bad (b Sh)) ((x b) (m (map str any))) -> i64 (hli (append (list x) (get m \"k\")))) (def top ((m (map str any))) -> i64 (bad 5 m))"),
        (sink + " (def hli ((xs (list i64))) -> i64 0) (def (bad (b Sh)) ((x b) (m (map str any))) -> i64 (hli (append (list 0) (get m \"k\") (list x)))) (def top ((m (map str any))) -> i64 (bad 5 m))"),
        (sink + " (def hli ((xs (list i64))) -> i64 0) (def (bad (b Sh)) ((x b) (tp (tuple i64 str))) -> i64 (hli (list x (vec-ref tp 0)))) (def top ((tp (tuple i64 str))) -> i64 (bad 5 tp))"),
        (sink + " (def (bad (b Sh)) ((x b) (tp (tuple i64 str))) -> (list i64) (list x (vec-ref tp 0))) (def top ((tp (tuple i64 str))) -> i64 (len (bad 5 tp)))"),
        (sink + " (def hlf ((fs (list (fn () i64)))) -> i64 0) (def (bad (b Sh)) ((x b) (tp (tuple (fn () i64) str))) -> i64 (hlf (list (lambda () x) (vec-ref tp 0)))) (def top ((tp (tuple (fn () i64) str))) -> i64 (bad 5 tp))"),
        (sink + " (def hvi ((xs (vec i64))) -> i64 0) (def (bad (b Sh)) ((x b) (tp (tuple i64 str))) -> i64 (hvi (vec x (vec-ref tp 0)))) (def top ((tp (tuple i64 str))) -> i64 (bad 5 tp))"),
        (sink + " (def hli ((xs (list i64))) -> i64 0) (def (bad (b Sh)) ((x b)) -> i64 (hli (append (append (append (append (append (append (append (append (append (append (append (append (append (append (append (append (append (append (append (append (append (append (append (append (list x) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)))) (def top () -> i64 (bad 5))"),
        (sink + " (def h ((v i64)) -> i64 v) (def (bad (b Sh)) ((x b)) -> i64 (let (((tp (tuple b i64)) (vec x 0))) (h (vec-get-or tp 0 0)))) (def top () -> i64 (bad 5))"),
        (sink + " (def hli ((xs (list i64))) -> i64 0) (def (bad (b Sh)) ((x b)) -> i64 (hli (cons ((lambda (z) z) x) (list 0)))) (def top () -> i64 (bad 5))"),
        (sink + " (def hm ((m (map str i64))) -> i64 0) (def (bad (b Sh)) ((x b)) -> i64 (let* ((m (map)) (m2 (put m \"k\" x))) (hm m))) (def top () -> i64 (bad 5))")
    ]

# Round 63 (Opus R62 LOW-1) alias-bomb DoS test source for alien-verify self-test.
def xan_st_t9c_r63_bomb_srcs(sink):
    return [(sink + " (type (D0 a) (pair a a)) (type (D1 a) (D0 (D0 a))) (type (D2 a) (D1 (D1 a)))" + " (type (D3 a) (D2 (D2 a))) (type (D4 a) (D3 (D3 a))) (type (D5 a) (D4 (D4 a)))" + " (def (bad (b Sh)) ((x b) (y (D5 i64))) -> i64 0) (def top () -> i64 0)")]

# Round 65 (Opus R64 LOW-1) nested generic call-substitution and let*-cons bomb DoS sources for alien-verify self-test.
def xan_st_t9c_r65_callsub_bomb_srcs(sink):
    return [
        (sink + " (def (dup a) ((v a)) -> (pair a a) (cons v v)) (def h ((v i64)) -> i64 v)" + " (def (bad (b Sh)) ((x b)) -> i64 (h (dup (dup (dup (dup (dup (dup (dup (dup (dup (dup (dup (dup (dup (dup 1)))))))))))))))) (def top () -> i64 0)"),
        (sink + " (def (dup a) ((v a)) -> (pair a a) (cons v v)) (def h ((v i64)) -> i64 v)" + " (def (bad (b Sh)) ((x b)) -> i64 (h (dup (dup (dup (dup (dup (dup (dup (dup (dup (dup (dup (dup (dup (dup x)))))))))))))))) (def top () -> i64 0)"),
        (sink + " (def h ((v i64)) -> i64 v) (def (bad (b Sh)) ((x b)) -> i64" + " (let* ((x0 x) (x1 (cons x0 x0)) (x2 (cons x1 x1)) (x3 (cons x2 x2)) (x4 (cons x3 x3))" + " (x5 (cons x4 x4)) (x6 (cons x5 x5)) (x7 (cons x6 x6)) (x8 (cons x7 x7)) (x9 (cons x8 x8))" + " (x10 (cons x9 x9)) (x11 (cons x10 x10)) (x12 (cons x11 x11))) (h x12))) (def top () -> i64 0)")
    ]

# Round 55/57/63/65 T9C positive controls for alien-verify self-test (gradual joins, narrowing, T12 refinement alias).
def xan_st_t9c_r55_ok_srcs(sink):
    return [
        (sink + " (def h ((v i64)) -> i64 v)" + " (def (good (b Sh)) ((x b) (c bool)) -> i64 (h (if c x 0))) (def top () -> i64 (good 5 t))"),
        (sink + " (def h ((v i64)) -> i64 v)" + " (def (good (b Sh)) ((x b) (c bool)) -> i64 (h (cond (c x) (t 0)))) (def top () -> i64 (good 5 t))"),
        (sink + " (def h ((v i64)) -> i64 v)" + " (def (good (b Sh)) ((x b) (k i64)) -> i64 (h (case k (1 x) (else 0)))) (def top () -> i64 (good 5 1))"),
        (sink + " (def h ((v i64)) -> i64 v)" + " (def (good (b Sh)) ((x b) (c bool) (d bool)) -> i64 (h (if c x (if d x 0)))) (def top () -> i64 (good 5 t t))"),
        (sink + " (def hf ((f (fn () i64))) -> i64 0)" + " (def (good (b Sh)) ((x b) (c bool)) -> i64 (let ((f (if c (lambda () x) (lambda () 0)))) (hf f))) (def top () -> i64 (good 5 t))"),
        (sink + " (def (good (b Sh)) ((x b) (c bool)) -> b (let (((u (or b str)) (if c x \"s\"))) (if (stringp u) x u)))" + " (def top () -> i64 (good 5 t))"),
        (sink + " (type Pz (i64 b (> b 0))) (def h ((v Pz)) -> i64 v)" + " (def (good (b Sh)) ((x b)) -> i64 (h 1)) (def top () -> i64 (good 5))"),
        (sink + " (def h ((v i64)) -> i64 v) (def (good (b Sh)) ((x b) (c bool)) -> i64 (let (((u any) (if c x 0))) (h u))) (def top () -> i64 (good 5 t))"),
        (sink + " (def (good (b Sh)) ((x b)) -> (list (list i64)) (list (list x) (list 0))) (def top () -> i64 (len (good 5)))"),
        (sink + " (def (good (b Sh)) ((x b) (c bool)) -> i64 (let (((f (fn () i64)) (with-arena (if c (lambda () x) (lambda () 0))))) 0)) (def top () -> i64 (good 5 t))"),
        (sink + " (def hli ((xs (list i64))) -> i64 0) (def (good (b Sh)) ((x b)) -> i64 (hli (list x (mod 5 2)))) (def top () -> i64 (good 5))")
    ]

