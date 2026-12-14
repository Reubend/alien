# [Alien pure view (python) | 172 fns, 0 structs | 0 effectful]
from __future__ import annotations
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

# Sub-effecting check: returns `t` when actual effect `eff1` is permitted by expected effect `eff2`
# (an unconstrained `nil` actual effect cannot satisfy an explicit monomorphic effect bound).
def xa_gtyp_eff_sub_p(eff1, eff2):
    if (eff2 is None):
        return True
    elif al_truthy(xa_gtyp_evars_has_euv_p(nth(2, eff2))):
        return True
    elif (eff1 is None):
        return None
    else:
        return (
            xa_gtyp_evars_subset_p(nth(2, eff1), nth(2, eff2))
            if al_equal((nth(1, eff1) & nth(1, eff2)), nth(1, eff1))
            else None
        )

# True when an effect record pins a DEFINITE effect (a capability set, `!pure` or a rigid effect variable) rather
# than `!dyn`, which already admits every effect, or an instantiated call-site placeholder still to be bound.
def xa_gtyp_eff_definite_p(ef):
    return (
        pairp(ef) and
        (
            al_equal(head(ef), "eff") and
            (al_equal((nth(1, ef) & 256), 0) and al_bool((xa_gtyp_evars_has_euv_p(nth(2, ef)) is None)))
        )
    )

# True when type `t0` (bound unification variables followed through `subst`) makes a definite effect claim in a
# POSITIVE position: a nominal effect argument (`(Router !pure)`) or a function type's effect (`(fn (i64) i64 !e)`)
# that is `xa-gtyp-eff-definite-p`, wherever the holder reads a value of the type (the type itself, a function's
# effect and result, a container's elements) or receives one back through a callback (a parameter of a parameter).
# A user nominal whose declared fields make such a claim (`xa-gtyp-nom-claim-p`) and a type parameter a generic
# re-check marks (`xa-gtyp-tp-marked-p`, or `xa-gtyp-tp-nmarked-p` in the negative reading) claim too. A function's own parameters are negative: they only constrain
# what the holder passes in. Effects are erased at runtime, so no value of unknown type may be cast to such a type:
# a `(Router !pure)` forged from `any` would let an effect-tracked call through it run its real effect uncharged.
def xa_gtyp_eff_claim_p(stk, subst, n):
    return xa_gtyp_eff_claim_pol_p(xa_gtyp_claim_push_pol(stk, True, None), subst, n)

# Pushes each type of `xs` onto worklist `rem` as a `(type . positive-p)` item of polarity `pol`.
def xa_gtyp_claim_push_pol(xs, pol, rem):
    if (pairp(xs) is None):
        return rem
    else:
        return xa_gtyp_claim_push_pol(tail(xs), pol, cons(cons(head(xs), pol), rem))

# Pushes each type argument of a `("g"/"m" name args)` term onto `xa-gtyp-eff-claim-pol-p`'s worklist using
# that parameter's computed variance (`'strict` pushes both polarities, `'contra` flips `pos`).
def xa_gtyp_claim_push_g(name, args, pos, idx, subst, rem):
    if (pairp(args) is None):
        return rem
    else:
        m = xa_gtyp_inv_mode_at(name, xa_gtyp_inv_mode(name), idx, subst)
        a = head(args)
        rem1 = (cons(cons(a, True), cons(cons(a, None), rem)) if al_eq(m, sym("strict")) else (cons(cons(a, al_bool((not al_truthy(pos)))), rem) if al_eq(m, sym("contra")) else cons(cons(a, pos), rem)))
        return xa_gtyp_claim_push_g(name, tail(args), pos, (idx + 1), subst, rem1)

# Worker of `xa-gtyp-eff-claim-p` over `(type . positive-p)` items; a function type's parameters flip polarity,
# parameterized containers/nominals apply each argument position's computed variance (`xa-gtyp-claim-push-g`), and a
# user nominal claims through the table of its item's polarity (`xa-gtyp-nom-pol-claim-p`).
def xa_gtyp_eff_claim_pol_p(stk, subst, n):
    if (stk is None):
        return None
    else:
        it = head(stk)
        t0 = xa_gtyp_deref(head(it), subst)
        pos = tail(it)
        rem = tail(stk)
        if (n > (4 * xa_gtyp_size_lim())):
            return True
        elif (pairp(t0) is None):
            if (stringp(t0) and al_truthy(xa_gtyp_nom_pol_claim_p(t0, pos, subst))):
                return True
            else:
                return xa_gtyp_eff_claim_pol_p(rem, subst, (n + 1))
        elif al_equal(head(t0), "eff"):
            if (al_truthy(pos) and al_truthy(xa_gtyp_eff_definite_p(t0))):
                return True
            else:
                return xa_gtyp_eff_claim_pol_p(rem, subst, (n + 1))
        elif al_equal(head(t0), "fn"):
            if (al_truthy(pos) and al_truthy(xa_gtyp_eff_definite_p(xa_gtyp_fn_eff(t0)))):
                return True
            else:
                return xa_gtyp_eff_claim_pol_p(cons(cons(nth(2, t0), pos), xa_gtyp_claim_push_pol(nth(1, t0), al_bool((not al_truthy(pos))), rem)), subst, (n + 1))
        elif (al_equal(head(t0), "g") or al_equal(head(t0), "m")):
            if al_truthy(xa_gtyp_nom_pol_claim_p(t0, pos, subst)):
                return True
            else:
                lits = xa_nth_safe(3, t0)
                return xa_gtyp_eff_claim_pol_p(xa_gtyp_claim_push_g(nth(1, t0), nth(2, t0), pos, 0, subst, (xa_gtyp_claim_push_pol(lits, pos, rem) if pairp(lits) else rem)), subst, (n + 1))
        elif al_equal(head(t0), "tp"):
            if al_truthy((
                xa_gtyp_tp_marked_p(nth(1, t0), subst)
                if al_truthy(pos)
                else xa_gtyp_tp_nmarked_p(nth(1, t0), subst)
            )):
                return True
            else:
                return xa_gtyp_eff_claim_pol_p(rem, subst, (n + 1))
        elif al_equal(head(t0), "h"):
            lits = xa_nth_safe(2, t0)
            return xa_gtyp_eff_claim_pol_p(xa_gtyp_claim_push_pol(xa_gtyp_het_obl(t0), pos, (xa_gtyp_claim_push_pol(lits, pos, rem) if pairp(lits) else rem)), subst, (n + 1))
        elif (al_equal(head(t0), "or") or al_equal(head(t0), "values")):
            return xa_gtyp_eff_claim_pol_p(xa_gtyp_claim_push_pol(nth(1, t0), pos, rem), subst, (n + 1))
        elif al_equal(head(t0), "?"):
            return xa_gtyp_eff_claim_pol_p(cons(cons(nth(1, t0), pos), rem), subst, (n + 1))
        elif al_equal(head(t0), "u"):
            return xa_gtyp_eff_claim_pol_p(cons(cons(nth(1, t0), pos), cons(cons(nth(2, t0), pos), rem)), subst, (n + 1))
        elif al_equal(head(t0), "vn"):
            return xa_gtyp_eff_claim_pol_p(cons(cons(nth(2, t0), pos), rem), subst, (n + 1))
        else:
            return xa_gtyp_eff_claim_pol_p(rem, subst, (n + 1))

# True when an unknown actual (`any`, or the bare `fn` / container name standing for every instance) may NOT be
# cast to expected type `t2` because `t2` makes a definite effect claim (`xa-gtyp-eff-claim-p`).
def xa_gtyp_eff_cast_bad_p(t2, subst):
    return (
        (
            al_or(xa_gtyp_claim_bot_p([t2], subst), lambda: xa_gtrec_cast_bad_p(t2, subst))
            if (not al_equal(t2, "__err__"))
            else None
        )
        if (not (t2 is None))
        else None
    )

# True when a type in `ts` makes a definite effect claim (`xa-gtyp-eff-claim-p`) or holds a bottom slot `"__err__"` in
# a POSITIVE position (bound unification variables followed): a bottom slot claims its values never exist, which no
# unknown or wider value satisfies, so every guard keeping a claiming type against `any` must keep bottom out too.
def xa_gtyp_claim_bot_p(ts, subst):
    return al_or(
        xa_gtyp_eff_claim_p(ts, subst, 0),
        lambda: xa_gtyp_bot_pos_loop(xa_gtyp_claim_push_pol(ts, True, None), subst, 0, None)
    )

# Worker of `xa-gtyp-claim-bot-p` over `(type . positive-p)` items (a function type's parameters flip polarity, the
# top-level bottom of an item counts only below the root), true on a positive `"__err__"` below the root.
def xa_gtyp_bot_pos_loop(stk, subst, n, seen):
    if (stk is None):
        return None
    else:
        it = head(stk)
        raw = head(it)
        pos = tail(it)
        mk = (
            (str(xa_gtyp_uv_key(nth(1, raw))) + ("+" if al_truthy(pos) else "-"))
            if (pairp(raw) and al_equal(head(raw), "uv") and pairp(tail(raw)))
            else None
        )
        t0 = (
            None
            if ((not (mk is None)) and (not (xa_sb_has_p(mk, seen) is None)))
            else xa_gtyp_deref(raw, subst)
        )
        seen_2 = (seen if (mk is None) else xa_avl_put(mk, True, seen))
        rem = tail(stk)
        if (n > (4 * xa_gtyp_size_lim())):
            return True
        elif (pairp(t0) is None):
            if (al_truthy(pos) and al_equal(t0, "__err__") and (n > 0)):
                return True
            else:
                return xa_gtyp_bot_pos_loop(rem, subst, (n + 1), seen_2)
        elif al_equal(head(t0), "fn"):
            return xa_gtyp_bot_pos_loop(cons(cons(nth(2, t0), pos), xa_gtyp_claim_push_pol(nth(1, t0), al_bool((not al_truthy(pos))), rem)), subst, (n + 1), seen_2)
        elif (al_equal(head(t0), "g") or al_equal(head(t0), "m")):
            lits = xa_nth_safe(3, t0)
            return xa_gtyp_bot_pos_loop(xa_gtyp_claim_push_g(nth(1, t0), nth(2, t0), pos, 0, subst, (xa_gtyp_claim_push_pol(lits, pos, rem) if pairp(lits) else rem)), subst, (n + 1), seen_2)
        elif al_equal(head(t0), "h"):
            lits = xa_nth_safe(2, t0)
            return xa_gtyp_bot_pos_loop((xa_gtyp_claim_push_pol(lits, pos, rem) if pairp(lits) else rem), subst, (n + 1), seen_2)
        elif (al_equal(head(t0), "or") or al_equal(head(t0), "values")):
            return xa_gtyp_bot_pos_loop(xa_gtyp_claim_push_pol(nth(1, t0), pos, rem), subst, (n + 1), seen_2)
        elif al_equal(head(t0), "?"):
            return xa_gtyp_bot_pos_loop(cons(cons(nth(1, t0), pos), rem), subst, (n + 1), seen_2)
        elif al_equal(head(t0), "u"):
            return xa_gtyp_bot_pos_loop(cons(cons(nth(1, t0), pos), cons(cons(nth(2, t0), pos), rem)), subst, (n + 1), seen_2)
        elif al_equal(head(t0), "vn"):
            return xa_gtyp_bot_pos_loop(cons(cons(nth(2, t0), pos), rem), subst, (n + 1), seen_2)
        else:
            return xa_gtyp_bot_pos_loop(rem, subst, (n + 1), seen_2)

# True when unification variable key `key` is RIGID in `subst`: its binding was fixed by a receiver (it flowed into a
# type holding bottom), so its bottom slots must stay empty and are never refilled.
def xa_gtyp_rigid_key_p(key, subst):
    rs = subst.get(" ?rigid")
    return (al_bool((not (rs is None))) and al_bool((not (xa_sb_has_p(key, rs) is None))))

# `subst` with unification variable key `key` marked rigid (`xa-gtyp-rigid-key-p`).
def xa_gtyp_rigid_mark(key, subst):
    return xa_avl_put(" ?rigid", xa_avl_put(key, True, subst.get(" ?rigid")), subst)

# The binding key of the chain end of the raw term `r` when `r` is a bound, non-rigid unification variable whose binding
# holds bottom (`xa-gtyp-has-bot-p`), else nil: such a FLEXIBLE binding only ever took values in, so a further value
# refills its bottom slots (`xa-gtyp-bot-fill`).
def xa_gtyp_flex_bot_key(r, subst):
    if (pairp(r) and
        al_equal(head(r), "uv") and
        pairp(tail(r)) and
        (not (subst.get(xa_gtyp_uv_key(nth(1, r))) is None))):
        key = xa_gtyp_uv_key(nth(1, xa_gtyp_uv_chain_end(r, subst)))
        if ((xa_gtyp_rigid_key_p(key, subst) is None) and
            al_truthy(xa_gtyp_has_bot_p(subst.get(key), subst))):
            return key
        else:
            return None
    else:
        return None

# True when an invariant or contravariant argument of `("g"/"m" name args)` claims in either polarity, so a branch join or bare `let` annotation must keep that contract.
def xa_gtyp_eff_erase_args_bad_p(name, mode, args, idx, subst):
    if (pairp(args) is None):
        return None
    else:
        m = xa_gtyp_inv_mode_at(name, mode, idx, subst)
        if ((al_eq(m, sym("strict")) or al_eq(m, sym("contra"))) and
            al_truthy(xa_gtyp_eff_claim_either_p(head(args), subst))):
            return True
        else:
            return xa_gtyp_eff_erase_args_bad_p(name, mode, tail(args), (idx + 1), subst)

# Wrapper testing whether collapsing `t1` (`("g"/"m" name args)` or `("vn" ...)`) to a bare type string discards an
# invariant or contravariant definite effect claim, or a negative effect obligation its readers would see as `any`
# (`xa-gtyp-erase-neg-p`, `(list pure-g)` as `list`, `(vec pure-g 1)` as `vec`).
def xa_gtyp_eff_erase_bad_p(t1, subst):
    return al_or(
        (xa_gtyp_eff_claim_neg_p(nth(2, t1), subst) if al_truthy(xa_gtyp_vn_p(t1)) else None),
        lambda: (
            (
                al_or(
                    xa_gtyp_eff_erase_args_bad_p(nth(1, t1), xa_gtyp_inv_mode(nth(1, t1)), nth(2, t1), 0, subst),
                    lambda: xa_gtyp_erase_neg_p(t1, subst)
                )
                if (al_equal(head(t1), "g") or al_equal(head(t1), "m"))
                else None
            )
            if pairp(t1)
            else None
        )
    )

# Binds every unbound unification variable inside expected type `t2` to `any` when an unknown actual meets it,
# as when `(g x)` passes an `any` to the open parameter of `(lambda (y) y)`, or `(pick x r)` of
# `(def (pick A) ((xs (list A)) (d A)) -> A ...)` an `any` or bare-`list` `x`. A variable that absorbed an unknown
# value is `any` from then on, exactly as one meeting a heterogeneous slot is: binding it later to `(Router !pure)`
# (here through `d`) would let every value it types, the unknown one included, pass for a pure router. A variable
# already bound is left alone, except that a flexible binding holding bottom (`xa-gtyp-flex-bot-key`) has its bottom
# slots refilled with `any`: `(pick (None) x)` with an unknown `x` is an `(Opt any)`, never an `(Opt __err__)`.
def xa_gtyp_absorb_unk_deep(t2, subst):
    return xa_gtyp_absorb_deep_loop([t2], subst, 0)

# Worker of `xa-gtyp-absorb-unk-deep` over a worklist of type terms (bounded by 4x `xa-gtyp-size-lim` nodes).
def xa_gtyp_absorb_deep_loop(stk, subst, n):
    if (stk is None):
        return subst
    else:
        _c = xa_gtyp_size_chk_in(n, (4 * xa_gtyp_size_lim()), subst)
        fk = xa_gtyp_flex_bot_key(head(stk), subst)
        subst_2 = (
            subst
            if (fk is None)
            else xa_avl_put(
                fk,
                xa_gtyp_resolve_eval(xa_gtyp_bot_fill(None, subst.get(fk), subst), subst, None),
                subst
            )
        )
        t0 = xa_gtyp_deref(head(stk), subst_2)
        rem = tail(stk)
        if (pairp(t0) is None):
            return xa_gtyp_absorb_deep_loop(rem, subst_2, (n + 1))
        elif al_equal(head(t0), "uv"):
            return xa_gtyp_absorb_deep_loop(rem, xa_avl_put(xa_gtyp_uv_key(nth(1, t0)), None, subst_2), (n + 1))
        elif (al_equal(head(t0), "g") or al_equal(head(t0), "m")):
            lits = xa_nth_safe(3, t0)
            return xa_gtyp_absorb_deep_loop(xa_rev_prepend(nth(2, t0), (xa_rev_prepend(lits, rem) if pairp(lits) else rem)), subst_2, (n + 1))
        elif al_equal(head(t0), "fn"):
            return xa_gtyp_absorb_deep_loop(cons(nth(2, t0), xa_rev_prepend(nth(1, t0), rem)), subst_2, (n + 1))
        elif al_equal(head(t0), "h"):
            lits = xa_nth_safe(2, t0)
            return xa_gtyp_absorb_deep_loop((xa_rev_prepend(lits, rem) if pairp(lits) else rem), subst_2, (n + 1))
        elif (al_equal(head(t0), "or") or al_equal(head(t0), "values")):
            return xa_gtyp_absorb_deep_loop(xa_rev_prepend(nth(1, t0), rem), subst_2, (n + 1))
        elif al_equal(head(t0), "?"):
            return xa_gtyp_absorb_deep_loop(cons(nth(1, t0), rem), subst_2, (n + 1))
        elif al_equal(head(t0), "u"):
            return xa_gtyp_absorb_deep_loop(cons(nth(1, t0), cons(nth(2, t0), rem)), subst_2, (n + 1))
        elif al_equal(head(t0), "vn"):
            return xa_gtyp_absorb_deep_loop(cons(nth(2, t0), rem), xa_vlu_tx_absorb_slot(nth(3, t0), subst_2), (n + 1))
        else:
            return xa_gtyp_absorb_deep_loop(rem, subst_2, (n + 1))

# Name of the user nominal a resolved term refers to: the `"struct:<name>"` string a struct or ADT evaluates to
# (`"data:"` / `"adt:"` too), the nominal code `"nt:<name>:<rk>"` of a newtype, or the head of a `("g" name args)`
# application; else nil.
def xa_gtyp_claim_nom_name(t0):
    if stringp(t0):
        n = al_len(t0)
        if ((n > 7) and al_truthy(string_eq_at(t0, 0, "struct:"))):
            return al_sub(t0, 7, n)
        elif ((n > 5) and al_truthy(string_eq_at(t0, 0, "data:"))):
            return al_sub(t0, 5, n)
        elif ((n > 4) and al_truthy(string_eq_at(t0, 0, "adt:"))):
            return al_sub(t0, 4, n)
        elif al_truthy(xa_nt_code_p(t0)):
            return xa_nt_code_name(t0)
        else:
            return None
    elif (pairp(t0) and (al_equal(head(t0), "g") or al_equal(head(t0), "m")) and stringp(nth(1, t0))):
        return nth(1, t0)
    else:
        return None

# True when the user nominal `t0` names is in the effect-claim table `xa-gtyp-init-dyn` seeds into `subst` under
# `" ?eclaims"` (`xa-gtyp-claim-noms`): one of its declared fields, such as the `r` of
# `(struct Holder2 (r (Router !pure)))`, makes a definite effect claim no type argument of it covers.
def xa_gtyp_nom_claim_p(t0, subst):
    return xa_gtyp_nom_tbl_claim_p(t0, " ?eclaims", subst)

# True when the user nominal `t0` names is in the NEGATIVE effect-claim table (`" ?enclaims"`): a declared field owes
# an obligation its holder must supply, as `(struct Box (f (fn ((fn (i64) i64 !pure)) i64)))` makes every caller of
# `f` pass a pure callback, so a Box escaping into `any` would let an index read hand `f` an impure one.
def xa_gtyp_nom_negclaim_p(t0, subst):
    return xa_gtyp_nom_tbl_claim_p(t0, " ?enclaims", subst)

# The nominal claim read in polarity `pos`: the positive table for a positive item, the negative table otherwise.
def xa_gtyp_nom_pol_claim_p(t0, pos, subst):
    if al_truthy(pos):
        return xa_gtyp_nom_claim_p(t0, subst)
    else:
        return xa_gtyp_nom_negclaim_p(t0, subst)

# True when the user nominal `t0` names is an entry of the claim table stored under `key` in `subst`.
def xa_gtyp_nom_tbl_claim_p(t0, key, subst):
    tbl = (None if (subst is None) else subst.get(key))
    return (
        (
            lambda nm:
                (al_bool((not (nm is None))) and al_bool((not (tbl.get(nm) is None))))
        )(xa_gtyp_claim_nom_name(t0))
        if (not (tbl is None))
        else None
    )

# True when rigid type parameter `nm` (or the root of a derived opaque pair) is marked effect-carrying in `subst`
# (`" ?efftp"`, seeded by `xa-gtyp-init-dyn` for the generic re-check `xa-gtyp-eff-tp-recheck` runs on claiming calls).
def xa_gtyp_tp_marked_p(nm, subst):
    ms = (None if (subst is None) else subst.get(" ?efftp"))
    root = xa_gtyp_tp_root_name(nm)
    return ((xa_sb_has_p(root, ms) if (not al_equal(root, "")) else None) if (not (ms is None)) else None)

# True when rigid type parameter `nm` (or the root of a derived opaque pair) is marked as owing a negative effect
# obligation (`" ?effntp"`): the re-check of a generic a call instantiates with such a type, as `(launder pure-g)`.
def xa_gtyp_tp_nmarked_p(nm, subst):
    ms = (None if (subst is None) else subst.get(" ?effntp"))
    root = xa_gtyp_tp_root_name(nm)
    return ((xa_sb_has_p(root, ms) if (not al_equal(root, "")) else None) if (not (ms is None)) else None)

# Joins two field-use variances in the lattice `'none < ('cov, 'contra) < 'inv` (`'invt`, invariant for type parameters but effect-transparent, normalizes to `'inv` at the parameter).
def xa_gtyp_var_join(v1, v2):
    if al_eq(v1, sym("none")):
        return v2
    elif al_eq(v2, sym("none")):
        return v1
    elif al_eq(v1, v2):
        return v1
    else:
        return sym("inv")

# Composes an enclosing polarity `outer` with a nested parameter variance `inner` (`contra * contra = cov`).
def xa_gtyp_var_compose(outer, inner):
    if (al_eq(outer, sym("none")) or al_eq(inner, sym("none"))):
        return sym("none")
    elif (al_eq(outer, sym("inv")) or
        al_eq(inner, sym("inv")) or
        al_eq(outer, sym("invt")) or
        al_eq(inner, sym("invt"))):
        return sym("inv")
    elif al_eq(outer, sym("cov")):
        return inner
    elif al_eq(inner, sym("cov")):
        return outer
    else:
        return sym("cov")

# Builds a list of `n` `'none` entries as the initial variance vector for a generic struct or ADT.
def xa_gtyp_tvar_init_list(n, acc):
    if (n <= 0):
        return acc
    else:
        return xa_gtyp_tvar_init_list((n - 1), cons(sym("none"), acc))

# Collects `(name tparams raw-fields)` records for every generic `" ?typmeta:<name>"` in `st0` and seeds
# `tbl` with all-`'none` variance lists, returning `(decls . tbl)`.
def xa_gtyp_tvar_decls(keys, st0, decls, tbl):
    if (keys is None):
        return cons(decls, tbl)
    else:
        k = head(keys)
        if (stringp(k) and (al_len(k) > 10) and al_truthy(string_eq_at(k, 0, " ?typmeta:"))):
            tm = st0.get(k)
            ntp = nth(0, tm)
            if (numberp(ntp) and (ntp > 0)):
                nm = al_sub(k, 10, al_len(k))
                tps = nth(1, tm)
                raws = (xa_data_vars_raw_types(nth(2, tm), None) if al_truthy(xa_nth_safe(3, tm)) else nth(2, tm))
                return xa_gtyp_tvar_decls(tail(keys), st0, cons([nm, tps, raws], decls), xa_avl_put(nm, xa_gtyp_tvar_init_list(xa_list_len(tps), None), tbl))
            else:
                return xa_gtyp_tvar_decls(tail(keys), st0, decls, tbl)
        else:
            return xa_gtyp_tvar_decls(tail(keys), st0, decls, tbl)

# Seeds a per-declaration parameter->variance AVL map from formal names `tps` and their current variances `vs`.
def xa_gtyp_tvar_vmap_seed(tps, vs, acc):
    if ((tps is None) or (vs is None)):
        return acc
    else:
        return xa_gtyp_tvar_vmap_seed(tail(tps), tail(vs), xa_avl_put(head(tps), head(vs), acc))

# Reads back the ordered variance list for `tps` from `vmap`.
def xa_gtyp_tvar_vmap_read(tps, vmap, acc):
    if (tps is None):
        return reverse(acc)
    else:
        hit = xa_avl_get(head(tps), vmap)
        return xa_gtyp_tvar_vmap_read(tail(tps), vmap, cons((sym("inv") if (hit is None) else tail(hit)), acc))

# Pushes each raw type expression in `xs` onto worklist `rem` with polarity `pol` (skipping `'none`).
def xa_gtyp_tvar_push_pol(xs, pol, rem):
    if ((pairp(xs) is None) or al_eq(pol, sym("none"))):
        return rem
    else:
        return xa_gtyp_tvar_push_pol(tail(xs), pol, cons(cons(head(xs), pol), rem))

# Pushes arguments `args` of a user generic application using its current parameter variances `vs` composed
# with `pol`, skipping positions whose composed variance is `'none`.
def xa_gtyp_tvar_push_nom(args, vs, pol, rem):
    if ((pairp(args) is None) or (pairp(vs) is None)):
        return rem
    else:
        p1 = xa_gtyp_var_compose(pol, head(vs))
        return xa_gtyp_tvar_push_nom(tail(args), tail(vs), pol, (rem if al_eq(p1, sym("none")) else cons(cons(head(args), p1), rem)))

# Marks every parameter in `tps` as `'inv` (fail-closed fallback on worklist budget exhaustion).
def xa_gtyp_tvar_all_inv(tps, acc):
    if (tps is None):
        return acc
    else:
        return xa_gtyp_tvar_all_inv(tail(tps), xa_avl_put(head(tps), sym("inv"), acc))

# Explicit-stack walk over `(raw-type . polarity)` items updating `vmap` for one generic struct or ADT under
# the current module variance table `tbl`. Builtin `pid` and mutable `!vec`/`!map` force `'inv`, `fn` params
# flip polarity, immutable containers preserve polarity, and unknown nominals or budget overflow fail closed.
def xa_gtyp_tvar_walk(stk, tps, tbl, vmap, n):
    if (stk is None):
        return vmap
    elif (n > (4 * xa_gtyp_size_lim())):
        return xa_gtyp_tvar_all_inv(tps, None)
    else:
        it = head(stk)
        x = head(it)
        pol = tail(it)
        rem = tail(stk)
        if ((x is None) or al_eq(pol, sym("none"))):
            return xa_gtyp_tvar_walk(rem, tps, tbl, vmap, (n + 1))
        elif symbolp(x):
            low = string_downcase(str(x))
            hit = xa_avl_get(low, vmap)
            return xa_gtyp_tvar_walk(rem, tps, tbl, (
                vmap
                if (hit is None)
                else xa_avl_put(low, xa_gtyp_var_join(tail(hit), (sym("inv") if al_eq(pol, sym("invt")) else pol)), vmap)
            ), (n + 1))
        elif (pairp(x) is None):
            return xa_gtyp_tvar_walk(rem, tps, tbl, vmap, (n + 1))
        elif al_truthy(xa_eff_list_targ_p(x)):
            return xa_gtyp_tvar_walk(xa_gtyp_tvar_push_pol(x, pol, rem), tps, tbl, vmap, (n + 1))
        elif (al_truthy(xa_proper_list_p(x)) and symbolp(head(x))):
            hs = string_downcase(str(head(x)))
            args = tail(x)
            if al_equal(hs, "fn"):
                fps = xa_nth_safe(0, args)
                fret = xa_nth_safe(1, args)
                feff = xa_nth_safe(2, args)
                r1 = (
                    rem
                    if (feff is None)
                    else cons(cons(feff, (sym("cov") if al_eq(pol, sym("invt")) else pol)), rem)
                )
                r2 = cons(cons(fret, pol), r1)
                r3 = (
                    xa_gtyp_tvar_push_pol(fps, xa_gtyp_var_compose(pol, sym("contra")), r2)
                    if al_truthy(xa_proper_list_p(fps))
                    else r2
                )
                return xa_gtyp_tvar_walk(r3, tps, tbl, vmap, (n + 1))
            elif al_truthy(xa_str_in(hs, "pid", "!vec", "!map")):
                return xa_gtyp_tvar_walk(xa_gtyp_tvar_push_pol(args, sym("inv"), rem), tps, tbl, vmap, (n + 1))
            elif al_truthy(xa_str_in(hs, "pair", "tuple", "future")):
                return xa_gtyp_tvar_walk(xa_gtyp_tvar_push_pol(args, sym("invt"), rem), tps, tbl, vmap, (n + 1))
            elif al_equal(hs, "map"):
                return xa_gtyp_tvar_walk(xa_gtyp_tvar_push_map(args, pol, rem), tps, tbl, vmap, (n + 1))
            elif al_truthy(xa_str_in(hs, "vec", "list", "pvec", "?", "or", "values")):
                return xa_gtyp_tvar_walk(xa_gtyp_tvar_push_pol(args, pol, rem), tps, tbl, vmap, (n + 1))
            elif al_truthy(xa_str_in(hs, "record", "!record")):
                return xa_gtyp_tvar_walk(xa_gtyp_tvar_push_pol(xa_rec_raw_field_types(x), (pol if al_equal(hs, "record") else sym("inv")), rem), tps, tbl, vmap, (n + 1))
            elif al_equal(hs, "struct"):
                return xa_gtyp_tvar_walk(rem, tps, tbl, vmap, (n + 1))
            else:
                hit = xa_avl_get(hs, tbl)
                if ((not (hit is None)) and al_equal(xa_list_len(tail(hit)), xa_list_len(args))):
                    return xa_gtyp_tvar_walk(xa_gtyp_tvar_push_nom(args, tail(hit), pol, rem), tps, tbl, vmap, (n + 1))
                else:
                    return xa_gtyp_tvar_walk(xa_gtyp_tvar_push_pol(args, sym("inv"), rem), tps, tbl, vmap, (n + 1))
        else:
            return xa_gtyp_tvar_walk(cons(cons(head(x), sym("inv")), cons(cons(tail(x), sym("inv")), rem)), tps, tbl, vmap, (n + 1))

# One fixpoint pass over all generic struct/ADT declarations `decls`, returning `(changed-p . updated-tbl)`.
def xa_gtyp_tvar_pass(decls, tbl, changed):
    if (decls is None):
        return cons(changed, tbl)
    else:
        d = head(decls)
        nm = nth(0, d)
        tps = nth(1, d)
        raws = nth(2, d)
        old = tail(xa_avl_get(nm, tbl))
        vmap0 = xa_gtyp_tvar_vmap_seed(tps, old, None)
        vmap1 = xa_gtyp_tvar_walk(xa_gtyp_tvar_push_pol(raws, sym("cov"), None), tps, tbl, vmap0, 0)
        cur = xa_gtyp_tvar_vmap_read(tps, vmap1, None)
        if al_equal(cur, old):
            return xa_gtyp_tvar_pass(tail(decls), tbl, changed)
        else:
            return xa_gtyp_tvar_pass(tail(decls), xa_avl_put(nm, cur, tbl), True)

# Iterates `xa-gtyp-tvar-pass` to a least fixpoint over the height-2 variance lattice (cycle-safe on recursive
# and mutually recursive generic structs and ADTs).
def xa_gtyp_tvar_fix(decls, tbl):
    r = xa_gtyp_tvar_pass(decls, tbl, None)
    if al_truthy(head(r)):
        return xa_gtyp_tvar_fix(decls, tail(r))
    else:
        return tail(r)

# Computes the field-use variance table (`name -> (v0 v1 ...)`) for all generic structs and ADTs in `st0`,
# or `nil` when none exist.
def xa_gtyp_tvar_noms(keys, st0):
    dt = xa_gtyp_tvar_decls(keys, st0, None, None)
    if (head(dt) is None):
        return None
    else:
        return xa_gtyp_tvar_fix(head(dt), tail(dt))

# Returns `st0` with its generic struct/ADT field-use variance table stored under `" ?tvar"` when non-empty.
def xa_gtyp_with_tvar_noms(keys, st0):
    tbl = xa_gtyp_tvar_noms(keys, st0)
    if (tbl is None):
        return st0
    else:
        return map_put(st0, " ?tvar", tbl)

# `st0` with the positive and negative effect-claim tables of its user nominals (`xa-gtyp-claim-noms` over its
# `keys`) under `" ?eclaims"` and `" ?enclaims"`, each stored when non-empty.
def xa_gtyp_with_claim_noms(keys, st0):
    tbls = xa_gtyp_claim_noms(keys, st0)
    st1 = (st0 if (head(tbls) is None) else map_put(st0, " ?eclaims", head(tbls)))
    if (tail(tbls) is None):
        return st1
    else:
        return map_put(st1, " ?enclaims", tail(tbls))

# Effect-claim tables `(positive . negative)` (each `name -> t`, or nil) of the user nominals recorded in `st0`: a
# struct or ADT whose declared field types make a definite effect claim by themselves in the positive reading
# (`xa-gtyp-eff-claim-p`), or owe one in the negative reading (`xa-gtyp-eff-claim-neg-p`, as a field
# `(fn ((fn (i64) i64 !pure)) i64)` does), with its own type parameters rigid and its effect parameters standing
# for `!dyn` (its type arguments cover those), directly or through a field of another qualifying nominal; iterated
# to a joint fixpoint over the finite set of declarations. A refined newtype claims positively from the start
# (`xa-nt-refined-claims`): its predicate is erased like an effect, so no unknown value may be cast into it, and
# every nominal, generic instantiation or function type holding one inherits the claim through the same guards.
def xa_gtyp_claim_noms(keys, st0):
    decls = xa_gtyp_claim_decls(keys, st0, None)
    tvtbl = xa_sb_get_val(" ?tvar", st0)
    rtbl = (xa_nt_refined_claims(keys, st0, None) if al_truthy(xa_sb_has_p(" ?nt", st0)) else None)
    if (decls is None):
        return cons(rtbl, None)
    else:
        return xa_gtyp_claim_fix(decls, rtbl, None, tvtbl)

# `(name . field-types)` for every user nominal recorded under `" ?typmeta:<name>"` among `keys` of `st0` (an
# ADT's variants flattened), its field types evaluated with `xa-gtyp-claim-tmap`.
def xa_gtyp_claim_decls(keys, st0, acc):
    if (keys is None):
        return acc
    else:
        k = head(keys)
        if (stringp(k) and (al_len(k) > 10) and al_truthy(string_eq_at(k, 0, " ?typmeta:"))):
            tm = st0.get(k)
            raws = (xa_data_vars_raw_types(nth(2, tm), None) if al_truthy(xa_nth_safe(3, tm)) else nth(2, tm))
            fts = xa_gtyp_raw_list(raws, xa_gtyp_claim_tmap(nth(1, tm), None), st0, None)
            return xa_gtyp_claim_decls(tail(keys), st0, (acc if (fts is None) else cons(cons(al_sub(k, 10, al_len(k)), fts), acc)))
        else:
            return xa_gtyp_claim_decls(tail(keys), st0, acc)

# Type-parameter map of `xa-gtyp-claim-decls`: a type parameter stays a rigid `("tp" name)` and an effect
# parameter `"!e"` reads as `!dyn`, so only the claims a declaration pins itself count.
def xa_gtyp_claim_tmap(tps, acc):
    if (pairp(tps) is None):
        return acc
    elif (stringp(head(tps)) and (al_len(head(tps)) > 1) and al_equal(al_at(head(tps), 0), 33)):
        return xa_gtyp_claim_tmap(tail(tps), xa_avl_put(head(tps), ["eff", 256, None], acc))
    elif stringp(head(tps)):
        return xa_gtyp_claim_tmap(tail(tps), xa_avl_put(head(tps), ["tp", head(tps)], acc))
    else:
        return xa_gtyp_claim_tmap(tail(tps), acc)

# Joint fixpoint of `xa-gtyp-claim-noms` over the positive table `ptbl` and the negative table `ntbl`: each pass reads
# every pending declaration's fields both ways under the current tables, enters it into the table of each reading
# that claims and keeps it pending until it is in both; a pass that enters nothing ends the iteration (at most two
# per declaration, as the tables only grow). Returns `(ptbl . ntbl)`.
def xa_gtyp_claim_fix(decls, ptbl, ntbl, tvtbl):
    r = xa_gtyp_claim_pass(decls, ptbl, ntbl, tvtbl, None, None)
    if al_truthy(nth(0, r)):
        return xa_gtyp_claim_fix(nth(3, r), nth(1, r), nth(2, r), tvtbl)
    else:
        return cons(ptbl, ntbl)

# One pass of `xa-gtyp-claim-fix`, returning `(moved-p ptbl ntbl pending)`.
def xa_gtyp_claim_pass(decls, ptbl, ntbl, tvtbl, moved, pend):
    if (decls is None):
        return [moved, ptbl, ntbl, pend]
    else:
        d = head(decls)
        nm = head(d)
        s0 = xa_avl_put(
            " ?enclaims",
            ntbl,
            xa_avl_put(" ?eclaims", ptbl, (None if (tvtbl is None) else xa_avl_put(" ?tvar", tvtbl, None)))
        )
        p0 = al_bool((not (xa_sb_get_val(nm, ptbl) is None)))
        n0 = al_bool((not (xa_sb_get_val(nm, ntbl) is None)))
        p1 = (p0 if al_truthy(p0) else xa_gtyp_eff_claim_p(tail(d), s0, 0))
        n1 = (
            n0
            if al_truthy(n0)
            else xa_gtyp_eff_claim_pol_p(xa_gtyp_claim_push_pol(tail(d), None, None), s0, 0)
        )
        moved1 = (
            moved
            if al_truthy(moved)
            else al_or(
                (al_bool((not al_truthy(p0))) if al_truthy(p1) else None),
                lambda: (al_bool((not al_truthy(n0))) if al_truthy(n1) else None)
            )
        )
        return xa_gtyp_claim_pass(tail(decls), (xa_avl_put(nm, True, ptbl) if (al_truthy(p1) and (not al_truthy(p0))) else ptbl), (xa_avl_put(nm, True, ntbl) if (al_truthy(n1) and (not al_truthy(n0))) else ntbl), tvtbl, moved1, (pend if (al_truthy(p1) and al_truthy(n1)) else cons(d, pend)))

# Type parameters among `tps` that a generic instantiation `tmap` binds (under `subst`) to a type making a definite
# effect claim (`neg` nil), or to one owing a negative effect obligation (`neg` t, `xa-gtyp-eff-claim-neg-p`).
def xa_gtyp_eff_tp_bound(tps, tmap, subst, acc, neg):
    if (tps is None):
        return acc
    else:
        hit = xa_avl_get(head(tps), tmap)
        hot = (
            (
                (
                    xa_gtyp_eff_claim_neg_p(tail(hit), subst)
                    if al_truthy(neg)
                    else xa_gtyp_eff_claim_p([tail(hit)], subst, 0)
                )
                if (not (tail(hit) is None))
                else None
            )
            if (not (hit is None))
            else None
        )
        return xa_gtyp_eff_tp_bound(tail(tps), tmap, subst, (cons(head(tps), acc) if al_truthy(hot) else acc), neg)

# Type parameters among `tps` through which a value can flow from the generic back to its caller, judged on the
# generic's raw signature `ghit` (`(params . ret)`): those occurring in the result type, in a parameter of a
# function-typed parameter, or anywhere inside a user nominal or `pid` (whose variance is not tracked). A generic
# declaring no result type returns the type inferred for its body, `grhit` from `grtbl` (`xa-gtyp-inf-ret-tp-out-p`).
# A parameter met only in plain argument positions such as `(xs (list A))` only receives values, so the body, which
# sees it rigid, can never hand a forged one to code trusting its instantiation.
def xa_gtyp_tp_out_filter(tps, ghit, grhit, acc):
    if (tps is None):
        return reverse(acc)
    elif ((ghit is None) or
        al_truthy(xa_gtyp_raw_tp_out_p(head(tps), cons(cons(tail(ghit), sym("pos")), xa_gtyp_raw_pol_push(head(ghit), sym("neg"), None)), 0)) or
        ((tail(ghit) is None) and al_truthy(xa_gtyp_inf_ret_tp_out_p(head(tps), grhit)))):
        return xa_gtyp_tp_out_filter(tail(tps), ghit, grhit, cons(head(tps), acc))
    else:
        return xa_gtyp_tp_out_filter(tail(tps), ghit, grhit, acc)

# True when type parameter `nm` of a generic declaring no result type can flow back through the result inferred for
# its body, `grhit` (rigid parameters read `("tp" nm)`): it occurs there at a positive or invariant position
# (`xa-gtyp-res-tp-out-p`), or the inferred result is missing (`any`) or widened (`xa-gtyp-widened-p`), which fails
# closed. `(def (sneak A) ((x A) (y any)) (mv-let ((r A)) y r))` returns its rigid `A` while declaring nothing.
def xa_gtyp_inf_ret_tp_out_p(nm, grhit):
    return (
        True
        if (grhit is None)
        else al_or(xa_gtyp_widened_p(grhit), lambda: xa_gtyp_res_tp_out_p(nm, [cons(grhit, sym("pos"))], 0))
    )

# `xa-gtyp-raw-tp-out-p` over resolved type terms: true when the rigid parameter `("tp" nm)` occurs at a positive or
# invariant position of the `(term . polarity)` worklist `stk`. A function type flips the polarity of its parameters,
# the builtin immutable containers keep it, any other application (a user nominal, `pid`) is invariant, and an
# unknown form or a budget past 4x `xa-gtyp-size-lim` answers true (fails closed). An unbound variable of an inferred
# result is generalized at every call (`xa-gtyp-fresh-uvs-eval`), so it never carries the parameter.
def xa_gtyp_res_tp_out_p(nm, stk, n):
    if (stk is None):
        return None
    elif (n > (4 * xa_gtyp_size_lim())):
        return True
    else:
        it = head(stk)
        x = head(it)
        pol = tail(it)
        rem = tail(stk)
        if (pairp(x) is None):
            return xa_gtyp_res_tp_out_p(nm, rem, (n + 1))
        elif al_equal(head(x), "tp"):
            if ((not al_eq(pol, sym("neg"))) and al_equal(xa_gtyp_tp_root_name(nth(1, x)), nm)):
                return True
            else:
                return xa_gtyp_res_tp_out_p(nm, rem, (n + 1))
        elif al_truthy(xa_str_in(head(x), "uv", "eff")):
            return xa_gtyp_res_tp_out_p(nm, rem, (n + 1))
        elif al_equal(head(x), "fn"):
            return xa_gtyp_res_tp_out_p(nm, cons(cons(nth(2, x), pol), xa_gtyp_raw_pol_push(nth(1, x), xa_gtyp_raw_pol_flip(pol), rem)), (n + 1))
        elif (al_equal(head(x), "g") or al_equal(head(x), "m")):
            lits = xa_nth_safe(3, x)
            p1 = (
                pol
                if al_truthy(xa_str_in(nth(1, x), "list", "vec", "pvec", "pair", "tuple", "map", "future"))
                else sym("both")
            )
            return xa_gtyp_res_tp_out_p(nm, xa_gtyp_raw_pol_push(nth(2, x), p1, (xa_gtyp_raw_pol_push(lits, p1, rem) if pairp(lits) else rem)), (n + 1))
        elif al_equal(head(x), "h"):
            lits = xa_nth_safe(2, x)
            return xa_gtyp_res_tp_out_p(nm, (xa_gtyp_raw_pol_push(lits, pol, rem) if pairp(lits) else rem), (n + 1))
        elif (al_equal(head(x), "or") or al_equal(head(x), "values")):
            return xa_gtyp_res_tp_out_p(nm, xa_gtyp_raw_pol_push(nth(1, x), pol, rem), (n + 1))
        elif al_equal(head(x), "?"):
            return xa_gtyp_res_tp_out_p(nm, cons(cons(nth(1, x), pol), rem), (n + 1))
        elif al_equal(head(x), "u"):
            return xa_gtyp_res_tp_out_p(nm, cons(cons(nth(1, x), pol), cons(cons(nth(2, x), pol), rem)), (n + 1))
        elif al_equal(head(x), "vn"):
            return xa_gtyp_res_tp_out_p(nm, cons(cons(nth(2, x), pol), rem), (n + 1))
        else:
            return True

# Pushes each raw type of `xs` with polarity `pol` (`'pos`, `'neg` or `'both`) onto `rem`.
def xa_gtyp_raw_pol_push(xs, pol, rem):
    if (pairp(xs) is None):
        return rem
    else:
        return xa_gtyp_raw_pol_push(tail(xs), pol, cons(cons(head(xs), pol), rem))

# Flips a raw-type polarity across a function parameter (`'both` stays).
def xa_gtyp_raw_pol_flip(pol):
    if al_eq(pol, sym("pos")):
        return sym("neg")
    elif al_eq(pol, sym("neg")):
        return sym("pos")
    else:
        return sym("both")

# True when type parameter `nm` occurs at a positive or invariant position of the `(raw-type . polarity)`
# worklist `stk`; a budget past 4x `xa-gtyp-size-lim` answers true (fails closed).
def xa_gtyp_raw_tp_out_p(nm, stk, n):
    if (stk is None):
        return None
    elif (n > (4 * xa_gtyp_size_lim())):
        return True
    else:
        it = head(stk)
        x = head(it)
        pol = tail(it)
        rem = tail(stk)
        if symbolp(x):
            if ((not (x is None)) and (not al_eq(pol, sym("neg"))) and al_equal(string_downcase(str(x)), nm)):
                return True
            else:
                return xa_gtyp_raw_tp_out_p(nm, rem, (n + 1))
        elif ((pairp(x) is None) or (xa_proper_list_p(x) is None)):
            return xa_gtyp_raw_tp_out_p(nm, rem, (n + 1))
        elif (symbolp(head(x)) and al_equal(string_downcase(str(head(x))), "fn")):
            ps = xa_nth_safe(1, x)
            return xa_gtyp_raw_tp_out_p(nm, cons(
                cons(xa_nth_safe(2, x), pol),
                (
                    xa_gtyp_raw_pol_push(ps, xa_gtyp_raw_pol_flip(pol), rem)
                    if al_truthy(xa_proper_list_p(ps))
                    else rem
                )
            ), (n + 1))
        elif (symbolp(head(x)) and
            al_truthy(xa_str_in(
                string_downcase(str(head(x))),
                "list",
                "vec",
                "pvec",
                "pair",
                "tuple",
                "?",
                "or",
                "values",
                "map",
                "future"
            ))):
            return xa_gtyp_raw_tp_out_p(nm, xa_gtyp_raw_pol_push(tail(x), pol, rem), (n + 1))
        else:
            return xa_gtyp_raw_tp_out_p(nm, xa_gtyp_raw_pol_push(x, sym("both"), rem), (n + 1))

# True when every type-parameter name in `tps` is in AVL set `done`.
def xa_gtyp_str_list_in_avl_p(tps, done):
    if (tps is None):
        return True
    elif ((done is None) or (xa_sb_has_p(head(tps), done) is None)):
        return None
    else:
        return xa_gtyp_str_list_in_avl_p(tail(tps), done)

# Re-runs the generic checker over the body `frec` of `fn` with the type parameters in AVL set `tpavl` marked as
# claiming (`" ?efftp"`, seeded into the substitution by `xa-gtyp-init-dyn`), so a body casting an unknown value into
# one of them is refused, or with `neg` as owing a negative effect obligation (`" ?effntp"`), so a body letting one
# escape into `any` is refused. A generic declaring no result type is checked against the result inferred for its body
# (`grtbl`, its variables renamed apart by `xa-gtyp-fresh-uvs-eval`) unless that result is missing or widened. The set
# is also kept as `" ?efftp-active:<fn>"` (`" ?effntp-active:<fn>"`), so polymorphic recursion re-checks only when it
# marks a further parameter (at most `|tps|` nested re-checks per function and reading). Returns the sandbox work clock
# `w`, advanced by the re-check when `state` has a budget.
def xa_gtyp_eff_tp_recheck(fn, frec, ghit, tpavl, neg, state, w):
    st0a = state[3]
    funs = state[1]
    grtbl = state[5]
    wlim = state[8]
    st0 = (
        xa_sb_put(
            " ?efftp",
            None,
            xa_sb_put(" ?effntp", tpavl, xa_sb_put((" ?effntp-active:" + fn), tpavl, st0a))
        )
        if al_truthy(neg)
        else xa_sb_put(
            " ?effntp",
            None,
            xa_sb_put(" ?efftp", tpavl, xa_sb_put((" ?efftp-active:" + fn), tpavl, st0a))
        )
    )
    rawps = head(ghit)
    fntps = xa_sb_get_val((" ?gfntp:" + fn), st0)
    sktmap = xa_gtyp_ret_only_tmap(
        fn,
        rawps,
        st0,
        (None if (fntps is None) else xa_gtyp_skolem_tmap(fntps, None))
    )
    ptypes = xa_rest_fix_ptypes(fn, st0, xa_gtyp_raw_list(rawps, sktmap, st0, None))
    dyni = xa_gtyp_with_fn(fn, xa_gtyp_init_dyn(st0, wlim, w))
    gret = (xa_sb_get_val(fn, grtbl) if (tail(ghit) is None) else None)
    gfr = (
        None
        if ((gret is None) or al_truthy(xa_gtyp_widened_p(gret)))
        else xa_gtyp_fresh_uvs_eval(gret, None, None, None, tail(dyni))
    )
    ret = (xa_gtyp_raw_eval(tail(ghit), sktmap, st0, None) if (not (tail(ghit) is None)) else (None if (gfr is None) else nth(0, gfr)))
    env0 = xa_gtyp_env_bind_params(nth(2, frec), ptypes, cons(None, None))
    msets = xa_sb_get_val(" ?gtyp-msets", st0)
    st = xa_gtyp_make_state(
        fn,
        funs,
        state[2],
        st0,
        (None if (msets is None) else msets.get(fn)),
        grtbl,
        None,
        sktmap,
        wlim
    )
    dyn0 = xa_gtyp_chk_loop(
        xa_gtyp_chk_push_seq(nth(3, frec), env0, ret, None),
        st,
        (dyni if (gfr is None) else cons(head(dyni), nth(2, gfr)))
    )
    dyn = xa_gtyp_eff_tp_drain(st, dyn0)
    if (wlim is None):
        return w
    else:
        return tail(dyn)

# At an instantiation `tmap` of generic module function `hn` with type parameters `tps`, re-checks the body
# (`xa-gtyp-eff-tp-recheck`) for the parameters a value can flow back through (`xa-gtyp-tp-out-filter`) that the
# instantiation binds to a claiming type (`xa-gtyp-eff-tp-bound`), and for every parameter it binds to a type owing a
# negative effect obligation (a value of it flows into the body, which must not hand it to `any`), each unless all of
# them are already active for `hn`. A body the module does not hold, as for a generic imported from a separately
# compiled unit, cannot be re-checked, so such an instantiation is refused (fail closed). Skipped while return types
# are inferred. Returns `dyn`, its work clock advanced in a sandbox.
def xa_gtyp_eff_tp_chk_call(hn, tps, tmap, state, dyn):
    if ((tps is None) or (not (state[6] is None))):
        return dyn
    else:
        st0 = state[3]
        ghit = xa_sb_get_val((" ?gfn:" + hn), st0)
        grhit = (None if ((ghit is None) or (not (tail(ghit) is None))) else xa_sb_get_val(hn, state[5]))
        bound = (
            None
            if (ghit is None)
            else xa_gtyp_eff_tp_bound(xa_gtyp_tp_out_filter(tps, ghit, grhit, None), tmap, head(dyn), None, None)
        )
        nbound = (None if (ghit is None) else xa_gtyp_eff_tp_bound(tps, tmap, head(dyn), None, True))
        funs = state[1]
        frec = (None if (funs is None) else funs.get(hn))
        if ((bound is None) and (nbound is None)):
            return dyn
        elif ((frec is None) or (nth(3, frec) is None)):
            raise RuntimeError(("Capability error in " + (state[0] + (": generic " + (hn + (" is defined in a separately compiled unit, so its body cannot be re-checked for the " + "effect-carrying instantiation of its type parameters; compile the units together"))))))
        else:
            return xa_gtyp_eff_tp_recheck_if(hn, frec, ghit, nbound, True, state, xa_gtyp_eff_tp_recheck_if(hn, frec, ghit, bound, None, state, dyn))

# Re-checks generic `hn` (`xa-gtyp-eff-tp-recheck`) with its type parameters `bound` marked claiming (`neg` nil) or
# as owing a negative obligation (`neg` t), unless all of them are already active for `hn` in that reading; a length
# or row variable instantiated under `xa-gtyp-lr-key` is marked by its own name, the one its body reads. Returns
# `dyn`, its work clock advanced in a sandbox.
def xa_gtyp_eff_tp_recheck_if(hn, frec, ghit, bound0, neg, state, dyn):
    if (bound0 is None):
        return dyn
    else:
        bound = xa_gtyp_lr_plain_list(bound0, None)
        prev = xa_sb_get_val(((" ?effntp-active:" if al_truthy(neg) else " ?efftp-active:") + hn), state[3])
        if al_truthy(xa_gtyp_str_list_in_avl_p(bound, prev)):
            return dyn
        else:
            w = xa_gtyp_eff_tp_recheck(hn, frec, ghit, xa_str_list_to_avl(bound, prev), neg, state, tail(dyn))
            if (state[8] is None):
                return dyn
            else:
                return cons(head(dyn), w)

# `dyn` with an instantiation `tmap` of generic `nm` (type parameters `tps`), a direct call or a first-class
# reference, recorded under `" ?efftp-refs"` in its substitution, so `xa-gtyp-eff-tp-drain` re-checks the body
# against the bindings the instantiation has once the enclosing body is fully unified: `(funcall sneak r1 r2)`
# binds `A` only after the reference is typed, and an empty `(vec)` argument may be bound to `(vec (Router !pure))`
# by a later use.
def xa_gtyp_eff_tp_note_ref(nm, tps, tmap, state, dyn):
    if ((tps is None) or (not (state[6] is None))):
        return dyn
    else:
        s0 = head(dyn)
        old = (None if (s0 is None) else s0.get(" ?efftp-refs"))
        return cons(xa_avl_put(" ?efftp-refs", cons([nm, tps, tmap], old), s0), tail(dyn))

# Re-checks every generic instantiation recorded in `dyn` (`xa-gtyp-eff-tp-note-ref`: direct calls and first-class
# references) against the bindings it has at the end of the enclosing body.
def xa_gtyp_eff_tp_drain(state, dyn):
    refs = (None if (head(dyn) is None) else head(dyn).get(" ?efftp-refs"))
    if ((refs is None) or (not (state[6] is None))):
        return dyn
    else:
        return xa_gtyp_eff_tp_drain_loop(refs, state, dyn)

# Worker of `xa-gtyp-eff-tp-drain`.
def xa_gtyp_eff_tp_drain_loop(refs, state, dyn):
    if (refs is None):
        return dyn
    else:
        r = head(refs)
        return xa_gtyp_eff_tp_drain_loop(tail(refs), state, xa_gtyp_eff_tp_chk_call(nth(0, r), nth(1, r), nth(2, r), state, dyn))

# The recorded generic references among `refs` whose instantiation shares a variable of a `let`-polymorphic
# binding (an unbound variable with id >= `bgid`, at any depth: `xa-gtyp-has-uv-ge-deep-p`), which
# `xa-gtyp-bind-val-type` keeps with the binding.
def xa_gtyp_eff_refs_ge(refs, bgid, subst, acc):
    if (refs is None):
        return acc
    else:
        r = head(refs)
        return xa_gtyp_eff_refs_ge(tail(refs), bgid, subst, (
            cons(r, acc)
            if al_truthy(xa_gtyp_has_uv_ge_deep_p(xa_gtyp_tmap_vals(nth(1, r), nth(2, r), None), bgid, subst, 0))
            else acc
        ))

# `xa-gtyp-has-uv-ge-p` over every constructor that can hold a variable, the literal element types of `"g"` and
# `"h"` terms and the element of a length-indexed vector (`(sneak (vec x x) z)` binds `A` to `("vn" "vec" x 2)`)
# included: true when a term of `stk` holds an unbound variable with id >= `min_gid`. A budget past 4x
# `xa-gtyp-size-lim` nodes answers true (fails closed).
def xa_gtyp_has_uv_ge_deep_p(stk, min_gid, subst, n):
    if (stk is None):
        return None
    else:
        t0 = xa_gtyp_deref(head(stk), subst)
        rem = tail(stk)
        if (n > (4 * xa_gtyp_size_lim())):
            return True
        elif (pairp(t0) is None):
            return xa_gtyp_has_uv_ge_deep_p(rem, min_gid, subst, (n + 1))
        elif al_equal(head(t0), "uv"):
            if (nth(1, t0) >= min_gid):
                return True
            else:
                return xa_gtyp_has_uv_ge_deep_p(rem, min_gid, subst, (n + 1))
        elif (al_equal(head(t0), "g") or al_equal(head(t0), "m")):
            lits = xa_nth_safe(3, t0)
            return xa_gtyp_has_uv_ge_deep_p(xa_rev_prepend(nth(2, t0), (xa_rev_prepend(lits, rem) if pairp(lits) else rem)), min_gid, subst, (n + 1))
        elif al_equal(head(t0), "fn"):
            return xa_gtyp_has_uv_ge_deep_p(cons(nth(2, t0), xa_rev_prepend(nth(1, t0), rem)), min_gid, subst, (n + 1))
        elif al_equal(head(t0), "h"):
            lits = xa_nth_safe(2, t0)
            return xa_gtyp_has_uv_ge_deep_p((xa_rev_prepend(lits, rem) if pairp(lits) else rem), min_gid, subst, (n + 1))
        elif (al_equal(head(t0), "or") or al_equal(head(t0), "values")):
            return xa_gtyp_has_uv_ge_deep_p(xa_rev_prepend(nth(1, t0), rem), min_gid, subst, (n + 1))
        elif al_equal(head(t0), "?"):
            return xa_gtyp_has_uv_ge_deep_p(cons(nth(1, t0), rem), min_gid, subst, (n + 1))
        elif al_equal(head(t0), "u"):
            return xa_gtyp_has_uv_ge_deep_p(cons(nth(1, t0), cons(nth(2, t0), rem)), min_gid, subst, (n + 1))
        elif al_equal(head(t0), "vn"):
            return xa_gtyp_has_uv_ge_deep_p(cons(nth(2, t0), rem), min_gid, subst, (n + 1))
        else:
            return xa_gtyp_has_uv_ge_deep_p(rem, min_gid, subst, (n + 1))

# Values of `tmap` for the names `tps`.
def xa_gtyp_tmap_vals(tps, tmap, acc):
    if (tps is None):
        return acc
    else:
        h = xa_avl_get(head(tps), tmap)
        return xa_gtyp_tmap_vals(tail(tps), tmap, (acc if (h is None) else cons(tail(h), acc)))

# Re-records the generic references `refs` a `let`-polymorphic binding kept for one use of it, renaming their
# instantiation variables through `uvmap` to the use's fresh copies.
def xa_gtyp_eff_remap_refs(refs, uvmap, subst, acc):
    if (refs is None):
        return acc
    else:
        r = head(refs)
        tps = nth(1, r)
        ntmap = xa_gtyp_eff_remap_tmap(tps, nth(2, r), uvmap, subst, None)
        return xa_gtyp_eff_remap_refs(tail(refs), uvmap, subst, cons([nth(0, r), tps, ntmap], acc))

# Renames each type parameter's binding in `tmap` through `uvmap` (keys are printed variable ids) at any depth
# (`xa-gtyp-uv-rename`): `(sneak (list x) z)` in a `let`-polymorphic lambda binds `A` to `("g" "list" (x))`, whose
# `x` must become the use's fresh copy too, or the use's bindings never reach the re-check.
def xa_gtyp_eff_remap_tmap(tps, tmap, uvmap, subst, acc):
    if (tps is None):
        return acc
    else:
        k = head(tps)
        h = xa_avl_get(k, tmap)
        nv = (None if (h is None) else xa_gtyp_uv_rename(tail(h), uvmap, subst))
        return xa_gtyp_eff_remap_tmap(tail(tps), tmap, uvmap, subst, xa_avl_put(k, nv, acc))

# Type `t0`, resolved under `subst`, with every unbound unification variable that `uvmap` renames (keys are printed
# variable ids) replaced by its copy wherever it occurs: the renamings are added to `subst` as bindings of the old
# variables (`xa-gtyp-uv-ren-subst`), which `xa-gtyp-resolve-eval` then substitutes through every constructor.
def xa_gtyp_uv_rename(t0, uvmap, subst):
    if (t0 is None):
        return None
    else:
        return xa_gtyp_resolve_eval(t0, xa_gtyp_uv_ren_subst([t0], uvmap, subst, subst, 0), None)

# `ren` (initially `subst`) extended with a binding of each unbound variable reachable from the terms of `stk`
# under `subst` that `uvmap` renames, to its copy (bounded by 4x `xa-gtyp-size-lim` visited nodes).
def xa_gtyp_uv_ren_subst(stk, uvmap, subst, ren, n):
    if (stk is None):
        return ren
    else:
        _c = xa_gtyp_size_chk(n, (4 * xa_gtyp_size_lim()))
        t0 = xa_gtyp_deref(head(stk), subst)
        rem = tail(stk)
        if (pairp(t0) is None):
            return xa_gtyp_uv_ren_subst(rem, uvmap, subst, ren, (n + 1))
        elif al_equal(head(t0), "uv"):
            uh = xa_avl_get(str(nth(1, t0)), uvmap)
            return xa_gtyp_uv_ren_subst(rem, uvmap, subst, (ren if (uh is None) else xa_avl_put(xa_gtyp_uv_key(nth(1, t0)), tail(uh), ren)), (n + 1))
        elif (al_equal(head(t0), "g") or al_equal(head(t0), "m")):
            lits = xa_nth_safe(3, t0)
            return xa_gtyp_uv_ren_subst(xa_rev_prepend(nth(2, t0), (xa_rev_prepend(lits, rem) if pairp(lits) else rem)), uvmap, subst, ren, (n + 1))
        elif al_equal(head(t0), "fn"):
            return xa_gtyp_uv_ren_subst(cons(nth(2, t0), xa_rev_prepend(nth(1, t0), rem)), uvmap, subst, ren, (n + 1))
        elif al_equal(head(t0), "h"):
            lits = xa_nth_safe(2, t0)
            return xa_gtyp_uv_ren_subst((xa_rev_prepend(lits, rem) if pairp(lits) else rem), uvmap, subst, ren, (n + 1))
        elif (al_equal(head(t0), "or") or al_equal(head(t0), "values")):
            return xa_gtyp_uv_ren_subst(xa_rev_prepend(nth(1, t0), rem), uvmap, subst, ren, (n + 1))
        elif al_equal(head(t0), "?"):
            return xa_gtyp_uv_ren_subst(cons(nth(1, t0), rem), uvmap, subst, ren, (n + 1))
        elif al_equal(head(t0), "u"):
            return xa_gtyp_uv_ren_subst(cons(nth(1, t0), cons(nth(2, t0), rem)), uvmap, subst, ren, (n + 1))
        elif al_equal(head(t0), "vn"):
            return xa_gtyp_uv_ren_subst(cons(nth(2, t0), rem), uvmap, subst, ren, (n + 1))
        else:
            return xa_gtyp_uv_ren_subst(rem, uvmap, subst, ren, (n + 1))

# Pushes `(src . target_i)` pairs for every expected slot in `ys`, so one actual element type is checked
# against each slot of a wider expected tuple (`(vec T N)` widening to an N-slot tuple).
def xa_gtyp_push_one_to_all(src, ys, stk):
    if (ys is None):
        return stk
    else:
        return xa_gtyp_push_one_to_all(src, tail(ys), cons(cons(src, head(ys)), stk))

# Pushes `(elem_i . target)` pairs for every element of `xs` onto constraint stack `stk` (used for tuple-to-vec checks).
def xa_gtyp_push_all_to_one(xs, target, stk):
    if (xs is None):
        return stk
    else:
        return xa_gtyp_push_all_to_one(tail(xs), target, cons(cons(head(xs), target), stk))

# Tests whether a type term is a `vecp`-refined rigid type parameter `("tp" name "vec")`.
def xa_gtyp_vec_tp_p(tp):
    return al_equal(xa_gtyp_tp_ref_kind(tp), "vec")

# Tests if a type requires only the outer vector kind and makes no claim about its elements.
def xa_gtyp_vec_any_p(tp, subst):
    return (
        al_equal(tp, "vec") or
        (
            pairp(tp) and
            (
                al_equal(head(tp), "g") and
                (al_equal(nth(1, tp), "vec") and al_bool((xa_gtyp_deref(head(nth(2, tp)), subst) is None)))
            )
        )
    )

# Reports whether a type term contains any flow-refined rigid parameter `("tp" name kind)` or a
# heterogeneous list type that records its element types.
def xa_gtyp_has_vec_tp_p(stk):
    if (stk is None):
        return None
    else:
        t0 = head(stk)
        rem = tail(stk)
        if (not pairp(t0)):
            return xa_gtyp_has_vec_tp_p(rem)
        elif (not (xa_gtyp_tp_ref_kind(t0) is None)):
            return True
        elif (al_equal(head(t0), "g") or al_equal(head(t0), "m")):
            s1 = xa_rev_prepend(nth(2, t0), rem)
            lits = xa_nth_safe(3, t0)
            s2 = (xa_rev_prepend(lits, s1) if pairp(lits) else s1)
            return xa_gtyp_has_vec_tp_p(s2)
        elif al_equal(head(t0), "h"):
            lits = xa_nth_safe(2, t0)
            if (pairp(lits) is None):
                return xa_gtyp_has_vec_tp_p(rem)
            elif al_equal(nth(1, t0), "list"):
                return True
            else:
                return xa_gtyp_has_vec_tp_p(xa_rev_prepend(lits, rem))
        elif al_equal(head(t0), "values"):
            return xa_gtyp_has_vec_tp_p(xa_rev_prepend(nth(1, t0), rem))
        elif al_equal(head(t0), "or"):
            return xa_gtyp_has_vec_tp_p(xa_rev_prepend(nth(1, t0), rem))
        elif al_equal(head(t0), "?"):
            return xa_gtyp_has_vec_tp_p(cons(nth(1, t0), rem))
        elif al_equal(head(t0), "fn"):
            return xa_gtyp_has_vec_tp_p(cons(nth(2, t0), xa_rev_prepend(nth(1, t0), rem)))
        elif al_equal(head(t0), "u"):
            return xa_gtyp_has_vec_tp_p(cons(nth(1, t0), cons(nth(2, t0), rem)))
        elif al_equal(head(t0), "vn"):
            return xa_gtyp_has_vec_tp_p(cons(nth(2, t0), rem))
        else:
            return xa_gtyp_has_vec_tp_p(rem)

# Explicit-stack worker replacing every flow-refined `("tp" name kind)` with `("tp" name)` inside a compound type
# term and dropping the recorded element types of heterogeneous lists, preserving `"fn"` effect annotations, `"?"` /
# `"values"` flags, and `"g"` / `"h"` vector literal slot lists.
def xa_gtyp_strip_vec_tp_ev(t0, kstk):
    if (not pairp(t0)):
        return xa_gtyp_strip_vec_tp_cont(t0, kstk)
    elif (not (xa_gtyp_tp_ref_kind(t0) is None)):
        return xa_gtyp_strip_vec_tp_cont(["tp", nth(1, t0)], kstk)
    elif (al_equal(head(t0), "g") or al_equal(head(t0), "m")):
        as_ = nth(2, t0)
        lits = xa_nth_safe(3, t0)
        if (as_ is None):
            if pairp(lits):
                return xa_gtyp_strip_vec_tp_ev(head(lits), cons([7, head(t0), nth(1, t0), None, None, tail(lits)], kstk))
            else:
                return xa_gtyp_strip_vec_tp_cont(t0, kstk)
        else:
            return xa_gtyp_strip_vec_tp_ev(head(as_), cons([0, head(t0), nth(1, t0), None, tail(as_), lits], kstk))
    elif (al_equal(head(t0), "h") and al_equal(nth(1, t0), "list")):
        return xa_gtyp_strip_vec_tp_cont(xa_gtyp_strip_het_list(t0), kstk)
    elif (al_equal(head(t0), "h") and pairp(xa_nth_safe(2, t0))):
        lits = nth(2, t0)
        return xa_gtyp_strip_vec_tp_ev(head(lits), cons([8, nth(1, t0), None, tail(lits), xa_gtyp_het_obl(t0)], kstk))
    elif (al_equal(head(t0), "values") and pairp(nth(1, t0))):
        ts = nth(1, t0)
        expl = xa_nth_safe(2, t0)
        return xa_gtyp_strip_vec_tp_ev(head(ts), cons([5, None, tail(ts), expl], kstk))
    elif al_truthy(xa_gtyp_or_p(t0)):
        ms = nth(1, t0)
        return xa_gtyp_strip_vec_tp_ev(head(ms), cons([9, None, tail(ms), xa_nth_safe(2, t0)], kstk))
    elif al_equal(head(t0), "?"):
        return xa_gtyp_strip_vec_tp_ev(nth(1, t0), cons([6, xa_nth_safe(2, t0)], kstk))
    elif al_equal(head(t0), "fn"):
        ps = nth(1, t0)
        rt = nth(2, t0)
        feff = xa_gtyp_fn_eff(t0)
        if (ps is None):
            return xa_gtyp_strip_vec_tp_ev(rt, cons([2, None, feff], kstk))
        else:
            return xa_gtyp_strip_vec_tp_ev(head(ps), cons([1, None, tail(ps), rt, feff], kstk))
    elif al_equal(head(t0), "u"):
        return xa_gtyp_strip_vec_tp_ev(nth(1, t0), cons([3, nth(2, t0)], kstk))
    elif al_equal(head(t0), "vn"):
        return xa_gtyp_strip_vec_tp_ev(nth(2, t0), cons([10, nth(1, t0), nth(3, t0), xa_nth_safe(4, t0)], kstk))
    else:
        return xa_gtyp_strip_vec_tp_cont(t0, kstk)

# Continuation dispatcher for `xa-gtyp-strip-vec-tp-ev`.
def xa_gtyp_strip_vec_tp_cont(val, kstk):
    if (kstk is None):
        return val
    else:
        fr = head(kstk)
        rem = tail(kstk)
        kind = head(fr)
        if al_equal(kind, 0):
            ndone = cons(val, nth(3, fr))
            rest = nth(4, fr)
            lits = nth(5, fr)
            if (rest is None):
                rargs = reverse(ndone)
                if pairp(lits):
                    return xa_gtyp_strip_vec_tp_ev(head(lits), cons([7, nth(1, fr), nth(2, fr), rargs, None, tail(lits)], rem))
                elif (not (lits is None)):
                    return xa_gtyp_strip_vec_tp_cont([nth(1, fr), nth(2, fr), rargs, lits], rem)
                else:
                    return xa_gtyp_strip_vec_tp_cont([nth(1, fr), nth(2, fr), rargs], rem)
            else:
                return xa_gtyp_strip_vec_tp_ev(head(rest), cons([0, nth(1, fr), nth(2, fr), ndone, tail(rest), lits], rem))
        elif al_equal(kind, 1):
            ndone = cons(val, nth(1, fr))
            rest = nth(2, fr)
            if (rest is None):
                return xa_gtyp_strip_vec_tp_ev(nth(3, fr), cons([2, reverse(ndone), nth(4, fr)], rem))
            else:
                return xa_gtyp_strip_vec_tp_ev(head(rest), cons([1, ndone, tail(rest), nth(3, fr), nth(4, fr)], rem))
        elif al_equal(kind, 2):
            return xa_gtyp_strip_vec_tp_cont(xa_gtyp_mk_fn(nth(1, fr), val, nth(2, fr)), rem)
        elif al_equal(kind, 3):
            return xa_gtyp_strip_vec_tp_ev(nth(1, fr), cons([4, val], rem))
        elif al_equal(kind, 4):
            return xa_gtyp_strip_vec_tp_cont(["u", nth(1, fr), val], rem)
        elif al_equal(kind, 5):
            ndone = cons(val, nth(1, fr))
            rest = nth(2, fr)
            expl = nth(3, fr)
            if (rest is None):
                return xa_gtyp_strip_vec_tp_cont((["values", reverse(ndone), True] if al_truthy(expl) else ["values", reverse(ndone)]), rem)
            else:
                return xa_gtyp_strip_vec_tp_ev(head(rest), cons([5, ndone, tail(rest), expl], rem))
        elif al_equal(kind, 6):
            return xa_gtyp_strip_vec_tp_cont(xa_gtyp_mk_opt_k(val, nth(1, fr)), rem)
        elif al_equal(kind, 7):
            ndone = cons(val, nth(4, fr))
            rest = nth(5, fr)
            if (rest is None):
                return xa_gtyp_strip_vec_tp_cont([nth(1, fr), nth(2, fr), nth(3, fr), reverse(ndone)], rem)
            else:
                return xa_gtyp_strip_vec_tp_ev(head(rest), cons([7, nth(1, fr), nth(2, fr), nth(3, fr), ndone, tail(rest)], rem))
        elif al_equal(kind, 9):
            ndone = cons(val, nth(1, fr))
            rest = nth(2, fr)
            inf = nth(3, fr)
            if (rest is None):
                return xa_gtyp_strip_vec_tp_cont(xa_gtyp_mk_or_k(reverse(ndone), inf), rem)
            else:
                return xa_gtyp_strip_vec_tp_ev(head(rest), cons([9, ndone, tail(rest), inf], rem))
        elif al_equal(kind, 10):
            return xa_gtyp_strip_vec_tp_cont(xa_gtyp_mk_vn_k(nth(1, fr), val, nth(2, fr), nth(3, fr)), rem)
        else:
            ndone = cons(val, nth(2, fr))
            rest = nth(3, fr)
            if (rest is None):
                return xa_gtyp_strip_vec_tp_cont(xa_gtyp_mk_h(nth(1, fr), reverse(ndone), nth(4, fr)), rem)
            else:
                return xa_gtyp_strip_vec_tp_ev(head(rest), cons([8, nth(1, fr), ndone, tail(rest), nth(4, fr)], rem))

# Strips flow-sensitive predicate refinements from rigid `"tp"` parameters before storing into `subst` or containers,
# together with the element types a heterogeneous list literal records: a type variable or container slot
# may later hold other lists, which those element types would not cover. The obligations stay (slot 3).
def xa_gtyp_strip_vec_tp(tp):
    if (not pairp(tp)):
        return tp
    elif (al_equal(head(tp), "h") and al_equal(nth(1, tp), "list")):
        if (tail(tail(tp)) is None):
            return tp
        else:
            return xa_gtyp_strip_het_list(tp)
    elif (not (xa_gtyp_tp_ref_kind(tp) is None)):
        return ["tp", nth(1, tp)]
    elif al_truthy(xa_gtyp_has_vec_tp_p([tp])):
        return xa_gtyp_strip_vec_tp_ev(tp, None)
    else:
        return tp

# Element-less form of a heterogeneous list type `h` for a type-variable or container slot: its recorded element
# types go, but the obligations it owes stay as slot 3 (`xa-gtyp-het-own-obl`).
def xa_gtyp_strip_het_list(h):
    return xa_gtyp_mk_h("list", None, xa_gtyp_het_own_obl(h, None))

# Explicit-stack HM + gradual + subtyping unifier (`car` = actual, `cdr` = expected) supporting `any`, `"nil"`,
# nullable `"?"`, `"values"`, `"tuple"`, `"future"`, `"fn"` sub-effecting, `"uv"`, `"tp"`, structs, and `"h"`.
def xa_gtyp_unify_loop(stk, subst):
    return xa_gtyp_unify_loop_n(stk, subst, 0)

# Worker of `xa-gtyp-unify-loop` threading the processed-pair count `n` (bounded by 4x `xa-gtyp-size-lim`); a uv
# unified with a heterogeneous slot `"__het__"` binds to `any`, so the marker never escapes as a type. Gradual
# `any`, bare `fn` and bare container names stay compatible with everything except a definite effect claim. A bound
# uv whose binding has a bottom slot is rebound once a pair puts a type against that slot (`xa-gtyp-bot-rebind-p`), and
# a heterogeneous vector literal type's recorded slots take in only matching slots (`xa-gtyp-unify-het-slots`).
def xa_gtyp_unify_loop_n(stk, subst, n0):
    if (stk is None):
        return cons(True, subst)
    else:
        pr = head(stk)
        rem = tail(stk)
        n = (n0 + 1)
        _c = xa_gtyp_size_chk_in(n, (4 * xa_gtyp_size_lim()), subst)
        t1 = xa_gtyp_deref(head(pr), subst)
        t2 = xa_gtyp_deref(tail(pr), subst)
        if al_eq(t1, sym("xa-gtyp-inv-recheck")):
            if al_truthy(xa_gtyp_inv_args_claim_ok_p(nth(0, t2), nth(1, t2), nth(2, t2), nth(3, t2), subst)):
                return xa_gtyp_unify_loop_n(rem, subst, n)
            else:
                return cons(None, subst)
        elif al_eq(t1, sym("xa-gtyp-bot-rebind")):
            key = xa_gtyp_uv_key(nth(1, t2))
            nb = xa_gtyp_resolve_eval(xa_gtyp_bot_narrow(nth(2, t2), nth(3, t2), subst), subst, None)
            s1 = xa_avl_put(key, nb, subst)
            return xa_gtyp_unify_loop_n(rem, (xa_gtyp_rigid_mark(key, s1) if al_truthy(xa_gtyp_has_bot_p(nb, s1)) else s1), n)
        elif ((not al_equal(t1, "__err__")) and
            (not (pairp(t1) and al_equal(head(t1), "uv"))) and
            (not (xa_gtyp_flex_bot_key(tail(pr), subst) is None)) and
            (xa_gtyp_occurs_p(nth(1, xa_gtyp_uv_chain_end(tail(pr), subst)), [t1], subst) is None)):
            key = xa_gtyp_flex_bot_key(tail(pr), subst)
            nb = xa_gtyp_resolve_eval(xa_gtyp_bot_fill(t1, t2, subst), subst, None)
            return xa_gtyp_unify_loop_n(cons(cons(t1, nb), rem), xa_avl_put(key, nb, subst), n)
        elif (pairp(tail(pr)) and
            al_equal(head(tail(pr)), "uv") and
            al_truthy(xa_gtyp_rigid_raw_p(tail(pr), subst)) and
            al_truthy(xa_gtyp_bot_sink_bad_p(t1, t2, subst))):
            return cons(None, subst)
        elif al_truthy(xa_gtyp_bot_rebind_p(head(pr), t2, t1, subst)):
            return xa_gtyp_unify_loop_n(cons(cons(t1, t2), xa_gtyp_bot_rebind_push(pr, t1, t2, subst, rem)), subst, n)
        elif al_eq(t1, sym("xa-gtyp-eff-cov")):
            return xa_gtyp_unify_eff_cov(t2, rem, subst, n)
        elif ((t1 is None) and
            (not (t2 is None)) and
            (not (pairp(t2) and al_equal(head(t2), "eff"))) and
            al_truthy(xa_gtyp_eff_cast_bad_p(t2, xa_gtyp_absorb_unk_deep(tail(pr), subst)))):
            return cons(None, subst)
        elif ((t2 is None) and
            pairp(t1) and
            al_equal(head(t1), "eff") and
            (xa_gtyp_evars_has_euv_p(nth(2, t1)) is None)):
            return cons(None, subst)
        elif ((t2 is None) and al_truthy(xa_gtyp_eff_claim_neg_p(t1, subst))):
            return cons(None, subst)
        elif ((t1 is None) and al_truthy(xa_gtrec_top_rec_p(t2, subst))):
            return cons(None, subst)
        elif ((t1 is None) and
            pairp(t2) and
            al_equal(head(t2), "uv") and
            (al_truthy(xa_gtyp_ja_p(xa_gtyp_deref_raw(head(pr), subst))) or
                al_truthy(xa_gtyp_ea_p(xa_gtyp_deref_raw(head(pr), subst))))):
            return xa_gtyp_unify_loop_n(rem, xa_avl_put(xa_gtyp_uv_key(nth(1, t2)), xa_gtyp_deref_raw(head(pr), subst), subst), n)
        elif ((t1 is None) and pairp(t2) and (not al_equal(head(t2), "eff"))):
            return xa_gtyp_unify_loop_n(rem, xa_gtyp_absorb_unk_deep(tail(pr), subst), n)
        elif (al_equal(t2, "__err__") and pairp(t1) and al_equal(head(t1), "uv")):
            return xa_gtyp_unify_loop_n(rem, xa_avl_put(xa_gtyp_uv_key(nth(1, t1)), "__err__", subst), n)
        elif ((t1 is None) or (t2 is None) or al_equal(t1, "__err__") or al_equal(t2, "__err__")):
            return xa_gtyp_unify_loop_n(rem, subst, n)
        elif (pairp(t1) and al_equal(head(t1), "uv")):
            return xa_gtyp_unify_uv_t1(t1, t2, rem, subst, n)
        elif (pairp(t2) and al_equal(head(t2), "uv")):
            return xa_gtyp_unify_uv_t2(t1, t2, rem, subst, n)
        elif al_equal(t1, "nil"):
            return xa_gtyp_unify_nil_t1(t2, rem, subst, n)
        elif al_equal(t2, "nil"):
            return cons(None, subst)
        elif (pairp(t2) and al_equal(head(t2), "?")):
            if (pairp(t1) and al_equal(head(t1), "?")):
                return xa_gtyp_unify_loop_n(cons(cons(nth(1, t1), nth(1, t2)), rem), subst, n)
            else:
                return xa_gtyp_unify_loop_n(cons(cons(t1, nth(1, t2)), rem), subst, n)
        elif (pairp(t1) and al_equal(head(t1), "?")):
            return cons(None, subst)
        elif al_truthy(xa_gtyp_or_p(t1)):
            return xa_gtyp_unify_or_t1(t1, t2, rem, subst, n)
        elif al_truthy(xa_gtyp_or_p(t2)):
            return xa_gtyp_unify_or_t2(t1, t2, rem, subst, n)
        elif (pairp(t1) and al_equal(head(t1), "eff") and pairp(t2) and al_equal(head(t2), "eff")):
            if (al_truthy(xa_gtyp_eff_sub_p(t1, t2)) and al_truthy(xa_gtyp_eff_sub_p(t2, t1))):
                return xa_gtyp_unify_loop_n(rem, subst, n)
            else:
                return cons(None, subst)
        elif ((pairp(t1) and al_equal(head(t1), "eff")) or (pairp(t2) and al_equal(head(t2), "eff"))):
            return cons(None, subst)
        elif (al_truthy(xa_gtyp_vn_p(t1)) or al_truthy(xa_gtyp_vn_p(t2))):
            r = xa_gtyp_unify_vn(t1, t2, rem, subst, n)
            if al_truthy(head(r)):
                return r
            else:
                return cons(None, subst)
        elif (pairp(t1) and al_equal(head(t1), "values") and pairp(t2) and al_equal(head(t2), "values")):
            if al_equal(xa_list_len(nth(1, t1)), xa_list_len(nth(1, t2))):
                return xa_gtyp_unify_loop_n(xa_gtyp_push_pairs(nth(1, t1), nth(1, t2), rem), subst, n)
            else:
                return cons(None, subst)
        elif ((pairp(t1) and al_equal(head(t1), "values")) or (pairp(t2) and al_equal(head(t2), "values"))):
            return cons(None, subst)
        elif (al_truthy(xa_gtrec_term_p(t1)) or al_truthy(xa_gtrec_term_p(t2))):
            return xa_gtrec_unify(t1, t2, rem, subst, n)
        elif (stringp(t1) and stringp(t2)):
            return xa_gtyp_unify_strs(t1, t2, rem, subst, n)
        elif (pairp(t1) and al_equal(head(t1), "h") and pairp(t2) and al_equal(head(t2), "h")):
            return xa_gtyp_unify_h_h(t1, t2, rem, subst, n)
        elif (pairp(t1) and al_equal(head(t1), "h") and stringp(t2)):
            if (al_truthy(xa_gtyp_het_compat_str_p(t1, t2)) and (xa_gtyp_eff_claim_neg_p(t1, subst) is None)):
                return xa_gtyp_unify_loop_n(rem, subst, n)
            else:
                return cons(None, subst)
        elif (stringp(t1) and pairp(t2) and al_equal(head(t2), "h")):
            return xa_gtyp_unify_str_h(t1, t2, rem, subst, n)
        elif (pairp(t1) and al_equal(head(t1), "h") and pairp(t2) and al_equal(head(t2), "g")):
            return xa_gtyp_unify_h_g(t1, t2, rem, subst, n)
        elif (pairp(t1) and al_equal(head(t1), "g") and pairp(t2) and al_equal(head(t2), "h")):
            return xa_gtyp_unify_g_h(t1, t2, rem, subst, n)
        elif (pairp(t1) and (al_equal(head(t1), "g") or al_equal(head(t1), "m")) and stringp(t2)):
            if (al_truthy(xa_gtyp_gradual_compat_p(t1, t2)) and (xa_gtyp_erase_neg_p(t1, subst) is None)):
                return xa_gtyp_unify_loop_n(rem, subst, n)
            else:
                return cons(None, subst)
        elif (stringp(t1) and pairp(t2) and (al_equal(head(t2), "g") or al_equal(head(t2), "m"))):
            if (al_truthy(xa_gtyp_gradual_compat_p(t2, t1)) and (xa_gtyp_eff_cast_bad_p(t2, subst) is None)):
                return xa_gtyp_unify_loop_n(rem, xa_gtyp_absorb_unk_deep(t2, subst), n)
            else:
                return cons(None, subst)
        elif (pairp(t1) and al_equal(head(t1), "u")):
            return xa_gtyp_unify_loop_n(cons(cons(nth(1, t1), t2), cons(cons(nth(2, t1), t2), rem)), subst, n)
        elif (pairp(t2) and al_equal(head(t2), "u")):
            return xa_gtyp_unify_loop_n(cons(cons(t1, nth(1, t2)), cons(cons(t1, nth(2, t2)), rem)), subst, n)
        elif ((pairp(t1) and al_equal(head(t1), "fn")) or (pairp(t2) and al_equal(head(t2), "fn"))):
            return xa_gtyp_unify_fn(t1, t2, rem, subst, n)
        elif (pairp(t1) and pairp(t2) and al_equal(head(t1), "tp") and al_equal(head(t2), "tp")):
            if al_equal(nth(1, t1), nth(1, t2)):
                return xa_gtyp_unify_loop_n(rem, subst, n)
            else:
                return cons(None, subst)
        elif (pairp(t1) and
            pairp(t2) and
            (al_equal(head(t1), "g") or al_equal(head(t1), "m")) and
            (al_equal(head(t2), "g") or al_equal(head(t2), "m"))):
            return xa_gtyp_unify_gm_gm(t1, t2, rem, subst, n)
        else:
            return cons(None, subst)

# `unify-loop-n` uv-left arm: binds a free unification variable to `t2`, intercepts `uv == uv`, `__het__` erasure, and
# the occurs check that would create a cyclic substitution.
# local
def xa_gtyp_unify_uv_t1(t1, t2, rem, subst, n):
    if (pairp(t2) and al_equal(head(t2), "uv") and al_equal(nth(1, t1), nth(1, t2))):
        return xa_gtyp_unify_loop_n(rem, subst, n)
    elif al_equal(t2, "__het__"):
        return xa_gtyp_unify_loop_n(rem, xa_avl_put(xa_gtyp_uv_key(nth(1, t1)), None, subst), n)
    elif al_truthy(xa_gtyp_occurs_p(nth(1, t1), [t2], subst)):
        return cons(None, subst)
    else:
        s1 = xa_avl_put(xa_gtyp_uv_key(nth(1, t1)), xa_gtyp_strip_vec_tp(t2), subst)
        return xa_gtyp_unify_loop_n(rem, (
            xa_gtyp_rigid_mark(xa_gtyp_uv_key(nth(1, t1)), s1)
            if al_truthy(xa_gtyp_has_bot_p(t2, subst))
            else s1
        ), n)

# `unify-loop-n` uv-right arm: binds a free unification variable to `t1`, intercepting `__het__` and occurs.
# local
def xa_gtyp_unify_uv_t2(t1, t2, rem, subst, n):
    if al_equal(t1, "__het__"):
        return xa_gtyp_unify_loop_n(rem, xa_avl_put(xa_gtyp_uv_key(nth(1, t2)), None, subst), n)
    elif al_truthy(xa_gtyp_occurs_p(nth(1, t2), [t1], subst)):
        return cons(None, subst)
    else:
        return xa_gtyp_unify_loop_n(rem, xa_avl_put(
            xa_gtyp_uv_key(nth(1, t2)),
            xa_gtrec_bind_widen(xa_sym_widen_deep(xa_gtyp_strip_vec_tp(t1)), subst),
            subst
        ), n)

# `unify-loop-n` `nil`-left arm: `nil` accepts `nil`/`bool`/`list`/`(? T)`/`list`-head generic/`(u ...)` union/`(or ...)` carrying nil; fails otherwise.
# local
def xa_gtyp_unify_nil_t1(t2, rem, subst, n):
    if (al_equal(t2, "nil") or al_equal(t2, "bool") or al_equal(t2, "list")):
        return xa_gtyp_unify_loop_n(rem, subst, n)
    elif (pairp(t2) and al_equal(head(t2), "?")):
        return xa_gtyp_unify_loop_n(rem, xa_vlu_tx_absorb_type(nth(1, t2), subst), n)
    elif (pairp(t2) and
        (al_equal(head(t2), "g") or al_equal(head(t2), "h")) and
        al_equal(nth(1, t2), "list")):
        return xa_gtyp_unify_loop_n(rem, subst, n)
    elif (pairp(t2) and al_equal(head(t2), "u")):
        return xa_gtyp_unify_loop_n(cons(cons("nil", nth(1, t2)), cons(cons("nil", nth(2, t2)), rem)), subst, n)
    elif al_truthy(xa_gtyp_or_p(t2)):
        if al_truthy(xa_gtyp_or_nil_ok_p(nth(1, t2))):
            return xa_gtyp_unify_loop_n(rem, subst, n)
        else:
            return cons(None, subst)
    else:
        return cons(None, subst)

# `unify-loop-n` `(or ...)`-left arm: unifies each `t1` member against `t2` (member-wise when `t2` is also `(or ...)`).
# local
def xa_gtyp_unify_or_t1(t1, t2, rem, subst, n):
    if al_truthy(xa_gtyp_or_p(t2)):
        r = xa_gtyp_unify_or_all(nth(1, t1), nth(1, t2), subst, n)
        if al_truthy(head(r)):
            return xa_gtyp_unify_loop_n(rem, tail(r), n)
        else:
            return cons(None, subst)
    else:
        r = xa_gtyp_unify_or_every(nth(1, t1), t2, subst, n)
        if al_truthy(head(r)):
            return xa_gtyp_unify_loop_n(rem, tail(r), n)
        else:
            return cons(None, subst)

# `unify-loop-n` `(or ...)`-right arm: `t1` only needs to match one member of `t2`'s union.
# local
def xa_gtyp_unify_or_t2(t1, t2, rem, subst, n):
    r = xa_gtyp_unify_or_some(t1, nth(1, t2), subst, n)
    if al_truthy(head(r)):
        return xa_gtyp_unify_loop_n(rem, tail(r), n)
    else:
        return cons(None, subst)

# `unify-loop-n` bare-name/bare-name arm: identical, numeric-widenable, symbol-widenable, or the handful of accepted
# vec/struct, list/pair relations unify; a bare `vec` never satisfies a struct's own field claims, and a struct owing
# a negative effect obligation never passes for a bare `vec` (whose reads are `any`).
# local
def xa_gtyp_unify_strs(t1, t2, rem, subst, n):
    if al_equal(t1, t2):
        return xa_gtyp_unify_loop_n(rem, subst, n)
    elif al_truthy(xa_gtyp_num_widen_ok_p(t1, t2)):
        return xa_gtyp_unify_loop_n(rem, subst, n)
    elif (al_equal(t1, "i64b") and
        (xa_gtyp_subst_strict_p(subst) is None) and
        (xa_nt_code_p(t2) is None) and
        (xa_gtyp_eff_cast_bad_p(t2, subst) is None)):
        return xa_gtyp_unify_loop_n(rem, subst, n)
    elif al_truthy(xa_sym_widen_ok_p(t1, t2)):
        return xa_gtyp_unify_loop_n(rem, subst, n)
    elif (al_equal(t1, "vec") and
        al_truthy(xa_typ_is_struct_p(t2)) and
        al_truthy(xa_gtyp_nom_claim_p(t2, subst))):
        return cons(None, subst)
    elif (al_equal(t2, "vec") and
        al_truthy(xa_typ_is_struct_p(t1)) and
        al_truthy(xa_gtyp_nom_negclaim_p(t1, subst))):
        return cons(None, subst)
    elif ((al_truthy(xa_typ_is_struct_p(t1)) and al_equal(t2, "vec")) or
        (al_truthy(xa_typ_is_struct_p(t2)) and al_equal(t1, "vec")) or
        (al_equal(t1, "list") and al_equal(t2, "pair")) or
        (al_equal(t1, "pair") and al_equal(t2, "list"))):
        return xa_gtyp_unify_loop_n(rem, subst, n)
    else:
        return cons(None, subst)

# `unify-loop-n` `h`/`h` arm: heterogeneous lists unify slot by slot or element by element; a mismatched head fails.
# local
def xa_gtyp_unify_h_h(t1, t2, rem, subst, n):
    if (al_equal(nth(1, t1), nth(1, t2)) is None):
        return cons(None, subst)
    elif al_truthy(xa_gtyp_het_vec_slots_p(t2)):
        return xa_gtyp_unify_het_slots(xa_nth_safe(2, t1), t2, rem, subst, n)
    elif (xa_gtyp_het_list_elems_p(t2) is None):
        return xa_gtyp_unify_loop_n(rem, subst, n)
    elif al_truthy(xa_gtyp_het_list_elems_p(t1)):
        r = xa_gtyp_unify_or_all(nth(2, t1), nth(2, t2), subst, n)
        if al_truthy(head(r)):
            return xa_gtyp_unify_loop_n(rem, tail(r), n)
        else:
            return cons(None, subst)
    else:
        return cons(None, subst)

# `unify-loop-n` bare-name / `h` arm: accepts when compatible and fills slot-typed vectors.
# local
def xa_gtyp_unify_str_h(t1, t2, rem, subst, n):
    if (xa_gtyp_het_compat_str_p(t2, t1) is None):
        return cons(None, subst)
    elif al_truthy(xa_gtyp_het_vec_slots_p(t2)):
        return xa_gtyp_unify_het_slots(None, t2, rem, subst, n)
    else:
        return xa_gtyp_unify_loop_n(rem, subst, n)

# `unify-loop-n` `h` / `g` arm: vec-literal into tuple pushes per-slot pairs, a monomorphic element covers an
# `(or A B ...)` destination, and the compatible path checks each literal slot. A literal owing a negative effect
# obligation never meets an `any` element slot (`(list any)`, `(pair any any)`, `(vec any)`), which would erase it.
# local
def xa_gtyp_unify_h_g(t1, t2, rem, subst, n):
    if (al_equal(nth(1, t1), "vec") and al_equal(nth(1, t2), "tuple")):
        lits = xa_nth_safe(2, t1)
        es = nth(2, t2)
        if (pairp(lits) and al_equal(xa_list_len(lits), xa_list_len(es))):
            return xa_gtyp_unify_loop_n(xa_gtyp_push_pairs(lits, es, rem), subst, n)
        else:
            return cons(None, subst)
    elif al_truthy(xa_gtyp_het_or_elem_p(t1, t2, subst)):
        return xa_gtyp_unify_loop_n(xa_gtyp_push_all_to_one(nth(2, t1), head(nth(2, t2)), rem), subst, n)
    elif al_truthy(xa_gtyp_het_compat_g_p(t1, t2, subst)):
        if pairp(xa_nth_safe(3, t2)):
            return xa_gtyp_unify_lit_slots(xa_nth_safe(2, t1), nth(3, t2), t2, rem, subst, n)
        elif al_truthy(xa_gtyp_eff_claim_neg_p(t1, subst)):
            return cons(None, subst)
        else:
            return xa_gtyp_unify_loop_n(rem, subst, n)
    else:
        return cons(None, subst)

# `unify-loop-n` `g` / `h` arm: fills slot-typed vectors when the generic shape is compatible.
# local
def xa_gtyp_unify_g_h(t1, t2, rem, subst, n):
    if (xa_gtyp_het_compat_g_p(t2, t1, subst) is None):
        return cons(None, subst)
    elif al_truthy(xa_gtyp_het_vec_slots_p(t2)):
        return xa_gtyp_unify_het_slots(xa_nth_safe(3, t1), t2, rem, subst, n)
    else:
        return xa_gtyp_unify_loop_n(rem, subst, n)

# `unify-loop-n` `fn`/`fn` arm (merging the three fn-related dispatch cases): handles bare `fn` on either side
# (claim-neg check / absorb) and full `(fn ...)`/`(fn ...)` with contravariant param, covariant return, and `!e <= !e'`.
# local
def xa_gtyp_unify_fn(t1, t2, rem, subst, n):
    if (pairp(t1) and al_equal(head(t1), "fn") and al_equal(t2, "fn")):
        if al_truthy(xa_gtyp_eff_claim_neg_p(t1, subst)):
            return cons(None, subst)
        else:
            return xa_gtyp_unify_loop_n(rem, subst, n)
    elif (al_equal(t1, "fn") and pairp(t2) and al_equal(head(t2), "fn")):
        if al_truthy(xa_gtyp_eff_cast_bad_p(t2, subst)):
            return cons(None, subst)
        else:
            return xa_gtyp_unify_loop_n(rem, xa_gtyp_absorb_unk_deep(t2, subst), n)
    elif (pairp(t1) and al_equal(head(t1), "fn") and pairp(t2) and al_equal(head(t2), "fn")):
        if (al_equal(xa_list_len(nth(1, t1)), xa_list_len(nth(1, t2))) and
            al_truthy(xa_gtyp_eff_sub_p(xa_gtyp_fn_eff(t1), xa_gtyp_fn_eff(t2))) and
            (xa_gtyp_bot_sinks_bad_p(nth(1, t2), nth(1, t1), subst) is None)):
            return xa_gtyp_unify_loop_n(cons(cons(nth(2, t1), nth(2, t2)), xa_gtyp_push_pairs(nth(1, t2), nth(1, t1), rem)), subst, n)
        else:
            return cons(None, subst)
    else:
        return cons(None, subst)

# `unify-loop-n` `(g/m ...)` on both sides arm: identical nominal heads with per-arg invariance recheck, plus the
# `vec`/`tuple`, `tuple`/`vec` 1-arg, and `list`/`pair` shape bridges.
# local
def xa_gtyp_unify_gm_gm(t1, t2, rem, subst, n):
    if (al_equal(nth(1, t1), nth(1, t2)) and
        al_equal(xa_list_len(nth(2, t1)), xa_list_len(nth(2, t2)))):
        mode = xa_gtyp_inv_mode(nth(1, t1))
        if al_truthy(xa_gtyp_inv_args_claim_ok_p(nth(1, t1), mode, nth(2, t1), nth(2, t2), subst)):
            if pairp(xa_nth_safe(3, t2)):
                return xa_gtyp_unify_lit_slots(xa_nth_safe(3, t1), nth(3, t2), t2, xa_gtyp_push_g_args(nth(1, t1), mode, nth(2, t1), nth(2, t2), subst, 0, xa_gtyp_inv_recheck_push(nth(1, t1), mode, nth(2, t1), nth(2, t2), subst, rem)), subst, n)
            else:
                return xa_gtyp_unify_loop_n(xa_gtyp_push_g_args(nth(1, t1), mode, nth(2, t1), nth(2, t2), subst, 0, xa_gtyp_inv_recheck_push(nth(1, t1), mode, nth(2, t1), nth(2, t2), subst, rem)), subst, n)
        else:
            return cons(None, subst)
    elif (al_equal(nth(1, t1), "vec") and al_equal(nth(1, t2), "tuple")):
        lits = xa_nth_safe(3, t1)
        es = nth(2, t2)
        if (pairp(lits) and al_equal(xa_list_len(lits), xa_list_len(es))):
            return xa_gtyp_unify_loop_n(xa_gtyp_push_pairs(lits, es, rem), subst, n)
        else:
            return cons(None, subst)
    elif (al_equal(nth(1, t1), "tuple") and
        al_equal(nth(1, t2), "vec") and
        al_equal(xa_list_len(nth(2, t2)), 1)):
        return xa_gtyp_unify_loop_n(xa_gtyp_push_all_to_one(nth(2, t1), head(nth(2, t2)), rem), subst, n)
    elif (al_equal(nth(1, t1), "list") and
        al_equal(xa_list_len(nth(2, t1)), 1) and
        al_equal(nth(1, t2), "pair") and
        al_equal(xa_list_len(nth(2, t2)), 2)):
        return xa_gtyp_unify_loop_n(cons(cons(nth(0, nth(2, t1)), nth(0, nth(2, t2))), cons(cons(t1, nth(1, nth(2, t2))), rem)), subst, n)
    elif (al_equal(nth(1, t2), "list") and
        al_equal(xa_list_len(nth(2, t2)), 1) and
        al_equal(nth(1, t1), "pair") and
        al_equal(xa_list_len(nth(2, t1)), 2)):
        return xa_gtyp_unify_loop_n(cons(cons(nth(0, nth(2, t1)), nth(0, nth(2, t2))), cons(cons(nth(1, nth(2, t1)), t2), rem)), subst, n)
    else:
        return cons(None, subst)

# Wave-T11 covariant-effect arm of `xa-gtyp-unify-loop-n`: a definite effect pair passes when the actual set is a
# subset of the expected one, and anything else falls back to the invariant unify path.
def xa_gtyp_unify_eff_cov(t2, rem, subst, n):
    ea = xa_gtyp_deref(head(t2), subst)
    eb = xa_gtyp_deref(tail(t2), subst)
    if (pairp(ea) and al_equal(head(ea), "eff") and pairp(eb) and al_equal(head(eb), "eff")):
        if al_truthy(xa_gtyp_eff_sub_p(ea, eb)):
            return xa_gtyp_unify_loop_n(rem, subst, n)
        else:
            return cons(None, subst)
    else:
        return xa_gtyp_unify_loop_n(cons(cons(ea, eb), rem), subst, n)

# Unifies an actual vector whose literal slot types are `ls1` (nil when unknown) against the heterogeneous vector
# literal type `t2`, whose recorded slots a tuple check reads as exact claims: equal-length slots pair up, other
# recorded slots fail, and unknown slots pass only when no slot of `t2` makes a definite effect claim
# (`xa-gtyp-eff-cast-bad-p`), binding `t2`'s open variables to `any` like any other unknown actual.
def xa_gtyp_unify_het_slots(ls1, t2, rem, subst, n):
    if (pairp(ls1) and al_equal(xa_list_len(ls1), xa_list_len(nth(2, t2)))):
        return xa_gtyp_unify_loop_n(xa_gtyp_push_pairs(ls1, nth(2, t2), rem), subst, n)
    elif pairp(ls1):
        return cons(None, subst)
    elif al_truthy(xa_gtyp_eff_cast_bad_p(t2, subst)):
        return cons(None, subst)
    else:
        return xa_gtyp_unify_loop_n(rem, xa_gtyp_absorb_unk_deep(t2, subst), n)

# Unifies the recorded literal slot types `ls1` of an actual vector (nil when unknown) against the recorded slots `ls2`
# of an expected `("g" "vec" (E) ls2)` term `t2` (exact per-slot claims a tuple check reads): equal-length slots pair
# up, other recorded slots fail, and unknown slots pass only when no slot makes a claim (`xa-gtyp-claim-bot-p`).
def xa_gtyp_unify_lit_slots(ls1, ls2, t2, rem, subst, n):
    if (pairp(ls1) and al_equal(xa_list_len(ls1), xa_list_len(ls2))):
        return xa_gtyp_unify_loop_n(xa_gtyp_push_pairs(ls1, ls2, rem), subst, n)
    elif pairp(ls1):
        return cons(None, subst)
    elif al_truthy(xa_gtyp_claim_bot_p(ls2, subst)):
        return cons(None, subst)
    else:
        return xa_gtyp_unify_loop_n(rem, xa_gtyp_absorb_unk_deep(t2, subst), n)

# True when the raw term `r` is a bound unification variable whose chain end is rigid (`xa-gtyp-rigid-key-p`).
def xa_gtyp_rigid_raw_p(r, subst):
    return (
        xa_gtyp_rigid_key_p(xa_gtyp_uv_key(nth(1, xa_gtyp_uv_chain_end(r, subst))), subst)
        if (not (subst.get(xa_gtyp_uv_key(nth(1, r))) is None))
        else None
    )

# True when a value of type `a` flowing into a receiver of type `e` would put a value into one of `e`'s bottom slots:
# a `"__err__"` receiver slot met by anything but bottom or an open variable (which binds to it), followed through
# matching constructors, with a function's parameters flowing back the other way. Such a receiver is RIGID (a
# function's parameter, a rigid binding): its body or users assumed the slot empty, so the value must be refused.
# Never inside a bottom-flag probe (`" ?probe"`, `xa-gtyp-probe-body`), whose parameters are bottom by construction.
def xa_gtyp_bot_sink_bad_p(a, e, subst):
    return (
        xa_gtyp_bot_sink_loop([cons(a, e)], subst, 0, None)
        if (subst.get(" ?probe") is None)
        else None
    )

# True when some argument type of `as` would put a value into a bottom slot of the matching receiver type in `es`.
def xa_gtyp_bot_sinks_bad_p(as_, es, subst):
    if ((pairp(as_) is None) or (pairp(es) is None)):
        return None
    elif al_truthy(xa_gtyp_bot_sink_bad_p(head(as_), head(es), subst)):
        return True
    else:
        return xa_gtyp_bot_sinks_bad_p(tail(as_), tail(es), subst)

# Worker of `xa-gtyp-bot-sink-bad-p` over `(source . receiver)` pairs aligned structurally; mismatched shapes stop the
# walk there (the unifier itself decides whether they fit).
def xa_gtyp_bot_sink_loop(stk, subst, n, seen):
    if (stk is None):
        return None
    else:
        ra = head(head(stk))
        re = tail(head(stk))
        mk = (
            (str((nth(1, ra) if pairp(ra) else ra)) + ("|" + str((nth(1, re) if pairp(re) else re))))
            if ((pairp(ra) and al_equal(head(ra), "uv")) or (pairp(re) and al_equal(head(re), "uv")))
            else None
        )
        dup = (al_bool((not (mk is None))) and al_bool((not (xa_sb_has_p(mk, seen) is None))))
        seen_2 = (seen if (mk is None) else xa_avl_put(mk, True, seen))
        a = (None if al_truthy(dup) else xa_gtyp_deref(ra, subst))
        e = ("__ok__" if al_truthy(dup) else xa_gtyp_deref(re, subst))
        rem = tail(stk)
        if (n > (4 * xa_gtyp_size_lim())):
            return True
        elif al_truthy(dup):
            return xa_gtyp_bot_sink_loop(rem, subst, (n + 1), seen_2)
        elif al_equal(e, "__err__"):
            if (al_equal(a, "__err__") or (pairp(a) and al_equal(head(a), "uv"))):
                return xa_gtyp_bot_sink_loop(rem, subst, (n + 1), seen_2)
            else:
                return True
        elif (pairp(e) and
            ((a is None) or (stringp(a) and (not al_equal(a, "nil")) and (not al_equal(a, "__err__")))) and
            al_truthy(xa_gtyp_bot_pos_loop([cons(e, True)], subst, 1, None))):
            return True
        elif ((pairp(a) is None) or (pairp(e) is None)):
            return xa_gtyp_bot_sink_loop(rem, subst, (n + 1), seen_2)
        elif al_equal(head(e), "?"):
            return xa_gtyp_bot_sink_loop(cons(cons((nth(1, a) if al_equal(head(a), "?") else a), nth(1, e)), rem), subst, (n + 1), seen_2)
        elif ((al_equal(head(a), "g") or al_equal(head(a), "m")) and
            (al_equal(head(e), "g") or al_equal(head(e), "m")) and
            al_equal(nth(1, a), nth(1, e)) and
            al_equal(xa_list_len(nth(2, a)), xa_list_len(nth(2, e)))):
            la = xa_nth_safe(3, a)
            le = xa_nth_safe(3, e)
            r1 = (
                xa_gtyp_push_pairs(la, le, rem)
                if (pairp(la) and pairp(le) and al_equal(xa_list_len(la), xa_list_len(le)))
                else rem
            )
            return xa_gtyp_bot_sink_loop(xa_gtyp_push_g_args(nth(1, a), xa_gtyp_inv_mode(nth(1, a)), nth(2, a), nth(2, e), subst, 0, r1), subst, (n + 1), seen_2)
        elif (al_equal(head(a), "fn") and
            al_equal(head(e), "fn") and
            al_equal(xa_list_len(nth(1, a)), xa_list_len(nth(1, e)))):
            return xa_gtyp_bot_sink_loop(cons(cons(nth(2, a), nth(2, e)), xa_gtyp_push_pairs(nth(1, e), nth(1, a), rem)), subst, (n + 1), seen_2)
        elif (al_equal(head(a), "values") and
            al_equal(head(e), "values") and
            al_equal(xa_list_len(nth(1, a)), xa_list_len(nth(1, e)))):
            return xa_gtyp_bot_sink_loop(xa_gtyp_push_pairs(nth(1, a), nth(1, e), rem), subst, (n + 1), seen_2)
        elif (al_truthy(xa_gtyp_vn_p(a)) and al_truthy(xa_gtyp_vn_p(e))):
            return xa_gtyp_bot_sink_loop(cons(cons(nth(2, a), nth(2, e)), rem), subst, (n + 1), seen_2)
        elif (al_equal(head(a), "h") and
            al_equal(head(e), "h") and
            pairp(xa_nth_safe(2, a)) and
            pairp(xa_nth_safe(2, e)) and
            al_equal(xa_list_len(nth(2, a)), xa_list_len(nth(2, e)))):
            return xa_gtyp_bot_sink_loop(xa_gtyp_push_pairs(nth(2, a), nth(2, e), rem), subst, (n + 1), seen_2)
        else:
            return xa_gtyp_bot_sink_loop(rem, subst, (n + 1), seen_2)

# Tries to unify actual type `t1` against each member of a closed union until one succeeds, returning
# `(ok . subst)`; failed attempts never leak their bindings because `subst` is persistent, and the shared
# step count `n` bounds the search.
def xa_gtyp_unify_or_some(t1, ms, subst, n):
    if (al_truthy(subst) and
        (not (subst.get(" ?vltx") is None)) and
        al_truthy(xa_vlu_or_has_vn_p(ms, subst))):
        return xa_vlu_or_some(t1, ms, subst, n)
    else:
        return xa_gtyp_unify_or_some_plain(t1, ms, subst, n)

# Plain member-by-member union matching when no active length-indexed disjunction is present.
def xa_gtyp_unify_or_some_plain(t1, ms, subst, n):
    if (ms is None):
        return cons(None, subst)
    else:
        _c = xa_gtyp_size_chk_in(n, (4 * xa_gtyp_size_lim()), subst)
        r = xa_gtyp_unify_loop_n([cons(t1, head(ms))], subst, n)
        if (al_truthy(head(r)) and al_truthy(xa_vlu_tx_trial_ok_p(tail(r)))):
            return r
        else:
            return xa_gtyp_unify_or_some_plain(t1, tail(ms), subst, (n + 1))

# Checks that every member of an actual closed union is accepted by some member of the expected union.
def xa_gtyp_unify_or_all(ss, ms, subst, n):
    if (ss is None):
        return cons(True, subst)
    else:
        r = xa_gtyp_unify_or_some(head(ss), ms, subst, n)
        if al_truthy(head(r)):
            return xa_gtyp_unify_or_all(tail(ss), ms, tail(r), (n + 1))
        else:
            return cons(None, subst)

# Upcasts a closed union to one non-union expected type: sound only when every member satisfies it.
def xa_gtyp_unify_or_every(ss, tk, subst, n):
    if (ss is None):
        return cons(True, subst)
    else:
        _c = xa_gtyp_size_chk_in(n, (4 * xa_gtyp_size_lim()), subst)
        r = xa_gtyp_unify_loop_n([cons(head(ss), tk)], subst, n)
        if al_truthy(head(r)):
            return xa_gtyp_unify_or_every(tail(ss), tk, tail(r), (n + 1))
        else:
            return cons(None, subst)

# Tests whether every member of `as` also appears in `bs` (closed unions compare as member sets, so
# source order never matters).
def xa_gtyp_or_subset_p(as_, bs):
    if (as_ is None):
        return True
    elif al_truthy(xa_gtyp_or_member_p(head(as_), bs)):
        return xa_gtyp_or_subset_p(tail(as_), bs)
    else:
        return None

# Set equality of two closed-union member lists.
def xa_gtyp_or_set_eq_p(as_, bs):
    return (xa_gtyp_or_subset_p(as_, bs) if al_equal(xa_list_len(as_), xa_list_len(bs)) else None)

# Tests for an unbound unification variable left by `xa-gtyp-deref`: inference may still bind it to any
# type, a closed union included.
def xa_gtyp_open_uv_p(d):
    return (pairp(d) and al_equal(head(d), "uv"))

# Initial `(subst . next-uid)` state for one generic-checker run in module table `st0` (the uid starts at `w` under a
# sandbox work budget `wlim`, else at 1). `subst` starts out holding `st0` itself under `" ?st0"`, so unifier guards
# (`xa-gtyp-eff-opaque-p`) can resolve nominal struct/ADT field types without extra threading, plus the nominal
# effect-claim tables (`" ?eclaims"`, `" ?enclaims"`) and the type parameters a generic re-check marks
# (`" ?efftp"`, `" ?effntp"`), all read by `xa-gtyp-eff-claim-pol-p`. Unification variable ids are fixnums, so the string keys
# never meet a binding.
def xa_gtyp_init_dyn(st0, wlim, w):
    gid = (1 if (wlim is None) else w)
    if (st0 is None):
        return cons(None, gid)
    else:
        cl = xa_sb_get_val(" ?eclaims", st0)
        ncl = xa_sb_get_val(" ?enclaims", st0)
        tv = xa_sb_get_val(" ?tvar", st0)
        pn = xa_sb_get_val(" ?pidnoms", st0)
        fn = xa_sb_get_val(" ?fnnoms", st0)
        mk = xa_sb_get_val(" ?efftp", st0)
        nmk = xa_sb_get_val(" ?effntp", st0)
        ec = xa_sb_get_val(" ?effcov", st0)
        s0 = xa_avl_put(" ?st0", st0, None)
        s1 = (s0 if (ncl is None) else xa_avl_put(" ?enclaims", ncl, s0))
        s2 = (s1 if (cl is None) else xa_avl_put(" ?eclaims", cl, s1))
        s3 = (s2 if (tv is None) else xa_avl_put(" ?tvar", tv, s2))
        s4 = (s3 if (ec is None) else xa_avl_put(" ?effcov", ec, s3))
        s5 = (s4 if (pn is None) else xa_avl_put(" ?pidnoms", pn, s4))
        s6 = (s5 if (fn is None) else xa_avl_put(" ?fnnoms", fn, s5))
        s7 = (s6 if (nmk is None) else xa_avl_put(" ?effntp", nmk, s6))
        return cons((s7 if (mk is None) else xa_avl_put(" ?efftp", mk, s7)), gid)

# Records the enclosing function name `fn` in `dyn`'s substitution under `" ?fn"` so deep diagnostics name it.
def xa_gtyp_with_fn(fn, dyn):
    if stringp(fn):
        return cons(xa_avl_put(" ?fn", fn, head(dyn)), tail(dyn))
    else:
        return dyn

# True when the substitution `subst` of a generic-checker run (`xa-gtyp-init-dyn`) belongs to a `--strict-types`
# compile (`" ?strict_tc"` in the module table it holds under `" ?st0"`).
def xa_gtyp_subst_strict_p(subst):
    st0 = xa_sb_get_val(" ?st0", subst)
    return (al_bool((not (st0 is None))) and al_bool((not (xa_sb_get_val(" ?strict_tc", st0) is None))))

# True when string atom `s` is a known scalar or bare container name carrying no hidden effect parameter or
# function type (`"fn"` and `"__het__"` are excluded, and unknown atoms fail closed).
def xa_gtyp_eff_opaque_atom_ok_p(s):
    return al_or(
        xa_sym_lit_p(s),
        lambda: al_or(
            xa_str_in(
                s,
                "i64",
                "f64",
                "f32",
                "i32",
                "u8",
                "bool",
                "str",
                "sym",
                "nil",
                "slice",
                "strbuf",
                "ext-bytes",
                "mut-bytes",
                "pid"
            ),
            lambda: al_or(
                xa_str_in(s, "i64-vec", "f64-vec", "f32-vec", "i32-vec", "u8-vec"),
                lambda: xa_str_in(s, "vec", "list", "pvec", "map", "pair", "tuple", "future", "__err__")
            )
        )
    )

# Builtin generic container constructors whose type arguments alone determine effect opacity.
def xa_gtyp_eff_opaque_builtin_g_p(nm):
    return xa_str_in(nm, "vec", "list", "pvec", "map", "pair", "tuple", "pid", "future")

# True when a nominal type's formal parameter list `tps` declares any effect parameter (leading `!`).
def xa_gtyp_tparams_has_eff_p(tps):
    if (tps is None):
        return None
    elif (stringp(head(tps)) and (al_len(head(tps)) > 0) and al_equal(al_at(head(tps), 0), 33)):
        return True
    else:
        return xa_gtyp_tparams_has_eff_p(tail(tps))

# Maps every non-effect formal type parameter in `tps` to the effect-free scalar `"i64"` so expanding a generic
# nominal type's body checks only concrete types introduced by its declaration (its actual type arguments are
# checked directly on the worklist).
def xa_gtyp_eff_opaque_tmap(tps, acc):
    if (tps is None):
        return acc
    else:
        return xa_gtyp_eff_opaque_tmap(tail(tps), xa_avl_put(head(tps), "i64", acc))

# Resolves nominal struct/ADT `nm` through `st0`'s `" ?typmeta:"` table for `xa-gtyp-eff-opaque-p`, skipping
# already-visited names (`seen`) to terminate on recursive declarations, failing closed on missing metadata,
# effect-parameterized headers, or unapplied generics, and returning `(opaque . (rem . seen))`.
def xa_gtyp_eff_opaque_nom_expand(nm, targs, has_args, rem, st0, seen):
    if al_truthy(xa_sb_has_p(nm, seen)):
        return cons(None, cons(rem, seen))
    else:
        tm = (None if (st0 is None) else xa_sb_get_val((" ?typmeta:" + nm), st0))
        if (tm is None):
            return cons(True, None)
        elif ((has_args is None) and (nth(0, tm) > 0)):
            return cons(True, None)
        elif al_truthy(xa_gtyp_tparams_has_eff_p(nth(1, tm))):
            return cons(True, None)
        elif (al_truthy(has_args) and (xa_list_len(targs) < nth(0, tm))):
            return cons(True, None)
        else:
            tmap = (xa_gtyp_eff_opaque_tmap(nth(1, tm), None) if al_truthy(has_args) else None)
            rawts = (xa_data_vars_raw_types(nth(2, tm), None) if al_truthy(nth(3, tm)) else nth(2, tm))
            ftys = xa_gtyp_raw_list(rawts, tmap, st0, None)
            seen1 = xa_sb_put(nm, True, seen)
            return cons(None, cons(xa_rev_prepend(ftys, rem), seen1))

# Explicit-stack structural test whether a type term may carry an effect that runtime guards cannot see: a
# function type (bare `"fn"` or `("fn" ...)`), an effect argument (`(Router !io)` and `(Router !pure)` share one
# runtime layout), a type/unification variable, or a nominal `struct`/`data` type whose declared fields/payloads
# transitively reach one (resolved via `st0` with cycle detection `seen`). Walks type-AST constructors explicitly
# (never raw cons tails) and fails closed on unknown forms or budget exhaustion, so closed-union checking stays
# member-order-independent and blocks monomorphic struct/ADT wrappers holding effect-parameterized values.
def xa_gtyp_eff_opaque_p(stk, subst, st0, seen, n):
    if (stk is None):
        return None
    else:
        t0 = xa_gtyp_deref(head(stk), subst)
        rem = tail(stk)
        if (n > (4 * xa_gtyp_size_lim())):
            return True
        elif (t0 is None):
            return xa_gtyp_eff_opaque_p(rem, subst, st0, seen, (n + 1))
        elif stringp(t0):
            if al_truthy(xa_gtyp_eff_opaque_atom_ok_p(t0)):
                return xa_gtyp_eff_opaque_p(rem, subst, st0, seen, (n + 1))
            elif al_truthy(xa_typ_is_struct_p(t0)):
                er = xa_gtyp_eff_opaque_nom_expand(al_sub(t0, 7, al_len(t0)), None, None, rem, st0, seen)
                if al_truthy(head(er)):
                    return True
                else:
                    return xa_gtyp_eff_opaque_p(head(tail(er)), subst, st0, tail(tail(er)), (n + 1))
            else:
                return True
        elif (pairp(t0) is None):
            return True
        elif al_truthy(xa_str_in(head(t0), "eff", "tp", "uv", "fn", "poly")):
            return True
        elif (al_equal(head(t0), "g") or al_equal(head(t0), "m")):
            nm = nth(1, t0)
            targs = nth(2, t0)
            lits = xa_nth_safe(3, t0)
            s1 = xa_rev_prepend(targs, (xa_rev_prepend(lits, rem) if pairp(lits) else rem))
            if al_truthy(xa_gtyp_eff_opaque_builtin_g_p(nm)):
                return xa_gtyp_eff_opaque_p(s1, subst, st0, seen, (n + 1))
            else:
                er = xa_gtyp_eff_opaque_nom_expand(nm, targs, True, s1, st0, seen)
                if al_truthy(head(er)):
                    return True
                else:
                    return xa_gtyp_eff_opaque_p(head(tail(er)), subst, st0, tail(tail(er)), (n + 1))
        elif al_equal(head(t0), "h"):
            lits = xa_nth_safe(2, t0)
            if pairp(lits):
                return xa_gtyp_eff_opaque_p(xa_rev_prepend(lits, rem), subst, st0, seen, (n + 1))
            else:
                return True
        elif (al_equal(head(t0), "or") or al_equal(head(t0), "values")):
            return xa_gtyp_eff_opaque_p(xa_rev_prepend(nth(1, t0), rem), subst, st0, seen, (n + 1))
        elif al_equal(head(t0), "?"):
            return xa_gtyp_eff_opaque_p(cons(nth(1, t0), rem), subst, st0, seen, (n + 1))
        elif al_equal(head(t0), "u"):
            return xa_gtyp_eff_opaque_p(cons(nth(1, t0), cons(nth(2, t0), rem)), subst, st0, seen, (n + 1))
        elif al_equal(head(t0), "vn"):
            return xa_gtyp_eff_opaque_p(cons(nth(2, t0), rem), subst, st0, seen, (n + 1))
        else:
            return True

# Gradual `any` (the unifier's `nil`) or an earlier `__err__` against a closed union in a container argument: `any`
# is consistent with every type, a union included, exactly as `(pair sym i64)` meets `(pair sym any)`, unless the
# union holds an effect-opaque member (`xa-gtyp-eff-opaque-p`), which keeps the closed-union guard.
def xa_gtyp_gradual_union_ok_p(da, db, subst):
    st0 = xa_sb_get_val(" ?st0", subst)
    if (((da is None) or al_equal(da, "__err__")) and al_truthy(xa_gtyp_or_p(db))):
        return al_bool((xa_gtyp_eff_opaque_p([db], subst, st0, None, 0) is None))
    elif (((db is None) or al_equal(db, "__err__")) and al_truthy(xa_gtyp_or_p(da))):
        return al_bool((xa_gtyp_eff_opaque_p([da], subst, st0, None, 0) is None))
    else:
        return None

# Invariance guard for a container's type argument: a closed union may only meet an identical union
# there, because `(map (or i64 str) V)` and `(map i64 V)` must stay distinct types. An open type variable
# is the exception: `(get m 1)` instantiates `(map K V)`, and binding `K` to the union itself keeps both
# sides identical, so union-keyed containers reach every generic builtin and user generic. Gradual `any`
# meets an effect-free union in either direction (`xa-gtyp-gradual-union-ok-p`).
def xa_gtyp_inv_arg_ok_p(a, b, subst):
    da = xa_gtyp_deref(a, subst)
    db = xa_gtyp_deref(b, subst)
    if (al_truthy(xa_gtyp_open_uv_p(da)) or al_truthy(xa_gtyp_open_uv_p(db))):
        return True
    elif al_truthy(xa_gtyp_gradual_union_ok_p(da, db, subst)):
        return True
    elif al_truthy(xa_sym_union_widen_ok_p(da, db)):
        return True
    elif (al_truthy(xa_gtyp_or_p(da)) and al_truthy(xa_gtyp_or_p(db))):
        return xa_gtyp_or_set_eq_p(nth(1, da), nth(1, db))
    elif al_truthy(xa_gtyp_or_p(da)):
        return None
    elif al_truthy(xa_gtyp_or_p(db)):
        return None
    else:
        return True

# Element-position guard for the covariant containers `(list T)`, `(vec T)`, `(pvec T)` and `(map K V)` values:
# a narrower actual element may flow into a wider closed union or a nullable `(? T)` whose inner type accepts it,
# an open type variable binds to an actual union element, and an effect-free union element also flows into gradual
# `any` (`xa-gtyp-gradual-union-ok-p`), while narrowing into a smaller union or concrete non-union element stays rejected.
def xa_gtyp_cov_arg_ok_p(a, b, subst):
    da = xa_gtyp_deref(a, subst)
    db = xa_gtyp_deref(b, subst)
    if al_truthy(xa_gtyp_gradual_union_ok_p(da, db, subst)):
        return True
    elif (pairp(db) and al_equal(head(db), "?")):
        return xa_gtyp_cov_arg_ok_p(da, nth(1, db), subst)
    elif al_truthy(xa_sym_union_widen_ok_p(da, db)):
        return True
    elif (al_truthy(xa_gtyp_or_p(da)) and al_truthy(xa_gtyp_or_p(db))):
        return xa_gtyp_or_subset_p(nth(1, da), nth(1, db))
    elif (al_truthy(xa_gtyp_or_p(da)) and (xa_gtyp_open_uv_p(db) is None)):
        return None
    else:
        return True

# Order-insensitive equality of two optional effect terms (`nil` or `("eff" mask evars)`), used by invariant
# container comparison (`(pid ...)`) so `(!e1 !e2)` and `(!e2 !e1)` denote the same effect set.
def xa_gtyp_eff_eq_p(e1, e2):
    if ((e1 is None) and (e2 is None)):
        return True
    elif ((e1 is None) or (e2 is None)):
        return None
    else:
        return (xa_gtyp_eff_sub_p(e2, e1) if al_truthy(xa_gtyp_eff_sub_p(e1, e2)) else None)

# Explicit-stack structural equality for invariant container arguments: `(pid M)` admits exactly one `M`,
# so every compound (`(? T)`, `(fn ...)` with its effects, `(tuple ...)`, `(vec ...)`, `(pair ...)`,
# `(list ...)`, `(map ...)`, `(or ...)`, `(pid ...)`, `(future ...)`, structs and ADTs) is compared
# recursively instead of unifying with a wider or nullable partner. Gradual `any`, `__err__` and unbound
# `("uv" ...)` slots stay open so inference can still bind them; during `--strict-types` pid re-checking
# (`" ?spid_rechk"`), an actual bare `pid` outside any nested `(pid M)` protocol also meets a rebound `(pid M)`.
def xa_gtyp_inv_eq_loop(stk, subst):
    if (stk is None):
        return True
    else:
        pr = head(stk)
        rem = tail(stk)
        if al_eq(head(pr), sym("xa-spid-restore")):
            return xa_gtyp_inv_eq_loop(rem, xa_avl_put(" ?spid_rechk", tail(pr), subst))
        else:
            a = xa_gtyp_deref(head(pr), subst)
            b = xa_gtyp_deref(tail(pr), subst)
            if ((a is None) or (b is None)):
                return xa_gtyp_inv_eq_loop(rem, subst)
            elif (al_equal(a, "__err__") or al_equal(b, "__err__")):
                return xa_gtyp_inv_eq_loop(rem, subst)
            elif ((pairp(a) and al_equal(head(a), "uv")) or (pairp(b) and al_equal(head(b), "uv"))):
                return xa_gtyp_inv_eq_loop(rem, subst)
            elif ((not (subst.get(" ?spid_rechk") is None)) and
                al_equal(a, "pid") and
                pairp(b) and
                al_equal(head(b), "g") and
                al_equal(nth(1, b), "pid")):
                return xa_gtyp_inv_eq_loop(rem, subst)
            elif (stringp(a) and stringp(b)):
                if al_equal(a, b):
                    return xa_gtyp_inv_eq_loop(rem, subst)
                else:
                    return None
            elif ((pairp(a) is None) or (pairp(b) is None)):
                if al_equal(a, b):
                    return xa_gtyp_inv_eq_loop(rem, subst)
                else:
                    return None
            elif (al_truthy(xa_gtrec_term_p(a)) and al_truthy(xa_gtrec_term_p(b))):
                r = xa_gtrec_inv_eq_push(a, b, subst, rem)
                if al_eq(r, sym("fail")):
                    return None
                else:
                    return xa_gtyp_inv_eq_loop(r, subst)
            elif (al_equal(head(a), head(b)) is None):
                return None
            elif al_truthy(xa_gtyp_or_p(a)):
                if (al_truthy(xa_gtyp_or_p(b)) and al_truthy(xa_gtyp_or_set_eq_p(nth(1, a), nth(1, b)))):
                    return xa_gtyp_inv_eq_loop(rem, subst)
                else:
                    return None
            elif al_equal(head(a), "?"):
                return xa_gtyp_inv_eq_loop(cons(cons(nth(1, a), nth(1, b)), rem), subst)
            elif al_equal(head(a), "u"):
                return xa_gtyp_inv_eq_loop(cons(cons(nth(1, a), nth(1, b)), cons(cons(nth(2, a), nth(2, b)), rem)), subst)
            elif al_equal(head(a), "tp"):
                if al_equal(nth(1, a), nth(1, b)):
                    return xa_gtyp_inv_eq_loop(rem, subst)
                else:
                    return None
            elif al_equal(head(a), "eff"):
                if al_truthy(xa_gtyp_eff_eq_p(a, b)):
                    return xa_gtyp_inv_eq_loop(rem, subst)
                else:
                    return None
            elif al_equal(head(a), "fn"):
                if (al_equal(xa_list_len(nth(1, a)), xa_list_len(nth(1, b))) and
                    al_truthy(xa_gtyp_eff_eq_p(xa_gtyp_fn_eff(a), xa_gtyp_fn_eff(b)))):
                    return xa_gtyp_inv_eq_loop(xa_gtyp_push_pairs(nth(1, a), nth(1, b), cons(cons(nth(2, a), nth(2, b)), rem)), subst)
                else:
                    return None
            elif al_equal(head(a), "values"):
                if al_equal(xa_list_len(nth(1, a)), xa_list_len(nth(1, b))):
                    return xa_gtyp_inv_eq_loop(xa_gtyp_push_pairs(nth(1, a), nth(1, b), rem), subst)
                else:
                    return None
            elif al_equal(head(a), "vn"):
                if (al_equal(nth(1, a), nth(1, b)) and
                    al_equal(xa_vecn_deref_len(nth(3, a), subst), xa_vecn_deref_len(nth(3, b), subst))):
                    return xa_gtyp_inv_eq_loop(cons(cons(nth(2, a), nth(2, b)), rem), subst)
                else:
                    return None
            elif (al_equal(head(a), "g") or al_equal(head(a), "m")):
                if (al_equal(nth(1, a), nth(1, b)) and al_equal(xa_list_len(nth(2, a)), xa_list_len(nth(2, b)))):
                    if (al_equal(nth(1, a), "pid") and (not (subst.get(" ?spid_rechk") is None))):
                        return xa_gtyp_inv_eq_loop(xa_gtyp_push_pairs(nth(2, a), nth(2, b), cons(cons(sym("xa-spid-restore"), True), rem)), xa_avl_put(" ?spid_rechk", None, subst))
                    else:
                        return xa_gtyp_inv_eq_loop(xa_gtyp_push_pairs(nth(2, a), nth(2, b), rem), subst)
                else:
                    return None
            elif (al_equal(head(a), "h") and
                al_equal(nth(1, a), nth(1, b)) and
                pairp(xa_nth_safe(2, a)) and
                pairp(xa_nth_safe(2, b)) and
                al_equal(xa_list_len(nth(2, a)), xa_list_len(nth(2, b)))):
                return xa_gtyp_inv_eq_loop(xa_gtyp_push_pairs(nth(2, a), nth(2, b), rem), subst)
            elif al_equal(a, b):
                return xa_gtyp_inv_eq_loop(rem, subst)
            else:
                return None

# True when `tps` declares at least one effect parameter (a `"!e"` entry).
def xa_gtyp_has_effparam_p(tps):
    if (pairp(tps) is None):
        return None
    elif (stringp(head(tps)) and (al_len(head(tps)) > 1) and al_num_eq(al_at(head(tps), 0), 33)):
        return True
    else:
        return xa_gtyp_has_effparam_p(tail(tps))

# `(name tps raw-field-types)` for every user nominal in `st0` declaring an effect parameter, an ADT's
# variant field types flattened, forming the input of the variance fixpoint.
def xa_gtyp_effvar_decls(keys, st0, acc):
    if (keys is None):
        return acc
    else:
        k = head(keys)
        if (stringp(k) and (al_len(k) > 10) and al_truthy(string_eq_at(k, 0, " ?typmeta:"))):
            tm = st0.get(k)
            return xa_gtyp_effvar_decls(tail(keys), st0, (
                cons(
                    [
                        al_sub(k, 10, al_len(k)),
                        nth(1, tm),
                        (xa_data_vars_raw_types(nth(2, tm), None) if al_truthy(xa_nth_safe(3, tm)) else nth(2, tm))
                    ],
                    acc
                )
                if al_truthy(xa_gtyp_has_effparam_p(nth(1, tm)))
                else acc
            ))
        else:
            return xa_gtyp_effvar_decls(tail(keys), st0, acc)

# Flips the polarity of a stored function's parameter position; an invariant position stays invariant.
def xa_gtyp_ev_flip(pol):
    if al_eq(pol, sym("pos")):
        return sym("neg")
    elif al_eq(pol, sym("neg")):
        return sym("pos")
    else:
        return sym("inv")

# Pushes every member of `xs` onto the variance walk stack at polarity `pol`.
def xa_gtyp_ev_push(xs, pol, rem):
    if (pairp(xs) is None):
        return rem
    else:
        return xa_gtyp_ev_push(tail(xs), pol, cons(cons(head(xs), pol), rem))

# Pushes a nominal application's type arguments at the polarity its own variance entry allows: a covariant
# effect slot keeps `pol`, every other slot is invariant.
def xa_gtyp_ev_push_nom(args, flags, pol, rem):
    if (pairp(args) is None):
        return rem
    else:
        return xa_gtyp_ev_push_nom(tail(args), (tail(flags) if pairp(flags) else None), pol, cons(cons(head(args), (pol if (pairp(flags) and al_truthy(head(flags))) else sym("inv"))), rem))

# Explicit-stack walk of one declaration's raw field types collecting, into AVL set `bad`, every effect
# parameter occurring at a non-covariant position.
def xa_gtyp_ev_scan(stk, tbl, bad, n):
    if (stk is None):
        return bad
    else:
        _c = xa_gtyp_size_chk(n, (4 * xa_gtyp_size_lim()))
        it = head(stk)
        x = head(it)
        pol = tail(it)
        rem = tail(stk)
        n1 = (n + 1)
        if symbolp(x):
            sy = ("" if (x is None) else string_downcase(str(x)))
            return xa_gtyp_ev_scan(rem, tbl, (
                xa_sb_put(sy, True, bad)
                if ((al_len(sy) > 1) and al_num_eq(al_at(sy, 0), 33) and (al_eq(pol, sym("pos")) is None))
                else bad
            ), n1)
        elif ((pairp(x) is None) or (xa_proper_list_p(x) is None)):
            return xa_gtyp_ev_scan(rem, tbl, bad, n1)
        elif al_truthy(xa_eff_list_targ_p(x)):
            return xa_gtyp_ev_scan(xa_gtyp_ev_push(x, pol, rem), tbl, bad, n1)
        elif (symbolp(head(x)) is None):
            return xa_gtyp_ev_scan(xa_gtyp_ev_push(x, sym("inv"), rem), tbl, bad, n1)
        else:
            hs = string_downcase(str(head(x)))
            hit = xa_avl_get(string_downcase(str(head(x))), tbl)
            if al_equal(hs, "fn"):
                ps = xa_nth_safe(1, x)
                return xa_gtyp_ev_scan(xa_gtyp_ev_push(tail(tail(x)), pol, (xa_gtyp_ev_push(ps, xa_gtyp_ev_flip(pol), rem) if al_truthy(xa_proper_list_p(ps)) else rem)), tbl, bad, n1)
            elif al_truthy(xa_str_in(hs, "list", "vec", "pvec", "pair", "tuple", "?", "or", "values", "future")):
                return xa_gtyp_ev_scan(xa_gtyp_ev_push(tail(x), pol, rem), tbl, bad, n1)
            elif al_equal(hs, "map"):
                return xa_gtyp_ev_scan(xa_gtyp_ev_push(tail(tail(x)), pol, xa_gtyp_ev_push([xa_nth_safe(1, x)], sym("inv"), rem)), tbl, bad, n1)
            elif (not (hit is None)):
                return xa_gtyp_ev_scan(xa_gtyp_ev_push_nom(tail(x), tail(hit), pol, rem), tbl, bad, n1)
            else:
                return xa_gtyp_ev_scan(xa_gtyp_ev_push(tail(x), sym("inv"), rem), tbl, bad, n1)

# Variance flags for one declaration: an effect parameter is covariant (`t`) unless `bad` holds its name,
# and every value type parameter stays invariant (`nil`).
def xa_gtyp_ev_flags(tps, bad, acc):
    if (pairp(tps) is None):
        return reverse(acc)
    else:
        return xa_gtyp_ev_flags(tail(tps), bad, cons(
            (
                stringp(head(tps)) and
                (
                    al_bool((al_len(head(tps)) > 1)) and
                    (
                        al_bool(al_num_eq(al_at(head(tps), 0), 33)) and
                        al_bool((xa_sb_has_p(string_downcase(head(tps)), bad) is None))
                    )
                )
            ),
            acc
        ))

# One fixpoint pass rescanning every declaration under the current table; returns `(changed . tbl)`.
def xa_gtyp_ev_pass(decls, tbl, changed):
    if (decls is None):
        return cons(changed, tbl)
    else:
        d = head(decls)
        nm = nth(0, d)
        nf = xa_gtyp_ev_flags(nth(1, d), xa_gtyp_ev_scan(xa_gtyp_ev_push(nth(2, d), sym("pos"), None), tbl, None, 0), None)
        old = xa_avl_get(nm, tbl)
        if al_equal(tail(old), nf):
            return xa_gtyp_ev_pass(tail(decls), tbl, changed)
        else:
            return xa_gtyp_ev_pass(tail(decls), xa_avl_put(nm, nf, tbl), True)

# Greatest fixpoint of the variance table: each changing pass demotes at least one covariant effect parameter, so `rounds`
# (one per declared effect parameter, plus the confirming pass) suffices; an exhausted budget fails closed with an empty, all-invariant table.
def xa_gtyp_ev_fix(decls, tbl, rounds):
    if (rounds <= 0):
        return None
    else:
        r = xa_gtyp_ev_pass(decls, tbl, None)
        if al_truthy(head(r)):
            return xa_gtyp_ev_fix(decls, tail(r), al_wrap((rounds - 1)))
        else:
            return tail(r)

# Seeds every declaration's effect parameters as covariant before the fixpoint demotes them.
def xa_gtyp_ev_seed(decls, tbl):
    if (decls is None):
        return tbl
    else:
        return xa_gtyp_ev_seed(tail(decls), xa_avl_put(nth(0, head(decls)), xa_gtyp_ev_flags(nth(1, head(decls)), None, None), tbl))

# Effect-parameter variance table for every user nominal in `st0`, keyed by the lowercase declaration name
# and holding one flag per declared type parameter (`t` marks a covariant effect parameter).
def xa_gtyp_effvar_tbl(keys, st0):
    if (st0 is None):
        return None
    else:
        decls = xa_gtyp_effvar_decls(keys, st0, None)
        if (decls is None):
            return None
        else:
            return xa_gtyp_ev_fix(decls, xa_gtyp_ev_seed(decls, None), (xa_gtyp_ev_nparams(decls, 0) + 1))

# True when type-argument position `idx` of user nominal `nm` is an effect parameter proven covariant, so a
# narrower effect set may flow into it and two branches may union there.
def xa_gtyp_eff_cov_at_p(nm, idx, subst):
    tbl = xa_sb_get_val(" ?effcov", subst)
    if (tbl is None):
        return None
    else:
        hit = xa_avl_get(nm, tbl)
        return (al_bool((not (hit is None))) and al_bool((not (xa_nth_safe(idx, tail(hit)) is None))))

# Replaces each covariant effect argument of nominal `name` with the union of both branches' effects, so the
# element-wise branch join widens `(Route !pure)` and `(Route !io)` to `(Route !io)`; every other position
# keeps the value from `xs`.
def xa_gtyp_join_ev_args(name, xs, ys, idx, subst, acc):
    if ((xs is None) or (ys is None)):
        return reverse(acc)
    else:
        da = xa_gtyp_deref(head(xs), subst)
        db = xa_gtyp_deref(head(ys), subst)
        return xa_gtyp_join_ev_args(name, tail(xs), tail(ys), (idx + 1), subst, cons(
            (
                xa_gtyp_join_eff(da, db)
                if (al_truthy(xa_gtyp_eff_cov_at_p(name, idx, subst)) and
                    pairp(da) and
                    al_equal(head(da), "eff") and
                    pairp(db) and
                    al_equal(head(db), "eff"))
                else head(xs)
            ),
            acc
        ))

# Variance of a container's type arguments: `strict` structural equality for `(pid M)` message protocols,
# `cov` for immutable `list`/`vec`/`pvec` elements, and the closed-union guard for every other container.
def xa_gtyp_inv_mode(name):
    if al_truthy(xa_gtrec_name_p(name)):
        return sym("cov")
    elif al_equal(name, "pid"):
        return sym("strict")
    elif (al_equal(name, "list") or al_equal(name, "vec") or al_equal(name, "pvec")):
        return sym("cov")
    else:
        return sym("inv")

# Variance mode of one type-argument position: `pid` `'strict`, immutable `list`/`vec`/`pvec` and a `map` value
# `'cov`, every other builtin `'inv` (read like `'strict` by `xa-gtyp-claim-any-args-bad-p`), a user generic its
# `" ?tvar"` variance.
def xa_gtyp_inv_mode_at(name, mode, idx, subst):
    if al_truthy(xa_gtrec_name_p(name)):
        return sym("cov")
    elif al_equal(name, "pid"):
        return sym("strict")
    elif al_truthy(xa_str_in(name, "list", "vec", "pvec")):
        return sym("cov")
    elif al_equal(name, "map"):
        if al_equal(idx, 1):
            return sym("cov")
        else:
            return sym("inv")
    elif al_truthy(xa_str_in(name, "pair", "tuple", "future")):
        return sym("inv")
    else:
        tvtbl = (None if (subst is None) else xa_sb_get_val(" ?tvar", subst))
        if (tvtbl is None):
            return mode
        else:
            vs = xa_sb_get_val(name, tvtbl)
            if (vs is None):
                return mode
            else:
                v = xa_nth_safe(idx, vs)
                if al_eq(v, sym("inv")):
                    return sym("strict")
                elif al_eq(v, sym("contra")):
                    return sym("contra")
                elif al_eq(v, sym("cov")):
                    return sym("cov")
                elif al_eq(v, sym("none")):
                    return sym("inv")
                else:
                    return sym("strict")

# Applies the variance `mode` to one container or nominal type-argument position.
def xa_gtyp_inv_arg_mode_ok_p(mode, a, b, subst):
    if al_eq(mode, sym("strict")):
        return xa_gtyp_inv_eq_loop([cons(a, b)], subst)
    elif al_eq(mode, sym("contra")):
        return xa_gtyp_cov_arg_ok_p(b, a, subst)
    elif al_eq(mode, sym("cov")):
        return xa_gtyp_cov_arg_ok_p(a, b, subst)
    else:
        return xa_gtyp_inv_arg_ok_p(a, b, subst)

# Applies the container or nominal's per-position variance across two parallel type-argument lists.
def xa_gtyp_inv_args_ok_p(name, mode, as_, bs, subst, idx):
    if ((as_ is None) or (bs is None)):
        return True
    elif al_truthy(xa_gtyp_inv_arg_mode_ok_p(xa_gtyp_inv_mode_at(name, mode, idx, subst), head(as_), head(bs), (
        xa_avl_put(" ?spid_rechk", None, subst)
        if (al_equal(name, "pid") and (not (subst.get(" ?spid_rechk") is None)))
        else subst
    ))):
        return xa_gtyp_inv_args_ok_p(name, mode, tail(as_), tail(bs), subst, (idx + 1))
    else:
        return None

# Tail-recursively pushes unification pairs for two matching `("g"/"m" name args)` applications honoring
# per-position variance: `'cov`/`'inv` push `(a . b)`, `'contra` pushes `(b . a)`, and `'strict` pushes
# both `(a . b)` and `(b . a)` so invariant positions also reject effect-claiming casts to `any`. Nominal
# `("eff" ...)` arguments keep `(a . b)` because `xa-gtyp-unify-loop-n` already enforces exact effect equality
# while allowing generated struct constructors (`(Sink any)` -> `(Sink !e)`) to typecheck.
def xa_gtyp_push_g_args(name, mode, as_, bs, subst, idx, rem):
    if ((as_ is None) or (bs is None)):
        return rem
    else:
        m = xa_gtyp_inv_mode_at(name, mode, idx, subst)
        a = head(as_)
        b = head(bs)
        ad = xa_gtyp_deref(a, subst)
        bd = xa_gtyp_deref(b, subst)
        effp = ((pairp(ad) and al_equal(head(ad), "eff")) or (pairp(bd) and al_equal(head(bd), "eff")))
        rem1 = ((
            cons(cons(sym("xa-gtyp-eff-cov"), cons(a, b)), rem)
            if al_truthy(xa_gtyp_eff_cov_at_p(name, idx, subst))
            else cons(cons(a, b), rem)
        ) if al_truthy(effp) else (cons(cons(a, b), cons(cons(b, a), rem)) if al_eq(m, sym("strict")) else (cons(cons(b, a), rem) if al_eq(m, sym("contra")) else cons(cons(a, b), rem))))
        return xa_gtyp_push_g_args(name, mode, tail(as_), tail(bs), subst, (idx + 1), rem1)

# True when any position of `name` requires a post-unification variance re-check (`'strict` always, because
# `xa-gtyp-inv-eq-loop` skips nested open variables; `'inv`/`'contra` when either top-level argument is open).
def xa_gtyp_needs_recheck_p(name, mode, as_, bs, subst, idx):
    if ((as_ is None) or (bs is None)):
        return None
    else:
        m = xa_gtyp_inv_mode_at(name, mode, idx, subst)
        if al_eq(m, sym("strict")):
            return True
        elif ((al_eq(m, sym("inv")) or al_eq(m, sym("contra"))) and
            (al_truthy(xa_gtyp_open_uv_p(xa_gtyp_deref(head(as_), subst))) or
                al_truthy(xa_gtyp_open_uv_p(xa_gtyp_deref(head(bs), subst))))):
            return True
        else:
            return xa_gtyp_needs_recheck_p(name, mode, tail(as_), tail(bs), subst, (idx + 1))

# Queues a re-check of an invariant or contravariant container/nominal's arguments under the live substitution,
# below the argument pairs so it runs after them.
def xa_gtyp_inv_recheck_push(name, mode, as_, bs, subst, rem):
    if al_truthy(xa_gtyp_needs_recheck_p(name, mode, as_, bs, subst, 0)):
        return cons(cons(sym("xa-gtyp-inv-recheck"), [name, mode, as_, bs]), rem)
    else:
        return rem

# Tests whether any type in `ts` dereferences to an unbound unification variable.
def xa_gtyp_any_open_uv_p(ts, subst):
    if (ts is None):
        return None
    elif al_truthy(xa_gtyp_open_uv_p(xa_gtyp_deref(head(ts), subst))):
        return True
    else:
        return xa_gtyp_any_open_uv_p(tail(ts), subst)

# True when any invariant (`'strict`) or contravariant (`'contra`) argument position of two same-head generic
# applications disagrees structurally (or pairs gradual `any` with an effect-claiming type), excluding nominal
# `("eff" ...)` arguments so `xa-gtyp-join-eval` keeps raising the direct invariant-effect error on them.
def xa_gtyp_args_split_p(name, mode, as_, bs, subst, idx):
    if ((as_ is None) or (bs is None)):
        return None
    else:
        m = xa_gtyp_inv_mode_at(name, mode, idx, subst)
        a = xa_gtyp_deref(head(as_), subst)
        b = xa_gtyp_deref(head(bs), subst)
        effp = (pairp(a) and (al_equal(head(a), "eff") and (pairp(b) and al_equal(head(b), "eff"))))
        if ((al_eq(m, sym("strict")) or al_eq(m, sym("contra"))) and
            (effp is None) and
            ((xa_gtyp_inv_eq_loop([cons(a, b)], subst) is None) or
                al_truthy(xa_gtyp_any_claim_pair_bad_p([cons(a, b)], subst, 0)))):
            return True
        else:
            return xa_gtyp_args_split_p(name, mode, tail(as_), tail(bs), subst, (idx + 1))

# True when a join meets two same-head `(pid M)` or invariant/contravariant user generic values whose
# invariant/contravariant arguments differ. An element-wise join would widen a protocol or sink input, so
# branch and container joins keep both as the closed union `(or d1 d2)` instead.
def xa_gtyp_pid_split_p(d1, d2, subst):
    return (
        (
            (
                (
                    (
                        (
                            xa_gtyp_args_split_p(nth(1, d1), xa_gtyp_inv_mode(nth(1, d1)), nth(2, d1), nth(2, d2), subst, 0)
                            if al_equal(xa_list_len(nth(2, d1)), xa_list_len(nth(2, d2)))
                            else None
                        )
                        if al_equal(nth(1, d1), nth(1, d2))
                        else None
                    )
                    if al_equal(head(d2), "g")
                    else None
                )
                if al_equal(head(d1), "g")
                else None
            )
            if pairp(d2)
            else None
        )
        if pairp(d1)
        else None
    )

# Unifies two generic type terms (`t1` actual against `t2` expected) against `(subst . next-uid)` and returns `(ok . updated-dyn)`;
# an unknown actual fails only against a positively claiming expected type, an unknown expected type only against a negatively claiming actual, and an unknown actual binds the open expected variables to `any`.
def xa_gtyp_unify_one(t1, t2, dyn):
    p1 = al_or(xa_gtyp_ja_p(t1), lambda: xa_gtyp_ea_p(t1))
    a1 = (True if (t1 is None) else p1)
    a2 = (True if (t2 is None) else al_or(xa_gtyp_ja_p(t2), lambda: xa_gtyp_ea_p(t2)))
    d2 = (xa_gtyp_deref_raw(t2, head(dyn)) if al_truthy(p1) else None)
    if (al_truthy(p1) and al_truthy(xa_gtyp_open_uv_p(d2))):
        return cons(True, cons(xa_avl_put(xa_gtyp_uv_key(nth(1, d2)), t1, head(dyn)), tail(dyn)))
    elif (al_truthy(a1) and
        al_truthy(xa_gtyp_eff_cast_bad_p(t2, xa_gtyp_absorb_unk_deep(t2, head(dyn))))):
        return cons(None, dyn)
    elif al_truthy(a1):
        return cons(True, cons(xa_gtyp_absorb_unk_deep(t2, head(dyn)), tail(dyn)))
    elif al_truthy(xa_gtrec_map_boundary_p(t1, t2, head(dyn))):
        return cons(True, cons(xa_gtyp_absorb_unk_deep(t2, head(dyn)), tail(dyn)))
    elif (al_truthy(a2) and al_truthy(xa_gtyp_eff_claim_neg_p(t1, head(dyn)))):
        return cons(None, dyn)
    elif (al_truthy(a2) or
        al_equal(t1, "__err__") or
        al_equal(t2, "__err__") or
        (stringp(t1) and al_equal(t1, t2))):
        return cons(True, dyn)
    else:
        res = xa_gtyp_unify_loop([cons(t1, t2)], head(dyn))
        return cons(head(res), cons(tail(res), tail(dyn)))

# Directionally checks that actual type `ta` satisfies expected type `tk`: scalar/safe-struct refined rigid parameters
# upcast to `rk`, polymorphic container refinements (`pair`/`vec`/`map`/`pvec`/`future`) unify through an opaque
# rigid-element structural view (preventing `any` erasure and concrete element forging), and `"fn"` matches only bare
# `"fn"`, never unifying in reverse or letting a concrete value forge `a`. A container or callable refinement whose
# instance owes a negative effect obligation (a generic re-check marks it) meets neither: a bare `fn`, a bare container
# or one of `any` elements would drop the obligation.
def xa_gtyp_compat_one(ta, tk, dyn):
    subst = head(dyn)
    da = xa_gtyp_deref(ta, subst)
    dk = xa_gtyp_deref(tk, subst)
    dk0 = (xa_gtyp_deref(nth(1, dk), subst) if (pairp(dk) and al_equal(head(dk), "?")) else dk)
    rk = xa_gtyp_tp_ref_kind(da)
    if ((not (rk is None)) and
        (not (dk0 is None)) and
        (not (pairp(dk) and al_equal(head(dk), "uv"))) and
        (not (pairp(dk0) and al_equal(head(dk0), "tp"))) and
        (xa_gtyp_eff_cast_bad_p(dk, subst) is None) and
        (xa_gtyp_type_has_typed_pid_p(dk, subst) is None)):
        ur = xa_gtyp_unify_one(ta, tk, dyn)
        if al_truthy(head(ur)):
            return ur
        elif al_truthy(xa_gtyp_tp_scalar_ref_p(rk)):
            return xa_gtyp_unify_one(rk, dk, dyn)
        elif al_truthy(xa_gtyp_eff_claim_neg_p(da, subst)):
            return cons(None, dyn)
        elif al_equal(rk, "fn"):
            if al_equal(dk0, "fn"):
                return cons(True, dyn)
            else:
                return cons(None, dyn)
        elif al_truthy(xa_gtyp_tp_poly_ref_p(rk)):
            vw = xa_gtyp_tp_poly_view(da, dk0, xa_gtyp_subst_strict_p(subst))
            if (vw is None):
                return cons(None, dyn)
            else:
                return xa_gtyp_unify_one(vw, dk, dyn)
        else:
            return cons(None, dyn)
    else:
        return xa_gtyp_unify_one(ta, tk, dyn)

# Explicit-stack test whether the bottom type `"__err__"` occurs anywhere in the type term `t0` as written (bound
# unification variables are not followed), visiting at most 4x `xa-gtyp-size-lim` cons cells (past that, `t`).
def xa_gtyp_lit_bot_p(t0):
    return xa_gtyp_lit_bot_loop([t0], 0)

# Worker of `xa-gtyp-lit-bot-p` walking every cons cell of the pending terms `stk`.
def xa_gtyp_lit_bot_loop(stk, n):
    if (stk is None):
        return None
    elif (n > (4 * xa_gtyp_size_lim())):
        return True
    elif pairp(head(stk)):
        return xa_gtyp_lit_bot_loop(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), (n + 1))
    elif al_equal(head(stk), "__err__"):
        return True
    else:
        return xa_gtyp_lit_bot_loop(tail(stk), (n + 1))

# Explicit-stack test whether the bottom type `"__err__"` occurs anywhere in the type term `t0`, also inside the
# bindings `subst` gives its unification variables (bounded like `xa-gtyp-lit-bot-p`).
def xa_gtyp_has_bot_p(t0, subst):
    return xa_gtyp_has_bot_loop([t0], subst, 0, None)

# Worker of `xa-gtyp-has-bot-p`; a bound `("uv" id)` cell also queues the binding it dereferences to, once per variable
# (`seen`), so a binding shared through an exponential DAG of variables is walked a single time.
def xa_gtyp_has_bot_loop(stk, subst, n, seen):
    if (stk is None):
        return None
    elif (n > (4 * xa_gtyp_size_lim())):
        return True
    elif pairp(head(stk)):
        x = head(stk)
        s1 = cons(head(x), cons(tail(x), tail(stk)))
        uvp = (al_equal(head(x), "uv") and pairp(tail(x)))
        key = (xa_gtyp_uv_key(nth(1, x)) if al_truthy(uvp) else None)
        if (al_truthy(uvp) and (not (xa_sb_has_p(key, seen) is None))):
            return xa_gtyp_has_bot_loop(tail(stk), subst, (n + 1), seen)
        elif al_truthy(uvp):
            d = xa_gtyp_deref(x, subst)
            return xa_gtyp_has_bot_loop((tail(stk) if (pairp(d) and al_equal(head(d), "uv")) else cons(d, tail(stk))), subst, (n + 1), xa_avl_put(key, True, seen))
        else:
            return xa_gtyp_has_bot_loop(s1, subst, (n + 1), seen)
    elif al_equal(head(stk), "__err__"):
        return True
    else:
        return xa_gtyp_has_bot_loop(tail(stk), subst, (n + 1), seen)

# Bottom-filling retention for a check that accepted actual `a` into the expected or accumulated type `e`. The unifier
# lets a bottom slot (`"__err__"`: a phantom `None` payload, a provably empty list) accept any value, so a check that
# keeps `e` keeps it with each bottom slot replaced by `a`'s matching slot; otherwise `car`, `Some-v` and friends
# would read a concrete (say `!io`-carrying) value back as bottom, which every type accepts. Slots `a` does not line
# up with become gradual `any`, and function parameters keep `e`'s (contravariant) types.
def xa_gtyp_bot_fill(a, e, subst):
    return xa_gtyp_bot_fill_ev(a, e, subst, None, 0, None)

# Constraint form of `xa-gtyp-bot-fill` for a value of type `e` (a bound variable's binding) that flowed into `a`: each
# bottom slot takes `a`'s matching slot, so later values for the variable must also fit it, while slots `a` leaves
# unknown or unaligned stay bottom, as `a` constrains nothing there.
def xa_gtyp_bot_narrow(a, e, subst):
    return xa_gtyp_bot_fill_ev(a, e, subst, None, 0, True)

# Worker of `xa-gtyp-bot-fill` / `xa-gtyp-bot-narrow` (`cm`) over the continuation stack `kstk`, counting visited nodes
# in `n`.
def xa_gtyp_bot_fill_ev(a, e, subst, kstk, n, cm):
    n1 = (n + 1)
    _c = xa_gtyp_size_chk(n1, (4 * xa_gtyp_size_lim()))
    de = xa_gtyp_deref(e, subst)
    d0 = xa_gtyp_deref(a, subst)
    da = (None if al_equal(d0, "__het__") else d0)
    if al_equal(de, "__err__"):
        return xa_gtyp_bot_fill_cont(("__err__" if (al_truthy(cm) and (da is None)) else da), subst, kstk, n1, cm)
    elif ((not pairp(de)) or (xa_gtyp_has_bot_p(de, subst) is None)):
        return xa_gtyp_bot_fill_cont(de, subst, kstk, n1, cm)
    elif (al_equal(head(de), "g") or al_equal(head(de), "m")):
        args = nth(2, de)
        dh = xa_gtyp_bot_fill_same_head(de, da, subst)
        as_ = xa_gtyp_bot_fill_align(de, dh, subst)
        if (not pairp(args)):
            return xa_gtyp_bot_fill_cont([head(de), nth(1, de), args], subst, kstk, n1, cm)
        elif (al_truthy(cm) and (as_ is None) and (not (da is None))):
            return xa_gtyp_bot_fill_cont((dh if pairp(dh) else da), subst, kstk, n1, cm)
        else:
            return xa_gtyp_bot_fill_ev(head(as_), head(args), subst, cons(
                [
                    0,
                    head(de),
                    nth(1, de),
                    None,
                    tail(as_),
                    tail(args),
                    xa_nth_safe(3, de),
                    xa_gtyp_bot_fill_alits(de, dh)
                ],
                kstk
            ), n1, cm)
    elif al_equal(head(de), "?"):
        return xa_gtyp_bot_fill_ev((nth(1, da) if (pairp(da) and al_equal(head(da), "?")) else ("__err__" if al_equal(da, "nil") else da)), nth(1, de), subst, cons([1, xa_nth_safe(2, de)], kstk), n1, cm)
    elif al_equal(head(de), "fn"):
        return xa_gtyp_bot_fill_ev((
            nth(2, da)
            if (pairp(da) and
                al_equal(head(da), "fn") and
                al_equal(xa_list_len(nth(1, da)), xa_list_len(nth(1, de))))
            else None
        ), nth(2, de), subst, cons([2, nth(1, de), xa_gtyp_fn_eff(de)], kstk), n1, cm)
    elif (al_equal(head(de), "values") and pairp(nth(1, de))):
        ts = nth(1, de)
        as_ = (
            nth(1, da)
            if (pairp(da) and
                al_equal(head(da), "values") and
                al_equal(xa_list_len(nth(1, da)), xa_list_len(nth(1, de))))
            else None
        )
        return xa_gtyp_bot_fill_ev(head(as_), head(ts), subst, cons([3, None, tail(as_), tail(ts), xa_nth_safe(2, de)], kstk), n1, cm)
    elif al_truthy(xa_gtyp_vn_p(de)):
        return xa_gtyp_bot_fill_ev((nth(2, da) if (al_truthy(xa_gtyp_vn_p(da)) and al_equal(nth(1, da), nth(1, de))) else (head(nth(2, da)) if (pairp(da) and
            al_equal(head(da), "g") and
            al_equal(nth(1, da), "vec") and
            al_equal(xa_list_len(nth(2, da)), 1)) else None)), nth(2, de), subst, cons([4, nth(1, de), nth(3, de), xa_nth_safe(4, de)], kstk), n1, cm)
    elif (al_equal(head(de), "h") and pairp(xa_nth_safe(2, de))):
        ls = nth(2, de)
        as_ = xa_gtyp_bot_fill_hlits(de, da)
        if pairp(as_):
            return xa_gtyp_bot_fill_ev(head(as_), head(ls), subst, cons([5, nth(1, de), None, tail(as_), tail(ls), xa_gtyp_het_obl(de)], kstk), n1, cm)
        elif (al_truthy(cm) and (not (da is None))):
            return xa_gtyp_bot_fill_cont(da, subst, kstk, n1, cm)
        else:
            return xa_gtyp_bot_fill_cont((de if al_truthy(cm) else xa_gtyp_mk_h(nth(1, de), None, xa_gtyp_het_own_obl(de, subst))), subst, kstk, n1, cm)
    elif (al_truthy(cm) and (not (da is None))):
        return xa_gtyp_bot_fill_cont(da, subst, kstk, n1, cm)
    else:
        return xa_gtyp_bot_fill_cont((de if al_truthy(cm) else None), subst, kstk, n1, cm)

# Continuation step of `xa-gtyp-bot-fill-ev` rebuilding `"g"`/`"m"` (arguments, then vector literal slots, which are
# dropped when they hold bottom and `a` has no matching slots, unless `cm`), `"?"`, `"fn"`, `"values"`, `"vn"` and `"h"`
# terms.
def xa_gtyp_bot_fill_cont(val, subst, kstk, n, cm):
    if (kstk is None):
        return val
    else:
        fr = head(kstk)
        rem = tail(kstk)
        kind = head(fr)
        if al_equal(kind, 0):
            ndone = cons(val, nth(3, fr))
            as_ = nth(4, fr)
            es = nth(5, fr)
            lits = nth(6, fr)
            alits = nth(7, fr)
            if pairp(es):
                return xa_gtyp_bot_fill_ev(head(as_), head(es), subst, cons([0, nth(1, fr), nth(2, fr), ndone, tail(as_), tail(es), lits, alits], rem), n, cm)
            elif (lits is None):
                return xa_gtyp_bot_fill_cont([nth(1, fr), nth(2, fr), reverse(ndone)], subst, rem, n, cm)
            elif ((not pairp(lits)) or (xa_gtyp_has_bot_p(lits, subst) is None)):
                return xa_gtyp_bot_fill_cont([nth(1, fr), nth(2, fr), reverse(ndone), lits], subst, rem, n, cm)
            elif pairp(alits):
                return xa_gtyp_bot_fill_ev(head(alits), head(lits), subst, cons([6, nth(1, fr), nth(2, fr), reverse(ndone), None, tail(alits), tail(lits)], rem), n, cm)
            elif al_truthy(cm):
                return xa_gtyp_bot_fill_cont([nth(1, fr), nth(2, fr), reverse(ndone), lits], subst, rem, n, cm)
            else:
                return xa_gtyp_bot_fill_cont([nth(1, fr), nth(2, fr), reverse(ndone)], subst, rem, n, cm)
        elif al_equal(kind, 1):
            return xa_gtyp_bot_fill_cont(xa_gtyp_mk_opt_k(val, nth(1, fr)), subst, rem, n, cm)
        elif al_equal(kind, 2):
            return xa_gtyp_bot_fill_cont(xa_gtyp_mk_fn(nth(1, fr), val, nth(2, fr)), subst, rem, n, cm)
        elif al_equal(kind, 3):
            ndone = cons(val, nth(1, fr))
            as_ = nth(2, fr)
            es = nth(3, fr)
            expl = nth(4, fr)
            if pairp(es):
                return xa_gtyp_bot_fill_ev(head(as_), head(es), subst, cons([3, ndone, tail(as_), tail(es), expl], rem), n, cm)
            else:
                return xa_gtyp_bot_fill_cont((["values", reverse(ndone), True] if al_truthy(expl) else ["values", reverse(ndone)]), subst, rem, n, cm)
        elif al_equal(kind, 4):
            return xa_gtyp_bot_fill_cont(xa_gtyp_mk_vn_k(nth(1, fr), val, nth(2, fr), nth(3, fr)), subst, rem, n, cm)
        elif al_equal(kind, 5):
            ndone = cons(val, nth(2, fr))
            as_ = nth(3, fr)
            es = nth(4, fr)
            if pairp(es):
                return xa_gtyp_bot_fill_ev(head(as_), head(es), subst, cons([5, nth(1, fr), ndone, tail(as_), tail(es), nth(5, fr)], rem), n, cm)
            else:
                return xa_gtyp_bot_fill_cont(xa_gtyp_mk_h(nth(1, fr), reverse(ndone), nth(5, fr)), subst, rem, n, cm)
        else:
            ndone = cons(val, nth(4, fr))
            as_ = nth(5, fr)
            es = nth(6, fr)
            if pairp(es):
                return xa_gtyp_bot_fill_ev(head(as_), head(es), subst, cons([6, nth(1, fr), nth(2, fr), nth(3, fr), ndone, tail(as_), tail(es)], rem), n, cm)
            else:
                return xa_gtyp_bot_fill_cont([nth(1, fr), nth(2, fr), nth(3, fr), reverse(ndone)], subst, rem, n, cm)

# Slot types of actual `da` lined up with the type arguments of the `"g"`/`"m"` term `de` for `xa-gtyp-bot-fill`: the
# same constructor's arguments, the head of a one-cell `(pair A nil)` for a list element, a list's element and the
# list itself for a pair, or a vector literal's slots for a tuple; nil (every slot unknown) otherwise.
def xa_gtyp_bot_fill_align(de, da, subst):
    args = nth(2, de)
    nm = nth(1, de)
    if (not pairp(da)):
        return None
    elif ((al_equal(head(da), "g") or al_equal(head(da), "m")) and
        al_equal(nth(1, da), nm) and
        al_equal(xa_list_len(nth(2, da)), xa_list_len(args))):
        return nth(2, da)
    elif (al_equal(nm, "list") and
        al_equal(xa_list_len(args), 1) and
        al_equal(head(da), "g") and
        al_equal(nth(1, da), "pair") and
        al_equal(xa_list_len(nth(2, da)), 2) and
        al_equal(xa_gtyp_deref(nth(1, nth(2, da)), subst), "nil")):
        return [nth(0, nth(2, da))]
    elif (al_equal(nm, "pair") and
        al_equal(xa_list_len(args), 2) and
        al_equal(head(da), "g") and
        al_equal(nth(1, da), "list") and
        al_equal(xa_list_len(nth(2, da)), 1)):
        return [head(nth(2, da)), da]
    elif (al_equal(nm, "tuple") and
        al_equal(head(da), "g") and
        al_equal(nth(1, da), "vec") and
        pairp(xa_nth_safe(3, da)) and
        al_equal(xa_list_len(nth(3, da)), xa_list_len(args))):
        return nth(3, da)
    elif (al_equal(nm, "tuple") and
        al_equal(head(da), "h") and
        al_equal(nth(1, da), "vec") and
        pairp(xa_nth_safe(2, da)) and
        al_equal(xa_list_len(nth(2, da)), xa_list_len(args))):
        return nth(2, da)
    else:
        return None

# The part of the other side `da` that lines up with the `"g"`/`"m"` term `de` in `xa-gtyp-bot-fill-ev`: the payload of a
# nullable `(? T)`, the only closed-union member with `de`'s constructor and name (nil when none or several), or `da`.
def xa_gtyp_bot_fill_same_head(de, da, subst):
    if (pairp(da) and al_equal(head(da), "?")):
        return xa_gtyp_bot_fill_same_head(de, xa_gtyp_deref(nth(1, da), subst), subst)
    elif al_truthy(xa_gtyp_or_p(da)):
        return xa_gtyp_bot_fill_or_member(de, nth(1, da), subst, None)
    else:
        return da

# The only member of the closed union `ms` sharing the constructor and name of the `"g"`/`"m"` term `de` (the one met so
# far is `found`), else nil.
def xa_gtyp_bot_fill_or_member(de, ms, subst, found):
    if (ms is None):
        return found
    else:
        m = xa_gtyp_deref(head(ms), subst)
        if (not (pairp(m) and
            (al_equal(head(m), "g") or al_equal(head(m), "m")) and
            al_equal(nth(1, m), nth(1, de)))):
            return xa_gtyp_bot_fill_or_member(de, tail(ms), subst, found)
        elif (found is None):
            return xa_gtyp_bot_fill_or_member(de, tail(ms), subst, m)
        else:
            return None

# Literal slot types of actual `da` lined up with the literal slot list of the `"g"`/`"m"` vector term `de`, else nil.
def xa_gtyp_bot_fill_alits(de, da):
    ls = xa_nth_safe(3, de)
    if ((not pairp(ls)) or (not pairp(da))):
        return None
    elif ((al_equal(head(da), "g") or al_equal(head(da), "m")) and
        pairp(xa_nth_safe(3, da)) and
        al_equal(xa_list_len(nth(3, da)), xa_list_len(ls))):
        return nth(3, da)
    elif (al_equal(head(da), "h") and
        al_equal(nth(1, da), nth(1, de)) and
        pairp(xa_nth_safe(2, da)) and
        al_equal(xa_list_len(nth(2, da)), xa_list_len(ls))):
        return nth(2, da)
    else:
        return None

# Slot types of actual `da` lined up with the recorded slots of the heterogeneous vector term `de`, else nil (a
# heterogeneous list records a set of distinct element types, which has no slots to line up).
def xa_gtyp_bot_fill_hlits(de, da):
    ls = nth(2, de)
    if ((not al_equal(nth(1, de), "vec")) or (not pairp(da))):
        return None
    elif (al_equal(head(da), "h") and
        al_equal(nth(1, da), "vec") and
        pairp(xa_nth_safe(2, da)) and
        al_equal(xa_list_len(nth(2, da)), xa_list_len(ls))):
        return nth(2, da)
    elif ((al_equal(head(da), "g") or al_equal(head(da), "m")) and
        al_equal(nth(1, da), "vec") and
        pairp(xa_nth_safe(3, da)) and
        al_equal(xa_list_len(nth(3, da)), xa_list_len(ls))):
        return nth(3, da)
    elif (al_equal(head(da), "g") and
        al_equal(nth(1, da), "tuple") and
        al_equal(xa_list_len(nth(2, da)), xa_list_len(ls))):
        return nth(2, da)
    else:
        return None

# The expected type a container update checks its value `ta` against: the element, slot, key or value type `tk` with
# its bottom slots filled from `ta` (`xa-gtyp-bot-keep`, `any` for an unknown value), since the update keeps that
# filled type; `tk` itself when it holds no bottom.
def xa_gtyp_bot_exp(ta, tk, subst):
    if al_truthy(xa_gtyp_has_bot_p(tk, subst)):
        return xa_gtyp_bot_keep(ta, tk, subst)
    else:
        return tk

# The type a check keeps after accepting actual `ta` into the expected or accumulated type `tk`: `tk` resolved, with
# its bottom slots filled from `ta` (`xa-gtyp-bot-fill`) when it has any.
def xa_gtyp_bot_keep(ta, tk, subst):
    rk = xa_gtyp_resolve_eval(tk, subst, None)
    if al_truthy(xa_gtyp_lit_bot_p(rk)):
        return xa_gtyp_resolve_eval(xa_gtyp_bot_fill(ta, rk, subst), subst, None)
    else:
        return rk

# Tuple slot types after `vec-set`/`put` stores a value of type `tval` at slot `ridx` (at every slot when `ridx` is
# nil, a non-constant index): each such slot keeps its type with bottom slots filled from `tval` (`xa-gtyp-bot-keep`).
def xa_gtyp_bot_keep_slots(ts, tval, ridx, i, subst, acc):
    if (ts is None):
        return reverse(acc)
    else:
        return xa_gtyp_bot_keep_slots(tail(ts), tval, ridx, (i + 1), subst, cons(
            (xa_gtyp_bot_keep(tval, head(ts), subst) if ((ridx is None) or al_equal(i, ridx)) else head(ts)),
            acc
        ))

# The last unification variable on the binding chain from the bound variable term `tp`: the one bound to a term that
# is not itself a bound variable, whose binding every alias on the chain shares.
def xa_gtyp_uv_chain_end(tp, subst):
    v = subst.get(xa_gtyp_uv_key(nth(1, tp)))
    if (pairp(v) and
        al_equal(head(v), "uv") and
        pairp(tail(v)) and
        (not (subst.get(xa_gtyp_uv_key(nth(1, v))) is None))):
        return xa_gtyp_uv_chain_end(v, subst)
    else:
        return tp

# True when the raw ACTUAL term `r` of a unifier pair is a bound, non-rigid unification variable whose binding `tb`
# holds bottom (`xa-gtyp-has-bot-p`) and its values flow into a known receiver `to` (neither `any`, bottom,
# `"__het__"` nor an open variable): the variable is then narrowed to the receiver's slot types once the pair unifies
# (`xa-gtyp-bot-rebind-push`), so a later value cannot refill a slot a receiver already constrained.
def xa_gtyp_bot_rebind_p(r, to, tb, subst):
    return (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (xa_gtyp_has_bot_p(tb, subst) if (not (pairp(tb) and al_equal(head(tb), "uv"))) else None)
                                        if (not (pairp(to) and al_equal(head(to), "uv")))
                                        else None
                                    )
                                    if (not al_equal(to, "__het__"))
                                    else None
                                )
                                if (not al_equal(to, "__err__"))
                                else None
                            )
                            if (not (to is None))
                            else None
                        )
                        if (xa_gtyp_rigid_raw_p(r, subst) is None)
                        else None
                    )
                    if (not (subst.get(xa_gtyp_uv_key(nth(1, r))) is None))
                    else None
                )
                if pairp(tail(r))
                else None
            )
            if al_equal(head(r), "uv")
            else None
        )
        if pairp(r)
        else None
    )

# Queues the `'xa-gtyp-bot-rebind` marker below a pair (it runs once the pair unified) narrowing the actual-side
# variable of `(car pr)` to the receiver `t2` (`xa-gtyp-bot-narrow`), so `(app (None) pf (Some r))` of
# `(def (app A) ((x A) (f (fn (A) i64)) (y A)) ...)` cannot hand an `!io` router to a `pf` typed for `!pure` ones.
def xa_gtyp_bot_rebind_push(pr, t1, t2, subst, rem):
    return cons(
        cons(
            sym("xa-gtyp-bot-rebind"),
            [sym("bot"), nth(1, xa_gtyp_uv_chain_end(head(pr), subst)), t2, t1, True]
        ),
        rem
    )

# True when `h` is a heterogeneous vector literal type recording its per-slot types, which a tuple check reads as
# exact slot claims (so an h-vec may only take in vectors whose slots satisfy them).
def xa_gtyp_het_vec_slots_p(h):
    return (
        pairp(h) and
        (al_equal(head(h), "h") and (al_equal(nth(1, h), "vec") and pairp(xa_nth_safe(2, h))))
    )

# Joins two optional function effect annotations (`nil` if either is unconstrained, else bitwise union of caps and union of evars).
def xa_gtyp_join_eff(e1, e2):
    if ((e1 is None) or (e2 is None)):
        return None
    else:
        return ["eff", (nth(1, e1) | nth(1, e2)), xa_fncap_union_caps(nth(2, e1), nth(2, e2))]

# Joins `"nil"` with a dereferenced type `t0`: preserves `nil`/`bool`/`list`/`(? T)`, widens 1-element
# `("g" "pair" (A "nil"))` to `(list A)`, and produces `(? T)` under `--strict-types` or gradual `any` otherwise.
def xa_gtyp_join_nil_with(t0, strict_p):
    if (al_equal(t0, "nil") or al_equal(t0, "bool") or al_equal(t0, "list")):
        return t0
    elif (pairp(t0) and al_equal(head(t0), "?")):
        return t0
    elif (pairp(t0) and
        (al_equal(head(t0), "g") or al_equal(head(t0), "h")) and
        al_equal(nth(1, t0), "list")):
        return t0
    elif (pairp(t0) and
        al_equal(head(t0), "g") and
        al_equal(nth(1, t0), "pair") and
        al_equal(nth(1, nth(2, t0)), "nil")):
        return ["g", "list", [nth(0, nth(2, t0))]]
    elif al_truthy(strict_p):
        return xa_gtyp_mk_opt(t0)
    else:
        return None

# Reports whether parameter type `ta` is a definite subtype of `tb`, so a contravariant parameter meet can keep the
# stricter side: a non-empty `(pair A (list A))` under `(list A)`, bare `pair` under `list`, and `T` under `(? T)`.
def xa_gtyp_param_sub_p(ta, tb, subst):
    da = xa_gtyp_deref(ta, subst)
    db = xa_gtyp_deref(tb, subst)
    if ((da is None) or (db is None)):
        return None
    elif (pairp(db) and al_equal(head(db), "?")):
        return al_equal(xa_gtyp_resolve_eval(da, subst, None), xa_gtyp_resolve_eval(nth(1, db), subst, None))
    elif (pairp(da) and
        al_equal(head(da), "g") and
        al_equal(nth(1, da), "pair") and
        al_equal(xa_list_len(nth(2, da)), 2) and
        pairp(db) and
        al_equal(head(db), "g") and
        al_equal(nth(1, db), "list") and
        al_equal(xa_list_len(nth(2, db)), 1)):
        return (
            al_equal(xa_gtyp_resolve_eval(nth(0, nth(2, da)), subst, None), xa_gtyp_resolve_eval(head(nth(2, db)), subst, None)) and
            al_equal(xa_gtyp_resolve_eval(nth(1, nth(2, da)), subst, None), xa_gtyp_resolve_eval(db, subst, None))
        )
    elif (al_equal(da, "pair") and al_equal(db, "list")):
        return True
    else:
        return None

# Contravariant meet of a `(list E)` parameter with a non-empty `(pair A B)` one, in either order, as `(type . dyn)`:
# the pair side when it fits the list side (its head into `E` and its tail into `(list E)`, `xa-gtyp-unify-one`),
# so every argument it admits suits both functions; nil for other shapes or when it does not fit, leaving the
# general unification of `xa-gtyp-meet-param-list`. Keeping the pair side unchecked would let
# `(if c f1 f2)` of `f1 ((xs (list (Router !pure))))` and `f2 ((p (pair (Router !io) (list (Router !io)))))` take an
# `!io` router for `f1`, or a `(pair str (list str))` for a `(list i64)`.
def xa_gtyp_meet_list_pair(da, db, dyn):
    if al_truthy(xa_gtyp_list_pair_shapes_p(da, db)):
        return xa_gtyp_meet_pair_fit(db, da, dyn)
    elif al_truthy(xa_gtyp_list_pair_shapes_p(db, da)):
        return xa_gtyp_meet_pair_fit(da, db, dyn)
    else:
        return None

# True when `dl` is a `("g" "list" (E))` term and `dp` a `("g" "pair" (A B))` term.
def xa_gtyp_list_pair_shapes_p(dl, dp):
    return (
        pairp(dl) and
        (
            al_equal(head(dl), "g") and
            (
                al_equal(nth(1, dl), "list") and
                (
                    al_equal(xa_list_len(nth(2, dl)), 1) and
                    (
                        pairp(dp) and
                        (
                            al_equal(head(dp), "g") and
                            (al_equal(nth(1, dp), "pair") and al_equal(xa_list_len(nth(2, dp)), 2))
                        )
                    )
                )
            )
        )
    )

# `(dp . dyn)`, `dp` resolved, when the pair parameter type `dp` unifies into the list parameter type `dl`, else nil.
def xa_gtyp_meet_pair_fit(dp, dl, dyn):
    ur = xa_gtyp_unify_one(dp, dl, dyn)
    if al_truthy(head(ur)):
        return cons(xa_gtyp_resolve_eval(dp, head(tail(ur)), None), tail(ur))
    else:
        return None

# Computes the contravariant parameter meet of two function parameter lists for branch joins, returning `(params . dyn)` or `nil` when incompatible.
def xa_gtyp_meet_param_list(p1, p2, dyn, acc):
    if (p1 is None):
        return cons(reverse(acc), dyn)
    else:
        subst = head(dyn)
        da = xa_gtyp_deref(head(p1), subst)
        db = xa_gtyp_deref(head(p2), subst)
        lp = xa_gtyp_meet_list_pair(da, db, dyn)
        if al_equal(da, db):
            return xa_gtyp_meet_param_list(tail(p1), tail(p2), dyn, cons(da, acc))
        elif (da is None):
            return xa_gtyp_meet_param_list(tail(p1), tail(p2), dyn, cons(db, acc))
        elif (db is None):
            return xa_gtyp_meet_param_list(tail(p1), tail(p2), dyn, cons(da, acc))
        elif al_truthy(xa_gtyp_param_sub_p(da, db, subst)):
            return xa_gtyp_meet_param_list(tail(p1), tail(p2), dyn, cons(da, acc))
        elif al_truthy(xa_gtyp_param_sub_p(db, da, subst)):
            return xa_gtyp_meet_param_list(tail(p1), tail(p2), dyn, cons(db, acc))
        elif (stringp(da) and
            pairp(db) and
            (al_equal(head(db), "g") or al_equal(head(db), "m")) and
            al_truthy(xa_gtyp_gradual_compat_p(db, da))):
            return xa_gtyp_meet_param_list(tail(p1), tail(p2), dyn, cons(db, acc))
        elif (stringp(db) and
            pairp(da) and
            (al_equal(head(da), "g") or al_equal(head(da), "m")) and
            al_truthy(xa_gtyp_gradual_compat_p(da, db))):
            return xa_gtyp_meet_param_list(tail(p1), tail(p2), dyn, cons(da, acc))
        elif (not (lp is None)):
            return xa_gtyp_meet_param_list(tail(p1), tail(p2), tail(lp), cons(head(lp), acc))
        else:
            u1 = xa_gtyp_unify_one(da, db, dyn)
            if al_truthy(head(u1)):
                dyn1 = tail(u1)
                return xa_gtyp_meet_param_list(tail(p1), tail(p2), dyn1, cons(xa_gtyp_resolve_eval(da, head(dyn1), None), acc))
            else:
                u2 = xa_gtyp_unify_one(db, da, dyn)
                if al_truthy(head(u2)):
                    dyn1 = tail(u2)
                    return xa_gtyp_meet_param_list(tail(p1), tail(p2), dyn1, cons(xa_gtyp_resolve_eval(db, head(dyn1), None), acc))
                else:
                    return None

# Unindexed widening of a length-indexed vector term, used when a branch join cannot keep the length.
def xa_gtyp_vn_wide(d):
    if al_equal(nth(1, d), "vec"):
        return ["g", "vec", [nth(2, d)]]
    else:
        return nth(1, d)

# Joins a length-indexed vector with another type. The join never invents an element type: equal kind,
# element and length keep the index; a differing length keeps the element and drops the index; a differing
# element drops to the bare vector kind (which claims nothing about elements) or to gradual `any`.
def xa_gtyp_join_vn(d1, d2, subst):
    if (al_truthy(xa_gtyp_vn_p(d1)) and al_truthy(xa_gtyp_vn_p(d2))):
        if (al_equal(nth(1, d1), nth(1, d2)) is None):
            return None
        elif (al_equal(nth(2, d1), nth(2, d2)) is None):
            if al_equal(nth(1, d1), "vec"):
                return None
            else:
                return nth(1, d1)
        elif ((not (xa_vecn_deref_len(nth(3, d1), subst) is None)) and
            al_equal(xa_vecn_deref_len(nth(3, d1), subst), xa_vecn_deref_len(nth(3, d2), subst))):
            return xa_gtyp_mk_vn_k(
                nth(1, d1),
                nth(2, d1),
                xa_vecn_deref_len(nth(3, d1), subst),
                al_or(xa_nth_safe(4, d1), lambda: xa_nth_safe(4, d2))
            )
        else:
            return xa_gtyp_vn_wide(d1)
    elif al_truthy(xa_gtyp_vn_p(d1)):
        return xa_gtyp_join_vn_one(d1, d2, subst)
    else:
        return xa_gtyp_join_vn_one(d2, d1, subst)

# Element term of a non-indexed vector partner (`(vec T)`), or the marker `'none` when the partner claims
# nothing about its elements, so a join can tell "unknown element" from "different element".
def xa_gtyp_join_vn_other_elem(dother):
    if (pairp(dother) and
        al_equal(head(dother), "g") and
        al_equal(nth(1, dother), "vec") and
        al_equal(xa_list_len(nth(2, dother)), 1)):
        return head(nth(2, dother))
    else:
        return sym("none")

# Joins a length-indexed vector `dv` with a non-indexed partner. A bare polymorphic `"vec"` claims nothing about its
# elements, so joining it with `(vec T N)` always drops to bare `"vec"` (never inventing `T` for the unknown elements).
# A bare packed kind (`i64-vec`, `f64-vec`, ...) already guarantees its element type, so its gradual join keeps `dv`'s
# length as an INFERRED index (static index rejection stays off, runtime guard stays on). A `(vec T)` partner with the
# same element keeps that element and drops only the length; anything else falls back to `"vec"` or `nil`.
def xa_gtyp_join_vn_one(dv, dother, subst):
    oe = xa_gtyp_join_vn_other_elem(dother)
    if (al_equal(dother, nth(1, dv)) and al_equal(dother, "vec")):
        return "vec"
    elif al_equal(dother, nth(1, dv)):
        return xa_gtyp_mk_vn_k(nth(1, dv), nth(2, dv), nth(3, dv), sym("inf"))
    elif (al_equal(nth(1, dv), "vec") and (not al_eq(oe, sym("none"))) and al_equal(oe, nth(2, dv))):
        return dother
    elif (al_equal(nth(1, dv), "vec") and
        pairp(dother) and
        al_equal(head(dother), "g") and
        al_equal(nth(1, dother), "vec")):
        return "vec"
    elif (al_equal(nth(1, dv), "vec") and
        pairp(dother) and
        al_equal(head(dother), "h") and
        al_equal(nth(1, dother), "vec")):
        return "vec"
    else:
        return None

# Drops the length index from a vector term, leaving the unindexed shape the sequence builtins match on,
# so a term whose length was merely INFERRED (`(i64-vec-from-list (list 1 2))`) is still accepted wherever
# its unindexed kind is; non-indexed terms pass through untouched.
def xa_gtyp_vn_unindex(t0):
    if al_truthy(xa_gtyp_vn_p(t0)):
        return xa_gtyp_vn_wide(t0)
    else:
        return t0

