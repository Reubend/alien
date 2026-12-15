# [Alien pure view (python) | 158 fns, 0 structs | 0 effectful]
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
def al_at(v, i):  # at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
    if v is None: return None
    return v.encode("utf-8", "surrogateescape")[i] if isinstance(v, str) else v[i]
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")

# Marker spec heads the checker types itself.
def xa_mty_spec_p(q):
    return (
        (
            (
                xa_str_in(
                    str(head(q)),
                    "__xa_many",
                    "__xa_mty",
                    "__xa_msrc",
                    "__xa_mexh",
                    "__xa_nn",
                    "__xa_mdflt",
                    "__xa_mfld",
                    "__xa_mchk",
                    "__xa_mor"
                )
                if (not (head(q) is None))
                else None
            )
            if symbolp(head(q))
            else None
        )
        if pairp(q)
        else None
    )

# Spec of a Wave-T18 marker `(__xa_uniq nil e nil (quote spec))` given its argument list, else nil.
def xa_mty_marker_spec(args):
    if (pairp(args) and
        (head(args) is None) and
        pairp(tail(args)) and
        pairp(tail(tail(args))) and
        (nth(2, args) is None) and
        pairp(tail(tail(tail(args)))) and
        (tail(tail(tail(tail(args)))) is None)):
        q = nth(3, args)
        if (pairp(q) and
            al_equal(head(q), sym("quote")) and
            pairp(tail(q)) and
            al_truthy(xa_mty_spec_p(nth(1, q)))):
            return nth(1, q)
        else:
            return None
    else:
        return None

# True for a marker whose wrapped code the legacy mono pass types as written (a typed match chain, a field
# default, or an or-pattern binder cascade); the other markers wrap compiler reads the legacy pass leaves unknown.
def xa_mty_legacy_inner_p(args):
    spec = xa_mty_marker_spec(args)
    return (xa_str_in(str(head(spec)), "__xa_mexh", "__xa_mdflt", "__xa_mor") if pairp(spec) else None)

# Explicit-stack flattening of a type into its members: `or`, `?` and the two-sided fold union `("u" init ret)` (whose
# value is either side) are spread, `?` adds `"nil"`; `any` is nil.
def xa_mty_members_loop(stk, subst, acc):
    if (stk is None):
        return reverse(acc)
    else:
        d = xa_gtyp_deref(head(stk), subst)
        rem = tail(stk)
        if (pairp(d) and al_equal(head(d), "?")):
            return xa_mty_members_loop(cons(nth(1, d), cons("nil", rem)), subst, acc)
        elif (pairp(d) and al_equal(head(d), "or") and pairp(nth(1, d))):
            return xa_mty_members_loop(xa_append_fast(nth(1, d), rem), subst, acc)
        elif (pairp(d) and al_equal(head(d), "u")):
            return xa_mty_members_loop(cons(nth(1, d), cons(nth(2, d), rem)), subst, acc)
        elif al_truthy(xa_air_h2l_bce_mem_p(d, acc)):
            return xa_mty_members_loop(rem, subst, acc)
        else:
            return xa_mty_members_loop(rem, subst, cons(d, acc))

# Members of type `t0`.
def xa_mty_members(t0, subst):
    return xa_mty_members_loop([t0], subst, None)

# Nominal (struct or ADT) name a member denotes, else nil.
def xa_mty_nom(m):
    if (stringp(m) and al_truthy(xa_typ_is_struct_p(m))):
        return al_sub(m, 7, al_len(m))
    elif (pairp(m) and
        al_equal(head(m), "g") and
        stringp(nth(1, m)) and
        (xa_gtrec_name_p(nth(1, m)) is None) and
        (xa_str_in(nth(1, m), "vec", "list", "pvec", "map", "pair", "tuple", "pid", "future") is None)):
        return nth(1, m)
    else:
        return None

# Variant classes `"D:<variant>"` of an ADT's raw variant list.
def xa_mty_var_classes(rawvars, acc):
    if (rawvars is None):
        return reverse(acc)
    else:
        v = head(rawvars)
        return xa_mty_var_classes(tail(rawvars), cons(("D:" + string_downcase(str((head(v) if pairp(v) else v)))), acc))

# Classes of a nominal: one per variant for an ADT, `"S"` for a struct.
def xa_mty_nom_classes(nm, st0):
    tm = xa_sb_get_val((" ?typmeta:" + nm), st0)
    if (pairp(tm) and al_truthy(nth(3, tm))):
        return xa_mty_var_classes(nth(2, tm), None)
    else:
        return ["S"]

# Classes a base-type string occupies (`"__unk__"` is an opaque unknown value of any runtime class).
def xa_mty_base_classes(m, st0):
    if al_equal(m, "__unk__"):
        return ["ANY"]
    elif al_truthy(xa_nt_code_p(m)):
        return xa_mty_nt_classes(xa_nt_code_name(m), st0)
    elif al_truthy(xa_str_in(m, "i64", "fixnum")):
        return ["FIX"]
    elif al_truthy(xa_str_in(m, "int", "integer")):
        return ["FIX", "BIG"]
    elif al_truthy(xa_str_in(m, "num", "number")):
        return ["FIX", "BIG", "F64"]
    elif al_equal(m, "f64"):
        return ["F64"]
    elif al_equal(m, "str"):
        return ["STR"]
    elif al_equal(m, "sym"):
        return ["SYM", "T"]
    elif al_truthy(xa_sym_lit_p(m)):
        return [("SYM:" + xa_sym_lit_name(m))]
    elif al_equal(m, "bool"):
        return ["T", "NIL"]
    elif al_equal(m, "nil"):
        return ["NIL"]
    elif al_equal(m, "list"):
        return ["NIL", "PAIR"]
    elif al_equal(m, "pair"):
        return ["PAIR"]
    elif al_truthy(xa_str_in(m, "vec", "tuple")):
        return ["VEC"]
    elif al_equal(m, "pvec"):
        return ["PVEC"]
    elif al_equal(m, "map"):
        return ["MAP"]
    elif al_truthy(xa_typ_is_struct_p(m)):
        return xa_mty_nom_classes(al_sub(m, 7, al_len(m)), st0)
    else:
        return [("K:" + m)]

# Classes of a newtype member: those of its erased base (a newtype has no runtime identity of its own), member by
# member (`xa-nt-members` spreads a nullable or union base), so a newtype over a record is a map.
def xa_mty_nt_classes(n, st0):
    return xa_mty_nt_cls_loop(xa_nt_members(xa_nte_name_code(n, st0)), st0, None)

# Classes of erased base member codes `cs`; an unknown, parametric or compound member is `"ANY"`.
def xa_mty_nt_cls_loop(cs, st0, acc):
    if (cs is None):
        return acc
    else:
        s = xa_mty_nt_base_str(head(cs))
        return xa_mty_nt_cls_loop(tail(cs), st0, (cons("ANY", acc) if (s is None) else xa_append_fast(xa_mty_base_classes(s, st0), acc)))

# Base-type string the class and kind tables read for one erased newtype base member (a mono code): `i64` for the
# fixnum code, `map` for a record, `tuple` for a tuple, the kind of a length-indexed vector; nil when unknown,
# parametric, nullable or compound.
def xa_mty_nt_base_str(c):
    if al_equal(c, 1):
        return "i64"
    elif (stringp(c) is None):
        return None
    elif al_truthy(xa_typ_rec_code_p(c)):
        return "map"
    elif al_truthy(xa_typ_is_tup_p(c)):
        return "tuple"
    elif al_truthy(xa_typ_is_vecn_p(c)):
        return xa_typ_vecn_kind(c)
    elif al_truthy(xa_typ_is_opt_p(c)):
        return None
    else:
        return c

# Whether newtype pattern member `n` may accept class `cls`: exactly when its erased base's test does. The base test
# sees the member's runtime value, so a newtype member is read through its own erased base; a base the runtime test
# cannot check (`xa-mty-nt-test-all-p`) passes every value.
def xa_mty_nt_may_p(n, m, cls, cx):
    c = xa_nte_name_code(n, nth(1, cx))
    rm = xa_mty_nt_rt_member(m, nth(1, cx))
    if al_truthy(xa_mty_nt_test_all_p(c)):
        return True
    elif al_equal(c, 1):
        return xa_mty_str_may_p("i64", rm, cls, cx)
    else:
        return xa_mty_str_may_p(c, rm, cls, cx)

# True when the runtime test of a newtype over erased base code `c` (`xa-nt-rep-test`) is `t`: the base has no
# primitive guard and is no struct or ADT (a record, tuple, `bool`, nullable, union or parametric base).
def xa_mty_nt_test_all_p(c):
    if al_equal(c, 1):
        return None
    elif stringp(c):
        return (
            al_bool((xa_air_l_cmod_prim_guard_expr(sym("v"), c) is None)) and
            al_bool((xa_typ_is_struct_p(c) is None))
        )
    else:
        return True

# Runtime view of a member for a base test: a newtype member (nominal code or generic term) carries no identity of
# its own, so it reads as its erased base code (`P2` over struct `Pt` reads as `struct:pt`); other members are kept.
def xa_mty_nt_rt_member(m, st0):
    if al_truthy(xa_mty_nt_member_p(m, st0)):
        return xa_nte_name_code((xa_nt_code_name(m) if stringp(m) else nth(1, m)), st0)
    else:
        return m

# True when a value of member `m` may carry the runtime identity of struct or ADT `nm`, the member read through its
# runtime view (`xa-mty-nt-rt-member`) with every nullable or union member of it spread (`xa-nt-members`), so a
# newtype over `(? Pt)` or `(or Pt str)` carries `Pt` exactly as one over `Pt` does; an unknown base (`0`, a
# parametric one included) may carry any.
def xa_mty_rt_nom_p(m, nm, st0):
    return xa_mty_rt_nom_loop(xa_nt_members(xa_mty_nt_rt_member(m, st0)), nm)

# True when some member code of `cs` denotes the struct or ADT `nm` or is unknown.
def xa_mty_rt_nom_loop(cs, nm):
    if (cs is None):
        return None
    elif (al_equal(head(cs), 0) or al_equal(xa_mty_nom(head(cs)), nm)):
        return True
    else:
        return xa_mty_rt_nom_loop(tail(cs), nm)

# True for a newtype member, a nominal code or a generic newtype term: it is erased to its base, so every test of
# that base (a type, struct or variant pattern, a predicate) passes its values as it passes the base's own.
def xa_mty_nt_member_p(m, st0):
    return al_or(
        xa_nt_code_p(m),
        lambda: (
            pairp(m) and
            (
                al_equal(head(m), "g") and
                (stringp(nth(1, m)) and al_bool((not (xa_nt_rep(nth(1, m), st0) is None))))
            )
        )
    )

# Runtime classes of one member; unknown and parametric members are `"ANY"`.
def xa_mty_classes(m, st0):
    if (m is None):
        return ["ANY"]
    elif stringp(m):
        return xa_mty_base_classes(m, st0)
    elif (pairp(m) and (al_equal(head(m), "g") or al_equal(head(m), "m"))):
        nm = nth(1, m)
        if (not (xa_nt_rep(nm, st0) is None)):
            return xa_mty_nt_classes(nm, st0)
        elif al_truthy(xa_gtrec_name_p(nm)):
            return ["R"]
        elif al_equal(nm, "list"):
            return ["NIL", "PAIR"]
        elif al_equal(nm, "pair"):
            return ["PAIR"]
        elif al_truthy(xa_str_in(nm, "vec", "tuple")):
            return ["VEC"]
        elif al_equal(nm, "pvec"):
            return ["PVEC"]
        elif al_equal(nm, "map"):
            return ["MAP"]
        elif al_truthy(xa_str_in(nm, "pid", "future")):
            return [("K:" + nm)]
        else:
            return xa_mty_nom_classes(nm, st0)
    elif (pairp(m) and al_equal(head(m), "h")):
        if al_equal(nth(1, m), "vec"):
            return ["VEC"]
        else:
            return ["NIL", "PAIR"]
    elif (pairp(m) and al_equal(head(m), "vn")):
        if al_equal(nth(1, m), "vec"):
            return ["VEC"]
        else:
            return [("K:" + nth(1, m))]
    elif (pairp(m) and al_equal(head(m), "fn")):
        return ["K:fn"]
    else:
        return ["ANY"]

# Atoms `(index . class)` of members `ms`.
def xa_mty_atoms(ms, i, st0, acc):
    if (ms is None):
        return reverse(acc)
    else:
        return xa_mty_atoms(tail(ms), (i + 1), st0, xa_air_rt_qval_push_elems(xa_mty_classes(head(ms), st0), i, acc))

# True when an atom list holds an `"ANY"` atom.
def xa_mty_has_any_p(atoms):
    if (atoms is None):
        return None
    elif al_equal(tail(head(atoms)), "ANY"):
        return True
    else:
        return xa_mty_has_any_p(tail(atoms))

# True when string `s` starts with `pfx`.
def xa_mty_pfx_p(s, pfx):
    return ((string_eq_at(s, 0, pfx) if (al_len(s) >= al_len(pfx)) else None) if stringp(s) else None)

# True when any raw type on worklist `stk` (outside quotes) contains an inline refinement spec `(Base binder pred ...)`.
def xa_mty_has_inline_ref_p(stk):
    if (stk is None):
        return None
    elif (pairp(head(stk)) is None):
        return xa_mty_has_inline_ref_p(tail(stk))
    elif al_equal(xa_mpat_hn(head(stk)), "quote"):
        return xa_mty_has_inline_ref_p(tail(stk))
    elif al_truthy(xa_mpat_refine_form_p(head(stk))):
        return True
    elif al_truthy(xa_asm_proper_list_p(head(stk))):
        return xa_mty_has_inline_ref_p(xa_append_fast(tail(head(stk)), tail(stk)))
    else:
        return xa_mty_has_inline_ref_p(tail(stk))

# Explicit-stack stripper replacing inline refinement specs `(Base binder pred ...)` with `Base` (outside quotes).
def xa_mty_strip_iref_eval(rt, kstk):
    if (pairp(rt) is None):
        return xa_mty_strip_iref_cont(rt, kstk)
    elif al_equal(xa_mpat_hn(rt), "quote"):
        return xa_mty_strip_iref_cont(rt, kstk)
    elif al_truthy(xa_mpat_refine_form_p(rt)):
        return xa_mty_strip_iref_cont(head(rt), kstk)
    elif (al_truthy(xa_asm_proper_list_p(rt)) and pairp(tail(rt))):
        return xa_mty_strip_iref_eval(nth(1, rt), cons([[head(rt)], tail(tail(rt))], kstk))
    else:
        return xa_mty_strip_iref_cont(rt, kstk)

# Continuation step of `xa-mty-strip-iref-eval` rebuilding stripped compound raw types.
def xa_mty_strip_iref_cont(val, kstk):
    if (kstk is None):
        return val
    else:
        fr = head(kstk)
        ndone = cons(val, nth(0, fr))
        todo = nth(1, fr)
        if pairp(todo):
            return xa_mty_strip_iref_eval(head(todo), cons([ndone, tail(todo)], tail(kstk)))
        else:
            return xa_mty_strip_iref_cont(reverse(ndone), tail(kstk))

# Evaluates a raw pattern type into `(term . refined-p)`; the expander wraps types naming a refined alias in
# `(__xa_refined T)`, and inline refinement specs `(Base binder pred ...)` strip to `Base` while marking `refined-p`.
def xa_mty_ty_term(rawt, cx):
    if al_equal(xa_mpat_hn(rawt), "__xa_refined"):
        return cons(xa_gtyp_deref(xa_gtyp_raw_eval(nth(1, rawt), nth(2, cx), nth(1, cx), None), None), True)
    elif al_truthy(xa_mty_has_inline_ref_p([rawt])):
        return cons(
            xa_gtyp_deref(
                xa_gtyp_raw_eval(xa_mty_strip_iref_eval(rawt, None), nth(2, cx), nth(1, cx), None),
                None
            ),
            True
        )
    else:
        return cons(xa_gtyp_deref(xa_gtyp_raw_eval(rawt, nth(2, cx), nth(1, cx), None), None), None)

# True when member `m` is statically a subtype of `tm`. `any` is never a subtype of a narrower type, and neither is a
# member with an `any` hole (`(vec any)`, `(fn (any) i64)`) unless it equals `tm`: gradual unification would accept
# it, but the runtime test checks no element, so the pattern would launder `any` into the narrower type.
def xa_mty_sub_p(m, tm, cx):
    if ((tm is None) or al_truthy(xa_gtyp_ea_p(tm))):
        return True
    elif ((m is None) or al_truthy(xa_gtyp_ea_p(m)) or al_equal(m, "__unk__")):
        return None
    elif al_equal(m, tm):
        return True
    elif al_truthy(xa_mty_holes_p([m], nth(0, cx), 0)):
        return None
    else:
        return al_bool((not (head(xa_gtyp_unify_one(m, tm, nth(3, cx))) is None)))

# True when a type term holds an `any` (nil), heterogeneous (`"__het__"`) or unresolved variable slot below its top
# level (a length-indexed vector's element included), or is a bare container (`vec`, `list`, `map`, `fn`, ...)
# whose elements are unknown.
def xa_mty_holes_p(stk, subst, n):
    if ((stk is None) or (n > 4096)):
        return None
    else:
        d = xa_gtyp_deref(head(stk), subst)
        rem = tail(stk)
        if ((n > 0) and (d is None)):
            return True
        elif (pairp(d) and
            al_truthy(xa_str_in(head(d), "g", "h", "m")) and
            pairp(tail(d)) and
            pairp(tail(tail(d)))):
            if (al_truthy(xa_air_dual_str_mem_p(None, nth(2, d))) or
                al_truthy(xa_air_dual_str_mem_p("__het__", nth(2, d)))):
                return True
            else:
                return xa_mty_holes_p(xa_append_fast(nth(2, d), rem), subst, (n + 1))
        elif (pairp(d) and al_equal(head(d), "fn")):
            if (al_truthy(xa_air_dual_str_mem_p(None, nth(1, d))) or (nth(2, d) is None)):
                return True
            else:
                return xa_mty_holes_p(cons(nth(2, d), xa_append_fast(nth(1, d), rem)), subst, (n + 1))
        elif al_truthy(xa_gtyp_vn_p(d)):
            if ((xa_gtyp_deref(nth(2, d), subst) is None) or al_equal(nth(2, d), "__het__")):
                return True
            else:
                return xa_mty_holes_p(cons(nth(2, d), rem), subst, (n + 1))
        elif (pairp(d) and al_truthy(xa_str_in(head(d), "?", "or", "u"))):
            return xa_mty_holes_p(xa_append_fast(xa_mty_members(d, subst), rem), subst, (n + 1))
        elif (pairp(d) and al_equal(head(d), "uv")):
            return True
        elif (stringp(d) and
            al_truthy(xa_str_in(d, "vec", "list", "map", "pvec", "pair", "tuple", "fn", "pid", "future"))):
            return True
        else:
            return xa_mty_holes_p(rem, subst, (n + 1))

# True when a type carries an effect claim of either polarity (what a runtime test cannot check).
def xa_mty_claim_p(t0, subst):
    return al_or(
        xa_gtyp_eff_claim_pol_p([cons(t0, True)], subst, 0),
        lambda: xa_gtyp_eff_claim_pol_p([cons(t0, None)], subst, 0)
    )

# Explicit-stack exactness: passing the emitted test implies membership. Scalars, strict `bool`, singletons,
# `any`, bare containers and monomorphic nominals are exact; records are exact when closed or anonymously open
# with exact fields; parameterized types and row-variable records are not. A nominal's header test still passes a
# plain vector or tuple forging its header, judged member by member (`xa-mty-forge-p`).
def xa_mty_exact_loop(stk, cx):
    if (stk is None):
        return True
    else:
        d = xa_gtyp_deref(head(stk), nth(0, cx))
        rem = tail(stk)
        if (d is None):
            return xa_mty_exact_loop(rem, cx)
        elif (pairp(d) and al_truthy(xa_str_in(head(d), "?", "or", "u"))):
            return xa_mty_exact_loop(xa_append_fast(xa_mty_members(d, nth(0, cx)), rem), cx)
        elif al_truthy(xa_nt_code_p(d)):
            return None
        elif (pairp(d) and al_equal(head(d), "g") and (not (xa_nt_rep(nth(1, d), nth(1, cx)) is None))):
            return None
        elif stringp(d):
            if al_truthy(xa_typ_is_struct_p(d)):
                tm = xa_sb_get_val((" ?typmeta:" + al_sub(d, 7, al_len(d))), nth(1, cx))
                if ((tm is None) or al_equal(nth(0, tm), 0)):
                    return xa_mty_exact_loop(rem, cx)
                else:
                    return None
            else:
                return xa_mty_exact_loop(rem, cx)
        elif (pairp(d) and al_equal(head(d), "g") and al_truthy(xa_gtrec_name_p(nth(1, d)))):
            fv = xa_gtrec_flat(d, nth(0, cx))
            if (xa_gtrec_f_row(fv) is None):
                return xa_mty_exact_loop(xa_mty_field_types(xa_gtrec_f_fields(fv), rem), cx)
            else:
                return None
        else:
            return None

# Pushes the types of record fields onto a worklist.
def xa_mty_field_types(fs, rem):
    if (fs is None):
        return rem
    else:
        return xa_mty_field_types(tail(fs), cons(nth(2, head(fs)), rem))

# Exactness of a pattern type term (claims make any type inexact).
def xa_mty_exact_p(tm, refined, cx):
    return (
        (xa_mty_exact_loop([tm], cx) if (xa_mty_claim_p(tm, nth(0, cx)) is None) else None)
        if (refined is None)
        else None
    )

# Classes the plain-vector predicate `vecp` passes.
def xa_mty_vecp_cls_p(cls):
    return (
        True
        if al_equal(cls, "VEC")
        else (True if al_equal(cls, "S") else (True if al_equal(cls, "PVEC") else xa_mty_pfx_p(cls, "D:")))
    )

# True when a vector member's slot 0 may hold the header of a nominal of header kind `hk` (`xa-mty-hdr-kind`), so a
# forged value of it may hide in it: some member of the slot's type has a runtime class such a header may occupy
# (`xa-mty-hdr-cls-p`), an erased newtype (`Tag0` over `i64`, `(Wrap i64)`, one over `(? i64)`) read through its base
# as `xa-mty-classes` reads it, since its values are the base's own. A newtype member over a vector carries type
# arguments, not slots, so it may hold one.
def xa_mty_vec_sym_p(m, hk, cx):
    if (pairp(m) and
        al_equal(head(m), "g") and
        pairp(nth(2, m)) and
        (xa_mty_nt_member_p(m, nth(1, cx)) is None)):
        return xa_mty_hdr_mems_p(xa_mty_members(head(nth(2, m)), nth(0, cx)), hk, nth(1, cx))
    elif (pairp(m) and al_equal(head(m), "vn") and al_equal(nth(1, m), "vec")):
        return xa_mty_hdr_mems_p(xa_mty_members(nth(2, m), nth(0, cx)), hk, nth(1, cx))
    else:
        return True

# True when some member of `ms` may hold a header of kind `hk`: a heterogeneous slot, or one whose runtime classes may.
def xa_mty_hdr_mems_p(ms, hk, st0):
    if (ms is None):
        return None
    elif (al_equal(head(ms), "__het__") or
        al_truthy(xa_mty_hdr_cls_p(xa_mty_classes(head(ms), st0), hk))):
        return True
    else:
        return xa_mty_hdr_mems_p(tail(ms), hk, st0)

# True when class list `cs` holds a class a header of kind `hk` may occupy: an unknown value, a symbol (`t` and
# singletons included) for a struct's tag (`"S"`), an integer for an ADT's variant tag (`"D"`), either for `"B"`.
def xa_mty_hdr_cls_p(cs, hk):
    if (cs is None):
        return None
    elif (al_equal(head(cs), "ANY") or
        ((not al_equal(hk, "D")) and
            (al_truthy(xa_str_in(head(cs), "SYM", "T")) or al_truthy(xa_mty_pfx_p(head(cs), "SYM:")))) or
        ((not al_equal(hk, "S")) and al_truthy(xa_str_in(head(cs), "FIX", "BIG")))):
        return True
    else:
        return xa_mty_hdr_cls_p(tail(cs), hk)

# Header kind of nominal `nm`, as its emitted tests compare slot 0 with `eq`: `"S"` for a struct (its tag symbol),
# `"D"` for an ADT (an integer variant tag), `"B"` (both) when the nominal is unknown.
def xa_mty_hdr_kind(nm, cx):
    tm = xa_sb_get_val((" ?typmeta:" + nm), nth(1, cx))
    if (pairp(tm) is None):
        return "B"
    elif al_truthy(nth(3, tm)):
        return "D"
    else:
        return "S"

# Nominal predicate inclusion: the nominal's own atoms (a newtype member read through its erased base, as the
# runtime test sees it), plus plain vectors that may hold its header (forgeries).
def xa_mty_nom_may_p(nm, m, cls, cx):
    return al_or(
        (xa_mty_vec_sym_p(m, xa_mty_hdr_kind(nm, cx), cx) if al_equal(cls, "VEC") else None),
        lambda: (
            (True if al_equal(cls, "S") else xa_mty_pfx_p(cls, "D:"))
            if al_truthy(xa_mty_rt_nom_p(m, nm, nth(1, cx)))
            else None
        )
    )

# Predicate inclusion for a base-type string member `tm` of a pattern type.
def xa_mty_str_may_p(tm, m, cls, cx):
    if al_truthy(xa_nt_code_p(tm)):
        return xa_mty_nt_may_p(xa_nt_code_name(tm), m, cls, cx)
    elif al_truthy(xa_str_in(tm, "i64", "fixnum")):
        return al_equal(cls, "FIX")
    elif al_truthy(xa_str_in(tm, "int", "integer")):
        return xa_str_in(cls, "FIX", "BIG")
    elif al_truthy(xa_str_in(tm, "num", "number")):
        return xa_str_in(cls, "FIX", "BIG", "F64")
    elif al_equal(tm, "f64"):
        return al_equal(cls, "F64")
    elif al_equal(tm, "str"):
        return al_equal(cls, "STR")
    elif al_equal(tm, "sym"):
        return (True if al_equal(cls, "SYM") else (True if al_equal(cls, "T") else xa_mty_pfx_p(cls, "SYM:")))
    elif al_truthy(xa_sym_lit_p(tm)):
        return (al_equal(cls, "SYM") or al_equal(cls, ("SYM:" + xa_sym_lit_name(tm))))
    elif al_equal(tm, "bool"):
        return xa_str_in(cls, "T", "NIL")
    elif al_equal(tm, "nil"):
        return al_equal(cls, "NIL")
    elif al_equal(tm, "list"):
        return xa_str_in(cls, "NIL", "PAIR")
    elif al_equal(tm, "pair"):
        return al_equal(cls, "PAIR")
    elif al_truthy(xa_str_in(tm, "vec", "tuple")):
        return xa_mty_vecp_cls_p(cls)
    elif al_equal(tm, "pvec"):
        return al_equal(cls, "PVEC")
    elif al_equal(tm, "map"):
        return xa_str_in(cls, "MAP", "R")
    elif al_truthy(xa_typ_is_struct_p(tm)):
        return xa_mty_nom_may_p(al_sub(tm, 7, al_len(tm)), m, cls, cx)
    else:
        return al_equal(cls, ("K:" + tm))

# True when a record type member `tm` and a record member `m` are provably disjoint: a closed side lacks a key the
# other requires, or a shared key carries two different singleton symbol types.
def xa_mty_recs_disjoint_p(tm, m, cx):
    a = xa_gtrec_flat(tm, nth(0, cx))
    b = xa_gtrec_flat(m, nth(0, cx))
    return al_or(
        xa_mty_lacks_req_p(xa_gtrec_f_fields(a), b),
        lambda: al_or(
            xa_mty_lacks_req_p(xa_gtrec_f_fields(b), a),
            lambda: xa_mty_sing_clash_p(xa_gtrec_f_fields(a), xa_gtrec_f_fields(b), nth(0, cx))
        )
    )

# True when closed record view `fv` lacks a key that field list `fs` requires.
def xa_mty_lacks_req_p(fs, fv):
    if al_truthy(xa_gtrec_f_open(fv)):
        return None
    elif (fs is None):
        return None
    elif (al_truthy(nth(1, head(fs))) and
        (xa_air_opt_bw_head_group(xa_gtrec_f_fields(fv), head(head(fs))) is None)):
        return True
    else:
        return xa_mty_lacks_req_p(tail(fs), fv)

# True when some key of `as` and `bs` has two different singleton symbol types.
def xa_mty_sing_clash_p(as_, bs, subst):
    if (as_ is None):
        return None
    else:
        f = head(as_)
        g = xa_air_opt_bw_head_group(bs, head(f))
        x = xa_gtyp_deref(nth(2, f), subst)
        y = (None if (g is None) else xa_gtyp_deref(nth(2, g), subst))
        if (al_truthy(xa_sym_lit_p(x)) and al_truthy(xa_sym_lit_p(y)) and (not al_equal(x, y))):
            return True
        else:
            return xa_mty_sing_clash_p(tail(as_), bs, subst)

# Predicate inclusion for one member `tm` of a pattern type against atom `(m . cls)`.
def xa_mty_tm_may_p(tm, m, cls, cx):
    if al_truthy(xa_trdyn_mty_opaque_p(tm, m)):
        return xa_mty_err(cx, ("dyn values are opaque; call a trait method of " + xa_trdyn_mty_trait(m)))
    elif (tm is None):
        return True
    elif al_equal(cls, "ANY"):
        return True
    elif stringp(tm):
        return xa_mty_str_may_p(tm, m, cls, cx)
    elif (pairp(tm) and al_equal(head(tm), "g")):
        nm = nth(1, tm)
        if al_truthy(xa_gtrec_name_p(nm)):
            return (
                al_equal(cls, "MAP") or
                (al_equal(cls, "R") and al_bool((xa_mty_recs_disjoint_p(tm, m, cx) is None)))
            )
        elif al_equal(nm, "list"):
            return xa_str_in(cls, "NIL", "PAIR")
        elif al_equal(nm, "pair"):
            return al_equal(cls, "PAIR")
        elif al_truthy(xa_str_in(nm, "vec", "tuple")):
            return xa_mty_vecp_cls_p(cls)
        elif al_equal(nm, "pvec"):
            return al_equal(cls, "PVEC")
        elif al_equal(nm, "map"):
            return xa_str_in(cls, "MAP", "R")
        elif al_truthy(xa_str_in(nm, "pid", "future")):
            return al_equal(cls, ("K:" + nm))
        elif (not (xa_nt_rep(nm, nth(1, cx)) is None)):
            return xa_mty_nt_may_p(nm, m, cls, cx)
        else:
            return xa_mty_nom_may_p(nm, m, cls, cx)
    elif (pairp(tm) and al_equal(head(tm), "vn")):
        if al_equal(nth(1, tm), "vec"):
            return xa_mty_vecp_cls_p(cls)
        else:
            return al_equal(cls, ("K:" + nth(1, tm)))
    elif (pairp(tm) and al_equal(head(tm), "fn")):
        return al_equal(cls, "K:fn")
    else:
        return True

# True when every value of atom `(m . cls)` passes member `tm`'s test and is a value of `tm` (`ex`: `t` exact,
# `nil` non-refined inexact, `'ref` refined alias or inline refinement). Exactness never covers a newtype member,
# and a refined pattern whose predicate was erased never covers any atom.
def xa_mty_tm_covers_p(tm, m, cls, ex, cx):
    if al_eq(ex, sym("ref")):
        return None
    elif (tm is None):
        return True
    elif al_equal(cls, "ANY"):
        return None
    elif (xa_mty_tm_may_p(tm, m, cls, cx) is None):
        return None
    elif al_equal(cls, "R"):
        return xa_mty_sub_p(m, tm, cx)
    elif (al_equal(cls, "SYM") and al_truthy(xa_sym_lit_p(tm))):
        return None
    elif (al_equal(cls, "VEC") and (not (xa_mty_nom(tm) is None))):
        return None
    elif (al_equal(cls, "MAP") and
        pairp(tm) and
        al_equal(head(tm), "g") and
        al_truthy(xa_gtrec_name_p(nth(1, tm)))):
        return None
    else:
        return (
            True
            if (al_eq(ex, True) and (xa_mty_nt_member_p(m, nth(1, cx)) is None))
            else xa_mty_sub_p(m, tm, cx)
        )

# True when some member of `tms` satisfies `xa-mty-tm-may-p`.
def xa_mty_tms_may_p(tms, m, cls, cx):
    if (tms is None):
        return None
    elif al_truthy(xa_mty_tm_may_p(head(tms), m, cls, cx)):
        return True
    else:
        return xa_mty_tms_may_p(tail(tms), m, cls, cx)

# True when some member of `tms` covers the atom.
def xa_mty_tms_covers_p(tms, m, cls, ex, cx):
    if (tms is None):
        return None
    elif al_truthy(xa_mty_tm_covers_p(head(tms), m, cls, ex, cx)):
        return True
    else:
        return xa_mty_tms_covers_p(tail(tms), m, cls, ex, cx)

# `(members . exactness)` of a raw pattern type (`'ref` when refined, else `t`/`nil`).
def xa_mty_ty_info(rawt, cx):
    tr = xa_mty_ty_term(rawt, cx)
    return cons(
        xa_mty_members(head(tr), nth(0, cx)),
        (sym("ref") if al_truthy(tail(tr)) else xa_mty_exact_p(head(tr), None, cx))
    )

# True when a record pattern summary (fields `fs`, closed flag) can never match record member `m`.
def xa_mty_pat_rec_disjoint_p(closed, fs, m, cx):
    fv = xa_gtrec_flat(m, nth(0, cx))
    return al_or(
        (xa_mty_omits_req_p(xa_gtrec_f_fields(fv), fs) if al_truthy(closed) else None),
        lambda: xa_mty_pat_key_clash_p(fs, fv, cx)
    )

# True when a closed pattern's field summaries `fs` omit a required key of record fields `rfs`.
def xa_mty_omits_req_p(rfs, fs):
    if (rfs is None):
        return None
    elif (al_truthy(nth(1, head(rfs))) and (assoc(head(head(rfs)), fs) is None)):
        return True
    else:
        return xa_mty_omits_req_p(tail(rfs), fs)

# True when a required pattern key is missing from a closed record, or a singleton literal sub-pattern meets a
# different singleton field type.
def xa_mty_pat_key_clash_p(fs, fv, cx):
    if (fs is None):
        return None
    else:
        pf = head(fs)
        rf = xa_air_opt_bw_head_group(xa_gtrec_f_fields(fv), head(pf))
        sub = nth(2, pf)
        ft = (None if (rf is None) else xa_gtyp_deref(nth(2, rf), nth(0, cx)))
        if ((rf is None) and (xa_gtrec_f_open(fv) is None) and al_equal(nth(1, pf), "req")):
            return True
        elif (al_equal(head(sub), "sym") and
            al_truthy(xa_sym_lit_p(ft)) and
            (not al_equal(ft, ("sym:" + nth(1, sub))))):
            return True
        else:
            return xa_mty_pat_key_clash_p(tail(fs), fv, cx)

# Raises a checker diagnostic in the current function.
def xa_mty_err(cx, msg):
    raise RuntimeError(("Type error in " + (nth(4, cx) + (": " + msg))))

# Display of a raw pattern type (a refined alias shows its own name).
def xa_mty_raw_disp(rawt):
    if (al_equal(xa_mpat_hn(rawt), "__xa_refined") and
        pairp(tail(tail(rawt))) and
        stringp(nth(2, rawt))):
        return nth(2, rawt)
    else:
        return format_sexp(rawt)

# Display of a checker type term.
def xa_mty_fmt(t0, cx):
    if (t0 is None):
        return "any"
    else:
        return xa_gtyp_fmt_eval(t0, nth(0, cx), None)

# Predicate inclusion for a literal pattern of kind `k`.
def xa_mty_lit_may_p(k, cls):
    if al_equal(k, "str"):
        return al_equal(cls, "STR")
    elif al_equal(k, "fix"):
        return al_equal(cls, "FIX")
    elif al_equal(k, "big"):
        return al_equal(cls, "BIG")
    elif al_equal(k, "f64"):
        return al_equal(cls, "F64")
    elif al_equal(k, "vec"):
        return xa_mty_vecp_cls_p(cls)
    else:
        return True

# True when some summary of `ss` may match the atom.
def xa_mty_sums_may_p(ss, m, cls, cx):
    if (ss is None):
        return None
    elif al_truthy(xa_mty_sum_may_p(head(ss), m, cls, cx)):
        return True
    else:
        return xa_mty_sums_may_p(tail(ss), m, cls, cx)

# True when a value of atom `(m . cls)` may match an arm with summary `s`.
def xa_mty_sum_may_p(s, m, cls, cx):
    k = head(s)
    if al_equal(k, "or"):
        return xa_mty_sums_may_p(nth(1, s), m, cls, cx)
    elif al_equal(k, "w"):
        return True
    elif al_equal(cls, "ANY"):
        return True
    elif al_equal(k, "nil"):
        return al_equal(cls, "NIL")
    elif al_equal(k, "t"):
        return al_equal(cls, "T")
    elif al_equal(k, "sym"):
        return (al_equal(cls, "SYM") or al_equal(cls, ("SYM:" + nth(1, s))))
    elif al_equal(k, "lit"):
        return xa_mty_lit_may_p(nth(1, s), cls)
    elif al_equal(k, "pair"):
        return al_equal(cls, "PAIR")
    elif al_equal(k, "vec"):
        return xa_mty_vecp_cls_p(cls)
    elif al_equal(k, "ty"):
        return xa_mty_tms_may_p(head(xa_mty_ty_info(nth(1, s), cx)), m, cls, cx)
    elif al_equal(k, "rec"):
        return (
            al_equal(cls, "MAP") or
            (
                al_equal(cls, "R") and
                al_bool((xa_mty_pat_rec_disjoint_p(nth(1, s), nth(2, s), m, cx) is None))
            )
        )
    elif al_equal(k, "var"):
        return al_or(
            (xa_mty_vec_sym_p(m, "D", cx) if al_equal(cls, "VEC") else None),
            lambda: (xa_mty_rt_nom_p(m, nth(1, s), nth(1, cx)) if al_equal(cls, ("D:" + nth(2, s))) else None)
        )
    elif al_equal(k, "struct"):
        return al_or(
            (xa_mty_vec_sym_p(m, "S", cx) if al_equal(cls, "VEC") else None),
            lambda: (xa_mty_rt_nom_p(m, nth(1, s), nth(1, cx)) if al_equal(cls, "S") else None)
        )
    else:
        return True

# True when some summary of `ss` covers the atom.
def xa_mty_sums_covers_p(ss, m, cls, cx):
    if (ss is None):
        return None
    elif al_truthy(xa_mty_sum_covers_p(head(ss), m, cls, cx)):
        return True
    else:
        return xa_mty_sums_covers_p(tail(ss), m, cls, cx)

# True when every value of atom `(m . cls)` matches an (unguarded) arm with summary `s`.
def xa_mty_sum_covers_p(s, m, cls, cx):
    k = head(s)
    if al_equal(k, "or"):
        return xa_mty_sums_covers_p(nth(1, s), m, cls, cx)
    elif al_equal(k, "w"):
        return True
    elif al_equal(k, "nil"):
        return al_equal(cls, "NIL")
    elif al_equal(k, "t"):
        return al_equal(cls, "T")
    elif al_equal(k, "sym"):
        return al_equal(cls, ("SYM:" + nth(1, s)))
    elif al_equal(k, "pair"):
        return (al_equal(cls, "PAIR") if al_truthy(nth(1, s)) else None)
    elif al_equal(k, "ty"):
        return (
            (lambda ti: xa_mty_tms_covers_p(head(ti), m, cls, tail(ti), cx))(xa_mty_ty_info(nth(1, s), cx))
            if al_truthy(nth(2, s))
            else None
        )
    elif al_equal(k, "rec"):
        return xa_mty_rec_covers_p(nth(1, s), nth(2, s), m, cls, cx)
    elif al_equal(k, "var"):
        return (
            (al_equal(cls, ("D:" + nth(2, s))) and al_equal(xa_mty_nom(m), nth(1, s)))
            if al_truthy(nth(3, s))
            else None
        )
    elif al_equal(k, "struct"):
        return ((al_equal(cls, "S") and al_equal(xa_mty_nom(m), nth(1, s))) if al_truthy(nth(2, s)) else None)
    else:
        return None

# True when a record field sub-pattern summary accepts every value of field type `ft`.
def xa_mty_sub_ok_p(sub, ft, cx):
    d = xa_gtyp_deref(ft, nth(0, cx))
    if al_equal(head(sub), "w"):
        return True
    elif al_equal(head(sub), "sym"):
        return al_equal(d, ("sym:" + nth(1, sub)))
    elif al_equal(head(sub), "nil"):
        return al_equal(d, "nil")
    elif al_equal(head(sub), "rec"):
        return (
            xa_mty_rec_covers_p(nth(1, sub), nth(2, sub), d, "R", cx)
            if al_truthy(xa_gtrec_term_p(d))
            else None
        )
    elif al_equal(head(sub), "ty"):
        return (xa_mty_ty_covers_all_p(nth(1, sub), d, cx) if al_truthy(nth(2, sub)) else None)
    else:
        return None

# True when type pattern `rawt` covers every atom of type `d` (a nested type pattern on a record field).
def xa_mty_ty_covers_all_p(rawt, d, cx):
    ti = xa_mty_ty_info(rawt, cx)
    ms = xa_mty_members(d, nth(0, cx))
    return xa_mty_covers_atoms_p(xa_mty_atoms(ms, 0, nth(1, cx), None), ms, head(ti), tail(ti), cx)

# True when every atom is covered by some member of `tms`.
def xa_mty_covers_atoms_p(atoms, ms, tms, ex, cx):
    if (atoms is None):
        return True
    elif al_truthy(xa_mty_tms_covers_p(tms, nth(head(head(atoms)), ms), tail(head(atoms)), ex, cx)):
        return xa_mty_covers_atoms_p(tail(atoms), ms, tms, ex, cx)
    else:
        return None

# True when every pattern field summary matches every value of record view `fv`.
def xa_mty_rec_fields_ok_p(fs, fv, cx):
    if (fs is None):
        return True
    else:
        pf = head(fs)
        mode = nth(1, pf)
        rf = xa_air_opt_bw_head_group(xa_gtrec_f_fields(fv), head(pf))
        ok = ((
            al_equal(mode, "dflt") or
            (
                al_equal(mode, "opt") and
                (
                    al_equal(head(nth(2, pf)), "w") or
                    (al_equal(head(nth(2, pf)), "nil") and al_bool((xa_gtrec_f_open(fv) is None)))
                )
            )
        ) if (rf is None) else (xa_mty_sub_ok_p(nth(2, pf), nth(2, rf), cx) if al_truthy(nth(1, rf)) else (None if al_equal(mode, "req") else (True if al_equal(mode, "dflt") else (al_equal(head(nth(2, pf)), "w") and True)))))
        return (xa_mty_rec_fields_ok_p(tail(fs), fv, cx) if al_truthy(ok) else None)

# True when every key of record fields `rfs` is listed in pattern fields `fs`.
def xa_mty_all_listed_p(rfs, fs):
    if (rfs is None):
        return True
    elif (assoc(head(head(rfs)), fs) is None):
        return None
    else:
        return xa_mty_all_listed_p(tail(rfs), fs)

# Record pattern coverage: a closed pattern listing every key of a closed record, or an open pattern listing only
# keys the record declares, with irrefutable (or the field's singleton) sub-patterns; `(record &open)` covers maps.
def xa_mty_rec_covers_p(closed, fs, m, cls, cx):
    if al_equal(cls, "MAP"):
        return (al_bool((not al_truthy(closed))) and al_bool((fs is None)))
    elif al_equal(cls, "R"):
        fv = xa_gtrec_flat(m, nth(0, cx))
        return (
            xa_mty_rec_fields_ok_p(fs, fv, cx)
            if al_truthy((
                True
                if (not al_truthy(closed))
                else (xa_mty_all_listed_p(xa_gtrec_f_fields(fv), fs) if (xa_gtrec_f_open(fv) is None) else None)
            ))
            else None
        )
    else:
        return None

# Atoms of `atoms` not covered by any summary of `sums`.
def xa_mty_uncovered(atoms, sums, ms, cx, acc):
    if (atoms is None):
        return reverse(acc)
    else:
        a = head(atoms)
        return xa_mty_uncovered(tail(atoms), sums, ms, cx, (acc if al_truthy(xa_mty_sums_covers_p(sums, nth(head(a), ms), tail(a), cx)) else cons(a, acc)))

# True when summary `s` may match some atom of `atoms`.
def xa_mty_any_may_p(s, atoms, ms, cx):
    if (atoms is None):
        return None
    elif al_truthy(xa_mty_sum_may_p(s, nth(head(head(atoms)), ms), tail(head(atoms)), cx)):
        return True
    else:
        return xa_mty_any_may_p(s, tail(atoms), ms, cx)

# Display of an atom for the exhaustiveness diagnostic.
def xa_mty_atom_disp(a, ms, cx):
    cls = tail(a)
    m = nth(head(a), ms)
    if al_equal(cls, "FIX"):
        return "i64"
    elif al_equal(cls, "BIG"):
        return "int outside i64"
    elif al_equal(cls, "F64"):
        return "f64"
    elif al_equal(cls, "STR"):
        return "str"
    elif al_equal(cls, "SYM"):
        return "sym"
    elif al_equal(cls, "T"):
        return "t"
    elif al_equal(cls, "NIL"):
        return "nil"
    elif al_equal(cls, "PAIR"):
        return "non-empty list"
    elif al_truthy(xa_mty_pfx_p(cls, "SYM:")):
        return ("'" + al_sub(cls, 4, al_len(cls)))
    elif al_truthy(xa_mty_pfx_p(cls, "D:")):
        return ("variant " + (al_sub(cls, 2, al_len(cls)) + (" of " + xa_mty_fmt(m, cx))))
    else:
        return xa_mty_fmt(m, cx)

# Admissibility (rule 2) of a top-level type pattern against the residual atoms.
def xa_mty_chk_admissible(s, res, ms, st, cx):
    tr = xa_mty_ty_term(nth(1, s), cx)
    tms = xa_mty_members(head(tr), nth(0, cx))
    ex = (sym("ref") if al_truthy(tail(tr)) else xa_mty_exact_p(head(tr), None, cx))
    return xa_mty_adm_loop(res, tms, head(tr), ex, nth(1, s), ms, st, cx)

# Walks the residual atoms for `xa-mty-chk-admissible`; an exact pattern decides every member but a newtype one,
# whose erased values pass the test without being values of the pattern type, and a forgery of a nominal member of
# the pattern (`xa-mty-tms-forge-p`).
def xa_mty_adm_loop(res, tms, term, ex, rawt, ms, st, cx):
    if (res is None):
        return True
    else:
        a = head(res)
        m = nth(head(a), ms)
        cls = tail(a)
        if al_truthy(xa_mty_adm_bad_p(m, cls, tms, term, ex, cx)):
            return xa_mty_err(cx, ("type pattern " + (xa_mty_raw_disp(rawt) + (" cannot be decided against " + (xa_mty_fmt(st, cx) + (": " + (xa_mty_fmt(m, cx) + (" passes the same runtime test" + xa_mty_adm_hint(m, al_or(xa_mty_nt_member_p(m, nth(1, cx)), lambda: xa_mty_nt_tms_may_p(tms, m, cls, cx)), cx)))))))))
        else:
            return xa_mty_adm_loop(tail(res), tms, term, ex, rawt, ms, st, cx)

# True when atom `(m . cls)` passes the test of pattern members `tms` (of type `term`, exact when `ex` is `t`,
# refined when `ex` is `'ref`) without being a value of it: an erased refined pattern never decides any passing atom.
def xa_mty_adm_bad_p(m, cls, tms, term, ex, cx):
    return (
        (
            (
                True
                if (not al_eq(ex, True))
                else al_or(xa_mty_nt_member_p(m, nth(1, cx)), lambda: xa_mty_tms_forge_p(tms, m, cls, cx))
            )
            if (al_eq(ex, sym("ref")) or al_equal(cls, "ANY") or (xa_mty_sub_p(m, term, cx) is None))
            else None
        )
        if al_truthy(xa_mty_tms_may_p(tms, m, cls, cx))
        else None
    )

# True when atom `(m . cls)` passes the test of a struct or ADT member of pattern members `tms` as a forgery of it
# (`xa-mty-forge-p`, every variant of an ADT considered), which no exactness of the pattern decides, or the test of a
# record member holding such a field (`xa-mty-rec-fld-bad-p`).
def xa_mty_tms_forge_p(tms, m, cls, cx):
    if (tms is None):
        return None
    elif al_truthy(xa_mty_tm_forge_p(head(tms), m, cls, cx)):
        return True
    else:
        return xa_mty_tms_forge_p(tail(tms), m, cls, cx)

# `xa-mty-tms-forge-p` for one pattern member `tm` whose test the atom may pass: a nominal (no newtype), or a record.
def xa_mty_tm_forge_p(tm, m, cls, cx):
    nm = xa_mty_nom(tm)
    if al_truthy(xa_mty_nt_member_p(tm, nth(1, cx))):
        return None
    elif (xa_mty_tm_may_p(tm, m, cls, cx) is None):
        return None
    elif (not (nm is None)):
        return xa_mty_forge_p(nm, None, m, cls, cx)
    elif (pairp(tm) and al_equal(head(tm), "g") and al_truthy(xa_gtrec_name_p(nth(1, tm)))):
        return xa_mty_rec_fld_bad_p(tm, m, cx)
    else:
        return None

# True when the record type pattern member `tm` (exact, so every field type is) would read a field of member `m` its
# test does not decide: the field's type is not admissible (`xa-mty-adm-bad-p`) against the type `m` gives the key
# (`xa-mty-key-type`), so `(: r (record (:d DO)))` cannot read a forging `(tuple i64 UserId)`, a type parameter or a
# newtype over `DO` under `:d` as a `DO`, exactly as `(record (:d (: d DO)))` cannot.
def xa_mty_rec_fld_bad_p(tm, m, cx):
    return xa_mty_rec_fld_loop(xa_gtrec_f_fields(xa_gtrec_flat(tm, nth(0, cx))), m, cx)

# Worker of `xa-mty-rec-fld-bad-p` over the pattern's fields `(key required type)`.
def xa_mty_rec_fld_loop(fs, m, cx):
    if (fs is None):
        return None
    elif al_truthy((
        lambda kt:
            (xa_mty_type_adm_bad_p(nth(2, head(fs)), kt, cx) if (not al_eq(kt, sym("none"))) else None)
    )(xa_mty_key_type(m, head(head(fs)), cx))):
        return True
    else:
        return xa_mty_rec_fld_loop(tail(fs), m, cx)

# Value type member `m` gives key `k` under a record test: a record's declared field type (`'none` when a closed one
# lacks the key or `m` is a length-indexed vector, never a map), a typed map's value type, a rigid member itself, and
# for a key an open record does not declare a rigid unknown (its value may be anything, as `xa-mty-open-field` has
# it, never a gradual `any`), else `any`.
def xa_mty_key_type(m, k, cx):
    if (m is None):
        return None
    elif (pairp(m) and al_equal(head(m), "g") and al_truthy(xa_gtrec_name_p(nth(1, m)))):
        fv = xa_gtrec_flat(m, nth(0, cx))
        rf = xa_air_opt_bw_head_group(xa_gtrec_f_fields(fv), k)
        if (not (rf is None)):
            return nth(2, rf)
        elif al_truthy(xa_gtrec_f_open(fv)):
            return ["tp", "__xa_open_key"]
        else:
            return sym("none")
    elif (pairp(m) and
        al_truthy(xa_str_in(head(m), "g", "m")) and
        al_equal(nth(1, m), "map") and
        pairp(tail(nth(2, m)))):
        if al_equal(xa_gtyp_deref(nth(1, nth(2, m)), nth(0, cx)), "__het__"):
            return None
        else:
            return nth(1, nth(2, m))
    elif (pairp(m) and al_equal(head(m), "vn")):
        return sym("none")
    elif al_truthy(xa_mty_rigid_p(m)):
        return m
    else:
        return None

# True when pattern type `tk` is not admissible against some atom of type `kt` (`xa-mty-adm-bad-p`).
def xa_mty_type_adm_bad_p(tk, kt, cx):
    ms = xa_mty_members(kt, nth(0, cx))
    return xa_mty_atoms_adm_bad_p(xa_mty_atoms(ms, 0, nth(1, cx), None), ms, xa_mty_members(tk, nth(0, cx)), tk, xa_mty_exact_p(tk, None, cx), cx)

# Worker of `xa-mty-type-adm-bad-p` over the atoms of `ms`.
def xa_mty_atoms_adm_bad_p(atoms, ms, tms, tk, ex, cx):
    if (atoms is None):
        return None
    elif al_truthy(xa_mty_adm_bad_p(nth(head(head(atoms)), ms), tail(head(atoms)), tms, tk, ex, cx)):
        return True
    else:
        return xa_mty_atoms_adm_bad_p(tail(atoms), ms, tms, tk, ex, cx)

# Advice closing an admissibility diagnostic for member `m`: a newtype on either side (`nt`) shares its base's
# representation, so no runtime test separates them; a type parameter or a length-indexed vector may hold any
# representation (`xa-mty-rigid-p`); an `any` value may be a vector forging the header; otherwise an earlier arm or an
# element test does.
def xa_mty_adm_hint(m, nt, cx):
    if al_truthy(nt):
        return " (a newtype is erased to its base representation, so no runtime test tells them apart)"
    elif al_truthy(xa_mty_rigid_p(m)):
        return " (its values may have any representation, so no runtime test tells them apart)"
    elif ((m is None) or al_equal(m, "__unk__")):
        return " (an any value may be a vector forging its header, so no runtime test decides it; give the value a precise type)"
    else:
        return (" (match " + (xa_mty_fmt(m, cx) + " first or test the elements)"))

# True when a newtype member of pattern members `tms` may accept atom `(m . cls)`.
def xa_mty_nt_tms_may_p(tms, m, cls, cx):
    if (tms is None):
        return None
    elif (al_truthy(xa_mty_nt_member_p(head(tms), nth(1, cx))) and
        al_truthy(xa_mty_tm_may_p(head(tms), m, cls, cx))):
        return True
    else:
        return xa_mty_nt_tms_may_p(tail(tms), m, cls, cx)

# Admissibility of a struct, variant or record arm (summary `s`, an `or` of them included) against the residual atoms
# `res`: a newtype member over that nominal (`(or P2 Pt)` for `(Pt a b)`, `(or Sh Shape)` for `(Circle r)`), or over a
# map, record or unknown base for a record arm (`(or FakeRec (record (:f Port)))`), passes the arm's test exactly as
# the base's own values do, so the arm could neither tell them apart nor keep its identity; a plain vector or an
# unknown value forging the nominal's header is refused as a type pattern of that nominal is (`xa-mty-nom-forge-p`).
def xa_mty_chk_nom_adm(s, pat, res, ms, st, cx):
    a = xa_mty_nom_nt_hit([s], res, ms, cx)
    if (a is None):
        return True
    else:
        m = nth(head(a), ms)
        return xa_mty_err(cx, ("pattern " + (format_sexp(pat) + (" cannot be decided against " + (xa_mty_fmt(st, cx) + (": " + (xa_mty_fmt(m, cx) + (" passes the same runtime test" + xa_mty_adm_hint(m, xa_mty_nt_member_p(m, nth(1, cx)), cx)))))))))

# First residual atom a struct, variant or record summary on the worklist `stk` (an `or` spread) cannot decide (a
# newtype member matching through its erased base, or a forgery), else nil; an atom, so an `any` member is a hit too.
def xa_mty_nom_nt_hit(stk, res, ms, cx):
    if (stk is None):
        return None
    elif (al_equal(head(head(stk)), "or") and pairp(nth(1, head(stk)))):
        return xa_mty_nom_nt_hit(xa_append_fast(nth(1, head(stk)), tail(stk)), res, ms, cx)
    elif al_truthy(xa_str_in(head(head(stk)), "struct", "var", "rec")):
        a = (
            xa_mty_rec_nt_atom(head(stk), res, ms, cx)
            if al_equal(head(head(stk)), "rec")
            else xa_mty_nom_nt_atom(head(stk), res, ms, cx)
        )
        if (a is None):
            return xa_mty_nom_nt_hit(tail(stk), res, ms, cx)
        else:
            return a
    else:
        return xa_mty_nom_nt_hit(tail(stk), res, ms, cx)

# First atom of `res` with a newtype member that record summary `s` may match (its erased base is a map, a record or
# unknown, `xa-mty-nt-classes`), else nil.
def xa_mty_rec_nt_atom(s, res, ms, cx):
    if (res is None):
        return None
    else:
        m = nth(head(head(res)), ms)
        if (al_truthy(xa_mty_nt_member_p(m, nth(1, cx))) and
            al_truthy(xa_mty_sum_may_p(s, m, tail(head(res)), cx))):
            return head(res)
        else:
            return xa_mty_rec_nt_atom(s, tail(res), ms, cx)

# First atom of `res` that struct or variant summary `s` cannot decide: a newtype member whose erased base is the
# nominal of `s` at the atom class `s` tests (`"S"`, or `"D:<variant>"`) or is unknown (an `"ANY"` atom: a parametric
# base, a generic newtype over `(? (D a))` included), or a forgery of the nominal (`xa-mty-nom-forge-p`), else nil.
def xa_mty_nom_nt_atom(s, res, ms, cx):
    if (res is None):
        return None
    else:
        m = nth(head(head(res)), ms)
        cls = tail(head(res))
        if ((al_truthy(xa_mty_nt_member_p(m, nth(1, cx))) and
                (al_equal(cls, "ANY") or
                    (al_truthy(xa_mty_rt_nom_p(m, nth(1, s), nth(1, cx))) and
                        al_truthy((al_equal(cls, ("D:" + nth(2, s))) if al_equal(head(s), "var") else al_equal(cls, "S")))))) or
            al_truthy(xa_mty_nom_forge_p(s, m, cls, cx))):
            return head(res)
        else:
            return xa_mty_nom_nt_atom(s, tail(res), ms, cx)

# True when atom `(m . cls)` may forge the nominal of struct or variant summary `s` (`xa-mty-forge-p`, for the
# summary's own variant).
def xa_mty_nom_forge_p(s, m, cls, cx):
    return xa_mty_forge_p(nth(1, s), (nth(2, s) if al_equal(head(s), "var") else None), m, cls, cx)

# True when atom `(m . cls)` may pass the header test of struct or ADT `nm` (of its variant `v`, of any variant when
# `v` is nil) without being a value of it, so a pattern of `nm` would type what it reads as the declared fields: a
# plain vector that may hold the header (`xa-mty-vec-sym-p`) when `nm` is inexact (parameterized, or holding a refined
# newtype or an effect claim) or its slots do not soundly fill the fields (`xa-mty-vec-forge-bad-p`; the header test
# checks the tag and the length, never a field, while no plain vector passes the test of a raw unboxed struct,
# `xa-mty-raw-struct-p`), a value of a known type whose classes are unknown (`xa-mty-rigid-p`), or an `any` / `"__unk__"`
# value when no unknown value may be cast to `nm` (`xa-gtyp-eff-cast-bad-p`), when `m` is `"__unk__"` on a boxed nominal,
# or under `--strict-types` when a boxed nominal pattern would type a declared field (`xa-mty-payload-p`). Unboxed raw
# structs are exempt for both `any` and `"__unk__"` because their module-qualified raw tag cannot be forged by a vector.
def xa_mty_forge_p(nm, v, m, cls, cx):
    nt = xa_mty_open_adt(("struct:" + nm), cx)
    if al_equal(cls, "VEC"):
        return (
            (
                True
                if (xa_mty_exact_p(nt, None, cx) is None)
                else (xa_mty_vec_forge_bad_p(nm, v, m, cx) if (xa_mty_raw_struct_p(nm, cx) is None) else None)
            )
            if al_truthy(xa_mty_vec_sym_p(m, xa_mty_hdr_kind(nm, cx), cx))
            else None
        )
    elif al_equal(cls, "ANY"):
        return al_or(
            xa_mty_rigid_p(m),
            lambda: (
                True
                if (al_equal(m, "__unk__") and (xa_mty_raw_struct_p(nm, cx) is None))
                else al_or(
                    xa_gtyp_eff_cast_bad_p(nt, nth(0, cx)),
                    lambda: (
                        (
                            (xa_mty_payload_p(nm, v, cx) if al_truthy(xa_gtyp_subst_strict_p(nth(0, cx))) else None)
                            if (xa_mty_raw_struct_p(nm, cx) is None)
                            else None
                        )
                        if (m is None)
                        else None
                    )
                )
            )
        )
    else:
        return None

# True when a pattern of nominal `nm` types a declared field: its variant `v` has one (an unknown variant fails
# closed), some variant has one when `v` is nil, the struct has one; an unknown nominal fails closed.
def xa_mty_payload_p(nm, v, cx):
    tm = xa_sb_get_val((" ?typmeta:" + nm), nth(1, cx))
    if (pairp(tm) is None):
        return True
    elif al_truthy(nth(3, tm)):
        return xa_mty_vars_payload_p(nth(2, tm), v)
    else:
        return pairp(nth(2, tm))

# Worker of `xa-mty-payload-p` over an ADT's raw variants `(name T ...)` (a nullary one lists no type).
def xa_mty_vars_payload_p(vs, v):
    if (vs is None):
        return al_bool((not (v is None)))
    elif ((not (v is None)) and
        (not al_equal(string_downcase(str((head(head(vs)) if pairp(head(vs)) else head(vs)))), v))):
        return xa_mty_vars_payload_p(tail(vs), v)
    elif (pairp(head(vs)) and pairp(tail(head(vs)))):
        return True
    elif (v is None):
        return xa_mty_vars_payload_p(tail(vs), v)
    else:
        return None

# True when struct `nm` has the unboxed raw `f64` or `i64` representation codegen picks (a monomorphic struct of one to
# six such fields, `xa-typ-all-f64-fields-p`, `xa-typ-all-i64-fields-p`), whose header test no plain vector passes.
def xa_mty_raw_struct_p(nm, cx):
    rec = xa_sb_get_val(("struct:" + nm), nth(1, cx))
    return (
        (
            (
                (
                    al_or(xa_typ_all_f64_fields_p(tail(rec)), lambda: xa_typ_all_i64_fields_p(tail(rec)))
                    if (xa_typ_stypes_generic_p(("struct:" + nm), nth(1, cx)) is None)
                    else None
                )
                if (head(rec) >= 0)
                else None
            )
            if numberp(head(rec))
            else None
        )
        if pairp(rec)
        else None
    )

# True for a member of a known type whose runtime classes are unknown (a rigid type parameter `("tp" a)`, a
# length-indexed vector): unlike `any`, which casts gradually, its values are never values of a nominal, yet any of
# them may pass the nominal's test (a type parameter may stand for a forging tuple, or for the nominal at other type
# arguments). An unbound inference variable is gradual; applications, heterogeneous vectors and functions have
# classes of their own (`xa-mty-classes`).
def xa_mty_rigid_p(m):
    return (pairp(m) and al_bool((not al_truthy(xa_str_in(head(m), "uv", "g", "m", "h", "fn", "vn")))))

# True when vector member `m` may pass the header test of a variant `v` of the claim-free monomorphic nominal `nm` (of
# every variant when `v` is nil, of the struct itself) holding slots that do not soundly fill the variant's declared
# fields (`xa-mty-slots-ok-p`), which a pattern of it would read at their declared types; an unknown nominal fails
# closed.
def xa_mty_vec_forge_bad_p(nm, v, m, cx):
    tm = xa_sb_get_val((" ?typmeta:" + nm), nth(1, cx))
    if (pairp(tm) is None):
        return True
    elif al_truthy(nth(3, tm)):
        return xa_mty_vars_bad_p(nth(2, tm), v, nth(1, tm), m, cx, None)
    else:
        return xa_mty_flds_bad_p(nth(2, tm), nth(1, tm), m, cx)

# Worker of `xa-mty-vec-forge-bad-p` over an ADT's raw variants `(name T ...)` (a nullary one lists no type); `hit`
# records that variant `v` was met, so a variant missing from the declaration fails closed.
def xa_mty_vars_bad_p(vs, v, tps, m, cx, hit):
    if (vs is None):
        return (al_bool((not (v is None))) and al_bool((hit is None)))
    elif (pairp(head(vs)) and ((v is None) or al_equal(string_downcase(str(head(head(vs)))), v))):
        if al_truthy(xa_mty_flds_bad_p(tail(head(vs)), tps, m, cx)):
            return True
        else:
            return xa_mty_vars_bad_p(tail(vs), v, tps, m, cx, True)
    else:
        return xa_mty_vars_bad_p(tail(vs), v, tps, m, cx, hit)

# True when vector member `m` may hold `n + 1` slots for the `n` raw field types `raws` (declared under parameters
# `tps`, read as the claim tables read declarations) and its slots do not soundly fill them.
def xa_mty_flds_bad_p(raws, tps, m, cx):
    ss = xa_mty_vec_slots(m, xa_list_len(raws), cx)
    if al_eq(ss, sym("none")):
        return None
    elif al_eq(ss, sym("bad")):
        return True
    else:
        return al_bool((xa_mty_slots_ok_p(ss, xa_gtyp_raw_list(raws, xa_gtyp_claim_tmap(tps, None), nth(1, cx), None), cx) is None))

# Types of slots 1..`n` of a value of vector member `m` with the `n + 1` slots a header test for `n` fields requires:
# a `(vec T)` repeats `T`, a tuple or a heterogeneous vector gives its own slots (an unknown one, and every slot of a
# bare vector, is `any`); `'none` when no value of `m` has that length (a tuple of another arity), `'bad` for an erased
# newtype, whose base slots are not read here.
def xa_mty_vec_slots(m, n, cx):
    if al_truthy(xa_mty_nt_member_p(m, nth(1, cx))):
        return sym("bad")
    elif (pairp(m) and
        al_truthy(xa_str_in(head(m), "g", "m")) and
        al_equal(nth(1, m), "vec") and
        pairp(nth(2, m))):
        return xa_mty_rep_n(head(nth(2, m)), n, None)
    elif (pairp(m) and
        al_truthy(xa_str_in(head(m), "g", "m")) and
        al_equal(nth(1, m), "tuple") and
        pairp(nth(2, m))):
        if al_equal(xa_list_len(nth(2, m)), (n + 1)):
            return tail(nth(2, m))
        else:
            return sym("none")
    elif (pairp(m) and al_equal(head(m), "vn") and al_equal(nth(1, m), "vec")):
        ln = xa_vlu_deref_len(nth(3, m), nth(0, cx))
        if (numberp(ln) and (not al_equal(ln, (n + 1)))):
            return sym("none")
        else:
            return xa_mty_rep_n(nth(2, m), n, None)
    elif (pairp(m) and al_equal(head(m), "h")):
        return xa_mty_het_slots((nth(2, m) if pairp(tail(tail(m))) else None), 1, n, None)
    else:
        return xa_mty_rep_n(None, n, None)

# A list of `n` copies of `x`.
def xa_mty_rep_n(x, n, acc):
    if (n > 0):
        return xa_mty_rep_n(x, (n - 1), cons(x, acc))
    else:
        return acc

# Slots `i`..`n` of heterogeneous slot types `ds` (`any` past its end).
def xa_mty_het_slots(ds, i, n, acc):
    if (i > n):
        return reverse(acc)
    else:
        return xa_mty_het_slots(ds, (i + 1), n, cons(xa_nth_safe(i, ds), acc))

# True when slot types `ss` soundly fill field types `fs`, position by position (`xa-mty-slot-ok-p`).
def xa_mty_slots_ok_p(ss, fs, cx):
    if ((ss is None) or (fs is None)):
        return True
    elif al_truthy(xa_mty_slot_ok_p(head(ss), head(fs), cx)):
        return xa_mty_slots_ok_p(tail(ss), tail(fs), cx)
    else:
        return None

# True when every value of slot type `s` is a value of field type `f` (`xa-mty-sub-p`), or, outside `--strict-types`,
# `s` is unknown or holds an `any` hole and unifies with `f` gradually (refused for a field making a claim, as an `any`
# value cast to the nominal itself is).
def xa_mty_slot_ok_p(s, f, cx):
    return al_or(
        xa_mty_sub_p(s, f, cx),
        lambda: (
            (
                al_bool((not (head(xa_gtyp_unify_one(s, f, nth(3, cx))) is None)))
                if al_truthy((True if (xa_gtyp_deref(s, nth(0, cx)) is None) else xa_mty_holes_p([s], nth(0, cx), 0)))
                else None
            )
            if (xa_gtyp_subst_strict_p(nth(0, cx)) is None)
            else None
        )
    )

# Record members of `ms`.
def xa_mty_rec_members(ms, acc):
    if (ms is None):
        return reverse(acc)
    elif (pairp(head(ms)) and
        al_equal(head(head(ms)), "g") and
        al_truthy(xa_gtrec_name_p(nth(1, head(ms))))):
        return xa_mty_rec_members(tail(ms), cons(head(ms), acc))
    else:
        return xa_mty_rec_members(tail(ms), acc)

# Record pattern rules (rule 5) against a scrutinee with exactly one record member `r`: unknown keys and
# `:opt` on a required key.
def xa_mty_chk_rec_single(fs, r, cx):
    if (fs is None):
        return True
    else:
        pf = head(fs)
        fv = xa_gtrec_flat(r, nth(0, cx))
        rf = xa_air_opt_bw_head_group(xa_gtrec_f_fields(fv), head(pf))
        if ((rf is None) and (xa_gtrec_f_open(fv) is None)):
            return xa_mty_err(cx, ("record pattern key " + (head(pf) + (" is not a key of " + xa_mty_fmt(r, cx)))))
        elif ((not (rf is None)) and al_truthy(nth(1, rf)) and (not al_equal(nth(1, pf), "req"))):
            return xa_mty_err(cx, ("key " + (head(pf) + (" is required in " + (xa_mty_fmt(r, cx) + "; drop :opt")))))
        else:
            return xa_mty_chk_rec_single(tail(fs), r, cx)

# Rule 5 for a top-level record arm `i`.
def xa_mty_chk_rec_arm(s, pat, i, atoms, ms, st, cx):
    rms = xa_mty_rec_members(ms, None)
    if (pairp(rms) and
        (tail(rms) is None) and
        (xa_mty_has_any_p(atoms) is None) and
        al_equal(xa_list_len(ms), 1)):
        return xa_mty_chk_rec_single(nth(2, s), head(rms), cx)
    elif (pairp(rms) and (tail(rms) is None)):
        return xa_mty_chk_rec_opt_only(nth(2, s), head(rms), cx)
    else:
        return True

# `:opt` on a key the single record member requires.
def xa_mty_chk_rec_opt_only(fs, r, cx):
    if (fs is None):
        return True
    else:
        pf = head(fs)
        rf = xa_air_opt_bw_head_group(xa_gtrec_f_fields(xa_gtrec_flat(r, nth(0, cx))), head(pf))
        if ((not (rf is None)) and al_truthy(nth(1, rf)) and (not al_equal(nth(1, pf), "req"))):
            return xa_mty_err(cx, ("key " + (head(pf) + (" is required in " + (xa_mty_fmt(r, cx) + "; drop :opt")))))
        else:
            return xa_mty_chk_rec_opt_only(tail(fs), r, cx)

# Reachability (rule 8) and the never-matching arm diagnostic (rule 5).
def xa_mty_chk_reach(s, pat, i, res, atoms, ms, st, cx):
    if al_truthy(xa_mty_any_may_p(s, res, ms, cx)):
        return True
    elif (xa_mty_any_may_p(s, atoms, ms, cx) is None):
        return xa_mty_err(cx, ("match arm " + (str(i) + (" (" + (format_sexp(pat) + (") can never match " + xa_mty_fmt(st, cx)))))))
    else:
        return xa_mty_err(cx, ("unreachable match arm " + (str(i) + (" (" + (format_sexp(pat) + "): every value it matches is matched by an earlier arm")))))

# Missing variants recorded by the expander's matrix for data type `d`, or `'all` when `d` has no entry.
def xa_mty_info_missing(d, info):
    if (info is None):
        return sym("all")
    elif al_equal(head(head(info)), d):
        return nth(2, head(info))
    else:
        return xa_mty_info_missing(d, tail(info))

# True when an atom list holds a gradual `any` member (plain `any`, explicit `("ea")`, or an unbound inference
# variable) rather than a rigid type parameter `("tp" ...)` or opaque `"__unk__"`.
def xa_mty_gradual_any_p(atoms, ms):
    if (atoms is None):
        return None
    elif (al_equal(tail(head(atoms)), "ANY") and
        al_truthy((
            lambda m:
                (
                    True
                    if (m is None)
                    else al_or(xa_gtyp_ea_p(m), lambda: (pairp(m) and al_equal(head(m), "uv")))
                )
        )(nth(head(head(atoms)), ms)))):
        return True
    else:
        return xa_mty_gradual_any_p(tail(atoms), ms)

# Exhaustiveness (rule 7): every residual atom must be covered by the variant matrix, unless a gradual `any` atom
# exists outside `--strict-types` (rigid type parameters `("tp" ...)` and opaque `"__unk__"` always require coverage).
def xa_mty_chk_exhaust(res, atoms, ms, st, info, cx):
    if ((xa_gtyp_subst_strict_p(nth(0, cx)) is None) and al_truthy(xa_mty_gradual_any_p(atoms, ms))):
        return True
    elif (res is None):
        return True
    else:
        a = head(res)
        cls = tail(a)
        miss = (
            xa_mty_info_missing(xa_mty_nom(nth(head(a), ms)), info)
            if al_truthy(xa_mty_pfx_p(cls, "D:"))
            else sym("all")
        )
        if ((not al_eq(miss, sym("all"))) and
            (xa_air_dual_str_mem_p(al_sub(cls, 2, al_len(cls)), miss) is None)):
            return xa_mty_chk_exhaust(tail(res), atoms, ms, st, info, cx)
        else:
            return xa_mty_err(cx, ("non-exhaustive match on " + (xa_mty_fmt(st, cx) + (": missing " + xa_mty_atom_disp(a, ms, cx)))))

# Applies rule 5 (`xa-mty-chk-rec-arm`) to a top-level record summary and every record leaf inside a top-level `or`.
def xa_mty_chk_rec_arms(stk, pat, i, atoms, ms, st, cx):
    if (stk is None):
        return True
    elif (al_equal(head(head(stk)), "or") and pairp(nth(1, head(stk)))):
        return xa_mty_chk_rec_arms(xa_append_fast(nth(1, head(stk)), tail(stk)), pat, i, atoms, ms, st, cx)
    elif al_equal(head(head(stk)), "rec"):
        _ok = xa_mty_chk_rec_arm(head(stk), pat, i, atoms, ms, st, cx)
        return xa_mty_chk_rec_arms(tail(stk), pat, i, atoms, ms, st, cx)
    else:
        return xa_mty_chk_rec_arms(tail(stk), pat, i, atoms, ms, st, cx)

# Walks the arms of a typed match: admissibility, record rules, reachability, then exhaustiveness.
def xa_mty_arm_loop(arms, i, res, atoms, ms, st, info, cx):
    if (arms is None):
        return xa_mty_chk_exhaust(res, atoms, ms, st, info, cx)
    else:
        a = head(arms)
        pat = nth(0, a)
        s = nth(1, a)
        _adm = (xa_mty_chk_admissible(s, res, ms, st, cx) if al_equal(head(s), "ty") else True)
        _nom = (
            xa_mty_chk_nom_adm(s, pat, res, ms, st, cx)
            if al_truthy(xa_str_in(head(s), "struct", "var", "or", "rec"))
            else True
        )
        _rec = (
            xa_mty_chk_rec_arms([s], pat, i, atoms, ms, st, cx)
            if al_truthy(xa_str_in(head(s), "rec", "or"))
            else True
        )
        _reach = (True if al_truthy(nth(3, a)) else xa_mty_chk_reach(s, pat, i, res, atoms, ms, st, cx))
        nres = (res if al_truthy(nth(2, a)) else xa_mty_uncovered(res, [s], ms, cx, None))
        return xa_mty_arm_loop(tail(arms), (i + 1), nres, atoms, ms, st, info, cx)

# Analysis of a typed match over scrutinee type `st`.
def xa_mty_analyze(st, arms, info, cx):
    ms = xa_mty_members(st, nth(0, cx))
    atoms = xa_mty_atoms(ms, 0, nth(1, cx), None)
    return xa_mty_arm_loop(arms, 1, atoms, atoms, ms, st, info, cx)

# First newtype member of type `t0` erased to the struct or ADT named `nm` (its values pass every pattern of `nm`),
# else nil.
def xa_mty_nt_over_nom(t0, nm, cx):
    return xa_mty_nt_over_loop(xa_mty_members(t0, nth(0, cx)), nm, cx)

# Worker of `xa-mty-nt-over-nom` over the members `ms`.
def xa_mty_nt_over_loop(ms, nm, cx):
    if (ms is None):
        return None
    elif (al_truthy(xa_mty_nt_member_p(head(ms), nth(1, cx))) and
        al_truthy(xa_mty_rt_nom_p(head(ms), nm, nth(1, cx)))):
        return head(ms)
    else:
        return xa_mty_nt_over_loop(tail(ms), nm, cx)

# Admissibility of a plain variant `match` arm of data type `nm` over a value of static type `t0` (the legacy match a
# typed one is not, read at its field binders): a newtype over `nm` among the members passes the arm's test like the
# base's own values, so the arm is refused as `xa-mty-chk-nom-adm` refuses one in a typed match.
def xa_mty_chk_nom_member(t0, nm, cx):
    m = xa_mty_nt_over_nom(t0, nm, cx)
    if (m is None):
        return True
    else:
        return xa_mty_err(cx, ("a " + (nm + (" variant pattern cannot be decided against " + (xa_mty_fmt(t0, cx) + (": " + (xa_mty_fmt(m, cx) + (" passes the same runtime test" + xa_mty_adm_hint(m, True, cx)))))))))

# Resolves an ADT discriminant integer `tagk` to `(adt-name . variant-name)` via `st0`, or nil when unknown.
def xa_mty_tag_var_info(tagk, st0):
    dt = xa_sb_get_val(("datatag:" + str(tagk)), st0)
    if (stringp(dt) and al_truthy(xa_typ_is_struct_p(dt))):
        adt = al_sub(dt, 7, al_len(dt))
        dhit = xa_sb_get_val(("data:" + adt), st0)
        tm = xa_sb_get_val((" ?typmeta:" + adt), st0)
        if (pairp(dhit) and numberp(head(dhit)) and pairp(tm) and pairp(nth(2, tm))):
            idx = (tagk - head(dhit))
            rvs = nth(2, tm)
            if ((idx >= 0) and (idx < xa_list_len(rvs))):
                v = nth(idx, rvs)
                return cons(adt, string_downcase(str((head(v) if pairp(v) else v))))
            else:
                return None
        else:
            return None
    else:
        return None

# Runs `xa-mty-chk-nom-adm` for a legacy struct/variant pattern when local `vnm` contains opaque `"__unk__"`.
def xa_mty_chk_legacy_unk_nom(vnm, sum_2, pat, env, state, dyn):
    hit = xa_avl_get(vnm, head(env))
    if (hit is None):
        return True
    else:
        st = xa_gtyp_deref(tail(hit), head(dyn))
        ms = xa_mty_members(st, head(dyn))
        if (xa_air_dual_str_mem_p("__unk__", ms) is None):
            return True
        else:
            cx = xa_mty_cx(state, dyn)
            atoms = xa_mty_atoms(ms, 0, nth(1, cx), None)
            return xa_mty_chk_nom_adm(sum_2, pat, atoms, ms, st, cx)

# Admissibility check for a legacy `match` boxed-struct or ADT-variant header `and`-test against `"__unk__"`,
# emitting the clean typed-match diagnostic before the lowered `vec-len`/`vec-ref` checks run.
def xa_mty_chk_legacy_and(expr, env, state, dyn):
    spr = xa_struct_match_test_pair(expr)
    if (not (spr is None)):
        return xa_mty_chk_legacy_unk_nom(head(spr), ["struct", tail(spr), True], string_to_symbol(tail(spr)), env, state, dyn)
    elif (al_equal(xa_list_len(tail(expr)), 2) and
        pairp(nth(1, expr)) and
        al_equal(xa_list_len(tail(nth(1, expr))), 1) and
        symbolp(nth(1, nth(1, expr))) and
        pairp(nth(2, expr)) and
        symbolp(head(nth(2, expr))) and
        al_equal(str(head(nth(2, expr))), "and") and
        al_equal(xa_list_len(tail(nth(2, expr))), 2)):
        p2b = nth(2, nth(2, expr))
        if (pairp(p2b) and
            symbolp(head(p2b)) and
            al_equal(str(head(p2b)), "__xa_b_eq") and
            al_equal(xa_list_len(tail(p2b)), 2) and
            numberp(nth(2, p2b))):
            vi = xa_mty_tag_var_info(nth(2, p2b), state[3])
            if (vi is None):
                return True
            else:
                return xa_mty_chk_legacy_unk_nom(str(nth(1, nth(1, expr))), ["var", head(vi), tail(vi), True], string_to_symbol(tail(vi)), env, state, dyn)
        else:
            return True
    else:
        return True

# Tail-recursive arm loop for `xa-mty-chk-legacy-case` checking each numeric ADT tag clause against `"__unk__"`.
def xa_mty_chk_legacy_case_arms(cls, atoms, ms, st, cx):
    if (cls is None):
        return True
    else:
        cl = head(cls)
        ks = (head(cl) if pairp(cl) else None)
        if (pairp(ks) and (tail(ks) is None) and numberp(head(ks))):
            vi = xa_mty_tag_var_info(head(ks), nth(1, cx))
            _c = (
                True
                if (vi is None)
                else xa_mty_chk_nom_adm(["var", head(vi), tail(vi), True], string_to_symbol(tail(vi)), atoms, ms, st, cx)
            )
            return xa_mty_chk_legacy_case_arms(tail(cls), atoms, ms, st, cx)
        else:
            return xa_mty_chk_legacy_case_arms(tail(cls), atoms, ms, st, cx)

# Admissibility check for a legacy `match` ADT jump-table `case` against `"__unk__"`, emitting the clean typed-match
# diagnostic before the lowered `vec-len`/`vec-ref` tag probe runs.
def xa_mty_chk_legacy_case(scrut, cls, env, state, dyn):
    if (pairp(scrut) and
        al_equal(head(scrut), sym("if")) and
        al_equal(xa_list_len(tail(scrut)), 3) and
        al_equal(nth(3, scrut), -1)):
        vref = nth(2, scrut)
        if (pairp(vref) and
            symbolp(head(vref)) and
            al_equal(str(head(vref)), "__xa_b_vec-ref") and
            al_equal(xa_list_len(tail(vref)), 2) and
            symbolp(nth(1, vref)) and
            al_equal(nth(2, vref), 0)):
            hit = xa_avl_get(str(nth(1, vref)), head(env))
            if (hit is None):
                return True
            else:
                st = xa_gtyp_deref(tail(hit), head(dyn))
                ms = xa_mty_members(st, head(dyn))
                if (xa_air_dual_str_mem_p("__unk__", ms) is None):
                    return True
                else:
                    cx = xa_mty_cx(state, dyn)
                    atoms = xa_mty_atoms(ms, 0, nth(1, cx), None)
                    return xa_mty_chk_legacy_case_arms(cls, atoms, ms, st, cx)
        else:
            return True
    else:
        return True

# Analysis context from the checker state and the current `dyn`.
def xa_mty_cx(state, dyn):
    return [head(dyn), state[3], state[7], dyn, state[0]]

# Distinct member indices of `atoms` whose atom passes `pred` over `(m cls)` (`kind` selects the predicate).
def xa_mty_res_idx(atoms, ms, tms, cx, acc):
    if (atoms is None):
        return reverse(acc)
    else:
        a = head(atoms)
        return xa_mty_res_idx(tail(atoms), ms, tms, cx, (
            cons(head(a), acc)
            if ((xa_air_dual_str_mem_p(head(a), acc) is None) and
                al_truthy(xa_mty_tms_may_p(tms, nth(head(a), ms), tail(a), cx)))
            else acc
        ))

# Join of candidate types; a `nil` candidate makes the join of the others optional (`str` + `nil` = `(? str)`)
# rather than leaving it to the gradual join.
def xa_mty_join_all(ts, dflt, dyn):
    if al_truthy(xa_air_dual_str_mem_p("nil", ts)):
        r = xa_mty_join_raw(xa_gtyp_drop_nil_loop(ts, None), "nil", dyn)
        return cons(("nil" if al_equal(head(r), "nil") else xa_gtyp_mk_opt(head(r))), tail(r))
    else:
        return xa_mty_join_raw(ts, dflt, dyn)

# Joins a list of types into one `(type . dyn)`; an empty list yields `dflt`. The gradual join stands only when it
# keeps every candidate's precision; a lossy one (`xa-mty-join-lossy-p`) gives way to the closed union of the
# candidates, so a later pattern, field read or call still sees each member (a tuple forging a nominal, a type
# parameter, an erased newtype, a field type) instead of an `any` it would admit. When some candidate is already `any`,
# the full gradual fold runs without early bailout so a negative-obligation candidate still keeps its obligation.
def xa_mty_join_raw(ts, dflt, dyn):
    if (ts is None):
        return cons(dflt, dyn)
    elif (tail(ts) is None):
        return cons(head(ts), dyn)
    elif al_truthy(xa_gtyp_any_nil_p(ts, head(dyn))):
        return xa_mty_join_fold(ts, dyn, None)
    else:
        r = xa_mty_join_fold(ts, dyn, True)
        if al_truthy(xa_mty_join_lossy_p(head(r), ts, head(tail(r)))):
            return cons(xa_gtyp_mk_or(ts), dyn)
        else:
            return r

# Gradual join (`xa-gtyp-join2`) of two or more candidates, left to right; returns `(type . dyn)`. When `bail-p` holds
# (no input candidate is `any`), an `any` or loose partial join (`xa-mty-loose-p`) with candidates left gives `any`, so
# the caller keeps their closed union: a later step can drop the loose mark (an inferred `(vec T 2)` joined with
# `(vec T 3)` or `(vec T)` is a plain `(vec T)`) or wash `any` into a negative-obligation candidate
# (`xa-gtyp-join-any-claim`).
def xa_mty_join_fold(ts, dyn, bail_p):
    if (tail(ts) is None):
        return cons(head(ts), dyn)
    else:
        r = xa_gtyp_join2(head(ts), nth(1, ts), dyn)
        if (al_truthy(bail_p) and
            pairp(tail(tail(ts))) and
            ((xa_gtyp_deref(head(r), head(tail(r))) is None) or
                al_truthy(xa_mty_loose_p(head(r), head(tail(r)))))):
            return cons(None, tail(r))
        else:
            return xa_mty_join_fold(cons(head(r), tail(tail(ts))), tail(r), bail_p)

# True when the gradual join `r` of candidates `ts`, none of them `any`, loses precision: `r` is `any`, or is loose
# (`xa-mty-loose-p`: an `any` slot or field, a bare container, an open record tail, an inferred vector index) while
# some candidate is not that same type (`(tuple i64 UserId)` with `DO` is `any`, `(record (:d UserId))` with
# `(record (:d i64))` is `(record (:d any))`, `(vec i64)` with a bare `vec` is `any`, `(vec OrderId 2)` with a bare
# `vec` is the inferred `(vec OrderId 2)` the bare member never promised).
def xa_mty_join_lossy_p(r, ts, subst):
    if al_truthy(xa_gtyp_any_nil_p(ts, subst)):
        return None
    elif (xa_gtyp_deref(r, subst) is None):
        return True
    elif (xa_mty_loose_p(r, subst) is None):
        return None
    else:
        return al_bool((not al_truthy(xa_mty_all_same_p(ts, xa_gtyp_resolve_eval(r, subst, None), subst))))

# True when every candidate of `ts` resolves to the resolved type `rr`.
def xa_mty_all_same_p(ts, rr, subst):
    if (ts is None):
        return True
    elif al_equal(xa_gtyp_resolve_eval(head(ts), subst, None), rr):
        return xa_mty_all_same_p(tail(ts), rr, subst)
    else:
        return None

# True when type `t0` is loose: it holds a hole (`xa-mty-holes-p`), an open record or an inferred vector index at any
# depth (`xa-mty-open-or-inf-p`).
def xa_mty_loose_p(t0, subst):
    return al_or(xa_mty_holes_p([t0], subst, 0), lambda: xa_mty_open_or_inf_p([t0], subst, 0))

# True when a type term holds an open record (an anonymous tail or a row variable) or an inferred length-indexed
# vector (`("vn" kind elem len 'inf)`): a record join with an open side drops into the tail every key one side alone
# declares (`xa-gtrec-join-common`), and a later pattern reads it untyped; a join of `(vec T N)` with its bare kind
# gives the bare side `T` and `N` (`xa-gtyp-join-vn-one`), which no runtime test checks for an erased `T`.
def xa_mty_open_or_inf_p(stk, subst, n):
    if ((stk is None) or (n > 4096)):
        return None
    else:
        d = xa_gtyp_deref(head(stk), subst)
        rem = tail(stk)
        if (al_truthy(xa_gtrec_term_p(d)) and al_truthy(xa_gtrec_f_open(xa_gtrec_flat(d, subst)))):
            return True
        elif al_truthy(xa_gtyp_vn_p(d)):
            if al_truthy(xa_gtyp_vn_inferred_p(d)):
                return True
            else:
                return xa_mty_open_or_inf_p(cons(nth(2, d), rem), subst, (n + 1))
        elif (pairp(d) and
            al_truthy(xa_str_in(head(d), "g", "h", "m")) and
            pairp(tail(d)) and
            pairp(tail(tail(d))) and
            pairp(nth(2, d))):
            return xa_mty_open_or_inf_p(xa_append_fast(nth(2, d), rem), subst, (n + 1))
        elif (pairp(d) and al_equal(head(d), "fn") and pairp(tail(d)) and pairp(tail(tail(d)))):
            return xa_mty_open_or_inf_p(cons(nth(2, d), xa_append_fast(nth(1, d), rem)), subst, (n + 1))
        elif (pairp(d) and al_truthy(xa_str_in(head(d), "?", "or", "u"))):
            return xa_mty_open_or_inf_p(xa_append_fast(xa_mty_members(d, subst), rem), subst, (n + 1))
        else:
            return xa_mty_open_or_inf_p(rem, subst, (n + 1))

# Clips each candidate member to the pattern type: a member already a subtype keeps its type, an opaque `"__unk__"`
# keeps unknown payloads on bare containers/callables/pids, else the type must keep every obligation the member owes.
def xa_mty_clip(idxs, ms, term, cx, acc):
    if (idxs is None):
        return reverse(acc)
    else:
        m = nth(head(idxs), ms)
        return xa_mty_clip(tail(idxs), ms, term, cx, cons(
            (m if (al_truthy(xa_mty_sub_p(m, term, cx)) or al_truthy(xa_mty_same_adt_p(m, term, cx))) else (xa_mty_clip_unk_eval(term, nth(0, cx), None) if al_equal(m, "__unk__") else xa_mty_chk_widen(m, term, cx))),
            acc
        ))

# Explicit-stack specialization of pattern type `t0` when clipping opaque `"__unk__"`: preserves `"__unk__"` inside
# bare containers (`vec`/`tuple`/`pair`/`list`/`map`/`pvec`/`future`), record `any` fields, `fn`, and `pid`.
def xa_mty_clip_unk_eval(t0, subst, kstk):
    d = xa_gtyp_deref(t0, subst)
    if (d is None):
        return xa_mty_clip_unk_cont("__unk__", subst, kstk)
    elif al_truthy(xa_str_in(d, "vec", "tuple")):
        return xa_mty_clip_unk_cont(["g", "vec", ["__unk__"]], subst, kstk)
    elif al_equal(d, "pair"):
        return xa_mty_clip_unk_cont(["g", "pair", ["__unk__", "__unk__"]], subst, kstk)
    elif al_equal(d, "list"):
        return xa_mty_clip_unk_cont(["g", "list", ["__unk__"]], subst, kstk)
    elif al_equal(d, "map"):
        return xa_mty_clip_unk_cont(["g", "map", ["__unk__", "__unk__"]], subst, kstk)
    elif al_equal(d, "pvec"):
        return xa_mty_clip_unk_cont(["g", "pvec", ["__unk__"]], subst, kstk)
    elif al_equal(d, "future"):
        return xa_mty_clip_unk_cont(["g", "future", ["__unk__"]], subst, kstk)
    elif al_truthy(xa_str_in(d, "fn", "pid")):
        return xa_mty_clip_unk_cont("__unk__", subst, kstk)
    elif (pairp(d) and al_equal(head(d), "?") and pairp(tail(d))):
        return xa_mty_clip_unk_eval(nth(1, d), subst, cons([sym("opt")], kstk))
    elif (pairp(d) and al_equal(head(d), "or") and pairp(tail(d)) and pairp(nth(1, d))):
        ms = nth(1, d)
        return xa_mty_clip_unk_eval(head(ms), subst, cons([sym("or"), None, tail(ms)], kstk))
    elif al_truthy(xa_gtrec_term_p(d)):
        fv = xa_gtrec_flat(d, subst)
        fs = xa_gtrec_f_fields(fv)
        if (fs is None):
            return xa_mty_clip_unk_cont(d, subst, kstk)
        else:
            return xa_mty_clip_unk_eval(nth(2, head(fs)), subst, cons([sym("rec"), head(fs), None, tail(fs), fv], kstk))
    else:
        return xa_mty_clip_unk_cont(d, subst, kstk)

# Continuation for `xa-mty-clip-unk-eval` rebuilding optional, union, and record pattern types over `"__unk__"`.
def xa_mty_clip_unk_cont(val, subst, kstk):
    if (kstk is None):
        return val
    else:
        fr = head(kstk)
        rem = tail(kstk)
        kind = head(fr)
        if al_eq(kind, sym("opt")):
            return xa_mty_clip_unk_cont(xa_gtyp_mk_opt(val), subst, rem)
        elif al_eq(kind, sym("or")):
            ndone = cons(val, nth(1, fr))
            todo = nth(2, fr)
            if (todo is None):
                return xa_mty_clip_unk_cont(xa_gtyp_mk_or(reverse(ndone)), subst, rem)
            else:
                return xa_mty_clip_unk_eval(head(todo), subst, cons([sym("or"), ndone, tail(todo)], rem))
        else:
            f0 = nth(1, fr)
            nf = [nth(0, f0), nth(1, f0), val]
            ndone = cons(nf, nth(2, fr))
            todo = nth(3, fr)
            fv = nth(4, fr)
            if (todo is None):
                return xa_mty_clip_unk_cont(xa_gtrec_mk(reverse(ndone), nth(1, fv), nth(2, fv), nth(3, fv)), subst, rem)
            else:
                return xa_mty_clip_unk_eval(nth(2, head(todo)), subst, cons([sym("rec"), head(todo), ndone, tail(todo), fv], rem))

# Pattern type `term` bound for a known member `m` it does not contain. An exact pattern (`fn`, `vec`, `list`, `map`,
# `(record (:f any))`, ...) widens `m`, so a function inside `m` expecting a refined newtype would then take any value
# (message 18) and a value owing a negative effect obligation would lose it; both are refused.
def xa_mty_chk_widen(m, term, cx):
    if ((m is None) or al_truthy(xa_gtyp_ea_p(m))):
        return term
    else:
        _nt = xa_nt_gchk_refined_in(m, term, nth(1, cx), nth(0, cx))
        if (al_truthy(xa_gtyp_eff_claim_neg_p(m, nth(0, cx))) and
            (xa_gtyp_eff_claim_neg_p(term, nth(0, cx)) is None)):
            return xa_mty_err(cx, ("type pattern " + (xa_mty_fmt(term, cx) + (" would widen " + (xa_mty_fmt(m, cx) + ", dropping the effect obligation it owes (match it at its own type)")))))
        else:
            return term

# True when member `m` applies the parameterized nominal that a bare `"struct:<n>"` pattern type names (the variant
# arm of a `(D T)` member): the bare name unifies with no instance, so the member keeps its own type arguments.
def xa_mty_same_adt_p(m, term, cx):
    d = xa_gtyp_deref(m, nth(0, cx))
    return (
        stringp(term) and
        (
            pairp(d) and
            (
                al_equal(head(d), "g") and
                (pairp(tail(d)) and (stringp(nth(1, d)) and al_equal(term, ("struct:" + nth(1, d)))))
            )
        )
    )

# Residual atoms of type `st` after the prior unguarded arm summaries `pri`, with its members: `(atoms . ms)`.
def xa_mty_residual(st, pri, cx):
    ms = xa_mty_members(st, nth(0, cx))
    atoms = xa_mty_atoms(ms, 0, nth(1, cx), None)
    return cons((atoms if (pri is None) else xa_mty_uncovered(atoms, pri, ms, cx, None)), ms)

# Admissibility (rule 2) of a type-pattern marker over the static type `st` of the value it reads (the residual
# after `priors` at the top of an arm, the projection's type when nested); variant narrowing markers carry a fourth
# element and are exempt, since their arm's header test decides them.
def xa_mty_chk_adm_at(st, spec, cx):
    rs = xa_mty_residual(st, nth(2, spec), cx)
    return xa_mty_chk_admissible(["ty", nth(1, spec), True], head(rs), tail(rs), st, cx)

# Admissibility of a variant or struct pattern inside another pattern, read through the marker `(__xa_mty D nil variant
# V priors)` (`(__xa_mty S nil struct S priors)` for a struct) over the static type `st` of the value it matches: a
# typed match's variant or struct arm rule (`xa-mty-chk-nom-adm`) against the residual after `priors`, which only a
# top-level position carries.
def xa_mty_chk_var_at(st, spec, cx):
    rs = xa_mty_residual(st, xa_nth_safe(5, spec), cx)
    s = (
        ["struct", str(nth(1, spec)), True]
        if al_equal(str(nth(3, spec)), "struct")
        else ["var", str(nth(1, spec)), str(nth(4, spec)), True]
    )
    return xa_mty_chk_nom_adm(s, nth(4, spec), head(rs), tail(rs), st, cx)

# Rule 4 binder type under `(: x T)`: the join of the residual members whose atoms may pass `T`, each clipped to
# `T`; returns `(type . dyn)`.
def xa_mty_binder_type(st, rawt, pri, cx):
    tr = xa_mty_ty_term(rawt, cx)
    term = xa_mty_open_adt(head(tr), cx)
    rs = xa_mty_residual(st, pri, cx)
    tms = xa_mty_members(term, nth(0, cx))
    idxs = xa_mty_res_idx(head(rs), tail(rs), tms, cx, None)
    return xa_mty_join_all(xa_mty_clip(idxs, tail(rs), term, cx, None), term, nth(3, cx))

# A bare `"struct:<n>"` naming a parameterized ADT with no effect parameter becomes `(n ? ...)`, so an `any` member
# clipped to a variant arm's type still reaches that ADT's accessors; any other type is returned unchanged.
def xa_mty_open_adt(term, cx):
    n = (
        al_sub(term, 7, al_len(term))
        if (stringp(term) and (al_len(term) > 7) and al_equal(al_sub(term, 0, 7), "struct:"))
        else ""
    )
    tm = (None if al_equal(n, "") else xa_sb_get_val((" ?typmeta:" + n), nth(1, cx)))
    if (pairp(tm) and (nth(0, tm) > 0) and al_truthy(xa_mty_no_eff_params_p(nth(1, tm)))):
        return ["g", n, xa_mty_nils(nth(0, tm), None)]
    else:
        return term

# True when no declared parameter name carries the effect `!` prefix.
def xa_mty_no_eff_params_p(ps):
    if (ps is None):
        return True
    elif (stringp(head(ps)) and (al_len(head(ps)) > 0) and al_equal(al_at(head(ps), 0), 33)):
        return None
    else:
        return xa_mty_no_eff_params_p(tail(ps))

# A list of `n` gradual (`nil`) type arguments.
def xa_mty_nils(n, acc):
    if (n > 0):
        return xa_mty_nils((n - 1), cons(None, acc))
    else:
        return acc

# Field type of key `k` (mode `req`, `opt`, `dflt`) contributed by one member, or `'none` when no value of it reaches
# the read (a closed record lacking the key under `req`/`dflt`, a member never a map); under `opt` such a record adds
# `nil`, and an open record lacking the key is refused (`xa-mty-open-field`). A typed or inferred map gives its value
# type; a member a map may hide in without one is `any` or refused.
def xa_mty_member_field(m, k, mode, cx):
    if (m is None):
        return None
    elif al_equal(m, "__unk__"):
        if al_equal(mode, "opt"):
            return xa_gtyp_mk_opt("__unk__")
        else:
            return "__unk__"
    elif (pairp(m) and al_equal(head(m), "g") and al_truthy(xa_gtrec_name_p(nth(1, m)))):
        fv = xa_gtrec_flat(m, nth(0, cx))
        rf = xa_air_opt_bw_head_group(xa_gtrec_f_fields(fv), k)
        if (rf is None):
            if al_truthy(xa_gtrec_f_open(fv)):
                return xa_mty_open_field(m, k, cx)
            elif al_equal(mode, "opt"):
                return "nil"
            else:
                return sym("none")
        elif (al_equal(mode, "opt") and (nth(1, rf) is None)):
            return xa_gtyp_mk_opt(nth(2, rf))
        else:
            return nth(2, rf)
    elif (pairp(m) and
        al_truthy(xa_str_in(head(m), "g", "m")) and
        al_equal(nth(1, m), "map") and
        pairp(tail(nth(2, m)))):
        v = nth(1, nth(2, m))
        if al_equal(xa_gtyp_deref(v, nth(0, cx)), "__het__"):
            return xa_mty_unk_field(m, cx)
        elif al_equal(mode, "opt"):
            return xa_gtyp_mk_opt(v)
        else:
            return v
    elif al_equal(m, "map"):
        return None
    elif al_truthy(xa_mty_nt_member_p(m, nth(1, cx))):
        return xa_mty_nt_field(m, cx)
    elif (pairp(m) and al_equal(head(m), "tp")):
        return xa_mty_tp_field(m, mode, cx)
    elif al_truthy(xa_mty_may_map_p(m, cx)):
        return xa_mty_unk_field(m, cx)
    else:
        return sym("none")

# An open record (an anonymous tail or a row variable) gives no type to a key it does not declare, while its values may
# hold that key with any value, so a record pattern reading it is refused, in every mode, as `get` refuses it.
def xa_mty_open_field(m, k, cx):
    return xa_mty_err(cx, ("record pattern key " + (k + (" is not a key of " + (xa_mty_fmt(m, cx) + " (an open record leaves its other keys untyped; declare the key, with :opt when it may be absent)")))))

# True when a value of member `m` may pass a record pattern's `mapp` test: a runtime class of it is a map, a record
# or unknown (a length-indexed vector, which `xa-mty-classes` leaves unknown, is always a vector).
def xa_mty_may_map_p(m, cx):
    return (
        xa_mty_cls_map_p(xa_mty_classes(m, nth(1, cx)))
        if ((pairp(m) and al_equal(head(m), "vn")) is None)
        else None
    )

# True when class list `cs` holds a map, record or unknown class.
def xa_mty_cls_map_p(cs):
    if (cs is None):
        return None
    elif al_truthy(xa_str_in(head(cs), "MAP", "R", "ANY")):
        return True
    else:
        return xa_mty_cls_map_p(tail(cs))

# Field type `any` of member `m`, a map whose value type is unknown (a `"__het__"` slot, a type parameter, an unknown
# member); refused when `m` owes a negative effect obligation, as `xa-gtyp-vecref-neg-chk` refuses an `any` element.
def xa_mty_unk_field(m, cx):
    if al_truthy(xa_gtyp_eff_claim_neg_p(m, nth(0, cx))):
        return xa_mty_err(cx, ("record pattern cannot type a field of " + (xa_mty_fmt(m, cx) + ", which holds a value owing an effect obligation (give it a precise record or map type)")))
    else:
        return None

# Field type a type parameter contributes: none once a predicate refined it to a kind never a map; under
# `--strict-types` the opaque element `get` reads (`<a#v>`, nullable under `opt`); else `any` (`xa-mty-unk-field`).
def xa_mty_tp_field(m, mode, cx):
    rk = xa_gtyp_tp_ref_kind(m)
    if (stringp(rk) and (not al_equal(rk, "map"))):
        return sym("none")
    elif al_truthy(xa_gtyp_subst_strict_p(nth(0, cx))):
        e = xa_gtyp_tp_elem(m, "#v")
        if al_equal(mode, "opt"):
            return xa_gtyp_mk_opt(e)
        else:
            return e
    else:
        return xa_mty_unk_field(m, cx)

# A newtype member a record pattern may match (its erased base is a map, a record or unknown) is refused: the pattern
# would read its representation without its accessor, stripping its identity; one never a map contributes nothing.
def xa_mty_nt_field(m, cx):
    if al_truthy(xa_mty_may_map_p(m, cx)):
        return xa_mty_err(cx, ("record pattern cannot read a field of " + (xa_mty_fmt(m, cx) + " (a newtype is erased to its base representation; unwrap it with its accessor first)")))
    else:
        return sym("none")

# Field types of the residual members (distinct indices) of a record position.
def xa_mty_field_cands(atoms, ms, k, mode, cx, seen, acc):
    if (atoms is None):
        return reverse(acc)
    else:
        i = head(head(atoms))
        if al_truthy(xa_air_dual_str_mem_p(i, seen)):
            return xa_mty_field_cands(tail(atoms), ms, k, mode, cx, seen, acc)
        else:
            ft = xa_mty_member_field(nth(i, ms), k, mode, cx)
            return xa_mty_field_cands(tail(atoms), ms, k, mode, cx, cons(i, seen), (acc if al_eq(ft, sym("none")) else cons(ft, acc)))

# Residual atoms of `atoms` that may match the enclosing record pattern summary `rsum`.
def xa_mty_filter_rec(atoms, ms, rsum, cx, acc):
    if (atoms is None):
        return reverse(acc)
    else:
        a = head(atoms)
        return xa_mty_filter_rec(tail(atoms), ms, rsum, cx, (cons(a, acc) if al_truthy(xa_mty_sum_may_p(rsum, nth(head(a), ms), tail(a), cx)) else acc))

# Rule 4 field type over every matching record, map and `any` member the position may hold; returns `(type . dyn)`.
def xa_mty_field_type(st, k, mode, pri, rsum, cx):
    rs = xa_mty_residual(st, pri, cx)
    atoms = (head(rs) if (rsum is None) else xa_mty_filter_rec(head(rs), tail(rs), rsum, cx, None))
    return xa_mty_join_all(xa_mty_field_cands(atoms, tail(rs), str(k), string_downcase(str(mode)), cx, None, None), None, nth(3, cx))

# Non-`nil` part of a type (for `__xa_nn`).
def xa_mty_nonnil(t0, subst):
    d = xa_gtyp_deref(t0, subst)
    if (pairp(d) and al_equal(head(d), "?")):
        return nth(1, d)
    else:
        return d

# Synchronously types expression `e` in `env`; returns `(type . dyn)`.
def xa_mty_sync(e, env, state, dyn):
    return xa_gtyp_eval(e, env, None, state, dyn)

# Joins the types of several static descriptors (one per `or` alternative); returns `(type . dyn)`.
def xa_mty_msrc(sdxs, env, state, dyn, acc):
    if (sdxs is None):
        return xa_mty_join_all(reverse(acc), None, dyn)
    else:
        r = xa_mty_sync(head(sdxs), env, state, dyn)
        return xa_mty_msrc(tail(sdxs), env, state, tail(r), cons(head(r), acc))

# Types a defaulted field's default against the field type (rule 5 default diagnostic, unguarded record-cast ban,
# and message 18: an `any` default never binds as a refined newtype); returns `(type . dyn)`.
def xa_mty_eval_dflt(spec, e, env, state, dyn):
    mr = xa_mty_sync(nth(1, spec), env, state, dyn)
    fr = xa_mty_field_type(head(mr), nth(2, spec), sym("dflt"), nth(3, spec), xa_nth_safe(4, spec), xa_mty_cx(state, tail(mr)))
    exp = head(fr)
    dr = xa_mty_sync(e, env, state, tail(fr))
    _bc = (
        True
        if ((exp is None) or al_equal(head(dr), "__err__"))
        else xa_gtrec_chk_binder_cast(head(dr), exp, head(tail(dr)), "record pattern default")
    )
    _nt = (True if (exp is None) else xa_nt_gchk_refined(head(dr), exp, state, tail(dr)))
    if (exp is None):
        return dr
    elif al_truthy(head(xa_gtyp_unify_one(head(dr), exp, tail(dr)))):
        return cons(exp, tail(dr))
    else:
        return xa_mty_err(xa_mty_cx(state, tail(dr)), ("record pattern default for " + (str(nth(2, spec)) + (" expected " + (xa_mty_fmt(exp, xa_mty_cx(state, tail(dr))) + (", got " + xa_mty_fmt(head(dr), xa_mty_cx(state, tail(dr)))))))))

# Extracts the `nv` binder slot types from one `or`-pattern disjunct result (`'mv` or `'vec`), or `'skip` on bottom.
def xa_mty_mor_slots(atyp, mode, nv, subst):
    d = xa_gtyp_deref_raw(atyp, subst)
    if al_equal(d, "__err__"):
        return sym("skip")
    elif al_eq(mode, sym("mv")):
        if (pairp(d) and
            al_equal(head(d), "values") and
            pairp(nth(1, d)) and
            al_equal(xa_list_len(tail(nth(1, d))), nv)):
            return tail(nth(1, d))
        else:
            return xa_mty_nils(nv, None)
    elif (pairp(d) and
        al_equal(head(d), "h") and
        al_equal(nth(1, d), "vec") and
        pairp(nth(2, d)) and
        al_equal(xa_list_len(tail(nth(2, d))), nv)):
        return tail(nth(2, d))
    elif (pairp(d) and
        al_equal(head(d), "g") and
        al_equal(nth(1, d), "vec") and
        pairp(tail(tail(tail(d)))) and
        pairp(nth(3, d)) and
        al_equal(xa_list_len(tail(nth(3, d))), nv)):
        return tail(nth(3, d))
    else:
        return xa_mty_nils(nv, None)

# Prepends each reachable (non-`"__err__"`) binder slot type onto its per-binder candidate list.
def xa_mty_mor_add_cols(slots, cols, acc):
    if al_eq(slots, sym("skip")):
        return cols
    elif (cols is None):
        return reverse(acc)
    else:
        s = head(slots)
        c = head(cols)
        return xa_mty_mor_add_cols(tail(slots), tail(cols), cons((c if al_equal(s, "__err__") else cons(s, c)), acc))

# True when `cur` is the unmatched failure fallback emitted by `xa-mac-or-bind-once`.
def xa_mty_mor_fail_p(cur, mode):
    if al_eq(mode, sym("vec")):
        return al_bool((cur is None))
    else:
        return (
            pairp(cur) and
            (
                symbolp(head(cur)) and
                (al_equal(str(head(cur)), "values") and (pairp(tail(cur)) and al_bool((nth(1, cur) is None))))
            )
        )

# Walks the `if`-cascade of an `or`-pattern binder producer, collecting per-binder types from each reachable disjunct.
def xa_mty_mor_loop(cur, mode, nv, env, state, dyn, cols):
    if (pairp(cur) and
        symbolp(head(cur)) and
        al_equal(str(head(cur)), "if") and
        pairp(tail(cur)) and
        pairp(tail(tail(cur))) and
        pairp(tail(tail(tail(cur))))):
        tst = nth(1, cur)
        arm = nth(2, cur)
        rest = nth(3, cur)
        dyn1 = tail(xa_mty_sync(tst, env, state, dyn))
        yes = xa_gtyp_f64_test_env(tst, True, env, state, head(dyn1))
        no = xa_gtyp_f64_test_env(tst, None, env, state, head(dyn1))
        tenv = (xa_gtyp_if_then_env(tst, tail(yes), state, dyn1) if al_truthy(yes) else None)
        eenv = (xa_gtyp_if_else_env(tst, tail(no), state, dyn1) if al_truthy(no) else None)
        ar = (xa_mty_sync(arm, tenv, state, dyn1) if al_truthy(yes) else None)
        dyn2 = (tail(ar) if al_truthy(yes) else dyn1)
        cols1 = (
            xa_mty_mor_add_cols(xa_mty_mor_slots(head(ar), mode, nv, head(dyn2)), cols, None)
            if al_truthy(yes)
            else cols
        )
        if al_truthy(no):
            return xa_mty_mor_loop(rest, mode, nv, eenv, state, dyn2, cols1)
        else:
            return cons(cols1, dyn2)
    elif al_truthy(xa_mty_mor_fail_p(cur, mode)):
        return cons(cols, dyn)
    else:
        ar = xa_mty_sync(cur, env, state, dyn)
        cols1 = xa_mty_mor_add_cols(xa_mty_mor_slots(head(ar), mode, nv, head(tail(ar))), cols, None)
        return cons(cols1, tail(ar))

# Joins per-binder candidate lists with exact closed-union fallback (`xa-mty-join-all`) so incompatible alternatives never wash to `any`.
def xa_mty_mor_join_cols(cols, dyn, acc):
    if (cols is None):
        return cons(reverse(acc), dyn)
    else:
        col = head(cols)
        if (col is None):
            return xa_mty_mor_join_cols(tail(cols), dyn, cons("__err__", acc))
        else:
            jr = xa_mty_join_all(reverse(col), None, dyn)
            return xa_mty_mor_join_cols(tail(cols), tail(jr), cons(head(jr), acc))

# Types an `(__xa_mor mode nv)` `or`-pattern binder cascade without `nil`-fallback poisoning or `any` erasure.
def xa_mty_eval_mor(spec, e, env, state, dyn):
    mode = nth(1, spec)
    nv = nth(2, spec)
    cr = xa_mty_mor_loop(e, mode, nv, env, state, dyn, xa_mty_nils(nv, None))
    jr = xa_mty_mor_join_cols(head(cr), tail(cr), None)
    res = (
        ["values", cons("bool", head(jr))]
        if al_eq(mode, sym("mv"))
        else ["?", ["g", "tuple", cons("bool", head(jr))]]
    )
    return cons(res, tail(jr))

# Evaluates a Wave-T18 marker for the generic checker (dispatched from `xa-gtyp-eval-uniq` before any ADT field
# marker): binder types come from the spec, never from the wrapped probe read.
def xa_mty_eval(spec, args, env, kstk, state, dyn):
    hd = str(head(spec))
    e = nth(1, args)
    if al_equal(hd, "__xa_many"):
        return xa_gtyp_cont(None, env, kstk, state, dyn)
    elif al_equal(hd, "__xa_nn"):
        r = xa_mty_sync(e, env, state, dyn)
        return xa_gtyp_cont(xa_mty_nonnil(head(r), head(tail(r))), env, kstk, state, tail(r))
    elif al_equal(hd, "__xa_mty"):
        r = xa_mty_sync(e, env, state, dyn)
        cx = xa_mty_cx(state, tail(r))
        _adm = (xa_mty_chk_adm_at(head(r), spec, cx) if (pairp(tail(tail(tail(spec)))) is None) else (xa_mty_chk_var_at(head(r), spec, cx) if pairp(tail(tail(tail(tail(spec))))) else True))
        bt = xa_mty_binder_type(head(r), nth(1, spec), nth(2, spec), cx)
        return xa_gtyp_cont(head(bt), env, kstk, state, tail(bt))
    elif al_equal(hd, "__xa_msrc"):
        r = xa_mty_msrc(tail(spec), env, state, dyn, None)
        return xa_gtyp_cont(head(r), env, kstk, state, tail(r))
    elif al_equal(hd, "__xa_mor"):
        r = xa_mty_eval_mor(spec, e, env, state, dyn)
        return xa_gtyp_cont(head(r), env, kstk, state, tail(r))
    elif al_equal(hd, "__xa_mfld"):
        r = xa_mty_sync(nth(1, spec), env, state, dyn)
        ft = xa_mty_field_type(head(r), nth(2, spec), nth(3, spec), nth(4, spec), xa_nth_safe(5, spec), xa_mty_cx(state, tail(r)))
        return xa_gtyp_cont(head(ft), env, kstk, state, tail(ft))
    elif al_equal(hd, "__xa_mdflt"):
        r = xa_mty_eval_dflt(spec, e, env, state, dyn)
        return xa_gtyp_cont(head(r), env, kstk, state, tail(r))
    elif al_equal(hd, "__xa_mchk"):
        r = xa_mty_sync(nth(1, spec), env, state, dyn)
        return xa_gtyp_cont("bool", env, kstk, state, tail(r))
    else:
        r = xa_mty_sync(nth(1, spec), env, state, dyn)
        _a = xa_mty_analyze(head(r), nth(2, spec), nth(3, spec), xa_mty_cx(state, tail(r)))
        return xa_gtyp_eval(e, env, kstk, state, tail(r))

