# [Alien pure view (python) | 69 fns, 0 structs | 1 effectful]
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
def al_truthy(x): return x is not None and x is not False  # only nil is false (0, "", [] are true)
def al_bool(x): return True if x else None  # Alien predicates return True or None (nil)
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

# True when stypes `st` declares at least one newtype, so the module needs erasure.
def xa_nte_needed_p(st):
    return (al_bool((not (st is None))) and al_bool((not (xa_sb_get_val(" ?nt", st) is None))))

# Erased base code of newtype `n`, following its resolved raw base (`any` when unknown).
def xa_nte_name_code(n, st):
    rep = xa_nt_rep(n, st)
    if (rep is None):
        return 0
    else:
        return xa_nte_code(xa_norm_type_in(head(rep), st, True, None, True), st)

# Nullable form of an erased code, mirroring `xa-norm-opt-type-in`.
def xa_nte_opt(c):
    if (al_equal(c, 0) or al_equal(c, "bool") or al_equal(c, "list")):
        return c
    elif al_equal(c, 1):
        return "opt:i64"
    elif (stringp(c) and al_truthy(xa_typ_is_opt_p(c))):
        return c
    elif stringp(c):
        return ("opt:" + c)
    else:
        return c

# Erases one code: nominal strings, their nullable strings and every member of compound descriptors.
def xa_nte_code(c, st):
    if al_truthy(xa_nt_code_p(c)):
        return xa_nte_name_code(xa_nt_code_name(c), st)
    elif (stringp(c) and (al_len(c) > 7) and al_truthy(string_eq_at(c, 0, "opt:nt:"))):
        return xa_nte_opt(head(xa_nte_codes([al_sub(c, 4, al_len(c))], st, None)))
    elif (pairp(c) and (al_eq(head(c), sym("or")) or al_eq(head(c), sym("or-inf")))):
        return xa_nte_union(head(c), xa_nte_codes(tail(c), st, None))
    elif (pairp(c) and al_eq(head(c), sym("opt"))):
        return cons(sym("opt"), head(xa_nte_codes([tail(c)], st, None)))
    elif pairp(c):
        return xa_nte_codes(c, st, None)
    else:
        return c

# Erases each code of a list, keeping an improper tail.
def xa_nte_codes(xs, st, acc):
    if (xs is None):
        return reverse(acc)
    elif (pairp(xs) is None):
        return xa_rev_prepend(acc, xa_nte_code(xs, st))
    else:
        return xa_nte_codes(tail(xs), st, cons(xa_nte_code(head(xs), st), acc))

# Re-normalizes an erased union: duplicates merge, an `any` member widens to `any`, one member stands alone.
def xa_nte_union(hd, ms):
    u = xa_nte_dedupe(ms, None)
    if (not (member(0, u) is None)):
        return 0
    elif (u is None):
        return 0
    elif (tail(u) is None):
        return head(u)
    else:
        return cons(hd, u)

# Members of `ms` without duplicates, in first-occurrence order.
def xa_nte_dedupe(ms, acc):
    if (ms is None):
        return reverse(acc)
    elif al_truthy(member(head(ms), acc)):
        return xa_nte_dedupe(tail(ms), acc)
    else:
        return xa_nte_dedupe(tail(ms), cons(head(ms), acc))

# Erases the codes of every function-type entry `(params . ret)` of a table.
def xa_nte_ftab(ft, st):
    if (ft is None):
        return ft
    else:
        return xa_nte_ftab_loop(map_keys(ft), ft, st)

# Loop of `xa-nte-ftab` over the table's keys.
def xa_nte_ftab_loop(ks, ft, st):
    if (ks is None):
        return ft
    else:
        e = ft.get(head(ks))
        return xa_nte_ftab_loop(tail(ks), (map_put(ft, head(ks), xa_nte_code(e, st)) if pairp(e) else ft), st)

# Erases the struct and ADT field codes of stypes (`struct:<n>`, `data:<n>`) and marks the module erased.
def xa_nte_st0(st):
    return xa_sb_put(" ?nt_erased", True, xa_nte_st0_loop(map_keys(st), st, st))

# Loop of `xa-nte-st0`; codes are read through the unerased table `st0`.
def xa_nte_st0_loop(ks, st, st0):
    if (ks is None):
        return st
    else:
        k = head(ks)
        return xa_nte_st0_loop(tail(ks), (
            map_put(st, k, xa_nte_code(st.get(k), st0))
            if (stringp(k) and
                (al_truthy(string_eq_at(k, 0, "struct:")) or al_truthy(string_eq_at(k, 0, "data:"))))
            else st
        ), st0)

# Newtype names recorded in stypes.
def xa_nte_names(st):
    ns = xa_sb_get_val(" ?nt_names", st)
    if pairp(ns):
        return ns
    else:
        return None

# Adds the four helpers of newtype `n` to helper map `hm` as `name -> (kind n code raw)`.
def xa_nte_add_helpers(n, st, hm):
    m = xa_sb_get_val((" ?ntmeta:" + n), st)
    rep = xa_nt_rep(n, st)
    fld = nth(4, m)
    code = xa_nte_name_code(n, st)
    raw = head(rep)
    mp = xa_split_mod_prefix(n)
    h1 = map_put(hm, (head(mp) + ("make-" + tail(mp))), [sym("mk"), n, code, raw])
    h2 = map_put(h1, (n + ("-" + fld)), [sym("acc"), n, code, raw])
    h3 = map_put(h2, (n + ("-with-" + fld)), [sym("with"), n, code, raw])
    if al_truthy(nth(2, rep)):
        return h3
    else:
        return map_put(h3, (n + "-p"), [sym("pred"), n, code, raw])

# Helper map of every newtype in stypes.
def xa_nte_helpers(ns, st, hm):
    if (ns is None):
        return hm
    else:
        return xa_nte_helpers(tail(ns), st, xa_nte_add_helpers(head(ns), st, hm))

# Adds the names a binding list or parameter list binds.
def xa_nte_bind_names(bs, acc):
    if (bs is None):
        return acc
    elif (symbolp(bs) and (not (bs is None))):
        return map_put(acc, string_downcase(str(bs)), True)
    elif (pairp(bs) is None):
        return acc
    elif (symbolp(head(bs)) and (not (head(bs) is None))):
        return xa_nte_bind_names(tail(bs), map_put(acc, string_downcase(str(head(bs))), True))
    elif (pairp(head(bs)) and symbolp(head(head(bs))) and (not (head(head(bs)) is None))):
        return xa_nte_bind_names(tail(bs), map_put(acc, string_downcase(str(head(head(bs)))), True))
    else:
        return xa_nte_bind_names(tail(bs), acc)

# True when expression `e` (already erased) statically has base kind `code` in context `cx`
# (`(hm ft st pcodes lenv notc)`): literals, typed parameters, guard forms, known builtin and user results.
def xa_nte_known_p(e, code, cx):
    return (al_equal(code, 0) or al_equal(xa_nte_kind_of(e, cx), code))

# Statically known base kind of an erased expression, or nil: fixnum, f64 and string literals (a BigInt literal
# is not a fixnum), variables of the kind environment, guard forms, and known builtin and user results.
def xa_nte_kind_of(e, cx):
    if f64p(e):
        return "f64"
    elif numberp(e):
        if al_truthy(xa_fixnum_fits(e)):
            return 1
        else:
            return None
    elif stringp(e):
        return "str"
    elif (symbolp(e) and (not (e is None))):
        return xa_sb_get_val(string_downcase(str(e)), nth(4, cx))
    elif (pairp(e) is None):
        return None
    elif (symbolp(head(e)) is None):
        return None
    elif (al_equal(str(head(e)), "quote") and
        pairp(tail(e)) and
        (numberp(nth(1, e)) or f64p(nth(1, e)) or stringp(nth(1, e)))):
        return xa_nte_kind_of(nth(1, e), cx)
    elif al_equal(str(head(e)), "quote"):
        return None
    else:
        return xa_nte_call_kind(string_downcase(str(head(e))), e, cx)

# Call arm of `xa-nte-kind-of`: a guard identity, a user function or builtin result code.
def xa_nte_call_kind(hn, e, cx):
    fe = xa_sb_get_val(hn, nth(1, cx))
    if al_equal(hn, "__xa_ntguard"):
        return nth(1, e)
    elif al_truthy(xa_sb_has_p(hn, nth(6, cx))):
        return None
    elif pairp(fe):
        if al_equal(tail(fe), 0):
            return None
        else:
            return tail(fe)
    elif (not (xa_sb_get_val(hn, nth(0, cx)) is None)):
        return None
    else:
        bt = xa_typ_builtin_ret(xa_bi_name(hn), xa_list_len(tail(e)))
        if (al_equal(bt, 0) or pairp(bt)):
            return None
        else:
            return bt

# Guard identity for an erased helper operand: the operand itself when its kind is known, else a let-bound
# representation test raising the AIR entry-guard error.
def xa_nte_guard_expr(e, code, raw, cx):
    if al_truthy(xa_nte_known_p(e, code, cx)):
        return e
    else:
        g = string_to_symbol("__xa_ntg")
        return [
            sym("__xa_ntguard"),
            code,
            [
                sym("let"),
                [[g, e]],
                [sym("if"), xa_nt_rep_test(g, raw, nth(2, cx)), g, [sym("__xa_b_error"), "Runtime type error\n"]]
            ]
        ]

# Rewrites one helper call (exact arity) into its guard identity, or nil to keep the call.
def xa_nte_call(h, args, cx):
    kind = nth(0, h)
    code = nth(2, h)
    raw = nth(3, h)
    n = xa_list_len(args)
    if (al_eq(kind, sym("mk")) and al_equal(n, 1)):
        return xa_nte_guard_expr(head(args), code, raw, cx)
    elif (al_eq(kind, sym("acc")) and al_equal(n, 1)):
        return xa_nte_guard_expr(head(args), code, raw, cx)
    elif (al_eq(kind, sym("with")) and al_equal(n, 2)):
        u = xa_nte_guard_expr(head(args), code, raw, cx)
        v = xa_nte_guard_expr(nth(1, args), code, raw, cx)
        if (symbolp(u) or numberp(u) or stringp(u)):
            return v
        else:
            return [sym("let"), [[string_to_symbol("__xa_ntu0"), u]], v]
    elif (al_eq(kind, sym("pred")) and al_equal(n, 1)):
        a = head(args)
        if (symbolp(a) and (not (a is None))):
            return xa_nt_rep_test(a, raw, nth(2, cx))
        else:
            return [
                sym("let"),
                [[string_to_symbol("__xa_ntg"), a]],
                xa_nt_rep_test(string_to_symbol("__xa_ntg"), raw, nth(2, cx))
            ]
    else:
        return None

# Erases one expression: casts vanish, unshadowed helper calls become guard identities, quoted data, vector literals,
# and `case` datum keys are kept verbatim, and `cond` clauses are erased element by element.
def xa_nte_expr(e, cx):
    if (pairp(e) is None):
        return e
    elif (symbolp(head(e)) is None):
        return xa_nte_list(e, cx, None)
    elif (head(e) is None):
        return xa_nte_list(e, cx, None)
    else:
        hn = string_downcase(str(head(e)))
        if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
            return e
        elif (al_truthy(xa_nt_cast_head_p(hn)) and pairp(tail(e)) and pairp(tail(tail(e)))):
            return xa_nte_expr(nth(2, e), cx)
        elif (al_equal(hn, "case") and pairp(tail(e))):
            return cons(
                head(e),
                cons(head(xa_nte_list([nth(1, e)], cx, None)), xa_nte_case_cls(tail(tail(e)), cx, None))
            )
        elif al_equal(hn, "cond"):
            return cons(head(e), xa_nte_cond_cls(tail(e), cx, None))
        elif (al_equal(hn, "let") and pairp(tail(e)) and al_truthy(xa_asm_proper_list_p(nth(1, e)))):
            return xa_nte_let(e, cx)
        elif (al_equal(hn, "let*") and pairp(tail(e)) and al_truthy(xa_asm_proper_list_p(nth(1, e)))):
            r = xa_nte_letstar_binds(nth(1, e), cx, None)
            return cons(head(e), cons(head(r), xa_nte_list(tail(tail(e)), tail(r), None)))
        elif (al_truthy(xa_str_in(hn, "lambda", "fn-lambda")) and pairp(tail(e))):
            return cons(head(e), cons(nth(1, e), xa_nte_list(tail(tail(e)), xa_nte_cx_forget(cx, nth(1, e)), None)))
        elif (al_truthy(xa_str_in(hn, "mv-let", "bind", "multiple-value-bind")) and
            pairp(tail(e)) and
            pairp(tail(tail(e)))):
            return cons(
                head(e),
                cons(
                    nth(1, e),
                    cons(
                        head(xa_nte_list([nth(2, e)], cx, None)),
                        xa_nte_list(tail(tail(tail(e))), xa_nte_cx_forget(cx, nth(1, e)), None)
                    )
                )
            )
        else:
            h = xa_sb_get_val(hn, nth(0, cx))
            args = xa_nte_list(tail(e), cx, None)
            r = (xa_nte_call(h, args, cx) if (pairp(h) and (xa_sb_has_p(hn, nth(6, cx)) is None)) else None)
            if (r is None):
                return cons(head(e), args)
            else:
                return r

# Erases `case` clause bodies while keeping each clause's datum key head verbatim.
def xa_nte_case_cls(cls, cx, acc):
    if (cls is None):
        return reverse(acc)
    elif (pairp(cls) is None):
        return xa_rev_prepend(acc, cls)
    elif (pairp(head(cls)) and al_truthy(xa_asm_proper_list_p(head(cls)))):
        return xa_nte_case_cls(tail(cls), cx, cons(cons(head(head(cls)), xa_nte_list(tail(head(cls)), cx, None)), acc))
    else:
        return xa_nte_case_cls(tail(cls), cx, cons(head(cls), acc))

# Erases each test and body expression of `cond` clauses without treating the clause pair as a call.
def xa_nte_cond_cls(cls, cx, acc):
    if (cls is None):
        return reverse(acc)
    elif (pairp(cls) is None):
        return xa_rev_prepend(acc, cls)
    elif (pairp(head(cls)) and al_truthy(xa_asm_proper_list_p(head(cls)))):
        return xa_nte_cond_cls(tail(cls), cx, cons(xa_nte_list(head(cls), cx, None), acc))
    else:
        return xa_nte_cond_cls(tail(cls), cx, cons(head(cls), acc))

# Context `cx` with the names a binder list binds removed from the kind environment and added to lexical shadows.
def xa_nte_cx_forget(cx, bs):
    env = xa_nte_forget_env(map_keys(xa_nte_bind_names(bs, {})), nth(4, cx))
    shad = xa_nte_bind_names(bs, nth(6, cx))
    return [nth(0, cx), nth(1, cx), nth(2, cx), nth(3, cx), env, nth(5, cx), shad]

# Removes every name of `ns` from kind environment `env`.
def xa_nte_forget_env(ns, env):
    if ((ns is None) or (env is None)):
        return env
    else:
        return xa_nte_forget_env(tail(ns), map_del(env, head(ns)))

# Erases `let*` bindings in order, each initializer seeing the kinds and shadows of earlier binders; returns
# `(bindings . cx)` with the body context.
def xa_nte_letstar_binds(bs, cx, acc):
    if (pairp(bs) is None):
        return cons(xa_rev_prepend(acc, bs), cx)
    elif (pairp(head(bs)) and al_truthy(xa_asm_proper_list_p(head(bs)))):
        b = cons(head(head(bs)), xa_nte_list(tail(head(bs)), cx, None))
        nenv = xa_nte_let_env([b], nth(4, cx), cx)
        nshad = xa_nte_bind_names([b], nth(6, cx))
        return xa_nte_letstar_binds(tail(bs), xa_nte_cx_env_shad(cx, nenv, nshad), cons(b, acc))
    else:
        return xa_nte_letstar_binds(tail(bs), cx, cons(head(bs), acc))

# Context `cx` with updated kind environment `env` and lexical shadow set `shad`.
def xa_nte_cx_env_shad(cx, env, shad):
    return [nth(0, cx), nth(1, cx), nth(2, cx), nth(3, cx), env, nth(5, cx), shad]

# Erases a `let`, recording each binder's known base kind and lexical shadow for the body.
def xa_nte_let(e, cx):
    bs = xa_nte_let_binds(nth(1, e), cx, None)
    lenv = xa_nte_let_env(bs, nth(4, cx), cx)
    shad = xa_nte_bind_names(bs, nth(6, cx))
    cx2 = [nth(0, cx), nth(1, cx), nth(2, cx), nth(3, cx), lenv, nth(5, cx), shad]
    return cons(head(e), cons(bs, xa_nte_list(tail(tail(e)), cx2, None)))

# Erased binding list of a `let`.
def xa_nte_let_binds(bs, cx, acc):
    if (bs is None):
        return reverse(acc)
    elif (pairp(head(bs)) and al_truthy(xa_asm_proper_list_p(head(bs)))):
        return xa_nte_let_binds(tail(bs), cx, cons(cons(head(head(bs)), xa_nte_list(tail(head(bs)), cx, None)), acc))
    else:
        return xa_nte_let_binds(tail(bs), cx, cons(head(bs), acc))

# Kind environment after a `let`: rebound names are forgotten, then two-element bindings whose erased initializer
# has a statically known base kind (literal, guard, typed result) are recorded.
def xa_nte_let_env(bs, env, cx):
    if (bs is None):
        return env
    elif (pairp(head(bs)) and symbolp(head(head(bs))) and (not (head(head(bs)) is None))):
        nm = string_downcase(str(head(head(bs))))
        init = (nth(1, head(bs)) if (pairp(tail(head(bs))) and (tail(tail(head(bs))) is None)) else None)
        k0 = (
            xa_nte_kind_of(init, cx)
            if (pairp(tail(head(bs))) and (tail(tail(head(bs))) is None))
            else None
        )
        k = (None if al_equal(k0, 0) else k0)
        return xa_nte_let_env(tail(bs), (
            (env if (env is None) else map_del(env, nm))
            if (k is None)
            else map_put(({} if (env is None) else env), nm, k)
        ), cx)
    else:
        return xa_nte_let_env(tail(bs), env, cx)

# Erases each element of a list, keeping an improper tail.
def xa_nte_list(xs, cx, acc):
    if (xs is None):
        return reverse(acc)
    elif (pairp(xs) is None):
        return xa_rev_prepend(acc, xs)
    else:
        return xa_nte_list(tail(xs), cx, cons(xa_nte_expr(head(xs), cx), acc))

# Parameter kind environment `name -> erased code` of one function from its parameter list and erased codes.
def xa_nte_param_env(ps, codes, acc):
    if ((pairp(ps) is None) or (pairp(codes) is None)):
        return acc
    else:
        p = head(ps)
        nm = (string_downcase(str(p)) if (symbolp(p) and (not (p is None))) else (string_downcase(str(head(p))) if (pairp(p) and symbolp(head(p)) and (not (head(p) is None))) else None))
        return xa_nte_param_env(tail(ps), tail(codes), (acc if ((nm is None) or al_equal(head(codes), 0)) else map_put(acc, nm, head(codes))))

# Erases the bodies of every function in `names` (the record's slot 3 holds its body forms).
def xa_nte_funs(names, funs, hm, ft, st, notc):
    if (names is None):
        return funs
    else:
        frec = xa_sb_get_val(head(names), funs)
        if ((pairp(frec) is None) or (pairp(tail(tail(tail(frec)))) is None)):
            return xa_nte_funs(tail(names), funs, hm, ft, st, notc)
        else:
            fe = xa_sb_get_val(head(names), ft)
            penv = xa_nte_param_env(nth(2, frec), (head(fe) if pairp(fe) else None), {})
            shad = xa_nte_bind_names(nth(2, frec), {})
            cx = [hm, ft, st, None, penv, notc, shad]
            nbody = xa_nte_list(nth(3, frec), cx, None)
            nrec = cons(
                nth(0, frec),
                cons(nth(1, frec), cons(nth(2, frec), cons(nbody, tail(tail(tail(tail(frec)))))))
            )
            return xa_nte_funs(tail(names), map_put(funs, head(names), nrec), hm, ft, st, notc)

# Replaces the `__xa_ntguard` markers the rewriting left with their plain guard expressions.
def xa_nte_unmark(e):
    if (pairp(e) is None):
        return e
    elif (symbolp(head(e)) and al_equal(str(head(e)), "quote")):
        return e
    elif (symbolp(head(e)) and al_equal(str(head(e)), "__xa_ntguard")):
        return xa_nte_unmark(nth(2, e))
    else:
        return xa_nte_unmark_list(e, None)

# List loop of `xa-nte-unmark`.
def xa_nte_unmark_list(xs, acc):
    if (xs is None):
        return reverse(acc)
    elif (pairp(xs) is None):
        return xa_rev_prepend(acc, xs)
    else:
        return xa_nte_unmark_list(tail(xs), cons(xa_nte_unmark(head(xs)), acc))

# Erases a module whose stypes declare newtypes: tables, fixed-parameter codes, function bodies and top-level
# forms; sets ` ?nt_erased`. `ft` and `st` are the tables to erase and store.
def xa_nte_cmod_with(mod, ft, st):
    hm = xa_nte_helpers(xa_nte_names(st), st, {})
    notc = al_bool((not (xa_nth_safe(6, xa_cmod_cflags(mod)) is None)))
    keep = (True if al_truthy(xa_cmod_contracts_p(mod)) else None)
    hm2 = (xa_nte_drop_refined(hm, st) if al_truthy(keep) else hm)
    ft1 = xa_nte_ftab(ft, st)
    funs = xa_nte_funs(xa_cmod_xcmfunord(mod), xa_cmod_xcmfuns(mod), hm2, ft1, st, notc)
    tops = xa_cmod_xcmtops(mod)
    ntops = (tops if (tops is None) else xa_nte_list(tops, [hm2, ft1, st, None, {}, notc, {}], None))
    pfx = xa_cmod_xcmobjpfx(mod)
    ord = (
        xa_cmod_xcmfunord(mod)
        if (stringp(pfx) and (al_len(pfx) > 0))
        else xa_nte_live_ord(xa_cmod_xcmfunord(mod), funs, hm2, ntops, xa_cmod_xcmexports(mod))
    )
    v = tail(tail(tail(mod)))
    fix = xa_cmod_xcmfixparams(mod)
    mod1 = xa_cmod_with_v(
        mod,
        map_put(map_put(map_put(map_put(v, 0, funs), 1, ord), 4, ntops), 17, (fix if (fix is None) else xa_nte_code(fix, st)))
    )
    return xa_cmod_set_typtbl(mod1, [ft1, xa_nte_st0(st)])

# Adds every symbol name occurring in the forms of proper list `cur` (quoted data skipped) to set `acc`, keeping
# the pending list tails on `stk` so a nested list costs one cons instead of one per element.
def xa_nte_syms(cur, stk, acc):
    if (not pairp(cur)):
        if (stk is None):
            return acc
        else:
            return xa_nte_syms(head(stk), tail(stk), acc)
    else:
        e = head(cur)
        if (symbolp(e) and (not (e is None))):
            return xa_nte_syms(tail(cur), stk, map_put(acc, string_downcase(str(e)), True))
        elif (pairp(e) is None):
            return xa_nte_syms(tail(cur), stk, acc)
        elif (symbolp(head(e)) and al_equal(str(head(e)), "quote")):
            return xa_nte_syms(tail(cur), stk, acc)
        elif al_truthy(xa_asm_proper_list_p(e)):
            return xa_nte_syms(e, (stk if (tail(cur) is None) else cons(tail(cur), stk)), acc)
        else:
            return xa_nte_syms(tail(cur), stk, acc)

# Symbols referenced by the bodies of the non-helper functions of `names`.
def xa_nte_ref_syms(names, funs, hm, acc):
    if (names is None):
        return acc
    else:
        frec = xa_sb_get_val(head(names), funs)
        return xa_nte_ref_syms(tail(names), funs, hm, (
            acc
            if (al_truthy(xa_sb_has_p(head(names), hm)) or (pairp(frec) is None))
            else xa_nte_syms([nth(3, frec)], None, acc)
        ))

# Function order without the erased helpers nothing references any more (exported helpers stay), so an erased
# program carries no dead wrapper functions.
def xa_nte_live_ord(names, funs, hm, tops, exps):
    refs = xa_nte_ref_syms(names, funs, hm, xa_nte_syms([tops], None, {}))
    return xa_nte_live_ord_loop(names, hm, refs, exps, None)

# Filter loop of `xa-nte-live-ord`.
def xa_nte_live_ord_loop(names, hm, refs, exps, acc):
    if (names is None):
        return reverse(acc)
    elif (al_truthy(xa_sb_has_p(head(names), hm)) and
        (xa_sb_has_p(head(names), refs) is None) and
        (member(head(names), exps) is None)):
        return xa_nte_live_ord_loop(tail(names), hm, refs, exps, acc)
    else:
        return xa_nte_live_ord_loop(tail(names), hm, refs, exps, cons(head(names), acc))

# Drops the helpers of refined newtypes from the rewrite map, so under `--check-contracts` they stay calls.
def xa_nte_drop_refined(hm, st):
    return xa_nte_drop_refined_loop(map_keys(hm), hm, st)

# Loop of `xa-nte-drop-refined`.
def xa_nte_drop_refined_loop(ks, hm, st):
    if (ks is None):
        return hm
    else:
        h = hm.get(head(ks))
        m = xa_sb_get_val((" ?ntmeta:" + nth(1, h)), st)
        return xa_nte_drop_refined_loop(tail(ks), (
            map_del(hm, head(ks))
            if (pairp(m) and (not (nth(5, m) is None)) and (not al_eq(nth(0, h), sym("pred"))))
            else hm
        ), st)

# Erases `mod` once (idempotent through ` ?nt_erased`); a module without newtypes is returned unchanged.
def xa_nte_cmod(mod):
    tt = xa_cmod_typtbl(mod)
    st = (None if (tt is None) else head(tail(tt)))
    if ((xa_nte_needed_p(st) is None) or al_truthy(xa_sb_has_p(" ?nt_erased", st))):
        return mod
    else:
        return xa_nte_finish(xa_nte_cmod_with(mod, head(tt), st))

# Removes the internal guard markers from the erased module's function bodies and top-level forms.
def xa_nte_finish(mod):
    funs = xa_nte_finish_funs(xa_cmod_xcmfunord(mod), xa_cmod_xcmfuns(mod))
    tops = xa_cmod_xcmtops(mod)
    v = tail(tail(tail(mod)))
    return xa_cmod_with_v(
        mod,
        map_put(map_put(v, 0, funs), 4, (tops if (tops is None) else xa_nte_unmark_list(tops, None)))
    )

# Loop of `xa-nte-finish` over function records.
def xa_nte_finish_funs(names, funs):
    if (names is None):
        return funs
    else:
        frec = xa_sb_get_val(head(names), funs)
        return xa_nte_finish_funs(tail(names), (
            map_put(funs, head(names), cons(
                nth(0, frec),
                cons(
                    nth(1, frec),
                    cons(nth(2, frec), cons(xa_nte_unmark_list(nth(3, frec), None), tail(tail(tail(tail(frec))))))
                )
            ))
            if (pairp(frec) and pairp(tail(tail(tail(frec)))))
            else funs
        ))

# True when a code tree still holds a nominal code.
def xa_nte_code_left_p(c):
    return xa_nt_code_has_nt_p(c)

# First function-type entry of `ks` that still holds a nominal code, or nil.
def xa_nte_ft_left(ks, ft):
    if (ks is None):
        return None
    elif al_truthy(xa_nte_code_left_p(ft.get(head(ks)))):
        return head(ks)
    else:
        return xa_nte_ft_left(tail(ks), ft)

# True when a form of proper list `cur` still holds a cast (quoted data skipped); pending list tails wait on `stk`,
# so the walk conses once per nested list and converts each head symbol to a string once.
def xa_nte_cast_left_p(cur, stk):
    if (not pairp(cur)):
        if (stk is None):
            return None
        else:
            return xa_nte_cast_left_p(head(stk), tail(stk))
    elif (pairp(head(cur)) is None):
        return xa_nte_cast_left_p(tail(cur), stk)
    else:
        e = head(cur)
        hs = (str(head(e)) if (symbolp(head(e)) and (not (head(e) is None))) else None)
        if al_equal(hs, "quote"):
            return xa_nte_cast_left_p(tail(cur), stk)
        elif (al_truthy(hs) and al_truthy(xa_nt_cast_head_p(hs))):
            return True
        elif al_truthy(xa_asm_proper_list_p(e)):
            return xa_nte_cast_left_p(e, (stk if (tail(cur) is None) else cons(tail(cur), stk)))
        else:
            return xa_nte_cast_left_p(tail(cur), stk)

# First function of `names` whose body still holds a cast, or nil.
def xa_nte_fn_cast_left(names, funs):
    if (names is None):
        return None
    elif al_truthy((
        lambda frec:
            (xa_nte_cast_left_p([nth(3, frec)], None) if pairp(frec) else None)
    )(xa_sb_get_val(head(names), funs))):
        return head(names)
    else:
        return xa_nte_fn_cast_left(tail(names), funs)

# Fails the build when a module with newtypes reaches a representation consumer unerased, or when any nominal
# code or cast survived erasure.
def xa_nte_assert_done(mod):
    tt = xa_cmod_typtbl(mod)
    ft = (None if (tt is None) else head(tt))
    st = (None if (tt is None) else head(tail(tt)))
    if (xa_nte_needed_p(st) is None):
        return mod
    elif (xa_sb_has_p(" ?nt_erased", st) is None):
        raise RuntimeError("Internal error: newtype erasure did not run")
    else:
        fl = (None if (ft is None) else xa_nte_ft_left(map_keys(ft), ft))
        cl = xa_nte_fn_cast_left(xa_cmod_xcmfunord(mod), xa_cmod_xcmfuns(mod))
        if (not (fl is None)):
            raise RuntimeError(("Internal error: newtype code nt:" + (fl + " survived erasure")))
        elif (not (cl is None)):
            raise RuntimeError(("Internal error: newtype code nt:" + (cl + " survived erasure")))
        else:
            return mod

# Shared frontend tail: with no newtype, today's `-O2` precheck, transforms and type pass byte for byte; with one,
# nominal checks and erasure first, then a rebuilt `-O2` table, the `-O2` steps on the erased module and the
# final type pass. Returns `(module . deferred-check)` like `xa-air-prep-cmod-tail`.
# !caps: (!jit !try)
def xa_nte_stage(mod1c, mres0, o2, pre_done, defer_gtyp):
    tt = xa_cmod_typtbl(mod1c)
    st = (None if (tt is None) else head(tail(tt)))
    if (xa_nte_needed_p(st) is None):
        mod1pre = (xa_o2_precheck_mod_with(mod1c, mres0) if al_truthy(o2) else mod1c)
        mod1t0 = (nth(0, xa_o2_transform_mod_mres_opts(mod1pre, mres0, pre_done)) if al_truthy(o2) else mod1pre)
        mod1t = (
            xa_cmod_set_o2(mod1t0, cons(sym("size"), tail(xa_cmod_xcmo2(mod1t0))))
            if al_eq(o2, sym("size"))
            else mod1t0
        )
        return xa_infer_types_mod_core(mod1t, al_bool((not al_truthy(pre_done))), True, defer_gtyp)
    else:
        notc = al_bool((not (xa_nth_safe(6, xa_cmod_cflags(mod1c)) is None)))
        mode = (
            xa_nte_cmod(mod1c)
            if al_truthy(notc)
            else head(xa_infer_types_mod_core(mod1c, al_bool((not al_truthy(pre_done))), None, None))
        )
        _d = xa_nte_assert_done(mode)
        mres1 = (
            xa_o2_mres_build(xa_cmod_xcmfunord(mode), xa_cmod_xcmfuns(mode), None)
            if al_truthy(o2)
            else None
        )
        mod1pre = (xa_o2_precheck_mod_with(mode, mres1) if al_truthy(o2) else mode)
        mod1t0 = (nth(0, xa_o2_transform_mod_mres_opts(mod1pre, mres1, True)) if al_truthy(o2) else mod1pre)
        mod1t = (
            xa_cmod_set_o2(mod1t0, cons(sym("size"), tail(xa_cmod_xcmo2(mod1t0))))
            if al_eq(o2, sym("size"))
            else mod1t0
        )
        tr = xa_infer_types_mod_core(mod1t, None, True, None)
        return cons(xa_nte_assert_done(head(tr)), tail(tr))

# Validates a seven-element `(__xa_newtype_meta name ntparams tparams base field preds)` record.
def xa_nte_valid_meta_p(m):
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
                                                    (
                                                        (xa_nte_clean_p([nth(6, m)]) if al_truthy(xa_asm_proper_list_p(nth(6, m))) else None)
                                                        if al_truthy(xa_nte_lc_name_p(nth(5, m)))
                                                        else None
                                                    )
                                                    if al_truthy(xa_nte_clean_p([nth(4, m)]))
                                                    else None
                                                )
                                                if (not (nth(4, m) is None))
                                                else None
                                            )
                                            if al_truthy((
                                                True
                                                if symbolp(nth(4, m))
                                                else (
                                                    (symbolp(head(nth(4, m))) if al_truthy(xa_asm_proper_list_p(nth(4, m))) else None)
                                                    if pairp(nth(4, m))
                                                    else None
                                                )
                                            ))
                                            else None
                                        )
                                        if al_truthy(xa_nte_lc_names_p(nth(3, m)))
                                        else None
                                    )
                                    if al_equal(xa_list_len(nth(3, m)), nth(2, m))
                                    else None
                                )
                                if al_truthy(xa_asm_proper_list_p(nth(3, m)))
                                else None
                            )
                            if (nth(2, m) >= 0)
                            else None
                        )
                        if numberp(nth(2, m))
                        else None
                    )
                    if al_truthy(xa_nte_lc_name_p(nth(1, m)))
                    else None
                )
                if al_equal(xa_list_len(m), 7)
                else None
            )
            if al_truthy(xa_asm_proper_list_p(m))
            else None
        )
        if pairp(m)
        else None
    )

# True for a non-empty lowercase name string.
def xa_nte_lc_name_p(s):
    return (stringp(s) and (al_bool((al_len(s) > 0)) and al_equal(string_downcase(s), s)))

# True when every element is a non-empty lowercase name string.
def xa_nte_lc_names_p(xs):
    if (xs is None):
        return True
    elif al_truthy(xa_nte_lc_name_p(head(xs))):
        return xa_nte_lc_names_p(tail(xs))
    else:
        return None

# True when a published form tree holds no internal `__xa_` symbol and no non-data atom.
def xa_nte_clean_p(stk):
    if (stk is None):
        return True
    elif pairp(head(stk)):
        return xa_nte_clean_p(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))))
    elif (symbolp(head(stk)) and
        (not (head(stk) is None)) and
        al_truthy(string_eq_at(string_downcase(str(head(stk))), 0, "__xa_"))):
        return None
    elif ((head(stk) is None) or symbolp(head(stk)) or numberp(head(stk)) or stringp(head(stk))):
        return xa_nte_clean_p(tail(stk))
    else:
        return None

# Lowercased newtype names of the records among `metas` (raw meta forms).
def xa_nte_meta_names(metas, acc):
    if (pairp(metas) is None):
        return acc
    elif al_truthy(xa_nt_meta_form_p(head(metas))):
        return xa_nte_meta_names(tail(metas), cons(nth(1, head(metas)), acc))
    else:
        return xa_nte_meta_names(tail(metas), acc)

# Lowercased symbol name with one leading `!` (unique) or `&` (borrow) sigil stripped, matching the linker's
# `xal-t21a-strip-sigil`, so `&Buf` and `!Buf` mention newtype `buf`.
def xa_nte_strip_sigil(s):
    if ((al_len(s) > 1) and (al_equal(al_sub(s, 0, 1), "!") or al_equal(al_sub(s, 0, 1), "&"))):
        return al_sub(s, 1, al_len(s))
    else:
        return s

# True when a form tree mentions one of the newtype names `ns` as a symbol, bare or behind a `!` / `&` sigil (quoted
# data included: signature stubs carry types only).
def xa_nte_mentions_p(stk, ns):
    if (stk is None):
        return None
    elif (symbolp(head(stk)) and
        (not (head(stk) is None)) and
        al_truthy(member(xa_nte_strip_sigil(string_downcase(str(head(stk)))), ns))):
        return True
    elif pairp(head(stk)):
        return xa_nte_mentions_p(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), ns)
    else:
        return xa_nte_mentions_p(tail(stk), ns)

# True when an interface needs the `(__xa_xif_feat "t21")` marker: it publishes a newtype record or a signature
# that mentions a newtype (local or imported).
def xa_nte_iface_t21_p(pub_metas, defs, ns):
    return (
        True
        if (not (xa_nte_meta_names(pub_metas, None) is None))
        else (xa_nte_mentions_p([defs, pub_metas], ns) if (not (ns is None)) else None)
    )

# True when one interface item is a Wave-T21 record: a newtype record, or a signature mentioning a newtype of `ns`.
def xa_nte_item_t21_p(it, ns):
    if al_truthy(xa_xif_item_kind_p(it, "xif-meta")):
        return al_or(
            xa_nt_meta_form_p(nth(1, it)),
            lambda: (
                (xa_nte_mentions_p([tail(nth(1, it))], ns) if pairp(nth(1, it)) else None)
                if (not (ns is None))
                else None
            )
        )
    elif al_truthy(xa_xif_item_kind_p(it, "xif-sig")):
        return (xa_nte_mentions_p([nth(3, it)], ns) if (not (ns is None)) else None)
    else:
        return None

# Newtype names published by the newtype records among interface items.
def xa_nte_item_names(items, acc):
    if (pairp(items) is None):
        return acc
    elif (al_truthy(xa_xif_item_kind_p(head(items), "xif-meta")) and
        al_truthy(xa_nt_meta_form_p(nth(1, head(items))))):
        return xa_nte_item_names(tail(items), cons(nth(1, nth(1, head(items))), acc))
    else:
        return xa_nte_item_names(tail(items), acc)

# Group check over interface items: a Wave-T21 record outside any producer group, or inside a group whose
# `(xif-unit <idx> <t21-p>)` boundary says nil, is rejected. Returns the items with the boundaries dropped.
def xa_nte_chk_groups(items, ns, cur, ok, acc):
    if (pairp(items) is None):
        return reverse(acc)
    elif al_truthy(xa_xif_item_kind_p(head(items), "xif-unit")):
        b = head(items)
        return xa_nte_chk_groups(tail(items), ns, (nth(1, b) if pairp(tail(b)) else "?"), (pairp(tail(b)) and (pairp(tail(tail(b))) and al_bool((not (nth(2, b) is None))))), acc)
    elif ((ok is None) and al_truthy(xa_nte_item_t21_p(head(items), ns))):
        raise RuntimeError(("cross-unit interface of " + ((str(cur) if numberp(cur) else str(cur)) + " uses Wave-T21 records without the t21 marker")))
    else:
        return xa_nte_chk_groups(tail(items), ns, cur, ok, cons(head(items), acc))

# True when interface items carry at least one producer boundary.
def xa_nte_has_units_p(items):
    if (pairp(items) is None):
        return None
    elif al_truthy(xa_xif_item_kind_p(head(items), "xif-unit")):
        return True
    else:
        return xa_nte_has_units_p(tail(items))

# Validates and flattens linker-provided interface items: without boundaries a list must hold no Wave-T21 record
# unless it carries the t21 marker of a direct (single-producer) import; with boundaries every group is checked.
def xa_nte_items(items):
    ns = xa_nte_item_names(items, None)
    if al_truthy(xa_nte_has_units_p(items)):
        return xa_nte_chk_groups(items, ns, "?", None, None)
    elif (ns is None):
        return items
    elif al_truthy(xa_nte_has_t21_marker_p(items)):
        return items
    else:
        return xa_nte_chk_groups(items, ns, "?", None, None)

# True when interface items include the `(__xa_xif_feat "t21")` marker.
def xa_nte_has_t21_marker_p(items):
    if (pairp(items) is None):
        return None
    elif (al_truthy(xa_xif_item_kind_p(head(items), "xif-meta")) and
        pairp(nth(1, head(items))) and
        symbolp(head(nth(1, head(items)))) and
        al_equal(str(head(nth(1, head(items)))), "__xa_xif_feat") and
        al_equal(tail(nth(1, head(items))), ["t21"])):
        return True
    else:
        return xa_nte_has_t21_marker_p(tail(items))

# User spelling of a published signature: internal `(__xa_ntu N B)` prints as the bare affine `N` and
# `(__xa_ntb N B)` as `&N`, so XIF1 text never carries internal heads.
def xa_nte_user_spell(e):
    if (pairp(e) is None):
        return e
    elif al_truthy(xa_nt_ntu_p(e)):
        return nth(1, e)
    elif al_truthy(xa_nt_ntb_p(e)):
        r = nth(1, e)
        if pairp(r):
            return cons(string_to_symbol(("&" + str(head(r)))), tail(r))
        else:
            return string_to_symbol(("&" + str(r)))
    else:
        return xa_nte_spell_list(e, None)

# List loop of `xa-nte-user-spell`, keeping an improper tail.
def xa_nte_spell_list(xs, acc):
    if (xs is None):
        return reverse(acc)
    elif (pairp(xs) is None):
        return xa_rev_prepend(acc, xs)
    else:
        return xa_nte_spell_list(tail(xs), cons(xa_nte_user_spell(head(xs)), acc))

# Ownership reconstruction for imported signatures: every `(xif-sig name arity stub)` stub has its `!N`, `&N` and
# bare affine `N` types rewritten from the imported newtype records before slot extraction (no-op without one).
def xa_nte_rw_items(items, ifm):
    if (xa_nte_meta_names(ifm, None) is None):
        return items
    else:
        return xa_nte_rw_items_loop(items, xa_nt_collect_bases(ifm, {}), None)

# Loop of `xa-nte-rw-items`.
def xa_nte_rw_items_loop(items, tbl, acc):
    if (pairp(items) is None):
        return reverse(acc)
    elif (al_truthy(xa_xif_item_kind_p(head(items), "xif-sig")) and pairp(tail(tail(tail(head(items)))))):
        it = head(items)
        return xa_nte_rw_items_loop(tail(items), tbl, cons([head(it), nth(1, it), nth(2, it), xa_nt_rw_expr(nth(3, it), tbl)], acc))
    else:
        return xa_nte_rw_items_loop(tail(items), tbl, cons(head(items), acc))

