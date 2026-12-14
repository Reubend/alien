# [Alien pure view (python) | 177 fns, 0 structs | 0 effectful]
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

# Tests whether a lowercase name is one of the two Wave-T18 dyn names a definition, macro or type may not take.
def xa_trdyn_reserved_name_p(nm):
    return xa_str_in(nm, "dyn", "pack-dyn")

# Tests whether a datum is a list headed by the symbol named `nm` (case-insensitive).
def xa_trdyn_head_p(x, nm):
    return (
        pairp(x) and
        (
            symbolp(head(x)) and
            (al_bool((not (head(x) is None))) and al_equal(string_downcase(str(head(x))), nm))
        )
    )

# Tests whether a lowercase struct or type name is a dyn nominal (`" dyn:..."`).
def xa_trdyn_name_p(nm):
    return (stringp(nm) and (al_bool((al_len(nm) > 5)) and al_equal(al_sub(nm, 0, 5), " dyn:")))

# Name of the dyn nominal a raw type denotes (`| dyn:t|`, `(| dyn:t| E ...)` or the `(struct | dyn:t|)` reference
# alias expansion writes for `(type A (dyn T))`), or nil.
def xa_trdyn_ty_name(ty):
    u = xa_trdyn_unref(ty)
    h = (u if symbolp(u) else (head(u) if (pairp(u) and symbolp(head(u))) else None))
    if (al_truthy(h) and al_truthy(xa_trdyn_name_p(string_downcase(str(h))))):
        return string_downcase(str(h))
    else:
        return None

# Strips the `(struct X)` reference alias expansion wraps around a dyn nominal `X`, so an alias of a dyn type
# dispatches, packs and stays opaque exactly as the spelled `(dyn T)`; any other type is returned unchanged.
def xa_trdyn_unref(ty):
    if (al_truthy(xa_tr_struct_ref_p(ty)) and
        al_truthy(xa_trdyn_name_p(string_downcase(str(nth(1, ty)))))):
        return nth(1, ty)
    else:
        return ty

# Trait of a dyn nominal name (`xa-trdyn-nom-name` inverted): after `" dyn:"`, a `|<len>:` prefix gives the trait's
# byte length; otherwise the trait runs up to an optional `|(...)` binding suffix (a plain trait name holds no `|(`,
# and a binding list always starts with `(`).
def xa_trdyn_name_trait(nm):
    if ((al_len(nm) > 6) and al_equal(al_at(nm, 5), 124)):
        c = string_find(nm, ":", 6)
        n = (xa_tr_k_num(nm, 6, c, 0) if (c > 6) else -1)
        e = (c + (1 + n))
        if ((n < 0) or (e > al_len(nm))):
            return al_sub(nm, 5, al_len(nm))
        else:
            return al_sub(nm, (c + 1), e)
    else:
        bar = string_find(nm, "|(", 5)
        if (bar < 0):
            return al_sub(nm, 5, al_len(nm))
        else:
            return al_sub(nm, 5, bar)

# Parses a dyn spec `T` or `(T E ... (= (A) Ty) ...)` into `(tlow effect-args bindings)`.
def xa_trdyn_spec_parse(spec):
    if (symbolp(spec) and (not (spec is None))):
        return [string_downcase(str(spec)), None, None]
    elif (pairp(spec) and
        al_truthy(xa_proper_list_p(spec)) and
        symbolp(head(spec)) and
        (not (head(spec) is None))):
        return xa_trdyn_spec_args(tail(spec), string_downcase(str(head(spec))), None, None)
    else:
        raise RuntimeError(("Type error: malformed dyn type " + format_sexp(spec)))

# `xa-trdyn-spec-parse` with every binding's type expanded through the unit's type aliases, so a binding names
# one nominal however the alias is spelled.
def xa_trdyn_spec_parse_x(spec, ctx):
    p = xa_trdyn_spec_parse(spec)
    _b = xa_trdyn_chk_no_borrow([nth(2, p)])
    return [nth(0, p), nth(1, p), xa_trdyn_exp_binds(nth(2, p), ctx, None)]

# Fails on a read-only borrow type anywhere inside a dyn spec's bindings (Wave-T18C allows `&` only at the top
# level of a `def` parameter; a binding would otherwise erase it into the nominal's name).
def xa_trdyn_chk_no_borrow(stk):
    if (stk is None):
        return True
    elif al_truthy(xa_bor_type_p(head(stk))):
        raise RuntimeError(xa_bor_pos_msg())
    elif pairp(head(stk)):
        return xa_trdyn_chk_no_borrow(xa_trdyn_push_elems(head(stk), tail(stk)))
    else:
        return xa_trdyn_chk_no_borrow(tail(stk))

# Alias-expanded `(name . type)` bindings.
def xa_trdyn_exp_binds(bs, ctx, acc):
    if (bs is None):
        return reverse(acc)
    else:
        return xa_trdyn_exp_binds(tail(bs), ctx, cons(cons(head(head(bs)), xa_tr_exp_ty(tail(head(bs)), None, ctx)), acc))

# Argument walk of `xa-trdyn-spec-parse`: `(= (A) Ty)` entries are bindings, everything else an effect argument.
def xa_trdyn_spec_args(xs, tlow, effs, binds):
    if (xs is None):
        return [tlow, reverse(effs), reverse(binds)]
    elif al_truthy(xa_trmp_eq_con_p(head(xs))):
        c = head(xs)
        if (al_truthy(xa_proper_list_p(c)) and
            al_equal(xa_list_len(c), 3) and
            pairp(nth(1, c)) and
            (tail(nth(1, c)) is None) and
            symbolp(head(nth(1, c))) and
            (not (head(nth(1, c)) is None))):
            anm = string_downcase(str(head(nth(1, c))))
            if al_truthy(xa_trdyn_bind_of(xa_tr_base_name(anm), binds)):
                raise RuntimeError(("Type error: duplicate associated type binding " + (anm + (" in (dyn " + (tlow + ")")))))
            else:
                return xa_trdyn_spec_args(tail(xs), tlow, effs, cons(cons(anm, nth(2, c)), binds))
        else:
            raise RuntimeError(("Type error: malformed associated type binding " + (format_sexp(c) + " in a dyn type")))
    elif al_truthy(xa_tref_effarg_p(head(xs))):
        return xa_trdyn_spec_args(tail(xs), tlow, cons(head(xs), effs), binds)
    else:
        raise RuntimeError(("Type error: invalid argument " + (format_sexp(head(xs)) + (" of (dyn " + (tlow + ")")))))

# Tests whether a raw effect argument names `!dyn`.
def xa_trdyn_has_dyn_p(x):
    return xa_str_in_list_p("!dyn", xa_tref_norm(x, None))

# Normal-form effect sets of a spec's effect arguments, padded with pure sets to the trait's arity.
def xa_trdyn_spec_sets(effs, n, tdisp, acc):
    if (effs is None):
        return xa_tref_pad(reverse(acc), n, None)
    elif al_truthy(xa_trdyn_has_dyn_p(head(effs))):
        raise RuntimeError(("Type error: !dyn is not an effect argument of (dyn " + (tdisp + ")")))
    else:
        return xa_trdyn_spec_sets(tail(effs), n, tdisp, cons(xa_tref_norm(head(effs), None), acc))

# Canonical text of a binding list, sorted by associated type name (the struct-name suffix).
def xa_trdyn_binds_key(binds):
    if (binds is None):
        return ""
    else:
        return ("|" + string_downcase(format_sexp(xa_trdyn_sort_binds(binds, None))))

# Sorts `(name . type)` bindings by name.
def xa_trdyn_sort_binds(bs, acc):
    if (bs is None):
        return acc
    else:
        return xa_trdyn_sort_binds(tail(bs), xa_trdyn_ins_bind(head(bs), acc, None))

# Inserts one binding into a name-sorted list.
def xa_trdyn_ins_bind(b, xs, acc):
    if (xs is None):
        return xa_tr_rev_onto(acc, [b])
    elif al_truthy(xa_tref_str_lt(head(b), head(head(xs)))):
        return xa_tr_rev_onto(acc, cons(b, xs))
    else:
        return xa_trdyn_ins_bind(b, tail(xs), cons(head(xs), acc))

# Nominal struct name of a parsed spec, injective in (trait, bindings): `" dyn:<trait><bindings-key>"` for a plain
# trait name, else `" dyn:|<len>:<trait><bindings-key>"`. A trait name may hold any bytes, so without the length
# prefix trait `|tt\|(("a" . i64))|` spelled the nominal of `(dyn (TT (= (A) i64)))` and one dyn type packed or
# dispatched as the other. The two forms never overlap: only the prefixed one has a `|` right after `" dyn:"`.
def xa_trdyn_nom_name(tlow, binds):
    if al_truthy(xa_trdyn_plain_trait_p(tlow)):
        return (" dyn:" + (tlow + xa_trdyn_binds_key(binds)))
    else:
        return (" dyn:|" + (xa_tr_klen(tlow) + xa_trdyn_binds_key(binds)))

# Tests whether a trait name keeps the readable nominal spelling `xa-trdyn-name-trait` splits back at the first
# `|(`: non-empty, not `|`-led and holding no `|(` (`a|b` qualifies, `a|(b` does not).
def xa_trdyn_plain_trait_p(tlow):
    return (
        al_bool((al_len(tlow) > 0)) and
        (al_bool((not al_equal(al_at(tlow, 0), 124))) and al_bool((string_find(tlow, "|(", 0) < 0)))
    )

# The nominal type of a struct name at effect arguments (rendered sets, or bare variable symbols).
def xa_trdyn_nom_type(nm, args):
    if (args is None):
        return string_to_symbol(nm)
    else:
        return cons(string_to_symbol(nm), args)

# Rendered clauses of a list of normal-form sets.
def xa_trdyn_render_all(sets, acc):
    if (sets is None):
        return reverse(acc)
    else:
        return xa_trdyn_render_all(tail(sets), cons(xa_tref_render(head(sets)), acc))

# Methods of a trait and its supertraits in depth-first pre-order with first-visit de-duplication, as
# `((tlow . method-record) ...)`: the canonical vtable slot order every unit agrees on.
def xa_trdyn_slot_order(tlow, ctx):
    return xa_trdyn_order_loop([tlow], ctx, None, None, 0)

# Explicit-stack walk of `xa-trdyn-slot-order` (supertraits pushed in reverse so the first is visited next).
def xa_trdyn_order_loop(stk, ctx, seen, acc, n):
    if ((stk is None) or (n > xa_tr_super_cap())):
        return reverse(acc)
    elif al_truthy(xa_sb_has_p(head(stk), seen)):
        return xa_trdyn_order_loop(tail(stk), ctx, seen, acc, (n + 1))
    else:
        trec = xa_trmp_trec(head(stk), ctx)
        return xa_trdyn_order_loop(xa_append_fast(reverse(xa_trmp_smap_names(xa_trmp_trec_smaps(trec), None)), tail(stk)), ctx, xa_avl_put(head(stk), True, seen), xa_trdyn_push_ms(head(stk), (None if (trec is None) else nth(2, trec)), acc), (n + 1))

# Pushes `(tlow . rec)` for each method record onto a reversed list.
def xa_trdyn_push_ms(tlow, recs, acc):
    if (recs is None):
        return acc
    else:
        return xa_trdyn_push_ms(tlow, tail(recs), cons(cons(tlow, head(recs)), acc))

# Fails with the object-safety diagnostic of Section 4.2.
def xa_trdyn_unsafe(tdisp, why):
    raise RuntimeError(("Trait error: trait " + (tdisp + (" is not object safe: " + why))))

# Tests whether a type mentions the symbol named `tp` at any depth.
def xa_trdyn_mentions_p(stk, tp):
    if (stk is None):
        return None
    elif pairp(head(stk)):
        return xa_trdyn_mentions_p(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), tp)
    elif (symbolp(head(stk)) and
        (not (head(stk) is None)) and
        al_equal(string_downcase(str(head(stk))), tp)):
        return True
    else:
        return xa_trdyn_mentions_p(tail(stk), tp)

# Tests whether a type mentions a dyn nominal (`| dyn:t|`) at any depth.
def xa_trdyn_has_nom_p(stk):
    if (stk is None):
        return None
    elif pairp(head(stk)):
        return xa_trdyn_has_nom_p(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))))
    elif (symbolp(head(stk)) and
        (not (head(stk) is None)) and
        al_truthy(xa_trdyn_name_p(string_downcase(str(head(stk)))))):
        return True
    else:
        return xa_trdyn_has_nom_p(tail(stk))

# Rules O1 to O4 for one trait (supertraits included): one type parameter, every method dispatching on Self in
# its first parameter, Self nowhere else once bound associated types are substituted, object-safe supertraits.
def xa_trdyn_chk_safe(tlow, binds, ctx, d):
    trec = xa_trmp_trec(tlow, ctx)
    tdisp = xa_tr_trait_disp(tlow, ctx)
    _k = (
        raise_err(("Type error: unknown trait " + (tlow + " in a dyn type")))
        if (trec is None)
        else True
    )
    tps = xa_trmp_trec_tps(trec)
    _o1 = (
        True
        if al_equal(xa_list_len(tps), 1)
        else xa_trdyn_unsafe(tdisp, ("it has " + (str(xa_list_len(tps)) + " type parameters (dyn needs exactly one)")))
    )
    _ms = xa_trdyn_chk_methods(nth(2, trec), head(tps), binds, tlow, tdisp, ctx)
    return xa_trdyn_chk_supers(tail(xa_trmp_super_names_close([tlow], ctx)), tdisp, binds, ctx, d)

# O4: every supertrait, transitively, is object safe (and takes no effect parameters of its own this wave).
def xa_trdyn_chk_supers(ss, tdisp, binds, ctx, d):
    if (ss is None):
        return True
    elif ((d > xa_tr_super_cap()) or pairp(xa_tref_trec_eps(xa_trmp_trec(head(ss), ctx)))):
        return xa_trdyn_unsafe(tdisp, ("supertrait " + (xa_tr_trait_disp(head(ss), ctx) + " is not object safe")))
    else:
        ok = xa_trdyn_safe_try(head(ss), binds, ctx, (d + 1))
        if al_truthy(ok):
            return xa_trdyn_chk_supers(tail(ss), tdisp, binds, ctx, d)
        else:
            return xa_trdyn_unsafe(tdisp, ("supertrait " + (xa_tr_trait_disp(head(ss), ctx) + " is not object safe")))

# Object safety of a supertrait as a boolean: one type parameter and every method passing O2 and O3.
def xa_trdyn_safe_try(tlow, binds, ctx, d):
    trec = xa_trmp_trec(tlow, ctx)
    tps = xa_trmp_trec_tps(trec)
    return (
        (
            xa_trdyn_methods_ok_p(nth(2, trec), head(tps), binds, tlow, ctx)
            if al_equal(xa_list_len(tps), 1)
            else None
        )
        if al_truthy(trec)
        else None
    )

# Boolean form of the O2 / O3 method checks.
def xa_trdyn_methods_ok_p(recs, tp, binds, tlow, ctx):
    if (recs is None):
        return True
    elif (xa_trdyn_method_why(head(recs), tp, binds, tlow, ctx) is None):
        return xa_trdyn_methods_ok_p(tail(recs), tp, binds, tlow, ctx)
    else:
        return None

# O2 / O3 with the Section 4.2 reason for each method of a trait.
def xa_trdyn_chk_methods(recs, tp, binds, tlow, tdisp, ctx):
    if (recs is None):
        return True
    else:
        why = xa_trdyn_method_why(head(recs), tp, binds, tlow, ctx)
        if (why is None):
            return xa_trdyn_chk_methods(tail(recs), tp, binds, tlow, tdisp, ctx)
        else:
            return xa_trdyn_unsafe(tdisp, why)

# Reason one method breaks O2 or O3, or nil.
def xa_trdyn_method_why(r, tp, binds, tlow, ctx):
    ps = nth(2, r)
    p0 = (tail(head(ps)) if pairp(ps) else None)
    if ((
        pairp(ps) and
        (symbolp(p0) and (al_bool((not (p0 is None))) and al_equal(string_downcase(str(p0)), tp)))
    ) is None):
        return ("method " + (nth(1, r) + " does not take Self as its first parameter"))
    elif al_truthy(xa_trdyn_mentions_p([
        xa_trdyn_bind_tys(xa_tref_ptys(tail(ps), None), binds, tp, None),
        xa_trdyn_bind_ty(nth(3, r), binds, tp)
    ], tp)):
        return ("method " + (nth(1, r) + " mentions Self outside its receiver"))
    else:
        return None

# Substitutes bound associated type projections `(A self)` in one type (unbound ones are left for the check).
def xa_trdyn_bind_ty(ty, binds, tp):
    if (binds is None):
        return ty
    elif (pairp(ty) and
        symbolp(head(ty)) and
        (not (head(ty) is None)) and
        pairp(tail(ty)) and
        (tail(tail(ty)) is None) and
        symbolp(nth(1, ty)) and
        al_equal(string_downcase(str(nth(1, ty))), tp) and
        al_truthy(xa_trdyn_bind_of(xa_tr_base_name(string_downcase(str(head(ty)))), binds))):
        return tail(xa_trdyn_bind_of(xa_tr_base_name(string_downcase(str(head(ty)))), binds))
    elif pairp(ty):
        return cons(xa_trdyn_bind_ty1(head(ty), binds, tp), xa_trdyn_bind_ty1(tail(ty), binds, tp))
    else:
        return ty

# Indirection keeping `xa-trdyn-bind-ty` free of non-tail direct self-recursion.
def xa_trdyn_bind_ty1(ty, binds, tp):
    return xa_trdyn_bind_ty(ty, binds, tp)

# Substitutes bindings in each type of a list.
def xa_trdyn_bind_tys(tys, binds, tp, acc):
    if (tys is None):
        return reverse(acc)
    else:
        return xa_trdyn_bind_tys(tail(tys), binds, tp, cons(xa_trdyn_bind_ty(head(tys), binds, tp), acc))

# The binding of one associated type name, or nil.
def xa_trdyn_bind_of(nm, binds):
    if (binds is None):
        return None
    elif al_equal(xa_tr_base_name(head(head(binds))), nm):
        return head(binds)
    else:
        return xa_trdyn_bind_of(nm, tail(binds))

# First associated type projection over Self that a slot-order method uses and the spec leaves unbound, as
# `(assoc . method)`, or nil.
def xa_trdyn_unbound_assoc(order, binds, ctx):
    if (order is None):
        return None
    else:
        tlow = head(head(order))
        r = tail(head(order))
        tp = head(xa_trmp_trec_tps(xa_trmp_trec(tlow, ctx)))
        hit = xa_trdyn_proj_in([xa_tref_ptys(nth(2, r), None), nth(3, r)], tp, xa_trmp_trec_assocs(xa_trmp_trec(tlow, ctx)), binds)
        if al_truthy(hit):
            return cons(hit, nth(1, r))
        else:
            return xa_trdyn_unbound_assoc(tail(order), binds, ctx)

# First projection `(A self)` in a type list naming a declared associated type with no binding, or nil.
def xa_trdyn_proj_in(stk, tp, assocs, binds):
    if (stk is None):
        return None
    elif (pairp(head(stk)) is None):
        return xa_trdyn_proj_in(tail(stk), tp, assocs, binds)
    elif al_truthy((
        lambda ty:
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        al_bool((xa_trdyn_bind_of(xa_tr_base_name(string_downcase(str(head(ty)))), binds) is None))
                                        if al_truthy(xa_trdyn_assoc_declared_p(xa_tr_base_name(string_downcase(str(head(ty)))), assocs))
                                        else None
                                    )
                                    if al_equal(string_downcase(str(nth(1, ty))), tp)
                                    else None
                                )
                                if symbolp(nth(1, ty))
                                else None
                            )
                            if (tail(tail(ty)) is None)
                            else None
                        )
                        if pairp(tail(ty))
                        else None
                    )
                    if (not (head(ty) is None))
                    else None
                )
                if symbolp(head(ty))
                else None
            )
    )(head(stk))):
        return str(head(head(stk)))
    else:
        return xa_trdyn_proj_in(xa_trdyn_push_elems(head(stk), tail(stk)), tp, assocs, binds)

# Tests whether an associated type name is declared by a trait record's assoc list.
def xa_trdyn_assoc_declared_p(nm, assocs):
    if (assocs is None):
        return None
    elif al_equal(xa_tr_base_name(head(head(assocs))), nm):
        return True
    else:
        return xa_trdyn_assoc_declared_p(nm, tail(assocs))

# Tags every element of `xs` with walk mode `mode` onto stack `acc` (preserving order via reverse).
def xa_trdyn_tag_mode(xs, mode, acc):
    if pairp(xs):
        return xa_trdyn_tag_mode(tail(xs), mode, cons(cons(head(xs), mode), acc))
    elif (xs is None):
        return reverse(acc)
    else:
        return reverse(cons(cons(xs, mode), acc))

# Prepends `(el . mode)` for every element of proper list `xs` (or car/cdr for dotted pair) onto `rem`.
def xa_trdyn_push_mode(xs, mode, rem):
    if al_truthy(xa_proper_list_p(xs)):
        return xa_append_fast(xa_trdyn_tag_mode(xs, mode, None), rem)
    else:
        return cons(cons(head(xs), mode), cons(cons(tail(xs), mode), rem))

# Pushes typed parameter entries `((x T [pred...]) x ...)` onto the collect worklist (`T` as `'ty`, preds as `'expr`).
def xa_trdyn_col_params(ps, rem):
    if (not pairp(ps)):
        return rem
    else:
        p = head(ps)
        r1 = (
            cons(cons(nth(1, p), sym("ty")), xa_trdyn_push_mode(tail(tail(p)), sym("expr"), rem))
            if (pairp(p) and pairp(tail(p)))
            else rem
        )
        return xa_trdyn_col_params(tail(ps), r1)

# Pushes `let`/`let*`/`par-let` bindings onto the collect worklist (plain `(v rhs)` walks only `rhs` as `'expr`,
# typed `((v T [pred...]) rhs)` walks `T` as `'ty` and preds/`rhs` as `'expr`).
def xa_trdyn_col_bnds(bs, rem):
    if (not pairp(bs)):
        return rem
    else:
        b = head(bs)
        r1 = ((
            lambda r0:
                (
                    cons(cons(nth(1, head(b)), sym("ty")), xa_trdyn_push_mode(tail(tail(head(b))), sym("expr"), r0))
                    if (pairp(head(b)) and pairp(tail(head(b))))
                    else r0
                )
        )(cons(cons(nth(1, b), sym("expr")), rem)) if (pairp(b) and pairp(tail(b)) and (tail(tail(b)) is None)) else cons(cons(b, sym("expr")), rem))
        return xa_trdyn_col_bnds(tail(bs), r1)

# Pushes `if-some`/`when-some` binding spec (single `(v e)` / `((v T) e)` or list of bindings) onto `rem`.
def xa_trdyn_col_some(spec, rem):
    if (not pairp(spec)):
        return rem
    elif symbolp(head(spec)):
        return xa_trdyn_col_bnds([spec], rem)
    elif (pairp(head(spec)) and
        pairp(tail(spec)) and
        (tail(tail(spec)) is None) and
        symbolp(head(head(spec))) and
        pairp(tail(head(spec))) and
        (tail(tail(head(spec))) is None) and
        (not (pairp(nth(1, spec)) and pairp(tail(nth(1, spec))) and (tail(tail(nth(1, spec))) is None)))):
        return xa_trdyn_col_bnds([spec], rem)
    else:
        return xa_trdyn_col_bnds(spec, rem)

# Pushes `[-> ret] body...` tail of `def`/`lambda` onto `rem` (`ret` as `'ty`, rest as `'expr`).
def xa_trdyn_col_sig_tail(xs, rem):
    if (pairp(xs) and
        symbolp(head(xs)) and
        (not (head(xs) is None)) and
        al_equal(str(head(xs)), "->") and
        pairp(tail(xs))):
        return cons(cons(nth(1, xs), sym("ty")), xa_trdyn_push_mode(tail(tail(xs)), sym("expr"), rem))
    else:
        return xa_trdyn_push_mode(xs, sym("expr"), rem)

# Indirection keeping `xa-trdyn-col-sfields` free of non-tail direct self-recursion on wrapped field lists.
def xa_trdyn_col_sfields1(fs, rem):
    return xa_trdyn_col_sfields(fs, rem)

# Pushes `struct`/`defstruct` or `data`-variant field specs onto `rem` (`T` as `'ty`, preds as `'expr`).
def xa_trdyn_col_sfields(fs, rem):
    if (not pairp(fs)):
        return rem
    else:
        f = head(fs)
        r1 = (rem if (not pairp(f)) else (xa_trdyn_col_sfields1(f, rem) if pairp(head(f)) else (cons(cons(nth(1, f), sym("ty")), xa_trdyn_push_mode(tail(tail(f)), sym("expr"), rem)) if pairp(tail(f)) else rem)))
        return xa_trdyn_col_sfields(tail(fs), r1)

# Pushes `data` variant specs `(V field...)` onto `rem`.
def xa_trdyn_col_dvars(vs, rem):
    if (not pairp(vs)):
        return rem
    else:
        v = head(vs)
        return xa_trdyn_col_dvars(tail(vs), (xa_trdyn_col_sfields(tail(v), rem) if pairp(v) else rem))

# Pushes `case` clause bodies onto `rem`, skipping every clause's literal datum key head.
def xa_trdyn_col_case_cls(cls, rem):
    if (not pairp(cls)):
        return rem
    else:
        cl = head(cls)
        return xa_trdyn_col_case_cls(tail(cls), (xa_trdyn_push_mode(tail(cl), sym("expr"), rem) if pairp(cl) else rem))

# Pushes `match` (`recv-p` nil) or `recv-match` (`recv-p` t) clauses onto `rem`.
def xa_trdyn_col_mcls(cls, recv_p, rem):
    if (not pairp(cls)):
        return rem
    else:
        cl = head(cls)
        r1 = (
            (
                lambda pat, r0:
                    (
                        xa_trdyn_push_mode(tail(pat), sym("expr"), r0)
                        if (al_truthy(recv_p) and al_truthy(xa_trdyn_head_p(pat, ":after")))
                        else cons(cons(pat, sym("pat")), r0)
                    )
            )(head(cl), xa_trdyn_push_mode(tail(cl), sym("expr"), rem))
            if pairp(cl)
            else rem
        )
        return xa_trdyn_col_mcls(tail(cls), recv_p, r1)

# Pushes `(record ...)` pattern field items onto `rem` (defaults as `'expr`, sub-patterns as `'pat`).
def xa_trdyn_col_rec_items(its, rem):
    if (not pairp(its)):
        return rem
    else:
        it = head(its)
        r1 = (
            rem
            if (not (pairp(it) and al_truthy(xa_proper_list_p(it))))
            else (
                lambda n:
                    (cons(cons(nth(3, it), sym("expr")), rem) if al_equal(n, 4) else (cons(cons(nth(2, it), sym("pat")), rem) if al_equal(n, 3) else (cons(cons(nth(1, it), sym("pat")), rem) if al_equal(n, 2) else rem)))
            )(xa_list_len(it))
        )
        return xa_trdyn_col_rec_items(tail(its), r1)

# Pushes `impl` body entries onto `rem`: `(:type A T)` walks `T` as `'ty`, method definitions as `'expr`.
def xa_trdyn_col_impl(es, rem):
    if (not pairp(es)):
        return rem
    else:
        e = head(es)
        r1 = (
            cons(cons(nth(2, e), sym("ty")), rem)
            if (al_truthy(xa_trdyn_head_p(e, ":type")) and pairp(tail(e)) and pairp(tail(tail(e))))
            else cons(cons(e, sym("expr")), rem)
        )
        return xa_trdyn_col_impl(tail(es), r1)

# Dispatches one expression/form node `x` for `xa-trdyn-collect-m` in `'expr` mode.
def xa_trdyn_col_expr_step(x, rem, acc, ctx):
    if (not (symbolp(head(x)) and (not (head(x) is None)))):
        return xa_trdyn_collect_m(xa_trdyn_push_mode(x, sym("expr"), rem), acc, ctx)
    else:
        hn = string_downcase(str(head(x)))
        args = tail(x)
        if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
            return xa_trdyn_collect_m(rem, acc, ctx)
        elif al_truthy(xa_trdyn_qq_form_p(x)):
            return xa_trdyn_collect_m(xa_trdyn_push_mode(xa_trdyn_qq_holes(x, None), sym("expr"), rem), acc, ctx)
        elif al_truthy(xa_trdyn_pack_form_p(x)):
            return xa_trdyn_collect_m(xa_trdyn_push_mode(tail(args), sym("expr"), rem), (acc if al_truthy(xa_trdyn_ty_name(head(args))) else cons(head(args), acc)), ctx)
        elif (al_equal(hn, "case") and pairp(args)):
            return xa_trdyn_collect_m(cons(cons(head(args), sym("expr")), xa_trdyn_col_case_cls(tail(args), rem)), acc, ctx)
        elif (al_truthy(xa_str_in(hn, "let", "let*", "par-let")) and pairp(args)):
            return xa_trdyn_collect_m(xa_trdyn_col_bnds(head(args), xa_trdyn_push_mode(tail(args), sym("expr"), rem)), acc, ctx)
        elif (al_truthy(xa_str_in(hn, "mv-let", "bind")) and pairp(args)):
            return xa_trdyn_collect_m(xa_trdyn_col_params(head(args), xa_trdyn_push_mode(tail(args), sym("expr"), rem)), acc, ctx)
        elif (al_truthy(xa_str_in(hn, "if-some", "when-some")) and pairp(args)):
            return xa_trdyn_collect_m(xa_trdyn_col_some(head(args), xa_trdyn_push_mode(tail(args), sym("expr"), rem)), acc, ctx)
        elif (al_equal(hn, "match") and pairp(args)):
            return xa_trdyn_collect_m(cons(cons(head(args), sym("expr")), xa_trdyn_col_mcls(tail(args), None, rem)), acc, ctx)
        elif al_equal(hn, "recv-match"):
            return xa_trdyn_collect_m(xa_trdyn_col_mcls(args, True, rem), acc, ctx)
        elif (al_truthy(xa_str_in(hn, "if-match", "when-match")) and pairp(args)):
            return xa_trdyn_collect_m(cons(cons(head(args), sym("pat")), xa_trdyn_push_mode(tail(args), sym("expr"), rem)), acc, ctx)
        elif (al_equal(hn, "lambda") and pairp(args)):
            return xa_trdyn_collect_m(xa_trdyn_col_params(head(args), xa_trdyn_col_sig_tail(tail(args), rem)), acc, ctx)
        elif (al_truthy(xa_str_in(hn, "def", "def-", "defun", "defun-local")) and
            pairp(args) and
            pairp(tail(args))):
            r1 = xa_trdyn_col_params(nth(1, args), xa_trdyn_col_sig_tail(tail(tail(args)), rem))
            r2 = (xa_trdyn_push_mode(tail(head(args)), sym("ty"), r1) if pairp(head(args)) else r1)
            return xa_trdyn_collect_m(r2, acc, ctx)
        elif (al_truthy(xa_str_in(hn, "struct", "defstruct")) and pairp(args)):
            return xa_trdyn_collect_m(xa_trdyn_col_sfields(tail(args), rem), acc, ctx)
        elif (al_equal(hn, "data") and pairp(args)):
            return xa_trdyn_collect_m(xa_trdyn_col_dvars(tail(args), rem), acc, ctx)
        elif (al_truthy(xa_str_in(hn, "type", "newtype")) and pairp(args) and pairp(tail(args))):
            return xa_trdyn_collect_m(cons(cons(nth(1, args), sym("ty")), rem), acc, ctx)
        elif (al_equal(hn, "impl") and pairp(args)):
            return xa_trdyn_collect_m(xa_trdyn_col_impl(tail(args), rem), acc, ctx)
        elif (al_equal(hn, "__xa_mod_top") and pairp(args) and pairp(tail(args))):
            return xa_trdyn_collect_m(cons(cons(nth(1, args), sym("expr")), rem), acc, ctx)
        elif al_truthy(xa_str_in(
            hn,
            "__xa_struct_meta",
            "__xa_data_meta",
            "__xa_type_meta",
            "__xa_newtype_meta",
            "__xa_trait_meta",
            "__xa_trait_meta2"
        )):
            return xa_trdyn_collect_m(xa_trdyn_push_mode(args, sym("ty"), rem), acc, ctx)
        elif (al_equal(hn, "__xa_uniq") and pairp(args) and pairp(tail(args))):
            q = xa_nth_safe(2, args)
            r1 = (
                cons(cons(nth(1, q), sym("ty")), rem)
                if (al_truthy(xa_trdyn_head_p(q, "quote")) and pairp(tail(q)))
                else rem
            )
            return xa_trdyn_collect_m(cons(cons(nth(1, args), sym("expr")), r1), acc, ctx)
        elif (al_truthy(xa_str_in(hn, "law", "bidi-law", "verify-theorem")) and
            pairp(args) and
            pairp(tail(args))):
            return xa_trdyn_collect_m(xa_trdyn_col_params(nth(1, args), xa_trdyn_push_mode(tail(tail(args)), sym("expr"), rem)), acc, ctx)
        else:
            return xa_trdyn_collect_m(xa_trdyn_push_mode(args, sym("expr"), rem), acc, ctx)

# Mode-tagged collector of dyn specs: `'ty` recognizes `(dyn spec)` types, `'pat` walks pattern type/default slots,
# and `'expr` walks declarations/expressions without treating local `(dyn ...)` calls, `let` bindings, or `case`
# datum lists as dyn types.
def xa_trdyn_collect_m(stk, acc, ctx):
    if (stk is None):
        return acc
    else:
        it = head(stk)
        x = head(it)
        mode = tail(it)
        rem = tail(stk)
        if (pairp(x) is None):
            return xa_trdyn_collect_m(rem, acc, ctx)
        elif al_eq(mode, sym("ty")):
            if (al_truthy(xa_trdyn_head_p(x, "quote")) or al_truthy(xa_trdyn_head_p(x, "__xa_vec_lit"))):
                return xa_trdyn_collect_m(rem, acc, ctx)
            elif al_truthy(xa_trdyn_qq_form_p(x)):
                return xa_trdyn_collect_m(xa_trdyn_push_mode(xa_trdyn_qq_holes(x, None), sym("expr"), rem), acc, ctx)
            elif al_truthy(xa_trdyn_dyn_ty_p(x, ctx)):
                return xa_trdyn_collect_m(rem, cons(nth(1, x), acc), ctx)
            elif al_truthy(xa_trdyn_pack_form_p(x)):
                return xa_trdyn_collect_m(xa_trdyn_push_mode(tail(tail(x)), sym("expr"), rem), (acc if al_truthy(xa_trdyn_ty_name(nth(1, x))) else cons(nth(1, x), acc)), ctx)
            else:
                return xa_trdyn_collect_m(xa_trdyn_push_mode(x, sym("ty"), rem), acc, ctx)
        elif al_eq(mode, sym("pat")):
            if (al_truthy(xa_trdyn_head_p(x, "quote")) or al_truthy(xa_trdyn_head_p(x, "__xa_vec_lit"))):
                return xa_trdyn_collect_m(rem, acc, ctx)
            elif (al_truthy(xa_trdyn_head_p(x, ":")) and
                al_truthy(xa_proper_list_p(x)) and
                al_equal(xa_list_len(x), 3)):
                return xa_trdyn_collect_m(cons(cons(nth(1, x), sym("pat")), cons(cons(nth(2, x), sym("ty")), rem)), acc, ctx)
            elif al_truthy(xa_trdyn_head_p(x, "record")):
                return xa_trdyn_collect_m(xa_trdyn_col_rec_items(tail(x), rem), acc, ctx)
            else:
                return xa_trdyn_collect_m(xa_trdyn_push_mode(tail(x), sym("pat"), rem), acc, ctx)
        else:
            return xa_trdyn_col_expr_step(x, rem, acc, ctx)

# Every dyn spec written in type positions or `(pack-dyn spec e)` coercions of a form list, quoted data and
# non-type positions (`let` bindings, `case` keys, expression calls) excluded.
def xa_trdyn_collect(stk, acc, ctx):
    return xa_trdyn_collect_m(xa_trdyn_tag_mode(stk, sym("expr"), None), acc, ctx)

# Every dyn spec written inside a list of pure type expressions (e.g. trait record signatures).
def xa_trdyn_collect_ty(stk, acc, ctx):
    return xa_trdyn_collect_m(xa_trdyn_tag_mode(stk, sym("ty"), None), acc, ctx)

# Tests whether a form is a `(dyn spec)` type: the spec names a declared or seeded trait (with `ctx` the symbol
# `all`, any spec). A list headed by a variable named `dyn`, such as the binding `(dyn (if ...))`, names none.
def xa_trdyn_dyn_ty_p(x, ctx):
    return (
        (
            (
                (
                    True
                    if al_eq(ctx, sym("all"))
                    else (
                        lambda sp:
                            (al_bool((not (xa_trmp_trec(string_downcase(str(sp)), ctx) is None))) if (symbolp(sp) and (not (sp is None))) else (al_bool((not (xa_trmp_trec(string_downcase(str(head(sp))), ctx) is None))) if (pairp(sp) and symbolp(head(sp)) and (not (head(sp) is None))) else None))
                    )(nth(1, x))
                )
                if (tail(tail(x)) is None)
                else None
            )
            if pairp(tail(x))
            else None
        )
        if al_truthy(xa_trdyn_head_p(x, "dyn"))
        else None
    )

# Tests whether a form is a `(pack-dyn spec expr)` coercion: exactly two operands, so a `case` clause such as
# `(pack-dyn t)` that merely names the symbol is never read as one.
def xa_trdyn_pack_form_p(x):
    return (
        (pairp(tail(x)) and (pairp(tail(tail(x))) and al_bool((tail(tail(tail(x))) is None))))
        if al_truthy(xa_trdyn_head_p(x, "pack-dyn"))
        else None
    )

# Tests whether a form is a one-operand `quasiquote` template: its body is data, and only its depth-0 `,` and `,@`
# holes are code, so a macro emitting `(pack-dyn Trait ,e)` names no trait of the unit that defines the macro.
def xa_trdyn_qq_form_p(x):
    return (
        (pairp(tail(x)) and al_bool((tail(tail(x)) is None)))
        if al_truthy(xa_trdyn_head_p(x, "quasiquote"))
        else None
    )

# Pushes the depth-0 hole expressions of a `quasiquote` template onto a walk stack (the template itself is data).
def xa_trdyn_qq_holes(x, rest):
    return xa_append_fast(xa_chk_push_qq_unq_raw([cons(nth(1, x), 0)], None), rest)

# Pushes the elements of a list onto a walk stack (a list's tail is never itself treated as a form, so
# `(f x dyn (g))` names no dyn type); a dotted tail is pushed as one item.
def xa_trdyn_push_elems(x, rest):
    if al_truthy(xa_proper_list_p(x)):
        return xa_append_fast(x, rest)
    else:
        return cons(head(x), cons(tail(x), rest))

# Fails on a quoted dyn struct tag written in source (`'|__struct_ dyn:t|`): dyn values are built only by
# pack-dyn, whose lowering Pass B emits after this check; source naming a generated thunk or stub fails too.
def xa_trdyn_chk_forge(stk):
    if (stk is None):
        return True
    elif pairp(head(stk)):
        return xa_trdyn_chk_forge(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))))
    elif (symbolp(head(stk)) and
        (not (head(stk) is None)) and
        (al_len(str(head(stk))) > 13) and
        al_equal(string_downcase(al_sub(str(head(stk)), 0, 14)), "__struct_ dyn:")):
        raise RuntimeError("Type error: dyn values are built only by pack-dyn")
    elif (symbolp(head(stk)) and
        (not (head(stk) is None)) and
        al_truthy(xa_trdyn_gen_name_p(string_downcase(str(head(stk)))))):
        raise RuntimeError(("Type error: " + (str(head(stk)) + " names a compiler-generated dyn thunk or stub")))
    else:
        return xa_trdyn_chk_forge(tail(stk))

# Tests whether a name is one Pass B generates for dyn thunks (`__xat_dyn_`) or check-copy stubs (`__xat_stub_`).
def xa_trdyn_gen_name_p(nm):
    return (
        (al_bool((al_len(nm) > 10)) and al_equal(al_sub(nm, 0, 10), "__xat_dyn_")) or
        (al_bool((al_len(nm) > 11)) and al_equal(al_sub(nm, 0, 11), "__xat_stub_"))
    )

# Trait-pass gate (`xa-tr-needs-loop`): a form needs Pass A when it writes a `pack-dyn` or a forged dyn tag, so
# a trait-free unit still gets the unknown-trait and forging diagnostics (a `(dyn T)` type with no trait in
# scope is left to the type checker, as a list headed by a variable named `dyn` is not a type).
def xa_trdyn_needs_p(stk, n):
    if (stk is None):
        return None
    elif pairp(head(stk)):
        if al_truthy(xa_trdyn_pack_form_p(head(stk))):
            return True
        else:
            return xa_trdyn_needs_p(xa_trdyn_push_elems(head(stk), tail(stk)), (n + 1))
    elif (symbolp(head(stk)) and
        (not (head(stk) is None)) and
        (al_len(str(head(stk))) > 13) and
        al_equal(string_downcase(al_sub(str(head(stk)), 0, 14)), "__struct_ dyn:")):
        return True
    else:
        return xa_trdyn_needs_p(tail(stk), (n + 1))

# Tests whether a form list uses any dyn type or pack-dyn (Pass A's fast-path gate).
def xa_trdyn_forms_use_p(forms):
    return pairp(xa_trdyn_collect([forms], None, sym("all")))

# Nominal type of one dyn spec, validating its trait, effect arguments and bindings.
def xa_trdyn_spec_type(spec, ctx):
    p = xa_trdyn_spec_parse_x(spec, ctx)
    trec = xa_trmp_trec(nth(0, p), ctx)
    tdisp = xa_tr_trait_disp(nth(0, p), ctx)
    _k = (
        raise_err(("Type error: unknown trait " + (nth(0, p) + " in a dyn type")))
        if (trec is None)
        else True
    )
    n = xa_list_len(xa_tref_trec_eps(trec))
    _n = (
        raise_err(("Type error: (dyn " + (tdisp + (") gives more effect arguments than trait " + (tdisp + " declares")))))
        if (xa_list_len(nth(1, p)) > n)
        else True
    )
    sets = xa_trdyn_spec_sets(nth(1, p), n, tdisp, None)
    return xa_trdyn_nom_type(xa_trdyn_nom_name(nth(0, p), nth(2, p)), xa_trdyn_render_all(sets, None))

# One metadata-only struct record per distinct dyn nominal the specs name, after the object-safety and binding
# checks; returns `(names-avl . metas)`.
def xa_trdyn_metas(specs, ctx, seen, acc):
    if (specs is None):
        return cons(seen, reverse(acc))
    else:
        p = xa_trdyn_spec_parse_x(head(specs), ctx)
        nm = xa_trdyn_nom_name(nth(0, p), nth(2, p))
        if al_truthy(xa_sb_has_p(nm, seen)):
            return xa_trdyn_metas(tail(specs), ctx, seen, acc)
        else:
            _t = xa_trdyn_spec_type(head(specs), ctx)
            return xa_trdyn_metas(tail(specs), ctx, xa_avl_put(nm, True, seen), cons(xa_trdyn_struct_meta(nth(0, p), nth(2, p), nm, ctx), acc))

# The `(__xa_struct_meta " dyn:<t>" ...)` record of one nominal: slot 1 the receiver (`any`), then one field per
# slot-order method typed `(fn (any A2 ...) R E)`, the trait's effect parameters its own. The thunk's own dyn
# parameter is written `any` here so it adds no negative occurrence: the effect variance is the trait's.
def xa_trdyn_struct_meta(tlow, binds, nm, ctx):
    trec = xa_trmp_trec(tlow, ctx)
    tdisp = xa_tr_trait_disp(tlow, ctx)
    order = xa_trdyn_slot_order(tlow, ctx)
    ub = xa_trdyn_unbound_assoc(order, binds, ctx)
    _ub = (
        True
        if (ub is None)
        else raise_err(("Type error: (dyn " + (tdisp + (") must bind associated type " + (head(ub) + (" used by method " + (tail(ub) + ("; write (dyn (" + (tdisp + (" (= (" + (head(ub) + ") T)))")))))))))))
    )
    _s = xa_trdyn_chk_safe(tlow, binds, ctx, 0)
    eps = xa_tref_trec_eps(trec)
    raws = cons(sym("any"), xa_trdyn_field_types(order, sym("any"), binds, ctx, None))
    return [
        sym("__xa_struct_meta"),
        nm,
        xa_list_len(raws),
        cons("any", xa_trdyn_fn_kinds(tail(raws), None)),
        xa_list_len(eps),
        raws,
        eps
    ]

# `"fn"` kind strings, one per thunk field.
def xa_trdyn_fn_kinds(xs, acc):
    if (xs is None):
        return acc
    else:
        return xa_trdyn_fn_kinds(tail(xs), cons("fn", acc))

# Thunk field types of the slot-order methods.
def xa_trdyn_field_types(order, selft, binds, ctx, acc):
    if (order is None):
        return reverse(acc)
    else:
        return xa_trdyn_field_types(tail(order), selft, binds, ctx, cons(xa_trdyn_method_fty(head(order), selft, binds, ctx, None), acc))

# Function type of one slot's thunk: the dyn value, then the method's other parameters, its result and clause,
# all with bound associated types substituted and the effect clause under `sigma` (nil keeps variables).
def xa_trdyn_method_fty(ent, selft, binds, ctx, sigma):
    r = tail(ent)
    tp = head(xa_trmp_trec_tps(xa_trmp_trec(head(ent), ctx)))
    ps = xa_tref_subst(xa_trdyn_bind_tys(xa_tref_ptys(tail(nth(2, r)), None), binds, tp, None), sigma)
    ret = xa_tref_subst(xa_trdyn_bind_ty(nth(3, r), binds, tp), sigma)
    return [sym("fn"), cons(selft, ps), ret, xa_tref_render(xa_tref_norm(nth(4, r), sigma))]

# Rewrites `(dyn spec)` to its nominal type inside a pure type expression.
def xa_trdyn_rw_ty(x, ctx):
    if (pairp(x) is None):
        return x
    elif (al_truthy(xa_trdyn_head_p(x, "quote")) or al_truthy(xa_trdyn_head_p(x, "__xa_vec_lit"))):
        return x
    elif al_truthy(xa_trdyn_qq_form_p(x)):
        return [head(x), xa_trdyn_rw_qq(nth(1, x), 0, ctx)]
    elif al_truthy(xa_trdyn_dyn_ty_p(x, ctx)):
        return xa_trdyn_spec_type(nth(1, x), ctx)
    elif al_truthy(xa_trdyn_pack_form_p(x)):
        return cons(head(x), cons(xa_trdyn_nominal(nth(1, x), ctx), xa_trdyn_rw_elems(tail(tail(x)), ctx, None)))
    else:
        return xa_trdyn_rw_ty_elems(x, ctx, None)

# Rewrites each element of a type list in `'ty` mode, preserving dotted tails.
def xa_trdyn_rw_ty_elems(xs, ctx, acc):
    if pairp(xs):
        return xa_trdyn_rw_ty_elems(tail(xs), ctx, cons(xa_trdyn_rw_ty1(head(xs), ctx), acc))
    else:
        return xa_rev_prepend(acc, xs)

# Indirection keeping `xa-trdyn-rw-ty` free of non-tail direct self-recursion.
def xa_trdyn_rw_ty1(x, ctx):
    return xa_trdyn_rw_ty(x, ctx)

# Rewrites typed parameter entries `((x T [pred...]) x ...)` (`T` as type, preds as expr).
def xa_trdyn_rw_params(ps, ctx, acc):
    if (not pairp(ps)):
        return xa_rev_prepend(acc, ps)
    else:
        p = head(ps)
        np = (
            cons(head(p), cons(xa_trdyn_rw_ty1(nth(1, p), ctx), xa_trdyn_rw_elems(tail(tail(p)), ctx, None)))
            if (pairp(p) and pairp(tail(p)))
            else p
        )
        return xa_trdyn_rw_params(tail(ps), ctx, cons(np, acc))

# Rewrites `let`/`let*`/`par-let` bindings (plain `(v rhs)` keeps `v` verbatim; typed `((v T [pred...]) rhs)` rewrites `T`).
def xa_trdyn_rw_bnds(bs, ctx, acc):
    if (not pairp(bs)):
        return xa_rev_prepend(acc, bs)
    else:
        b = head(bs)
        nb = ((
            lambda nlhs:
                [nlhs, xa_trdyn_rw1(nth(1, b), ctx)]
        )((
                cons(
                    head(head(b)),
                    cons(xa_trdyn_rw_ty1(nth(1, head(b)), ctx), xa_trdyn_rw_elems(tail(tail(head(b))), ctx, None))
                )
                if (pairp(head(b)) and pairp(tail(head(b))))
                else head(b)
            )) if (pairp(b) and pairp(tail(b)) and (tail(tail(b)) is None)) else xa_trdyn_rw1(b, ctx))
        return xa_trdyn_rw_bnds(tail(bs), ctx, cons(nb, acc))

# Rewrites `if-some`/`when-some` binding spec.
def xa_trdyn_rw_some(spec, ctx):
    if (not pairp(spec)):
        return spec
    elif symbolp(head(spec)):
        return head(xa_trdyn_rw_bnds([spec], ctx, None))
    elif (pairp(head(spec)) and
        pairp(tail(spec)) and
        (tail(tail(spec)) is None) and
        symbolp(head(head(spec))) and
        pairp(tail(head(spec))) and
        (tail(tail(head(spec))) is None) and
        (not (pairp(nth(1, spec)) and pairp(tail(nth(1, spec))) and (tail(tail(nth(1, spec))) is None)))):
        return head(xa_trdyn_rw_bnds([spec], ctx, None))
    else:
        return xa_trdyn_rw_bnds(spec, ctx, None)

# Rewrites `[-> ret] body...` tail of `def`/`lambda`.
def xa_trdyn_rw_sig_tail(xs, ctx):
    if (pairp(xs) and
        symbolp(head(xs)) and
        (not (head(xs) is None)) and
        al_equal(str(head(xs)), "->") and
        pairp(tail(xs))):
        return cons(head(xs), cons(xa_trdyn_rw_ty1(nth(1, xs), ctx), xa_trdyn_rw_elems(tail(tail(xs)), ctx, None)))
    else:
        return xa_trdyn_rw_elems(xs, ctx, None)

# Indirection keeping `xa-trdyn-rw-sfields` free of non-tail direct self-recursion on wrapped field lists.
def xa_trdyn_rw_sfields1(fs, ctx):
    return xa_trdyn_rw_sfields(fs, ctx, None)

# Rewrites `struct`/`defstruct` or `data`-variant field specs.
def xa_trdyn_rw_sfields(fs, ctx, acc):
    if (not pairp(fs)):
        return xa_rev_prepend(acc, fs)
    else:
        f = head(fs)
        nf = (f if (not pairp(f)) else (xa_trdyn_rw_sfields1(f, ctx) if pairp(head(f)) else (cons(head(f), cons(xa_trdyn_rw_ty1(nth(1, f), ctx), xa_trdyn_rw_elems(tail(tail(f)), ctx, None))) if pairp(tail(f)) else f)))
        return xa_trdyn_rw_sfields(tail(fs), ctx, cons(nf, acc))

# Rewrites `data` variant specs `(V field...)`.
def xa_trdyn_rw_dvars(vs, ctx, acc):
    if (not pairp(vs)):
        return xa_rev_prepend(acc, vs)
    else:
        v = head(vs)
        nv = (cons(head(v), xa_trdyn_rw_sfields(tail(v), ctx, None)) if pairp(v) else v)
        return xa_trdyn_rw_dvars(tail(vs), ctx, cons(nv, acc))

# Rewrites `case` clause bodies while keeping each clause's literal datum key head verbatim.
def xa_trdyn_rw_case_cls(cls, ctx, acc):
    if (not pairp(cls)):
        return xa_rev_prepend(acc, cls)
    else:
        cl = head(cls)
        ncl = (cons(head(cl), xa_trdyn_rw_elems(tail(cl), ctx, None)) if pairp(cl) else cl)
        return xa_trdyn_rw_case_cls(tail(cls), ctx, cons(ncl, acc))

# Rewrites a pattern: `(: inner T)` rewrites `T` as type, `(record ...)` defaults as expr, sub-patterns as pat.
def xa_trdyn_rw_pat(p, ctx):
    if (not pairp(p)):
        return p
    elif (al_truthy(xa_trdyn_head_p(p, "quote")) or al_truthy(xa_trdyn_head_p(p, "__xa_vec_lit"))):
        return p
    elif (al_truthy(xa_trdyn_head_p(p, ":")) and
        al_truthy(xa_proper_list_p(p)) and
        al_equal(xa_list_len(p), 3)):
        return [head(p), xa_trdyn_rw_pat1(nth(1, p), ctx), xa_trdyn_rw_ty1(nth(2, p), ctx)]
    elif al_truthy(xa_trdyn_head_p(p, "record")):
        return cons(head(p), xa_trdyn_rw_rec_items(tail(p), ctx, None))
    else:
        return cons(head(p), xa_trdyn_rw_pat_elems(tail(p), ctx, None))

# Indirection keeping `xa-trdyn-rw-pat` free of non-tail direct self-recursion.
def xa_trdyn_rw_pat1(p, ctx):
    return xa_trdyn_rw_pat(p, ctx)

# Rewrites sub-pattern list elements in `'pat` mode.
def xa_trdyn_rw_pat_elems(xs, ctx, acc):
    if pairp(xs):
        return xa_trdyn_rw_pat_elems(tail(xs), ctx, cons(xa_trdyn_rw_pat1(head(xs), ctx), acc))
    else:
        return xa_rev_prepend(acc, xs)

# Rewrites `(record ...)` pattern field items.
def xa_trdyn_rw_rec_items(its, ctx, acc):
    if (not pairp(its)):
        return xa_rev_prepend(acc, its)
    else:
        it = head(its)
        nit = (
            it
            if (not (pairp(it) and al_truthy(xa_proper_list_p(it))))
            else (
                lambda n:
                    ([nth(0, it), nth(1, it), nth(2, it), xa_trdyn_rw1(nth(3, it), ctx)] if al_equal(n, 4) else ([nth(0, it), nth(1, it), xa_trdyn_rw_pat1(nth(2, it), ctx)] if al_equal(n, 3) else ([nth(0, it), xa_trdyn_rw_pat1(nth(1, it), ctx)] if al_equal(n, 2) else it)))
            )(xa_list_len(it))
        )
        return xa_trdyn_rw_rec_items(tail(its), ctx, cons(nit, acc))

# Rewrites `match` / `recv-match` clauses.
def xa_trdyn_rw_mcls(cls, recv_p, ctx, acc):
    if (not pairp(cls)):
        return xa_rev_prepend(acc, cls)
    else:
        cl = head(cls)
        ncl = (
            (
                lambda pat:
                    cons(
                        (
                            cons(head(pat), xa_trdyn_rw_elems(tail(pat), ctx, None))
                            if (al_truthy(recv_p) and al_truthy(xa_trdyn_head_p(pat, ":after")))
                            else xa_trdyn_rw_pat1(pat, ctx)
                        ),
                        xa_trdyn_rw_elems(tail(cl), ctx, None)
                    )
            )(head(cl))
            if pairp(cl)
            else cl
        )
        return xa_trdyn_rw_mcls(tail(cls), recv_p, ctx, cons(ncl, acc))

# Rewrites `impl` body entries (`(:type A T)` rewrites `T` as type, methods as forms).
def xa_trdyn_rw_impl(es, ctx, acc):
    if (not pairp(es)):
        return xa_rev_prepend(acc, es)
    else:
        e = head(es)
        ne = (
            [nth(0, e), nth(1, e), xa_trdyn_rw_ty1(nth(2, e), ctx)]
            if (al_truthy(xa_trdyn_head_p(e, ":type")) and pairp(tail(e)) and pairp(tail(tail(e))))
            else xa_trdyn_rw1(e, ctx)
        )
        return xa_trdyn_rw_impl(tail(es), ctx, cons(ne, acc))

# Rewrites `(dyn spec)` in type positions and `(pack-dyn spec e)` in expressions of a form/expression tree,
# leaving quoted data, quasiquote templates (outside holes), `case` datum lists, `let` binder pairs, and
# expression calls `(dyn ...)` untouched.
def xa_trdyn_rw(x, ctx):
    if (pairp(x) is None):
        return x
    elif (not (symbolp(head(x)) and (not (head(x) is None)))):
        return xa_trdyn_rw_elems(x, ctx, None)
    else:
        hd = head(x)
        hn = string_downcase(str(head(x)))
        args = tail(x)
        if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
            return x
        elif al_truthy(xa_trdyn_qq_form_p(x)):
            return [hd, xa_trdyn_rw_qq(head(args), 0, ctx)]
        elif al_truthy(xa_trdyn_pack_form_p(x)):
            return cons(hd, cons(xa_trdyn_nominal(head(args), ctx), xa_trdyn_rw_elems(tail(args), ctx, None)))
        elif (al_equal(hn, "case") and pairp(args)):
            return cons(hd, cons(xa_trdyn_rw1(head(args), ctx), xa_trdyn_rw_case_cls(tail(args), ctx, None)))
        elif (al_truthy(xa_str_in(hn, "let", "let*", "par-let")) and pairp(args)):
            return cons(hd, cons(xa_trdyn_rw_bnds(head(args), ctx, None), xa_trdyn_rw_elems(tail(args), ctx, None)))
        elif (al_truthy(xa_str_in(hn, "mv-let", "bind")) and pairp(args)):
            return cons(hd, cons(xa_trdyn_rw_params(head(args), ctx, None), xa_trdyn_rw_elems(tail(args), ctx, None)))
        elif (al_truthy(xa_str_in(hn, "if-some", "when-some")) and pairp(args)):
            return cons(hd, cons(xa_trdyn_rw_some(head(args), ctx), xa_trdyn_rw_elems(tail(args), ctx, None)))
        elif (al_equal(hn, "match") and pairp(args)):
            return cons(hd, cons(xa_trdyn_rw1(head(args), ctx), xa_trdyn_rw_mcls(tail(args), None, ctx, None)))
        elif al_equal(hn, "recv-match"):
            return cons(hd, xa_trdyn_rw_mcls(args, True, ctx, None))
        elif (al_truthy(xa_str_in(hn, "if-match", "when-match")) and pairp(args)):
            return cons(hd, cons(xa_trdyn_rw_pat1(head(args), ctx), xa_trdyn_rw_elems(tail(args), ctx, None)))
        elif (al_equal(hn, "lambda") and pairp(args)):
            return cons(hd, cons(xa_trdyn_rw_params(head(args), ctx, None), xa_trdyn_rw_sig_tail(tail(args), ctx)))
        elif (al_truthy(xa_str_in(hn, "def", "def-", "defun", "defun-local")) and
            pairp(args) and
            pairp(tail(args))):
            nhdr = (
                cons(head(head(args)), xa_trdyn_rw_ty_elems(tail(head(args)), ctx, None))
                if pairp(head(args))
                else head(args)
            )
            return cons(
                hd,
                cons(
                    nhdr,
                    cons(xa_trdyn_rw_params(nth(1, args), ctx, None), xa_trdyn_rw_sig_tail(tail(tail(args)), ctx))
                )
            )
        elif (al_truthy(xa_str_in(hn, "struct", "defstruct")) and pairp(args)):
            return cons(hd, cons(head(args), xa_trdyn_rw_sfields(tail(args), ctx, None)))
        elif (al_equal(hn, "data") and pairp(args)):
            return cons(hd, cons(head(args), xa_trdyn_rw_dvars(tail(args), ctx, None)))
        elif (al_truthy(xa_str_in(hn, "type", "newtype")) and pairp(args) and pairp(tail(args))):
            return cons(hd, cons(head(args), cons(xa_trdyn_rw_ty1(nth(1, args), ctx), tail(tail(args)))))
        elif (al_equal(hn, "impl") and pairp(args)):
            return cons(hd, cons(head(args), xa_trdyn_rw_impl(tail(args), ctx, None)))
        elif (al_equal(hn, "__xa_mod_top") and pairp(args) and pairp(tail(args))):
            return [hd, head(args), xa_trdyn_rw1(nth(1, args), ctx)]
        elif al_truthy(xa_str_in(
            hn,
            "__xa_struct_meta",
            "__xa_data_meta",
            "__xa_type_meta",
            "__xa_newtype_meta",
            "__xa_trait_meta",
            "__xa_trait_meta2"
        )):
            return cons(hd, xa_trdyn_rw_ty_elems(args, ctx, None))
        elif (al_equal(hn, "__xa_uniq") and pairp(args) and pairp(tail(args))):
            q = xa_nth_safe(2, args)
            nq = (
                [head(q), xa_trdyn_rw_ty1(nth(1, q), ctx)]
                if (al_truthy(xa_trdyn_head_p(q, "quote")) and pairp(tail(q)))
                else q
            )
            if pairp(tail(tail(args))):
                return cons(hd, cons(head(args), cons(xa_trdyn_rw1(nth(1, args), ctx), cons(nq, tail(tail(tail(args)))))))
            else:
                return [hd, head(args), xa_trdyn_rw1(nth(1, args), ctx)]
        elif (al_truthy(xa_str_in(hn, "law", "bidi-law", "verify-theorem")) and
            pairp(args) and
            pairp(tail(args))):
            return cons(
                hd,
                cons(
                    head(args),
                    cons(xa_trdyn_rw_params(nth(1, args), ctx, None), xa_trdyn_rw_elems(tail(tail(args)), ctx, None))
                )
            )
        else:
            return cons(hd, xa_trdyn_rw_elems(args, ctx, None))

# Rewrites each element of a list (never its tails as forms), keeping a dotted tail as written.
def xa_trdyn_rw_elems(xs, ctx, acc):
    if pairp(xs):
        return xa_trdyn_rw_elems(tail(xs), ctx, cons(xa_trdyn_rw1(head(xs), ctx), acc))
    else:
        return xa_rev_prepend(acc, xs)

# Indirection keeping `xa-trdyn-rw` free of non-tail direct self-recursion.
def xa_trdyn_rw1(x, ctx):
    return xa_trdyn_rw(x, ctx)

# Rebuilds a quasiquote template at nesting `depth`, rewriting only its depth-0 `,` / `,@` holes as code; nested
# templates step the depth exactly as `xa-chk-push-qq-unq-raw` does, and `__xa_vec_lit` elements stay elements.
def xa_trdyn_rw_qq(x, depth, ctx):
    if (pairp(x) is None):
        return x
    elif ((al_truthy(xa_trdyn_head_p(x, "unquote")) or al_truthy(xa_trdyn_head_p(x, "unquote-splicing"))) and
        pairp(tail(x)) and
        (tail(tail(x)) is None)):
        return [
            head(x),
            (
                xa_trdyn_rw1(nth(1, x), ctx)
                if al_equal(depth, 0)
                else xa_trdyn_rw_qq1(nth(1, x), (depth - 1), ctx)
            )
        ]
    elif al_truthy(xa_trdyn_qq_form_p(x)):
        return [head(x), xa_trdyn_rw_qq1(nth(1, x), (depth + 1), ctx)]
    elif al_truthy(xa_trdyn_head_p(x, "__xa_vec_lit")):
        return cons(head(x), xa_trdyn_rw_qq_elems(tail(x), depth, ctx, None))
    else:
        return cons(xa_trdyn_rw_qq1(head(x), depth, ctx), xa_trdyn_rw_qq1(tail(x), depth, ctx))

# Rebuilds each element of a quasiquoted `__xa_vec_lit` element list, keeping a dotted tail as written.
def xa_trdyn_rw_qq_elems(xs, depth, ctx, acc):
    if pairp(xs):
        return xa_trdyn_rw_qq_elems(tail(xs), depth, ctx, cons(xa_trdyn_rw_qq1(head(xs), depth, ctx), acc))
    else:
        return xa_rev_prepend(acc, xs)

# Indirection keeping `xa-trdyn-rw-qq` free of non-tail direct self-recursion.
def xa_trdyn_rw_qq1(x, depth, ctx):
    return xa_trdyn_rw_qq(x, depth, ctx)

# Pass A entry (Section 4.2): checks object safety for every trait a dyn type or pack-dyn names, prepends one
# metadata-only struct record per nominal (no constructor, predicate or accessor) and rewrites dyn types; takes
# and returns Pass A's `(forms . ctx)`, recording each nominal's spec in `ctx` for Pass B.
def xa_trdyn_pass_a(forms0, r):
    forms = head(r)
    ctx0 = tail(r)
    _fg = xa_trdyn_chk_forge([forms])
    tns = xa_trdyn_trait_names(forms0, (lambda h: (tail(h) if al_truthy(h) else None))(xa_avl_get(" ?ifm", ctx0)), None)
    notes = xa_trmp_notes(ctx0)
    specs = xa_trdyn_collect([forms], xa_trdyn_ab_specs(notes, ctx0, xa_trdyn_trec_specs(tns, ctx0, None)), ctx0)
    if (specs is None):
        return r
    else:
        ctx = xa_trdyn_rw_ab_all(notes, ctx0, xa_trdyn_rw_trecs(tns, ctx0, ctx0))
        mr = xa_trdyn_metas(reverse(specs), ctx, None, None)
        return cons(xa_append_fast(tail(mr), xa_trdyn_rw(forms, ctx)), xa_trdyn_note_noms(specs, ctx))

# Lowercase names of the traits a unit declares (its `trait` forms) and seeds (sibling trait records).
def xa_trdyn_trait_names(forms, ifm, acc):
    if pairp(forms):
        f = head(forms)
        h = (nth(1, f) if (al_truthy(xa_trdyn_head_p(f, "trait")) and pairp(tail(f))) else None)
        nm = (h if (symbolp(h) and (not (h is None))) else (head(h) if (pairp(h) and symbolp(head(h))) else None))
        return xa_trdyn_trait_names(tail(forms), ifm, (cons(string_downcase(str(nm)), acc) if al_truthy(nm) else acc))
    elif pairp(ifm):
        m = head(ifm)
        return xa_trdyn_trait_names(None, tail(ifm), (
            cons(string_downcase(nth(1, m)), acc)
            if ((al_truthy(xa_trdyn_head_p(m, "__xa_trait_meta2")) or
                    al_truthy(xa_trdyn_head_p(m, "__xa_trait_meta"))) and
                pairp(tail(m)) and
                stringp(nth(1, m)))
            else acc
        ))
    else:
        return acc

# Dyn specs written in the trait records' method signatures (Pass A lowers trait forms into records before
# the dyn rewrite, so their dyn types need the nominal structs too).
def xa_trdyn_trec_specs(tns, ctx, acc):
    if (tns is None):
        return acc
    else:
        return xa_trdyn_trec_specs(tail(tns), ctx, xa_trdyn_collect_ty(xa_trdyn_trec_types(xa_trmp_trec(head(tns), ctx)), acc, ctx))

# Every method parameter and result type of a trait record (slot 2 holds the method records
# `(_ name ((param . type) ...) ret ...)`).
def xa_trdyn_trec_types(trec):
    return xa_trdyn_mrec_types((xa_nth_safe(2, trec) if pairp(trec) else None), None)

# Parameter and result types of a list of method records.
def xa_trdyn_mrec_types(recs, acc):
    if (pairp(recs) is None):
        return acc
    else:
        r = head(recs)
        return xa_trdyn_mrec_types(tail(recs), (
            cons(xa_nth_safe(3, r), xa_trdyn_ptypes(nth(2, r), acc))
            if (pairp(r) and pairp(tail(r)) and pairp(tail(tail(r))))
            else acc
        ))

# Types of `(param . type)` pairs.
def xa_trdyn_ptypes(ps, acc):
    if (pairp(ps) is None):
        return acc
    else:
        return xa_trdyn_ptypes(tail(ps), (cons(tail(head(ps)), acc) if pairp(head(ps)) else acc))

# A trait record with the dyn types of its method parameters and results rewritten to nominals.
def xa_trdyn_rw_trec(trec, ctx):
    return xa_tref_put_nth(trec, 2, xa_trdyn_rw_mrecs(nth(2, trec), ctx, None), None)

# Method records with their parameter types and result rewritten.
def xa_trdyn_rw_mrecs(recs, ctx, acc):
    if (pairp(recs) is None):
        return reverse(acc)
    else:
        r = head(recs)
        return xa_trdyn_rw_mrecs(tail(recs), ctx, cons(
            (
                xa_tref_put_nth(
                    xa_tref_put_nth(r, 2, xa_trdyn_rw_ps(nth(2, r), ctx, None), None),
                    3,
                    xa_trdyn_rw_ty(nth(3, r), ctx),
                    None
                )
                if (pairp(r) and pairp(tail(r)) and pairp(tail(tail(r))) and pairp(tail(tail(tail(r)))))
                else r
            ),
            acc
        ))

# `(param . type)` pairs with each type rewritten.
def xa_trdyn_rw_ps(ps, ctx, acc):
    if (pairp(ps) is None):
        return reverse(acc)
    else:
        return xa_trdyn_rw_ps(tail(ps), ctx, cons(
            (cons(head(head(ps)), xa_trdyn_rw_ty(tail(head(ps)), ctx)) if pairp(head(ps)) else head(ps)),
            acc
        ))

# Rewrites the dyn types inside every listed trait record that has one, so trait method signatures compare
# against the nominal types callers use.
def xa_trdyn_rw_trecs(tns, ctx0, ctx):
    if (tns is None):
        return ctx
    else:
        tr = xa_trmp_trec(head(tns), ctx0)
        return xa_trdyn_rw_trecs(tail(tns), ctx0, (
            ctx
            if ((tr is None) or (xa_trdyn_collect_ty(xa_trdyn_trec_types(tr), None, ctx0) is None))
            else xa_avl_put(("t:" + head(tns)), xa_trdyn_rw_trec(tr, ctx0), ctx)
        ))

# Collects dyn specs written in local impls' associated-type bindings (`(:type A (dyn T))`), which Pass A lowered
# into `ctx` before `xa-trdyn-pass-a` ran.
def xa_trdyn_ab_specs(notes, ctx, acc):
    if (notes is None):
        return acc
    else:
        return xa_trdyn_ab_specs(tail(notes), ctx, xa_trdyn_ab_bind_specs(nth(6, head(notes)), ctx, acc))

# Collects dyn specs from one `(name . type)` associated-type binding list.
def xa_trdyn_ab_bind_specs(bs, ctx, acc):
    if (bs is None):
        return acc
    else:
        return xa_trdyn_ab_bind_specs(tail(bs), ctx, xa_trdyn_collect_ty([tail(head(bs))], acc, ctx))

# Rewrites `(dyn ...)` inside a `(name . type)` associated-type binding list.
def xa_trdyn_rw_ab_binds(bs, ctx, acc):
    if (bs is None):
        return reverse(acc)
    else:
        return xa_trdyn_rw_ab_binds(tail(bs), ctx, cons(cons(head(head(bs)), xa_trdyn_rw_ty(tail(head(bs)), ctx)), acc))

# Rewrites associated-type bindings inside `pp:<trait>` parameterized impl records.
def xa_trdyn_rw_pp_recs(recs, ctx, acc):
    if (recs is None):
        return reverse(acc)
    else:
        rec = head(recs)
        return xa_trdyn_rw_pp_recs(tail(recs), ctx, cons(
            (
                rec
                if (nth(3, rec) is None)
                else xa_tref_put_nth(rec, 3, xa_trdyn_rw_ab_binds(nth(3, rec), ctx, None), None)
            ),
            acc
        ))

# Rewrites associated-type bindings inside `ab:`, `pp:`, `p:`, and ` ?mpimpls` entries of `ctx`.
def xa_trdyn_rw_ab_all(notes, ctx0, ctx):
    if (notes is None):
        return ctx
    else:
        return xa_trdyn_rw_ab_loop(notes, ctx0, ctx, None, None)

# Worker of `xa-trdyn-rw-ab-all` updating concrete `ab:`, parameterized `pp:`/`p:`, and ` ?mpimpls` notes.
def xa_trdyn_rw_ab_loop(notes, ctx0, ctx, ppseen, nacc):
    if (notes is None):
        return xa_avl_put(" ?mpimpls", reverse(nacc), ctx)
    else:
        info = head(notes)
        bs = nth(6, info)
        if ((bs is None) or (xa_trdyn_ab_bind_specs(bs, ctx0, None) is None)):
            return xa_trdyn_rw_ab_loop(tail(notes), ctx0, ctx, ppseen, cons(info, nacc))
        else:
            tlow = nth(0, info)
            nbs = xa_trdyn_rw_ab_binds(bs, ctx0, None)
            ninfo = xa_tref_put_nth(info, 6, nbs, None)
            ivars = nth(5, info)
            if (ivars is None):
                ident = xa_trmp_tuple_ident(nth(3, info))
                return xa_trdyn_rw_ab_loop(tail(notes), ctx0, xa_avl_put(("ab:" + xa_tr_k2(tlow, ident)), nbs, ctx), ppseen, cons(ninfo, nacc))
            else:
                p0 = head(nth(2, info))
                ctx1 = (
                    (
                        lambda pk:
                            (
                                lambda ph:
                                    (ctx if (ph is None) else xa_avl_put(pk, xa_tref_put_nth(tail(ph), 4, nbs, None), ctx))
                            )(xa_avl_get(pk, ctx))
                    )(("p:" + xa_tr_k2(tlow, nth(1, p0))))
                    if ((tail(nth(2, info)) is None) and al_eq(head(p0), sym("k")) and al_truthy(nth(7, info)))
                    else ctx
                )
                ctx2 = (
                    ctx1
                    if al_truthy(xa_sb_has_p(tlow, ppseen))
                    else (
                        lambda pph:
                            (
                                ctx1
                                if (pph is None)
                                else xa_avl_put(("pp:" + tlow), xa_trdyn_rw_pp_recs(tail(pph), ctx0, None), ctx1)
                            )
                    )(xa_avl_get(("pp:" + tlow), ctx1))
                )
                return xa_trdyn_rw_ab_loop(tail(notes), ctx0, ctx2, xa_avl_put(tlow, True, ppseen), cons(ninfo, nacc))

# Parsed spec `(tlow bindings)` of a dyn nominal name, recorded by Pass A under `dyn:<name>`.
def xa_trdyn_nom_info(nm, ctx):
    h = xa_avl_get(("dyn:" + nm), ctx)
    if (h is None):
        return [xa_trdyn_name_trait(nm), None]
    else:
        return tail(h)

# Records the parsed spec of every nominal a spec list names, for Pass B.
def xa_trdyn_note_noms(specs, ctx):
    if (specs is None):
        return ctx
    else:
        p = xa_trdyn_spec_parse_x(head(specs), ctx)
        return xa_trdyn_note_noms(tail(specs), xa_avl_put(("dyn:" + xa_trdyn_nom_name(nth(0, p), nth(2, p))), [nth(0, p), nth(2, p)], ctx))

# Effect sets a dyn nominal type carries (its effect arguments in normal form).
def xa_trdyn_ty_sets(ty):
    if pairp(ty):
        return xa_tref_norm_sets(tail(ty), None, None)
    else:
        return None

# Display of a dyn nominal type as its source spec, `(source !fs)`.
def xa_trdyn_show(ty, ctx):
    nm = xa_trdyn_ty_name(ty)
    return ("(" + (xa_tr_trait_disp(xa_trdyn_name_trait(nm), ctx) + (xa_trdyn_show_sets(xa_trdyn_ty_sets(ty), "") + (xa_trdyn_show_binds(nth(1, xa_trdyn_nom_info(nm, ctx)), "") + ")"))))

# Space-led display of `(= (A) T)` bindings.
def xa_trdyn_show_binds(bs, acc):
    if (bs is None):
        return acc
    else:
        return xa_trdyn_show_binds(tail(bs), (acc + (" (= (" + (head(head(bs)) + (") " + (xa_tr_ty_show(tail(head(bs))) + ")"))))))

# Space-led display of a list of sets.
def xa_trdyn_show_sets(sets, acc):
    if (sets is None):
        return acc
    else:
        return xa_trdyn_show_sets(tail(sets), (acc + (" " + xa_tref_show(head(sets)))))

# Tests whether an inferred receiver type is unusable for packing: unknown, `any`, open or itself dyn.
def xa_trdyn_bad_recv_p(c, tps):
    return (
        True
        if (c is None)
        else (
            True
            if al_equal(xa_tr_ty_key(c), "any")
            else (True if (not (xa_trdyn_ty_name(c) is None)) else xa_tr_ty_open_p(c, tps))
        )
    )

# Variance check of a pack's effect arguments against the receiver's instance effects (Section 4.4).
def xa_trdyn_chk_pack_effs(teps, vars, eff, req, tdisp, cshow, spec):
    if ((teps is None) or (eff is None) or ((pairp(eff) is None) and (pairp(req) is None))):
        return True
    else:
        var = (head(vars) if pairp(vars) else "inv")
        e = (head(eff) if pairp(eff) else None)
        r = (head(req) if pairp(req) else None)
        if al_truthy(xa_tref_var_ok_p(var, e, r)):
            return xa_trdyn_chk_pack_effs(tail(teps), (tail(vars) if pairp(vars) else None), (tail(eff) if pairp(eff) else None), (tail(req) if pairp(req) else None), tdisp, cshow, spec)
        else:
            raise RuntimeError(xa_tref_cat_all(
    [
        "Type error: pack-dyn: impl ",
        tdisp,
        " for ",
        cshow,
        " has effects ",
        xa_tref_show(e),
        " incompatible with (dyn ",
        spec,
        ") (",
        xa_tref_var_word(var),
        " effect parameter ",
        head(teps),
        ")"
    ],
    ""
))

# Associated-type equality of a pack (Section 4.4): every binding of the spec equals the impl's own.
def xa_trdyn_chk_pack_binds(binds, tlow, c, tdisp, cshow, spec, ctx):
    if (binds is None):
        return True
    else:
        ident = xa_tr_ty_ident(c)
        ab = (None if (ident is None) else xa_avl_get(("ab:" + xa_tr_k2(tlow, ident)), ctx))
        hit0 = (None if (ab is None) else xa_trdyn_bind_of(head(head(binds)), tail(ab)))
        hit = (hit0 if al_truthy(hit0) else xa_trdyn_proj_bind(head(head(binds)), c, ctx))
        want = tail(head(binds))
        if (al_truthy(hit) and al_equal(xa_tr_ty_key(tail(hit)), xa_tr_ty_key(want))):
            return xa_trdyn_chk_pack_binds(tail(binds), tlow, c, tdisp, cshow, spec, ctx)
        else:
            raise RuntimeError(xa_tref_cat_all(
    [
        "Type error: pack-dyn: impl ",
        tdisp,
        " for ",
        cshow,
        " binds ",
        head(head(binds)),
        " to ",
        (xa_tr_ty_show(tail(hit)) if al_truthy(hit) else "nothing"),
        ", but (dyn ",
        spec,
        ") requires ",
        xa_tr_ty_show(want)
    ],
    ""
))

# Binding of an associated type at receiver `c` that no concrete `ab:` record holds directly (a parameterized
# impl's binding, or one an object-safe supertrait's impl makes): the projection `(A c)` normalized through
# every impl, as `(name . type)`, or nil when no impl selects it.
def xa_trdyn_proj_bind(aname, c, ctx):
    proj = [string_to_symbol(aname), c]
    nt = (xa_trat_normalize(proj, ctx, None) if al_truthy(xa_trat_proj_p(proj, ctx)) else proj)
    if al_equal(nt, proj):
        return None
    else:
        return cons(aname, nt)

# Name of the thunk serving slot method `m` of trait `tlow` in a pack of receiver component `comp` into nominal `nm`.
# The thunk's first parameter has the nominal's type, so the name keys on it: the plain nominal of `tlow` keeps
# `__xat_dyn_<t>_<c>_<m>`, and any other one (a subtrait's, or one binding associated types) is prefixed as
# `__xat_dyn__<nominal>_<t>_<c>_<m>`. z-encoded components hold no `_` and are never empty, so the forms never meet.
def xa_trdyn_thunk_name(nm, tlow, comp, m):
    tail_2 = (xa_tr_zenc(tlow) + ("_" + (xa_tr_zenc(comp) + ("_" + xa_tr_zenc(xa_tr_base_name(m))))))
    if al_equal(nm, xa_trdyn_nom_name(tlow, None)):
        return ("__xat_dyn_" + tail_2)
    else:
        return ("__xat_dyn__" + (xa_tr_zenc(al_sub(nm, 5, al_len(nm))) + ("_" + tail_2)))

# Typed thunk parameters `((p1 A1) ...)`.
def xa_trdyn_thunk_ps(tys, i, acc):
    if (tys is None):
        return reverse(acc)
    else:
        return xa_trdyn_thunk_ps(tail(tys), (i + 1), cons([string_to_symbol(("__xa_dyn_p" + str(i))), head(tys)], acc))

# Builds (once per unit and nominal) and rewrites the thunk of one slot: a private `def-` taking the dyn value and
# the method's other parameters, declaring only the method's own effects under the receiver's impl, and calling the
# receiver's impl through a `__xa_dynself` read of slot 1. A receiver the naming contract cannot spell (`xa-tr-ty-comp`
# nil) is refused with `xa-tr-rw-bmethod`'s diagnostic instead of reaching the name encoder. `dth:<name>` records the
# canonical key (`xa-tr-ty-key`) of the receiver the thunk was built for: two receivers whose components meet (a `_`
# join, or a printed-form argument against a type name) would otherwise share one thunk, which calls the first
# receiver's impl on the second one's value, so a different key fails closed as in `xa-tr-enqueue`. Returns
# `(name . state)`.
def xa_trdyn_thunk(ent, c, dt, nm, binds, ctx, st):
    comp = xa_trmp_tuple_comp([c], None)
    _c = (
        raise_err(("Type error: type " + (xa_tr_ty_show(xa_trdyn_unmark(c)) + (" cannot instantiate trait " + xa_tr_trait_disp(head(ent), ctx)))))
        if (comp is None)
        else True
    )
    name = xa_trdyn_thunk_name(nm, head(ent), comp, nth(0, tail(ent)))
    key = ("dth:" + name)
    okey = xa_tr_ty_key(c)
    prev = xa_avl_get(key, nth(0, st))
    if ((not (prev is None)) and al_equal(tail(prev), okey)):
        return cons(name, st)
    elif (not (prev is None)):
        raise RuntimeError(("Impl error: pack-dyn receivers " + (tail(prev) + (" and " + (okey + (" both generate " + (name + "; rename one so the generated names stay distinct")))))))
    else:
        trec = xa_trmp_trec(head(ent), ctx)
        sigma = xa_tref_mk_sigma(xa_tref_trec_eps(trec), xa_tref_inst_effs(head(ent), [c], ctx, 0), None)
        fty = xa_trdyn_method_fty(ent, dt, binds, ctx, sigma)
        ps = xa_trdyn_thunk_ps(tail(nth(1, fty)), 1, None)
        recv = [
            sym("__xa_uniq"),
            None,
            [sym("__xa_b_vec-ref"), sym("__xa_dyn_d"), 1],
            None,
            [sym("quote"), [sym("__xa_dynself"), xa_trdyn_unmark(c), dt, c]]
        ]
        body = cons(string_to_symbol(nth(1, tail(ent))), cons(recv, xa_tr_binder_syms(ps, None)))
        eff = nth(3, fty)
        tail_2 = ([body] if al_truthy(xa_tref_pure_sym_p(eff)) else [eff, body])
        f = cons(
            sym("defun-local"),
            cons(
                string_to_symbol(name),
                cons(cons([sym("__xa_dyn_d"), dt], ps), cons(sym("->"), cons(nth(2, fty), tail_2)))
            )
        )
        r = xa_tr_rw_def(f, xa_parse_fn_hdr(string_to_symbol(name), "Function error"), ctx, st)
        s0 = nth(0, nth(1, r))
        old = xa_avl_get(" ?dynths", s0)
        return cons(
            name,
            [
                xa_avl_put(
                    " ?dynths",
                    cons(nth(0, r), (None if (old is None) else tail(old))),
                    xa_avl_put(key, okey, s0)
                ),
                nth(1, nth(1, r)),
                nth(2, nth(1, r))
            ]
        )

# Thunks of every slot-order method, returning `(names . state)`.
def xa_trdyn_thunks(order, c, dt, nm, binds, ctx, st, acc):
    if (order is None):
        return cons(reverse(acc), st)
    else:
        r = xa_trdyn_thunk(head(order), c, dt, nm, binds, ctx, st)
        return xa_trdyn_thunks(tail(order), c, dt, nm, binds, ctx, tail(r), cons(string_to_symbol(head(r)), acc))

# Every thunk definition built during Pass B, in creation order.
def xa_trdyn_thunk_forms(seen):
    h = xa_avl_get(" ?dynths", seen)
    if (h is None):
        return None
    else:
        return reverse(tail(h))

# Rewrites `(pack-dyn <nominal> e)`: types the operand with Pass B's inferencer, checks the receiver's impl, its
# effects by variance and its associated-type bindings, builds the slot thunks and lowers to
# `(__xa_uniq nil (__xa_b_vec '|__struct_ dyn:t| e th ...) nil '(__xa_dynpack <nominal> C))`. Inside a
# template's check copy the operand is only typed (`__xa_dynabs`); each specialization packs concretely.
def xa_trdyn_rw_pack(args, env, tps, ctx, st):
    nt = xa_trdyn_nominal(head(args), ctx)
    nm = xa_trdyn_ty_name(nt)
    info = xa_trdyn_nom_info(nm, ctx)
    tlow = nth(0, info)
    tdisp = xa_tr_trait_disp(tlow, ctx)
    re = xa_tr_rw_expr(nth(1, args), env, xa_trmp_want_clear(tps), ctx, st)
    c = nth(1, re)
    if (al_truthy(xa_tr_abs_p(tps)) and al_truthy(c) and al_truthy(xa_tr_ty_open_p(c, tps))):
        _e = xa_trmp_chk_entailed(tlow, tdisp, [c], tps, ctx)
        return [
            [sym("__xa_uniq"), None, nth(0, re), None, [sym("quote"), [sym("__xa_dynabs"), nt]]],
            nt,
            nth(2, re)
        ]
    elif al_truthy(xa_trdyn_erasable_p(c, nth(1, info), tlow, tps, ctx)):
        return xa_trdyn_rw_pack_c(nt, nm, info, tlow, tdisp, nth(0, re), xa_trdyn_mark(c), ctx, nth(2, re))
    elif al_truthy(xa_trdyn_bad_recv_p(c, tps)):
        raise RuntimeError(("Type error: pack-dyn needs a statically known receiver type for trait " + (tdisp + "; annotate the operand")))
    else:
        return xa_trdyn_rw_pack_c(nt, nm, info, tlow, tdisp, nth(0, re), c, ctx, nth(2, re))

# Tests whether a pack receiver that mentions type variables of an unconstrained generic may pack through the one
# generic instance of a blanket impl (`xa-trdyn-mark`): outside a template's check copy, a structured receiver whose
# trait and every supertrait resolve through a blanket impl of its constructor with no element constraint (so no
# impl body or effect depends on its arguments), and no associated-type binding on the dyn spec (so no slot type
# mentions them).
def xa_trdyn_erasable_p(c, binds, tlow, tps, ctx):
    return (
        (
            (
                (
                    (
                        (
                            (
                                xa_trdyn_free_impls_p(cons(tlow, xa_tr_all_supers(tlow, ctx)), xa_tr_ty_head(c), ctx)
                                if (not (xa_tr_ty_head(c) is None))
                                else None
                            )
                            if al_truthy(xa_tr_ty_open_p(c, tps))
                            else None
                        )
                        if al_truthy(xa_proper_list_p(c))
                        else None
                    )
                    if pairp(c)
                    else None
                )
                if (xa_tr_abs_p(tps) is None)
                else None
            )
            if (binds is None)
            else None
        )
        if al_truthy(c)
        else None
    )

# True when each trait has a blanket impl for constructor `head` whose element constraints are all empty.
def xa_trdyn_free_impls_p(tls, head_2, ctx):
    if (tls is None):
        return True
    else:
        pr = xa_avl_get(("p:" + xa_tr_k2(head(tls), head_2)), ctx)
        return (
            (
                xa_trdyn_free_impls_p(tail(tls), head_2, ctx)
                if al_truthy(xa_trdyn_cps_free_p(nth(0, tail(pr))))
                else None
            )
            if al_truthy(pr)
            else None
        )

# True when no `(tvar trait ...)` element constraint of a blanket impl names a trait or effect.
def xa_trdyn_cps_free_p(cps):
    if (cps is None):
        return True
    elif (pairp(head(cps)) and (tail(head(cps)) is None)):
        return xa_trdyn_cps_free_p(tail(cps))
    else:
        return None

# The receiver of a free blanket impl's generic instance: every argument of the constructor application `c`
# replaced by the marker `__xat_any`, so the instance (`xa-tr-make-spec`) keeps the impl's type variables as its
# own header parameters instead of fixing them, and its name differs from every concrete instance.
def xa_trdyn_mark(c):
    return cons(head(c), xa_trdyn_marks(tail(c), None))

# One `__xat_any` marker per element of a list.
def xa_trdyn_marks(xs, acc):
    if (pairp(xs) is None):
        return acc
    else:
        return xa_trdyn_marks(tail(xs), cons(sym("__xat_any"), acc))

# Tests whether a type is the `__xat_any` marker.
def xa_trdyn_mark_p(x):
    return (symbolp(x) and (al_bool((not (x is None))) and al_equal(string_downcase(str(x)), "__xat_any")))

# The checker's view of a marked receiver: each `__xat_any` argument read as gradual `any` (identity otherwise).
def xa_trdyn_unmark(c):
    if (pairp(c) and al_truthy(xa_proper_list_p(c)) and al_truthy(xa_trdyn_some_mark_p(tail(c)))):
        return cons(head(c), xa_trdyn_unmarks(tail(c), None))
    else:
        return c

# Tests whether a list holds a `__xat_any` marker.
def xa_trdyn_some_mark_p(xs):
    if (pairp(xs) is None):
        return None
    elif al_truthy(xa_trdyn_mark_p(head(xs))):
        return True
    else:
        return xa_trdyn_some_mark_p(tail(xs))

# Each marker of a list replaced by `any`.
def xa_trdyn_unmarks(xs, acc):
    if (pairp(xs) is None):
        return reverse(acc)
    else:
        return xa_trdyn_unmarks(tail(xs), cons((sym("any") if al_truthy(xa_trdyn_mark_p(head(xs))) else head(xs)), acc))

# The receiver a blanket-impl method call dispatches on: outside a check copy, a structured receiver open in
# `tps` whose constructor's impl of `tlow` constrains no element goes to the impl's generic instance (marked);
# any other receiver is returned unchanged.
def xa_trdyn_disp_ty(dty, tlow, tps, ctx):
    pr = (
        xa_avl_get(("p:" + xa_tr_k2(tlow, xa_tr_ty_head(dty))), ctx)
        if (pairp(dty) and
            al_truthy(xa_proper_list_p(dty)) and
            (xa_tr_abs_p(tps) is None) and
            al_truthy(xa_tr_ty_open_p(dty, tps)) and
            (not (xa_tr_ty_head(dty) is None)))
        else None
    )
    if (al_truthy(pr) and
        al_truthy(xa_trdyn_cps_free_p(nth(0, tail(pr)))) and
        al_equal(xa_list_len(nth(1, tail(pr))), xa_list_len(tail(dty)))):
        return xa_trdyn_mark(dty)
    else:
        return dty

# Type variables of a blanket-impl template that an instance binds to the marker (its generic header parameters).
def xa_trdyn_marked_vars(tvs, benv, acc):
    if (tvs is None):
        return reverse(acc)
    elif al_truthy((lambda h: (xa_trdyn_mark_p(tail(h)) if al_truthy(h) else None))(xa_avl_get(head(tvs), benv))):
        return xa_trdyn_marked_vars(tail(tvs), benv, cons(head(tvs), acc))
    else:
        return xa_trdyn_marked_vars(tail(tvs), benv, acc)

# An instance substitution with each marker-bound type variable mapped to itself, so it stays generic.
def xa_trdyn_unmark_env(tvs, benv):
    if (tvs is None):
        return benv
    elif al_truthy((lambda h: (xa_trdyn_mark_p(tail(h)) if al_truthy(h) else None))(xa_avl_get(head(tvs), benv))):
        return xa_trdyn_unmark_env(tail(tvs), xa_avl_put(head(tvs), string_to_symbol(head(tvs)), benv))
    else:
        return xa_trdyn_unmark_env(tail(tvs), benv)

# The concrete-receiver half of `xa-trdyn-rw-pack`.
def xa_trdyn_rw_pack_c(nt, nm, info, tlow, tdisp, e, c, ctx, st):
    cshow = xa_tr_ty_show(xa_trdyn_unmark(c))
    spec = al_sub((xa_trdyn_show(nt, ctx)), 1, (al_len(xa_trdyn_show(nt, ctx)) - 1))
    _im = (True if al_truthy(xa_trmp_has_impl_p(tlow, [c], ctx, 0)) else xa_trmp_no_impl(tdisp, [c], ctx))
    trec = xa_trmp_trec(tlow, ctx)
    eff = xa_tref_inst_effs(tlow, [c], ctx, 0)
    _ef = xa_trdyn_chk_pack_effs(xa_tref_trec_eps(trec), xa_tref_trec_vars(trec), eff, xa_trdyn_ty_sets(nt), tdisp, cshow, spec)
    _bd = xa_trdyn_chk_pack_binds(nth(1, info), tlow, c, tdisp, cshow, spec, ctx)
    dt = xa_trdyn_nom_type(nm, xa_trdyn_render_all(eff, None))
    tr = xa_trdyn_thunks(xa_trdyn_slot_order(tlow, ctx), c, dt, nm, nth(1, info), ctx, st, None)
    vecf = cons(
        sym("__xa_b_vec"),
        cons([sym("quote"), string_to_symbol(("__struct_" + nm))], cons(e, head(tr)))
    )
    return [
        [
            sym("__xa_uniq"),
            None,
            vecf,
            None,
            [
                sym("quote"),
                [
                    sym("__xa_dynpack"),
                    nt,
                    xa_trdyn_unmark(c),
                    (None if al_truthy(xa_str_in_list_p("contra", xa_tref_trec_vars(trec))) else dt)
                ]
            ]
        ],
        nt,
        tail(tr)
    ]

# Index of a method in a slot order, or -1.
def xa_trdyn_slot_of(m, order, i):
    if (order is None):
        return -1
    elif al_equal(nth(0, tail(head(order))), m):
        return i
    else:
        return xa_trdyn_slot_of(m, tail(order), (i + 1))

# Tests whether a trait method call's receiver (its first argument type) is a dyn value.
def xa_trdyn_recv_p(tys):
    return (
        (True if (not (xa_trdyn_ty_name(head(tys)) is None)) else xa_trdyn_head_p(head(tys), "dyn"))
        if pairp(tys)
        else None
    )

# The nominal type of a dyn spec or type, accepting both Pass A's nominal and a raw `(dyn spec)` / bare spec a
# sibling's transported template still spells in source form.
def xa_trdyn_nominal(x, ctx):
    if (not (xa_trdyn_ty_name(x) is None)):
        return xa_trdyn_unref(x)
    elif (al_truthy(xa_trdyn_head_p(x, "dyn")) and pairp(tail(x))):
        return xa_trdyn_spec_type(nth(1, x), ctx)
    else:
        return xa_trdyn_spec_type(x, ctx)

# Rewrites a trait method call on a dyn receiver (Section 4.5):
#   (let ((__xa_dyn_r d)) (funcall (__xa_uniq nil (__xa_b_vec-ref __xa_dyn_r <2+i>) nil '(__xa_dynm <nominal> <fn-type>)) __xa_dyn_r x ...))
# the `fn` type being the slot's method at the receiver's effect arguments. Returns `(form type state)`.
def xa_trdyn_rw_call(hn, args, tys, ctx, st):
    nt = xa_trdyn_nominal(head(tys), ctx)
    nm = xa_trdyn_ty_name(nt)
    info = xa_trdyn_nom_info(nm, ctx)
    tlow = nth(0, info)
    order = xa_trdyn_slot_order(tlow, ctx)
    i = xa_trdyn_slot_of(hn, order, 0)
    _i = (
        raise_err(("Type error: trait method " + (hn + (" is not a method of (dyn " + (xa_tr_trait_disp(tlow, ctx) + ")")))))
        if (i < 0)
        else True
    )
    ent = nth(i, order)
    _ar = (
        True
        if al_equal(xa_list_len(args), xa_list_len(nth(2, tail(ent))))
        else raise_err(("Type error: trait method " + (hn + (" expects " + (str(xa_list_len(nth(2, tail(ent)))) + " arguments")))))
    )
    sigma = (
        xa_tref_mk_sigma(xa_tref_trec_eps(xa_trmp_trec(tlow, ctx)), xa_trdyn_ty_sets(nt), None)
        if al_equal(head(ent), tlow)
        else None
    )
    fty = xa_trdyn_method_fty(ent, nt, nth(1, info), ctx, sigma)
    callee = [
        sym("__xa_uniq"),
        None,
        [sym("__xa_b_vec-ref"), sym("__xa_dyn_r"), (i + 2)],
        None,
        [sym("quote"), [sym("__xa_dynm"), nt, fty]]
    ]
    return [
        [
            sym("let"),
            [[sym("__xa_dyn_r"), head(args)]],
            cons(sym("funcall"), cons(callee, cons(sym("__xa_dyn_r"), tail(args))))
        ],
        nth(2, fty),
        st
    ]

# Types a nullary variant of a generic ADT at its expected type (Wave-T20): the checker gives `(LNil)` the type
# `(LSeq any)`, which no dyn element or claiming type parameter accepts, so a call `(C)` whose expected type is
# `(Owner T ...)` mentioning a dyn nominal or an open type variable is wrapped in
# `(__xa_uniq nil (C) nil '(__xa_dynnull (Owner T ...)))`. Sound because a nullary variant holds no value, so it
# inhabits every instance. Otherwise returns the plain call's `(form type state)` built from the rewritten
# arguments `r0`.
def xa_trdyn_null_wrap(hn, r0, e, env, tps, ctx):
    r = [cons(head(e), nth(0, r0)), xa_tr_call_ty(hn, nth(1, r0), nth(0, r0), tps, ctx), nth(2, r0)]
    vf = (
        None
        if (pairp(tail(e)) or al_truthy(xa_tr_env_has_p(hn, env)))
        else xa_avl_get(("vf:" + hn), ctx)
    )
    w = (None if (vf is None) else xa_trmp_unopt(xa_trmp_want_get(tps)))
    if (al_truthy(vf) and
        (tail(tail(tail(vf))) is None) and
        pairp(head(tail(tail(vf)))) and
        pairp(w) and
        symbolp(head(w)) and
        al_equal(string_downcase(str(head(w))), head(tail(vf))) and
        al_equal(xa_list_len(tail(w)), xa_list_len(head(tail(tail(vf))))) and
        (xa_trdyn_mentions_p([w], "__xat_w") is None) and
        (xa_trat_has_proj_p(w, ctx) is None) and
        (al_truthy(xa_tr_ty_open_p(w, tps)) or al_truthy(xa_trdyn_has_nom_p([w])))):
        return [[sym("__xa_uniq"), None, nth(0, r), None, [sym("quote"), [sym("__xa_dynnull"), w]]], w, nth(2, r)]
    else:
        return r

# The dyn marker spec `(__xa_dynpack ...)` / `(__xa_dynm ...)` / `(__xa_dynself ...)` / `(__xa_dynabs ...)` /
# `(__xa_dynnull ...)` of a 4-slot `__xa_uniq` argument list `(nil X nil 'spec)`, or nil.
def xa_trdyn_mspec(args):
    if (pairp(args) and
        (head(args) is None) and
        pairp(tail(args)) and
        pairp(tail(tail(args))) and
        (nth(2, args) is None) and
        pairp(tail(tail(tail(args)))) and
        (tail(tail(tail(tail(args)))) is None)):
        q = nth(3, args)
        if (al_truthy(xa_trdyn_head_p(q, "quote")) and
            pairp(tail(q)) and
            pairp(nth(1, q)) and
            symbolp(head(nth(1, q))) and
            (not (head(nth(1, q)) is None)) and
            al_truthy(xa_str_in(
                string_downcase(str(head(nth(1, q)))),
                "__xa_dynpack",
                "__xa_dynm",
                "__xa_dynself",
                "__xa_dynabs",
                "__xa_dynnull"
            ))):
            return nth(1, q)
        else:
            return None
    else:
        return None

# Lowercase kind of a marker spec (`"__xa_dynm"`, ...).
def xa_trdyn_mkind(spec):
    return string_downcase(str(head(spec)))

# Pass B's local type of a dyn marker form (the form itself is already lowered): the packed nominal, the slot's
# `fn` type, the receiver type of a `__xa_dynself` read (its marked dispatch type when it records one), the abstract
# nominal, or a nullary variant's expected type.
def xa_trdyn_rw_marker(hd, args, st):
    spec = xa_trdyn_mspec(args)
    k = xa_trdyn_mkind(spec)
    return [
        cons(hd, args),
        (nth(1, spec) if al_equal(k, "__xa_dynabs") else (nth(2, spec) if al_equal(k, "__xa_dynm") else (nth(3, spec) if (al_equal(k, "__xa_dynself") and pairp(tail(tail(tail(spec))))) else nth(1, spec)))),
        st
    ]

# Checker raw-type evaluation of a quoted type.
def xa_trdyn_raw(rawt, state):
    return xa_gtyp_raw_eval(rawt, state[7], state[3], None)

# Types a dyn marker in the generic checker (Section 4.5): the receiver of a pack is checked against `C` like
# an argument (Pass B's inference is re-checked, never trusted) and the pack has its nominal type; a slot read
# checks the dyn value against the marker's nominal and has the slot's `fn` type; a `__xa_dynself` read checks
# the thunk's dyn parameter and has the receiver type; the wrapped vector operation itself is never evaluated.
def xa_trdyn_eval_marker(args, env, kstk, state, dyn):
    spec = xa_trdyn_mspec(args)
    k = xa_trdyn_mkind(spec)
    rhs = nth(1, args)
    if al_equal(k, "__xa_dynpack"):
        return xa_trdyn_eval_pack(spec, rhs, env, kstk, state, dyn)
    elif al_equal(k, "__xa_dynnull"):
        return xa_trdyn_eval_null(spec, rhs, env, kstk, state, dyn)
    elif al_equal(k, "__xa_dynm"):
        return xa_gtyp_cont(
            xa_trdyn_raw(nth(2, spec), state),
            env,
            kstk,
            state,
            xa_trdyn_chk_recv(nth(1, rhs), xa_trdyn_raw(nth(1, spec), state), env, state, dyn)
        )
    elif al_equal(k, "__xa_dynself"):
        return xa_gtyp_cont(
            xa_trdyn_raw(nth(1, spec), state),
            env,
            kstk,
            state,
            xa_trdyn_chk_recv(nth(1, rhs), xa_trdyn_raw(nth(2, spec), state), env, state, dyn)
        )
    else:
        return xa_gtyp_cont(
            xa_trdyn_raw(nth(1, spec), state),
            env,
            kstk,
            state,
            tail(xa_gtyp_eval(rhs, env, None, state, dyn))
        )

# A pack in the checker: the receiver is checked against `C` in check mode (a possibly-`nil` or `any` operand is
# refused exactly as at a typed return), and the impl's own dyn type (its instance effects) must flow into the
# packed nominal through the metadata struct's effect variance (re-checking Pass B's variance check whenever the
# checker can express it: it has no contravariance, so a trait with a contravariant parameter records no impl
# type); the result is the packed nominal.
def xa_trdyn_eval_pack(spec, rhs, env, kstk, state, dyn):
    nt = xa_trdyn_raw(nth(1, spec), state)
    d1 = xa_gtyp_chk_loop([[nth(2, rhs), env, xa_trdyn_raw(nth(2, spec), state)]], state, dyn)
    dt = (nt if (xa_nth_safe(3, spec) is None) else xa_trdyn_raw(nth(3, spec), state))
    ur = xa_gtyp_unify_one(dt, nt, d1)
    if al_truthy(head(ur)):
        return xa_gtyp_cont(nt, env, kstk, state, tail(ur))
    else:
        raise RuntimeError(("Type error in " + (state[0] + (": pack-dyn: the receiver's dyn type " + (xa_gtyp_fmt_eval(dt, head(d1), None) + (" does not flow into " + xa_gtyp_fmt_eval(nt, head(d1), None)))))))

# A `__xa_dynnull` marker in the checker: the call is typed as usual, then re-checked to be an unshadowed nullary
# variant of the ADT the recorded type applies (`xa-trdyn-null-ok-p`); only then does it take the recorded type,
# so a marker on anything else keeps the call's own type and the ordinary checks apply.
def xa_trdyn_eval_null(spec, rhs, env, kstk, state, dyn):
    r = xa_gtyp_eval(rhs, env, None, state, dyn)
    dt = xa_trdyn_raw(nth(1, spec), state)
    ct = xa_gtyp_deref(head(r), head(tail(r)))
    return xa_gtyp_cont(
        (dt if al_truthy(xa_trdyn_null_ok_p(rhs, ct, dt, env, state)) else head(r)),
        env,
        kstk,
        state,
        tail(r)
    )

# Tests whether `rhs` is a call `(C)`, `C` not lexically bound, whose checker type `ct` and the recorded type `dt`
# are instances of one ADT and whose callee is that ADT's generated nullary constructor: no parameters and the
# single body form `(__xa_vec_lit k)` (a tag-only vector no source can spell), `k` a tag of the same ADT. A user
# definition replacing the constructor's name never matches. With no local body for `C` (none, or the body-less record
# of an extern), a sibling unit's constructor qualifies when its interface stub carried that generated body
# (`" ?xnull:<C>"`, `xa-xif-record-xnull`).
def xa_trdyn_null_ok_p(rhs, ct, dt, env, state):
    tname = (
        nth(1, dt)
        if (pairp(dt) and al_equal(head(dt), "g") and pairp(tail(dt)) and stringp(nth(1, dt)))
        else None
    )
    return (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    lambda frec:
                                        (
                                            xa_trdyn_null_xctor_p(str(head(rhs)), tname, state[3])
                                            if ((frec is None) or (pairp(frec) and al_equal(xa_list_len(frec), 4) and (nth(3, frec) is None)))
                                            else xa_trdyn_null_ctor_p(frec, tname, state[3])
                                        )
                                )((None if (state[1] is None) else state[1].get(str(head(rhs)))))
                                if (al_equal(ct, ("struct:" + tname)) or
                                    (pairp(ct) and al_equal(head(ct), "g") and al_equal(nth(1, ct), tname)))
                                else None
                            )
                            if (xa_avl_get(str(head(rhs)), head(env)) is None)
                            else None
                        )
                        if (tail(rhs) is None)
                        else None
                    )
                    if (not (head(rhs) is None))
                    else None
                )
                if symbolp(head(rhs))
                else None
            )
            if pairp(rhs)
            else None
        )
        if al_truthy(tname)
        else None
    )

# Tests whether a sibling interface proved `nm` a generated nullary constructor whose tag belongs to ADT `tname`.
def xa_trdyn_null_xctor_p(nm, tname, st0):
    k = xa_sb_get_val((" ?xnull:" + string_downcase(nm)), st0)
    return (numberp(k) and al_equal(xa_sb_get_val(("datatag:" + str(k)), st0), ("struct:" + tname)))

# Tests whether a function record `(idx n params body)` is a generated nullary constructor of ADT `tname`.
def xa_trdyn_null_ctor_p(frec, tname, st0):
    b = (
        head(nth(3, frec))
        if (pairp(frec) and
            al_equal(xa_list_len(frec), 4) and
            (nth(2, frec) is None) and
            pairp(nth(3, frec)) and
            (tail(nth(3, frec)) is None))
        else None
    )
    return (
        pairp(b) and
        (
            symbolp(head(b)) and
            (
                al_equal(str(head(b)), "__xa_vec_lit") and
                (
                    pairp(tail(b)) and
                    (
                        al_bool((tail(tail(b)) is None)) and
                        (
                            numberp(nth(1, b)) and
                            (
                                al_bool((not f64p(nth(1, b)))) and
                                al_equal(xa_sb_get_val(("datatag:" + str(nth(1, b))), st0), ("struct:" + tname))
                            )
                        )
                    )
                )
            )
        )
    )

# Checks a marker's receiver expression against the type the marker records, like an argument against a
# parameter: its static type must unify with the expected one (an unknown type is absorbed). Returns the state.
def xa_trdyn_chk_recv(e, exp, env, state, dyn):
    r = xa_gtyp_eval(e, env, None, state, dyn)
    ur = xa_gtyp_unify_one(head(r), exp, tail(r))
    if al_truthy(head(ur)):
        return tail(ur)
    else:
        raise RuntimeError(("Type error in " + (state[0] + (": expected " + (xa_gtyp_fmt_eval(exp, head(tail(r)), None) + (", got " + xa_gtyp_fmt_eval(head(r), head(tail(r)), None)))))))

# Dyn nominal name of a checker type (`"struct: dyn:t"` or `("g" " dyn:t" ...)`), or nil.
def xa_trdyn_cty_name(t0):
    if (stringp(t0) and
        (al_len(t0) > 12) and
        al_equal(al_sub(t0, 0, 7), "struct:") and
        al_truthy(xa_trdyn_name_p(al_sub(t0, 7, al_len(t0))))):
        return al_sub(t0, 7, al_len(t0))
    elif (pairp(t0) and
        al_equal(head(t0), "g") and
        pairp(tail(t0)) and
        al_truthy(xa_trdyn_name_p(nth(1, t0)))):
        return nth(1, t0)
    else:
        return None

# Dyn nominal name inside a checker type, looking through closed unions `("or" (m ...))`, join unions
# `("ja" (m ...))`, two-sided joins `("u" a b)` and optionals `("?" t)` (bounded walk), or nil.
def xa_trdyn_cty_find(stk, n):
    if ((stk is None) or (n > 256)):
        return None
    elif (not (xa_trdyn_cty_name(head(stk)) is None)):
        return xa_trdyn_cty_name(head(stk))
    elif (pairp(head(stk)) and
        al_truthy(xa_str_in(head(head(stk)), "or", "ja")) and
        pairp(tail(head(stk))) and
        pairp(nth(1, head(stk)))):
        return xa_trdyn_cty_find(xa_append_fast(nth(1, head(stk)), tail(stk)), (n + 1))
    elif (pairp(head(stk)) and al_truthy(xa_str_in(head(head(stk)), "u", "?"))):
        return xa_trdyn_cty_find(xa_append_fast(tail(head(stk)), tail(stk)), (n + 1))
    else:
        return xa_trdyn_cty_find(tail(stk), (n + 1))

# Opacity (Section 4.4): fails when a vector read, write or comparison receives a dyn value.
def xa_trdyn_opaque_chk(hn, t0, state):
    nm = xa_trdyn_cty_find([t0], 0)
    if (nm is None):
        return True
    else:
        raise RuntimeError(("Type error in " + (state[0] + (": dyn values are opaque; call a trait method of " + xa_trdyn_name_trait(nm)))))

# Opacity over a builtin call (Section 4.4, Decision B11): structural readers, comparisons and hashing reject a
# dyn value in any argument, keyed collection operations in their target or key position, and a `map` literal
# in a key position; storing a dyn value (a list or vector element, a map value) and passing it stay legal.
def xa_trdyn_bi_opaque(hn, arg_vals, state, dyn):
    if al_truthy(xa_str_in(
        hn,
        "at",
        "vec-ref",
        "elt",
        "nth",
        "len",
        "vec-len",
        "length",
        "equal",
        "eq",
        "=",
        "hash",
        "vec->list",
        "vec-slice",
        "vec-sub",
        "vec-append",
        "vec-take",
        "vec-drop",
        "vec-tail",
        "vec-copy",
        "vec-concat",
        "pvec-ref",
        "pvec-get",
        "pvec-get-or",
        "pvec-len",
        "slice",
        "sub",
        "car",
        "cdr",
        "first",
        "rest",
        "reverse",
        "string-length",
        "aref"
    )):
        return xa_trdyn_opaque_args(hn, arg_vals, state, dyn, 0, 1000)
    elif al_truthy(xa_str_in(
        hn,
        "put",
        "get",
        "get-or",
        "map-get",
        "map-get-or",
        "map-put",
        "has",
        "map-has",
        "del",
        "map-del",
        "vec-set",
        "vec-get-or"
    )):
        return xa_trdyn_opaque_args(hn, arg_vals, state, dyn, 0, 2)
    elif al_truthy(xa_str_in(hn, "vec-push", "pvec-push", "pvec-set")):
        return xa_trdyn_opaque_args(hn, arg_vals, state, dyn, 0, 1)
    elif al_equal(hn, "pmap-vec"):
        if (pairp(arg_vals) and pairp(tail(arg_vals))):
            return xa_trdyn_opaque_chk(hn, xa_gtyp_deref_raw(nth(1, arg_vals), head(dyn)), state)
        else:
            return True
    elif al_equal(hn, "pfold"):
        if (pairp(arg_vals) and
            pairp(tail(arg_vals)) and
            pairp(tail(tail(arg_vals))) and
            pairp(tail(tail(tail(arg_vals))))):
            return xa_trdyn_opaque_chk(hn, xa_gtyp_deref_raw(nth(3, arg_vals), head(dyn)), state)
        else:
            return True
    elif al_equal(hn, "map"):
        return xa_trdyn_opaque_keys(hn, arg_vals, state, dyn)
    else:
        return True

# Opacity check of argument positions `i` up to (not including) `lim`.
def xa_trdyn_opaque_args(hn, vals, state, dyn, i, lim):
    if ((pairp(vals) is None) or (i >= lim)):
        return True
    else:
        _c = xa_trdyn_opaque_chk(hn, xa_gtyp_deref_raw(head(vals), head(dyn)), state)
        return xa_trdyn_opaque_args(hn, tail(vals), state, dyn, (i + 1), lim)

# Opacity check of the key positions (even indices) of a `map` literal.
def xa_trdyn_opaque_keys(hn, vals, state, dyn):
    if (pairp(vals) is None):
        return True
    else:
        _c = xa_trdyn_opaque_chk(hn, xa_gtyp_deref_raw(head(vals), head(dyn)), state)
        return xa_trdyn_opaque_keys(hn, (tail(tail(vals)) if pairp(tail(vals)) else None), state, dyn)

# `equal` / `eq` over two argument types: fails on a dyn operand, else answers the builtin's `bool`.
def xa_trdyn_eq_chk(arg_vals, state, res):
    _a = xa_trdyn_opaque_chk("equal", head(arg_vals), state)
    _b = xa_trdyn_opaque_chk("equal", nth(1, arg_vals), state)
    return res

# Tests whether an escaping function is a dyn thunk (Section 4.5): taken only by a pack, effect-tracked through
# the dyn type, so it needs no `!dyn`; an effectful one still sets the module's escape flag.
def xa_trdyn_thunk_fn_p(nm):
    return (stringp(nm) and (al_bool((al_len(nm) > 10)) and al_equal(al_sub(nm, 0, 10), "__xat_dyn_")))

# Escaping functions minus the dyn thunks: a pack does not inherit its thunks' effects (each dyn call is
# charged them through the dyn type instead).
def xa_trdyn_drop_thunks(xs, acc):
    if (xs is None):
        return reverse(acc)
    elif al_truthy(xa_trdyn_thunk_fn_p(head(xs))):
        return xa_trdyn_drop_thunks(tail(xs), acc)
    else:
        return xa_trdyn_drop_thunks(tail(xs), cons(head(xs), acc))

# The dyn thunks among escaping function names.
def xa_trdyn_keep_thunks(xs, acc):
    if (xs is None):
        return reverse(acc)
    elif al_truthy(xa_trdyn_thunk_fn_p(head(xs))):
        return xa_trdyn_keep_thunks(tail(xs), cons(head(xs), acc))
    else:
        return xa_trdyn_keep_thunks(tail(xs), acc)

# Tests whether a dynamic call target is a `__xa_dynm` slot read (an effect-tracked call charged the method's
# effects by the checker, never a pure indirect call).
def xa_trdyn_dynm_callee_p(e):
    return (
        pairp(e) and
        (
            symbolp(head(e)) and
            (
                al_equal(str(head(e)), "__xa_uniq") and
                (
                    al_bool((not (xa_trdyn_mspec(tail(e)) is None))) and
                    al_equal(xa_trdyn_mkind(xa_trdyn_mspec(tail(e))), "__xa_dynm")
                )
            )
        )
    )

# A sibling's signature stub with every dyn type rewritten to this unit's nominal, as `(stub . mod)`: the trait
# comes from the sibling's seeded metadata, and a nominal this unit has not declared itself gets its
# metadata-only struct registered here (the struct is never published, so each importer synthesizes its own;
# layout and slot order depend only on the trait, so values cross units unchanged).
def xa_trdyn_stub_fix(stub, ifm, mod):
    if (xa_trdyn_collect([stub], None, sym("all")) is None):
        return cons(stub, mod)
    else:
        ctx = xa_tr_seed_ctx(ifm, None)
        specs = xa_trdyn_collect([stub], None, ctx)
        return cons(xa_trdyn_rw(stub, ctx), xa_trdyn_reg_structs(specs, ctx, mod))

# Registers the metadata-only struct of each spec's nominal unless the module's type table already has it.
def xa_trdyn_reg_structs(specs, ctx, mod):
    if (specs is None):
        return mod
    else:
        p = xa_trdyn_spec_parse_x(head(specs), ctx)
        nm = xa_trdyn_nom_name(nth(0, p), nth(2, p))
        tt = xa_cmod_typtbl(mod)
        st = (None if (tt is None) else head(tail(tt)))
        have = xa_sb_get_val(("struct:" + nm), st)
        return xa_trdyn_reg_structs(tail(specs), ctx, (
            mod
            if al_truthy(have)
            else xa_scan_pre_struct_meta(xa_trdyn_struct_meta(nth(0, p), nth(2, p), nm, ctx), mod)
        ))

# Rewrites the dyn types that expanding a sibling's type aliases exposed (Pass A ran before the seeded aliases
# were expanded), prepending the metadata struct of every nominal the unit did not already declare.
def xa_trdyn_post_alias(forms, ctx):
    specs = (None if (ctx is None) else xa_trdyn_collect([forms], None, ctx))
    if (specs is None):
        return forms
    else:
        mr = xa_trdyn_metas(reverse(specs), ctx, xa_trdyn_declared(forms, None), None)
        return xa_append_fast(tail(mr), xa_trdyn_rw(forms, ctx))

# Names of the dyn metadata structs a form list already declares, as an AVL set.
def xa_trdyn_declared(forms, acc):
    if (pairp(forms) is None):
        return acc
    elif (al_truthy(xa_trdyn_head_p(head(forms), "__xa_struct_meta")) and
        al_truthy(xa_trdyn_name_p(xa_nth_safe(1, head(forms))))):
        return xa_trdyn_declared(tail(forms), xa_avl_put(nth(1, head(forms)), True, acc))
    else:
        return xa_trdyn_declared(tail(forms), acc)

# A published signature with every dyn type's effect arguments in normal form (sorted, de-duplicated capability
# lists, `!pure` written explicitly), so equal dyn types print identically in XIF1 (Section 9.1).
def xa_trdyn_canon(x):
    if (pairp(x) is None):
        return x
    elif al_truthy(xa_trdyn_head_p(x, "quote")):
        return x
    elif (al_truthy(xa_trdyn_head_p(x, "dyn")) and
        pairp(tail(x)) and
        (tail(tail(x)) is None) and
        pairp(nth(1, x)) and
        symbolp(head(nth(1, x)))):
        return [head(x), cons(head(nth(1, x)), xa_trdyn_canon_args(tail(nth(1, x)), None))]
    else:
        return xa_trdyn_canon_elems(x, None)

# `xa-trdyn-canon` over each element of a list.
def xa_trdyn_canon_elems(xs, acc):
    if pairp(xs):
        return xa_trdyn_canon_elems(tail(xs), cons(xa_trdyn_canon1(head(xs)), acc))
    else:
        return xa_rev_prepend(acc, xs)

# Indirection keeping `xa-trdyn-canon` free of non-tail direct self-recursion.
def xa_trdyn_canon1(x):
    return xa_trdyn_canon(x)

# Normal-form effect arguments of a dyn spec (bindings kept as written).
def xa_trdyn_canon_args(xs, acc):
    if (pairp(xs) is None):
        return reverse(acc)
    elif al_truthy(xa_tref_effarg_p(head(xs))):
        return xa_trdyn_canon_args(tail(xs), cons(
            (lambda n: (sym("!pure") if (n is None) else xa_tref_render(n)))(xa_tref_norm(head(xs), None)),
            acc
        ))
    else:
        return xa_trdyn_canon_args(tail(xs), cons(head(xs), acc))

# Fails on a `(: x (dyn T))` type pattern: a dyn value's effect arguments are erased at run time, so no runtime
# test can tell `(dyn (T !io))` from `(dyn (T !pure))`; dispatch through a trait method instead.
def xa_trdyn_pat_untestable(nm):
    raise RuntimeError(("Match error: type pattern cannot test (dyn " + (xa_trdyn_name_trait(nm) + "); call a trait method instead")))

# Tests whether a typed-match pattern member would take a dyn scrutinee member apart as a vector (Section 4.4
# opacity): a `vec` / `tuple` pattern against a dyn member.
def xa_trdyn_mty_opaque_p(tm, m):
    return (
        al_or(
            (xa_str_in(tm, "vec", "tuple", "vector") if stringp(tm) else None),
            lambda: (
                (xa_str_in(nth(1, tm), "vec", "tuple", "vector") if al_equal(head(tm), "g") else None)
                if pairp(tm)
                else None
            )
        )
        if (not (xa_trdyn_cty_find([m], 0) is None))
        else None
    )

# Trait of the dyn nominal inside a checker member, for diagnostics.
def xa_trdyn_mty_trait(m):
    nm = xa_trdyn_cty_find([m], 0)
    if (nm is None):
        return "?"
    else:
        return xa_trdyn_name_trait(nm)

