# [Alien pure view (python) | 108 fns, 0 structs | 0 effectful]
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
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Return true when symbol `x` equals any of the listed quoted symbols (evaluating `x` once).
# macro
def xar_cs_m_sym_in(x, *syms):
    go = (lambda self, v, xs, acc: (
        reverse(acc)
        if (xs is None)
        else self(self, v, tail(xs), cons([sym("eq"), v, [sym("quote"), head(xs)]], acc))
    ))
    return [sym("let"), [[sym("x#"), x]], [sym("or"), *(go(go, sym("x#"), syms, None))]]

# Only aliases whose behaviour is identical for EVERY input (including ill-typed ones and
# error messages) may be canonicalized: verified against the compiler.  The polymorphic
# 1-token forms len/at/put/str/sym/int are NOT equivalent to the typed builtins
# (string-length, vec-ref, vec-set, number-to-string, string-to-number, ...): the typed
# ones raise on wrong types or differ on valid input (f64->str 5 = "5.0"), the polymorphic
# ones silently accept, so rewriting one into the other would change behaviour.
def xar_compact_rename_builtin(hn):
    return xar_pjtr_m_str_case(
        hn,
        "string-append"(sym("cat")),
        "substring"(sym("sub")),
        "map-get"(sym("get")),
        "map-get-or"(sym("get-or")),
        "map-has"(sym("has")),
        "map-del"(sym("del")),
        else_(None)
    )

# Record a non-wildcard bound symbol in the compact rewriter's lexical shadow set.
def xar_compact_bind_sym(sym_2, bound):
    if symbolp(sym_2):
        nm = str(sym_2)
        if al_equal(nm, "_"):
            return bound
        else:
            return map_put(bound, nm, True)
    else:
        return bound

# Extract the variable symbol from a possibly typed `let` binder and add it to the lexical shadow
# set.
def xar_compact_bind_lhs(lhs, bound):
    sym_2, _ht, _ty = xar_split_let_lhs(lhs)
    return xar_compact_bind_sym(sym_2, bound)

# Add all parameter symbols (including rest parameters) of a `def`/`lambda` to the compact rewriter's
# shadow set.
def xar_compact_bind_params(ps, bound):
    if (ps is None):
        return bound
    elif pairp(ps):
        sym_2, _ht, _ty = xar_split_typed_item(head(ps))
        return xar_compact_bind_params(tail(ps), xar_compact_bind_sym(sym_2, bound))
    elif symbolp(ps):
        return xar_compact_bind_sym(ps, bound)
    else:
        return bound

# Recursively compact refinement predicates inside typed parameter declarations while leaving plain
# parameters untouched.
def xar_compact_params_list_ctx(ps, bound, stbl, mod_ctx, acc):
    if (ps is None):
        return reverse(acc)
    elif pairp(ps):
        sym_2, has_ty, ty, has_pred, pred = xar_split_typed_param(head(ps))
        if al_truthy(has_pred):
            return xar_compact_params_list_ctx(tail(ps), bound, stbl, mod_ctx, cons([sym_2, ty, xar_compact_expr_ctx(pred, bound, stbl, mod_ctx)], acc))
        else:
            return xar_compact_params_list_ctx(tail(ps), bound, stbl, mod_ctx, cons(head(ps), acc))
    else:
        return xar_rev_append(acc, ps)

# Add all destructured binder variables of an `mv-let`/`bind` form to the compact rewriter's shadow
# set.
def xar_compact_bind_var_list(vars, bound):
    if (vars is None):
        return bound
    elif pairp(vars):
        return xar_compact_bind_var_list(tail(vars), xar_compact_bind_lhs(head(vars), bound))
    elif symbolp(vars):
        return xar_compact_bind_sym(vars, bound)
    else:
        return bound

# Collect lexical binders introduced by a list of match sub-patterns for the compact rewriter.
def xar_compact_pat_bind_list(pats, bound):
    if (pats is None):
        return bound
    elif pairp(pats):
        return xar_compact_pat_bind_list(tail(pats), xar_compact_pat_bind(head(pats), bound))
    else:
        return xar_compact_pat_bind(pats, bound)

# Record bindings introduced by `(record (:k) (:k pat) (:k :opt pat [dflt]) (:k :default e) &open rest)` field specs.
# local
def xar_compact_rec_pat_bind(fs, bound):
    if (not pairp(fs)):
        return bound
    else:
        f = head(fs)
        return xar_compact_rec_pat_bind(tail(fs), ((
            lambda ks:
                (
                    lambda is_kw:
                        (
                            lambda tail_2:
                                (
                                    lambda t0_low:
                                        ((
                                            lambda pun:
                                                (
                                                    bound
                                                    if (al_equal(pun, "_") or al_equal(pun, "t") or al_equal(pun, "nil"))
                                                    else map_put(bound, pun, True)
                                                )
                                        )(string_downcase(al_sub(ks, 1, al_len(ks)))) if (al_truthy(is_kw) and ((tail_2 is None) or al_equal(t0_low, ":default"))) else (xar_compact_pat_bind(head(tail(tail_2)), bound) if (al_equal(t0_low, ":opt") and pairp(tail(tail_2))) else (xar_compact_pat_bind(head(tail_2), bound) if pairp(tail_2) else bound)))
                                )((
                                        string_downcase(str(head(tail_2)))
                                        if (pairp(tail_2) and symbolp(head(tail_2)) and (not (head(tail_2) is None)))
                                        else ""
                                    ))
                        )(tail(f))
                )((al_bool((al_len(ks) > 1)) and al_bool(al_num_eq(al_at(ks, 0), 58))))
        )(str(head(f))) if (pairp(f) and symbolp(head(f)) and (not (head(f) is None))) else (xar_compact_pat_bind(f, bound) if (symbolp(f) and (not (f is None)) and (not al_equal(string_downcase(str(f)), "&open"))) else bound)))

# Record variable symbols bound by a `match` pattern (skipping literals, quotes, `_`, `nil`, `t`) so
# body rewrites respect shadowing.
def xar_compact_pat_bind(pat, bound):
    if ((pat is None) or al_eq(pat, True) or numberp(pat) or f64p(pat) or stringp(pat)):
        return bound
    elif symbolp(pat):
        nm = str(pat)
        if (al_equal(nm, "_") or al_equal(nm, "nil") or al_equal(nm, "t")):
            return bound
        else:
            return map_put(bound, nm, True)
    elif (not pairp(pat)):
        return bound
    elif (symbolp(head(pat)) and
        (al_eq(head(pat), sym("quote")) or al_eq(head(pat), sym("__xa_vec_lit")))):
        return bound
    elif (symbolp(head(pat)) and al_eq(head(pat), sym("record"))):
        return xar_compact_rec_pat_bind(tail(pat), bound)
    elif symbolp(head(pat)):
        return xar_compact_pat_bind_list(tail(pat), bound)
    else:
        return bound

# Apply semantics-preserving compact canonicalization to every expression in a list.
def xar_compact_expr_list_ctx(xs, bound, stbl, mod_ctx, acc):
    if (xs is None):
        return reverse(acc)
    else:
        return xar_compact_expr_list_ctx(tail(xs), bound, stbl, mod_ctx, cons(xar_compact_expr_ctx(head(xs), bound, stbl, mod_ctx), acc))

# Compact parallel `let`/`par-let` binding RHS expressions under the outer shadow set while
# accumulating newly bound names.
def xar_compact_let_bnds_ctx(bnds, outer_bound, cur_bound, stbl, mod_ctx, acc):
    if (bnds is None):
        return (reverse(acc), cur_bound)
    else:
        b = head(bnds)
        if (pairp(b) and pairp(tail(b))):
            lhs = head(b)
            rhs2 = xar_compact_expr_ctx(head(tail(b)), outer_bound, stbl, mod_ctx)
            nb = cons(lhs, cons(rhs2, tail(tail(b))))
            nbound = xar_compact_bind_lhs(lhs, cur_bound)
            return xar_compact_let_bnds_ctx(tail(bnds), outer_bound, nbound, stbl, mod_ctx, cons(nb, acc))
        else:
            return xar_compact_let_bnds_ctx(tail(bnds), outer_bound, xar_compact_bind_lhs(b, cur_bound), stbl, mod_ctx, cons(b, acc))

# Compact sequential `let*` bindings, extending the lexical shadow set after each binding.
def xar_compact_letstar_bnds_ctx(bnds, bound, stbl, mod_ctx, acc):
    if (bnds is None):
        return (reverse(acc), bound)
    else:
        b = head(bnds)
        if (pairp(b) and pairp(tail(b))):
            lhs = head(b)
            rhs2 = xar_compact_expr_ctx(head(tail(b)), bound, stbl, mod_ctx)
            nb = cons(lhs, cons(rhs2, tail(tail(b))))
            nbound = xar_compact_bind_lhs(lhs, bound)
            return xar_compact_letstar_bnds_ctx(tail(bnds), nbound, stbl, mod_ctx, cons(nb, acc))
        else:
            return xar_compact_letstar_bnds_ctx(tail(bnds), xar_compact_bind_lhs(b, bound), stbl, mod_ctx, cons(b, acc))

# Compact every test and body expression across all `(cond ...)` clauses.
def xar_compact_cond_clauses_ctx(clauses, bound, stbl, mod_ctx, acc):
    if (clauses is None):
        return reverse(acc)
    else:
        cl = head(clauses)
        if (pairp(cl) and al_truthy(xar_proper_list_p(cl))):
            return xar_compact_cond_clauses_ctx(tail(clauses), bound, stbl, mod_ctx, cons(xar_compact_expr_list_ctx(cl, bound, stbl, mod_ctx, None), acc))
        else:
            return xar_compact_cond_clauses_ctx(tail(clauses), bound, stbl, mod_ctx, cons(cl, acc))

# Compact `case` clause bodies while leaving the literal key patterns in clause heads untouched.
def xar_compact_case_clauses_ctx(clauses, bound, stbl, mod_ctx, acc):
    if (clauses is None):
        return reverse(acc)
    else:
        cl = head(clauses)
        if (pairp(cl) and al_truthy(xar_proper_list_p(cl))):
            ncl = cons(head(cl), xar_compact_expr_list_ctx(tail(cl), bound, stbl, mod_ctx, None))
            return xar_compact_case_clauses_ctx(tail(clauses), bound, stbl, mod_ctx, cons(ncl, acc))
        else:
            return xar_compact_case_clauses_ctx(tail(clauses), bound, stbl, mod_ctx, cons(cl, acc))

# Compact `match` clause `:when` guards and bodies under each clause's pattern-extended shadow set.
def xar_compact_match_clauses_ctx(clauses, bound, stbl, mod_ctx, acc):
    if (clauses is None):
        return reverse(acc)
    else:
        cl = head(clauses)
        if (pairp(cl) and al_truthy(xar_proper_list_p(cl)) and pairp(tail(cl))):
            pat, has_g, guard, body = xar_split_match_clause(cl)
            cbound = xar_compact_pat_bind(pat, bound)
            body2 = xar_compact_expr_list_ctx(body, cbound, stbl, mod_ctx, None)
            ncl = (
                cons(pat, cons(head(tail(cl)), cons(xar_compact_expr_ctx(guard, cbound, stbl, mod_ctx), body2)))
                if al_truthy(has_g)
                else cons(pat, body2)
            )
            return xar_compact_match_clauses_ctx(tail(clauses), bound, stbl, mod_ctx, cons(ncl, acc))
        else:
            return xar_compact_match_clauses_ctx(tail(clauses), bound, stbl, mod_ctx, cons(cl, acc))

# Compact `recv-match` `:after` timeout clauses and pattern-guarded message clauses.
def xar_compact_recv_clauses_ctx(clauses, bound, stbl, mod_ctx, acc):
    if (clauses is None):
        return reverse(acc)
    else:
        cl = head(clauses)
        if (pairp(cl) and al_truthy(xar_proper_list_p(cl))):
            if (pairp(head(cl)) and
                symbolp(head(head(cl))) and
                al_equal(string_downcase(str(head(head(cl)))), ":after")):
                a0 = head(cl)
                na0 = (
                    cons(head(a0), cons(xar_compact_expr_ctx(head(tail(a0)), bound, stbl, mod_ctx), tail(tail(a0))))
                    if pairp(tail(a0))
                    else a0
                )
                ncl = cons(na0, xar_compact_expr_list_ctx(tail(cl), bound, stbl, mod_ctx, None))
                return xar_compact_recv_clauses_ctx(tail(clauses), bound, stbl, mod_ctx, cons(ncl, acc))
            else:
                pat, has_g, guard, body = xar_split_match_clause(cl)
                cbound = xar_compact_pat_bind(pat, bound)
                body2 = xar_compact_expr_list_ctx(body, cbound, stbl, mod_ctx, None)
                ncl = (
                    cons(pat, cons(head(tail(cl)), cons(xar_compact_expr_ctx(guard, cbound, stbl, mod_ctx), body2)))
                    if al_truthy(has_g)
                    else cons(pat, body2)
                )
                return xar_compact_recv_clauses_ctx(tail(clauses), bound, stbl, mod_ctx, cons(ncl, acc))
        else:
            return xar_compact_recv_clauses_ctx(tail(clauses), bound, stbl, mod_ctx, cons(cl, acc))

# Compact a function/lambda's optional return refinement predicate (with `result` bound and local
# type parameters), capability/effect header, and body forms.
def xar_compact_ret_rest_tp_ev(rest, bound, stbl, tpset, evset, mod_ctx):
    has_ret, raw_ret, has_cap, cap_spec, reqs, ens, decs, body = xar_split_defun_parts_ev(rest, evset)
    after_ret_list = ((lambda r2: (tail(r2) if al_truthy(has_cap) else r2))(tail(tail(rest))) if al_truthy(has_ret) else (tail(rest) if al_truthy(has_cap) else rest))
    comp_rest = (
        xar_compact_expr_list_ctx(rest, bound, stbl, mod_ctx, None)
        if ((has_ret is None) and
            (has_cap is None) and
            (reqs is None) and
            (ens is None) and
            (decs is None))
        else xar_compact_expr_list_ctx(after_ret_list, bound, stbl, mod_ctx, None)
    )
    with_cap = (cons(cap_spec, comp_rest) if al_truthy(has_cap) else comp_rest)
    if (not al_truthy(has_ret)):
        return with_cap
    else:
        rbase, has_rp, rpred = xar_split_ret_refinement_tp(raw_ret, stbl, tpset, mod_ctx)
        nret = (
            [rbase, xar_compact_expr_ctx(rpred, map_put(bound, "result", True), stbl, mod_ctx)]
            if al_truthy(has_rp)
            else raw_ret
        )
        return cons(sym("->"), cons(nret, with_cap))

# Compact a function/lambda's optional return refinement predicate (with `result` bound and local
# type parameters), static capability header, and body forms.
def xar_compact_ret_rest_tp(rest, bound, stbl, tpset, mod_ctx):
    return xar_compact_ret_rest_tp_ev(rest, bound, stbl, tpset, None, mod_ctx)

# Compact a function/lambda's optional return refinement predicate (with `result` bound), capability
# header, and body forms.
def xar_compact_ret_rest_ctx(rest, bound, stbl, mod_ctx):
    return xar_compact_ret_rest_tp(rest, bound, stbl, None, mod_ctx)

# Quasiquote depth-aware walker for AST compact rewriting (Sol-5):
# never rewrites heads or keywords inside quasiquoted data; only rewrites active unquoted code at depth 1.
def xar_compact_qq_ctx(expr, depth, bound, stbl, mod_ctx):
    if (not pairp(expr)):
        return expr
    elif (symbolp(head(expr)) and
        al_truthy(xar_proper_list_p(expr)) and
        al_num_eq(xar_proper_list_len(expr), 2)):
        hn = str(head(expr))
        if al_equal(hn, "quasiquote"):
            return [head(expr), xar_compact_qq_ctx(head(tail(expr)), al_wrap((depth + 1)), bound, stbl, mod_ctx)]
        elif (al_equal(hn, "unquote") or al_equal(hn, "unquote-splicing")):
            if al_num_eq(depth, 1):
                return [head(expr), xar_compact_expr_ctx(head(tail(expr)), bound, stbl, mod_ctx)]
            else:
                return [head(expr), xar_compact_qq_ctx(head(tail(expr)), al_wrap((depth - 1)), bound, stbl, mod_ctx)]
        else:
            return cons(
                xar_compact_qq_ctx(head(expr), depth, bound, stbl, mod_ctx),
                xar_compact_qq_ctx(tail(expr), depth, bound, stbl, mod_ctx)
            )
    else:
        return cons(
            xar_compact_qq_ctx(head(expr), depth, bound, stbl, mod_ctx),
            xar_compact_qq_ctx(tail(expr), depth, bound, stbl, mod_ctx)
        )

# AST-level compact canonicalizer rewriting exact aliases (`mv-let`->`bind`, 0-arg `make-map`->`map`,
# Strip any leading `mod/` prefix from a symbol name so qualified `lib/macros.aln` binders are recognized.
# local
def xar_compact_base_name(s: str) -> str:
    n = al_len(s)
    return xar_compact_base_name_loop(s, al_wrap((n - 1)), n)

# Tail-recursive backward scan for `/` in `xar-compact-base-name`.
# local
def xar_compact_base_name_loop(s: str, i: int, n: int) -> str:
    if (i < 0):
        return s
    elif al_num_eq(al_at(s, i), 47):
        return al_sub(s, al_wrap((i + 1)), n)
    else:
        return xar_compact_base_name_loop(s, al_wrap((i - 1)), n)

# Rewrite `let-some` / `let-result` (both standard and 2-ctor forms) with sequential `let*` scoping.
# local
def xar_compact_let_adt_ctx(hd, args, bound, stbl, mod_ctx):
    if (pairp(args) and
        pairp(head(args)) and
        pairp(head(head(args))) and
        al_truthy(xar_proper_list_p(head(args)))):
        bnds2, bound2 = xar_compact_letstar_bnds_ctx(head(args), bound, stbl, mod_ctx, None)
        return cons(hd, cons(bnds2, xar_compact_expr_list_ctx(tail(args), bound2, stbl, mod_ctx, None)))
    elif (pairp(args) and pairp(tail(args)) and al_truthy(xar_proper_list_p(head(tail(args))))):
        bnds2, bound2 = xar_compact_letstar_bnds_ctx(head(tail(args)), bound, stbl, mod_ctx, None)
        return cons(
            hd,
            cons(
                head(args),
                cons(bnds2, xar_compact_expr_list_ctx(tail(tail(args)), bound2, stbl, mod_ctx, None))
            )
        )
    else:
        return cons(hd, xar_compact_expr_list_ctx(args, bound, stbl, mod_ctx, None))

# Compact single-binding `(x e)` or multi-binding `((x e) ((y T) e2) ...)` `if-some`/`when-some`/`if-let`/`when-let`.
# local
def xar_compact_some_form_ctx(hd, bhn, args, bound, stbl, mod_ctx):
    bnds = head(args)
    rest = tail(args)
    is_if = (al_equal(bhn, "if-some") or al_equal(bhn, "if-let"))
    nbnds, bound2 = (
    (
        lambda rhs2:
            (cons(head(bnds), cons(rhs2, tail(tail(bnds)))), xar_compact_bind_lhs(head(bnds), bound))
    )(xar_compact_expr_ctx(head(tail(bnds)), bound, stbl, mod_ctx))
    if (symbolp(head(bnds)) and pairp(tail(bnds)))
    else xar_compact_letstar_bnds_ctx(bnds, bound, stbl, mod_ctx, None)
)
    if (al_truthy(is_if) and pairp(rest) and pairp(tail(rest))):
        return cons(
            hd,
            cons(
                nbnds,
                cons(
                    xar_compact_expr_ctx(head(rest), bound2, stbl, mod_ctx),
                    cons(
                        xar_compact_expr_ctx(head(tail(rest)), bound, stbl, mod_ctx),
                        xar_compact_expr_list_ctx(tail(tail(rest)), bound, stbl, mod_ctx, None)
                    )
                )
            )
        )
    else:
        return cons(hd, cons(nbnds, xar_compact_expr_list_ctx(rest, bound2, stbl, mod_ctx, None)))

# Canonicalize an expression AST by rewriting long-form builtins (`defun`->`def`, `mv-let`->`bind`,
# `string-append`->`cat`, etc.) while respecting lexical shadowing.
def xar_compact_expr_ctx(expr, bound, stbl, mod_ctx):
    if ((not pairp(expr)) or (not al_truthy(xar_proper_list_p(expr)))):
        return expr
    else:
        hd = head(expr)
        args = tail(expr)
        if (not symbolp(hd)):
            return cons(
                xar_compact_expr_ctx(hd, bound, stbl, mod_ctx),
                xar_compact_expr_list_ctx(args, bound, stbl, mod_ctx, None)
            )
        else:
            hn = str(hd)
            bhn = xar_compact_base_name(hn)
            if al_truthy(xar_str_eq2(hn, "quote", "__xa_vec_lit")):
                return expr
            elif (al_equal(hn, "quasiquote") and al_num_eq(xar_proper_list_len(args), 1)):
                return [hd, xar_compact_qq_ctx(head(args), 1, bound, stbl, mod_ctx)]
            elif (al_truthy(xar_str_eq2(hn, "mv-let", "bind")) and pairp(args) and pairp(tail(args))):
                vars = head(args)
                prod2 = xar_compact_expr_ctx(head(tail(args)), bound, stbl, mod_ctx)
                bound2 = xar_compact_bind_var_list(vars, bound)
                body2 = xar_compact_expr_list_ctx(tail(tail(args)), bound2, stbl, mod_ctx, None)
                return cons(sym("bind"), cons(vars, cons(prod2, body2)))
            elif (al_truthy(xar_str_eq2(hn, "let", "par-let")) and
                pairp(args) and
                al_truthy(xar_proper_list_p(head(args)))):
                bnds2, bound2 = xar_compact_let_bnds_ctx(head(args), bound, bound, stbl, mod_ctx, None)
                return cons(
                    (sym("par-let") if al_equal(hn, "par-let") else sym("let")),
                    cons(bnds2, xar_compact_expr_list_ctx(tail(args), bound2, stbl, mod_ctx, None))
                )
            elif ((al_equal(hn, "let*") or al_equal(bhn, "let-ok") or al_equal(bhn, "and-let*")) and
                pairp(args) and
                al_truthy(xar_proper_list_p(head(args)))):
                bnds2, bound2 = xar_compact_letstar_bnds_ctx(head(args), bound, stbl, mod_ctx, None)
                return cons(hd, cons(bnds2, xar_compact_expr_list_ctx(tail(args), bound2, stbl, mod_ctx, None)))
            elif (al_equal(bhn, "let-some") or al_equal(bhn, "let-result")):
                return xar_compact_let_adt_ctx(hd, args, bound, stbl, mod_ctx)
            elif (al_equal(bhn, "do-with") and
                pairp(args) and
                pairp(tail(args)) and
                al_truthy(xar_proper_list_p(head(tail(args))))):
                bf2 = xar_compact_expr_ctx(head(args), bound, stbl, mod_ctx)
                bnds2, bound2 = xar_compact_letstar_bnds_ctx(head(tail(args)), bound, stbl, mod_ctx, None)
                return cons(
                    hd,
                    cons(bf2, cons(bnds2, xar_compact_expr_list_ctx(tail(tail(args)), bound2, stbl, mod_ctx, None)))
                )
            elif (al_equal(bhn, "as->") and pairp(args) and pairp(tail(args))):
                e2 = xar_compact_expr_ctx(head(args), bound, stbl, mod_ctx)
                nm = head(tail(args))
                bound2 = xar_compact_bind_lhs(nm, bound)
                return cons(
                    hd,
                    cons(e2, cons(nm, xar_compact_expr_list_ctx(tail(tail(args)), bound2, stbl, mod_ctx, None)))
                )
            elif (al_equal(hn, "lambda") and pairp(args)):
                params = head(args)
                bound2 = xar_compact_bind_params(params, bound)
                params2 = xar_compact_params_list_ctx(params, bound2, stbl, mod_ctx, None)
                rest2 = xar_compact_ret_rest_ctx(tail(args), bound2, stbl, mod_ctx)
                return cons(sym("lambda"), cons(params2, rest2))
            elif al_equal(hn, "cond"):
                return cons(sym("cond"), xar_compact_cond_clauses_ctx(args, bound, stbl, mod_ctx, None))
            elif (al_equal(hn, "case") and pairp(args)):
                return cons(
                    sym("case"),
                    cons(
                        xar_compact_expr_ctx(head(args), bound, stbl, mod_ctx),
                        xar_compact_case_clauses_ctx(tail(args), bound, stbl, mod_ctx, None)
                    )
                )
            elif (al_equal(hn, "match") and pairp(args)):
                return cons(
                    sym("match"),
                    cons(
                        xar_compact_expr_ctx(head(args), bound, stbl, mod_ctx),
                        xar_compact_match_clauses_ctx(tail(args), bound, stbl, mod_ctx, None)
                    )
                )
            elif (al_equal(hn, "recv-match") and pairp(args)):
                return cons(sym("recv-match"), xar_compact_recv_clauses_ctx(args, bound, stbl, mod_ctx, None))
            elif ((al_equal(bhn, "if-some") or
                    al_equal(bhn, "when-some") or
                    al_equal(bhn, "if-let") or
                    al_equal(bhn, "when-let")) and
                pairp(args) and
                pairp(head(args)) and
                al_truthy(xar_proper_list_p(head(args)))):
                return xar_compact_some_form_ctx(hd, bhn, args, bound, stbl, mod_ctx)
            elif ((al_equal(hn, "if-match") or al_equal(hn, "when-match")) and pairp(args) and pairp(tail(args))):
                pat = head(args)
                scrut2 = xar_compact_expr_ctx(head(tail(args)), bound, stbl, mod_ctx)
                bound2 = xar_compact_pat_bind(pat, bound)
                rest = tail(tail(args))
                if (al_equal(hn, "if-match") and pairp(rest) and pairp(tail(rest))):
                    return cons(
                        hd,
                        cons(
                            pat,
                            cons(
                                scrut2,
                                cons(
                                    xar_compact_expr_ctx(head(rest), bound2, stbl, mod_ctx),
                                    cons(
                                        xar_compact_expr_ctx(head(tail(rest)), bound, stbl, mod_ctx),
                                        xar_compact_expr_list_ctx(tail(tail(rest)), bound, stbl, mod_ctx, None)
                                    )
                                )
                            )
                        )
                    )
                else:
                    return cons(hd, cons(pat, cons(scrut2, xar_compact_expr_list_ctx(rest, bound2, stbl, mod_ctx, None))))
            elif (al_equal(hn, "pack-dyn") and pairp(args) and pairp(tail(args))):
                return cons(hd, cons(head(args), xar_compact_expr_list_ctx(tail(args), bound, stbl, mod_ctx, None)))
            elif al_truthy(xar_str_eq2(hn, "with-arena", "->>")):
                return cons(hd, xar_compact_expr_list_ctx(args, bound, stbl, mod_ctx, None))
            elif (al_equal(hn, "make-map") and (args is None)):
                if (("make-map" in bound) or ("map" in bound)):
                    return expr
                else:
                    return [sym("map")]
            else:
                ren = (None if (hn in bound) else xar_compact_rename_builtin(hn))
                nhd = (ren if ((not (ren is None)) and (not (str(ren) in bound))) else hd)
                return cons(nhd, xar_compact_expr_list_ctx(args, bound, stbl, mod_ctx, None))

# Canonicalize top-level declarations (`defun`->`def`, `defun-local`->`def-`, `defstruct`->`struct`)
# with top-level shadow bindings seeded in `top-bound`.
def xar_compact_top_form_ctx_b(f, top_bound, stbl, mod_ctx):
    if (not (pairp(f) and symbolp(head(f)) and al_truthy(xar_proper_list_p(f)))):
        return xar_compact_expr_ctx(f, top_bound, stbl, mod_ctx)
    else:
        hn = str(head(f))
        flen = xar_proper_list_len(f)
        if ((al_equal(hn, "defun") or
                al_equal(hn, "defun-local") or
                al_equal(hn, "def") or
                al_equal(hn, "def-")) and
            (flen >= 3) and
            al_truthy(xar_fn_hdr_p(head(tail(f))))):
            _fsym, _fraw, tps0 = xar_split_fn_hdr(head(tail(f)))
            tps, evs = xar_partition_tparams(tps0)
            nhd = (sym("def") if al_truthy(xar_str_eq2(hn, "defun", "def")) else sym("def-"))
            fname = head(tail(f))
            tpset = (None if (tps is None) else xar_tparam_strs_to_set(tps, {}))
            evset = (None if (evs is None) else xar_tparam_strs_to_set(evs, {}))
            params = head(tail(tail(f)))
            rest = tail(tail(tail(f)))
            bound = xar_compact_bind_params(params, top_bound)
            params2 = xar_compact_params_list_ctx(params, bound, stbl, mod_ctx, None)
            rest2 = xar_compact_ret_rest_tp_ev(rest, bound, stbl, tpset, evset, mod_ctx)
            return cons(nhd, cons(fname, cons(params2, rest2)))
        elif al_truthy(xar_trait_form_p(f)):
            return f
        elif al_truthy(xar_t15_assoc_p(f)):
            return f
        elif (al_truthy(xar_impl_form_p(f)) and al_truthy(xar_impl_param_p(f))):
            return cons(
                head(f),
                cons(
                    head(tail(f)),
                    cons(
                        head(tail(tail(f))),
                        xar_map_list(
                            tail(tail(tail(f))),
                            (lambda d: xar_compact_top_form_ctx_b(d, top_bound, stbl, mod_ctx))
                        )
                    )
                )
            )
        elif al_truthy(xar_impl_form_p(f)):
            return cons(
                head(f),
                cons(
                    head(tail(f)),
                    xar_map_list(tail(tail(f)), (lambda d: xar_compact_top_form_ctx_b(d, top_bound, stbl, mod_ctx)))
                )
            )
        elif (al_equal(hn, "defmacro") and (flen >= 4) and symbolp(head(tail(f)))):
            params = head(tail(tail(f)))
            body = tail(tail(tail(f)))
            bound = xar_compact_bind_params(params, top_bound)
            return cons(
                head(f),
                cons(head(tail(f)), cons(params, xar_compact_expr_list_ctx(body, bound, stbl, mod_ctx, None)))
            )
        elif (al_truthy(xar_str_eq2(hn, "defstruct", "struct")) and
            (flen >= 2) and
            (symbolp(head(tail(f))) or (pairp(head(tail(f))) and symbolp(head(head(tail(f))))))):
            return cons(sym("struct"), tail(f))
        elif (al_equal(hn, "data") and
            (flen >= 2) and
            (symbolp(head(tail(f))) or (pairp(head(tail(f))) and symbolp(head(head(tail(f))))))):
            return f
        elif (al_equal(hn, "type") and
            (flen >= 3) and
            (symbolp(head(tail(f))) or (pairp(head(tail(f))) and symbolp(head(head(tail(f))))))):
            return f
        elif al_truthy(xar_t21a_newtype_form_p(f)):
            return f
        elif al_truthy(xar_str_eq2(hn, "export", "import")):
            return f
        elif (al_equal(hn, "module") and (flen >= 2) and symbolp(head(tail(f)))):
            mpfx = string_downcase(str(head(tail(f))))
            return cons(
                sym("module"),
                cons(
                    head(tail(f)),
                    xar_compact_forms_ctx_loop(tail(tail(f)), top_bound, stbl, xar_mod_ctx_empty(mpfx), None)
                )
            )
        else:
            return xar_compact_expr_ctx(f, top_bound, stbl, mod_ctx)

# Canonicalize a top-level declaration without pre-seeded top-level shadow bindings.
def xar_compact_top_form_ctx(f, stbl, mod_ctx):
    return xar_compact_top_form_ctx_b(f, {}, stbl, mod_ctx)

# Inner loop for `xar-compact-forms-ctx` carrying top-level shadow bindings across forms.
def xar_compact_forms_ctx_loop(forms, top_bound, stbl, mod_ctx, acc):
    if (forms is None):
        return reverse(acc)
    else:
        f = head(forms)
        mctx2 = (
            xar_mod_ctx_apply_import(mod_ctx, f, stbl)
            if (pairp(f) and symbolp(head(f)) and al_equal(str(head(f)), "import"))
            else mod_ctx
        )
        return xar_compact_forms_ctx_loop(tail(forms), top_bound, stbl, mctx2, cons(xar_compact_top_form_ctx_b(f, top_bound, stbl, mod_ctx), acc))

# Canonicalize a sequence of top-level forms while propagating `(import ...)` context and
# top-level user definitions (`def`/`defmacro`/`data`/`struct`) for shadow-safe renaming.
def xar_compact_forms_ctx(forms, stbl, mod_ctx, acc):
    return xar_compact_forms_ctx_loop(forms, xar_cs_collect_topfns(forms), stbl, mod_ctx, acc)

# Tail-recursive flat formatter (handles strings with escapes, 'quote, #(vec), dotted pairs)
# Split a cons chain into its reversed proper elements and dotted tail, stopping before
# `__xa_vec_lit` tails.
def xar_fmt_collect_list(cur, acc):
    if (pairp(cur) and (not (symbolp(head(cur)) and al_eq(head(cur), sym("__xa_vec_lit"))))):
        return xar_fmt_collect_list(tail(cur), cons(head(cur), acc))
    else:
        return cons(acc, cur)

# Push reversed list elements separated by spaces onto the flat formatter's explicit work stack.
def xar_fmt_push_rev_elems(relems, stk):
    if (relems is None):
        return stk
    else:
        nxt = tail(relems)
        s1 = cons(cons(1, head(relems)), stk)
        s2 = (s1 if (nxt is None) else cons(cons(0, " "), s1))
        return xar_fmt_push_rev_elems(nxt, s2)

# Tail-recursive stack machine serializing an S-expression onto a single line with escaped strings,
# `'quote`, `#(vec)`, and dotted pairs.
def xar_fmt_compact_flat_loop(stk, out):
    if (stk is None):
        return bytes_concat(reverse(out))
    else:
        top = head(stk)
        rem = tail(stk)
        tag = head(top)
        item = tail(top)
        if al_num_eq(tag, 0):
            return xar_fmt_compact_flat_loop(rem, cons(item, out))
        elif (item is None):
            return xar_fmt_compact_flat_loop(rem, cons("nil", out))
        elif al_eq(item, True):
            return xar_fmt_compact_flat_loop(rem, cons("t", out))
        elif symbolp(item):
            return xar_fmt_compact_flat_loop(rem, cons(format_sexp(item), out))
        elif numberp(item):
            return xar_fmt_compact_flat_loop(rem, cons(str(item), out))
        elif f64p(item):
            return xar_fmt_compact_flat_loop(rem, cons(str(item), out))
        elif stringp(item):
            return xar_fmt_compact_flat_loop(rem, cons(format_sexp(item), out))
        elif vecp(item):
            relems = reverse(xar_vec_to_list(item))
            s1 = cons(cons(0, ")"), rem)
            s2 = xar_fmt_push_rev_elems(relems, s1)
            return xar_fmt_compact_flat_loop(s2, cons("#(", out))
        elif pairp(item):
            if (symbolp(head(item)) and
                al_eq(head(item), sym("quote")) and
                pairp(tail(item)) and
                (tail(tail(item)) is None)):
                return xar_fmt_compact_flat_loop(cons(cons(1, head(tail(item))), rem), cons("'", out))
            elif (symbolp(head(item)) and
                al_eq(head(item), sym("__xa_vec_lit")) and
                al_truthy(xar_proper_list_p(tail(item)))):
                relems = reverse(tail(item))
                s1 = cons(cons(0, ")"), rem)
                s2 = xar_fmt_push_rev_elems(relems, s1)
                return xar_fmt_compact_flat_loop(s2, cons("#(", out))
            elif (symbolp(head(item)) and
                (al_eq(head(item), sym("fn")) or al_eq(head(item), sym("function"))) and
                pairp(tail(item)) and
                (head(tail(item)) is None) and
                pairp(tail(tail(item))) and
                (tail(tail(tail(item))) is None)):
                return xar_fmt_compact_flat_loop(cons(
                    cons(0, ("(" + str(head(item)) + " () ")),
                    cons(cons(1, head(tail(tail(item)))), cons(cons(0, ")"), rem))
                ), out)
            elif (symbolp(head(item)) and
                (al_eq(head(item), sym("fn")) or al_eq(head(item), sym("function"))) and
                al_num_eq(xar_proper_list_len(item), 4) and
                al_truthy(xar_eff_spec_valid_p(nth(3, item))) and
                ((head(tail(item)) is None) or (nth(3, item) is None))):
                pitem = head(tail(item))
                ritem = nth(2, item)
                eitem = nth(3, item)
                s_end = (
                    cons(cons(0, " ())"), rem)
                    if (eitem is None)
                    else cons(cons(0, " "), cons(cons(1, eitem), cons(cons(0, ")"), rem)))
                )
                s_ret = cons(cons(0, " "), cons(cons(1, ritem), s_end))
                s_par = (
                    cons(cons(0, ("(" + str(head(item)) + " ()")), s_ret)
                    if (pitem is None)
                    else cons(cons(0, ("(" + str(head(item)) + " ")), cons(cons(1, pitem), s_ret))
                )
                return xar_fmt_compact_flat_loop(s_par, out)
            else:
                col = xar_fmt_collect_list(item, None)
                relems = head(col)
                tail_2 = tail(col)
                s1 = cons(cons(0, ")"), rem)
                s2 = (s1 if (tail_2 is None) else cons(cons(0, " . "), cons(cons(1, tail_2), s1)))
                s3 = xar_fmt_push_rev_elems(relems, s2)
                return xar_fmt_compact_flat_loop(s3, cons("(", out))
        else:
            return xar_fmt_compact_flat_loop(rem, cons(format_sexp(item), out))

# Format an S-expression as a single flat canonical line.
def xar_fmt_compact_flat(val):
    return xar_fmt_compact_flat_loop([cons(1, val)], None)

# Prevent single-line collapsing when an empty parameter/binding list (`nil`) must print as `()` via
# multi-line formatting.
def xar_fmt_compact_has_empty_bindlist_p(node):
    if (pairp(node) and symbolp(head(node))):
        hn = str(head(node))
        if (al_equal(hn, "def") or
            al_equal(hn, "def-") or
            al_equal(hn, "defun") or
            al_equal(hn, "defun-local")):
            return (pairp(tail(node)) and (pairp(tail(tail(node))) and al_bool((head(tail(tail(node))) is None))))
        elif (al_equal(hn, "lambda") or
            al_equal(hn, "let") or
            al_equal(hn, "par-let") or
            al_equal(hn, "let*") or
            al_equal(hn, "bind") or
            al_equal(hn, "mv-let")):
            return (pairp(tail(node)) and al_bool((head(tail(node)) is None)))
        else:
            return None
    else:
        return None

# Format a parameter or binder list, printing empty `nil` as `()` instead of `nil`.
def xar_fmt_compact_params(ps):
    if (ps is None):
        return "()"
    else:
        return xar_fmt_compact_flat(ps)

# Format a sequence of indented child forms separated by a precomputed newline-and-padding string.
def xar_fmt_compact_items(items, col, sep, acc):
    if (items is None):
        return bytes_concat(reverse(acc))
    else:
        s = xar_fmt_compact_node(head(items), col)
        return xar_fmt_compact_items(tail(items), col, sep, cons(s, cons(sep, acc)))

# Pretty-print a `let`/`let*` binding pair on one line if it fits within column limits, or break
# before its RHS.
def xar_fmt_compact_binding(b, bcol):
    bflat = xar_fmt_compact_flat(b)
    if ((al_len(bflat) <= 72) and (al_wrap((bcol + al_len(bflat))) <= 96)):
        return bflat
    elif (pairp(b) and al_truthy(xar_proper_list_p(b)) and al_num_eq(xar_proper_list_len(b), 2)):
        lhs_s = xar_fmt_compact_flat(head(b))
        rhs = head(tail(b))
        rhs_col = al_wrap((bcol + al_wrap((al_len(lhs_s) + 2))))
        if (rhs_col <= 60):
            return ("(" + lhs_s + " " + xar_fmt_compact_node(rhs, rhs_col) + ")")
        else:
            return ("(" + lhs_s + "\n" + xar_spaces_loop(al_wrap((bcol + 2)), None) + xar_fmt_compact_node(rhs, al_wrap((bcol + 2))) + ")")
    else:
        return bflat

# Pretty-print a `let`/`let*` binding list with each binding aligned at the opening binding column.
def xar_fmt_compact_bindings(bnds, bcol, first, acc):
    if (bnds is None):
        return bytes_concat(reverse(acc))
    else:
        bs = xar_fmt_compact_binding(head(bnds), bcol)
        pfx = ("" if al_truthy(first) else ("\n" + xar_spaces_loop(bcol, None)))
        return xar_fmt_compact_bindings(tail(bnds), bcol, None, cons(bs, cons(pfx, acc)))

# Pretty-print a `cond`/`case`/`match` clause flat when short, or with indented body lines when long.
def xar_fmt_compact_clause(cl, col):
    cflat = xar_fmt_compact_flat(cl)
    if ((al_len(cflat) <= 72) and (al_wrap((col + al_len(cflat))) <= 96)):
        return cflat
    elif (pairp(cl) and al_truthy(xar_proper_list_p(cl))):
        head_s = xar_fmt_compact_node(head(cl), al_wrap((col + 1)))
        sep = ("\n" + xar_spaces_loop(al_wrap((col + 2)), None))
        body_s = xar_fmt_compact_items(tail(cl), al_wrap((col + 2)), sep, None)
        return ("(" + head_s + body_s + ")")
    else:
        return cflat

# Pretty-print a sequence of `cond`/`case`/`match` clauses separated by a newline and indentation.
def xar_fmt_compact_clauses(clauses, col, sep, acc):
    if (clauses is None):
        return bytes_concat(reverse(acc))
    else:
        cs = xar_fmt_compact_clause(head(clauses), col)
        return xar_fmt_compact_clauses(tail(clauses), col, sep, cons(cs, cons(sep, acc)))

# Pretty-print `def`/`def-`/`defun`/`lambda` keeping name, params, optional `-> RetType`, and
# capability/effect spec on the header line.
def xar_fmt_compact_defun(hn, node, col):
    is_lam = al_equal(hn, "lambda")
    evset = (
        (
            lambda _fs, _fr, tps0:
                (
                    lambda _vt, evs:
                        (None if (evs is None) else xar_tparam_strs_to_set(evs, {}))
                )(*(xar_partition_tparams(tps0)))
        )(*(xar_split_fn_hdr(head(tail(node)))))
        if ((not al_truthy(is_lam)) and al_truthy(xar_fn_hdr_p(head(tail(node)))))
        else None
    )
    params = (head(tail(node)) if al_truthy(is_lam) else head(tail(tail(node))))
    pstr = xar_fmt_compact_params(params)
    hdr0 = (
        ("(lambda " + pstr)
        if al_truthy(is_lam)
        else ("(" + hn + " " + xar_fmt_compact_flat(head(tail(node))) + " " + pstr)
    )
    rest = (tail(tail(node)) if al_truthy(is_lam) else tail(tail(tail(node))))
    has_ret = (
        pairp(rest) and
        (
            symbolp(head(rest)) and
            (al_eq(head(rest), sym("->")) and (pairp(tail(rest)) and pairp(tail(tail(rest)))))
        )
    )
    hdr1 = ((hdr0 + " -> " + xar_fmt_compact_flat(head(tail(rest)))) if al_truthy(has_ret) else hdr0)
    rest1 = (tail(tail(rest)) if al_truthy(has_ret) else rest)
    has_cap = (
        (
            pairp(tail(rest1))
            if al_truthy(al_or(xar_cap_spec_valid_ev_p(head(rest1), evset), lambda: xar_t18b_eff_arg_p(head(rest1))))
            else None
        )
        if pairp(rest1)
        else None
    )
    hdr = ((hdr1 + " " + xar_fmt_compact_flat(head(rest1))) if al_truthy(has_cap) else hdr1)
    body = (tail(rest1) if al_truthy(has_cap) else rest1)
    bcol = al_wrap((col + 2))
    sep = ("\n" + xar_spaces_loop(bcol, None))
    return (hdr + xar_fmt_compact_items(body, bcol, sep, None) + ")")

# Pretty-print `let`/`par-let`/`let*` with column-aligned bindings and 2-space indented body forms.
def xar_fmt_compact_let(hn, node, col):
    bnds = head(tail(node))
    body = tail(tail(node))
    bcol = al_wrap((col + (6 if al_equal(hn, "let") else (7 if al_equal(hn, "let*") else 10))))
    bnds_s = ("()" if (bnds is None) else ("(" + xar_fmt_compact_bindings(bnds, bcol, True, None) + ")"))
    body_col = al_wrap((col + 2))
    sep = ("\n" + xar_spaces_loop(body_col, None))
    return ("(" + hn + " " + bnds_s + xar_fmt_compact_items(body, body_col, sep, None) + ")")

# Pretty-print `bind`/`mv-let`, keeping short producer expressions on the header line and wrapping
# long ones.
def xar_fmt_compact_bind(hn, node, col):
    vars_s = xar_fmt_compact_params(head(tail(node)))
    prod = head(tail(tail(node)))
    body = tail(tail(tail(node)))
    pflat = xar_fmt_compact_flat(prod)
    bcol = al_wrap((col + 2))
    sep = ("\n" + xar_spaces_loop(bcol, None))
    pfx_len = al_wrap((al_len(hn) + al_wrap((al_len(vars_s) + 3))))
    prod_s = (
        (" " + pflat)
        if ((al_len(pflat) <= 64) and (al_wrap((col + al_wrap((pfx_len + al_len(pflat))))) <= 96))
        else (sep + xar_fmt_compact_node(prod, bcol))
    )
    return ("(" + hn + " " + vars_s + prod_s + xar_fmt_compact_items(body, bcol, sep, None) + ")")

# Pretty-print `(if test then else)` with the test on the header line and branches indented by 2
# spaces.
def xar_fmt_compact_if(node, col):
    tst = head(tail(node))
    thn = head(tail(tail(node)))
    els_rest = tail(tail(tail(node)))
    tflat = xar_fmt_compact_flat(tst)
    tst_s = (
        tflat
        if (al_wrap((col + al_wrap((4 + al_len(tflat))))) <= 88)
        else xar_fmt_compact_node(tst, al_wrap((col + 4)))
    )
    bcol = al_wrap((col + 2))
    sep = ("\n" + xar_spaces_loop(bcol, None))
    thn_s = (sep + xar_fmt_compact_node(thn, bcol))
    els_s = ("" if (els_rest is None) else (sep + xar_fmt_compact_node(head(els_rest), bcol)))
    return ("(if " + tst_s + thn_s + els_s + ")")

# Break a `trait` or `impl` across lines while keeping its header flat on the first line: the trait
# header with any `:super` operand, or the impl header with a parameterized impl's constraint list.
def xar_fmt_compact_trait_impl(node, col) -> str:
    is_trait = al_equal(str(head(node)), "trait")
    nhead = (4 if (al_truthy(is_trait) and
        pairp(tail(tail(node))) and
        symbolp(head(tail(tail(node)))) and
        al_equal(string_downcase(str(head(tail(tail(node))))), ":super") and
        pairp(tail(tail(tail(node))))) else (3 if ((not al_truthy(is_trait)) and al_truthy(xar_impl_param_p(node))) else 2))
    bcol = al_wrap((col + 2))
    sep = ("\n" + xar_spaces_loop(bcol, None))
    return ("(" + string_join(xar_map_list(xar_take_n(node, nhead, None), (lambda x: xar_fmt_compact_flat(x))), " ") + xar_fmt_compact_items(xar_drop_n(node, nhead), bcol, sep, None) + ")")

# List remaining after dropping the first `n` elements.
# local
def xar_drop_n(xs, n: int):
    if ((n <= 0) or (not pairp(xs))):
        return xs
    else:
        return xar_drop_n(tail(xs), al_wrap((n - 1)))

# First `n` elements of a list, in order.
# local
def xar_take_n(xs, n: int, acc):
    if ((n <= 0) or (not pairp(xs))):
        return reverse(acc)
    else:
        return xar_take_n(tail(xs), al_wrap((n - 1)), cons(head(xs), acc))

# Pretty-print any compact S-expression node, keeping forms under 72 chars (and column 96) flat and
# breaking special forms idiomatically.
def xar_fmt_compact_node(node, col):
    if ((not pairp(node)) or (not al_truthy(xar_proper_list_p(node)))):
        return xar_fmt_compact_flat(node)
    else:
        hd = head(node)
        if (symbolp(hd) and
            ((al_eq(hd, sym("quote")) and pairp(tail(node)) and (tail(tail(node)) is None)) or
                al_eq(hd, sym("__xa_vec_lit")))):
            return xar_fmt_compact_flat(node)
        else:
            flat = xar_fmt_compact_flat(node)
            flen = al_len(flat)
            short_ok = (
                al_bool((flen <= 72)) and
                (
                    al_bool((al_wrap((col + flen)) <= 96)) and
                    al_bool((not al_truthy(xar_fmt_compact_has_empty_bindlist_p(node))))
                )
            )
            if al_truthy(short_ok):
                return flat
            elif symbolp(hd):
                hn = str(hd)
                len_2 = xar_proper_list_len(node)
                if ((al_equal(hn, "def") or
                        al_equal(hn, "def-") or
                        al_equal(hn, "defun") or
                        al_equal(hn, "defun-local")) and
                    (len_2 >= 3)):
                    return xar_fmt_compact_defun(hn, node, col)
                elif (al_equal(hn, "lambda") and (len_2 >= 2)):
                    return xar_fmt_compact_defun(hn, node, col)
                elif ((al_equal(hn, "struct") or
                        al_equal(hn, "defstruct") or
                        al_equal(hn, "data") or
                        al_equal(hn, "type")) and
                    (len_2 >= 2)):
                    bcol = al_wrap((col + 2))
                    sep = ("\n" + xar_spaces_loop(bcol, None))
                    return ("(" + hn + " " + xar_fmt_compact_flat(head(tail(node))) + xar_fmt_compact_items(tail(tail(node)), bcol, sep, None) + ")")
                elif ((al_equal(hn, "trait") and al_truthy(xar_trait_form_p(node))) or
                    (al_equal(hn, "impl") and al_truthy(xar_impl_form_p(node)))):
                    return xar_fmt_compact_trait_impl(node, col)
                elif al_truthy(xar_t15_record_p(node)):
                    bcol = al_wrap((col + 2))
                    sep = ("\n" + xar_spaces_loop(bcol, None))
                    return ("(" + hn + xar_t15_compact_record_items(tail(node), bcol, sep, None) + ")")
                elif (al_truthy(xar_str_eq2(hn, "fn", "function")) and
                    ((al_num_eq(len_2, 3) and (head(tail(node)) is None)) or
                        (al_num_eq(len_2, 4) and
                            al_truthy(xar_eff_spec_valid_p(nth(3, node))) and
                            ((head(tail(node)) is None) or (nth(3, node) is None))))):
                    bcol = al_wrap((col + 2))
                    sep = ("\n" + xar_spaces_loop(bcol, None))
                    p_s = (" ()" if (head(tail(node)) is None) else (sep + xar_fmt_compact_node(head(tail(node)), bcol)))
                    r_s = xar_fmt_compact_node(nth(2, node), bcol)
                    e_s = (
                        (sep + ("()" if (nth(3, node) is None) else xar_fmt_compact_node(nth(3, node), bcol)))
                        if al_num_eq(len_2, 4)
                        else ""
                    )
                    return ("(" + hn + p_s + sep + r_s + e_s + ")")
                elif ((al_equal(hn, "let") or al_equal(hn, "par-let") or al_equal(hn, "let*")) and
                    (len_2 >= 2) and
                    al_truthy(xar_proper_list_p(head(tail(node))))):
                    return xar_fmt_compact_let(hn, node, col)
                elif (al_truthy(xar_str_eq2(hn, "bind", "mv-let")) and (len_2 >= 3)):
                    return xar_fmt_compact_bind(hn, node, col)
                elif (al_equal(hn, "if") and (al_num_eq(len_2, 3) or al_num_eq(len_2, 4))):
                    return xar_fmt_compact_if(node, col)
                elif al_equal(hn, "cond"):
                    bcol = al_wrap((col + 2))
                    sep = ("\n" + xar_spaces_loop(bcol, None))
                    return ("(cond" + xar_fmt_compact_clauses(tail(node), bcol, sep, None) + ")")
                elif (al_truthy(xar_str_eq2(hn, "case", "match")) and (len_2 >= 2)):
                    scrut = head(tail(node))
                    sflat = xar_fmt_compact_flat(scrut)
                    scol = al_wrap((col + al_wrap((al_len(hn) + 2))))
                    scrut_s = (sflat if (al_wrap((scol + al_len(sflat))) <= 88) else xar_fmt_compact_node(scrut, scol))
                    bcol = al_wrap((col + 2))
                    sep = ("\n" + xar_spaces_loop(bcol, None))
                    return ("(" + hn + " " + scrut_s + xar_fmt_compact_clauses(tail(tail(node)), bcol, sep, None) + ")")
                elif al_equal(hn, "progn"):
                    bcol = al_wrap((col + 2))
                    sep = ("\n" + xar_spaces_loop(bcol, None))
                    return ("(progn" + xar_fmt_compact_items(tail(node), bcol, sep, None) + ")")
                elif al_equal(hn, "with-arena"):
                    bcol = al_wrap((col + 2))
                    sep = ("\n" + xar_spaces_loop(bcol, None))
                    return ("(with-arena" + xar_fmt_compact_items(tail(node), bcol, sep, None) + ")")
                elif (al_equal(hn, "recv-match") and (len_2 >= 1)):
                    bcol = al_wrap((col + 2))
                    sep = ("\n" + xar_spaces_loop(bcol, None))
                    return ("(recv-match" + xar_fmt_compact_clauses(tail(node), bcol, sep, None) + ")")
                elif (al_equal(hn, "module") and (len_2 >= 2)):
                    bcol = al_wrap((col + 2))
                    sep = ("\n" + xar_spaces_loop(bcol, None))
                    return ("(module " + xar_fmt_compact_flat(head(tail(node))) + xar_fmt_compact_items(tail(tail(node)), bcol, sep, None) + ")")
                else:
                    args = tail(node)
                    bcol = al_wrap((col + 2))
                    sep = ("\n" + xar_spaces_loop(bcol, None))
                    if (args is None):
                        return ("(" + hn + ")")
                    else:
                        a0flat = xar_fmt_compact_flat(head(args))
                        if (pairp(tail(args)) and
                            (al_len(a0flat) <= 44) and
                            (al_wrap((col + al_wrap((al_len(hn) + al_wrap((2 + al_len(a0flat))))))) <= 76)):
                            return ("(" + hn + " " + a0flat + xar_fmt_compact_items(tail(args), bcol, sep, None) + ")")
                        else:
                            return ("(" + hn + xar_fmt_compact_items(args, bcol, sep, None) + ")")
            else:
                hd_s = xar_fmt_compact_node(hd, al_wrap((col + 1)))
                bcol = al_wrap((col + 2))
                sep = ("\n" + xar_spaces_loop(bcol, None))
                return ("(" + hd_s + xar_fmt_compact_items(tail(node), bcol, sep, None) + ")")

# Pretty-print all compacted top-level forms separated by blank lines with optional `; Alien:` source
# annotations.
def xar_fmt_compact_top_loop(raw_forms, cmp_forms, annotate, acc):
    if (cmp_forms is None):
        return bytes_concat(reverse(acc))
    else:
        rf = head(raw_forms)
        cf = head(cmp_forms)
        ann = (xar_annotate_line(rf, "compact") if al_truthy(annotate) else "")
        code = xar_fmt_compact_node(cf, 0)
        tail_2 = ("\n" if (tail(cmp_forms) is None) else "\n\n")
        return xar_fmt_compact_top_loop(tail(raw_forms), tail(cmp_forms), annotate, cons(tail_2, cons(code, cons(ann, acc))))

# Run AST-based compact canonicalization and pretty-printing (used when comments/layout do not need
# to be preserved).
def xar_render_compact(forms, _path, opts):
    stats = xar_prescan(forms)
    df = al_at(stats, 0)
    st = al_at(stats, 1)
    ef = al_at(stats, 2)
    annotate = (None if (opts is None) else opts.get("annotate"))
    cforms = xar_compact_forms_ctx(forms, al_at(stats, 7), {}, None)
    out = xar_fmt_compact_top_loop(forms, cforms, annotate, None)
    lines = xar_count_lines(out)
    return (out, df, st, ef, lines)

# Source-preserving, comment-preserving, indentation-preserving lexical-scope-aware rewriter
# Map exact 1:1 long builtin names to their short Alien aliases as strings for in-place source
# rewriting.
def xar_cs_rename_builtin(hn):
    if al_equal(hn, "string-append"):
        return "cat"
    elif al_equal(hn, "substring"):
        return "sub"
    elif al_equal(hn, "map-get"):
        return "get"
    elif al_equal(hn, "map-get-or"):
        return "get-or"
    elif al_equal(hn, "map-has"):
        return "has"
    elif al_equal(hn, "map-del"):
        return "del"
    else:
        return None

# Collect top-level and inline-module user function names so the source rewriter never renames
# shadowed builtins.
# Record generated struct accessor (`S-field`) and updater (`S-with-field`) names in the top-level shadow map.
def xar_cs_add_struct_fields(sn, fnames, acc):
    if (fnames is None):
        return acc
    else:
        fn = string_downcase(str(head(fnames)))
        return xar_cs_add_struct_fields(sn, tail(fnames), map_put(map_put(acc, (sn + "-" + fn), True), (sn + "-with-" + fn), True))

# Record generated data variant field accessor (`V-field`) names in the top-level shadow map.
def xar_cs_add_data_fields(vn, fnames, acc):
    if (fnames is None):
        return acc
    else:
        fn = string_downcase(str(head(fnames)))
        return xar_cs_add_data_fields(vn, tail(fnames), map_put(acc, (vn + "-" + fn), True))

# Record generated data constructor, predicate (`V-p`), and field accessor names in the top-level shadow map.
def xar_cs_add_data_variants(vs, acc):
    if (not pairp(vs)):
        return acc
    else:
        v = head(vs)
        if symbolp(v):
            vn = string_downcase(str(v))
            return xar_cs_add_data_variants(tail(vs), map_put(map_put(acc, vn, True), (vn + "-p"), True))
        elif (pairp(v) and symbolp(head(v))):
            vn = string_downcase(str(head(v)))
            __th_1 = True
            __th_2 = map_put(map_put(acc, vn, True), (vn + "-p"), __th_1)
            __th_3 = xar_cs_add_data_fields(vn, xar_field_names_loop(tail(v), None), __th_2)
            return xar_cs_add_data_variants(tail(vs), __th_3)
        else:
            return xar_cs_add_data_variants(tail(vs), acc)

# Record a list of imported symbol names in the top-level shadow map.
def xar_cs_add_sym_list(syms, acc):
    if (not pairp(syms)):
        return acc
    else:
        s = head(syms)
        return xar_cs_add_sym_list(tail(syms), (map_put(acc, string_downcase(str(s)), True) if symbolp(s) else acc))

# Record a trait's method names as user definitions, so the compact rewriter never canonicalizes a
# trait method that happens to share a name with a builtin alias.
def xar_cs_add_trait_methods(ms, acc):
    if (ms is None):
        return acc
    else:
        return xar_cs_add_trait_methods(tail(ms), map_put(acc, string_downcase(str(head(head(ms)))), True))

# Record an impl's member names as user definitions for the same reason.
def xar_cs_add_impl_members(ds, acc):
    if (ds is None):
        return acc
    else:
        return xar_cs_add_impl_members(tail(ds), map_put(acc, string_downcase(xar_impl_member_name(head(ds))), True))

# Collect all top-level and module-nested definition, macro, struct, data, and `:only`-imported names that shadow builtin aliases.
def xar_cs_collect_topfns_loop(forms, acc):
    if (not pairp(forms)):
        return acc
    else:
        f = head(forms)
        rem = tail(forms)
        if (pairp(f) and symbolp(head(f))):
            if ((al_eq(head(f), sym("defun")) or
                    al_eq(head(f), sym("def")) or
                    al_eq(head(f), sym("defun-local")) or
                    al_eq(head(f), sym("def-"))) and
                pairp(tail(f)) and
                al_truthy(xar_fn_hdr_p(head(tail(f))))):
                _fsym, fraw, _tps = xar_split_fn_hdr(head(tail(f)))
                return xar_cs_collect_topfns_loop(rem, map_put(acc, string_downcase(fraw), True))
            elif (al_eq(head(f), sym("defmacro")) and pairp(tail(f)) and symbolp(head(tail(f)))):
                return xar_cs_collect_topfns_loop(rem, map_put(acc, string_downcase(str(head(tail(f)))), True))
            elif ((al_eq(head(f), sym("struct")) or al_eq(head(f), sym("defstruct"))) and pairp(tail(f))):
                _ssym, sraw, _tps = xar_split_type_hdr(head(tail(f)))
                if al_num_eq(al_len(sraw), 0):
                    return xar_cs_collect_topfns_loop(rem, acc)
                else:
                    sn = string_downcase(sraw)
                    a1 = map_put(map_put(map_put(acc, ("make-" + sn), True), (sn + "-p"), True), (sn + "?"), True)
                    fnames = xar_field_names_loop(xar_struct_fields(f, None), None)
                    a2 = xar_cs_add_struct_fields(sn, fnames, a1)
                    return xar_cs_collect_topfns_loop(rem, a2)
            elif al_truthy(xar_t21a_newtype_form_p(f)):
                return xar_cs_collect_topfns_loop(rem, xar_t21a_compact_add_topfns(f, acc))
            elif (al_eq(head(f), sym("data")) and pairp(tail(f))):
                _dsym, draw, _tps = xar_split_type_hdr(head(tail(f)))
                if al_num_eq(al_len(draw), 0):
                    return xar_cs_collect_topfns_loop(rem, acc)
                else:
                    dn = string_downcase(draw)
                    __th_1 = True
                    __th_2 = map_put(acc, (dn + "-p"), __th_1)
                    __th_3 = xar_cs_add_data_variants(tail(tail(f)), __th_2)
                    return xar_cs_collect_topfns_loop(rem, __th_3)
            elif (al_eq(head(f), sym("import")) and pairp(tail(f))):
                has_al, _alias, has_on, onlys = xar_parse_import_opts(tail(tail(f)), None, None, None, None)
                a1 = (
                    xar_cs_add_sym_list(onlys, acc)
                    if ((not al_truthy(has_al)) and al_truthy(has_on) and pairp(onlys))
                    else acc
                )
                return xar_cs_collect_topfns_loop(rem, a1)
            elif (al_eq(head(f), sym("module")) and pairp(tail(f)) and pairp(tail(tail(f)))):
                return xar_cs_collect_topfns_loop(rem, xar_cs_collect_topfns_loop(tail(tail(f)), acc))
            elif al_truthy(xar_trait_form_p(f)):
                return xar_cs_collect_topfns_loop(rem, xar_cs_add_trait_methods(xar_trait_methods(f), acc))
            elif al_truthy(xar_impl_form_p(f)):
                return xar_cs_collect_topfns_loop(rem, xar_cs_collect_topfns_loop(xar_impl_members(f), xar_cs_add_impl_members(xar_impl_members(f), acc)))
            else:
                return xar_cs_collect_topfns_loop(rem, acc)
        else:
            return xar_cs_collect_topfns_loop(rem, acc)

# Build the set of user-defined top-level function names for shadowing checks in the
# source-preserving compact rewriter.
def xar_cs_collect_topfns(forms):
    return xar_cs_collect_topfns_loop(forms, {})

# Advance past a backslash-escaped string literal during raw-source compact rewriting.
def xar_cs_skip_str_esc(s, idx, n):
    if (idx >= n):
        return n
    else:
        cc = al_at(s, idx)
        if al_num_eq(cc, 34):
            return al_wrap((idx + 1))
        elif (al_num_eq(cc, 92) and (al_wrap((idx + 1)) < n)):
            return xar_cs_skip_str_esc(s, al_wrap((idx + 2)), n)
        else:
            return xar_cs_skip_str_esc(s, al_wrap((idx + 1)), n)

# Skip over a string literal verbatim so comments and text inside strings are never rewritten.
def xar_cs_skip_str(s, start, n):
    q = bytes_find_byte(s, start, 34)
    if (q < 0):
        return n
    else:
        bs = xar_find_bs_before(s, start, q)
        if (bs < 0):
            return al_wrap((q + 1))
        else:
            return xar_cs_skip_str_esc(s, bs, n)

# Decode a |...| pipe-escaped symbol token using Alien's One Reader rules (\n, \t, \r, \x -> x)
def xar_cs_bar_name_loop(s, i, end, acc):
    if (i >= end):
        return bytes_concat(reverse(acc))
    elif (al_num_eq(al_at(s, i), 92) and (al_wrap((i + 1)) < end)):
        e = al_at(s, al_wrap((i + 1)))
        return xar_cs_bar_name_loop(s, al_wrap((i + 2)), end, cons(
            ("\n" if al_num_eq(e, 110) else ("\t" if al_num_eq(e, 116) else ("\r" if al_num_eq(e, 114) else al_sub(s, al_wrap((i + 1)), al_wrap((i + 2)))))),
            acc
        ))
    else:
        return xar_cs_bar_name_loop(s, al_wrap((i + 1)), end, cons(al_sub(s, i, al_wrap((i + 1))), acc))

def xar_cs_bar_tok_p(s, i, end):
    return (
        al_bool((al_wrap((end - i)) >= 2)) and
        (al_bool(al_num_eq(al_at(s, i), 124)) and al_bool(al_num_eq(al_at(s, al_wrap((end - 1))), 124)))
    )

def xar_cs_decode_sym(s, i, end):
    if al_truthy(xar_cs_bar_tok_p(s, i, end)):
        return string_downcase(xar_cs_bar_name_loop(s, al_wrap((i + 1)), al_wrap((end - 1)), None))
    else:
        return string_downcase(al_sub(s, i, end))

# Return the lowercased identifier name if a raw token can introduce a lexical binding (rejecting
# numbers, `#`, `.`, `_`, `nil`, `t`).
def xar_cs_bindable_sym(s, i, end):
    len_2 = al_wrap((end - i))
    if (len_2 <= 0):
        return None
    elif al_truthy(xar_cs_bar_tok_p(s, i, end)):
        low = string_downcase(xar_cs_bar_name_loop(s, al_wrap((i + 1)), al_wrap((end - 1)), None))
        if al_equal(low, "_"):
            return None
        elif al_equal(low, "nil"):
            return "|nil"
        else:
            return low
    else:
        c0 = al_at(s, i)
        if ((c0 >= 48) and (c0 <= 57)):
            return None
        elif al_num_eq(c0, 35):
            return None
        elif (al_num_eq(c0, 45) and
            (len_2 > 1) and
            al_truthy((lambda c1: (al_bool((c1 >= 48)) and al_bool((c1 <= 57))))(al_at(s, al_wrap((i + 1)))))):
            return None
        elif (al_num_eq(len_2, 1) and (al_num_eq(c0, 46) or al_num_eq(c0, 95))):
            return None
        else:
            low = string_downcase(al_sub(s, i, end))
            if al_truthy(xar_str_eq2(low, "nil", "t")):
                return None
            else:
                return low

# Apply pending reader prefixes ('q, 'qq, 'uq) in source order to parent (fq, qq) -> (values nfq nqq)
def xar_cs_apply_pending_loop(ops, fq, qq):
    if (ops is None):
        return (fq, qq)
    else:
        op = head(ops)
        if (fq > 0):
            return (1, qq)
        elif al_eq(op, sym("q")):
            return (1, qq)
        elif al_eq(op, sym("qq")):
            return xar_cs_apply_pending_loop(tail(ops), 0, al_wrap((qq + 1)))
        elif al_eq(op, sym("uq")):
            return xar_cs_apply_pending_loop(tail(ops), 0, (al_wrap((qq - 1)) if (qq > 0) else 0))
        else:
            return xar_cs_apply_pending_loop(tail(ops), fq, qq)

def xar_cs_apply_pending(pending, fq, qq):
    if (pending is None):
        return (fq, qq)
    else:
        return xar_cs_apply_pending_loop(reverse(pending), fq, qq)

# Increment a parser-stack frame's element index and clear transient `ret-ty` state after consuming
# one form, reusing the frame untouched once `expr` argument index >= 1 or in `raw` mode.
def xar_cs_bump(fr):
    fk = al_at(fr, 0)
    fidx = al_at(fr, 1)
    ctx = al_at(fr, 5)
    if ((ctx is None) and (al_eq(fk, sym("raw")) or (al_eq(fk, sym("expr")) and (fidx >= 1)))):
        return fr
    else:
        return [
            fk,
            al_wrap((fidx + 1)),
            al_at(fr, 2),
            al_at(fr, 3),
            al_at(fr, 4),
            (None if al_eq(ctx, sym("ret-ty")) else ctx),
            al_at(fr, 6)
        ]

# Pop a completed S-expression frame in the source rewriter and propagate bound variables (`params`,
# `bnds`, `pat`) into its parent.
def xar_cs_close_frame(stk):
    if (stk is None):
        return None
    else:
        fr = head(stk)
        rem = tail(stk)
        if (rem is None):
            return None
        else:
            fk = al_at(fr, 0)
            par = head(rem)
            pk = al_at(par, 0)
            if (al_eq(pk, sym("expr")) and
                (al_at(par, 1) >= 1) and
                (al_at(par, 5) is None) and
                (not al_truthy(xar_cs_m_sym_in(fk, params, param_pair, bnd, bnds, bnds_star, some_bnds, pat, rec_field, rec_def)))):
                return rem
            else:
                fextra0 = al_at(fr, 4)
                fextra = (
                    map_put(fextra0, al_at(fr, 5), True)
                    if (al_eq(fk, sym("rec-field")) and stringp(al_at(fr, 5)))
                    else fextra0
                )
                pidx = al_wrap((al_at(par, 1) + 1))
                pq = al_at(par, 2)
                pbound = al_at(par, 3)
                pextra = al_at(par, 4)
                pctx = (None if al_eq(al_at(par, 5), sym("ret-ty")) else (None if (al_eq(pk, sym("rec-field")) and al_eq(fk, sym("pat"))) else (sym("need-bnds") if (al_eq(pk, sym("let-adt")) and
                    al_eq(fk, sym("bnds-star")) and
                    al_eq(al_at(fr, 5), sym("atom-pair"))) else (None if (al_eq(pk, sym("let-adt")) and al_eq(fk, sym("bnds-star"))) else al_at(par, 5)))))
                pqq = al_at(par, 6)
                nb = (fextra if (al_eq(fk, sym("params")) and (not al_eq(pk, sym("bind")))) else (fextra if (al_eq(fk, sym("bnd")) and al_truthy(xar_cs_m_sym_in(pk, bnds_star, some_bnds))) else (pbound if (al_eq(fk, sym("bnds-star")) and
                    al_eq(pk, sym("let-adt")) and
                    al_eq(al_at(fr, 5), sym("atom-pair"))) else (fextra if (al_truthy(xar_cs_m_sym_in(fk, bnds, bnds_star)) and
                    al_truthy(xar_cs_m_sym_in(pk, let, par_let, let_star_, let_adt, do_with))) else (fextra if (al_eq(fk, sym("pat")) and al_eq(pk, sym("match-cl"))) else pbound)))))
                ne = (fextra if (al_eq(fk, sym("params")) and al_eq(pk, sym("bind"))) else (fextra if (al_eq(fk, sym("param-pair")) and al_truthy(xar_cs_m_sym_in(pk, params, bnd))) else (fextra if (al_eq(fk, sym("bnd")) and al_truthy(xar_cs_m_sym_in(pk, bnds, bnds_star, some_bnds))) else (fextra if (al_eq(fk, sym("some-bnds")) and al_truthy(xar_cs_m_sym_in(pk, if_some, when_some))) else (fextra if (al_eq(fk, sym("pat")) and al_truthy(xar_cs_m_sym_in(pk, pat, rec_field, if_match, when_match))) else (fextra if ((al_eq(fk, sym("rec-field")) or al_eq(fk, sym("rec-def"))) and al_eq(pk, sym("pat"))) else pextra))))))
                return cons([pk, pidx, pq, nb, ne, pctx, pqq], tail(rem))

# Push a context-typed frame (`expr`, `params`, `bnds`, `pat`, `raw`, etc.) on `(` to track lexical
# scope and quote nesting.
def xar_cs_push_open(stk, pending):
    if (stk is None):
        nfq, nqq = xar_cs_apply_pending(pending, 0, 0)
        return cons([(sym("raw") if (nfq > 0) else sym("expr")), 0, nfq, {}, None, None, nqq], None)
    else:
        fr = head(stk)
        fk = al_at(fr, 0)
        fidx = al_at(fr, 1)
        fq = al_at(fr, 2)
        fbound = al_at(fr, 3)
        fextra = al_at(fr, 4)
        fctx = al_at(fr, 5)
        fqq = al_at(fr, 6)
        nfq, nqq = xar_cs_apply_pending(pending, fq, fqq)
        child = ([sym("raw"), 0, 1, fbound, None, None, 0] if ((not (pending is None)) and (nfq > 0)) else ([sym("param-pair"), 0, 1, fbound, fextra, None, 0] if ((pending is None) and al_eq(fk, sym("params"))) else ([sym("bnd"), 0, 0, fbound, fextra, None, 0] if ((pending is None) and (al_eq(fk, sym("bnds")) or al_eq(fk, sym("bnds-star")))) else ([sym("bnd"), 0, 0, fbound, fextra, None, 0] if ((pending is None) and al_eq(fk, sym("some-bnds")) and (not al_eq(fctx, sym("single")))) else ([sym("param-pair"), 0, 1, fbound, fextra, None, 0] if ((pending is None) and al_eq(fk, sym("bnd")) and al_num_eq(fidx, 0)) else ([sym("rec-field"), 0, 1, fbound, fextra, None, 0] if ((pending is None) and al_eq(fk, sym("pat")) and al_eq(fctx, sym("rec-pat")) and (fidx >= 1)) else ([sym("pat"), 0, 1, fbound, fextra, None, 0] if ((pending is None) and
            al_eq(fk, sym("rec-field")) and
            (al_num_eq(fidx, 1) or (al_num_eq(fidx, 2) and al_eq(fctx, sym("opt"))))) else ([sym("pat"), 0, 1, fbound, fextra, None, 0] if ((pending is None) and
            al_eq(fk, sym("pat")) and
            (not al_eq(fctx, sym("no-bind"))) and
            (fidx >= 1)) else ([sym("raw"), 0, 1, fbound, None, None, 0] if (nfq > 0) else ([sym("expr"), 0, 0, fbound, None, None, nqq] if (nqq > 0) else ([sym("raw"), 0, 1, fbound, None, None, 0] if (al_eq(fk, sym("defun")) and al_num_eq(fidx, 1)) else ([sym("raw"), 0, 1, fbound, None, None, 0] if (al_eq(fk, sym("pack-dyn")) and al_num_eq(fidx, 1)) else ([sym("params"), 0, 1, fbound, fbound, None, 0] if ((al_eq(fk, sym("defun")) and al_num_eq(fidx, 2)) or
            (al_eq(fk, sym("lambda")) and al_num_eq(fidx, 1)) or
            (al_eq(fk, sym("bind")) and al_num_eq(fidx, 1))) else ([sym("raw"), 0, 1, fbound, None, None, 0] if ((al_eq(fk, sym("defun")) or al_eq(fk, sym("lambda"))) and al_eq(fctx, sym("ret-ty"))) else ([sym("bnds"), 0, 1, fbound, fbound, None, 0] if ((al_eq(fk, sym("let")) or al_eq(fk, sym("par-let"))) and al_num_eq(fidx, 1)) else ([sym("bnds-star"), 0, 1, fbound, fbound, None, 0] if (al_eq(fk, sym("let*")) and al_num_eq(fidx, 1)) else ([sym("bnds-star"), 0, 1, fbound, fbound, None, 0] if (al_eq(fk, sym("let-adt")) and (al_num_eq(fidx, 1) or al_eq(fctx, sym("need-bnds")))) else ([sym("bnds-star"), 0, 1, fbound, fbound, None, 0] if (al_eq(fk, sym("do-with")) and al_num_eq(fidx, 2)) else ([sym("some-bnds"), 0, 0, fbound, fbound, None, 0] if ((al_eq(fk, sym("if-some")) or al_eq(fk, sym("when-some"))) and al_num_eq(fidx, 1)) else ([sym("pat"), 0, 1, fbound, fbound, None, 0] if ((al_eq(fk, sym("if-match")) or al_eq(fk, sym("when-match"))) and al_num_eq(fidx, 1)) else ([sym("case-cl"), 0, 0, fbound, None, None, 0] if (al_eq(fk, sym("case")) and (fidx >= 2)) else ([sym("raw"), 0, 1, fbound, None, None, 0] if (al_eq(fk, sym("case-cl")) and al_num_eq(fidx, 0)) else ([sym("match-cl"), 0, 0, fbound, None, None, 0] if (al_eq(fk, sym("match")) and (fidx >= 2)) else ([sym("match-cl"), 0, 0, fbound, None, None, 0] if (al_eq(fk, sym("recv-match")) and (fidx >= 1)) else ([sym("pat"), 0, 1, fbound, fbound, None, 0] if (al_eq(fk, sym("match-cl")) and al_num_eq(fidx, 0)) else (
            lambda ebound:
                [sym("expr"), 0, 0, ebound, None, None, 0]
        )((
                fextra
                if ((al_eq(fk, sym("bind")) and (fidx >= 3)) or
                    (al_eq(fk, sym("if-some")) and al_num_eq(fidx, 2)) or
                    (al_eq(fk, sym("when-some")) and (fidx >= 2)) or
                    (al_eq(fk, sym("if-match")) and al_num_eq(fidx, 3)) or
                    (al_eq(fk, sym("when-match")) and (fidx >= 3)))
                else fbound
            )))))))))))))))))))))))))))
        return cons(child, stk)

# Update a `pat` or `rec-field` frame on one raw atom token (handling `:opt`, `:default`, and record field puns).
# local
def xar_cs_step_pat_frame(src, i, end, fr):
    fk = al_at(fr, 0)
    fidx = al_at(fr, 1)
    fq = al_at(fr, 2)
    fbound = al_at(fr, 3)
    fextra = al_at(fr, 4)
    fctx = al_at(fr, 5)
    fqq = al_at(fr, 6)
    if al_eq(fk, sym("rec-field")):
        if al_num_eq(fidx, 0):
            hn = xar_cs_decode_sym(src, i, end)
            pun0 = (
                al_sub(hn, 1, al_len(hn))
                if ((al_len(hn) > 1) and
                    al_num_eq(al_at(hn, 0), 58) and
                    (not al_equal(hn, ":default")) and
                    (not al_equal(hn, ":opt")))
                else None
            )
            pun = (
                None
                if ((pun0 is None) or al_equal(pun0, "_") or al_equal(pun0, "t") or al_equal(pun0, "nil"))
                else pun0
            )
            return [fk, 1, fq, fbound, fextra, pun, fqq]
        elif (al_num_eq(fidx, 1) and al_equal(xar_cs_decode_sym(src, i, end), ":default")):
            return [sym("rec-def"), 2, 0, fbound, (map_put(fextra, fctx, True) if stringp(fctx) else fextra), None, 0]
        elif (al_num_eq(fidx, 1) and al_equal(xar_cs_decode_sym(src, i, end), ":opt")):
            return [fk, 2, fq, fbound, fextra, sym("opt"), fqq]
        elif al_num_eq(fidx, 1):
            nm = xar_cs_bindable_sym(src, i, end)
            return [fk, 2, fq, fbound, (fextra if (nm is None) else map_put(fextra, nm, True)), None, fqq]
        elif (al_num_eq(fidx, 2) and al_eq(fctx, sym("opt"))):
            nm = xar_cs_bindable_sym(src, i, end)
            return [sym("rec-def"), 3, 0, fbound, (fextra if (nm is None) else map_put(fextra, nm, True)), None, 0]
        elif (al_num_eq(fidx, 2) and al_equal(xar_cs_decode_sym(src, i, end), ":default")):
            return [sym("rec-def"), 3, 0, fbound, fextra, None, 0]
        else:
            return xar_cs_bump(fr)
    elif al_num_eq(fidx, 0):
        hn = xar_cs_decode_sym(src, i, end)
        nctx = (sym("no-bind") if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit") or al_equal(hn, ":after")) else (sym("rec-pat") if al_equal(hn, "record") else fctx))
        return [fk, 1, fq, fbound, fextra, nctx, fqq]
    elif (not al_eq(fctx, sym("no-bind"))):
        nm = xar_cs_bindable_sym(src, i, end)
        if ((nm is None) or (al_eq(fctx, sym("rec-pat")) and al_equal(nm, "&open"))):
            return xar_cs_bump(fr)
        else:
            return [fk, al_wrap((fidx + 1)), fq, fbound, map_put(fextra, nm, True), fctx, fqq]
    else:
        return xar_cs_bump(fr)

# Flush the unmodified raw-source slice up to the current token and append its canonical replacement.
def xar_cs_emit(src, span_start, i, rep, out):
    out1 = (cons(al_sub(src, span_start, i), out) if (span_start < i) else out)
    return cons(rep, out1)

# Process one raw atom token: update binding frames, track `->` return types, and rewrite unshadowed
# aliases (`defun`, `mv-let`, `string-append`, etc.).
def xar_cs_handle_atom(src, i, end, n, topfns, stk, pending, span_start, out):
    if (stk is None):
        return (None, span_start, out)
    else:
        fr = head(stk)
        fk = al_at(fr, 0)
        fidx = al_at(fr, 1)
        fq = al_at(fr, 2)
        fqq = al_at(fr, 6)
        if ((pending is None) and
            al_eq(fk, sym("expr")) and
            (fidx >= 1) and
            al_num_eq(fq, 0) and
            al_num_eq(fqq, 0)):
            return (stk, span_start, out)
        else:
            rem = tail(stk)
            fbound = al_at(fr, 3)
            fextra = al_at(fr, 4)
            fctx = al_at(fr, 5)
            afq, aqq = xar_cs_apply_pending(pending, fq, fqq)
            if (not (pending is None)):
                return (cons(xar_cs_bump(fr), rem), span_start, out)
            elif (afq > 0):
                if (al_eq(fk, sym("params")) or (al_eq(fk, sym("param-pair")) and al_num_eq(fidx, 0))):
                    nm = xar_cs_bindable_sym(src, i, end)
                    if (nm is None):
                        return (cons(xar_cs_bump(fr), rem), span_start, out)
                    else:
                        return (cons([fk, al_wrap((fidx + 1)), fq, fbound, map_put(fextra, nm, True), fctx, fqq], rem), span_start, out)
                elif (al_eq(fk, sym("bnds")) or al_eq(fk, sym("bnds-star"))):
                    nm = xar_cs_bindable_sym(src, i, end)
                    if (nm is None):
                        return (cons(xar_cs_bump(fr), rem), span_start, out)
                    else:
                        nextra = map_put(fextra, nm, True)
                        nbound = (nextra if al_eq(fk, sym("bnds-star")) else fbound)
                        return (cons([fk, al_wrap((fidx + 1)), fq, nbound, nextra, sym("atom-pair"), fqq], rem), span_start, out)
                elif (al_eq(fk, sym("pat")) or al_eq(fk, sym("rec-field"))):
                    return (cons(xar_cs_step_pat_frame(src, i, end, fr), rem), span_start, out)
                else:
                    return (cons(xar_cs_bump(fr), rem), span_start, out)
            elif (aqq > 0):
                if (al_eq(fk, sym("expr")) and al_num_eq(fidx, 0)):
                    hn = xar_cs_decode_sym(src, i, end)
                    if al_equal(hn, "quasiquote"):
                        return (cons([sym("qq"), 1, 0, fbound, fextra, None, al_wrap((fqq + 1))], rem), span_start, out)
                    elif (al_equal(hn, "unquote") or al_equal(hn, "unquote-splicing")):
                        return (cons([sym("uq"), 1, 0, fbound, fextra, None, al_wrap((fqq - 1))], rem), span_start, out)
                    else:
                        return (cons(xar_cs_bump(fr), rem), span_start, out)
                else:
                    return (cons(xar_cs_bump(fr), rem), span_start, out)
            elif ((al_eq(fk, sym("bnd")) or al_eq(fk, sym("some-bnds"))) and al_num_eq(fidx, 0)):
                nm = xar_cs_bindable_sym(src, i, end)
                nctx = (sym("single") if al_eq(fk, sym("some-bnds")) else fctx)
                if (nm is None):
                    return (cons([fk, 1, 0, fbound, fextra, nctx, 0], rem), span_start, out)
                else:
                    return (cons([fk, 1, 0, fbound, map_put(fextra, nm, True), nctx, 0], rem), span_start, out)
            elif ((al_eq(fk, sym("if-match")) or al_eq(fk, sym("when-match"))) and al_num_eq(fidx, 1)):
                nm = xar_cs_bindable_sym(src, i, end)
                if (nm is None):
                    return (cons(xar_cs_bump(fr), rem), span_start, out)
                else:
                    return (cons([fk, 2, 0, fbound, map_put(fextra, nm, True), fctx, 0], rem), span_start, out)
            elif (al_eq(fk, sym("match-cl")) and al_num_eq(fidx, 0)):
                nm = xar_cs_bindable_sym(src, i, end)
                if (nm is None):
                    return (cons(xar_cs_bump(fr), rem), span_start, out)
                else:
                    return (cons([fk, 1, 0, map_put(fbound, nm, True), fextra, fctx, 0], rem), span_start, out)
            elif (al_eq(fk, sym("as-arrow")) and al_num_eq(fidx, 2)):
                nm = xar_cs_bindable_sym(src, i, end)
                if (nm is None):
                    return (cons(xar_cs_bump(fr), rem), span_start, out)
                else:
                    return (cons([fk, 3, 0, map_put(fbound, nm, True), fextra, fctx, 0], rem), span_start, out)
            elif (al_eq(fk, sym("case-cl")) and al_num_eq(fidx, 0)):
                return (cons(xar_cs_bump(fr), rem), span_start, out)
            elif ((al_eq(fk, sym("defun")) or al_eq(fk, sym("lambda"))) and al_eq(fctx, sym("ret-ty"))):
                return (cons([fk, al_wrap((fidx + 1)), 0, fbound, fextra, None, 0], rem), span_start, out)
            elif ((al_eq(fk, sym("defun")) or al_eq(fk, sym("lambda"))) and
                al_num_eq(fidx, (3 if al_eq(fk, sym("defun")) else 2))):
                if al_equal(xar_cs_decode_sym(src, i, end), "->"):
                    return (cons([fk, al_wrap((fidx + 1)), 0, fbound, fextra, sym("ret-ty"), 0], rem), span_start, out)
                else:
                    return (cons(xar_cs_bump(fr), rem), span_start, out)
            elif (al_eq(fk, sym("expr")) and al_num_eq(fidx, 0)):
                hn = xar_cs_decode_sym(src, i, end)
                bhn = xar_compact_base_name(hn)
                is_bar = xar_cs_bar_tok_p(src, i, end)
                if al_truthy(xar_pjtr_m_str_in(hn, "quote", "export", "import", ":type")):
                    return (cons([fk, 1, 1, fbound, fextra, None, 0], rem), span_start, out)
                elif al_equal(hn, "pack-dyn"):
                    return (cons([sym("pack-dyn"), 1, 0, fbound, fextra, None, 0], rem), span_start, out)
                elif al_equal(hn, "quasiquote"):
                    return (cons([sym("qq"), 1, 0, fbound, fextra, None, 1], rem), span_start, out)
                elif al_equal(hn, "make-map"):
                    nfr = [sym("expr"), 1, 0, fbound, fextra, None, 0]
                    if ((not al_truthy(is_bar)) and
                        (not ("make-map" in fbound)) and
                        (not ("make-map" in topfns)) and
                        (not ("map" in fbound)) and
                        (not ("map" in topfns)) and
                        al_truthy((
                            lambda nxt:
                                (al_bool((nxt < n)) and al_bool(al_num_eq(al_at(src, nxt), 41)))
                        )(xar_skip_ws(src, end, n)))):
                        return (cons(nfr, rem), end, xar_cs_emit(src, span_start, i, "map", out))
                    else:
                        return (cons(nfr, rem), span_start, out)
                elif (al_truthy(xar_pjtr_m_str_in(
                        hn,
                        "defun",
                        "def",
                        "defun-local",
                        "def-",
                        "defmacro",
                        "lambda",
                        "let",
                        "par-let",
                        "let*",
                        "mv-let",
                        "bind",
                        "if-some",
                        "when-some",
                        "if-match",
                        "when-match",
                        "case",
                        "match",
                        "recv-match",
                        "defstruct",
                        "struct",
                        "data",
                        "type"
                    )) or
                    al_truthy(xar_pjtr_m_str_in(
                        bhn,
                        "if-let",
                        "when-let",
                        "let-ok",
                        "and-let*",
                        "let-some",
                        "let-result",
                        "do-with",
                        "as->"
                    ))):
                    nfr = xar_pjtr_m_str_case(
                        bhn,
                        "if-let"("if-some")([sym("if-some"), 1, 0, fbound, fbound, None, 0]),
                        "when-let"("when-some")([sym("when-some"), 1, 0, fbound, fbound, None, 0]),
                        ("let*"("let-ok", "and-let*"))([sym("let*"), 1, 0, fbound, fextra, None, 0]),
                        "let-some"("let-result")([sym("let-adt"), 1, 0, fbound, fextra, None, 0]),
                        "do-with"([sym("do-with"), 1, 0, fbound, fextra, None, 0]),
                        "as->"([sym("as-arrow"), 1, 0, fbound, fextra, None, 0]),
                        else_(
                            xar_pjtr_m_str_case(
                                hn,
                                ("defun"("def", "defun-local", "def-", "defmacro"))([sym("defun"), 1, 0, fbound, fextra, None, 0]),
                                "lambda"([sym("lambda"), 1, 0, fbound, fextra, None, 0]),
                                "let"([sym("let"), 1, 0, fbound, fextra, None, 0]),
                                "par-let"([sym("par-let"), 1, 0, fbound, fextra, None, 0]),
                                "mv-let"("bind")([sym("bind"), 1, 0, fbound, fbound, None, 0]),
                                "if-match"([sym("if-match"), 1, 0, fbound, fbound, None, 0]),
                                "when-match"([sym("when-match"), 1, 0, fbound, fbound, None, 0]),
                                "case"([sym("case"), 1, 0, fbound, fextra, None, 0]),
                                "match"([sym("match"), 1, 0, fbound, fextra, None, 0]),
                                "recv-match"([sym("recv-match"), 1, 0, fbound, fextra, None, 0]),
                                else_([sym("struct"), 1, 1, fbound, fextra, None, 0])
                            )
                        )
                    )
                    rep = (
                        None
                        if al_truthy(is_bar)
                        else xar_pjtr_m_str_case(
                            hn,
                            "defun"("def"),
                            "defun-local"("def-"),
                            "mv-let"("bind"),
                            "defstruct"("struct"),
                            else_(None)
                        )
                    )
                    if (rep is None):
                        return (cons(nfr, rem), span_start, out)
                    else:
                        return (cons(nfr, rem), end, xar_cs_emit(src, span_start, i, rep, out))
                else:
                    nfr = [sym("expr"), 1, 0, fbound, fextra, None, 0]
                    rep = (None if al_truthy(is_bar) else xar_cs_rename_builtin(hn))
                    if ((not (rep is None)) and
                        (not (hn in fbound)) and
                        (not (hn in topfns)) and
                        (not (rep in fbound)) and
                        (not (rep in topfns))):
                        return (cons(nfr, rem), end, xar_cs_emit(src, span_start, i, rep, out))
                    else:
                        return (cons(nfr, rem), span_start, out)
            else:
                return (cons(xar_cs_bump(fr), rem), span_start, out)

# Single-pass streaming source rewriter preserving comments, whitespace, and indentation while
# canonicalizing exact aliases and optionally emitting `; Alien:` annotations before top-level forms.
def xar_cs_loop_ann(src, idx, n, topfns, stk, pending, span_start, out, annotate, rem_forms):
    i = xar_skip_ws(src, idx, n)
    if (i >= n):
        final_out = (cons(al_sub(src, span_start, n), out) if (span_start < n) else out)
        return bytes_concat(reverse(final_out))
    else:
        cc = al_at(src, i)
        need_ann = (
            (
                al_bool((stk is None)) and
                (al_bool((pending is None)) and (pairp(rem_forms) and al_bool((not al_num_eq(cc, 41)))))
            )
            if al_truthy(annotate)
            else None
        )
        out0 = (
            xar_cs_emit(src, span_start, i, xar_annotate_line(head(rem_forms), "compact"), out)
            if al_truthy(need_ann)
            else out
        )
        span0 = (i if al_truthy(need_ann) else span_start)
        rem0 = (tail(rem_forms) if al_truthy(need_ann) else rem_forms)
        if al_num_eq(cc, 39):
            return xar_cs_loop_ann(src, al_wrap((i + 1)), n, topfns, stk, cons(sym("q"), pending), span0, out0, annotate, rem0)
        elif al_num_eq(cc, 96):
            return xar_cs_loop_ann(src, al_wrap((i + 1)), n, topfns, stk, cons(sym("qq"), pending), span0, out0, annotate, rem0)
        elif al_num_eq(cc, 44):
            nxt = (
                al_wrap((i + 2))
                if ((al_wrap((i + 1)) < n) and al_num_eq(al_at(src, al_wrap((i + 1))), 64))
                else al_wrap((i + 1))
            )
            return xar_cs_loop_ann(src, nxt, n, topfns, stk, cons(sym("uq"), pending), span0, out0, annotate, rem0)
        elif al_num_eq(cc, 40):
            return xar_cs_loop_ann(src, al_wrap((i + 1)), n, topfns, xar_cs_push_open(stk, pending), None, span0, out0, annotate, rem0)
        elif (al_num_eq(cc, 35) and (al_wrap((i + 1)) < n) and al_num_eq(al_at(src, al_wrap((i + 1))), 40)):
            b = ({} if (stk is None) else al_at(head(stk), 3))
            return xar_cs_loop_ann(src, al_wrap((i + 2)), n, topfns, cons([sym("raw"), 0, 1, b, None, None, 0], stk), None, span0, out0, annotate, rem0)
        elif al_num_eq(cc, 41):
            return xar_cs_loop_ann(src, al_wrap((i + 1)), n, topfns, xar_cs_close_frame(stk), None, span0, out0, annotate, rem0)
        elif al_num_eq(cc, 34):
            nidx = xar_cs_skip_str(src, al_wrap((i + 1)), n)
            nstk = (None if (stk is None) else cons(xar_cs_bump(head(stk)), tail(stk)))
            return xar_cs_loop_ann(src, nidx, n, topfns, nstk, None, span0, out0, annotate, rem0)
        else:
            end = xar_atom_end(src, i, n, al_wrap((i + 1)))
            nstk, nspan, nout = xar_cs_handle_atom(src, i, end, n, topfns, stk, pending, span0, out0)
            return xar_cs_loop_ann(src, end, n, topfns, nstk, None, nspan, nout, annotate, rem0)

# Entry point rewriting raw Alien source text in place with lexical-scope-aware compact alias
# canonicalization and optional `; Alien:` top-level form annotations.
def xar_compact_src_rewrite_opts(src, forms, annotate):
    n = al_len(src)
    return xar_cs_loop_ann(src, xar_skip_shebang(src, n), n, xar_cs_collect_topfns(forms), None, None, 0, None, annotate, forms)

# Entry point rewriting raw Alien source text in place with lexical-scope-aware compact alias
# canonicalization.
def xar_compact_src_rewrite(src, forms):
    return xar_compact_src_rewrite_opts(src, forms, None)

# Render compact Alien by preserving original layout/comments via `xar-compact-src-rewrite-opts`
# inside a temporary arena, honoring `--annotate`.
def xar_render_compact_src(src, forms, opts):
    annotate = (opts.get("annotate") if (not (opts is None)) else None)
    r = (
        lambda stats:
            (
                lambda out:
                    [out, al_at(stats, 0), al_at(stats, 1), al_at(stats, 2), xar_count_lines(out)]
            )(xar_compact_src_rewrite_opts(src, forms, annotate))
    )(xar_prescan(forms))
    return (al_at(r, 0), al_at(r, 1), al_at(r, 2), al_at(r, 3), al_at(r, 4))

# Collects every declared ADT variant name (lowercased), descending into module bodies.
def xar_mnorm_variants(forms, acc):
    if (not pairp(forms)):
        return acc
    elif (pairp(head(forms)) and
        symbolp(head(head(forms))) and
        al_truthy(xar_proper_list_p(head(forms)))):
        f = head(forms)
        hn = string_downcase(str(head(f)))
        return xar_mnorm_variants(tail(forms), (xar_mnorm_variant_names(tail(tail(f)), acc) if (al_equal(hn, "data") and pairp(tail(f))) else (xar_mnorm_variants(tail(tail(f)), acc) if (al_equal(hn, "module") and pairp(tail(f))) else acc)))
    else:
        return xar_mnorm_variants(tail(forms), acc)

# Adds the names of a `data` form's variant specs (bare symbols or `(Name fields...)`).
def xar_mnorm_variant_names(vs, acc):
    if (not pairp(vs)):
        return acc
    elif (symbolp(head(vs)) and (not (head(vs) is None))):
        return xar_mnorm_variant_names(tail(vs), map_put(acc, string_downcase(str(head(vs))), True))
    elif (pairp(head(vs)) and symbolp(head(head(vs))) and (not (head(head(vs)) is None))):
        return xar_mnorm_variant_names(tail(vs), map_put(acc, string_downcase(str(head(head(vs)))), True))
    else:
        return xar_mnorm_variant_names(tail(vs), acc)

# Collects the variables one `or` alternative binds (a nested `or` contributes its first alternative).
def xar_mnorm_alt_vars(pat, vars, acc):
    if ((pat is None) or al_eq(pat, True) or numberp(pat) or f64p(pat) or stringp(pat)):
        return acc
    elif symbolp(pat):
        nm = string_downcase(str(pat))
        if (al_equal(nm, "_") or
            al_equal(nm, "nil") or
            al_equal(nm, "t") or
            (nm in vars) or
            (string_find(nm, "/", 0) >= 0)):
            return acc
        else:
            return map_put(acc, nm, True)
    elif (pairp(pat) and al_truthy(xar_proper_list_p(pat)) and symbolp(head(pat))):
        if (al_eq(head(pat), sym("quote")) or al_eq(head(pat), sym("__xa_vec_lit"))):
            return acc
        elif al_eq(head(pat), sym("or")):
            if pairp(tail(pat)):
                return xar_mnorm_alt_vars(head(tail(pat)), vars, acc)
            else:
                return acc
        else:
            return xar_mnorm_alt_vars_list(tail(pat), vars, acc)
    else:
        return acc

# Folds `xar-mnorm-alt-vars` over the sub-patterns of a compound pattern.
def xar_mnorm_alt_vars_list(pats, vars, acc):
    if pairp(pats):
        return xar_mnorm_alt_vars_list(tail(pats), vars, xar_mnorm_alt_vars(head(pats), vars, acc))
    else:
        return acc

# Raises the compiler's error for an empty `or` or for `or` alternatives binding different variables, at any depth.
def xar_mnorm_check_pat(pat, vars):
    if (not (pairp(pat) and al_truthy(xar_proper_list_p(pat)) and symbolp(head(pat)))):
        return True
    elif (al_eq(head(pat), sym("quote")) or al_eq(head(pat), sym("__xa_vec_lit"))):
        return True
    elif al_eq(head(pat), sym("or")):
        if (tail(pat) is None):
            raise RuntimeError("Match error: invalid or-pattern")
        else:
            ref = xar_mnorm_alt_vars(head(tail(pat)), vars, {})
            xar_mnorm_check_alts(tail(tail(pat)), vars, ref)
            return xar_mnorm_check_pats(tail(pat), vars)
    else:
        return xar_mnorm_check_pats(tail(pat), vars)

# Checks every sub-pattern of a compound pattern.
def xar_mnorm_check_pats(pats, vars):
    if pairp(pats):
        xar_mnorm_check_pat(head(pats), vars)
        return xar_mnorm_check_pats(tail(pats), vars)
    else:
        return True

# Compares each remaining `or` alternative's bound-variable set with the first alternative's.
def xar_mnorm_check_alts(alts, vars, ref):
    if (alts is None):
        return True
    else:
        vs = xar_mnorm_alt_vars(head(alts), vars, {})
        if (al_num_eq(al_len(vs), al_len(ref)) and al_truthy(xar_map_same_keys_loop(map_keys(vs), ref))):
            return xar_mnorm_check_alts(tail(alts), vars, ref)
        else:
            raise RuntimeError("Match error: or-pattern alternatives must bind identical variables")

# Returns the ADT constructor an alternative requires (a declared variant name), or nil.
def xar_mnorm_ctor(pat, vars):
    if (symbolp(pat) and (not (pat is None)) and (string_downcase(str(pat)) in vars)):
        return string_downcase(str(pat))
    elif (pairp(pat) and
        symbolp(head(pat)) and
        (not (head(pat) is None)) and
        (string_downcase(str(head(pat))) in vars)):
        return string_downcase(str(head(pat)))
    else:
        return None

# Proves two patterns can never match the same value (different constructors, literals or vector arities at some
# common position); nil means they may overlap.
def xar_mnorm_disjoint_p(p1, p2, vars):
    c1 = xar_mnorm_ctor(p1, vars)
    c2 = xar_mnorm_ctor(p2, vars)
    if ((not (c1 is None)) and (not (c2 is None))):
        if al_equal(c1, c2):
            return (
                (xar_mnorm_disjoint_list_p(tail(p1), tail(p2), vars) if pairp(p2) else None)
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
        al_num_eq(xar_proper_list_len(p1), 3) and
        al_num_eq(xar_proper_list_len(p2), 3)):
        return xar_mnorm_disjoint_list_p(tail(p1), tail(p2), vars)
    elif (pairp(p1) and
        pairp(p2) and
        al_eq(head(p1), sym("vec")) and
        al_eq(head(p2), sym("vec")) and
        al_truthy(xar_proper_list_p(p1)) and
        al_truthy(xar_proper_list_p(p2))):
        if al_num_eq(xar_proper_list_len(p1), xar_proper_list_len(p2)):
            return xar_mnorm_disjoint_list_p(tail(p1), tail(p2), vars)
        else:
            return True
    elif (pairp(p1) and
        pairp(p2) and
        al_eq(head(p1), sym("list")) and
        al_eq(head(p2), sym("list")) and
        al_truthy(xar_proper_list_p(p1)) and
        al_truthy(xar_proper_list_p(p2))):
        if al_num_eq(xar_proper_list_len(p1), xar_proper_list_len(p2)):
            return xar_mnorm_disjoint_list_p(tail(p1), tail(p2), vars)
        else:
            return True
    elif ((al_truthy(xar_mnorm_seq_kind_p(p1, sym("list"))) and
            al_truthy(xar_mnorm_seq_kind_p(p2, sym("vec")))) or
        (al_truthy(xar_mnorm_seq_kind_p(p1, sym("vec"))) and
            al_truthy(xar_mnorm_seq_kind_p(p2, sym("list"))))):
        return True
    else:
        return None

# Classifies a pattern as matching only lists (`cons`/`list`) or only vectors (`vec`), so the two never overlap.
def xar_mnorm_seq_kind_p(p, kind):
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
def xar_mnorm_disjoint_list_p(ps1, ps2, vars):
    if ((not pairp(ps1)) or (not pairp(ps2))):
        return None
    elif al_truthy(xar_mnorm_disjoint_p(head(ps1), head(ps2), vars)):
        return True
    else:
        return xar_mnorm_disjoint_list_p(tail(ps1), tail(ps2), vars)

# Tests whether the alternatives of an `or` pattern are pairwise disjoint.
def xar_mnorm_alts_disjoint_p(alts, vars):
    if (alts is None):
        return True
    elif al_truthy(xar_mnorm_disjoint_all_p(head(alts), tail(alts), vars)):
        return xar_mnorm_alts_disjoint_p(tail(alts), vars)
    else:
        return None

# Tests whether an alternative is disjoint from every alternative in a list.
def xar_mnorm_disjoint_all_p(p, ps, vars):
    if (ps is None):
        return True
    elif al_truthy(xar_mnorm_disjoint_p(p, head(ps), vars)):
        return xar_mnorm_disjoint_all_p(p, tail(ps), vars)
    else:
        return None

# Finds a variable-binding `or` the target cannot render faithfully: a guarded overlapping one in
# Rust/Erlang (they re-run the guard per alternative, while Alien runs it only on the first match).
def xar_mnorm_bad_or_p(pat, vars, lang, hasg):
    if (not (pairp(pat) and al_truthy(xar_proper_list_p(pat)) and symbolp(head(pat)))):
        return None
    elif (al_eq(head(pat), sym("quote")) or al_eq(head(pat), sym("__xa_vec_lit"))):
        return None
    elif (al_eq(head(pat), sym("or")) and
        (al_len(xar_mnorm_alt_vars(pat, vars, {})) > 0) and
        al_truthy(hasg) and
        (al_equal(lang, "rust") or al_equal(lang, "erl")) and
        (not al_truthy(xar_mnorm_alts_disjoint_p(tail(pat), vars)))):
        return True
    else:
        return xar_mnorm_bad_or_list_p(tail(pat), vars, lang, hasg)

# Tests whether any sub-pattern contains an unsupported binding `or`.
def xar_mnorm_bad_or_list_p(pats, vars, lang, hasg):
    if (not pairp(pats)):
        return None
    elif al_truthy(xar_mnorm_bad_or_p(head(pats), vars, lang, hasg)):
        return True
    else:
        return xar_mnorm_bad_or_list_p(tail(pats), vars, lang, hasg)

# Normalizes and validates the clause patterns of a `match`/`recv-match` clause list (`:after` arms kept).
def xar_mnorm_clauses(cls, vars, lang, racc):
    if (cls is None):
        return reverse(racc)
    elif (not pairp(cls)):
        return xar_rev_append(racc, cls)
    elif (not pairp(head(cls))):
        return xar_mnorm_clauses(tail(cls), vars, lang, cons(head(cls), racc))
    else:
        cl = head(cls)
        pat = head(cl)
        hasg = (
            pairp(tail(cl)) and
            (
                symbolp(head(tail(cl))) and
                (
                    al_bool((not (head(tail(cl)) is None))) and
                    al_equal(string_downcase(str(head(tail(cl)))), ":when")
                )
            )
        )
        if (pairp(pat) and symbolp(head(pat)) and al_equal(string_downcase(str(head(pat))), ":after")):
            return xar_mnorm_clauses(tail(cls), vars, lang, cons(cl, racc))
        elif (symbolp(pat) and (not (pat is None)) and al_equal(string_downcase(str(pat)), "else")):
            return xar_mnorm_clauses(tail(cls), vars, lang, cons(cons(sym("_"), tail(cl)), racc))
        else:
            xar_mnorm_check_pat(pat, vars)
            if al_truthy(xar_mnorm_bad_or_p(pat, vars, lang, hasg)):
                raise RuntimeError(("Match error: " + lang + " rendering does not support a guarded variable-binding or-pattern" + " with overlapping alternatives"))
            return xar_mnorm_clauses(tail(cls), vars, lang, cons(cl, racc))

# Normalizes the clause patterns of one `match`/`recv-match` form.
def xar_mnorm_match_form(e, vars, lang):
    if al_eq(head(e), sym("recv-match")):
        return cons(head(e), xar_mnorm_clauses(tail(e), vars, lang, None))
    elif pairp(tail(e)):
        return cons(head(e), cons(head(tail(e)), xar_mnorm_clauses(tail(tail(e)), vars, lang, None)))
    else:
        return e

# Walk proper lists in depth-first order, retaining the original spine unless a descendant changed.
# local
def xar_mnorm_eval(e, vars: dict[Any, Any], lang: str, kstk: list[list[Any]]):
    if ((not pairp(e)) or
        (not al_truthy(xar_proper_list_p(e))) or
        al_eq(head(e), sym("quote")) or
        al_eq(head(e), sym("__xa_vec_lit")) or
        al_eq(head(e), sym("quasiquote"))):
        return xar_mnorm_cont(e, vars, lang, kstk)
    else:
        forms = (
            xar_mnorm_match_form(e, vars, lang)
            if (al_eq(head(e), sym("match")) or al_eq(head(e), sym("recv-match")))
            else e
        )
        return xar_mnorm_items(forms, forms, None, vars, lang, kstk)

# Visit only compound children; atoms never need match normalization or a continuation frame.
# local
def xar_mnorm_items(forms, rest, edits: list[tuple[Any, Any]], vars: dict[Any, Any], lang: str, kstk: list[list[Any]]):
    if (rest is None):
        return xar_mnorm_cont((forms if (edits is None) else xar_mnorm_patch(forms, reverse(edits), None)), vars, lang, kstk)
    elif pairp(head(rest)):
        return xar_mnorm_eval(head(rest), vars, lang, cons([forms, rest, edits], kstk))
    else:
        return xar_mnorm_items(forms, tail(rest), edits, vars, lang, kstk)

# Record just the changed child and the identity of its original list cell.
# local
def xar_mnorm_cont(val, vars: dict[Any, Any], lang: str, kstk: list[list[Any]]):
    if (kstk is None):
        return val
    else:
        fr = head(kstk)
        cell = al_at(fr, 1)
        edits = al_at(fr, 2)
        next = (edits if al_eq(val, head(cell)) else cons(cons(cell, val), edits))
        return xar_mnorm_items(al_at(fr, 0), tail(cell), next, vars, lang, tail(kstk))

# Rebuild through the last edited cell, sharing the untouched suffix with the input.
# local
def xar_mnorm_patch(forms, edits: list[tuple[Any, Any]], acc: list[Any]):
    if (edits is None):
        return xar_rev_append(acc, forms)
    elif al_eq(forms, caar(edits)):
        return xar_mnorm_patch(tail(forms), tail(edits), cons(cdar(edits), acc))
    else:
        return xar_mnorm_patch(tail(forms), edits, cons(head(forms), acc))

# Zero-allocation check whether an AST subtree contains any unquoted `match` or `recv-match` form.
# local
def xar_mnorm_has_match_p(x) -> bool:
    if (not pairp(x)):
        return None
    else:
        a = head(x)
        if (al_eq(a, sym("quote")) or al_eq(a, sym("__xa_vec_lit")) or al_eq(a, sym("quasiquote"))):
            return None
        elif (al_eq(a, sym("match")) or al_eq(a, sym("recv-match"))):
            return True
        elif (pairp(a) and al_truthy(xar_mnorm_has_match_p(a))):
            return True
        else:
            return xar_mnorm_has_match_p(tail(x))

# Normalize top-level forms, running the continuation-passing rewriter only on forms containing `match`/`recv-match`.
# local
def xar_mnorm_top_loop(forms, vars, lang, acc, chg):
    if (forms is None):
        if al_truthy(chg):
            return reverse(acc)
        else:
            return None
    else:
        f = head(forms)
        nf = (xar_mnorm_eval(f, vars, lang, None) if al_truthy(xar_mnorm_has_match_p(f)) else f)
        return xar_mnorm_top_loop(tail(forms), vars, lang, cons(nf, acc), (chg if al_truthy(chg) else al_bool((not al_eq(nf, f)))))

# Normalizes every match clause pattern of a program before rendering it in `lang`.
def xar_mnorm_forms(forms, lang):
    if (not al_truthy(xar_mnorm_has_match_p(forms))):
        return forms
    else:
        vars = xar_mnorm_variants(forms, {})
        res = xar_mnorm_top_loop(forms, vars, lang, None, None)
        if (res is None):
            return forms
        else:
            return res

# Return true when every byte in `s[i..end)` is a Python ASCII identifier character (`[A-Za-z0-9_]`).
def xar_py_ident_span_p(s, i, end):
    if (i >= end):
        return True
    else:
        b = al_at(s, i)
        if (((b >= 97) and (b <= 122)) or
            ((b >= 65) and (b <= 90)) or
            ((b >= 48) and (b <= 57)) or
            al_num_eq(b, 95)):
            return xar_py_ident_span_p(s, al_wrap((i + 1)), end)
        else:
            return None

# Scan rendered Python lines for function parameter annotations (`def ...(...: ...):`) or top-level
# annotated assignments (`ident: Type = ...`) that require `from __future__ import annotations`.
def xar_py_has_param_ann_loop(body, i, n):
    if (i >= n):
        return None
    else:
        nl = bytes_find_byte(body, i, 10)
        eol = (n if (nl < 0) else nl)
        llen = al_wrap((eol - i))
        if ((llen >= 6) and al_truthy(string_eq_at(body, i, "def "))):
            lp = bytes_find_byte(body, al_wrap((i + 4)), 40)
            if ((lp >= 0) and (lp < eol)):
                col = string_find(body, ": ", al_wrap((lp + 1)))
                if ((col >= 0) and (col < eol)):
                    return True
                else:
                    return xar_py_has_param_ann_loop(body, al_wrap((eol + 1)), n)
            else:
                return xar_py_has_param_ann_loop(body, al_wrap((eol + 1)), n)
        elif ((llen >= 6) and
            al_truthy((
                lambda c0:
                    (
                        (al_bool((c0 >= 97)) and al_bool((c0 <= 122))) or
                        ((al_bool((c0 >= 65)) and al_bool((c0 <= 90))) or al_bool(al_num_eq(c0, 95)))
                    )
            )(al_at(body, i)))):
            col = string_find(body, ": ", i)
            if ((col > i) and
                (col < eol) and
                al_truthy(xar_py_ident_span_p(body, i, col)) and
                al_truthy((
                    lambda eqp:
                        (al_bool((eqp >= 0)) and al_bool((eqp < eol)))
                )(string_find(body, " = ", al_wrap((col + 2)))))):
                return True
            else:
                return xar_py_has_param_ann_loop(body, al_wrap((eol + 1)), n)
        else:
            return xar_py_has_param_ann_loop(body, al_wrap((eol + 1)), n)

# Detect whether rendered Python code references postponed annotations (`Any`, `Pid`, `Callable`,
# type aliases, parameter/return annotations, or top-level annotated bindings) requiring
# `from __future__ import annotations`.
def xar_py_needs_future_ann_p(body, stbl):
    return (
        True
        if ("__has_type_alias" in stbl)
        else al_or(
            xar_str_contains_p(body, "Callable["),
            lambda: al_or(
                xar_str_contains_p(body, "Future["),
                lambda: al_or(
                    xar_str_contains_p(body, ": Any"),
                    lambda: al_or(
                        xar_str_contains_p(body, "-> Any"),
                        lambda: al_or(
                            xar_str_contains_p(body, "[Any"),
                            lambda: al_or(
                                xar_str_contains_p(body, ", Any"),
                                lambda: al_or(
                                    xar_str_contains_p(body, "Any |"),
                                    lambda: al_or(
                                        xar_str_contains_p(body, ": Pid"),
                                        lambda: al_or(
                                            xar_str_contains_p(body, "-> Pid"),
                                            lambda: al_or(
                                                xar_str_contains_p(body, "[Pid"),
                                                lambda: al_or(
                                                    xar_str_contains_p(body, ", Pid"),
                                                    lambda: al_or(
                                                        xar_str_contains_p(body, ") -> "),
                                                        lambda: xar_py_has_param_ann_loop(body, 0, al_len(body))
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

# Full rendering pipeline: match normalization, then per target the Wave-T11 preparation, pre-scan,
# injective mangling, PascalCase collision fix, TS import disambiguation, banner, body, minimal
# `al_*` prelude, and UTF-8 byte escaping.
def xar_render_program_with_cases(forms0, lang, annotate, cases, docmap):
    forms = (
        forms0
        if al_equal(lang, "compact")
        else xar_mnorm_forms(xar_ffi_cb_norm_forms(xar_t18_forms(forms0, lang)), lang)
    )
    return xar_render_program_dispatch(forms, lang, annotate, cases, docmap)

# Dispatches a (normalized) program to the compact, Go, Erlang, C++20, Swift, Kotlin, or shared py/js/ts/rust renderer.
def xar_render_program_dispatch(forms, lang, annotate, cases, docmap):
    if al_equal(lang, "compact"):
        return xar_render_compact(forms, "", (map_put({}, "annotate", True) if al_truthy(annotate) else {}))
    elif al_equal(lang, "go"):
        return xar_render_go_program_full(forms, annotate, cases, docmap)
    elif al_equal(lang, "erl"):
        return xar_render_erl_program_docs(forms, annotate, cases, docmap)
    elif al_equal(lang, "cpp"):
        return xar_render_cpp_program_full(forms, annotate, cases, docmap)
    elif al_equal(lang, "swift"):
        return xar_render_swift_program_full(forms, annotate, cases, docmap)
    elif al_equal(lang, "kotlin"):
        return xar_render_kotlin_program_full(forms, annotate, cases, docmap)
    else:
        r = (
            lambda forms_2, info:
                (
                    lambda stats:
                        (
                            lambda stbl00:
                                (
                                    lambda stbl0:
                                        (
                                            lambda stbl1:
                                                (
                                                    lambda stbl:
                                                        (
                                                            lambda banner0:
                                                                (
                                                                    lambda body:
                                                                        (
                                                                            lambda banner1:
                                                                                (
                                                                                    lambda banner:
                                                                                        (
                                                                                            lambda prelude:
                                                                                                (
                                                                                                    lambda out:
                                                                                                        [out, al_at(stats, 0), al_at(stats, 1), al_at(stats, 2), xar_count_lines(out)]
                                                                                                )(xar_fix_bytes((banner if al_num_eq(al_len(body), 0) else (banner + prelude + "\n" + body)), lang))
                                                                                        )((xar_t11_num_prelude(lang, stbl) + xar_render_prelude(body, lang)))
                                                                                )(((banner1 + xar_t21_py_bor_imports(body)) if al_equal(lang, "py") else banner1))
                                                                        )((
                                                                                (banner0 + "from __future__ import annotations\n")
                                                                                if (al_equal(lang, "py") and
                                                                                    (not al_truthy(xar_str_contains_p(banner0, "from __future__ import annotations"))) and
                                                                                    al_truthy(xar_py_needs_future_ann_p(body, stbl)))
                                                                                else banner0
                                                                            ))
                                                                )(xar_render_top_loop_env(
                                                                        forms_2,
                                                                        stbl,
                                                                        lang,
                                                                        annotate,
                                                                        xar_env_seed_top_defs_in(forms_2, xar_env_empty_s(lang, stbl), stbl, lang),
                                                                        docmap,
                                                                        "t:",
                                                                        0,
                                                                        None
                                                                    ))
                                                        )(xar_render_banner(stats, lang))
                                                )((xar_t21_prescan_borfns(forms_2, stbl1, None) if al_equal(lang, "rust") else stbl1))
                                        )((xar_ts_prescan_imports(forms_2, stbl0) if al_equal(lang, "ts") else stbl0))
                                )(xar_t11_stbl(stbl00, info, lang))
                        )(xar_fix_pascal_collisions(map_put(al_at(stats, 7), ("__kw_" + lang), xar_build_mangle(forms_2, lang, al_at(stats, 7)))))
                )(xar_prescan_with_cases(forms_2, cases))
        )(*(xar_t11_prepare(forms, lang)))
        return (al_at(r, 0), al_at(r, 1), al_at(r, 2), al_at(r, 3), al_at(r, 4))

# Render a parsed program while scanning raw source text first to preserve original type/variant
# casing and positional docblocks across all rendered target languages.
def xar_render_program_src(src, forms, lang, annotate):
    docmap = ({} if al_equal(lang, "compact") else xar_scan_docblocks(src))
    return xar_render_program_with_cases(forms, lang, annotate, xar_scan_decl_cases(src), docmap)

# Render a parsed program without raw source casing metadata.
def xar_render_program(forms, lang, annotate):
    return xar_render_program_with_cases(forms, lang, annotate, {}, {})

