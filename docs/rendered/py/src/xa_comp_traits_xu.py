# [Alien pure view (python) | 114 fns, 0 structs | 0 effectful]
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

# Name of the template one default method of a trait is published under: the shared naming contract's z-encoded
# trait and method base name, in the reserved `__xat_` namespace no source definition can take.
def xa_trxu_tdef_name(tlow, m):
    return ("__xat_tdef_" + (xa_tr_zenc(tlow) + ("_" + xa_tr_zenc(xa_tr_base_name(string_downcase(m))))))

# Tests whether a lowered name is a default-method template.
def xa_trxu_tdef_name_p(nm):
    return (stringp(nm) and (al_bool((al_len(nm) > 11)) and al_equal(al_sub(nm, 0, 11), "__xat_tdef_")))

# Tests whether a head names a parameterized-impl transport record or its refusal.
def xa_trxu_pimpl_head_p(h):
    return xa_str_in(h, "__xa_pimpl_meta", "__xa_pimpl_none")

# Tests whether a head names a default-method transport record or its refusal.
def xa_trxu_tdef_head_p(h):
    return xa_str_in(h, "__xa_tdef_meta", "__xa_tdef_none")

# Records the variant field types of a sibling ADT from its `__xa_data_meta` (`vf:` entries, as a local `data`
# declaration does): slot 3 names each variant's fields, slot 6 keeps their raw types under the slot 5 type
# parameters. Pass B then types a sibling's variant arguments and wraps its nullary `(C)` at an expected instance
# (`xa-trdyn-null-wrap`); the checker still proves the callee a generated constructor. No `acc:` entry is added: a
# sibling accessor's result is instantiated from its interface stub (`xa-trxu-xf-ty`), never read as an open `a`.
def xa_trxu_seed_vfields(f, tlow, ctx):
    vs = xa_nth_safe(3, f)
    raws = xa_nth_safe(6, f)
    tps = xa_nth_safe(5, f)
    if ((pairp(vs) is None) or
        (pairp(raws) is None) or
        (xa_asm_proper_list_p(tps) is None) or
        (xa_trxu_strs_p(tps) is None)):
        return ctx
    else:
        return xa_trxu_note_vfields(tlow, xa_trxu_meta_vdecls(vs, raws, None), xa_tr_low_list(tps, None), ctx)

# `vf:<variant>` field records of rebuilt sibling variant declarations `(C (field T) ...)`.
def xa_trxu_note_vfields(tlow, vds, tvs, ctx):
    if (vds is None):
        return ctx
    else:
        return xa_trxu_note_vfields(tlow, tail(vds), tvs, xa_trmp_note_fields(
            ("vf:" + string_downcase(str(head(head(vds))))),
            tlow,
            tvs,
            tail(head(vds)),
            ctx
        ))

# Variant declarations `(C (field T) ...)` rebuilt from a data meta's descriptors `("c" tag (field ...) ...)` and raw
# variants `("c" T ...)`, pairing them by name; a variant whose field names and types disagree in count is skipped.
def xa_trxu_meta_vdecls(vs, raws, acc):
    if ((pairp(vs) is None) or (pairp(raws) is None)):
        return reverse(acc)
    else:
        v = head(vs)
        r = head(raws)
        ok = (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        al_equal(xa_list_len(xa_nth_safe(2, v)), xa_list_len(tail(r)))
                                        if al_truthy(xa_asm_proper_list_p(tail(r)))
                                        else None
                                    )
                                    if al_truthy(xa_asm_proper_list_p(xa_nth_safe(2, v)))
                                    else None
                                )
                                if al_equal(head(v), head(r))
                                else None
                            )
                            if stringp(head(r))
                            else None
                        )
                        if pairp(r)
                        else None
                    )
                    if pairp(tail(v))
                    else None
                )
                if stringp(head(v))
                else None
            )
            if pairp(v)
            else None
        )
        return xa_trxu_meta_vdecls(tail(vs), tail(raws), (
            cons(cons(string_to_symbol(head(v)), xa_trxu_zip_fields(xa_nth_safe(2, v), tail(r), None)), acc)
            if al_truthy(ok)
            else acc
        ))

# `(name type)` field entries from parallel name and raw type lists.
def xa_trxu_zip_fields(ns, ts, acc):
    if ((ns is None) or (ts is None)):
        return reverse(acc)
    else:
        return xa_trxu_zip_fields(tail(ns), tail(ts), cons([head(ns), head(ts)], acc))

# Tests whether a metadata form is any Wave-T18E transport record.
def xa_trxu_meta_p(m):
    h = xa_mpat_hn(m)
    return al_or(xa_trxu_pimpl_head_p(h), lambda: xa_trxu_tdef_head_p(h))

# Lowercase names of the traits a unit declares at its top level (module flattening already ran).
def xa_trxu_own_traits(forms, acc):
    if (pairp(forms) is None):
        return reverse(acc)
    elif (pairp(head(forms)) and
        symbolp(head(head(forms))) and
        al_equal(xa_mpat_hn(head(forms)), "trait") and
        pairp(tail(head(forms))) and
        pairp(nth(1, head(forms))) and
        symbolp(head(nth(1, head(forms)))) and
        (not (head(nth(1, head(forms))) is None))):
        return xa_trxu_own_traits(tail(forms), cons(string_downcase(str(head(nth(1, head(forms))))), acc))
    else:
        return xa_trxu_own_traits(tail(forms), acc)

# Pass A result `(forms . ctx)` extended with one default-method template per defaulted method of every trait the
# unit declares, and the `" ?tdefs"` list `((trait method template) ...)` the template planner reads back.
def xa_trxu_pass_a_post(forms, r):
    ts = xa_trxu_own_traits(forms, None)
    if (ts is None):
        return r
    else:
        tr = xa_trxu_tdef_traits(ts, tail(r), None, None)
        if (head(tr) is None):
            return r
        else:
            return cons(xa_append_fast(head(r), head(tr)), xa_avl_put(" ?tdefs", tail(tr), tail(r)))

# Walks the declared traits: `(templates . infos)`.
def xa_trxu_tdef_traits(ts, ctx, defs, infos):
    if (ts is None):
        return cons(reverse(defs), reverse(infos))
    else:
        trec = xa_trmp_trec(head(ts), ctx)
        r = (
            cons(defs, infos)
            if (trec is None)
            else xa_trxu_tdef_methods(nth(2, trec), head(ts), trec, defs, infos)
        )
        return xa_trxu_tdef_traits(tail(ts), ctx, head(r), tail(r))

# Adds the template of each defaulted method record of one trait.
def xa_trxu_tdef_methods(recs, tlow, trec, defs, infos):
    if (recs is None):
        return cons(defs, infos)
    elif (xa_nth_safe(7, head(recs)) is None):
        return xa_trxu_tdef_methods(tail(recs), tlow, trec, defs, infos)
    else:
        m = xa_tr_base_name(nth(0, head(recs)))
        nm = xa_trxu_tdef_name(tlow, m)
        return xa_trxu_tdef_methods(tail(recs), tlow, trec, cons(xa_trxu_tdef_def(nm, tlow, trec, head(recs)), defs), cons([tlow, m, nm], infos))

# The default-method template of one method record: a constrained generic over the trait's own parameters (`(a T)`
# for one parameter, `a b :where (T a b)` for several or when the trait declares effect parameters, which then
# follow its type parameters, `a !e :where (T a !e)`, as rule 10 requires), with the method's parameters, return
# type, capability clause, `requires`/`ensures` clauses and body exactly as the trait declares them.
def xa_trxu_tdef_def(nm, tlow, trec, mrec):
    tps = xa_trmp_trec_tps(trec)
    eps = xa_tref_trec_eps(trec)
    vs = xa_append_fast(xa_mac_strs_to_syms(tps, None), xa_mac_strs_to_syms(eps, None))
    hdr = (
        [string_to_symbol(nm), [string_to_symbol(head(tps)), string_to_symbol(tlow)]]
        if ((tail(tps) is None) and (eps is None))
        else xa_append_fast(
            cons(string_to_symbol(nm), vs),
            [string_to_symbol(":where"), cons(string_to_symbol(tlow), vs)]
        )
    )
    ps = xa_tr_default_params(nth(2, mrec), None, None, None)
    cap = xa_tr_default_caps(nth(4, mrec))
    body = xa_append_fast(xa_tr_carry_ctrs(xa_nth_safe(6, mrec), None, None), nth(7, mrec))
    tail_2 = (body if (cap is None) else cons(cap, body))
    return cons(sym("defun"), cons(hdr, cons(ps, cons(sym("->"), cons(nth(3, mrec), tail_2)))))

# Drops the default-method templates from a unit's forms before its own Pass B: they exist only to be published
# (and planned), never compiled or checked in the declaring unit, whose impls inherit defaults through Pass A.
def xa_trxu_drop_tdefs(forms, acc):
    if (forms is None):
        return reverse(acc)
    elif al_truthy(xa_trxu_tdef_name_p(xa_tgx_def_name(xa_tgx_unwrap(head(forms))))):
        return xa_trxu_drop_tdefs(tail(forms), acc)
    else:
        return xa_trxu_drop_tdefs(tail(forms), cons(head(forms), acc))

# Tests whether any form of a list is a default-method template.
def xa_trxu_has_tdefs_p(forms):
    if (forms is None):
        return None
    elif al_truthy(xa_trxu_tdef_name_p(xa_tgx_def_name(xa_tgx_unwrap(head(forms))))):
        return True
    else:
        return xa_trxu_has_tdefs_p(tail(forms))

# Forms without default-method templates, sharing the input list when it holds none.
def xa_trxu_strip_tdefs(forms):
    if al_truthy(xa_trxu_has_tdefs_p(forms)):
        return xa_trxu_drop_tdefs(forms, None)
    else:
        return forms

# Cheap gate extension of `xa-tgx-maybe-p`: a parameterized impl or a trait with a default method may need
# publishing.
def xa_trxu_maybe_form_p(hn, f):
    if al_equal(hn, "impl"):
        return xa_tr_pimpl_form_p(f)
    elif al_equal(hn, "trait"):
        return xa_trxu_any_dmethod_p(tail(tail(f)))
    else:
        return None

# Tests whether a trait body holds a default method entry.
def xa_trxu_any_dmethod_p(ms):
    if (pairp(ms) is None):
        return None
    elif al_truthy(xa_tr_dmethod_p(head(ms))):
        return True
    else:
        return xa_trxu_any_dmethod_p(tail(ms))

# Every `__xat_bimpl_` and `__xat_tdef_` template of an expanded unit, by name.
def xa_trxu_spec_table(forms, acc):
    if (pairp(forms) is None):
        return acc
    else:
        f = xa_tgx_unwrap(head(forms))
        nm = xa_tgx_def_name(f)
        return xa_trxu_spec_table(tail(forms), (
            xa_avl_put(nm, f, acc)
            if (al_truthy(nm) and (al_truthy(xa_tr_bimpl_name_p(nm)) or al_truthy(xa_trxu_tdef_name_p(nm))))
            else acc
        ))

# The parameterized impls the unit lowered itself, `((trait comp targets ivars) ...)`: Wave-T15 records with a
# mangled component (seeded ones have none) and Wave-T11 `p:` records of single-parameter traits.
def xa_trxu_local_pimpls(ks, ctx, acc):
    if (ks is None):
        return reverse(acc)
    else:
        k = head(ks)
        return xa_trxu_local_pimpls(tail(ks), ctx, (xa_trxu_pp_recs(al_sub(k, 3, al_len(k)), tail(xa_avl_get(k, ctx)), acc) if ((al_len(k) > 3) and al_equal(al_sub(k, 0, 3), "pp:")) else (xa_trxu_p_rec(k, tail(xa_avl_get(k, ctx)), ctx, acc) if ((al_len(k) > 2) and al_equal(al_sub(k, 0, 2), "p:")) else acc)))

# Adds the local records of one `pp:` entry.
def xa_trxu_pp_recs(tlow, recs, acc):
    if (pairp(recs) is None):
        return acc
    elif stringp(nth(4, head(recs))):
        return xa_trxu_pp_recs(tlow, tail(recs), cons([tlow, nth(4, head(recs)), nth(5, head(recs)), nth(1, head(recs))], acc))
    else:
        return xa_trxu_pp_recs(tlow, tail(recs), acc)

# Adds one Wave-T11 `p:<xa-tr-k2 trait ctor>` record (a Wave-T15 trait's `p:` twin of a `pp:` record is skipped).
def xa_trxu_p_rec(k, rec, ctx, acc):
    parts = xa_tr_k2_split(k, 2)
    tlow = ("" if (parts is None) else head(parts))
    trec = xa_trmp_trec(tlow, ctx)
    if ((parts is None) or
        (trec is None) or
        al_truthy(xa_trmp_mp_trec_p(trec)) or
        (pairp(nth(2, rec)) is None)):
        return acc
    else:
        return cons([tlow, xa_tr_zenc(tail(parts)), [nth(2, rec)], nth(0, rec)], acc)

# Lowercase, list-shaped impl variables `(("a" "ord") ...)` of a `((name . traits) ...)` declaration.
def xa_trxu_pub_ivars(ivs, acc):
    if (pairp(ivs) is None):
        return reverse(acc)
    else:
        return xa_trxu_pub_ivars(tail(ivs), cons(cons(string_downcase(head(head(ivs))), xa_tr_low_list(tail(head(ivs)), None)), acc))

# Looks up the templates of a list of names, skipping absent ones.
def xa_trxu_pick_defs(names, stab, acc):
    if (names is None):
        return reverse(acc)
    else:
        hit = xa_avl_get(head(names), stab)
        return xa_trxu_pick_defs(tail(names), stab, (acc if (hit is None) else cons(tail(hit), acc)))

# Method template names of one parameterized impl: one per method of its trait.
def xa_trxu_bimpl_names(recs, tlow, comp, acc):
    if (recs is None):
        return reverse(acc)
    else:
        return xa_trxu_bimpl_names(tail(recs), tlow, comp, cons(xa_tr_bimpl_name(tlow, comp, nth(0, head(recs))), acc))

# Template closure of several root templates: `(templates . functions)` as `xa-tgx-closure` returns it.
def xa_trxu_roots_closure(defs, dtab, work, fs):
    if (defs is None):
        return xa_tgx_closure(work, dtab, None, fs)
    else:
        r = xa_tgx_classify(xa_tgx_def_syms(head(defs)), "", dtab, work, fs)
        return xa_trxu_roots_closure(tail(defs), dtab, head(r), tail(r))

# Link list of a group of templates: one entry per ordinary unit function any of their bodies names.
def xa_trxu_group_links(defs, dtab, privmap):
    return xa_tgx_links(
        xa_avl_keys_stk([xa_tgx_syms(xa_std_undeco_rev(defs, None), None)], None),
        "",
        dtab,
        privmap,
        None
    )

# Sorted union of the free references of a group of templates.
def xa_trxu_group_frees(defs, dtab, acc):
    if (defs is None):
        return xa_avl_keys_stk([acc], None)
    else:
        return xa_trxu_group_frees(tail(defs), dtab, xa_str_list_to_avl(xa_tgx_frees(head(defs), dtab), acc))

# Plans the parameterized impls of a unit: `(records templates functions)`, the transport (or refusal) records and
# the template and function sets grown by the closures of the published ones.
def xa_trxu_plan_pimpls(pis, stab, dtab, privmap, ctx, ts, fs, acc):
    if (pis is None):
        return [reverse(acc), ts, fs]
    else:
        pi = head(pis)
        trec = xa_trmp_trec(nth(0, pi), ctx)
        names = (None if (trec is None) else xa_trxu_bimpl_names(nth(2, trec), nth(0, pi), nth(1, pi), None))
        defs = xa_trxu_pick_defs(names, stab, None)
        if (defs is None):
            return xa_trxu_plan_pimpls(tail(pis), stab, dtab, privmap, ctx, ts, fs, acc)
        else:
            c = xa_trxu_roots_closure(defs, dtab, None, None)
            fks = xa_avl_keys_stk([tail(c)], None)
            nk = xa_tgx_first_unlinkable(fks, dtab, privmap)
            own = xa_avl_get(("io:" + head(names)), ctx)
            return xa_trxu_plan_pimpls(tail(pis), stab, dtab, privmap, ctx, (xa_str_list_to_avl(xa_avl_keys_stk([head(c)], None), ts) if (nk is None) else ts), (xa_str_list_to_avl(fks, fs) if (nk is None) else fs), cons(
                ([sym("__xa_pimpl_none"), nth(0, pi), nth(1, pi), "its target types have no transportable shape"] if (xa_trxu_pimpl_shape_ok_p(nth(1, pi), nth(2, pi), nth(3, pi)) is None) else ([
                    sym("__xa_pimpl_meta"),
                    nth(0, pi),
                    nth(1, pi),
                    nth(2, pi),
                    xa_trxu_pub_ivars(nth(3, pi), None),
                    ("" if (own is None) else tail(own)),
                    defs,
                    xa_trxu_group_links(defs, dtab, privmap),
                    xa_trxu_group_frees(defs, dtab, None)
                ] if (nk is None) else [sym("__xa_pimpl_none"), nth(0, pi), nth(1, pi), xa_trxu_refusal(nk)])),
                acc
            ))

# Reason a template cannot be published: the first function of its closure no sibling unit can link.
def xa_trxu_refusal(nk):
    return ("it calls " + (nk + ", which no sibling unit can link (a private top-level helper, or a variadic or effect-polymorphic one)"))

# Plans the default-method templates of a unit (`" ?tdefs"` infos): `(records templates functions)`.
def xa_trxu_plan_tdefs(tds, stab, dtab, privmap, ts, fs, acc):
    if (tds is None):
        return [reverse(acc), ts, fs]
    else:
        td = head(tds)
        hit = xa_avl_get(nth(2, td), stab)
        if (hit is None):
            return xa_trxu_plan_tdefs(tail(tds), stab, dtab, privmap, ts, fs, acc)
        else:
            defs = [tail(hit)]
            c = xa_trxu_roots_closure(defs, dtab, None, None)
            fks = xa_avl_keys_stk([tail(c)], None)
            nk = xa_tgx_first_unlinkable(fks, dtab, privmap)
            own = xa_tr_name_mod(nth(0, td))
            return xa_trxu_plan_tdefs(tail(tds), stab, dtab, privmap, (xa_str_list_to_avl(xa_avl_keys_stk([head(c)], None), ts) if (nk is None) else ts), (xa_str_list_to_avl(fks, fs) if (nk is None) else fs), cons(
                (
                    [
                        sym("__xa_tdef_meta"),
                        nth(0, td),
                        nth(1, td),
                        ("" if (own is None) else own),
                        tail(hit),
                        xa_trxu_group_links(defs, dtab, privmap),
                        xa_trxu_group_frees(defs, dtab, None)
                    ]
                    if (nk is None)
                    else [sym("__xa_tdef_none"), nth(0, td), nth(1, td), xa_trxu_refusal(nk)]
                ),
                acc
            ))

# Wave-T18E part of `xa-tgx-plan`: `(records templates functions)` for the unit's parameterized impls and default
# methods, given the Wave-T14 template and function sets `ts` / `fs` (AVL name sets) it extends.
def xa_trxu_plan_xu(forms, dtab, privmap, ctx, ts, fs):
    if (ctx is None):
        return [None, ts, fs]
    else:
        stab = xa_trxu_spec_table(forms, None)
        pis = (None if (stab is None) else xa_trxu_local_pimpls(xa_avl_keys_stk([ctx], None), ctx, None))
        r1 = xa_trxu_plan_pimpls(pis, stab, dtab, privmap, ctx, ts, fs, None)
        tdh = xa_avl_get(" ?tdefs", ctx)
        r2 = xa_trxu_plan_tdefs((None if ((tdh is None) or (stab is None)) else tail(tdh)), stab, dtab, privmap, nth(1, r1), nth(2, r1), None)
        return [xa_append_fast(nth(0, r1), nth(0, r2)), nth(1, r2), nth(2, r2)]

# Seeds one sibling default-method record into Pass A's trait table: `td:<trait>|<method>` -> `(template owner)`,
# or for a refusal `tdn:<trait>|<method>` -> reason, read by `xa-trxu-inherit-x`.
def xa_trxu_seed_tdef(f, ctx):
    k = xa_tr_k2(nth(1, f), nth(2, f))
    if al_equal(xa_mpat_hn(f), "__xa_tdef_meta"):
        return xa_avl_put(("td:" + k), [xa_trxu_tdef_name(nth(1, f), nth(2, f)), nth(3, f)], ctx)
    else:
        return xa_avl_put(("tdn:" + k), nth(3, f), ctx)

# Inherited definition of a defaulted method an impl omits, when its trait comes from a sibling unit: a forwarding
# helper under the impl helper name whose body calls the sibling's published default template with the method's
# own parameters, so Pass B instantiates the template at the impl's types and every instance is checked like local
# code. A refused default and a defaulted method no record covers are errors.
def xa_trxu_inherit_x(mrec, tlow, tp, tdisp, tycomp, tydisp, tysym, hps, ctx):
    k = xa_tr_k2(tlow, xa_tr_base_name(nth(0, mrec)))
    hit = xa_avl_get(("td:" + k), ctx)
    nh = (xa_avl_get(("tdn:" + k), ctx) if (hit is None) else None)
    if al_truthy(hit):
        return xa_tr_default_def(xa_trxu_fwd_mrec(mrec, nth(0, tail(hit))), tlow, tp, tycomp, tysym, hps, ctx)
    elif al_truthy(nh):
        raise RuntimeError(("Impl error: default method " + (nth(1, mrec) + (" of trait " + (tdisp + (" cannot be inherited from its separately compiled unit: " + (tail(nh) + "; define it in this impl")))))))
    else:
        raise RuntimeError(("Impl error: impl of trait " + (tdisp + (" for " + (tydisp + (" is missing method " + nth(1, mrec)))))))

# A method record whose default body is one call of the published template with the method's parameters.
def xa_trxu_fwd_mrec(mrec, tname):
    return [
        nth(0, mrec),
        nth(1, mrec),
        nth(2, mrec),
        nth(3, mrec),
        nth(4, mrec),
        nth(5, mrec),
        None,
        [cons(string_to_symbol(tname), xa_trxu_param_syms(nth(2, mrec), None))]
    ]

# Parameter name symbols of a `(name . type)` list.
def xa_trxu_param_syms(ps, acc):
    if (pairp(ps) is None):
        return reverse(acc)
    else:
        return xa_trxu_param_syms(tail(ps), cons(string_to_symbol(head(head(ps))), acc))

# Tests whether a defaulted method of a seeded trait is covered by a sibling default-method record.
def xa_trxu_tdef_known_p(tlow, m, ctx):
    return xa_sb_has_p(("td:" + xa_tr_k2(tlow, xa_tr_base_name(m))), ctx)

# Rewrites a list of Wave-T14/T18E records into the Wave-T14 import shape `(__xa_tgen_meta <name> t <def> <links>
# <frees>)`, one per transported template (the link list rides on a group's first template); refusals are dropped
# (Pass B seeding turns them into diagnostics) and Wave-T14 records pass through.
def xa_trxu_norm_recs(recs, acc):
    if (recs is None):
        return reverse(acc)
    else:
        r = head(recs)
        h = xa_mpat_hn(r)
        return xa_trxu_norm_recs(tail(recs), (xa_trxu_norm_defs(nth(6, r), nth(7, r), nth(8, r), acc) if al_equal(h, "__xa_pimpl_meta") else (cons(
            [sym("__xa_tgen_meta"), xa_tgx_def_name(nth(4, r)), True, nth(4, r), nth(5, r), nth(6, r)],
            acc
        ) if al_equal(h, "__xa_tdef_meta") else (acc if (al_equal(h, "__xa_pimpl_none") or al_equal(h, "__xa_tdef_none")) else cons(r, acc)))))

# One import-shape record per template of a group.
def xa_trxu_norm_defs(defs, links, frees, acc):
    if (pairp(defs) is None):
        return acc
    else:
        return xa_trxu_norm_defs(tail(defs), None, frees, cons([sym("__xa_tgen_meta"), xa_tgx_def_name(head(defs)), True, head(defs), links, frees], acc))

# Pass B trait table extended with a sibling's transported impls and defaults: each parameterized impl becomes
# instantiable here (a Wave-T11 `p:` record, or the mangled component of the seeded Wave-T15 `pp:` record), its
# refusal is kept for the diagnostic, and every transported template records its owning module (`io:`), so the
# instances it yields keep that module's privacy.
def xa_trxu_seed_b(recs, ctx):
    if (recs is None):
        return ctx
    else:
        r = head(recs)
        h = xa_mpat_hn(r)
        return xa_trxu_seed_b(tail(recs), (xa_trxu_owners(nth(6, r), nth(5, r), xa_trxu_seed_pimpl(r, ctx)) if al_equal(h, "__xa_pimpl_meta") else (xa_avl_put(("pn:" + xa_tr_k2(nth(1, r), nth(2, r))), nth(3, r), ctx) if al_equal(h, "__xa_pimpl_none") else (xa_avl_put(("io:" + xa_tgx_def_name(nth(4, r))), nth(3, r), ctx) if (al_equal(h, "__xa_tdef_meta") and (al_len(nth(3, r)) > 0)) else ctx))))

# Records the owning module of each template of a group (none for a top-level impl).
def xa_trxu_owners(defs, own, ctx):
    if ((pairp(defs) is None) or al_equal(own, "")):
        return ctx
    else:
        return xa_trxu_owners(tail(defs), own, xa_avl_put(("io:" + xa_tgx_def_name(head(defs))), own, ctx))

# Makes one sibling parameterized impl instantiable here.
def xa_trxu_seed_pimpl(r, ctx):
    tlow = nth(1, r)
    trec = xa_trmp_trec(tlow, ctx)
    if (trec is None):
        return ctx
    elif al_truthy(xa_trmp_mp_trec_p(trec)):
        return xa_trxu_seed_pp(tlow, r, ctx)
    else:
        return xa_trxu_seed_p1(tlow, nth(3, r), nth(4, r), ctx)

# Wave-T11 path: registers `p:<trait>|<ctor>` exactly as `xa-tr-lower-pimpl` would for a local impl.
def xa_trxu_seed_p1(tlow, targets, ivars, ctx):
    tysym = head(targets)
    chead = xa_tr_ty_head(tysym)
    pkey = ("p:" + xa_tr_k2(tlow, ("" if (chead is None) else chead)))
    if ((chead is None) or
        (pairp(tysym) is None) or
        (xa_trxu_sym_list_p(tail(tysym)) is None) or
        (al_equal(xa_list_len(tail(tysym)), xa_list_len(ivars)) is None)):
        raise RuntimeError(("Impl error: malformed parameterized impl record of trait " + tlow))
    elif al_truthy(xa_sb_has_p(pkey, ctx)):
        raise RuntimeError(("Impl error: overlapping impls of trait " + (tlow + (" for " + (xa_tr_ty_show(tysym) + " and for an impl of the same constructor in a separately compiled unit")))))
    else:
        return xa_avl_put(pkey, [ivars, xa_tr_lows(tail(tysym), None), tysym, xa_tr_ty_show(tysym)], ctx)

# Tests whether a list holds only non-nil symbols.
def xa_trxu_sym_list_p(xs):
    if (xs is None):
        return True
    elif (pairp(xs) and symbolp(head(xs)) and (not (head(xs) is None))):
        return xa_trxu_sym_list_p(tail(xs))
    else:
        return None

# Wave-T15 path: the seeded `pp:` record whose patterns mangle to the transport's component gets that component
# (making it instantiable) and is re-registered through `xa-trmp-reg-pimpl`, so a single-parameter trait gets its `p:`
# twin. A trait this unit declares itself seeds no sibling impl records (they are read before its own traits), so the
# transport is left unused there. For a sibling trait, a pure impl its unit published as the 5-slot Wave-T11 record
# seeds its record from the transport (`xa-trxu-seed-pp-old`); a transport without any impl record is malformed.
def xa_trxu_seed_pp(tlow, r, ctx):
    comp = nth(2, r)
    old = xa_avl_get(("pp:" + tlow), ctx)
    sp = xa_trxu_split_pp((None if (old is None) else tail(old)), comp, None, None)
    ifm = xa_avl_get(" ?ifm", ctx)
    ms = (None if (ifm is None) else tail(ifm))
    if ((head(sp) is None) and (xa_trxu_find_trait_meta(tlow, ms) is None)):
        return ctx
    elif ((head(sp) is None) and
        al_truthy(xa_trxu_find_old_pimpl(tlow, xa_tr_bimpl_chead(head(nth(3, r))), ms))):
        return xa_trxu_seed_pp_old(tlow, r, ctx)
    elif (head(sp) is None):
        raise RuntimeError(("Impl error: parameterized impl record of trait " + (tlow + " has no matching impl record")))
    else:
        rec = head(sp)
        return xa_trmp_reg_pimpl(
            [tlow, tlow, nth(0, rec), nth(5, rec), nth(2, rec), nth(1, rec), nth(3, rec), comp],
            xa_avl_put(("pp:" + tlow), tail(sp), ctx)
        )

# The 5-slot Wave-T11 `__xa_impl_meta` record a sibling published for a parameterized impl of `tlow` at the
# constructor `chead`, among interface metas, or nil.
def xa_trxu_find_old_pimpl(tlow, chead, ifm):
    if ((chead is None) or (pairp(ifm) is None)):
        return None
    elif (al_equal(xa_mpat_hn(head(ifm)), "__xa_impl_meta") and
        al_equal(xa_list_len(head(ifm)), 5) and
        al_equal(nth(1, head(ifm)), tlow) and
        al_equal(nth(2, head(ifm)), chead)):
        return head(ifm)
    else:
        return xa_trxu_find_old_pimpl(tlow, chead, tail(ifm))

# Seeds the `pp:` record of a sibling's pure parameterized impl of a Wave-T15 trait, which its unit, not seeing the
# trait, published as the effect-free 5-slot Wave-T11 record that `xa-tr-seed-impl` skips (`xa-trmp-seed-note-old`
# covers the concrete case): the transport's one target `(C v ...)`, whose arguments must be exactly its impl
# variables, becomes the `(k c v ...)` pattern a local impl yields, instantiable at the transport's component and
# joined to the overlap check. No `pe:` record is written, so `xa-tref-inst-effs` reads every instance as pure.
def xa_trxu_seed_pp_old(tlow, r, ctx):
    targets = nth(3, r)
    ty = head(targets)
    ivars = nth(4, r)
    vs = (xa_tr_lows(tail(ty), None) if pairp(ty) else None)
    pats = [cons(sym("k"), cons(xa_tr_bimpl_chead(ty), vs))]
    tydisp = xa_tr_ty_show(ty)
    if (pairp(tail(targets)) or
        (vs is None) or
        (xa_trxu_sym_list_p(tail(ty)) is None) or
        (al_equal(xa_list_len(vs), xa_list_len(ivars)) is None) or
        (xa_trmp_all_in_p(xa_tr_binder_syms(ivars, None), vs) is None) or
        (al_equal(xa_trmp_patterns_comp(pats, None), nth(2, r)) is None)):
        raise RuntimeError(("Impl error: malformed parameterized impl record of trait " + tlow))
    else:
        _ov = xa_trmp_chk_overlap(pats, tydisp, tlow, xa_trmp_ip_of(tlow, ctx))
        return xa_trmp_reg_pimpl(
            [tlow, tlow, pats, targets, tydisp, ivars, None, nth(2, r)],
            xa_trmp_note_ip(tlow, pats, tydisp, ctx)
        )

# Splits a `pp:` list into `(matching-seeded-record . others)`.
def xa_trxu_split_pp(recs, comp, hit, acc):
    if (pairp(recs) is None):
        return cons(hit, reverse(acc))
    elif ((hit is None) and
        (nth(4, head(recs)) is None) and
        al_equal(xa_trmp_patterns_comp(nth(0, head(recs)), None), comp)):
        return xa_trxu_split_pp(tail(recs), comp, head(recs), acc)
    else:
        return xa_trxu_split_pp(tail(recs), comp, hit, cons(head(recs), acc))

# The refusal reason a sibling recorded for its parameterized impl of a trait at a component, or nil.
def xa_trxu_pimpl_refusal(tlow, comp, ctx):
    h = xa_avl_get(("pn:" + xa_tr_k2(tlow, comp)), ctx)
    if (h is None):
        return None
    else:
        return tail(h)

# Error for an instantiation of a sibling parameterized impl its unit could not publish.
def xa_trxu_refused(tdisp, tydisp, reason):
    raise RuntimeError(("Type error: " + (tdisp + (" " + (tydisp + (" from a separately compiled unit cannot be instantiated across units: " + reason))))))

# Owning module of a transported default-method template (Pass B worklist owner), or nil.
def xa_trxu_gen_owner(hn, ctx):
    if al_truthy(xa_trxu_tdef_name_p(hn)):
        h = xa_avl_get(("io:" + hn), ctx)
        if (h is None):
            return None
        else:
            return tail(h)
    else:
        return None

# Validates a published trait name: a non-empty lowercase string, a plain or `mod/name` name outside `__xat_`.
def xa_trxu_tname_p(s):
    return (
        (
            (
                (al_bool((xa_tr_reserved_name_p(s) is None)) if al_truthy(xa_tr_qual_name_ok_p(s)) else None)
                if al_equal(s, string_downcase(s))
                else None
            )
            if (al_len(s) > 0)
            else None
        )
        if stringp(s)
        else None
    )

# Validates a mangled component: a non-empty string of lowercase letters, digits and `_`.
def xa_trxu_comp_p(s):
    return ((xa_trxu_comp_loop(s, 0, al_len(s)) if (al_len(s) > 0) else None) if stringp(s) else None)

# Byte loop of `xa-trxu-comp-p`.
def xa_trxu_comp_loop(s, i, n):
    if (i >= n):
        return True
    elif (al_truthy(xa_tr_mangle_ok_p(al_at(s, i))) or al_equal(al_at(s, i), 95)):
        return xa_trxu_comp_loop(s, (i + 1), n)
    else:
        return None

# Validates an owner slot: "" or a valid module name.
def xa_trxu_owner_p(s):
    return ((True if al_equal(s, "") else xa_mod_valid_name_p(s)) if stringp(s) else None)

# Validates the impl variable slot: proper lists of non-empty lowercase strings, distinct variable names without a
# module qualifier, each constraint a valid trait name.
def xa_trxu_ivars_p(es, seen):
    if (es is None):
        return True
    elif (pairp(es) is None):
        return None
    elif (pairp(head(es)) and
        al_truthy(xa_asm_proper_list_p(head(es))) and
        al_truthy(xa_trxu_strs_p(head(es))) and
        al_truthy(xa_trxu_meth_p(head(head(es)))) and
        al_truthy(xa_trxu_tnames_p(tail(head(es)))) and
        (xa_sb_has_p(head(head(es)), seen) is None)):
        return xa_trxu_ivars_p(tail(es), xa_avl_put(head(head(es)), True, seen))
    else:
        return None

# Tests whether a proper list holds only non-empty lowercase strings.
def xa_trxu_strs_p(xs):
    if (xs is None):
        return True
    elif (pairp(xs) and
        stringp(head(xs)) and
        (al_len(head(xs)) > 0) and
        al_equal(head(xs), string_downcase(head(xs)))):
        return xa_trxu_strs_p(tail(xs))
    else:
        return None

# Validates the target slot: a non-empty proper list of type expressions.
def xa_trxu_targets_p(ts):
    return (
        (xa_trmp_tgx_tyx_p([ts]) if al_truthy(xa_asm_proper_list_p(ts)) else None)
        if pairp(ts)
        else None
    )

# Validates one parameterized-impl method template: a proper definition whose header names a template of this
# impl (`__xat_bimpl_<trait>_<comp>_<m>`) over valid generic parameters, with proper parameters and a body.
def xa_trxu_bdef_p(f, pfx):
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
                                                        (xa_tgx_has_body_p(tail(tail(tail(f)))) if al_truthy(xa_asm_proper_list_p(nth(2, f))) else None)
                                                        if al_truthy(xa_tgx_valid_tps_p(tail(nth(1, f))))
                                                        else None
                                                    )
                                                    if pairp(tail(nth(1, f)))
                                                    else None
                                                )
                                                if al_truthy((
                                                    lambda nm:
                                                        (
                                                            (
                                                                xa_trxu_comp_p(al_sub(nm, al_len(pfx), al_len(nm)))
                                                                if al_equal(al_sub(nm, 0, al_len(pfx)), pfx)
                                                                else None
                                                            )
                                                            if (al_len(nm) > al_len(pfx))
                                                            else None
                                                        )
                                                )(string_downcase(str(head(nth(1, f))))))
                                                else None
                                            )
                                            if (not (head(nth(1, f)) is None))
                                            else None
                                        )
                                        if symbolp(head(nth(1, f)))
                                        else None
                                    )
                                    if al_truthy(xa_asm_proper_list_p(nth(1, f)))
                                    else None
                                )
                                if pairp(nth(1, f))
                                else None
                            )
                            if al_truthy(xa_str_in(string_downcase(str(head(f))), "def", "def-", "defun", "defun-local"))
                            else None
                        )
                        if (not (head(f) is None))
                        else None
                    )
                    if symbolp(head(f))
                    else None
                )
                if (xa_list_len(f) >= 4)
                else None
            )
            if al_truthy(xa_asm_proper_list_p(f))
            else None
        )
        if pairp(f)
        else None
    )

# Validates every template of a group, with distinct names.
def xa_trxu_bdefs_p(ds, pfx, seen):
    if (ds is None):
        return True
    elif (pairp(ds) is None):
        return None
    elif (al_truthy(xa_trxu_bdef_p(head(ds), pfx)) and
        (xa_sb_has_p(xa_tgx_def_name(head(ds)), seen) is None)):
        return xa_trxu_bdefs_p(tail(ds), pfx, xa_avl_put(xa_tgx_def_name(head(ds)), True, seen))
    else:
        return None

# Validates a transported group's link list: Wave-T14 entry shapes (`xa-tgx-valid-links-p` per entry, against the
# entry's own module), and a private entry only for a module-qualified function of the owning module.
def xa_trxu_links_p(ls, own):
    if (ls is None):
        return True
    elif (pairp(ls) is None):
        return None
    elif (pairp(head(ls)) and
        al_truthy(xa_asm_proper_list_p(head(ls))) and
        al_equal(xa_list_len(head(ls)), 6) and
        al_truthy(xa_tgx_valid_name_p(nth(0, head(ls)))) and
        al_truthy(xa_tgx_valid_links_p([head(ls)], xa_tr_name_mod(nth(0, head(ls))))) and
        (al_equal(nth(4, head(ls)), True) or
            ((al_len(own) > 0) and al_equal(xa_tr_name_mod(nth(0, head(ls))), own)))):
        return xa_trxu_links_p(tail(ls), own)
    else:
        return None

# Validates a sibling's Wave-T18E record before it may seed this unit (`xa-xao-chk-ifitems`): every slot well
# formed, and a transport's component exactly the one its targets mangle to, with every impl variable used in them
# and constrained only by valid trait names. The linker's `xal-xu-valid-p` applies the same rules to the record text
# (whose head spelling it also checks: this reader folds symbol case), and its `xal-xu-unit` ties each record to
# the unit that publishes the trait or impl.
def xa_trxu_valid_meta_p(m):
    h = xa_mpat_hn(m)
    return (
        (
            ((
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            (
                                                (
                                                    (xa_tgx_valid_frees_p(nth(8, m)) if al_truthy(xa_trxu_links_p(nth(7, m), nth(5, m))) else None)
                                                    if al_truthy(xa_trxu_bdefs_p(nth(6, m), xa_tr_bimpl_name(nth(1, m), nth(2, m), ""), None))
                                                    else None
                                                )
                                                if pairp(nth(6, m))
                                                else None
                                            )
                                            if al_equal(xa_trxu_targets_comp(nth(3, m), xa_tr_binder_syms(nth(4, m), None), None), nth(2, m))
                                            else None
                                        )
                                        if al_truthy(xa_trxu_ivars_in_p(nth(4, m), nth(3, m)))
                                        else None
                                    )
                                    if al_truthy(xa_trxu_owner_p(nth(5, m)))
                                    else None
                                )
                                if al_truthy(xa_trxu_ivars_p(nth(4, m), None))
                                else None
                            )
                            if al_truthy(xa_asm_proper_list_p(nth(4, m)))
                            else None
                        )
                        if al_truthy(xa_trxu_targets_p(nth(3, m)))
                        else None
                    )
                    if al_truthy(xa_trxu_comp_p(nth(2, m)))
                    else None
                )
                if al_equal(xa_list_len(m), 9)
                else None
            ) if al_equal(h, "__xa_pimpl_meta") else ((
                (
                    (
                        (
                            (
                                (xa_tgx_valid_frees_p(nth(6, m)) if al_truthy(xa_trxu_links_p(nth(5, m), nth(3, m))) else None)
                                if al_truthy(xa_tgx_valid_def_p(nth(4, m), xa_trxu_tdef_name(nth(1, m), nth(2, m))))
                                else None
                            )
                            if al_equal(nth(3, m), (lambda md: ("" if (md is None) else md))(xa_tr_name_mod(nth(1, m))))
                            else None
                        )
                        if al_truthy(xa_trxu_owner_p(nth(3, m)))
                        else None
                    )
                    if al_truthy(xa_trxu_meth_p(nth(2, m)))
                    else None
                )
                if al_equal(xa_list_len(m), 7)
                else None
            ) if al_equal(h, "__xa_tdef_meta") else ((
                (
                    (stringp(nth(3, m)) and al_bool((al_len(nth(3, m)) > 0)))
                    if al_truthy(xa_trxu_comp_p(nth(2, m)))
                    else None
                )
                if al_equal(xa_list_len(m), 4)
                else None
            ) if al_equal(h, "__xa_pimpl_none") else ((
                (
                    (stringp(nth(3, m)) and al_bool((al_len(nth(3, m)) > 0)))
                    if al_truthy(xa_trxu_meth_p(nth(2, m)))
                    else None
                )
                if al_equal(xa_list_len(m), 4)
                else None
            ) if al_equal(h, "__xa_tdef_none") else None))))
            if al_truthy(xa_trxu_tname_p(nth(1, m)))
            else None
        )
        if al_truthy(xa_asm_proper_list_p(m))
        else None
    )

# Validates a published default-method name: a non-empty lowercase base name outside `__xat_`.
def xa_trxu_meth_p(s):
    return (
        stringp(s) and
        (
            al_bool((al_len(s) > 0)) and
            (
                al_equal(s, string_downcase(s)) and
                (al_bool((string_find(s, "/", 0) < 0)) and al_bool((xa_tr_reserved_name_p(s) is None)))
            )
        )
    )

# Interface `def`s of a unit's impls extended with one `def` per default method a concrete impl inherits that no
# earlier pass published: from a trait the unit declares itself (a single-parameter trait; `xa-trmp-inh-defs`
# covers the Wave-T15 impls) or from a sibling trait whose default the sibling published (`__xa_tdef_meta` in
# `ifm`), so a third unit calling the inherited method links against a published `S` stub.
def xa_trxu_iface_inh(forms, ifm, defs):
    return xa_trxu_inh_walk(forms, forms, ifm, defs)

# Walk of `xa-trxu-iface-inh`.
def xa_trxu_inh_walk(fs, forms, ifm, acc):
    if (pairp(fs) is None):
        return acc
    else:
        f = head(fs)
        ok = (al_bool((xa_trmp_pimpl_form_p(f) is None)) if al_truthy(xa_trm_impl_form_p(f)) else None)
        h = (xa_trmp_impl_hdr(f) if al_truthy(ok) else None)
        tlow = (
            string_downcase(str(head(h)))
            if (pairp(h) and symbolp(head(h)) and (not (head(h) is None)) and pairp(tail(h)))
            else None
        )
        tf = (None if (tlow is None) else xa_trmp_find_trait_form(tlow, forms))
        return xa_trxu_inh_walk(tail(fs), forms, ifm, (acc if (tlow is None) else ((
            acc
            if al_truthy(xa_trmp_iface_mp_impl_p(f))
            else xa_append_fast(acc, xa_trmp_inh_stubs(f, h, tf))
        ) if al_truthy(tf) else xa_append_fast(acc, xa_trxu_xinh_stubs(f, h, tlow, ifm)))))

# The sibling trait record of `tlow` among interface metas, or nil.
def xa_trxu_find_trait_meta(tlow, ifm):
    if (pairp(ifm) is None):
        return None
    elif (al_truthy(xa_str_in(xa_mpat_hn(head(ifm)), "__xa_trait_meta", "__xa_trait_meta2")) and
        al_equal(nth(1, head(ifm)), tlow)):
        return head(ifm)
    else:
        return xa_trxu_find_trait_meta(tlow, tail(ifm))

# Method names whose defaults a sibling published for `tlow`.
def xa_trxu_tdef_methods_of(tlow, ifm, acc):
    if (pairp(ifm) is None):
        return acc
    elif (al_equal(xa_mpat_hn(head(ifm)), "__xa_tdef_meta") and al_equal(nth(1, head(ifm)), tlow)):
        return xa_trxu_tdef_methods_of(tlow, tail(ifm), cons(nth(2, head(ifm)), acc))
    else:
        return xa_trxu_tdef_methods_of(tlow, tail(ifm), acc)

# Stubs of the sibling defaults one concrete impl inherits: the trait's method signature with its parameters
# instantiated at the impl's targets and its projections at the impl's associated type bindings. An impl whose
# targets are not all named types is invalid (its compile reports why), so it publishes none.
def xa_trxu_xinh_stubs(f, h, tlow, ifm):
    tm = (xa_trxu_find_trait_meta(tlow, ifm) if al_truthy(xa_trxu_sym_list_p(tail(h))) else None)
    dms = (None if (tm is None) else xa_trxu_tdef_methods_of(tlow, ifm, None))
    if (dms is None):
        return None
    else:
        mp = al_equal(xa_mpat_hn(tm), "__xa_trait_meta2")
        tps = (nth(3, tm) if al_truthy(mp) else [nth(3, tm)])
        env = xa_tr_bind_ty_args(xa_tr_low_list(tps, None), tail(h), None)
        body = tail(tail(f))
        bm = xa_trmp_iface_binds(head(xa_trmp_split_assocs(body, None, None)), None)
        comp = (xa_trmp_tuple_comp(tail(h), None) if al_truthy(mp) else xa_tr_zenc(xa_tr_tyname(nth(1, h))))
        have = xa_trmp_iface_methods(body, tlow, comp, None, None)
        sg = xa_trxu_xinh_sigma(f, (xa_nth_safe(8, tm) if al_truthy(mp) else None))
        if (comp is None):
            return None
        else:
            return xa_trxu_xinh_loop(nth(4, tm), dms, have, tlow, comp, env, bm, sg, None)

# Effect substitution of the inherited stubs of a concrete impl: each effect parameter of the trait's meta2 `:eff`
# slot `s` bound to the impl's effect argument (pure when omitted), or nil for a trait without effect parameters.
def xa_trxu_xinh_sigma(f, s):
    return xa_trxu_impl_sigma(f, (nth(1, s) if pairp(s) else None))

# Effect substitution of a concrete impl `f` of a trait with the effect parameters `eps` (`"!e"` strings in header
# order), read from the impl form alone: the substitution `xa-tref-impl-eff` builds in Pass A, nil without any.
def xa_trxu_impl_sigma(f, eps):
    if pairp(eps):
        return xa_tref_mk_sigma(
            eps,
            xa_tref_pad(xa_tref_meta_sets(xa_tref_impl_effargs(f), None), xa_list_len(eps), None),
            None
        )
    else:
        return None

# One stub per published default method the impl does not define.
def xa_trxu_xinh_loop(ms, dms, have, tlow, comp, env, bm, sg, acc):
    if (pairp(ms) is None):
        return reverse(acc)
    else:
        nm = xa_tr_base_name(string_downcase(nth(0, head(ms))))
        return xa_trxu_xinh_loop(tail(ms), dms, have, tlow, comp, env, bm, sg, (
            acc
            if ((xa_str_in_list_p(nm, dms) is None) or al_truthy(xa_trmp_ms_has_p(nm, have)))
            else cons(
                xa_trxu_xinh_stub(head(ms), string_to_symbol(xa_tr_impl_name_c(tlow, comp, nm)), env, bm, sg),
                acc
            )
        ))

# Body-less `def` of one inherited method from its trait metadata tuple `("<m>" (("<p>" T) ...) R (eff ...) ...)`,
# the trait's effect parameters instantiated at the impl's effect arguments (`sg`) in its clause and in its parameter
# and return types (a callback's `fn` effects, a `dyn` effect argument), as `xa-tref-sigma-recs` instantiates the
# helper the impl's unit compiles.
def xa_trxu_xinh_stub(mt, nm, env, bm, sg):
    ps = xa_trxu_stub_params(nth(1, mt), env, bm, sg, None)
    cap = xa_tr_default_caps((nth(3, mt) if (sg is None) else xa_tref_norm(nth(3, mt), sg)))
    tail_2 = ([None] if (cap is None) else [cap, None])
    return cons(
        sym("def"),
        cons(
            nm,
            cons(ps, cons(sym("->"), cons(xa_tref_subst(xa_trxu_subst(nth(2, mt), env, bm), sg), tail_2)))
        )
    )

# Typed parameters `((x T) ...)` of a stub.
def xa_trxu_stub_params(ps, env, bm, sg, acc):
    if (pairp(ps) is None):
        return reverse(acc)
    else:
        return xa_trxu_stub_params(tail(ps), env, bm, sg, cons(
            [string_to_symbol(nth(0, head(ps))), xa_tref_subst(xa_trxu_subst(nth(1, head(ps)), env, bm), sg)],
            acc
        ))

# Substitutes trait parameters (`env`) and associated type projections (`bm`, `(("<assoc>" T) ...)` matched by
# base name) inside a published type expression.
def xa_trxu_subst(ty, env, bm):
    if (ty is None):
        return ty
    elif symbolp(ty):
        hit = xa_avl_get(string_downcase(str(ty)), env)
        if (hit is None):
            return ty
        else:
            return tail(hit)
    elif (pairp(ty) and
        symbolp(head(ty)) and
        (not (head(ty) is None)) and
        al_truthy(xa_trxu_bind_of(head(ty), bm))):
        return nth(1, xa_trxu_bind_of(head(ty), bm))
    elif pairp(ty):
        return cons(xa_trxu_subst1(head(ty), env, bm), xa_trxu_subst1(tail(ty), env, bm))
    else:
        return ty

# Indirection keeping `xa-trxu-subst` free of non-tail direct self-recursion.
def xa_trxu_subst1(ty, env, bm):
    return xa_trxu_subst(ty, env, bm)

# Binding entry of an associated type name, matched by lowercase base name.
def xa_trxu_bind_of(s, bm):
    if (pairp(bm) is None):
        return None
    elif al_equal(xa_tr_base_name(string_downcase(head(head(bm)))), xa_tr_base_name(string_downcase(str(s)))):
        return head(bm)
    else:
        return xa_trxu_bind_of(s, tail(bm))

# A unit's trait and impl metadata records with each concrete impl record's method list extended by the default
# methods it inherits (from a trait the unit declares or a sibling default published in `ifm`), so a sibling
# seeding the impl dispatches those methods to helpers the unit publishes.
def xa_trxu_metas_inh(metas, forms, ifm, acc):
    if (pairp(metas) is None):
        return reverse(acc)
    else:
        return xa_trxu_metas_inh(tail(metas), forms, ifm, cons(xa_trxu_meta_inh(head(metas), forms, ifm), acc))

# One record of `xa-trxu-metas-inh`.
def xa_trxu_meta_inh(m, forms, ifm):
    h = xa_mpat_hn(m)
    conc = (
        (al_equal(h, "__xa_impl_meta") and al_equal(xa_list_len(m), 4)) or
        (al_equal(h, "__xa_impl_meta2") and al_bool((nth(4, m) is None)))
    )
    ms = (nth(3, m) if al_truthy(conc) else None)
    dms = (xa_trxu_defaulted_of(nth(1, m), forms, ifm) if pairp(ms) else None)
    pfx = (None if (dms is None) else xa_trxu_mangled_pfx(head(ms)))
    if (pfx is None):
        return m
    else:
        ms2 = xa_trxu_add_inh(dms, ms, pfx, ms)
        if al_equal(xa_list_len(ms2), xa_list_len(ms)):
            return m
        else:
            return cons(nth(0, m), cons(nth(1, m), cons(nth(2, m), cons(ms2, tail(tail(tail(tail(m))))))))

# Default method base names of a trait: from the unit's own trait form, else from sibling default records.
def xa_trxu_defaulted_of(tlow, forms, ifm):
    tf = xa_trmp_find_trait_form(tlow, forms)
    if al_truthy(tf):
        return xa_trxu_form_defaults(tail(tail(tf)), None)
    else:
        return xa_trxu_tdef_methods_of(tlow, ifm, None)

# Base names of the default method entries of a trait body.
def xa_trxu_form_defaults(ms, acc):
    if (pairp(ms) is None):
        return acc
    elif al_truthy(xa_tr_dmethod_p(head(ms))):
        return xa_trxu_form_defaults(tail(ms), cons(xa_tr_base_name(string_downcase(str(nth(1, head(ms))))), acc))
    else:
        return xa_trxu_form_defaults(tail(ms), acc)

# Mangled-name prefix `__xat_impl_<trait>_<comp>_` of an impl record, from one `("<m>" "<mangled>")` entry.
def xa_trxu_mangled_pfx(e):
    m = xa_tr_zenc(xa_tr_base_name(nth(0, e)))
    mg = nth(1, e)
    if (stringp(mg) and
        (al_len(mg) > al_len(m)) and
        al_equal(al_sub(mg, (al_len(mg) - al_len(m)), al_len(mg)), m)):
        return al_sub(mg, 0, (al_len(mg) - al_len(m)))
    else:
        return None

# Appends `("<m>" "<prefix><m>")` for each defaulted method the list does not name.
def xa_trxu_add_inh(dms, ms, pfx, acc):
    if (dms is None):
        return acc
    elif al_truthy(xa_trmp_ms_has_p(head(dms), ms)):
        return xa_trxu_add_inh(tail(dms), ms, pfx, acc)
    else:
        return xa_trxu_add_inh(tail(dms), ms, pfx, xa_append_fast(acc, [[head(dms), (pfx + xa_tr_zenc(head(dms)))]]))

# Identity context of a unit's generated functions, `(sigs . table)`: `table` maps the lowercase name of every
# member of a self- or mutually recursive group of generated (`__xat_`) functions to its group identity; any other
# generated function keeps its own identity (`xa-trmp-gid-of`).
def xa_trxu_gid_ctx(names, funs, sigs, objid):
    gen = xa_trxu_gen_list(names, funs, sigs, objid, None)
    gset = xa_trxu_gen_set(gen, None)
    rmap = xa_trxu_ref_map(gen, gset, None)
    return cons(sigs, xa_trxu_group_loop(gen, rmap, None, None))

# Generated identity of one function from an identity context.
def xa_trxu_gid(nm, hit, gctx, objid):
    h = xa_avl_get(string_downcase(nm), tail(gctx))
    if (h is None):
        return xa_trmp_gid_of(nm, hit, head(gctx), objid)
    else:
        return tail(h)

# `((low name text sig-text body) ...)` of every generated function of a unit, its text normalized as
# `xa-trmp-gid-of` normalizes it.
def xa_trxu_gen_list(names, funs, sigs, objid, acc):
    if (names is None):
        return reverse(acc)
    else:
        nm = head(names)
        low = string_downcase(nm)
        hit = (xa_sb_get(nm, funs) if (string_find(low, "__xat_", 0) >= 0) else None)
        return xa_trxu_gen_list(tail(names), funs, sigs, objid, (
            acc
            if (hit is None)
            else (
                lambda sh:
                    (
                        lambda stx:
                            (
                                lambda body:
                                    cons([low, nm, xa_trmp_unprefix(format_sexp(body), objid, 0, ""), stx, body], acc)
                            )(xa_trmp_fn_body_rec(hit))
                    )(("-" if (sh is None) else format_sexp(tail(sh))))
            )((None if (sigs is None) else xa_sb_get(nm, sigs)))
        ))

# Lowercase name set of a generated list.
def xa_trxu_gen_set(gen, acc):
    if (gen is None):
        return acc
    else:
        return xa_trxu_gen_set(tail(gen), xa_avl_put(nth(0, head(gen)), True, acc))

# Maps each generated function to the sorted generated names its body mentions.
def xa_trxu_ref_map(gen, gset, acc):
    if (gen is None):
        return acc
    else:
        ms = xa_trxu_mentions([nth(4, head(gen))], gset, None)
        return xa_trxu_ref_map(tail(gen), gset, xa_avl_put(nth(0, head(gen)), xa_avl_keys_stk([ms], None), acc))

# Explicit-stack walk collecting the lowercase symbol and string atoms of a form that name generated functions.
def xa_trxu_mentions(stk, gset, acc):
    if (stk is None):
        return acc
    else:
        x = head(stk)
        if pairp(x):
            return xa_trxu_mentions(cons(head(x), cons(tail(x), tail(stk))), gset, acc)
        elif ((symbolp(x) and (not (x is None))) or stringp(x)):
            l = string_downcase(str(x))
            return xa_trxu_mentions(tail(stk), gset, (xa_avl_put(l, True, acc) if al_truthy(xa_sb_has_p(l, gset)) else acc))
        else:
            return xa_trxu_mentions(tail(stk), gset, acc)

# Names reachable from a worklist through at least one reference edge, as an AVL set.
def xa_trxu_reach(work, rmap, seen):
    if (work is None):
        return seen
    else:
        h = xa_avl_get(head(work), rmap)
        return xa_trxu_reach(xa_trxu_push_new((None if (h is None) else tail(h)), seen, tail(work)), rmap, xa_str_list_to_avl((None if (h is None) else tail(h)), seen))

# Pushes the names of a list not yet in `seen` onto a worklist.
def xa_trxu_push_new(xs, seen, work):
    if (xs is None):
        return work
    elif al_truthy(xa_sb_has_p(head(xs), seen)):
        return xa_trxu_push_new(tail(xs), seen, work)
    else:
        return xa_trxu_push_new(tail(xs), seen, cons(head(xs), work))

# Assigns the group identity of every recursive generated function not yet assigned.
def xa_trxu_group_loop(gen, rmap, all, tbl):
    if (gen is None):
        return tbl
    elif al_truthy(xa_sb_has_p(nth(0, head(gen)), tbl)):
        return xa_trxu_group_loop(tail(gen), rmap, all, tbl)
    else:
        v = nth(0, head(gen))
        rv = xa_trxu_reach([v], rmap, None)
        if (xa_sb_has_p(v, rv) is None):
            return xa_trxu_group_loop(tail(gen), rmap, (xa_trxu_all_gen(gen, None) if (all is None) else all), tbl)
        else:
            full = (xa_trxu_all_gen(gen, None) if (all is None) else all)
            mem = xa_trxu_scc_members(xa_avl_keys_stk([rv], None), v, rmap, full, None)
            return xa_trxu_group_loop(tail(gen), rmap, full, xa_trxu_group_put(mem, tbl))

# Index `low -> entry` of the generated list (built once, at the first function it is needed for).
def xa_trxu_all_gen(gen, acc):
    if (gen is None):
        return acc
    else:
        return xa_trxu_all_gen(tail(gen), xa_avl_put(nth(0, head(gen)), head(gen), acc))

# Entries of the strongly connected component of `v`: `v` and every name it reaches that reaches it back.
def xa_trxu_scc_members(ks, v, rmap, full, acc):
    if (ks is None):
        return acc
    elif (al_equal(head(ks), v) or al_truthy(xa_sb_has_p(v, xa_trxu_reach([head(ks)], rmap, None)))):
        h = xa_avl_get(head(ks), full)
        return xa_trxu_scc_members(tail(ks), v, rmap, full, (acc if (h is None) else cons(tail(h), acc)))
    else:
        return xa_trxu_scc_members(tail(ks), v, rmap, full, acc)

# Gives every member of one group its identity: members ordered by canonical signature, then by body text with
# member references made anonymous, then by name; member references replaced by their local index; the group
# text hashed with the member's own index, so two units' groups fold member by member exactly when the whole
# groups agree.
def xa_trxu_group_put(mem, tbl):
    ord = xa_trxu_order(mem)
    txt = xa_trxu_group_text(ord, ord, 0, "")
    return xa_trxu_group_assign(ord, txt, 0, tbl)

# Members sorted by `(signature, anonymized body, name)`. Each key renders a member's text once per group member,
# which is quadratic in the group size; trait instances form small groups.
def xa_trxu_order(mem):
    km = xa_trxu_order_keys(mem, mem, None)
    return xa_trmp_env_vals(xa_avl_keys_stk([km], None), km, None)

# AVL map from each member's sort key to its entry.
def xa_trxu_order_keys(ms, all, acc):
    if (ms is None):
        return acc
    else:
        e = head(ms)
        return xa_trxu_order_keys(tail(ms), all, xa_avl_put(
            (nth(3, e) + (" |b " + (xa_trxu_anon(nth(2, e), all, "#<grp>") + (" |n " + nth(0, e))))),
            e,
            acc
        ))

# A text with every whole-token occurrence of each member's name replaced by `rep`.
def xa_trxu_anon(s, ms, rep):
    if (ms is None):
        return s
    else:
        return xa_trxu_anon(xa_trxu_replace(s, nth(1, head(ms)), rep, 0, ""), tail(ms), rep)

# Replaces every whole-token occurrence of `pat` in `s` (delimited by start, end, space, quote or a paren).
def xa_trxu_replace(s, pat, rep, i, acc):
    j = (-1 if al_equal(al_len(pat), 0) else string_find(s, pat, i))
    if (j < 0):
        return (acc + al_sub(s, i, al_len(s)))
    elif (al_truthy(xa_trxu_delim_p(s, (j - 1))) and al_truthy(xa_trxu_delim_p(s, (j + al_len(pat))))):
        return xa_trxu_replace(s, pat, rep, (j + al_len(pat)), (acc + (al_sub(s, i, j) + rep)))
    else:
        return xa_trxu_replace(s, pat, rep, (j + al_len(pat)), (acc + al_sub(s, i, (j + al_len(pat)))))

# Tests whether position `k` of `s` is outside it or a token delimiter.
def xa_trxu_delim_p(s, k):
    return (
        True
        if (k < 0)
        else (
            True
            if (k >= al_len(s))
            else (
                lambda c:
                    (
                        al_equal(c, 32) or
                        (
                            al_equal(c, 34) or
                            (al_equal(c, 40) or (al_equal(c, 41) or (al_equal(c, 10) or al_equal(c, 58))))
                        )
                    )
            )(al_at(s, k))
        )
    )

# Canonical text of an ordered group: each member's name, signature and body with member references as local
# indices. The names keep two groups whose bodies agree but whose members are different symbols (`{even, odd1}`
# against `{even, odd2}`) apart; references outside the group stay spelled by name in the bodies.
def xa_trxu_group_text(ord, all, i, acc):
    if (ord is None):
        return acc
    else:
        return xa_trxu_group_text(tail(ord), all, (i + 1), (acc + (" |m " + (nth(0, head(ord)) + (" |s " + (nth(3, head(ord)) + (" |b " + xa_trxu_index_refs(nth(2, head(ord)), all, 0))))))))

# A member text with each member name replaced by `#<grp:i>`, `i` its position in the order.
def xa_trxu_index_refs(s, all, i):
    if (all is None):
        return s
    else:
        return xa_trxu_index_refs(xa_trxu_replace(s, nth(1, head(all)), ("#<grp:" + (str(i) + ">")), 0, ""), tail(all), (i + 1))

# Records `low -> identity` for each ordered member.
def xa_trxu_group_assign(ord, txt, i, tbl):
    if (ord is None):
        return tbl
    else:
        return xa_trxu_group_assign(tail(ord), txt, (i + 1), xa_avl_put(nth(0, head(ord)), (1 | xa_trmp_gen_ident((txt + (" |self " + str(i))))), tbl))

# Tests whether every string of a list is a valid published trait name.
def xa_trxu_tnames_p(xs):
    if (xs is None):
        return True
    elif al_truthy(xa_trxu_tname_p(head(xs))):
        return xa_trxu_tnames_p(tail(xs))
    else:
        return None

# Tests whether every impl variable of a slot occurs in the targets.
def xa_trxu_ivars_in_p(es, ts):
    if (pairp(es) is None):
        return True
    elif al_truthy(xa_sb_has_p(head(head(es)), xa_tgx_syms([ts], None))):
        return xa_trxu_ivars_in_p(tail(es), ts)
    else:
        return None

# The mangled component a target list stands for under the parameterized-impl naming contract: per position `zv`
# for an impl variable, the z-encoded name of a named type, the z-encoded head of a constructor pattern, joined by
# `__`; nil for any other shape. It mirrors `xa-trmp-patterns-comp` (and `xa-tr-zenc` of the constructor for a
# single-parameter trait), and the linker's `xal-xu-targets-comp`.
def xa_trxu_targets_comp(ts, ivs, acc):
    if (pairp(ts) is None):
        return acc
    else:
        t0 = head(ts)
        c = ("zv" if (symbolp(t0) and
            (not (t0 is None)) and
            al_truthy(xa_str_in_list_p(string_downcase(str(t0)), ivs))) else (xa_tr_zenc(str(t0)) if (symbolp(t0) and (not (t0 is None))) else (xa_tr_zenc(str(head(t0))) if (pairp(t0) and symbolp(head(t0)) and (not (head(t0) is None))) else None)))
        if (c is None):
            return None
        else:
            return xa_trxu_targets_comp(tail(ts), ivs, (c if (acc is None) else (acc + ("__" + c))))

# Tests whether a parameterized impl can be transported: its targets mangle to its own component under
# `xa-trxu-targets-comp` (an exotic target such as a record type is refused instead).
def xa_trxu_pimpl_shape_ok_p(comp, targets, ivars):
    return al_equal(xa_trxu_targets_comp(targets, xa_tr_low_list(xa_tr_binder_syms(ivars, None), None), None), comp)

# Drops the Wave-T18E records of traits a module keeps private, exactly as `xa-xif-pub-trait-metas` drops their
# trait and impl records (the linker ties every such record to a published trait or impl record), keeping every
# Wave-T14 record.
def xa_trxu_pub_recs(recs, privmap, sig_types, acc):
    if (privmap is None):
        return recs
    elif (pairp(recs) is None):
        return reverse(acc)
    elif (xa_trxu_meta_p(head(recs)) is None):
        return xa_trxu_pub_recs(tail(recs), privmap, sig_types, cons(head(recs), acc))
    else:
        nm = string_downcase(nth(1, head(recs)))
        return xa_trxu_pub_recs(tail(recs), privmap, sig_types, (
            cons(head(recs), acc)
            if ((xa_mod_priv_hit(nm, privmap) is None) or al_truthy(xa_sb_has_p(nm, sig_types)))
            else acc
        ))

# Rejects a link entry of an imported template that claims a module-qualified function public (`pub` = t) while
# that module, as this unit sees its `__xa_mod_meta`, does not export it, or while this unit sees no such module:
# a forged claim would let the instance link another module's private helper. A private entry is tied to the
# record's own module by validation, and the linker checks the same claims against the publishing unit.
def xa_trxu_chk_pub_link(nm, pub, mods):
    m = xa_tr_name_mod(nm)
    if ((pub is None) or (m is None)):
        return True
    elif al_truthy((
        lambda hit:
            (xa_sb_has_p(tail(xa_split_mod_prefix(nm)), nth(0, tail(hit))) if al_truthy(hit) else None)
    )(xa_avl_get(m, mods))):
        return True
    else:
        raise RuntimeError(("Module error: " + (nm + " is linked as a public function by a template of a separately compiled unit, but its module does not export it")))

# Pass B call-result types of sibling functions (Wave-T20): each plain `xif-sig` stub, its aliases expanded and its
# dyn types rewritten to this unit's nominals, is recorded as `xf:<name>`, a fallback `xa-tr-call-ty` reads only
# when no local definition answers, so `(read-key (mk-mem) "k")` dispatches on a sibling's `(dyn Source)` result.
def xa_trxu_seed_sigs(items, ifm, ctx):
    if (items is None):
        return ctx
    else:
        it = head(items)
        return xa_trxu_seed_sigs(tail(items), ifm, (
            xa_trxu_seed_sig(nth(1, it), nth(3, it), ifm, ctx)
            if (al_truthy(xa_xif_item_kind_p(it, "xif-sig")) and
                stringp(nth(1, it)) and
                pairp(tail(tail(tail(it)))))
            else ctx
        ))

# Records one sibling stub `(def hdr params -> ret ...)` under its interface name and its header name.
def xa_trxu_seed_sig(nm, stub0, ifm, ctx):
    stub1 = (
        stub0
        if (ifm is None)
        else (lambda ex: (head(ex) if pairp(ex) else stub0))(xa_expand_type_aliases_if([stub0], ifm))
    )
    specs = xa_trdyn_collect([stub1], None, sym("all"))
    ctx0 = (ctx if (specs is None) else xa_trdyn_note_noms(xa_trdyn_collect([stub1], None, ctx), ctx))
    stub = (stub1 if (specs is None) else xa_trdyn_rw(stub1, ctx0))
    hdr = (nth(1, stub) if (pairp(stub) and pairp(tail(stub))) else None)
    sig = (
        None
        if (pairp(hdr) and (xa_trxu_plain_hdr_p(tail(hdr)) is None))
        else xa_trxu_stub_sig(stub, hdr)
    )
    if (sig is None):
        return ctx0
    else:
        c1 = xa_avl_put(("xf:" + string_downcase(nm)), sig, ctx0)
        hn = xa_def_hdr_name(hdr)
        if (symbolp(hn) and (not (hn is None))):
            return xa_avl_put(("xf:" + string_downcase(str(hn))), sig, c1)
        else:
            return c1

# `(params ret-or-nil tpset ret)` of a stub with a declared return, the `f:` record shape; nil otherwise.
def xa_trxu_stub_sig(stub, hdr):
    sig = (xa_split_defun_sig(tail(tail(tail(stub)))) if pairp(tail(tail(stub))) else None)
    tpset = (xa_str_list_to_avl(xa_fev_sym_names(tail(hdr), None), None) if pairp(hdr) else None)
    ret = (nth(1, sig) if (al_truthy(sig) and al_truthy(nth(0, sig))) else None)
    if (ret is None):
        return None
    else:
        return [nth(2, stub), (None if al_truthy(xa_tr_ty_open_p(ret, tpset)) else ret), tpset, ret]

# True when a generic stub header lists only type and effect parameter names (no constraint, no keyword).
def xa_trxu_plain_hdr_p(xs):
    if (xs is None):
        return True
    elif (symbolp(head(xs)) and (not (head(xs) is None)) and (not al_equal(al_at(str(head(xs)), 0), 58))):
        return xa_trxu_plain_hdr_p(tail(xs))
    else:
        return None

# `xa-tr-call-ty` fallback for a name no local definition, constructor or accessor answers: a sibling function's
# recorded result (instantiated at the call's argument types when generic), else the builtin's type.
def xa_trxu_xf_ty(hn0, hn, tys, ctx):
    xf = xa_avl_get(("xf:" + hn0), ctx)
    if (xf is None):
        return xa_tr_builtin_ty(hn, tys)
    elif (nth(2, tail(xf)) is None):
        return nth(1, tail(xf))
    else:
        return xa_tr_inst_ret(nth(3, tail(xf)), nth(0, tail(xf)), tys, nth(2, tail(xf)))

