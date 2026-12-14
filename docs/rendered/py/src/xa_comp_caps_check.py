# [Alien pure view (python) | 168 fns, 0 structs | 0 effectful]
# effects: pmap=2
def al_vec_push(v, x):
    if not isinstance(v, list): raise TypeError("vec-push: expected vector")
    if len(v) >= 33554432: raise IndexError("vector size limit exceeded")
    return [*v, x]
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

# Seeds candidate non-`!dyn` indirect-calling functions whose only dynamic calls target unshadowed parameters
# (a function passing an unchecked `'dyn` value to an effect-typed callback parameter never qualifies).
def xa_fncap_init_cands(names, fncaps, funs, info, globs, stypes, acc):
    if (names is None):
        return acc
    else:
        fn = head(names)
        rec = xa_sb_get_val(fn, info)
        if ((rec is None) or (nth(1, rec) is None) or al_truthy(xa_fncap_targs_has_dyn_p(nth(10, rec)))):
            return xa_fncap_init_cands(tail(names), fncaps, funs, info, globs, stypes, acc)
        else:
            chit = xa_sb_get(fn, fncaps)
            cspec = (None if ((chit is None) or (tail(chit) is None)) else tail(chit))
            dcaps = (None if (cspec is None) else head(cspec))
            hasdyn = xa_str_in_list_p("dyn", dcaps)
            if al_truthy(hasdyn):
                return xa_fncap_init_cands(tail(names), fncaps, funs, info, globs, stypes, acc)
            else:
                frec = xa_sb_get_val(fn, funs)
                if ((frec is None) or (nth(3, frec) is None)):
                    return xa_fncap_init_cands(tail(names), fncaps, funs, info, globs, stypes, acc)
                else:
                    pnames = xa_pure_param_names(nth(2, frec), None)
                    pmap = xa_fncap_param_idx_map(pnames, 0, None)
                    pidxs = xa_fncap_param_ind_loop(
                        xa_push_exprs_with(None, None, nth(3, frec)),
                        pmap,
                        pnames,
                        funs,
                        info,
                        globs,
                        stypes,
                        None
                    )
                    if (al_eq(pidxs, sym("bad")) or (pidxs is None)):
                        return xa_fncap_init_cands(tail(names), fncaps, funs, info, globs, stypes, acc)
                    else:
                        return xa_fncap_init_cands(tail(names), fncaps, funs, info, globs, stypes, xa_sb_put(fn, cons(True, pidxs), acc))

# Pushes a list of expressions tagged with `(sh . all-lex)` onto the call-site verification stack.
def xa_fncap_s_push(exprs, sh, all_lex, stk):
    if (exprs is None):
        return stk
    else:
        return xa_fncap_s_push(tail(exprs), sh, all_lex, cons([head(exprs), sh, all_lex], stk))

# Pushes `let` RHS expressions onto the call-site verification stack.
def xa_fncap_s_push_let_rhss(bnds, sh, all_lex, stk):
    if (bnds is None):
        return stk
    else:
        b = head(bnds)
        s1 = (cons([nth(1, b), sh, all_lex], stk) if (pairp(b) and pairp(tail(b))) else stk)
        return xa_fncap_s_push_let_rhss(tail(bnds), sh, all_lex, s1)

# Pushes sequential `let*` RHS expressions onto the call-site verification stack, returning `(final-sh final-lex . stk)`.
def xa_fncap_s_push_letstar(bnds, sh, all_lex, stk):
    if (bnds is None):
        return cons(cons(sh, all_lex), stk)
    else:
        b = head(bnds)
        s1 = (cons([nth(1, b), sh, all_lex], stk) if (pairp(b) and pairp(tail(b))) else stk)
        bns = xa_o2_let_bnd_names([b], None)
        nsh = xa_sym_set_add_list(bns, sh)
        nlex = xa_sym_set_add_list(bns, all_lex)
        return xa_fncap_s_push_letstar(tail(bnds), nsh, nlex, s1)

# Pushes `cond` clause expressions onto the call-site verification stack.
def xa_fncap_s_push_cond(cls, sh, all_lex, stk):
    if (cls is None):
        return stk
    else:
        cl = head(cls)
        s1 = (xa_fncap_s_push(cl, sh, all_lex, stk) if pairp(cl) else stk)
        return xa_fncap_s_push_cond(tail(cls), sh, all_lex, s1)

# Pushes `case` arm bodies onto the call-site verification stack.
def xa_fncap_s_push_case(cls, sh, all_lex, stk):
    if (cls is None):
        return stk
    else:
        cl = head(cls)
        s1 = (xa_fncap_s_push(tail(cl), sh, all_lex, stk) if pairp(cl) else stk)
        return xa_fncap_s_push_case(tail(cls), sh, all_lex, s1)

# Tests whether one argument passed to a candidate pure HO function is statically pure and indirection-free (a function
# with effect-typed callback parameters never is: the candidate calls it with unchecked arguments).
def xa_fncap_pure_ho_arg_p(arg, sh, all_lex, cur_fn, cur_pmap, target_fn, target_idx, funs, info, globs, fncaps, stypes):
    if ((not (cur_fn is None)) and
        al_equal(cur_fn, target_fn) and
        symbolp(arg) and
        (xa_sb_has_p(str(arg), sh) is None)):
        ph = xa_avl_get(str(arg), cur_pmap)
        return (al_bool((not (ph is None))) and al_equal(tail(ph), target_idx))
    elif al_truthy(xa_fncap_is_inline_lam_p(arg)):
        lh = xa_parse_lambda_hdr(tail(arg))
        nbnd = xa_sym_set_add_list(nth(1, lh), all_lex)
        lr = xa_fncap_analyze_lam_work(
            [[nbnd, nth(4, lh)]],
            funs,
            0,
            None,
            None,
            None,
            None,
            None,
            None,
            None,
            0,
            None,
            None,
            None,
            [stypes, ("<top-level>" if (cur_fn is None) else cur_fn), None]
        )
        return (
            al_bool((nth(1, lr) is None)) and
            (
                al_bool((xa_fncap_lam_eff_p(lr, funs, info, globs, fncaps, stypes) is None)) and
                al_bool((xa_fncap_has_unknown_ext_p(nth(3, lr), funs, globs) is None))
            )
        )
    elif (symbolp(arg) and (xa_sb_has_p(str(arg), all_lex) is None)):
        anm = str(arg)
        if al_truthy(xa_sb_has_p(anm, funs)):
            arec = xa_sb_get_val(anm, info)
            return (
                al_equal(xa_fncap_fn_mask(anm, info, globs), 0) and
                (
                    al_bool((xa_fncap_unknown_ext_p(anm, funs, info, globs) is None)) and
                    (
                        al_bool((xa_fncap_fn_hasdyn_p(anm, fncaps, info, globs) is None)) and
                        (
                            (al_bool((stypes is None)) or al_bool((xa_sb_get_val((" ?fneffdecl:" + anm), stypes) is None))) and
                            (
                                al_bool((not (arec is None))) and
                                (al_bool((nth(1, arec) is None)) and al_bool((xa_fncap_callee_eff_params(anm, stypes) is None)))
                            )
                        )
                    )
                )
            )
        else:
            return (
                al_bool((not (xa_builtin_info(xa_bi_name(anm)) is None))) and
                (
                    al_bool((xa_extern_c_p(anm, stypes) is None)) and
                    (al_bool((xa_op_required_cap(anm) is None)) and al_bool((xa_fncap_ho_kind(anm) is None)))
                )
            )
    else:
        return None

# Verifies every dynamically-called parameter index of `target-fn` receives a statically pure argument at one call site.
def xa_fncap_cand_args_ok_p(pidxs, args, sh, all_lex, cur_fn, cur_pmap, target_fn, funs, info, globs, fncaps, stypes):
    if (pidxs is None):
        return True
    elif al_truthy(xa_fncap_pure_ho_arg_p(nth(head(pidxs), args), sh, all_lex, cur_fn, cur_pmap, target_fn, head(pidxs), funs, info, globs, fncaps, stypes)):
        return xa_fncap_cand_args_ok_p(tail(pidxs), args, sh, all_lex, cur_fn, cur_pmap, target_fn, funs, info, globs, fncaps, stypes)
    else:
        return None

# Walks expressions to disqualify any candidate HO function that escapes as a value or receives a non-pure arg.
def xa_fncap_verify_sites_loop(stk, cur_fn, cur_pmap, funs, info, globs, fncaps, stypes, cands):
    if ((stk is None) or (cands is None)):
        return cands
    else:
        it = head(stk)
        rem = tail(stk)
        expr = nth(0, it)
        sh = nth(1, it)
        all_lex = nth(2, it)
        if symbolp(expr):
            nm = str(expr)
            if ((xa_sb_has_p(nm, all_lex) is None) and (not (xa_sb_get_val(nm, cands) is None))):
                return xa_fncap_verify_sites_loop(rem, cur_fn, cur_pmap, funs, info, globs, fncaps, stypes, xa_sb_put(nm, None, cands))
            else:
                return xa_fncap_verify_sites_loop(rem, cur_fn, cur_pmap, funs, info, globs, fncaps, stypes, cands)
        elif (pairp(expr) is None):
            return xa_fncap_verify_sites_loop(rem, cur_fn, cur_pmap, funs, info, globs, fncaps, stypes, cands)
        else:
            hd = head(expr)
            args = tail(expr)
            if (symbolp(hd) is None):
                return xa_fncap_verify_sites_loop(xa_fncap_s_push(expr, sh, all_lex, rem), cur_fn, cur_pmap, funs, info, globs, fncaps, stypes, cands)
            else:
                __xar_case_k = hd
                if al_equal(__xar_case_k, sym("quote")):
                    return xa_fncap_verify_sites_loop(rem, cur_fn, cur_pmap, funs, info, globs, fncaps, stypes, cands)
                elif al_equal(__xar_case_k, sym("let")):
                    if ((pairp(args) is None) or (pairp(tail(args)) is None)):
                        return xa_fncap_verify_sites_loop(rem, cur_fn, cur_pmap, funs, info, globs, fncaps, stypes, cands)
                    else:
                        bnds = head(args)
                        s1 = xa_fncap_s_push_let_rhss(bnds, sh, all_lex, rem)
                        bns = xa_o2_let_bnd_names(bnds, None)
                        nsh = xa_sym_set_add_list(bns, sh)
                        nlex = xa_sym_set_add_list(bns, all_lex)
                        return xa_fncap_verify_sites_loop(xa_fncap_s_push(tail(args), nsh, nlex, s1), cur_fn, cur_pmap, funs, info, globs, fncaps, stypes, cands)
                elif al_equal(__xar_case_k, sym("let*")):
                    if ((pairp(args) is None) or (pairp(tail(args)) is None)):
                        return xa_fncap_verify_sites_loop(rem, cur_fn, cur_pmap, funs, info, globs, fncaps, stypes, cands)
                    else:
                        lr = xa_fncap_s_push_letstar(head(args), sh, all_lex, rem)
                        nsh = head(head(lr))
                        nlex = tail(head(lr))
                        return xa_fncap_verify_sites_loop(xa_fncap_s_push(tail(args), nsh, nlex, tail(lr)), cur_fn, cur_pmap, funs, info, globs, fncaps, stypes, cands)
                elif al_equal(__xar_case_k, sym("mv-let")) or al_equal(__xar_case_k, sym("bind")):
                    if ((pairp(args) is None) or (pairp(tail(args)) is None) or (pairp(tail(tail(args))) is None)):
                        return xa_fncap_verify_sites_loop(rem, cur_fn, cur_pmap, funs, info, globs, fncaps, stypes, cands)
                    else:
                        pns = xa_pure_param_names(head(args), None)
                        nsh = xa_sym_set_add_list(pns, sh)
                        nlex = xa_sym_set_add_list(pns, all_lex)
                        s1 = cons([nth(1, args), sh, all_lex], xa_fncap_s_push(tail(tail(args)), nsh, nlex, rem))
                        return xa_fncap_verify_sites_loop(s1, cur_fn, cur_pmap, funs, info, globs, fncaps, stypes, cands)
                elif al_equal(__xar_case_k, sym("lambda")):
                    if (pairp(args) is None):
                        return xa_fncap_verify_sites_loop(rem, cur_fn, cur_pmap, funs, info, globs, fncaps, stypes, cands)
                    else:
                        lh = xa_parse_lambda_hdr(args)
                        pns = nth(1, lh)
                        nsh = xa_sym_set_add_list(pns, sh)
                        nlex = xa_sym_set_add_list(pns, all_lex)
                        return xa_fncap_verify_sites_loop(xa_fncap_s_push(nth(4, lh), nsh, nlex, rem), cur_fn, cur_pmap, funs, info, globs, fncaps, stypes, cands)
                elif al_equal(__xar_case_k, sym("cond")):
                    return xa_fncap_verify_sites_loop(xa_fncap_s_push_cond(args, sh, all_lex, rem), cur_fn, cur_pmap, funs, info, globs, fncaps, stypes, cands)
                elif al_equal(__xar_case_k, sym("case")):
                    if (pairp(args) is None):
                        return xa_fncap_verify_sites_loop(rem, cur_fn, cur_pmap, funs, info, globs, fncaps, stypes, cands)
                    else:
                        return xa_fncap_verify_sites_loop(cons([head(args), sh, all_lex], xa_fncap_s_push_case(tail(args), sh, all_lex, rem)), cur_fn, cur_pmap, funs, info, globs, fncaps, stypes, cands)
                elif al_equal(__xar_case_k, sym("if")) or al_equal(__xar_case_k, sym("and")) or al_equal(__xar_case_k, sym("or")) or al_equal(__xar_case_k, sym("progn")) or al_equal(__xar_case_k, sym("catch-return")) or al_equal(__xar_case_k, sym("return-val")) or al_equal(__xar_case_k, sym("values")) or al_equal(__xar_case_k, sym("with-arena")):
                    return xa_fncap_verify_sites_loop(xa_fncap_s_push(args, sh, all_lex, rem), cur_fn, cur_pmap, funs, info, globs, fncaps, stypes, cands)
                else:
                    hn = str(hd)
                    if al_equal(hn, "__xa_vec_lit"):
                        return xa_fncap_verify_sites_loop(rem, cur_fn, cur_pmap, funs, info, globs, fncaps, stypes, cands)
                    elif (al_equal(hn, "__xa_setq") or al_equal(hn, "__xa_uniq")):
                        s1 = (cons([nth(1, args), sh, all_lex], rem) if pairp(tail(args)) else rem)
                        return xa_fncap_verify_sites_loop(s1, cur_fn, cur_pmap, funs, info, globs, fncaps, stypes, cands)
                    elif al_equal(hn, "__xa_while"):
                        return xa_fncap_verify_sites_loop(xa_fncap_s_push(args, sh, all_lex, rem), cur_fn, cur_pmap, funs, info, globs, fncaps, stypes, cands)
                    elif ((xa_sb_has_p(hn, all_lex) is None) and (not (xa_sb_get_val(hn, cands) is None))):
                        ce = xa_sb_get_val(hn, cands)
                        frec = xa_sb_get_val(hn, funs)
                        ok = (
                            (
                                xa_fncap_cand_args_ok_p(tail(ce), args, sh, all_lex, cur_fn, cur_pmap, hn, funs, info, globs, fncaps, stypes)
                                if al_num_eq(xa_list_len(args), nth(1, frec))
                                else None
                            )
                            if (not (frec is None))
                            else None
                        )
                        cands1 = (cands if al_truthy(ok) else xa_sb_put(hn, None, cands))
                        return xa_fncap_verify_sites_loop(xa_fncap_s_push(args, sh, all_lex, rem), cur_fn, cur_pmap, funs, info, globs, fncaps, stypes, cands1)
                    else:
                        return xa_fncap_verify_sites_loop(xa_fncap_s_push(args, sh, all_lex, rem), cur_fn, cur_pmap, funs, info, globs, fncaps, stypes, cands)

# Runs call-site and escape verification for candidate pure HO functions across all module function bodies.
def xa_fncap_verify_all_fns(names, funs, info, globs, fncaps, stypes, cands):
    if ((names is None) or (cands is None)):
        return cands
    else:
        fn = head(names)
        frec = xa_sb_get_val(fn, funs)
        if ((frec is None) or (nth(3, frec) is None)):
            return xa_fncap_verify_all_fns(tail(names), funs, info, globs, fncaps, stypes, cands)
        else:
            pnames = xa_pure_param_names(nth(2, frec), None)
            pmap = xa_fncap_param_idx_map(pnames, 0, None)
            plex = xa_sym_set_add_list(pnames, None)
            cands1 = xa_fncap_verify_sites_loop(xa_fncap_s_push(nth(3, frec), None, plex, None), fn, pmap, funs, info, globs, fncaps, stypes, cands)
            return xa_fncap_verify_all_fns(tail(names), funs, info, globs, fncaps, stypes, cands1)

# Computes verified pure-HO candidates for whole-program `has-ee` builds (functions whose only dynamic calls
# target unshadowed parameters, never escape as values, and receive only statically pure indirection-free args).
def xa_fncap_safe_ind_info(names, funs, info, globs, fncaps, stypes, xcmtops):
    __th_1 = None
    __th_2 = xa_fncap_init_cands(names, fncaps, funs, info, globs, stypes, __th_1)
    __th_3 = xa_fncap_verify_all_fns(names, funs, info, globs, fncaps, stypes, __th_2)
    return xa_fncap_verify_sites_loop(xa_fncap_s_push(xcmtops, None, None, None), None, None, funs, info, globs, fncaps, stypes, __th_3)

# Pass 2 of capability enforcement: requires `!dyn` on any function making an UNACCOUNTED dynamic closure
# call when `has-ee` is set. A call whose target the effect checker already charges (`'tracked`, a callback
# read out of an effect-parameterized container or struct field) is exempt, and never counts as the
# `PURE_IND_CALL` an escaping effectful closure may not be linked against.
def xa_fncap_pass2_loop(names, fncaps, info, stypes, has_ee, has_pi, safe_info):
    if (names is None):
        return has_pi
    else:
        fn = head(names)
        rec = xa_sb_get_val(fn, info)
        if (rec is None):
            return xa_fncap_pass2_loop(tail(names), fncaps, info, stypes, has_ee, has_pi, safe_info)
        else:
            pi0 = xa_fncap_check_pmap_ind(fn, nth(6, rec), nth(7, rec), info, stypes, has_ee, has_pi)
            if (nth(1, rec) is None):
                return xa_fncap_pass2_loop(tail(names), fncaps, info, stypes, has_ee, pi0, safe_info)
            else:
                chit = xa_sb_get(fn, fncaps)
                cspec = (None if ((chit is None) or (tail(chit) is None)) else tail(chit))
                dcaps = (None if (cspec is None) else head(cspec))
                trkd = al_eq(nth(1, rec), sym("tracked"))
                hasdyn = xa_str_in_list_p("dyn", dcaps)
                if al_truthy(has_ee):
                    if (al_truthy(hasdyn) or
                        al_truthy(trkd) or
                        ((not (safe_info is None)) and (not (xa_sb_get_val(fn, safe_info) is None)))):
                        return xa_fncap_pass2_loop(tail(names), fncaps, info, stypes, has_ee, pi0, safe_info)
                    else:
                        raise RuntimeError(("Capability error in " + (fn + ": dynamic closure call requires !dyn when module has escaping effectful closures")))
                else:
                    return xa_fncap_pass2_loop(tail(names), fncaps, info, stypes, has_ee, (pi0 if al_truthy(pi0) else (al_bool((hasdyn is None)) and al_bool((trkd is None)))), safe_info)

# Collects verified non-escaping `'fn` target names from `targs` (recursing into `'lamrec`) into `globs` as `" ?xcok <name>" -> mask`.
def xa_fncap_mark_targs_clo_ok(stk, info, globs, acc):
    if (stk is None):
        return acc
    else:
        ta = head(stk)
        rem = tail(stk)
        kind = nth(3, ta)
        aval = nth(4, ta)
        if al_eq(kind, sym("fn")):
            m = xa_fncap_fn_mask(aval, info, globs)
            return xa_fncap_mark_targs_clo_ok(rem, info, globs, (xa_sb_put((" ?xcok " + string_downcase(aval)), m, acc) if (not al_equal(m, 0)) else acc))
        elif al_eq(kind, sym("lamrec")):
            return xa_fncap_mark_targs_clo_ok(xa_append_fast(nth(9, aval), rem), info, globs, acc)
        else:
            return xa_fncap_mark_targs_clo_ok(rem, info, globs, acc)

# Records `" ?xcok <name>"` for every verified effect-typed/effect-poly `'fn` argument across all functions in `info`.
def xa_fncap_mark_all_clo_ok(names, info, globs, acc):
    if (names is None):
        return acc
    else:
        rec = xa_sb_get_val(head(names), info)
        return xa_fncap_mark_all_clo_ok(tail(names), info, globs, (
            acc
            if ((rec is None) or (nth(10, rec) is None))
            else xa_fncap_mark_targs_clo_ok(nth(10, rec), info, globs, acc)
        ))

# Records `" ?xsafe <fn>" -> pidxs` in `globs` for every verified pure higher-order candidate in `safe-info` (its
# dynamically called parameter indices), so `xa-gtyp-chk-pure-ho-args` checks each argument passed there against the
# types the checker inferred, including the parameters of an unannotated lambda, which this pass cannot see.
def xa_fncap_mark_safe(names, safe_info, acc):
    if (names is None):
        return acc
    else:
        ce = xa_sb_get_val(head(names), safe_info)
        return xa_fncap_mark_safe(tail(names), safe_info, (
            xa_sb_put((" ?xsafe " + string_downcase(head(names))), tail(ce), acc)
            if (pairp(ce) and pairp(tail(ce)))
            else acc
        ))

# Top-level per-function capability verifier enforcing pure-by-default, effect-annotated/polymorphic function
# bounds, `!dyn` isolation, worker purity, and `.xao2` ` ?xf`/` ?xe`/` ?xi` metadata.
def xa_check_fn_caps_mod(mod, check_mod_p):
    "Enforce pure-by-default functions, effect-checked closures, !dyn, and cross-XAO2 caps across module."
    _cbv = xa_ffi_check_callbacks_early(mod)
    names = xa_cmod_xcmfunord(mod)
    funs = xa_cmod_xcmfuns(mod)
    globs0 = xa_cmod_xcmglobs(mod)
    fncaps = xa_cmod_fncaps(mod)
    tt0 = xa_cmod_typtbl(mod)
    stypes = (None if (tt0 is None) else head(tail(tt0)))
    modcaps = xa_cmod_caps(mod)
    hasmc = al_bool((not (modcaps is None)))
    allowed = (tail(modcaps) if al_truthy(hasmc) else None)
    notc = al_bool((not (xa_nth_safe(6, xa_cmod_cflags(mod)) is None)))
    ut_pre = xa_uq_build_tbl(funs, xa_cmod_utbl(mod), globs0)
    upstr = xa_fncap_build_upstr(ut_pre)
    fidx = xa_fncap_build_idx(stypes, upstr)
    ir = xa_fncap_init_info_par(names, fncaps, funs, globs0, stypes, notc, fidx, xa_cmod_sandbox_p(mod))
    info0 = nth(0, ir)
    depnames = nth(1, ir)
    hasu0 = nth(2, ir)
    uqfns = nth(3, ir)
    lafns = nth(4, ir)
    sqfns = nth(5, ir)
    info1 = xa_fncap_fp_loop(depnames, fncaps, info0, globs0, stypes)
    trec = xa_fncap_scan_exprs(
        xa_cmod_xcmtops(mod),
        None,
        funs,
        globs0,
        [stypes, "<top-level>", None, notc, None, None, fidx]
    )
    hasu = (hasu0 | nth(9, trec))
    p1 = xa_fncap_pass1_loop(names, fncaps, funs, info1, globs0, stypes, check_mod_p, allowed, hasmc, None)
    ee1 = head(p1)
    globs1 = tail(p1)
    _ttg = xa_fncap_check_targs_loop("<top-level>", None, nth(10, trec), funs, fncaps, info1, globs0, stypes)
    _tpf = xa_fncap_check_pmapfns("<top-level>", nth(6, trec), funs, info1, globs0)
    _tpl = xa_fncap_check_pelams("<top-level>", nth(7, trec), funs, info1, globs0, fncaps, stypes)
    ee2 = xa_fncap_check_escbis("<top-level>", None, True, nth(8, trec), ee1)
    ee3 = xa_fncap_check_escfns("<top-level>", None, True, nth(4, trec), funs, info1, globs0, ee2)
    ee4 = xa_fncap_check_elams(
        "<top-level>",
        None,
        True,
        nth(5, trec),
        funs,
        info1,
        globs0,
        fncaps,
        stypes,
        ee3
    )
    has_ee = (
        ee4
        if al_truthy(ee4)
        else al_or(
            xa_fncap_targs_dyn_ee_p(nth(10, trec), funs, fncaps, info1, globs0, stypes),
            lambda: al_or(
                xa_fncap_deps_ext_dyneff_p(nth(2, trec), info1, globs0),
                lambda: al_or(
                    xa_fncap_targs_cont_ee_p(nth(10, trec), None, funs, info1, globs0, stypes),
                    lambda: xa_fncap_any_cont_ee_p(names, funs, info1, globs0, stypes)
                )
            )
        )
    )
    pi0 = xa_fncap_check_pmap_ind("<top-level>", nth(6, trec), nth(7, trec), info1, stypes, has_ee, None)
    _tind = (
        raise_err("Capability error: top-level dynamic closure call not allowed when module has escaping effectful closures")
        if (al_eq(nth(1, trec), True) and al_truthy(has_ee))
        else (
            lambda tmask0:
                (
                    lambda tmask:
                        (
                            raise_err("Capability error in <top-level>: requires !dyn (top-level has no !dyn declaration)")
                            if (not al_equal((tmask & 256), 0))
                            else True
                        )
                )(xa_fncap_merge_targs(nth(10, trec), fncaps, info1, globs0, stypes, tmask0))
        )(xa_fncap_merge_deps(nth(2, trec), info1, globs0, nth(0, trec)))
    )
    safe_info = (
        xa_fncap_safe_ind_info(names, funs, info1, globs0, fncaps, stypes, xa_cmod_xcmtops(mod))
        if (al_truthy(has_ee) and al_equal(xa_cmod_xcmobjpfx(mod), ""))
        else None
    )
    pi1 = xa_fncap_pass2_loop(names, fncaps, info1, stypes, has_ee, pi0, safe_info)
    has_pi = (pi1 if al_truthy(pi1) else al_eq(nth(1, trec), True))
    globs1b = xa_fncap_mark_targs_clo_ok(nth(10, trec), info1, globs0, xa_fncap_mark_all_clo_ok(names, info1, globs0, globs1))
    globs1c = (
        globs1b
        if (safe_info is None)
        else xa_fncap_mark_safe(map_keys(safe_info), safe_info, globs1b)
    )
    globs2 = xa_sb_put(
        " ?xi ",
        (1 if al_truthy(has_pi) else 0),
        xa_sb_put(" ?xe ", (1 if al_truthy(has_ee) else 0), globs1c)
    )
    mod1 = xa_cmod_with_v(mod, map_put(tail(tail(tail(mod))), 2, globs2))
    has_real_u = al_bool((not al_equal((hasu & 1), 0)))
    has_let_ann = al_bool((not al_equal((hasu & 2), 0)))
    ut0 = xa_cmod_utbl(mod1)
    ut1 = (ut0 if al_truthy(xa_sb_has_p(" ?saw_uq_scan", ut0)) else xa_sb_put(" ?saw_uq_scan", True, ut0))
    ut2 = (
        xa_sb_put(" ?has_uniq_use", True, ut1)
        if (al_truthy(has_real_u) and (xa_sb_has_p(" ?has_uniq_use", ut1) is None))
        else ut1
    )
    ut3 = (
        xa_sb_put(" ?no_xu", True, ut2)
        if ((globs0 is None) and (xa_sb_has_p(" ?no_xu", ut2) is None))
        else ut2
    )
    ut4 = xa_sb_put(
        " ?saw_uq_mentions",
        True,
        xa_sb_put(
            " ?uq_hasu_funs",
            (None if al_num_eq(al_len(uqfns), 0) else uqfns),
            xa_sb_put(
                " ?saw_uq_hasu",
                True,
                xa_sb_put(" ?setq_fns", sqfns, xa_sb_put(" ?saw_setq_scan", True, ut3))
            )
        )
    )
    mod2 = xa_cmod_set_utbl(mod1, ut4)
    if al_truthy(has_let_ann):
        tt = xa_cmod_typtbl(mod2)
        ft = (None if (tt is None) else head(tt))
        __th_1 = (None if (tt is None) else head(tail(tt)))
        __th_2 = xa_sb_put(" ?has_gen", True, __th_1)
        __th_3 = xa_sb_put(" ?has_let_ann", True, __th_2)
        __th_4 = xa_sb_put(" ?let_ann_fns", lafns, __th_3)
        __th_5 = [ft, __th_4]
        return xa_cmod_set_typtbl(mod2, __th_5)
    else:
        return mod2

# Tests whether unique variable id `uid` has already been consumed in the `dead` state `(map . uid-list)`.
def xa_uq_dead_has_p(uid, dead):
    return xa_sb_has_p(uid, head(dead))

# Marks unique variable id `uid` as consumed in `dead` (idempotently recording it in both map and branch log).
def xa_uq_dead_mark(uid, dead):
    if al_truthy(xa_uq_dead_has_p(uid, dead)):
        return dead
    else:
        return cons(xa_sb_put(uid, True, head(dead)), cons(uid, tail(dead)))

# Joins consumed uids produced inside a branch (stopping at pre-branch tail) into acc.
def xa_uq_dead_join(br_uids, stop_uids, acc):
    if ((br_uids is None) or al_eq(br_uids, stop_uids)):
        return acc
    else:
        return xa_uq_dead_join(tail(br_uids), stop_uids, xa_uq_dead_mark(head(br_uids), acc))

# Extracts the lexical variable ownership AVL map from slot 0 of a uniqueness environment.
def xa_uq_env_vars(env):
    return nth(0, env)

# Extracts the enclosing `__xa_while` loop nesting depth from slot 1 of a uniqueness environment.
def xa_uq_env_ldepth(env):
    return nth(1, env)

# Extracts the enclosing `with-arena` nesting depth from slot 2 of a uniqueness environment.
def xa_uq_env_adepth(env):
    return nth(2, env)

# Extracts the closure-entry `uid` floor from slot 3 of a uniqueness environment: the first uid the innermost closure
# binds, so only an outer `!T` variable (uid below it) counts as captured.
def xa_uq_env_lamfloor(env):
    return nth(3, env)

# Replaces slot 0 (`vars`) in a uniqueness environment while preserving loop/arena/lambda depths.
def xa_uq_env_set_vars(env, nvars):
    return [nvars, xa_uq_env_ldepth(env), xa_uq_env_adepth(env), xa_uq_env_lamfloor(env)]

# Binds a list of non-unique (shared) variables into `vars` with monotonically increasing uids.
def xa_uq_bind_shared_list(syms, vars, ld, ad, uid):
    if (syms is None):
        return cons(vars, uid)
    else:
        nm = str(head(syms))
        return xa_uq_bind_shared_list(tail(syms), xa_avl_put(nm, [None, ld, ad, uid], vars), ld, ad, (uid + 1))

# Binds a function's formal parameters with their optional `!T` unique container base types at depth 0.
def xa_uq_bind_params(params, puniques, vars, uid):
    if (params is None):
        return cons(vars, uid)
    else:
        nm = str(head(params))
        ub = (None if (puniques is None) else head(puniques))
        rpu = (None if (puniques is None) else tail(puniques))
        ent = [ub, 0, 0, uid]
        return xa_uq_bind_params(tail(params), rpu, xa_avl_put(nm, ent, vars), (uid + 1))

# Consumes a `'uvar` ownership token into `'ufresh` (rejecting double-use or consuming outer unique vars inside loops).
def xa_uq_consume_any(val, env, dead, fn):
    if (pairp(val) and al_eq(head(val), sym("uvar"))):
        ubase = nth(1, val)
        vuid = nth(2, val)
        vnm = nth(3, val)
        vbld = nth(4, val)
        if al_truthy(xa_uq_dead_has_p(vuid, dead)):
            raise RuntimeError(("Uniqueness error: aliased/double use of unique variable " + vnm))
        elif (vbld < xa_uq_env_ldepth(env)):
            raise RuntimeError(("Uniqueness error: cannot consume outer unique variable " + (vnm + " inside loop")))
        else:
            return cons([sym("ufresh"), ubase], xa_uq_dead_mark(vuid, dead))
    else:
        return cons(val, dead)

# True when `base` is one of the six vector container bases produced by the family-polymorphic `vec-*` builtins.
def xa_uq_vecx_base_p(base):
    return xa_str_in(base, "vec", "i64-vec", "f64-vec", "f32-vec", "i32-vec", "u8-vec")

# Exact vector family base of a polymorphic `vec-*` call's first argument when it is a `!T`/`&T` variable, else `"!vecx"`.
def xa_uq_vecx_res_base(args, env):
    if (pairp(args) and symbolp(head(args))):
        hit = xa_avl_get(str(head(args)), xa_uq_env_vars(env))
        if (hit is None):
            return "!vecx"
        else:
            slot = nth(0, tail(hit))
            b = (slot if stringp(slot) else (nth(1, slot) if al_truthy(xa_bor_slot_p(slot)) else None))
            if (stringp(b) and al_truthy(xa_uq_vecx_base_p(b))):
                return b
            else:
                return "!vecx"
    else:
        return "!vecx"

# Requires a value to be an unconsumed unique handle matching `want` (or `"!any"`), consuming `'uvar` and
# verifying container base type.
def xa_uq_consume_to_uniq(val, want, msg, env, dead):
    if al_eq(val, sym("err")):
        return cons((sym("err") if al_equal(want, "!any") else [sym("ufresh"), want]), dead)
    elif (pairp(val) and al_eq(head(val), sym("uvar"))):
        ubase = nth(1, val)
        vuid = nth(2, val)
        vnm = nth(3, val)
        vbld = nth(4, val)
        if (not (al_equal(want, "!any") or al_equal(ubase, want))):
            raise RuntimeError((msg + (" (expected !" + (want + (", got !" + (ubase + ")"))))))
        elif al_truthy(xa_uq_dead_has_p(vuid, dead)):
            raise RuntimeError(("Uniqueness error: aliased/double use of unique variable " + vnm))
        elif (vbld < xa_uq_env_ldepth(env)):
            raise RuntimeError(("Uniqueness error: cannot consume outer unique variable " + (vnm + " inside loop")))
        else:
            return cons([sym("ufresh"), ubase], xa_uq_dead_mark(vuid, dead))
    elif (pairp(val) and al_eq(head(val), sym("ufresh"))):
        ubase = nth(1, val)
        if (al_equal(want, "!any") or al_equal(ubase, want)):
            return cons(val, dead)
        elif (al_equal(ubase, "!vecx") and al_truthy(xa_uq_vecx_base_p(want))):
            return cons([sym("ufresh"), want], dead)
        else:
            raise RuntimeError((msg + (" (expected !" + (want + (", got !" + (ubase + ")"))))))
    else:
        raise RuntimeError(msg)

# Joins uniqueness ownership results across control-flow branches: preserves `'ufresh` only when both
# reachable branches yield the same `!T`; a borrowed (`ubor`) arm makes the whole join borrowed.
def xa_uq_join_vals(v1, v2):
    if al_truthy(xa_bor_val_p(v1)):
        return v1
    elif al_truthy(xa_bor_val_p(v2)):
        return v2
    elif al_eq(v1, sym("err")):
        return v2
    elif al_eq(v2, sym("err")):
        return v1
    elif (pairp(v1) and pairp(v2) and al_eq(head(v1), sym("ufresh")) and al_eq(head(v2), sym("ufresh"))):
        b1 = nth(1, v1)
        b2 = nth(1, v2)
        if al_equal(b1, b2):
            return v1
        elif (al_equal(b1, "!vecx") and al_truthy(xa_uq_vecx_base_p(b2))):
            return v2
        elif (al_equal(b2, "!vecx") and al_truthy(xa_uq_vecx_base_p(b1))):
            return v1
        else:
            return sym("shared")
    else:
        return sym("shared")

# Unary read-only builtins (predicates, lengths, sums) that borrow a `!T` argument without consuming ownership.
def xa_uq_ro_1arg_p(hn):
    return xa_str_in(
        hn,
        "null",
        "not",
        "pairp",
        "symbolp",
        "stringp",
        "numberp",
        "functionp",
        "futurep",
        "vecp",
        "pvecp",
        "__xa_plain_vec_p",
        "mapp",
        "pidp",
        "slicep",
        "f64p",
        "i64-vecp",
        "f64-vecp",
        "f32-vecp",
        "i32-vecp",
        "u8-vecp",
        "len",
        "length",
        "vec-len",
        "i64-vec-len",
        "f64-vec-len",
        "f32-vec-len",
        "i32-vec-len",
        "u8-vec-len",
        "map-len",
        "map-keys",
        "strbuf-len",
        "strbuf-to-str",
        "strbufp",
        "i64-vec-sum",
        "f64-vec-sum",
        "f32-vec-sum",
        "i32-vec-sum",
        "u8-vec-sum"
    )

# Binary read-only builtins (indexing, map lookups, equality, dot products) that borrow `!T` arguments
# without consuming ownership.
def xa_uq_ro_2arg_p(hn):
    return xa_str_in(
        hn,
        "vec-ref",
        "__xa_par_ref",
        "i64-vec-ref",
        "f64-vec-ref",
        "f32-vec-ref",
        "i32-vec-ref",
        "u8-vec-ref",
        "u8-vec-u16-at",
        "u8-vec-u32-at",
        "u8-vec-u56-at",
        "at",
        "get",
        "has",
        "map-get",
        "map-has",
        "eq",
        "equal",
        "f64-vec-dot",
        "f32-vec-dot",
        "i32-vec-dot",
        "__xa_raw_f64_ref",
        "__xa_raw_i64_ref"
    )

# Maps fresh-allocating container constructors (`vec`, `make-map`, non-empty `map` literals,
# `*-vec-make`/`from-list`/`add`/`scale`) to their `!T` base type.
def xa_uq_fresh_prod_type(hn, argc):
    if (al_equal(argc, 1) and al_equal(hn, "strbuf-new")):
        return "strbuf"
    elif al_truthy(xa_str_in(hn, "vec", "__xa_par_vec")):
        return "vec"
    elif (al_equal(hn, "make-map") and al_equal(argc, 0)):
        return "map"
    elif (al_equal(hn, "map") and al_equal((argc % 2), 0)):
        return "map"
    elif ((al_equal(argc, 2) and al_truthy(xa_str_in(hn, "i64-vec-make", "ffi-read-i64-vec"))) or
        (al_equal(argc, 1) and al_equal(hn, "i64-vec-from-list"))):
        return "i64-vec"
    elif ((al_equal(argc, 1) and al_equal(hn, "f64-vec-from-list")) or
        (al_equal(argc, 2) and
            al_truthy(xa_str_in(hn, "f64-vec-make", "f64-vec-add", "f64-vec-mul", "f64-vec-scale", "ffi-read-f64-vec")))):
        return "f64-vec"
    elif ((al_equal(argc, 1) and al_equal(hn, "f32-vec-from-list")) or
        (al_equal(argc, 2) and al_truthy(xa_str_in(hn, "f32-vec-make", "f32-vec-add", "f32-vec-scale")))):
        return "f32-vec"
    elif ((al_equal(argc, 1) and al_equal(hn, "i32-vec-from-list")) or
        (al_equal(argc, 2) and al_truthy(xa_str_in(hn, "i32-vec-make", "i32-vec-add")))):
        return "i32-vec"
    elif ((al_equal(argc, 1) and al_equal(hn, "u8-vec-from-list")) or
        (al_equal(argc, 2) and
            al_truthy(xa_str_in(hn, "u8-vec-make", "ffi-read-bytes", "sys-fd-read-bytes")))):
        return "u8-vec"
    elif ((al_equal(argc, 2) and
            al_truthy(xa_str_in(hn, "vec-append", "vec-push", "vec-take", "vec-drop"))) or
        (al_equal(argc, 3) and al_equal(hn, "vec-sub")) or
        (al_equal(argc, 1) and al_equal(hn, "vec-tail"))):
        return "!vecx"
    else:
        return None

# Recognizes fresh-allocating vector/SIMD builtins that only borrow all their input arguments read-only.
def xa_uq_fresh_ro_p(hn, argc):
    return al_or(
        (
            xa_str_in(
                hn,
                "f64-vec-add",
                "f64-vec-mul",
                "f64-vec-scale",
                "f32-vec-add",
                "f32-vec-scale",
                "i32-vec-add",
                "vec-append",
                "vec-take",
                "vec-drop"
            )
            if al_equal(argc, 2)
            else None
        ),
        lambda: (
            (al_equal(argc, 3) and al_equal(hn, "vec-sub")) or
            (al_equal(argc, 1) and al_equal(hn, "vec-tail"))
        )
    )

# Index of the packed vector an in-place SIMD builtin updates while only borrowing its other arguments (the f32
# gather-dot builtins update their trailing out f64-vec, the f64 beam builtins and beam step their leading f64-vec,
# the diversity selection its leading i32-vec and `u8-vec-blit-2d` its destination u8-vec), else -1.
def xa_uq_ro_upd_idx(hn, argc):
    if (al_equal(argc, 8) and al_equal(hn, "f32-vec-dot-batch")):
        return 7
    elif (al_equal(argc, 9) and al_equal(hn, "ext-bytes-f32-dot-batch")):
        return 8
    elif (al_equal(argc, 4) and al_equal(hn, "ext-bytes-f32-beam-search")):
        return 3
    elif (al_equal(argc, 9) and al_equal(hn, "u8-vec-png-unfilter-row")):
        return 2
    elif ((al_equal(argc, 8) and al_equal(hn, "u8-vec-byte-op")) or
        (al_equal(argc, 6) and al_truthy(xa_str_in(hn, "i32-vec-vp8l-xform", "u8-vec-vp8-lpf")))):
        return 1
    elif ((al_equal(argc, 8) and
            al_truthy(xa_str_in(hn, "u8-vec-blit-2d", "u8-vec-macc-u8", "u8-vec-resample-h", "u8-vec-resample-v16"))) or
        (al_equal(argc, 7) and
            al_truthy(xa_str_in(
                hn,
                "u8-vec-deinterleave",
                "u8-vec-interleave",
                "secret-slot-aead-seal-into",
                "secret-slot-aead-open-into",
                "i32-vec-argon2-fill-block",
                "i64-vec-jpeg-fdct8x8"
            ))) or
        (al_equal(argc, 6) and al_truthy(xa_str_in(hn, "u8-vec-lut256", "u8-vec-swizzle4"))) or
        (al_equal(argc, 5) and al_truthy(xa_str_in(hn, "u8-vec-copy", "i32-vec-jpeg-idct8x8")))):
        return 0
    elif (al_equal(argc, 7) and al_equal(hn, "f32-vec-dot-rows")):
        return 6
    elif (al_equal(argc, 6) and al_truthy(xa_str_in(hn, "u8-vec-hamming-rows", "u8-vec-adc-rows"))):
        return 5
    elif ((al_equal(argc, 4) and al_equal(hn, "f64-beam-reset")) or
        (al_equal(argc, 7) and al_equal(hn, "f64-beam-merge")) or
        (al_equal(argc, 2) and al_equal(hn, "f64-beam-pop")) or
        (al_equal(argc, 3) and al_equal(hn, "f64-beam-sort")) or
        (al_equal(argc, 10) and al_equal(hn, "f32-vec-rng-select")) or
        (al_equal(argc, 10) and al_equal(hn, "f32-beam-step")) or
        (al_equal(argc, 10) and al_equal(hn, "f32-beam-search")) or
        (al_equal(argc, 4) and al_truthy(xa_str_in(hn, "i64-vec-ntt", "i64-vec-pqmul", "i64-vec-ecc")))):
        return 0
    else:
        return -1

# Arguments of a call except the one at index tidx, in order.
def xa_uq_drop_nth(args, tidx, i, acc):
    if (args is None):
        return reverse(acc)
    elif al_equal(i, tidx):
        return xa_uq_drop_nth(tail(args), tidx, (i + 1), acc)
    else:
        return xa_uq_drop_nth(tail(args), tidx, (i + 1), cons(head(args), acc))

# Borrow pairs `bs` without those naming variable `nm`, in order.
def xa_uq_drop_borrow_nm(bs, nm, acc):
    if (bs is None):
        return reverse(acc)
    elif al_equal(tail(head(bs)), nm):
        return xa_uq_drop_borrow_nm(tail(bs), nm, acc)
    else:
        return xa_uq_drop_borrow_nm(tail(bs), nm, cons(head(bs), acc))

# Borrows the sibling arguments `ro` of an xa-uq-ro-upd-idx updater must keep alive. `u8-vec-blit-2d` and
# `u8-vec-copy` may also read their own bare-symbol destination as the source (an in-place move/scroll): the runtime
# reads every source byte before the call's writes reach it, so that borrow is exempt from the consumed-in-sibling check.
def xa_uq_ro_upd_borrows(hn, ro, targ, env):
    bs = xa_uq_collect_ro_borrows(ro, env, None)
    if (al_truthy(xa_str_in(
            hn,
            "u8-vec-blit-2d",
            "u8-vec-copy",
            "u8-vec-byte-op",
            "u8-vec-lut256",
            "u8-vec-swizzle4",
            "u8-vec-deinterleave",
            "u8-vec-interleave",
            "u8-vec-macc-u8",
            "u8-vec-png-unfilter-row",
            "i32-vec-vp8l-xform",
            "i64-vec-jpeg-fdct8x8",
            "secret-slot-aead-seal-into",
            "secret-slot-aead-open-into",
            "i32-vec-argon2-fill-block"
        )) and
        symbolp(targ) and
        (not (targ is None))):
        return xa_uq_drop_borrow_nm(bs, str(targ), None)
    else:
        return bs

# Evaluates an xa-uq-ro-upd-idx updater: borrow the other arguments read-only, then consume the updated packed vector
# (uniqueness flows to the result, as for `f64-vec-axpy`) and reject a borrowed `!T` consumed by that target.
def xa_uq_eval_ro_upd(hn, args, tidx, env, dead, uid, kstk, state):
    ro = xa_uq_drop_nth(args, tidx, 0, None)
    targ = nth(tidx, args)
    bs = xa_uq_ro_upd_borrows(hn, ro, targ, env)
    k3 = (kstk if (bs is None) else cons([sym("chk-borrows"), bs], kstk))
    k2 = cons([sym("ro-upd-done"), env, xa_air_l_ro_upd_base(hn), hn], k3)
    return xa_uq_eval_ro_args_loop(ro, env, dead, uid, cons([sym("ro-upd-target"), targ, env], k2), state)

# Maps an in-place container updater (`*-vec-set`, `f64-vec-axpy`, `map-put`, `map-del`, `put`) to the `!T`
# base type it returns.
def xa_uq_upd_result_base(hn, vbase):
    if al_equal(hn, "i64-vec-set"):
        return "i64-vec"
    elif (al_equal(hn, "f64-vec-set") or
        al_equal(hn, "f64-vec-axpy") or
        al_equal(hn, "ffi-read-f64-vec-into!")):
        return "f64-vec"
    elif al_equal(hn, "f32-vec-set"):
        return "f32-vec"
    elif al_equal(hn, "i32-vec-set"):
        return "i32-vec"
    elif al_truthy(xa_str_in(
        hn,
        "u8-vec-set",
        "u8-vec-set-u16",
        "u8-vec-set-u32",
        "u8-vec-set-u56",
        "u8-vec-copy-str",
        "u8-vec-copy-str-2d",
        "u8-vec-fill"
    )):
        return "u8-vec"
    elif al_equal(hn, "vec-set"):
        return "vec"
    elif (al_equal(hn, "map-put") or al_equal(hn, "map-del") or al_equal(hn, "del")):
        return "map"
    else:
        return vbase

# Returns the argument index of the consumed container target for an in-place updater (`2` for
# `f64-vec-axpy`, `0` for `*-set`/`put`/`del`, else `-1`).
def xa_uq_upd_target_idx(hn, argc):
    if (al_truthy(xa_strbuf_update_p(hn, argc)) or
        (al_equal(argc, 1) and al_equal(hn, "strbuf-clear!"))):
        return 0
    elif (al_equal(argc, 3) and al_equal(hn, "f64-vec-axpy")):
        return 2
    elif ((al_equal(argc, 3) and
            (al_equal(hn, "put") or
                al_equal(hn, "vec-set") or
                al_equal(hn, "i64-vec-set") or
                al_equal(hn, "f64-vec-set") or
                al_equal(hn, "f32-vec-set") or
                al_equal(hn, "i32-vec-set") or
                al_equal(hn, "u8-vec-set") or
                al_equal(hn, "u8-vec-set-u16") or
                al_equal(hn, "u8-vec-set-u32") or
                al_equal(hn, "u8-vec-set-u56") or
                al_equal(hn, "u8-vec-copy-str") or
                al_equal(hn, "map-put") or
                al_equal(hn, "ffi-read-f64-vec-into!"))) or
        (al_equal(argc, 4) and al_equal(hn, "u8-vec-fill")) or
        (al_equal(argc, 5) and al_equal(hn, "u8-vec-copy-str-2d")) or
        (al_equal(argc, 2) and (al_equal(hn, "map-del") or al_equal(hn, "del")))):
        return 0
    else:
        return -1

# Looks up a variable in the uniqueness env, rejecting use-after-consume and closure capture, returning
# `'shared` on borrow or `'uvar` on move.
def xa_uq_sym_readable_ent(nm, borrow_p, env, dead):
    hit = xa_avl_get(nm, xa_uq_env_vars(env))
    if (hit is None):
        return sym("shared")
    else:
        ent = tail(hit)
        ubase = nth(0, ent)
        if ((ubase is None) or al_truthy(xa_bor_slot_p(ubase))):
            if (ubase is None):
                return sym("shared")
            else:
                return xa_bor_read(nm, ubase, nth(3, ent), borrow_p, env)
        else:
            vbld = nth(1, ent)
            vbad = nth(2, ent)
            vuid = nth(3, ent)
            if al_truthy(xa_uq_dead_has_p(vuid, dead)):
                raise RuntimeError(((
    "Uniqueness error: use after consume of "
    if al_truthy(borrow_p)
    else "Uniqueness error: aliased/double use of unique variable "
) + nm))
            elif (vuid < xa_uq_env_lamfloor(env)):
                raise RuntimeError(("Uniqueness error: cannot capture unique variable in closure: " + nm))
            elif al_truthy(borrow_p):
                return sym("shared")
            else:
                return [sym("uvar"), ubase, vuid, nm, vbld, vbad]

# Tests whether a function's parameter-uniqueness list contains at least one `!T` parameter (a base string; a
# `(bor . base)` borrow slot never counts, so a borrowing function stays first-class and host-callable).
def xa_uq_any_nonnull_p(xs):
    if (xs is None):
        return None
    elif stringp(head(xs)):
        return True
    else:
        return xa_uq_any_nonnull_p(tail(xs))

# Looks up a function's uniqueness signature in `utbl` (trying exact name then lowercased name).
def xa_uq_utbl_get(fname, utbl):
    h = xa_sb_get(fname, utbl)
    if (h is None):
        return xa_sb_get(string_downcase(fname), utbl)
    else:
        return h

# Checks whether a named function requires any `!unique` parameter in `utbl`.
def xa_uq_has_uniq_param_p(fname, state):
    uhit = xa_uq_utbl_get(fname, nth(1, state))
    return (
        (xa_uq_any_nonnull_p(head(tail(uhit))) if (not (tail(uhit) is None)) else None)
        if (not (uhit is None))
        else None
    )

# Rejects first-class value references to functions with `!unique` parameters (which cannot be checked
# across `funcall`/`apply`).
def xa_uq_chk_fn_val(sym_2, env, state):
    nm = str(sym_2)
    if ((xa_sb_has_p(nm, xa_uq_env_vars(env)) is None) and
        al_truthy(xa_uq_has_uniq_param_p(nm, state))):
        raise RuntimeError(("Uniqueness error: function with !unique parameter cannot escape as a first-class value or be called via funcall/apply: " + nm))
    else:
        return True

# Rejects `(function 'fn)` references to functions with `!unique` parameters.
def xa_uq_chk_quote_fn(arg, env, state):
    if (pairp(arg) and
        symbolp(head(arg)) and
        al_equal(str(head(arg)), "quote") and
        pairp(tail(arg)) and
        symbolp(nth(1, arg))):
        qnm = str(nth(1, arg))
        if al_truthy(xa_uq_has_uniq_param_p(qnm, state)):
            raise RuntimeError(("Uniqueness error: function with !unique parameter cannot escape as a first-class value or be called via funcall/apply: " + qnm))
        else:
            return True
    else:
        return True

# Evaluates a sequence of forms in the uniqueness checker, forwarding only the final form's ownership result.
def xa_uq_eval_seq(forms, env, dead, uid, kstk, state):
    if (forms is None):
        return xa_uq_cont(sym("shared"), dead, uid, kstk, state)
    elif (tail(forms) is None):
        return xa_uq_eval(head(forms), None, env, dead, uid, kstk, state)
    else:
        return xa_uq_eval(head(forms), None, env, dead, uid, cons([sym("seq"), tail(forms), env], kstk), state)

# Core explicit-stack affine/linear uniqueness checker evaluating literals, variable borrows/moves, and
# special/call forms.
def xa_uq_eval(expr, borrow_p, env, dead, uid, kstk, state):
    if ((expr is None) or numberp(expr) or stringp(expr) or al_eq(expr, True)):
        return xa_uq_cont(sym("shared"), dead, uid, kstk, state)
    elif symbolp(expr):
        _fchk = xa_uq_chk_fn_val(expr, env, state)
        return xa_uq_cont(xa_uq_sym_readable_ent(str(expr), borrow_p, env, dead), dead, uid, kstk, state)
    elif (pairp(expr) is None):
        return xa_uq_cont(sym("shared"), dead, uid, kstk, state)
    else:
        hd = head(expr)
        args = tail(expr)
        if (symbolp(hd) is None):
            return xa_uq_eval_fn_args(expr, 0, None, None, env, dead, uid, kstk, state)
        else:
            hn = str(hd)
            if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
                return xa_uq_cont(sym("shared"), dead, uid, kstk, state)
            else:
                return xa_uq_eval_form(hn, args, borrow_p, env, dead, uid, kstk, state)

# Recognizes compiler-generated `(__xa_par_ref gsym idx)` extraction forms inside `par-let` to restore `!T`
# fresh ownership.
def xa_uq_par_ref_form_p(rhs):
    return (
        pairp(rhs) and
        (
            symbolp(head(rhs)) and
            (
                al_equal(str(head(rhs)), "__xa_par_ref") and
                (
                    pairp(tail(rhs)) and
                    (
                        symbolp(head(tail(rhs))) and
                        (
                            pairp(tail(tail(rhs))) and
                            (numberp(head(tail(tail(rhs)))) and al_bool((tail(tail(tail(rhs))) is None)))
                        )
                    )
                )
            )
        )
    )

# Special-form dispatcher for the uniqueness checker handling `__xa_uniq`, `with-arena`, `let*`, `mv-let`,
# `lambda`, loops, branches, and calls.
def xa_uq_eval_form(hn, args, borrow_p, env, dead, uid, kstk, state):
    if al_equal(hn, "__xa_uniq"):
        ubase = (head(args) if pairp(args) else None)
        rhs = (nth(1, args) if pairp(tail(args)) else None)
        if al_truthy(xa_cc_copy_tag_p(xa_nth_safe(2, args))):
            return xa_uq_eval(rhs, None, env, dead, uid, cons([sym("ret-fresh"), ubase], kstk), state)
        elif ((ubase is None) and al_eq(xa_nth_safe(2, args), sym("cc-borrow"))):
            return xa_uq_eval(rhs, True, env, dead, uid, cons([sym("ret-shared")], kstk), state)
        elif (ubase is None):
            if pairp(tail(args)):
                return xa_uq_eval(rhs, borrow_p, env, dead, uid, kstk, state)
            else:
                return xa_uq_cont(sym("shared"), dead, uid, kstk, state)
        elif (pairp(tail(args)) and al_truthy(xa_uq_par_ref_form_p(rhs))):
            return xa_uq_eval_ro_args(tail(rhs), env, dead, uid, cons([sym("ret-fresh"), ubase], kstk), state)
        else:
            return xa_uq_eval(rhs, None, env, dead, uid, cons([sym("uniq-cast"), ubase, env], kstk), state)
    elif al_equal(hn, "progn"):
        return xa_uq_eval_seq(args, env, dead, uid, kstk, state)
    elif al_equal(hn, "with-arena"):
        aenv = [xa_uq_env_vars(env), xa_uq_env_ldepth(env), (xa_uq_env_adepth(env) + 1), xa_uq_env_lamfloor(env)]
        return xa_uq_eval_seq(args, aenv, dead, uid, kstk, state)
    elif al_equal(hn, "let"):
        if ((pairp(args) is None) or (pairp(tail(args)) is None)):
            return xa_uq_cont(sym("shared"), dead, uid, kstk, state)
        else:
            return xa_uq_eval_let(head(args), tail(args), env, dead, uid, kstk, state)
    elif al_equal(hn, "let*"):
        if ((pairp(args) is None) or (pairp(tail(args)) is None)):
            return xa_uq_cont(sym("shared"), dead, uid, kstk, state)
        else:
            return xa_uq_eval_letstar(head(args), tail(args), env, dead, uid, kstk, state)
    elif al_equal(hn, "mv-let"):
        if ((pairp(args) is None) or (pairp(tail(args)) is None) or (pairp(tail(tail(args))) is None)):
            return xa_uq_cont(sym("shared"), dead, uid, kstk, state)
        else:
            return xa_uq_eval(nth(1, args), None, env, dead, uid, cons([sym("mvlet"), head(args), tail(tail(args)), env], kstk), state)
    elif al_equal(hn, "lambda"):
        if (pairp(args) is None):
            return xa_uq_cont(sym("shared"), dead, uid, kstk, state)
        else:
            lh = xa_parse_lambda_hdr(args)
            ps = nth(0, lh)
            _lchk = (
                raise_err("Uniqueness error: lambda cannot have !unique parameters")
                if al_truthy(tail(xa_parse_param_uniques(ps, None, None)))
                else True
            )
            pnames = nth(1, lh)
            pr = xa_uq_bind_shared_list(pnames, xa_uq_env_vars(env), xa_uq_env_ldepth(env), xa_uq_env_adepth(env), uid)
            lenv = [head(pr), xa_uq_env_ldepth(env), xa_uq_env_adepth(env), uid]
            return xa_uq_eval_seq(nth(4, lh), lenv, dead, tail(pr), cons([sym("lambda-done")], kstk), state)
    elif al_equal(hn, "__xa_while"):
        wenv = [xa_uq_env_vars(env), (xa_uq_env_ldepth(env) + 1), xa_uq_env_adepth(env), xa_uq_env_lamfloor(env)]
        if (pairp(args) is None):
            return xa_uq_cont(sym("shared"), dead, uid, kstk, state)
        else:
            tst = head(args)
            return xa_uq_eval(tst, symbolp(tst), wenv, dead, uid, cons([sym("while-body"), tail(args), wenv], kstk), state)
    elif al_equal(hn, "if"):
        return xa_uq_eval_if(args, env, dead, uid, kstk, state)
    elif al_equal(hn, "cond"):
        return xa_uq_eval_cond(args, env, dead, tail(dead), None, sym("err"), uid, kstk, state)
    elif al_equal(hn, "case"):
        return xa_uq_eval_case(args, env, dead, uid, kstk, state)
    elif al_equal(hn, "and"):
        return xa_uq_eval_andor(True, args, borrow_p, env, dead, uid, kstk, state)
    elif al_equal(hn, "or"):
        return xa_uq_eval_andor(None, args, None, env, dead, uid, kstk, state)
    elif al_equal(hn, "__xa_setq"):
        return xa_uq_eval_setq(args, env, dead, uid, kstk, state)
    elif al_equal(hn, "function"):
        _fnchk = (
            (
                xa_uq_chk_fn_val(head(args), env, state)
                if symbolp(head(args))
                else xa_uq_chk_quote_fn(head(args), env, state)
            )
            if pairp(args)
            else True
        )
        return xa_uq_cont(sym("shared"), dead, uid, kstk, state)
    elif (al_equal(hn, "catch-return") or al_equal(hn, "return-val") or al_equal(hn, "values")):
        if al_equal(hn, "return-val"):
            return xa_uq_eval_fn_args(args, 0, None, hn, env, dead, uid, cons([sym("ret-err")], kstk), state)
        else:
            return xa_uq_eval_fn_args(args, 0, None, hn, env, dead, uid, cons([sym("drop-shared"), env], kstk), state)
    else:
        return xa_uq_eval_call(hn, args, borrow_p, env, dead, uid, kstk, state)

# Initiates parallel `let` uniqueness checking by evaluating initializers sequentially under outer `env`
# before binding all vars.
def xa_uq_eval_let(bnds, body, env, dead, uid, kstk, state):
    if (bnds is None):
        return xa_uq_eval_seq(body, env, dead, uid, kstk, state)
    else:
        b0 = head(bnds)
        if ((pairp(b0) is None) or (pairp(tail(b0)) is None)):
            return xa_uq_eval_let(tail(bnds), body, env, dead, uid, kstk, state)
        else:
            return xa_uq_eval(nth(1, b0), None, env, dead, uid, cons([sym("let-bnd"), b0, None, tail(bnds), body, env], kstk), state)

# Initiates sequential `let*` uniqueness checking binding each initializer's ownership before evaluating the next.
def xa_uq_eval_letstar(bnds, body, env, dead, uid, kstk, state):
    if (bnds is None):
        return xa_uq_eval_seq(body, env, dead, uid, kstk, state)
    else:
        b0 = head(bnds)
        if ((pairp(b0) is None) or (pairp(tail(b0)) is None)):
            return xa_uq_eval_letstar(tail(bnds), body, env, dead, uid, kstk, state)
        else:
            return xa_uq_eval(nth(1, b0), None, env, dead, uid, cons([sym("letstar-bnd"), b0, tail(bnds), body, env], kstk), state)

# Uniqueness checker step for `if`: borrows bare-symbol conditions and branches on the pre-branch `dead` state.
def xa_uq_eval_if(args, env, dead, uid, kstk, state):
    argc = xa_list_len(args)
    if ((argc < 2) or (argc > 3)):
        return xa_uq_eval_fn_args(args, 0, None, None, env, dead, uid, cons([sym("drop-shared"), env], kstk), state)
    else:
        tst = head(args)
        els = (nth(2, args) if al_equal(argc, 3) else None)
        return xa_uq_eval(tst, symbolp(tst), env, dead, uid, cons([sym("if-thn"), nth(1, args), els, al_equal(argc, 3), env], kstk), state)

# Uniqueness checker driver for `cond` threading test-consumed `dead` states and joining consumed uids across arms.
def xa_uq_eval_cond(cls, env, tdead, rootuids, accdead, accval, uid, kstk, state):
    if (cls is None):
        fdead = (tdead if (accdead is None) else xa_uq_dead_join(tail(tdead), rootuids, accdead))
        return xa_uq_cont((sym("shared") if (accdead is None) else xa_uq_join_vals(accval, sym("shared"))), fdead, uid, kstk, state)
    else:
        cl = head(cls)
        if (pairp(cl) is None):
            return xa_uq_eval_cond(tail(cls), env, tdead, rootuids, accdead, accval, uid, kstk, state)
        else:
            tst = head(cl)
            hasb = pairp(tail(cl))
            isdef = (
                (
                    xa_typ_cond_catch_all_p(tst, xa_uq_env_vars(env), nth(0, state))
                    if (tail(cls) is None)
                    else None
                )
                if al_truthy(hasb)
                else None
            )
            return xa_uq_eval(tst, (symbolp(tst) if al_truthy(hasb) else None), env, tdead, uid, cons([sym("cond-tst"), cl, tail(cls), isdef, env, rootuids, accdead, accval], kstk), state)

# Uniqueness checker entry for `case`: borrows bare-symbol keys before branching across arms via `xa-uq-eval-case-cls`.
def xa_uq_eval_case(args, env, dead, uid, kstk, state):
    if (pairp(args) is None):
        return xa_uq_cont(sym("shared"), dead, uid, kstk, state)
    else:
        keye = head(args)
        return xa_uq_eval(keye, symbolp(keye), env, dead, uid, cons([sym("case-key"), tail(args), env], kstk), state)

# Evaluates every `case` clause against the pre-branch `dead` state and joins their consumed sets and ownership values.
def xa_uq_eval_case_cls(cls, hasdef, predead, accdead, accval, env, uid, kstk, state):
    if (cls is None):
        fdead = (predead if (accdead is None) else (accdead if al_truthy(hasdef) else xa_uq_dead_join(tail(predead), tail(predead), accdead)))
        fval = (sym("shared") if (accdead is None) else (accval if al_truthy(hasdef) else xa_uq_join_vals(accval, sym("shared"))))
        return xa_uq_cont(fval, fdead, uid, kstk, state)
    else:
        cl = head(cls)
        if ((pairp(cl) is None) or (pairp(tail(cl)) is None)):
            return xa_uq_eval_case_cls(tail(cls), hasdef, predead, accdead, accval, env, uid, kstk, state)
        else:
            nd = (hasdef if al_truthy(hasdef) else xa_case_is_def_head_p(head(cl)))
            return xa_uq_eval_seq(tail(cl), env, predead, uid, cons([sym("case-cl"), tail(cls), nd, predead, accdead, accval, env], kstk), state)

# Uniqueness checker step for short-circuiting `and`/`or` (borrowing prefix symbol tests in `and` and
# joining consumed sets).
def xa_uq_eval_andor(isand, args, borrow_p, env, dead, uid, kstk, state):
    if (args is None):
        return xa_uq_cont(sym("shared"), dead, uid, kstk, state)
    elif (tail(args) is None):
        return xa_uq_eval(head(args), (borrow_p if al_truthy(isand) else None), env, dead, uid, kstk, state)
    else:
        e0 = head(args)
        return xa_uq_eval(e0, (symbolp(e0) if al_truthy(isand) else None), env, dead, uid, cons([sym("andor"), isand, tail(args), (borrow_p if al_truthy(isand) else None), env], kstk), state)

# Enforces `with-arena` outer-mutation bans and rejects assigning to `!unique` variables in `__xa_setq`.
def xa_uq_eval_setq(args, env, dead, uid, kstk, state):
    if (pairp(args) is None):
        return xa_uq_cont(sym("shared"), dead, uid, kstk, state)
    else:
        v = head(args)
        if symbolp(v):
            vn = str(v)
            hit = xa_avl_get(vn, xa_uq_env_vars(env))
            _pchk = xa_borp_chk_setq(vn, hit, kstk)
            if ((xa_uq_env_adepth(env) > 0) and ((hit is None) or (nth(2, tail(hit)) < xa_uq_env_adepth(env)))):
                raise RuntimeError("with-arena forbids mutating outer/global state")
            elif ((not (hit is None)) and al_truthy(xa_bor_slot_p(nth(0, tail(hit))))):
                return xa_bor_err_slot(vn, nth(0, tail(hit)), "be assigned")
            elif ((not (hit is None)) and (not (nth(0, tail(hit)) is None))):
                raise RuntimeError(("Uniqueness error: cannot assign to unique variable " + vn))
            elif pairp(tail(args)):
                return xa_uq_eval(nth(1, args), None, env, dead, uid, cons([sym("drop-shared"), env, sym("setq")], kstk), state)
            else:
                return xa_uq_cont(sym("shared"), dead, uid, kstk, state)
        elif pairp(tail(args)):
            return xa_uq_eval(nth(1, args), None, env, dead, uid, cons([sym("drop-shared"), env, sym("setq")], kstk), state)
        else:
            return xa_uq_cont(sym("shared"), dead, uid, kstk, state)

# Evaluates call arguments left-to-right in the uniqueness checker, validating each `!T` parameter slot via `call-arg`;
# a bare symbol lent to a `&` borrow slot is read in borrow mode, so a lent `!T` variable stays owned.
def xa_uq_eval_fn_args(args, idx, pu, fname, env, dead, uid, kstk, state):
    if (args is None):
        return xa_uq_cont(sym("shared"), dead, uid, kstk, state)
    else:
        pt = (None if (pu is None) else head(pu))
        rpu = (None if (pu is None) else tail(pu))
        a0 = (
            head(xa_nt_unproj_args([head(args)], xa_nth_safe(4, state), xa_uq_env_vars(env), None))
            if al_truthy(xa_bor_slot_p(pt))
            else head(args)
        )
        return xa_uq_eval(a0, (symbolp(a0) if al_truthy(xa_bor_slot_p(pt)) else None), env, dead, uid, cons([sym("call-arg"), pt, tail(args), (idx + 1), rpu, fname, env], kstk), state)

# Collects `(vuid . var-name)` pairs for every bare-symbol `!T` argument borrowed by a call so sibling args cannot consume them.
def xa_uq_collect_ro_borrows(args, env, acc):
    if (args is None):
        return acc
    else:
        a0 = head(args)
        if symbolp(a0):
            nm = str(a0)
            hit = xa_avl_get(nm, xa_uq_env_vars(env))
            if ((not (hit is None)) and (not (nth(0, tail(hit)) is None))):
                return xa_uq_collect_ro_borrows(tail(args), env, cons(cons(nth(3, tail(hit)), nm), acc))
            else:
                return xa_uq_collect_ro_borrows(tail(args), env, acc)
        else:
            return xa_uq_collect_ro_borrows(tail(args), env, acc)

# Verifies that no `!T` variable borrowed by an earlier argument of a call was consumed by a later sibling argument.
def xa_uq_check_borrows(borrows, dead):
    if (borrows is None):
        return True
    else:
        b = head(borrows)
        if al_truthy(xa_uq_dead_has_p(head(b), dead)):
            raise RuntimeError(("Uniqueness error: cannot consume borrowed unique variable " + (tail(b) + " in sibling argument")))
        else:
            return xa_uq_check_borrows(tail(borrows), dead)

# Evaluates read-only builtin arguments, borrowing bare-symbol `!T` variables while rejecting consumption in sibling args.
def xa_uq_eval_ro_args_loop(args, env, dead, uid, kstk, state):
    if (args is None):
        return xa_uq_cont(sym("shared"), dead, uid, kstk, state)
    else:
        a0 = head(args)
        return xa_uq_eval(a0, symbolp(a0), env, dead, uid, cons([sym("ro-arg"), tail(args), env], kstk), state)

# Entry point for read-only builtin argument evaluation that guards all borrowed `!T` symbols against sibling consumption.
def xa_uq_eval_ro_args(args0, env, dead, uid, kstk, state):
    args = xa_nt_unproj_args(args0, xa_nth_safe(4, state), xa_uq_env_vars(env), None)
    bs = xa_uq_collect_ro_borrows(args, env, None)
    return xa_uq_eval_ro_args_loop(args, env, dead, uid, (kstk if (bs is None) else cons([sym("chk-borrows"), bs], kstk)), state)

# Evaluates `(vec-push v x)`: borrows only the receiver `v` read-only (a newtype field projection `(buf-val b)`
# borrows its owner `b`), treats the pushed element `x` as a storing position (rejecting `&T` borrows and consuming
# `!T` owners), guards `v` against sibling consumption, and returns fresh.
def xa_uq_eval_vec_push(bhn, args, env, dead, uid, kstk, state):
    ro_arg = xa_nt_unproj_args([nth(0, args)], xa_nth_safe(4, state), xa_uq_env_vars(env), None)
    bs = xa_uq_collect_ro_borrows(ro_arg, env, None)
    rbase = xa_uq_vecx_res_base(args, env)
    k1 = cons([sym("ret-fresh"), rbase], kstk)
    k2 = (k1 if (bs is None) else cons([sym("chk-borrows"), bs], k1))
    return xa_uq_eval_ro_args_loop(ro_arg, env, dead, uid, cons([sym("call-arg"), None, [nth(1, args)], 1, None, bhn, env], k2), state)

# Call dispatcher for the uniqueness checker handling parallel ops, user fns with `!T` params/returns,
# read-only borrows, updaters, and fresh constructors.
def xa_uq_eval_call(hn, args, borrow_p, env, dead, uid, kstk, state):
    if (al_truthy(xa_nt_cast_head_p(hn)) and pairp(tail(args))):
        return xa_uq_eval(nth(1, args), borrow_p, env, dead, uid, kstk, state)
    elif al_equal(hn, "__xa_par_vec"):
        return xa_uq_eval_fn_args(args, 0, None, hn, env, dead, uid, cons([sym("ret-fresh"), "vec"], kstk), state)
    elif al_equal(hn, "__xa_par_ref"):
        if al_equal(xa_list_len(args), 2):
            return xa_uq_eval_ro_args(args, env, dead, uid, kstk, state)
        else:
            return xa_uq_eval_fn_args(args, 0, None, hn, env, dead, uid, cons([sym("ret-shared")], kstk), state)
    elif (al_equal(hn, "__xa_par_run") and al_truthy(xa_borp_shape_p(args))):
        return xa_borp_eval(args, env, dead, uid, kstk, state)
    elif (al_equal(hn, "__xa_par_run") or al_equal(hn, "__xa_future")):
        return xa_uq_eval_fn_args(args, 0, None, hn, env, dead, uid, cons([sym("ret-shared")], kstk), state)
    else:
        is_bi = xa_bi_alias_p(hn)
        bhn = (xa_bi_name(hn) if al_truthy(is_bi) else hn)
        vars = xa_uq_env_vars(env)
        funs = nth(0, state)
        if ((is_bi is None) and (not (xa_sb_has_p(hn, vars) is None))):
            _chk = xa_uq_sym_readable_ent(hn, None, env, dead)
            return xa_uq_eval_fn_args(args, 0, None, bhn, env, dead, uid, cons([sym("ret-shared")], kstk), state)
        else:
            stypes = xa_nth_safe(4, state)
            if ((al_equal(bhn, "map-get-or") or al_equal(bhn, "get-or") or al_equal(bhn, "vec-get-or")) and
                al_equal(xa_list_len(args), 3) and
                (al_truthy(is_bi) or (stypes is None) or (xa_sb_get_val((" ?user_std:" + bhn), stypes) is None))):
                ro_pair = cons(head(xa_nt_unproj_args([nth(0, args)], stypes, vars, None)), [nth(1, args)])
                bs = xa_uq_collect_ro_borrows(ro_pair, env, None)
                k1 = cons([sym("ret-shared")], kstk)
                k2 = (k1 if (bs is None) else cons([sym("chk-borrows"), bs], k1))
                return xa_uq_eval_ro_args_loop(ro_pair, env, dead, uid, cons([sym("call-arg"), None, [nth(2, args)], 2, None, bhn, env], k2), state)
            else:
                frec = (
                    None
                    if al_truthy(is_bi)
                    else (
                        lambda fh0:
                            (xa_sb_get_val(string_downcase(hn), funs) if (fh0 is None) else fh0)
                    )(xa_sb_get_val(hn, funs))
                )
                if (not (frec is None)):
                    utbl = nth(1, state)
                    uhit = xa_uq_utbl_get(hn, utbl)
                    pu = (None if ((uhit is None) or (tail(uhit) is None)) else head(tail(uhit)))
                    ru = (None if ((uhit is None) or (tail(uhit) is None)) else tail(tail(uhit)))
                    bs = xa_bor_collect_lent(xa_nt_unproj_args(args, xa_nth_safe(4, state), vars, None), pu, env, None)
                    k1 = cons([sym("ret-fn"), ru], kstk)
                    return xa_uq_eval_fn_args(args, 0, pu, hn, env, dead, uid, (k1 if (bs is None) else cons([sym("chk-borrows"), bs], k1)), state)
                else:
                    argc = xa_list_len(args)
                    if (al_equal(bhn, "error") or al_equal(bhn, "__xa_contract_fail")):
                        return xa_uq_eval_fn_args(args, 0, None, bhn, env, dead, uid, cons([sym("ret-err")], kstk), state)
                    elif (al_equal(argc, 2) and al_equal(bhn, "vec-make")):
                        return xa_uq_eval_fn_args([head(args)], 0, None, bhn, env, dead, uid, cons([sym("vmk-init"), nth(1, args), env], kstk), state)
                    elif (al_equal(argc, 2) and al_equal(bhn, "vec-push")):
                        return xa_uq_eval_vec_push(bhn, args, env, dead, uid, kstk, state)
                    elif al_truthy(xa_uq_apply_vec_p(bhn, args, env, state)):
                        return xa_uq_eval_fn_args(args, 0, None, bhn, env, dead, uid, cons([sym("ret-fresh"), "vec"], kstk), state)
                    elif ((al_equal(argc, 1) and al_truthy(xa_uq_ro_1arg_p(bhn))) or
                        (al_equal(argc, 2) and al_truthy(xa_uq_ro_2arg_p(bhn))) or
                        (al_equal(argc, 3) and
                            al_truthy(xa_str_in(bhn, "u8-vec-find", "__xa_raw_f64_struct_p", "__xa_raw_i64_struct_p"))) or
                        (al_equal(argc, 4) and
                            al_truthy(xa_str_in(
                                bhn,
                                "crc32c-u8-vec",
                                "crc32-ieee-u8-vec",
                                "adler32-update",
                                "ext-bytes-f32-dot-at",
                                "ext-bytes-f32-l2-at"
                            ))) or
                        (al_equal(argc, 5) and
                            al_truthy(xa_str_in(bhn, "fd-pwrite-u8", "fd-pwrite-u8-slice", "f32-vec-dot-at", "u8-vec-eq-range")))):
                        return xa_uq_eval_ro_args(args, env, dead, uid, kstk, state)
                    elif (xa_uq_ro_upd_idx(bhn, argc) >= 0):
                        return xa_uq_eval_ro_upd(bhn, args, xa_uq_ro_upd_idx(bhn, argc), env, dead, uid, kstk, state)
                    else:
                        tidx = xa_uq_upd_target_idx(bhn, argc)
                        if (tidx >= 0):
                            return xa_uq_eval_upd(bhn, args, argc, tidx, env, dead, uid, kstk, state)
                        else:
                            fprod = xa_uq_fresh_prod_type(bhn, argc)
                            if (not (fprod is None)):
                                rbase = (xa_uq_vecx_res_base(args, env) if al_equal(fprod, "!vecx") else fprod)
                                if al_truthy(xa_uq_fresh_ro_p(bhn, argc)):
                                    return xa_uq_eval_ro_args(args, env, dead, uid, cons([sym("ret-fresh"), rbase], kstk), state)
                                else:
                                    return xa_uq_eval_fn_args(args, 0, None, bhn, env, dead, uid, cons([sym("ret-fresh"), rbase], kstk), state)
                            else:
                                _qchk = (
                                    xa_uq_chk_quote_fn(head(args), env, state)
                                    if ((al_equal(bhn, "funcall") or al_equal(bhn, "apply")) and pairp(args))
                                    else True
                                )
                                return xa_uq_eval_fn_args(args, 0, None, bhn, env, dead, uid, cons([sym("ret-shared")], kstk), state)

# `(apply vec ...)` whose callee is the builtin `vec` (the `__xa_b_vec` alias, or a bare `vec` no local, user
# function or global shadows): rt_b_apply always returns a freshly allocated vector, an empty one included, and the
# spread list's elements are shared values (a list never holds a live `!T` handle), so the result is a fresh `!vec`.
def xa_uq_apply_vec_p(bhn, args, env, state):
    return (
        (
            (
                (
                    (
                        lambda fnm:
                            (
                                al_equal(fnm, "__xa_b_vec") or
                                (
                                    al_equal(fnm, "vec") and
                                    (
                                        al_bool((xa_sb_has_p(fnm, xa_uq_env_vars(env)) is None)) and
                                        (
                                            al_bool((xa_sb_get_val(fnm, nth(0, state)) is None)) and
                                            al_bool((xa_sb_has_p(fnm, nth(2, state)) is None))
                                        )
                                    )
                                )
                            )
                    )(str(head(args)))
                    if symbolp(head(args))
                    else None
                )
                if pairp(tail(args))
                else None
            )
            if pairp(args)
            else None
        )
        if al_equal(bhn, "apply")
        else None
    )

# True when `e` is a direct call of a builtin fresh constructor (`vec`, `vec-make`, `(apply vec ...)`, `make-map`,
# `*-vec-make` ...) no local or user function shadows: a plain-typed fresh value nobody else names, which a
# vec-make fill may share across its slots (each slot then holds a shared, never `!T`, reference).
def xa_uq_plain_fresh_call_p(e, env, state):
    return (
        (
            (
                (
                    lambda hn:
                        (
                            lambda bhn:
                                (
                                    lambda args:
                                        (
                                            lambda argc:
                                                (
                                                    (
                                                        True
                                                        if (not (xa_uq_fresh_prod_type(bhn, argc) is None))
                                                        else (
                                                            True
                                                            if (al_equal(argc, 2) and al_equal(bhn, "vec-make"))
                                                            else xa_uq_apply_vec_p(bhn, args, env, state)
                                                        )
                                                    )
                                                    if al_truthy(al_or(
                                                        xa_bi_alias_p(hn),
                                                        lambda: (
                                                            al_bool((xa_sb_has_p(hn, xa_uq_env_vars(env)) is None)) and
                                                            al_bool((xa_sb_get_val(hn, nth(0, state)) is None))
                                                        )
                                                    ))
                                                    else None
                                                )
                                        )(xa_list_len(args))
                                )(tail(e))
                        )(xa_bi_name(hn))
                )(str(head(e)))
                if (not (head(e) is None))
                else None
            )
            if symbolp(head(e))
            else None
        )
        if pairp(e)
        else None
    )

# `vec-make` continuations: after the count, evaluate the fill (`vmk-init`), then reject a fill of `!T` type (a
# unique variable, an update of one or a `-> !T` call), since every one of the n slots would alias that unique
# handle, and return a fresh `!vec` (`vmk-chk`). A direct builtin fresh-constructor fill stays allowed.
def xa_uq_cont_vmk(kind, fr, val, dead, uid, rem, state):
    if al_eq(kind, sym("vmk-init")):
        c = xa_uq_consume_any(val, nth(2, fr), dead, nth(3, state))
        plain = xa_uq_plain_fresh_call_p(nth(1, fr), nth(2, fr), state)
        return xa_uq_eval(nth(1, fr), None, nth(2, fr), tail(c), uid, cons([sym("vmk-chk"), nth(2, fr), plain], rem), state)
    elif al_truthy(xa_bor_val_p(val)):
        return xa_bor_err(val, "be stored in vec-make")
    elif (pairp(val) and
        (al_eq(head(val), sym("uvar")) or (al_eq(head(val), sym("ufresh")) and (nth(2, fr) is None)))):
        raise RuntimeError(("Uniqueness error: vec-make cannot replicate unique value !" + (str(nth(1, val)) + " into every slot")))
    else:
        c = xa_uq_consume_any(val, nth(1, fr), dead, nth(3, state))
        return xa_uq_cont([sym("ufresh"), "vec"], tail(c), uid, rem, state)

# Evaluates in-place container updaters (`*-vec-set`, `f64-vec-axpy`, `map-put`, `map-del`, `put`),
# consuming the target and propagating `'ufresh`.
def xa_uq_eval_upd(hn, args, argc, tidx, env, dead, uid, kstk, state):
    targ = nth(tidx, args)
    if symbolp(targ):
        _fchk = xa_uq_chk_fn_val(targ, env, state)
        _alive = xa_uq_sym_readable_ent(str(targ), None, env, dead)
        _bchk = (xa_bor_err(_alive, ("be updated by " + hn)) if al_truthy(xa_bor_val_p(_alive)) else True)
        if al_equal(hn, "f64-vec-axpy"):
            return xa_uq_eval(nth(0, args), None, env, dead, uid, cons([sym("upd-sym-axpy"), targ, nth(1, args), env], kstk), state)
        else:
            return xa_uq_eval_fn_args(tail(args), 0, None, hn, env, dead, uid, cons([sym("upd-sym-finish"), hn, targ, env], kstk), state)
    elif al_equal(hn, "f64-vec-axpy"):
        return xa_uq_eval(nth(0, args), None, env, dead, uid, cons([sym("upd-cmpd-axpy"), nth(1, args), nth(2, args), env], kstk), state)
    else:
        return xa_uq_eval(head(args), None, env, dead, uid, cons([sym("upd-cmpd-target"), hn, tail(args), env], kstk), state)

# Primary continuation handler for `xa-uq-eval` managing sequences, `__xa_uniq` casts, `let`/`let*`,
# `mv-let`, `lambda`, and loops.
def xa_uq_cont(val, dead, uid, kstk, state):
    if (kstk is None):
        return [val, dead, uid]
    else:
        fr = head(kstk)
        rem = tail(kstk)
        kind = head(fr)
        if al_eq(kind, sym("seq")):
            c = xa_uq_consume_any(val, nth(2, fr), dead, nth(3, state))
            return xa_uq_eval_seq(nth(1, fr), nth(2, fr), tail(c), uid, rem, state)
        elif al_eq(kind, sym("uniq-cast")):
            ubase = nth(1, fr)
            msg = ("Uniqueness error: non-unique value bound to !" + ubase)
            _bchk = (
                xa_bor_err(val, ("be bound to the unique binder " + xa_bor_cast_binder(rem)))
                if al_truthy(xa_bor_val_p(val))
                else True
            )
            c = xa_uq_consume_to_uniq(val, ubase, msg, nth(2, fr), dead)
            return xa_uq_cont(head(c), tail(c), uid, rem, state)
        elif al_eq(kind, sym("let-bnd")):
            b0 = nth(1, fr)
            done = nth(2, fr)
            btodo = nth(3, fr)
            body = nth(4, fr)
            env = nth(5, fr)
            c = xa_uq_consume_any(val, env, dead, nth(3, state))
            vn = str(xa_mac_bnd_var(b0))
            rhs = nth(1, b0)
            isuniq = (pairp(rhs) and (symbolp(head(rhs)) and al_equal(str(head(rhs)), "__xa_uniq")))
            ubase = (head(tail(rhs)) if al_truthy(isuniq) else None)
            ndone = cons([vn, (xa_bor_alias_slot(val) if al_truthy(xa_bor_val_p(val)) else ubase)], done)
            if (btodo is None):
                pr = xa_uq_bind_let_list(reverse(ndone), xa_uq_env_vars(env), xa_uq_env_ldepth(env), xa_uq_env_adepth(env), uid)
                return xa_uq_eval_seq(body, xa_uq_env_set_vars(env, head(pr)), tail(c), tail(pr), rem, state)
            else:
                bn = head(btodo)
                return xa_uq_eval(nth(1, bn), None, env, tail(c), uid, cons([sym("let-bnd"), bn, ndone, tail(btodo), body, env], rem), state)
        elif al_eq(kind, sym("letstar-bnd")):
            b0 = nth(1, fr)
            btodo = nth(2, fr)
            body = nth(3, fr)
            env = nth(4, fr)
            c = xa_uq_consume_any(val, env, dead, nth(3, state))
            vn = str(xa_mac_bnd_var(b0))
            rhs = nth(1, b0)
            ubase = (
                head(tail(rhs))
                if (pairp(rhs) and symbolp(head(rhs)) and al_equal(str(head(rhs)), "__xa_uniq"))
                else None
            )
            ent = [
                (xa_bor_alias_slot(val) if al_truthy(xa_bor_val_p(val)) else ubase),
                xa_uq_env_ldepth(env),
                xa_uq_env_adepth(env),
                uid
            ]
            nenv = xa_uq_env_set_vars(env, xa_avl_put(vn, ent, xa_uq_env_vars(env)))
            return xa_uq_eval_letstar(btodo, body, nenv, tail(c), (uid + 1), rem, state)
        elif al_eq(kind, sym("mvlet")):
            env = nth(3, fr)
            c = xa_uq_consume_any(val, env, dead, nth(3, state))
            pnames = xa_pure_param_names(nth(1, fr), None)
            pr = (
                xa_bor_bind_alias_list(
                    pnames,
                    xa_uq_env_vars(env),
                    xa_uq_env_ldepth(env),
                    xa_uq_env_adepth(env),
                    uid,
                    xa_bor_alias_slot(val)
                )
                if al_truthy(xa_bor_val_p(val))
                else xa_uq_bind_shared_list(pnames, xa_uq_env_vars(env), xa_uq_env_ldepth(env), xa_uq_env_adepth(env), uid)
            )
            return xa_uq_eval_seq(nth(2, fr), xa_uq_env_set_vars(env, head(pr)), tail(c), tail(pr), rem, state)
        elif al_eq(kind, sym("lambda-done")):
            return xa_uq_cont(sym("shared"), dead, uid, rem, state)
        elif al_eq(kind, sym("while-body")):
            wenv = nth(2, fr)
            c = xa_uq_consume_any(val, wenv, dead, nth(3, state))
            return xa_uq_eval_seq(nth(1, fr), wenv, tail(c), uid, cons([sym("drop-shared"), wenv], rem), state)
        elif al_eq(kind, sym("par-branch")):
            return xa_borp_cont(fr, val, dead, uid, rem, state)
        elif al_eq(kind, sym("drop-shared")):
            c = xa_uq_consume_any(val, nth(1, fr), dead, nth(3, state))
            return xa_uq_cont(xa_bor_drop(val, xa_nth_safe(2, fr)), tail(c), uid, rem, state)
        else:
            return xa_uq_cont2(kind, fr, val, dead, uid, rem, state)

# Branch continuation handler for `xa-uq-eval` joining consumed uid sets and ownership tokens across `if`,
# `cond`, and `case` arms.
def xa_uq_cont2(kind, fr, val, dead, uid, rem, state):
    if al_eq(kind, sym("if-thn")):
        env = nth(4, fr)
        c = xa_uq_consume_any(val, env, dead, nth(3, state))
        predead = tail(c)
        return xa_uq_eval(nth(1, fr), None, env, predead, uid, cons([sym("if-els"), nth(2, fr), nth(3, fr), predead, env], rem), state)
    elif al_eq(kind, sym("if-els")):
        env = nth(4, fr)
        c = xa_uq_consume_any(val, env, dead, nth(3, state))
        predead = nth(3, fr)
        if al_truthy(nth(2, fr)):
            return xa_uq_eval(nth(1, fr), None, env, predead, uid, cons([sym("if-done"), head(c), tail(c), predead, env], rem), state)
        else:
            return xa_uq_cont(xa_uq_join_vals(head(c), sym("shared")), tail(c), uid, rem, state)
    elif al_eq(kind, sym("if-done")):
        env = nth(4, fr)
        c = xa_uq_consume_any(val, env, dead, nth(3, state))
        predead = nth(3, fr)
        jdead = xa_uq_dead_join(tail(tail(c)), tail(predead), nth(2, fr))
        return xa_uq_cont(xa_uq_join_vals(nth(1, fr), head(c)), jdead, uid, rem, state)
    elif al_eq(kind, sym("cond-tst")):
        cl = nth(1, fr)
        rest = nth(2, fr)
        isdef = nth(3, fr)
        env = nth(4, fr)
        rootuids = nth(5, fr)
        accdead = nth(6, fr)
        accval = nth(7, fr)
        hasb = pairp(tail(cl))
        ctst = (cons(val, dead) if al_truthy(hasb) else xa_uq_consume_any(val, env, dead, nth(3, state)))
        ntdead = tail(ctst)
        if al_truthy(hasb):
            return xa_uq_eval_seq(tail(cl), env, ntdead, uid, cons([sym("cond-arm"), rest, isdef, ntdead, rootuids, accdead, accval, env], rem), state)
        else:
            naccdead = (ntdead if (accdead is None) else xa_uq_dead_join(tail(ntdead), rootuids, accdead))
            naccval = (xa_bor_tv(val) if (accdead is None) else xa_uq_join_vals(accval, xa_bor_tv(val)))
            return xa_uq_eval_cond(rest, env, ntdead, rootuids, naccdead, naccval, uid, rem, state)
    elif al_eq(kind, sym("cond-arm")):
        rest = nth(1, fr)
        isdef = nth(2, fr)
        ntdead = nth(3, fr)
        rootuids = nth(4, fr)
        accdead = nth(5, fr)
        accval = nth(6, fr)
        env = nth(7, fr)
        c = xa_uq_consume_any(val, env, dead, nth(3, state))
        naccdead = (tail(c) if (accdead is None) else xa_uq_dead_join(tail(tail(c)), rootuids, accdead))
        naccval = (head(c) if (accdead is None) else xa_uq_join_vals(accval, head(c)))
        if al_truthy(isdef):
            fdead = xa_uq_dead_join(tail(ntdead), rootuids, naccdead)
            return xa_uq_cont(naccval, fdead, uid, rem, state)
        else:
            return xa_uq_eval_cond(rest, env, ntdead, rootuids, naccdead, naccval, uid, rem, state)
    elif al_eq(kind, sym("case-key")):
        env = nth(2, fr)
        c = xa_uq_consume_any(val, env, dead, nth(3, state))
        return xa_uq_eval_case_cls(nth(1, fr), None, tail(c), None, sym("err"), env, uid, rem, state)
    elif al_eq(kind, sym("case-cl")):
        env = nth(6, fr)
        c = xa_uq_consume_any(val, env, dead, nth(3, state))
        predead = nth(3, fr)
        accdead = nth(4, fr)
        accval = nth(5, fr)
        naccdead = (tail(c) if (accdead is None) else xa_uq_dead_join(tail(tail(c)), tail(predead), accdead))
        naccval = (head(c) if (accdead is None) else xa_uq_join_vals(accval, head(c)))
        return xa_uq_eval_case_cls(nth(1, fr), nth(2, fr), predead, naccdead, naccval, env, uid, rem, state)
    else:
        return xa_uq_cont3(kind, fr, val, dead, uid, rem, state)

# Call/short-circuit continuation handler for `xa-uq-eval` managing `and`/`or`, `!T` call arguments,
# borrows, and return-ownership frames.
def xa_uq_cont3(kind, fr, val, dead, uid, rem, state):
    if al_eq(kind, sym("andor")):
        isand = nth(1, fr)
        rest = nth(2, fr)
        borrow_p = nth(3, fr)
        env = nth(4, fr)
        c = (cons(val, dead) if al_truthy(isand) else xa_uq_consume_any(val, env, dead, nth(3, state)))
        rem2 = (
            cons([sym("bor-join"), val], rem)
            if ((isand is None) and al_truthy(xa_bor_val_p(val)))
            else rem
        )
        if (tail(rest) is None):
            return xa_uq_eval(head(rest), borrow_p, env, tail(c), uid, (rem2 if al_truthy(borrow_p) else cons([sym("drop-shared"), env, sym("andor")], rem2)), state)
        else:
            return xa_uq_eval_andor(isand, rest, borrow_p, env, tail(c), uid, rem2, state)
    elif al_eq(kind, sym("call-arg")):
        pt = nth(1, fr)
        rest = nth(2, fr)
        idx = nth(3, fr)
        rpu = nth(4, fr)
        fname = nth(5, fr)
        env = nth(6, fr)
        _bchk = (xa_bor_call_arg(val, pt, idx, fname) if al_truthy(xa_bor_val_p(val)) else True)
        c = (
            xa_uq_consume_any(val, env, dead, nth(3, state))
            if ((pt is None) or al_truthy(xa_bor_slot_p(pt)))
            else (
                lambda emsg:
                    xa_uq_consume_to_uniq(val, pt, emsg, env, dead)
            )((
                    ("Uniqueness error: non-unique value passed to !T param of " + fname)
                    if al_equal(pt, "!any")
                    else ("Uniqueness error: non-unique value passed to !param of " + (fname + (" (expected !" + (pt + ")"))))
                ))
        )
        return xa_uq_eval_fn_args(rest, idx, rpu, fname, env, tail(c), uid, rem, state)
    elif al_eq(kind, sym("ro-arg")):
        rest = nth(1, fr)
        env = nth(2, fr)
        c = xa_uq_consume_any(val, env, dead, nth(3, state))
        return xa_uq_eval_ro_args_loop(rest, env, tail(c), uid, rem, state)
    elif al_eq(kind, sym("chk-borrows")):
        _ok = xa_uq_check_borrows(nth(1, fr), dead)
        return xa_uq_cont(val, dead, uid, rem, state)
    elif al_eq(kind, sym("ro-upd-target")):
        return xa_uq_eval(nth(1, fr), None, nth(2, fr), dead, uid, rem, state)
    elif al_eq(kind, sym("ro-upd-done")):
        _bchk = (xa_bor_err(val, ("be updated by " + nth(3, fr))) if al_truthy(xa_bor_val_p(val)) else True)
        c = xa_uq_consume_any(val, nth(1, fr), dead, nth(3, state))
        wasu = (pairp(head(c)) and al_eq(head(head(c)), sym("ufresh")))
        return xa_uq_cont(([sym("ufresh"), nth(2, fr)] if al_truthy(wasu) else sym("shared")), tail(c), uid, rem, state)
    elif al_eq(kind, sym("ret-shared")):
        return xa_uq_cont(sym("shared"), dead, uid, rem, state)
    elif al_eq(kind, sym("bor-join")):
        return xa_uq_cont(xa_uq_join_vals(nth(1, fr), val), dead, uid, rem, state)
    elif al_eq(kind, sym("ret-err")):
        return xa_uq_cont(sym("err"), dead, uid, rem, state)
    elif al_eq(kind, sym("ret-fresh")):
        return xa_uq_cont([sym("ufresh"), nth(1, fr)], dead, uid, rem, state)
    elif al_eq(kind, sym("ret-fn")):
        ru = nth(1, fr)
        return xa_uq_cont((sym("shared") if (ru is None) else [sym("ufresh"), ru]), dead, uid, rem, state)
    else:
        return xa_uq_cont4(kind, fr, val, dead, uid, rem, state)

# Updater continuation handler for `xa-uq-eval` completing symbol and compound-target `f64-vec-axpy` and
# `*-set`/`put` ownership transfers. An `f64-vec-axpy` result is always unique: a consumed unique `y` is updated in
# place (`rt_fbip_f64_vec_axpy`), and a shared one is never written, since `rt_b_f64_vec_axpy` (the FBIP routine's
# own fallback too) always returns a freshly allocated vector, an empty one included.
def xa_uq_cont4(kind, fr, val, dead, uid, rem, state):
    if al_eq(kind, sym("upd-sym-axpy")):
        targ = nth(1, fr)
        a1 = nth(2, fr)
        env = nth(3, fr)
        c = xa_uq_consume_any(val, env, dead, nth(3, state))
        return xa_uq_eval(a1, symbolp(a1), env, tail(c), uid, cons([sym("upd-sym-finish"), "f64-vec-axpy", targ, env], rem), state)
    elif al_eq(kind, sym("upd-sym-finish")):
        hn = nth(1, fr)
        targ = nth(2, fr)
        env = nth(3, fr)
        cs = (
            cons(val, dead)
            if al_equal(hn, "f64-vec-axpy")
            else xa_uq_consume_any(val, env, dead, nth(3, state))
        )
        c1 = xa_uq_sym_readable_ent(str(targ), None, env, tail(cs))
        if (pairp(c1) and al_eq(head(c1), sym("uvar"))):
            cu = xa_uq_consume_any(c1, env, tail(cs), nth(3, state))
            return xa_uq_cont([sym("ufresh"), xa_uq_upd_result_base(hn, nth(1, c1))], tail(cu), uid, rem, state)
        elif al_equal(hn, "f64-vec-axpy"):
            return xa_uq_cont([sym("ufresh"), "f64-vec"], tail(cs), uid, rem, state)
        else:
            return xa_uq_cont(sym("shared"), tail(cs), uid, rem, state)
    elif al_eq(kind, sym("upd-cmpd-axpy")):
        a1 = nth(1, fr)
        a2 = nth(2, fr)
        env = nth(3, fr)
        c = xa_uq_consume_any(val, env, dead, nth(3, state))
        bs = xa_uq_collect_ro_borrows([a1], env, None)
        return xa_uq_eval(a1, symbolp(a1), env, tail(c), uid, cons([sym("upd-cmpd-axpy2"), a2, env, bs], rem), state)
    elif al_eq(kind, sym("upd-cmpd-axpy2")):
        env = nth(2, fr)
        bs = nth(3, fr)
        c = xa_uq_consume_any(val, env, dead, nth(3, state))
        k3 = cons([sym("upd-cmpd-axpy3"), env], rem)
        return xa_uq_eval(nth(1, fr), None, env, tail(c), uid, (k3 if (bs is None) else cons([sym("chk-borrows"), bs], k3)), state)
    elif al_eq(kind, sym("upd-cmpd-axpy3")):
        c = xa_uq_consume_any(val, nth(1, fr), dead, nth(3, state))
        _bchk = (xa_bor_err(val, "be updated by f64-vec-axpy") if al_truthy(xa_bor_val_p(val)) else True)
        return xa_uq_cont([sym("ufresh"), "f64-vec"], tail(c), uid, rem, state)
    elif al_eq(kind, sym("upd-cmpd-target")):
        hn = nth(1, fr)
        rest = nth(2, fr)
        env = nth(3, fr)
        _bchk = (xa_bor_err(val, ("be updated by " + hn)) if al_truthy(xa_bor_val_p(val)) else True)
        c = xa_uq_consume_any(val, env, dead, nth(3, state))
        v0 = head(c)
        resbase = (
            xa_uq_upd_result_base(hn, nth(1, v0))
            if (pairp(v0) and al_eq(head(v0), sym("ufresh")))
            else None
        )
        return xa_uq_eval_fn_args(rest, 0, None, hn, env, tail(c), uid, cons([sym("upd-cmpd-done"), resbase], rem), state)
    elif (al_eq(kind, sym("vmk-init")) or al_eq(kind, sym("vmk-chk"))):
        return xa_uq_cont_vmk(kind, fr, val, dead, uid, rem, state)
    else:
        resbase = nth(1, fr)
        return xa_uq_cont((sym("shared") if (resbase is None) else [sym("ufresh"), resbase]), dead, uid, rem, state)

# Binds all parallel `let` variables (shared or `!T`) into `vars` with fresh monotonic uids.
def xa_uq_bind_let_list(pairs, vars, ld, ad, uid):
    if (pairs is None):
        return cons(vars, uid)
    else:
        p = head(pairs)
        vn = nth(0, p)
        ub = nth(1, p)
        ent = [ub, ld, ad, uid]
        return xa_uq_bind_let_list(tail(pairs), xa_avl_put(vn, ent, vars), ld, ad, (uid + 1))

# Checks whether a function name in `utbl` declares at least one `!unique` parameter.
def xa_uq_fn_has_uparam_p(nm, utbl):
    uhit = xa_uq_utbl_get(nm, utbl)
    return (
        (xa_uq_any_nonnull_p(head(tail(uhit))) if (not (tail(uhit) is None)) else None)
        if (not (uhit is None))
        else None
    )

# Inserts `nm` and its lowercased spelling into the `(sym-map . low-map)` lookup pair for `!unique`-param functions.
def xa_uq_upset_add(nm, sm, lm):
    low = string_downcase(nm)
    sm1 = map_put(sm, string_to_symbol(nm), True)
    sm2 = (sm1 if al_equal(low, nm) else map_put(sm1, string_to_symbol(low), True))
    return cons(sm2, map_put(lm, low, True))

# Builds the `(sym-map . low-map)` pair from an explicit list of candidate `!unique`-param function names.
def xa_uq_upset_from_list(fns, utbl, sm, lm):
    if (fns is None):
        if al_num_eq(al_len(sm), 0):
            return None
        else:
            return cons(sm, lm)
    else:
        fn = head(fns)
        if al_truthy(xa_uq_fn_has_uparam_p(fn, utbl)):
            pr = xa_uq_upset_add(fn, sm, lm)
            return xa_uq_upset_from_list(tail(fns), utbl, head(pr), tail(pr))
        else:
            return xa_uq_upset_from_list(tail(fns), utbl, sm, lm)

# Fallback builder scanning all non-metadata keys of `utbl` for `!unique`-param functions.
def xa_uq_upset_from_keys(ks, utbl, sm, lm):
    if (ks is None):
        if al_num_eq(al_len(sm), 0):
            return None
        else:
            return cons(sm, lm)
    else:
        k = head(ks)
        if (stringp(k) and
            (not ((al_len(k) >= 2) and al_truthy(string_eq_at(k, 0, " ?")))) and
            al_truthy(xa_uq_fn_has_uparam_p(k, utbl))):
            pr = xa_uq_upset_add(k, sm, lm)
            return xa_uq_upset_from_keys(tail(ks), utbl, head(pr), tail(pr))
        else:
            return xa_uq_upset_from_keys(tail(ks), utbl, sm, lm)

# Builds the module's `(sym-map . low-map)` of `!unique`-param functions (or `nil` when none exist).
def xa_uq_build_upset(utbl):
    if (utbl is None):
        return None
    elif al_truthy(xa_sb_has_p(" ?saw_fnmeta", utbl)):
        return xa_uq_upset_from_list(xa_sb_get_val(" ?uq_pfns", utbl), utbl, {}, {})
    else:
        return xa_uq_upset_from_keys(map_keys(utbl), utbl, {}, {})

# Tests whether symbol `a` matches any `!unique`-param function name (exact or case-folded).
def xa_uq_sym_in_upset_p(a, sm, lm):
    if (a in sm):
        return True
    else:
        s = str(a)
        n = al_len(s)
        return (al_bool((string_downcase(s) in lm)) if al_truthy(xa_str_has_upper_p(s, 0, n)) else None)

# Spine-walking step testing whether any symbol in a non-datum expression list mentions a `!unique`-param function.
def xa_uq_mentions_spine(e, stk, sm, lm):
    if pairp(e):
        a = head(e)
        if pairp(a):
            return xa_uq_mentions_spine(tail(e), cons(a, stk), sm, lm)
        elif symbolp(a):
            if al_truthy(xa_uq_sym_in_upset_p(a, sm, lm)):
                return True
            else:
                return xa_uq_mentions_spine(tail(e), stk, sm, lm)
        else:
            return xa_uq_mentions_spine(tail(e), stk, sm, lm)
    elif (symbolp(e) and al_truthy(xa_uq_sym_in_upset_p(e, sm, lm))):
        return True
    else:
        return xa_uq_mentions_loop(stk, sm, lm)

# Explicit-stack scan testing whether an expression list mentions any `!unique`-param function (including `(quote f)`).
def xa_uq_mentions_loop(stk, sm, lm):
    if (stk is None):
        return None
    else:
        e = head(stk)
        if (pairp(e) is None):
            if (symbolp(e) and al_truthy(xa_uq_sym_in_upset_p(e, sm, lm))):
                return True
            else:
                return xa_uq_mentions_loop(tail(stk), sm, lm)
        elif al_eq(head(e), sym("quote")):
            if (pairp(tail(e)) and
                symbolp(head(tail(e))) and
                al_truthy(xa_uq_sym_in_upset_p(head(tail(e)), sm, lm))):
                return True
            else:
                return xa_uq_mentions_loop(tail(stk), sm, lm)
        elif al_eq(head(e), sym("__xa_vec_lit")):
            return xa_uq_mentions_loop(tail(stk), sm, lm)
        else:
            return xa_uq_mentions_spine(e, tail(stk), sm, lm)

# Runs affine/linear uniqueness and `with-arena` purity checking on a slice of function names, skipping functions
# proven free of `!unique` signatures, `with-arena`/`__xa_uniq`/unique lambdas, and `!unique`-param references.
def xa_uq_check_funs_fast(names, funs, utbl, globs, stypes, saw_hasu, hasu_map, upset):
    if (names is None):
        return True
    else:
        fn = head(names)
        frec = xa_sb_get_val(fn, funs)
        if ((frec is None) or (nth(3, frec) is None)):
            return xa_uq_check_funs_fast(tail(names), funs, utbl, globs, stypes, saw_hasu, hasu_map, upset)
        else:
            params = nth(2, frec)
            body = nth(3, frec)
            uhit = xa_uq_utbl_get(fn, utbl)
            pu = (None if ((uhit is None) or (tail(uhit) is None)) else head(tail(uhit)))
            ru = (None if ((uhit is None) or (tail(uhit) is None)) else tail(tail(uhit)))
            need = (
                True
                if (not (pu is None))
                else (
                    True
                    if (not (ru is None))
                    else al_or(
                        (
                            (al_bool((not (hasu_map is None))) and al_bool((fn in hasu_map)))
                            if al_truthy(saw_hasu)
                            else xa_uq_scan_exprs_p(body)
                        ),
                        lambda: (xa_uq_mentions_loop(body, head(upset), tail(upset)) if (not (upset is None)) else None)
                    )
                )
            )
            if (need is None):
                return xa_uq_check_funs_fast(tail(names), funs, utbl, globs, stypes, saw_hasu, hasu_map, upset)
            else:
                bp = xa_uq_bind_params(params, xa_bor_env_pu(pu, fn, None), None, 1)
                env0 = [head(bp), 0, 0, 0]
                res = xa_uq_eval_seq(body, env0, cons(None, None), tail(bp), None, [funs, utbl, globs, fn, stypes])
                _bret = (xa_bor_err(nth(0, res), "be returned") if al_truthy(xa_bor_val_p(nth(0, res))) else True)
                _rchk = (
                    True
                    if (ru is None)
                    else xa_uq_consume_to_uniq(nth(0, res), ru, ("Uniqueness error in " + (fn + (": return must be unique !" + ru))), env0, nth(1, res))
                )
                return xa_uq_check_funs_fast(tail(names), funs, utbl, globs, stypes, saw_hasu, hasu_map, upset)

# `pmap-vec` worker entry checking uniqueness over one slice of functions (returns `t` or raises on first error).
def xa_uq_check_chunk_worker(task):
    return xa_uq_check_funs_fast(al_at(task, 0), al_at(task, 1), al_at(task, 2), al_at(task, 3), al_at(task, 4), al_at(task, 5), al_at(task, 6), al_at(task, 7))

# Builds the vector of chunk tasks for parallel `xa-uq-check-funs-par`.
def xa_uq_mk_check_tasks(chunks, funs, utbl, globs, stypes, saw_hasu, hasu_map, upset, acc):
    if (chunks is None):
        return xa_air_list_to_vec(reverse(acc))
    else:
        return xa_uq_mk_check_tasks(tail(chunks), funs, utbl, globs, stypes, saw_hasu, hasu_map, upset, cons([head(chunks), funs, utbl, globs, stypes, saw_hasu, hasu_map, upset], acc))

# Runs uniqueness checking across `names`, parallelizing via `pmap-vec` only for large modules (>=1024 non-sandbox
# functions) so smaller compiles never pay an early multicore promotion barrier.
def xa_uq_check_funs_par(names, funs, utbl, globs, stypes, sb):
    saw_hasu = xa_sb_has_p(" ?saw_uq_hasu", utbl)
    saw_ment = xa_sb_has_p(" ?saw_uq_mentions", utbl)
    hasu_map = (xa_sb_get_val(" ?uq_hasu_funs", utbl) if al_truthy(saw_hasu) else None)
    upset = (None if al_truthy(saw_ment) else xa_uq_build_upset(utbl))
    n = xa_list_len(names)
    if ((sb is None) and (not (upset is None)) and (n >= 1024)):
        nw = 8
        chunks = xa_o2_split_names_loop(names, nw, al_wrap((n // nw)), (n % nw), None)
        tasks = xa_uq_mk_check_tasks(chunks, funs, utbl, globs, stypes, saw_hasu, hasu_map, upset, None)
        _rv = pmap_vec(xa_uq_check_chunk_worker, tasks)
        return True
    else:
        return xa_uq_check_funs_fast(names, funs, utbl, globs, stypes, saw_hasu, hasu_map, upset)

# Runs affine/linear uniqueness and `with-arena` purity checking on every function body, verifying `!T`
# return annotations.
def xa_uq_check_funs_loop(names, funs, utbl, globs, stypes):
    return xa_uq_check_funs_par(names, funs, utbl, globs, stypes, True)

# Runs affine/linear uniqueness and `with-arena` purity checking across top-level expressions.
def xa_uq_check_tops_loop(tops, funs, utbl, globs, stypes, dead, uid):
    if (tops is None):
        return True
    else:
        e = head(tops)
        res = xa_uq_eval(e, None, [None, 0, 0, 0], dead, uid, None, [funs, utbl, globs, "<top-level>", stypes])
        c = xa_uq_consume_any(nth(0, res), [None, 0, 0, 0], nth(1, res), "<top-level>")
        return xa_uq_check_tops_loop(tail(tops), funs, utbl, globs, stypes, tail(c), nth(2, res))

# Decodes an external `.xao2` ` ?xu <fn>` bitmask into a parameter-uniqueness list (`"!any"` for set bits).
def xa_uq_mask_to_pu(umask, idx, ar, acc):
    if (idx >= ar):
        return reverse(acc)
    else:
        is_u = (al_bool((not al_equal((umask & al_wrap((1 << (idx & 63)))), 0))) if (idx < 60) else None)
        return xa_uq_mask_to_pu(umask, (idx + 1), ar, cons(("!any" if al_truthy(is_u) else None), acc))

# Populates `utbl` with external `.xao2` ` ?xu <fn>` uniqueness parameter masks so cross-module calls
# enforce `!T` ownership.
def xa_uq_build_tbl_loop(ks, globs, funs, utbl):
    if (ks is None):
        return utbl
    else:
        k = head(ks)
        if ((al_len(k) >= 6) and al_truthy(string_eq_at(k, 0, " ?xu "))):
            nm = al_sub(k, 5, al_len(k))
            vhit = xa_sb_get(k, globs)
            umask = (0 if (vhit is None) else tail(vhit))
            if (numberp(umask) and (umask > 0)):
                fhit = xa_sb_get(nm, funs)
                if ((not (fhit is None)) and (xa_sb_has_p(nm, utbl) is None)):
                    ar = nth(1, tail(fhit))
                    if (ar > 0):
                        pu = xa_uq_mask_to_pu(umask, 0, ar, None)
                        ut1 = xa_sb_put(" ?has_uniq", True, xa_sb_put(nm, cons(pu, None), utbl))
                        ut2 = (
                            xa_sb_put(" ?uq_pfns", cons(nm, xa_sb_get_val(" ?uq_pfns", ut1)), ut1)
                            if al_truthy(xa_sb_has_p(" ?saw_fnmeta", ut1))
                            else ut1
                        )
                        return xa_uq_build_tbl_loop(tail(ks), globs, funs, ut2)
                    else:
                        return xa_uq_build_tbl_loop(tail(ks), globs, funs, utbl)
                else:
                    return xa_uq_build_tbl_loop(tail(ks), globs, funs, utbl)
            else:
                return xa_uq_build_tbl_loop(tail(ks), globs, funs, utbl)
        else:
            return xa_uq_build_tbl_loop(tail(ks), globs, funs, utbl)

# Augments the module's uniqueness table with external `.xao2` uniqueness metadata from `globs`.
def xa_uq_build_tbl(funs, utbl, globs):
    if ((globs is None) or al_truthy(xa_sb_has_p(" ?no_xu", utbl))):
        return utbl
    else:
        ks = map_keys(globs)
        return xa_bor_build_ext(ks, globs, funs, utbl, xa_uq_build_tbl_loop(ks, globs, funs, utbl))

# Fallback scan checking whether any entry in `utbl` holds a non-nil uniqueness signature.
def xa_uq_utbl_any_nonnil_p(ks, utbl):
    if (ks is None):
        return None
    elif (not (xa_sb_get_val(head(ks), utbl) is None)):
        return True
    else:
        return xa_uq_utbl_any_nonnil_p(tail(ks), utbl)

# Fast-path check testing whether the module has any `!T`-annotated function signatures.
def xa_uq_utbl_nonempty_p(utbl):
    if (utbl is None):
        return None
    elif (al_truthy(xa_sb_has_p(" ?saw_fnmeta", utbl)) or al_truthy(xa_sb_has_p(" ?saw_uq_scan", utbl))):
        return xa_sb_has_p(" ?has_uniq", utbl)
    else:
        return xa_uq_utbl_any_nonnil_p(map_keys(utbl), utbl)

# Checks whether a `lambda` parameter list contains any `!T` uniqueness annotation (which triggers
# uniqueness checking to reject it).
def xa_uq_ps_has_uniq_p(ps):
    if (pairp(ps) is None):
        return None
    else:
        p = head(ps)
        if (pairp(p) and pairp(tail(p)) and al_truthy(xa_type_is_unique_p(nth(1, p)))):
            return True
        else:
            return xa_uq_ps_has_uniq_p(tail(ps))

# Fast-path scan detecting whether an expression tree uses `__xa_uniq`, `with-arena`, or `!T` lambda params.
def xa_uq_scan_exprs_p(stk):
    if (stk is None):
        return None
    else:
        e = head(stk)
        rem = tail(stk)
        if (pairp(e) is None):
            return xa_uq_scan_exprs_p(rem)
        else:
            hd = head(e)
            args = tail(e)
            if symbolp(hd):
                hn = str(hd)
                if (al_equal(hn, "with-arena") or al_equal(hn, "vec-make") or al_equal(hn, "__xa_b_vec-make")):
                    return True
                elif al_equal(hn, "__xa_uniq"):
                    if (pairp(args) and (not (head(args) is None))):
                        return True
                    else:
                        return xa_uq_scan_exprs_p((cons(nth(1, args), rem) if pairp(tail(args)) else rem))
                elif (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
                    return xa_uq_scan_exprs_p(rem)
                elif al_equal(hn, "lambda"):
                    if (pairp(args) and al_truthy(xa_uq_ps_has_uniq_p(head(args)))):
                        return True
                    else:
                        lbody = (nth(4, xa_parse_lambda_hdr(args)) if pairp(args) else None)
                        return xa_uq_scan_exprs_p((cons(lbody, rem) if pairp(lbody) else rem))
                else:
                    return xa_uq_scan_exprs_p((cons(args, rem) if pairp(args) else rem))
            else:
                s1 = (cons(args, rem) if pairp(args) else rem)
                s2 = (cons(hd, s1) if pairp(hd) else s1)
                return xa_uq_scan_exprs_p(s2)

# Fast-path scan checking whether any function body in the module requires running the uniqueness/arena checker.
def xa_uq_scan_funs_uses_p(names, funs):
    if (names is None):
        return None
    else:
        frec = xa_sb_get_val(head(names), funs)
        if ((not (frec is None)) and
            (not (nth(3, frec) is None)) and
            al_truthy(xa_uq_scan_exprs_p(nth(3, frec)))):
            return True
        else:
            return xa_uq_scan_funs_uses_p(tail(names), funs)

# Top-level uniqueness (`!vec`/`!map`/`!*-vec`) and `with-arena` purity verifier, fast-skipping modules
# with no unique or arena constructs.
def xa_check_unique_mod(mod):
    "Enforce linear uniqueness (!vec/!map/!*-vec) and with-arena purity across module."
    names = xa_cmod_xcmfunord(mod)
    funs = xa_cmod_xcmfuns(mod)
    globs = xa_cmod_xcmglobs(mod)
    utbl = xa_uq_build_tbl(funs, xa_cmod_utbl(mod), globs)
    tops = xa_cmod_xcmtops(mod)
    if ((xa_uq_utbl_nonempty_p(utbl) is None) and
        al_truthy((
            al_bool((xa_sb_has_p(" ?has_uniq_use", utbl) is None))
            if al_truthy(xa_sb_has_p(" ?saw_uq_scan", utbl))
            else (
                al_bool((xa_uq_scan_funs_uses_p(names, funs) is None)) and
                al_bool((xa_uq_scan_exprs_p(tops) is None))
            )
        ))):
        return mod
    else:
        tt = xa_cmod_typtbl(mod)
        stypes = (None if (tt is None) else head(tail(tt)))
        _ok1 = xa_uq_check_funs_par(names, funs, utbl, globs, stypes, xa_cmod_sandbox_p(mod))
        _ok2 = xa_uq_check_tops_loop(tops, funs, utbl, globs, stypes, cons(None, None), 1)
        return mod

# Rest-map entry of a name: `(fixed-count . lambda-p)`, or `nil` when the name is not a variadic callee.
def xa_rstl_get(nm, rmap):
    hit = xa_sb_get(nm, rmap)
    if (hit is None):
        return None
    else:
        return tail(hit)

# Fixed-parameter count of a rest-map entry, or `-1` for a plain or shadowed name.
def xa_rstl_k(ent):
    if (ent is None):
        return -1
    else:
        return head(ent)

# Shadows a binder name so a local binding of a variadic function name never packs its call sites.
def xa_rstl_mask(nm, rmap):
    return xa_sb_put(nm, cons(-1, None), rmap)

# Shadows one binder spec (bare `x` or typed `(x T)`) in the rest map.
def xa_rstl_mask_binder(b, rmap):
    nm = xa_chk_binder_name(b)
    if (nm is None):
        return rmap
    else:
        return xa_rstl_mask(str(nm), rmap)

# Shadows every binder of a `lambda`, `bind`, or `mv-let` parameter list.
def xa_rstl_mask_binders(bs, rmap):
    if (pairp(bs) is None):
        return rmap
    else:
        return xa_rstl_mask_binders(tail(bs), xa_rstl_mask_binder(head(bs), rmap))

# Drops the `&rest` marker from a parameter list, leaving the rest binder as the final fixed parameter.
def xa_rstl_strip_loop(ps, acc):
    if (pairp(ps) is None):
        return reverse(acc)
    elif al_truthy(xa_rest_marker_p(head(ps))):
        return xa_rstl_strip_loop(tail(ps), acc)
    else:
        return xa_rstl_strip_loop(tail(ps), cons(head(ps), acc))

# Compiled parameter list of a variadic function or lambda: the `&rest` marker names no slot of its own.
def xa_rstl_strip_params(ps):
    if (xa_rest_marker_idx(ps, 0) < 0):
        return ps
    else:
        return xa_rstl_strip_loop(ps, None)

# Fixed-parameter count a `(lambda ...)` literal declares before `&rest`, or `-1` when it is not variadic.
def xa_rstl_lam_ridx(e):
    if (pairp(e) and
        al_truthy(xa_proper_list_p(e)) and
        symbolp(head(e)) and
        al_equal(string_downcase(str(head(e))), "lambda") and
        pairp(tail(e)) and
        al_truthy(xa_proper_list_p(nth(1, e)))):
        return xa_rest_marker_idx(nth(1, e), 0)
    else:
        return -1

# Builds the rest list of one call site: `nil` for no extra arguments, else a shadow-proof `list` call.
def xa_rstl_pack(xs):
    if (xs is None):
        return None
    else:
        return cons(sym("__xa_b_list"), xs)

# Splits a call's argument list after the `k` fixed arguments, returning `(fixed . extra)`.
def xa_rstl_split(args, k, acc):
    if ((k <= 0) or (pairp(args) is None)):
        return cons(reverse(acc), args)
    else:
        return xa_rstl_split(tail(args), (k - 1), cons(head(args), acc))

# Rebuilds a variadic call from its final argument list: `("d" . hd)` is a direct call and
# `("f" hd . callee)` a `funcall`/`apply` head whose callee expression is already rewritten.
def xa_rstl_rebuild(shape, args):
    if al_equal(head(shape), "d"):
        return cons(tail(shape), args)
    else:
        return cons(head(tail(shape)), cons(tail(tail(shape)), args))

# True when a rewritten `apply` tail is syntactically a proper list, so the lowering can skip the runtime
# check: the shadow-proof `__xa_b_list` the packer emits, a literal `nil`, a `list` call naming the builtin
# (no local binder and no module function or global called `list`, see `xa-rstl-mask-user-builtins`), and
# a quoted proper list are the only shapes proven here.
def xa_rstl_tail_proper_p(e, rmap):
    if (e is None):
        return True
    elif (pairp(e) is None):
        return None
    elif (xa_proper_list_p(e) is None):
        return None
    elif (symbolp(head(e)) is None):
        return None
    else:
        hn = string_downcase(str(head(e)))
        if al_equal(hn, "__xa_b_list"):
            return True
        elif al_equal(hn, "quote"):
            return (xa_proper_list_p(nth(1, e)) if pairp(tail(e)) else None)
        elif al_equal(hn, "list"):
            return al_bool((xa_rstl_get("list", rmap) is None))
        else:
            return None

# Re-raises `apply`'s own diagnostic for a tail the guard has just proved is not a proper list. The packed
# call shape has no runtime `apply` op left to raise it, so the runtime one is called on a tail that is
# certain to fail, which words the error exactly as the evaluator does. `error` and `str` never run: they
# only give this branch the diverging type the call's result type needs.
def xa_rstl_apply_raise():
    return [
        sym("__xa_b_error"),
        [sym("__xa_b_str"), [sym("__xa_b_apply"), sym("__xa_b_list"), sym("__xa_rest_apply_tail")]]
    ]

# Wraps a lowered `apply` body in the proper-list guard, leaving a statically proven tail untouched.
def xa_rstl_apply_guard(body, proper):
    if al_truthy(proper):
        return body
    else:
        return [sym("if"), [sym("xa-std-proper-list-p"), sym("__xa_rest_apply_tail")], body, xa_rstl_apply_raise()]

# Rewrites `(apply f a1 ... an L)` when every fixed argument is supplied syntactically: the surplus
# leading arguments are appended in front of `L` to form the packed rest list.
def xa_rstl_apply_wide(shape, lead, k, tail_2):
    sp = xa_rstl_split(lead, k, None)
    extra = tail(sp)
    rst = (tail_2 if (extra is None) else [sym("__xa_b_append"), xa_rstl_pack(extra), tail_2])
    return xa_rstl_rebuild(shape, xa_append_fast(head(sp), [rst]))

# Temporary name holding the i-th leading argument of a narrow `apply` rewrite.
def xa_rstl_tmp_sym(i):
    return string_to_symbol(("__xa_rest_apply_a" + str(i)))

# Binds each leading `apply` argument to its own temporary, in source order, so hoisting the rest list
# out in front of them cannot reorder their side effects.
def xa_rstl_apply_bnds(lead, i, acc):
    if (pairp(lead) is None):
        return reverse(acc)
    else:
        return xa_rstl_apply_bnds(tail(lead), (i + 1), cons([xa_rstl_tmp_sym(i), head(lead)], acc))

# The temporaries standing in for the leading `apply` arguments, in order.
def xa_rstl_apply_names(lead, i, acc):
    if (pairp(lead) is None):
        return reverse(acc)
    else:
        return xa_rstl_apply_names(tail(lead), (i + 1), cons(xa_rstl_tmp_sym(i), acc))

# Temporary symbol holding the i-th tail cursor (`__xa_rest_apply_tail` for 0, `__xa_rest_apply_t<i>` for i > 0).
def xa_rstl_tail_sym(i):
    if al_num_eq(i, 0):
        return sym("__xa_rest_apply_tail")
    else:
        return string_to_symbol(("__xa_rest_apply_t" + str(i)))

# Builds the fixed-argument extractions `(__xa_b_car t_0) ... (__xa_b_car t_{n-1})` from the narrowed tail cursors.
def xa_rstl_step_cars(i, n, acc):
    if (i >= n):
        return reverse(acc)
    else:
        return xa_rstl_step_cars((i + 1), n, cons([sym("__xa_b_car"), xa_rstl_tail_sym(i)], acc))

# Diagnostic for an `apply` whose rest list is too short to cover the callee's fixed parameters, worded
# exactly as the evaluator and the runtime's own arity errors word it, trailing newline included, so an
# `xa-try` sees the same message in every mode. Using the constant count `got` avoids emitting a `len` call
# on an un-narrowed non-list tail inside dead branches.
def xa_rstl_apply_err_n(shape, k, got):
    return [
        sym("__xa_b_error"),
        ("Arity mismatch: " + ((str(tail(shape)) if al_equal(head(shape), "d") else "function") + (" expects at least " + (str(k) + ((" argument, got " if al_equal(k, 1) else " arguments, got ") + (str(got) + "\n"))))))
    ]

# Tail-recursively builds the nested `let` + `pairp` ladder from `i = need - 1` down to `0` so each cursor
# variable is narrowed to `pair` before its `car`/`cdr` and short proper lists report exact constant count `nlead + i`.
def xa_rstl_apply_short_loop(shape, k, nlead, i, acc):
    if (i < 0):
        return acc
    else:
        ti = xa_rstl_tail_sym(i)
        chk = [sym("if"), [sym("__xa_b_pairp"), ti], acc, xa_rstl_apply_err_n(shape, k, (nlead + i))]
        step = ([sym("let"), [[ti, [sym("__xa_b_cdr"), xa_rstl_tail_sym((i - 1))]]], chk] if (i > 0) else chk)
        return xa_rstl_apply_short_loop(shape, k, nlead, (i - 1), step)

# Rewrites `(apply f a1 ... an L)` when `L` still has to supply `need` fixed arguments: temporaries bind
# the leading arguments and then `L`, the proper-list guard rejects a tail `apply` would reject, a nested
# `pairp` ladder narrows each cursor and rejects a short list, and each cursor supplies one fixed argument
# plus the final packed rest list.
def xa_rstl_apply_narrow(shape, lead, need, tail_2, proper):
    nlead = xa_list_len(lead)
    bnds = xa_append_fast(xa_rstl_apply_bnds(lead, 0, None), [[sym("__xa_rest_apply_tail"), tail_2]])
    call = xa_rstl_rebuild(shape, xa_append_fast(
        xa_rstl_apply_names(lead, 0, None),
        xa_append_fast(
            xa_rstl_step_cars(0, need, None),
            [[sym("__xa_b_cdr"), xa_rstl_tail_sym((need - 1))]]
        )
    ))
    short = xa_rstl_apply_short_loop(shape, (nlead + need), nlead, (need - 1), call)
    return [sym("let*"), bnds, xa_rstl_apply_guard(short, proper)]

# Rewrites one `apply` argument list `(a1 ... an L)` against a variadic callee with `k` fixed parameters.
# A tail that is not statically a proper list is bound to a temporary and checked once before it is
# sliced or forwarded: the packed call shape replaces the runtime `apply` op, so without that check a
# non-list or dotted tail would silently land in the rest slot instead of raising.
def xa_rstl_mk_apply(shape, args, k, rmap):
    n = (xa_list_len(args) - 1)
    sp = xa_rstl_split(args, n, None)
    lead = head(sp)
    tl = head(tail(sp))
    proper = xa_rstl_tail_proper_p(tl, rmap)
    if (al_truthy(proper) and
        pairp(tl) and
        symbolp(head(tl)) and
        (not al_equal(string_downcase(str(head(tl))), "quote")) and
        ((n + xa_list_len(tail(tl))) >= k)):
        return xa_rstl_mk_call(shape, xa_append_fast(lead, tail(tl)), k)
    elif (n < k):
        return xa_rstl_apply_narrow(shape, lead, (k - n), tl, proper)
    elif al_truthy(proper):
        return xa_rstl_apply_wide(shape, lead, k, tl)
    else:
        return [
            sym("let*"),
            xa_append_fast(xa_rstl_apply_bnds(lead, 0, None), [[sym("__xa_rest_apply_tail"), tl]]),
            xa_rstl_apply_guard(xa_rstl_apply_wide(shape, xa_rstl_apply_names(lead, 0, None), k, sym("__xa_rest_apply_tail")), None)
        ]

# Packs a direct or `funcall` variadic call site from its rewritten argument list.
def xa_rstl_mk_call(shape, args, k):
    sp = xa_rstl_split(args, k, None)
    return xa_rstl_rebuild(shape, xa_append_fast(head(sp), [xa_rstl_pack(tail(sp))]))

# Raises the diagnostic for a `&rest` function or lambda value that leaves the statically packable call
# positions. Its compiled signature is the packed `fixed + 1` one, so letting the reference escape would
# call it against the un-packed source shape.
def xa_rstl_escape_err():
    raise RuntimeError(("Type error: a &rest function or lambda must be called directly, through funcall/apply, " + "or bound by let/let*; it cannot escape as a value"))

# Rewrites a list of expressions, then hands the rebuilt list to the frame on top of the stack.
def xa_rstl_list(xs, rmap, kstk):
    if (pairp(xs) is None):
        return xa_rstl_cont(None, kstk)
    else:
        return xa_rstl_expr(head(xs), rmap, cons([0, None, tail(xs), rmap], kstk))

# Rewrites the callee of a `funcall`/`apply`, where a `&rest` lambda name or literal is a legal operand.
def xa_rstl_callee(e, rmap, kstk):
    if symbolp(e):
        return xa_rstl_cont(e, kstk)
    elif (xa_rstl_lam_ridx(e) >= 0):
        return xa_rstl_lambda(e, rmap, kstk)
    else:
        return xa_rstl_expr(e, rmap, kstk)

# Rewrites a `(lambda params . body)` literal, dropping its `&rest` marker and masking its parameters.
# The marker is validated here because stripping it runs before the typechecker sees the lambda. The
# `-> RetType` and capability prefixes are spliced back untouched: a type expression is not an expression,
# so walking it would pack or reject a type whose head happens to name a variadic function.
def xa_rstl_lambda(e, rmap, kstk):
    ps = nth(1, e)
    ridx = xa_rest_marker_idx(ps, 0)
    _sh = (True if (ridx < 0) else xa_chk_rest_tail(xa_nth_cdr_safe((ridx + 1), ps)))
    _ty = (True if (ridx < 0) else xa_chk_rest_tail_type(xa_nth_cdr_safe((ridx + 1), ps)))
    sig = xa_split_defun_sig(tail(tail(e)))
    pre0 = [head(e), xa_rstl_strip_params(ps)]
    pre1 = (xa_append_fast(pre0, [sym("->"), nth(1, sig)]) if al_truthy(head(sig)) else pre0)
    pre = (xa_append_fast(pre1, [nth(3, sig)]) if al_truthy(nth(2, sig)) else pre1)
    return xa_rstl_list(nth(4, sig), xa_rstl_mask_binders(ps, rmap), cons([1, pre], kstk))

# The `n`-th tail of a list, or `nil` when the list is shorter (used to reach a `&rest` tail).
def xa_nth_cdr_safe(n, xs):
    if (n <= 0):
        return xs
    elif pairp(xs):
        return xa_nth_cdr_safe((n - 1), tail(xs))
    else:
        return None

# Rewrites `let`/`let*` bindings left to right, threading `&rest` lambda bindings into the body scope.
def xa_rstl_let(hd, bnds, body, rmap_init, rmap_body, star, kstk):
    if (pairp(bnds) is None):
        return xa_rstl_list(body, rmap_body, cons([1, [hd, None]], kstk))
    else:
        b0 = head(bnds)
        return xa_rstl_init(nth(1, b0), rmap_init, cons(
            [2, hd, None, tail(bnds), body, rmap_init, rmap_body, star, head(b0), xa_rstl_init_ridx(nth(1, b0))],
            kstk
        ))

# Unwraps the `__xa_uniq` tag the macro rewriter puts around a typed `let`/`let*` initializer, returning
# the initializer it wraps or `nil` when the expression is not such a wrapper.
def xa_rstl_uniq_inner(e):
    if (pairp(e) and
        al_truthy(xa_proper_list_p(e)) and
        symbolp(head(e)) and
        al_equal(str(head(e)), "__xa_uniq") and
        al_equal(xa_list_len(e), 4)):
        return nth(2, e)
    else:
        return None

# Fixed-parameter count a `let`/`let*` initializer declares, seen through the `__xa_uniq` tag a typed
# binder adds, or `-1` when the initializer is not a `&rest` lambda.
def xa_rstl_init_ridx(e):
    k = xa_rstl_lam_ridx(e)
    if (k >= 0):
        return k
    else:
        return xa_rstl_lam_ridx(xa_rstl_uniq_inner(e))

# Rewrites a `let` binding initializer, where a `&rest` lambda literal is a legal right-hand side, both
# bare and inside the `__xa_uniq` tag a typed binder wraps it in.
def xa_rstl_init(e, rmap, kstk):
    inner = xa_rstl_uniq_inner(e)
    if (xa_rstl_lam_ridx(e) >= 0):
        return xa_rstl_lambda(e, rmap, kstk)
    elif (xa_rstl_lam_ridx(inner) >= 0):
        return xa_rstl_lambda(inner, rmap, cons([9, [head(e), nth(1, e)], [nth(3, e)]], kstk))
    else:
        return xa_rstl_expr(e, rmap, kstk)

# Binds one `let`/`let*` variable in the body scope: a `&rest` lambda initializer records its fixed
# count so its call sites pack, every other initializer only shadows the name.
def xa_rstl_bind_var(bvar, k, rmap):
    nm = xa_chk_binder_name(bvar)
    if (nm is None):
        return rmap
    elif (k >= 0):
        return xa_sb_put(str(nm), cons(k, True), rmap)
    else:
        return xa_rstl_mask(str(nm), rmap)

# Rewrites `case` clause bodies, keeping each clause's datum head intact.
def xa_rstl_case_cls(pfx, done, todo, rmap, kstk):
    if (pairp(todo) is None):
        return xa_rstl_cont(xa_append_fast(pfx, reverse(done)), kstk)
    else:
        cl = head(todo)
        if (pairp(cl) is None):
            return xa_rstl_case_cls(pfx, cons(cl, done), tail(todo), rmap, kstk)
        else:
            return xa_rstl_list(tail(cl), rmap, cons([5, pfx, done, tail(todo), rmap, head(cl)], kstk))

# Rewrites `cond` clauses, where the test and every body form is an ordinary expression.
def xa_rstl_cond_cls(pfx, done, todo, rmap, kstk):
    if (pairp(todo) is None):
        return xa_rstl_cont(xa_append_fast(pfx, reverse(done)), kstk)
    else:
        cl = head(todo)
        if (pairp(cl) is None):
            return xa_rstl_cond_cls(pfx, cons(cl, done), tail(todo), rmap, kstk)
        else:
            return xa_rstl_list(cl, rmap, cons([7, pfx, done, tail(todo), rmap], kstk))

# Fixed-parameter count of a `funcall`/`apply` callee expression, or `-1` when it is not variadic.
def xa_rstl_callee_k(e, rmap):
    if symbolp(e):
        return xa_rstl_k(xa_rstl_get(str(e), rmap))
    elif pairp(e):
        return xa_rstl_lam_ridx(e)
    else:
        return -1

# Call shape a rewritten variadic callee rebuilds into: a direct call for a module function named by a
# symbol, otherwise a shadow-proof `funcall` on the closure value.
def xa_rstl_callee_shape(orig, rewritten, rmap):
    ent = (xa_rstl_get(str(orig), rmap) if symbolp(orig) else None)
    if (symbolp(orig) and (not (ent is None)) and (tail(ent) is None)):
        return cons("d", orig)
    else:
        return cons("f", cons(sym("__xa_b_funcall"), rewritten))

# Rejects a `&rest` function used as a `->>` pipeline step, where the threaded value would silently
# become one more fixed argument instead of a packed rest element.
def xa_rstl_thread_chk(steps, rmap):
    if (pairp(steps) is None):
        return True
    else:
        s = head(steps)
        nm = (str(s) if symbolp(s) else (str(head(s)) if (pairp(s) and symbolp(head(s))) else None))
        if ((not (nm is None)) and (xa_rstl_k(xa_rstl_get(nm, rmap)) >= 0)):
            raise RuntimeError(("Type error: &rest function " + (nm + " cannot be a ->> pipeline step")))
        else:
            return xa_rstl_thread_chk(tail(steps), rmap)

# Rewrites one expression, packing every statically known variadic call site it contains. A `&rest`
# lambda literal in head position is an immediate application, so it packs like a `funcall` instead of
# being walked as an escaping operand.
def xa_rstl_expr(e, rmap, kstk):
    if symbolp(e):
        if (xa_rstl_k(xa_rstl_get(str(e), rmap)) >= 0):
            return xa_rstl_escape_err()
        else:
            return xa_rstl_cont(e, kstk)
    elif (pairp(e) is None):
        return xa_rstl_cont(e, kstk)
    elif (xa_proper_list_p(e) is None):
        return xa_rstl_cont(e, kstk)
    elif (xa_rstl_lam_ridx(head(e)) >= 0):
        return xa_rstl_callee(head(e), rmap, cons([8, tail(e), rmap, xa_rstl_lam_ridx(head(e)), None, head(e)], kstk))
    elif (symbolp(head(e)) is None):
        return xa_rstl_list(e, rmap, kstk)
    else:
        return xa_rstl_form(head(e), str(head(e)), tail(e), rmap, kstk)

# True when a name is bound by an enclosing binder or masked as a module definition, so a head spelled
# `funcall` or `apply` names that value instead of the builtin.
def xa_rstl_shadowed_p(nm, rmap):
    return al_bool((not (xa_sb_get(nm, rmap) is None)))

# Dispatches one compound form: `quote` and `#(...)` literals are data and stay untouched, binding forms
# rescope the rest map, an unshadowed `funcall`/`apply` resolves its callee first, and every other head
# falls through to a plain argument rewrite. A shadowed `funcall`/`apply` (a local binder, or a module
# function masked by `xa-rstl-mask-user-builtins`) names that value, not the builtin: the call is an
# ordinary call whose operands are all ordinary arguments, so a `&rest` name among them escapes exactly
# as it would into any other function.
def xa_rstl_form(hd, hn, args, rmap, kstk):
    if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
        return xa_rstl_cont(cons(hd, args), kstk)
    elif al_equal(hn, "lambda"):
        if (xa_rest_marker_idx((head(args) if pairp(args) else None), 0) >= 0):
            return xa_rstl_escape_err()
        else:
            return xa_rstl_lambda(cons(hd, args), rmap, kstk)
    elif ((al_equal(hn, "let") or al_equal(hn, "let*")) and pairp(args)):
        return xa_rstl_let(hd, head(args), tail(args), rmap, rmap, al_equal(hn, "let*"), kstk)
    elif ((al_equal(hn, "bind") or al_equal(hn, "mv-let")) and pairp(args) and pairp(tail(args))):
        return xa_rstl_expr(nth(1, args), rmap, cons([6, hd, head(args), tail(tail(args)), rmap], kstk))
    elif (al_equal(hn, "case") and pairp(args)):
        return xa_rstl_expr(head(args), rmap, cons([4, hd, tail(args), rmap], kstk))
    elif al_equal(hn, "cond"):
        return xa_rstl_cond_cls([hd], None, args, rmap, kstk)
    elif al_equal(hn, "->>"):
        _ok = xa_rstl_thread_chk((tail(args) if pairp(args) else None), rmap)
        return xa_rstl_list(args, rmap, cons([1, [hd]], kstk))
    elif ((al_equal(hn, "funcall") or al_equal(hn, "apply")) and
        pairp(args) and
        (xa_rstl_shadowed_p(hn, rmap) is None) and
        (xa_rstl_callee_k(head(args), rmap) >= 0) and
        (al_equal(hn, "funcall") or pairp(tail(args)))):
        return xa_rstl_callee(head(args), rmap, cons(
            [8, tail(args), rmap, xa_rstl_callee_k(head(args), rmap), al_equal(hn, "apply"), head(args)],
            kstk
        ))
    else:
        k = xa_rstl_k(xa_rstl_get(hn, rmap))
        if (k < 0):
            return xa_rstl_list(args, rmap, cons([1, [hd]], kstk))
        else:
            return xa_rstl_list(args, rmap, cons([3, cons("d", hd), k, None, rmap], kstk))

# Continuation handler rebuilding each rewritten form and packing the variadic call sites.
def xa_rstl_cont(val, kstk):
    if (kstk is None):
        return val
    else:
        fr = head(kstk)
        rem = tail(kstk)
        kind = head(fr)
        if al_equal(kind, 0):
            ndone = cons(val, nth(1, fr))
            todo = nth(2, fr)
            if (pairp(todo) is None):
                return xa_rstl_cont(reverse(ndone), rem)
            else:
                return xa_rstl_expr(head(todo), nth(3, fr), cons([0, ndone, tail(todo), nth(3, fr)], rem))
        elif al_equal(kind, 1):
            return xa_rstl_cont(xa_append_fast(nth(1, fr), val), rem)
        elif al_equal(kind, 2):
            hd = nth(1, fr)
            bvar = nth(8, fr)
            ndone = cons([bvar, val], nth(2, fr))
            btodo = nth(3, fr)
            body = nth(4, fr)
            star = nth(7, fr)
            nbody_map = xa_rstl_bind_var(bvar, nth(9, fr), nth(6, fr))
            ninit_map = (nbody_map if al_truthy(star) else nth(5, fr))
            if (pairp(btodo) is None):
                return xa_rstl_list(body, nbody_map, cons([1, [hd, reverse(ndone)]], rem))
            else:
                return xa_rstl_init(nth(1, head(btodo)), ninit_map, cons(
                    [
                        2,
                        hd,
                        ndone,
                        tail(btodo),
                        body,
                        ninit_map,
                        nbody_map,
                        star,
                        head(head(btodo)),
                        xa_rstl_init_ridx(nth(1, head(btodo)))
                    ],
                    rem
                ))
        elif al_equal(kind, 3):
            return xa_rstl_cont((
                xa_rstl_mk_call(nth(1, fr), val, nth(2, fr))
                if (nth(3, fr) is None)
                else xa_rstl_mk_apply(nth(1, fr), val, nth(2, fr), nth(4, fr))
            ), rem)
        elif al_equal(kind, 4):
            return xa_rstl_case_cls([nth(1, fr), val], None, nth(2, fr), nth(3, fr), rem)
        elif al_equal(kind, 5):
            return xa_rstl_case_cls(nth(1, fr), cons(cons(nth(5, fr), val), nth(2, fr)), nth(3, fr), nth(4, fr), rem)
        elif al_equal(kind, 6):
            return xa_rstl_list(nth(3, fr), xa_rstl_mask_binders(nth(2, fr), nth(4, fr)), cons([1, [nth(1, fr), nth(2, fr), val]], rem))
        elif al_equal(kind, 7):
            return xa_rstl_cond_cls(nth(1, fr), cons(val, nth(2, fr)), nth(3, fr), nth(4, fr), rem)
        elif al_equal(kind, 8):
            return xa_rstl_list(nth(1, fr), nth(2, fr), cons(
                [3, xa_rstl_callee_shape(nth(5, fr), val, nth(2, fr)), nth(3, fr), nth(4, fr), nth(2, fr)],
                rem
            ))
        else:
            return xa_rstl_cont(xa_append_fast(nth(1, fr), cons(val, nth(2, fr))), rem)

# Rewrites one top-level expression or function body form list.
def xa_rstl_body(body, rmap):
    return xa_rstl_list(body, rmap, None)

# Collects variadic functions as rest-map entries keyed by function name, reading the fixed-parameter
# counts `xa-scan-record-rest` (own definitions) and `xa-xif-apply-sig-if` (imported sibling signatures)
# stored under `" ?rest:<name>"`. A name already in `acc` that carries no entry is masked, so a local
# non-variadic definition shadows a same-named imported variadic one instead of packing its call sites.
def xa_rstl_collect(names, st0, acc):
    if (names is None):
        return acc
    else:
        fn = head(names)
        rhit = xa_sb_get((" ?rest:" + fn), st0)
        return xa_rstl_collect(tail(names), st0, (xa_sb_put(fn, cons(tail(rhit), None), acc) if (not (rhit is None)) else (acc if (xa_rstl_get(fn, acc) is None) else xa_rstl_mask(fn, acc))))

# Cheap structural pre-check for a `&rest` marker anywhere in code, so a module with no variadic function
# and no `&rest` lambda skips the rewrite entirely. `quote` and `#(...)` data are skipped: a datum is never a
# parameter list, and `quote` / `__xa_vec_lit` are rejected as binder names, so no parameter list starts
# with them. A `quasiquote` template is not data (its unquoted operands are code), so `xa-rstl-has-rest-qq`
# searches it whole. Atoms are tested in place by the spine walker below (the inline `eq` is
# `xa-rest-marker-p`), so the scan allocates one stack cell per nested list rather than two per cons.
def xa_rstl_has_rest_loop(stk):
    if (stk is None):
        return None
    else:
        e = head(stk)
        if (pairp(e) is None):
            if al_eq(e, sym("&rest")):
                return True
            else:
                return xa_rstl_has_rest_loop(tail(stk))
        elif al_truthy(xa_rstl_datum_form_p(e)):
            return xa_rstl_has_rest_loop(tail(stk))
        elif al_eq(head(e), sym("quasiquote")):
            return xa_rstl_has_rest_qq(tail(e), None, tail(stk))
        elif (al_eq(head(e), sym("case")) and pairp(tail(e))):
            return xa_rstl_has_rest_case(tail(tail(e)), cons(head(tail(e)), tail(stk)))
        else:
            return xa_rstl_has_rest_spine(e, tail(stk))

# Searches an unexpanded `quasiquote` template for `xa-rstl-has-rest-loop`, then resumes its stack `stk`.
# The pre-check of `xa-air-rest-apply-plp-p` runs before quasiquote expansion, and a `,`/`,@` operand is code
# even inside a `quote` or `#(...)` sub-template (`` `#(,x) `` and `` `(quote ,x) `` both evaluate `x`), so
# nothing in the template is skipped as a datum: every atom is tested, and nested lists and raw vectors wait on
# the template's own worklist `qs`. A `&rest` symbol that is only template data is a harmless false positive.
def xa_rstl_has_rest_qq(e, qs, stk):
    if pairp(e):
        a = head(e)
        if (pairp(a) or vecp(a)):
            return xa_rstl_has_rest_qq(tail(e), cons(a, qs), stk)
        elif al_eq(a, sym("&rest")):
            return True
        else:
            return xa_rstl_has_rest_qq(tail(e), qs, stk)
    elif vecp(e):
        return xa_rstl_has_rest_qq(xa_qq_vec_to_list(e, (al_len(e) - 1), None), qs, stk)
    elif al_eq(e, sym("&rest")):
        return True
    elif pairp(qs):
        return xa_rstl_has_rest_qq(head(qs), tail(qs), stk)
    else:
        return xa_rstl_has_rest_loop(stk)

# Walks the clauses of a `case` form for `xa-rstl-has-rest-loop`, mirroring `xa-rstl-case-cls`: a clause head
# is a datum, possibly the symbol `quote` (a clause written `'(...)` matches the symbol `quote`), so only that
# head is skipped and every body form is pushed as code instead of the clause being skipped as a quoted list.
def xa_rstl_has_rest_case(cls, stk):
    if (pairp(cls) is None):
        if al_eq(cls, sym("&rest")):
            return True
        else:
            return xa_rstl_has_rest_loop(stk)
    elif pairp(head(cls)):
        return xa_rstl_has_rest_case(tail(cls), xa_rstl_push_forms(tail(head(cls)), stk))
    elif al_eq(head(cls), sym("&rest")):
        return True
    else:
        return xa_rstl_has_rest_case(tail(cls), stk)

# Pushes every form of a body list (and a dotted tail atom) onto the `xa-rstl-has-rest-loop` stack.
def xa_rstl_push_forms(xs, stk):
    if pairp(xs):
        return xa_rstl_push_forms(tail(xs), cons(head(xs), stk))
    elif (xs is None):
        return stk
    else:
        return cons(xs, stk)

# Walks one list spine for `xa-rstl-has-rest-loop`: an atom element or dotted tail is tested on the spot and
# every nested list is pushed for the outer loop.
def xa_rstl_has_rest_spine(e, stk):
    if pairp(e):
        a = head(e)
        if pairp(a):
            return xa_rstl_has_rest_spine(tail(e), cons(a, stk))
        elif al_eq(a, sym("&rest")):
            return True
        else:
            return xa_rstl_has_rest_spine(tail(e), stk)
    elif al_eq(e, sym("&rest")):
        return True
    else:
        return xa_rstl_has_rest_loop(stk)

# True for a `(quote ...)` or `(__xa_vec_lit ...)` literal, whose contents are data rather than code.
def xa_rstl_datum_form_p(e):
    h = head(e)
    return (al_eq(h, sym("quote")) or al_eq(h, sym("__xa_vec_lit")))

# True when any function body or top-level form still contains a `&rest` lambda.
def xa_rstl_any_lam_rest_p(names, funs, tops):
    if al_truthy(xa_rstl_has_rest_loop(tops)):
        return True
    elif (names is None):
        return None
    else:
        frec = xa_sb_get_val(head(names), funs)
        if ((not (frec is None)) and al_truthy(xa_rstl_has_rest_loop(nth(3, frec)))):
            return True
        else:
            return xa_rstl_any_lam_rest_p(tail(names), funs, tops)

# Lowers one function record: compiled parameters lose the `&rest` marker, the recorded arity becomes
# `fixed + 1`, and the body's variadic call sites pack their extra arguments.
def xa_rstl_fn_loop(names, funs, rmap):
    if (names is None):
        return funs
    else:
        fn = head(names)
        frec = xa_sb_get_val(fn, funs)
        if (frec is None):
            return xa_rstl_fn_loop(tail(names), funs, rmap)
        else:
            ps = xa_rstl_strip_params(nth(2, frec))
            nbody = xa_rstl_body(nth(3, frec), xa_rstl_mask_binders(nth(2, frec), rmap))
            nrec = [nth(0, frec), xa_list_len(ps), ps, nbody]
            return xa_rstl_fn_loop(tail(names), xa_sb_put(fn, nrec, funs), rmap)

# Masks one builtin name the module redefines as a function or global (a variadic user definition keeps its
# own rest-map entry).
def xa_rstl_mask_user_name(nm, funs, globs, rmap):
    if ((al_truthy(xa_sb_has_p(nm, funs)) or al_truthy(xa_sb_has_p(nm, globs))) and
        (xa_rstl_get(nm, rmap) is None)):
        return xa_rstl_mask(nm, rmap)
    else:
        return rmap

# Rest map the rewrite runs with: a module function or global named `list`, `apply` or `funcall` shadows
# the builtin, so the name is masked. `xa-rstl-tail-proper-p` then stops taking a `(list ...)` tail of
# `apply` as a proven proper list, and a call through a user `apply`/`funcall` is an ordinary call.
def xa_rstl_mask_user_builtins(funs, globs, rmap):
    return xa_rstl_mask_user_name("funcall", funs, globs, xa_rstl_mask_user_name("apply", funs, globs, xa_rstl_mask_user_name("list", funs, globs, rmap)))

# Lowers every `&rest` function, lambda and call site of a scanned module to fixed arity, leaving the
# module unchanged when it declares no variadic function, imports none, and contains no `&rest` lambda.
# Imported variadic siblings (` ?rest_ext`, filled from their XIF1 stubs) are collected first so a
# cross-unit call packs exactly like a same-file one; the module's own definitions override them. The
# pass runs once per module: `" ?rest_lowered"` records that its variadic call sites are packed, so the
# safety-net call in `xa-air-l-scan-cmod` never packs a second rest list around the first, and the soft
# `" ?rest_none"` (which `xa-typ-st-has-only-ho-p` ignores, so no typing decision changes) records that the
# scan found nothing, so that call does not rescan the module either.
def xa_rstl_lower_cmod(cmod):
    tt = xa_cmod_typtbl(cmod)
    ft = (None if (tt is None) else head(tt))
    st0 = (None if (tt is None) else head(tail(tt)))
    if (al_truthy(xa_sb_has_p(" ?rest_lowered", st0)) or al_truthy(xa_sb_has_p(" ?rest_none", st0))):
        return cmod
    else:
        names = xa_cmod_xcmfunord(cmod)
        funs = xa_cmod_xcmfuns(cmod)
        tops = xa_cmod_xcmtops(cmod)
        rmap = (
            xa_rstl_collect(names, st0, xa_rstl_collect(xa_sb_get_val(" ?rest_ext", st0), st0, None))
            if al_truthy(xa_rest_any_p(st0))
            else None
        )
        if ((not (rmap is None)) or al_truthy(xa_rstl_any_lam_rest_p(names, funs, tops))):
            rmap1 = xa_rstl_mask_user_builtins(funs, xa_cmod_xcmglobs(cmod), rmap)
            return xa_cmod_upd(
                xa_cmod_set_typtbl(cmod, [ft, xa_sb_put(" ?rest_lowered", True, st0)]),
                _funs,
                xa_rstl_fn_loop(names, funs, rmap1),
                _tops,
                xa_rstl_body(tops, rmap1)
            )
        elif (st0 is None):
            return cmod
        else:
            return xa_cmod_set_typtbl(cmod, [ft, xa_sb_put(" ?rest_none", True, st0)])

# Splits a `(trait ...)` form's arguments for `xa-check-internal-loop`: validates the header, `:super` clauses
# and body-less method headers with `xa-chk-decl-loop`, while pushing default `(def ...)` / `(defun ...)`
# members onto `rem` as top-level forms so quoted literals (`'ok`) and expressions in their bodies are checked
# as code rather than rejected as declaration binders.
def xa_chk_trait_args(args, rem):
    if (pairp(args) is None):
        return rem
    else:
        it = head(args)
        if (pairp(it) and
            symbolp(head(it)) and
            al_truthy((lambda h: (al_equal(h, "def") or al_equal(h, "defun")))(string_downcase(str(head(it)))))):
            return xa_chk_trait_args(tail(args), cons(cons(it, True), rem))
        else:
            _dok = xa_chk_decl_loop([it])
            return xa_chk_trait_args(tail(args), rem)

# Counts the `!`-prefixed effect parameters of one declaration's type-parameter list.
def xa_gtyp_ev_neff(tps, n):
    if (pairp(tps) is None):
        return n
    else:
        return xa_gtyp_ev_neff(tail(tps), (
            (n + 1)
            if (stringp(head(tps)) and (al_len(head(tps)) > 1) and al_num_eq(al_at(head(tps), 0), 33))
            else n
        ))

# Total effect parameters across every variance declaration: each changing fixpoint pass demotes at least one of
# them, so this count plus one bounds `xa-gtyp-ev-fix` without ever truncating a converging iteration.
def xa_gtyp_ev_nparams(decls, n):
    if (decls is None):
        return n
    else:
        return xa_gtyp_ev_nparams(tail(decls), xa_gtyp_ev_neff(nth(1, head(decls)), n))

# Folds one normalized operand base into the exactness class of an arithmetic or comparison call: `exact` while
# every known operand is `i64`/`int`, `f64` while every one is `f64`, nil while none is known, and `bad` on a
# `num` operand or an exact-with-float mix, both of which the runtime, `alien-verify` and Lean 4 reject.
def xa_num_exact_join(acc, t0):
    if al_eq(acc, sym("bad")):
        return sym("bad")
    elif al_equal(t0, "num"):
        return sym("bad")
    elif al_truthy(xa_str_in(t0, "i64", "i64b", "int")):
        if ((acc is None) or al_eq(acc, sym("exact"))):
            return sym("exact")
        else:
            return sym("bad")
    elif al_equal(t0, "f64"):
        if ((acc is None) or al_eq(acc, sym("f64"))):
            return sym("f64")
        else:
            return sym("bad")
    else:
        return acc

# The one diagnostic both passes raise when an arithmetic or comparison call mixes exactness.
def xa_num_exact_err(fname, hn):
    raise RuntimeError(("Type error in " + (fname + (": operands of " + (hn + " must be all exact integers or all f64")))))

# Exactness class of a generic-pass builtin call's already-inferred argument types (a flow-refined rigid
# parameter `("tp" a kind)` counts as its refined kind, so a `numberp`-refined `int` never mixes with `f64`).
def xa_gtyp_num_fold(args, subst, acc):
    if (args is None):
        return acc
    else:
        t0 = xa_gtyp_deref(head(args), subst)
        return xa_gtyp_num_fold(tail(args), subst, xa_num_exact_join(acc, al_or(xa_gtyp_tp_ref_kind(t0), lambda: t0)))

# Argument gate of the generic arithmetic and comparison builtins: the exactness rule, then the known-non-numeric
# check (`=` keeps its gradual argument contract and is held only to exactness).
def xa_gtyp_chk_num_ops(hn, args, state, dyn):
    _x = (
        xa_num_exact_err(state[0], hn)
        if al_eq(xa_gtyp_num_fold(args, head(dyn), None), sym("bad"))
        else True
    )
    if al_equal(hn, "="):
        return dyn
    else:
        return xa_gtyp_chk_num_args(hn, args, state, dyn)

# Exactness class of a Pass A builtin call's operands, read through the generic checker's base normalization.
def xa_typ_num_fold(args, env, state, acc):
    if (pairp(args) is None):
        return acc
    else:
        return xa_typ_num_fold(tail(args), env, state, xa_num_exact_join(acc, xa_gtyp_norm_base(xa_typ_infer_val(head(args), env, state))))

# Expected argument type at position `idx` of a builtin call, gated by the all-operand exactness rule of the
# arithmetic and comparison builtins: at position 0 a `num` operand or an exact-with-float mix is rejected
# before any single position is checked, because the runtime traps on both.
def xa_typ_bi_argk(hn, argc, args, idx, env, state):
    _x = (
        xa_num_exact_err(head(state), hn)
        if (al_equal(idx, 0) and
            al_truthy(xa_str_in(hn, "+", "-", "*", "/", "<", "<=", ">", ">=", "=")) and
            al_eq(xa_typ_num_fold(args, env, state, None), sym("bad")))
        else True
    )
    return xa_typ_builtin_arg_type(hn, argc, idx)

# Lowercase names of a symbol list, dropping every element that is not a symbol.
def xa_tr_lows(xs, acc):
    if (pairp(xs) is None):
        return reverse(acc)
    else:
        return xa_tr_lows(tail(xs), (cons(string_downcase(str(head(xs))), acc) if symbolp(head(xs)) else acc))

# Constraint slot of a blanket-impl coherence record: one `("<tparam>" "<trait>" ...)` entry per constrained type
# parameter, the shape `xal-xif-impl-constraints-p` validates (an unconstrained parameter contributes none). The walk
# stops at `:where`: a constraint there names its trait first, and the impl's transported templates carry it.
def xa_tr_bimpl_cons(xs, acc):
    if ((pairp(xs) is None) or al_truthy(xa_tref_where_kw_p(head(xs)))):
        return reverse(acc)
    else:
        e = (
            xa_tr_lows(head(xs), None)
            if (pairp(head(xs)) and al_truthy(xa_proper_list_p(head(xs))))
            else None
        )
        return xa_tr_bimpl_cons(tail(xs), (cons(e, acc) if (xa_list_len(e) >= 2) else acc))

# Validates the optional constraint slot of a seeded `__xa_impl_meta` record, mirroring
# `xal-xif-impl-constraints-p` in `tools/xa_xao_linker.aln` so both ends accept the same records.
def xa_tr_valid_impl_cons_p(cs):
    if (cs is None):
        return True
    elif (pairp(cs) is None):
        return None
    elif (pairp(head(cs)) and
        al_truthy(xa_proper_list_p(head(cs))) and
        (xa_list_len(head(cs)) >= 2) and
        al_truthy(xa_tr_valid_supers_p(head(cs)))):
        return xa_tr_valid_impl_cons_p(tail(cs))
    else:
        return None

