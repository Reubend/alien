# [Alien pure view (python) | 103 fns, 0 structs | 0 effectful]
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

# Explicit-stack generic type evaluator implementing bidirectional HM inference, flow-sensitive narrowing,
# `let*` generalization, `mv-let`/`values` destructuring, `case`/`cond` joins, and lambda inference.
def xa_gtyp_eval(expr, env, kstk, state, dyn):
    if (expr is None):
        return xa_gtyp_cont("nil", env, kstk, state, dyn)
    elif f64p(expr):
        return xa_gtyp_cont("f64", env, kstk, state, dyn)
    elif numberp(expr):
        return xa_gtyp_cont(xa_gtyp_int_lit_type(expr), env, kstk, state, dyn)
    elif stringp(expr):
        return xa_gtyp_cont("str", env, kstk, state, dyn)
    elif symbolp(expr):
        sr = xa_gtyp_eval_sym(expr, env, state, dyn)
        return xa_gtyp_cont(head(sr), env, kstk, state, tail(sr))
    elif (pairp(expr) is None):
        return xa_gtyp_cont(None, env, kstk, state, dyn)
    else:
        hd = head(expr)
        args = tail(expr)
        if (symbolp(hd) is None):
            return xa_gtyp_eval(hd, env, cons([0, "", expr, None, args, env], kstk), state, dyn)
        else:
            __xar_case_k = hd
            if al_equal(__xar_case_k, sym("quote")):
                qr = xa_gtyp_quote_eval(head(args), None, dyn)
                return xa_gtyp_cont(head(qr), env, kstk, state, tail(qr))
            elif al_equal(__xar_case_k, sym("progn")) or al_equal(__xar_case_k, sym("with-arena")):
                if (args is None):
                    return xa_gtyp_cont(None, env, kstk, state, dyn)
                elif (tail(args) is None):
                    return xa_gtyp_eval(head(args), env, kstk, state, dyn)
                else:
                    return xa_gtyp_eval(head(args), env, cons([4, xa_gtyp_push_pairs_env(tail(args), env), True, None], kstk), state, dyn)
            elif al_equal(__xar_case_k, sym("let")) or al_equal(__xar_case_k, sym("let*")):
                bnds = head(args)
                body = tail(args)
                if (body is None):
                    return xa_gtyp_cont(None, env, kstk, state, dyn)
                else:
                    bprog = xa_mac_mk_progn(body)
                    if (bnds is None):
                        return xa_gtyp_eval(bprog, env, kstk, state, dyn)
                    else:
                        b0 = head(bnds)
                        v0 = str(xa_mac_bnd_var(b0))
                        r0 = nth(1, b0)
                        bgid = tail(dyn)
                        fr = (
                            [3, v0, tail(bnds), bprog, env, bgid, r0]
                            if al_eq(hd, sym("let*"))
                            else [2, v0, tail(bnds), bprog, env, env, bgid, r0]
                        )
                        return xa_gtyp_eval(r0, env, cons(fr, kstk), state, dyn)
            elif al_equal(__xar_case_k, sym("mv-let")):
                if ((pairp(args) is None) or (pairp(tail(args)) is None)):
                    return xa_gtyp_cont(None, env, kstk, state, dyn)
                else:
                    return xa_gtyp_eval(nth(1, args), env, cons([14, head(args), tail(tail(args)), env], kstk), state, dyn)
            elif al_equal(__xar_case_k, sym("lambda")):
                return xa_gtyp_eval_lambda_arm(args, env, kstk, state, dyn)
            elif al_equal(__xar_case_k, sym("values")):
                if (args is None):
                    return xa_gtyp_cont(["values", None], env, kstk, state, dyn)
                elif (tail(args) is None):
                    return xa_gtyp_eval(head(args), env, kstk, state, dyn)
                else:
                    return xa_gtyp_eval(head(args), env, cons([13, None, tail(args), env], kstk), state, dyn)
            elif al_equal(__xar_case_k, sym("future")):
                if pairp(args):
                    _wp = xa_gtyp_chk_worker_eff("future", xa_gtyp_lam_eff_body([head(args)], env, state, head(dyn)), state)
                    return xa_gtyp_eval(head(args), env, cons([15, env], kstk), state, dyn)
                else:
                    return xa_gtyp_cont("future", env, kstk, state, dyn)
            elif al_equal(__xar_case_k, sym("if")):
                if (args is None):
                    return xa_gtyp_cont(None, env, kstk, state, dyn)
                elif (not pairp(tail(args))):
                    return xa_gtyp_eval(head(args), env, cons([4, xa_gtyp_push_pairs_env(tail(args), env), None, None], kstk), state, dyn)
                elif (tail(tail(args)) is None):
                    return xa_gtyp_eval(head(args), env, cons([5, [head(args), head(tail(args)), None], env, True], kstk), state, dyn)
                elif (pairp(tail(tail(args))) and (tail(tail(tail(args))) is None)):
                    return xa_gtyp_eval(head(args), env, cons([5, args, env, None], kstk), state, dyn)
                else:
                    return xa_gtyp_eval(head(args), env, cons([4, xa_gtyp_push_pairs_env(tail(args), env), None, None], kstk), state, dyn)
            elif al_equal(__xar_case_k, sym("cond")):
                return xa_gtyp_eval_cond(args, env, None, "__err__", kstk, state, dyn, None)
            elif al_equal(__xar_case_k, sym("case")):
                if ((pairp(args) is None) or (pairp(tail(args)) is None)):
                    return xa_gtyp_cont(None, env, kstk, state, dyn)
                else:
                    scrut = head(args)
                    _lchk = (
                        xa_mty_chk_legacy_case(scrut, tail(args), env, state, dyn)
                        if (pairp(scrut) and al_equal(head(scrut), sym("if")))
                        else True
                    )
                    hasdef = xa_gtyp_case_has_def_p(tail(args), None)
                    return xa_gtyp_eval(scrut, env, cons([8, scrut, tail(args), hasdef, env], kstk), state, dyn)
            elif al_equal(__xar_case_k, sym("and")):
                if (args is None):
                    return xa_gtyp_cont("bool", env, kstk, state, dyn)
                elif (tail(args) is None):
                    return xa_gtyp_eval(head(args), env, cons([9, env, None], kstk), state, dyn)
                else:
                    _lchk = (
                        xa_mty_chk_legacy_and(expr, env, state, dyn)
                        if (pairp(head(args)) and
                            symbolp(head(head(args))) and
                            al_equal(str(head(head(args))), "__xa_plain_vec_p"))
                        else True
                    )
                    items = xa_gtyp_short_circuit_items(args, True, env, state, dyn, None)
                    return xa_gtyp_eval(head(args), env, cons([4, tail(items), True, [9, env, True]], kstk), state, dyn)
            elif al_equal(__xar_case_k, sym("or")):
                if (args is None):
                    return xa_gtyp_cont("nil", env, kstk, state, dyn)
                else:
                    items = xa_gtyp_short_circuit_items(args, None, env, state, dyn, None)
                    return xa_gtyp_eval(head(args), env, cons([1, "__err__", tail(items), sym("or")], kstk), state, dyn)
            elif al_equal(__xar_case_k, sym("catch-return")) or al_equal(__xar_case_k, sym("return-val")):
                return xa_gtyp_eval_escape(str(hd), args, env, kstk, state, dyn)
            else:
                return xa_gtyp_eval_else_arm(hd, args, expr, env, kstk, state, dyn)

# `xa-gtyp-eval` symbol case helper: resolves a variable reference against the lexical env (instantiating a bound
# generic type), returns `bool` for `t`, and otherwise looks up a function reference.
# local
def xa_gtyp_eval_sym(expr, env, state, dyn):
    nm = str(expr)
    bh = xa_avl_get(nm, head(env))
    if (not (bh is None)):
        typ = tail(bh)
        if (typ is None):
            return cons(None, dyn)
        else:
            return xa_gtyp_env_lookup_inst(typ, dyn)
    elif al_eq(expr, True):
        return cons("bool", dyn)
    else:
        _n = xa_nt_chk_pred_value(nm, state[3])
        return xa_gtyp_fn_ref_type(nm, state, dyn)

# `xa-gtyp-eval` `lambda` arm helper: allocates fresh param uvars, computes the body effect, and directly tail-calls
# `xa-gtyp-cont` with the computed `(fn ...)` value when the lambda has a declared return, else tail-calls
# `xa-gtyp-eval` on the body under a vec-6 continuation frame that mints the function type on exit.
# local
def xa_gtyp_eval_lambda_arm(args, env, kstk, state, dyn):
    lh = xa_parse_lambda_hdr(args)
    rawps = nth(0, lh)
    hasret = nth(2, lh)
    rawret = nth(3, lh)
    lbody = nth(4, lh)
    if (lbody is None):
        return xa_gtyp_cont(["fn", xa_gtyp_mk_nils(xa_list_len(rawps), None), None], env, kstk, state, dyn)
    else:
        is_call_arg = (
            pairp(kstk) and
            (
                al_equal(head(kstk)[0], 0) and
                (al_bool((not al_equal(head(kstk)[1], ""))) or pairp(head(kstk)[3]))
            )
        )
        al = xa_gtyp_alloc_lam_params(rawps, env, tail(dyn), None, state, al_bool((not al_truthy(is_call_arg))))
        nenv = nth(0, al)
        puvs = nth(1, al)
        dyn1 = cons(head(dyn), nth(2, al))
        leff = xa_gtyp_lam_eff_body(lbody, nenv, state, head(dyn1))
        if al_truthy(hasret):
            _rv = xa_gtyp_validate_body_type(rawret, state)
            declret = xa_gtyp_raw_eval(rawret, state[7], state[3], None)
            dyn2 = xa_gtyp_chk_loop(xa_gtyp_chk_push_seq(lbody, nenv, declret, None), state, dyn1)
            subst2 = head(dyn2)
            rparams = xa_gtyp_resolve_list(puvs, subst2, None)
            rret = xa_gtyp_resolve_eval(declret, subst2, None)
            cparams = xa_gtyp_clean_orphan_uvs(puvs, rparams, cons(rret, rparams), subst2, None)
            return xa_gtyp_cont(xa_gtyp_mk_fn(cparams, rret, leff), env, kstk, state, dyn2)
        else:
            return xa_gtyp_eval(xa_mac_mk_progn(lbody), nenv, cons([6, env, puvs, leff], kstk), state, dyn1)

# `xa-gtyp-eval` `(else)` arm helper: handles `__xa_vec_lit`, `__xa_uniq`/`__xa_while`/`__xa_setq`, bare `xa-try`
# (0-arg thunk), nullary calls, and then folds up to three atom arguments into the call site, directly tail-calling
# `xa-gtyp-cont` / `xa-gtyp-eval` / `xa-gtyp-apply-call` / `xa-gtyp-eval-uniq` / `xa-gtyp-eval-discard-args` to
# keep the explicit-stack CEK evaluator in O(1) native stack space (zero wrapper cons/vec allocations).
# local
def xa_gtyp_eval_else_arm(hd, args, expr, env, kstk, state, dyn):
    hn = str(hd)
    if al_equal(hn, "__xa_vec_lit"):
        qr = (
            xa_gtyp_eval_vec("vec", args, ["i64"], state, dyn)
            if al_truthy(xa_typ_nullary_adt_literal(args, state[0], state[3]))
            else xa_gtyp_quote_eval(expr, None, dyn)
        )
        return xa_gtyp_cont(head(qr), env, kstk, state, tail(qr))
    elif al_equal(hn, "__xa_uniq"):
        return xa_gtyp_eval_uniq(args, env, kstk, state, dyn)
    elif al_equal(hn, "__xa_while"):
        return xa_gtyp_eval_discard_args(args, env, kstk, state, dyn)
    elif al_equal(hn, "__xa_setq"):
        if pairp(tail(args)):
            return xa_gtyp_eval(nth(1, args), env, kstk, state, dyn)
        else:
            return xa_gtyp_cont(None, env, kstk, state, dyn)
    elif ((al_equal(hn, "xa-try") or al_equal(hn, "__xa_b_xa-try")) and
        (xa_sb_has_p(hn, head(env)) is None) and
        (xa_sb_has_p(hn, state[1]) is None) and
        pairp(args) and
        (tail(args) is None) and
        pairp(head(args)) and
        symbolp(head(head(args))) and
        al_equal(str(head(head(args))), "lambda")):
        lps = (nth(1, head(args)) if pairp(tail(head(args))) else None)
        if pairp(lps):
            raise RuntimeError(("Type error in " + (state[0] + (": xa-try expects a 0-argument thunk, got " + (str(xa_list_len(lps)) + "-arg lambda")))))
        else:
            return xa_gtyp_eval(head(args), env, cons([12, "vec", env, "xa-try"], kstk), state, dyn)
    elif (args is None):
        return xa_gtyp_apply_call(hn, None, None, env, kstk, state, dyn)
    elif (state[8] is None):
        return xa_gtyp_eval_fold_atoms(hn, args, env, kstk, state, dyn)
    else:
        return xa_gtyp_eval(head(args), env, cons([0, hn, args, None, tail(args), env], kstk), state, dyn)

# Peels off up to three leading atom arguments, folding their types directly into the call site to short-circuit the
# continuation stack; the first non-atom argument becomes the next eval target (tail-call `xa-gtyp-eval`), else the
# fully folded call fires (tail-call `xa-gtyp-apply-call`) so the explicit-stack CEK evaluator stays O(1) native stack.
# local
def xa_gtyp_eval_fold_atoms(hn, args, env, kstk, state, dyn):
    lex = head(env)
    a0 = head(args)
    r1 = tail(args)
    v0 = xa_gtyp_try_atom_val(a0, lex)
    if (v0 is None):
        return xa_gtyp_eval(a0, env, cons([0, hn, args, None, r1, env], kstk), state, dyn)
    elif (r1 is None):
        return xa_gtyp_apply_call(hn, args, [tail(v0)], env, kstk, state, dyn)
    else:
        a1 = head(r1)
        r2 = tail(r1)
        v1 = xa_gtyp_try_atom_val(a1, lex)
        if (v1 is None):
            return xa_gtyp_eval(a1, env, cons([0, hn, args, [tail(v0)], r2, env], kstk), state, dyn)
        elif (r2 is None):
            return xa_gtyp_apply_call(hn, args, [tail(v0), tail(v1)], env, kstk, state, dyn)
        else:
            a2 = head(r2)
            r3 = tail(r2)
            v2 = xa_gtyp_try_atom_val(a2, lex)
            if (v2 is None):
                return xa_gtyp_eval(a2, env, cons([0, hn, args, [tail(v1), tail(v0)], r3, env], kstk), state, dyn)
            elif (r3 is None):
                return xa_gtyp_apply_call(hn, args, [tail(v0), tail(v1), tail(v2)], env, kstk, state, dyn)
            else:
                return xa_gtyp_eval(head(r3), env, cons([0, hn, args, [tail(v2), tail(v1), tail(v0)], tail(r3), env], kstk), state, dyn)

# Continuation machine for `xa-gtyp-eval` managing call args, branch joins, `let*` scoping, `case`/`cond`
# arms, and `setq` checks; each result type is first charged to the sandbox work clock (`xa-gtyp-charge`).
def xa_gtyp_cont(val, env, kstk, state, dyn):
    wlim = state[8]
    return xa_gtyp_cont_at(val, env, kstk, state, (dyn if (wlim is None) else xa_gtyp_charge(val, wlim, dyn)))

# Continuation dispatcher of `xa-gtyp-cont` once the sub-expression result has been charged to the work clock. A
# kind-12 frame `(vec 12 type env hn)` takes a value that escapes into `any` (an `xa-try` thunk, the value a
# `catch-return` or `return-val` hands over), checks it as an `any` argument of `hn` and continues with `type`.
def xa_gtyp_cont_at(val, env, kstk, state, dyn):
    if (kstk is None):
        return cons(val, dyn)
    else:
        fr = head(kstk)
        rem = tail(kstk)
        kind = fr[0]
        __xar_case_k = kind
        if al_equal(__xar_case_k, 0):
            done = fr[3]
            todo = fr[4]
            oenv = fr[5]
            hn = fr[1]
            args_orig = fr[2]
            if (todo is None):
                vals = ([val] if (done is None) else ([head(done), val] if (tail(done) is None) else xa_rev_prepend(done, [val])))
                return xa_gtyp_apply_call(hn, args_orig, vals, oenv, rem, state, dyn)
            else:
                return xa_gtyp_eval(head(todo), oenv, cons([0, hn, args_orig, cons(val, done), tail(todo), oenv], rem), state, dyn)
        elif al_equal(__xar_case_k, 1):
            return xa_gtyp_cont_at_1(val, env, fr, rem, state, dyn)
        elif al_equal(__xar_case_k, 2):
            return xa_gtyp_cont_at_2(val, fr, rem, state, dyn)
        elif al_equal(__xar_case_k, 3):
            return xa_gtyp_cont_at_3(val, fr, rem, state, dyn)
        elif al_equal(__xar_case_k, 4):
            todo = fr[1]
            keep = fr[2]
            after = fr[3]
            if (todo is None):
                if (not (after is None)):
                    return xa_gtyp_cont(val, env, cons(after, rem), state, dyn)
                else:
                    return xa_gtyp_cont((val if al_truthy(keep) else None), env, rem, state, dyn)
            else:
                nx = head(todo)
                if ((tail(todo) is None) and al_truthy(keep) and (after is None)):
                    return xa_gtyp_eval(head(nx), tail(nx), rem, state, dyn)
                else:
                    return xa_gtyp_eval(head(nx), tail(nx), cons([4, tail(todo), keep, after], rem), state, dyn)
        elif al_equal(__xar_case_k, 5):
            args = fr[1]
            oenv = fr[2]
            snil = fr[3]
            c0 = head(args)
            e1 = nth(1, args)
            e2 = nth(2, args)
            yes = xa_gtyp_f64_test_env(c0, True, oenv, state, head(dyn))
            no = xa_gtyp_f64_test_env(c0, None, oenv, state, head(dyn))
            tenv = (xa_gtyp_if_then_env(c0, tail(yes), state, dyn) if al_truthy(yes) else None)
            eenv = (xa_gtyp_if_else_env(c0, tail(no), state, dyn) if al_truthy(no) else None)
            if (yes is None):
                if al_truthy(no):
                    return xa_gtyp_eval(e2, eenv, rem, state, dyn)
                else:
                    return xa_gtyp_cont("__err__", env, rem, state, dyn)
            elif (no is None):
                return xa_gtyp_eval(e1, tenv, rem, state, dyn)
            else:
                return xa_gtyp_eval(e1, tenv, cons([1, "__err__", [cons(e2, eenv)], (sym("if2") if al_truthy(snil) else True)], rem), state, dyn)
        elif al_equal(__xar_case_k, 6):
            oenv = fr[1]
            puvs = fr[2]
            leff = fr[3]
            subst = head(dyn)
            rparams = xa_gtyp_resolve_list(puvs, subst, None)
            rret = (None if al_equal(val, "__err__") else xa_gtyp_resolve_eval(val, subst, None))
            cparams = xa_gtyp_clean_orphan_uvs(puvs, rparams, cons(rret, rparams), subst, None)
            return xa_gtyp_cont(xa_gtyp_mk_fn(cparams, rret, leff), oenv, rem, state, dyn)
        elif al_equal(__xar_case_k, 7):
            return xa_gtyp_cont_at_7(val, fr, rem, state, dyn)
        elif al_equal(__xar_case_k, 8):
            scrut = fr[1]
            cls = fr[2]
            hasdef = xa_sym_case_chk_eval(scrut, xa_gtyp_deref(val, head(dyn)), cls, fr[3], state[6])
            oenv = fr[4]
            arms = xa_gtyp_push_case_items(scrut, cls, oenv, state, dyn, None)
            if (arms is None):
                return xa_gtyp_cont(None, oenv, rem, state, dyn)
            else:
                a0 = head(arms)
                return xa_gtyp_eval(head(a0), tail(a0), cons([1, "__err__", tail(arms), hasdef], rem), state, dyn)
        elif al_equal(__xar_case_k, 10):
            vnm = fr[1]
            vexp = fr[2]
            oenv = fr[3]
            _bc = (True if al_equal(val, "__err__") else xa_gtrec_chk_binder_cast(val, vexp, head(dyn), "setq"))
            if (al_equal(val, "__err__") or
                ((val is None) and (xa_gtyp_eff_cast_bad_p(vexp, head(dyn)) is None))):
                return xa_gtyp_cont(val, oenv, rem, state, dyn)
            else:
                ur = xa_gtyp_compat_one(val, vexp, dyn)
                if al_truthy(head(ur)):
                    return xa_gtyp_cont(val, oenv, rem, state, tail(ur))
                else:
                    raise RuntimeError(("Type error in " + (state[0] + (": setq " + (vnm + (" expected " + (xa_gtyp_fmt_eval(vexp, head(dyn), None) + (", got " + xa_gtyp_fmt_eval(val, head(dyn), None)))))))))
        elif al_equal(__xar_case_k, 11):
            return xa_gtyp_cont_at_11(val, fr, rem, state, dyn)
        elif al_equal(__xar_case_k, 12):
            return xa_gtyp_cont_at_12(val, fr, rem, state, dyn)
        elif al_equal(__xar_case_k, 13):
            ndone = cons(xa_gtyp_primary_type(val, head(dyn)), fr[1])
            todo = fr[2]
            oenv = fr[3]
            if (todo is None):
                return xa_gtyp_cont(["values", reverse(ndone)], oenv, rem, state, dyn)
            else:
                return xa_gtyp_eval(head(todo), oenv, cons([13, ndone, tail(todo), oenv], rem), state, dyn)
        elif al_equal(__xar_case_k, 14):
            vars = fr[1]
            body = fr[2]
            oenv = fr[3]
            br = xa_gtyp_bind_mvlet(vars, val, oenv, state, dyn)
            nenv = head(br)
            dyn1 = tail(br)
            if (body is None):
                return xa_gtyp_cont(None, oenv, rem, state, dyn1)
            else:
                return xa_gtyp_eval(xa_mac_mk_progn(body), nenv, rem, state, dyn1)
        elif al_equal(__xar_case_k, 15):
            return xa_gtyp_cont(["g", "future", [xa_gtyp_primary_type(val, head(dyn))]], fr[1], rem, state, dyn)
        else:
            dval = xa_gtyp_deref_raw(val, head(dyn))
            multi = fr[2]
            if (al_equal(dval, "bool") or al_equal(dval, "nil")):
                return xa_gtyp_cont("bool", fr[1], rem, state, dyn)
            elif (al_truthy(multi) and al_truthy(xa_gtyp_ea_p(dval))):
                return xa_gtyp_cont(["ea"], fr[1], rem, state, dyn)
            elif (al_truthy(multi) and al_truthy(xa_gtyp_ja_p(dval))):
                return xa_gtyp_cont(xa_gtyp_mk_ja([dval, "nil"]), fr[1], rem, state, dyn)
            elif (al_truthy(multi) and (not (dval is None)) and (not al_equal(dval, "__err__"))):
                return xa_gtyp_cont(xa_gtyp_mk_opt_k(dval, True), fr[1], rem, state, dyn)
            else:
                return xa_gtyp_cont((None if al_truthy(multi) else val), fr[1], rem, state, dyn)

# `cont-at` kind-1 frame (branch join): widens `or` operands, joins the per-branch value into `nacc` with the current
# strictness mode, and either finalizes (last branch, preserving non-exhaustive obligations/provenance via
# `xa-gtyp-join-nonexh`) or evaluates the next queued branch.
# local
def xa_gtyp_cont_at_1(val, env, fr, rem, state, dyn):
    todo = fr[2]
    keep = fr[3]
    jval = (
        (
            lambda dv:
                ("__err__" if al_equal(dv, "nil") else (xa_gtyp_ja_strip_nil(dv) if al_truthy(xa_gtyp_ja_p(dv)) else (nth(1, dv) if (pairp(dv) and al_equal(head(dv), "?")) else val)))
        )(xa_gtyp_deref_raw(val, head(dyn)))
        if (al_eq(keep, sym("or")) and (not (todo is None)))
        else val
    )
    strict_p = al_or(
        state[10],
        lambda: (al_eq(keep, sym("if2")) or (al_eq(keep, sym("or")) and al_bool((todo is None))))
    )
    jr = xa_gtyp_join2_strict(fr[1], jval, dyn, strict_p)
    nacc = head(jr)
    dyn1 = tail(jr)
    if (todo is None):
        return xa_gtyp_cont((
            (None if (nacc is None) else nacc)
            if al_truthy(keep)
            else xa_gtyp_join_nonexh(nacc, head(dyn1))
        ), env, rem, state, dyn1)
    else:
        nx = head(todo)
        return xa_gtyp_eval(head(nx), tail(nx), cons([1, nacc, tail(todo), keep], rem), state, dyn1)

# `cont-at` kind-2 frame (`let` binding): computes the binding's type from the just-evaluated rhs, extends `cenv`
# via `xa-gtyp-env-put-alias`, and either evaluates the body or steps to the next binding under `oenv`.
# local
def xa_gtyp_cont_at_2(val, fr, rem, state, dyn):
    vn = fr[1]
    btodo = fr[2]
    bprog = fr[3]
    oenv = fr[4]
    cenv = fr[5]
    bgid = fr[6]
    rhs0 = fr[7]
    mset = state[4]
    pval = xa_gtyp_primary_type(val, head(dyn))
    btyp = xa_gtyp_bind_val_type(vn, pval, bgid, mset, head(dyn), state)
    nenv = xa_vlu_env_bind_len(
        vn,
        rhs0,
        oenv,
        mset,
        state,
        head(dyn),
        xa_gtyp_env_put_alias(vn, btyp, rhs0, oenv, mset, cenv)
    )
    if (btodo is None):
        return xa_gtyp_eval(bprog, nenv, rem, state, dyn)
    else:
        bn = head(btodo)
        nvn = str(xa_mac_bnd_var(bn))
        nrhs = nth(1, bn)
        return xa_gtyp_eval(nrhs, oenv, cons([2, nvn, tail(btodo), bprog, oenv, nenv, tail(dyn), nrhs], rem), state, dyn)

# `cont-at` kind-3 frame (`let*` binding): like kind 2 but each next rhs is evaluated under the extended `nenv`.
# local
def xa_gtyp_cont_at_3(val, fr, rem, state, dyn):
    vn = fr[1]
    btodo = fr[2]
    bprog = fr[3]
    cenv = fr[4]
    bgid = fr[5]
    rhs0 = fr[6]
    mset = state[4]
    pval = xa_gtyp_primary_type(val, head(dyn))
    btyp = xa_gtyp_bind_val_type(vn, pval, bgid, mset, head(dyn), state)
    nenv = xa_vlu_env_bind_len(
        vn,
        rhs0,
        cenv,
        mset,
        state,
        head(dyn),
        xa_gtyp_env_put_alias(vn, btyp, rhs0, cenv, mset, cenv)
    )
    if (btodo is None):
        return xa_gtyp_eval(bprog, nenv, rem, state, dyn)
    else:
        bn = head(btodo)
        nvn = str(xa_mac_bnd_var(bn))
        nrhs = nth(1, bn)
        return xa_gtyp_eval(nrhs, nenv, cons([3, nvn, tail(btodo), bprog, nenv, tail(dyn), nrhs], rem), state, dyn)

# `cont-at` kind-7 frame (`cond` arm continuation): joins the just-finished test's result into `tacc` (preserving
# join-synthesized `"ja"` provenance), decides whether the fallthrough is closed, and either runs the next clause or
# finalizes via `xa-gtyp-join-cond-arms`.
# local
def xa_gtyp_cont_at_7(val, fr, rem, state, dyn):
    cls = fr[1]
    oenv = fr[2]
    arms = fr[3]
    oexh = fr[4]
    tacc = fr[5]
    cl = head(cls)
    test = head(cl)
    isdef = xa_typ_cond_catch_all_p(test, head(oenv), state[1])
    branch = xa_gtyp_f64_test_env(test, True, oenv, state, head(dyn))
    next = xa_gtyp_f64_test_env(test, None, oenv, state, head(dyn))
    tenv = (xa_gtyp_if_then_env(test, tail(branch), state, dyn) if al_truthy(branch) else None)
    eenv = (xa_gtyp_if_else_env(test, tail(next), state, dyn) if al_truthy(next) else None)
    tonly = (al_bool((tail(cl) is None)) if al_truthy(branch) else None)
    narms = (
        cons(cons(xa_mac_mk_progn(tail(cl)), tenv), arms)
        if (al_truthy(branch) and (not al_truthy(tonly)))
        else arms
    )
    strict_p = state[10]
    dt = xa_gtyp_deref_raw(xa_gtyp_primary_type(val, head(dyn)), head(dyn))
    vt0 = ("bool" if al_truthy(isdef) else (xa_gtyp_ja_strip_nil(dt) if al_truthy(xa_gtyp_ja_p(dt)) else (xa_gtyp_deref_raw(nth(1, dt), head(dyn)) if (pairp(dt) and al_equal(head(dt), "?") and pairp(tail(dt))) else dt)))
    jr = (
        cons(tacc, dyn)
        if ((tonly is None) or ((not al_truthy(isdef)) and al_equal(vt0, "nil")))
        else xa_gtyp_join2_strict(tacc, vt0, dyn, strict_p)
    )
    ntacc = head(jr)
    dyn1 = tail(jr)
    closed = (True if (next is None) else isdef)
    exh = (oexh if al_truthy(oexh) else xa_gtyp_cond_local_never_nil_p(test, oenv, state, head(dyn1)))
    if (al_truthy(closed) or (tail(cls) is None)):
        return xa_gtyp_join_cond_arms(narms, ntacc, (closed if al_truthy(closed) else exh), oenv, rem, state, dyn1)
    else:
        return xa_gtyp_eval_cond(tail(cls), eenv, narms, ntacc, rem, state, dyn1, exh)

# `cont-at` kind-11 frame (typed `let` binder): checks the rhs type against the declared type `declt`, trying literal
# fit on mismatch; mismatches raise either a capability (`!e` subtyping) or a type error.
# local
def xa_gtyp_cont_at_11(val, fr, rem, state, dyn):
    declt = fr[1]
    oenv = fr[2]
    cval = xa_gtyp_primary_type(val, head(dyn))
    if ((declt is None) or al_truthy(xa_gtyp_ea_p(declt))):
        return xa_gtyp_cont((
            declt
            if (al_truthy(xa_gtyp_ea_p(declt)) and (xa_gtyp_deref_raw(cval, head(dyn)) is None))
            else cval
        ), oenv, rem, state, dyn)
    elif al_equal(cval, "__err__"):
        return xa_gtyp_cont(declt, oenv, rem, state, dyn)
    else:
        _bc = xa_gtrec_chk_binder_cast(cval, declt, head(dyn), "let binder")
        _nt = xa_nt_gchk_refined(cval, declt, state, dyn)
        ur0 = xa_gtyp_compat_one(cval, declt, dyn)
        ur = (ur0 if al_truthy(head(ur0)) else xa_gtyp_lit_fit(fr[3], cval, declt, oenv, state, dyn))
        if al_truthy(head(ur)):
            dyn1 = tail(ur)
            return xa_gtyp_cont((
                xa_gtyp_resolve_eval(cval, head(dyn1), None)
                if (stringp(declt) and al_truthy(xa_gtyp_eff_erase_bad_p(cval, head(dyn1))))
                else xa_gtyp_resolve_eval(declt, head(dyn1), None)
            ), oenv, rem, state, dyn1)
        else:
            da = xa_gtyp_deref(cval, head(dyn))
            dk = xa_gtyp_deref(declt, head(dyn))
            if (pairp(da) and
                al_equal(head(da), "fn") and
                pairp(dk) and
                al_equal(head(dk), "fn") and
                al_equal(xa_list_len(nth(1, da)), xa_list_len(nth(1, dk))) and
                (not al_truthy(xa_gtyp_eff_sub_p(xa_gtyp_fn_eff(da), xa_gtyp_fn_eff(dk))))):
                raise RuntimeError(("Capability error in " + (state[0] + (": function effect " + (xa_gtyp_fmt_eff(xa_gtyp_fn_eff(da)) + (" exceeds expected " + xa_gtyp_fmt_eff(xa_gtyp_fn_eff(dk))))))))
            else:
                _w = xa_gtrec_raise_why(state, cval, declt, head(dyn))
                raise RuntimeError(("Type error in " + (state[0] + (": let binding expected " + (xa_gtyp_fmt_eval(declt, head(dyn), None) + (", got " + xa_gtyp_fmt_eval(cval, head(dyn), None)))))))

# Evaluates a tail expression in the generic typechecker and checks its result against the declared return type `exp`,
# supporting `(values ...)`, `(? T)` subtyping, `(tuple ...)`, and `(fn ... eff)` sub-effecting.
def xa_gtyp_chk_ret(expr, env, exp, state, dyn):
    er = xa_gtyp_eval(expr, env, None, state, dyn)
    tr = head(er)
    dyn1 = tail(er)
    _nt = xa_nt_gchk_refined(tr, exp, state, dyn1)
    if (((exp is None) or al_truthy(xa_gtyp_ea_p(exp))) and
        (xa_gtyp_eff_claim_neg_p(tr, head(dyn1)) is None)):
        return dyn1
    else:
        dtr = xa_gtyp_deref(tr, head(dyn1))
        dexp = xa_gtyp_deref(exp, head(dyn1))
        strict_p = state[10]
        chk_tr = (
            (head(nth(1, dtr)) if pairp(nth(1, dtr)) else "nil")
            if ((strict_p is None) and
                pairp(dtr) and
                al_equal(head(dtr), "values") and
                (xa_nth_safe(2, dtr) is None) and
                (not (pairp(dexp) and al_equal(head(dexp), "values"))))
            else tr
        )
        ur0 = xa_gtyp_compat_one(chk_tr, exp, dyn1)
        ur = (ur0 if al_truthy(head(ur0)) else xa_gtyp_lit_fit(expr, chk_tr, exp, env, state, dyn1))
        if al_truthy(head(ur)):
            return tail(ur)
        elif (pairp(dtr) and
            al_equal(head(dtr), "fn") and
            pairp(dexp) and
            al_equal(head(dexp), "fn") and
            al_equal(xa_list_len(nth(1, dtr)), xa_list_len(nth(1, dexp))) and
            (not al_truthy(xa_gtyp_eff_sub_p(xa_gtyp_fn_eff(dtr), xa_gtyp_fn_eff(dexp))))):
            raise RuntimeError(("Capability error in " + (state[0] + (": function effect " + (xa_gtyp_fmt_eff(xa_gtyp_fn_eff(dtr)) + (" exceeds expected " + xa_gtyp_fmt_eff(xa_gtyp_fn_eff(dexp))))))))
        else:
            _w = xa_gtrec_raise_why(state, tr, exp, head(dyn1))
            raise RuntimeError(("Type error in " + (state[0] + (": return expected " + (xa_gtyp_fmt_eval(exp, head(dyn1), None) + (", got " + xa_gtyp_fmt_eval(tr, head(dyn1), None)))))))

# Pushes body expressions onto the generic typecheck stack, forwarding `exp` only to the final tail expression; a
# variable alone as a statement has no effect to check, so only a tail variable is typed (`xa-gtyp-chk-loop`).
def xa_gtyp_chk_push_seq(exprs, env, exp, stk):
    if (exprs is None):
        return stk
    elif (tail(exprs) is None):
        return cons([head(exprs), env, exp], stk)
    elif symbolp(head(exprs)):
        return xa_gtyp_chk_push_seq(tail(exprs), env, exp, stk)
    else:
        return xa_gtyp_chk_push_seq(tail(exprs), env, exp, cons([head(exprs), env, None], stk))

# Evaluates `let`/`let*` initializers in the generic typechecker and extends `cenv` with inferred/generalized types.
def xa_gtyp_chk_let_bnds(bnds, isstar, oenv, cenv, state, dyn):
    if (bnds is None):
        return cons(cenv, dyn)
    else:
        b = head(bnds)
        vn = str(xa_mac_bnd_var(b))
        evalenv = (cenv if al_truthy(isstar) else oenv)
        bgid = tail(dyn)
        er = xa_gtyp_eval(nth(1, b), evalenv, None, state, dyn)
        tb = xa_gtyp_primary_type(head(er), head(tail(er)))
        dyn1 = tail(er)
        tbind = xa_gtyp_bind_val_type(vn, tb, bgid, state[4], head(dyn1), state)
        nenv = xa_vlu_env_bind_len(
            vn,
            nth(1, b),
            evalenv,
            state[4],
            state,
            head(dyn1),
            xa_gtyp_env_put_alias(vn, tbind, nth(1, b), evalenv, state[4], cenv)
        )
        return xa_gtyp_chk_let_bnds(tail(bnds), isstar, oenv, nenv, state, dyn1)

# Checks the value of a reachable test-only `cond` clause, which is its truthy test (`t` for a catch-all keyword): the
# test's generic type `tt` without a `(? T)` wrapper must fit `exp` (message 18 included, so an `any` test never
# returns as a refined newtype); a `nil`-typed test never takes the clause.
def xa_gtyp_chk_test_only(tt, exp, state, dyn):
    dt = xa_gtyp_deref(xa_gtyp_primary_type(tt, head(dyn)), head(dyn))
    if ((exp is None) or al_equal(dt, "nil") or al_equal(dt, "__err__")):
        return dyn
    else:
        vt = (
            xa_gtyp_deref(nth(1, dt), head(dyn))
            if (pairp(dt) and al_equal(head(dt), "?") and pairp(tail(dt)))
            else dt
        )
        _nt = (True if al_equal(vt, "nil") else xa_nt_gchk_refined(vt, exp, state, dyn))
        ur = (cons(True, dyn) if al_equal(vt, "nil") else xa_gtyp_compat_one(vt, exp, dyn))
        if al_truthy(head(ur)):
            return tail(ur)
        else:
            raise RuntimeError(("Type error in " + (state[0] + (": return expected " + (xa_gtyp_fmt_eval(exp, head(dyn), None) + (", got " + xa_gtyp_fmt_eval(vt, head(dyn), None)))))))

# Checks reachable `cond` tests and queues bodies with flow-sensitive `then` and `else` refinements, stopping after a
# catch-all and checking the implicit `nil` fallthrough against `exp` unless a never-`nil` local test (`exh`) closed it.
def xa_gtyp_chk_cond_cls(cls, env, exp, state, dyn, stk, exh):
    if (cls is None):
        return cons(dyn, (stk if (al_truthy(exh) or (exp is None)) else cons([None, env, exp], stk)))
    else:
        cl = head(cls)
        if (pairp(cl) is None):
            return xa_gtyp_chk_cond_cls(tail(cls), env, exp, state, dyn, stk, exh)
        else:
            test = head(cl)
            er = xa_gtyp_eval(test, env, None, state, dyn)
            dyn0 = tail(er)
            isdef = xa_typ_cond_catch_all_p(test, head(env), state[1])
            branch = xa_gtyp_f64_test_env(test, True, env, state, head(dyn0))
            next = xa_gtyp_f64_test_env(test, None, env, state, head(dyn0))
            tenv = (xa_gtyp_if_then_env(test, tail(branch), state, dyn0) if al_truthy(branch) else None)
            eenv = (xa_gtyp_if_else_env(test, tail(next), state, dyn0) if al_truthy(next) else None)
            tonly = (al_bool((tail(cl) is None)) if al_truthy(branch) else None)
            dyn1 = (
                xa_gtyp_chk_test_only(("bool" if al_truthy(isdef) else head(er)), exp, state, dyn0)
                if al_truthy(tonly)
                else dyn0
            )
            s1 = (
                xa_gtyp_chk_push_seq(tail(cl), tenv, exp, stk)
                if (al_truthy(branch) and (not al_truthy(tonly)))
                else stk
            )
            if ((next is None) or al_truthy(isdef)):
                return cons(dyn1, s1)
            else:
                return xa_gtyp_chk_cond_cls(tail(cls), eenv, exp, state, dyn1, s1, (exh if al_truthy(exh) else xa_gtyp_cond_local_never_nil_p(test, env, state, head(dyn1))))

# Pushes element-wise `(expr env expected_slot)` items onto the check stack for bidirectional `(vec ...)` vs `(tuple ...)` checks.
def xa_gtyp_chk_push_tuple_elems(args, es, env, stk):
    if ((args is None) or (es is None)):
        return stk
    else:
        return xa_gtyp_chk_push_tuple_elems(tail(args), tail(es), env, cons([head(args), env, head(es)], stk))

# Queues `case` clause bodies onto the generic typecheck stack under each arm's ADT-refined environment,
# checking implicit `nil` fallthrough against `exp` when no `else`/`t` default arm is present.
def xa_gtyp_chk_case_cls(scrut, cls, hasdef, env, exp, state, dyn, stk):
    if (cls is None):
        if (al_truthy(hasdef) or (exp is None)):
            return stk
        else:
            return cons([None, env, exp], stk)
    else:
        cl = head(cls)
        if (pairp(cl) is None):
            return xa_gtyp_chk_case_cls(scrut, tail(cls), hasdef, env, exp, state, dyn, stk)
        else:
            nd = (
                hasdef
                if al_truthy(hasdef)
                else (xa_case_is_def_head_p(head(cl)) if pairp(tail(cl)) else None)
            )
            aenv = xa_gtyp_case_arm_env(scrut, cl, env, state, dyn)
            s1 = (
                (stk if (exp is None) else cons([None, aenv, exp], stk))
                if (tail(cl) is None)
                else xa_gtyp_chk_push_seq(tail(cl), aenv, exp, stk)
            )
            return xa_gtyp_chk_case_cls(scrut, tail(cls), nd, env, exp, state, dyn, s1)

# Pushes every expression in `xs` onto the generic typecheck stack with expected type `nil` (`any`).
def xa_gtyp_chk_push_any_list(xs, env, stk):
    if (xs is None):
        return stk
    else:
        return xa_gtyp_chk_push_any_list(tail(xs), env, cons([head(xs), env, None], stk))

# Explicit-stack bidirectional generic typechecker enforcing polymorphic argument, `let*`, `mv-let`, `lambda`,
# `(tuple ...)`, `case`, `cond`, `if`, and return constraints.
def xa_gtyp_chk_loop(stk, state, dyn):
    if (stk is None):
        return dyn
    else:
        item = head(stk)
        rem = tail(stk)
        expr = head(item)
        env = nth(1, item)
        exp = nth(2, item)
        if (pairp(expr) is None):
            if ((exp is None) and (state[8] is None) and (symbolp(expr) is None)):
                return xa_gtyp_chk_loop(rem, state, dyn)
            else:
                return xa_gtyp_chk_loop(rem, state, xa_gtyp_chk_ret(expr, env, exp, state, dyn))
        else:
            hd = head(expr)
            args = tail(expr)
            if (symbolp(hd) is None):
                return xa_gtyp_chk_loop(rem, state, xa_gtyp_chk_ret(expr, env, exp, state, dyn))
            else:
                __xar_case_k = hd
                if al_equal(__xar_case_k, sym("quote")):
                    if ((exp is None) and (state[8] is None)):
                        return xa_gtyp_chk_loop(rem, state, dyn)
                    else:
                        return xa_gtyp_chk_loop(rem, state, xa_gtyp_chk_ret(expr, env, exp, state, dyn))
                elif al_equal(__xar_case_k, sym("lambda")):
                    cl = xa_gtyp_chk_lambda_arm(args, expr, env, exp, rem, state, dyn)
                    return xa_gtyp_chk_loop(head(cl), state, tail(cl))
                elif al_equal(__xar_case_k, sym("vec")):
                    cv = xa_gtyp_chk_vec_arm(args, expr, env, exp, rem, state, dyn)
                    return xa_gtyp_chk_loop(head(cv), state, tail(cv))
                elif al_equal(__xar_case_k, sym("list")):
                    if ((exp is None) and
                        (state[8] is None) and
                        (state[10] is None) and
                        (xa_avl_get("list", head(env)) is None) and
                        (xa_sb_get("list", state[1]) is None)):
                        return xa_gtyp_chk_loop(xa_gtyp_chk_push_any_list(args, env, rem), state, dyn)
                    else:
                        return xa_gtyp_chk_loop(rem, state, xa_gtyp_chk_ret(expr, env, exp, state, dyn))
                elif al_equal(__xar_case_k, sym("cons")):
                    if ((exp is None) and
                        (state[8] is None) and
                        (state[10] is None) and
                        pairp(args) and
                        pairp(tail(args)) and
                        (tail(tail(args)) is None) and
                        (xa_avl_get("cons", head(env)) is None) and
                        (xa_sb_get("cons", state[1]) is None)):
                        return xa_gtyp_chk_loop(cons([head(args), env, None], cons([nth(1, args), env, None], rem)), state, dyn)
                    else:
                        return xa_gtyp_chk_loop(rem, state, xa_gtyp_chk_ret(expr, env, exp, state, dyn))
                elif al_equal(__xar_case_k, sym("values")):
                    if ((exp is None) and (state[8] is None) and (state[10] is None)):
                        return xa_gtyp_chk_loop(xa_gtyp_chk_push_any_list(args, env, rem), state, dyn)
                    else:
                        dexp = (None if (exp is None) else xa_gtyp_deref(exp, head(dyn)))
                        if (pairp(dexp) and
                            al_equal(head(dexp), "values") and
                            al_equal(xa_list_len(args), xa_list_len(nth(1, dexp)))):
                            return xa_gtyp_chk_loop(xa_gtyp_chk_push_tuple_elems(args, nth(1, dexp), env, rem), state, dyn)
                        else:
                            return xa_gtyp_chk_loop(rem, state, xa_gtyp_chk_ret(expr, env, exp, state, dyn))
                elif al_equal(__xar_case_k, sym("error")):
                    if ((xa_sb_has_p("error", head(env)) is None) and (xa_sb_get("error", state[1]) is None)):
                        return xa_gtyp_chk_loop(rem, state, tail(xa_gtyp_eval(expr, env, None, state, dyn)))
                    else:
                        return xa_gtyp_chk_loop(rem, state, xa_gtyp_chk_ret(expr, env, exp, state, dyn))
                elif al_equal(__xar_case_k, sym("progn")) or al_equal(__xar_case_k, sym("with-arena")):
                    return xa_gtyp_chk_loop(xa_gtyp_chk_push_seq(args, env, exp, rem), state, dyn)
                elif al_equal(__xar_case_k, sym("let")) or al_equal(__xar_case_k, sym("let*")):
                    lr = xa_gtyp_chk_let_bnds(head(args), al_eq(hd, sym("let*")), env, env, state, dyn)
                    return xa_gtyp_chk_loop(xa_gtyp_chk_push_seq(tail(args), head(lr), exp, rem), state, tail(lr))
                elif al_equal(__xar_case_k, sym("mv-let")):
                    pr = xa_gtyp_eval(nth(1, args), env, None, state, dyn)
                    br = xa_gtyp_bind_mvlet(head(args), head(pr), env, state, tail(pr))
                    return xa_gtyp_chk_loop(xa_gtyp_chk_push_seq(tail(tail(args)), head(br), exp, rem), state, tail(br))
                elif al_equal(__xar_case_k, sym("if")):
                    ci = xa_gtyp_chk_if_arm(args, env, exp, rem, state, dyn)
                    return xa_gtyp_chk_loop(head(ci), state, tail(ci))
                elif al_equal(__xar_case_k, sym("cond")):
                    cr = xa_gtyp_chk_cond_cls(args, env, exp, state, dyn, rem, None)
                    return xa_gtyp_chk_loop(tail(cr), state, head(cr))
                elif al_equal(__xar_case_k, sym("case")):
                    _lchk = (
                        xa_mty_chk_legacy_case(head(args), tail(args), env, state, dyn)
                        if (pairp(args) and
                            pairp(tail(args)) and
                            pairp(head(args)) and
                            al_equal(head(head(args)), sym("if")))
                        else True
                    )
                    sr = (xa_gtyp_eval(head(args), env, None, state, dyn) if pairp(args) else cons(None, dyn))
                    dyn1 = tail(sr)
                    s1 = (xa_gtyp_chk_case_cls(head(args), tail(args), xa_sym_case_chk_gen(head(args), xa_gtyp_deref(head(sr), head(dyn1)), tail(args), None), env, exp, state, dyn1, rem) if pairp(tail(args)) else (rem if (exp is None) else cons([None, env, exp], rem)))
                    return xa_gtyp_chk_loop(s1, state, dyn1)
                elif al_equal(__xar_case_k, sym("or")) or al_equal(__xar_case_k, sym("and")):
                    if (pairp(args) and
                        (al_eq(hd, sym("or")) or (tail(args) is None)) and
                        al_truthy(xa_gtyp_fn_exp_p(exp, dyn))):
                        if al_eq(hd, sym("or")):
                            return xa_gtyp_chk_loop(xa_gtyp_chk_push_all(args, env, exp, rem), state, dyn)
                        else:
                            return xa_gtyp_chk_loop(xa_gtyp_chk_push_seq(args, env, exp, rem), state, dyn)
                    else:
                        return xa_gtyp_chk_loop(rem, state, xa_gtyp_chk_ret(expr, env, exp, state, dyn))
                else:
                    ce = xa_gtyp_chk_else_arm(hd, args, expr, env, exp, rem, state, dyn)
                    return xa_gtyp_chk_loop(head(ce), state, tail(ce))

# `chk-loop` `lambda` arm: binds the lambda's parameters against the expected function type `(fn ...)`, validates its
# declared return and effect (`!e <= expected`), and queues the body under the expected return type.
# local
def xa_gtyp_chk_lambda_arm(args, expr, env, exp, rem, state, dyn):
    dexp = xa_gtyp_unwrap_opt(exp, head(dyn))
    if (pairp(dexp) and al_equal(head(dexp), "fn") and pairp(args)):
        lh = xa_parse_lambda_hdr(args)
        rawps = nth(0, lh)
        hasret = nth(2, lh)
        rawret = nth(3, lh)
        lbody = nth(4, lh)
        fps = nth(1, dexp)
        fret = nth(2, dexp)
        deff = xa_gtyp_fn_eff(dexp)
        if (not al_equal(xa_list_len(rawps), xa_list_len(fps))):
            raise RuntimeError(("Type error in " + (state[0] + (": return expected " + (xa_gtyp_fmt_eval(dexp, head(dyn), None) + (", got " + (str(xa_list_len(rawps)) + "-arg lambda")))))))
        else:
            br = xa_gtyp_bind_lam_expected(rawps, fps, env, state, dyn)
            nenv = head(br)
            dyn0 = tail(br)
            leff = xa_gtyp_lam_eff_body(lbody, nenv, state, head(dyn0))
            _efchk = (
                raise_err(("Capability error in " + (state[0] + (": function effect " + (xa_gtyp_fmt_eff(leff) + (" exceeds expected " + xa_gtyp_fmt_eff(deff)))))))
                if ((not (deff is None)) and (not al_truthy(xa_gtyp_eff_sub_p(leff, deff))))
                else True
            )
            if al_truthy(hasret):
                _rv = xa_gtyp_validate_body_type(rawret, state)
                dret = xa_gtyp_raw_eval(rawret, state[7], state[3], None)
                ur = (cons(True, dyn0) if (fret is None) else xa_gtyp_unify_one(dret, fret, dyn0))
                if al_truthy(head(ur)):
                    return cons(xa_gtyp_chk_push_seq(lbody, nenv, dret, rem), tail(ur))
                else:
                    raise RuntimeError(("Type error in " + (state[0] + (": return expected " + (xa_gtyp_fmt_eval(fret, head(dyn0), None) + (", got " + xa_gtyp_fmt_eval(dret, head(dyn0), None)))))))
            else:
                return cons(xa_gtyp_chk_push_seq(lbody, nenv, fret, rem), dyn0)
    else:
        return cons(rem, xa_gtyp_chk_ret(expr, env, exp, state, dyn))

# `chk-loop` `vec` arm: under an unrestricted `vec` builtin, queues each element unconstrained in untyped positions
# and against each slot of a `(tuple ...)` expectation, otherwise falls back to a normal return check.
# local
def xa_gtyp_chk_vec_arm(args, expr, env, exp, rem, state, dyn):
    if ((exp is None) and
        (state[8] is None) and
        (state[10] is None) and
        (xa_avl_get("vec", head(env)) is None) and
        (xa_sb_get("vec", state[1]) is None)):
        return cons(xa_gtyp_chk_push_any_list(args, env, rem), dyn)
    elif ((not (exp is None)) and
        (xa_avl_get("vec", head(env)) is None) and
        (xa_sb_get("vec", state[1]) is None) and
        al_truthy((
            lambda dexp:
                (pairp(dexp) and (al_equal(head(dexp), "g") and al_equal(nth(1, dexp), "tuple")))
        )(xa_gtyp_unwrap_opt(exp, head(dyn))))):
        dexp = xa_gtyp_unwrap_opt(exp, head(dyn))
        es = nth(2, dexp)
        if al_equal(xa_list_len(args), xa_list_len(es)):
            return cons(xa_gtyp_chk_push_tuple_elems(args, es, env, rem), dyn)
        else:
            raise RuntimeError(("Type error in " + (state[0] + (": return expected " + (xa_gtyp_fmt_eval(dexp, head(dyn), None) + (", got " + (str(xa_list_len(args)) + "-element vec")))))))
    else:
        return cons(rem, xa_gtyp_chk_ret(expr, env, exp, state, dyn))

# `chk-loop` `if` arm: evaluates the test to update `dyn`, then queues each live branch under the test's flow-sensitive
# `then`/`else` refinement.
# local
def xa_gtyp_chk_if_arm(args, env, exp, rem, state, dyn):
    dyn1 = (tail(xa_gtyp_eval(head(args), env, None, state, dyn)) if pairp(args) else dyn)
    yes = (
        xa_gtyp_f64_test_env(head(args), True, env, state, head(dyn1))
        if pairp(args)
        else cons(True, env)
    )
    no = (
        xa_gtyp_f64_test_env(head(args), None, env, state, head(dyn1))
        if pairp(args)
        else cons(True, env)
    )
    tenv = (xa_gtyp_if_then_env(head(args), tail(yes), state, dyn1) if (al_truthy(yes) and pairp(args)) else (tail(yes) if al_truthy(yes) else env))
    eenv = (xa_gtyp_if_else_env(head(args), tail(no), state, dyn1) if (al_truthy(no) and pairp(args)) else (tail(no) if al_truthy(no) else env))
    s1 = (
        cons([(nth(2, args) if pairp(tail(tail(args))) else None), eenv, exp], rem)
        if al_truthy(no)
        else rem
    )
    s2 = (cons([nth(1, args), tenv, exp], s1) if (al_truthy(yes) and pairp(tail(args))) else s1)
    return cons(s2, dyn1)

# `chk-loop` `(else)` arm: treats privileged `__xa_*` builtins (`__xa_vec_lit`, `__xa_contract_fail`, `__xa_b_error`,
# `__xa_uniq`) specially and otherwise falls back to a normal return check.
# local
def xa_gtyp_chk_else_arm(hd, args, expr, env, exp, rem, state, dyn):
    hn = str(hd)
    if ((al_len(hn) > 0) and al_num_eq(al_at(hn, 0), 95)):
        if al_equal(hn, "__xa_vec_lit"):
            if ((exp is None) and (state[8] is None)):
                return cons(rem, dyn)
            else:
                return cons(rem, xa_gtyp_chk_ret(expr, env, exp, state, dyn))
        elif (al_equal(hn, "__xa_contract_fail") or al_equal(hn, "__xa_b_error")):
            return cons(rem, tail(xa_gtyp_eval(expr, env, None, state, dyn)))
        elif al_equal(hn, "__xa_uniq"):
            mspec = xa_mty_marker_spec(args)
            if (pairp(mspec) and al_equal(str(head(mspec)), "__xa_mexh") and pairp(tail(args))):
                r = xa_mty_sync(nth(1, mspec), env, state, dyn)
                _a = xa_mty_analyze(head(r), nth(2, mspec), nth(3, mspec), xa_mty_cx(state, tail(r)))
                return cons(cons([nth(1, args), env, exp], rem), tail(r))
            elif (pairp(tail(args)) and pairp(tail(tail(args)))):
                return cons(rem, xa_gtyp_chk_ret(expr, env, exp, state, dyn))
            else:
                return cons((cons([nth(1, args), env, exp], rem) if pairp(tail(args)) else rem), dyn)
        else:
            return cons(rem, xa_gtyp_chk_ret(expr, env, exp, state, dyn))
    else:
        return cons(rem, xa_gtyp_chk_ret(expr, env, exp, state, dyn))

# Tests whether the expectation is a function type for bidirectional checking of short-circuit operands.
def xa_gtyp_fn_exp_p(exp, dyn):
    d = xa_gtyp_deref(exp, head(dyn))
    return (pairp(d) and al_equal(head(d), "fn"))

# Pushes `or` operands onto the check stack when expecting a function type `exp`: non-last operands may
# produce `nil` (checked against `(? exp)`), while the final operand must satisfy `exp` directly.
def xa_gtyp_chk_push_all(xs, env, exp, rem):
    if (pairp(xs) is None):
        return rem
    elif (tail(xs) is None):
        return cons([head(xs), env, exp], rem)
    elif (head(xs) is None):
        return xa_gtyp_chk_push_all(tail(xs), env, exp, rem)
    else:
        return xa_gtyp_chk_push_all(tail(xs), env, exp, cons([head(xs), env, xa_gtyp_mk_opt(exp)], rem))

# Sentinel `grtbl` entry for a function whose inferred return type a later round contradicted: it reads as `any`
# everywhere and is sticky, so polymorphic recursion can neither keep the stale round-1 type nor oscillate back to it.
def xa_gtyp_widened_p(gr):
    return al_equal(gr, "__any__")

# Explicit-stack structural equality of two inferred types up to a consistent bijective renaming of `"uv"` variables
# (fresh ids differ between inference rounds), used to detect the fixed point of `xa-gtyp-infer-fix`.
def xa_gtyp_alpha_eq_loop(stk, m1, m2):
    if (stk is None):
        return True
    else:
        pr = head(stk)
        a = head(pr)
        b = tail(pr)
        rem = tail(stk)
        if (pairp(a) and
            pairp(b) and
            al_equal(head(a), "uv") and
            al_equal(head(b), "uv") and
            pairp(tail(a)) and
            pairp(tail(b))):
            ka = str(nth(1, a))
            kb = str(nth(1, b))
            ha = xa_avl_get(ka, m1)
            hb = xa_avl_get(kb, m2)
            if ((ha is None) and (hb is None)):
                return xa_gtyp_alpha_eq_loop(rem, xa_avl_put(ka, kb, m1), xa_avl_put(kb, ka, m2))
            elif ((not (ha is None)) and
                (not (hb is None)) and
                al_equal(tail(ha), kb) and
                al_equal(tail(hb), ka)):
                return xa_gtyp_alpha_eq_loop(rem, m1, m2)
            else:
                return None
        elif (pairp(a) and pairp(b)):
            return xa_gtyp_alpha_eq_loop(cons(cons(head(a), head(b)), cons(cons(tail(a), tail(b)), rem)), m1, m2)
        elif (pairp(a) or pairp(b)):
            return None
        elif al_equal(a, b):
            return xa_gtyp_alpha_eq_loop(rem, m1, m2)
        else:
            return None

# Tests whether a function last inferred at stamp `s` (`nil`: never) read a callee entry that changed after it: some
# callee in `cs` has a change stamp in `ctm` later than `s`.
def xa_gtyp_stale_p(cs, ctm, s):
    if (s is None):
        return True
    elif (cs is None):
        return None
    else:
        c = ctm.get(head(cs))
        if ((not (c is None)) and (c > s)):
            return True
        else:
            return xa_gtyp_stale_p(tail(cs), ctm, s)

# Runs one inter-procedural generic return-type inference pass over functions without explicit return annotations,
# returning `(grtbl w changed clk itm ctm)`: an entry contradicted by this round (now `any`/bottom), or a self-recursive
# function whose new type is not a fixed point of its own body (polymorphic recursion), is widened to the sticky
# `"__any__"` sentinel; `changed` lists the names whose entry was added, altered (modulo uv renaming), or widened.
# With a work budget `wlim` (Tier-1 sandbox) the work clock `w` carries over between functions. Each inference is
# stamped from clock `clk` in `itm` and each entry change in `ctm`; unless `full`, a function none of whose `deps`
# callees changed after its last stamp is skipped, since re-inferring it from identical inputs yields an alpha-equal
# type (its own entry is settled by the self-recursion re-check), so `grtbl` and `changed` match a full round.
def xa_gtyp_infer_round(names, funs, ft2, st0, has_gen, msets, selfs, grtbl, wlim, w, chg, full, deps, clk, itm, ctm):
    if (names is None):
        return [grtbl, w, chg, clk, itm, ctm]
    else:
        fn = head(names)
        old = xa_sb_get_val(fn, grtbl)
        if (al_truthy(xa_gtyp_widened_p(old)) or
            ((full is None) and (xa_gtyp_stale_p(deps.get(fn), ctm, itm.get(fn)) is None))):
            return xa_gtyp_infer_round(tail(names), funs, ft2, st0, has_gen, msets, selfs, grtbl, wlim, w, chg, full, deps, clk, itm, ctm)
        else:
            frec = funs.get(fn)
            params = nth(2, frec)
            body = nth(3, frec)
            midx = (xa_sb_get_val(" ?gfn-mono", st0) if al_truthy(has_gen) else None)
            mono = (None if (midx is None) else midx.get(fn))
            fnidx = (xa_sb_get_val(" ?ft2-norm", st0) if (mono is None) else None)
            fnent = (None if (fnidx is None) else fnidx.get(fn))
            sktmap = (None if (not (mono is None)) else (None if (has_gen is None) else (
                lambda tpidx:
                    (
                        lambda fntps:
                            (None if (fntps is None) else xa_gtyp_skolem_tmap(fntps, None))
                    )((None if (tpidx is None) else tpidx.get(fn)))
            )(xa_sb_get_val(" ?gfntp-index", st0))))
            ptypes0 = (al_at(mono, 1) if (not (mono is None)) else (al_at(fnent, 1) if (not (fnent is None)) else (
                lambda gidx:
                    (
                        lambda ghit:
                            (
                                (
                                    lambda fhit:
                                        (None if (fhit is None) else xa_gtyp_norm_list(head(fhit), None))
                                )(xa_sb_get_val(fn, ft2))
                                if (ghit is None)
                                else xa_gtyp_raw_list(head(ghit), sktmap, st0, None)
                            )
                    )((None if (gidx is None) else gidx.get(fn)))
            )((xa_sb_get_val(" ?gfn-index", st0) if al_truthy(has_gen) else None))))
            ptypes = xa_rest_fix_ptypes(fn, st0, ptypes0)
            mset = msets.get(fn)
            r1 = xa_gtyp_infer_one(fn, params, body, ptypes, sktmap, funs, ft2, st0, mset, grtbl, wlim, w)
            inf1 = head(r1)
            good = (al_bool((not (inf1 is None))) and al_bool((not al_equal(inf1, "__err__"))))
            fresh = (
                (
                    al_bool((old is None)) or
                    al_bool((xa_gtyp_alpha_eq_loop([cons(old, inf1)], None, None) is None))
                )
                if al_truthy(good)
                else None
            )
            selfr = (xa_sb_has_p(fn, selfs) if al_truthy(fresh) else None)
            r2 = (
                xa_gtyp_infer_one(fn, params, body, ptypes, sktmap, funs, ft2, st0, mset, xa_sb_put(fn, inf1, grtbl), wlim, tail(r1))
                if al_truthy(selfr)
                else r1
            )
            w1 = tail(r2)
            inf = (
                "__any__"
                if (al_truthy(selfr) and (xa_gtyp_alpha_eq_loop([cons(inf1, head(r2))], None, None) is None))
                else inf1
            )
            itm1 = map_put(itm, fn, clk)
            clk1 = al_wrap((clk + 1))
            if (good is None):
                if (old is None):
                    return xa_gtyp_infer_round(tail(names), funs, ft2, st0, has_gen, msets, selfs, grtbl, wlim, w1, chg, full, deps, clk1, itm1, ctm)
                else:
                    return xa_gtyp_infer_round(tail(names), funs, ft2, st0, has_gen, msets, selfs, xa_sb_put(fn, "__any__", grtbl), wlim, w1, cons(fn, chg), full, deps, clk1, itm1, map_put(ctm, fn, clk))
            elif (fresh is None):
                return xa_gtyp_infer_round(tail(names), funs, ft2, st0, has_gen, msets, selfs, grtbl, wlim, w1, chg, full, deps, clk1, itm1, ctm)
            else:
                return xa_gtyp_infer_round(tail(names), funs, ft2, st0, has_gen, msets, selfs, xa_sb_put(fn, inf, grtbl), wlim, w1, cons(fn, chg), full, deps, clk1, itm1, map_put(ctm, fn, clk))

# Evaluates one function body for return-type inference against `grtbl`, returning `(inferred-type . w)`
# (an inferred `fn` type with no concrete part collapses to bare `"fn"`).
def xa_gtyp_infer_one(fn, params, body, ptypes, sktmap, funs, ft2, st0, mset, grtbl, wlim, w):
    env0 = xa_gtyp_env_bind_params(params, ptypes, cons(None, None))
    state = xa_gtyp_make_state(fn, funs, ft2, st0, mset, grtbl, True, sktmap, wlim)
    er = xa_gtyp_eval(xa_typ_last_expr(body), env0, None, state, xa_vlu_with_facts(xa_gtyp_with_fn(fn, xa_gtyp_init_dyn(st0, wlim, w)), ptypes, None))
    w1 = (w if (wlim is None) else tail(tail(er)))
    inf0 = xa_gtyp_resolve_eval(head(er), head(tail(er)), None)
    inf = ("fn" if (pairp(inf0) and
        al_equal(head(inf0), "fn") and
        (xa_gtyp_fn_has_concrete_p(inf0, head(tail(er))) is None)) else (None if (al_equal(inf0, "nil") or (pairp(inf0) and al_equal(head(inf0), "?"))) else xa_gtyp_widen_inf_opt(inf0)))
    return cons(inf, w1)

# Builds a symbol-keyed copy of `nset` mapping exact and lowercased symbols to canonical function names via `!map`.
# !unique: acc: !map, -> !map
def xa_gtyp_name_sym_set(names, nset, acc: dict[Any, Any]) -> dict[Any, Any]:
    if (names is None):
        return acc
    else:
        fn = head(names)
        low = string_downcase(str(fn))
        canon = nset.get(low)
        a1: dict[Any, Any] = map_put(acc, string_to_symbol(fn), canon)  # !unique
        return xa_gtyp_name_sym_set(tail(names), nset, (a1 if al_equal(low, fn) else map_put(a1, string_to_symbol(low), canon)))

# Keeps the original case-insensitive vertex mapping, including collisions with declared functions.
# !unique: acc: !map, -> !map
def xa_gtyp_name_set(names, acc: dict[Any, Any]) -> dict[Any, Any]:
    if (names is None):
        return acc
    else:
        return xa_gtyp_name_set(tail(names), map_put(acc, string_downcase(str(head(names))), head(names)))

# Indexes bodies that participate in inference; declared returns and empty bodies have no inference step.
def xa_gtyp_infer_names(names, funs, st0, has_gen, acc):
    return xa_gtyp_infer_names_idx(names, funs, (xa_sb_get_val(" ?gfn-index", st0) if al_truthy(has_gen) else None), acc)

# Indexed worker for `xa-gtyp-infer-names` reading raw return annotations from `" ?gfn-index"`.
def xa_gtyp_infer_names_idx(names, funs, gidx, acc):
    if (names is None):
        return reverse(acc)
    else:
        fn = head(names)
        body = nth(3, funs.get(fn))
        rawret = (None if (gidx is None) else tail(gidx.get(fn)))
        return xa_gtyp_infer_names_idx(tail(names), funs, gidx, (cons(fn, acc) if (al_truthy(body) and (rawret is None)) else acc))

# Advance fused call-graph builder to the next non-empty function body in `ns`.
# local
# !unique: nsym: !map, seen: !map, deps: !map, selfs: !map
def xa_gtyp_cg_next(ns, nset, funs, fid: int, nsym: dict[Any, Any], seen: dict[Any, Any], deps: dict[Any, Any], selfs: dict[Any, Any]):
    if (ns is None):
        return cons(deps, selfs)
    else:
        fn = head(ns)
        body = nth(3, funs.get(fn))
        if (body is None):
            return xa_gtyp_cg_next(tail(ns), nset, funs, fid, nsym, seen, deps, selfs)
        else:
            low = string_downcase(fn)
            return xa_gtyp_cg_walk(body, None, [tail(ns), nset, funs, fn, low, string_to_symbol(fn), string_to_symbol(low)], fid, None, None, nsym, seen, deps, selfs)

# Fused body-callee walker across all functions: caches non-function symbol misses as `0` in `!map` `nsym` across the
# module (eliminating repeated `str`/`xa-str-has-upper-p` scans) and reuses one epoch-stamped `!map` `seen`.
# local
# !unique: nsym: !map, seen: !map, deps: !map, selfs: !map
def xa_gtyp_cg_walk(x, stk, info, fid: int, acc, selfr, nsym: dict[Any, Any], seen: dict[Any, Any], deps: dict[Any, Any], selfs: dict[Any, Any]):
    has_tail = pairp(x)
    hd = (head(x) if al_truthy(has_tail) else x)
    tl = (tail(x) if al_truthy(has_tail) else None)
    if (al_truthy(has_tail) and pairp(hd)):
        return xa_gtyp_cg_walk(hd, (stk if (tl is None) else cons(tl, stk)), info, fid, acc, selfr, nsym, seen, deps, selfs)
    elif (symbolp(hd) and (not (hd is None))):
        if (al_eq(hd, info[5]) or al_eq(hd, info[6])):
            if al_truthy(tl):
                return xa_gtyp_cg_walk(tl, stk, info, fid, acc, True, nsym, seen, deps, selfs)
            elif (stk is None):
                fn = info[3]
                return xa_gtyp_cg_next(info[0], info[1], info[2], al_wrap((fid + 1)), nsym, seen, (map_put(deps, fn, acc) if al_truthy(acc) else deps), map_put(selfs, fn, True))
            else:
                return xa_gtyp_cg_walk(head(stk), tail(stk), info, fid, acc, True, nsym, seen, deps, selfs)
        else:
            r0 = nsym.get(hd)
            if al_eq(r0, 0):
                if al_truthy(tl):
                    return xa_gtyp_cg_walk(tl, stk, info, fid, acc, selfr, nsym, seen, deps, selfs)
                elif (stk is None):
                    fn = info[3]
                    return xa_gtyp_cg_next(info[0], info[1], info[2], al_wrap((fid + 1)), nsym, seen, (map_put(deps, fn, acc) if al_truthy(acc) else deps), (map_put(selfs, fn, True) if al_truthy(selfr) else selfs))
                else:
                    return xa_gtyp_cg_walk(head(stk), tail(stk), info, fid, acc, selfr, nsym, seen, deps, selfs)
            elif (not (r0 is None)):
                add = al_bool((not al_equal(seen.get(r0), fid)))
                a1 = (cons(r0, acc) if al_truthy(add) else acc)
                if al_truthy(tl):
                    return xa_gtyp_cg_walk(tl, stk, info, fid, a1, selfr, nsym, (map_put(seen, r0, fid) if al_truthy(add) else seen), deps, selfs)
                elif (stk is None):
                    fn = info[3]
                    return xa_gtyp_cg_next(info[0], info[1], info[2], al_wrap((fid + 1)), nsym, (map_put(seen, r0, fid) if al_truthy(add) else seen), (map_put(deps, fn, a1) if al_truthy(a1) else deps), (map_put(selfs, fn, True) if al_truthy(selfr) else selfs))
                else:
                    return xa_gtyp_cg_walk(head(stk), tail(stk), info, fid, a1, selfr, nsym, (map_put(seen, r0, fid) if al_truthy(add) else seen), deps, selfs)
            else:
                s = str(hd)
                slen = al_len(s)
                if al_truthy(xa_str_has_upper_p(s, 0, slen)):
                    k = string_downcase(s)
                    is_self = al_equal(k, info[4])
                    r = (info[1].get(k) if (not al_truthy(is_self)) else None)
                    add = (al_bool((not al_equal(seen.get(r), fid))) if al_truthy(r) else None)
                    a1 = (cons(r, acc) if al_truthy(add) else acc)
                    s1 = (selfr if al_truthy(selfr) else is_self)
                    if al_truthy(tl):
                        return xa_gtyp_cg_walk(tl, stk, info, fid, a1, s1, (nsym if (al_truthy(is_self) or al_truthy(r)) else map_put(nsym, hd, 0)), (map_put(seen, r, fid) if al_truthy(add) else seen), deps, selfs)
                    elif (stk is None):
                        fn = info[3]
                        return xa_gtyp_cg_next(info[0], info[1], info[2], al_wrap((fid + 1)), (nsym if (al_truthy(is_self) or al_truthy(r)) else map_put(nsym, hd, 0)), (map_put(seen, r, fid) if al_truthy(add) else seen), (map_put(deps, fn, a1) if al_truthy(a1) else deps), (map_put(selfs, fn, True) if al_truthy(s1) else selfs))
                    else:
                        return xa_gtyp_cg_walk(head(stk), tail(stk), info, fid, a1, s1, (nsym if (al_truthy(is_self) or al_truthy(r)) else map_put(nsym, hd, 0)), (map_put(seen, r, fid) if al_truthy(add) else seen), deps, selfs)
                elif al_truthy(tl):
                    return xa_gtyp_cg_walk(tl, stk, info, fid, acc, selfr, map_put(nsym, hd, 0), seen, deps, selfs)
                elif (stk is None):
                    fn = info[3]
                    return xa_gtyp_cg_next(info[0], info[1], info[2], al_wrap((fid + 1)), map_put(nsym, hd, 0), seen, (map_put(deps, fn, acc) if al_truthy(acc) else deps), (map_put(selfs, fn, True) if al_truthy(selfr) else selfs))
                else:
                    return xa_gtyp_cg_walk(head(stk), tail(stk), info, fid, acc, selfr, map_put(nsym, hd, 0), seen, deps, selfs)
    elif al_truthy(tl):
        return xa_gtyp_cg_walk(tl, stk, info, fid, acc, selfr, nsym, seen, deps, selfs)
    elif (stk is None):
        fn = info[3]
        return xa_gtyp_cg_next(info[0], info[1], info[2], al_wrap((fid + 1)), nsym, seen, (map_put(deps, fn, acc) if al_truthy(acc) else deps), (map_put(selfs, fn, True) if al_truthy(selfr) else selfs))
    else:
        return xa_gtyp_cg_walk(head(stk), tail(stk), info, fid, acc, selfr, nsym, seen, deps, selfs)

# Builds the forward dependency map and the self-mention set, retaining all vertices that can affect the old postorder.
# A dependency on a declared function can still order inferred functions through its body; the reverse map is
# rebuilt from `deps` by `xa-gtyp-rdeps-loop` only when a non-converged fixpoint needs it.
# !unique: nsym: !map, deps: !map, selfs: !map
def xa_gtyp_call_graph(ns, nset, nsym: dict[Any, Any], funs, deps: dict[Any, Any], selfs: dict[Any, Any]):
    return xa_gtyp_cg_next(ns, nset, funs, 1, nsym, {}, deps, selfs)

# Records `fn` as a caller of every callee in `cs` in the reverse call map.
# !unique: rdeps: !map, -> !map
def xa_gtyp_add_callers(cs, fn, rdeps: dict[Any, Any]) -> dict[Any, Any]:
    if (cs is None):
        return rdeps
    else:
        return xa_gtyp_add_callers(tail(cs), fn, map_put(rdeps, head(cs), cons(fn, rdeps.get(head(cs)))))

# Rebuilds the reverse call map from the forward `deps` of `xa-gtyp-call-graph`, visiting vertices `ns` in the same
# order so every callee's caller list matches an eager build.
# !unique: rdeps: !map, -> !map
def xa_gtyp_rdeps_loop(ns, deps, rdeps: dict[Any, Any]) -> dict[Any, Any]:
    if (ns is None):
        return rdeps
    else:
        return xa_gtyp_rdeps_loop(tail(ns), deps, xa_gtyp_add_callers(deps.get(head(ns)), head(ns), rdeps))

# Marks the exact names to retain after touring the full dependency graph.
# !unique: acc: !map, -> !map
def xa_gtyp_name_set_exact(names, acc: dict[Any, Any]) -> dict[Any, Any]:
    if (names is None):
        return acc
    else:
        return xa_gtyp_name_set_exact(tail(names), map_put(acc, head(names), True))

# Explicit-stack DFS in the original edge order, yielding only vertices with an inference step.
# !unique: seen: !map
def xa_gtyp_topo_loop(todo, stk, deps, seen: dict[Any, Any], active, acc):
    if pairp(stk):
        fr = head(stk)
        fn = head(fr)
        rem = tail(fr)
        rest = tail(stk)
        if (rem is None):
            return xa_gtyp_topo_loop(todo, rest, deps, seen, active, (cons(fn, acc) if ((active is None) or (fn in active)) else acc))
        elif (head(rem) in seen):
            return xa_gtyp_topo_loop(todo, cons(cons(fn, tail(rem)), rest), deps, seen, active, acc)
        else:
            c = head(rem)
            return xa_gtyp_topo_loop(todo, cons(cons(c, deps.get(c)), cons(cons(fn, tail(rem)), rest)), deps, map_put(seen, c, True), active, acc)
    elif (todo is None):
        return reverse(acc)
    elif (head(todo) in seen):
        return xa_gtyp_topo_loop(tail(todo), stk, deps, seen, active, acc)
    else:
        return xa_gtyp_topo_loop(tail(todo), [cons(head(todo), deps.get(head(todo)))], deps, map_put(seen, head(todo), True), active, acc)

# Widens the entries changed in a non-converged last round and every inferred entry that transitively depends on
# them (it may have been computed from their stale values) to `"__any__"`; unrelated entries keep their types.
def xa_gtyp_widen_deps(work, rdeps, grtbl, seen):
    if (work is None):
        return grtbl
    elif al_truthy(xa_sb_has_p(head(work), seen)):
        return xa_gtyp_widen_deps(tail(work), rdeps, grtbl, seen)
    else:
        fn = head(work)
        g2 = (grtbl if (xa_sb_get_val(fn, grtbl) is None) else xa_sb_put(fn, "__any__", grtbl))
        return xa_gtyp_widen_deps(xa_rev_prepend(xa_sb_get_val(fn, rdeps), tail(work)), rdeps, g2, xa_sb_put(fn, True, seen))

# Re-runs inference rounds (in call-graph postorder) from `grtbl` until a round changes nothing (a consistent fixed
# point, so no stale round-1 type survives a later widening); after `left` more rounds without convergence the last
# round's changes and their transitive dependents (through the reverse map of `deps` over `cgnames`) are widened.
# Rounds re-infer only stale functions unless `full`. Returns `(grtbl . w)`.
def xa_gtyp_infer_fix(names, funs, ft2, st0, has_gen, msets, selfs, grtbl, wlim, w, left, cgnames, deps, chg, full, clk, itm, ctm):
    if (left <= 0):
        return cons(xa_gtyp_widen_deps(chg, xa_gtyp_rdeps_loop(cgnames, deps, {}), grtbl, None), w)
    else:
        r = xa_gtyp_infer_round(names, funs, ft2, st0, has_gen, msets, selfs, grtbl, wlim, w, None, full, deps, clk, itm, ctm)
        if (nth(2, r) is None):
            return cons(nth(0, r), nth(1, r))
        else:
            return xa_gtyp_infer_fix(names, funs, ft2, st0, has_gen, msets, selfs, nth(0, r), wlim, nth(1, r), (left - 1), cgnames, deps, nth(2, r), full, nth(3, r), nth(4, r), nth(5, r))

# True when any element in type list `ts` is a compound pair (`(g ...)`, `(fn ...)`, `(or ...)`, etc.), ignoring `("ea")`.
def xa_gtyp_list_has_pair_p(ts):
    if (ts is None):
        return None
    elif (pairp(head(ts)) and (not al_truthy(xa_gtyp_ea_p(head(ts))))):
        return True
    else:
        return xa_gtyp_list_has_pair_p(tail(ts))

# Predicate returning `t` when every element in an evaluated parameter type list is `nil` or explicit `("ea")`.
# local
def xa_gtyp_all_any_p(xs):
    if (xs is None):
        return True
    elif ((not (head(xs) is None)) and (not al_truthy(xa_gtyp_ea_p(head(xs))))):
        return None
    else:
        return xa_gtyp_all_any_p(tail(xs))

# Runs generic bidirectional typechecking across every function in the module using inferred `grtbl` return types,
# carrying the sandbox work clock `w` across functions when `wlim` is set; returns the final clock.
def xa_gtyp_chk_defuns(names, funs, ft2, st0, has_gen, msets, grtbl, wlim, w):
    return xa_gtyp_chk_defuns_idx(names, funs, ft2, st0, has_gen, (xa_sb_get_val(" ?gfn-index", st0) if al_truthy(has_gen) else None), (xa_sb_get_val(" ?gfn-mono", st0) if al_truthy(has_gen) else None), (xa_sb_get_val(" ?gfntp-index", st0) if al_truthy(has_gen) else None), (xa_sb_get_val(" ?gfneff-index", st0) if al_truthy(has_gen) else None), xa_sb_get_val(" ?ft2-norm", st0), msets, grtbl, wlim, w)

# Indexed worker for `xa-gtyp-chk-defuns` reusing precomputed monomorphic and normalized signature tables.
def xa_gtyp_chk_defuns_idx(names, funs, ft2, st0, has_gen, gidx, midx, tpidx, efidx, fnidx, msets, grtbl, wlim, w):
    if (names is None):
        return w
    else:
        fn = head(names)
        frec = funs.get(fn)
        params = nth(2, frec)
        body = nth(3, frec)
        if (body is None):
            return xa_gtyp_chk_defuns_idx(tail(names), funs, ft2, st0, has_gen, gidx, midx, tpidx, efidx, fnidx, msets, grtbl, wlim, w)
        else:
            mono = (None if (midx is None) else midx.get(fn))
            fnent = (fnidx.get(fn) if ((mono is None) and (not (fnidx is None))) else None)
            ghit = (None if ((not (mono is None)) or (gidx is None)) else gidx.get(fn))
            rawps = (None if (ghit is None) else head(ghit))
            rawret = (None if (ghit is None) else tail(ghit))
            fntps = (None if ((not (mono is None)) or (tpidx is None)) else tpidx.get(fn))
            sktmap0 = (None if (fntps is None) else xa_gtyp_skolem_tmap(fntps, None))
            sktmap = (
                xa_gtyp_ret_only_tmap(fn, rawps, st0, sktmap0)
                if ((mono is None) and (not (efidx is None)) and (fn in efidx))
                else sktmap0
            )
            fhit = (None if ((not (mono is None)) or (not (fnent is None))) else xa_sb_get_val(fn, ft2))
            ptypes0 = (al_at(mono, 1) if (not (mono is None)) else (al_at(fnent, 1) if (not (fnent is None)) else ((None if (fhit is None) else xa_gtyp_norm_list(head(fhit), None)) if (ghit is None) else xa_gtyp_raw_list(rawps, sktmap, st0, None))))
            ptypes = xa_rest_fix_ptypes(fn, st0, ptypes0)
            ret = ((
                al_at(mono, 3)
                if al_truthy(al_at(mono, 2))
                else (
                    lambda fh:
                        (
                            lambda rb:
                                (None if (al_truthy(has_gen) and al_truthy(xa_typ_stypes_generic_p(rb, st0))) else rb)
                        )((None if (fh is None) else xa_gtyp_norm_base(tail(fh))))
                )(xa_sb_get_val(fn, ft2))
            ) if (not (mono is None)) else (al_at(fnent, 2) if (not (fnent is None)) else (xa_gtyp_raw_eval(rawret, sktmap, st0, None) if (not (rawret is None)) else (
                lambda rbase:
                    (None if (al_truthy(has_gen) and al_truthy(xa_typ_stypes_generic_p(rbase, st0))) else rbase)
            )((None if (fhit is None) else xa_gtyp_norm_base(tail(fhit)))))))
            mset = msets.get(fn)
            env0 = xa_gtyp_env_bind_params(params, ptypes, cons(None, None))
            state = xa_gtyp_make_state(fn, funs, ft2, st0, mset, grtbl, None, sktmap, wlim)
            dyn0 = xa_gtyp_chk_loop(xa_gtyp_chk_push_seq(body, env0, ret, None), state, xa_vlu_with_facts(xa_gtyp_with_fn(fn, xa_gtyp_init_dyn(st0, wlim, w)), ptypes, ret))
            dyn = xa_gtyp_eff_tp_drain(state, dyn0)
            return xa_gtyp_chk_defuns_idx(tail(names), funs, ft2, st0, has_gen, gidx, midx, tpidx, efidx, fnidx, msets, grtbl, wlim, (w if (wlim is None) else tail(dyn)))

# Single-pass index builder over `st0` keys collecting raw signatures, function type/effect params, `" ?user_std:"`,
# and whether any `struct:`/`data:` entries exist.
def xa_gtyp_index_all(keys, st0, gidx, tpidx, efidx, has_ustd, has_sd):
    if (keys is None):
        return [gidx, tpidx, efidx, has_ustd, has_sd]
    else:
        k = head(keys)
        n = al_len(k)
        if ((n >= 6) and al_truthy(string_eq_at(k, 0, " ?gfn:"))):
            return xa_gtyp_index_all(tail(keys), st0, map_put(gidx, al_sub(k, 6, n), st0.get(k)), tpidx, efidx, has_ustd, has_sd)
        elif ((n >= 8) and al_truthy(string_eq_at(k, 0, " ?gfntp:"))):
            return xa_gtyp_index_all(tail(keys), st0, gidx, map_put(tpidx, al_sub(k, 8, n), st0.get(k)), efidx, has_ustd, has_sd)
        elif ((n >= 9) and al_truthy(string_eq_at(k, 0, " ?gfneff:"))):
            return xa_gtyp_index_all(tail(keys), st0, gidx, tpidx, map_put(efidx, al_sub(k, 9, n), st0.get(k)), has_ustd, has_sd)
        elif ((has_ustd is None) and (n >= 11) and al_truthy(string_eq_at(k, 0, " ?user_std:"))):
            return xa_gtyp_index_all(tail(keys), st0, gidx, tpidx, efidx, True, has_sd)
        elif ((has_sd is None) and
            (((n >= 7) and al_truthy(string_eq_at(k, 0, "struct:"))) or
                ((n >= 5) and al_truthy(string_eq_at(k, 0, "data:"))))):
            return xa_gtyp_index_all(tail(keys), st0, gidx, tpidx, efidx, has_ustd, True)
        else:
            return xa_gtyp_index_all(tail(keys), st0, gidx, tpidx, efidx, has_ustd, has_sd)

# Precomputes evaluated monomorphic signatures `#(argc iptypes has-rawret iret has-compound all-nil-p)` for every
# non-generic, non-effect-poly function in `gidx` so call sites and body checks skip raw-type re-evaluation.
def xa_gtyp_build_mono(ks, gidx, tpidx, efidx, alltp, st0, acc):
    if (ks is None):
        return acc
    else:
        fn = head(ks)
        ghit = gidx.get(fn)
        rawps = head(ghit)
        rawret = tail(ghit)
        if ((al_truthy(tpidx) and (fn in tpidx)) or (al_truthy(efidx) and (fn in efidx))):
            return xa_gtyp_build_mono(tail(ks), gidx, tpidx, efidx, alltp, st0, acc)
        elif ((rawret is None) and al_truthy(xa_gtyp_all_nil_p(rawps))):
            return xa_gtyp_build_mono(tail(ks), gidx, tpidx, efidx, alltp, st0, map_put(acc, fn, [xa_list_len(rawps), rawps, None, None, None, True]))
        elif ((not (alltp is None)) and
            (not (head(xa_gtyp_fresh_tmap_loop([rawps, rawret], alltp, None, 0, st0)) is None))):
            return xa_gtyp_build_mono(tail(ks), gidx, tpidx, efidx, alltp, st0, acc)
        else:
            iptypes = xa_gtyp_raw_list(rawps, None, st0, None)
            hasret = al_bool((not (rawret is None)))
            iret = (xa_gtyp_raw_eval(rawret, None, st0, None) if al_truthy(hasret) else None)
            bigret = (
                (
                    pairp(iret) and
                    al_bool((xa_gtyp_size_n([iret], None, 0, xa_gtyp_size_lim()) > xa_gtyp_size_lim()))
                )
                if al_truthy(hasret)
                else None
            )
            if al_truthy(bigret):
                return xa_gtyp_build_mono(tail(ks), gidx, tpidx, efidx, alltp, st0, acc)
            else:
                hasc = xa_gtyp_list_has_pair_p(iptypes)
                allnil = xa_gtyp_all_any_p(iptypes)
                return xa_gtyp_build_mono(tail(ks), gidx, tpidx, efidx, alltp, st0, map_put(acc, fn, [xa_list_len(rawps), iptypes, hasret, iret, hasc, allnil]))

# Pre-normalizes `ft2` signatures not covered by `gidx` into `#(argc ptypes ret has-compound all-nil-p)`.
def xa_gtyp_build_ft2_norm(ks, ft2, gidx, has_gen, st0, acc):
    if (ks is None):
        return acc
    else:
        fn = head(ks)
        if (al_truthy(gidx) and (fn in gidx)):
            return xa_gtyp_build_ft2_norm(tail(ks), ft2, gidx, has_gen, st0, acc)
        else:
            fhit = ft2.get(fn)
            ptypes = xa_gtyp_norm_list(head(fhit), None)
            rbase = xa_gtyp_norm_base(tail(fhit))
            rt = (None if (al_truthy(has_gen) and al_truthy(xa_typ_stypes_generic_p(rbase, st0))) else rbase)
            hasc = xa_gtyp_list_has_pair_p(ptypes)
            allnil = xa_gtyp_all_any_p(ptypes)
            return xa_gtyp_build_ft2_norm(tail(ks), ft2, gidx, has_gen, st0, map_put(acc, fn, [xa_list_len(ptypes), ptypes, rt, hasc, allnil]))

# Pre-indexes raw signatures once for this checker invocation, including cross-module signatures.
def xa_gtyp_index_raws(keys, st0, acc):
    if (keys is None):
        return acc
    else:
        k = head(keys)
        n = al_len(k)
        a1 = (
            xa_sb_put(al_sub(k, 6, n), st0.get(k), acc)
            if ((n >= 6) and al_truthy(string_eq_at(k, 0, " ?gfn:")))
            else acc
        )
        return xa_gtyp_index_raws(tail(keys), st0, a1)

# Runs postorder return inference and bottom-flag discovery before checking each definition.
# The sandbox keeps the original order of every charged inference, probe, and body check. A module with generics
# also records its mutation sets (for generic re-checks) and its nominal effect-claim table in `st0`.
def xa_gtyp_check_mod_lim(names, funs, tops, ft2, st0, msets, wlim):
    has_gen = xa_sb_has_p(" ?has_gen", st0)
    st1 = ({} if (st0 is None) else st0)
    keys = map_keys(st1)
    ix = xa_gtyp_index_all(keys, st1, {}, {}, {}, None, None)
    gidx0 = nth(0, ix)
    tpidx0 = nth(1, ix)
    efidx0 = nth(2, ix)
    has_ustd = nth(3, ix)
    has_sd = nth(4, ix)
    gidx = (gidx0 if (al_truthy(has_gen) and (al_len(gidx0) > 0)) else None)
    tpidx = (tpidx0 if (al_truthy(has_gen) and (al_len(tpidx0) > 0)) else None)
    efidx = (efidx0 if (al_truthy(has_gen) and (al_len(efidx0) > 0)) else None)
    alltp = (None if (gidx is None) else xa_sb_get_val(" ?all_tparams", st1))
    midx = (
        None
        if (gidx is None)
        else xa_gtyp_build_mono(map_keys(gidx), gidx, tpidx, efidx, alltp, st1, {})
    )
    fnidx = (None if (ft2 is None) else xa_gtyp_build_ft2_norm(map_keys(ft2), ft2, gidx, has_gen, st1, {}))
    st0a = map_put(map_put(map_put(map_put(map_put(map_put(map_put(st1, " ?gfn-index", gidx), " ?gfntp-index", tpidx), " ?gfneff-index", efidx), " ?gfn-mono", midx), " ?ft2-norm", fnidx), " ?has-user-std", has_ustd), " ?has-struct-data", has_sd)
    st0b = xa_gtyp_with_nt_noms(
        keys,
        (
            xa_gtyp_with_fn_noms(
                keys,
                xa_gtyp_with_pid_noms(
                    keys,
                    xa_gtyp_with_claim_noms(keys, xa_gtyp_with_tvar_noms(keys, map_put(st0a, " ?gtyp-msets", msets)))
                )
            )
            if al_truthy(has_gen)
            else st0a
        )
    )
    evtbl = (xa_gtyp_effvar_tbl(keys, st0b) if al_truthy(has_gen) else None)
    st0_2 = (st0b if (evtbl is None) else map_put(st0b, " ?effcov", evtbl))
    eligible = xa_gtyp_infer_names(names, funs, st0_2, has_gen, None)
    c1 = (xa_gtyp_flag_cands(names, funs, st0_2, None, True, None) if al_truthy(has_gen) else None)
    f1 = (
        cons(None, 1)
        if (c1 is None)
        else xa_gtyp_flags_fix(c1, funs, ft2, st0_2, msets, xa_gtyp_flags_seed(c1, None), 0, wlim, 1)
    )
    r3 = (
        f1
        if (eligible is None)
        else xa_gtyp_infer_mod(names, eligible, funs, ft2, st0_2, has_gen, msets, wlim, f1)
    )
    gr3 = head(r3)
    w3 = xa_gtyp_chk_defuns(names, funs, ft2, st0_2, has_gen, msets, gr3, wlim, tail(r3))
    if (tops is None):
        return True
    else:
        tmset = xa_typ_scan_mset_loop(tops, None)
        tstate = xa_gtyp_make_state("<top>", funs, ft2, st0_2, tmset, gr3, None, None, wlim)
        tdyn = xa_gtyp_chk_loop(xa_gtyp_chk_push_seq(tops, cons(None, None), None, None), tstate, xa_gtyp_with_fn("<top>", xa_gtyp_init_dyn(st0_2, wlim, w3)))
        _dr = xa_gtyp_eff_tp_drain(tstate, tdyn)
        return True

# Inference keeps the postorder of the full dependency graph, even through non-inferred definitions. Fixpoint rounds
# re-infer only stale functions (see `xa-gtyp-infer-round`) except under a sandbox work budget, whose clock must
# charge every body, or when two definitions share a case-folded name (the case-insensitive edges could then miss a
# read entry).
def xa_gtyp_infer_mod(names, eligible, funs, ft2, st0, has_gen, msets, wlim, f1):
    nset = xa_gtyp_name_set(names, {})
    nsym: dict[Any, Any] = xa_gtyp_name_sym_set(names, nset, {})  # !unique
    nn = al_len(names)
    cg = xa_gtyp_call_graph(names, nset, nsym, funs, {}, {})
    deps = head(cg)
    selfs = tail(cg)
    full = (al_bool((not (wlim is None))) or al_bool((not al_num_eq(al_len(nset), nn))))
    active = (None if al_eq(al_len(eligible), nn) else xa_gtyp_name_set_exact(eligible, {}))
    inames = xa_gtyp_topo_loop(names, None, deps, {}, active, None)
    r1 = xa_gtyp_infer_round(inames, funs, ft2, st0, has_gen, msets, selfs, head(f1), wlim, tail(f1), None, True, deps, 0, {}, {})
    gr1 = nth(0, r1)
    ch1 = nth(2, r1)
    r2 = (
        cons(gr1, nth(1, r1))
        if ((gr1 is None) or ((wlim is None) and (ch1 is None)))
        else xa_gtyp_infer_fix(inames, funs, ft2, st0, has_gen, msets, selfs, gr1, wlim, nth(1, r1), 4, names, deps, ch1, full, nth(3, r1), nth(4, r1), nth(5, r1))
    )
    gr2 = head(r2)
    c2 = (
        xa_gtyp_flag_cands(eligible, funs, st0, gr2, None, None)
        if (al_truthy(has_gen) and al_truthy(gr2))
        else None
    )
    if (c2 is None):
        return r2
    else:
        f2 = xa_gtyp_flags_fix(c2, funs, ft2, st0, msets, xa_gtyp_flags_seed(c2, gr2), 0, wlim, tail(r2))
        r3a = xa_gtyp_infer_round(inames, funs, ft2, st0, has_gen, msets, selfs, head(f2), wlim, tail(f2), None, True, deps, 0, {}, {})
        if (nth(2, r3a) is None):
            return cons(nth(0, r3a), nth(1, r3a))
        else:
            return xa_gtyp_infer_fix(inames, funs, ft2, st0, has_gen, msets, selfs, nth(0, r3a), wlim, nth(1, r3a), 4, names, deps, nth(2, r3a), full, nth(3, r3a), nth(4, r3a), nth(5, r3a))

# `pmap-vec` worker entry checking gradual types on one slice of functions (`t` or `nil`, trapping on first error).
def xa_typ_chk_chunk_worker(task):
    return xa_typ_chk_defuns(al_at(task, 0), al_at(task, 1), al_at(task, 2), al_at(task, 3), al_at(task, 4))

# Builds chunk task vector for parallel `xa-typ-chk-defuns-par`.
def xa_typ_chk_mk_tasks(chunks, funs, ftypes, stypes, msets, acc):
    if (chunks is None):
        return xa_air_list_to_vec(reverse(acc))
    else:
        return xa_typ_chk_mk_tasks(tail(chunks), funs, ftypes, stypes, msets, cons([head(chunks), funs, ftypes, stypes, msets], acc))

# Verifies every worker chunk in `res-vec` returned non-nil.
def xa_typ_chk_all_ok_p(rv, i, n):
    if (i >= n):
        return True
    elif (al_at(rv, i) is None):
        return None
    else:
        return xa_typ_chk_all_ok_p(rv, al_wrap((i + 1)), n)

# Runs gradual typechecking over `names`, parallelizing via `pmap-vec` only for large non-sandbox modules (>=1024 defs).
def xa_typ_chk_defuns_par(names, funs, ftypes, stypes, msets, sb):
    n = xa_list_len(names)
    if ((sb is None) and (n >= 1024)):
        nw = 8
        chunks = xa_o2_split_names_loop(names, nw, al_wrap((n // nw)), (n % nw), None)
        tasks = xa_typ_chk_mk_tasks(chunks, funs, ftypes, stypes, msets, None)
        rv = pmap_vec(xa_typ_chk_chunk_worker, tasks)
        return xa_typ_chk_all_ok_p(rv, 0, al_len(rv))
    else:
        return xa_typ_chk_defuns(names, funs, ftypes, stypes, msets)

# Runs non-generic gradual bidirectional typechecking over all module functions against their declared signatures.
def xa_typ_chk_defuns(names, funs, ftypes, stypes, msets):
    if (names is None):
        return True
    else:
        fn = head(names)
        frec = xa_sb_get_val(fn, funs)
        params = nth(2, frec)
        body = nth(3, frec)
        if (body is None):
            return xa_typ_chk_defuns(tail(names), funs, ftypes, stypes, msets)
        else:
            fhit = xa_sb_get_val(fn, ftypes)
            ptypes = (None if (fhit is None) else head(fhit))
            ret = (0 if (fhit is None) else tail(fhit))
            mset = msets.get(fn)
            env0 = xa_typ_env_bind_params(params, ptypes, None)
            state = [fn, ftypes, stypes, mset, None, funs]
            if al_truthy(xa_typ_chk_loop(xa_typ_chk_push_seq(body, env0, ret, None), state)):
                return xa_typ_chk_defuns(tail(names), funs, ftypes, stypes, msets)
            else:
                return None

# Tests whether `stypes` holds no real type/generic/struct/data metadata, ignoring the soft `" ?has_ho"` /
# `" ?has_ho_strong"` pre-scan flags and the `" ?rest_none"` marker `xa-rstl-lower-cmod` leaves on a module
# without `&rest`.
def xa_typ_st_has_only_ho_p(st):
    return (
        al_bool((st is None)) or
        (
            mapp(st) and
            al_equal(al_len(st), ((1 if (" ?has_ho" in st) else 0) + ((1 if (" ?has_ho_strong" in st) else 0) + (1 if (" ?rest_none" in st) else 0))))
        )
    )

# Fast-path check testing whether both `ftypes` and `stypes` have no type/generic metadata (ignoring HO pre-scan flags).
def xa_typ_table_empty_p(tt):
    return (
        True
        if (tt is None)
        else (xa_typ_st_has_only_ho_p(head(tail(tt))) if (head(tt) is None) else None)
    )

# Builds a shadow-proof `__xa_b_*` boolean predicate AST validating non-nullable runtime value `vsym` against `pt`
# (matching `defun` guards on 61-bit fixnum `i64`, `pvec` invariants, plain subtag-104 tuples/boxed structs/ADTs, and raw `f64`/`i64` structs).
def xa_inline_type_guard_base(vsym, pt, st0):
    if ((pt is None) or al_equal(pt, 0) or al_equal(pt, "bool")):
        return None
    elif al_truthy(xa_norm_or_desc_p(pt)):
        return xa_inline_or_guard(tail(pt), vsym, st0, None)
    elif al_equal(pt, 1):
        return [
            sym("and"),
            [sym("__xa_b_numberp"), vsym],
            [sym("__xa_b_not"), [sym("__xa_b_f64p"), vsym]],
            [sym("__xa_b_>="), vsym, -1152921504606846976],
            [sym("__xa_b_<="), vsym, 1152921504606846975]
        ]
    elif al_equal(pt, "f64"):
        return [sym("__xa_b_f64p"), vsym]
    elif al_equal(pt, "int"):
        return [sym("and"), [sym("__xa_b_numberp"), vsym], [sym("__xa_b_not"), [sym("__xa_b_f64p"), vsym]]]
    elif al_equal(pt, "num"):
        return [sym("or"), [sym("__xa_b_numberp"), vsym], [sym("__xa_b_f64p"), vsym]]
    elif al_equal(pt, "str"):
        return [sym("__xa_b_stringp"), vsym]
    elif al_equal(pt, "sym"):
        return [sym("__xa_b_symbolp"), vsym]
    elif al_truthy(xa_sym_lit_p(pt)):
        return xa_sym_guard_ast(vsym, xa_sym_lit_name(pt))
    elif al_equal(pt, "pair"):
        return [sym("__xa_b_pairp"), vsym]
    elif al_equal(pt, "fn"):
        return [sym("__xa_b_functionp"), vsym]
    elif al_equal(pt, "list"):
        return [sym("or"), [sym("__xa_b_null"), vsym], [sym("__xa_b_pairp"), vsym]]
    elif al_equal(pt, "vec"):
        return [sym("__xa_b_vecp"), vsym]
    elif al_equal(pt, "map"):
        return [sym("__xa_b_mapp"), vsym]
    elif al_truthy(xa_typ_rec_code_p(pt)):
        return xa_rec_guard_ast(vsym, pt, sym("inline"), st0)
    elif al_equal(pt, "slice"):
        return [sym("__xa_b_slicep"), vsym]
    elif al_equal(pt, "strbuf"):
        return [sym("__xa_b_strbufp"), vsym]
    elif al_equal(pt, "ext-bytes"):
        return [sym("__xa_b_ext-bytes-p"), vsym]
    elif al_equal(pt, "mut-bytes"):
        return [sym("__xa_b_mut-bytes-p"), vsym]
    elif al_equal(pt, "pid"):
        return [sym("__xa_b_pidp"), vsym]
    elif al_equal(pt, "future"):
        return [sym("__xa_b_futurep"), vsym]
    elif al_equal(pt, "i64-vec"):
        return [sym("__xa_b_i64-vecp"), vsym]
    elif al_equal(pt, "f64-vec"):
        return [sym("__xa_b_f64-vecp"), vsym]
    elif al_equal(pt, "f32-vec"):
        return [sym("__xa_b_f32-vecp"), vsym]
    elif al_equal(pt, "i32-vec"):
        return [sym("__xa_b_i32-vecp"), vsym]
    elif al_equal(pt, "u8-vec"):
        return [sym("__xa_b_u8-vecp"), vsym]
    elif al_equal(pt, "pvec"):
        return [
            sym("and"),
            [sym("__xa_plain_vec_p"), vsym],
            [sym("__xa_b_fx="), [sym("__xa_b_vec-len"), vsym], 5],
            [sym("__xa_b_symbolp"), [sym("__xa_b_vec-ref"), vsym, 0]],
            [sym("__xa_b_equal"), [sym("__xa_b_str"), [sym("__xa_b_vec-ref"), vsym, 0]], "__pvec"],
            [
                sym("let"),
                [
                    [sym("__xa_pv_c"), [sym("__xa_b_vec-ref"), vsym, 1]],
                    [sym("__xa_pv_s"), [sym("__xa_b_vec-ref"), vsym, 2]],
                    [sym("__xa_pv_r"), [sym("__xa_b_vec-ref"), vsym, 3]],
                    [sym("__xa_pv_t"), [sym("__xa_b_vec-ref"), vsym, 4]]
                ],
                [
                    sym("and"),
                    [sym("__xa_b_numberp"), sym("__xa_pv_c")],
                    [sym("__xa_b_not"), [sym("__xa_b_f64p"), sym("__xa_pv_c")]],
                    [sym("__xa_b_>="), sym("__xa_pv_c"), 0],
                    [sym("__xa_b_<="), sym("__xa_pv_c"), 1152921504606846975],
                    [sym("__xa_b_numberp"), sym("__xa_pv_s")],
                    [sym("__xa_b_not"), [sym("__xa_b_f64p"), sym("__xa_pv_s")]],
                    [sym("__xa_b_>="), sym("__xa_pv_s"), 5],
                    [sym("__xa_b_<="), sym("__xa_pv_s"), 60],
                    [sym("__xa_b_fx="), [sym("__xa_b_fxmod"), sym("__xa_pv_s"), 5], 0],
                    [sym("__xa_plain_vec_p"), sym("__xa_pv_t")],
                    [sym("__xa_b_fx="), [sym("__xa_b_vec-len"), sym("__xa_pv_t")], 32],
                    [
                        sym("or"),
                        [sym("__xa_b_null"), sym("__xa_pv_r")],
                        [
                            sym("and"),
                            [sym("__xa_plain_vec_p"), sym("__xa_pv_r")],
                            [sym("__xa_b_fx="), [sym("__xa_b_vec-len"), sym("__xa_pv_r")], 32]
                        ]
                    ]
                ]
            ]
        ]
    elif al_truthy(xa_typ_is_vecn_p(pt)):
        k = xa_typ_vecn_kind(pt)
        n = xa_typ_vecn_len(pt)
        if al_equal(k, "vec"):
            return xa_vecn_guard_and_len([sym("__xa_plain_vec_p"), vsym], [sym("__xa_b_vec-len"), vsym], n)
        elif al_equal(k, "f64-vec"):
            return xa_vecn_guard_and_len([sym("__xa_b_f64-vecp"), vsym], [sym("__xa_b_f64-vec-len"), vsym], n)
        elif al_equal(k, "i64-vec"):
            return xa_vecn_guard_and_len([sym("__xa_b_i64-vecp"), vsym], [sym("__xa_b_i64-vec-len"), vsym], n)
        elif al_equal(k, "f32-vec"):
            return xa_vecn_guard_and_len([sym("__xa_b_f32-vecp"), vsym], [sym("__xa_b_f32-vec-len"), vsym], n)
        elif al_equal(k, "i32-vec"):
            return xa_vecn_guard_and_len([sym("__xa_b_i32-vecp"), vsym], [sym("__xa_b_i32-vec-len"), vsym], n)
        else:
            return xa_vecn_guard_and_len([sym("__xa_b_u8-vecp"), vsym], [sym("__xa_b_u8-vec-len"), vsym], n)
    elif al_truthy(xa_typ_is_tup_p(pt)):
        n = xa_parse_uint_str(al_sub(pt, 4, al_len(pt)), 0, 0)
        return [sym("and"), [sym("__xa_plain_vec_p"), vsym], [sym("__xa_b_fx="), [sym("__xa_b_vec-len"), vsym], n]]
    elif (stringp(pt) and al_truthy(xa_typ_is_struct_p(pt)) and (not (st0 is None))):
        srec = xa_sb_get_val(pt, st0)
        if (srec is None):
            return None
        elif (numberp(head(srec)) and (head(srec) >= 0)):
            sn = al_sub(pt, 7, al_len(pt))
            tsym = string_to_symbol(("__struct_" + sn))
            tm = xa_sb_get_val((" ?typmeta:" + sn), st0)
            ntp = (0 if (tm is None) else nth(0, tm))
            isf64 = (xa_typ_all_f64_fields_p(tail(srec)) if al_equal(ntp, 0) else None)
            isi64 = (
                None
                if al_truthy(isf64)
                else (xa_typ_all_i64_fields_p(tail(srec)) if al_equal(ntp, 0) else None)
            )
            if al_truthy(isf64):
                return [sym("__xa_raw_f64_struct_p"), vsym, head(srec), [sym("quote"), tsym]]
            elif al_truthy(isi64):
                return [sym("__xa_raw_i64_struct_p"), vsym, head(srec), [sym("quote"), tsym]]
            else:
                return [
                    sym("and"),
                    [sym("__xa_plain_vec_p"), vsym],
                    [sym("__xa_b_fx="), [sym("__xa_b_vec-len"), vsym], (head(srec) + 1)],
                    [sym("__xa_b_eq"), [sym("__xa_b_vec-ref"), vsym, 0], [sym("quote"), tsym]]
                ]
        elif (numberp(head(srec)) and al_equal(head(srec), -1) and pairp(tail(srec))):
            drec = tail(srec)
            base = head(drec)
            nvars = xa_list_len(nth(1, drec))
            return [
                sym("and"),
                [sym("__xa_plain_vec_p"), vsym],
                [sym("__xa_b_>="), [sym("__xa_b_vec-len"), vsym], 1],
                [
                    sym("let"),
                    [[sym("__xa_adt_t"), [sym("__xa_b_vec-ref"), vsym, 0]]],
                    [
                        sym("and"),
                        [sym("__xa_b_numberp"), sym("__xa_adt_t")],
                        [sym("__xa_b_not"), [sym("__xa_b_f64p"), sym("__xa_adt_t")]],
                        [sym("__xa_b_>="), sym("__xa_adt_t"), base],
                        [sym("__xa_b_<"), sym("__xa_adt_t"), (base + nvars)]
                    ]
                ]
            ]
        else:
            return None
    else:
        return None

# Builds a shadow-proof `__xa_b_*` boolean predicate AST validating runtime value `vsym` against normalized type `pt`
# (including nullable `"opt:..."` / `(opt . union)` wrappers and closed unions without direct self-recursion).
def xa_inline_type_guard_core(vsym, pt, st0):
    if (stringp(pt) and al_truthy(xa_typ_is_opt_p(pt))):
        ig = xa_inline_type_guard_base(vsym, xa_typ_opt_inner(pt), st0)
        if (ig is None):
            return None
        else:
            return [sym("or"), [sym("__xa_b_null"), vsym], ig]
    elif (pairp(pt) and al_eq(head(pt), sym("opt"))):
        ig = xa_inline_type_guard_base(vsym, tail(pt), st0)
        if (ig is None):
            return None
        else:
            return [sym("or"), [sym("__xa_b_null"), vsym], ig]
    else:
        return xa_inline_type_guard_base(vsym, pt, st0)

# Builds the `(or <m1-guard> <m2-guard> ...)` runtime check of a closed union, or `nil` when any member
# is unguardable (an unguardable member makes the whole union unconstrained).
def xa_inline_or_guard(ms, vsym, st0, acc):
    if (ms is None):
        if (acc is None):
            return None
        else:
            return cons(sym("or"), reverse(acc))
    else:
        g = xa_inline_type_guard_core(vsym, head(ms), st0)
        if (g is None):
            return None
        else:
            return xa_inline_or_guard(tail(ms), vsym, st0, cons(g, acc))

# Normalizes a raw surface type inside a `lambda` parameter or return annotation for runtime guard emission
# (passing `isstypes = t` for `st0` and treating function type parameters in `tpset` as erased `0`).
def xa_inline_norm_lam_type(rawt, st0, tpset):
    return xa_norm_type_in(rawt, st0, True, tpset, True)

# Builds a guard statement `(if <pred> nil (__xa_b_error msg))` for `vsym` against `rawt`, or `nil` if unconstrained.
def xa_inline_type_guard_stmt(vsym, rawt, msg, st0, tpset):
    pt = xa_inline_norm_lam_type(rawt, st0, tpset)
    pred = xa_inline_type_guard_core(vsym, pt, st0)
    if (pred is None):
        return None
    else:
        return [sym("if"), pred, None, [sym("__xa_b_error"), msg]]

# Collects inline runtime parameter guard statements for all typed parameters `(x T)` of a `lambda`.
def xa_wrap_lam_param_guards(rawps, st0, tpset, acc):
    if (rawps is None):
        return reverse(acc)
    else:
        p = head(rawps)
        if (pairp(p) and pairp(tail(p))):
            psym = head(p)
            rawt = nth(1, p)
            g = xa_inline_type_guard_stmt(psym, rawt, ("Type error: lambda parameter " + (str(psym) + " failed runtime type check")), st0, tpset)
            return xa_wrap_lam_param_guards(tail(rawps), st0, tpset, (acc if (g is None) else cons(g, acc)))
        else:
            return xa_wrap_lam_param_guards(tail(rawps), st0, tpset, acc)

# Collects temporary symbols and inline runtime return guard statements for `(values T1 ... TN)` lambda return types.
def xa_wrap_lam_mv_ret_loop(ts, idx, st0, tpset, syms, guards):
    if (ts is None):
        return cons(reverse(syms), reverse(guards))
    else:
        vs = string_to_symbol(("__xa_lr" + str(idx)))
        g = xa_inline_type_guard_stmt(vs, head(ts), ("Type error: lambda return slot " + (str(idx) + " failed runtime type check")), st0, tpset)
        return xa_wrap_lam_mv_ret_loop(tail(ts), (idx + 1), st0, tpset, cons(vs, syms), (guards if (g is None) else cons(g, guards)))

# Maps a normalized single-value lambda return type `pt` to its O(1)-stack `rt_tail_guard` AIR kind
# (`"any"` for unconstrained/bool/type-param, scalar/built-in kind string, or `nil` for composite guards).
def xa_lam_rt_tail_guard_kind(pt):
    if ((pt is None) or al_equal(pt, 0) or al_equal(pt, "bool")):
        return "any"
    elif al_equal(pt, 1):
        return "fix"
    elif al_equal(pt, "str"):
        return "string"
    elif al_equal(pt, "sym"):
        return "symbol"
    elif al_equal(pt, "fn"):
        return "closure"
    elif (stringp(pt) and
        al_truthy(xa_str_in(
            pt,
            "f64",
            "pair",
            "list",
            "vec",
            "map",
            "slice",
            "ext-bytes",
            "mut-bytes",
            "pid",
            "future",
            "i64-vec",
            "f64-vec",
            "f32-vec",
            "i32-vec",
            "u8-vec"
        ))):
        return pt
    else:
        return None

# Wraps a single-value (or 1-slot `(values T)`) lambda return, selecting O(1)-stack AIR `rt_tail_guard`
# via `(cons gk body)` for `any`/bool/type-param/scalar/built-in types and an inline guard for composite types.
def xa_wrap_lam_single_ret_guard(body, rawt, st0, tpset):
    pt = xa_inline_norm_lam_type(rawt, st0, tpset)
    tgk = xa_lam_rt_tail_guard_kind(pt)
    if (not (tgk is None)):
        return cons(tgk, body)
    else:
        pred = xa_inline_type_guard_core(sym("__xa_lr"), pt, st0)
        if (pred is None):
            return cons("any", body)
        else:
            return cons(
                None,
                [
                    [
                        sym("let"),
                        [[sym("__xa_lr"), xa_mac_mk_progn(body)]],
                        [sym("if"), pred, sym("__xa_lr"), [sym("__xa_b_error"), "Runtime type error\n"]]
                    ]
                ]
            )

# Wraps a stripped `lambda` body with return-guard metadata (`(cons tail-gk body)`): single-value and
# 1-slot `(values T)` scalar/any/bool returns use O(1)-stack `rt_tail_guard`; composite single returns and
# guarded 2+-slot `(values ...)` use inline guards; unguarded 2+-slot `(values ...)` stays unwrapped for TCO.
def xa_wrap_lam_ret_guard(body, hasret, rawret, st0, tpset):
    if ((hasret is None) or (body is None)):
        return cons(None, body)
    elif (pairp(rawret) and
        symbolp(head(rawret)) and
        al_equal(string_downcase(str(head(rawret))), "values") and
        pairp(tail(rawret))):
        slots = tail(rawret)
        if (tail(slots) is None):
            return xa_wrap_lam_single_ret_guard(body, head(slots), st0, tpset)
        else:
            mvr = xa_wrap_lam_mv_ret_loop(slots, 0, st0, tpset, None, None)
            syms = head(mvr)
            guards = tail(mvr)
            if (guards is None):
                return cons(None, body)
            else:
                return cons(
                    None,
                    [
                        cons(
                            sym("mv-let"),
                            cons(syms, cons(xa_mac_mk_progn(body), xa_append_fast(guards, [cons(sym("values"), syms)])))
                        )
                    ]
                )
    else:
        return xa_wrap_lam_single_ret_guard(body, rawret, st0, tpset)

# Explicit-stack list walker helper for `xa-strip-la-eval` removing post-typecheck let/bind/lambda annotations.
def xa_strip_la_list(xs, kstk, st0, tpset):
    if (xs is None):
        return xa_strip_la_cont(None, kstk, st0, tpset)
    else:
        return xa_strip_la_eval(head(xs), cons([0, None, tail(xs)], kstk), st0, tpset)

# Explicit-stack `case` clause walker helper for `xa-strip-la-eval`.
def xa_strip_la_clauses(cls, kstk, st0, tpset):
    if (cls is None):
        return xa_strip_la_cont(None, kstk, st0, tpset)
    else:
        cl0 = head(cls)
        return xa_strip_la_list(tail(cl0), cons([4, None, tail(cls), head(cl0)], kstk), st0, tpset)

# Strips 3-arg `(__xa_uniq ...)` wrappers, typed `mv-let` binders, and typed `lambda` headers after type checking,
# injecting shadow-proof `__xa_b_*` runtime parameter/return guards on typed lambdas. A contract's non-copying `!T`
# rebind of a `cc-borrow` read (xa-cc-borrow-read-p) loses its cast too, so AIR lowering grants the rebound name no
# in-place ownership of the parameter an `ensures` reads after the body.
def xa_strip_la_eval(expr, kstk, st0, tpset):
    if (pairp(expr) is None):
        return xa_strip_la_cont(expr, kstk, st0, tpset)
    else:
        hd = head(expr)
        args = tail(expr)
        if (symbolp(hd) is None):
            return xa_strip_la_list(expr, kstk, st0, tpset)
        else:
            hn = str(hd)
            if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
                return xa_strip_la_cont(expr, kstk, st0, tpset)
            elif al_equal(hn, "__xa_uniq"):
                if (pairp(tail(args)) is None):
                    return xa_strip_la_cont(expr, kstk, st0, tpset)
                elif ((head(args) is None) or al_truthy(xa_cc_borrow_read_p(nth(1, args)))):
                    return xa_strip_la_eval(nth(1, args), kstk, st0, tpset)
                else:
                    return xa_strip_la_eval(nth(1, args), cons([5, hd, head(args)], kstk), st0, tpset)
            elif (al_equal(hn, "let") or al_equal(hn, "let*")):
                bnds = head(args)
                body = tail(args)
                if (bnds is None):
                    return xa_strip_la_list(body, cons([1, [hd, None]], kstk), st0, tpset)
                else:
                    b0 = head(bnds)
                    return xa_strip_la_eval(nth(1, b0), cons([2, hd, None, tail(bnds), body, head(b0)], kstk), st0, tpset)
            elif al_equal(hn, "cond"):
                if (args is None):
                    return xa_strip_la_cont(expr, kstk, st0, tpset)
                else:
                    return xa_strip_la_list(head(args), cons([3, None, tail(args)], cons([1, [hd]], kstk)), st0, tpset)
            elif al_equal(hn, "case"):
                if (pairp(args) is None):
                    return xa_strip_la_cont(expr, kstk, st0, tpset)
                else:
                    return xa_strip_la_eval(head(args), cons([6, hd, tail(args)], kstk), st0, tpset)
            elif al_equal(hn, "mv-let"):
                if ((pairp(args) is None) or (pairp(tail(args)) is None)):
                    return xa_strip_la_cont(expr, kstk, st0, tpset)
                else:
                    vnames = xa_pure_param_names(head(args), None)
                    return xa_strip_la_eval(nth(1, args), cons([7, hd, vnames, tail(tail(args))], kstk), st0, tpset)
            elif al_equal(hn, "lambda"):
                if (pairp(args) is None):
                    return xa_strip_la_cont(expr, kstk, st0, tpset)
                else:
                    lh = xa_parse_lambda_hdr(args)
                    rawps = nth(0, lh)
                    pnames = nth(1, lh)
                    hasret = nth(2, lh)
                    rawret = nth(3, lh)
                    lbody = nth(4, lh)
                    return xa_strip_la_list(lbody, cons([8, hd, rawps, pnames, hasret, rawret], kstk), st0, tpset)
            elif al_equal(hn, "__xa_setq"):
                if (pairp(tail(args)) is None):
                    return xa_strip_la_cont(expr, kstk, st0, tpset)
                else:
                    return xa_strip_la_eval(nth(1, args), cons([5, hd, head(args)], kstk), st0, tpset)
            else:
                return xa_strip_la_list(args, cons([1, [hd]], kstk), st0, tpset)

# Continuation step rebuilding rewritten AST forms (including guarded stripped lambdas) for `xa-strip-la-eval`.
def xa_strip_la_cont(val, kstk, st0, tpset):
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
                return xa_strip_la_cont(reverse(ndone), rem, st0, tpset)
            else:
                return xa_strip_la_eval(head(todo), cons([0, ndone, tail(todo)], rem), st0, tpset)
        elif al_equal(kind, 1):
            return xa_strip_la_cont(xa_append_fast(nth(1, fr), val), rem, st0, tpset)
        elif al_equal(kind, 2):
            hd = nth(1, fr)
            ndone = cons([nth(5, fr), val], nth(2, fr))
            btodo = nth(3, fr)
            body = nth(4, fr)
            if (btodo is None):
                return xa_strip_la_list(body, cons([1, [hd, reverse(ndone)]], rem), st0, tpset)
            else:
                bn = head(btodo)
                return xa_strip_la_eval(nth(1, bn), cons([2, hd, ndone, tail(btodo), body, head(bn)], rem), st0, tpset)
        elif al_equal(kind, 3):
            ndone = cons(val, nth(1, fr))
            todo = nth(2, fr)
            if (todo is None):
                return xa_strip_la_cont(reverse(ndone), rem, st0, tpset)
            else:
                return xa_strip_la_list(head(todo), cons([3, ndone, tail(todo)], rem), st0, tpset)
        elif al_equal(kind, 4):
            ncl = cons(nth(3, fr), val)
            ndone = cons(ncl, nth(1, fr))
            todo = nth(2, fr)
            if (todo is None):
                return xa_strip_la_cont(reverse(ndone), rem, st0, tpset)
            else:
                nxt = head(todo)
                return xa_strip_la_list(tail(nxt), cons([4, ndone, tail(todo), head(nxt)], rem), st0, tpset)
        elif al_equal(kind, 5):
            return xa_strip_la_cont([nth(1, fr), nth(2, fr), val], rem, st0, tpset)
        elif al_equal(kind, 6):
            return xa_strip_la_clauses(nth(2, fr), cons([1, [nth(1, fr), val]], rem), st0, tpset)
        elif al_equal(kind, 7):
            return xa_strip_la_list(nth(3, fr), cons([1, [nth(1, fr), nth(2, fr), val]], rem), st0, tpset)
        else:
            hd = nth(1, fr)
            rawps = nth(2, fr)
            pnames = nth(3, fr)
            hasret = nth(4, fr)
            rawret = nth(5, fr)
            rg = xa_wrap_lam_ret_guard(val, hasret, rawret, st0, tpset)
            retgk = head(rg)
            b1 = tail(rg)
            pgs = xa_wrap_lam_param_guards(rawps, st0, tpset, None)
            b2 = (b1 if (pgs is None) else xa_append_fast(pgs, b1))
            b3 = (b2 if (retgk is None) else cons([sym("__xa_lam_ret"), retgk], b2))
            return xa_strip_la_cont(cons(hd, cons(pnames, b3)), rem, st0, tpset)

# Read-only mirror of an AST rewriter's traversal: walks the current item list `xs` of `kind` (0: expressions,
# 1: checked `let` bindings, 2: `cond` clauses, 3: `case` clauses, 4: a `case` scrutinee then its clauses) and the
# suspended `(kind . items)` frames in `stk`, dispatching heads as `xa-strip-la-eval` (mode 0) or
# `xa-ta-rw-expr-eval` (mode 1) does: returns t when the rewrite could rebuild a node differently (a form it rewrites,
# a shape it normalizes, or a malformed list it rejects).
def xa_rw_need_loop(kind, xs, stk, mode):
    if (xs is None):
        if (stk is None):
            return None
        else:
            fr = head(stk)
            return xa_rw_need_loop(head(fr), tail(fr), tail(stk), mode)
    elif (pairp(xs) is None):
        return True
    else:
        x = head(xs)
        rest = tail(xs)
        if al_equal(kind, 1):
            return xa_rw_need_step(head(tail(x)), 1, rest, stk, mode)
        elif al_equal(kind, 2):
            if (x is None):
                return xa_rw_need_loop(2, rest, stk, mode)
            elif pairp(x):
                return xa_rw_need_loop(0, x, xa_rw_need_push(2, rest, stk), mode)
            else:
                return True
        elif al_equal(kind, 3):
            if (pairp(x) and (xa_mpat_rich_p(head(x)) is None)):
                return xa_rw_need_loop(0, tail(x), xa_rw_need_push(3, rest, stk), mode)
            else:
                return True
        elif al_equal(kind, 4):
            return xa_rw_need_step(x, 3, rest, stk, mode)
        else:
            return xa_rw_need_step(x, 0, rest, stk, mode)

# Suspends the remaining items `rest` of `kind` on `stk` (an exhausted list needs no frame).
def xa_rw_need_push(kind, rest, stk):
    if (rest is None):
        return stk
    else:
        return cons(cons(kind, rest), stk)

# Examines one expression `x` for `xa-rw-need-loop`, then resumes with the remaining items `rest` of `kind`.
def xa_rw_need_step(x, kind, rest, stk, mode):
    if (pairp(x) is None):
        return xa_rw_need_loop(kind, rest, stk, mode)
    elif al_equal(mode, 0):
        return xa_strip_la_need_expr(x, kind, rest, stk)
    else:
        return xa_ta_rw_need_expr(x, kind, rest, stk)

# Compound-expression step of `xa-rw-need-loop` mode 0, dispatching on the head exactly as `xa-strip-la-eval` does
# (symbols are interned case-folded, so `case` keys match its name comparisons).
def xa_strip_la_need_expr(x, kind, rest, stk):
    hd = head(x)
    args = tail(x)
    if (symbolp(hd) is None):
        return xa_rw_need_loop(0, x, xa_rw_need_push(kind, rest, stk), 0)
    else:
        __xar_case_k = hd
        if al_equal(__xar_case_k, sym("quote")):
            return xa_rw_need_loop(kind, rest, stk, 0)
        elif al_equal(__xar_case_k, sym("let")) or al_equal(__xar_case_k, sym("let*")):
            if (pairp(args) and al_truthy(xa_mod_bnds_pair_list_p(head(args)))):
                return xa_rw_need_loop(1, head(args), xa_rw_need_push(0, tail(args), xa_rw_need_push(kind, rest, stk)), 0)
            else:
                return True
        elif al_equal(__xar_case_k, sym("cond")):
            if (args is None):
                return xa_rw_need_loop(kind, rest, stk, 0)
            else:
                return xa_rw_need_loop(2, args, xa_rw_need_push(kind, rest, stk), 0)
        elif al_equal(__xar_case_k, sym("case")):
            if pairp(args):
                return xa_rw_need_loop(4, args, xa_rw_need_push(kind, rest, stk), 0)
            else:
                return xa_rw_need_loop(kind, rest, stk, 0)
        elif al_equal(__xar_case_k, sym("mv-let")):
            if (pairp(args) and pairp(tail(args))):
                return True
            else:
                return xa_rw_need_loop(kind, rest, stk, 0)
        elif al_equal(__xar_case_k, sym("lambda")):
            if pairp(args):
                return True
            else:
                return xa_rw_need_loop(kind, rest, stk, 0)
        else:
            hn = str(hd)
            if al_equal(hn, "__xa_vec_lit"):
                return xa_rw_need_loop(kind, rest, stk, 0)
            elif (al_equal(hn, "__xa_uniq") or al_equal(hn, "__xa_setq")):
                if pairp(tail(args)):
                    return True
                else:
                    return xa_rw_need_loop(kind, rest, stk, 0)
            else:
                return xa_rw_need_loop(0, args, xa_rw_need_push(kind, rest, stk), 0)

# Applies `xa-strip-la-list` across all module `defun` bodies so downstream `-O2` and codegen see clean guarded ASTs;
# a 4-slot record whose body stripping would rebuild unchanged (`xa-rw-need-loop` mode 0) is kept as is.
def xa_strip_la_defuns(names, funs, st0):
    if (names is None):
        return funs
    else:
        fn = head(names)
        frec = xa_sb_get_val(fn, funs)
        if ((frec is None) or
            (nth(3, frec) is None) or
            ((tail(tail(tail(tail(frec)))) is None) and (xa_rw_need_loop(0, nth(3, frec), None, 0) is None))):
            return xa_strip_la_defuns(tail(names), funs, st0)
        else:
            fntps = (None if (st0 is None) else xa_sb_get_val((" ?gfntp:" + fn), st0))
            tpset = (None if (fntps is None) else xa_str_list_to_avl(fntps, None))
            nbody = xa_strip_la_list(nth(3, frec), None, st0, tpset)
            nrec = [nth(0, frec), nth(1, frec), nth(2, frec), nbody]
            return xa_strip_la_defuns(tail(names), xa_sb_put(fn, nrec, funs), st0)

# Strips typed-let/bind/lambda annotation wrappers from `mod` when `" ?has_let_ann"` is set, emitting lambda runtime guards.
def xa_strip_let_ann_mod(mod):
    tt = xa_cmod_typtbl(mod)
    st = (None if (tt is None) else head(tail(tt)))
    if ((st is None) or (xa_sb_get_val(" ?has_let_ann", st) is None)):
        return mod
    else:
        names = (
            xa_sb_get_val(" ?let_ann_fns", st)
            if al_truthy(xa_sb_has_p(" ?let_ann_fns", st))
            else xa_cmod_xcmfunord(mod)
        )
        nfuns = xa_strip_la_defuns(names, xa_cmod_xcmfuns(mod), st)
        ntops = (
            lambda ts:
                (
                    ts
                    if ((ts is None) or (xa_rw_need_loop(0, ts, None, 0) is None))
                    else xa_strip_la_list(ts, None, st, None)
                )
        )(xa_cmod_xcmtops(mod))
        v = tail(tail(tail(mod)))
        mod1 = xa_cmod_with_v(mod, map_put(map_put(v, 0, nfuns), 4, ntops))
        nst = xa_sb_put(
            " ?has_let_ann",
            None,
            (map_del(st, " ?let_ann_fns") if al_truthy(xa_sb_has_p(" ?let_ann_fns", st)) else st)
        )
        return xa_cmod_set_typtbl(mod1, [head(tt), nst])

# Explicit-stack validator enforcing `--strict-types` on one raw type expression: rejects explicit `any` and
# bare unparameterized containers (`vec`, `list`, `map`, `pair`, `pvec`, `fn`, `future`, `tuple`, generic user types).
def xa_strict_check_raw_type_loop(stk, st0, ctx, what):
    if (stk is None):
        return True
    else:
        t0 = head(stk)
        rem = tail(stk)
        if (t0 is None):
            return xa_strict_check_raw_type_loop(rem, st0, ctx, what)
        elif al_truthy(xa_bor_type_p(t0)):
            return xa_strict_check_raw_type_loop(cons(xa_bor_erase(t0), rem), st0, ctx, what)
        elif (not (xa_eff_token_name(t0) is None)):
            return xa_strict_check_raw_type_loop(rem, st0, ctx, what)
        elif symbolp(t0):
            raws = string_downcase(str(t0))
            low = (xa_type_unique_base(t0) if al_truthy(xa_type_is_unique_p(t0)) else raws)
            if (al_equal(low, "any") or al_equal(low, "t")):
                raise RuntimeError(("Strict type error in " + (ctx + (": explicit '" + (low + ("' is forbidden in " + what))))))
            elif al_equal(low, "pid"):
                raise RuntimeError(("Strict type error in " + (ctx + (": bare pid requires a message type argument (pid M) in " + what))))
            elif al_truthy(xa_str_in(low, "vec", "vector", "list", "map", "pair", "pvec", "fn", "function", "future", "tuple")):
                raise RuntimeError(("Strict type error in " + (ctx + (": unparameterized container '" + (low + ("' is forbidden in " + what))))))
            elif al_truthy((
                lambda tm:
                    (al_bool((not (tm is None))) and al_bool((nth(0, tm) > 0)))
            )((None if (st0 is None) else xa_sb_get_val((" ?typmeta:" + low), st0)))):
                raise RuntimeError(("Strict type error in " + (ctx + (": unparameterized generic type '" + (low + ("' is forbidden in " + what))))))
            else:
                return xa_strict_check_raw_type_loop(rem, st0, ctx, what)
        elif (pairp(t0) and symbolp(head(t0))):
            hs = string_downcase(str(head(t0)))
            if al_equal(hs, "quote"):
                return xa_strict_check_raw_type_loop(rem, st0, ctx, what)
            elif al_equal(hs, "fn"):
                args = tail(t0)
                fps = (head(args) if pairp(args) else None)
                fret = (nth(1, args) if (pairp(args) and pairp(tail(args))) else None)
                s1 = (xa_rev_prepend(fps, rem) if al_truthy(xa_proper_list_p(fps)) else rem)
                return xa_strict_check_raw_type_loop(cons(fret, s1), st0, ctx, what)
            else:
                return xa_strict_check_raw_type_loop((
                    xa_rev_prepend(tail(t0), rem)
                    if al_truthy(xa_proper_list_p(tail(t0)))
                    else cons(tail(t0), rem)
                ), st0, ctx, what)
        elif pairp(t0):
            return xa_strict_check_raw_type_loop(cons(head(t0), cons(tail(t0), rem)), st0, ctx, what)
        else:
            return xa_strict_check_raw_type_loop(rem, st0, ctx, what)

# Pushes post-expansion `let`/`let*` initializer expressions onto the `--strict-types` body walk stack without
# rejecting compiler-synthesized `__xa_*` bindings.
def xa_strict_push_let_bnds(bnds, rem):
    if (pairp(bnds) is None):
        return rem
    else:
        b = head(bnds)
        return xa_strict_push_let_bnds(tail(bnds), (cons(nth(1, b), rem) if (pairp(b) and pairp(tail(b))) else rem))

# Pushes `case` clause bodies (skipping key datums like `quote`) onto the `--strict-types` body walk stack.
def xa_strict_push_case_cls(cls, rem):
    if (pairp(cls) is None):
        return rem
    else:
        cl = head(cls)
        return xa_strict_push_case_cls(tail(cls), (xa_rev_prepend(tail(cl), rem) if pairp(cl) else rem))

# Pushes all `cond` clause test and body expressions onto the `--strict-types` body walk stack.
def xa_strict_push_cond_cls(cls, rem):
    if (pairp(cls) is None):
        return rem
    else:
        cl = head(cls)
        return xa_strict_push_cond_cls(tail(cls), (xa_rev_prepend(cl, rem) if pairp(cl) else rem))

# Validates all inline surface type annotations inside `exprs` (`let`, `lambda`, `mv-let`/`bind`) under `--strict-types`.
def xa_strict_check_body_loop(stk, st0, fn):
    if (stk is None):
        return True
    else:
        e = head(stk)
        rem = tail(stk)
        if (pairp(e) is None):
            return xa_strict_check_body_loop(rem, st0, fn)
        else:
            hd = head(e)
            args = tail(e)
            if (symbolp(hd) is None):
                return xa_strict_check_body_loop(xa_rev_prepend(e, rem), st0, fn)
            else:
                hn = str(hd)
                if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
                    return xa_strict_check_body_loop(rem, st0, fn)
                elif (al_equal(hn, "__xa_uniq") and
                    pairp(tail(args)) and
                    pairp(tail(tail(args))) and
                    pairp(nth(2, args)) and
                    al_equal(head(nth(2, args)), sym("quote")) and
                    pairp(tail(nth(2, args)))):
                    _ok = xa_strict_check_raw_type_loop([nth(1, nth(2, args))], st0, fn, "let binding")
                    return xa_strict_check_body_loop(cons(nth(1, args), rem), st0, fn)
                elif (al_equal(hn, "lambda") and pairp(args)):
                    lh = xa_parse_lambda_hdr(args)
                    _pk = xa_strict_check_typed_binders(nth(0, lh), st0, fn, "lambda parameter")
                    _rk = (
                        xa_strict_check_raw_type_loop([nth(3, lh)], st0, fn, "lambda return type")
                        if al_truthy(nth(2, lh))
                        else True
                    )
                    return xa_strict_check_body_loop(xa_rev_prepend(nth(4, lh), rem), st0, fn)
                elif (al_equal(hn, "mv-let") and pairp(args) and pairp(tail(args))):
                    _bk = xa_strict_check_typed_binders(head(args), st0, fn, "bind variable")
                    return xa_strict_check_body_loop(cons(nth(1, args), xa_rev_prepend(tail(tail(args)), rem)), st0, fn)
                elif ((al_equal(hn, "let") or al_equal(hn, "let*")) and pairp(args)):
                    return xa_strict_check_body_loop(xa_rev_prepend(tail(args), xa_strict_push_let_bnds(head(args), rem)), st0, fn)
                elif (al_equal(hn, "case") and pairp(args)):
                    return xa_strict_check_body_loop(cons(head(args), xa_strict_push_case_cls(tail(args), rem)), st0, fn)
                elif al_equal(hn, "cond"):
                    return xa_strict_check_body_loop(xa_strict_push_cond_cls(args, rem), st0, fn)
                else:
                    return xa_strict_check_body_loop(xa_rev_prepend(args, rem), st0, fn)

# Checks every explicitly typed binder `(x T)` in a `lambda` or `mv-let` binder list under `--strict-types`; the
# reserved element binder `__xa_re` of a generated element-refinement check is exempt (user code cannot bind it).
def xa_strict_check_typed_binders(bs, st0, fn, what):
    if (pairp(bs) is None):
        return True
    else:
        b = head(bs)
        if (pairp(b) and pairp(tail(b)) and (not al_eq(head(b), sym("__xa_re")))):
            _ok = xa_strict_check_raw_type_loop([nth(1, b)], st0, fn, (what + (" " + str(head(b)))))
            return xa_strict_check_typed_binders(tail(bs), st0, fn, what)
        else:
            return xa_strict_check_typed_binders(tail(bs), st0, fn, what)

# Checks all parameter annotations of user function `fn` under `--strict-types`.
def xa_strict_check_fn_params(fn, params, rawps, st0):
    if (params is None):
        return True
    else:
        p = head(params)
        rt = (head(rawps) if pairp(rawps) else None)
        if al_truthy(xa_rest_marker_p(p)):
            return xa_strict_check_fn_params(fn, tail(params), (tail(rawps) if pairp(rawps) else None), st0)
        elif (rt is None):
            raise RuntimeError(("Strict type error in " + (fn + (": missing type annotation for parameter " + str(p)))))
        else:
            _ok = xa_strict_check_raw_type_loop([rt], st0, fn, ("parameter " + str(p)))
            return xa_strict_check_fn_params(fn, tail(params), (tail(rawps) if pairp(rawps) else None), st0)

# Checks all field type annotations of a user `struct` or `data` variant list under `--strict-types`.
def xa_strict_check_fields(fts, st0, ctx):
    if (fts is None):
        return True
    elif ((head(fts) is None) or al_equal(head(fts), 0)):
        raise RuntimeError(("Strict type error in " + (ctx + ": missing field type annotation")))
    else:
        _ok = xa_strict_check_raw_type_loop([head(fts)], st0, ctx, "field")
        return xa_strict_check_fields(tail(fts), st0, ctx)

# Checks every variant of a user `data` declaration under `--strict-types`.
def xa_strict_check_data_vars(vars, st0, ctx):
    if (vars is None):
        return True
    else:
        v = head(vars)
        _ok = (xa_strict_check_fields(tail(v), st0, ctx) if pairp(v) else True)
        return xa_strict_check_data_vars(tail(vars), st0, ctx)

# Checks all user `struct` and `data` definitions recorded under `" ?user_types"` for `--strict-types` (the
# compiler's metadata-only dyn structs, whose internal receiver slot is unnameable, are exempt).
def xa_strict_check_user_types(names, st0):
    if (names is None):
        return True
    else:
        nm = head(names)
        tm = xa_sb_get_val((" ?typmeta:" + nm), st0)
        if ((tm is None) or al_truthy(xa_trdyn_name_p(nm))):
            return xa_strict_check_user_types(tail(names), st0)
        else:
            _ok = (
                xa_strict_check_data_vars(nth(2, tm), st0, ("data " + nm))
                if al_truthy(nth(3, tm))
                else xa_strict_check_fields(nth(2, tm), st0, ("struct " + nm))
            )
            return xa_strict_check_user_types(tail(names), st0)

# Checks all user `(type Name ...)` alias targets recorded under `" ?user_taliases"` for `--strict-types`.
def xa_strict_check_user_taliases(aliases, st0):
    if (aliases is None):
        return True
    else:
        al = head(aliases)
        _ok = xa_strict_check_raw_type_loop([tail(al)], st0, ("type " + head(al)), "alias target")
        return xa_strict_check_user_taliases(tail(aliases), st0)

# Checks all non-stdlib, non-generated user `def`/`def-` declarations in `mod` under `--strict-types`.
def xa_strict_check_defuns(names, funs, st0):
    if (names is None):
        return True
    else:
        fn = head(names)
        frec = xa_sb_get_val(fn, funs)
        skip = (
            al_bool((frec is None)) or
            (
                al_bool((nth(3, frec) is None)) or
                (
                    (al_bool((al_len(fn) >= 5)) and al_equal(al_sub(fn, 0, 5), "__xa_")) or
                    (
                        al_bool((not (xa_sb_get_val((" ?std_fn:" + fn), st0) is None))) or
                        al_bool((not (xa_sb_get_val((" ?genfn:" + fn), st0) is None)))
                    )
                )
            )
        )
        if al_truthy(skip):
            return xa_strict_check_defuns(tail(names), funs, st0)
        else:
            params = nth(2, frec)
            body = nth(3, frec)
            ghit = xa_sb_get_val((" ?gfn:" + fn), st0)
            rawps = (None if (ghit is None) else head(ghit))
            rawret = (None if (ghit is None) else tail(ghit))
            _pk = xa_strict_check_fn_params(fn, params, rawps, st0)
            _rk = (
                raise_err(("Strict type error in " + (fn + ": missing return type annotation")))
                if (rawret is None)
                else xa_strict_check_raw_type_loop([rawret], st0, fn, "return type")
            )
            _bk = xa_strict_check_body_loop(body, st0, fn)
            return xa_strict_check_defuns(tail(names), funs, st0)

# Top-level `--strict-types` structural verifier enforcing explicit parameter/return/field types and forbidding
# `any` and bare unparameterized container types across user declarations and bodies.
def xa_strict_check_mod(mod):
    tt = xa_cmod_typtbl(mod)
    st0 = (None if (tt is None) else head(tail(tt)))
    _ut = xa_strict_check_user_types((None if (st0 is None) else xa_sb_get_val(" ?user_types", st0)), st0)
    _ua = xa_strict_check_user_taliases((None if (st0 is None) else xa_sb_get_val(" ?user_taliases", st0)), st0)
    _ud = xa_strict_check_defuns(xa_cmod_xcmfunord(mod), xa_cmod_xcmfuns(mod), st0)
    tops = xa_cmod_xcmtops(mod)
    if (tops is None):
        return True
    else:
        return xa_strict_check_body_loop(tops, st0, "<top-level>")

# Validation-only gradual/generic check for dropped dead functions: infers return types across `mod`'s reachable
# closure (`names`), then checks only `chk-names` (`dead`), skipping unused AST annotation-strip/f64abi materialization.
def xa_infer_types_mod_chk_subset(mod, chk_names):
    _cf = xa_check_strict_notc_conflict(mod)
    strict_p = xa_cmod_strict_types_p(mod)
    tt0 = xa_cmod_typtbl(mod)
    hasexp = (strict_p if al_truthy(strict_p) else al_bool((not al_truthy(xa_typ_table_empty_p(tt0)))))
    st0pre = (None if (tt0 is None) else head(tail(tt0)))
    untyped_ho = (
        (
            (
                (
                    al_bool((xa_cmod_sandbox_p(mod) is None)) and
                    al_bool((xa_sb_has_p(" ?o2_transformed", st0pre) is None))
                )
                if al_truthy(xa_sb_has_p(" ?has_ho_strong", st0pre))
                else None
            )
            if (not (st0pre is None))
            else None
        )
        if (hasexp is None)
        else None
    )
    if ((hasexp is None) and
        (untyped_ho is None) and
        (xa_cmod_o2_p(mod) is None) and
        (xa_nte_needed_p(st0pre) is None)):
        return True
    else:
        ft0 = (None if (tt0 is None) else head(tt0))
        st0 = (None if (tt0 is None) else head(tail(tt0)))
        names = xa_cmod_xcmfunord(mod)
        funs = xa_cmod_xcmfuns(mod)
        synced = xa_typ_sync_fix_loop(names, funs, ft0, xa_cmod_xcmfixparams(mod))
        ft0s = head(synced)
        notc = al_bool((not (xa_nth_safe(6, xa_cmod_cflags(mod)) is None)))
        _sck = (
            xa_strict_check_mod(mod)
            if (al_truthy(strict_p) and
                (notc is None) and
                ((st0 is None) or (xa_sb_has_p(" ?o2_transformed", st0) is None)))
            else True
        )
        run_gtyp = (
            (
                untyped_ho
                if al_truthy(untyped_ho)
                else (
                    (
                        (al_bool((st0 is None)) or al_bool((xa_sb_has_p(" ?o2_transformed", st0) is None)))
                        if al_truthy((
                            strict_p
                            if al_truthy(strict_p)
                            else al_or(
                                xa_sb_has_p(" ?has_gen", st0),
                                lambda: al_or(
                                    xa_sb_has_p(" ?has_ho", st0),
                                    lambda: al_or(
                                        xa_sb_has_p(" ?has_ho_strong", st0),
                                        lambda: (
                                            al_bool((xa_sb_has_p(" ?nt_erased", st0) is None))
                                            if al_truthy(xa_nte_needed_p(st0))
                                            else None
                                        )
                                    )
                                )
                            )
                        ))
                        else None
                    )
                    if al_truthy(hasexp)
                    else None
                )
            )
            if (notc is None)
            else None
        )
        ut0 = xa_cmod_utbl(mod)
        msets = ({} if al_truthy(notc) else ((
            lambda sfns:
                ({} if (sfns is None) else xa_typ_build_msets(sfns, funs, {}))
        )(xa_sb_get_val(" ?setq_fns", ut0)) if ((not (ut0 is None)) and al_truthy(xa_sb_has_p(" ?saw_setq_scan", ut0))) else xa_typ_build_msets(names, funs, {})))
        ft1 = (ft0s if al_truthy(notc) else xa_typ_infer_round(names, funs, ft0s, st0, msets))
        ft2 = (
            ft1
            if (al_truthy(notc) or al_eq(ft1, ft0s))
            else xa_typ_infer_round(names, funs, ft1, st0, msets)
        )
        ftc0 = (
            ft2
            if (al_truthy(notc) or al_eq(ft0s, ft0))
            else (
                lambda fc1:
                    (fc1 if al_eq(fc1, ft0) else xa_typ_infer_round(names, funs, fc1, st0, msets))
            )(xa_typ_infer_round(names, funs, ft0, st0, msets))
        )
        ftc = (ft2 if al_truthy(notc) else xa_xif_merge_extft(ftc0, st0))
        stg0 = (
            (
                lambda s1:
                    (xa_sb_put(" ?strict_tc", True, s1) if al_truthy(strict_p) else s1)
            )(xa_sb_put(" ?xfglobs", xa_cmod_xcmglobs(mod), st0))
            if al_truthy(run_gtyp)
            else st0
        )
        if (al_truthy(hasexp) and (notc is None)):
            if al_truthy(xa_typ_chk_defuns_par(chk_names, funs, ftc, st0, msets, xa_cmod_sandbox_p(mod))):
                if al_truthy(run_gtyp):
                    return xa_gtyp_check_mod_lim_sub(names, chk_names, funs, None, ftc, stg0, msets, xa_gtyp_work_lim(mod))
                else:
                    return True
            else:
                return None
        elif al_truthy(run_gtyp):
            return xa_gtyp_check_mod_lim_sub(names, chk_names, funs, None, ftc, stg0, msets, xa_gtyp_work_lim(mod))
        else:
            return True

# Core gradual/generic type inference and checking pass with optional type-check and `$f64` ABI gates,
# enforcing `--strict-types`, syncing fixparams, stripping let/bind/lambda annotations, and honoring `--no-typecheck`.
def xa_infer_types_mod_opts(mod, do_chk, do_f64abi):
    return head(xa_infer_types_mod_core(mod, do_chk, do_f64abi, None))

# Runs the generic checker now, or with `defer` returns it as a deferred `(gtyp names funs tops ft2 st0 msets wlim)`
# check: the checker only validates (it returns `t` or raises), so its verdict never changes the typed module. The
# check keeps the pre-strip `funs`/`tops`, so `xa-strip-let-ann-mod` never changes what it sees. A sandbox work budget
# (`wlim`) always checks inline.
def xa_typ_gtyp_run_or_defer(defer, names, funs, tops, ft2, st0, msets, wlim):
    if (al_truthy(defer) and (wlim is None)):
        return cons(True, [sym("gtyp"), names, funs, tops, ft2, st0, msets, wlim])
    else:
        return cons(xa_gtyp_check_mod_lim(names, funs, tops, ft2, st0, msets, wlim), None)

# `xa-infer-types-mod-opts` returning `(module . deferred-check)`: with `defer`, the generic checker is handed back as
# a `(gtyp ...)` check (see `xa-typ-gtyp-run-or-defer`) for the caller to run, else the check slot is `nil`. A deferred
# check has not run when the annotation strip raises, so a deferring caller must fall back to the canonical order.
def xa_infer_types_mod_core(mod, do_chk, do_f64abi, defer):
    _cf = xa_check_strict_notc_conflict(mod)
    strict_p = xa_cmod_strict_types_p(mod)
    tt0 = xa_cmod_typtbl(mod)
    hasexp = (strict_p if al_truthy(strict_p) else al_bool((not al_truthy(xa_typ_table_empty_p(tt0)))))
    st0pre = (None if (tt0 is None) else head(tail(tt0)))
    untyped_ho = (
        (
            (
                (
                    al_bool((xa_cmod_sandbox_p(mod) is None)) and
                    al_bool((xa_sb_has_p(" ?o2_transformed", st0pre) is None))
                )
                if al_truthy(xa_sb_has_p(" ?has_ho_strong", st0pre))
                else None
            )
            if (not (st0pre is None))
            else None
        )
        if (hasexp is None)
        else None
    )
    fixp0 = xa_cmod_xcmfixparams(mod)
    if ((hasexp is None) and
        (untyped_ho is None) and
        (xa_cmod_o2_p(mod) is None) and
        (xa_nte_needed_p(st0pre) is None)):
        if (fixp0 is None):
            return cons(mod, None)
        else:
            names = xa_cmod_xcmfunord(mod)
            funs = xa_cmod_xcmfuns(mod)
            synced = xa_typ_sync_fix_loop(names, funs, None, fixp0)
            v = tail(tail(tail(mod)))
            mod1 = xa_cmod_with_v(mod, map_put(v, 17, tail(synced)))
            return cons(xa_cmod_set_typtbl(mod1, [head(synced), None]), None)
    else:
        ft0 = (None if (tt0 is None) else head(tt0))
        st0 = (None if (tt0 is None) else head(tail(tt0)))
        names = xa_cmod_xcmfunord(mod)
        funs = xa_cmod_xcmfuns(mod)
        synced = xa_typ_sync_fix_loop(names, funs, ft0, fixp0)
        ft0s = head(synced)
        notc = al_bool((not (xa_nth_safe(6, xa_cmod_cflags(mod)) is None)))
        _sck = (
            xa_strict_check_mod(mod)
            if (al_truthy(do_chk) and
                al_truthy(strict_p) and
                (notc is None) and
                ((st0 is None) or (xa_sb_has_p(" ?o2_transformed", st0) is None)))
            else True
        )
        run_gtyp = (
            (
                (
                    untyped_ho
                    if al_truthy(untyped_ho)
                    else (
                        (
                            (al_bool((st0 is None)) or al_bool((xa_sb_has_p(" ?o2_transformed", st0) is None)))
                            if al_truthy((
                                strict_p
                                if al_truthy(strict_p)
                                else al_or(
                                    xa_sb_has_p(" ?has_gen", st0),
                                    lambda: al_or(
                                        xa_sb_has_p(" ?has_ho", st0),
                                        lambda: al_or(
                                            xa_sb_has_p(" ?has_ho_strong", st0),
                                            lambda: (
                                                al_bool((xa_sb_has_p(" ?nt_erased", st0) is None))
                                                if al_truthy(xa_nte_needed_p(st0))
                                                else None
                                            )
                                        )
                                    )
                                )
                            ))
                            else None
                        )
                        if al_truthy(hasexp)
                        else None
                    )
                )
                if (notc is None)
                else None
            )
            if al_truthy(do_chk)
            else None
        )
        ut0 = xa_cmod_utbl(mod)
        msets = ({} if al_truthy(notc) else ((
            lambda sfns:
                ({} if (sfns is None) else xa_typ_build_msets(sfns, funs, {}))
        )(xa_sb_get_val(" ?setq_fns", ut0)) if ((not (ut0 is None)) and al_truthy(xa_sb_has_p(" ?saw_setq_scan", ut0))) else xa_typ_build_msets(names, funs, {})))
        ft1 = (ft0s if al_truthy(notc) else xa_typ_infer_round(names, funs, ft0s, st0, msets))
        ft2 = (
            ft1
            if (al_truthy(notc) or al_eq(ft1, ft0s))
            else xa_typ_infer_round(names, funs, ft1, st0, msets)
        )
        ftc0 = (
            ft2
            if (al_truthy(notc) or (do_chk is None) or al_eq(ft0s, ft0))
            else (
                lambda fc1:
                    (fc1 if al_eq(fc1, ft0) else xa_typ_infer_round(names, funs, fc1, st0, msets))
            )(xa_typ_infer_round(names, funs, ft0, st0, msets))
        )
        ftc = (ft2 if (al_truthy(notc) or (do_chk is None)) else xa_xif_merge_extft(ftc0, st0))
        stg0 = (
            (
                lambda s1:
                    (xa_sb_put(" ?strict_tc", True, s1) if al_truthy(strict_p) else s1)
            )(xa_sb_put(" ?xfglobs", xa_cmod_xcmglobs(mod), st0))
            if al_truthy(run_gtyp)
            else st0
        )
        okc = ((
            (
                lambda tops:
                    (
                        lambda oktop:
                            (
                                xa_typ_gtyp_run_or_defer(defer, names, funs, tops, ftc, stg0, msets, xa_gtyp_work_lim(mod))
                                if (al_truthy(oktop) and al_truthy(run_gtyp))
                                else cons(oktop, None)
                            )
                    )((
                            True
                            if (tops is None)
                            else (
                                lambda tmset:
                                    xa_typ_chk_loop(xa_typ_chk_push_all0(tops, None, None), ["<top>", ftc, st0, tmset, None, funs])
                            )(xa_typ_scan_mset_loop(tops, None))
                        ))
            )(xa_cmod_xcmtops(mod))
            if al_truthy(xa_typ_chk_defuns_par(names, funs, ftc, st0, msets, xa_cmod_sandbox_p(mod)))
            else cons(None, None)
        ) if (al_truthy(do_chk) and al_truthy(hasexp) and (notc is None)) else (xa_typ_gtyp_run_or_defer(defer, names, funs, xa_cmod_xcmtops(mod), ftc, stg0, msets, xa_gtyp_work_lim(mod)) if al_truthy(run_gtyp) else cons(True, None)))
        if al_truthy(head(okc)):
            v = tail(tail(tail(mod)))
            mod1 = xa_cmod_with_v(mod, map_put(v, 17, tail(synced)))
            mod2 = (
                xa_nte_finish(xa_nte_cmod_with(mod1, ft2, st0))
                if (al_truthy(xa_nte_needed_p(st0)) and (xa_sb_has_p(" ?nt_erased", st0) is None))
                else xa_cmod_set_typtbl(mod1, [ft2, st0])
            )
            mod3 = xa_strip_let_ann_mod(mod2)
            return cons(
                xa_nte_assert_done((xa_o2_attach_f64abi(mod3) if (al_truthy(do_f64abi) and (notc is None)) else mod3)),
                tail(okc)
            )
        else:
            return cons(mod, None)

# Top-level gradual/generic type inference and checking pass syncing fixparams, running 2 infer rounds,
# checking, and attaching `$f64` ABI.
def xa_infer_types_mod(mod):
    return xa_infer_types_mod_opts(mod, True, True)

# Extern (sibling-module) function types recorded by the linker interface live
# under " ?extft" in the struct table. They only feed the static type check (so
# cross-module calls are checked like whole-program builds); they never enter
# the fn-type table that drives code generation / calling conventions.
# Merges sibling-module `" ?extft"` function signatures into a temporary checker `ft` map without
# overwriting local defs.
def xa_xif_merge_extft_loop(es, ft):
    if (es is None):
        return ft
    else:
        e = head(es)
        return xa_xif_merge_extft_loop(tail(es), (xa_sb_put(head(e), tail(e), ft) if (xa_sb_get(head(e), ft) is None) else ft))

# Augments the static checker's `ft` map with cross-module extern signatures from `" ?extft"` while keeping
# codegen `ftypes` clean.
def xa_xif_merge_extft(ft, st):
    h = xa_sb_get(" ?extft", st)
    if (h is None):
        return ft
    else:
        return xa_xif_merge_extft_loop(tail(h), ft)

# Runs postorder return inference and bottom-flag discovery across `names`, then body-checks `chk-names` (subset or all).
def xa_gtyp_check_mod_lim_sub(names, chk_names, funs, tops, ft2, st0, msets, wlim):
    has_gen = xa_sb_has_p(" ?has_gen", st0)
    st1 = ({} if (st0 is None) else st0)
    keys = map_keys(st1)
    ix = xa_gtyp_index_all(keys, st1, {}, {}, {}, None, None)
    gidx0 = nth(0, ix)
    tpidx0 = nth(1, ix)
    efidx0 = nth(2, ix)
    has_ustd = nth(3, ix)
    has_sd = nth(4, ix)
    gidx = (gidx0 if (al_truthy(has_gen) and (al_len(gidx0) > 0)) else None)
    tpidx = (tpidx0 if (al_truthy(has_gen) and (al_len(tpidx0) > 0)) else None)
    efidx = (efidx0 if (al_truthy(has_gen) and (al_len(efidx0) > 0)) else None)
    alltp = (None if (gidx is None) else xa_sb_get_val(" ?all_tparams", st1))
    midx = (
        None
        if (gidx is None)
        else xa_gtyp_build_mono(map_keys(gidx), gidx, tpidx, efidx, alltp, st1, {})
    )
    fnidx = (None if (ft2 is None) else xa_gtyp_build_ft2_norm(map_keys(ft2), ft2, gidx, has_gen, st1, {}))
    st0a = map_put(map_put(map_put(map_put(map_put(map_put(map_put(st1, " ?gfn-index", gidx), " ?gfntp-index", tpidx), " ?gfneff-index", efidx), " ?gfn-mono", midx), " ?ft2-norm", fnidx), " ?has-user-std", has_ustd), " ?has-struct-data", has_sd)
    st0b = xa_gtyp_with_nt_noms(
        keys,
        (
            xa_gtyp_with_fn_noms(
                keys,
                xa_gtyp_with_pid_noms(
                    keys,
                    xa_gtyp_with_claim_noms(keys, xa_gtyp_with_tvar_noms(keys, map_put(st0a, " ?gtyp-msets", msets)))
                )
            )
            if al_truthy(has_gen)
            else st0a
        )
    )
    evtbl = (xa_gtyp_effvar_tbl(keys, st0b) if al_truthy(has_gen) else None)
    st0_2 = (st0b if (evtbl is None) else map_put(st0b, " ?effcov", evtbl))
    eligible = xa_gtyp_infer_names(names, funs, st0_2, has_gen, None)
    c1 = (xa_gtyp_flag_cands(names, funs, st0_2, None, True, None) if al_truthy(has_gen) else None)
    f1 = (
        cons(None, 1)
        if (c1 is None)
        else xa_gtyp_flags_fix(c1, funs, ft2, st0_2, msets, xa_gtyp_flags_seed(c1, None), 0, wlim, 1)
    )
    r3 = (
        f1
        if (eligible is None)
        else xa_gtyp_infer_mod(names, eligible, funs, ft2, st0_2, has_gen, msets, wlim, f1)
    )
    gr3 = head(r3)
    w3 = xa_gtyp_chk_defuns(chk_names, funs, ft2, st0_2, has_gen, msets, gr3, wlim, tail(r3))
    if (tops is None):
        return True
    else:
        tmset = xa_typ_scan_mset_loop(tops, None)
        tstate = xa_gtyp_make_state("<top>", funs, ft2, st0_2, tmset, gr3, None, None, wlim)
        tdyn = xa_gtyp_chk_loop(xa_gtyp_chk_push_seq(tops, cons(None, None), None, None), tstate, xa_gtyp_with_fn("<top>", xa_gtyp_init_dyn(st0_2, wlim, w3)))
        _dr = xa_gtyp_eff_tp_drain(tstate, tdyn)
        return True

