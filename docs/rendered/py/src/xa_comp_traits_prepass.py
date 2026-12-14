# [Alien pure view (python) | 163 fns, 0 structs | 0 effectful]
from __future__ import annotations
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
class AlienError(RuntimeError): pass
def raise_err(message): raise AlienError(message)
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

# Recognizes an applied packed vector head (`(f64-vec N)`, `(!u8-vec N)`), the only shape in which a packed
# vector carries a compile-time length index and therefore needs its raw signature kept.
def xa_vecn_packed_head_p(hs):
    if ((al_len(hs) > 1) and al_equal(al_at(hs, 0), 33)):
        return xa_vecn_packed_kind_p(al_sub(hs, 1, al_len(hs)))
    else:
        return xa_vecn_packed_kind_p(hs)

# Explicit-stack scan testing whether a raw type expression tree contains any parameterized container
# constructor (`vec`, `list`, `pvec`, `map`, `pair`, `!vec`, `!map`) that requires `xa-gtyp-check-mod-lim`.
def xa_raw_type_has_param_loop(stk):
    if (stk is None):
        return None
    else:
        x = head(stk)
        rem = tail(stk)
        if (pairp(x) and symbolp(head(x))):
            hs = string_downcase(str(head(x)))
            if (al_equal(hs, "vec") or
                al_equal(hs, "list") or
                al_equal(hs, "pvec") or
                al_equal(hs, "map") or
                al_equal(hs, "pair") or
                al_equal(hs, "!vec") or
                al_equal(hs, "!map") or
                al_equal(hs, "fn") or
                al_equal(hs, "values") or
                al_equal(hs, "?") or
                al_equal(hs, "tuple") or
                al_equal(hs, "pid") or
                al_equal(hs, "or") or
                al_equal(hs, "record") or
                al_equal(hs, "!record") or
                al_truthy(xa_vecn_packed_head_p(hs)) or
                al_equal(hs, "future")):
                return True
            else:
                return xa_raw_type_has_param_loop(xa_ffi_push_any(tail(x), rem))
        elif pairp(x):
            return xa_raw_type_has_param_loop(cons(head(x), cons(tail(x), rem)))
        else:
            return xa_raw_type_has_param_loop(rem)

# Predicate checking whether a single raw type expression mentions a parameterized container type.
def xa_raw_type_has_param_p(rawt):
    return xa_raw_type_has_param_loop([rawt])

# Checks whether any ADT variant's raw field type list uses a parameterized container type.
def xa_raw_data_vars_has_param_p(rawvars):
    if (rawvars is None):
        return None
    elif (pairp(head(rawvars)) and al_truthy(xa_raw_type_has_param_loop(tail(head(rawvars))))):
        return True
    else:
        return xa_raw_data_vars_has_param_p(tail(rawvars))

# Checks whether any parameter in a `defun` parameter list carries a parameterized container annotation.
def xa_scan_pre_params_has_param_p(ps):
    if (pairp(ps) is None):
        return None
    else:
        p = head(ps)
        if (pairp(p) and pairp(tail(p)) and al_truthy(xa_raw_type_has_param_p(nth(1, p)))):
            return True
        else:
            return xa_scan_pre_params_has_param_p(tail(ps))

# Checks whether a `defun`/`defun-local` signature uses function-level type parameters or any parameterized
# container/function type so `" ?has_gen"` can be set before `xa-scan-top-raw` scans any function.
def xa_scan_pre_defun_has_param_p(f, stypes):
    if (not (pairp(tail(f)) and pairp(tail(tail(f))))):
        return None
    elif pairp(nth(1, f)):
        return True
    elif al_truthy(xa_scan_pre_params_has_param_p(nth(2, f))):
        return True
    else:
        sig = xa_split_defun_sig(tail(tail(tail(f))))
        if (al_truthy(head(sig)) and pairp(nth(1, sig))):
            retsp = xa_split_ret_refinement_in(nth(1, sig), stypes, True)
            return xa_raw_type_has_param_p(head(retsp))
        else:
            return None

# Idempotently sets the `" ?has_gen"` flag in `mod`'s `stypes` table to enable `xa-gtyp-check-mod-lim`.
def xa_scan_pre_mark_gen(mod):
    tt = xa_cmod_typtbl(mod)
    ft = (None if (tt is None) else head(tt))
    st = (None if (tt is None) else head(tail(tt)))
    if ((not (st is None)) and al_truthy(xa_sb_has_p(" ?has_gen", st))):
        return mod
    else:
        return xa_cmod_set_typtbl(mod, [ft, xa_sb_put(" ?has_gen", True, st)])

# Registers a `__xa_struct_meta` form into `xa-cmod`'s `stypes` table, interning its tag symbol and generic metadata.
def xa_scan_pre_struct_meta(f, mod):
    nstr = nth(1, f)
    nf = nth(2, f)
    ftypes = nth(3, f)
    ntparams = (nth(4, f) if (pairp(tail(tail(tail(tail(f))))) and numberp(nth(4, f))) else 0)
    rawftypes = (nth(5, f) if pairp(tail(tail(tail(tail(tail(f)))))) else None)
    tparams = (nth(6, f) if pairp(tail(tail(tail(tail(tail(tail(f))))))) else None)
    sname = ("struct:" + nstr)
    sp = xa_cmod_intern_sym(("__struct_" + nstr), mod)
    mod1 = tail(sp)
    tt = xa_cmod_typtbl(mod1)
    ft = (None if (tt is None) else head(tt))
    st = (None if (tt is None) else head(tail(tt)))
    st1 = xa_sb_put(sname, cons(nf, ftypes), st)
    _effok = xa_validate_tdecl_effs(rawftypes, xa_hdr_effparams_only(tparams, None))
    hasgen = (True if (ntparams > 0) else xa_raw_type_has_param_loop(rawftypes))
    st2a = xa_sb_put((" ?typmeta:" + nstr), [ntparams, tparams, rawftypes, None], st1)
    st2 = (xa_sb_put(" ?has_gen", True, st2a) if al_truthy(hasgen) else st2a)
    oldall = (lambda ah: (None if (ah is None) else tail(ah)))(xa_sb_get(" ?all_tparams", st2))
    newall = xa_str_list_to_avl(tparams, oldall)
    st3 = xa_sb_put(" ?all_tparams", newall, st2)
    return xa_cmod_set_typtbl(mod1, [ft, st3])

# Flattens an ADT's `(VariantName FieldType ...)` list into one list of raw field type expressions.
def xa_data_vars_raw_types(rawvars, acc):
    if (rawvars is None):
        return acc
    else:
        return xa_data_vars_raw_types(tail(rawvars), (xa_rev_prepend(tail(head(rawvars)), acc) if pairp(head(rawvars)) else acc))

# Registers a `__xa_data_meta` ADT into `stypes` (data record, negative-arity struct entry, variant tags,
# and generic metadata).
def xa_scan_pre_data_meta(f, mod):
    tname = nth(1, f)
    base = nth(2, f)
    vmeta = nth(3, f)
    ntparams = (nth(4, f) if (pairp(tail(tail(tail(tail(f))))) and numberp(nth(4, f))) else 0)
    tparams = (nth(5, f) if pairp(tail(tail(tail(tail(tail(f)))))) else None)
    rawvars = (nth(6, f) if pairp(tail(tail(tail(tail(tail(tail(f))))))) else None)
    dkey = ("data:" + tname)
    skey = ("struct:" + tname)
    tt = xa_cmod_typtbl(mod)
    ft = (None if (tt is None) else head(tt))
    st = (None if (tt is None) else head(tail(tt)))
    rec = [base, vmeta]
    st1 = xa_sb_put(dkey, rec, st)
    st2 = xa_sb_put(skey, cons(-1, rec), st1)
    st3 = xa_scan_data_put_tags(vmeta, skey, st2)
    _effok = xa_validate_tdecl_effs(xa_data_vars_raw_types(rawvars, None), xa_hdr_effparams_only(tparams, None))
    hasgen = (True if (ntparams > 0) else xa_raw_data_vars_has_param_p(rawvars))
    st4a = xa_sb_put((" ?typmeta:" + tname), [ntparams, tparams, rawvars, True], st3)
    st4 = (xa_sb_put(" ?has_gen", True, st4a) if al_truthy(hasgen) else st4a)
    oldall = (lambda ah: (None if (ah is None) else tail(ah)))(xa_sb_get(" ?all_tparams", st4))
    newall = xa_str_list_to_avl(tparams, oldall)
    st5 = xa_sb_put(" ?all_tparams", newall, st4)
    return xa_cmod_set_typtbl(mod, [ft, st5])

# Records that user code defined a function shadowing a public stdlib name so polymorphic stdlib typing
# does not override the user's definition.
def xa_scan_pre_mark_user_std(fname, mod):
    tt = xa_cmod_typtbl(mod)
    ft = (None if (tt is None) else head(tt))
    st = (None if (tt is None) else head(tail(tt)))
    return xa_cmod_set_typtbl(mod, [ft, xa_sb_put((" ?user_std:" + fname), True, st)])

# Explicit-stack scan testing whether any nested expression (e.g. inside `xa-try`) contains a typed
# `lambda` or typed `mv-let` binder without triggering `has_ho` / `has_ho_strong` on untyped `xa-try` thunks.
def xa_scan_pre_has_typed_p(stk):
    if (stk is None):
        return None
    else:
        e = head(stk)
        rem = tail(stk)
        if (pairp(e) is None):
            return xa_scan_pre_has_typed_p(rem)
        else:
            hd = head(e)
            args = tail(e)
            if (symbolp(hd) is None):
                return xa_scan_pre_has_typed_p(xa_rev_prepend(e, rem))
            else:
                hn = xa_bi_name(str(hd))
                if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
                    return xa_scan_pre_has_typed_p(rem)
                elif al_truthy(xa_rec_kw_put_p(hn, args)):
                    return True
                elif (al_equal(hn, "lambda") and pairp(args)):
                    lh = xa_parse_lambda_hdr(args)
                    if (al_truthy(xa_pure_typed_binder_p(nth(0, lh))) or al_truthy(nth(2, lh))):
                        return True
                    else:
                        return xa_scan_pre_has_typed_p(xa_rev_prepend(nth(4, lh), rem))
                elif (al_equal(hn, "mv-let") and pairp(args) and pairp(tail(args))):
                    if al_truthy(xa_pure_typed_binder_p(head(args))):
                        return True
                    else:
                        return xa_scan_pre_has_typed_p(cons(nth(1, args), xa_rev_prepend(tail(tail(args)), rem)))
                else:
                    return xa_scan_pre_has_typed_p(xa_rev_prepend(args, rem))

# Pushes reachable short-circuit operands of `and` (`stop-t` = `nil`) or `or` (`stop-t` = `t`) inside a refinement
# predicate onto `rem`, returning `(t . nil)` if any pruned dead tail holds a typed binder or `(nil . new-stk)` else.
def xa_scan_pre_ho_sc(args, lex, stop_t, rem):
    if (pairp(args) is None):
        return cons(None, rem)
    else:
        a = head(args)
        tl = tail(args)
        if al_truthy((
            (al_equal(a, True) and al_bool((xa_sb_has_p("t", lex) is None)))
            if al_truthy(stop_t)
            else al_bool((a is None))
        )):
            if (pairp(tl) and al_truthy(xa_asm_proper_list_p(tl)) and al_truthy(xa_scan_pre_has_typed_p(tl))):
                return cons(True, None)
            else:
                return cons(None, rem)
        else:
            return xa_scan_pre_ho_sc(tl, lex, stop_t, cons(cons(a, lex), rem))

# Explicit-stack scan classifying user higher-order constructs: `3` for typed lambda/mv-let, `2` for strong HO,
# `1` for soft HO, `0` for none; keeps scanning past `2` so nested typed binders still trigger `" ?has_gen"`.
# When `refp` is true (scanning refinement predicates), dead constant branches of `and`/`or`/`if` do not promote HO
# while still scanning for nested typed binders that require annotation stripping.
def xa_scan_pre_ho_loop(stk, best, refp):
    if (stk is None):
        return best
    else:
        it = head(stk)
        rem = tail(stk)
        e = head(it)
        lex = tail(it)
        if (pairp(e) is None):
            return xa_scan_pre_ho_loop(rem, best, refp)
        else:
            hd = head(e)
            args = tail(e)
            if (symbolp(hd) is None):
                nb = ((2 if (best < 2) else best) if (pairp(hd) and symbolp(head(hd)) and al_equal(str(head(hd)), "lambda")) else (1 if (best < 1) else best))
                return xa_scan_pre_ho_loop(cons(cons(hd, lex), xa_nt_gref_push_pol(args, lex, rem)), nb, refp)
            else:
                hn = xa_bi_name(str(hd))
                if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
                    return xa_scan_pre_ho_loop(rem, best, refp)
                elif al_truthy(xa_rec_kw_put_p(hn, args)):
                    return 3
                elif al_equal(hn, "xa-try"):
                    if al_truthy(xa_scan_pre_has_typed_p(args)):
                        return 3
                    else:
                        return xa_scan_pre_ho_loop(rem, best, refp)
                elif (al_equal(hn, "funcall") or
                    al_equal(hn, "pfold") or
                    al_equal(hn, "pmap") or
                    al_equal(hn, "pmap-vec") or
                    al_equal(hn, "map-fold")):
                    return xa_scan_pre_ho_loop(xa_nt_gref_push_pol(args, lex, rem), (2 if (best < 2) else best), refp)
                elif (not (xa_sb_has_p(str(hd), lex) is None)):
                    return xa_scan_pre_ho_loop(xa_nt_gref_push_pol(args, lex, rem), (2 if (best < 2) else best), refp)
                elif (al_truthy(refp) and (al_equal(hn, "and") or al_equal(hn, "or"))):
                    sr = xa_scan_pre_ho_sc(args, lex, al_equal(hn, "or"), rem)
                    if al_truthy(head(sr)):
                        return 3
                    else:
                        return xa_scan_pre_ho_loop(tail(sr), best, refp)
                elif (al_truthy(refp) and
                    al_equal(hn, "if") and
                    pairp(args) and
                    pairp(tail(args)) and
                    ((head(args) is None) or (al_equal(head(args), True) and (xa_sb_has_p("t", lex) is None)))):
                    has_els = pairp(tail(tail(args)))
                    live = ((nth(2, args) if al_truthy(has_els) else None) if (head(args) is None) else nth(1, args))
                    dead = (nth(1, args) if (head(args) is None) else (nth(2, args) if al_truthy(has_els) else None))
                    has_dead = (True if (head(args) is None) else has_els)
                    nb = (1 if ((has_els is None) and (best < 1)) else best)
                    if (al_truthy(has_dead) and al_truthy(xa_scan_pre_has_typed_p([dead]))):
                        return 3
                    else:
                        return xa_scan_pre_ho_loop((cons(cons(live, lex), rem) if ((not (head(args) is None)) or al_truthy(has_els)) else rem), nb, refp)
                elif al_equal(hn, "lambda"):
                    if pairp(args):
                        lh = xa_parse_lambda_hdr(args)
                        if (al_truthy(xa_pure_typed_binder_p(nth(0, lh))) or al_truthy(nth(2, lh))):
                            return 3
                        else:
                            nlex = xa_scan_pre_add_syms(nth(1, lh), lex)
                            return xa_scan_pre_ho_loop(xa_nt_gref_push_pol(nth(4, lh), nlex, rem), (1 if (best < 1) else best), refp)
                    else:
                        return xa_scan_pre_ho_loop(rem, (1 if (best < 1) else best), refp)
                elif (al_equal(hn, "let") or al_equal(hn, "let*")):
                    if (pairp(args) is None):
                        return xa_scan_pre_ho_loop(rem, best, refp)
                    else:
                        return xa_scan_pre_ho_let(head(args), al_equal(hn, "let*"), lex, lex, tail(args), rem, best, refp)
                elif al_equal(hn, "mv-let"):
                    if ((pairp(args) is None) or (pairp(tail(args)) is None)):
                        return xa_scan_pre_ho_loop(rem, best, refp)
                    elif al_truthy(xa_pure_typed_binder_p(head(args))):
                        return 3
                    else:
                        nlex = xa_scan_pre_add_syms(head(args), lex)
                        return xa_scan_pre_ho_loop(cons(cons(nth(1, args), lex), xa_nt_gref_push_pol(tail(tail(args)), nlex, rem)), best, refp)
                elif al_equal(hn, "case"):
                    if (pairp(args) is None):
                        return xa_scan_pre_ho_loop(rem, best, refp)
                    else:
                        return xa_scan_pre_ho_loop(cons(cons(head(args), lex), xa_scan_pre_push_case(tail(args), lex, rem)), best, refp)
                elif al_equal(hn, "cond"):
                    return xa_scan_pre_ho_loop(xa_scan_pre_push_cond(args, lex, rem), best, refp)
                elif (al_equal(hn, "if") and pairp(args) and pairp(tail(args)) and (tail(tail(args)) is None)):
                    return xa_scan_pre_ho_loop(xa_nt_gref_push_pol(args, lex, rem), (1 if (best < 1) else best), refp)
                elif al_equal(hn, "__xa_uniq"):
                    if pairp(tail(args)):
                        return xa_scan_pre_ho_loop(cons(cons(nth(1, args), lex), rem), best, refp)
                    else:
                        return xa_scan_pre_ho_loop(rem, best, refp)
                elif al_equal(hn, "__xa_setq"):
                    if pairp(tail(args)):
                        return xa_scan_pre_ho_loop(cons(cons(nth(1, args), lex), rem), best, refp)
                    else:
                        return xa_scan_pre_ho_loop(rem, best, refp)
                else:
                    return xa_scan_pre_ho_loop(xa_nt_gref_push_pol(args, lex, rem), best, refp)

# Adds bare or typed parameter names into an AVL lexical set for `xa-scan-pre-ho-loop`.
def xa_scan_pre_add_syms(ps, lex):
    if (pairp(ps) is None):
        return lex
    else:
        p = head(ps)
        s = (head(p) if pairp(p) else p)
        return xa_scan_pre_add_syms(tail(ps), (xa_avl_put(str(s), True, lex) if symbolp(s) else lex))

# Pushes `case` clause bodies (skipping key datums) onto the higher-order pre-scan stack.
def xa_scan_pre_push_case(cls, lex, stk):
    if (pairp(cls) is None):
        return stk
    else:
        cl = head(cls)
        return xa_scan_pre_push_case(tail(cls), lex, (xa_nt_gref_push_pol(tail(cl), lex, stk) if pairp(cl) else stk))

# Pushes `cond` clause tests and bodies onto the higher-order pre-scan stack.
def xa_scan_pre_push_cond(cls, lex, stk):
    if (pairp(cls) is None):
        return stk
    else:
        cl = head(cls)
        return xa_scan_pre_push_cond(tail(cls), lex, (xa_nt_gref_push_pol(cl, lex, stk) if pairp(cl) else stk))

# Pushes `let`/`let*` initializers and body onto the higher-order pre-scan stack with accurate local scoping.
def xa_scan_pre_ho_let(bnds, isstar, olex, clex, body, stk, best, refp):
    if (pairp(bnds) is None):
        return xa_scan_pre_ho_loop(xa_nt_gref_push_pol(body, clex, stk), best, refp)
    else:
        b = head(bnds)
        vn = (xa_mac_bnd_var(b) if pairp(b) else None)
        nlex = (xa_avl_put(str(vn), True, clex) if symbolp(vn) else clex)
        evallex = (clex if al_truthy(isstar) else olex)
        nstk = (cons(cons(nth(1, b), evallex), stk) if (pairp(b) and pairp(tail(b))) else stk)
        return xa_scan_pre_ho_let(tail(bnds), isstar, olex, nlex, body, nstk, best, refp)

# Pushes 3-element inline parameter refinement predicates `(name T pred)` under `lex` onto `stk`.
def xa_scan_pre_push_param_preds(ps, lex, stk):
    if (pairp(ps) is None):
        return stk
    else:
        p = head(ps)
        return xa_scan_pre_push_param_preds(tail(ps), lex, (
            cons(cons(nth(2, p), lex), stk)
            if (pairp(p) and pairp(tail(p)) and pairp(tail(tail(p))))
            else stk
        ))

# Pushes an inline return refinement predicate `(T pred)` under `lex` + `result` onto `stk`.
def xa_scan_pre_push_ret_pred(hdr, sig, st, lex, stk):
    if (head(sig) is None):
        return stk
    else:
        tps = (nth(2, xa_parse_fn_hdr(hdr, "Function error")) if pairp(hdr) else None)
        tpset = (None if (tps is None) else xa_str_list_to_avl(tps, None))
        sp = xa_split_ret_refinement_tp(nth(1, sig), st, True, tpset)
        if (tail(sp) is None):
            return stk
        else:
            return cons(cons(tail(sp), xa_avl_put("result", True, lex)), stk)

# Classifies higher-order constructs inside a `defun`/`defun-local` body and (when `ccp` holds) its inline refinements.
def xa_scan_pre_defun_ho_in(f, st, ccp):
    if (not (pairp(tail(f)) and pairp(tail(tail(f))) and pairp(tail(tail(tail(f)))))):
        return 0
    else:
        sig = xa_split_defun_sig(tail(tail(tail(f))))
        lex0 = xa_scan_pre_add_syms(nth(2, f), None)
        b0 = xa_scan_pre_ho_loop(xa_nt_gref_push_pol(nth(4, sig), lex0, None), 0, None)
        if ((ccp is None) or al_equal(b0, 3)):
            return b0
        else:
            rstk = xa_scan_pre_push_ret_pred(nth(1, f), sig, st, lex0, xa_scan_pre_push_param_preds(nth(2, f), lex0, None))
            if (rstk is None):
                return b0
            else:
                return xa_scan_pre_ho_loop(rstk, b0, True)

# Classifies higher-order constructs inside a `defun`/`defun-local` body (`2` strong, `1` soft, `0` none).
def xa_scan_pre_defun_ho(f):
    return xa_scan_pre_defun_ho_in(f, None, None)

# Records `" ?has_ho"` in the module's struct table so typed modules with lambdas/non-sym calls run `xa-gtyp-check-mod-lim`.
def xa_scan_pre_mark_ho(mod):
    tt = xa_cmod_typtbl(mod)
    ft = (None if (tt is None) else head(tt))
    st = (None if (tt is None) else head(tail(tt)))
    if ((not (st is None)) and
        (al_truthy(xa_sb_has_p(" ?has_gen", st)) or al_truthy(xa_sb_has_p(" ?has_ho", st)))):
        return mod
    else:
        return xa_cmod_set_typtbl(mod, [ft, xa_sb_put(" ?has_ho", True, st)])

# Records `" ?has_ho_strong"` (without setting `" ?has_gen"`) for modules using `funcall`, `pmap`, `pfold`, or local-var calls.
def xa_scan_pre_mark_ho_strong(mod):
    tt = xa_cmod_typtbl(mod)
    ft = (None if (tt is None) else head(tt))
    st = (None if (tt is None) else head(tail(tt)))
    if ((not (st is None)) and
        (al_truthy(xa_sb_has_p(" ?has_gen", st)) or al_truthy(xa_sb_has_p(" ?has_ho_strong", st)))):
        return mod
    else:
        return xa_cmod_set_typtbl(mod, [ft, xa_sb_put(" ?has_ho_strong", True, st)])

# Records `" ?has_gen"` and `" ?has_let_ann"` in `stypes` so typed `lambda`/`bind`/`mv-let` always run generic checking and stripping.
def xa_scan_pre_mark_let_ann(mod):
    tt = xa_cmod_typtbl(mod)
    ft = (None if (tt is None) else head(tt))
    st = (None if (tt is None) else head(tail(tt)))
    return xa_cmod_set_typtbl(mod, [ft, xa_sb_put(" ?has_let_ann", True, xa_sb_put(" ?has_gen", True, st))])

# Records one key->val metadata flag in `mod`'s `stypes` table during pre-scanning.
def xa_scan_pre_st_put(k, v, mod):
    tt = xa_cmod_typtbl(mod)
    ft = (None if (tt is None) else head(tt))
    st = (None if (tt is None) else head(tail(tt)))
    return xa_cmod_set_typtbl(mod, [ft, xa_sb_put(k, v, st)])

# Appends one entry onto a list-valued metadata key in `mod`'s `stypes` table.
def xa_scan_pre_st_cons(k, item, mod):
    tt = xa_cmod_typtbl(mod)
    ft = (None if (tt is None) else head(tt))
    st = (None if (tt is None) else head(tail(tt)))
    old = (None if (st is None) else xa_sb_get_val(k, st))
    return xa_cmod_set_typtbl(mod, [ft, xa_sb_put(k, cons(item, old), st)])

# Counts the total compiler-generated `defun`s emitted after a `__xa_data_meta` (type predicate plus per-variant ctors/preds/accessors).
def xa_data_genfn_count(vmeta, acc):
    if (vmeta is None):
        return acc
    else:
        return xa_data_genfn_count(tail(vmeta), (acc + (2 + xa_list_len(nth(2, head(vmeta))))))

# Tail-recursive pre-pass registering `__xa_struct_meta`/`__xa_data_meta`/`__xa_type_meta`, tracking stdlib/generated defs
# under `--strict-types`, and setting `" ?has_gen"` / `" ?has_let_ann"` / `" ?has_ho"` / `" ?has_ho_strong"`.
def xa_scan_pre_metas_loop(forms, mod, instd, genleft, strict_p):
    if (forms is None):
        return mod
    else:
        f0 = head(forms)
        f = (
            nth(2, f0)
            if (pairp(f0) and al_equal(head(f0), sym("__xa_mod_top")) and pairp(tail(tail(f0))))
            else f0
        )
        if (pairp(f) and al_equal(head(f), sym("__xa_std_begin"))):
            return xa_scan_pre_metas_loop(tail(forms), mod, True, 0, strict_p)
        elif (pairp(f) and al_equal(head(f), sym("__xa_std_end"))):
            return xa_scan_pre_metas_loop(tail(forms), mod, None, 0, strict_p)
        elif (pairp(f) and al_equal(head(f), sym("__xa_type_meta"))):
            m1 = (
                xa_scan_pre_st_cons(" ?user_taliases", cons(nth(1, f), nth(4, f)), mod)
                if (al_truthy(strict_p) and (instd is None) and pairp(tail(tail(tail(tail(f))))))
                else mod
            )
            return xa_scan_pre_metas_loop(tail(forms), m1, instd, 0, strict_p)
        elif (pairp(f) and al_equal(head(f), sym("__xa_struct_meta"))):
            m1 = xa_scan_pre_struct_meta(f, mod)
            m2 = (
                xa_scan_pre_st_cons(" ?user_types", nth(1, f), m1)
                if (al_truthy(strict_p) and (instd is None))
                else m1
            )
            nf = (nth(2, f) if (pairp(tail(tail(f))) and numberp(nth(2, f))) else 0)
            return xa_scan_pre_metas_loop(tail(forms), m2, instd, ((2 + (2 * nf)) if al_truthy(strict_p) else 0), strict_p)
        elif (pairp(f) and al_equal(head(f), sym("__xa_newtype_meta"))):
            m2 = (
                xa_scan_pre_st_cons(" ?user_types", nth(1, f), mod)
                if (al_truthy(strict_p) and (instd is None))
                else mod
            )
            return xa_scan_pre_metas_loop(tail(forms), m2, instd, (xa_nt_genfn_count(f, mod) if al_truthy(strict_p) else 0), strict_p)
        elif (pairp(f) and al_equal(head(f), sym("__xa_data_meta"))):
            m1 = xa_scan_pre_data_meta(f, mod)
            m2 = (
                xa_scan_pre_st_cons(" ?user_types", nth(1, f), m1)
                if (al_truthy(strict_p) and (instd is None))
                else m1
            )
            vm = (nth(3, f) if pairp(tail(tail(tail(f)))) else None)
            return xa_scan_pre_metas_loop(tail(forms), m2, instd, ((1 + xa_data_genfn_count(vm, 0)) if al_truthy(strict_p) else 0), strict_p)
        elif (pairp(f) and (al_equal(head(f), sym("defun")) or al_equal(head(f), sym("defun-local")))):
            fn0 = (xa_def_hdr_name(nth(1, f)) if pairp(tail(f)) else None)
            mod0a = (xa_scan_pre_st_put((" ?std_fn:" + str(fn0)), True, mod) if (al_truthy(strict_p) and al_truthy(instd) and (not (fn0 is None))) else (xa_scan_pre_st_put((" ?std_fn:" + str(fn0)), None, mod) if (al_truthy(strict_p) and (instd is None) and al_equal(genleft, 0) and (not (fn0 is None))) else mod))
            mod0b = (xa_scan_pre_st_put((" ?genfn:" + str(fn0)), True, mod0a) if (al_truthy(strict_p) and (genleft > 0) and (not (fn0 is None))) else (xa_scan_pre_st_put((" ?genfn:" + str(fn0)), None, mod0a) if (al_truthy(strict_p) and (instd is None) and al_equal(genleft, 0) and (not (fn0 is None))) else mod0a))
            ngl = ((genleft - 1) if (genleft > 0) else 0)
            mod1 = (
                xa_scan_pre_mark_user_std(str(fn0), mod0b)
                if ((instd is None) and (not (fn0 is None)) and al_truthy(xa_pub_std_name_p(str(fn0))))
                else mod0b
            )
            tt = xa_cmod_typtbl(mod1)
            st = (None if (tt is None) else head(tail(tt)))
            hasg = (xa_sb_has_p(" ?has_gen", st) if (not (st is None)) else None)
            hasla = (xa_sb_has_p(" ?has_let_ann", st) if (not (st is None)) else None)
            if (al_truthy(hasg) and al_truthy(hasla)):
                return xa_scan_pre_metas_loop(tail(forms), mod1, instd, ngl, strict_p)
            elif ((hasg is None) and al_truthy(xa_scan_pre_defun_has_param_p(f, st))):
                mod2 = xa_scan_pre_mark_gen(mod1)
                mod3 = (
                    xa_scan_pre_mark_let_ann(mod2)
                    if ((instd is None) and
                        (hasla is None) and
                        al_equal(xa_scan_pre_defun_ho_in(f, st, xa_cmod_contracts_p(mod1)), 3))
                    else mod2
                )
                return xa_scan_pre_metas_loop(tail(forms), mod3, instd, ngl, strict_p)
            elif (instd is None):
                hk = xa_scan_pre_defun_ho_in(f, st, xa_cmod_contracts_p(mod1))
                if al_equal(hk, 3):
                    return xa_scan_pre_metas_loop(tail(forms), xa_scan_pre_mark_let_ann(mod1), instd, ngl, strict_p)
                elif al_truthy(hasg):
                    return xa_scan_pre_metas_loop(tail(forms), mod1, instd, ngl, strict_p)
                elif al_equal(hk, 2):
                    return xa_scan_pre_metas_loop(tail(forms), xa_scan_pre_mark_ho_strong(mod1), instd, ngl, strict_p)
                elif al_equal(hk, 1):
                    return xa_scan_pre_metas_loop(tail(forms), xa_scan_pre_mark_ho(mod1), instd, ngl, strict_p)
                else:
                    return xa_scan_pre_metas_loop(tail(forms), mod1, instd, ngl, strict_p)
            else:
                return xa_scan_pre_metas_loop(tail(forms), mod1, instd, ngl, strict_p)
        else:
            tt = xa_cmod_typtbl(mod)
            st = (None if (tt is None) else head(tail(tt)))
            hasg = (xa_sb_has_p(" ?has_gen", st) if (not (st is None)) else None)
            hasla = (xa_sb_has_p(" ?has_let_ann", st) if (not (st is None)) else None)
            if ((instd is None) and ((hasg is None) or (hasla is None))):
                hk = xa_scan_pre_ho_loop([cons(f, None)], 0, None)
                if al_equal(hk, 3):
                    return xa_scan_pre_metas_loop(tail(forms), xa_scan_pre_mark_let_ann(mod), instd, 0, strict_p)
                elif al_truthy(hasg):
                    return xa_scan_pre_metas_loop(tail(forms), mod, instd, 0, strict_p)
                elif al_equal(hk, 2):
                    return xa_scan_pre_metas_loop(tail(forms), xa_scan_pre_mark_ho_strong(mod), instd, 0, strict_p)
                elif al_equal(hk, 1):
                    return xa_scan_pre_metas_loop(tail(forms), xa_scan_pre_mark_ho(mod), instd, 0, strict_p)
                else:
                    return xa_scan_pre_metas_loop(tail(forms), mod, instd, 0, strict_p)
            else:
                return xa_scan_pre_metas_loop(tail(forms), mod, instd, 0, strict_p)

# Pre-pass populating struct/data metas, user-shadowed stdlib names, and `" ?has_gen"` before scanning signatures; the
# defmacro expander's scratch sandbox compile (`xa-macro-scratch-caps`) drops the host's `--strict-types`.
def xa_scan_pre_metas(forms, mod00):
    _chk = xa_check_strict_notc_conflict(mod00)
    cspec = xa_cmod_caps(mod00)
    mod = (
        xa_cmod_set_cflags(mod00, xa_cflags_drop_strict(xa_cmod_cflags(mod00)))
        if (al_truthy(xa_cmod_strict_types_p(mod00)) and
            al_truthy(xa_cmod_sandbox_p(mod00)) and
            pairp(cspec) and
            al_eq(head(cspec), sym("xa-macro-scratch")))
        else mod00
    )
    strict_p = xa_cmod_strict_types_p(mod)
    mod0 = (xa_scan_pre_mark_gen(mod) if al_truthy(strict_p) else mod)
    return xa_scan_pre_metas_loop(forms, xa_nt_scan_seed(forms, mod0), None, 0, strict_p)

# Returns `cflags` with slot 8 (`strict-tc`) cleared, preserving slots 0..7 and slots 9..11 (`mt-opts`, `acr-preempt`, fp-contract key).
def xa_cflags_drop_strict(cf):
    mt = xa_nth_safe(9, cf)
    acr = xa_nth_safe(10, cf)
    return xa_cflags_keep11(
        ([
            xa_nth_safe(0, cf),
            xa_nth_safe(1, cf),
            xa_nth_safe(2, cf),
            xa_nth_safe(3, cf),
            xa_nth_safe(4, cf),
            xa_nth_safe(5, cf),
            xa_nth_safe(6, cf),
            xa_nth_safe(7, cf),
            None,
            mt,
            acr
        ] if (not (acr is None)) else ([
            xa_nth_safe(0, cf),
            xa_nth_safe(1, cf),
            xa_nth_safe(2, cf),
            xa_nth_safe(3, cf),
            xa_nth_safe(4, cf),
            xa_nth_safe(5, cf),
            xa_nth_safe(6, cf),
            xa_nth_safe(7, cf),
            None,
            mt
        ] if (not (mt is None)) else [
            xa_nth_safe(0, cf),
            xa_nth_safe(1, cf),
            xa_nth_safe(2, cf),
            xa_nth_safe(3, cf),
            xa_nth_safe(4, cf),
            xa_nth_safe(5, cf),
            xa_nth_safe(6, cf),
            xa_nth_safe(7, cf)
        ])),
        cf
    )

# Full compiler scan entry point running pure/module/seeded-macro expansion before collecting functions and metadata.
def xa_scan_top_loop_if(forms, mod, ifm):
    _pchk = xa_check_pure_syntax(forms)
    _nchk = xa_mod_chk_nested_modimp(forms)
    mforms = (xa_expand_modules_if(forms, ifm) if al_truthy(xa_mod_has_forms_p(forms)) else forms)
    xforms = xa_expand_macros_seeded(mforms, ifm)
    return xa_scan_top_raw(xforms, xa_scan_pre_metas(xforms, mod))

# Whole-program compiler scan entry point expanding modules/macros and building the `xa-cmod` symbol/function tables.
def xa_scan_top_loop(forms, mod):
    return xa_scan_top_loop_if(forms, mod, None)

# Fast entry when FORMS is already the exact output of xa-prep-forms-opts /
# xa-prep-forms-with (pure-syntax, nested-modimp,
# module expansion, and macro expansion have already run).
def xa_scan_top_loop_pre(forms, mod):
    return xa_scan_top_raw(forms, xa_scan_pre_metas(forms, mod))

# Walks already-expanded top-level forms to register functions, exports, FFI declarations, and top-level expressions in `xa-cmod`.
def xa_scan_top_raw(forms, mod):
    if (forms is None):
        v = tail(tail(tail(mod)))
        ffi0 = xa_cmod_ffi(mod)
        mod0 = xa_cmod_with_v(
            mod,
            map_put(map_put(map_put(v, 1, reverse(al_at(v, 1))), 4, reverse(al_at(v, 4))), 16, reverse(al_at(v, 16)))
        )
        mod1 = (xa_cmod_set_ffi(mod0, cons(reverse(head(ffi0)), reverse(tail(ffi0)))) if pairp(ffi0) else mod0)
        return xa_scan_finish_pending_contracts(mod1)
    else:
        rw = xa_scan_cb_rewrite_top(head(forms))
        if (not (tail(rw) is None)):
            return xa_scan_top_raw(cons(head(rw), tail(forms)), xa_scan_cb_note(tail(rw), mod))
        else:
            f = head(forms)
            rem = tail(forms)
            if (pairp(f) and
                (al_equal(head(f), sym("__xa_struct_meta")) or
                    al_equal(head(f), sym("__xa_type_meta")) or
                    al_equal(head(f), sym("__xa_mod_priv_meta")) or
                    al_equal(head(f), sym("__xa_std_begin")) or
                    al_equal(head(f), sym("__xa_std_end")) or
                    al_equal(head(f), sym("__xa_newtype_meta")))):
                return xa_scan_top_raw(rem, mod)
            elif (pairp(f) and al_equal(head(f), sym("__xa_data_meta"))):
                return xa_scan_top_raw(rem, mod)
            elif (pairp(f) and al_equal(head(f), sym("__xa_mod_top"))):
                return xa_scan_top_raw(cons(nth(2, f), rem), mod)
            elif (pairp(f) and al_equal(head(f), sym("defun"))):
                return xa_scan_defun(f, None, rem, mod)
            elif (pairp(f) and al_equal(head(f), sym("defun-local"))):
                return xa_scan_defun(f, True, rem, mod)
            elif (pairp(f) and al_equal(head(f), sym("export"))):
                return xa_scan_export(tail(f), rem, mod)
            elif (pairp(f) and al_equal(head(f), sym("extern-c"))):
                return xa_scan_extern_c(f, rem, mod)
            elif (pairp(f) and al_equal(head(f), sym("export-c"))):
                return xa_scan_export_c(f, rem, mod)
            elif (pairp(f) and al_equal(head(f), sym("defvar"))):
                return xa_scan_defvar(f, rem, mod)
            else:
                f1 = xa_ref_lower_asserts(f, xa_cmod_contracts_p(mod))
                v = tail(tail(tail(mod)))
                mod2 = xa_cmod_with_v(mod, map_put(v, 4, cons(f1, al_at(v, 4))))
                return xa_scan_top_raw(rem, mod2)

# Zero-allocation spine-walking step for `xa-scan-has-ffi-cb-p`, pushing only nested compound subforms.
def xa_scan_ffi_cb_spine(e, stk):
    if pairp(e):
        a = head(e)
        return xa_scan_ffi_cb_spine(tail(e), (cons(a, stk) if pairp(a) else stk))
    else:
        return xa_scan_has_ffi_cb_p(stk)

# Fast explicit-stack predicate testing whether any raw `(ffi-callback ...)` form occurs outside quoted data.
def xa_scan_has_ffi_cb_p(stk):
    if (stk is None):
        return None
    else:
        e = head(stk)
        rem = tail(stk)
        if (pairp(e) is None):
            return xa_scan_has_ffi_cb_p(rem)
        else:
            hd = head(e)
            if symbolp(hd):
                if (al_eq(hd, sym("quote")) or al_eq(hd, sym("__xa_vec_lit"))):
                    return xa_scan_has_ffi_cb_p(rem)
                elif al_eq(hd, sym("ffi-callback")):
                    return True
                else:
                    s = str(hd)
                    n = al_len(s)
                    if ((n > 0) and al_truthy(xa_str_has_upper_p(s, 0, n))):
                        low = string_downcase(s)
                        if (al_equal(low, "quote") or al_equal(low, "__xa_vec_lit")):
                            return xa_scan_has_ffi_cb_p(rem)
                        elif al_equal(low, "ffi-callback"):
                            return True
                        else:
                            return xa_scan_ffi_cb_spine(tail(e), rem)
                    else:
                        return xa_scan_ffi_cb_spine(tail(e), rem)
            elif pairp(hd):
                return xa_scan_ffi_cb_spine(tail(e), cons(hd, rem))
            else:
                return xa_scan_ffi_cb_spine(tail(e), rem)

# Rewrites raw `(ffi-callback ...)` forms in the code of top-level form `f` into opaque `__xa_ffi_cb` forms,
# returning `(new-form . callback-target-names)` (names nil when nothing was rewritten).
def xa_scan_cb_rewrite_top(f):
    if (pairp(f) is None):
        return cons(f, None)
    elif ((al_eq(head(f), sym("defun")) or al_eq(head(f), sym("defun-local"))) and
        pairp(tail(f)) and
        pairp(tail(tail(f)))):
        bd = tail(tail(tail(f)))
        if (xa_scan_has_ffi_cb_p(bd) is None):
            return cons(f, None)
        else:
            r = xa_ffi_cb_rewrite_body(bd)
            if (tail(r) is None):
                return cons(f, None)
            else:
                return cons(cons(head(f), cons(nth(1, f), cons(nth(2, f), head(r)))), tail(r))
    elif (al_eq(head(f), sym("extern-c")) or
        al_eq(head(f), sym("export-c")) or
        al_eq(head(f), sym("export")) or
        al_eq(head(f), sym("__xa_struct_meta")) or
        al_eq(head(f), sym("__xa_type_meta")) or
        al_eq(head(f), sym("__xa_data_meta")) or
        al_eq(head(f), sym("__xa_newtype_meta")) or
        al_eq(head(f), sym("__xa_mod_priv_meta")) or
        al_eq(head(f), sym("__xa_std_begin")) or
        al_eq(head(f), sym("__xa_std_end"))):
        return cons(f, None)
    elif al_eq(head(f), sym("__xa_mod_top")):
        return cons(f, None)
    else:
        if (xa_scan_has_ffi_cb_p([f]) is None):
            return cons(f, None)
        else:
            r = xa_ffi_cb_rewrite_body([f])
            if (tail(r) is None):
                return cons(f, None)
            else:
                return cons(head(head(r)), tail(r))

# Records callback target functions as export roots (kept by tree shaking, excluded from closed-world rewrites)
# and sets the `" ?ffi_cb_used"` marker in `stypes` so callback collection can skip callback-free modules.
def xa_scan_cb_note(afns, mod):
    v = tail(tail(tail(mod)))
    mod1 = xa_cmod_with_v(mod, map_put(v, 16, xa_rev_prepend(afns, al_at(v, 16))))
    tt = xa_cmod_typtbl(mod1)
    ft = (None if (tt is None) else head(tt))
    st = (None if (tt is None) else head(tail(tt)))
    return xa_cmod_set_typtbl(mod1, [ft, xa_sb_put(" ?ffi_cb_used", True, st)])

# Maps FFI parameter descriptors `((name . ffi-ty) ...)` into normalized gradual parameter types for `ftypes`.
def xa_scan_ffi_param_norms(ps, acc):
    if (ps is None):
        return reverse(acc)
    else:
        return xa_scan_ffi_param_norms(tail(ps), cons(xa_ffi_type_to_alien_norm(tail(head(ps))), acc))

# Parses and registers a top-level `(extern-c ...)` declaration in `xa-cmod`'s FFI list, `ftypes`, and `stypes`.
def xa_scan_extern_c(f, rem, mod):
    decl = xa_ffi_parse_extern(f)
    anm = xa_ffi_ext_alien_name(decl)
    ps = xa_ffi_ext_params(decl)
    rty = xa_ffi_ext_ret(decl)
    ffi0 = xa_cmod_ffi(mod)
    exts0 = (head(ffi0) if pairp(ffi0) else None)
    exps0 = (tail(ffi0) if pairp(ffi0) else None)
    mod1 = xa_cmod_set_ffi(mod, cons(cons(decl, exts0), exps0))
    pnorms = xa_scan_ffi_param_norms(ps, None)
    rnorm = xa_ffi_type_to_alien_norm(rty)
    mod2 = xa_scan_record_fntype(anm, pnorms, rnorm, True, mod1)
    tt = xa_cmod_typtbl(mod2)
    ft = (None if (tt is None) else head(tt))
    __th_1 = (None if (tt is None) else head(tail(tt)))
    __th_2 = xa_sb_put(" ?has_extern_c", True, __th_1)
    __th_3 = xa_sb_put((" ?extern_c:" + anm), True, __th_2)
    __th_4 = [ft, __th_3]
    __th_5 = xa_cmod_set_typtbl(mod2, __th_4)
    return xa_scan_top_raw(rem, __th_5)

# Parses and registers a top-level `(export-c ...)` declaration in `xa-cmod`'s FFI list and export roots.
def xa_scan_export_c(f, rem, mod):
    decl = xa_ffi_parse_export(f)
    afn = xa_ffi_exp_alien_fn(decl)
    ffi0 = xa_cmod_ffi(mod)
    exts0 = (head(ffi0) if pairp(ffi0) else None)
    exps0 = (tail(ffi0) if pairp(ffi0) else None)
    mod1 = xa_cmod_set_ffi(mod, cons(exts0, cons(decl, exps0)))
    v = tail(tail(tail(mod1)))
    mod2 = xa_cmod_with_v(mod1, map_put(v, 16, cons(afn, al_at(v, 16))))
    return xa_scan_top_raw(rem, mod2)

# Maps each ADT variant's integer discriminant tag under `"datatag:<tag>"` in `stypes` for type inference.
def xa_scan_data_put_tags(vmeta, tkey, st):
    if (vmeta is None):
        return st
    else:
        tagk = nth(1, head(vmeta))
        return xa_scan_data_put_tags(tail(vmeta), tkey, xa_sb_put(("datatag:" + str(tagk)), tkey, st))

# Appends symbols from an `(export ...)` form into `xa-cmod`'s export list (slot 16).
def xa_scan_export(syms, rem, mod):
    if (syms is None):
        return xa_scan_top_raw(rem, mod)
    else:
        sname = str(head(syms))
        v = tail(tail(tail(mod)))
        mod2 = xa_cmod_with_v(mod, map_put(v, 16, cons(sname, al_at(v, 16))))
        return xa_scan_export(tail(syms), rem, mod2)

# Parses bare, typed `(x T)`, and refined `(x T pred)` `defun` parameters under an optional function `tpset`
# into names, normalized types, preds, and raw types.
def xa_parse_typed_params_tp(ps, stypes, tpset, nacc, tacc, reqacc, rawacc, hastyp):
    if (ps is None):
        return [reverse(nacc), reverse(tacc), hastyp, reverse(reqacc), reverse(rawacc)]
    else:
        p = head(ps)
        if pairp(p):
            if ((xa_asm_proper_list_p(p) is None) or (symbolp(head(p)) is None) or (pairp(tail(p)) is None)):
                raise RuntimeError("Invalid parameter specification")
            else:
                nm = head(p)
                rawt = nth(1, p)
                _vchk = xa_chk_not_values_type(rawt)
                tp = xa_norm_type_val_in(rawt, stypes, True, tpset, True)
                tl2 = tail(tail(p))
                if (tl2 is None):
                    return xa_parse_typed_params_tp(tail(ps), stypes, tpset, cons(nm, nacc), cons(tp, tacc), reqacc, cons(rawt, rawacc), (hastyp if al_truthy(hastyp) else al_bool((not al_equal(tp, 0)))))
                elif (pairp(tl2) and (tail(tl2) is None)):
                    return xa_parse_typed_params_tp(tail(ps), stypes, tpset, cons(nm, nacc), cons(tp, tacc), cons(head(tl2), reqacc), cons(rawt, rawacc), (hastyp if al_truthy(hastyp) else al_bool((not al_equal(tp, 0)))))
                else:
                    raise RuntimeError("Invalid parameter specification")
        elif al_truthy(xa_rest_marker_p(p)):
            _rok = xa_chk_rest_tail_type(tail(ps))
            return xa_parse_typed_params_tp(tail(ps), stypes, tpset, nacc, tacc, reqacc, rawacc, hastyp)
        else:
            return xa_parse_typed_params_tp(tail(ps), stypes, tpset, cons(p, nacc), cons(0, tacc), reqacc, cons(None, rawacc), hastyp)

# Stores or clears a function's normalized `(param-types . ret-type)` signature in `xa-cmod`'s gradual type table.
def xa_scan_record_fntype(fname, ptypes, rtype, hastyp, mod):
    tt = xa_cmod_typtbl(mod)
    ft = (None if (tt is None) else head(tt))
    st = (None if (tt is None) else head(tail(tt)))
    if (al_truthy(hastyp) or (not al_equal(rtype, 0))):
        return xa_cmod_set_typtbl(mod, [xa_sb_put(fname, cons(ptypes, rtype), ft), st])
    elif ((not (ft is None)) and (not (xa_sb_get(fname, ft) is None))):
        return xa_cmod_set_typtbl(mod, [xa_sb_put(fname, cons(ptypes, 0), ft), st])
    else:
        return mod

# Records the 0-based `&rest` marker position of a variadic function under `" ?rest:<name>"` and marks
# `" ?has_gen"` so its raw signature is kept and the precise checker drives its call sites, plus
# `" ?has_rest"` so `xa-rest-any-p` lets every later `&rest` lookup run. A later non-variadic
# redefinition of the same name clears the entry instead of leaving the stale one behind, so the
# redefinition's call sites stop packing a rest list the new parameter list has no slot for.
def xa_scan_record_rest(fname, rawps, mod):
    ridx = xa_rest_marker_idx(rawps, 0)
    tt = xa_cmod_typtbl(mod)
    ft = (None if (tt is None) else head(tt))
    st = (None if (tt is None) else head(tail(tt)))
    if (ridx >= 0):
        __th_1 = st
        __th_2 = xa_sb_put((" ?rest:" + fname), ridx, __th_1)
        __th_3 = xa_sb_put(" ?has_gen", True, __th_2)
        __th_4 = xa_sb_put(" ?has_rest", True, __th_3)
        __th_5 = [ft, __th_4]
        return xa_cmod_set_typtbl(mod, __th_5)
    elif (al_truthy(xa_rest_any_p(st)) and al_truthy(xa_sb_has_p((" ?rest:" + fname), st))):
        return xa_cmod_set_typtbl(mod, [ft, map_del(st, (" ?rest:" + fname))])
    else:
        return mod

# True when a module's struct table may hold a `" ?rest:<name>"` entry: the scanner recorded a variadic
# definition (`" ?has_rest"`) or an imported variadic sibling was registered (`" ?rest_ext"`). Without either,
# the `&rest` lookups are skipped, so a module without `&rest` builds no `" ?rest:"` key strings at all.
def xa_rest_any_p(st):
    return al_or(xa_sb_has_p(" ?has_rest", st), lambda: xa_sb_has_p(" ?rest_ext", st))

# Records un-erased raw parameter/return types under `" ?gfn:<name>"` when the module defines generic structs, ADTs, or functions.
def xa_scan_record_raw_fntype(fname, rawptypes, rawrtype, hasret, mod):
    tt = xa_cmod_typtbl(mod)
    ft = (None if (tt is None) else head(tt))
    st = (None if (tt is None) else head(tail(tt)))
    if ((st is None) or (xa_sb_get(" ?has_gen", st) is None)):
        return mod
    else:
        nst = xa_sb_put((" ?gfn:" + fname), cons(rawptypes, (rawrtype if al_truthy(hasret) else None)), st)
        return xa_cmod_set_typtbl(mod, [ft, nst])

# Records explicit function-level type parameters under `" ?gfntp:<name>"` and marks `" ?has_gen"` in `stypes`.
def xa_scan_record_fntparams(fname, fntparams, mod):
    if (fntparams is None):
        return mod
    else:
        tt = xa_cmod_typtbl(mod)
        ft = (None if (tt is None) else head(tt))
        __th_1 = (None if (tt is None) else head(tail(tt)))
        __th_2 = xa_sb_put((" ?gfntp:" + fname), fntparams, __th_1)
        __th_3 = xa_sb_put(" ?has_gen", True, __th_2)
        __th_4 = [ft, __th_3]
        return xa_cmod_set_typtbl(mod, __th_4)

# Extracts per-parameter uniqueness slots from a `defun` parameter list for affine ownership checking: a base string
# for `!T`, `(bor . base)` for a `&T` borrow (Wave-T18), else nil.
def xa_parse_param_uniques(ps, uacc, hasu):
    if (ps is None):
        return cons(reverse(uacc), hasu)
    else:
        p = head(ps)
        if (pairp(p) and pairp(tail(p))):
            rawt = nth(1, p)
            slot = xa_bor_param_slot(rawt)
            return xa_parse_param_uniques(tail(ps), cons(slot, uacc), (hasu if al_truthy(hasu) else al_bool((not (slot is None)))))
        else:
            return xa_parse_param_uniques(tail(ps), cons(None, uacc), hasu)

# Records a function's uniqueness signature in `utbl` (marking `?has_uniq` when used) and its capability
# spec in `fncaps`.
def xa_scan_record_fnmeta(fname, paramu, runiq, cspec, mod):
    haspu = head(paramu)
    hasu = (haspu if al_truthy(haspu) else al_bool((not (runiq is None))))
    uval = (cons(tail(paramu), runiq) if al_truthy(hasu) else None)
    ut0 = xa_sb_put(fname, uval, xa_cmod_utbl(mod))
    low = string_downcase(fname)
    ut1 = (ut0 if al_equal(low, fname) else xa_sb_put(low, uval, ut0))
    ut2 = (ut1 if al_truthy(xa_sb_has_p(" ?saw_fnmeta", ut1)) else xa_sb_put(" ?saw_fnmeta", True, ut1))
    ut3 = (
        xa_sb_put(" ?has_uniq", True, ut2)
        if (al_truthy(hasu) and (xa_sb_has_p(" ?has_uniq", ut2) is None))
        else ut2
    )
    ut4 = (
        xa_sb_put(" ?uq_pfns", cons(fname, xa_sb_get_val(" ?uq_pfns", ut3)), ut3)
        if al_truthy(haspu)
        else ut3
    )
    mod1 = xa_cmod_set_utbl(mod, ut4)
    return xa_cmod_set_fncaps(mod1, xa_sb_put(fname, cspec, xa_cmod_fncaps(mod1)))

# The inferred type describes the primary value independently of its arity.
# Returns the declared multi-value return count for a function from `cflags` slot 5, or nil if single/undeclared.
def xa_cmod_declared_retcnt(fname, mod):
    return xa_sb_get_val(fname, xa_nth_safe(5, xa_cmod_cflags(mod)))

# Explicit-stack validator checking that every `(fn (A ...) R eff)` and effect-list type argument inside `stk`
# only references effect variables declared in `effset`.
def xa_validate_fn_type_effs(stk, effset):
    if (stk is None):
        return True
    else:
        x = head(stk)
        rem = tail(stk)
        if (pairp(x) and al_truthy(xa_asm_proper_list_p(x)) and symbolp(head(x))):
            hs = string_downcase(str(head(x)))
            args = tail(x)
            if (al_equal(hs, "fn") and
                al_equal(xa_list_len(args), 3) and
                al_truthy(xa_asm_proper_list_p(head(args)))):
                _eok = xa_parse_fn_type_eff(nth(2, args), effset, True)
                return xa_validate_fn_type_effs(xa_rev_prepend(head(args), cons(nth(1, args), rem)), effset)
            elif (al_equal(hs, "fn") and
                al_equal(xa_list_len(args), 2) and
                al_truthy(xa_asm_proper_list_p(head(args)))):
                return xa_validate_fn_type_effs(xa_rev_prepend(head(args), cons(nth(1, args), rem)), effset)
            elif al_truthy(xa_eff_list_targ_p(x)):
                _eok = xa_parse_fn_type_eff(x, effset, True)
                return xa_validate_fn_type_effs(rem, effset)
            else:
                return xa_validate_fn_type_effs(xa_rev_prepend(args, rem), effset)
        else:
            ev = xa_eff_token_name(x)
            if (stringp(ev) and ((effset is None) or (xa_sb_has_p(ev, effset) is None))):
                raise RuntimeError(("Capability error: undeclared effect variable !" + ev))
            else:
                return xa_validate_fn_type_effs(rem, effset)

# Validates that a `struct`/`data`/`type` body only mentions effect variables its header declares,
# rejecting a stray `!e` in a field, variant, or alias type with the same error a `def` signature raises.
def xa_validate_tdecl_effs(rawts, effparams):
    return xa_validate_fn_type_effs(rawts, (None if (effparams is None) else xa_str_list_to_avl(effparams, None)))

# Records function-level effect parameters (` ?gfneff:`) and declared effect-var caps (` ?fneffdecl:`) in `stypes`.
def xa_scan_record_fneff(fname, fneffparams, fneffdecl, mod):
    if ((fneffparams is None) and (fneffdecl is None)):
        return mod
    else:
        tt = xa_cmod_typtbl(mod)
        ft = (None if (tt is None) else head(tt))
        st0 = (None if (tt is None) else head(tail(tt)))
        st1 = (
            st0
            if (fneffparams is None)
            else xa_sb_put(" ?has_gen", True, xa_sb_put((" ?gfneff:" + fname), fneffparams, st0))
        )
        st2 = (
            st1
            if (fneffdecl is None)
            else xa_sb_put(" ?has_fneffdecl", True, xa_sb_put((" ?fneffdecl:" + fname), fneffdecl, st1))
        )
        return xa_cmod_set_typtbl(mod, [ft, st2])

# Records raw parameter and return type annotations under `" ?ffi_raw:<name>"` in `stypes` for exact `export-c` checking.
def xa_scan_record_ffi_raw_fntype(fname, rawptypes, rawrtype, hasret, mod):
    tt = xa_cmod_typtbl(mod)
    ft = (None if (tt is None) else head(tt))
    __th_1 = (None if (tt is None) else head(tail(tt)))
    __th_2 = xa_sb_put(
        (" ?ffi_raw:" + fname),
        cons(rawptypes, (rawrtype if al_truthy(hasret) else None)),
        __th_1
    )
    __th_3 = [ft, __th_2]
    return xa_cmod_set_typtbl(mod, __th_3)

# Records a function's declared `values` return arity in `cflags` slot 5 while preserving slots 6..9 (`no-tc`, `pend`, `strict-tc`, `mt-opts`) and slot 11.
def xa_scan_record_declared_retcnt(fname, hasret, rawret, mod):
    cf = xa_cmod_cflags(mod)
    declared = xa_nth_safe(5, cf)
    pend = xa_nth_safe(7, cf)
    strict = xa_nth_safe(8, cf)
    mt = xa_nth_safe(9, cf)
    if ((hasret is None) and (not al_truthy(xa_sb_has_p(fname, declared)))):
        return mod
    else:
        arity = (xa_air_l_ret_count_from_type(rawret) if al_truthy(hasret) else None)
        updated = xa_sb_put(fname, arity, declared)
        ncf = ([
            xa_nth_safe(0, cf),
            xa_nth_safe(1, cf),
            xa_nth_safe(2, cf),
            xa_nth_safe(3, cf),
            None,
            updated,
            xa_nth_safe(6, cf),
            pend,
            strict,
            mt
        ] if (not (mt is None)) else ([
            xa_nth_safe(0, cf),
            xa_nth_safe(1, cf),
            xa_nth_safe(2, cf),
            xa_nth_safe(3, cf),
            None,
            updated,
            xa_nth_safe(6, cf),
            pend,
            strict
        ] if (not (strict is None)) else ([
            xa_nth_safe(0, cf),
            xa_nth_safe(1, cf),
            xa_nth_safe(2, cf),
            xa_nth_safe(3, cf),
            None,
            updated,
            xa_nth_safe(6, cf),
            pend
        ] if (not (pend is None)) else [
            xa_nth_safe(0, cf),
            xa_nth_safe(1, cf),
            xa_nth_safe(2, cf),
            xa_nth_safe(3, cf),
            None,
            updated,
            xa_nth_safe(6, cf)
        ])))
        return xa_cmod_set_cflags(mod, xa_cflags_keep11(ncf, cf))

# Records or clears a deferred multi-value `ensures` contract spec in `cflags` slot 7 while preserving slots 8..9 (`strict-tc`, `mt-opts`) and slot 11.
def xa_scan_record_pending_contract(fname, spec, mod):
    cf = xa_cmod_cflags(mod)
    pend = xa_nth_safe(7, cf)
    strict = xa_nth_safe(8, cf)
    mt = xa_nth_safe(9, cf)
    if ((spec is None) and ((pend is None) or (not al_truthy(xa_sb_has_p(fname, pend))))):
        return mod
    else:
        updated = xa_sb_put(fname, spec, pend)
        return xa_cmod_set_cflags(
            mod,
            xa_cflags_keep11(
                ([
                    xa_nth_safe(0, cf),
                    xa_nth_safe(1, cf),
                    xa_nth_safe(2, cf),
                    xa_nth_safe(3, cf),
                    xa_nth_safe(4, cf),
                    xa_nth_safe(5, cf),
                    xa_nth_safe(6, cf),
                    updated,
                    strict,
                    mt
                ] if (not (mt is None)) else ([
                    xa_nth_safe(0, cf),
                    xa_nth_safe(1, cf),
                    xa_nth_safe(2, cf),
                    xa_nth_safe(3, cf),
                    xa_nth_safe(4, cf),
                    xa_nth_safe(5, cf),
                    xa_nth_safe(6, cf),
                    updated,
                    strict
                ] if (not (strict is None)) else [
                    xa_nth_safe(0, cf),
                    xa_nth_safe(1, cf),
                    xa_nth_safe(2, cf),
                    xa_nth_safe(3, cf),
                    xa_nth_safe(4, cf),
                    xa_nth_safe(5, cf),
                    xa_nth_safe(6, cf),
                    updated
                ])),
                cf
            )
        )

# Builds AIR return-arity definition records from scanned module functions for deferred multi-value contract wrapping.
def xa_contract_retcnt_defs(names, funs, declarations, acc):
    if (names is None):
        return acc
    else:
        name = head(names)
        fn = xa_sb_get_val(name, funs)
        body = nth(3, fn)
        extern_p = al_bool((body is None))
        params = xa_be_leaf_sp_ty_list(nth(2, fn), None)
        scalar_p = al_equal(xa_sb_get_val(name, declarations), 1)
        arity = (-1 if (al_truthy(extern_p) and (not al_truthy(scalar_p))) else 1)
        item = [
            name,
            None,
            arity,
            0,
            body,
            None,
            None,
            None,
            (extern_p if al_truthy(extern_p) else scalar_p),
            params
        ]
        return xa_contract_retcnt_defs(tail(names), funs, declarations, cons(item, acc))

# Wrap deferred `ensures` after all ownership signatures and return counts are known.
def xa_wrap_pending_contracts_loop(names, pend, counts, declarations, state, funs):
    if (names is None):
        return funs
    else:
        fname = head(names)
        spec = xa_sb_get_val(fname, pend)
        if (spec is None):
            return xa_wrap_pending_contracts_loop(tail(names), pend, counts, declarations, state, funs)
        else:
            frec = xa_sb_get_val(fname, funs)
            params = nth(2, frec)
            real_body = nth(3, frec)
            decl = xa_sb_get_val(fname, declarations)
            inf_rc = xa_air_l_retcnt_capacity(xa_air_l_infer_fn_retcnt(real_body, xa_be_leaf_sp_ty_list(params, None), counts))
            retcnt = (1 if al_equal(decl, 1) else (decl if ((not (decl is None)) and (decl > inf_rc)) else inf_rc))
            enss = nth(1, spec)
            results = xa_contract_result_names((8 if (retcnt > 8) else retcnt), 0, None)
            copies = xa_cc_copy_binds(fname, params, nth(3, spec), enss, real_body, results, state)
            wbody = xa_wrap_contracts_mv_uq(
                fname,
                nth(0, spec),
                enss,
                nth(2, spec),
                real_body,
                retcnt,
                copies,
                nth(4, spec)
            )
            nfrec = [nth(0, frec), nth(1, frec), params, wbody]
            return xa_wrap_pending_contracts_loop(tail(names), pend, counts, declarations, state, xa_sb_put(fname, nfrec, funs))

# Wraps deferred `ensures` contracts once all module functions and return declarations are scanned, clearing slot 7 and preserving slot 8 (`strict-tc`) and slot 11.
def xa_scan_finish_pending_contracts(mod):
    cf = xa_cmod_cflags(mod)
    pend = xa_nth_safe(7, cf)
    strict = xa_nth_safe(8, cf)
    if (pend is None):
        return mod
    else:
        funs = xa_cmod_xcmfuns(mod)
        names = xa_cmod_xcmfunord(mod)
        declarations = xa_nth_safe(5, cf)
        defs = xa_contract_retcnt_defs(names, funs, declarations, None)
        seed = xa_air_l_fnsigs_to_retmap_defs(defs, {})
        counts = xa_air_l_retcnt_fp_loop(defs, seed, al_wrap((xa_list_len(defs) + 2)))
        globs = xa_cmod_xcmglobs(mod)
        utbl = xa_uq_build_tbl(funs, xa_cmod_utbl(mod), globs)
        stypes = nth(1, xa_cmod_typtbl(mod))
        nfuns = xa_wrap_pending_contracts_loop(names, pend, counts, declarations, [funs, utbl, globs, stypes], funs)
        v = tail(tail(tail(mod)))
        mod1 = xa_cmod_with_v(mod, map_put(v, 0, nfuns))
        return xa_cmod_set_cflags(
            mod1,
            xa_cflags_keep11(
                (
                    [
                        xa_nth_safe(0, cf),
                        xa_nth_safe(1, cf),
                        xa_nth_safe(2, cf),
                        xa_nth_safe(3, cf),
                        xa_nth_safe(4, cf),
                        declarations,
                        xa_nth_safe(6, cf),
                        None,
                        strict
                    ]
                    if (not (strict is None))
                    else [
                        xa_nth_safe(0, cf),
                        xa_nth_safe(1, cf),
                        xa_nth_safe(2, cf),
                        xa_nth_safe(3, cf),
                        xa_nth_safe(4, cf),
                        declarations,
                        xa_nth_safe(6, cf)
                    ]
                ),
                cf
            )
        )

# Records pre-`-O2` compiler-generated raw-i64 struct accessors and constructors/updaters in `stypes` so
# downstream `-O2` body rewrites on user wrapper functions never drop 61-bit `i64` runtime guards.
def xa_scan_record_raw_i64_fn(fname, body, rtype, mod):
    isref = xa_typ_body_is_raw_i64_ref_p(body)
    isctor = (
        (
            xa_typ_body_is_raw_i64_ctor_p(body)
            if al_truthy(xa_typ_struct_all_i64_p(rtype, mod))
            else None
        )
        if (not al_truthy(isref))
        else None
    )
    tt = xa_cmod_typtbl(mod)
    ft = (None if (tt is None) else head(tt))
    st0 = (None if (tt is None) else head(tail(tt)))
    rk = (" ?ri64ref:" + fname)
    ck = (" ?ri64ctor:" + fname)
    if (al_truthy(isref) or al_truthy(isctor)):
        __th_1 = st0
        __th_2 = xa_sb_put(" ?ri64_tracked", True, __th_1)
        __th_3 = xa_sb_put(rk, (True if al_truthy(isref) else None), __th_2)
        __th_4 = xa_sb_put(ck, (True if al_truthy(isctor) else None), __th_3)
        __th_5 = [ft, __th_4]
        return xa_cmod_set_typtbl(mod, __th_5)
    elif ((not (st0 is None)) and (al_truthy(xa_sb_has_p(rk, st0)) or al_truthy(xa_sb_has_p(ck, st0)))):
        st1 = (xa_sb_put(rk, None, st0) if al_truthy(xa_sb_has_p(rk, st0)) else st0)
        st2 = (xa_sb_put(ck, None, st1) if al_truthy(xa_sb_has_p(ck, st1)) else st1)
        return xa_cmod_set_typtbl(mod, [ft, st2])
    else:
        return mod

# Register a function after validating its name, parameters, contracts, and capabilities.
def xa_scan_defun(f, isloc, rem, mod):
    hdr = nth(1, f)
    isgenfn = pairp(hdr)
    hinfo = (xa_parse_fn_hdr(hdr, "Function error") if al_truthy(isgenfn) else None)
    fname = (str(head(hdr)) if al_truthy(isgenfn) else str(hdr))
    _fok = (
        raise_err("Cannot define ffi-callback: it is a reserved form")
        if (al_num_eq(al_len(fname), 12) and al_equal(string_downcase(fname), "ffi-callback"))
        else True
    )
    fntparams = (nth(2, hinfo) if al_truthy(isgenfn) else None)
    fneffparams = (nth(3, hinfo) if al_truthy(isgenfn) else None)
    fntpset = (None if (fntparams is None) else xa_str_list_to_avl(fntparams, None))
    fneffset = (None if (fneffparams is None) else xa_str_list_to_avl(fneffparams, None))
    _sbok = (
        (
            lambda low:
                (raise_err("Sandbox forbids redefining stdlib/internal functions") if ((al_len(low) >= 5) and al_equal(al_sub(low, 0, 5), "__xa_")) else (raise_err("Sandbox forbids redefining stdlib/internal functions") if ((al_len(low) >= 7) and
                    (al_equal(al_sub(low, 0, 7), "xa-std-") or
                        ((al_len(low) >= 8) and al_equal(al_sub(low, 0, 8), "xa-pvec-"))) and
                    (not (xa_sb_get(fname, xa_cmod_xcmfuns(mod)) is None))) else True))
        )(string_downcase(fname))
        if al_truthy(xa_cmod_sandbox_p(mod))
        else True
    )
    tt0 = xa_cmod_typtbl(mod)
    stypes = (None if (tt0 is None) else head(tail(tt0)))
    pr = xa_parse_typed_params_tp(nth(2, f), stypes, fntpset, None, None, None, None, None)
    pu = xa_parse_param_uniques(nth(2, f), None, None)
    params = head(pr)
    ptypes = nth(1, pr)
    hastyp = nth(2, pr)
    preqs = nth(3, pr)
    rawptypes = nth(4, pr)
    sig = xa_split_defun_sig(tail(tail(tail(f))))
    retsp = (
        xa_split_ret_refinement_tp(nth(1, sig), stypes, True, fntpset)
        if al_truthy(head(sig))
        else cons(None, None)
    )
    rawret = head(retsp)
    retpred = tail(retsp)
    rtype = (xa_norm_type_val_in(rawret, stypes, True, fntpset, True) if al_truthy(head(sig)) else 0)
    _lin = xa_vlin_check_signature(params, ptypes, rtype, rawptypes, rawret)
    _effok = (
        xa_validate_fn_type_effs((cons(rawret, rawptypes) if al_truthy(head(sig)) else rawptypes), fneffset)
        if (al_truthy(hastyp) or al_truthy(head(sig)) or al_truthy(xa_air_l_has_nonnil_p(rawptypes)))
        else True
    )
    runiq = (
        xa_type_unique_base(rawret)
        if (al_truthy(head(sig)) and al_truthy(xa_type_is_unique_p(rawret)))
        else None
    )
    _bret = (xa_bor_chk_not_here(rawret) if al_truthy(head(sig)) else True)
    cres = (xa_parse_fn_cap_spec_in(nth(3, sig), fneffset) if al_truthy(nth(2, sig)) else None)
    cspec = (None if (cres is None) else nth(0, cres))
    fneffdecl = (None if (cres is None) else nth(1, cres))
    cr = xa_split_defun_contracts(nth(4, sig), None, None, None)
    ccp = xa_cmod_contracts_p(mod)
    reqs = xa_ref_lower_assert_list(xa_append_fast(preqs, head(cr)), ccp, None)
    enss = xa_ref_lower_assert_list(
        (nth(1, cr) if (retpred is None) else cons(retpred, nth(1, cr))),
        ccp,
        None
    )
    decs = xa_ref_lower_assert_list(nth(2, cr), ccp, None)
    real_body = xa_ref_lower_asserts(nth(3, cr), ccp)
    hascon = (
        al_bool((not (reqs is None))) or
        (al_bool((not (enss is None))) or al_bool((not (decs is None))))
    )
    decl_rc = (xa_air_l_ret_count_from_type(rawret) if al_truthy(head(sig)) else None)
    puniq = (head(pu) if al_truthy(tail(pu)) else None)
    defer_ens = (
        (
            (puniq if al_truthy(puniq) else al_bool((not al_equal(decl_rc, 1))))
            if (not (enss is None))
            else None
        )
        if al_truthy(xa_cmod_contracts_p(mod))
        else None
    )
    body = (
        xa_wrap_contracts_mv_uq(fname, reqs, enss, decs, real_body, 1, None, runiq)
        if (al_truthy(xa_cmod_contracts_p(mod)) and al_truthy(hascon) and (defer_ens is None))
        else real_body
    )
    arity = (xa_list_len(params) if (xa_rest_marker_idx(params, 0) < 0) else -1)
    v0 = tail(tail(tail(mod)))
    isnew = al_bool((xa_sb_get(fname, al_at(v0, 0)) is None))
    nlocs = xa_scan_defun_locflag(fname, isloc, al_at(v0, 15))
    mod0a0 = xa_cmod_with_v(mod, map_put(v0, 15, nlocs))
    mod0a = (
        xa_scan_record_fntype(fname, ptypes, rtype, hastyp, mod0a0)
        if ((isnew is None) or al_truthy(hastyp) or (not al_equal(rtype, 0)))
        else mod0a0
    )
    mod0r = (
        mod0a
        if (al_truthy(isnew) and al_equal(rtype, 0))
        else xa_scan_record_raw_i64_fn(fname, real_body, rtype, mod0a)
    )
    mod0gt = (
        mod0r
        if (al_truthy(isnew) and (fntparams is None))
        else xa_scan_record_fntparams(fname, fntparams, mod0r)
    )
    mod0g = (
        mod0gt
        if (al_truthy(isnew) and (fneffparams is None) and (fneffdecl is None))
        else xa_scan_record_fneff(fname, fneffparams, fneffdecl, mod0gt)
    )
    mod0gr = xa_scan_record_rest(fname, nth(2, f), mod0g)
    mod0b = xa_scan_record_raw_fntype(fname, rawptypes, rawret, head(sig), mod0gr)
    mod0f = (
        xa_scan_record_ffi_raw_fntype(fname, rawptypes, rawret, head(sig), mod0b)
        if (al_truthy(hastyp) or al_truthy(head(sig)))
        else mod0b
    )
    mod0t = (
        mod0f
        if (al_truthy(isnew) and (head(sig) is None))
        else xa_scan_record_declared_retcnt(fname, head(sig), rawret, mod0f)
    )
    mod0p = (
        mod0t
        if (al_truthy(isnew) and (defer_ens is None))
        else xa_scan_record_pending_contract(fname, ([reqs, enss, decs, puniq, runiq] if al_truthy(defer_ens) else None), mod0t)
    )
    mod0 = xa_scan_record_fnmeta(fname, cons(tail(pu), head(pu)), runiq, cspec, mod0p)
    hit = xa_sb_get(fname, xa_cmod_xcmfuns(mod0))
    if (al_bool((hit is None)) is None):
        return xa_scan_defun_update(fname, tail(hit), arity, params, body, rem, mod0)
    else:
        pair = xa_cmod_next_id(mod0)
        fid = head(pair)
        mod2 = tail(pair)
        rec = [fid, arity, params, body]
        v2 = tail(tail(tail(mod2)))
        nfuns = xa_sb_put(fname, rec, al_at(v2, 0))
        __th_1 = 1
        __th_2 = al_at(v2, __th_1)
        __th_3 = cons(fname, __th_2)
        __th_4 = map_put(map_put(v2, 0, nfuns), 1, __th_3)
        __th_5 = xa_cmod_with_v(mod2, __th_4)
        return xa_scan_top_raw(rem, __th_5)

# Updates the module's local-function visibility table (`xcmlocals`) for `defun` vs `defun-local`.
def xa_scan_defun_locflag(fname, isloc, locs):
    if al_truthy(isloc):
        return xa_sb_put(fname, True, locs)
    else:
        return xa_sb_put(fname, None, locs)

# Updates an already-registered function's arity, params, and body in place while preserving its assigned function id.
def xa_scan_defun_update(fname, oldrec, arity, params, body, rem, mod):
    fid = head(oldrec)
    rec = [fid, arity, params, body]
    v = tail(tail(tail(mod)))
    __th_1 = 0
    __th_2 = al_at(v, __th_1)
    __th_3 = xa_sb_put(fname, rec, __th_2)
    __th_4 = map_put(v, 0, __th_3)
    __th_5 = xa_cmod_with_v(mod, __th_4)
    return xa_scan_top_raw(rem, __th_5)

# Rejects `defvar` during top-level scanning because Alien enforces strict purity.
def xa_scan_defvar(f, rem, mod):
    raise RuntimeError("Pure error: Alien is strictly pure; defvar is not supported")

# Inserts a list of symbols (by string name) into a lexical-binding AVL set.
def xa_sym_set_add_list(syms, set_2):
    if (syms is None):
        return set_2
    else:
        nm = str(head(syms))
        return xa_sym_set_add_list(tail(syms), xa_avl_put(nm, True, set_2))

# Extracts the ordered list of variable symbols from a `let`/`let*` binding list.
def xa_let_bind_names(bnds, acc):
    if (bnds is None):
        return reverse(acc)
    else:
        b = head(bnds)
        return xa_let_bind_names(tail(bnds), cons(head(b), acc))

# Pushes expressions paired with their active lexical bound-var set onto an explicit analysis stack.
def xa_push_exprs_with(bnd, stk, xs):
    if (xs is None):
        return stk
    else:
        item = cons(head(xs), bnd)
        return xa_push_exprs_with(bnd, cons(item, stk), tail(xs))

# Pushes `let` initializer RHS expressions paired with the outer lexical scope onto an analysis stack.
def xa_push_let_rhss(bnds, bnd, stk):
    if (bnds is None):
        return stk
    else:
        b = head(bnds)
        item = cons(nth(1, b), bnd)
        return xa_push_let_rhss(tail(bnds), bnd, cons(item, stk))

# Pushes `let*` initializer RHSs with incrementally extended lexical scope and returns `(final-bnd . stack)`.
def xa_push_letstar(bnds, bnd, stk):
    if (bnds is None):
        return cons(bnd, stk)
    else:
        b = head(bnds)
        item = cons(nth(1, b), bnd)
        nbnd = xa_avl_put(str(head(b)), True, bnd)
        return xa_push_letstar(tail(bnds), nbnd, cons(item, stk))

# Pushes all test and body expressions of `cond` clauses onto an analysis stack under `bnd`.
def xa_push_cond_clauses(cls, bnd, stk):
    if (cls is None):
        return stk
    else:
        __th_1 = cls
        __th_2 = head(__th_1)
        __th_3 = xa_push_exprs_with(bnd, stk, __th_2)
        return xa_push_cond_clauses(tail(cls), bnd, __th_3)

# Explicit-stack free-variable collector returning `(free-set . ordered-free-names)` for closure capture analysis.
def xa_free_vars_loop(stk, outer, fset, forder):
    if (stk is None):
        return cons(fset, reverse(forder))
    else:
        top = head(stk)
        rem = tail(stk)
        expr = head(top)
        bnd = tail(top)
        if symbolp(expr):
            return xa_free_var_sym(str(expr), bnd, rem, outer, fset, forder)
        elif (pairp(expr) is None):
            return xa_free_vars_loop(rem, outer, fset, forder)
        else:
            hd = head(expr)
            args = tail(expr)
            if symbolp(hd):
                return xa_free_var_form(str(hd), args, bnd, rem, outer, fset, forder)
            else:
                s1 = xa_push_exprs_with(bnd, rem, expr)
                return xa_free_vars_loop(s1, outer, fset, forder)

# Records a symbol as free if unbound locally (ignoring unshadowed `t`/`nil` constants) and not yet collected.
def xa_free_var_sym(nm, bnd, rem, outer, fset, forder):
    if (al_bool((xa_sb_has_p(nm, bnd) is None)) is None):
        return xa_free_vars_loop(rem, outer, fset, forder)
    elif ((al_equal(nm, "t") or al_equal(nm, "nil")) and (xa_sb_has_p(nm, outer) is None)):
        return xa_free_vars_loop(rem, outer, fset, forder)
    elif (al_bool((xa_sb_has_p(nm, fset) is None)) is None):
        return xa_free_vars_loop(rem, outer, fset, forder)
    else:
        nfset = xa_avl_put(nm, True, fset)
        return xa_free_vars_loop(rem, outer, nfset, cons(nm, forder))

# Pushes `case` clause bodies onto the free-variable analysis stack while skipping literal keys.
def xa_push_case_clauses(cls, bnd, stk):
    if (cls is None):
        return stk
    else:
        __th_1 = cls
        __th_2 = head(__th_1)
        __th_3 = tail(__th_2)
        __th_4 = xa_push_exprs_with(bnd, stk, __th_3)
        return xa_push_case_clauses(tail(cls), bnd, __th_4)

# Special-form dispatcher for explicit-stack free-variable analysis across `let*`, `mv-let`, `lambda`,
# `case`, and calls.
def xa_free_var_form(hname, args, bnd, rem, outer, fset, forder):
    if (al_equal(hname, "quote") or al_equal(hname, "__xa_vec_lit")):
        return xa_free_vars_loop(rem, outer, fset, forder)
    elif al_equal(hname, "let"):
        return xa_free_var_let(args, bnd, rem, outer, fset, forder)
    elif al_equal(hname, "let*"):
        return xa_free_var_letstar(args, bnd, rem, outer, fset, forder)
    elif al_equal(hname, "mv-let"):
        return xa_free_var_mvlet(args, bnd, rem, outer, fset, forder)
    elif al_equal(hname, "lambda"):
        return xa_free_var_lambda(args, bnd, rem, outer, fset, forder)
    elif al_equal(hname, "cond"):
        return xa_free_vars_loop(xa_push_cond_clauses(args, bnd, rem), outer, fset, forder)
    elif al_equal(hname, "case"):
        return xa_free_var_case(args, bnd, rem, outer, fset, forder)
    elif al_equal(hname, "__xa_setq"):
        return xa_free_var_setq(args, bnd, rem, outer, fset, forder)
    elif al_equal(hname, "__xa_uniq"):
        return xa_free_vars_loop(xa_push_exprs_with(bnd, rem, ([nth(1, args)] if pairp(tail(args)) else None)), outer, fset, forder)
    elif (al_equal(hname, "if") or
        al_equal(hname, "and") or
        al_equal(hname, "or") or
        al_equal(hname, "progn") or
        al_equal(hname, "__xa_while") or
        al_equal(hname, "catch-return") or
        al_equal(hname, "return-val") or
        al_equal(hname, "values") or
        al_equal(hname, "with-arena")):
        return xa_free_vars_loop(xa_push_exprs_with(bnd, rem, args), outer, fset, forder)
    else:
        s1 = xa_push_exprs_with(bnd, rem, args)
        hsym = string_to_symbol(hname)
        hpair = cons(hsym, bnd)
        s2 = cons(hpair, s1)
        return xa_free_vars_loop(s2, outer, fset, forder)

# Free-variable step for `mv-let`: analyzes producer in outer scope and body with bound multi-value vars added.
def xa_free_var_mvlet(args, bnd, rem, outer, fset, forder):
    vars = xa_pure_param_names(head(args), None)
    prod = nth(1, args)
    body = tail(tail(args))
    s1 = cons(cons(prod, bnd), rem)
    nbnd = xa_sym_set_add_list(vars, bnd)
    s2 = xa_push_exprs_with(nbnd, s1, body)
    return xa_free_vars_loop(s2, outer, fset, forder)

# Free-variable step for `case`: queues scrutinee and all clause bodies under `bnd`.
def xa_free_var_case(args, bnd, rem, outer, fset, forder):
    keye = head(args)
    cls = tail(args)
    s1 = cons(cons(keye, bnd), rem)
    s2 = xa_push_case_clauses(cls, bnd, s1)
    return xa_free_vars_loop(s2, outer, fset, forder)

# Free-variable step for `let`: analyzes initializers in outer scope and body with all bound names added.
def xa_free_var_let(args, bnd, rem, outer, fset, forder):
    bnds = head(args)
    body = tail(args)
    s1 = xa_push_let_rhss(bnds, bnd, rem)
    bnames = xa_let_bind_names(bnds, None)
    nbnd = xa_sym_set_add_list(bnames, bnd)
    s2 = xa_push_exprs_with(nbnd, s1, body)
    return xa_free_vars_loop(s2, outer, fset, forder)

# Free-variable step for `let*`: analyzes initializers sequentially and body in the final extended scope.
def xa_free_var_letstar(args, bnd, rem, outer, fset, forder):
    bnds = head(args)
    body = tail(args)
    res = xa_push_letstar(bnds, bnd, rem)
    nbnd = head(res)
    s1 = tail(res)
    s2 = xa_push_exprs_with(nbnd, s1, body)
    return xa_free_vars_loop(s2, outer, fset, forder)

# Free-variable step for nested `lambda`: extends `bnd` with its parameters before queueing its body.
def xa_free_var_lambda(args, bnd, rem, outer, fset, forder):
    lh = xa_parse_lambda_hdr(args)
    ps = nth(1, lh)
    body = nth(4, lh)
    nbnd = xa_sym_set_add_list(ps, bnd)
    s1 = xa_push_exprs_with(nbnd, rem, body)
    return xa_free_vars_loop(s1, outer, fset, forder)

# Free-variable step for `__xa_setq`: treats both target variable and RHS expression as variable references.
def xa_free_var_setq(args, bnd, rem, outer, fset, forder):
    v = head(args)
    rhs = nth(1, args)
    s1 = cons(cons(rhs, bnd), rem)
    s2 = cons(cons(v, bnd), s1)
    return xa_free_vars_loop(s2, outer, fset, forder)

# Explicit-stack scan collecting mutated (`__xa_setq`) and closure-captured variable sets within a function body.
def xa_scan_mutcap_loop(stk, mset, cset):
    if (stk is None):
        return cons(mset, cset)
    else:
        top = head(stk)
        rem = tail(stk)
        expr = head(top)
        outer = tail(top)
        if (pairp(expr) is None):
            return xa_scan_mutcap_loop(rem, mset, cset)
        else:
            hd = head(expr)
            args = tail(expr)
            if (symbolp(hd) is None):
                return xa_scan_mutcap_loop(xa_push_exprs_with(outer, rem, expr), mset, cset)
            else:
                __xar_case_k = hd
                if al_equal(__xar_case_k, sym("quote")):
                    return xa_scan_mutcap_loop(rem, mset, cset)
                elif al_equal(__xar_case_k, sym("lambda")):
                    return xa_scan_mc_lam(args, outer, rem, mset, cset)
                elif al_equal(__xar_case_k, sym("let")):
                    return xa_scan_mc_let(args, outer, rem, mset, cset)
                elif al_equal(__xar_case_k, sym("let*")):
                    return xa_scan_mc_letstar(args, outer, rem, mset, cset)
                elif al_equal(__xar_case_k, sym("mv-let")):
                    nouter = xa_sym_set_add_list(xa_pure_param_names(head(args), None), outer)
                    s1 = xa_push_exprs_with(nouter, rem, tail(tail(args)))
                    return xa_scan_mutcap_loop(cons(cons(nth(1, args), outer), s1), mset, cset)
                elif al_equal(__xar_case_k, sym("cond")):
                    return xa_scan_mc_cond(args, outer, rem, mset, cset)
                elif al_equal(__xar_case_k, sym("case")):
                    return xa_scan_mc_case(args, outer, rem, mset, cset)
                else:
                    hname = str(hd)
                    if ((al_len(hname) > 0) and al_num_eq(al_at(hname, 0), 95)):
                        if al_equal(hname, "__xa_vec_lit"):
                            return xa_scan_mutcap_loop(rem, mset, cset)
                        elif al_equal(hname, "__xa_setq"):
                            return xa_scan_mc_setq(args, outer, rem, mset, cset)
                        else:
                            return xa_scan_mutcap_loop(xa_push_exprs_with(outer, rem, args), mset, cset)
                    else:
                        return xa_scan_mutcap_loop(xa_push_exprs_with(outer, rem, args), mset, cset)

# Mutated/captured scan step for `case`, queueing scrutinee and clause bodies.
def xa_scan_mc_case(args, outer, rem, mset, cset):
    s1 = cons(cons(head(args), outer), rem)
    return xa_scan_mc_case_cls(tail(args), outer, s1, mset, cset)

# Queues every `case` clause body onto the mutated/captured scan worklist.
def xa_scan_mc_case_cls(cls, outer, rem, mset, cset):
    if (cls is None):
        return xa_scan_mutcap_loop(rem, mset, cset)
    else:
        cl = head(cls)
        s1 = xa_push_exprs_with(outer, rem, tail(cl))
        return xa_scan_mc_case_cls(tail(cls), outer, s1, mset, cset)

# Records an `__xa_setq` target variable in the mutated-variables set and queues its RHS.
def xa_scan_mc_setq(args, outer, rem, mset, cset):
    vname = str(head(args))
    nmset = xa_avl_put(vname, True, mset)
    return xa_scan_mutcap_loop(cons(cons(nth(1, args), outer), rem), nmset, cset)

# Records a nested `lambda`'s outer free variables in the captured set and continues scanning its body.
def xa_scan_mc_lam(args, outer, rem, mset, cset):
    lh = xa_parse_lambda_hdr(args)
    ps = nth(1, lh)
    body = nth(4, lh)
    bnd = xa_sym_set_add_list(ps, None)
    fstk = xa_push_exprs_with(bnd, None, body)
    fres = xa_free_vars_loop(fstk, outer, None, None)
    ncset = xa_str_list_to_avl(tail(fres), cset)
    nouter = xa_sym_set_add_list(ps, outer)
    return xa_scan_mutcap_loop(xa_push_exprs_with(nouter, rem, body), mset, ncset)

# Mutated/captured scan step for `let` tracking outer lexical scope across RHSs and body.
def xa_scan_mc_let(args, outer, rem, mset, cset):
    bnds = head(args)
    body = tail(args)
    s1 = xa_push_let_rhss(bnds, outer, rem)
    nouter = xa_sym_set_add_list(xa_let_bind_names(bnds, None), outer)
    return xa_scan_mutcap_loop(xa_push_exprs_with(nouter, s1, body), mset, cset)

# Mutated/captured scan step for `let*` extending outer scope sequentially across bindings.
def xa_scan_mc_letstar(args, outer, rem, mset, cset):
    bnds = head(args)
    body = tail(args)
    res = xa_push_letstar(bnds, outer, rem)
    return xa_scan_mutcap_loop(xa_push_exprs_with(head(res), tail(res), body), mset, cset)

# Pushes all binding RHS expressions of a well-formed `let` onto a flat analysis stack.
def xa_push_mc_rhss(bnds, stk):
    if (bnds is None):
        return stk
    else:
        b = head(bnds)
        return xa_push_mc_rhss(tail(bnds), cons(nth(1, b), stk))

# Malformed-tolerant helper pushing binding RHSs of `(var init)` pairs onto a flat analysis stack.
def xa_push_mc_rhss_safe(bnds, stk):
    if (pairp(bnds) is None):
        return stk
    else:
        b = head(bnds)
        ns = (cons(nth(1, b), stk) if (pairp(b) and pairp(tail(b))) else stk)
        return xa_push_mc_rhss_safe(tail(bnds), ns)

# Queues all expressions in `cond` clauses onto the mutated/captured scan stack.
def xa_scan_mc_cond(cls, outer, rem, mset, cset):
    if (cls is None):
        return xa_scan_mutcap_loop(rem, mset, cset)
    else:
        cl = head(cls)
        s1 = xa_push_exprs_with(outer, rem, cl)
        return xa_scan_mc_cond(tail(cls), outer, s1, mset, cset)

# Computes the AVL intersection of a key list against a second AVL set (used to detect mutated captures).
def xa_intersect_sets(names, s2, acc):
    if (names is None):
        return acc
    else:
        nm = head(names)
        if (al_bool((xa_sb_has_p(nm, s2) is None)) is None):
            return xa_intersect_sets(tail(names), s2, xa_avl_put(nm, True, acc))
        else:
            return xa_intersect_sets(tail(names), s2, acc)

# Explicit-stack traversal collecting all keys from an AVL tree without recursion depth risk.
def xa_avl_keys_stk(stk, acc):
    if (stk is None):
        return acc
    else:
        tr = head(stk)
        rem = tail(stk)
        if (tr is None):
            return xa_avl_keys_stk(rem, acc)
        else:
            return xa_avl_keys_stk(rem, xa_rev_prepend(map_keys(tr), acc))

# Analyzes a function body for mutations and captures, rejecting any mutated-and-captured variable
# (`TAG_CELL` forbidden).
def xa_analyze_fn_body_with(params, body):
    outer0 = xa_sym_set_add_list(params, None)
    res = xa_scan_mutcap_loop(xa_push_exprs_with(outer0, None, body), None, None)
    mset = head(res)
    cset = tail(res)
    if ((mset is None) or (cset is None)):
        return [None, cset, mset]
    else:
        ckeys = map_keys(cset)
        boxed = xa_intersect_sets(ckeys, mset, None)
        if (boxed is None):
            return [None, cset, mset]
        else:
            raise RuntimeError("Pure error: TAG_CELL mutable closure box is not supported")

# Linear string membership test used by capability allowlists and stdlib shadow detection.
def xa_str_in_list_p(s: str, xs: XaCompAnaStrList) -> bool:
    if (xs is None):
        return None
    elif al_equal(s, head(xs)):
        return True
    else:
        return xa_str_in_list_p(s, tail(xs))

# Maps a builtin (or `__xa_b_` alias) to its required static capability (`io`, `fs-ro`, `fs-rw`, `net`,
# `exec`, `actors`, `jit`, `try`).
def xa_op_required_cap(hname0):
    nm = xa_bi_name(hname0)
    n = al_len(nm)
    if (n < 4):
        return None
    else:
        __xar_case_k = al_at(nm, 0)
        if al_equal(__xar_case_k, 95):
            if (al_equal(nm, "__xa_recv_stash_take") or
                al_equal(nm, "__xa_recv_stash_put") or
                al_equal(nm, "__xa_recv_deadline") or
                al_equal(nm, "__xa_recv_mbox_raw")):
                return "actors"
            elif al_equal(nm, "__xa_ffi_cb"):
                return "ffi"
            else:
                return None
        elif al_equal(__xar_case_k, 97):
            if al_equal(nm, "append-file"):
                return "fs-rw"
            else:
                return None
        elif al_equal(__xar_case_k, 98):
            if al_equal(nm, "bytes-write-file"):
                return "fs-rw"
            else:
                return None
        elif al_equal(__xar_case_k, 99):
            if al_equal(nm, "cli-args"):
                return "io"
            else:
                return None
        elif al_equal(__xar_case_k, 102):
            if (al_equal(nm, "ffi-ptr-add") or
                al_equal(nm, "ffi-read-bytes") or
                al_equal(nm, "ffi-write-bytes") or
                al_equal(nm, "ffi-read-str") or
                al_equal(nm, "ffi-read-cstr") or
                al_equal(nm, "ffi-read-i64") or
                al_equal(nm, "ffi-read-i64-fx") or
                al_equal(nm, "ffi-write-i64") or
                al_equal(nm, "ffi-read-i32") or
                al_equal(nm, "ffi-read-u32") or
                al_equal(nm, "ffi-write-i32") or
                al_equal(nm, "ffi-read-f64") or
                al_equal(nm, "ffi-write-f64") or
                al_equal(nm, "ffi-read-f32") or
                al_equal(nm, "ffi-write-f32") or
                al_equal(nm, "ffi-read-u32-be") or
                al_equal(nm, "ffi-write-u32-be") or
                al_equal(nm, "ffi-read-u64-be") or
                al_equal(nm, "ffi-write-u64-be") or
                al_equal(nm, "ffi-alloc-buf") or
                al_equal(nm, "ffi-free-buf") or
                al_equal(nm, "ffi-read-u8") or
                al_equal(nm, "ffi-state-get") or
                al_equal(nm, "ffi-state-set") or
                al_equal(nm, "ffi-handle-new") or
                al_equal(nm, "ffi-handle-get") or
                al_equal(nm, "ffi-handle-set") or
                al_equal(nm, "ffi-handle-take") or
                al_equal(nm, "ffi-handle-put") or
                al_equal(nm, "ffi-handle-poison") or
                al_equal(nm, "ffi-handle-free") or
                al_equal(nm, "ffi-handle-valid-p") or
                al_equal(nm, "ffi-ext-bytes-wrap") or
                al_equal(nm, "ffi-secret-alloc") or
                al_equal(nm, "ffi-zeroize!") or
                al_equal(nm, "ffi-write-u8") or
                al_equal(nm, "ffi-memcpy") or
                al_equal(nm, "ffi-copy-at") or
                al_equal(nm, "ffi-memset") or
                al_equal(nm, "ffi-find-json-special") or
                al_equal(nm, "ffi-skip-json-ws") or
                al_equal(nm, "ffi-span-eq") or
                al_equal(nm, "ffi-memeq") or
                al_equal(nm, "ffi-scan-copy-json-str") or
                al_equal(nm, "ffi-parse-i64-to") or
                al_equal(nm, "ffi-parse-f64-to") or
                al_equal(nm, "ffi-read-leb128-to") or
                al_equal(nm, "ffi-read-zigzag-to") or
                al_equal(nm, "ffi-read-zigzag-array") or
                al_equal(nm, "ffi-write-leb128") or
                al_equal(nm, "ffi-write-zigzag") or
                al_equal(nm, "ffi-write-zigzag-from") or
                al_equal(nm, "ffi-write-zigzag-array") or
                al_equal(nm, "ffi-write-i64-dec") or
                al_equal(nm, "ffi-read-f64-vec") or
                al_equal(nm, "ffi-read-f64-vec-into!") or
                al_equal(nm, "ffi-write-f64-vec") or
                al_equal(nm, "ffi-read-i64-vec") or
                al_equal(nm, "ffi-write-i64-vec") or
                al_equal(nm, "ffi-f64-dot-ptr") or
                al_equal(nm, "ffi-f64-dot-norm-ptr")):
                return "ffi"
            elif (al_equal(nm, "fd-pread") or
                al_equal(nm, "fd-pread-u8") or
                al_equal(nm, "fd-size") or
                al_equal(nm, "fd-mmap-ro") or
                al_equal(nm, "fd-munmap") or
                al_equal(nm, "fd-mmap-len") or
                al_equal(nm, "fd-mmap-read-u8") or
                al_equal(nm, "fd-mmap-read-i64") or
                al_equal(nm, "fd-mmap-read-i64-vec") or
                al_equal(nm, "fd-mmap-read-f64-vec") or
                al_equal(nm, "fd-mmap-read-i32-vec") or
                al_equal(nm, "fd-mmap-read-f32-vec")):
                return "fs-ro"
            elif (al_equal(nm, "fd-open") or
                al_equal(nm, "fd-close") or
                al_equal(nm, "fd-pwrite") or
                al_equal(nm, "fd-write-append") or
                al_equal(nm, "fd-pwrite-u8") or
                al_equal(nm, "fd-pwrite-u8-slice") or
                al_equal(nm, "fd-fdatasync") or
                al_equal(nm, "fd-ftruncate") or
                al_equal(nm, "fd-fallocate") or
                al_equal(nm, "fd-fallocate-keep-size") or
                al_equal(nm, "fd-fsync-dir") or
                al_equal(nm, "fd-flock")):
                return "fs-rw"
            else:
                return None
        elif al_equal(__xar_case_k, 109):
            if al_equal(nm, "mmap-file"):
                return "fs-ro"
            elif al_equal(nm, "make-pid"):
                return "net"
            elif al_equal(nm, "monitor"):
                return "actors"
            else:
                return None
        elif al_equal(__xar_case_k, 110):
            if (al_equal(nm, "node-listen") or al_equal(nm, "node-connect")):
                return "net"
            else:
                return None
        elif al_equal(__xar_case_k, 112):
            if (al_equal(nm, "print") or al_equal(nm, "print-err")):
                return "io"
            elif al_equal(nm, "pmap"):
                return "actors"
            elif (al_equal(nm, "proc-spawn") or
                al_equal(nm, "proc-write") or
                al_equal(nm, "proc-read-line") or
                al_equal(nm, "proc-wait")):
                return "exec"
            else:
                return None
        elif al_equal(__xar_case_k, 114):
            if al_equal(nm, "read-line"):
                return "io"
            elif al_equal(nm, "read-file"):
                return "fs-ro"
            elif (al_equal(nm, "recv") or al_equal(nm, "recv-timeout")):
                return "actors"
            else:
                return None
        elif al_equal(__xar_case_k, 115):
            if (al_equal(nm, "sys-argv") or al_equal(nm, "sys-time-ns") or al_equal(nm, "sys-wall-seconds")):
                return "io"
            elif al_equal(nm, "sys-fd-read-bytes"):
                return "io+fs-ro"
            elif al_equal(nm, "sys-fd-write-bytes"):
                return "io+fs-rw"
            elif (al_equal(nm, "sys-fd-read-ptr") or
                al_equal(nm, "sys-fd-read-exact-ptr") or
                al_equal(nm, "sys-fd-write-ptr")):
                return "io+ffi"
            elif (al_equal(nm, "sys-stat") or
                al_equal(nm, "sys-readdir") or
                al_equal(nm, "sys-lstat") or
                al_equal(nm, "sys-readlink") or
                al_equal(nm, "sys-getcwd") or
                al_equal(nm, "sys-random-bytes") or
                al_equal(nm, "secret-slot-random")):
                return "fs-ro"
            elif al_equal(nm, "secret-slot-from-ffi"):
                return "ffi"
            elif (al_equal(nm, "sys-mkdir") or al_equal(nm, "sys-rename") or al_equal(nm, "sys-unlink")):
                return "fs-rw"
            elif al_equal(nm, "sys-exec"):
                return "exec"
            elif (al_equal(nm, "spawn") or al_equal(nm, "self") or al_equal(nm, "send")):
                return "actors"
            elif (al_equal(nm, "shm-ring-attach") or
                al_equal(nm, "shm-ring-call") or
                al_equal(nm, "shm-ring-close")):
                return "net"
            else:
                return None
        elif al_equal(__xar_case_k, 117):
            if (al_equal(nm, "unix-listen") or
                al_equal(nm, "unix-accept") or
                al_equal(nm, "unix-connect") or
                al_equal(nm, "unix-read-line") or
                al_equal(nm, "unix-read-line-bounded") or
                al_equal(nm, "unix-write") or
                al_equal(nm, "unix-write-bounded") or
                al_equal(nm, "unix-close")):
                return "net"
            elif (al_equal(nm, "uring-probe") or
                al_equal(nm, "uring-batch-pread-u8") or
                al_equal(nm, "uring-open") or
                al_equal(nm, "uring-close") or
                al_equal(nm, "uring-ring-pread-u8")):
                return "fs-ro"
            elif (al_equal(nm, "uring-batch-pwrite-sync") or al_equal(nm, "uring-ring-pwrite-sync")):
                return "fs-rw"
            else:
                return None
        elif al_equal(__xar_case_k, 119):
            if al_equal(nm, "write-file"):
                return "fs-rw"
            elif al_equal(nm, "write-stdout"):
                return "io"
            else:
                return None
        elif al_equal(__xar_case_k, 120):
            if al_equal(nm, "xa-try"):
                return "try"
            elif al_equal(nm, "xa-write-elf-raw"):
                return "fs-rw"
            elif (al_equal(nm, "xa-jit-call") or
                al_equal(nm, "xa-jit-sandbox") or
                al_equal(nm, "xa-jit-sandbox-stats") or
                al_equal(nm, "xa-jit-sandbox-isolated")):
                return "jit"
            else:
                return None
        else:
            return None

# Literal stdio fd test for a raw-fd byte builtin call: the first argument is the fixnum 0, 1 or 2.
def xa_op_stdio_fd_lit_p(args):
    return (
        (
            lambda a:
                (
                    numberp(a) and
                    (al_bool((not f64p(a))) and (al_equal(a, 0) or (al_equal(a, 1) or al_equal(a, 2))))
                )
        )(head(args))
        if pairp(args)
        else None
    )

# Whether `(nm . args)` is a `sys-fd-read-bytes` / `sys-fd-write-bytes` call on a literal stdin, stdout or stderr fd.
def xa_op_stdio_fd_call_p(nm, args):
    return (
        xa_op_stdio_fd_lit_p(args)
        if (al_equal(nm, "sys-fd-read-bytes") or al_equal(nm, "sys-fd-write-bytes"))
        else None
    )

# Call-site capability of builtin `hname0` on `args`: a raw-fd byte call on a literal stdio fd needs only `io`; any other
# call or first-class reference keeps `xa-op-required-cap` (`io+fs-ro` / `io+fs-rw` contain `io`, so -O2 only weakens it).
def xa_op_call_required_cap(hname0, args):
    if al_truthy(xa_op_stdio_fd_call_p(xa_bi_name(hname0), args)):
        return "io"
    else:
        return xa_op_required_cap(hname0)

# A sandbox can never be granted "jit" or "ffi" (both escape sandbox containment), nor an unknown or internal composite
# token (`io+ffi`): only the single capability names the Tier-1 runtime parser (rt_sb_parse_cap_tok) grants survive.
def xa_caps_drop_jit(xs: XaCompAnaStrList, acc: XaCompAnaStrList) -> XaCompAnaStrList:
    if (xs is None):
        return reverse(acc)
    elif (al_equal(head(xs), "jit") or
        al_equal(head(xs), "ffi") or
        (not al_truthy(xa_cap_name_valid_p(head(xs))))):
        return xa_caps_drop_jit(tail(xs), acc)
    else:
        return xa_caps_drop_jit(tail(xs), cons(head(xs), acc))

# Checks whether a required capability is granted by an allowlist, including hierarchy rules (`fs` implies
# `fs-ro`/`fs-rw`). A composite requirement (`io+ffi`, `io+fs-ro`, `io+fs-rw`) is always split into its parts first, so a
# literal composite token in a caller-supplied allowlist (an `xa-jit-sandbox` caps string) never grants it.
def xa_cap_allowed_p(reqcap: str, allowed_list: XaCompAnaStrList) -> bool:
    if al_equal(reqcap, "io+ffi"):
        return (
            xa_str_in_list_p("ffi", allowed_list)
            if al_truthy(xa_str_in_list_p("io", allowed_list))
            else None
        )
    elif al_equal(reqcap, "io+fs-ro"):
        return (
            al_or(
                xa_str_in_list_p("fs-ro", allowed_list),
                lambda: al_or(xa_str_in_list_p("fs", allowed_list), lambda: xa_str_in_list_p("fs-rw", allowed_list))
            )
            if al_truthy(xa_str_in_list_p("io", allowed_list))
            else None
        )
    elif al_equal(reqcap, "io+fs-rw"):
        return (
            al_or(xa_str_in_list_p("fs-rw", allowed_list), lambda: xa_str_in_list_p("fs", allowed_list))
            if al_truthy(xa_str_in_list_p("io", allowed_list))
            else None
        )
    elif al_truthy(xa_str_in_list_p(reqcap, allowed_list)):
        return True
    elif al_equal(reqcap, "fs-ro"):
        return al_or(xa_str_in_list_p("fs", allowed_list), lambda: xa_str_in_list_p("fs-rw", allowed_list))
    elif al_equal(reqcap, "fs-rw"):
        return xa_str_in_list_p("fs", allowed_list)
    else:
        return (
            (
                xa_str_in_list_p("fs-rw", allowed_list)
                if al_truthy(xa_str_in_list_p("fs-ro", allowed_list))
                else None
            )
            if al_equal(reqcap, "fs")
            else None
        )

# Tail-recursive splitter breaking a comma-delimited `--caps` string into non-empty capability tokens.
def xa_split_comma_loop(s: str, n: int, start: int, i: int, acc: XaCompAnaStrList) -> XaCompAnaStrList:
    if (i >= n):
        part = al_sub(s, start, n)
        if (al_len(part) > 0):
            return reverse(cons(part, acc))
        else:
            return reverse(acc)
    elif al_num_eq(al_at(s, i), 44):
        part = al_sub(s, start, i)
        nacc = (cons(part, acc) if (al_len(part) > 0) else acc)
        return xa_split_comma_loop(s, n, (i + 1), (i + 1), nacc)
    else:
        return xa_split_comma_loop(s, n, start, (i + 1), acc)

# Splits a comma-separated capability specification string into a list of capability names.
def xa_split_comma(s: str) -> XaCompAnaStrList:
    return xa_split_comma_loop(s, al_len(s), 0, 0, None)

# Converts a list of capability symbols or strings into plain strings.
def xa_caps_to_strs(xs, acc: XaCompAnaStrList) -> XaCompAnaStrList:
    if (xs is None):
        return reverse(acc)
    else:
        x = head(xs)
        s = (x if stringp(x) else str(x))
        return xa_caps_to_strs(tail(xs), cons(s, acc))

# Parses a `--caps` flag (`all`/`*` -> nil unchecked, `none`/`""` -> `(t)`, or allowlist `(t . caps)`).
def xa_parse_caps_spec(caps):
    if (caps is None):
        return cons(True, None)
    elif (stringp(caps) or symbolp(caps)):
        s = (caps if stringp(caps) else str(caps))
        if (al_equal(s, "all") or al_equal(s, "*")):
            return None
        elif (al_equal(s, "") or al_equal(s, "none")):
            return cons(True, None)
        else:
            return cons(True, xa_split_comma(s))
    elif pairp(caps):
        lst = xa_caps_to_strs(caps, None)
        if (pairp(lst) and (tail(lst) is None)):
            s0 = head(lst)
            if (al_equal(s0, "all") or al_equal(s0, "*")):
                return None
            elif (al_equal(s0, "") or al_equal(s0, "none")):
                return cons(True, None)
            else:
                return cons(True, lst)
        else:
            return cons(True, lst)
    else:
        return cons(True, None)

# "all" / "*" parse to nil (= no static checks); for a sandbox they become an explicit allow-list that
# still omits "jit", so the static check rejects xa-jit-call / xa-jit-sandbox(-stats) under every caps value.
# The defmacro expander's `xa-macro-scratch-caps` also grants nothing but tags the spec (car `'xa-macro-scratch`).
def xa_sandbox_caps_spec(caps):
    if al_truthy(xa_macro_scratch_caps_p(caps)):
        return [sym("xa-macro-scratch")]
    else:
        cspec = xa_parse_caps_spec(caps)
        if (cspec is None):
            return cons(True, ["io", "fs-ro", "fs", "net", "exec", "actors", "try"])
        else:
            return cons(True, xa_caps_drop_jit(tail(cspec), None))

# Unforgeable compiler-private sentinel closure for defmacro scratch sandbox compiles (never exported).
# local
def xa_macro_scratch_sentinel():
    return None

# Returns the unforgeable compiler-private sentinel closure for defmacro scratch sandboxes: the runtime treats
# non-string/non-list caps as "none" (zero capabilities), and untrusted callers cannot forge `eq` identity with it.
def xa_macro_scratch_caps():
    return xa_macro_scratch_sentinel

# Recognizes `xa-macro-scratch-caps` by exact static closure pointer identity (`eq`).
def xa_macro_scratch_caps_p(caps):
    return al_eq(caps, xa_macro_scratch_sentinel)

# Extracts bound variable symbols from `let` bindings for lexical shadowing during static capability checking.
def xa_cap_let_names(bnds, acc):
    if (bnds is None):
        return reverse(acc)
    else:
        return xa_cap_let_names(tail(bnds), cons(xa_mac_bnd_var(head(bnds)), acc))

# Queues `let*` initializer RHSs with incrementally shadowed lexical scope for static capability checking.
def xa_cap_push_letstar(bnds, bnd, stk):
    if (bnds is None):
        return cons(bnd, stk)
    else:
        b = head(bnds)
        item = cons(nth(1, b), bnd)
        nbnd = xa_avl_put(str(xa_mac_bnd_var(b)), True, bnd)
        return xa_cap_push_letstar(tail(bnds), nbnd, cons(item, stk))

# True when symbol `nm` is shadowed by a lexical binding, module function, or `extern-c` declaration.
# Internal builtin aliases (`__xa_b_*`) are never shadowed and always check their underlying builtin capability.
# local
def xa_cap_shadowed_p(nm, bnd, exts, funs):
    return (
        al_bool((not al_truthy(xa_bi_alias_p(nm)))) and
        (
            al_bool((not (xa_sb_has_p(nm, bnd) is None))) or
            (
                al_bool((not (xa_sb_has_p(nm, funs) is None))) or
                al_bool((not (xa_extern_c_p(nm, exts) is None)))
            )
        )
    )

# Static `--caps` checker step for `let`: checks RHSs in outer scope and body with bound names shadowing builtins.
def xa_cap_check_let(args, bnd, rem, allowed, exts, funs, fnname):
    if (pairp(args) is None):
        return xa_cap_check_loop(rem, allowed, exts, funs, fnname)
    else:
        bnds = head(args)
        body = tail(args)
        s1 = xa_push_let_rhss(bnds, bnd, rem)
        bnames = xa_cap_let_names(bnds, None)
        nbnd = xa_sym_set_add_list(bnames, bnd)
        s2 = xa_push_exprs_with(nbnd, s1, body)
        return xa_cap_check_loop(s2, allowed, exts, funs, fnname)

# Static `--caps` checker step for `let*` propagating lexical shadowing across sequential bindings.
def xa_cap_check_letstar(args, bnd, rem, allowed, exts, funs, fnname):
    if (pairp(args) is None):
        return xa_cap_check_loop(rem, allowed, exts, funs, fnname)
    else:
        bnds = head(args)
        body = tail(args)
        res = xa_cap_push_letstar(bnds, bnd, rem)
        nbnd = head(res)
        s1 = tail(res)
        s2 = xa_push_exprs_with(nbnd, s1, body)
        return xa_cap_check_loop(s2, allowed, exts, funs, fnname)

# Static `--caps` checker step for `mv-let`, shadowing bound variables inside the body.
def xa_cap_check_mvlet(args, bnd, rem, allowed, exts, funs, fnname):
    if ((pairp(args) is None) or (pairp(tail(args)) is None)):
        return xa_cap_check_loop(rem, allowed, exts, funs, fnname)
    else:
        vars = xa_pure_param_names(head(args), None)
        prod = nth(1, args)
        body = tail(tail(args))
        s1 = cons(cons(prod, bnd), rem)
        nbnd = xa_sym_set_add_list(vars, bnd)
        s2 = xa_push_exprs_with(nbnd, s1, body)
        return xa_cap_check_loop(s2, allowed, exts, funs, fnname)

# Static `--caps` checker step for `lambda`, shadowing parameter names inside the body.
def xa_cap_check_lambda(args, bnd, rem, allowed, exts, funs, fnname):
    if (pairp(args) is None):
        return xa_cap_check_loop(rem, allowed, exts, funs, fnname)
    else:
        lh = xa_parse_lambda_hdr(args)
        ps = nth(1, lh)
        body = nth(4, lh)
        nbnd = xa_sym_set_add_list(ps, bnd)
        s1 = xa_push_exprs_with(nbnd, rem, body)
        return xa_cap_check_loop(s1, allowed, exts, funs, fnname)

# Per-special-form dispatcher for static `--caps` verification; checks call heads as value/op references.
def xa_cap_check_form(hd, hname, args, bnd, rem, allowed, exts, funs, fnname):
    if (al_equal(hname, "quote") or al_equal(hname, "__xa_vec_lit")):
        return xa_cap_check_loop(rem, allowed, exts, funs, fnname)
    elif al_equal(hname, "let"):
        return xa_cap_check_let(args, bnd, rem, allowed, exts, funs, fnname)
    elif al_equal(hname, "let*"):
        return xa_cap_check_letstar(args, bnd, rem, allowed, exts, funs, fnname)
    elif al_equal(hname, "mv-let"):
        return xa_cap_check_mvlet(args, bnd, rem, allowed, exts, funs, fnname)
    elif al_equal(hname, "lambda"):
        return xa_cap_check_lambda(args, bnd, rem, allowed, exts, funs, fnname)
    elif al_equal(hname, "cond"):
        return xa_cap_check_loop(xa_push_cond_clauses(args, bnd, rem), allowed, exts, funs, fnname)
    elif al_equal(hname, "case"):
        if (pairp(args) is None):
            return xa_cap_check_loop(rem, allowed, exts, funs, fnname)
        else:
            s1 = cons(cons(head(args), bnd), rem)
            return xa_cap_check_loop(xa_push_case_clauses(tail(args), bnd, s1), allowed, exts, funs, fnname)
    elif al_equal(hname, "__xa_setq"):
        if pairp(tail(args)):
            return xa_cap_check_loop(cons(cons(nth(1, args), bnd), rem), allowed, exts, funs, fnname)
        else:
            return xa_cap_check_loop(rem, allowed, exts, funs, fnname)
    elif al_equal(hname, "__xa_uniq"):
        return xa_cap_check_loop(xa_push_exprs_with(bnd, rem, ([nth(1, args)] if pairp(tail(args)) else None)), allowed, exts, funs, fnname)
    elif (al_equal(hname, "if") or
        al_equal(hname, "and") or
        al_equal(hname, "or") or
        al_equal(hname, "progn") or
        al_equal(hname, "__xa_while") or
        al_equal(hname, "catch-return") or
        al_equal(hname, "return-val") or
        al_equal(hname, "values") or
        al_equal(hname, "with-arena")):
        return xa_cap_check_loop(xa_push_exprs_with(bnd, rem, args), allowed, exts, funs, fnname)
    elif (al_truthy(xa_op_stdio_fd_call_p(xa_bi_name(hname), args)) and
        (not al_truthy(xa_cap_shadowed_p(hname, bnd, exts, funs)))):
        if al_truthy(xa_cap_allowed_p("io", allowed)):
            return xa_cap_check_loop(xa_push_exprs_with(bnd, rem, args), allowed, exts, funs, fnname)
        else:
            raise RuntimeError(("Capability error in " + (fnname + (": " + (hname + " requires capability io")))))
    else:
        s1 = xa_push_exprs_with(bnd, rem, args)
        return xa_cap_check_loop(cons(cons(hd, bnd), s1), allowed, exts, funs, fnname)

# Explicit-stack static `--caps` verifier rejecting any unshadowed reference to a builtin lacking its capability.
# A name bound by a lexical binding (`bnd`), a module function (`funs`), or an `(extern-c ...)` of this module (`exts`)
# shadows the builtin of the same name (except `__xa_b_*` aliases): `xa-check-caps-mod` already gates `extern-c` on `ffi`.
def xa_cap_check_loop(stk, allowed, exts, funs, fnname):
    if (stk is None):
        return True
    else:
        top = head(stk)
        rem = tail(stk)
        expr = head(top)
        bnd = tail(top)
        if symbolp(expr):
            nm = str(expr)
            if (not al_truthy(xa_cap_shadowed_p(nm, bnd, exts, funs))):
                rc = xa_op_required_cap(nm)
                if ((not (rc is None)) and (xa_cap_allowed_p(rc, allowed) is None)):
                    raise RuntimeError(("Capability error in " + (fnname + (": " + (nm + (" requires capability " + rc))))))
                else:
                    return xa_cap_check_loop(rem, allowed, exts, funs, fnname)
            else:
                return xa_cap_check_loop(rem, allowed, exts, funs, fnname)
        elif (pairp(expr) is None):
            return xa_cap_check_loop(rem, allowed, exts, funs, fnname)
        else:
            hd = head(expr)
            args = tail(expr)
            if symbolp(hd):
                return xa_cap_check_form(hd, str(hd), args, bnd, rem, allowed, exts, funs, fnname)
            else:
                return xa_cap_check_loop(xa_push_exprs_with(bnd, rem, expr), allowed, exts, funs, fnname)

# Runs static `--caps` verification across every compiled function body in the module.
def xa_cap_check_funs(names, funs, allowed, exts):
    if (names is None):
        return True
    else:
        fname = head(names)
        hit = xa_sb_get(fname, funs)
        if (hit is None):
            return xa_cap_check_funs(tail(names), funs, allowed, exts)
        else:
            frec = tail(hit)
            params = nth(2, frec)
            body = nth(3, frec)
            bnd0 = xa_sym_set_add_list(params, None)
            stk0 = xa_push_exprs_with(bnd0, None, body)
            ok = xa_cap_check_loop(stk0, allowed, exts, funs, fname)
            if al_truthy(ok):
                return xa_cap_check_funs(tail(names), funs, allowed, exts)
            else:
                return None

# Compute an allowlist of all non-denied capabilities from a target `deny-mask` (10-bit mask 0..1023).
def xa_caps_from_deny_mask(deny_mask):
    return xa_mask_to_caps((1023 & (1023 ^ deny_mask)))

# Return the target-level capability deny mask enforced on mod. Static zero-libc ELF builds allow PAL-backed
# `!ffi` raw-buffer/FD builtins (while `extern-c` / `export-c` remain strictly gated on `--out-obj` / `--lib`).
def xa_caps_eff_deny_mask(mod):
    return xa_tgt_caps_deny(xa_cmod_target_desc(mod))

# Module-level static `--caps`, target-denied capability, and FFI validation gate. Target denial walks every function
# body and the top-level forms for builtin references the target denies: declared capabilities alone are not enough,
# since a denied builtin passed as a value to a callee that never invokes it (an effect-polymorphic `!e` or typed
# `!ffi` callback parameter) adds no capability to the caller yet still links its runtime closure.
def xa_check_caps_mod(mod):
    _fok = xa_ffi_validate_mod(mod)
    eff_deny = xa_caps_eff_deny_mask(mod)
    tt0 = xa_cmod_typtbl(mod)
    exts = (None if (tt0 is None) else head(tail(tt0)))
    _tok = (
        True
        if al_num_eq(eff_deny, 0)
        else (
            lambda tallow:
                (
                    lambda _t1:
                        (
                            lambda _t2:
                                True
                        )(xa_cap_check_loop(xa_push_exprs_with(None, None, xa_cmod_xcmtops(mod)), tallow, exts, xa_cmod_xcmfuns(mod), "<top-level>"))
                )(xa_cap_check_funs(xa_cmod_xcmfunord(mod), xa_cmod_xcmfuns(mod), tallow, exts))
        )(xa_caps_from_deny_mask(eff_deny))
    )
    cspec = xa_cmod_caps(mod)
    if (cspec is None):
        return mod
    else:
        allowed = tail(cspec)
        tfn = xa_cmod_trace_fn(mod)
        ffi = xa_cmod_ffi(mod)
        has_exts = (pairp(ffi) and al_bool((not (head(ffi) is None))))
        if ((not (tfn is None)) and (xa_cap_allowed_p("io", allowed) is None)):
            raise RuntimeError("Capability error: --trace requires capability io")
        elif (al_truthy(has_exts) and (xa_cap_allowed_p("ffi", allowed) is None)):
            raise RuntimeError("Capability error: extern-c requires capability ffi")
        else:
            ok1 = xa_cap_check_funs(xa_cmod_xcmfunord(mod), xa_cmod_xcmfuns(mod), allowed, exts)
            ok2 = xa_cap_check_loop(xa_push_exprs_with(None, None, xa_cmod_xcmtops(mod)), allowed, exts, xa_cmod_xcmfuns(mod), "<top-level>")
            if (al_truthy(ok1) and al_truthy(ok2)):
                return mod
            else:
                return mod

# Pushes all test and body forms of `cond` clauses onto a flat analysis stack.
def xa_leaf_cond_push(cls, stk):
    if (cls is None):
        return stk
    else:
        cl = head(cls)
        return xa_leaf_cond_push(tail(cls), xa_rev_prepend(cl, stk))

# Detects quoted pairs/vectors/maps whose static construction disqualifies a function from simple AST inlining.
def xa_inline_compound_quote_p(args):
    return (pairp(args) and (pairp(head(args)) or (vecp(head(args)) or mapp(head(args)))))

# Pushes `case` clause bodies onto the reachability/reference scan stack while skipping datum keys.
def xa_ref_scan_push_case(cls, stk):
    if (cls is None):
        return stk
    else:
        cl = head(cls)
        return xa_ref_scan_push_case(tail(cls), xa_rev_prepend(tail(cl), stk))

# Explicit-stack reachability scanner finding all defined functions referenced by an expression or function body.
def xa_ref_scan_loop(stk, funs, vis, work):
    if (stk is None):
        return cons(vis, work)
    else:
        expr = head(stk)
        rem = tail(stk)
        if symbolp(expr):
            return xa_ref_scan_sym(str(expr), rem, funs, vis, work)
        elif (pairp(expr) is None):
            return xa_ref_scan_loop(rem, funs, vis, work)
        else:
            hd = head(expr)
            args = tail(expr)
            if (symbolp(hd) is None):
                return xa_ref_scan_loop(xa_rev_prepend(expr, rem), funs, vis, work)
            else:
                hname = str(hd)
                if (al_equal(hname, "quote") or al_equal(hname, "__xa_vec_lit")):
                    return xa_ref_scan_loop(rem, funs, vis, work)
                elif (al_equal(hname, "__xa_ffi_cb") and pairp(args) and stringp(head(args))):
                    return xa_ref_scan_sym(head(args), rem, funs, vis, work)
                elif al_equal(hname, "__xa_uniq"):
                    return xa_ref_scan_loop((cons(nth(1, args), rem) if pairp(tail(args)) else rem), funs, vis, work)
                elif al_equal(hname, "case"):
                    return xa_ref_scan_loop(cons(head(args), xa_ref_scan_push_case(tail(args), rem)), funs, vis, work)
                elif (al_equal(hname, "let") or al_equal(hname, "let*")):
                    return xa_ref_scan_let(args, rem, funs, vis, work)
                elif al_equal(hname, "mv-let"):
                    return xa_ref_scan_loop(xa_rev_prepend(tail(args), rem), funs, vis, work)
                elif al_equal(hname, "lambda"):
                    return xa_ref_scan_loop(xa_rev_prepend(nth(4, xa_parse_lambda_hdr(args)), rem), funs, vis, work)
                elif al_equal(hname, "cond"):
                    return xa_ref_scan_loop(xa_leaf_cond_push(args, rem), funs, vis, work)
                else:
                    s1 = xa_rev_prepend(args, rem)
                    return xa_ref_scan_sym(hname, s1, funs, vis, work)

# Queues `let`/`let*` RHSs and body forms during tree-shaking reference scanning.
def xa_ref_scan_let(args, rem, funs, vis, work):
    bnds = head(args)
    body = tail(args)
    s1 = xa_push_mc_rhss(bnds, rem)
    return xa_ref_scan_loop(xa_rev_prepend(body, s1), funs, vis, work)

# Marks a referenced defined function visited and enqueues it onto the tree-shaking BFS worklist.
def xa_ref_scan_sym(nm, rem, funs, vis, work):
    if (xa_sb_has_p(nm, funs) is None):
        return xa_ref_scan_loop(rem, funs, vis, work)
    elif al_truthy(xa_sb_has_p(nm, vis)):
        return xa_ref_scan_loop(rem, funs, vis, work)
    else:
        nvis = xa_sb_put(nm, True, vis)
        return xa_ref_scan_loop(rem, funs, nvis, cons(nm, work))

# BFS reachability closure over the module call graph for dead-function elimination (tree shaking).
def xa_shake_bfs_loop(work, funs, vis):
    if (work is None):
        return vis
    else:
        fname = head(work)
        rem = tail(work)
        frec = xa_sb_get_val(fname, funs)
        if (frec is None):
            return xa_shake_bfs_loop(rem, funs, vis)
        else:
            body = nth(3, frec)
            res = xa_ref_scan_loop(body, funs, vis, rem)
            return xa_shake_bfs_loop(tail(res), funs, head(res))

# Seeds the tree-shaking visited set and BFS queue with root function names present in `funs`.
def xa_shake_seed_names(names, funs, vis, work):
    if (names is None):
        return cons(vis, work)
    else:
        nm = head(names)
        if (xa_sb_has_p(nm, funs) is None):
            return xa_shake_seed_names(tail(names), funs, vis, work)
        elif al_truthy(xa_sb_has_p(nm, vis)):
            return xa_shake_seed_names(tail(names), funs, vis, work)
        else:
            nvis = xa_sb_put(nm, True, vis)
            return xa_shake_seed_names(tail(names), funs, nvis, cons(nm, work))

# Collects all non-`defun-local` functions as default roots when no explicit `(export ...)` list is given.
def xa_shake_collect_pub(names, locs, acc):
    if (names is None):
        return reverse(acc)
    else:
        nm = head(names)
        hit = xa_sb_get(nm, locs)
        if ((al_bool((hit is None)) is None) and al_truthy(tail(hit))):
            return xa_shake_collect_pub(tail(names), locs, acc)
        else:
            return xa_shake_collect_pub(tail(names), locs, cons(nm, acc))

# Filters `xcmfunord` down to reachable functions while preserving original deterministic emission order.
def xa_shake_filter_ord(names, vis, acc):
    if (names is None):
        return reverse(acc)
    else:
        nm = head(names)
        if al_truthy(xa_sb_has_p(nm, vis)):
            return xa_shake_filter_ord(tail(names), vis, cons(nm, acc))
        else:
            return xa_shake_filter_ord(tail(names), vis, acc)

# Tree-shaking pass pruning unreachable functions from `xcmfunord` while keeping exports, top-levels, and
# runtime/trace stdlib hooks.
def xa_shake_mod_opts(mod, force_2, include_std_roots):
    exps = xa_cmod_xcmexports(mod)
    if ((exps is None) and (force_2 is None)):
        return mod
    else:
        funs = xa_cmod_xcmfuns(mod)
        stds0 = (
            [
                "xa-std-parse-lisp",
                "xa-std-format-sexp",
                "xa-std-format-program",
                "xa-std-sort-keys",
                "xa-std-f64-parse"
            ]
            if al_truthy(include_std_roots)
            else None
        )
        tfn = xa_cmod_trace_fn(mod)
        stds1 = (cons("xa-std-json-str", stds0) if ((not (tfn is None)) and (al_len(tfn) > 0)) else stds0)
        stds = xa_append_fast(xa_tgx_keep(mod), stds1)
        r0 = xa_shake_seed_names(stds, funs, None, None)
        roots = exps
        if (roots is None):
            return xa_shake_mod_pub(mod, r0)
        else:
            return xa_shake_mod_finish(mod, roots, r0)

# Default tree-shaking entry point including mandatory stdlib runtime hooks (`parse-lisp`, `format-*`,
# `sort-keys`, `f64-parse`).
def xa_shake_mod(mod, force_2):
    return xa_shake_mod_opts(mod, force_2, True)

# Finishes tree shaking using all public (non-local) functions as roots when no explicit exports exist.
def xa_shake_mod_pub(mod, r0):
    pubs = xa_shake_collect_pub(xa_cmod_xcmfunord(mod), xa_cmod_xcmlocals(mod), None)
    return xa_shake_mod_finish(mod, pubs, r0)

# Runs BFS reachability from root names plus top-level forms and installs the pruned `xcmfunord` in `xa-cmod`.
def xa_shake_mod_finish(mod, roots, r0):
    funs = xa_cmod_xcmfuns(mod)
    r1 = xa_shake_seed_names(roots, funs, head(r0), tail(r0))
    r2 = xa_ref_scan_loop(xa_cmod_xcmtops(mod), funs, head(r1), tail(r1))
    vis = xa_shake_bfs_loop(tail(r2), funs, head(r2))
    kept = xa_shake_filter_ord(xa_cmod_xcmfunord(mod), vis, None)
    v = tail(tail(tail(mod)))
    return xa_cmod_with_v(mod, map_put(v, 1, kept))

# Identifies expressions statically guaranteed to evaluate to a 61-bit tagged fixnum (literals and
# unshadowed fixnum builtins).
def xa_static_fix_expr_p(expr, pfix, funs):
    if numberp(expr):
        return xa_fixnum_fits(expr)
    elif (pairp(expr) is None):
        return None
    else:
        hd = head(expr)
        if (symbolp(hd) is None):
            return None
        else:
            hn = str(hd)
            if ((not (xa_sb_has_p(hn, pfix) is None)) or al_truthy(xa_sb_has_p(hn, funs))):
                return None
            else:
                return al_or(
                    xa_word_pure2_p(hn),
                    lambda: xa_str_in(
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
                        "string-length",
                        "char-code",
                        "char-code-at",
                        "byte",
                        "length",
                        "len",
                        "vec-len",
                        "map-len",
                        "string-find",
                        "bytes-skip-ws",
                        "bytes-scan-atom",
                        "bytes-find-byte",
                        "bytes-crc32c",
                        "bytes-find-html-special",
                        "crc32c-str",
                        "crc32c-u8-vec",
                        "crc32-ieee-str",
                        "crc32-ieee-u8-vec",
                        "adler32-update",
                        "adler32-combine",
                        "slice-len",
                        "slice-ref",
                        "f64-vec-len",
                        "i64-vec-len",
                        "f32-vec-len",
                        "i64-popcnt",
                        "i64-ctz",
                        "i64-clz",
                        "i32-vec-len",
                        "i32-vec-ref",
                        "u8-vec-len",
                        "u8-vec-ref",
                        "u8-vec-sum"
                    )
                )

# Identifies runtime-invoked stdlib hook functions excluded from internal fixnum-parameter specialization.
def xa_fp_std_hook_p(fn):
    return (
        al_equal(fn, "xa-std-parse-lisp") or
        (
            al_equal(fn, "xa-std-format-sexp") or
            (
                al_equal(fn, "xa-std-sort-keys") or
                (al_equal(fn, "xa-std-format-program") or al_equal(fn, "xa-std-f64-parse"))
            )
        )
    )

# Decides whether a function has closed call sites (local or unexported in whole-program build) eligible
# for fixparam inference.
def xa_fp_can_seed_p(fn, mod, hasexps, expset):
    if (al_truthy(hasexps) and (al_bool((xa_sb_has_p(fn, expset) is None)) is None)):
        return None
    else:
        lhit = xa_sb_get(fn, xa_cmod_xcmlocals(mod))
        if ((al_bool((lhit is None)) is None) and al_truthy(tail(lhit))):
            return True
        elif (al_truthy(hasexps) and al_equal(al_len(xa_cmod_xcmobjpfx(mod)), 0)):
            if al_truthy(xa_fp_std_hook_p(fn)):
                return None
            else:
                return True
        else:
            return None

# Seeds candidate internal functions into the fixparam table with initial per-parameter flags (1 if
# unmutated, 0 if mutated).
def xa_fp_seed_locals(names, mod, hasexps, expset, tbl):
    if (names is None):
        return tbl
    else:
        fn = head(names)
        if (xa_fp_can_seed_p(fn, mod, hasexps, expset) is None):
            return xa_fp_seed_locals(tail(names), mod, hasexps, expset, tbl)
        else:
            frec = xa_sb_get_val(fn, xa_cmod_xcmfuns(mod))
            arity = nth(1, frec)
            if al_equal(arity, 0):
                return xa_fp_seed_locals(tail(names), mod, hasexps, expset, tbl)
            else:
                body = nth(3, frec)
                mres = xa_analyze_fn_body_with(nth(2, frec), body)
                mset = nth(2, mres)
                flags = xa_fp_init_flags(nth(2, frec), mset, None)
                ent = [0, 0, flags]
                return xa_fp_seed_locals(tail(names), mod, hasexps, expset, xa_sb_put(fn, ent, tbl))

# Initializes per-parameter fixnum candidate flags to `1` for unmutated parameters and `0` for mutated ones.
def xa_fp_init_flags(params, mset, acc):
    if (params is None):
        return reverse(acc)
    else:
        pn = str(head(params))
        if (xa_sb_has_p(pn, mset) is None):
            return xa_fp_init_flags(tail(params), mset, cons(1, acc))
        else:
            return xa_fp_init_flags(tail(params), mset, cons(0, acc))

# Checks whether a variable name is currently proven fixnum in the local `pfix` AVL map.
def xa_fp_pfix_has_p(nm, pfix):
    hit = xa_avl_get(nm, pfix)
    return (tail(hit) if (al_bool((hit is None)) is None) else None)

# Tests whether a call argument is statically a fixnum expression or a known fixnum local variable.
def xa_fp_arg_fix_p(expr, pfix, funs):
    if al_truthy(xa_static_fix_expr_p(expr, pfix, funs)):
        return True
    elif symbolp(expr):
        return xa_fp_pfix_has_p(str(expr), pfix)
    else:
        return None

# Intersects a call site's argument fixnum-ness with the callee's parameter flags (preserving self-passing
# params in self-recursion).
def xa_fp_merge_args(args, pnames, flags, isself, pfix, funs, acc):
    if (flags is None):
        return reverse(acc)
    else:
        flg = head(flags)
        if al_equal(flg, 0):
            return xa_fp_merge_args(tail(args), tail(pnames), tail(flags), isself, pfix, funs, cons(0, acc))
        else:
            a0 = head(args)
            pn = head(pnames)
            if (al_truthy(isself) and symbolp(a0) and al_equal(str(a0), pn)):
                return xa_fp_merge_args(tail(args), tail(pnames), tail(flags), isself, pfix, funs, cons(1, acc))
            elif al_truthy(xa_fp_arg_fix_p(a0, pfix, funs)):
                return xa_fp_merge_args(tail(args), tail(pnames), tail(flags), isself, pfix, funs, cons(1, acc))
            else:
                return xa_fp_merge_args(tail(args), tail(pnames), tail(flags), isself, pfix, funs, cons(0, acc))

# Marks a function as escaped (first-class value or arity mismatch) so none of its parameters are assumed fixnum.
def xa_fp_mark_escape(nm, tbl):
    ent = xa_sb_get_val(nm, tbl)
    if (ent is None):
        return tbl
    else:
        nent = [head(ent), 1, nth(2, ent)]
        return xa_sb_put(nm, nent, tbl)

# Records a direct call site against the fixparam table, intersecting argument fixnum proofs or marking
# escape on arity mismatch.
def xa_fp_record_call(hname, args, curfn, pfix, mod, tbl):
    ent = xa_sb_get_val(hname, tbl)
    if (ent is None):
        return tbl
    elif al_equal(nth(1, ent), 1):
        return tbl
    else:
        funs = xa_cmod_xcmfuns(mod)
        frec = xa_sb_get_val(hname, funs)
        if (not al_equal(xa_list_len(args), nth(1, frec))):
            return xa_fp_mark_escape(hname, tbl)
        else:
            pnames = xa_be_leaf_sp_ty_list(nth(2, frec), None)
            isself = al_equal(hname, curfn)
            nflags = xa_fp_merge_args(args, pnames, nth(2, ent), isself, pfix, funs, None)
            if (al_equal(head(ent), 1) and al_equal(nflags, nth(2, ent))):
                return tbl
            else:
                return xa_sb_put(hname, [1, 0, nflags], tbl)

# Seeds a function's local `pfix` map from the previous pass's proven fixnum-parameter flags.
def xa_fp_seed_pfix(params, flags, acc):
    if (params is None):
        return acc
    else:
        pn = str(head(params))
        is1 = (pairp(flags) and al_equal(head(flags), 1))
        rflags = (tail(flags) if pairp(flags) else None)
        return xa_fp_seed_pfix(tail(params), rflags, xa_avl_put(pn, is1, acc))

# Extends `pfix` for a `let` body with unmutated bindings whose RHS expressions are proven fixnums.
def xa_fp_let_body_pfix(bnds, outerpfix, mset, funs, npfix):
    if (bnds is None):
        return npfix
    else:
        b = head(bnds)
        vn = str(head(b))
        rhs = nth(1, b)
        if ((xa_sb_has_p(vn, mset) is None) and al_truthy(xa_fp_arg_fix_p(rhs, outerpfix, funs))):
            return xa_fp_let_body_pfix(tail(bnds), outerpfix, mset, funs, xa_avl_put(vn, True, npfix))
        else:
            return xa_fp_let_body_pfix(tail(bnds), outerpfix, mset, funs, xa_avl_put(vn, None, npfix))

# Queues `let*` RHSs and incrementally propagates proven fixnum bindings into `pfix`.
def xa_fp_push_letstar(bnds, curpfix, mset, funs, stk):
    if (bnds is None):
        return cons(curpfix, stk)
    else:
        b = head(bnds)
        vn = str(head(b))
        rhs = nth(1, b)
        s1 = cons(cons(rhs, curpfix), stk)
        npfix = (
            xa_avl_put(vn, True, curpfix)
            if ((xa_sb_has_p(vn, mset) is None) and al_truthy(xa_fp_arg_fix_p(rhs, curpfix, funs)))
            else xa_avl_put(vn, None, curpfix)
        )
        return xa_fp_push_letstar(tail(bnds), npfix, mset, funs, s1)

# Pushes only compound forms and symbols present in `tbl` paired with `pfix` onto the fixparam scan stack.
def xa_fp_push_exprs_tbl(pfix, tbl, acc, xs):
    if (xs is None):
        return acc
    else:
        x = head(xs)
        return xa_fp_push_exprs_tbl(pfix, tbl, (
            cons(cons(x, pfix), acc)
            if (pairp(x) or (symbolp(x) and al_truthy(xa_sb_has_p(str(x), tbl))))
            else acc
        ), tail(xs))

# Explicit-stack call-site and escape scanner driving inter-procedural fixnum-parameter inference.
def xa_fp_scan_loop(stk, curfn, mset, mod, tbl):
    if (stk is None):
        return tbl
    else:
        top = head(stk)
        rem = tail(stk)
        expr = head(top)
        pfix = tail(top)
        if symbolp(expr):
            nm = str(expr)
            return xa_fp_scan_loop(rem, curfn, mset, mod, (xa_fp_mark_escape(nm, tbl) if al_truthy(xa_sb_has_p(nm, tbl)) else tbl))
        elif (pairp(expr) is None):
            return xa_fp_scan_loop(rem, curfn, mset, mod, tbl)
        else:
            hd = head(expr)
            args = tail(expr)
            if (symbolp(hd) is None):
                return xa_fp_scan_loop(xa_fp_push_exprs_tbl(pfix, tbl, rem, expr), curfn, mset, mod, tbl)
            else:
                __xar_case_k = hd
                if al_equal(__xar_case_k, sym("quote")):
                    return xa_fp_scan_loop(rem, curfn, mset, mod, tbl)
                elif al_equal(__xar_case_k, sym("case")):
                    return xa_fp_scan_loop(cons(cons(head(args), pfix), xa_push_case_clauses(tail(args), pfix, rem)), curfn, mset, mod, tbl)
                elif al_equal(__xar_case_k, sym("let")):
                    return xa_fp_scan_let(args, pfix, rem, curfn, mset, mod, tbl)
                elif al_equal(__xar_case_k, sym("let*")):
                    return xa_fp_scan_letstar(args, pfix, rem, curfn, mset, mod, tbl)
                elif al_equal(__xar_case_k, sym("mv-let")):
                    return xa_fp_scan_mvlet(args, pfix, rem, curfn, mset, mod, tbl)
                elif al_equal(__xar_case_k, sym("lambda")):
                    return xa_fp_scan_lam(args, pfix, rem, curfn, mset, mod, tbl)
                elif al_equal(__xar_case_k, sym("cond")):
                    return xa_fp_scan_loop(xa_push_cond_clauses(args, pfix, rem), curfn, mset, mod, tbl)
                else:
                    hname = str(hd)
                    if ((al_len(hname) > 0) and al_num_eq(al_at(hname, 0), 95)):
                        if al_equal(hname, "__xa_vec_lit"):
                            return xa_fp_scan_loop(rem, curfn, mset, mod, tbl)
                        elif al_equal(hname, "__xa_uniq"):
                            return xa_fp_scan_loop((cons(cons(nth(1, args), pfix), rem) if pairp(tail(args)) else rem), curfn, mset, mod, tbl)
                        else:
                            tbl2 = (
                                xa_fp_record_call(hname, args, curfn, pfix, mod, tbl)
                                if (al_truthy(xa_sb_has_p(hname, tbl)) and (xa_sb_has_p(hname, pfix) is None))
                                else tbl
                            )
                            return xa_fp_scan_loop(xa_fp_push_exprs_tbl(pfix, tbl2, rem, args), curfn, mset, mod, tbl2)
                    else:
                        tbl2 = (
                            xa_fp_record_call(hname, args, curfn, pfix, mod, tbl)
                            if (al_truthy(xa_sb_has_p(hname, tbl)) and (xa_sb_has_p(hname, pfix) is None))
                            else tbl
                        )
                        return xa_fp_scan_loop(xa_fp_push_exprs_tbl(pfix, tbl2, rem, args), curfn, mset, mod, tbl2)

# Fixparam scan step for `let`: scans RHSs in outer `pfix` and body with inferred fixnum bindings.
def xa_fp_scan_let(args, pfix, rem, curfn, mset, mod, tbl):
    bnds = head(args)
    body = tail(args)
    s1 = xa_push_let_rhss(bnds, pfix, rem)
    bpfix = xa_fp_let_body_pfix(bnds, pfix, mset, xa_cmod_xcmfuns(mod), pfix)
    return xa_fp_scan_loop(xa_push_exprs_with(bpfix, s1, body), curfn, mset, mod, tbl)

# Fixparam scan step for `let*` threading sequential fixnum binding facts through RHSs and body.
def xa_fp_scan_letstar(args, pfix, rem, curfn, mset, mod, tbl):
    bnds = head(args)
    body = tail(args)
    res = xa_fp_push_letstar(bnds, pfix, mset, xa_cmod_xcmfuns(mod), rem)
    return xa_fp_scan_loop(xa_push_exprs_with(head(res), tail(res), body), curfn, mset, mod, tbl)

# Fixparam scan step for `mv-let`, shadowing multi-value bound names to unknown in the body.
def xa_fp_scan_mvlet(args, pfix, rem, curfn, mset, mod, tbl):
    vars = xa_pure_param_names(head(args), None)
    prod = nth(1, args)
    body = tail(tail(args))
    s1 = cons(cons(prod, pfix), rem)
    npfix = xa_cc_mut_shadow_syms(vars, pfix)
    return xa_fp_scan_loop(xa_push_exprs_with(npfix, s1, body), curfn, mset, mod, tbl)

# Fixparam scan step for `lambda`, shadowing parameter names to unknown in the body.
def xa_fp_scan_lam(args, pfix, rem, curfn, mset, mod, tbl):
    lh = xa_parse_lambda_hdr(args)
    ps = nth(1, lh)
    body = nth(4, lh)
    npfix = xa_cc_mut_shadow_syms(ps, pfix)
    return xa_fp_scan_loop(xa_push_exprs_with(npfix, rem, body), curfn, mset, mod, tbl)

# Precomputes `(fn params body mset)` records for functions mentioning any candidate in `raw0`, reusing `mres-tbl`.
def xa_fp_prepare_defuns_with(names, funs, raw0, mres_tbl, acc):
    if (names is None):
        return reverse(acc)
    else:
        fn = head(names)
        frec = xa_sb_get_val(fn, funs)
        body = nth(3, frec)
        if ((body is None) or (xa_o2_body_mentions_tbl_loop(body, raw0) is None)):
            return xa_fp_prepare_defuns_with(tail(names), funs, raw0, mres_tbl, acc)
        else:
            params = nth(2, frec)
            mhit = xa_sb_get_val(fn, mres_tbl)
            mset = (nth(2, mhit) if (not (mhit is None)) else nth(2, xa_analyze_fn_body_with(params, body)))
            return xa_fp_prepare_defuns_with(tail(names), funs, raw0, mres_tbl, cons([fn, params, body, mset], acc))

# Scans all prepared function bodies using the current known fixparam table to refine callee parameter flags.
def xa_fp_scan_defuns(defs, known, mod, tbl):
    if (defs is None):
        return tbl
    else:
        rec = head(defs)
        fn = head(rec)
        params = nth(1, rec)
        body = nth(2, rec)
        mset = nth(3, rec)
        pfix0 = xa_fp_seed_pfix(params, xa_sb_get_val(fn, known), None)
        stk0 = xa_push_exprs_with(pfix0, None, body)
        return xa_fp_scan_defuns(tail(defs), known, mod, xa_fp_scan_loop(stk0, fn, mset, mod, tbl))

# Extracts proven fixparam flag lists for non-escaped functions that were called at least once.
def xa_fp_finalize(names, rawtbl, out):
    if (names is None):
        return out
    else:
        fn = head(names)
        ent = xa_sb_get_val(fn, rawtbl)
        if (ent is None):
            return xa_fp_finalize(tail(names), rawtbl, out)
        elif (al_equal(head(ent), 1) and al_equal(nth(1, ent), 0)):
            return xa_fp_finalize(tail(names), rawtbl, xa_sb_put(fn, nth(2, ent), out))
        else:
            return xa_fp_finalize(tail(names), rawtbl, out)

# Executes one full fixparam analysis sweep over all functions and top-level forms and finalizes proven flags.
def xa_fp_run_pass(names, defs, tops, known, mod, raw0):
    r1 = xa_fp_scan_defuns(defs, known, mod, raw0)
    r2 = (
        r1
        if ((tops is None) or (xa_o2_body_mentions_tbl_loop(tops, r1) is None))
        else xa_fp_scan_loop(xa_push_exprs_with(None, None, tops), "", None, mod, r1)
    )
    return xa_fp_finalize(names, r2, None)

# Up-to-3-pass inter-procedural fixnum-parameter inference reusing precomputed `mres-tbl` entries.
def xa_infer_fixparams_with(mod, mres_tbl):
    exps = xa_cmod_xcmexports(mod)
    hasexps = al_bool((al_bool((exps is None)) is None))
    expset = xa_str_list_to_avl(exps, None)
    names = xa_cmod_xcmfunord(mod)
    raw0 = xa_fp_seed_locals(names, mod, hasexps, expset, None)
    if (raw0 is None):
        return mod
    else:
        tops = xa_cmod_xcmtops(mod)
        defs = xa_fp_prepare_defuns_with(names, xa_cmod_xcmfuns(mod), raw0, mres_tbl, None)
        fix1 = xa_fp_run_pass(names, defs, tops, None, mod, raw0)
        fix2 = (None if (fix1 is None) else xa_fp_run_pass(names, defs, tops, fix1, mod, raw0))
        fix3 = (fix2 if al_equal(fix1, fix2) else xa_fp_run_pass(names, defs, tops, fix2, mod, raw0))
        v = tail(tail(tail(mod)))
        return xa_cmod_with_v(mod, map_put(v, 17, fix3))

# Up-to-3-pass inter-procedural fixnum-parameter inference populating `xcmfixparams` (slot 17) to skip
# fixnum tag checks.
def xa_infer_fixparams(mod):
    return xa_infer_fixparams_with(mod, None)

