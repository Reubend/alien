# [Alien pure view (python) | 229 fns, 0 structs | 0 effectful]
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
def al_map_get_or(m, k, d):  # preserves nil values when key is present
    if not isinstance(m, dict): raise TypeError("map-get-or: expected map")
    return m[k] if k in m else d
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Canonical lowercase spelling of a trait, type, method, or binder symbol, used as the key of every T9C table.
def xan_t9c_lc(x):
    return string_downcase(str(x))

# Canonical key of a type an impl may be written for. A named type keys by its lowercase spelling; a
# container type keys by the lowercase rendering of its whole expression, so `(list i64)` names exactly one
# impl and can never collide with a declared name (a declared name holds no parenthesis).
def xan_t9c_ty_key(ty):
    c = xan_canon_prim_type_expr(ty)
    if symbolp(c):
        return xan_t9c_lc(c)
    else:
        return string_downcase(format_sexp(c))

# Membership of a type in a list of types, compared by canonical key so container types compare structurally.
def xan_t9c_ty_mem_p(ty, tys):
    if (tys is None):
        return None
    elif al_equal(xan_t9c_ty_key(ty), xan_t9c_ty_key(head(tys))):
        return True
    else:
        return xan_t9c_ty_mem_p(ty, tail(tys))

# The scalars this verifier models exactly, the base case of every modelled type. Wave-T11 adds the exact
# unbounded `int`; `num` and `f64` stay out, so an impl on either fails closed as unmodelled.
def xan_t9c_scalar_type_p(s):
    return (al_equal(s, "i64") or (al_equal(s, "int") or (al_equal(s, "bool") or al_equal(s, "str"))))

# Only types this verifier models exactly may carry a trait impl, so no obligation is discharged vacuously:
# the modelled scalars plus the declared pure struct and data types collected in `mts`.
def xan_t9c_modeled_type_p(ty, mts):
    return (
        (lambda s: al_or(xan_t9c_scalar_type_p(s), lambda: al_bool((s in mts))))(xan_t9c_ty_key(ty))
        if al_truthy(xan_name_sym_p(ty))
        else None
    )

# A readable type expression: a plain symbol, or a proper list of such shapes and numeric lengths. Anything
# else (a sigil, a qualified name, a value) is refused so no junk can reach the receiver resolver.
def xan_t9c_type_expr_p(ty):
    if al_truthy(xan_name_sym_p(ty)):
        return (
            al_bool((not al_truthy(xan_sym_bang_p(ty)))) and
            al_bool((not al_truthy(xan_has_slash_p(str(ty)))))
        )
    elif (pairp(ty) and al_truthy(xan_proper_list_p(ty))):
        return xan_t9c_type_exprs_p(ty)
    else:
        return None

# Component check of `xan-t9c-type-expr-p`; a numeric component is the length of a `(vec T N)`.
def xan_t9c_type_exprs_p(xs):
    if (xs is None):
        return True
    elif (not pairp(xs)):
        return None
    elif numberp(head(xs)):
        return xan_t9c_type_exprs_p(tail(xs))
    elif (not al_truthy(xan_t9c_type_expr_p(head(xs)))):
        return None
    else:
        return xan_t9c_type_exprs_p(tail(xs))

# Canonical head of a container type expression, or the empty string for anything else.
def xan_t9c_ty_head(ty):
    if (pairp(ty) and
        al_truthy(xan_proper_list_p(ty)) and
        symbolp(head(ty)) and
        (not (head(ty) is None))):
        return xan_t9c_lc(head(ty))
    else:
        return ""

# Type `car` reads: the element of a `(list T)` or `(pvec T)`, or the left component of a `(pair A B)`.
# This mirrors the compiler's own `xa-tr-elem-ty`, so the verifier types the receiver it will lower.
def xan_t9c_car_ty(ty):
    h = xan_t9c_ty_head(ty)
    n = xan_proper_list_len(ty)
    if (al_num_eq(n, 2) and (al_equal(h, "list") or al_equal(h, "pvec"))):
        return nth(1, ty)
    elif (al_num_eq(n, 3) and al_equal(h, "pair")):
        return nth(1, ty)
    else:
        return None

# Type `cdr` returns: a list spine keeps its own type, a `(pair A B)` yields its right component.
def xan_t9c_cdr_ty(ty):
    h = xan_t9c_ty_head(ty)
    n = xan_proper_list_len(ty)
    if (al_num_eq(n, 2) and al_equal(h, "list")):
        return ty
    elif (al_num_eq(n, 3) and al_equal(h, "pair")):
        return nth(2, ty)
    else:
        return None

# Element type `at`/`vec-ref` reads from a `(vec T)`, a length-indexed `(vec T N)`, or a `(pvec T)`.
def xan_t9c_vec_elem_ty(ty):
    h = xan_t9c_ty_head(ty)
    n = xan_proper_list_len(ty)
    if (al_num_eq(n, 2) and (al_equal(h, "vec") or al_equal(h, "pvec"))):
        return nth(1, ty)
    elif (al_num_eq(n, 3) and al_equal(h, "vec") and numberp(nth(2, ty))):
        return nth(1, ty)
    else:
        return None

# A type the receiver environment may carry: a modelled type, or a container of modelled types whose
# elements `car`, `cdr`, `at` and `vec-ref` can be read back at a known type.
def xan_t9c_env_type_p(ty, mts):
    if al_truthy(xan_t9c_modeled_type_p(ty, mts)):
        return True
    elif (not pairp(ty)):
        return None
    else:
        h = xan_t9c_ty_head(ty)
        n = xan_proper_list_len(ty)
        if (al_num_eq(n, 2) and (al_equal(h, "list") or al_equal(h, "vec") or al_equal(h, "pvec"))):
            return xan_t9c_env_type_p(nth(1, ty), mts)
        elif (al_num_eq(n, 3) and al_equal(h, "vec") and numberp(nth(2, ty))):
            return xan_t9c_env_type_p(nth(1, ty), mts)
        elif (al_num_eq(n, 3) and al_equal(h, "pair")):
            return (
                xan_t9c_env_type_p(nth(2, ty), mts)
                if al_truthy(xan_t9c_env_type_p(nth(1, ty), mts))
                else None
            )
        else:
            return None

# Field types one struct declaration declares, paired with a readability flag: a field spec that is not a
# `(name type ...)` pair leaves the whole declaration unmodelled rather than modelled with a guessed field.
def xan_t9c_mts_sfields(fs, acc):
    if (fs is None):
        return cons(True, reverse(acc))
    elif (not (pairp(fs) and
        pairp(head(fs)) and
        al_truthy(xan_proper_list_p(head(fs))) and
        (xan_proper_list_len(head(fs)) >= 2) and
        symbolp(head(head(fs))) and
        (not (head(head(fs)) is None)))):
        return cons(None, None)
    else:
        return xan_t9c_mts_sfields(tail(fs), cons(nth(1, head(fs)), acc))

# Field types of every variant of one data declaration, with the same readability flag.
def xan_t9c_mts_dfields(vars, acc):
    if (vars is None):
        return cons(True, acc)
    elif al_truthy(xan_name_sym_p(head(vars))):
        return xan_t9c_mts_dfields(tail(vars), acc)
    elif (pairp(head(vars)) and
        al_truthy(xan_proper_list_p(head(vars))) and
        symbolp(head(head(vars))) and
        (not (head(head(vars)) is None))):
        r = xan_t9c_mts_sfields(tail(head(vars)), None)
        if (head(r) is None):
            return cons(None, None)
        else:
            return xan_t9c_mts_dfields(tail(vars), xan_append_fast(acc, tail(r)))
    else:
        return cons(None, None)

# Candidate declared types with their field types. A parameterized header or an unreadable field shape is
# left out of the candidate set, so such a type is never modelled and every impl on it fails closed.
def xan_t9c_mts_cands(forms, acc):
    if (forms is None):
        return acc
    else:
        f = head(forms)
        return xan_t9c_mts_cands(tail(forms), (
            acc
            if (not (pairp(f) and
                al_truthy(xan_proper_list_p(f)) and
                symbolp(head(f)) and
                pairp(tail(f)) and
                al_truthy(xan_name_sym_p(head(tail(f))))))
            else (
                lambda hd, nm:
                    ((
                        lambda r:
                            (map_put(acc, xan_t9c_lc(nm), tail(r)) if al_truthy(head(r)) else acc)
                    )(xan_t9c_mts_sfields(tail(tail(f)), None)) if (al_eq(hd, sym("struct")) or al_eq(hd, sym("defstruct"))) else ((
                        lambda r:
                            (map_put(acc, xan_t9c_lc(nm), tail(r)) if al_truthy(head(r)) else acc)
                    )(xan_t9c_mts_dfields(tail(tail(f)), None)) if al_eq(hd, sym("data")) else acc))
            )(head(f), head(tail(f)))
        ))

# Seed the fixpoint with every candidate, which the removal rounds then narrow.
def xan_t9c_mts_seed(keys, acc):
    if (keys is None):
        return acc
    else:
        return xan_t9c_mts_seed(tail(keys), map_put(acc, head(keys), True))

# True when every field type of one candidate is a modelled scalar or a type still in the candidate set.
def xan_t9c_mts_fields_ok_p(tys, cur):
    if (tys is None):
        return True
    elif (not (al_truthy(xan_name_sym_p(head(tys))) and
        al_truthy((lambda s: al_or(xan_t9c_scalar_type_p(s), lambda: al_bool((s in cur))))(xan_t9c_lc(head(tys)))))):
        return None
    else:
        return xan_t9c_mts_fields_ok_p(tail(tys), cur)

# One removal round over the surviving set, dropping every type that declares an unmodelled field type.
def xan_t9c_mts_round(keys, cands, cur, acc):
    if (keys is None):
        return acc
    else:
        return xan_t9c_mts_round(tail(keys), cands, cur, (
            map_put(acc, head(keys), True)
            if al_truthy(xan_t9c_mts_fields_ok_p(al_map_get_or(cands, head(keys), None), cur))
            else acc
        ))

# Greatest fixpoint of the removal round: a declared type survives only when every field type is modelled,
# so one unmodelled field (f64, pid, future, a container, an unknown name) removes its owner and every
# type that reaches it, while mutually recursive declarations of modelled fields stay modelled.
def xan_t9c_mts_fix(cands, cur, fuel):
    nxt = xan_t9c_mts_round(map_keys(cur), cands, cur, {})
    if (al_num_eq(al_len(nxt), al_len(cur)) or (fuel <= 0)):
        return nxt
    else:
        return xan_t9c_mts_fix(cands, nxt, al_wrap((fuel - 1)))

# Adds the Wave-T21 newtypes over a modelled scalar (`xan-t21a-nominal-scalars`) as field-free candidates, so
# `(impl (Trait UserId) ...)`, a struct field of such a type and the `dyn` ADT a `(pack-dyn Trait (make-port p))`
# generates all resolve on the newtype's own nominal key.
def xan_t9c_mts_add_nominal(ks, cands):
    if (ks is None):
        return cands
    else:
        return xan_t9c_mts_add_nominal(tail(ks), map_put(cands, head(ks), None))

# Declared struct and data types (plus the nominal newtypes `nts`) this verifier models exactly, keyed by name.
def xan_t9c_mts(forms, nts):
    cands = xan_t9c_mts_add_nominal(map_keys(nts), xan_t9c_mts_cands(forms, {}))
    ks = map_keys(cands)
    return xan_t9c_mts_fix(cands, xan_t9c_mts_seed(ks, {}), xan_proper_list_len(ks))

# Result types of the accessors and functional updaters one struct declaration generates.
def xan_t9c_sop_fields(nstr, nm, fs, acc):
    if (fs is None):
        return acc
    else:
        fnm = xan_t9c_lc(head(head(fs)))
        fty = nth(1, head(fs))
        return xan_t9c_sop_fields(nstr, nm, tail(fs), map_put((map_put(acc, (nstr + "-" + fnm), fty) if al_truthy(xan_t9c_type_expr_p(fty)) else acc), (nstr + "-with-" + fnm), nm))

# Result types of every operation one struct declaration generates, so a trait call on a field read or on a
# freshly constructed record resolves at the type the compiler gives it.
def xan_t9c_sop_struct(nm, fs, acc):
    nstr = xan_t9c_lc(nm)
    return xan_t9c_sop_fields(nstr, nm, fs, xan_t9c_put_sym_keys(xan_struct_make_syms(nm), nm, map_put(acc, (nstr + "-p"), sym("bool"))))

# Result types of the constructor, predicate and accessors of one data variant.
def xan_t9c_sop_var(dnm, v, acc):
    if al_truthy(xan_name_sym_p(v)):
        return map_put(map_put(acc, xan_t9c_lc(v), dnm), (xan_t9c_lc(v) + "-p"), sym("bool"))
    else:
        vstr = xan_t9c_lc(head(v))
        return xan_t9c_sop_vfields(vstr, tail(v), map_put(map_put(acc, vstr, dnm), (vstr + "-p"), sym("bool")))

# Accessor result types of one data variant's fields.
def xan_t9c_sop_vfields(vstr, fs, acc):
    if (fs is None):
        return acc
    else:
        fnm = xan_t9c_lc(head(head(fs)))
        fty = nth(1, head(fs))
        return xan_t9c_sop_vfields(vstr, tail(fs), (map_put(acc, (vstr + "-" + fnm), fty) if al_truthy(xan_t9c_type_expr_p(fty)) else acc))

# Result types of every operation one data declaration generates, variant by variant.
def xan_t9c_sop_data(nm, vars, acc):
    if (vars is None):
        return acc
    else:
        return xan_t9c_sop_data(nm, tail(vars), xan_t9c_sop_var(nm, head(vars), acc))

# Index the operations every readable struct and data declaration generates with their result types.
def xan_t9c_sops(forms, acc):
    if (forms is None):
        return acc
    else:
        f = head(forms)
        return xan_t9c_sops(tail(forms), (
            acc
            if (not (pairp(f) and
                al_truthy(xan_proper_list_p(f)) and
                symbolp(head(f)) and
                pairp(tail(f)) and
                al_truthy(xan_name_sym_p(head(tail(f))))))
            else (
                lambda hd, nm:
                    ((
                        lambda r:
                            (xan_t9c_sop_struct(nm, tail(tail(f)), acc) if al_truthy(head(r)) else acc)
                    )(xan_t9c_mts_sfields(tail(tail(f)), None)) if (al_eq(hd, sym("struct")) or al_eq(hd, sym("defstruct"))) else ((
                        lambda r:
                            (
                                xan_t9c_sop_data(nm, tail(tail(f)), map_put(acc, (xan_t9c_lc(nm) + "-p"), sym("bool")))
                                if al_truthy(head(r))
                                else acc
                            )
                    )(xan_t9c_mts_dfields(tail(tail(f)), None)) if al_eq(hd, sym("data")) else acc))
            )(head(f), head(tail(f)))
        ))

# Lowercase hex digit of one nibble, the alphabet of the `z<hh>` escape of the shared naming contract.
def xan_t9c_hex(v):
    return al_sub("0123456789abcdef", v, al_wrap((v + 1)))

# Z-encodes one lowercased name component exactly as the compiler's `xa-tr-zenc` does: `[a-y0-9]` is kept, `z`
# doubles and every other byte becomes `z<hh>`, so components never contain `_` and the names are injective.
def xan_t9c_zenc_loop(s, i, n, acc):
    if (i >= n):
        return acc
    else:
        c = al_at(s, i)
        return xan_t9c_zenc_loop(s, al_wrap((i + 1)), n, (acc + ("zz" if al_num_eq(c, 122) else (al_sub(s, i, al_wrap((i + 1))) if (((c >= 97) and (c <= 122)) or ((c >= 48) and (c <= 57))) else ("z" + xan_t9c_hex(al_div(c, 16)) + xan_t9c_hex((c % 16)))))))

# Z-encoded component of a generated name.
def xan_t9c_zenc(s):
    return xan_t9c_zenc_loop(s, 0, al_len(s), "")

# Index just past the last `__` of a flattened name, or 0 when it carries none. Module flattening joins a
# module name to a member name with exactly that separator.
def xan_t9c_last_uu(s, i, last):
    if (al_wrap((i + 1)) >= al_len(s)):
        return last
    elif (al_num_eq(al_at(s, i), 95) and al_num_eq(al_at(s, al_wrap((i + 1))), 95)):
        return xan_t9c_last_uu(s, al_wrap((i + 2)), al_wrap((i + 2)))
    else:
        return xan_t9c_last_uu(s, al_wrap((i + 1)), last)

# Method component of a lowered impl name: the method's own base name, with its trait's module prefix
# stripped. The trait component already carries that prefix, so stripping it keeps the generated name both
# injective and identical to the compiler's, which also names the method by its base name.
def xan_t9c_meth_base(trlc, mlc):
    cut = xan_t9c_last_uu(trlc, 0, 0)
    if ((cut > 0) and (al_len(mlc) > cut) and al_truthy(string_eq_at(mlc, 0, al_sub(trlc, 0, cut)))):
        return al_sub(mlc, cut, al_len(mlc))
    else:
        return mlc

# Mangled name of a lowered impl method, the only entry point through which a trait call is ever verified. It is
# the compiler's own `__xat_impl_<trait>_<type>_<method>` name, so a verified model names the binary's function.
def xan_t9c_impl_name(trlc, tylc, mlc):
    return string_to_symbol(("__xat_impl_" + xan_t9c_zenc(trlc) + "_" + xan_t9c_zenc(tylc) + "_" + xan_t9c_zenc(xan_t9c_meth_base(trlc, mlc))))

# Suffix accumulator naming one monomorphic instance, one `_<type>` per constrained type parameter.
def xan_t9c_inst_sfx(tys, acc):
    if (tys is None):
        return acc
    else:
        return xan_t9c_inst_sfx(tail(tys), (acc + "_" + xan_t9c_zenc(xan_t9c_ty_key(head(tys)))))

# Mangled name of one monomorphic instance of a constrained generic, for example max-of__xat_i64.
def xan_t9c_inst_name(f, tys):
    return string_to_symbol((str(f) + "__xat" + xan_t9c_inst_sfx(tys, "")))

# Impl table key pairing a trait with the concrete type it is implemented for.
def xan_t9c_impl_key(trlc, tylc):
    return (trlc + "|" + tylc)

# Impl table key of one lowered method inside a (trait, type) impl block.
def xan_t9c_meth_key(trlc, tylc, mlc):
    return (trlc + "|" + tylc + "|" + mlc)

# Declared traits, keyed by canonical trait name.
def xan_t9c_gt_traits(gt):
    return al_at(gt, 0)

# Owning trait of every globally unique trait method name.
def xan_t9c_gt_mmap(gt):
    return al_at(gt, 1)

# Set of (trait, type) pairs that have an impl block.
def xan_t9c_gt_implset(gt):
    return al_at(gt, 2)

# Lowered record of every impl method, keyed by trait, type, and method.
def xan_t9c_gt_implmeth(gt):
    return al_at(gt, 3)

# Constrained generic records, keyed by canonical function name.
def xan_t9c_gt_gmap(gt):
    return al_at(gt, 5)

# Declared return types of every callable name, used to infer trait receivers through calls.
def xan_t9c_gt_rmap(gt):
    return al_at(gt, 6)

# Concrete type tuples each constrained generic is monomorphized at.
def xan_t9c_gt_imap(gt):
    return al_at(gt, 7)

# Declared struct and data types this verifier models exactly, the types an impl may be written for.
def xan_t9c_gt_mts(gt):
    return al_at(gt, 8)

# Signatures of the program's plain parametric defs, so a call through one still types its result.
def xan_t9c_gt_smap(gt):
    return al_at(gt, 9)

# Name of a plain or parameterized def header without validating it, for error context and collision checks.
def xan_t9c_hdr_name(hdr):
    if symbolp(hdr):
        return hdr
    elif (pairp(hdr) and symbolp(head(hdr))):
        return head(hdr)
    else:
        return None

# Scan a def header's parameter list for a `(tyvar Trait ...)` constraint list that marks the header as constrained.
def xan_t9c_any_constraint_p(ps):
    if (ps is None):
        return None
    elif (pairp(head(ps)) and
        al_truthy(xan_proper_list_p(head(ps))) and
        (xan_proper_list_len(head(ps)) >= 2)):
        return True
    else:
        return xan_t9c_any_constraint_p(tail(ps))

# A def header is a constrained generic exactly when it binds at least one (tyvar Trait) constraint pair.
def xan_t9c_constrained_hdr_p(hdr):
    return (
        (
            (xan_t9c_any_constraint_p(tail(hdr)) if symbolp(head(hdr)) else None)
            if al_truthy(xan_proper_list_p(hdr))
            else None
        )
        if pairp(hdr)
        else None
    )

# True when a program uses any Wave-T9C form, so programs without traits take the untouched fast path.
def xan_t9c_present_p(forms):
    if (forms is None):
        return None
    elif (not (pairp(head(forms)) and
        al_truthy(xan_proper_list_p(head(forms))) and
        symbolp(head(head(forms))))):
        return xan_t9c_present_p(tail(forms))
    else:
        f = head(forms)
        if (al_eq(head(f), sym("trait")) or al_eq(head(f), sym("impl"))):
            return True
        elif (al_truthy(xan_def_head_p(head(f))) and
            pairp(tail(f)) and
            al_truthy(xan_t9c_constrained_hdr_p(head(tail(f))))):
            return True
        else:
            return xan_t9c_present_p(tail(forms))

# Push a vector literal's elements onto a traversal stack so the reserved-name scan sees vector contents too.
def xan_t9c_push_vec(v, i, acc):
    if (i < 0):
        return acc
    else:
        return xan_t9c_push_vec(v, al_wrap((i - 1)), cons(al_at(v, i), acc))

# Find any source symbol inside the reserved __xat_ namespace, which would let a program forge a lowered name.
def xan_t9c_scan_reserved(stk):
    if (stk is None):
        return None
    else:
        e = head(stk)
        if pairp(e):
            return xan_t9c_scan_reserved(cons(head(e), cons(tail(e), tail(stk))))
        elif vecp(e):
            return xan_t9c_scan_reserved(xan_t9c_push_vec(e, al_wrap((al_len(e) - 1)), tail(stk)))
        elif (symbolp(e) and (not (e is None)) and al_truthy(xan_str_contains_p(xan_t9c_lc(e), "__xat_"))):
            return str(e)
        else:
            return xan_t9c_scan_reserved(tail(stk))

# True when a lowercased name holds at least one ASCII letter, so a punctuation operator never passes.
def xan_t9c_has_letter_p(s, i):
    if (i >= al_len(s)):
        return None
    elif ((al_at(s, i) >= 97) and (al_at(s, i) <= 122)):
        return True
    else:
        return xan_t9c_has_letter_p(s, al_wrap((i + 1)))

# Reader sugar, compiler special forms, declaration keywords, and standard macro heads: syntax the verifier
# either models itself or refuses as unknown. Capturing one would turn a guard into an impl of the author's
# choosing, so none of them may name a trait method or a constrained generic.
def xan_t9c_syntax_name_p(s):
    return (
        al_equal(s, "when") or
        (
            al_equal(s, "unless") or
            (
                al_equal(s, "assert") or
                (
                    al_equal(s, "defmacro") or
                    (
                        al_equal(s, "quasiquote") or
                        (
                            al_equal(s, "unquote") or
                            (
                                al_equal(s, "unquote-splicing") or
                                (
                                    al_equal(s, "setq") or
                                    (
                                        al_equal(s, "defvar") or
                                        (
                                            al_equal(s, "while") or
                                            (
                                                al_equal(s, "loop") or
                                                (
                                                    al_equal(s, "dotimes") or
                                                    (
                                                        al_equal(s, "catch-return") or
                                                        (
                                                            al_equal(s, "return-val") or
                                                            (
                                                                al_equal(s, "future") or
                                                                (
                                                                    al_equal(s, "recv-match") or
                                                                    (
                                                                        al_equal(s, "try") or
                                                                        (
                                                                            al_equal(s, "xa-try") or
                                                                            (
                                                                                al_equal(s, "throw") or
                                                                                (
                                                                                    al_equal(s, "newtype") or
                                                                                    (
                                                                                        al_equal(s, "uniq") or
                                                                                        (
                                                                                            al_equal(s, "if-let") or
                                                                                            (
                                                                                                al_equal(s, "when-let") or
                                                                                                (
                                                                                                    al_equal(s, "and-let*") or
                                                                                                    (
                                                                                                        al_equal(s, "cond-let") or
                                                                                                        (
                                                                                                            al_equal(s, "let-ok") or
                                                                                                            (
                                                                                                                al_equal(s, "let-result") or
                                                                                                                (
                                                                                                                    al_equal(s, "let-some") or
                                                                                                                    (
                                                                                                                        al_equal(s, "doto") or
                                                                                                                        (
                                                                                                                            al_equal(s, "do-with") or
                                                                                                                            (
                                                                                                                                al_equal(s, "as->") or
                                                                                                                                (
                                                                                                                                    al_equal(s, "some->") or
                                                                                                                                    (
                                                                                                                                        al_equal(s, "cond->") or
                                                                                                                                        (
                                                                                                                                            al_equal(s, "->") or
                                                                                                                                            (
                                                                                                                                                al_equal(s, "->>") or
                                                                                                                                                (
                                                                                                                                                    al_equal(s, "extern-c") or
                                                                                                                                                    (
                                                                                                                                                        al_equal(s, "export-c") or
                                                                                                                                                        (
                                                                                                                                                            al_equal(s, "law") or
                                                                                                                                                            (
                                                                                                                                                                al_equal(s, "bidi-law") or
                                                                                                                                                                (al_equal(s, "verify-theorem") or (al_equal(s, "with-arena") or al_equal(s, "par-let")))
                                                                                                                                                            )
                                                                                                                                                        )
                                                                                                                                                    )
                                                                                                                                                )
                                                                                                                                            )
                                                                                                                                        )
                                                                                                                                    )
                                                                                                                                )
                                                                                                                            )
                                                                                                                        )
                                                                                                                    )
                                                                                                                )
                                                                                                            )
                                                                                                        )
                                                                                                    )
                                                                                                )
                                                                                            )
                                                                                        )
                                                                                    )
                                                                                )
                                                                            )
                                                                        )
                                                                    )
                                                                )
                                                            )
                                                        )
                                                    )
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# A trait method or constrained generic may never take the name of a builtin, special form, declaration
# keyword, contract clause, or standard macro: the rewriter resolves calls by head name, so such a name
# would silently redirect ordinary calls (contracts included) to an impl and model a program the compiler
# never produces. Operator-shaped and reserved-prefix names are refused structurally, not by enumeration.
def xan_t9c_reserved_name_p(nm):
    return al_or(
        xan_reserved_op_p(nm),
        lambda: (
            lambda s:
                (
                    True
                    if al_equal(s, "type")
                    else (
                        True
                        if al_equal(s, "trait")
                        else (
                            True
                            if al_equal(s, "impl")
                            else (
                                True
                                if al_equal(s, "result")
                                else (
                                    True
                                    if al_equal(s, "->")
                                    else (
                                        True
                                        if al_equal(s, "&rest")
                                        else (
                                            True
                                            if al_equal(s, "_")
                                            else (
                                                True
                                                if al_equal(s, "t")
                                                else (
                                                    True
                                                    if al_equal(s, "nil")
                                                    else al_or(
                                                        xan_builtin_type_name_p(s),
                                                        lambda: al_or(
                                                            xan_t9c_syntax_name_p(s),
                                                            lambda: al_or(string_eq_at(s, 0, "__"), lambda: al_bool((not al_truthy(xan_t9c_has_letter_p(s, 0)))))
                                                        )
                                                    )
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
        )(xan_t9c_lc(nm))
    )

# True for an inline refinement type spelling `(T (>= result 0))`: a named base type followed by a
# refinement predicate, read exactly as the compiler's return splitter reads it so a container type
# such as `(list (list i64))` is never mistaken for one.
def xan_t9c_refined_ty_p(ty) -> bool:
    return (
        (
            (
                (xan_cc_ret_pred_head_p(head(tail(ty))) if al_truthy(xan_name_sym_p(head(ty))) else None)
                if al_num_eq(xan_proper_list_len(ty), 2)
                else None
            )
            if al_truthy(xan_proper_list_p(ty))
            else None
        )
        if pairp(ty)
        else None
    )

# Base type of a possibly inline-refined spelling: the refinement rides into the lowered function,
# while every trait/impl signature comparison looks at the base type alone.
def xan_t9c_ty_base(ty):
    if al_truthy(xan_t9c_refined_ty_p(ty)):
        return head(ty)
    else:
        return ty

# A trait method parameter or return type is either the trait's own type variable or a modelled type.
def xan_t9c_mtype_ok_p(ty, tvlc, mts):
    b = xan_t9c_ty_base(ty)
    return al_or(
        (al_equal(xan_t9c_lc(b), tvlc) if al_truthy(xan_name_sym_p(b)) else None),
        lambda: xan_t9c_modeled_type_p(b, mts)
    )

# Validate a trait method's typed parameter list: unique names, no sigils, and only modelled or self types.
def xan_t9c_parse_mparams(ps, tvlc, seen, acc, ctx, mts):
    if (ps is None):
        return cons(True, reverse(acc))
    elif (not pairp(ps)):
        return xan_err_cat("Malformed parameter list in ", ctx)
    else:
        p = head(ps)
        if (not (pairp(p) and
            al_truthy(xan_proper_list_p(p)) and
            al_num_eq(xan_proper_list_len(p), 2) and
            al_truthy(xan_name_sym_p(head(p))) and
            (not al_truthy(xan_sym_bang_p(head(p)))))):
            return xan_err_cat("Every parameter must be a typed (name type) pair in ", ctx)
        elif (xan_t9c_lc(head(p)) in seen):
            return xan_err_cat("Duplicate parameter in ", ctx)
        elif al_equal(xan_t9c_lc(head(p)), "result"):
            return xan_err_cat(
                "A trait method may not name a parameter result (result names the return value in contracts) in ",
                ctx
            )
        elif (not al_truthy(xan_t9c_mtype_ok_p(nth(1, p), tvlc, mts))):
            return xan_err_cat("Unmodelled trait method parameter type in ", ctx)
        else:
            return xan_t9c_parse_mparams(tail(ps), tvlc, map_put(seen, xan_t9c_lc(head(p)), True), cons(p, acc), ctx, mts)

# Collect the requires/ensures clauses of a trait method, refusing bodies and any capability annotation.
def xan_t9c_parse_contracts(tail_2, acc, ctx):
    if (tail_2 is None):
        return cons(True, reverse(acc))
    else:
        c = head(tail_2)
        if al_truthy(xan_cap_form_p(c)):
            return xan_err_cat("Impure trait method: capability annotations are not allowed in ", ctx)
        elif (pairp(c) and
            al_truthy(xan_proper_list_p(c)) and
            symbolp(head(c)) and
            (al_eq(head(c), sym("requires")) or al_eq(head(c), sym("ensures")))):
            return xan_t9c_parse_contracts(tail(tail_2), cons(c, acc), ctx)
        else:
            return xan_err_cat("Only requires/ensures clauses may follow the return type in ", ctx)

# Supertraits a trait declares, canonical and in declaration order.
def xan_t9c_trec_supers(trec):
    if (al_len(trec) >= 4):
        return al_at(trec, 3)
    else:
        return None

# Default body of a trait method, or nil for a bodyless declaration an impl must supply.
def xan_t9c_mrec_default(mrec):
    if (al_len(mrec) >= 5):
        return al_at(mrec, 4)
    else:
        return None

# Validate one bodyless trait method spec and return its (vec name params ret contracts nil) record.
def xan_t9c_parse_method(spec, tvlc, tname, mts):
    ctx = ("trait method in trait " + str(tname))
    if (not (pairp(spec) and al_truthy(xan_proper_list_p(spec)) and (xan_proper_list_len(spec) >= 4))):
        return xan_err_cat("Malformed ", ctx)
    elif (not (al_truthy(xan_name_sym_p(head(spec))) and
        (not al_truthy(xan_sym_bang_p(head(spec)))) and
        (not al_truthy(xan_has_slash_p(str(head(spec))))))):
        return xan_err_cat("Invalid method name in ", ctx)
    elif al_truthy(xan_t9c_reserved_name_p(head(spec))):
        return xan_err_cat("A trait method may not redefine a builtin or special name: ", str(head(spec)))
    elif (not al_truthy(xan_proper_list_p(nth(1, spec)))):
        return xan_err_cat("Malformed parameter list in ", (ctx + (": " + str(head(spec)))))
    elif (nth(1, spec) is None):
        return xan_err_cat("A trait method needs a receiver parameter in ", (ctx + (": " + str(head(spec)))))
    elif (not al_truthy(xan_arrow_sym_p(nth(2, spec)))):
        return xan_err_cat("Missing -> return type in ", (ctx + (": " + str(head(spec)))))
    elif (not al_truthy(xan_t9c_mtype_ok_p(nth(3, spec), tvlc, mts))):
        return xan_err_cat("Unmodelled trait method return type in ", (ctx + (": " + str(head(spec)))))
    else:
        mctx = (ctx + (": " + str(head(spec))))
        return xan_let_ok(
            (pv(xan_t9c_parse_mparams(nth(1, spec), tvlc, {}, None, mctx, mts)))(cs(xan_t9c_parse_contracts(tail(tail(tail(tail(spec)))), None, mctx))),
            (
                xan_err_cat("A trait method must take the trait type as its first parameter in ", mctx)
                if (not al_equal(xan_t9c_lc(nth(1, head(pv))), tvlc))
                else cons(True, [head(spec), pv, nth(3, spec), cs, None])
            )
        )

# Validate one Wave-T11 default trait method `(def m ((x a) ...) -> R contract... body...)`. Its signature is
# checked exactly as a bodyless spec; the body is kept so every impl that omits the method inherits it and
# proves the trait's contracts at its own concrete type.
def xan_t9c_parse_default_method(d, tvlc, tname, mts):
    ctx = ("default method in trait " + str(tname))
    if (not (al_truthy(xan_proper_list_p(d)) and (xan_proper_list_len(d) >= 5))):
        return xan_err_cat("Malformed ", ctx)
    else:
        return xan_let_ok(
            (mr(xan_t9c_parse_method_sig(tail(d), tvlc, tname, mts, ctx)))(sp(xan_t9c_split_impl_tail(tail(tail(tail(tail(tail(d))))), None, (ctx + (": " + str(head(tail(d)))))))),
            cons(True, [al_at(mr, 0), al_at(mr, 1), al_at(mr, 2), head(sp), tail(sp)])
        )

# Shared signature check of a trait method, over the `(name params -> ret ...)` tail both the bodyless and
# the default spellings share. It returns the record without contracts or body, which each caller fills in.
def xan_t9c_parse_method_sig(spec, tvlc, tname, mts, ctx):
    if (not (pairp(spec) and al_truthy(xan_proper_list_p(spec)) and (xan_proper_list_len(spec) >= 4))):
        return xan_err_cat("Malformed ", ctx)
    elif (not (symbolp(head(spec)) and
        (not (head(spec) is None)) and
        (not al_eq(head(spec), True)) and
        (not al_truthy(xan_sym_bang_p(head(spec)))) and
        (not al_truthy(xan_has_slash_p(str(head(spec))))))):
        return xan_err_cat("Invalid method name in ", ctx)
    elif al_truthy(xan_t9c_reserved_name_p(head(spec))):
        return xan_err_cat("A trait method may not redefine a builtin or special name: ", str(head(spec)))
    elif (not al_truthy(xan_proper_list_p(nth(1, spec)))):
        return xan_err_cat("Malformed parameter list in ", (ctx + (": " + str(head(spec)))))
    elif (nth(1, spec) is None):
        return xan_err_cat("A trait method needs a receiver parameter in ", (ctx + (": " + str(head(spec)))))
    elif (not al_truthy(xan_arrow_sym_p(nth(2, spec)))):
        return xan_err_cat("Missing -> return type in ", (ctx + (": " + str(head(spec)))))
    elif (not al_truthy(xan_t9c_mtype_ok_p(nth(3, spec), tvlc, mts))):
        return xan_err_cat("Unmodelled trait method return type in ", (ctx + (": " + str(head(spec)))))
    else:
        mctx = (ctx + (": " + str(head(spec))))
        return xan_let_ok(
            (pv(xan_t9c_parse_mparams(nth(1, spec), tvlc, {}, None, mctx, mts)))(),
            (
                xan_err_cat("A trait method must take the trait type as its first parameter in ", mctx)
                if (not al_equal(xan_t9c_lc(nth(1, head(pv))), tvlc))
                else cons(True, [head(spec), pv, nth(3, spec)])
            )
        )

# Dispatch one trait member to the bodyless or the default-method parser.
def xan_t9c_parse_trait_item(spec, tvlc, tname, mts):
    if (pairp(spec) and
        al_truthy(xan_proper_list_p(spec)) and
        symbolp(head(spec)) and
        al_truthy(xan_def_head_p(head(spec)))):
        return xan_t9c_parse_default_method(spec, tvlc, tname, mts)
    else:
        return xan_t9c_parse_method(spec, tvlc, tname, mts)

# Validate every method spec of a trait, refusing duplicate method names inside the declaration.
def xan_t9c_parse_methods(ms, tvlc, tname, seen, acc, mts):
    if (ms is None):
        return cons(True, reverse(acc))
    else:
        return xan_let_ok(
            (m(xan_t9c_parse_trait_item(head(ms), tvlc, tname, mts)))(),
            (
                xan_err_cat("Duplicate trait method ", (str(al_at(m, 0)) + (" in trait " + str(tname))))
                if (xan_t9c_lc(al_at(m, 0)) in seen)
                else xan_t9c_parse_methods(tail(ms), tvlc, tname, map_put(seen, xan_t9c_lc(al_at(m, 0)), True), cons(m, acc), mts)
            )
        )

# Register a trait's methods as globally unique call names so every trait call has exactly one owning trait.
def xan_t9c_reg_methods(ms, trlc, mmap):
    if (ms is None):
        return cons(True, mmap)
    else:
        mlc = xan_t9c_lc(al_at(head(ms), 0))
        if (mlc in mmap):
            return xan_err_cat("Trait method name is not unique across traits: ", mlc)
        else:
            return xan_t9c_reg_methods(tail(ms), trlc, map_put(mmap, mlc, trlc))

# Validate one `:super` entry `(Eq a)`: the supertrait must already be declared and must be applied to the
# declaring trait's own type variable, which keeps a supertrait graph acyclic by construction (a trait can
# only name traits declared before it).
def xan_t9c_parse_super(e, traits, tvlc, tname):
    if (not (pairp(e) and
        al_truthy(xan_proper_list_p(e)) and
        al_num_eq(xan_proper_list_len(e), 2) and
        symbolp(head(e)) and
        symbolp(nth(1, e)))):
        return xan_err_cat("Malformed :super entry in trait ", str(tname))
    elif (not (xan_t9c_lc(head(e)) in traits)):
        return xan_err_cat("Undeclared supertrait in trait ", (str(tname) + (": " + str(head(e)))))
    elif al_equal(xan_t9c_lc(head(e)), xan_t9c_lc(tname)):
        return xan_err_cat("A trait may not be its own supertrait: ", str(tname))
    elif (not al_equal(xan_t9c_lc(nth(1, e)), tvlc)):
        return xan_err_cat("A supertrait must be applied to the trait's own type parameter in ", str(tname))
    else:
        return cons(True, xan_t9c_lc(head(e)))

# Collect every `:super` entry of one trait, refusing duplicates.
def xan_t9c_parse_supers_loop(es, traits, tvlc, tname, seen, acc):
    if (es is None):
        return cons(True, reverse(acc))
    else:
        return xan_let_ok(
            (sl(xan_t9c_parse_super(head(es), traits, tvlc, tname)))(),
            (
                xan_err_cat("Duplicate supertrait in trait ", (str(tname) + (": " + sl)))
                if (sl in seen)
                else xan_t9c_parse_supers_loop(tail(es), traits, tvlc, tname, map_put(seen, sl, True), cons(sl, acc))
            )
        )

# Read a `:super` option in either the single `(Eq a)` or the grouped `((Eq a) (Show a))` spelling.
def xan_t9c_parse_supers(sv, traits, tvlc, tname):
    if (not (pairp(sv) and al_truthy(xan_proper_list_p(sv)))):
        return xan_err_cat("Malformed :super option in trait ", str(tname))
    elif symbolp(head(sv)):
        return xan_t9c_parse_supers_loop([sv], traits, tvlc, tname, {}, None)
    else:
        return xan_t9c_parse_supers_loop(sv, traits, tvlc, tname, {}, None)

# Add one trait and all of its supertraits to a bound set, bounded by `fuel` so no table can loop the walk.
def xan_t9c_super_add(trlc, traits, acc, fuel):
    if (fuel <= 0):
        return acc
    elif al_truthy(xan_type_member_p(trlc, acc)):
        return acc
    elif (not (trlc in traits)):
        return cons(trlc, acc)
    else:
        return xan_t9c_super_list(xan_t9c_trec_supers(traits.get(trlc)), traits, cons(trlc, acc), al_wrap((fuel - 1)))

# Walk a list of supertraits during the closure.
def xan_t9c_super_list(trlcs, traits, acc, fuel):
    if (trlcs is None):
        return acc
    else:
        return xan_t9c_super_list(tail(trlcs), traits, xan_t9c_super_add(head(trlcs), traits, acc, fuel), fuel)

# Transitive supertrait closure of a bound list: a bound on `Ord` grants every trait `Ord` declares as a
# supertrait, so a supertrait method call inside a constrained generic is justified by the bound written.
def xan_t9c_super_closure(trlcs, traits):
    return reverse(xan_t9c_super_list(trlcs, traits, None, 64))

# Every concrete type carrying an impl of `trlc` must also carry one of each supertrait, so a trait call the
# supertrait bound justifies always has a lowered target.
def xan_t9c_check_super_types(tys, sups, trlc, implset):
    if (tys is None):
        return cons(True, None)
    elif (not al_truthy(xan_t9c_has_all_impls(sups, xan_t9c_ty_key(head(tys)), implset))):
        return xan_err_cat("Missing supertrait impl for ", (trlc + (" at type " + xan_t9c_ty_key(head(tys)))))
    else:
        return xan_t9c_check_super_types(tail(tys), sups, trlc, implset)

# Check the supertrait obligation of every declared trait against the program's impl set.
def xan_t9c_check_super_impls(trkeys, traits, impltypes, implset):
    if (trkeys is None):
        return cons(True, None)
    else:
        sups = xan_t9c_trec_supers(traits.get(head(trkeys)))
        if (sups is None):
            return xan_t9c_check_super_impls(tail(trkeys), traits, impltypes, implset)
        else:
            return xan_let_ok(
                (_c(xan_t9c_check_super_types(al_map_get_or(impltypes, head(trkeys), None), sups, head(trkeys), implset)))(),
                xan_t9c_check_super_impls(tail(trkeys), traits, impltypes, implset)
            )

# Validate a (trait (Name a) [:super ...] method ...) declaration and register its globally unique method names.
def xan_t9c_add_trait(f, traits, mmap, mts):
    hdr = (head(tail(f)) if pairp(tail(f)) else None)
    rest = (tail(tail(f)) if pairp(tail(f)) else None)
    sup_p = (
        pairp(rest) and
        (symbolp(head(rest)) and (al_equal(xan_t9c_lc(head(rest)), ":super") and pairp(tail(rest))))
    )
    sup_v = (head(tail(rest)) if al_truthy(sup_p) else None)
    ms = (tail(tail(rest)) if al_truthy(sup_p) else rest)
    if (not (pairp(hdr) and
        al_truthy(xan_proper_list_p(hdr)) and
        al_num_eq(xan_proper_list_len(hdr), 2) and
        symbolp(head(hdr)) and
        symbolp(nth(1, hdr)))):
        return cons(None, "Invalid trait header: expected (trait (Name a) method ...)")
    elif ((head(hdr) is None) or
        al_eq(head(hdr), True) or
        al_truthy(xan_sym_bang_p(head(hdr))) or
        al_truthy(xan_has_slash_p(str(head(hdr)))) or
        al_truthy(xan_decl_reserved_type_name_p(xan_t9c_lc(head(hdr))))):
        return xan_err_cat("Invalid trait name: ", str(head(hdr)))
    elif ((nth(1, hdr) is None) or
        al_eq(nth(1, hdr), True) or
        al_truthy(xan_sym_bang_p(nth(1, hdr))) or
        al_truthy(xan_has_slash_p(str(nth(1, hdr)))) or
        al_truthy(xan_builtin_type_name_p(xan_t9c_lc(nth(1, hdr))))):
        return xan_err_cat("Invalid trait type parameter in trait ", str(head(hdr)))
    elif (xan_t9c_lc(head(hdr)) in traits):
        return xan_err_cat("Duplicate trait declaration: ", str(head(hdr)))
    elif (ms is None):
        return xan_err_cat("Trait declares no methods: ", str(head(hdr)))
    else:
        return xan_let_ok(
            (sups(
                (
                    xan_t9c_parse_supers(sup_v, traits, xan_t9c_lc(nth(1, hdr)), head(hdr))
                    if al_truthy(sup_p)
                    else cons(True, None)
                )
            ))(
                mr(xan_t9c_parse_methods(ms, xan_t9c_lc(nth(1, hdr)), head(hdr), {}, None, mts)),
                nm(xan_t9c_reg_methods(mr, xan_t9c_lc(head(hdr)), mmap))
            ),
            cons(True, cons(map_put(traits, xan_t9c_lc(head(hdr)), [head(hdr), nth(1, hdr), mr, sups]), nm))
        )

# Look up one method record of a trait by its canonical name.
def xan_t9c_find_method(ms, mlc):
    if (ms is None):
        return None
    elif al_equal(xan_t9c_lc(al_at(head(ms), 0)), mlc):
        return head(ms)
    else:
        return xan_t9c_find_method(tail(ms), mlc)

# Compare an impl member's typed parameters against the trait's, requiring identical names and substituted types.
def xan_t9c_params_match_p(ips, tps, tvlc, tylc):
    if ((ips is None) and (tps is None)):
        return True
    elif ((ips is None) or (tps is None)):
        return None
    elif (not (pairp(head(ips)) and
        al_truthy(xan_proper_list_p(head(ips))) and
        (al_num_eq(xan_proper_list_len(head(ips)), 2) or
            (al_num_eq(xan_proper_list_len(head(ips)), 3) and
                al_truthy(xan_cc_ret_pred_head_p(nth(2, head(ips)))))) and
        symbolp(head(head(ips))) and
        al_truthy(xan_t9c_type_expr_p(nth(1, head(ips)))))):
        return None
    elif (not al_equal(xan_t9c_lc(head(head(ips))), xan_t9c_lc(head(head(tps))))):
        return None
    elif (not al_equal(xan_t9c_ty_key(nth(1, head(ips))), (
        tylc
        if al_equal(xan_t9c_ty_key(nth(1, head(tps))), tvlc)
        else xan_t9c_ty_key(nth(1, head(tps)))
    ))):
        return None
    else:
        return xan_t9c_params_match_p(tail(ips), tail(tps), tvlc, tylc)

# Split an impl member's tail into its contract clauses and its body, refusing capability annotations.
def xan_t9c_split_impl_tail(tail_2, acc, ctx):
    if (tail_2 is None):
        return xan_err_cat("Empty impl method body in ", ctx)
    elif al_truthy(xan_cap_form_p(head(tail_2))):
        return xan_err_cat("Impure trait method: capability annotations are not allowed in ", ctx)
    elif (pairp(head(tail_2)) and
        al_truthy(xan_proper_list_p(head(tail_2))) and
        symbolp(head(head(tail_2))) and
        (al_eq(head(head(tail_2)), sym("requires")) or
            al_eq(head(head(tail_2)), sym("ensures")) or
            al_eq(head(head(tail_2)), sym("decreases")))):
        return xan_t9c_split_impl_tail(tail(tail_2), cons(head(tail_2), acc), ctx)
    else:
        return cons(True, cons(reverse(acc), tail_2))

# Tests whether a parameter list binds the name `result`, which a contract reads as the return value.
def xan_t9c_binds_result_p(ps):
    if (not pairp(ps)):
        return None
    elif (pairp(head(ps)) and
        symbolp(head(head(ps))) and
        (not (head(head(ps)) is None)) and
        al_equal(xan_t9c_lc(head(head(ps))), "result")):
        return True
    elif (symbolp(head(ps)) and (not (head(ps) is None)) and al_equal(xan_t9c_lc(head(ps)), "result")):
        return True
    else:
        return xan_t9c_binds_result_p(tail(ps))

# Validate one impl member against its trait method spec and return its lowered record.
def xan_t9c_parse_impl_def(d, trec, trlc, tylc, tname):
    ctx = ("impl (" + (str(tname) + (" " + (tylc + ")"))))
    if (not (pairp(d) and
        al_truthy(xan_proper_list_p(d)) and
        (xan_proper_list_len(d) >= 6) and
        symbolp(head(d)) and
        al_eq(head(d), sym("def")))):
        return xan_err_cat("Every member must be a plain typed (def ...) method in ", ctx)
    elif (not al_truthy(xan_name_sym_p(head(tail(d))))):
        return xan_err_cat("An impl method may not carry type parameters in ", ctx)
    elif (xan_t9c_find_method(al_at(trec, 2), xan_t9c_lc(head(tail(d)))) is None):
        return xan_err_cat("Unknown trait method in ", (ctx + (": " + str(head(tail(d))))))
    else:
        mrec = xan_t9c_find_method(al_at(trec, 2), xan_t9c_lc(head(tail(d))))
        mctx = (ctx + (": " + str(head(tail(d)))))
        ps = nth(2, d)
        tvlc = xan_t9c_lc(al_at(trec, 1))
        if (not al_truthy(xan_proper_list_p(ps))):
            return xan_err_cat("Malformed parameter list in ", mctx)
        elif al_truthy(xan_t9c_binds_result_p(ps)):
            return xan_err_cat(
                "An impl method may not name a parameter result (result names the return value in contracts) in ",
                mctx
            )
        elif (not al_truthy(xan_t9c_params_match_p(ps, al_at(mrec, 1), tvlc, tylc))):
            return xan_err_cat("Impl method signature does not match its trait method in ", mctx)
        elif (not al_truthy(xan_arrow_sym_p(nth(3, d)))):
            return xan_err_cat("Missing -> return type in ", mctx)
        elif (not al_equal(xan_t9c_ty_key(xan_t9c_ty_base(nth(4, d))), (
            lambda b:
                (tylc if al_equal(xan_t9c_ty_key(b), tvlc) else xan_t9c_ty_key(b))
        )(xan_t9c_ty_base(al_at(mrec, 2))))):
            return xan_err_cat("Impl method return type does not match its trait method in ", mctx)
        else:
            return xan_let_ok(
                (sp(xan_t9c_split_impl_tail(tail(tail(tail(tail(tail(d))))), None, mctx)))(),
                cons(
                    True,
                    [
                        head(tail(d)),
                        ps,
                        nth(4, d),
                        xan_append_fast(al_at(mrec, 3), head(sp)),
                        tail(sp),
                        xan_t9c_impl_name(trlc, tylc, xan_t9c_lc(head(tail(d))))
                    ]
                )
            )

# Validate every member of an impl block and index the lowered records by trait, type, and method.
def xan_t9c_parse_impl_defs(ds, trec, trlc, tylc, tname, seen, implmeth):
    if (ds is None):
        return cons(True, cons(seen, implmeth))
    else:
        return xan_let_ok(
            (r(xan_t9c_parse_impl_def(head(ds), trec, trlc, tylc, tname)))(),
            (
                lambda mlc:
                    (
                        xan_err_cat("Duplicate impl method ", (mlc + (" for " + tylc)))
                        if (mlc in seen)
                        else xan_t9c_parse_impl_defs(tail(ds), trec, trlc, tylc, tname, map_put(seen, mlc, True), map_put(implmeth, xan_t9c_meth_key(trlc, tylc, mlc), r))
                    )
            )(xan_t9c_lc(al_at(r, 0)))
        )

# Verify that an impl block implements every method its trait declares, failing closed on a missing one.
# A method the trait gives a Wave-T11 default body may be omitted: the default is instantiated instead.
def xan_t9c_check_complete(ms, seen, trlc, tylc):
    if (ms is None):
        return cons(True, None)
    elif ((xan_t9c_lc(al_at(head(ms), 0)) in seen) or (not (xan_t9c_mrec_default(head(ms)) is None))):
        return xan_t9c_check_complete(tail(ms), seen, trlc, tylc)
    else:
        return xan_err_cat(
            "Missing impl method ",
            (xan_t9c_lc(al_at(head(ms), 0)) + (" for " + (trlc + (" " + tylc))))
        )

# Instantiate every default method an impl block omitted at that impl's concrete type, so the lowered
# function the trait call resolves to exists and carries the trait's own contracts at that type.
def xan_t9c_fill_defaults(ms, seen, trlc, tylc, tyexpr, tvlc, implmeth, mts):
    if (ms is None):
        return cons(True, implmeth)
    else:
        m = head(ms)
        mlc = xan_t9c_lc(al_at(m, 0))
        body = xan_t9c_mrec_default(m)
        if ((mlc in seen) or (body is None)):
            return xan_t9c_fill_defaults(tail(ms), seen, trlc, tylc, tyexpr, tvlc, implmeth, mts)
        else:
            tymap = map_put({}, tvlc, tyexpr)
            rec = [
                al_at(m, 0),
                xan_t9c_subst_params(al_at(m, 1), tymap, None, mts),
                xan_t9c_subst_ty(al_at(m, 2), tymap),
                xan_t9c_subst_body_list(al_at(m, 3), tymap, None, mts),
                xan_t9c_subst_body_list(body, tymap, None, mts),
                xan_t9c_impl_name(trlc, tylc, mlc)
            ]
            return xan_t9c_fill_defaults(tail(ms), seen, trlc, tylc, tyexpr, tvlc, map_put(implmeth, xan_t9c_meth_key(trlc, tylc, mlc), rec), mts)

# Append one concrete type to a trait's impl list, keeping monomorphization deterministic.
def xan_t9c_add_impl_type(impltypes, trlc, ty):
    return map_put(impltypes, trlc, xan_append_fast(al_map_get_or(impltypes, trlc, None), [ty]))

# Validate an (impl (Trait Type) def ...) block and lower each member into a verifiable __xat_impl_ function.
def xan_t9c_add_impl(f, traits, implset, implmeth, impltypes, mts):
    hdr = (head(tail(f)) if pairp(tail(f)) else None)
    ds = (tail(tail(f)) if pairp(tail(f)) else None)
    if (not (pairp(hdr) and
        al_truthy(xan_proper_list_p(hdr)) and
        al_num_eq(xan_proper_list_len(hdr), 2) and
        symbolp(head(hdr)))):
        return cons(None, "Invalid impl header: expected (impl (Trait Type) def ...)")
    elif (not (xan_t9c_lc(head(hdr)) in traits)):
        return xan_err_cat("Impl for undeclared trait: ", str(head(hdr)))
    elif (not al_truthy(xan_t9c_env_type_p(nth(1, hdr), mts))):
        return xan_err_cat("Unmodelled trait type in impl of ", str(head(hdr)))
    elif (xan_t9c_impl_key(xan_t9c_lc(head(hdr)), xan_t9c_ty_key(nth(1, hdr))) in implset):
        return xan_err_cat(
            "Duplicate impl: ",
            xan_t9c_impl_key(xan_t9c_lc(head(hdr)), xan_t9c_ty_key(nth(1, hdr)))
        )
    elif (ds is None):
        return xan_err_cat("Impl block declares no methods: ", str(head(hdr)))
    else:
        trlc = xan_t9c_lc(head(hdr))
        tylc = xan_t9c_ty_key(nth(1, hdr))
        trec = traits.get(trlc)
        return xan_let_ok(
            (pr(xan_t9c_parse_impl_defs(ds, trec, trlc, tylc, head(hdr), {}, implmeth)))(
                _c(xan_t9c_check_complete(al_at(trec, 2), head(pr), trlc, tylc)),
                fm(xan_t9c_fill_defaults(al_at(trec, 2), head(pr), trlc, tylc, nth(1, hdr), xan_t9c_lc(al_at(trec, 1)), tail(pr), mts))
            ),
            cons(
                True,
                [
                    map_put(implset, xan_t9c_impl_key(trlc, tylc), True),
                    fm,
                    xan_t9c_add_impl_type(impltypes, trlc, (string_to_symbol(tylc) if symbolp(nth(1, hdr)) else nth(1, hdr)))
                ]
            )
        )

# Nesting depth of a type expression, the measure Wave-T11 caps when it monomorphizes a parameterized impl
# on demand, so `(Ord (list a))` can never build an unbounded tower of list types.
def xan_t9c_ty_depth(ty):
    if (not (pairp(ty) and al_truthy(xan_proper_list_p(ty)))):
        return 0
    else:
        return al_wrap((1 + xan_t9c_ty_depth_list(tail(ty), 0)))

# Deepest component of a container type expression.
def xan_t9c_ty_depth_list(xs, acc):
    if (xs is None):
        return acc
    else:
        d = xan_t9c_ty_depth(head(xs))
        return xan_t9c_ty_depth_list(tail(xs), (d if (d > acc) else acc))

# Deepest type a parameterized impl may be monomorphized at.
def xan_t9c_pimpl_depth_cap():
    return 16

# Most monomorphic instances of parameterized impls one program may demand.
def xan_t9c_pimpl_cap():
    return 64

# True for the Wave-T11 parameterized impl spelling `(impl ((a Ord)) (Ord (list a)) def ...)`, whose first
# element is a constraint list rather than the `(Trait Type)` header of a plain impl.
def xan_t9c_pimpl_form_p(f):
    return (
        (
            (pairp(head(head(tail(f)))) if al_truthy(xan_proper_list_p(head(tail(f)))) else None)
            if pairp(head(tail(f)))
            else None
        )
        if pairp(tail(f))
        else None
    )

# True when every type parameter a parameterized impl binds really occurs in the type it implements, so no
# instance is ever selected with an unsolved parameter.
def xan_t9c_tvs_all_used_p(tvs, tmpl):
    if (tvs is None):
        return True
    elif (not al_truthy(xan_type_member_p(xan_t9c_lc(head(tvs)), xan_t9c_ty_tvs(tmpl, tvs, None)))):
        return None
    else:
        return xan_t9c_tvs_all_used_p(tail(tvs), tmpl)

# Validate one parameterized impl and return its (vec trlc tyvars bounds template defs trait-sym) record.
def xan_t9c_parse_pimpl(f, traits):
    cps = head(tail(f))
    hdr = (nth(2, f) if pairp(tail(tail(f))) else None)
    ds = (tail(tail(tail(f))) if pairp(tail(tail(f))) else None)
    if (not (pairp(hdr) and
        al_truthy(xan_proper_list_p(hdr)) and
        al_num_eq(xan_proper_list_len(hdr), 2) and
        symbolp(head(hdr)) and
        (not (head(hdr) is None)))):
        return cons(
            None,
            "Invalid parameterized impl header: expected (impl ((a Trait)) (Trait (list a)) def ...)"
        )
    elif (not (xan_t9c_lc(head(hdr)) in traits)):
        return xan_err_cat("Impl for undeclared trait: ", str(head(hdr)))
    elif (ds is None):
        return xan_err_cat("Impl block declares no methods: ", str(head(hdr)))
    else:
        return xan_let_ok(
            (hv(xan_t9c_parse_ghdr(cps, traits, head(hdr), {}, None, None, None)))(),
            (
                lambda tvs, tmpl:
                    (cons(None, "A parameterized impl may not bind an effect parameter") if (not (al_at(hv, 2) is None)) else (cons(None, "A parameterized impl must bind at least one constrained type parameter") if (tvs is None) else (xan_err_cat("A parameterized impl needs a container type in impl of ", str(head(hdr))) if (not (pairp(tmpl) and al_truthy(xan_t9c_type_expr_p(tmpl)))) else (xan_err_cat("Every type parameter must occur in the implemented type in impl of ", str(head(hdr))) if (not al_truthy(xan_t9c_tvs_all_used_p(tvs, tmpl))) else xan_let_ok(
                        (pr(xan_t9c_parse_impl_defs(ds, traits.get(xan_t9c_lc(head(hdr))), xan_t9c_lc(head(hdr)), xan_t9c_ty_key(tmpl), head(hdr), {}, {})))(_c(xan_t9c_check_complete(al_at(traits.get(xan_t9c_lc(head(hdr))), 2), head(pr), xan_t9c_lc(head(hdr)), xan_t9c_ty_key(tmpl)))),
                        cons(True, [xan_t9c_lc(head(hdr)), tvs, al_at(hv, 1), tmpl, ds, head(hdr)])
                    )))))
            )(al_at(hv, 0), nth(1, hdr))
        )

# Overlap key of a parameterized impl: its trait plus the head and arity of the type it implements. Two
# impls sharing one would both match a single concrete type, so the later one is refused.
def xan_t9c_pimpl_key(pi):
    return (al_at(pi, 0) + "|" + xan_t9c_ty_head(al_at(pi, 3)) + "/" + str(xan_proper_list_len(al_at(pi, 3))))

# Reject a second parameterized impl whose type could match the same concrete types as an earlier one.
def xan_t9c_check_pimpl_overlap(pis, seen):
    if (pis is None):
        return cons(True, None)
    elif (xan_t9c_pimpl_key(head(pis)) in seen):
        return xan_err_cat("Overlapping parameterized impls for ", xan_t9c_pimpl_key(head(pis)))
    else:
        return xan_t9c_check_pimpl_overlap(tail(pis), map_put(seen, xan_t9c_pimpl_key(head(pis)), True))

# True when every type parameter of a parameterized impl was solved by matching its type.
def xan_t9c_bm_complete_p(tvs, bm):
    if (tvs is None):
        return True
    elif (not (xan_t9c_lc(head(tvs)) in bm)):
        return None
    else:
        return xan_t9c_bm_complete_p(tail(tvs), bm)

# True when every solved type argument of a parameterized impl implements the bounds declared on it, so an
# instance is built only where each element type already carries the impls its methods will call.
def xan_t9c_bounds_ok_p(tvs, trs, bm, implset):
    if ((tvs is None) or (trs is None)):
        return True
    elif (not al_truthy(xan_t9c_has_all_impls(head(trs), xan_t9c_ty_key(bm.get(xan_t9c_lc(head(tvs)))), implset))):
        return None
    else:
        return xan_t9c_bounds_ok_p(tail(tvs), tail(trs), bm, implset)

# Substitute solved type arguments through one impl member, covering its parameter types, its return type
# and every type position its contracts and body hold.
def xan_t9c_subst_def(d, tymap, tvs, mts):
    if (not (pairp(d) and
        al_truthy(xan_proper_list_p(d)) and
        (xan_proper_list_len(d) >= 4) and
        al_truthy(xan_proper_list_p(nth(2, d))))):
        return d
    else:
        return cons(
            head(d),
            cons(
                head(tail(d)),
                cons(
                    xan_t9c_subst_params(nth(2, d), tymap, None, mts),
                    xan_t9c_subst_tail(tail(tail(tail(d))), tymap, tvs, mts)
                )
            )
        )

# Substitute through every member of a parameterized impl block.
def xan_t9c_subst_defs(ds, tymap, tvs, mts, acc):
    if (ds is None):
        return reverse(acc)
    else:
        return xan_t9c_subst_defs(tail(ds), tymap, tvs, mts, cons(xan_t9c_subst_def(head(ds), tymap, tvs, mts), acc))

# Monomorphize one parameterized impl at one demanded concrete type, or leave the tables untouched when the
# type does not match its template or its element types do not carry the bounds it declares.
def xan_t9c_pimpl_try(pi, ty, traits, implset, implmeth, impltypes, genkeys, mts):
    if ((xan_t9c_impl_key(al_at(pi, 0), xan_t9c_ty_key(ty)) in genkeys) or
        (xan_t9c_ty_depth(ty) > xan_t9c_pimpl_depth_cap())):
        return cons(True, None)
    else:
        u = xan_t9c_unify_ty(al_at(pi, 3), ty, al_at(pi, 1), {})
        if ((head(u) is None) or
            (not al_truthy(xan_t9c_bm_complete_p(al_at(pi, 1), tail(u)))) or
            (not al_equal(xan_t9c_ty_key(xan_t9c_subst_ty(al_at(pi, 3), tail(u))), xan_t9c_ty_key(ty))) or
            (not al_truthy(xan_t9c_bounds_ok_p(al_at(pi, 1), al_at(pi, 2), tail(u), implset)))):
            return cons(True, None)
        elif (xan_t9c_impl_key(al_at(pi, 0), xan_t9c_ty_key(ty)) in implset):
            return xan_err_cat(
                "Overlapping parameterized and concrete impls for ",
                xan_t9c_impl_key(al_at(pi, 0), xan_t9c_ty_key(ty))
            )
        else:
            return xan_t9c_add_impl(cons(
                sym("impl"),
                cons([al_at(pi, 5), ty], xan_t9c_subst_defs(al_at(pi, 4), tail(u), al_at(pi, 1), mts, None))
            ), traits, implset, implmeth, impltypes, mts)

# Try every demanded type against one parameterized impl, accumulating the instances it produces.
def xan_t9c_pimpl_tys(pi, tys, traits, st, mts):
    if (tys is None):
        return cons(True, st)
    else:
        return xan_let_ok(
            (r(xan_t9c_pimpl_try(pi, head(tys), traits, al_at(st, 0), al_at(st, 1), al_at(st, 2), al_at(st, 6), mts)))(),
            (xan_t9c_pimpl_tys(pi, tail(tys), traits, st, mts) if (r is None) else (cons(None, "Too many monomorphic instances of parameterized impls (limit 64)") if (al_at(st, 3) >= xan_t9c_pimpl_cap()) else xan_t9c_pimpl_tys(pi, tail(tys), traits, [
                al_at(r, 0),
                al_at(r, 1),
                al_at(r, 2),
                al_wrap((al_at(st, 3) + 1)),
                True,
                cons(cons(al_at(pi, 0), xan_t9c_ty_key(head(tys))), al_at(st, 5)),
                map_put(al_at(st, 6), xan_t9c_impl_key(al_at(pi, 0), xan_t9c_ty_key(head(tys))), True)
            ], mts)))
        )

# One monomorphization round over every parameterized impl.
def xan_t9c_pimpl_round(pis, tys, traits, st, mts):
    if (pis is None):
        return cons(True, st)
    else:
        return xan_let_ok(
            (r(xan_t9c_pimpl_tys(head(pis), tys, traits, st, mts)))(),
            xan_t9c_pimpl_round(tail(pis), tys, traits, r, mts)
        )

# Monomorphize parameterized impls to a fixed point: each round may make a deeper type instantiable (an
# `(Ord (list a))` impl gives `(list i64)` an impl, which the next round turns into `(list (list i64))`),
# and the rounds stop at the depth cap or as soon as one adds nothing.
def xan_t9c_pimpl_fix(pis, tys, traits, st, mts, fuel):
    if ((pis is None) or (fuel <= 0)):
        return cons(True, st)
    else:
        return xan_let_ok(
            (r(xan_t9c_pimpl_round(pis, tys, traits, [al_at(st, 0), al_at(st, 1), al_at(st, 2), al_at(st, 3), None, al_at(st, 5), al_at(st, 6)], mts)))(),
            (
                cons(True, r)
                if (al_at(r, 4) is None)
                else xan_t9c_pimpl_fix(pis, tys, traits, r, mts, al_wrap((fuel - 1)))
            )
        )

# Record one candidate receiver type and, so a nested instance can be built from the inside out, every
# container type nested inside it.
def xan_t9c_demand_add(ty, acc):
    if ((not pairp(ty)) or
        (not al_truthy(xan_t9c_type_expr_p(ty))) or
        al_truthy(xan_t9c_ty_mem_p(ty, acc))):
        return acc
    else:
        return xan_t9c_demand_add_list(tail(ty), cons(ty, acc))

# Walk the components of a collected type, recording the container types nested in it.
def xan_t9c_demand_add_list(xs, acc):
    if (xs is None):
        return acc
    else:
        return xan_t9c_demand_add_list(tail(xs), xan_t9c_demand_add(head(xs), acc))

# Collect every container type expression a program mentions, the only receiver types a trait call can
# resolve to. Over-collection is harmless: a candidate that matches no template, or whose element types
# carry no impl, simply builds nothing.
def xan_t9c_collect_demand(stk, acc):
    if (stk is None):
        return acc
    else:
        e = head(stk)
        if vecp(e):
            return xan_t9c_collect_demand(xan_t9c_push_vec(e, al_wrap((al_len(e) - 1)), tail(stk)), acc)
        elif (not pairp(e)):
            return xan_t9c_collect_demand(tail(stk), acc)
        elif (not al_truthy(xan_proper_list_p(e))):
            return xan_t9c_collect_demand(cons(head(e), cons(tail(e), tail(stk))), acc)
        else:
            return xan_t9c_collect_demand(xan_rev_append(e, tail(stk)), (xan_t9c_demand_add(e, acc) if al_truthy(xan_t9c_container_ty_p(e)) else acc))

# True for a readable container type expression, the shape a parameterized impl's template can match.
def xan_t9c_container_ty_p(e):
    return (
        (
            lambda h:
                (al_equal(h, "list") or (al_equal(h, "vec") or (al_equal(h, "pvec") or al_equal(h, "pair"))))
        )(xan_t9c_ty_head(e))
        if al_truthy(xan_t9c_type_expr_p(e))
        else None
    )

# Detect a &rest parameter, which monomorphization does not model.
def xan_t9c_rest_param_p(ps):
    if (ps is None):
        return None
    elif (symbolp(head(ps)) and al_equal(xan_t9c_lc(head(ps)), "&rest")):
        return True
    else:
        return xan_t9c_rest_param_p(tail(ps))

# Validate one type parameter's list of trait bounds `(Trait1 Trait2 ...)`, rejecting undeclared or duplicate bounds.
def xan_t9c_parse_trait_bounds(ts, traits, seen, ctx, acc):
    if (ts is None):
        return cons(True, reverse(acc))
    else:
        tr = head(ts)
        if (not al_truthy(xan_name_sym_p(tr))):
            return xan_err_cat("Malformed trait constraint in ", ctx)
        elif (not (xan_t9c_lc(tr) in traits)):
            return xan_err_cat("Undeclared trait constraint in ", (ctx + (": " + str(tr))))
        elif (xan_t9c_lc(tr) in seen):
            return xan_err_cat("Duplicate trait constraint in ", (ctx + (": " + str(tr))))
        else:
            tlc = xan_t9c_lc(tr)
            return xan_t9c_parse_trait_bounds(tail(ts), traits, map_put(seen, tlc, True), ctx, cons(tlc, acc))

# Trait bounds of one constrained type parameter, closed under supertraits: writing `(a Ord)` where `Ord`
# declares `:super (Eq a)` bounds `a` by both, so a supertrait method call on `a` is justified and every
# monomorphic instance is built only at types implementing the whole chain.
def xan_t9c_parse_bounds_closed(ts, traits, ctx):
    return xan_let_ok(
        (bs(xan_t9c_parse_trait_bounds(ts, traits, {}, ctx, None)))(),
        cons(True, xan_t9c_super_closure(bs, traits))
    )

# Validate the parameters of a constrained generic header: every value parameter carries one or more trait bounds.
def xan_t9c_parse_ghdr(ps, traits, gname, seen, tvs, trs, eps):
    if (ps is None):
        return cons(True, [reverse(tvs), reverse(trs), reverse(eps)])
    else:
        p = head(ps)
        ctx = ("constrained generic " + str(gname))
        if (symbolp(p) and al_truthy(xan_sym_bang_p(p))):
            if (not al_truthy(xan_eff_var_p(p))):
                return xan_err_cat("Invalid effect parameter in ", ctx)
            elif (xan_t9c_lc(p) in seen):
                return xan_err_cat("Duplicate effect parameter in ", ctx)
            else:
                return xan_t9c_parse_ghdr(tail(ps), traits, gname, map_put(seen, xan_t9c_lc(p), True), tvs, trs, cons(p, eps))
        elif symbolp(p):
            return xan_err_cat("Every value type parameter must carry a trait constraint in ", ctx)
        elif (not (pairp(p) and
            al_truthy(xan_proper_list_p(p)) and
            (xan_proper_list_len(p) >= 2) and
            symbolp(head(p)))):
            return xan_err_cat("Malformed type parameter constraint in ", ctx)
        elif ((head(p) is None) or
            al_eq(head(p), True) or
            al_truthy(xan_sym_bang_p(head(p))) or
            al_truthy(xan_has_slash_p(str(head(p)))) or
            al_truthy(xan_builtin_type_name_p(xan_t9c_lc(head(p))))):
            return xan_err_cat("Invalid constrained type parameter in ", ctx)
        elif (xan_t9c_lc(head(p)) in seen):
            return xan_err_cat("Duplicate type parameter in ", ctx)
        else:
            return xan_let_ok(
                (bnds(xan_t9c_parse_bounds_closed(tail(p), traits, ctx)))(),
                xan_t9c_parse_ghdr(tail(ps), traits, gname, map_put(seen, xan_t9c_lc(head(p)), True), cons(head(p), tvs), cons(bnds, trs), eps)
            )

# Validate a constrained generic def and return its (vec head name tyvars traits eparams params tail) record.
def xan_t9c_parse_generic(f, traits):
    hdr = head(tail(f))
    gname = xan_t9c_hdr_name(hdr)
    ps = nth(2, f)
    if ((gname is None) or al_eq(gname, True) or al_truthy(xan_has_slash_p(str(gname)))):
        return cons(None, "Invalid constrained generic function name")
    elif al_truthy(xan_t9c_reserved_name_p(gname)):
        return xan_err_cat("A constrained generic may not redefine a builtin or special name: ", str(gname))
    elif (not al_truthy(xan_proper_list_p(ps))):
        return xan_err_cat("Malformed parameter list in constrained generic ", str(gname))
    elif al_truthy(xan_t9c_rest_param_p(ps)):
        return xan_err_cat("&rest is not supported in constrained generic ", str(gname))
    else:
        return xan_let_ok(
            (hv(xan_t9c_parse_ghdr(tail(hdr), traits, gname, {}, None, None, None)))(),
            cons(True, [head(f), gname, al_at(hv, 0), al_at(hv, 1), al_at(hv, 2), ps, tail(tail(tail(f)))])
        )

# Unwrap an inline refined scalar return type `(T pred)` to `T` only when `T` is a modelled type or a
# type variable in `tvs`, so parameterized types such as `(vec (or i64 str))` are never misread as refinements.
def xan_t9c_ret_ref_p(rt, tvs, mts):
    return (
        (
            (
                (
                    (
                        al_or(
                            xan_t9c_modeled_type_p(head(rt), mts),
                            lambda: (xan_t9c_member_lc_p(head(rt), tvs) if (not (tvs is None)) else None)
                        )
                        if pairp(head(tail(rt)))
                        else None
                    )
                    if symbolp(head(rt))
                    else None
                )
                if al_num_eq(xan_proper_list_len(rt), 2)
                else None
            )
            if al_truthy(xan_proper_list_p(rt))
            else None
        )
        if pairp(rt)
        else None
    )

# Unwrap an inline refined scalar return type `(T pred)` to its base symbol `T`, leaving other shapes untouched.
def xan_t9c_ret_base(rt, tvs, mts):
    if al_truthy(xan_t9c_ret_ref_p(rt, tvs, mts)):
        return head(rt)
    else:
        return rt

# Declared return type of a plain def form, container types included, or nil when it declares none or is
# itself parameterized: a parametric def is typed from its signature record, never from an open return type.
def xan_t9c_def_ret(f, mts):
    tail_2 = tail(tail(tail(f)))
    if (pairp(tail_2) and
        al_truthy(xan_arrow_sym_p(head(tail_2))) and
        pairp(tail(tail_2)) and
        symbolp(head(tail(f)))):
        base = xan_t9c_ret_base(head(tail(tail_2)), None, mts)
        if al_truthy(xan_t9c_type_expr_p(base)):
            return base
        else:
            return None
    else:
        return None

# A struct field spec must be a typed (name type) pair before its operator names can be derived.
def xan_t9c_fieldspecs_ok_p(es):
    if (es is None):
        return True
    elif (not pairp(es)):
        return None
    elif (not (pairp(head(es)) and
        al_truthy(xan_proper_list_p(head(es))) and
        (xan_proper_list_len(head(es)) >= 2) and
        symbolp(head(head(es))))):
        return None
    else:
        return xan_t9c_fieldspecs_ok_p(tail(es))

# Accessor names a data variant's fields introduce.
def xan_t9c_var_field_names(vlc, fs, acc):
    if (fs is None):
        return acc
    else:
        return xan_t9c_var_field_names(vlc, tail(fs), cons(string_to_symbol((vlc + "-" + xan_t9c_lc(head(head(fs))))), acc))

# Every call head a data declaration introduces: variant constructors, their predicates, and their accessors.
# An unrecognized variant shape fails the whole program closed rather than leaving a capturable name.
def xan_t9c_data_names(vars, acc):
    if (vars is None):
        return cons(True, acc)
    elif (symbolp(head(vars)) and (not (head(vars) is None))):
        return xan_t9c_data_names(tail(vars), cons(string_to_symbol((xan_t9c_lc(head(vars)) + "-p")), cons(head(vars), acc)))
    elif (pairp(head(vars)) and
        al_truthy(xan_proper_list_p(head(vars))) and
        symbolp(head(head(vars))) and
        al_truthy(xan_t9c_fieldspecs_ok_p(tail(head(vars))))):
        vlc = xan_t9c_lc(head(head(vars)))
        return xan_t9c_data_names(tail(vars), xan_t9c_var_field_names(vlc, tail(head(vars)), cons(string_to_symbol((vlc + "-p")), cons(head(head(vars)), acc))))
    else:
        return cons(None, "Unsupported data variant shape in a program that declares traits")

# Every call head a top-level declaration introduces, so no trait method or generic can capture one.
# Declaration shapes this check cannot read fail closed: silence here would hand the rewriter a free name.
def xan_t9c_decl_names(f):
    hd = head(f)
    hdr = (head(tail(f)) if pairp(tail(f)) else None)
    nm = xan_t9c_hdr_name(hdr)
    rest = (tail(tail(f)) if pairp(tail(f)) else None)
    if (nm is None):
        return cons(True, None)
    elif al_eq(hd, sym("data")):
        return xan_t9c_data_names(rest, [nm, string_to_symbol((xan_t9c_lc(nm) + "-p"))])
    elif (al_eq(hd, sym("struct")) or al_eq(hd, sym("defstruct"))):
        if al_truthy(xan_t9c_fieldspecs_ok_p(rest)):
            return cons(True, cons(nm, xan_struct_op_syms(nm, rest)))
        else:
            return cons(None, "Unsupported struct field shape in a program that declares traits")
    else:
        return cons(True, [nm])

# Names a module body contributes to the top level once it is flattened or imported unqualified.
def xan_t9c_module_names(body, acc):
    if (body is None):
        return cons(True, acc)
    else:
        f = head(body)
        if (not (pairp(f) and al_truthy(xan_proper_list_p(f)) and symbolp(head(f)))):
            return xan_t9c_module_names(tail(body), acc)
        elif (al_eq(head(f), sym("export")) or al_eq(head(f), sym("export-c"))):
            return xan_t9c_module_names(tail(body), xan_rev_append(tail(f), acc))
        elif (al_truthy(xan_def_head_p(head(f))) or
            al_eq(head(f), sym("struct")) or
            al_eq(head(f), sym("defstruct")) or
            al_eq(head(f), sym("data")) or
            al_eq(head(f), sym("type")) or
            al_eq(head(f), sym("extern-c"))):
            return xan_let_ok(ns(xan_t9c_decl_names(f))(), xan_t9c_module_names(tail(body), xan_rev_append(ns, acc)))
        else:
            return xan_t9c_module_names(tail(body), acc)

# Record declaration-introduced names in the clash table with no return type, so they only ever fail closed.
def xan_t9c_add_decl_names(syms, defret):
    if (syms is None):
        return defret
    else:
        return xan_t9c_add_decl_names(tail(syms), (map_put(defret, xan_t9c_lc(head(syms)), cons(None, None)) if symbolp(head(syms)) else defret))

# Collect every trait, impl, constrained generic, and plain def return type in one pass over the top level.
def xan_t9c_collect_loop(forms, traits, mmap, implset, implmeth, impltypes, gmap, defret, smap, mts):
    if (forms is None):
        return cons(True, [traits, mmap, implset, implmeth, impltypes, gmap, defret, smap])
    else:
        f = head(forms)
        if (not (pairp(f) and al_truthy(xan_proper_list_p(f)) and symbolp(head(f)))):
            return xan_t9c_collect_loop(tail(forms), traits, mmap, implset, implmeth, impltypes, gmap, defret, smap, mts)
        elif al_eq(head(f), sym("trait")):
            return xan_let_ok(
                (tr(xan_t9c_add_trait(f, traits, mmap, mts)))(),
                xan_t9c_collect_loop(tail(forms), head(tr), tail(tr), implset, implmeth, impltypes, gmap, defret, smap, mts)
            )
        elif (al_eq(head(f), sym("impl")) and al_truthy(xan_t9c_pimpl_form_p(f))):
            return xan_t9c_collect_loop(tail(forms), traits, mmap, implset, implmeth, impltypes, gmap, defret, smap, mts)
        elif al_eq(head(f), sym("impl")):
            return xan_let_ok(
                (ir(xan_t9c_add_impl(f, traits, implset, implmeth, impltypes, mts)))(),
                xan_t9c_collect_loop(tail(forms), traits, mmap, al_at(ir, 0), al_at(ir, 1), al_at(ir, 2), gmap, defret, smap, mts)
            )
        elif (al_eq(head(f), sym("struct")) or
            al_eq(head(f), sym("defstruct")) or
            al_eq(head(f), sym("data")) or
            al_eq(head(f), sym("type")) or
            al_eq(head(f), sym("extern-c")) or
            al_eq(head(f), sym("export")) or
            al_eq(head(f), sym("export-c")) or
            al_eq(head(f), sym("import"))):
            return xan_let_ok(
                (ns(
                    (
                        cons(True, tail(f))
                        if (al_eq(head(f), sym("export")) or al_eq(head(f), sym("export-c")))
                        else xan_t9c_decl_names(f)
                    )
                ))(),
                xan_t9c_collect_loop(tail(forms), traits, mmap, implset, implmeth, impltypes, gmap, xan_t9c_add_decl_names(ns, defret), smap, mts)
            )
        elif al_eq(head(f), sym("module")):
            return xan_let_ok(
                (ns(xan_t9c_module_names(tail(tail(f)), None)))(),
                xan_t9c_collect_loop(tail(forms), traits, mmap, implset, implmeth, impltypes, gmap, xan_t9c_add_decl_names(cons(xan_t9c_hdr_name(head(tail(f))), ns), defret), smap, mts)
            )
        elif (al_truthy(xan_def_head_p(head(f))) and
            (xan_proper_list_len(f) >= 4) and
            al_truthy(xan_t9c_constrained_hdr_p(head(tail(f))))):
            return xan_let_ok(
                (g(xan_t9c_parse_generic(f, traits)))(),
                (
                    xan_err_cat("Duplicate constrained generic: ", str(al_at(g, 1)))
                    if (xan_t9c_lc(al_at(g, 1)) in gmap)
                    else xan_t9c_collect_loop(tail(forms), traits, mmap, implset, implmeth, impltypes, map_put(gmap, xan_t9c_lc(al_at(g, 1)), g), defret, smap, mts)
                )
            )
        elif (al_truthy(xan_def_head_p(head(f))) and
            (xan_proper_list_len(f) >= 4) and
            (not (xan_t9c_hdr_name(head(tail(f))) is None))):
            return xan_t9c_collect_loop(tail(forms), traits, mmap, implset, implmeth, impltypes, gmap, map_put(defret, xan_t9c_lc(xan_t9c_hdr_name(head(tail(f)))), xan_t9c_def_ret(f, mts)), xan_t9c_add_sig(f, smap, mts), mts)
        else:
            return xan_t9c_collect_loop(tail(forms), traits, mmap, implset, implmeth, impltypes, gmap, defret, smap, mts)

# Collect and validate every parameterized impl template of a program, in declaration order.
def xan_t9c_collect_pimpls(forms, traits, acc):
    if (forms is None):
        return cons(True, reverse(acc))
    else:
        f = head(forms)
        if (not (pairp(f) and
            al_truthy(xan_proper_list_p(f)) and
            symbolp(head(f)) and
            al_eq(head(f), sym("impl")) and
            al_truthy(xan_t9c_pimpl_form_p(f)))):
            return xan_t9c_collect_pimpls(tail(forms), traits, acc)
        else:
            return xan_let_ok(
                (pi(xan_t9c_parse_pimpl(f, traits)))(),
                xan_t9c_collect_pimpls(tail(forms), traits, cons(pi, acc))
            )

# Emit the lowered functions of every impl the monomorphization fixpoint generated, in the order it built
# them, so an instance of a parameterized impl is verified exactly like a hand-written one.
def xan_t9c_emit_geninsts(pairs, gt, acc):
    if (pairs is None):
        return cons(True, reverse(acc))
    else:
        trlc = head(head(pairs))
        tylc = tail(head(pairs))
        trec = xan_t9c_gt_traits(gt).get(trlc)
        return xan_let_ok(
            (ds(xan_t9c_emit_impl(al_at(trec, 2), trlc, tylc, xan_t9c_gt_implmeth(gt), gt, None)))(),
            xan_t9c_emit_geninsts(tail(pairs), gt, xan_rev_append(ds, acc))
        )

# Type variables of a plain parametric def header, effect variables excluded; nil when the header holds a
# shape this pass does not read, which leaves the definition without a signature and its calls untyped.
def xan_t9c_hdr_tvs(xs, acc):
    if (xs is None):
        return reverse(acc)
    elif (not pairp(xs)):
        return None
    elif (not al_truthy(xan_name_sym_p(head(xs)))):
        return None
    elif al_truthy(xan_sym_bang_p(head(xs))):
        return xan_t9c_hdr_tvs(tail(xs), acc)
    else:
        return xan_t9c_hdr_tvs(tail(xs), cons(head(xs), acc))

# Index one plain parametric def's signature, so a call through it types its result from the call site:
# `(singletons xs nil)` on a `(list i64)` yields `(list (list i64))`, the receiver its caller dispatches on.
def xan_t9c_add_sig(f, smap, mts):
    hdr = head(tail(f))
    nm = xan_t9c_hdr_name(hdr)
    tvs = (
        xan_t9c_hdr_tvs(tail(hdr), None)
        if (pairp(hdr) and al_truthy(xan_proper_list_p(hdr)))
        else None
    )
    ps = nth(2, f)
    tail_2 = tail(tail(tail(f)))
    rt = (
        xan_t9c_ret_base(head(tail(tail_2)), tvs, mts)
        if (pairp(tail_2) and al_truthy(xan_arrow_sym_p(head(tail_2))) and pairp(tail(tail_2)))
        else None
    )
    if ((nm is None) or
        (tvs is None) or
        (rt is None) or
        (not al_truthy(xan_proper_list_p(ps))) or
        (not al_truthy(xan_t9c_type_expr_p(rt)))):
        return smap
    else:
        return map_put(smap, xan_t9c_lc(nm), [tvs, ps, rt])

# Refuse a trait method or generic whose name is also an ordinary definition, which would make a call ambiguous.
def xan_t9c_check_name_clashes(keys, other, what):
    if (keys is None):
        return cons(True, None)
    elif (head(keys) in other):
        return xan_err_cat((what + " name collides with another definition: "), head(keys))
    else:
        return xan_t9c_check_name_clashes(tail(keys), other, what)

# Prefix one concrete type onto every tuple of the remaining constraints.
def xan_t9c_tuple_cons(ty, rest, acc):
    if (rest is None):
        return acc
    else:
        return xan_t9c_tuple_cons(ty, tail(rest), cons(cons(ty, head(rest)), acc))

# Join one constraint's impl types with the tuples of the remaining constraints.
def xan_t9c_tuple_join(tys, rest, acc):
    if (tys is None):
        return reverse(acc)
    else:
        return xan_t9c_tuple_join(tail(tys), rest, xan_t9c_tuple_cons(head(tys), rest, acc))

# Filter a candidate concrete type list to those that also appear in `other`, preserving order.
def xan_t9c_filter_types(tys, other, acc):
    if (tys is None):
        return reverse(acc)
    elif al_truthy(xan_t9c_ty_mem_p(head(tys), other)):
        return xan_t9c_filter_types(tail(tys), other, cons(head(tys), acc))
    else:
        return xan_t9c_filter_types(tail(tys), other, acc)

# Concrete types implementing every trait in `tr-list`, in declaration order of the first trait.
def xan_t9c_intersect_types_loop(trs, impltypes, cur):
    if ((trs is None) or (cur is None)):
        return cur
    else:
        return xan_t9c_intersect_types_loop(tail(trs), impltypes, xan_t9c_filter_types(cur, al_map_get_or(impltypes, head(trs), None), None))

# Concrete types satisfying all trait bounds of one constrained type parameter.
def xan_t9c_intersect_types(tr_list, impltypes):
    if (tr_list is None):
        return None
    else:
        return xan_t9c_intersect_types_loop(tail(tr_list), impltypes, al_map_get_or(impltypes, head(tr_list), None))

# Cartesian product of the impl types satisfying each constraint: the exact set of instances that must be verified.
def xan_t9c_tuples(trs, impltypes):
    if (trs is None):
        return [None]
    else:
        return xan_t9c_tuple_join(xan_t9c_intersect_types(head(trs), impltypes), xan_t9c_tuples(tail(trs), impltypes), None)

# Every constraint set of a generic needs at least one concrete type implementing all its traits.
def xan_t9c_check_constraints(trs, impltypes, gname):
    if (trs is None):
        return cons(True, None)
    elif (xan_t9c_intersect_types(head(trs), impltypes) is None):
        return xan_err_cat("Missing impl for trait constraint ", (head(head(trs)) + (" of " + str(gname))))
    else:
        return xan_t9c_check_constraints(tail(trs), impltypes, gname)

# Bind a generic's type variables to one concrete tuple for substitution.
def xan_t9c_bind_tymap(tvs, tys, acc):
    if ((tvs is None) or (tys is None)):
        return acc
    else:
        return xan_t9c_bind_tymap(tail(tvs), tail(tys), map_put(acc, xan_t9c_lc(head(tvs)), head(tys)))

# Substitute concrete types for type variables inside one type expression.
def xan_t9c_subst_ty(ty, tymap):
    if (symbolp(ty) and (not (ty is None))):
        return al_map_get_or(tymap, xan_t9c_lc(ty), ty)
    elif (pairp(ty) and al_truthy(xan_proper_list_p(ty))):
        return xan_t9c_subst_ty_list(ty, tymap, None)
    else:
        return ty

# Substitute inside each element of a compound type expression.
def xan_t9c_subst_ty_list(tys, tymap, acc):
    if (tys is None):
        return reverse(acc)
    else:
        return xan_t9c_subst_ty_list(tail(tys), tymap, cons(xan_t9c_subst_ty(head(tys), tymap), acc))

# Substitute type variables in a typed or inline-refined parameter list, leaving parameter names untouched.
def xan_t9c_subst_params(ps, tymap, acc, mts):
    if (ps is None):
        return reverse(acc)
    else:
        p = head(ps)
        return xan_t9c_subst_params(tail(ps), tymap, cons(
            ([head(p), xan_t9c_subst_ty(nth(1, p), tymap)] if (pairp(p) and
                al_truthy(xan_proper_list_p(p)) and
                al_num_eq(xan_proper_list_len(p), 2) and
                symbolp(head(p))) else ([head(p), xan_t9c_subst_ty(nth(1, p), tymap), xan_t9c_subst_body(nth(2, p), tymap, mts)] if (pairp(p) and
                al_truthy(xan_proper_list_p(p)) and
                al_num_eq(xan_proper_list_len(p), 3) and
                symbolp(head(p))) else p)),
            acc
        ), mts)

# Substitute type variables in typed let binders, the only type positions a body can hold besides lambdas.
def xan_t9c_subst_binds(bs, tymap, acc, mts):
    if (bs is None):
        return reverse(acc)
    else:
        b = head(bs)
        return xan_t9c_subst_binds(tail(bs), tymap, cons(
            (
                [
                    (
                        [head(head(b)), xan_t9c_subst_ty(nth(1, head(b)), tymap)]
                        if (pairp(head(b)) and
                            al_truthy(xan_proper_list_p(head(b))) and
                            al_num_eq(xan_proper_list_len(head(b)), 2) and
                            symbolp(head(head(b))))
                        else head(b)
                    ),
                    xan_t9c_subst_body(nth(1, b), tymap, mts)
                ]
                if (pairp(b) and al_truthy(xan_proper_list_p(b)) and al_num_eq(xan_proper_list_len(b), 2))
                else b
            ),
            acc
        ), mts)

# Substitute type variables in the type positions of a body expression, never touching value symbols so a
# binder that happens to share a type variable's name keeps its meaning.
def xan_t9c_subst_body(e, tymap, mts):
    if (not pairp(e)):
        return e
    elif (not al_truthy(xan_proper_list_p(e))):
        return e
    elif (not symbolp(head(e))):
        return xan_t9c_subst_body_list(e, tymap, None, mts)
    elif al_eq(head(e), sym("quote")):
        return e
    elif ((al_eq(head(e), sym("let")) or al_eq(head(e), sym("let*")) or al_eq(head(e), sym("par-let"))) and
        (xan_proper_list_len(e) >= 3) and
        al_truthy(xan_proper_list_p(head(tail(e))))):
        return cons(
            head(e),
            cons(
                xan_t9c_subst_binds(head(tail(e)), tymap, None, mts),
                xan_t9c_subst_body_list(tail(tail(e)), tymap, None, mts)
            )
        )
    elif ((al_eq(head(e), sym("bind")) or al_eq(head(e), sym("mv-let"))) and
        (xan_proper_list_len(e) >= 4) and
        al_truthy(xan_proper_list_p(head(tail(e))))):
        return cons(
            head(e),
            cons(
                xan_t9c_subst_params(head(tail(e)), tymap, None, mts),
                cons(
                    xan_t9c_subst_body(nth(2, e), tymap, mts),
                    xan_t9c_subst_body_list(tail(tail(tail(e))), tymap, None, mts)
                )
            )
        )
    elif (al_eq(head(e), sym("lambda")) and
        (xan_proper_list_len(e) >= 3) and
        al_truthy(xan_proper_list_p(head(tail(e))))):
        return cons(
            head(e),
            cons(
                xan_t9c_subst_params(head(tail(e)), tymap, None, mts),
                xan_t9c_subst_tail(tail(tail(e)), tymap, None, mts)
            )
        )
    else:
        return xan_t9c_subst_body_list(e, tymap, None, mts)

# Substitute inside each element of a body form list.
def xan_t9c_subst_body_list(es, tymap, acc, mts):
    if (es is None):
        return reverse(acc)
    else:
        return xan_t9c_subst_body_list(tail(es), tymap, cons(xan_t9c_subst_body(head(es), tymap, mts), acc), mts)

# Substitute type variables across a def tail, covering plain and refined return types and body type positions.
def xan_t9c_subst_tail(tail_2, tymap, tvs, mts):
    if (pairp(tail_2) and al_truthy(xan_arrow_sym_p(head(tail_2))) and pairp(tail(tail_2))):
        rt = head(tail(tail_2))
        return cons(
            head(tail_2),
            cons(
                (
                    [xan_t9c_subst_ty(head(rt), tymap), xan_t9c_subst_body(head(tail(rt)), tymap, mts)]
                    if al_truthy(xan_t9c_ret_ref_p(rt, tvs, mts))
                    else xan_t9c_subst_ty(rt, tymap)
                ),
                xan_t9c_subst_body_list(tail(tail(tail_2)), tymap, None, mts)
            )
        )
    else:
        return xan_t9c_subst_body_list(tail_2, tymap, None, mts)

# Declared return base type of a constrained generic, before substitution.
def xan_t9c_gret(g, mts):
    tail_2 = al_at(g, 6)
    if (pairp(tail_2) and al_truthy(xan_arrow_sym_p(head(tail_2))) and pairp(tail(tail_2))):
        return xan_t9c_ret_base(head(tail(tail_2)), al_at(g, 2), mts)
    else:
        return None

# Total builtin predicates whose result is a boolean, keeping common receivers inferable. `and`/`or` are
# deliberately absent: they return their last operand, not a boolean, so inferring bool from them is unsound.
def xan_t9c_bool_op_p(s):
    return (
        al_equal(s, "not") or
        (
            al_equal(s, "null") or
            (
                al_equal(s, "=") or
                (
                    al_equal(s, "<") or
                    (
                        al_equal(s, ">") or
                        (
                            al_equal(s, "<=") or
                            (
                                al_equal(s, ">=") or
                                (
                                    al_equal(s, "fx=") or
                                    (
                                        al_equal(s, "fx<") or
                                        (
                                            al_equal(s, "fx>") or
                                            (al_equal(s, "fx<=") or (al_equal(s, "fx>=") or (al_equal(s, "equal") or al_equal(s, "eq"))))
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# Total builtin operators whose result is an exact integer.
def xan_t9c_int_op_p(s):
    return (
        al_equal(s, "fx+") or
        (
            al_equal(s, "fx-") or
            (
                al_equal(s, "fx*") or
                (
                    al_equal(s, "fxand") or
                    (
                        al_equal(s, "fxor") or
                        (
                            al_equal(s, "fxxor") or
                            (
                                al_equal(s, "fxshl") or
                                (
                                    al_equal(s, "fxshr") or
                                    (al_equal(s, "len") or (al_equal(s, "string-length") or al_equal(s, "char-code")))
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# Total builtin operators whose result is a string.
def xan_t9c_str_op_p(s):
    return (al_equal(s, "cat") or (al_equal(s, "str") or al_equal(s, "string-append")))

# Membership test over a list of type variables by canonical name.
def xan_t9c_member_lc_p(x, xs):
    if (xs is None):
        return None
    elif al_equal(xan_t9c_lc(x), xan_t9c_lc(head(xs))):
        return True
    else:
        return xan_t9c_member_lc_p(x, tail(xs))

# Exact integer arithmetic is i64-typed only when every operand is already known to be an integer, so a float
# or unknown operand never selects an impl.
def xan_t9c_ring_op_p(s):
    return (al_equal(s, "+") or (al_equal(s, "-") or al_equal(s, "*")))

# True when every argument expression statically types as i64 (an empty list counts), so a ring op stays i64.
def xan_t9c_all_i64_p(args, env, gt):
    if (args is None):
        return True
    elif (not pairp(args)):
        return None
    else:
        ty = xan_t9c_typeof(head(args), env, gt)
        return (
            (xan_t9c_all_i64_p(tail(args), env, gt) if al_equal(xan_t9c_lc(ty), "i64") else None)
            if (not (ty is None))
            else None
        )

# Static type of an expression restricted to the modelled types an impl may be selected on; a container or
# unknown type leaves the receiver unresolved, which fails the trait call closed.
def xan_t9c_typeof(e, env, gt):
    ty = xan_t9c_ftypeof(e, env, gt)
    if al_truthy(xan_t9c_env_type_p(ty, xan_t9c_gt_mts(gt))):
        return ty
    else:
        return None

# Full static type of an expression, container types included: what `car`, `cdr`, `at` and `vec-ref` read
# back out of a `(list T)`, `(vec T)`, `(vec T N)` or `(pair A B)`, and what solves a generic's type
# arguments. Anything unknown stays nil, so every consumer of a type still fails closed.
def xan_t9c_ftypeof(e, env, gt):
    if numberp(e):
        if al_truthy(xan_bigint_lit_p(e)):
            return sym("int")
        else:
            return sym("i64")
    elif stringp(e):
        return sym("str")
    elif al_eq(e, True):
        return sym("bool")
    elif (e is None):
        return None
    elif symbolp(e):
        return al_map_get_or(env, xan_t9c_lc(e), None)
    elif (not pairp(e)):
        return None
    elif (not al_truthy(xan_proper_list_p(e))):
        return None
    elif (not symbolp(head(e))):
        return None
    else:
        return xan_t9c_ftypeof_call(e, env, gt)

# Homogeneous list literals supply the element type for a generic parameter `(list T)`.
def xan_t9c_list_elements(xs, ty, env, gt):
    if (xs is None):
        return [sym("list"), ty]
    elif (not pairp(xs)):
        return None
    elif (not al_equal(ty, xan_t9c_ftypeof(head(xs), env, gt))):
        return None
    else:
        return xan_t9c_list_elements(tail(xs), ty, env, gt)

# Return type of a call: trait methods and generics resolve through their records, known functions through their
# declared return type or signature, container reads through their receiver, and total builtins through a table.
def xan_t9c_ftypeof_call(e, env, gt):
    hd = head(e)
    hlc = xan_t9c_lc(head(e))
    if (hlc in xan_t9c_gt_mmap(gt)):
        trec = xan_t9c_gt_traits(gt).get(xan_t9c_gt_mmap(gt).get(hlc))
        mrec = xan_t9c_find_method(al_at(trec, 2), hlc)
        if (mrec is None):
            return None
        elif (not al_equal(xan_t9c_lc(al_at(mrec, 2)), xan_t9c_lc(al_at(trec, 1)))):
            return al_at(mrec, 2)
        elif (not pairp(tail(e))):
            return None
        else:
            return xan_t9c_typeof(head(tail(e)), env, gt)
    elif (hlc in xan_t9c_gt_gmap(gt)):
        g = xan_t9c_gt_gmap(gt).get(hlc)
        sol = xan_t9c_solve(g, tail(e), env, gt)
        if (head(sol) is None):
            return None
        else:
            rt = xan_t9c_subst_ty(xan_t9c_gret(g, xan_t9c_gt_mts(gt)), xan_t9c_bind_tymap(al_at(g, 2), tail(sol), {}))
            if al_truthy(xan_t9c_type_expr_p(rt)):
                return rt
            else:
                return None
    elif (hlc in xan_t9c_gt_smap(gt)):
        return xan_t9c_sig_ret(xan_t9c_gt_smap(gt).get(hlc), tail(e), env, gt)
    elif (hlc in xan_t9c_gt_rmap(gt)):
        return xan_t9c_gt_rmap(gt).get(hlc)
    elif (al_eq(hd, sym("list")) and pairp(tail(e))):
        ty = xan_t9c_ftypeof(head(tail(e)), env, gt)
        if al_truthy(ty):
            return xan_t9c_list_elements(tail(tail(e)), ty, env, gt)
        else:
            return None
    elif al_truthy(xan_t9c_bool_op_p(hlc)):
        return sym("bool")
    elif al_truthy(xan_t9c_int_op_p(hlc)):
        return sym("i64")
    elif al_truthy(xan_t9c_str_op_p(hlc)):
        return sym("str")
    elif (al_truthy(xan_t9c_ring_op_p(hlc)) and
        pairp(tail(e)) and
        al_truthy(xan_t9c_all_i64_p(tail(e), env, gt))):
        return sym("i64")
    elif (al_num_eq(xan_proper_list_len(e), 2) and (al_equal(hlc, "car") or al_equal(hlc, "cdr"))):
        rty = xan_t9c_ftypeof(head(tail(e)), env, gt)
        if al_equal(hlc, "car"):
            return xan_t9c_car_ty(rty)
        else:
            return xan_t9c_cdr_ty(rty)
    elif (al_num_eq(xan_proper_list_len(e), 3) and (al_equal(hlc, "at") or al_equal(hlc, "vec-ref"))):
        return xan_t9c_vec_elem_ty(xan_t9c_ftypeof(head(tail(e)), env, gt))
    elif (al_eq(hd, sym("if")) and al_num_eq(xan_proper_list_len(e), 4)):
        a = xan_t9c_ftypeof(nth(2, e), env, gt)
        b = xan_t9c_ftypeof(nth(3, e), env, gt)
        if ((not (a is None)) and (not (b is None)) and al_equal(xan_t9c_lc(a), xan_t9c_lc(b))):
            return a
        else:
            return None
    else:
        return None

# Result type of a call to a plain parametric def: its declared return type with every type parameter the
# argument types solve substituted in, or nil while one stays open, exactly as the compiler's `xa-tr-inst-ret`.
def xan_t9c_sig_ret(sig, args, env, gt):
    if (not al_num_eq(xan_proper_list_len(args), xan_proper_list_len(al_at(sig, 1)))):
        return None
    else:
        u = xan_t9c_unify_params(al_at(sig, 1), args, al_at(sig, 0), {}, env, gt)
        if (head(u) is None):
            return None
        else:
            rt = xan_t9c_subst_ty(al_at(sig, 2), tail(u))
            if (al_truthy(xan_t9c_type_expr_p(rt)) and (xan_t9c_ty_tvs(rt, al_at(sig, 0), None) is None)):
                return rt
            else:
                return None

# Lowercase names of the type variables of `tvs` a type expression mentions, so a constraint carried by a
# container element is checked and an unsolved parameter is detected.
def xan_t9c_ty_tvs(ty, tvs, acc):
    if al_truthy(xan_name_sym_p(ty)):
        if (al_truthy(xan_t9c_member_lc_p(ty, tvs)) and
            (not al_truthy(xan_type_member_p(xan_t9c_lc(ty), acc)))):
            return cons(xan_t9c_lc(ty), acc)
        else:
            return acc
    elif (pairp(ty) and al_truthy(xan_proper_list_p(ty))):
        return xan_t9c_ty_tvs_list(ty, tvs, acc)
    else:
        return acc

# Component walk of `xan-t9c-ty-tvs`.
def xan_t9c_ty_tvs_list(xs, tvs, acc):
    if (xs is None):
        return acc
    else:
        return xan_t9c_ty_tvs_list(tail(xs), tvs, xan_t9c_ty_tvs(head(xs), tvs, acc))

# Bind type variables by matching one declared type against one inferred type, position by position, keeping
# the first binding of each variable. Unknown components and shape mismatches bind nothing, so a type the
# resolver cannot see through leaves its parameter unsolved and the call fails closed.
def xan_t9c_unify_ty(pty, aty, tvs, bm):
    if (aty is None):
        return cons(True, bm)
    elif (symbolp(pty) and (not (pty is None)) and al_truthy(xan_t9c_member_lc_p(pty, tvs))):
        lc = xan_t9c_lc(pty)
        if ((lc in bm) and (not al_equal(xan_t9c_ty_key(bm.get(lc)), xan_t9c_ty_key(aty)))):
            return cons(None, "Inconsistent type arguments at a parameter position")
        elif (lc in bm):
            return cons(True, bm)
        else:
            return cons(True, map_put(bm, lc, aty))
    elif symbolp(pty):
        return cons(True, bm)
    elif (pairp(pty) and
        al_truthy(xan_proper_list_p(pty)) and
        pairp(aty) and
        al_truthy(xan_proper_list_p(aty)) and
        al_num_eq(xan_proper_list_len(pty), xan_proper_list_len(aty)) and
        symbolp(head(pty)) and
        symbolp(head(aty)) and
        al_equal(xan_t9c_lc(head(pty)), xan_t9c_lc(head(aty)))):
        return xan_t9c_unify_ty_list(tail(pty), tail(aty), tvs, bm)
    else:
        return cons(True, bm)

# Component walk of `xan-t9c-unify-ty`.
def xan_t9c_unify_ty_list(ps, as_, tvs, bm):
    if ((ps is None) or (as_ is None)):
        return cons(True, bm)
    else:
        return xan_let_ok(
            (b1(xan_t9c_unify_ty(head(ps), head(as_), tvs, bm)))(),
            xan_t9c_unify_ty_list(tail(ps), tail(as_), tvs, b1)
        )

# Unify every declared parameter type of a signature with the inferred type of its argument.
def xan_t9c_unify_params(ps, args, tvs, bm, env, gt):
    if ((ps is None) or (args is None)):
        return cons(True, bm)
    else:
        return xan_let_ok(
            (b1(xan_t9c_unify_ty(xan_t9c_param_type(head(ps)), xan_t9c_ftypeof(head(args), env, gt), tvs, bm)))(),
            xan_t9c_unify_params(tail(ps), tail(args), tvs, b1, env, gt)
        )

# Extract the declared type from a typed `(name ty)` or inline-refined `(name ty pred)` parameter, or nil.
def xan_t9c_param_type(p):
    if (pairp(p) and
        al_truthy(xan_proper_list_p(p)) and
        symbolp(head(p)) and
        al_truthy((lambda n: (al_bool(al_num_eq(n, 2)) or al_bool(al_num_eq(n, 3))))(xan_proper_list_len(p)))):
        return nth(1, p)
    else:
        return None

# Match declared parameter types against inferred argument types, binding each type variable consistently.
# A parameter typed at a bare type variable must have an argument whose modelled type is known, exactly as
# before; a parameter typed at a container of type variables is unified structurally, so `(xs (list a))`
# solves `a` from a `(list i64)` argument and an unseen shape simply leaves the variable unsolved.
def xan_t9c_solve_loop(ps, args, env, gt, tvs, bm, gname):
    if ((ps is None) or (args is None)):
        return cons(True, bm)
    else:
        pty = xan_t9c_param_type(head(ps))
        if (symbolp(pty) and (not (pty is None)) and al_truthy(xan_t9c_member_lc_p(pty, tvs))):
            tvlc = xan_t9c_lc(pty)
            aty = xan_t9c_typeof(head(args), env, gt)
            if (aty is None):
                return xan_err_cat("Cannot infer the concrete type of an argument to constrained generic ", gname)
            elif ((tvlc in bm) and (not al_equal(xan_t9c_ty_key(bm.get(tvlc)), xan_t9c_ty_key(aty)))):
                return xan_err_cat("Inconsistent type arguments for constrained generic ", gname)
            else:
                return xan_t9c_solve_loop(tail(ps), tail(args), env, gt, tvs, map_put(bm, tvlc, aty), gname)
        elif (xan_t9c_ty_tvs(pty, tvs, None) is None):
            return xan_t9c_solve_loop(tail(ps), tail(args), env, gt, tvs, bm, gname)
        else:
            u = xan_t9c_unify_ty(pty, xan_t9c_ftypeof(head(args), env, gt), tvs, bm)
            if (head(u) is None):
                return xan_err_cat("Inconsistent type arguments for constrained generic ", gname)
            else:
                return xan_t9c_solve_loop(tail(ps), tail(args), env, gt, tvs, tail(u), gname)

# True when `tylc` implements every trait in `tr-list`.
def xan_t9c_has_all_impls(tr_list, tylc, implset):
    if (tr_list is None):
        return True
    elif (not (xan_t9c_impl_key(head(tr_list), tylc) in implset)):
        return None
    else:
        return xan_t9c_has_all_impls(tail(tr_list), tylc, implset)

# Order a solved binding into header order, checking every solution implements every trait bound on it.
def xan_t9c_order_sol(tvs, trs, bm, gt, gname, acc):
    if (tvs is None):
        return cons(True, reverse(acc))
    elif (not (xan_t9c_lc(head(tvs)) in bm)):
        return xan_err_cat("Unresolved type parameter in call to constrained generic ", gname)
    elif (not al_truthy(xan_t9c_has_all_impls(head(trs), xan_t9c_ty_key(bm.get(xan_t9c_lc(head(tvs)))), xan_t9c_gt_implset(gt)))):
        return xan_err_cat("Missing impl for the type argument of constrained generic ", gname)
    else:
        return xan_t9c_order_sol(tail(tvs), tail(trs), bm, gt, gname, cons(bm.get(xan_t9c_lc(head(tvs))), acc))

# Solve a constrained generic's type variables from the inferred argument types at one call site.
def xan_t9c_solve(g, args, env, gt):
    if (not al_num_eq(xan_proper_list_len(args), xan_proper_list_len(al_at(g, 5)))):
        return xan_err_cat("Arity mismatch calling constrained generic ", str(al_at(g, 1)))
    else:
        return xan_let_ok(
            (bm(xan_t9c_solve_loop(al_at(g, 5), args, env, gt, al_at(g, 2), {}, str(al_at(g, 1)))))(),
            xan_t9c_order_sol(al_at(g, 2), al_at(g, 3), bm, gt, str(al_at(g, 1)), None)
        )

# A map's annotation can solve a type argument without making a map a supported trait receiver.
def xan_t9c_param_evidence_p(ty, mts):
    return al_or(
        xan_t9c_env_type_p(ty, mts),
        lambda: (
            (
                (
                    xan_t9c_env_type_p(nth(2, ty), mts)
                    if al_truthy(xan_t9c_env_type_p(nth(1, ty), mts))
                    else None
                )
                if al_num_eq(xan_proper_list_len(ty), 3)
                else None
            )
            if al_equal(xan_t9c_ty_head(ty), "map")
            else None
        )
    )

# Type environment of a typed or refined parameter list, holding the modelled types and the containers of
# modelled types resolution can read an element back out of.
def xan_t9c_param_env(ps, env, mts):
    if (ps is None):
        return env
    else:
        p = head(ps)
        pty = xan_t9c_param_type(p)
        return xan_t9c_param_env(tail(ps), (map_put(env, xan_t9c_lc(head(p)), pty) if ((not (pty is None)) and al_truthy(xan_t9c_param_evidence_p(pty, mts))) else (map_del(env, xan_t9c_lc(head(p))) if (pairp(p) and symbolp(head(p))) else (map_del(env, xan_t9c_lc(p)) if symbolp(p) else env))), mts)

# Map each parameter whose declared type mentions type variables to those variables, so a trait or generic
# call inside a generic body is checked against the constraints the header declares, element reads included:
# a `(list a)` parameter carries `a` exactly as the compiler's template copy types `(car xs)` as `a`.
def xan_t9c_param_tvenv(ps, tvs, env):
    if (ps is None):
        return env
    else:
        p = head(ps)
        pty = xan_t9c_param_type(p)
        ptvs = xan_t9c_ty_tvs(pty, tvs, None)
        return xan_t9c_param_tvenv(tail(ps), tvs, (
            map_put(env, xan_t9c_lc(head(p)), ptvs)
            if ((not (ptvs is None)) and pairp(p) and symbolp(head(p)))
            else env
        ))

# Constraint map of a generic header, pairing each type variable with the list of traits it must satisfy.
def xan_t9c_cmap(tvs, trs, acc):
    if ((tvs is None) or (trs is None)):
        return acc
    else:
        return xan_t9c_cmap(tail(tvs), tail(trs), map_put(acc, xan_t9c_lc(head(tvs)), head(trs)))

# Drop every parameter name from an environment so an inner binder is never read with an outer type.
def xan_t9c_drop_params(ps, env):
    if (ps is None):
        return env
    else:
        p = head(ps)
        return xan_t9c_drop_params(tail(ps), (map_del(env, xan_t9c_lc(head(p))) if (pairp(p) and symbolp(head(p))) else (map_del(env, xan_t9c_lc(p)) if symbolp(p) else env)))

# Forget every symbol a match pattern may bind, so a shadowed binder is never given a stale type.
def xan_t9c_drop_pat(pat, env):
    if pairp(pat):
        return xan_t9c_drop_pat(tail(pat), xan_t9c_drop_pat(head(pat), env))
    elif (symbolp(pat) and (not (pat is None))):
        return map_del(env, xan_t9c_lc(pat))
    else:
        return env

# Give every symbol a match pattern may bind the scrutinee's type-variable tags (or forget it when the scrutinee
# carries none), so a value destructured out of a tagged scrutinee keeps every constraint the scrutinee carries.
def xan_t9c_tag_pat(pat, tags, env):
    if (tags is None):
        return xan_t9c_drop_pat(pat, env)
    elif pairp(pat):
        return xan_t9c_tag_pat(tail(pat), tags, xan_t9c_tag_pat(head(pat), tags, env))
    elif (symbolp(pat) and (not (pat is None)) and (not al_eq(pat, True))):
        return map_put(env, xan_t9c_lc(pat), tags)
    else:
        return env

# A local binder may never shadow a trait method or constrained generic name: the call head would then be
# rewritten to a monomorphic target the binder was meant to hide.
def xan_t9c_check_shadow(names, gt, ctx):
    if (names is None):
        return cons(True, None)
    elif (not symbolp(head(names))):
        return xan_t9c_check_shadow(tail(names), gt, ctx)
    elif (xan_t9c_lc(head(names)) in xan_t9c_gt_mmap(gt)):
        return xan_err_cat("A binder may not shadow trait method ", (str(head(names)) + (" in " + ctx)))
    elif (xan_t9c_lc(head(names)) in xan_t9c_gt_gmap(gt)):
        return xan_err_cat("A binder may not shadow constrained generic ", (str(head(names)) + (" in " + ctx)))
    else:
        return xan_t9c_check_shadow(tail(names), gt, ctx)

# Names bound by a parameter list, used by the shadowing check.
def xan_t9c_param_names(ps, acc):
    if (ps is None):
        return reverse(acc)
    else:
        p = head(ps)
        return xan_t9c_param_names(tail(ps), (cons(head(p), acc) if (pairp(p) and symbolp(head(p))) else (cons(p, acc) if symbolp(p) else acc)))

# Every symbol a pattern mentions, so a clause can never shadow a trait method name.
def xan_t9c_pat_syms(pat, acc):
    if pairp(pat):
        return xan_t9c_pat_syms(tail(pat), xan_t9c_pat_syms(head(pat), acc))
    elif (symbolp(pat) and (not (pat is None))):
        return cons(pat, acc)
    else:
        return acc

# An atom is rewritten only to refuse a trait method or generic used as a value, which has no monomorphic target.
def xan_t9c_rw_atom(e, env, gt, ctx):
    if (not symbolp(e)):
        return cons(True, e)
    elif (e is None):
        return cons(True, e)
    elif (xan_t9c_lc(e) in env):
        return cons(True, e)
    elif (xan_t9c_lc(e) in xan_t9c_gt_mmap(gt)):
        return xan_err_cat("Trait method used as a value: ", (str(e) + (" in " + ctx)))
    elif (xan_t9c_lc(e) in xan_t9c_gt_gmap(gt)):
        return xan_err_cat("Constrained generic used as a value: ", (str(e) + (" in " + ctx)))
    else:
        return cons(True, e)

# Rewrite each element of a form list, preserving order.
def xan_t9c_rw_items(es, env, tvenv, cmap, gt, ctx, acc):
    if (es is None):
        return cons(True, reverse(acc))
    else:
        return xan_let_ok(
            (x(xan_t9c_rw(head(es), env, tvenv, cmap, gt, ctx)))(),
            xan_t9c_rw_items(tail(es), env, tvenv, cmap, gt, ctx, cons(x, acc))
        )

# Deduplicated union of two lowercase type-variable tag lists.
def xan_t9c_tvs_union(a, b):
    if (a is None):
        return b
    elif al_truthy(xan_type_member_p(head(a), b)):
        return xan_t9c_tvs_union(tail(a), b)
    else:
        return xan_t9c_tvs_union(tail(a), cons(head(a), b))

# Final expression of a non-empty body sequence, or nil when empty.
def xan_t9c_last_expr(es):
    if (es is None):
        return None
    elif (tail(es) is None):
        return head(es)
    else:
        return xan_t9c_last_expr(tail(es))

# Propagate type-variable tags across `let`/`let*`/`par-let` bindings for expression-level constraint tracking.
def xan_t9c_tvs_binds(bs, seq, itv, ctv, gt):
    if (bs is None):
        return ctv
    else:
        b = head(bs)
        ut = (ctv if al_truthy(seq) else itv)
        if (not (pairp(b) and al_truthy(xan_proper_list_p(b)) and al_num_eq(xan_proper_list_len(b), 2))):
            return xan_t9c_tvs_binds(tail(bs), seq, itv, ctv, gt)
        else:
            nm = (
                head(head(b))
                if (pairp(head(b)) and al_truthy(xan_proper_list_p(head(b))) and symbolp(head(head(b))))
                else head(b)
            )
            tags = xan_t9c_tvs_of(nth(1, b), ut, gt)
            ntv = (ctv if (not symbolp(nm)) else (map_del(ctv, xan_t9c_lc(nm)) if (tags is None) else map_put(ctv, xan_t9c_lc(nm), tags)))
            return xan_t9c_tvs_binds(tail(bs), seq, itv, ntv, gt)

# Give every binder of a `bind`/`mv-let` the same tag set, used when the producer is not a literal
# `(values ...)` and the pass cannot say which component reaches which binder.
def xan_t9c_tvs_bind_all(ps, tags, env):
    if (ps is None):
        return env
    else:
        p = head(ps)
        nm = (head(p) if (pairp(p) and symbolp(head(p))) else (p if symbolp(p) else None))
        return xan_t9c_tvs_bind_all(tail(ps), tags, (env if (nm is None) else (map_del(env, xan_t9c_lc(nm)) if (tags is None) else map_put(env, xan_t9c_lc(nm), tags))))

# Propagate positional `(values ...)` type-variable tags into `bind`/`mv-let` binders.
def xan_t9c_tvs_bind_vals(ps, vs, itv, ctv, gt):
    if (ps is None):
        return ctv
    else:
        p = head(ps)
        nm = (head(p) if (pairp(p) and symbolp(head(p))) else (p if symbolp(p) else None))
        tags = (xan_t9c_tvs_of(head(vs), itv, gt) if pairp(vs) else None)
        ntv = (ctv if (nm is None) else (map_del(ctv, xan_t9c_lc(nm)) if (tags is None) else map_put(ctv, xan_t9c_lc(nm), tags)))
        return xan_t9c_tvs_bind_vals(tail(ps), (tail(vs) if pairp(vs) else None), itv, ntv, gt)

# Union of the type-variable tags of every expression in a list.
def xan_t9c_tvs_items(es, tvenv, gt, acc):
    if (es is None):
        return acc
    else:
        return xan_t9c_tvs_items(tail(es), tvenv, gt, xan_t9c_tvs_union(xan_t9c_tvs_of(head(es), tvenv, gt), acc))

# Union of the tags of every element of a form that is not a proper list with a symbol head (a call through a
# computed head such as `((lambda (w) w) x)`, or an improper list), walked to its final cdr.
def xan_t9c_tvs_tree(e, tvenv, gt, acc):
    if pairp(e):
        return xan_t9c_tvs_tree(tail(e), tvenv, gt, xan_t9c_tvs_union(xan_t9c_tvs_of(head(e), tvenv, gt), acc))
    elif (e is None):
        return acc
    else:
        return xan_t9c_tvs_union(xan_t9c_tvs_of(e, tvenv, gt), acc)

# Union of type-variable tags produced across every clause of a `cond` expression: a clause's final body form, or
# the test itself for a body-less clause, which returns the test's own value.
def xan_t9c_tvs_cond(cls, tvenv, gt, acc):
    if (cls is None):
        return acc
    else:
        c = head(cls)
        return xan_t9c_tvs_cond(tail(cls), tvenv, gt, (acc if (not (pairp(c) and al_truthy(xan_proper_list_p(c)))) else (xan_t9c_tvs_union(xan_t9c_tvs_of(head(c), tvenv, gt), acc) if (tail(c) is None) else xan_t9c_tvs_union(xan_t9c_tvs_of(xan_t9c_last_expr(tail(c)), tvenv, gt), acc))))

# Union of type-variable tags produced across every clause body of a `case` expression.
def xan_t9c_tvs_case(cls, tvenv, gt, acc):
    if (cls is None):
        return acc
    else:
        c = head(cls)
        return xan_t9c_tvs_case(tail(cls), tvenv, gt, (
            xan_t9c_tvs_union(xan_t9c_tvs_of(xan_t9c_last_expr(tail(c)), tvenv, gt), acc)
            if (pairp(c) and al_truthy(xan_proper_list_p(c)) and pairp(tail(c)))
            else acc
        ))

# Union of type-variable tags produced across every arm body of a `match` (or `recv-match`) expression, each arm read
# with its pattern binders carrying the scrutinee's tags `stags` (none for a received message).
def xan_t9c_tvs_match(cls, stags, tvenv, gt, acc):
    if (cls is None):
        return acc
    else:
        c = head(cls)
        return xan_t9c_tvs_match(tail(cls), stags, tvenv, gt, (
            (
                lambda ntv:
                    xan_t9c_tvs_union(xan_t9c_tvs_of(xan_t9c_last_expr(tail(c)), ntv, gt), acc)
            )(xan_t9c_tag_pat(head(c), stags, tvenv))
            if (pairp(c) and al_truthy(xan_proper_list_p(c)) and pairp(tail(c)))
            else acc
        ))

# Collect type-variable tags of the arguments passed at parameter positions whose declared type mentions one
# of the callee type variables in `gtvs`, the variables its return type is built from.
def xan_t9c_tvs_gen_ret(ps, args, gtvs, tvenv, gt, acc):
    if ((ps is None) or (args is None)):
        return acc
    else:
        pty = xan_t9c_param_type(head(ps))
        return xan_t9c_tvs_gen_ret(tail(ps), tail(args), gtvs, tvenv, gt, (
            acc
            if (xan_t9c_ty_tvs(pty, gtvs, None) is None)
            else xan_t9c_tvs_union(xan_t9c_tvs_of(head(args), tvenv, gt), acc)
        ))

# Compute all caller type variables an expression can evaluate to, closing constraint laundering. Binding forms carry
# tags into their binders (`let`/`let*`/`par-let`, `bind`/`mv-let` over any producer, nested non-literal ones
# included, `match` binders destructured out of a tagged scrutinee, `lambda` bodies), branching forms union their
# arms, and a trait method or generic whose declared result is concrete carries none, nor does a total builtin of any
# argument type with a fixed scalar result (`xan-t9c-poly-scalar-builtin-p`). Every other call or form
# (containers such as `list`, `vec`, `pvec`, `vec-make`, `vec-set`, `append`, `reverse`, `pvec-push`, `pvec-set`,
# accessors, helpers, closures and calls through a computed head) conservatively keeps the union of the tags of all
# its subexpressions, so no wrapper can silently drop a constraint.
def xan_t9c_tvs_of(e, tvenv, gt):
    if ((tvenv is None) or al_num_eq(al_len(tvenv), 0)):
        return None
    elif (symbolp(e) and (not (e is None))):
        return al_map_get_or(tvenv, xan_t9c_lc(e), None)
    elif (not pairp(e)):
        return None
    elif (not (al_truthy(xan_proper_list_p(e)) and symbolp(head(e)))):
        return xan_t9c_tvs_tree(e, tvenv, gt, None)
    else:
        hd = head(e)
        hlc = xan_t9c_lc(head(e))
        if (al_eq(hd, sym("quote")) or al_eq(hd, sym("__xa_vec_lit")) or al_eq(hd, sym("__xan_float"))):
            return None
        elif (al_eq(hd, sym("if")) and al_num_eq(xan_proper_list_len(e), 4)):
            return xan_t9c_tvs_union(xan_t9c_tvs_of(nth(2, e), tvenv, gt), xan_t9c_tvs_of(nth(3, e), tvenv, gt))
        elif al_eq(hd, sym("cond")):
            return xan_t9c_tvs_cond(tail(e), tvenv, gt, None)
        elif (al_eq(hd, sym("case")) and (xan_proper_list_len(e) >= 2)):
            return xan_t9c_tvs_case(tail(tail(e)), tvenv, gt, None)
        elif (al_eq(hd, sym("match")) and (xan_proper_list_len(e) >= 2)):
            return xan_t9c_tvs_match(tail(tail(e)), xan_t9c_tvs_of(head(tail(e)), tvenv, gt), tvenv, gt, None)
        elif al_eq(hd, sym("recv-match")):
            return xan_t9c_tvs_match(tail(e), None, tvenv, gt, None)
        elif ((al_eq(hd, sym("progn")) or al_eq(hd, sym("with-arena"))) and pairp(tail(e))):
            return xan_t9c_tvs_of(xan_t9c_last_expr(tail(e)), tvenv, gt)
        elif al_eq(hd, sym("values")):
            return xan_t9c_tvs_items(tail(e), tvenv, gt, None)
        elif ((al_eq(hd, sym("let")) or al_eq(hd, sym("let*")) or al_eq(hd, sym("par-let"))) and
            (xan_proper_list_len(e) >= 3) and
            al_truthy(xan_proper_list_p(head(tail(e))))):
            return xan_t9c_tvs_of(xan_t9c_last_expr(tail(tail(e))), xan_t9c_tvs_binds(head(tail(e)), al_eq(hd, sym("let*")), tvenv, tvenv, gt), gt)
        elif ((al_eq(hd, sym("bind")) or al_eq(hd, sym("mv-let"))) and
            (xan_proper_list_len(e) >= 4) and
            al_truthy(xan_proper_list_p(head(tail(e))))):
            prod = nth(2, e)
            vs = (
                tail(prod)
                if (pairp(prod) and al_truthy(xan_proper_list_p(prod)) and al_eq(head(prod), sym("values")))
                else None
            )
            base = xan_t9c_drop_params(head(tail(e)), tvenv)
            ntv = (
                xan_t9c_tvs_bind_all(head(tail(e)), xan_t9c_tvs_of(prod, tvenv, gt), base)
                if (vs is None)
                else xan_t9c_tvs_bind_vals(head(tail(e)), vs, tvenv, base, gt)
            )
            return xan_t9c_tvs_of(xan_t9c_last_expr(tail(tail(tail(e)))), ntv, gt)
        elif (al_eq(hd, sym("lambda")) and
            (xan_proper_list_len(e) >= 3) and
            al_truthy(xan_proper_list_p(head(tail(e))))):
            return xan_t9c_tvs_of(xan_t9c_last_expr(tail(tail(e))), xan_t9c_drop_params(head(tail(e)), tvenv), gt)
        elif (hlc in xan_t9c_gt_mmap(gt)):
            trec = xan_t9c_gt_traits(gt).get(xan_t9c_gt_mmap(gt).get(hlc))
            mrec = xan_t9c_find_method(al_at(trec, 2), hlc)
            if ((not (mrec is None)) and (xan_t9c_ty_tvs(al_at(mrec, 2), [al_at(trec, 1)], None) is None)):
                return None
            else:
                return xan_t9c_tvs_items(tail(e), tvenv, gt, None)
        elif (hlc in xan_t9c_gt_gmap(gt)):
            g = xan_t9c_gt_gmap(gt).get(hlc)
            gr = xan_t9c_gret(g, xan_t9c_gt_mts(gt))
            rtvs = xan_t9c_ty_tvs(gr, al_at(g, 2), None)
            if (gr is None):
                return xan_t9c_tvs_items(tail(e), tvenv, gt, None)
            elif (rtvs is None):
                return None
            else:
                return xan_t9c_tvs_gen_ret(al_at(g, 5), tail(e), rtvs, tvenv, gt, None)
        elif (hlc in xan_t9c_gt_smap(gt)):
            sig = xan_t9c_gt_smap(gt).get(hlc)
            rtvs = xan_t9c_ty_tvs(al_at(sig, 2), al_at(sig, 0), None)
            if (rtvs is None):
                return None
            else:
                return xan_t9c_tvs_gen_ret(al_at(sig, 1), tail(e), rtvs, tvenv, gt, None)
        elif ((not (hlc in tvenv)) and
            (hlc in xan_t9c_gt_rmap(gt)) and
            al_truthy((
                lambda rty:
                    (al_bool((not (rty is None))) and al_bool((not al_truthy(xan_t9c_dynamic_ann_p(rty)))))
            )(xan_t9c_gt_rmap(gt).get(hlc)))):
            return None
        elif ((al_equal(hlc, "get") or al_equal(hlc, "map-get")) and
            (not (hlc in tvenv)) and
            (not (hlc in xan_t9c_gt_rmap(gt)))):
            return None
        elif (al_truthy(xan_t9c_poly_scalar_builtin_p(hlc)) and
            (not (hlc in tvenv)) and
            (not (hlc in xan_t9c_gt_rmap(gt)))):
            return None
        else:
            return xan_t9c_tvs_items(e, tvenv, gt, None)

# Total builtins that accept a value of any type and return a fixed scalar type, so their result never carries a
# caller type variable.
def xan_t9c_poly_scalar_builtin_p(hlc):
    return al_or(xat9_length_p(hlc), lambda: al_or(xat9_predicate_p(hlc), lambda: al_equal(hlc, "str")))

# True when every caller type variable in `tvs` declares trait `trlc` in `cmap`.
def xan_t9c_tvs_have_trait_p(tvs, trlc, cmap):
    if (tvs is None):
        return True
    elif (not al_truthy(xan_type_member_p(trlc, al_map_get_or(cmap, head(tvs), None)))):
        return None
    else:
        return xan_t9c_tvs_have_trait_p(tail(tvs), trlc, cmap)

# True when every caller type variable in `tvs` declares every trait required in `req-trs`.
def xan_t9c_tvs_have_all_p(tvs, req_trs, cmap):
    if (req_trs is None):
        return True
    elif (not al_truthy(xan_t9c_tvs_have_trait_p(tvs, head(req_trs), cmap))):
        return None
    else:
        return xan_t9c_tvs_have_all_p(tvs, tail(req_trs), cmap)

# Every trait bound the callee type variables of one parameter position carry, so a constraint required
# through a container element is demanded of the caller exactly as one required directly is.
def xan_t9c_tvs_bounds(ptvs, g_cmap, acc):
    if (ptvs is None):
        return acc
    else:
        return xan_t9c_tvs_bounds(tail(ptvs), g_cmap, xan_append_fast(acc, al_map_get_or(g_cmap, head(ptvs), None)))

# Verify that every argument carrying a caller type variable satisfies all trait bounds of the callee generic,
# at a bare type-variable parameter and at a container of them alike, and reject a caller type variable passed
# at a concrete (non-`any`) parameter that mentions no callee type variable.
def xan_t9c_check_gen_args(ps, args, g, tvenv, cmap, gt, ctx):
    if ((ps is None) or (args is None)):
        return cons(True, None)
    else:
        pty = xan_t9c_param_type(head(ps))
        ptvs = xan_t9c_ty_tvs(pty, al_at(g, 2), None)
        if (ptvs is None):
            epty = xat9_expand_ann(pty, al_at(gt, 11), {})
            if ((not (pty is None)) and
                (not al_truthy(xan_t9c_dynamic_ann_p(epty))) and
                (not (xan_t9c_tvs_of(head(args), tvenv, gt) is None)) and
                (not al_truthy(xan_t9c_arg_mixed_ok_p(epty, head(args), tvenv, gt)))):
                return xan_err_cat(
                    "Unconstrained call to constrained generic ",
                    (str(al_at(g, 1)) + (" (caller type variable at concrete parameter) in " + ctx))
                )
            else:
                return xan_t9c_check_gen_args(tail(ps), tail(args), g, tvenv, cmap, gt, ctx)
        else:
            arg_tvs = xan_t9c_tvs_of(head(args), tvenv, gt)
            g_cmap = xan_t9c_cmap(al_at(g, 2), al_at(g, 3), {})
            req_trs = xan_t9c_tvs_bounds(ptvs, g_cmap, None)
            if (not al_truthy(xan_t9c_tvs_have_all_p(arg_tvs, req_trs, cmap))):
                return xan_err_cat("Unconstrained call to constrained generic ", (str(al_at(g, 1)) + (" in " + ctx)))
            else:
                return xan_t9c_check_gen_args(tail(ps), tail(args), g, tvenv, cmap, gt, ctx)

# Rewrite let/let*/par-let bindings, extending the type environment with each binder's declared or inferred type.
# A parallel `let` or `par-let` reads both environments from the entry scope, so one binder never sees another's tag.
def xan_t9c_rw_binds(bs, cmap, gt, ctx, seq, ienv, itv, cenv, ctv, acc):
    if (bs is None):
        return cons(True, [reverse(acc), cenv, ctv])
    else:
        b = head(bs)
        ue = (cenv if al_truthy(seq) else ienv)
        ut = (ctv if al_truthy(seq) else itv)
        if (not (pairp(b) and al_truthy(xan_proper_list_p(b)) and al_num_eq(xan_proper_list_len(b), 2))):
            return cons(None, ("Malformed let binding in " + ctx))
        else:
            return xan_let_ok(
                (iv(xan_t9c_rw(nth(1, b), ue, ut, cmap, gt, ctx)))(),
                (
                    lambda nm:
                        (
                            lambda dty:
                                (
                                    lambda ty:
                                        (
                                            lambda tvs:
                                                (cons(None, ("Malformed let binder in " + ctx)) if (not symbolp(nm)) else (xan_err_cat("A let binder may not shadow a trait method or constrained generic: ", str(nm)) if ((xan_t9c_lc(nm) in xan_t9c_gt_mmap(gt)) or (xan_t9c_lc(nm) in xan_t9c_gt_gmap(gt))) else xan_t9c_rw_binds(tail(bs), cmap, gt, ctx, seq, ienv, itv, (
                                                    map_put(cenv, xan_t9c_lc(nm), ty)
                                                    if al_truthy(xan_t9c_env_type_p(ty, xan_t9c_gt_mts(gt)))
                                                    else map_del(cenv, xan_t9c_lc(nm))
                                                ), (map_put(ctv, xan_t9c_lc(nm), tvs) if (not (tvs is None)) else map_del(ctv, xan_t9c_lc(nm))), cons([head(b), iv], acc))))
                                        )(xan_t9c_tvs_of(nth(1, b), ut, gt))
                                )((dty if al_truthy(xan_t9c_env_type_p(dty, xan_t9c_gt_mts(gt))) else (None if (not (dty is None)) else xan_t9c_ftypeof(nth(1, b), ue, gt))))
                        )((
                                nth(1, head(b))
                                if (pairp(head(b)) and
                                    al_truthy(xan_proper_list_p(head(b))) and
                                    al_num_eq(xan_proper_list_len(head(b)), 2))
                                else None
                            ))
                )((
                        head(head(b))
                        if (pairp(head(b)) and al_truthy(xan_proper_list_p(head(b))) and symbolp(head(head(b))))
                        else head(b)
                    ))
            )

# Rewrite a let/let*/par-let form under the environment its own binders establish.
def xan_t9c_rw_let(e, env, tvenv, cmap, gt, ctx):
    return xan_let_ok(
        (br(xan_t9c_rw_binds(head(tail(e)), cmap, gt, ctx, al_eq(head(e), sym("let*")), env, tvenv, env, tvenv, None)))(),
        xan_let_ok(
            (bod(xan_t9c_rw_items(tail(tail(e)), al_at(br, 1), al_at(br, 2), cmap, gt, ctx, None)))(),
            cons(True, cons(head(e), cons(al_at(br, 0), bod)))
        )
    )

# Rewrite a `bind`/`mv-let` form, rejecting shadowed trait/generic names and updating binder environments.
def xan_t9c_rw_bind(e, env, tvenv, cmap, gt, ctx):
    ps = head(tail(e))
    prod = nth(2, e)
    return xan_let_ok(
        (_s(xan_t9c_check_shadow(xan_t9c_param_names(ps, None), gt, ctx)))(pr(xan_t9c_rw(prod, env, tvenv, cmap, gt, ctx))),
        (
            lambda vs:
                (
                    lambda nenv:
                        (
                            lambda ntv:
                                xan_let_ok(
                                    (bod(xan_t9c_rw_items(tail(tail(tail(e))), nenv, ntv, cmap, gt, ctx, None)))(),
                                    cons(True, cons(head(e), cons(ps, cons(pr, bod))))
                                )
                        )((
                                xan_t9c_tvs_bind_all(ps, xan_t9c_tvs_of(prod, tvenv, gt), xan_t9c_drop_params(ps, tvenv))
                                if (vs is None)
                                else xan_t9c_tvs_bind_vals(ps, vs, tvenv, xan_t9c_drop_params(ps, tvenv), gt)
                            ))
                )(xan_t9c_param_env(ps, env, xan_t9c_gt_mts(gt)))
        )((
                tail(prod)
                if (pairp(prod) and al_truthy(xan_proper_list_p(prod)) and al_eq(head(prod), sym("values")))
                else None
            ))
    )

# Rewrite a lambda, typing its parameters and shadowing any outer binder of the same name.
def xan_t9c_rw_lambda(e, env, tvenv, cmap, gt, ctx):
    return xan_let_ok(
        (_s(xan_t9c_check_shadow(xan_t9c_param_names(head(tail(e)), None), gt, ctx)))(tl(xan_t9c_rw_items(tail(tail(e)), xan_t9c_param_env(head(tail(e)), env, xan_t9c_gt_mts(gt)), xan_t9c_drop_params(head(tail(e)), tvenv), cmap, gt, ctx, None))),
        cons(True, cons(head(e), cons(head(tail(e)), tl)))
    )

# Rewrite each match clause body under an environment with the clause's pattern binders removed from the type
# environment and given the scrutinee's type-variable tags `stags` (`xan-t9c-tag-pat`).
def xan_t9c_rw_clauses(cs, stags, env, tvenv, cmap, gt, ctx, acc):
    if (cs is None):
        return cons(True, reverse(acc))
    else:
        c = head(cs)
        if (not (pairp(c) and al_truthy(xan_proper_list_p(c)))):
            return xan_t9c_rw_clauses(tail(cs), stags, env, tvenv, cmap, gt, ctx, cons(c, acc))
        else:
            return xan_let_ok(
                (_s(xan_t9c_check_shadow(xan_t9c_pat_syms(head(c), None), gt, ctx)))(bod(xan_t9c_rw_items(tail(c), xan_t9c_drop_pat(head(c), env), xan_t9c_tag_pat(head(c), stags, tvenv), cmap, gt, ctx, None))),
                xan_t9c_rw_clauses(tail(cs), stags, env, tvenv, cmap, gt, ctx, cons(cons(head(c), bod), acc))
            )

# Rewrite each case clause body, leaving every clause key untouched: a key is matched literally, never called.
def xan_t9c_rw_case_clauses(cs, env, tvenv, cmap, gt, ctx, acc):
    if (cs is None):
        return cons(True, reverse(acc))
    else:
        c = head(cs)
        if (not (pairp(c) and al_truthy(xan_proper_list_p(c)))):
            return xan_t9c_rw_case_clauses(tail(cs), env, tvenv, cmap, gt, ctx, cons(c, acc))
        else:
            return xan_let_ok(
                (bod(xan_t9c_rw_items(tail(c), env, tvenv, cmap, gt, ctx, None)))(),
                xan_t9c_rw_case_clauses(tail(cs), env, tvenv, cmap, gt, ctx, cons(cons(head(c), bod), acc))
            )

# Rewrite a case form; its clause keys are data, so rewriting one would silently change which branch matches.
def xan_t9c_rw_case(e, env, tvenv, cmap, gt, ctx):
    return xan_let_ok(
        (sc(xan_t9c_rw(head(tail(e)), env, tvenv, cmap, gt, ctx)))(cs(xan_t9c_rw_case_clauses(tail(tail(e)), env, tvenv, cmap, gt, ctx, None))),
        cons(True, cons(head(e), cons(sc, cs)))
    )

# Rewrite a match form, keeping its patterns verbatim; a `match` arm's binders carry the scrutinee's tags.
def xan_t9c_rw_match(e, env, tvenv, cmap, gt, ctx):
    return xan_let_ok(
        (sc(xan_t9c_rw(head(tail(e)), env, tvenv, cmap, gt, ctx)))(cs(xan_t9c_rw_clauses(tail(tail(e)), (xan_t9c_tvs_of(head(tail(e)), tvenv, gt) if al_eq(head(e), sym("match")) else None), env, tvenv, cmap, gt, ctx, None))),
        cons(True, cons(head(e), cons(sc, cs)))
    )

# Resolve a trait method call to its lowered impl function, failing closed on arity, constraint, and impl gaps.
def xan_t9c_rw_trait_call(e, env, tvenv, cmap, gt, ctx):
    m = head(e)
    mlc = xan_t9c_lc(head(e))
    trlc = xan_t9c_gt_mmap(gt).get(mlc)
    trec = xan_t9c_gt_traits(gt).get(trlc)
    mrec = xan_t9c_find_method(al_at(trec, 2), mlc)
    args = tail(e)
    if (not al_num_eq(xan_proper_list_len(args), xan_proper_list_len(al_at(mrec, 1)))):
        return xan_err_cat("Trait method call arity mismatch for ", (str(m) + (" in " + ctx)))
    elif (not al_truthy(xan_t9c_tvs_have_trait_p(xan_t9c_tvs_of(head(args), tvenv, gt), trlc, cmap))):
        return xan_err_cat("Unconstrained trait method call: ", (str(m) + (" in " + ctx)))
    else:
        rty = xan_t9c_typeof(head(args), env, gt)
        tvlc = xan_t9c_lc(al_at(trec, 1))
        if (rty is None):
            return xan_err_cat("Unconstrained trait method call (receiver type unknown): ", (str(m) + (" in " + ctx)))
        elif (not (xan_t9c_impl_key(trlc, xan_t9c_ty_key(rty)) in xan_t9c_gt_implset(gt))):
            return xan_err_cat("Missing impl for trait method call ", (str(m) + (" at type " + xan_t9c_ty_key(rty))))
        else:
            return xan_let_ok(
                (_r(xan_t9c_check_recv_args(al_at(mrec, 1), args, tvlc, rty, trlc, env, tvenv, cmap, gt, (str(m) + (" in " + ctx)))))(as_(xan_t9c_rw_items(args, env, tvenv, cmap, gt, ctx, None))),
                cons(True, cons(xan_t9c_impl_name(trlc, xan_t9c_ty_key(rty), mlc), as_))
            )

# Every argument at a parameter the trait declares at its own type variable is a receiver: each must carry
# the same modelled type and the same trait constraint, so one impl is selected for all of them exactly as
# the compiler's own check copy demands. Non-receiver parameters declaring a concrete (non-`any`) type reject
# arguments carrying a caller type variable.
def xan_t9c_check_recv_args(ps, args, tvlc, rty, trlc, env, tvenv, cmap, gt, what):
    if ((ps is None) or (args is None)):
        return cons(True, None)
    elif (not (symbolp(xan_t9c_param_type(head(ps))) and
        al_equal(xan_t9c_lc(xan_t9c_param_type(head(ps))), tvlc))):
        pty = xan_t9c_param_type(head(ps))
        arg_tvs = xan_t9c_tvs_of(head(args), tvenv, gt)
        if ((not (pty is None)) and (not (xan_t9c_ty_tvs(pty, [string_to_symbol(tvlc)], None) is None))):
            if (not al_truthy(xan_t9c_tvs_have_trait_p(arg_tvs, trlc, cmap))):
                return xan_err_cat("Unconstrained trait method call: ", what)
            else:
                return xan_t9c_check_recv_args(tail(ps), tail(args), tvlc, rty, trlc, env, tvenv, cmap, gt, what)
        elif ((not (pty is None)) and
            al_truthy((
                lambda epty:
                    (
                        al_bool((not al_truthy(xan_t9c_dynamic_ann_p(epty)))) and
                        (
                            al_bool((not (arg_tvs is None))) and
                            al_bool((not al_truthy(xan_t9c_arg_mixed_ok_p(epty, head(args), tvenv, gt))))
                        )
                    )
            )(xat9_expand_ann(pty, al_at(gt, 11), {})))):
            return xan_err_cat("Unconstrained trait method call (caller type variable at concrete parameter): ", what)
        else:
            return xan_t9c_check_recv_args(tail(ps), tail(args), tvlc, rty, trlc, env, tvenv, cmap, gt, what)
    elif (not al_truthy(xan_t9c_tvs_have_trait_p(xan_t9c_tvs_of(head(args), tvenv, gt), trlc, cmap))):
        return xan_err_cat("Unconstrained trait method call: ", what)
    elif (not al_truthy((
        lambda aty:
            (
                (al_bool((not (aty is None))) and al_equal(xan_t9c_ty_key(aty), xan_t9c_ty_key(rty))) or
                (al_bool((head(args) is None)) and al_equal(xan_t9c_ty_key(rty), "bool"))
            )
    )(xan_t9c_typeof(head(args), env, gt)))):
        return xan_err_cat("Inconsistent receiver types in trait method call ", what)
    else:
        return xan_t9c_check_recv_args(tail(ps), tail(args), tvlc, rty, trlc, env, tvenv, cmap, gt, what)

# Resolve a call to a constrained generic into the monomorphic instance its argument types select,
# after checking that any caller type variable passed in satisfies the callee's trait bounds.
def xan_t9c_rw_generic_call(e, env, tvenv, cmap, gt, ctx):
    g = xan_t9c_gt_gmap(gt).get(xan_t9c_lc(head(e)))
    return xan_let_ok(
        (sol(xan_t9c_solve(g, tail(e), env, gt)))(
            _ck(xan_t9c_check_gen_args(al_at(g, 5), tail(e), g, tvenv, cmap, gt, ctx)),
            as_(xan_t9c_rw_items(tail(e), env, tvenv, cmap, gt, ctx, None))
        ),
        cons(True, cons(xan_t9c_inst_name(al_at(g, 1), sol), as_))
    )

# Rewrite one expression, resolving every trait method call and constrained generic call to a monomorphic target.
def xan_t9c_rw(e, env, tvenv, cmap, gt, ctx):
    if (not pairp(e)):
        return xan_t9c_rw_atom(e, env, gt, ctx)
    elif (not al_truthy(xan_proper_list_p(e))):
        return cons(True, e)
    elif (not symbolp(head(e))):
        return xan_t9c_rw_items(e, env, tvenv, cmap, gt, ctx, None)
    elif (al_eq(head(e), sym("quote")) or
        al_eq(head(e), sym("__xa_vec_lit")) or
        al_eq(head(e), sym("__xan_float"))):
        return cons(True, e)
    elif ((al_eq(head(e), sym("let")) or al_eq(head(e), sym("let*")) or al_eq(head(e), sym("par-let"))) and
        (xan_proper_list_len(e) >= 3) and
        al_truthy(xan_proper_list_p(head(tail(e))))):
        return xan_t9c_rw_let(e, env, tvenv, cmap, gt, ctx)
    elif ((al_eq(head(e), sym("bind")) or al_eq(head(e), sym("mv-let"))) and
        (xan_proper_list_len(e) >= 4) and
        al_truthy(xan_proper_list_p(head(tail(e))))):
        return xan_t9c_rw_bind(e, env, tvenv, cmap, gt, ctx)
    elif (al_eq(head(e), sym("lambda")) and
        (xan_proper_list_len(e) >= 3) and
        al_truthy(xan_proper_list_p(head(tail(e))))):
        return xan_t9c_rw_lambda(e, env, tvenv, cmap, gt, ctx)
    elif ((al_eq(head(e), sym("match")) or al_eq(head(e), sym("recv-match"))) and
        (xan_proper_list_len(e) >= 2)):
        return xan_t9c_rw_match(e, env, tvenv, cmap, gt, ctx)
    elif (al_eq(head(e), sym("case")) and (xan_proper_list_len(e) >= 2)):
        return xan_t9c_rw_case(e, env, tvenv, cmap, gt, ctx)
    elif (xan_t9c_lc(head(e)) in xan_t9c_gt_mmap(gt)):
        return xan_t9c_rw_trait_call(e, env, tvenv, cmap, gt, ctx)
    elif (xan_t9c_lc(head(e)) in xan_t9c_gt_gmap(gt)):
        return xan_t9c_rw_generic_call(e, env, tvenv, cmap, gt, ctx)
    else:
        return xan_t9c_rw_items(e, env, tvenv, cmap, gt, ctx, None)

# Rewrite trait/generic calls inside inline parameter refinement predicates `(name ty pred)`.
def xan_t9c_rw_params(ps, env, tvenv, cmap, gt, ctx, acc):
    if (ps is None):
        return cons(True, reverse(acc))
    else:
        p = head(ps)
        if (pairp(p) and
            al_truthy(xan_proper_list_p(p)) and
            al_num_eq(xan_proper_list_len(p), 3) and
            symbolp(head(p))):
            return xan_let_ok(
                (pr(xan_t9c_rw(nth(2, p), env, tvenv, cmap, gt, ctx)))(),
                xan_t9c_rw_params(tail(ps), env, tvenv, cmap, gt, ctx, cons([head(p), nth(1, p), pr], acc))
            )
        else:
            return xan_t9c_rw_params(tail(ps), env, tvenv, cmap, gt, ctx, cons(p, acc))

# Rewrite a def's contract/body forms, binding `result` to the return type only inside `ensures` clauses.
def xan_t9c_rw_def_body(es, env, tvenv, cmap, gt, ctx, ret_ty, ret_tvs, acc):
    if (es is None):
        return cons(True, reverse(acc))
    else:
        e = head(es)
        is_ens = (
            (
                (symbolp(head(e)) and al_equal(xan_t9c_lc(head(e)), "ensures"))
                if al_truthy(xan_proper_list_p(e))
                else None
            )
            if pairp(e)
            else None
        )
        e_env = (
            map_put(env, "result", ret_ty)
            if (al_truthy(is_ens) and al_truthy(xan_t9c_env_type_p(ret_ty, xan_t9c_gt_mts(gt))))
            else env
        )
        e_tv = (
            map_put(tvenv, "result", ret_tvs)
            if (al_truthy(is_ens) and (not (ret_tvs is None)))
            else tvenv
        )
        return xan_let_ok(
            (r(xan_t9c_rw(e, e_env, e_tv, cmap, gt, ctx)))(),
            xan_t9c_rw_def_body(tail(es), env, tvenv, cmap, gt, ctx, ret_ty, ret_tvs, cons(r, acc))
        )

# Rewrite a def tail starting after params: preserve `-> RetType` (rewriting inline refinement preds with `result`),
# preserve any capability annotation, and rewrite contracts and body forms.
def xan_t9c_rw_tail(tl, env, tvenv, cmap, gt, ctx, ret_tvs):
    has_ret = ((pairp(tail(tl)) if al_truthy(xan_arrow_sym_p(head(tl))) else None) if pairp(tl) else None)
    rt = (head(tail(tl)) if al_truthy(has_ret) else None)
    mts = xan_t9c_gt_mts(gt)
    is_ref = (xan_t9c_ret_ref_p(rt, None, mts) if al_truthy(has_ret) else None)
    rbase = (xan_t9c_ret_base(rt, None, mts) if al_truthy(has_ret) else None)
    rest1 = (tail(tail(tl)) if al_truthy(has_ret) else tl)
    r_env = (map_put(env, "result", rbase) if al_truthy(xan_t9c_env_type_p(rbase, mts)) else env)
    r_tv = (map_put(tvenv, "result", ret_tvs) if (not (ret_tvs is None)) else tvenv)
    return xan_let_ok(
        (rt2(
            (
                xan_let_ok(
                    (pr(xan_t9c_rw(head(tail(rt)), r_env, r_tv, cmap, gt, ctx)))(),
                    cons(True, [head(rt), pr])
                )
                if al_truthy(is_ref)
                else cons(True, rt)
            )
        ))(bd(xan_t9c_rw_def_body(rest1, env, tvenv, cmap, gt, ctx, rbase, ret_tvs, None))),
        cons(True, (cons(head(tl), cons(rt2, bd)) if al_truthy(has_ret) else bd))
    )

# Emit the lowered functions of one impl block in the order its trait declares them, carrying the trait's
# contracts ahead of the impl's own so every obligation of the trait is proved at the concrete type.
def xan_t9c_emit_impl(ms, trlc, tylc, implmeth, gt, acc):
    if (ms is None):
        return cons(True, reverse(acc))
    else:
        r = implmeth.get(xan_t9c_meth_key(trlc, tylc, xan_t9c_lc(al_at(head(ms), 0))))
        nm = al_at(r, 5)
        env = xan_t9c_param_env(al_at(r, 1), {}, xan_t9c_gt_mts(gt))
        ctx = ("impl method " + str(nm))
        return xan_let_ok(
            (_s(xan_t9c_check_shadow(xan_t9c_param_names(al_at(r, 1), None), gt, ctx)))(
                cs(xan_t9c_rw_def_body(al_at(r, 3), env, {}, {}, gt, ctx, al_at(r, 2), None, None)),
                bd(xan_t9c_rw_items(al_at(r, 4), env, {}, {}, gt, ctx, None))
            ),
            xan_t9c_emit_impl(tail(ms), trlc, tylc, implmeth, gt, cons(
                cons(
                    sym("def"),
                    cons(nm, cons(al_at(r, 1), cons(sym("->"), cons(al_at(r, 2), xan_append_fast(cs, bd)))))
                ),
                acc
            ))
        )

# Emit one monomorphic instance of a constrained generic at a concrete type tuple.
def xan_t9c_emit_inst(g, tys, gt):
    tymap = xan_t9c_bind_tymap(al_at(g, 2), tys, {})
    nm = xan_t9c_inst_name(al_at(g, 1), tys)
    ps0 = xan_t9c_subst_params(al_at(g, 5), tymap, None, xan_t9c_gt_mts(gt))
    env = xan_t9c_param_env(ps0, {}, xan_t9c_gt_mts(gt))
    tvenv = xan_t9c_param_tvenv(al_at(g, 5), al_at(g, 2), {})
    cmap = xan_t9c_cmap(al_at(g, 2), al_at(g, 3), {})
    gret = xan_t9c_gret(g, xan_t9c_gt_mts(gt))
    ret_tvs = xan_t9c_ty_tvs(gret, al_at(g, 2), None)
    ctx = ("constrained generic instance " + str(nm))
    return xan_let_ok(
        (_s(xan_t9c_check_shadow(xan_t9c_param_names(ps0, None), gt, ctx)))(
            ps(xan_t9c_rw_params(ps0, env, tvenv, cmap, gt, ctx, None)),
            tl(xan_t9c_rw_tail(xan_t9c_subst_tail(al_at(g, 6), tymap, al_at(g, 2), xan_t9c_gt_mts(gt)), env, tvenv, cmap, gt, ctx, ret_tvs))
        ),
        cons(
            True,
            cons(al_at(g, 0), cons((nm if (al_at(g, 4) is None) else cons(nm, al_at(g, 4))), cons(ps, tl)))
        )
    )

# Emit every instance a constrained generic needs, one per concrete type tuple of its constraints.
def xan_t9c_emit_insts(g, tuples, gt, acc):
    if (tuples is None):
        return cons(True, reverse(acc))
    else:
        return xan_let_ok(
            (i(xan_t9c_emit_inst(g, head(tuples), gt)))(),
            xan_t9c_emit_insts(g, tail(tuples), gt, cons(i, acc))
        )

# Rewrite an ordinary def in place so its parameter refinements, contracts, and body call lowered targets.
def xan_t9c_emit_def(f, gt0):
    gt = xan_t9c_mask_gt(gt0, head(tail(f)))
    ctx = ("function " + str(xan_t9c_hdr_name(head(tail(f)))))
    env = xan_t9c_param_env(nth(2, f), {}, xan_t9c_gt_mts(gt))
    return xan_let_ok(
        (_s(xan_t9c_check_shadow(xan_t9c_param_names(nth(2, f), None), gt, ctx)))(
            ps(xan_t9c_rw_params(nth(2, f), env, {}, {}, gt, ctx, None)),
            tl(xan_t9c_rw_tail(tail(tail(tail(f))), env, {}, {}, gt, ctx, None))
        ),
        cons(True, cons(head(f), cons(head(tail(f)), cons(ps, tl))))
    )

# Remove one definition's own type parameter names from the modelled-type set.
def xan_t9c_mask_mts(names, mts):
    if (not pairp(names)):
        return mts
    elif al_truthy(xan_name_sym_p(head(names))):
        return xan_t9c_mask_mts(tail(names), map_del(mts, xan_t9c_lc(head(names))))
    elif (pairp(head(names)) and symbolp(head(head(names))) and (not (head(head(names)) is None))):
        return xan_t9c_mask_mts(tail(names), map_del(mts, xan_t9c_lc(head(head(names)))))
    else:
        return xan_t9c_mask_mts(tail(names), mts)

# Table of one definition: inside a parameterized def its own type variables shadow any declared type of
# the same name, so `(def (id a) ((x a)) -> a x)` never reads `a` as a declared struct and selects its impl.
def xan_t9c_mask_gt(gt, hdr):
    if (not (pairp(hdr) and al_truthy(xan_proper_list_p(hdr)) and pairp(tail(hdr)))):
        return gt
    else:
        return [
            al_at(gt, 0),
            al_at(gt, 1),
            al_at(gt, 2),
            al_at(gt, 3),
            al_at(gt, 4),
            al_at(gt, 5),
            al_at(gt, 6),
            al_at(gt, 7),
            xan_t9c_mask_mts(tail(hdr), xan_t9c_gt_mts(gt)),
            al_at(gt, 9),
            al_at(gt, 10),
            al_at(gt, 11)
        ]

# Rewrite one top-level form at a time, replacing trait and impl blocks and constrained generics with lowerings.
def xan_t9c_emit_loop(forms, gt, acc):
    if (forms is None):
        return cons(True, reverse(acc))
    else:
        f = head(forms)
        if (not (pairp(f) and al_truthy(xan_proper_list_p(f)) and symbolp(head(f)))):
            return xan_t9c_emit_loop(tail(forms), gt, cons(f, acc))
        elif al_eq(head(f), sym("trait")):
            return xan_t9c_emit_loop(tail(forms), gt, acc)
        elif (al_eq(head(f), sym("impl")) and al_truthy(xan_t9c_pimpl_form_p(f))):
            return xan_t9c_emit_loop(tail(forms), gt, acc)
        elif al_eq(head(f), sym("impl")):
            trlc = xan_t9c_lc(head(head(tail(f))))
            tylc = xan_t9c_ty_key(nth(1, head(tail(f))))
            trec = xan_t9c_gt_traits(gt).get(trlc)
            return xan_let_ok(
                (ds(xan_t9c_emit_impl(al_at(trec, 2), trlc, tylc, xan_t9c_gt_implmeth(gt), gt, None)))(),
                xan_t9c_emit_loop(tail(forms), gt, xan_rev_append(ds, acc))
            )
        elif (al_truthy(xan_def_head_p(head(f))) and
            (xan_proper_list_len(f) >= 4) and
            al_truthy(xan_t9c_constrained_hdr_p(head(tail(f))))):
            g = xan_t9c_gt_gmap(gt).get(xan_t9c_lc(xan_t9c_hdr_name(head(tail(f)))))
            return xan_let_ok(
                (_raw(xan_t9c_check_generic_raw(g, gt)))(is_(xan_t9c_emit_insts(g, xan_t9c_gt_imap(gt).get(xan_t9c_lc(al_at(g, 1))), gt, None))),
                xan_t9c_emit_loop(tail(forms), gt, xan_rev_append(is_, acc))
            )
        elif (al_truthy(xan_def_head_p(head(f))) and
            (xan_proper_list_len(f) >= 4) and
            al_truthy(xan_proper_list_p(nth(2, f)))):
            return xan_let_ok((nf(xan_t9c_emit_def(f, gt)))(), xan_t9c_emit_loop(tail(forms), gt, cons(nf, acc)))
        else:
            return xan_t9c_emit_loop(tail(forms), gt, cons(f, acc))

# Seed the return-type table from the program's plain defs, keeping every readable declared return type.
def xan_t9c_rmap_defs(keys, defret, rmap):
    if (keys is None):
        return rmap
    else:
        v = defret.get(head(keys))
        return xan_t9c_rmap_defs(tail(keys), defret, map_put(rmap, head(keys), (v if al_truthy(xan_t9c_type_expr_p(v)) else None)))

# Index the lowered impl functions with their concrete return types, so callers infer through a trait call.
def xan_t9c_rmap_impls(keys, implmeth, rmap):
    if (keys is None):
        return rmap
    else:
        r = implmeth.get(head(keys))
        return xan_t9c_rmap_impls(tail(keys), implmeth, map_put(rmap, xan_t9c_lc(al_at(r, 5)), (al_at(r, 2) if al_truthy(xan_t9c_type_expr_p(al_at(r, 2))) else None)))

# Index every monomorphic instance with its substituted return type.
def xan_t9c_rmap_insts(g, tuples, rmap, mts):
    if (tuples is None):
        return rmap
    else:
        rt = xan_t9c_subst_ty(xan_t9c_gret(g, mts), xan_t9c_bind_tymap(al_at(g, 2), head(tuples), {}))
        return xan_t9c_rmap_insts(g, tail(tuples), map_put(rmap, xan_t9c_lc(xan_t9c_inst_name(al_at(g, 1), head(tuples))), (rt if al_truthy(xan_t9c_type_expr_p(rt)) else None)), mts)

# Build the instance table of every constrained generic, bounding how many instances one program may demand.
def xan_t9c_build_imap(gkeys, gmap, impltypes, imap, rmap, total, mts):
    if (gkeys is None):
        return cons(True, cons(imap, rmap))
    else:
        g = gmap.get(head(gkeys))
        return xan_let_ok(
            (_c(xan_t9c_check_constraints(al_at(g, 3), impltypes, al_at(g, 1))))(),
            (
                cons(None, "Too many monomorphic instances of constrained generics (limit 64)")
                if (xan_t9c_tuple_count(al_at(g, 3), impltypes, 1, 64) > 64)
                else (
                    lambda tuples:
                        (
                            lambda n:
                                (
                                    cons(None, "Too many monomorphic instances of constrained generics (limit 64)")
                                    if (n > 64)
                                    else xan_t9c_build_imap(tail(gkeys), gmap, impltypes, map_put(imap, head(gkeys), tuples), xan_t9c_rmap_insts(g, tuples, rmap, mts), n, mts)
                                )
                        )(al_wrap((total + xan_proper_list_len(tuples))))
                )(xan_t9c_tuples(al_at(g, 3), impltypes))
            )
        )

# Size of one generic's instance product, saturating at `cap` so a huge count is reported, never built.
def xan_t9c_tuple_count(trs, impltypes, acc, cap):
    if (trs is None):
        return acc
    elif (acc > cap):
        return acc
    else:
        return xan_t9c_tuple_count(tail(trs), impltypes, al_wrap((acc * xan_proper_list_len(xan_t9c_intersect_types(head(trs), impltypes)))), cap)

# Stable partition putting every trait declaration ahead of the rest of the program. Module flattening
# hoists whole modules above the top level, so without this a module's impl or constrained generic could be
# collected before the top-level trait it names. Traits keep their order among themselves, so a `:super`
# still has to name a trait declared before it.
def xan_t9c_traits_first(forms):
    return xan_append_fast(xan_t9c_pick_traits(forms, True, None), xan_t9c_pick_traits(forms, None, None))

# One side of the trait partition: `want` selects the trait declarations, its negation everything else.
def xan_t9c_pick_traits(forms, want, acc):
    if (forms is None):
        return reverse(acc)
    else:
        is_tr = (
            (
                (symbolp(head(head(forms))) and al_eq(head(head(forms)), sym("trait")))
                if al_truthy(xan_proper_list_p(head(forms)))
                else None
            )
            if pairp(head(forms))
            else None
        )
        return xan_t9c_pick_traits(tail(forms), want, (
            cons(head(forms), acc)
            if ((al_truthy(want) and al_truthy(is_tr)) or ((want is None) and (not al_truthy(is_tr))))
            else acc
        ))

# Desugar Wave-T9C traits, impls, and constrained generics into ordinary verifiable functions, or fail closed.
# It runs after module flattening and thread expansion, so every trait, impl, method and constrained generic
# it sees already carries its module-qualified name and every threaded receiver is explicit. `nts` holds the newtypes
# over a modelled scalar, which carry impls on their own nominal key.
def xan_t9c_desugar(forms0, nts):
    if (not al_truthy(xan_t9c_present_p(forms0))):
        return cons(True, forms0)
    else:
        return xan_let_ok(
            (forms1(cons(True, forms0)))(),
            (
                lambda forms:
                    (
                        lambda bad:
                            (
                                xan_err_cat("Reserved Wave-T9C name is not allowed in source: ", bad)
                                if (not (bad is None))
                                else (
                                    lambda mts, sops:
                                        xan_let_ok(
                                            (c(xan_t9c_collect_loop(forms, {}, {}, {}, {}, {}, {}, {}, {}, mts)))(),
                                            (
                                                lambda traits, mmap, gmap, defret, smap:
                                                    xan_let_ok(
                                                        (pis(xan_t9c_collect_pimpls(forms, traits, None)))(
                                                            _po(xan_t9c_check_pimpl_overlap(pis, {})),
                                                            pst(xan_t9c_pimpl_fix(pis, xan_t9c_collect_demand([forms], None), traits, [al_at(c, 2), al_at(c, 3), al_at(c, 4), 0, None, None, {}], mts, xan_t9c_pimpl_depth_cap()))
                                                        ),
                                                        (
                                                            lambda implset, implmeth, impltypes, geninsts:
                                                                xan_let_ok(
                                                                    (_c1(xan_t9c_check_name_clashes(map_keys(mmap), defret, "Trait method")))(
                                                                        _c2(xan_t9c_check_name_clashes(map_keys(gmap), defret, "Constrained generic")),
                                                                        _c3(xan_t9c_check_name_clashes(map_keys(mmap), gmap, "Trait method")),
                                                                        _c4(xan_t9c_check_super_impls(map_keys(traits), traits, impltypes, implset)),
                                                                        im(xan_t9c_build_imap(map_keys(gmap), gmap, impltypes, {}, xan_t9c_rmap_sops(map_keys(sops), sops, xan_t9c_rmap_impls(map_keys(implmeth), implmeth, xan_t9c_rmap_defs(map_keys(defret), defret, {}))), 0, mts))
                                                                    ),
                                                                    (
                                                                        lambda tsigs:
                                                                            (
                                                                                lambda aerr:
                                                                                    (
                                                                                        cons(None, aerr)
                                                                                        if al_truthy(aerr)
                                                                                        else (
                                                                                            lambda gt:
                                                                                                xan_let_ok(
                                                                                                    (main(xan_t9c_emit_loop(forms, gt, None)))(gen(xan_t9c_emit_geninsts(geninsts, gt, None))),
                                                                                                    cons(True, xan_append_fast(gen, main))
                                                                                                )
                                                                                        )([
                                                                                                traits,
                                                                                                mmap,
                                                                                                implset,
                                                                                                implmeth,
                                                                                                impltypes,
                                                                                                gmap,
                                                                                                tail(im),
                                                                                                head(im),
                                                                                                mts,
                                                                                                smap,
                                                                                                xan_t9c_pmap(forms, {}),
                                                                                                tsigs
                                                                                            ])
                                                                                    )
                                                                            )(xat9_alias_error(tsigs))
                                                                    )(xat9_signatures(forms, {}))
                                                                )
                                                        )(al_at(pst, 0), al_at(pst, 1), al_at(pst, 2), reverse(al_at(pst, 5)))
                                                    )
                                            )(al_at(c, 0), al_at(c, 1), al_at(c, 5), al_at(c, 6), al_at(c, 7))
                                        )
                                )(xan_t9c_mts(forms, nts), xan_t9c_sops(forms, {}))
                            )
                    )(xan_t9c_scan_reserved([forms]))
            )(xan_t9c_traits_first(xan_norm_struct_forms(forms1, None)))
        )

# Carry the result types of the operations a struct or data declaration generates into the return-type
# table, never over a type a definition of the same name already supplied.
def xan_t9c_rmap_sops(keys, sops, rmap):
    if (keys is None):
        return rmap
    else:
        return xan_t9c_rmap_sops(tail(keys), sops, (
            map_put(rmap, head(keys), sops.get(head(keys)))
            if (al_map_get_or(rmap, head(keys), None) is None)
            else rmap
        ))

# Prepare & audit parsed AST forms -> (cons t (vec smap dmap vmap defuns fnmap laws tsigs cg sopmap recursion tmap norm-amap allowed effects)) | (cons nil err)
def xan_prepare_forms(raw_forms0):
    return xan_let_ok(rf(xan_t21_refine_desugar(raw_forms0))(), xan_prepare_forms_1(rf))

# Prepare & audit forms after the Wave-T21 refinement front end (see `xan-prepare-forms`).
def xan_prepare_forms_1(raw_forms0):
    struct_forms = xan_norm_struct_forms(raw_forms0, None)
    nts = xan_t21a_nominal_scalars(struct_forms)
    return xan_let_ok(
        t21af(xan_t21a_desugar(struct_forms))(
            t18f(xan_t18a_desugar(t21af)),
            nforms((xan_mnorm_eval(t18f, None) if al_truthy(xan_mnorm_needed_p(t18f, None)) else cons(True, t18f))),
            flat(xan_flatten_modules(nforms)),
            threaded(xan_expand_thread_forms(flat)),
            t21f(
                (
                    xan_t21_dyn_desugar(threaded, nforms, xan_t18b_compute_reach(threaded), nts)
                    if al_truthy(xat21_has_dyn_p([threaded]))
                    else cons(True, threaded)
                )
            ),
            t18bf(xan_t18b_desugar(t21f)),
            t15f(xan_t15_desugar(t18bf)),
            forms(xan_t9c_desugar(t15f, nts)),
            tav(xan_collect_type_arities(forms, {}, {}, None, {})),
            rr(xan_t12_collect_refines(al_at(tav, 2), al_at(tav, 0), al_at(tav, 1), {})),
            rawmap(xan_t12_inherit_refines(al_at(tav, 2), xan_t12_max_ref_depth(), tail(rr), head(rr))),
            _ar(xan_t12_check_alias_refines(al_at(tav, 2), tail(rr), rawmap)),
            namap0(xan_validate_and_norm_aliases(al_at(tav, 2), al_at(tav, 0), tail(rr))),
            norm_amap(xan_t12_attach_refines(al_at(tav, 2), rawmap, namap0, {})),
            dv(xan_collect_decls(forms, al_at(tav, 0), norm_amap, {}, None, {}, {}, None, {}, None, {}, {}, {}))
        ),
        (
            lambda tmap:
                (
                    lambda smap:
                        (
                            lambda snames:
                                (
                                    lambda dmap:
                                        (
                                            lambda vmap:
                                                (
                                                    lambda defuns:
                                                        (
                                                            lambda fnmap:
                                                                (
                                                                    lambda laws:
                                                                        (
                                                                            lambda effects:
                                                                                (
                                                                                    lambda allowed:
                                                                                        xan_let_ok(
                                                                                            (_a1(xan_audit_all_defuns(defuns, allowed, effects, dmap, smap, vmap, tmap, norm_amap)))(_a2(xan_audit_all_laws(laws, allowed, effects, dmap, smap, vmap, {}, tmap, norm_amap))),
                                                                                            (
                                                                                                lambda cg:
                                                                                                    (
                                                                                                        lambda recursion:
                                                                                                            xan_let_ok(
                                                                                                                (tsigs(xan_build_tsigs(defuns, smap, dmap, recursion, {})))(),
                                                                                                                cons(
                                                                                                                    True,
                                                                                                                    [
                                                                                                                        smap,
                                                                                                                        dmap,
                                                                                                                        vmap,
                                                                                                                        defuns,
                                                                                                                        fnmap,
                                                                                                                        laws,
                                                                                                                        tsigs,
                                                                                                                        cg,
                                                                                                                        xan_build_sopmap(snames, smap, {}),
                                                                                                                        recursion,
                                                                                                                        tmap,
                                                                                                                        norm_amap,
                                                                                                                        allowed,
                                                                                                                        effects
                                                                                                                    ]
                                                                                                                )
                                                                                                            )
                                                                                                    )(xan_cg_scan_typed(defuns, cg, {}))
                                                                                            )(xan_build_cg(defuns, fnmap, {}))
                                                                                        )
                                                                                )(al_at(dv, 8))
                                                                        )(al_at(dv, 7))
                                                                )(al_at(dv, 6))
                                                        )(al_at(dv, 5))
                                                )(al_at(dv, 4))
                                        )(al_at(dv, 3))
                                )(al_at(dv, 2))
                        )(al_at(dv, 1))
                )(al_at(dv, 0))
        )(al_at(tav, 0))
    )

# Master Verification Entrypoint for parsed AST forms
# Returns (cons t (vec defun-cnt spec-cnt law-cnt vc-cnt cert-cnt)) | (cons nil err-msg)
def xan_verify_forms(raw_forms):
    return xan_let_ok(
        p(xan_prepare_forms(raw_forms))(),
        (
            lambda smap, dmap, vmap, defuns, fnmap, laws, tsigs, cg, sopmap, tmap, norm_amap:
                xan_let_ok(
                    (_cv(xan_t12_check_call_vlens(defuns, fnmap)))(
                        _ec(xan_t12_check_eff_ctors_in(defuns, sopmap, vmap, smap, dmap, tsigs)),
                        vd(
                            xan_verify_all_defuns(
                                defuns,
                                smap,
                                dmap,
                                vmap,
                                fnmap,
                                tsigs,
                                cg,
                                sopmap,
                                al_at(p, 9),
                                tmap,
                                norm_amap,
                                0,
                                0,
                                0
                            )
                        ),
                        vl(xan_verify_all_laws(laws, smap, dmap, vmap, fnmap, tsigs, cg, sopmap, tmap, norm_amap, 0, 0, 0))
                    ),
                    cons(
                        True,
                        [
                            xan_proper_list_len(defuns),
                            al_at(vd, 0),
                            al_at(vl, 0),
                            al_wrap((al_at(vd, 1) + al_at(vl, 1))),
                            al_wrap((al_at(vd, 2) + al_at(vl, 2)))
                        ]
                    )
                )
        )(al_at(p, 0), al_at(p, 1), al_at(p, 2), al_at(p, 3), al_at(p, 4), al_at(p, 5), al_at(p, 6), al_at(p, 7), al_at(p, 8), al_at(p, 10), al_at(p, 11))
    )

# Parse an Alien source string with pure try-parse-lisp (failing closed on floats) and run full verification.
def xan_verify_source(src: str) -> XanRespair:
    return xan_let_ok(forms(xan_parse_lisp(src))(), xan_verify_forms(xan_t18c_erase_forms(forms, None)))

