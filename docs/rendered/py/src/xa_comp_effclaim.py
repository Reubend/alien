# [Alien pure view (python) | 39 fns, 0 structs | 0 effectful]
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
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# True when `t0` claims in the NEGATIVE reading: its holder must SUPPLY a value carrying a definite effect contract, so letting it flow into `any` or a bare `fn` hands that obligation to code nothing checks. A bare
# nominal name claims through the negative table (`xa-gtyp-nom-negclaim-p`).
def xa_gtyp_eff_claim_neg_p(t0, subst):
    if stringp(t0):
        return xa_gtyp_nom_negclaim_p(t0, subst)
    else:
        return (xa_gtyp_eff_claim_pol_p([cons(t0, None)], subst, 0) if pairp(t0) else None)

# Worklist step of `xa-gtyp-any-claim-pair-bad-p`: pushes the paired children of two same-shaped terms.
def xa_gtyp_any_claim_push(a, b, rem):
    if ((pairp(a) is None) or (pairp(b) is None)):
        return rem
    elif (al_truthy(xa_gtrec_term_p(a)) and al_truthy(xa_gtrec_term_p(b))):
        return xa_gtrec_claim_pairs(a, b, rem)
    elif (al_equal(head(a), "fn") and
        al_equal(head(b), "fn") and
        al_equal(xa_list_len(nth(1, a)), xa_list_len(nth(1, b)))):
        return cons(cons(nth(2, a), nth(2, b)), xa_gtyp_push_pairs(nth(1, a), nth(1, b), rem))
    elif ((al_equal(head(a), "g") or al_equal(head(a), "m")) and
        (al_equal(head(b), "g") or al_equal(head(b), "m")) and
        al_equal(nth(1, a), nth(1, b)) and
        al_equal(xa_list_len(nth(2, a)), xa_list_len(nth(2, b)))):
        return xa_gtyp_push_pairs(nth(2, a), nth(2, b), rem)
    elif (al_equal(head(a), "?") and al_equal(head(b), "?")):
        return cons(cons(nth(1, a), nth(1, b)), rem)
    elif (al_equal(head(a), "vn") and al_equal(head(b), "vn")):
        return cons(cons(nth(2, a), nth(2, b)), rem)
    elif (al_equal(head(a), "u") and al_equal(head(b), "u")):
        return cons(cons(nth(1, a), nth(1, b)), cons(cons(nth(2, a), nth(2, b)), rem))
    else:
        return rem

# True when some `(actual . expected)` pair in `stk` puts a gradual `any` against a claiming type ANYWHERE inside the two terms: `(Sink !e (list any))` versus `(Sink !e (list HO))` hides it one level below the top.
def xa_gtyp_any_claim_pair_bad_p(stk, subst, n):
    if (stk is None):
        return None
    else:
        pr = head(stk)
        a = xa_gtyp_deref(head(pr), subst)
        b = xa_gtyp_deref(tail(pr), subst)
        rem = tail(stk)
        effp = ((pairp(a) and al_equal(head(a), "eff")) or (pairp(b) and al_equal(head(b), "eff")))
        if (n > (4 * xa_gtyp_size_lim())):
            return True
        elif al_truthy(effp):
            return xa_gtyp_any_claim_pair_bad_p(rem, subst, (n + 1))
        elif ((a is None) and al_truthy(xa_gtyp_eff_cast_bad_at_p(sym("strict"), b, subst))):
            return True
        elif ((b is None) and al_truthy(xa_gtyp_eff_cast_bad_at_p(sym("strict"), a, subst))):
            return True
        elif ((a is None) or (b is None)):
            return xa_gtyp_any_claim_pair_bad_p(rem, subst, (n + 1))
        else:
            return xa_gtyp_any_claim_pair_bad_p(xa_gtyp_any_claim_push(a, b, rem), subst, (n + 1))

# `xa-gtyp-eff-cast-bad-p` for a type-argument position of variance `m`: an invariant or contravariant position reads both polarities, every other keeps the positive one; the bottom-slot half is unchanged.
def xa_gtyp_eff_cast_bad_at_p(m, t2, subst):
    return (
        (
            al_or(
                xa_gtyp_eff_claim_p([t2], subst, 0),
                lambda: al_or(
                    (
                        xa_gtyp_eff_claim_neg_p(t2, subst)
                        if (al_eq(m, sym("strict")) or al_eq(m, sym("contra")))
                        else None
                    ),
                    lambda: xa_gtyp_bot_pos_loop(xa_gtyp_claim_push_pol([t2], True, None), subst, 0, None)
                )
            )
            if (not al_equal(t2, "__err__"))
            else None
        )
        if (not (t2 is None))
        else None
    )

# True when an invariant or contravariant argument position of two same-head generic applications pairs a gradual `any` with a claiming type, which let `(Sink !e any)` forge a `(Sink !e HO)`; a nominal `("eff" ...)` argument is exempt, as in `xa-gtyp-push-g-args`.
def xa_gtyp_claim_any_args_bad_p(name, mode, as_, bs, subst, idx):
    if ((as_ is None) or (bs is None)):
        return None
    else:
        m = xa_gtyp_inv_mode_at(name, mode, idx, subst)
        a = xa_gtyp_deref(head(as_), subst)
        b = xa_gtyp_deref(head(bs), subst)
        effp = ((pairp(a) and al_equal(head(a), "eff")) or (pairp(b) and al_equal(head(b), "eff")))
        if ((al_eq(m, sym("strict")) or al_eq(m, sym("contra")) or al_eq(m, sym("inv"))) and
            (effp is None) and
            al_truthy(xa_gtyp_any_claim_pair_bad_p([cons(a, b)], subst, 0))):
            return True
        else:
            return xa_gtyp_claim_any_args_bad_p(name, mode, tail(as_), tail(bs), subst, (idx + 1))

# Per-position variance check of two same-head generic applications plus the guard above (the direct unification and its deferred re-check both apply them).
def xa_gtyp_inv_args_claim_ok_p(name, mode, as_, bs, subst):
    return (
        al_bool((xa_gtyp_claim_any_args_bad_p(name, mode, as_, bs, subst, 0) is None))
        if al_truthy(xa_gtyp_inv_args_ok_p(name, mode, as_, bs, subst, 0))
        else None
    )

# Pushes a `map` field's type arguments onto the variance worklist: the key is invariant for type parameters (`'invt` keeps a nested effect parameter covariant, Wave-T11 Feature 2), the value keeps the enclosing polarity.
def xa_gtyp_tvar_push_map(args, pol, rem):
    r1 = (cons(cons(head(args), sym("invt")), rem) if pairp(args) else rem)
    if (pairp(args) and pairp(tail(args))):
        return cons(cons(head(tail(args)), pol), r1)
    else:
        return r1

# True when `a` makes a definite effect claim in either polarity.
def xa_gtyp_eff_claim_either_p(a, subst):
    return al_or(xa_gtyp_eff_claim_p([a], subst, 0), lambda: xa_gtyp_eff_claim_neg_p(a, subst))

# True when one call argument needs no unification: an expected `any` takes any actual that owes no effect obligation, and an unknown actual meets any expected type that claims nothing.
def xa_gtyp_arg_skip_p(ta, tk, dyn):
    return al_or(
        (
            al_bool((xa_gtyp_eff_claim_neg_p(ta, head(dyn)) is None))
            if al_truthy((True if (tk is None) else al_or(xa_gtyp_ja_p(tk), lambda: xa_gtyp_ea_p(tk))))
            else None
        ),
        lambda: (
            al_bool((ta is None)) and
            al_bool((xa_gtyp_eff_cast_bad_p(tk, xa_gtyp_absorb_unk_deep(tk, head(dyn))) is None))
        )
    )

# True when collapsing `t1` (`("g"/"m" name args)`) to a bare container or nominal name drops a negative effect
# obligation that its readers would then see as `any`: one owed through a covariant argument or a literal slot
# (`(list pure-g)` as `list`), or a user nominal's own fields. Invariant and contravariant arguments are left to the
# either-polarity erasure rule (`xa-gtyp-eff-erase-args-bad-p`), so a typed pure-protocol pid still meets a bare pid.
def xa_gtyp_erase_neg_p(t1, subst):
    return (
        (
            al_or(
                xa_gtyp_nom_negclaim_p(t1, subst),
                lambda: al_or(
                    xa_gtyp_erase_neg_args_p(nth(1, t1), xa_gtyp_inv_mode(nth(1, t1)), nth(2, t1), 0, subst),
                    lambda: xa_gtyp_any_neg_p(xa_nth_safe(3, t1), subst)
                )
            )
            if (al_equal(head(t1), "g") or al_equal(head(t1), "m"))
            else None
        )
        if pairp(t1)
        else None
    )

# Worker of `xa-gtyp-erase-neg-p` over the type arguments `args` of `name` from position `idx`.
def xa_gtyp_erase_neg_args_p(name, mode, args, idx, subst):
    if (pairp(args) is None):
        return None
    else:
        m = xa_gtyp_inv_mode_at(name, mode, idx, subst)
        if ((not al_eq(m, sym("strict"))) and
            (not al_eq(m, sym("contra"))) and
            al_truthy(xa_gtyp_eff_claim_neg_p(head(args), subst))):
            return True
        else:
            return xa_gtyp_erase_neg_args_p(name, mode, tail(args), (idx + 1), subst)

# True when a type of the list `ts` (nil or not a list: none) owes a negative effect obligation.
def xa_gtyp_any_neg_p(ts, subst):
    if (pairp(ts) is None):
        return None
    elif al_truthy(xa_gtyp_eff_claim_neg_p(head(ts), subst)):
        return True
    else:
        return xa_gtyp_any_neg_p(tail(ts), subst)

# Join result `r` of two branch types, kept as their closed union when a side owes a negative effect obligation that
# `r` no longer owes (the gradual join widened it to `any`, a bare `fn` or a bare container): `(if c 1 pure-g)` is no
# `any` for `funcall` to feed, and `(if c (vec 1 2) (make-Box pure-g))` no bare `vec` for `at` to read. A result
# demanding bottom where a side owed the obligation (a function meet taking `(Opt __err__)`) accepts nothing there,
# so it stands. When two non-`any` sides widen to `nil`, preserves join-synthesized provenance `("ja" (d1 d2))` so
# no enclosing join can later treat that widened `any` as an explicit `any` and wash it into a claiming member.
def xa_gtyp_join_keep_neg(r, d1, d2, subst):
    if ((al_truthy(xa_gtyp_eff_claim_neg_p(d1, subst)) or al_truthy(xa_gtyp_eff_claim_neg_p(d2, subst))) and
        (xa_gtyp_eff_claim_neg_p(r, subst) is None) and
        (xa_gtyp_bot_pos_loop([cons(r, None)], subst, 0, None) is None)):
        return xa_gtyp_mk_or_in([d1, d2], subst)
    elif ((r is None) and (not (d1 is None)) and (not (d2 is None))):
        return xa_gtyp_mk_ja([d1, d2])
    else:
        return r

# `xa-gtyp-join-keep-neg` over a whole branch join of `t1` and `t2`, whose `(type . dyn)` answer is `res`, so every
# arm of `xa-gtyp-join-eval` (`values`, fixed-length vectors, failed variable joins included) keeps the obligation.
def xa_gtyp_join_top_keep_neg(t1, t2, res):
    subst = head(tail(res))
    if (al_truthy(xa_gtyp_eff_claim_neg_p(t1, subst)) or al_truthy(xa_gtyp_eff_claim_neg_p(t2, subst))):
        return cons(
            xa_gtyp_join_keep_neg(head(res), xa_gtyp_resolve_eval(t1, subst, None), xa_gtyp_resolve_eval(t2, subst, None), subst),
            tail(res)
        )
    else:
        return res

# Element type answer `res` (`(type . dyn)`) of `at`/`vec-ref` on `t0` at index form `idx`, refused when it is `any`
# while `t0` owes a negative effect obligation: a dynamic index into a `(struct Box (f (fn ((fn (i64) i64 !pure))
# i64)))`, or an index into a union holding one, would read `f` as `any` for `funcall` to feed an impure callback.
# Slot 0 of a struct or ADT is its tag, which every generated predicate and accessor reads.
def xa_gtyp_vecref_neg_chk(hn, t0, idx, state, res):
    if ((xa_gtyp_deref(head(res), head(tail(res))) is None) and
        (not (al_equal(idx, 0) and stringp(t0) and al_truthy(xa_typ_is_struct_p(t0)))) and
        al_truthy(xa_gtyp_eff_claim_neg_p(t0, head(tail(res))))):
        raise RuntimeError(("Type error in " + (state[0] + (": " + (hn + (" cannot type an element of " + (xa_gtyp_fmt_eval(t0, head(tail(res)), None) + (", which holds a value owing an effect obligation (give it a precise type, or read a struct field" + " with a literal index or its accessor)"))))))))
    else:
        return res

# `(type . dyn1)` of `(at x idx)`, literal `idx >= 1`, on a struct or ADT `t0` the declared-field path does not type
# (type metadata `tm`): a slot of an ADT owing a negative effect obligation is the closed union of that slot over
# the variants holding it, so `(at (Live pure-g) 1)` keeps its callback contract; otherwise the slot's base type.
def xa_gtyp_nom_at_type(t0, idx, tm, st0, dyn1):
    nt = (
        xa_gtyp_adt_held_slots(nth(2, tm), idx, xa_gtyp_tm_own_tmap(tm), st0, None)
        if ((not (tm is None)) and
            al_truthy(nth(3, tm)) and
            al_truthy(xa_gtyp_nom_negclaim_p(t0, head(dyn1))))
        else None
    )
    return cons(
        (xa_gtyp_norm_base(xa_typ_st_field(t0, idx, st0)) if (nt is None) else xa_gtyp_mk_or(nt)),
        dyn1
    )

# Declared types of slot `idx` over the variants `vars` of an ADT that hold it (nil when none does), its own
# parameters read through `tmap`.
def xa_gtyp_adt_held_slots(vars, idx, tmap, st0, acc):
    if (vars is None):
        return reverse(acc)
    elif ((pairp(head(vars)) is None) or (xa_list_len(tail(head(vars))) < idx)):
        return xa_gtyp_adt_held_slots(tail(vars), idx, tmap, st0, acc)
    else:
        return xa_gtyp_adt_held_slots(tail(vars), idx, tmap, st0, cons(xa_gtyp_raw_eval(nth((idx - 1), tail(head(vars))), tmap, st0, None), acc))

# At `(apply f a1 ... an xs)` or `(spawn f xs)` with `f` of unknown or bare `fn` type, or a `functionp`-refined type
# parameter, checks every argument and spread element as one filling an `any` parameter (`xa-gtyp-chk-apply-claims`):
# nothing checks what such a callee does with a value owing a negative effect obligation, so `(apply f (list
# pure-g))` is refused as `(id-untyped pure-g)` is.
def xa_gtyp_chk_apply_unk_callee(hn, arg_vals, args_orig, env, state, dyn):
    if ((al_equal(hn, "apply") or (al_equal(hn, "spawn") and al_equal(xa_list_len(arg_vals), 2))) and
        pairp(arg_vals) and
        pairp(tail(arg_vals)) and
        al_truthy((
            lambda ft0:
                (al_bool((ft0 is None)) or (al_equal(ft0, "fn") or al_equal(xa_gtyp_tp_ref_kind(ft0), "fn")))
        )(xa_gtyp_deref(head(arg_vals), head(dyn))))):
        lo = (head(reverse(args_orig)) if pairp(args_orig) else None)
        n = (xa_list_len(arg_vals) + (xa_list_len(lo) if (pairp(lo) and al_truthy(xa_asm_proper_list_p(lo))) else 1))
        return xa_gtyp_chk_apply_claims(
            hn,
            tail(arg_vals),
            (tail(args_orig) if pairp(args_orig) else None),
            xa_mac_mk_nils(n, None),
            env,
            state,
            dyn
        )
    else:
        return dyn

# Join of an explicit user-written `any` (`("ea")`) with the other branch's type: keeps the claiming side when it owes
# a negative effect obligation (after message 18 and positive-claim checks in `xa-gtyp-join-any-keep`), else stays `("ea")`.
def xa_gtyp_join_ea(d1, d2, subst):
    if (al_truthy(xa_gtyp_ea_p(d1)) and al_truthy(xa_gtyp_eff_claim_neg_p(d2, subst))):
        return xa_gtyp_join_any_keep(d2, subst)
    elif (al_truthy(xa_gtyp_ea_p(d2)) and al_truthy(xa_gtyp_eff_claim_neg_p(d1, subst))):
        return xa_gtyp_join_any_keep(d1, subst)
    else:
        return ["ea"]

# Join of an inferred/eliminated gradual `any` (`nil`, not user-written `("ea")`) with the other branch's type: when
# the other side owes a negative effect obligation, runs `xa-gtyp-join-any-keep`'s guards and materializes the closed
# union with opaque `"__unk__"` instead of collapsing to the claiming member; otherwise stays `nil`.
def xa_gtyp_join_any_claim(d1, d2, subst):
    if ((d1 is None) and al_truthy(xa_gtyp_eff_claim_neg_p(d2, subst))):
        _k = xa_gtyp_join_any_keep(d2, subst)
        return xa_gtyp_mk_or_in(["__unk__", d2], subst)
    elif ((d2 is None) and al_truthy(xa_gtyp_eff_claim_neg_p(d1, subst))):
        _k = xa_gtyp_join_any_keep(d1, subst)
        return xa_gtyp_mk_or_in([d1, "__unk__"], subst)
    else:
        return None

# The claiming side `d` a join with `any` keeps, once message 18 admits the unknown side flowing into it
# (`xa-nt-gchk-refined-in`): the joined value may be the unknown one, so `(if c x use2)`, with `use2` taking and
# returning a `Port`, must not read `x`'s result as a `Port`. A `d` that also makes a positive effect claim or holds
# bottom (`xa-gtyp-eff-cast-bad-p`, a `(Router !pure)` field beside a `Port`-taking one) is refused: keeping it would
# cast the unknown side into that claim, and widening it to `any` would drop the obligation.
def xa_gtyp_join_any_keep(d, subst):
    _r = xa_nt_gchk_refined_in(None, d, xa_sb_get_val(" ?st0", subst), subst)
    if al_truthy(xa_gtyp_eff_cast_bad_p(d, subst)):
        raise RuntimeError(("Type error: a value of type any cannot be joined with " + (xa_gtyp_fmt_eval(d, subst, None) + ", which owes an effect obligation and makes an effect claim (give the unknown side a precise type)")))
    else:
        return d

# Result of a fold (`map-fold`, `pfold`) whose unknown side `u` (`("ea")`, `("ja" ...)`, or `nil`) meets concrete `d`:
# an explicit `("ea")` keeps a negative-obligation `d` (`xa-gtyp-join-any-keep`), while `"ja"` or inferred `nil` closes
# to an honest union instead of collapsing to `d`; a positive claim or bottom widens to `u`'s kind, else `d`.
def xa_gtyp_fold_unk_join(u, d, subst):
    if al_truthy(xa_gtyp_eff_claim_neg_p(d, subst)):
        if al_truthy(xa_gtyp_ea_p(u)):
            return xa_gtyp_join_any_keep(d, subst)
        elif al_truthy(xa_gtyp_ja_p(u)):
            return xa_gtyp_mk_or_in([u, d], subst)
        else:
            return xa_gtyp_join_any_claim(None, d, subst)
    elif al_truthy(xa_gtyp_claim_bot_p([d], subst)):
        if al_truthy(xa_gtyp_ea_p(u)):
            return ["ea"]
        else:
            return None
    else:
        return d

# Refuses calling (`funcall`, `apply`, `spawn` or a direct call, named `hn`) the `functionp`-refined type parameter
# `ft` once a generic re-check marks it as owing a negative effect obligation: its instance takes a refined newtype or
# trusts a pure callback, while neither the arguments nor the result are typed here. Returns t otherwise.
def xa_gtyp_tp_fn_neg_chk(hn, ft, state, subst):
    if al_truthy(xa_gtyp_eff_claim_neg_p(ft, subst)):
        raise RuntimeError(("Type error in " + (state[0] + (": " + (hn + (" cannot call functionp-refined type parameter of type " + (xa_gtyp_fmt_eval(ft, subst, None) + ", whose instance owes an effect obligation (give the parameter a precise function type)")))))))
    else:
        return True

# Refines a surviving closed-union member under a predicate outcome, matching scalar narrowing: a held `fixnump` makes
# `int`, `num`, or `"__unk__"` into `i64`; a held `integerp` / `numberp` makes `num` or `"__unk__"` into `int`; a held
# `f64p` / `stringp` / `symbolp` refines `"__unk__"` (and `f64p` refines `num`) to its scalar type; and a failed `f64p`
# or `integerp` / `numberp` narrows `num` to the remaining half.
def xa_gtyp_or_refine_mem(bn, m, truth):
    if (al_truthy(truth) and al_equal(m, "__unk__")):
        if al_equal(bn, "fixnump"):
            return "i64"
        elif (al_equal(bn, "integerp") or al_equal(bn, "numberp")):
            return "int"
        elif al_equal(bn, "f64p"):
            return "f64"
        elif al_equal(bn, "stringp"):
            return "str"
        elif al_equal(bn, "symbolp"):
            return "sym"
        else:
            return m
    elif (al_truthy(truth) and al_equal(bn, "fixnump") and (al_equal(m, "int") or al_equal(m, "num"))):
        return "i64"
    elif (not al_equal(m, "num")):
        return m
    elif al_equal(bn, "f64p"):
        if al_truthy(truth):
            return "f64"
        else:
            return "int"
    elif (al_equal(bn, "integerp") or al_equal(bn, "numberp")):
        if al_truthy(truth):
            return "int"
        else:
            return "f64"
    else:
        return m

# True when `hn` called with one argument is an unmodified compiler-generated struct or ADT predicate
# (`xa-gtyp-gen-pred-p`): it only tests its argument's tag, so a value owing a negative effect obligation may
# reach its `any` parameter without escaping, as `(Box-p u)` does when it narrows a `(or str Box)` union.
def xa_gtyp_gen_pred_call_p(hn, argc, state):
    n = (al_len(hn) if stringp(hn) else 0)
    return (
        (
            (
                (
                    (
                        lambda st0:
                            (
                                lambda base:
                                    (
                                        xa_gtyp_gen_pred_p(hn, base, state[1], st0)
                                        if al_truthy(al_or(xa_sb_has_p(("struct:" + base), st0), lambda: xa_sb_has_p(("data:" + base), st0)))
                                        else None
                                    )
                            )(al_sub(string_downcase(hn), 0, al_wrap((n - 2))))
                    )(state[3])
                    if (al_num_eq(al_at(hn, al_wrap((n - 1))), 112) or al_num_eq(al_at(hn, al_wrap((n - 1))), 80))
                    else None
                )
                if al_num_eq(al_at(hn, al_wrap((n - 2))), 45)
                else None
            )
            if (n > 2)
            else None
        )
        if al_num_eq(argc, 1)
        else None
    )

# Checks call arguments passed to an all-`any` signature: every actual must owe no negative effect obligation (`xa-gtyp-eff-claim-neg-p`), matching `xa-gtyp-chk-arg-pairs` on expected `nil` slots, and no function taking a refined newtype may meet the `any` parameter (message 18, `xa-nt-gchk-refined-unk`); a generated struct or ADT predicate is exempt (`xa-gtyp-gen-pred-call-p`).
def xa_gtyp_chk_any_args(hn, args, state, dyn):
    if al_truthy(xa_gtyp_gen_pred_call_p(hn, xa_list_len(args), state)):
        return dyn
    else:
        _nt = xa_nt_gchk_refined_unk(args, state, dyn)
        return xa_gtyp_chk_any_args_loop(hn, args, state, dyn)

# Worker of `xa-gtyp-chk-any-args` raising the direct call's type error on the first obligated actual.
def xa_gtyp_chk_any_args_loop(hn, args, state, dyn):
    if (args is None):
        return dyn
    else:
        ta = head(args)
        if al_truthy(xa_gtyp_eff_claim_neg_p(ta, head(dyn))):
            raise RuntimeError(("Type error in " + (state[0] + (": argument to " + (hn + (" expected any, got " + xa_gtyp_fmt_eval(ta, head(dyn), None)))))))
        else:
            return xa_gtyp_chk_any_args_loop(hn, tail(args), state, dyn)

# True when `tp` is an explicit user-written gradual `any` term `("ea")`.
def xa_gtyp_ea_p(tp):
    return (pairp(tp) and al_equal(head(tp), "ea"))

# True when `tp` is a join-synthesized gradual `any` term `("ja" ms)` carrying concrete source members (or `'over`).
def xa_gtyp_ja_p(tp):
    return (pairp(tp) and al_equal(head(tp), "ja"))

# Records `"nil"` in a join-synthesized `any` accumulator without charging the non-nil member budget.
# local
def xa_gtyp_ja_add_nil(acc):
    if (al_eq(acc, sym("ea")) or al_eq(acc, sym("any")) or al_eq(acc, sym("over"))):
        return acc
    elif al_truthy(xa_air_h2l_bce_mem_p("nil", head(acc))):
        return acc
    else:
        return cons(cons("nil", head(acc)), tail(acc))

# Adds one member to a join-synthesized `any` accumulator `(rev-members . non-nil-count)` capped at `xa-gtyp-or-lim`;
# explicit `("ea")` promotes to `'ea`, inferred `nil` poisons to `'any`, and exceeding the budget marks `'over`.
def xa_gtyp_ja_add(m, acc):
    if al_eq(acc, sym("ea")):
        return sym("ea")
    elif al_truthy(xa_gtyp_ea_p(m)):
        return sym("ea")
    elif al_eq(acc, sym("any")):
        return sym("any")
    elif (m is None):
        return sym("any")
    elif al_eq(acc, sym("over")):
        return sym("over")
    elif al_equal(m, "__err__"):
        return acc
    elif al_truthy(xa_gtyp_ja_p(m)):
        if al_eq(nth(1, m), sym("over")):
            return sym("over")
        else:
            return xa_gtyp_ja_add_list(nth(1, m), acc)
    elif (pairp(m) and al_equal(head(m), "?")):
        return xa_gtyp_ja_add(nth(1, m), xa_gtyp_ja_add_nil(acc))
    elif (pairp(m) and al_equal(head(m), "or")):
        return xa_gtyp_ja_add_list(nth(1, m), acc)
    elif al_truthy(xa_air_h2l_bce_mem_p(m, head(acc))):
        return acc
    elif al_equal(m, "nil"):
        return cons(cons("nil", head(acc)), tail(acc))
    elif (tail(acc) >= xa_gtyp_or_lim()):
        return sym("over")
    else:
        return cons(cons(m, head(acc)), (tail(acc) + 1))

# Folds a member list into a join-synthesized `any` accumulator.
def xa_gtyp_ja_add_list(ms, acc):
    if (ms is None):
        return acc
    else:
        return xa_gtyp_ja_add_list(tail(ms), xa_gtyp_ja_add(head(ms), acc))

# Builds a join-synthesized gradual `any` term `("ja" ms)` (or `("ja" 'over)` past the union or deep-size budget,
# `("ea")` when poisoned by explicit `any`, or `nil` when poisoned by inferred `nil` or empty).
def xa_gtyp_mk_ja(ms):
    acc = xa_gtyp_ja_add_list(ms, cons(None, 0))
    if al_eq(acc, sym("ea")):
        return ["ea"]
    elif al_eq(acc, sym("any")):
        return None
    elif al_eq(acc, sym("over")):
        return ["ja", sym("over")]
    elif (head(acc) is None):
        return None
    else:
        rs = reverse(head(acc))
        if (xa_gtyp_sexp_n([rs], 0, xa_gtyp_ja_deep_lim()) > xa_gtyp_ja_deep_lim()):
            return ["ja", sym("over")]
        else:
            return ["ja", rs]

# Deep-size cap (cons cells, nested join provenance included) of the member list one `("ja" ms)` may carry; a larger
# list collapses to the fail-closed `("ja" 'over)`, so `"ja"` (one node in the size budget) never hides growth.
def xa_gtyp_ja_deep_lim():
    return 256

# Counts the cons cells of the trees on worklist `stk`, stopping once the count passes `lim`.
def xa_gtyp_sexp_n(stk, n, lim):
    if (stk is None):
        return n
    elif (n > lim):
        return n
    elif pairp(head(stk)):
        return xa_gtyp_sexp_n(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), (n + 1), lim)
    else:
        return xa_gtyp_sexp_n(tail(stk), n, lim)

# Drops `"nil"` entries from a member list tail-recursively.
def xa_gtyp_drop_nil_loop(ms, acc):
    if (ms is None):
        return reverse(acc)
    elif al_equal(head(ms), "nil"):
        return xa_gtyp_drop_nil_loop(tail(ms), acc)
    else:
        return xa_gtyp_drop_nil_loop(tail(ms), cons(head(ms), acc))

# Removes `"nil"` from a join-synthesized `("ja" ms)` term for truthy short-circuit positions (`or` non-last operands
# and non-default test-only `cond` clauses), collapsing a lone survivor to itself and an all-`nil` set to `"__err__"`.
def xa_gtyp_ja_strip_nil(tp):
    if (not al_truthy(xa_gtyp_ja_p(tp))):
        return tp
    else:
        ms = nth(1, tp)
        if al_eq(ms, sym("over")):
            return tp
        else:
            rs = xa_gtyp_drop_nil_loop(ms, None)
            if (rs is None):
                return "__err__"
            elif (tail(rs) is None):
                return head(rs)
            else:
                return ["ja", rs]

# Joins two dereferenced branch/slot types when at least one is join-synthesized `("ja" ...)` and neither is explicit
# `any` (`("ea")`) or inferred `nil`: materializes the honest closed union when the other side owes a negative effect
# obligation, otherwise extends the join-synthesized provenance.
def xa_gtyp_join_ja(d1, d2, subst):
    if (al_truthy(xa_gtyp_ja_p(d1)) and al_truthy(xa_gtyp_ja_p(d2))):
        return xa_gtyp_mk_ja([d1, d2])
    elif (al_truthy(xa_gtyp_eff_claim_neg_p(d1, subst)) or al_truthy(xa_gtyp_eff_claim_neg_p(d2, subst))):
        return xa_gtyp_mk_or_in([d1, d2], subst)
    else:
        return xa_gtyp_mk_ja([d1, d2])

# Narrows a join-synthesized `("ja" ms)` local through 1-arg builtin predicate `bn`: container/callable/`pidp` tests
# filter `ms` member by member (keeping `"ja"` provenance instead of widening to bare `"pair"`/`"vec"`/`"fn"`, and
# leaving `'over` un-widened), while scalar tests narrow like `nil`.
def xa_gtyp_narrow_ja_pred(bn, inner, isopt, truth, st0):
    if al_truthy(xa_str_in(bn, "pairp", "vecp", "__xa_plain_vec_p", "mapp", "pvecp", "functionp", "futurep", "pidp")):
        ms = nth(1, inner)
        if (pairp(ms) is None):
            return None
        elif al_truthy(truth):
            sel = xa_gtyp_or_filter_may(bn, ms, st0, None)
            if (sel is None):
                return None
            else:
                return cons(True, ["ja", sel])
        else:
            sel = xa_gtyp_or_filter_keep(bn, ms, st0, None)
            if al_equal(sel, ms):
                return None
            elif ((sel is None) and (isopt is None)):
                return None
            else:
                return cons(True, ["ja", (cons("nil", sel) if al_truthy(isopt) else sel)])
    else:
        return xa_gtyp_narrow_pred_type(bn, None, truth, st0)

