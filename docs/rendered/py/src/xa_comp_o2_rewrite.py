# [Alien pure view (python) | 180 fns, 0 structs | 0 effectful]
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
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Explicit-stack symbol collector gathering all existing names in scope so SRA temporaries never collide.
def xa_o2_sra_used_loop(stk, acc):
    if (stk is None):
        return acc
    else:
        x = head(stk)
        rem = tail(stk)
        if symbolp(x):
            return xa_o2_sra_used_loop(rem, xa_avl_put(str(x), True, acc))
        elif pairp(x):
            return xa_o2_sra_used_loop(cons(head(x), cons(tail(x), rem)), acc)
        else:
            return xa_o2_sra_used_loop(rem, acc)

# Initializes the collision-avoidance symbol set for `-O2` scalar replacement of aggregates (SRA).
def xa_o2_sra_used_init(exprs, bnds, kept):
    return xa_o2_sra_used_loop([exprs, bnds, kept], None)

# Allocates a fresh `__sra_<n>` temporary symbol disjoint from local names, functions, and globals.
def xa_o2_sra_fresh_sym(ctr, used, eshad, funs, globs):
    nm = ("__sra_" + str(ctr))
    if ((not (xa_sb_has_p(nm, used) is None)) or
        (not (xa_sb_has_p(nm, eshad) is None)) or
        (not (xa_sb_get(nm, funs) is None)) or
        (not (xa_sb_get(nm, globs) is None)) or
        (not (xa_sb_get(string_downcase(nm), globs) is None))):
        return xa_o2_sra_fresh_sym((ctr + 1), used, eshad, funs, globs)
    else:
        return cons(string_to_symbol(nm), cons((ctr + 1), xa_avl_put(nm, True, used)))

# Allocates one `__sra_<n>` binding per field of a scalar-replaced `cons`, `vec`, or raw struct constructor.
def xa_o2_sra_mk_syms(elems, ctr, used, eshad, funs, globs, syms_acc, rev_bnds):
    if (elems is None):
        return [reverse(syms_acc), rev_bnds, ctr, used]
    else:
        fr = xa_o2_sra_fresh_sym(ctr, used, eshad, funs, globs)
        s = head(fr)
        nctr = head(tail(fr))
        nused = tail(tail(fr))
        return xa_o2_sra_mk_syms(tail(elems), nctr, nused, eshad, funs, globs, cons(s, syms_acc), cons([s, head(elems)], rev_bnds))

# Runs gradual type inference inside the `-O2` AST rewriter using the current `tenv`, `mset`, and `ctxinfo`.
def xa_o2_rw_infer_typ(expr, tenv, mset, ctxinfo):
    typtbl = nth(3, ctxinfo)
    ftypes = (None if (typtbl is None) else head(typtbl))
    stypes = (None if (typtbl is None) else head(tail(typtbl)))
    return xa_typ_infer_val(expr, tenv, [nth(0, ctxinfo), ftypes, stypes, mset, sym("sound"), nth(1, ctxinfo)])

# Verifies every field expression of a raw-f64/raw-i64 struct has the exact required element type before
# SRA eliminates its tag check.
def xa_o2_sra_all_typ_p(es, want, tenv, mset, ctxinfo):
    if (es is None):
        return True
    elif al_equal(xa_o2_rw_infer_typ(head(es), tenv, mset, ctxinfo), want):
        return xa_o2_sra_all_typ_p(tail(es), want, tenv, mset, ctxinfo)
    else:
        return None

# Verifies slot 0 of a raw struct constructor is a constant quoted symbol or symbol before SRA.
def xa_o2_sra_tag_const_p(e):
    return (al_bool((not (xa_o2_eq_sym_q(e) is None))) or symbolp(e))

# Recognizes an SRA-eligible constructor RHS (`cons`, `vec`, or type-verified raw-f64/raw-i64 struct) and
# returns its layout spec.
def xa_o2_sra_rhs_spec(rhs, shad, rhs_tenv, mset, ctxinfo):
    if ((pairp(rhs) is None) or (symbolp(head(rhs)) is None)):
        return None
    else:
        hn = str(head(rhs))
        args = tail(rhs)
        if (not (xa_o2_shadowed_p(hn, shad) is None)):
            return None
        elif (al_equal(hn, "cons") and al_equal(xa_list_len(args), 2)):
            return [sym("cons"), 0, 2, args]
        elif al_equal(hn, "vec"):
            return [sym("vec"), 0, xa_list_len(args), args]
        elif al_equal(hn, "__xa_raw_f64_struct"):
            nlen = xa_list_len(args)
            if ((nlen >= 2) and
                (nlen <= 7) and
                al_truthy(xa_o2_sra_tag_const_p(head(args))) and
                al_truthy(xa_o2_sra_all_typ_p(tail(args), "f64", rhs_tenv, mset, ctxinfo))):
                return [sym("__xa_raw_f64_struct"), 0, nlen, args]
            else:
                return None
        elif al_equal(hn, "__xa_raw_i64_struct"):
            nlen = xa_list_len(args)
            if ((nlen >= 2) and
                (nlen <= 7) and
                al_truthy(xa_o2_sra_tag_const_p(head(args))) and
                al_truthy(xa_o2_sra_all_typ_p(tail(args), 1, rhs_tenv, mset, ctxinfo))):
                return [sym("__xa_raw_i64_struct"), 0, nlen, args]
            else:
                return None
        else:
            return None

# Checks whether a consumer call on an SRA candidate is a statically in-bounds field read, length, or type predicate.
def xa_o2_sra_valid_read_p(kind, minidx, n, elems_or_cnt, hn, args, argc):
    if al_eq(kind, sym("cons")):
        return (
            al_equal(argc, 1) and
            (
                al_equal(hn, "car") or
                (
                    al_equal(hn, "cdr") or
                    (al_equal(hn, "pairp") or (al_equal(hn, "null") or al_equal(hn, "not")))
                )
            )
        )
    elif (al_equal(argc, 1) and (al_equal(hn, "vecp") or al_equal(hn, "null") or al_equal(hn, "not"))):
        return True
    elif (al_equal(argc, 1) and (al_equal(hn, "vec-len") or al_equal(hn, "len"))):
        return True
    elif (al_equal(argc, 2) and (al_equal(hn, "vec-ref") or al_equal(hn, "at"))):
        ci = nth(1, args)
        return (numberp(ci) and (al_bool((ci >= minidx)) and al_bool((ci < elems_or_cnt))))
    else:
        return (
            (
                (
                    lambda ci:
                        (numberp(ci) and (al_bool((ci >= 1)) and al_bool((ci < elems_or_cnt))))
                )(nth(1, args))
                if ((al_eq(kind, sym("__xa_raw_f64_struct")) and al_equal(hn, "__xa_raw_f64_ref")) or
                    (al_eq(kind, sym("__xa_raw_i64_struct")) and al_equal(hn, "__xa_raw_i64_ref")))
                else None
            )
            if al_equal(argc, 2)
            else None
        )

# Pushes expressions with `(imm-shad op-shad in-lam)` onto the `-O2` SRA non-escape verifier stack.
def xa_o2_sra_push_check(es, imm, op, in_lam, stk):
    if (es is None):
        return stk
    else:
        return xa_o2_sra_push_check(tail(es), imm, op, in_lam, cons([head(es), imm, op, in_lam], stk))

# Queues all `cond` test and body expressions onto the SRA non-escape check stack.
def xa_o2_sra_push_cond_chk(cls, imm, op, in_lam, stk):
    if (cls is None):
        return stk
    else:
        cl = head(cls)
        if pairp(cl):
            return xa_o2_sra_push_cond_chk(tail(cls), imm, op, in_lam, xa_o2_sra_push_check(cl, imm, op, in_lam, stk))
        else:
            return xa_o2_sra_push_cond_chk(tail(cls), imm, op, in_lam, stk)

# Queues all `case` clause bodies onto the SRA non-escape check stack.
def xa_o2_sra_push_case_chk(cls, imm, op, in_lam, stk):
    if (cls is None):
        return stk
    else:
        cl = head(cls)
        if pairp(cl):
            return xa_o2_sra_push_case_chk(tail(cls), imm, op, in_lam, xa_o2_sra_push_check(tail(cl), imm, op, in_lam, stk))
        else:
            return xa_o2_sra_push_case_chk(tail(cls), imm, op, in_lam, stk)

# Queues `let*` initializers and body with incrementally updated shadow sets for SRA non-escape checking.
def xa_o2_sra_letstar_chk(bnds, body, imm, op, in_lam, stk):
    if (bnds is None):
        return cons(True, xa_o2_sra_push_check(body, imm, op, in_lam, stk))
    else:
        b0 = head(bnds)
        if ((pairp(b0) is None) or (symbolp(head(b0)) is None) or (pairp(tail(b0)) is None)):
            return None
        else:
            bnm = str(head(b0))
            nimm = xa_avl_put(bnm, True, imm)
            nop = xa_avl_put(bnm, True, op)
            return xa_o2_sra_letstar_chk(tail(bnds), body, nimm, nop, in_lam, cons([nth(1, b0), imm, op, in_lam], stk))

# Explicit-stack non-escape check proving an aggregate binding is only used in valid non-escaping reads,
# predicates, or `if` truthiness.
def xa_o2_sra_check_loop(stk, vname, kind, minidx, nlen):
    if (stk is None):
        return True
    else:
        it = head(stk)
        rem = tail(stk)
        expr = nth(0, it)
        imm = nth(1, it)
        op = nth(2, it)
        in_lam = nth(3, it)
        if symbolp(expr):
            if (al_equal(str(expr), vname) and (xa_sb_has_p(vname, imm) is None)):
                return None
            else:
                return xa_o2_sra_check_loop(rem, vname, kind, minidx, nlen)
        elif (pairp(expr) is None):
            return xa_o2_sra_check_loop(rem, vname, kind, minidx, nlen)
        else:
            hd = head(expr)
            args = tail(expr)
            if (symbolp(hd) is None):
                return xa_o2_sra_check_loop(xa_o2_sra_push_check(expr, imm, op, in_lam, rem), vname, kind, minidx, nlen)
            else:
                hn = str(hd)
                if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
                    return xa_o2_sra_check_loop(rem, vname, kind, minidx, nlen)
                elif (al_equal(hn, vname) and (xa_sb_has_p(vname, imm) is None)):
                    return None
                elif al_equal(hn, "lambda"):
                    if ((pairp(args) is None) or (xa_o2_sc_all_syms_p(head(args)) is None)):
                        return None
                    else:
                        nimm = xa_sym_set_add_list(head(args), imm)
                        nop = xa_sym_set_add_list(head(args), op)
                        return xa_o2_sra_check_loop(xa_o2_sra_push_check(tail(args), nimm, nop, True, rem), vname, kind, minidx, nlen)
                elif al_equal(hn, "let"):
                    if ((pairp(args) is None) or
                        (pairp(tail(args)) is None) or
                        (xa_o2_sc_let_bnds_ok_p(head(args)) is None)):
                        return None
                    else:
                        bnds = head(args)
                        bnames = xa_o2_let_bnd_names(bnds, None)
                        nimm = xa_sym_set_add_list(bnames, imm)
                        nop = xa_sym_set_add_list(bnames, op)
                        s1 = xa_o2_sra_push_check(tail(args), nimm, nop, in_lam, rem)
                        return xa_o2_sra_check_loop(xa_o2_sra_push_check(xa_o2_collect_rhss(bnds, None), imm, op, in_lam, s1), vname, kind, minidx, nlen)
                elif al_equal(hn, "let*"):
                    if ((pairp(args) is None) or (pairp(tail(args)) is None)):
                        return None
                    else:
                        lr = xa_o2_sra_letstar_chk(head(args), tail(args), imm, op, in_lam, rem)
                        if (lr is None):
                            return None
                        else:
                            return xa_o2_sra_check_loop(tail(lr), vname, kind, minidx, nlen)
                elif al_equal(hn, "mv-let"):
                    if ((pairp(args) is None) or
                        (pairp(tail(args)) is None) or
                        (pairp(tail(tail(args))) is None) or
                        (xa_o2_sc_all_syms_p(head(args)) is None)):
                        return None
                    else:
                        nimm = xa_sym_set_add_list(head(args), imm)
                        nop = xa_sym_set_add_list(head(args), op)
                        s1 = xa_o2_sra_push_check(tail(tail(args)), nimm, nop, in_lam, rem)
                        return xa_o2_sra_check_loop(cons([nth(1, args), imm, op, in_lam], s1), vname, kind, minidx, nlen)
                elif al_equal(hn, "cond"):
                    return xa_o2_sra_check_loop(xa_o2_sra_push_cond_chk(args, imm, op, in_lam, rem), vname, kind, minidx, nlen)
                elif al_equal(hn, "case"):
                    if ((pairp(args) is None) or (pairp(tail(args)) is None)):
                        return None
                    else:
                        return xa_o2_sra_check_loop(cons([head(args), imm, op, in_lam], xa_o2_sra_push_case_chk(tail(args), imm, op, in_lam, rem)), vname, kind, minidx, nlen)
                elif al_equal(hn, "__xa_setq"):
                    if ((pairp(args) is None) or (symbolp(head(args)) is None) or (pairp(tail(args)) is None)):
                        return None
                    elif (al_equal(str(head(args)), vname) and (xa_sb_has_p(vname, imm) is None)):
                        return None
                    else:
                        return xa_o2_sra_check_loop(xa_o2_sra_push_check(tail(args), imm, op, in_lam, rem), vname, kind, minidx, nlen)
                else:
                    argc = xa_list_len(args)
                    if ((in_lam is None) and
                        (xa_sb_has_p(vname, imm) is None) and
                        al_equal(hn, "if") and
                        (al_equal(argc, 2) or al_equal(argc, 3)) and
                        al_truthy(xa_o2_is_var_p(head(args), vname))):
                        return xa_o2_sra_check_loop(xa_o2_sra_push_check(tail(args), imm, op, in_lam, rem), vname, kind, minidx, nlen)
                    elif ((in_lam is None) and
                        (xa_sb_has_p(vname, imm) is None) and
                        (xa_o2_shadowed_p(hn, op) is None) and
                        pairp(args) and
                        al_truthy(xa_o2_is_var_p(head(args), vname)) and
                        al_truthy(xa_o2_sra_valid_read_p(kind, minidx, nlen, nlen, hn, args, argc))):
                        return xa_o2_sra_check_loop(rem, vname, kind, minidx, nlen)
                    else:
                        return xa_o2_sra_check_loop(xa_o2_sra_push_check(args, imm, op, in_lam, rem), vname, kind, minidx, nlen)

# Maps each SRA-eligible read (`car`/`cdr`/`vec-ref`/`len`/`pairp`/`vecp`/`null`) to its replacement scalar
# temp or constant.
def xa_o2_sra_repl_val(hn, args, kind, nlen, syms):
    if al_eq(kind, sym("cons")):
        if al_equal(hn, "car"):
            return nth(0, syms)
        elif al_equal(hn, "cdr"):
            return nth(1, syms)
        elif al_equal(hn, "pairp"):
            return [sym("quote"), True]
        else:
            return None
    elif al_equal(hn, "vecp"):
        return [sym("quote"), True]
    elif (al_equal(hn, "null") or al_equal(hn, "not")):
        return None
    elif (al_equal(hn, "vec-len") or al_equal(hn, "len")):
        return nlen
    else:
        return nth(nth(1, args), syms)

# Explicit-stack list rewriter replacing reads of a scalar-replaced aggregate with scalar temps or constants.
def xa_o2_sra_rw_list(xs, imm, op, kstk, vname, kind, minidx, nlen, syms):
    if (xs is None):
        return xa_o2_sra_rw_cont(None, kstk, vname, kind, minidx, nlen, syms)
    else:
        return xa_o2_sra_rw_eval(head(xs), imm, op, cons([0, None, tail(xs), imm, op], kstk), vname, kind, minidx, nlen, syms)

# Explicit-stack SRA rewriter processing `case` clause bodies.
def xa_o2_sra_rw_clauses(cls, imm, op, kstk, vname, kind, minidx, nlen, syms):
    if (cls is None):
        return xa_o2_sra_rw_cont(None, kstk, vname, kind, minidx, nlen, syms)
    else:
        cl0 = head(cls)
        return xa_o2_sra_rw_list(tail(cl0), imm, op, cons([4, None, tail(cls), head(cl0), imm, op], kstk), vname, kind, minidx, nlen, syms)

# Explicit-stack SRA rewriter threading shadow sets across `let*` bindings and body.
def xa_o2_sra_rw_letstar(bnds, body, imm, op, kstk, vname, kind, minidx, nlen, syms):
    if (bnds is None):
        return xa_o2_sra_rw_list(body, imm, op, cons([1, [sym("let*"), None]], kstk), vname, kind, minidx, nlen, syms)
    else:
        b0 = head(bnds)
        return xa_o2_sra_rw_eval(nth(1, b0), imm, op, cons([2, sym("let*"), None, tail(bnds), body, head(b0), imm, op, True], kstk), vname, kind, minidx, nlen, syms)

# Explicit-stack SRA AST rewriter replacing field reads with `__sra_*` temps and `(if v ...)` tests with `(if 't ...)`.
def xa_o2_sra_rw_eval(expr, imm, op, kstk, vname, kind, minidx, nlen, syms):
    if (pairp(expr) is None):
        return xa_o2_sra_rw_cont(expr, kstk, vname, kind, minidx, nlen, syms)
    else:
        hd = head(expr)
        args = tail(expr)
        if (symbolp(hd) is None):
            return xa_o2_sra_rw_list(expr, imm, op, kstk, vname, kind, minidx, nlen, syms)
        else:
            hn = str(hd)
            if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
                return xa_o2_sra_rw_cont(expr, kstk, vname, kind, minidx, nlen, syms)
            else:
                argc = xa_list_len(args)
                if ((xa_sb_has_p(vname, imm) is None) and
                    (xa_o2_shadowed_p(hn, op) is None) and
                    pairp(args) and
                    al_truthy(xa_o2_is_var_p(head(args), vname)) and
                    al_truthy(xa_o2_sra_valid_read_p(kind, minidx, nlen, nlen, hn, args, argc))):
                    return xa_o2_sra_rw_cont(xa_o2_sra_repl_val(hn, args, kind, nlen, syms), kstk, vname, kind, minidx, nlen, syms)
                elif ((xa_sb_has_p(vname, imm) is None) and
                    al_equal(hn, "if") and
                    (al_equal(argc, 2) or al_equal(argc, 3)) and
                    al_truthy(xa_o2_is_var_p(head(args), vname))):
                    return xa_o2_sra_rw_list(tail(args), imm, op, cons([1, [sym("if"), [sym("quote"), True]]], kstk), vname, kind, minidx, nlen, syms)
                elif al_equal(hn, "let"):
                    bnds = head(args)
                    if (bnds is None):
                        return xa_o2_sra_rw_list(tail(args), imm, op, cons([1, [hd, None]], kstk), vname, kind, minidx, nlen, syms)
                    else:
                        b0 = head(bnds)
                        return xa_o2_sra_rw_eval(nth(1, b0), imm, op, cons([2, hd, None, tail(bnds), tail(args), head(b0), imm, op, None], kstk), vname, kind, minidx, nlen, syms)
                elif al_equal(hn, "let*"):
                    return xa_o2_sra_rw_letstar(head(args), tail(args), imm, op, kstk, vname, kind, minidx, nlen, syms)
                elif al_equal(hn, "cond"):
                    if (args is None):
                        return xa_o2_sra_rw_cont([hd], kstk, vname, kind, minidx, nlen, syms)
                    else:
                        return xa_o2_sra_rw_list(head(args), imm, op, cons([3, None, tail(args), imm, op], cons([1, [hd]], kstk)), vname, kind, minidx, nlen, syms)
                elif al_equal(hn, "case"):
                    return xa_o2_sra_rw_eval(head(args), imm, op, cons([5, hd, tail(args), imm, op], kstk), vname, kind, minidx, nlen, syms)
                elif al_equal(hn, "mv-let"):
                    vars = head(args)
                    nimm = xa_sym_set_add_list(vars, imm)
                    nop = xa_sym_set_add_list(vars, op)
                    return xa_o2_sra_rw_eval(nth(1, args), imm, op, cons([8, vars, tail(tail(args)), nimm, nop], kstk), vname, kind, minidx, nlen, syms)
                elif al_equal(hn, "lambda"):
                    nimm = xa_sym_set_add_list(head(args), imm)
                    nop = xa_sym_set_add_list(head(args), op)
                    return xa_o2_sra_rw_list(tail(args), nimm, nop, cons([1, [hd, head(args)]], kstk), vname, kind, minidx, nlen, syms)
                elif al_equal(hn, "__xa_setq"):
                    return xa_o2_sra_rw_list(tail(args), imm, op, cons([1, [hd, head(args)]], kstk), vname, kind, minidx, nlen, syms)
                else:
                    return xa_o2_sra_rw_list(args, imm, op, cons([1, [hd]], kstk), vname, kind, minidx, nlen, syms)

# Continuation handler for `xa-o2-sra-rw-eval` rebuilding rewritten forms after scalar replacement.
def xa_o2_sra_rw_cont(val, kstk, vname, kind, minidx, nlen, syms):
    if (kstk is None):
        return val
    else:
        fr = head(kstk)
        rem = tail(kstk)
        fk = head(fr)
        if al_equal(fk, 0):
            ndone = cons(val, nth(1, fr))
            todo = nth(2, fr)
            if (todo is None):
                return xa_o2_sra_rw_cont(reverse(ndone), rem, vname, kind, minidx, nlen, syms)
            else:
                return xa_o2_sra_rw_eval(head(todo), nth(3, fr), nth(4, fr), cons([0, ndone, tail(todo), nth(3, fr), nth(4, fr)], rem), vname, kind, minidx, nlen, syms)
        elif al_equal(fk, 1):
            return xa_o2_sra_rw_cont(xa_append_fast(nth(1, fr), val), rem, vname, kind, minidx, nlen, syms)
        elif al_equal(fk, 2):
            hd = nth(1, fr)
            vsym = nth(5, fr)
            ndone = cons([vsym, val], nth(2, fr))
            btodo = nth(3, fr)
            body = nth(4, fr)
            cimm = nth(6, fr)
            cop = nth(7, fr)
            isstar = nth(8, fr)
            bnm = str(xa_mac_bnd_var([vsym, None]))
            nimm = (xa_avl_put(bnm, True, cimm) if al_truthy(isstar) else cimm)
            nop = (xa_avl_put(bnm, True, cop) if al_truthy(isstar) else cop)
            if (btodo is None):
                rbnds = reverse(ndone)
                bnames = xa_o2_let_bnd_names(rbnds, None)
                fimm = (nimm if al_truthy(isstar) else xa_sym_set_add_list(bnames, cimm))
                fop = (nop if al_truthy(isstar) else xa_sym_set_add_list(bnames, cop))
                return xa_o2_sra_rw_list(body, fimm, fop, cons([1, [hd, rbnds]], rem), vname, kind, minidx, nlen, syms)
            else:
                bn = head(btodo)
                return xa_o2_sra_rw_eval(nth(1, bn), nimm, nop, cons([2, hd, ndone, tail(btodo), body, head(bn), nimm, nop, isstar], rem), vname, kind, minidx, nlen, syms)
        elif al_equal(fk, 3):
            ndone = cons(val, nth(1, fr))
            todo = nth(2, fr)
            if (todo is None):
                return xa_o2_sra_rw_cont(reverse(ndone), rem, vname, kind, minidx, nlen, syms)
            else:
                return xa_o2_sra_rw_list(head(todo), nth(3, fr), nth(4, fr), cons([3, ndone, tail(todo), nth(3, fr), nth(4, fr)], rem), vname, kind, minidx, nlen, syms)
        elif al_equal(fk, 4):
            ncl = cons(nth(3, fr), val)
            ndone = cons(ncl, nth(1, fr))
            todo = nth(2, fr)
            if (todo is None):
                return xa_o2_sra_rw_cont(reverse(ndone), rem, vname, kind, minidx, nlen, syms)
            else:
                nxt = head(todo)
                return xa_o2_sra_rw_list(tail(nxt), nth(4, fr), nth(5, fr), cons([4, ndone, tail(todo), head(nxt), nth(4, fr), nth(5, fr)], rem), vname, kind, minidx, nlen, syms)
        elif al_equal(fk, 5):
            return xa_o2_sra_rw_clauses(nth(2, fr), nth(3, fr), nth(4, fr), cons([1, [nth(1, fr), val]], rem), vname, kind, minidx, nlen, syms)
        else:
            return xa_o2_sra_rw_list(nth(2, fr), nth(3, fr), nth(4, fr), cons([1, [sym("mv-let"), nth(1, fr), val]], rem), vname, kind, minidx, nlen, syms)

# Attempts `-O2` SRA on a `cons`/`vec`/raw-struct binding: checks non-escape, allocates scalar temps, and
# rewrites all reads.
def xa_o2_try_sra(vname, rhs, scope, allb, kept, mset, globs, rhs_shad, body_shad, rhs_tenv, ctxinfo):
    if (not (xa_sb_has_p(vname, mset) is None)):
        return None
    else:
        sp = xa_o2_sra_rhs_spec(rhs, rhs_shad, rhs_tenv, mset, ctxinfo)
        if (sp is None):
            return None
        else:
            kind = nth(0, sp)
            minidx = nth(1, sp)
            nlen = nth(2, sp)
            elems = nth(3, sp)
            if (xa_o2_sra_check_loop(xa_o2_sra_push_check(scope, None, body_shad, None, None), vname, kind, minidx, nlen) is None):
                return None
            else:
                used = xa_o2_sra_used_init(scope, allb, kept)
                funs = (None if (ctxinfo is None) else nth(1, ctxinfo))
                mk = xa_o2_sra_mk_syms(elems, 0, used, body_shad, funs, globs, None, None)
                syms = nth(0, mk)
                rev_bnds_2 = nth(1, mk)
                rw = xa_o2_sra_rw_list(scope, None, body_shad, None, vname, kind, minidx, nlen, syms)
                return cons(rev_bnds_2, rw)

# Wrapper invoking `xa-o2-strict-fixnum-p` inside the `-O2` AST rewriter from `ctxinfo`.
def xa_o2_rw_strict_fixnum_p(expr, sfenv, shad, tenv, mset, ctxinfo):
    curfn = nth(0, ctxinfo)
    funs = nth(1, ctxinfo)
    typtbl = nth(3, ctxinfo)
    totalset = xa_nth_safe(4, ctxinfo)
    globs = xa_nth_safe(7, ctxinfo)
    ftypes = (None if (typtbl is None) else head(typtbl))
    stypes = (None if (typtbl is None) else head(tail(typtbl)))
    tstate = [curfn, ftypes, stypes, mset, sym("sound"), funs]
    return xa_o2_strict_fixnum_p(expr, sfenv, shad, tenv, tstate, totalset, globs)

# Evaluates sound gradual types for each element of a `(vec ...)` constructor expression.
def xa_o2_rw_elem_types_loop(xs, tenv, mset, ctxinfo, acc):
    if (xs is None):
        return reverse(acc)
    else:
        return xa_o2_rw_elem_types_loop(tail(xs), tenv, mset, ctxinfo, cons(xa_o2_rw_infer_typ(head(xs), tenv, mset, ctxinfo), acc))

# Returns the list of sound element types when `rhs` is an unshadowed `(vec ...)` constructor, else nil.
def xa_o2_rw_vec_elem_types(rhs, shad, tenv, mset, ctxinfo):
    if (pairp(rhs) and
        symbolp(head(rhs)) and
        al_equal(str(head(rhs)), "vec") and
        (xa_o2_shadowed_p("vec", shad) is None) and
        pairp(tail(rhs))):
        return xa_o2_rw_elem_types_loop(tail(rhs), tenv, mset, ctxinfo, None)
    else:
        return None

# Extends `cvenv` across parallel `let` bindings with sound `(vec ...)` element types for unmutated, non-duplicate bindings.
def xa_o2_rw_bind_let_cvenv(rbnds, allb, oshad, otenv, ocv, mset, ctxinfo, acc):
    if (rbnds is None):
        return acc
    else:
        b = head(rbnds)
        bnm = str(xa_mac_bnd_var(b))
        cv = (
            None
            if ((not (xa_sb_has_p(bnm, mset) is None)) or (xa_o2_bce_count_bnd(allb, bnm, 0) > 1))
            else xa_o2_rw_vec_elem_types(nth(1, b), oshad, otenv, mset, ctxinfo)
        )
        return xa_o2_rw_bind_let_cvenv(tail(rbnds), allb, oshad, otenv, ocv, mset, ctxinfo, xa_avl_put(bnm, cv, acc))

# Extends `tenv` across parallel `let` bindings with inferred types of unmutated RHSs.
def xa_o2_rw_bind_let_tenv(rbnds, otenv, mset, ctxinfo, acc):
    if (rbnds is None):
        return acc
    else:
        b = head(rbnds)
        bnm = str(xa_mac_bnd_var(b))
        bt = (
            0
            if (not (xa_sb_has_p(bnm, mset) is None))
            else xa_o2_rw_infer_typ(nth(1, b), otenv, mset, ctxinfo)
        )
        return xa_o2_rw_bind_let_tenv(tail(rbnds), otenv, mset, ctxinfo, xa_avl_put(bnm, bt, acc))

# Extends `sfenv` across parallel `let` bindings with strict-fixnum proofs for unmutated, non-duplicate bindings.
def xa_o2_rw_bind_let_sfenv(rbnds, allb, oshad, otenv, osf, mset, ctxinfo, acc):
    if (rbnds is None):
        return acc
    else:
        b = head(rbnds)
        bnm = str(xa_mac_bnd_var(b))
        ok = (
            None
            if ((not (xa_sb_has_p(bnm, mset) is None)) or (xa_o2_bce_count_bnd(allb, bnm, 0) > 1))
            else xa_o2_rw_strict_fixnum_p(nth(1, b), osf, oshad, otenv, mset, ctxinfo)
        )
        return xa_o2_rw_bind_let_sfenv(tail(rbnds), allb, oshad, otenv, osf, mset, ctxinfo, xa_avl_put(bnm, (True if al_truthy(ok) else None), acc))

# Bottom-up `-O2` optimizer for parallel `let`: tries SRA, slice sinking, copy prop, CSE, and trap-free DCE
# per binding.
def xa_o2_simplify_let_loop(bnds, allb, idx, body, mset, globs, shad, bshad, otenv, osf, ctxinfo, kept):
    if (bnds is None):
        rk = reverse(kept)
        if (rk is None):
            return xa_o2_wrap_body_exprs(body)
        else:
            return cons(sym("let"), cons(rk, body))
    else:
        b = head(bnds)
        vname = str(xa_mac_bnd_var(b))
        rhs = nth(1, b)
        keep = (True if pairp(head(b)) else xa_o2_let_other_binds_p(allb, idx, 0, vname))
        sra = (
            None
            if al_truthy(keep)
            else xa_o2_try_sra(vname, rhs, body, allb, kept, mset, globs, shad, bshad, otenv, ctxinfo)
        )
        if (not (sra is None)):
            return xa_o2_simplify_let_loop(tail(bnds), allb, (idx + 1), tail(sra), mset, globs, shad, bshad, otenv, osf, ctxinfo, xa_append_fast(head(sra), kept))
        else:
            sl = (
                xa_o2_slice_call_p(rhs)
                if ((keep is None) and al_truthy(xa_o2_all_trapfree_pure_rhss_p(tail(bnds), shad)))
                else None
            )
            rw = (
                None
                if ((sl is None) or
                    al_truthy(xa_o2_let_other_binds_p(allb, idx, 0, vname)) or
                    al_truthy(xa_o2_let_other_binds_p(allb, idx, 0, xa_o2_imm_name(nth(0, sl)))) or
                    al_truthy(xa_o2_let_other_binds_p(allb, idx, 0, xa_o2_imm_name(nth(1, sl)))) or
                    al_truthy(xa_o2_let_other_binds_p(allb, idx, 0, xa_o2_imm_name(nth(2, sl)))))
                else xa_o2_try_sink_slice(vname, rhs, body, mset, globs, shad, bshad)
            )
            if (not (rw is None)):
                return xa_o2_simplify_let_loop(tail(bnds), allb, (idx + 1), rw, mset, globs, shad, bshad, otenv, osf, ctxinfo, kept)
            else:
                cp = (
                    None
                    if (al_truthy(keep) or al_truthy(xa_o2_uniq_sym_p(rhs, ctxinfo)))
                    else xa_o2_try_copy_prop_let(vname, rhs, allb, idx, body, mset, globs, xa_sb_has_p("t", shad), shad)
                )
                if (not (cp is None)):
                    return xa_o2_simplify_let_loop(tail(bnds), allb, (idx + 1), tail(cp), mset, globs, shad, bshad, otenv, osf, ctxinfo, kept)
                else:
                    cse = (
                        None
                        if al_truthy(keep)
                        else xa_o2_try_cse_in(vname, rhs, body, allb, idx, None, shad, otenv, mset, globs, ctxinfo)
                    )
                    if (not (cse is None)):
                        return xa_o2_simplify_let_loop(tail(bnds), allb, (idx + 1), cse, mset, globs, shad, bshad, otenv, osf, ctxinfo, cons(b, kept))
                    elif ((keep is None) and
                        (xa_sb_has_p(vname, mset) is None) and
                        al_truthy(xa_o2_tf_pure_in_p(rhs, shad, otenv, osf, mset, ctxinfo)) and
                        (xa_exprs_use_var_p(body, vname) is None)):
                        return xa_o2_simplify_let_loop(tail(bnds), allb, (idx + 1), body, mset, globs, shad, bshad, otenv, osf, ctxinfo, kept)
                    else:
                        return xa_o2_simplify_let_loop(tail(bnds), allb, (idx + 1), body, mset, globs, shad, bshad, otenv, osf, ctxinfo, cons(b, kept))

# Bottom-up `-O2` optimizer for `let*` (right-to-left): tries SRA, slice sinking, copy prop, CSE, and trap-free DCE.
def xa_o2_simplify_letstar_loop(rbnds, renvs, curbody, kept, mset, globs, ctxinfo):
    if (rbnds is None):
        if (kept is None):
            return xa_o2_wrap_body_exprs(curbody)
        else:
            return cons(sym("let*"), cons(kept, curbody))
    else:
        b = head(rbnds)
        env = head(renvs)
        vname = str(xa_mac_bnd_var(b))
        rhs = nth(1, b)
        scope = (curbody if (kept is None) else [cons(sym("let*"), cons(kept, curbody))])
        shad = nth(0, env)
        rhs_tenv = nth(1, env)
        rhs_sfenv = nth(2, env)
        sra = (
            None
            if pairp(head(b))
            else xa_o2_try_sra(vname, rhs, scope, rbnds, kept, mset, globs, shad, shad, rhs_tenv, ctxinfo)
        )
        if (not (sra is None)):
            return xa_o2_simplify_letstar_loop(tail(rbnds), tail(renvs), tail(sra), reverse(head(sra)), mset, globs, ctxinfo)
        else:
            rw = (None if pairp(head(b)) else xa_o2_try_sink_slice(vname, rhs, scope, mset, globs, shad, shad))
            if (not (rw is None)):
                return xa_o2_simplify_letstar_loop(tail(rbnds), tail(renvs), rw, None, mset, globs, ctxinfo)
            else:
                cp = (
                    None
                    if (pairp(head(b)) or al_truthy(xa_o2_uniq_sym_p(rhs, ctxinfo)))
                    else xa_o2_try_copy_prop_letstar(vname, rhs, scope, mset, globs, xa_sb_has_p("t", shad), shad)
                )
                if (not (cp is None)):
                    return xa_o2_simplify_letstar_loop(tail(rbnds), tail(renvs), tail(cp), None, mset, globs, ctxinfo)
                else:
                    cse = (
                        None
                        if pairp(head(b))
                        else xa_o2_try_cse_in(vname, rhs, scope, rbnds, 0, True, shad, rhs_tenv, mset, globs, ctxinfo)
                    )
                    if (not (cse is None)):
                        if (kept is None):
                            return xa_o2_simplify_letstar_loop(tail(rbnds), tail(renvs), cse, [b], mset, globs, ctxinfo)
                        else:
                            return xa_o2_simplify_letstar_loop(tail(rbnds), tail(renvs), tail(tail(head(cse))), cons(b, head(tail(head(cse)))), mset, globs, ctxinfo)
                    elif ((pairp(head(b)) is None) and
                        (xa_sb_has_p(vname, mset) is None) and
                        al_truthy(xa_o2_tf_pure_in_p(rhs, shad, rhs_tenv, rhs_sfenv, mset, ctxinfo)) and
                        (xa_exprs_use_var_p(scope, vname) is None)):
                        return xa_o2_simplify_letstar_loop(tail(rbnds), tail(renvs), curbody, kept, mset, globs, ctxinfo)
                    else:
                        return xa_o2_simplify_letstar_loop(tail(rbnds), tail(renvs), curbody, cons(b, kept), mset, globs, ctxinfo)

# Dispatches `-O2` binding-level simplification for `let` vs `let*`, reusing precomputed reversed `let*` env snapshots.
def xa_o2_simplify_let_with(hd, bnds, rbnds, renvs, body, mset, globs, shad, otenv, osf, ctxinfo):
    if al_equal(str(hd), "let*"):
        return xa_o2_simplify_letstar_loop(rbnds, renvs, body, None, mset, globs, ctxinfo)
    else:
        bshad = xa_sym_set_add_list(xa_o2_let_bnd_names(bnds, None), shad)
        return xa_o2_simplify_let_loop(bnds, bnds, 0, body, mset, globs, shad, bshad, otenv, osf, ctxinfo, None)

# Explicit-stack list driver for `-O2` bottom-up AST simplification and constructor expansion.
def xa_o2_rw_list(xs, shad, tenv, sfenv, cvenv, kstk, mset, globs, ctxinfo):
    if (xs is None):
        return xa_o2_rw_cont(None, kstk, mset, globs, ctxinfo)
    else:
        return xa_o2_rw_eval(head(xs), shad, tenv, sfenv, cvenv, cons([0, None, tail(xs), shad, tenv, sfenv, cvenv], kstk), mset, globs, ctxinfo)

# Explicit-stack rewriter simplifying `case` clause bodies while preserving key datums.
def xa_o2_rw_clauses(cls, shad, tenv, sfenv, cvenv, kstk, mset, globs, ctxinfo):
    if (cls is None):
        return xa_o2_rw_cont(None, kstk, mset, globs, ctxinfo)
    else:
        cl0 = head(cls)
        return xa_o2_rw_list(tail(cl0), shad, tenv, sfenv, cvenv, cons([4, None, tail(cls), head(cl0), shad, tenv, sfenv, cvenv], kstk), mset, globs, ctxinfo)

# Explicit-stack `-O2` rewriter evaluating `let`/`let*` RHSs and threading updated `shad`, `tenv`, `sfenv`, and `cvenv`.
def xa_o2_rw_let(hd, args, shad, tenv, sfenv, cvenv, kstk, mset, globs, ctxinfo):
    bnds = head(args)
    body = tail(args)
    if (bnds is None):
        return xa_o2_rw_list(body, shad, tenv, sfenv, cvenv, cons([9, hd, None, shad, tenv, sfenv, None, None], kstk), mset, globs, ctxinfo)
    else:
        b0 = head(bnds)
        isstar = al_eq(hd, sym("let*"))
        return xa_o2_rw_eval(nth(1, b0), shad, tenv, sfenv, cvenv, cons(
            [
                2,
                hd,
                None,
                tail(bnds),
                body,
                head(b0),
                shad,
                isstar,
                shad,
                tenv,
                tenv,
                sfenv,
                sfenv,
                cvenv,
                cvenv,
                None
            ],
            kstk
        ), mset, globs, ctxinfo)

# Explicit-stack `-O2` rewriter simplifying every test and body expression of a `cond` form.
def xa_o2_rw_cond(hd, args, shad, tenv, sfenv, cvenv, kstk, mset, globs, ctxinfo):
    if (args is None):
        return xa_o2_rw_cont([hd], kstk, mset, globs, ctxinfo)
    else:
        return xa_o2_rw_list(head(args), shad, tenv, sfenv, cvenv, cons([3, None, tail(args), shad, tenv, sfenv, cvenv], kstk), mset, globs, ctxinfo)

# Core explicit-stack `-O2` bottom-up AST rewriter dispatching special forms, shadowing, and simplification.
def xa_o2_rw_eval(expr, shad, tenv, sfenv, cvenv, kstk, mset, globs, ctxinfo):
    if (pairp(expr) is None):
        return xa_o2_rw_cont(expr, kstk, mset, globs, ctxinfo)
    else:
        hd = head(expr)
        args = tail(expr)
        if (symbolp(hd) is None):
            return xa_o2_rw_list(expr, shad, tenv, sfenv, cvenv, kstk, mset, globs, ctxinfo)
        else:
            __xar_case_k = hd
            if al_equal(__xar_case_k, sym("quote")):
                return xa_o2_rw_cont(expr, kstk, mset, globs, ctxinfo)
            elif al_equal(__xar_case_k, sym("let")) or al_equal(__xar_case_k, sym("let*")):
                return xa_o2_rw_let(hd, args, shad, tenv, sfenv, cvenv, kstk, mset, globs, ctxinfo)
            elif al_equal(__xar_case_k, sym("cond")):
                return xa_o2_rw_cond(hd, args, shad, tenv, sfenv, cvenv, kstk, mset, globs, ctxinfo)
            elif al_equal(__xar_case_k, sym("mv-let")):
                return xa_o2_rw_eval(nth(1, args), shad, tenv, sfenv, cvenv, cons(
                    [
                        6,
                        head(args),
                        tail(tail(args)),
                        xa_sym_set_add_list(head(args), shad),
                        xa_typ_env_shadow(head(args), tenv),
                        xa_o2_sfenv_shadow(head(args), sfenv),
                        xa_o2_sfenv_shadow(head(args), cvenv)
                    ],
                    kstk
                ), mset, globs, ctxinfo)
            elif al_equal(__xar_case_k, sym("lambda")):
                nshad = xa_sym_set_add_list(head(args), shad)
                ntenv = xa_typ_env_shadow(head(args), tenv)
                nsf = xa_o2_sfenv_shadow(head(args), sfenv)
                ncv = xa_o2_sfenv_shadow(head(args), cvenv)
                return xa_o2_rw_list(tail(args), nshad, ntenv, nsf, ncv, cons([1, [hd, head(args)]], kstk), mset, globs, ctxinfo)
            elif al_equal(__xar_case_k, sym("case")):
                return xa_o2_rw_eval(head(args), shad, tenv, sfenv, cvenv, cons([5, hd, tail(args), shad, tenv, sfenv, cvenv], kstk), mset, globs, ctxinfo)
            else:
                hn = str(hd)
                if ((al_len(hn) > 0) and al_num_eq(al_at(hn, 0), 95)):
                    if al_equal(hn, "__xa_vec_lit"):
                        return xa_o2_rw_cont(expr, kstk, mset, globs, ctxinfo)
                    elif al_equal(hn, "__xa_setq"):
                        return xa_o2_rw_list(tail(args), shad, tenv, sfenv, cvenv, cons([1, [hd, head(args)]], kstk), mset, globs, ctxinfo)
                    else:
                        if ((args is None) or
                            ((pairp(head(args)) is None) and
                                ((tail(args) is None) or ((pairp(nth(1, args)) is None) and (tail(tail(args)) is None))))):
                            c1 = xa_o2_simplify_call(hd, args, shad)
                            exp = (
                                xa_o2_try_expand_ctor_call(hn, args, shad, ctxinfo, tenv, cvenv, mset)
                                if (pairp(c1) and al_eq(head(c1), hd))
                                else None
                            )
                            return xa_o2_rw_cont((c1 if (exp is None) else tail(exp)), kstk, mset, globs, ctxinfo)
                        else:
                            return xa_o2_rw_list(args, shad, tenv, sfenv, cvenv, cons([8, hd, shad, tenv, cvenv], kstk), mset, globs, ctxinfo)
                elif ((args is None) or
                    ((pairp(head(args)) is None) and
                        ((tail(args) is None) or ((pairp(nth(1, args)) is None) and (tail(tail(args)) is None))))):
                    c1 = xa_o2_simplify_call(hd, args, shad)
                    exp = (
                        xa_o2_try_expand_ctor_call(hn, args, shad, ctxinfo, tenv, cvenv, mset)
                        if (pairp(c1) and al_eq(head(c1), hd))
                        else None
                    )
                    return xa_o2_rw_cont((c1 if (exp is None) else tail(exp)), kstk, mset, globs, ctxinfo)
                else:
                    return xa_o2_rw_list(args, shad, tenv, sfenv, cvenv, cons([8, hd, shad, tenv, cvenv], kstk), mset, globs, ctxinfo)

# Continuation handler for `xa-o2-rw-eval` applying call simplification, ctor expansion, `let`/`mv-let`/`case` folding.
def xa_o2_rw_cont(val, kstk, mset, globs, ctxinfo):
    if (kstk is None):
        return val
    else:
        fr = head(kstk)
        rem = tail(kstk)
        kind = fr[0]
        __xar_case_k = kind
        if al_equal(__xar_case_k, 0):
            ndone = cons(val, fr[1])
            todo = fr[2]
            if (todo is None):
                return xa_o2_rw_cont(reverse(ndone), rem, mset, globs, ctxinfo)
            else:
                return xa_o2_rw_eval(head(todo), fr[3], fr[4], fr[5], fr[6], cons([0, ndone, tail(todo), fr[3], fr[4], fr[5], fr[6]], rem), mset, globs, ctxinfo)
        elif al_equal(__xar_case_k, 1):
            return xa_o2_rw_cont(xa_append_fast(fr[1], val), rem, mset, globs, ctxinfo)
        elif al_equal(__xar_case_k, 2):
            hd = fr[1]
            vsym = fr[5]
            ndone = cons([vsym, val], fr[2])
            btodo = fr[3]
            body = fr[4]
            cshad = fr[6]
            isstar = fr[7]
            oshad = fr[8]
            ctenv = fr[9]
            otenv = fr[10]
            csf = fr[11]
            osf = fr[12]
            ccv = fr[13]
            ocv = fr[14]
            renvs = fr[15]
            nrenvs = (cons([cshad, ctenv, csf], renvs) if al_truthy(isstar) else renvs)
            bnm = (str(xa_mac_bnd_var([vsym, None])) if al_truthy(isstar) else None)
            inm = (al_bool((not (xa_sb_has_p(bnm, mset) is None))) if al_truthy(isstar) else None)
            nshad = (xa_avl_put(bnm, True, cshad) if al_truthy(isstar) else cshad)
            ntenv = (
                xa_avl_put(bnm, (0 if al_truthy(inm) else xa_o2_rw_infer_typ(val, ctenv, mset, ctxinfo)), ctenv)
                if al_truthy(isstar)
                else ctenv
            )
            nsf = (
                xa_avl_put(
                    bnm,
                    (
                        True
                        if ((inm is None) and al_truthy(xa_o2_rw_strict_fixnum_p(val, csf, cshad, ctenv, mset, ctxinfo)))
                        else None
                    ),
                    csf
                )
                if al_truthy(isstar)
                else csf
            )
            ncv = (
                xa_avl_put(
                    bnm,
                    (None if al_truthy(inm) else xa_o2_rw_vec_elem_types(val, cshad, ctenv, mset, ctxinfo)),
                    ccv
                )
                if al_truthy(isstar)
                else ccv
            )
            if (btodo is None):
                rbnds = (None if al_truthy(isstar) else reverse(ndone))
                fshad = (nshad if al_truthy(isstar) else xa_sym_set_add_list(xa_o2_let_bnd_names(rbnds, None), cshad))
                ftenv = (ntenv if al_truthy(isstar) else xa_o2_rw_bind_let_tenv(rbnds, otenv, mset, ctxinfo, otenv))
                fsf = (
                    nsf
                    if al_truthy(isstar)
                    else xa_o2_rw_bind_let_sfenv(rbnds, rbnds, oshad, otenv, osf, mset, ctxinfo, osf)
                )
                fcv = (
                    ncv
                    if al_truthy(isstar)
                    else xa_o2_rw_bind_let_cvenv(rbnds, rbnds, oshad, otenv, ocv, mset, ctxinfo, ocv)
                )
                return xa_o2_rw_list(body, fshad, ftenv, fsf, fcv, cons([9, hd, rbnds, oshad, otenv, osf, ndone, nrenvs], rem), mset, globs, ctxinfo)
            else:
                bn = head(btodo)
                return xa_o2_rw_eval(nth(1, bn), nshad, ntenv, nsf, ncv, cons(
                    [
                        2,
                        hd,
                        ndone,
                        tail(btodo),
                        body,
                        head(bn),
                        nshad,
                        isstar,
                        oshad,
                        ntenv,
                        otenv,
                        nsf,
                        osf,
                        ncv,
                        ocv,
                        nrenvs
                    ],
                    rem
                ), mset, globs, ctxinfo)
        elif al_equal(__xar_case_k, 3):
            ndone = cons(val, fr[1])
            todo = fr[2]
            if (todo is None):
                return xa_o2_rw_cont(cons(sym("cond"), reverse(ndone)), rem, mset, globs, ctxinfo)
            else:
                return xa_o2_rw_list(head(todo), fr[3], fr[4], fr[5], fr[6], cons([3, ndone, tail(todo), fr[3], fr[4], fr[5], fr[6]], rem), mset, globs, ctxinfo)
        elif al_equal(__xar_case_k, 4):
            ncl = cons(fr[3], val)
            ndone = cons(ncl, fr[1])
            todo = fr[2]
            if (todo is None):
                return xa_o2_rw_cont(reverse(ndone), rem, mset, globs, ctxinfo)
            else:
                nxt = head(todo)
                return xa_o2_rw_list(tail(nxt), fr[4], fr[5], fr[6], fr[7], cons([4, ndone, tail(todo), head(nxt), fr[4], fr[5], fr[6], fr[7]], rem), mset, globs, ctxinfo)
        elif al_equal(__xar_case_k, 5):
            return xa_o2_rw_clauses(fr[2], fr[3], fr[4], fr[5], fr[6], cons([10, fr[1], val, fr[3]], rem), mset, globs, ctxinfo)
        elif al_equal(__xar_case_k, 6):
            return xa_o2_rw_list(fr[2], fr[3], fr[4], fr[5], fr[6], cons([7, fr[1], val], rem), mset, globs, ctxinfo)
        elif al_equal(__xar_case_k, 7):
            return xa_o2_rw_cont(xa_o2_simplify_mvlet(fr[1], fr[2], val), rem, mset, globs, ctxinfo)
        elif al_equal(__xar_case_k, 8):
            hd = fr[1]
            shad = fr[2]
            c1 = xa_o2_simplify_call(hd, val, shad)
            exp = (
                xa_o2_try_expand_ctor_call(str(hd), val, shad, ctxinfo, fr[3], fr[4], mset)
                if (pairp(c1) and al_eq(head(c1), hd))
                else None
            )
            return xa_o2_rw_cont((c1 if (exp is None) else tail(exp)), rem, mset, globs, ctxinfo)
        elif al_equal(__xar_case_k, 9):
            return xa_o2_rw_cont(xa_o2_simplify_let_with(fr[1], fr[2], fr[6], fr[7], val, mset, globs, fr[3], fr[4], fr[5], ctxinfo), rem, mset, globs, ctxinfo)
        else:
            return xa_o2_rw_cont(xa_o2_simplify_case(fr[1], fr[2], val, fr[3]), rem, mset, globs, ctxinfo)

# Looks up a symbol's 0-based positional index in a constructor/accessor parameter list.
def xa_o2_ctor_param_idx(s, params, idx):
    if (params is None):
        return None
    elif al_equal(str(s), str(head(params))):
        return idx
    else:
        return xa_o2_ctor_param_idx(s, tail(params), (idx + 1))

# Explicit-stack parameter-to-argument substitution used when inlining generated struct/ADT constructors
# and predicates.
def xa_o2_ctor_subst_eval(expr, params, args, kstk):
    if symbolp(expr):
        pi = xa_o2_ctor_param_idx(expr, params, 0)
        return xa_o2_ctor_subst_cont((expr if (pi is None) else nth(pi, args)), kstk, params, args)
    elif (pairp(expr) is None):
        return xa_o2_ctor_subst_cont(expr, kstk, params, args)
    else:
        hd = head(expr)
        if (symbolp(hd) and (al_equal(str(hd), "quote") or al_equal(str(hd), "__xa_vec_lit"))):
            return xa_o2_ctor_subst_cont(expr, kstk, params, args)
        else:
            return xa_o2_ctor_subst_list(expr, kstk, params, args)

# Explicit-stack list helper substituting constructor parameters across subexpressions.
def xa_o2_ctor_subst_list(xs, kstk, params, args):
    if (xs is None):
        return xa_o2_ctor_subst_cont(None, kstk, params, args)
    else:
        return xa_o2_ctor_subst_eval(head(xs), params, args, cons([None, tail(xs)], kstk))

# Continuation step of `xa-o2-ctor-subst-eval` rebuilding substituted lists.
def xa_o2_ctor_subst_cont(val, kstk, params, args):
    if (kstk is None):
        return val
    else:
        fr = head(kstk)
        rem = tail(kstk)
        ndone = cons(val, head(fr))
        todo = nth(1, fr)
        if (todo is None):
            return xa_o2_ctor_subst_cont(reverse(ndone), rem, params, args)
        else:
            return xa_o2_ctor_subst_eval(head(todo), params, args, cons([ndone, tail(todo)], rem))

# Recognizes a 1-arg `(quote sym)` expression (struct tag marker).
def xa_o2_quoted_sym_p(e):
    return (
        pairp(e) and
        (
            symbolp(head(e)) and
            (
                al_equal(str(head(e)), "quote") and
                (pairp(tail(e)) and (al_bool((tail(tail(e)) is None)) and symbolp(nth(1, e))))
            )
        )
    )

# Recognizes a unary call `(fnm pname)` inside generated struct/ADT predicate and accessor bodies.
def xa_o2_var_call1_p(e, fnm, pname):
    return (
        (
            (
                (
                    (xa_o2_is_var_p(nth(1, e), pname) if (tail(tail(e)) is None) else None)
                    if pairp(tail(e))
                    else None
                )
                if al_equal(str(head(e)), fnm)
                else None
            )
            if symbolp(head(e))
            else None
        )
        if pairp(e)
        else None
    )

# Recognizes `(vec-ref pname 0)` reading the discriminant tag slot inside generated predicate/accessor bodies.
def xa_o2_vec_ref0_p(e, pname):
    return (
        (
            (
                (
                    (al_equal(nth(2, e), 0) if al_truthy(xa_o2_is_var_p(nth(1, e), pname)) else None)
                    if al_equal(xa_list_len(tail(e)), 2)
                    else None
                )
                if al_equal(str(head(e)), "vec-ref")
                else None
            )
            if symbolp(head(e))
            else None
        )
        if pairp(e)
        else None
    )

# Verifies a struct/ADT constructor body passes tag slot 0 followed by formal parameters in exact order.
def xa_o2_ctor_direct_elems_p(xs, params, idx):
    if (xs is None):
        return al_bool((params is None))
    else:
        x = head(xs)
        if (al_equal(idx, 0) and (numberp(x) or al_truthy(xa_o2_quoted_sym_p(x)))):
            return xa_o2_ctor_direct_elems_p(tail(xs), params, (idx + 1))
        elif (pairp(params) and symbolp(x) and al_equal(str(x), str(head(params)))):
            return xa_o2_ctor_direct_elems_p(tail(xs), tail(params), (idx + 1))
        else:
            return None

# Verifies a call-site argument statically matches a constructor/accessor parameter's exact gradual type
# before inlining.
def xa_o2_ctor_arg_match_p(arg, pt, tenv, mset, curfn, ftypes, stypes, funs):
    if ((pt is None) or al_equal(pt, 0) or al_equal(pt, "bool")):
        return True
    else:
        atyp = xa_typ_eval(arg, tenv, None, [curfn, ftypes, stypes, mset, sym("sound"), funs])
        return al_equal(atyp, pt)

# Verifies every call argument satisfies `xa-o2-ctor-arg-match-p` so inlining skips no required parameter type check.
def xa_o2_ctor_args_ok_p(args, ptypes, tenv, mset, curfn, ftypes, stypes, funs):
    if (args is None):
        return True
    else:
        pt = (0 if (ptypes is None) else head(ptypes))
        rpt = (None if (ptypes is None) else tail(ptypes))
        if al_truthy(xa_o2_ctor_arg_match_p(head(args), pt, tenv, mset, curfn, ftypes, stypes, funs)):
            return xa_o2_ctor_args_ok_p(tail(args), rpt, tenv, mset, curfn, ftypes, stypes, funs)
        else:
            return None

# Checks that every builtin/special name required by an inlined body is unshadowed at the call site.
def xa_o2_ctor_all_syms_unshad_p(names, shad):
    if (names is None):
        return True
    elif al_truthy(xa_o2_shadowed_p(head(names), shad)):
        return None
    else:
        return xa_o2_ctor_all_syms_unshad_p(tail(names), shad)

# Checks that names are unshadowed in both `shad` and `tenv` before hygiene-sensitive constructor/predicate expansion.
def xa_o2_ctor_syms_unshad_tenv_p(names, shad, tenv):
    if (names is None):
        return True
    elif (al_truthy(xa_o2_shadowed_p(head(names), shad)) or
        (not (xa_sb_has_p(head(names), tenv) is None))):
        return None
    else:
        return xa_o2_ctor_syms_unshad_tenv_p(tail(names), shad, tenv)

# Ensures none of the callee's own parameter names shadow the primitive ops used in its body.
def xa_o2_ctor_no_param_collide_p(names, params):
    if (names is None):
        return True
    elif (not (xa_o2_ctor_param_idx(string_to_symbol(head(names)), params, 0) is None)):
        return None
    else:
        return xa_o2_ctor_no_param_collide_p(tail(names), params)

# Verifies all free symbols and required ops in a constructor/accessor/predicate body are unshadowed at the call site.
def xa_o2_ctor_body_hygienic_p(b0, params, ops, shad, tenv):
    bnd = xa_sym_set_add_list(params, None)
    frees = tail(xa_free_vars_loop([cons(b0, bnd)], shad, None, None))
    return (
        (
            xa_o2_ctor_syms_unshad_tenv_p(frees, shad, tenv)
            if al_truthy(xa_o2_ctor_syms_unshad_tenv_p(ops, shad, tenv))
            else None
        )
        if al_truthy(xa_o2_ctor_no_param_collide_p(ops, params))
        else None
    )

# Recognizes the `(and (fx= (vec-len x) k) (eq (vec-ref x 0) tag))` shape generated for struct/ADT predicates.
def xa_o2_pred_tail_match_p(e, pname, numonly):
    if ((pairp(e) is None) or (symbolp(head(e)) is None) or (not al_equal(str(head(e)), "and"))):
        return None
    else:
        ea = tail(e)
        return (
            (
                lambda c1:
                    (
                        lambda c2:
                            (
                                (
                                    (
                                        (
                                            (
                                                (
                                                    (
                                                        (
                                                            (
                                                                (
                                                                    (
                                                                        (
                                                                            (numberp(nth(2, c2)) if al_truthy(numonly) else xa_o2_quoted_sym_p(nth(2, c2)))
                                                                            if al_truthy(xa_o2_vec_ref0_p(nth(1, c2), pname))
                                                                            else None
                                                                        )
                                                                        if al_equal(xa_list_len(tail(c2)), 2)
                                                                        else None
                                                                    )
                                                                    if al_equal(str(head(c2)), "eq")
                                                                    else None
                                                                )
                                                                if symbolp(head(c2))
                                                                else None
                                                            )
                                                            if pairp(c2)
                                                            else None
                                                        )
                                                        if (nth(2, c1) >= 1)
                                                        else None
                                                    )
                                                    if numberp(nth(2, c1))
                                                    else None
                                                )
                                                if al_truthy(xa_o2_var_call1_p(nth(1, c1), "vec-len", pname))
                                                else None
                                            )
                                            if al_equal(xa_list_len(tail(c1)), 2)
                                            else None
                                        )
                                        if al_equal(str(head(c1)), "fx=")
                                        else None
                                    )
                                    if symbolp(head(c1))
                                    else None
                                )
                                if pairp(c1)
                                else None
                            )
                    )(nth(1, ea))
            )(nth(0, ea))
            if al_equal(xa_list_len(ea), 2)
            else None
        )

# Recognizes the tag-and-length-checked `if` shape generated for ADT variant field accessors.
def xa_o2_adt_acc_body_p(b0, pname, shad):
    if ((pairp(b0) is None) or (symbolp(head(b0)) is None) or (not al_equal(str(head(b0)), "if"))):
        return None
    else:
        args = tail(b0)
        if ((not al_equal(xa_list_len(args), 3)) or
            (xa_o2_ctor_all_syms_unshad_p(["if", "and", "vecp", "fx=", "vec-len", "eq", "vec-ref"], shad) is None)):
            return None
        else:
            tst = nth(0, args)
            thn = nth(1, args)
            els = nth(2, args)
            eh = (str(head(els)) if (pairp(els) and symbolp(head(els))) else "")
            return (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            (
                                                (
                                                    (
                                                        (
                                                            numberp(nth(2, thn)) and
                                                            (
                                                                al_bool((nth(2, thn) >= 1)) and
                                                                (
                                                                    (
                                                                        al_equal(eh, "__xa_b_error") or
                                                                        (al_equal(eh, "error") and al_bool((xa_o2_shadowed_p("error", shad) is None)))
                                                                    ) and
                                                                    (
                                                                        al_equal(xa_list_len(tail(els)), 1) and
                                                                        (
                                                                            stringp(nth(1, els)) and
                                                                            (
                                                                                al_bool((al_len(nth(1, els)) >= 27)) and
                                                                                al_equal(al_sub((nth(1, els)), 0, 27), "ADT accessor tag mismatch: ")
                                                                            )
                                                                        )
                                                                    )
                                                                )
                                                            )
                                                        )
                                                        if al_truthy(xa_o2_is_var_p(nth(1, thn), pname))
                                                        else None
                                                    )
                                                    if al_equal(xa_list_len(tail(thn)), 2)
                                                    else None
                                                )
                                                if al_equal(str(head(thn)), "vec-ref")
                                                else None
                                            )
                                            if symbolp(head(thn))
                                            else None
                                        )
                                        if pairp(thn)
                                        else None
                                    )
                                    if al_truthy(xa_o2_pred_tail_match_p(nth(2, tst), pname, True))
                                    else None
                                )
                                if al_truthy(xa_o2_var_call1_p(nth(1, tst), "vecp", pname))
                                else None
                            )
                            if al_equal(xa_list_len(tail(tst)), 2)
                            else None
                        )
                        if al_equal(str(head(tst)), "and")
                        else None
                    )
                    if symbolp(head(tst))
                    else None
                )
                if pairp(tst)
                else None
            )

# Recognizes generated struct (`__xa_raw_*_struct_p` or `and`) and ADT variant (`if`) predicate bodies eligible for AST-level inlining.
def xa_o2_pred_body_p(b0, pname, shad):
    if ((pairp(b0) is None) or (symbolp(head(b0)) is None)):
        return None
    else:
        hn = str(head(b0))
        if (al_equal(hn, "__xa_raw_f64_struct_p") or al_equal(hn, "__xa_raw_i64_struct_p")):
            return (
                (
                    (
                        (xa_o2_quoted_sym_p(nth(3, b0)) if (nth(2, b0) >= 1) else None)
                        if numberp(nth(2, b0))
                        else None
                    )
                    if al_truthy(xa_o2_is_var_p(nth(1, b0), pname))
                    else None
                )
                if al_equal(xa_list_len(tail(b0)), 3)
                else None
            )
        elif (xa_o2_ctor_all_syms_unshad_p(["and", "if", "vecp", "fx=", "vec-len", "eq", "vec-ref"], shad) is None):
            return None
        elif al_equal(hn, "and"):
            return (
                (
                    xa_o2_pred_tail_match_p(nth(2, b0), pname, None)
                    if al_truthy(al_or(
                        xa_o2_var_call1_p(nth(1, b0), "__xa_plain_vec_p", pname),
                        lambda: xa_o2_var_call1_p(nth(1, b0), "vecp", pname)
                    ))
                    else None
                )
                if al_equal(xa_list_len(tail(b0)), 2)
                else None
            )
        elif al_equal(hn, "if"):
            return (
                (
                    (
                        (
                            lambda sub:
                                (
                                    (
                                        (
                                            (
                                                (
                                                    (
                                                        lambda c1, c2:
                                                            (
                                                                (
                                                                    (
                                                                        (
                                                                            (
                                                                                (
                                                                                    (
                                                                                        (
                                                                                            (
                                                                                                (
                                                                                                    (
                                                                                                        (numberp(nth(2, c2)) if al_truthy(xa_o2_vec_ref0_p(nth(1, c2), pname)) else None)
                                                                                                        if al_equal(xa_list_len(tail(c2)), 2)
                                                                                                        else None
                                                                                                    )
                                                                                                    if al_equal(str(head(c2)), "eq")
                                                                                                    else None
                                                                                                )
                                                                                                if symbolp(head(c2))
                                                                                                else None
                                                                                            )
                                                                                            if pairp(c2)
                                                                                            else None
                                                                                        )
                                                                                        if (nth(2, c1) >= 1)
                                                                                        else None
                                                                                    )
                                                                                    if numberp(nth(2, c1))
                                                                                    else None
                                                                                )
                                                                                if al_truthy(xa_o2_var_call1_p(nth(1, c1), "vec-len", pname))
                                                                                else None
                                                                            )
                                                                            if al_equal(xa_list_len(tail(c1)), 2)
                                                                            else None
                                                                        )
                                                                        if al_equal(str(head(c1)), "fx=")
                                                                        else None
                                                                    )
                                                                    if symbolp(head(c1))
                                                                    else None
                                                                )
                                                                if pairp(c1)
                                                                else None
                                                            )
                                                    )(nth(1, sub), nth(2, sub))
                                                    if (nth(3, sub) is None)
                                                    else None
                                                )
                                                if al_equal(xa_list_len(tail(sub)), 3)
                                                else None
                                            )
                                            if al_equal(str(head(sub)), "if")
                                            else None
                                        )
                                        if symbolp(head(sub))
                                        else None
                                    )
                                    if pairp(sub)
                                    else None
                                )
                        )(nth(2, b0))
                        if (nth(3, b0) is None)
                        else None
                    )
                    if al_truthy(xa_o2_var_call1_p(nth(1, b0), "vecp", pname))
                    else None
                )
                if al_equal(xa_list_len(tail(b0)), 3)
                else None
            )
        else:
            return None

# Checks that an argument is an unmutated local variable so expanding a predicate/accessor evaluates it
# without side effects.
def xa_o2_ctor_local_immut_sym_p(a, tenv, mset):
    return (
        symbolp(a) and
        (
            al_bool((not (xa_sb_has_p(str(a), tenv) is None))) and
            al_bool((xa_sb_has_p(str(a), mset) is None))
        )
    )

# Confirms an expanded constructor/accessor expression statically preserves its declared return type
# under sound type evaluation (never trusting unchecked boxed-struct fields).
def xa_o2_ctor_ret_ok_p(hn, bh, b0, params, ptypes, rtype, ftypes, stypes, funs):
    if ((rtype is None) or al_equal(rtype, 0) or al_equal(rtype, "bool")):
        return True
    elif al_equal(bh, "vec-ref"):
        return None
    elif (al_equal(bh, "__xa_raw_i64_ref") and al_equal(rtype, 1)):
        return xa_typ_stypes_has_ri64_ref_p(hn, [b0], stypes)
    else:
        cenv = xa_typ_env_bind_params(params, ptypes, None)
        return al_equal(xa_typ_eval(b0, cenv, None, [hn, ftypes, stypes, None, sym("sound"), funs]), rtype)

# Checks whether an accessor's field at `idx` is statically proven to satisfy its declared return type
# `rtype`, via a trivial return type, an unmutated local constructed via `(vec ...)`, or a direct `(vec ...)`.
def xa_o2_ctor_field_proven_p(arg, idx, rtype, shad, tenv, cvenv, mset, curfn, ftypes, stypes, funs):
    if ((rtype is None) or al_equal(rtype, 0) or al_equal(rtype, "bool")):
        return True
    elif symbolp(arg):
        if (not (xa_sb_has_p(str(arg), mset) is None)):
            return None
        else:
            ets = xa_sb_get_val(str(arg), cvenv)
            return (
                al_bool((not (ets is None))) and
                (al_bool((idx >= 0)) and (al_bool((idx < xa_list_len(ets))) and al_equal(nth(idx, ets), rtype)))
            )
    elif (pairp(arg) and
        symbolp(head(arg)) and
        al_equal(str(head(arg)), "vec") and
        (xa_o2_shadowed_p("vec", shad) is None)):
        elems = tail(arg)
        return (
            al_bool((idx >= 0)) and
            (
                al_bool((idx < xa_list_len(elems))) and
                al_equal(xa_typ_eval(nth(idx, elems), tenv, None, [curfn, ftypes, stypes, mset, sym("sound"), funs]), rtype)
            )
        )
    else:
        return None

# Hygienically expands direct calls to generated struct/ADT constructors, accessors, and predicates so
# `-O2` SRA/CSE can optimize them without dropping required field return guards on forged boxed structs/ADTs.
def xa_o2_try_expand_ctor_call(hn, args, shad, ctxinfo, tenv, cvenv, mset):
    curfn = nth(0, ctxinfo)
    funs = nth(1, ctxinfo)
    tfn = nth(2, ctxinfo)
    typtbl = nth(3, ctxinfo)
    if ((typtbl is None) or
        al_equal(hn, curfn) or
        (not (xa_o2_shadowed_p(hn, shad) is None)) or
        (not (xa_builtin_info(hn) is None)) or
        al_truthy(xa_trace_matches_p(tfn, hn))):
        return None
    else:
        frec = xa_sb_get_val(hn, funs)
        if (frec is None):
            return None
        else:
            arity = nth(1, frec)
            params = nth(2, frec)
            body = nth(3, frec)
            if ((body is None) or (not (tail(body) is None)) or (not al_equal(xa_list_len(args), arity))):
                return None
            else:
                b0 = head(body)
                if ((pairp(b0) is None) or (symbolp(head(b0)) is None)):
                    return None
                else:
                    bh = str(head(b0))
                    ftypes = head(typtbl)
                    stypes = head(tail(typtbl))
                    fthit = xa_sb_get_val(hn, ftypes)
                    ptypes = (None if (fthit is None) else head(fthit))
                    rtype = (0 if (fthit is None) else tail(fthit))
                    if ((al_equal(bh, "vec") or
                            al_equal(bh, "__xa_raw_f64_struct") or
                            (al_equal(bh, "__xa_raw_i64_struct") and
                                al_truthy(xa_typ_stypes_has_ri64_ctor_p(hn, body, stypes)))) and
                        (not (fthit is None)) and
                        al_equal(xa_list_len(ptypes), arity) and
                        al_truthy(xa_o2_ctor_direct_elems_p(tail(b0), params, 0)) and
                        al_truthy(xa_o2_ctor_body_hygienic_p(b0, params, [bh], shad, tenv)) and
                        al_truthy(xa_o2_ctor_args_ok_p(args, ptypes, tenv, mset, curfn, ftypes, stypes, funs)) and
                        al_truthy(xa_o2_ctor_ret_ok_p(hn, bh, b0, params, ptypes, rtype, ftypes, stypes, funs))):
                        return cons(sym("expanded"), xa_o2_ctor_subst_eval(b0, params, args, None))
                    elif (al_equal(arity, 1) and
                        (not (fthit is None)) and
                        al_equal(xa_list_len(ptypes), 1) and
                        al_truthy(xa_o2_ctor_local_immut_sym_p(head(args), tenv, mset)) and
                        al_truthy(xa_o2_adt_acc_body_p(b0, str(head(params)), shad)) and
                        al_truthy(xa_o2_ctor_body_hygienic_p(b0, params, (
                            ["if", "and", "vecp", "fx=", "vec-len", "eq", "vec-ref"]
                            if al_equal(str(head(nth(3, b0))), "__xa_b_error")
                            else ["if", "and", "vecp", "fx=", "vec-len", "eq", "vec-ref", "error"]
                        ), shad, tenv)) and
                        al_truthy(xa_o2_ctor_arg_match_p(head(args), head(ptypes), tenv, mset, curfn, ftypes, stypes, funs)) and
                        al_truthy(xa_o2_ctor_field_proven_p(head(args), nth(2, nth(2, b0)), rtype, shad, tenv, cvenv, mset, curfn, ftypes, stypes, funs))):
                        return cons(sym("expanded"), xa_o2_ctor_subst_eval(b0, params, args, None))
                    elif (al_equal(arity, 1) and
                        (not (fthit is None)) and
                        al_equal(xa_list_len(ptypes), 1) and
                        al_equal(xa_list_len(tail(b0)), 2) and
                        (al_equal(bh, "vec-ref") or
                            al_equal(bh, "__xa_raw_f64_ref") or
                            al_equal(bh, "__xa_raw_i64_ref")) and
                        al_truthy(xa_o2_is_var_p(nth(1, b0), str(head(params)))) and
                        numberp(nth(2, b0)) and
                        (nth(2, b0) >= 1) and
                        al_truthy(xa_o2_ctor_body_hygienic_p(b0, params, [bh], shad, tenv)) and
                        al_truthy(xa_o2_ctor_arg_match_p(head(args), head(ptypes), tenv, mset, curfn, ftypes, stypes, funs)) and
                        (al_truthy(xa_o2_ctor_ret_ok_p(hn, bh, b0, params, ptypes, rtype, ftypes, stypes, funs)) or
                            (al_equal(bh, "vec-ref") and
                                al_truthy(xa_o2_ctor_field_proven_p(head(args), nth(2, b0), rtype, shad, tenv, cvenv, mset, curfn, ftypes, stypes, funs))))):
                        return cons(sym("expanded"), [head(b0), head(args), nth(2, b0)])
                    elif (al_equal(arity, 1) and
                        ((fthit is None) or al_equal(xa_list_len(ptypes), 1)) and
                        al_truthy(xa_o2_ctor_local_immut_sym_p(head(args), tenv, mset)) and
                        al_truthy(xa_o2_pred_body_p(b0, str(head(params)), shad)) and
                        al_truthy(xa_o2_ctor_body_hygienic_p(b0, params, [
                            "and",
                            "if",
                            "vecp",
                            "__xa_plain_vec_p",
                            "__xa_raw_f64_struct_p",
                            "__xa_raw_i64_struct_p",
                            "fx=",
                            "vec-len",
                            "eq",
                            "vec-ref"
                        ], shad, tenv)) and
                        al_truthy(xa_o2_ctor_arg_match_p(head(args), (0 if (ptypes is None) else head(ptypes)), tenv, mset, curfn, ftypes, stypes, funs))):
                        return cons(sym("expanded"), xa_o2_ctor_subst_eval(b0, params, args, None))
                    else:
                        return None

# Iterates `-O2` AST rewriting on one function body up to 5 rounds with precomputed parameter shadow set `pseed`, returning `(body . changed-p)`.
def xa_o2_rw_fixpt_pseed(body, pseed, funs, mset, globs, ctxinfo, tenv0, sfenv0, iter, chg):
    nshad = xa_o2_bshad_loop(body, pseed)
    nbody = xa_o2_rw_list(body, nshad, tenv0, sfenv0, None, None, mset, globs, ctxinfo)
    if al_truthy(xa_ast_equal_p(nbody, body)):
        return cons(nbody, chg)
    elif (iter >= 4):
        return cons(nbody, True)
    else:
        return xa_o2_rw_fixpt_pseed(nbody, pseed, funs, mset, globs, ctxinfo, tenv0, sfenv0, (iter + 1), True)

# Rewrites every module function under `-O2`, reusing and updating cached `mres-tbl` entries, and returns `(list updated-funs changed-p updated-mres-tbl)`.
def xa_o2_rw_defuns_loop_mres(names, funs, globs, fseed, tfn, typtbl, totaltbl0, noalloc0, fncaps, hasraw, retcnts, mres_tbl, chg, utbl):
    if (names is None):
        return [funs, chg, mres_tbl]
    else:
        fn = head(names)
        frec = xa_sb_get_val(fn, funs)
        params = nth(2, frec)
        body = nth(3, frec)
        ft0 = (None if (typtbl is None) else head(typtbl))
        fhit = xa_sb_get_val(fn, ft0)
        ptypes = (None if (fhit is None) else head(fhit))
        mhit = xa_sb_get_val(fn, mres_tbl)
        mres = (mhit if (not (mhit is None)) else xa_analyze_fn_body_with(params, body))
        mset = nth(2, mres)
        allowbig = xa_o2_raw_i64_ctor_body_p(fn, body, typtbl)
        tenv0 = xa_typ_env_bind_params(params, ptypes, None)
        sfenv0 = xa_o2_sfenv_init_params(params, ptypes, allowbig, mset, None)
        ctxinfo = [
            fn,
            funs,
            tfn,
            typtbl,
            totaltbl0,
            noalloc0,
            fncaps,
            globs,
            hasraw,
            retcnts,
            xa_o2_fn_uniq_names(fn, params, body, utbl)
        ]
        pseed = xa_o2_bshad_names(params, xa_sym_set_add_list(params, fseed))
        rw = xa_o2_rw_fixpt_pseed(body, pseed, funs, mset, globs, ctxinfo, tenv0, sfenv0, 0, None)
        nbody = head(rw)
        fchg = tail(rw)
        nfuns = (xa_sb_put(fn, [nth(0, frec), nth(1, frec), params, nbody], funs) if al_truthy(fchg) else funs)
        nmres = (
            xa_sb_put(fn, xa_analyze_fn_body_with(params, nbody), mres_tbl)
            if al_truthy(fchg)
            else mres_tbl
        )
        return xa_o2_rw_defuns_loop_mres(tail(names), nfuns, globs, fseed, tfn, typtbl, totaltbl0, noalloc0, fncaps, hasraw, retcnts, nmres, (chg if al_truthy(chg) else fchg), utbl)

# Recognizes `(cdr vname)` when tracking FBIP linear-spine list traversal.
def xa_o2_is_cdr_of_p(expr, vname):
    return (
        (
            (
                (xa_o2_is_var_p(nth(1, expr), vname) if al_equal(xa_list_len(tail(expr)), 1) else None)
                if al_equal(str(head(expr)), "cdr")
                else None
            )
            if symbolp(head(expr))
            else None
        )
        if pairp(expr)
        else None
    )

# Initializes `kenv` (`f64` vs `gpr` register class) and `tenv` from a function's formal parameters.
def xa_o2_f64abi_bind_params(params, ptypes, kenv, tenv):
    if (params is None):
        return cons(kenv, tenv)
    else:
        p = str(head(params))
        pt = (0 if (ptypes is None) else head(ptypes))
        rpt = (None if (ptypes is None) else tail(ptypes))
        return xa_o2_f64abi_bind_params(tail(params), rpt, xa_avl_put(p, (sym("f64") if al_equal(pt, "f64") else sym("gpr")), kenv), xa_avl_put(p, pt, tenv))

# Returns the field count (1-6) if a concrete struct uses unboxed raw-f64 layout, else `0`.
def xa_o2_f64abi_st_raw_f64_nf(st, stypes):
    if al_truthy(xa_typ_stypes_generic_p(st, stypes)):
        return 0
    else:
        rec = xa_typ_stypes_rec(st, stypes)
        if (rec is None):
            return 0
        else:
            nf = head(rec)
            if ((nf >= 1) and (nf <= 6) and al_truthy(xa_typ_all_f64_fields_p(tail(rec)))):
                return nf
            else:
                return 0

# Recognizes 1-arg generated `__xa_raw_f64_ref` struct accessors and returns `(struct-type . field-idx)`
# for inline `$f64` lowering.
def xa_o2_f64abi_raw_acc_fn_info(hn, funs, ftypes, stypes):
    frec = xa_sb_get_val(hn, funs)
    if (frec is None):
        return None
    else:
        ps = nth(2, frec)
        bd = nth(3, frec)
        if (pairp(ps) and (tail(ps) is None) and pairp(bd) and (tail(bd) is None)):
            b0 = head(bd)
            if (pairp(b0) and symbolp(head(b0)) and al_equal(xa_list_len(tail(b0)), 2)):
                bh = str(head(b0))
                ba0 = nth(1, b0)
                ci = nth(2, b0)
                if (al_equal(bh, "__xa_raw_f64_ref") and
                    symbolp(ba0) and
                    al_equal(str(ba0), str(head(ps))) and
                    numberp(ci) and
                    (ci >= 1) and
                    (ci <= 6)):
                    fthit = xa_sb_get_val(hn, ftypes)
                    pt = (0 if (fthit is None) else head(fthit))
                    if (stringp(pt) and (xa_o2_f64abi_st_raw_f64_nf(pt, stypes) >= ci)):
                        return cons(pt, ci)
                    else:
                        return None
                else:
                    return None
            else:
                return None
        else:
            return None

# Infers an expression's gradual type during `$f64` dual-entry ABI verification.
def xa_o2_f64abi_expr_typ(expr, tenv, ftypes, stypes, funs, fn):
    return xa_typ_eval(expr, tenv, None, [fn, ftypes, stypes, None, sym("sound"), funs])

# Verifies an expression evaluates to a tagged fixnum in a GPR during `$f64` ABI checking.
def xa_o2_f64abi_fixexpr_p(expr, kenv, tenv, ftypes, stypes, funs, fn):
    if (numberp(expr) and al_truthy(xa_fixnum_fits(expr))):
        return True
    elif symbolp(expr):
        nm = str(expr)
        return (al_equal(tail(xa_avl_get(nm, kenv)), sym("gpr")) and al_equal(tail(xa_avl_get(nm, tenv)), 1))
    else:
        return al_equal(xa_o2_f64abi_expr_typ(expr, tenv, ftypes, stypes, funs, fn), 1)

# Verifies a GPR argument expression matches a `$f64` callee's non-`f64` parameter type.
def xa_o2_f64abi_gpr_arg_ok_p(arg, pt, kenv, tenv, ftypes, stypes, funs, fn):
    if ((pt is None) or al_equal(pt, 0) or al_equal(pt, "bool")):
        return True
    elif al_equal(pt, 1):
        return xa_o2_f64abi_fixexpr_p(arg, kenv, tenv, ftypes, stypes, funs, fn)
    else:
        at = xa_o2_f64abi_expr_typ(arg, tenv, ftypes, stypes, funs, fn)
        if al_equal(pt, "vec"):
            return (
                True
                if al_equal(at, "vec")
                else (
                    al_bool((not (xa_typ_stypes_rec(at, stypes) is None)))
                    if al_truthy(xa_typ_is_struct_p(at))
                    else None
                )
            )
        elif al_equal(pt, "list"):
            return (
                al_equal(at, "list") or
                (
                    al_equal(at, "pair") or
                    (
                        al_bool((arg is None)) or
                        (
                            pairp(arg) and
                            (symbolp(head(arg)) and (al_equal(str(head(arg)), "quote") and al_bool((nth(1, arg) is None))))
                        )
                    )
                )
            )
        else:
            return al_equal(at, pt)

# Pushes a list of subexpressions onto the `$f64` ABI check worklist without native recursion.
def xa_o2_f64abi_push_exprs(xs, stk):
    if (xs is None):
        return stk
    else:
        return xa_o2_f64abi_push_exprs(tail(xs), cons(head(xs), stk))

# Explicit-stack verifier confirming every queued expression evaluates to an unboxed `f64` under `$f64` ABI rules.
def xa_o2_f64abi_all_f64_loop(stk, kenv, tenv, ftypes, stypes, funs, fn, curset):
    if (stk is None):
        return True
    else:
        expr = head(stk)
        rem = tail(stk)
        if symbolp(expr):
            if al_eq(tail(xa_avl_get(str(expr), kenv)), sym("f64")):
                return xa_o2_f64abi_all_f64_loop(rem, kenv, tenv, ftypes, stypes, funs, fn, curset)
            else:
                return None
        elif ((pairp(expr) is None) or (symbolp(head(expr)) is None)):
            return None
        else:
            hn = str(head(expr))
            args = tail(expr)
            argc = xa_list_len(args)
            if (not (xa_sb_has_p(hn, kenv) is None)):
                return None
            elif (al_equal(hn, "progn") or al_equal(hn, "let") or al_equal(hn, "let*") or al_equal(hn, "cond")):
                if al_equal(xa_o2_f64abi_expr_typ(expr, tenv, ftypes, stypes, funs, fn), "f64"):
                    return xa_o2_f64abi_all_f64_loop(rem, kenv, tenv, ftypes, stypes, funs, fn, curset)
                else:
                    return None
            elif (al_equal(hn, "if") and al_equal(argc, 3)):
                return xa_o2_f64abi_all_f64_loop(xa_o2_f64abi_push_exprs(tail(args), rem), kenv, tenv, ftypes, stypes, funs, fn, curset)
            else:
                frec = xa_sb_get_val(hn, funs)
                if (not (frec is None)):
                    if (al_equal(argc, nth(1, frec)) and
                        (al_truthy(xa_sb_has_p(hn, curset)) or
                            (not (xa_o2_f64abi_raw_acc_fn_info(hn, funs, ftypes, stypes) is None)))):
                        return xa_o2_f64abi_all_f64_loop(rem, kenv, tenv, ftypes, stypes, funs, fn, curset)
                    else:
                        return None
                elif ((argc >= 2) and
                    (al_equal(hn, "+") or al_equal(hn, "-") or al_equal(hn, "*") or al_equal(hn, "/"))):
                    return xa_o2_f64abi_all_f64_loop(xa_o2_f64abi_push_exprs(args, rem), kenv, tenv, ftypes, stypes, funs, fn, curset)
                elif ((al_equal(argc, 1) and
                        (al_equal(hn, "f64") or
                            al_equal(hn, "f64sqrt") or
                            al_equal(hn, "f64-floor") or
                            al_equal(hn, "f64-ceil") or
                            al_equal(hn, "f64-trunc"))) or
                    (al_equal(argc, 2) and
                        (al_equal(hn, "f64+") or al_equal(hn, "f64-") or al_equal(hn, "f64*") or al_equal(hn, "f64/"))) or
                    (al_equal(argc, 2) and
                        al_equal(hn, "__xa_raw_f64_ref") and
                        numberp(nth(1, args)) and
                        (nth(1, args) >= 1) and
                        (nth(1, args) <= xa_o2_f64abi_st_raw_f64_nf(xa_o2_f64abi_expr_typ(head(args), tenv, ftypes, stypes, funs, fn), stypes))) or
                    (al_equal(argc, 2) and
                        (al_equal(hn, "f64-vec-ref") or al_equal(hn, "at")) and
                        al_equal(xa_o2_f64abi_expr_typ(head(args), tenv, ftypes, stypes, funs, fn), "f64-vec")) or
                    (al_equal(argc, 2) and
                        al_truthy(xa_word_f64load_p(hn)) and
                        al_equal(xa_o2_f64abi_expr_typ(head(args), tenv, ftypes, stypes, funs, fn), "str"))):
                    return xa_o2_f64abi_all_f64_loop(rem, kenv, tenv, ftypes, stypes, funs, fn, curset)
                else:
                    return None

# Verifies every expression in an argument list evaluates to an unboxed `f64` under `$f64` ABI rules.
def xa_o2_f64abi_all_f64_p(args, kenv, tenv, ftypes, stypes, funs, fn, curset):
    return xa_o2_f64abi_all_f64_loop(args, kenv, tenv, ftypes, stypes, funs, fn, curset)

# Verifies a vector or struct type is boxed (not a raw-f64/raw-i64 struct) so `vec-ref`/`at` stays
# allocation-free in `$f64` bodies.
def xa_o2_f64abi_nonraw_vec_p(at, stypes, hasraw):
    if al_equal(at, "vec"):
        return al_bool((hasraw is None))
    elif (stringp(at) and al_truthy(xa_typ_is_struct_p(at))):
        if al_truthy(xa_typ_stypes_generic_p(at, stypes)):
            return True
        else:
            rec = xa_typ_stypes_rec(at, stypes)
            if (rec is None):
                return None
            else:
                nf = head(rec)
                if (nf < 0):
                    return True
                else:
                    return al_bool((not ((nf >= 1) and
                        (nf <= 6) and
                        (al_truthy(xa_typ_all_f64_fields_p(tail(rec))) or al_truthy(xa_typ_all_i64_fields_p(tail(rec)))))))
    else:
        return None

# Decides whether an expression produces an unboxed `f64` (`xmm`) value under the `$f64` ABI rules.
def xa_o2_f64abi_is_f64_expr_p(expr, kenv, tenv, ftypes, stypes, funs, fn, curset):
    return xa_o2_f64abi_all_f64_loop([expr], kenv, tenv, ftypes, stypes, funs, fn, curset)

# Builtins that execute strictly in GPRs without boxing or clobbering `$f64` dual-entry invariants.
def xa_o2_f64abi_gpr_bi_p(hn, args, argc, kenv, tenv, ftypes, stypes, funs, fn, hasraw):
    if al_equal(argc, 1):
        return xa_str_in(
            hn,
            "fx-",
            "not",
            "null",
            "car",
            "cdr",
            "pairp",
            "symbolp",
            "stringp",
            "numberp",
            "vecp",
            "__xa_plain_vec_p",
            "mapp",
            "slicep",
            "f64p",
            "i64-vecp",
            "f64-vecp",
            "f32-vecp",
            "i32-vecp",
            "u8-vecp",
            "string-length",
            "vec-len",
            "f64-vec-len",
            "i64-vec-len",
            "f32-vec-len",
            "i32-vec-len",
            "u8-vec-len",
            "u8-vec-sum",
            "slice-len",
            "len"
        )
    elif al_equal(argc, 2):
        return al_or(
            xa_word_pure2_p(hn),
            lambda: al_or(
                xa_str_in(
                    hn,
                    "fx+",
                    "fx-",
                    "fx*",
                    "fx/",
                    "fxmod",
                    "fxand",
                    "fxor",
                    "fxxor",
                    "fxshl",
                    "fxshr",
                    "fx<",
                    "fx>",
                    "fx<=",
                    "fx>=",
                    "fx=",
                    "eq",
                    "u8-vec-ref",
                    "i32-vec-ref",
                    "char-code-at",
                    "byte"
                ),
                lambda: al_or(
                    (
                        (
                            lambda at:
                                xa_o2_f64abi_nonraw_vec_p(at, stypes, hasraw)
                        )(xa_o2_f64abi_expr_typ(head(args), tenv, ftypes, stypes, funs, fn))
                        if al_equal(hn, "vec-ref")
                        else None
                    ),
                    lambda: (
                        (
                            lambda at:
                                al_or(
                                    xa_str_in(at, "u8-vec", "i32-vec", "str", "slice", "list", "pair"),
                                    lambda: xa_o2_f64abi_nonraw_vec_p(at, stypes, hasraw)
                                )
                        )(xa_o2_f64abi_expr_typ(head(args), tenv, ftypes, stypes, funs, fn))
                        if al_equal(hn, "at")
                        else None
                    )
                )
            )
        )
    else:
        return (al_equal(argc, 3) and al_equal(hn, "u8-vec-find"))

# Pushes expressions with uniform demand (`f64`/`gpr`/`cond`/`stmt`) onto the `$f64` ABI body checker stack.
def xa_o2_f64abi_push_all(xs, dem, tail_2, kenv, tenv, stk):
    if (xs is None):
        return stk
    else:
        return xa_o2_f64abi_push_all(tail(xs), dem, tail_2, kenv, tenv, cons([head(xs), dem, tail_2, kenv, tenv], stk))

# Pushes a sequence onto the `$f64` ABI stack, demanding `stmt` for intermediate forms and `dem` for the final form.
def xa_o2_f64abi_push_seq(xs, dem, tail_2, kenv, tenv, stk):
    if (xs is None):
        return stk
    elif (tail(xs) is None):
        return cons([head(xs), dem, tail_2, kenv, tenv], stk)
    else:
        return xa_o2_f64abi_push_seq(tail(xs), dem, tail_2, kenv, tenv, cons([head(xs), sym("stmt"), None, kenv, tenv], stk))

# Pushes `and`/`or` operands onto the `$f64` ABI stack with `cond` demand on prefix tests.
def xa_o2_f64abi_push_andor(xs, dem, kenv, tenv, stk):
    if (xs is None):
        return stk
    elif (tail(xs) is None):
        return cons([head(xs), dem, None, kenv, tenv], stk)
    else:
        return xa_o2_f64abi_push_andor(tail(xs), dem, kenv, tenv, cons([head(xs), sym("cond"), None, kenv, tenv], stk))

# Validates `cond` clauses for `$f64` ABI, requiring an unconditional default clause when `dem` is `f64`.
def xa_o2_f64abi_push_cond(cls, dem, tail_2, kenv, tenv, stk, hasdef):
    if (cls is None):
        if (al_eq(dem, sym("f64")) and (hasdef is None)):
            return None
        else:
            return cons(True, stk)
    else:
        cl = head(cls)
        if ((pairp(cl) is None) or (pairp(tail(cl)) is None)):
            return None
        else:
            isdef = xa_cond_is_default_p(head(cl), xa_avl_get("t", kenv))
            s1 = xa_o2_f64abi_push_seq(tail(cl), dem, tail_2, kenv, tenv, stk)
            s2 = (s1 if al_truthy(isdef) else cons([head(cl), sym("cond"), None, kenv, tenv], s1))
            return xa_o2_f64abi_push_cond(tail(cls), dem, tail_2, kenv, tenv, s2, (hasdef if al_truthy(hasdef) else (al_bool((tail(cls) is None)) if al_truthy(isdef) else None)))

# Classifies parallel `let` bindings into `f64` vs `gpr` register classes and queues their RHSs for `$f64`
# ABI checking.
def xa_o2_f64abi_bind_let(bnds, okv, otenv, ckv, ctenv, stk, ftypes, stypes, funs, fn, curset):
    if (bnds is None):
        return [ckv, ctenv, stk]
    else:
        b = head(bnds)
        if ((pairp(b) is None) or
            (symbolp(head(b)) is None) or
            (pairp(tail(b)) is None) or
            (not (tail(tail(b)) is None))):
            return None
        else:
            vnm = str(head(b))
            if (al_equal(vnm, "nil") or al_equal(vnm, "t")):
                return None
            else:
                rhs = nth(1, b)
                isf = xa_o2_f64abi_is_f64_expr_p(rhs, okv, otenv, ftypes, stypes, funs, fn, curset)
                rdem = (sym("f64") if al_truthy(isf) else sym("gpr"))
                rt = ("f64" if al_truthy(isf) else xa_o2_f64abi_expr_typ(rhs, otenv, ftypes, stypes, funs, fn))
                return xa_o2_f64abi_bind_let(tail(bnds), okv, otenv, xa_avl_put(vnm, rdem, ckv), xa_avl_put(vnm, rt, ctenv), cons([rhs, rdem, None, okv, otenv], stk), ftypes, stypes, funs, fn, curset)

# Sequentially classifies `let*` bindings into `f64` vs `gpr` register classes and queues their RHSs.
def xa_o2_f64abi_bind_letstar(bnds, ckv, ctenv, stk, ftypes, stypes, funs, fn, curset):
    if (bnds is None):
        return [ckv, ctenv, stk]
    else:
        b = head(bnds)
        if ((pairp(b) is None) or
            (symbolp(head(b)) is None) or
            (pairp(tail(b)) is None) or
            (not (tail(tail(b)) is None))):
            return None
        else:
            vnm = str(head(b))
            if (al_equal(vnm, "nil") or al_equal(vnm, "t")):
                return None
            else:
                rhs = nth(1, b)
                isf = xa_o2_f64abi_is_f64_expr_p(rhs, ckv, ctenv, ftypes, stypes, funs, fn, curset)
                rdem = (sym("f64") if al_truthy(isf) else sym("gpr"))
                rt = ("f64" if al_truthy(isf) else xa_o2_f64abi_expr_typ(rhs, ctenv, ftypes, stypes, funs, fn))
                return xa_o2_f64abi_bind_letstar(tail(bnds), xa_avl_put(vnm, rdem, ckv), xa_avl_put(vnm, rt, ctenv), cons([rhs, rdem, None, ckv, ctenv], stk), ftypes, stypes, funs, fn, curset)

# Validates and queues arguments to a `$f64` ABI callee, demanding `f64` or type-checked `gpr` per parameter.
def xa_o2_f64abi_push_call_args(args, ptypes, kenv, tenv, stk, ftypes, stypes, funs, fn):
    if (args is None):
        return cons(True, stk)
    else:
        pt = (0 if (ptypes is None) else head(ptypes))
        rpt = (None if (ptypes is None) else tail(ptypes))
        if al_equal(pt, "f64"):
            return xa_o2_f64abi_push_call_args(tail(args), rpt, kenv, tenv, cons([head(args), sym("f64"), None, kenv, tenv], stk), ftypes, stypes, funs, fn)
        elif al_truthy(xa_o2_f64abi_gpr_arg_ok_p(head(args), pt, kenv, tenv, ftypes, stypes, funs, fn)):
            return xa_o2_f64abi_push_call_args(tail(args), rpt, kenv, tenv, cons([head(args), sym("gpr"), None, kenv, tenv], stk), ftypes, stypes, funs, fn)
        else:
            return None

# Dispatches `-O2` `$f64` ABI call-step handling when the callee demands `f64` (no funs entry): recognizes
# `f64sqrt`/`f64`/`f64[+-*/]`/polymorphic arith/`__xa_raw_f64_ref`/`f64-vec-ref`/`at` on `f64-vec`. Returns
# `(_ . nstk)` to continue, or nil to fail.
def xa_o2_f64abi_step_call_f64(hn, args, argc, rem, kenv, tenv, ftypes, stypes, funs, fn, curset):
    if (al_equal(argc, 1) and
        (al_equal(hn, "f64sqrt") or
            al_equal(hn, "f64-floor") or
            al_equal(hn, "f64-ceil") or
            al_equal(hn, "f64-trunc"))):
        return cons(sym("ok"), cons([head(args), sym("f64"), None, kenv, tenv], rem))
    elif (al_equal(argc, 1) and al_equal(hn, "f64")):
        if al_truthy(xa_o2_f64abi_is_f64_expr_p(head(args), kenv, tenv, ftypes, stypes, funs, fn, curset)):
            return cons(sym("ok"), cons([head(args), sym("f64"), None, kenv, tenv], rem))
        elif al_truthy(xa_o2_f64abi_fixexpr_p(head(args), kenv, tenv, ftypes, stypes, funs, fn)):
            return cons(sym("ok"), cons([head(args), sym("gpr"), None, kenv, tenv], rem))
        else:
            return None
    elif (al_equal(argc, 2) and
        (al_equal(hn, "f64+") or al_equal(hn, "f64-") or al_equal(hn, "f64*") or al_equal(hn, "f64/"))):
        return cons(
            sym("ok"),
            cons(
                [head(args), sym("f64"), None, kenv, tenv],
                cons([nth(1, args), sym("f64"), None, kenv, tenv], rem)
            )
        )
    elif ((argc >= 2) and
        (al_equal(hn, "+") or al_equal(hn, "-") or al_equal(hn, "*") or al_equal(hn, "/"))):
        if (al_equal(argc, 2) or al_equal(hn, "+") or al_equal(hn, "*")):
            return cons(sym("ok"), xa_o2_f64abi_push_all(args, sym("f64"), None, kenv, tenv, rem))
        else:
            return None
    elif (al_equal(argc, 2) and al_equal(hn, "__xa_raw_f64_ref")):
        ci = nth(1, args)
        if (numberp(ci) and (ci >= 1) and (ci <= 6)):
            at = xa_o2_f64abi_expr_typ(head(args), tenv, ftypes, stypes, funs, fn)
            if (stringp(at) and (xa_o2_f64abi_st_raw_f64_nf(at, stypes) >= ci)):
                return cons(sym("ok"), cons([head(args), sym("gpr"), None, kenv, tenv], rem))
            else:
                return None
        else:
            return None
    elif (al_equal(argc, 2) and
        (al_equal(hn, "f64-vec-ref") or
            (al_equal(hn, "at") and
                al_equal(xa_o2_f64abi_expr_typ(head(args), tenv, ftypes, stypes, funs, fn), "f64-vec"))) and
        al_equal(xa_o2_f64abi_expr_typ(head(args), tenv, ftypes, stypes, funs, fn), "f64-vec") and
        al_truthy(xa_o2_f64abi_fixexpr_p(nth(1, args), kenv, tenv, ftypes, stypes, funs, fn))):
        return cons(
            sym("ok"),
            cons(
                [head(args), sym("gpr"), None, kenv, tenv],
                cons([nth(1, args), sym("gpr"), None, kenv, tenv], rem)
            )
        )
    elif (al_equal(argc, 2) and
        al_truthy(xa_word_f64load_p(hn)) and
        al_equal(xa_o2_f64abi_expr_typ(head(args), tenv, ftypes, stypes, funs, fn), "str") and
        al_truthy(xa_o2_f64abi_fixexpr_p(nth(1, args), kenv, tenv, ftypes, stypes, funs, fn))):
        return cons(
            sym("ok"),
            cons(
                [head(args), sym("gpr"), None, kenv, tenv],
                cons([nth(1, args), sym("gpr"), None, kenv, tenv], rem)
            )
        )
    else:
        return None

# Dispatches `-O2` `$f64` ABI call-step handling when the callee has no funs entry and the demand is not
# `f64`: covers polymorphic numeric/boolean comparisons and non-allocating GPR builtins. Returns
# `(_ . nstk)` to continue, or nil to fail.
def xa_o2_f64abi_step_call_gpr(hn, args, argc, rem, kenv, tenv, ftypes, stypes, funs, fn, curset, hasraw):
    if (al_equal(argc, 2) and (al_equal(hn, "f64<") or al_equal(hn, "f64>") or al_equal(hn, "f64="))):
        return cons(
            sym("ok"),
            cons(
                [head(args), sym("f64"), None, kenv, tenv],
                cons([nth(1, args), sym("f64"), None, kenv, tenv], rem)
            )
        )
    elif (al_equal(argc, 2) and (al_equal(hn, "<") or al_equal(hn, ">") or al_equal(hn, "="))):
        if (al_truthy(xa_o2_f64abi_is_f64_expr_p(head(args), kenv, tenv, ftypes, stypes, funs, fn, curset)) and
            al_truthy(xa_o2_f64abi_is_f64_expr_p(nth(1, args), kenv, tenv, ftypes, stypes, funs, fn, curset))):
            return cons(
                sym("ok"),
                cons(
                    [head(args), sym("f64"), None, kenv, tenv],
                    cons([nth(1, args), sym("f64"), None, kenv, tenv], rem)
                )
            )
        elif (al_truthy(xa_o2_f64abi_fixexpr_p(head(args), kenv, tenv, ftypes, stypes, funs, fn)) and
            al_truthy(xa_o2_f64abi_fixexpr_p(nth(1, args), kenv, tenv, ftypes, stypes, funs, fn))):
            return cons(
                sym("ok"),
                cons(
                    [head(args), sym("gpr"), None, kenv, tenv],
                    cons([nth(1, args), sym("gpr"), None, kenv, tenv], rem)
                )
            )
        else:
            return None
    elif (al_equal(argc, 2) and (al_equal(hn, "<=") or al_equal(hn, ">="))):
        if (al_truthy(xa_o2_f64abi_fixexpr_p(head(args), kenv, tenv, ftypes, stypes, funs, fn)) and
            al_truthy(xa_o2_f64abi_fixexpr_p(nth(1, args), kenv, tenv, ftypes, stypes, funs, fn))):
            return cons(
                sym("ok"),
                cons(
                    [head(args), sym("gpr"), None, kenv, tenv],
                    cons([nth(1, args), sym("gpr"), None, kenv, tenv], rem)
                )
            )
        else:
            return None
    elif al_truthy(xa_o2_f64abi_gpr_bi_p(hn, args, argc, kenv, tenv, ftypes, stypes, funs, fn, hasraw)):
        return cons(sym("ok"), xa_o2_f64abi_push_all(args, sym("gpr"), None, kenv, tenv, rem))
    else:
        return None

# Explicit-stack verifier confirming a function body can execute completely unboxed under the `$f64`
# dual-entry calling convention.
def xa_o2_f64abi_body_loop(stk, fn, arity, ftypes, stypes, funs, curset, hasraw):
    if (stk is None):
        return True
    else:
        it = head(stk)
        rem = tail(stk)
        expr = nth(0, it)
        dem = nth(1, it)
        tail_2 = nth(2, it)
        kenv = nth(3, it)
        tenv = nth(4, it)
        if ((expr is None) or al_eq(expr, True)):
            if al_eq(dem, sym("f64")):
                return None
            else:
                return xa_o2_f64abi_body_loop(rem, fn, arity, ftypes, stypes, funs, curset, hasraw)
        elif numberp(expr):
            if ((not al_eq(dem, sym("f64"))) and al_truthy(xa_fixnum_fits(expr))):
                return xa_o2_f64abi_body_loop(rem, fn, arity, ftypes, stypes, funs, curset, hasraw)
            else:
                return None
        elif symbolp(expr):
            nm = str(expr)
            khit = xa_avl_get(nm, kenv)
            if (khit is None):
                if ((not al_eq(dem, sym("f64"))) and (al_equal(nm, "t") or al_equal(nm, "nil"))):
                    return xa_o2_f64abi_body_loop(rem, fn, arity, ftypes, stypes, funs, curset, hasraw)
                else:
                    return None
            else:
                kd = tail(khit)
                if al_eq(kd, sym("f64")):
                    if (al_eq(dem, sym("f64")) or al_eq(dem, sym("stmt"))):
                        return xa_o2_f64abi_body_loop(rem, fn, arity, ftypes, stypes, funs, curset, hasraw)
                    else:
                        return None
                elif al_eq(dem, sym("f64")):
                    return None
                else:
                    return xa_o2_f64abi_body_loop(rem, fn, arity, ftypes, stypes, funs, curset, hasraw)
        elif ((pairp(expr) is None) or (symbolp(head(expr)) is None)):
            return None
        else:
            hn = str(head(expr))
            args = tail(expr)
            argc = xa_list_len(args)
            if al_equal(hn, "quote"):
                if al_eq(dem, sym("f64")):
                    return None
                else:
                    qv = head(args)
                    if ((qv is None) or symbolp(qv) or (numberp(qv) and al_truthy(xa_fixnum_fits(qv)))):
                        return xa_o2_f64abi_body_loop(rem, fn, arity, ftypes, stypes, funs, curset, hasraw)
                    else:
                        return None
            elif al_equal(hn, "if"):
                if (al_eq(dem, sym("f64")) and (not al_equal(argc, 3))):
                    return None
                elif ((argc < 2) or (argc > 3)):
                    return None
                else:
                    s1 = (cons([nth(2, args), dem, tail_2, kenv, tenv], rem) if al_equal(argc, 3) else rem)
                    s2 = cons([nth(1, args), dem, tail_2, kenv, tenv], s1)
                    s3 = cons([head(args), sym("cond"), None, kenv, tenv], s2)
                    return xa_o2_f64abi_body_loop(s3, fn, arity, ftypes, stypes, funs, curset, hasraw)
            elif al_equal(hn, "progn"):
                if (args is None):
                    if al_eq(dem, sym("f64")):
                        return None
                    else:
                        return xa_o2_f64abi_body_loop(rem, fn, arity, ftypes, stypes, funs, curset, hasraw)
                else:
                    return xa_o2_f64abi_body_loop(xa_o2_f64abi_push_seq(args, dem, tail_2, kenv, tenv, rem), fn, arity, ftypes, stypes, funs, curset, hasraw)
            elif (al_equal(hn, "and") or al_equal(hn, "or")):
                if al_eq(dem, sym("f64")):
                    return None
                else:
                    ad = (sym("cond") if al_eq(dem, sym("stmt")) else dem)
                    return xa_o2_f64abi_body_loop(xa_o2_f64abi_push_andor(args, ad, kenv, tenv, rem), fn, arity, ftypes, stypes, funs, curset, hasraw)
            elif al_equal(hn, "cond"):
                cr = xa_o2_f64abi_push_cond(args, dem, tail_2, kenv, tenv, rem, None)
                if (cr is None):
                    return None
                else:
                    return xa_o2_f64abi_body_loop(tail(cr), fn, arity, ftypes, stypes, funs, curset, hasraw)
            elif al_equal(hn, "let"):
                if ((pairp(args) is None) or (pairp(tail(args)) is None)):
                    return None
                else:
                    lr = xa_o2_f64abi_bind_let(head(args), kenv, tenv, kenv, tenv, rem, ftypes, stypes, funs, fn, curset)
                    if (lr is None):
                        return None
                    else:
                        return xa_o2_f64abi_body_loop(xa_o2_f64abi_push_seq(tail(args), dem, tail_2, nth(0, lr), nth(1, lr), nth(2, lr)), fn, arity, ftypes, stypes, funs, curset, hasraw)
            elif al_equal(hn, "let*"):
                if ((pairp(args) is None) or (pairp(tail(args)) is None)):
                    return None
                else:
                    lr = xa_o2_f64abi_bind_letstar(head(args), kenv, tenv, rem, ftypes, stypes, funs, fn, curset)
                    if (lr is None):
                        return None
                    else:
                        return xa_o2_f64abi_body_loop(xa_o2_f64abi_push_seq(tail(args), dem, tail_2, nth(0, lr), nth(1, lr), nth(2, lr)), fn, arity, ftypes, stypes, funs, curset, hasraw)
            elif (not (xa_sb_has_p(hn, kenv) is None)):
                return None
            else:
                cfrec = xa_sb_get_val(hn, funs)
                if (not (cfrec is None)):
                    if (not al_equal(argc, nth(1, cfrec))):
                        return None
                    elif (al_truthy(xa_sb_has_p(hn, curset)) and (al_eq(dem, sym("f64")) or al_eq(dem, sym("stmt")))):
                        cfhit = xa_sb_get_val(hn, ftypes)
                        cpt = (None if (cfhit is None) else head(cfhit))
                        pr = xa_o2_f64abi_push_call_args(args, cpt, kenv, tenv, rem, ftypes, stypes, funs, fn)
                        if (pr is None):
                            return None
                        else:
                            return xa_o2_f64abi_body_loop(tail(pr), fn, arity, ftypes, stypes, funs, curset, hasraw)
                    else:
                        rai = xa_o2_f64abi_raw_acc_fn_info(hn, funs, ftypes, stypes)
                        if (al_eq(dem, sym("f64")) and
                            (not (rai is None)) and
                            al_truthy(xa_o2_f64abi_gpr_arg_ok_p(head(args), head(rai), kenv, tenv, ftypes, stypes, funs, fn))):
                            return xa_o2_f64abi_body_loop(cons([head(args), sym("gpr"), None, kenv, tenv], rem), fn, arity, ftypes, stypes, funs, curset, hasraw)
                        else:
                            return None
                elif al_eq(dem, sym("f64")):
                    sr = xa_o2_f64abi_step_call_f64(hn, args, argc, rem, kenv, tenv, ftypes, stypes, funs, fn, curset)
                    if (sr is None):
                        return None
                    else:
                        return xa_o2_f64abi_body_loop(tail(sr), fn, arity, ftypes, stypes, funs, curset, hasraw)
                else:
                    sr = xa_o2_f64abi_step_call_gpr(hn, args, argc, rem, kenv, tenv, ftypes, stypes, funs, fn, curset, hasraw)
                    if (sr is None):
                        return None
                    else:
                        return xa_o2_f64abi_body_loop(tail(sr), fn, arity, ftypes, stypes, funs, curset, hasraw)

# Checks whether a candidate function body satisfies `$f64` dual-entry ABI rules against `curset`.
def xa_o2_f64abi_fn_ok_p(fn, ftypes, stypes, funs, curset, hasraw):
    frec = xa_sb_get_val(fn, funs)
    arity = nth(1, frec)
    params = nth(2, frec)
    body = nth(3, frec)
    fhit = xa_sb_get_val(fn, ftypes)
    ptypes = (None if (fhit is None) else head(fhit))
    ep = xa_o2_f64abi_bind_params(params, ptypes, None, None)
    return xa_o2_f64abi_body_loop(xa_o2_f64abi_push_seq(body, sym("f64"), True, head(ep), tail(ep), None), fn, arity, ftypes, stypes, funs, curset, hasraw)

# Optimistically seeds unmutated, uncaptured `f64`-returning functions (1-6 params, 1-4 `f64` params) for
# `$f64` ABI fixpoint.
def xa_o2_f64abi_seed(names, funs, ftypes, cands, candlist):
    if (names is None):
        return cons(cands, candlist)
    else:
        fn = head(names)
        if al_equal(al_len(fn), 0):
            return xa_o2_f64abi_seed(tail(names), funs, ftypes, cands, candlist)
        else:
            frec = xa_sb_get_val(fn, funs)
            arity = nth(1, frec)
            params = nth(2, frec)
            body = nth(3, frec)
            fhit = xa_sb_get_val(fn, ftypes)
            if (al_equal(head(frec), 0) or
                (body is None) or
                (arity < 1) or
                (arity > 6) or
                (fhit is None) or
                (not al_equal(tail(fhit), "f64"))):
                return xa_o2_f64abi_seed(tail(names), funs, ftypes, cands, candlist)
            elif (xa_o2_f64abi_count_f64(params, head(fhit), None, 0) is None):
                return xa_o2_f64abi_seed(tail(names), funs, ftypes, cands, candlist)
            else:
                mres = xa_analyze_fn_body_with(params, body)
                if ((head(mres) is None) and (nth(1, mres) is None) and (nth(2, mres) is None)):
                    return xa_o2_f64abi_seed(tail(names), funs, ftypes, xa_sb_put(fn, True, cands), cons(fn, candlist))
                else:
                    return xa_o2_f64abi_seed(tail(names), funs, ftypes, cands, candlist)

# Prunes any `$f64` ABI candidate whose body fails verification under the current surviving set.
def xa_o2_f64abi_fixpt_step(todo, ftypes, stypes, funs, curset, hasraw, nextset, nextlist, changed):
    if (todo is None):
        if al_truthy(changed):
            return xa_o2_f64abi_fixpt(nextlist, ftypes, stypes, funs, nextset, hasraw)
        else:
            return curset
    else:
        fn = head(todo)
        if al_truthy(xa_o2_f64abi_fn_ok_p(fn, ftypes, stypes, funs, curset, hasraw)):
            return xa_o2_f64abi_fixpt_step(tail(todo), ftypes, stypes, funs, curset, hasraw, xa_sb_put(fn, True, nextset), cons(fn, nextlist), changed)
        else:
            return xa_o2_f64abi_fixpt_step(tail(todo), ftypes, stypes, funs, curset, hasraw, nextset, nextlist, True)

# Greatest-fixpoint loop converging on the set of functions eligible for unboxed `$f64` cross-call entry points.
def xa_o2_f64abi_fixpt(candlist, ftypes, stypes, funs, curset, hasraw):
    if (candlist is None):
        return None
    else:
        return xa_o2_f64abi_fixpt_step(candlist, ftypes, stypes, funs, curset, hasraw, None, None, None)

# Computes the `$f64` dual-entry ABI table (when whole-program `-O2`, untraced, non-sandbox, no
# contracts/retguard) and stores it in `lintbl` slot 7.
def xa_o2_attach_f64abi(mod):
    if ((xa_cmod_o2_p(mod) is None) or
        (not al_equal(al_len(xa_cmod_xcmobjpfx(mod)), 0)) or
        (not (xa_cmod_xcmprof(mod) is None)) or
        al_truthy(xa_cmod_sandbox_p(mod)) or
        al_truthy((lambda tfn: (None if (tfn is None) else al_bool((al_len(tfn) > 0))))(xa_cmod_trace_fn(mod))) or
        al_truthy(xa_cmod_contracts_p(mod)) or
        (not (xa_cmod_retguard(mod) is None))):
        return mod
    else:
        tt = xa_cmod_typtbl(mod)
        ft = (None if (tt is None) else head(tt))
        st = (None if (tt is None) else head(tail(tt)))
        hasraw = xa_o2_mod_has_raw_struct_p(mod)
        sr = xa_o2_f64abi_seed(xa_cmod_xcmfunord(mod), xa_cmod_xcmfuns(mod), ft, None, None)
        f64t = xa_o2_f64abi_fixpt(tail(sr), ft, st, xa_cmod_xcmfuns(mod), head(sr), hasraw)
        if (f64t is None):
            return mod
        else:
            lt = xa_cmod_lintbl(mod)
            nlt = [
                xa_lintbl_cons(lt),
                xa_lintbl_vec(lt),
                xa_lintbl_map(lt),
                xa_lintbl_rev(lt),
                xa_lintbl_noalloc(lt),
                xa_lintbl_total(lt),
                xa_lintbl_bce(lt),
                f64t
            ]
            return xa_cmod_set_lintbl(mod, nlt)

# --- -O2 Exact Multi-Value Producer Detector ---
# Returns the tail (result-producing) expression of a non-empty sequence for multi-value return analysis.
def xa_o2_mv_last_expr(xs):
    if (tail(xs) is None):
        return head(xs)
    else:
        return xa_o2_mv_last_expr(tail(xs))

# Recognizes an unshadowed `t` catch-all test in a `cond` clause.
def xa_cond_is_default_p(test, shadow_t):
    return (al_equal(test, True) and al_bool((shadow_t is None)))

# Recognizes an `else` or `t` default arm head in a `case` form.
def xa_case_is_def_head_p(hd):
    if (symbolp(hd) is None):
        return None
    else:
        nm = str(hd)
        return (al_equal(nm, "else") or al_equal(nm, "t"))

# Queues `cond` clause tail expressions for exact multi-value checking, failing if the final clause lacks `t`.
def xa_o2_mv_push_cond(cls, curfn, depth, shad, stk):
    if (cls is None):
        return None
    else:
        cl = head(cls)
        if ((pairp(cl) is None) or (pairp(tail(cl)) is None)):
            return None
        else:
            nstk = cons([xa_o2_mv_last_expr(tail(cl)), curfn, depth, shad], stk)
            if (tail(cls) is None):
                if al_truthy(xa_cond_is_default_p(head(cl), xa_avl_get("t", shad))):
                    return cons(True, nstk)
                else:
                    return None
            else:
                return xa_o2_mv_push_cond(tail(cls), curfn, depth, shad, nstk)

# Queues `case` clause tail expressions for exact multi-value checking, failing if no `else`/`t` default arm exists.
def xa_o2_mv_push_case(cls, hasdef, curfn, depth, shad, stk):
    if (cls is None):
        if al_truthy(hasdef):
            return cons(True, stk)
        else:
            return None
    else:
        cl = head(cls)
        if ((pairp(cl) is None) or (pairp(tail(cl)) is None)):
            return None
        else:
            isdef = (hasdef if al_truthy(hasdef) else xa_case_is_def_head_p(head(cl)))
            nstk = cons([xa_o2_mv_last_expr(tail(cl)), curfn, depth, shad], stk)
            return xa_o2_mv_push_case(tail(cls), isdef, curfn, depth, shad, nstk)

# Forms (`funcall`, `apply`, `catch-return`, `return-val`) treated as opaque/multi-value in single-return inference.
def xa_o2_single_ret_opaque_p(hn):
    bn = xa_bi_name(hn)
    return (
        al_equal(bn, "funcall") or
        (al_equal(bn, "apply") or (al_equal(bn, "catch-return") or al_equal(bn, "return-val")))
    )

# Checks whether a direct/known-fn tail call provably returns 1 value via declared arity or cycle-guarded body check.
def xa_o2_single_ret_call_target(hn, check_arity, argc, stk, seen, tables):
    frec = xa_sb_get_val(hn, head(tables))
    declared = xa_sb_get_val(hn, nth(2, tables))
    if (frec is None):
        return (
            (
                xa_o2_single_ret_loop(stk, seen, tables)
                if al_truthy(xa_builtin_info(xa_bi_name(hn)))
                else None
            )
            if (not al_truthy(xa_sb_has_p(string_downcase(hn), nth(1, tables))))
            else None
        )
    elif (not (declared is None)):
        if al_equal(declared, 1):
            return xa_o2_single_ret_loop(stk, seen, tables)
        else:
            return None
    elif (not (xa_sb_has_p(hn, seen) is None)):
        return xa_o2_single_ret_loop(stk, seen, tables)
    elif (((check_arity is None) or al_equal(argc, nth(1, frec))) and pairp(nth(3, frec))):
        return xa_o2_single_ret_loop(cons([xa_o2_mv_last_expr(nth(3, frec)), hn, 0, xa_sym_set_add_list(nth(2, frec), None)], stk), xa_avl_put(hn, True, seen), tables)
    else:
        return None

# Checks whether a direct tail call provably returns 1 value via declared arity or transitive body inspection.
def xa_o2_single_ret_call(hn, args, stk, seen, tables):
    return xa_o2_single_ret_call_target(hn, True, xa_list_len(args), stk, seen, tables)

# Check every operand that short-circuit evaluation may return.
def xa_o2_single_ret_push(args, curfn, shad, stk):
    if (args is None):
        return stk
    else:
        return xa_o2_single_ret_push(tail(args), curfn, shad, cons([head(args), curfn, 0, shad], stk))

# Explicit-stack verifier proving every tail leaf of an undeclared callee returns 1 value (failing closed on opaque ops).
def xa_o2_single_ret_loop(stk, seen, tables):
    if (stk is None):
        return True
    else:
        item = head(stk)
        rem = tail(stk)
        expr = head(item)
        curfn = nth(1, item)
        shad = nth(3, item)
        if (pairp(expr) is None):
            return xa_o2_single_ret_loop(rem, seen, tables)
        elif (symbolp(head(expr)) is None):
            return None
        else:
            hn = str(head(expr))
            bn = xa_bi_name(hn)
            args = tail(expr)
            if (not (xa_sb_has_p(hn, shad) is None)):
                return None
            elif (al_equal(hn, "quote") or al_equal(hn, "lambda")):
                return xa_o2_single_ret_loop(rem, seen, tables)
            elif al_equal(hn, "values"):
                if al_equal(xa_list_len(args), 1):
                    return xa_o2_single_ret_loop(rem, seen, tables)
                else:
                    return None
            elif al_equal(hn, "__xa_uniq"):
                if pairp(tail(args)):
                    return xa_o2_single_ret_loop(cons([nth(1, args), curfn, 0, shad], rem), seen, tables)
                else:
                    return None
            elif ((al_equal(bn, "funcall") or al_equal(bn, "apply")) and (xa_sb_has_p(hn, head(tables)) is None)):
                if (pairp(args) and
                    symbolp(head(args)) and
                    (not (head(args) is None)) and
                    (not al_eq(head(args), True))):
                    tnm = str(head(args))
                    ta = xa_bi_alias_p(tnm)
                    tb = (xa_bi_name(tnm) if al_truthy(ta) else tnm)
                    if (al_equal(tb, "funcall") or al_equal(tb, "apply")):
                        return None
                    elif ((not al_truthy(ta)) and (not (xa_sb_has_p(tb, shad) is None))):
                        return None
                    elif al_truthy(ta):
                        if (not (xa_builtin_info(tb) is None)):
                            return xa_o2_single_ret_loop(rem, seen, tables)
                        else:
                            return None
                    elif al_truthy(xa_sb_has_p(tb, head(tables))):
                        return xa_o2_single_ret_call_target(tb, None, 0, rem, seen, tables)
                    elif ((not al_truthy(xa_sb_has_p(string_downcase(tb), nth(1, tables)))) and
                        (not (xa_builtin_info(tb) is None))):
                        return xa_o2_single_ret_loop(rem, seen, tables)
                    else:
                        return None
                else:
                    return None
            elif (al_truthy(xa_o2_single_ret_opaque_p(hn)) and (xa_sb_has_p(hn, head(tables)) is None)):
                return None
            elif al_equal(hn, "if"):
                if (pairp(tail(args)) is None):
                    return None
                else:
                    s1 = (cons([nth(2, args), curfn, 0, shad], rem) if pairp(tail(tail(args))) else rem)
                    s2 = cons([nth(1, args), curfn, 0, shad], s1)
                    return xa_o2_single_ret_loop(s2, seen, tables)
            elif (al_equal(hn, "and") or al_equal(hn, "or")):
                return xa_o2_single_ret_loop(xa_o2_single_ret_push(args, curfn, shad, rem), seen, tables)
            elif (al_equal(hn, "progn") or al_equal(hn, "with-arena")):
                if (pairp(args) is None):
                    return xa_o2_single_ret_loop(rem, seen, tables)
                else:
                    return xa_o2_single_ret_loop(cons([xa_o2_mv_last_expr(args), curfn, 0, shad], rem), seen, tables)
            elif (al_equal(hn, "let") or al_equal(hn, "let*")):
                if ((pairp(args) is None) or (pairp(tail(args)) is None)):
                    return None
                else:
                    nshad = xa_sym_set_add_list(xa_o2_let_bnd_names(head(args), None), shad)
                    return xa_o2_single_ret_loop(cons([xa_o2_mv_last_expr(tail(args)), curfn, 0, nshad], rem), seen, tables)
            elif (al_equal(hn, "mv-let") or al_equal(hn, "bind")):
                if ((pairp(args) is None) or (pairp(tail(args)) is None) or (pairp(tail(tail(args))) is None)):
                    return None
                else:
                    nshad = xa_sym_set_add_list(head(args), shad)
                    return xa_o2_single_ret_loop(cons([xa_o2_mv_last_expr(tail(tail(args))), curfn, 0, nshad], rem), seen, tables)
            elif al_equal(hn, "cond"):
                res = xa_o2_mv_push_cond(args, curfn, 0, shad, rem)
                if (res is None):
                    return None
                else:
                    return xa_o2_single_ret_loop(tail(res), seen, tables)
            elif al_equal(hn, "case"):
                if ((pairp(args) is None) or (pairp(tail(args)) is None)):
                    return None
                else:
                    res = xa_o2_mv_push_case(tail(args), None, curfn, 0, shad, rem)
                    if (res is None):
                        return None
                    else:
                        return xa_o2_single_ret_loop(tail(res), seen, tables)
            elif al_equal(hn, "->>"):
                if (pairp(args) is None):
                    return None
                elif (tail(args) is None):
                    return xa_o2_single_ret_loop(cons([head(args), curfn, 0, shad], rem), seen, tables)
                else:
                    ls = xa_o2_mv_last_expr(tail(args))
                    if symbolp(ls):
                        lhn = str(ls)
                        if ((not (xa_sb_has_p(lhn, shad) is None)) or
                            (al_truthy(xa_o2_single_ret_opaque_p(lhn)) and (xa_sb_has_p(lhn, head(tables)) is None))):
                            return None
                        else:
                            return xa_o2_single_ret_call_target(lhn, None, 0, rem, seen, tables)
                    elif (pairp(ls) and symbolp(head(ls))):
                        lhn = str(head(ls))
                        if ((not (xa_sb_has_p(lhn, shad) is None)) or
                            (al_truthy(xa_o2_single_ret_opaque_p(lhn)) and (xa_sb_has_p(lhn, head(tables)) is None))):
                            return None
                        else:
                            return xa_o2_single_ret_call_target(lhn, None, 0, rem, seen, tables)
                    else:
                        return None
            else:
                return xa_o2_single_ret_call(hn, args, rem, seen, tables)

# Proves a direct call can replace its primary value with a scalar temporary without losing secondary values.
def xa_o2_function_single_ret_p(callee, funs, globs, retcnts):
    declared = xa_sb_get_val(callee, retcnts)
    frec = xa_sb_get_val(callee, funs)
    if al_equal(declared, 1):
        return True
    elif (not (declared is None)):
        return None
    elif ((frec is None) or (pairp(nth(3, frec)) is None)):
        return None
    else:
        return xa_o2_single_ret_loop([[xa_o2_mv_last_expr(nth(3, frec)), callee, 0, xa_sym_set_add_list(nth(2, frec), None)]], xa_avl_put(callee, True, None), [funs, globs, retcnts])

# === Post-PWF R1-D: Derived block-param elimination (`xa-air-opt-r1-dedup-phi-fn`) & loop-header fixnum unboxing (`xa-air-opt-r1-unbox-lh-fn`) ===
# Drop element at index `drop-i` from list `xs`.
# local
def xa_air_r1_drop_nth(xs, i: int, drop_i: int, acc):
    if (xs is None):
        return reverse(acc)
    else:
        return xa_air_r1_drop_nth(tail(xs), al_wrap((i + 1)), drop_i, (acc if al_num_eq(i, drop_i) else cons(head(xs), acc)))

# Collect single-dst defs across all blocks into `def-m`.
# local
def xa_air_r1_defm_insts(insts: list[Any], i: int, n: int, def_m):
    if (i >= n):
        return def_m
    else:
        ins = al_vec_ref(insts, i)
        ds = xa_air_inst_dsts(ins)
        return xa_air_r1_defm_insts(insts, al_wrap((i + 1)), n, (
            map_put(def_m, xa_air_v_dst_name(head(ds)), ins)
            if (pairp(ds) and (tail(ds) is None))
            else def_m
        ))

# local
def xa_air_r1_defm_blks(blocks: list[Any], b: int, nb: int, def_m):
    if (b >= nb):
        return def_m
    else:
        insts = xa_air_blk_insts(al_vec_ref(blocks, b))
        return xa_air_r1_defm_blks(blocks, al_wrap((b + 1)), nb, xa_air_r1_defm_insts(insts, 0, al_len(insts), def_m))

# Classify `arg-j` as a pure derivation of `arg-k`: `('fixw)`, `('shl K)`, or `('fw-and-shl3 M)`, else nil.
# local
def xa_air_r1_derive_kind(aj, ak, def_m):
    if (not (al_eq(xa_air_v_op_tag(aj), sym("var")) and al_eq(xa_air_v_op_tag(ak), sym("var")))):
        return None
    else:
        ins = def_m.get(xa_air_v_op_arg1(aj))
        if (ins is None):
            return None
        else:
            op = str(xa_air_inst_op(ins))
            as_ = xa_air_inst_args(ins)
            kn = xa_air_v_op_arg1(ak)
            if (al_equal(op, "l.fix.word") and
                al_num_eq(xa_list_len(as_), 1) and
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var"))):
                w0 = xa_air_v_op_arg1(nth(0, as_))
                if al_equal(w0, kn):
                    return [sym("fixw")]
                else:
                    ai = def_m.get(w0)
                    if ((ai is None) or (not al_equal(str(xa_air_inst_op(ai)), "l.and"))):
                        return None
                    else:
                        aas = xa_air_inst_args(ai)
                        if (not (al_num_eq(xa_list_len(aas), 2) and
                            al_eq(xa_air_v_op_tag(nth(0, aas)), sym("var")) and
                            al_eq(xa_air_v_op_tag(nth(1, aas)), sym("imm-i")) and
                            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, aas)))))):
                            return None
                        else:
                            si = def_m.get(xa_air_v_op_arg1(nth(0, aas)))
                            if ((not (si is None)) and
                                al_equal(str(xa_air_inst_op(si)), "l.shl") and
                                al_num_eq(xa_list_len(xa_air_inst_args(si)), 2) and
                                al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(si))), sym("var")) and
                                al_equal(xa_air_v_op_arg1(nth(0, xa_air_inst_args(si))), kn) and
                                al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(si))), sym("imm-i")) and
                                al_equal(xa_air_v_op_arg1(nth(1, xa_air_inst_args(si))), 3)):
                                return [sym("fw-and-shl3"), xa_air_v_op_arg1(nth(1, aas))]
                            else:
                                return None
            elif (al_equal(op, "l.shl") and
                al_num_eq(xa_list_len(as_), 2) and
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                al_equal(xa_air_v_op_arg1(nth(0, as_)), kn) and
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))) and
                (xa_air_v_op_arg1(nth(1, as_)) >= 1) and
                (xa_air_v_op_arg1(nth(1, as_)) <= 63)):
                return [sym("shl"), xa_air_v_op_arg1(nth(1, as_))]
            else:
                return None

# local
def xa_air_r1_edges_derive(edges, j: int, k: int, def_m, spec):
    if (edges is None):
        return spec
    else:
        es = head(edges)
        n = xa_list_len(es)
        if ((j >= n) or (k >= n)):
            return None
        else:
            d = xa_air_r1_derive_kind(nth(j, es), nth(k, es), def_m)
            if (d is None):
                return None
            elif (spec is None):
                return xa_air_r1_edges_derive(tail(edges), j, k, def_m, d)
            elif al_equal(d, spec):
                return xa_air_r1_edges_derive(tail(edges), j, k, def_m, spec)
            else:
                return None

# local
def xa_air_r1_find_k(k: int, np: int, j: int, edges, def_m):
    if (k >= np):
        return None
    elif al_num_eq(k, j):
        return xa_air_r1_find_k(al_wrap((k + 1)), np, j, edges, def_m)
    else:
        d = xa_air_r1_edges_derive(edges, j, k, def_m, None)
        if (not (d is None)):
            return cons(k, d)
        else:
            return xa_air_r1_find_k(al_wrap((k + 1)), np, j, edges, def_m)

# local
def xa_air_r1_find_phi_pair(j: int, np: int, ps, insts: list[Any], edges, def_m):
    if (j >= np):
        return None
    else:
        pjn = xa_air_v_dst_name(nth(j, ps))
        hit = (
            None
            if al_truthy(xa_air_r1_pinned_uses_var_p(insts, 0, al_len(insts), pjn))
            else xa_air_r1_find_k(0, np, j, edges, def_m)
        )
        if (not (hit is None)):
            return [j, head(hit), tail(hit)]
        else:
            return xa_air_r1_find_phi_pair(al_wrap((j + 1)), np, ps, insts, edges, def_m)

# local
def xa_air_r1_dedup_ops(tas, tnm, drop_j: int, acc):
    if (tas is None):
        return reverse(acc)
    else:
        a = head(tas)
        if (al_eq(xa_air_v_op_tag(a), sym("blk-ref")) and al_equal(xa_air_v_op_arg1(a), tnm)):
            return xa_air_r1_dedup_ops(tail(tas), tnm, drop_j, cons([sym("blk-ref"), tnm, xa_air_r1_drop_nth(xa_air_v_op_arg2(a), 0, drop_j, None)], acc))
        else:
            return xa_air_r1_dedup_ops(tail(tas), tnm, drop_j, cons(a, acc))

# local
def xa_air_r1_dedup_apply(blocks: list[Any], b: int, nb: int, tid: int, tnm, drop_j: int, pins_list, acc):
    if (b >= nb):
        return xa_air_list_to_vec(reverse(acc))
    else:
        blk = al_vec_ref(blocks, b)
        tm0 = xa_air_blk_term(blk)
        tm1 = (
            None
            if (tm0 is None)
            else xa_air_mk_term(
                xa_air_term_op(tm0),
                xa_air_r1_dedup_ops(xa_air_term_args(tm0), tnm, drop_j, None),
                xa_air_term_src(tm0),
                xa_air_term_attrs(tm0)
            )
        )
        ps1 = (
            xa_air_r1_drop_nth(xa_air_blk_params(blk), 0, drop_j, None)
            if al_num_eq(b, tid)
            else xa_air_blk_params(blk)
        )
        i0 = xa_air_blk_insts(blk)
        i1 = (
            xa_air_r1_prepend_vec(pins_list, i0, 0, al_len(i0), reverse(pins_list))
            if al_num_eq(b, tid)
            else i0
        )
        nblk = xa_air_mk_blk(b, xa_air_blk_name(blk), ps1, i1, tm1, xa_air_blk_attrs(blk))
        return xa_air_r1_dedup_apply(blocks, al_wrap((b + 1)), nb, tid, tnm, drop_j, pins_list, cons(nblk, acc))

# local
def xa_air_r1_dedup_scan(blocks: list[Any], b: int, nb: int, in_m, def_m, vt):
    if (b >= nb):
        return None
    else:
        blk = al_vec_ref(blocks, b)
        ps = xa_air_blk_params(blk)
        np = xa_list_len(ps)
        es = in_m.get(b)
        if (al_num_eq(b, 0) or
            (np < 2) or
            (es is None) or
            al_eq(es, sym("sw")) or
            al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "loop-header"))):
            return xa_air_r1_dedup_scan(blocks, al_wrap((b + 1)), nb, in_m, def_m, vt)
        else:
            hit = xa_air_r1_find_phi_pair(0, np, ps, xa_air_blk_insts(blk), es, def_m)
            if (hit is None):
                return xa_air_r1_dedup_scan(blocks, al_wrap((b + 1)), nb, in_m, def_m, vt)
            else:
                j = nth(0, hit)
                k = nth(1, hit)
                spec = nth(2, hit)
                pj = nth(j, ps)
                pk = nth(k, ps)
                pjn = xa_air_v_dst_name(pj)
                pkn = xa_air_v_dst_name(pk)
                pins_l = ([xa_air_mk_inst([[pjn, xa_air_v_dst_type(pj)]], "l.fix.word", [[sym("var"), pkn]], None, None, None)] if al_eq(head(spec), sym("fixw")) else ((
                    lambda t0:
                        (
                            lambda t1:
                                [
                                    xa_air_mk_inst([[t0, "i64"]], "l.shl", [[sym("var"), pkn], [sym("imm-i"), 3]], None, None, None),
                                    xa_air_mk_inst(
                                        [[t1, "i64"]],
                                        "l.and",
                                        [[sym("var"), t0], [sym("imm-i"), nth(1, spec)]],
                                        None,
                                        None,
                                        None
                                    ),
                                    xa_air_mk_inst([[pjn, xa_air_v_dst_type(pj)]], "l.fix.word", [[sym("var"), t1]], None, None, None)
                                ]
                        )(xa_air_opt_loop_fresh_blk(("_r1da_" + pjn + "_"), "", j, vt, map_put({}, t0, True)))
                )(xa_air_opt_loop_fresh_blk(("_r1ds_" + pjn + "_"), "", j, vt, {})) if al_eq(head(spec), sym("fw-and-shl3")) else [
                    xa_air_mk_inst(
                        [[pjn, xa_air_v_dst_type(pj)]],
                        "l.shl",
                        [[sym("var"), pkn], [sym("imm-i"), nth(1, spec)]],
                        None,
                        None,
                        None
                    )
                ]))
                return [b, xa_air_blk_name(blk), j, pins_l]

# local
def xa_air_r1_dedup_loop(fn, rounds: int):
    if (rounds <= 0):
        return fn
    else:
        blocks = xa_air_fn_blocks(fn)
        nb = al_len(blocks)
        blkidx = xa_air_fn_blkidx(fn)
        vt = xa_air_fn_valtbl(fn)
        in_m = xa_air_r1_collect_in(blocks, 0, nb, blkidx, {})
        def_m = xa_air_r1_defm_blks(blocks, 0, nb, {})
        hit = xa_air_r1_dedup_scan(blocks, 1, nb, in_m, def_m, vt)
        if (hit is None):
            return fn
        else:
            nfn = xa_air_opt_l_cfg_dce(
                xa_air_opt_rebuild_fn(
                    fn,
                    xa_air_r1_dedup_apply(blocks, 0, nb, nth(0, hit), nth(1, hit), nth(2, hit), nth(3, hit), None)
                )
            )
            return xa_air_r1_dedup_loop(nfn, al_wrap((rounds - 1)))

# Public entry: Eliminate redundant derived `l.shl` / `l.fix.word` / `fw-and-shl3` block parameters (up to 6 rounds).
def xa_air_opt_r1_dedup_phi_fn(fn):
    if (not al_truthy(xa_air_opt_loop_enabled_p(fn))):
        return fn
    else:
        return xa_air_r1_dedup_loop(fn, 6)

# --- General non-counted loop-header `val (fix)` -> `i64` raw parameter unboxer ---
# Check that `pnm` is ONLY used in `l.val.bits pnm` or pass-through into `hnm` at any `fix`-typed slot in `ok-slots`.
# local
def xa_air_r1_lh_ops_ok_p(as_, pnm, hnm, ok_slots):
    if (as_ is None):
        return True
    elif (al_eq(xa_air_v_op_tag(head(as_)), sym("var")) and al_equal(xa_air_v_op_arg1(head(as_)), pnm)):
        return None
    elif al_eq(xa_air_v_op_tag(head(as_)), sym("blk-ref")):
        tn = xa_air_v_op_arg1(head(as_))
        bargs = xa_air_v_op_arg2(head(as_))
        return (
            xa_air_r1_lh_ops_ok_p(tail(as_), pnm, hnm, ok_slots)
            if al_truthy(xa_air_r1_lh_bargs_ok_p(bargs, 0, pnm, al_equal(tn, hnm), ok_slots))
            else None
        )
    elif al_eq(xa_air_v_op_tag(head(as_)), sym("sw-arm")):
        br = xa_air_v_op_arg2(head(as_))
        return (
            (
                xa_air_r1_lh_ops_ok_p(tail(as_), pnm, hnm, ok_slots)
                if (not al_truthy(xa_air_sbb_bref_uses_any_p(xa_air_v_op_arg2(br), map_put({}, pnm, True))))
                else None
            )
            if al_eq(xa_air_v_op_tag(br), sym("blk-ref"))
            else None
        )
    else:
        return xa_air_r1_lh_ops_ok_p(tail(as_), pnm, hnm, ok_slots)

# local
def xa_air_r1_lh_bargs_ok_p(bargs, i: int, pnm, same_h, ok_slots):
    if (bargs is None):
        return True
    elif (al_eq(xa_air_v_op_tag(head(bargs)), sym("var")) and
        al_equal(xa_air_v_op_arg1(head(bargs)), pnm)):
        return (
            (
                xa_air_r1_lh_bargs_ok_p(tail(bargs), al_wrap((i + 1)), pnm, same_h, ok_slots)
                if (i in ok_slots)
                else None
            )
            if al_truthy(same_h)
            else None
        )
    else:
        return xa_air_r1_lh_bargs_ok_p(tail(bargs), al_wrap((i + 1)), pnm, same_h, ok_slots)

# local
def xa_air_r1_lh_scan_insts(insts: list[Any], i: int, n: int, pnm, hnm, ok_slots, bmap):
    if (i >= n):
        return cons(True, bmap)
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        ds = xa_air_inst_dsts(ins)
        as_ = xa_air_inst_args(ins)
        if (al_equal(op, "l.val.bits") and
            pairp(ds) and
            (tail(ds) is None) and
            al_num_eq(xa_list_len(as_), 1) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(0, as_)), pnm)):
            return xa_air_r1_lh_scan_insts(insts, al_wrap((i + 1)), n, pnm, hnm, ok_slots, map_put(bmap, xa_air_v_dst_name(head(ds)), True))
        elif (not al_truthy(xa_air_r1_lh_ops_ok_p(as_, pnm, hnm, ok_slots))):
            return cons(None, bmap)
        else:
            return xa_air_r1_lh_scan_insts(insts, al_wrap((i + 1)), n, pnm, hnm, ok_slots, bmap)

# local
def xa_air_r1_lh_check_p(blocks: list[Any], b: int, nb: int, pnm, hnm, ok_slots, bmap):
    if (b >= nb):
        return cons(True, bmap)
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        tm = xa_air_blk_term(blk)
        r = xa_air_r1_lh_scan_insts(insts, 0, al_len(insts), pnm, hnm, ok_slots, bmap)
        if (not al_truthy(head(r))):
            return r
        elif ((not (tm is None)) and
            (not al_truthy(xa_air_r1_lh_ops_ok_p(xa_air_term_args(tm), pnm, hnm, ok_slots)))):
            return cons(None, tail(r))
        else:
            return xa_air_r1_lh_check_p(blocks, al_wrap((b + 1)), nb, pnm, hnm, ok_slots, tail(r))

# Profitability: true if any `b in bmap` feeds `(l.sar b 3)`, or an incoming arg cancels `shl 3` with cmp/sar/and uses only.
# local
def xa_air_r1_lh_arg_cancellable_p(arg, def_m):
    if (not al_eq(xa_air_v_op_tag(arg), sym("var"))):
        return None
    else:
        ins = def_m.get(xa_air_v_op_arg1(arg))
        if (ins is None):
            return None
        else:
            op = str(xa_air_inst_op(ins))
            as_ = xa_air_inst_args(ins)
            if al_equal(op, "h.const"):
                return True
            elif (al_equal(op, "l.fix.word") and
                al_num_eq(xa_list_len(as_), 1) and
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var"))):
                w = def_m.get(xa_air_v_op_arg1(nth(0, as_)))
                if (w is None):
                    return None
                else:
                    wop = str(xa_air_inst_op(w))
                    was = xa_air_inst_args(w)
                    return (
                        True
                        if al_equal(wop, "l.shl")
                        else (
                            (
                                (
                                    (
                                        lambda z:
                                            (
                                                al_bool((not (z is None))) and
                                                (al_equal(str(xa_air_inst_op(z)), "l.shl") or al_equal(str(xa_air_inst_op(z)), "l.sar"))
                                            )
                                    )(def_m.get(xa_air_v_op_arg1(nth(0, was))))
                                    if al_eq(xa_air_v_op_tag(nth(0, was)), sym("var"))
                                    else None
                                )
                                if al_num_eq(xa_list_len(was), 2)
                                else None
                            )
                            if al_equal(wop, "l.and")
                            else None
                        )
                    )
            else:
                return None

# local
def xa_air_r1_lh_edges_score(edges, pi: int, pnm, def_m, cancel: int, non_self: int):
    if (edges is None):
        return cons(cancel, non_self)
    else:
        es = head(edges)
        a = (nth(pi, es) if (pi < xa_list_len(es)) else None)
        if (a is None):
            return cons(0, 99)
        elif (al_eq(xa_air_v_op_tag(a), sym("var")) and al_equal(xa_air_v_op_arg1(a), pnm)):
            return xa_air_r1_lh_edges_score(tail(edges), pi, pnm, def_m, cancel, non_self)
        else:
            return xa_air_r1_lh_edges_score(tail(edges), pi, pnm, def_m, (al_wrap((cancel + 1)) if al_truthy(xa_air_r1_lh_arg_cancellable_p(a, def_m)) else cancel), al_wrap((non_self + 1)))

# Scan all uses of `bmap`: returns `(cons sc bc)` where `(l.add b (i 8*K))` counts as `sc` when small offset, not `bc`.
# local
def xa_air_r1_lh_buse_insts(insts: list[Any], i: int, n: int, bmap, is_cold, sc: int, bc: int):
    if (i >= n):
        return cons(sc, bc)
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        hit = xa_air_sbb_ops_uses_any_p(as_, bmap)
        if (not al_truthy(hit)):
            return xa_air_r1_lh_buse_insts(insts, al_wrap((i + 1)), n, bmap, is_cold, sc, bc)
        elif (al_equal(op, "l.sar") and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(1, as_)), 3)):
            return xa_air_r1_lh_buse_insts(insts, al_wrap((i + 1)), n, bmap, is_cold, al_wrap((sc + 1)), bc)
        elif (al_truthy(xa_air_s3_cmp_op_p(op)) or al_equal(op, "l.and") or al_truthy(is_cold)):
            return xa_air_r1_lh_buse_insts(insts, al_wrap((i + 1)), n, bmap, is_cold, sc, bc)
        else:
            return xa_air_r1_lh_buse_insts(insts, al_wrap((i + 1)), n, bmap, is_cold, sc, al_wrap((bc + 1)))

# local
def xa_air_r1_lh_buse_blks(blocks: list[Any], b: int, nb: int, bmap, sc: int, bc: int):
    if (b >= nb):
        return cons(sc, bc)
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        is_c = xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "cold")
        r = xa_air_r1_lh_buse_insts(insts, 0, al_len(insts), bmap, is_c, sc, bc)
        tm = xa_air_blk_term(blk)
        bc1 = (
            al_wrap((tail(r) + 2))
            if ((not (tm is None)) and al_truthy(xa_air_sbb_ops_uses_any_p(xa_air_term_args(tm), bmap)))
            else tail(r)
        )
        return xa_air_r1_lh_buse_blks(blocks, al_wrap((b + 1)), nb, bmap, head(r), bc1)

# Emit `(l.sar (l.val.bits arg) 3)` (or `(l.sar w 3)` / `(i K)`) at end of predecessor block for edge arg `a`.
# local
def xa_air_r1_lh_unbox_arg(a, pnm, rnm, def_m, pfx, vt, taken, ex_acc):
    if (al_eq(xa_air_v_op_tag(a), sym("var")) and al_equal(xa_air_v_op_arg1(a), pnm)):
        return [[sym("var"), rnm], ex_acc, taken]
    elif (al_eq(xa_air_v_op_tag(a), sym("var")) and (not (def_m.get(xa_air_v_op_arg1(a)) is None))):
        ins = def_m.get(xa_air_v_op_arg1(a))
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        if (al_equal(op, "h.const") and
            al_num_eq(xa_list_len(as_), 1) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(0, as_))))):
            return [[sym("imm-i"), xa_air_v_op_arg1(nth(0, as_))], ex_acc, taken]
        elif (al_equal(op, "l.fix.word") and
            al_num_eq(xa_list_len(as_), 1) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var"))):
            tn = xa_air_opt_loop_fresh_blk(pfx, "_u", 0, vt, taken)
            i0 = xa_air_mk_inst([[tn, "i64"]], "l.sar", [nth(0, as_), [sym("imm-i"), 3]], None, None, None)
            return [[sym("var"), tn], cons(i0, ex_acc), map_put(taken, tn, True)]
        else:
            t0 = xa_air_opt_loop_fresh_blk(pfx, "_b", 0, vt, taken)
            t1 = xa_air_opt_loop_fresh_blk(pfx, "_u", 0, vt, map_put(taken, t0, True))
            i0 = xa_air_mk_inst([[t0, "i64"]], "l.val.bits", [a], None, None, None)
            i1 = xa_air_mk_inst([[t1, "i64"]], "l.sar", [[sym("var"), t0], [sym("imm-i"), 3]], None, None, None)
            return [[sym("var"), t1], cons(i1, cons(i0, ex_acc)), map_put(map_put(taken, t0, True), t1, True)]
    else:
        t0 = xa_air_opt_loop_fresh_blk(pfx, "_b", 0, vt, taken)
        t1 = xa_air_opt_loop_fresh_blk(pfx, "_u", 0, vt, map_put(taken, t0, True))
        i0 = xa_air_mk_inst([[t0, "i64"]], "l.val.bits", [a], None, None, None)
        i1 = xa_air_mk_inst([[t1, "i64"]], "l.sar", [[sym("var"), t0], [sym("imm-i"), 3]], None, None, None)
        return [[sym("var"), t1], cons(i1, cons(i0, ex_acc)), map_put(map_put(taken, t0, True), t1, True)]

# local
def xa_air_r1_lh_rep_nth(xs, i: int, ti: int, nv, acc):
    if (xs is None):
        return reverse(acc)
    else:
        return xa_air_r1_lh_rep_nth(tail(xs), al_wrap((i + 1)), ti, nv, cons((nv if al_num_eq(i, ti) else head(xs)), acc))

# Rewrite every `blk-ref` to `hnm` for unboxed slot map `rmap` (`pi -> rnm`, `pmap`: `pnm -> rnm`).
# local
def xa_air_r1_lh_unbox_bargs(bargs, i: int, rmap, pmap, def_m, pfx, vt, taken, ex_acc, b_acc):
    if (bargs is None):
        return [reverse(b_acc), ex_acc, taken]
    else:
        a = head(bargs)
        if (i in rmap):
            a_raw = (
                [[sym("var"), pmap.get(xa_air_v_op_arg1(a))], ex_acc, taken]
                if (al_eq(xa_air_v_op_tag(a), sym("var")) and (xa_air_v_op_arg1(a) in pmap))
                else xa_air_r1_lh_unbox_arg(a, "", "", def_m, (pfx + "_" + number_to_string(i)), vt, taken, ex_acc)
            )
            return xa_air_r1_lh_unbox_bargs(tail(bargs), al_wrap((i + 1)), rmap, pmap, def_m, pfx, vt, nth(2, a_raw), nth(1, a_raw), cons(nth(0, a_raw), b_acc))
        else:
            return xa_air_r1_lh_unbox_bargs(tail(bargs), al_wrap((i + 1)), rmap, pmap, def_m, pfx, vt, taken, ex_acc, cons(a, b_acc))

# Rewrite `tas` for `hnm`, splitting conditional `br` arms that need unboxing `ex` into edge blocks off hot loop headers.
# local
def xa_air_r1_lh_rw_tas_g(tas, hnm, rmap, pmap, def_m, pfx, ei: int, is_br, vt, taken, blkidx, tb, nid: int, ex_acc, t_acc, eb_acc):
    if (tas is None):
        return [reverse(t_acc), ex_acc, taken, tb, nid, eb_acc]
    else:
        a = head(tas)
        if (al_eq(xa_air_v_op_tag(a), sym("blk-ref")) and al_equal(xa_air_v_op_arg1(a), hnm)):
            r = xa_air_r1_lh_unbox_bargs(xa_air_v_op_arg2(a), 0, rmap, pmap, def_m, (pfx + number_to_string(ei)), vt, taken, (None if al_truthy(is_br) else ex_acc), None)
            nb = [sym("blk-ref"), hnm, nth(0, r)]
            rex = nth(1, r)
            if (al_truthy(is_br) and pairp(rex)):
                enm = xa_air_opt_loop_fresh_blk((pfx + "e"), "", ei, blkidx, tb)
                eb = xa_air_mk_blk(
                    nid,
                    enm,
                    None,
                    xa_air_list_to_vec(reverse(rex)),
                    xa_air_mk_term("jump", [nb], None, None),
                    None
                )
                return xa_air_r1_lh_rw_tas_g(tail(tas), hnm, rmap, pmap, def_m, pfx, al_wrap((ei + 1)), is_br, vt, nth(2, r), blkidx, map_put(tb, enm, True), al_wrap((nid + 1)), ex_acc, cons([sym("blk-ref"), enm, None], t_acc), cons(eb, eb_acc))
            else:
                return xa_air_r1_lh_rw_tas_g(tail(tas), hnm, rmap, pmap, def_m, pfx, al_wrap((ei + 1)), is_br, vt, nth(2, r), blkidx, tb, nid, (ex_acc if al_truthy(is_br) else rex), cons(nb, t_acc), eb_acc)
        else:
            return xa_air_r1_lh_rw_tas_g(tail(tas), hnm, rmap, pmap, def_m, pfx, al_wrap((ei + 1)), is_br, vt, taken, blkidx, tb, nid, ex_acc, cons(a, t_acc), eb_acc)

# local
def xa_air_r1_lh_rw_insts_g(insts: list[Any], i: int, n: int, pmap, acc):
    if (i >= n):
        return reverse(acc)
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        rnm = (
            pmap.get(xa_air_v_op_arg1(nth(0, as_)))
            if (al_equal(op, "l.val.bits") and
                al_num_eq(xa_list_len(as_), 1) and
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")))
            else None
        )
        nins = (
            ins
            if (rnm is None)
            else xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                "l.shl",
                [[sym("var"), rnm], [sym("imm-i"), 3]],
                None,
                xa_air_inst_src(ins),
                None
            )
        )
        return xa_air_r1_lh_rw_insts_g(insts, al_wrap((i + 1)), n, pmap, cons(nins, acc))

# local
def xa_air_r1_lh_rep_ps(ps, i: int, rmap, acc):
    if (ps is None):
        return reverse(acc)
    else:
        rnm = rmap.get(i)
        return xa_air_r1_lh_rep_ps(tail(ps), al_wrap((i + 1)), rmap, cons((head(ps) if (rnm is None) else [rnm, "i64"]), acc))

# local
def xa_air_r1_lh_apply_g(blocks: list[Any], b: int, nb: int, hid: int, hnm, rmap, pmap, def_m, vt, taken, blkidx, tb, nid: int, acc, eb_acc):
    if (b >= nb):
        return xa_air_list_to_vec(xa_append_fast(reverse(acc), reverse(eb_acc)))
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        tm0 = xa_air_blk_term(blk)
        is_br = (al_bool((not (tm0 is None))) and al_equal(str(xa_air_term_op(tm0)), "br"))
        ps1 = (
            xa_air_r1_lh_rep_ps(xa_air_blk_params(blk), 0, rmap, None)
            if al_num_eq(b, hid)
            else xa_air_blk_params(blk)
        )
        il0 = xa_air_r1_lh_rw_insts_g(insts, 0, al_len(insts), pmap, None)
        tr = (
            [None, None, taken, tb, nid, eb_acc]
            if (tm0 is None)
            else xa_air_r1_lh_rw_tas_g(xa_air_term_args(tm0), hnm, rmap, pmap, def_m, ("_r1u_" + number_to_string(b) + "_"), 0, is_br, vt, taken, blkidx, tb, nid, None, None, eb_acc)
        )
        tm1 = (
            None
            if (tm0 is None)
            else xa_air_mk_term(xa_air_term_op(tm0), nth(0, tr), xa_air_term_src(tm0), xa_air_term_attrs(tm0))
        )
        ex = reverse(nth(1, tr))
        i1 = xa_air_list_to_vec((il0 if (ex is None) else xa_append_fast(il0, ex)))
        nblk = xa_air_mk_blk(b, xa_air_blk_name(blk), ps1, i1, tm1, xa_air_blk_attrs(blk))
        return xa_air_r1_lh_apply_g(blocks, al_wrap((b + 1)), nb, hid, hnm, rmap, pmap, def_m, vt, nth(2, tr), blkidx, nth(3, tr), nth(4, tr), cons(nblk, acc), nth(5, tr))

# Collect candidate `val (fix)` param slots of `H` that only use `l.val.bits` or pass into other `fix` slots of `H`.
# local
def xa_air_r1_lh_fix_slots(ps, pi: int, vt, m):
    if (ps is None):
        return m
    else:
        p = head(ps)
        pnm = xa_air_v_dst_name(p)
        pty = str(xa_air_v_dst_type(p))
        pfs = xa_air_v_val_facts(pnm, vt)
        return xa_air_r1_lh_fix_slots(tail(ps), al_wrap((pi + 1)), vt, (
            map_put(m, pi, pnm)
            if (al_equal(pty, "val") and al_truthy(xa_air_opt_tags_has_p(pfs, "fix")))
            else m
        ))

# Filter `cand-m` (`pi -> pnm`) to the largest closed set where every `p in cand-m` only passes into slots in `cand-m`.
# local
def xa_air_r1_lh_prune_one(blocks: list[Any], nb: int, hnm, ks, cand_m, ncand, chg):
    if (ks is None):
        return cons(ncand, chg)
    else:
        pi = head(ks)
        pnm = cand_m.get(pi)
        chk = xa_air_r1_lh_check_p(blocks, 0, nb, pnm, hnm, cand_m, {})
        if (al_truthy(head(chk)) and (al_len(tail(chk)) > 0)):
            return xa_air_r1_lh_prune_one(blocks, nb, hnm, tail(ks), cand_m, map_put(ncand, pi, pnm), chg)
        else:
            return xa_air_r1_lh_prune_one(blocks, nb, hnm, tail(ks), cand_m, ncand, True)

# Fail closed (return empty map) if closure does not reach fixpoint within fuel.
# local
def xa_air_r1_lh_close(blocks: list[Any], nb: int, hnm, cand_m, fuel: int):
    if al_num_eq(al_len(cand_m), 0):
        return cand_m
    elif (fuel <= 0):
        return {}
    else:
        r = xa_air_r1_lh_prune_one(blocks, nb, hnm, map_keys(cand_m), cand_m, {}, None)
        if (not al_truthy(tail(r))):
            return head(r)
        else:
            return xa_air_r1_lh_close(blocks, nb, hnm, head(r), al_wrap((fuel - 1)))

# Check whether candidate group `cand-m` is closed and profitable (requires `(car chk)` for every candidate).
# local
def xa_air_r1_lh_group_prof(blocks: list[Any], nb: int, hnm, ks, cand_m, edges, def_m, tot_gain: int, ok_all: bool):
    if ((ks is None) or (not al_truthy(ok_all))):
        return (al_bool((tot_gain >= 1)) if al_truthy(ok_all) else None)
    else:
        pi = head(ks)
        pnm = cand_m.get(pi)
        chk = xa_air_r1_lh_check_p(blocks, 0, nb, pnm, hnm, cand_m, {})
        bu = xa_air_r1_lh_buse_blks(blocks, 0, nb, tail(chk), 0, 0)
        sc = head(bu)
        bc = tail(bu)
        es = xa_air_r1_lh_edges_score(edges, pi, pnm, def_m, 0, 0)
        gain = al_wrap((sc + head(es)))
        p_ok = (
            (
                al_bool((sc >= 1)) and
                (al_bool((bc <= 1)) or (al_bool((bc <= 3)) and al_bool((head(es) >= 2))))
            )
            if al_truthy(head(chk))
            else None
        )
        return xa_air_r1_lh_group_prof(blocks, nb, hnm, tail(ks), cand_m, edges, def_m, al_wrap((tot_gain + gain)), (p_ok if al_truthy(ok_all) else None))

# local
def xa_air_r1_lh_build_rmaps(ks, cand_m, vt, taken, rmap, pmap):
    if (ks is None):
        return cons(rmap, pmap)
    else:
        pi = head(ks)
        pnm = cand_m.get(pi)
        rnm = xa_air_opt_loop_fresh_blk((pnm + "_raw"), "", pi, vt, taken)
        return xa_air_r1_lh_build_rmaps(tail(ks), cand_m, vt, map_put(taken, rnm, True), map_put(rmap, pi, rnm), map_put(pmap, pnm, rnm))

# local
def xa_air_r1_lh_scan(blocks: list[Any], b: int, nb: int, in_m, def_m, vt):
    if (b >= nb):
        return None
    else:
        blk = al_vec_ref(blocks, b)
        ps = xa_air_blk_params(blk)
        es = in_m.get(b)
        if (al_num_eq(b, 0) or
            (ps is None) or
            (es is None) or
            al_eq(es, sym("sw")) or
            (not al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "loop-header")))):
            return xa_air_r1_lh_scan(blocks, al_wrap((b + 1)), nb, in_m, def_m, vt)
        else:
            hnm = xa_air_blk_name(blk)
            c0 = xa_air_r1_lh_fix_slots(ps, 0, vt, {})
            cm = xa_air_r1_lh_close(blocks, nb, hnm, c0, al_wrap((al_len(c0) + 1)))
            if ((al_len(cm) > 0) and
                al_truthy(xa_air_r1_lh_group_prof(blocks, nb, hnm, map_keys(cm), cm, es, def_m, 0, True))):
                rm = xa_air_r1_lh_build_rmaps(map_keys(cm), cm, vt, {}, {}, {})
                return [b, hnm, head(rm), tail(rm)]
            else:
                return xa_air_r1_lh_scan(blocks, al_wrap((b + 1)), nb, in_m, def_m, vt)

# local
def xa_air_r1_lh_loop(fn, rounds: int):
    if (rounds <= 0):
        return fn
    else:
        blocks = xa_air_fn_blocks(fn)
        nb = al_len(blocks)
        blkidx = xa_air_fn_blkidx(fn)
        vt = xa_air_fn_valtbl(fn)
        in_m = xa_air_r1_collect_in(blocks, 0, nb, blkidx, {})
        def_m = xa_air_r1_defm_blks(blocks, 0, nb, {})
        hit = xa_air_r1_lh_scan(blocks, 1, nb, in_m, def_m, vt)
        if (hit is None):
            return fn
        else:
            nfn = xa_air_opt_rebuild_fn(
                fn,
                xa_air_r1_lh_apply_g(blocks, 0, nb, nth(0, hit), nth(1, hit), nth(2, hit), nth(3, hit), def_m, vt, {}, blkidx, {}, nb, None, None)
            )
            return xa_air_r1_lh_loop(nfn, al_wrap((rounds - 1)))

# Public entry: Unbox profitable `loop-header` `(p val (fix))` param groups into raw `i64` (`l.val.bits p -> l.shl p_raw 3`).
def xa_air_opt_r1_unbox_lh_fn(fn):
    if (not al_truthy(xa_air_opt_loop_enabled_p(fn))):
        return fn
    else:
        return xa_air_r1_lh_loop(fn, 4)

# === R1-E: LCA-dominator pure non-val-arg branch sinking (`xa-air-opt-r1-sink-br-fn`, sinks `l.shl/add/sub/and/fix.word` to use LCA) ===
# local
def xa_air_r1_lca2(a: int, b: int, idom, nb: int) -> int:
    if al_num_eq(a, b):
        return a
    elif al_truthy(xa_air_r1_dom_p(a, b, idom, nb)):
        return a
    elif al_truthy(xa_air_r1_dom_p(b, a, idom, nb)):
        return b
    elif (a <= 0):
        return 0
    else:
        p = idom.get(a)
        if ((p is None) or al_num_eq(p, a)):
            return 0
        else:
            return xa_air_r1_lca2(p, b, idom, nb)

# True when no block strictly below `top` up to and including `cur` carries `loop-header`.
# local
def xa_air_r1_no_lh_path_p(cur: int, top: int, idom, lh_m, fuel: int):
    if al_num_eq(cur, top):
        return True
    elif ((fuel <= 0) or (cur <= 0) or (cur in lh_m)):
        return None
    else:
        p = idom.get(cur)
        if ((p is None) or al_num_eq(p, cur)):
            return None
        else:
            return xa_air_r1_no_lh_path_p(p, top, idom, lh_m, al_wrap((fuel - 1)))

# local
def xa_air_r1_lca_mark(v, b: int, lm, idom, nb: int):
    cur = lm.get(v)
    return map_put(lm, v, (b if (cur is None) else xa_air_r1_lca2(cur, b, idom, nb)))

# local
def xa_air_r1_lca_bargs(as_, b: int, lm, idom, nb: int):
    if (as_ is None):
        return lm
    else:
        a = head(as_)
        return xa_air_r1_lca_bargs(tail(as_), b, (
            xa_air_r1_lca_mark(xa_air_v_op_arg1(a), b, lm, idom, nb)
            if al_eq(xa_air_v_op_tag(a), sym("var"))
            else lm
        ), idom, nb)

# local
def xa_air_r1_lca_ops(as_, b: int, lm, idom, nb: int):
    if (as_ is None):
        return lm
    else:
        a = head(as_)
        tg = xa_air_v_op_tag(a)
        if al_eq(tg, sym("var")):
            return xa_air_r1_lca_ops(tail(as_), b, xa_air_r1_lca_mark(xa_air_v_op_arg1(a), b, lm, idom, nb), idom, nb)
        elif al_eq(tg, sym("blk-ref")):
            return xa_air_r1_lca_ops(tail(as_), b, xa_air_r1_lca_bargs(xa_air_v_op_arg2(a), b, lm, idom, nb), idom, nb)
        elif al_eq(tg, sym("sw-arm")):
            br = xa_air_v_op_arg2(a)
            return xa_air_r1_lca_ops(tail(as_), b, (
                xa_air_r1_lca_bargs(xa_air_v_op_arg2(br), b, lm, idom, nb)
                if al_eq(xa_air_v_op_tag(br), sym("blk-ref"))
                else lm
            ), idom, nb)
        else:
            return xa_air_r1_lca_ops(tail(as_), b, lm, idom, nb)

# local
def xa_air_r1_lca_insts(insts: list[Any], i: int, n: int, b: int, lm, idom, nb: int):
    if (i >= n):
        return lm
    else:
        return xa_air_r1_lca_insts(insts, al_wrap((i + 1)), n, b, xa_air_r1_lca_ops(xa_air_inst_args(al_vec_ref(insts, i)), b, lm, idom, nb), idom, nb)

# local
def xa_air_r1_lca_blks(blocks: list[Any], b: int, nb: int, lm, idom):
    if (b >= nb):
        return lm
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        tm = xa_air_blk_term(blk)
        lm1 = xa_air_r1_lca_insts(insts, 0, al_len(insts), b, lm, idom, nb)
        lm2 = (lm1 if (tm is None) else xa_air_r1_lca_ops(xa_air_term_args(tm), b, lm1, idom, nb))
        return xa_air_r1_lca_blks(blocks, al_wrap((b + 1)), nb, lm2, idom)

# local
def xa_air_r1_lh_set(blocks: list[Any], b: int, nb: int, m):
    if (b >= nb):
        return m
    else:
        is_lh = xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_vec_ref(blocks, b)), "loop-header")
        return xa_air_r1_lh_set(blocks, al_wrap((b + 1)), nb, (map_put(m, b, True) if al_truthy(is_lh) else m))

# True when an inst in `tb` (`insts[i..n)`) reads `dset` and is itself a sink candidate with use LCA outside `tb`.
# local
def xa_air_r1_sbr_user_moves_p(insts: list[Any], i: int, n: int, tb: int, dset, lm, vt):
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(insts, i)
        ds = xa_air_inst_dsts(ins)
        as_ = xa_air_inst_args(ins)
        l = (lm.get(xa_air_v_dst_name(head(ds))) if (pairp(ds) and (tail(ds) is None)) else None)
        if ((not (l is None)) and
            (not al_num_eq(l, tb)) and
            al_truthy(xa_air_sbb_ops_uses_any_p(as_, dset)) and
            al_truthy(xa_air_r1_pure_sink_op_p(str(xa_air_inst_op(ins)))) and
            al_truthy(xa_air_r1_no_val_args_p(as_, vt))):
            return True
        else:
            return xa_air_r1_sbr_user_moves_p(insts, al_wrap((i + 1)), n, tb, dset, lm, vt)

# Also allow cloning `(l.shl x (i 3))` out of loop-header `B` when used solely in 2 strictly-dominated non-header blocks.
# local
def xa_air_r1_sbr_scan(blocks: list[Any], insts: list[Any], i: int, b: int, lm, um, idom, lh_m, vt, raw_m, nb: int, taken, sink_m, csub_m, sunk_from, kept, chg):
    if (i < 0):
        return [xa_air_list_to_vec(kept), taken, sink_m, csub_m, chg]
    else:
        ins = al_vec_ref(insts, i)
        ds = xa_air_inst_dsts(ins)
        op = str(xa_air_inst_op(ins))
        dn = (xa_air_v_dst_name(head(ds)) if (pairp(ds) and (tail(ds) is None)) else None)
        lca = (None if (dn is None) else lm.get(dn))
        can = (
            (
                (
                    (
                        al_bool((not al_truthy(xa_air_r3sd_ops_in_p(xa_air_inst_args(ins), raw_m))))
                        if al_truthy(xa_air_r1_no_val_args_p(xa_air_inst_args(ins), vt))
                        else None
                    )
                    if al_truthy(xa_air_r1_pure_sink_op_p(op))
                    else None
                )
                if (not (b in csub_m))
                else None
            )
            if (not (dn is None))
            else None
        )
        if (al_truthy(can) and
            (not (lca is None)) and
            (not al_num_eq(lca, b)) and
            (not (lca in csub_m)) and
            al_truthy(xa_air_r1_dom_p(b, lca, idom, nb)) and
            al_truthy(xa_air_r1_no_lh_path_p(lca, b, idom, lh_m, nb)) and
            (not al_truthy(xa_air_r1_blk_pinned_uses_p(blocks, lca, dn)))):
            return xa_air_r1_sbr_scan(blocks, insts, al_wrap((i - 1)), b, lm, um, idom, lh_m, vt, raw_m, nb, taken, map_put(sink_m, lca, cons(ins, sink_m.get(lca))), csub_m, sunk_from, kept, True)
        elif (al_truthy(can) and
            (b in lh_m) and
            al_equal(op, "l.shl") and
            al_truthy((
                lambda us:
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            (
                                                (
                                                    (
                                                        (
                                                            (
                                                                (
                                                                    (
                                                                        (
                                                                            (
                                                                                (
                                                                                    (
                                                                                        (
                                                                                            (
                                                                                                lambda ti:
                                                                                                    al_bool((not al_truthy(xa_air_r1_sbr_user_moves_p(ti, 0, al_len(ti), head(tail(us)), map_put({}, dn, True), lm, vt))))
                                                                                            )(xa_air_blk_insts(al_vec_ref(blocks, head(tail(us)))))
                                                                                            if (not al_truthy(xa_air_r1_blk_pinned_uses_p(blocks, head(tail(us)), dn)))
                                                                                            else None
                                                                                        )
                                                                                        if (not al_truthy(xa_air_r1_blk_pinned_uses_p(blocks, head(us), dn)))
                                                                                        else None
                                                                                    )
                                                                                    if al_truthy(xa_air_r1_no_lh_path_p(head(tail(us)), b, idom, lh_m, nb))
                                                                                    else None
                                                                                )
                                                                                if al_truthy(xa_air_r1_no_lh_path_p(head(us), b, idom, lh_m, nb))
                                                                                else None
                                                                            )
                                                                            if al_truthy(xa_air_r1_dom_p(b, head(tail(us)), idom, nb))
                                                                            else None
                                                                        )
                                                                        if al_truthy(xa_air_r1_dom_p(b, head(us), idom, nb))
                                                                        else None
                                                                    )
                                                                    if (not (head(tail(us)) in csub_m))
                                                                    else None
                                                                )
                                                                if (not (head(us) in csub_m))
                                                                else None
                                                            )
                                                            if (not (head(tail(us)) in sink_m))
                                                            else None
                                                        )
                                                        if (not (head(us) in sink_m))
                                                        else None
                                                    )
                                                    if (not (head(tail(us)) in sunk_from))
                                                    else None
                                                )
                                                if (not (head(us) in sunk_from))
                                                else None
                                            )
                                            if (not al_num_eq(head(tail(us)), b))
                                            else None
                                        )
                                        if (not al_num_eq(head(us), b))
                                        else None
                                    )
                                    if (tail(tail(us)) is None)
                                    else None
                                )
                                if pairp(tail(us))
                                else None
                            )
                            if (not al_eq(us, sym("many")))
                            else None
                        )
                        if pairp(us)
                        else None
                    )
            )(um.get(dn)))):
            us = um.get(dn)
            t0 = head(us)
            t1 = head(tail(us))
            dn2 = xa_air_opt_loop_fresh_blk(("_r1h_" + dn + "_"), "", t1, vt, taken)
            ins2 = xa_air_mk_inst(
                [[dn2, xa_air_v_dst_type(head(ds))]],
                op,
                xa_air_inst_args(ins),
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            )
            sm1 = map_put(sink_m, t0, cons(ins, sink_m.get(t0)))
            sm2 = map_put(sm1, t1, cons(ins2, sm1.get(t1)))
            cs1 = map_put(csub_m, t1, map_put((csub_m.get(t1) if (t1 in csub_m) else {}), dn, [sym("var"), dn2]))
            return xa_air_r1_sbr_scan(blocks, insts, al_wrap((i - 1)), b, lm, um, idom, lh_m, vt, raw_m, nb, map_put(taken, dn2, True), sm2, cs1, sunk_from, kept, True)
        else:
            return xa_air_r1_sbr_scan(blocks, insts, al_wrap((i - 1)), b, lm, um, idom, lh_m, vt, raw_m, nb, taken, sink_m, csub_m, sunk_from, cons(ins, kept), chg)

# local
def xa_air_r1_sbr_blks(blocks: list[Any], rrpo, nb: int, lm, um, idom, lh_m, vt, raw_m, taken, sink_m, csub_m, sunk_from, edits, chg):
    if (rrpo is None):
        return [edits, sink_m, csub_m, chg]
    else:
        b = head(rrpo)
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        r = xa_air_r1_sbr_scan(blocks, insts, al_wrap((al_len(insts) - 1)), b, lm, um, idom, lh_m, vt, raw_m, nb, taken, sink_m, csub_m, sunk_from, None, None)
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
        return xa_air_r1_sbr_blks(blocks, tail(rrpo), nb, lm, um, idom, lh_m, vt, raw_m, nth(1, r), nth(2, r), nth(3, r), (map_put(sunk_from, b, True) if al_truthy(bchg) else sunk_from), ed1, (chg if al_truthy(chg) else bchg))

# local
def xa_air_opt_r1_sink_br_once(fn):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    blkidx = xa_air_fn_blkidx(fn)
    vt = xa_air_fn_valtbl(fn)
    if (nb < 3):
        return fn
    else:
        pri = xa_air_opt_blks_pri(blocks, blkidx)
        rpo = nth(1, pri)
        idom = nth(2, pri)
        if (not al_num_eq(xa_list_len(rpo), nb)):
            return fn
        else:
            lh_m = xa_air_r1_lh_set(blocks, 0, nb, {})
            lm = xa_air_r1_lca_blks(blocks, 0, nb, {}, idom)
            um = xa_air_r1_uses_blks(blocks, 0, nb, {})
            raw_m = xa_air_r3sd_raw_blks(rpo, blocks, vt, {})
            r = xa_air_r1_sbr_blks(blocks, reverse(rpo), nb, lm, um, idom, lh_m, vt, raw_m, {}, {}, {}, {}, {}, None)
            if (not al_truthy(nth(3, r))):
                return fn
            else:
                return xa_air_opt_rebuild_fn(
                    fn,
                    xa_air_r1_sink_apply(blocks, 0, nb, nth(0, r), nth(1, r), nth(2, r), None)
                )

# === R1-F: Exact `l.ult`-guarded `(l.sar (l.add (l.shl x 3) (i 8*K)) 3) -> (l.add x (i K))` for `sw(x)<=61, 1<=K<=16, lim<2^56` ===
# True when `v` is proven in `[0, 2^56)` (directly in `len-m` or saturating `l.select (l.uge ln rhs) (l.sub ln rhs) 0`).
# local
def xa_air_r1_lim56_p(v, len_m, def_m):
    return (
        True
        if (v in len_m)
        else (
            lambda ins:
                (
                    None
                    if ((ins is None) or (not al_equal(str(xa_air_inst_op(ins)), "l.select")))
                    else (
                        lambda as_:
                            (
                                (
                                    (
                                        (
                                            (
                                                (
                                                    lambda ci, si:
                                                        (
                                                            (
                                                                (
                                                                    (
                                                                        (
                                                                            lambda cas, sas:
                                                                                (
                                                                                    al_bool(al_num_eq(xa_list_len(cas), 2)) and
                                                                                    (
                                                                                        al_bool(al_num_eq(xa_list_len(sas), 2)) and
                                                                                        (
                                                                                            al_eq(xa_air_v_op_tag(nth(0, sas)), sym("var")) and
                                                                                            (
                                                                                                al_bool((xa_air_v_op_arg1(nth(0, sas)) in len_m)) and
                                                                                                (al_equal(nth(0, cas), nth(0, sas)) and al_equal(nth(1, cas), nth(1, sas)))
                                                                                            )
                                                                                        )
                                                                                    )
                                                                                )
                                                                        )(xa_air_inst_args(ci), xa_air_inst_args(si))
                                                                        if al_equal(str(xa_air_inst_op(si)), "l.sub")
                                                                        else None
                                                                    )
                                                                    if (not (si is None))
                                                                    else None
                                                                )
                                                                if al_equal(str(xa_air_inst_op(ci)), "l.uge")
                                                                else None
                                                            )
                                                            if (not (ci is None))
                                                            else None
                                                        )
                                                )(def_m.get(xa_air_v_op_arg1(nth(0, as_))), def_m.get(xa_air_v_op_arg1(nth(1, as_))))
                                                if al_equal(xa_air_v_op_arg1(nth(2, as_)), 0)
                                                else None
                                            )
                                            if al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i"))
                                            else None
                                        )
                                        if al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))
                                        else None
                                    )
                                    if al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var"))
                                    else None
                                )
                                if al_num_eq(xa_list_len(as_), 3)
                                else None
                            )
                    )(xa_air_inst_args(ins))
                )
        )(def_m.get(v))
    )

# True when `b` only uses `dn` safely (dominated by `safe-m` or only in `l.ult dn lim56` / wrap-len check + true-arm pass).
# local
def xa_air_r1_ua_blk_ok_p(blocks: list[Any], nb: int, blk: list[Any], b: int, dn, safe_m, len_m, def_m):
    if (b in safe_m):
        return True
    else:
        insts = xa_air_blk_insts(blk)
        n = al_len(insts)
        tm = xa_air_blk_term(blk)
        ok_i = xa_air_r1_ua_insts_ok_p(blocks, nb, b, insts, 0, n, tm, dn, len_m, def_m)
        if (not al_truthy(ok_i)):
            return None
        elif ((tm is None) or
            (not al_truthy(xa_air_sbb_ops_uses_any_p(xa_air_term_args(tm), map_put({}, dn, True))))):
            return True
        else:
            tas = xa_air_term_args(tm)
            return (
                (
                    (
                        (
                            al_bool((not al_truthy(xa_air_sbb_ops_uses_any_p([nth(2, tas)], map_put({}, dn, True)))))
                            if al_truthy((
                                lambda ci:
                                    (
                                        (
                                            (
                                                (
                                                    (
                                                        (
                                                            xa_air_r1_lim56_p(xa_air_v_op_arg1(nth(1, xa_air_inst_args(ci))), len_m, def_m)
                                                            if al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(ci))), sym("var"))
                                                            else None
                                                        )
                                                        if al_equal(xa_air_v_op_arg1(nth(0, xa_air_inst_args(ci))), dn)
                                                        else None
                                                    )
                                                    if al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(ci))), sym("var"))
                                                    else None
                                                )
                                                if al_num_eq(xa_list_len(xa_air_inst_args(ci)), 2)
                                                else None
                                            )
                                            if al_equal(str(xa_air_inst_op(ci)), "l.ult")
                                            else None
                                        )
                                        if (not (ci is None))
                                        else None
                                    )
                            )(def_m.get(xa_air_v_op_arg1(nth(0, tas)))))
                            else None
                        )
                        if al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var"))
                        else None
                    )
                    if al_num_eq(xa_list_len(tas), 3)
                    else None
                )
                if al_equal(str(xa_air_term_op(tm)), "br")
                else None
            )

# local
def xa_air_r1_ua_insts_ok_p(blocks: list[Any], nb: int, b: int, insts: list[Any], i: int, n: int, tm, dn, len_m, def_m):
    if (i >= n):
        return True
    else:
        ins = al_vec_ref(insts, i)
        as_ = xa_air_inst_args(ins)
        if (not al_truthy(xa_air_sbb_ops_uses_any_p(as_, map_put({}, dn, True)))):
            return xa_air_r1_ua_insts_ok_p(blocks, nb, b, insts, al_wrap((i + 1)), n, tm, dn, len_m, def_m)
        else:
            op = str(xa_air_inst_op(ins))
            ds = xa_air_inst_dsts(ins)
            if (al_equal(op, "l.ult") and
                al_num_eq(xa_list_len(as_), 2) and
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                al_equal(xa_air_v_op_arg1(nth(0, as_)), dn) and
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
                al_truthy(xa_air_r1_lim56_p(xa_air_v_op_arg1(nth(1, as_)), len_m, def_m))):
                return xa_air_r1_ua_insts_ok_p(blocks, nb, b, insts, al_wrap((i + 1)), n, tm, dn, len_m, def_m)
            elif (al_num_eq(i, 0) and
                al_num_eq(n, 2) and
                (not (tm is None)) and
                al_equal(str(xa_air_term_op(tm)), "br") and
                al_equal(op, "l.add") and
                pairp(ds) and
                (tail(ds) is None) and
                al_num_eq(xa_list_len(as_), 2) and
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                al_equal(xa_air_v_op_arg1(nth(0, as_)), dn) and
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
                (xa_air_v_op_arg1(nth(1, as_)) in len_m) and
                al_truthy((
                    lambda ad:
                        (
                            lambda ln:
                                (
                                    lambda nx:
                                        (
                                            lambda nds:
                                                (
                                                    lambda nas:
                                                        (
                                                            lambda tas:
                                                                (
                                                                    (
                                                                        (
                                                                            (
                                                                                (
                                                                                    (
                                                                                        (
                                                                                            (
                                                                                                (
                                                                                                    (
                                                                                                        (
                                                                                                            (
                                                                                                                xa_air_sbb_no_escape_p(blocks, 0, nb, map_put({}, b, True), map_put({}, ad, True))
                                                                                                                if (not al_truthy(xa_air_sbb_ops_uses_any_p([nth(2, tas)], map_put({}, ad, True))))
                                                                                                                else None
                                                                                                            )
                                                                                                            if al_equal(xa_air_v_op_arg1(nth(0, tas)), xa_air_v_dst_name(head(nds)))
                                                                                                            else None
                                                                                                        )
                                                                                                        if al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var"))
                                                                                                        else None
                                                                                                    )
                                                                                                    if al_num_eq(xa_list_len(tas), 3)
                                                                                                    else None
                                                                                                )
                                                                                                if al_equal(xa_air_v_op_arg1(nth(1, nas)), ln)
                                                                                                else None
                                                                                            )
                                                                                            if al_eq(xa_air_v_op_tag(nth(1, nas)), sym("var"))
                                                                                            else None
                                                                                        )
                                                                                        if al_equal(xa_air_v_op_arg1(nth(0, nas)), ad)
                                                                                        else None
                                                                                    )
                                                                                    if al_eq(xa_air_v_op_tag(nth(0, nas)), sym("var"))
                                                                                    else None
                                                                                )
                                                                                if al_num_eq(xa_list_len(nas), 2)
                                                                                else None
                                                                            )
                                                                            if (tail(nds) is None)
                                                                            else None
                                                                        )
                                                                        if pairp(nds)
                                                                        else None
                                                                    )
                                                                    if al_equal(str(xa_air_inst_op(nx)), "l.ult")
                                                                    else None
                                                                )
                                                        )(xa_air_term_args(tm))
                                                )(xa_air_inst_args(nx))
                                        )(xa_air_inst_dsts(nx))
                                )(insts[1])
                        )(xa_air_v_op_arg1(nth(1, as_)))
                )(xa_air_v_dst_name(head(ds))))):
                return xa_air_r1_ua_insts_ok_p(blocks, nb, b, insts, al_wrap((i + 1)), n, tm, dn, len_m, def_m)
            else:
                return None

# Mark all blocks strictly dominated by a single-pred true-arm of `(br (l.ult dn lim56) T F)`.
# local
def xa_air_r1_ua_safe_blks(blocks: list[Any], b: int, nb: int, tb: int, idom, sm):
    if (b >= nb):
        return sm
    else:
        return xa_air_r1_ua_safe_blks(blocks, al_wrap((b + 1)), nb, tb, idom, (map_put(sm, b, True) if al_truthy(xa_air_r1_dom_p(tb, b, idom, nb)) else sm))

# local
def xa_air_r1_ua_all_ok_p(blocks: list[Any], b: int, nb: int, dn, safe_m, len_m, def_m):
    if (b >= nb):
        return True
    elif (not al_truthy(xa_air_r1_ua_blk_ok_p(blocks, nb, al_vec_ref(blocks, b), b, dn, safe_m, len_m, def_m))):
        return None
    else:
        return xa_air_r1_ua_all_ok_p(blocks, al_wrap((b + 1)), nb, dn, safe_m, len_m, def_m)

# Scan `b` for `dn = (l.sar (l.add (l.shl x 3) (i 8*K)) 3)` with `sw(x)<=61, 1<=K<=16` ending in `(br (l.ult dn lim56) T F)`.
# local
def xa_air_r1_ua_rw_blk(blocks: list[Any], b: int, nb: int, blkidx, pred_cnt, idom, len_m, def_m, sw_m):
    blk = al_vec_ref(blocks, b)
    insts = xa_air_blk_insts(blk)
    n = al_len(insts)
    tm = xa_air_blk_term(blk)
    if ((n < 2) or (tm is None) or (not al_equal(str(xa_air_term_op(tm)), "br"))):
        return None
    else:
        last = al_vec_ref(insts, al_wrap((n - 1)))
        ld = xa_air_inst_dsts(last)
        la = xa_air_inst_args(last)
        tas = xa_air_term_args(tm)
        ok_t = (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        al_bool(al_num_eq(xa_list_len(tas), 3)) and
                                        (
                                            al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) and
                                            (
                                                al_equal(xa_air_v_op_arg1(nth(0, tas)), xa_air_v_dst_name(head(ld))) and
                                                al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref"))
                                            )
                                        )
                                    )
                                    if al_truthy(xa_air_r1_lim56_p(xa_air_v_op_arg1(nth(1, la)), len_m, def_m))
                                    else None
                                )
                                if al_eq(xa_air_v_op_tag(nth(1, la)), sym("var"))
                                else None
                            )
                            if al_eq(xa_air_v_op_tag(nth(0, la)), sym("var"))
                            else None
                        )
                        if al_num_eq(xa_list_len(la), 2)
                        else None
                    )
                    if (tail(ld) is None)
                    else None
                )
                if pairp(ld)
                else None
            )
            if al_equal(str(xa_air_inst_op(last)), "l.ult")
            else None
        )
        if (not al_truthy(ok_t)):
            return None
        else:
            dn = xa_air_v_op_arg1(nth(0, la))
            si = def_m.get(dn)
            sas = (
                xa_air_inst_args(si)
                if ((not (si is None)) and al_equal(str(xa_air_inst_op(si)), "l.sar"))
                else None
            )
            ai = (
                def_m.get(xa_air_v_op_arg1(nth(0, sas)))
                if (al_num_eq(xa_list_len(sas), 2) and
                    al_eq(xa_air_v_op_tag(nth(0, sas)), sym("var")) and
                    al_eq(xa_air_v_op_tag(nth(1, sas)), sym("imm-i")) and
                    al_equal(xa_air_v_op_arg1(nth(1, sas)), 3))
                else None
            )
            aas = (
                xa_air_inst_args(ai)
                if ((not (ai is None)) and al_equal(str(xa_air_inst_op(ai)), "l.add"))
                else None
            )
            k8 = (
                xa_air_v_op_arg1(nth(1, aas))
                if (al_num_eq(xa_list_len(aas), 2) and
                    al_eq(xa_air_v_op_tag(nth(0, aas)), sym("var")) and
                    al_eq(xa_air_v_op_tag(nth(1, aas)), sym("imm-i")) and
                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, aas)))))
                else -1
            )
            x = (
                xa_air_r1_shl3_var(nth(0, aas), def_m, sw_m)
                if ((k8 >= 8) and (k8 <= 128) and al_num_eq((k8 & 7), 0))
                else None
            )
            if (x is None):
                return None
            else:
                tid = blkidx.get(xa_air_v_op_arg1(nth(1, tas)))
                sm = (
                    xa_air_r1_ua_safe_blks(blocks, 0, nb, tid, idom, {})
                    if ((not (tid is None)) and al_equal(pred_cnt.get(tid), 1))
                    else {}
                )
                if (not al_truthy(xa_air_r1_ua_all_ok_p(blocks, 0, nb, dn, sm, len_m, def_m))):
                    return None
                else:
                    nins = xa_air_mk_inst(
                        xa_air_inst_dsts(si),
                        "l.add",
                        [[sym("var"), x], [sym("imm-i"), (k8 >> 3)]],
                        xa_air_inst_facts(si),
                        xa_air_inst_src(si),
                        xa_air_inst_attrs(si)
                    )
                    ni = xa_air_r1_ua_rep_insts(insts, 0, n, dn, nins, None, None)
                    if (not al_truthy(tail(ni))):
                        return None
                    else:
                        return xa_air_mk_blk(b, xa_air_blk_name(blk), xa_air_blk_params(blk), head(ni), tm, xa_air_blk_attrs(blk))

# local
def xa_air_r1_ua_rep_insts(insts: list[Any], i: int, n: int, dn, nins, acc, hitp):
    if (i >= n):
        return cons(xa_air_list_to_vec(reverse(acc)), hitp)
    else:
        ins = al_vec_ref(insts, i)
        ds = xa_air_inst_dsts(ins)
        hit = (pairp(ds) and (al_bool((tail(ds) is None)) and al_equal(xa_air_v_dst_name(head(ds)), dn)))
        return xa_air_r1_ua_rep_insts(insts, al_wrap((i + 1)), n, dn, nins, cons((nins if al_truthy(hit) else ins), acc), (hitp if al_truthy(hitp) else hit))

# local
def xa_air_r1_ua_scan(blocks: list[Any], b: int, nb: int, blkidx, pred_cnt, idom, len_m, def_m, sw_m, edits, chg):
    if (b >= nb):
        return cons(edits, chg)
    else:
        nb1 = xa_air_r1_ua_rw_blk(blocks, b, nb, blkidx, pred_cnt, idom, len_m, def_m, sw_m)
        if (nb1 is None):
            return xa_air_r1_ua_scan(blocks, al_wrap((b + 1)), nb, blkidx, pred_cnt, idom, len_m, def_m, sw_m, edits, chg)
        else:
            return xa_air_r1_ua_scan(blocks, al_wrap((b + 1)), nb, blkidx, pred_cnt, idom, len_m, def_m, sw_m, map_put(edits, b, nb1), True)

# Public entry R1-F: Exact `l.ult`-guarded `(l.sar (l.add (l.shl x 3) (i 8*K)) 3) -> (l.add x (i K))`.
def xa_air_opt_r1_ult_add_fn(fn):
    if (not al_truthy(xa_air_opt_loop_enabled_p(fn))):
        return fn
    else:
        blocks = xa_air_fn_blocks(fn)
        nb = al_len(blocks)
        blkidx = xa_air_fn_blkidx(fn)
        vt = xa_air_fn_valtbl(fn)
        len_m = xa_air_bp_objlen_def_blk(blocks, 0, nb, vt, {})
        if ((nb < 2) or al_num_eq(al_len(len_m), 0)):
            return fn
        else:
            pri = xa_air_opt_blks_pri(blocks, blkidx)
            idom = nth(2, pri)
            def_m = xa_air_r1_defm_blks(blocks, 0, nb, {})
            in_m = xa_air_r1_collect_in(blocks, 0, nb, blkidx, {})
            p1 = xa_air_r1_prop_blks(blocks, 0, nb, {}, {}, vt)
            sw1 = xa_air_r1_prop_bparams(blocks, 0, nb, in_m, head(p1))
            p2 = xa_air_r1_prop_blks(blocks, 0, nb, sw1, tail(p1), vt)
            sw2 = xa_air_r1_prop_bparams(blocks, 0, nb, in_m, head(p2))
            pred_cnt = xa_air_opt_l_dp_pred_counts(blocks, 0, nb, blkidx, {})
            r = xa_air_r1_ua_scan(blocks, 0, nb, blkidx, pred_cnt, idom, len_m, def_m, sw2, {}, None)
            if (not al_truthy(tail(r))):
                return fn
            else:
                return xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn, xa_air_opt_h_merge_blks(blocks, 0, nb, head(r), None)))

# Public entry R1-E: Sink pure non-val-arg instructions to lowest-common-dominator across non-loop branches (2 rounds).
def xa_air_opt_r1_sink_br_fn(fn):
    if (not al_truthy(xa_air_opt_loop_enabled_p(fn))):
        return fn
    else:
        f1 = xa_air_opt_r1_sink_br_once(fn)
        if al_eq(f1, fn):
            return fn
        else:
            return xa_air_opt_r1_sink_br_once(f1)

# === R1-G: Multi-use untagged-mirror rewrite (`xa-air-opt-r1-untag-use-fn`, rewrites dominated `l.and/xor v 8*M` to `s=sar v 3`) ===
# local
def xa_air_r1_ut_ok_insts(insts: list[Any], i: int, n: int, v, s, b: int, db: int, idom, nb: int):
    if (i >= n):
        return True
    else:
        ins = al_vec_ref(insts, i)
        as_ = xa_air_inst_args(ins)
        if (not al_truthy(xa_air_sbb_ops_uses_any_p(as_, map_put({}, v, True)))):
            return xa_air_r1_ut_ok_insts(insts, al_wrap((i + 1)), n, v, s, b, db, idom, nb)
        else:
            ds = xa_air_inst_dsts(ins)
            op = str(xa_air_inst_op(ins))
            if (pairp(ds) and (tail(ds) is None) and al_equal(xa_air_v_dst_name(head(ds)), s)):
                return xa_air_r1_ut_ok_insts(insts, al_wrap((i + 1)), n, v, s, b, db, idom, nb)
            elif (al_equal(op, "l.sar") and
                pairp(ds) and
                (tail(ds) is None) and
                al_num_eq(xa_list_len(as_), 2) and
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                al_equal(xa_air_v_op_arg1(nth(0, as_)), v) and
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
                al_equal(xa_air_v_op_arg1(nth(1, as_)), 3) and
                (not al_num_eq(b, db)) and
                al_truthy(xa_air_r1_dom_p(db, b, idom, nb))):
                return xa_air_r1_ut_ok_insts(insts, al_wrap((i + 1)), n, v, s, b, db, idom, nb)
            elif ((al_equal(op, "l.and") or al_equal(op, "l.xor")) and
                pairp(ds) and
                (tail(ds) is None) and
                al_num_eq(xa_list_len(as_), 2) and
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                al_equal(xa_air_v_op_arg1(nth(0, as_)), v) and
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))) and
                al_num_eq((xa_air_v_op_arg1(nth(1, as_)) & 7), 0) and
                (not al_num_eq(b, db)) and
                al_truthy(xa_air_r1_dom_p(db, b, idom, nb))):
                return xa_air_r1_ut_ok_insts(insts, al_wrap((i + 1)), n, v, s, b, db, idom, nb)
            else:
                return None

# local
def xa_air_r1_ut_all_ok_p(blocks: list[Any], b: int, nb: int, v, s, db: int, idom):
    if (b >= nb):
        return True
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        tm = xa_air_blk_term(blk)
        if (((not (tm is None)) and
                al_truthy(xa_air_sbb_ops_uses_any_p(xa_air_term_args(tm), map_put({}, v, True)))) or
            (not al_truthy(xa_air_r1_ut_ok_insts(insts, 0, al_len(insts), v, s, b, db, idom, nb)))):
            return None
        else:
            return xa_air_r1_ut_all_ok_p(blocks, al_wrap((b + 1)), nb, v, s, db, idom)

# Find first multi-use `(v, s, db)` where `v` is `l.add`/`l.sub` with `m8(v)`, `sw(v) <= 62`, `s = (l.sar v 3)` in `db`.
# local
def xa_air_r1_ut_find_insts(insts: list[Any], i: int, n: int, b: int, blocks, nb: int, def_m, sw_m, m8_m, ucnt, idom):
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(insts, i)
        ds = xa_air_inst_dsts(ins)
        as_ = xa_air_inst_args(ins)
        if (not (al_equal(str(xa_air_inst_op(ins)), "l.sar") and
            pairp(ds) and
            (tail(ds) is None) and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(1, as_)), 3))):
            return xa_air_r1_ut_find_insts(insts, al_wrap((i + 1)), n, b, blocks, nb, def_m, sw_m, m8_m, ucnt, idom)
        else:
            v = xa_air_v_op_arg1(nth(0, as_))
            s = xa_air_v_dst_name(head(ds))
            vi = def_m.get(v)
            vop = ("" if (vi is None) else str(xa_air_inst_op(vi)))
            sw = sw_m.get(v)
            if ((al_equal(vop, "l.add") or al_equal(vop, "l.sub")) and
                (v in m8_m) and
                (not (sw is None)) and
                (sw <= 62) and
                al_equal(ucnt.get(v), 2) and
                al_truthy(xa_air_r1_ut_all_ok_p(blocks, 0, nb, v, s, b, idom))):
                return [v, s, b]
            else:
                return xa_air_r1_ut_find_insts(insts, al_wrap((i + 1)), n, b, blocks, nb, def_m, sw_m, m8_m, ucnt, idom)

# local
def xa_air_r1_ut_find_blks(blocks: list[Any], b: int, nb: int, def_m, sw_m, m8_m, ucnt, idom):
    if (b >= nb):
        return None
    else:
        insts = xa_air_blk_insts(al_vec_ref(blocks, b))
        hit = xa_air_r1_ut_find_insts(insts, 0, al_len(insts), b, blocks, nb, def_m, sw_m, m8_m, ucnt, idom)
        if (not (hit is None)):
            return hit
        else:
            return xa_air_r1_ut_find_blks(blocks, al_wrap((b + 1)), nb, def_m, sw_m, m8_m, ucnt, idom)

# local
def xa_air_r1_ut_rw_insts(insts: list[Any], i: int, n: int, b: int, db: int, v, s, vt, taken, sub_m, acc):
    if (i >= n):
        return [xa_air_list_to_vec(reverse(acc)), taken, sub_m]
    else:
        ins = al_vec_ref(insts, i)
        ds = xa_air_inst_dsts(ins)
        as_ = xa_air_inst_args(ins)
        op = str(xa_air_inst_op(ins))
        if ((not al_num_eq(b, db)) and
            al_equal(op, "l.sar") and
            pairp(ds) and
            (tail(ds) is None) and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(0, as_)), v) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(1, as_)), 3)):
            return xa_air_r1_ut_rw_insts(insts, al_wrap((i + 1)), n, b, db, v, s, vt, taken, map_put(sub_m, xa_air_v_dst_name(head(ds)), [sym("var"), s]), acc)
        elif ((not al_num_eq(b, db)) and
            (al_equal(op, "l.and") or al_equal(op, "l.xor")) and
            pairp(ds) and
            (tail(ds) is None) and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(0, as_)), v) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))) and
            al_num_eq((xa_air_v_op_arg1(nth(1, as_)) & 7), 0)):
            tn = xa_air_opt_loop_fresh_blk(("_r1ut_" + number_to_string(b) + "_"), "", i, vt, taken)
            i0 = xa_air_mk_inst(
                [[tn, "i64"]],
                op,
                [[sym("var"), s], [sym("imm-i"), (xa_air_v_op_arg1(nth(1, as_)) >> 3)]],
                None,
                None,
                None
            )
            i1 = xa_air_mk_inst(
                ds,
                "l.shl",
                [[sym("var"), tn], [sym("imm-i"), 3]],
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            )
            return xa_air_r1_ut_rw_insts(insts, al_wrap((i + 1)), n, b, db, v, s, vt, map_put(taken, tn, True), sub_m, cons(i1, cons(i0, acc)))
        else:
            return xa_air_r1_ut_rw_insts(insts, al_wrap((i + 1)), n, b, db, v, s, vt, taken, sub_m, cons(ins, acc))

# local
def xa_air_r1_ut_rw_blks(blocks: list[Any], b: int, nb: int, db: int, v, s, vt, taken, sub_m, acc):
    if (b >= nb):
        return cons(xa_air_list_to_vec(reverse(acc)), sub_m)
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        r = xa_air_r1_ut_rw_insts(insts, 0, al_len(insts), b, db, v, s, vt, taken, sub_m, None)
        nblk = xa_air_mk_blk(
            b,
            xa_air_blk_name(blk),
            xa_air_blk_params(blk),
            nth(0, r),
            xa_air_blk_term(blk),
            xa_air_blk_attrs(blk)
        )
        return xa_air_r1_ut_rw_blks(blocks, al_wrap((b + 1)), nb, db, v, s, vt, nth(1, r), nth(2, r), cons(nblk, acc))

# local
def xa_air_r1_ut_loop(fn, rounds: int):
    if (rounds <= 0):
        return fn
    else:
        blocks = xa_air_fn_blocks(fn)
        nb = al_len(blocks)
        blkidx = xa_air_fn_blkidx(fn)
        vt = xa_air_fn_valtbl(fn)
        if (nb < 3):
            return fn
        else:
            pri = xa_air_opt_blks_pri(blocks, blkidx)
            idom = nth(2, pri)
            sc = xa_air_r1_scan_blks(blocks, 0, nb, {}, {}, {}, {})
            in_m = xa_air_r1_collect_in(blocks, 0, nb, blkidx, {})
            p1 = xa_air_r1_prop_blks(blocks, 0, nb, {}, {}, vt)
            sw1 = xa_air_r1_prop_bparams(blocks, 0, nb, in_m, head(p1))
            p2 = xa_air_r1_prop_blks(blocks, 0, nb, sw1, tail(p1), vt)
            sw2 = xa_air_r1_prop_bparams(blocks, 0, nb, in_m, head(p2))
            ur = xa_air_r1_ucnt_blks(blocks, 0, nb, {}, {})
            hit = xa_air_r1_ut_find_blks(blocks, 0, nb, nth(0, sc), sw2, tail(p2), head(ur), idom)
            if (hit is None):
                return fn
            else:
                r = xa_air_r1_ut_rw_blks(blocks, 0, nb, nth(2, hit), nth(0, hit), nth(1, hit), vt, {}, {}, None)
                blks1 = head(r)
                sm = tail(r)
                blks2 = (blks1 if al_num_eq(al_len(sm), 0) else xa_air_opt_apply_subst_blks(blks1, 0, nb, sm, None))
                return xa_air_r1_ut_loop(xa_air_opt_rebuild_fn(fn, blks2), al_wrap((rounds - 1)))

# Public entry R1-G: Rewrite dominated `l.and`/`l.xor` uses of a multiple-of-8 `v` to use `s = (l.sar v 3)`.
def xa_air_opt_r1_untag_use_fn(fn):
    if (not al_truthy(xa_air_opt_loop_enabled_p(fn))):
        return fn
    else:
        return xa_air_r1_ut_loop(fn, 4)

# === R1-H: Speculative 2-load window fusion (`xa-air-opt-r1-load2-win-fn`, fuses B1->B2->B3 checks into `x <u max(len-K, 0)`) ===
# Match `(ld = l.loadx ty m p S D; ex = l.sext/l.zext i64 ld)` at indices `off, off+1` of `insts`.
# local
def xa_air_r1_l2_match_ld2_at(insts: list[Any], off: int, pnm):
    if (al_len(insts) < al_wrap((off + 2))):
        return None
    else:
        i0 = al_vec_ref(insts, off)
        i1 = al_vec_ref(insts, al_wrap((off + 1)))
        d0 = xa_air_inst_dsts(i0)
        d1 = xa_air_inst_dsts(i1)
        a0 = xa_air_inst_args(i0)
        a1 = xa_air_inst_args(i1)
        op1 = str(xa_air_inst_op(i1))
        if (al_equal(str(xa_air_inst_op(i0)), "l.loadx") and
            pairp(d0) and
            (tail(d0) is None) and
            al_num_eq(xa_list_len(a0), 5) and
            al_eq(xa_air_v_op_tag(nth(1, a0)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(2, a0)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(2, a0)), pnm) and
            al_eq(xa_air_v_op_tag(nth(3, a0)), sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(3, a0)))) and
            al_eq(xa_air_v_op_tag(nth(4, a0)), sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(4, a0)))) and
            (al_equal(op1, "l.sext") or al_equal(op1, "l.zext")) and
            pairp(d1) and
            (tail(d1) is None) and
            al_num_eq(xa_list_len(a1), 2) and
            al_equal(str(xa_air_v_dst_type(head(d1))), "i64") and
            al_eq(xa_air_v_op_tag(nth(1, a1)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(1, a1)), xa_air_v_dst_name(head(d0)))):
            return [
                nth(0, a0),
                xa_air_v_op_arg1(nth(1, a0)),
                xa_air_v_op_arg1(nth(3, a0)),
                xa_air_v_op_arg1(nth(4, a0)),
                xa_air_v_dst_name(head(d0)),
                xa_air_v_dst_type(head(d0)),
                op1,
                nth(0, a1),
                xa_air_v_dst_name(head(d1)),
                off
            ]
        else:
            return None

# local
def xa_air_r1_l2_match_ld2(insts: list[Any], pnm):
    return xa_air_r1_l2_match_ld2_at(insts, 0, pnm)

# Match `loadx; ext` in `B3` at index `0` or after 1 pure non-`pnm` prefix inst (e.g., sunk `l.shl` at index 0).
# local
def xa_air_r1_l2_match_b3(insts: list[Any], pnm):
    m0 = xa_air_r1_l2_match_ld2_at(insts, 0, pnm)
    if (not (m0 is None)):
        return m0
    elif ((al_len(insts) >= 3) and
        al_truthy(xa_air_r1_pure_sink_op_p(str(xa_air_inst_op(insts[0])))) and
        (not al_truthy(xa_air_sbb_ops_uses_any_p(xa_air_inst_args(insts[0]), map_put({}, pnm, True))))):
        return xa_air_r1_l2_match_ld2_at(insts, 1, pnm)
    else:
        return None

# Match `B2`: 1 param `(p1 i64)`, 4 insts (`loadx; ext; x2=add x K; c2=ult x2 ln`), `br c2 (B3 x2) F2`.
# local
def xa_air_r1_l2_match_b2(blk, x, ln):
    ps = xa_air_blk_params(blk)
    insts = xa_air_blk_insts(blk)
    tm = xa_air_blk_term(blk)
    if ((not al_num_eq(xa_list_len(ps), 1)) or
        (not al_equal(str(xa_air_v_dst_type(head(ps))), "i64")) or
        (not al_num_eq(al_len(insts), 4)) or
        (tm is None) or
        (not al_equal(str(xa_air_term_op(tm)), "br"))):
        return None
    else:
        p1 = xa_air_v_dst_name(head(ps))
        ml = xa_air_r1_l2_match_ld2(insts, p1)
        i2 = insts[2]
        i3 = insts[3]
        d2 = xa_air_inst_dsts(i2)
        d3 = xa_air_inst_dsts(i3)
        a2 = xa_air_inst_args(i2)
        a3 = xa_air_inst_args(i3)
        tas = xa_air_term_args(tm)
        if ((not (ml is None)) and
            al_equal(str(xa_air_inst_op(i2)), "l.add") and
            pairp(d2) and
            (tail(d2) is None) and
            al_num_eq(xa_list_len(a2), 2) and
            al_eq(xa_air_v_op_tag(nth(0, a2)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(0, a2)), x) and
            al_eq(xa_air_v_op_tag(nth(1, a2)), sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, a2)))) and
            (xa_air_v_op_arg1(nth(1, a2)) >= 1) and
            (xa_air_v_op_arg1(nth(1, a2)) <= 8) and
            al_equal(str(xa_air_inst_op(i3)), "l.ult") and
            pairp(d3) and
            (tail(d3) is None) and
            al_num_eq(xa_list_len(a3), 2) and
            al_eq(xa_air_v_op_tag(nth(0, a3)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(0, a3)), xa_air_v_dst_name(head(d2))) and
            al_eq(xa_air_v_op_tag(nth(1, a3)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(1, a3)), ln) and
            al_num_eq(xa_list_len(tas), 3) and
            al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(0, tas)), xa_air_v_dst_name(head(d3))) and
            al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) and
            al_num_eq(xa_list_len(xa_air_v_op_arg2(nth(1, tas))), 1) and
            al_eq(xa_air_v_op_tag(head(xa_air_v_op_arg2(nth(1, tas)))), sym("var")) and
            al_equal(xa_air_v_op_arg1(head(xa_air_v_op_arg2(nth(1, tas)))), xa_air_v_dst_name(head(d2))) and
            al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref"))):
            return [
                p1,
                ml,
                xa_air_v_op_arg1(nth(1, a2)),
                xa_air_v_dst_name(head(d2)),
                xa_air_v_dst_name(head(d3)),
                xa_air_v_op_arg1(nth(1, tas)),
                nth(2, tas)
            ]
        else:
            return None

# Slice vector `v` from index `i` to `n`.
# local
def xa_air_r1_vec_slice(v: list[Any], i: int, n: int, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        return xa_air_r1_vec_slice(v, al_wrap((i + 1)), n, cons(al_vec_ref(v, i), acc))

# Map every SSA var (block params + inst dsts) to its defining block id.
# local
def xa_air_r1_vdb_ps(ps, b: int, m):
    if (ps is None):
        return m
    else:
        return xa_air_r1_vdb_ps(tail(ps), b, map_put(m, xa_air_v_dst_name(head(ps)), b))

# local
def xa_air_r1_vdb_insts(insts: list[Any], i: int, n: int, b: int, m):
    if (i >= n):
        return m
    else:
        ds = xa_air_inst_dsts(al_vec_ref(insts, i))
        return xa_air_r1_vdb_insts(insts, al_wrap((i + 1)), n, b, (map_put(m, xa_air_v_dst_name(head(ds)), b) if (pairp(ds) and (tail(ds) is None)) else m))

# local
def xa_air_r1_vdb_blks(blocks: list[Any], b: int, nb: int, m):
    if (b >= nb):
        return m
    else:
        blk = al_vec_ref(blocks, b)
        m1 = xa_air_r1_vdb_ps(xa_air_blk_params(blk), b, m)
        insts = xa_air_blk_insts(blk)
        return xa_air_r1_vdb_blks(blocks, al_wrap((b + 1)), nb, xa_air_r1_vdb_insts(insts, 0, al_len(insts), b, m1))

# True when no predecessor in `ps` lies inside `dom-m` (rejects backedges from `b3`'s dominated subtree into `b2`/`b3`).
# local
def xa_air_r1_l2_no_back_p(ps, dom_m):
    if (ps is None):
        return True
    elif (head(ps) in dom_m):
        return None
    else:
        return xa_air_r1_l2_no_back_p(tail(ps), dom_m)

# True when block `blk` is neither a loop header, exception handler, nor abnormal instruction-edge target.
# local
def xa_air_r1_l2_plain_blk_p(blk, inst_tgts):
    return (
        al_bool((not (blk is None))) and
        (
            al_bool((not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "loop-header")))) and
            (
                al_bool((not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")))) and
                al_bool((not (str(xa_air_blk_name(blk)) in inst_tgts)))
            )
        )
    )

# Find one `B1 -> B2 -> B3` 2-load window candidate (dominance, non-loop/non-reentered B2/B3, and B3-dominated ex1/ex2 uses).
# local
def xa_air_r1_l2_find(blocks: list[Any], b: int, nb: int, blkidx, idom, preds_m, inst_tgts, len_m, vdb):
    if (b >= nb):
        return None
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        n = al_len(insts)
        tm = xa_air_blk_term(blk)
        if ((n < 1) or
            (tm is None) or
            (not al_equal(str(xa_air_term_op(tm)), "br")) or
            al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "cold"))):
            return xa_air_r1_l2_find(blocks, al_wrap((b + 1)), nb, blkidx, idom, preds_m, inst_tgts, len_m, vdb)
        else:
            last = al_vec_ref(insts, al_wrap((n - 1)))
            ld = xa_air_inst_dsts(last)
            la = xa_air_inst_args(last)
            tas = xa_air_term_args(tm)
            ok1 = (
                al_equal(str(xa_air_inst_op(last)), "l.ult") and
                (
                    pairp(ld) and
                    (
                        al_bool((tail(ld) is None)) and
                        (
                            al_bool(al_num_eq(xa_list_len(la), 2)) and
                            (
                                al_eq(xa_air_v_op_tag(nth(0, la)), sym("var")) and
                                (
                                    al_eq(xa_air_v_op_tag(nth(1, la)), sym("var")) and
                                    (
                                        al_bool((xa_air_v_op_arg1(nth(1, la)) in len_m)) and
                                        (
                                            al_bool(al_num_eq(xa_list_len(tas), 3)) and
                                            (
                                                al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) and
                                                (
                                                    al_equal(xa_air_v_op_arg1(nth(0, tas)), xa_air_v_dst_name(head(ld))) and
                                                    (
                                                        al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) and
                                                        (
                                                            al_bool(al_num_eq(xa_list_len(xa_air_v_op_arg2(nth(1, tas))), 1)) and
                                                            (
                                                                al_eq(xa_air_v_op_tag(head(xa_air_v_op_arg2(nth(1, tas)))), sym("var")) and
                                                                (
                                                                    al_equal(xa_air_v_op_arg1(head(xa_air_v_op_arg2(nth(1, tas)))), xa_air_v_op_arg1(nth(0, la))) and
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
                        )
                    )
                )
            )
            x = (xa_air_v_op_arg1(nth(0, la)) if al_truthy(ok1) else None)
            ln = (xa_air_v_op_arg1(nth(1, la)) if al_truthy(ok1) else None)
            b2id = (blkidx.get(xa_air_v_op_arg1(nth(1, tas))) if al_truthy(ok1) else None)
            b2 = (
                al_vec_ref(blocks, b2id)
                if ((not (b2id is None)) and
                    (not al_num_eq(b2id, b)) and
                    al_truthy(xa_air_r1_dom_p(b, b2id, idom, nb)))
                else None
            )
            m2 = (
                xa_air_r1_l2_match_b2(b2, x, ln)
                if al_truthy(xa_air_r1_l2_plain_blk_p(b2, inst_tgts))
                else None
            )
            b3id = (None if (m2 is None) else blkidx.get(nth(5, m2)))
            b3 = (
                al_vec_ref(blocks, b3id)
                if ((not (b3id is None)) and
                    (not al_num_eq(b3id, b)) and
                    (not al_num_eq(b3id, b2id)) and
                    al_truthy(xa_air_r1_dom_p(b2id, b3id, idom, nb)))
                else None
            )
            b3ps = (xa_air_blk_params(b3) if al_truthy(xa_air_r1_l2_plain_blk_p(b3, inst_tgts)) else None)
            m3 = (
                xa_air_r1_l2_match_b3(xa_air_blk_insts(b3), xa_air_v_dst_name(head(b3ps)))
                if (al_num_eq(xa_list_len(b3ps), 1) and
                    al_equal(str(xa_air_v_dst_type(head(b3ps))), "i64") and
                    (al_len(xa_air_blk_insts(b3)) >= 2))
                else None
            )
            if (m3 is None):
                return xa_air_r1_l2_find(blocks, al_wrap((b + 1)), nb, blkidx, idom, preds_m, inst_tgts, len_m, vdb)
            else:
                ml1 = nth(1, m2)
                k = nth(2, m2)
                s1 = nth(2, ml1)
                d1 = nth(3, ml1)
                d2 = al_wrap((d1 + al_wrap((s1 * k))))
                p2nm = xa_air_v_dst_name(head(b3ps))
                o3 = nth(9, m3)
                f2id = blkidx.get(xa_air_v_op_arg1(nth(6, m2)))
                ex1 = nth(8, ml1)
                ex2 = nth(8, m3)
                mdb = vdb.get(nth(1, ml1))
                b3dom = xa_air_r1_dom_set(blocks, 0, nb, b3id, idom, {})
                b3tail = xa_air_r1_vec_slice(xa_air_blk_insts(b3), al_wrap((o3 + 2)), al_len(xa_air_blk_insts(b3)), None)
                b2f2 = (map_put({}, b2id, True) if (f2id is None) else map_put(map_put({}, b2id, True), f2id, True))
                no_esc = (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            (
                                                (
                                                    (
                                                        (
                                                            (
                                                                (
                                                                    (
                                                                        (
                                                                            (
                                                                                (
                                                                                    (
                                                                                        al_bool((not al_truthy(xa_air_sbb_insts_uses_any_p(
                                                                                            b3tail,
                                                                                            0,
                                                                                            al_len(b3tail),
                                                                                            map_put(map_put({}, p2nm, True), nth(4, m3), True)
                                                                                        )))) and
                                                                                        (
                                                                                            al_bool((xa_air_blk_term(b3) is None)) or
                                                                                            al_bool((not al_truthy(xa_air_sbb_ops_uses_any_p(
                                                                                                xa_air_term_args(xa_air_blk_term(b3)),
                                                                                                map_put(map_put({}, p2nm, True), nth(4, m3), True)
                                                                                            ))))
                                                                                        )
                                                                                    )
                                                                                    if al_truthy(xa_air_sbb_no_escape_p(blocks, 0, nb, b3dom, map_put(map_put({}, ex1, True), ex2, True)))
                                                                                    else None
                                                                                )
                                                                                if al_truthy(xa_air_sbb_no_escape_p(
                                                                                    blocks,
                                                                                    0,
                                                                                    nb,
                                                                                    map_put({}, b3id, True),
                                                                                    map_put(map_put({}, p2nm, True), nth(4, m3), True)
                                                                                ))
                                                                                else None
                                                                            )
                                                                            if al_truthy(xa_air_sbb_no_escape_p(blocks, 0, nb, b2f2, map_put({}, nth(3, m2), True)))
                                                                            else None
                                                                        )
                                                                        if al_truthy(xa_air_sbb_no_escape_p(
                                                                            blocks,
                                                                            0,
                                                                            nb,
                                                                            map_put({}, b2id, True),
                                                                            map_put(map_put(map_put({}, nth(0, m2), True), nth(4, ml1), True), nth(4, m2), True)
                                                                        ))
                                                                        else None
                                                                    )
                                                                    if al_truthy(xa_air_sbb_no_escape_p(
                                                                        blocks,
                                                                        0,
                                                                        nb,
                                                                        map_put({}, b, True),
                                                                        map_put({}, xa_air_v_dst_name(head(ld)), True)
                                                                    ))
                                                                    else None
                                                                )
                                                                if (not al_truthy(xa_air_sbb_bref_uses_any_p(xa_air_v_op_arg2(nth(6, m2)), map_put({}, ex1, True))))
                                                                else None
                                                            )
                                                            if (not al_truthy(xa_air_sbb_bref_uses_any_p(
                                                                xa_air_v_op_arg2(nth(2, tas)),
                                                                map_put({}, xa_air_v_dst_name(head(ld)), True)
                                                            )))
                                                            else None
                                                        )
                                                        if (d2 <= 255)
                                                        else None
                                                    )
                                                    if (d1 >= 0)
                                                    else None
                                                )
                                                if (al_num_eq(s1, 1) or al_num_eq(s1, 2) or al_num_eq(s1, 4) or al_num_eq(s1, 8))
                                                else None
                                            )
                                            if al_truthy(xa_air_r1_l2_no_back_p(preds_m.get(b3id), b3dom))
                                            else None
                                        )
                                        if al_truthy(xa_air_r1_l2_no_back_p(preds_m.get(b2id), b3dom))
                                        else None
                                    )
                                    if al_truthy(xa_air_r1_dom_p(mdb, b, idom, nb))
                                    else None
                                )
                                if (not (mdb is None))
                                else None
                            )
                            if al_num_eq(d1, nth(3, m3))
                            else None
                        )
                        if al_num_eq(s1, nth(2, m3))
                        else None
                    )
                    if al_equal(nth(1, ml1), nth(1, m3))
                    else None
                )
                if al_truthy(no_esc):
                    return [b, b2id, b3id, x, ln, m2, m3, b3dom]
                else:
                    return xa_air_r1_l2_find(blocks, al_wrap((b + 1)), nb, blkidx, idom, preds_m, inst_tgts, len_m, vdb)

# Apply one 2-load window fusion `(b1 b2 b3 x ln m2 m3)`.
# local
def xa_air_r1_l2_apply(fn, blocks: list[Any], nb: int, blkidx, vt, len_m, hit):
    b1id = nth(0, hit)
    b2id = nth(1, hit)
    b3id = nth(2, hit)
    x = nth(3, hit)
    ln = nth(4, hit)
    m2 = nth(5, hit)
    m3 = nth(6, hit)
    ml1 = nth(1, m2)
    k = nth(2, m2)
    s1 = nth(2, ml1)
    d1 = nth(3, ml1)
    d2 = al_wrap((d1 + al_wrap((s1 * k))))
    mvar = nth(1, ml1)
    ex1 = nth(8, ml1)
    ex2 = nth(8, m3)
    b1 = al_vec_ref(blocks, b1id)
    b3 = al_vec_ref(blocks, b3id)
    i1 = xa_air_blk_insts(b1)
    n1 = al_len(i1)
    tm1 = xa_air_blk_term(b1)
    tas1 = xa_air_term_args(tm1)
    i3 = xa_air_blk_insts(b3)
    n3 = al_len(i3)
    ge_nm = xa_air_opt_loop_fresh_blk(("_r12g_" + ln + "_"), "", k, vt, {})
    dm_nm = xa_air_opt_loop_fresh_blk(("_r12d_" + ln + "_"), "", k, vt, map_put({}, ge_nm, True))
    lm_nm = xa_air_opt_loop_fresh_blk(
        ("_r12l_" + ln + "_"),
        "",
        k,
        vt,
        map_put(map_put({}, ge_nm, True), dm_nm, True)
    )
    tk0 = map_put(map_put(map_put({}, ge_nm, True), dm_nm, True), lm_nm, True)
    cf_nm = xa_air_opt_loop_fresh_blk(("_r12f_" + number_to_string(b1id) + "_"), "", k, vt, tk0)
    cs_nm = xa_air_opt_loop_fresh_blk(
        ("_r12s_" + number_to_string(b1id) + "_"),
        "",
        k,
        vt,
        map_put(tk0, cf_nm, True)
    )
    fld1 = xa_air_opt_loop_fresh_blk(
        ("_r12a_" + number_to_string(b1id) + "_"),
        "",
        k,
        vt,
        map_put(map_put(tk0, cf_nm, True), cs_nm, True)
    )
    fex1 = xa_air_opt_loop_fresh_blk(
        ("_r12b_" + number_to_string(b1id) + "_"),
        "",
        k,
        vt,
        map_put(map_put(map_put(tk0, cf_nm, True), cs_nm, True), fld1, True)
    )
    fld2 = xa_air_opt_loop_fresh_blk(
        ("_r12c_" + number_to_string(b1id) + "_"),
        "",
        k,
        vt,
        map_put(map_put(map_put(map_put(tk0, cf_nm, True), cs_nm, True), fld1, True), fex1, True)
    )
    fex2 = xa_air_opt_loop_fresh_blk(
        ("_r12e_" + number_to_string(b1id) + "_"),
        "",
        k,
        vt,
        map_put(map_put(map_put(map_put(map_put(tk0, cf_nm, True), cs_nm, True), fld1, True), fex1, True), fld2, True)
    )
    p1j = xa_air_opt_loop_fresh_blk(
        ("_r12p1_" + number_to_string(b3id) + "_"),
        "",
        k,
        vt,
        map_put(map_put(map_put(map_put(map_put(map_put(tk0, cf_nm, True), cs_nm, True), fld1, True), fex1, True), fld2, True), fex2, True)
    )
    p2j = xa_air_opt_loop_fresh_blk(
        ("_r12p2_" + number_to_string(b3id) + "_"),
        "",
        k,
        vt,
        map_put(map_put(map_put(map_put(map_put(map_put(map_put(tk0, cf_nm, True), cs_nm, True), fld1, True), fex1, True), fld2, True), fex2, True), p1j, True)
    )
    bf_nm = xa_air_opt_loop_fresh_blk(("r12_f_" + number_to_string(b1id) + "_"), "", k, blkidx, {})
    bs_nm = xa_air_opt_loop_fresh_blk(
        ("r12_s_" + number_to_string(b1id) + "_"),
        "",
        k,
        blkidx,
        map_put({}, bf_nm, True)
    )
    bj_nm = xa_air_opt_loop_fresh_blk(
        ("r12_j_" + number_to_string(b3id) + "_"),
        "",
        k,
        blkidx,
        map_put(map_put({}, bf_nm, True), bs_nm, True)
    )
    hoist = [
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
    nlast = xa_air_mk_inst([[cf_nm, "b1"]], "l.ult", [[sym("var"), x], [sym("var"), lm_nm]], None, None, None)
    hoist_local = al_bool((nb > 80))
    nb1_i0 = reverse(
        cons(
            nlast,
            (
                xa_rev_prepend(hoist, xa_air_opt_gvn_prefix(i1, 0, al_wrap((n1 - 1)), None))
                if al_truthy(hoist_local)
                else xa_air_opt_gvn_prefix(i1, 0, al_wrap((n1 - 1)), None)
            )
        )
    )
    nb1 = xa_air_mk_blk(
        b1id,
        xa_air_blk_name(b1),
        xa_air_blk_params(b1),
        xa_air_list_to_vec(nb1_i0),
        xa_air_mk_term(
            "br",
            [[sym("var"), cf_nm], [sym("blk-ref"), bf_nm, None], [sym("blk-ref"), bs_nm, None]],
            xa_air_term_src(tm1),
            xa_air_term_attrs(tm1)
        ),
        xa_air_blk_attrs(b1)
    )
    o3 = nth(9, m3)
    nb3 = xa_air_mk_blk(
        b3id,
        xa_air_blk_name(b3),
        xa_air_blk_params(b3),
        xa_air_list_to_vec([al_vec_ref(i3, o3), al_vec_ref(i3, al_wrap((o3 + 1)))]),
        xa_air_mk_term(
            "jump",
            [[sym("blk-ref"), bj_nm, [[sym("var"), ex1], [sym("var"), ex2]]]],
            None,
            None
        ),
        ["cold"]
    )
    bf = xa_air_mk_blk(
        -1,
        bf_nm,
        None,
        xa_air_list_to_vec(
            [
                xa_air_mk_inst(
                    [[fld1, nth(5, ml1)]],
                    "l.loadx",
                    [nth(0, ml1), [sym("var"), mvar], [sym("var"), x], [sym("imm-i"), s1], [sym("imm-i"), d1]],
                    None,
                    None,
                    None
                ),
                xa_air_mk_inst([[fex1, "i64"]], nth(6, ml1), [nth(7, ml1), [sym("var"), fld1]], None, None, None),
                xa_air_mk_inst(
                    [[fld2, nth(5, m3)]],
                    "l.loadx",
                    [nth(0, m3), [sym("var"), mvar], [sym("var"), x], [sym("imm-i"), s1], [sym("imm-i"), d2]],
                    None,
                    None,
                    None
                ),
                xa_air_mk_inst([[fex2, "i64"]], nth(6, m3), [nth(7, m3), [sym("var"), fld2]], None, None, None)
            ]
        ),
        xa_air_mk_term(
            "jump",
            [[sym("blk-ref"), bj_nm, [[sym("var"), fex1], [sym("var"), fex2]]]],
            None,
            None
        ),
        None
    )
    bs = xa_air_mk_blk(
        -1,
        bs_nm,
        None,
        xa_air_list_to_vec([xa_air_mk_inst([[cs_nm, "b1"]], "l.ult", [[sym("var"), x], [sym("var"), ln]], None, None, None)]),
        xa_air_mk_term(
            "br",
            [[sym("var"), cs_nm], nth(1, tas1), nth(2, tas1)],
            xa_air_term_src(tm1),
            xa_air_term_attrs(tm1)
        ),
        ["cold"]
    )
    sm = map_put(map_put({}, ex1, [sym("var"), p1j]), ex2, [sym("var"), p2j])
    bj_i = (
        lambda sl:
            (sl if al_num_eq(o3, 0) else xa_air_r1_prepend_vec([i3[0]], sl, 0, al_len(sl), None))
    )(xa_air_r1_vec_slice(i3, al_wrap((o3 + 2)), n3, None))
    bj = xa_air_r1_l2_subst_blk(xa_air_mk_blk(
        -1,
        bj_nm,
        [[p1j, "i64"], [p2j, "i64"]],
        bj_i,
        xa_air_blk_term(b3),
        xa_air_blk_attrs(b3)
    ), sm)
    db = (-1 if al_truthy(hoist_local) else len_m.get(ln))
    blks1 = xa_air_r1_l2_subst_all(blocks, 0, nb, b1id, b2id, b3id, nb1, nb3, db, ln, hoist, sm, nth(7, hit), None)
    blks2 = xa_air_opt_l_append_blks(blks1, 0, nb, [bf, bs, bj], None)
    return xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn, blks2))

# local
def xa_air_r1_l2_subst_blk(blk, sm):
    insts = xa_air_blk_insts(blk)
    tm = xa_air_blk_term(blk)
    ni = xa_air_r1_l2_sub_insts(insts, 0, al_len(insts), sm, None)
    nt = (
        None
        if (tm is None)
        else xa_air_mk_term(
            xa_air_term_op(tm),
            xa_air_opt_subst_ops(xa_air_term_args(tm), sm, None),
            xa_air_term_src(tm),
            xa_air_term_attrs(tm)
        )
    )
    return xa_air_mk_blk(
        xa_air_blk_id(blk),
        xa_air_blk_name(blk),
        xa_air_blk_params(blk),
        ni,
        nt,
        xa_air_blk_attrs(blk)
    )

# local
def xa_air_r1_l2_sub_insts(insts: list[Any], i: int, n: int, sm, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        ins = al_vec_ref(insts, i)
        return xa_air_r1_l2_sub_insts(insts, al_wrap((i + 1)), n, sm, cons(
            xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                xa_air_inst_op(ins),
                xa_air_opt_subst_ops(xa_air_inst_args(ins), sm, None),
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            ),
            acc
        ))

# local
def xa_air_r1_l2_subst_all(blocks: list[Any], b: int, nb: int, b1id: int, b2id: int, b3id: int, nb1, nb3, db: int, ln, hoist, sm, b3dom, acc):
    if (b >= nb):
        return xa_air_list_to_vec(reverse(acc))
    else:
        b0 = (nb1 if al_num_eq(b, b1id) else (nb3 if al_num_eq(b, b3id) else ((
            lambda bk:
                xa_air_mk_blk(
                    b,
                    xa_air_blk_name(bk),
                    xa_air_blk_params(bk),
                    xa_air_blk_insts(bk),
                    xa_air_blk_term(bk),
                    ["cold"]
                )
        )(al_vec_ref(blocks, b)) if al_num_eq(b, b2id) else (xa_air_r1_l2_subst_blk(al_vec_ref(blocks, b), sm) if (b in b3dom) else al_vec_ref(blocks, b)))))
        b1 = (
            b0
            if (not al_num_eq(b, db))
            else xa_air_mk_blk(
                xa_air_blk_id(b0),
                xa_air_blk_name(b0),
                xa_air_blk_params(b0),
                xa_air_bp_apply_ins(xa_air_blk_insts(b0), [cons(ln, hoist)]),
                xa_air_blk_term(b0),
                xa_air_blk_attrs(b0)
            )
        )
        return xa_air_r1_l2_subst_all(blocks, al_wrap((b + 1)), nb, b1id, b2id, b3id, nb1, nb3, db, ln, hoist, sm, b3dom, cons(b1, acc))

# Public entry R1-H: Speculative 2-load window fusion (up to 3 rounds).
# local
def xa_air_r1_l2_loop(fn, rounds: int):
    if (rounds <= 0):
        return fn
    else:
        blocks = xa_air_fn_blocks(fn)
        nb = al_len(blocks)
        blkidx = xa_air_fn_blkidx(fn)
        vt = xa_air_fn_valtbl(fn)
        len_m = xa_air_bp_objlen_def_blk(blocks, 0, nb, vt, {})
        if ((nb < 4) or al_num_eq(al_len(len_m), 0)):
            return fn
        else:
            pri = xa_air_opt_blks_pri(blocks, blkidx)
            preds_m = nth(0, pri)
            idom = nth(2, pri)
            inst_tgts = xa_air_dbp_inst_tgts_blks(blocks, 0, nb, {})
            vdb = xa_air_r1_vdb_blks(blocks, 0, nb, {})
            hit = xa_air_r1_l2_find(blocks, 0, nb, blkidx, idom, preds_m, inst_tgts, len_m, vdb)
            if (hit is None):
                return fn
            else:
                return xa_air_r1_l2_loop(xa_air_r1_l2_apply(fn, blocks, nb, blkidx, vt, len_m, hit), al_wrap((rounds - 1)))

def xa_air_opt_r1_load2_win_fn(fn):
    if (not al_truthy(xa_air_opt_loop_enabled_p(fn))):
        return fn
    else:
        return xa_air_r1_l2_loop(fn, 3)

