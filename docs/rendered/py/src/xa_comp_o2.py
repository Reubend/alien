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
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Checks whether a variable name appears in a binder symbol list (`mv-let`/`lambda`) so shadowing stops search.
def xa_euv_sym_in_list_p(syms, vname):
    if (syms is None):
        return None
    elif al_equal(str(head(syms)), vname):
        return True
    else:
        return xa_euv_sym_in_list_p(tail(syms), vname)

# Checks whether a `let` binding list shadows `vname` in its body.
def xa_euv_bnds_has_p(bnds, vname):
    if (bnds is None):
        return None
    else:
        b = head(bnds)
        if (pairp(b) and al_equal(str(xa_mac_bnd_var(b)), vname)):
            return True
        else:
            return xa_euv_bnds_has_p(tail(bnds), vname)

# Queues `let*` initializer RHSs and body onto the variable-use stack, stopping once a binding shadows `vname`.
def xa_euv_push_letstar(bnds, body, stk, vname):
    if (bnds is None):
        return xa_rev_prepend(body, stk)
    else:
        b = head(bnds)
        s1 = cons(nth(1, b), stk)
        if (pairp(b) and al_equal(str(xa_mac_bnd_var(b)), vname)):
            return s1
        else:
            return xa_euv_push_letstar(tail(bnds), body, s1, vname)

# Lexical-scope-aware explicit-stack scan testing whether `vname` occurs free in any queued expression.
def xa_euv_loop(stk, vname):
    if (stk is None):
        return None
    else:
        expr = head(stk)
        rem = tail(stk)
        if symbolp(expr):
            if al_equal(str(expr), vname):
                return True
            else:
                return xa_euv_loop(rem, vname)
        elif (pairp(expr) is None):
            return xa_euv_loop(rem, vname)
        else:
            hd = head(expr)
            args = tail(expr)
            if (symbolp(hd) is None):
                return xa_euv_loop(xa_rev_prepend(expr, rem), vname)
            else:
                hn = str(hd)
                if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
                    return xa_euv_loop(rem, vname)
                elif al_equal(hn, "let"):
                    bnds = head(args)
                    s1 = xa_push_mc_rhss(bnds, rem)
                    if al_truthy(xa_euv_bnds_has_p(bnds, vname)):
                        return xa_euv_loop(s1, vname)
                    else:
                        return xa_euv_loop(xa_rev_prepend(tail(args), s1), vname)
                elif al_equal(hn, "let*"):
                    return xa_euv_loop(xa_euv_push_letstar(head(args), tail(args), rem, vname), vname)
                elif al_equal(hn, "mv-let"):
                    s1 = cons(nth(1, args), rem)
                    if al_truthy(xa_euv_sym_in_list_p(head(args), vname)):
                        return xa_euv_loop(s1, vname)
                    else:
                        return xa_euv_loop(xa_rev_prepend(tail(tail(args)), s1), vname)
                elif al_equal(hn, "lambda"):
                    if al_truthy(xa_euv_sym_in_list_p(head(args), vname)):
                        return xa_euv_loop(rem, vname)
                    else:
                        return xa_euv_loop(xa_rev_prepend(tail(args), rem), vname)
                elif al_equal(hn, "case"):
                    return xa_euv_loop(cons(head(args), xa_ref_scan_push_case(tail(args), rem)), vname)
                elif al_equal(hn, "cond"):
                    return xa_euv_loop(xa_leaf_cond_push(args, rem), vname)
                elif al_equal(hn, "__xa_setq"):
                    if al_equal(str(head(args)), vname):
                        return True
                    else:
                        return xa_euv_loop(cons(nth(1, args), rem), vname)
                elif al_equal(hn, "__xa_uniq"):
                    return xa_euv_loop((cons(nth(1, args), rem) if pairp(tail(args)) else rem), vname)
                elif (al_equal(hn, "if") or
                    al_equal(hn, "and") or
                    al_equal(hn, "or") or
                    al_equal(hn, "progn") or
                    al_equal(hn, "__xa_while") or
                    al_equal(hn, "catch-return") or
                    al_equal(hn, "return-val") or
                    al_equal(hn, "values") or
                    al_equal(hn, "with-arena")):
                    return xa_euv_loop(xa_rev_prepend(args, rem), vname)
                elif al_equal(hn, vname):
                    return True
                else:
                    return xa_euv_loop(xa_rev_prepend(args, rem), vname)

# Entry point testing whether `vname` is referenced free anywhere in an expression list (respecting shadowing).
def xa_exprs_use_var_p(exprs, vname):
    return xa_euv_loop(exprs, vname)

# Queues `let*` initializers with incrementally extended shadowing sets during parameter-use counting.
def xa_o2_ord_push_letstar(bnds, shad, stk):
    if (bnds is None):
        return cons(shad, stk)
    else:
        b = head(bnds)
        s1 = cons(cons(nth(1, b), shad), stk)
        nshad = (xa_avl_put(str(xa_mac_bnd_var(b)), True, shad) if pairp(b) else shad)
        return xa_o2_ord_push_letstar(tail(bnds), nshad, s1)

# Extracts the ordered list of initializer RHS expressions from a `let` binding list.
def xa_o2_collect_rhss(bnds, acc):
    if (bnds is None):
        return reverse(acc)
    else:
        return xa_o2_collect_rhss(tail(bnds), cons(nth(1, head(bnds)), acc))

# Control-flow and dynamic-call heads (`lambda`, `__xa_setq`, `__xa_while`, `with-arena`, `catch-return`,
# `funcall`) barred from `-O2` inlining.
def xa_o2_inline_banned_head_p(hname):
    if (al_equal(hname, "lambda") or
        al_equal(hname, "__xa_setq") or
        al_equal(hname, "__xa_while") or
        al_equal(hname, "with-arena")):
        return True
    else:
        return (
            al_equal(hname, "catch-return") or
            (al_equal(hname, "return-val") or al_equal(hname, "funcall"))
        )

# Bounded explicit-stack analyzer counting AST nodes (<=95), self-calls, and user calls for `-O2` inline heuristics.
def xa_o2_inline_ast_loop(stk, fname, funs, nodes, selfcnt, ucnt):
    if (nodes > 95):
        return None
    elif (stk is None):
        return [nodes, selfcnt, ucnt]
    else:
        expr = head(stk)
        rem = tail(stk)
        nn = (nodes + 1)
        if (nn > 95):
            return None
        elif symbolp(expr):
            if (al_truthy(fname) and al_equal(str(expr), fname)):
                return None
            else:
                return xa_o2_inline_ast_loop(rem, fname, funs, nn, selfcnt, ucnt)
        elif (pairp(expr) is None):
            return xa_o2_inline_ast_loop(rem, fname, funs, nn, selfcnt, ucnt)
        else:
            hd = head(expr)
            args = tail(expr)
            if (symbolp(hd) is None):
                return xa_o2_inline_ast_loop(xa_rev_prepend(expr, rem), fname, funs, nn, selfcnt, ucnt)
            else:
                hname = str(hd)
                if (al_truthy(fname) and al_equal(hname, fname)):
                    return xa_o2_inline_ast_loop(xa_rev_prepend(args, rem), fname, funs, nn, (selfcnt + 1), ucnt)
                elif al_equal(hname, "__xa_vec_lit"):
                    return None
                elif al_equal(hname, "quote"):
                    if al_truthy(xa_inline_compound_quote_p(args)):
                        return None
                    else:
                        return xa_o2_inline_ast_loop(rem, fname, funs, nn, selfcnt, ucnt)
                elif al_truthy(xa_o2_inline_banned_head_p(hname)):
                    return None
                elif ((al_equal(hname, "let") or al_equal(hname, "let*")) and
                    (xa_o2_inline_shadow_idx(head(args), fname, 0) >= 0)):
                    return xa_o2_inline_ast_shadow(al_equal(hname, "let*"), args, rem, fname, funs, nn, selfcnt, ucnt)
                elif (al_equal(hname, "let") or al_equal(hname, "let*")):
                    s1 = xa_push_mc_rhss(head(args), rem)
                    return xa_o2_inline_ast_loop(xa_rev_prepend(tail(args), s1), fname, funs, nn, selfcnt, ucnt)
                elif al_equal(hname, "case"):
                    return xa_o2_inline_ast_loop(cons(head(args), xa_ref_scan_push_case(tail(args), rem)), fname, funs, nn, selfcnt, ucnt)
                elif al_equal(hname, "mv-let"):
                    return xa_o2_inline_ast_loop(xa_rev_prepend(tail(args), rem), fname, funs, nn, selfcnt, ucnt)
                elif al_equal(hname, "cond"):
                    return xa_o2_inline_ast_loop(xa_leaf_cond_push(args, rem), fname, funs, nn, selfcnt, ucnt)
                else:
                    nuc = (ucnt if (xa_sb_get(hname, funs) is None) else (ucnt + 1))
                    return xa_o2_inline_ast_loop(xa_rev_prepend(args, rem), fname, funs, nn, selfcnt, nuc)

# Index of the first `let`/`let*` binding of `bnds` from `i` whose variable is `fname`, or -1: a local that lexically
# shadows the inlinee's own name, so references to it in its scope are neither self-calls nor self-references.
def xa_o2_inline_shadow_idx(bnds, fname, i: int):
    if (not pairp(bnds)):
        return -1
    elif (al_truthy(fname) and
        pairp(head(bnds)) and
        symbolp(xa_mac_bnd_var(head(bnds))) and
        al_equal(str(xa_mac_bnd_var(head(bnds))), fname)):
        return i
    else:
        return xa_o2_inline_shadow_idx(tail(bnds), fname, al_wrap((i + 1)))

# xa-o2-inline-ast-loop step for a `let` (`seq` nil) or `let*` binding `fname` at xa-o2-inline-shadow-idx `k`: the
# initializers outside the shadow's scope (all of a `let`'s, a `let*`'s up to its shadowing binding) are scanned
# against `fname` with the rest of the stack, while the body and the later `let*` initializers are scanned first
# with a nil name (matching no symbol, not even `||`), keeping the node, self-call and user-call budgets exact.
def xa_o2_inline_ast_shadow(seq, args, rem, fname, funs, nn, selfcnt, ucnt):
    bnds = head(args)
    sp = (
        xa_be_a64_par_take_drop(bnds, al_wrap((xa_o2_inline_shadow_idx(bnds, fname, 0) + 1)), None)
        if al_truthy(seq)
        else cons(bnds, None)
    )
    r = xa_o2_inline_ast_loop(xa_push_mc_rhss(tail(sp), tail(args)), None, funs, nn, selfcnt, ucnt)
    if (r is None):
        return None
    else:
        return xa_o2_inline_ast_loop(xa_push_mc_rhss(head(sp), rem), fname, funs, nth(0, r), nth(1, r), nth(2, r))

# Increments a function's external (non-self) call-site count in the `-O2` inline cost table.
def xa_o2_cc_inc(nm, cnts):
    hit = xa_sb_get_val(nm, cnts)
    return xa_sb_put(nm, (1 if (hit is None) else (hit + 1)), cnts)

# Reads a function's tallied external call-site count (defaulting to 0).
def xa_o2_cc_get(nm, cnts):
    hit = xa_sb_get_val(nm, cnts)
    if (hit is None):
        return 0
    else:
        return hit

# Explicit-stack call-site counter tallying non-self direct calls to every user function for `-O2` inline budgeting.
def xa_o2_cc_scan(stk, curfn, funs, cnts):
    if (stk is None):
        return cnts
    else:
        expr = head(stk)
        rem = tail(stk)
        if (pairp(expr) is None):
            return xa_o2_cc_scan(rem, curfn, funs, cnts)
        else:
            hd = head(expr)
            args = tail(expr)
            if (symbolp(hd) is None):
                return xa_o2_cc_scan(xa_rev_prepend(expr, rem), curfn, funs, cnts)
            else:
                hn = str(hd)
                if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
                    return xa_o2_cc_scan(rem, curfn, funs, cnts)
                elif (al_equal(hn, "let") or al_equal(hn, "let*")):
                    s1 = xa_push_mc_rhss(head(args), rem)
                    return xa_o2_cc_scan(xa_rev_prepend(tail(args), s1), curfn, funs, cnts)
                elif al_equal(hn, "case"):
                    return xa_o2_cc_scan(cons(head(args), xa_ref_scan_push_case(tail(args), rem)), curfn, funs, cnts)
                elif al_equal(hn, "mv-let"):
                    return xa_o2_cc_scan(xa_rev_prepend(tail(args), rem), curfn, funs, cnts)
                elif al_equal(hn, "cond"):
                    return xa_o2_cc_scan(xa_leaf_cond_push(args, rem), curfn, funs, cnts)
                elif al_equal(hn, "lambda"):
                    return xa_o2_cc_scan(xa_rev_prepend(tail(args), rem), curfn, funs, cnts)
                else:
                    ncnts = (
                        xa_o2_cc_inc(hn, cnts)
                        if ((not al_equal(hn, curfn)) and al_truthy(xa_sb_has_p(hn, funs)))
                        else cnts
                    )
                    return xa_o2_cc_scan(xa_rev_prepend(args, rem), curfn, funs, ncnts)

# Aggregates external call-site counts across all functions in the module.
def xa_o2_cc_defuns(names, funs, cnts):
    if (names is None):
        return cnts
    else:
        fn = head(names)
        frec = xa_sb_get_val(fn, funs)
        ncnts = xa_o2_cc_scan(nth(3, frec), fn, funs, cnts)
        return xa_o2_cc_defuns(tail(names), funs, ncnts)

# Predicate checking whether an AST node is a symbol matching `vname`.
def xa_o2_is_var_p(expr, vname):
    return (symbolp(expr) and al_equal(str(expr), vname))

# Recognizes a 3-argument `(slice s i j)` call and returns its argument list for slice deforestation analysis.
def xa_o2_slice_call_p(expr):
    if (pairp(expr) is None):
        return None
    else:
        hd = head(expr)
        if (symbolp(hd) and al_equal(str(hd), "slice") and al_equal(xa_list_len(tail(expr)), 3)):
            return tail(expr)
        else:
            return None

# Verifies a slice operand is a number or an unmutated, non-global lexical variable safe to sink across code.
def xa_o2_simple_imm_p(x, slname, mset, globs, lex):
    if numberp(x):
        return True
    elif symbolp(x):
        nm = str(x)
        if (al_equal(nm, slname) or al_equal(nm, "t") or al_equal(nm, "nil")):
            return None
        else:
            return (
                al_bool((al_bool((xa_sb_has_p(nm, lex) is None)) is None)) and
                (
                    al_bool((xa_sb_has_p(nm, mset) is None)) and
                    al_bool((xa_sb_has_p(string_downcase(nm), globs) is None))
                )
            )
    else:
        return None

# Extracts the string name of a symbol operand (or nil for numeric immediates) for shadowing checks.
def xa_o2_imm_name(x):
    if symbolp(x):
        return str(x)
    else:
        return None

# Tests whether any of the slice's base string or index variables `(sn in jn)` has been shadowed in `shad`.
def xa_o2_any_shad_p(shad, sn, in_, jn):
    if (al_truthy(sn) and (not (xa_sb_has_p(sn, shad) is None))):
        return True
    elif (al_truthy(in_) and (not (xa_sb_has_p(in_, shad) is None))):
        return True
    else:
        return (al_bool((not (xa_sb_has_p(jn, shad) is None))) if al_truthy(jn) else None)

# Adds one newly bound variable name to both the immediate-shadow and op-shadow sets of slice escape analysis.
def xa_o2_sc_add_one(nm, shads):
    return cons(xa_avl_put(nm, True, head(shads)), xa_avl_put(nm, True, tail(shads)))

# Adds a list of bound variable symbols to both shadow sets of slice escape analysis.
def xa_o2_sc_add_list(syms, shads):
    return cons(xa_sym_set_add_list(syms, head(shads)), xa_sym_set_add_list(syms, tail(shads)))

# Verifies all elements of a binder list are bare symbols before slice escape traversal.
def xa_o2_sc_all_syms_p(xs):
    if (xs is None):
        return True
    elif symbolp(head(xs)):
        return xa_o2_sc_all_syms_p(tail(xs))
    else:
        return None

# Verifies every `let` binding pair is well-formed with a symbol binder during slice escape analysis.
def xa_o2_sc_let_bnds_ok_p(bnds):
    if (bnds is None):
        return True
    else:
        b = head(bnds)
        if (pairp(b) and pairp(tail(b)) and symbolp(xa_mac_bnd_var(b))):
            return xa_o2_sc_let_bnds_ok_p(tail(bnds))
        else:
            return None

# Sequentially combines two `(escape-count . must-check-mode)` results, rejecting if escaping uses exceed 1.
def xa_o2_sc_seq_comb(r1, r2):
    if ((r1 is None) or (r2 is None)):
        return None
    else:
        cnt = (head(r1) + head(r2))
        if (cnt > 1):
            return None
        else:
            m1 = tail(r1)
            return cons(cnt, (2 if al_equal(m1, 2) else (tail(r2) if al_equal(m1, 1) else 0)))

# Branch-joins two slice escape results taking max escape count and min must-check guarantee (`0`=may-skip,
# `1`=not-checked, `2`=must-check).
def xa_o2_sc_br_comb(r1, r2):
    if ((r1 is None) or (r2 is None)):
        return None
    else:
        c1 = head(r1)
        c2 = head(r2)
        m1 = tail(r1)
        m2 = tail(r2)
        return cons((c1 if (c1 > c2) else c2), (m1 if (m1 < m2) else m2))

# Evaluates a sequence of subexpressions in slice escape analysis, downgrading must-check mode on non-trap-free calls.
def xa_o2_sc_seq(xs, acc, shads, in_lam, is_call, is_tf, kstk, slname, sn, in_, jn):
    if (xs is None):
        res = (
            cons(
                head(acc),
                (2 if al_equal(tail(acc), 2) else (1 if (al_equal(tail(acc), 1) and al_truthy(is_tf)) else 0))
            )
            if al_truthy(is_call)
            else acc
        )
        return xa_o2_sc_cont(res, kstk, slname, sn, in_, jn)
    else:
        return xa_o2_sc_eval(head(xs), shads, in_lam, cons([0, acc, tail(xs), shads, in_lam, is_call, is_tf], kstk), slname, sn, in_, jn)

# Slice escape analysis dispatcher for `cond`, tracking default-clause presence to preserve must-check soundness.
def xa_o2_sc_cond(cls, shads, in_lam, kstk, slname, sn, in_, jn):
    if (cls is None):
        return xa_o2_sc_cont(cons(0, 1), kstk, slname, sn, in_, jn)
    else:
        cl0 = head(cls)
        if (pairp(cl0) is None):
            return None
        else:
            isdef = (xa_cond_is_default_p(head(cl0), xa_avl_get("t", tail(shads))) if (tail(cls) is None) else None)
            return xa_o2_sc_eval(head(cl0), shads, in_lam, cons([7, tail(cl0), tail(cls), isdef, shads, in_lam], kstk), slname, sn, in_, jn)

# Joins slice escape results across `case` arms, combining with `(0 . 1)` when no default arm guarantees coverage.
def xa_o2_sc_case_cls(cls, acc, hasdef, shads, in_lam, kstk, slname, sn, in_, jn):
    if (cls is None):
        res = (cons(0, 1) if (acc is None) else (acc if al_truthy(hasdef) else xa_o2_sc_br_comb(acc, cons(0, 1))))
        return xa_o2_sc_cont(res, kstk, slname, sn, in_, jn)
    else:
        cl0 = head(cls)
        if ((pairp(cl0) is None) or (pairp(tail(cl0)) is None)):
            return None
        else:
            nd = (hasdef if al_truthy(hasdef) else xa_case_is_def_head_p(head(cl0)))
            return xa_o2_sc_seq(tail(cl0), cons(0, 1), shads, in_lam, None, None, cons([10, acc, tail(cls), nd, shads, in_lam], kstk), slname, sn, in_, jn)

# Threads sequential binding shadowing and escape counts across `let*` bindings and body during slice analysis.
def xa_o2_sc_letstar(acc, bnds, body, shads, in_lam, kstk, slname, sn, in_, jn):
    if (bnds is None):
        return xa_o2_sc_seq(body, cons(0, 1), shads, in_lam, None, None, cons([4, acc], kstk), slname, sn, in_, jn)
    else:
        b0 = head(bnds)
        if ((pairp(b0) is None) or (pairp(tail(b0)) is None) or (symbolp(xa_mac_bnd_var(b0)) is None)):
            return None
        else:
            nshads = xa_o2_sc_add_one(str(xa_mac_bnd_var(b0)), shads)
            return xa_o2_sc_eval(nth(1, b0), shads, in_lam, cons([11, acc, tail(bnds), body, nshads, in_lam], kstk), slname, sn, in_, jn)

# Recognizes deforestable slice consumers (`slice-to-symbol`, `slice-to-string`, `sym`, `str`,
# `map-get`/`get` key, `slice-eq`).
def xa_o2_sc_consumer_p(hn, args, slname, imm_shad, op_shad):
    if ((not (xa_o2_shadowed_p(hn, op_shad) is None)) or (not (xa_sb_has_p(slname, imm_shad) is None))):
        return None
    else:
        argc = xa_list_len(args)
        if (al_equal(argc, 1) and
            (al_equal(hn, "slice-to-symbol") or
                al_equal(hn, "slice-to-string") or
                al_equal(hn, "sym") or
                al_equal(hn, "str"))):
            return xa_o2_is_var_p(head(args), slname)
        elif (al_equal(argc, 2) and (al_equal(hn, "map-get") or al_equal(hn, "get"))):
            return xa_o2_is_var_p(nth(1, args), slname)
        elif (al_equal(argc, 2) and al_equal(hn, "slice-eq")):
            return al_or(xa_o2_is_var_p(head(args), slname), lambda: xa_o2_is_var_p(nth(1, args), slname))
        else:
            return None

# Analyzes a deforestable slice consumer, ensuring `sn`/`in`/`jn` are unshadowed and marking guaranteed
# bounds-check (`mode=2`).
def xa_o2_sc_consumer(hn, args, shads, in_lam, kstk, slname, sn, in_, jn):
    imm_shad = head(shads)
    if (al_truthy(in_lam) or al_truthy(xa_o2_any_shad_p(imm_shad, sn, in_, jn))):
        return None
    elif (al_equal(hn, "slice-to-symbol") or
        al_equal(hn, "slice-to-string") or
        al_equal(hn, "sym") or
        al_equal(hn, "str")):
        return xa_o2_sc_cont(cons(0, 2), kstk, slname, sn, in_, jn)
    elif (al_equal(hn, "map-get") or al_equal(hn, "get")):
        return xa_o2_sc_eval(head(args), shads, in_lam, cons([12], kstk), slname, sn, in_, jn)
    elif al_truthy(xa_o2_is_var_p(head(args), slname)):
        return xa_o2_sc_eval(nth(1, args), shads, in_lam, cons([12], kstk), slname, sn, in_, jn)
    else:
        return xa_o2_sc_eval(head(args), shads, in_lam, cons([12], kstk), slname, sn, in_, jn)

# Explicit-stack slice escape analyzer determining whether a `(slice s i j)` binding can be deforested or
# sunk to <=1 escaping use.
def xa_o2_sc_eval(expr, shads, in_lam, kstk, slname, sn, in_, jn):
    imm_shad = head(shads)
    op_shad = tail(shads)
    if symbolp(expr):
        if (al_equal(str(expr), slname) and (xa_sb_has_p(slname, imm_shad) is None)):
            if (al_truthy(in_lam) or
                al_truthy(xa_o2_any_shad_p(imm_shad, sn, in_, jn)) or
                (not (xa_o2_shadowed_p("slice", op_shad) is None))):
                return None
            else:
                return xa_o2_sc_cont(cons(1, 2), kstk, slname, sn, in_, jn)
        else:
            return xa_o2_sc_cont(cons(0, 1), kstk, slname, sn, in_, jn)
    elif (pairp(expr) is None):
        return xa_o2_sc_cont(cons(0, 1), kstk, slname, sn, in_, jn)
    else:
        hd = head(expr)
        args = tail(expr)
        if (symbolp(hd) is None):
            return xa_o2_sc_seq(expr, cons(0, 1), shads, in_lam, True, None, kstk, slname, sn, in_, jn)
        else:
            hn = str(hd)
            if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
                return xa_o2_sc_cont(cons(0, 1), kstk, slname, sn, in_, jn)
            elif (al_equal(hn, slname) and (xa_sb_has_p(slname, imm_shad) is None)):
                return None
            elif al_truthy(xa_o2_sc_consumer_p(hn, args, slname, imm_shad, op_shad)):
                return xa_o2_sc_consumer(hn, args, shads, in_lam, kstk, slname, sn, in_, jn)
            else:
                return xa_o2_sc_form(hn, args, shads, in_lam, kstk, slname, sn, in_, jn)

# Special-form dispatcher for `-O2` slice escape analysis across branches, `let*`, `mv-let`, `lambda`, and calls.
def xa_o2_sc_form(hn, args, shads, in_lam, kstk, slname, sn, in_, jn):
    imm_shad = head(shads)
    op_shad = tail(shads)
    if al_equal(hn, "if"):
        argc = xa_list_len(args)
        if al_equal(argc, 2):
            return xa_o2_sc_eval(head(args), shads, in_lam, cons([1, nth(1, args), None, None, shads, in_lam], kstk), slname, sn, in_, jn)
        elif al_equal(argc, 3):
            return xa_o2_sc_eval(head(args), shads, in_lam, cons([1, nth(1, args), nth(2, args), True, shads, in_lam], kstk), slname, sn, in_, jn)
        else:
            return None
    elif al_equal(hn, "progn"):
        return xa_o2_sc_seq(args, cons(0, 1), shads, in_lam, None, None, kstk, slname, sn, in_, jn)
    elif (al_equal(hn, "and") or al_equal(hn, "or")):
        if (args is None):
            return xa_o2_sc_cont(cons(0, 1), kstk, slname, sn, in_, jn)
        elif (tail(args) is None):
            return xa_o2_sc_eval(head(args), shads, in_lam, kstk, slname, sn, in_, jn)
        else:
            return xa_o2_sc_eval(head(args), shads, in_lam, cons([6, cons(string_to_symbol(hn), tail(args)), shads, in_lam], kstk), slname, sn, in_, jn)
    elif al_equal(hn, "cond"):
        return xa_o2_sc_cond(args, shads, in_lam, kstk, slname, sn, in_, jn)
    elif al_equal(hn, "case"):
        if ((pairp(args) is None) or (pairp(tail(args)) is None)):
            return None
        else:
            return xa_o2_sc_eval(head(args), shads, in_lam, cons([9, tail(args), shads, in_lam], kstk), slname, sn, in_, jn)
    elif al_equal(hn, "let"):
        if ((pairp(args) is None) or
            (pairp(tail(args)) is None) or
            (xa_o2_sc_let_bnds_ok_p(head(args)) is None)):
            return None
        else:
            bnds = head(args)
            nshads = xa_o2_sc_add_list(xa_cap_let_names(bnds, None), shads)
            return xa_o2_sc_seq(xa_o2_collect_rhss(bnds, None), cons(0, 1), shads, in_lam, None, None, cons([5, tail(args), nshads, in_lam], kstk), slname, sn, in_, jn)
    elif al_equal(hn, "let*"):
        if ((pairp(args) is None) or (pairp(tail(args)) is None)):
            return None
        else:
            return xa_o2_sc_letstar(cons(0, 1), head(args), tail(args), shads, in_lam, kstk, slname, sn, in_, jn)
    elif al_equal(hn, "mv-let"):
        if ((pairp(args) is None) or
            (pairp(tail(args)) is None) or
            (pairp(tail(tail(args))) is None) or
            (xa_o2_sc_all_syms_p(head(args)) is None)):
            return None
        else:
            nshads = xa_o2_sc_add_list(head(args), shads)
            return xa_o2_sc_eval(nth(1, args), shads, in_lam, cons([5, tail(tail(args)), nshads, in_lam], kstk), slname, sn, in_, jn)
    elif al_equal(hn, "lambda"):
        if ((pairp(args) is None) or (xa_o2_sc_all_syms_p(head(args)) is None)):
            return None
        else:
            nshads = xa_o2_sc_add_list(head(args), shads)
            return xa_o2_sc_seq(tail(args), cons(0, 1), nshads, True, None, None, cons([13], kstk), slname, sn, in_, jn)
    elif (al_equal(hn, "__xa_while") or al_equal(hn, "with-arena")):
        return None
    elif al_equal(hn, "__xa_uniq"):
        if pairp(tail(args)):
            return xa_o2_sc_eval(nth(1, args), shads, in_lam, kstk, slname, sn, in_, jn)
        else:
            return None
    elif (al_equal(hn, "catch-return") or al_equal(hn, "return-val")):
        if (pairp(args) is None):
            return None
        else:
            return xa_o2_sc_seq(tail(args), cons(0, 1), shads, True, None, None, cons([14], kstk), slname, sn, in_, jn)
    elif al_equal(hn, "__xa_setq"):
        if ((pairp(args) is None) or (symbolp(head(args)) is None) or (pairp(tail(args)) is None)):
            return None
        elif (al_equal(str(head(args)), slname) and (xa_sb_has_p(slname, imm_shad) is None)):
            return None
        else:
            return xa_o2_sc_seq(tail(args), cons(0, 1), shads, in_lam, True, None, kstk, slname, sn, in_, jn)
    elif al_equal(hn, "values"):
        return xa_o2_sc_seq(args, cons(0, 1), shads, in_lam, True, True, kstk, slname, sn, in_, jn)
    else:
        istf = (
            xa_o2_trapfree_op_p(hn, xa_list_len(args))
            if (xa_o2_shadowed_p(hn, op_shad) is None)
            else None
        )
        return xa_o2_sc_seq(args, cons(0, 1), shads, in_lam, True, istf, kstk, slname, sn, in_, jn)

# Continuation machine for `xa-o2-sc-eval` combining sequential and branch `(escape-count . must-check)` summaries.
def xa_o2_sc_cont(val, kstk, slname, sn, in_, jn):
    if (val is None):
        return None
    elif (kstk is None):
        return val
    else:
        fr = head(kstk)
        rem = tail(kstk)
        kind = head(fr)
        if al_equal(kind, 0):
            nacc = xa_o2_sc_seq_comb(nth(1, fr), val)
            if (nacc is None):
                return None
            else:
                todo = nth(2, fr)
                if (todo is None):
                    res = (
                        cons(
                            head(nacc),
                            (2 if al_equal(tail(nacc), 2) else (1 if (al_equal(tail(nacc), 1) and al_truthy(nth(6, fr))) else 0))
                        )
                        if al_truthy(nth(5, fr))
                        else nacc
                    )
                    return xa_o2_sc_cont(res, rem, slname, sn, in_, jn)
                else:
                    return xa_o2_sc_eval(head(todo), nth(3, fr), nth(4, fr), cons([0, nacc, tail(todo), nth(3, fr), nth(4, fr), nth(5, fr), nth(6, fr)], rem), slname, sn, in_, jn)
        elif al_equal(kind, 1):
            if (nth(3, fr) is None):
                return xa_o2_sc_eval(nth(1, fr), nth(4, fr), nth(5, fr), cons([15, val], rem), slname, sn, in_, jn)
            else:
                return xa_o2_sc_eval(nth(1, fr), nth(4, fr), nth(5, fr), cons([2, val, nth(2, fr), nth(4, fr), nth(5, fr)], rem), slname, sn, in_, jn)
        elif al_equal(kind, 2):
            return xa_o2_sc_eval(nth(2, fr), nth(3, fr), nth(4, fr), cons([3, nth(1, fr), val], rem), slname, sn, in_, jn)
        elif al_equal(kind, 3):
            return xa_o2_sc_cont(xa_o2_sc_seq_comb(nth(1, fr), xa_o2_sc_br_comb(nth(2, fr), val)), rem, slname, sn, in_, jn)
        elif al_equal(kind, 4):
            return xa_o2_sc_cont(xa_o2_sc_seq_comb(nth(1, fr), val), rem, slname, sn, in_, jn)
        elif al_equal(kind, 5):
            return xa_o2_sc_seq(nth(1, fr), cons(0, 1), nth(2, fr), nth(3, fr), None, None, cons([4, val], rem), slname, sn, in_, jn)
        elif al_equal(kind, 6):
            return xa_o2_sc_eval(nth(1, fr), nth(2, fr), nth(3, fr), cons([15, val], rem), slname, sn, in_, jn)
        elif al_equal(kind, 7):
            if al_truthy(nth(3, fr)):
                return xa_o2_sc_seq(nth(1, fr), cons(0, 1), nth(4, fr), nth(5, fr), None, None, cons([4, val], rem), slname, sn, in_, jn)
            else:
                return xa_o2_sc_seq(nth(1, fr), cons(0, 1), nth(4, fr), nth(5, fr), None, None, cons([8, val, nth(2, fr), nth(4, fr), nth(5, fr)], rem), slname, sn, in_, jn)
        elif al_equal(kind, 8):
            return xa_o2_sc_cond(nth(2, fr), nth(3, fr), nth(4, fr), cons([3, nth(1, fr), val], rem), slname, sn, in_, jn)
        elif al_equal(kind, 9):
            return xa_o2_sc_case_cls(nth(1, fr), None, None, nth(2, fr), nth(3, fr), cons([4, val], rem), slname, sn, in_, jn)
        elif al_equal(kind, 10):
            nacc = (val if (nth(1, fr) is None) else xa_o2_sc_br_comb(nth(1, fr), val))
            if (nacc is None):
                return None
            else:
                return xa_o2_sc_case_cls(nth(2, fr), nacc, nth(3, fr), nth(4, fr), nth(5, fr), rem, slname, sn, in_, jn)
        elif al_equal(kind, 11):
            nacc = xa_o2_sc_seq_comb(nth(1, fr), val)
            if (nacc is None):
                return None
            else:
                return xa_o2_sc_letstar(nacc, nth(2, fr), nth(3, fr), nth(4, fr), nth(5, fr), rem, slname, sn, in_, jn)
        elif al_equal(kind, 12):
            return xa_o2_sc_cont(xa_o2_sc_seq_comb(val, cons(0, 2)), rem, slname, sn, in_, jn)
        elif al_equal(kind, 13):
            return xa_o2_sc_cont(cons(head(val), 1), rem, slname, sn, in_, jn)
        elif al_equal(kind, 14):
            return xa_o2_sc_cont(cons(head(val), 0), rem, slname, sn, in_, jn)
        else:
            return xa_o2_sc_cont(xa_o2_sc_seq_comb(nth(1, fr), xa_o2_sc_br_comb(val, cons(0, 1))), rem, slname, sn, in_, jn)

# Explicit-stack list rewriter used during `-O2` slice deforestation and slice sinking.
def xa_o2_srw_list(xs, shads, kstk, slname, s, i, j):
    if (xs is None):
        return xa_o2_srw_cont(None, kstk, slname, s, i, j)
    else:
        return xa_o2_srw_eval(head(xs), shads, cons([0, None, tail(xs), shads], kstk), slname, s, i, j)

# Explicit-stack rewriter substituting slice consumers across `case` clause bodies.
def xa_o2_srw_clauses(cls, shads, kstk, slname, s, i, j):
    if (cls is None):
        return xa_o2_srw_cont(None, kstk, slname, s, i, j)
    else:
        cl0 = head(cls)
        return xa_o2_srw_list(tail(cl0), shads, cons([4, None, tail(cls), head(cl0), shads], kstk), slname, s, i, j)

# Explicit-stack slice rewriter for `let*` threading sequential shadowing across bindings and body.
def xa_o2_srw_letstar(bnds, body, shads, kstk, slname, s, i, j):
    if (bnds is None):
        return xa_o2_srw_list(body, shads, cons([1, [sym("let*"), None]], kstk), slname, s, i, j)
    else:
        b0 = head(bnds)
        return xa_o2_srw_eval(nth(1, b0), shads, cons([2, sym("let*"), None, tail(bnds), body, head(b0), shads, True], kstk), slname, s, i, j)

# Explicit-stack `-O2` slice rewriter replacing escaping refs with `(slice s i j)` and consumers with
# zero-alloc range ops.
def xa_o2_srw_eval(expr, shads, kstk, slname, s, i, j):
    imm_shad = head(shads)
    op_shad = tail(shads)
    if symbolp(expr):
        if (al_equal(str(expr), slname) and (xa_sb_has_p(slname, imm_shad) is None)):
            return xa_o2_srw_cont([sym("slice"), s, i, j], kstk, slname, s, i, j)
        else:
            return xa_o2_srw_cont(expr, kstk, slname, s, i, j)
    elif (pairp(expr) is None):
        return xa_o2_srw_cont(expr, kstk, slname, s, i, j)
    else:
        hd = head(expr)
        args = tail(expr)
        if (symbolp(hd) is None):
            return xa_o2_srw_list(expr, shads, kstk, slname, s, i, j)
        else:
            hn = str(hd)
            if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
                return xa_o2_srw_cont(expr, kstk, slname, s, i, j)
            elif al_truthy(xa_o2_sc_consumer_p(hn, args, slname, imm_shad, op_shad)):
                return xa_o2_srw_consumer(hn, args, shads, kstk, slname, s, i, j)
            else:
                return xa_o2_srw_form(hd, hn, args, shads, kstk, slname, s, i, j)

# Rewrites a deforestable slice consumer into `__xa_str_range_to_sym`, `__xa_str_range_to_str`,
# `__xa_map_get_str_range`, or `__xa_str_range_eq`.
def xa_o2_srw_consumer(hn, args, shads, kstk, slname, s, i, j):
    if (al_equal(hn, "slice-to-symbol") or al_equal(hn, "sym")):
        return xa_o2_srw_cont([sym("__xa_str_range_to_sym"), s, i, j], kstk, slname, s, i, j)
    elif (al_equal(hn, "slice-to-string") or al_equal(hn, "str")):
        return xa_o2_srw_cont([sym("__xa_str_range_to_str"), s, i, j], kstk, slname, s, i, j)
    elif (al_equal(hn, "map-get") or al_equal(hn, "get")):
        return xa_o2_srw_eval(head(args), shads, cons([6, s, i, j], kstk), slname, s, i, j)
    elif al_truthy(xa_o2_is_var_p(head(args), slname)):
        return xa_o2_srw_eval(nth(1, args), shads, cons([7, s, i, j], kstk), slname, s, i, j)
    else:
        return xa_o2_srw_eval(head(args), shads, cons([7, s, i, j], kstk), slname, s, i, j)

# Special-form dispatcher for `-O2` slice sinking/deforestation preserving lexical shadowing across `let*`,
# `mv-let`, and `lambda`.
def xa_o2_srw_form(hd, hn, args, shads, kstk, slname, s, i, j):
    if al_equal(hn, "let"):
        bnds = head(args)
        if (bnds is None):
            return xa_o2_srw_list(tail(args), shads, cons([1, [hd, None]], kstk), slname, s, i, j)
        else:
            b0 = head(bnds)
            return xa_o2_srw_eval(nth(1, b0), shads, cons([2, hd, None, tail(bnds), tail(args), head(b0), shads, None], kstk), slname, s, i, j)
    elif al_equal(hn, "let*"):
        return xa_o2_srw_letstar(head(args), tail(args), shads, kstk, slname, s, i, j)
    elif al_equal(hn, "cond"):
        if (args is None):
            return xa_o2_srw_cont([hd], kstk, slname, s, i, j)
        else:
            return xa_o2_srw_list(head(args), shads, cons([3, None, tail(args), shads], cons([1, [hd]], kstk)), slname, s, i, j)
    elif al_equal(hn, "case"):
        return xa_o2_srw_eval(head(args), shads, cons([5, hd, tail(args), shads], kstk), slname, s, i, j)
    elif al_equal(hn, "mv-let"):
        vars = head(args)
        nshads = xa_o2_sc_add_list(vars, shads)
        return xa_o2_srw_eval(nth(1, args), shads, cons([8, vars, tail(tail(args)), nshads], kstk), slname, s, i, j)
    elif al_equal(hn, "lambda"):
        nshads = xa_o2_sc_add_list(head(args), shads)
        return xa_o2_srw_list(tail(args), nshads, cons([1, [hd, head(args)]], kstk), slname, s, i, j)
    elif (al_equal(hn, "__xa_setq") or al_equal(hn, "__xa_uniq")):
        return xa_o2_srw_list(tail(args), shads, cons([1, [hd, head(args)]], kstk), slname, s, i, j)
    else:
        return xa_o2_srw_list(args, shads, cons([1, [hd]], kstk), slname, s, i, j)

# Continuation handler for `xa-o2-srw-eval` rebuilding rewritten forms and range-specialized
# `map-get`/`slice-eq` calls.
def xa_o2_srw_cont(val, kstk, slname, s, i, j):
    if (kstk is None):
        return val
    else:
        fr = head(kstk)
        rem = tail(kstk)
        kind = head(fr)
        if al_equal(kind, 0):
            ndone = cons(val, nth(1, fr))
            todo = nth(2, fr)
            if (todo is None):
                return xa_o2_srw_cont(reverse(ndone), rem, slname, s, i, j)
            else:
                return xa_o2_srw_eval(head(todo), nth(3, fr), cons([0, ndone, tail(todo), nth(3, fr)], rem), slname, s, i, j)
        elif al_equal(kind, 1):
            return xa_o2_srw_cont(xa_append_fast(nth(1, fr), val), rem, slname, s, i, j)
        elif al_equal(kind, 2):
            hd = nth(1, fr)
            vsym = nth(5, fr)
            ndone = cons([vsym, val], nth(2, fr))
            btodo = nth(3, fr)
            body = nth(4, fr)
            cshads = nth(6, fr)
            isstar = nth(7, fr)
            bname = str(xa_mac_bnd_var([vsym, None]))
            nshads = (xa_o2_sc_add_one(bname, cshads) if al_truthy(isstar) else cshads)
            if (btodo is None):
                rbnds = reverse(ndone)
                fshads = (nshads if al_truthy(isstar) else xa_o2_sc_add_list(xa_cap_let_names(rbnds, None), cshads))
                return xa_o2_srw_list(body, fshads, cons([1, [hd, rbnds]], rem), slname, s, i, j)
            else:
                bn = head(btodo)
                return xa_o2_srw_eval(nth(1, bn), nshads, cons([2, hd, ndone, tail(btodo), body, head(bn), nshads, isstar], rem), slname, s, i, j)
        elif al_equal(kind, 3):
            ndone = cons(val, nth(1, fr))
            todo = nth(2, fr)
            if (todo is None):
                return xa_o2_srw_cont(reverse(ndone), rem, slname, s, i, j)
            else:
                return xa_o2_srw_list(head(todo), nth(3, fr), cons([3, ndone, tail(todo), nth(3, fr)], rem), slname, s, i, j)
        elif al_equal(kind, 4):
            ncl = cons(nth(3, fr), val)
            ndone = cons(ncl, nth(1, fr))
            todo = nth(2, fr)
            if (todo is None):
                return xa_o2_srw_cont(reverse(ndone), rem, slname, s, i, j)
            else:
                nxt = head(todo)
                return xa_o2_srw_list(tail(nxt), nth(4, fr), cons([4, ndone, tail(todo), head(nxt), nth(4, fr)], rem), slname, s, i, j)
        elif al_equal(kind, 5):
            return xa_o2_srw_clauses(nth(2, fr), nth(3, fr), cons([1, [nth(1, fr), val]], rem), slname, s, i, j)
        elif al_equal(kind, 6):
            return xa_o2_srw_cont([sym("__xa_map_get_str_range"), val, nth(1, fr), nth(2, fr), nth(3, fr)], rem, slname, s, i, j)
        elif al_equal(kind, 7):
            return xa_o2_srw_cont([sym("__xa_str_range_eq"), nth(1, fr), nth(2, fr), nth(3, fr), val], rem, slname, s, i, j)
        else:
            return xa_o2_srw_list(nth(2, fr), nth(3, fr), cons([1, [sym("mv-let"), nth(1, fr), val]], rem), slname, s, i, j)

# Tests whether an AST expression is statically falsy (`nil` or `'nil`).
def xa_o2_is_false_lit_p(x):
    if (x is None):
        return True
    else:
        return (
            pairp(x) and
            (symbolp(head(x)) and (al_equal(str(head(x)), "quote") and al_bool((nth(1, x) is None))))
        )

# Recognizes syntactically pure atomic expressions (literals, symbols, `quote`, and `__xa_vec_lit`).
def xa_o2_pure_atom_p(e):
    return (
        al_bool((e is None)) or
        (
            numberp(e) or
            (
                stringp(e) or
                (
                    symbolp(e) or
                    (
                        pairp(e) and
                        (
                            symbolp(head(e)) and
                            (al_equal(str(head(e)), "quote") or al_equal(str(head(e)), "__xa_vec_lit"))
                        )
                    )
                )
            )
        )
    )

# Verifies an atomic expression is pure and (if a symbol) lexically bound or `t`, avoiding unbound-variable traps.
def xa_o2_pure_atom_lex_p(e, lex):
    if symbolp(e):
        nm = str(e)
        return (al_equal(nm, "t") or al_bool((not (xa_sb_has_p(nm, lex) is None))))
    else:
        return xa_o2_pure_atom_p(e)

# Checks that every element in an argument list satisfies `xa-o2-pure-atom-lex-p`.
def xa_o2_all_pure_lex_p(xs, lex):
    if (xs is None):
        return True
    elif al_truthy(xa_o2_pure_atom_lex_p(head(xs), lex)):
        return xa_o2_all_pure_lex_p(tail(xs), lex)
    else:
        return None

# Tests whether an AST literal is an integer fitting in Alien's 61-bit tagged fixnum range.
def xa_o2_fixnum_lit_p(x):
    return (xa_fixnum_fits(x) if numberp(x) else None)

# Extracts the inner operand of an unshadowed 1-arg `(not x)` or `(null x)` call for `if` branch inversion.
def xa_o2_not_call_arg(c, shad):
    if (pairp(c) and symbolp(head(c)) and pairp(tail(c)) and (tail(tail(c)) is None)):
        hn = str(head(c))
        if ((al_equal(hn, "not") or al_equal(hn, "null")) and (xa_o2_shadowed_p(hn, shad) is None)):
            return tail(c)
        else:
            return None
    else:
        return None

# Tests whether an AST expression is statically truthy (unshadowed `t`, number, string, vector lit, or non-nil quote).
def xa_o2_is_true_lit_p(x, shad):
    if (((xa_sb_has_p("t", shad) is None) and al_eq(x, True)) or numberp(x) or stringp(x)):
        return True
    else:
        return (
            pairp(x) and
            (
                symbolp(head(x)) and
                (
                    al_equal(str(head(x)), "__xa_vec_lit") or
                    (al_equal(str(head(x)), "quote") and al_bool((not (nth(1, x) is None))))
                )
            )
        )

# Bottom-up `-O2` `if` simplifier folding constant conditions and eliminating `(not ...)`/`(null ...)` by
# swapping branches.
def xa_o2_simplify_if(hd, args, argc, shad):
    if al_equal(argc, 2):
        tst = head(args)
        thn = nth(1, args)
        if al_truthy(xa_o2_is_true_lit_p(tst, shad)):
            return thn
        elif al_truthy(xa_o2_is_false_lit_p(tst)):
            return None
        else:
            na = xa_o2_not_call_arg(tst, shad)
            if (na is None):
                return cons(hd, args)
            else:
                x = head(na)
                if al_truthy(xa_o2_is_true_lit_p(x, shad)):
                    return None
                elif al_truthy(xa_o2_is_false_lit_p(x)):
                    return thn
                else:
                    return [sym("if"), x, None, thn]
    elif al_equal(argc, 3):
        tst = head(args)
        thn = nth(1, args)
        els = nth(2, args)
        if al_truthy(xa_o2_is_true_lit_p(tst, shad)):
            return thn
        elif al_truthy(xa_o2_is_false_lit_p(tst)):
            return els
        else:
            na = xa_o2_not_call_arg(tst, shad)
            if (na is None):
                return cons(hd, args)
            else:
                x = head(na)
                if al_truthy(xa_o2_is_true_lit_p(x, shad)):
                    return els
                elif al_truthy(xa_o2_is_false_lit_p(x)):
                    return thn
                else:
                    return [sym("if"), x, els, thn]
    else:
        return cons(hd, args)

# Bottom-up `-O2` constant folder for 2-arg `fx*` arithmetic, comparisons, bitwise ops, and overflow-checked shifts.
def xa_o2_simplify_fx2(hd, hn, a, b, shad):
    if (al_equal(hn, "fx+") or al_equal(hn, "fx-") or al_equal(hn, "fx*")):
        if (al_truthy(xa_o2_fixnum_lit_p(a)) and al_truthy(xa_o2_fixnum_lit_p(b))):
            r = ((a + b) if al_equal(hn, "fx+") else ((a - b) if al_equal(hn, "fx-") else (a * b)))
            if al_truthy(xa_fixnum_fits(r)):
                return r
            else:
                return [hd, a, b]
        else:
            return [hd, a, b]
    elif (al_equal(hn, "fx<") or
        al_equal(hn, "fx>") or
        al_equal(hn, "fx<=") or
        al_equal(hn, "fx>=") or
        al_equal(hn, "fx=")):
        if (al_truthy(xa_o2_fixnum_lit_p(a)) and al_truthy(xa_o2_fixnum_lit_p(b))):
            if al_equal(hn, "fx<"):
                if (a < b):
                    return [sym("quote"), True]
                else:
                    return None
            elif al_equal(hn, "fx>"):
                if (a > b):
                    return [sym("quote"), True]
                else:
                    return None
            elif al_equal(hn, "fx<="):
                if (a <= b):
                    return [sym("quote"), True]
                else:
                    return None
            elif al_equal(hn, "fx>="):
                if (a >= b):
                    return [sym("quote"), True]
                else:
                    return None
            elif al_num_eq(a, b):
                return [sym("quote"), True]
            else:
                return None
        else:
            return [hd, a, b]
    elif (al_equal(hn, "fxand") or al_equal(hn, "fxor") or al_equal(hn, "fxxor")):
        if (al_truthy(xa_o2_fixnum_lit_p(a)) and al_truthy(xa_o2_fixnum_lit_p(b))):
            r = ((a & b) if al_equal(hn, "fxand") else ((a | b) if al_equal(hn, "fxor") else (a ^ b)))
            if al_truthy(xa_fixnum_fits(r)):
                return r
            else:
                return [hd, a, b]
        else:
            return [hd, a, b]
    elif (al_equal(hn, "fxshl") or al_equal(hn, "fxshr")):
        if (al_truthy(xa_o2_fixnum_lit_p(a)) and
            al_truthy(xa_o2_fixnum_lit_p(b)) and
            (b >= 0) and
            (b <= 60)):
            if al_equal(hn, "fxshl"):
                r = al_wrap((a << (b & 63)))
                if (al_truthy(xa_fixnum_fits(r)) and al_equal((r >> (b & 63)), a)):
                    return r
                else:
                    return [hd, a, b]
            else:
                r = (a >> (b & 63))
                if al_truthy(xa_fixnum_fits(r)):
                    return r
                else:
                    return [hd, a, b]
        else:
            return [hd, a, b]
    else:
        return [hd, a, b]

# Bottom-up `-O2` scalar replacement (SRA): folds `car`/`cdr` of `cons`, `vec-ref`/`at`/raw-ref of
# constructors, and `vec-len`/`len` when discarded args are pure.
def xa_o2_simplify_sra(hd, hn, args, argc, shad):
    if (al_equal(argc, 1) and (al_equal(hn, "car") or al_equal(hn, "cdr"))):
        inner = head(args)
        if (pairp(inner) and
            symbolp(head(inner)) and
            (xa_o2_shadowed_p(str(head(inner)), shad) is None) and
            al_equal(str(head(inner)), "cons") and
            al_equal(xa_list_len(tail(inner)), 2)):
            a = nth(1, inner)
            b = nth(2, inner)
            if al_equal(hn, "car"):
                if al_truthy(xa_o2_pure_atom_lex_p(b, shad)):
                    return a
                else:
                    return cons(hd, args)
            elif al_truthy(xa_o2_pure_atom_lex_p(a, shad)):
                return b
            else:
                return cons(hd, args)
        else:
            return cons(hd, args)
    elif (al_equal(argc, 2) and
        (al_equal(hn, "vec-ref") or
            al_equal(hn, "at") or
            al_equal(hn, "__xa_raw_f64_ref") or
            al_equal(hn, "__xa_raw_i64_ref"))):
        varg = head(args)
        idx = nth(1, args)
        if (pairp(varg) and
            symbolp(head(varg)) and
            (xa_o2_shadowed_p(str(head(varg)), shad) is None) and
            al_truthy((al_equal(str(head(varg)), "__xa_raw_f64_struct") if al_equal(hn, "__xa_raw_f64_ref") else (al_equal(str(head(varg)), "__xa_raw_i64_struct") if al_equal(hn, "__xa_raw_i64_ref") else al_equal(str(head(varg)), "vec"))))):
            vargs = tail(varg)
            minidx = (1 if (al_equal(hn, "__xa_raw_f64_ref") or al_equal(hn, "__xa_raw_i64_ref")) else 0)
            if (numberp(idx) and
                (idx >= minidx) and
                (idx < xa_list_len(vargs)) and
                al_truthy(xa_o2_all_pure_lex_p(vargs, shad))):
                return nth(idx, vargs)
            else:
                return cons(hd, args)
        else:
            return cons(hd, args)
    elif (al_equal(argc, 1) and (al_equal(hn, "vec-len") or al_equal(hn, "len"))):
        varg = head(args)
        if (pairp(varg) and
            symbolp(head(varg)) and
            (xa_o2_shadowed_p(str(head(varg)), shad) is None) and
            (al_equal(str(head(varg)), "vec") or
                al_equal(str(head(varg)), "__xa_raw_f64_struct") or
                al_equal(str(head(varg)), "__xa_raw_i64_struct"))):
            vargs = tail(varg)
            if al_truthy(xa_o2_all_pure_lex_p(vargs, shad)):
                return xa_list_len(vargs)
            else:
                return cons(hd, args)
        else:
            return cons(hd, args)
    else:
        return cons(hd, args)

# Recognizes compile-time constant atomic expressions (nil, numbers, strings, `quote`, `__xa_vec_lit`).
def xa_o2_const_atom_p(e):
    return (
        al_bool((e is None)) or
        (
            numberp(e) or
            (
                stringp(e) or
                (
                    pairp(e) and
                    (
                        symbolp(head(e)) and
                        (al_equal(str(head(e)), "quote") or al_equal(str(head(e)), "__xa_vec_lit"))
                    )
                )
            )
        )
    )

# Checks whether a builtin/special name is shadowed either lexically (`hn`) or flow-insensitively (`" b:<hn>"`).
def xa_o2_shadowed_p(hn, shad):
    return (
        al_bool((not (xa_sb_has_p(hn, shad) is None))) or
        al_bool((not (xa_sb_has_p((" b:" + hn), shad) is None)))
    )

# Builtin-name shadowing, flow-insensitive per function: every parameter / let / let* / mv-let / lambda binder
# named like a builtin and every user function named like a builtin is recorded under " b:<name>", so no
# -O2 rewrite or analysis keyed on a builtin name fires where a local or user definition wins (Lisp-1).
# Marks a builtin name under `" b:<name>"` in the flow-insensitive shadow set if it matches an entry in
# `xa-builtin-info`.
def xa_o2_bshad_put(nm, acc):
    if (xa_builtin_info(nm) is None):
        return acc
    else:
        return xa_avl_put((" b:" + nm), True, acc)

# Records any parameter or binder names that shadow builtins into the `" b:"` shadow set.
def xa_o2_bshad_names(nms, acc):
    if (nms is None):
        return acc
    else:
        p = head(nms)
        return xa_o2_bshad_names(tail(nms), xa_o2_bshad_put(str((head(p) if pairp(p) else p)), acc))

# Records any `let`/`let*` binding variable names that shadow builtins into the `" b:"` shadow set.
def xa_o2_bshad_bnds(bnds, acc):
    if (bnds is None):
        return acc
    else:
        return xa_o2_bshad_bnds(tail(bnds), xa_o2_bshad_put(str(xa_mac_bnd_var(head(bnds))), acc))

# Records all top-level user function names that shadow builtins into the `" b:"` shadow set.
def xa_o2_bshad_fns(fnames, acc):
    if (fnames is None):
        return acc
    else:
        return xa_o2_bshad_fns(tail(fnames), xa_o2_bshad_put(str(head(fnames)), acc))

# Explicit-stack scan collecting every local binder in a function body that shadows a builtin name (Lisp-1 hygiene).
def xa_o2_bshad_loop(stk, acc):
    if (stk is None):
        return acc
    else:
        expr = head(stk)
        rem = tail(stk)
        if (pairp(expr) is None):
            return xa_o2_bshad_loop(rem, acc)
        else:
            hd = head(expr)
            args = tail(expr)
            if (symbolp(hd) is None):
                return xa_o2_bshad_loop(xa_rev_prepend(expr, rem), acc)
            else:
                hn = str(hd)
                if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
                    return xa_o2_bshad_loop(rem, acc)
                elif (al_equal(hn, "let") or al_equal(hn, "let*")):
                    return xa_o2_bshad_loop(xa_rev_prepend(tail(args), xa_push_mc_rhss(head(args), rem)), xa_o2_bshad_bnds(head(args), acc))
                elif al_equal(hn, "mv-let"):
                    return xa_o2_bshad_loop(cons(nth(1, args), xa_rev_prepend(tail(tail(args)), rem)), xa_o2_bshad_names(head(args), acc))
                elif al_equal(hn, "lambda"):
                    return xa_o2_bshad_loop(xa_rev_prepend(tail(args), rem), xa_o2_bshad_names(head(args), acc))
                elif al_equal(hn, "cond"):
                    return xa_o2_bshad_loop(xa_leaf_cond_push(args, rem), acc)
                elif al_equal(hn, "case"):
                    return xa_o2_bshad_loop(cons(head(args), xa_ref_scan_push_case(tail(args), rem)), acc)
                else:
                    return xa_o2_bshad_loop(xa_rev_prepend(args, rem), acc)

# Matches a 3-arg `(slice s i j)` subexpression only when neither the consumer op nor `slice` is shadowed.
def xa_o2_slice_call_sh(expr, hn, shad):
    if (al_truthy(xa_o2_shadowed_p(hn, shad)) or al_truthy(xa_o2_shadowed_p("slice", shad))):
        return None
    else:
        return xa_o2_slice_call_p(expr)

# Fuses immediate `(consumer (slice s i j))` calls directly into zero-allocation `__xa_str_range_*` /
# `__xa_map_get_str_range` ops.
def xa_o2_simplify_slice_call(hd, hn, args, argc, shad):
    if (al_equal(argc, 1) and (al_equal(hn, "slice-to-symbol") or al_equal(hn, "sym"))):
        sl = xa_o2_slice_call_sh(head(args), hn, shad)
        if (sl is None):
            return cons(hd, args)
        else:
            return cons(sym("__xa_str_range_to_sym"), sl)
    elif (al_equal(argc, 1) and (al_equal(hn, "slice-to-string") or al_equal(hn, "str"))):
        sl = xa_o2_slice_call_sh(head(args), hn, shad)
        if (sl is None):
            return cons(hd, args)
        else:
            return cons(sym("__xa_str_range_to_str"), sl)
    elif (al_equal(argc, 2) and (al_equal(hn, "map-get") or al_equal(hn, "get"))):
        sl = xa_o2_slice_call_sh(nth(1, args), hn, shad)
        if (sl is None):
            return cons(hd, args)
        else:
            return cons(sym("__xa_map_get_str_range"), cons(head(args), sl))
    elif (al_equal(argc, 2) and al_equal(hn, "slice-eq")):
        sl1 = xa_o2_slice_call_sh(head(args), hn, shad)
        if ((al_bool((sl1 is None)) is None) and al_truthy(xa_o2_trapfree_pure_p(nth(1, args), shad))):
            return xa_append_fast(cons(sym("__xa_str_range_eq"), sl1), [nth(1, args)])
        else:
            sl2 = xa_o2_slice_call_sh(nth(1, args), hn, shad)
            if ((al_bool((sl2 is None)) is None) and al_truthy(xa_o2_const_atom_p(head(args)))):
                return xa_append_fast(cons(sym("__xa_str_range_eq"), sl2), [head(args)])
            else:
                return cons(hd, args)
    else:
        return cons(hd, args)

# Extracts the quoted symbol from a 1-arg `(quote sym)` expression, or nil otherwise.
def xa_o2_eq_sym_q(e):
    if (pairp(e) and
        symbolp(head(e)) and
        al_equal(str(head(e)), "quote") and
        pairp(tail(e)) and
        (tail(tail(e)) is None) and
        symbolp(nth(1, e))):
        return nth(1, e)
    else:
        return None

# Normalizes an `eq`-comparable constant (`nil`, unshadowed `t`, fixnum, or quoted nil/symbol/fixnum) into
# a tagged key.
def xa_o2_const_eq_key(e, shad):
    if (e is None):
        return cons(None, 0)
    elif (al_eq(e, True) and (xa_sb_has_p("t", shad) is None)):
        return cons(sym("sym"), "t")
    elif (numberp(e) and al_truthy(xa_fixnum_fits(e))):
        return cons(sym("fix"), e)
    elif (pairp(e) and
        symbolp(head(e)) and
        al_equal(str(head(e)), "quote") and
        pairp(tail(e)) and
        (tail(tail(e)) is None)):
        qv = nth(1, e)
        if (qv is None):
            return cons(None, 0)
        elif symbolp(qv):
            return cons(sym("sym"), string_downcase(str(qv)))
        elif (numberp(qv) and al_truthy(xa_fixnum_fits(qv))):
            return cons(sym("fix"), qv)
        else:
            return None
    else:
        return None

# Constant-folds `(eq k1 k2)` when both operands normalize to constant `eq` keys.
def xa_o2_simplify_eq(hd, args, argc, shad):
    if (not al_equal(argc, 2)):
        return cons(hd, args)
    else:
        k1 = xa_o2_const_eq_key(head(args), shad)
        if (k1 is None):
            return cons(hd, args)
        else:
            k2 = xa_o2_const_eq_key(nth(1, args), shad)
            if (k2 is None):
                return cons(hd, args)
            elif al_equal(k1, k2):
                return [sym("quote"), True]
            else:
                return None

# Simplifies `and` operands by dropping constant truthy prefixes and truncating at the first constant `nil`.
def xa_o2_simplify_and_loop(xs, acc, shad):
    if (xs is None):
        return [sym("quote"), True]
    else:
        x = head(xs)
        if (tail(xs) is None):
            if (acc is None):
                return x
            else:
                return cons(sym("and"), reverse(cons(x, acc)))
        elif al_truthy(xa_o2_is_true_lit_p(x, shad)):
            return xa_o2_simplify_and_loop(tail(xs), acc, shad)
        elif al_truthy(xa_o2_is_false_lit_p(x)):
            if (acc is None):
                return None
            else:
                return cons(sym("and"), reverse(cons(None, acc)))
        else:
            return xa_o2_simplify_and_loop(tail(xs), cons(x, acc), shad)

# Bottom-up `-O2` short-circuit simplifier for `(and ...)`.
def xa_o2_simplify_and(args, shad):
    return xa_o2_simplify_and_loop(args, None, shad)

# Simplifies `or` operands by dropping constant `nil` prefixes and truncating at the first constant truthy literal.
def xa_o2_simplify_or_loop(xs, acc, shad):
    if (xs is None):
        return None
    else:
        x = head(xs)
        if (tail(xs) is None):
            if (acc is None):
                return x
            else:
                return cons(sym("or"), reverse(cons(x, acc)))
        elif al_truthy(xa_o2_is_false_lit_p(x)):
            return xa_o2_simplify_or_loop(tail(xs), acc, shad)
        elif al_truthy(xa_o2_is_true_lit_p(x, shad)):
            if (acc is None):
                return x
            else:
                return cons(sym("or"), reverse(cons(x, acc)))
        else:
            return xa_o2_simplify_or_loop(tail(xs), cons(x, acc), shad)

# Bottom-up `-O2` short-circuit simplifier for `(or ...)`.
def xa_o2_simplify_or(args, shad):
    return xa_o2_simplify_or_loop(args, None, shad)

# Encodes a `case` clause key datum (nil, fixnum, symbol) into the same tagged key space as `xa-o2-const-eq-key`.
def xa_o2_case_datum_key(d):
    if (d is None):
        return cons(None, 0)
    elif (numberp(d) and al_truthy(xa_fixnum_fits(d))):
        return cons(sym("fix"), d)
    elif symbolp(d):
        return cons(sym("sym"), string_downcase(str(d)))
    else:
        return None

# Checks whether a constant scrutinee key matches any datum in a `case` arm's key list (bailing on unanalyzable keys).
def xa_o2_case_datums_match(k, ds):
    if (ds is None):
        return cons(True, None)
    else:
        dk = xa_o2_case_datum_key(head(ds))
        if (dk is None):
            return None
        elif al_equal(k, dk):
            return cons(True, True)
        else:
            return xa_o2_case_datums_match(k, tail(ds))

# Resolves a constant `case` scrutinee against clauses in order to select the matching arm or `else`/`t` default.
def xa_o2_case_find_loop(k, cls):
    if (cls is None):
        return cons(True, [None])
    else:
        cl = head(cls)
        if ((pairp(cl) is None) or (pairp(tail(cl)) is None)):
            return None
        else:
            hd = head(cl)
            body = tail(cl)
            if (symbolp(hd) and (al_equal(str(hd), "else") or al_equal(str(hd), "t"))):
                return cons(True, body)
            else:
                ds = (None if (hd is None) else (hd if pairp(hd) else [hd]))
                mr = xa_o2_case_datums_match(k, ds)
                if (mr is None):
                    return None
                elif al_truthy(tail(mr)):
                    return cons(True, body)
                else:
                    return xa_o2_case_find_loop(k, tail(cls))

# Constant-folds `(case const-key ...)` into the selected clause body when `case` is unshadowed and keys
# are analyzable.
def xa_o2_simplify_case(hd, keye, cls, shad):
    if ((cls is None) or (not (xa_o2_shadowed_p("case", shad) is None))):
        return cons(hd, cons(keye, cls))
    else:
        k = xa_o2_const_eq_key(keye, shad)
        if (k is None):
            return cons(hd, cons(keye, cls))
        else:
            hit = xa_o2_case_find_loop(k, cls)
            if (hit is None):
                return cons(hd, cons(keye, cls))
            else:
                return xa_mac_mk_progn(tail(hit))

# Entry point for `-O2` bottom-up call simplification, bypassing non-special calls when the head is shadowed.
def xa_o2_simplify_call(hd, args, shad):
    hn = str(hd)
    if ((al_equal(hn, "if") is None) and
        (al_equal(hn, "and") is None) and
        (al_equal(hn, "or") is None) and
        al_truthy(xa_o2_shadowed_p(hn, shad))):
        return cons(hd, args)
    else:
        return xa_o2_simplify_call_core(hd, args, shad)

# Dispatches bottom-up `-O2` simplifications across `if`, `and`, `or`, `eq`, `fx*` folding, SRA, and slice fusion.
def xa_o2_simplify_call_core(hd, args, shad):
    hn = str(hd)
    argc = xa_list_len(args)
    if al_equal(hn, "if"):
        return xa_o2_simplify_if(hd, args, argc, shad)
    elif al_equal(hn, "and"):
        return xa_o2_simplify_and(args, shad)
    elif al_equal(hn, "or"):
        return xa_o2_simplify_or(args, shad)
    elif al_truthy(xa_avl_get(hn, shad)):
        return cons(hd, args)
    elif al_equal(hn, "eq"):
        return xa_o2_simplify_eq(hd, args, argc, shad)
    elif (al_equal(argc, 2) and
        (al_equal(hn, "fx+") or
            al_equal(hn, "fx-") or
            al_equal(hn, "fx*") or
            al_equal(hn, "fx<") or
            al_equal(hn, "fx>") or
            al_equal(hn, "fx<=") or
            al_equal(hn, "fx>=") or
            al_equal(hn, "fx=") or
            al_equal(hn, "fxand") or
            al_equal(hn, "fxor") or
            al_equal(hn, "fxxor") or
            al_equal(hn, "fxshl") or
            al_equal(hn, "fxshr"))):
        return xa_o2_simplify_fx2(hd, hn, head(args), nth(1, args), shad)
    elif (al_equal(hn, "car") or
        al_equal(hn, "cdr") or
        al_equal(hn, "vec-ref") or
        al_equal(hn, "at") or
        al_equal(hn, "vec-len") or
        al_equal(hn, "len") or
        al_equal(hn, "__xa_raw_f64_ref") or
        al_equal(hn, "__xa_raw_i64_ref")):
        return xa_o2_simplify_sra(hd, hn, args, argc, shad)
    else:
        return xa_o2_simplify_slice_call(hd, hn, args, argc, shad)

# Lowers `(mv-let (v1 ... vn) (values e1 ... en) body...)` with matching arity directly into a plain `let`.
def xa_o2_simplify_mvlet(vars, prod, body):
    if (pairp(prod) and symbolp(head(prod)) and al_equal(str(head(prod)), "values")):
        if al_equal(xa_list_len(vars), xa_list_len(tail(prod))):
            return cons(sym("let"), cons(xa_air_l_ap_binds(vars, tail(prod), None), body))
        else:
            return cons(sym("mv-let"), cons(vars, cons(prod, body)))
    else:
        return cons(sym("mv-let"), cons(vars, cons(prod, body)))

# Checks whether any sibling `let` binding other than index `idx` binds `nm` (guarding against
# duplicate-binder hazards).
def xa_o2_let_other_binds_p(bnds, idx, cur, nm):
    if (nm is None):
        return None
    elif (bnds is None):
        return None
    elif al_equal(cur, idx):
        return xa_o2_let_other_binds_p(tail(bnds), idx, (cur + 1), nm)
    elif al_equal(str(xa_mac_bnd_var(head(bnds))), nm):
        return True
    else:
        return xa_o2_let_other_binds_p(tail(bnds), idx, (cur + 1), nm)

# Builtins (`list`, `vec`, `cons`, `eq`, type predicates) guaranteed never to raise a runtime error
# regardless of operand values.
def xa_o2_trapfree_op_p(hn, argc):
    if al_truthy(xa_str_in(hn, "list", "vec")):
        return True
    elif al_equal(argc, 1):
        return xa_str_in(
            hn,
            "null",
            "not",
            "pairp",
            "symbolp",
            "stringp",
            "numberp",
            "vecp",
            "__xa_plain_vec_p",
            "mapp",
            "f64p",
            "slicep",
            "pidp",
            "futurep"
        )
    elif al_equal(argc, 3):
        return xa_str_in(hn, "__xa_raw_f64_struct_p", "__xa_raw_i64_struct_p")
    else:
        return (xa_str_in(hn, "cons", "eq") if al_equal(argc, 2) else None)

# Checks whether an expression is a trap-free pure atom or single-level trap-free builtin call over pure lexical atoms.
def xa_o2_trapfree_pure_p(expr, lex):
    if al_truthy(xa_o2_pure_atom_lex_p(expr, lex)):
        return True
    elif (pairp(expr) and symbolp(head(expr))):
        hn = str(head(expr))
        args = tail(expr)
        return (
            (
                xa_o2_all_pure_lex_p(args, lex)
                if al_truthy(xa_o2_trapfree_op_p(hn, xa_list_len(args)))
                else None
            )
            if (xa_o2_shadowed_p(hn, lex) is None)
            else None
        )
    else:
        return None

# Shared user-function purity check (fid > 0, non-nil body, untraced, cmask = 0, no fncaps, not !dyn).
def xa_o2_funs_pure_raw_p(fname, funs, fncaps, globs, tfn):
    if ((fname is None) or al_equal(al_len(fname), 0)):
        return None
    elif al_truthy(xa_trace_matches_p(tfn, fname)):
        return None
    else:
        frec = xa_sb_get_val(fname, funs)
        if (frec is None):
            return None
        elif ((head(frec) <= 0) or (nth(3, frec) is None)):
            return None
        else:
            chit = xa_sb_get(fname, fncaps)
            cspec = (None if ((chit is None) or (tail(chit) is None)) else tail(chit))
            dcaps = (None if (cspec is None) else head(cspec))
            if (not (dcaps is None)):
                return None
            else:
                xhit = (None if (globs is None) else xa_sb_get((" ?xf " + string_downcase(fname)), globs))
                if (xhit is None):
                    return True
                else:
                    return (numberp(tail(xhit)) and al_equal(tail(xhit), 0))

# Verifies an inferred argument type satisfies a callee parameter type without risking a runtime type trap.
def xa_o2_tf_typ_match_p(arg, atyp, pt, stypes):
    if ((pt is None) or al_equal(pt, 0) or al_equal(pt, "bool")):
        return True
    elif al_equal(atyp, pt):
        return True
    elif (al_equal(pt, "vec") and
        al_truthy(xa_typ_is_struct_p(atyp)) and
        (not (xa_typ_stypes_rec(atyp, stypes) is None))):
        return True
    else:
        return (al_equal(pt, "list") and (al_equal(atyp, "pair") or al_bool((arg is None))))

# Checks whether a type denotes a non-generic 1–6 field all-`i64` raw struct (whose fields can hold full
# 64-bit ints, not just 61-bit fixnums).
def xa_o2_raw_i64_struct_p(tp, stypes):
    if ((stringp(tp) is None) or (stypes is None) or al_truthy(xa_typ_stypes_generic_p(tp, stypes))):
        return None
    else:
        rec = xa_typ_stypes_rec(tp, stypes)
        if ((rec is None) or (head(rec) < 0)):
            return None
        else:
            nf = head(rec)
            return ((xa_typ_all_i64_fields_p(tail(rec)) if (nf <= 6) else None) if (nf >= 1) else None)

# Detects pre-`-O2` generated constructors/updaters of raw-i64 structs whose `i64` parameters may legitimately
# receive full 64-bit bigints.
def xa_o2_raw_i64_ctor_body_p(fname, body, typtbl):
    if ((typtbl is None) or al_equal(al_len(fname), 0)):
        return None
    else:
        ftypes = head(typtbl)
        stypes = head(tail(typtbl))
        fhit = xa_sb_get_val(fname, ftypes)
        rt = (0 if (fhit is None) else tail(fhit))
        return (
            xa_typ_stypes_has_ri64_ctor_p(fname, body, stypes)
            if (not (xa_o2_raw_i64_struct_p(rt, stypes) is None))
            else None
        )

# Seeds the strict-61-bit-fixnum environment (`sfenv`) from unmutated `i64` parameters (disabled for
# raw-i64 struct ctors).
def xa_o2_sfenv_init_params(params, ptypes, allowbig, mset, acc):
    if (params is None):
        return acc
    else:
        pn = str(head(params))
        pt = (0 if (ptypes is None) else head(ptypes))
        rpt = (None if (ptypes is None) else tail(ptypes))
        ok = (al_bool((allowbig is None)) and (al_bool((xa_sb_has_p(pn, mset) is None)) and al_equal(pt, 1)))
        return xa_o2_sfenv_init_params(tail(params), rpt, allowbig, mset, xa_avl_put(pn, (True if al_truthy(ok) else None), acc))

# Clears strict-fixnum knowledge for newly bound local variables (`mv-let`) in `sfenv`.
def xa_o2_sfenv_shadow(syms, sfenv):
    if ((syms is None) or (pairp(syms) is None)):
        return sfenv
    else:
        s = head(syms)
        nsf = (xa_avl_put(str(s), None, sfenv) if symbolp(s) else (xa_avl_put(s, None, sfenv) if stringp(s) else sfenv))
        return xa_o2_sfenv_shadow(tail(syms), nsf)

# Length builtins guaranteed to return a non-negative 61-bit fixnum whenever their argument has the
# matching container type.
def xa_o2_sf_len_op_p(hn):
    return xa_str_in(
        hn,
        "len",
        "string-length",
        "vec-len",
        "map-len",
        "slice-len",
        "i64-vec-len",
        "f64-vec-len",
        "f32-vec-len",
        "i32-vec-len",
        "u8-vec-len"
    )

# Fixnum arithmetic/bitwise ops whose outputs remain strict 61-bit fixnums when all operands are strict fixnums.
def xa_o2_sf_fx_op_p(hn, argc):
    if al_equal(hn, "fx-"):
        return (al_equal(argc, 1) or al_equal(argc, 2))
    else:
        return (
            xa_str_in(hn, "fx+", "fx*", "fxand", "fxor", "fxxor", "fxshl", "fxshr", "fxmulhi")
            if al_equal(argc, 2)
            else None
        )

# Small-integer element/char-code builtins whose results always fit in a 61-bit tagged fixnum.
def xa_o2_sf_small_int_bi_p(hn, argc):
    return (
        True
        if (al_equal(argc, 1) and al_equal(hn, "char-code"))
        else (
            al_or(
                xa_word_pure2_p(hn),
                lambda: xa_str_in(hn, "i32-vec-ref", "u8-vec-ref", "char-code-at", "byte")
            )
            if al_equal(argc, 2)
            else None
        )
    )

# Collects `cond` branch tails up to an unconditional default (`t`/`else`/`otherwise`) for strict-fixnum proof.
def xa_o2_sf_cond_exprs(cls, lex, funs, globs, acc):
    if (cls is None):
        return None
    else:
        cl = head(cls)
        if ((pairp(cl) is None) or (xa_asm_proper_list_p(cl) is None) or (pairp(tail(cl)) is None)):
            return None
        else:
            tst = head(cl)
            nacc = cons(xa_typ_last_expr(tail(cl)), acc)
            if (al_truthy(xa_cond_is_default_p(tst, xa_avl_get("t", lex))) or
                al_truthy(xa_o2_tf_cond_kw_p(tst, lex, funs, globs))):
                return reverse(nacc)
            else:
                return xa_o2_sf_cond_exprs(tail(cls), lex, funs, globs, nacc)

# Explicit-stack analyzer proving an expression is strictly a 61-bit fixnum (never a heap bigint), ensuring
# `fx*` ops cannot trap.
def xa_o2_sf_eval(expr, sfenv, lex, tenv, kstk, sfctx):
    if numberp(expr):
        return xa_o2_sf_cont(xa_fixnum_fits(expr), kstk, sfctx)
    elif ((expr is None) or stringp(expr) or al_eq(expr, True)):
        return xa_o2_sf_cont(None, kstk, sfctx)
    elif symbolp(expr):
        nm = str(expr)
        mset = nth(3, nth(1, sfctx))
        return xa_o2_sf_cont((xa_o2_bce_avl_true(nm, sfenv) if (xa_sb_has_p(nm, mset) is None) else None), kstk, sfctx)
    elif ((pairp(expr) is None) or (xa_asm_proper_list_p(expr) is None) or (symbolp(head(expr)) is None)):
        return xa_o2_sf_cont(None, kstk, sfctx)
    else:
        hn = str(head(expr))
        args = tail(expr)
        argc = xa_list_len(args)
        if al_equal(hn, "quote"):
            return xa_o2_sf_cont(((xa_fixnum_fits(head(args)) if numberp(head(args)) else None) if al_equal(argc, 1) else None), kstk, sfctx)
        elif (al_equal(hn, "progn") or al_equal(hn, "with-arena")):
            if (args is None):
                return xa_o2_sf_cont(None, kstk, sfctx)
            else:
                return xa_o2_sf_eval(xa_typ_last_expr(args), sfenv, lex, tenv, kstk, sfctx)
        elif al_equal(hn, "__xa_uniq"):
            if pairp(tail(args)):
                return xa_o2_sf_eval(nth(1, args), sfenv, lex, tenv, kstk, sfctx)
            else:
                return xa_o2_sf_cont(None, kstk, sfctx)
        elif al_equal(hn, "if"):
            if al_equal(argc, 3):
                return xa_o2_sf_eval(nth(1, args), sfenv, lex, tenv, cons([0, [nth(2, args)], sfenv, lex, tenv], kstk), sfctx)
            else:
                return xa_o2_sf_cont(None, kstk, sfctx)
        elif al_equal(hn, "cond"):
            tstate = nth(1, sfctx)
            es = xa_o2_sf_cond_exprs(args, lex, nth(5, tstate), nth(2, sfctx), None)
            if (es is None):
                return xa_o2_sf_cont(None, kstk, sfctx)
            else:
                return xa_o2_sf_eval(head(es), sfenv, lex, tenv, cons([0, tail(es), sfenv, lex, tenv], kstk), sfctx)
        elif al_equal(hn, "case"):
            if ((pairp(args) is None) or (pairp(tail(args)) is None)):
                return xa_o2_sf_cont(None, kstk, sfctx)
            else:
                es = xa_typ_case_exprs(tail(args), None, None)
                if (es is None):
                    return xa_o2_sf_cont(None, kstk, sfctx)
                else:
                    return xa_o2_sf_eval(head(es), sfenv, lex, tenv, cons([0, tail(es), sfenv, lex, tenv], kstk), sfctx)
        elif al_equal(hn, "let"):
            if ((pairp(args) is None) or
                (pairp(tail(args)) is None) or
                (xa_o2_sc_let_bnds_ok_p(head(args)) is None)):
                return xa_o2_sf_cont(None, kstk, sfctx)
            else:
                bnds = head(args)
                lastb = xa_typ_last_expr(tail(args))
                if (bnds is None):
                    return xa_o2_sf_eval(lastb, sfenv, lex, tenv, kstk, sfctx)
                else:
                    b0 = head(bnds)
                    v0 = str(xa_mac_bnd_var(b0))
                    rhs0 = nth(1, b0)
                    return xa_o2_sf_eval(rhs0, sfenv, lex, tenv, cons([1, v0, rhs0, tail(bnds), bnds, lastb, sfenv, lex, tenv, sfenv, lex, tenv], kstk), sfctx)
        elif al_equal(hn, "let*"):
            if ((pairp(args) is None) or
                (pairp(tail(args)) is None) or
                (xa_o2_sc_let_bnds_ok_p(head(args)) is None)):
                return xa_o2_sf_cont(None, kstk, sfctx)
            else:
                bnds = head(args)
                lastb = xa_typ_last_expr(tail(args))
                if (bnds is None):
                    return xa_o2_sf_eval(lastb, sfenv, lex, tenv, kstk, sfctx)
                else:
                    b0 = head(bnds)
                    v0 = str(xa_mac_bnd_var(b0))
                    rhs0 = nth(1, b0)
                    return xa_o2_sf_eval(rhs0, sfenv, lex, tenv, cons([2, v0, rhs0, tail(bnds), lastb, sfenv, lex, tenv], kstk), sfctx)
        elif al_equal(hn, "mv-let"):
            if ((pairp(args) is None) or
                (pairp(tail(args)) is None) or
                (pairp(tail(tail(args))) is None) or
                (xa_asm_proper_list_p(head(args)) is None) or
                (xa_o2_sc_all_syms_p(head(args)) is None)):
                return xa_o2_sf_cont(None, kstk, sfctx)
            else:
                vars = head(args)
                nsf = xa_o2_sfenv_shadow(vars, sfenv)
                nlex = xa_sym_set_add_list(vars, lex)
                ntenv = xa_typ_env_shadow(vars, tenv)
                return xa_o2_sf_eval(xa_typ_last_expr(tail(tail(args))), nsf, nlex, ntenv, kstk, sfctx)
        elif (al_equal(hn, "or") or
            (al_truthy(xa_o2_sf_fx_op_p(hn, argc)) and
                (xa_sb_has_p(hn, lex) is None) and
                (xa_sb_has_p(hn, nth(5, nth(1, sfctx))) is None))):
            if (args is None):
                return xa_o2_sf_cont(None, kstk, sfctx)
            else:
                return xa_o2_sf_eval(head(args), sfenv, lex, tenv, cons([0, tail(args), sfenv, lex, tenv], kstk), sfctx)
        elif (al_truthy(xa_o2_special_head_p(hn)) or (not (xa_sb_has_p(hn, lex) is None))):
            return xa_o2_sf_cont(None, kstk, sfctx)
        else:
            totalset = nth(0, sfctx)
            tstate = nth(1, sfctx)
            funs = nth(5, tstate)
            frec = xa_sb_get_val(hn, funs)
            if (not (frec is None)):
                ftypes = nth(1, tstate)
                fthit = xa_sb_get_val(hn, ftypes)
                okfn = (
                    (
                        (
                            (al_equal(argc, nth(1, frec)) and (al_bool((not (fthit is None))) and al_equal(tail(fthit), 1)))
                            if al_truthy(xa_sb_has_p(hn, totalset))
                            else None
                        )
                        if (not al_equal(hn, head(tstate)))
                        else None
                    )
                    if (not (totalset is None))
                    else None
                )
                return xa_o2_sf_cont(okfn, kstk, sfctx)
            elif al_truthy(xa_o2_shadowed_p(hn, lex)):
                return xa_o2_sf_cont(None, kstk, sfctx)
            elif (al_equal(argc, 1) and al_truthy(xa_o2_sf_len_op_p(hn))):
                return xa_o2_sf_cont(xa_o2_tf_len_typ_p(hn, xa_typ_infer_val(head(args), tenv, tstate)), kstk, sfctx)
            else:
                return xa_o2_sf_cont(xa_o2_sf_small_int_bi_p(hn, argc), kstk, sfctx)

# Continuation handler for `xa-o2-sf-eval` conjoining branch fixnum proofs and tracking `let`/`let*` bindings.
def xa_o2_sf_cont(val, kstk, sfctx):
    if (kstk is None):
        return val
    else:
        fr = head(kstk)
        rem = tail(kstk)
        kind = head(fr)
        if al_equal(kind, 0):
            if (val is None):
                return xa_o2_sf_cont(None, rem, sfctx)
            else:
                todo = nth(1, fr)
                if (todo is None):
                    return xa_o2_sf_cont(True, rem, sfctx)
                else:
                    return xa_o2_sf_eval(head(todo), nth(2, fr), nth(3, fr), nth(4, fr), cons([0, tail(todo), nth(2, fr), nth(3, fr), nth(4, fr)], rem), sfctx)
        else:
            tstate = nth(1, sfctx)
            mset = nth(3, tstate)
            if al_equal(kind, 1):
                vn = nth(1, fr)
                rhs = nth(2, fr)
                btodo = nth(3, fr)
                allb = nth(4, fr)
                lastb = nth(5, fr)
                osf = nth(6, fr)
                olex = nth(7, fr)
                otenv = nth(8, fr)
                dupp = al_bool((xa_o2_bce_count_bnd(allb, vn, 0) > 1))
                ismut = al_bool((not (xa_sb_has_p(vn, mset) is None)))
                nsf = xa_avl_put(
                    vn,
                    (True if ((dupp is None) and (ismut is None) and al_truthy(val)) else None),
                    nth(9, fr)
                )
                nlex = xa_avl_put(vn, True, nth(10, fr))
                ntenv = xa_avl_put(vn, (0 if al_truthy(ismut) else xa_typ_infer_val(rhs, otenv, tstate)), nth(11, fr))
                if (btodo is None):
                    return xa_o2_sf_eval(lastb, nsf, nlex, ntenv, rem, sfctx)
                else:
                    bn = head(btodo)
                    nvn = str(xa_mac_bnd_var(bn))
                    nrhs = nth(1, bn)
                    return xa_o2_sf_eval(nrhs, osf, olex, otenv, cons([1, nvn, nrhs, tail(btodo), allb, lastb, osf, olex, otenv, nsf, nlex, ntenv], rem), sfctx)
            else:
                vn = nth(1, fr)
                rhs = nth(2, fr)
                btodo = nth(3, fr)
                lastb = nth(4, fr)
                ismut = al_bool((not (xa_sb_has_p(vn, mset) is None)))
                nsf = xa_avl_put(vn, (True if ((ismut is None) and al_truthy(val)) else None), nth(5, fr))
                nlex = xa_avl_put(vn, True, nth(6, fr))
                ntenv = xa_avl_put(vn, (0 if al_truthy(ismut) else xa_typ_infer_val(rhs, nth(7, fr), tstate)), nth(7, fr))
                if (btodo is None):
                    return xa_o2_sf_eval(lastb, nsf, nlex, ntenv, rem, sfctx)
                else:
                    bn = head(btodo)
                    nvn = str(xa_mac_bnd_var(bn))
                    nrhs = nth(1, bn)
                    return xa_o2_sf_eval(nrhs, nsf, nlex, ntenv, cons([2, nvn, nrhs, tail(btodo), lastb, nsf, nlex, ntenv], rem), sfctx)

# Entry point proving an expression evaluates to a strict 61-bit tagged fixnum under `sfenv`/`tenv`/`totalset`.
def xa_o2_strict_fixnum_p(expr, sfenv, lex, tenv, tstate, totalset, globs):
    return xa_o2_sf_eval(expr, sfenv, lex, tenv, None, [totalset, tstate, globs])

# Verifies every call argument satisfies a total callee's parameter types (requiring strict 61-bit fixnum
# for `i64` params).
def xa_o2_tf_args_match_p(args, ptypes, sfenv, lex, tenv, tstate, totalset, globs):
    if (args is None):
        return True
    else:
        pt = (0 if (ptypes is None) else head(ptypes))
        rpt = (None if (ptypes is None) else tail(ptypes))
        a0 = head(args)
        ok = (True if ((pt is None) or al_equal(pt, 0) or al_equal(pt, "bool")) else (xa_o2_strict_fixnum_p(a0, sfenv, lex, tenv, tstate, totalset, globs) if al_equal(pt, 1) else xa_o2_tf_typ_match_p(a0, xa_typ_infer_val(a0, tenv, tstate), pt, nth(2, tstate))))
        if al_truthy(ok):
            return xa_o2_tf_args_match_p(tail(args), rpt, sfenv, lex, tenv, tstate, totalset, globs)
        else:
            return None

# Fixnum arithmetic, comparison, and bitwise ops that are trap-free when every operand is proven a strict
# 61-bit fixnum.
def xa_o2_tf_fx_op_p(hn, argc):
    if al_equal(hn, "fx-"):
        return (al_equal(argc, 1) or al_equal(argc, 2))
    else:
        return (
            xa_str_in(
                hn,
                "fx+",
                "fx*",
                "fx<",
                "fx>",
                "fx<=",
                "fx>=",
                "fx=",
                "fxand",
                "fxor",
                "fxxor",
                "fxshl",
                "fxshr",
                "fxmulhi"
            )
            if al_equal(argc, 2)
            else None
        )

# Matches each `*-len`/`len` builtin to the container types for which it is guaranteed never to raise a type error.
def xa_o2_tf_len_typ_p(hn, ty):
    return xa_str_case(
        hn,
        "len"(xa_str_in(ty, "str", "vec", "i64-vec", "f64-vec", "f32-vec", "i32-vec", "u8-vec", "map", "slice")),
        "string-length"(al_equal(ty, "str")),
        "vec-len"(al_equal(ty, "vec")),
        "map-len"(al_equal(ty, "map")),
        "slice-len"(al_equal(ty, "slice")),
        "i64-vec-len"(al_equal(ty, "i64-vec")),
        "f64-vec-len"(al_equal(ty, "f64-vec")),
        "f32-vec-len"(al_equal(ty, "f32-vec")),
        "i32-vec-len"(al_equal(ty, "i32-vec")),
        t((al_equal(hn, "u8-vec-len") and al_equal(ty, "u8-vec")))
    )

# Structural equal may raise when it exceeds the comparison depth limit.
# Checks whether a builtin call is statically trap-free given its argument types and strict-fixnum proofs
# (excluding `equal`).
def xa_o2_tf_safe_bi_p(hn, args, argc, sfenv, lex, tenv, tstate, totalset, globs):
    if al_truthy(xa_o2_trapfree_op_p(hn, argc)):
        return True
    elif (al_equal(argc, 1) and
        al_truthy(xa_str_in(hn, "i64-vecp", "f64-vecp", "f32-vecp", "i32-vecp", "u8-vecp", "functionp"))):
        return True
    elif (al_equal(argc, 1) and
        al_truthy(xa_o2_tf_len_typ_p(hn, xa_typ_infer_val(head(args), tenv, tstate)))):
        return True
    elif al_truthy(xa_o2_tf_fx_op_p(hn, argc)):
        return xa_o2_tf_all_fixnum_p(args, sfenv, lex, tenv, tstate, totalset, globs)
    else:
        return None

# Verifies every argument in a list is proven a strict 61-bit fixnum via `xa-o2-strict-fixnum-p`.
def xa_o2_tf_all_fixnum_p(args, sfenv, lex, tenv, tstate, totalset, globs):
    if (args is None):
        return True
    elif al_truthy(xa_o2_strict_fixnum_p(head(args), sfenv, lex, tenv, tstate, totalset, globs)):
        return xa_o2_tf_all_fixnum_p(tail(args), sfenv, lex, tenv, tstate, totalset, globs)
    else:
        return None

# Recognizes unshadowed `else`/`otherwise` default-clause keywords in `cond` during totality analysis.
def xa_o2_tf_cond_kw_p(tst, lex, funs, globs):
    return (
        (
            lambda nm:
                (
                    (al_equal(nm, "else") or al_equal(nm, "otherwise")) and
                    (
                        al_bool((xa_sb_has_p(nm, lex) is None)) and
                        (
                            al_bool((xa_sb_has_p(nm, funs) is None)) and
                            al_bool((xa_sb_has_p(string_downcase(nm), globs) is None))
                        )
                    )
                )
        )(str(tst))
        if symbolp(tst)
        else None
    )

# Pushes expressions paired with `(lex tenv sfenv)` onto the trap-free/totality analysis stack.
def xa_o2_tf_push_xs(xs, lex, tenv, sfenv, stk):
    if (xs is None):
        return stk
    else:
        return xa_o2_tf_push_xs(tail(xs), lex, tenv, sfenv, cons([head(xs), lex, tenv, sfenv], stk))

# Validates and pushes all `cond` test and body expressions onto the trap-free analysis stack.
def xa_o2_tf_push_cond(cls, lex, tenv, sfenv, funs, globs, stk):
    if (cls is None):
        return cons(True, stk)
    else:
        cl = head(cls)
        if ((pairp(cl) is None) or (xa_asm_proper_list_p(cl) is None)):
            return None
        else:
            s1 = (
                xa_o2_tf_push_xs(tail(cl), lex, tenv, sfenv, stk)
                if al_truthy(xa_o2_tf_cond_kw_p(head(cl), lex, funs, globs))
                else xa_o2_tf_push_xs(cl, lex, tenv, sfenv, stk)
            )
            return xa_o2_tf_push_cond(tail(cls), lex, tenv, sfenv, funs, globs, s1)

# Validates and pushes all `case` clause bodies onto the trap-free analysis stack.
def xa_o2_tf_push_case(cls, lex, tenv, sfenv, stk):
    if (cls is None):
        return cons(True, stk)
    else:
        cl = head(cls)
        if ((pairp(cl) is None) or (xa_asm_proper_list_p(cl) is None)):
            return None
        else:
            return xa_o2_tf_push_case(tail(cls), lex, tenv, sfenv, xa_o2_tf_push_xs(tail(cl), lex, tenv, sfenv, stk))

# Extends `(lex tenv sfenv)` across `let` bindings and queues initializers for trap-free verification.
def xa_o2_tf_bind_let(bnds, allb, olex, otenv, osf, nlex, ntenv, nsf, tstate, mset, totalset, globs, stk):
    if (bnds is None):
        return [True, nlex, ntenv, nsf, stk]
    else:
        b0 = head(bnds)
        if ((pairp(b0) is None) or
            (xa_asm_proper_list_p(b0) is None) or
            (pairp(tail(b0)) is None) or
            (not (tail(tail(b0)) is None)) or
            (symbolp(xa_mac_bnd_var(b0)) is None)):
            return None
        else:
            vn = str(xa_mac_bnd_var(b0))
            rhs = nth(1, b0)
            ismut = al_bool((not (xa_sb_has_p(vn, mset) is None)))
            isdup = al_bool((xa_o2_bce_count_bnd(allb, vn, 0) > 1))
            vt = (0 if al_truthy(ismut) else xa_typ_infer_val(rhs, otenv, tstate))
            vsf = (
                None
                if (al_truthy(ismut) or al_truthy(isdup))
                else xa_o2_strict_fixnum_p(rhs, osf, olex, otenv, tstate, totalset, globs)
            )
            return xa_o2_tf_bind_let(tail(bnds), allb, olex, otenv, osf, xa_avl_put(vn, True, nlex), xa_avl_put(vn, vt, ntenv), xa_avl_put(vn, (True if al_truthy(vsf) else None), nsf), tstate, mset, totalset, globs, cons([rhs, olex, otenv, osf], stk))

# Sequentially extends `(lex tenv sfenv)` across `let*` bindings and queues initializers and body for
# trap-free verification.
def xa_o2_tf_push_letstar(bnds, body, lex, tenv, sfenv, tstate, mset, totalset, globs, stk):
    if (bnds is None):
        return cons(True, xa_o2_tf_push_xs(body, lex, tenv, sfenv, stk))
    else:
        b0 = head(bnds)
        if ((pairp(b0) is None) or
            (xa_asm_proper_list_p(b0) is None) or
            (pairp(tail(b0)) is None) or
            (not (tail(tail(b0)) is None)) or
            (symbolp(xa_mac_bnd_var(b0)) is None)):
            return None
        else:
            vn = str(xa_mac_bnd_var(b0))
            rhs = nth(1, b0)
            ismut = al_bool((not (xa_sb_has_p(vn, mset) is None)))
            vt = (0 if al_truthy(ismut) else xa_typ_infer_val(rhs, tenv, tstate))
            vsf = (
                None
                if al_truthy(ismut)
                else xa_o2_strict_fixnum_p(rhs, sfenv, lex, tenv, tstate, totalset, globs)
            )
            return xa_o2_tf_push_letstar(tail(bnds), body, xa_avl_put(vn, True, lex), xa_avl_put(vn, vt, tenv), xa_avl_put(vn, (True if al_truthy(vsf) else None), sfenv), tstate, mset, totalset, globs, cons([rhs, lex, tenv, sfenv], stk))

# Explicit-stack totality/trap-free verifier proving an expression cannot raise runtime errors or perform side effects.
def xa_o2_tf_loop(stk, totalset, tstate, funs, ftypes, stypes, globs, mset):
    if (stk is None):
        return True
    else:
        top = head(stk)
        rem = tail(stk)
        expr = nth(0, top)
        lex = nth(1, top)
        tenv = nth(2, top)
        sfenv = nth(3, top)
        if ((expr is None) or numberp(expr) or stringp(expr) or al_eq(expr, True)):
            return xa_o2_tf_loop(rem, totalset, tstate, funs, ftypes, stypes, globs, mset)
        elif symbolp(expr):
            nm = str(expr)
            if (al_equal(nm, "t") or al_equal(nm, "nil") or (not (xa_sb_has_p(nm, lex) is None))):
                return xa_o2_tf_loop(rem, totalset, tstate, funs, ftypes, stypes, globs, mset)
            else:
                return None
        elif ((pairp(expr) is None) or (xa_asm_proper_list_p(expr) is None) or (symbolp(head(expr)) is None)):
            return None
        else:
            hn = str(head(expr))
            args = tail(expr)
            if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
                if (al_equal(hn, "quote") and ((pairp(args) is None) or (not (tail(args) is None)))):
                    return None
                else:
                    return xa_o2_tf_loop(rem, totalset, tstate, funs, ftypes, stypes, globs, mset)
            elif (al_equal(hn, "progn") or al_equal(hn, "and") or al_equal(hn, "or") or al_equal(hn, "values")):
                return xa_o2_tf_loop(xa_o2_tf_push_xs(args, lex, tenv, sfenv, rem), totalset, tstate, funs, ftypes, stypes, globs, mset)
            elif al_equal(hn, "if"):
                argc = xa_list_len(args)
                if ((argc < 2) or (argc > 3)):
                    return None
                else:
                    return xa_o2_tf_loop(xa_o2_tf_push_xs(args, lex, tenv, sfenv, rem), totalset, tstate, funs, ftypes, stypes, globs, mset)
            elif al_equal(hn, "cond"):
                cr = xa_o2_tf_push_cond(args, lex, tenv, sfenv, funs, globs, rem)
                if (cr is None):
                    return None
                else:
                    return xa_o2_tf_loop(tail(cr), totalset, tstate, funs, ftypes, stypes, globs, mset)
            elif al_equal(hn, "case"):
                if (pairp(args) is None):
                    return None
                else:
                    cr = xa_o2_tf_push_case(tail(args), lex, tenv, sfenv, cons([head(args), lex, tenv, sfenv], rem))
                    if (cr is None):
                        return None
                    else:
                        return xa_o2_tf_loop(tail(cr), totalset, tstate, funs, ftypes, stypes, globs, mset)
            elif al_equal(hn, "let"):
                if ((pairp(args) is None) or (xa_asm_proper_list_p(head(args)) is None)):
                    return None
                else:
                    lr = xa_o2_tf_bind_let(head(args), head(args), lex, tenv, sfenv, lex, tenv, sfenv, tstate, mset, totalset, globs, rem)
                    if (lr is None):
                        return None
                    else:
                        return xa_o2_tf_loop(xa_o2_tf_push_xs(tail(args), nth(1, lr), nth(2, lr), nth(3, lr), nth(4, lr)), totalset, tstate, funs, ftypes, stypes, globs, mset)
            elif al_equal(hn, "let*"):
                if ((pairp(args) is None) or (xa_asm_proper_list_p(head(args)) is None)):
                    return None
                else:
                    lr = xa_o2_tf_push_letstar(head(args), tail(args), lex, tenv, sfenv, tstate, mset, totalset, globs, rem)
                    if (lr is None):
                        return None
                    else:
                        return xa_o2_tf_loop(tail(lr), totalset, tstate, funs, ftypes, stypes, globs, mset)
            elif al_equal(hn, "mv-let"):
                if ((pairp(args) is None) or
                    (pairp(tail(args)) is None) or
                    (xa_asm_proper_list_p(head(args)) is None) or
                    (xa_o2_sc_all_syms_p(head(args)) is None)):
                    return None
                else:
                    vars = head(args)
                    nlex = xa_sym_set_add_list(vars, lex)
                    ntenv = xa_typ_env_shadow(vars, tenv)
                    nsf = xa_o2_sfenv_shadow(vars, sfenv)
                    return xa_o2_tf_loop(cons([nth(1, args), lex, tenv, sfenv], xa_o2_tf_push_xs(tail(tail(args)), nlex, ntenv, nsf, rem)), totalset, tstate, funs, ftypes, stypes, globs, mset)
            elif (al_equal(hn, "lambda") or
                al_equal(hn, "funcall") or
                al_equal(hn, "apply") or
                al_equal(hn, "catch-return") or
                al_equal(hn, "return-val") or
                al_equal(hn, "with-arena") or
                al_equal(hn, "__xa_while") or
                al_equal(hn, "__xa_setq") or
                al_equal(hn, "__xa_uniq") or
                al_truthy(xa_internal_op_name_p(hn))):
                return None
            elif (not (xa_sb_has_p(hn, lex) is None)):
                return None
            else:
                frec = xa_sb_get_val(hn, funs)
                argc = xa_list_len(args)
                if (not (frec is None)):
                    if ((totalset is None) or
                        al_equal(hn, head(tstate)) or
                        (xa_sb_has_p(hn, totalset) is None) or
                        (not al_equal(argc, nth(1, frec)))):
                        return None
                    else:
                        fthit = xa_sb_get_val(hn, ftypes)
                        ptypes = (None if (fthit is None) else head(fthit))
                        if al_truthy(xa_o2_tf_args_match_p(args, ptypes, sfenv, lex, tenv, tstate, totalset, globs)):
                            return xa_o2_tf_loop(xa_o2_tf_push_xs(args, lex, tenv, sfenv, rem), totalset, tstate, funs, ftypes, stypes, globs, mset)
                        else:
                            return None
                elif ((xa_o2_shadowed_p(hn, lex) is None) and
                    al_truthy(xa_o2_tf_safe_bi_p(hn, args, argc, sfenv, lex, tenv, tstate, totalset, globs))):
                    return xa_o2_tf_loop(xa_o2_tf_push_xs(args, lex, tenv, sfenv, rem), totalset, tstate, funs, ftypes, stypes, globs, mset)
                else:
                    return None

# Entry point testing whether an expression is provably pure and trap-free (enabling DCE and CSE/LICM hoisting).
def xa_o2_tf_pure_in_p(expr, lex, tenv, sfenv, mset, ctxinfo):
    if (ctxinfo is None):
        return xa_o2_trapfree_pure_p(expr, lex)
    else:
        curfn = nth(0, ctxinfo)
        funs = nth(1, ctxinfo)
        typtbl = nth(3, ctxinfo)
        totalset = xa_nth_safe(4, ctxinfo)
        globs = xa_nth_safe(7, ctxinfo)
        ftypes = (None if (typtbl is None) else head(typtbl))
        stypes = (None if (typtbl is None) else head(tail(typtbl)))
        tstate = [curfn, ftypes, stypes, mset, sym("sound"), funs]
        return xa_o2_tf_loop([[expr, lex, tenv, sfenv]], totalset, tstate, funs, ftypes, stypes, globs, mset)

# Dominating Pure-Call & Pure-Read Common Subexpression Elimination (-O2 CSE)
# Checks whether a type is a non-generic unboxed raw-f64 or raw-i64 struct (which cannot be read via
# generic `vec-ref` CSE).
def xa_o2_cse_raw_struct_p(tp, typtbl):
    if ((stringp(tp) is None) or (typtbl is None)):
        return None
    else:
        stypes = head(tail(typtbl))
        if ((stypes is None) or al_truthy(xa_typ_stypes_generic_p(tp, stypes))):
            return None
        else:
            rec = xa_typ_stypes_rec(tp, stypes)
            if ((rec is None) or (head(rec) < 0)):
                return None
            else:
                return al_or(xa_typ_all_f64_fields_p(tail(rec)), lambda: xa_typ_all_i64_fields_p(tail(rec)))

# Checks whether a type is a boxed struct or ADT whose `vec-ref`/`at` reads are pure and safe for `-O2` CSE.
def xa_o2_cse_boxed_struct_or_adt_p(tp, typtbl):
    if ((stringp(tp) is None) or (typtbl is None)):
        return None
    else:
        stypes = head(tail(typtbl))
        if (stypes is None):
            return None
        else:
            rec = xa_typ_stypes_rec(tp, stypes)
            if (not (rec is None)):
                if (head(rec) < 0):
                    return True
                else:
                    return al_bool((xa_o2_cse_raw_struct_p(tp, typtbl) is None))
            else:
                low = string_downcase(tp)
                dkey = (low if ((al_len(low) >= 5) and al_equal(al_sub(low, 0, 5), "data:")) else (("data:" + al_sub(low, 7, al_len(low))) if ((al_len(low) >= 7) and al_equal(al_sub(low, 0, 7), "struct:")) else ("data:" + low)))
                return xa_sb_has_p(dkey, stypes)

# Queries slot 8 of `ctxinfo` for whether the module defines any raw unboxed structs (conservative `t` if absent).
def xa_o2_ctx_hasraw_p(ctxinfo):
    if (xa_list_len(ctxinfo) < 9):
        return True
    else:
        return al_bool((not (xa_nth_safe(8, ctxinfo) is None)))

# Unary pure builtins (`*-len`, `car`/`cdr`, predicates, `fx-`) eligible for dominating `-O2` CSE.
def xa_o2_cse_bi1_p(hn):
    return xa_str_in(
        hn,
        "len",
        "string-length",
        "vec-len",
        "i64-vec-len",
        "f64-vec-len",
        "f32-vec-len",
        "i32-vec-len",
        "u8-vec-len",
        "slice-len",
        "map-len",
        "car",
        "cdr",
        "cadr",
        "cddr",
        "caar",
        "cdar",
        "null",
        "not",
        "pairp",
        "symbolp",
        "stringp",
        "numberp",
        "vecp",
        "__xa_plain_vec_p",
        "mapp",
        "f64p",
        "slicep",
        "pidp",
        "fx-",
        "i64-vecp",
        "f64-vecp",
        "f32-vecp",
        "i32-vecp",
        "u8-vecp",
        "functionp",
        "futurep"
    )

# Binary pure builtins and container reads (`at`/`vec-ref` on boxed types, `map-get`, `fx*`, comparisons)
# eligible for `-O2` CSE.
def xa_o2_cse_bi2_p(hn, args, rtenv, mset, ctxinfo):
    if al_equal(hn, "at"):
        t0 = xa_o2_rw_infer_typ(head(args), rtenv, mset, ctxinfo)
        hasraw = xa_o2_ctx_hasraw_p(ctxinfo)
        return al_or(
            xa_str_in(t0, "str", "slice", "i32-vec", "u8-vec", "map"),
            lambda: (
                True
                if (al_equal(t0, "vec") and (hasraw is None))
                else xa_o2_cse_boxed_struct_or_adt_p(t0, nth(3, ctxinfo))
            )
        )
    elif al_equal(hn, "vec-ref"):
        t0 = xa_o2_rw_infer_typ(head(args), rtenv, mset, ctxinfo)
        hasraw = xa_o2_ctx_hasraw_p(ctxinfo)
        return (
            True
            if (al_equal(t0, "vec") and (hasraw is None))
            else xa_o2_cse_boxed_struct_or_adt_p(t0, nth(3, ctxinfo))
        )
    else:
        return al_or(
            xa_word_pure2_p(hn),
            lambda: xa_str_in(
                hn,
                "char-code-at",
                "byte",
                "i32-vec-ref",
                "u8-vec-ref",
                "map-get",
                "get",
                "map-has",
                "has",
                "fx+",
                "fx-",
                "fx*",
                "fx/",
                "fxmod",
                "fx<",
                "fx>",
                "fx<=",
                "fx>=",
                "fx=",
                "fxand",
                "fxor",
                "fxxor",
                "fxshl",
                "fxshr",
                "eq",
                "equal",
                "<",
                ">",
                "<=",
                ">=",
                "=",
                "bytes-skip-ws",
                "bytes-scan-atom",
                "bytes-u32-at",
                "bytes-crc32c",
                "bytes-find-html-special"
            )
        )

# Limits `-O2` CSE to scalar, pure non-allocating calls so a temporary cannot drop secondary values.
def xa_o2_cse_op_ok_p(opname, args, argc, oshad, rtenv, mset, ctxinfo):
    if ((ctxinfo is None) or
        al_truthy(xa_o2_special_head_p(opname)) or
        al_truthy(xa_o2_noncall_head_p(opname)) or
        (not (xa_sb_has_p(opname, oshad) is None))):
        return None
    else:
        funs = nth(1, ctxinfo)
        frec = xa_sb_get_val(opname, funs)
        if (not (frec is None)):
            if (not al_equal(argc, nth(1, frec))):
                return None
            elif (xa_o2_funs_pure_raw_p(opname, funs, xa_nth_safe(6, ctxinfo), xa_nth_safe(7, ctxinfo), nth(2, ctxinfo)) is None):
                return None
            else:
                noalloc0 = xa_nth_safe(5, ctxinfo)
                return (
                    xa_o2_function_single_ret_p(opname, funs, nth(7, ctxinfo), xa_nth_safe(9, ctxinfo))
                    if al_truthy(xa_sb_has_p(opname, noalloc0))
                    else None
                )
        elif al_truthy(xa_o2_shadowed_p(opname, oshad)):
            return None
        else:
            binfo = xa_builtin_info(opname)
            if (binfo is None):
                return None
            else:
                rng = xa_builtin_arity_range(opname, head(binfo))
                if ((argc < head(rng)) or ((tail(rng) >= 0) and (argc > tail(rng)))):
                    return None
                elif al_equal(argc, 1):
                    return xa_o2_cse_bi1_p(opname)
                elif al_equal(argc, 2):
                    return xa_o2_cse_bi2_p(opname, args, rtenv, mset, ctxinfo)
                else:
                    return (al_equal(argc, 3) and al_equal(opname, "bytes-find-byte"))

# Validates that all arguments to a CSE candidate are unmutated lexical vars or simple literals and
# collects watched names.
def xa_o2_cse_args_info(args, vname, rtenv, oshad, mset, globs, watched):
    if (args is None):
        return cons(True, watched)
    else:
        a = head(args)
        if ((a is None) or stringp(a) or al_truthy(xa_o2_fixnum_lit_p(a))):
            nw = (
                (cons("nil", watched) if (xa_sb_has_p("nil", oshad) is None) else None)
                if (a is None)
                else watched
            )
            if ((a is None) and (not (xa_sb_has_p("nil", oshad) is None))):
                return None
            else:
                return xa_o2_cse_args_info(tail(args), vname, rtenv, oshad, mset, globs, nw)
        elif symbolp(a):
            nm = str(a)
            if al_equal(nm, "t"):
                if (not (xa_sb_has_p("t", oshad) is None)):
                    return None
                else:
                    return xa_o2_cse_args_info(tail(args), vname, rtenv, oshad, mset, globs, cons("t", watched))
            elif al_equal(nm, "nil"):
                if (not (xa_sb_has_p("nil", oshad) is None)):
                    return None
                else:
                    return xa_o2_cse_args_info(tail(args), vname, rtenv, oshad, mset, globs, cons("nil", watched))
            elif (al_equal(nm, vname) or
                al_truthy(xa_o2_special_head_p(nm)) or
                al_truthy(xa_o2_noncall_head_p(nm)) or
                (not (xa_sb_has_p(nm, mset) is None))):
                return None
            elif ((xa_sb_has_p(nm, rtenv) is None) or (not (xa_sb_get(string_downcase(nm), globs) is None))):
                return None
            else:
                return xa_o2_cse_args_info(tail(args), vname, rtenv, oshad, mset, globs, cons(nm, watched))
        elif (pairp(a) and
            symbolp(head(a)) and
            al_equal(str(head(a)), "quote") and
            pairp(tail(a)) and
            (tail(tail(a)) is None)):
            qv = nth(1, a)
            if ((qv is None) or symbolp(qv) or stringp(qv) or al_truthy(xa_o2_fixnum_lit_p(qv))):
                return xa_o2_cse_args_info(tail(args), vname, rtenv, oshad, mset, globs, watched)
            else:
                return None
        else:
            return None

# Checks whether any sibling parallel `let` binding shadows one of a CSE candidate's watched names.
def xa_o2_cse_other_binds_p(watched, allb, idx, cur):
    if (watched is None):
        return None
    elif al_truthy(xa_o2_let_other_binds_p(allb, idx, cur, head(watched))):
        return True
    else:
        return xa_o2_cse_other_binds_p(tail(watched), allb, idx, cur)

# Tests whether any variable or operator name in a CSE candidate's watched list is shadowed in `shad`.
def xa_o2_cse_any_shad_p(watched, shad):
    if (watched is None):
        return None
    elif (not (xa_sb_has_p(head(watched), shad) is None)):
        return True
    else:
        return xa_o2_cse_any_shad_p(tail(watched), shad)

# Queues `let*` RHSs and body for CSE occurrence search, stopping once a sequential binding shadows a watched name.
def xa_o2_cse_push_letstar(bnds, body, shad, stk, watched):
    if (bnds is None):
        return xa_push_exprs_with(shad, stk, body)
    else:
        b0 = head(bnds)
        s1 = cons(cons(nth(1, b0), shad), stk)
        nshad = xa_avl_put(str(xa_mac_bnd_var(b0)), True, shad)
        if al_truthy(xa_o2_cse_any_shad_p(watched, nshad)):
            return s1
        else:
            return xa_o2_cse_push_letstar(tail(bnds), body, nshad, s1, watched)

# Explicit-stack scan checking whether a dominating CSE RHS expression recurs unshadowed in its scope.
def xa_o2_cse_occurs_loop(stk, rhs, watched):
    if (stk is None):
        return None
    else:
        top = head(stk)
        rem = tail(stk)
        expr = head(top)
        shad = tail(top)
        if ((pairp(expr) is None) or al_truthy(xa_o2_cse_any_shad_p(watched, shad))):
            return xa_o2_cse_occurs_loop(rem, rhs, watched)
        elif al_truthy(xa_ast_equal_p(expr, rhs)):
            return True
        else:
            hd = head(expr)
            args = tail(expr)
            if (symbolp(hd) is None):
                return xa_o2_cse_occurs_loop(xa_push_exprs_with(shad, rem, expr), rhs, watched)
            else:
                hn = str(hd)
                if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
                    return xa_o2_cse_occurs_loop(rem, rhs, watched)
                elif al_equal(hn, "let"):
                    bnds = head(args)
                    nshad = xa_sym_set_add_list(xa_cap_let_names(bnds, None), shad)
                    s1 = xa_push_let_rhss(bnds, shad, rem)
                    s2 = (
                        s1
                        if al_truthy(xa_o2_cse_any_shad_p(watched, nshad))
                        else xa_push_exprs_with(nshad, s1, tail(args))
                    )
                    return xa_o2_cse_occurs_loop(s2, rhs, watched)
                elif al_equal(hn, "let*"):
                    return xa_o2_cse_occurs_loop(xa_o2_cse_push_letstar(head(args), tail(args), shad, rem, watched), rhs, watched)
                elif al_equal(hn, "mv-let"):
                    nshad = xa_sym_set_add_list(head(args), shad)
                    s1 = cons(cons(nth(1, args), shad), rem)
                    s2 = (
                        s1
                        if al_truthy(xa_o2_cse_any_shad_p(watched, nshad))
                        else xa_push_exprs_with(nshad, s1, tail(tail(args)))
                    )
                    return xa_o2_cse_occurs_loop(s2, rhs, watched)
                elif al_equal(hn, "lambda"):
                    nshad = xa_sym_set_add_list(head(args), shad)
                    s1 = (
                        rem
                        if al_truthy(xa_o2_cse_any_shad_p(watched, nshad))
                        else xa_push_exprs_with(nshad, rem, tail(args))
                    )
                    return xa_o2_cse_occurs_loop(s1, rhs, watched)
                elif al_equal(hn, "cond"):
                    return xa_o2_cse_occurs_loop(xa_push_cond_clauses(args, shad, rem), rhs, watched)
                elif al_equal(hn, "case"):
                    return xa_o2_cse_occurs_loop(cons(cons(head(args), shad), xa_push_case_clauses(tail(args), shad, rem)), rhs, watched)
                elif al_equal(hn, "__xa_setq"):
                    return xa_o2_cse_occurs_loop((cons(cons(nth(1, args), shad), rem) if pairp(tail(args)) else rem), rhs, watched)
                else:
                    return xa_o2_cse_occurs_loop(xa_push_exprs_with(shad, rem, args), rhs, watched)

# Explicit-stack CSE list rewriter replacing repeated pure expressions with their dominating binding variable.
def xa_o2_cse_rw_list(xs, shad, kstk, rhs, repl, watched):
    if (xs is None):
        return xa_o2_cse_rw_cont(None, kstk, rhs, repl, watched)
    else:
        return xa_o2_cse_rw_eval(head(xs), shad, cons([0, None, tail(xs), shad], kstk), rhs, repl, watched)

# Explicit-stack CSE rewriter processing `case` clause bodies while skipping datum keys.
def xa_o2_cse_rw_clauses(cls, shad, kstk, rhs, repl, watched):
    if (cls is None):
        return xa_o2_cse_rw_cont(None, kstk, rhs, repl, watched)
    else:
        cl0 = head(cls)
        return xa_o2_cse_rw_list(tail(cl0), shad, cons([4, None, tail(cls), head(cl0), shad], kstk), rhs, repl, watched)

# Explicit-stack CSE rewriter for `let*` stopping substitution once any watched name is shadowed.
def xa_o2_cse_rw_letstar(bnds, body, shad, kstk, rhs, repl, watched):
    if (bnds is None):
        if al_truthy(xa_o2_cse_any_shad_p(watched, shad)):
            return xa_o2_cse_rw_cont(cons(sym("let*"), cons(None, body)), kstk, rhs, repl, watched)
        else:
            return xa_o2_cse_rw_list(body, shad, cons([1, [sym("let*"), None]], kstk), rhs, repl, watched)
    else:
        b0 = head(bnds)
        return xa_o2_cse_rw_eval(nth(1, b0), shad, cons([2, sym("let*"), None, tail(bnds), body, head(b0), shad, True], kstk), rhs, repl, watched)

# Explicit-stack `-O2` CSE rewriter substituting matching unshadowed subexpressions with the dominating
# variable `repl`.
def xa_o2_cse_rw_eval(expr, shad, kstk, rhs, repl, watched):
    if ((pairp(expr) is None) or al_truthy(xa_o2_cse_any_shad_p(watched, shad))):
        return xa_o2_cse_rw_cont(expr, kstk, rhs, repl, watched)
    elif al_truthy(xa_ast_equal_p(expr, rhs)):
        return xa_o2_cse_rw_cont(repl, kstk, rhs, repl, watched)
    else:
        hd = head(expr)
        args = tail(expr)
        if (symbolp(hd) is None):
            return xa_o2_cse_rw_list(expr, shad, kstk, rhs, repl, watched)
        else:
            hn = str(hd)
            if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
                return xa_o2_cse_rw_cont(expr, kstk, rhs, repl, watched)
            else:
                return xa_o2_cse_rw_form(hd, hn, args, shad, kstk, rhs, repl, watched)

# Special-form dispatcher for `-O2` CSE rewriting maintaining shadow sets across `let*`, `mv-let`,
# `lambda`, and `case`.
def xa_o2_cse_rw_form(hd, hn, args, shad, kstk, rhs, repl, watched):
    if al_equal(hn, "let"):
        bnds = head(args)
        if (bnds is None):
            return xa_o2_cse_rw_list(tail(args), shad, cons([1, [hd, None]], kstk), rhs, repl, watched)
        else:
            b0 = head(bnds)
            return xa_o2_cse_rw_eval(nth(1, b0), shad, cons([2, hd, None, tail(bnds), tail(args), head(b0), shad, None], kstk), rhs, repl, watched)
    elif al_equal(hn, "let*"):
        return xa_o2_cse_rw_letstar(head(args), tail(args), shad, kstk, rhs, repl, watched)
    elif al_equal(hn, "cond"):
        if (args is None):
            return xa_o2_cse_rw_cont([hd], kstk, rhs, repl, watched)
        else:
            return xa_o2_cse_rw_list(head(args), shad, cons([3, None, tail(args), shad], cons([1, [hd]], kstk)), rhs, repl, watched)
    elif al_equal(hn, "case"):
        return xa_o2_cse_rw_eval(head(args), shad, cons([5, hd, tail(args), shad], kstk), rhs, repl, watched)
    elif al_equal(hn, "mv-let"):
        vars = head(args)
        nshad = xa_sym_set_add_list(vars, shad)
        return xa_o2_cse_rw_eval(nth(1, args), shad, cons([8, vars, tail(tail(args)), nshad], kstk), rhs, repl, watched)
    elif al_equal(hn, "lambda"):
        nshad = xa_sym_set_add_list(head(args), shad)
        if al_truthy(xa_o2_cse_any_shad_p(watched, nshad)):
            return xa_o2_cse_rw_cont(cons(hd, args), kstk, rhs, repl, watched)
        else:
            return xa_o2_cse_rw_list(tail(args), nshad, cons([1, [hd, head(args)]], kstk), rhs, repl, watched)
    elif al_equal(hn, "__xa_setq"):
        return xa_o2_cse_rw_list(tail(args), shad, cons([1, [hd, head(args)]], kstk), rhs, repl, watched)
    else:
        return xa_o2_cse_rw_list(args, shad, cons([1, [hd]], kstk), rhs, repl, watched)

# Continuation machine for `xa-o2-cse-rw-eval` rebuilding rewritten ASTs after CSE substitution.
def xa_o2_cse_rw_cont(val, kstk, rhs, repl, watched):
    if (kstk is None):
        return val
    else:
        fr = head(kstk)
        rem = tail(kstk)
        kind = head(fr)
        if al_equal(kind, 0):
            ndone = cons(val, nth(1, fr))
            todo = nth(2, fr)
            if (todo is None):
                return xa_o2_cse_rw_cont(reverse(ndone), rem, rhs, repl, watched)
            else:
                return xa_o2_cse_rw_eval(head(todo), nth(3, fr), cons([0, ndone, tail(todo), nth(3, fr)], rem), rhs, repl, watched)
        elif al_equal(kind, 1):
            return xa_o2_cse_rw_cont(xa_append_fast(nth(1, fr), val), rem, rhs, repl, watched)
        elif al_equal(kind, 2):
            hd = nth(1, fr)
            vsym = nth(5, fr)
            ndone = cons([vsym, val], nth(2, fr))
            btodo = nth(3, fr)
            body = nth(4, fr)
            cshad = nth(6, fr)
            isstar = nth(7, fr)
            nshad = (xa_avl_put(str(xa_mac_bnd_var([vsym, None])), True, cshad) if al_truthy(isstar) else cshad)
            if (btodo is None):
                rbnds = reverse(ndone)
                fshad = (nshad if al_truthy(isstar) else xa_sym_set_add_list(xa_cap_let_names(rbnds, None), cshad))
                if al_truthy(xa_o2_cse_any_shad_p(watched, fshad)):
                    return xa_o2_cse_rw_cont(cons(hd, cons(rbnds, body)), rem, rhs, repl, watched)
                else:
                    return xa_o2_cse_rw_list(body, fshad, cons([1, [hd, rbnds]], rem), rhs, repl, watched)
            else:
                bn = head(btodo)
                return xa_o2_cse_rw_eval(nth(1, bn), nshad, cons([2, hd, ndone, tail(btodo), body, head(bn), nshad, isstar], rem), rhs, repl, watched)
        elif al_equal(kind, 3):
            ndone = cons(val, nth(1, fr))
            todo = nth(2, fr)
            if (todo is None):
                return xa_o2_cse_rw_cont(reverse(ndone), rem, rhs, repl, watched)
            else:
                return xa_o2_cse_rw_list(head(todo), nth(3, fr), cons([3, ndone, tail(todo), nth(3, fr)], rem), rhs, repl, watched)
        elif al_equal(kind, 4):
            ncl = cons(nth(3, fr), val)
            ndone = cons(ncl, nth(1, fr))
            todo = nth(2, fr)
            if (todo is None):
                return xa_o2_cse_rw_cont(reverse(ndone), rem, rhs, repl, watched)
            else:
                nxt = head(todo)
                return xa_o2_cse_rw_list(tail(nxt), nth(4, fr), cons([4, ndone, tail(todo), head(nxt), nth(4, fr)], rem), rhs, repl, watched)
        elif al_equal(kind, 5):
            return xa_o2_cse_rw_clauses(nth(2, fr), nth(3, fr), cons([1, [nth(1, fr), val]], rem), rhs, repl, watched)
        else:
            vars = nth(1, fr)
            body = nth(2, fr)
            nshad = nth(3, fr)
            if al_truthy(xa_o2_cse_any_shad_p(watched, nshad)):
                return xa_o2_cse_rw_cont(cons(sym("mv-let"), cons(vars, cons(val, body))), rem, rhs, repl, watched)
            else:
                return xa_o2_cse_rw_list(body, nshad, cons([1, [sym("mv-let"), vars, val]], rem), rhs, repl, watched)

# Collect RHS expressions of binding list `bnds` (each `(var rhs)` or `((var : T) rhs)`), prepending onto `acc`.
# local
def xa_o2_cse_bnd_rhses(bnds, acc):
    if (bnds is None):
        return acc
    else:
        b = head(bnds)
        return xa_o2_cse_bnd_rhses(tail(bnds), (cons(nth(1, b), acc) if (pairp(b) and pairp(tail(b))) else acc))

# Collect RHS expressions of parallel-`let` sibling bindings evaluated strictly after index `idx`.
# local
def xa_o2_cse_later_rhses(allb, idx, cur, acc):
    if (allb is None):
        return reverse(acc)
    else:
        b = head(allb)
        return xa_o2_cse_later_rhses(tail(allb), idx, al_wrap((cur + 1)), (cons(nth(1, b), acc) if ((cur > idx) and pairp(b) and pairp(tail(b))) else acc))

# Collect expression lists from `cond` clauses onto `acc` without treating clause heads as call symbols.
# local
def xa_o2_cse_cond_exprs(clauses, acc):
    if (clauses is None):
        return acc
    else:
        cl = head(clauses)
        return xa_o2_cse_cond_exprs(tail(clauses), (xa_rev_prepend(cl, acc) if pairp(cl) else acc))

# Collect body expressions from `case` clauses onto `acc` without treating datum lists as calls.
# local
def xa_o2_cse_case_exprs(clauses, acc):
    if (clauses is None):
        return acc
    else:
        cl = head(clauses)
        return xa_o2_cse_case_exprs(tail(clauses), (xa_rev_prepend(tail(cl), acc) if (pairp(cl) and pairp(tail(cl))) else acc))

# Explicit-stack check returning `t` when `stk` contains any `!ffi`, `extern-c`, indirect, or impure user call that
# could alter external host state (such as revoking an `ext-bytes` mapping), invalidating pure user-fn CSE.
# local
def xa_o2_cse_scope_has_ffi_p(stk, funs, ctxinfo):
    if (stk is None):
        return None
    else:
        x = head(stk)
        rem = tail(stk)
        if (pairp(x) is None):
            return xa_o2_cse_scope_has_ffi_p(rem, funs, ctxinfo)
        elif (symbolp(head(x)) and
            (al_equal(str(head(x)), "quote") or al_equal(str(head(x)), "__xa_vec_lit"))):
            return xa_o2_cse_scope_has_ffi_p(rem, funs, ctxinfo)
        elif symbolp(head(x)):
            hn = str(head(x))
            cap = xa_op_required_cap(hn)
            frec = xa_sb_get_val(hn, funs)
            if (al_equal(hn, "let") or al_equal(hn, "let*")):
                bnds = (nth(1, x) if pairp(tail(x)) else None)
                body = (tail(tail(x)) if pairp(tail(x)) else None)
                return xa_o2_cse_scope_has_ffi_p(xa_o2_cse_bnd_rhses(bnds, xa_rev_prepend(body, rem)), funs, ctxinfo)
            elif al_equal(hn, "mv-let"):
                rhs = (nth(2, x) if (pairp(tail(x)) and pairp(tail(tail(x)))) else None)
                body = (tail(tail(tail(x))) if (pairp(tail(x)) and pairp(tail(tail(x)))) else None)
                return xa_o2_cse_scope_has_ffi_p(cons(rhs, xa_rev_prepend(body, rem)), funs, ctxinfo)
            elif al_equal(hn, "cond"):
                return xa_o2_cse_scope_has_ffi_p(xa_o2_cse_cond_exprs(tail(x), rem), funs, ctxinfo)
            elif al_equal(hn, "case"):
                scr = (nth(1, x) if pairp(tail(x)) else None)
                cls = (tail(tail(x)) if pairp(tail(x)) else None)
                return xa_o2_cse_scope_has_ffi_p(cons(scr, xa_o2_cse_case_exprs(cls, rem)), funs, ctxinfo)
            elif (al_equal(hn, "lambda") or al_equal(hn, "fn")):
                body = (tail(tail(x)) if pairp(tail(x)) else None)
                return xa_o2_cse_scope_has_ffi_p(xa_rev_prepend(body, rem), funs, ctxinfo)
            elif al_equal(hn, "set!"):
                val = (nth(2, x) if (pairp(tail(x)) and pairp(tail(tail(x)))) else None)
                return xa_o2_cse_scope_has_ffi_p(cons(val, rem), funs, ctxinfo)
            elif (al_equal(hn, "funcall") or al_equal(hn, "apply")):
                return True
            elif (al_equal(cap, "ffi") or al_equal(cap, "io+ffi")):
                return True
            elif ((not (frec is None)) and
                (xa_o2_funs_pure_raw_p(hn, funs, xa_nth_safe(6, ctxinfo), xa_nth_safe(7, ctxinfo), nth(2, ctxinfo)) is None)):
                return True
            elif ((frec is None) and
                (xa_o2_special_head_p(hn) is None) and
                (xa_o2_noncall_head_p(hn) is None) and
                (xa_builtin_info(hn) is None)):
                return True
            else:
                return xa_o2_cse_scope_has_ffi_p(xa_rev_prepend(tail(x), rem), funs, ctxinfo)
        else:
            return xa_o2_cse_scope_has_ffi_p(xa_rev_prepend(x, rem), funs, ctxinfo)

# Attempts dominating CSE for one `let`/`let*` binding: checks eligibility, verifies recurrence, and
# rewrites the scope.
def xa_o2_try_cse_in(vname, rhs, scope, allb, idx, isstar, oshad, rtenv, mset, globs, ctxinfo):
    if (al_equal(vname, "nil") or
        al_equal(vname, "t") or
        (not (xa_sb_has_p(vname, mset) is None)) or
        (not (xa_sb_get(string_downcase(vname), globs) is None))):
        return None
    elif ((pairp(rhs) is None) or (symbolp(head(rhs)) is None)):
        return None
    else:
        opname = str(head(rhs))
        args = tail(rhs)
        argc = xa_list_len(args)
        if (al_equal(opname, vname) or
            (xa_o2_cse_op_ok_p(opname, args, argc, oshad, rtenv, mset, ctxinfo) is None)):
            return None
        else:
            ai = xa_o2_cse_args_info(args, vname, rtenv, oshad, mset, globs, [vname, opname])
            if (ai is None):
                return None
            else:
                watched = tail(ai)
                if ((isstar is None) and al_truthy(xa_o2_cse_other_binds_p(watched, allb, idx, 0))):
                    return None
                elif ((not (ctxinfo is None)) and
                    (not (xa_sb_get_val(opname, nth(1, ctxinfo)) is None)) and
                    al_truthy((
                        lambda chk:
                            xa_o2_cse_scope_has_ffi_p(chk, nth(1, ctxinfo), ctxinfo)
                    )((
                            xa_append_fast(xa_o2_cse_later_rhses(allb, idx, 0, None), scope)
                            if (isstar is None)
                            else scope
                        )))):
                    return None
                elif al_truthy(xa_o2_cse_occurs_loop(xa_push_exprs_with(None, None, scope), rhs, watched)):
                    return xa_o2_cse_rw_list(scope, None, None, rhs, string_to_symbol(vname), watched)
                else:
                    return None

# Tests whether a binding RHS is a cheap constant (nil, fixnum, quoted sym) or unmutated lexical var safe
# for copy propagation.
def xa_o2_copy_prop_rhs_p(rhs, vname, mset, globs, tshad, lex):
    if (rhs is None):
        return True
    elif al_truthy(xa_o2_fixnum_lit_p(rhs)):
        return True
    elif (pairp(rhs) and
        symbolp(head(rhs)) and
        al_equal(str(head(rhs)), "quote") and
        pairp(tail(rhs)) and
        (tail(tail(rhs)) is None) and
        symbolp(nth(1, rhs))):
        return True
    elif symbolp(rhs):
        yn = str(rhs)
        if (al_equal(yn, "nil") or (al_equal(yn, "t") and (tshad is None))):
            return True
        elif (al_equal(yn, vname) or al_truthy(xa_o2_special_head_p(yn))):
            return None
        else:
            return (
                al_bool((xa_sb_has_p(yn, mset) is None)) and
                (
                    al_bool((xa_sb_get(string_downcase(yn), globs) is None)) and
                    al_bool((not (xa_sb_has_p(yn, lex) is None)))
                )
            )
    else:
        return None

# Recognizes core special-form heads that cannot be treated as ordinary variables or call targets in `-O2` rewrites.
def xa_o2_special_head_p(hn):
    return xa_str_in(
        hn,
        "if",
        "and",
        "or",
        "progn",
        "__xa_while",
        "catch-return",
        "return-val",
        "values",
        "with-arena",
        "let",
        "let*",
        "cond",
        "case",
        "mv-let",
        "lambda",
        "__xa_setq",
        "quote",
        "__xa_vec_lit",
        "__xa_uniq"
    )

# Extracts the variable name of a symbol copy-prop RHS (returning nil for `nil` or non-symbols) for capture checking.
def xa_o2_copy_prop_sym_name(rhs):
    if symbolp(rhs):
        yn = str(rhs)
        if al_equal(yn, "nil"):
            return None
        else:
            return yn
    else:
        return None

# Names the `-O2` rewriter must never copy-propagate (ctxinfo slot 10): the function's `!T` parameters (from `utbl`)
# and every `let`/`let*` binder initialized by a `(__xa_uniq base ...)` cast anywhere in its body (by name).
def xa_o2_fn_uniq_names(fn, params, body, utbl):
    uhit = (None if (utbl is None) else xa_uq_utbl_get(fn, utbl))
    pu = (None if ((uhit is None) or (tail(uhit) is None)) else head(tail(uhit)))
    return xa_o2_uniq_binders_loop([body], xa_o2_uniq_param_names(params, pu, None))

# Adds every parameter whose `utbl` uniqueness slot is non-nil to the unique-name set.
def xa_o2_uniq_param_names(params, pu, acc):
    if ((params is None) or (pu is None)):
        return acc
    else:
        return xa_o2_uniq_param_names(tail(params), tail(pu), (acc if (head(pu) is None) else xa_avl_put(str(head(params)), True, acc)))

# Recognize a compiler-internal `(__xa_uniq ...)` wrapper marking a uniquely owned FBIP value.
def xa_uq_wrap_p(expr):
    return (
        pairp(expr) and
        (
            symbolp(head(expr)) and
            (al_equal(str(head(expr)), "__xa_uniq") and (pairp(tail(expr)) and pairp(tail(tail(expr)))))
        )
    )

# Adds the binders of a `let`/`let*` binding list whose initializer is a `(__xa_uniq <base> ...)` cast.
def xa_o2_uniq_bnds_add(bnds, acc):
    if (pairp(bnds) is None):
        return acc
    else:
        b = head(bnds)
        return xa_o2_uniq_bnds_add(tail(bnds), (
            xa_avl_put(str(xa_mac_bnd_var(b)), True, acc)
            if (pairp(b) and
                pairp(tail(b)) and
                al_truthy(xa_uq_wrap_p(nth(1, b))) and
                (not (nth(1, nth(1, b)) is None)))
            else acc
        ))

# Explicit-stack walk collecting every unique (`__xa_uniq`-initialized) `let`/`let*` binder in a function body.
def xa_o2_uniq_binders_loop(stk, acc):
    if (stk is None):
        return acc
    else:
        x = head(stk)
        rem = tail(stk)
        if (pairp(x) is None):
            return xa_o2_uniq_binders_loop(rem, acc)
        elif (symbolp(head(x)) and
            (al_equal(str(head(x)), "quote") or al_equal(str(head(x)), "__xa_vec_lit"))):
            return xa_o2_uniq_binders_loop(rem, acc)
        elif (symbolp(head(x)) and
            (al_equal(str(head(x)), "let") or al_equal(str(head(x)), "let*")) and
            pairp(tail(x))):
            return xa_o2_uniq_binders_loop(cons(head(tail(x)), cons(tail(tail(x)), rem)), xa_o2_uniq_bnds_add(head(tail(x)), acc))
        else:
            return xa_o2_uniq_binders_loop(cons(head(x), cons(tail(x), rem)), acc)

# Copy-propagating a unique variable would let every later use of its shared alias reach the consumed `!T`
# value, which codegen still updates in place (`rt_fbip_*`), so such bindings are kept as real copies.
def xa_o2_uniq_sym_p(rhs, ctxinfo):
    return (
        (
            lambda uset:
                (al_bool((not (uset is None))) and al_bool((not (xa_sb_has_p(str(rhs), uset) is None))))
        )(xa_nth_safe(10, ctxinfo))
        if symbolp(rhs)
        else None
    )

# Explicit-stack check ensuring a copy-propagated symbol `yn` is never shadowed or mutated inside the target scope.
def xa_o2_var_not_bound_loop(stk, yn):
    if (stk is None):
        return True
    else:
        expr = head(stk)
        rem = tail(stk)
        if (pairp(expr) is None):
            return xa_o2_var_not_bound_loop(rem, yn)
        else:
            hd = head(expr)
            args = tail(expr)
            if (symbolp(hd) is None):
                return xa_o2_var_not_bound_loop(xa_rev_prepend(expr, rem), yn)
            else:
                hn = str(hd)
                if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
                    return xa_o2_var_not_bound_loop(rem, yn)
                elif (al_equal(hn, "let") or al_equal(hn, "let*")):
                    if al_truthy(xa_euv_bnds_has_p(head(args), yn)):
                        return None
                    else:
                        return xa_o2_var_not_bound_loop(xa_rev_prepend(tail(args), xa_push_mc_rhss(head(args), rem)), yn)
                elif al_equal(hn, "mv-let"):
                    if al_truthy(xa_euv_sym_in_list_p(head(args), yn)):
                        return None
                    else:
                        return xa_o2_var_not_bound_loop(cons(nth(1, args), xa_rev_prepend(tail(tail(args)), rem)), yn)
                elif al_equal(hn, "lambda"):
                    if al_truthy(xa_euv_sym_in_list_p(head(args), yn)):
                        return None
                    else:
                        return xa_o2_var_not_bound_loop(xa_rev_prepend(tail(args), rem), yn)
                elif al_equal(hn, "cond"):
                    return xa_o2_var_not_bound_loop(xa_leaf_cond_push(args, rem), yn)
                elif al_equal(hn, "case"):
                    return xa_o2_var_not_bound_loop(cons(head(args), xa_ref_scan_push_case(tail(args), rem)), yn)
                elif al_equal(hn, "__xa_setq"):
                    if (pairp(args) and symbolp(head(args)) and al_equal(str(head(args)), yn)):
                        return None
                    else:
                        return xa_o2_var_not_bound_loop((cons(nth(1, args), rem) if pairp(tail(args)) else rem), yn)
                else:
                    return xa_o2_var_not_bound_loop(xa_rev_prepend(args, rem), yn)

# Capture-avoidance guard verifying `yn` is neither rebound nor assigned anywhere in `exprs`.
def xa_o2_var_not_bound_in_p(exprs, yn):
    return xa_o2_var_not_bound_loop(exprs, yn)

# Explicit-stack list substitution helper for `-O2` copy propagation.
def xa_o2_subst_list(xs, shad, kstk, vname, repl):
    if (xs is None):
        return xa_o2_subst_cont(None, kstk, vname, repl)
    else:
        return xa_o2_subst_eval(head(xs), shad, cons([0, None, tail(xs), shad], kstk), vname, repl)

# Explicit-stack substitution helper rewriting `case` clause bodies during `-O2` copy propagation.
def xa_o2_subst_clauses(cls, shad, kstk, vname, repl):
    if (cls is None):
        return xa_o2_subst_cont(None, kstk, vname, repl)
    else:
        cl0 = head(cls)
        return xa_o2_subst_list(tail(cl0), shad, cons([4, None, tail(cls), head(cl0), shad], kstk), vname, repl)

# Explicit-stack `let*` substitution helper tracking sequential shadowing during `-O2` copy propagation.
def xa_o2_subst_letstar(bnds, body, shad, kstk, vname, repl):
    if (bnds is None):
        return xa_o2_subst_list(body, shad, cons([1, [sym("let*"), None]], kstk), vname, repl)
    else:
        b0 = head(bnds)
        return xa_o2_subst_eval(nth(1, b0), shad, cons([2, sym("let*"), None, tail(bnds), body, head(b0), shad, True], kstk), vname, repl)

# Explicit-stack capture-avoiding variable substitution engine replacing unshadowed `vname` with `repl`.
def xa_o2_subst_eval(expr, shad, kstk, vname, repl):
    if symbolp(expr):
        if (al_equal(str(expr), vname) and (xa_sb_has_p(vname, shad) is None)):
            return xa_o2_subst_cont(repl, kstk, vname, repl)
        else:
            return xa_o2_subst_cont(expr, kstk, vname, repl)
    elif (pairp(expr) is None):
        return xa_o2_subst_cont(expr, kstk, vname, repl)
    else:
        hd = head(expr)
        args = tail(expr)
        if (symbolp(hd) is None):
            return xa_o2_subst_list(expr, shad, kstk, vname, repl)
        else:
            hn = str(hd)
            if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
                return xa_o2_subst_cont(expr, kstk, vname, repl)
            else:
                return xa_o2_subst_form(hd, hn, args, shad, kstk, vname, repl)

# Identifies control/internal heads (`if`, `progn`, `and`, `or`, `__xa_*`) that are never substituted as
# call-position variables.
def xa_o2_noncall_head_p(hn):
    return al_or(
        xa_str_in(
            hn,
            "if",
            "progn",
            "and",
            "or",
            "__xa_while",
            "values",
            "with-arena",
            "catch-return",
            "return-val"
        ),
        lambda: xa_internal_op_name_p(hn)
    )

# Special-form dispatcher for `-O2` substitution; wraps call-head variable replacements in `(progn repl)`
# to preserve call syntax.
def xa_o2_subst_form(hd, hn, args, shad, kstk, vname, repl):
    if al_equal(hn, "let"):
        bnds = head(args)
        if (bnds is None):
            return xa_o2_subst_list(tail(args), shad, cons([1, [hd, None]], kstk), vname, repl)
        else:
            b0 = head(bnds)
            return xa_o2_subst_eval(nth(1, b0), shad, cons([2, hd, None, tail(bnds), tail(args), head(b0), shad, None], kstk), vname, repl)
    elif al_equal(hn, "let*"):
        return xa_o2_subst_letstar(head(args), tail(args), shad, kstk, vname, repl)
    elif al_equal(hn, "cond"):
        if (args is None):
            return xa_o2_subst_cont([hd], kstk, vname, repl)
        else:
            return xa_o2_subst_list(head(args), shad, cons([3, None, tail(args), shad], cons([1, [hd]], kstk)), vname, repl)
    elif al_equal(hn, "case"):
        return xa_o2_subst_eval(head(args), shad, cons([5, hd, tail(args), shad], kstk), vname, repl)
    elif al_equal(hn, "mv-let"):
        vars = head(args)
        nshad = xa_sym_set_add_list(vars, shad)
        return xa_o2_subst_eval(nth(1, args), shad, cons([8, vars, tail(tail(args)), nshad], kstk), vname, repl)
    elif al_equal(hn, "lambda"):
        nshad = xa_sym_set_add_list(head(args), shad)
        return xa_o2_subst_list(tail(args), nshad, cons([1, [hd, head(args)]], kstk), vname, repl)
    elif al_equal(hn, "__xa_setq"):
        return xa_o2_subst_list(tail(args), shad, cons([1, [hd, head(args)]], kstk), vname, repl)
    else:
        operator = (
            [sym("progn"), repl]
            if (al_equal(hn, vname) and
                (xa_sb_has_p(hn, shad) is None) and
                (xa_o2_special_head_p(hn) is None) and
                (xa_o2_noncall_head_p(hn) is None))
            else hd
        )
        return xa_o2_subst_list(args, shad, cons([1, [operator]], kstk), vname, repl)

# Continuation handler for `xa-o2-subst-eval` rebuilding substituted lists, bindings, and clauses.
def xa_o2_subst_cont(val, kstk, vname, repl):
    if (kstk is None):
        return val
    else:
        fr = head(kstk)
        rem = tail(kstk)
        kind = head(fr)
        if al_equal(kind, 0):
            ndone = cons(val, nth(1, fr))
            todo = nth(2, fr)
            if (todo is None):
                return xa_o2_subst_cont(reverse(ndone), rem, vname, repl)
            else:
                return xa_o2_subst_eval(head(todo), nth(3, fr), cons([0, ndone, tail(todo), nth(3, fr)], rem), vname, repl)
        elif al_equal(kind, 1):
            return xa_o2_subst_cont(xa_append_fast(nth(1, fr), val), rem, vname, repl)
        elif al_equal(kind, 2):
            hd = nth(1, fr)
            vsym = nth(5, fr)
            ndone = cons([vsym, val], nth(2, fr))
            btodo = nth(3, fr)
            body = nth(4, fr)
            cshad = nth(6, fr)
            isstar = nth(7, fr)
            nshad = (xa_avl_put(str(vsym), True, cshad) if al_truthy(isstar) else cshad)
            if (btodo is None):
                rbnds = reverse(ndone)
                fshad = (nshad if al_truthy(isstar) else xa_sym_set_add_list(xa_let_bind_names(rbnds, None), cshad))
                return xa_o2_subst_list(body, fshad, cons([1, [hd, rbnds]], rem), vname, repl)
            else:
                bn = head(btodo)
                return xa_o2_subst_eval(nth(1, bn), nshad, cons([2, hd, ndone, tail(btodo), body, head(bn), nshad, isstar], rem), vname, repl)
        elif al_equal(kind, 3):
            ndone = cons(val, nth(1, fr))
            todo = nth(2, fr)
            if (todo is None):
                return xa_o2_subst_cont(reverse(ndone), rem, vname, repl)
            else:
                return xa_o2_subst_list(head(todo), nth(3, fr), cons([3, ndone, tail(todo), nth(3, fr)], rem), vname, repl)
        elif al_equal(kind, 4):
            ncl = cons(nth(3, fr), val)
            ndone = cons(ncl, nth(1, fr))
            todo = nth(2, fr)
            if (todo is None):
                return xa_o2_subst_cont(reverse(ndone), rem, vname, repl)
            else:
                nxt = head(todo)
                return xa_o2_subst_list(tail(nxt), nth(4, fr), cons([4, ndone, tail(todo), head(nxt), nth(4, fr)], rem), vname, repl)
        elif al_equal(kind, 5):
            return xa_o2_subst_clauses(nth(2, fr), nth(3, fr), cons([1, [nth(1, fr), val]], rem), vname, repl)
        else:
            return xa_o2_subst_list(nth(2, fr), nth(3, fr), cons([1, [sym("mv-let"), nth(1, fr), val]], rem), vname, repl)

# Top-level entry point substituting `vname -> repl` across a list of expressions.
def xa_o2_subst_exprs(exprs, vname, repl):
    return xa_o2_subst_list(exprs, None, None, vname, repl)

# Tests whether a binding list introduces a binding for `nm`.
def xa_o2_bnd_names_has_p(bnds, nm):
    if (bnds is None):
        return None
    elif al_equal(str(xa_mac_bnd_var(head(bnds))), nm):
        return True
    else:
        return xa_o2_bnd_names_has_p(tail(bnds), nm)

# Attempts `-O2` copy/constant propagation for a single parallel `let` binding, respecting shadowing and mutation.
def xa_o2_try_copy_prop_let(vname, rhs, allb, idx, body, mset, globs, tshad, lex):
    if ((not (xa_sb_has_p(vname, mset) is None)) or
        al_truthy(xa_o2_let_other_binds_p(allb, idx, 0, vname))):
        return None
    elif (xa_o2_copy_prop_rhs_p(rhs, vname, mset, globs, tshad, lex) is None):
        return None
    else:
        yn = xa_o2_copy_prop_sym_name(rhs)
        if ((yn is None) or
            ((xa_o2_let_other_binds_p(allb, idx, 0, yn) is None) and
                al_truthy(xa_o2_var_not_bound_in_p(body, yn)))):
            return cons(True, xa_o2_subst_exprs(body, vname, rhs))
        else:
            return None

# Attempts `-O2` copy/constant propagation for a `let*` binding into its remaining bindings and body.
def xa_o2_try_copy_prop_letstar(vname, rhs, scope, mset, globs, tshad, lex):
    if (not (xa_sb_has_p(vname, mset) is None)):
        return None
    elif (xa_o2_copy_prop_rhs_p(rhs, vname, mset, globs, tshad, lex) is None):
        return None
    else:
        yn = xa_o2_copy_prop_sym_name(rhs)
        if ((yn is None) or al_truthy(xa_o2_var_not_bound_in_p(scope, yn))):
            return cons(True, xa_o2_subst_exprs(scope, vname, rhs))
        else:
            return None

# Verifies every binding RHS in a list satisfies `xa-o2-trapfree-pure-p`.
def xa_o2_all_trapfree_pure_rhss_p(bnds, shad):
    if (bnds is None):
        return True
    else:
        b = head(bnds)
        if (pairp(b) and pairp(tail(b)) and al_truthy(xa_o2_trapfree_pure_p(nth(1, b), shad))):
            return xa_o2_all_trapfree_pure_rhss_p(tail(bnds), shad)
        else:
            return None

# Attempts `-O2` slice deforestation/sinking for `(v (slice s i j))`, prepending `__xa_slice_chk` unless
# all paths check bounds.
def xa_o2_try_sink_slice(vname, rhs, scope, mset, globs, rhs_shad, body_shad):
    if (not (xa_o2_shadowed_p("slice", rhs_shad) is None)):
        return None
    else:
        sl = xa_o2_slice_call_p(rhs)
        if (sl is None):
            return None
        else:
            s = nth(0, sl)
            i = nth(1, sl)
            j = nth(2, sl)
            if (al_truthy(xa_o2_simple_imm_p(s, vname, mset, globs, rhs_shad)) and
                al_truthy(xa_o2_simple_imm_p(i, vname, mset, globs, rhs_shad)) and
                al_truthy(xa_o2_simple_imm_p(j, vname, mset, globs, rhs_shad))):
                sn = xa_o2_imm_name(s)
                in_ = xa_o2_imm_name(i)
                jn = xa_o2_imm_name(j)
                shads = cons(None, xa_avl_put(vname, True, body_shad))
                sc = xa_o2_sc_seq(scope, cons(0, 1), shads, None, None, None, None, vname, sn, in_, jn)
                if ((not (sc is None)) and (head(sc) <= 1)):
                    rw = xa_o2_srw_list(scope, shads, None, vname, s, i, j)
                    if al_equal(tail(sc), 2):
                        return rw
                    else:
                        return cons([sym("__xa_slice_chk"), s, i, j], rw)
                else:
                    return None
            else:
                return None

# Lowercase constructor name of a parameterized impl's target `(C a ...)`, or nil when the target is not one.
def xa_tr_bimpl_chead(ty):
    if (pairp(ty) and
        al_truthy(xa_asm_proper_list_p(ty)) and
        symbolp(head(ty)) and
        (not (head(ty) is None))):
        return string_downcase(str(head(ty)))
    else:
        return None

# Metadata record of one `(impl ...)` form for the unit's XIF1 interface: a concrete impl keys its record by the
# target type, a parameterized one by the target constructor plus its own constraint slot, which is what lets the
# linker reject two units implementing one trait for one whole constructor.
def xa_tr_impl_any_meta(f, hdr):
    if al_truthy(xa_tr_pimpl_form_p(f)):
        th = nth(2, f)
        return xa_tr_impl_meta(
            f,
            string_downcase(str(head(th))),
            xa_tr_bimpl_chead((nth(1, th) if pairp(tail(th)) else None)),
            nth(1, f)
        )
    elif (pairp(hdr) and symbolp(head(hdr)) and (not (head(hdr) is None)) and pairp(tail(hdr))):
        return xa_tr_impl_meta(f, string_downcase(str(head(hdr))), xa_tr_tyname(nth(1, hdr)), None)
    else:
        return None

# Pass A fact a 1-argument numeric predicate yields about its argument along one branch: the proved scalar when it
# holds (`numberp` proves `int` for a `num` local only), else `"!f64"` / `"!int"` for a failed `f64p` / `integerp`
# or `numberp`, which split a `num` local exactly as they split `(or int f64)`; nil for every other builtin.
def xa_typ_scalar_pred_fact(name, truth):
    if al_truthy(truth):
        if al_equal(name, "numberp"):
            return "#int"
        else:
            return xa_typ_scalar_pred_target(name)
    elif al_equal(name, "f64p"):
        return "!f64"
    elif (al_equal(name, "integerp") or al_equal(name, "numberp")):
        return "!int"
    else:
        return None

# Refined Pass A descriptor of a local under one predicate fact. The `num` facts of `xa-typ-scalar-pred-fact` only
# ever narrow a `num` / `(? num)` local and leave any other type unchanged (never dead); the rest are proved scalars.
def xa_typ_pred_refine_fact(tp, tgt):
    if al_equal(tgt, "!f64"):
        if al_equal(tp, "num"):
            return "int"
        elif al_equal(tp, "opt:num"):
            return "opt:int"
        else:
            return tp
    elif al_equal(tgt, "!int"):
        if al_equal(tp, "num"):
            return "f64"
        elif al_equal(tp, "opt:num"):
            return "opt:f64"
        else:
            return tp
    elif al_equal(tgt, "#int"):
        if (al_equal(tp, "num") or al_equal(tp, "opt:num")):
            return "int"
        else:
            return tp
    else:
        return xa_typ_pred_refine_one(tp, tgt)

# Generic-pass predicate narrowing that partitions a `num` (or `(? num)`) local like the union `(or int f64)` it
# denotes: a failed `f64p` leaves `int`, a failed `numberp` / `integerp` leaves `f64`, and a held `numberp` proves the
# exact `int`, as `integerp` already does. Every other type, closed unions included (`xa-gtyp-or-refine-mem` refines
# their `num` members the same way), goes to `xa-gtyp-narrow-pred-type` in its `xa-gtyp-narrow-canon` form.
def xa_gtyp_narrow_pred_num(bn, cur0, truth, st0):
    cur = xa_gtyp_narrow_canon(cur0, None)
    isopt = (pairp(cur) and al_equal(head(cur), "?"))
    inner = (nth(1, cur) if al_truthy(isopt) else cur)
    if ((not al_equal(inner, "num")) or (xa_gtyp_narrow_pred_bn_p(bn) is None)):
        return xa_gtyp_narrow_pred_type(bn, cur, truth, st0)
    elif (truth is None):
        return xa_gtyp_narrow_or_pred(bn, ["int", "f64"], isopt, None, st0)
    elif al_equal(bn, "numberp"):
        return cons(True, "int")
    else:
        return xa_gtyp_narrow_pred_type(bn, cur, truth, st0)

# Canonical form of a local's type before predicate narrowing: a gradual `0` / `any` is the unknown `nil`, and nested
# nullable wrappers collapse through `xa-gtyp-mk-opt`, so every spelling of a type narrows like its canonical form.
def xa_gtyp_narrow_canon(cur, opt):
    if (pairp(cur) and al_equal(head(cur), "?") and pairp(tail(cur))):
        return xa_gtyp_narrow_canon(nth(1, cur), True)
    elif (al_equal(cur, 0) or al_equal(cur, "any")):
        return None
    elif al_truthy(opt):
        return xa_gtyp_mk_opt(cur)
    else:
        return cur

# Classifies a held `f64p` on a local of generic type `tp0` for `xa-gtyp-f64-refine`: `'f64` refines it to `f64`,
# `'keep` leaves it to `xa-gtyp-narrow-pred-num` (type parameters, unresolved variables, unions, newtypes, which it
# reads through their erased base), and `'dead` prunes the branch, only for a type with no f64 value. `nil` is never
# an f64, so a nullable `(? T)` is dead exactly when `T` is.
def xa_gtyp_f64p_kind(tp0, subst):
    tp = xa_gtyp_deref(tp0, subst)
    isopt = (pairp(tp) and al_equal(head(tp), "?"))
    in_ = (xa_gtyp_deref(nth(1, tp), subst) if al_truthy(isopt) else tp)
    if (al_truthy(isopt) and pairp(in_) and al_equal(head(in_), "?")):
        return xa_gtyp_f64p_kind(in_, subst)
    elif al_truthy(xa_mty_nt_member_p(in_, xa_sb_get_val(" ?st0", subst))):
        return sym("keep")
    elif ((in_ is None) or
        al_equal(in_, 0) or
        al_truthy(xa_str_in(in_, "f64", "float", "any", "__err__", "__unk__", "num"))):
        return sym("f64")
    elif (pairp(in_) and al_equal(head(in_), "uv")):
        if al_truthy(isopt):
            return sym("f64")
        else:
            return sym("keep")
    elif pairp(in_):
        if al_truthy(xa_str_in(head(in_), "g", "fn", "h", "values")):
            return sym("dead")
        else:
            return sym("keep")
    else:
        return sym("dead")

