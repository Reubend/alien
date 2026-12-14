# [Alien pure view (python) | 237 fns, 0 structs | 0 effectful]
# effects: pmap=1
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
def al_map_get_or(m, k, d):  # preserves nil values when key is present
    if not isinstance(m, dict): raise TypeError("map-get-or: expected map")
    return m[k] if k in m else d
def al_vec_get_or(v, i, d):  # negative i counts from the end; out of range returns default
    if not isinstance(v, list): raise TypeError("vec-get-or: expected vec")
    if type(i) is not int: raise TypeError("index must be an integer")
    k = i + len(v) if i < 0 else i
    return v[k] if 0 <= k < len(v) else d
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Registry key of a declared trait record inside the struct/type metadata map.
def xae_trait_key(nm: str) -> str:
    return string_to_symbol(("__trait:" + nm))

# Registry key mapping one trait method name back to the trait that declares it.
def xae_trait_m_key(nm: str) -> str:
    return string_to_symbol(("__trait_m:" + nm))

# Registry key of the method table of one (trait, concrete type) impl.
def xae_impl_key(tr: str, ty: str) -> str:
    return string_to_symbol(("__impl:" + tr + ":" + ty))

# Reads a registered trait record #(name tparam methods), or nil when no trait owns the name.
def xae_lookup_trait(nm: str, smap):
    return smap.get(xae_trait_key(nm))

# Reads the trait that declares a method name, or nil when the symbol is not a trait method.
def xae_trait_of_method(nm: str, smap):
    return smap.get(xae_trait_m_key(nm))

# Global binding symbol holding one impl method's closure. The `__xae_b_` prefix is rejected in user source, so
# the binding is unforgeable, and keeping the closure in the binding map (not in the type registry) leaves the
# registry pure data that can cross an OS-thread actor snapshot.
def xae_impl_fn_sym(tr: str, ty: str, m: str) -> str:
    return string_to_symbol(("__xae_b_impl:" + tr + ":" + ty + ":" + m))

# Reads the method-name set of one impl, or nil when the type does not implement the trait.
def xae_lookup_impl(tr: str, ty: str, smap):
    return smap.get(xae_impl_key(tr, ty))

# Finds one method record #(name params ret eff self-idx arity) of a trait by lowercase method name.
def xae_trait_method_rec(ms, nm: str):
    if (not pairp(ms)):
        return None
    elif al_equal(al_at(head(ms), 0), nm):
        return head(ms)
    elif al_equal(xae_base_name(al_at(head(ms), 0)), xae_base_name(nm)):
        return head(ms)
    else:
        return xae_trait_method_rec(tail(ms), nm)

# Impl targets are the five primitive type names, the Wave-T11 numeric types int and num, and any struct or data
# type already declared.
def xae_impl_target_ok_p(ty: str, smap) -> bool:
    return (
        al_equal(ty, "i64") or
        (
            al_equal(ty, "f64") or
            (
                al_equal(ty, "str") or
                (
                    al_equal(ty, "sym") or
                    (
                        al_equal(ty, "bool") or
                        (
                            al_equal(ty, "int") or
                            (
                                al_equal(ty, "num") or
                                (
                                    al_bool((not (smap.get(string_to_symbol(("__stype:" + ty))) is None))) or
                                    al_bool((not (smap.get(string_to_symbol(("__dtype:" + ty))) is None)))
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# Maps a struct tag symbol or ADT variant tag integer back to the declared type name used for impl lookup.
def xae_trait_tag_tyname(tg, smap) -> str:
    if symbolp(tg):
        s = string_downcase(str(tg))
        if ((al_len(s) > 9) and al_equal(al_sub(s, 0, 9), "__struct_")):
            return al_sub(s, 9, al_len(s))
        else:
            return "vec"
    elif (numberp(tg) and (not f64p(tg)) and al_truthy(xae_fix61p(tg)) and (tg >= 1000)):
        base = (tg - ((tg - 1000) % 64))
        nm = smap.get(string_to_symbol(("__data_base:" + str(base))))
        if stringp(nm):
            return nm
        else:
            return "vec"
    else:
        return "vec"

# Concrete type name a value dispatches on: the five primitives plus the declared struct/data type of a tagged
# instance (a BigInt names int). t and nil dispatch as bool (never as sym), matching the typechecker's view of
# boolean literals. A persistent vector names pvec, never vec, since the compiler types it `(pvec T)`.
def xae_trait_val_tyname(v, smap) -> str:
    if (v is None):
        return "bool"
    elif al_eq(v, True):
        return "bool"
    elif f64p(v):
        return "f64"
    elif numberp(v):
        if al_truthy(xae_fix61p(v)):
            return "i64"
        else:
            return "int"
    elif stringp(v):
        return "str"
    elif symbolp(v):
        return "sym"
    elif al_truthy(xae_raw_struct_p(v)):
        iv = xae_raw_struct_inner(v)
        if (al_len(iv) >= 1):
            return xae_trait_tag_tyname(al_at(iv, 0), smap)
        else:
            return xae_type_name(v)
    elif (al_truthy(xae_plain_vec_p(v)) and al_truthy(pvecp(v))):
        return "pvec"
    elif al_truthy(xae_plain_vec_p(v)):
        if (al_len(v) >= 1):
            return xae_trait_tag_tyname(al_at(v, 0), smap)
        else:
            return xae_type_name(v)
    else:
        return xae_type_name(v)

# Wave-T11 most-specific-impl rule. A value may dispatch to several impl keys; the candidates are listed most
# specific first and the first registered impl wins: an exact i64 or f64 impl beats int, int beats num (a BigInt
# starts at int and falls back to an i64 impl last, whose parameter guard then reports the i64 overflow as before),
# nil is a bool before it is the empty list, and a cons is a list (only when it is a proper list, see
# xae-trait-cand-ok-p) before it is a pair. A persistent vector is only a pvec: as in compiled code, an impl over
# `(vec a)` never answers it.
def xae_trait_val_cands(v, smap):
    if (v is None):
        return ["bool", "list"]
    elif al_eq(v, True):
        return ["bool"]
    elif f64p(v):
        return ["f64", "num"]
    elif numberp(v):
        if al_truthy(xae_fix61p(v)):
            return ["i64", "int", "num"]
        else:
            return ["int", "num", "i64"]
    elif stringp(v):
        return ["str"]
    elif symbolp(v):
        return ["sym"]
    elif pairp(v):
        return ["list", "pair"]
    else:
        return [xae_trait_val_tyname(v, smap)]

# Whether candidate key `c` really applies to the value: the list key takes nil and a cons whose cdr is nil or another
# cons (one step, O(1), the same shallow view the `list` parameter guard takes), so a dotted `(cons 1 2)` is a pair.
def xae_trait_cand_ok_p(c: str, v) -> bool:
    return (
        al_bool((not al_equal(c, "list"))) or
        (al_bool((not pairp(v))) or (al_bool((tail(v) is None)) or pairp(tail(v))))
    )

# First candidate key with a registered impl of the trait that applies to the runtime value, or nil.
def xae_trait_pick_impl_val(tr: str, cands, v, smap):
    if (not pairp(cands)):
        return None
    elif ((not (xae_lookup_impl(tr, head(cands), smap) is None)) and
        al_truthy(xae_trait_cand_ok_p(head(cands), v))):
        return head(cands)
    else:
        return xae_trait_pick_impl_val(tr, tail(cands), v, smap)

# Static mirror of xae-trait-val-cands: the impl keys a value statically typed `ty` may select, most specific first.
def xae_trait_name_cands(ty: str):
    if al_equal(ty, "i64"):
        return ["i64", "int", "num"]
    elif al_equal(ty, "int"):
        return ["int", "num"]
    elif al_equal(ty, "f64"):
        return ["f64", "num"]
    else:
        return [ty]

# First candidate key holding a registered impl of the trait, or nil when none does.
def xae_trait_pick_impl(tr: str, cands, smap):
    if (not pairp(cands)):
        return None
    elif (not (xae_lookup_impl(tr, head(cands), smap) is None)):
        return head(cands)
    else:
        return xae_trait_pick_impl(tr, tail(cands), smap)

# Impl key a statically typed value selects for a trait under the most-specific rule, or nil.
def xae_trait_resolve_name(tr: str, ty: str, smap):
    return xae_trait_pick_impl(tr, xae_trait_name_cands(ty), smap)

# Impl key a runtime value selects for a trait under the most-specific rule, or nil.
def xae_trait_resolve_val(tr: str, v, smap):
    return xae_trait_pick_impl_val(tr, xae_trait_val_cands(v, smap), v, smap)

# Static numeric subtype order of type names (i64 <: int <: num, f64 <: num); any other name is only itself.
def xae_tyname_sub_p(a: str, b: str) -> bool:
    return (
        al_equal(a, b) or
        (
            (al_equal(b, "int") and al_equal(a, "i64")) or
            (al_equal(b, "num") and (al_equal(a, "i64") or (al_equal(a, "int") or al_equal(a, "f64"))))
        )
    )

# Least upper bound of two type names in that order, or "" when they do not join (i64 and f64 stay a conflict).
def xae_tyname_join(a: str, b: str) -> str:
    if al_truthy(xae_tyname_sub_p(a, b)):
        return b
    elif al_truthy(xae_tyname_sub_p(b, a)):
        return a
    else:
        return ""

# Whether a runtime value may stand where a trait signature demands type key `want`. An i64 slot takes any exact
# integer so the impl's own parameter guard still reports a BigInt with the i64 overflow message.
def xae_trait_val_fits_p(v, want: str, smap) -> bool:
    return al_or(
        (
            xae_trait_cand_ok_p(want, v)
            if al_truthy(xae_eff_member_p(want, xae_trait_val_cands(v, smap)))
            else None
        ),
        lambda: (al_equal(want, "i64") and numberp(v))
    )

# Impl key of one argument for a trait: the impl it selects, else its own runtime type name.
def xae_trait_arg_key(tr: str, v, smap) -> str:
    k = xae_trait_resolve_val(tr, v, smap)
    if (k is None):
        return xae_trait_val_tyname(v, smap)
    else:
        return k

# Joins the impl keys of every argument a trait method declares with the trait's type variable, or "" on conflict.
def xae_trait_join_keys(ps, args, tp: str, tr: str, smap, acc: str) -> str:
    if ((not pairp(ps)) or (not pairp(args))):
        return acc
    else:
        p = head(ps)
        if (pairp(p) and
            pairp(tail(p)) and
            symbolp(head(tail(p))) and
            (not (head(tail(p)) is None)) and
            al_equal(string_downcase(str(head(tail(p)))), tp)):
            k = xae_trait_arg_key(tr, head(args), smap)
            j = (k if al_equal(acc, "") else xae_tyname_join(acc, k))
            if al_equal(j, ""):
                return ""
            else:
                return xae_trait_join_keys(tail(ps), tail(args), tp, tr, smap, j)
        else:
            return xae_trait_join_keys(tail(ps), tail(args), tp, tr, smap, acc)

# Wave-T11 order-independent dispatch: the impl is chosen from every argument declared with the trait's type
# variable, joining their keys with the most-specific join of xae-tcon-bind-loop (fixnum with BigInt selects int,
# an int or i64 with an f64 under a num impl selects num). When the keys do not join (or the join has no impl) the
# self argument decides, and the argument checks then report the mismatch. Returns nil when no impl applies.
# Fast trait dispatch helper reusing pre-fetched `trec` to avoid duplicate trait registry lookups and symbol interning.
def xae_trait_disp_key_trec(trec, tr: str, m: str, self: int, arg_vals, smap):
    rec = (None if (trec is None) else xae_trait_method_rec(al_at(trec, 2), m))
    j = (
        ""
        if (rec is None)
        else xae_trait_join_keys(al_at(rec, 1), arg_vals, al_at(trec, 1), tr, smap, "")
    )
    if ((not al_equal(j, "")) and (not (xae_lookup_impl(tr, j, smap) is None))):
        return j
    else:
        return xae_trait_resolve_val(tr, nth(self, arg_vals), smap)

# Resolves the concrete impl type name for a trait method call via `xae-lookup-trait` and `xae-trait-disp-key-trec`.
def xae_trait_disp_key(tr: str, m: str, self: int, arg_vals, smap):
    return xae_trait_disp_key_trec(xae_lookup_trait(tr, smap), tr, m, self, arg_vals, smap)

# Registry key of a parameterized impl's element constraints #(kind position-names position-traits).
def xae_impl_par_key(tr: str, ty: str) -> str:
    return string_to_symbol(("__impl_par:" + tr + ":" + ty))

# Rejects a value at one parameterized-impl position whose type lacks an impl of a constraint trait, then checks the
# selected impl's own element constraints, so `(list (list Point))` is validated down its head elements.
def xae_trait_sat_chk(v, tpn: str, traits, tr: str, key: str, smap) -> bool:
    if (not pairp(traits)):
        return True
    else:
        k = xae_trait_resolve_val(head(traits), v, smap)
        if (k is None):
            return xae_raise(("Type error: type " + xae_trait_val_tyname(v, smap) + " does not implement trait " + head(traits) + " (required by type parameter " + tpn + " of impl " + tr + " for " + key + ")"))
        else:
            xae_trait_par_chk(head(traits), k, v, smap)
            return xae_trait_sat_chk(v, tpn, tail(traits), tr, key, smap)

# First value of a host map or wrapped nan-map (enumerating its keys), or the unbound sentinel when it is empty.
def xae_map_first_val(m):
    ks = map_keys((xae_nan_map_base(m) if al_truthy(xae_nan_map_p(m)) else m))
    if pairp(ks):
        return (xae_nan_map_base(m) if al_truthy(xae_nan_map_p(m)) else m).get(head(ks))
    elif (al_truthy(xae_nan_map_p(m)) and pairp(xae_nan_map_entries(m))):
        return tail(head(xae_nan_map_entries(m)))
    else:
        return xae_unbound_sentinel

# Head element a container-shaped slot is probed through (list car, vec/pvec slot 0, first map value), or the unbound
# sentinel for an empty or mis-shaped container.
def xae_trait_desc_head(kind: str, x):
    if al_eq(kind, sym("list")):
        if pairp(x):
            return head(x)
        else:
            return xae_unbound_sentinel
    elif al_eq(kind, sym("map")):
        if al_truthy(xae_mapp(x)):
            return xae_map_first_val(x)
        else:
            return xae_unbound_sentinel
    elif al_truthy(pvecp(x)):
        return al_vec_get_or(x, 0, xae_unbound_sentinel)
    elif (al_truthy(xae_plain_vec_p(x)) and (al_len(x) > 0)):
        return al_at(x, 0)
    else:
        return xae_unbound_sentinel

# Checks one slot value against its descriptor (see xae-gslot-desc). Directly typed positions (a bare parameter,
# `(? u)`, the car and cdr of `(pair ...)`, tuple slots) are checked in full; a list/vec/pvec/map-valued position
# probes only its head element (O(1) in its length); a later element is checked when dispatch reaches it.
def xae_trait_desc_chk(x, d, names, trss, tr: str, key: str, smap) -> bool:
    if (numberp(d) and (d >= 0)):
        return xae_trait_sat_chk(x, nth(d, names), nth(d, trss), tr, key, smap)
    elif (not pairp(d)):
        return True
    elif al_eq(head(d), sym("opt")):
        if (x is None):
            return True
        else:
            return xae_trait_desc_chk(x, tail(d), names, trss, tr, key, smap)
    elif al_eq(head(d), sym("pair")):
        if pairp(x):
            return (
                xae_trait_desc_chk(tail(x), tail(tail(d)), names, trss, tr, key, smap)
                if al_truthy(xae_trait_desc_chk(head(x), head(tail(d)), names, trss, tr, key, smap))
                else None
            )
        else:
            return True
    elif al_eq(head(d), sym("tup")):
        if al_truthy(xae_plain_vec_p(x)):
            return xae_trait_tup_chk(x, 0, tail(d), names, trss, tr, key, smap)
        else:
            return True
    else:
        h = xae_trait_desc_head(head(d), x)
        if al_eq(h, xae_unbound_sentinel):
            return True
        else:
            return xae_trait_desc_chk(h, tail(d), names, trss, tr, key, smap)

# Checks the slots of a tuple value against per-position descriptors.
def xae_trait_tup_chk(x, i: int, ds, names, trss, tr: str, key: str, smap) -> bool:
    if ((not pairp(ds)) or (i >= al_len(x))):
        return True
    else:
        return (
            xae_trait_tup_chk(x, al_wrap((i + 1)), tail(ds), names, trss, tr, key, smap)
            if al_truthy(xae_trait_desc_chk(al_at(x, i), head(ds), names, trss, tr, key, smap))
            else None
        )

# Checks the field slots of a generic struct/ADT instance from slot i against their descriptors.
def xae_trait_slots_chk(v, descs, i: int, names, trss, tr: str, key: str, smap) -> bool:
    if ((not pairp(descs)) or (i >= al_len(v))):
        return True
    else:
        return (
            xae_trait_slots_chk(v, tail(descs), al_wrap((i + 1)), names, trss, tr, key, smap)
            if al_truthy(xae_trait_desc_chk(al_at(v, i), head(descs), names, trss, tr, key, smap))
            else None
        )

# Element-constraint check of a generic struct or ADT value through its `__gslots:` descriptors.
def xae_trait_user_par_chk(v, key: str, names, trss, tr: str, smap) -> bool:
    gs = smap.get(string_to_symbol(("__gslots:" + key)))
    if ((gs is None) or (not al_truthy(xae_plain_vec_p(v))) or (al_len(v) < 1)):
        return True
    elif al_eq(al_at(gs, 0), sym("struct")):
        return xae_trait_slots_chk(v, al_at(gs, 1), 1, names, trss, tr, key, smap)
    else:
        tg = al_at(v, 0)
        dt = smap.get(string_to_symbol(("__dtype:" + key)))
        if (numberp(tg) and
            (not f64p(tg)) and
            pairp(dt) and
            (tg >= head(dt)) and
            (tg < (head(dt) + tail(dt)))):
            return xae_trait_slots_chk(v, nth((tg - head(dt)), al_at(gs, 1)), 1, names, trss, tr, key, smap)
        else:
            return True

# Validates, for one value a trait dispatches through impl `key`, the element constraints of that impl and of the
# impls the trait's supertraits select for the same value (so a `(Ord (list e))` call also meets the constraints of
# the `(Eq (list e))` impl its supertrait needs). Wave-T11 rule: each dispatch to a parameterized impl checks the
# values in directly typed positions in full and only the first element of each list, vector, pvec or map-valued
# position (recursively through nested parameterized impls), so the check is O(1) in container length; any later
# element of the wrong type is rejected when a trait method is dispatched on it. An empty container is vacuously valid.
def xae_trait_par_chk(tr: str, key: str, v, smap) -> bool:
    par = smap.get(xae_impl_par_key(tr, key))
    if (par is None):
        True
    else:
        kind = al_at(par, 0)
        names = al_at(par, 1)
        trss = al_at(par, 2)
        if al_equal(kind, "list"):
            xae_trait_desc_chk(v, cons(sym("list"), 0), names, trss, tr, key, smap)
        elif (al_equal(kind, "vec") or al_equal(kind, "pvec")):
            xae_trait_desc_chk(v, cons(sym("vec"), 0), names, trss, tr, key, smap)
        elif al_equal(kind, "?"):
            xae_trait_desc_chk(v, cons(sym("opt"), 0), names, trss, tr, key, smap)
        elif al_equal(kind, "pair"):
            xae_trait_desc_chk(v, cons(sym("pair"), cons(0, 1)), names, trss, tr, key, smap)
        else:
            xae_trait_user_par_chk(v, key, names, trss, tr, smap)
    return xae_trait_super_par_chk(xae_trait_supers_of(tr, smap), v, smap)

# Direct supertraits of a declared trait (nil for an unknown one).
def xae_trait_supers_of(tr: str, smap):
    trec = xae_lookup_trait(tr, smap)
    if (vecp(trec) and (al_len(trec) >= 4)):
        return al_at(trec, 3)
    else:
        return None

# Runs the element-constraint check of the impl each supertrait selects for the value (a missing supertrait impl is
# reported by the end-of-program supertrait audit instead).
def xae_trait_super_par_chk(sups, v, smap) -> bool:
    if (not pairp(sups)):
        return True
    else:
        k = xae_trait_resolve_val(head(sups), v, smap)
        if (k is None):
            True
        else:
            xae_trait_par_chk(head(sups), k, v, smap)
        return xae_trait_super_par_chk(tail(sups), v, smap)

# Concrete type one trait method parameter demands at a dispatched call, or "" when the evaluator cannot compare
# it against a runtime value: the trait's own type parameter resolves to the impl target, a bare primitive or
# declared struct/data name stands for itself, and anything else (container, fn type, alias) is left to the
# ordinary parameter guard.
def xae_trait_param_want(pty, tp: str, ty: str, smap) -> str:
    if ((not symbolp(pty)) or (pty is None)):
        return ""
    else:
        nm = string_downcase(str(pty))
        if al_equal(nm, tp):
            return ty
        elif (not (xae_lookup_alias(nm, smap) is None)):
            return ""
        elif al_truthy(xae_impl_target_ok_p(nm, smap)):
            return nm
        else:
            return ""

# Rejects an argument whose runtime type cannot stand where the trait signature demands at a dispatched call: one
# argument picks the impl, every comparable parameter must then fit the instantiated signature, and every
# argument at the impl's own type is checked against a parameterized impl's element constraints.
def xae_trait_chk_arg_loop(ps, args, tp: str, ty: str, tr: str, m: str, i: int, smap) -> bool:
    if ((not pairp(ps)) or (not pairp(args))):
        return True
    else:
        p = head(ps)
        v = head(args)
        want = (xae_trait_param_want(head(tail(p)), tp, ty, smap) if (pairp(p) and pairp(tail(p))) else "")
        if al_equal(want, ""):
            return xae_trait_chk_arg_loop(tail(ps), tail(args), tp, ty, tr, m, al_wrap((i + 1)), smap)
        elif (not al_truthy(xae_trait_val_fits_p(v, want, smap))):
            return xae_raise(("Type error: argument " + str(i) + " of trait method " + m + " expects " + want + " but got " + xae_trait_val_tyname(v, smap)))
        else:
            if al_equal(want, ty):
                xae_trait_par_chk(tr, ty, v, smap)
            else:
                True
            return xae_trait_chk_arg_loop(tail(ps), tail(args), tp, ty, tr, m, al_wrap((i + 1)), smap)

# Gives a dispatched trait-method call the typechecker's argument-type diagnostic instead of the generic
# parameter guard, so `alien-eval` rejects a mixed-type call with the same message the compiler emits.
# Fast argument-type check reusing pre-fetched `trec` to skip redundant trait table interning.
def xae_trait_chk_arg_tys_trec(trec, tr: str, m: str, ty: str, arg_vals, smap) -> bool:
    if (trec is None):
        return True
    else:
        rec = xae_trait_method_rec(al_at(trec, 2), m)
        if (rec is None):
            return True
        else:
            return xae_trait_chk_arg_loop(al_at(rec, 1), arg_vals, al_at(trec, 1), ty, tr, m, 1, smap)

# Checks dispatched trait-method arguments against the trait signature, delegating to `xae-trait-chk-arg-tys-trec`.
def xae_trait_chk_arg_tys(tr: str, m: str, ty: str, arg_vals, smap) -> bool:
    return xae_trait_chk_arg_tys_trec(xae_lookup_trait(tr, smap), tr, m, ty, arg_vals, smap)

# Wraps a trait method in a dispatcher descriptor closure with pre-interned trait registry key and method symbol.
def xae_make_trait_disp(tr: str, m: str, self: int, ar: int) -> XaeCallable:
    desc = [sym("xae-trait-disp"), tr, m, self, ar, xae_trait_key(tr), string_to_symbol(m)]
    return (lambda : desc)

# Validates the `(Name a)` header of a trait declaration, returning (values lowercase-name tparam).
def xae_parse_trait_hdr(hdr, smap):
    if ((not pairp(hdr)) or
        (not al_truthy(xae_proper_list_p(hdr))) or
        (not symbolp(head(hdr))) or
        (head(hdr) is None)):
        return xae_raise("Trait error: expected (trait (Name a) (method ((x a) ...) -> T) ...)")
    else:
        raw = str(head(hdr))
        _sp = xae_t15_chk_no_lead_space(raw)
        low = string_downcase(raw)
        one = (
            al_bool(al_num_eq(xae_proper_list_len_loop(hdr, 0), 2)) and
            (symbolp(head(tail(hdr))) and al_bool((not (head(tail(hdr)) is None))))
        )
        tplow = (string_downcase(str(head(tail(hdr)))) if al_truthy(one) else "")
        if (not al_truthy(one)):
            return xae_raise(("Trait error: trait " + low + " expects exactly 1 type parameter"))
        elif al_truthy(xae_sym_bang_p(head(tail(hdr)))):
            return xae_raise(("Trait error: effect parameters are not supported in the header of trait " + low))
        elif al_truthy(xae_known_type_sym_p(head(tail(hdr)))):
            return xae_raise(("Trait error: invalid type parameter " + tplow + " in trait " + low))
        elif (al_truthy(xae_sym_bang_p(head(hdr))) or
            al_truthy(xae_user_type_name_clash_p(string_to_symbol(xae_base_name(low)))) or
            al_truthy(xae_t15_kw_sym_p(xae_base_name(low))) or
            (not al_truthy(xae_qual_name_ok_p(low)))):
            return xae_raise(("Trait error: invalid trait name " + low))
        elif (not (xae_lookup_trait(low, smap) is None)):
            return xae_raise(("Trait error: duplicate trait " + low))
        elif ((not (smap.get(string_to_symbol(("__stype:" + low))) is None)) or
            (not (smap.get(string_to_symbol(("__dtype:" + low))) is None)) or
            (not (xae_lookup_alias(low, smap) is None))):
            return xae_raise(("Trait error: trait " + low + " conflicts with an existing type"))
        else:
            return (low, tplow)

# Index of the first parameter declared with the trait's own type parameter (the dispatch position), or -1.
def xae_trait_self_idx(ps, tp: str, i: int) -> int:
    if (not pairp(ps)):
        return -1
    elif (pairp(head(ps)) and
        pairp(tail(head(ps))) and
        symbolp(head(tail(head(ps)))) and
        (not (head(tail(head(ps))) is None)) and
        al_equal(string_downcase(str(head(tail(head(ps))))), tp)):
        return i
    else:
        return xae_trait_self_idx(tail(ps), tp, al_wrap((i + 1)))

# Validates every `(name type)` entry of a trait method signature inside the trait's type-parameter scope.
def xae_trait_chk_params(ps, mlow: str, tname: str, smap, tpset):
    if (ps is None):
        return True
    elif (not pairp(ps)):
        return xae_raise(("Trait error: malformed parameter list of method " + mlow + " in trait " + tname))
    else:
        p = head(ps)
        if ((not pairp(p)) or
            (not al_num_eq(xae_proper_list_len_loop(p, 0), 2)) or
            (not symbolp(head(p))) or
            (head(p) is None)):
            return xae_raise(("Trait error: method " + mlow + " of trait " + tname + " requires typed parameters ((x a) ...)"))
        else:
            xae_validate_and_expand_ret_type(head(tail(p)), smap, tpset, {})
            return xae_trait_chk_params(tail(ps), mlow, tname, smap, tpset)

# Tests whether a datum is a capability clause: a `!cap` symbol or a list headed by one.
def xae_trait_cap_form_p(x) -> bool:
    return al_or(xae_sym_bang_p(x), lambda: (xae_sym_bang_p(head(x)) if pairp(x) else None))

# Validates the `(requires e)` / `(ensures e)` / `(decreases e ...)` clauses that may follow a trait method's return
# type and effect clause, with the compiler's diagnostic for anything else.
def xae_trait_chk_contracts(cs, mlow: str, tname: str) -> bool:
    if (not pairp(cs)):
        return True
    elif (pairp(head(cs)) and
        al_truthy(xae_proper_list_p(head(cs))) and
        symbolp(head(head(cs))) and
        pairp(tail(head(cs))) and
        al_truthy((
            lambda h:
                (al_equal(h, "requires") or (al_equal(h, "ensures") or al_equal(h, "decreases")))
        )(string_downcase(str(head(head(cs))))))):
        return xae_trait_chk_contracts(tail(cs), mlow, tname)
    else:
        return xae_raise(("Trait error: method " + mlow + " of trait " + tname + " has a malformed effect clause"))

# Parses one `(m ((x a) ...) -> T [!eff] [contracts ...])` trait method signature into
# #(name params ret eff self-idx arity contracts), rejecting duplicates, names another trait already owns, and
# signatures with no dispatchable parameter. Refined parameters and returns are kept at their base types with their
# predicates moved into the contracts every impl inherits (`xae-t12-trait-sig`).
def xae_parse_trait_method(msig, tname: str, tp: str, seen, smap):
    n = xae_proper_list_len_loop(msig, 0)
    if ((not pairp(msig)) or (not symbolp(head(msig))) or (head(msig) is None)):
        return xae_raise(("Trait error: malformed method signature in trait " + tname))
    else:
        mraw = str(head(msig))
        mlow = string_downcase(mraw)
        params = (head(tail(msig)) if (n >= 2) else None)
        arrow = (nth(2, msig) if (n >= 3) else None)
        ret = (nth(3, msig) if (n >= 4) else None)
        tail_2 = (tail(tail(tail(tail(msig)))) if (n >= 4) else None)
        has_eff = (xae_trait_cap_form_p(head(tail_2)) if pairp(tail_2) else None)
        eff = (head(tail_2) if al_truthy(has_eff) else None)
        ctrs = (tail(tail_2) if al_truthy(has_eff) else tail_2)
        tpset = xae_tparam_set([tp], {})
        owner = xae_trait_of_method(mlow, smap)
        if (al_num_eq(al_len(mraw), 0) or
            (not al_truthy(xae_qual_name_ok_p(mlow))) or
            al_truthy(xae_sym_bang_p(head(msig)))):
            return xae_raise(("Trait error: invalid method name " + mlow + " in trait " + tname))
        elif (mlow in seen):
            return xae_raise(("Trait error: duplicate method " + mlow + " in trait " + tname))
        elif (not (owner is None)):
            return xae_raise(("Trait error: method " + mlow + " of trait " + tname + " collides with trait " + owner))
        elif ((n < 4) or (not symbolp(arrow)) or (not al_equal(string_downcase(str(arrow)), "->"))):
            return xae_raise(("Trait error: method " + mlow + " of trait " + tname + " must declare a return type"))
        elif (xae_proper_list_len_loop(params, 0) < 1):
            return xae_raise(("Trait error: method " + mlow + " of trait " + tname + " requires at least 1 parameter"))
        elif al_truthy(xae_params_bind_result_p(params)):
            return xae_raise(("Trait error: method " + mlow + " of trait " + tname + " may not name a parameter result (result names the return value in contracts)"))
        else:
            _rn = xae_chk_reserved_name(string_to_symbol(mlow))
            _ct = xae_trait_chk_contracts(ctrs, mlow, tname)
            _ef = xae_t18b_chk_method_eff(eff, {}, mlow, tname)
            _uq = xae_trait_chk_unique(params, ret, mlow, tname)
            _pc = xae_trait_chk_params(params, mlow, tname, smap, tpset)
            _rt = xae_validate_and_expand_ret_type(head(xae_split_ret_refinement(ret, smap, tpset)), smap, tpset, {})
            self = xae_trait_self_idx(params, tp, 0)
            if (self < 0):
                return xae_raise(("Trait error: method " + mlow + " of trait " + tname + " must take a parameter of type " + tp))
            else:
                ds = xae_t12_trait_sig(params, ret, ctrs, smap, tpset)
                return [mlow, al_at(ds, 0), al_at(ds, 1), eff, self, xae_proper_list_len_loop(params, 0), al_at(ds, 2)]

# Splits the leading `(requires e)` / `(ensures e)` / `(decreases e ...)` clauses off a default method's body.
def xae_trait_split_ctrs(xs, acc):
    if (pairp(xs) and
        pairp(head(xs)) and
        symbolp(head(head(xs))) and
        (not (head(head(xs)) is None)) and
        al_truthy((
            lambda h:
                (al_equal(h, "requires") or (al_equal(h, "ensures") or al_equal(h, "decreases")))
        )(string_downcase(str(head(head(xs))))))):
        return xae_trait_split_ctrs(tail(xs), cons(head(xs), acc))
    else:
        return (reverse(acc), xs)

# Parses a Wave-T11 default method `(def m ((x a) ...) -> R [!eff] [contracts ...] body ...)`: its signature gets
# every check a bodyless one gets, its body is validated in the trait's type scope, and the record gains slot 7
# #(effect-clause-list body) that an impl omitting the method inherits. A capability form right after the return
# type is always the effect clause, so `(def m ((x a)) -> i64 !io)` is a default with no body.
def xae_parse_trait_default(dform, tname: str, tp: str, seen, smap):
    if ((xae_proper_list_len_loop(dform, 0) < 3) or
        (not symbolp(head(tail(dform)))) or
        (head(tail(dform)) is None)):
        return xae_raise(("Trait error: default method of trait " + tname + " expects (def <method> ((x a) ...) -> R body ...)"))
    else:
        after = tail(tail(tail(dform)))
        tail_2 = (tail(tail(after)) if (pairp(after) and pairp(tail(after))) else None)
        has_eff = (xae_trait_cap_form_p(head(tail_2)) if pairp(tail_2) else None)
        eff_l = ([head(tail_2)] if al_truthy(has_eff) else None)
        rest = (tail(tail_2) if al_truthy(has_eff) else tail_2)
        ctrs, body = xae_trait_split_ctrs(rest, None)
        sig = append([head(tail(dform)), nth(2, dform)], append(xae_list_head(after, 2), append(eff_l, ctrs)))
        rec = xae_parse_trait_method(sig, tname, tp, seen, smap)
        if (not pairp(body)):
            return xae_raise(("Trait error: default method " + al_at(rec, 0) + " of trait " + tname + " has no body"))
        else:
            _bv = xae_validate_exprs_types(body, smap, xae_tparam_set([tp], {}), {})
            return [
                al_at(rec, 0),
                al_at(rec, 1),
                al_at(rec, 2),
                al_at(rec, 3),
                al_at(rec, 4),
                al_at(rec, 5),
                al_at(rec, 6),
                [eff_l, body]
            ]

# First n elements of a list (fewer when it is shorter).
def xae_list_head(xs, n: int):
    if ((n <= 0) or (not pairp(xs))):
        return None
    else:
        return cons(head(xs), xae_list_head(tail(xs), al_wrap((n - 1))))

# Parses every method signature or default method of a trait declaration in order, threading the duplicate set.
def xae_parse_trait_methods(sigs, tname: str, tp: str, seen, smap, acc):
    if (sigs is None):
        return reverse(acc)
    elif (not pairp(sigs)):
        return xae_raise(("Trait error: malformed method list in trait " + tname))
    else:
        rec = (
            xae_parse_trait_default(head(sigs), tname, tp, seen, smap)
            if (pairp(head(sigs)) and al_truthy(xae_impl_def_head_p(head(head(sigs)))))
            else xae_parse_trait_method(head(sigs), tname, tp, seen, smap)
        )
        return xae_parse_trait_methods(tail(sigs), tname, tp, map_put(seen, al_at(rec, 0), True), smap, cons(rec, acc))

# Registers each method of a newly declared trait: its owning-trait metadata plus a global dispatcher binding.
def xae_trait_register_methods(ms, tname: str, genv):
    if (ms is None):
        return genv
    else:
        rec = head(ms)
        mlow = al_at(rec, 0)
        __th_1 = xae_genv_with_structs(genv, map_put(xae_genv_structs(genv), xae_trait_m_key(mlow), tname))
        __th_2 = xae_env_define_global(
            string_to_symbol(mlow),
            xae_make_trait_disp(tname, mlow, al_at(rec, 4), al_at(rec, 5)),
            __th_1
        )
        return xae_trait_register_methods(tail(ms), tname, __th_2)

# Rejects a trait method that would take over a special form or an existing global binding (a builtin, a
# definition, an FFI import, a struct or ADT helper): its dispatcher would silently replace the binding, the
# capture the compiler refuses with the same diagnostics.
def xae_trait_chk_free(ms, tname: str, genv):
    if (not pairp(ms)):
        return True
    else:
        mlow = al_at(head(ms), 0)
        mbase = xae_base_name(mlow)
        v = al_map_get_or(xae_genv_bindings(genv), string_to_symbol(mlow), xae_unbound_sentinel)
        bv = al_map_get_or(xae_genv_bindings(genv), string_to_symbol(mbase), xae_unbound_sentinel)
        if (al_truthy(xae_mac_reserved_p(mbase)) or
            (al_truthy(functionp(bv)) and
                (not al_eq(bv, xae_unbound_sentinel)) and
                al_eq(al_at(bv(), 0), sym("xae-builtin"))) or
            (al_truthy(functionp(v)) and
                (not al_eq(v, xae_unbound_sentinel)) and
                al_eq(al_at(v(), 0), sym("xae-builtin")))):
            return xae_raise(("Trait error: method " + mlow + " of trait " + tname + " may not take the name of a builtin, special form or keyword"))
        elif (not al_eq(v, xae_unbound_sentinel)):
            return xae_raise(("Trait error: method " + mlow + " of trait " + tname + " collides with the definition of " + mlow + " in this unit"))
        else:
            return xae_trait_chk_free(tail(ms), tname, genv)

# Fails closed when a trait method is not owned by the module declaring the trait: module flattening qualifies
# every method of a trait declared inside `(module m ...)` with that module, so a method naming another one
# could only come from a forged flattened form.
def xae_trait_chk_method_mods(ms, tname: str) -> bool:
    if (not pairp(ms)):
        return True
    elif al_equal(xae_name_mod(al_at(head(ms), 0)), xae_name_mod(tname)):
        return xae_trait_chk_method_mods(tail(ms), tname)
    else:
        return xae_raise(("Trait error: method " + al_at(head(ms), 0) + " of trait " + tname + " is not owned by the module declaring the trait"))

# Recognizes the `:super` keyword that introduces a trait's supertrait clause.
def xae_super_kw_p(x) -> bool:
    return (symbolp(x) and (al_bool((not (x is None))) and al_equal(string_downcase(str(x)), ":super")))

# Method items of a trait body with its leading `:super <spec>` clause removed.
def xae_trait_body_items(xs):
    if (pairp(xs) and al_truthy(xae_super_kw_p(head(xs)))):
        if pairp(tail(xs)):
            return tail(tail(xs))
        else:
            return None
    else:
        return xs

# Name symbol one trait body item declares: a signature's head, an associated type `(:type Name ...)`,
# or a default `(def m ...)`'s method name, or nil.
def xae_trait_item_head(m):
    if (not pairp(m)):
        return None
    elif (symbolp(head(m)) and
        (not (head(m) is None)) and
        al_equal(string_downcase(str(head(m))), ":type") and
        pairp(tail(m)) and
        symbolp(head(tail(m))) and
        (not (head(tail(m)) is None))):
        return head(tail(m))
    elif (al_truthy(xae_impl_def_head_p(head(m))) and
        pairp(tail(m)) and
        symbolp(head(tail(m))) and
        (not (head(tail(m)) is None))):
        return head(tail(m))
    elif symbolp(head(m)):
        return head(m)
    else:
        return None

# Normalizes a `:super` spec, either one `(Eq a)` or a list `((Eq a) (Show a))`, into its list of entries.
def xae_super_spec_entries(spec):
    if (pairp(spec) and symbolp(head(spec)) and (not (head(spec) is None))):
        return [spec]
    elif (pairp(spec) and al_truthy(xae_proper_list_p(spec))):
        return spec
    else:
        return None

# Validates each `(Name a)` supertrait entry (applied to the trait's own type parameter, no repeats) and returns the
# lowercase supertrait names in declaration order.
def xae_parse_super_entries(es, tname: str, tp: str, seen, acc):
    if (not pairp(es)):
        return reverse(acc)
    else:
        e = head(es)
        if (not (pairp(e) and
            al_num_eq(xae_proper_list_len_loop(e, 0), 2) and
            symbolp(head(e)) and
            (not (head(e) is None)) and
            symbolp(head(tail(e))) and
            (not (head(tail(e)) is None)))):
            return xae_raise(("Trait error: malformed supertrait " + xae_format_sexp(e) + " in trait " + tname + " (expected (Super " + tp + "))"))
        else:
            sn = string_downcase(str(head(e)))
            if (not al_equal(string_downcase(str(head(tail(e)))), tp)):
                return xae_raise(("Trait error: supertrait " + sn + " of trait " + tname + " must be applied to type parameter " + tp))
            elif (sn in seen):
                return xae_raise(("Trait error: duplicate supertrait " + sn + " in trait " + tname))
            else:
                return xae_parse_super_entries(tail(es), tname, tp, map_put(seen, sn, True), cons(sn, acc))

# Splits a trait body into (values supertrait-names method-items), parsing its optional leading `:super` clause.
def xae_trait_split_super(body, tname: str, tp: str):
    if (pairp(body) and al_truthy(xae_super_kw_p(head(body)))):
        if (not pairp(tail(body))):
            return xae_raise(("Trait error: :super of trait " + tname + " names no supertrait"))
        else:
            es = xae_super_spec_entries(head(tail(body)))
            if (es is None):
                return xae_raise(("Trait error: malformed :super clause in trait " + tname))
            else:
                return (xae_parse_super_entries(es, tname, tp, {}, None), tail(tail(body)))
    else:
        return (None, body)

# Rejects a supertrait naming the trait itself or a trait that is not declared. Declared traits form an acyclic
# graph (each is registered after its supertraits), so a longer cycle is caught by xae-trait-order before any
# trait runs and can only reach here as an undeclared name.
def xae_trait_chk_supers(sups, tname: str, smap) -> bool:
    if (not pairp(sups)):
        return True
    elif al_equal(head(sups), tname):
        return xae_raise(("Trait error: supertrait cycle: " + tname + " -> " + tname))
    elif (xae_lookup_trait(head(sups), smap) is None):
        return xae_raise(("Trait error: unknown supertrait " + head(sups) + " of trait " + tname))
    else:
        return xae_trait_chk_supers(tail(sups), tname, smap)

# Audits every default method body of a newly registered trait for trait calls on its type parameter: the trait
# itself and its transitive supertraits are granted, any other trait's method is the unconstrained-call error.
def xae_trait_chk_defaults(ms, tname: str, tp: str, sups, smap) -> bool:
    if (not pairp(ms)):
        return True
    elif ((al_len(head(ms)) >= 8) and vecp(al_at(head(ms), 7))):
        xae_tcall_chk_body(al_at(al_at(head(ms), 7), 1), al_at(head(ms), 1), xae_tparam_set([tp], {}), [cons(tp, cons(tname, sups))], smap)
        return xae_trait_chk_defaults(tail(ms), tname, tp, sups, smap)
    else:
        return xae_trait_chk_defaults(tail(ms), tname, tp, sups, smap)

# Evaluates a `(trait (Name a) [:super spec] (m ((x a) ...) -> T) (def d ((x a) ...) -> T body) ...)` declaration,
# registering the trait record #(name tparam methods supertraits), its method signatures and default bodies, and
# one dispatcher per method. A trait with supertraits may declare no methods of its own.
def xae_eval_trait(args, genv):
    if ((not pairp(args)) or (not al_truthy(xae_proper_list_p(args)))):
        return xae_raise("Trait error: expected (trait (Name a) (method ((x a) ...) -> T) ...)")
    elif al_truthy(xae_t18b_trait_has_eff_p(args)):
        return xae_t18b_eval_trait(args, genv)
    elif al_truthy(xae_t15_trait_needs_mp_p(args)):
        return xae_t15_eval_trait(args, genv)
    else:
        smap = xae_genv_structs(genv)
        tname, tp = xae_parse_trait_hdr(head(args), smap)
        sups, items = xae_trait_split_super(tail(args), tname, tp)
        if ((not pairp(items)) and (sups is None)):
            return xae_raise(("Trait error: trait " + tname + " declares no methods"))
        else:
            _sp = xae_trait_chk_supers(sups, tname, smap)
            ms = xae_parse_trait_methods(items, tname, tp, {}, smap, None)
            _mm = xae_trait_chk_method_mods(ms, tname)
            _fr = xae_trait_chk_free(ms, tname, genv)
            g1 = xae_genv_with_structs(
                genv,
                map_put(map_put(smap, sym("__xat_any_trait"), True), xae_trait_key(tname), [tname, tp, ms, sups])
            )
            g2 = xae_trait_register_methods(ms, tname, g1)
            _dc = xae_trait_chk_defaults(ms, tname, tp, sups, xae_genv_structs(g2))
            return (string_to_symbol(tname), g2)

# Substitutes a trait's type parameter with the impl's concrete type inside a surface type expression.
def xae_subst_tparam(texpr, tp: str, tysym):
    if (symbolp(texpr) and (not (texpr is None)) and al_equal(string_downcase(str(texpr)), tp)):
        return tysym
    elif pairp(texpr):
        return cons(xae_subst_tparam(head(texpr), tp, tysym), xae_subst_tparam(tail(texpr), tp, tysym))
    else:
        return texpr

# Flattens a capability specification into the list of effect names it mentions.
def xae_eff_names(c0, acc):
    if (c0 is None):
        return acc
    elif symbolp(c0):
        return cons(string_downcase(str(c0)), acc)
    elif pairp(c0):
        return xae_eff_names(tail(c0), xae_eff_names(head(c0), acc))
    else:
        return acc

# Membership test over flattened effect names.
def xae_eff_member_p(e: str, xs) -> bool:
    if (not pairp(xs)):
        return None
    elif al_equal(e, head(xs)):
        return True
    else:
        return xae_eff_member_p(e, tail(xs))

# Containment test over flattened effect names.
def xae_eff_subset_p(as_, bs) -> bool:
    if (not pairp(as_)):
        return True
    elif (not al_truthy(xae_eff_member_p(head(as_), bs))):
        return None
    else:
        return xae_eff_subset_p(tail(as_), bs)

# Compares two capability specifications as sets, so declaration order never decides agreement.
def xae_eff_same_p(a, b) -> bool:
    xs = xae_eff_names(a, None)
    ys = xae_eff_names(b, None)
    return (xae_eff_subset_p(ys, xs) if al_truthy(xae_eff_subset_p(xs, ys)) else None)

# Effect set of a capability specification or effect type argument: its effect names in source order with `!pure`
# (no effect) dropped, so `!pure`, `()` and an absent clause all denote the empty set.
def xae_eff_set(c0):
    return xae_eff_drop_pure(reverse(xae_eff_names(c0, None)), None)

# Removes `!pure` from a flattened effect-name list.
def xae_eff_drop_pure(xs, acc):
    if (not pairp(xs)):
        return reverse(acc)
    elif al_equal(head(xs), "!pure"):
        return xae_eff_drop_pure(tail(xs), acc)
    else:
        return xae_eff_drop_pure(tail(xs), cons(head(xs), acc))

# Wave-T11 covariant effects: whether effect argument `a` (a value's) performs no effect outside `b` (the expected
# position's).
def xae_eff_sub_spec_p(a, b) -> bool:
    return xae_eff_subset_p(xae_eff_set(a), xae_eff_set(b))

# Case-insensitive structural identity of two type expressions (the pre-T11 impl signature comparison).
def xae_ty_same_p(a, b) -> bool:
    return al_equal(string_downcase(xae_format_sexp(a)), string_downcase(xae_format_sexp(b)))

# Pairwise xae-ty-flows-p over two type-argument lists of equal length.
def xae_ty_list_flows_p(xs, ys, smap) -> bool:
    if ((xs is None) and (ys is None)):
        return True
    elif (pairp(xs) and pairp(ys)):
        return (
            xae_ty_list_flows_p(tail(xs), tail(ys), smap)
            if al_truthy(xae_ty_flows_p(head(xs), head(ys), smap))
            else None
        )
    else:
        return None

# Registry key of the per-type-parameter variance list of a struct or data type ('co for an effect parameter that
# occurs only in positive positions of its fields, 'inv otherwise; value type parameters are always 'inv).
def xae_evar_key(nm: str) -> str:
    return string_to_symbol(("__eff_var:" + nm))

# Type-argument lists of one constructor under its variance list `vl`: an effect argument at a 'co position may widen
# (subset), any other effect argument and every value type argument must match exactly.
def xae_ty_args_flows_p(xs, ys, vl) -> bool:
    if ((xs is None) and (ys is None)):
        return True
    elif (pairp(xs) and pairp(ys)):
        return (
            xae_ty_args_flows_p(tail(xs), tail(ys), (tail(vl) if pairp(vl) else None))
            if al_truthy((
                (
                    xae_eff_sub_spec_p(head(xs), head(ys))
                    if (pairp(vl) and al_eq(head(vl), sym("co")))
                    else (
                        xae_eff_sub_spec_p(head(ys), head(xs))
                        if al_truthy(xae_eff_sub_spec_p(head(xs), head(ys)))
                        else None
                    )
                )
                if (al_truthy(xae_eff_arg_shape_p(head(xs))) and al_truthy(xae_eff_arg_shape_p(head(ys))))
                else xae_ty_same_p(head(xs), head(ys))
            ))
            else None
        )
    else:
        return None

# Flow check of `(fn (A ...) R [eff])` bodies: parameters are contravariant, the result covariant, and the effect
# clause covariant (an absent clause is the empty effect set).
def xae_fn_ty_flows_p(sa, da, smap) -> bool:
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
                                            xae_eff_sub_spec_p((head(tail(tail(sa))) if pairp(tail(tail(sa))) else None), (head(tail(tail(da))) if pairp(tail(tail(da))) else None))
                                            if al_truthy(xae_ty_flows_p(head(tail(sa)), head(tail(da)), smap))
                                            else None
                                        )
                                        if al_truthy(xae_ty_list_flows_p(head(da), head(sa), smap))
                                        else None
                                    )
                                    if (xae_proper_list_len_loop(da, 0) <= 3)
                                    else None
                                )
                                if (xae_proper_list_len_loop(sa, 0) <= 3)
                                else None
                            )
                            if ((head(da) is None) or pairp(head(da)))
                            else None
                        )
                        if ((head(sa) is None) or pairp(head(sa)))
                        else None
                    )
                    if pairp(tail(da))
                    else None
                )
                if pairp(tail(sa))
                else None
            )
            if pairp(da)
            else None
        )
        if pairp(sa)
        else None
    )

# Wave-T11 covariant `!e`: whether a value of type `src` may flow where type `dst` is expected. Types agree by
# case-insensitive structure except that an effect argument may widen (src's effect set a subset of dst's) only at a
# position the declared type's variance marks 'co (its effect parameter occurs only positively, xae-evar-of), and a
# fn type is contravariant in its parameters and covariant in its result and effects; every other effect argument
# and every value type argument stays invariant. A narrower effect set flows into a wider position, never the reverse.
def xae_ty_flows_p(src, dst, smap) -> bool:
    if (pairp(src) and
        pairp(dst) and
        symbolp(head(src)) and
        symbolp(head(dst)) and
        (not (head(src) is None)) and
        (not (head(dst) is None)) and
        al_truthy(xae_proper_list_p(src)) and
        al_truthy(xae_proper_list_p(dst)) and
        al_equal(string_downcase(str(head(src))), string_downcase(str(head(dst))))):
        h = string_downcase(str(head(src)))
        if (al_equal(h, "fn") or al_equal(h, "function")):
            return xae_fn_ty_flows_p(tail(src), tail(dst), smap)
        else:
            return xae_ty_args_flows_p(tail(src), tail(dst), smap.get(xae_evar_key(h)))
    else:
        return xae_ty_same_p(src, dst)

# Union of two effect sets as an effect argument: `!pure` when empty, the single effect, or the effect list.
def xae_eff_union_arg(a, b):
    xs = xae_pt_dedup(append(xae_eff_set(a), xae_eff_set(b)), None)
    if (xs is None):
        return sym("!pure")
    elif (tail(xs) is None):
        return string_to_symbol(head(xs))
    else:
        return xae_syms_of(xs, None)

# Interns a list of effect-name strings as symbols.
def xae_syms_of(xs, acc):
    if (not pairp(xs)):
        return reverse(acc)
    else:
        return xae_syms_of(tail(xs), cons(string_to_symbol(head(xs)), acc))

# Joins the type arguments of one constructor under its variance list: effect arguments at 'co positions union
# their sets, every other argument must be identical (equal effect sets for an invariant effect argument);
# returns the marker 'xae-no-join when one argument pair has no join.
def xae_ty_list_join(xs, ys, vl, acc):
    if ((xs is None) and (ys is None)):
        return reverse(acc)
    elif (pairp(xs) and pairp(ys)):
        co = (pairp(vl) and al_eq(head(vl), sym("co")))
        j = ((
            xae_eff_union_arg(head(xs), head(ys))
            if (al_truthy(co) or
                (al_truthy(xae_eff_sub_spec_p(head(xs), head(ys))) and
                    al_truthy(xae_eff_sub_spec_p(head(ys), head(xs)))))
            else sym("xae-no-join")
        ) if (al_truthy(xae_eff_arg_shape_p(head(xs))) and al_truthy(xae_eff_arg_shape_p(head(ys)))) else (head(xs) if al_truthy(xae_ty_same_p(head(xs), head(ys))) else sym("xae-no-join")))
        if al_eq(j, sym("xae-no-join")):
            return j
        else:
            return xae_ty_list_join(tail(xs), tail(ys), (tail(vl) if pairp(vl) else None), cons(j, acc))
    else:
        return sym("xae-no-join")

# Wave-T11 join of two effect-parameterized types under covariant `!e`: effect arguments of a shared constructor
# join to the union of their effect sets where the constructor's variance allows it ('co), value type arguments must
# agree (invariant), and anything else (fn types included) joins only when identical. Returns 'xae-no-join when the
# types have no join.
def xae_ty_join(a, b, smap):
    if al_truthy(xae_ty_same_p(a, b)):
        return a
    elif (pairp(a) and
        pairp(b) and
        symbolp(head(a)) and
        symbolp(head(b)) and
        (not (head(a) is None)) and
        (not (head(b) is None)) and
        al_truthy(xae_proper_list_p(a)) and
        al_truthy(xae_proper_list_p(b)) and
        al_equal(string_downcase(str(head(a))), string_downcase(str(head(b)))) and
        (not al_truthy((lambda h: (al_equal(h, "fn") or al_equal(h, "function")))(string_downcase(str(head(a))))))):
        js = xae_ty_list_join(tail(a), tail(b), smap.get(xae_evar_key(string_downcase(str(head(a))))), None)
        if al_eq(js, sym("xae-no-join")):
            return js
        else:
            return cons(head(a), js)
    else:
        return sym("xae-no-join")

# Combines a recorded polarity (0 none, 1 positive, 2 negative, 3 both) with a new occurrence.
def xae_evar_pol_or(old: int, pol: int) -> int:
    if (al_num_eq(old, 0) or al_num_eq(old, pol)):
        return pol
    else:
        return 3

# Opposite polarity of a contravariant position (both stays both).
def xae_evar_flip(pol: int) -> int:
    if al_num_eq(pol, 1):
        return 2
    elif al_num_eq(pol, 2):
        return 1
    else:
        return 3

# Records one occurrence of an effect symbol at a polarity when it is one of the declaration's effect parameters.
def xae_evar_mark(x, pol: int, effps, acc):
    low = string_downcase(str(x))
    if (low in effps):
        return map_put(acc, low, xae_evar_pol_or(al_map_get_or(acc, low, 0), pol))
    else:
        return acc

# Walks a list of type expressions at one polarity.
def xae_evar_walk_l(ts, pol: int, effps, self: str, smap, acc):
    if (not pairp(ts)):
        return acc
    else:
        return xae_evar_walk_l(tail(ts), pol, effps, self, smap, xae_evar_walk(head(ts), pol, effps, self, smap, acc))

# Walks the arguments of a user type application: an effect argument at a 'co position of that type keeps the
# polarity (the declaration being registered, `self`, is assumed covariant: positivity is then checked by its own
# fields), any other effect argument and every value argument occur both ways (invariant).
def xae_evar_walk_args(as_, vl, pol: int, effps, self: str, isself: bool, smap, acc):
    if (not pairp(as_)):
        return acc
    else:
        p = (
            pol
            if (al_truthy(xae_eff_arg_shape_p(head(as_))) and
                (al_truthy(isself) or (pairp(vl) and al_eq(head(vl), sym("co")))))
            else 3
        )
        return xae_evar_walk_args(tail(as_), (tail(vl) if pairp(vl) else None), pol, effps, self, isself, smap, xae_evar_walk(head(as_), p, effps, self, smap, acc))

# Polarity walk of one alias-expanded field type for effect-parameter variance: fn parameters are negative, a fn
# result and effect clause keep the polarity, the mutable vec/map containers are invariant, the other builtin
# constructors keep it, and user type arguments follow that type's own variance.
def xae_evar_walk(ty, pol: int, effps, self: str, smap, acc):
    if al_truthy(xae_sym_bang_p(ty)):
        return xae_evar_mark(ty, pol, effps, acc)
    elif (not pairp(ty)):
        return acc
    elif (not al_truthy(xae_proper_list_p(ty))):
        return acc
    elif al_truthy(xae_eff_arg_shape_p(ty)):
        return xae_evar_walk_l(ty, pol, effps, self, smap, acc)
    elif (not (symbolp(head(ty)) and (not (head(ty) is None)))):
        return xae_evar_walk_l(ty, 3, effps, self, smap, acc)
    else:
        h = xae_unbang_type_str(head(ty))
        as_ = tail(ty)
        if (al_equal(h, "fn") or al_equal(h, "function")):
            a1 = xae_evar_walk_l((head(as_) if (pairp(as_) and pairp(head(as_))) else None), xae_evar_flip(pol), effps, self, smap, acc)
            a2 = (
                xae_evar_walk(head(tail(as_)), pol, effps, self, smap, a1)
                if (pairp(as_) and pairp(tail(as_)))
                else a1
            )
            if (pairp(as_) and pairp(tail(as_)) and pairp(tail(tail(as_)))):
                return xae_evar_walk(head(tail(tail(as_))), pol, effps, self, smap, a2)
            else:
                return a2
        elif (al_equal(h, "vec") or al_equal(h, "map")):
            return xae_evar_walk_l(as_, 3, effps, self, smap, acc)
        elif al_truthy(xae_builtin_type_ctor_p(h)):
            return xae_evar_walk_l(as_, pol, effps, self, smap, acc)
        else:
            return xae_evar_walk_args(as_, smap.get(xae_evar_key(h)), pol, effps, self, al_equal(h, self), smap, acc)

# Variance list of a declaration's type parameters from the polarities recorded for its effect parameters.
def xae_evar_list(tparams, pols, acc):
    if (not pairp(tparams)):
        return reverse(acc)
    else:
        return xae_evar_list(tail(tparams), pols, cons(
            (
                sym("co")
                if ((al_len(head(tparams)) > 0) and
                    al_num_eq(al_at(head(tparams), 0), 33) and
                    (al_map_get_or(pols, head(tparams), 0) <= 1))
                else sym("inv")
            ),
            acc
        ))

# Registers the variance of a struct/data declaration's effect parameters (nothing for one without any): an effect
# parameter is covariant only when every occurrence in the alias-expanded field types is positive, and invariant as
# soon as one occurrence is negative (a fn parameter) or under a mutable container (conservative, never inferred
# partially).
def xae_evar_register(smap, nm: str, tparams, ftypes):
    effps = xae_evar_effps(tparams, {})
    if al_num_eq(al_len(effps), 0):
        return smap
    else:
        pols = xae_evar_walk_l(xae_evar_expand(ftypes, smap, xae_tparam_set(tparams, {}), None), 1, effps, nm, smap, {})
        return map_put(smap, xae_evar_key(nm), xae_evar_list(tparams, pols, None))

# The `!`-prefixed effect parameters of a declaration header as a set.
def xae_evar_effps(tparams, acc):
    if (not pairp(tparams)):
        return acc
    elif ((al_len(head(tparams)) > 0) and al_num_eq(al_at(head(tparams), 0), 33)):
        return xae_evar_effps(tail(tparams), map_put(acc, head(tparams), True))
    else:
        return xae_evar_effps(tail(tparams), acc)

# Alias-expands each field type so an alias such as `(Cb !e)` contributes its fn type's polarities.
def xae_evar_expand(ts, smap, tpset, acc):
    if (not pairp(ts)):
        return reverse(acc)
    else:
        return xae_evar_expand(tail(ts), smap, tpset, cons(xae_expand_type(head(ts), smap, tpset, {}, {}), acc))

# Declared field types of a struct's or variant's raw field list (untyped fields contribute nothing).
def xae_field_types(fields, acc):
    if (not pairp(fields)):
        return acc
    else:
        return xae_field_types(tail(fields), (
            cons(head(tail(head(fields))), acc)
            if (pairp(head(fields)) and pairp(tail(head(fields))))
            else acc
        ))

# Declared field types of every variant of a data declaration.
def xae_variant_field_types(vs, acc):
    if (not pairp(vs)):
        return acc
    else:
        return xae_variant_field_types(tail(vs), (xae_field_types(tail(head(vs)), acc) if pairp(head(vs)) else acc))

# Reads back the optional capability specification xae-split-defun-cap consumes, without validating it twice.
def xae_defun_cap_spec(rest):
    if (pairp(rest) and pairp(tail(rest))):
        c0 = head(rest)
        if (al_truthy(xae_sym_bang_p(c0)) or (pairp(c0) and al_truthy(xae_sym_bang_p(head(c0))))):
            return c0
        else:
            return None
    else:
        return None

# Tests whether a surface type expression mentions a `!` uniqueness annotation anywhere inside it. Any `!` type in a
# type position (`!io` or `!vec` as a whole type, a `(!vec T)` head) counts, as in the compiler; only an effect
# argument of a user-declared type (`(Router !io)`, `(Router (!io !fs))`) and a fn effect clause are not annotations.
def xae_type_has_unique_p(texpr) -> bool:
    if al_truthy(xae_sym_bang_p(texpr)):
        return True
    elif (not pairp(texpr)):
        return None
    elif (not al_truthy(xae_proper_list_p(texpr))):
        return al_or(xae_type_has_unique_p(head(texpr)), lambda: xae_type_has_unique_p(tail(texpr)))
    elif al_truthy(xae_sym_bang_p(head(texpr))):
        return True
    elif al_truthy(xae_t18b_dyn_form_p(texpr)):
        return xae_t18b_dyn_has_unique_p(texpr)
    elif (symbolp(head(texpr)) and
        (not (head(texpr) is None)) and
        al_truthy((lambda h: (al_equal(h, "fn") or al_equal(h, "function")))(string_downcase(str(head(texpr)))))):
        return al_or(
            xae_type_list_has_unique_p((head(tail(texpr)) if pairp(tail(texpr)) else None), None),
            lambda: (
                (xae_type_has_unique_p(head(tail(tail(texpr)))) if pairp(tail(tail(texpr))) else None)
                if pairp(tail(texpr))
                else None
            )
        )
    elif (symbolp(head(texpr)) and
        (not (head(texpr) is None)) and
        (not al_truthy(xae_builtin_type_ctor_p(string_downcase(str(head(texpr))))))):
        return xae_type_list_has_unique_p(tail(texpr), True)
    else:
        return xae_type_list_has_unique_p(texpr, None)

# Tests whether any `(name type)` entry of a signature parameter list has a uniqueness annotation in its type (a
# malformed entry is checked as a whole, as before).
def xae_params_have_unique_p(ps) -> bool:
    if (not pairp(ps)):
        return xae_type_has_unique_p(ps)
    elif (pairp(head(ps)) and symbolp(head(head(ps))) and pairp(tail(head(ps)))):
        return al_or(xae_type_has_unique_p(tail(head(ps))), lambda: xae_params_have_unique_p(tail(ps)))
    else:
        return al_or(xae_type_has_unique_p(head(ps)), lambda: xae_params_have_unique_p(tail(ps)))

# Element walk of xae-type-has-unique-p; with `eff-ok` an effect-argument element (a user type's `!e` slot) is skipped.
def xae_type_list_has_unique_p(xs, eff_ok: bool) -> bool:
    if (not pairp(xs)):
        return xae_type_has_unique_p(xs)
    elif (al_truthy(eff_ok) and al_truthy(xae_eff_arg_shape_p(head(xs)))):
        return xae_type_list_has_unique_p(tail(xs), eff_ok)
    elif al_truthy(xae_type_has_unique_p(head(xs))):
        return True
    else:
        return xae_type_list_has_unique_p(tail(xs), eff_ok)

# Rejects a uniqueness annotation in a trait method signature: a trait method is dispatched, so no impl could
# honour the affine ownership transfer the annotation promises.
def xae_trait_chk_unique(params, ret, mlow: str, tname: str) -> bool:
    if (al_truthy(xae_params_have_unique_p(params)) or al_truthy(xae_type_has_unique_p(ret))):
        return xae_raise(("Trait error: uniqueness annotation ! is not supported in the signature of method " + mlow + " of trait " + tname))
    else:
        return True

# Recognizes the def spellings accepted for an impl method clause.
def xae_impl_def_head_p(hd) -> bool:
    return (
        (
            (
                lambda s:
                    (
                        al_equal(s, "def") or
                        (al_equal(s, "def-") or (al_equal(s, "defun") or al_equal(s, "defun-local")))
                    )
            )(string_downcase(str(hd)))
            if (not (hd is None))
            else None
        )
        if symbolp(hd)
        else None
    )

# Rejects an impl method whose parameter count differs from the trait signature.
def xae_impl_chk_arity(params, rec, mlow: str, tname: str, ty: str):
    n = xae_proper_list_len_loop(params, 0)
    if al_num_eq(n, al_at(rec, 5)):
        return True
    else:
        return xae_raise(("Impl error: method " + mlow + " of trait " + tname + " for " + ty + " has the wrong parameter count (takes " + str(n) + ", trait declares " + str(al_at(rec, 5)) + ")"))

# Tests whether every list in a worklist of type annotation trees is proper: the alias expander walks nested lists
# with car/cdr, so an unvalidated annotation holding a dotted pair anywhere must not reach it.
def xae_type_tree_proper_p(stk) -> bool:
    if (not pairp(stk)):
        return True
    elif (not pairp(head(stk))):
        return xae_type_tree_proper_p(tail(stk))
    elif (xae_proper_list_len_loop(head(stk), 0) < 0):
        return None
    else:
        return xae_type_tree_proper_p(append(head(stk), tail(stk)))

# Recognizes a `(struct X)` reference, the spelling alias expansion writes for a struct type.
def xae_struct_ref_type_p(ty) -> bool:
    return (
        pairp(ty) and
        (
            symbolp(head(ty)) and
            (
                al_bool((not (head(ty) is None))) and
                (
                    al_equal(string_downcase(str(head(ty))), "struct") and
                    (
                        pairp(tail(ty)) and
                        (
                            al_bool((tail(tail(ty)) is None)) and
                            (symbolp(head(tail(ty))) and al_bool((not (head(tail(ty)) is None))))
                        )
                    )
                )
            )
        )
    )

# Replaces every `(struct X)` reference inside a type expression with `X`, as the compiler's xa-tr-unstruct does
# before it compares signature types (a dotted tail is kept as it is).
def xae_type_unstruct(ty):
    if al_truthy(xae_struct_ref_type_p(ty)):
        return head(tail(ty))
    elif pairp(ty):
        return xae_type_unstruct_list(ty, None)
    else:
        return ty

# Spine walk of xae-type-unstruct over the elements of one type expression.
def xae_type_unstruct_list(xs, acc):
    if pairp(xs):
        return xae_type_unstruct_list(tail(xs), cons(xae_type_unstruct(head(xs)), acc))
    else:
        return xae_rev_onto(acc, xs)

# Alias-expanded, struct-unwrapped and refinement-stripped form of one side of an impl signature check, the type the
# compiler's xa-tr-exp-ty gives it after desugaring refinements into contracts, with record fields in canonical key
# order (records are field-order insensitive). A malformed annotation comes back unexpanded (the expander leaves it
# to validation). The variables of `tpset` (a parameterized impl's own) shadow aliases of the same name, as in the
# compiler.
def xae_impl_sig_type(texpr, smap, tpset):
    return xae_t15_canon_ty(xae_t12_unrefine(xae_type_unstruct(xae_expand_type(texpr, smap, tpset, {}, {})), smap))

# Rejects an impl parameter or return type that is not the trait signature type with the type parameter bound
# to the impl's concrete type. Both sides are compared as the compiler's xa-tr-ty-key compares them, by the
# case-insensitive structure of their alias-expanded, struct-unwrapped forms: aliases and `(struct X)` spellings
# agree, while a different type and a malformed one (`(fn i64 str)`, `(fn i64)`, `(list Bogus 1 2)`, `(1 2)`, an
# annotation holding a dotted pair) never equal the validated trait type and are the compiler's mismatch, reported
# before any later parameter validation. An alias arity error in the annotation is raised by the expansion, as
# in the compiler. `pre` names the offending position and `verb` carries the compiler's wording for it. Wave-T11
# makes positively occurring effect arguments covariant: an impl return may narrow the trait's effects and an impl
# parameter may widen them (xae-ty-flows-p), so only the unsound direction is the mismatch. As in the compiler, the
# trait type is alias-expanded with its own parameter shadowing aliases before the target is substituted, and the
# impl's variables `btp` shadow aliases on the impl side.
def xae_impl_chk_type(actual, expected, pre: str, verb: str, tname: str, ty: str, tp: str, tysym, smap, is_ret: bool, btp):
    want = xae_impl_sig_type(xae_subst_tparam(xae_expand_type(
        xae_t15r_strip_refine(expected, smap, map_put({}, tp, True)),
        smap,
        map_put({}, tp, True),
        {},
        {}
    ), tp, tysym), smap, btp)
    if (al_truthy(xae_type_tree_proper_p([actual])) and
        al_truthy((
            lambda got:
                (xae_ty_flows_p(got, want, smap) if al_truthy(is_ret) else xae_ty_flows_p(want, got, smap))
        )(xae_impl_sig_type(xae_t15r_strip_refine(actual, smap, btp), smap, btp)))):
        return True
    else:
        return xae_raise(("Impl error: " + pre + " of trait " + tname + " for " + ty + " " + verb + " " + xae_format_sexp(want) + ", got " + xae_format_sexp(actual)))

# Checks each parameter type of an impl method against the substituted trait signature in declaration order.
# A `(name type pred)` entry is an inline parameter refinement (Wave-T11): its type is checked here and the
# predicate becomes a `requires` of the lowered method, exactly as it does on a plain typed `def`.
def xae_impl_chk_param_types(ps, sigs, mlow: str, tname: str, ty: str, tp: str, tysym, smap, btp):
    if ((not pairp(ps)) or (not pairp(sigs))):
        return True
    elif ((not pairp(head(ps))) or
        (not al_truthy((
            lambda pn:
                (al_bool(al_num_eq(pn, 2)) or (al_bool(al_num_eq(pn, 3)) and pairp(nth(2, head(ps)))))
        )(xae_proper_list_len_loop(head(ps), 0)))) or
        (not symbolp(head(head(ps)))) or
        (head(head(ps)) is None)):
        return xae_raise(("Impl error: method " + mlow + " of trait " + tname + " for " + ty + " requires typed parameters"))
    else:
        xae_impl_chk_type(head(tail(head(ps))), head(tail(head(sigs))), ("parameter " + string_downcase(str(head(head(ps)))) + " of method " + mlow), "must have type", tname, ty, tp, tysym, smap, None, btp)
        return xae_impl_chk_param_types(tail(ps), tail(sigs), mlow, tname, ty, tp, tysym, smap, btp)

# Tests whether a parameter list binds the name `result`, the name contracts give the return value: a trait or impl
# method parameter so named would be read by every `ensures` clause instead of the return value.
def xae_params_bind_result_p(ps) -> bool:
    if (not pairp(ps)):
        return None
    elif (symbolp(head(ps)) and
        (not (head(ps) is None)) and
        al_equal(string_downcase(str(head(ps))), "result")):
        return True
    elif (pairp(head(ps)) and
        symbolp(head(head(ps))) and
        (not (head(head(ps)) is None)) and
        al_equal(string_downcase(str(head(head(ps)))), "result")):
        return True
    else:
        return xae_params_bind_result_p(tail(ps))

# Positional `let` bindings carrying a trait method's parameters onto one impl's: `(x n)` binds the trait's name
# `x` to the impl parameter `n` in the same slot. Slots whose names agree, and `result`, need no binding.
def xae_trait_ctr_binds(tps, ips, acc):
    if ((not pairp(tps)) or (not pairp(ips))):
        return reverse(acc)
    else:
        tq = head(tps)
        iq = head(ips)
        tn = (head(tq) if (pairp(tq) and symbolp(head(tq)) and (not (head(tq) is None))) else None)
        in_ = (head(iq) if (pairp(iq) and symbolp(head(iq)) and (not (head(iq) is None))) else None)
        return xae_trait_ctr_binds(tail(tps), tail(ips), (
            acc
            if ((tn is None) or
                (in_ is None) or
                al_equal(string_downcase(str(tn)), string_downcase(str(in_))) or
                al_equal(string_downcase(str(tn)), "result"))
            else cons([tn, in_], acc)
        ))

# Wraps each contract predicate in the `let` of `binds` (when there is any).
def xae_trait_wrap_preds(ps, binds, acc):
    if (not pairp(ps)):
        return reverse(acc)
    else:
        return xae_trait_wrap_preds(tail(ps), binds, cons((head(ps) if (binds is None) else [sym("let"), binds, head(ps)]), acc))

# The predicates of every `requires` (kind "requires") or `ensures` clause of a trait method, in order, each in
# scope of the trait's parameter names bound to the impl's: capture-free by construction, the meaning the
# compiler and alien-lean's capture-avoiding substitution give the same contract.
def xae_trait_ctr_preds(cs, kind: str, binds, acc):
    if (not pairp(cs)):
        return reverse(acc)
    elif (pairp(head(cs)) and
        symbolp(head(head(cs))) and
        al_equal(string_downcase(str(head(head(cs)))), kind)):
        return xae_trait_ctr_preds(tail(cs), kind, binds, xae_rev_append(xae_trait_wrap_preds(tail(head(cs)), binds, None), acc))
    else:
        return xae_trait_ctr_preds(tail(cs), kind, binds, acc)

# Rejects an impl whose return does not carry exactly the signature predicate of the trait method's return, as the
# compiler's signature check does: a plain two-element `-> (T pred)` predicate is part of a method signature, never
# carried onto an impl, so an impl declared `-> T` was accepted with the trait's predicate silently dropped, and an impl
# declared `-> (i64 (> result 0))` against a trait's `-> i64` or `-> Even` was accepted though every compiled build
# refuses it. A refinement (`-> Even`, `-> (i64 r (> r 0))`) is an `ensures`, never part of the signature. The trait's
# return is read in the trait's own type scope, where its parameter `a` never names a refined alias `A`.
def xae_impl_chk_ret_pred(rawret, tret, mlow: str, tname: str, ty: str, tp: str, tysym, smap, btp):
    if al_equal(xae_t12_sig_pred(rawret, smap, btp), xae_t12_sig_pred(tret, smap, map_put(btp, tp, True))):
        return True
    else:
        return xae_raise(("Impl error: method " + mlow + " of trait " + tname + " for " + ty + " must return " + xae_format_sexp(xae_subst_tparam(tret, tp, tysym)) + ", got " + xae_format_sexp(rawret)))

# The predicate a `->` return keeps in a method signature: that of the plain two-element Wave-T11 `(T pred)` shape,
# nil for a refinement the compiler carries as an `ensures` instead (`xae-t12-trait-ret`) and for any other return.
def xae_t12_sig_pred(rawret, smap, tpset):
    if (xae_t12_trait_ret(rawret, smap, tpset) is None):
        return tail(xae_split_ret_refinement_tp(rawret, smap, tpset))
    else:
        return None

# Rejects an impl method parameter named like a function the trait's carried `requires` / `ensures` clauses call, or
# like any other free name they read, with the compiler's diagnostic (`xa-tr-chk-ctr-capture`): the clauses run inside
# the impl, where that parameter shadows the name, so a trait method refined with `Even` (or written `(requires (even-p
# y))` or `(requires (funcall even-p y))`) reached an impl parameter `even-p` instead. A trait parameter's name is
# exempt: the carried clause rebinds it to the impl argument in its slot.
def xae_trait_chk_ctr_capture(cs, tps, ips, mlow: str, tname: str, ty: str, smap):
    tset = xae_t12_fv_add_names(tps, {})
    iset = xae_t12_fv_add_names(ips, {})
    hit = xae_trait_capture_hit(cs, tset, iset, smap, None)
    vhit = (xae_trait_capture_hit(cs, tset, iset, smap, True) if (hit is None) else None)
    if ((hit is None) and (vhit is None)):
        return True
    else:
        return xae_raise(("Impl error: a contract of method " + mlow + " of trait " + tname + " carried onto its impl for " + ty + (" references " if (hit is None) else " calls ") + (vhit if (hit is None) else hit) + ", which an impl parameter of the same name shadows there; rename that parameter"))

# First function name a `requires` / `ensures` clause of `cs` calls (or, with `refs`, first free name it calls or reads)
# that `iset` binds and `tset` does not, or nil.
def xae_trait_capture_hit(cs, tset, iset, smap, refs: bool):
    if (not pairp(cs)):
        return None
    elif (pairp(head(cs)) and
        symbolp(head(head(cs))) and
        (not (head(head(cs)) is None)) and
        al_truthy((
            lambda h:
                (al_equal(h, "requires") or al_equal(h, "ensures"))
        )(string_downcase(str(head(head(cs))))))):
        ns = (
            xae_t12_free_refs(tail(head(cs)), smap, {})
            if al_truthy(refs)
            else xae_t12_hy_heads(tail(head(cs)), smap, {})
        )
        hit = xae_trait_capture_key(map_keys(ns), tset, iset)
        if (hit is None):
            return xae_trait_capture_hit(tail(cs), tset, iset, smap, refs)
        else:
            return hit
    else:
        return xae_trait_capture_hit(tail(cs), tset, iset, smap, refs)

# First key of `ks` that `iset` binds and `tset` does not, or nil.
def xae_trait_capture_key(ks, tset, iset):
    if (not pairp(ks)):
        return None
    elif ((head(ks) in iset) and (not (head(ks) in tset))):
        return head(ks)
    else:
        return xae_trait_capture_key(tail(ks), tset, iset)

# Builds the closure of one `(def m ((x T) ...) -> R body ...)` impl clause after checking it against the trait
# signature, giving it the same runtime parameter and return guards an ordinary typed def gets. `btp` is the type
# scope of a parameterized impl's type parameters (and a default body's trait parameter). Its declared effects must
# equal the trait method's as a set (compiler parity; covariance applies to effect type arguments only). Its own
# `requires`/`ensures`/`decreases` clauses are split off like a def's, and the trait's contracts (renamed onto the
# impl's parameters) precede them, so `--check-contracts` checks an impl exactly as the compiler does.
def xae_impl_build_method(dform, rec, tname: str, ty: str, tysym, tp: str, btp, genv):
    n = xae_proper_list_len_loop(dform, 0)
    if ((n < 4) or (not al_truthy(xae_impl_def_head_p(head(dform))))):
        return xae_raise(("Impl error: impl of trait " + tname + " for " + ty + " expects (def <method> ((x T) ...) -> R body ...)"))
    else:
        hdr = head(tail(dform))
        params = nth(2, dform)
        after = tail(tail(tail(dform)))
        mlow = al_at(rec, 0)
        if ((not symbolp(hdr)) or (hdr is None)):
            return xae_raise(("Impl error: impl method of trait " + tname + " for " + ty + " must have a plain name"))
        elif (not al_equal(xae_base_name(string_downcase(str(hdr))), xae_base_name(mlow))):
            return xae_raise(("Impl error: expected method " + mlow + " of trait " + tname))
        elif al_truthy(xae_params_bind_result_p(params)):
            return xae_raise(("Impl error: method " + mlow + " of trait " + tname + " for " + ty + " may not name a parameter result (result names the return value in contracts)"))
        elif (not (pairp(after) and
            symbolp(head(after)) and
            al_equal(string_downcase(str(head(after))), "->") and
            pairp(tail(after)) and
            pairp(tail(tail(after))))):
            return xae_raise(("Impl error: method " + mlow + " of trait " + tname + " for " + ty + " requires a -> return type and a body"))
        else:
            smap = xae_genv_structs(genv)
            rawret = head(tail(after))
            rpair = xae_split_ret_refinement(rawret, smap, btp)
            ret = head(rpair)
            rpred = tail(rpair)
            rem = xae_split_defun_cap(tail(tail(after)), {})
            cinfo = xae_split_contracts_loop(rem, None, None, None)
            body = al_at(cinfo, 3)
            binds = xae_trait_ctr_binds(al_at(rec, 1), params, None)
            tctrs = (al_at(rec, 6) if (al_len(rec) >= 7) else None)
            _cc = xae_trait_chk_ctr_capture(tctrs, al_at(rec, 1), params, mlow, tname, ty, smap)
            treqs = xae_trait_ctr_preds(tctrs, "requires", binds, None)
            tens = xae_trait_ctr_preds(tctrs, "ensures", binds, None)
            _ar = xae_impl_chk_arity(params, rec, mlow, tname, ty)
            _pt = xae_impl_chk_param_types(params, al_at(rec, 1), mlow, tname, ty, tp, tysym, smap, btp)
            _rt = xae_impl_chk_type(ret, head(xae_split_ret_refinement(al_at(rec, 2), smap, btp)), ("method " + mlow), "must return", tname, ty, tp, tysym, smap, True, btp)
            _r2 = xae_impl_chk_ret_pred(rawret, al_at(rec, 2), mlow, tname, ty, tp, tysym, smap, btp)
            _ec = (
                True
                if al_truthy(xae_eff_same_p(xae_defun_cap_spec(tail(tail(after))), al_at(rec, 3)))
                else xae_raise(("Impl error: method " + mlow + " of trait " + tname + " for " + ty + " declares effects that differ from the trait"))
            )
            pinfo = xae_parse_params_with_reqs(params, "impl method", smap, btp, {})
            _rv = (
                xae_raise(("Impl error: method " + mlow + " of trait " + tname + " cannot take &rest parameters"))
                if (al_at(pinfo, 2) >= 0)
                else True
            )
            reqs = append(al_at(pinfo, 1), append(treqs, al_at(cinfo, 0)))
            ens = append(tens, append(al_at(cinfo, 1), (None if (rpred is None) else [rpred])))
            decs = al_at(cinfo, 2)
            _bv = xae_validate_exprs_types(body, smap, btp, {})
            _qv = xae_validate_exprs_types(reqs, smap, btp, {})
            _ev = xae_validate_exprs_types(ens, smap, btp, {})
            _dv = xae_validate_exprs_types(decs, smap, btp, {})
            sh0 = xae_xat_shadow_params(params, {}, btp, smap)
            _au = xae_xat_audit_def_parts(body, reqs, ens, decs, sh0, xae_xat_decl_tyname(ret, btp, smap), smap, None)
            return xae_make_clo_trc(
                al_at(pinfo, 0),
                body,
                (None if al_num_eq(al_len(btp), 0) else [cons(sym("__xa_tscope"), cons(btp, {}))]),
                genv,
                mlow,
                reqs,
                ens,
                decs,
                xae_opt_pts(xae_params_ptypes(params, btp, smap)),
                xae_ret_marker(ret, btp, smap),
                -1,
                xae_caps_spec_mask(xae_defun_cap_spec(tail(tail(after))), {}, True)
            )

# Builds the method-name set of an impl and defines each method closure in the global binding map, rejecting
# unknown method names and duplicate definitions.
def xae_impl_methods_loop(dfs, trec, tname: str, ty: str, tysym, tp: str, btp, genv, acc):
    if (dfs is None):
        return (acc, genv)
    elif (not pairp(dfs)):
        return xae_raise(("Impl error: malformed impl of trait " + tname + " for " + ty))
    else:
        dform = head(dfs)
        mraw = (
            string_downcase(str(head(tail(dform))))
            if (pairp(dform) and
                pairp(tail(dform)) and
                symbolp(head(tail(dform))) and
                (not (head(tail(dform)) is None)))
            else ""
        )
        rec = (None if al_equal(mraw, "") else xae_trait_method_rec(al_at(trec, 2), mraw))
        mnm = (mraw if (rec is None) else al_at(rec, 0))
        if al_equal(mraw, ""):
            return xae_raise(("Impl error: malformed method clause in impl of trait " + tname + " for " + ty))
        elif (rec is None):
            return xae_raise(("Impl error: trait " + tname + " has no method " + mraw))
        elif (string_to_symbol(mnm) in acc):
            return xae_raise(("Impl error: duplicate method " + mnm + " in impl of trait " + tname + " for " + ty))
        else:
            clo = xae_impl_build_method(dform, rec, tname, ty, tysym, tp, btp, genv)
            return xae_impl_methods_loop(tail(dfs), trec, tname, ty, tysym, tp, btp, xae_env_define_global(
                string_to_symbol(xae_xat_impl_name(tname, ty, mnm)),
                clo,
                xae_env_define_global(xae_impl_fn_sym(tname, ty, mnm), clo, genv)
            ), map_put(acc, string_to_symbol(mnm), True))

# Substitutes the trait's type parameter inside the type of every `(name type)` parameter (never inside a name).
def xae_subst_param_types(ps, tp: str, tysym, acc):
    if (not pairp(ps)):
        return reverse(acc)
    else:
        p = head(ps)
        return xae_subst_param_types(tail(ps), tp, tysym, cons(
            (
                cons(head(p), cons(xae_subst_tparam(head(tail(p)), tp, tysym), tail(tail(p))))
                if (pairp(p) and pairp(tail(p)))
                else p
            ),
            acc
        ))

# The impl clause a trait's default method stands for at one impl: `(def m <params> -> <ret> [eff] body ...)` with
# the trait's type parameter bound to the impl target in its signature.
def xae_trait_default_form(rec, tp: str, tysym):
    dflt = al_at(rec, 7)
    return append(
        [
            sym("def"),
            string_to_symbol(al_at(rec, 0)),
            xae_subst_param_types(al_at(rec, 1), tp, tysym, None),
            sym("->"),
            xae_subst_tparam(al_at(rec, 2), tp, tysym)
        ],
        append(al_at(dflt, 0), al_at(dflt, 1))
    )

# Inherits every default method an impl omits: each is built as the impl's own clause (same checks, guards and
# published names), and a method the impl defines overrides its default.
def xae_impl_fill_defaults(ms, tname: str, ty: str, tysym, tp: str, btp, genv, tbl):
    if (not pairp(ms)):
        return (tbl, genv)
    else:
        rec = head(ms)
        mnm = al_at(rec, 0)
        if ((string_to_symbol(mnm) in tbl) or (al_len(rec) < 8) or (not vecp(al_at(rec, 7)))):
            return xae_impl_fill_defaults(tail(ms), tname, ty, tysym, tp, btp, genv, tbl)
        else:
            clo = xae_impl_build_method(xae_t21n_default_form(rec, tp, tysym, tname, ty, xae_genv_structs(genv)), rec, tname, ty, tysym, tp, map_put(btp, tp, True), genv)
            return xae_impl_fill_defaults(tail(ms), tname, ty, tysym, tp, btp, xae_env_define_global(
                string_to_symbol(xae_xat_impl_name(tname, ty, mnm)),
                clo,
                xae_env_define_global(xae_impl_fn_sym(tname, ty, mnm), clo, genv)
            ), map_put(tbl, string_to_symbol(mnm), True))

# True when every method of a trait carries a default body, so an impl block may define none of them.
def xae_trait_all_default_p(ms) -> bool:
    if (not pairp(ms)):
        return True
    elif ((al_len(head(ms)) >= 8) and vecp(al_at(head(ms), 7))):
        return xae_trait_all_default_p(tail(ms))
    else:
        return None

# Rejects an impl whose target lacks an impl of a direct supertrait (each supertrait impl is itself checked against
# its own supertraits, so the whole chain holds).
def xae_impl_chk_supers(sups, tname: str, ty: str, smap) -> bool:
    if (not pairp(sups)):
        return True
    elif (xae_trait_resolve_name(head(sups), ty, smap) is None):
        return xae_raise(("Impl error: impl of trait " + tname + " for " + ty + " requires an impl of supertrait " + head(sups) + " for " + ty))
    else:
        return xae_impl_chk_supers(tail(sups), tname, ty, smap)

# Records an impl whose supertraits must have impls once every top-level impl is registered (impls are evaluated in
# source order, so the check is deferred to xae-impl-chk-pending and declaration order never matters).
def xae_impl_defer_supers(sups, tname: str, ty: str, smap):
    if (not pairp(sups)):
        return smap
    else:
        return map_put(smap, sym("__xat_pending_sup"), cons([tname, ty, sups], al_map_get_or(smap, sym("__xat_pending_sup"), None)))

# End-of-load supertrait audit over every deferred impl, in source order.
def xae_impl_chk_pending(ps, smap) -> bool:
    if (not pairp(ps)):
        return True
    else:
        xae_impl_chk_supers(al_at(head(ps), 2), al_at(head(ps), 0), al_at(head(ps), 1), smap)
        return xae_impl_chk_pending(tail(ps), smap)

# Picks elements from `xs` at 0-based indices `idxs` in order for index-mapped supertrait obligations.
# local
def xae_t15_pick_idxs(xs, idxs, acc):
    if (not pairp(idxs)):
        return reverse(acc)
    else:
        return xae_t15_pick_idxs(xs, tail(idxs), cons(xae_list_nth(xs, head(idxs)), acc))

# True when `want` is in `trs` or in the transitive supertraits of any trait in `trs`.
# local
def xae_t15_traits_cover_p(trs, want: str, smap, depth: int) -> bool:
    if ((not pairp(trs)) or (depth > 16)):
        return None
    elif al_equal(head(trs), want):
        return True
    else:
        trec = xae_lookup_trait(head(trs), smap)
        sups = (al_at(trec, 3) if ((not (trec is None)) and (al_len(trec) >= 4)) else None)
        if al_truthy(xae_t15_traits_cover_p(sups, want, smap, al_wrap((depth + 1)))):
            return True
        else:
            return xae_t15_traits_cover_p(tail(trs), want, smap, depth)

# Expands non-variable type aliases on a single target expression while leaving impl variables intact.
# local
def xae_t15_expand_req_ty(ty, tpset, smap):
    if (symbolp(ty) and (not (ty is None)) and (string_downcase(str(ty)) in tpset)):
        return ty
    else:
        return xae_expand_type(ty, smap, tpset, {}, {})

# Expands non-variable elements across a target tuple.
# local
def xae_t15_expand_req_tuple(xs, tpset, smap, acc):
    if (not pairp(xs)):
        return reverse(acc)
    else:
        return xae_t15_expand_req_tuple(tail(xs), tpset, smap, cons(xae_t15_expand_req_ty(head(xs), tpset, smap), acc))

# True when every element of `xs` is a concrete symbol not in `tpset`.
# local
def xae_t15_all_conc_syms_p(xs, tpset) -> bool:
    if (not pairp(xs)):
        return True
    elif (symbolp(head(xs)) and
        (not (head(xs) is None)) and
        (not (string_downcase(str(head(xs))) in tpset))):
        return xae_t15_all_conc_syms_p(tail(xs), tpset)
    else:
        return None

# Binds constructor pattern variables `vars` to argument types `args` in `sub`.
# local
def xae_t15_bind_pat_vars(vars, args, sub):
    if ((not pairp(vars)) or (not pairp(args))):
        return sub
    else:
        return xae_t15_bind_pat_vars(tail(vars), tail(args), map_put(sub, head(vars), head(args)))

# Matches a registered impl pattern tuple `epats` against `req`, returning `(values ok sub)`.
# local
def xae_t15_match_epats(epats, req, tpset, smap, sub):
    if ((epats is None) and (req is None)):
        return (True, sub)
    elif ((epats is None) or (req is None)):
        return (None, sub)
    else:
        pat = head(epats)
        k = al_at(pat, 0)
        a = xae_t15_expand_req_ty(head(req), tpset, smap)
        if al_eq(k, sym("var")):
            return xae_t15_match_epats(tail(epats), tail(req), tpset, smap, map_put(sub, al_at(pat, 1), a))
        elif al_eq(k, sym("conc")):
            if (symbolp(a) and
                (not (a is None)) and
                (not (string_downcase(str(a)) in tpset)) and
                al_equal(string_downcase(str(a)), al_at(pat, 1))):
                return xae_t15_match_epats(tail(epats), tail(req), tpset, smap, sub)
            else:
                return (None, sub)
        elif al_eq(k, sym("ctor")):
            if (pairp(a) and
                al_truthy(xae_proper_list_p(a)) and
                symbolp(head(a)) and
                (not (head(a) is None)) and
                al_equal(string_downcase(str(head(a))), al_at(pat, 1)) and
                al_num_eq(xae_proper_list_len_loop(tail(a), 0), xae_proper_list_len_loop(al_at(pat, 2), 0))):
                return xae_t15_match_epats(tail(epats), tail(req), tpset, smap, xae_t15_bind_pat_vars(al_at(pat, 2), tail(a), sub))
            else:
                return (None, sub)
        else:
            return (None, sub)

# Checks every trait in `trs` is entailed for single type `ty` under `tpset`/`cns`.
# local
def xae_t15_entail_ty_traits_p(trs, ty, tpset, cns, smap, depth: int) -> bool:
    if (not pairp(trs)):
        return True
    elif al_truthy(xae_t15_entail_tuple_p(head(trs), [ty], tpset, cns, smap, depth)):
        return xae_t15_entail_ty_traits_p(tail(trs), ty, tpset, cns, smap, depth)
    else:
        return None

# Checks every element constraint `(var tr ...)` of a matched parameterized impl against `sub`.
# local
def xae_t15_entail_cns_p(ecns, sub, tpset, cns, smap, depth: int) -> bool:
    if (not pairp(ecns)):
        return True
    elif al_truthy(xae_t15_entail_ty_traits_p(tail(head(ecns)), sub.get(head(head(ecns))), tpset, cns, smap, depth)):
        return xae_t15_entail_cns_p(tail(ecns), sub, tpset, cns, smap, depth)
    else:
        return None

# Checks Wave-T11 parameterized impl element trait lists against constructor argument types.
# local
def xae_t15_entail_par_args_p(args, traits_list, tpset, cns, smap, depth: int) -> bool:
    if ((not pairp(args)) or (not pairp(traits_list))):
        return True
    elif al_truthy(xae_t15_entail_ty_traits_p(head(traits_list), head(args), tpset, cns, smap, depth)):
        return xae_t15_entail_par_args_p(tail(args), tail(traits_list), tpset, cns, smap, depth)
    else:
        return None

# Searches T15 `__impl_pats` entries for a matching impl whose own element constraints hold under `tpset`/`cns`.
# local
def xae_t15_entail_pats_loop(entries, req, tpset, cns, smap, depth: int) -> bool:
    if (not pairp(entries)):
        return None
    else:
        e = head(entries)
        ok, sub = xae_t15_match_epats(al_at(e, 1), req, tpset, smap, {})
        if (al_truthy(ok) and
            al_truthy(xae_t15_entail_cns_p(al_at(e, 2), sub, tpset, cns, smap, al_wrap((depth + 1))))):
            return True
        else:
            return xae_t15_entail_pats_loop(tail(entries), req, tpset, cns, smap, depth)

# Lowercases concrete symbol elements into a list of strings for tuple-key lookup.
# local
def xae_t15_req_sym_strs(xs, acc):
    if (not pairp(xs)):
        return reverse(acc)
    else:
        return xae_t15_req_sym_strs(tail(xs), cons(string_downcase(str(head(xs))), acc))

# True when target tuple `req` implements trait `tr` under impl variables `tpset` and bounds `cns`.
# local
def xae_t15_entail_tuple_p(tr: str, req, tpset, cns, smap, depth: int) -> bool:
    if ((depth > 16) or (not pairp(req))):
        return None
    elif (tail(req) is None):
        ty = xae_t15_expand_req_ty(head(req), tpset, smap)
        if (symbolp(ty) and (not (ty is None)) and (string_downcase(str(ty)) in tpset)):
            return xae_t15_traits_cover_p(xae_tcon_traits_of(cns, string_downcase(str(ty))), tr, smap, 0)
        elif (symbolp(ty) and (not (ty is None))):
            return (
                True
                if (not (xae_trait_resolve_name(tr, string_downcase(str(ty)), smap) is None))
                else xae_t15_entail_pats_loop(al_map_get_or(smap, string_to_symbol(("__impl_pats:" + tr)), None), [ty], tpset, cns, smap, depth)
            )
        elif (pairp(ty) and
            al_truthy(xae_proper_list_p(ty)) and
            symbolp(head(ty)) and
            (not (head(ty) is None))):
            ctor = string_downcase(str(head(ty)))
            par = smap.get(xae_impl_par_key(tr, ctor))
            if ((not (par is None)) and
                al_num_eq(xae_proper_list_len_loop(al_at(par, 1), 0), xae_proper_list_len_loop(tail(ty), 0)) and
                al_truthy(xae_t15_entail_par_args_p(tail(ty), al_at(par, 2), tpset, cns, smap, al_wrap((depth + 1))))):
                return True
            else:
                return xae_t15_entail_pats_loop(al_map_get_or(smap, string_to_symbol(("__impl_pats:" + tr)), None), [ty], tpset, cns, smap, depth)
        else:
            return None
    else:
        ereq = xae_t15_expand_req_tuple(req, tpset, smap, None)
        return al_or(
            (
                al_bool((not (xae_lookup_impl(tr, xae_t15_tuple_key(xae_t15_req_sym_strs(ereq, None)), smap) is None)))
                if al_truthy(xae_t15_all_conc_syms_p(ereq, tpset))
                else None
            ),
            lambda: xae_t15_entail_pats_loop(al_map_get_or(smap, string_to_symbol(("__impl_pats:" + tr)), None), ereq, tpset, cns, smap, depth)
        )

# Checks all index-mapped supertrait obligations of one Wave-T15 impl.
# local
def xae_t15_chk_pending_supers(smaps, tname: str, targets, tpset, cns, smap) -> bool:
    if (not pairp(smaps)):
        return True
    else:
        sm = head(smaps)
        slow = head(sm)
        req = xae_t15_pick_idxs(targets, tail(sm), None)
        if al_truthy(xae_t15_entail_tuple_p(slow, req, tpset, cns, smap, 0)):
            return xae_t15_chk_pending_supers(tail(smaps), tname, targets, tpset, cns, smap)
        else:
            return xae_raise(
                ("Impl error: " + (
                    ("type " + xae_format_sexp(head(req)))
                    if (tail(req) is None)
                    else ("types " + xae_format_sexp(req))
                ) + " must implement supertrait " + slow + " required by " + tname)
            )

# Checks one associated type's declared trait bounds against the type an impl bound it to.
# local
def xae_t15_chk_one_abound(bnds, anm: str, tname: str, key: str, bty, tpset, cns, smap) -> bool:
    if (not pairp(bnds)):
        return True
    elif al_truthy(xae_t15_entail_tuple_p(head(bnds), [bty], tpset, cns, smap, 0)):
        return xae_t15_chk_one_abound(tail(bnds), anm, tname, key, bty, tpset, cns, smap)
    else:
        return xae_raise(("Impl error: associated type " + anm + " of impl of trait " + tname + " for " + key + " is bound to " + xae_format_sexp(bty) + ", which does not implement its bound " + head(bnds)))

# Checks all declared associated-type bounds for one Wave-T15 impl.
# local
def xae_t15_chk_pending_abounds(assocs, tname: str, key: str, abinds, tpset, cns, smap) -> bool:
    if (not pairp(assocs)):
        return True
    else:
        a = head(assocs)
        anm = al_at(a, 0)
        bnds = al_at(a, 1)
        bty = (abinds.get(anm) if (anm in abinds) else abinds.get(xae_base_name(anm)))
        if (pairp(bnds) and (not (bty is None))):
            xae_t15_chk_one_abound(bnds, anm, tname, key, bty, tpset, cns, smap)
        else:
            True
        return xae_t15_chk_pending_abounds(tail(assocs), tname, key, abinds, tpset, cns, smap)

# End-of-load audit verifying index-mapped supertraits and associated-type bounds for every Wave-T15 impl.
def xae_t15_chk_pending(ps, smap) -> bool:
    if (not pairp(ps)):
        return True
    else:
        p = head(ps)
        tname = al_at(p, 0)
        key = al_at(p, 1)
        targets = al_at(p, 2)
        tpset = al_at(p, 3)
        cns = al_at(p, 4)
        abinds = al_at(p, 5)
        trec = al_at(p, 6)
        smaps = (al_at(trec, 6) if (al_len(trec) >= 7) else None)
        assocs = xae_t15_trec_assocs(trec)
        xae_t15_chk_pending_supers(smaps, tname, targets, tpset, cns, smap)
        xae_t15_chk_pending_abounds(assocs, tname, key, abinds, tpset, cns, smap)
        return xae_t15_chk_pending(tail(ps), smap)

# Shared tail of plain and parameterized impls: method clauses, inherited defaults, completeness, then registration
# of the method table (and of a parameterized impl's element constraints `par`) plus the deferred supertrait audit.
def xae_impl_finish(dfs, trec, tname: str, ty: str, tysym, btp, par, genv):
    smap = xae_genv_structs(genv)
    _nm = (
        xae_raise(("Impl error: impl of trait " + tname + " for " + ty + " defines no methods"))
        if ((not pairp(dfs)) and (not al_truthy(xae_trait_all_default_p(al_at(trec, 2)))))
        else True
    )
    tbl, g1 = xae_impl_methods_loop(dfs, trec, tname, ty, tysym, al_at(trec, 1), btp, genv, {})
    tbl2, g2 = xae_impl_fill_defaults(al_at(trec, 2), tname, ty, tysym, al_at(trec, 1), btp, g1, tbl)
    _cc = xae_impl_chk_complete(al_at(trec, 2), tbl2, tname, ty)
    s2 = xae_impl_defer_supers((al_at(trec, 3) if (al_len(trec) >= 4) else None), tname, ty, map_put(xae_genv_structs(g2), xae_impl_key(tname, ty), tbl2))
    return (string_to_symbol((tname + "/" + ty)), xae_genv_with_structs(g2, (s2 if (par is None) else map_put(s2, xae_impl_par_key(tname, ty), par))))

# Rejects an impl that omits any method the trait declares.
def xae_impl_chk_complete(ms, tbl, tname: str, ty: str):
    if (not pairp(ms)):
        return True
    elif (not (string_to_symbol(al_at(head(ms), 0)) in tbl)):
        return xae_raise(("Impl error: impl of trait " + tname + " for " + ty + " is missing method " + al_at(head(ms), 0)))
    else:
        return xae_impl_chk_complete(tail(ms), tbl, tname, ty)

# Evaluates an `(impl (Trait Type) (def m ...) ...)` declaration: validates the target type, rejects duplicate or
# unknown traits, checks every method against the trait signature, and registers the impl for dispatch. The
# parameterized `(impl ((a Ord) ...) (Trait (Ctor a ...)) ...)` shape is handled by xae-eval-impl-par. A structural
# record target is rejected first, with the compiler's wording, whichever shape the impl has.
def xae_eval_impl(args, genv):
    if al_truthy((xae_t15r_chk_rec_targets(args, xae_genv_structs(genv)), None)[-1]):
        return None
    elif al_truthy(xae_t18b_impl_needs_p(args, xae_genv_structs(genv))):
        return xae_t18b_eval_impl(args, genv)
    elif al_truthy(xae_t15_impl_needs_mp_p(args, xae_genv_structs(genv))):
        return xae_t15_eval_impl(args, genv)
    elif (al_truthy(xae_impl_par_form_p(args)) and
        (not al_truthy(xae_impl_plain_hdr_p(head(args), xae_genv_structs(genv))))):
        return xae_eval_impl_par(args, genv)
    elif ((not pairp(args)) or
        (not al_truthy(xae_proper_list_p(args))) or
        (not pairp(head(args))) or
        (not al_num_eq(xae_proper_list_len_loop(head(args), 0), 2)) or
        (not symbolp(head(head(args)))) or
        (head(head(args)) is None)):
        return xae_raise("Impl error: expected (impl (Trait Type) (def method ((x Type) ...) -> R body ...) ...)")
    else:
        smap = xae_genv_structs(genv)
        tname = string_downcase(str(head(head(args))))
        tysym = head(tail(head(args)))
        tyok = (symbolp(tysym) and al_bool((not (tysym is None))))
        ty = (string_downcase(str(tysym)) if al_truthy(tyok) else "")
        trec = xae_lookup_trait(tname, smap)
        if (trec is None):
            return xae_raise(("Impl error: unknown trait " + tname))
        elif (not al_truthy(tyok)):
            return xae_raise(("Impl error: invalid target type " + xae_format_sexp(tysym) + " for trait " + tname))
        elif (not al_truthy(xae_impl_target_ok_p(ty, smap))):
            return xae_raise(("Impl error: invalid target type " + ty + " for trait " + tname))
        elif (not (xae_lookup_impl(tname, ty, smap) is None)):
            return xae_raise(("Impl error: duplicate impl of trait " + tname + " for " + ty))
        else:
            return xae_impl_finish(tail(args), trec, tname, ty, tysym, {}, None, genv)

# Recognizes a parameterized impl using the shared Section 2.2 rule: the second element is a proper list
# whose head is a symbol whose base name is none of def/defun/def-/defun-local and is not a keyword.
def xae_impl_par_form_p(args) -> bool:
    return xae_t15_impl_par_form_p(args)

# Recognizes a plain `(KnownTrait Type)` impl header, so a malformed plain impl whose first method clause happens to
# look like a `(Trait (Ctor a))` header still reports the plain impl's own diagnostic.
def xae_impl_plain_hdr_p(h, smap) -> bool:
    return (
        pairp(h) and
        (
            al_bool(al_num_eq(xae_proper_list_len_loop(h, 0), 2)) and
            (
                symbolp(head(h)) and
                (
                    al_bool((not (head(h) is None))) and
                    (
                        symbolp(head(tail(h))) and
                        (
                            al_bool((not (head(tail(h)) is None))) and
                            al_bool((not (xae_lookup_trait(string_downcase(str(head(h))), smap) is None)))
                        )
                    )
                )
            )
        )
    )

# Kind and type-argument count of a parameterized impl's type constructor: list, vec, pvec, the option `?` and pair
# are built in (the compiler's `xa-tr-ctor-arity`), any other name must be a declared generic struct or data type;
# (values "" 0) when it is none of them.
def xae_impl_par_ctor(ctor: str, smap):
    if (al_equal(ctor, "list") or
        al_equal(ctor, "vec") or
        al_equal(ctor, "pvec") or
        al_equal(ctor, "?")):
        return (ctor, 1)
    elif al_equal(ctor, "pair"):
        return (ctor, 2)
    elif (((not (smap.get(string_to_symbol(("__stype:" + ctor))) is None)) or
            (not (smap.get(string_to_symbol(("__dtype:" + ctor))) is None))) and
        numberp(xae_lookup_tdecl_arity(ctor, smap)) and
        (xae_lookup_tdecl_arity(ctor, smap) > 0)):
        return ("user", xae_lookup_tdecl_arity(ctor, smap))
    else:
        return ("", 0)

# Rejects a constraint naming an undeclared trait in a parameterized impl's type-parameter list.
def xae_impl_par_chk_cons(cns, tname: str, key: str, smap) -> bool:
    if (not pairp(cns)):
        return True
    else:
        bad = xae_impl_first_unknown_trait(tail(head(cns)), smap)
        if (bad is None):
            return xae_impl_par_chk_cons(tail(cns), tname, key, smap)
        else:
            return xae_raise(("Impl error: unknown trait " + bad + " in constraint on type parameter " + head(head(cns)) + " of impl " + tname + " for " + key))

# First trait of a list that is not declared, or nil.
def xae_impl_first_unknown_trait(trs, smap):
    if (not pairp(trs)):
        return None
    elif (xae_lookup_trait(head(trs), smap) is None):
        return head(trs)
    else:
        return xae_impl_first_unknown_trait(tail(trs), smap)

# Validates the type arguments of a parameterized impl target, each a distinct impl type parameter (an effect
# argument such as `!e` is erased and binds nothing), returning the per-position parameter names ("" for effects).
def xae_impl_par_targs(targs, tpset, tname: str, key: str, seen, acc):
    if (not pairp(targs)):
        return reverse(acc)
    else:
        a = head(targs)
        if al_truthy(xae_eff_sym_shape_p(a)):
            return xae_impl_par_targs(tail(targs), tpset, tname, key, seen, cons("", acc))
        elif (symbolp(a) and
            (not (a is None)) and
            (string_downcase(str(a)) in tpset) and
            (not (string_downcase(str(a)) in seen))):
            nm = string_downcase(str(a))
            return xae_impl_par_targs(tail(targs), tpset, tname, key, map_put(seen, nm, True), cons(nm, acc))
        else:
            return xae_raise(("Impl error: type argument " + xae_format_sexp(a) + " of the target of impl " + tname + " for " + key + " must be a distinct type parameter of the impl"))

# Rejects a parameterized impl type parameter that its target type never mentions (nothing could bind it).
def xae_impl_par_chk_used(tps, names, tname: str, key: str) -> bool:
    if (not pairp(tps)):
        return True
    elif al_truthy(xae_eff_member_p(head(tps), names)):
        return xae_impl_par_chk_used(tail(tps), names, tname, key)
    else:
        return xae_raise(("Impl error: type parameter " + head(tps) + " of impl " + tname + " for " + key + " does not appear in its target type"))

# Constraint traits of each target position (nil for an unconstrained parameter or an effect argument).
def xae_impl_par_traits(names, cns, acc):
    if (not pairp(names)):
        return reverse(acc)
    else:
        return xae_impl_par_traits(tail(names), cns, cons((None if al_equal(head(names), "") else xae_tcon_traits_of(cns, head(names))), acc))

# Evaluates a Wave-T11 parameterized impl `(impl ((a Ord) ...) (Trait (Ctor a ...)) defs ...)`. The impl is keyed by
# its type constructor (list, vec, pair or a generic struct/ADT), so a second impl of the same trait for the same
# constructor (parameterized or not) is the duplicate-impl coherence error. Each dispatch validates the elements
# the constrained positions hold against their traits (xae-trait-par-chk); an empty container is vacuously valid.
def xae_eval_impl_par(args, genv):
    smap = xae_genv_structs(genv)
    hdr = head(tail(args))
    tname = string_downcase(str(head(hdr)))
    tysym = head(tail(hdr))
    trec = xae_lookup_trait(tname, smap)
    if (trec is None):
        return xae_raise(("Impl error: unknown trait " + tname))
    elif ((not al_truthy(xae_proper_list_p(tysym))) or
        (not symbolp(head(tysym))) or
        (head(tysym) is None)):
        return xae_raise(("Impl error: invalid target type " + xae_format_sexp(tysym) + " for trait " + tname))
    else:
        key = string_downcase(str(head(tysym)))
        kind, arity = xae_impl_par_ctor(key, smap)
        tps, eps, cns, _wc = xae_parse_fn_tparams_loop(head(args), ("impl " + tname), {}, None, None, None)
        if al_equal(kind, ""):
            return xae_raise(("Impl error: invalid target type " + xae_format_sexp(tysym) + " for trait " + tname))
        elif pairp(eps):
            return xae_raise(("Impl error: effect parameters are not supported in the type parameters of impl " + tname + " for " + key))
        elif (tps is None):
            return xae_raise(("Impl error: parameterized impl of trait " + tname + " for " + key + " declares no type parameters"))
        elif (not al_num_eq(xae_proper_list_len_loop(tail(tysym), 0), arity)):
            return xae_raise(("Impl error: target type " + xae_format_sexp(tysym) + " of impl " + tname + " expects " + str(arity) + " type arguments"))
        elif (not (xae_lookup_impl(tname, key, smap) is None)):
            return xae_raise(("Impl error: duplicate impl of trait " + tname + " for " + key))
        else:
            _cv = xae_impl_par_chk_cons(cns, tname, key, smap)
            tpset = xae_tparam_set(tps, {})
            names = xae_impl_par_targs(tail(tysym), tpset, tname, key, {}, None)
            _us = xae_impl_par_chk_used(tps, names, tname, key)
            par = [kind, names, xae_impl_par_traits(names, cns, None)]
            return xae_impl_finish(tail(tail(args)), trec, tname, key, tysym, tpset, par, genv)

# Collects the parameter names a constrained generic header declares with exactly one type parameter.
def xae_tcon_params_of(ps, tp: str, acc):
    if (not pairp(ps)):
        return reverse(acc)
    else:
        p = head(ps)
        return xae_tcon_params_of(tail(ps), tp, (
            cons(head(p), acc)
            if (pairp(p) and
                symbolp(head(p)) and
                (not (head(p) is None)) and
                pairp(tail(p)) and
                symbolp(head(tail(p))) and
                (not (head(tail(p)) is None)) and
                al_equal(string_downcase(str(head(tail(p)))), tp))
            else acc
        ))

# Builds the runtime spec `((tp (trait ...) (param ...)) ...)` a constrained generic checks on entry, skipping
# constraints whose type parameter types no parameter (nothing observable to check).
def xae_tcon_spec(cs, params, acc):
    if (not pairp(cs)):
        return reverse(acc)
    else:
        c = head(cs)
        names = xae_tcon_params_of(params, head(c), None)
        return xae_tcon_spec(tail(cs), params, (acc if (names is None) else cons([head(c), tail(c), names], acc)))

# Rejects a constrained generic header naming a trait that is not declared.
def xae_validate_constraint_traits(traits, tp: str, fname: str, smap):
    if (not pairp(traits)):
        return True
    elif (xae_lookup_trait(head(traits), smap) is None):
        return xae_raise(("Type error: unknown trait " + head(traits) + " in constraint on type parameter " + tp + " of " + fname))
    else:
        return xae_validate_constraint_traits(tail(traits), tp, fname, smap)

# Validates every trait constraint of a def/defun header against the declared traits.
def xae_validate_constraints(cs, fname: str, smap):
    if (not pairp(cs)):
        return True
    else:
        xae_validate_constraint_traits(tail(head(cs)), head(head(cs)), fname, smap)
        return xae_validate_constraints(tail(cs), fname, smap)

# Rejects a constrained generic call whose concrete type implements none of the required traits (an int or num
# impl covers a narrower numeric type under the most-specific-impl rule).
def xae_tcon_chk_traits(traits, tp: str, ty: str, smap):
    if (not pairp(traits)):
        return True
    elif (xae_trait_resolve_name(head(traits), ty, smap) is None):
        return xae_raise(("Type error: type " + ty + " does not implement trait " + head(traits) + " (required by type parameter " + tp + ")"))
    else:
        return xae_tcon_chk_traits(tail(traits), tp, ty, smap)

# Collects the values the calling frame binds to the parameters declared with one constrained type parameter.
def xae_tcon_arg_vals(names, lenv, acc):
    if (not pairp(names)):
        return reverse(acc)
    else:
        ent = xae_lenv_find(head(names), lenv)
        return xae_tcon_arg_vals(tail(names), lenv, (acc if (ent is None) else cons(tail(ent), acc)))

# Type key one argument binds a constrained type parameter to: the impl its first trait selects, else its own
# runtime type name.
def xae_tcon_bind_key(v, traits, smap) -> str:
    k = (xae_trait_resolve_val(head(traits), v, smap) if pairp(traits) else None)
    if (k is None):
        return xae_trait_val_tyname(v, smap)
    else:
        return k

# Resolves the single type a constrained type parameter is bound to in this call, joining fixnum and BigInt
# arguments to int and rejecting a call that binds the parameter to two types that do not join.
def xae_tcon_bind_loop(vals, traits, tp: str, smap, found: str) -> str:
    if (not pairp(vals)):
        return found
    else:
        k = xae_tcon_bind_key(head(vals), traits, smap)
        j = (k if al_equal(found, "") else xae_tyname_join(found, k))
        if al_equal(j, ""):
            return xae_raise(("Type error: type parameter " + tp + " is bound to both " + found + " and " + k + " in the same call"))
        else:
            return xae_tcon_bind_loop(tail(vals), traits, tp, smap, j)

# Checks every argument bound to one constrained type parameter against each required trait, including the
# element constraints of a parameterized impl it selects.
def xae_tcon_vals_chk(vals, traits, tp: str, smap) -> bool:
    if (not pairp(vals)):
        return True
    else:
        xae_tcon_val_traits_chk(head(vals), traits, tp, smap)
        return xae_tcon_vals_chk(tail(vals), traits, tp, smap)

# Checks one argument against each trait a constrained type parameter requires.
def xae_tcon_val_traits_chk(v, traits, tp: str, smap) -> bool:
    if (not pairp(traits)):
        return True
    else:
        k = xae_trait_resolve_val(head(traits), v, smap)
        if (k is None):
            return xae_raise(("Type error: type " + xae_trait_val_tyname(v, smap) + " does not implement trait " + head(traits) + " (required by type parameter " + tp + ")"))
        else:
            xae_trait_par_chk(head(traits), k, v, smap)
            return xae_tcon_val_traits_chk(v, tail(traits), tp, smap)

# Checks one constrained type parameter of the calling frame: a consistent binding first, then its traits.
def xae_tcon_check_one(ent, lenv, genv):
    smap = xae_genv_structs(genv)
    vals = xae_tcon_arg_vals(nth(2, ent), lenv, None)
    _b = xae_tcon_bind_loop(vals, head(tail(ent)), head(ent), smap, "")
    return xae_tcon_vals_chk(vals, head(tail(ent)), head(ent), smap)

# Verifies every trait constraint of a constrained generic call before its body runs.
def xae_tcon_check(spec, lenv, genv):
    if (not pairp(spec)):
        return True
    else:
        xae_tcon_check_one(head(spec), lenv, genv)
        return xae_tcon_check(tail(spec), lenv, genv)

# Reads the trait list of one type parameter from a parsed constraint list.
def xae_tcon_traits_of(cs, tp: str):
    if (not pairp(cs)):
        return None
    elif al_equal(head(head(cs)), tp):
        return tail(head(cs))
    else:
        return xae_tcon_traits_of(tail(cs), tp)

# Tests whether a trait name appears in a constraint's trait list.
def xae_tcon_has_trait_p(tr: str, xs) -> bool:
    if (not pairp(xs)):
        return None
    elif al_equal(head(xs), tr):
        return True
    else:
        return xae_tcon_has_trait_p(tr, tail(xs))

# Transitive supertrait closure of a trait list, deduplicated: a `(a Ord)` constraint grants every trait Ord inherits.
def xae_trait_closure(todo, smap, acc):
    if (not pairp(todo)):
        return reverse(acc)
    elif al_truthy(xae_eff_member_p(head(todo), acc)):
        return xae_trait_closure(tail(todo), smap, acc)
    else:
        trec = xae_lookup_trait(head(todo), smap)
        return xae_trait_closure(append((al_at(trec, 3) if (vecp(trec) and (al_len(trec) >= 4)) else None), tail(todo)), smap, cons(head(todo), acc))

# Maps each parameter whose declared type is a generic type parameter to `(tparam . traits)` for the audit below,
# the traits being the transitive supertrait closure of the declared constraints.
def xae_tcall_pmap(ps, tpset, cs, smap, acc):
    if (not pairp(ps)):
        return acc
    else:
        p = head(ps)
        return xae_tcall_pmap(tail(ps), tpset, cs, smap, (
            (
                lambda tp:
                    map_put(acc, string_downcase(str(head(p))), cons(tp, xae_trait_closure(xae_tcon_traits_of(cs, tp), smap, None)))
            )(string_downcase(str(head(tail(p)))))
            if (pairp(p) and
                symbolp(head(p)) and
                (not (head(p) is None)) and
                pairp(tail(p)) and
                symbolp(head(tail(p))) and
                (not (head(tail(p)) is None)) and
                (string_downcase(str(head(tail(p)))) in tpset))
            else acc
        ))

# Removes let/let*/par-let binder names from the trait-call audit scope.
def xae_tcall_drop_let(bnds, pmap):
    if (not pairp(bnds)):
        return pmap
    else:
        b = head(bnds)
        return xae_tcall_drop_let(tail(bnds), (pmap if (not pairp(b)) else (map_del(pmap, string_downcase(str(head(b)))) if (symbolp(head(b)) and (not (head(b) is None))) else (map_del(pmap, string_downcase(str(head(head(b))))) if (pairp(head(b)) and symbolp(head(head(b))) and (not (head(head(b)) is None))) else pmap))))

# Removes lambda/bind/mv-let binder names from the trait-call audit scope.
def xae_tcall_drop_params(ps, pmap):
    if (not pairp(ps)):
        return pmap
    else:
        p = head(ps)
        return xae_tcall_drop_params(tail(ps), (map_del(pmap, string_downcase(str(p))) if (symbolp(p) and (not (p is None))) else (map_del(pmap, string_downcase(str(head(p)))) if (pairp(p) and symbolp(head(p)) and (not (head(p) is None))) else pmap)))

# Rejects a trait method applied to a value whose declared type is a type parameter the header does not constrain
# with that trait: no instantiation could pick an impl, so the typechecker rejects it and so does the evaluator.
def xae_tcall_chk_args(args, hn: str, tr: str, pmap):
    if (not pairp(args)):
        return True
    else:
        a = head(args)
        ent = (pmap.get(string_downcase(str(a))) if (symbolp(a) and (not (a is None))) else None)
        if ((not (ent is None)) and (xae_tcon_has_trait_p(tr, tail(ent)) is None)):
            return xae_raise(("Type error: type parameter " + head(ent) + " lacks required trait constraint " + tr))
        else:
            return xae_tcall_chk_args(tail(args), hn, tr, pmap)

# Audits one call head: only a registered trait method can make its arguments an unconstrained trait call.
def xae_tcall_chk_call(hn: str, args, pmap, smap):
    tr = xae_trait_of_method(hn, smap)
    if (tr is None):
        return True
    else:
        return xae_tcall_chk_args(args, hn, tr, pmap)

# Walks a list of body forms for unconstrained trait calls.
def xae_tcall_walk(forms, pmap, smap):
    if (not pairp(forms)):
        return True
    else:
        xae_tcall_walk_one(head(forms), pmap, smap)
        return xae_tcall_walk(tail(forms), pmap, smap)

# Walks `let` / `par-let` binding RHS forms under outer `pmap`, then returns `pmap` with bound names dropped.
def xae_tcall_walk_let_bnds(bnds, pmap, bmap, is_star, smap):
    if (not pairp(bnds)):
        return bmap
    else:
        b = head(bnds)
        rhs = (tail(b) if (pairp(b) and pairp(tail(b))) else None)
        _r = (True if (rhs is None) else xae_tcall_walk(rhs, (bmap if al_truthy(is_star) else pmap), smap))
        nbmap = xae_tcall_drop_let([b], bmap)
        return xae_tcall_walk_let_bnds(tail(bnds), pmap, nbmap, is_star, smap)

# Walks `cond` clauses as expression lists rather than calls.
def xae_tcall_walk_cond(cls, pmap, smap):
    if (not pairp(cls)):
        return True
    else:
        if pairp(head(cls)):
            xae_tcall_walk(head(cls), pmap, smap)
        else:
            True
        return xae_tcall_walk_cond(tail(cls), pmap, smap)

# Walks `case` clause bodies without mistaking datum keys for calls.
def xae_tcall_walk_case(cls, pmap, smap):
    if (not pairp(cls)):
        return True
    else:
        if pairp(head(cls)):
            xae_tcall_walk(tail(head(cls)), pmap, smap)
        else:
            True
        return xae_tcall_walk_case(tail(cls), pmap, smap)

# Removes every pattern-bound variable (skipping quoted data, wildcards, and ADT constructors) from `pmap`.
def xae_tcall_drop_pat_loop(pat, pmap, smap):
    if ((pat is None) or al_eq(pat, True) or numberp(pat) or stringp(pat)):
        return pmap
    elif symbolp(pat):
        s = string_downcase(str(pat))
        if (al_equal(s, "_") or
            al_equal(s, "nil") or
            al_equal(s, "t") or
            (not (xae_dvar_lookup(pat, smap) is None))):
            return pmap
        else:
            return map_del(pmap, s)
    elif pairp(pat):
        if (symbolp(head(pat)) and
            (not (head(pat) is None)) and
            al_truthy((
                lambda h:
                    (al_equal(h, "quote") or (al_equal(h, "quasiquote") or al_equal(h, "__xa_vec_lit")))
            )(string_downcase(str(head(pat)))))):
            return pmap
        else:
            return xae_tcall_drop_pat_loop(tail(pat), xae_tcall_drop_pat_loop(head(pat), pmap, smap), smap)
    else:
        return pmap

# Drops pattern-bound names of a match/recv-match arm (`else` catch-all binds nothing).
def xae_tcall_drop_pat(pat, pmap, smap):
    if (symbolp(pat) and (not (pat is None)) and al_equal(string_downcase(str(pat)), "else")):
        return pmap
    else:
        return xae_tcall_drop_pat_loop(pat, pmap, smap)

# Audits `match` / `recv-match` arms, dropping each clause's pattern binders for its guard and body.
def xae_tcall_walk_match_cls(cls, is_recv: bool, pmap, smap):
    if (not pairp(cls)):
        return True
    else:
        c = head(cls)
        if pairp(c):
            pat = head(c)
            crem = tail(c)
            if (al_truthy(is_recv) and
                pairp(pat) and
                symbolp(head(pat)) and
                (not (head(pat) is None)) and
                al_equal(string_downcase(str(head(pat))), ":after")):
                xae_tcall_walk(tail(pat), pmap, smap)
                xae_tcall_walk(crem, pmap, smap)
            else:
                pm2 = xae_tcall_drop_pat(pat, pmap, smap)
                if (pairp(crem) and
                    symbolp(head(crem)) and
                    (not (head(crem) is None)) and
                    al_equal(string_downcase(str(head(crem))), ":when") and
                    pairp(tail(crem))):
                    xae_tcall_walk_one(head(tail(crem)), pm2, smap)
                    xae_tcall_walk(tail(tail(crem)), pm2, smap)
                else:
                    xae_tcall_walk(crem, pm2, smap)
        else:
            True
        return xae_tcall_walk_match_cls(tail(cls), is_recv, pmap, smap)

# Audits depth-0 unquote holes inside a quasiquote template for unconstrained trait-method calls.
def xae_tcall_walk_qq(q, depth: int, pmap, smap):
    if (not pairp(q)):
        return True
    elif (symbolp(head(q)) and (not (head(q) is None)) and pairp(tail(q)) and (tail(tail(q)) is None)):
        hn = string_downcase(str(head(q)))
        if (al_equal(hn, "unquote") or al_equal(hn, "unquote-splicing")):
            if al_num_eq(depth, 0):
                return xae_tcall_walk_one(head(tail(q)), pmap, smap)
            else:
                return xae_tcall_walk_qq(head(tail(q)), al_wrap((depth - 1)), pmap, smap)
        elif al_equal(hn, "quasiquote"):
            return xae_tcall_walk_qq(head(tail(q)), al_wrap((depth + 1)), pmap, smap)
        else:
            xae_tcall_walk_qq(head(q), depth, pmap, smap)
            return xae_tcall_walk_qq(tail(q), depth, pmap, smap)
    else:
        xae_tcall_walk_qq(head(q), depth, pmap, smap)
        return xae_tcall_walk_qq(tail(q), depth, pmap, smap)

# Walks one body form, auditing initializers, RHSes, scrutinees, and unquoted quasiquote holes in their true
# lexical scope and dropping names rebound by let/let*/par-let/lambda/bind/mv-let/match/recv-match.
def xae_tcall_walk_one(f, pmap, smap):
    if al_num_eq(al_len(pmap), 0):
        return True
    elif (not pairp(f)):
        return True
    elif (not al_truthy(xae_proper_list_p(f))):
        return True
    elif (not (symbolp(head(f)) and (not (head(f) is None)))):
        return xae_tcall_walk(f, pmap, smap)
    else:
        hn = string_downcase(str(head(f)))
        rest = tail(f)
        if al_equal(hn, "quote"):
            return True
        elif al_equal(hn, "pack-dyn"):
            if (pairp(rest) and pairp(tail(rest))):
                return xae_tcall_walk_one(head(tail(rest)), pmap, smap)
            else:
                return True
        elif al_equal(hn, "quasiquote"):
            if pairp(rest):
                return xae_tcall_walk_qq(head(rest), 0, pmap, smap)
            else:
                return True
        elif al_equal(hn, "match"):
            if pairp(rest):
                xae_tcall_walk_one(head(rest), pmap, smap)
                return xae_tcall_walk_match_cls(tail(rest), None, pmap, smap)
            else:
                return True
        elif al_equal(hn, "recv-match"):
            return xae_tcall_walk_match_cls(rest, True, pmap, smap)
        elif al_equal(hn, "case"):
            if pairp(rest):
                xae_tcall_walk_one(head(rest), pmap, smap)
                return xae_tcall_walk_case(tail(rest), pmap, smap)
            else:
                return True
        elif al_equal(hn, "cond"):
            return xae_tcall_walk_cond(rest, pmap, smap)
        elif (al_equal(hn, "let") or al_equal(hn, "let*") or al_equal(hn, "par-let")):
            if pairp(rest):
                bmap = xae_tcall_walk_let_bnds(head(rest), pmap, pmap, al_equal(hn, "let*"), smap)
                return xae_tcall_walk(tail(rest), bmap, smap)
            else:
                return True
        elif (al_equal(hn, "bind") or al_equal(hn, "mv-let")):
            if (pairp(rest) and pairp(tail(rest))):
                xae_tcall_walk_one(head(tail(rest)), pmap, smap)
                return xae_tcall_walk(tail(tail(rest)), xae_tcall_drop_params(head(rest), pmap), smap)
            else:
                return True
        elif al_equal(hn, "lambda"):
            if pairp(rest):
                return xae_tcall_walk(tail(rest), xae_tcall_drop_params(head(rest), pmap), smap)
            else:
                return True
        else:
            xae_tcall_chk_call(hn, rest, pmap, smap)
            return xae_tcall_walk(rest, pmap, smap)

# Audits a generic def body for trait calls on unconstrained type parameters (a no-op without type parameters).
def xae_tcall_chk_body(body, params, tpset, cs, smap):
    pmap = xae_tcall_pmap(params, tpset, cs, smap, {})
    if al_num_eq(al_len(pmap), 0):
        return True
    else:
        return xae_tcall_walk(body, pmap, smap)

# Rejects a top-level definition that would replace a trait method's dispatcher with an ordinary function, with
# the compiler's diagnostic for the same collision.
def xae_chk_not_trait_method(nm: str, smap) -> bool:
    low = string_downcase(str(nm))
    tr = xae_trait_of_method(low, smap)
    if (tr is None):
        return True
    else:
        return xae_raise(("Trait error: method " + low + " of trait " + tr + " collides with the definition of " + low + " in this unit"))

# Lowercase hex digit of one nibble, the alphabet of the `z<hh>` byte escape.
def xae_xat_hex(v: int) -> str:
    return al_sub("0123456789abcdef", v, al_wrap((v + 1)))

# Z-encodes one already lowercased name component in O(N) time using chunk accumulation and `bytes-concat`.
# local
def xae_xat_sanitize_chunks(s: str, i: int, n: int, seg: int, acc) -> str:
    if (i >= n):
        if ((acc is None) and al_num_eq(seg, 0)):
            return s
        else:
            return bytes_concat(reverse((cons(al_sub(s, seg, n), acc) if (seg < n) else acc)))
    else:
        c = al_at(s, i)
        if ((not al_num_eq(c, 122)) and (((c >= 97) and (c <= 122)) or ((c >= 48) and (c <= 57)))):
            return xae_xat_sanitize_chunks(s, al_wrap((i + 1)), n, seg, acc)
        else:
            acc1 = (cons(al_sub(s, seg, i), acc) if (i > seg) else acc)
            esc = ("zz" if al_num_eq(c, 122) else ("z" + xae_xat_hex((c >> 4)) + xae_xat_hex((c & 15))))
            return xae_xat_sanitize_chunks(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons(esc, acc1))

# Z-encodes one already lowercased name component, the compiler's shared mangling contract (`xa-tr-zenc`).
def xae_xat_sanitize_loop(s: str, i: int, n: int, acc: str) -> str:
    body = xae_xat_sanitize_chunks(s, i, n, i, None)
    if al_num_eq(al_len(acc), 0):
        return body
    else:
        return (acc + body)

# Lowercases and z-encodes a trait, type or method component of a generated name.
def xae_xat_sanitize(s: str) -> str:
    low = string_downcase(s)
    return xae_xat_sanitize_chunks(low, 0, al_len(low), 0, None)

# Value of one lowercase hex digit of a `z<hh>` escape, or -1 for any other byte.
def xae_xat_hex_val(c: int) -> int:
    if ((c >= 48) and (c <= 57)):
        return al_wrap((c - 48))
    elif ((c >= 97) and (c <= 102)):
        return al_wrap((c - 87))
    else:
        return -1

# Decodes one z-encoded component left to right in O(N) time using chunk accumulation; nil on malformed input.
# local
def xae_xat_unsanitize_chunks(s: str, i: int, n: int, seg: int, acc):
    if (i >= n):
        if ((acc is None) and al_num_eq(seg, 0)):
            return s
        else:
            return bytes_concat(reverse((cons(al_sub(s, seg, n), acc) if (seg < n) else acc)))
    elif (not al_num_eq(al_at(s, i), 122)):
        return xae_xat_unsanitize_chunks(s, al_wrap((i + 1)), n, seg, acc)
    elif ((al_wrap((i + 1)) < n) and al_num_eq(al_at(s, al_wrap((i + 1))), 122)):
        acc1 = (cons(al_sub(s, seg, i), acc) if (i > seg) else acc)
        return xae_xat_unsanitize_chunks(s, al_wrap((i + 2)), n, al_wrap((i + 2)), cons("z", acc1))
    elif (al_wrap((i + 2)) >= n):
        return None
    else:
        hi = xae_xat_hex_val(al_at(s, al_wrap((i + 1))))
        lo = xae_xat_hex_val(al_at(s, al_wrap((i + 2))))
        if ((hi < 0) or (lo < 0)):
            return None
        else:
            acc1 = (cons(al_sub(s, seg, i), acc) if (i > seg) else acc)
            return xae_xat_unsanitize_chunks(s, al_wrap((i + 3)), n, al_wrap((i + 3)), cons(bytes_byte(al_wrap((al_wrap((hi * 16)) + lo))), acc1))

# Decodes one z-encoded component left to right, the inverse of `xae-xat-sanitize-loop` (the compiler's
# `xa-tr-zdec-loop`); nil when the component is not a well-formed encoding.
def xae_xat_unsanitize_loop(s: str, i: int, n: int, acc: str):
    body = xae_xat_unsanitize_chunks(s, i, n, i, None)
    if (body is None):
        return None
    elif al_num_eq(al_len(acc), 0):
        return body
    else:
        return (acc + body)

# Trait an impl helper `__xat_impl_<trait>_<type>_<method>` implements a method of (`mz2ford` -> `m/ord`), or nil for
# any other name; module privacy checks a helper reference as this trait (the compiler's `xa-tr-helper-trait`).
def xae_xat_helper_trait(nm: str):
    if ((al_len(nm) > 11) and
        al_num_eq(al_at(nm, 0), 95) and
        al_num_eq(al_at(nm, 4), 116) and
        al_equal(al_sub(nm, 0, 11), "__xat_impl_")):
        e = string_find(nm, "_", 11)
        if (e < 12):
            return None
        else:
            return xae_xat_unsanitize_loop(al_sub(nm, 11, e), 0, al_wrap((e - 11)), "")
    else:
        return None

# Builds the impl helper name `__xat_impl_<trait>_<type>_<method>` an impl method is also bound to. The method
# component is the trait's base name: a trait declared inside `(module m ...)` names its methods `m/cmp` and an
# impl written in another module defines them under its own prefix, while both describe the one method `cmp`
# of the one trait `m/Ord`, whose qualified name already keeps the helper apart from every other trait's.
def xae_xat_impl_name(tr: str, ty: str, m: str) -> str:
    return ("__xat_impl_" + xae_xat_sanitize(tr) + "_" + xae_xat_sanitize(ty) + "_" + xae_xat_sanitize(xae_base_name(m)))

# Last start index of `pat` in `s`, or -1: the split point of a `<fn>__xat_<type>` specialization name.
def xae_xat_rfind_loop(s: str, pat: str, i: int, best: int) -> int:
    if (i < 0):
        return best
    else:
        return xae_xat_rfind_loop(s, pat, string_find(s, pat, al_wrap((i + 1))), i)

# Entry point of the reverse search, seeded with the first occurrence.
def xae_xat_rfind(s: str, pat: str) -> int:
    return xae_xat_rfind_loop(s, pat, string_find(s, pat, 0), -1)

# Splits a mangled type suffix on `_`, one component per constrained type parameter of the specialization.
def xae_xat_split_us(s: str, i: int, st: int, acc):
    if (i >= al_len(s)):
        return reverse(cons(al_sub(s, st, i), acc))
    elif al_num_eq(al_at(s, i), 95):
        return xae_xat_split_us(s, al_wrap((i + 1)), al_wrap((i + 1)), cons(al_sub(s, st, i), acc))
    else:
        return xae_xat_split_us(s, al_wrap((i + 1)), st, acc)

# Tests that a concrete type implements every trait one constrained type parameter requires.
def xae_xat_impls_all_p(traits, ty: str, smap) -> bool:
    if (not pairp(traits)):
        return True
    elif (xae_trait_resolve_name(head(traits), ty, smap) is None):
        return None
    else:
        return xae_xat_impls_all_p(tail(traits), ty, smap)

# Tests that the type components of a specialization name match the generic's constraints one for one.
def xae_xat_spec_tys_ok_p(cns, tys, smap) -> bool:
    if ((not pairp(cns)) and (not pairp(tys))):
        return True
    elif ((not pairp(cns)) or (not pairp(tys))):
        return None
    elif (not al_truthy(xae_xat_impls_all_p(tail(head(cns)), head(tys), smap))):
        return None
    else:
        return xae_xat_spec_tys_ok_p(tail(cns), tail(tys), smap)

# Concrete type one z-encoded component of a specialization name denotes: a primitive or a declared struct or data
# type whose encoded name equals it (the encoding is injective, so at most one does), or nil.
def xae_xat_comp_type(comp: str, smap):
    prim = xae_xat_comp_prim(comp, ["i64", "f64", "str", "sym", "bool", "int", "num"])
    if (prim is None):
        return xae_xat_comp_decl(comp, map_keys(smap))
    else:
        return prim

# Primitive type whose encoded name equals a component, or nil.
def xae_xat_comp_prim(comp: str, cands):
    if (not pairp(cands)):
        return None
    elif al_equal(xae_xat_sanitize(head(cands)), comp):
        return head(cands)
    else:
        return xae_xat_comp_prim(comp, tail(cands))

# Declared struct or data type (an `__stype:` / `__dtype:` registry key) whose encoded name equals a component.
def xae_xat_comp_decl(comp: str, ks):
    if (not pairp(ks)):
        return None
    else:
        k = str(head(ks))
        ty = (
            al_sub(k, 8, al_len(k))
            if ((al_len(k) > 8) and
                (al_equal(al_sub(k, 0, 8), "__stype:") or al_equal(al_sub(k, 0, 8), "__dtype:")))
            else None
        )
        if ((not (ty is None)) and al_equal(xae_xat_sanitize(ty), comp)):
            return ty
        else:
            return xae_xat_comp_decl(comp, tail(ks))

# Concrete types of every component of a specialization suffix, or nil when one denotes no type.
def xae_xat_comp_types(comps, smap, acc):
    if (not pairp(comps)):
        return reverse(acc)
    else:
        ty = xae_xat_comp_type(head(comps), smap)
        if (ty is None):
            return None
        else:
            return xae_xat_comp_types(tail(comps), smap, cons(ty, acc))

# Resolves a `<fn>__xat_<type>...` specialization name to the constrained generic it instantiates, so source
# written against the compiler's naming contract runs unchanged. The last `__xat_` splits the name (z-encoded
# components never contain `_`, so a suffix never holds another marker), and only a name whose components all
# denote types satisfying the generic's constraints resolves; anything else stays an unbound symbol.
def xae_xat_spec_lookup(s: str, genv: list[Any]):
    nm = string_downcase(str(s))
    i = xae_xat_rfind(nm, "__xat_")
    if (i <= 0):
        return None
    else:
        fnm = al_sub(nm, 0, i)
        sfx = al_sub(nm, al_wrap((i + 6)), al_len(nm))
        smap = xae_genv_structs(genv)
        cns = smap.get(string_to_symbol(("__xat_gcons:" + fnm)))
        clo = al_map_get_or(xae_genv_bindings(genv), string_to_symbol(fnm), xae_unbound_sentinel)
        tys = (None if (cns is None) else xae_xat_comp_types(xae_xat_split_us(sfx, 0, 0, None), smap, None))
        if ((cns is None) or
            al_eq(clo, xae_unbound_sentinel) or
            (not al_truthy(xae_xat_spec_tys_ok_p(cns, tys, smap)))):
            return None
        else:
            return clo

# Collects the head name of every call form in one expression, leaving quoted data alone.
def xae_xat_heads(f, acc):
    if (not pairp(f)):
        return acc
    elif (not al_truthy(xae_proper_list_p(f))):
        return acc
    elif (not (symbolp(head(f)) and (not (head(f) is None)))):
        return xae_xat_heads_l(f, acc)
    else:
        hn = string_downcase(str(head(f)))
        if (al_equal(hn, "quote") or al_equal(hn, "quasiquote")):
            return acc
        else:
            return xae_xat_heads_l(tail(f), cons(hn, acc))

# Walks a list of forms for call heads.
def xae_xat_heads_l(fs, acc):
    if (not pairp(fs)):
        return acc
    else:
        return xae_xat_heads_l(tail(fs), xae_xat_heads(head(fs), acc))

# All call heads of a def body, the raw edge list the specialization-depth audit filters later (a callee defined
# after this def is still an edge, so the list is kept unfiltered).
def xae_xat_heads_all(body):
    return xae_xat_heads_l(body, None)

# Tests whether the compiler can see a static type for one argument expression. Only a call to a user def that
# declares no return type is opaque; literals, variables, builtins and typed defs all carry a type.
def xae_xat_ty_known_p(e, smap) -> bool:
    if (not pairp(e)):
        return True
    elif (not al_truthy(xae_proper_list_p(e))):
        return True
    elif (not (symbolp(head(e)) and (not (head(e) is None)))):
        return True
    else:
        return al_bool((smap.get(string_to_symbol(("__xat_noret:" + string_downcase(str(head(e)))))) is None))

# Tests whether some argument sitting at a parameter declared with type parameter `tp` has a visible type.
def xae_xat_tp_inferable_p(ps, args, tp: str, smap) -> bool:
    if ((not pairp(ps)) or (not pairp(args))):
        return None
    elif (pairp(head(ps)) and
        pairp(tail(head(ps))) and
        symbolp(head(tail(head(ps)))) and
        (not (head(tail(head(ps))) is None)) and
        al_equal(string_downcase(str(head(tail(head(ps))))), tp) and
        al_truthy(xae_xat_ty_known_p(head(args), smap))):
        return True
    else:
        return xae_xat_tp_inferable_p(tail(ps), tail(args), tp, smap)

# Rejects a call that leaves a constrained type parameter undetermined: with no call-site type to unify against,
# the monomorphizer has no instance to emit, so this is a compile-time error and never a run-time dispatch.
def xae_xat_chk_cons(cns, ps, args, hn: str, smap):
    if (not pairp(cns)):
        return True
    else:
        tp = head(head(cns))
        pos = xae_tcon_params_of(ps, tp, None)
        if ((pos is None) or al_truthy(xae_xat_tp_inferable_p(ps, args, tp, smap))):
            return xae_xat_chk_cons(tail(cns), ps, args, hn, smap)
        else:
            return xae_raise(("Type error: cannot infer type argument " + tp + " of constrained generic " + hn))

# Resolves a declared type expression to a concrete impl target type name (expanding aliases and ignoring active
# type parameters), or "" when the type is generic, container-shaped, unknown, or not well formed. The prescan and
# the audits read unvalidated annotations, so a malformed one (dotted, bad arity) is left to the def's own check.
def xae_xat_decl_tyname(texpr, tpset, smap) -> str:
    if ((texpr is None) or (not al_truthy(xae_type_expr_p(texpr, smap, tpset)))):
        return ""
    else:
        typ = xae_expand_type(texpr, smap, tpset, {}, {})
        if (symbolp(typ) and (not (typ is None))):
            nm = string_downcase(str(typ))
            if (nm in tpset):
                return ""
            elif al_equal(nm, "fixnum"):
                return "i64"
            elif al_equal(nm, "number"):
                return "num"
            elif al_equal(nm, "float"):
                return "f64"
            elif al_equal(nm, "string"):
                return "str"
            elif al_equal(nm, "symbol"):
                return "sym"
            elif al_equal(nm, "boolean"):
                return "bool"
            elif al_truthy(xae_impl_target_ok_p(nm, smap)):
                return nm
            elif ((xae_lookup_alias(nm, smap) is None) and
                al_equal(smap.get(string_to_symbol(("__typ_decl:" + nm))), 0)):
                return nm
            else:
                return ""
        else:
            return ""

# Returns the owning ADT type name of a registered variant symbol, or "" when `s` is not an ADT variant.
def xae_xat_dvar_owner(s: str, smap) -> str:
    hit = xae_dvar_lookup(s, smap)
    if (hit is None):
        return ""
    else:
        tg = head(hit)
        base = (
            (tg - ((tg - 1000) % 64))
            if (numberp(tg) and (not f64p(tg)) and al_truthy(xae_fix61p(tg)) and (tg >= 1000))
            else -1
        )
        nm = (smap.get(string_to_symbol(("__data_base:" + str(base)))) if (base >= 0) else None)
        if stringp(nm):
            return nm
        else:
            return ""

# Concrete type of a quoted literal datum, matching xa-tr-quote-ty in src/xa_comp_traits.aln.
def xae_xat_quote_ty(args) -> str:
    if (not pairp(args)):
        return ""
    else:
        q = head(args)
        if (q is None):
            return ""
        elif stringp(q):
            return "str"
        elif f64p(q):
            return "f64"
        elif numberp(q):
            if al_truthy(xae_fix61p(q)):
                return "i64"
            else:
                return ""
        elif symbolp(q):
            return "sym"
        else:
            return ""

# Tests whether every inferred type in a non-empty list equals `want`.
def xae_xat_all_ty_p(tys, want: str) -> bool:
    if (not pairp(tys)):
        return True
    elif al_equal(head(tys), want):
        return xae_xat_all_ty_p(tail(tys), want)
    else:
        return None

# Conservative static return type of an ordinary call: checks user-defined functions first (including
# untyped/forward definitions that shadow builtins), then constructors, ADT variants, and core builtins.
def xae_xat_call_ret_ty(hn: str, atys, smap) -> str:
    fk = string_to_symbol(("__xat_fn:" + hn))
    if (fk in smap):
        ret = smap.get(fk)
        if stringp(ret):
            return ret
        else:
            return ""
    elif ((al_len(hn) > 5) and
        al_equal(al_sub(hn, 0, 5), "make-") and
        (not (smap.get(string_to_symbol(("__stype:" + al_sub(hn, 5, al_len(hn))))) is None))):
        return al_sub(hn, 5, al_len(hn))
    else:
        own = xae_xat_dvar_owner(string_to_symbol(hn), smap)
        if (not al_equal(own, "")):
            return own
        elif (al_equal(hn, "len") or
            al_equal(hn, "fx+") or
            al_equal(hn, "fx-") or
            al_equal(hn, "fx*") or
            al_equal(hn, "fx/") or
            al_equal(hn, "string-find") or
            al_equal(hn, "int") or
            al_equal(hn, "byte")):
            return "i64"
        elif (al_equal(hn, "cat") or
            al_equal(hn, "str") or
            al_equal(hn, "sub") or
            al_equal(hn, "string-downcase") or
            al_equal(hn, "string-upcase") or
            al_equal(hn, "format-sexp")):
            return "str"
        elif al_equal(hn, "sym"):
            return "sym"
        elif (al_equal(hn, "f64+") or
            al_equal(hn, "f64-") or
            al_equal(hn, "f64*") or
            al_equal(hn, "f64/") or
            al_equal(hn, "float")):
            return "f64"
        elif (al_equal(hn, "null") or
            al_equal(hn, "pairp") or
            al_equal(hn, "vecp") or
            al_equal(hn, "mapp") or
            al_equal(hn, "numberp") or
            al_equal(hn, "stringp") or
            al_equal(hn, "symbolp") or
            al_equal(hn, "f64p") or
            al_equal(hn, "not") or
            al_equal(hn, "equal") or
            al_equal(hn, "eq") or
            al_equal(hn, "<") or
            al_equal(hn, ">") or
            al_equal(hn, "<=") or
            al_equal(hn, ">=") or
            al_equal(hn, "=") or
            al_equal(hn, "fx<") or
            al_equal(hn, "fx>") or
            al_equal(hn, "fx<=") or
            al_equal(hn, "fx>=") or
            al_equal(hn, "fx=") or
            al_equal(hn, "f64<") or
            al_equal(hn, "f64>") or
            al_equal(hn, "f64=")):
            return "bool"
        elif ((al_equal(hn, "+") or al_equal(hn, "-") or al_equal(hn, "*")) and pairp(atys)):
            if al_truthy(xae_xat_all_ty_p(atys, "i64")):
                return "i64"
            elif al_truthy(xae_xat_all_ty_p(atys, "f64")):
                return "f64"
            else:
                return ""
        else:
            return ""

# Adds the names a def/lambda/bind/mv-let parameter list introduces to the shadow/type map (skipping &rest).
def xae_xat_shadow_params(ps, sh, tpset, smap):
    if (not pairp(ps)):
        return sh
    else:
        p = head(ps)
        return xae_xat_shadow_params(tail(ps), (sh if al_truthy(xae_rest_marker_p(p)) else (map_put(sh, string_downcase(str(p)), "") if (symbolp(p) and (not (p is None))) else ((
            lambda ty:
                map_put(sh, string_downcase(str(head(p))), ty)
        )((xae_xat_decl_tyname(head(tail(p)), tpset, smap) if pairp(tail(p)) else "")) if (pairp(p) and symbolp(head(p)) and (not (head(p) is None))) else sh))), tpset, smap)

# Pushes every element (and dotted tail) of a sub-pattern list onto the pattern-binder extraction stack.
def xae_xat_pat_push(xs, stk):
    if (xs is None):
        return stk
    elif pairp(xs):
        return xae_xat_pat_push(tail(xs), cons(head(xs), stk))
    else:
        return cons(xs, stk)

# Extracts pattern-bound variable names into `sh` (mapped to unknown type "") so match/recv-match binders
# shadow generics, trait methods, and outer typed bindings without treating constructors or literals as binders.
def xae_xat_shadow_pat_loop(stk, sh, smap):
    if (stk is None):
        return sh
    else:
        p = head(stk)
        rem = tail(stk)
        if ((p is None) or al_eq(p, True) or numberp(p) or stringp(p)):
            return xae_xat_shadow_pat_loop(rem, sh, smap)
        elif symbolp(p):
            s = string_downcase(str(p))
            if (al_equal(s, "_") or
                al_equal(s, "nil") or
                al_equal(s, "t") or
                (not (xae_dvar_lookup(p, smap) is None))):
                return xae_xat_shadow_pat_loop(rem, sh, smap)
            else:
                return xae_xat_shadow_pat_loop(rem, map_put(sh, s, ""), smap)
        elif pairp(p):
            if (symbolp(head(p)) and
                al_truthy((
                    lambda hn:
                        (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit"))
                )(string_downcase(str(head(p)))))):
                return xae_xat_shadow_pat_loop(rem, sh, smap)
            else:
                return xae_xat_shadow_pat_loop(xae_xat_pat_push(tail(p), rem), sh, smap)
        else:
            return xae_xat_shadow_pat_loop(rem, sh, smap)

# Shadowing scope of one match/recv-match arm pattern: a bare top-level `else` catch-all binds nothing.
def xae_xat_shadow_pat(pat, sh, smap):
    if (symbolp(pat) and (not (pat is None)) and al_equal(string_downcase(str(pat)), "else")):
        return sh
    else:
        return xae_xat_shadow_pat_loop([pat], sh, smap)

# Concrete type one trait parameter or return demands at a statically known dispatch type `dty`, or "".
def xae_xat_trait_param_want(pty, tp: str, dty: str, smap) -> str:
    if (symbolp(pty) and (not (pty is None)) and al_equal(string_downcase(str(pty)), tp)):
        return dty
    else:
        return xae_xat_decl_tyname(pty, {}, smap)

# Rejects a trait-method call whose statically known arguments disagree with the trait signature at `dty`.
def xae_xat_chk_trait_args(ps, atys, tp: str, dty: str, hn: str, i: int, smap):
    if ((not pairp(ps)) or (not pairp(atys))):
        return True
    else:
        p = head(ps)
        want = (
            xae_xat_trait_param_want(head(tail(p)), tp, dty, smap)
            if (pairp(p) and pairp(tail(p)))
            else ""
        )
        got = head(atys)
        if ((not al_equal(want, "")) and
            (not al_equal(got, "")) and
            (not al_truthy(xae_tyname_sub_p(got, want)))):
            return xae_raise(("Type error: argument " + str(i) + " of trait method " + hn + " expects " + want + " but got " + got))
        else:
            return xae_xat_chk_trait_args(tail(ps), tail(atys), tp, dty, hn, al_wrap((i + 1)), smap)

# Resolves the unique type a constrained generic type parameter is bound to by statically typed args, each argument
# standing for the impl key its type selects under the first constraint trait (as at run time), joined up the
# i64 <: int <: num order; two keys that do not join (i64 and f64 impls both present) are the conflict error.
def xae_xat_chk_gen_tp_ty(ps, atys, tp: str, traits, smap, found: str) -> str:
    if ((not pairp(ps)) or (not pairp(atys))):
        return found
    else:
        p = head(ps)
        matches = (
            pairp(p) and
            (
                pairp(tail(p)) and
                (
                    symbolp(head(tail(p))) and
                    (al_bool((not (head(tail(p)) is None))) and al_equal(string_downcase(str(head(tail(p)))), tp))
                )
            )
        )
        got = (xae_xat_arg_key(head(traits), head(atys), smap) if (al_truthy(matches) and pairp(traits)) else (head(atys) if al_truthy(matches) else ""))
        if al_equal(got, ""):
            return xae_xat_chk_gen_tp_ty(tail(ps), tail(atys), tp, traits, smap, found)
        elif al_equal(found, ""):
            return xae_xat_chk_gen_tp_ty(tail(ps), tail(atys), tp, traits, smap, got)
        elif (not al_equal(xae_tyname_join(found, got), "")):
            return xae_xat_chk_gen_tp_ty(tail(ps), tail(atys), tp, traits, smap, xae_tyname_join(found, got))
        else:
            return xae_raise(("Type error: type parameter " + tp + " is bound to both " + found + " and " + got + " in the same call"))

# Checks statically known type-parameter bindings of a constrained generic call for conflicts and missing impls.
def xae_xat_chk_gen_impls(cns, ps, atys, smap, chk_impls: bool):
    if (not pairp(cns)):
        return True
    else:
        tp = head(head(cns))
        ty = xae_xat_chk_gen_tp_ty(ps, atys, tp, tail(head(cns)), smap, "")
        if (al_truthy(chk_impls) and (not al_equal(ty, ""))):
            xae_tcon_chk_traits(tail(head(cns)), tp, ty, smap)
        else:
            True
        return xae_xat_chk_gen_impls(tail(cns), ps, atys, smap, chk_impls)

# Static impl key of one statically typed argument: the impl its type selects, else the type itself ("" unknown).
def xae_xat_arg_key(tr: str, ty: str, smap) -> str:
    if al_equal(ty, ""):
        return ""
    else:
        k = xae_trait_resolve_name(tr, ty, smap)
        if (k is None):
            return ty
        else:
            return k

# Joins the static impl keys of the arguments declared with the trait's type variable (unknown ones skipped), or ""
# on conflict; the static mirror of xae-trait-join-keys.
def xae_xat_join_keys(ps, atys, tp: str, tr: str, smap, acc: str) -> str:
    if ((not pairp(ps)) or (not pairp(atys))):
        return acc
    else:
        p = head(ps)
        k = (
            xae_xat_arg_key(tr, head(atys), smap)
            if (pairp(p) and
                pairp(tail(p)) and
                symbolp(head(tail(p))) and
                (not (head(tail(p)) is None)) and
                al_equal(string_downcase(str(head(tail(p)))), tp))
            else ""
        )
        if al_equal(k, ""):
            return xae_xat_join_keys(tail(ps), tail(atys), tp, tr, smap, acc)
        elif al_equal(acc, ""):
            return xae_xat_join_keys(tail(ps), tail(atys), tp, tr, smap, k)
        elif al_equal(xae_tyname_join(acc, k), ""):
            return ""
        else:
            return xae_xat_join_keys(tail(ps), tail(atys), tp, tr, smap, xae_tyname_join(acc, k))

# Static dispatch type of a trait call, mirroring xae-trait-disp-key: the joined key of the type-variable arguments
# when it joins, else the self argument's static type ("" when unknown).
def xae_xat_disp_ty(ps, atys, tp: str, tr: str, self: int, got: int, smap) -> str:
    j = xae_xat_join_keys(ps, atys, tp, tr, smap, "")
    if (not al_equal(j, "")):
        return j
    elif ((self >= 0) and (self < got)):
        return nth(self, atys)
    else:
        return ""

# Audits one call head: checks unshadowed trait methods (arity, missing impl when `chk-impls`, arg types) and
# constrained generics (arity, inferability, conflicting/missing impls), returning the inferred concrete type.
def xae_xat_audit_call(hn: str, args, atys, sh, smap, chk_impls: bool) -> str:
    if (hn in sh):
        return ""
    else:
        tr = xae_trait_of_method(hn, smap)
        if (not (tr is None)):
            trec = xae_lookup_trait(tr, smap)
            mrec = (None if (trec is None) else xae_trait_method_rec(al_at(trec, 2), hn))
            if (mrec is None):
                return ""
            else:
                ps = al_at(mrec, 1)
                ret = al_at(mrec, 2)
                self = al_at(mrec, 4)
                ar = al_at(mrec, 5)
                tp = al_at(trec, 1)
                got = xae_proper_list_len_loop(args, 0)
                if (not al_num_eq(got, ar)):
                    return xae_raise(("Type error: trait method " + hn + " expects " + str(ar) + " arguments"))
                elif al_truthy(xae_t15_mp_trait_p(trec)):
                    return ""
                else:
                    dty = xae_xat_disp_ty(ps, atys, tp, tr, self, got, smap)
                    if (al_truthy(chk_impls) and
                        (not al_equal(dty, "")) and
                        (xae_trait_resolve_name(tr, dty, smap) is None)):
                        xae_raise(("Type error: type " + dty + " does not implement trait " + tr + " (calling trait method " + hn + ")"))
                    else:
                        True
                    xae_xat_chk_trait_args(ps, atys, tp, dty, hn, 1, smap)
                    return xae_xat_trait_param_want(ret, tp, dty, smap)
        else:
            cns = smap.get(string_to_symbol(("__xat_gcons:" + hn)))
            if (cns is None):
                return xae_xat_call_ret_ty(hn, atys, smap)
            else:
                ps = smap.get(string_to_symbol(("__xat_gparams:" + hn)))
                declared = xae_proper_list_len_loop(ps, 0)
                got = xae_proper_list_len_loop(args, 0)
                if (not al_num_eq(declared, got)):
                    return xae_raise(("Type error: constrained generic " + hn + " expects " + str(declared) + " arguments"))
                else:
                    xae_xat_chk_cons(cns, ps, args, hn, smap)
                    xae_xat_chk_gen_impls(cns, ps, atys, smap, chk_impls)
                    ret = smap.get(string_to_symbol(("__xat_fn:" + hn)))
                    if stringp(ret):
                        return ret
                    else:
                        return ""

# Audits a list of call arguments in order, returning their inferred static type names.
def xae_xat_audit_args(fs, sh, smap, chk_impls: bool, acc):
    if (not pairp(fs)):
        return reverse(acc)
    else:
        ty = xae_xat_audit_form(head(fs), sh, smap, chk_impls)
        return xae_xat_audit_args(tail(fs), sh, smap, chk_impls, cons(ty, acc))

# Audits the steps of a `->>` pipeline, including bare-symbol steps, threading the prior expression and type as
# each step's trailing argument.
def xae_xat_audit_thread(steps, cur_expr, cur_ty: str, sh, smap, chk_impls: bool) -> str:
    if (not pairp(steps)):
        return cur_ty
    else:
        s = head(steps)
        if (symbolp(s) and (not (s is None))):
            hn = string_downcase(str(s))
            nt = xae_xat_audit_call(hn, [cur_expr], [cur_ty], sh, smap, chk_impls)
            return xae_xat_audit_thread(tail(steps), [s, cur_expr], nt, sh, smap, chk_impls)
        elif (pairp(s) and al_truthy(xae_proper_list_p(s)) and symbolp(head(s)) and (not (head(s) is None))):
            hn = string_downcase(str(head(s)))
            if (al_equal(hn, "quote") or al_equal(hn, "quasiquote")):
                return xae_xat_audit_thread(tail(steps), s, "", sh, smap, chk_impls)
            else:
                atys0 = xae_xat_audit_args(tail(s), sh, smap, chk_impls, None)
                args = append(tail(s), [cur_expr])
                atys = append(atys0, [cur_ty])
                nt = xae_xat_audit_call(hn, args, atys, sh, smap, chk_impls)
                return xae_xat_audit_thread(tail(steps), cons(head(s), args), nt, sh, smap, chk_impls)
        else:
            xae_xat_audit_form(s, sh, smap, chk_impls)
            return xae_xat_audit_thread(tail(steps), s, "", sh, smap, chk_impls)

# Audits `case` clause bodies while leaving each clause's literal datum key list alone.
def xae_xat_audit_case_cls(cls, sh, smap, chk_impls: bool):
    if (not pairp(cls)):
        return True
    else:
        if pairp(head(cls)):
            xae_xat_audit_seq(tail(head(cls)), sh, smap, chk_impls)
        else:
            ""
        return xae_xat_audit_case_cls(tail(cls), sh, smap, chk_impls)

# Audits `cond` clauses as expression lists rather than calls, returning the common type if all arms agree.
def xae_xat_audit_cond_cls(cls, sh, smap, chk_impls: bool, cur: str, first: bool) -> str:
    if (not pairp(cls)):
        if al_truthy(first):
            return ""
        else:
            return cur
    else:
        cl = head(cls)
        ty = (xae_xat_audit_seq(cl, sh, smap, chk_impls) if pairp(cl) else "")
        next = (ty if al_truthy(first) else (cur if ((not al_equal(cur, "")) and al_equal(cur, ty)) else ""))
        return xae_xat_audit_cond_cls(tail(cls), sh, smap, chk_impls, next, None)

# Audits `match` / `recv-match` arms (including `:when` guards and `recv-match` `(:after ms)` timeouts) with
# per-arm pattern-bound variables shadowing outer generics, trait methods, and typed locals.
def xae_xat_audit_match_cls(cls, is_recv: bool, sh, smap, chk_impls: bool):
    if (not pairp(cls)):
        return True
    else:
        cl = head(cls)
        if pairp(cl):
            pat = head(cl)
            crem = tail(cl)
            if (al_truthy(is_recv) and
                pairp(pat) and
                symbolp(head(pat)) and
                al_equal(string_downcase(str(head(pat))), ":after") and
                pairp(tail(pat))):
                xae_xat_audit_form(head(tail(pat)), sh, smap, chk_impls)
                xae_xat_audit_seq(crem, sh, smap, chk_impls)
            else:
                sh2 = xae_xat_shadow_pat(pat, sh, smap)
                if (pairp(crem) and
                    symbolp(head(crem)) and
                    al_equal(string_downcase(str(head(crem))), ":when") and
                    pairp(tail(crem))):
                    xae_xat_audit_form(head(tail(crem)), sh2, smap, chk_impls)
                    xae_xat_audit_seq(tail(tail(crem)), sh2, smap, chk_impls)
                else:
                    xae_xat_audit_seq(crem, sh2, smap, chk_impls)
        else:
            ""
        return xae_xat_audit_match_cls(tail(cls), is_recv, sh, smap, chk_impls)

# Audits `let` / `par-let` / `let*` bindings: `let` and `par-let` audit every RHS under `outer-sh` before adding
# any new name, while `let*` adds each name sequentially after auditing its own RHS.
def xae_xat_audit_let_bnds(bnds, outer_sh, cur_sh, is_star: bool, smap, chk_impls: bool):
    if (not pairp(bnds)):
        return cur_sh
    else:
        b = head(bnds)
        if (not pairp(b)):
            return xae_xat_audit_let_bnds(tail(bnds), outer_sh, cur_sh, is_star, smap, chk_impls)
        else:
            lhs = head(b)
            nm = (string_downcase(str(lhs)) if (symbolp(lhs) and (not (lhs is None))) else (string_downcase(str(head(lhs))) if (pairp(lhs) and symbolp(head(lhs)) and (not (head(lhs) is None))) else ""))
            dty = (xae_xat_decl_tyname(head(tail(lhs)), {}, smap) if (pairp(lhs) and pairp(tail(lhs))) else "")
            rhs_sh = (cur_sh if al_truthy(is_star) else outer_sh)
            rhs_ty = (xae_xat_audit_seq(tail(b), rhs_sh, smap, chk_impls) if pairp(tail(b)) else "")
            vty = (dty if (not al_equal(dty, "")) else rhs_ty)
            next_sh = (cur_sh if al_equal(nm, "") else map_put(cur_sh, nm, vty))
            return xae_xat_audit_let_bnds(tail(bnds), outer_sh, next_sh, is_star, smap, chk_impls)

# Walks depth-0 unquote holes inside a quasiquote template for static trait/generic checks.
def xae_xat_audit_qq(q, depth: int, sh, smap, chk_impls: bool):
    if (not pairp(q)):
        return True
    elif (symbolp(head(q)) and pairp(tail(q)) and (tail(tail(q)) is None)):
        hn = string_downcase(str(head(q)))
        if (al_equal(hn, "unquote") or al_equal(hn, "unquote-splicing")):
            if al_num_eq(depth, 0):
                xae_xat_audit_form(head(tail(q)), sh, smap, chk_impls)
                return True
            else:
                return xae_xat_audit_qq(head(tail(q)), al_wrap((depth - 1)), sh, smap, chk_impls)
        elif al_equal(hn, "quasiquote"):
            return xae_xat_audit_qq(head(tail(q)), al_wrap((depth + 1)), sh, smap, chk_impls)
        else:
            xae_xat_audit_qq(head(q), depth, sh, smap, chk_impls)
            return xae_xat_audit_qq(tail(q), depth, sh, smap, chk_impls)
    else:
        xae_xat_audit_qq(head(q), depth, sh, smap, chk_impls)
        return xae_xat_audit_qq(tail(q), depth, sh, smap, chk_impls)

# Walks one body form for static trait/generic checks (bare trait/generic values, wrong arity, arg-type
# mismatches, uninferable generics, and missing impls) while respecting every lexical binding scope.
def xae_xat_audit_form(f, sh, smap, chk_impls: bool) -> str:
    if (f is None):
        return ""
    elif al_eq(f, True):
        return "bool"
    elif stringp(f):
        return "str"
    elif f64p(f):
        return "f64"
    elif numberp(f):
        if al_truthy(xae_fix61p(f)):
            return "i64"
        else:
            return ""
    elif symbolp(f):
        s = string_downcase(str(f))
        if (s in sh):
            return al_map_get_or(sh, s, "")
        elif (not (xae_trait_of_method(s, smap) is None)):
            return xae_raise(("Unbound variable: " + str(f)))
        elif (not (smap.get(string_to_symbol(("__xat_gcons:" + s))) is None)):
            return xae_raise(("Unbound variable: " + str(f)))
        else:
            return ""
    elif (not pairp(f)):
        return ""
    elif (not al_truthy(xae_proper_list_p(f))):
        return ""
    elif (not (symbolp(head(f)) and (not (head(f) is None)))):
        xae_xat_audit_seq(f, sh, smap, chk_impls)
        return ""
    else:
        hn = string_downcase(str(head(f)))
        rest = tail(f)
        if al_equal(hn, "quote"):
            return xae_xat_quote_ty(rest)
        elif al_equal(hn, "pack-dyn"):
            if (pairp(rest) and pairp(tail(rest))):
                xae_xat_audit_form(head(tail(rest)), sh, smap, chk_impls)
            else:
                ""
            return ""
        elif (al_equal(hn, "__xa_vec_lit") or al_equal(hn, "ffi-callback")):
            return ""
        elif al_equal(hn, "quasiquote"):
            if pairp(rest):
                xae_xat_audit_qq(head(rest), 0, sh, smap, chk_impls)
            else:
                True
            return ""
        elif al_equal(hn, "match"):
            if pairp(rest):
                xae_xat_audit_form(head(rest), sh, smap, chk_impls)
                xae_xat_audit_match_cls(tail(rest), None, sh, smap, chk_impls)
            else:
                True
            return ""
        elif al_equal(hn, "recv-match"):
            xae_xat_audit_match_cls(rest, True, sh, smap, chk_impls)
            return ""
        elif al_equal(hn, "case"):
            if pairp(rest):
                xae_xat_audit_form(head(rest), sh, smap, chk_impls)
                xae_xat_audit_case_cls(tail(rest), sh, smap, chk_impls)
            else:
                True
            return ""
        elif al_equal(hn, "cond"):
            return xae_xat_audit_cond_cls(rest, sh, smap, chk_impls, "", True)
        elif (al_equal(hn, "let") or al_equal(hn, "let*") or al_equal(hn, "par-let")):
            if pairp(rest):
                sh2 = xae_xat_audit_let_bnds(head(rest), sh, sh, al_equal(hn, "let*"), smap, chk_impls)
                return xae_xat_audit_seq(tail(rest), sh2, smap, chk_impls)
            else:
                return ""
        elif (al_equal(hn, "bind") or al_equal(hn, "mv-let")):
            if (pairp(rest) and pairp(tail(rest))):
                xae_xat_audit_form(head(tail(rest)), sh, smap, chk_impls)
                return xae_xat_audit_seq(tail(tail(rest)), xae_xat_shadow_params(head(rest), sh, {}, smap), smap, chk_impls)
            else:
                return ""
        elif al_equal(hn, "lambda"):
            if pairp(rest):
                after = tail(rest)
                body = (
                    tail(tail(after))
                    if (pairp(after) and
                        symbolp(head(after)) and
                        al_equal(string_downcase(str(head(after))), "->") and
                        pairp(tail(after)))
                    else after
                )
                xae_xat_audit_seq(body, xae_xat_shadow_params(head(rest), sh, {}, smap), smap, chk_impls)
            else:
                ""
            return ""
        elif al_equal(hn, "->>"):
            if pairp(rest):
                t0 = xae_xat_audit_form(head(rest), sh, smap, chk_impls)
                return xae_xat_audit_thread(tail(rest), head(rest), t0, sh, smap, chk_impls)
            else:
                return ""
        elif al_equal(hn, "if"):
            atys = xae_xat_audit_args(rest, sh, smap, chk_impls, None)
            if (al_num_eq(xae_proper_list_len_loop(atys, 0), 3) and
                (not al_equal(head(tail(atys)), "")) and
                al_equal(head(tail(atys)), nth(2, atys))):
                return head(tail(atys))
            else:
                return ""
        elif (al_equal(hn, "progn") or al_equal(hn, "with-arena") or al_equal(hn, "catch-return")):
            return xae_xat_audit_seq(rest, sh, smap, chk_impls)
        elif (al_equal(hn, "and") or al_equal(hn, "or")):
            xae_xat_audit_seq(rest, sh, smap, chk_impls)
            return ""
        else:
            atys = xae_xat_audit_args(rest, sh, smap, chk_impls, None)
            return xae_xat_audit_call(hn, rest, atys, sh, smap, chk_impls)

# Walks a sequence of expression forms, returning the inferred static type of the last expression (or "").
def xae_xat_audit_seq(fs, sh, smap, chk_impls: bool) -> str:
    if (not pairp(fs)):
        return ""
    else:
        ty = xae_xat_audit_form(head(fs), sh, smap, chk_impls)
        if pairp(tail(fs)):
            return xae_xat_audit_seq(tail(fs), sh, smap, chk_impls)
        else:
            return ty

# Audits the body and contract clauses of one def or impl method under its parameter shadow/type map.
def xae_xat_audit_def_parts(body, reqs, ens, decs, sh, rty: str, smap, chk_impls: bool):
    xae_xat_audit_seq(reqs, sh, smap, chk_impls)
    xae_xat_audit_seq(decs, sh, smap, chk_impls)
    xae_xat_audit_seq(body, sh, smap, chk_impls)
    if pairp(ens):
        xae_xat_audit_seq(ens, map_put(sh, "result", rty), smap, chk_impls)
    else:
        ""
    return True

