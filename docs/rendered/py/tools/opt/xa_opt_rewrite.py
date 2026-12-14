# [Alien pure view (python) | 158 fns, 0 structs | 0 effectful]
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
def al_map_get_or(m, k, d):  # preserves nil values when key is present
    if not isinstance(m, dict): raise TypeError("map-get-or: expected map")
    return m[k] if k in m else d
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Drop laws referencing any lexically shadowed symbol before proof verification.
def xao_filter_unshadowed_laws_loop(laws, shadow, acc):
    if (laws is None):
        return reverse(acc)
    else:
        law = head(laws)
        if (al_truthy(xao_pat_uses_shadow_p(xao_law_lhs(law), shadow)) or
            al_truthy(xao_pat_uses_shadow_p(xao_law_rhs(law), shadow))):
            return xao_filter_unshadowed_laws_loop(tail(laws), shadow, acc)
        else:
            return xao_filter_unshadowed_laws_loop(tail(laws), shadow, cons(law, acc))

# Filter the law list to only unshadowed laws, short-circuiting when the shadow map is empty.
def xao_filter_unshadowed_laws(laws, shadow):
    if ((shadow is None) or al_num_eq(al_len(shadow), 0)):
        return laws
    else:
        return xao_filter_unshadowed_laws_loop(laws, shadow, None)

# Iterative pre-scan checking whether an expression calls any unshadowed law-indexed or constant-foldable operator so irrelevant expressions bypass e-graph building.
def xao_expr_has_relevant_op_loop(stk, rel_ops, shadow):
    if (stk is None):
        return None
    else:
        cur = head(stk)
        rem = tail(stk)
        if ((not pairp(cur)) or
            (not symbolp(head(cur))) or
            (not al_truthy(xao_proper_list_p(cur))) or
            al_truthy(xao_special_opaque_head_p(head(cur))) or
            (head(cur) in shadow)):
            return xao_expr_has_relevant_op_loop(rem, rel_ops, shadow)
        elif (head(cur) in rel_ops):
            return True
        else:
            return xao_expr_has_relevant_op_loop(xao_rev_append(tail(cur), rem), rel_ops, shadow)

# Root-to-lambda operator paths in pre-order (quoted data skipped), one reversed head list per literal lambda.
def xao_lambda_paths_loop(stk, acc):
    if (stk is None):
        return acc
    else:
        it = head(stk)
        e = head(it)
        path = tail(it)
        rem = tail(stk)
        if ((not pairp(e)) or al_truthy(xao_fl_form_p(e))):
            return xao_lambda_paths_loop(rem, acc)
        elif (al_eq(head(e), sym("quote")) or al_eq(head(e), sym("quasiquote"))):
            return xao_lambda_paths_loop(rem, acc)
        else:
            p2 = cons((head(e) if symbolp(head(e)) else sym("xao-call")), path)
            return xao_lambda_paths_loop(xao_push_path_items(e, p2, rem), (cons(path, acc) if al_eq(head(e), sym("lambda")) else acc))

# Push every element of a (possibly dotted) list with the same parent path onto the lambda-path worklist.
def xao_push_path_items(xs, path, stk):
    if pairp(xs):
        return xao_push_path_items(tail(xs), path, cons(cons(head(xs), path), stk))
    elif (xs is None):
        return stk
    else:
        return cons(cons(xs, path), stk)

# A rewrite must not move, duplicate, drop or create a literal `(lambda ...)`: the compiler checks literal lambdas
# statically in call heads, typed bindings and fn-typed arguments (and xa-try exempts them), so that can change compilation.
def xao_lambda_moved_p(expr, cand) -> bool:
    return al_bool((not al_equal(xao_lambda_paths_loop([cons(expr, None)], None), xao_lambda_paths_loop([cons(cand, None)], None))))

# Heads whose slot 0 the compiler reads as a constructor tag: a quoted '__pvec / '__struct_* symbol or an ADT tag
# number there makes the call a pvec, struct or data value statically.
def xao_vec_like_head_p(h) -> bool:
    return (
        al_eq(h, sym("vec")) or
        (al_eq(h, sym("__xa_raw_f64_struct")) or al_eq(h, sym("__xa_raw_i64_struct")))
    )

# Literal that may act as a constructor tag (number, string, float or quoted form); variables and calls never do.
def xao_tag_lit_p(x) -> bool:
    if pairp(x):
        return (True if al_eq(head(x), sym("quote")) else xao_fl_form_p(x))
    else:
        return al_bool((not symbolp(x)))

# Printed keys of the literal slot-0 tags of every vec-like call (quoted data skipped), one per call.
def xao_vec_tags_loop(stk, acc):
    if (stk is None):
        return acc
    else:
        e = head(stk)
        rem = tail(stk)
        if ((not pairp(e)) or al_truthy(xao_fl_form_p(e))):
            return xao_vec_tags_loop(rem, acc)
        elif (al_eq(head(e), sym("quote")) or al_eq(head(e), sym("quasiquote"))):
            return xao_vec_tags_loop(rem, acc)
        else:
            return xao_vec_tags_loop(xao_push_vec_or_pair(e, rem), (
                cons(format_sexp(head(tail(e))), acc)
                if (al_truthy(xao_vec_like_head_p(head(e))) and
                    pairp(tail(e)) and
                    al_truthy(xao_tag_lit_p(head(tail(e)))))
                else acc
            ))

# Count how many times each key occurs in a list of strings.
def xao_count_keys(ks, m: dict[str, int]):
    if (ks is None):
        return m
    else:
        return xao_count_keys(tail(ks), map_put(m, head(ks), al_wrap((al_map_get_or(m, head(ks), 0) + 1))))

# True when a rewrite puts a literal into the tag slot of more vec-like calls than before (F1: a folded '__pvec,
# '__struct_* or ADT number would retype a plain (vec ...) and can break compilation).
def xao_vec_tag_created_p(expr, cand) -> bool:
    kc = xao_vec_tags_loop([cand], None)
    return (
        (
            lambda me, mc:
                xao_some_key_grew_p(map_keys(mc), mc, me)
        )(xao_count_keys(xao_vec_tags_loop([expr], None), {}), xao_count_keys(kc, {}))
        if (not (kc is None))
        else None
    )

# True when some key has a larger count in `mc` than in `me`.
def xao_some_key_grew_p(ks, mc, me) -> bool:
    if (ks is None):
        return None
    elif (mc.get(head(ks)) > al_map_get_or(me, head(ks), 0)):
        return True
    else:
        return xao_some_key_grew_p(tail(ks), mc, me)

# Keep a vec-like call's original slot-0 argument when its separate optimization produced a new literal (F1).
def xao_keep_vec_tag(hd, args, oargs):
    if (al_truthy(xao_vec_like_head_p(hd)) and
        pairp(args) and
        pairp(oargs) and
        al_truthy(xao_tag_lit_p(head(oargs))) and
        (not al_equal(head(oargs), head(args)))):
        return cons(head(args), tail(oargs))
    else:
        return oargs

# Return the cheapest possible root member directly: only a leaf or zero-argument shift can cost 10.
# The smallest node ID still wins ties, exactly as in extraction. All other candidates need relaxation.
# local
def xao_cost10_member(nids: XaoIntList, raw: XaoRawTable, red: XaoIntSet, best: int) -> int:
    if (nids is None):
        return best
    else:
        nid = head(nids)
        if (((best >= 0) and (nid >= best)) or (nid in red)):
            return xao_cost10_member(tail(nids), raw, red, best)
        else:
            enode = xao_nd_enode(raw.get(nid))
            return xao_cost10_member(tail(nids), raw, red, (
                nid
                if (al_eq(head(enode), sym("leaf")) or
                    ((head(tail(tail(enode))) is None) and
                        (al_eq(head(tail(enode)), sym("fxshl")) or al_eq(head(tail(enode)), sym("fxshr")))))
                else best
            ))

# Resolve the known lower bound without a whole-graph table; otherwise use normal cycle-safe extraction.
# local
def xao_extract_root(root_nid: int, eg: list[Any], impure_fns, shadow: XaoShadowSet) -> tuple[int, list[Any]]:
    cid = xao_find(root_nid, xao_eg_uf(eg))
    best = xao_cost10_member(xao_eg_classes(eg).get(cid), xao_eg_raw(eg), xao_eg_reduced(eg), -1)
    if (best >= 0):
        return (best, eg)
    else:
        return xao_extract_best(cid, xao_compute_costs(eg), eg, {}, impure_fns, shadow)

# Run proof-carrying e-graph saturation on a single expression (with opaque subforms already optimized)
# Returns (values opt-expr steps verified-p changed-p)
def xao_egraph_optimize_single(expr, laws, max_iters, node_cap, impure_fns, shadow, int_vars):
    return xao_egraph_optimize_single_k(expr, laws, max_iters, node_cap, impure_fns, shadow, int_vars, None)

# E-graph optimization under root class `k` and effect/alias context `tctx`.
def xao_egraph_optimize_single_k_ctx(expr, laws, max_iters, node_cap, impure_fns, shadow, int_vars, k, tctx):
    if ((max_iters <= 0) or
        (node_cap <= 0) or
        (not pairp(expr)) or
        (not symbolp(head(expr))) or
        (not al_truthy(xao_proper_list_p(expr))) or
        al_truthy(xao_special_opaque_head_p(head(expr))) or
        (head(expr) in shadow)):
        return (expr, None, True, None)
    else:
        law_idx = xao_ensure_law_index(laws)
        lit_rules = al_at(law_idx, 2)
        rel_ops = al_at(law_idx, 3)
        if ((lit_rules is None) and
            (not al_truthy(xao_expr_has_relevant_op_loop([expr], rel_ops, shadow)))):
            return (expr, None, True, None)
        else:
            ares = (
                lambda root_nid, eg1:
                    (
                        lambda _iters, eg2:
                            (
                                None
                                if (xao_eg_pedges(eg2) is None)
                                else (
                                    lambda best_nid, eg3:
                                        (
                                            lambda nd:
                                                (
                                                    None
                                                    if (nd is None)
                                                    else (
                                                        lambda cand:
                                                            (
                                                                None
                                                                if (al_equal(cand, expr) or
                                                                    al_truthy(xao_lambda_moved_p(expr, cand)) or
                                                                    al_truthy(xao_vec_tag_created_p(expr, cand)))
                                                                else (
                                                                    lambda steps:
                                                                        (
                                                                            lambda ok:
                                                                                ([cand, steps] if al_truthy(ok) else 0)
                                                                        )((
                                                                                al_equal(expr, cand)
                                                                                if (steps is None)
                                                                                else xao_verify_chain_loop_k_ctx(
                                                                                    expr,
                                                                                    cand,
                                                                                    steps,
                                                                                    al_at(law_idx, 4),
                                                                                    impure_fns,
                                                                                    shadow,
                                                                                    int_vars,
                                                                                    k,
                                                                                    tctx
                                                                                )
                                                                            ))
                                                                )(xao_explain(root_nid, best_nid, eg3))
                                                            )
                                                    )(xao_nd_expr(nd))
                                                )
                                        )(xao_eg_raw(eg3).get(best_nid))
                                )(*(xao_extract_root(root_nid, eg2, impure_fns, shadow)))
                            )
                    )(*(xao_sat_loop_ctx(
                            eg1,
                            root_nid,
                            law_idx,
                            0,
                            max_iters,
                            node_cap,
                            impure_fns,
                            shadow,
                            int_vars,
                            (None if (k is None) else cons(root_nid, k)),
                            tctx
                        )))
            )(*(xao_add_expr(expr, xao_eg_empty(), impure_fns, shadow)))
            if (ares is None):
                return (expr, None, True, None)
            elif vecp(ares):
                return (al_at(ares, 0), al_at(ares, 1), True, True)
            else:
                return (expr, None, None, None)

# E-graph optimization where k (nil or the declared return class) marks expr as a def body root for the root exception.
def xao_egraph_optimize_single_k(expr, laws, max_iters, node_cap, impure_fns, shadow, int_vars, k):
    return xao_egraph_optimize_single_k_ctx(expr, laws, max_iters, node_cap, impure_fns, shadow, int_vars, k, None)

# Recursive bottom-up optimizer preserving quote, let/let* bindings, lambda params,
# mv-let vars, case keys, setq target, etc., while tracking lexical shadowing, types & proof certs.
# Extract non-nil per-binding proof certificates from a list of let/let* binding cert records.
def xao_bcerts_pcerts(bcerts, acc):
    if (bcerts is None):
        return reverse(acc)
    else:
        bc = head(bcerts)
        if ((not (bc is None)) and (not (al_at(bc, 3) is None))):
            return xao_bcerts_pcerts(tail(bcerts), cons(al_at(bc, 3), acc))
        else:
            return xao_bcerts_pcerts(tail(bcerts), acc)

# Remove any variables mutated by `setq` inside `expr` from the known-integer-variable map (preserving `'non-int` guards).
def xao_drop_setq_iv(expr, has_setq, iv):
    if ((has_setq is None) or al_num_eq(al_len(iv), 0)):
        return iv
    else:
        return xao_intvars_del_mut_syms(xao_collect_setq_vars(expr, None), iv)

# Remove variables mutated by `setq` across a list of expressions from the known-integer-variable map (preserving `'non-int` guards).
def xao_drop_setq_iv_list(exprs, has_setq, iv):
    if ((has_setq is None) or al_num_eq(al_len(iv), 0)):
        return iv
    else:
        return xao_intvars_del_mut_syms(xao_collect_setq_vars_list(exprs, None), iv)

# Depth-bounded sequence optimizer invalidating type facts after any setq.
def xao_opt_expr_list_d(exprs, laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, depth: int, acc, certs, all_ok, any_chg):
    if (exprs is None):
        return (reverse(acc), all_ok, any_chg, reverse(certs))
    else:
        oe, steps, ok, chg, pcert = xao_optimize_expr_rec_d(head(exprs), laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, depth)
        iv1 = xao_drop_setq_iv(head(exprs), has_setq, int_vars)
        return xao_opt_expr_list_d(tail(exprs), laws, max_iters, node_cap, impure_fns, shadow, iv1, has_setq, epset, depth, cons(oe, acc), cons(pcert, certs), (ok if al_truthy(all_ok) else None), (any_chg if al_truthy(any_chg) else chg))

# Optimize a sequence of expressions in order while invalidating type facts after any setq.
def xao_opt_expr_list(exprs, laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, acc, certs, all_ok, any_chg):
    return xao_opt_expr_list_d(exprs, laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, 0, acc, certs, all_ok, any_chg)

# Optimize parallel let/par-let binding RHS expressions and collect per-binding proof certs.
def xao_opt_bindings(binds, laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, depth: int, acc, bcerts, all_ok, any_chg):
    if (binds is None):
        return (reverse(acc), all_ok, any_chg, reverse(bcerts))
    else:
        b = head(binds)
        if (pairp(b) and al_truthy(xao_list_len_eq_fast(b, 2))):
            ov, steps, ok, chg, pcert = xao_optimize_expr_rec_d(head(tail(b)), laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, depth)
            iv1 = xao_drop_setq_iv(head(tail(b)), has_setq, int_vars)
            bc = [xao_bind_var_sym(b), head(tail(b)), ov, pcert, head(b)]
            return xao_opt_bindings(tail(binds), laws, max_iters, node_cap, impure_fns, shadow, iv1, has_setq, epset, depth, cons([head(b), ov], acc), cons(bc, bcerts), (ok if al_truthy(all_ok) else None), (any_chg if al_truthy(any_chg) else chg))
        else:
            return xao_opt_bindings(tail(binds), laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, depth, cons(b, acc), cons(None, bcerts), all_ok, any_chg)

# Optimize sequential let* binding RHSes while incrementally updating lexical shadow and type maps.
def xao_opt_letstar_bindings(binds, laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, muts, depth: int, acc, bcerts, all_ok, any_chg):
    if (binds is None):
        return (reverse(acc), shadow, int_vars, [all_ok, any_chg, reverse(bcerts)])
    else:
        b = head(binds)
        if (pairp(b) and al_truthy(xao_list_len_eq_fast(b, 2))):
            ov, steps, ok, chg, pcert = xao_optimize_expr_rec_d(head(tail(b)), laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, depth)
            nb = [head(b), ov]
            vs = xao_bind_var_sym(nb)
            sh1 = (shadow if (vs is None) else map_put(shadow, vs, True))
            iv0 = xao_drop_setq_iv(head(tail(b)), has_setq, int_vars)
            iv1 = (
                xao_bind_update_intvars_ctx(nb, shadow, iv0, epset)
                if (muts is None)
                else xao_intvars_del_mut_syms(muts, xao_bind_update_intvars_ctx(nb, shadow, iv0, epset))
            )
            bc = [vs, head(tail(b)), ov, pcert, head(b)]
            return xao_opt_letstar_bindings(tail(binds), laws, max_iters, node_cap, impure_fns, sh1, iv1, has_setq, epset, muts, depth, cons(nb, acc), cons(bc, bcerts), (ok if al_truthy(all_ok) else None), (any_chg if al_truthy(any_chg) else chg))
        else:
            return xao_opt_letstar_bindings(tail(binds), laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, muts, depth, cons(b, acc), cons(None, bcerts), all_ok, any_chg)

# Symbols the compiler reads as a cond catch-all test (t, else, otherwise when not bound): a rewritten test must
# never become one, since an unbound `else` is an error as an expression but a catch-all as a test.
def xao_cond_marker_p(x) -> bool:
    return (
        (
            lambda s:
                (al_equal(s, "t") or (al_equal(s, "else") or al_equal(s, "otherwise")))
        )(string_downcase(str(x)))
        if symbolp(x)
        else None
    )

# The match/recv-match guard marker (`:when`, compared case-insensitively like the compiler).
def xao_when_kw_p(x) -> bool:
    return (symbolp(x) and al_equal(string_downcase(str(x)), ":when"))

# Guardless clause body after optimization: a first form rewritten into the `:when` marker would be re-read as a
# guard, so the original first form (never `:when` in a valid guardless clause) is put back.
def xao_guardless_body_fix(body, obody):
    if (pairp(obody) and
        al_truthy(xao_when_kw_p(head(obody))) and
        (not al_truthy(xao_when_kw_p(head(body))))):
        return cons(head(body), tail(obody))
    else:
        return obody

# Optimize cond clause tests and bodies while preserving else/t markers and tracking setq mutations.
def xao_opt_cond_clauses(clauses, laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, depth: int, acc, certs, all_ok, any_chg):
    if (clauses is None):
        return (reverse(acc), all_ok, any_chg, [sym("opaque"), certs])
    else:
        cl = head(clauses)
        if (pairp(cl) and al_truthy(xao_proper_list_p(cl))):
            iv1 = xao_drop_setq_iv_list(cl, has_setq, int_vars)
            if (pairp(tail(cl)) and (al_eq(head(cl), sym("else")) or al_eq(head(cl), True))):
                obody, ok, chg, bcerts = xao_opt_expr_list_d(tail(cl), laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, depth, None, None, True, None)
                return xao_opt_cond_clauses(tail(clauses), laws, max_iters, node_cap, impure_fns, shadow, iv1, has_setq, epset, depth, cons(cons(head(cl), obody), acc), xao_append_fast(bcerts, certs), (ok if al_truthy(all_ok) else None), (any_chg if al_truthy(any_chg) else chg))
            else:
                ocl0, ok, chg0, ccerts = xao_opt_expr_list_d(cl, laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, depth, None, None, True, None)
                ocl = (
                    cons(head(cl), tail(ocl0))
                    if ((not al_equal(head(ocl0), head(cl))) and al_truthy(xao_cond_marker_p(head(ocl0))))
                    else ocl0
                )
                chg = ((al_eq(ocl, ocl0) or al_bool((not al_equal(ocl, cl)))) if al_truthy(chg0) else None)
                ccerts1 = (ccerts if al_eq(ocl, ocl0) else cons(None, tail(ccerts)))
                return xao_opt_cond_clauses(tail(clauses), laws, max_iters, node_cap, impure_fns, shadow, iv1, has_setq, epset, depth, cons(ocl, acc), xao_append_fast(ccerts1, certs), (ok if al_truthy(all_ok) else None), (any_chg if al_truthy(any_chg) else chg))
        else:
            return xao_opt_cond_clauses(tail(clauses), laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, depth, cons(cl, acc), certs, all_ok, any_chg)

# Optimize case branch bodies while keeping literal dispatch keys untouched.
def xao_opt_case_clauses(clauses, laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, depth: int, acc, certs, all_ok, any_chg):
    if (clauses is None):
        return (reverse(acc), all_ok, any_chg, [sym("opaque"), certs])
    else:
        cl = head(clauses)
        if (pairp(cl) and al_truthy(xao_proper_list_p(cl)) and pairp(tail(cl))):
            obody, ok, chg, bcerts = xao_opt_expr_list_d(tail(cl), laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, depth, None, None, True, None)
            return xao_opt_case_clauses(tail(clauses), laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, depth, cons(cons(head(cl), obody), acc), xao_append_fast(bcerts, certs), (ok if al_truthy(all_ok) else None), (any_chg if al_truthy(any_chg) else chg))
        else:
            return xao_opt_case_clauses(tail(clauses), laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, depth, cons(cl, acc), certs, all_ok, any_chg)

# Optimize a pattern clause without leaking pattern bindings or guard mutations into adjacent clauses; `scrut` and
# `scrut-k` supply the scrutinee expression and kind used to taint pattern binders against declared ADT/struct fields.
# local
def xao_opt_pattern_clause(cl, scrut, laws, max_iters: int, node_cap: int, impure_fns, shadow, int_vars, has_setq: bool, epset, scrut_k, depth: int):
    pat, has_g, guard, body, wkw = xao_split_match_clause(cl)
    opat, ok0, chg_p, pcerts = xao_t18_opt_pat_d(
    pat,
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
    iv_d = xao_drop_setq_iv_list(xao_t18_collect_pat_dflts(pat, None), has_setq, int_vars)
    pvars = xao_collect_match_pat_vars(pat, None)
    csh = xao_shadow_add_syms(pvars, shadow)
    civ = xao_match_clause_iv(pat, scrut, scrut_k, shadow, iv_d, epset)
    if al_truthy(has_g):
        og, _gs, ok1, chg1, gpc = xao_optimize_expr_rec_d(guard, laws, max_iters, node_cap, impure_fns, csh, civ, has_setq, epset, depth)
        civ1 = xao_drop_setq_iv(guard, has_setq, civ)
        obody, ok2, chg2, bcerts = xao_opt_expr_list_d(body, laws, max_iters, node_cap, impure_fns, csh, civ1, has_setq, epset, depth, None, None, True, None)
        return (cons(opat, cons(wkw, cons(og, obody))), ((ok2 if al_truthy(ok1) else None) if al_truthy(ok0) else None), (chg_p if al_truthy(chg_p) else (chg1 if al_truthy(chg1) else chg2)), xao_append_fast(pcerts, cons(gpc, bcerts)))
    else:
        obody0, ok, chg0, bcerts = xao_opt_expr_list_d(body, laws, max_iters, node_cap, impure_fns, csh, civ, has_setq, epset, depth, None, None, True, None)
        obody = xao_guardless_body_fix(body, obody0)
        chg_b = ((al_eq(obody, obody0) or al_bool((not al_equal(obody, body)))) if al_truthy(chg0) else None)
        bcerts1 = (bcerts if al_eq(obody, obody0) else cons(None, tail(bcerts)))
        return (cons(opat, obody), (ok if al_truthy(ok0) else None), (chg_p if al_truthy(chg_p) else chg_b), xao_append_fast(pcerts, bcerts1))

# Optimize a receive timeout before its body so assignments in the timeout invalidate body type facts.
# local
def xao_opt_timeout_clause(cl, laws, max_iters: int, node_cap: int, impure_fns, shadow, int_vars, has_setq: bool, epset, depth: int):
    a0 = head(cl)
    if pairp(tail(a0)):
        oto, _ts, ok1, chg1, tpc = xao_optimize_expr_rec_d(head(tail(a0)), laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, depth)
        iv1 = xao_drop_setq_iv(head(tail(a0)), has_setq, int_vars)
        obody, ok2, chg2, bcerts = xao_opt_expr_list_d(tail(cl), laws, max_iters, node_cap, impure_fns, shadow, iv1, has_setq, epset, depth, None, None, True, None)
        return (cons(cons(head(a0), cons(oto, tail(tail(a0)))), obody), (ok2 if al_truthy(ok1) else None), (chg1 if al_truthy(chg1) else chg2), cons(tpc, bcerts))
    else:
        obody, ok, chg, bcerts = xao_opt_expr_list_d(tail(cl), laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, depth, None, None, True, None)
        return (cons(a0, obody), ok, chg, bcerts)

# Traverse match and receive clauses in source order, keeping opaque certificate order and malformed clauses intact.
# local
def xao_opt_pattern_clauses(clauses, scrut, laws, max_iters: int, node_cap: int, impure_fns, shadow, int_vars, has_setq: bool, epset, recv: bool, scrut_k, depth: int, acc, certs, all_ok: bool, any_chg: bool):
    if (clauses is None):
        return (reverse(acc), all_ok, any_chg, [sym("opaque"), certs])
    else:
        cl = head(clauses)
        out, ok, chg, local_certs = ((cl, True, None, None) if (not (pairp(cl) and al_truthy(xao_proper_list_p(cl)))) else (xao_opt_timeout_clause(cl, laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, depth) if (al_truthy(recv) and
    pairp(head(cl)) and
    symbolp(head(head(cl))) and
    al_equal(string_downcase(str(head(head(cl)))), ":after")) else (xao_opt_pattern_clause(cl, scrut, laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, scrut_k, depth) if pairp(tail(cl)) else (cl, True, None, None))))
        return xao_opt_pattern_clauses(tail(clauses), scrut, laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, recv, scrut_k, depth, cons(out, acc), xao_append_fast(local_certs, certs), (ok if al_truthy(all_ok) else None), (any_chg if al_truthy(any_chg) else chg))

# Match patterns inherit the caller's scrutinee expression and classification.
def xao_opt_match_clauses(clauses, scrut, laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, scrut_k, depth: int, acc, certs, all_ok, any_chg):
    return xao_opt_pattern_clauses(clauses, scrut, laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, None, scrut_k, depth, acc, certs, all_ok, any_chg)

# Actor messages may be any value including BigInts, and only receive allows an `:after` timeout clause.
def xao_opt_recv_clauses(clauses, laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, depth: int, acc, certs, all_ok, any_chg):
    return xao_opt_pattern_clauses(clauses, None, laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, True, sym("num"), depth, acc, certs, all_ok, any_chg)

# Single-pass classification of a regular call's subexpressions:
#   0 = no special/shadowed descendant AND no relevant law/const-fold op (skip completely!)
#   1 = no special/shadowed descendant, HAS relevant op (run e-graph directly)
#   2 = HAS special/shadowed descendant (optimize children bottom-up first)
def xao_classify_expr_loop(stk, rel_ops, shadow, has_rel):
    if (stk is None):
        if al_truthy(has_rel):
            return 1
        else:
            return 0
    else:
        cur = head(stk)
        rem = tail(stk)
        if (not pairp(cur)):
            return xao_classify_expr_loop(rem, rel_ops, shadow, has_rel)
        else:
            hd = head(cur)
            if (not symbolp(hd)):
                return 2
            elif al_eq(hd, sym("quote")):
                return xao_classify_expr_loop(rem, rel_ops, shadow, has_rel)
            elif (al_truthy(xao_special_opaque_head_p(hd)) or (hd in shadow)):
                return 2
            elif al_truthy(xao_proper_list_p(tail(cur))):
                return xao_classify_expr_loop(xao_rev_append(tail(cur), rem), rel_ops, shadow, (has_rel if al_truthy(has_rel) else al_bool((hd in rel_ops))))
            else:
                return 2

# Depth-bounded bottom-up AST optimizer without root return-class exception.
def xao_optimize_expr_rec_d(expr, laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, depth: int):
    return xao_optimize_expr_rec_k_d(expr, laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, None, depth)

# Bottom-up AST optimizer preserving special forms, lexical shadowing, setq invalidation, effect scope, and proof certs.
def xao_optimize_expr_rec(expr, laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset):
    return xao_optimize_expr_rec_k_d(expr, laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, None, 0)

# xao-optimize-expr-rec where root-k (nil or a declared return class) applies the root exception to expr itself only;
# every nested call goes through xao-optimize-expr-rec-d, so no subexpression can narrow.
def xao_optimize_expr_rec_k(expr, laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, root_k):
    return xao_optimize_expr_rec_k_d(expr, laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, root_k, 0)

# Depth-bounded implementation of xao-optimize-expr-rec-k (leaves expressions past depth 256 verbatim without stack overflow).
def xao_optimize_expr_rec_k_d(expr, laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, root_k, depth: int):
    if ((depth >= 256) or (not pairp(expr)) or (not al_truthy(xao_proper_list_p(expr)))):
        return (expr, None, True, None, None)
    else:
        hd = head(expr)
        nd = al_wrap((depth + 1))
        if (not symbolp(hd)):
            iv1 = xao_drop_setq_iv(hd, has_setq, int_vars)
            oargs, ok2, chg2, acerts = xao_opt_expr_list_d(tail(expr), laws, max_iters, node_cap, impure_fns, shadow, iv1, has_setq, epset, nd, None, None, True, None)
            return ((cons(hd, oargs) if al_truthy(chg2) else expr), None, ok2, chg2, ([sym("opaque"), cons(None, acerts)] if al_truthy(chg2) else None))
        elif (al_eq(hd, sym("quote")) or
            al_eq(hd, sym("quasiquote")) or
            al_eq(hd, sym("unquote")) or
            al_eq(hd, sym("unquote-splicing"))):
            return (expr, None, True, None, None)
        elif ((al_eq(hd, sym("let")) or al_eq(hd, sym("par-let"))) and (xao_proper_list_len(expr) >= 3)):
            return xao_opt_rec_let(hd, expr, laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, nd)
        elif al_eq(hd, sym("pack-dyn")):
            return xao_t18b_opt_pack_d(
                expr,
                laws,
                max_iters,
                node_cap,
                impure_fns,
                shadow,
                int_vars,
                has_setq,
                epset,
                nd
            )
        elif al_eq(hd, sym("par-let")):
            return (expr, None, True, None, None)
        elif (al_eq(hd, sym("future")) and al_truthy(xao_list_len_eq_fast(expr, 2))):
            obody, _fsteps, ok, chg, fpc = xao_optimize_expr_rec_d(head(tail(expr)), laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, nd)
            return (([sym("future"), obody] if al_truthy(chg) else expr), None, ok, chg, ([sym("opaque"), [fpc]] if al_truthy(chg) else None))
        elif al_eq(hd, sym("future")):
            return (expr, None, True, None, None)
        elif al_eq(hd, sym("->>")):
            return (expr, None, True, None, None)
        elif (al_eq(hd, sym("let*")) and (xao_proper_list_len(expr) >= 3)):
            return xao_opt_rec_letstar(expr, laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, nd)
        elif al_eq(hd, sym("lambda")):
            return xao_opt_rec_lambda(expr, laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, nd)
        elif (al_eq(hd, sym("mv-let")) or al_eq(hd, sym("bind"))):
            if (not ((xao_proper_list_len(expr) >= 4) and
                al_truthy(xao_proper_list_p(head(tail(expr)))) and
                al_truthy(xao_valid_typed_binders_with_p(head(tail(expr)), epset)))):
                return (expr, None, True, None, None)
            else:
                orhs, rsteps, ok1, chg1, rpc = xao_optimize_expr_rec_d(nth(2, expr), laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, nd)
                bsh = xao_shadow_add_params(head(tail(expr)), shadow)
                iv0 = xao_drop_setq_iv(nth(2, expr), has_setq, int_vars)
                biv = xao_bind_update_mv_intvars(head(tail(expr)), nth(2, expr), shadow, int_vars, iv0, epset)
                obody, ok2, chg2, bcerts = xao_opt_expr_list_d(tail(tail(tail(expr))), laws, max_iters, node_cap, impure_fns, bsh, biv, has_setq, epset, nd, None, None, True, None)
                anyc = (chg1 if al_truthy(chg1) else chg2)
                return ((cons(hd, cons(head(tail(expr)), cons(orhs, obody))) if al_truthy(anyc) else expr), None, (ok2 if al_truthy(ok1) else None), anyc, ([sym("opaque"), cons(rpc, bcerts)] if al_truthy(anyc) else None))
        elif al_eq(hd, sym("cond")):
            ocl, ok, chg, cpc = xao_opt_cond_clauses(tail(expr), laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, nd, None, None, True, None)
            return ((cons(sym("cond"), ocl) if al_truthy(chg) else expr), None, ok, chg, (cpc if al_truthy(chg) else None))
        elif (al_eq(hd, sym("case")) and (xao_proper_list_len(expr) >= 2)):
            oscrut, ssteps, ok1, chg1, spc = xao_optimize_expr_rec_d(head(tail(expr)), laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, nd)
            civ = xao_drop_setq_iv(head(tail(expr)), has_setq, int_vars)
            ocl, ok2, chg2, cpc = xao_opt_case_clauses(tail(tail(expr)), laws, max_iters, node_cap, impure_fns, shadow, civ, has_setq, epset, nd, None, None, True, None)
            anyc = (chg1 if al_truthy(chg1) else chg2)
            return ((cons(sym("case"), cons(oscrut, ocl)) if al_truthy(anyc) else expr), None, (ok2 if al_truthy(ok1) else None), anyc, ([sym("opaque"), [spc, cpc]] if al_truthy(anyc) else None))
        elif (al_eq(hd, sym("match")) and (xao_proper_list_len(expr) >= 2)):
            oscrut, ssteps, ok1, chg1, spc = xao_optimize_expr_rec_d(head(tail(expr)), laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, nd)
            scrut_k = xao_scrutinee_pvar_kind_ctx(
                head(tail(expr)),
                xao_expr_may_be_non_int_ctx_p(head(tail(expr)), shadow, int_vars, epset),
                shadow,
                int_vars,
                epset
            )
            iv0 = xao_drop_setq_iv(head(tail(expr)), has_setq, int_vars)
            ocl, ok2, chg2, cpc = xao_opt_match_clauses(tail(tail(expr)), head(tail(expr)), laws, max_iters, node_cap, impure_fns, shadow, iv0, has_setq, epset, scrut_k, nd, None, None, True, None)
            anyc = (chg1 if al_truthy(chg1) else chg2)
            return ((cons(sym("match"), cons(oscrut, ocl)) if al_truthy(anyc) else expr), None, (ok2 if al_truthy(ok1) else None), anyc, ([sym("opaque"), [spc, cpc]] if al_truthy(anyc) else None))
        elif (al_eq(hd, sym("recv-match")) and (xao_proper_list_len(expr) >= 1)):
            ocl, ok, chg, cpc = xao_opt_recv_clauses(tail(expr), laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, nd, None, None, True, None)
            return ((cons(sym("recv-match"), ocl) if al_truthy(chg) else expr), None, ok, chg, (cpc if al_truthy(chg) else None))
        elif (al_eq(hd, sym("if-some")) or al_eq(hd, sym("when-some"))):
            return xao_t18_opt_some(
                hd,
                expr,
                laws,
                max_iters,
                node_cap,
                impure_fns,
                shadow,
                int_vars,
                has_setq,
                epset,
                nd
            )
        elif (al_eq(hd, sym("if-match")) or al_eq(hd, sym("when-match"))):
            return xao_t18_opt_ifmatch(
                hd,
                expr,
                laws,
                max_iters,
                node_cap,
                impure_fns,
                shadow,
                int_vars,
                has_setq,
                epset,
                nd
            )
        elif (al_eq(hd, sym("module")) or al_eq(hd, sym("import"))):
            return (expr, None, True, None, None)
        elif al_eq(hd, sym("while")):
            iv_w = xao_drop_setq_iv_list(tail(expr), has_setq, int_vars)
            oargs, ok, chg, certs = xao_opt_expr_list_d(tail(expr), laws, max_iters, node_cap, impure_fns, shadow, iv_w, has_setq, epset, nd, None, None, True, None)
            return ((cons(sym("while"), oargs) if al_truthy(chg) else expr), None, ok, chg, ([sym("opaque"), certs] if al_truthy(chg) else None))
        elif (al_eq(hd, sym("progn")) or
            al_eq(hd, sym("with-arena")) or
            al_eq(hd, sym("catch-return")) or
            al_eq(hd, sym("return-val"))):
            oargs, ok, chg, certs = xao_opt_expr_list_d(tail(expr), laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, nd, None, None, True, None)
            return ((cons(hd, oargs) if al_truthy(chg) else expr), None, ok, chg, ([sym("opaque"), certs] if al_truthy(chg) else None))
        elif (al_eq(hd, sym("setq")) and al_truthy(xao_list_len_eq_fast(expr, 3))):
            ov, vsteps, ok, chg, vpc = xao_optimize_expr_rec_d(nth(2, expr), laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, nd)
            return (([sym("setq"), head(tail(expr)), ov] if al_truthy(chg) else expr), None, ok, chg, ([sym("opaque"), [vpc]] if al_truthy(chg) else None))
        elif al_eq(hd, sym("defvar")):
            return (expr, None, True, None, None)
        elif (hd in shadow):
            oargs0, ok, chg0, certs0 = xao_opt_expr_list_d(tail(expr), laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, nd, None, None, True, None)
            oargs = xao_keep_vec_tag(hd, tail(expr), oargs0)
            chg = (al_bool((not al_equal(oargs, tail(expr)))) if al_truthy(chg0) else None)
            certs = (certs0 if al_eq(oargs, oargs0) else cons(None, tail(certs0)))
            return ((cons(hd, oargs) if al_truthy(chg) else expr), None, ok, chg, ([sym("opaque"), certs] if al_truthy(chg) else None))
        else:
            return xao_opt_rec_app(hd, expr, laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, root_k, nd)

# xao-optimize-expr-rec-k-d arm for let/par-let: optimizes the bindings and then the body under the parallel
# binding envs, returning (values expr steps ok changed cert) with a let cert when the shape allows it.
def xao_opt_rec_let(hd, expr, laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, depth: int):
    if (not (al_truthy(xao_proper_list_p(head(tail(expr)))) and
        al_truthy(xao_valid_let_binds_with_p(head(tail(expr)), None, epset)))):
        return (expr, None, True, None, None)
    else:
        muts = (
            xao_collect_setq_vars_list(tail(tail(expr)), xao_binds_rhs_setq_syms(head(tail(expr)), None))
            if al_truthy(has_setq)
            else None
        )
        iv0 = (int_vars if (muts is None) else xao_intvars_del_mut_syms(muts, int_vars))
        obinds, ok1, chg1, bcerts = xao_opt_bindings(head(tail(expr)), laws, max_iters, node_cap, impure_fns, shadow, iv0, has_setq, epset, depth, None, None, True, None)
        bsh, biv0 = xao_let_update_envs_ctx(obinds, shadow, iv0, shadow, iv0, epset)
        biv = (biv0 if (muts is None) else xao_intvars_del_mut_syms(muts, biv0))
        obody, ok2, chg2, body_certs = xao_opt_expr_list_d(tail(tail(expr)), laws, max_iters, node_cap, impure_fns, bsh, biv, has_setq, epset, depth, None, None, True, None)
        anyc = (chg1 if al_truthy(chg1) else chg2)
        pc = (None if (not al_truthy(anyc)) else ([sym("let"), bcerts, head(body_certs)] if (al_eq(hd, sym("let")) and
            al_truthy(xao_list_len_eq_fast(obody, 1)) and
            al_truthy(xao_valid_let_binds_with_p(head(tail(expr)), None, epset))) else [sym("opaque"), xao_append_fast(xao_bcerts_pcerts(bcerts, None), body_certs)]))
        return ((cons(hd, cons(obinds, obody)) if al_truthy(anyc) else expr), None, (ok2 if al_truthy(ok1) else None), anyc, pc)

# xao-optimize-expr-rec-k-d arm for let*: optimizes the bindings sequentially and the body under the final
# envs, returning (values expr steps ok changed cert) with a let* cert when the shape allows it.
def xao_opt_rec_letstar(expr, laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, depth: int):
    if (not (al_truthy(xao_proper_list_p(head(tail(expr)))) and
        al_truthy(xao_valid_let_binds_with_p(head(tail(expr)), None, epset)))):
        return (expr, None, True, None, None)
    else:
        muts = (
            xao_collect_setq_vars_list(tail(tail(expr)), xao_binds_rhs_setq_syms(head(tail(expr)), None))
            if al_truthy(has_setq)
            else None
        )
        iv0 = (int_vars if (muts is None) else xao_intvars_del_mut_syms(muts, int_vars))
        obinds, bsh, biv, binfo = xao_opt_letstar_bindings(head(tail(expr)), laws, max_iters, node_cap, impure_fns, shadow, iv0, has_setq, epset, muts, depth, None, None, True, None)
        ok1 = al_at(binfo, 0)
        chg1 = al_at(binfo, 1)
        bcerts = al_at(binfo, 2)
        obody, ok2, chg2, body_certs = xao_opt_expr_list_d(tail(tail(expr)), laws, max_iters, node_cap, impure_fns, bsh, biv, has_setq, epset, depth, None, None, True, None)
        anyc = (chg1 if al_truthy(chg1) else chg2)
        pc = (None if (not al_truthy(anyc)) else ([sym("let*"), bcerts, head(body_certs)] if (al_truthy(xao_list_len_eq_fast(obody, 1)) and
            al_truthy(xao_valid_let_binds_with_p(head(tail(expr)), None, epset))) else [sym("opaque"), xao_append_fast(xao_bcerts_pcerts(bcerts, None), body_certs)]))
        return ((cons(sym("let*"), cons(obinds, obody)) if al_truthy(anyc) else expr), None, (ok2 if al_truthy(ok1) else None), anyc, pc)

# xao-optimize-expr-rec-k-d arm for lambda: optimizes the body under the param-shadowed envs and never lets a
# rewritten first body form be re-read as a -> return annotation.
def xao_opt_rec_lambda(expr, laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, depth: int):
    lok, params, rpre, body = xao_split_lambda_parts_with(expr, epset)
    if (lok is None):
        return (expr, None, True, None, None)
    else:
        psh = xao_shadow_add_params(params, shadow)
        piv0 = xao_intvars_update_binder_params_al(params, int_vars, xao_tctx_caller_aliases(epset))
        piv = xao_drop_setq_iv_list(body, has_setq, piv0)
        obody0, ok, chg0, certs0 = xao_opt_expr_list_d(body, laws, max_iters, node_cap, impure_fns, psh, piv, has_setq, epset, depth, None, None, True, None)
        hijack = (
            (
                al_bool((rpre is None)) and
                (
                    pairp(obody0) and
                    (
                        symbolp(head(obody0)) and
                        (
                            al_equal(string_downcase(str(head(obody0))), "->") and
                            al_bool((not (symbolp(head(body)) and al_equal(string_downcase(str(head(body))), "->"))))
                        )
                    )
                )
            )
            if al_truthy(chg0)
            else None
        )
        obody = (cons(head(body), tail(obody0)) if al_truthy(hijack) else obody0)
        chg = (
            (al_bool((not al_truthy(hijack))) or al_bool((not al_equal(obody, body))))
            if al_truthy(chg0)
            else None
        )
        certs = ((cons(None, tail(certs0)) if al_truthy(chg) else None) if al_truthy(hijack) else certs0)
        return ((cons(sym("lambda"), cons(params, xao_append_fast(rpre, obody))) if al_truthy(chg) else expr), None, ok, chg, ([sym("opaque"), certs] if al_truthy(chg) else None))

# True when list `xs` has strictly more than `lim` elements without computing its full length.
# local
def xao_list_len_gt_p(xs, lim: int) -> bool:
    if (not pairp(xs)):
        return None
    elif (lim <= 0):
        return True
    else:
        return xao_list_len_gt_p(tail(xs), al_wrap((lim - 1)))

# True when any directed rule in `drs` has a root pattern matching `arity` arguments.
# local
def xao_dr_list_arity_p(drs: list[list[Any]], arity: int) -> bool:
    if (drs is None):
        return None
    elif al_truthy((
        lambda pat:
            (
                (xao_list_len_eq(nth(2, pat), arity) if al_eq(head(pat), sym("papp")) else None)
                if pairp(pat)
                else None
            )
    )(al_at(head(drs), 2))):
        return True
    else:
        return xao_dr_list_arity_p(tail(drs), arity)

# True when a call `(hd a1 ... aN)` can match any directed rule or root constant-fold pass at its own head.
# local
def xao_root_can_match_p(hd, arity: int, law_idx, root_k) -> bool:
    return al_or(
        (
            al_or(
                xao_const_fold_op_p(hd),
                lambda: (
                    al_eq(root_k, sym("i64")) and
                    (al_eq(hd, sym("+")) or (al_eq(hd, sym("-")) or al_eq(hd, sym("*"))))
                )
            )
            if al_num_eq(arity, 2)
            else None
        ),
        lambda: xao_dr_list_arity_p(al_map_get_or(al_at(law_idx, 1), hd, None), arity)
    )

# xao-optimize-expr-rec-k-d arm for a regular call: classifies special descendants and relevant law ops, then
# optimizes args and runs the e-graph on the rebuilt call (root-k applies to this root only).
def xao_opt_rec_app(hd, expr, laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, root_k, depth: int):
    law_idx = xao_ensure_law_index(laws)
    lit_rules = al_at(law_idx, 2)
    rel_ops = al_at(law_idx, 3)
    cls = xao_classify_expr_loop(tail(expr), rel_ops, shadow, al_bool((hd in rel_ops)))
    wide_split = (
        (
            (
                al_bool((not al_truthy(xao_root_can_match_p(hd, xao_proper_list_len(tail(expr)), law_idx, root_k))))
                if al_truthy(xao_list_len_gt_p(tail(expr), 8))
                else None
            )
            if (lit_rules is None)
            else None
        )
        if al_num_eq(cls, 1)
        else None
    )
    if (al_num_eq(cls, 0) and (lit_rules is None)):
        return (expr, None, True, None, None)
    elif (al_num_eq(cls, 2) or al_truthy(wide_split)):
        oargs0, ok1, chg10, arg_certs0 = xao_opt_expr_list_d(tail(expr), laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, depth, None, None, True, None)
        oargs = xao_keep_vec_tag(hd, tail(expr), oargs0)
        chg1 = (al_bool((not al_equal(oargs, tail(expr)))) if al_truthy(chg10) else None)
        arg_certs = (arg_certs0 if al_eq(oargs, oargs0) else cons(None, tail(arg_certs0)))
        rebuilt = (cons(hd, oargs) if al_truthy(chg1) else expr)
        iv_outer = xao_drop_setq_iv_list(oargs, has_setq, int_vars)
        if al_truthy(wide_split):
            return (rebuilt, None, ok1, chg1, ([sym("app"), hd, tail(expr), oargs, arg_certs, None] if al_truthy(chg1) else None))
        else:
            opt2, steps2, ok2, chg2 = xao_egraph_optimize_single_k_ctx(rebuilt, law_idx, max_iters, node_cap, impure_fns, shadow, iv_outer, root_k, epset)
            anyc = (chg1 if al_truthy(chg1) else chg2)
            return (opt2, steps2, (ok2 if al_truthy(ok1) else None), anyc, ([sym("app"), hd, tail(expr), oargs, arg_certs, steps2] if al_truthy(anyc) else None))
    else:
        opt1, steps1, ok1, chg1 = xao_egraph_optimize_single_k_ctx(expr, law_idx, max_iters, node_cap, impure_fns, shadow, int_vars, root_k, epset)
        return (opt1, steps1, ok1, chg1, ([sym("steps"), steps1] if al_truthy(chg1) else None))

# Public single-expression entry returning (values opt-expr steps verified-p)
def xao_optimize_expr(expr, laws, max_iters, node_cap):
    law_idx = xao_ensure_law_index(laws)
    has_setq = al_bool((not (xao_collect_setq_vars(expr, None) is None)))
    opt, steps, ok, chg, _pc = xao_optimize_expr_rec(expr, law_idx, max_iters, node_cap, None, {}, {}, has_setq, None)
    return (opt, steps, ok)

# Insert both a symbol and its lowercased form into a linear top-level shadow map.
def xao_put_sym_both(acc: XaoUniqShadowSet, s) -> XaoUniqShadowSet:
    if (not symbolp(s)):
        return acc
    else:
        st = str(s)
        low = string_downcase(st)
        return map_put(map_put(acc, s, True), string_to_symbol(low), True)

# Insert a struct/ADT type name as a type-only shadow entry: it shadows the builtin op but names no runtime value,
# so an existing value binding `t` (a def, defvar or variant of the same name) is never downgraded to `'type`.
def xao_put_sym_type(acc: XaoUniqShadowSet, s) -> XaoUniqShadowSet:
    if (not symbolp(s)):
        return acc
    else:
        low = string_to_symbol(string_downcase(str(s)))
        sv = al_map_get_or(acc, s, None)
        m1: XaoUniqShadowSet = (acc if al_eq(sv, True) else map_put(acc, s, sym("type")))
        lv = al_map_get_or(m1, low, None)
        if al_eq(lv, True):
            return m1
        else:
            return map_put(m1, low, sym("type"))

# Add auto-generated struct accessor (S-field) and updater (S-with-field) names to the top-level shadow map.
def xao_shadow_struct_fields(sn: str, fields: list[Any], acc: XaoUniqShadowSet) -> XaoUniqShadowSet:
    if (fields is None):
        return acc
    else:
        fld = head(fields)
        fsym = (head(fld) if pairp(fld) else fld)
        if (not symbolp(fsym)):
            return xao_shadow_struct_fields(sn, tail(fields), acc)
        else:
            fstr = str(fsym)
            m1: XaoUniqShadowSet = xao_put_sym_both(acc, string_to_symbol((sn + "-" + fstr)))
            m2: XaoUniqShadowSet = xao_put_sym_both(m1, string_to_symbol((sn + "-with-" + fstr)))
            return xao_shadow_struct_fields(sn, tail(fields), m2)

# A one-field struct body `(S (a b))` is ambiguous when `b` is a bare symbol that names no recognized field type
# and no type parameter: it reads either as one typed field `a : b` or as two untyped fields `a` and `b`. Returns
# the second reading's extra field specs, whose generated names may not exist at runtime, or nil when the parse is
# unambiguous.
# local
def xao_struct_ambiguous_extra(r2, tpset: XaoStrSet):
    if (pairp(r2) and (tail(r2) is None) and pairp(head(r2)) and (not pairp(head(head(r2))))):
        f0 = head(r2)
        if (al_truthy(xao_list_len_eq(f0, 2)) and
            al_truthy(xao_non_nil_sym_p(head(tail(f0)))) and
            (not al_truthy(xao_known_field_type_p(head(tail(f0))))) and
            (not (string_downcase(str(head(tail(f0)))) in tpset))):
            return tail(f0)
        else:
            return None
    else:
        return None

# Register the accessor and updater names of an AMBIGUOUS struct field reading as shadow-only (`'type`) entries:
# they still block a same-named builtin rewrite, but they never assert that the name is a defined total value, so
# a reference to one is not treated as non-trapping and cannot be dropped by an `if-same` style rewrite.
# local
def xao_shadow_struct_fields_uncertain(sn: str, fields: list[Any], acc: XaoUniqShadowSet) -> XaoUniqShadowSet:
    if (fields is None):
        return acc
    else:
        fld = head(fields)
        fsym = (head(fld) if pairp(fld) else fld)
        if (not symbolp(fsym)):
            return xao_shadow_struct_fields_uncertain(sn, tail(fields), acc)
        else:
            fstr = str(fsym)
            m1: XaoUniqShadowSet = xao_put_sym_type(acc, string_to_symbol((sn + "-" + fstr)))
            m2: XaoUniqShadowSet = xao_put_sym_type(m1, string_to_symbol((sn + "-with-" + fstr)))
            return xao_shadow_struct_fields_uncertain(sn, tail(fields), m2)

# Add auto-generated ADT variant field accessor (V-field) names to the top-level shadow map.
def xao_shadow_data_var_fields(vn: str, fields: list[Any], acc: XaoUniqShadowSet) -> XaoUniqShadowSet:
    if (fields is None):
        return acc
    else:
        fld = head(fields)
        fsym = (head(fld) if pairp(fld) else fld)
        if (not symbolp(fsym)):
            return xao_shadow_data_var_fields(vn, tail(fields), acc)
        else:
            return xao_shadow_data_var_fields(vn, tail(fields), xao_put_sym_both(acc, string_to_symbol((vn + "-" + str(fsym)))))

# Add ADT variant constructors, predicates (V-p), and field accessors to the top-level shadow map.
def xao_shadow_data_variants(vs: list[Any], acc: XaoUniqShadowSet) -> XaoUniqShadowSet:
    if (vs is None):
        return acc
    else:
        v = head(vs)
        if symbolp(v):
            vstr = str(v)
            m1: XaoUniqShadowSet = xao_put_sym_both(acc, v)
            m2: XaoUniqShadowSet = xao_put_sym_both(m1, string_to_symbol((vstr + "-p")))
            return xao_shadow_data_variants(tail(vs), m2)
        elif (pairp(v) and symbolp(head(v))):
            vstr = str(head(v))
            m1: XaoUniqShadowSet = xao_put_sym_both(acc, head(v))
            m2: XaoUniqShadowSet = xao_put_sym_both(m1, string_to_symbol((vstr + "-p")))
            m3: XaoUniqShadowSet = (xao_shadow_data_var_fields(vstr, tail(v), m2) if al_truthy(xao_proper_list_p(tail(v))) else m2)
            return xao_shadow_data_variants(tail(vs), m3)
        else:
            return xao_shadow_data_variants(tail(vs), acc)

# Recognize built-in field type annotations to disambiguate single-field vs parenthesized struct definitions.
def xao_known_field_type_p(x) -> bool:
    return al_or(
        xao_int_type_p(x),
        lambda: al_or(
            xao_list_type_p(x),
            lambda: al_or(
                xao_sym_bang_p(x),
                lambda: al_or(
                    (
                        (
                            lambda s:
                                (
                                    al_equal(s, "f64") or
                                    (
                                        al_equal(s, "float") or
                                        (
                                            al_equal(s, "bool") or
                                            (
                                                al_equal(s, "boolean") or
                                                (
                                                    al_equal(s, "num") or
                                                    (
                                                        al_equal(s, "number") or
                                                        (
                                                            al_equal(s, "str") or
                                                            (
                                                                al_equal(s, "string") or
                                                                (
                                                                    al_equal(s, "sym") or
                                                                    (
                                                                        al_equal(s, "symbol") or
                                                                        (
                                                                            al_equal(s, "any") or
                                                                            (
                                                                                al_equal(s, "val") or
                                                                                (
                                                                                    al_equal(s, "map") or
                                                                                    (
                                                                                        al_equal(s, "vec") or
                                                                                        (
                                                                                            al_equal(s, "vector") or
                                                                                            (
                                                                                                al_equal(s, "pvec") or
                                                                                                (
                                                                                                    al_equal(s, "i64-vec") or
                                                                                                    (
                                                                                                        al_equal(s, "f64-vec") or
                                                                                                        (
                                                                                                            al_equal(s, "f32-vec") or
                                                                                                            (
                                                                                                                al_equal(s, "i32-vec") or
                                                                                                                (
                                                                                                                    al_equal(s, "u8-vec") or
                                                                                                                    (
                                                                                                                        al_equal(s, "pid") or
                                                                                                                        (
                                                                                                                            al_equal(s, "slice") or
                                                                                                                            (
                                                                                                                                al_equal(s, "pair") or
                                                                                                                                (al_equal(s, "future") or (al_equal(s, "fn") or al_equal(s, "function")))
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
                                    )
                                )
                        )(string_downcase(str(x)))
                        if symbolp(x)
                        else None
                    ),
                    lambda: (
                        (
                            (
                                (symbolp(head(x)) and al_bool((not (head(x) is None))))
                                if al_truthy(xao_proper_list_p(x))
                                else None
                            )
                            if (not al_truthy(xao_fl_form_p(x)))
                            else None
                        )
                        if pairp(x)
                        else None
                    )
                )
            )
        )
    )

# Collect generic struct and function type parameter names into a lowercase set for field-list disambiguation and
# typing; a constrained `(tyvar TraitName)` binder registers its tyvar, so it types exactly like a plain type param.
def xao_tparams_set(tps: list[Any], acc: XaoUniqStrSet) -> XaoUniqStrSet:
    if (tps is None):
        return acc
    elif symbolp(head(tps)):
        return xao_tparams_set(tail(tps), map_put(acc, string_downcase(str(head(tps))), True))
    elif (pairp(head(tps)) and al_truthy(xao_non_nil_sym_p(head(head(tps))))):
        return xao_tparams_set(tail(tps), map_put(acc, string_downcase(str(head(head(tps)))), True))
    else:
        return xao_tparams_set(tail(tps), acc)

# Collect function effect parameter names (!e) into a lowercase string set for cap and fn-effect validation.
def xao_eparams_set(eps: list[Any], acc: XaoUniqStrSet) -> XaoUniqStrSet:
    return xao_tparams_set(eps, acc)

# Extract the field specification list from either flat or parenthesized struct/defstruct syntax.
def xao_extract_struct_fields_with(r2, tpset: XaoStrSet):
    if (r2 is None):
        return None
    elif ((tail(r2) is None) and pairp(head(r2))):
        f0 = head(r2)
        if pairp(head(f0)):
            return f0
        elif (al_truthy(xao_list_len_eq(f0, 2)) and
            (al_truthy(xao_known_field_type_p(head(tail(f0)))) or
                (symbolp(head(tail(f0))) and (string_downcase(str(head(tail(f0)))) in tpset)))):
            return r2
        else:
            return f0
    else:
        return r2

# Extract struct field specifications with an empty generic type-parameter set.
def xao_extract_struct_fields(r2):
    return xao_extract_struct_fields_with(r2, {})

# Recognize the Traits v2 `:super` header option keyword, whose following element lists supertraits rather than a
# method spec, so neither contributes a dispatchable method name.
def xao_trait_super_kw_p(x) -> bool:
    return (al_equal(string_downcase(str(x)), ":super") if al_truthy(xao_non_nil_sym_p(x)) else None)

# Fail-closed taint kind a declared type in a result position (a return type or a field type) forces on every call
# site that reads it: `'ret-exact-int` for `int`/`integer` and `'ret-num` for `num`/`number`, else nil. A refined
# type such as `(int (> result 0))` is classified by its base.
def xao_decl_result_taint_kind(ty):
    base = (head(ty) if (pairp(ty) and al_truthy(xao_proper_list_p(ty)) and pairp(tail(ty))) else ty)
    if al_truthy(xao_exact_int_type_p(base)):
        return sym("ret-exact-int")
    elif al_truthy(xao_num_type_p(base)):
        return sym("ret-num")
    else:
        return None

# Alias-aware result taint: a declared `(type ...)` alias of `int` or `num`, plain, refined or generic, taints the
# result exactly like the builtin spelling, so a call or field read through an alias can never reach a fixnum-only
# or trusted custom rewrite as an untyped value.
def xao_decl_result_taint_kind_al(ty, aliases):
    k = xao_decl_result_taint_kind(ty)
    if (not (k is None)):
        return k
    else:
        rk = xao_declared_type_kind_al(ty, aliases)
        if al_eq(rk, sym("exact-int")):
            return sym("ret-exact-int")
        elif al_eq(rk, sym("num")):
            return sym("ret-num")
        else:
            return None

# Record a taint kind under both the exact and the lowercased spelling of a name, matching how shadow entries are
# keyed, so a call site spelled either way is covered.
# local
def xao_taints_put_sym(acc: XaoSymAnyMap, s, k) -> XaoSymAnyMap:
    if ((not symbolp(s)) or (k is None)):
        return acc
    else:
        return map_put(map_put(acc, s, k), string_to_symbol(string_downcase(str(s))), k)

# Declared return type of a def form's tail, or nil: `->` is always the first prefix element (xao-prefix-ret-type).
# local
def xao_defun_decl_ret_type(f):
    rest = tail(tail(tail(f)))
    if (pairp(rest) and
        symbolp(head(rest)) and
        (not (head(rest) is None)) and
        al_equal(string_downcase(str(head(rest))), "->") and
        pairp(tail(rest))):
        return head(tail(rest))
    else:
        return None

# Lowercased names of a type header's type parameters.
# local
def xao_hdr_tparam_names(hdr) -> list[str]:
    return xao_tparam_names_loop(xao_type_hdr_tparams(hdr), None)

# Lowercases each type parameter name, reading a constrained `(tyvar Trait)` binder as its tyvar.
# local
def xao_tparam_names_loop(tps: list[Any], acc: list[str]) -> list[str]:
    if (not pairp(tps)):
        return acc
    else:
        tp = (head(head(tps)) if pairp(head(tps)) else head(tps))
        return xao_tparam_names_loop(tail(tps), (cons(string_downcase(str(tp)), acc) if symbolp(tp) else acc))

# Result taint of one field read: an exact `int` for a raw all-`i64` struct slot, a fail-closed `num` for a field
# typed by a declaration type parameter (its instantiation is unknown at the call site), else the declared type's.
# local
def xao_field_read_taint(fty, tps: list[str], raw: bool, aliases):
    if al_truthy(raw):
        return sym("ret-exact-int")
    elif (symbolp(fty) and
        (not (fty is None)) and
        (not (member(string_downcase(str(fty)), tps) is None))):
        return sym("ret-num")
    else:
        return xao_decl_result_taint_kind_al(fty, aliases)

# Record the `int`/`num` taint of every generated field accessor `<prefix>-<field>` of a struct or ADT variant.
# The `<prefix>-with-<field>` updater returns the aggregate, not the field, so it is never tainted.
# local
def xao_taints_fields(pfx: str, fields: list[Any], acc: XaoSymAnyMap, aliases, tps: list[str], raw: bool) -> XaoSymAnyMap:
    if (fields is None):
        return acc
    else:
        fld = head(fields)
        if (not (pairp(fld) and symbolp(head(fld)) and pairp(tail(fld)))):
            return xao_taints_fields(pfx, tail(fields), acc, aliases, tps, raw)
        else:
            return xao_taints_fields(pfx, tail(fields), xao_taints_put_sym(acc, string_to_symbol((pfx + "-" + str(head(fld)))), xao_field_read_taint(head(tail(fld)), tps, raw, aliases)), aliases, tps, raw)

# Record the field taints of every variant of an ADT declaration.
# local
def xao_taints_data_variants(vs: list[Any], acc: XaoSymAnyMap, aliases, tps: list[str]) -> XaoSymAnyMap:
    if (vs is None):
        return acc
    else:
        v = head(vs)
        if (pairp(v) and symbolp(head(v)) and al_truthy(xao_proper_list_p(tail(v)))):
            return xao_taints_data_variants(tail(vs), xao_taints_fields(str(head(v)), tail(v), acc, aliases, tps, None), aliases, tps)
        else:
            return xao_taints_data_variants(tail(vs), acc, aliases, tps)

# True for a struct the compiler stores with raw 64-bit `i64` slots (monomorphic, 1..6 fields, all `i64`).
# local
def xao_raw_i64_struct_fields_p(tps: list[str], fields: list[Any], aliases) -> bool:
    return (
        (
            (
                xao_raw_i64_ftys_p(xao_field_types_loop(fields, None), aliases)
                if al_truthy(xao_list_all_pairs_p(fields))
                else None
            )
            if al_truthy(xao_proper_list_p(fields))
            else None
        )
        if (tps is None)
        else None
    )

# True when every element is a `(name type)` field spec.
# local
def xao_list_all_pairs_p(xs: list[Any]) -> bool:
    if (xs is None):
        return True
    elif (pairp(head(xs)) and pairp(tail(head(xs)))):
        return xao_list_all_pairs_p(tail(xs))
    else:
        return None

# Declared types of a `(name type)` field-spec list, in order.
# local
def xao_field_types_loop(fs: list[Any], acc: list[Any]) -> list[Any]:
    if (fs is None):
        return reverse(acc)
    else:
        return xao_field_types_loop(tail(fs), cons(head(tail(head(fs))), acc))

# Record the return taint of one trait member: a Traits v2 `(def m ... -> R ...)` default or declaration, or a
# bodyless Wave-T9C spec `(m (params) -> R ...)`.
# local
def xao_taints_trait_member(m, acc: XaoSymAnyMap, aliases) -> XaoSymAnyMap:
    if (not (pairp(m) and al_truthy(xao_proper_list_p(m)) and pairp(tail(m)))):
        return acc
    elif al_truthy(xao_defun_head_p(head(m))):
        if (xao_proper_list_len(m) >= 4):
            return xao_taints_put_sym(acc, xao_fn_hdr_name(head(tail(m))), xao_decl_result_taint_kind_al(xao_defun_decl_ret_type(m), aliases))
        else:
            return acc
    elif al_truthy(xao_non_nil_sym_p(head(m))):
        rest = tail(tail(m))
        if (pairp(rest) and
            symbolp(head(rest)) and
            (not (head(rest) is None)) and
            al_equal(string_downcase(str(head(rest))), "->") and
            pairp(tail(rest))):
            return xao_taints_put_sym(acc, head(m), xao_decl_result_taint_kind_al(head(tail(rest)), aliases))
        else:
            return acc
    else:
        return acc

# Record the return taints of every member of a trait or impl block.
# local
def xao_taints_members(ms: list[Any], acc: XaoSymAnyMap, aliases) -> XaoSymAnyMap:
    if (ms is None):
        return acc
    else:
        return xao_taints_members(tail(ms), xao_taints_trait_member(head(ms), acc, aliases), aliases)

# Add the module-qualified `m/name` spelling of every name a module body declares as tainted.
# local
def xao_taints_prefix_all(ks: list[Any], sub: XaoSymAnyMap, mpfx: str, acc: XaoSymAnyMap) -> XaoSymAnyMap:
    if (ks is None):
        return acc
    else:
        s = head(ks)
        return xao_taints_prefix_all(tail(ks), sub, mpfx, xao_taints_put_sym(acc, string_to_symbol((mpfx + "/" + string_downcase(str(s)))), sub.get(s)))

# Index every declared `int`/`num` result position a call site can read: def, impl and trait method return types
# and struct/ADT field accessors, module-qualified names included. The optimizer keeps no type for a call result,
# so without this index an `int` field or an `int`-returning callee would reach a fixnum-only or trusted custom
# rewrite as an untyped value; with it, every such operand fails closed exactly like an `int` parameter.
def xao_collect_taint_decls_al(forms: list[Any], acc: XaoSymAnyMap, aliases) -> XaoSymAnyMap:
    if (forms is None):
        return acc
    else:
        f = head(forms)
        if (not (pairp(f) and symbolp(head(f)) and pairp(tail(f)) and al_truthy(xao_proper_list_p(f)))):
            return xao_collect_taint_decls_al(tail(forms), acc, aliases)
        else:
            hd = head(f)
            if (al_truthy(xao_defun_head_p(hd)) and
                (xao_proper_list_len(f) >= 4) and
                al_truthy(xao_fn_hdr_valid_p(head(tail(f))))):
                return xao_collect_taint_decls_al(tail(forms), xao_taints_put_sym(acc, xao_fn_hdr_name(head(tail(f))), xao_decl_result_taint_kind_al(xao_defun_decl_ret_type(f), aliases)), aliases)
            elif (al_eq(hd, sym("struct")) or al_eq(hd, sym("defstruct"))):
                sn_sym = xao_type_hdr_name(head(tail(f)))
                if (sn_sym is None):
                    return xao_collect_taint_decls_al(tail(forms), acc, aliases)
                else:
                    tpset = xao_tparams_set(xao_type_hdr_tparams(head(tail(f))), {})
                    tps = xao_hdr_tparam_names(head(tail(f)))
                    fields = xao_extract_struct_fields_with(tail(tail(f)), tpset)
                    raw = xao_raw_i64_struct_fields_p(tps, fields, aliases)
                    acc1 = (
                        acc
                        if (xao_struct_ambiguous_extra(tail(tail(f)), tpset) is None)
                        else xao_taints_fields(str(sn_sym), tail(tail(f)), acc, aliases, tps, raw)
                    )
                    return xao_collect_taint_decls_al(tail(forms), xao_taints_fields(str(sn_sym), fields, acc1, aliases, tps, raw), aliases)
            elif al_eq(hd, sym("newtype")):
                return xao_collect_taint_decls_al(tail(forms), xao_t21a_taint_newtype(f, acc, aliases), aliases)
            elif al_eq(hd, sym("data")):
                if al_truthy(xao_proper_list_p(tail(tail(f)))):
                    return xao_collect_taint_decls_al(tail(forms), xao_taints_data_variants(tail(tail(f)), acc, aliases, xao_hdr_tparam_names(head(tail(f)))), aliases)
                else:
                    return xao_collect_taint_decls_al(tail(forms), acc, aliases)
            elif (al_eq(hd, sym("module")) and symbolp(head(tail(f)))):
                mpfx = string_downcase(str(head(tail(f))))
                mal = xao_taint_module_aliases(tail(tail(f)), aliases)
                sub = xao_collect_taint_decls_al(tail(tail(f)), {}, mal)
                return xao_collect_taint_decls_al(tail(forms), xao_taints_prefix_all(map_keys(sub), sub, mpfx, acc), aliases)
            elif al_truthy(xao_opt_trait_form_p(f)):
                return xao_collect_taint_decls_al(tail(forms), xao_taints_members(tail(tail(f)), acc, aliases), aliases)
            elif al_truthy(xao_opt_impl_form_p(f)):
                return xao_collect_taint_decls_al(tail(forms), xao_taints_members(tail(tail(f)), acc, aliases), aliases)
            elif al_truthy(xao_opt_param_impl_form_p(f)):
                return xao_collect_taint_decls_al(tail(forms), xao_taints_members(tail(tail(tail(f))), acc, aliases), aliases)
            else:
                return xao_collect_taint_decls_al(tail(forms), acc, aliases)

# A module body's own `(type ...)` declarations are in scope for its taints, so collect them over the enclosing
# scope; a malformed declaration set falls back to the enclosing aliases rather than dropping the scope.
# local
def xao_taint_module_aliases(body: list[Any], aliases):
    r = xao_collect_type_aliases_loop(body, ({} if (aliases is None) else aliases))
    if al_truthy(head(r)):
        return tail(r)
    else:
        return aliases

# Index declared `int`/`num` result positions with no alias scope.
def xao_collect_taint_decls(forms: list[Any], acc: XaoSymAnyMap) -> XaoSymAnyMap:
    return xao_collect_taint_decls_al(forms, acc, None)

# Index the declared `int`/`num` result positions of a module body under both their plain and module-qualified
# spellings, so a call inside the module and a qualified call outside it fail closed alike.
def xao_collect_module_taints_al(body: list[Any], mpfx: str, acc: XaoSymAnyMap, aliases) -> XaoSymAnyMap:
    sub = xao_collect_taint_decls_al(body, {}, aliases)
    return xao_taints_prefix_all(map_keys(sub), sub, mpfx, xao_taints_merge(map_keys(sub), sub, acc))

# Index a module body's declared result positions with no alias scope.
def xao_collect_module_taints(body: list[Any], mpfx: str, acc: XaoSymAnyMap) -> XaoSymAnyMap:
    return xao_collect_module_taints_al(body, mpfx, acc, None)

# Merge one taint map into another, keeping every entry of both.
def xao_taints_merge(ks: list[Any], src: XaoSymAnyMap, dst: XaoSymAnyMap) -> XaoSymAnyMap:
    if (ks is None):
        return dst
    else:
        return xao_taints_merge(tail(ks), src, map_put(dst, head(ks), src.get(head(ks))))

# A trait method name is callable wherever the trait is in scope and dispatches to an impl, so it shadows any
# same-named builtin for the whole file; bodyless member specs contribute their head symbol, Traits v2 `(def m ...)`
# default methods contribute the declared method name, and a `:super` option with its supertrait list contributes none.
def xao_shadow_trait_members(ms: list[Any], acc: XaoUniqShadowSet) -> XaoUniqShadowSet:
    if (ms is None):
        return acc
    else:
        m = head(ms)
        if al_truthy(xao_trait_super_kw_p(m)):
            return xao_shadow_trait_members((tail(tail(ms)) if pairp(tail(ms)) else None), acc)
        elif (pairp(m) and al_truthy(xao_defun_head_p(head(m))) and pairp(tail(m))):
            mn = xao_fn_hdr_name(head(tail(m)))
            return xao_shadow_trait_members(tail(ms), (xao_put_sym_both(acc, mn) if al_truthy(xao_non_nil_sym_p(mn)) else acc))
        elif (pairp(m) and al_truthy(xao_non_nil_sym_p(head(m)))):
            return xao_shadow_trait_members(tail(ms), xao_put_sym_both(acc, head(m)))
        else:
            return xao_shadow_trait_members(tail(ms), acc)

# Collect all top-level definitions (defuns, defvars, structs, ADTs, traits, and module-qualified names) that shadow builtins.
def xao_collect_top_shadow(forms: list[Any], acc: XaoUniqShadowSet) -> XaoUniqShadowSet:
    if (forms is None):
        return acc
    else:
        f = head(forms)
        if (not (pairp(f) and symbolp(head(f)) and pairp(tail(f)))):
            return xao_collect_top_shadow(tail(forms), acc)
        else:
            hd = head(f)
            if (al_truthy(xao_defun_head_p(hd)) and al_truthy(xao_fn_hdr_valid_p(head(tail(f))))):
                return xao_collect_top_shadow(tail(forms), xao_put_sym_both(acc, xao_fn_hdr_name(head(tail(f)))))
            elif (al_truthy(xao_defun_head_p(hd)) and
                pairp(head(tail(f))) and
                al_truthy(xao_non_nil_sym_p(head(head(tail(f)))))):
                return xao_collect_top_shadow(tail(forms), xao_put_sym_both(acc, head(head(tail(f)))))
            elif (al_truthy(xao_defun_head_p(hd)) and al_truthy(xao_non_nil_sym_p(head(tail(f))))):
                return xao_collect_top_shadow(tail(forms), xao_put_sym_both(acc, head(tail(f))))
            elif (al_eq(hd, sym("defvar")) and symbolp(head(tail(f)))):
                return xao_collect_top_shadow(tail(forms), xao_put_sym_both(acc, head(tail(f))))
            elif (al_eq(hd, sym("defstruct")) or al_eq(hd, sym("struct"))):
                sn_sym = xao_type_hdr_name(head(tail(f)))
                if (sn_sym is None):
                    return xao_collect_top_shadow(tail(forms), acc)
                else:
                    sn = str(sn_sym)
                    tpset = xao_tparams_set(xao_type_hdr_tparams(head(tail(f))), {})
                    fields = xao_extract_struct_fields_with(tail(tail(f)), tpset)
                    extra = xao_struct_ambiguous_extra(tail(tail(f)), tpset)
                    m1: XaoUniqShadowSet = xao_put_sym_type(acc, sn_sym)
                    m2: XaoUniqShadowSet = xao_put_sym_both(m1, string_to_symbol(("make-" + sn)))
                    m3: XaoUniqShadowSet = xao_put_sym_both(m2, string_to_symbol((sn + "-p")))
                    m4: XaoUniqShadowSet = (
                        xao_shadow_struct_fields(sn, fields, m3)
                        if (extra is None)
                        else xao_shadow_struct_fields_uncertain(sn, extra, xao_shadow_struct_fields(sn, [head(fields)], m3))
                    )
                    return xao_collect_top_shadow(tail(forms), m4)
            elif al_eq(hd, sym("newtype")):
                return xao_collect_top_shadow(tail(forms), xao_t21a_shadow_newtype(f, acc))
            elif al_eq(hd, sym("data")):
                tn_sym = xao_type_hdr_name(head(tail(f)))
                if (tn_sym is None):
                    return xao_collect_top_shadow(tail(forms), acc)
                else:
                    tn = str(tn_sym)
                    m1: XaoUniqShadowSet = xao_put_sym_type(acc, tn_sym)
                    m2: XaoUniqShadowSet = xao_put_sym_both(m1, string_to_symbol((tn + "-p")))
                    m3: XaoUniqShadowSet = (
                        xao_shadow_data_variants(tail(tail(f)), m2)
                        if al_truthy(xao_proper_list_p(tail(tail(f))))
                        else m2
                    )
                    return xao_collect_top_shadow(tail(forms), m3)
            elif (al_eq(hd, sym("module")) and symbolp(head(tail(f)))):
                mpfx = string_downcase(str(head(tail(f))))
                sub = xao_collect_top_shadow(tail(tail(f)), {})
                acc1: XaoUniqShadowSet = xao_shadow_prefix_all(map_keys(sub), sub, mpfx, acc)
                return xao_collect_top_shadow(tail(forms), acc1)
            elif al_truthy(xao_opt_trait_form_p(f)):
                return xao_collect_top_shadow(tail(forms), xao_shadow_trait_members(tail(tail(f)), xao_put_sym_type(xao_t18b_shadow_trait(f, acc), head(head(tail(f))))))
            elif al_truthy(xao_opt_impl_form_p(f)):
                return xao_collect_top_shadow(tail(forms), xao_collect_top_shadow(tail(tail(f)), acc))
            elif al_truthy(xao_opt_param_impl_form_p(f)):
                return xao_collect_top_shadow(tail(forms), xao_collect_top_shadow(tail(tail(tail(f))), acc))
            else:
                return xao_collect_top_shadow(tail(forms), acc)

# Add module-qualified (mod/sym) shadow-only entries for every symbol defined inside a module.
# Marked `'type` (non-`t`) so unexported/unimported qualified names block builtin rewrites without becoming droppable total values.
def xao_shadow_prefix_all(ks: list[Any], sub, mpfx: str, acc: XaoUniqShadowSet) -> XaoUniqShadowSet:
    if (ks is None):
        return acc
    else:
        s = head(ks)
        q = string_to_symbol((mpfx + "/" + string_downcase(str(s))))
        return xao_shadow_prefix_all(tail(ks), sub, mpfx, map_put(acc, q, sym("type")))

# Insert shadow-only (`'type`) entries from `ks` into `dst` without downgrading existing proven value bindings (`t`).
def xao_shadow_merge_op_only_loop(ks: list[Any], dst: XaoShadowSet) -> XaoShadowSet:
    if (ks is None):
        return dst
    else:
        k = head(ks)
        return xao_shadow_merge_op_only_loop(tail(ks), (dst if al_eq(al_map_get_or(dst, k, None), True) else map_put(dst, k, sym("type"))))

# Merge operator-shadowing entries from `extra` into `base` without claiming imported/external symbols are droppable values.
def xao_shadow_merge_op_only(base: XaoShadowSet, extra: XaoShadowSet) -> XaoShadowSet:
    return xao_shadow_merge_op_only_loop(map_keys(extra), base)

# Insert entries from `src` into `dst`, setting `t` for value bindings and `'type` for shadow-only entries without downgrading existing `t` bindings.
def xao_shadow_merge_preserve_loop(ks: list[Any], src: XaoShadowSet, dst: XaoShadowSet) -> XaoShadowSet:
    if (ks is None):
        return dst
    else:
        k = head(ks)
        v = src.get(k)
        ndst = (map_put(dst, k, True) if al_eq(v, True) else (dst if al_eq(al_map_get_or(dst, k, None), True) else map_put(dst, k, sym("type"))))
        return xao_shadow_merge_preserve_loop(tail(ks), src, ndst)

# Merge shadow entries from `extra` into `base`, preserving existing `t` value bindings while keeping shadow-only `'type` entries non-`t`.
def xao_shadow_merge_preserve_val(base: XaoShadowSet, extra: XaoShadowSet) -> XaoShadowSet:
    return xao_shadow_merge_preserve_loop(map_keys(extra), extra, base)

# Copy all entries from one map into another over an explicit key list.
def xao_shadow_merge_loop[K, V](ks: list[K], src: dict[K, V], dst: dict[K, V]) -> dict[K, V]:
    if (ks is None):
        return dst
    else:
        return xao_shadow_merge_loop(tail(ks), src, map_put(dst, head(ks), src.get(head(ks))))

# Merge two maps without mutating either input (entries in `b` override `a`).
def xao_shadow_merge[K, V](a: dict[K, V], b: dict[K, V]) -> dict[K, V]:
    return xao_shadow_merge_loop(map_keys(b), b, a)

# Check whether a rewritten defun can emit a complete Lean 4 soundness theorem with step-replay verification under `piv`/`law-map`/`tctx`.
# local
def xao_defun_certifiable_p_ctx(params, allow_big, orig_body, opt_body, body_certs, chg, ok, psh, piv, law_map, bmap, tctx):
    if ((chg is None) or
        (ok is None) or
        (not al_truthy(xao_list_len_eq(orig_body, 1))) or
        (not al_truthy(xao_list_len_eq(opt_body, 1))) or
        (not al_truthy(xao_list_len_eq(body_certs, 1)))):
        return None
    else:
        pok, _binders, vmap, _pmap = xao_build_param_cert_envs(params, allow_big, {}, None, {}, {})
        if (pok is None):
            return None
        else:
            e_orig = head(orig_body)
            e_opt = head(opt_body)
            pc = head(body_certs)
            return (
                xao_cert_pcert_ok_p_ctx(e_orig, e_opt, pc, vmap, psh, piv, law_map, bmap, tctx)
                if (not al_equal(e_orig, e_opt))
                else None
            )

# Check whether a rewritten defun can emit a complete Lean 4 soundness theorem
def xao_defun_certifiable_p(params, allow_big, orig_body, opt_body, body_certs, chg, ok, psh, bmap):
    return xao_defun_certifiable_p_ctx(params, allow_big, orig_body, opt_body, body_certs, chg, ok, psh, None, None, bmap, None)

# Gather explicitly exported symbol names from (export ...) forms inside a module body.
def xao_collect_mod_body_exps(body: list[Any], exps: XaoShadowSet, has_exp: bool) -> tuple[bool, XaoShadowSet]:
    if (body is None):
        return cons(has_exp, exps)
    else:
        f = head(body)
        if (pairp(f) and al_eq(head(f), sym("export")) and al_truthy(xao_proper_list_p(f))):
            return xao_collect_mod_body_exps(tail(body), xao_append_syms_to_map(tail(f), exps), True)
        else:
            return xao_collect_mod_body_exps(tail(body), exps, has_exp)

# Shared-map variant inserting both a symbol and its lowercased spelling into a shadow/export map.
def xao_put_sym_both_shared(acc: XaoShadowSet, s) -> XaoShadowSet:
    if (not symbolp(s)):
        return acc
    else:
        st = str(s)
        low = string_downcase(st)
        return map_put(map_put(acc, s, True), string_to_symbol(low), True)

# Insert a list of symbol names (both exact and lowercased) into a shared shadow/export map.
def xao_append_syms_to_map(xs: list[Any], acc: XaoShadowSet) -> XaoShadowSet:
    if (xs is None):
        return acc
    elif symbolp(head(xs)):
        return xao_append_syms_to_map(tail(xs), xao_put_sym_both_shared(acc, head(xs)))
    else:
        return xao_append_syms_to_map(tail(xs), acc)

# Re-kind one explicit export/import name against the defining module's own shadow map, returning `t` only for
# genuine defined value bindings and `'type` (shadow-only) for types or missing names.
def xao_export_kind(s, own):
    if (al_eq(al_map_get_or(own, s, None), True) or
        al_eq(al_map_get_or(own, string_to_symbol(string_downcase(str(s))), None), True)):
        return True
    else:
        return sym("type")

# Carry each key of an explicit (export ...) map over at the kind the module body actually defines it with.
def xao_rekind_exports_loop(ks: list[Any], own, acc: XaoUniqShadowSet) -> XaoUniqShadowSet:
    if (ks is None):
        return acc
    else:
        k = head(ks)
        return xao_rekind_exports_loop(tail(ks), own, map_put(acc, k, xao_export_kind(k, own)))

# Project an explicit module export map onto the module body's definition kinds: an exported struct/ADT type name
# names no runtime value, so importers must not treat it as a bound value.
def xao_rekind_exports(exps, own) -> XaoShadowSet:
    return xao_rekind_exports_loop(map_keys(exps), own, {})

# Insert an (import ... :only (...)) name list into a shadow map, marking a symbol as a bound value (`t`) only
# when the module explicitly exports it as a value; otherwise adding a shadow-only `'type` entry.
def xao_append_only_syms(xs: list[Any], emap, acc: XaoShadowSet) -> XaoShadowSet:
    if (xs is None):
        return acc
    elif symbolp(head(xs)):
        s = head(xs)
        low = string_to_symbol(string_downcase(str(s)))
        is_val = (al_bool((not (emap is None))) and al_eq(xao_export_kind(s, emap), True))
        a1 = (map_put(acc, s, True) if al_truthy(is_val) else (acc if al_eq(al_map_get_or(acc, s, None), True) else map_put(acc, s, sym("type"))))
        a2 = (map_put(a1, low, True) if al_truthy(is_val) else (a1 if al_eq(al_map_get_or(a1, low, None), True) else map_put(a1, low, sym("type"))))
        return xao_append_only_syms(tail(xs), emap, a2)
    else:
        return xao_append_only_syms(tail(xs), emap, acc)

# Collect per-module exported symbol sets while keeping exportless modules shadow-only (`'type`).
def xao_collect_mod_exports_with_imps(forms: list[Any], acc: XaoModExports) -> XaoModExports:
    if (forms is None):
        return acc
    else:
        f = head(forms)
        if (pairp(f) and
            al_eq(head(f), sym("module")) and
            (xao_proper_list_len(f) >= 2) and
            symbolp(head(tail(f)))):
            mname = string_downcase(str(head(tail(f))))
            er = xao_collect_mod_body_exps(tail(tail(f)), {}, None)
            emap = (
                xao_rekind_exports(tail(er), xao_collect_top_shadow(tail(tail(f)), {}))
                if al_truthy(head(er))
                else xao_shadow_merge_op_only({}, xao_apply_imports_in_body(tail(tail(f)), acc, xao_collect_top_shadow(tail(tail(f)), {})))
            )
            return xao_collect_mod_exports_with_imps(tail(forms), map_put(acc, mname, emap))
        else:
            return xao_collect_mod_exports_with_imps(tail(forms), acc)

# Return true if `forms` contains a top-level `(module <mname> ...)` matching `mname` case-insensitively.
def xao_has_top_module_p(forms: list[Any], mname: str) -> bool:
    if (forms is None):
        return None
    elif (pairp(head(forms)) and
        al_eq(head(head(forms)), sym("module")) and
        (xao_proper_list_len(head(forms)) >= 2) and
        symbolp(head(tail(head(forms)))) and
        al_equal(string_downcase(str(head(tail(head(forms))))), mname)):
        return True
    else:
        return xao_has_top_module_p(tail(forms), mname)

# Merge exported symbol tables from an externally imported module file (wrapped or bare) into `mod-exps`.
def xao_collect_ext_mod_exports(ext_forms: list[Any], mname: str, mod_exps: XaoModExports) -> XaoModExports:
    me0 = xao_collect_mod_exports(ext_forms, mod_exps)
    me1 = xao_collect_mod_exports_with_imps(ext_forms, me0)
    if al_truthy(xao_has_top_module_p(ext_forms, mname)):
        return me1
    else:
        er = xao_collect_mod_body_exps(ext_forms, {}, None)
        emap = (
            xao_rekind_exports(tail(er), xao_collect_top_shadow(ext_forms, {}))
            if al_truthy(head(er))
            else xao_shadow_merge_op_only({}, xao_apply_imports_in_body(ext_forms, me1, xao_collect_top_shadow(ext_forms, {})))
        )
        return map_put(me1, mname, emap)

# Map each in-file module name to its exported symbol table (keeping exportless modules shadow-only `'type`).
def xao_collect_mod_exports(forms: list[Any], acc: XaoModExports) -> XaoModExports:
    if (forms is None):
        return acc
    else:
        f = head(forms)
        if (pairp(f) and
            al_eq(head(f), sym("module")) and
            (xao_proper_list_len(f) >= 2) and
            symbolp(head(tail(f)))):
            mname = string_downcase(str(head(tail(f))))
            er = xao_collect_mod_body_exps(tail(tail(f)), {}, None)
            own = xao_collect_top_shadow(tail(tail(f)), {})
            emap = (
                xao_rekind_exports(tail(er), own)
                if al_truthy(head(er))
                else xao_shadow_merge_op_only({}, own)
            )
            return xao_collect_mod_exports(tail(forms), map_put(acc, mname, emap))
        else:
            return xao_collect_mod_exports(tail(forms), acc)

# Check whether a byte is a valid leading character of a module or alias segment (ASCII letter or underscore).
def xao_mod_seg_start_p(c: int) -> bool:
    return (
        (al_bool((c >= 65)) and al_bool((c <= 90))) or
        ((al_bool((c >= 97)) and al_bool((c <= 122))) or al_bool(al_num_eq(c, 95)))
    )

# Check whether a byte is valid inside a module or alias segment (alphanumeric, underscore, or hyphen).
def xao_mod_seg_char_p(c: int) -> bool:
    return al_or(
        xao_mod_seg_start_p(c),
        lambda: ((al_bool((c >= 48)) and al_bool((c <= 57))) or al_bool(al_num_eq(c, 45)))
    )

# Tail-recursively validate remaining bytes of a single module alias segment.
def xao_valid_mod_seg_loop(s: str, i: int, n: int) -> bool:
    if (i >= n):
        return True
    elif al_truthy(xao_mod_seg_char_p(al_at(s, i))):
        return xao_valid_mod_seg_loop(s, al_wrap((i + 1)), n)
    else:
        return None

# Validate a single module alias segment (1..64 bytes, leading letter/underscore, rest alphanumeric/_/-).
def xao_valid_mod_seg_p(s: str) -> bool:
    n = al_len(s)
    return (
        (
            (xao_valid_mod_seg_loop(s, 1, n) if al_truthy(xao_mod_seg_start_p(al_at(s, 0))) else None)
            if (n <= 64)
            else None
        )
        if (n >= 1)
        else None
    )

# Tail-recursively validate 1..8 dot-separated module segments with safe identifier characters.
def xao_valid_mod_name_loop(s: str, i: int, n: int, seg_len: int, seg_cnt: int) -> bool:
    if (i >= n):
        return (al_bool((seg_len > 0)) and al_bool((seg_cnt <= 8)))
    else:
        c = al_at(s, i)
        if al_num_eq(c, 46):
            if (al_num_eq(seg_len, 0) or (seg_cnt >= 8)):
                return None
            else:
                return xao_valid_mod_name_loop(s, al_wrap((i + 1)), n, 0, al_wrap((seg_cnt + 1)))
        elif al_num_eq(seg_len, 0):
            if al_truthy(xao_mod_seg_start_p(c)):
                return xao_valid_mod_name_loop(s, al_wrap((i + 1)), n, 1, seg_cnt)
            else:
                return None
        elif al_truthy(xao_mod_seg_char_p(c)):
            return xao_valid_mod_name_loop(s, al_wrap((i + 1)), n, al_wrap((seg_len + 1)), seg_cnt)
        else:
            return None

# Enforce Alien module name syntax (1..64 bytes, 1..8 dotted identifier segments), blocking path traversal.
def xao_valid_mod_name_p(s: str) -> bool:
    n = al_len(s)
    return ((xao_valid_mod_name_loop(s, 0, n, 0, 1) if (n <= 64) else None) if (n >= 1) else None)

# Tail-recursively split a validated dotted module name on '.' into relative path segments.
def xao_split_mod_segs_loop(s: str, i: int, n: int, start: int, acc: XaoStrList) -> XaoStrList:
    if (i >= n):
        return reverse(cons(al_sub(s, start, n), acc))
    elif al_num_eq(al_at(s, i), 46):
        return xao_split_mod_segs_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons(al_sub(s, start, i), acc))
    else:
        return xao_split_mod_segs_loop(s, al_wrap((i + 1)), n, start, acc)

# Map a validated dotted module name like "sub.evil" to its relative file path "sub/evil.aln".
def xao_mod_name_to_relpath(name: str) -> str:
    return (xao_join(xao_split_mod_segs_loop(name, 0, al_len(name), 0, None), "/") + ".aln")

# Return true if every element of an :only symbol list is a symbol without a '/' separator.
def xao_all_syms_no_slash_p(xs: list[Any]) -> bool:
    if (xs is None):
        return True
    elif (symbolp(head(xs)) and (not al_truthy(xao_str_has_slash(str(head(xs)))))):
        return xao_all_syms_no_slash_p(tail(xs))
    else:
        return None

# Strictly parse Alien (import mod [:as alias] [:only (...)]) options, returning #(ok-p alias has-only only-list).
def xao_parse_import_opts_strict(opts: list[Any], alias, has_only: bool, only_list: list[Any]) -> list[Any]:
    if (opts is None):
        return [True, alias, has_only, only_list]
    else:
        k = head(opts)
        if (not symbolp(k)):
            return [None, None, None, None]
        else:
            ks = string_downcase(str(k))
            if al_equal(ks, ":as"):
                if ((not (alias is None)) or (not pairp(tail(opts))) or (not symbolp(head(tail(opts))))):
                    return [None, None, None, None]
                else:
                    al = string_downcase(str(head(tail(opts))))
                    if al_truthy(xao_valid_mod_seg_p(al)):
                        return xao_parse_import_opts_strict(tail(tail(opts)), al, has_only, only_list)
                    else:
                        return [None, None, None, None]
            elif al_equal(ks, ":only"):
                if (al_truthy(has_only) or
                    (not pairp(tail(opts))) or
                    (not al_truthy(xao_proper_list_p(head(tail(opts))))) or
                    (not al_truthy(xao_all_syms_no_slash_p(head(tail(opts)))))):
                    return [None, None, None, None]
                else:
                    return xao_parse_import_opts_strict(tail(tail(opts)), alias, True, head(tail(opts)))
            else:
                return [None, None, None, None]

# Extend the lexical shadow map with any unqualified names brought into scope by an (import ...) form.
def xao_apply_import_shadow(imp_form, mod_exps: XaoModExports, shadow: XaoShadowSet) -> XaoShadowSet:
    if (not (pairp(imp_form) and
        al_eq(head(imp_form), sym("import")) and
        pairp(tail(imp_form)) and
        symbolp(head(tail(imp_form))))):
        return shadow
    else:
        mname = string_downcase(str(head(tail(imp_form))))
        opts = (
            xao_parse_import_opts_strict(tail(tail(imp_form)), None, None, None)
            if al_truthy(xao_proper_list_p(tail(tail(imp_form))))
            else [None, None, None, None]
        )
        opts_ok = al_at(opts, 0)
        alias = al_at(opts, 1)
        has_only = al_at(opts, 2)
        only_list = al_at(opts, 3)
        if (opts_ok is None):
            return shadow
        elif (not (alias is None)):
            return shadow
        elif al_truthy(has_only):
            return xao_append_only_syms(only_list, mod_exps.get(mname), shadow)
        else:
            emap = mod_exps.get(mname)
            if (emap is None):
                return shadow
            else:
                return xao_shadow_merge_preserve_val(shadow, emap)

# Apply all (import ...) forms inside a module body to build its effective shadow map.
def xao_apply_imports_in_body(body: list[Any], mod_exps: XaoModExports, shadow: XaoShadowSet) -> XaoShadowSet:
    if (body is None):
        return shadow
    else:
        f = head(body)
        if (pairp(f) and al_eq(head(f), sym("import"))):
            return xao_apply_imports_in_body(tail(body), mod_exps, xao_apply_import_shadow(f, mod_exps, shadow))
        else:
            return xao_apply_imports_in_body(tail(body), mod_exps, shadow)

# True when some used step names a law that is not a built-in (user-supplied, unchecked).
# Verified counts carry custom-law defuns as 1000000 each; decoded in xao-optimize-program-cert-ex.
def xao_any_custom_name_p(names: XaoStrList, bmap: XaoSymSet) -> bool:
    if (names is None):
        return None
    elif (not (string_to_symbol(head(names)) in bmap)):
        return True
    else:
        return xao_any_custom_name_p(tail(names), bmap)

# Return true if any proof certificate in a function's body used a non-built-in custom law.
def xao_certs_use_custom_p(certs: list[Any], bmap: XaoSymSet) -> bool:
    lnames, _snames = xao_pcert_list_collect_rules(certs, None, None)
    return xao_any_custom_name_p(lnames, bmap)

# Filter a shadow map to ONLY symbols that Lean cert validation/proof emission can ever consult
# (the 34 ops in xao-cert-op-info plus list/let/let*/t/__xa_nil_sym and any builtin/law ops).
# Avoids copying O(N_defuns) top-shadow entries inside every cert record across pmap-vec workers!
def xao_cert_shadow_keys() -> list[Any]:
    return [
        sym("+"),
        sym("-"),
        sym("*"),
        sym("fx+"),
        sym("fx-"),
        sym("fx*"),
        sym("fxand"),
        sym("fxor"),
        sym("fxxor"),
        sym("fxshl"),
        sym("fxshr"),
        sym("fx<"),
        sym("fx>"),
        sym("fx<="),
        sym("fx>="),
        sym("fx="),
        sym("<"),
        sym(">"),
        sym("<="),
        sym(">="),
        sym("="),
        sym("equal"),
        sym("not"),
        sym("null"),
        sym("pairp"),
        sym("numberp"),
        sym("car"),
        sym("cdr"),
        sym("reverse"),
        sym("cons"),
        sym("append"),
        sym("and"),
        sym("or"),
        sym("if"),
        sym("list"),
        sym("let"),
        sym("let*"),
        True,
        sym("__xa_nil_sym"),
        sym("/"),
        sym("mod"),
        sym("eq"),
        sym("stringp"),
        sym("symbolp"),
        sym("vecp"),
        sym("mapp"),
        sym("pidp"),
        sym("f64p"),
        sym("f32-vecp"),
        sym("f64-vecp"),
        sym("i32-vecp"),
        sym("u8-vecp"),
        sym("len"),
        sym("length"),
        sym("string-length"),
        sym("vec-len"),
        sym("map-len"),
        sym("char-code"),
        sym("vec"),
        sym("quote"),
        sym("lambda"),
        sym("progn")
    ]

# Retain only keys from `ks` that appear in shadow map `sh` when building a minimal certificate shadow map,
# carrying each key's kind (`t` value binding vs `'type`) across unchanged.
def xao_narrow_cert_shadow_loop(ks: list[Any], sh: XaoShadowSet, acc: XaoUniqShadowSet) -> XaoUniqShadowSet:
    if (ks is None):
        return acc
    else:
        k = head(ks)
        if (k in sh):
            return xao_narrow_cert_shadow_loop(tail(ks), sh, map_put(acc, k, al_map_get_or(sh, k, True)))
        else:
            return xao_narrow_cert_shadow_loop(tail(ks), sh, acc)

# Project a scope's shadow map onto the fixed set of certificate-relevant operator names so Lean proof certificates stay compact.
def xao_narrow_cert_shadow(sh) -> XaoShadowSet:
    if ((sh is None) or al_num_eq(al_len(sh), 0)):
        return {}
    else:
        return xao_narrow_cert_shadow_loop(xao_cert_shadow_keys(), sh, {})

# Check whether an already-split return base type names a user-defined struct, ADT, or type parameter.
# local
def xao_user_struct_base_with_p(base, _tpset) -> bool:
    if ((base is None) or al_truthy(xao_fl_form_p(base))):
        return None
    elif al_truthy(xao_sym_bang_p(base)):
        return None
    elif symbolp(base):
        return al_bool((not al_truthy(xao_builtin_type_name_p(string_downcase(str(base))))))
    elif (pairp(base) and symbolp(head(base))):
        hs = string_downcase(str(head(base)))
        return (al_equal(hs, "struct") or al_bool((not al_truthy(xao_builtin_type_ctor_p(hs)))))
    else:
        return None

# Check whether an already-split return base type names a user-defined struct, ADT, or type parameter.
def xao_user_struct_base_p(base) -> bool:
    return xao_user_struct_base_with_p(base, None)

# Pure per-defun optimizer with `(type ...)` alias map `aliases`, returning (values opt-form dcnt rcnt vcnt crecs-list).
def xao_opt_one_defun_form_a(f, laws, max_iters, node_cap, impure_fns, top_shadow, require_lean_cert, bmap, aliases):
    kw = nth(0, f)
    fhdr = nth(1, f)
    fname = xao_fn_hdr_name(fhdr)
    tpset = xao_tparams_set(xao_fn_hdr_tparams(fhdr), {})
    epset = xao_eparams_set(xao_fn_hdr_eparams(fhdr), {})
    tctx = xao_make_tctx_full_ctors(epset, xao_env_al(aliases), tpset, xao_env_ctors(aliases))
    params = nth(2, f)
    rest = tail(tail(tail(f)))
    pok, _fps, _rp = xao_parse_params_with(params, True, True, tpset, tctx)
    if (pok is None):
        return (f, 1, 0, 0, None)
    else:
        prefix, body = xao_split_def_parts_with(rest, epset)
        rawret = xao_prefix_ret_type(prefix)
        rbase = (
            None
            if (rawret is None)
            else head(xao_split_ret_refinement_with_ctx(rawret, tpset, tctx, top_shadow))
        )
        rok = (
            al_bool((not al_truthy(xao_def_length_clash_p(params, rawret, tpset, xao_env_al(aliases)))))
            if al_truthy((
                True
                if (rawret is None)
                else (
                    xao_type_expr_p_with_eff(rbase, tpset, tctx, True)
                    if (not al_truthy(xao_inline_refine_type_p(rawret, tpset, tctx)))
                    else None
                )
            ))
            else None
        )
        if (rok is None):
            return (f, 1, 0, 0, None)
        else:
            allow_big = xao_user_struct_base_with_p(rbase, tpset)
            psh, piv0 = xao_split_param_info_al(
    params,
    top_shadow,
    xao_env_taints(aliases),
    allow_big,
    xao_aliases_without_tpset(xao_env_al(aliases), tpset)
)
            setq_vars = xao_collect_setq_vars_list(body, None)
            has_setq = al_bool((not (setq_vars is None)))
            piv = (xao_intvars_del_mut_syms(setq_vars, piv0) if al_truthy(has_setq) else piv0)
            lg = (
                xao_t15_litget_body(body, psh, piv, impure_fns)
                if ((not al_truthy(has_setq)) and al_truthy(xao_t15_litget_on_p(require_lean_cert, bmap)))
                else cons(body, 0)
            )
            lg_chg = (xao_litget_verify_list(body, head(lg), psh, piv, impure_fns) if (tail(lg) > 0) else None)
            body1 = (head(lg) if al_truthy(lg_chg) else body)
            obody00, ok, chg00, body_certs0 = (
    lambda root_k:
        (
            xao_opt_expr_list(body1, laws, max_iters, node_cap, impure_fns, psh, piv, has_setq, tctx, None, None, True, None)
            if (root_k is None)
            else xao_opt_root_body(
                head(body1),
                laws,
                max_iters,
                node_cap,
                impure_fns,
                psh,
                piv,
                has_setq,
                tctx,
                root_k
            )
        )
)(xao_def_root_class(fhdr, prefix, body1))
            chg0 = (chg00 if al_truthy(chg00) else lg_chg)
            obody0 = (obody00 if al_truthy(chg00) else body1)
            obody = (xao_def_body_keep_header(prefix, body, obody0) if al_truthy(chg0) else obody0)
            chg = ((al_eq(obody, obody0) or al_bool((not al_equal(obody, body)))) if al_truthy(chg0) else None)
            body_certs = (body_certs0 if al_eq(obody, obody0) else (None if al_eq(obody, body) else cons(None, tail(body_certs0))))
            cert_psh = (xao_narrow_cert_shadow(psh) if (al_truthy(require_lean_cert) and al_truthy(chg)) else None)
            law_map = (
                al_at(xao_ensure_law_index(laws), 4)
                if (al_truthy(require_lean_cert) and al_truthy(chg))
                else None
            )
            revert_p = (
                (
                    al_bool((not al_truthy(xao_defun_certifiable_p_ctx(params, allow_big, body, obody, body_certs, chg, ok, cert_psh, piv, law_map, bmap, tctx))))
                    if al_truthy(chg)
                    else None
                )
                if al_truthy(require_lean_cert)
                else None
            )
            use_obody = (body if al_truthy(revert_p) else obody)
            use_certs = (None if al_truthy(revert_p) else body_certs)
            use_chg = (None if al_truthy(revert_p) else chg)
            use_ok = (True if al_truthy(revert_p) else ok)
            nf = (
                f
                if (al_truthy(revert_p) or (chg is None))
                else cons(kw, cons(fhdr, cons(params, xao_append_fast(prefix, use_obody))))
            )
            nrcnt = (1 if al_truthy(use_chg) else 0)
            custom_p = (
                (xao_certs_use_custom_p(body_certs, bmap) if al_truthy(use_ok) else None)
                if al_truthy(use_chg)
                else None
            )
            nvcnt = (0 if (not (al_truthy(use_chg) and al_truthy(use_ok))) else (1000000 if al_truthy(custom_p) else 1))
            crecs = (
                [[fname, params, allow_big, body, use_obody, use_certs, use_chg, use_ok, cert_psh, piv, tctx]]
                if (al_truthy(require_lean_cert) and al_truthy(use_chg) and al_truthy(use_ok))
                else None
            )
            return (nf, 1, nrcnt, nvcnt, crecs)

# Pure per-defun optimizer without pre-collected aliases.
def xao_opt_one_defun_form(f, laws, max_iters, node_cap, impure_fns, top_shadow, require_lean_cert, bmap):
    return xao_opt_one_defun_form_a(f, laws, max_iters, node_cap, impure_fns, top_shadow, require_lean_cert, bmap, None)

# Optimize the `def` members of an `(impl (Trait Type) ...)` block with the per-defun optimizer, keeping every
# non-def member verbatim, and accumulate defun/rewrite/verified counts and Lean certificate records in source order.
def xao_opt_impl_members_loop(ms, laws, max_iters, node_cap, impure_fns, top_shadow, require_lean_cert, bmap, aliases, acc, crecs, dcnt, rcnt, vcnt):
    if (ms is None):
        return (reverse(acc), [dcnt, rcnt, vcnt], reverse(crecs))
    else:
        m = head(ms)
        if al_truthy(xao_opt_defun_form_p(m)):
            nm, dd, dr, dv, mcrecs = xao_opt_one_defun_form_a(m, laws, max_iters, node_cap, impure_fns, top_shadow, require_lean_cert, bmap, aliases)
            return xao_opt_impl_members_loop(tail(ms), laws, max_iters, node_cap, impure_fns, top_shadow, require_lean_cert, bmap, aliases, cons(nm, acc), (crecs if (mcrecs is None) else xao_rev_append(mcrecs, crecs)), al_wrap((dcnt + dd)), al_wrap((rcnt + dr)), al_wrap((vcnt + dv)))
        else:
            return xao_opt_impl_members_loop(tail(ms), laws, max_iters, node_cap, impure_fns, top_shadow, require_lean_cert, bmap, aliases, cons(m, acc), crecs, dcnt, rcnt, vcnt)

# Pure per-form optimizer with alias map `aliases`, returning (values opt-form dcnt rcnt vcnt crecs-list).
def xao_opt_one_top_form_a(f, laws, max_iters, node_cap, impure_fns, top_shadow, mod_exps, require_lean_cert, bmap, allow_par, aliases):
    if al_truthy(xao_opt_module_form_p(f)):
        mar = xao_collect_and_validate_aliases_with(tail(tail(f)), xao_env_al(aliases), xao_env_mt(aliases))
        if (al_at(mar, 0) is None):
            return (f, xao_count_defuns(tail(tail(f)), 0), 0, 0, None)
        else:
            mod_shadow = xao_shadow_merge(top_shadow, xao_collect_top_shadow(tail(tail(f)), {}))
            mobody, mcnts, mcrecs = xao_opt_program_loop_ex_a(tail(tail(f)), laws, max_iters, node_cap, impure_fns, mod_shadow, mod_exps, require_lean_cert, bmap, allow_par, xao_pack_tdecls(
    al_at(mar, 1),
    al_at(mar, 2),
    xao_collect_module_taints_al(tail(tail(f)), string_downcase(str(head(tail(f)))), xao_env_taints(aliases), al_at(mar, 1))
))
            return (cons(sym("module"), cons(head(tail(f)), mobody)), al_at(mcnts, 0), al_at(mcnts, 1), al_at(mcnts, 2), mcrecs)
    elif al_truthy(xao_t18b_preserve_impl_p(f, top_shadow)):
        return (f, xao_count_defuns(xao_impl_member_forms(f), 0), 0, 0, None)
    elif al_truthy(xao_opt_impl_form_p(f)):
        impl_shadow = xao_shadow_merge(top_shadow, xao_collect_top_shadow(tail(tail(f)), {}))
        ibody, icnts, icrecs = xao_opt_impl_members_loop(tail(tail(f)), laws, max_iters, node_cap, impure_fns, impl_shadow, require_lean_cert, bmap, aliases, None, None, 0, 0, 0)
        return (cons(sym("impl"), cons(head(tail(f)), ibody)), al_at(icnts, 0), al_at(icnts, 1), al_at(icnts, 2), icrecs)
    elif al_truthy(xao_opt_param_impl_form_p(f)):
        pms = tail(tail(tail(f)))
        pimpl_shadow = xao_shadow_merge(top_shadow, xao_collect_top_shadow(pms, {}))
        pbody, pcnts, pcrecs = xao_opt_impl_members_loop(pms, laws, max_iters, node_cap, impure_fns, pimpl_shadow, require_lean_cert, bmap, aliases, None, None, 0, 0, 0)
        return (cons(sym("impl"), cons(head(tail(f)), cons(nth(2, f), pbody))), al_at(pcnts, 0), al_at(pcnts, 1), al_at(pcnts, 2), pcrecs)
    elif al_truthy(xao_opt_defun_form_p(f)):
        return xao_opt_one_defun_form_a(f, laws, max_iters, node_cap, impure_fns, top_shadow, require_lean_cert, bmap, aliases)
    else:
        return (f, 0, 0, 0, None)

# Pure per-form optimizer returning (values opt-form dcnt rcnt vcnt crecs-list)
def xao_opt_one_top_form(f, laws, max_iters, node_cap, impure_fns, top_shadow, mod_exps, require_lean_cert, bmap, allow_par):
    return xao_opt_one_top_form_a(f, laws, max_iters, node_cap, impure_fns, top_shadow, mod_exps, require_lean_cert, bmap, allow_par, None)

# Packed single-form task wrapper returning (vec opt-form dcnt rcnt vcnt crecs-list)
def xao_opt_one_form_task(f, laws, max_iters, node_cap, impure_fns, top_shadow, require_lean_cert, bmap):
    nf, dd, dr, dv, fcrecs = xao_opt_one_top_form_a(f, laws, max_iters, node_cap, impure_fns, top_shadow, {}, require_lean_cert, bmap, None, None)
    return [nf, dd, dr, dv, fcrecs]

# Sequential program loop with alias map `aliases`, returning (values opt-forms (vec dcnt rcnt vcnt) cert-recs).
def xao_opt_program_seq_loop_m_a(forms, laws, max_iters, node_cap, impure_fns, top_shadow, mod_exps, require_lean_cert, bmap, allow_par, aliases, acc, crecs, dcnt, rcnt, vcnt):
    if (forms is None):
        return (reverse(acc), [dcnt, rcnt, vcnt], reverse(crecs))
    else:
        f = head(forms)
        if (pairp(f) and al_eq(head(f), sym("import"))):
            nshadow = xao_apply_import_shadow(f, mod_exps, top_shadow)
            return xao_opt_program_seq_loop_m_a(tail(forms), laws, max_iters, node_cap, impure_fns, nshadow, mod_exps, require_lean_cert, bmap, allow_par, aliases, cons(f, acc), crecs, dcnt, rcnt, vcnt)
        else:
            nf, dd, dr, dv, fcrecs = xao_opt_one_top_form_a(f, laws, max_iters, node_cap, impure_fns, top_shadow, mod_exps, require_lean_cert, bmap, allow_par, aliases)
            return xao_opt_program_seq_loop_m_a(tail(forms), laws, max_iters, node_cap, impure_fns, top_shadow, mod_exps, require_lean_cert, bmap, allow_par, aliases, cons(nf, acc), (crecs if (fcrecs is None) else xao_rev_append(fcrecs, crecs)), al_wrap((dcnt + dd)), al_wrap((rcnt + dr)), al_wrap((vcnt + dv)))

# Sequential program loop returning (values opt-forms (vec dcnt rcnt vcnt) cert-recs)
def xao_opt_program_seq_loop_m(forms, laws, max_iters, node_cap, impure_fns, top_shadow, mod_exps, require_lean_cert, bmap, allow_par, acc, crecs, dcnt, rcnt, vcnt):
    return xao_opt_program_seq_loop_m_a(forms, laws, max_iters, node_cap, impure_fns, top_shadow, mod_exps, require_lean_cert, bmap, allow_par, None, acc, crecs, dcnt, rcnt, vcnt)

# Sequential whole-program optimization driver collecting in-file module exports and type declarations first.
def xao_opt_program_seq_loop(forms, laws, max_iters, node_cap, impure_fns, top_shadow, require_lean_cert, bmap, allow_par, acc, crecs, dcnt, rcnt, vcnt):
    ar = xao_collect_and_validate_aliases_with(forms, {}, {})
    if (al_at(ar, 0) is None):
        return (forms, [xao_count_defuns(forms, 0), 0, 0], None)
    else:
        return xao_opt_program_seq_loop_m_a(forms, xao_ensure_law_index(laws), max_iters, node_cap, impure_fns, top_shadow, xao_collect_mod_exports(forms, {}), require_lean_cert, bmap, allow_par, xao_pack_tdecls(al_at(ar, 1), al_at(ar, 2), xao_collect_taint_decls_al(forms, {}, al_at(ar, 1))), acc, crecs, dcnt, rcnt, vcnt)

# Pre-tag each top-level form with its effective shadow map across sequential (import ...) forms
def xao_pair_forms_with_shadow(forms, shadow, mod_exps, acc):
    if (forms is None):
        return reverse(acc)
    else:
        f = head(forms)
        if (pairp(f) and al_eq(head(f), sym("import"))):
            nshadow = xao_apply_import_shadow(f, mod_exps, shadow)
            return xao_pair_forms_with_shadow(tail(forms), nshadow, mod_exps, cons(cons(shadow, f), acc))
        else:
            return xao_pair_forms_with_shadow(tail(forms), shadow, mod_exps, cons(cons(shadow, f), acc))

# Optimize a chunk of shadow-tagged top-level forms sequentially under `aliases` and accumulate counts and proof records.
def xao_opt_pforms_seq_loop_a(pforms, laws, max_iters, node_cap, impure_fns, mod_exps, require_lean_cert, bmap, aliases, acc, crecs, dcnt, rcnt, vcnt):
    if (pforms is None):
        return (reverse(acc), [dcnt, rcnt, vcnt], reverse(crecs))
    else:
        pf = head(pforms)
        fshadow = head(pf)
        f = tail(pf)
        nf, dd, dr, dv, fcrecs = xao_opt_one_top_form_a(f, laws, max_iters, node_cap, impure_fns, fshadow, mod_exps, require_lean_cert, bmap, None, aliases)
        return xao_opt_pforms_seq_loop_a(tail(pforms), laws, max_iters, node_cap, impure_fns, mod_exps, require_lean_cert, bmap, aliases, cons(nf, acc), (crecs if (fcrecs is None) else xao_rev_append(fcrecs, crecs)), al_wrap((dcnt + dd)), al_wrap((rcnt + dr)), al_wrap((vcnt + dv)))

# Worker entrypoint optimizing one AST-weighted chunk of top-level forms under `aliases` for pmap-vec parallel execution.
def xao_opt_program_chunk_a(pforms, laws, max_iters, node_cap, impure_fns, mod_exps, require_lean_cert, bmap, aliases):
    oforms, cnts, crecs = xao_opt_pforms_seq_loop_a(pforms, laws, max_iters, node_cap, impure_fns, mod_exps, require_lean_cert, bmap, aliases, None, None, 0, 0, 0)
    return [oforms, cnts, crecs]

# Worker entrypoint optimizing one AST-weighted chunk of top-level forms without pre-collected aliases.
def xao_opt_program_chunk(pforms, laws, max_iters, node_cap, impure_fns, mod_exps, require_lean_cert, bmap):
    return xao_opt_program_chunk_a(pforms, laws, max_iters, node_cap, impure_fns, mod_exps, require_lean_cert, bmap, None)

# AST-weighted 4-chunk deterministic splitter for balanced 4-core pmap-vec dispatch
# Estimate optimization work weight for a top-level form using its AST size (defuns, modules and impls weighted, others 1).
def xao_form_opt_weight(f) -> int:
    if (pairp(f) and
        (al_truthy(xao_defun_head_p(head(f))) or
            al_eq(head(f), sym("module")) or
            al_eq(head(f), sym("impl")))):
        return al_wrap((xao_ast_size(f) + 1))
    else:
        return 1

# Annotate each item with its integer optimization weight using a checked weight function and sum the total weight.
def xao_weigh_items_loop[A](items: list[A], weight_fn: Callable[[A], int], tot: int, acc: list[tuple[int, A]]) -> tuple[int, list[tuple[int, A]]]:
    if (items is None):
        return (tot, reverse(acc))
    else:
        it = head(items)
        w = weight_fn(it)
        return xao_weigh_items_loop(tail(items), weight_fn, al_wrap((tot + w)), cons(cons(w, it), acc))

# Strip weight prefixes from a list of weighted items.
def xao_unwrap_wforms_loop[A, B](wforms: list[tuple[A, B]], acc: list[B]) -> list[B]:
    if (wforms is None):
        return reverse(acc)
    else:
        return xao_unwrap_wforms_loop(tail(wforms), cons(tail(head(wforms)), acc))

# Greedily slice a prefix of weighted items closest to a target weight budget.
def xao_take_weight_chunk[A](wforms: list[tuple[int, A]], target: int, cur_w: int, acc: list[A]) -> tuple[list[A], list[tuple[int, A]], int]:
    if (wforms is None):
        return (reverse(acc), None, cur_w)
    else:
        item = head(wforms)
        w = head(item)
        f = tail(item)
        nw = al_wrap((cur_w + w))
        if ((not (acc is None)) and (nw > target) and (al_wrap((nw - target)) > al_wrap((target - cur_w)))):
            return (reverse(acc), wforms, cur_w)
        else:
            return xao_take_weight_chunk(tail(wforms), target, nw, cons(f, acc))

# Partition items into 4 weight-balanced deterministic chunks using a checked weight function.
def xao_split_4_chunks_by[A](items: list[A], weight_fn: Callable[[A], int]) -> list[list[A]]:
    tot, wforms0 = xao_weigh_items_loop(items, weight_fn, 0, None)
    t0 = al_div(tot, 4)
    ch0, rem1, w0 = xao_take_weight_chunk(wforms0, t0, 0, None)
    remw1 = al_wrap((tot - w0))
    t1 = al_div(remw1, 3)
    ch1, rem2, w1 = xao_take_weight_chunk(rem1, t1, 0, None)
    remw2 = al_wrap((remw1 - w1))
    t2 = al_div(remw2, 2)
    ch2, rem3, _w2 = xao_take_weight_chunk(rem2, t2, 0, None)
    ch3 = xao_unwrap_wforms_loop(rem3, None)
    return [ch0, ch1, ch2, ch3]

# Partition shadow-tagged top-level forms into 4 AST-balanced deterministic chunks for 4-core pmap-vec optimization.
def xao_split_4_chunks(pforms: list[tuple[XaoShadowSet, Any]]) -> list[Any]:
    result = xao_split_4_chunks_by(pforms, (lambda pf: xao_form_opt_weight(tail(pf))))
    assert al_truthy([pair(xao_shadow_set, any)]), "ensures"
    return result

# Run a checked worker function across a vector of work chunks in parallel via pmap-vec.
def xao_pmap_chunks[A, B](worker: Callable[[A], B], chunks: list[A]) -> list[B]:
    return pmap_vec(worker, chunks)

# Reassemble optimized forms, rewrite/verification counts, and Lean cert records from 4 parallel chunks in exact order.
def xao_merge_chunk_results(res: list[list[Any]]) -> tuple[list[Any], list[Any], list[list[Any]]]:
    r0 = al_at(res, 0)
    r1 = al_at(res, 1)
    r2 = al_at(res, 2)
    r3 = al_at(res, 3)
    c0 = al_at(r0, 1)
    c1 = al_at(r1, 1)
    c2 = al_at(r2, 1)
    c3 = al_at(r3, 1)
    dcnt = al_wrap((al_wrap((al_at(c0, 0) + al_at(c1, 0))) + al_wrap((al_at(c2, 0) + al_at(c3, 0)))))
    rcnt = al_wrap((al_wrap((al_at(c0, 1) + al_at(c1, 1))) + al_wrap((al_at(c2, 1) + al_at(c3, 1)))))
    vcnt = al_wrap((al_wrap((al_at(c0, 2) + al_at(c1, 2))) + al_wrap((al_at(c2, 2) + al_at(c3, 2)))))
    oforms = xao_append_fast(
        al_at(r0, 0),
        xao_append_fast(al_at(r1, 0), xao_append_fast(al_at(r2, 0), al_at(r3, 0)))
    )
    crecs = xao_append_fast(
        al_at(r0, 2),
        xao_append_fast(al_at(r1, 2), xao_append_fast(al_at(r2, 2), al_at(r3, 2)))
    )
    return (oforms, [dcnt, rcnt, vcnt], crecs)

# Detect whether a program contains any top-level `import` form so parallel chunking knows whether per-form import shadowing must be precomputed.
def xao_has_top_import_p(forms: list[Any]) -> bool:
    if (forms is None):
        return None
    elif (pairp(head(forms)) and al_eq(head(head(forms)), sym("import"))):
        return True
    else:
        return xao_has_top_import_p(tail(forms))

# Optimize one chunk of top-level forms sharing a uniform `top-shadow` map and `aliases`.
def xao_opt_forms_chunk_uniform_a(forms: list[Any], laws, max_iters: int, node_cap: int, impure_fns, top_shadow: XaoShadowSet, mod_exps: XaoModExports, require_lean_cert: bool, bmap: XaoSymSet, aliases) -> list[Any]:
    oforms, cnts, crecs = xao_opt_program_seq_loop_m_a(forms, laws, max_iters, node_cap, impure_fns, top_shadow, mod_exps, require_lean_cert, bmap, None, aliases, None, None, 0, 0, 0)
    return [oforms, cnts, crecs]

# Optimize one chunk of top-level forms sharing a uniform `top-shadow` map without pre-collected aliases.
def xao_opt_forms_chunk_uniform(forms: list[Any], laws, max_iters: int, node_cap: int, impure_fns, top_shadow: XaoShadowSet, mod_exps: XaoModExports, require_lean_cert: bool, bmap: XaoSymSet) -> list[Any]:
    return xao_opt_forms_chunk_uniform_a(forms, laws, max_iters, node_cap, impure_fns, top_shadow, mod_exps, require_lean_cert, bmap, None)

# Partition plain top-level forms into 4 weight-balanced chunks for parallel optimization via `pmap-vec`.
def xao_split_4_chunks_plain(forms: list[Any]) -> list[list[Any]]:
    return xao_split_4_chunks_by(forms, xao_form_opt_weight)

# Whole-program optimizer with alias map `aliases`, returning (values opt-forms (vec dcnt rcnt vcnt) cert-recs).
def xao_opt_program_loop_ex_a(forms: list[Any], laws, max_iters: int, node_cap: int, impure_fns, top_shadow: XaoShadowSet, mod_exps: XaoModExports, require_lean_cert: bool, bmap: XaoSymSet, allow_par: bool, aliases):
    if ((allow_par is None) or (xao_proper_list_len(forms) < 8)):
        return xao_opt_program_seq_loop_m_a(forms, laws, max_iters, node_cap, impure_fns, top_shadow, mod_exps, require_lean_cert, bmap, allow_par, aliases, None, None, 0, 0, 0)
    elif al_truthy(xao_has_top_import_p(forms)):
        __th_1 = None
        __th_2 = xao_pair_forms_with_shadow(forms, top_shadow, mod_exps, __th_1)
        __th_3 = xao_split_4_chunks(__th_2)
        __th_4 = xao_pmap_chunks((lambda ch: xao_opt_program_chunk_a(ch, laws, max_iters, node_cap, impure_fns, mod_exps, require_lean_cert, bmap, aliases)), __th_3)
        return xao_merge_chunk_results(__th_4)
    else:
        __th_1 = forms
        __th_2 = xao_split_4_chunks_plain(__th_1)
        __th_3 = xao_pmap_chunks((lambda ch: xao_opt_forms_chunk_uniform_a(ch, laws, max_iters, node_cap, impure_fns, top_shadow, mod_exps, require_lean_cert, bmap, aliases)), __th_2)
        return xao_merge_chunk_results(__th_3)

# Whole-program optimizer without pre-collected aliases, returning (values opt-forms (vec dcnt rcnt vcnt) cert-recs).
def xao_opt_program_loop_ex(forms: list[Any], laws, max_iters: int, node_cap: int, impure_fns, top_shadow: XaoShadowSet, mod_exps: XaoModExports, require_lean_cert: bool, bmap: XaoSymSet, allow_par: bool):
    return xao_opt_program_loop_ex_a(forms, laws, max_iters, node_cap, impure_fns, top_shadow, mod_exps, require_lean_cert, bmap, allow_par, None)

# Top-level program optimization loop with module-export and type-declaration resolution and parallel dispatch enabled.
def xao_opt_program_loop(forms: list[Any], laws, max_iters: int, node_cap: int, impure_fns, top_shadow: XaoShadowSet, require_lean_cert: bool, bmap: XaoSymSet):
    ar = xao_collect_and_validate_aliases_with(forms, {}, {})
    if (al_at(ar, 0) is None):
        return (forms, [xao_count_defuns(forms, 0), 0, 0], None)
    else:
        return xao_opt_program_loop_ex_a(forms, laws, max_iters, node_cap, impure_fns, top_shadow, xao_collect_mod_exports(forms, {}), require_lean_cert, bmap, True, xao_pack_tdecls(al_at(ar, 1), al_at(ar, 2), xao_collect_taint_decls_al(forms, {}, al_at(ar, 1))))

# Optimize a whole program under an initial `top-shadow`, `mod-exps`, and pre-resolved external `mod-tdecls` table.
# Wave-T15: `litget` enables the literal-get law (callers pass nil under `--equiv-orig`; it never runs under
# `require-lean-cert` either way).
# local
def xao_optimize_program_cert_with_shadow_ex_t(forms: list[Any], laws, max_iters: int, node_cap: int, require_lean_cert: bool, top_shadow: XaoShadowSet, mod_exps: XaoModExports, mod_tdecls):
    return xao_optimize_program_cert_with_shadow_ex_tl(forms, laws, max_iters, node_cap, require_lean_cert, top_shadow, mod_exps, mod_tdecls, al_bool((not al_truthy(require_lean_cert))))

# Optimize a whole program under an initial `top-shadow`, `mod-exps`, external `mod-tdecls` and the literal-get switch.
def xao_optimize_program_cert_with_shadow_ex_tl(forms: list[Any], laws, max_iters: int, node_cap: int, require_lean_cert: bool, top_shadow: XaoShadowSet, mod_exps: XaoModExports, mod_tdecls, litget: bool):
    orig_nodes = xao_prog_ast_size(forms)
    ar = xao_collect_and_validate_aliases_with(forms, {}, ({} if (mod_tdecls is None) else mod_tdecls))
    if (al_at(ar, 0) is None):
        return (forms, [xao_count_defuns(forms, 0), 0, 0, orig_nodes, orig_nodes, 0], None)
    else:
        aliases = xao_pack_tdecls(al_at(ar, 1), al_at(ar, 2), xao_collect_taint_decls_al(forms, {}, al_at(ar, 1)))
        impure_fns = xao_find_impure_defuns_with(forms, aliases)
        law_idx = xao_ensure_law_index(laws)
        bmap0 = xao_builtin_law_names_map()
        bmap = (
            map_put(bmap0, xao_t15_litget_flag(), True)
            if (al_truthy(litget) and (not al_truthy(require_lean_cert)))
            else bmap0
        )
        oforms, cnts, crecs = xao_opt_program_loop_ex_a(forms, law_idx, max_iters, node_cap, impure_fns, top_shadow, mod_exps, require_lean_cert, bmap, True, aliases)
        rcnt = al_at(cnts, 1)
        opt_nodes = (orig_nodes if al_num_eq(rcnt, 0) else xao_prog_ast_size(oforms))
        return (oforms, [
            al_at(cnts, 0),
            rcnt,
            (al_at(cnts, 2) % 1000000),
            orig_nodes,
            opt_nodes,
            al_div(al_at(cnts, 2), 1000000)
        ], crecs)

# Optimize a whole program under an initial `top-shadow` map and return rewritten forms, node/rewrite statistics, and Lean certificate records.
def xao_optimize_program_cert_with_shadow_ex(forms: list[Any], laws, max_iters: int, node_cap: int, require_lean_cert: bool, top_shadow: XaoShadowSet, mod_exps: XaoModExports):
    return xao_optimize_program_cert_with_shadow_ex_t(forms, laws, max_iters, node_cap, require_lean_cert, top_shadow, mod_exps, {})

# Optimize a whole program under a given `top-shadow` map while computing in-file module exports on demand.
def xao_optimize_program_cert_with_shadow(forms: list[Any], laws, max_iters: int, node_cap: int, require_lean_cert: bool, top_shadow: XaoShadowSet):
    return xao_optimize_program_cert_with_shadow_ex(forms, laws, max_iters, node_cap, require_lean_cert, top_shadow, xao_collect_mod_exports(forms, {}))

# Run whole-program optimization with impurity/shadow analysis, decoding verified vs unverified-custom rewrite counts.
def xao_optimize_program_cert_ex(forms, laws, max_iters, node_cap, require_lean_cert):
    return xao_optimize_program_cert_with_shadow(forms, laws, max_iters, node_cap, require_lean_cert, xao_collect_top_shadow(forms, {}))

# Optimize a program while enforcing Lean 4 certificateability (reverting uncertifiable rewrites).
def xao_optimize_program_cert(forms, laws, max_iters, node_cap):
    return xao_optimize_program_cert_ex(forms, laws, max_iters, node_cap, True)

# Optimize a program without requiring Lean 4 certificate emission, returning forms and summary counts.
def xao_optimize_program(forms, laws, max_iters, node_cap):
    oforms, sv, _crecs = xao_optimize_program_cert_ex(forms, laws, max_iters, node_cap, None)
    return (oforms, al_at(sv, 0), al_at(sv, 1), al_at(sv, 2), al_at(sv, 3), al_at(sv, 4))

