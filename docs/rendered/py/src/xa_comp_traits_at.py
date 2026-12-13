# [Alien pure view (python) | 115 fns, 0 structs | 0 effectful]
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

# Prefix of every synthetic rigid parameter a projection over template variables becomes in a check copy.
def xa_trat_skolem_pfx():
    return "__xat_at_"

# Tests whether a type expression is a projection: a list headed by a declared associated type name.
def xa_trat_proj_p(x, ctx):
    return (
        (
            (xa_sb_has_p(("at:" + string_downcase(str(head(x)))), ctx) if (not (head(x) is None)) else None)
            if symbolp(head(x))
            else None
        )
        if pairp(x)
        else None
    )

# Owning trait of an associated type name, or nil.
def xa_trat_owner(alow, ctx):
    h = xa_avl_get(("at:" + alow), ctx)
    if (h is None):
        return None
    else:
        return tail(h)

# Registers each associated type of a trait in the program-wide member namespace.
def xa_trat_add_names(assocs, tlow, ctx):
    if (pairp(assocs) is None):
        return ctx
    else:
        return xa_trat_add_names(tail(assocs), tlow, xa_avl_put(" ?hasat", True, xa_avl_put(("at:" + head(head(assocs))), tlow, ctx)))

# Validates the bounds of an associated type declaration: single-parameter traits already declared.
def xa_trat_bounds(xs, adisp, disp, ctx, acc):
    if (xs is None):
        return reverse(acc)
    elif ((
        pairp(xs) and
        (
            symbolp(head(xs)) and
            (al_bool((not (head(xs) is None))) and al_bool((xa_trmp_kw_p(head(xs)) is None)))
        )
    ) is None):
        raise RuntimeError(("Trait error: malformed bound of associated type " + (adisp + (" in trait " + disp))))
    else:
        blow = string_downcase(str(head(xs)))
        br = xa_trmp_trec(blow, ctx)
        if ((br is None) and al_truthy(xa_sb_has_p(" ?iface", ctx))):
            return xa_trat_bounds(tail(xs), adisp, disp, ctx, cons(blow, acc))
        elif (br is None):
            raise RuntimeError(("Trait error: unknown trait " + (str(head(xs)) + (" bounding associated type " + adisp))))
        else:
            _a = xa_trmp_chk_arity(str(head(xs)), xa_trmp_trec_n(br), 1)
            return xa_trat_bounds(tail(xs), adisp, disp, ctx, cons(blow, acc))

# Diagnostic for an associated type name that collides with another declaration.
def xa_trat_collide(adisp, disp, what):
    raise RuntimeError(("Trait error: associated type " + (adisp + (" of trait " + (disp + (" collides with " + what))))))

# Validates the name of one associated type against the Section 3.2 namespace rule.
def xa_trat_chk_name(nm, adisp, disp, tps, ctx, seen):
    base = xa_tr_base_name(nm)
    mh = xa_avl_get(("m:" + nm), ctx)
    ah = xa_avl_get(("at:" + nm), ctx)
    if ((xa_tr_qual_name_ok_p(nm) is None) or
        al_truthy(xa_tr_reserved_name_p(nm)) or
        al_equal(al_at(adisp, 0), 33)):
        raise RuntimeError(("Trait error: invalid associated type name " + (adisp + (" in trait " + disp))))
    elif (al_truthy(xa_prim_type_name_p(base)) or al_equal(base, "record")):
        return xa_trat_collide(adisp, disp, ("builtin type " + base))
    elif al_truthy(xa_str_in_list_p(nm, tps)):
        return xa_trat_collide(adisp, disp, ("type parameter " + nm))
    elif (al_truthy(xa_sb_has_p(("ty:" + nm), ctx)) or al_truthy(xa_sb_has_p(("tya:" + nm), ctx))):
        return xa_trat_collide(adisp, disp, ("type " + nm))
    elif (not (mh is None)):
        return xa_trat_collide(adisp, disp, ("trait " + tail(mh)))
    elif (not (ah is None)):
        return xa_trat_collide(adisp, disp, ("trait " + tail(ah)))
    elif al_truthy(xa_sb_has_p(nm, seen)):
        raise RuntimeError(("Trait error: duplicate associated type " + (adisp + (" in trait " + disp))))
    else:
        return True

# Validates every `(:type Name Bound ...)` entry of a trait into `((name-low disp (bound-low ...)) ...)`.
def xa_trat_parse_decls(es, disp, tlow, tps, ctx, seen, acc):
    if (pairp(es) is None):
        return reverse(acc)
    else:
        e = head(es)
        _sh = (
            True
            if (al_truthy(xa_proper_list_p(e)) and
                pairp(tail(e)) and
                symbolp(nth(1, e)) and
                (not (nth(1, e) is None)) and
                (xa_trmp_kw_p(nth(1, e)) is None) and
                (xa_decl_name_bad_p(nth(1, e)) is None))
            else raise_err(("Trait error: malformed associated type declaration " + (format_sexp(e) + (" in trait " + disp))))
        )
        adisp = str(nth(1, e))
        nm = string_downcase(adisp)
        _n = xa_trat_chk_name(nm, adisp, disp, tps, ctx, seen)
        bs = xa_trat_bounds(tail(tail(e)), adisp, disp, ctx, None)
        return xa_trat_parse_decls(tail(es), disp, tlow, tps, ctx, xa_avl_put(nm, True, seen), cons([nm, adisp, bs], acc))

# Replacement map of the bare associated type names of a trait (`elem` -> `(Elem a b)`) when `binds` is nil, or
# of an impl's bindings (`elem` -> its bound type) otherwise.
def xa_trat_bare_env(assocs, tps, binds, acc):
    if (pairp(assocs) is None):
        return acc
    else:
        a = head(assocs)
        rep = (
            cons(string_to_symbol(nth(1, a)), xa_tr_syms(tps, None))
            if (binds is None)
            else xa_trat_bind_of(head(a), binds)
        )
        return xa_trat_bare_env(tail(assocs), tps, binds, (acc if (rep is None) else xa_avl_put(head(a), rep, acc)))

# Bound type of one associated type in an impl's `((name . type) ...)` bindings, or nil.
def xa_trat_bind_of(nm, binds):
    if (pairp(binds) is None):
        return None
    elif al_equal(nm, head(head(binds))):
        return tail(head(binds))
    else:
        return xa_trat_bind_of(nm, tail(binds))

# Rewrites the bare associated type names of a type expression through `env`, leaving the head of an explicit
# projection in place so `(Elem c)` stays a projection.
def xa_trat_bare_ty(ty, env):
    if (ty is None):
        return ty
    elif symbolp(ty):
        h = xa_avl_get(string_downcase(str(ty)), env)
        if (h is None):
            return ty
        else:
            return tail(h)
    elif (pairp(ty) and
        symbolp(head(ty)) and
        (not (head(ty) is None)) and
        al_truthy(xa_sb_has_p(string_downcase(str(head(ty))), env))):
        return cons(head(ty), xa_trat_bare_list(tail(ty), env, None))
    elif pairp(ty):
        return xa_trat_bare_list(ty, env, None)
    else:
        return ty

# Spine walk of `xa-trat-bare-ty`, preserving a dotted tail.
def xa_trat_bare_list(xs, env, acc):
    if (xs is None):
        return reverse(acc)
    elif (pairp(xs) is None):
        return xa_tr_rev_onto(acc, xa_trat_bare_ty1(xs, env))
    else:
        return xa_trat_bare_list(tail(xs), env, cons(xa_trat_bare_ty1(head(xs), env), acc))

# Indirection keeping `xa-trat-bare-ty` free of non-tail direct self-recursion.
def xa_trat_bare_ty1(ty, env):
    return xa_trat_bare_ty(ty, env)

# Rewrites bare associated type names inside the method entries of a trait (`binds` nil) or the method
# definitions of an impl: signature types directly, and the type annotations of a default body through the
# `xa-tr-dm-subst` walker in its environment mode.
def xa_trat_expand_bare_ms(ms, assocs, tps, binds):
    env = xa_trat_bare_env(assocs, tps, binds, None)
    if (env is None):
        return ms
    else:
        return xa_trat_bare_ms_loop(ms, env, None)

# Rewrites each method entry of `xa-trat-expand-bare-ms`.
def xa_trat_bare_ms_loop(ms, env, acc):
    if (pairp(ms) is None):
        return reverse(acc)
    else:
        return xa_trat_bare_ms_loop(tail(ms), env, cons(xa_trat_bare_entry(head(ms), env), acc))

# Rewrites one method entry: `(def m params -> R body ...)` (default or impl method) or `(m params -> R ...)`.
def xa_trat_bare_entry(m, env):
    if ((
        ((symbolp(head(m)) and pairp(tail(m))) if al_truthy(xa_proper_list_p(m)) else None)
        if pairp(m)
        else None
    ) is None):
        return m
    elif (al_truthy(xa_str_in(xa_tr_base_name(string_downcase(str(head(m)))), "def", "defun")) and
        pairp(tail(tail(m)))):
        return cons(head(m), cons(nth(1, m), xa_trat_bare_sig(tail(tail(m)), env, True)))
    else:
        return cons(head(m), xa_trat_bare_sig(tail(m), env, None))

# Rewrites `(params -> R rest ...)`: parameter types, the return type and, with `body`, the rest through the
# annotation walker; without it the rest (effects and contracts) is kept.
def xa_trat_bare_sig(xs, env, body):
    ps = head(xs)
    nps = (
        xa_tr_dm_binders(ps, None, xa_avl_put(" ?bare", env, None), None)
        if al_truthy(xa_proper_list_p(ps))
        else ps
    )
    rest = tail(xs)
    if (pairp(rest) and symbolp(head(rest)) and al_equal(str(head(rest)), "->") and pairp(tail(rest))):
        return cons(
            nps,
            cons(
                head(rest),
                cons(
                    xa_trat_bare_ty(nth(1, rest), env),
                    (
                        xa_tr_dm_subst(tail(tail(rest)), None, xa_avl_put(" ?bare", env, None))
                        if al_truthy(body)
                        else tail(tail(rest))
                    )
                )
            )
        )
    else:
        return cons(
            nps,
            (xa_tr_dm_subst(rest, None, xa_avl_put(" ?bare", env, None)) if al_truthy(body) else rest)
        )

# The declaration of the associated type a binding names (matched by base name, so a module-qualified trait's
# `m/elem` and an impl's bare `Elem` agree), or nil.
def xa_trat_find_decl(nm, assocs):
    if (assocs is None):
        return None
    elif al_equal(xa_tr_base_name(head(head(assocs))), xa_tr_base_name(nm)):
        return head(assocs)
    else:
        return xa_trat_find_decl(nm, tail(assocs))

# Validates every `(:type Name T)` entry of an impl into `((name-low . T) ...)`: each associated type of the trait
# bound exactly once, by a closed type over the impl's own variables (Section 3.3).
def xa_trat_parse_bindings(es, trec, tdisp, tydisp, ivs, ctx, acc):
    if (pairp(es) is None):
        return xa_trat_chk_all_bound(xa_trmp_trec_assocs(trec), acc, tdisp, tydisp)
    else:
        e = head(es)
        _sh = (
            True
            if (al_truthy(xa_proper_list_p(e)) and
                al_equal(xa_list_len(e), 3) and
                symbolp(nth(1, e)) and
                (not (nth(1, e) is None)))
            else raise_err(("Impl error: malformed associated type binding " + (format_sexp(e) + (" in impl of trait " + (tdisp + (" for " + tydisp))))))
        )
        d = xa_trat_find_decl(string_downcase(str(nth(1, e))), xa_trmp_trec_assocs(trec))
        _k = (
            raise_err(("Impl error: trait " + (tdisp + (" has no associated type " + str(nth(1, e))))))
            if (d is None)
            else True
        )
        _dup = (
            True
            if (xa_trat_bind_of(head(d), acc) is None)
            else raise_err(("Impl error: duplicate binding of associated type " + (nth(1, d) + (" in impl of trait " + (tdisp + (" for " + tydisp))))))
        )
        ty = xa_tr_exp_ty(nth(2, e), ivs, ctx)
        _v = xa_trat_chk_binding(nth(2, e), nth(1, d), ivs, ctx)
        _ve = xa_trat_chk_binding(ty, nth(1, d), ivs, ctx)
        return xa_trat_parse_bindings(tail(es), trec, tdisp, tydisp, ivs, ctx, cons(cons(head(d), ty), acc))

# Fails when an impl leaves an associated type of its trait unbound.
def xa_trat_chk_all_bound(assocs, binds, tdisp, tydisp):
    if (assocs is None):
        return reverse(binds)
    elif (xa_trat_bind_of(head(head(assocs)), binds) is None):
        raise RuntimeError(("Impl error: impl of trait " + (tdisp + (" for " + (tydisp + (" does not bind associated type " + nth(1, head(assocs))))))))
    else:
        return xa_trat_chk_all_bound(tail(assocs), binds, tdisp, tydisp)

# Tests whether a type alias name is a refinement alias `(type Port (i64 p pred))`.
def xa_trat_refined_alias_p(nm, ctx):
    h = xa_avl_get(("tyar:" + nm), ctx)
    return (tail(h) if al_truthy(h) else None)

# Validates the shape of one associated type binding: no uniqueness annotation, no effect, length or row
# variable the impl does not declare (it declares none), and no refined alias.
def xa_trat_chk_binding(ty, adisp, ivs, ctx):
    return xa_trat_chk_bind_loop([ty], ty, adisp, ivs, ctx)

# Diagnostic for a binding naming an undeclared variable.
def xa_trat_undeclared(whole, x):
    raise RuntimeError(("Type error: associated type binding " + (format_sexp(whole) + (" names undeclared variable " + str(x)))))

# Explicit-stack walk of `xa-trat-chk-binding` over the type positions of a binding.
def xa_trat_chk_bind_loop(stk, whole, adisp, ivs, ctx):
    if (stk is None):
        return True
    else:
        x = head(stk)
        rem = tail(stk)
        if ((x is None) or numberp(x) or stringp(x)):
            return xa_trat_chk_bind_loop(rem, whole, adisp, ivs, ctx)
        elif symbolp(x):
            _s = xa_trat_chk_bind_sym(x, whole, adisp, ivs, ctx)
            return xa_trat_chk_bind_loop(rem, whole, adisp, ivs, ctx)
        elif ((
            (
                (symbolp(head(x)) and al_bool((not (head(x) is None))))
                if al_truthy(xa_proper_list_p(x))
                else None
            )
            if pairp(x)
            else None
        ) is None):
            return xa_trat_undeclared(whole, format_sexp(x))
        else:
            return xa_trat_chk_bind_loop(xa_append_fast(xa_trat_bind_kids(x, whole, adisp, ivs, ctx), rem), whole, adisp, ivs, ctx)

# Pushes the type positions of one compound binding type onto the walk stack, after checking its head.
def xa_trat_bind_kids(x, whole, adisp, ivs, ctx):
    h = string_downcase(str(head(x)))
    if al_equal(al_at(h, 0), 33):
        raise RuntimeError(("Type error: associated type " + (adisp + " cannot be bound to a unique type")))
    elif al_equal(h, "quote"):
        return None
    elif al_equal(h, "record"):
        return xa_trat_bind_rec_kids(x, whole)
    elif (al_equal(h, "dyn") and al_equal(xa_list_len(x), 2)):
        return xa_trat_bind_dyn_kids(nth(1, x), whole, adisp, ctx)
    elif al_truthy(xa_trdyn_name_p(h)):
        return xa_trat_dyn_eff_kids(tail(x), None)
    elif (not (xa_vecn_parse(x) is None)):
        pr = xa_vecn_parse(x)
        if (xa_vecn_len_ok_p(nth(2, pr)) is None):
            return xa_trat_undeclared(whole, nth(2, pr))
        elif al_equal(nth(0, pr), "vec"):
            return [nth(1, pr)]
        else:
            return None
    elif (al_equal(h, "fn") and pairp(tail(x)) and al_truthy(xa_proper_list_p(nth(1, x)))):
        return xa_append_fast(nth(1, x), xa_trat_fn_tail(tail(tail(x))))
    elif al_truthy(xa_trat_refined_alias_p(h, ctx)):
        raise RuntimeError(("Type error: associated type " + (adisp + (" cannot be bound to the refined alias " + (str(head(x)) + "; bind its base type")))))
    elif (al_truthy(xa_builtin_type_ctor_p(h)) or
        al_truthy(xa_sb_has_p(("ty:" + h), ctx)) or
        al_truthy(xa_sb_has_p(("tya:" + h), ctx)) or
        al_truthy(xa_sb_has_p(("at:" + h), ctx))):
        return tail(x)
    else:
        return xa_trat_undeclared(whole, format_sexp(head(x)))

# Wave-T15 A+B: type positions of a structural record binding `(record (:k T) ... [&open])`: its field types (the
# field grammar checked by `xa-rec-parse`). A binding names no row variable (Section 3.3), not even an impl variable.
def xa_trat_bind_rec_kids(x, whole):
    rv = xa_rec_p_row(xa_rec_parse(x))
    if (not (rv is None)):
        return xa_trat_undeclared(whole, rv)
    else:
        return xa_rec_raw_field_types(x)

# Type positions of a `(dyn spec)` associated type binding: validates the spec's trait and collects its effect
# arguments and associated-type binding values for the binding walk.
def xa_trat_bind_dyn_kids(spec, whole, adisp, ctx):
    p = xa_trdyn_spec_parse(spec)
    tlow = nth(0, p)
    _k = (
        raise_err(("Type error: unknown trait " + (tlow + " in a dyn type")))
        if (xa_trmp_trec(tlow, ctx) is None)
        else True
    )
    return xa_trat_dyn_eff_kids(nth(1, p), xa_trat_dyn_val_kids(nth(2, p), None))

# Collects the value types of `(name . type)` associated-type bindings inside a `(dyn ...)` spec.
def xa_trat_dyn_val_kids(bs, acc):
    if (bs is None):
        return acc
    else:
        return xa_trat_dyn_val_kids(tail(bs), cons(tail(head(bs)), acc))

# Flattens `(dyn ...)` effect arguments (bare `!cap` or `(!cap1 !cap2)`) onto `acc` for symbol validation.
def xa_trat_dyn_eff_kids(es, acc):
    if (es is None):
        return acc
    elif pairp(head(es)):
        return xa_trat_dyn_eff_kids(tail(es), xa_append_fast(head(es), acc))
    else:
        return xa_trat_dyn_eff_kids(tail(es), cons(head(es), acc))

# Type positions of a function type's tail `(R [effects])`: the return type, and each effect token of a
# concrete effect list on its own (so `(!io !fs)` is read as effects, never as a unique type).
def xa_trat_fn_tail(xs):
    if (pairp(xs) is None):
        return None
    elif (pairp(tail(xs)) and
        pairp(nth(1, xs)) and
        al_truthy(xa_proper_list_p(nth(1, xs))) and
        symbolp(head(nth(1, xs))) and
        al_truthy(xa_sym_bang_p(head(nth(1, xs))))):
        return cons(head(xs), xa_append_fast(nth(1, xs), tail(tail(xs))))
    else:
        return xs

# Checks one symbol in a type position of a binding: a declared or builtin type, an impl variable, a projection
# head or a concrete capability; a uniqueness annotation or any other name is rejected.
def xa_trat_chk_bind_sym(x, whole, adisp, ivs, ctx):
    raw = str(x)
    low = string_downcase(raw)
    if al_equal(al_at(raw, 0), 33):
        k = xa_eff_token_name(x)
        if al_eq(k, sym("cap")):
            return True
        elif (k is None):
            raise RuntimeError(("Type error: associated type " + (adisp + " cannot be bound to a unique type")))
        else:
            return xa_trat_undeclared(whole, raw)
    elif al_truthy(xa_trat_refined_alias_p(low, ctx)):
        raise RuntimeError(("Type error: associated type " + (adisp + (" cannot be bound to the refined alias " + (raw + "; bind its base type")))))
    elif (al_truthy(xa_str_in_list_p(low, ivs)) or
        al_truthy(xa_prim_type_name_p(low)) or
        al_truthy(xa_sb_has_p(("ty:" + low), ctx)) or
        al_truthy(xa_sb_has_p(("tya:" + low), ctx)) or
        al_truthy(xa_sb_has_p(("at:" + low), ctx)) or
        al_truthy(xa_trdyn_name_p(low)) or
        al_truthy(xa_str_in(low, "t", "nil"))):
        return True
    else:
        return xa_trat_undeclared(whole, raw)

# Records a `(type Name body)` alias name for the namespace checks (`tya:`), and `tyar:` when its body is a
# refinement `(Base var pred)` or mentions any refined alias, which an associated type binding may not name.
def xa_trat_note_alias(f, disp, ctx):
    low = string_downcase(disp)
    hdr = nth(1, f)
    tps = (xa_str_list_to_avl(xa_tr_hdr_tvs(tail(hdr), None), None) if pairp(hdr) else None)
    b = (nth(2, f) if pairp(tail(tail(f))) else None)
    ref = (
        (
            (al_equal(xa_list_len(b), 3) and (symbolp(nth(1, b)) and pairp(nth(2, b))))
            if al_truthy(xa_proper_list_p(b))
            else None
        )
        if pairp(b)
        else None
    )
    return xa_avl_put(
        ("tyar:" + low),
        (
            ref
            if al_truthy(ref)
            else al_or(xa_trat_refined_alias_p(low, ctx), lambda: xa_trat_ty_has_ref_p([b], tps, None, ctx))
        ),
        xa_avl_put(("tya:" + low), disp, ctx)
    )

# Diagnostic of an exhausted shared work budget.
def xa_trat_budget_err(tlow, ctx):
    raise RuntimeError(("Type error: trait resolution for " + (xa_tr_trait_disp(tlow, ctx) + " exceeded its work budget")))

# Normalizes every projection inside a type expression whose arguments select an impl: `self` (an impl's own
# `(trait patterns bindings)` while it is being lowered) first, then the concrete `ab:` bindings and the
# parameterized `pp:` records. A projection no impl selects is kept (abstract), with normalized arguments.
# Returns the normalized type; the work budget and the active-path visited set fail closed on a cycle.
def xa_trat_normalize(ty, ctx, self):
    if ((pairp(ty) is None) or (xa_trat_has_proj_p(ty, ctx) is None)):
        return ty
    else:
        return head(xa_trat_norm(ty, ctx, self, xa_trmp_budget(), None))

# Tests whether a type expression contains any projection.
def xa_trat_has_proj_p(ty, ctx):
    return xa_trat_has_proj_loop([ty], ctx)

# Explicit-stack walk of `xa-trat-has-proj-p`.
def xa_trat_has_proj_loop(stk, ctx):
    if (stk is None):
        return None
    elif (pairp(head(stk)) is None):
        return xa_trat_has_proj_loop(tail(stk), ctx)
    elif al_truthy(xa_trat_proj_p(head(stk), ctx)):
        return True
    else:
        return xa_trat_has_proj_loop(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), ctx)

# Normalizes one type under a budget and a visited path, returning `(type . budget)`.
def xa_trat_norm(ty, ctx, self, bud, path):
    if (pairp(ty) is None):
        return cons(ty, bud)
    elif al_truthy(xa_trat_proj_p(ty, ctx)):
        ra = xa_trat_norm_list(tail(ty), ctx, self, bud, path, None)
        return xa_trat_norm_proj(cons(head(ty), head(ra)), ctx, self, tail(ra), path)
    else:
        ra = xa_trat_norm_list(ty, ctx, self, bud, path, None)
        return cons(head(ra), tail(ra))

# Normalizes each element of a list, threading the budget; returns `(list . budget)` (a dotted tail is kept).
def xa_trat_norm_list(xs, ctx, self, bud, path, acc):
    if (xs is None):
        return cons(reverse(acc), bud)
    elif (pairp(xs) is None):
        return cons(xa_tr_rev_onto(acc, xs), bud)
    else:
        r = xa_trat_norm1(head(xs), ctx, self, bud, path)
        return xa_trat_norm_list(tail(xs), ctx, self, tail(r), path, cons(head(r), acc))

# Indirection keeping `xa-trat-norm` free of non-tail direct self-recursion.
def xa_trat_norm1(ty, ctx, self, bud, path):
    return xa_trat_norm(ty, ctx, self, bud, path)

# Resolves one projection whose arguments are already normalized: the bound type of the impl its arguments
# select, normalized in turn; the projection itself when no impl is selected.
def xa_trat_norm_proj(p, ctx, self, bud, path):
    alow = string_downcase(str(head(p)))
    tlow = xa_trat_owner(alow, ctx)
    trec = xa_trmp_trec(tlow, ctx)
    _ar = xa_trmp_chk_arity(str(head(p)), xa_trmp_trec_n(trec), xa_list_len(tail(p)))
    key = ("normalize|" + xa_tr_k3(tlow, format_sexp(xa_trmp_keys(tail(p), None)), alow))
    _b = (xa_trat_budget_err(tlow, ctx) if (bud <= 0) else True)
    _c = (
        raise_err(("Type error: trait resolution for " + (xa_tr_trait_disp(tlow, ctx) + " is cyclic")))
        if al_truthy(xa_str_in_list_p(key, path))
        else True
    )
    hit = xa_trat_lookup(alow, tlow, tail(p), ctx, self)
    if (hit is None):
        return cons(p, (bud - 1))
    else:
        return xa_trat_norm1(hit, ctx, self, (bud - 1), cons(key, path))

# Bound type of associated type `alow` at the argument tuple `tys` of trait `tlow`, or nil when no impl matches.
def xa_trat_lookup(alow, tlow, tys, ctx, self):
    sh = (
        xa_trmp_pats_match(nth(1, self), tys, None)
        if (al_truthy(self) and al_equal(nth(0, self), tlow))
        else sym("fail")
    )
    ident = (xa_trmp_tuple_ident(tys) if al_truthy(xa_trmp_closed_tuple_p(tys)) else None)
    ab = (None if (ident is None) else xa_avl_get(("ab:" + xa_tr_k2(tlow, ident)), ctx))
    if (al_eq(sh, sym("fail")) is None):
        return xa_trat_bound_in(alow, nth(2, self), sh)
    elif (not (ab is None)):
        return xa_trat_must_bind(alow, tlow, tys, xa_trat_bound_in(alow, tail(ab), None), ctx)
    elif (al_truthy(ident) and al_truthy(xa_sb_has_p(("i:" + xa_tr_k2(tlow, ident)), ctx))):
        return xa_trat_must_bind(alow, tlow, tys, None, ctx)
    else:
        return xa_trat_lookup_pp(alow, tys, xa_trmp_pp_of(tlow, ctx), ctx)

# A selected impl that lacks the binding (an impl seeded from a sibling unit whose own compile rejects it) fails
# with the same diagnostic that compile reports, whichever unit is built first.
def xa_trat_must_bind(alow, tlow, tys, b, ctx):
    if (b is None):
        raise RuntimeError(("Impl error: impl of trait " + (xa_tr_trait_disp(tlow, ctx) + (" for " + ((xa_tr_ty_show(head(tys)) if (tail(tys) is None) else xa_trmp_tuple_show(tys)) + (" does not bind associated type " + alow))))))
    else:
        return b

# Searches the parameterized impls of a trait for one whose patterns match a tuple.
def xa_trat_lookup_pp(alow, tys, pps, ctx):
    if (pps is None):
        return None
    else:
        env = xa_trmp_pats_match(head(head(pps)), tys, None)
        if al_eq(env, sym("fail")):
            return xa_trat_lookup_pp(alow, tys, tail(pps), ctx)
        elif (al_truthy(xa_trmp_closed_tuple_p(tys)) and
            (xa_tr_has_cps_p(nth(1, head(pps)), xa_tr_env_tys(nth(1, head(pps)), env, None), ctx, 1) is None)):
            raise RuntimeError(("Type error: types " + (xa_trmp_tuple_show(tys) + (" do not satisfy the element constraints of the impl that would bind associated type " + alow))))
        else:
            return xa_trat_bound_in(alow, nth(3, head(pps)), env)

# One binding of an impl's bindings, instantiated at the pattern environment `env` (nil when none).
def xa_trat_bound_in(alow, binds, env):
    b = xa_trat_bind_of_base(alow, binds)
    if (b is None):
        return None
    elif (env is None):
        return b
    else:
        return xa_tr_subst_env(b, env)

# One binding by base name.
def xa_trat_bind_of_base(nm, binds):
    if (pairp(binds) is None):
        return None
    elif al_equal(xa_tr_base_name(head(head(binds))), xa_tr_base_name(nm)):
        return tail(head(binds))
    else:
        return xa_trat_bind_of_base(nm, tail(binds))

# Normalizes the projections of a type the rewriter computed; inside a template's abstract check copy (`" ?abs"`)
# a projection still open over the template's variables becomes its synthetic rigid parameter, or the type an
# equality constraint (`" ?eqs"`) fixes it to. The identity when the program declares no associated type. The
# type parameters still bound in `tps` are protected while impls are selected (`xa-trmp-norm-prot`).
def xa_trat_fix_ty(ty, tps, ctx):
    if ((pairp(ty) is None) or (xa_sb_has_p(" ?hasat", ctx) is None)):
        return ty
    else:
        n = xa_trmp_norm_prot(ty, tps, ctx)
        if al_truthy(xa_tr_abs_p(tps)):
            return xa_trat_skolemize(n, tps, ctx)
        else:
            return n

# Replaces every open projection of a normalized type by its equality-constrained type or synthetic parameter.
def xa_trat_skolemize(ty, tps, ctx):
    if (pairp(ty) is None):
        return ty
    elif (al_truthy(xa_trat_proj_p(ty, ctx)) and al_truthy(xa_tr_ty_open_p(ty, tps))):
        eh = xa_avl_get(" ?eqs", tps)
        hit = (None if (eh is None) else xa_trat_eq_lookup(xa_tr_ty_key(ty), tail(eh)))
        if (hit is None):
            return string_to_symbol(xa_trat_skolem_name(ty))
        elif al_truthy(xa_avl_get(" ?eqv", tps)):
            return hit
        else:
            return xa_trat_skolemize1(hit, xa_avl_put(" ?eqv", True, tps), ctx)
    else:
        return xa_trat_skolem_list(ty, tps, ctx, None)

# Spine walk of `xa-trat-skolemize`.
def xa_trat_skolem_list(xs, tps, ctx, acc):
    if (xs is None):
        return reverse(acc)
    elif (pairp(xs) is None):
        return xa_tr_rev_onto(acc, xs)
    else:
        return xa_trat_skolem_list(tail(xs), tps, ctx, cons(xa_trat_skolemize1(head(xs), tps, ctx), acc))

# Indirection keeping `xa-trat-skolemize` free of non-tail direct self-recursion.
def xa_trat_skolemize1(ty, tps, ctx):
    return xa_trat_skolemize(ty, tps, ctx)

# Type an equality constraint `((projection-key . T) ...)` fixes a projection to, or nil.
def xa_trat_eq_lookup(k, eqs):
    if (eqs is None):
        return None
    elif al_equal(k, head(head(eqs))):
        return tail(head(eqs))
    else:
        return xa_trat_eq_lookup(k, tail(eqs))

# Name of the synthetic rigid parameter of a projection: `__xat_at_<name>_<arg>...` (z-encoded components), so
# equal projections share one name and no user name can take it (`__xat_` is reserved).
def xa_trat_skolem_name(p):
    return (xa_trat_skolem_pfx() + (xa_tr_zenc(str(head(p))) + xa_trat_skolem_args(tail(p), "")))

# Appends `_<component>` per projection argument.
def xa_trat_skolem_args(xs, acc):
    if (pairp(xs) is None):
        return acc
    else:
        c = xa_tr_ty_comp(head(xs))
        return xa_trat_skolem_args(tail(xs), (acc + ("_" + (xa_tr_zenc(format_sexp(head(xs))) if (c is None) else c))))

# Open projections of a form (signature and body), deduplicated by key: the synthetic parameters a check copy
# declares.
def xa_trat_collect_projs(stk, tps, ctx, seen, acc):
    if (stk is None):
        return reverse(acc)
    elif (pairp(head(stk)) is None):
        return xa_trat_collect_projs(tail(stk), tps, ctx, seen, acc)
    elif (al_truthy(xa_trat_proj_p(head(stk), ctx)) and al_truthy(xa_tr_ty_open_p(head(stk), tps))):
        k = xa_tr_ty_key(head(stk))
        return xa_trat_collect_projs(tail(stk), tps, ctx, xa_avl_put(k, True, seen), (acc if al_truthy(xa_sb_has_p(k, seen)) else cons(head(stk), acc)))
    elif (symbolp(head(head(stk))) and
        al_equal(string_downcase(str(head(head(stk)))), "__xa_uniq") and
        pairp(tail(head(stk))) and
        pairp(tail(tail(head(stk)))) and
        pairp(tail(tail(tail(head(stk)))))):
        q = nth(3, head(stk))
        return xa_trat_collect_projs(cons(
            nth(2, head(stk)),
            (
                cons(nth(1, q), tail(stk))
                if (pairp(q) and
                    symbolp(head(q)) and
                    al_equal(string_downcase(str(head(q))), "quote") and
                    pairp(tail(q)))
                else tail(stk)
            )
        ), tps, ctx, seen, acc)
    elif (symbolp(head(head(stk))) and al_equal(string_downcase(str(head(head(stk)))), "quote")):
        return xa_trat_collect_projs(tail(stk), tps, ctx, seen, acc)
    else:
        return xa_trat_collect_projs(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), tps, ctx, seen, acc)

# Adds each synthetic parameter of `projs` (not fixed by an equality constraint) to the abstract mode map with the
# bounds its associated type declares, returning `(mode-map . header-symbols)`. A projection that normalized to a
# plain type (the binding of the parameterized impl a default method's check copy belongs to) needs none.
def xa_trat_add_skolems(projs, tps, ctx, hs):
    if (projs is None):
        return cons(tps, reverse(hs))
    elif (pairp(head(projs)) is None):
        return xa_trat_add_skolems(tail(projs), tps, ctx, hs)
    else:
        return xa_trat_add_skolems_1(projs, tps, ctx, hs)

# One projection of `xa-trat-add-skolems`.
def xa_trat_add_skolems_1(projs, tps, ctx, hs):
    p = head(projs)
    eh = xa_avl_get(" ?eqs", tps)
    fixed = (xa_trat_eq_lookup(xa_tr_ty_key(p), tail(eh)) if al_truthy(eh) else None)
    nm = xa_trat_skolem_name(p)
    bs = xa_trat_assoc_bounds(string_downcase(str(head(p))), ctx)
    if (al_truthy(fixed) or al_truthy(xa_str_in_list_p(nm, xa_trat_sym_names(hs, None)))):
        return xa_trat_add_skolems(tail(projs), tps, ctx, hs)
    else:
        return xa_trat_add_skolems(tail(projs), xa_avl_put(nm, bs, tps), ctx, cons(string_to_symbol(nm), hs))

# Lowercase names of a symbol list.
def xa_trat_sym_names(xs, acc):
    if (xs is None):
        return reverse(acc)
    else:
        return xa_trat_sym_names(tail(xs), cons(string_downcase(str(head(xs))), acc))

# Declared bounds of an associated type (lowercase trait names), from its owning trait's record.
def xa_trat_assoc_bounds(alow, ctx):
    tlow = xa_trat_owner(alow, ctx)
    trec = (None if (tlow is None) else xa_trmp_trec(tlow, ctx))
    d = (None if (trec is None) else xa_trat_find_decl(alow, xa_trmp_trec_assocs(trec)))
    if (d is None):
        return None
    else:
        return nth(2, d)

# Substitution through a specialization's or check copy's `" ?sub"` map, then projection fixing through its
# `" ?fix"` entry `(ctx . mode-map)`: the instantiation of every local annotation of a rewritten body.
def xa_trat_subst_sub(ty, sub):
    r = xa_tr_subst_env(ty, sub)
    fx = xa_avl_get(" ?fix", sub)
    if (fx is None):
        return r
    else:
        return xa_trat_fix_ty(r, tail(tail(fx)), head(tail(fx)))

# Pushes the field value types of a `(record ...)` / `(!record ...)` form onto `stk`, stopping at `&open` so a
# row variable is never mistaken for a refined alias.
def xa_trat_rec_ref_kids(items, stk):
    if (pairp(items) is None):
        return stk
    elif al_truthy(xa_rec_sym_is_p(head(items), "&open")):
        return stk
    else:
        it = head(items)
        return xa_trat_rec_ref_kids(tail(items), (stk if ((pairp(it) and pairp(tail(it))) is None) else (cons(nth(2, it), stk) if pairp(tail(tail(it))) else cons(nth(1, it), stk))))

# Explicit-stack test of whether a type expression mentions any refined alias in `ctx` (outside `tps` and
# quoted singleton symbols) or contains an inline refinement `(Base var pred)` when `tnames` is provided.
def xa_trat_ty_has_ref_p(stk, tps, tnames, ctx):
    if (stk is None):
        return None
    else:
        x = head(stk)
        rem = tail(stk)
        if ((x is None) or numberp(x) or stringp(x)):
            return xa_trat_ty_has_ref_p(rem, tps, tnames, ctx)
        elif symbolp(x):
            low = string_downcase(str(x))
            if (((xa_sb_has_p(low, tps) if al_truthy(tps) else None) is None) and
                al_truthy(xa_trat_refined_alias_p(low, ctx))):
                return True
            else:
                return xa_trat_ty_has_ref_p(rem, tps, tnames, ctx)
        elif ((
            (
                (symbolp(head(x)) and al_bool((not (head(x) is None))))
                if al_truthy(xa_proper_list_p(x))
                else None
            )
            if pairp(x)
            else None
        ) is None):
            return xa_trat_ty_has_ref_p(rem, tps, tnames, ctx)
        else:
            h = string_downcase(str(head(x)))
            if (al_equal(h, "quote") or al_equal(h, "struct")):
                return xa_trat_ty_has_ref_p(rem, tps, tnames, ctx)
            elif (al_truthy(tnames) and al_equal(xa_ref_spec_kind(x, tnames, tps), 2)):
                return True
            elif (((xa_sb_has_p(h, tps) if al_truthy(tps) else None) is None) and
                al_truthy(xa_trat_refined_alias_p(h, ctx))):
                return True
            elif al_truthy(xa_rec_type_p(x)):
                return xa_trat_ty_has_ref_p(xa_trat_rec_ref_kids(tail(x), rem), tps, tnames, ctx)
            elif (al_equal(h, "fn") and pairp(tail(x)) and al_truthy(xa_proper_list_p(nth(1, x)))):
                return xa_trat_ty_has_ref_p(xa_append_fast(nth(1, x), xa_append_fast(xa_trat_fn_tail(tail(tail(x))), rem)), tps, tnames, ctx)
            else:
                return xa_trat_ty_has_ref_p(xa_append_fast(tail(x), rem), tps, tnames, ctx)

# Collects `(name-low tpset body)` for every `(type ...)` and `__xa_type_meta` in `forms`, seeding `tyar:` for
# any foreign `__xa_type_meta` already marked refined. Returns `(aliases . ctx)`.
def xa_trat_ref_collect(forms, acc, ctx):
    if (pairp(forms) is None):
        return cons(acc, ctx)
    else:
        f = head(forms)
        if (pairp(f) and
            symbolp(head(f)) and
            al_equal(string_downcase(str(head(f))), "type") and
            al_truthy(xa_proper_list_p(f)) and
            al_equal(xa_list_len(f), 3)):
            disp = xa_tr_hdr_disp(nth(1, f))
            if (disp is None):
                return xa_trat_ref_collect(tail(forms), acc, ctx)
            else:
                tps = (xa_str_list_to_avl(xa_tr_hdr_tvs(tail(nth(1, f)), None), None) if pairp(nth(1, f)) else None)
                return xa_trat_ref_collect(tail(forms), cons([string_downcase(disp), tps, nth(2, f)], acc), ctx)
        elif (pairp(f) and
            symbolp(head(f)) and
            al_equal(string_downcase(str(head(f))), "__xa_type_meta") and
            al_truthy(xa_proper_list_p(f)) and
            (xa_list_len(f) >= 5) and
            stringp(nth(1, f))):
            low = string_downcase(nth(1, f))
            tps = xa_str_list_to_avl(xa_tr_meta_tps(nth(3, f), None), None)
            ctx1 = (
                xa_avl_put(("tyar:" + low), True, ctx)
                if (al_equal(xa_list_len(f), 6) and (not (nth(5, f) is None)))
                else ctx
            )
            return xa_trat_ref_collect(tail(forms), cons([low, tps, nth(4, f)], acc), ctx1)
        else:
            return xa_trat_ref_collect(tail(forms), acc, ctx)

# One pass of the `tyar:` fixed point over `aliases`, returning `(changed-p . ctx)`.
def xa_trat_ref_step(aliases, tnames, ctx, chg):
    if (aliases is None):
        return cons(chg, ctx)
    else:
        a = head(aliases)
        low = nth(0, a)
        if (al_truthy(xa_trat_refined_alias_p(low, ctx)) or
            (xa_trat_ty_has_ref_p([nth(2, a)], nth(1, a), tnames, ctx) is None)):
            return xa_trat_ref_step(tail(aliases), tnames, ctx, chg)
        else:
            return xa_trat_ref_step(tail(aliases), tnames, xa_avl_put(("tyar:" + low), True, ctx), True)

# Iterates `xa-trat-ref-step` until no new alias becomes refined, making `tyar:` independent of declaration order.
def xa_trat_ref_fp(aliases, tnames, ctx):
    r = xa_trat_ref_step(aliases, tnames, ctx, None)
    if al_truthy(head(r)):
        return xa_trat_ref_fp(aliases, tnames, tail(r))
    else:
        return tail(r)

# Seeds `ctx` with `tyar:` for every direct and transitive refined alias in `forms00` (and any seeded `ifm`
# stashed under `" ?ifm"`), computed as a fixed point before `xa-ref-desugar` strips refinement predicates.
def xa_trat_refined_seed_into(forms00, ctx):
    tnames = xa_ref_collect_tnames(forms00, None)
    c0 = xa_trat_refined_put(xa_ref_refined_names(forms00), ctx)
    ifmh = (None if (ctx is None) else xa_avl_get(" ?ifm", ctx))
    col0 = (cons(None, c0) if (ifmh is None) else xa_trat_ref_collect(tail(ifmh), None, c0))
    col = xa_trat_ref_collect(forms00, head(col0), tail(col0))
    if (head(col) is None):
        return tail(col)
    else:
        return xa_trat_ref_fp(head(col), tnames, tail(col))

# Seed context marking the program's refined aliases (`tyar:`), read from the forms before `xa-ref-desugar`
# rewrites each into a plain alias, so Pass A can reject an associated type bound to one; nil when there is none.
def xa_trat_refined_seed(forms00):
    return xa_trat_refined_seed_into(forms00, None)

# Puts `tyar:<name>` for each refined alias name.
def xa_trat_refined_put(ns, ctx):
    if (ns is None):
        return ctx
    else:
        return xa_trat_refined_put(tail(ns), xa_avl_put(("tyar:" + head(ns)), True, ctx))

# Collects `assoc-name -> trait-arity` from Pass A's context keys into an AVL map for macro-time validation.
def xa_trat_mac_assoc_loop(ks, ctx, acc):
    if (ks is None):
        return acc
    elif ((al_len(head(ks)) > 3) and al_equal(al_sub(head(ks), 0, 3), "at:")):
        nm = al_sub(head(ks), 3, al_len(head(ks)))
        tlow = tail(xa_avl_get(head(ks), ctx))
        trec = xa_trmp_trec(tlow, ctx)
        ar = (0 if (trec is None) else xa_trmp_trec_n(trec))
        return xa_trat_mac_assoc_loop(tail(ks), ctx, xa_avl_put(nm, ar, acc))
    else:
        return xa_trat_mac_assoc_loop(tail(ks), ctx, acc)

# Attaches Pass A's declared associated types (`__assoc_types`) to macro table `stbl` so `let` binder
# validation defers associated-type projections `(Assoc T ...)` until Pass B normalizes or skolemizes them.
def xa_trat_mac_assoc_map(pa, stbl):
    if ((pa is None) or (xa_sb_has_p(" ?hasat", tail(pa)) is None)):
        return stbl
    else:
        atmap = xa_trat_mac_assoc_loop(xa_avl_keys_stk([tail(pa)], None), tail(pa), None)
        if (atmap is None):
            return stbl
        else:
            return xa_avl_put("__assoc_types", atmap, stbl)

# Adds the associated type names a module trait declares to the module's type scope (arity: the trait's own
# parameter count), so a bare `Elem` or a projection `(Elem c)` written in the module or by an importer
# resolves to the one member `m/elem`, as a module struct or alias name does.
def xa_trat_mod_assoc_types(f, typmap):
    n = (xa_list_len(tail(nth(1, f))) if (pairp(tail(f)) and pairp(nth(1, f))) else 0)
    return xa_trat_mod_assoc_loop((tail(tail(f)) if pairp(tail(f)) else None), n, typmap)

# Walks the trait body entries of `xa-trat-mod-assoc-types`.
def xa_trat_mod_assoc_loop(es, n, typmap):
    if (pairp(es) is None):
        return typmap
    elif (al_truthy(xa_trmp_assoc_entry_p(head(es))) and
        pairp(tail(head(es))) and
        symbolp(nth(1, head(es))) and
        (not (nth(1, head(es)) is None))):
        return xa_trat_mod_assoc_loop(tail(es), n, xa_avl_put(string_downcase(str(nth(1, head(es)))), n, typmap))
    else:
        return xa_trat_mod_assoc_loop(tail(es), n, typmap)

# Fails closed when an associated type takes the name of a definition, macro or FFI import of this unit, exactly
# as a trait method may not (`xa-tr-chk-collisions`).
def xa_trat_chk_def_collisions(ks, ctx):
    if (ks is None):
        return True
    elif ((al_len(head(ks)) > 3) and al_equal(al_sub(head(ks), 0, 3), "at:")):
        nm = al_sub(head(ks), 3, al_len(head(ks)))
        if (al_truthy(xa_sb_has_p(("f:" + nm), ctx)) or
            al_truthy(xa_sb_has_p(("g:" + nm), ctx)) or
            al_truthy(xa_sb_has_p(("x:" + nm), ctx))):
            raise RuntimeError(("Trait error: associated type " + (nm + (" of trait " + (tail(xa_avl_get(head(ks), ctx)) + (" collides with the definition of " + (nm + " in this unit")))))))
        else:
            return xa_trat_chk_def_collisions(tail(ks), ctx)
    else:
        return xa_trat_chk_def_collisions(tail(ks), ctx)

# Associated type names declared by the unit's own trait forms and by the meta2 records of its sibling interface,
# as an AVL set: a projection over one of them in an `S` line is a template detail no sibling can resolve.
def xa_trat_iface_names(forms, acc):
    if (pairp(forms) is None):
        return acc
    elif (pairp(head(forms)) and
        symbolp(head(head(forms))) and
        al_equal(string_downcase(str(head(head(forms)))), "trait")):
        return xa_trat_iface_names(tail(forms), xa_trat_iface_decl_names(tail(tail(head(forms))), acc))
    elif (pairp(head(forms)) and
        symbolp(head(head(forms))) and
        al_equal(string_downcase(str(head(head(forms)))), "__xa_trait_meta2")):
        return xa_trat_iface_names(tail(forms), xa_trat_iface_meta_names(xa_nth_safe(6, head(forms)), acc))
    else:
        return xa_trat_iface_names(tail(forms), acc)

# Names of the `(:type Name ...)` entries of a trait body.
def xa_trat_iface_decl_names(es, acc):
    if (pairp(es) is None):
        return acc
    elif (al_truthy(xa_trmp_assoc_entry_p(head(es))) and
        pairp(tail(head(es))) and
        symbolp(nth(1, head(es)))):
        return xa_trat_iface_decl_names(tail(es), xa_avl_put(string_downcase(str(nth(1, head(es)))), True, acc))
    else:
        return xa_trat_iface_decl_names(tail(es), acc)

# Names of the associated type slot of a meta2 record.
def xa_trat_iface_meta_names(as_, acc):
    if (pairp(as_) is None):
        return acc
    else:
        return xa_trat_iface_meta_names(tail(as_), xa_avl_put(string_downcase(head(head(as_))), True, acc))

# Tests whether a type mentions a projection over a name of `atset`. The left side of a dyn binding
# `(= (Elem) T)` names an associated type, not a projection, so only its right side is scanned.
def xa_trat_iface_proj_p(stk, atset):
    if (stk is None):
        return None
    elif (pairp(head(stk)) is None):
        return xa_trat_iface_proj_p(tail(stk), atset)
    elif (symbolp(head(head(stk))) and
        al_equal(str(head(head(stk))), "=") and
        pairp(tail(head(stk))) and
        pairp(tail(tail(head(stk))))):
        return xa_trat_iface_proj_p(cons(tail(tail(head(stk))), tail(stk)), atset)
    elif (symbolp(head(head(stk))) and
        (not (head(head(stk)) is None)) and
        al_truthy(xa_sb_has_p(string_downcase(str(head(head(stk)))), atset))):
        return True
    else:
        return xa_trat_iface_proj_p(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), atset)

# Drops every parameter or return annotation that mentions a projection from the definitions an interface
# publishes `S` lines for (the parameter stays, untyped), so a sibling never meets an unresolvable type.
def xa_trat_iface_strip(defs, atset, acc):
    if (atset is None):
        return defs
    elif (pairp(defs) is None):
        return reverse(acc)
    else:
        return xa_trat_iface_strip(tail(defs), atset, cons(xa_trat_strip_def(head(defs), atset), acc))

# One definition of `xa-trat-iface-strip`.
def xa_trat_strip_def(f, atset):
    if ((
        ((xa_proper_list_p(nth(2, f)) if pairp(tail(tail(f))) else None) if pairp(tail(f)) else None)
        if pairp(f)
        else None
    ) is None):
        return f
    else:
        ps = xa_trat_strip_params(nth(2, f), atset, None)
        rest = tail(tail(tail(f)))
        nrest = (
            tail(tail(rest))
            if (pairp(rest) and
                symbolp(head(rest)) and
                al_equal(str(head(rest)), "->") and
                pairp(tail(rest)) and
                al_truthy(xa_trat_iface_proj_p([nth(1, rest)], atset)))
            else rest
        )
        return cons(head(f), cons(nth(1, f), cons(ps, nrest)))

# Parameters with projection-typed annotations reduced to bare names.
def xa_trat_strip_params(ps, atset, acc):
    if (ps is None):
        return reverse(acc)
    else:
        p = head(ps)
        return xa_trat_strip_params(tail(ps), atset, cons(
            (
                head(p)
                if (pairp(p) and pairp(tail(p)) and al_truthy(xa_trat_iface_proj_p([nth(1, p)], atset)))
                else p
            ),
            acc
        ))

# Tests whether a list is a proper list of non-empty strings.
def xa_trmp_strs_p(xs):
    if (xs is None):
        return True
    elif (pairp(xs) is None):
        return None
    elif al_truthy(xa_tr_meta_str_p(head(xs))):
        return xa_trmp_strs_p(tail(xs))
    else:
        return None

# Validates the method tuples of a meta2 trait record.
def xa_trmp_valid_methods2_p(ms):
    if (ms is None):
        return True
    elif (pairp(ms) is None):
        return None
    elif (pairp(head(ms)) and
        al_truthy(xa_proper_list_p(head(ms))) and
        al_equal(xa_list_len(head(ms)), 5) and
        al_truthy(xa_tr_meta_str_p(nth(0, head(ms)))) and
        al_truthy(xa_tr_valid_params_p(nth(1, head(ms)))) and
        (not (nth(2, head(ms)) is None)) and
        al_truthy(xa_tr_valid_effs_p(nth(3, head(ms)))) and
        al_truthy(xa_tr_valid_ctrs_p(nth(4, head(ms))))):
        return xa_trmp_valid_methods2_p(tail(ms))
    else:
        return None

# Validates the `(("<super>" idx ...) ...)` slot against the trait's arity.
def xa_trmp_valid_smaps_p(sm, n):
    if (sm is None):
        return True
    elif (pairp(sm) is None):
        return None
    elif (pairp(head(sm)) and
        al_truthy(xa_proper_list_p(head(sm))) and
        al_truthy(xa_tr_meta_str_p(head(head(sm)))) and
        pairp(tail(head(sm))) and
        al_truthy(xa_trmp_idxs_p(tail(head(sm)), n))):
        return xa_trmp_valid_smaps_p(tail(sm), n)
    else:
        return None

# Tests whether every element is a fixnum index below `n`.
def xa_trmp_idxs_p(xs, n):
    if (xs is None):
        return True
    elif (numberp(head(xs)) and (f64p(head(xs)) is None) and (head(xs) >= 0) and (head(xs) < n)):
        return xa_trmp_idxs_p(tail(xs), n)
    else:
        return None

# Validates the associated type slot `(("<assoc>" ("<bound>" ...)) ...)`.
def xa_trmp_valid_assocs_p(as_):
    if (as_ is None):
        return True
    elif (pairp(as_) is None):
        return None
    elif (pairp(head(as_)) and
        al_truthy(xa_proper_list_p(head(as_))) and
        al_equal(xa_list_len(head(as_)), 2) and
        al_truthy(xa_tr_meta_str_p(head(head(as_)))) and
        al_truthy(xa_trmp_strs_p(nth(1, head(as_))))):
        return xa_trmp_valid_assocs_p(tail(as_))
    else:
        return None

# Validates a `__xa_trait_meta2` record (mirrored by `xal-xif-valid-meta2-p` in the linker).
def xa_trmp_valid_trait2_p(m):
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
                                                    (xa_trmp_strs_p(nth(7, m)) if al_truthy(xa_trmp_valid_assocs_p(nth(6, m))) else None)
                                                    if (xa_trmp_self_super_p(nth(5, m), nth(1, m)) is None)
                                                    else None
                                                )
                                                if al_truthy(xa_trmp_valid_smaps_p(nth(5, m), xa_list_len(nth(3, m))))
                                                else None
                                            )
                                            if al_truthy(xa_trmp_valid_methods2_p(nth(4, m)))
                                            else None
                                        )
                                        if pairp(nth(4, m))
                                        else None
                                    )
                                    if al_truthy(xa_trmp_fresh_p(xa_trmp_lows_of(nth(3, m), None), None))
                                    else None
                                )
                                if al_truthy(xa_trmp_strs_p(nth(3, m)))
                                else None
                            )
                            if pairp(nth(3, m))
                            else None
                        )
                        if al_truthy(xa_tr_meta_str_p(nth(2, m)))
                        else None
                    )
                    if al_truthy(xa_trmp_meta_name_p(nth(1, m)))
                    else None
                )
                if al_truthy(xa_tref_valid_trait_slot_p(m))
                else None
            )
            if al_truthy(xa_str_in(str(xa_list_len(m)), "8", "9"))
            else None
        )
        if al_truthy(xa_proper_list_p(m))
        else None
    )

# A published template header's `:where` tail: the keyword is `:where` and at least one constraint follows,
# each a proper list `(Trait T ...)` or `(= (Assoc T ...) T)` of type expressions (symbols and proper lists).
def xa_trmp_tgx_where_p(kw, cs):
    return (
        (xa_trmp_tgx_cons_p(cs) if pairp(cs) else None)
        if al_equal(string_downcase(str(kw)), ":where")
        else None
    )

# Each constraint of a published `:where` tail.
def xa_trmp_tgx_cons_p(cs):
    if (cs is None):
        return True
    elif (pairp(cs) and
        pairp(head(cs)) and
        al_truthy(xa_proper_list_p(head(cs))) and
        symbolp(head(head(cs))) and
        (not (head(head(cs)) is None)) and
        pairp(tail(head(cs))) and
        al_truthy(xa_trmp_tgx_tyx_p([tail(head(cs))]))):
        return xa_trmp_tgx_cons_p(tail(cs))
    else:
        return None

# Explicit-stack test that a list of type expressions holds only non-nil symbols, non-negative integers and
# proper lists (accepting length-indexed vector counts such as `(f64-vec 4)` in `:where` constraints).
def xa_trmp_tgx_tyx_p(stk):
    if (stk is None):
        return True
    elif (head(stk) is None):
        return xa_trmp_tgx_tyx_p(tail(stk))
    elif symbolp(head(stk)):
        return xa_trmp_tgx_tyx_p(tail(stk))
    elif (numberp(head(stk)) and (f64p(head(stk)) is None) and (head(stk) >= 0)):
        return xa_trmp_tgx_tyx_p(tail(stk))
    elif (pairp(head(stk)) and al_truthy(xa_proper_list_p(head(stk)))):
        return xa_trmp_tgx_tyx_p(xa_append_fast(head(stk), tail(stk)))
    else:
        return None

# A published trait name: a non-empty string that is neither space-led (reserved) nor a keyword.
def xa_trmp_meta_name_p(s):
    return (
        (al_bool((al_equal(al_at(s, 0), 32) is None)) and al_bool((al_equal(al_at(s, 0), 58) is None)))
        if al_truthy(xa_tr_meta_str_p(s))
        else None
    )

# Lowercase copies of a list of strings.
def xa_trmp_lows_of(xs, acc):
    if (pairp(xs) is None):
        return reverse(acc)
    else:
        return xa_trmp_lows_of(tail(xs), cons(string_downcase(head(xs)), acc))

# Tests whether a supertrait slot names the trait itself.
def xa_trmp_self_super_p(sm, tlow):
    if (pairp(sm) is None):
        return None
    elif al_equal(string_downcase(head(head(sm))), string_downcase(tlow)):
        return True
    else:
        return xa_trmp_self_super_p(tail(sm), tlow)

# Tests whether every declared impl variable occurs in the published patterns.
def xa_trmp_ivars_used_p(ivs, pats):
    if (ivs is None):
        return True
    elif al_truthy(xa_trmp_ty_mentions_p([pats], head(ivs))):
        return xa_trmp_ivars_used_p(tail(ivs), pats)
    else:
        return None

# Validates one published pattern against the impl's variable names (each variable at most once overall).
def xa_trmp_valid_pats_p(ps, ivs, seen, anchored):
    if (ps is None):
        return (anchored if al_truthy(anchored) else al_bool((ivs is None)))
    elif (pairp(ps) is None):
        return None
    elif al_truthy(xa_tr_meta_str_p(head(ps))):
        return xa_trmp_valid_pats_p(tail(ps), ivs, seen, True)
    elif (symbolp(head(ps)) and (not (head(ps) is None))):
        v = string_downcase(str(head(ps)))
        return (
            (
                xa_trmp_valid_pats_p(tail(ps), ivs, xa_avl_put(v, True, seen), anchored)
                if (xa_sb_has_p(v, seen) is None)
                else None
            )
            if al_truthy(xa_str_in_list_p(v, ivs))
            else None
        )
    elif (pairp(head(ps)) and
        al_truthy(xa_proper_list_p(head(ps))) and
        symbolp(head(head(ps))) and
        pairp(tail(head(ps)))):
        vs = xa_tr_lows(tail(head(ps)), None)
        return (
            (
                (
                    xa_trmp_valid_pats_p(tail(ps), ivs, xa_str_list_to_avl(vs, seen), True)
                    if al_truthy(xa_trmp_fresh_p(vs, seen))
                    else None
                )
                if al_truthy(xa_trmp_all_in_p(vs, ivs))
                else None
            )
            if al_equal(xa_list_len(vs), xa_list_len(tail(head(ps))))
            else None
        )
    else:
        return None

# Tests whether no name of a list is in `seen` and none repeats.
def xa_trmp_fresh_p(vs, seen):
    if (vs is None):
        return True
    elif al_truthy(xa_sb_has_p(head(vs), seen)):
        return None
    else:
        return xa_trmp_fresh_p(tail(vs), xa_avl_put(head(vs), True, seen))

# Validates a `__xa_impl_meta2` record: arity-free patterns that are linear and anchored, method pairs,
# variable constraint lists and binding pairs.
def xa_trmp_valid_impl2_p(m):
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
                                                    (xa_trmp_valid_binds_p(nth(5, m)) if al_truthy(xa_tr_valid_impl_methods_p(nth(3, m))) else None)
                                                    if al_truthy(xa_proper_list_p(nth(3, m)))
                                                    else None
                                                )
                                                if al_truthy(xa_trmp_ivars_used_p(xa_trmp_ivar_names(nth(4, m), None), nth(2, m)))
                                                else None
                                            )
                                            if al_truthy(xa_trmp_valid_pats_p(nth(2, m), xa_trmp_ivar_names(nth(4, m), None), None, None))
                                            else None
                                        )
                                        if al_truthy(xa_tref_valid_impl_slot_p(m, xa_trmp_ivar_names(nth(4, m), None)))
                                        else None
                                    )
                                    if al_truthy(xa_tref_ivars_clean_p(nth(4, m)))
                                    else None
                                )
                                if al_truthy(xa_trmp_valid_ivars_p(nth(4, m)))
                                else None
                            )
                            if al_truthy(xa_proper_list_p(nth(4, m)))
                            else None
                        )
                        if al_truthy(xa_proper_list_p(nth(2, m)))
                        else None
                    )
                    if pairp(nth(2, m))
                    else None
                )
                if al_truthy(xa_trmp_meta_name_p(nth(1, m)))
                else None
            )
            if al_truthy(xa_str_in(str(xa_list_len(m)), "6", "7"))
            else None
        )
        if al_truthy(xa_proper_list_p(m))
        else None
    )

# Validates `(("<var>" "<trait>" ...) ...)`.
def xa_trmp_valid_ivars_p(es):
    if (es is None):
        return True
    elif (pairp(head(es)) and al_truthy(xa_trmp_strs_p(head(es)))):
        return xa_trmp_valid_ivars_p(tail(es))
    else:
        return None

# Variable names of a validated variable list.
def xa_trmp_ivar_names(es, acc):
    if (es is None):
        return reverse(acc)
    else:
        return xa_trmp_ivar_names(tail(es), cons(string_downcase(head(head(es))), acc))

# Validates `(("<assoc>" <type>) ...)`.
def xa_trmp_valid_binds_p(bs):
    if (bs is None):
        return True
    elif (pairp(bs) is None):
        return None
    elif (pairp(head(bs)) and
        al_truthy(xa_proper_list_p(head(bs))) and
        al_equal(xa_list_len(head(bs)), 2) and
        al_truthy(xa_tr_meta_str_p(head(head(bs)))) and
        (not (nth(1, head(bs)) is None))):
        return xa_trmp_valid_binds_p(tail(bs))
    else:
        return None

# Tests whether an interface record is a well-formed meta2 record or an accepted XIF1 feature marker.
def xa_trmp_valid_meta_p(m):
    h = string_downcase(str(head(m)))
    if al_equal(h, "__xa_trait_meta2"):
        return xa_trmp_valid_trait2_p(m)
    elif al_equal(h, "__xa_impl_meta2"):
        return xa_trmp_valid_impl2_p(m)
    elif al_equal(h, "__xa_xif_feat"):
        return (
            (xa_str_in(nth(1, m), "t15", "t18", "t21") if al_equal(xa_list_len(m), 2) else None)
            if al_truthy(xa_proper_list_p(m))
            else None
        )
    else:
        return None

# Orders interface records so every trait record (and every other declaration) is seeded before any impl
# record, whichever unit's records came first: an impl is registered against its trait's record.
def xa_trmp_impls_last(forms, pre, post):
    if (forms is None):
        return xa_append_fast(reverse(pre), reverse(post))
    elif (pairp(head(forms)) and
        symbolp(head(head(forms))) and
        al_truthy(xa_str_in(string_downcase(str(head(head(forms)))), "__xa_impl_meta", "__xa_impl_meta2"))):
        return xa_trmp_impls_last(tail(forms), pre, cons(head(forms), post))
    else:
        return xa_trmp_impls_last(tail(forms), cons(head(forms), pre), post)

# Tests whether an impl form is lowered for the interface the Wave-T15 way: several target positions or an
# associated type binding (a single-position impl without one keeps the Wave-T11 path byte for byte).
def xa_trmp_iface_mp_impl_p(f):
    h = xa_trmp_impl_hdr(f)
    return (
        (
            (
                True
                if pairp(tail(tail(h)))
                else xa_trmp_has_assoc_p((tail(tail(tail(f))) if al_truthy(xa_trmp_pimpl_form_p(f)) else tail(tail(f))))
            )
            if pairp(tail(h))
            else None
        )
        if pairp(h)
        else None
    )

# Interface lowering of a Wave-T15 impl: a concrete impl's methods become `def`s of their shared-contract helper
# names (the `S` stubs siblings link against); a parameterized impl publishes no callable helper.
def xa_trmp_iface_lower_impl(f):
    h = xa_trmp_impl_hdr(f)
    tlow = (string_downcase(str(head(h))) if symbolp(head(h)) else None)
    comp = (None if (tlow is None) else xa_trmp_tuple_comp(tail(h), None))
    if ((comp is None) or al_truthy(xa_trmp_pimpl_form_p(f))):
        return None
    else:
        return xa_trmp_iface_lower_ms(tail(tail(f)), tlow, comp, None)

# Rewrites each method definition of a concrete Wave-T15 impl to its helper name, skipping `(:type ...)` entries.
def xa_trmp_iface_lower_ms(ds, tlow, comp, acc):
    if (pairp(ds) is None):
        return reverse(acc)
    else:
        d = head(ds)
        nm = (
            xa_def_hdr_name(nth(1, d))
            if (pairp(d) and
                symbolp(head(d)) and
                al_truthy(xa_proper_list_p(d)) and
                pairp(tail(d)) and
                pairp(tail(tail(d))) and
                al_truthy(xa_trm_def_head_p(string_downcase(str(head(d))))))
            else None
        )
        return xa_trmp_iface_lower_ms(tail(ds), tlow, comp, (
            acc
            if (nm is None)
            else cons(
                cons(
                    head(d),
                    cons(
                        string_to_symbol(xa_tr_impl_name_c(tlow, comp, xa_tr_base_name(string_downcase(str(nm))))),
                        tail(tail(d))
                    )
                ),
                acc
            )
        ))

# Interface triggers of an impl's other target positions (the Wave-T11 path names only the first).
def xa_trmp_iface_impl_trigs(f, acc):
    h = xa_trmp_impl_hdr(f)
    if (pairp(h) and pairp(tail(h))):
        return xa_trmp_trig_heads(tail(tail(h)), acc)
    else:
        return acc

# Lowercase head names of a list of target types.
def xa_trmp_trig_heads(tys, acc):
    if (pairp(tys) is None):
        return acc
    else:
        hd = xa_tr_ty_head(head(tys))
        return xa_trmp_trig_heads(tail(tys), (acc if (hd is None) else cons(hd, acc)))

# 28-bit FNV-1a style hash of a string's bytes from `h`, kept in fixnum range on every target.
def xa_trmp_fnv(s, i, n, h):
    if (i >= n):
        return h
    else:
        return xa_trmp_fnv(s, (i + 1), n, (((h ^ al_at(s, i)) * 16777619) % 268435399))

# Generated-body identity of one compiled function: two independent hashes of its normalized definition record,
# combined into one 56-bit value (never zero).
def xa_trmp_gen_ident(txt):
    n = al_len(txt)
    return ((xa_trmp_fnv(txt, 0, n, 2166136261) * 268435456) ^ xa_trmp_fnv(txt, 0, n, 84696351))

# `CAP_EXPORT __xat_gid:<fn> <identity>` object lines for every compiler-generated (`__xat_`) function of a unit:
# the generated-body identity the linker requires to agree before it folds two units' definitions of one
# generated symbol (carried in the CAP_EXPORT table under a name no function can take). `gctx` is the identity
# context of `xa-trxu-gid-ctx`, which gives the members of a recursive generated group their group identity.
def xa_trmp_fmt_gen_idents(names, funs, gctx, objid, acc):
    if (names is None):
        return acc
    else:
        nm = head(names)
        low = string_downcase(nm)
        hit = (xa_sb_get(nm, funs) if (string_find(low, "__xat_", 0) >= 0) else None)
        return xa_trmp_fmt_gen_idents(tail(names), funs, gctx, objid, (
            acc
            if (hit is None)
            else cons(
                xa_cat5(
                    "CAP_EXPORT ",
                    xa_xao_esc(("__xat_gid:" + low)),
                    " ",
                    str(xa_trxu_gid(nm, hit, gctx, objid)),
                    "\n"
                ),
                acc
            )
        ))

# Identity of one generated function: its arity, parameters and body, then its declared parameter and return
# types (the instance signature, which drives its runtime guards), with the unit's own prefix removed.
def xa_trmp_gid_of(nm, hit, sigs, objid):
    sh = (None if (sigs is None) else xa_sb_get(nm, sigs))
    txt = (format_sexp(xa_trmp_fn_body_rec(hit)) + (" |sig " + ("-" if (sh is None) else format_sexp(tail(sh)))))
    return (1 | xa_trmp_gen_ident(xa_trmp_unprefix(txt, objid, 0, "")))

# True for the head of a trait-system interface record a sibling interface may carry (Wave-T11 and Wave-T15).
def xa_trmp_trait_meta_head_p(mh):
    return xa_str_in(
        mh,
        "__xa_trait_meta",
        "__xa_impl_meta",
        "__xa_trait_meta2",
        "__xa_impl_meta2",
        "__xa_xif_feat"
    )

# XAO1 CAP_EXPORT lines of a unit's public functions followed by its generated-body identities.
def xa_trmp_fmt_cap_gid(pubs, mod, objid, acc):
    return xa_trmp_fmt_gen_idents(xa_cmod_xcmfunord(mod), xa_cmod_xcmfuns(mod), xa_trxu_gid_ctx(xa_cmod_xcmfunord(mod), xa_cmod_xcmfuns(mod), xa_trmp_gid_sigs(mod), objid), objid, xa_xao_fmt_cap_exports(pubs, mod, acc))

# Function signature table of a unit (`xa-cmod-typtbl`), whose parameter and return types join each identity.
def xa_trmp_gid_sigs(mod):
    tt = xa_cmod_typtbl(mod)
    if pairp(tt):
        return head(tt)
    else:
        return None

# XAO7 CAP_EXPORT map of a unit: its public functions' capability masks plus its generated-body identities.
def xa_trmp_cexp_gid(pubs, mod, objid):
    return xa_trmp_gen_ident_put(xa_cmod_xcmfunord(mod), xa_cmod_xcmfuns(mod), xa_trxu_gid_ctx(xa_cmod_xcmfunord(mod), xa_cmod_xcmfuns(mod), xa_trmp_gid_sigs(mod), objid), objid, xa_xao6_collect_cexp(pubs, mod, {}))

# Puts the generated-body identity of every compiler-generated (`__xat_`) function of a unit into an XAO7
# CAP_EXPORT map under `__xat_gid:<fn>` (the binary-object twin of `xa-trmp-fmt-gen-idents`).
def xa_trmp_gen_ident_put(names, funs, gctx, objid, mp):
    if (names is None):
        return mp
    else:
        nm = head(names)
        low = string_downcase(nm)
        hit = (xa_sb_get(nm, funs) if (string_find(low, "__xat_", 0) >= 0) else None)
        return xa_trmp_gen_ident_put(tail(names), funs, gctx, objid, (mp if (hit is None) else map_put(mp, ("__xat_gid:" + low), xa_trxu_gid(nm, hit, gctx, objid))))

# The part of a compiled function record that describes the function itself: its arity, parameters and body,
# without the unit-local function index that leads the record.
def xa_trmp_fn_body_rec(hit):
    r = tail(hit)
    if pairp(r):
        return tail(r)
    else:
        return r

# The definition text with every occurrence of the unit's own object id (the prefix of its unit-local symbols)
# removed, so the identity of one generated body is the same in every unit that generates it.
def xa_trmp_unprefix(s, pfx, i, acc):
    j = (-1 if al_equal(al_len(pfx), 0) else string_find(s, pfx, i))
    if (j < 0):
        return (acc + al_sub(s, i, al_len(s)))
    else:
        return xa_trmp_unprefix(s, pfx, (j + al_len(pfx)), (acc + al_sub(s, i, j)))

