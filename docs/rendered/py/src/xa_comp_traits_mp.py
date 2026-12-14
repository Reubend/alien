# [Alien pure view (python) | 234 fns, 0 structs | 0 effectful]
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
def al_div(a, b):  # integers: floored division; floats: IEEE 754 division; mixing int and float is an error
    if type(a) is int and type(b) is int: return a // b
    if type(a) is float and type(b) is float:
        if b == 0.0:
            if a == 0.0 or a != a: return float("nan")
            return float("-inf") if ((a < 0.0) != (str(b) == "-0.0")) else float("inf")
        return a / b
    raise TypeError("Cannot mix integer and float operands")
def al_at(v, i):  # at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
    if v is None: return None
    return v.encode("utf-8", "surrogateescape")[i] if isinstance(v, str) else v[i]
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")

# Work budget shared by projection normalization, bound checking and parameterized-impl search per resolution.
def xa_trmp_budget():
    return 4096

# Every type parameter of a trait record, in declaration order (a Wave-T11 record carries only the first).
def xa_trmp_trec_tps(trec):
    tps = xa_nth_safe(4, trec)
    if pairp(tps):
        return tps
    else:
        return [nth(1, trec)]

# Number of type parameters of a trait record.
def xa_trmp_trec_n(trec):
    return xa_list_len(xa_trmp_trec_tps(trec))

# Supertraits of a trait record as `(super-low index ...)` entries; a Wave-T11 record maps its identity supers.
def xa_trmp_trec_smaps(trec):
    sm = xa_nth_safe(5, trec)
    if pairp(sm):
        return sm
    else:
        return xa_trmp_ident_smaps(xa_nth_safe(3, trec), None)

# Identity index maps `(s 0)` of the Wave-T11 supertrait names of a single-parameter trait.
def xa_trmp_ident_smaps(ss, acc):
    if (pairp(ss) is None):
        return reverse(acc)
    else:
        return xa_trmp_ident_smaps(tail(ss), cons([head(ss), 0], acc))

# Associated type declarations of a trait record, `((name-low disp (bound-low ...)) ...)`.
def xa_trmp_trec_assocs(trec):
    return xa_nth_safe(6, trec)

# Trait record of a lowercase trait name, or nil.
def xa_trmp_trec(tlow, ctx):
    h = xa_avl_get(("t:" + tlow), ctx)
    if (h is None):
        return None
    else:
        return tail(h)

# Tests whether a trait takes the Wave-T15 path: several parameters, associated types or index-mapped supers.
def xa_trmp_mp_trec_p(trec):
    return pairp(xa_nth_safe(4, trec))

# Tests whether a datum is a keyword symbol such as `:type` or `:where`.
def xa_trmp_kw_p(x):
    return (
        symbolp(x) and
        (
            al_bool((not (x is None))) and
            (al_bool((al_len(str(x)) > 1)) and al_equal(al_at(str(x), 0), 58))
        )
    )

# Tests whether a datum is the `:type` keyword that heads an associated type entry.
def xa_trmp_type_kw_p(x):
    return (symbolp(x) and (al_bool((not (x is None))) and al_equal(string_downcase(str(x)), ":type")))

# Tests whether a trait or impl body entry is an associated type entry `(:type ...)`.
def xa_trmp_assoc_entry_p(e):
    return (xa_trmp_type_kw_p(head(e)) if pairp(e) else None)

# Position of a string in a list, or -1.
def xa_trmp_index_of(s, xs, i):
    if (pairp(xs) is None):
        return -1
    elif al_equal(s, head(xs)):
        return i
    else:
        return xa_trmp_index_of(s, tail(xs), (i + 1))

# Elements of `xs` at each index of `is`, in index order (nil for an out-of-range index).
def xa_trmp_pick(xs, is_, acc):
    if (pairp(is_) is None):
        return reverse(acc)
    else:
        return xa_trmp_pick(xs, tail(is_), cons(xa_nth_safe(head(is_), xs), acc))

# AVL substitution binding each name of `ns` to the element of `tys` in the same position.
def xa_trmp_zip_avl(ns, tys, acc):
    if ((pairp(ns) is None) or (pairp(tys) is None)):
        return acc
    else:
        return xa_trmp_zip_avl(tail(ns), tail(tys), xa_avl_put(head(ns), head(tys), acc))

# Joins a list of strings with a separator.
def xa_trmp_join(xs, sep, acc):
    if (pairp(xs) is None):
        return acc
    elif al_equal(acc, ""):
        return xa_trmp_join(tail(xs), sep, head(xs))
    else:
        return xa_trmp_join(tail(xs), sep, (acc + (sep + head(xs))))

# Display form of a type tuple in diagnostics: `(i64 str)`.
def xa_trmp_tuple_show(tys):
    return format_sexp(tys)

# Canonical identity of a concrete type tuple: the Wave-T11 identity for one position, else the printed list
# of the per-position structural keys (printing is injective under the One Reader rule).
def xa_trmp_tuple_ident(tys):
    if (tail(tys) is None):
        return xa_tr_ty_ident(head(tys))
    else:
        return format_sexp(xa_trmp_keys(tys, None))

# Structural keys of every type of a list.
def xa_trmp_keys(tys, acc):
    if (pairp(tys) is None):
        return reverse(acc)
    else:
        return xa_trmp_keys(tail(tys), cons(xa_tr_ty_key(head(tys)), acc))

# Mangled component of a type tuple: per-position components joined by `__`, or nil when one has none.
def xa_trmp_tuple_comp(tys, acc):
    if (pairp(tys) is None):
        return acc
    else:
        c = xa_tr_ty_comp(head(tys))
        if (c is None):
            return None
        elif (acc is None):
            return xa_trmp_tuple_comp(tail(tys), c)
        else:
            return xa_trmp_tuple_comp(tail(tys), (acc + ("__" + c)))

# Validates the type parameter list of a multi-parameter trait header into lowercase names.
def xa_trmp_chk_tparams(xs, disp, seen, acc):
    if (xs is None):
        return reverse(acc)
    elif (pairp(xs) is None):
        raise RuntimeError(("Trait error: malformed header of trait " + disp))
    else:
        p = head(xs)
        raw = (str(p) if (symbolp(p) and (not (p is None))) else "")
        low = string_downcase(raw)
        if al_truthy(xa_trmp_kw_p(p)):
            raise RuntimeError(("Type error: keyword " + (raw + " is not a type parameter")))
        elif al_truthy(xa_sym_bang_p(p)):
            raise RuntimeError(("Trait error: invalid effect parameter " + (raw + (" in the header of trait " + disp))))
        elif (al_equal(raw, "") or
            al_truthy(xa_prim_type_name_p(low)) or
            (string_find(raw, "/", 0) >= 0) or
            al_equal(al_at(raw, 0), 32)):
            raise RuntimeError(("Trait error: invalid type parameter " + ((format_sexp(p) if al_equal(raw, "") else raw) + (" in trait " + disp))))
        elif al_truthy(xa_sb_has_p(low, seen)):
            raise RuntimeError(("Trait error: trait " + (disp + (" declares type parameter " + (raw + " twice")))))
        else:
            return xa_trmp_chk_tparams(tail(xs), disp, xa_avl_put(low, True, seen), cons(low, acc))

# Tests whether a trait declaration needs the Wave-T15 path: several header parameters, an associated type entry,
# or a supertrait applied to anything but the trait's single parameter.
def xa_trmp_trait_form_p(f):
    hdr = (nth(1, f) if pairp(tail(f)) else None)
    return (
        (
            (
                (
                    True
                    if pairp(tail(tail(hdr)))
                    else al_or(
                        xa_trmp_kw_p(nth(1, hdr)),
                        lambda: al_or(
                            xa_decl_name_bad_p(head(hdr)),
                            lambda: al_or(
                                xa_decl_name_bad_p(nth(1, hdr)),
                                lambda: al_or(
                                    xa_trmp_has_assoc_p(tail(tail(f))),
                                    lambda: xa_trmp_nonident_super_p(tail(tail(f)), nth(1, hdr))
                                )
                            )
                        )
                    )
                )
                if pairp(tail(hdr))
                else None
            )
            if al_truthy(xa_proper_list_p(hdr))
            else None
        )
        if pairp(hdr)
        else None
    )

# Tests whether a trait body declares an associated type.
def xa_trmp_has_assoc_p(xs):
    if (pairp(xs) is None):
        return None
    elif al_truthy(xa_trmp_assoc_entry_p(head(xs))):
        return True
    else:
        return xa_trmp_has_assoc_p(tail(xs))

# Tests whether a `:super` clause applies a supertrait to anything other than the single parameter `tp`.
def xa_trmp_nonident_super_p(xs, tp):
    if ((
        ((pairp(tail(xs)) and pairp(nth(1, xs))) if al_truthy(xa_tr_super_kw_p(head(xs))) else None)
        if pairp(xs)
        else None
    ) is None):
        return None
    else:
        spec = nth(1, xs)
        return xa_trmp_nonident_loop(([spec] if symbolp(head(spec)) else spec), tp)

# Scans supertrait entries for one that is not a single-argument `(Super x)` (the Wave-T11 path validates those,
# with its own diagnostics, when the declaring trait has one parameter).
def xa_trmp_nonident_loop(es, tp):
    if (pairp(es) is None):
        return None
    elif (pairp(head(es)) and pairp(tail(head(es))) and (tail(tail(head(es))) is None)):
        return xa_trmp_nonident_loop(tail(es), tp)
    else:
        return True

# Validates one `(Super tpi ... [E ...])` supertrait entry of a Wave-T15 trait into `(super-low index ...)`: the
# supertrait must be declared, applied at its own arity, to parameters of the declaring trait (trailing effect
# arguments, Wave-T18 rule 15, are validated and recorded by `xa-tref-super-effs`).
def xa_trmp_super_entry(e, disp, low, tps, ctx):
    _sh = (
        True
        if (pairp(e) and
            al_truthy(xa_proper_list_p(e)) and
            symbolp(head(e)) and
            (not (head(e) is None)) and
            pairp(tail(e)))
        else raise_err(("Trait error: trait " + (disp + " has a malformed :super clause")))
    )
    sdisp = str(head(e))
    slow = string_downcase(sdisp)
    _self = (
        raise_err(("Trait error: trait " + (disp + " is its own supertrait")))
        if al_equal(slow, low)
        else True
    )
    srec = xa_trmp_trec(slow, ctx)
    prov = (xa_sb_has_p(" ?iface", ctx) if (srec is None) else None)
    _k = (
        raise_err(("Trait error: unknown supertrait " + (sdisp + (" of trait " + disp))))
        if ((srec is None) and (prov is None))
        else True
    )
    targs = tail(xa_tref_strip_app(e))
    _ar = (
        True
        if al_truthy(prov)
        else xa_trmp_chk_arity(sdisp, xa_trmp_trec_n(srec), xa_list_len(targs))
    )
    idx = xa_trmp_super_idxs(targs, tps, sdisp, disp, None)
    _cy = (
        raise_err(("Trait error: supertrait cycle between " + (disp + (" and " + sdisp))))
        if al_truthy(xa_tr_eff_member_p(low, xa_trmp_super_names_close([slow], ctx)))
        else True
    )
    return cons(slow, idx)

# Fails with the Section 2.9 arity diagnostic unless a trait application has the trait's own arity.
def xa_trmp_chk_arity(tdisp, want, got):
    if al_equal(want, got):
        return True
    else:
        raise RuntimeError(("Type error: trait " + (tdisp + (" expects " + (str(want) + ((" type argument, got " if al_equal(want, 1) else " type arguments, got ") + str(got)))))))

# Indices into the declaring trait's parameters of every argument of a supertrait entry.
def xa_trmp_super_idxs(xs, tps, sdisp, disp, acc):
    if (pairp(xs) is None):
        return reverse(acc)
    else:
        a = head(xs)
        i = (xa_trmp_index_of(string_downcase(str(a)), tps, 0) if symbolp(a) else -1)
        if (i < 0):
            raise RuntimeError(("Trait error: supertrait " + (sdisp + (" of trait " + (disp + (" must be applied to type parameters of " + disp))))))
        else:
            return xa_trmp_super_idxs(tail(xs), tps, sdisp, disp, cons(i, acc))

# Transitive supertrait names of a work list (each visited once, the walk bounded), over index-mapped records.
def xa_trmp_super_names_close(work, ctx):
    return xa_trmp_snc_loop(work, ctx, None, None, 0)

# Breadth-first walk of `xa-trmp-super-names-close`.
def xa_trmp_snc_loop(work, ctx, seen, acc, n):
    if ((pairp(work) is None) or (n > xa_tr_super_cap())):
        return reverse(acc)
    elif al_truthy(xa_sb_has_p(head(work), seen)):
        return xa_trmp_snc_loop(tail(work), ctx, seen, acc, (n + 1))
    else:
        r = xa_trmp_trec(head(work), ctx)
        return xa_trmp_snc_loop(xa_append_fast(
            tail(work),
            (None if (r is None) else xa_trmp_smap_names(xa_trmp_trec_smaps(r), None))
        ), ctx, xa_avl_put(head(work), True, seen), cons(head(work), acc), (n + 1))

# Supertrait names of a list of index-mapped entries.
def xa_trmp_smap_names(sm, acc):
    if (pairp(sm) is None):
        return reverse(acc)
    else:
        return xa_trmp_smap_names(tail(sm), cons(head(head(sm)), acc))

# Validates every supertrait entry of a Wave-T15 trait, dropping an exact repeat.
def xa_trmp_super_entries(es, disp, low, tps, ctx, acc):
    if (pairp(es) is None):
        return reverse(acc)
    else:
        e = xa_trmp_super_entry(head(es), disp, low, tps, ctx)
        return xa_trmp_super_entries(tail(es), disp, low, tps, ctx, (acc if al_truthy(xa_trmp_entry_member_p(e, acc)) else cons(e, acc)))

# Tests whether an index-mapped supertrait entry is already in a list.
def xa_trmp_entry_member_p(e, es):
    if (pairp(es) is None):
        return None
    elif al_equal(format_sexp(e), format_sexp(head(es))):
        return True
    else:
        return xa_trmp_entry_member_p(e, tail(es))

# Wave-T11 identity supertrait names of a single-parameter trait: entries applying a unary super to index 0.
def xa_trmp_ident_names(sm, n, acc):
    if ((pairp(sm) is None) or (n > 1)):
        return reverse(acc)
    elif (al_equal(xa_list_len(head(sm)), 2) and al_equal(nth(1, head(sm)), 0)):
        return xa_trmp_ident_names(tail(sm), n, cons(head(head(sm)), acc))
    else:
        return xa_trmp_ident_names(tail(sm), n, acc)

# Splits a trait body into `(assoc-entries . method-entries)`, keeping source order inside each.
def xa_trmp_split_assocs(xs, as_, ms):
    if (pairp(xs) is None):
        return cons(reverse(as_), reverse(ms))
    elif al_truthy(xa_trmp_assoc_entry_p(head(xs))):
        return xa_trmp_split_assocs(tail(xs), cons(head(xs), as_), ms)
    else:
        return xa_trmp_split_assocs(tail(xs), as_, cons(head(xs), ms))

# Validates the Wave-T15 trait form `(trait (T a b ...) [:super ...] [(:type A ...)] method ...)` into the trait
# table, with its methods (`m:`) and associated type names (`at:`) in the program-wide member namespace.
def xa_trmp_add_trait(f, ctx):
    hdr = nth(1, f)
    _sh = (
        True
        if (al_truthy(xa_proper_list_p(f)) and
            pairp(hdr) and
            al_truthy(xa_proper_list_p(hdr)) and
            symbolp(head(hdr)) and
            (not (head(hdr) is None)))
        else raise_err("Trait error: expected (trait (Name a) (method ((x a) ...) -> R) ...)")
    )
    disp = str(head(hdr))
    low = string_downcase(disp)
    _sp = xa_rec_chk_decl_name(disp)
    _nmok = (
        raise_err(("Trait error: invalid trait name " + disp))
        if (al_truthy(xa_builtin_type_name_p(xa_tr_base_name(low))) or
            (xa_tr_qual_name_ok_p(low) is None) or
            al_truthy(xa_decl_name_bad_p(head(hdr))))
        else True
    )
    eps = xa_tref_hdr_eps(tail(hdr), disp, None, None)
    thdr = xa_tref_hdr_types(tail(hdr), None)
    _np = (
        True
        if pairp(thdr)
        else raise_err(("Trait error: trait " + (disp + " expects at least 1 type parameter")))
    )
    tps = xa_trmp_chk_tparams(thdr, disp, None, None)
    _dup = (
        raise_err(("Trait error: duplicate trait " + disp))
        if al_truthy(xa_sb_has_p(("t:" + low), ctx))
        else True
    )
    sp = xa_tr_split_super(tail(tail(f)), disp)
    smaps = xa_trmp_super_entries(head(sp), disp, low, tps, ctx, None)
    sa = xa_trmp_split_assocs(tail(sp), None, None)
    assocs = xa_trat_parse_decls(head(sa), disp, low, tps, ctx, None, None)
    ms = tail(sa)
    _m0 = (True if pairp(ms) else raise_err(("Trait error: trait " + (disp + " declares no methods"))))
    ms2 = xa_trat_expand_bare_ms(ms, assocs, tps, None)
    tp1 = (head(tps) if (tail(tps) is None) else None)
    actx = xa_trat_add_names(assocs, low, ctx)
    recs0 = xa_tr_exp_recs(xa_tr_parse_methods(ms2, disp, tp1, actx, None, None), tps, actx, None)
    recs = xa_trmp_method_dets(recs0, tps, disp, actx, None)
    _mm = xa_tr_chk_method_mods(recs, xa_tr_name_mod(low), disp)
    eff = xa_tref_with_super_effs(
        xa_tref_chk_trait(recs, eps, disp),
        xa_tref_super_effs(head(sp), eps, disp, ctx, None)
    )
    rec = xa_tref_trec_with_eff(
        [disp, head(tps), recs, xa_trmp_ident_names(smaps, xa_list_len(tps), None), tps, smaps, assocs],
        eff
    )
    ctx1 = xa_avl_put(("t:" + low), rec, actx)
    return xa_tr_add_methods(recs, low, ctx1)

# Determinacy and mention check of each method of a Wave-T15 trait: every trait parameter must occur in a
# parameter type or the return type outside projection arguments. Slot 5 becomes the first-parameter dispatch
# index of the first trait parameter (-1 when none) and slot 8 the record `((tp . arg-index-or-nil) ...)`.
def xa_trmp_method_dets(recs, tps, disp, ctx, acc):
    if (recs is None):
        return reverse(acc)
    else:
        r = head(recs)
        dets = xa_trmp_dets_of(tps, nth(2, r), nth(3, r), nth(1, r), disp, ctx, None)
        single = al_bool((tail(tps) is None))
        idx = (nth(5, r) if al_truthy(single) else xa_tr_disp_idx(nth(2, r), head(tps), 0))
        return xa_trmp_method_dets(tail(recs), tps, disp, ctx, cons(
            [
                nth(0, r),
                nth(1, r),
                nth(2, r),
                nth(3, r),
                nth(4, r),
                idx,
                xa_nth_safe(6, r),
                xa_nth_safe(7, r),
                dets
            ],
            acc
        ))

# Determinacy entries of one method: the first parameter whose type mentions each trait parameter, nil when only
# the return type mentions it, and the Section 2.9 diagnostic when neither does.
def xa_trmp_dets_of(tps, ps, ret, mdisp, disp, ctx, acc):
    if (tps is None):
        return reverse(acc)
    else:
        tp = head(tps)
        i = xa_trmp_param_mention(ps, tp, 0, ctx)
        _m = (
            True
            if ((i >= 0) or al_truthy(xa_trmp_mentions_p(ret, tp, ctx)))
            else raise_err(("Trait error: method " + (mdisp + (" of trait " + (disp + (" does not mention type parameter " + tp))))))
        )
        return xa_trmp_dets_of(tail(tps), ps, ret, mdisp, disp, ctx, cons(cons(tp, (i if (i >= 0) else None)), acc))

# Index of the first `(name . type)` parameter whose type mentions `tp` outside projections, or -1.
def xa_trmp_param_mention(ps, tp, i, ctx):
    if (pairp(ps) is None):
        return -1
    elif al_truthy(xa_trmp_mentions_p(tail(head(ps)), tp, ctx)):
        return i
    else:
        return xa_trmp_param_mention(tail(ps), tp, (i + 1), ctx)

# Tests whether a type expression mentions the type variable `tp` outside the arguments of a projection.
def xa_trmp_mentions_p(ty, tp, ctx):
    return xa_trmp_mentions_loop([ty], tp, ctx)

# Explicit-stack walk of `xa-trmp-mentions-p`.
def xa_trmp_mentions_loop(stk, tp, ctx):
    if (stk is None):
        return None
    else:
        x = head(stk)
        rem = tail(stk)
        if (x is None):
            return xa_trmp_mentions_loop(rem, tp, ctx)
        elif symbolp(x):
            if al_equal(string_downcase(str(x)), tp):
                return True
            else:
                return xa_trmp_mentions_loop(rem, tp, ctx)
        elif (pairp(x) and al_truthy(xa_trat_proj_p(x, ctx))):
            return xa_trmp_mentions_loop(rem, tp, ctx)
        elif pairp(x):
            return xa_trmp_mentions_loop(cons(head(x), cons(tail(x), rem)), tp, ctx)
        else:
            return xa_trmp_mentions_loop(rem, tp, ctx)

# Environment mode of `xa-tr-subst-tp` (a nil type parameter): with a `" ?bare"` entry the bare associated type
# names of the map it holds are expanded, otherwise every trait parameter is substituted at once through the
# AVL map `env`, which is how an impl of a multi-parameter trait instantiates its signatures and default bodies.
def xa_trmp_subst_mode(ty, env):
    h = xa_avl_get(" ?bare", env)
    nm = xa_avl_get(" ?norm", env)
    if (not (h is None)):
        return xa_trat_bare_ty(ty, tail(h))
    elif (nm is None):
        return xa_tr_subst_env(ty, env)
    else:
        n = tail(nm)
        return xa_trat_normalize(xa_tr_subst_env(ty, env), nth(0, n), [nth(1, n), nth(2, n), nth(3, n)])

# Tests whether an `(impl X Y ...)` form is parameterized: `Y` is a proper list headed by a symbol that is no
# definition keyword (`def`, `defun`, `def-`, `defun-local`, by base name) and no keyword such as `:type`. Every
# reader of impl headers shares this rule, so `(impl (T i64) (def- m ...))` is a concrete impl everywhere.
def xa_trmp_pimpl_form_p(f):
    return (
        (
            (
                (
                    (
                        (
                            symbolp(head(nth(2, f))) and
                            (
                                al_bool((not (head(nth(2, f)) is None))) and
                                (
                                    al_bool((xa_trmp_kw_p(head(nth(2, f))) is None)) and
                                    al_bool((xa_str_in(
                                        xa_tr_base_name(string_downcase(str(head(nth(2, f))))),
                                        "def",
                                        "defun",
                                        "def-",
                                        "defun-local"
                                    ) is None))
                                )
                            )
                        )
                        if al_truthy(xa_proper_list_p(nth(2, f)))
                        else None
                    )
                    if pairp(nth(2, f))
                    else None
                )
                if pairp(nth(1, f))
                else None
            )
            if pairp(tail(tail(f)))
            else None
        )
        if pairp(tail(f))
        else None
    )

# Trait application header of an impl form (`(Trait T ...)`), whichever of the two shapes it takes.
def xa_trmp_impl_hdr(f):
    if al_truthy(xa_trmp_pimpl_form_p(f)):
        return xa_tref_strip_app(nth(2, f))
    elif pairp(tail(f)):
        return xa_tref_strip_app(nth(1, f))
    else:
        return None

# Target types of an impl form, `(T1 ... Tn)`.
def xa_trmp_impl_targets(f):
    h = xa_trmp_impl_hdr(f)
    if pairp(h):
        return tail(h)
    else:
        return None

# Wave-T15 A+B: rejects an impl any of whose target positions is a structural record type, written directly or
# through a type alias (impl variables shadow aliases of the same name). Records are not impl targets this wave.
def xa_trmp_chk_rec_targets(f, ctx):
    ivs = (xa_trmp_rec_ivars(nth(1, f), None) if al_truthy(xa_trmp_pimpl_form_p(f)) else None)
    return xa_trmp_chk_rec_targets_loop(xa_trmp_impl_targets(f), ivs, ctx)

# Walks the target positions of `xa-trmp-chk-rec-targets`, expanding aliases before the record test.
def xa_trmp_chk_rec_targets_loop(tys, ivs, ctx):
    if (pairp(tys) is None):
        return True
    elif (al_truthy(xa_rec_type_p(head(tys))) or
        (((symbolp(head(tys)) and (not (head(tys) is None))) or
                (pairp(head(tys)) and al_truthy(xa_proper_list_p(head(tys))) and symbolp(head(head(tys))))) and
            al_truthy(xa_rec_type_p(xa_tr_exp_ty(head(tys), ivs, ctx))))):
        raise RuntimeError("Impl error: a structural record type cannot be an impl target; wrap it in a struct")
    else:
        return xa_trmp_chk_rec_targets_loop(tail(tys), ivs, ctx)

# Lowercase names of a parameterized impl's variables, from `(a (b Trait ...) ...)`; malformed entries are skipped
# here and reported by the impl's own validation.
def xa_trmp_rec_ivars(xs, acc):
    if (pairp(xs) is None):
        return reverse(acc)
    elif (symbolp(head(xs)) and (not (head(xs) is None))):
        return xa_trmp_rec_ivars(tail(xs), cons(string_downcase(str(head(xs))), acc))
    elif (pairp(head(xs)) and symbolp(head(head(xs))) and (not (head(head(xs)) is None))):
        return xa_trmp_rec_ivars(tail(xs), cons(string_downcase(str(head(head(xs)))), acc))
    else:
        return xa_trmp_rec_ivars(tail(xs), acc)

# Tests whether an impl form takes the Wave-T15 lowering: its trait is a Wave-T15 trait, or its body binds an
# associated type (rejected there when the trait declares none).
def xa_trmp_impl_form_p(f, ctx):
    h = xa_trmp_impl_hdr(f)
    trec = (
        xa_trmp_trec(string_downcase(str(head(h))), ctx)
        if (pairp(h) and symbolp(head(h)) and (not (head(h) is None)))
        else None
    )
    return al_or(
        (xa_trmp_mp_trec_p(trec) if al_truthy(trec) else None),
        lambda: xa_trmp_has_assoc_p((tail(tail(tail(f))) if al_truthy(xa_trmp_pimpl_form_p(f)) else tail(tail(f))))
    )

# Parses one target position of an impl into its pattern; `ivs` names the impl's own variables.
def xa_trmp_parse_pattern(ty, ivs, tdisp, tydisp, ctx):
    nm = xa_tr_tyname(ty)
    if (al_truthy(nm) and al_truthy(xa_str_in_list_p(nm, ivs))):
        return [sym("v"), nm]
    elif (al_truthy(nm) and
        (al_truthy(xa_tr_prim_type_p(nm)) or al_truthy(xa_sb_has_p(("ty:" + nm), ctx)))):
        return [sym("c"), ty]
    elif (pairp(ty) and
        al_truthy(xa_proper_list_p(ty)) and
        symbolp(head(ty)) and
        (not (head(ty) is None)) and
        pairp(tail(ty)) and
        pairp(ivs)):
        h = string_downcase(str(head(ty)))
        vs = xa_tr_lows(tail(ty), None)
        _ok = (
            True
            if (al_equal(xa_list_len(vs), xa_list_len(tail(ty))) and al_truthy(xa_trmp_all_in_p(vs, ivs)))
            else raise_err(("Impl error: target " + (tydisp + (" of trait " + (tdisp + " must apply each constructor to distinct impl variables")))))
        )
        _ca = xa_tr_chk_ctor(h, xa_list_len(vs), tdisp, tydisp, ctx)
        return cons(sym("k"), cons(h, vs))
    else:
        raise RuntimeError(("Impl error: invalid target type " + (xa_tr_ty_show(ty) + (" for trait " + (tdisp + (
    ""
    if pairp(ivs)
    else "; a structured target is implemented by (impl ((a Trait) ...) (Trait (C a ...)) ...)"
))))))

# Tests whether every name of `xs` occurs in `ys`.
def xa_trmp_all_in_p(xs, ys):
    if (xs is None):
        return True
    elif al_truthy(xa_str_in_list_p(head(xs), ys)):
        return xa_trmp_all_in_p(tail(xs), ys)
    else:
        return None

# Parses every target position of an impl into patterns.
def xa_trmp_parse_patterns(tys, ivs, tdisp, tydisp, ctx, acc):
    if (pairp(tys) is None):
        return reverse(acc)
    else:
        return xa_trmp_parse_patterns(tail(tys), ivs, tdisp, tydisp, ctx, cons(xa_trmp_parse_pattern(head(tys), ivs, tdisp, tydisp, ctx), acc))

# Impl variables a list of patterns mentions, in order and with repeats.
def xa_trmp_pattern_vars(pats, acc):
    if (pats is None):
        return reverse(acc)
    elif al_eq(head(head(pats)), sym("v")):
        return xa_trmp_pattern_vars(tail(pats), cons(nth(1, head(pats)), acc))
    elif al_eq(head(head(pats)), sym("k")):
        return xa_trmp_pattern_vars(tail(pats), xa_tr_rev_onto(reverse(tail(tail(head(pats)))), acc))
    else:
        return xa_trmp_pattern_vars(tail(pats), acc)

# Linearity: no impl variable occurs twice across the target positions.
def xa_trmp_chk_linear(vs, seen, tdisp):
    if (vs is None):
        return True
    elif al_truthy(xa_sb_has_p(head(vs), seen)):
        raise RuntimeError(("Impl error: impl variable " + (head(vs) + (" occurs twice in the target of trait " + tdisp))))
    else:
        return xa_trmp_chk_linear(tail(vs), xa_avl_put(head(vs), True, seen), tdisp)

# Every declared impl variable must occur in the target, which is what binds it at an instance.
def xa_trmp_chk_used(ivs, vs, tdisp):
    if (ivs is None):
        return True
    elif al_truthy(xa_str_in_list_p(head(ivs), vs)):
        return xa_trmp_chk_used(tail(ivs), vs, tdisp)
    else:
        raise RuntimeError(("Impl error: impl variable " + (head(ivs) + (" does not occur in the target of trait " + tdisp))))

# Anchoring: a parameterized impl needs at least one concrete or constructor position.
def xa_trmp_chk_anchor(pats, tdisp):
    if (pats is None):
        raise RuntimeError(("Impl error: impl of " + (tdisp + " must anchor at least one position")))
    elif al_eq(head(head(pats)), sym("v")):
        return xa_trmp_chk_anchor(tail(pats), tdisp)
    else:
        return True

# Mangled component of one pattern: a concrete type's component, a constructor's z-encoded head, or `zv`.
def xa_trmp_pattern_comp(p):
    if al_eq(head(p), sym("c")):
        return xa_tr_ty_comp(nth(1, p))
    elif al_eq(head(p), sym("k")):
        return xa_tr_zenc(nth(1, p))
    else:
        return "zv"

# Component of a pattern tuple: per-position components joined by `__`.
def xa_trmp_patterns_comp(pats, acc):
    if (pats is None):
        return acc
    else:
        return xa_trmp_patterns_comp(tail(pats), (
            xa_trmp_pattern_comp(head(pats))
            if (acc is None)
            else (acc + ("__" + xa_trmp_pattern_comp(head(pats))))
        ))

# Tests whether two target patterns unify: a variable unifies with anything, two concrete types iff equal, two
# constructor patterns iff their heads (and arities) agree; a concrete named type never unifies with one.
def xa_trmp_pat_overlap_p(p, q):
    if (al_eq(head(p), sym("v")) or al_eq(head(q), sym("v"))):
        return True
    elif (al_eq(head(p), sym("c")) and al_eq(head(q), sym("c"))):
        return al_equal(xa_tr_ty_key(nth(1, p)), xa_tr_ty_key(nth(1, q)))
    elif (al_eq(head(p), sym("k")) and al_eq(head(q), sym("k"))):
        return (al_equal(nth(1, p), nth(1, q)) and al_equal(xa_list_len(p), xa_list_len(q)))
    else:
        return None

# Tests whether two pattern tuples overlap position-wise (O(N)).
def xa_trmp_overlap_p(ps, qs):
    if ((ps is None) or (qs is None)):
        return True
    elif al_truthy(xa_trmp_pat_overlap_p(head(ps), head(qs))):
        return xa_trmp_overlap_p(tail(ps), tail(qs))
    else:
        return None

# Impl targets of one trait registered so far, `((patterns . tuple-display) ...)` (local and seeded).
def xa_trmp_ip_of(tlow, ctx):
    h = xa_avl_get(("ip:" + tlow), ctx)
    if (h is None):
        return None
    else:
        return tail(h)

# Local coherence: rejects an impl whose target tuple unifies with one already registered for the trait.
def xa_trmp_chk_overlap(pats, tydisp, tdisp, ips):
    if (ips is None):
        return True
    elif al_truthy(xa_trmp_overlap_p(pats, head(head(ips)))):
        raise RuntimeError(("Impl error: overlapping impls of trait " + (tdisp + (" for " + (tail(head(ips)) + (" and " + tydisp))))))
    else:
        return xa_trmp_chk_overlap(pats, tydisp, tdisp, tail(ips))

# Registers one impl target for the overlap check.
def xa_trmp_note_ip(tlow, pats, tydisp, ctx):
    return xa_avl_put(("ip:" + tlow), cons(cons(pats, tydisp), xa_trmp_ip_of(tlow, ctx)), ctx)

# Names of an impl's `((name trait ...) ...)` variable declarations.
def xa_trmp_cars(xs, acc):
    if (pairp(xs) is None):
        return reverse(acc)
    else:
        return xa_trmp_cars(tail(xs), cons(head(head(xs)), acc))

# Substitution an impl of a Wave-T15 trait instantiates the trait's signatures with: every trait parameter
# bound to its target type, plus the `" ?norm"` entry through which `xa-trmp-subst-mode` normalizes the
# projections the substitution exposes (this impl's own bindings first, then every registered impl).
def xa_trmp_impl_env(tps, targets, tlow, pats, binds, ctx):
    return xa_avl_put(" ?norm", [ctx, tlow, pats, binds], xa_trmp_zip_avl(tps, targets, None))

# Validates and lowers one impl of a Wave-T15 trait, concrete `(impl (T A B) ...)` or parameterized
# `(impl (a (b Show)) (T (pair a b) str) ...)`, returning `(lowered-defs . ctx)`.
def xa_trmp_lower_impl(f, ctx):
    pimpl = xa_trmp_pimpl_form_p(f)
    hdr = xa_trmp_impl_hdr(f)
    _sh = (
        True
        if (al_truthy(xa_proper_list_p(f)) and
            pairp(hdr) and
            al_truthy(xa_proper_list_p(hdr)) and
            symbolp(head(hdr)) and
            (not (head(hdr) is None)) and
            pairp(tail(hdr)))
        else raise_err("Impl error: expected (impl (Trait T ...) (def method ((x T) ...) -> R body) ...)")
    )
    tdisp = str(head(hdr))
    tlow = string_downcase(tdisp)
    trec = xa_trmp_trec(tlow, ctx)
    _tk = (raise_err(("Impl error: unknown trait " + tdisp)) if (trec is None) else True)
    targets = tail(hdr)
    _ar = xa_trmp_chk_arity(tdisp, xa_trmp_trec_n(trec), xa_list_len(targets))
    psplit = (xa_tref_pimpl_split(nth(1, f), tdisp, None, None, None) if al_truthy(pimpl) else None)
    ivars0 = (xa_tr_pimpl_tps(head(psplit), tdisp, None, None) if al_truthy(pimpl) else None)
    _ct = xa_tr_chk_pimpl_tps(ivars0, tdisp, ctx)
    _cs = xa_tref_chk_shorthand(ivars0, ("impl of trait " + tdisp), ctx)
    ivs = xa_trmp_cars(ivars0, None)
    tydisp = (xa_tr_ty_show(head(targets)) if (tail(targets) is None) else xa_trmp_tuple_show(targets))
    ie = xa_tref_impl_eff(f, trec, tdisp, tydisp, pimpl, nth(1, psplit), nth(2, psplit), ctx)
    ivars = xa_tref_merge_ivars(ivars0, nth(3, ie), None)
    srecs = (nth(2, trec) if (nth(0, ie) is None) else xa_tref_sigma_recs(nth(2, trec), nth(0, ie), None))
    pats = xa_trmp_parse_patterns(targets, ivs, tdisp, tydisp, ctx, None)
    pvs = xa_trmp_pattern_vars(pats, None)
    _ln = xa_trmp_chk_linear(pvs, None, tdisp)
    _us = xa_trmp_chk_used(ivs, pvs, tdisp)
    _an = (xa_trmp_chk_anchor(pats, tdisp) if al_truthy(pimpl) else True)
    _ov = xa_trmp_chk_overlap(pats, tydisp, tdisp, xa_trmp_ip_of(tlow, ctx))
    sa = xa_trmp_split_assocs((tail(tail(tail(f))) if al_truthy(pimpl) else tail(tail(f))), None, None)
    binds = xa_trat_parse_bindings(head(sa), trec, tdisp, tydisp, ivs, ctx, None)
    ds = xa_trat_expand_bare_ms(tail(sa), xa_trmp_trec_assocs(trec), None, binds)
    env = xa_trmp_impl_env(xa_trmp_trec_tps(trec), targets, tlow, pats, binds, ctx)
    tycomp = (xa_trmp_patterns_comp(pats, None) if al_truthy(pimpl) else xa_trmp_tuple_comp(targets, None))
    hps = (
        xa_tref_pimpl_hps(xa_tr_pimpl_hps(ivars0, None), nth(1, psplit), nth(2, psplit))
        if al_truthy(pimpl)
        else None
    )
    lr = xa_tr_lower_methods(
        ds,
        [tdisp, None, srecs],
        tlow,
        tdisp,
        tycomp,
        tydisp,
        env,
        hps,
        None,
        None,
        ctx
    )
    _sdf = xa_trmp_chk_seeded_defaults(xa_nth_safe(7, trec), tail(lr), tdisp, tlow, ctx)
    inh = xa_tr_inherit_methods(srecs, tail(lr), tlow, None, tdisp, tycomp, tydisp, env, hps, ctx, None)
    info = [tlow, tdisp, pats, targets, tydisp, ivars, binds, tycomp]
    return cons(
        xa_append_fast(head(lr), inh),
        xa_trmp_note_dc(inh, xa_trmp_cons_of(cons(tlow, targets), ivars, ctx), xa_tr_note_inherited(
            inh,
            xa_tr_name_mod(tlow),
            xa_tref_reg(
                tlow,
                trec,
                pimpl,
                xa_trmp_tuple_ident(targets),
                tycomp,
                ie,
                xa_trmp_reg_impl(info, trec, ctx)
            )
        ))
    )

# Registers one lowered Wave-T15 impl: its target for the overlap check, its concrete tuple (`i:`, `im:`,
# `ab:`) or parameterized record (`pp:`, and `p:` for a single-parameter trait so Wave-T11 dispatch finds it),
# and a note for the supertrait check that runs once the whole top level is lowered.
def xa_trmp_reg_impl(info, trec, ctx):
    tlow = nth(0, info)
    pats = nth(2, info)
    targets = nth(3, info)
    tydisp = nth(4, info)
    ivars = nth(5, info)
    ctx1 = xa_avl_put(" ?mpimpls", cons(info, xa_trmp_notes(ctx)), xa_trmp_note_ip(tlow, pats, tydisp, ctx))
    if (ivars is None):
        ident = xa_trmp_tuple_ident(targets)
        return xa_avl_put(
            ("ab:" + xa_tr_k2(tlow, ident)),
            nth(6, info),
            xa_tr_reg_impl_methods(
                nth(2, trec),
                tlow,
                ident,
                nth(7, info),
                xa_avl_put(("i:" + xa_tr_k2(tlow, ident)), tydisp, ctx1)
            )
        )
    else:
        return xa_trmp_reg_pimpl(info, ctx1)

# Registers a parameterized Wave-T15 impl under `pp:<trait>` as `(patterns ivars tydisp binds comp targets)`.
def xa_trmp_reg_pimpl(info, ctx):
    tlow = nth(0, info)
    pats = nth(2, info)
    rec = [pats, nth(5, info), nth(4, info), nth(6, info), nth(7, info), nth(3, info)]
    old = xa_avl_get(("pp:" + tlow), ctx)
    ctx1 = xa_avl_put(("pp:" + tlow), cons(rec, (None if (old is None) else tail(old))), ctx)
    p0 = head(pats)
    if ((tail(pats) is None) and al_eq(head(p0), sym("k")) and al_truthy(nth(7, info))):
        return xa_avl_put(
            ("p:" + xa_tr_k2(tlow, nth(1, p0))),
            [nth(5, info), tail(tail(p0)), head(nth(3, info)), nth(4, info), nth(6, info)],
            ctx1
        )
    else:
        return ctx1

# Wave-T15 impls noted for the supertrait check.
def xa_trmp_notes(ctx):
    h = xa_avl_get(" ?mpimpls", ctx)
    if (h is None):
        return None
    else:
        return tail(h)

# Records the in-scope constraints of each inherited default method (`dc:<helper>`), which Section 2.6 step 3
# resolves its still-undetermined trait calls against.
def xa_trmp_note_dc(ds, cl, ctx):
    if (ds is None):
        return ctx
    else:
        nm = xa_tr_def_name(head(ds))
        return xa_trmp_note_dc(tail(ds), cl, (ctx if (nm is None) else xa_avl_put(("dc:" + nm), cl, ctx)))

# Closed constraint set of an impl: its own trait application, the unary bounds of its variables, and the
# supertrait closure of both, as `((trait-low . args) ...)`.
def xa_trmp_cons_of(self, ivars, ctx):
    return xa_trmp_close_cons(cons(self, xa_trmp_unary_cons(ivars, None)), ctx)

# Constraints `(trait-low var)` of `((var Trait ...) ...)` bound declarations.
def xa_trmp_unary_cons(cps, acc):
    if (cps is None):
        return reverse(acc)
    else:
        return xa_trmp_unary_cons(tail(cps), xa_trmp_unary_cons_1(head(head(cps)), tail(head(cps)), acc))

# Pushes `(trait-low var)` for each trait of one variable's bound list.
def xa_trmp_unary_cons_1(v, ts, acc):
    if (ts is None):
        return acc
    else:
        return xa_trmp_unary_cons_1(v, tail(ts), cons([string_downcase(head(ts)), string_to_symbol(v)], acc))

# Supertrait closure of a constraint list through the index maps, each constraint kept once and the walk
# bounded by `xa-tr-super-cap`.
def xa_trmp_close_cons(cs, ctx):
    return xa_trmp_close_loop(cs, ctx, None, None, 0)

# Work-list walk of `xa-trmp-close-cons`.
def xa_trmp_close_loop(work, ctx, seen, acc, n):
    if ((work is None) or (n > xa_tr_super_cap())):
        return reverse(acc)
    elif al_truthy(xa_sb_has_p(xa_trmp_con_key(head(work)), seen)):
        return xa_trmp_close_loop(tail(work), ctx, seen, acc, (n + 1))
    else:
        c = head(work)
        r = xa_trmp_trec(head(c), ctx)
        more = (None if (r is None) else xa_trmp_super_insts(xa_trmp_trec_smaps(r), tail(c), None))
        return xa_trmp_close_loop(xa_append_fast(tail(work), more), ctx, xa_avl_put(xa_trmp_con_key(c), True, seen), cons(c, acc), (n + 1))

# Key of one constraint: its trait and the structural keys of its arguments.
def xa_trmp_con_key(c):
    return xa_tr_k2(head(c), format_sexp(xa_trmp_keys(tail(c), None)))

# The supertrait constraints one constraint's arguments induce through a trait's index maps.
def xa_trmp_super_insts(sm, args, acc):
    if (sm is None):
        return reverse(acc)
    else:
        return xa_trmp_super_insts(tail(sm), args, cons(cons(head(head(sm)), xa_trmp_pick(args, tail(head(sm)), None)), acc))

# Checks the supertrait obligations of every Wave-T15 impl the unit lowered, once the whole top level is lowered.
def xa_trmp_chk_supers(notes, ctx):
    if (notes is None):
        return True
    else:
        info = head(notes)
        trec = xa_trmp_trec(nth(0, info), ctx)
        _c = xa_trmp_chk_super_list(xa_trmp_trec_smaps(trec), info, ctx)
        _b = xa_trmp_chk_assoc_bounds(xa_trmp_trec_assocs(trec), info, ctx)
        return xa_trmp_chk_supers(tail(notes), ctx)

# Section 3.3 item 5: the type an impl binds each associated type to implements every bound the trait declares
# on it (a bare impl variable through the impl's own constraints), checked once every impl is registered.
def xa_trmp_chk_assoc_bounds(assocs, info, ctx):
    if (pairp(assocs) is None):
        return True
    else:
        a = head(assocs)
        b = xa_trat_bind_of_base(head(a), nth(6, info))
        bad = (None if (b is None) else xa_trmp_first_unmet(nth(2, a), b, nth(5, info), ctx))
        if (bad is None):
            return xa_trmp_chk_assoc_bounds(tail(assocs), info, ctx)
        else:
            raise RuntimeError(("Impl error: associated type " + (nth(1, a) + (" of impl of trait " + (nth(1, info) + (" for " + (nth(4, info) + (" is bound to " + (xa_tr_ty_show(b) + (", which does not implement its bound " + xa_tr_trait_disp(bad, ctx)))))))))))

# The first trait of `trs` the type `ty` is not known to implement under the impl constraints `cps`, or nil.
def xa_trmp_first_unmet(trs, ty, cps, ctx):
    if (pairp(trs) is None):
        return None
    elif al_truthy(xa_trmp_entail_ty([head(trs)], ty, cps, ctx)):
        return xa_trmp_first_unmet(tail(trs), ty, cps, ctx)
    else:
        return head(trs)

# Supertrait obligation of one Wave-T15 impl: a concrete impl needs a real impl of the required tuple (element
# constraints of a matching parameterized impl included); a parameterized impl needs an impl whose own element
# constraints its bounds entail (Section 2.4, mirroring `xa-tr-psuper-ok-p`).
def xa_trmp_super_ok_p(slow, req, info, ctx):
    if (nth(5, info) is None):
        return xa_trmp_has_impl_p(slow, req, ctx, 0)
    elif (al_truthy(xa_trmp_closed_tuple_p(req)) and
        al_truthy(xa_sb_has_p(("i:" + xa_tr_k2(slow, xa_trmp_tuple_ident(req))), ctx))):
        return True
    else:
        pm = xa_trmp_match_pimpl(req, xa_trmp_pp_of(slow, ctx))
        return (xa_trmp_entail_pcps(nth(1, head(pm)), tail(pm), nth(5, info), ctx) if al_truthy(pm) else None)

# Tests that every element constraint `(var trait ...)` of a matched parameterized impl holds for the type its
# variable is bound to, under the requiring impl's own constraints `cps`.
def xa_trmp_entail_pcps(scps, env, cps, ctx):
    if (pairp(scps) is None):
        return True
    elif al_truthy(xa_trmp_entail_ty(tail(head(scps)), tail(xa_avl_get(head(head(scps)), env)), cps, ctx)):
        return xa_trmp_entail_pcps(tail(scps), env, cps, ctx)
    else:
        return None

# Tests that a type implements every trait of `need`: an impl variable through the bounds `cps` declares for it
# (supertrait closure included), a closed type through a real impl; any other open type entails nothing.
def xa_trmp_entail_ty(need, ty, cps, ctx):
    nm = (string_downcase(str(ty)) if (symbolp(ty) and (not (ty is None))) else None)
    if (ty is None):
        return None
    elif (al_truthy(nm) and al_truthy(xa_tr_cp_assoc(nm, cps))):
        return xa_tr_entail_one(need, ty, cps, ctx)
    elif al_truthy(xa_trmp_mentions_cps_p(ty, cps)):
        return None
    else:
        return xa_tr_has_traits_p(need, ty, ctx, 0)

# Tests whether a type mentions a variable some constraint entry of `cps` declares.
def xa_trmp_mentions_cps_p(ty, cps):
    if (pairp(cps) is None):
        return None
    elif al_truthy(xa_trmp_ty_mentions_p([ty], head(head(cps)))):
        return True
    else:
        return xa_trmp_mentions_cps_p(ty, tail(cps))

# Explicit-stack test of whether a symbol named `nm` (lowercase) occurs in a list of types.
def xa_trmp_ty_mentions_p(stk, nm):
    if (stk is None):
        return None
    elif symbolp(head(stk)):
        if (al_truthy(head(stk)) and al_equal(string_downcase(str(head(stk))), nm)):
            return True
        else:
            return xa_trmp_ty_mentions_p(tail(stk), nm)
    elif pairp(head(stk)):
        return xa_trmp_ty_mentions_p(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), nm)
    else:
        return xa_trmp_ty_mentions_p(tail(stk), nm)

# Fails closed when one Wave-T15 impl's target tuple lacks an impl of one of its trait's direct supertraits.
def xa_trmp_chk_super_list(sm, info, ctx):
    if (sm is None):
        return True
    else:
        slow = head(head(sm))
        req = xa_trmp_pick(nth(3, info), tail(head(sm)), None)
        srec = xa_trmp_trec(slow, ctx)
        ok = (None if (srec is None) else (xa_trmp_super_ok_p(slow, req, info, ctx) if al_truthy(xa_trmp_mp_trec_p(srec)) else (xa_tr_has_any_impl_p(slow, head(req), ctx) if (nth(5, info) is None) else xa_tr_psuper_ok_p(slow, head(req), nth(5, info), ctx))))
        if al_truthy(ok):
            return xa_trmp_chk_super_list(tail(sm), info, ctx)
        else:
            raise RuntimeError(("Impl error: " + (("type " if (tail(req) is None) else "types ") + ((xa_tr_ty_show(head(req)) if (tail(req) is None) else xa_trmp_tuple_show(req)) + (" must implement supertrait " + (xa_tr_trait_disp(slow, ctx) + (" required by " + nth(1, info))))))))

# Parameterized impl records of a Wave-T15 trait, `((patterns ivars tydisp binds comp targets) ...)`.
def xa_trmp_pp_of(tlow, ctx):
    h = xa_avl_get(("pp:" + tlow), ctx)
    if (h is None):
        return None
    else:
        return tail(h)

# Tests whether every type of a tuple has a canonical identity (no unknown position).
def xa_trmp_closed_tuple_p(tys):
    if (tys is None):
        return True
    elif (xa_tr_ty_ident(head(tys)) is None):
        return None
    else:
        return xa_trmp_closed_tuple_p(tail(tys))

# Matches a pattern tuple against a type tuple, returning the AVL binding of the impl variables or `'fail`.
def xa_trmp_pats_match(pats, tys, env):
    if ((pats is None) and (tys is None)):
        return env
    elif ((pats is None) or (pairp(tys) is None)):
        return sym("fail")
    else:
        p = head(pats)
        ty = head(tys)
        env1 = (sym("fail") if (ty is None) else (xa_avl_put(nth(1, p), ty, env) if al_eq(head(p), sym("v")) else ((env if al_equal(xa_tr_ty_key(nth(1, p)), xa_tr_ty_key(ty)) else sym("fail")) if al_eq(head(p), sym("c")) else (xa_trmp_zip_avl(tail(tail(p)), tail(ty), env) if (pairp(ty) and
            al_truthy(xa_proper_list_p(ty)) and
            al_equal(xa_tr_ty_head(ty), nth(1, p)) and
            al_equal(xa_list_len(tail(ty)), xa_list_len(tail(tail(p))))) else sym("fail")))))
        if al_eq(env1, sym("fail")):
            return sym("fail")
        else:
            return xa_trmp_pats_match(tail(pats), tail(tys), env1)

# The unique parameterized impl of a trait whose patterns match a tuple, as `(record . env)`, or nil.
def xa_trmp_match_pimpl(tys, pps):
    if (pps is None):
        return None
    else:
        env = xa_trmp_pats_match(head(head(pps)), tys, None)
        if al_eq(env, sym("fail")):
            return xa_trmp_match_pimpl(tys, tail(pps))
        else:
            return cons(head(pps), env)

# Wildcard marker an expected type carries for a callee type variable it cannot fix (`" ?want"` hygiene).
def xa_trmp_wild():
    return sym("__xat_w")

# Expected type of the expression being rewritten, or nil.
def xa_trmp_want_get(tps):
    h = xa_avl_get(" ?want", tps)
    if (h is None):
        return None
    else:
        return tail(h)

# The mode map with `w` as the expected type (unchanged when both are nil, so want-free code pays nothing).
def xa_trmp_want_put(tps, w):
    if ((w is None) and (xa_trmp_want_get(tps) is None)):
        return tps
    else:
        return xa_avl_put(" ?want", w, tps)

# The mode map with the expected type cleared.
def xa_trmp_want_clear(tps):
    return xa_trmp_want_put(tps, None)

# Replaces every callee type variable of `tpset` still free in an expected type by the wildcard, so a caller
# variable can never be captured by a callee parameter of the same name.
def xa_trmp_want_hyg(ty, tpset):
    if (ty is None):
        return ty
    elif symbolp(ty):
        if al_truthy(xa_sb_has_p(string_downcase(str(ty)), tpset)):
            return xa_trmp_wild()
        else:
            return ty
    elif pairp(ty):
        return cons(xa_trmp_want_hyg1(head(ty), tpset), xa_trmp_want_hyg1(tail(ty), tpset))
    else:
        return ty

# Indirection keeping `xa-trmp-want-hyg` free of non-tail direct self-recursion.
def xa_trmp_want_hyg1(ty, tpset):
    return xa_trmp_want_hyg(ty, tpset)

# Tests whether an inferred or expected type is imprecise and binds nothing: unknown, `any`, the wildcard, or a
# bare container name.
def xa_trmp_wild_p(ty):
    return (
        True
        if (ty is None)
        else (
            True
            if al_eq(ty, 0)
            else (
                xa_str_in(string_downcase(str(ty)), "any", "__xat_w", "map", "vec", "list", "pvec")
                if symbolp(ty)
                else None
            )
        )
    )

# Declared parameter types of a `((x T) ...)` / `(x ...)` binder list, nil for an untyped one.
def xa_trmp_ptys(ps, acc):
    if (pairp(ps) is None):
        return reverse(acc)
    else:
        return xa_trmp_ptys(tail(ps), cons((nth(1, head(ps)) if (pairp(head(ps)) and pairp(tail(head(ps)))) else None), acc))

# Expected types of the arguments of a constructor under the expected type `w` of the whole call (Section 2.6
# table): `cons` / `list` / `vec` / `values` / `map` / `?` and struct or ADT constructors; nil when none.
def xa_trmp_want_ctor(hn0, n, w0, ctx):
    hn = xa_bi_name(hn0)
    w = xa_trmp_unopt(w0)
    wh = (string_downcase(str(head(w))) if (pairp(w) and symbolp(head(w))) else None)
    wa = (tail(w) if pairp(w) else None)
    if (w is None):
        return None
    elif al_equal(hn, "cons"):
        if al_equal(wh, "pair"):
            return [nth(0, wa), xa_nth_safe(1, wa)]
        elif al_equal(wh, "list"):
            return [head(wa), w]
        else:
            return None
    elif al_truthy(xa_str_in(hn, "list", "vec")):
        if al_truthy(xa_str_in(wh, "list", "vec", "pvec")):
            return xa_trmp_repeat(head(wa), n, None)
        elif al_equal(wh, "tuple"):
            return wa
        else:
            return None
    elif al_equal(hn, "values"):
        if al_equal(wh, "values"):
            return wa
        else:
            return None
    elif al_equal(hn, "map"):
        if al_equal(wh, "map"):
            return xa_trmp_map_wants(xa_nth_safe(1, wa), n, 0, None)
        else:
            return None
    elif al_equal(hn, "map-put"):
        if al_equal(wh, "map"):
            return [w, None, xa_nth_safe(1, wa)]
        else:
            return None
    else:
        return xa_trmp_want_fields(hn0, w, ctx)

# `n` copies of one expected type.
def xa_trmp_repeat(x, n, acc):
    if (n <= 0):
        return acc
    else:
        return xa_trmp_repeat(x, (n - 1), cons(x, acc))

# Expected types of a `(map k v ...)` literal's arguments: nothing for each key, `v` for each value.
def xa_trmp_map_wants(v, n, i, acc):
    if (i >= n):
        return reverse(acc)
    else:
        return xa_trmp_map_wants(v, n, (i + 1), cons((v if al_equal((i - (2 * al_div(i, 2))), 1) else None), acc))

# Expected types of the arguments of a struct constructor `make-T` or ADT variant: the declared field types,
# with the owner's type parameters bound from the expected type and any other left as the wildcard.
def xa_trmp_want_fields(hn, w, ctx):
    h = al_or(xa_avl_get(("mkf:" + hn), ctx), lambda: xa_avl_get(("vf:" + hn), ctx))
    if ((h is None) or (xa_trmp_want_owner_p(head(tail(h)), w) is None)):
        return None
    else:
        tvs = head(tail(tail(h)))
        env = xa_trmp_zip_avl(tvs, (tail(w) if pairp(w) else None), None)
        return xa_trmp_want_hyg_list(tail(tail(tail(h))), env, xa_str_list_to_avl(tvs, None), None)

# Tests whether an expected type names the type a constructor builds (its head or bare name), so an unrelated
# expected type (a union, another struct) never lends the constructor its arguments.
def xa_trmp_want_owner_p(owner, w):
    wh = (w if (symbolp(w) and (not (w is None))) else (head(w) if (pairp(w) and symbolp(head(w)) and (not (head(w) is None))) else None))
    return (al_equal(string_downcase(str(wh)), owner) if al_truthy(wh) else None)

# The payload type of an optional `(? T)` expected type; any other type unchanged.
def xa_trmp_unopt(w):
    if (pairp(w) and symbolp(head(w)) and al_equal(str(head(w)), "?") and pairp(tail(w))):
        return nth(1, w)
    else:
        return w

# Instantiates and sanitizes each declared field type of `xa-trmp-want-fields`.
def xa_trmp_want_hyg_list(tys, env, tpset, acc):
    if (pairp(tys) is None):
        return reverse(acc)
    else:
        return xa_trmp_want_hyg_list(tail(tys), env, tpset, cons(xa_trmp_want_hyg(xa_tr_subst_env(head(tys), env), tpset), acc))

# Records the ordered field types of a struct constructor or ADT variant (`mkf:` / `vf:`) for constructor wants.
def xa_trmp_note_fields(key, owner, tvs, fields, ctx):
    return xa_avl_put(
        key,
        cons(
            owner,
            cons(tvs, xa_trmp_field_tys(fields, tvs, al_equal(al_sub(key, 0, 3), "vf:"), ctx, None))
        ),
        ctx
    )

# Declared types of `(f T)` field entries, after alias expansion; nil for an untyped field. An ADT variant (`adt`)
# may also list positional types.
def xa_trmp_field_tys(fs, tvs, adt, ctx, acc):
    if (pairp(fs) is None):
        return reverse(acc)
    else:
        f = head(fs)
        return xa_trmp_field_tys(tail(fs), tvs, adt, ctx, cons(
            (xa_tr_exp_ty(xa_nt_strip_marker(nth(1, f)), tvs, ctx) if (pairp(f) and
                pairp(tail(f)) and
                ((adt is None) or (xa_trmp_field_ty_head_p(head(f), ctx) is None))) else (xa_tr_exp_ty(f, tvs, ctx) if (pairp(f) and pairp(tail(f))) else (xa_tr_exp_ty(f, tvs, ctx) if (al_truthy(adt) and
                symbolp(f) and
                (not (f is None)) and
                (al_truthy(xa_prim_type_name_p(string_downcase(str(f)))) or
                    al_truthy(xa_str_in_list_p(string_downcase(str(f)), tvs)) or
                    al_truthy(xa_sb_has_p(("ty:" + string_downcase(str(f))), ctx)))) else None))),
            acc
        ))

# Tests whether the head of a field entry names a type constructor, so `(list i64)` is a positional ADT field type
# rather than a field named `list`.
def xa_trmp_field_ty_head_p(h, ctx):
    return (
        (
            al_or(
                xa_builtin_type_ctor_p(string_downcase(str(h))),
                lambda: xa_sb_has_p(("ty:" + string_downcase(str(h))), ctx)
            )
            if (not (h is None))
            else None
        )
        if symbolp(h)
        else None
    )

# Rewrites call arguments left to right, giving argument `i` the expected type of declared type `i` instantiated
# with the bindings the earlier arguments gave the callee's type variables `tpset` (best effort, never failing);
# returns `(arguments types state)` like `xa-tr-rw-args`.
def xa_trmp_rw_args_w(xs, dts, tpset, ienv, env, tps, ctx, st, acc, tacc):
    if (pairp(xs) is None):
        return [reverse(acc), reverse(tacc), st]
    else:
        dt = (head(dts) if pairp(dts) else None)
        w = (None if (dt is None) else xa_tr_subst_env(xa_trmp_want_hyg_unbound(dt, tpset, ienv), ienv))
        r = xa_tr_rw_expr(head(xs), env, xa_trmp_want_put(tps, w), ctx, st)
        ienv1 = (ienv if ((dt is None) or (tpset is None)) else xa_tr_unify(dt, nth(1, r), tpset, ienv))
        return xa_trmp_rw_args_w(tail(xs), (tail(dts) if pairp(dts) else None), tpset, ienv1, env, tps, ctx, nth(2, r), cons(nth(0, r), acc), cons(nth(1, r), tacc))

# Replaces each callee type variable of `tpset` that `ienv` does not bind yet by the wildcard, before the
# bound ones are substituted, so a caller variable sharing a callee parameter's name is never wildcarded.
def xa_trmp_want_hyg_unbound(ty, tpset, ienv):
    if (ty is None):
        return ty
    elif symbolp(ty):
        nm = string_downcase(str(ty))
        if (al_truthy(xa_sb_has_p(nm, tpset)) and (xa_avl_get(nm, ienv) is None)):
            return xa_trmp_wild()
        else:
            return ty
    elif pairp(ty):
        return cons(
            xa_trmp_want_hyg_unbound1(head(ty), tpset, ienv),
            xa_trmp_want_hyg_unbound1(tail(ty), tpset, ienv)
        )
    else:
        return ty

# Indirection keeping `xa-trmp-want-hyg-unbound` free of non-tail direct self-recursion.
def xa_trmp_want_hyg_unbound1(ty, tpset, ienv):
    return xa_trmp_want_hyg_unbound(ty, tpset, ienv)

# Rewrites the arguments of one call with the expected types its callee gives them: an ordinary or plain generic
# function's declared parameters, a trait method's parameters over the trait's type parameters, a constrained
# generic's parameters, or a constructor's components under the call's own expected type.
def xa_trmp_rw_call_args(hn, xs, env, tps, ctx, st):
    tc = xa_trmp_want_clear(tps)
    w = xa_trmp_want_get(tps)
    fh = (None if al_truthy(xa_tr_env_has_p(hn, env)) else xa_avl_get(("f:" + hn), ctx))
    mh = (
        None
        if (al_truthy(fh) or al_truthy(xa_tr_env_has_p(hn, env)))
        else xa_avl_get(("m:" + hn), ctx)
    )
    gh = (
        None
        if (al_truthy(fh) or al_truthy(mh) or al_truthy(xa_tr_env_has_p(hn, env)))
        else xa_avl_get(("g:" + hn), ctx)
    )
    if al_truthy(xa_tr_env_has_p(hn, env)):
        return xa_tr_rw_args(xs, env, tc, ctx, st, None, None)
    elif (al_truthy(xa_sb_has_p(("mkf:" + hn), ctx)) or al_truthy(xa_sb_has_p(("vf:" + hn), ctx))):
        return xa_trmp_rw_args_w(xs, xa_trmp_want_fields(hn, xa_trmp_unopt(w), ctx), None, None, env, tc, ctx, st, None, None)
    elif al_truthy(fh):
        return xa_trmp_rw_args_w(xs, xa_trmp_ptys(nth(0, tail(fh)), None), nth(2, tail(fh)), None, env, tc, ctx, st, None, None)
    elif al_truthy(mh):
        trec = xa_trmp_trec(tail(mh), ctx)
        mrec = xa_tr_find_method(nth(2, trec), hn)
        return xa_trmp_rw_args_w(xs, xa_trmp_pair_tys(nth(2, mrec), None), xa_str_list_to_avl(xa_trmp_trec_tps(trec), None), None, env, tc, ctx, st, None, None)
    elif al_truthy(gh):
        return xa_trmp_rw_args_w(xs, xa_trmp_ptys(nth(2, tail(gh)), None), nth(9, tail(gh)), None, env, tc, ctx, st, None, None)
    else:
        return xa_trmp_rw_args_w(xs, xa_trmp_want_ctor(hn, xa_list_len(xs), w, ctx), None, None, env, tc, ctx, st, None, None)

# Declared types of a trait method's `(name . type)` parameter pairs.
def xa_trmp_pair_tys(ps, acc):
    if (pairp(ps) is None):
        return reverse(acc)
    else:
        return xa_trmp_pair_tys(tail(ps), cons(tail(head(ps)), acc))

# Matches a declared type over the parameter set `tpset` against an inferred type. Unlike `xa-tr-unify` it fails
# (returning `'fail`) on a constructor mismatch, an arity mismatch or a second binding of one parameter to a
# different type key; imprecise inferred types are wildcards, and projections are skipped (matched last by the
# caller once their arguments are bound). Returns the extended AVL environment.
def xa_trmp_match(pat, ty, tpset, env, ctx):
    return xa_trmp_match_loop([cons(pat, ty)], tpset, env, ctx)

# Explicit-stack loop of `xa-trmp-match` over `(pattern . type)` pairs.
def xa_trmp_match_loop(stk, tpset, env, ctx):
    if (stk is None):
        return env
    else:
        pat = head(head(stk))
        ty = tail(head(stk))
        rem = tail(stk)
        if ((pat is None) or al_truthy(xa_trmp_wild_p(ty))):
            return xa_trmp_match_loop(rem, tpset, env, ctx)
        elif (numberp(pat) and al_equal(pat, ty)):
            return xa_trmp_match_loop(rem, tpset, env, ctx)
        elif (pairp(pat) and al_truthy(xa_trat_proj_p(pat, ctx))):
            return xa_trmp_match_loop(rem, tpset, env, ctx)
        elif al_truthy(xa_tref_effarg_p(pat)):
            return xa_trmp_match_loop(rem, tpset, env, ctx)
        elif symbolp(pat):
            return xa_trmp_match_sym(pat, ty, rem, tpset, env, ctx)
        elif al_truthy(xa_tr_struct_ref_p(pat)):
            return xa_trmp_match_loop(cons(cons(nth(1, pat), ty), rem), tpset, env, ctx)
        elif (al_truthy(xa_rec_type_p(pat)) and al_truthy(xa_rec_type_p(ty))):
            prs = xa_trmp_rec_pairs(pat, ty, True)
            if al_eq(prs, sym("fail")):
                return sym("fail")
            else:
                return xa_trmp_match_loop(xa_tr_rev_onto(prs, rem), tpset, env, ctx)
        elif (pairp(pat) and
            pairp(ty) and
            al_truthy(xa_proper_list_p(pat)) and
            al_truthy(xa_proper_list_p(ty)) and
            al_equal(xa_tr_ty_head(pat), xa_tr_ty_head(ty)) and
            al_equal(xa_list_len(pat), xa_list_len(ty))):
            return xa_trmp_match_loop(xa_trmp_zip_pairs(tail(pat), tail(ty), rem), tpset, env, ctx)
        else:
            return sym("fail")

# One symbol position of the checked matcher: binds or checks a parameter, or compares a concrete name.
def xa_trmp_match_sym(pat, ty, rem, tpset, env, ctx):
    s = string_downcase(str(pat))
    h = (xa_avl_get(s, env) if al_truthy(xa_sb_has_p(s, tpset)) else None)
    if (al_truthy(xa_sb_has_p(s, tpset)) and (h is None)):
        return xa_trmp_match_loop(rem, tpset, xa_avl_put(s, ty, env), ctx)
    elif al_truthy(xa_sb_has_p(s, tpset)):
        if (al_truthy(xa_trmp_wild_p(tail(h))) or al_equal(xa_tr_ty_key(tail(h)), xa_tr_ty_key(ty))):
            return xa_trmp_match_loop(rem, tpset, (xa_avl_put(s, ty, env) if al_truthy(xa_trmp_wild_p(tail(h))) else env), ctx)
        else:
            return sym("fail")
    elif al_equal(s, xa_tr_ty_key(ty)):
        return xa_trmp_match_loop(rem, tpset, env, ctx)
    elif al_equal(s, "any"):
        return xa_trmp_match_loop(rem, tpset, env, ctx)
    else:
        return sym("fail")

# Pushes the position-wise `(pattern . type)` pairs of two argument lists onto the stack.
def xa_trmp_zip_pairs(ps, ts, rem):
    if ((pairp(ps) is None) or (pairp(ts) is None)):
        return rem
    else:
        return xa_trmp_zip_pairs(tail(ps), tail(ts), cons(cons(head(ps), head(ts)), rem))

# Structural records are order-insensitive: the `(pattern-field-type . field-type)` pairs of two record types
# aligned by key label. With `strict` (the checked matcher) it is `'fail` on a different head, a required pattern
# field the type lacks, or a closed pattern the type has extra fields for; otherwise only shared labels pair.
def xa_trmp_rec_pairs(pat, ty, strict):
    pp = xa_rec_parse(pat)
    tfs = xa_rec_p_fields(xa_rec_parse(ty))
    r = xa_trmp_rec_pairs_loop(xa_rec_p_fields(pp), tfs, strict, 0, None)
    if (strict is None):
        return tail(r)
    elif (al_eq(head(r), sym("fail")) or (al_equal(xa_rec_head_name(pat), xa_rec_head_name(ty)) is None)):
        return sym("fail")
    elif ((xa_rec_p_open(pp) is None) and (head(r) < xa_list_len(tfs))):
        return sym("fail")
    else:
        return tail(r)

# Walk of `xa-trmp-rec-pairs` over the pattern's fields, returning `(matched-count . pairs)` or `('fail . nil)`.
def xa_trmp_rec_pairs_loop(pfs, tfs, strict, n, acc):
    if (pfs is None):
        return cons(n, reverse(acc))
    else:
        f = xa_rec_field_of(tfs, head(head(pfs)))
        if (not (f is None)):
            return xa_trmp_rec_pairs_loop(tail(pfs), tfs, strict, (n + 1), cons(cons(nth(2, head(pfs)), nth(2, f)), acc))
        elif (al_truthy(strict) and al_truthy(nth(1, head(pfs)))):
            return cons(sym("fail"), None)
        else:
            return xa_trmp_rec_pairs_loop(tail(pfs), tfs, strict, n, acc)

# Matches every argument of a call against its declared parameter type, failing at the first contradiction with
# the Section 2.9 argument diagnostic; projection-typed parameters are checked afterwards.
def xa_trmp_match_args(ps, tys, tpset, env, mdisp, i, ctx):
    if ((pairp(ps) is None) or (pairp(tys) is None)):
        return env
    else:
        env1 = xa_trmp_match(tail(head(ps)), head(tys), tpset, env, ctx)
        if al_eq(env1, sym("fail")):
            raise RuntimeError(("Type error: argument " + (str((i + 1)) + (" of trait method " + (mdisp + (" expects " + (xa_tr_ty_show(xa_tr_subst_env(tail(head(ps)), env)) + (" but got " + xa_tr_ty_show(head(tys))))))))))
        else:
            return xa_trmp_match_args(tail(ps), tail(tys), tpset, env1, mdisp, (i + 1), ctx)

# Step 2: binds still-unbound parameters from the expected type against the declared return type; a mismatch
# binds nothing (the typechecker reports it).
def xa_trmp_match_want(ret, want, tpset, env, ctx):
    if ((want is None) or (ret is None)):
        return env
    else:
        w = (
            nth(1, want)
            if (al_truthy(xa_trmp_opt_ty_p(want)) and (xa_trmp_opt_ty_p(ret) is None))
            else want
        )
        env1 = xa_trmp_match(ret, w, tpset, env, ctx)
        if al_eq(env1, sym("fail")):
            return env
        else:
            return env1

# Tests whether a type is a `(? T)` nullable type: its value position expects `T` (Section 2.6 table).
def xa_trmp_opt_ty_p(ty):
    return (pairp(ty) and (symbolp(head(ty)) and (al_equal(str(head(ty)), "?") and pairp(tail(ty)))))

# Names of the parameters of `tps` that `env` leaves unbound or bound only to a wildcard, in order.
def xa_trmp_unbound(tps, env, acc):
    if (tps is None):
        return reverse(acc)
    elif al_truthy((lambda h: (True if (h is None) else xa_trmp_wild_p(tail(h))))(xa_avl_get(head(tps), env))):
        return xa_trmp_unbound(tail(tps), env, cons(head(tps), acc))
    else:
        return xa_trmp_unbound(tail(tps), env, acc)

# Step 3: the unique in-scope constraint (`" ?cons"`) of trait `tlow` whose already-known positions match the
# call binds the remaining parameters; zero or several matches leave them unbound.
def xa_trmp_scope_resolve(tlow, ttps, env, tps):
    h = xa_avl_get(" ?cons", tps)
    if ((h is None) or (xa_trmp_unbound(ttps, env, None) is None)):
        return env
    else:
        hits = xa_trmp_scope_hits(tlow, ttps, env, tail(h), None)
        if (pairp(hits) and (tail(hits) is None)):
            return xa_trmp_zip_avl(ttps, tail(head(hits)), env)
        else:
            return env

# Constraints of trait `tlow` whose arguments agree with every bound parameter (distinct by key).
def xa_trmp_scope_hits(tlow, ttps, env, cs, acc):
    if (cs is None):
        return acc
    elif (al_equal(head(head(cs)), tlow) and
        al_truthy(xa_trmp_agree_p(ttps, tail(head(cs)), env)) and
        (xa_trmp_con_in_p(head(cs), acc) is None)):
        return xa_trmp_scope_hits(tlow, ttps, env, tail(cs), cons(head(cs), acc))
    else:
        return xa_trmp_scope_hits(tlow, ttps, env, tail(cs), acc)

# Tests whether a constraint (by key) is in a list.
def xa_trmp_con_in_p(c, cs):
    if (cs is None):
        return None
    elif al_equal(xa_trmp_con_key(c), xa_trmp_con_key(head(cs))):
        return True
    else:
        return xa_trmp_con_in_p(c, tail(cs))

# Tests whether every parameter `env` binds agrees with the constraint argument in its position.
def xa_trmp_agree_p(ttps, args, env):
    if (ttps is None):
        return True
    elif (pairp(args) is None):
        return None
    elif al_truthy((
        lambda h:
            (
                True
                if (h is None)
                else al_or(
                    xa_trmp_wild_p(tail(h)),
                    lambda: al_equal(xa_tr_ty_key(tail(h)), xa_tr_ty_key(head(args)))
                )
            )
    )(xa_avl_get(head(ttps), env))):
        return xa_trmp_agree_p(tail(ttps), tail(args), env)
    else:
        return None

# Step 4: the bound tuple of the trait's parameters, or the determinacy diagnostic for the first unbound one.
def xa_trmp_tuple_of(ttps, env, tdisp, mdisp):
    ub = xa_trmp_unbound(ttps, env, None)
    if pairp(ub):
        raise RuntimeError(("Type error: cannot determine type parameter " + (head(ub) + (" of trait " + (tdisp + (" at call to " + (mdisp + "; annotate the expected result type")))))))
    else:
        return xa_trmp_env_vals(ttps, env, None)

# Values `env` binds for each name, in order.
def xa_trmp_env_vals(ns, env, acc):
    if (ns is None):
        return reverse(acc)
    else:
        return xa_trmp_env_vals(tail(ns), env, cons(tail(xa_avl_get(head(ns), env)), acc))

# Name of the definition being rewritten (diagnostics), from the mode map.
def xa_trmp_cur_fn(tps):
    h = xa_avl_get(" ?fn", tps)
    if (h is None):
        return "this definition"
    else:
        return tail(h)

# Tests whether a type tuple mentions a type variable of the definition being rewritten.
def xa_trmp_tuple_open_p(tys, tps):
    if (tys is None):
        return None
    elif al_truthy(xa_tr_ty_open_p(head(tys), tps)):
        return True
    else:
        return xa_trmp_tuple_open_p(tail(tys), tps)

# Display of a constraint `(Trait T ...)`.
def xa_trmp_con_show(tdisp, tys):
    return format_sexp(cons(string_to_symbol(tdisp), tys))

# Entailment of an open constraint inside a template: an in-scope constraint with the same key, or a
# parameterized impl whose patterns match it and whose element constraints are themselves entailed.
def xa_trmp_chk_entailed(tlow, tdisp, tys, tps, ctx):
    if al_truthy(xa_trmp_entailed_p(tlow, tys, tps, ctx, 0)):
        return True
    else:
        raise RuntimeError(("Type error: constraint " + (xa_trmp_con_show(tdisp, tys) + (" is not entailed in " + xa_trmp_cur_fn(tps)))))

# Tests whether a constraint `(tlow tys ...)` holds inside a template: in scope, closed and implemented, or
# matched by a parameterized impl of a Wave-T15 trait whose element constraints hold in turn (bounded depth).
def xa_trmp_entailed_p(tlow, tys, tps, ctx, d):
    h = xa_avl_get(" ?cons", tps)
    trec = xa_trmp_trec(tlow, ctx)
    if (d > xa_tr_depth_cap()):
        return None
    elif (al_truthy(h) and al_truthy(xa_trmp_con_in_p(cons(tlow, tys), tail(h)))):
        return True
    elif (xa_trmp_tuple_open_p(tys, tps) is None):
        return xa_trmp_has_impl_p(tlow, tys, ctx, 0)
    elif ((trec is None) or (xa_trmp_mp_trec_p(trec) is None)):
        return xa_trmp_entail_unary(tlow, head(tys), tps, ctx, (d + 1))
    else:
        pm = xa_trmp_match_pimpl(tys, xa_trmp_pp_of(tlow, ctx))
        return (xa_trmp_entail_tcps(nth(1, head(pm)), tail(pm), tps, ctx, (d + 1)) if al_truthy(pm) else None)

# Each element constraint `(var trait ...)` of a matched parameterized impl, entailed at its bound type.
def xa_trmp_entail_tcps(cps, env, tps, ctx, d):
    if (pairp(cps) is None):
        return True
    elif al_truthy(xa_trmp_entail_traits(tail(head(cps)), tail(xa_avl_get(head(head(cps)), env)), tps, ctx, d)):
        return xa_trmp_entail_tcps(tail(cps), env, tps, ctx, d)
    else:
        return None

# Each trait of a list entailed for one type inside a template.
def xa_trmp_entail_traits(trs, ty, tps, ctx, d):
    if (pairp(trs) is None):
        return True
    elif al_truthy(xa_trmp_entailed_p1(string_downcase(head(trs)), [ty], tps, ctx, d)):
        return xa_trmp_entail_traits(tail(trs), ty, tps, ctx, d)
    else:
        return None

# Indirection keeping `xa-trmp-entailed-p` free of non-tail direct self-recursion.
def xa_trmp_entailed_p1(tlow, tys, tps, ctx, d):
    return xa_trmp_entailed_p(tlow, tys, tps, ctx, d)

# Entailment of an open single-parameter (Wave-T11) constraint the scope does not list: the parameterized impl of
# the type's constructor (`p:`), or a matching Wave-T15 parameterized impl, exists AND each of its element
# constraints is entailed in turn at the type arguments it binds.
def xa_trmp_entail_unary(tlow, ty, tps, ctx, d):
    head_2 = (xa_tr_ty_head(ty) if (pairp(ty) and al_truthy(xa_proper_list_p(ty))) else None)
    pr = (None if (head_2 is None) else xa_avl_get(("p:" + xa_tr_k2(tlow, head_2)), ctx))
    pm = (xa_trmp_match_pimpl([ty], xa_trmp_pp_of(tlow, ctx)) if (pr is None) else None)
    if (not (pr is None)):
        return (
            xa_trmp_entail_tcps(nth(0, tail(pr)), xa_trmp_zip_avl(nth(1, tail(pr)), tail(ty), None), tps, ctx, d)
            if al_equal(xa_list_len(nth(1, tail(pr))), xa_list_len(tail(ty)))
            else None
        )
    elif (not (pm is None)):
        return xa_trmp_entail_tcps(nth(1, head(pm)), tail(pm), tps, ctx, d)
    else:
        return None

# Checks the projection-typed parameters of a resolved call once every trait parameter is bound.
def xa_trmp_chk_proj_args(ps, tys, env, tps, ctx, mdisp, i):
    if ((pairp(ps) is None) or (pairp(tys) is None)):
        return True
    else:
        dt = tail(head(ps))
        want = (
            xa_trat_fix_ty(xa_tr_subst_env(dt, env), tps, ctx)
            if al_truthy(xa_trat_has_proj_p(dt, ctx))
            else None
        )
        got = head(tys)
        if (al_truthy(want) and
            (xa_trat_has_proj_p(want, ctx) is None) and
            (xa_trmp_wild_p(got) is None) and
            (al_equal(xa_tr_ty_key(want), xa_tr_ty_key(got)) is None)):
            raise RuntimeError(("Type error: argument " + (str((i + 1)) + (" of trait method " + (mdisp + (" expects " + (xa_tr_ty_show(want) + (" but got " + xa_tr_ty_show(got)))))))))
        else:
            return xa_trmp_chk_proj_args(tail(ps), tail(tys), env, tps, ctx, mdisp, (i + 1))

# Instantiates every declared parameter type of a method at the trait parameter binding `env`, projections fixed.
def xa_trmp_inst_ptys(ps, env, tps, ctx, acc):
    if (pairp(ps) is None):
        return reverse(acc)
    else:
        return xa_trmp_inst_ptys(tail(ps), env, tps, ctx, cons(xa_trat_fix_ty(xa_tr_subst_env(tail(head(ps)), env), tps, ctx), acc))

# Resolves one call of a Wave-T15 trait method: checked matching of the arguments, the expected type, in-scope
# constraints, then a concrete impl, the unique matching parameterized impl, or (inside a template, on an open
# tuple) a typed stub. Returns `(form type state)` like `xa-tr-rw-method`.
def xa_trmp_rw_method(hn, args, tys, tps, ctx, st):
    tlow = tail(xa_avl_get(("m:" + hn), ctx))
    trec = xa_trmp_trec(tlow, ctx)
    tdisp = nth(0, trec)
    ttps = xa_trmp_trec_tps(trec)
    mrec = xa_tr_find_method(nth(2, trec), hn)
    ps = nth(2, mrec)
    mdisp = nth(1, mrec)
    _ar = (
        True
        if al_equal(xa_list_len(args), xa_list_len(ps))
        else raise_err(("Type error: trait method " + (mdisp + (" expects " + (str(xa_list_len(ps)) + " arguments")))))
    )
    tpset = xa_str_list_to_avl(ttps, None)
    env0 = xa_trmp_match_args(ps, tys, tpset, None, mdisp, 0, ctx)
    env1 = xa_trmp_match_want(nth(3, mrec), xa_trmp_want_get(tps), tpset, env0, ctx)
    env2 = xa_trmp_scope_resolve(tlow, ttps, env1, tps)
    tuple_2 = xa_trmp_tuple_of(ttps, env2, tdisp, mdisp)
    _pj = xa_trmp_chk_proj_args(ps, tys, env2, tps, ctx, mdisp, 0)
    rty = xa_trat_fix_ty(xa_tr_subst_env(nth(3, mrec), env2), tps, ctx)
    if (xa_trmp_tuple_open_p(tuple_2, tps) is None):
        return xa_trmp_rw_conc(hn, args, tlow, tdisp, trec, tuple_2, rty, ctx, st)
    elif al_truthy(xa_tr_abs_p(tps)):
        _e = xa_trmp_chk_entailed(tlow, tdisp, tuple_2, tps, ctx)
        return xa_tref_stub(
            tlow,
            trec,
            mrec,
            xa_trmp_inst_ptys(ps, env2, tps, ctx, None),
            rty,
            args,
            tuple_2,
            tps,
            ctx,
            st
        )
    else:
        return xa_trmp_rw_open_live(hn, args, tlow, tdisp, trec, tuple_2, rty, tps, ctx, st, mdisp)

# An open tuple in live code (an unconstrained generic, a row-polymorphic function, or a specialization that keeps
# a free parameter) is compiled once for every instantiation, so it must never become a runtime stub: it resolves
# to the unique parameterized impl that covers every instantiation (instantiated with each impl variable bound to
# an open type erased to `any`), or is rejected at compile time.
def xa_trmp_rw_open_live(hn, args, tlow, tdisp, trec, tuple_2, rty, tps, ctx, st, mdisp):
    pm = xa_trmp_match_pimpl(tuple_2, xa_trmp_pp_of(tlow, ctx))
    env = (
        sym("fail")
        if (pm is None)
        else xa_trmp_erase_env(head(head(pm)), nth(1, head(pm)), tuple_2, tail(pm), tps)
    )
    if al_eq(env, sym("fail")):
        raise RuntimeError(("Type error: trait method " + (mdisp + (" cannot be resolved at open type " + (xa_trmp_con_show(tdisp, tuple_2) + (" in " + (xa_trmp_cur_fn(tps) + "; no impl covers every instantiation, so add a :where constraint")))))))
    else:
        return xa_trmp_rw_conc(hn, args, tlow, tdisp, trec, xa_trmp_pats_inst(head(head(pm)), env, None), rty, ctx, st)

# Checks that a parameterized impl matched against an open tuple holds for every instantiation of the open
# variables (no concrete position meets an open type, no constrained impl variable is bound to one) and returns
# its binding with every open-bound impl variable erased to `any`; `'fail` otherwise.
def xa_trmp_erase_env(pats, ivars, tys, env, tps):
    if al_truthy(xa_trmp_open_c_p(pats, tys, tps)):
        return sym("fail")
    else:
        return xa_trmp_erase_loop(ivars, env, tps)

# Tests whether some concrete pattern position of a match meets an open type.
def xa_trmp_open_c_p(pats, tys, tps):
    if ((pats is None) or (pairp(tys) is None)):
        return None
    elif (al_eq(head(head(pats)), sym("c")) and al_truthy(xa_tr_ty_open_p(head(tys), tps))):
        return True
    else:
        return xa_trmp_open_c_p(tail(pats), tail(tys), tps)

# Erases each impl variable bound to an open type to `any`, failing when that variable carries element constraints.
def xa_trmp_erase_loop(ivars, env, tps):
    if (ivars is None):
        return env
    else:
        nm = head(head(ivars))
        h = xa_avl_get(nm, env)
        if ((h is None) or (xa_tr_ty_open_p(tail(h), tps) is None)):
            return xa_trmp_erase_loop(tail(ivars), env, tps)
        elif pairp(tail(head(ivars))):
            return sym("fail")
        else:
            return xa_trmp_erase_loop(tail(ivars), xa_avl_put(nm, sym("any"), env), tps)

# Concrete tuple a pattern tuple denotes at an impl-variable binding (constructor heads as lowercase symbols).
def xa_trmp_pats_inst(pats, env, acc):
    if (pats is None):
        return reverse(acc)
    else:
        p = head(pats)
        return xa_trmp_pats_inst(tail(pats), env, cons(
            (tail(xa_avl_get(nth(1, p), env)) if al_eq(head(p), sym("v")) else (nth(1, p) if al_eq(head(p), sym("c")) else cons(string_to_symbol(nth(1, p)), xa_trmp_env_vals(tail(tail(p)), env, None)))),
            acc
        ))

# Typed stub of a trait call on an open tuple inside a template's abstract check copy (`xa-tr-stub-call` with
# the parameter types already instantiated).
def xa_trmp_stub_call(mrec, ptys, rty, args):
    fty = [sym("fn"), ptys, rty, xa_tr_stub_caps(nth(4, mrec))]
    lam = [
        sym("lambda"),
        xa_tr_stub_params(ptys, 0, None),
        sym("->"),
        rty,
        [sym("error"), ("unreachable trait method stub " + nth(1, mrec))]
    ]
    tmps = xa_tr_stub_tmps(args, 0, None)
    return [
        sym("let"),
        tmps,
        [
            sym("let"),
            [[sym("__xat_stub"), [sym("__xa_uniq"), None, lam, [sym("quote"), fty]]]],
            cons(sym("funcall"), cons(sym("__xat_stub"), xa_tr_binder_syms(tmps, None)))
        ]
    ]

# Concrete resolution of a fully bound tuple: the concrete impl helper, else an instance of the unique matching
# parameterized impl (element constraints and supertrait obligations checked per instance).
def xa_trmp_rw_conc(hn, args, tlow, tdisp, trec, tuple_2, rty, ctx, st):
    ident = xa_trmp_tuple_ident(tuple_2)
    im = (None if (ident is None) else xa_avl_get(("im:" + xa_tr_k3(tlow, ident, hn)), ctx))
    pm = (None if al_truthy(im) else xa_trmp_match_pimpl(tuple_2, xa_trmp_pp_of(tlow, ctx)))
    if (not (im is None)):
        return [cons(string_to_symbol(tail(im)), args), rty, st]
    elif (pm is None):
        return xa_trmp_no_impl(tdisp, tuple_2, ctx)
    else:
        rec = head(pm)
        _sd = xa_trmp_chk_not_seeded(rec, tdisp, tlow, ctx)
        ivars = nth(1, rec)
        itys = xa_tr_env_tys(ivars, tail(pm), None)
        _el = xa_tr_chk_impls(ivars, itys, ctx)
        _sp = xa_trmp_chk_conc_supers(xa_trmp_trec_smaps(trec), tuple_2, tdisp, ctx)
        comp = xa_trmp_tuple_comp(tuple_2, None)
        _c = (
            raise_err(("Type error: types " + (xa_trmp_tuple_show(tuple_2) + (" cannot instantiate trait " + tdisp))))
            if (comp is None)
            else True
        )
        tmpl = xa_tr_bimpl_name(tlow, nth(4, rec), hn)
        own = xa_avl_get(("io:" + tmpl), ctx)
        spec = xa_tr_impl_name_c(tlow, comp, hn)
        st1 = xa_tr_enqueue(tmpl, spec, [ident], itys, tail(pm), (None if (own is None) else tail(own)), st)
        return [cons(string_to_symbol(spec), args), rty, st1]

# Section 2.9 missing-impl diagnostic.
def xa_trmp_no_impl(tdisp, tuple_2, ctx):
    if (tail(tuple_2) is None):
        raise RuntimeError(("Type error: type " + (xa_tr_ty_disp_of(head(tuple_2), ctx) + (" does not implement trait " + tdisp))))
    else:
        raise RuntimeError(("Type error: types " + (xa_trmp_tuple_show(tuple_2) + (" do not implement trait " + tdisp))))

# Tests whether a concrete tuple implements a trait: a concrete impl, or the unique matching parameterized impl
# whose element constraints hold in turn (the Wave-T11 test for a trait that is not a Wave-T15 trait).
def xa_trmp_has_impl_p(tlow, tys, ctx, d):
    trec = xa_trmp_trec(tlow, ctx)
    if (trec is None):
        return None
    elif (xa_trmp_mp_trec_p(trec) is None):
        return (xa_tr_has_impl_p(tlow, head(tys), ctx, d) if (tail(tys) is None) else None)
    elif (d > xa_tr_depth_cap()):
        return None
    elif al_truthy(xa_sb_has_p(("i:" + xa_tr_k2(tlow, xa_trmp_tuple_ident(tys))), ctx)):
        return True
    else:
        pm = xa_trmp_match_pimpl(tys, xa_trmp_pp_of(tlow, ctx))
        return (
            xa_tr_has_cps_p(nth(1, head(pm)), xa_tr_env_tys(nth(1, head(pm)), tail(pm), None), ctx, (d + 1))
            if al_truthy(pm)
            else None
        )

# Re-checks the supertrait obligations of a trait at the concrete tuple one parameterized impl is instantiated at.
def xa_trmp_chk_conc_supers(sm, tuple_2, tdisp, ctx):
    if (sm is None):
        return True
    else:
        req = xa_trmp_pick(tuple_2, tail(head(sm)), None)
        if al_truthy(xa_trmp_has_impl_p(head(head(sm)), req, ctx, 0)):
            return xa_trmp_chk_conc_supers(tail(sm), tuple_2, tdisp, ctx)
        else:
            raise RuntimeError(("Type error: " + (("type " if (tail(req) is None) else "types ") + ((xa_tr_ty_show(head(req)) if (tail(req) is None) else xa_trmp_tuple_show(req)) + (" must implement supertrait " + (xa_tr_trait_disp(head(head(sm)), ctx) + (" required by " + tdisp)))))))

# The constraint tail of a generic header after `:where`, or nil.
def xa_trmp_split_where(ps):
    if (pairp(ps) is None):
        return None
    elif (symbolp(head(ps)) and
        (not (head(ps) is None)) and
        al_equal(string_downcase(str(head(ps))), ":where")):
        return tail(ps)
    else:
        return xa_trmp_split_where(tail(ps))

# Tests whether a constraint is an equality constraint `(= (Assoc T ...) T)`.
def xa_trmp_eq_con_p(c):
    return (
        pairp(c) and
        (symbolp(head(c)) and (al_bool((not (head(c) is None))) and al_equal(str(head(c)), "=")))
    )

# Parses the `:where` constraints of a header against the generic's type parameters `alltp`: returns
# `(unary multi eqs)` where `unary` lists `(var trait-disp)` for a single-parameter constraint on a bare header
# variable (the shorthand's meaning), `multi` every other trait constraint as `(trait-low . args)` and `eqs` the
# equality constraints as `(projection . type)`.
def xa_trmp_where_cons(cs, fname, alltp, ctx, un, mu, eqs):
    if (pairp(cs) is None):
        return [reverse(un), reverse(mu), reverse(eqs)]
    else:
        c = head(cs)
        if al_truthy(xa_trmp_eq_con_p(c)):
            if (al_truthy(xa_proper_list_p(c)) and
                al_equal(xa_list_len(c), 3) and
                al_truthy(xa_trat_proj_p(nth(1, c), ctx))):
                return xa_trmp_where_cons(tail(cs), fname, alltp, ctx, un, mu, cons(cons(nth(1, c), nth(2, c)), eqs))
            else:
                raise RuntimeError(("Type error: malformed equality constraint " + (format_sexp(c) + (" in " + fname))))
        elif ((
            (
                (symbolp(head(c)) and (al_bool((not (head(c) is None))) and pairp(tail(c))))
                if al_truthy(xa_proper_list_p(c))
                else None
            )
            if pairp(c)
            else None
        ) is None):
            raise RuntimeError(("Type error: invalid constraint " + (format_sexp(c) + (" in " + fname))))
        else:
            c_2 = cons(head(c), head(xa_tref_split_args(tail(c))))
            tdisp = str(head(c_2))
            tlow = string_downcase(tdisp)
            trec = xa_trmp_trec(tlow, ctx)
            _k = (
                raise_err(("Type error: unknown trait " + (tdisp + (" in constraint of " + fname))))
                if (trec is None)
                else True
            )
            _a = xa_trmp_chk_arity(tdisp, xa_trmp_trec_n(trec), xa_list_len(tail(c_2)))
            a1 = nth(1, c_2)
            unary = (
                (
                    (xa_str_in_list_p(string_downcase(str(a1)), alltp) if (not (a1 is None)) else None)
                    if symbolp(a1)
                    else None
                )
                if (tail(tail(c_2)) is None)
                else None
            )
            if al_truthy(unary):
                return xa_trmp_where_cons(tail(cs), fname, alltp, ctx, cons([string_downcase(str(a1)), tdisp], un), mu, eqs)
            else:
                return xa_trmp_where_cons(tail(cs), fname, alltp, ctx, un, cons(cons(tlow, tail(c_2)), mu), eqs)

# Header type variables a constraint list mentions (anywhere in its arguments).
def xa_trmp_cons_vars(cs, alltp, acc):
    if (cs is None):
        return acc
    else:
        return xa_trmp_cons_vars(tail(cs), alltp, xa_trmp_vars_in([tail(head(cs))], alltp, acc))

# Header type variables occurring in a list of type expressions, accumulated into `acc` (no duplicates).
def xa_trmp_vars_in(stk, alltp, acc):
    if (stk is None):
        return acc
    elif symbolp(head(stk)):
        s = ("" if (head(stk) is None) else string_downcase(str(head(stk))))
        return xa_trmp_vars_in(tail(stk), alltp, (
            cons(s, acc)
            if (al_truthy(xa_str_in_list_p(s, alltp)) and (xa_str_in_list_p(s, acc) is None))
            else acc
        ))
    elif pairp(head(stk)):
        return xa_trmp_vars_in(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), alltp, acc)
    else:
        return xa_trmp_vars_in(tail(stk), alltp, acc)

# Merges the shorthand constraints, the unary `:where` constraints and the variables the other constraints
# mention into one `((var trait-disp ...) ...)` list in header declaration order: the constrained parameters a
# specialization is keyed by.
def xa_trmp_merge_cps(alltp, cps0, un, mvars, acc):
    if (alltp is None):
        return reverse(acc)
    else:
        v = head(alltp)
        h = xa_tr_cp_assoc(v, cps0)
        ts = xa_append_fast((None if (h is None) else tail(h)), xa_trmp_un_traits(v, un, None))
        return xa_trmp_merge_cps(tail(alltp), cps0, un, mvars, (
            cons(cons(v, ts), acc)
            if (al_truthy(h) or pairp(ts) or al_truthy(xa_str_in_list_p(v, mvars)))
            else acc
        ))

# Trait names the unary `:where` constraints give one variable.
def xa_trmp_un_traits(v, un, acc):
    if (un is None):
        return reverse(acc)
    elif al_equal(v, head(head(un))):
        return xa_trmp_un_traits(v, tail(un), cons(nth(1, head(un)), acc))
    else:
        return xa_trmp_un_traits(v, tail(un), acc)

# Header ambiguity check (Decision A10): every header type variable of a constrained generic must occur in a
# parameter type or the return type outside projection arguments.
def xa_trmp_chk_hdr_determined(alltp, ptys, ret, fname, ctx):
    if (alltp is None):
        return True
    elif (al_truthy(xa_trmp_mentions_p(ptys, head(alltp), ctx)) or
        al_truthy(xa_trmp_mentions_p(ret, head(alltp), ctx))):
        return xa_trmp_chk_hdr_determined(tail(alltp), ptys, ret, fname, ctx)
    else:
        raise RuntimeError(("Type error: type parameter " + (head(alltp) + (" of " + (fname + " is not determined by its parameters or result (it appears only in :where or inside projections)")))))

# Projection entailment of a signature: every projection over header variables needs a constraint (with its
# supertrait closure) of the trait owning the associated type at the same arguments.
def xa_trmp_chk_proj_entail(stk, cl, alltp, ctx):
    if (stk is None):
        return True
    elif (pairp(head(stk)) is None):
        return xa_trmp_chk_proj_entail(tail(stk), cl, alltp, ctx)
    elif (al_truthy(xa_trat_proj_p(head(stk), ctx)) and
        pairp(xa_trmp_vars_in([tail(head(stk))], alltp, None))):
        p = head(stk)
        tlow = xa_trat_owner(string_downcase(str(head(p))), ctx)
        if al_truthy(xa_trmp_con_in_p(cons(tlow, tail(p)), cl)):
            return xa_trmp_chk_proj_entail(cons(tail(p), tail(stk)), cl, alltp, ctx)
        else:
            raise RuntimeError(("Type error: projection " + (string_downcase(format_sexp(p)) + (" requires a " + (xa_trmp_con_show(xa_tr_trait_disp(tlow, ctx), tail(p)) + (" constraint on " + xa_tr_ty_show(nth(1, p))))))))
    else:
        return xa_trmp_chk_proj_entail(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), cl, alltp, ctx)

# Rejects a projection in a signature outside a trait-constrained scope (a plain definition).
def xa_trmp_chk_no_proj(ptys, ret, fname, ctx):
    p = xa_trmp_first_proj([ptys, ret], ctx)
    if (p is None):
        return True
    else:
        raise RuntimeError(("Type error: projection " + (string_downcase(format_sexp(p)) + " used outside a trait-constrained scope")))

# First projection inside a list of type expressions, or nil.
def xa_trmp_first_proj(stk, ctx):
    if (stk is None):
        return None
    elif (pairp(head(stk)) is None):
        return xa_trmp_first_proj(tail(stk), ctx)
    elif al_truthy(xa_trat_proj_p(head(stk), ctx)):
        return head(stk)
    else:
        return xa_trmp_first_proj(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), ctx)

# Signature analysis of one constrained generic `(def (f a b :where ...) ...)`: returns `(cps multi eqs)` with
# `cps` the merged constrained parameters, after the ambiguity and projection-entailment checks.
def xa_trmp_generic_cons(hdr, fname, alltp, cps0, ps, ret, ctx):
    if ((xa_sb_has_p(" ?hasat", ctx) is None) and
        ((xa_trmp_split_where(tail(hdr)) if pairp(hdr) else None) is None)):
        _hd = (
            True
            if (cps0 is None)
            else xa_trmp_chk_hdr_determined(alltp, xa_trmp_ptys(ps, None), ret, fname, ctx)
        )
        return [cps0, None, None]
    else:
        return xa_trmp_generic_cons_1(hdr, fname, alltp, cps0, ps, ret, ctx)

# Full path of `xa-trmp-generic-cons` for a header with `:where` constraints or a program with associated types.
def xa_trmp_generic_cons_1(hdr, fname, alltp, cps0, ps, ret, ctx):
    wc = xa_trmp_where_cons((xa_trmp_split_where(tail(hdr)) if pairp(hdr) else None), fname, alltp, ctx, None, None, None)
    mu = nth(1, wc)
    eqs = nth(2, wc)
    mvars = xa_trmp_vars_in([xa_trmp_eq_types(eqs, None)], alltp, xa_trmp_cons_vars(mu, alltp, None))
    cps = xa_trmp_merge_cps(alltp, cps0, nth(0, wc), mvars, None)
    ptys = xa_trmp_ptys(ps, None)
    if (cps is None):
        _np = xa_trmp_chk_no_proj(ptys, ret, fname, ctx)
        return [None, None, None]
    else:
        _hd = xa_trmp_chk_hdr_determined(alltp, ptys, ret, fname, ctx)
        cl = xa_trmp_close_cons(xa_append_fast(xa_trmp_unary_cons(cps, None), mu), ctx)
        _pe = xa_trmp_chk_proj_entail([ptys, ret, xa_trmp_eq_types(eqs, None)], cl, alltp, ctx)
        return [cps, mu, eqs]

# Both sides of every equality constraint, as one list of types.
def xa_trmp_eq_types(eqs, acc):
    if (eqs is None):
        return acc
    else:
        return xa_trmp_eq_types(tail(eqs), cons(head(head(eqs)), cons(tail(head(eqs)), acc)))

# Rewrites the arguments of an `if`: the test with no expected type, both branches with the form's own.
def xa_trmp_rw_if_args(args, env, tps, ctx, st):
    if (pairp(args) is None):
        return [args, None, st]
    else:
        rt = xa_tr_rw_expr(head(args), env, xa_trmp_want_clear(tps), ctx, st)
        rb = xa_trmp_rw_keep(tail(args), env, tps, ctx, nth(2, rt), None, None)
        return [cons(nth(0, rt), nth(0, rb)), cons(nth(1, rt), nth(1, rb)), nth(2, rb)]

# Expected type of a `bind` / `mv-let` producer: `(values T1 ...)` when every binder is typed, else nil.
def xa_trmp_values_want(bnds):
    ts = (xa_trmp_ptys(bnds, None) if al_truthy(xa_proper_list_p(bnds)) else None)
    if (pairp(ts) and (xa_str_in_list_p("nil", xa_trmp_nil_marks(ts, None)) is None)):
        return cons(sym("values"), ts)
    else:
        return None

# Marks each element of a type list `"nil"` when absent, for the all-typed test.
def xa_trmp_nil_marks(ts, acc):
    if (ts is None):
        return acc
    else:
        return xa_trmp_nil_marks(tail(ts), cons(("nil" if (head(ts) is None) else "t"), acc))

# Rewrites each expression of a list under the same mode map (expected type kept): the branches of an `if`.
def xa_trmp_rw_keep(xs, env, tps, ctx, st, acc, tacc):
    if (pairp(xs) is None):
        return [reverse(acc), reverse(tacc), st]
    else:
        r = xa_tr_rw_expr(head(xs), env, tps, ctx, st)
        return xa_trmp_rw_keep(tail(xs), env, tps, ctx, nth(2, r), cons(nth(0, r), acc), cons(nth(1, r), tacc))

# Checked matching of a constrained generic's arguments (used when it carries `:where` multi-parameter or
# equality constraints), failing at the first contradiction.
def xa_trmp_match_gargs(ps, tys, tpset, env, fname, i, ctx):
    if ((pairp(ps) is None) or (pairp(tys) is None)):
        return env
    else:
        dt = (nth(1, head(ps)) if (pairp(head(ps)) and pairp(tail(head(ps)))) else None)
        env1 = xa_trmp_match(dt, head(tys), tpset, env, ctx)
        if al_eq(env1, sym("fail")):
            raise RuntimeError(("Type error: argument " + (str((i + 1)) + (" of constrained generic " + (fname + (" expects " + (xa_tr_ty_show(xa_tr_subst_env(dt, env)) + (" but got " + xa_tr_ty_show(head(tys))))))))))
        else:
            return xa_trmp_match_gargs(tail(ps), tail(tys), tpset, env1, fname, (i + 1), ctx)

# Checks the multi-parameter and equality constraints of one constrained generic call at the binding `benv`:
# inside a template an open constraint must be entailed, otherwise each must have an impl; each equality
# constraint must hold after projection normalization.
def xa_trmp_chk_gcons(mu, eqs, benv, tps, ctx, fname):
    _m = xa_trmp_chk_gcons_mu(mu, benv, tps, ctx)
    return xa_trmp_chk_gcons_eq(eqs, benv, tps, ctx, fname)

# Multi-parameter constraint loop of `xa-trmp-chk-gcons`.
def xa_trmp_chk_gcons_mu(mu, benv, tps, ctx):
    if (mu is None):
        return True
    else:
        tlow = head(head(mu))
        tdisp = xa_tr_trait_disp(tlow, ctx)
        args = xa_trmp_fix_list(tail(head(mu)), benv, tps, ctx, None)
        _c = (xa_trmp_chk_entailed(tlow, tdisp, args, tps, ctx) if al_truthy(xa_trmp_tuple_open_p(args, tps)) else (True if al_truthy(xa_trmp_has_impl_p(tlow, args, ctx, 0)) else xa_trmp_no_impl(tdisp, args, ctx)))
        return xa_trmp_chk_gcons_mu(tail(mu), benv, tps, ctx)

# Instantiates each type of a list at `benv` and fixes its projections.
def xa_trmp_fix_list(tys, benv, tps, ctx, acc):
    if (pairp(tys) is None):
        return reverse(acc)
    else:
        return xa_trmp_fix_list(tail(tys), benv, tps, ctx, cons(xa_trat_fix_ty(xa_tr_subst_env(head(tys), benv), tps, ctx), acc))

# Equality constraint loop of `xa-trmp-chk-gcons`.
def xa_trmp_chk_gcons_eq(eqs, benv, tps, ctx, fname):
    if (eqs is None):
        return True
    else:
        raw = xa_tr_subst_env(head(head(eqs)), benv)
        lhs = xa_trat_fix_ty(raw, tps, ctx)
        rhs = xa_trat_fix_ty(xa_tr_subst_env(tail(head(eqs)), benv), tps, ctx)
        if al_equal(xa_tr_ty_key(lhs), xa_tr_ty_key(rhs)):
            return xa_trmp_chk_gcons_eq(tail(eqs), benv, tps, ctx, fname)
        else:
            raise RuntimeError(("Type error: " + (xa_tr_ty_show(raw) + (" is " + (xa_tr_ty_show(lhs) + (", but " + (fname + (" requires " + xa_tr_ty_show(rhs)))))))))

# True when every synthetic Skolem symbol `__xat_at_*` occurring inside `stk` is declared in caller mode map `tps`.
def xa_trmp_skolems_bound_p(stk, tps):
    if (stk is None):
        return True
    else:
        x = head(stk)
        rem = tail(stk)
        if (x is None):
            return xa_trmp_skolems_bound_p(rem, tps)
        elif symbolp(x):
            nm = string_downcase(str(x))
            if (al_truthy(string_eq_at(nm, 0, xa_trat_skolem_pfx())) and (xa_sb_has_p(nm, tps) is None)):
                return None
            else:
                return xa_trmp_skolems_bound_p(rem, tps)
        elif pairp(x):
            return xa_trmp_skolems_bound_p(cons(head(x), cons(tail(x), rem)), tps)
        else:
            return xa_trmp_skolems_bound_p(rem, tps)

# Resolves a call of a constrained generic to its monomorphized instance (or, inside a check copy, to the
# callee's check copy): Wave-T11 unification, or checked matching when the generic carries `:where`
# multi-parameter or equality constraints; then the expected type fixes still-unbound (return-only) parameters.
# In abstract mode (`__xat__chk`), preserves associated-type and return-only return types via `__xa_uniq` so `gtyp`
# never erases unbound callee Skolem or return-only parameters to gradual `any`.
def xa_trmp_rw_generic(hn, args, tys, tps, ctx, st):
    g = tail(xa_avl_get(("g:" + hn), ctx))
    ps = nth(2, g)
    cps = nth(8, g)
    tpset = nth(9, g)
    mu = xa_nth_safe(12, g)
    eqs = xa_nth_safe(13, g)
    _ar = (
        True
        if al_equal(xa_list_len(args), xa_list_len(ps))
        else raise_err(("Type error: constrained generic " + (hn + (" expects " + (str(xa_list_len(ps)) + " arguments")))))
    )
    tyenv0 = (
        xa_trmp_match_gargs(ps, tys, tpset, None, hn, 0, ctx)
        if (al_truthy(mu) or al_truthy(eqs))
        else xa_tr_unify_params(ps, tys, tpset, None)
    )
    wset = (
        tpset
        if (al_truthy(mu) or al_truthy(eqs))
        else xa_trmp_ret_only_set(nth(10, g), xa_trmp_ptys(ps, None), ctx, None)
    )
    tyenv = (
        xa_trmp_match_want(nth(4, g), xa_trmp_want_get(tps), wset, tyenv0, ctx)
        if (al_truthy(nth(3, g)) and al_truthy(wset))
        else tyenv0
    )
    tyargs = xa_tr_cp_types(cps, tyenv, hn, None)
    rty = xa_trat_fix_ty((xa_tr_inst_ty(nth(4, g), tyenv, tpset) if al_truthy(nth(3, g)) else None), tps, ctx)
    benv = xa_tr_bind_cps(cps, tyargs, None)
    if al_truthy(xa_tr_abs_p(tps)):
        _en = xa_tr_chk_entail(cps, tyargs, tps, ctx, hn)
        _mu = xa_trmp_chk_gcons(mu, eqs, benv, tps, ctx, hn)
        econs = xa_nth_safe(14, g)
        esig = (None if (econs is None) else xa_tref_gen_sigma(econs, benv, tps, ctx, None))
        rty1 = (rty if ((rty is None) or (esig is None)) else xa_tref_subst(rty, esig))
        call = xa_tref_wrap_charge(
            xa_tref_gen_charge(g, benv, tps, ctx),
            cons(string_to_symbol(xa_tr_chk_name(hn)), args)
        )
        need_ty = (
            (
                (
                    (
                        al_or(
                            xa_trat_has_proj_p(nth(4, g), ctx),
                            lambda: al_bool((not (xa_trmp_ret_only_set(nth(10, g), xa_trmp_ptys(ps, None), ctx, None) is None)))
                        )
                        if al_truthy(xa_trmp_skolems_bound_p([rty1], tps))
                        else None
                    )
                    if (not (pairp(rty1) and symbolp(head(rty1)) and al_equal(string_downcase(str(head(rty1))), "values")))
                    else None
                )
                if al_truthy(nth(3, g))
                else None
            )
            if al_truthy(rty1)
            else None
        )
        return [([sym("__xa_uniq"), None, call, [sym("quote"), rty1]] if al_truthy(need_ty) else call), rty1, st]
    else:
        idents = xa_tr_cp_idents(tyargs, cps, hn, None)
        _im = xa_tr_chk_impls(cps, tyargs, ctx)
        _mu = xa_trmp_chk_gcons(mu, eqs, benv, tps, ctx, hn)
        effenv = xa_tref_spec_effenv(
            xa_nth_safe(14, g),
            xa_tref_bang_names(nth(11, g), None),
            xa_trmp_spec_env(tyenv, ctx),
            hn,
            ctx
        )
        rty1 = (rty if ((rty is None) or (effenv is None)) else xa_tref_subst(rty, effenv))
        spec = xa_tr_spec_name(hn, xa_tr_cp_comps(tyargs, cps, hn, None))
        st1 = xa_tr_enqueue(hn, spec, idents, tyargs, None, xa_trxu_gen_owner(hn, ctx), st)
        return [cons(string_to_symbol(spec), args), rty1, st1]

# Type parameters no parameter type mentions (return-only), as an AVL set: the only ones the expected type may
# fix for a generic whose constraints are all single-parameter (Section 2.6.1 N = 1 parity).
def xa_trmp_ret_only_set(alltp, ptys, ctx, acc):
    if (alltp is None):
        return acc
    elif al_truthy(xa_trmp_mentions_p(ptys, head(alltp), ctx)):
        return xa_trmp_ret_only_set(tail(alltp), ptys, ctx, acc)
    else:
        return xa_trmp_ret_only_set(tail(alltp), ptys, ctx, xa_avl_put(head(alltp), True, acc))

# Closed in-scope constraints of a template or default copy: its unary bounds, its multi-parameter constraints
# and the `dc:` constraints Pass A recorded for an inherited default method, under the supertrait closure.
def xa_trmp_scope_cons(fnlow, g, ctx):
    dc = xa_avl_get(("dc:" + fnlow), ctx)
    return xa_trmp_close_cons(xa_append_fast(
        (
            None
            if (g is None)
            else xa_append_fast(xa_trmp_unary_cons(nth(8, g), None), xa_nth_safe(12, g))
        ),
        (None if (dc is None) else tail(dc))
    ), ctx)

# Puts one entry into a mode map only when its value is non-nil.
def xa_trmp_put_some(k, v, tps):
    if (v is None):
        return tps
    else:
        return xa_avl_put(k, v, tps)

# Mode map of an ordinary definition: its name for diagnostics and, for an inherited default method, the
# in-scope constraints of its impl (Section 2.6 step 3).
def xa_trmp_def_tps(fnlow, tps, ctx):
    dc = xa_avl_get(("dc:" + fnlow), ctx)
    return xa_trmp_put_some(" ?cons", (None if (dc is None) else tail(dc)), xa_avl_put(" ?fn", fnlow, tps))

# Equality constraints as `((normalized-projection-key . type) ...)`, the shape `xa-trat-skolemize` reads.
def xa_trmp_eq_keys(eqs, tps, ctx, acc):
    if (eqs is None):
        return reverse(acc)
    else:
        return xa_trmp_eq_keys(tail(eqs), tps, ctx, cons(cons(xa_tr_ty_key(xa_trmp_norm_prot(head(head(eqs)), tps, ctx)), tail(head(eqs))), acc))

# Mode map of a template's abstract check copy: diagnostics name, in-scope constraints, equality constraints,
# the synthetic parameters of its open projections (with their bounds) and a `" ?sub"` whose `" ?fix"` entry
# skolemizes local annotations. Returns `(mode-map . synthetic-header-symbols)`.
def xa_trmp_chk_tps(fnlow, g, tps0, ctx):
    tps1 = xa_trmp_put_some(" ?cons", xa_trmp_scope_cons(fnlow, g, ctx), xa_avl_put(" ?fn", fnlow, tps0))
    if (xa_sb_has_p(" ?hasat", ctx) is None):
        return cons(tps1, None)
    else:
        tps2 = xa_trmp_put_some(" ?eqs", xa_trmp_eq_keys(xa_nth_safe(13, g), tps1, ctx, None), tps1)
        projs = xa_trat_collect_projs(
            [
                nth(2, g),
                nth(4, g),
                nth(7, g),
                xa_trmp_cons_projs(tail(xa_avl_get(" ?cons", tps1)), ctx, None),
                xa_trmp_eq_rhs(xa_nth_safe(13, g), None)
            ],
            tps2,
            ctx,
            None,
            None
        )
        sk = xa_trat_add_skolems(xa_trmp_norm_list(projs, tps2, ctx, None), tps2, ctx, None)
        return cons(xa_avl_put(" ?sub", xa_avl_put(" ?fix", cons(ctx, head(sk)), None), head(sk)), tail(sk))

# Every projection `(Assoc T ...)` an in-scope constraint induces (one per associated type of its trait), so a
# check copy declares a synthetic parameter for a projection a called method returns without the template ever
# writing it.
def xa_trmp_cons_projs(cs, ctx, acc):
    if (pairp(cs) is None):
        return acc
    else:
        r = xa_trmp_trec(head(head(cs)), ctx)
        return xa_trmp_cons_projs(tail(cs), ctx, (acc if (r is None) else xa_trmp_assoc_apps(xa_trmp_trec_assocs(r), tail(head(cs)), acc)))

# `(assoc . args)` for each associated type declaration of a list.
def xa_trmp_assoc_apps(as_, args, acc):
    if (pairp(as_) is None):
        return acc
    else:
        return xa_trmp_assoc_apps(tail(as_), args, cons(cons(string_to_symbol(head(head(as_))), args), acc))

# Right-hand sides of equality constraints `((projection . T) ...)`.
def xa_trmp_eq_rhs(eqs, acc):
    if (pairp(eqs) is None):
        return acc
    else:
        return xa_trmp_eq_rhs(tail(eqs), cons(tail(head(eqs)), acc))

# Normalizes each type of a list, the type parameters of `tps` protected (`xa-trmp-norm-prot`).
def xa_trmp_norm_list(tys, tps, ctx, acc):
    if (tys is None):
        return reverse(acc)
    else:
        return xa_trmp_norm_list(tail(tys), tps, ctx, cons(xa_trmp_norm_prot(head(tys), tps, ctx), acc))

# Normalizes a type's projections with every bound type parameter of `tps` protected: a parameter is hidden behind
# a reserved placeholder while impls are selected, so `(Elem a)` over a generic `a` never resolves against the impl
# of a declared type `A` (type names are case-insensitive), then restored.
def xa_trmp_norm_prot(ty, tps, ctx):
    if al_truthy(xa_tr_ty_open_p(ty, tps)):
        return xa_trmp_tv_unhide(xa_trat_normalize(xa_trmp_tv_hide(ty, tps), ctx, None))
    else:
        return xa_trat_normalize(ty, ctx, None)

# Reserved placeholder prefix of a protected type parameter (`__xat_` names are reserved to the compiler).
def xa_trmp_tv_pfx():
    return "__xat_tv_"

# Replaces each type parameter of `tps` inside a type by its placeholder; a `(struct X)` reference names a
# declared type and is kept.
def xa_trmp_tv_hide(ty, tps):
    if (ty is None):
        return ty
    elif symbolp(ty):
        s = str(ty)
        if ((al_len(s) > 0) and
            (al_equal(al_at(s, 0), 32) is None) and
            al_truthy(xa_sb_has_p(string_downcase(s), tps))):
            return string_to_symbol((xa_trmp_tv_pfx() + s))
        else:
            return ty
    elif al_truthy(xa_tr_struct_ref_p(ty)):
        return ty
    elif pairp(ty):
        return cons(xa_trmp_tv_hide1(head(ty), tps), xa_trmp_tv_hide1(tail(ty), tps))
    else:
        return ty

# Indirection keeping `xa-trmp-tv-hide` free of non-tail direct self-recursion.
def xa_trmp_tv_hide1(ty, tps):
    return xa_trmp_tv_hide(ty, tps)

# Restores every placeholder of `xa-trmp-tv-hide` to its type parameter.
def xa_trmp_tv_unhide(ty):
    if (ty is None):
        return ty
    elif symbolp(ty):
        s = str(ty)
        n = al_len(xa_trmp_tv_pfx())
        if ((al_len(s) > n) and al_equal(al_sub(s, 0, n), xa_trmp_tv_pfx())):
            return string_to_symbol(al_sub(s, n, al_len(s)))
        else:
            return ty
    elif pairp(ty):
        return cons(xa_trmp_tv_unhide1(head(ty)), xa_trmp_tv_unhide1(tail(ty)))
    else:
        return ty

# Indirection keeping `xa-trmp-tv-unhide` free of non-tail direct self-recursion.
def xa_trmp_tv_unhide1(ty):
    return xa_trmp_tv_unhide(ty)

# Fixes the projections of every declared parameter type of a binder list.
def xa_trmp_fix_params(ps, tps, ctx, acc):
    if (pairp(ps) is None):
        return reverse(acc)
    else:
        p = head(ps)
        return xa_trmp_fix_params(tail(ps), tps, ctx, cons(
            (
                cons(head(p), cons(xa_trat_fix_ty(nth(1, p), tps, ctx), tail(tail(p))))
                if (pairp(p) and pairp(tail(p)))
                else p
            ),
            acc
        ))

# Substitution map of a specialization, with the `" ?fix"` entry normalizing the projections it exposes when
# the program declares associated types.
def xa_trmp_spec_env(tyenv, ctx):
    if al_truthy(xa_sb_has_p(" ?hasat", ctx)):
        return xa_avl_put(" ?fix", cons(ctx, None), tyenv)
    else:
        return tyenv

# Mode map of a specialization's body: substitution, diagnostics name and in-scope constraints instantiated.
def xa_trmp_spec_tps(fnlow, g, tyenv, tps0, ctx):
    return xa_trmp_put_some(" ?cons", xa_trmp_subst_cons(xa_trmp_scope_cons(fnlow, g, ctx), tyenv, None), xa_avl_put(" ?fn", fnlow, xa_avl_put(" ?sub", tyenv, tps0)))

# Instantiates the arguments of each constraint of a list at a substitution.
def xa_trmp_subst_cons(cs, env, acc):
    if (cs is None):
        return reverse(acc)
    else:
        return xa_trmp_subst_cons(tail(cs), env, cons(cons(head(head(cs)), xa_trmp_subst_all(tail(head(cs)), env, None)), acc))

# Substitutes every type of a list.
def xa_trmp_subst_all(tys, env, acc):
    if (pairp(tys) is None):
        return reverse(acc)
    else:
        return xa_trmp_subst_all(tail(tys), env, cons(xa_trat_subst_sub(head(tys), env), acc))

# Metadata record of a Wave-T15 trait the unit declares, from its validated trait table record.
def xa_trmp_meta2_trait(tlow, trec):
    return xa_append_fast(
        [
            sym("__xa_trait_meta2"),
            tlow,
            nth(0, trec),
            xa_trmp_trec_tps(trec),
            xa_trmp_meta2_methods(nth(2, trec), None),
            xa_trmp_trec_smaps(trec),
            xa_trmp_meta2_assocs(xa_trmp_trec_assocs(trec), None),
            xa_trmp_defaulted(nth(2, trec), None)
        ],
        xa_tref_meta2_trait_slot(trec)
    )

# Method tuples of a meta2 trait record (the contract slot always present).
def xa_trmp_meta2_methods(recs, acc):
    if (recs is None):
        return reverse(acc)
    else:
        r = head(recs)
        return xa_trmp_meta2_methods(tail(recs), cons([nth(1, r), xa_tr_meta_params(nth(2, r), None), nth(3, r), nth(4, r), xa_nth_safe(6, r)], acc))

# Associated type tuples `("<assoc>" ("<bound>" ...))` of a meta2 trait record.
def xa_trmp_meta2_assocs(as_, acc):
    if (as_ is None):
        return reverse(acc)
    else:
        return xa_trmp_meta2_assocs(tail(as_), cons([head(head(as_)), nth(2, head(as_))], acc))

# Names of the methods of a trait that carry a default body.
def xa_trmp_defaulted(recs, acc):
    if (recs is None):
        return reverse(acc)
    elif (xa_nth_safe(7, head(recs)) is None):
        return xa_trmp_defaulted(tail(recs), acc)
    else:
        return xa_trmp_defaulted(tail(recs), cons(nth(0, head(recs)), acc))

# Tests whether an impl form publishes a meta2 record: several target positions, an associated type binding, a
# bare-variable position, a Wave-T15 trait known to this unit, or a Wave-T18 effect slot. The last test reads the
# impl form alone, so an effectful impl of a trait a sibling unit declares keeps its effects in the interface
# instead of the effect-free Wave-T11 record, which importers would read as pure.
def xa_trmp_meta2_impl_p(f, ctx):
    h = xa_trmp_impl_hdr(f)
    trec = (
        xa_trmp_trec(string_downcase(str(head(h))), ctx)
        if (pairp(h) and symbolp(head(h)) and (not (head(h) is None)))
        else None
    )
    return (
        (
            (
                True
                if pairp(tail(tail(h)))
                else al_or(
                    (xa_trmp_mp_trec_p(trec) if al_truthy(trec) else None),
                    lambda: al_or(
                        xa_trmp_has_assoc_p((tail(tail(tail(f))) if al_truthy(xa_trmp_pimpl_form_p(f)) else tail(tail(f)))),
                        lambda: al_or(
                            (symbolp(nth(1, h)) if al_truthy(xa_trmp_pimpl_form_p(f)) else None),
                            lambda: pairp(xa_tref_meta2_impl_slot(f))
                        )
                    )
                )
            )
            if pairp(tail(h))
            else None
        )
        if pairp(h)
        else None
    )

# Declaration-only discovery of one impl's record (`xa-xif-discover-traits-impls`): patterns, published method
# names, variable constraints and associated type bindings, read from the impl form alone (no trait or type
# reference is resolved, so a sibling's trait or type stays a plain name).
def xa_trmp_meta2_impl(f, ctx):
    pimpl = xa_trmp_pimpl_form_p(f)
    h = xa_trmp_impl_hdr(f)
    tlow = string_downcase(str(head(h)))
    ivars = (xa_trmp_iface_ivars(xa_tref_pimpl_tparams(nth(1, f)), None) if al_truthy(pimpl) else None)
    ivs = xa_trmp_cars(ivars, None)
    pats = xa_trmp_iface_pats(tail(h), ivs, None)
    comp = (xa_trmp_iface_pcomp(pats, None) if al_truthy(pimpl) else xa_trmp_tuple_comp(tail(h), None))
    body = (tail(tail(tail(f))) if al_truthy(pimpl) else tail(tail(f)))
    sa = xa_trmp_split_assocs(body, None, None)
    if (comp is None):
        return None
    else:
        return xa_append_fast(
            [
                sym("__xa_impl_meta2"),
                tlow,
                pats,
                xa_trmp_iface_inh_methods(xa_trmp_iface_methods(tail(sa), tlow, comp, pimpl, None), tlow, comp, pimpl, ctx),
                ivars,
                xa_trmp_iface_binds(head(sa), None)
            ],
            xa_tref_meta2_impl_slot(f)
        )

# A concrete impl's published method list extended with the trait's defaulted methods the impl inherits (their
# helpers are compiled in this unit too); a parameterized impl's inherited methods are per-instance templates.
def xa_trmp_iface_inh_methods(ms, tlow, comp, pimpl, ctx):
    r = (None if al_truthy(pimpl) else xa_trmp_trec(tlow, ctx))
    if (r is None):
        return ms
    else:
        return xa_trmp_inh_loop(xa_trmp_defaulted(nth(2, r), None), ms, tlow, comp, ms)

# Appends `(name helper)` for each defaulted method name the method list lacks.
def xa_trmp_inh_loop(dfs, ms, tlow, comp, acc):
    if (pairp(dfs) is None):
        return acc
    elif al_truthy(xa_trmp_ms_has_p(xa_tr_base_name(head(dfs)), ms)):
        return xa_trmp_inh_loop(tail(dfs), ms, tlow, comp, acc)
    else:
        return xa_trmp_inh_loop(tail(dfs), ms, tlow, comp, xa_append_fast(
            acc,
            [[xa_tr_base_name(head(dfs)), xa_tr_impl_name_c(tlow, comp, xa_tr_base_name(head(dfs)))]]
        ))

# Tests whether a published method list names a method.
def xa_trmp_ms_has_p(nm, ms):
    if (pairp(ms) is None):
        return None
    elif al_equal(head(head(ms)), nm):
        return True
    else:
        return xa_trmp_ms_has_p(nm, tail(ms))

# Interface `def`s of a unit's impls plus, for each concrete Wave-T15 impl of a trait declared in the same unit,
# one `def` per defaulted method it inherits, at its helper name with the trait's parameters instantiated at the
# impl's targets, so a sibling calling an inherited method links against a published `S` stub.
def xa_trmp_iface_add_inherited(forms, defs):
    return xa_trmp_inh_defs(forms, forms, defs)

# Walk of `xa-trmp-iface-add-inherited`.
def xa_trmp_inh_defs(fs, forms, acc):
    if (pairp(fs) is None):
        return acc
    else:
        f = head(fs)
        ok = (
            (al_bool((xa_trmp_pimpl_form_p(f) is None)) if al_truthy(xa_trmp_iface_mp_impl_p(f)) else None)
            if al_truthy(xa_trm_impl_form_p(f))
            else None
        )
        h = (xa_trmp_impl_hdr(f) if al_truthy(ok) else None)
        tf = (
            xa_trmp_find_trait_form(string_downcase(str(head(h))), forms)
            if (al_truthy(h) and symbolp(head(h)))
            else None
        )
        return xa_trmp_inh_defs(tail(fs), forms, (acc if (tf is None) else xa_append_fast(acc, xa_trmp_inh_stubs(f, h, tf))))

# The `(trait ...)` form of a unit declaring a trait, or nil.
def xa_trmp_find_trait_form(tlow, fs):
    if (pairp(fs) is None):
        return None
    elif (pairp(head(fs)) and
        symbolp(head(head(fs))) and
        al_equal(string_downcase(str(head(head(fs)))), "trait") and
        pairp(tail(head(fs))) and
        pairp(nth(1, head(fs))) and
        symbolp(head(nth(1, head(fs)))) and
        al_equal(string_downcase(str(head(nth(1, head(fs))))), tlow)):
        return head(fs)
    else:
        return xa_trmp_find_trait_form(tlow, tail(fs))

# Inherited-method `def`s of one concrete impl `f` (header `h`) of the trait form `tf`: the trait's parameters and
# the impl's `(:type Assoc T)` bindings are both substituted, so a stub never names an associated type, and the
# trait's effect parameters are instantiated at the impl's effect arguments (`xa-tref-sig-tail`).
def xa_trmp_inh_stubs(f, h, tf):
    tlow = string_downcase(str(head(h)))
    comp = xa_trmp_tuple_comp(tail(h), None)
    env0 = xa_trmp_zip_avl(xa_tr_lows(xa_tref_hdr_types(tail(nth(1, tf)), None), None), tail(h), None)
    env = xa_trmp_bind_env(xa_trmp_iface_binds(head(xa_trmp_split_assocs(tail(tail(f)), None, None)), None), env0)
    have = xa_trmp_iface_methods(tail(tail(f)), tlow, comp, None, None)
    sg = xa_trxu_impl_sigma(f, xa_tref_hdr_evars(tail(nth(1, tf)), None))
    if (comp is None):
        return None
    else:
        return xa_trmp_inh_stub_loop(tail(tail(tf)), have, tlow, comp, env, sg, None)

# Adds each `("<assoc>" T)` binding to a substitution under its lowercase name and its unqualified base name.
def xa_trmp_bind_env(bs, env):
    if (bs is None):
        return env
    else:
        return xa_trmp_bind_env(tail(bs), xa_avl_put(
            xa_tr_base_name(head(head(bs))),
            nth(1, head(bs)),
            xa_avl_put(head(head(bs)), nth(1, head(bs)), env)
        ))

# One `def` per default member of a trait body the impl does not define.
def xa_trmp_inh_stub_loop(ms, have, tlow, comp, env, sg, acc):
    if (pairp(ms) is None):
        return reverse(acc)
    else:
        d = head(ms)
        nm = (
            xa_tr_base_name(string_downcase(str(xa_def_hdr_name(nth(1, d)))))
            if (pairp(d) and
                symbolp(head(d)) and
                al_truthy(xa_proper_list_p(d)) and
                pairp(tail(d)) and
                pairp(tail(tail(d))) and
                al_truthy(xa_trm_def_head_p(string_downcase(str(head(d))))))
            else None
        )
        return xa_trmp_inh_stub_loop(tail(ms), have, tlow, comp, env, sg, (
            acc
            if ((nm is None) or al_truthy(xa_trmp_ms_has_p(nm, have)))
            else cons(
                cons(
                    sym("def"),
                    cons(
                        string_to_symbol(xa_tr_impl_name_c(tlow, comp, nm)),
                        xa_tref_sig_tail(xa_tr_subst_env(tail(tail(d)), env), sg)
                    )
                ),
                acc
            )
        ))

# `("<var>" "<trait>" ...)` entries of an impl's variable declarations, lowercased.
def xa_trmp_iface_ivars(ps, acc):
    if (pairp(ps) is None):
        return reverse(acc)
    elif (symbolp(head(ps)) and (not (head(ps) is None))):
        return xa_trmp_iface_ivars(tail(ps), cons([string_downcase(str(head(ps)))], acc))
    elif (pairp(head(ps)) and al_truthy(xa_proper_list_p(head(ps))) and symbolp(head(head(ps)))):
        return xa_trmp_iface_ivars(tail(ps), cons(xa_tr_lows(head(ps), None), acc))
    else:
        return xa_trmp_iface_ivars(tail(ps), acc)

# Published patterns of an impl's targets: a variable symbol, a `(ctor var ...)` list, or a concrete key string.
def xa_trmp_iface_pats(tys, ivs, acc):
    if (pairp(tys) is None):
        return reverse(acc)
    else:
        ty = head(tys)
        nm = xa_tr_tyname(ty)
        return xa_trmp_iface_pats(tail(tys), ivs, cons(
            (string_to_symbol(nm) if (al_truthy(nm) and al_truthy(xa_str_in_list_p(nm, ivs))) else (xa_tr_syms(xa_tr_lows(ty, None), None) if (pairp(ty) and pairp(ivs) and symbolp(head(ty))) else xa_tr_ty_key(ty))),
            acc
        ))

# Mangled component of published patterns, the parameterized-impl naming contract.
def xa_trmp_iface_pcomp(pats, acc):
    if (pats is None):
        return acc
    else:
        p = head(pats)
        c = (xa_tr_zenc(p) if stringp(p) else (xa_tr_zenc(str(head(p))) if pairp(p) else "zv"))
        return xa_trmp_iface_pcomp(tail(pats), (c if (acc is None) else (acc + ("__" + c))))

# `("<method>" "<mangled>")` pairs of the methods an impl block defines.
def xa_trmp_iface_methods(ds, tlow, comp, pimpl, acc):
    if (pairp(ds) is None):
        return reverse(acc)
    else:
        d = head(ds)
        nm = (
            xa_tr_base_name(string_downcase(str(nth(1, d))))
            if (pairp(d) and
                symbolp(head(d)) and
                pairp(tail(d)) and
                symbolp(nth(1, d)) and
                (not (nth(1, d) is None)) and
                al_truthy(xa_trm_def_head_p(string_downcase(str(head(d))))))
            else None
        )
        return xa_trmp_iface_methods(tail(ds), tlow, comp, pimpl, (
            acc
            if (nm is None)
            else cons(
                [nm, (xa_tr_bimpl_name(tlow, comp, nm) if al_truthy(pimpl) else xa_tr_impl_name_c(tlow, comp, nm))],
                acc
            )
        ))

# `("<assoc>" <type>)` pairs of an impl's associated type bindings.
def xa_trmp_iface_binds(es, acc):
    if (es is None):
        return reverse(acc)
    elif (al_truthy(xa_proper_list_p(head(es))) and
        al_equal(xa_list_len(head(es)), 3) and
        symbolp(nth(1, head(es)))):
        return xa_trmp_iface_binds(tail(es), cons([string_downcase(str(nth(1, head(es)))), nth(2, head(es))], acc))
    else:
        return xa_trmp_iface_binds(tail(es), acc)

# Metadata record of one impl form: meta2 when it qualifies, else the Wave-T11 record.
def xa_trmp_impl_meta_any(f, hdr, ctx):
    if al_truthy(xa_trmp_meta2_impl_p(f, ctx)):
        return xa_trmp_meta2_impl(f, ctx)
    else:
        return xa_tr_impl_any_meta(f, hdr)

# Metadata record of one trait the unit declares: meta2 for a Wave-T15 trait, else the Wave-T11 record.
def xa_trmp_trait_meta_any(tlow, ctx):
    trec = xa_trmp_trec(tlow, ctx)
    if (al_truthy(trec) and al_truthy(xa_trmp_mp_trec_p(trec))):
        return xa_trmp_meta2_trait(tlow, trec)
    else:
        return xa_tr_trait_meta(tlow, ctx)

# Tests whether a metadata list carries a meta2 record.
def xa_trmp_has_meta2_p(ms):
    if (pairp(ms) is None):
        return None
    elif (pairp(head(ms)) and
        symbolp(head(head(ms))) and
        al_truthy(xa_str_in(string_downcase(str(head(head(ms)))), "__xa_trait_meta2", "__xa_impl_meta2"))):
        return True
    else:
        return xa_trmp_has_meta2_p(tail(ms))

# Rebuilds a Wave-T15 trait record (and its member names) from a sibling unit's `__xa_trait_meta2` record. The
# defaulted-method list rides in slot 7: those bodies are unit-local, so an impl here must define each of them.
def xa_trmp_seed_trait2(f, ctx):
    tlow = nth(1, f)
    tps = nth(3, f)
    recs = xa_trmp_seed_methods2(nth(4, f), tps, None)
    smaps = nth(5, f)
    assocs = xa_trmp_seed_assocs(nth(6, f), None)
    rec = xa_tref_trec_with_eff(
        [
            nth(2, f),
            head(tps),
            recs,
            xa_trmp_ident_names(smaps, xa_list_len(tps), None),
            tps,
            smaps,
            assocs,
            nth(7, f)
        ],
        (tail(nth(8, f)) if pairp(xa_nth_safe(8, f)) else None)
    )
    return xa_trat_add_names(assocs, tlow, xa_tr_add_methods(recs, tlow, xa_avl_put(("t:" + tlow), rec, ctx)))

# Method records of a seeded meta2 trait.
def xa_trmp_seed_methods2(ms, tps, acc):
    if (ms is None):
        return reverse(acc)
    else:
        m = head(ms)
        ps = xa_tr_seed_params(nth(1, m), None)
        return xa_trmp_seed_methods2(tail(ms), tps, cons(
            [
                string_downcase(nth(0, m)),
                nth(0, m),
                ps,
                nth(2, m),
                nth(3, m),
                xa_tr_disp_idx(ps, head(tps), 0),
                xa_nth_safe(4, m),
                None,
                None
            ],
            acc
        ))

# Associated type declarations of a seeded meta2 trait.
def xa_trmp_seed_assocs(as_, acc):
    if (as_ is None):
        return reverse(acc)
    else:
        return xa_trmp_seed_assocs(tail(as_), cons([head(head(as_)), head(head(as_)), nth(1, head(as_))], acc))

# Internal pattern of one published pattern.
def xa_trmp_unpub_pat(p):
    if stringp(p):
        return [sym("c"), string_to_symbol(p)]
    elif pairp(p):
        return cons(sym("k"), xa_tr_lows(p, None))
    else:
        return [sym("v"), string_downcase(str(p))]

# Internal patterns of a published pattern list.
def xa_trmp_unpub_pats(ps, acc):
    if (ps is None):
        return reverse(acc)
    else:
        return xa_trmp_unpub_pats(tail(ps), cons(xa_trmp_unpub_pat(head(ps)), acc))

# Target type expression one published pattern stands for (display and component computation).
def xa_trmp_pat_type(p):
    if stringp(p):
        return string_to_symbol(p)
    elif pairp(p):
        return p
    else:
        return p

# Display tuple of published patterns.
def xa_trmp_pat_types(ps, acc):
    if (ps is None):
        return reverse(acc)
    else:
        return xa_trmp_pat_types(tail(ps), cons(xa_trmp_pat_type(head(ps)), acc))

# Registers a sibling unit's `__xa_impl_meta2` record: a concrete tuple dispatches like a local impl (its
# helpers named by the shared contract), a parameterized one is recorded for coherence and rejected at
# instantiation, since its templates are not published; both join the local overlap check.
def xa_trmp_seed_impl2(f, ctx):
    tlow = nth(1, f)
    trec = xa_trmp_trec(tlow, ctx)
    pats = xa_trmp_unpub_pats(nth(2, f), None)
    tys = xa_trmp_pat_types(nth(2, f), None)
    tydisp = (xa_tr_ty_show(head(tys)) if (tail(tys) is None) else xa_trmp_tuple_show(tys))
    binds = xa_trmp_seed_binds(nth(5, f), None)
    ctx1 = xa_tref_seed_impl(f, tlow, trec, pats, tys, xa_trmp_note_ip(tlow, pats, tydisp, ctx))
    if (trec is None):
        return ctx1
    elif pairp(nth(4, f)):
        return xa_trmp_reg_pimpl([tlow, nth(0, trec), pats, tys, tydisp, xa_trmp_seed_ivars(nth(4, f), None), binds, None], ctx1)
    else:
        ident = xa_trmp_tuple_ident(tys)
        return xa_avl_put(
            ("ab:" + xa_tr_k2(tlow, ident)),
            binds,
            xa_tr_reg_impl_methods(
                nth(2, trec),
                tlow,
                ident,
                xa_trmp_tuple_comp(tys, None),
                xa_avl_put(("i:" + xa_tr_k2(tlow, ident)), tydisp, ctx1)
            )
        )

# Lowercase supertrait names of one `:super` spec: a bare name, an applied `(Eq a)` header, or a list of applied
# headers `((Convert a b) (Convert b a))`, prepended to `acc` (interface triggers).
def xa_trmp_super_spec_names(sp, acc):
    if (symbolp(sp) and (not (sp is None))):
        return cons(string_downcase(str(sp)), acc)
    elif (pairp(sp) and symbolp(head(sp)) and (not (head(sp) is None))):
        return cons(string_downcase(str(head(sp))), acc)
    elif (pairp(sp) and pairp(head(sp))):
        return xa_trmp_super_spec_list(sp, acc)
    else:
        return acc

# Names of each applied header of a supertrait list.
def xa_trmp_super_spec_list(es, acc):
    if (pairp(es) is None):
        return acc
    elif (pairp(head(es)) and symbolp(head(head(es))) and (not (head(head(es)) is None))):
        return xa_trmp_super_spec_list(tail(es), cons(string_downcase(str(head(head(es)))), acc))
    else:
        return xa_trmp_super_spec_list(tail(es), acc)

# An old-shape `__xa_impl_meta` record of a sibling (published before the sibling saw the trait's record) for a
# Wave-T15 trait still joins that trait's overlap and supertrait target list.
def xa_trmp_seed_note_old(f, trec, ctx):
    if al_truthy(xa_trmp_mp_trec_p(trec)):
        return xa_trmp_note_ip(nth(1, f), [[sym("c"), string_to_symbol(nth(2, f))]], nth(2, f), ctx)
    else:
        return ctx

# `((var trait-disp ...) ...)` declarations of a seeded parameterized impl.
def xa_trmp_seed_ivars(es, acc):
    if (es is None):
        return reverse(acc)
    else:
        return xa_trmp_seed_ivars(tail(es), cons(cons(head(head(es)), tail(head(es))), acc))

# `((assoc . type) ...)` bindings of a seeded impl.
def xa_trmp_seed_binds(es, acc):
    if (es is None):
        return reverse(acc)
    else:
        return xa_trmp_seed_binds(tail(es), cons(cons(head(head(es)), nth(1, head(es))), acc))

# Fails when a call would instantiate a parameterized impl seeded from a sibling unit that published no template
# (`__xa_pimpl_meta`) for it, with the sibling's refusal reason when it recorded one.
def xa_trmp_chk_not_seeded(rec, tdisp, tlow, ctx):
    if (nth(4, rec) is None):
        why = xa_trxu_pimpl_refusal(tlow, xa_trmp_patterns_comp(nth(0, rec), None), ctx)
        if al_truthy(why):
            return xa_trxu_refused(tdisp, nth(2, rec), why)
        else:
            raise RuntimeError(("Type error: " + (tdisp + (" " + (nth(2, rec) + " from a sibling unit is a template; instantiating it here needs template transport")))))
    else:
        return True

# Cross-unit default rule: an impl of a seeded trait defines every defaulted method itself unless the trait's unit
# published the default (`__xa_tdef_meta`, inherited through `xa-trxu-inherit-x`).
def xa_trmp_chk_seeded_defaults(dl, seen, tdisp, tlow, ctx):
    if (pairp(dl) is None):
        return True
    elif (al_truthy(xa_sb_has_p(head(dl), seen)) or
        al_truthy(xa_trxu_tdef_known_p(tlow, head(dl), ctx)) or
        al_truthy(xa_sb_has_p(("tdn:" + xa_tr_k2(tlow, xa_tr_base_name(head(dl)))), ctx))):
        return xa_trmp_chk_seeded_defaults(tail(dl), seen, tdisp, tlow, ctx)
    else:
        raise RuntimeError(("Impl error: default method " + (head(dl) + (" of trait " + (tdisp + " is defined in another unit; define it in this impl")))))

