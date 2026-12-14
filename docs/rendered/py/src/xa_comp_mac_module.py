# [Alien pure view (python) | 208 fns, 0 structs | 0 effectful]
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

# Merges local module type arities with unqualified imported exported types into one lookup map.
def xa_mod_all_types_env(env):
    typmap = nth(2, env)
    unqual = nth(4, env)
    modmap = nth(6, env)
    return xa_mod_collect_typs_unqual(xa_avl_keys_stk([unqual], None), unqual, modmap, typmap)

# Populates an AVL map with generic arities of all unqualified imported exported types.
def xa_mod_collect_typs_unqual(ks, unqual, modmap, acc):
    if (ks is None):
        return acc
    else:
        k = head(ks)
        tmod = head(tail(xa_avl_get(k, unqual)))
        ar = xa_mod_exported_type_arity(tmod, k, modmap)
        if (not (ar is None)):
            return xa_mod_collect_typs_unqual(tail(ks), unqual, modmap, xa_avl_put(k, ar, acc))
        else:
            return xa_mod_collect_typs_unqual(tail(ks), unqual, modmap, acc)

# Resolves the declared generic type-parameter arity of a bare or alias-qualified type symbol in the
# current module env.
def xa_mod_type_arity(t0, env):
    if (symbolp(t0) is None):
        return None
    else:
        nm = string_downcase(str(t0))
        sl = xa_mod_last_slash(nm, 0, -1)
        if (sl < 0):
            typmap = xa_mod_all_types_env(env)
            thit = xa_avl_get(nm, typmap)
            if (not (thit is None)):
                return tail(thit)
            else:
                tophit = xa_avl_get(nm, xa_nth_safe(12, env))
                if (tophit is None):
                    return None
                else:
                    return tail(tophit)
        else:
            pfx = al_sub(nm, 0, sl)
            mem = al_sub(nm, (sl + 1), al_len(nm))
            ahit = xa_avl_get(pfx, nth(5, env))
            if (ahit is None):
                return None
            else:
                rec = tail(ahit)
                tm = nth(0, rec)
                if ((xa_sb_has_p(mem, nth(2, rec)) is None) or (xa_sb_has_p(mem, nth(1, rec)) is None)):
                    return None
                else:
                    return xa_mod_exported_type_arity(tm, mem, nth(6, env))

# Qualifies a `->` return annotation, distinguishing generic type args from `(Type (pred result ...))` refinements.
# A compound head (an inline spec, `(? spec)`) heads no type application, so `(T pred)` with one and a predicate-shaped
# `pred` (`xa-ref-ret-pred-form-p`) is a refinement whose head keeps the parameters and `result` in scope too
# (`xa-mod-rw-type-lex`): qualified with an empty scope, a parameter `lim` read by
# `-> ((i64 p (funcall lim p)) (< result 10))` became the module helper `m/lim`. A one-field `(record (:a Foo))` is no
# `(T pred)` either: its field rewritten as a predicate expression, a parameter `Foo` hid the module type `m/Foo`. A type
# application keeps that scope as well, so a container's element spec still reads a parameter `lim` in `-> (vec (i64 p
# (funcall lim p)))`, and a container whose element types reach a spec (`xa-mod-ctr-spec-p`) is that type even when the
# spec reads `result`: as a predicate, `(i64 p (> p (len result)))` had its binder `p` qualified like a module helper.
def xa_mod_rw_ret_sig(rawret, lex, env):
    typmap = xa_mod_all_types_env(env)
    fntps = xa_nth_safe(11, env)
    if (pairp(rawret) and
        al_truthy(xa_proper_list_p(rawret)) and
        pairp(tail(rawret)) and
        (tail(tail(rawret)) is None)):
        t0 = head(rawret)
        p0 = nth(1, rawret)
        rlex = xa_avl_put("result", True, lex)
        res_is_tp = (al_bool((not (fntps is None))) and al_bool((not (xa_sb_has_p("result", fntps) is None))))
        ment_res = (xa_ret_mentions_result_p(p0) if (res_is_tp is None) else None)
        if (pairp(t0) and al_truthy(xa_ref_ret_pred_form_p(p0, xa_mod_result_tn(env), fntps))):
            return [xa_mod_rw_type_lex(t0, fntps, env, rlex), xa_mod_rw_expr(p0, rlex, env)]
        elif al_truthy(xa_mod_ret_result_p(t0, p0, env, fntps)):
            return [xa_mod_rw_type(t0, fntps, env), xa_mod_rw_expr(p0, rlex, env)]
        elif (pairp(p0) is None):
            return xa_mod_rw_type(rawret, fntps, env)
        elif symbolp(t0):
            ts = string_downcase(str(t0))
            if (al_truthy(xa_xif_lenvec_ret_p(rawret)) or
                al_truthy(xa_str_in(ts, "values", "fn", "struct", "?", "tuple", "record", "!record"))):
                return xa_mod_rw_type_lex(
                    rawret,
                    fntps,
                    env,
                    (rlex if al_truthy(xa_str_in(ts, "values", "?", "record", "!record")) else None)
                )
            else:
                ar = xa_mod_type_arity(t0, env)
                if (((not (ar is None)) and al_equal(ar, 1) and (ment_res is None)) or
                    (al_truthy(xa_str_in(ts, "list", "vec", "pvec", "!vec", "future", "pid")) and
                        (ment_res is None) and
                        (xa_ret_pred_head_ctx_p(p0, [sym("env"), env]) is None)) or
                    al_truthy(xa_mod_ctr_spec_p(rawret, fntps, env))):
                    return xa_mod_rw_type_lex(rawret, fntps, env, rlex)
                else:
                    return [xa_mod_rw_type(t0, fntps, env), xa_mod_rw_expr(p0, rlex, env)]
        else:
            return [xa_mod_rw_type(t0, fntps, env), xa_mod_rw_expr(p0, rlex, env)]
    else:
        return xa_mod_rw_type_lex(rawret, fntps, env, xa_avl_put("result", True, lex))

# True when the `result` of a two-element `(T result)` return is its predicate rather than a type argument, as
# alien-eval's `xae-mod-rw-ret-sig` reads it: `T` is a template hole or a symbol heading no wrapper or compound type,
# and neither a type parameter nor a 0-arity type the module sees is named `result`, the one type a bare `result` can
# stand for. Qualified as a type, `-> (Port result)` beside an imported `(Result a e)` became `(Port r/result)`.
def xa_mod_ret_result_p(t0, p0, env, tpset):
    return (
        (
            (
                (
                    al_bool((xa_sb_has_p("result", tpset) is None)) and
                    al_bool((not al_equal(xa_mod_type_arity(p0, env), 0)))
                )
                if al_truthy(al_or(
                    xa_mtp_hole_p(t0),
                    lambda: (
                        symbolp(t0) and
                        (
                            al_bool((not (t0 is None))) and
                            al_bool((xa_str_in(xa_ref_low(t0), "values", "fn", "function", "struct", "?", "tuple", "record", "!record") is None))
                        )
                    )
                ))
                else None
            )
            if al_equal(xa_ref_low2(p0), "result")
            else None
        )
        if symbolp(p0)
        else None
    )

# The type arities `xa-ref-ret-pred-form-p` reads for a module or template return: `result` at arity 0 when a 0-arity
# type of that name is in scope (`xa-mod-type-arity`), else none. Read with none, a compound-head `((? Port) result)` or
# `((record ...) result)` beside a 0-arity `Result` compiled as a refinement inside a module, while the same return at
# top level is the invalid type it spells.
def xa_mod_result_tn(env):
    if al_equal(xa_mod_type_arity(sym("result"), env), 0):
        return xa_avl_put("result", 0, None)
    else:
        return None

# Qualifies field type annotations on a `struct`/`defstruct` or ADT variant while preserving generic type parameters.
# Extra spec elements and an improper tail are kept verbatim, so the field validator still rejects them after expansion.
def xa_mod_rw_struct_fields(fields, tpset, env, acc):
    if (fields is None):
        return reverse(acc)
    elif (not pairp(fields)):
        return xa_rev_prepend(acc, fields)
    else:
        sp = head(fields)
        if (pairp(sp) and pairp(tail(sp))):
            return xa_mod_rw_struct_fields(tail(fields), tpset, env, cons(
                cons(
                    head(sp),
                    cons(
                        xa_mod_rw_type_lex(nth(1, sp), tpset, env, xa_mod_field_lex(sp)),
                        xa_mod_rw_field_tail(sp, env)
                    )
                ),
                acc
            ))
        else:
            return xa_mod_rw_struct_fields(tail(fields), tpset, env, cons(sp, acc))

# Qualifies ADT variant constructor names with the current module prefix, auto-promotes bare 0-arity type
# fields in the module's scope before qualifying each variant's field types, and keeps malformed variants
# and an improper variant tail verbatim for the post-expansion `data` validator.
def xa_mod_rw_data_vars(vars, curmod, alltyps, tpset, env, acc):
    if (vars is None):
        return reverse(acc)
    elif (not pairp(vars)):
        return xa_rev_prepend(acc, vars)
    else:
        v = head(vars)
        if symbolp(v):
            vn = string_downcase(str(v))
            nv = (v if (curmod is None) else string_to_symbol((curmod + ("/" + vn))))
            return xa_mod_rw_data_vars(tail(vars), curmod, alltyps, tpset, env, cons(nv, acc))
        elif pairp(v):
            vn = string_downcase(str(head(v)))
            nv = (head(v) if (curmod is None) else string_to_symbol((curmod + ("/" + vn))))
            fspecs = xa_mac_rewrite_fields_type_promote(tail(v), alltyps, tpset, None)
            rfs = xa_mod_rw_struct_fields(fspecs, tpset, env, None)
            return xa_mod_rw_data_vars(tail(vars), curmod, alltyps, tpset, env, cons(cons(nv, rfs), acc))
        else:
            return xa_mod_rw_data_vars(tail(vars), curmod, alltyps, tpset, env, cons(v, acc))

# Qualifies a top-level `struct`/`data` header symbol (or generic `(Name T...)` head) with the current module prefix.
def xa_mod_rw_top_hdr(hdr, curmod):
    if (curmod is None):
        return hdr
    elif symbolp(hdr):
        return string_to_symbol((curmod + ("/" + string_downcase(str(hdr)))))
    else:
        return cons(string_to_symbol((curmod + ("/" + string_downcase(str(head(hdr)))))), tail(hdr))

# Attaches a function-scoped type-parameter set to slot 11 of a module rewrite environment so `tparams` stay unprefixed.
def xa_mod_env_with_tpset(env, tpset):
    return [
        xa_nth_safe(0, env),
        xa_nth_safe(1, env),
        xa_nth_safe(2, env),
        xa_nth_safe(3, env),
        xa_nth_safe(4, env),
        xa_nth_safe(5, env),
        xa_nth_safe(6, env),
        xa_nth_safe(7, env),
        xa_nth_safe(8, env),
        xa_nth_safe(9, env),
        xa_nth_safe(10, env),
        tpset,
        xa_nth_safe(12, env),
        xa_nth_safe(13, env)
    ]

# Resolves the trait names of one `(a Ord ...)` constrained type parameter of a `def` header in the module's
# scope, so a generic constrained by a module trait names the one canonical trait `m/Ord`.
def xa_mod_rw_hdr_tnames(ts, env, acc):
    if (ts is None):
        return reverse(acc)
    elif (not pairp(ts)):
        return xa_rev_prepend(acc, ts)
    else:
        return xa_mod_rw_hdr_tnames(tail(ts), env, cons((xa_mod_rw_sym(head(ts), None, None, env) if symbolp(head(ts)) else head(ts)), acc))

# Resolves the trait constraints of one header type parameter, leaving a plain or malformed one untouched.
def xa_mod_rw_hdr_tcon(p, env):
    if (pairp(p) and al_truthy(xa_proper_list_p(p)) and symbolp(head(p)) and pairp(tail(p))):
        return cons(head(p), xa_mod_rw_hdr_tnames(tail(p), env, None))
    else:
        return p

# Resolves every trait constraint of a `(f (a Ord) !e)` generic header; a plain `f` header has none.
def xa_mod_rw_hdr_tcons(ps, env, acc):
    if (ps is None):
        return reverse(acc)
    elif (not pairp(ps)):
        return xa_rev_prepend(acc, ps)
    elif al_truthy(xa_trmp_kw_p(head(ps))):
        return xa_rev_prepend(
            acc,
            cons(
                head(ps),
                xa_mod_rw_where_cons(tail(ps), xa_mod_pimpl_tp_set(reverse(acc), xa_nth_safe(11, env)), env, None)
            )
        )
    else:
        return xa_mod_rw_hdr_tcons(tail(ps), env, cons(xa_mod_rw_hdr_tcon(head(ps), env), acc))

# Resolves the Wave-T15 `:where` constraints of a generic header in the module's scope: each trait name, and
# the associated type names and types of their arguments, with the header's own type parameters `tpset` kept.
def xa_mod_rw_where_cons(cs, tpset, env, acc):
    if (pairp(cs) is None):
        return reverse(acc)
    else:
        c = head(cs)
        return xa_mod_rw_where_cons(tail(cs), tpset, env, cons(
            (cons(head(c), xa_mod_rw_type_all(tail(c), tpset, env, None)) if al_truthy(xa_trmp_eq_con_p(c)) else (cons(xa_mod_rw_sym(head(c), None, None, env), xa_mod_rw_type_all(tail(c), tpset, env, None)) if (pairp(c) and al_truthy(xa_proper_list_p(c)) and symbolp(head(c)) and (not (head(c) is None))) else c)),
            acc
        ))

# Qualifies every type of a list in the module's scope.
def xa_mod_rw_type_all(ts, tpset, env, acc):
    if (pairp(ts) is None):
        return reverse(acc)
    else:
        return xa_mod_rw_type_all(tail(ts), tpset, env, cons(xa_mod_rw_type(head(ts), tpset, env), acc))

# Resolves the trait constraints of a definition header before it is qualified.
def xa_mod_rw_def_hdr_cons(hdr, env):
    if (pairp(hdr) and al_truthy(xa_proper_list_p(hdr)) and symbolp(head(hdr))):
        return cons(head(hdr), xa_mod_rw_hdr_tcons(tail(hdr), env, None))
    else:
        return hdr

# Rewrites a `def`/`defun` form: qualifies its name, marks non-exported module defs `defun-local`, and
# qualifies signature/body.
def xa_mod_rw_def_form(f, env):
    curmod = nth(0, env)
    hn = string_downcase(str(head(f)))
    hdr = nth(1, f)
    isgen = pairp(hdr)
    hinfo = (xa_parse_fn_hdr(hdr, "Function error") if al_truthy(isgen) else None)
    lowfn = (nth(0, hinfo) if al_truthy(isgen) else string_downcase(str(hdr)))
    nhdr = xa_mod_rw_top_hdr(xa_mod_rw_def_hdr_cons(hdr, env), curmod)
    env1 = (
        xa_mod_env_with_tpset(env, xa_str_list_to_avl(nth(2, hinfo), None))
        if al_truthy(isgen)
        else env
    )
    expmap = (None if (curmod is None) else nth(0, tail(xa_avl_get(curmod, nth(6, env)))))
    isloc = (
        al_equal(hn, "def-") or
        (
            al_equal(hn, "defun-local") or
            (al_bool((not (curmod is None))) and al_bool((xa_sb_has_p(lowfn, expmap) is None)))
        )
    )
    outhd = (sym("defun-local") if al_truthy(isloc) else sym("defun"))
    pr = xa_mod_rw_params(nth(2, f), None, env1)
    nparams = nth(0, pr)
    lex0 = nth(1, pr)
    sig = xa_split_defun_sig(tail(tail(tail(f))))
    hasret = nth(0, sig)
    nret = (xa_mod_rw_ret_sig(nth(1, sig), lex0, env1) if al_truthy(hasret) else None)
    hascap = nth(2, sig)
    rawcap = nth(3, sig)
    nbody = xa_mod_rw_contracts_body(nth(4, sig), lex0, env1, None)
    withcap = (cons(rawcap, nbody) if al_truthy(hascap) else nbody)
    nrest = (cons(sym("->"), cons(nret, withcap)) if al_truthy(hasret) else withcap)
    return cons(outhd, cons(nhdr, cons(nparams, nrest)))

# Copies module type-arity entries into a temporary `__typ_decl:` AVL table for `xa-mac-struct-fields-in-with`.
def xa_mod_put_tdecls(ks, typmap, stbl):
    if (ks is None):
        return stbl
    else:
        k = head(ks)
        thit = xa_avl_get(k, typmap)
        ar = (0 if (thit is None) else tail(thit))
        return xa_mod_put_tdecls(tail(ks), typmap, xa_avl_put(("__typ_decl:" + k), [True, ar, None], stbl))

# Collects `defmacro` parameter names (including dotted rest args, ignoring `&rest`) into the macro's lexical scope.
def xa_mod_mac_param_lex(ps, lex):
    if (ps is None):
        return lex
    elif symbolp(ps):
        return xa_avl_put(string_downcase(str(ps)), True, lex)
    elif pairp(ps):
        p = head(ps)
        if (symbolp(p) and (al_equal(string_downcase(str(p)), "&rest") is None)):
            return xa_mod_mac_param_lex(tail(ps), xa_avl_put(string_downcase(str(p)), True, lex))
        else:
            return xa_mod_mac_param_lex(tail(ps), lex)
    else:
        return lex

# the same environment in macro-time mode: templates are qualified and flowing helpers are called through their copies
def xa_mod_env_mt(env):
    return [
        nth(0, env),
        nth(1, env),
        nth(2, env),
        nth(3, env),
        nth(4, env),
        nth(5, env),
        nth(6, env),
        True,
        nth(8, env),
        nth(9, env),
        nth(10, env),
        xa_nth_safe(11, env),
        xa_nth_safe(12, env),
        xa_nth_safe(13, env)
    ]

# names of the module's function definitions that some flowing position names (they get a macro-time copy)
def xa_mfl_copyset(forms, fv, acc):
    if (pairp(forms) is None):
        return acc
    else:
        f = head(forms)
        fn0 = (xa_def_hdr_name(nth(1, f)) if (pairp(f) and pairp(tail(f))) else None)
        return xa_mfl_copyset(tail(forms), fv, (
            xa_avl_put(string_downcase(str(fn0)), True, acc)
            if (pairp(f) and
                symbolp(head(f)) and
                (not (fn0 is None)) and
                pairp(tail(tail(f))) and
                al_truthy((
                    lambda hn:
                        (
                            al_equal(hn, "def") or
                            (al_equal(hn, "defun") or (al_equal(hn, "def-") or al_equal(hn, "defun-local")))
                        )
                )(string_downcase(str(head(f))))) and
                (not (xa_sb_has_p(string_downcase(str(fn0)), fv) is None)))
            else acc
        ))

# the macro-time copy of a flowing helper definition: same source, qualified templates, copy-calling, fresh name
def xa_mod_rw_def_copy(f, env):
    curmod = nth(0, env)
    hdr = nth(1, f)
    fn0 = xa_def_hdr_name(hdr)
    lowfn = ("" if (fn0 is None) else string_downcase(str(fn0)))
    if ((not (curmod is None)) and
        (not (fn0 is None)) and
        (not (xa_sb_has_p(lowfn, nth(10, env)) is None))):
        mhsym = string_to_symbol(("__xa_mh_" + lowfn))
        mhhdr = (cons(mhsym, tail(hdr)) if pairp(hdr) else mhsym)
        cf = xa_mod_rw_def_form(cons(head(f), cons(mhhdr, tail(tail(f)))), xa_mod_env_mt(env))
        return cons(sym("defun-local"), tail(cf))
    else:
        return None

# Qualifies a `defmacro` name and rewrites its body in macro-time hygiene mode (`xa-mod-env-mt`).
def xa_mod_rw_defmacro_form(f, env):
    if ((xa_proper_list_p(f) is None) or (xa_list_len(f) < 4) or (symbolp(nth(1, f)) is None)):
        raise RuntimeError("Malformed defmacro: expected (defmacro name (params...) body...)")
    else:
        curmod = nth(0, env)
        fnm = nth(1, f)
        lowfn = string_downcase(str(fnm))
        nfnm = (fnm if (curmod is None) else string_to_symbol((curmod + ("/" + lowfn))))
        ps = nth(2, f)
        lex0 = xa_mod_mac_param_lex(ps, None)
        env2 = (
            env
            if ((curmod is None) and (nth(4, env) is None) and (nth(5, env) is None))
            else xa_mod_env_mt(env)
        )
        nbody = xa_mod_rw_exprs_rev(tail(tail(tail(f))), lex0, env2, None)
        return cons(sym("defmacro"), cons(nfnm, cons(ps, nbody)))

# Qualifies the name a `trait` declaration binds inside a module (`Ord` -> `m/Ord`). A declared name is a
# binder, never a reference, so a `/` written by hand is rejected with the trait pass's own diagnostic: a
# qualified binder would otherwise claim a name another module owns.
def xa_mod_rw_trait_name(s, curmod):
    nm = string_downcase(str(s))
    if (string_find(nm, "/", 0) >= 0):
        raise RuntimeError(("Trait error: invalid trait name " + nm))
    elif (curmod is None):
        return string_to_symbol(nm)
    else:
        return string_to_symbol((curmod + ("/" + nm)))

# Qualifies a method name a `trait` or `impl` block declares inside a module (`cmp` -> `m/cmp`). An impl of
# another module's trait defines its methods under the module writing it, which is what keeps each impl body
# with the privacy of its own module; a `/` written by hand is rejected as in a trait declaration.
def xa_mod_rw_method_name(s, curmod, tdisp):
    nm = string_downcase(str(s))
    if (string_find(nm, "/", 0) >= 0):
        raise RuntimeError(("Trait error: invalid method name " + (nm + (" in trait " + tdisp))))
    elif (curmod is None):
        return string_to_symbol(nm)
    else:
        return string_to_symbol((curmod + ("/" + nm)))

# Collects the type-parameter names of a `(Name a)` trait header into a lexical set, so the trait's own type
# parameter stays unqualified in every method signature.
def xa_mod_tp_set(ps, acc):
    if (pairp(ps) is None):
        return acc
    else:
        return xa_mod_tp_set(tail(ps), (xa_avl_put(string_downcase(str(head(ps))), True, acc) if symbolp(head(ps)) else acc))

# Qualifies the `requires` / `ensures` / `decreases` clauses that may follow a trait method's signature (no body
# follows them, so unlike a function's contracts every remaining clause is one).
def xa_mod_rw_trait_ctrs(cs, lex, env, acc):
    if (pairp(cs) is None):
        return reverse(acc)
    else:
        c = head(cs)
        if (pairp(c) and symbolp(head(c)) and al_truthy(xa_proper_list_p(c))):
            elex = (xa_avl_put("result", True, lex) if al_equal(string_downcase(str(head(c))), "ensures") else lex)
            return xa_mod_rw_trait_ctrs(tail(cs), lex, env, cons(cons(head(c), xa_mod_rw_exprs(tail(c), elex, env)), acc))
        else:
            return xa_mod_rw_trait_ctrs(tail(cs), lex, env, cons(c, acc))

# Qualifies the `-> R [!eff] [contracts ...]` tail of one trait method signature, leaving a malformed tail for
# the trait validator to report. The return goes through `xa-mod-rw-ret-sig`, as an impl method's does: read as a
# plain type, a `-> (i64 (pos-p result))` return left `pos-p` bare while the impl's became `m/pos-p`, and every
# impl was rejected for returning a different type.
def xa_mod_rw_trait_msig(rest, lex, env):
    if ((
        pairp(rest) and
        (symbolp(head(rest)) and (al_equal(str(head(rest)), "->") and pairp(tail(rest))))
    ) is None):
        return rest
    else:
        nret = xa_mod_rw_ret_sig(nth(1, rest), lex, env)
        tail_2 = tail(tail(rest))
        has = (xa_tr_cap_spec_p(head(tail_2)) if pairp(tail_2) else None)
        ctrs = xa_mod_rw_trait_ctrs((tail(tail_2) if al_truthy(has) else tail_2), lex, env, None)
        wcap = (cons(head(tail_2), ctrs) if al_truthy(has) else ctrs)
        return cons(head(rest), cons(nret, wcap))

# Qualifies one `(m ((x a) ...) -> R ...)` trait method declaration: its name becomes a member of the enclosing
# module and every type and contract expression is resolved in the module's scope. A Wave-T11 default method
# `(def le ((x a) (y a)) -> bool ...)` is qualified like an impl method, so the module prefix lands on the
# method name (`m/le`, a real exported member) and never on the `def` keyword that heads the entry.
def xa_mod_rw_trait_method(m, curmod, tpset, env, tdisp):
    if (xa_tr_chk_trait_entry(m, tdisp) is None):
        return m
    elif al_truthy(xa_mod_trait_def_entry_p(m)):
        return xa_mod_rw_impl_method(m, curmod, xa_mod_env_with_tpset(env, tpset), tdisp)
    elif ((
        (
            (
                (pairp(tail(m)) if al_truthy(xa_proper_list_p(m)) else None)
                if (not (head(m) is None))
                else None
            )
            if symbolp(head(m))
            else None
        )
        if pairp(m)
        else None
    ) is None):
        return m
    else:
        nm = xa_mod_rw_method_name(head(m), curmod, tdisp)
        env1 = xa_mod_env_with_tpset(env, tpset)
        pr = xa_mod_rw_params(nth(1, m), None, env1)
        nsig = xa_mod_rw_trait_msig(tail(tail(m)), nth(1, pr), env1)
        return cons(nm, cons(nth(0, pr), nsig))

# Qualifies every method declaration of one trait, parsing an optional `:super <spec>` clause rather than
# mistaking the keyword's spec for a method declaration. The spec's trait names resolve in the module's own
# scope, so `:super (Eq a)` written inside `(module m ...)` becomes `:super (m/Eq a)` and `:super (m1/Eq a)`
# keeps the one canonical identity of the imported trait; `((Eq a) (Show a))` resolves each entry. Neither the
# `:super` keyword nor any entry of its spec is ever qualified as a trait method.
def xa_mod_rw_trait_methods(ms, curmod, tpset, env, tdisp, acc):
    if (pairp(ms) is None):
        return reverse(acc)
    elif (al_truthy(xa_tr_super_kw_p(head(ms))) and pairp(tail(ms))):
        return xa_mod_rw_trait_methods(tail(tail(ms)), curmod, tpset, env, tdisp, cons(xa_mod_rw_super_spec(nth(1, ms), env), cons(head(ms), acc)))
    elif al_truthy(xa_trmp_assoc_entry_p(head(ms))):
        return xa_mod_rw_trait_methods(tail(ms), curmod, tpset, env, tdisp, cons(xa_mod_rw_assoc_decl(head(ms), curmod, env, tdisp), acc))
    else:
        return xa_mod_rw_trait_methods(tail(ms), curmod, tpset, env, tdisp, cons(xa_mod_rw_trait_method(head(ms), curmod, tpset, env, tdisp), acc))

# Resolves the trait names of a `:super` clause spec in the module's scope. A single `(Eq a)` entry and the
# `((Eq a) (Show a))` list of several are told apart exactly as `xa-tr-split-super` tells them apart, by
# whether the spec's first element is the trait name or a nested entry; a malformed spec is left for the
# trait validator to report.
def xa_mod_rw_super_spec(spec, env):
    if ((xa_proper_list_p(spec) if pairp(spec) else None) is None):
        return spec
    elif symbolp(head(spec)):
        return xa_mod_rw_super_entry(spec, env)
    else:
        return xa_mod_rw_super_list(spec, env, None)

# Resolves each entry of a multi-supertrait `:super` spec.
def xa_mod_rw_super_list(es, env, acc):
    if (es is None):
        return reverse(acc)
    elif (not pairp(es)):
        return xa_rev_prepend(acc, es)
    else:
        return xa_mod_rw_super_list(tail(es), env, cons(xa_mod_rw_super_entry(head(es), env), acc))

# Resolves one `(Super a)` entry of a `:super` clause: only the trait name is qualified, the declaring trait's
# own type parameter stays exactly as written.
def xa_mod_rw_super_entry(e, env):
    if (pairp(e) and al_truthy(xa_proper_list_p(e)) and symbolp(head(e)) and (not (head(e) is None))):
        return cons(xa_mod_rw_sym(head(e), None, None, env), tail(e))
    else:
        return e

# Qualifies a `(trait (Name a) ...)` declaration written inside `(module m ...)`: the trait becomes `m/Name` and
# each method `m/<method>`, the names an importer of `m` reaches them by, so a trait is exported, kept private
# and aliased exactly as a struct or a function of the same module is.
def xa_mod_rw_trait_form(f, env):
    curmod = nth(0, env)
    hdr = (nth(1, f) if pairp(tail(f)) else None)
    _sh = (
        True
        if (al_truthy(xa_proper_list_p(f)) and
            pairp(hdr) and
            al_truthy(xa_proper_list_p(hdr)) and
            symbolp(head(hdr)))
        else raise_err("Trait error: expected (trait (Name a) (method ((x a) ...) -> R) ...)")
    )
    tdisp = string_downcase(str(head(hdr)))
    nname = xa_mod_rw_trait_name(head(hdr), curmod)
    tpset = xa_mod_tp_set(tail(hdr), None)
    nms = xa_mod_rw_trait_methods(tail(tail(f)), curmod, tpset, env, tdisp, None)
    return cons(head(f), cons(cons(nname, tail(hdr)), nms))

# Qualifies one `(def method ((x T) ...) -> R body)` of an impl block: the method name is qualified by the
# module writing the impl, and its signature, contracts and body are resolved in that module's scope.
def xa_mod_rw_impl_method(d, curmod, env, tdisp):
    if ((
        (
            (
                (
                    (
                        pairp(tail(d)) and
                        (symbolp(nth(1, d)) and (al_bool((not (nth(1, d) is None))) and pairp(tail(tail(d)))))
                    )
                    if al_truthy(xa_str_in(string_downcase(str(head(d))), "def", "defun", "def-", "defun-local"))
                    else None
                )
                if al_truthy(xa_proper_list_p(d))
                else None
            )
            if symbolp(head(d))
            else None
        )
        if pairp(d)
        else None
    ) is None):
        return d
    else:
        nm = xa_mod_rw_method_name(nth(1, d), curmod, tdisp)
        pr = xa_mod_rw_params(nth(2, d), None, env)
        lex = nth(1, pr)
        sig = xa_split_defun_sig(tail(tail(tail(d))))
        hasret = nth(0, sig)
        nret = (xa_mod_rw_ret_sig(nth(1, sig), lex, env) if al_truthy(hasret) else None)
        hascap = nth(2, sig)
        nbody = xa_mod_rw_contracts_body(nth(4, sig), lex, env, None)
        withcap = (cons(nth(3, sig), nbody) if al_truthy(hascap) else nbody)
        nrest = (cons(sym("->"), cons(nret, withcap)) if al_truthy(hasret) else withcap)
        return cons(head(d), cons(nm, cons(nth(0, pr), nrest)))

# Qualifies every method of one impl block.
def xa_mod_rw_impl_methods(ds, curmod, env, tdisp, acc):
    if (pairp(ds) is None):
        return reverse(acc)
    else:
        return xa_mod_rw_impl_methods(tail(ds), curmod, env, tdisp, cons(
            (
                xa_mod_rw_assoc_bind(head(ds), env)
                if al_truthy(xa_trmp_assoc_entry_p(head(ds)))
                else xa_mod_rw_impl_method(head(ds), curmod, env, tdisp)
            ),
            acc
        ))

# Qualifies a trait's `(:type Name Bound ...)` entry inside a module: the name becomes the member `m/Name` (the
# spelling the module's type scope resolves `Name` to) and each bound resolves as a trait.
def xa_mod_rw_assoc_decl(e, curmod, env, tdisp):
    if (al_truthy(xa_proper_list_p(e)) and
        pairp(tail(e)) and
        symbolp(nth(1, e)) and
        (not (nth(1, e) is None))):
        return cons(
            head(e),
            cons(
                xa_mod_rw_method_name(nth(1, e), curmod, tdisp),
                xa_mod_rw_hdr_tnames(tail(tail(e)), env, None)
            )
        )
    else:
        return e

# Qualifies an impl's `(:type Name T)` binding: the name resolves as a type-scope member, `T` as a type (the
# impl's own type parameters are already in the environment's type-parameter scope).
def xa_mod_rw_assoc_bind(e, env):
    if (al_truthy(xa_proper_list_p(e)) and
        al_equal(xa_list_len(e), 3) and
        symbolp(nth(1, e)) and
        (not (nth(1, e) is None))):
        return [
            head(e),
            xa_mod_rw_sym(nth(1, e), xa_nth_safe(11, env), True, env),
            xa_mod_rw_type(nth(2, e), xa_nth_safe(11, env), env)
        ]
    else:
        return e

# Qualifies an `(impl ...)` declaration, concrete or parameterized. The two spellings are told apart by the
# one shared predicate Pass A uses (`xa-tr-pimpl-form-p`), so module flattening and trait lowering can never
# disagree about which shape a form has.
def xa_mod_rw_impl_form(f, env):
    if al_truthy(xa_tr_pimpl_form_p(f)):
        return xa_mod_rw_pimpl_form(f, env)
    else:
        return xa_mod_rw_cimpl_form(f, env)

# Qualifies a concrete `(impl (Trait Type) ...)` declaration: the trait name resolves through the module's own
# declarations and imports to the one canonical identity `m/Trait` (rejecting a trait module `m` keeps private),
# and the target type through the same type scope every signature uses, so one `(trait, type)` pair names one
# impl across the whole program wherever either side was declared.
def xa_mod_rw_cimpl_form(f, env):
    curmod = nth(0, env)
    hdr = (nth(1, f) if pairp(tail(f)) else None)
    _sh = (
        True
        if (al_truthy(xa_proper_list_p(f)) and
            pairp(hdr) and
            al_truthy(xa_proper_list_p(hdr)) and
            symbolp(head(hdr)) and
            pairp(tail(hdr)))
        else raise_err("Impl error: expected (impl (Trait Type) (def method ((x T) ...) -> R body) ...)")
    )
    tdisp = string_downcase(str(head(hdr)))
    ntr = xa_mod_rw_sym(head(hdr), None, None, env)
    ntys = xa_mod_rw_type_all(tail(hdr), None, env, None)
    nds = xa_mod_rw_impl_methods(tail(tail(f)), curmod, env, tdisp, None)
    return cons(head(f), cons(cons(ntr, ntys), nds))

# Qualifies a parameterized `(impl ((a Trait) ...) (Trait (C a ...)) (def method ...) ...)` declaration, the
# bare `(impl (a) ...)` spelling of an unconstrained parameter included. The impl's own type parameters are
# put in scope first, so they stay unqualified in the target type and in every method signature, while each
# constraint trait, the header trait and the target constructor resolve exactly as in a concrete impl. Before
# Wave-T11 this form fell into the concrete shape check and failed any program that declared a module.
def xa_mod_rw_pimpl_form(f, env):
    curmod = nth(0, env)
    tpsraw = nth(1, f)
    hdr = nth(2, f)
    _sh = (
        True
        if (al_truthy(xa_proper_list_p(f)) and
            al_truthy(xa_proper_list_p(tpsraw)) and
            al_truthy(xa_proper_list_p(hdr)) and
            symbolp(head(hdr)) and
            pairp(tail(hdr)))
        else raise_err("Impl error: expected (impl ((a Trait) ...) (Trait (C a ...)) (def method ...) ...)")
    )
    tpset = xa_mod_pimpl_tp_set(tpsraw, xa_nth_safe(11, env))
    env1 = xa_mod_env_with_tpset(env, tpset)
    tdisp = string_downcase(str(head(hdr)))
    ntps = xa_mod_rw_pimpl_tps(tpsraw, env, None)
    ntr = xa_mod_rw_sym(head(hdr), None, None, env)
    ntys = xa_mod_rw_type_all(tail(hdr), tpset, env1, None)
    nds = xa_mod_rw_impl_methods(tail(tail(tail(f))), curmod, env1, tdisp, None)
    return cons(head(f), cons(ntps, cons(cons(ntr, ntys), nds)))

# Collects the type-parameter names a parameterized impl declares, the bare `a` and the constrained
# `(a Trait ...)` spellings alike, onto the enclosing type-parameter scope.
def xa_mod_pimpl_tp_set(ps, acc):
    if (pairp(ps) is None):
        return acc
    else:
        return xa_mod_pimpl_tp_set(tail(ps), (
            lambda p:
                (xa_avl_put(string_downcase(str(p)), True, acc) if (symbolp(p) and (not (p is None))) else (xa_avl_put(string_downcase(str(head(p))), True, acc) if (pairp(p) and symbolp(head(p)) and (not (head(p) is None))) else acc))
        )(head(ps)))

# Resolves the trait names constraining each type parameter of a parameterized impl through the module's
# scope (and the `:where` constraints after a keyword, as in a generic header), leaving a bare or malformed
# parameter for the trait validator to report.
def xa_mod_rw_pimpl_tps(ps, env, acc):
    if (ps is None):
        return reverse(acc)
    elif (not pairp(ps)):
        return xa_rev_prepend(acc, ps)
    elif al_truthy(xa_trmp_kw_p(head(ps))):
        return xa_rev_prepend(
            acc,
            cons(
                head(ps),
                xa_mod_rw_where_cons(tail(ps), xa_mod_pimpl_tp_set(reverse(acc), xa_nth_safe(11, env)), env, None)
            )
        )
    else:
        return xa_mod_rw_pimpl_tps(tail(ps), env, cons(xa_mod_rw_hdr_tcon(head(ps), env), acc))

# Explicit-stack Pass 2 of module expansion returning `(rewritten-forms . top-unqual)`: flattens `module` bodies,
# processes `import`s, emits helper copies, and qualifies forms while preserving top-level unqualified imports.
def xa_mod_rw_top_list_u(global_decls, partial, forms, env, stk, acc):
    if (forms is None):
        if (stk is None):
            return cons(reverse(acc), nth(4, env))
        else:
            top = head(stk)
            return xa_mod_rw_top_list_u(global_decls, partial, tail(top), head(top), tail(stk), acc)
    else:
        f = head(forms)
        curmod = nth(0, env)
        if (pairp(f) and symbolp(head(f))):
            hn = string_downcase(str(head(f)))
            if al_equal(hn, "module"):
                mname = string_downcase(str(nth(1, f)))
                mrec = tail(xa_avl_get(mname, nth(6, env)))
                mfl = xa_mfl_module(tail(tail(f)))
                menv = [
                    mname,
                    nth(1, mrec),
                    nth(2, mrec),
                    nth(3, mrec),
                    None,
                    None,
                    nth(6, env),
                    None,
                    tail(mfl),
                    head(mfl),
                    (None if (head(mfl) is None) else xa_mfl_copyset(tail(tail(f)), head(mfl), None)),
                    None,
                    xa_nth_safe(12, env),
                    xa_nth_safe(13, env)
                ]
                return xa_mod_rw_top_list_u(global_decls, partial, tail(tail(f)), menv, cons(cons(env, tail(forms)), stk), acc)
            elif al_equal(hn, "import"):
                res = xa_mod_process_import(f, curmod, nth(1, env), nth(4, env), nth(5, env), nth(6, env), partial)
                nenv = [
                    curmod,
                    nth(1, env),
                    nth(2, env),
                    nth(3, env),
                    head(res),
                    tail(res),
                    nth(6, env),
                    None,
                    nth(8, env),
                    nth(9, env),
                    nth(10, env),
                    xa_nth_safe(11, env),
                    xa_nth_safe(12, env),
                    xa_nth_safe(13, env)
                ]
                return xa_mod_rw_top_list_u(global_decls, partial, tail(forms), nenv, stk, acc)
            elif al_equal(hn, "export"):
                if (curmod is None):
                    return xa_mod_rw_top_list_u(global_decls, partial, tail(forms), env, stk, cons(f, acc))
                else:
                    return xa_mod_rw_top_list_u(global_decls, partial, tail(forms), env, stk, acc)
            elif (al_equal(hn, "def") or
                al_equal(hn, "def-") or
                al_equal(hn, "defun") or
                al_equal(hn, "defun-local")):
                cp = xa_mod_rw_def_copy(f, env)
                return xa_mod_rw_top_list_u(global_decls, partial, tail(forms), env, stk, (
                    cons(xa_mod_rw_def_form(f, env), acc)
                    if (cp is None)
                    else cons(cp, cons(xa_mod_rw_def_form(f, env), acc))
                ))
            elif al_equal(hn, "trait"):
                return xa_mod_rw_top_list_u(global_decls, partial, tail(forms), env, stk, cons(xa_mod_rw_trait_form(f, env), acc))
            elif al_equal(hn, "impl"):
                return xa_mod_rw_top_list_u(global_decls, partial, tail(forms), env, stk, cons(xa_mod_rw_impl_form(f, env), acc))
            elif al_equal(hn, "defmacro"):
                return xa_mod_rw_top_list_u(global_decls, partial, tail(forms), env, stk, cons(xa_mod_rw_defmacro_form(f, env), acc))
            elif (al_equal(hn, "struct") or al_equal(hn, "defstruct")):
                hinfo = xa_parse_type_hdr(nth(1, f), "Struct error")
                _pchk = (True if al_truthy(xa_proper_list_p(f)) else raise_err("Struct error: malformed struct form"))
                tpset = xa_str_list_to_avl(nth(2, hinfo), None)
                alltypmap = xa_mod_all_types_env(env)
                alltyps = xa_mod_put_tdecls(xa_avl_keys_stk([alltypmap], None), alltypmap, xa_avl_put("__all_tparams", tpset, global_decls))
                fields0 = xa_mac_struct_fields_in_with(f, alltyps, tpset)
                fields = xa_mac_rewrite_fields_type_promote(fields0, alltyps, tpset, None)
                qname = (nth(0, hinfo) if (curmod is None) else (curmod + ("/" + nth(0, hinfo))))
                _fchk = xa_mac_validate_fields(fields, "Struct error", qname, None)
                nhdr = xa_mod_rw_top_hdr(nth(1, f), curmod)
                nfs = xa_mod_rw_struct_fields(fields, tpset, env, None)
                return xa_mod_rw_top_list_u(global_decls, partial, tail(forms), env, stk, cons(cons(head(f), cons(nhdr, nfs)), acc))
            elif al_equal(hn, "data"):
                hinfo = xa_parse_type_hdr(nth(1, f), "Data error")
                tpset = xa_str_list_to_avl(nth(2, hinfo), None)
                alltypmap = xa_mod_all_types_env(env)
                alltyps = xa_mod_put_tdecls(xa_avl_keys_stk([alltypmap], None), alltypmap, xa_avl_put("__all_tparams", tpset, global_decls))
                nhdr = xa_mod_rw_top_hdr(nth(1, f), curmod)
                nvs = xa_mod_rw_data_vars(tail(tail(f)), curmod, alltyps, tpset, env, None)
                return xa_mod_rw_top_list_u(global_decls, partial, tail(forms), env, stk, cons(cons(sym("data"), cons(nhdr, nvs)), acc))
            elif al_equal(hn, "type"):
                if ((xa_proper_list_p(f) is None) or (not al_equal(xa_list_len(f), 3))):
                    raise RuntimeError("Type error: expected (type Name Target)")
                else:
                    hinfo = xa_parse_type_hdr(nth(1, f), "Type error")
                    tpset = xa_str_list_to_avl(nth(2, hinfo), None)
                    nhdr = xa_mod_rw_top_hdr(nth(1, f), curmod)
                    ntgt = xa_mod_rw_type(nth(2, f), tpset, env)
                    return xa_mod_rw_top_list_u(global_decls, partial, tail(forms), env, stk, cons([sym("type"), nhdr, ntgt], acc))
            else:
                nf = xa_mod_rw_expr(f, None, env)
                outf = (nf if (curmod is None) else [sym("__xa_mod_top"), curmod, nf])
                return xa_mod_rw_top_list_u(global_decls, partial, tail(forms), env, stk, cons(outf, acc))
        else:
            nf = xa_mod_rw_expr(f, None, env)
            outf = (nf if (curmod is None) else [sym("__xa_mod_top"), curmod, nf])
            return xa_mod_rw_top_list_u(global_decls, partial, tail(forms), env, stk, cons(outf, acc))

# Records every non-exported `mod/name` symbol of one module into the module-privacy map.
def xa_mod_priv_keys_loop(ks, mname, expmap, acc):
    if (ks is None):
        return acc
    else:
        d = head(ks)
        nacc = (xa_avl_put((mname + ("/" + d)), mname, acc) if (xa_sb_has_p(d, expmap) is None) else acc)
        return xa_mod_priv_keys_loop(tail(ks), mname, expmap, nacc)

# Builds the whole-program privacy map (`mod/name -> owning-mod`) across all declared modules.
def xa_mod_build_privmap_loop(mnames, modmap, acc):
    if (mnames is None):
        return acc
    else:
        mname = head(mnames)
        mrec = tail(xa_avl_get(mname, modmap))
        expmap = nth(0, mrec)
        defmap = nth(1, mrec)
        nacc = xa_mod_priv_keys_loop(xa_avl_keys_stk([defmap], None), mname, expmap, acc)
        return xa_mod_build_privmap_loop(tail(mnames), modmap, nacc)

# Increments the authorized definition count for a module-qualified `fn:`/`mac:`/`typ:` key.
def xa_mod_ac_inc(key, acc):
    hit = xa_avl_get(key, acc)
    return xa_avl_put(key, (1 if (hit is None) else (tail(hit) + 1)), acc)

# Increments authorized definition counts for a list of generated symbol keys.
def xa_mod_ac_inc_list(keys, acc):
    if (keys is None):
        return acc
    else:
        return xa_mod_ac_inc_list(tail(keys), xa_mod_ac_inc(head(keys), acc))

# Consumes one authorized slot for a module-qualified definition, failing if user/macro code forged an
# unauthorized `mod/name` def.
def xa_mod_ac_consume(key, acc):
    hit = xa_avl_get(key, acc)
    if ((hit is None) or (tail(hit) <= 0)):
        return cons(None, acc)
    else:
        return cons(True, xa_avl_put(key, (tail(hit) - 1), acc))

# Generates authorized `fn:` keys for a module-qualified struct's `<name>-<field>` and `<name>-with-<field>` functions
# (an improper tail is skipped: the expanded declaration is rejected later by the field validator).
def xa_mod_struct_field_keys(sname, fields, acc):
    if (not pairp(fields)):
        return acc
    else:
        fnm = string_downcase(str(xa_mac_field_name(head(fields))))
        return xa_mod_struct_field_keys(sname, tail(fields), cons(("fn:" + (sname + ("-" + fnm))), cons(("fn:" + (sname + ("-with-" + fnm))), acc)))

# Generates the complete list of authorized `fn:` keys (`make-*`, `*-p`, accessors/updaters) for a module struct.
def xa_mod_struct_gen_keys(sname, fields):
    mp = xa_split_mod_prefix(sname)
    mk = ("fn:" + (head(mp) + ("make-" + tail(mp))))
    pr = ("fn:" + (sname + "-p"))
    return xa_mod_struct_field_keys(sname, fields, [mk, pr])

# Generates authorized `fn:` keys for an ADT variant's `<variant>-<field>` accessors, skipping an improper tail that the
# expanded `data` validator rejects.
def xa_mod_data_field_keys(vname, fspecs, acc):
    if (not pairp(fspecs)):
        return acc
    else:
        fnm = string_downcase(str(xa_mac_field_name(head(fspecs))))
        return xa_mod_data_field_keys(vname, tail(fspecs), cons(("fn:" + (vname + ("-" + fnm))), acc))

# Generates authorized `fn:` keys for every ADT variant's constructor, `-p` predicate, and field accessors, tolerating
# malformed variants (rejected later by the expanded `data` validator).
def xa_mod_data_var_keys(vars, acc):
    if (not pairp(vars)):
        return acc
    else:
        v = head(vars)
        vname = string_downcase(str((head(v) if pairp(v) else v)))
        fspecs = (None if symbolp(v) else tail(v))
        a1 = cons(("fn:" + vname), cons(("fn:" + (vname + "-p")), acc))
        return xa_mod_data_var_keys(tail(vars), xa_mod_data_field_keys(vname, fspecs, a1))

# Generates the complete list of authorized `fn:` keys for a module-qualified `data` declaration.
def xa_mod_data_gen_keys(tname, vars):
    return xa_mod_data_var_keys(vars, [("fn:" + (tname + "-p"))])

# Associates a module-qualified struct/data type with its expansion-authorized `fn:` keys under `"exp:<tname>"`.
def xa_mod_put_exp_keys(tname, gkeys, acc):
    ehit = xa_avl_get(("exp:" + tname), acc)
    prev = (None if (ehit is None) else tail(ehit))
    return xa_avl_put(("exp:" + tname), xa_append_fast(gkeys, prev), acc)

# Tallies every legitimate module-qualified function, macro, struct, ADT, trait (`trt:<name>`) and impl (`imp:<module>`,
# one per impl block a module writes) emitted by `xa-expand-modules` to block forged `/` declarations.
def xa_mod_build_authcounts(stbl, forms, acc):
    if (forms is None):
        return acc
    else:
        f = head(forms)
        if (pairp(f) and symbolp(head(f)) and pairp(tail(f))):
            hn = string_downcase(str(head(f)))
            if ((al_equal(hn, "defun") or
                    al_equal(hn, "defun-local") or
                    al_equal(hn, "def") or
                    al_equal(hn, "def-")) and
                (not (xa_def_hdr_name(nth(1, f)) is None))):
                low = string_downcase(str(xa_def_hdr_name(nth(1, f))))
                if (string_find(low, "/", 0) >= 0):
                    return xa_mod_build_authcounts(stbl, tail(forms), xa_mod_ac_inc(("fn:" + low), acc))
                else:
                    return xa_mod_build_authcounts(stbl, tail(forms), acc)
            elif (al_equal(hn, "trait") or al_equal(hn, "impl")):
                names = xa_mod_decl_names(hn, f)
                own = (None if (names is None) else xa_tr_name_mod(head(names)))
                return xa_mod_build_authcounts(stbl, tail(forms), (acc if (own is None) else (xa_mod_ac_inc(("trt:" + head(names)), acc) if al_equal(hn, "trait") else xa_mod_ac_inc(("imp:" + own), acc))))
            elif (al_equal(hn, "defmacro") and symbolp(nth(1, f))):
                low = string_downcase(str(nth(1, f)))
                if (string_find(low, "/", 0) >= 0):
                    return xa_mod_build_authcounts(stbl, tail(forms), xa_mod_ac_inc(("mac:" + low), acc))
                else:
                    return xa_mod_build_authcounts(stbl, tail(forms), acc)
            elif (al_equal(hn, "struct") or al_equal(hn, "defstruct")):
                hinfo = xa_parse_type_hdr(nth(1, f), "Struct error")
                sname = nth(0, hinfo)
                if (string_find(sname, "/", 0) >= 0):
                    tpset = xa_str_list_to_avl(nth(2, hinfo), None)
                    fields = xa_mac_struct_fields_in_with(f, stbl, tpset)
                    gkeys = xa_mod_struct_gen_keys(sname, fields)
                    __th_1 = acc
                    __th_2 = xa_mod_ac_inc(("typ:" + sname), __th_1)
                    __th_3 = xa_mod_put_exp_keys(sname, gkeys, __th_2)
                    return xa_mod_build_authcounts(stbl, tail(forms), __th_3)
                else:
                    return xa_mod_build_authcounts(stbl, tail(forms), acc)
            elif al_equal(hn, "data"):
                hinfo = xa_parse_type_hdr(nth(1, f), "Data error")
                tname = nth(0, hinfo)
                if (string_find(tname, "/", 0) >= 0):
                    gkeys = xa_mod_data_gen_keys(tname, tail(tail(f)))
                    __th_1 = acc
                    __th_2 = xa_mod_ac_inc(("typ:" + tname), __th_1)
                    __th_3 = xa_mod_put_exp_keys(tname, gkeys, __th_2)
                    return xa_mod_build_authcounts(stbl, tail(forms), __th_3)
                else:
                    return xa_mod_build_authcounts(stbl, tail(forms), acc)
            elif al_equal(hn, "type"):
                hinfo = xa_parse_type_hdr(nth(1, f), "Type error")
                tname = nth(0, hinfo)
                if (string_find(tname, "/", 0) >= 0):
                    return xa_mod_build_authcounts(stbl, tail(forms), xa_mod_ac_inc(("typ:" + tname), acc))
                else:
                    return xa_mod_build_authcounts(stbl, tail(forms), acc)
            else:
                return xa_mod_build_authcounts(stbl, tail(forms), acc)
        else:
            return xa_mod_build_authcounts(stbl, tail(forms), acc)

# Collects lowercase symbol names from a top-level import's `:only` list without throwing on malformed input.
def xa_mod_imp_only_set(syms, acc):
    if (syms is None):
        return cons(True, acc)
    elif (pairp(syms) and symbolp(head(syms)) and (not (head(syms) is None))):
        return xa_mod_imp_only_set(tail(syms), xa_avl_put(string_downcase(str(head(syms))), True, acc))
    else:
        return None

# Parses top-level import options to detect unqualified imports (`:as` absent) and any `:only` filter without throwing.
def xa_mod_imp_unqual_opts(opts, hasonly, onlyset):
    if (opts is None):
        return [True, hasonly, onlyset]
    elif (symbolp(head(opts)) is None):
        return None
    else:
        ks = string_downcase(str(head(opts)))
        if al_equal(ks, ":as"):
            return None
        elif al_equal(ks, ":only"):
            if (al_truthy(hasonly) or (pairp(tail(opts)) is None) or (xa_proper_list_p(nth(1, opts)) is None)):
                return None
            else:
                os = xa_mod_imp_only_set(nth(1, opts), None)
                if (os is None):
                    return None
                else:
                    return xa_mod_imp_unqual_opts(tail(tail(opts)), True, tail(os))
        else:
            return None

# Adds unqualified-imported exported type declarations from one module into `stbl` for top-level struct parsing.
def xa_mod_imp_add_types(ks, expmap, typmap, hasonly, onlyset, stbl):
    if (ks is None):
        return stbl
    else:
        k = head(ks)
        if ((not (xa_sb_has_p(k, expmap) is None)) and
            ((hasonly is None) or (not (xa_sb_has_p(k, onlyset) is None)))):
            thit = xa_avl_get(k, typmap)
            ar = (0 if (thit is None) else tail(thit))
            return xa_mod_imp_add_types(tail(ks), expmap, typmap, hasonly, onlyset, xa_avl_put(("__typ_decl:" + k), [True, ar, None], stbl))
        else:
            return xa_mod_imp_add_types(tail(ks), expmap, typmap, hasonly, onlyset, stbl)

# Extends `stbl` with exported type declarations brought into scope by an unqualified top-level `(import ...)`.
def xa_mod_imp_types_step(impform, modmap, stbl):
    if ((xa_proper_list_p(impform) is None) or
        (pairp(tail(impform)) is None) or
        (symbolp(nth(1, impform)) is None)):
        return stbl
    else:
        mhit = xa_avl_get(string_downcase(str(nth(1, impform))), modmap)
        if (mhit is None):
            return stbl
        else:
            opts = xa_mod_imp_unqual_opts(tail(tail(impform)), None, None)
            if (opts is None):
                return stbl
            else:
                mrec = tail(mhit)
                typmap = nth(2, mrec)
                return xa_mod_imp_add_types(xa_avl_keys_stk([typmap], None), nth(0, mrec), typmap, nth(1, opts), nth(2, opts), stbl)

# Adds the names a top-level `struct`/`data`/`type`/`trait` declaration defines (type or trait name, constructor,
# predicate, field accessors and updaters) to the top-level definition set, tracking unqualified imported types in
# source order so single-field structs referencing imported types parse accurately before collision checks.
def xa_mod_top_decl_defs(forms, modmap, stbl, defs):
    if (forms is None):
        return defs
    else:
        f = head(forms)
        if (pairp(f) and symbolp(head(f)) and pairp(tail(f))):
            hn = string_downcase(str(head(f)))
            if al_equal(hn, "import"):
                return xa_mod_top_decl_defs(tail(forms), modmap, xa_mod_imp_types_step(f, modmap, stbl), defs)
            elif (al_equal(hn, "struct") or al_equal(hn, "defstruct")):
                hinfo = xa_parse_type_hdr(nth(1, f), "Struct error")
                sname = nth(0, hinfo)
                d0 = xa_avl_put(sname, True, xa_avl_put(("make-" + sname), True, xa_avl_put((sname + "-p"), True, defs)))
                d1 = (
                    (
                        lambda fields:
                            (xa_mod_add_struct_defs(sname, fields, d0) if al_truthy(xa_proper_list_p(fields)) else d0)
                    )(xa_mac_struct_fields_in_with(f, stbl, xa_str_list_to_avl(nth(2, hinfo), None)))
                    if al_truthy(xa_proper_list_p(f))
                    else d0
                )
                return xa_mod_top_decl_defs(tail(forms), modmap, stbl, d1)
            elif al_equal(hn, "data"):
                tname = nth(0, xa_parse_type_hdr(nth(1, f), "Data error"))
                return xa_mod_top_decl_defs(tail(forms), modmap, stbl, xa_avl_put(tname, True, xa_avl_put((tname + "-p"), True, defs)))
            elif al_equal(hn, "type"):
                tname = nth(0, xa_parse_type_hdr(nth(1, f), "Type error"))
                return xa_mod_top_decl_defs(tail(forms), modmap, stbl, xa_avl_put(tname, True, defs))
            elif (al_equal(hn, "trait") and
                pairp(nth(1, f)) and
                symbolp(head(nth(1, f))) and
                (not (head(nth(1, f)) is None))):
                return xa_mod_top_decl_defs(tail(forms), modmap, stbl, xa_avl_put(string_downcase(str(head(nth(1, f)))), True, defs))
            else:
                return xa_mod_top_decl_defs(tail(forms), modmap, stbl, defs)
        else:
            return xa_mod_top_decl_defs(tail(forms), modmap, stbl, defs)

# Checks whether `xs` is a proper list of non-empty strings (for validating `__xa_mod_meta` lists).
def xa_mod_valid_str_list_p(xs):
    if (xs is None):
        return True
    elif (pairp(xs) is None):
        return None
    elif (stringp(head(xs)) and (al_len(head(xs)) > 0)):
        return xa_mod_valid_str_list_p(tail(xs))
    else:
        return None

# Checks whether `xs` is a proper list of `(name . arity)` pairs with non-empty string names and non-negative fixnum arities.
def xa_mod_valid_typ_list_p(xs):
    if (xs is None):
        return True
    elif (pairp(xs) is None):
        return None
    else:
        e = head(xs)
        if (pairp(e) and
            stringp(head(e)) and
            (al_len(head(e)) > 0) and
            numberp(tail(e)) and
            al_truthy(xa_fixnum_fits(tail(e))) and
            (tail(e) >= 0)):
            return xa_mod_valid_typ_list_p(tail(xs))
        else:
            return None

# Validates the shape and invariants of an `(__xa_mod_meta name exps typs nullaries macs)` XIF record.
def xa_mod_valid_meta_p(m):
    return (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (xa_mod_valid_str_list_p(nth(5, m)) if al_truthy(xa_mod_valid_str_list_p(nth(4, m))) else None)
                                        if al_truthy(xa_mod_valid_typ_list_p(nth(3, m)))
                                        else None
                                    )
                                    if al_truthy(xa_mod_valid_str_list_p(nth(2, m)))
                                    else None
                                )
                                if al_truthy(xa_mod_valid_name_p(string_downcase(nth(1, m))))
                                else None
                            )
                            if stringp(nth(1, m))
                            else None
                        )
                        if al_equal(string_downcase(str(head(m))), "__xa_mod_meta")
                        else None
                    )
                    if symbolp(head(m))
                    else None
                )
                if al_equal(xa_list_len(m), 6)
                else None
            )
            if al_truthy(xa_proper_list_p(m))
            else None
        )
        if pairp(m)
        else None
    )

# Inserts every lowercased string in `xs` into an AVL map bound to `val`.
def xa_mod_avl_from_strs(xs, val, acc):
    if (xs is None):
        return acc
    else:
        return xa_mod_avl_from_strs(tail(xs), val, xa_avl_put(string_downcase(head(xs)), val, acc))

# Inserts every `(name . arity)` entry in `xs` into a type-arity AVL map.
def xa_mod_avl_from_typs(xs, acc):
    if (xs is None):
        return acc
    else:
        e = head(xs)
        return xa_mod_avl_from_typs(tail(xs), xa_avl_put(string_downcase(head(e)), tail(e), acc))

# Extracts sibling `(__xa_mod_meta ...)` records from XIF metadata into an initial `modmap` for cross-unit imports.
def xa_mod_ifm_mods(ifm, acc):
    if (ifm is None):
        return acc
    else:
        m = head(ifm)
        if (pairp(m) and symbolp(head(m)) and al_equal(string_downcase(str(head(m))), "__xa_mod_meta")):
            if (xa_mod_valid_meta_p(m) is None):
                raise RuntimeError("Module error: malformed __xa_mod_meta record")
            else:
                mnm = string_downcase(nth(1, m))
                expmap = xa_mod_avl_from_strs(nth(2, m), True, None)
                typmap = xa_mod_avl_from_typs(nth(3, m), None)
                adtset = xa_mod_avl_from_strs(nth(4, m), sym("nullary"), None)
                macset = xa_mod_avl_from_strs(nth(5, m), True, None)
                mrec = [expmap, expmap, typmap, adtset, macset]
                return xa_mod_ifm_mods(tail(ifm), xa_avl_put(mnm, mrec, acc))
        else:
            return xa_mod_ifm_mods(tail(ifm), acc)

# Seeds `mod-exptyps` (module -> exported type-arity AVL map) from pre-seeded sibling module interfaces.
def xa_mod_seed_exptyps(ks, modmap, acc):
    if (ks is None):
        return acc
    else:
        k = head(ks)
        mrec = tail(xa_avl_get(k, modmap))
        expmap = nth(0, mrec)
        typmap = nth(2, mrec)
        exptyps = xa_mod_filter_exp_types(xa_avl_keys_stk([typmap], None), typmap, expmap, None)
        return xa_mod_seed_exptyps(tail(ks), modmap, xa_avl_put(k, exptyps, acc))

# Collects exported `(name . arity)` pairs from a module's `typmap` and `expmap`.
def xa_mod_exported_typ_pairs(ks, typmap, expmap, acc):
    if (ks is None):
        return reverse(acc)
    else:
        k = head(ks)
        if (not (xa_sb_has_p(k, expmap) is None)):
            return xa_mod_exported_typ_pairs(tail(ks), typmap, expmap, cons(cons(k, tail(xa_avl_get(k, typmap))), acc))
        else:
            return xa_mod_exported_typ_pairs(tail(ks), typmap, expmap, acc)

# Collects exported nullary ADT variant names from a module's `adtset` and `expmap`.
def xa_mod_exported_nullaries(ks, adtset, expmap, acc):
    if (ks is None):
        return reverse(acc)
    else:
        k = head(ks)
        if ((not (xa_sb_has_p(k, expmap) is None)) and al_truthy(xa_mod_is_nullary_adt_p(k, adtset))):
            return xa_mod_exported_nullaries(tail(ks), adtset, expmap, cons(k, acc))
        else:
            return xa_mod_exported_nullaries(tail(ks), adtset, expmap, acc)

# Collects exported `defmacro` names from a module's `macset` and `expmap`.
def xa_mod_exported_macs(ks, expmap, acc):
    if (ks is None):
        return reverse(acc)
    else:
        k = head(ks)
        if (not (xa_sb_has_p(k, expmap) is None)):
            return xa_mod_exported_macs(tail(ks), expmap, cons(k, acc))
        else:
            return xa_mod_exported_macs(tail(ks), expmap, acc)

# Serializes one module's collected interface `mrec` into an XIF `(__xa_mod_meta ...)` form.
def xa_mod_mrec_to_meta(mname, mrec):
    expmap = nth(0, mrec)
    typmap = nth(2, mrec)
    adtset = nth(3, mrec)
    macset = nth(4, mrec)
    exps = xa_avl_keys_stk([expmap], None)
    typs = xa_mod_exported_typ_pairs(xa_avl_keys_stk([typmap], None), typmap, expmap, None)
    nullaries = xa_mod_exported_nullaries(xa_avl_keys_stk([adtset], None), adtset, expmap, None)
    macs = xa_mod_exported_macs(xa_avl_keys_stk([macset], None), expmap, None)
    return [sym("__xa_mod_meta"), mname, exps, typs, nullaries, macs]

# Extracts `(__xa_mod_meta ...)` forms and local module names for all `(module ...)` blocks declared in `forms`.
def xa_mod_extract_metas_loop(forms, modmap, macc, nacc):
    if (forms is None):
        return cons(reverse(macc), reverse(nacc))
    else:
        f = head(forms)
        if (pairp(f) and
            symbolp(head(f)) and
            al_equal(string_downcase(str(head(f))), "module") and
            pairp(tail(f)) and
            symbolp(nth(1, f))):
            mname = string_downcase(str(nth(1, f)))
            mhit = xa_avl_get(mname, modmap)
            if (mhit is None):
                return xa_mod_extract_metas_loop(tail(forms), modmap, macc, nacc)
            else:
                return xa_mod_extract_metas_loop(tail(forms), modmap, cons(xa_mod_mrec_to_meta(mname, tail(mhit)), macc), cons(mname, nacc))
        else:
            return xa_mod_extract_metas_loop(tail(forms), modmap, macc, nacc)

# Computes `(mod-metas . privmap)` for all `(module ...)` blocks declared in a compilation unit, seeded by sibling `ifm`.
def xa_mod_unit_iface(forms, ifm):
    outer_types = xa_mod_ifm_types(ifm, None)
    seed_mods = xa_mod_ifm_mods(ifm, None)
    global_types = xa_mod_prescan_types(forms, outer_types)
    global_decls = xa_mod_put_tdecls(xa_avl_keys_stk([global_types], None), global_types, None)
    mod_exptyps = xa_mod_prescan_mod_exptyps(
        forms,
        xa_mod_seed_exptyps(xa_avl_keys_stk([seed_mods], None), seed_mods, None)
    )
    col = xa_mod_collect_loop(forms, seed_mods, None, None, None, global_decls, mod_exptyps)
    modmap = nth(0, col)
    ex = xa_mod_extract_metas_loop(forms, modmap, None, None)
    privmap = xa_mod_build_privmap_loop(tail(ex), modmap, None)
    return cons(head(ex), privmap)

# Rewrites generated `defun`/`def` forms that `xa-mod-priv-hit` finds private in `privmap` to `defun-local` so private
# module struct/data helpers, impl helpers of private traits and specializations of private generics stay unexported.
def xa_mod_localize_priv_defs(forms, privmap, acc):
    if (privmap is None):
        return forms
    elif (forms is None):
        return reverse(acc)
    else:
        f = head(forms)
        nf = (
            (
                lambda fn0:
                    (
                        cons(sym("defun-local"), tail(f))
                        if ((not (fn0 is None)) and (not (xa_mod_priv_hit(string_downcase(str(fn0)), privmap) is None)))
                        else f
                    )
            )(xa_def_hdr_name(nth(1, f)))
            if (pairp(f) and
                symbolp(head(f)) and
                pairp(tail(f)) and
                al_truthy((lambda hn: (al_equal(hn, "defun") or al_equal(hn, "def")))(string_downcase(str(head(f))))))
            else f
        )
        return xa_mod_localize_priv_defs(tail(forms), privmap, cons(nf, acc))

# Filters a list of generated `defun` forms to only those `xa-mod-priv-hit` does not find module-private in
# `privmap` (impl helpers of private traits and specializations of private generics included), returning
# `(pub-defs . pub-name-set)`.
def xa_mod_filter_pub_defs(defs, privmap, dacc, nset):
    if (defs is None):
        return cons(reverse(dacc), nset)
    else:
        f = head(defs)
        fn0 = (xa_def_hdr_name(nth(1, f)) if (pairp(f) and pairp(tail(f))) else None)
        low = ("" if (fn0 is None) else string_downcase(str(fn0)))
        if ((not (privmap is None)) and
            (not (fn0 is None)) and
            (not (xa_mod_priv_hit(low, privmap) is None))):
            return xa_mod_filter_pub_defs(tail(defs), privmap, dacc, nset)
        else:
            return xa_mod_filter_pub_defs(tail(defs), privmap, cons(f, dacc), (nset if (fn0 is None) else xa_avl_put(low, True, nset)))

# Checks whether any public generated function name in `ks` has prefix `pfx` (`"<struct>-"`).
def xa_mod_any_key_prefix_p(ks, pfx, plen):
    if (ks is None):
        return None
    elif ((al_len(head(ks)) >= plen) and al_equal(al_sub(head(ks), 0, plen), pfx)):
        return True
    else:
        return xa_mod_any_key_prefix_p(tail(ks), pfx, plen)

# Checks whether any variant constructor, predicate, or field accessor of a `data` meta is publicly exported in `pub-set`.
def xa_mod_any_vmeta_pub_p(vmeta, pub_set, pub_keys):
    if (vmeta is None):
        return None
    else:
        vname = string_downcase(head(head(vmeta)))
        vpfx = (vname + "-")
        if ((not (xa_sb_has_p(vname, pub_set) is None)) or
            (not (xa_sb_has_p((vname + "-p"), pub_set) is None)) or
            al_truthy(xa_mod_any_key_prefix_p(pub_keys, vpfx, al_len(vpfx)))):
            return True
        else:
            return xa_mod_any_vmeta_pub_p(tail(vmeta), pub_set, pub_keys)

# Filters XIF1 metas to omit completely private module types unless referenced in an exported function's signature (`sig-types`),
# keeping `(__xa_data_base name base)` reservations for private `data` ADTs so whole-program tag-base allocation never collides.
def xa_mod_filter_pub_metas(metas, privmap, pub_set, pub_keys, sig_types, acc):
    if (privmap is None):
        return metas
    elif (metas is None):
        return reverse(acc)
    else:
        m = head(metas)
        mh = (string_downcase(str(head(m))) if (pairp(m) and symbolp(head(m))) else "")
        nm = (string_downcase(nth(1, m)) if (pairp(m) and pairp(tail(m)) and stringp(nth(1, m))) else "")
        in_sig = (al_bool((not (sig_types is None))) and al_bool((not (xa_sb_has_p(nm, sig_types) is None))))
        keep = ((True if (xa_sb_has_p(nm, privmap) is None) else in_sig) if al_equal(mh, "__xa_type_meta") else ((
            True
            if ((xa_sb_has_p(nm, privmap) is None) or al_truthy(in_sig))
            else (
                lambda mp:
                    (
                        lambda mk:
                            (
                                lambda spfx:
                                    (
                                        True
                                        if (not (xa_sb_has_p(mk, pub_set) is None))
                                        else (
                                            True
                                            if (not (xa_sb_has_p((nm + "-p"), pub_set) is None))
                                            else xa_mod_any_key_prefix_p(pub_keys, spfx, al_len(spfx))
                                        )
                                    )
                            )((nm + "-"))
                    )((head(mp) + ("make-" + tail(mp))))
            )(xa_split_mod_prefix(nm))
        ) if al_truthy(xa_str_in(mh, "__xa_struct_meta", "__xa_newtype_meta")) else ((
            True
            if ((xa_sb_has_p(nm, privmap) is None) or al_truthy(in_sig))
            else (
                True
                if (not (xa_sb_has_p((nm + "-p"), pub_set) is None))
                else (xa_mod_any_vmeta_pub_p(nth(3, m), pub_set, pub_keys) if pairp(tail(tail(tail(m)))) else None)
            )
        ) if al_equal(mh, "__xa_data_meta") else True)))
        acc1 = (cons(m, acc) if al_truthy(keep) else (cons([sym("__xa_data_base"), nm, nth(2, m)], acc) if (al_equal(mh, "__xa_data_meta") and pairp(tail(tail(m)))) else acc))
        return xa_mod_filter_pub_metas(tail(metas), privmap, pub_set, pub_keys, sig_types, acc1)

# Collects XIF type names for field parsing without treating them as local module members.
def xa_mod_ifm_types(ifm, acc):
    if (ifm is None):
        return acc
    else:
        m = head(ifm)
        hn = (head(m) if (pairp(m) and symbolp(head(m))) else None)
        if ((hn is None) or al_equal(hn, sym("__xa_mod_meta")) or al_equal(hn, sym("__xa_data_base"))):
            return xa_mod_ifm_types(tail(ifm), acc)
        else:
            nm = string_downcase(nth(1, m))
            arity = (nth(2, m) if (al_equal(hn, sym("__xa_type_meta")) or al_equal(hn, sym("__xa_newtype_meta"))) else (nth(4, m) if (pairp(tail(tail(tail(tail(m))))) and numberp(nth(4, m))) else 0))
            return xa_mod_ifm_types(tail(ifm), xa_avl_put(nm, arity, acc))

# Module-system expander returning `(expanded-forms . top-unqual)` with optional sibling metadata and trait checks.
def xa_expand_modules_if_ext(forms, ifm):
    return xa_expand_modules_with_mods_ext(forms, xa_mod_ifm_types(ifm, None), xa_mod_ifm_mods(ifm, None), ifm, None)

# Module-system expander with optional sibling type and module metadata and Phase-1 XIF partial-discovery flag.
def xa_expand_modules_if_opt(forms, ifm, partial):
    return head(xa_expand_modules_with_mods_ext(forms, xa_mod_ifm_types(ifm, None), xa_mod_ifm_mods(ifm, None), ifm, partial))

# Module-system expander with optional sibling type and module metadata for XAO builds.
def xa_expand_modules_if(forms, ifm):
    return xa_expand_modules_if_opt(forms, ifm, None)

# Flatten modules with outer types and pre-seeded sibling interfaces, rejecting unqualified imports (and module-body
# bindings, `xa-mod-chk-scope-traits`) that collide with trait methods in `forms` or `tr-ifm`; returns
# `(expanded-forms . top-unqual)` for macro-wave and XAO checks.
def xa_expand_modules_with_mods_ext(forms, outer_types, seed_mods, tr_ifm, partial):
    global_types = xa_mod_prescan_types(forms, outer_types)
    global_decls = xa_mod_put_tdecls(xa_avl_keys_stk([global_types], None), global_types, None)
    seed_exptyps = (
        None
        if (seed_mods is None)
        else xa_mod_seed_exptyps(xa_avl_keys_stk([seed_mods], None), seed_mods, None)
    )
    mod_exptyps = xa_mod_prescan_mod_exptyps(forms, seed_exptyps)
    col = xa_mod_collect_loop(forms, seed_mods, None, None, None, global_decls, mod_exptyps)
    modmap = nth(0, col)
    toptypes = nth(2, col)
    topadt = nth(3, col)
    topdefs = xa_mod_top_decl_defs(forms, modmap, global_decls, nth(1, col))
    topmfl = (cons(None, None) if (modmap is None) else xa_mfl_module(forms))
    env0 = [
        None,
        topdefs,
        toptypes,
        topadt,
        None,
        None,
        modmap,
        None,
        tail(topmfl),
        head(topmfl),
        None,
        None,
        toptypes,
        topadt
    ]
    rwp = xa_mod_rw_top_list_u(global_decls, partial, forms, env0, None, None)
    rws = head(rwp)
    top_unqual = tail(rwp)
    _tic = xa_tr_chk_unqual_imports(forms, tr_ifm, top_unqual)
    _msc = xa_mod_chk_scope_traits(forms, tr_ifm, modmap)
    out = (
        rws
        if (modmap is None)
        else (
            lambda privmap, authcounts:
                cons([sym("__xa_mod_priv_meta"), privmap, authcounts], rws)
        )(xa_mod_build_privmap_loop(xa_avl_keys_stk([modmap], None), modmap, None), xa_mod_build_authcounts(global_decls, rws, None))
    )
    return cons(out, top_unqual)

# Flatten modules with outer types and pre-seeded sibling module interfaces available; `partial` defers unknown
# sibling imports and local/import collisions only during isolated Phase-1 XIF discovery before sibling metas arrive.
def xa_expand_modules_with_mods_opt(forms, outer_types, seed_mods, partial):
    return head(xa_expand_modules_with_mods_ext(forms, outer_types, seed_mods, None, partial))

# Standalone module expansion has no sibling XIF metadata.
def xa_expand_modules(forms):
    return xa_expand_modules_if(forms, None)

# Pushes parameter refinement predicates onto a worklist for nested-module or privacy validation (a non-list or dotted
# parameter list stops the walk, leaving its diagnostic to the frontend shape check).
def xa_mod_push_param_preds(ps, stk):
    if (not pairp(ps)):
        return stk
    else:
        p = head(ps)
        ns = (cons(nth(2, p), stk) if (pairp(p) and pairp(tail(p)) and pairp(tail(tail(p)))) else stk)
        return xa_mod_push_param_preds(tail(ps), ns)

# Pushes `case`/`match`/`recv-match` clause bodies onto a validation stack while skipping keys/patterns.
def xa_mod_push_clause_bodies(cls, stk):
    if (cls is None):
        return stk
    else:
        cl = head(cls)
        ns = (
            xa_rev_prepend(tail(cl), xa_rev_prepend(xa_mpat_dflt_exprs(head(cl)), stk))
            if pairp(cl)
            else stk
        )
        return xa_mod_push_clause_bodies(tail(cls), ns)

# Pushes all elements (including improper tails) of a list onto a module-validation stack.
def xa_mod_push_any(xs, stk):
    if (xs is None):
        return stk
    elif pairp(xs):
        return xa_mod_push_any(tail(xs), cons(head(xs), stk))
    else:
        return cons(xs, stk)

# Pushes only compound `pairp` elements of a list onto a module-validation stack, skipping atoms inline.
def xa_mod_push_pairs(xs, stk):
    if pairp(xs):
        el = head(xs)
        return xa_mod_push_pairs(tail(xs), (cons(el, stk) if pairp(el) else stk))
    else:
        return stk

# Case-folded fallback step of `xa-mod-chk-expr-loop` for heads containing uppercase letters or internal `__xa_` prefixes.
def xa_mod_chk_expr_slow(hn, args, rem):
    if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
        return xa_mod_chk_expr_loop(rem)
    elif al_equal(hn, "quasiquote"):
        return xa_mod_chk_expr_loop(xa_chk_push_qq_unq_raw(([cons(head(args), 0)] if pairp(args) else None), rem))
    elif al_equal(hn, "defmacro"):
        mbody = (tail(tail(args)) if (pairp(args) and pairp(tail(args))) else None)
        return xa_mod_chk_expr_loop(xa_mod_push_pairs(mbody, rem))
    elif al_equal(hn, "module"):
        raise RuntimeError("Module error: module must be at top level")
    elif al_equal(hn, "import"):
        raise RuntimeError("Module error: (import ...) is only allowed at top level or inside (module ...)")
    elif (al_equal(hn, "defun") or
        al_equal(hn, "defun-local") or
        al_equal(hn, "def") or
        al_equal(hn, "def-")):
        if (pairp(args) and pairp(tail(args))):
            return xa_mod_chk_expr_loop(xa_mod_push_param_preds(nth(1, args), xa_mod_push_pairs(tail(tail(args)), rem)))
        else:
            return xa_mod_chk_expr_loop(xa_mod_push_pairs(args, rem))
    elif (al_equal(hn, "struct") or
        al_equal(hn, "defstruct") or
        al_equal(hn, "data") or
        al_equal(hn, "type")):
        return xa_mod_chk_expr_loop(rem)
    elif (al_equal(hn, "let") or al_equal(hn, "let*") or al_equal(hn, "par-let")):
        if pairp(args):
            return xa_mod_chk_expr_loop(xa_mod_push_pairs(tail(args), xa_push_mc_rhss_safe(head(args), rem)))
        else:
            return xa_mod_chk_expr_loop(rem)
    elif al_equal(hn, "lambda"):
        if pairp(args):
            return xa_mod_chk_expr_loop(xa_mod_push_pairs(nth(4, xa_parse_lambda_hdr(args)), rem))
        else:
            return xa_mod_chk_expr_loop(rem)
    elif (al_equal(hn, "mv-let") or al_equal(hn, "bind")):
        if (pairp(args) and pairp(tail(args))):
            return xa_mod_chk_expr_loop(cons(nth(1, args), xa_mod_push_pairs(tail(tail(args)), rem)))
        else:
            return xa_mod_chk_expr_loop(xa_mod_push_pairs(args, rem))
    elif al_equal(hn, "__xa_setq"):
        if (pairp(args) and pairp(tail(args))):
            return xa_mod_chk_expr_loop(cons(nth(1, args), rem))
        else:
            return xa_mod_chk_expr_loop(rem)
    elif (al_equal(hn, "match") or al_equal(hn, "case")):
        if pairp(args):
            return xa_mod_chk_expr_loop(cons(head(args), xa_mod_push_clause_bodies(tail(args), rem)))
        else:
            return xa_mod_chk_expr_loop(rem)
    elif al_equal(hn, "recv-match"):
        return xa_mod_chk_expr_loop(xa_mod_push_clause_bodies(args, rem))
    else:
        return xa_mod_chk_expr_loop(xa_mod_push_pairs(args, rem))

# Explicit-stack check ensuring `(module ...)` and `(import ...)` never appear nested inside expressions or
# definitions.
def xa_mod_chk_expr_loop(stk):
    if (stk is None):
        return True
    else:
        e = head(stk)
        rem = tail(stk)
        if (pairp(e) is None):
            return xa_mod_chk_expr_loop(rem)
        else:
            hd = head(e)
            args = tail(e)
            if (symbolp(hd) is None):
                return xa_mod_chk_expr_loop(xa_mod_push_pairs(e, rem))
            else:
                __xar_case_k = hd
                if al_equal(__xar_case_k, sym("quote")):
                    return xa_mod_chk_expr_loop(rem)
                elif al_equal(__xar_case_k, sym("quasiquote")):
                    return xa_mod_chk_expr_loop(xa_chk_push_qq_unq_raw(([cons(head(args), 0)] if pairp(args) else None), rem))
                elif al_equal(__xar_case_k, sym("defmacro")):
                    mbody = (tail(tail(args)) if (pairp(args) and pairp(tail(args))) else None)
                    return xa_mod_chk_expr_loop(xa_mod_push_pairs(mbody, rem))
                elif al_equal(__xar_case_k, sym("module")):
                    raise RuntimeError("Module error: module must be at top level")
                elif al_equal(__xar_case_k, sym("import")):
                    raise RuntimeError("Module error: (import ...) is only allowed at top level or inside (module ...)")
                elif al_equal(__xar_case_k, sym("defun")) or al_equal(__xar_case_k, sym("defun-local")) or al_equal(__xar_case_k, sym("def")) or al_equal(__xar_case_k, sym("def-")):
                    if (pairp(args) and pairp(tail(args))):
                        return xa_mod_chk_expr_loop(xa_mod_push_param_preds(nth(1, args), xa_mod_push_pairs(tail(tail(args)), rem)))
                    else:
                        return xa_mod_chk_expr_loop(xa_mod_push_pairs(args, rem))
                elif al_equal(__xar_case_k, sym("struct")) or al_equal(__xar_case_k, sym("defstruct")) or al_equal(__xar_case_k, sym("data")) or al_equal(__xar_case_k, sym("type")):
                    return xa_mod_chk_expr_loop(rem)
                elif al_equal(__xar_case_k, sym("let")) or al_equal(__xar_case_k, sym("let*")) or al_equal(__xar_case_k, sym("par-let")):
                    if pairp(args):
                        return xa_mod_chk_expr_loop(xa_mod_push_pairs(tail(args), xa_push_mc_rhss_safe(head(args), rem)))
                    else:
                        return xa_mod_chk_expr_loop(rem)
                elif al_equal(__xar_case_k, sym("lambda")):
                    if pairp(args):
                        return xa_mod_chk_expr_loop(xa_mod_push_pairs(nth(4, xa_parse_lambda_hdr(args)), rem))
                    else:
                        return xa_mod_chk_expr_loop(rem)
                elif al_equal(__xar_case_k, sym("mv-let")) or al_equal(__xar_case_k, sym("bind")):
                    if (pairp(args) and pairp(tail(args))):
                        return xa_mod_chk_expr_loop(cons(nth(1, args), xa_mod_push_pairs(tail(tail(args)), rem)))
                    else:
                        return xa_mod_chk_expr_loop(xa_mod_push_pairs(args, rem))
                elif al_equal(__xar_case_k, sym("match")) or al_equal(__xar_case_k, sym("case")):
                    if pairp(args):
                        return xa_mod_chk_expr_loop(cons(head(args), xa_mod_push_clause_bodies(tail(args), rem)))
                    else:
                        return xa_mod_chk_expr_loop(rem)
                elif al_equal(__xar_case_k, sym("recv-match")):
                    return xa_mod_chk_expr_loop(xa_mod_push_clause_bodies(args, rem))
                else:
                    raw = str(hd)
                    n = al_len(raw)
                    if ((n > 0) and (not al_num_eq(al_at(raw, 0), 95)) and (xa_str_has_upper_p(raw, 0, n) is None)):
                        return xa_mod_chk_expr_loop(xa_mod_push_pairs(args, rem))
                    else:
                        return xa_mod_chk_expr_slow(string_downcase(raw), args, rem)

# Pushes non-`import` forms of a top-level `module` body onto the nested-module/import check stack.
def xa_mod_chk_modbody(body, stk):
    if (body is None):
        return stk
    else:
        f = head(body)
        ns = (
            stk
            if (pairp(f) and symbolp(head(f)) and al_equal(string_downcase(str(head(f))), "import"))
            else cons(f, stk)
        )
        return xa_mod_chk_modbody(tail(body), ns)

# Pushes top-level forms (unwrapping top-level `module` bodies and allowing top-level `import`) for nesting validation.
def xa_mod_chk_top_push(forms, stk):
    if (forms is None):
        return stk
    else:
        f = head(forms)
        if (pairp(f) and symbolp(head(f))):
            hn = string_downcase(str(head(f)))
            if al_equal(hn, "module"):
                return xa_mod_chk_top_push(tail(forms), xa_mod_chk_modbody(tail(tail(f)), stk))
            elif al_equal(hn, "import"):
                return xa_mod_chk_top_push(tail(forms), stk)
            else:
                return xa_mod_chk_top_push(tail(forms), cons(f, stk))
        else:
            return xa_mod_chk_top_push(tail(forms), cons(f, stk))

# Preflight gate rejecting misplaced `(module ...)` or `(import ...)` forms anywhere outside top level.
def xa_mod_chk_nested_modimp(forms):
    return xa_mod_chk_expr_loop(xa_mod_chk_top_push(forms, None))

# Extracts the owning module name before the final `/` of a qualified function name (or nil if top-level).
def xa_mod_priv_of_fn(fnm):
    low = string_downcase(fnm)
    sl = xa_mod_last_slash(low, 0, -1)
    if (sl < 0):
        return None
    else:
        return al_sub(low, 0, sl)

# Walks quoted/quasiquoted data to ensure macro expansions cannot smuggle private `mod/sym` references across modules.
def xa_mod_chk_priv_quote(stk, privmap, ownmod):
    if (stk is None):
        return True
    else:
        stk0 = (stk if pairp(stk) else [stk])
        q = head(stk0)
        rem = tail(stk0)
        if symbolp(q):
            _ok = xa_mod_priv_fail(string_downcase(str(q)), privmap, ownmod)
            return xa_mod_chk_priv_quote(rem, privmap, ownmod)
        elif pairp(q):
            return xa_mod_chk_priv_quote(cons(head(q), cons(tail(q), rem)), privmap, ownmod)
        else:
            return xa_mod_chk_priv_quote(rem, privmap, ownmod)

# Collects type expressions from typed `(var Type ...)` parameter or `bind`/`mv-let` binder entries.
def xa_mod_push_param_types(ps, acc):
    if (pairp(ps) is None):
        return acc
    else:
        p = head(ps)
        return xa_mod_push_param_types(tail(ps), (cons(nth(1, p), acc) if (pairp(p) and pairp(tail(p))) else acc))

# Collects type expressions from typed `((var Type) init)` bindings in `let`/`let*`/`par-let`.
def xa_mod_push_let_lhs_types(bnds, acc):
    if (pairp(bnds) is None):
        return acc
    else:
        b = head(bnds)
        return xa_mod_push_let_lhs_types(tail(bnds), (cons(nth(1, head(b)), acc) if (pairp(b) and pairp(head(b)) and pairp(tail(head(b)))) else acc))

# Explicit-stack post-expansion privacy enforcer ensuring no code outside a module references its non-exported symbols
# (checking inline `let`/`lambda`/`bind` type annotations too when `chk-types-p` is non-nil; a dotted tail such as an
# improper field spec is walked as one more element, leaving its diagnostic to the validators).
def xa_mod_chk_priv_loop_ex(stk, privmap, ownmod, chk_types_p):
    if ((privmap is None) or (stk is None)):
        return True
    else:
        stk0 = (stk if pairp(stk) else [stk])
        e = head(stk0)
        rem = tail(stk0)
        if symbolp(e):
            _ok = xa_mod_priv_fail(string_downcase(str(e)), privmap, ownmod)
            return xa_mod_chk_priv_loop_ex(rem, privmap, ownmod, chk_types_p)
        elif (pairp(e) is None):
            return xa_mod_chk_priv_loop_ex(rem, privmap, ownmod, chk_types_p)
        else:
            hd = head(e)
            args = tail(e)
            if symbolp(hd):
                hn = string_downcase(str(hd))
                if (al_equal(hn, "__xa_vec_lit") or al_equal(hn, "quote") or al_equal(hn, "quasiquote")):
                    _qok = xa_mod_chk_priv_quote(args, privmap, ownmod)
                    return xa_mod_chk_priv_loop_ex(rem, privmap, ownmod, chk_types_p)
                elif (al_equal(hn, "let") or al_equal(hn, "let*") or al_equal(hn, "par-let")):
                    _tok = (
                        xa_mod_chk_priv_quote(xa_mod_push_let_lhs_types(head(args), None), privmap, ownmod)
                        if (al_truthy(chk_types_p) and pairp(args))
                        else True
                    )
                    return xa_mod_chk_priv_loop_ex(xa_rev_prepend_safe(tail(args), xa_push_mc_rhss_safe(head(args), rem)), privmap, ownmod, chk_types_p)
                elif al_equal(hn, "lambda"):
                    lh = xa_parse_lambda_hdr(args)
                    _tok = (
                        (
                            lambda ts0:
                                (
                                    lambda ts1:
                                        xa_mod_chk_priv_quote(ts1, privmap, ownmod)
                                )((cons(nth(3, lh), ts0) if al_truthy(nth(2, lh)) else ts0))
                        )(xa_mod_push_param_types(nth(0, lh), None))
                        if al_truthy(chk_types_p)
                        else True
                    )
                    return xa_mod_chk_priv_loop_ex(xa_rev_prepend_safe(nth(4, lh), rem), privmap, ownmod, chk_types_p)
                elif (al_equal(hn, "mv-let") or al_equal(hn, "bind")):
                    _tok = (
                        xa_mod_chk_priv_quote(xa_mod_push_param_types(head(args), None), privmap, ownmod)
                        if (al_truthy(chk_types_p) and pairp(args))
                        else True
                    )
                    return xa_mod_chk_priv_loop_ex(cons(nth(1, args), xa_rev_prepend_safe(tail(tail(args)), rem)), privmap, ownmod, chk_types_p)
                elif al_equal(hn, "case"):
                    return xa_mod_chk_priv_loop_ex(cons(head(args), xa_mod_push_clause_bodies(tail(args), rem)), privmap, ownmod, chk_types_p)
                elif al_equal(hn, "__xa_setq"):
                    return xa_mod_chk_priv_loop_ex(cons(head(args), cons(nth(1, args), rem)), privmap, ownmod, chk_types_p)
                elif al_equal(hn, "__xa_uniq"):
                    return xa_mod_chk_priv_uniq(args, rem, privmap, ownmod, chk_types_p)
                else:
                    return xa_mod_chk_priv_loop_ex(cons(hd, xa_rev_prepend_safe(args, rem)), privmap, ownmod, chk_types_p)
            else:
                return xa_mod_chk_priv_loop_ex(cons(hd, xa_rev_prepend_safe(args, rem)), privmap, ownmod, chk_types_p)

# Rejects top-level `(export ...)` declarations that try to re-export a private module-qualified symbol (impl helpers
# and specializations included, through `xa-mod-priv-hit`).
def xa_mod_chk_export_priv(syms, privmap):
    if (syms is None):
        return True
    else:
        s = head(syms)
        _ok = (
            (
                lambda low:
                    (
                        raise_err(("Module error: cannot export private module symbol " + str(s)))
                        if (not (xa_mod_priv_hit(low, privmap) is None))
                        else True
                    )
            )(string_downcase(str(s)))
            if symbolp(s)
            else True
        )
        return xa_mod_chk_export_priv(tail(syms), privmap)

# Enforces module privacy across a `defun`'s parameter types/predicates, return type/refinement, and body under `ownmod`.
def xa_mod_chk_defun_priv_in_ex(f, privmap, ownmod, chk_types_p):
    fntps = (
        xa_str_list_to_avl(nth(2, xa_parse_fn_hdr(nth(1, f), "Function error")), None)
        if pairp(nth(1, f))
        else None
    )
    s0 = xa_mod_push_param_preds(nth(2, f), None)
    sig = xa_split_defun_sig(tail(tail(tail(f))))
    sp = (
        xa_split_ret_refinement_tp(nth(1, sig), None, None, fntps)
        if al_truthy(head(sig))
        else cons(None, None)
    )
    _tok = (
        (
            lambda ts0:
                (
                    lambda ts1:
                        xa_mod_chk_priv_quote(ts1, privmap, ownmod)
                )((cons(head(sp), ts0) if (al_truthy(head(sig)) and (not (head(sp) is None))) else ts0))
        )(xa_mod_push_param_types(nth(2, f), None))
        if al_truthy(chk_types_p)
        else True
    )
    s1 = (cons(tail(sp), s0) if (not (tail(sp) is None)) else s0)
    s2 = xa_rev_prepend_safe(nth(4, sig), s1)
    return xa_mod_chk_priv_loop_ex(s2, privmap, ownmod, chk_types_p)

# Scans expanded forms for `__xa_mod_priv_meta` and `__xa_mod_top` markers to recover `privmap` and `authcounts`.
def xa_mod_find_privmeta(forms, hasmeta, privmap, hasauth, authcounts):
    if (forms is None):
        return [hasmeta, privmap, hasauth, authcounts]
    else:
        f = head(forms)
        if (pairp(f) and symbolp(head(f))):
            hn = string_downcase(str(head(f)))
            if al_equal(hn, "__xa_mod_priv_meta"):
                npm = (nth(1, f) if (privmap is None) else privmap)
                nha = (hasauth if al_truthy(hasauth) else pairp(tail(tail(f))))
                nac = (nth(2, f) if ((authcounts is None) and pairp(tail(tail(f)))) else authcounts)
                return xa_mod_find_privmeta(tail(forms), True, npm, nha, nac)
            elif al_equal(hn, "__xa_mod_top"):
                return xa_mod_find_privmeta(tail(forms), True, privmap, hasauth, authcounts)
            else:
                return xa_mod_find_privmeta(tail(forms), hasmeta, privmap, hasauth, authcounts)
        else:
            return xa_mod_find_privmeta(tail(forms), hasmeta, privmap, hasauth, authcounts)

# Rejects definitions emitted inside `__xa_mod_top` whose names contain `/` (forged cross-module definitions): the
# definition or type name, the variant and field names a declaration derives definitions from
# (`xa-mod-chk-mtop-members`), and every name a trait, impl or `extern-c` binds (module flattening leaves its own
# trait and impl declarations unwrapped, so a wrapped one is macro output).
def xa_mod_chk_mtop_inner_def(inner):
    if (pairp(inner) and symbolp(head(inner)) and pairp(tail(inner))):
        hn = string_downcase(str(head(inner)))
        if (al_equal(hn, "defun") or
            al_equal(hn, "defun-local") or
            al_equal(hn, "def") or
            al_equal(hn, "def-") or
            al_equal(hn, "defmacro")):
            fn0 = xa_def_hdr_name(nth(1, inner))
            if (not (fn0 is None)):
                return xa_mod_check_no_slash_sym(fn0, hn)
            else:
                return True
        elif (al_equal(hn, "struct") or
            al_equal(hn, "defstruct") or
            al_equal(hn, "data") or
            al_equal(hn, "type")):
            hinfo = xa_parse_type_hdr(
                nth(1, inner),
                ("Data error" if al_equal(hn, "data") else ("Type error" if al_equal(hn, "type") else "Struct error"))
            )
            tname = nth(0, hinfo)
            if (string_find(tname, "/", 0) >= 0):
                raise RuntimeError(("Module error: identifier cannot contain '/': " + tname))
            else:
                return xa_mod_chk_mtop_members(hn, inner)
        elif al_truthy(xa_str_in(hn, "trait", "impl", "extern-c")):
            return xa_mod_chk_names_own(xa_mod_decl_names(hn, inner), None)
        else:
            return True
    else:
        return True

# The lowercase names declaration `f` (head `hn`) binds globally, in order: a trait's name (`""` when its header is
# malformed) and then its members (`xa-mod-trait-members`), an impl's methods, or an `extern-c` binding.
def xa_mod_decl_names(hn, f):
    a1 = (nth(1, f) if pairp(tail(f)) else None)
    if al_equal(hn, "trait"):
        return cons(
            (
                string_downcase(str(head(a1)))
                if (pairp(a1) and symbolp(head(a1)) and (not (head(a1) is None)))
                else ""
            ),
            reverse(xa_mod_trait_members((tail(tail(f)) if pairp(tail(f)) else None), None))
        )
    elif al_equal(hn, "impl"):
        return reverse(xa_mod_impl_members(tail(f), None))
    elif (symbolp(a1) and (not (a1 is None))):
        return [string_downcase(str(a1))]
    else:
        return None

# The lowercase member names trait body `ms` binds, onto `acc` (reversed): each required method `(m ...)`, default
# method `(def m ...)` and associated type `(:type Name ...)`; the `:super` clause names other traits and is skipped.
def xa_mod_trait_members(ms, acc):
    if (not pairp(ms)):
        return acc
    elif (al_truthy(xa_tr_super_kw_p(head(ms))) and pairp(tail(ms))):
        return xa_mod_trait_members(tail(tail(ms)), acc)
    else:
        m = head(ms)
        s = (None if (not pairp(m)) else (xa_nth_safe(1, m) if (al_truthy(xa_trmp_assoc_entry_p(m)) or al_truthy(xa_mod_trait_def_entry_p(m))) else head(m)))
        return xa_mod_trait_members(tail(ms), (cons(string_downcase(str(s)), acc) if (symbolp(s) and (not (s is None))) else acc))

# The lowercase names of the method definitions among impl entries `xs`, onto `acc` (reversed), each read as
# `xa-tr-impl-owner-loop` reads the first (whose module owns the impl).
def xa_mod_impl_members(xs, acc):
    if (not pairp(xs)):
        return acc
    else:
        x = head(xs)
        return xa_mod_impl_members(tail(xs), (
            cons(string_downcase(str(nth(1, x))), acc)
            if (pairp(x) and
                symbolp(head(x)) and
                (not (head(x) is None)) and
                al_truthy(xa_str_in(string_downcase(str(head(x))), "def", "defun", "def-", "defun-local")) and
                pairp(tail(x)) and
                symbolp(nth(1, x)) and
                (not (nth(1, x) is None)))
            else acc
        ))

# Rejects the first of `names` (lowercase binder names) that is no member of module `own`: a name carrying `/` must be
# `own/<member>`, so a top-level declaration (nil `own`) or one that macro output wraps binds `/`-free names only.
def xa_mod_chk_names_own(names, own):
    if (names is None):
        return True
    elif ((string_find(head(names), "/", 0) >= 0) and
        ((own is None) or (not al_equal(xa_tr_name_mod(head(names)), own)))):
        raise RuntimeError(("Module error: identifier cannot contain '/': " + head(names)))
    else:
        return xa_mod_chk_names_own(tail(names), own)

# The `xa-mod-chk-decl-members` check of a macro-generated declaration `f` (head `hn`, unqualified type) over the
# member names that are names under every struct reading (`xa-mod-gen-sure-fields`); the guard checks the rest.
def xa_mod_chk_mtop_members(hn, f):
    if al_equal(hn, "data"):
        return xa_mod_chk_variant_members(tail(tail(f)), "")
    elif al_equal(hn, "type"):
        return True
    else:
        return xa_mod_chk_no_slash_names(xa_mod_gen_sure_fields(tail(tail(f))))

# Reports whether `nm` is a generated XAO prelude-mangled name `__xam_p<digits>_...`, whose embedded `/` is
# internal mangling rather than a module qualifier.
def xa_mod_xam_mangled_p(nm):
    return (
        (
            (lambda c: (al_bool((c >= 48)) and al_bool((c <= 57))))(al_at(nm, 7))
            if al_equal(al_sub(nm, 0, 7), "__xam_p")
            else None
        )
        if (al_len(nm) >= 8)
        else None
    )

# Owning module of a definition the enforcement pass walks: the module prefix of a `mod/name` definition, or,
# for an impl helper the trait lowering generated under the shared global naming contract, the module whose
# `(impl ...)` wrote it, recorded by Pass B under `__xat_own:<helper>`.
def xa_mod_own_of_def(lowfn, hassl, privmap):
    if al_truthy(hassl):
        return xa_mod_priv_of_fn(lowfn)
    else:
        hit = (
            xa_avl_get(("__xat_own:" + lowfn), privmap)
            if (al_truthy(xa_tr_impl_helper_p(lowfn)) or al_truthy(xa_tr_bimpl_name_p(lowfn)))
            else None
        )
        if (hit is None):
            return None
        else:
            return tail(hit)

# Tests whether a name is one of the `__xat_impl_` helpers the trait lowering owns.
def xa_tr_impl_helper_p(nm):
    return (stringp(nm) and (al_bool((al_len(nm) >= 11)) and al_equal(al_sub(nm, 0, 11), "__xat_impl_")))

# Post-expansion module security pass stripping `__xa_mod_*` wrappers, enforcing privacy, and verifying
# authorized `/` defs (`chk-types-p` enables type-annotation privacy checks before type-alias expansion).
def xa_mod_enforce_loop(forms, privmap, hasauth, authcounts, chk_types_p, acc):
    if (forms is None):
        return reverse(acc)
    else:
        f = head(forms)
        if (pairp(f) and symbolp(head(f))):
            hn = string_downcase(str(head(f)))
            if al_equal(hn, "__xa_mod_priv_meta"):
                return xa_mod_enforce_loop(tail(forms), privmap, hasauth, authcounts, chk_types_p, acc)
            elif al_equal(hn, "__xa_type_meta"):
                return xa_mod_enforce_loop(tail(forms), privmap, hasauth, authcounts, chk_types_p, cons(f, acc))
            elif al_equal(hn, "__xa_mod_top"):
                ownmod = nth(1, f)
                inner = nth(2, f)
                _ns = xa_mod_chk_mtop_inner_def(inner)
                _ok = xa_mod_chk_priv_loop_ex([inner], privmap, ownmod, chk_types_p)
                return xa_mod_enforce_loop(tail(forms), privmap, hasauth, authcounts, chk_types_p, cons(inner, acc))
            elif (al_equal(hn, "defun") or
                al_equal(hn, "defun-local") or
                al_equal(hn, "def") or
                al_equal(hn, "def-")):
                fn0 = (xa_def_hdr_name(nth(1, f)) if pairp(tail(f)) else None)
                if ((not (fn0 is None)) and pairp(tail(tail(f)))):
                    lowfn = string_downcase(str(fn0))
                    is_xamp = xa_mod_xam_mangled_p(lowfn)
                    hassl = (al_bool((not al_truthy(is_xamp))) and al_bool((string_find(lowfn, "/", 0) >= 0)))
                    cr = (
                        xa_mod_ac_consume(("fn:" + lowfn), authcounts)
                        if (al_truthy(hassl) and al_truthy(hasauth))
                        else cons(True, authcounts)
                    )
                    _auth = (
                        raise_err(("Module error: identifier cannot contain '/': " + str(fn0)))
                        if (head(cr) is None)
                        else True
                    )
                    ownmod = xa_mod_own_of_def(lowfn, hassl, privmap)
                    _ok = xa_mod_chk_defun_priv_in_ex(f, privmap, ownmod, chk_types_p)
                    nf = (
                        cons(sym("defun-local"), tail(f))
                        if ((al_equal(hn, "defun") or al_equal(hn, "def")) and
                            (not (xa_mod_priv_hit(lowfn, privmap) is None)))
                        else f
                    )
                    return xa_mod_enforce_loop(tail(forms), privmap, hasauth, tail(cr), chk_types_p, cons(nf, acc))
                else:
                    _ok = xa_mod_chk_priv_loop_ex([f], privmap, None, chk_types_p)
                    return xa_mod_enforce_loop(tail(forms), privmap, hasauth, authcounts, chk_types_p, cons(f, acc))
            elif al_equal(hn, "defmacro"):
                if (pairp(tail(f)) and symbolp(nth(1, f))):
                    lowfn = string_downcase(str(nth(1, f)))
                    is_xamp = xa_mod_xam_mangled_p(lowfn)
                    hassl = (al_bool((not al_truthy(is_xamp))) and al_bool((string_find(lowfn, "/", 0) >= 0)))
                    cr = (
                        xa_mod_ac_consume(("mac:" + lowfn), authcounts)
                        if (al_truthy(hassl) and al_truthy(hasauth))
                        else cons(True, authcounts)
                    )
                    _auth = (
                        raise_err(("Module error: identifier cannot contain '/': " + str(nth(1, f))))
                        if (head(cr) is None)
                        else True
                    )
                    ownmod = (xa_mod_priv_of_fn(lowfn) if al_truthy(hassl) else None)
                    _ok = xa_mod_chk_priv_loop_ex(tail(tail(tail(f))), privmap, ownmod, chk_types_p)
                    return xa_mod_enforce_loop(tail(forms), privmap, hasauth, tail(cr), chk_types_p, cons(f, acc))
                else:
                    _ok = xa_mod_chk_priv_loop_ex([f], privmap, None, chk_types_p)
                    return xa_mod_enforce_loop(tail(forms), privmap, hasauth, authcounts, chk_types_p, cons(f, acc))
            elif (al_equal(hn, "struct") or
                al_equal(hn, "defstruct") or
                al_equal(hn, "data") or
                al_equal(hn, "type")):
                if pairp(tail(f)):
                    hinfo = xa_parse_type_hdr(
                        nth(1, f),
                        ("Data error" if al_equal(hn, "data") else ("Type error" if al_equal(hn, "type") else "Struct error"))
                    )
                    tname = nth(0, hinfo)
                    hassl = al_bool((string_find(tname, "/", 0) >= 0))
                    cr = (
                        xa_mod_ac_consume(("typ:" + tname), authcounts)
                        if (al_truthy(hassl) and al_truthy(hasauth))
                        else cons(True, authcounts)
                    )
                    _auth = (
                        raise_err(("Module error: identifier cannot contain '/': " + tname))
                        if (head(cr) is None)
                        else True
                    )
                    ownmod = (xa_mod_priv_of_fn(tname) if al_truthy(hassl) else None)
                    _ok = xa_mod_chk_priv_loop_ex(tail(tail(f)), privmap, ownmod, chk_types_p)
                    return xa_mod_enforce_loop(tail(forms), privmap, hasauth, tail(cr), chk_types_p, cons(f, acc))
                else:
                    _ok = xa_mod_chk_priv_loop_ex([f], privmap, None, chk_types_p)
                    return xa_mod_enforce_loop(tail(forms), privmap, hasauth, authcounts, chk_types_p, cons(f, acc))
            elif al_equal(hn, "export"):
                _ok = xa_mod_chk_export_priv(tail(f), privmap)
                return xa_mod_enforce_loop(tail(forms), privmap, hasauth, authcounts, chk_types_p, cons(f, acc))
            elif al_truthy(xa_str_in(hn, "trait", "impl", "extern-c")):
                names = xa_mod_decl_names(hn, f)
                own = (None if ((names is None) or al_equal(hn, "extern-c")) else xa_tr_name_mod(head(names)))
                _m = xa_mod_chk_names_own(names, own)
                cr = (
                    xa_mod_ac_consume((("trt:" + head(names)) if al_equal(hn, "trait") else ("imp:" + own)), authcounts)
                    if (al_truthy(own) and al_truthy(hasauth))
                    else cons(True, authcounts)
                )
                _auth = (
                    True
                    if al_truthy(head(cr))
                    else raise_err(("Module error: identifier cannot contain '/': " + head(names)))
                )
                _ok = xa_mod_chk_priv_loop_ex([f], privmap, own, chk_types_p)
                return xa_mod_enforce_loop(tail(forms), privmap, hasauth, tail(cr), chk_types_p, cons(f, acc))
            elif al_truthy(xa_str_in(hn, "__xa_struct_meta", "__xa_data_meta", "__xa_newtype_meta")):
                if (al_truthy(hasauth) and
                    pairp(tail(f)) and
                    stringp(nth(1, f)) and
                    (xa_trdyn_name_p(nth(1, f)) is None)):
                    tname = nth(1, f)
                    if (string_find(tname, "/", 0) >= 0):
                        cr = xa_mod_ac_consume(("typ:" + tname), authcounts)
                        _auth = (
                            raise_err(("Module error: identifier cannot contain '/': " + tname))
                            if (head(cr) is None)
                            else True
                        )
                        ehit = xa_avl_get(("exp:" + tname), tail(cr))
                        ac2 = (tail(cr) if (ehit is None) else xa_mod_ac_inc_list(tail(ehit), tail(cr)))
                        return xa_mod_enforce_loop(tail(forms), privmap, hasauth, ac2, chk_types_p, cons(f, acc))
                    else:
                        return xa_mod_enforce_loop(tail(forms), privmap, hasauth, authcounts, chk_types_p, cons(f, acc))
                else:
                    return xa_mod_enforce_loop(tail(forms), privmap, hasauth, authcounts, chk_types_p, cons(f, acc))
            else:
                _ok = xa_mod_chk_priv_loop_ex([f], privmap, None, chk_types_p)
                return xa_mod_enforce_loop(tail(forms), privmap, hasauth, authcounts, chk_types_p, cons(f, acc))
        else:
            _ok = xa_mod_chk_priv_loop_ex([f], privmap, None, chk_types_p)
            return xa_mod_enforce_loop(tail(forms), privmap, hasauth, authcounts, chk_types_p, cons(f, acc))

# Entry point running post-expansion module privacy and authorization enforcement with explicit `chk-types-p`.
def xa_mod_enforce_privs_opts(forms, chk_types_p):
    mr = xa_mod_find_privmeta(forms, None, None, None, None)
    if (nth(0, mr) is None):
        return forms
    else:
        _gc = xa_mod_chk_gen_collisions(forms, None)
        return xa_mod_enforce_loop(forms, nth(1, mr), nth(2, mr), nth(3, mr), chk_types_p, None)

# Generated-name collision guard. Macro output in a `__xa_mod_top` wrapper defines global names (by design), so a
# same-named definition with a different form from another scope (a module, or top-level code) would silently rebind
# the first scope's calls; such a pair is rejected. Tracked: every `/`-free `def`/`def-`/`defun`/`defun-local` name
# and every helper a `/`-free `struct`/`defstruct`/`data` declaration generates. One scope may repeat a name (last
# wins) until a second scope binds it; from then on every definition of it, from any scope, must be equivalent. Every
# declaration's member names are checked for a forged `/` too (`xa-mod-chk-decl-members`).
def xa_mod_chk_gen_collisions(forms, seen):
    units = xa_mod_gen_units(xa_mod_gen_own_all(None, forms, None), None)
    return xa_mod_gen_scan(units, units, seen, None, xa_mod_gen_decls(forms, None))

# Prepends `(own . x)` for every form x of `xs` (in order) onto `rest`.
def xa_mod_gen_own_all(own, xs, rest):
    return xa_append_fast(xa_mod_gen_own_rev(own, xs, None), rest)

# `(own . x)` for each form x of `xs`, preserving order.
def xa_mod_gen_own_rev(own, xs, acc):
    if pairp(xs):
        return xa_mod_gen_own_rev(own, tail(xs), cons(cons(own, head(xs)), acc))
    else:
        return reverse(acc)

# Lowercase head of a top-level form with at least one argument, or "".
def xa_mod_gen_head(f):
    if (pairp(f) and symbolp(head(f)) and (not (head(f) is None)) and pairp(tail(f))):
        return string_downcase(str(head(f)))
    else:
        return ""

# The `(own . form)` units of the work list `stk`, in order: a `progn` body is spliced under its owner and the form of
# a `(__xa_mod_top mod form)` wrapper belongs to module `mod` (nil owns top-level code).
def xa_mod_gen_units(stk, acc):
    if (stk is None):
        return reverse(acc)
    else:
        u = head(stk)
        f = tail(u)
        hn = xa_mod_gen_head(f)
        if (al_equal(hn, "__xa_mod_top") and pairp(tail(tail(f)))):
            return xa_mod_gen_units(cons(cons(nth(1, f), nth(2, f)), tail(stk)), acc)
        elif (al_equal(hn, "progn") and al_truthy(xa_proper_list_p(f))):
            return xa_mod_gen_units(xa_mod_gen_own_all(head(u), tail(f), tail(stk)), acc)
        else:
            return xa_mod_gen_units(tail(stk), cons(u, acc))

# Lowercase header name of a definition or type declaration `f`, or "" when it has none.
def xa_mod_gen_hdr_str(f):
    nm0 = xa_def_hdr_name(nth(1, f))
    if (symbolp(nm0) and (not (nm0 is None))):
        return string_downcase(str(nm0))
    else:
        return ""

# Folds the guard over `rest`, a suffix of `units`; `seen` and `pins` as in `xa-mod-gen-note`, `decls` the declared
# types of `xa-mod-gen-decls`.
def xa_mod_gen_scan(rest, units, seen, pins, decls):
    if (rest is None):
        return True
    else:
        own = head(head(rest))
        f = tail(head(rest))
        hn = xa_mod_gen_head(f)
        r = ((
            lambda nm:
                (
                    cons(seen, pins)
                    if (al_equal(nm, "") or (string_find(nm, "/", 0) >= 0))
                    else xa_mod_gen_note(nm, own, cons((sym("def") if al_truthy(xa_str_in(hn, "def", "defun")) else sym("def-")), tail(f)), units, seen, pins, decls)
                )
        )(xa_mod_gen_hdr_str(f)) if al_truthy(xa_str_in(hn, "def", "def-", "defun", "defun-local")) else ((
            lambda _m:
                xa_mod_gen_note_all(xa_mod_gen_decl_names(hn, f, decls), own, [sym("__xa_gen_decl"), cons((sym("data") if al_equal(hn, "data") else sym("struct")), tail(f))], units, seen, pins, decls)
        )(xa_mod_chk_decl_members(hn, f, decls)) if al_truthy(xa_str_in(hn, "struct", "defstruct", "data")) else cons(seen, pins)))
        return xa_mod_gen_scan(tail(rest), units, head(r), tail(r), decls)

# `xa-mod-gen-note` for each of `names` with one shared `form`; returns `(seen . pins)`.
def xa_mod_gen_note_all(names, own, form, units, seen, pins, decls):
    if (names is None):
        return cons(seen, pins)
    else:
        r = xa_mod_gen_note(head(names), own, form, units, seen, pins, decls)
        return xa_mod_gen_note_all(tail(names), own, form, units, head(r), tail(r), decls)

# Records definition `form` of global name `nm` from scope `own` (a module name, nil for top-level code); returns
# `(seen . pins)`. `seen` maps a name to `(first-own shared other-own form)`: while one scope owns the name it may
# redefine it (last wins); an equivalent definition from another scope makes the name shared, and from then on every
# definition from any scope must stay equivalent. Anything else raises, naming a scope other than `own`. `pins` is nil
# until a comparison first needs `(list (xa-mod-gen-pins units nil decls))`.
def xa_mod_gen_note(nm, own, form, units, seen, pins, decls):
    hit = xa_avl_get(nm, seen)
    if (hit is None):
        return cons(xa_avl_put(nm, [own, None, None, form], seen), pins)
    elif ((nth(1, tail(hit)) is None) and al_equal(own, nth(0, tail(hit)))):
        return cons(xa_avl_put(nm, [own, None, None, form], seen), pins)
    else:
        e = tail(hit)
        pins1 = (
            pins
            if ((not (pins is None)) or al_equal(nth(3, e), form))
            else [xa_mod_gen_pins(units, None, decls)]
        )
        if al_truthy(xa_mod_gen_same_p(nth(3, e), form, head(pins1))):
            return cons(
                (seen if al_truthy(nth(1, e)) else xa_avl_put(nm, [nth(0, e), True, own, nth(3, e)], seen)),
                pins1
            )
        else:
            raise RuntimeError(("Module error: generated definition `" + nm + "` in " + xa_mod_gen_scope(own) + " conflicts with the one in " + xa_mod_gen_scope((nth(2, e) if (al_truthy(nth(1, e)) and al_equal(own, nth(0, e))) else nth(0, e))) + " (macro-generated definition names are global; give each expansion a distinct name)"))

# Diagnostic name of a definition scope: `module NAME`, or `top-level code` for nil.
def xa_mod_gen_scope(own):
    if (own is None):
        return "top-level code"
    else:
        return ("module " + str(own))

# The global helper names (lowercase) a `/`-free struct/defstruct (`hn`) or data declaration `f` generates; nil for a
# qualified or unnamed one. `decls` as in `xa-mod-gen-sfields`.
def xa_mod_gen_decl_names(hn, f, decls):
    nm = xa_mod_gen_hdr_str(f)
    if (al_equal(nm, "") or (string_find(nm, "/", 0) >= 0)):
        return None
    elif al_equal(hn, "data"):
        return xa_mod_gen_variant_names(tail(tail(f)), [(nm + "-p")])
    else:
        return xa_mres_field_names(
            nm,
            xa_mod_gen_sfields(nth(1, f), tail(tail(f)), decls),
            [("make-" + nm), (nm + "-p")]
        )

# Field specs of struct specs `r2` (header `hdr`), read as `xa-mac-struct-fields-in-with` does: a lone list spec
# `(a X)`, or `(a X (pred ...))` with an inline refinement, is the typed field `a` when X is surely a type
# (`xa-mod-gen-sure-type-p`, with the declared types `decls`); otherwise it may be the old-syntax field list `a X ...`,
# decided later against the type table, whose names include the typed reading's, so its elements are returned.
def xa_mod_gen_sfields(hdr, r2, decls):
    f0 = (head(r2) if (pairp(r2) and (tail(r2) is None)) else None)
    if (not pairp(f0)):
        return r2
    elif (symbolp(head(f0)) and
        pairp(tail(f0)) and
        al_truthy(xa_ref_field_tail_ok_p(tail(tail(f0)))) and
        al_truthy(xa_mod_gen_sure_type_p(nth(1, f0), hdr, decls))):
        return r2
    else:
        return f0

# Whether field type `x` is a type to the struct reader whatever else the program declares: a type application
# `(C ...)`, a `/`-qualified name, a `!` name (a unique container or an effect), a builtin type the reader takes bare
# (`xa-mod-gen-builtin-type-p`), a declared type of `decls` or one of header `hdr`'s type parameters.
def xa_mod_gen_sure_type_p(x, hdr, decls):
    if pairp(x):
        return ((xa_proper_list_p(x) if (not (head(x) is None)) else None) if symbolp(head(x)) else None)
    elif (symbolp(x) and (not (x is None))):
        s = string_downcase(str(x))
        return (
            True
            if (string_find(s, "/", 0) >= 0)
            else (
                True
                if ((al_len(s) > 1) and al_equal(al_at(s, 0), 33))
                else al_or(
                    xa_mod_gen_builtin_type_p(s),
                    lambda: (
                        True
                        if (not (xa_avl_get(s, decls) is None))
                        else (xa_mod_gen_sym_in_p(s, tail(hdr)) if pairp(hdr) else None)
                    )
                )
            )
        )
    else:
        return None

# Builtin type names the struct reader takes as a bare field type: every primitive name (`xa-prim-type-name-p`, with
# `num` and `number`, types even when a declaration shadows them) but the keywords `xa-is-type-expr-loop` refuses.
def xa_mod_gen_builtin_type_p(s):
    return (
        al_bool((not al_truthy(xa_str_in(
            s,
            "values",
            "struct",
            "data",
            "type",
            "module",
            "import",
            "t",
            "nil",
            "_",
            "?",
            "or",
            "tuple"
        ))))
        if al_truthy(xa_prim_type_name_p(s))
        else None
    )

# The lowercase names (a set) of the struct, defstruct, data and type declarations the struct reader knows as declared
# types: each written directly at top level or as the form of a `(__xa_mod_top mod form)` wrapper, whose headers
# `xa-mac-collect-hdrs` registers (a `progn` body is not registered, so its types stay unknown to the reader).
def xa_mod_gen_decls(forms, acc):
    if (not pairp(forms)):
        return acc
    else:
        f0 = head(forms)
        f = (
            nth(2, f0)
            if (al_equal(xa_mod_gen_head(f0), "__xa_mod_top") and pairp(tail(tail(f0))))
            else f0
        )
        decl_p = (
            (
                (
                    xa_str_in(string_downcase(str(head(f))), "struct", "defstruct", "data", "type")
                    if pairp(tail(f))
                    else None
                )
                if symbolp(head(f))
                else None
            )
            if pairp(f)
            else None
        )
        nm = (xa_mod_gen_hdr_str(f) if al_truthy(decl_p) else "")
        return xa_mod_gen_decls(tail(forms), (acc if al_equal(nm, "") else xa_avl_put(nm, True, acc)))

# Rejects a forged `/` in a member name of struct/defstruct/data declaration `f` (head `hn`), whose generated
# constructor, predicate or accessor would define another module's qualified function: every struct field (read with
# `decls`, `xa-mod-gen-sfields`) and variant field must be `/`-free under any type name, and every variant too under an
# unqualified type; a module's own flattened `(data m/T m/V ...)` keeps each variant under its type's prefix `m/`.
def xa_mod_chk_decl_members(hn, f, decls):
    nm = xa_mod_gen_hdr_str(f)
    sl = xa_mod_last_slash(nm, 0, -1)
    if al_equal(hn, "data"):
        return xa_mod_chk_variant_members(tail(tail(f)), ("" if (sl < 0) else al_sub(nm, 0, (sl + 1))))
    else:
        return xa_mod_chk_no_slash_names(xa_mod_gen_sfields(nth(1, f), tail(tail(f)), decls))

# Checks data variants `vars` for `xa-mod-chk-decl-members`: a variant name may carry `/` only inside the prefix `pfx`
# of its qualified type (empty for an unqualified type), and a variant field never.
def xa_mod_chk_variant_members(vars, pfx):
    if (not pairp(vars)):
        return True
    else:
        v = head(vars)
        vs = (head(v) if pairp(v) else v)
        vn = (string_downcase(str(vs)) if (symbolp(vs) and (not (vs is None))) else "")
        own_p = (
            al_bool((al_len(pfx) > 0)) and
            (al_bool((al_len(vn) >= al_len(pfx))) and al_equal(al_sub(vn, 0, al_len(pfx)), pfx))
        )
        _vn = (
            raise_err(("Module error: identifier cannot contain '/': " + str(vs)))
            if (string_find(vn, "/", (al_len(pfx) if al_truthy(own_p) else 0)) >= 0)
            else True
        )
        _vf = (xa_mod_chk_no_slash_names(tail(v)) if pairp(v) else True)
        return xa_mod_chk_variant_members(tail(vars), pfx)

# Rejects a `/` in the name of any field spec of `specs` (a bare name or `(name T ...)`).
def xa_mod_chk_no_slash_names(specs):
    if (not pairp(specs)):
        return True
    else:
        fs = xa_mac_field_name(head(specs))
        _ok = (
            raise_err(("Module error: identifier cannot contain '/': " + str(fs)))
            if (symbolp(fs) and (not (fs is None)) and (string_find(str(fs), "/", 0) >= 0))
            else True
        )
        return xa_mod_chk_no_slash_names(tail(specs))

# The field specs of struct specs `r2` that name a field however the reader takes a lone list spec: a lone `(a X)` or
# `(a X (pred ...))` gives only `a` (X is a field only when it is no type, so then it carries no `/`, and only the
# declared-type-aware guard can tell a refinement from a field); every other spec list is all fields.
def xa_mod_gen_sure_fields(r2):
    f0 = (head(r2) if (pairp(r2) and (tail(r2) is None)) else None)
    if (not pairp(f0)):
        return r2
    elif (symbolp(head(f0)) and pairp(tail(f0)) and al_truthy(xa_ref_field_tail_ok_p(tail(tail(f0))))):
        return [head(f0)]
    else:
        return f0

# Whether some symbol of list `xs` has the lowercase name `s`.
def xa_mod_gen_sym_in_p(s, xs):
    if (not pairp(xs)):
        return None
    elif (symbolp(head(xs)) and (not (head(xs) is None)) and al_equal(string_downcase(str(head(xs))), s)):
        return True
    else:
        return xa_mod_gen_sym_in_p(s, tail(xs))

# The `/`-free constructor, predicate and field accessor names of data variants `vars`, onto `acc`.
def xa_mod_gen_variant_names(vars, acc):
    if (not pairp(vars)):
        return acc
    else:
        v = head(vars)
        vs = (head(v) if pairp(v) else v)
        vn = (string_downcase(str(vs)) if (symbolp(vs) and (not (vs is None))) else "")
        return xa_mod_gen_variant_names(tail(vars), (acc if (al_equal(vn, "") or (string_find(vn, "/", 0) >= 0)) else (xa_mres_vfield_names(vn, tail(v), cons(vn, cons((vn + "-p"), acc))) if pairp(v) else cons(vn, cons((vn + "-p"), acc)))))

# True when generated definitions `a` and `b` are equal up to a consistent renaming of the gensym ids (`__mg_<id>_`) of
# their local names, so two expansions of one hygienic macro match. A gensym in `pins` (it names a global or is used as
# data somewhere) must match exactly: copies that call their own expansion's hidden helper, or compare against their
# own expansion's quoted tag, never compare equal.
def xa_mod_gen_same_p(a, b, pins):
    return (
        True
        if al_equal(a, b)
        else xa_mpm_tokens_eq(
            xa_mod_gen_canon([a], None, None, 0, pins),
            xa_mod_gen_canon([b], None, None, 0, pins)
        )
    )

# `xa-mpm-canon-loop` keeping every symbol of `pins` (lowercase names) as a plain symbol.
def xa_mod_gen_canon(stk, acc, idmap, nid, pins):
    if (stk is None):
        return acc
    else:
        x = head(stk)
        rem = tail(stk)
        if (x is None):
            return xa_mod_gen_canon(rem, cons(cons("n", None), acc), idmap, nid, pins)
        elif symbolp(x):
            s = str(x)
            ls = string_downcase(s)
            sp = (xa_mpm_mg_span(ls) if (xa_avl_get(ls, pins) is None) else None)
            if (sp is None):
                return xa_mod_gen_canon(rem, cons(cons("s", s), acc), idmap, nid, pins)
            else:
                id = al_sub(s, (head(sp) + 5), tail(sp))
                hit = xa_avl_get(id, idmap)
                k = (nid if (hit is None) else tail(hit))
                return xa_mod_gen_canon(rem, cons(cons("g", (al_sub(s, 0, head(sp)) + "__mg_c" + str(k) + al_sub(s, tail(sp), al_len(s)))), acc), (xa_avl_put(id, k, idmap) if (hit is None) else idmap), ((nid + 1) if (hit is None) else nid), pins)
        elif pairp(x):
            return xa_mod_gen_canon(cons(head(x), cons(tail(x), rem)), cons(cons("p", None), acc), idmap, nid, pins)
        elif vecp(x):
            return xa_mod_gen_canon(xa_umac_push_vec(x, 0, al_len(x), rem), cons(cons("v", al_len(x)), acc), idmap, nid, pins)
        else:
            return xa_mod_gen_canon(rem, cons(cons("a", x), acc), idmap, nid, pins)

# The gensym-bearing (`__mg_`) names (lowercase set) that `xa-mod-gen-same-p` must compare exactly, over the top-level
# `units`: global names (definition names, struct/data type and helper names, read with the declared types `decls`)
# and every gensym used as data (`xa-mod-gen-pin-walk`); in any other top-level form, every gensym. What is left is a
# gensym used only as a local name inside one definition, whose consistent renaming keeps the definition's meaning.
def xa_mod_gen_pins(units, acc, decls):
    if (units is None):
        return acc
    else:
        f = tail(head(units))
        hn = xa_mod_gen_head(f)
        return xa_mod_gen_pins(tail(units), (xa_mod_gen_pin_walk([cons(f, None)], xa_mod_gen_pin_strs([xa_mod_gen_hdr_str(f)], acc)) if al_truthy(xa_str_in(hn, "def", "def-", "defun", "defun-local")) else (xa_mod_gen_pin_walk([cons(f, None)], xa_mod_gen_pin_strs(cons(xa_mod_gen_hdr_str(f), xa_mod_gen_decl_names(hn, f, decls)), acc)) if al_truthy(xa_str_in(hn, "struct", "defstruct", "data")) else xa_mod_gen_pin_walk([cons(f, True)], acc))), decls)

# Adds each gensym-bearing name of `strs` to the set `acc`.
def xa_mod_gen_pin_strs(strs, acc):
    if (strs is None):
        return acc
    elif (string_find(head(strs), "__mg_", 0) >= 0):
        return xa_mod_gen_pin_strs(tail(strs), xa_avl_put(head(strs), True, acc))
    else:
        return xa_mod_gen_pin_strs(tail(strs), acc)

# Adds to the set `acc` the lowercase name of every gensym-bearing symbol of the work list `stk` of `(x . data)` items
# that sits in a data position (`data` non-nil): under `quote`, in a vector literal (a raw vector or its `__xa_vec_lit`
# form), among `case` keys, as the key of a `(record ...)` / `(!record ...)` field (a map key), or inside a
# `quasiquote` template, whose depth `data` counts so an evaluated `,x` / `,@x` hole stays code.
def xa_mod_gen_pin_walk(stk, acc):
    if (stk is None):
        return acc
    else:
        x = head(head(stk))
        d = tail(head(stk))
        rem = tail(stk)
        hn = (
            string_downcase(str(head(x)))
            if (pairp(x) and symbolp(head(x)) and (not (head(x) is None)))
            else ""
        )
        if (symbolp(x) and (not (x is None))):
            return xa_mod_gen_pin_walk(rem, (xa_mod_gen_pin_strs([string_downcase(str(x))], acc) if al_truthy(d) else acc))
        elif al_truthy(xa_str_in(hn, "quote", "__xa_vec_lit")):
            return xa_mod_gen_pin_walk(cons(cons(tail(x), True), rem), acc)
        elif al_equal(hn, "quasiquote"):
            return xa_mod_gen_pin_walk(cons(cons(tail(x), (1 if (d is None) else (True if al_eq(d, True) else (d + 1)))), rem), acc)
        elif (al_truthy(xa_str_in(hn, "unquote", "unquote-splicing")) and numberp(d)):
            return xa_mod_gen_pin_walk(cons(cons(tail(x), ((d - 1) if (d > 1) else None)), rem), acc)
        elif (al_equal(hn, "case") and pairp(tail(x))):
            return xa_mod_gen_pin_walk(cons(cons(nth(1, x), d), xa_mod_gen_pin_clauses(tail(tail(x)), d, rem)), acc)
        elif al_truthy(xa_str_in(hn, "record", "!record")):
            return xa_mod_gen_pin_walk(xa_mod_gen_pin_rec(tail(x), d, rem), acc)
        elif pairp(x):
            return xa_mod_gen_pin_walk(cons(cons(head(x), d), cons(cons(tail(x), d), rem)), acc)
        elif vecp(x):
            return xa_mod_gen_pin_walk(xa_mod_gen_pin_vec(x, 0, al_len(x), rem), acc)
        else:
            return xa_mod_gen_pin_walk(rem, acc)

# Pushes the items `its` of a record type onto `rem` for `xa-mod-gen-pin-walk`: each field's key as data, the rest of
# the field (`:opt` and its type) and every other item (`&open` and a row variable) as `d`.
def xa_mod_gen_pin_rec(its, d, rem):
    if (not pairp(its)):
        return cons(cons(its, d), rem)
    elif pairp(head(its)):
        return xa_mod_gen_pin_rec(tail(its), d, cons(cons(head(head(its)), True), cons(cons(tail(head(its)), d), rem)))
    else:
        return xa_mod_gen_pin_rec(tail(its), d, cons(cons(head(its), d), rem))

# Pushes the elements of vector `v` from index `i` onto `rem` as data items.
def xa_mod_gen_pin_vec(v, i, n, rem):
    if (i >= n):
        return rem
    else:
        return xa_mod_gen_pin_vec(v, (i + 1), n, cons(cons(al_at(v, i), True), rem))

# Pushes the `case` clauses `cls` onto `rem` for `xa-mod-gen-pin-walk`: each clause's keys as data, its body as `d`.
def xa_mod_gen_pin_clauses(cls, d, rem):
    if (not pairp(cls)):
        return cons(cons(cls, d), rem)
    elif pairp(head(cls)):
        return xa_mod_gen_pin_clauses(tail(cls), d, cons(cons(head(head(cls)), True), cons(cons(tail(head(cls)), d), rem)))
    else:
        return xa_mod_gen_pin_clauses(tail(cls), d, cons(cons(head(cls), d), rem))

# Non-stripping pre-pass checking module privacy and `authcounts` before alias expansion or between macro waves.
def xa_mod_chk_privs_pre(forms):
    mr = xa_mod_find_privmeta(forms, None, None, None, None)
    if (nth(0, mr) is None):
        return True
    else:
        _ok = xa_mod_enforce_loop(forms, nth(1, mr), nth(2, mr), nth(3, mr), True, None)
        return True

# Entry point running post-expansion module privacy and authorization enforcement whenever module metadata is present.
def xa_mod_enforce_privs(forms):
    return xa_mod_enforce_privs_opts(forms, True)

# Extracts the function name symbol from either a plain symbol or a generic `(name tp1 ...)` header.
def xa_def_hdr_name(hdr):
    if symbolp(hdr):
        return hdr
    elif (pairp(hdr) and symbolp(head(hdr))):
        return head(hdr)
    else:
        return None

# Fast-path scan checking whether top-level forms or XIF metas contain any `(type ...)` alias definitions.
def xa_ta_has_alias_p(forms, ifm):
    if pairp(forms):
        f = head(forms)
        if (pairp(f) and symbolp(head(f)) and al_equal(string_downcase(str(head(f))), "type")):
            return True
        else:
            return xa_ta_has_alias_p(tail(forms), ifm)
    elif pairp(ifm):
        m = head(ifm)
        if (pairp(m) and symbolp(head(m)) and al_equal(string_downcase(str(head(m))), "__xa_type_meta")):
            return True
        else:
            return xa_ta_has_alias_p(None, tail(ifm))
    else:
        return None

# Collects lowercased `struct`/`defstruct`/`data` and XIF meta type names with arities to detect alias collisions.
def xa_ta_collect_sd_loop(forms, acc):
    if (forms is None):
        return acc
    else:
        f = head(forms)
        if (pairp(f) and symbolp(head(f)) and pairp(tail(f))):
            hn = string_downcase(str(head(f)))
            if (al_equal(hn, "struct") or al_equal(hn, "defstruct") or al_equal(hn, "data")):
                hinfo = xa_parse_type_hdr(nth(1, f), ("Data error" if al_equal(hn, "data") else "Struct error"))
                return xa_ta_collect_sd_loop(tail(forms), xa_ta_sd_mark_nt(nth(0, hinfo), xa_nt_carrier_p(f), xa_avl_put(nth(0, hinfo), nth(1, hinfo), acc)))
            elif al_truthy(xa_nt_meta_form_p(f)):
                return xa_ta_collect_sd_loop(tail(forms), xa_ta_sd_mark_nt(nth(1, f), True, xa_avl_put(nth(1, f), nth(2, f), acc)))
            elif (al_equal(hn, "__xa_struct_meta") or al_equal(hn, "__xa_data_meta")):
                nt = (nth(4, f) if (pairp(tail(tail(tail(tail(f))))) and numberp(nth(4, f))) else 0)
                return xa_ta_collect_sd_loop(tail(forms), xa_avl_put(nth(1, f), nt, acc))
            else:
                return xa_ta_collect_sd_loop(tail(forms), acc)
        else:
            return xa_ta_collect_sd_loop(tail(forms), acc)

# Adds newtype name `nm` (when `nt-p`, for a carrier struct or a newtype record) to the reserved ` ?nts` name set of
# `sdmap`, which tells `xa-ta-rw-type` a newtype from a declared struct; `xa-ta-put-decls` skips the key.
def xa_ta_sd_mark_nt(nm, nt_p, sdmap):
    if al_truthy(nt_p):
        return xa_avl_put(" ?nts", xa_avl_put(nm, True, xa_sb_get_val(" ?nts", sdmap)), sdmap)
    else:
        return sdmap

# Validates that a `__xa_type_meta` type-parameter list is a proper list of distinct non-reserved strings.
# An `!e` entry is an EFFECT parameter and is accepted under the same rules a `(type (Handler !e) ...)`
# header parses, so a cross-unit effect-parameterized alias survives XIF/XAO interface validation.
def xa_ta_valid_tparams_p(tps, seen):
    if (tps is None):
        return True
    elif (pairp(tps) is None):
        return None
    else:
        p = head(tps)
        if (stringp(p) is None):
            return None
        else:
            low = string_downcase(p)
            if (al_equal(al_len(p), 0) or (string_find(p, "/", 0) >= 0)):
                return None
            elif al_equal(al_at(p, 0), 33):
                en = (al_sub(low, 1, al_len(low)) if (al_len(low) > 1) else "")
                if (al_equal(al_len(en), 0) or
                    al_equal(en, "pure") or
                    al_truthy(xa_cap_name_valid_p(en)) or
                    al_truthy(xa_type_fbip_base_p(en)) or
                    (not (xa_sb_has_p(low, seen) is None))):
                    return None
                else:
                    return xa_ta_valid_tparams_p(tail(tps), xa_avl_put(low, True, seen))
            elif al_truthy(xa_prim_type_name_p(low)):
                return None
            elif (not (xa_sb_has_p(low, seen) is None)):
                return None
            else:
                return xa_ta_valid_tparams_p(tail(tps), xa_avl_put(low, True, seen))

# Validates the shape and invariants of an `(__xa_type_meta name arity tparams target [refined])` XIF record.
# The optional 6th slot is the Wave-T12 refined-alias marker and may only be `t`: XIF1 carries an alias
# TARGET but not its refinement predicate, so the marker is what lets an importing unit fail closed.
def xa_ta_valid_meta_p(m):
    return (
        (
            (
                (
                    (
                        (
                            lambda nm, ar, tps:
                                (
                                    (
                                        (
                                            (
                                                (
                                                    (
                                                        (
                                                            (al_equal(xa_list_len(tps), ar) if al_truthy(xa_ta_valid_tparams_p(tps, None)) else None)
                                                            if (ar >= 0)
                                                            else None
                                                        )
                                                        if al_truthy(xa_fixnum_fits(ar))
                                                        else None
                                                    )
                                                    if numberp(ar)
                                                    else None
                                                )
                                                if (xa_builtin_type_name_p(string_downcase(nm)) is None)
                                                else None
                                            )
                                            if (not al_equal(al_at(nm, 0), 33))
                                            else None
                                        )
                                        if (al_len(nm) > 0)
                                        else None
                                    )
                                    if stringp(nm)
                                    else None
                                )
                        )(nth(1, m), nth(2, m), nth(3, m))
                        if al_equal(string_downcase(str(head(m))), "__xa_type_meta")
                        else None
                    )
                    if symbolp(head(m))
                    else None
                )
                if al_truthy((
                    True
                    if al_equal(xa_list_len(m), 5)
                    else (
                        (True if al_eq(nth(5, m), True) else xa_ref_mark_shape_p(nth(5, m)))
                        if al_equal(xa_list_len(m), 6)
                        else None
                    )
                ))
                else None
            )
            if al_truthy(xa_proper_list_p(m))
            else None
        )
        if pairp(m)
        else None
    )

# Seeds the type-alias table from sibling-module `(__xa_type_meta name arity tparams target)` XIF records,
# rejecting malformed records, builtin hijacks, and struct/data collisions.
def xa_ta_seed_metas(ifm, sdmap, tamap):
    if (ifm is None):
        return tamap
    else:
        m = head(ifm)
        if (pairp(m) and symbolp(head(m)) and al_equal(string_downcase(str(head(m))), "__xa_type_meta")):
            if (xa_ta_valid_meta_p(m) is None):
                raise RuntimeError("Type error: malformed __xa_type_meta record")
            else:
                nm = string_downcase(nth(1, m))
                ent = (
                    [nth(2, m), nth(3, m), nth(4, m), nth(5, m)]
                    if al_equal(xa_list_len(m), 6)
                    else [nth(2, m), nth(3, m), nth(4, m)]
                )
                prev = xa_avl_get(nm, tamap)
                if (not (xa_sb_has_p(nm, sdmap) is None)):
                    raise RuntimeError(("Type error: type alias " + (nm + " conflicts with struct/data definition")))
                elif ((not (prev is None)) and (not al_equal(tail(prev), ent))):
                    raise RuntimeError(("Type error: duplicate type alias " + nm))
                else:
                    return xa_ta_seed_metas(tail(ifm), sdmap, xa_avl_put(nm, ent, tamap))
        else:
            return xa_ta_seed_metas(tail(ifm), sdmap, tamap)

# Collects and validates top-level `(type hdr target)` definitions, rejecting builtins, duplicates, and struct/data collisions.
def xa_ta_collect_aliases(forms, sdmap, tamap, order):
    if (forms is None):
        return cons(tamap, reverse(order))
    else:
        f = head(forms)
        if (pairp(f) and symbolp(head(f)) and al_equal(string_downcase(str(head(f))), "type")):
            if ((xa_proper_list_p(f) is None) or (not al_equal(xa_list_len(f), 3))):
                raise RuntimeError("Type error: expected (type Name Target)")
            else:
                hinfo = xa_parse_type_hdr(nth(1, f), "Type error")
                tname = nth(0, hinfo)
                ar = nth(1, hinfo)
                tps = nth(2, hinfo)
                tgt = nth(2, f)
                _effok = xa_validate_tdecl_effs([tgt], xa_hdr_effparams_only(tps, None))
                if (al_equal(al_len(tname), 0) or al_equal(al_at(tname, 0), 33)):
                    raise RuntimeError(("Type error: invalid type alias name " + tname))
                elif al_equal(al_at(tname, 0), 32):
                    return xa_rec_chk_decl_name(tname)
                elif al_truthy(xa_builtin_type_name_p(tname)):
                    raise RuntimeError(("Type error: cannot redefine builtin type " + tname))
                elif (not (xa_sb_has_p(tname, tamap) is None)):
                    raise RuntimeError(("Type error: duplicate type alias " + tname))
                elif (not (xa_sb_has_p(tname, sdmap) is None)):
                    raise RuntimeError(("Type error: type alias " + (tname + " conflicts with struct/data definition")))
                else:
                    return xa_ta_collect_aliases(tail(forms), sdmap, xa_avl_put(tname, [ar, tps, tgt], tamap), cons(tname, order))
        else:
            return xa_ta_collect_aliases(tail(forms), sdmap, tamap, order)

# Builds an identity substitution map for enclosing generic type parameters so they shadow top-level type aliases.
def xa_ta_tpset_submap(tps, acc):
    if (tps is None):
        return acc
    else:
        return xa_ta_tpset_submap(tail(tps), xa_avl_put(head(tps), string_to_symbol(head(tps)), acc))

# Zips formal type-alias parameters with already-expanded argument types into a fresh capture-avoiding substitution map.
def xa_ta_bind_submap(tps, vals, acc):
    if ((tps is None) or (vals is None)):
        return acc
    else:
        return xa_ta_bind_submap(tail(tps), tail(vals), xa_avl_put(head(tps), head(vals), acc))

# Explicit-stack type-alias expander enforcing arity, capture-avoiding substitution (wrapping bare 0-arity
# struct/data names inside alias bodies as `(struct Name)`), cycle detection, and a work bound: `steps0` starts at
# minus the budget and every visited node (plus every alias application) counts one step until it passes 0.
def xa_ta_exp_eval(texpr, submap, vis, sdmap, tamap, kstk, steps0):
    steps = (steps0 + 1)
    return xa_ta_exp_eval_at(texpr, submap, vis, sdmap, tamap, kstk, steps)

# Dispatch body of `xa-ta-exp-eval` for one node once its visit has been charged to `steps`.
def xa_ta_exp_eval_at(texpr, submap, vis, sdmap, tamap, kstk, steps):
    if (steps > 0):
        raise RuntimeError("Type error: type alias expansion limit exceeded")
    elif symbolp(texpr):
        low = string_downcase(str(texpr))
        shit = xa_avl_get(low, submap)
        if (not (shit is None)):
            return xa_ta_exp_cont(tail(shit), sdmap, tamap, kstk, steps)
        else:
            ent = xa_sb_get_val(low, tamap)
            if (ent is None):
                arity = (xa_sb_get_val(low, sdmap) if al_truthy(vis) else None)
                if al_equal(arity, 0):
                    return xa_ta_exp_cont([sym("struct"), texpr], sdmap, tamap, kstk, steps)
                else:
                    return xa_ta_exp_cont(texpr, sdmap, tamap, kstk, steps)
            else:
                _fr = xa_ta_chk_foreign_refined(low, ent)
                ar = head(ent)
                tgt = nth(2, ent)
                if (ar > 0):
                    raise RuntimeError(("Type error: Type alias " + (low + (" expects " + (str(ar) + (" type argument, got 0" if al_equal(ar, 1) else " type arguments, got 0"))))))
                elif (not (xa_sb_has_p(low, vis) is None)):
                    raise RuntimeError(("Type error: cyclic type alias " + low))
                else:
                    return xa_ta_exp_eval(tgt, None, xa_avl_put(low, True, vis), sdmap, tamap, kstk, (steps + 1))
    elif (pairp(texpr) and al_truthy(xa_proper_list_p(texpr)) and symbolp(head(texpr))):
        hd = head(texpr)
        hs = string_downcase(str(hd))
        args = tail(texpr)
        if (al_equal(hs, "struct") or al_equal(hs, "quote")):
            return xa_ta_exp_cont(texpr, sdmap, tamap, kstk, steps)
        elif al_equal(hs, "fn"):
            alen = xa_list_len(args)
            if ((al_equal(alen, 2) or al_equal(alen, 3)) and al_truthy(xa_proper_list_p(head(args)))):
                fps = head(args)
                fret = nth(1, args)
                haseff = al_equal(alen, 3)
                feff = (xa_ta_sub_eff(nth(2, args), submap) if al_equal(alen, 3) else None)
                if (fps is None):
                    return xa_ta_exp_eval(fret, submap, vis, sdmap, tamap, cons([2, hd, None, haseff, feff], kstk), steps)
                else:
                    return xa_ta_exp_eval(head(fps), submap, vis, sdmap, tamap, cons([1, hd, None, tail(fps), fret, submap, vis, haseff, feff], kstk), steps)
            else:
                return xa_ta_exp_cont(texpr, sdmap, tamap, kstk, steps)
        else:
            ent = xa_sb_get_val(hs, tamap)
            if al_truthy(ent):
                _fr = xa_ta_chk_foreign_refined(hs, ent)
                ar = head(ent)
                tps = nth(1, ent)
                tgt = nth(2, ent)
                got = xa_list_len(args)
                if (not al_equal(ar, got)):
                    raise RuntimeError(("Type error: Type alias " + (hs + (" expects " + (str(ar) + ((" type argument, got " if al_equal(ar, 1) else " type arguments, got ") + str(got)))))))
                elif (not (xa_sb_has_p(hs, vis) is None)):
                    raise RuntimeError(("Type error: cyclic type alias " + hs))
                elif (args is None):
                    return xa_ta_exp_eval(tgt, None, xa_avl_put(hs, True, vis), sdmap, tamap, kstk, (steps + 1))
                else:
                    return xa_ta_exp_eval(head(args), submap, vis, sdmap, tamap, cons([3, hs, tps, tgt, None, tail(args), submap, vis], kstk), (steps + 1))
            elif (args is None):
                return xa_ta_exp_cont(texpr, sdmap, tamap, kstk, steps)
            else:
                return xa_ta_exp_eval(head(args), submap, vis, sdmap, tamap, cons([0, hd, None, tail(args), submap, vis], kstk), steps)
    else:
        return xa_ta_exp_cont(texpr, sdmap, tamap, kstk, steps)

# Continuation machine for `xa-ta-exp-eval` rebuilding expanded type constructors, `fn` signatures, and alias instantiations
# (a bottom `(4)` frame returns `(value . steps)` so callers can charge the work to a shared budget).
def xa_ta_exp_cont(val, sdmap, tamap, kstk, steps):
    if (kstk is None):
        return val
    else:
        fr = head(kstk)
        rem = tail(kstk)
        kind = head(fr)
        if al_equal(kind, 0):
            ndone = cons(val, nth(2, fr))
            todo = nth(3, fr)
            if (todo is None):
                return xa_ta_exp_cont(cons(nth(1, fr), reverse(ndone)), sdmap, tamap, rem, steps)
            else:
                return xa_ta_exp_eval(head(todo), nth(4, fr), nth(5, fr), sdmap, tamap, cons([0, nth(1, fr), ndone, tail(todo), nth(4, fr), nth(5, fr)], rem), steps)
        elif al_equal(kind, 1):
            ndone = cons(val, nth(2, fr))
            todo = nth(3, fr)
            if (todo is None):
                return xa_ta_exp_eval(nth(4, fr), nth(5, fr), nth(6, fr), sdmap, tamap, cons([2, nth(1, fr), reverse(ndone), nth(7, fr), nth(8, fr)], rem), steps)
            else:
                return xa_ta_exp_eval(head(todo), nth(5, fr), nth(6, fr), sdmap, tamap, cons(
                    [1, nth(1, fr), ndone, tail(todo), nth(4, fr), nth(5, fr), nth(6, fr), nth(7, fr), nth(8, fr)],
                    rem
                ), steps)
        elif al_equal(kind, 2):
            if al_truthy(nth(3, fr)):
                return xa_ta_exp_cont([nth(1, fr), nth(2, fr), val, nth(4, fr)], sdmap, tamap, rem, steps)
            else:
                return xa_ta_exp_cont([nth(1, fr), nth(2, fr), val], sdmap, tamap, rem, steps)
        elif al_equal(kind, 4):
            return cons(val, steps)
        else:
            ndone = cons(val, nth(4, fr))
            todo = nth(5, fr)
            if (todo is None):
                sub1 = xa_ta_bind_submap(nth(2, fr), reverse(ndone), None)
                return xa_ta_exp_eval(nth(3, fr), sub1, xa_avl_put(nth(1, fr), True, nth(7, fr)), sdmap, tamap, rem, (steps + 1))
            else:
                return xa_ta_exp_eval(head(todo), nth(6, fr), nth(7, fr), sdmap, tamap, cons([3, nth(1, fr), nth(2, fr), nth(3, fr), ndone, tail(todo), nth(6, fr), nth(7, fr)], rem), steps)

# Per-expansion type size/work cap (`tlim`): 2048 nodes in the Tier-1 sandbox (`nodelim` > 0), 100000 otherwise.
def xa_ta_type_lim(nodelim):
    if (nodelim > 0):
        return 2048
    else:
        return 100000

# Total budget for eagerly expanding every declared alias (used or not): the sandbox node limit, else 1000000.
def xa_ta_total_lim(nodelim):
    if (nodelim > 0):
        return nodelim
    else:
        return 1000000

# Rejects an expanded type whose tree size (shared alias arguments counted once per occurrence) exceeds `lim`
# nodes, so every later tree walk over it stays bounded; returns the node count otherwise.
def xa_ta_chk_size(etgt, lim):
    n = (xa_mac_count_nodes_lim([etgt], 0, lim) if pairp(etgt) else 1)
    if (n > lim):
        raise RuntimeError("Type error: type alias expansion exceeds the type size budget")
    else:
        return n

# Expands all type aliases inside a single surface type expression under active type-parameter shadowing `submap`,
# bounding both the expansion work and the expanded tree size by `tlim`.
def xa_ta_rw_type(texpr, submap, sdmap, tamap, tlim):
    et = xa_ta_exp_eval(texpr, submap, None, sdmap, tamap, None, (0 - tlim))
    _n = xa_ta_chk_size(et, tlim)
    nts = xa_sb_get_val(" ?nts", sdmap)
    if (nts is None):
        return et
    else:
        return xa_ta_unwrap_nt(et, submap, nts)

# Gives back the nominal `N` for every `(struct N)` reference the expansion wrote for a newtype `N` of the name set
# `nts`, unless a type variable of `submap` shadows `N` (there the reference keeps the newtype apart from the variable):
# an alias naming a newtype stands for the newtype, as the bare name does, and not for its carrier struct.
def xa_ta_unwrap_nt(ty, submap, nts):
    if (pairp(ty) is None):
        return ty
    elif (symbolp(head(ty)) and al_equal(str(head(ty)), "quote")):
        return ty
    elif (symbolp(head(ty)) and
        al_equal(string_downcase(str(head(ty))), "struct") and
        pairp(tail(ty)) and
        (tail(tail(ty)) is None) and
        symbolp(nth(1, ty)) and
        (not (nth(1, ty) is None))):
        low = string_downcase(str(nth(1, ty)))
        if (al_truthy(xa_sb_has_p(low, nts)) and (xa_avl_get(low, submap) is None)):
            return nth(1, ty)
        else:
            return ty
    else:
        return xa_ta_unwrap_nt_list(ty, submap, nts, None)

# Spine walk of `xa-ta-unwrap-nt`, preserving a dotted tail.
def xa_ta_unwrap_nt_list(xs, submap, nts, acc):
    if (xs is None):
        return reverse(acc)
    elif (pairp(xs) is None):
        return xa_rev_prepend(acc, xs)
    else:
        return xa_ta_unwrap_nt_list(tail(xs), submap, nts, cons(xa_ta_unwrap_nt(head(xs), submap, nts), acc))

# Validates a fully expanded type-alias target expression against declared types and the alias's own `tpset`.
def xa_ta_check_target(etgt, declstbl, tpset):
    _v = xa_norm_type_validate_loop([cons(etgt, None)], declstbl, None, tpset, None)
    if symbolp(etgt):
        s = string_downcase(str(etgt))
        if ((al_len(s) > 0) and al_equal(al_at(s, 0), 33)):
            return True
        elif al_truthy(xa_prim_type_name_in_p(s, declstbl, None)):
            if (al_equal(s, "values") or
                al_equal(s, "struct") or
                al_equal(s, "data") or
                al_equal(s, "type") or
                al_equal(s, "module") or
                al_equal(s, "import") or
                al_equal(s, "t") or
                al_equal(s, "nil") or
                al_equal(s, "_") or
                al_equal(s, "?") or
                al_equal(s, "tuple")):
                raise RuntimeError(("Type error: invalid type alias target " + s))
            else:
                return True
        elif ((not (tpset is None)) and (not (xa_sb_has_p(s, tpset) is None))):
            return True
        elif (not (xa_lookup_tdecl_info(s, declstbl, None) is None)):
            return True
        else:
            raise RuntimeError(("Type error: unknown type " + s))
    elif pairp(etgt):
        return True
    else:
        raise RuntimeError(("Type error: invalid type alias target " + str(etgt)))

# Eagerly expands every declared alias body to catch unused cycles/arity/unknown-type errors and builds `__xa_type_meta`
# records. Expansion work plus expanded size of all aliases share one `budget` (each also capped by `tlim`), so even
# unused declarations (`(type (D1 a) (D0 (D0 a)))` chains) fail fast before any tree walk over their targets.
def xa_ta_validate_all(order, sdmap, declstbl, tamap, strict, tlim, budget, acc):
    if (order is None):
        return reverse(acc)
    else:
        nm = head(order)
        ent = xa_sb_get_val(nm, tamap)
        ar = nth(0, ent)
        tps = nth(1, ent)
        tgt = nth(2, ent)
        tpset = xa_str_list_to_avl(tps, None)
        sub0 = xa_ta_tpset_submap(tps, None)
        vis0 = xa_avl_put(nm, True, None)
        cap = (budget if (budget < tlim) else tlim)
        r = xa_ta_exp_eval(tgt, sub0, vis0, sdmap, tamap, [[4]], (0 - cap))
        etgt = head(r)
        used = (cap + tail(r))
        rest = (budget - used)
        n = xa_ta_chk_size(etgt, (rest if (rest < tlim) else tlim))
        _chk = (xa_ta_check_target(etgt, declstbl, tpset) if al_truthy(strict) else True)
        return xa_ta_validate_all(tail(order), sdmap, declstbl, tamap, strict, tlim, (rest - n), cons([sym("__xa_type_meta"), nm, ar, tps, etgt], acc))

# Explicit-stack helper expanding alias types inside a list of expressions.
def xa_ta_rw_expr_list(xs, submap, sdmap, tamap, tlim, kstk):
    if (xs is None):
        return xa_ta_rw_expr_cont(None, submap, sdmap, tamap, tlim, kstk)
    else:
        return xa_ta_rw_expr_eval(head(xs), submap, sdmap, tamap, tlim, cons([0, None, tail(xs)], kstk))

# Explicit-stack helper expanding alias types inside `case`/`match`/`recv-match` clause bodies while keeping keys/patterns intact.
def xa_ta_rw_expr_clauses(cls, isrecv, submap, sdmap, tamap, tlim, kstk):
    if (cls is None):
        return xa_ta_rw_expr_cont(None, submap, sdmap, tamap, tlim, kstk)
    else:
        cl0 = head(cls)
        if (pairp(cl0) is None):
            return xa_ta_rw_expr_clauses(tail(cls), isrecv, submap, sdmap, tamap, tlim, kstk)
        elif (al_truthy(isrecv) and
            pairp(head(cl0)) and
            symbolp(head(head(cl0))) and
            al_equal(string_downcase(str(head(head(cl0)))), ":after") and
            pairp(tail(head(cl0)))):
            return xa_ta_rw_expr_eval(nth(1, head(cl0)), submap, sdmap, tamap, tlim, cons([5, None, tail(cls), tail(cl0), isrecv], kstk))
        else:
            return xa_ta_rw_expr_list(tail(cl0), submap, sdmap, tamap, tlim, cons([4, None, tail(cls), xa_ta_rw_pat(head(cl0), submap, sdmap, tamap, tlim), isrecv], kstk))

# Expands aliases in the typed binders and initializers of an `if-some` / `when-some` binding spec.
def xa_ta_rw_some_spec(spec, submap, sdmap, tamap, tlim):
    if (pairp(spec) and symbolp(head(spec))):
        return cons(head(spec), xa_ta_rw_some_inits(tail(spec), submap, sdmap, tamap, tlim, None))
    else:
        return xa_ta_rw_some_ents(spec, submap, sdmap, tamap, tlim, None)

# Rewrites initializer expressions of one binding entry.
def xa_ta_rw_some_inits(es, submap, sdmap, tamap, tlim, acc):
    if (pairp(es) is None):
        return xa_rev_prepend(acc, es)
    else:
        return xa_ta_rw_some_inits(tail(es), submap, sdmap, tamap, tlim, cons(xa_ta_rw_expr_eval(head(es), submap, sdmap, tamap, tlim, None), acc))

# Rewrites binding-list entries: typed binder types as types, initializers as expressions.
def xa_ta_rw_some_ents(bs, submap, sdmap, tamap, tlim, acc):
    if (pairp(bs) is None):
        return xa_rev_prepend(acc, bs)
    else:
        b = head(bs)
        nb = (
            cons(
                xa_ta_rw_bnd_lhs(b, submap, sdmap, tamap, tlim),
                xa_ta_rw_some_inits(tail(b), submap, sdmap, tamap, tlim, None)
            )
            if pairp(b)
            else b
        )
        return xa_ta_rw_some_ents(tail(bs), submap, sdmap, tamap, tlim, cons(nb, acc))

# Expands aliases in the types of a clause pattern's type patterns and walks its record defaults as expressions.
def xa_ta_rw_pat(pat, submap, sdmap, tamap, tlim):
    if (xa_mpat_pslots_p(pat) is None):
        return pat
    else:
        return xa_mpat_pfill(pat, xa_ta_rw_pslots(xa_mpat_pslots(pat), submap, sdmap, tamap, tlim, None))

# Rewrites pattern slots: types through `xa-ta-rw-type`, defaults through `xa-ta-rw-expr-eval`.
def xa_ta_rw_pslots(slots, submap, sdmap, tamap, tlim, acc):
    if (slots is None):
        return reverse(acc)
    else:
        s = head(slots)
        return xa_ta_rw_pslots(tail(slots), submap, sdmap, tamap, tlim, cons(
            (
                xa_ta_rw_type(nth(1, s), submap, sdmap, tamap, tlim)
                if al_equal(head(s), "T")
                else xa_ta_rw_expr_eval(nth(1, s), submap, sdmap, tamap, tlim, None)
            ),
            acc
        ))

# Rewrites a single `let`/`let*`/`par-let` binding LHS to expand any type alias in `((x T) init)`; a malformed typed
# binder keeps its extra elements or dotted tail so `xa-mac-rw-bnd-type-in` still rejects it.
def xa_ta_rw_bnd_lhs(b, submap, sdmap, tamap, tlim):
    if (pairp(b) and pairp(head(b)) and pairp(tail(head(b)))):
        return cons(
            head(head(b)),
            cons(xa_ta_rw_type(nth(1, head(b)), submap, sdmap, tamap, tlim), tail(tail(head(b))))
        )
    elif pairp(b):
        return head(b)
    else:
        return b

# Tests whether a binding list holds only proper untyped `(name init)` pairs, which `xa-ta-rw-expr-eval` rebuilds
# unchanged (a typed `((x T) init)` binder or any other shape may be rewritten or rejected).
def xa_ta_rw_bnds_plain_p(bnds):
    if (bnds is None):
        return True
    elif (pairp(bnds) is None):
        return None
    else:
        b = head(bnds)
        if (pairp(b) and
            pairp(tail(b)) and
            (tail(tail(b)) is None) and
            (not (pairp(head(b)) and pairp(tail(head(b)))))):
            return xa_ta_rw_bnds_plain_p(tail(bnds))
        else:
            return None

# Compound-expression step of `xa-rw-need-loop` mode 1, dispatching on the head exactly as `xa-ta-rw-expr-eval` does
# (symbols are interned case-folded); every form that can carry a type (typed binders, `lambda`, `mv-let`, `bind`,
# `recv-match`) counts as needing the rewrite.
def xa_ta_rw_need_expr(x, kind, rest, stk):
    hd = head(x)
    args = tail(x)
    if (symbolp(hd) is None):
        return xa_rw_need_loop(0, x, xa_rw_need_push(kind, rest, stk), 1)
    else:
        __xar_case_k = hd
        if al_equal(__xar_case_k, sym("quote")) or al_equal(__xar_case_k, sym("quasiquote")):
            return xa_rw_need_loop(kind, rest, stk, 1)
        elif al_equal(__xar_case_k, sym("let")) or al_equal(__xar_case_k, sym("let*")):
            return xa_ta_rw_need_let(args, kind, rest, stk)
        elif al_equal(__xar_case_k, sym("par-let")):
            if (pairp(args) and al_truthy(xa_mod_bnds_pair_list_p(head(args)))):
                return xa_ta_rw_need_let(args, kind, rest, stk)
            else:
                return xa_rw_need_loop(0, args, xa_rw_need_push(kind, rest, stk), 1)
        elif al_equal(__xar_case_k, sym("lambda")) or al_equal(__xar_case_k, sym("mv-let")) or al_equal(__xar_case_k, sym("bind")):
            if pairp(args):
                return True
            else:
                return xa_rw_need_loop(kind, rest, stk, 1)
        elif al_equal(__xar_case_k, sym("cond")):
            if (args is None):
                return xa_rw_need_loop(kind, rest, stk, 1)
            else:
                return xa_rw_need_loop(2, args, xa_rw_need_push(kind, rest, stk), 1)
        elif al_equal(__xar_case_k, sym("case")) or al_equal(__xar_case_k, sym("match")):
            if pairp(args):
                return xa_rw_need_loop(4, args, xa_rw_need_push(kind, rest, stk), 1)
            else:
                return xa_rw_need_loop(kind, rest, stk, 1)
        elif al_equal(__xar_case_k, sym("recv-match")):
            return True
        else:
            hn = str(hd)
            if al_truthy(xa_str_in(hn, "if-some", "when-some", "if-match", "when-match")):
                return True
            elif al_equal(hn, "__xa_vec_lit"):
                return xa_rw_need_loop(kind, rest, stk, 1)
            elif al_equal(hn, "__xa_setq"):
                if pairp(args):
                    return xa_rw_need_loop(0, tail(args), xa_rw_need_push(kind, rest, stk), 1)
                else:
                    return xa_rw_need_loop(kind, rest, stk, 1)
            else:
                return xa_rw_need_loop(0, args, xa_rw_need_push(kind, rest, stk), 1)

# `let`/`let*`/`par-let` step of `xa-ta-rw-need-expr`: plain bindings are scanned (initializers, then the body),
# anything else needs the rewrite.
def xa_ta_rw_need_let(args, kind, rest, stk):
    if (pairp(args) and al_truthy(xa_ta_rw_bnds_plain_p(head(args)))):
        return xa_rw_need_loop(1, head(args), xa_rw_need_push(0, tail(args), xa_rw_need_push(kind, rest, stk)), 1)
    else:
        return True

# Explicit-stack expression walker expanding type aliases in typed `let`/`let*`/`par-let` bindings across function bodies.
def xa_ta_rw_expr_eval(expr, submap, sdmap, tamap, tlim, kstk):
    if (pairp(expr) is None):
        return xa_ta_rw_expr_cont(expr, submap, sdmap, tamap, tlim, kstk)
    else:
        hd = head(expr)
        args = tail(expr)
        if (symbolp(hd) is None):
            return xa_ta_rw_expr_list(expr, submap, sdmap, tamap, tlim, kstk)
        else:
            hn = string_downcase(str(hd))
            if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit") or al_equal(hn, "quasiquote")):
                return xa_ta_rw_expr_cont(expr, submap, sdmap, tamap, tlim, kstk)
            elif (al_equal(hn, "let") or
                al_equal(hn, "let*") or
                (al_equal(hn, "par-let") and pairp(args) and al_truthy(xa_mod_bnds_pair_list_p(head(args))))):
                bnds = head(args)
                body = tail(args)
                if (bnds is None):
                    return xa_ta_rw_expr_list(body, submap, sdmap, tamap, tlim, cons([1, [hd, None]], kstk))
                else:
                    b0 = head(bnds)
                    nlhs = xa_ta_rw_bnd_lhs(b0, submap, sdmap, tamap, tlim)
                    return xa_ta_rw_expr_eval(nth(1, b0), submap, sdmap, tamap, tlim, cons([2, hd, None, tail(bnds), body, nlhs], kstk))
            elif al_equal(hn, "lambda"):
                if pairp(args):
                    lh = xa_parse_lambda_hdr(args)
                    nps = xa_ta_rw_params(nth(0, lh), submap, sdmap, tamap, tlim, None)
                    pfx = (
                        [hd, nps, sym("->"), xa_ta_rw_type(nth(3, lh), submap, sdmap, tamap, tlim)]
                        if al_truthy(nth(2, lh))
                        else [hd, nps]
                    )
                    return xa_ta_rw_expr_list(nth(4, lh), submap, sdmap, tamap, tlim, cons([1, pfx], kstk))
                else:
                    return xa_ta_rw_expr_cont(expr, submap, sdmap, tamap, tlim, kstk)
            elif (al_truthy(xa_str_in(hn, "if-some", "when-some")) and pairp(args)):
                return xa_ta_rw_expr_list(tail(args), submap, sdmap, tamap, tlim, cons([1, [hd, xa_ta_rw_some_spec(head(args), submap, sdmap, tamap, tlim)]], kstk))
            elif (al_truthy(xa_str_in(hn, "if-match", "when-match")) and pairp(args)):
                return xa_ta_rw_expr_list(tail(args), submap, sdmap, tamap, tlim, cons([1, [hd, xa_ta_rw_pat(head(args), submap, sdmap, tamap, tlim)]], kstk))
            elif (al_equal(hn, "mv-let") or al_equal(hn, "bind")):
                if pairp(args):
                    nps = xa_ta_rw_params(head(args), submap, sdmap, tamap, tlim, None)
                    return xa_ta_rw_expr_list(tail(args), submap, sdmap, tamap, tlim, cons([1, [hd, nps]], kstk))
                else:
                    return xa_ta_rw_expr_cont(expr, submap, sdmap, tamap, tlim, kstk)
            elif al_equal(hn, "__xa_setq"):
                if pairp(args):
                    return xa_ta_rw_expr_list(tail(args), submap, sdmap, tamap, tlim, cons([1, [hd, head(args)]], kstk))
                else:
                    return xa_ta_rw_expr_cont(expr, submap, sdmap, tamap, tlim, kstk)
            elif al_equal(hn, "cond"):
                if (args is None):
                    return xa_ta_rw_expr_cont(expr, submap, sdmap, tamap, tlim, kstk)
                else:
                    return xa_ta_rw_expr_list(head(args), submap, sdmap, tamap, tlim, cons([3, None, tail(args)], cons([1, [hd]], kstk)))
            elif (al_equal(hn, "case") or al_equal(hn, "match")):
                if pairp(args):
                    return xa_ta_rw_expr_eval(head(args), submap, sdmap, tamap, tlim, cons([6, hd, tail(args)], kstk))
                else:
                    return xa_ta_rw_expr_cont(expr, submap, sdmap, tamap, tlim, kstk)
            elif al_equal(hn, "recv-match"):
                return xa_ta_rw_expr_clauses(args, True, submap, sdmap, tamap, tlim, cons([1, [hd]], kstk))
            else:
                return xa_ta_rw_expr_list(args, submap, sdmap, tamap, tlim, cons([1, [hd]], kstk))

# Continuation machine for `xa-ta-rw-expr-eval` reconstructing rewritten expression trees.
def xa_ta_rw_expr_cont(val, submap, sdmap, tamap, tlim, kstk):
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
                return xa_ta_rw_expr_cont(reverse(ndone), submap, sdmap, tamap, tlim, rem)
            else:
                return xa_ta_rw_expr_eval(head(todo), submap, sdmap, tamap, tlim, cons([0, ndone, tail(todo)], rem))
        elif al_equal(kind, 1):
            return xa_ta_rw_expr_cont(xa_append_fast(nth(1, fr), val), submap, sdmap, tamap, tlim, rem)
        elif al_equal(kind, 2):
            hd = nth(1, fr)
            ndone = cons([nth(5, fr), val], nth(2, fr))
            btodo = nth(3, fr)
            body = nth(4, fr)
            if (btodo is None):
                return xa_ta_rw_expr_list(body, submap, sdmap, tamap, tlim, cons([1, [hd, reverse(ndone)]], rem))
            else:
                bn = head(btodo)
                nlhs = xa_ta_rw_bnd_lhs(bn, submap, sdmap, tamap, tlim)
                return xa_ta_rw_expr_eval(nth(1, bn), submap, sdmap, tamap, tlim, cons([2, hd, ndone, tail(btodo), body, nlhs], rem))
        elif al_equal(kind, 3):
            ndone = cons(val, nth(1, fr))
            todo = nth(2, fr)
            if (todo is None):
                return xa_ta_rw_expr_cont(reverse(ndone), submap, sdmap, tamap, tlim, rem)
            else:
                return xa_ta_rw_expr_list(head(todo), submap, sdmap, tamap, tlim, cons([3, ndone, tail(todo)], rem))
        elif al_equal(kind, 4):
            ndone = cons(cons(nth(3, fr), val), nth(1, fr))
            todo = nth(2, fr)
            isrecv = nth(4, fr)
            if (todo is None):
                return xa_ta_rw_expr_cont(reverse(ndone), submap, sdmap, tamap, tlim, rem)
            else:
                nxt = head(todo)
                if (al_truthy(isrecv) and
                    pairp(head(nxt)) and
                    symbolp(head(head(nxt))) and
                    al_equal(string_downcase(str(head(head(nxt)))), ":after") and
                    pairp(tail(head(nxt)))):
                    return xa_ta_rw_expr_eval(nth(1, head(nxt)), submap, sdmap, tamap, tlim, cons([5, ndone, tail(todo), tail(nxt), isrecv], rem))
                else:
                    return xa_ta_rw_expr_list(tail(nxt), submap, sdmap, tamap, tlim, cons([4, ndone, tail(todo), xa_ta_rw_pat(head(nxt), submap, sdmap, tamap, tlim), isrecv], rem))
        elif al_equal(kind, 5):
            return xa_ta_rw_expr_list(nth(3, fr), submap, sdmap, tamap, tlim, cons([4, nth(1, fr), nth(2, fr), [sym(":after"), val], nth(4, fr)], rem))
        else:
            return xa_ta_rw_expr_clauses(nth(2, fr), None, submap, sdmap, tamap, tlim, cons([1, [nth(1, fr), val]], rem))

# Expands type aliases across a function's formal parameter types and any inline refinement predicates; any other
# shape (extra elements, a dotted entry, a bare-symbol or dotted list tail) is kept verbatim for the later checks.
def xa_ta_rw_params(ps, submap, sdmap, tamap, tlim, acc):
    if (ps is None):
        return reverse(acc)
    elif (not pairp(ps)):
        return xa_rev_prepend(acc, ps)
    else:
        p = head(ps)
        if (pairp(p) and pairp(tail(p))):
            nt = xa_ta_rw_type(nth(1, p), submap, sdmap, tamap, tlim)
            tl = tail(tail(p))
            return xa_ta_rw_params(tail(ps), submap, sdmap, tamap, tlim, cons(
                (
                    cons(
                        head(p),
                        cons(nt, cons(xa_ta_rw_expr_eval(head(tl), submap, sdmap, tamap, tlim, None), tail(tl)))
                    )
                    if pairp(tl)
                    else cons(head(p), cons(nt, tl))
                ),
                acc
            ))
        else:
            return xa_ta_rw_params(tail(ps), submap, sdmap, tamap, tlim, cons(p, acc))

# Expands type aliases in a `->` return annotation, separating `(Type (pred result ...))` refinements from parameterized types.
# A quoted datum is a singleton type, never a predicate (`xa-split-ret-refinement-tp`), so `(Port 'foo)` stays the type
# application the alias arity check rejects instead of expanding to `(i64 'foo)`.
def xa_ta_rw_ret(rawret, submap, sdmap, tamap, tlim):
    if (pairp(rawret) and
        al_truthy(xa_proper_list_p(rawret)) and
        pairp(tail(rawret)) and
        (tail(tail(rawret)) is None) and
        pairp(nth(1, rawret)) and
        (xa_sym_type_quote_p(nth(1, rawret)) is None)):
        t0 = head(rawret)
        p0 = nth(1, rawret)
        res_is_tp = (al_bool((not (submap is None))) and al_bool((not (xa_sb_has_p("result", submap) is None))))
        ment_res = (xa_ret_mentions_result_p(p0) if (res_is_tp is None) else None)
        if symbolp(t0):
            ts = string_downcase(str(t0))
            if (al_truthy(xa_xif_lenvec_ret_p(rawret)) or
                al_equal(ts, "values") or
                al_equal(ts, "fn") or
                al_equal(ts, "struct") or
                al_equal(ts, "?") or
                al_equal(ts, "tuple")):
                return xa_ta_rw_type(rawret, submap, sdmap, tamap, tlim)
            elif (not (xa_avl_get(ts, tamap) is None)):
                ar = nth(0, tail(xa_avl_get(ts, tamap)))
                if (al_equal(ar, 1) and (ment_res is None)):
                    return xa_ta_rw_type(rawret, submap, sdmap, tamap, tlim)
                else:
                    return [
                        xa_ta_rw_type(t0, submap, sdmap, tamap, tlim),
                        xa_ta_rw_expr_eval(p0, submap, sdmap, tamap, tlim, None)
                    ]
            elif (not (xa_avl_get(ts, sdmap) is None)):
                ar = tail(xa_avl_get(ts, sdmap))
                if (al_equal(ar, 1) and (ment_res is None)):
                    return xa_ta_rw_type(rawret, submap, sdmap, tamap, tlim)
                else:
                    return [
                        xa_ta_rw_type(t0, submap, sdmap, tamap, tlim),
                        xa_ta_rw_expr_eval(p0, submap, sdmap, tamap, tlim, None)
                    ]
            elif (al_equal(ts, "list") or
                al_equal(ts, "vec") or
                al_equal(ts, "pvec") or
                al_equal(ts, "!vec") or
                al_equal(ts, "future") or
                al_equal(ts, "pid")):
                if (al_truthy(ment_res) or al_truthy(xa_ret_pred_head_ctx_p(p0, [sym("ta"), sdmap, tamap]))):
                    return [
                        xa_ta_rw_type(t0, submap, sdmap, tamap, tlim),
                        xa_ta_rw_expr_eval(p0, submap, sdmap, tamap, tlim, None)
                    ]
                else:
                    return xa_ta_rw_type(rawret, submap, sdmap, tamap, tlim)
            else:
                return [
                    xa_ta_rw_type(t0, submap, sdmap, tamap, tlim),
                    xa_ta_rw_expr_eval(p0, submap, sdmap, tamap, tlim, None)
                ]
        else:
            return [
                xa_ta_rw_type(t0, submap, sdmap, tamap, tlim),
                xa_ta_rw_expr_eval(p0, submap, sdmap, tamap, tlim, None)
            ]
    else:
        return xa_ta_rw_type(rawret, submap, sdmap, tamap, tlim)

# Expands type aliases across `struct`/`defstruct` or ADT variant field type annotations and, as `xa-ta-rw-params` does
# for a parameter, inside a `(field T pred)` invariant, whose nested `(lambda ((a Pos)) ...)` otherwise reached the
# generated constructor and accessor contracts with `Pos` unexpanded ("got struct:pos" under `--check-contracts`).
# Extra spec elements and an improper tail stay verbatim so `xa-mac-validate-fields` still rejects them after this pass.
def xa_ta_rw_struct_fields(fields, submap, sdmap, tamap, tlim, acc):
    if (fields is None):
        return reverse(acc)
    elif (not pairp(fields)):
        return xa_rev_prepend(acc, fields)
    else:
        sp = head(fields)
        if (pairp(sp) and pairp(tail(sp))):
            nt = xa_ta_rw_type(nth(1, sp), submap, sdmap, tamap, tlim)
            tl = tail(tail(sp))
            return xa_ta_rw_struct_fields(tail(fields), submap, sdmap, tamap, tlim, cons(
                (
                    cons(
                        head(sp),
                        cons(nt, cons(xa_ta_rw_expr_eval(head(tl), submap, sdmap, tamap, tlim, None), tail(tl)))
                    )
                    if pairp(tl)
                    else cons(head(sp), cons(nt, tl))
                ),
                acc
            ))
        else:
            return xa_ta_rw_struct_fields(tail(fields), submap, sdmap, tamap, tlim, cons(sp, acc))

# Expands type aliases across all variant field lists of a `data` declaration, auto-promoting bare 0-arity
# declared/alias/builtin/type-param fields first (an improper variant or field tail is kept verbatim).
def xa_ta_rw_data_vars(vars, declstbl, tpset, submap, sdmap, tamap, tlim, acc):
    if (vars is None):
        return reverse(acc)
    elif (not pairp(vars)):
        return xa_rev_prepend(acc, vars)
    else:
        v = head(vars)
        if pairp(v):
            fspecs = xa_mac_rewrite_fields_type_promote(tail(v), declstbl, tpset, None)
            return xa_ta_rw_data_vars(tail(vars), declstbl, tpset, submap, sdmap, tamap, tlim, cons(cons(head(v), xa_ta_rw_struct_fields(fspecs, submap, sdmap, tamap, tlim, None)), acc))
        else:
            return xa_ta_rw_data_vars(tail(vars), declstbl, tpset, submap, sdmap, tamap, tlim, cons(v, acc))

# Populates a temporary `__typ_decl:` lookup table from struct/data/alias maps for single-field struct parsing.
def xa_ta_put_decls(ks, src, ista, stbl):
    if (ks is None):
        return stbl
    elif al_equal(head(ks), " ?nts"):
        return xa_ta_put_decls(tail(ks), src, ista, stbl)
    else:
        k = head(ks)
        v = tail(xa_avl_get(k, src))
        ar = (nth(0, v) if al_truthy(ista) else v)
        return xa_ta_put_decls(tail(ks), src, ista, xa_avl_put(("__typ_decl:" + k), [True, ar, None], stbl))

# Top-level type-alias expansion driver: strips `(type ...)` forms and expands aliases in all type positions.
def xa_ta_rw_top_loop(forms, sdmap, declstbl, tamap, tlim, acc):
    if (forms is None):
        return reverse(acc)
    else:
        f = head(forms)
        if (pairp(f) and symbolp(head(f))):
            hn = string_downcase(str(head(f)))
            if al_equal(hn, "type"):
                return xa_ta_rw_top_loop(tail(forms), sdmap, declstbl, tamap, tlim, acc)
            elif (al_equal(hn, "export") or
                al_equal(hn, "extern-c") or
                al_equal(hn, "export-c") or
                al_equal(hn, "__xa_mod_priv_meta") or
                al_equal(hn, "__xa_struct_meta") or
                al_equal(hn, "__xa_data_meta") or
                al_equal(hn, "__xa_type_meta") or
                al_equal(hn, "__xa_newtype_meta")):
                return xa_ta_rw_top_loop(tail(forms), sdmap, declstbl, tamap, tlim, cons(f, acc))
            elif al_equal(hn, "__xa_mod_top"):
                ni = xa_ta_rw_expr_eval(nth(2, f), None, sdmap, tamap, tlim, None)
                return xa_ta_rw_top_loop(tail(forms), sdmap, declstbl, tamap, tlim, cons([sym("__xa_mod_top"), nth(1, f), ni], acc))
            elif (al_equal(hn, "struct") or al_equal(hn, "defstruct")):
                hdr = nth(1, f)
                hinfo = xa_parse_type_hdr(hdr, "Struct error")
                tps = nth(2, hinfo)
                tpset = xa_str_list_to_avl(tps, None)
                sub0 = xa_ta_tpset_submap(tps, None)
                fields0 = xa_mac_struct_fields_in_with(f, declstbl, tpset)
                fields = xa_mac_rewrite_fields_type_promote(fields0, declstbl, tpset, None)
                nfields = xa_ta_rw_struct_fields(fields, sub0, sdmap, tamap, tlim, None)
                return xa_ta_rw_top_loop(tail(forms), sdmap, declstbl, tamap, tlim, cons(cons(head(f), cons(hdr, nfields)), acc))
            elif al_equal(hn, "data"):
                hdr = nth(1, f)
                hinfo = xa_parse_type_hdr(hdr, "Data error")
                tps = nth(2, hinfo)
                tpset = xa_str_list_to_avl(tps, None)
                sub0 = xa_ta_tpset_submap(tps, None)
                nvs = xa_ta_rw_data_vars(tail(tail(f)), declstbl, tpset, sub0, sdmap, tamap, tlim, None)
                return xa_ta_rw_top_loop(tail(forms), sdmap, declstbl, tamap, tlim, cons(cons(head(f), cons(hdr, nvs)), acc))
            elif (al_equal(hn, "def") or
                al_equal(hn, "def-") or
                al_equal(hn, "defun") or
                al_equal(hn, "defun-local")):
                hdr = nth(1, f)
                tps = (nth(2, xa_parse_fn_hdr(hdr, "Function error")) if pairp(hdr) else None)
                sub0 = xa_ta_tpset_submap(tps, None)
                nps = xa_ta_rw_params(nth(2, f), sub0, sdmap, tamap, tlim, None)
                sig = xa_split_defun_sig(tail(tail(tail(f))))
                hasret = nth(0, sig)
                nret = (xa_ta_rw_ret(nth(1, sig), sub0, sdmap, tamap, tlim) if al_truthy(hasret) else None)
                hascap = nth(2, sig)
                rawcap = nth(3, sig)
                body = nth(4, sig)
                nbody = (
                    xa_ta_rw_expr_list(body, sub0, sdmap, tamap, tlim, None)
                    if al_truthy(xa_rw_need_loop(0, body, None, 1))
                    else body
                )
                withcap = (cons(rawcap, nbody) if al_truthy(hascap) else nbody)
                nrest = (cons(sym("->"), cons(nret, withcap)) if al_truthy(hasret) else withcap)
                return xa_ta_rw_top_loop(tail(forms), sdmap, declstbl, tamap, tlim, cons(cons(head(f), cons(hdr, cons(nps, nrest))), acc))
            else:
                return xa_ta_rw_top_loop(tail(forms), sdmap, declstbl, tamap, tlim, cons(xa_ta_rw_expr_eval(f, None, sdmap, tamap, tlim, None), acc))
        else:
            return xa_ta_rw_top_loop(tail(forms), sdmap, declstbl, tamap, tlim, cons(f, acc))

# Expands all local and XIF-seeded type aliases across `forms` before struct/data collection and macro expansion.
def xa_expand_type_aliases_if(forms, ifm):
    return xa_expand_type_aliases_lim(forms, ifm, 0)

# Alias expansion under the size/work budgets selected by `nodelim` (> 0 in the Tier-1 sandbox, 0 for trusted builds),
# after refinement desugaring has turned every refined alias into a plain alias plus inline refinements.
def xa_expand_type_aliases_lim(forms, ifm, nodelim):
    return xa_ta_expand_lim_d(xa_ref_desugar_if(forms, ifm), ifm, nodelim)

# Desugared worker of `xa-expand-type-aliases-lim`: collects, validates and expands the unit's plain aliases.
def xa_ta_expand_lim_d(forms, ifm, nodelim):
    if (xa_ta_has_alias_p(forms, ifm) is None):
        return forms
    else:
        sdmap = xa_ta_collect_sd_loop(ifm, xa_ta_collect_sd_loop(forms, None))
        ta0 = xa_ta_seed_metas(ifm, sdmap, None)
        col = xa_ta_collect_aliases(forms, sdmap, ta0, None)
        tamap = head(col)
        order = tail(col)
        tlim = xa_ta_type_lim(nodelim)
        dst0 = xa_ta_put_decls(xa_avl_keys_stk([sdmap], None), sdmap, None, None)
        dst1 = xa_ta_put_decls(xa_avl_keys_stk([tamap], None), tamap, True, dst0)
        tmetas = xa_ta_validate_all(order, sdmap, dst0, tamap, True, tlim, xa_ta_total_lim(nodelim), None)
        return xa_append_fast(tmetas, xa_ta_rw_top_loop(forms, sdmap, dst1, tamap, tlim, None))

# Fails closed when a type alias seeded from ANOTHER compilation unit carries the legacy bare `t` refinement
# marker in slot 5 of its `__xa_type_meta` record (an interface that names a refined alias without serializing
# its predicate). A `(refine ...)` / `(ctr ...)` mark carries the predicate itself; the refinement pass seeded with
# the same metas (`xa-ref-desugar-if`) has validated it and lowered every use, so expansion proceeds.
def xa_ta_chk_foreign_refined(low, ent):
    if (pairp(ent) and
        al_equal(xa_list_len(ent), 4) and
        (not (nth(3, ent) is None)) and
        (xa_ref_mark_shape_p(nth(3, ent)) is None)):
        raise RuntimeError(("Type error: refined type alias " + (low + " is declared in another compilation unit; its refinement predicate does not cross a unit boundary")))
    else:
        return True

# Appends to each `__xa_type_meta` whose alias name has a refinement mark in `names` (`xa-ref-export-marks`) that
# mark as slot 5, so a sibling unit importing the alias keeps its predicate instead of reading the bare base type.
def xa_ta_mark_refined_metas(metas, names, acc):
    if (metas is None):
        return reverse(acc)
    else:
        m = head(metas)
        return xa_ta_mark_refined_metas(tail(metas), names, cons(
            (
                xa_append_fast(m, [xa_sb_get_val(string_downcase(nth(1, m)), names)])
                if (pairp(m) and
                    al_truthy(xa_proper_list_p(m)) and
                    al_equal(xa_list_len(m), 5) and
                    stringp(nth(1, m)) and
                    (not (xa_sb_get_val(string_downcase(nth(1, m)), names) is None)))
                else m
            ),
            acc
        ))

# The unit's own `(type ...)` aliases as validated `__xa_type_meta` records (expanded through sibling metas `ifm`),
# or nil, without rewriting the forms: sibling signature stubs that name a caller-defined alias expand with them.
def xa_ta_own_metas(forms0, ifm):
    if (xa_ta_has_alias_p(forms0, None) is None):
        return None
    else:
        return xa_ta_mark_refined_metas(xa_ta_own_metas_d(xa_ref_desugar_if(forms0, ifm), ifm), xa_ref_export_marks(forms0, ifm), None)

# Desugared worker of `xa-ta-own-metas`.
def xa_ta_own_metas_d(forms, ifm):
    if (xa_ta_has_alias_p(forms, None) is None):
        return None
    else:
        sdmap = xa_ta_collect_sd_loop(ifm, xa_ta_collect_sd_loop(forms, None))
        col = xa_ta_collect_aliases(forms, sdmap, xa_ta_seed_metas(ifm, sdmap, None), None)
        tamap = head(col)
        dst0 = xa_ta_put_decls(xa_avl_keys_stk([sdmap], None), sdmap, None, None)
        return xa_ta_validate_all(tail(col), sdmap, dst0, tamap, None, xa_ta_type_lim(0), xa_ta_total_lim(0), None)

# `xa-ta-xif-expand-if` seeded with sibling XIF metas `ifm` (interface phase 2): foreign aliases and struct/data names
# take part in expansion and single-field struct parsing, while only the unit's own aliases are returned as metas,
# each refined one carrying its serialized refinement mark.
def xa_ta_xif_expand_if(forms0, ifm):
    r = xa_ta_xif_expand_d(xa_ref_desugar_if(forms0, ifm), ifm)
    return cons(head(r), xa_ta_mark_refined_metas(tail(r), xa_ref_export_marks(forms0, ifm), None))

# Desugared worker of `xa-ta-xif-expand-if`.
def xa_ta_xif_expand_d(forms, ifm):
    if (xa_ta_has_alias_p(forms, ifm) is None):
        return cons(forms, None)
    else:
        sdmap = xa_ta_collect_sd_loop(ifm, xa_ta_collect_sd_loop(forms, None))
        col = xa_ta_collect_aliases(forms, sdmap, xa_ta_seed_metas(ifm, sdmap, None), None)
        tamap = head(col)
        order = tail(col)
        tlim = xa_ta_type_lim(0)
        dst0 = xa_ta_put_decls(xa_avl_keys_stk([sdmap], None), sdmap, None, None)
        dst1 = xa_ta_put_decls(xa_avl_keys_stk([tamap], None), tamap, True, dst0)
        tmetas = xa_ta_validate_all(order, sdmap, dst0, tamap, None, tlim, xa_ta_total_lim(0), None)
        return cons(xa_ta_rw_top_loop(forms, sdmap, dst1, tamap, tlim, None), tmetas)

# Collects structs/ADTs, expands all top-level sugar/match/struct forms under an optional node budget, and
# enforces privacy.
def xa_expand_macros_body(forms00, nodelim):
    return xa_expand_macros_post_b(xa_expand_macros_pre_b(forms00, nodelim), nodelim)

# Whole-program expansion up to (not including) trait Pass B: `(res0 pa stbl)`, with `pa` the Pass A result
# `(forms . ctx)` or nil when the program uses no trait syntax. The Wave-T14 template planner reads `res0`, the one
# point where every constrained generic is still a template written in fully expanded, module-qualified code.
def xa_expand_macros_pre_b(forms00, nodelim):
    forms0 = xa_ref_desugar(forms00)
    _pre = xa_mod_chk_privs_pre(forms0)
    need = xa_tr_needs_p(forms0)
    pa = (xa_tr_pass_a(forms0, xa_trat_refined_seed(forms00)) if al_truthy(need) else None)
    forms = xa_expand_type_aliases_lim((head(pa) if al_truthy(need) else forms0), None, nodelim)
    stbl0 = xa_trat_mac_assoc_map(pa, xa_mac_collect_structs(forms, None))
    stbl = (xa_avl_put("__sbx_nodelim", nodelim, stbl0) if (nodelim > 0) else stbl0)
    res0 = (
        lambda rf:
            xa_mac_expand_top_loop(rf, stbl, cons(1, cons(sym("lazy"), rf)), None)
    )(xa_nt_rw_forms(forms, stbl0))
    return [res0, pa, stbl]

# Finishes a `xa-expand-macros-pre-b` result: Pass B, the sandbox node-budget check and privacy enforcement.
def xa_expand_macros_post_b(pre, nodelim):
    res0 = nth(0, pre)
    pa = nth(1, pre)
    res = (res0 if (pa is None) else xa_tr_pass_b(res0, tail(pa)))
    _chk = (xa_mac_sbx_chk(res, nth(2, pre)) if (nodelim > 0) else True)
    return xa_mod_enforce_privs_opts(res, None)

# Bounded macro-expansion entry point that skips the pass only when `xa-mac-top-needs-p` finds no expandable forms
# and `xa-tr-needs-p` finds neither trait syntax nor a binder taking the reserved `__xat_` namespace: a unit of
# plain `defun` / `defun-local` / `extern-c` forms still reaches Pass A's reserved-name check, so it can never
# define an impl helper or specialization name another unit links against.
def xa_expand_macros_lim(forms, nodelim):
    if ((xa_mac_top_needs_p(forms) is None) and (xa_tr_needs_p(forms) is None)):
        return forms
    else:
        return xa_expand_macros_body(forms, nodelim)

# Unbounded macro-expansion entry point used by whole-program AOT and JIT compilation.
def xa_expand_macros(forms):
    return xa_expand_macros_lim(forms, 0)

# Returns the module's AIR quote-label table (metadata slot 22): `vec` data label -> list of `(payload . quote-id)`.
def xa_cmod_xcmqlbls(item):
    return al_at(tail(tail(tail(item))), 22)

# Returns the `-g` debug-info request (nil, or t when the ELF finisher must hand back its layout for DWARF).
def xa_cmod_xcmdbg(item):
    return al_at(tail(tail(tail(item))), 23)

# Finds the quote id recorded for the data entry whose payload object is `payload` (identity, not contents).
def xa_cmod_qlbl_find(ents, payload):
    if (ents is None):
        return None
    elif al_eq(head(head(ents)), payload):
        return tail(head(ents))
    else:
        return xa_cmod_qlbl_find(tail(ents), payload)

# Quote id already registered for `vec` data label `lbl` with this payload, or nil; matching the payload object too
# keeps two data namespaces that reuse one label name inside a module apart.
def xa_cmod_quote_lbl_get(lbl, payload, mod):
    tbl = xa_cmod_xcmqlbls(mod)
    if (tbl is None):
        return None
    else:
        return xa_cmod_qlbl_find(xa_sb_get_val(str(lbl), tbl), payload)

# Registers normalized datum `qval` of `vec` data label `lbl` once per module, returning `(quote-id . mod)`: inlined
# copies, the out-of-line copy and other functions' references to the label share one `xq_` object, so `eq` holds.
def xa_cmod_add_quote_lbl(lbl, payload, qval, mod):
    hit = xa_cmod_quote_lbl_get(lbl, payload, mod)
    if (not (hit is None)):
        return cons(hit, mod)
    else:
        key = str(lbl)
        pr = xa_cmod_add_quote(qval, mod)
        mod2 = tail(pr)
        v = tail(tail(tail(mod2)))
        tbl = al_at(v, 22)
        return cons(
            head(pr),
            xa_cmod_with_v(
                mod2,
                map_put(v, 22, xa_sb_put(key, cons(cons(payload, head(pr)), xa_sb_get_val(key, tbl)), tbl))
            )
        )

# Pre-registers the quote of one `vec` or finite `f64` data entry so inlined and parallel references share one object.
def xa_cmod_prereg_quote(lbl, kind, payload, mod):
    if ((al_equal(kind, "vec") or
            (al_equal(kind, "f64") and
                f64p(payload) and
                (xa_be_x64_float_special_bits(f64_to_str(payload)) is None))) and
        (xa_cmod_quote_lbl_get(lbl, payload, mod) is None)):
        return tail(xa_cmod_add_quote_lbl(lbl, payload, xa_be_x64_norm_qval(payload), mod))
    else:
        return mod

# `xa-cmod-prereg-quote` for one AIR module data item `(label kind payload)`, run on the parent module before
# parallel codegen workers fork so every worker resolves the label to the parent's single quote.
def xa_cmod_prereg_quote_item(it, mod):
    return xa_cmod_prereg_quote(nth(0, it), str(nth(1, it)), nth(2, it), mod)

# Pre-registers the `vec` entries among labels `ks` of `data-map` (label -> `(kind payload)`) in list order.
def xa_cmod_prereg_quote_keys(ks, data_map, mod):
    if (ks is None):
        return mod
    else:
        e = data_map.get(head(ks))
        return xa_cmod_prereg_quote_keys(tail(ks), data_map, (xa_cmod_prereg_quote(head(ks), str(nth(0, e)), nth(1, e), mod) if pairp(e) else mod))

# Data-map form of `xa-cmod-prereg-quote-item` (canonical `map-keys` order) for parallel codegen paths whose caller
# holds no module data list.
def xa_cmod_prereg_quote_dm(data_map, mod):
    if (data_map is None):
        return mod
    else:
        return xa_cmod_prereg_quote_keys(map_keys(data_map), data_map, mod)

