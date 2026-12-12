# [Alien pure view (python) | 140 fns, 0 structs | 0 effectful]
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
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Pushes a sequence onto the FBIP linear-spine verifier stack, passing `tail` only to the final expression.
def xa_o2_lin_push_seq(xs, tail_2, active, shad, stk):
    if (xs is None):
        return stk
    elif (tail(xs) is None):
        return cons([head(xs), tail_2, active, shad], stk)
    else:
        return xa_o2_lin_push_seq(tail(xs), tail_2, active, shad, cons([head(xs), None, active, shad], stk))

# Pushes non-tail expressions onto the FBIP linear-spine verifier stack.
def xa_o2_lin_push_all_nontail(xs, active, shad, stk):
    if (xs is None):
        return stk
    else:
        return xa_o2_lin_push_all_nontail(tail(xs), active, shad, cons([head(xs), None, active, shad], stk))

# Validates and pushes `cond` tests (non-tail) and clause bodies onto the FBIP linear-spine verifier stack.
def xa_o2_lin_push_cond(cls, tail_2, active, shad, stk):
    if (cls is None):
        return cons(True, stk)
    else:
        cl = head(cls)
        if (pairp(cl) is None):
            return None
        elif (tail(cl) is None):
            return xa_o2_lin_push_cond(tail(cls), tail_2, active, shad, cons([head(cl), None, active, shad], stk))
        else:
            return xa_o2_lin_push_cond(tail(cls), tail_2, active, shad, cons([head(cl), None, active, shad], xa_o2_lin_push_seq(tail(cl), tail_2, active, shad, stk)))

# Validates and pushes `case` clause bodies onto the FBIP linear-spine verifier stack.
def xa_o2_lin_push_case(cls, tail_2, active, shad, stk):
    if (cls is None):
        return cons(True, stk)
    else:
        cl = head(cls)
        if (pairp(cl) is None):
            return None
        else:
            return xa_o2_lin_push_case(tail(cls), tail_2, active, shad, xa_o2_lin_push_seq(tail(cl), tail_2, active, shad, stk))

# Finds a `let` binding `(tl (cdr active))` that transfers linear-spine ownership from `active` to `tl`.
def xa_o2_lin_find_cdr_alias(bnds, active, shad, idx):
    if ((bnds is None) or (not (xa_sb_has_p("cdr", shad) is None))):
        return None
    else:
        b = head(bnds)
        if al_truthy(xa_o2_is_cdr_of_p(nth(1, b), active)):
            return cons(idx, str(xa_mac_bnd_var(b)))
        else:
            return xa_o2_lin_find_cdr_alias(tail(bnds), active, shad, (idx + 1))

# Collects all `let` RHSs other than the `cdr`-transfer binding for non-tail linearity checking.
def xa_o2_lin_other_rhss(bnds, skip, idx, acc):
    if (bnds is None):
        return reverse(acc)
    elif al_equal(idx, skip):
        return xa_o2_lin_other_rhss(tail(bnds), skip, (idx + 1), acc)
    else:
        return xa_o2_lin_other_rhss(tail(bnds), skip, (idx + 1), cons(nth(1, head(bnds)), acc))

# FBIP linear-spine step for `let`: handles ownership transfer via `(tl (cdr active))` when `active` is dead afterward.
def xa_o2_lin_let(args, tail_2, active, shad, rem):
    if ((pairp(args) is None) or
        (pairp(tail(args)) is None) or
        (xa_o2_sc_let_bnds_ok_p(head(args)) is None)):
        return None
    else:
        bnds = head(args)
        lbody = tail(args)
        nshad = xa_sym_set_add_list(xa_o2_let_bnd_names(bnds, None), shad)
        ahit = (xa_o2_lin_find_cdr_alias(bnds, active, shad, 0) if al_truthy(active) else None)
        if (ahit is None):
            isshad = (xa_o2_bnd_names_has_p(bnds, active) if al_truthy(active) else None)
            nact = (None if al_truthy(isshad) else active)
            s1 = xa_o2_lin_push_seq(lbody, tail_2, nact, nshad, rem)
            return cons(True, xa_o2_lin_push_all_nontail(xa_o2_collect_rhss(bnds, None), active, shad, s1))
        else:
            aidx = head(ahit)
            aname = tail(ahit)
            if al_truthy(xa_o2_let_other_binds_p(bnds, aidx, 0, aname)):
                return None
            elif ((not al_equal(aname, active)) and al_truthy(xa_exprs_use_var_p(lbody, active))):
                return None
            else:
                orhs = xa_o2_lin_other_rhss(bnds, aidx, 0, None)
                s1 = xa_o2_lin_push_seq(lbody, tail_2, aname, nshad, rem)
                return cons(True, xa_o2_lin_push_all_nontail(orhs, active, shad, s1))

# FBIP linear-spine step for `let*`: tracks sequential `cdr` ownership transfer and variable shadowing.
def xa_o2_lin_letstar(args, tail_2, active, shad, rem):
    if ((pairp(args) is None) or (pairp(tail(args)) is None)):
        return None
    else:
        bnds = head(args)
        lbody = tail(args)
        if (bnds is None):
            return cons(True, xa_o2_lin_push_seq(lbody, tail_2, active, shad, rem))
        else:
            b0 = head(bnds)
            if ((pairp(b0) is None) or (pairp(tail(b0)) is None) or (symbolp(xa_mac_bnd_var(b0)) is None)):
                return None
            else:
                v0 = str(xa_mac_bnd_var(b0))
                rhs0 = nth(1, b0)
                rest = tail(bnds)
                rscope = (lbody if (rest is None) else [cons(sym("let*"), cons(rest, lbody))])
                nshad = xa_avl_put(v0, True, shad)
                if (al_truthy(active) and
                    (xa_sb_has_p("cdr", shad) is None) and
                    al_truthy(xa_o2_is_cdr_of_p(rhs0, active))):
                    if ((not al_equal(v0, active)) and al_truthy(xa_exprs_use_var_p(rscope, active))):
                        return None
                    else:
                        return cons(True, xa_o2_lin_push_seq(rscope, tail_2, v0, nshad, rem))
                else:
                    nact = (None if (al_truthy(active) and al_equal(v0, active)) else active)
                    s1 = xa_o2_lin_push_seq(rscope, tail_2, nact, nshad, rem)
                    return cons(True, cons([rhs0, None, active, shad], s1))

# Classifies parameter `k` in a self-TCO call as pass-through (`0`), `(cons e active)` (`1`), or reusable
# `(cons e (cdr active))` (`2`).
def xa_o2_lin_self_arg_k(ak, active, shad):
    if al_truthy(xa_o2_is_var_p(ak, active)):
        return cons(0, None)
    elif ((xa_sb_has_p("cdr", shad) is None) and al_truthy(xa_o2_is_cdr_of_p(ak, active))):
        return cons(0, None)
    elif (pairp(ak) and
        symbolp(head(ak)) and
        al_equal(str(head(ak)), "cons") and
        (xa_sb_has_p("cons", shad) is None) and
        al_equal(xa_list_len(tail(ak)), 2)):
        e = nth(1, ak)
        tl = nth(2, ak)
        if al_truthy(xa_o2_is_var_p(tl, active)):
            return cons(1, e)
        elif ((xa_sb_has_p("cdr", shad) is None) and al_truthy(xa_o2_is_cdr_of_p(tl, active))):
            return cons(2, e)
        else:
            return None
    else:
        return None

# Pushes all self-TCO call arguments other than linear parameter `k` as non-tail escape checks.
def xa_o2_lin_push_other_args(args, idx, k, active, shad, stk):
    if (args is None):
        return stk
    elif al_equal(idx, k):
        return xa_o2_lin_push_other_args(tail(args), (idx + 1), k, active, shad, stk)
    else:
        return xa_o2_lin_push_other_args(tail(args), (idx + 1), k, active, shad, cons([head(args), None, active, shad], stk))

# Explicit-stack FBIP linear-spine checker proving a list parameter never escapes and has at least one
# reusable `(cons e (cdr xs))` self-TCO.
def xa_o2_lin_loop(stk, fname, arity, k, has_reuse):
    if (stk is None):
        return has_reuse
    else:
        it = head(stk)
        rem = tail(stk)
        expr = nth(0, it)
        tail_2 = nth(1, it)
        active = nth(2, it)
        shad = nth(3, it)
        if symbolp(expr):
            if (al_truthy(active) and al_equal(str(expr), active)):
                return None
            else:
                return xa_o2_lin_loop(rem, fname, arity, k, has_reuse)
        elif (pairp(expr) is None):
            return xa_o2_lin_loop(rem, fname, arity, k, has_reuse)
        else:
            hd = head(expr)
            args = tail(expr)
            if (symbolp(hd) is None):
                return xa_o2_lin_loop(xa_o2_lin_push_all_nontail(expr, active, shad, rem), fname, arity, k, has_reuse)
            else:
                hn = str(hd)
                if (al_truthy(active) and al_equal(hn, active)):
                    return None
                elif (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
                    return xa_o2_lin_loop(rem, fname, arity, k, has_reuse)
                elif al_equal(hn, "with-arena"):
                    if (al_truthy(active) and al_truthy(xa_exprs_use_var_p(args, active))):
                        return None
                    else:
                        return xa_o2_lin_loop(xa_o2_lin_push_all_nontail(args, None, shad, rem), fname, arity, k, has_reuse)
                elif al_equal(hn, "__xa_uniq"):
                    return xa_o2_lin_loop((cons([nth(1, args), tail_2, active, shad], rem) if pairp(tail(args)) else rem), fname, arity, k, has_reuse)
                elif al_equal(hn, "if"):
                    return xa_o2_lin_if(args, tail_2, active, shad, rem, fname, arity, k, has_reuse)
                elif (al_equal(hn, "and") or al_equal(hn, "or") or al_equal(hn, "progn")):
                    return xa_o2_lin_loop(xa_o2_lin_push_seq(args, tail_2, active, shad, rem), fname, arity, k, has_reuse)
                elif al_equal(hn, "cond"):
                    cr = xa_o2_lin_push_cond(args, tail_2, active, shad, rem)
                    if (cr is None):
                        return None
                    else:
                        return xa_o2_lin_loop(tail(cr), fname, arity, k, has_reuse)
                elif al_equal(hn, "case"):
                    if ((pairp(args) is None) or (pairp(tail(args)) is None)):
                        return None
                    else:
                        cr = xa_o2_lin_push_case(tail(args), tail_2, active, shad, cons([head(args), None, active, shad], rem))
                        if (cr is None):
                            return None
                        else:
                            return xa_o2_lin_loop(tail(cr), fname, arity, k, has_reuse)
                elif al_equal(hn, "let"):
                    lr = xa_o2_lin_let(args, tail_2, active, shad, rem)
                    if (lr is None):
                        return None
                    else:
                        return xa_o2_lin_loop(tail(lr), fname, arity, k, has_reuse)
                elif al_equal(hn, "let*"):
                    lr = xa_o2_lin_letstar(args, tail_2, active, shad, rem)
                    if (lr is None):
                        return None
                    else:
                        return xa_o2_lin_loop(tail(lr), fname, arity, k, has_reuse)
                elif al_equal(hn, "mv-let"):
                    if ((pairp(args) is None) or
                        (pairp(tail(args)) is None) or
                        (pairp(tail(tail(args))) is None) or
                        (xa_o2_sc_all_syms_p(head(args)) is None)):
                        return None
                    else:
                        vars = head(args)
                        nact = (None if (al_truthy(active) and al_truthy(xa_euv_sym_in_list_p(vars, active))) else active)
                        nshad = xa_sym_set_add_list(vars, shad)
                        s1 = xa_o2_lin_push_seq(tail(tail(args)), tail_2, nact, nshad, rem)
                        return xa_o2_lin_loop(cons([nth(1, args), None, active, shad], s1), fname, arity, k, has_reuse)
                elif al_equal(hn, "lambda"):
                    if ((pairp(args) is None) or (xa_o2_sc_all_syms_p(head(args)) is None)):
                        return None
                    elif (al_truthy(active) and
                        (not al_truthy(xa_euv_sym_in_list_p(head(args), active))) and
                        al_truthy(xa_exprs_use_var_p(tail(args), active))):
                        return None
                    else:
                        nshad = xa_sym_set_add_list(head(args), shad)
                        return xa_o2_lin_loop(xa_o2_lin_push_all_nontail(tail(args), None, nshad, rem), fname, arity, k, has_reuse)
                elif al_equal(hn, "__xa_setq"):
                    if ((pairp(args) is None) or (symbolp(head(args)) is None) or (pairp(tail(args)) is None)):
                        return None
                    elif (al_truthy(active) and al_equal(str(head(args)), active)):
                        return None
                    else:
                        return xa_o2_lin_loop(cons([nth(1, args), None, active, shad], rem), fname, arity, k, has_reuse)
                elif (al_truthy(active) and al_truthy(xa_o2_lin_safe_read_p(hn, args, active, shad))):
                    return xa_o2_lin_loop(rem, fname, arity, k, has_reuse)
                elif (al_equal(hn, fname) and (xa_sb_has_p(hn, shad) is None)):
                    if ((tail_2 is None) or (active is None) or (not al_equal(xa_list_len(args), arity))):
                        return None
                    else:
                        akres = xa_o2_lin_self_arg_k(nth(k, args), active, shad)
                        if (akres is None):
                            return None
                        else:
                            kind = head(akres)
                            nreuse = (True if al_equal(kind, 2) else has_reuse)
                            s1 = xa_o2_lin_push_other_args(args, 0, k, active, shad, rem)
                            s2 = (s1 if al_equal(kind, 0) else cons([tail(akres), None, active, shad], s1))
                            return xa_o2_lin_loop(s2, fname, arity, k, nreuse)
                else:
                    return xa_o2_lin_loop(xa_o2_lin_push_all_nontail(args, active, shad, rem), fname, arity, k, has_reuse)

# FBIP linear-spine step for 2- and 3-arg `if`, keeping condition non-tail and propagating `tail` to branches.
def xa_o2_lin_if(args, tail_2, active, shad, rem, fname, arity, k, has_reuse):
    argc = xa_list_len(args)
    if al_equal(argc, 2):
        s1 = cons([nth(1, args), tail_2, active, shad], rem)
        return xa_o2_lin_loop(cons([head(args), None, active, shad], s1), fname, arity, k, has_reuse)
    elif al_equal(argc, 3):
        s1 = cons([nth(2, args), tail_2, active, shad], rem)
        s2 = cons([nth(1, args), tail_2, active, shad], s1)
        return xa_o2_lin_loop(cons([head(args), None, active, shad], s2), fname, arity, k, has_reuse)
    else:
        return xa_o2_lin_loop(xa_o2_lin_push_all_nontail(args, active, shad, rem), fname, arity, k, has_reuse)

# Whitelist of non-escaping reads (`car`, `null`, `pairp`) permitted on an active FBIP linear-spine variable.
def xa_o2_lin_safe_read_p(hn, args, active, shad):
    if ((not (xa_sb_has_p(hn, shad) is None)) or (not al_equal(xa_list_len(args), 1))):
        return None
    else:
        a0 = head(args)
        if al_equal(hn, "car"):
            return xa_o2_is_var_p(a0, active)
        elif (al_equal(hn, "null") or al_equal(hn, "pairp")):
            return al_or(
                xa_o2_is_var_p(a0, active),
                lambda: (xa_o2_is_cdr_of_p(a0, active) if (xa_sb_has_p("cdr", shad) is None) else None)
            )
        else:
            return None

# Verifies whether parameter `k` of a function satisfies FBIP linear-spine ownership across its body.
def xa_o2_check_linear_body(fname, arity, k, pname, params, body):
    shad0 = xa_sym_set_add_list(params, None)
    return xa_o2_lin_loop(xa_o2_lin_push_seq(body, True, pname, shad0, None), fname, arity, k, None)

# Ensures `car`, `cdr`, `null`, and `pairp` are unshadowed before certifying a function for FBIP linear-spine reuse.
def xa_o2_lin_reads_unshadowed_p(bs):
    return (
        al_bool((xa_o2_shadowed_p("car", bs) is None)) and
        (
            al_bool((xa_o2_shadowed_p("cdr", bs) is None)) and
            (
                al_bool((xa_o2_shadowed_p("null", bs) is None)) and
                al_bool((xa_o2_shadowed_p("pairp", bs) is None))
            )
        )
    )

# Computes initial per-parameter FBIP linear-spine candidate flags for unmutated, uncaptured parameters.
def xa_o2_lin_init_flags(fname, arity, params, idx, allparams, body, mset, cset, has1, acc, bs):
    if (params is None):
        if al_truthy(has1):
            return cons(True, reverse(acc))
        else:
            return None
    else:
        pn = str(head(params))
        ok = (
            (
                (
                    xa_o2_check_linear_body(fname, arity, idx, pn, allparams, body)
                    if al_truthy(xa_o2_lin_reads_unshadowed_p(bs))
                    else None
                )
                if (xa_sb_has_p(pn, cset) is None)
                else None
            )
            if (xa_sb_has_p(pn, mset) is None)
            else None
        )
        flg = (1 if al_truthy(ok) else 0)
        nh = (True if al_truthy(ok) else has1)
        return xa_o2_lin_init_flags(fname, arity, tail(params), (idx + 1), allparams, body, mset, cset, nh, cons(flg, acc), bs)

# Spine-walking step for `xa-o2-body-mentions-tbl-loop` pushing only nested compound subforms onto `stk`.
def xa_o2_body_mentions_spine(e, stk, tbl):
    if pairp(e):
        hd = head(e)
        if symbolp(hd):
            if al_truthy(xa_sb_has_p(str(hd), tbl)):
                return True
            else:
                return xa_o2_body_mentions_spine(tail(e), stk, tbl)
        elif pairp(hd):
            return xa_o2_body_mentions_spine(tail(e), cons(hd, stk), tbl)
        else:
            return xa_o2_body_mentions_spine(tail(e), stk, tbl)
    elif (symbolp(e) and al_truthy(xa_sb_has_p(str(e), tbl))):
        return True
    else:
        return xa_o2_body_mentions_tbl_loop(stk, tbl)

# Fast O(AST) membership scan returning true if any symbol in `stk` appears as a key in `tbl`.
def xa_o2_body_mentions_tbl_loop(stk, tbl):
    if (stk is None):
        return None
    else:
        e = head(stk)
        rem = tail(stk)
        if pairp(e):
            return xa_o2_body_mentions_spine(e, rem, tbl)
        elif symbolp(e):
            if al_truthy(xa_sb_has_p(str(e), tbl)):
                return True
            else:
                return xa_o2_body_mentions_tbl_loop(rem, tbl)
        else:
            return xa_o2_body_mentions_tbl_loop(rem, tbl)

# Explicit-stack single-pass bitmask scan of a function body for FBIP eligibility:
# bit 0 = self-call `fname`, bit 1 = `cons`, bit 2 = vector-set/`put`/`axpy`, bit 3 = `map-put`/`put`, bit 4 = `reverse`.
# Walks all sub-forms without skipping `quote`/`__xa_vec_lit` heads so executable `(case k (quote ...))` /
# `(let ((quote ...)))` forms are never missed; exact FBIP verifiers run next on matching candidates.
def xa_o2_fbip_body_mask_loop(stk, fname, mask):
    if ((stk is None) or al_num_eq(mask, 31)):
        return mask
    else:
        e = head(stk)
        rem = tail(stk)
        if (pairp(e) is None):
            return xa_o2_fbip_body_mask_loop(rem, fname, mask)
        else:
            hd = head(e)
            if symbolp(hd):
                hn = str(hd)
                m1 = ((mask | 1) if al_equal(hn, fname) else mask)
                m2 = ((m1 | 2) if al_equal(hn, "cons") else ((m1 | 12) if al_equal(hn, "put") else ((m1 | 8) if al_equal(hn, "map-put") else ((m1 | 16) if al_equal(hn, "reverse") else ((m1 | 4) if (al_equal(hn, "i64-vec-set") or
                    al_equal(hn, "vec-set") or
                    al_equal(hn, "f64-vec-set") or
                    al_equal(hn, "f32-vec-set") or
                    al_equal(hn, "i32-vec-set") or
                    al_equal(hn, "u8-vec-set") or
                    al_equal(hn, "u8-vec-set-u16") or
                    al_equal(hn, "u8-vec-set-u32") or
                    al_equal(hn, "u8-vec-set-u56") or
                    al_equal(hn, "f64-vec-axpy")) else m1)))))
                return xa_o2_fbip_body_mask_loop(cons(tail(e), rem), fname, m2)
            else:
                return xa_o2_fbip_body_mask_loop(cons(hd, cons(tail(e), rem)), fname, mask)

# Verifies an external call-site argument builds a freshly owned list spine (`nil`, `list`, or nested
# `cons` ending in fresh spine).
def xa_o2_fresh_spine_p(expr, shad, mod):
    if (expr is None):
        return True
    elif symbolp(expr):
        return (al_equal(str(expr), "nil") and al_bool((xa_sb_has_p("nil", shad) is None)))
    elif (pairp(expr) is None):
        return None
    else:
        hd = head(expr)
        if (symbolp(hd) is None):
            return None
        else:
            hn = str(hd)
            if al_equal(hn, "list"):
                return (
                    al_bool((xa_sb_has_p("list", shad) is None)) and
                    al_bool((xa_sb_get("list", xa_cmod_xcmfuns(mod)) is None))
                )
            elif al_equal(hn, "cons"):
                if ((xa_sb_has_p("cons", shad) is None) and
                    (xa_sb_get("cons", xa_cmod_xcmfuns(mod)) is None) and
                    pairp(tail(expr)) and
                    pairp(tail(tail(expr))) and
                    (tail(tail(tail(expr))) is None)):
                    return xa_o2_fresh_spine_p(nth(2, expr), shad, mod)
                else:
                    return None
            elif al_equal(hn, "quote"):
                return (
                    pairp(tail(expr)) and
                    (al_bool((nth(1, expr) is None)) and al_bool((tail(tail(expr)) is None)))
                )
            else:
                return None

# Intersects an external call site's fresh-spine proofs against a callee's FBIP linear-spine parameter flags.
def xa_o2_lin_merge_ext(args, flags, shad, mod, acc):
    if (flags is None):
        return reverse(acc)
    else:
        flg = head(flags)
        if al_equal(flg, 0):
            return xa_o2_lin_merge_ext(tail(args), tail(flags), shad, mod, cons(0, acc))
        elif al_truthy(xa_o2_fresh_spine_p(head(args), shad, mod)):
            return xa_o2_lin_merge_ext(tail(args), tail(flags), shad, mod, cons(1, acc))
        else:
            return xa_o2_lin_merge_ext(tail(args), tail(flags), shad, mod, cons(0, acc))

# Records a direct call site against the FBIP linear-spine table, marking escape on arity mismatch and
# skipping self-calls.
def xa_o2_lin_record_call(hname, args, curfn, shad, mod, tbl):
    hit = xa_sb_get(hname, tbl)
    if (hit is None):
        return tbl
    else:
        ent = tail(hit)
        if al_equal(nth(1, ent), 1):
            return tbl
        else:
            frec = tail(xa_sb_get(hname, xa_cmod_xcmfuns(mod)))
            if (not al_equal(xa_list_len(args), nth(1, frec))):
                return xa_fp_mark_escape(hname, tbl)
            elif al_equal(hname, curfn):
                return tbl
            else:
                nflags = xa_o2_lin_merge_ext(args, nth(2, ent), shad, mod, None)
                return xa_sb_put(hname, [1, 0, nflags], tbl)

# Explicit-stack call-site and escape scanner verifying all external callers pass fresh spines to FBIP
# linear-spine callees.
def xa_o2_lin_scan_loop(stk, curfn, mod, tbl):
    if (stk is None):
        return tbl
    else:
        top = head(stk)
        rem = tail(stk)
        expr = head(top)
        shad = tail(top)
        if symbolp(expr):
            nm = str(expr)
            if (xa_sb_has_p(nm, shad) is None):
                return xa_o2_lin_scan_loop(rem, curfn, mod, xa_fp_mark_escape(nm, tbl))
            else:
                return xa_o2_lin_scan_loop(rem, curfn, mod, tbl)
        elif (pairp(expr) is None):
            return xa_o2_lin_scan_loop(rem, curfn, mod, tbl)
        else:
            hd = head(expr)
            args = tail(expr)
            if (symbolp(hd) is None):
                return xa_o2_lin_scan_loop(xa_push_exprs_with(shad, rem, expr), curfn, mod, tbl)
            else:
                hn = str(hd)
                if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
                    return xa_o2_lin_scan_loop(rem, curfn, mod, tbl)
                elif al_equal(hn, "case"):
                    return xa_o2_lin_scan_loop(cons(cons(head(args), shad), xa_push_case_clauses(tail(args), shad, rem)), curfn, mod, tbl)
                elif al_equal(hn, "let"):
                    bnds = head(args)
                    s1 = xa_push_let_rhss(bnds, shad, rem)
                    nshad = xa_sym_set_add_list(xa_o2_let_bnd_names(bnds, None), shad)
                    return xa_o2_lin_scan_loop(xa_push_exprs_with(nshad, s1, tail(args)), curfn, mod, tbl)
                elif al_equal(hn, "let*"):
                    res = xa_o2_ord_push_letstar(head(args), shad, rem)
                    return xa_o2_lin_scan_loop(xa_push_exprs_with(head(res), tail(res), tail(args)), curfn, mod, tbl)
                elif al_equal(hn, "mv-let"):
                    s1 = cons(cons(nth(1, args), shad), rem)
                    nshad = xa_sym_set_add_list(head(args), shad)
                    return xa_o2_lin_scan_loop(xa_push_exprs_with(nshad, s1, tail(tail(args))), curfn, mod, tbl)
                elif al_equal(hn, "lambda"):
                    nshad = xa_sym_set_add_list(head(args), shad)
                    return xa_o2_lin_scan_loop(xa_push_exprs_with(nshad, rem, tail(args)), curfn, mod, tbl)
                elif al_equal(hn, "cond"):
                    return xa_o2_lin_scan_loop(xa_push_cond_clauses(args, shad, rem), curfn, mod, tbl)
                elif al_equal(hn, "__xa_setq"):
                    return xa_o2_lin_scan_loop(cons(cons(nth(1, args), shad), rem), curfn, mod, tbl)
                else:
                    tbl2 = (
                        xa_o2_lin_record_call(hn, args, curfn, shad, mod, tbl)
                        if (xa_sb_has_p(hn, shad) is None)
                        else tbl
                    )
                    return xa_o2_lin_scan_loop(xa_push_exprs_with(shad, rem, args), curfn, mod, tbl2)

# Scans every function body in the module to validate external callers of FBIP linear-spine candidates.
def xa_o2_lin_scan_defuns(names, mod, tbl):
    if (names is None):
        return tbl
    else:
        fn = head(names)
        frec = tail(xa_sb_get(fn, xa_cmod_xcmfuns(mod)))
        body = nth(3, frec)
        if (xa_o2_body_mentions_tbl_loop(body, tbl) is None):
            return xa_o2_lin_scan_defuns(tail(names), mod, tbl)
        else:
            shad0 = xa_sym_set_add_list(nth(2, frec), None)
            stk0 = xa_push_exprs_with(shad0, None, body)
            tbl2 = xa_o2_lin_scan_loop(stk0, fn, mod, tbl)
            return xa_o2_lin_scan_defuns(tail(names), mod, tbl2)

# Rejects FBIP linear-spine analysis module-wide if any user function redefines `car`, `cdr`, `cons`,
# `null`, or `pairp`.
def xa_o2_lin_ops_shadowed_p(funs):
    return (
        al_bool((not (xa_sb_get("car", funs) is None))) or
        (
            al_bool((not (xa_sb_get("cdr", funs) is None))) or
            (
                al_bool((not (xa_sb_get("cons", funs) is None))) or
                (
                    al_bool((not (xa_sb_get("null", funs) is None))) or
                    al_bool((not (xa_sb_get("pairp", funs) is None)))
                )
            )
        )
    )

# Collects parameter names whose finalized FBIP linear-ownership flag remained `1`.
def xa_o2_lin_collect_names(params, flags, acc):
    if (params is None):
        return reverse(acc)
    elif al_equal(head(flags), 1):
        return xa_o2_lin_collect_names(tail(params), tail(flags), cons(str(head(params)), acc))
    else:
        return xa_o2_lin_collect_names(tail(params), tail(flags), acc)

# Extracts proven linear-spine parameter name lists for called, non-escaped functions into the FBIP table.
def xa_o2_lin_finalize(names, funs, rawtbl, out):
    if (names is None):
        return out
    else:
        fn = head(names)
        hit = xa_sb_get(fn, rawtbl)
        if (hit is None):
            return xa_o2_lin_finalize(tail(names), funs, rawtbl, out)
        else:
            ent = tail(hit)
            if (al_equal(nth(0, ent), 1) and al_equal(nth(1, ent), 0)):
                params = nth(2, tail(xa_sb_get(fn, funs)))
                pnames = xa_o2_lin_collect_names(params, nth(2, ent), None)
                if (pnames is None):
                    return xa_o2_lin_finalize(tail(names), funs, rawtbl, out)
                else:
                    return xa_o2_lin_finalize(tail(names), funs, rawtbl, xa_sb_put(fn, pnames, out))
            else:
                return xa_o2_lin_finalize(tail(names), funs, rawtbl, out)

# Verifies an external argument expression allocates a fresh, unaliased vector (`vec`, `vec-make`, `(apply vec ...)`,
# `*-vec-make`/`from-list`/`set`/`add`/`scale`/`axpy`).
def xa_o2_fresh_vec_p(expr, shad, mod):
    uexpr = (
        nth(2, expr)
        if (pairp(expr) and
            symbolp(head(expr)) and
            al_equal(str(head(expr)), "__xa_uniq") and
            pairp(tail(tail(expr))))
        else expr
    )
    if ((pairp(uexpr) is None) or (symbolp(head(uexpr)) is None)):
        return None
    else:
        hn = str(head(uexpr))
        funs = xa_cmod_xcmfuns(mod)
        if ((not (xa_sb_has_p(hn, shad) is None)) or (not (xa_sb_get(hn, funs) is None))):
            return None
        else:
            argc = xa_list_len(tail(uexpr))
            if al_equal(hn, "vec"):
                return True
            elif (al_equal(hn, "apply") and (argc >= 2) and symbolp(nth(1, uexpr))):
                fnm = str(nth(1, uexpr))
                return (
                    al_equal(fnm, "__xa_b_vec") or
                    (
                        al_equal(fnm, "vec") and
                        (al_bool((xa_sb_has_p(fnm, shad) is None)) and al_bool((xa_sb_get(fnm, funs) is None)))
                    )
                )
            elif al_equal(argc, 1):
                return xa_str_in(
                    hn,
                    "i64-vec-from-list",
                    "f64-vec-from-list",
                    "f32-vec-from-list",
                    "i32-vec-from-list",
                    "u8-vec-from-list"
                )
            elif al_equal(argc, 2):
                return xa_str_in(
                    hn,
                    "vec-make",
                    "i64-vec-make",
                    "f64-vec-make",
                    "f64-vec-add",
                    "f64-vec-mul",
                    "f64-vec-scale",
                    "f32-vec-make",
                    "f32-vec-add",
                    "f32-vec-scale",
                    "i32-vec-make",
                    "i32-vec-add",
                    "u8-vec-make"
                )
            elif al_equal(argc, 3):
                return xa_str_in(
                    hn,
                    "i64-vec-set",
                    "vec-set",
                    "f64-vec-set",
                    "f64-vec-axpy",
                    "f32-vec-set",
                    "i32-vec-set",
                    "u8-vec-set",
                    "u8-vec-set-u16",
                    "u8-vec-set-u32",
                    "u8-vec-set-u56"
                )
            else:
                return None

# Pushes a sequence onto the FBIP flat-vector linear-ownership stack, forwarding `tail` only to the last form.
def xa_o2_vlin_push_seq(xs, tail_2, active, shad, stk):
    if (xs is None):
        return stk
    elif (tail(xs) is None):
        return cons([head(xs), tail_2, active, shad], stk)
    else:
        return xa_o2_vlin_push_seq(tail(xs), tail_2, active, shad, cons([head(xs), None, active, shad], stk))

# Pushes non-tail expressions onto the FBIP flat-vector linear-ownership stack.
def xa_o2_vlin_push_nontail(xs, active, shad, stk):
    if (xs is None):
        return stk
    else:
        return xa_o2_vlin_push_nontail(tail(xs), active, shad, cons([head(xs), None, active, shad], stk))

# Pushes all self-TCO arguments except flat-vector parameter `k` as non-tail non-escape checks.
def xa_o2_vlin_push_other_args(args, idx, k, active, shad, stk):
    if (args is None):
        return stk
    elif al_equal(idx, k):
        return xa_o2_vlin_push_other_args(tail(args), (idx + 1), k, active, shad, stk)
    else:
        return xa_o2_vlin_push_other_args(tail(args), (idx + 1), k, active, shad, cons([head(args), None, active, shad], stk))

# Validates and pushes `cond` tests (non-tail) and clause bodies onto the FBIP flat-vector linearity stack.
def xa_o2_vlin_push_cond(cls, tail_2, active, shad, stk):
    if (cls is None):
        return cons(True, stk)
    else:
        cl = head(cls)
        if (pairp(cl) is None):
            return None
        else:
            s1 = (xa_o2_vlin_push_seq(tail(cl), tail_2, active, shad, stk) if pairp(tail(cl)) else stk)
            return xa_o2_vlin_push_cond(tail(cls), tail_2, active, shad, cons([head(cl), None, active, shad], s1))

# Validates and pushes `case` clause bodies onto the FBIP flat-vector linearity stack.
def xa_o2_vlin_push_case(cls, tail_2, active, shad, stk):
    if (cls is None):
        return cons(True, stk)
    else:
        cl = head(cls)
        if (pairp(cl) is None):
            return None
        else:
            return xa_o2_vlin_push_case(tail(cls), tail_2, active, shad, xa_o2_vlin_push_seq(tail(cl), tail_2, active, shad, stk))

# Verifies `let` bindings have bare symbol binders before FBIP flat-vector linearity analysis.
def xa_o2_vlin_let_bnds_ok_p(bnds):
    if (bnds is None):
        return True
    else:
        b = head(bnds)
        if (pairp(b) and symbolp(head(b)) and pairp(tail(b))):
            return xa_o2_vlin_let_bnds_ok_p(tail(bnds))
        else:
            return None

# Sequentially queues `let*` RHSs and tracks shadowing of the active FBIP flat-vector variable.
def xa_o2_vlin_letstar_step(bnds, lbody, tail_2, active, shad, rem):
    if (bnds is None):
        return cons(True, xa_o2_vlin_push_seq(lbody, tail_2, active, shad, rem))
    else:
        b0 = head(bnds)
        if ((pairp(b0) is None) or (symbolp(head(b0)) is None) or (pairp(tail(b0)) is None)):
            return None
        else:
            v0 = str(head(b0))
            nact = (None if (al_truthy(active) and al_equal(v0, active)) else active)
            nshad = xa_avl_put(v0, True, shad)
            return xa_o2_vlin_letstar_step(tail(bnds), lbody, tail_2, nact, nshad, cons([nth(1, b0), None, active, shad], rem))

# Whitelist of non-escaping vector reads (`*-vec-len`/`sum`/`ref`/`dot`/`find`/`p`, `at`, `len`) allowed on
# an active FBIP vector.
def xa_o2_vlin_safe_read_push(hn, args, active, shad, funs, rem):
    if ((not (xa_sb_has_p(hn, shad) is None)) or (not (xa_sb_get(hn, funs) is None))):
        return None
    else:
        argc = xa_list_len(args)
        if al_equal(argc, 1):
            if (al_truthy(xa_str_in(
                    hn,
                    "i64-vec-len",
                    "i64-vec-sum",
                    "vec-len",
                    "f64-vec-len",
                    "f64-vec-sum",
                    "f64-vecp",
                    "f32-vec-len",
                    "f32-vec-sum",
                    "f32-vecp",
                    "i32-vec-len",
                    "i32-vec-sum",
                    "i32-vecp",
                    "u8-vec-len",
                    "u8-vec-sum",
                    "u8-vecp",
                    "len",
                    "vecp",
                    "i64-vecp"
                )) and
                al_truthy(xa_o2_is_var_p(head(args), active))):
                return cons(True, rem)
            else:
                return None
        elif al_equal(argc, 2):
            if al_truthy(xa_str_in(
                hn,
                "i64-vec-ref",
                "vec-ref",
                "f64-vec-ref",
                "f32-vec-ref",
                "i32-vec-ref",
                "u8-vec-ref",
                "u8-vec-u16-at",
                "u8-vec-u32-at",
                "u8-vec-u56-at",
                "at"
            )):
                if al_truthy(xa_o2_is_var_p(head(args), active)):
                    return cons(True, cons([nth(1, args), None, active, shad], rem))
                else:
                    return None
            elif al_truthy(xa_str_in(hn, "f64-vec-dot", "f32-vec-dot", "i32-vec-dot")):
                a0 = head(args)
                a1 = nth(1, args)
                if al_truthy(xa_o2_is_var_p(a0, active)):
                    if al_truthy(xa_o2_is_var_p(a1, active)):
                        return cons(True, rem)
                    else:
                        return cons(True, cons([a1, None, active, shad], rem))
                elif al_truthy(xa_o2_is_var_p(a1, active)):
                    return cons(True, cons([a0, None, active, shad], rem))
                else:
                    return None
            else:
                return None
        elif (al_equal(argc, 3) and
            al_equal(hn, "u8-vec-find") and
            al_truthy(xa_o2_is_var_p(head(args), active))):
            return cons(True, cons([nth(1, args), None, active, shad], cons([nth(2, args), None, active, shad], rem)))
        elif (al_equal(argc, 5) and al_equal(hn, "u8-vec-eq-range")):
            a0 = head(args)
            a2 = nth(2, args)
            o1 = [nth(1, args), None, active, shad]
            o3 = [nth(3, args), None, active, shad]
            o4 = [nth(4, args), None, active, shad]
            base = cons(o1, cons(o3, cons(o4, rem)))
            if al_truthy(xa_o2_is_var_p(a0, active)):
                if al_truthy(xa_o2_is_var_p(a2, active)):
                    return cons(True, base)
                else:
                    return cons(True, cons([a2, None, active, shad], base))
            elif al_truthy(xa_o2_is_var_p(a2, active)):
                return cons(True, cons([a0, None, active, shad], base))
            else:
                return None
        else:
            return None

# Recognizes pass-through (`0`) or in-place updatable (`1`: `*-vec-set`, `put`, `f64-vec-axpy`) self-TCO
# arguments for flat-vector FBIP.
def xa_o2_vlin_self_arg_k(ak, active, shad, funs):
    if al_truthy(xa_o2_is_var_p(ak, active)):
        return cons(0, None)
    elif ((pairp(ak) is None) or (symbolp(head(ak)) is None)):
        return None
    else:
        op = str(head(ak))
        args = tail(ak)
        if ((not (xa_sb_has_p(op, shad) is None)) or (not (xa_sb_get(op, funs) is None))):
            return None
        elif (not al_equal(xa_list_len(args), 3)):
            return None
        elif (al_equal(op, "i64-vec-set") or
            al_equal(op, "vec-set") or
            al_equal(op, "f64-vec-set") or
            al_equal(op, "put") or
            al_equal(op, "f32-vec-set") or
            al_equal(op, "i32-vec-set") or
            al_equal(op, "u8-vec-set") or
            al_equal(op, "u8-vec-set-u16") or
            al_equal(op, "u8-vec-set-u32") or
            al_equal(op, "u8-vec-set-u56")):
            if al_truthy(xa_o2_is_var_p(head(args), active)):
                return cons(1, [nth(1, args), nth(2, args)])
            else:
                return None
        elif (al_equal(op, "f64-vec-axpy") and al_truthy(xa_o2_is_var_p(nth(2, args), active))):
            return cons(1, [head(args), nth(1, args)])
        else:
            return None

# Explicit-stack FBIP flat-vector linearity checker proving a vector parameter never escapes and has an
# in-place self-TCO update.
def xa_o2_vlin_loop(stk, fname, arity, k, funs, has_reuse):
    if (stk is None):
        return has_reuse
    else:
        it = head(stk)
        rem = tail(stk)
        expr = nth(0, it)
        tail_2 = nth(1, it)
        active = nth(2, it)
        shad = nth(3, it)
        if symbolp(expr):
            if (al_truthy(active) and al_equal(str(expr), active)):
                if al_truthy(tail_2):
                    return xa_o2_vlin_loop(rem, fname, arity, k, funs, has_reuse)
                else:
                    return None
            else:
                return xa_o2_vlin_loop(rem, fname, arity, k, funs, has_reuse)
        elif (pairp(expr) is None):
            return xa_o2_vlin_loop(rem, fname, arity, k, funs, has_reuse)
        else:
            hd = head(expr)
            args = tail(expr)
            if (symbolp(hd) is None):
                return xa_o2_vlin_loop(xa_o2_vlin_push_nontail(expr, active, shad, rem), fname, arity, k, funs, has_reuse)
            else:
                hn = str(hd)
                if (al_truthy(active) and al_equal(hn, active)):
                    return None
                elif (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
                    return xa_o2_vlin_loop(rem, fname, arity, k, funs, has_reuse)
                elif al_equal(hn, "with-arena"):
                    if (al_truthy(active) and al_truthy(xa_exprs_use_var_p(args, active))):
                        return None
                    else:
                        return xa_o2_vlin_loop(xa_o2_vlin_push_nontail(args, None, shad, rem), fname, arity, k, funs, has_reuse)
                elif al_equal(hn, "__xa_uniq"):
                    return xa_o2_vlin_loop((cons([nth(1, args), tail_2, active, shad], rem) if pairp(tail(args)) else rem), fname, arity, k, funs, has_reuse)
                elif al_equal(hn, "if"):
                    argc = xa_list_len(args)
                    if al_equal(argc, 2):
                        s1 = cons([nth(1, args), tail_2, active, shad], rem)
                        return xa_o2_vlin_loop(cons([head(args), None, active, shad], s1), fname, arity, k, funs, has_reuse)
                    elif al_equal(argc, 3):
                        s1 = cons([nth(2, args), tail_2, active, shad], rem)
                        s2 = cons([nth(1, args), tail_2, active, shad], s1)
                        return xa_o2_vlin_loop(cons([head(args), None, active, shad], s2), fname, arity, k, funs, has_reuse)
                    else:
                        return xa_o2_vlin_loop(xa_o2_vlin_push_nontail(args, active, shad, rem), fname, arity, k, funs, has_reuse)
                elif (al_equal(hn, "and") or al_equal(hn, "or") or al_equal(hn, "progn")):
                    return xa_o2_vlin_loop(xa_o2_vlin_push_seq(args, tail_2, active, shad, rem), fname, arity, k, funs, has_reuse)
                elif al_equal(hn, "cond"):
                    cr = xa_o2_vlin_push_cond(args, tail_2, active, shad, rem)
                    if (cr is None):
                        return None
                    else:
                        return xa_o2_vlin_loop(tail(cr), fname, arity, k, funs, has_reuse)
                elif al_equal(hn, "case"):
                    if ((pairp(args) is None) or (pairp(tail(args)) is None)):
                        return None
                    else:
                        cr = xa_o2_vlin_push_case(tail(args), tail_2, active, shad, cons([head(args), None, active, shad], rem))
                        if (cr is None):
                            return None
                        else:
                            return xa_o2_vlin_loop(tail(cr), fname, arity, k, funs, has_reuse)
                elif al_equal(hn, "let"):
                    if ((pairp(args) is None) or
                        (pairp(tail(args)) is None) or
                        (xa_o2_vlin_let_bnds_ok_p(head(args)) is None)):
                        return None
                    else:
                        bnds = head(args)
                        nact = (None if (al_truthy(active) and al_truthy(xa_euv_bnds_has_p(bnds, active))) else active)
                        nshad = xa_sym_set_add_list(xa_let_bind_names(bnds, None), shad)
                        s1 = xa_o2_vlin_push_seq(tail(args), tail_2, nact, nshad, rem)
                        return xa_o2_vlin_loop(xa_o2_vlin_push_nontail(xa_o2_collect_rhss(bnds, None), active, shad, s1), fname, arity, k, funs, has_reuse)
                elif al_equal(hn, "let*"):
                    if ((pairp(args) is None) or (pairp(tail(args)) is None)):
                        return None
                    else:
                        lr = xa_o2_vlin_letstar_step(head(args), tail(args), tail_2, active, shad, rem)
                        if (lr is None):
                            return None
                        else:
                            return xa_o2_vlin_loop(tail(lr), fname, arity, k, funs, has_reuse)
                elif al_equal(hn, "mv-let"):
                    if ((pairp(args) is None) or (pairp(tail(args)) is None) or (pairp(tail(tail(args))) is None)):
                        return None
                    else:
                        nact = (
                            None
                            if (al_truthy(active) and al_truthy(xa_euv_sym_in_list_p(head(args), active)))
                            else active
                        )
                        nshad = xa_sym_set_add_list(head(args), shad)
                        s1 = xa_o2_vlin_push_seq(tail(tail(args)), tail_2, nact, nshad, rem)
                        return xa_o2_vlin_loop(cons([nth(1, args), None, active, shad], s1), fname, arity, k, funs, has_reuse)
                elif al_equal(hn, "lambda"):
                    if ((pairp(args) is None) or
                        (al_truthy(active) and
                            (not al_truthy(xa_euv_sym_in_list_p(head(args), active))) and
                            al_truthy(xa_exprs_use_var_p(tail(args), active)))):
                        return None
                    else:
                        nshad = xa_sym_set_add_list(head(args), shad)
                        return xa_o2_vlin_loop(xa_o2_vlin_push_nontail(tail(args), None, nshad, rem), fname, arity, k, funs, has_reuse)
                elif al_equal(hn, "__xa_setq"):
                    if ((pairp(args) is None) or (symbolp(head(args)) is None) or (pairp(tail(args)) is None)):
                        return None
                    elif (al_truthy(active) and al_equal(str(head(args)), active)):
                        return None
                    else:
                        return xa_o2_vlin_loop(cons([nth(1, args), None, active, shad], rem), fname, arity, k, funs, has_reuse)
                else:
                    sr = (xa_o2_vlin_safe_read_push(hn, args, active, shad, funs, rem) if al_truthy(active) else None)
                    if (al_bool((sr is None)) is None):
                        return xa_o2_vlin_loop(tail(sr), fname, arity, k, funs, has_reuse)
                    elif (al_equal(hn, fname) and (xa_sb_has_p(hn, shad) is None)):
                        if ((tail_2 is None) or (active is None) or (not al_equal(xa_list_len(args), arity))):
                            return None
                        else:
                            akres = xa_o2_vlin_self_arg_k(nth(k, args), active, shad, funs)
                            if (akres is None):
                                return None
                            else:
                                kind = head(akres)
                                nreuse = (True if al_equal(kind, 1) else has_reuse)
                                s1 = xa_o2_vlin_push_other_args(args, 0, k, active, shad, rem)
                                s2 = (s1 if al_equal(kind, 0) else xa_o2_vlin_push_nontail(tail(akres), active, shad, s1))
                                return xa_o2_vlin_loop(s2, fname, arity, k, funs, nreuse)
                    else:
                        return xa_o2_vlin_loop(xa_o2_vlin_push_nontail(args, active, shad, rem), fname, arity, k, funs, has_reuse)

# Verifies whether parameter `k` of a function satisfies FBIP flat-vector linear ownership across its body.
def xa_o2_check_vlin_body(fname, arity, k, pname, params, body, funs):
    shad0 = xa_sym_set_add_list(params, None)
    return xa_o2_vlin_loop(xa_o2_vlin_push_seq(body, True, pname, shad0, None), fname, arity, k, funs, None)

# Computes initial per-parameter FBIP flat-vector candidate flags for unmutated, uncaptured parameters.
def xa_o2_vlin_init_flags(fname, arity, params, idx, allparams, body, mset, cset, has1, funs, acc):
    if (params is None):
        if al_truthy(has1):
            return cons(True, reverse(acc))
        else:
            return None
    else:
        pn = str(head(params))
        ok = (
            (
                xa_o2_check_vlin_body(fname, arity, idx, pn, allparams, body, funs)
                if (xa_sb_has_p(pn, cset) is None)
                else None
            )
            if (xa_sb_has_p(pn, mset) is None)
            else None
        )
        flg = (1 if al_truthy(ok) else 0)
        nh = (True if al_truthy(ok) else has1)
        return xa_o2_vlin_init_flags(fname, arity, tail(params), (idx + 1), allparams, body, mset, cset, nh, funs, cons(flg, acc))

# Intersects an external call site's fresh-vector proofs against a callee's flat-vector FBIP parameter flags.
def xa_o2_vlin_merge_ext(args, flags, shad, mod, acc):
    if (flags is None):
        return reverse(acc)
    else:
        flg = head(flags)
        if al_equal(flg, 0):
            return xa_o2_vlin_merge_ext(tail(args), tail(flags), shad, mod, cons(0, acc))
        elif al_truthy(xa_o2_fresh_vec_p(head(args), shad, mod)):
            return xa_o2_vlin_merge_ext(tail(args), tail(flags), shad, mod, cons(1, acc))
        else:
            return xa_o2_vlin_merge_ext(tail(args), tail(flags), shad, mod, cons(0, acc))

# Intersects self-call arguments against flat-vector FBIP flags, accepting fresh vectors or unshadowed
# parameter pass-through/in-place updates.
def xa_o2_vlin_merge_self(args, params, flags, shad, lshad, mod, acc):
    if (flags is None):
        return reverse(acc)
    else:
        flg = head(flags)
        a0 = head(args)
        pn = str(head(params))
        if al_equal(flg, 0):
            return xa_o2_vlin_merge_self(tail(args), tail(params), tail(flags), shad, lshad, mod, cons(0, acc))
        elif (al_truthy(xa_o2_fresh_vec_p(a0, shad, mod)) or
            ((xa_sb_has_p(pn, lshad) is None) and
                (not (xa_o2_vlin_self_arg_k(a0, pn, shad, xa_cmod_xcmfuns(mod)) is None)))):
            return xa_o2_vlin_merge_self(tail(args), tail(params), tail(flags), shad, lshad, mod, cons(1, acc))
        else:
            return xa_o2_vlin_merge_self(tail(args), tail(params), tail(flags), shad, lshad, mod, cons(0, acc))

# Records a direct call site against the flat-vector FBIP table, marking escape on arity mismatch and
# validating both external and self-calls.
def xa_o2_vlin_record_call(hname, args, curfn, shad, lshad, mod, tbl):
    hit = xa_sb_get(hname, tbl)
    if (hit is None):
        return tbl
    else:
        ent = tail(hit)
        if al_equal(nth(1, ent), 1):
            return tbl
        else:
            frec = tail(xa_sb_get(hname, xa_cmod_xcmfuns(mod)))
            if (not al_equal(xa_list_len(args), nth(1, frec))):
                return xa_fp_mark_escape(hname, tbl)
            elif al_equal(hname, curfn):
                nflags = xa_o2_vlin_merge_self(args, nth(2, frec), nth(2, ent), shad, lshad, mod, None)
                return xa_sb_put(hname, [nth(0, ent), 0, nflags], tbl)
            else:
                nflags = xa_o2_vlin_merge_ext(args, nth(2, ent), shad, mod, None)
                return xa_sb_put(hname, [1, 0, nflags], tbl)

# Explicit-stack call-site and escape scanner verifying all callers pass fresh or linear vectors to
# flat-vector FBIP callees.
def xa_o2_vlin_scan_loop(stk, curfn, mod, tbl):
    if (stk is None):
        return tbl
    else:
        top = head(stk)
        rem = tail(stk)
        expr = nth(0, top)
        shad = nth(1, top)
        lshad = nth(2, top)
        if symbolp(expr):
            nm = str(expr)
            if (xa_sb_has_p(nm, shad) is None):
                return xa_o2_vlin_scan_loop(rem, curfn, mod, xa_fp_mark_escape(nm, tbl))
            else:
                return xa_o2_vlin_scan_loop(rem, curfn, mod, tbl)
        elif (pairp(expr) is None):
            return xa_o2_vlin_scan_loop(rem, curfn, mod, tbl)
        else:
            hd = head(expr)
            args = tail(expr)
            if (symbolp(hd) is None):
                return xa_o2_vlin_scan_loop(xa_o2_rlin_push3(expr, shad, lshad, rem), curfn, mod, tbl)
            else:
                __xar_case_k = hd
                if al_equal(__xar_case_k, sym("quote")):
                    return xa_o2_vlin_scan_loop(rem, curfn, mod, tbl)
                elif al_equal(__xar_case_k, sym("case")):
                    return xa_o2_vlin_scan_loop(cons([head(args), shad, lshad], xa_o2_rlin_push_case3(tail(args), shad, lshad, rem)), curfn, mod, tbl)
                elif al_equal(__xar_case_k, sym("let")):
                    bnds = head(args)
                    s1 = xa_o2_rlin_push_rhss3(bnds, shad, lshad, rem)
                    bnames = xa_o2_let_bnd_names(bnds, None)
                    nshad = xa_sym_set_add_list(bnames, shad)
                    nlshad = xa_sym_set_add_list(bnames, lshad)
                    return xa_o2_vlin_scan_loop(xa_o2_rlin_push3(tail(args), nshad, nlshad, s1), curfn, mod, tbl)
                elif al_equal(__xar_case_k, sym("let*")):
                    res = xa_o2_rlin_scan_letstar(head(args), shad, lshad, rem)
                    return xa_o2_vlin_scan_loop(xa_o2_rlin_push3(tail(args), nth(0, res), nth(1, res), nth(2, res)), curfn, mod, tbl)
                elif al_equal(__xar_case_k, sym("mv-let")):
                    s1 = cons([nth(1, args), shad, lshad], rem)
                    nshad = xa_sym_set_add_list(head(args), shad)
                    nlshad = xa_sym_set_add_list(head(args), lshad)
                    return xa_o2_vlin_scan_loop(xa_o2_rlin_push3(tail(tail(args)), nshad, nlshad, s1), curfn, mod, tbl)
                elif al_equal(__xar_case_k, sym("lambda")):
                    nshad = xa_sym_set_add_list(head(args), shad)
                    nlshad = xa_sym_set_add_list(head(args), lshad)
                    return xa_o2_vlin_scan_loop(xa_o2_rlin_push3(tail(args), nshad, nlshad, rem), curfn, mod, tbl)
                elif al_equal(__xar_case_k, sym("cond")):
                    return xa_o2_vlin_scan_loop(xa_o2_rlin_push_cond3(args, shad, lshad, rem), curfn, mod, tbl)
                else:
                    hn = str(hd)
                    if ((al_len(hn) > 0) and al_num_eq(al_at(hn, 0), 95)):
                        if al_equal(hn, "__xa_vec_lit"):
                            return xa_o2_vlin_scan_loop(rem, curfn, mod, tbl)
                        elif al_equal(hn, "__xa_setq"):
                            return xa_o2_vlin_scan_loop(cons([nth(1, args), shad, lshad], rem), curfn, mod, tbl)
                        else:
                            tbl2 = (
                                xa_o2_vlin_record_call(hn, args, curfn, shad, lshad, mod, tbl)
                                if (xa_sb_has_p(hn, shad) is None)
                                else tbl
                            )
                            return xa_o2_vlin_scan_loop(xa_o2_rlin_push3(args, shad, lshad, rem), curfn, mod, tbl2)
                    else:
                        tbl2 = (
                            xa_o2_vlin_record_call(hn, args, curfn, shad, lshad, mod, tbl)
                            if (xa_sb_has_p(hn, shad) is None)
                            else tbl
                        )
                        return xa_o2_vlin_scan_loop(xa_o2_rlin_push3(args, shad, lshad, rem), curfn, mod, tbl2)

# Scans every function body in the module to validate callers of flat-vector FBIP candidates.
def xa_o2_vlin_scan_defuns(names, mod, tbl):
    if (names is None):
        return tbl
    else:
        fn = head(names)
        frec = tail(xa_sb_get(fn, xa_cmod_xcmfuns(mod)))
        body = nth(3, frec)
        if (xa_o2_body_mentions_tbl_loop(body, tbl) is None):
            return xa_o2_vlin_scan_defuns(tail(names), mod, tbl)
        else:
            shad0 = xa_sym_set_add_list(nth(2, frec), None)
            stk0 = xa_o2_rlin_push3(body, shad0, None, None)
            tbl2 = xa_o2_vlin_scan_loop(stk0, fn, mod, tbl)
            return xa_o2_vlin_scan_defuns(tail(names), mod, tbl2)

# Extracts the FBIP linear-spine (cons-list) ownership map from slot 0 of `lintbl`.
def xa_lintbl_cons(ltbl):
    if pairp(ltbl):
        return head(ltbl)
    else:
        return None

# Extracts the FBIP flat-vector ownership map from slot 1 of `lintbl`.
def xa_lintbl_vec(ltbl):
    if (pairp(ltbl) and pairp(tail(ltbl))):
        return head(tail(ltbl))
    else:
        return None

# Extracts the FBIP HAMT map ownership map from slot 2 of `lintbl`.
def xa_lintbl_map(ltbl):
    if (pairp(ltbl) and pairp(tail(ltbl)) and pairp(tail(tail(ltbl)))):
        return head(tail(tail(ltbl)))
    else:
        return None

# Extracts the FBIP in-place `reverse` ownership map (`rlin`) from slot 3 of `lintbl`.
def xa_lintbl_rev(ltbl):
    if (pairp(ltbl) and
        pairp(tail(ltbl)) and
        pairp(tail(tail(ltbl))) and
        pairp(tail(tail(tail(ltbl))))):
        return head(tail(tail(tail(ltbl))))
    else:
        return None

# Extracts the non-allocating function set (`noalloc`) from slot 4 of `lintbl`.
def xa_lintbl_noalloc(ltbl):
    if (pairp(ltbl) and
        pairp(tail(ltbl)) and
        pairp(tail(tail(ltbl))) and
        pairp(tail(tail(tail(ltbl)))) and
        pairp(tail(tail(tail(tail(ltbl)))))):
        return head(tail(tail(tail(tail(ltbl)))))
    else:
        return None

# Extracts the total/trap-free pure function set (`totaltbl`) from slot 5 of `lintbl`.
def xa_lintbl_total(lt):
    return xa_nth_safe(5, lt)

# Extracts the inter-procedural bounds-check-elimination table (`bcetbl`) from slot 6 of `lintbl`.
def xa_lintbl_bce(lt):
    return xa_nth_safe(6, lt)

# Extracts proven linear-ownership parameter name lists for called, non-escaped functions (shared by `vlin`
# and `rlin`).
def xa_o2_vlin_finalize(names, funs, rawtbl, out):
    if (names is None):
        return out
    else:
        fn = head(names)
        hit = xa_sb_get(fn, rawtbl)
        if (hit is None):
            return xa_o2_vlin_finalize(tail(names), funs, rawtbl, out)
        else:
            ent = tail(hit)
            if (al_equal(nth(0, ent), 1) and al_equal(nth(1, ent), 0)):
                params = nth(2, tail(xa_sb_get(fn, funs)))
                pnames = xa_o2_lin_collect_names(params, nth(2, ent), None)
                if (pnames is None):
                    return xa_o2_vlin_finalize(tail(names), funs, rawtbl, out)
                else:
                    return xa_o2_vlin_finalize(tail(names), funs, rawtbl, xa_sb_put(fn, pnames, out))
            else:
                return xa_o2_vlin_finalize(tail(names), funs, rawtbl, out)

# Verifies an external call-site argument allocates a fresh empty map (`make-map` or `map`).
def xa_o2_fresh_map_p(expr, shad, mod):
    uexpr = (
        nth(2, expr)
        if (pairp(expr) and
            symbolp(head(expr)) and
            al_equal(str(head(expr)), "__xa_uniq") and
            pairp(tail(tail(expr))))
        else expr
    )
    if ((pairp(uexpr) is None) or (symbolp(head(uexpr)) is None) or (not (tail(uexpr) is None))):
        return None
    else:
        hn = str(head(uexpr))
        funs = xa_cmod_xcmfuns(mod)
        if ((not (xa_sb_has_p(hn, shad) is None)) or (not (xa_sb_get(hn, funs) is None))):
            return None
        else:
            return (al_equal(hn, "make-map") or al_equal(hn, "map"))

# Pushes a sequence onto the FBIP HAMT map linearity stack, forwarding `tail` only to the final expression.
def xa_o2_mlin_push_seq(xs, tail_2, active, shad, canread, stk):
    if (xs is None):
        return stk
    elif (tail(xs) is None):
        return cons([head(xs), tail_2, active, shad, canread], stk)
    else:
        return xa_o2_mlin_push_seq(tail(xs), tail_2, active, shad, canread, cons([head(xs), None, active, shad, canread], stk))

# Pushes non-tail expressions onto the FBIP HAMT map linearity stack.
def xa_o2_mlin_push_nontail(xs, active, shad, canread, stk):
    if (xs is None):
        return stk
    else:
        return xa_o2_mlin_push_nontail(tail(xs), active, shad, canread, cons([head(xs), None, active, shad, canread], stk))

# Allows returning the active HAMT map at most once inside a tail `(values ...)` form without aliasing.
def xa_o2_mlin_push_values(args, active, shad, stk, seen):
    if (args is None):
        return stk
    else:
        a = head(args)
        if ((seen is None) and al_truthy(xa_o2_is_var_p(a, active))):
            return xa_o2_mlin_push_values(tail(args), active, shad, cons([a, True, active, shad, True], stk), True)
        else:
            return xa_o2_mlin_push_values(tail(args), active, shad, cons([a, None, active, shad, True], stk), seen)

# Pushes non-linear self-TCO arguments with `canread=nil` so the map cannot be read or leaked in sibling args.
def xa_o2_mlin_push_other_args(args, idx, k, active, shad, stk):
    if (args is None):
        return stk
    elif al_equal(idx, k):
        return xa_o2_mlin_push_other_args(tail(args), (idx + 1), k, active, shad, stk)
    else:
        return xa_o2_mlin_push_other_args(tail(args), (idx + 1), k, active, shad, cons([head(args), None, active, shad, None], stk))

# Validates and pushes `cond` tests (non-tail) and clause bodies onto the FBIP HAMT map linearity stack.
def xa_o2_mlin_push_cond(cls, tail_2, active, shad, canread, stk):
    if (cls is None):
        return cons(True, stk)
    else:
        cl = head(cls)
        if (pairp(cl) is None):
            return None
        else:
            s1 = (xa_o2_mlin_push_seq(tail(cl), tail_2, active, shad, canread, stk) if pairp(tail(cl)) else stk)
            return xa_o2_mlin_push_cond(tail(cls), tail_2, active, shad, canread, cons([head(cl), None, active, shad, canread], s1))

# Validates and pushes `case` clause bodies onto the FBIP HAMT map linearity stack.
def xa_o2_mlin_push_case(cls, tail_2, active, shad, canread, stk):
    if (cls is None):
        return cons(True, stk)
    else:
        cl = head(cls)
        if (pairp(cl) is None):
            return None
        else:
            return xa_o2_mlin_push_case(tail(cls), tail_2, active, shad, canread, xa_o2_mlin_push_seq(tail(cl), tail_2, active, shad, canread, stk))

# Sequentially queues `let*` RHSs and tracks shadowing of the active FBIP HAMT map parameter.
def xa_o2_mlin_letstar_step(bnds, lbody, tail_2, active, shad, canread, rem):
    if (bnds is None):
        return cons(True, xa_o2_mlin_push_seq(lbody, tail_2, active, shad, canread, rem))
    else:
        b0 = head(bnds)
        if ((pairp(b0) is None) or (symbolp(head(b0)) is None) or (pairp(tail(b0)) is None)):
            return None
        else:
            v0 = str(head(b0))
            nact = (None if (al_truthy(active) and al_equal(v0, active)) else active)
            nshad = xa_avl_put(v0, True, shad)
            return xa_o2_mlin_letstar_step(tail(bnds), lbody, tail_2, nact, nshad, canread, cons([nth(1, b0), None, active, shad, canread], rem))

# Whitelist of non-escaping map reads (`map-len`, `len`, `map-get`, `get`, `map-has`, `has`) allowed when
# `canread` is true.
def xa_o2_mlin_safe_read_push(hn, args, active, shad, funs, canread, rem):
    if ((canread is None) or
        (not (xa_sb_has_p(hn, shad) is None)) or
        (not (xa_sb_get(hn, funs) is None))):
        return None
    else:
        argc = xa_list_len(args)
        if al_equal(argc, 1):
            if ((al_equal(hn, "map-len") or al_equal(hn, "len")) and
                al_truthy(xa_o2_is_var_p(head(args), active))):
                return cons(True, rem)
            else:
                return None
        elif (al_equal(argc, 2) and
            (al_equal(hn, "map-get") or
                al_equal(hn, "get") or
                al_equal(hn, "map-has") or
                al_equal(hn, "has")) and
            al_truthy(xa_o2_is_var_p(head(args), active))):
            return cons(True, cons([nth(1, args), None, active, shad, None], rem))
        else:
            return None

# Explicit-stack walk of a self-call argument of an `-O2` linear candidate `active` over `(expr . shad)` items:
# accepts the parameter itself, an update chain on it (`mode` `'m`: `put`/`map-put` target slot 0; `'r`: the `cons`
# tail) and joins of those (`if`, catch-all `cond`/`case`, `let`/`let*`, `progn`, diverging arms). Returns
# `(kind . checks)`, kind 1 when some arm updates and 0 when every arm passes the parameter through, `checks` every
# other subexpression (tests, keys, values, binder right-hand sides, diverging arms) the caller's linearity scan
# proves never mentions `active`; nil when the argument has any other shape.
def xa_o2_join_arg_walk(stk, mode, active, funs, upd, checks):
    if (stk is None):
        return cons((1 if al_truthy(upd) else 0), checks)
    else:
        e = head(head(stk))
        sh = tail(head(stk))
        if symbolp(e):
            if al_truthy(xa_o2_is_var_p(e, active)):
                return xa_o2_join_arg_walk(tail(stk), mode, active, funs, upd, checks)
            else:
                return None
        elif (not (pairp(e) and symbolp(head(e)) and (not (head(e) is None)) and al_truthy(xa_proper_list_p(e)))):
            return None
        else:
            r = xa_o2_join_form_step(str(head(e)), tail(e), sh, mode, active, funs)
            if (r is None):
                return None
            else:
                return xa_o2_join_arg_walk(xa_append_fast(head(r), tail(stk)), mode, active, funs, (upd if al_truthy(upd) else nth(1, r)), xa_append_fast(nth(2, r), checks))

# One xa-o2-join-arg-walk step for the form `(hn . args)`: `(arms upd-p checks)`, or nil for a shape it rejects (a
# two-armed `if` or a `cond`/`case` without a catch-all falls through to nil, which is no linear value). `funs` is the
# module function table, or `'none` when unknown, in which case a shadowable `error` never counts as diverging.
def xa_o2_join_form_step(hn, args, sh, mode, active, funs):
    argc = xa_list_len(args)
    if al_equal(hn, "if"):
        if al_equal(argc, 3):
            return [[cons(nth(1, args), sh), cons(nth(2, args), sh)], None, [head(args)]]
        else:
            return None
    elif al_equal(hn, "progn"):
        if (argc > 0):
            return [[cons(xa_o2_join_last(args), sh)], None, xa_o2_join_butlast(args, None)]
        else:
            return None
    elif al_equal(hn, "cond"):
        return xa_o2_join_cond(args, sh, funs, None, None)
    elif al_equal(hn, "case"):
        if (argc > 1):
            return xa_o2_join_case(tail(args), sh, None, [head(args)])
        else:
            return None
    elif (al_equal(hn, "let") or al_equal(hn, "let*")):
        return xa_o2_join_let(args, sh, active)
    elif (al_equal(hn, "return-val") or al_equal(hn, "__xa_b_error")):
        return [None, None, args]
    elif (al_truthy(xa_sb_has_p(hn, sh)) or
        al_eq(funs, sym("none")) or
        (not (xa_sb_get(hn, funs) is None))):
        if (al_eq(mode, sym("r")) and
            al_equal(hn, "cons") and
            al_equal(argc, 2) and
            (xa_sb_has_p(hn, sh) is None)):
            return [[cons(nth(1, args), sh)], True, [head(args)]]
        else:
            return None
    elif (al_equal(hn, "error") or al_equal(hn, "__xa_contract_fail")):
        return [None, None, args]
    elif (al_eq(mode, sym("m")) and
        al_equal(argc, 3) and
        (al_equal(hn, "put") or al_equal(hn, "map-put"))):
        return [[cons(head(args), sh)], True, tail(args)]
    elif (al_eq(mode, sym("r")) and al_equal(argc, 2) and al_equal(hn, "cons")):
        return [[cons(nth(1, args), sh)], True, [head(args)]]
    else:
        return None

# `cond` step: every clause needs a body and the last test must be a catch-all, else nil. Returns the last body forms
# as arms and the tests plus the other body forms as checks.
def xa_o2_join_cond(cls, sh, funs, arms, checks):
    if (not (pairp(cls) and
        pairp(head(cls)) and
        al_truthy(xa_proper_list_p(head(cls))) and
        pairp(tail(head(cls))))):
        return None
    elif pairp(tail(cls)):
        return xa_o2_join_cond(tail(cls), sh, funs, cons(cons(xa_o2_join_last(tail(head(cls))), sh), arms), cons(head(head(cls)), xa_o2_join_butlast(tail(head(cls)), checks)))
    elif al_truthy(xa_typ_cond_catch_all_p(head(head(cls)), sh, (None if al_eq(funs, sym("none")) else funs))):
        return [
            cons(cons(xa_o2_join_last(tail(head(cls))), sh), arms),
            None,
            xa_o2_join_butlast(tail(head(cls)), checks)
        ]
    else:
        return None

# `case` step: every clause needs a body and the last head must be a `t`/`else` default, else nil. Clause keys are
# data, so only the key expression (already in `checks`) and the non-final body forms are checks.
def xa_o2_join_case(cls, sh, arms, checks):
    if (not (pairp(cls) and
        pairp(head(cls)) and
        al_truthy(xa_proper_list_p(head(cls))) and
        pairp(tail(head(cls))))):
        return None
    elif pairp(tail(cls)):
        return xa_o2_join_case(tail(cls), sh, cons(cons(xa_o2_join_last(tail(head(cls))), sh), arms), xa_o2_join_butlast(tail(head(cls)), checks))
    elif al_truthy(xa_case_is_def_head_p(head(head(cls)))):
        return [
            cons(cons(xa_o2_join_last(tail(head(cls))), sh), arms),
            None,
            xa_o2_join_butlast(tail(head(cls)), checks)
        ]
    else:
        return None

# `let`/`let*` step: the body's last form is the arm (its binders shadow operator names), the right-hand sides and
# the other body forms are checks; nil for a malformed binding or one that rebinds `active`.
def xa_o2_join_let(args, sh, active):
    if (pairp(args) and
        pairp(tail(args)) and
        al_truthy(xa_proper_list_p(head(args))) and
        al_truthy(xa_o2_join_bnds_ok_p(head(args), active))):
        nsh = xa_sym_set_add_list(xa_o2_let_bnd_names(head(args), None), sh)
        return [
            [cons(xa_o2_join_last(tail(args)), nsh)],
            None,
            xa_o2_collect_rhss(head(args), xa_o2_join_butlast(tail(args), None))
        ]
    else:
        return None

# True when every binding of a walked `let` is `(name rhs)` with a symbol name other than `active`.
def xa_o2_join_bnds_ok_p(bnds, active):
    if (bnds is None):
        return True
    elif (pairp(head(bnds)) and
        symbolp(head(head(bnds))) and
        (not (head(head(bnds)) is None)) and
        pairp(tail(head(bnds))) and
        (tail(tail(head(bnds))) is None) and
        (not al_truthy(xa_o2_is_var_p(head(head(bnds)), active)))):
        return xa_o2_join_bnds_ok_p(tail(bnds), active)
    else:
        return None

# Last element of a non-empty proper list.
def xa_o2_join_last(xs):
    if pairp(tail(xs)):
        return xa_o2_join_last(tail(xs))
    else:
        return head(xs)

# Every element but the last of a non-empty proper list, prepended in reverse onto `acc`.
def xa_o2_join_butlast(xs, acc):
    if pairp(tail(xs)):
        return xa_o2_join_butlast(tail(xs), cons(head(xs), acc))
    else:
        return acc

# Recognizes a pass-through (`0`) or in-place updating (`1`: a `map-put`/`put` chain) self-TCO argument for HAMT map
# FBIP, also through joins (xa-o2-join-arg-walk): `(kind . checks)`, `checks` being the expressions that may not
# mention the map, or nil.
def xa_o2_mlin_self_arg_k(ak, active, shad, funs):
    return xa_o2_join_arg_walk([cons(ak, shad)], sym("m"), active, funs, None, None)

# Explicit-stack FBIP HAMT map linearity checker proving a map parameter never aliases and has an in-place
# `map-put` self-TCO.
def xa_o2_mlin_loop(stk, fname, arity, k, funs, has_reuse):
    if (stk is None):
        return has_reuse
    else:
        it = head(stk)
        rem = tail(stk)
        expr = nth(0, it)
        tail_2 = nth(1, it)
        active = nth(2, it)
        shad = nth(3, it)
        canread = nth(4, it)
        if symbolp(expr):
            if (al_truthy(active) and al_equal(str(expr), active)):
                if (al_truthy(tail_2) and al_truthy(canread)):
                    return xa_o2_mlin_loop(rem, fname, arity, k, funs, has_reuse)
                else:
                    return None
            else:
                return xa_o2_mlin_loop(rem, fname, arity, k, funs, has_reuse)
        elif (pairp(expr) is None):
            return xa_o2_mlin_loop(rem, fname, arity, k, funs, has_reuse)
        else:
            hd = head(expr)
            args = tail(expr)
            if (symbolp(hd) is None):
                return xa_o2_mlin_loop(xa_o2_mlin_push_nontail(expr, active, shad, canread, rem), fname, arity, k, funs, has_reuse)
            else:
                hn = str(hd)
                if (al_truthy(active) and al_equal(hn, active)):
                    return None
                elif (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
                    return xa_o2_mlin_loop(rem, fname, arity, k, funs, has_reuse)
                elif al_equal(hn, "with-arena"):
                    if (al_truthy(active) and al_truthy(xa_exprs_use_var_p(args, active))):
                        return None
                    else:
                        return xa_o2_mlin_loop(xa_o2_mlin_push_nontail(args, None, shad, canread, rem), fname, arity, k, funs, has_reuse)
                elif al_equal(hn, "__xa_uniq"):
                    return xa_o2_mlin_loop((cons([nth(1, args), tail_2, active, shad, canread], rem) if pairp(tail(args)) else rem), fname, arity, k, funs, has_reuse)
                elif al_equal(hn, "if"):
                    argc = xa_list_len(args)
                    if al_equal(argc, 2):
                        s1 = cons([nth(1, args), tail_2, active, shad, canread], rem)
                        return xa_o2_mlin_loop(cons([head(args), None, active, shad, canread], s1), fname, arity, k, funs, has_reuse)
                    elif al_equal(argc, 3):
                        s1 = cons([nth(2, args), tail_2, active, shad, canread], rem)
                        s2 = cons([nth(1, args), tail_2, active, shad, canread], s1)
                        return xa_o2_mlin_loop(cons([head(args), None, active, shad, canread], s2), fname, arity, k, funs, has_reuse)
                    else:
                        return xa_o2_mlin_loop(xa_o2_mlin_push_nontail(args, active, shad, canread, rem), fname, arity, k, funs, has_reuse)
                elif (al_equal(hn, "and") or al_equal(hn, "or") or al_equal(hn, "progn")):
                    return xa_o2_mlin_loop(xa_o2_mlin_push_seq(args, tail_2, active, shad, canread, rem), fname, arity, k, funs, has_reuse)
                elif al_equal(hn, "values"):
                    if (al_truthy(tail_2) and al_truthy(active) and al_truthy(canread)):
                        return xa_o2_mlin_loop(xa_o2_mlin_push_values(args, active, shad, rem, None), fname, arity, k, funs, has_reuse)
                    else:
                        return xa_o2_mlin_loop(xa_o2_mlin_push_nontail(args, active, shad, canread, rem), fname, arity, k, funs, has_reuse)
                elif al_equal(hn, "cond"):
                    cr = xa_o2_mlin_push_cond(args, tail_2, active, shad, canread, rem)
                    if (cr is None):
                        return None
                    else:
                        return xa_o2_mlin_loop(tail(cr), fname, arity, k, funs, has_reuse)
                elif al_equal(hn, "case"):
                    if ((pairp(args) is None) or (pairp(tail(args)) is None)):
                        return None
                    else:
                        cr = xa_o2_mlin_push_case(tail(args), tail_2, active, shad, canread, cons([head(args), None, active, shad, canread], rem))
                        if (cr is None):
                            return None
                        else:
                            return xa_o2_mlin_loop(tail(cr), fname, arity, k, funs, has_reuse)
                elif al_equal(hn, "let"):
                    if ((pairp(args) is None) or
                        (pairp(tail(args)) is None) or
                        (xa_o2_vlin_let_bnds_ok_p(head(args)) is None)):
                        return None
                    else:
                        bnds = head(args)
                        nact = (None if (al_truthy(active) and al_truthy(xa_euv_bnds_has_p(bnds, active))) else active)
                        nshad = xa_sym_set_add_list(xa_let_bind_names(bnds, None), shad)
                        s1 = xa_o2_mlin_push_seq(tail(args), tail_2, nact, nshad, canread, rem)
                        return xa_o2_mlin_loop(xa_o2_mlin_push_nontail(xa_o2_collect_rhss(bnds, None), active, shad, canread, s1), fname, arity, k, funs, has_reuse)
                elif al_equal(hn, "let*"):
                    if ((pairp(args) is None) or (pairp(tail(args)) is None)):
                        return None
                    else:
                        lr = xa_o2_mlin_letstar_step(head(args), tail(args), tail_2, active, shad, canread, rem)
                        if (lr is None):
                            return None
                        else:
                            return xa_o2_mlin_loop(tail(lr), fname, arity, k, funs, has_reuse)
                elif al_equal(hn, "mv-let"):
                    if ((pairp(args) is None) or (pairp(tail(args)) is None) or (pairp(tail(tail(args))) is None)):
                        return None
                    else:
                        nact = (
                            None
                            if (al_truthy(active) and al_truthy(xa_euv_sym_in_list_p(head(args), active)))
                            else active
                        )
                        nshad = xa_sym_set_add_list(head(args), shad)
                        s1 = xa_o2_mlin_push_seq(tail(tail(args)), tail_2, nact, nshad, canread, rem)
                        return xa_o2_mlin_loop(cons([nth(1, args), None, active, shad, canread], s1), fname, arity, k, funs, has_reuse)
                elif al_equal(hn, "lambda"):
                    if ((pairp(args) is None) or
                        (al_truthy(active) and
                            (not al_truthy(xa_euv_sym_in_list_p(head(args), active))) and
                            al_truthy(xa_exprs_use_var_p(tail(args), active)))):
                        return None
                    else:
                        nshad = xa_sym_set_add_list(head(args), shad)
                        return xa_o2_mlin_loop(xa_o2_mlin_push_nontail(tail(args), None, nshad, canread, rem), fname, arity, k, funs, has_reuse)
                elif al_equal(hn, "__xa_setq"):
                    if ((pairp(args) is None) or (symbolp(head(args)) is None) or (pairp(tail(args)) is None)):
                        return None
                    elif (al_truthy(active) and al_equal(str(head(args)), active)):
                        return None
                    else:
                        return xa_o2_mlin_loop(cons([nth(1, args), None, active, shad, canread], rem), fname, arity, k, funs, has_reuse)
                else:
                    sr = (
                        xa_o2_mlin_safe_read_push(hn, args, active, shad, funs, canread, rem)
                        if al_truthy(active)
                        else None
                    )
                    if (al_bool((sr is None)) is None):
                        return xa_o2_mlin_loop(tail(sr), fname, arity, k, funs, has_reuse)
                    elif (al_equal(hn, fname) and (xa_sb_has_p(hn, shad) is None)):
                        if ((tail_2 is None) or
                            (active is None) or
                            (canread is None) or
                            (not al_equal(xa_list_len(args), arity))):
                            return None
                        else:
                            akres = xa_o2_mlin_self_arg_k(nth(k, args), active, shad, funs)
                            if (akres is None):
                                return None
                            else:
                                kind = head(akres)
                                nreuse = (True if al_equal(kind, 1) else has_reuse)
                                s1 = xa_o2_mlin_push_other_args(args, 0, k, active, shad, rem)
                                s2 = xa_o2_mlin_push_nontail(tail(akres), active, shad, None, s1)
                                return xa_o2_mlin_loop(s2, fname, arity, k, funs, nreuse)
                    else:
                        return xa_o2_mlin_loop(xa_o2_mlin_push_nontail(args, active, shad, canread, rem), fname, arity, k, funs, has_reuse)

# Verifies whether parameter `k` of a function satisfies FBIP HAMT map linear ownership across its body.
def xa_o2_check_mlin_body(fname, arity, k, pname, params, body, funs):
    shad0 = xa_sym_set_add_list(params, None)
    return xa_o2_mlin_loop(xa_o2_mlin_push_seq(body, True, pname, shad0, True, None), fname, arity, k, funs, None)

# Computes initial per-parameter FBIP HAMT map candidate flags for unmutated, uncaptured parameters.
def xa_o2_mlin_init_flags(fname, arity, params, idx, allparams, body, mset, cset, has1, funs, acc):
    if (params is None):
        if al_truthy(has1):
            return cons(True, reverse(acc))
        else:
            return None
    else:
        pn = str(head(params))
        ok = (
            (
                xa_o2_check_mlin_body(fname, arity, idx, pn, allparams, body, funs)
                if (xa_sb_has_p(pn, cset) is None)
                else None
            )
            if (xa_sb_has_p(pn, mset) is None)
            else None
        )
        flg = (1 if al_truthy(ok) else 0)
        nh = (True if al_truthy(ok) else has1)
        return xa_o2_mlin_init_flags(fname, arity, tail(params), (idx + 1), allparams, body, mset, cset, nh, funs, cons(flg, acc))

# Intersects an external call site's fresh-map proofs against a callee's HAMT map FBIP parameter flags.
def xa_o2_mlin_merge_ext(args, flags, shad, mod, acc):
    if (flags is None):
        return reverse(acc)
    else:
        flg = head(flags)
        if al_equal(flg, 0):
            return xa_o2_mlin_merge_ext(tail(args), tail(flags), shad, mod, cons(0, acc))
        elif al_truthy(xa_o2_fresh_map_p(head(args), shad, mod)):
            return xa_o2_mlin_merge_ext(tail(args), tail(flags), shad, mod, cons(1, acc))
        else:
            return xa_o2_mlin_merge_ext(tail(args), tail(flags), shad, mod, cons(0, acc))

# Intersects self-call arguments against HAMT map FBIP flags, accepting fresh maps or unshadowed
# parameter pass-through/`map-put`/`put` updates.
def xa_o2_mlin_merge_self(args, params, flags, shad, lshad, mod, acc):
    if (flags is None):
        return reverse(acc)
    else:
        flg = head(flags)
        a0 = head(args)
        pn = str(head(params))
        if al_equal(flg, 0):
            return xa_o2_mlin_merge_self(tail(args), tail(params), tail(flags), shad, lshad, mod, cons(0, acc))
        elif (al_truthy(xa_o2_fresh_map_p(a0, shad, mod)) or
            ((xa_sb_has_p(pn, lshad) is None) and
                (not (xa_o2_mlin_self_arg_k(a0, pn, shad, xa_cmod_xcmfuns(mod)) is None)))):
            return xa_o2_mlin_merge_self(tail(args), tail(params), tail(flags), shad, lshad, mod, cons(1, acc))
        else:
            return xa_o2_mlin_merge_self(tail(args), tail(params), tail(flags), shad, lshad, mod, cons(0, acc))

# Records a direct call site against the HAMT map FBIP table, marking escape on arity mismatch and
# validating both external and self-calls.
def xa_o2_mlin_record_call(hname, args, curfn, shad, lshad, mod, tbl):
    hit = xa_sb_get(hname, tbl)
    if (hit is None):
        return tbl
    else:
        ent = tail(hit)
        if al_equal(nth(1, ent), 1):
            return tbl
        else:
            frec = tail(xa_sb_get(hname, xa_cmod_xcmfuns(mod)))
            if (not al_equal(xa_list_len(args), nth(1, frec))):
                return xa_fp_mark_escape(hname, tbl)
            elif al_equal(hname, curfn):
                nflags = xa_o2_mlin_merge_self(args, nth(2, frec), nth(2, ent), shad, lshad, mod, None)
                return xa_sb_put(hname, [nth(0, ent), 0, nflags], tbl)
            else:
                nflags = xa_o2_mlin_merge_ext(args, nth(2, ent), shad, mod, None)
                return xa_sb_put(hname, [1, 0, nflags], tbl)

# Explicit-stack call-site and escape scanner verifying all callers pass fresh or linear maps to HAMT map FBIP callees.
def xa_o2_mlin_scan_loop(stk, curfn, mod, tbl):
    if (stk is None):
        return tbl
    else:
        top = head(stk)
        rem = tail(stk)
        expr = nth(0, top)
        shad = nth(1, top)
        lshad = nth(2, top)
        if symbolp(expr):
            nm = str(expr)
            if (xa_sb_has_p(nm, shad) is None):
                return xa_o2_mlin_scan_loop(rem, curfn, mod, xa_fp_mark_escape(nm, tbl))
            else:
                return xa_o2_mlin_scan_loop(rem, curfn, mod, tbl)
        elif (pairp(expr) is None):
            return xa_o2_mlin_scan_loop(rem, curfn, mod, tbl)
        else:
            hd = head(expr)
            args = tail(expr)
            if (symbolp(hd) is None):
                return xa_o2_mlin_scan_loop(xa_o2_rlin_push3(expr, shad, lshad, rem), curfn, mod, tbl)
            else:
                hn = str(hd)
                if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
                    return xa_o2_mlin_scan_loop(rem, curfn, mod, tbl)
                elif al_equal(hn, "case"):
                    return xa_o2_mlin_scan_loop(cons([head(args), shad, lshad], xa_o2_rlin_push_case3(tail(args), shad, lshad, rem)), curfn, mod, tbl)
                elif al_equal(hn, "let"):
                    bnds = head(args)
                    s1 = xa_o2_rlin_push_rhss3(bnds, shad, lshad, rem)
                    bnames = xa_o2_let_bnd_names(bnds, None)
                    nshad = xa_sym_set_add_list(bnames, shad)
                    nlshad = xa_sym_set_add_list(bnames, lshad)
                    return xa_o2_mlin_scan_loop(xa_o2_rlin_push3(tail(args), nshad, nlshad, s1), curfn, mod, tbl)
                elif al_equal(hn, "let*"):
                    res = xa_o2_rlin_scan_letstar(head(args), shad, lshad, rem)
                    return xa_o2_mlin_scan_loop(xa_o2_rlin_push3(tail(args), nth(0, res), nth(1, res), nth(2, res)), curfn, mod, tbl)
                elif al_equal(hn, "mv-let"):
                    s1 = cons([nth(1, args), shad, lshad], rem)
                    nshad = xa_sym_set_add_list(head(args), shad)
                    nlshad = xa_sym_set_add_list(head(args), lshad)
                    return xa_o2_mlin_scan_loop(xa_o2_rlin_push3(tail(tail(args)), nshad, nlshad, s1), curfn, mod, tbl)
                elif al_equal(hn, "lambda"):
                    nshad = xa_sym_set_add_list(head(args), shad)
                    nlshad = xa_sym_set_add_list(head(args), lshad)
                    return xa_o2_mlin_scan_loop(xa_o2_rlin_push3(tail(args), nshad, nlshad, rem), curfn, mod, tbl)
                elif al_equal(hn, "cond"):
                    return xa_o2_mlin_scan_loop(xa_o2_rlin_push_cond3(args, shad, lshad, rem), curfn, mod, tbl)
                elif al_equal(hn, "__xa_setq"):
                    return xa_o2_mlin_scan_loop(cons([nth(1, args), shad, lshad], rem), curfn, mod, tbl)
                else:
                    tbl2 = (
                        xa_o2_mlin_record_call(hn, args, curfn, shad, lshad, mod, tbl)
                        if (xa_sb_has_p(hn, shad) is None)
                        else tbl
                    )
                    return xa_o2_mlin_scan_loop(xa_o2_rlin_push3(args, shad, lshad, rem), curfn, mod, tbl2)

# Scans every function body in the module to validate callers of HAMT map FBIP candidates.
def xa_o2_mlin_scan_defuns(names, mod, tbl):
    if (names is None):
        return tbl
    else:
        fn = head(names)
        frec = tail(xa_sb_get(fn, xa_cmod_xcmfuns(mod)))
        body = nth(3, frec)
        if (xa_o2_body_mentions_tbl_loop(body, tbl) is None):
            return xa_o2_mlin_scan_defuns(tail(names), mod, tbl)
        else:
            shad0 = xa_sym_set_add_list(nth(2, frec), None)
            stk0 = xa_o2_rlin_push3(body, shad0, None, None)
            tbl2 = xa_o2_mlin_scan_loop(stk0, fn, mod, tbl)
            return xa_o2_mlin_scan_defuns(tail(names), mod, tbl2)

# Extracts proven HAMT map linear-ownership parameter lists for called, non-escaped functions.
def xa_o2_mlin_finalize(names, funs, rawtbl, out):
    if (names is None):
        return out
    else:
        fn = head(names)
        hit = xa_sb_get(fn, rawtbl)
        if (hit is None):
            return xa_o2_mlin_finalize(tail(names), funs, rawtbl, out)
        else:
            ent = tail(hit)
            if (al_equal(nth(0, ent), 1) and al_equal(nth(1, ent), 0)):
                params = nth(2, tail(xa_sb_get(fn, funs)))
                pnames = xa_o2_lin_collect_names(params, nth(2, ent), None)
                if (pnames is None):
                    return xa_o2_mlin_finalize(tail(names), funs, rawtbl, out)
                else:
                    return xa_o2_mlin_finalize(tail(names), funs, rawtbl, xa_sb_put(fn, pnames, out))
            else:
                return xa_o2_mlin_finalize(tail(names), funs, rawtbl, out)

# Disables FBIP in-place `reverse` analysis module-wide if any user function shadows `cons`, `reverse`,
# `null`, `pairp`, `list`, or `values`.
def xa_o2_rlin_ops_shadowed_p(funs):
    return (
        al_bool((not (xa_sb_get("cons", funs) is None))) or
        (
            al_bool((not (xa_sb_get("reverse", funs) is None))) or
            (
                al_bool((not (xa_sb_get("null", funs) is None))) or
                (
                    al_bool((not (xa_sb_get("pairp", funs) is None))) or
                    (
                        al_bool((not (xa_sb_get("list", funs) is None))) or
                        al_bool((not (xa_sb_get("values", funs) is None)))
                    )
                )
            )
        )
    )

# Pushes a sequence onto the FBIP `rlin` stack, passing `tail` only to the last expression.
def xa_o2_rlin_push_seq(xs, tail_2, active, shad, stk):
    if (xs is None):
        return stk
    elif (tail(xs) is None):
        return cons([head(xs), tail_2, active, shad], stk)
    else:
        return xa_o2_rlin_push_seq(tail(xs), tail_2, active, shad, cons([head(xs), None, active, shad], stk))

# Pushes non-tail expressions onto the FBIP `rlin` stack.
def xa_o2_rlin_push_nontail(xs, active, shad, stk):
    if (xs is None):
        return stk
    else:
        return xa_o2_rlin_push_nontail(tail(xs), active, shad, cons([head(xs), None, active, shad], stk))

# Collects all arguments of a self-TCO call except the accumulator at parameter index `k`.
def xa_o2_rlin_other_args(args, idx, k, acc):
    if (args is None):
        return reverse(acc)
    elif al_equal(idx, k):
        return xa_o2_rlin_other_args(tail(args), (idx + 1), k, acc)
    else:
        return xa_o2_rlin_other_args(tail(args), (idx + 1), k, cons(head(args), acc))

# Validates and pushes `cond` tests (non-tail) and clause bodies onto the FBIP `rlin` stack.
def xa_o2_rlin_push_cond(cls, tail_2, active, shad, stk):
    if (cls is None):
        return cons(True, stk)
    else:
        cl = head(cls)
        if (pairp(cl) is None):
            return None
        else:
            s1 = (xa_o2_rlin_push_seq(tail(cl), tail_2, active, shad, stk) if pairp(tail(cl)) else stk)
            return xa_o2_rlin_push_cond(tail(cls), tail_2, active, shad, cons([head(cl), None, active, shad], s1))

# Validates and pushes `case` clause bodies onto the FBIP `rlin` stack.
def xa_o2_rlin_push_case(cls, tail_2, active, shad, stk):
    if (cls is None):
        return cons(True, stk)
    else:
        cl = head(cls)
        if (pairp(cl) is None):
            return None
        else:
            return xa_o2_rlin_push_case(tail(cls), tail_2, active, shad, xa_o2_rlin_push_seq(tail(cl), tail_2, active, shad, stk))

# Sequentially queues `let*` RHSs and tracks shadowing of the active FBIP `rlin` accumulator.
def xa_o2_rlin_letstar_step(bnds, lbody, tail_2, active, shad, rem):
    if (bnds is None):
        return cons(True, xa_o2_rlin_push_seq(lbody, tail_2, active, shad, rem))
    else:
        b0 = head(bnds)
        if ((pairp(b0) is None) or (symbolp(head(b0)) is None) or (pairp(tail(b0)) is None)):
            return None
        else:
            v0 = str(head(b0))
            nact = (None if (al_truthy(active) and al_equal(v0, active)) else active)
            nshad = xa_avl_put(v0, True, shad)
            return xa_o2_rlin_letstar_step(tail(bnds), lbody, tail_2, nact, nshad, cons([nth(1, b0), None, active, shad], rem))

# Recognizes `(reverse active)` in tail position for in-place destructive list reversal.
def xa_o2_rlin_rev_of_p(expr, active, shad):
    return (
        (
            (
                (
                    (xa_o2_is_var_p(nth(1, expr), active) if al_equal(xa_list_len(tail(expr)), 1) else None)
                    if (xa_sb_has_p("reverse", shad) is None)
                    else None
                )
                if al_equal(str(head(expr)), "reverse")
                else None
            )
            if symbolp(head(expr))
            else None
        )
        if pairp(expr)
        else None
    )

# Splits a tail `(values ...)` arg list to verify `(reverse active)` occurs at most once alongside
# non-aliasing siblings.
def xa_o2_rlin_values_split(args, active, shad, revseen, others):
    if (args is None):
        return cons(revseen, reverse(others))
    else:
        a = head(args)
        if ((revseen is None) and al_truthy(xa_o2_rlin_rev_of_p(a, active, shad))):
            return xa_o2_rlin_values_split(tail(args), active, shad, True, others)
        else:
            return xa_o2_rlin_values_split(tail(args), active, shad, revseen, cons(a, others))

# Whitelist of non-escaping predicates (`null`, `pairp`) permitted on an active `rlin` accumulator.
def xa_o2_rlin_safe_pred_p(hn, args, active, shad):
    return (
        (
            (
                xa_o2_is_var_p(head(args), active)
                if (al_equal(hn, "null") or al_equal(hn, "pairp"))
                else None
            )
            if al_equal(xa_list_len(args), 1)
            else None
        )
        if (xa_sb_has_p(hn, shad) is None)
        else None
    )

# Explicit-stack FBIP `rlin` verifier proving an accumulator is only extended via `cons`, never escapes,
# and ends in tail `reverse`.
def xa_o2_rlin_loop(stk, fname, arity, k, has_rev):
    if (stk is None):
        return has_rev
    else:
        it = head(stk)
        rem = tail(stk)
        expr = nth(0, it)
        tail_2 = nth(1, it)
        active = nth(2, it)
        shad = nth(3, it)
        if (active is None):
            return xa_o2_rlin_loop(rem, fname, arity, k, has_rev)
        elif symbolp(expr):
            if al_equal(str(expr), active):
                return None
            else:
                return xa_o2_rlin_loop(rem, fname, arity, k, has_rev)
        elif (pairp(expr) is None):
            return xa_o2_rlin_loop(rem, fname, arity, k, has_rev)
        else:
            hd = head(expr)
            args = tail(expr)
            if (symbolp(hd) is None):
                return xa_o2_rlin_loop(xa_o2_rlin_push_nontail(expr, active, shad, rem), fname, arity, k, has_rev)
            else:
                hn = str(hd)
                if al_equal(hn, active):
                    return None
                elif (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
                    return xa_o2_rlin_loop(rem, fname, arity, k, has_rev)
                elif al_equal(hn, "with-arena"):
                    if al_truthy(xa_exprs_use_var_p(args, active)):
                        return None
                    else:
                        return xa_o2_rlin_loop(rem, fname, arity, k, has_rev)
                elif al_equal(hn, "__xa_uniq"):
                    return xa_o2_rlin_loop((cons([nth(1, args), tail_2, active, shad], rem) if pairp(tail(args)) else rem), fname, arity, k, has_rev)
                elif al_equal(hn, "if"):
                    argc = xa_list_len(args)
                    if al_equal(argc, 2):
                        s1 = cons([nth(1, args), tail_2, active, shad], rem)
                        return xa_o2_rlin_loop(cons([head(args), None, active, shad], s1), fname, arity, k, has_rev)
                    elif al_equal(argc, 3):
                        s1 = cons([nth(2, args), tail_2, active, shad], rem)
                        s2 = cons([nth(1, args), tail_2, active, shad], s1)
                        return xa_o2_rlin_loop(cons([head(args), None, active, shad], s2), fname, arity, k, has_rev)
                    else:
                        return None
                elif al_equal(hn, "progn"):
                    return xa_o2_rlin_loop(xa_o2_rlin_push_seq(args, tail_2, active, shad, rem), fname, arity, k, has_rev)
                elif al_equal(hn, "cond"):
                    cr = xa_o2_rlin_push_cond(args, tail_2, active, shad, rem)
                    if (cr is None):
                        return None
                    else:
                        return xa_o2_rlin_loop(tail(cr), fname, arity, k, has_rev)
                elif al_equal(hn, "case"):
                    if ((pairp(args) is None) or (pairp(tail(args)) is None)):
                        return None
                    else:
                        cr = xa_o2_rlin_push_case(tail(args), tail_2, active, shad, cons([head(args), None, active, shad], rem))
                        if (cr is None):
                            return None
                        else:
                            return xa_o2_rlin_loop(tail(cr), fname, arity, k, has_rev)
                elif al_equal(hn, "let"):
                    if ((pairp(args) is None) or
                        (pairp(tail(args)) is None) or
                        (xa_o2_vlin_let_bnds_ok_p(head(args)) is None)):
                        return None
                    else:
                        bnds = head(args)
                        bnames = xa_o2_let_bnd_names(bnds, None)
                        nact = (None if al_truthy(xa_euv_sym_in_list_p(bnames, active)) else active)
                        nshad = xa_sym_set_add_list(bnames, shad)
                        s1 = xa_o2_rlin_push_seq(tail(args), tail_2, nact, nshad, rem)
                        return xa_o2_rlin_loop(xa_o2_rlin_push_nontail(xa_o2_collect_rhss(bnds, None), active, shad, s1), fname, arity, k, has_rev)
                elif al_equal(hn, "let*"):
                    if ((pairp(args) is None) or (pairp(tail(args)) is None)):
                        return None
                    else:
                        lr = xa_o2_rlin_letstar_step(head(args), tail(args), tail_2, active, shad, rem)
                        if (lr is None):
                            return None
                        else:
                            return xa_o2_rlin_loop(tail(lr), fname, arity, k, has_rev)
                elif al_equal(hn, "mv-let"):
                    if ((pairp(args) is None) or
                        (pairp(tail(args)) is None) or
                        (pairp(tail(tail(args))) is None) or
                        (xa_o2_sc_all_syms_p(head(args)) is None)):
                        return None
                    else:
                        vars = head(args)
                        nact = (None if al_truthy(xa_euv_sym_in_list_p(vars, active)) else active)
                        nshad = xa_sym_set_add_list(vars, shad)
                        s1 = xa_o2_rlin_push_seq(tail(tail(args)), tail_2, nact, nshad, rem)
                        return xa_o2_rlin_loop(cons([nth(1, args), None, active, shad], s1), fname, arity, k, has_rev)
                elif al_equal(hn, "lambda"):
                    if ((pairp(args) is None) or (xa_o2_sc_all_syms_p(head(args)) is None)):
                        return None
                    elif ((not al_truthy(xa_euv_sym_in_list_p(head(args), active))) and
                        al_truthy(xa_exprs_use_var_p(tail(args), active))):
                        return None
                    else:
                        return xa_o2_rlin_loop(rem, fname, arity, k, has_rev)
                elif al_equal(hn, "__xa_setq"):
                    if ((pairp(args) is None) or (symbolp(head(args)) is None) or (pairp(tail(args)) is None)):
                        return None
                    elif al_equal(str(head(args)), active):
                        return None
                    else:
                        return xa_o2_rlin_loop(cons([nth(1, args), None, active, shad], rem), fname, arity, k, has_rev)
                elif al_equal(hn, "__xa_while"):
                    if al_truthy(xa_exprs_use_var_p(args, active)):
                        return None
                    else:
                        return xa_o2_rlin_loop(rem, fname, arity, k, has_rev)
                elif al_truthy(xa_o2_rlin_safe_pred_p(hn, args, active, shad)):
                    return xa_o2_rlin_loop(rem, fname, arity, k, has_rev)
                elif al_truthy(xa_o2_rlin_rev_of_p(expr, active, shad)):
                    if (tail_2 is None):
                        return None
                    else:
                        return xa_o2_rlin_loop(rem, fname, arity, k, True)
                elif (al_equal(hn, "values") and al_truthy(tail_2) and (xa_sb_has_p("values", shad) is None)):
                    vr = xa_o2_rlin_values_split(args, active, shad, None, None)
                    if al_truthy(head(vr)):
                        if al_truthy(xa_exprs_use_var_p(tail(vr), active)):
                            return None
                        else:
                            return xa_o2_rlin_loop(xa_o2_rlin_push_nontail(tail(vr), active, shad, rem), fname, arity, k, True)
                    else:
                        return xa_o2_rlin_loop(xa_o2_rlin_push_nontail(args, active, shad, rem), fname, arity, k, has_rev)
                elif (al_equal(hn, fname) and (xa_sb_has_p(hn, shad) is None)):
                    if ((tail_2 is None) or (not al_equal(xa_list_len(args), arity))):
                        return None
                    else:
                        chk = xa_o2_rlin_self_checks(nth(k, args), xa_o2_rlin_other_args(args, 0, k, None), active, shad)
                        if al_eq(chk, sym("bad")):
                            return None
                        else:
                            return xa_o2_rlin_loop(xa_o2_rlin_push_nontail(chk, active, shad, rem), fname, arity, k, has_rev)
                else:
                    return xa_o2_rlin_loop(xa_o2_rlin_push_nontail(args, active, shad, rem), fname, arity, k, has_rev)

# Verifies whether parameter `k` qualifies for FBIP in-place `reverse` across its function body.
def xa_o2_check_rlin_body(fname, arity, k, pname, params, body):
    shad0 = xa_sym_set_add_list(params, None)
    return xa_o2_rlin_loop(xa_o2_rlin_push_seq(body, True, pname, shad0, None), fname, arity, k, None)

# Counts occurrences of a parameter name to reject duplicate parameter names in `rlin` candidates.
def xa_o2_rlin_count_sym(pn, params, cnt):
    if (params is None):
        return cnt
    elif al_equal(str(head(params)), pn):
        return xa_o2_rlin_count_sym(pn, tail(params), (cnt + 1))
    else:
        return xa_o2_rlin_count_sym(pn, tail(params), cnt)

# Computes initial per-parameter `rlin` candidate flags for unique, unmutated, uncaptured parameters.
def xa_o2_rlin_init_flags(fname, arity, params, idx, allparams, body, mset, cset, has1, acc):
    if (params is None):
        if al_truthy(has1):
            return cons(True, reverse(acc))
        else:
            return None
    else:
        pn = str(head(params))
        ok = (
            (
                (
                    (
                        (
                            xa_o2_check_rlin_body(fname, arity, idx, pn, allparams, body)
                            if al_equal(xa_o2_rlin_count_sym(pn, allparams, 0), 1)
                            else None
                        )
                        if (xa_sb_has_p(pn, cset) is None)
                        else None
                    )
                    if (xa_sb_has_p(pn, mset) is None)
                    else None
                )
                if (not al_equal(pn, "t"))
                else None
            )
            if (not al_equal(pn, "nil"))
            else None
        )
        flg = (1 if al_truthy(ok) else 0)
        nh = (True if al_truthy(ok) else has1)
        return xa_o2_rlin_init_flags(fname, arity, tail(params), (idx + 1), allparams, body, mset, cset, nh, cons(flg, acc))

# Pushes expressions paired with `(shad lshad)` onto the `rlin` call-site scanner stack.
def xa_o2_rlin_push3(xs, shad, lshad, stk):
    if (xs is None):
        return stk
    else:
        return xa_o2_rlin_push3(tail(xs), shad, lshad, cons([head(xs), shad, lshad], stk))

# Pushes `let` initializer RHSs paired with `(shad lshad)` onto the `rlin` call-site scanner stack.
def xa_o2_rlin_push_rhss3(bnds, shad, lshad, stk):
    if (bnds is None):
        return stk
    else:
        b = head(bnds)
        if (pairp(b) and pairp(tail(b))):
            return xa_o2_rlin_push_rhss3(tail(bnds), shad, lshad, cons([nth(1, b), shad, lshad], stk))
        else:
            return xa_o2_rlin_push_rhss3(tail(bnds), shad, lshad, stk)

# Pushes all `cond` clause expressions paired with `(shad lshad)` onto the `rlin` call-site scanner stack.
def xa_o2_rlin_push_cond3(cls, shad, lshad, stk):
    if (cls is None):
        return stk
    else:
        cl = head(cls)
        if pairp(cl):
            return xa_o2_rlin_push_cond3(tail(cls), shad, lshad, xa_o2_rlin_push3(cl, shad, lshad, stk))
        else:
            return xa_o2_rlin_push_cond3(tail(cls), shad, lshad, stk)

# Pushes all `case` clause bodies paired with `(shad lshad)` onto the `rlin` call-site scanner stack.
def xa_o2_rlin_push_case3(cls, shad, lshad, stk):
    if (cls is None):
        return stk
    else:
        cl = head(cls)
        if pairp(cl):
            return xa_o2_rlin_push_case3(tail(cls), shad, lshad, xa_o2_rlin_push3(tail(cl), shad, lshad, stk))
        else:
            return xa_o2_rlin_push_case3(tail(cls), shad, lshad, stk)

# Queues `let*` RHSs while extending both `shad` and local-shadow `lshad` for `rlin` call-site scanning.
def xa_o2_rlin_scan_letstar(bnds, shad, lshad, stk):
    if (bnds is None):
        return [shad, lshad, stk]
    else:
        b = head(bnds)
        if ((pairp(b) is None) or (pairp(tail(b)) is None)):
            return xa_o2_rlin_scan_letstar(tail(bnds), shad, lshad, stk)
        else:
            s1 = cons([nth(1, b), shad, lshad], stk)
            vn = str(xa_mac_bnd_var(b))
            return xa_o2_rlin_scan_letstar(tail(bnds), xa_avl_put(vn, True, shad), xa_avl_put(vn, True, lshad), s1)

# Tests whether a self-call passes accumulator `pn` directly, via `(cons _ pn)` or through a join of those
# (xa-o2-join-arg-walk).
def xa_o2_rlin_self_pass_p(arg, pn, shad):
    return al_bool((not (xa_o2_join_arg_walk([cons(arg, shad)], sym("r"), pn, sym("none"), None, None) is None)))

# Expressions of an `rlin` self-call that may not mention the accumulator `active` (the other arguments and the
# accumulator argument's join checks), or `'bad` when the accumulator argument has another shape or one mentions it.
def xa_o2_rlin_self_checks(ak, others, active, shad):
    jr = xa_o2_join_arg_walk([cons(ak, shad)], sym("r"), active, sym("none"), None, None)
    if (jr is None):
        return sym("bad")
    else:
        chk = xa_append_fast(tail(jr), others)
        if al_truthy(xa_exprs_use_var_p(chk, active)):
            return sym("bad")
        else:
            return chk

# Intersects self-call arguments against `rlin` flags, accepting fresh spines or unshadowed `pn`/`(cons _
# pn)` pass-through.
def xa_o2_rlin_merge_self(args, params, flags, shad, lshad, mod, acc):
    if (flags is None):
        return reverse(acc)
    else:
        flg = head(flags)
        a0 = head(args)
        pn = str(head(params))
        if al_equal(flg, 0):
            return xa_o2_rlin_merge_self(tail(args), tail(params), tail(flags), shad, lshad, mod, cons(0, acc))
        elif (al_truthy(xa_o2_fresh_spine_p(a0, shad, mod)) or
            ((xa_sb_has_p(pn, lshad) is None) and al_truthy(xa_o2_rlin_self_pass_p(a0, pn, shad)))):
            return xa_o2_rlin_merge_self(tail(args), tail(params), tail(flags), shad, lshad, mod, cons(1, acc))
        else:
            return xa_o2_rlin_merge_self(tail(args), tail(params), tail(flags), shad, lshad, mod, cons(0, acc))

# Records a direct call site against the `rlin` table, verifying fresh spines on external calls and
# pass-through on self-calls.
def xa_o2_rlin_record_call(hname, args, curfn, shad, lshad, mod, tbl):
    hit = xa_sb_get(hname, tbl)
    if (hit is None):
        return tbl
    else:
        ent = tail(hit)
        if al_equal(nth(1, ent), 1):
            return tbl
        else:
            frec = tail(xa_sb_get(hname, xa_cmod_xcmfuns(mod)))
            if (not al_equal(xa_list_len(args), nth(1, frec))):
                return xa_fp_mark_escape(hname, tbl)
            elif al_equal(hname, curfn):
                nflags = xa_o2_rlin_merge_self(args, nth(2, frec), nth(2, ent), shad, lshad, mod, None)
                return xa_sb_put(hname, [nth(0, ent), 0, nflags], tbl)
            else:
                nflags = xa_o2_lin_merge_ext(args, nth(2, ent), shad, mod, None)
                return xa_sb_put(hname, [1, 0, nflags], tbl)

# Explicit-stack call-site and escape scanner verifying all callers supply freshly owned spines to `rlin` callees.
def xa_o2_rlin_scan_loop(stk, curfn, mod, tbl):
    if (stk is None):
        return tbl
    else:
        top = head(stk)
        rem = tail(stk)
        expr = nth(0, top)
        shad = nth(1, top)
        lshad = nth(2, top)
        if symbolp(expr):
            nm = str(expr)
            if (xa_sb_has_p(nm, shad) is None):
                return xa_o2_rlin_scan_loop(rem, curfn, mod, xa_fp_mark_escape(nm, tbl))
            else:
                return xa_o2_rlin_scan_loop(rem, curfn, mod, tbl)
        elif (pairp(expr) is None):
            return xa_o2_rlin_scan_loop(rem, curfn, mod, tbl)
        else:
            hd = head(expr)
            args = tail(expr)
            if (symbolp(hd) is None):
                return xa_o2_rlin_scan_loop(xa_o2_rlin_push3(expr, shad, lshad, rem), curfn, mod, tbl)
            else:
                hn = str(hd)
                if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
                    return xa_o2_rlin_scan_loop(rem, curfn, mod, tbl)
                elif al_equal(hn, "case"):
                    return xa_o2_rlin_scan_loop(cons([head(args), shad, lshad], xa_o2_rlin_push_case3(tail(args), shad, lshad, rem)), curfn, mod, tbl)
                elif al_equal(hn, "let"):
                    bnds = head(args)
                    s1 = xa_o2_rlin_push_rhss3(bnds, shad, lshad, rem)
                    bnames = xa_o2_let_bnd_names(bnds, None)
                    nshad = xa_sym_set_add_list(bnames, shad)
                    nlshad = xa_sym_set_add_list(bnames, lshad)
                    return xa_o2_rlin_scan_loop(xa_o2_rlin_push3(tail(args), nshad, nlshad, s1), curfn, mod, tbl)
                elif al_equal(hn, "let*"):
                    res = xa_o2_rlin_scan_letstar(head(args), shad, lshad, rem)
                    return xa_o2_rlin_scan_loop(xa_o2_rlin_push3(tail(args), nth(0, res), nth(1, res), nth(2, res)), curfn, mod, tbl)
                elif al_equal(hn, "mv-let"):
                    s1 = cons([nth(1, args), shad, lshad], rem)
                    nshad = xa_sym_set_add_list(head(args), shad)
                    nlshad = xa_sym_set_add_list(head(args), lshad)
                    return xa_o2_rlin_scan_loop(xa_o2_rlin_push3(tail(tail(args)), nshad, nlshad, s1), curfn, mod, tbl)
                elif al_equal(hn, "lambda"):
                    nshad = xa_sym_set_add_list(head(args), shad)
                    nlshad = xa_sym_set_add_list(head(args), lshad)
                    return xa_o2_rlin_scan_loop(xa_o2_rlin_push3(tail(args), nshad, nlshad, rem), curfn, mod, tbl)
                elif al_equal(hn, "cond"):
                    return xa_o2_rlin_scan_loop(xa_o2_rlin_push_cond3(args, shad, lshad, rem), curfn, mod, tbl)
                elif al_equal(hn, "__xa_setq"):
                    return xa_o2_rlin_scan_loop(cons([nth(1, args), shad, lshad], rem), curfn, mod, tbl)
                else:
                    tbl2 = (
                        xa_o2_rlin_record_call(hn, args, curfn, shad, lshad, mod, tbl)
                        if (xa_sb_has_p(hn, shad) is None)
                        else tbl
                    )
                    return xa_o2_rlin_scan_loop(xa_o2_rlin_push3(args, shad, lshad, rem), curfn, mod, tbl2)

# Scans every function body in the module to validate callers of FBIP `rlin` candidates.
def xa_o2_rlin_scan_defuns(names, mod, tbl):
    if (names is None):
        return tbl
    else:
        fn = head(names)
        frec = tail(xa_sb_get(fn, xa_cmod_xcmfuns(mod)))
        body = nth(3, frec)
        if (xa_o2_body_mentions_tbl_loop(body, tbl) is None):
            return xa_o2_rlin_scan_defuns(tail(names), mod, tbl)
        else:
            shad0 = xa_sym_set_add_list(nth(2, frec), None)
            stk0 = xa_o2_rlin_push3(body, shad0, None, None)
            tbl2 = xa_o2_rlin_scan_loop(stk0, fn, mod, tbl)
            return xa_o2_rlin_scan_defuns(tail(names), mod, tbl2)

# Explicit-stack scan checking whether an AST constructs any unboxed `__xa_raw_f64_struct` or `__xa_raw_i64_struct`.
def xa_o2_has_raw_struct_loop(stk):
    if (stk is None):
        return None
    else:
        e = head(stk)
        rem = tail(stk)
        if symbolp(e):
            nm = str(e)
            if (al_equal(nm, "__xa_raw_f64_struct") or al_equal(nm, "__xa_raw_i64_struct")):
                return True
            else:
                return xa_o2_has_raw_struct_loop(rem)
        elif pairp(e):
            if (symbolp(head(e)) and
                (al_equal(str(head(e)), "quote") or al_equal(str(head(e)), "__xa_vec_lit"))):
                return xa_o2_has_raw_struct_loop(rem)
            else:
                return xa_o2_has_raw_struct_loop(cons(head(e), cons(tail(e), rem)))
        else:
            return xa_o2_has_raw_struct_loop(rem)

# Track up to 2 distinct using blocks per var: `(list b0)` or `(list b0 b1)` or `'many`.
# local
def xa_air_r1_mark_use(v, b: int, um):
    cur = um.get(v)
    if (cur is None):
        return map_put(um, v, [b])
    elif al_eq(cur, sym("many")):
        return um
    elif al_equal(head(cur), b):
        return um
    elif (tail(cur) is None):
        return map_put(um, v, [head(cur), b])
    elif al_equal(head(tail(cur)), b):
        return um
    else:
        return map_put(um, v, sym("many"))

# local
def xa_air_r1_mark_bargs(as_, b: int, um):
    if (as_ is None):
        return um
    else:
        a = head(as_)
        return xa_air_r1_mark_bargs(tail(as_), b, (
            xa_air_r1_mark_use(xa_air_v_op_arg1(a), b, um)
            if al_eq(xa_air_v_op_tag(a), sym("var"))
            else um
        ))

# local
def xa_air_r1_mark_ops(as_, b: int, um):
    if (as_ is None):
        return um
    else:
        a = head(as_)
        tg = xa_air_v_op_tag(a)
        if al_eq(tg, sym("var")):
            return xa_air_r1_mark_ops(tail(as_), b, xa_air_r1_mark_use(xa_air_v_op_arg1(a), b, um))
        elif al_eq(tg, sym("blk-ref")):
            return xa_air_r1_mark_ops(tail(as_), b, xa_air_r1_mark_bargs(xa_air_v_op_arg2(a), b, um))
        elif al_eq(tg, sym("sw-arm")):
            br = xa_air_v_op_arg2(a)
            return xa_air_r1_mark_ops(tail(as_), b, (
                xa_air_r1_mark_bargs(xa_air_v_op_arg2(br), b, um)
                if al_eq(xa_air_v_op_tag(br), sym("blk-ref"))
                else um
            ))
        else:
            return xa_air_r1_mark_ops(tail(as_), b, um)

# local
def xa_air_r1_uses_insts(insts: list[Any], i: int, n: int, b: int, um):
    if (i >= n):
        return um
    else:
        return xa_air_r1_uses_insts(insts, al_wrap((i + 1)), n, b, xa_air_r1_mark_ops(xa_air_inst_args(al_vec_ref(insts, i)), b, um))

def xa_air_r1_uses_blks(blocks: list[Any], b: int, nb: int, um):
    if (b >= nb):
        return um
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        tm = xa_air_blk_term(blk)
        um1 = xa_air_r1_uses_insts(insts, 0, al_len(insts), b, um)
        um2 = (um1 if (tm is None) else xa_air_r1_mark_ops(xa_air_term_args(tm), b, um1))
        return xa_air_r1_uses_blks(blocks, al_wrap((b + 1)), nb, um2)

# Never sink `l.sext`/`l.zext` away from their producing `l.load`/`l.loadx` (preserves fused `movslq`/`movzbl`).
def xa_air_r1_pure_sink_op_p(op):
    return (
        al_equal(op, "l.add") or
        (
            al_equal(op, "l.sub") or
            (
                al_equal(op, "l.and") or
                (
                    al_equal(op, "l.or") or
                    (
                        al_equal(op, "l.xor") or
                        (
                            al_equal(op, "l.shl") or
                            (
                                al_equal(op, "l.sar") or
                                (
                                    al_equal(op, "l.shr") or
                                    (al_equal(op, "l.trunc") or (al_equal(op, "l.fix.word") or al_equal(op, "h.const")))
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# True when no var operand of `as` has GC-managed `val` type (safe to sink across any block without extending GC roots).
def xa_air_r1_no_val_args_p(as_, vt):
    if (as_ is None):
        return True
    elif (al_eq(xa_air_v_op_tag(head(as_)), sym("var")) and
        al_equal(str(xa_air_v_val_type(xa_air_v_op_arg1(head(as_)), vt)), "val")):
        return None
    else:
        return xa_air_r1_no_val_args_p(tail(as_), vt)

# True when instruction `ins` is a pinned op (such as `h.refine`) that must stay in the leading prefix of its block.
def xa_air_r1_pinned_inst_p(ins):
    op = xa_air_inst_op(ins)
    opstr = (op if stringp(op) else str(op))
    if al_equal(opstr, "h.refine"):
        return True
    else:
        info = xa_air_op_info(opstr)
        return (al_bool((not (info is None))) and al_bool((not al_num_eq((nth(5, info) & 4), 0))))

# Strictly tail-recursive check whether variable name `dn` appears in fact S-expression worklist `wl`.
# local
def xa_air_r1_sexp_has_var_wl(wl, dn):
    if (wl is None):
        return None
    elif pairp(head(wl)):
        return xa_air_r1_sexp_has_var_wl(cons(head(head(wl)), cons(tail(head(wl)), tail(wl))), dn)
    elif ((stringp(head(wl)) or symbolp(head(wl))) and al_equal(str(head(wl)), dn)):
        return True
    else:
        return xa_air_r1_sexp_has_var_wl(tail(wl), dn)

# True when any leading pinned instruction in `v` references `dn` in its operands or facts.
def xa_air_r1_pinned_uses_var_p(v: list[Any], i: int, n: int, dn):
    if ((i >= n) or (not al_truthy(xa_air_r1_pinned_inst_p(al_vec_ref(v, i))))):
        return None
    else:
        ins = al_vec_ref(v, i)
        hit = al_or(
            xa_air_sbb_ops_uses_any_p(xa_air_inst_args(ins), map_put({}, dn, True)),
            lambda: xa_air_r1_sexp_has_var_wl(xa_air_inst_facts(ins), dn)
        )
        if al_truthy(hit):
            return True
        else:
            return xa_air_r1_pinned_uses_var_p(v, al_wrap((i + 1)), n, dn)

# True when block `tid`'s leading pinned-op prefix references variable `dn`.
def xa_air_r1_blk_pinned_uses_p(blocks: list[Any], tid: int, dn):
    insts = xa_air_blk_insts(al_vec_ref(blocks, tid))
    return xa_air_r1_pinned_uses_var_p(insts, 0, al_len(insts), dn)

# Append remaining instructions `v[i..n)` onto reverse accumulator `acc` and return a forward vector.
# local
def xa_air_r1_copy_tail(v: list[Any], i: int, n: int, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        return xa_air_r1_copy_tail(v, al_wrap((i + 1)), n, cons(al_vec_ref(v, i), acc))

# Push leading pinned instructions `v[i..p)` in reverse onto `acc`, returning `(cons p acc)`.
# local
def xa_air_r1_push_pinned(v: list[Any], i: int, n: int, acc):
    if ((i >= n) or (not al_truthy(xa_air_r1_pinned_inst_p(al_vec_ref(v, i))))):
        return cons(i, acc)
    else:
        return xa_air_r1_push_pinned(v, al_wrap((i + 1)), n, cons(al_vec_ref(v, i), acc))

# local
def xa_air_r1_sink_scan_blk(blocks: list[Any], insts: list[Any], i: int, b: int, cold_m, um, vt, taken, sink_m, csub_m, sunk_from, kept, chg):
    if (i < 0):
        return [xa_air_list_to_vec(kept), taken, sink_m, csub_m, chg]
    else:
        ins = al_vec_ref(insts, i)
        ds = xa_air_inst_dsts(ins)
        op = str(xa_air_inst_op(ins))
        dn = (xa_air_v_dst_name(head(ds)) if (pairp(ds) and (tail(ds) is None)) else None)
        tgts = (None if (dn is None) else um.get(dn))
        can = (
            (
                (
                    (
                        xa_air_r1_no_val_args_p(xa_air_inst_args(ins), vt)
                        if al_truthy(xa_air_r1_pure_sink_op_p(op))
                        else None
                    )
                    if (not (b in csub_m))
                    else None
                )
                if (not al_eq(tgts, sym("many")))
                else None
            )
            if pairp(tgts)
            else None
        )
        if (al_truthy(can) and
            (tail(tgts) is None) and
            (not al_num_eq(head(tgts), b)) and
            (head(tgts) in cold_m) and
            (not (head(tgts) in csub_m)) and
            (not al_truthy(xa_air_r1_blk_pinned_uses_p(blocks, head(tgts), dn)))):
            t0 = head(tgts)
            return xa_air_r1_sink_scan_blk(blocks, insts, al_wrap((i - 1)), b, cold_m, um, vt, taken, map_put(sink_m, t0, cons(ins, sink_m.get(t0))), csub_m, sunk_from, kept, True)
        elif (al_truthy(can) and
            pairp(tail(tgts)) and
            (tail(tail(tgts)) is None) and
            (not al_num_eq(head(tgts), b)) and
            (not al_num_eq(head(tail(tgts)), b)) and
            (head(tgts) in cold_m) and
            (head(tail(tgts)) in cold_m) and
            (not (head(tgts) in sunk_from)) and
            (not (head(tail(tgts)) in sunk_from)) and
            (not (head(tgts) in sink_m)) and
            (not (head(tail(tgts)) in sink_m)) and
            (not (head(tgts) in csub_m)) and
            (not (head(tail(tgts)) in csub_m)) and
            (not al_truthy(xa_air_r1_blk_pinned_uses_p(blocks, head(tgts), dn))) and
            (not al_truthy(xa_air_r1_blk_pinned_uses_p(blocks, head(tail(tgts)), dn)))):
            t0 = head(tgts)
            t1 = head(tail(tgts))
            dn2 = xa_air_opt_loop_fresh_blk(("_r1c_" + dn + "_"), "", t1, vt, taken)
            d0 = head(ds)
            ins2 = xa_air_mk_inst(
                [[dn2, xa_air_v_dst_type(d0)]],
                op,
                xa_air_inst_args(ins),
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            )
            sm1 = map_put(sink_m, t0, cons(ins, sink_m.get(t0)))
            sm2 = map_put(sm1, t1, cons(ins2, sm1.get(t1)))
            cs1 = map_put(csub_m, t1, map_put((csub_m.get(t1) if (t1 in csub_m) else {}), dn, [sym("var"), dn2]))
            return xa_air_r1_sink_scan_blk(blocks, insts, al_wrap((i - 1)), b, cold_m, um, vt, map_put(taken, dn2, True), sm2, cs1, sunk_from, kept, True)
        else:
            return xa_air_r1_sink_scan_blk(blocks, insts, al_wrap((i - 1)), b, cold_m, um, vt, taken, sink_m, csub_m, sunk_from, cons(ins, kept), chg)

# local
def xa_air_r1_cold_set(blocks: list[Any], b: int, nb: int, m):
    if (b >= nb):
        return m
    else:
        is_c = xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_vec_ref(blocks, b)), "cold")
        return xa_air_r1_cold_set(blocks, al_wrap((b + 1)), nb, (map_put(m, b, True) if al_truthy(is_c) else m))

# local
def xa_air_r1_sink_blks(blocks: list[Any], rrpo, cold_m, um, vt, taken, sink_m, csub_m, sunk_from, edits, chg):
    if (rrpo is None):
        return [edits, sink_m, csub_m, chg]
    elif (head(rrpo) in cold_m):
        return xa_air_r1_sink_blks(blocks, tail(rrpo), cold_m, um, vt, taken, sink_m, csub_m, sunk_from, edits, chg)
    else:
        b = head(rrpo)
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        r = xa_air_r1_sink_scan_blk(blocks, insts, al_wrap((al_len(insts) - 1)), b, cold_m, um, vt, taken, sink_m, csub_m, sunk_from, None, None)
        bchg = nth(4, r)
        ed1 = (
            map_put(edits, b, xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                nth(0, r),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            ))
            if al_truthy(bchg)
            else edits
        )
        return xa_air_r1_sink_blks(blocks, tail(rrpo), cold_m, um, vt, nth(1, r), nth(2, r), nth(3, r), (map_put(sunk_from, b, True) if al_truthy(bchg) else sunk_from), ed1, (chg if al_truthy(chg) else bchg))

# Tail-recursively split leading pinned instructions of list `ys` and insert forward-ordered `xs` after them.
# local
def xa_air_r1_prepend_list_loop(xs, ys, acc):
    if (pairp(ys) and al_truthy(xa_air_r1_pinned_inst_p(head(ys)))):
        return xa_air_r1_prepend_list_loop(xs, tail(ys), cons(head(ys), acc))
    else:
        return xa_rev_prepend(xa_rev_prepend(xs, acc), ys)

# Insert forward-ordered instructions `xs` immediately after the leading pinned-op prefix of list `ys`.
def xa_air_r1_prepend_list(xs, ys):
    if (xs is None):
        return ys
    else:
        return xa_air_r1_prepend_list_loop(xs, ys, None)

# Insert forward-ordered instructions `xs` immediately after the leading pinned-op prefix of `v`.
def xa_air_r1_prepend_vec(xs, v: list[Any], i: int, n: int, acc):
    pr = xa_air_r1_push_pinned(v, i, n, None)
    p = head(pr)
    a1 = xa_rev_prepend(xs, tail(pr))
    return xa_air_r1_copy_tail(v, p, n, a1)

# local
def xa_air_r1_subst_insts(insts: list[Any], i: int, n: int, sm, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        ins = al_vec_ref(insts, i)
        nas = xa_air_opt_subst_ops(xa_air_inst_args(ins), sm, None)
        return xa_air_r1_subst_insts(insts, al_wrap((i + 1)), n, sm, cons(
            xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                xa_air_inst_op(ins),
                nas,
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            ),
            acc
        ))

def xa_air_r1_sink_apply(blocks: list[Any], b: int, nb: int, edits, sink_m, csub_m, acc):
    if (b >= nb):
        return xa_air_list_to_vec(reverse(acc))
    else:
        b0 = (edits.get(b) if (b in edits) else al_vec_ref(blocks, b))
        snk = sink_m.get(b)
        csm = csub_m.get(b)
        i0 = xa_air_blk_insts(b0)
        i1 = (i0 if (csm is None) else xa_air_r1_subst_insts(i0, 0, al_len(i0), csm, None))
        t0 = xa_air_blk_term(b0)
        t1 = (
            t0
            if ((csm is None) or (t0 is None))
            else xa_air_mk_term(
                xa_air_term_op(t0),
                xa_air_opt_subst_ops(xa_air_term_args(t0), csm, None),
                xa_air_term_src(t0),
                xa_air_term_attrs(t0)
            )
        )
        i2 = (i1 if (snk is None) else xa_air_r1_prepend_vec(snk, i1, 0, al_len(i1), reverse(snk)))
        b1 = (
            b0
            if ((snk is None) and (csm is None))
            else xa_air_mk_blk(b, xa_air_blk_name(b0), xa_air_blk_params(b0), i2, t1, xa_air_blk_attrs(b0))
        )
        return xa_air_r1_sink_apply(blocks, al_wrap((b + 1)), nb, edits, sink_m, csub_m, cons(b1, acc))

# Public entry R1-B: Sink pure non-val-operand instructions used solely in 1-2 cold blocks (3 rounds for chains).
# local
def xa_air_opt_r1_sink_once(fn):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    vt = xa_air_fn_valtbl(fn)
    cold_m = xa_air_r1_cold_set(blocks, 0, nb, {})
    if al_num_eq(al_len(cold_m), 0):
        return fn
    else:
        pri = xa_air_opt_blks_pri(blocks, xa_air_fn_blkidx(fn))
        rpo = nth(1, pri)
        if (not al_num_eq(xa_list_len(rpo), nb)):
            return fn
        else:
            um = xa_air_r1_uses_blks(blocks, 0, nb, {})
            r = xa_air_r1_sink_blks(blocks, reverse(rpo), cold_m, um, vt, {}, {}, {}, {}, {}, None)
            if (not al_truthy(nth(3, r))):
                return fn
            else:
                return xa_air_opt_rebuild_fn(
                    fn,
                    xa_air_r1_sink_apply(blocks, 0, nb, nth(0, r), nth(1, r), nth(2, r), None)
                )

def xa_air_opt_r1_sink_cold_fn(fn):
    if (not al_truthy(xa_air_opt_loop_enabled_p(fn))):
        return fn
    else:
        f1 = xa_air_opt_r1_sink_once(fn)
        if al_eq(f1, fn):
            return fn
        else:
            f2 = xa_air_opt_r1_sink_once(f1)
            if al_eq(f2, f1):
                return f1
            else:
                return xa_air_opt_r1_sink_once(f2)

# Match single-pred `B2` with 0 params and 1 inst `(c2 = l.ult (i K2) ln; br c2 B3 Trap)` where `K2 >= k1`.
# local
def xa_air_r1_match_c2(blk, k1: int, ln, trap):
    ps = xa_air_blk_params(blk)
    insts = xa_air_blk_insts(blk)
    tm = xa_air_blk_term(blk)
    if (pairp(ps) or
        (not al_num_eq(al_len(insts), 1)) or
        (tm is None) or
        (not al_equal(str(xa_air_term_op(tm)), "br"))):
        return None
    else:
        i0 = insts[0]
        d0 = xa_air_inst_dsts(i0)
        a0 = xa_air_inst_args(i0)
        tas = xa_air_term_args(tm)
        if (al_equal(str(xa_air_inst_op(i0)), "l.ult") and
            pairp(d0) and
            (tail(d0) is None) and
            al_num_eq(xa_list_len(a0), 2) and
            al_eq(xa_air_v_op_tag(nth(0, a0)), sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(0, a0)))) and
            (xa_air_v_op_arg1(nth(0, a0)) >= k1) and
            (xa_air_v_op_arg1(nth(0, a0)) <= 1073741823) and
            al_eq(xa_air_v_op_tag(nth(1, a0)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(1, a0)), ln) and
            al_num_eq(xa_list_len(tas), 3) and
            al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(0, tas)), xa_air_v_dst_name(head(d0))) and
            al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) and
            al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")) and
            (xa_air_v_op_arg2(nth(2, tas)) is None) and
            al_equal(xa_air_v_op_arg1(nth(2, tas)), trap)):
            return [xa_air_v_op_arg1(nth(0, a0)), xa_air_v_dst_name(head(d0)), nth(1, tas)]
        else:
            return None

# Match single-pred `B2` with 0 params and 2 insts `(v2 = l.add base (i K2); c2 = l.ult v2 ln; br c2 B3 F2)`
# where `base` is either `x` (so `d = K2`) or `x`'s base `bx` (`x = l.add bx K1`, so `d = K2 - K1`), `1 <= d <= 16`.
# local
def xa_air_r1_match_bw2(blk, x, ln, bx, k1: int):
    ps = xa_air_blk_params(blk)
    insts = xa_air_blk_insts(blk)
    tm = xa_air_blk_term(blk)
    if (pairp(ps) or
        (not al_num_eq(al_len(insts), 2)) or
        (tm is None) or
        (not al_equal(str(xa_air_term_op(tm)), "br"))):
        return None
    else:
        i0 = insts[0]
        i1 = insts[1]
        d0 = xa_air_inst_dsts(i0)
        d1 = xa_air_inst_dsts(i1)
        a0 = xa_air_inst_args(i0)
        a1 = xa_air_inst_args(i1)
        tas = xa_air_term_args(tm)
        is_add = (
            (
                (
                    (
                        (
                            (
                                xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, a0)))
                                if al_eq(xa_air_v_op_tag(nth(1, a0)), sym("imm-i"))
                                else None
                            )
                            if al_eq(xa_air_v_op_tag(nth(0, a0)), sym("var"))
                            else None
                        )
                        if al_num_eq(xa_list_len(a0), 2)
                        else None
                    )
                    if (tail(d0) is None)
                    else None
                )
                if pairp(d0)
                else None
            )
            if al_equal(str(xa_air_inst_op(i0)), "l.add")
            else None
        )
        b0 = (xa_air_v_op_arg1(nth(0, a0)) if al_truthy(is_add) else None)
        k2 = (xa_air_v_op_arg1(nth(1, a0)) if al_truthy(is_add) else -1)
        dk = (k2 if (al_truthy(is_add) and al_equal(b0, x)) else (al_wrap((k2 - k1)) if (al_truthy(is_add) and (not (bx is None)) and al_equal(b0, bx)) else -1))
        if ((dk >= 1) and
            (dk <= 16) and
            al_equal(str(xa_air_inst_op(i1)), "l.ult") and
            pairp(d1) and
            (tail(d1) is None) and
            al_num_eq(xa_list_len(a1), 2) and
            al_eq(xa_air_v_op_tag(nth(0, a1)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(0, a1)), xa_air_v_dst_name(head(d0))) and
            al_eq(xa_air_v_op_tag(nth(1, a1)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(1, a1)), ln) and
            al_num_eq(xa_list_len(tas), 3) and
            al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(0, tas)), xa_air_v_dst_name(head(d1))) and
            al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) and
            (xa_air_v_op_arg2(nth(1, tas)) is None) and
            al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref"))):
            return [
                dk,
                xa_air_v_dst_name(head(d0)),
                xa_air_v_dst_name(head(d1)),
                xa_air_v_op_arg1(nth(1, tas)),
                nth(2, tas),
                i0
            ]
        else:
            return None

# Unwrap `x = (l.add bx (i K1))` (`1 <= K1 <= 16`) in `def-m`, returning `(cons bx K1)` or `(cons nil 0)`.
# local
def xa_air_r1_addk_of(x, def_m):
    ins = def_m.get(x)
    if ((ins is None) or (not al_equal(str(xa_air_inst_op(ins)), "l.add"))):
        return cons(None, 0)
    else:
        as_ = xa_air_inst_args(ins)
        if (al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))) and
            (xa_air_v_op_arg1(nth(1, as_)) >= 1) and
            (xa_air_v_op_arg1(nth(1, as_)) <= 16)):
            return cons(xa_air_v_op_arg1(nth(0, as_)), xa_air_v_op_arg1(nth(1, as_)))
        else:
            return cons(None, 0)

# Compute map of all blocks dominated by `root` under `idom` (for SSA-dominance checks).
def xa_air_r1_dom_set(blocks: list[Any], b: int, nb: int, root: int, idom, m):
    if (b >= nb):
        return m
    else:
        return xa_air_r1_dom_set(blocks, al_wrap((b + 1)), nb, root, idom, (map_put(m, b, True) if al_truthy(xa_air_r1_dom_p(root, b, idom, nb)) else m))

# Scan blocks for C1 (const-const same-trap `l.ult`) and C2 (different-fallback `x <u ln` + `x+d <u ln`).
# Tracks bypassed inner blocks in `skip-m` so a bypassed `B2` can never be chained as a new outer block.
# local
def xa_air_r1_bce_scan(blocks: list[Any], b: int, nb: int, blkidx, idom, pred_cnt, len_m, def_m, vt, taken, lim_m, ins_m, pre_m, skip_m, edits, extra, chg):
    if (b >= nb):
        return [edits, ins_m, pre_m, extra, chg]
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        n = al_len(insts)
        tm = xa_air_blk_term(blk)
        if ((n < 1) or
            (tm is None) or
            (not al_equal(str(xa_air_term_op(tm)), "br")) or
            (b in edits) or
            (b in skip_m)):
            return xa_air_r1_bce_scan(blocks, al_wrap((b + 1)), nb, blkidx, idom, pred_cnt, len_m, def_m, vt, taken, lim_m, ins_m, pre_m, skip_m, edits, extra, chg)
        else:
            last = al_vec_ref(insts, al_wrap((n - 1)))
            ld = xa_air_inst_dsts(last)
            la = xa_air_inst_args(last)
            tas = xa_air_term_args(tm)
            ok_ult = (
                al_equal(str(xa_air_inst_op(last)), "l.ult") and
                (
                    pairp(ld) and
                    (
                        al_bool((tail(ld) is None)) and
                        (
                            al_bool(al_num_eq(xa_list_len(la), 2)) and
                            (
                                al_eq(xa_air_v_op_tag(nth(1, la)), sym("var")) and
                                (
                                    al_bool(al_num_eq(xa_list_len(tas), 3)) and
                                    (
                                        al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) and
                                        (
                                            al_equal(xa_air_v_op_arg1(nth(0, tas)), xa_air_v_dst_name(head(ld))) and
                                            (
                                                al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) and
                                                (
                                                    al_bool((xa_air_v_op_arg2(nth(1, tas)) is None)) and
                                                    al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref"))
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
            b2id = (blkidx.get(xa_air_v_op_arg1(nth(1, tas))) if al_truthy(ok_ult) else None)
            b2_ok = (
                al_bool((not (b2id is None))) and
                (
                    al_bool((not al_num_eq(b2id, b))) and
                    (
                        al_equal(pred_cnt.get(b2id), 1) and
                        (
                            al_bool((not (b2id in edits))) and
                            (al_bool((not (b2id in skip_m))) and al_bool((not (b2id in pre_m))))
                        )
                    )
                )
            )
            ln = (xa_air_v_op_arg1(nth(1, la)) if al_truthy(ok_ult) else None)
            c1nm = (xa_air_v_dst_name(head(ld)) if al_truthy(ok_ult) else None)
            if (al_truthy(b2_ok) and
                al_eq(xa_air_v_op_tag(nth(0, la)), sym("imm-i")) and
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(0, la)))) and
                (xa_air_v_op_arg1(nth(0, la)) >= 0) and
                (xa_air_v_op_arg2(nth(2, tas)) is None) and
                al_truthy((
                    lambda mc:
                        (
                            (
                                xa_air_sbb_no_escape_p(
                                    blocks,
                                    0,
                                    nb,
                                    map_put(map_put({}, b, True), b2id, True),
                                    map_put(map_put({}, c1nm, True), nth(1, mc), True)
                                )
                                if (not al_truthy(xa_air_sbb_bref_uses_any_p(
                                    xa_air_v_op_arg2(nth(2, mc)),
                                    map_put(map_put({}, c1nm, True), nth(1, mc), True)
                                )))
                                else None
                            )
                            if (not (mc is None))
                            else None
                        )
                )(xa_air_r1_match_c2(al_vec_ref(blocks, b2id), xa_air_v_op_arg1(nth(0, la)), ln, xa_air_v_op_arg1(nth(2, tas)))))):
                mc = xa_air_r1_match_c2(al_vec_ref(blocks, b2id), xa_air_v_op_arg1(nth(0, la)), ln, xa_air_v_op_arg1(nth(2, tas)))
                nlast = xa_air_mk_inst(
                    ld,
                    "l.ult",
                    [[sym("imm-i"), nth(0, mc)], nth(1, la)],
                    xa_air_inst_facts(last),
                    xa_air_inst_src(last),
                    xa_air_inst_attrs(last)
                )
                ninsts = xa_air_list_to_vec(reverse(cons(nlast, xa_air_opt_gvn_prefix(insts, 0, al_wrap((n - 1)), None))))
                ntm = xa_air_mk_term(
                    "br",
                    [nth(0, tas), nth(2, mc), nth(2, tas)],
                    xa_air_term_src(tm),
                    xa_air_term_attrs(tm)
                )
                nblk = xa_air_mk_blk(b, xa_air_blk_name(blk), xa_air_blk_params(blk), ninsts, ntm, xa_air_blk_attrs(blk))
                return xa_air_r1_bce_scan(blocks, al_wrap((b + 1)), nb, blkidx, idom, pred_cnt, len_m, def_m, vt, taken, lim_m, ins_m, pre_m, map_put(skip_m, b2id, True), map_put(edits, b, nblk), extra, True)
            elif (al_truthy(b2_ok) and
                al_eq(xa_air_v_op_tag(nth(0, la)), sym("var")) and
                (ln in len_m) and
                (not al_truthy(xa_air_sbb_bref_uses_any_p(xa_air_v_op_arg2(nth(2, tas)), map_put({}, c1nm, True)))) and
                al_truthy((
                    lambda x:
                        (
                            lambda ak:
                                (
                                    lambda mb:
                                        (
                                            None
                                            if (mb is None)
                                            else (
                                                lambda b3id:
                                                    (
                                                        lambda v2nm:
                                                            (
                                                                lambda c2nm:
                                                                    (
                                                                        lambda f2r:
                                                                            (
                                                                                lambda f2_clean:
                                                                                    (
                                                                                        lambda v2_dead:
                                                                                            (
                                                                                                lambda b3_ok:
                                                                                                    (
                                                                                                        (
                                                                                                            xa_air_sbb_no_escape_p(
                                                                                                                blocks,
                                                                                                                0,
                                                                                                                nb,
                                                                                                                map_put(map_put({}, b, True), b2id, True),
                                                                                                                map_put(map_put({}, c1nm, True), c2nm, True)
                                                                                                            )
                                                                                                            if al_truthy((v2_dead if al_truthy(v2_dead) else b3_ok))
                                                                                                            else None
                                                                                                        )
                                                                                                        if al_truthy(f2_clean)
                                                                                                        else None
                                                                                                    )
                                                                                            )((
                                                                                                    (
                                                                                                        (
                                                                                                            (
                                                                                                                (
                                                                                                                    (
                                                                                                                        (
                                                                                                                            (
                                                                                                                                xa_air_sbb_no_escape_p(
                                                                                                                                    blocks,
                                                                                                                                    0,
                                                                                                                                    nb,
                                                                                                                                    map_put(xa_air_r1_dom_set(blocks, 0, nb, b3id, idom, {}), b2id, True),
                                                                                                                                    map_put({}, v2nm, True)
                                                                                                                                )
                                                                                                                                if (not al_truthy(xa_air_r1_blk_pinned_uses_p(blocks, b3id, v2nm)))
                                                                                                                                else None
                                                                                                                            )
                                                                                                                            if (not (b3id in skip_m))
                                                                                                                            else None
                                                                                                                        )
                                                                                                                        if (not (b3id in pre_m))
                                                                                                                        else None
                                                                                                                    )
                                                                                                                    if (xa_air_blk_params(al_vec_ref(blocks, b3id)) is None)
                                                                                                                    else None
                                                                                                                )
                                                                                                                if al_equal(pred_cnt.get(b3id), 1)
                                                                                                                else None
                                                                                                            )
                                                                                                            if (not al_num_eq(b3id, b2id))
                                                                                                            else None
                                                                                                        )
                                                                                                        if (not al_num_eq(b3id, b))
                                                                                                        else None
                                                                                                    )
                                                                                                    if (not (b3id is None))
                                                                                                    else None
                                                                                                ))
                                                                                    )(xa_air_sbb_no_escape_p(blocks, 0, nb, map_put({}, b2id, True), map_put({}, v2nm, True)))
                                                                            )(al_bool((not al_truthy(xa_air_sbb_bref_uses_any_p(
                                                                                    xa_air_v_op_arg2(f2r),
                                                                                    map_put(map_put(map_put({}, v2nm, True), c2nm, True), c1nm, True)
                                                                                )))))
                                                                    )(nth(4, mb))
                                                            )(nth(2, mb))
                                                    )(nth(1, mb))
                                            )(blkidx.get(nth(3, mb)))
                                        )
                                )(xa_air_r1_match_bw2(al_vec_ref(blocks, b2id), x, ln, head(ak), tail(ak)))
                        )(xa_air_r1_addk_of(x, def_m))
                )(xa_air_v_op_arg1(nth(0, la))))):
                x = xa_air_v_op_arg1(nth(0, la))
                ak = xa_air_r1_addk_of(x, def_m)
                mb = xa_air_r1_match_bw2(al_vec_ref(blocks, b2id), x, ln, head(ak), tail(ak))
                k = nth(0, mb)
                v2nm = nth(1, mb)
                b3nm = nth(3, mb)
                b3id = blkidx.get(b3nm)
                f2ref = nth(4, mb)
                i0 = nth(5, mb)
                v2_dead = xa_air_sbb_no_escape_p(blocks, 0, nb, map_put({}, b2id, True), map_put({}, v2nm, True))
                lkey = (ln + ":" + number_to_string(k))
                hit = lim_m.get(lkey)
                lm_nm = (
                    hit
                    if (not (hit is None))
                    else xa_air_opt_loop_fresh_blk(("_r1l_" + ln + "_"), "", k, vt, taken)
                )
                ge_nm = (
                    None
                    if (not (hit is None))
                    else xa_air_opt_loop_fresh_blk(("_r1g_" + ln + "_"), "", k, vt, map_put(taken, lm_nm, True))
                )
                dm_nm = (
                    None
                    if (not (hit is None))
                    else xa_air_opt_loop_fresh_blk(
                        ("_r1d_" + ln + "_"),
                        "",
                        k,
                        vt,
                        map_put(map_put(taken, lm_nm, True), ge_nm, True)
                    )
                )
                tk0 = (
                    taken
                    if (not (hit is None))
                    else map_put(map_put(map_put(taken, lm_nm, True), ge_nm, True), dm_nm, True)
                )
                cf_nm = xa_air_opt_loop_fresh_blk(("_r1f_" + number_to_string(b) + "_"), "", k, vt, tk0)
                cs_nm = xa_air_opt_loop_fresh_blk(
                    ("_r1s_" + number_to_string(b) + "_"),
                    "",
                    k,
                    vt,
                    map_put(tk0, cf_nm, True)
                )
                bs_nm = xa_air_opt_loop_fresh_blk(
                    ("r1bw_sl_" + number_to_string(b) + "_"),
                    "",
                    k,
                    blkidx,
                    map_put(map_put(tk0, cf_nm, True), cs_nm, True)
                )
                tk1 = map_put(map_put(map_put(tk0, cf_nm, True), cs_nm, True), bs_nm, True)
                ex = (
                    None
                    if (not (hit is None))
                    else [
                        xa_air_mk_inst([[ge_nm, "b1"]], "l.uge", [[sym("var"), ln], [sym("imm-i"), k]], None, None, None),
                        xa_air_mk_inst([[dm_nm, "i64"]], "l.sub", [[sym("var"), ln], [sym("imm-i"), k]], None, None, None),
                        xa_air_mk_inst(
                            [[lm_nm, "i64"]],
                            "l.select",
                            [[sym("var"), ge_nm], [sym("var"), dm_nm], [sym("imm-i"), 0]],
                            None,
                            None,
                            None
                        )
                    ]
                )
                db = len_m.get(ln)
                ins_m1 = (ins_m if (ex is None) else map_put(ins_m, db, cons(cons(ln, ex), ins_m.get(db))))
                nlast = xa_air_mk_inst(
                    [[cf_nm, "b1"]],
                    "l.ult",
                    [[sym("var"), x], [sym("var"), lm_nm]],
                    xa_air_inst_facts(last),
                    xa_air_inst_src(last),
                    xa_air_inst_attrs(last)
                )
                ninsts = xa_air_list_to_vec(reverse(cons(nlast, xa_air_opt_gvn_prefix(insts, 0, al_wrap((n - 1)), None))))
                ntm = xa_air_mk_term(
                    "br",
                    [[sym("var"), cf_nm], [sym("blk-ref"), b3nm, None], [sym("blk-ref"), bs_nm, None]],
                    xa_air_term_src(tm),
                    xa_air_term_attrs(tm)
                )
                nblk = xa_air_mk_blk(b, xa_air_blk_name(blk), xa_air_blk_params(blk), ninsts, ntm, xa_air_blk_attrs(blk))
                sins = xa_air_mk_inst([[cs_nm, "b1"]], "l.ult", [[sym("var"), x], [sym("var"), ln]], None, None, None)
                stm = xa_air_mk_term(
                    "br",
                    [[sym("var"), cs_nm], f2ref, nth(2, tas)],
                    xa_air_term_src(tm),
                    xa_air_term_attrs(tm)
                )
                sblk = xa_air_mk_blk(-1, bs_nm, None, xa_air_list_to_vec([sins]), stm, ["cold"])
                pre_m1 = (pre_m if al_truthy(v2_dead) else map_put(pre_m, b3id, [i0]))
                return xa_air_r1_bce_scan(blocks, al_wrap((b + 1)), nb, blkidx, idom, pred_cnt, len_m, def_m, vt, tk1, (map_put(lim_m, lkey, lm_nm) if (hit is None) else lim_m), ins_m1, pre_m1, map_put(skip_m, b2id, True), map_put(edits, b, nblk), cons(sblk, extra), True)
            else:
                return xa_air_r1_bce_scan(blocks, al_wrap((b + 1)), nb, blkidx, idom, pred_cnt, len_m, def_m, vt, taken, lim_m, ins_m, pre_m, skip_m, edits, extra, chg)

# local
def xa_air_r1_bce_merge(blocks: list[Any], b: int, nb: int, edits, ins_m, pre_m, acc):
    if (b >= nb):
        return xa_air_list_to_vec(reverse(acc))
    else:
        b0 = (edits.get(b) if (b in edits) else al_vec_ref(blocks, b))
        ps = ins_m.get(b)
        pr = pre_m.get(b)
        i0 = (xa_air_blk_insts(b0) if (ps is None) else xa_air_bp_apply_ins(xa_air_blk_insts(b0), ps))
        i1 = (i0 if (pr is None) else xa_air_r1_prepend_vec(pr, i0, 0, al_len(i0), reverse(pr)))
        b1 = (
            b0
            if ((ps is None) and (pr is None))
            else xa_air_mk_blk(
                xa_air_blk_id(b0),
                xa_air_blk_name(b0),
                xa_air_blk_params(b0),
                i1,
                xa_air_blk_term(b0),
                xa_air_blk_attrs(b0)
            )
        )
        return xa_air_r1_bce_merge(blocks, al_wrap((b + 1)), nb, edits, ins_m, pre_m, cons(b1, acc))

# Public entry R1-C: Consecutive const-ult + different-fallback `(x <u len) && (x+d <u len)` BCE window merge.
def xa_air_opt_r1_bce_win_fn(fn):
    if (not al_truthy(xa_air_opt_loop_enabled_p(fn))):
        return fn
    else:
        blocks = xa_air_fn_blocks(fn)
        nb = al_len(blocks)
        if (nb < 3):
            return fn
        else:
            blkidx = xa_air_fn_blkidx(fn)
            vt = xa_air_fn_valtbl(fn)
            idom = nth(2, xa_air_opt_blks_pri(blocks, blkidx))
            len_m = xa_air_bp_objlen_def_blk(blocks, 0, nb, vt, {})
            sc = xa_air_r1_scan_blks(blocks, 0, nb, {}, {}, {}, {})
            pred_cnt = xa_air_opt_l_dp_pred_counts(blocks, 0, nb, blkidx, {})
            r = xa_air_r1_bce_scan(blocks, 0, nb, blkidx, idom, pred_cnt, len_m, nth(0, sc), vt, {}, {}, {}, {}, {}, {}, None, None)
            if (not al_truthy(nth(4, r))):
                return fn
            else:
                mblks = xa_air_r1_bce_merge(blocks, 0, nb, nth(0, r), nth(1, r), nth(2, r), None)
                ex = reverse(nth(3, r))
                fblks = (mblks if (ex is None) else xa_air_opt_l_append_blks(mblks, 0, nb, ex, None))
                return xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn, fblks))

# Verify a single-function AIR text passes `xa-air-verify-mod` both before and after the selected pass (`'cs` or `'u2`).
# local
def xa_air_r1_st_pass_ok_p(src, mod_name, kind):
    p = xa_air_parse_str(src)
    m0 = (None if al_truthy(xa_air_err_p(p)) else tail(p))
    v0 = (None if (m0 is None) else xa_air_verify_mod(m0))
    f0 = (None if (m0 is None) else head(xa_air_mod_funcs(m0)))
    f1 = (None if (f0 is None) else (xa_air_opt_l_cold_sink_fn(f0) if al_eq(kind, sym("cs")) else head(xa_air_opt_uiv2_fn_ex(f0))))
    v1 = (None if (f1 is None) else xa_air_verify_mod(xa_air_mk_mod(mod_name, None, [f1], None)))
    return (
        al_bool((not (v0 is None))) and
        (
            al_bool((not (head(v0) is None))) and
            (al_bool((not (v1 is None))) and al_bool((not (head(v1) is None))))
        )
    )

# Check `xa-air-opt-l-cold-sink-fn` preserves leading `h.refine` prefixes and skips defs consumed by pinned ops.
def xa_air_r1_st_cs_pin_ok_p():
    s1 = ("(air-module r2_cs_pin1\n" + "  (func f_cs1 ((v val) (n i64) (c0 b1)) -> (i64)\n" + "    (attrs (effects read trap div noreturn) loop-opt)\n" + "    (block entry ((v val) (n i64) (c0 b1)) (jump (hdr (i 0))))\n" + "    (block hdr ((i i64)) (attrs loop-header)\n" + "      (= (k i64) (l.add i (i 12345))) (= (cc b1) (l.lt i n)) (br cc body ex_chk))\n" + "    (block body () (= (i1 i64) (l.add i (i 1))) (jump (hdr i1)))\n" + "    (block ex_chk () (br c0 ex_ref ex_alt))\n" + "    (block ex_ref () (= (vr val) (h.refine v (fact (kind vec))))\n" + "      (= (ln i64) (l.load (type i64) vr (i 3))) (= (r i64) (l.add k ln)) (ret r))\n" + "    (block ex_alt () (ret (i 0)))))\n")
    s2 = ("(air-module r2_cs_pin2\n" + "  (func f_cs2 ((n i64) (c0 b1)) -> (i64)\n" + "    (attrs (effects read trap div noreturn) loop-opt)\n" + "    (block entry ((n i64) (c0 b1)) (jump (hdr (i 0))))\n" + "    (block hdr ((i i64)) (attrs loop-header)\n" + "      (= (k i64) (l.shl i (i 3))) (= (kv val) (l.fix.word k) (attr tag0 t))\n" + "      (= (cc b1) (l.lt i n)) (br cc body ex_chk))\n" + "    (block body () (= (i1 i64) (l.add i (i 1))) (jump (hdr i1)))\n" + "    (block ex_chk () (br c0 ex_ref ex_alt))\n" + "    (block ex_ref () (= (kr val) (h.refine kv (fact fix)))\n" + "      (= (kb i64) (l.val.bits kr)) (ret kb))\n" + "    (block ex_alt () (ret (i 0)))))\n")
    return (
        xa_air_r1_st_pass_ok_p(s2, "r2_cs_pin2", sym("cs"))
        if al_truthy(xa_air_r1_st_pass_ok_p(s1, "r2_cs_pin1", sym("cs")))
        else None
    )

# Check `xa-air-opt-uiv2-fn-ex` preserves leading `h.refine` on exits/headers and rejects pinned uses of unboxed params.
def xa_air_r1_st_uiv2_pin_ok_p():
    s1 = ("(air-module r2_u2_pin1\n" + "  (func f_u21 ((v val) (n val (fix)) (c0 b1)) -> (val)\n" + "    (attrs (effects read trap div noreturn) loop-opt)\n" + "    (block entry ((v val) (n val (fix)) (c0 b1)) (= (z val) (h.const (i 0)) (facts fix)) (jump (hdr z)))\n" + "    (block hdr ((bi val (fix))) (attrs loop-header)\n" + "      (= (ib i64) (l.val.bits bi)) (= (nb i64) (l.val.bits n)) (= (cc b1) (l.lt ib nb)) (br cc body ex_chk))\n" + "    (block body () (= (i8 i64) (l.add ib (i 8))) (= (ni val) (l.fix.word i8) (attr tag0 t)) (jump (hdr ni)))\n" + "    (block ex_chk () (br c0 ex_ref ex_alt))\n" + "    (block ex_ref () (= (vr val) (h.refine v (fact (kind vec)))) (= (ln i64) (l.load (type i64) vr (i 3))) (ret bi))\n" + "    (block ex_alt () (ret n))))\n")
    s2 = ("(air-module r2_u2_pin2\n" + "  (func f_u22 ((v val) (n val (fix))) -> (val)\n" + "    (attrs (effects read trap div noreturn) loop-opt)\n" + "    (block entry ((v val) (n val (fix))) (= (z val) (h.const (i 0)) (facts fix)) (jump (hdr z)))\n" + "    (block hdr ((bi val (fix))) (attrs loop-header)\n" + "      (= (vr val) (h.refine v (fact (kind vec))))\n" + "      (= (ib i64) (l.val.bits bi)) (= (nb i64) (l.val.bits n)) (= (cc b1) (l.lt ib nb)) (br cc body done))\n" + "    (block body () (= (i8 i64) (l.add ib (i 8))) (= (ni val) (l.fix.word i8) (attr tag0 t)) (jump (hdr ni)))\n" + "    (block done () (ret n))))\n")
    s3 = ("(air-module r2_u2_pin3\n" + "  (func f_u23 ((n val (fix)) (c0 b1)) -> (val)\n" + "    (attrs (effects read trap div noreturn) loop-opt)\n" + "    (block entry ((n val (fix)) (c0 b1)) (= (z val) (h.const (i 0)) (facts fix)) (jump (hdr z)))\n" + "    (block hdr ((bi val (fix))) (attrs loop-header)\n" + "      (= (ib i64) (l.val.bits bi)) (= (nb i64) (l.val.bits n)) (= (cc b1) (l.lt ib nb)) (br cc body ex_chk))\n" + "    (block body () (= (i8 i64) (l.add ib (i 8))) (= (ni val) (l.fix.word i8) (attr tag0 t)) (jump (hdr ni)))\n" + "    (block ex_chk () (br c0 ex_ref ex_alt))\n" + "    (block ex_ref () (= (br1 val) (h.refine bi (fact fix))) (ret br1))\n" + "    (block ex_alt () (ret n))))\n")
    return (
        (
            xa_air_r1_st_pass_ok_p(s3, "r2_u2_pin3", sym("u2"))
            if al_truthy(xa_air_r1_st_pass_ok_p(s2, "r2_u2_pin2", sym("u2")))
            else None
        )
        if al_truthy(xa_air_r1_st_pass_ok_p(s1, "r2_u2_pin1", sym("u2")))
        else None
    )

# Check `xa-air-pwf-chain-inst-p` rejects pinned `h.refine` ops from straight-line PWF store-chain cloning.
def xa_air_r1_st_pwf_pin_ok_p():
    ref_ins = xa_air_mk_inst(
        [["r", "val"]],
        "h.refine",
        [[sym("var"), "v"], [sym("imm-fact"), "fix"]],
        None,
        None,
        None
    )
    return al_bool((not al_truthy(xa_air_pwf_chain_inst_p(ref_ins))))

