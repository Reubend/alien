# [Alien pure view (python) | 259 fns, 0 structs | 3 effectful]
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

# Caps the monomorphization chain so mutually instantiating constrained generics fail closed instead of
# specializing forever.
def xa_tr_depth_cap():
    return 16

# Tests whether a character code is ASCII lowercase or a digit, the bytes a z-encoded component keeps verbatim
# (`z` itself excepted, which `xa-tr-zenc-loop` doubles).
def xa_tr_mangle_ok_p(c):
    return ((al_bool((c >= 97)) and al_bool((c <= 122))) or (al_bool((c >= 48)) and al_bool((c <= 57))))

# Lowercase hex digit of one nibble, the alphabet of the `z<hh>` byte escape.
def xa_tr_hex_digit(v):
    return al_sub("0123456789abcdef", v, (v + 1))

# Z-encodes a lowercased component byte by byte: `z` doubles to `zz`, `[a-y0-9]` is kept and any other byte
# becomes `z` plus its two hex digits. Decoding is left to right and unambiguous (a `z` is followed by `z` or by
# a hex digit), and the result never contains `_`, the separator of every generated name.
def xa_tr_zenc_loop(s, i, n, acc):
    if (i >= n):
        return acc
    else:
        c = al_at(s, i)
        return xa_tr_zenc_loop(s, (i + 1), n, (acc + ("zz" if al_equal(c, 122) else (al_sub(s, i, (i + 1)) if al_truthy(xa_tr_mangle_ok_p(c)) else ("z" + (xa_tr_hex_digit(al_div(c, 16)) + xa_tr_hex_digit((c - (16 * al_div(c, 16))))))))))

# Lowercases a trait, type or method name and z-encodes it into one component of a generated name.
def xa_tr_zenc(s):
    low = string_downcase(s)
    return xa_tr_zenc_loop(low, 0, al_len(low), "")

# Value of one lowercase hex digit of a `z<hh>` escape, or -1 for any other byte.
def xa_tr_hex_val(c):
    if ((c >= 48) and (c <= 57)):
        return (c - 48)
    elif ((c >= 97) and (c <= 102)):
        return (c - 87)
    else:
        return -1

# Decodes one z-encoded component left to right, the inverse of `xa-tr-zenc-loop` (`zz` is `z`, `z<hh>` the byte
# with those hex digits, any other byte itself); nil when the component is not a well-formed encoding.
def xa_tr_zdec_loop(s, i, n, acc):
    if (i >= n):
        return acc
    elif (not al_equal(al_at(s, i), 122)):
        return xa_tr_zdec_loop(s, (i + 1), n, (acc + al_sub(s, i, (i + 1))))
    elif (((i + 1) < n) and al_equal(al_at(s, (i + 1)), 122)):
        return xa_tr_zdec_loop(s, (i + 2), n, (acc + "z"))
    elif ((i + 2) >= n):
        return None
    else:
        hi = xa_tr_hex_val(al_at(s, (i + 1)))
        lo = xa_tr_hex_val(al_at(s, (i + 2)))
        if ((hi < 0) or (lo < 0)):
            return None
        else:
            return xa_tr_zdec_loop(s, (i + 3), n, (acc + bytes_byte(((hi * 16) + lo))))

# Returns the trait-name start offset in an impl helper (`__xat_impl_` -> 11) or parameterized-impl template
# (`__xat_bimpl_` -> 12), or 0 for any other symbol name.
def xa_tr_helper_trait_off(nm):
    if ((al_len(nm) > 11) and
        al_equal(al_at(nm, 0), 95) and
        al_equal(al_at(nm, 4), 116) and
        al_equal(al_sub(nm, 0, 11), "__xat_impl_")):
        return 11
    elif ((al_len(nm) > 12) and
        al_equal(al_at(nm, 0), 95) and
        al_equal(al_at(nm, 4), 116) and
        al_equal(al_sub(nm, 0, 12), "__xat_bimpl_")):
        return 12
    else:
        return 0

# Trait an impl helper `__xat_impl_<trait>_<type>_<method>` or parameterized-impl template
# `__xat_bimpl_<trait>_<ctor>_<method>` implements a method of, decoded from the first component (`mz2ford` -> `m/ord`),
# or nil for any other name. Module privacy checks a helper reference as this trait (`xa-mod-priv-fail`).
def xa_tr_helper_trait(nm):
    off = xa_tr_helper_trait_off(nm)
    if al_num_eq(off, 0):
        return None
    else:
        e = string_find(nm, "_", off)
        if (e <= off):
            return None
        else:
            return xa_tr_zdec_loop(al_sub(nm, off, e), 0, (e - off), "")

# Base name of a possibly module-qualified lowercase name: everything after the last `/`, the name itself when
# it carries no module prefix.
def xa_tr_base_name(nm):
    sl = xa_mod_last_slash(nm, 0, -1)
    if (sl < 0):
        return nm
    else:
        return al_sub(nm, (sl + 1), al_len(nm))

# Module a qualified lowercase name belongs to, or nil for an unqualified one.
def xa_tr_name_mod(nm):
    sl = xa_mod_last_slash(nm, 0, -1)
    if (sl <= 0):
        return None
    else:
        return al_sub(nm, 0, sl)

# Tests whether a declared trait or trait-method name is a plain name, or the `mod/name` form module flattening
# gives a declaration written inside `(module ...)`: one `/`, a valid module name before it and a non-empty base
# name after it. User source can spell neither (`xa-mod-rw-mem-name` rejects a `/` in a declared name), so this
# keeps a forged qualified name out of the trait table.
def xa_tr_qual_name_ok_p(nm):
    sl = xa_mod_last_slash(nm, 0, -1)
    if al_equal(al_len(nm), 0):
        return None
    elif (sl < 0):
        return True
    elif (al_equal(sl, 0) or al_equal(sl, (al_len(nm) - 1))):
        return None
    elif (string_find(al_sub(nm, 0, sl), "/", 0) >= 0):
        return None
    else:
        return xa_mod_valid_name_p(al_sub(nm, 0, sl))

# Builds the impl helper name `__xat_impl_<trait>_<type>_<method>` of the shared naming contract from an
# already-mangled type component, which is one z-encoded name for a named target and the `_`-joined components
# of the constructor and its arguments for a structured one (`list_i64`).
def xa_tr_impl_name_c(tr, comp, m):
    return ("__xat_impl_" + (xa_tr_zenc(tr) + ("_" + (comp + ("_" + xa_tr_zenc(xa_tr_base_name(m)))))))

# Builds the impl helper name `__xat_impl_<trait>_<type>_<method>` of the shared naming contract. The method
# component is the trait's own base name: a trait declared inside `(module m ...)` names its methods `m/cmp`
# and an impl written inside another module defines them under its own prefix, while both describe the one
# method `cmp` of the one trait `m/Ord`, whose qualified name already keeps the helper apart from every other
# trait's.
def xa_tr_impl_name(tr, ty, m):
    return xa_tr_impl_name_c(tr, xa_tr_zenc(ty), m)

# Name of the template definition one method of a parameterized impl lowers to. The template is an ordinary
# constrained generic over the impl's own type parameters, from which Pass B monomorphizes the
# `__xat_impl_<trait>_<target>_<method>` helper of each concrete target type it is asked for.
def xa_tr_bimpl_name(tr, hcomp, m):
    return ("__xat_bimpl_" + (xa_tr_zenc(tr) + ("_" + (hcomp + ("_" + xa_tr_zenc(xa_tr_base_name(m)))))))

# Tests whether a lowered name is a parameterized impl's method template. Pass B registers one as a
# constrained generic even when the impl constrains none of its type parameters, so an unconstrained blanket
# impl is monomorphized through the same worklist as a constrained one.
def xa_tr_bimpl_name_p(nm):
    return (
        al_bool((not (nm is None))) and
        (al_bool((al_len(nm) > 12)) and al_equal(al_sub(nm, 0, 12), "__xat_bimpl_"))
    )

# Appends one `_<component>` per concrete type argument of a monomorphized instance.
def xa_tr_spec_sfx(comps, acc):
    if (comps is None):
        return acc
    else:
        return xa_tr_spec_sfx(tail(comps), (acc + ("_" + head(comps))))

# Builds the specialization name `<fn>__xat_<type>...` of the shared naming contract from the mangled
# components of its concrete type arguments.
def xa_tr_spec_name(fn, comps):
    return (string_downcase(fn) + ("__xat" + xa_tr_spec_sfx(comps, "")))

# Builds the name `<fn>__xat__chk` of a template's abstract check copy. Its empty first type component sets it
# apart from every specialization, whose components are never empty.
def xa_tr_chk_name(fn):
    return (string_downcase(fn) + "__xat__chk")

# Primitive types a trait may be implemented for, alongside named struct and ADT types. `int` and `num` are the
# long-form spellings of the numeric builtins: an impl may target either, and a trait method signature or a
# specialization may name either. Each keys as itself, so `int` and `i64` never share one impl.
def xa_tr_prim_type_p(s):
    return xa_str_in(s, "i64", "f64", "str", "sym", "bool", "int", "num")

# Tests whether a type expression is a `(struct X)` reference, the spelling the alias expander gives a bare struct
# or ADT name inside an alias body.
def xa_tr_struct_ref_p(ty):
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

# Returns the lowercase name of a named type expression (a `(struct X)` reference names `x`), or nil for compound
# and non-type shapes.
def xa_tr_tyname(ty):
    if (ty is None):
        return None
    elif symbolp(ty):
        return string_downcase(str(ty))
    elif al_truthy(xa_tr_struct_ref_p(ty)):
        return string_downcase(str(head(tail(ty))))
    else:
        return None

# Renders a type expression for an error message or for structural type comparison.
def xa_tr_ty_show(ty):
    if (ty is None):
        return "?"
    elif symbolp(ty):
        return str(ty)
    elif stringp(ty):
        return ty
    else:
        return format_sexp(ty)

# Case-insensitive structural key of a type expression, the comparison used by every signature check. A
# `(struct X)` reference left by alias expansion keys as `x`, the type it names, and every structural record keys
# in its canonical field order, so two spellings of one record type share one key.
def xa_tr_ty_key(ty):
    return string_downcase(xa_tr_ty_show(xa_tr_unstruct(xa_tr_rec_canon(ty), None)))

# Canonical spelling of a type expression: every `(record ...)` inside it with its fields sorted by key label
# (`&open`, its row variable and `!record` kept, via Feature B's `xa-rec-sort-raw`); the identity when none.
def xa_tr_rec_canon(ty):
    if al_truthy(xa_tr_has_rec_p([ty])):
        return xa_rec_sort_raw(ty)
    else:
        return ty

# Explicit-stack test for a `record` / `!record` head anywhere inside a type expression.
def xa_tr_has_rec_p(stk):
    if (stk is None):
        return None
    elif (pairp(head(stk)) is None):
        return xa_tr_has_rec_p(tail(stk))
    elif al_truthy(xa_rec_type_p(head(stk))):
        return True
    else:
        return xa_tr_has_rec_p(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))))

# Replaces every `(struct X)` reference inside a type expression with `X` itself, unless `X` is one of the type
# variables `tvs` in scope (there the reference is what keeps the struct apart from the variable).
def xa_tr_unstruct(ty, tvs):
    if (pairp(ty) is None):
        return ty
    elif al_truthy(xa_tr_struct_ref_p(ty)):
        if al_truthy(xa_str_in_list_p(string_downcase(str(head(tail(ty)))), tvs)):
            return ty
        else:
            return head(tail(ty))
    else:
        return xa_tr_unstruct_list(ty, tvs, None)

# Spine walk of `xa-tr-unstruct`, preserving a dotted tail.
def xa_tr_unstruct_list(xs, tvs, acc):
    if (xs is None):
        return reverse(acc)
    elif (pairp(xs) is None):
        return xa_tr_rev_onto(acc, xs)
    else:
        return xa_tr_unstruct_list(tail(xs), tvs, cons(xa_tr_unstruct(head(xs), tvs), acc))

# Canonical identity of an impl target type: the lowercase name of a named type, or the structural key of a
# constructor application such as `(list i64)`. It keys the `i:` impl table and the `im:` method table, so a
# concrete impl and the call site that dispatches to it always agree on one spelling for one type.
def xa_tr_ty_ident(ty):
    nm = xa_tr_tyname(ty)
    if (not (nm is None)):
        return nm
    elif pairp(ty):
        return xa_tr_ty_key(ty)
    else:
        return None

# Mangled name component of a type expression: a named type gives its own z-encoding, and a constructor
# application joins the z-encoded head and arguments with `_`, so `(list i64)` reads `list_i64` and
# `(pair i64 str)` reads `pair_i64_str`. A `_` separator is the one byte a component may contain that a
# z-encoded name may not, so two types of different nesting could in principle share a component;
# `xa-tr-chk-impl-name-uniq` and `xa-tr-enqueue` compare the canonical owner key and reject that fail-closed,
# which keeps one generated helper from silently answering two targets. Records mangle in canonical field order,
# and the empty closed record `(record)` reads `record`. An argument no component spells gets one anyway
# (`xa-tr-ty-arg-comp`), so `(list (fn (i64) i64))` reads `list_fn_z28i64z29_i64`. Every `(struct X)` reference is
# read as `X` first, as `xa-tr-ty-key` reads it, so an alias-expanded `(fn ((struct Pt) i64) i64)` and the written
# `(fn (Pt i64) i64)` share one component. nil for a non-type shape.
def xa_tr_ty_comp(ty):
    return xa_tr_ty_comp_1(xa_tr_unstruct(xa_tr_rec_canon(ty), None))

# Worker of `xa-tr-ty-comp` over an already canonical type expression with no `(struct X)` reference.
def xa_tr_ty_comp_1(ty):
    nm = xa_tr_tyname(ty)
    if (not (nm is None)):
        return xa_tr_zenc(nm)
    elif (al_truthy(xa_rec_type_p(ty)) and (tail(ty) is None)):
        return xa_tr_zenc(string_downcase(str(head(ty))))
    elif (pairp(ty) and
        al_truthy(xa_proper_list_p(ty)) and
        symbolp(head(ty)) and
        (not (head(ty) is None)) and
        pairp(tail(ty))):
        return xa_tr_ty_comp_args(tail(ty), xa_tr_zenc(str(head(ty))))
    else:
        return None

# Appends one `_<component>` per type argument of a constructor application (`xa-tr-ty-arg-comp`).
def xa_tr_ty_comp_args(xs, acc):
    if (xs is None):
        return acc
    elif ((pairp(xs) is None) or (acc is None)):
        return None
    else:
        return xa_tr_ty_comp_args(tail(xs), xa_tr_ty_comp_join(acc, xa_tr_ty_arg_comp(head(xs))))

# Component of one constructor argument: its own (`xa-tr-ty-comp-1`), else the z-encoding of its printed form (`()`
# for nil) for a shape no component spells, such as a `fn` type's parameter list `(i64)`, `()` or
# `((list i64) str)`, a pure `()` effect set or a literal vector length. Printing is injective under the One Reader
# rule and the encoding holds no `_`, so no two such arguments share a component; a printed form can still meet a type
# name (`(i64)` and a struct named `|(i64)|`) or a `_` join, which the owner-key checks above and in
# `xa-trdyn-thunk` reject.
def xa_tr_ty_arg_comp(x):
    c = xa_tr_ty_comp_1(x)
    if (not (c is None)):
        return c
    elif (x is None):
        return xa_tr_zenc("()")
    else:
        return xa_tr_zenc(format_sexp(x))

# Joins one more mangled component onto a constructor's; a nil component (none since `xa-tr-ty-arg-comp`) propagates.
def xa_tr_ty_comp_join(acc, c):
    if (c is None):
        return None
    else:
        return (acc + ("_" + c))

# Arity of a built-in impl target constructor, or -1 when the head names no built-in container. These are the
# container types a parameterized or structured impl may target besides the program's own generic types.
def xa_tr_ctor_arity(h):
    if al_truthy(xa_str_in(h, "list", "vec", "pvec", "?")):
        return 1
    elif al_equal(h, "pair"):
        return 2
    else:
        return -1

# Diagnostic for a structured impl target whose constructor is applied to the wrong number of arguments.
def xa_tr_ctor_arity_err(h, n, tdisp, tydisp):
    raise RuntimeError(("Impl error: target " + (tydisp + (" of trait " + (tdisp + (" applies " + (h + (" to " + (str(n) + " type arguments")))))))))

# Validates the constructor of a structured impl target: one of the built-in containers at its own arity, or a
# declared generic struct or ADT at its declared arity. A type seeded from a sibling interface publishes no
# arity, so any non-empty one is accepted there and the typechecker reports a wrong one.
def xa_tr_chk_ctor(h, n, tdisp, tydisp, ctx):
    a = xa_tr_ctor_arity(h)
    hit = xa_avl_get(("tyn:" + h), ctx)
    if (a >= 0):
        if al_equal(a, n):
            return True
        else:
            return xa_tr_ctor_arity_err(h, n, tdisp, tydisp)
    elif (xa_sb_has_p(("ty:" + h), ctx) is None):
        raise RuntimeError(("Impl error: unknown target constructor " + (h + (" in " + (tydisp + (" for trait " + tdisp))))))
    elif ((hit is None) or al_equal(tail(hit), n)):
        return True
    else:
        return xa_tr_ctor_arity_err(h, n, tdisp, tydisp)

# Records the program's type aliases in the trait table when it has any: its own `(type ...)` declarations and the
# `__xa_type_meta` records of the sibling interface `xa-tr-seed-ctx` stashed, with the struct and ADT names they
# may not shadow. Pass A runs before the alias pass, so it expands trait signatures, impl signatures and field
# types with the same tables the alias pass then applies to the rest of the program.
def xa_tr_alias_env(forms, ctx):
    hit = xa_avl_get(" ?ifm", ctx)
    ifm = (None if (hit is None) else tail(hit))
    if (xa_ta_has_alias_p(forms, ifm) is None):
        return ctx
    else:
        sdmap = xa_ta_collect_sd_loop(ifm, xa_ta_collect_sd_loop(forms, None))
        tamap = head(xa_ta_collect_aliases(forms, sdmap, xa_ta_seed_metas(ifm, sdmap, None), None))
        ctx1 = xa_avl_put(" ?ta", cons(sdmap, tamap), ctx)
        return xa_tr_exp_seeded(xa_avl_keys_stk([ctx1], None), ctx1)

# Re-reads every trait seeded from a sibling interface through the alias tables, so a sibling's signature written
# against an alias it exports compares like this unit's own (expansion is idempotent on expanded types).
def xa_tr_exp_seeded(ks, ctx):
    if (ks is None):
        return ctx
    else:
        k = head(ks)
        hit = (
            xa_avl_get(k, ctx)
            if (stringp(k) and (al_len(k) > 2) and al_equal(al_sub(k, 0, 2), "t:"))
            else None
        )
        return xa_tr_exp_seeded(tail(ks), (
            ctx
            if (hit is None)
            else (
                lambda rec:
                    xa_avl_put(
                        k,
                        cons(
                            nth(0, rec),
                            cons(
                                nth(1, rec),
                                cons(xa_tr_exp_recs(nth(2, rec), xa_trmp_trec_tps(rec), ctx, None), tail(tail(tail(rec))))
                            )
                        ),
                        ctx
                    )
            )(tail(hit))
        ))

# Expands the type aliases of one type expression the trait passes compare, the type variables `tvs` in scope
# shadowing aliases of the same name, and unwraps the `(struct X)` references expansion writes. The identity
# when the program declares no alias.
def xa_tr_exp_ty(ty, tvs, ctx):
    ta = xa_avl_get(" ?ta", ctx)
    if ((ta is None) or (ty is None)):
        return ty
    else:
        return xa_tr_unstruct(xa_ta_rw_type(ty, xa_ta_tpset_submap(tvs, None), head(tail(ta)), tail(tail(ta)), xa_ta_type_lim(0)), tvs)

# Expands the declared type of every `(name . type)` parameter pair.
def xa_tr_exp_params(ps, tvs, ctx, acc):
    if (pairp(ps) is None):
        return reverse(acc)
    else:
        return xa_tr_exp_params(tail(ps), tvs, ctx, cons(cons(head(head(ps)), xa_tr_exp_ty(tail(head(ps)), tvs, ctx)), acc))

# Re-reads a trait's method signatures after alias expansion (the trait parameter shadowing any alias of the same
# name), so call sites, impl checks and interface metadata all see the types the alias pass gives the program: a
# `(k Num)` parameter under `(type Num i64)` then accepts an `i64` argument as an ordinary function does. A
# defaulted method keeps its body in the eighth slot untouched: only its signature is expanded.
def xa_tr_exp_recs(recs, tp, ctx, acc):
    if (xa_avl_get(" ?ta", ctx) is None):
        return recs
    elif (recs is None):
        return reverse(acc)
    else:
        r = head(recs)
        tvs = (tp if pairp(tp) else [tp])
        return xa_tr_exp_recs(tail(recs), tp, ctx, cons(
            [
                nth(0, r),
                nth(1, r),
                xa_tr_exp_params(nth(2, r), tvs, ctx, None),
                xa_tr_exp_ty(nth(3, r), tvs, ctx),
                nth(4, r),
                nth(5, r),
                xa_nth_safe(6, r),
                xa_nth_safe(7, r),
                xa_nth_safe(8, r)
            ],
            acc
        ))

# Lowercase names of the type parameters of a struct or ADT header `(Name a ...)`, nil for a plain name.
def xa_tr_hdr_tvs(hdr, acc):
    if (pairp(hdr) is None):
        return reverse(acc)
    elif (symbolp(head(hdr)) and (not (head(hdr) is None))):
        return xa_tr_hdr_tvs(tail(hdr), cons(string_downcase(str(head(hdr))), acc))
    else:
        return xa_tr_hdr_tvs(tail(hdr), acc)

# Tests whether any `!`-prefixed uniqueness or effect token appears inside a type expression.
def xa_tr_has_bang_loop(stk):
    if (stk is None):
        return None
    else:
        x = head(stk)
        rem = tail(stk)
        if (x is None):
            return xa_tr_has_bang_loop(rem)
        elif symbolp(x):
            if (al_truthy(xa_sym_bang_p(x)) and (xa_tref_efftok_p(x) is None)):
                return True
            else:
                return xa_tr_has_bang_loop(rem)
        elif pairp(x):
            return xa_tr_has_bang_loop(cons(head(x), cons(tail(x), rem)))
        else:
            return xa_tr_has_bang_loop(rem)

# Entry point of the `!unique` / `!effect` ban inside trait method parameter and return types.
def xa_tr_has_bang_p(x):
    return xa_tr_has_bang_loop([x])

# Substitutes one type-parameter name with a concrete type inside a declared type expression.
def xa_tr_subst_tp(ty, tp, tysym):
    if (tp is None):
        return xa_trmp_subst_mode(ty, tysym)
    elif (ty is None):
        return ty
    elif symbolp(ty):
        if al_equal(string_downcase(str(ty)), tp):
            return tysym
        else:
            return ty
    elif pairp(ty):
        return cons(xa_tr_subst_tp1(head(ty), tp, tysym), xa_tr_subst_tp1(tail(ty), tp, tysym))
    else:
        return ty

# Indirection keeping `xa-tr-subst-tp` free of non-tail direct self-recursion.
def xa_tr_subst_tp1(ty, tp, tysym):
    return xa_tr_subst_tp(ty, tp, tysym)

# Substitutes a whole type-parameter environment inside a declared type expression.
def xa_tr_subst_env(ty, tyenv):
    if (ty is None):
        return ty
    elif symbolp(ty):
        hit = xa_avl_get(string_downcase(str(ty)), tyenv)
        if (hit is None):
            return ty
        else:
            return tail(hit)
    elif pairp(ty):
        return cons(xa_tr_subst_one(head(ty), tyenv), xa_tr_subst_one(tail(ty), tyenv))
    else:
        return ty

# Indirection keeping `xa-tr-subst-env` free of non-tail direct self-recursion.
def xa_tr_subst_one(ty, tyenv):
    return xa_tr_subst_env(ty, tyenv)

# Flattens a `(!io !fs)` capability list into lowercase names for order-insensitive comparison.
def xa_tr_norm_effs_loop(xs, acc):
    if (xs is None):
        return reverse(acc)
    elif pairp(xs):
        return xa_tr_norm_effs_loop(tail(xs), cons(string_downcase(str(head(xs))), acc))
    else:
        return reverse(acc)

# Normalizes the optional effect clause of a trait or impl method into a comparable name list.
def xa_tr_norm_effs(has, raw):
    if (has is None):
        return None
    elif symbolp(raw):
        return [string_downcase(str(raw))]
    else:
        return xa_tr_norm_effs_loop(raw, None)

# Tests membership of one effect name inside a normalized clause.
def xa_tr_eff_member_p(e, xs):
    if (xs is None):
        return None
    elif al_equal(e, head(xs)):
        return True
    else:
        return xa_tr_eff_member_p(e, tail(xs))

# Tests that every effect of the first clause appears in the second.
def xa_tr_eff_subset_p(as_, bs):
    if (as_ is None):
        return True
    elif al_truthy(xa_tr_eff_member_p(head(as_), bs)):
        return xa_tr_eff_subset_p(tail(as_), bs)
    else:
        return None

# Compares two effect clauses as sets so declaration order never changes acceptance.
def xa_tr_eff_same_p(as_, bs):
    return (xa_tr_eff_subset_p(bs, as_) if al_truthy(xa_tr_eff_subset_p(as_, bs)) else None)

# Validates one typed trait method parameter, returning `(name . type)`. A parameter may not be named `result`,
# the name a contract gives the return value: carried onto an impl, an `ensures` clause would read the argument.
def xa_tr_parse_param(p, mdisp, tdisp):
    if (pairp(p) and
        al_truthy(xa_proper_list_p(p)) and
        symbolp(head(p)) and
        pairp(tail(p)) and
        (tail(tail(p)) is None)):
        if al_equal(string_downcase(str(head(p))), "result"):
            raise RuntimeError(("Trait error: method " + (mdisp + (" of trait " + (tdisp + " may not name a parameter result (result names the return value in contracts)")))))
        else:
            return cons(string_downcase(str(head(p))), nth(1, p))
    else:
        raise RuntimeError(("Trait error: method " + (mdisp + (" of trait " + (tdisp + " requires typed parameters ((x a) ...)")))))

# Tests whether a parameter list binds the name `result`.
def xa_tr_params_bind_result_p(ps):
    if (pairp(ps) is None):
        return None
    elif (symbolp(head(ps)) and al_equal(string_downcase(str(head(ps))), "result")):
        return True
    elif (pairp(head(ps)) and
        symbolp(head(head(ps))) and
        al_equal(string_downcase(str(head(head(ps)))), "result")):
        return True
    else:
        return xa_tr_params_bind_result_p(tail(ps))

# Collects and validates the typed parameter list of one trait method.
def xa_tr_parse_params(ps, mdisp, tdisp, seen, acc):
    if (ps is None):
        return reverse(acc)
    elif (pairp(ps) is None):
        raise RuntimeError(("Trait error: method " + (mdisp + (" of trait " + (tdisp + " has a malformed parameter list")))))
    else:
        pr = xa_tr_parse_param(head(ps), mdisp, tdisp)
        _dup = (
            raise_err(("Trait error: duplicate parameter " + (head(pr) + (" in method " + (mdisp + (" of trait " + tdisp))))))
            if al_truthy(xa_sb_has_p(head(pr), seen))
            else True
        )
        return xa_tr_parse_params(tail(ps), mdisp, tdisp, xa_avl_put(head(pr), True, seen), cons(pr, acc))

# Index of the first parameter declared with the trait's own type parameter: the dispatch position.
def xa_tr_disp_idx(ps, tp, i):
    if (ps is None):
        return -1
    elif al_equal(xa_tr_tyname(tail(head(ps))), tp):
        return i
    else:
        return xa_tr_disp_idx(tail(ps), tp, (i + 1))

# Tests whether a lowercase name belongs to the language itself: a runtime builtin, a special form or definition
# keyword, a builtin type, a public embedded-stdlib helper, or a contract or declaration keyword. Calls resolve
# by head name, so a trait method so named would redirect every ordinary call of the builtin (in this unit and in
# every sibling seeded with the trait) to an impl of the trait author's choosing.
def xa_tr_builtin_name_p(nm):
    return (
        True
        if (not (xa_builtin_info(nm) is None))
        else al_or(
            xa_mac_thread_bad_head_p(nm),
            lambda: al_or(
                xa_chk_shape_special_p(nm),
                lambda: al_or(
                    xa_builtin_type_name_p(nm),
                    lambda: al_or(
                        xa_pub_std_name_p(nm),
                        lambda: xa_str_in(
                            nm,
                            "t",
                            "nil",
                            "result",
                            "requires",
                            "ensures",
                            "decreases",
                            "trait",
                            "impl",
                            "type",
                            "extern-c",
                            "export-c",
                            "law",
                            "bidi-law",
                            "verify-theorem",
                            "->"
                        )
                    )
                )
            )
        )
    )

# Tests whether a datum is a capability clause: a `!cap` symbol or a list headed by one.
def xa_tr_cap_spec_p(x):
    return al_or(xa_sym_bang_p(x), lambda: (xa_sym_bang_p(head(x)) if pairp(x) else None))

# Validates the contract clauses that may follow a trait method's return type and effect clause: each must be a
# `(requires e)`, `(ensures e)` or `(decreases e ...)` form; anything else is a malformed effect clause.
def xa_tr_chk_contracts(cs, mdisp, tdisp):
    if (cs is None):
        return True
    elif (pairp(cs) and
        pairp(head(cs)) and
        al_truthy(xa_proper_list_p(head(cs))) and
        symbolp(head(head(cs))) and
        pairp(tail(head(cs))) and
        al_truthy(xa_str_in(string_downcase(str(head(head(cs)))), "requires", "ensures", "decreases"))):
        return xa_tr_chk_contracts(tail(cs), mdisp, tdisp)
    else:
        raise RuntimeError(("Trait error: method " + (mdisp + (" of trait " + (tdisp + " has a malformed effect clause")))))

# Validates one trait method form `(m ((x a) ...) -> R [!eff] [(requires ...) (ensures ...) ...])` into
# `(mlow mdisp params ret effs dispatch-index contracts)`. The method name may not contain `/`, take a reserved
# `__xat_` name, or name a builtin, so a trait can never capture a module helper or a builtin call.
def xa_tr_parse_method(m, tdisp, tp):
    _sh = (
        True
        if (pairp(m) and
            al_truthy(xa_proper_list_p(m)) and
            symbolp(head(m)) and
            (not (head(m) is None)) and
            pairp(tail(m)))
        else raise_err(("Trait error: malformed method in trait " + tdisp))
    )
    mdisp = str(head(m))
    mlow = string_downcase(mdisp)
    _nm = (raise_err(("Trait error: invalid method name " + (mdisp + (" in trait " + tdisp)))) if (al_equal(al_len(mdisp), 0) or
        (xa_tr_qual_name_ok_p(mlow) is None) or
        al_truthy(xa_sym_bang_p(head(m)))) else (raise_err(("Trait error: forbidden internal compiler name " + (mlow + ": the __xat_ prefix is reserved for trait lowering"))) if al_truthy(xa_tr_reserved_name_p(mlow)) else (raise_err(("Trait error: method " + (mdisp + (" of trait " + (tdisp + " may not take the name of a builtin, special form or keyword"))))) if al_truthy(xa_tr_builtin_name_p(xa_tr_base_name(mlow))) else True)))
    ps = nth(1, m)
    rest = tail(tail(m))
    _ret = (
        True
        if (pairp(rest) and symbolp(head(rest)) and al_equal(str(head(rest)), "->") and pairp(tail(rest)))
        else raise_err(("Trait error: method " + (mdisp + (" of trait " + (tdisp + " must declare a return type")))))
    )
    ret = nth(1, rest)
    tail_2 = tail(tail(rest))
    has = (xa_tr_cap_spec_p(head(tail_2)) if pairp(tail_2) else None)
    ctrs = (tail(tail_2) if al_truthy(has) else tail_2)
    _eok = xa_tr_chk_contracts(ctrs, mdisp, tdisp)
    effs = xa_tr_norm_effs(has, (head(tail_2) if al_truthy(has) else None))
    _bor = xa_bor_chk_trait_sig(ps, ret, mdisp, tdisp)
    _bang = (
        raise_err(("Trait error: uniqueness annotation ! is not supported in the signature of method " + (mdisp + (" of trait " + tdisp))))
        if (al_truthy(xa_tr_has_bang_p(ps)) or al_truthy(xa_tr_has_bang_p(ret)))
        else True
    )
    params = xa_tr_parse_params(ps, mdisp, tdisp, None, None)
    idx = xa_tr_disp_idx(params, tp, 0)
    _idx = (
        raise_err(("Trait error: method " + (mdisp + (" of trait " + (tdisp + (" must take a parameter of type " + tp))))))
        if (al_truthy(tp) and (idx < 0))
        else True
    )
    return [mlow, mdisp, params, ret, effs, idx, ctrs]

# Tests whether a trait body entry is a default method definition rather than a body-less method header. The
# head is matched by base name: module flattening qualifies the method name (`m/le`) and leaves the `def`
# keyword bare, but a lowered form carrying an older qualified head (`m/def`) still reads as a default.
def xa_tr_dmethod_p(m):
    return (
        (
            (
                (
                    (
                        (
                            pairp(tail(m)) and
                            (symbolp(nth(1, m)) and (al_bool((not (nth(1, m) is None))) and pairp(tail(tail(m)))))
                        )
                        if al_truthy(xa_str_in(xa_tr_base_name(string_downcase(str(head(m)))), "def", "defun"))
                        else None
                    )
                    if (not (head(m) is None))
                    else None
                )
                if symbolp(head(m))
                else None
            )
            if al_truthy(xa_proper_list_p(m))
            else None
        )
        if pairp(m)
        else None
    )

# Splits the leading `requires` / `ensures` / `decreases` clauses off a default method body, returning
# `(contract-clauses . remaining-body)`.
def xa_tr_split_ctrs(body, acc):
    if (pairp(body) and
        pairp(head(body)) and
        symbolp(head(head(body))) and
        (not (head(head(body)) is None)) and
        al_truthy(xa_str_in(string_downcase(str(head(head(body)))), "requires", "ensures", "decreases"))):
        return xa_tr_split_ctrs(tail(body), cons(head(body), acc))
    else:
        return cons(reverse(acc), body)

# Validates one default method `(def m ((x a) ...) -> R [!eff] [contracts] body ...)` written inside a trait.
# Its signature is rebuilt into the body-less header shape and validated by `xa-tr-parse-method`, so a default
# is held to the same rules as a required method (declared return type, typed parameters, no `!unique`, a
# parameter at the trait's own type parameter). The record's eighth slot keeps the body, which an impl that
# omits the method inherits at its own target type.
def xa_tr_parse_dmethod(m, tdisp, tp):
    mdisp = str(nth(1, m))
    sig = xa_split_defun_sig(tail(tail(tail(m))))
    _r = (
        True
        if al_truthy(nth(0, sig))
        else raise_err(("Trait error: default method " + (mdisp + (" of trait " + (tdisp + " must declare a return type")))))
    )
    sp = xa_tr_split_ctrs(nth(4, sig), None)
    body = tail(sp)
    _b = (
        True
        if pairp(body)
        else raise_err(("Trait error: default method " + (mdisp + (" of trait " + (tdisp + " has no body")))))
    )
    hdr = xa_append_fast(
        [nth(1, m), nth(2, m), sym("->"), nth(1, sig)],
        xa_append_fast(([nth(3, sig)] if al_truthy(nth(2, sig)) else None), head(sp))
    )
    return xa_append_fast(xa_tr_parse_method(hdr, tdisp, tp), [body])

# Validates every method of one trait, rejecting duplicates and collisions with other traits in scope. A
# `(def m ...)` entry declares a default method, a bare `(m ((x a) ...) -> R)` entry a required one.
# True for the two definition heads a `(trait ...)` body may use to introduce a default method. A trait method
# is always a member of the trait, so the private `def-` and `defun-local` heads are not among them. Module
# flattening, the interface scanner, the CLI scanners, the self-test audit and Stage-0 all answer this same
# question, so none of them ever reads an entry as a default method that Pass A then rejects.
def xa_tr_trait_def_head_p(hn):
    return xa_str_in(xa_tr_base_name(hn), "def", "defun")

# Rejects a `def-` or `defun-local` entry in a trait body by name, instead of letting it fall through to the
# bare-signature parser and be reported as a method called `def-`.
def xa_tr_chk_trait_entry(m, tdisp):
    if (pairp(m) and
        symbolp(head(m)) and
        (not (head(m) is None)) and
        al_truthy(xa_str_in(xa_tr_base_name(string_downcase(str(head(m)))), "def-", "defun-local"))):
        raise RuntimeError(("Trait error: trait " + (tdisp + (" may not declare a private " + (str(head(m)) + " method; every method of a trait is a member of it, so a default method is written (def ...)")))))
    else:
        return True

# Parses and validates all required and default method entries of a trait declaration, rejecting duplicates.
def xa_tr_parse_methods(ms, tdisp, tp, ctx, seen, acc):
    if (ms is None):
        return reverse(acc)
    elif (pairp(ms) is None):
        raise RuntimeError(("Trait error: malformed trait " + tdisp))
    else:
        _pv = xa_tr_chk_trait_entry(head(ms), tdisp)
        rec = (
            xa_tr_parse_dmethod(head(ms), tdisp, tp)
            if al_truthy(xa_tr_dmethod_p(head(ms)))
            else xa_tr_parse_method(head(ms), tdisp, tp)
        )
        mlow = nth(0, rec)
        _bal = xa_bor_chk_trait_rec(rec, tdisp, ctx)
        _dup = (
            raise_err(("Trait error: duplicate method " + (nth(1, rec) + (" in trait " + tdisp))))
            if al_truthy(xa_sb_has_p(mlow, seen))
            else True
        )
        hit = (
            xa_avl_get(("at:" + mlow), ctx)
            if al_truthy(xa_sb_has_p(("at:" + mlow), ctx))
            else xa_avl_get(("m:" + mlow), ctx)
        )
        _col = (
            True
            if (hit is None)
            else raise_err(("Trait error: method " + (nth(1, rec) + (" of trait " + (tdisp + (" collides with trait " + tail(hit)))))))
        )
        return xa_tr_parse_methods(tail(ms), tdisp, tp, ctx, xa_avl_put(mlow, True, seen), cons(rec, acc))

# Registers each method of a trait in the global method-to-trait index.
def xa_tr_add_methods(recs, tlow, ctx):
    if (recs is None):
        return ctx
    else:
        return xa_tr_add_methods(tail(recs), tlow, xa_avl_put(("m:" + nth(0, head(recs))), tlow, ctx))

# Fails closed when a trait method is not owned by the trait's own module: module flattening qualifies every
# method of a trait declared inside `(module m ...)` with that module, so a record naming another module (or a
# qualified method on an unqualified trait) could only come from a forged lowered form. A default method is
# the one exception: module flattening puts the module prefix on the `def` keyword that heads its entry
# rather than on the method name, so its name arrives unqualified and stays a plain global call name.
def xa_tr_chk_method_mods(recs, tmod, tdisp):
    if (recs is None):
        return True
    elif al_equal(xa_tr_name_mod(nth(0, head(recs))), tmod):
        return xa_tr_chk_method_mods(tail(recs), tmod, tdisp)
    elif ((not (xa_nth_safe(7, head(recs)) is None)) and (xa_tr_name_mod(nth(0, head(recs))) is None)):
        return xa_tr_chk_method_mods(tail(recs), tmod, tdisp)
    else:
        raise RuntimeError(("Trait error: method " + (nth(1, head(recs)) + (" of trait " + (tdisp + " is not owned by the module declaring the trait")))))

# Bound on the supertrait closure walk, so a forged or future cyclic trait table stops instead of looping.
def xa_tr_super_cap():
    return 256

# Tests whether a trait body entry is the `:super` keyword introducing the supertrait clause.
def xa_tr_super_kw_p(x):
    return (symbolp(x) and (al_bool((not (x is None))) and al_equal(string_downcase(str(x)), ":super")))

# Splits an optional `:super <spec>` clause off a trait body, returning `(spec-entries . remaining-methods)`.
# A single supertrait may be written `(Eq a)` and several `((Eq a) (Show a))`; the two are told apart by
# whether the first element of the spec is the trait name or a nested clause.
def xa_tr_split_super(xs, disp):
    if ((xa_tr_super_kw_p(head(xs)) if pairp(xs) else None) is None):
        return cons(None, xs)
    else:
        _p = (
            True
            if pairp(tail(xs))
            else raise_err(("Trait error: trait " + (disp + " declares :super with no supertrait")))
        )
        spec = nth(1, xs)
        _s = (
            True
            if (pairp(spec) and al_truthy(xa_proper_list_p(spec)))
            else raise_err(("Trait error: trait " + (disp + " has a malformed :super clause")))
        )
        entries = ([spec] if symbolp(head(spec)) else spec)
        return cons(entries, tail(tail(xs)))

# Validates one `(Super a)` entry of a `:super` clause into the supertrait's lowercase name: the name must be
# a trait already declared (a module-qualified `m/Eq` included) and must be applied to the declaring trait's
# own type parameter, so a supertrait can never constrain an unrelated type.
def xa_tr_super_name(e, disp, tp, low, ctx):
    _sh = (
        True
        if (pairp(e) and
            al_truthy(xa_proper_list_p(e)) and
            symbolp(head(e)) and
            (not (head(e) is None)) and
            pairp(tail(e)) and
            (tail(tail(e)) is None) and
            symbolp(nth(1, e)) and
            (not (nth(1, e) is None)))
        else raise_err(("Trait error: trait " + (disp + " has a malformed :super clause")))
    )
    sdisp = str(head(e))
    slow = string_downcase(sdisp)
    _tv = (
        True
        if al_equal(string_downcase(str(nth(1, e))), tp)
        else raise_err(("Trait error: supertrait " + (sdisp + (" of trait " + (disp + (" must be applied to the type parameter " + tp))))))
    )
    _self = (
        raise_err(("Trait error: trait " + (disp + " is its own supertrait")))
        if al_equal(slow, low)
        else True
    )
    _k = (
        True
        if al_truthy(xa_sb_has_p(("t:" + slow), ctx))
        else raise_err(("Trait error: unknown supertrait " + (sdisp + (" of trait " + disp))))
    )
    _cy = (
        raise_err(("Trait error: supertrait cycle between " + (disp + (" and " + sdisp))))
        if al_truthy(xa_tr_eff_member_p(low, xa_tr_all_supers(slow, ctx)))
        else True
    )
    return slow

# Validates every entry of a `:super` clause, dropping a repeated supertrait.
def xa_tr_super_names(es, disp, tp, low, ctx, acc):
    if (pairp(es) is None):
        return reverse(acc)
    else:
        s = xa_tr_super_name(head(es), disp, tp, low, ctx)
        return xa_tr_super_names(tail(es), disp, tp, low, ctx, (acc if al_truthy(xa_tr_eff_member_p(s, acc)) else cons(s, acc)))

# Direct supertraits recorded for one trait, nil for a trait with none and for one seeded from a sibling
# interface (the XIF1 metadata carries no supertrait slot, so a seeded trait is read as having none).
def xa_tr_supers_of(tlow, ctx):
    h = xa_avl_get(("t:" + tlow), ctx)
    if (h is None):
        return None
    else:
        return xa_nth_safe(3, tail(h))

# Breadth-first supertrait closure of a work list, each trait visited once and the walk bounded.
def xa_tr_super_close(work, ctx, seen, acc, n):
    if ((pairp(work) is None) or (n > xa_tr_super_cap())):
        return reverse(acc)
    elif al_truthy(xa_sb_has_p(head(work), seen)):
        return xa_tr_super_close(tail(work), ctx, seen, acc, (n + 1))
    else:
        return xa_tr_super_close(xa_append_fast(tail(work), xa_tr_supers_of(head(work), ctx)), ctx, xa_avl_put(head(work), True, seen), cons(head(work), acc), (n + 1))

# Every supertrait of one trait, transitively and without the trait itself: the constraints a `(a Ord)` bound
# implies and the impls an `(impl (Ord T) ...)` must find for `T`.
def xa_tr_all_supers(tlow, ctx):
    return xa_tr_super_close(xa_tr_supers_of(tlow, ctx), ctx, xa_avl_put(tlow, True, None), None, 0)

# Display name of a declared trait, falling back to its lowercase name for one seeded without a record.
def xa_tr_trait_disp(tlow, ctx):
    h = xa_avl_get(("t:" + tlow), ctx)
    if (h is None):
        return tlow
    else:
        return nth(0, tail(h))

# Validates one `(trait (Name a) [:super ...] (method ...) ...)` declaration into the shared trait table.
def xa_tr_add_trait(f, ctx):
    if al_truthy(xa_trmp_trait_form_p(f)):
        return xa_trmp_add_trait(f, ctx)
    else:
        return xa_tr_add_trait_1(f, ctx)

# The Wave-T11 single-parameter path of `xa-tr-add-trait`.
def xa_tr_add_trait_1(f, ctx):
    hdr = (nth(1, f) if pairp(tail(f)) else None)
    _sh = (
        True
        if (al_truthy(xa_proper_list_p(f)) and
            pairp(hdr) and
            al_truthy(xa_proper_list_p(hdr)) and
            symbolp(head(hdr)))
        else raise_err("Trait error: expected (trait (Name a) (method ((x a) ...) -> R) ...)")
    )
    disp = str(head(hdr))
    low = string_downcase(disp)
    _sp = xa_rec_chk_decl_name(disp)
    tps = tail(hdr)
    _np = (
        True
        if (pairp(tps) and (tail(tps) is None) and symbolp(head(tps)))
        else raise_err(("Trait error: trait " + (disp + " expects exactly 1 type parameter")))
    )
    _eff = (True if (xa_sym_bang_p(head(tps)) is None) else (raise_err(("Trait error: trait " + (disp + " expects at least 1 type parameter"))) if al_truthy(xa_tref_evar_name(head(tps))) else raise_err(("Trait error: invalid effect parameter " + (str(head(tps)) + (" in the header of trait " + disp))))))
    tpraw = str(head(tps))
    tp = string_downcase(tpraw)
    _tpok = (
        raise_err(("Trait error: invalid type parameter " + (tpraw + (" in trait " + disp))))
        if (al_truthy(xa_prim_type_name_p(tp)) or (string_find(tpraw, "/", 0) >= 0))
        else True
    )
    _nmok = (
        raise_err(("Trait error: invalid trait name " + disp))
        if (al_truthy(xa_builtin_type_name_p(xa_tr_base_name(low))) or
            (xa_tr_qual_name_ok_p(low) is None) or
            al_truthy(xa_decl_name_bad_p(head(hdr))))
        else True
    )
    _dup = (
        raise_err(("Trait error: duplicate trait " + disp))
        if al_truthy(xa_sb_has_p(("t:" + low), ctx))
        else True
    )
    sp = xa_tr_split_super(tail(tail(f)), disp)
    supers = xa_tr_super_names(head(sp), disp, tp, low, ctx, None)
    ms = tail(sp)
    _m0 = (True if pairp(ms) else raise_err(("Trait error: trait " + (disp + " declares no methods"))))
    recs = xa_tr_exp_recs(xa_tr_parse_methods(ms, disp, tp, ctx, None, None), tp, ctx, None)
    _mm = xa_tr_chk_method_mods(recs, xa_tr_name_mod(low), disp)
    _ef = xa_tref_chk_trait(recs, None, disp)
    ctx1 = xa_avl_put(("t:" + low), [disp, tp, recs, supers], ctx)
    return xa_tr_add_methods(recs, low, ctx1)

# Records a struct or variant field accessor so monomorphization can infer the type it reads back (after alias
# expansion, the owner's type parameters `tvs` shadowing aliases of the same name).
def xa_tr_add_fields(owner, fields, tvs, ctx):
    if (pairp(fields) is None):
        return ctx
    else:
        fl = head(fields)
        fname = (string_downcase(str(fl)) if symbolp(fl) else (string_downcase(str(head(fl))) if (pairp(fl) and symbolp(head(fl))) else None))
        fty = (
            xa_tr_exp_ty(xa_nt_strip_marker(nth(1, fl)), tvs, ctx)
            if (pairp(fl) and pairp(tail(fl)))
            else None
        )
        ctx1 = (ctx if (fname is None) else xa_avl_put(("acc:" + (owner + ("-" + fname))), fty, ctx))
        return xa_tr_add_fields(owner, tail(fields), tvs, ctx1)

# Records every ADT variant constructor and its accessors under the owning data type.
def xa_tr_add_variants(tlow, vars, tvs, ctx):
    if (pairp(vars) is None):
        return ctx
    else:
        v = head(vars)
        vlow = (string_downcase(str(v)) if symbolp(v) else (string_downcase(str(head(v))) if (pairp(v) and symbolp(head(v))) else None))
        ctx1 = (ctx if (vlow is None) else xa_avl_put(("var:" + vlow), tlow, ctx))
        ctx2 = (
            xa_trmp_note_fields(("vf:" + vlow), tlow, tvs, tail(v), xa_tr_add_fields(vlow, tail(v), tvs, ctx1))
            if (al_truthy(vlow) and pairp(v))
            else ctx1
        )
        return xa_tr_add_variants(tlow, tail(vars), tvs, ctx2)

# Display name of a user type header, or nil when the header is malformed.
def xa_tr_hdr_disp(hdr):
    if (hdr is None):
        return None
    elif symbolp(hdr):
        return str(hdr)
    elif (pairp(hdr) and symbolp(head(hdr))):
        return str(head(hdr))
    else:
        return None

# Collects every user type name, constructor and accessor a trait impl or type inference may name.
def xa_tr_collect_types(forms, ctx):
    if (forms is None):
        return ctx
    else:
        f = head(forms)
        if (pairp(f) and symbolp(head(f)) and pairp(tail(f))):
            hn = string_downcase(str(head(f)))
            disp = xa_tr_hdr_disp(nth(1, f))
            if (al_truthy(disp) and (al_equal(hn, "struct") or al_equal(hn, "defstruct"))):
                low = string_downcase(disp)
                tvs = xa_tr_hdr_tvs((tail(nth(1, f)) if pairp(nth(1, f)) else None), None)
                c1 = xa_avl_put(("ty:" + low), disp, ctx)
                c2 = xa_avl_put(("tyn:" + low), xa_list_len(tvs), xa_avl_put(("mk:make-" + low), low, c1))
                return xa_tr_collect_types(tail(forms), xa_trmp_note_fields(
                    ("mkf:make-" + low),
                    low,
                    tvs,
                    tail(tail(f)),
                    xa_tr_add_fields(low, tail(tail(f)), tvs, c2)
                ))
            elif (al_truthy(disp) and al_equal(hn, "data")):
                low = string_downcase(disp)
                tvs = xa_tr_hdr_tvs((tail(nth(1, f)) if pairp(nth(1, f)) else None), None)
                c1 = xa_avl_put(("tyn:" + low), xa_list_len(tvs), xa_avl_put(("ty:" + low), disp, ctx))
                return xa_tr_collect_types(tail(forms), xa_tr_add_variants(low, tail(tail(f)), tvs, c1))
            elif (al_equal(hn, "__xa_struct_meta") and stringp(nth(1, f))):
                low = string_downcase(nth(1, f))
                return xa_tr_collect_types(tail(forms), xa_avl_put(("mk:make-" + low), low, xa_avl_put(("ty:" + low), low, ctx)))
            elif (al_equal(hn, "__xa_data_meta") and stringp(nth(1, f))):
                low = string_downcase(nth(1, f))
                return xa_tr_collect_types(tail(forms), xa_avl_put(("ty:" + low), low, ctx))
            elif (al_truthy(disp) and al_equal(hn, "type")):
                return xa_tr_collect_types(tail(forms), xa_trat_note_alias(f, disp, ctx))
            else:
                return xa_tr_collect_types(tail(forms), ctx)
        else:
            return xa_tr_collect_types(tail(forms), ctx)

# Collects and validates every `(trait ...)` declaration of the program.
def xa_tr_collect_traits(forms, ctx):
    if (forms is None):
        return ctx
    else:
        f = head(forms)
        if (pairp(f) and symbolp(head(f)) and al_equal(string_downcase(str(head(f))), "trait")):
            return xa_tr_collect_traits(tail(forms), xa_tr_add_trait(f, ctx))
        else:
            return xa_tr_collect_traits(tail(forms), ctx)

# Display name of an impl target type, falling back to the lowercase name for primitives.
def xa_tr_type_disp(tylow, ctx):
    hit = (None if (tylow is None) else xa_avl_get(("ty:" + tylow), ctx))
    if (hit is None):
        if (tylow is None):
            return "?"
        else:
            return tylow
    else:
        return tail(hit)

# Looks up one declared method of a trait by its lowercase name.
def xa_tr_find_method(recs, mlow):
    if (recs is None):
        return None
    elif al_equal(nth(0, head(recs)), mlow):
        return head(recs)
    elif al_equal(xa_tr_base_name(nth(0, head(recs))), xa_tr_base_name(mlow)):
        return head(recs)
    else:
        return xa_tr_find_method(tail(recs), mlow)

# Lowercase names of a parameterized impl's type parameters, read from its lowered header parameters `hps` (`a` or
# `(a Trait ...)`), so the impl's method signatures expand aliases with those variables shadowing same-named aliases.
def xa_tr_hps_names(hps, acc):
    if (pairp(hps) is None):
        return reverse(acc)
    elif pairp(head(hps)):
        return xa_tr_hps_names(tail(hps), cons(string_downcase(str(head(head(hps)))), acc))
    else:
        return xa_tr_hps_names(tail(hps), cons(string_downcase(str(head(hps))), acc))

# Validates that an impl method's declared parameters match the trait signature at the target type, both sides
# compared after type alias expansion (the impl's type variables `tvs` shadowing aliases of the same name).
def xa_tr_chk_params(ips, tps, tp, tysym, mdisp, tdisp, tydisp, i, ctx, tvs):
    if ((ips is None) and (tps is None)):
        return True
    elif ((ips is None) or (tps is None)):
        raise RuntimeError(("Impl error: method " + (mdisp + (" of trait " + (tdisp + (" for " + (tydisp + " has the wrong parameter count")))))))
    else:
        ip = head(ips)
        want = xa_tr_subst_tp(tail(head(tps)), tp, tysym)
        _sh = (
            True
            if (pairp(ip) and al_truthy(xa_proper_list_p(ip)) and symbolp(head(ip)) and pairp(tail(ip)))
            else raise_err(("Impl error: method " + (mdisp + (" of trait " + (tdisp + (" for " + (tydisp + " requires typed parameters")))))))
        )
        _ty = (
            True
            if al_equal(xa_tr_ty_key(xa_tr_exp_ty(nth(1, ip), tvs, ctx)), xa_tr_ty_key(want))
            else raise_err(("Impl error: parameter " + (str(head(ip)) + (" of method " + (mdisp + (" of trait " + (tdisp + (" for " + (tydisp + (" must have type " + xa_tr_ty_show(want)))))))))))
        )
        return xa_tr_chk_params(tail(ips), tail(tps), tp, tysym, mdisp, tdisp, tydisp, (i + 1), ctx, tvs)

# Generated name of one lowered impl method: the shared `__xat_impl_` contract for a concrete target, or the
# `__xat_bimpl_` template name when `hps` names the type parameters of a parameterized impl.
def xa_tr_method_sym(tlow, tycomp, mlow, hps):
    return string_to_symbol((
        xa_tr_impl_name_c(tlow, tycomp, mlow)
        if (hps is None)
        else xa_tr_bimpl_name(tlow, tycomp, mlow)
    ))

# Header of one lowered impl method: the bare helper name, or a constrained generic header over the type
# parameters of a parameterized impl.
def xa_tr_method_hdr(nm, hps):
    if (hps is None):
        return nm
    else:
        return cons(nm, hps)

# Lowers one impl method `def` to its mangled definition after checking it against the trait signature.
def xa_tr_lower_method(d, trec, tlow, tdisp, tycomp, tydisp, tysym, hps, seen, ctx):
    _sh = (
        True
        if (pairp(d) and
            symbolp(head(d)) and
            al_truthy(xa_proper_list_p(d)) and
            al_truthy(xa_str_in(string_downcase(str(head(d))), "def", "defun", "def-", "defun-local")) and
            pairp(tail(d)) and
            symbolp(nth(1, d)) and
            pairp(tail(tail(d))))
        else raise_err(("Impl error: expected (def method ((x T) ...) -> R body) in impl of trait " + (tdisp + (" for " + tydisp))))
    )
    mdisp = str(nth(1, d))
    mlow0 = string_downcase(mdisp)
    tp = nth(1, trec)
    mrec = xa_tr_find_method(nth(2, trec), mlow0)
    mlow = (mlow0 if (mrec is None) else nth(0, mrec))
    _known = (
        raise_err(("Impl error: trait " + (tdisp + (" has no method " + mdisp))))
        if (mrec is None)
        else True
    )
    _dup = (
        raise_err(("Impl error: duplicate method " + (mdisp + (" in impl of trait " + (tdisp + (" for " + tydisp))))))
        if al_truthy(xa_sb_has_p(mlow, seen))
        else True
    )
    ips = nth(2, d)
    sig = xa_split_defun_sig(tail(tail(tail(d))))
    hasret = nth(0, sig)
    rawret = nth(1, sig)
    hascap = nth(2, sig)
    rawcap = nth(3, sig)
    body = nth(4, sig)
    _r = (
        True
        if al_truthy(hasret)
        else raise_err(("Impl error: method " + (mdisp + (" of trait " + (tdisp + (" for " + (tydisp + " must declare a return type")))))))
    )
    _b = (
        True
        if pairp(body)
        else raise_err(("Impl error: method " + (mdisp + (" of trait " + (tdisp + (" for " + (tydisp + " has no body")))))))
    )
    _res = (
        raise_err(("Impl error: method " + (mdisp + (" of trait " + (tdisp + (" for " + (tydisp + " may not name a parameter result (result names the return value in contracts)")))))))
        if al_truthy(xa_tr_params_bind_result_p(ips))
        else True
    )
    tvs = xa_tr_hps_names(hps, None)
    _p = xa_tr_chk_params(ips, nth(2, mrec), tp, tysym, mdisp, tdisp, tydisp, 0, ctx, tvs)
    _cc = xa_tr_chk_ctr_capture(xa_nth_safe(6, mrec), nth(2, mrec), ips, mdisp, tdisp, tydisp, xa_tr_ref_tn(ctx))
    want = xa_tr_subst_tp(nth(3, mrec), tp, tysym)
    _rt = (
        True
        if al_equal(xa_tr_ty_key(xa_tr_exp_ty(rawret, tvs, ctx)), xa_tr_ty_key(want))
        else raise_err(("Impl error: method " + (mdisp + (" of trait " + (tdisp + (" for " + (tydisp + (" must return " + xa_tr_ty_show(want)))))))))
    )
    _ef = (
        True
        if al_truthy(xa_tref_set_eq_p(
            xa_tref_norm((rawcap if al_truthy(hascap) else None), None),
            xa_tref_norm(nth(4, mrec), None)
        ))
        else raise_err(("Impl error: method " + (mdisp + (" of trait " + (tdisp + (" for " + (tydisp + " declares effects that differ from the trait")))))))
    )
    nm = xa_tr_method_sym(tlow, tycomp, mlow, hps)
    tctr = xa_tr_carry_ctrs(xa_nth_safe(6, mrec), xa_tr_ctr_binds(nth(2, mrec), ips, None), None)
    body2 = xa_append_fast(tctr, body)
    tail_2 = (cons(rawcap, body2) if al_truthy(hascap) else body2)
    return cons(
        mlow,
        cons(sym("def"), cons(xa_tr_method_hdr(nm, hps), cons(ips, cons(sym("->"), cons(rawret, tail_2)))))
    )

# Positional `let` bindings carrying a trait method's parameters onto one impl's: `(x n)` binds the trait's name
# `x` to the impl parameter `n` in the same slot. Slots whose names agree, and `result`, need no binding.
def xa_tr_ctr_binds(tps, ips, acc):
    if ((pairp(tps) is None) or (pairp(ips) is None)):
        return reverse(acc)
    else:
        tn = head(head(tps))
        ip = head(ips)
        in_ = (head(ip) if (pairp(ip) and symbolp(head(ip)) and (not (head(ip) is None))) else None)
        return xa_tr_ctr_binds(tail(tps), tail(ips), (
            acc
            if ((in_ is None) or
                (tn is None) or
                al_equal(tn, string_downcase(str(in_))) or
                al_equal(tn, "result"))
            else cons([string_to_symbol(tn), in_], acc)
        ))

# Pushes the reversed prefix back onto a list tail, rebuilding a list in source order.
def xa_tr_rev_onto(acc, tail_2):
    if (acc is None):
        return tail_2
    else:
        return xa_tr_rev_onto(tail(acc), cons(head(acc), tail_2))

# Rejects an impl method parameter named like a function the trait's carried `requires` / `ensures` clauses call, or
# like any other free name they read. The clauses run inside the impl method, where that parameter shadows the name: a
# trait method refined with `Even`, or written `(requires (even-p y))` or `(requires (funcall even-p y))`, reached an
# impl parameter `even-p` instead, waiving the contract or trapping "Not callable" on valid data. A trait parameter's
# name is exempt, since the carried clause rebinds it to the impl argument in its slot (`xa-tr-ctr-binds`). `tn` holds
# the unit's ADT variants (`xa-tr-ref-tn`), so a nullary variant `F1` in a carried `match` arm is a constructor, not a
# pattern variable that hid the arm's `(F1)` call from the check.
def xa_tr_chk_ctr_capture(cs, tps, ips, mdisp, tdisp, tydisp, tn):
    tset = xa_tr_pname_set(tps, None)
    iset = xa_ref_fv_add_names(ips, None)
    hit = xa_tr_ctr_capture_hit(cs, tset, iset, None, tn)
    vhit = (xa_tr_ctr_capture_hit(cs, tset, iset, True, tn) if (hit is None) else None)
    if ((hit is None) and (vhit is None)):
        return True
    else:
        raise RuntimeError(("Impl error: a contract of method " + (mdisp + (" of trait " + (tdisp + (" carried onto its impl for " + (tydisp + ((" references " if (hit is None) else " calls ") + ((vhit if (hit is None) else hit) + ", which an impl parameter of the same name shadows there; rename that parameter")))))))))

# Lowercase names of a trait method's parsed `(name . type)` parameters as a lookup set.
def xa_tr_pname_set(tps, acc):
    if (pairp(tps) is None):
        return acc
    else:
        return xa_tr_pname_set(tail(tps), xa_avl_put(head(head(tps)), True, acc))

# First function name a `requires` / `ensures` clause of `cs` calls (or, with `refs`, first free name it calls or reads)
# that an impl parameter of `iset` binds and no trait parameter of `tset` does, or nil.
def xa_tr_ctr_capture_hit(cs, tset, iset, refs, tn):
    if (pairp(cs) is None):
        return None
    elif (pairp(head(cs)) and
        symbolp(head(head(cs))) and
        al_truthy(xa_str_in(string_downcase(str(head(head(cs)))), "requires", "ensures"))):
        hit = xa_tr_capture_preds(tail(head(cs)), tset, iset, refs, tn)
        if (hit is None):
            return xa_tr_ctr_capture_hit(tail(cs), tset, iset, refs, tn)
        else:
            return hit
    else:
        return xa_tr_ctr_capture_hit(tail(cs), tset, iset, refs, tn)

# `xa-tr-ctr-capture-hit` over the predicates of one clause, each read for its free call heads (`xa-ref-hy-heads`) or,
# with `refs`, for every free name, a function passed by value included (`xa-ref-free-refs`).
def xa_tr_capture_preds(ps, tset, iset, refs, tn):
    if (pairp(ps) is None):
        return None
    else:
        ns = (xa_ref_free_refs(head(ps), tn) if al_truthy(refs) else xa_ref_hy_heads(head(ps), tn))
        hit = xa_tr_capture_key(xa_avl_keys_stk([ns], None), tset, iset)
        if (hit is None):
            return xa_tr_capture_preds(tail(ps), tset, iset, refs, tn)
        else:
            return hit

# The unit's ADT variant names under `__data_var:`, the key the refinement scans read (`xa-ref-collect-vars`), as Pass
# A records them under `" ?rtn"`, or nil.
def xa_tr_ref_tn(ctx):
    h = xa_avl_get(" ?rtn", ctx)
    if (h is None):
        return None
    else:
        return tail(h)

# First key of `ks` that `iset` binds and `tset` does not, or nil.
def xa_tr_capture_key(ks, tset, iset):
    if (ks is None):
        return None
    elif ((not (xa_sb_has_p(head(ks), iset) is None)) and (xa_sb_has_p(head(ks), tset) is None)):
        return head(ks)
    else:
        return xa_tr_capture_key(tail(ks), tset, iset)

# Wraps every predicate of one contract clause in the `let` of `binds`.
def xa_tr_wrap_preds(ps, binds, acc):
    if (pairp(ps) is None):
        return reverse(acc)
    else:
        return xa_tr_wrap_preds(tail(ps), binds, cons([sym("let"), binds, head(ps)], acc))

# The `requires`/`ensures` clauses of a trait method carried onto one impl, in declaration order, every predicate
# in scope of the trait's parameter names bound to the impl's: capture-free by construction (a local binder of the
# contract shadows nothing it should not), the meaning alien-lean's capture-avoiding substitution gives the same
# contract. They precede the impl's own contracts in its lowered body, so `--check-contracts` checks every impl
# against the trait; a `decreases` clause only describes the trait and is skipped.
def xa_tr_carry_ctrs(cs, binds, acc):
    if (pairp(cs) is None):
        return reverse(acc)
    elif al_truthy(xa_str_in(string_downcase(str(head(head(cs)))), "requires", "ensures")):
        return xa_tr_carry_ctrs(tail(cs), binds, cons(
            (
                head(cs)
                if (binds is None)
                else cons(head(head(cs)), xa_tr_wrap_preds(tail(head(cs)), binds, None))
            ),
            acc
        ))
    else:
        return xa_tr_carry_ctrs(tail(cs), binds, acc)

# Lowers each method of one impl, returning `(lowered-defs . implemented-method-set)`.
def xa_tr_lower_methods(ds, trec, tlow, tdisp, tycomp, tydisp, tysym, hps, seen, acc, ctx):
    if (ds is None):
        return cons(reverse(acc), seen)
    else:
        r = xa_tr_lower_method(head(ds), trec, tlow, tdisp, tycomp, tydisp, tysym, hps, seen, ctx)
        return xa_tr_lower_methods(tail(ds), trec, tlow, tdisp, tycomp, tydisp, tysym, hps, xa_avl_put(head(r), True, seen), cons(tail(r), acc), ctx)

# Typed parameters of an inherited default method at one impl's target type: the trait's own parameter names
# keep their spelling, so the default body binds exactly the names it was written against.
def xa_tr_default_params(ps, tp, tysym, acc):
    if (pairp(ps) is None):
        return reverse(acc)
    else:
        return xa_tr_default_params(tail(ps), tp, tysym, cons([string_to_symbol(head(head(ps))), xa_tr_subst_tp(tail(head(ps)), tp, tysym)], acc))

# Substitutes the trait's type parameter `tp` with one impl's target type inside every type annotation of an
# inherited default method body. Module flattening already qualified the body's member references when the
# trait was declared inside `(module m ...)` (`xa-mod-rw-trait-method` rewrites a default entry exactly as an
# impl method), so nothing here touches a call head, a binder name or quoted data: re-qualifying them here
# renamed the `cmp` of `(let ((cmp ...)) ...)` into a module member and unbound the body's own local.
def xa_tr_dm_subst(xs, tp, tysym):
    if (pairp(xs) is None):
        return xs
    else:
        return xa_tr_dm_list(xs, tp, tysym, None)

# Rewrites each element of a form's spine, preserving a dotted tail.
def xa_tr_dm_list(xs, tp, tysym, acc):
    if (xs is None):
        return reverse(acc)
    elif (pairp(xs) is None):
        return xa_tr_rev_onto(acc, xs)
    else:
        return xa_tr_dm_list(tail(xs), tp, tysym, cons(xa_tr_dm_expr(head(xs), tp, tysym), acc))

# Rewrites one expression, descending into the binding forms that carry type annotations and stopping at
# quoted data.
def xa_tr_dm_expr(x, tp, tysym):
    if (pairp(x) is None):
        return x
    else:
        hn = (string_downcase(str(head(x))) if symbolp(head(x)) else None)
        if (hn is None):
            return xa_tr_dm_list(x, tp, tysym, None)
        elif al_truthy(xa_str_in(hn, "quote", "quasiquote", "__xa_vec_lit")):
            return x
        elif (al_truthy(xa_str_in(hn, "let", "let*", "par-let")) and pairp(tail(x)) and pairp(nth(1, x))):
            return cons(
                head(x),
                cons(xa_tr_dm_bnds(nth(1, x), tp, tysym, None), xa_tr_dm_list(tail(tail(x)), tp, tysym, None))
            )
        elif (al_equal(hn, "lambda") and pairp(tail(x))):
            return xa_tr_dm_lambda(x, tp, tysym)
        elif (al_truthy(xa_str_in(hn, "bind", "mv-let")) and pairp(tail(x)) and pairp(tail(tail(x)))):
            return cons(
                head(x),
                cons(xa_tr_dm_binders(nth(1, x), tp, tysym, None), xa_tr_dm_list(tail(tail(x)), tp, tysym, None))
            )
        else:
            return xa_tr_dm_list(x, tp, tysym, None)

# Rewrites one `let`/`let*`/`par-let` binding list: a typed `((x T) init)` binder substitutes `T` and every
# initializer is rewritten, while the binder's own name is left exactly as written.
def xa_tr_dm_bnds(bs, tp, tysym, acc):
    if (pairp(bs) is None):
        return reverse(acc)
    else:
        return xa_tr_dm_bnds(tail(bs), tp, tysym, cons(xa_tr_dm_bnd(head(bs), tp, tysym), acc))

# Rewrites one binding entry's binder and initializer.
def xa_tr_dm_bnd(b, tp, tysym):
    if (pairp(b) is None):
        return b
    else:
        return cons(xa_tr_dm_binder(head(b), tp, tysym), xa_tr_dm_list(tail(b), tp, tysym, None))

# Rewrites one binder: `(x T)` and `(x T pred)` substitute `T` (and rewrite the refinement predicate); a bare
# `x` is a value name and is never substituted, so a local spelled like the type parameter keeps its name.
def xa_tr_dm_binder(v, tp, tysym):
    if (pairp(v) and pairp(tail(v))):
        return cons(
            head(v),
            cons(xa_tr_subst_tp(nth(1, v), tp, tysym), xa_tr_dm_list(tail(tail(v)), tp, tysym, None))
        )
    else:
        return v

# Rewrites a typed binder list (`lambda` parameters, `bind` and `mv-let` binders).
def xa_tr_dm_binders(ps, tp, tysym, acc):
    if (ps is None):
        return reverse(acc)
    elif (pairp(ps) is None):
        return xa_tr_rev_onto(acc, ps)
    else:
        return xa_tr_dm_binders(tail(ps), tp, tysym, cons(xa_tr_dm_binder(head(ps), tp, tysym), acc))

# Rewrites a nested `lambda`: its typed parameters, then its optional `-> R` return annotation and body.
def xa_tr_dm_lambda(x, tp, tysym):
    return cons(
        head(x),
        cons(xa_tr_dm_binders(nth(1, x), tp, tysym, None), xa_tr_dm_lam_rest(tail(tail(x)), tp, tysym))
    )

# Rewrites a lambda's optional `-> R` return annotation and then everything after it.
def xa_tr_dm_lam_rest(rest, tp, tysym):
    if (pairp(rest) and symbolp(head(rest)) and al_equal(str(head(rest)), "->") and pairp(tail(rest))):
        return cons(
            head(rest),
            cons(xa_tr_subst_tp(nth(1, rest), tp, tysym), xa_tr_dm_list(tail(tail(rest)), tp, tysym, None))
        )
    else:
        return xa_tr_dm_list(rest, tp, tysym, None)

# Capability clause of an inherited default method, or nil when the trait declares it pure: the clause a `def`
# takes, which names no capability at all for a pure method.
def xa_tr_default_caps(effs):
    if (effs is None):
        return None
    elif (tail(effs) is None):
        return string_to_symbol(head(effs))
    else:
        return xa_tr_syms(effs, None)

# Builds the lowered definition one impl inherits for a defaulted trait method it omits: the trait's own
# parameter names, signature, contracts and body at the impl's target type, under the impl helper name of the
# shared naming contract. Every parameter is concrete there, so Pass B resolves the sibling and supertrait
# method calls of the body to the target's own impls and the inherited method dispatches no more than a
# written one. The trait's `requires`/`ensures`/`decreases` clauses travel with the body, exactly as
# `xa-tr-lower-method` carries them onto a written impl method, and the trait's type parameter is substituted
# through every type annotation the body declares.
def xa_tr_default_def(mrec, tlow, tp, tycomp, tysym, hps, ctx):
    nm = xa_tr_method_sym(tlow, tycomp, nth(0, mrec), hps)
    ps = xa_tr_default_params(nth(2, mrec), tp, tysym, None)
    ret = xa_tr_subst_tp(nth(3, mrec), tp, tysym)
    cap = xa_tr_default_caps(nth(4, mrec))
    ctrs = xa_tr_dm_subst(xa_tr_carry_ctrs(xa_nth_safe(6, mrec), None, None), tp, tysym)
    body = xa_tr_dm_subst(nth(7, mrec), tp, tysym)
    body2 = xa_append_fast(ctrs, body)
    tail_2 = (body2 if (cap is None) else cons(cap, body2))
    return cons(sym("def"), cons(xa_tr_method_hdr(nm, hps), cons(ps, cons(sym("->"), cons(ret, tail_2)))))

# Fails closed when an impl leaves a required trait method unimplemented, and generates the inherited
# definition of every defaulted method it omits.
def xa_tr_inherit_methods(recs, seen, tlow, tp, tdisp, tycomp, tydisp, tysym, hps, ctx, acc):
    if (recs is None):
        return reverse(acc)
    elif al_truthy(xa_sb_has_p(nth(0, head(recs)), seen)):
        return xa_tr_inherit_methods(tail(recs), seen, tlow, tp, tdisp, tycomp, tydisp, tysym, hps, ctx, acc)
    elif (xa_nth_safe(7, head(recs)) is None):
        return xa_tr_inherit_methods(tail(recs), seen, tlow, tp, tdisp, tycomp, tydisp, tysym, hps, ctx, cons(xa_trxu_inherit_x(head(recs), tlow, tp, tdisp, tycomp, tydisp, tysym, hps, ctx), acc))
    else:
        return xa_tr_inherit_methods(tail(recs), seen, tlow, tp, tdisp, tycomp, tydisp, tysym, hps, ctx, cons(xa_tr_default_def(head(recs), tlow, tp, tycomp, tysym, hps, ctx), acc))

# Fail-closed backstop for the naming contract: rejects two distinct `(trait, type, method)` triples that would
# generate one `__xat_impl_` name. The z-encoding of `xa-tr-zenc` is injective, so `(impl (Ord A-B) ...)` and
# `(impl (Ord A_B) ...)` lower to `__xat_impl_ord_az2db_cmp` and `__xat_impl_ord_az5fb_cmp` and this never fires;
# it keeps a later generated `def` from silently answering both dispatch sites should the encoding ever regress.
def xa_tr_chk_impl_name_uniq(mangled, owner, ctx):
    prev = xa_avl_get(("mn:" + mangled), ctx)
    if ((prev is None) or al_equal(tail(prev), owner)):
        return xa_avl_put(("mn:" + mangled), owner, ctx)
    else:
        raise RuntimeError(("Impl error: trait impl methods " + (tail(prev) + (" and " + (owner + (" both generate " + (mangled + "; rename one so the generated names stay distinct")))))))

# Binds each of a trait's methods for one impl target to its generated helper name, checking first that no
# other impl method already claims that name.
def xa_tr_reg_impl_methods(recs, tlow, tyident, tycomp, ctx):
    if (recs is None):
        return ctx
    else:
        m = nth(0, head(recs))
        owner = xa_tr_k3(tlow, tyident, m)
        mangled = xa_tr_impl_name_c(tlow, tycomp, m)
        ctx1 = xa_tr_chk_impl_name_uniq(mangled, owner, ctx)
        return xa_tr_reg_impl_methods(tail(recs), tlow, tyident, tycomp, xa_avl_put(("im:" + owner), mangled, ctx1))

# Records one impl of the program for the supertrait check that runs once the whole top level is lowered.
def xa_tr_note_impl(tlow, tdisp, tysym, tydisp, pat, ctx):
    return xa_avl_put(" ?impls", cons([tlow, tdisp, tysym, tydisp, pat], xa_tr_impl_notes(ctx)), ctx)

# The impl records noted so far, in reverse declaration order.
def xa_tr_impl_notes(ctx):
    h = xa_avl_get(" ?impls", ctx)
    if (h is None):
        return None
    else:
        return tail(h)

# Validates one `(impl (Trait Type) (def method ...) ...)` and returns `(lowered-defs . ctx)`. The target is a
# named type: a structured one such as `(list i64)` is implemented through a parameterized impl of its
# constructor (`xa-tr-lower-pimpl`), which keeps one impl per trait and constructor and so keeps coherence
# decidable without an overlap search.
def xa_tr_lower_impl(f, ctx):
    hdr = (nth(1, f) if pairp(tail(f)) else None)
    _sh = (
        True
        if (al_truthy(xa_proper_list_p(f)) and
            pairp(hdr) and
            al_truthy(xa_proper_list_p(hdr)) and
            symbolp(head(hdr)) and
            pairp(tail(hdr)) and
            (tail(tail(hdr)) is None))
        else raise_err("Impl error: expected (impl (Trait Type) (def method ((x T) ...) -> R body) ...)")
    )
    tdisp = str(head(hdr))
    tlow = string_downcase(tdisp)
    trhit = xa_avl_get(("t:" + tlow), ctx)
    _tk = (raise_err(("Impl error: unknown trait " + tdisp)) if (trhit is None) else True)
    trec = tail(trhit)
    tysym = nth(1, hdr)
    tydisp = xa_tr_ty_show(tysym)
    tylow = xa_tr_tyname(tysym)
    tyhit = (None if (tylow is None) else xa_avl_get(("ty:" + tylow), ctx))
    _tyk = (
        True
        if ((al_truthy(tylow) and al_truthy(xa_tr_prim_type_p(tylow))) or (not (tyhit is None)))
        else raise_err(("Impl error: invalid target type " + (tydisp + (" for trait " + (tdisp + "; a structured target is implemented by (impl ((a Trait) ...) (Trait (C a ...)) ...)")))))
    )
    tycomp = xa_tr_zenc(tylow)
    ikey = ("i:" + xa_tr_k2(tlow, tylow))
    _dup = (
        raise_err(("Impl error: duplicate impl of trait " + (tdisp + (" for " + tydisp))))
        if al_truthy(xa_sb_has_p(ikey, ctx))
        else True
    )
    ds = tail(tail(f))
    _d0 = (
        True
        if pairp(ds)
        else raise_err(("Impl error: impl of trait " + (tdisp + (" for " + (tydisp + " has no methods")))))
    )
    lr = xa_tr_lower_methods(ds, trec, tlow, tdisp, tycomp, tydisp, tysym, None, None, None, ctx)
    inh = xa_tr_inherit_methods(nth(2, trec), tail(lr), tlow, nth(1, trec), tdisp, tycomp, tydisp, tysym, None, ctx, None)
    ctx1 = xa_avl_put(ikey, tydisp, ctx)
    return cons(
        xa_append_fast(head(lr), inh),
        xa_tr_reg_impl_methods(nth(2, trec), tlow, tylow, tycomp, xa_tr_note_impl(tlow, tdisp, tysym, tydisp, None, xa_tr_note_inherited(inh, xa_tr_name_mod(tlow), ctx1)))
    )

# Tests whether an `(impl ...)` form is parameterized: its second element is the trait application and its
# first the type-parameter list, where a concrete impl already holds a method definition.
def xa_tr_pimpl_form_p(f):
    return xa_trmp_pimpl_form_p(f)

# Parses the type-parameter list of a parameterized impl into `((name Trait ...) ...)` in declaration order,
# accepting a bare `a` for an unconstrained parameter and `(a Ord ...)` for a constrained one.
def xa_tr_pimpl_tps(xs, disp, seen, acc):
    if (xs is None):
        return reverse(acc)
    elif (pairp(xs) is None):
        raise RuntimeError(("Impl error: malformed type parameter list of impl of trait " + disp))
    else:
        p = head(xs)
        s = (p if (symbolp(p) and (not (p is None))) else (head(p) if (pairp(p) and al_truthy(xa_proper_list_p(p)) and symbolp(head(p)) and (not (head(p) is None))) else raise_err(("Impl error: malformed type parameter list of impl of trait " + disp))))
        nm = string_downcase(str(s))
        _v = (
            raise_err(("Impl error: invalid type parameter " + (str(s) + (" of impl of trait " + disp))))
            if (al_truthy(xa_prim_type_name_p(nm)) or
                al_truthy(xa_sym_bang_p(s)) or
                (string_find(str(s), "/", 0) >= 0) or
                al_truthy(xa_sb_has_p(nm, seen)))
            else True
        )
        ts = (xa_tr_cnames(tail(p), ("impl of trait " + disp), str(s), None) if pairp(p) else None)
        return xa_tr_pimpl_tps(tail(xs), disp, xa_avl_put(nm, True, seen), cons(cons(nm, ts), acc))

# Header type parameters of the templates one parameterized impl lowers to, mirroring its own declaration.
def xa_tr_pimpl_hps(tps, acc):
    if (tps is None):
        return reverse(acc)
    else:
        p = head(tps)
        return xa_tr_pimpl_hps(tail(tps), cons(
            (
                string_to_symbol(head(p))
                if (tail(p) is None)
                else cons(string_to_symbol(head(p)), xa_tr_syms(tail(p), None))
            ),
            acc
        ))

# Lowercase names of the target arguments of a parameterized impl `(C a b)`, or nil when any argument is not a
# distinct type parameter the impl declares: a blanket impl abstracts over its whole target, never over part.
def xa_tr_targ_names(xs, tps, seen, acc):
    if (xs is None):
        return reverse(acc)
    elif (pairp(xs) is None):
        return None
    elif ((symbolp(head(xs)) and al_bool((not (head(xs) is None)))) is None):
        return None
    else:
        nm = string_downcase(str(head(xs)))
        if ((xa_tr_cp_member_p(nm, tps) is None) or al_truthy(xa_sb_has_p(nm, seen))):
            return None
        else:
            return xa_tr_targ_names(tail(xs), tps, xa_avl_put(nm, True, seen), cons(nm, acc))

# Validates every constraint of a parameterized impl's type parameters against the declared traits.
def xa_tr_chk_pimpl_tps(tps, disp, ctx):
    if (tps is None):
        return True
    else:
        _c = xa_tr_chk_traits(tail(head(tps)), head(head(tps)), ("impl of trait " + disp), ctx)
        return xa_tr_chk_pimpl_tps(tail(tps), disp, ctx)

# Validates one `(impl ((a Trait) ...) (Trait (C a ...)) (def method ...) ...)` and returns
# `(method-templates . ctx)`. Coherence is enforced here: one parameterized impl per trait and constructor,
# and never alongside a concrete impl of the same trait for a target of that constructor.
def xa_tr_lower_pimpl(f, ctx):
    tpsraw = nth(1, f)
    hdr = nth(2, f)
    _sh = (
        True
        if (al_truthy(xa_proper_list_p(f)) and
            al_truthy(xa_proper_list_p(hdr)) and
            symbolp(head(hdr)) and
            pairp(tail(hdr)) and
            (tail(tail(hdr)) is None))
        else raise_err("Impl error: expected (impl ((a Trait) ...) (Trait (C a ...)) (def method ...) ...)")
    )
    tdisp = str(head(hdr))
    tlow = string_downcase(tdisp)
    trhit = xa_avl_get(("t:" + tlow), ctx)
    _tk = (raise_err(("Impl error: unknown trait " + tdisp)) if (trhit is None) else True)
    trec = tail(trhit)
    psplit = xa_tref_pimpl_split(tpsraw, tdisp, None, None, None)
    tps0 = xa_tr_pimpl_tps(head(psplit), tdisp, None, None)
    _ct = xa_tr_chk_pimpl_tps(tps0, tdisp, ctx)
    _cs = xa_tref_chk_shorthand(tps0, ("impl of trait " + tdisp), ctx)
    wcons = xa_tref_wcons(nth(2, psplit), nth(1, psplit), ("impl of trait " + tdisp), ctx, None)
    _dt = xa_tref_chk_determined(nth(1, psplit), wcons, tdisp)
    tps = xa_tref_merge_ivars(tps0, wcons, None)
    tysym = nth(1, hdr)
    tydisp = xa_tr_ty_show(tysym)
    _tc = (
        True
        if (pairp(tysym) and
            al_truthy(xa_proper_list_p(tysym)) and
            symbolp(head(tysym)) and
            (not (head(tysym) is None)) and
            pairp(tail(tysym)))
        else raise_err(("Impl error: invalid target type " + (tydisp + (" for trait " + tdisp))))
    )
    chead = string_downcase(str(head(tysym)))
    targs = xa_tr_targ_names(tail(tysym), tps, None, None)
    _ta = (
        True
        if (al_truthy(targs) and al_equal(xa_list_len(targs), xa_list_len(tps)))
        else raise_err(("Impl error: target " + (tydisp + (" of trait " + (tdisp + " must apply its constructor to each declared type parameter exactly once")))))
    )
    _ca = xa_tr_chk_ctor(chead, xa_list_len(targs), tdisp, tydisp, ctx)
    pkey = ("p:" + xa_tr_k2(tlow, chead))
    _dup = (
        raise_err(("Impl error: overlapping impls of trait " + (tdisp + (" for " + (tydisp + " and for an earlier target of the same constructor")))))
        if al_truthy(xa_sb_has_p(pkey, ctx))
        else True
    )
    hps = xa_tref_pimpl_hps(xa_tr_pimpl_hps(tps0, None), nth(1, psplit), nth(2, psplit))
    hcomp = xa_tr_zenc(chead)
    ds = tail(tail(tail(f)))
    _d0 = (
        True
        if pairp(ds)
        else raise_err(("Impl error: impl of trait " + (tdisp + (" for " + (tydisp + " has no methods")))))
    )
    lr = xa_tr_lower_methods(ds, trec, tlow, tdisp, hcomp, tydisp, tysym, hps, None, None, ctx)
    inh = xa_tr_inherit_methods(nth(2, trec), tail(lr), tlow, nth(1, trec), tdisp, hcomp, tydisp, tysym, hps, ctx, None)
    ctx1 = xa_avl_put(pkey, [tps, targs, tysym, tydisp], ctx)
    return cons(
        xa_append_fast(head(lr), inh),
        xa_tr_note_impl(tlow, tdisp, tysym, tydisp, tps, xa_tr_note_inherited(inh, xa_tr_name_mod(tlow), ctx1))
    )

# Tests whether any header parameter carries a `(a Trait ...)` constraint list.
def xa_tr_cparam_list_p(ps):
    if (ps is None):
        return None
    elif (pairp(ps) is None):
        return None
    elif pairp(head(ps)):
        return True
    elif (symbolp(head(ps)) and
        (not (head(ps) is None)) and
        al_equal(string_downcase(str(head(ps))), ":where")):
        return True
    else:
        return xa_tr_cparam_list_p(tail(ps))

# Tests whether a `def` header declares at least one trait-constrained type parameter.
def xa_tr_cparam_hdr_p(hdr):
    if (pairp(hdr) and al_truthy(xa_proper_list_p(hdr))):
        return xa_tr_cparam_list_p(tail(hdr))
    else:
        return None

# Lowercase name a `def`/`def-`/`defun`/`defun-local` header declares, or nil for a malformed header; both the
# plain `(def f ...)` and the generic `(def (f a) ...)` spellings are accepted without validating them yet.
def xa_tr_def_name(f):
    nm = xa_def_hdr_name(nth(1, f))
    if ((nm is None) or (symbolp(nm) is None)):
        return None
    else:
        return string_downcase(str(nm))

# Tests whether a name intrudes on the `__xat_` namespace the trait lowering owns (impl helpers
# `__xat_impl_<trait>_<type>_<method>`, specializations `<fn>__xat_<type>...` and template checks).
def xa_tr_reserved_name_p(nm):
    if (nm is None):
        return None
    else:
        return al_bool((string_find(nm, "__xat_", 0) >= 0))

# Lowercase names of the fields of a struct or of one ADT variant (`f` or `(f T)` entries): every generated
# accessor and updater name is derived from one of them.
def xa_tr_field_names(fields, acc):
    if (pairp(fields) is None):
        return acc
    else:
        fl = head(fields)
        nm = (string_downcase(str(fl)) if (symbolp(fl) and (not (fl is None))) else (string_downcase(str(head(fl))) if (pairp(fl) and symbolp(head(fl)) and (not (head(fl) is None))) else None))
        return xa_tr_field_names(tail(fields), (acc if (nm is None) else cons(nm, acc)))

# Lowercase names the variants of one `data` declaration bind: each constructor and its field names.
def xa_tr_variant_names(vars, acc):
    if (pairp(vars) is None):
        return acc
    else:
        v = head(vars)
        return xa_tr_variant_names(tail(vars), (cons(string_downcase(str(v)), acc) if (symbolp(v) and (not (v is None))) else (xa_tr_field_names(tail(v), cons(string_downcase(str(head(v))), acc)) if (pairp(v) and symbolp(head(v)) and (not (head(v) is None))) else acc)))

# Lowercase names of the methods a trait declaration introduces as global call names, a default method's own
# name included (its entry is headed by the `def` keyword, not by the method name).
def xa_tr_method_names(ms, acc):
    if (pairp(ms) is None):
        return acc
    else:
        return xa_tr_method_names(tail(ms), xa_tr_cons_method_name(head(ms), acc))

# Name one trait body entry binds as a global call name, or the accumulator unchanged for an entry that binds
# none (the `:super` keyword and the supertrait clauses that follow it).
def xa_tr_cons_method_name(m, acc):
    if al_truthy(xa_tr_dmethod_p(m)):
        return cons(string_downcase(str(nth(1, m))), acc)
    elif (pairp(m) and symbolp(head(m)) and (not (head(m) is None))):
        return cons(string_downcase(str(head(m))), acc)
    else:
        return acc

# Lowercase names one top-level form binds: a definition, macro, FFI import or `defvar` name, a struct or ADT
# with its fields, variants and variant fields, a type alias, or a trait with its methods. A form left wrapped
# by module flattening is read through its `__xa_mod_top` wrapper. Every name a generated helper (`make-`, `-p`,
# accessor, updater, constructor) can be derived from is included.
def xa_tr_binder_names(f):
    if ((pairp(f) and (symbolp(head(f)) and pairp(tail(f)))) is None):
        return None
    else:
        hn = string_downcase(str(head(f)))
        disp = xa_tr_hdr_disp(nth(1, f))
        if al_equal(hn, "__xa_mod_top"):
            if pairp(tail(tail(f))):
                return xa_tr_binder_names(nth(2, f))
            else:
                return None
        elif al_truthy(xa_str_in(hn, "def", "def-", "defun", "defun-local")):
            nm = xa_tr_def_name(f)
            if (nm is None):
                return None
            else:
                return [nm]
        elif al_truthy(xa_str_in(hn, "defmacro", "extern-c", "defvar")):
            if (symbolp(nth(1, f)) and (not (nth(1, f) is None))):
                return [string_downcase(str(nth(1, f)))]
            else:
                return None
        elif (disp is None):
            return None
        elif al_truthy(xa_str_in(hn, "struct", "defstruct")):
            return xa_tr_field_names(tail(tail(f)), [string_downcase(disp)])
        elif al_equal(hn, "data"):
            return xa_tr_variant_names(tail(tail(f)), [string_downcase(disp)])
        elif al_equal(hn, "type"):
            return [string_downcase(disp)]
        elif al_equal(hn, "trait"):
            return xa_tr_method_names(tail(tail(f)), [string_downcase(disp)])
        else:
            return None

# First name of a list that intrudes on the reserved `__xat_` namespace, or nil.
def xa_tr_first_reserved(nms):
    if (nms is None):
        return None
    elif al_truthy(xa_tr_reserved_name_p(head(nms))):
        return head(nms)
    else:
        return xa_tr_first_reserved(tail(nms))

# Fails closed before the trait passes lower anything when user source binds a `__xat_` name at the top level:
# a definition, an ADT constructor or field, a struct, macro, FFI import or alias so named would otherwise
# silently take the place of a generated impl helper or specialization. Only binders are rejected, so a program
# may still call a generated name by the shared naming contract.
def xa_tr_chk_reserved(forms):
    if (forms is None):
        return True
    else:
        bad = xa_tr_first_reserved(xa_tr_binder_names(head(forms)))
        if (bad is None):
            return xa_tr_chk_reserved(tail(forms))
        else:
            raise RuntimeError(("Trait error: forbidden internal compiler name " + (bad + ": the __xat_ prefix is reserved for trait lowering")))

# Detects forms the compiler itself prepared: the embedded stdlib region `(__xa_std_begin)` is only added by
# `xa-prep-std-forms` after a full expansion, and user source can never spell an `__xa_` form. The sandbox and
# JIT front ends re-scan their own expansion through `xa-scan-top-loop`, so this marks a second run in which
# every `__xat_` definition is a helper the first run generated.
def xa_tr_prepared_p(forms):
    if (forms is None):
        return None
    elif (pairp(head(forms)) and al_equal(head(head(forms)), sym("__xa_std_begin"))):
        return True
    else:
        return xa_tr_prepared_p(tail(forms))

# Scans the top level for trait syntax, constrained generic headers, or a binder taking a reserved name.
def xa_tr_needs_loop(forms):
    if (forms is None):
        return None
    else:
        f = head(forms)
        if (pairp(f) and symbolp(head(f)) and pairp(tail(f))):
            hn = string_downcase(str(head(f)))
            if (al_equal(hn, "trait") or al_equal(hn, "impl")):
                return True
            elif (al_truthy(xa_str_in(hn, "def", "def-", "defun", "defun-local")) and
                al_truthy(xa_tr_cparam_hdr_p(nth(1, f)))):
                return True
            elif (not (xa_tr_first_reserved(xa_tr_binder_names(f)) is None)):
                return True
            elif al_truthy(xa_trdyn_needs_p([f], 0)):
                return True
            else:
                return xa_tr_needs_loop(tail(forms))
        else:
            return xa_tr_needs_loop(tail(forms))

# Whole-program gate: both trait passes are skipped unless the program uses the feature at all. A binder taking
# a reserved `__xat_` name counts, so Pass A reaches it and rejects it even in a trait-free program. Forms the
# compiler already expanded (`xa-tr-prepared-p`) never need the passes again: re-running Pass A there would
# reject the impl helpers and specializations the first run generated, so the passes are idempotent.
def xa_tr_needs_p(forms):
    if al_truthy(xa_tr_prepared_p(forms)):
        return None
    else:
        return xa_tr_needs_loop(forms)

# Separate-compilation gate: a unit with no trait syntax of its own still needs both passes when a sibling's
# XIF1 preamble carries trait or impl metadata, which is the only way its trait-method calls resolve.
def xa_tr_ifm_needs_p(ifm):
    if (ifm is None):
        return None
    else:
        f = head(ifm)
        if (pairp(f) and
            symbolp(head(f)) and
            al_truthy(xa_str_in(
                string_downcase(str(head(f))),
                "__xa_trait_meta",
                "__xa_impl_meta",
                "__xa_trait_meta2",
                "__xa_impl_meta2"
            ))):
            return True
        else:
            return xa_tr_ifm_needs_p(tail(ifm))

# Module a surface `(impl ...)` block was written in: the prefix module flattening gave its method definitions,
# or nil for an impl written at the top level. The lowered helpers of a module's impl keep that module's
# privacy, so its methods may call the module's own private helpers exactly as its functions do.
def xa_tr_impl_owner(f):
    return xa_tr_impl_owner_loop(tail(f))

# First module prefix a method definition inside an impl block carries, skipping the header forms that
# precede it (a parameterized impl writes its type parameters and target before the first `def`).
def xa_tr_impl_owner_loop(xs):
    if (pairp(xs) is None):
        return None
    elif (pairp(head(xs)) and
        symbolp(head(head(xs))) and
        (not (head(head(xs)) is None)) and
        al_truthy(xa_str_in(string_downcase(str(head(head(xs)))), "def", "defun", "def-", "defun-local")) and
        pairp(tail(head(xs))) and
        symbolp(nth(1, head(xs))) and
        (not (nth(1, head(xs)) is None))):
        return xa_tr_name_mod(string_downcase(str(nth(1, head(xs)))))
    else:
        return xa_tr_impl_owner_loop(tail(xs))

# Records the module that wrote one impl against each helper its methods lowered to, under the `io:` keys
# `xa-tr-own-privs` reads back. The helpers carry the shared global naming contract, so their own names cannot
# say which module's private helpers their bodies may call.
def xa_tr_note_owners(ds, owner, ctx):
    if (ds is None):
        return ctx
    else:
        nm = xa_tr_def_name(head(ds))
        return xa_tr_note_owners(tail(ds), owner, (
            ctx
            if ((nm is None) or al_truthy(xa_sb_has_p(("io:" + nm), ctx)))
            else xa_avl_put(("io:" + nm), owner, ctx)
        ))

# Records the trait's own module as the owner of every default method body an impl inherits. That body is the
# trait declaration's code, copied verbatim from inside `(module m ...)`, so it keeps the privacy of the
# module that wrote it and may call that module's `def-` helpers even when the impl itself is written outside
# `m`. A written impl method records the module that wrote the impl instead, which `xa-tr-lower-loop` does
# afterwards and which never overwrites an owner recorded here.
def xa_tr_note_inherited(ds, tmod, ctx):
    if (tmod is None):
        return ctx
    else:
        return xa_tr_note_owners(ds, tmod, ctx)

# Rewrites the program, dropping trait declarations and replacing each impl with its lowered methods.
def xa_tr_lower_loop(forms, ctx, acc):
    if (forms is None):
        return cons(reverse(acc), ctx)
    else:
        f = head(forms)
        if (pairp(f) and symbolp(head(f))):
            hn = string_downcase(str(head(f)))
            if al_equal(hn, "trait"):
                return xa_tr_lower_loop(tail(forms), ctx, acc)
            elif al_equal(hn, "impl"):
                _rt = xa_trmp_chk_rec_targets(f, ctx)
                r = (xa_trmp_lower_impl(f, ctx) if al_truthy(xa_trmp_impl_form_p(f, ctx)) else (xa_tr_lower_pimpl(f, ctx) if al_truthy(xa_tr_pimpl_form_p(f)) else xa_tr_lower_impl(f, ctx)))
                own = xa_tr_impl_owner(f)
                ctx1 = (tail(r) if (own is None) else xa_tr_note_owners(head(r), own, tail(r)))
                return xa_tr_lower_loop(tail(forms), ctx1, xa_append_fast(reverse(head(r)), acc))
            else:
                return xa_tr_lower_loop(tail(forms), ctx, cons(f, acc))
        else:
            return xa_tr_lower_loop(tail(forms), ctx, cons(f, acc))

# Tests whether a type implements a trait through a registered impl of its exact shape, or through the
# parameterized impl of its constructor: the structural coherence question a supertrait obligation asks.
def xa_tr_has_any_impl_p(tlow, ty, ctx):
    ident = xa_tr_ty_ident(ty)
    head_2 = xa_tr_ty_head(ty)
    return al_or(
        (xa_sb_has_p(("i:" + xa_tr_k2(tlow, ident)), ctx) if al_truthy(ident) else None),
        lambda: (
            (xa_sb_has_p(("p:" + xa_tr_k2(tlow, head_2)), ctx) if al_truthy(head_2) else None)
            if pairp(ty)
            else None
        )
    )

# Fails closed when one impl's target type implements the trait but not every supertrait the trait requires.
def xa_tr_chk_super_list(ss, rec, ctx):
    if (ss is None):
        return True
    elif al_truthy(xa_tr_super_ok_p(head(ss), rec, ctx)):
        return xa_tr_chk_super_list(tail(ss), rec, ctx)
    else:
        raise RuntimeError(("Impl error: type " + (nth(3, rec) + (" must implement supertrait " + (xa_tr_trait_disp(head(ss), ctx) + (" required by " + nth(1, rec)))))))

# Tests one supertrait obligation of one impl. A concrete impl asks only whether its target implements the
# supertrait; a parameterized impl is held to the same obligation structurally, over its whole constructor.
def xa_tr_super_ok_p(slow, rec, ctx):
    ty = nth(2, rec)
    cps = xa_nth_safe(4, rec)
    if (cps is None):
        return xa_tr_has_any_impl_p(slow, ty, ctx)
    else:
        return xa_tr_psuper_ok_p(slow, ty, cps, ctx)

# Tests the supertrait obligation of a parameterized impl `(impl ((a Bounds) ...) (Trait (C a ...)) ...)`.
# A concrete impl of the exact target satisfies it; otherwise the supertrait needs a parameterized impl of
# the same constructor whose own element constraints this impl's bounds already entail. That is what rejects
# `(impl (a) (Ord (list a)) ...)` beside `(impl ((a Eq)) (Eq (list a)) ...)`: the unconstrained `a` cannot
# promise the `Eq a` the supertrait's impl demands, so no `Eq (list a)` exists for every `a`.
def xa_tr_psuper_ok_p(slow, ty, cps, ctx):
    ident = xa_tr_ty_ident(ty)
    head_2 = (xa_tr_ty_head(ty) if (pairp(ty) and al_truthy(xa_proper_list_p(ty))) else None)
    hit = (None if (head_2 is None) else xa_avl_get(("p:" + xa_tr_k2(slow, head_2)), ctx))
    if (al_truthy(ident) and al_truthy(xa_sb_has_p(("i:" + xa_tr_k2(slow, ident)), ctx))):
        return True
    elif (hit is None):
        return None
    else:
        return xa_tr_entail_args(nth(0, tail(hit)), tail(ty), cps, ctx)

# Tests that every element constraint the supertrait's parameterized impl places on its type argument in one
# position is already carried by the bound this impl declares on the parameter in that position.
def xa_tr_entail_args(stps, targs, cps, ctx):
    if (stps is None):
        return True
    elif (pairp(targs) is None):
        return None
    elif al_truthy(xa_tr_entail_one(tail(head(stps)), head(targs), cps, ctx)):
        return xa_tr_entail_args(tail(stps), tail(targs), cps, ctx)
    else:
        return None

# Tests that the bounds this impl declares on one of its type parameters cover every trait `need` lists, the
# supertrait closure of those bounds included.
def xa_tr_entail_one(need, a, cps, ctx):
    nm = (string_downcase(str(a)) if (symbolp(a) and (not (a is None))) else None)
    hit = (None if (nm is None) else xa_tr_cp_assoc(nm, cps))
    have = (None if (hit is None) else xa_tr_low_list(xa_tr_close_bounds(tail(hit), ctx), None))
    return xa_tr_traits_cover_p(xa_tr_low_list(need, None), have)

# The `(name . bounds)` entry one type parameter has in a constraint list, or nil when it is not there.
def xa_tr_cp_assoc(nm, cps):
    if (cps is None):
        return None
    elif al_equal(nm, head(head(cps))):
        return head(cps)
    else:
        return xa_tr_cp_assoc(nm, tail(cps))

# Tests that every lowercase trait name of `need` occurs in `have`.
def xa_tr_traits_cover_p(need, have):
    if (need is None):
        return True
    elif al_truthy(xa_tr_eff_member_p(head(need), have)):
        return xa_tr_traits_cover_p(tail(need), have)
    else:
        return None

# Checks the supertrait obligation of every impl the unit lowered, concrete and parameterized alike. It runs
# once the whole top level is lowered, so an `(impl (Eq T) ...)` may be written after the `(impl (Ord T) ...)`
# whose supertrait it satisfies, and a parameterized target is satisfied by a parameterized supertrait impl of
# the same constructor.
def xa_tr_chk_supers(notes, ctx):
    if (notes is None):
        return True
    else:
        _c = xa_tr_chk_super_list(xa_tr_all_supers(nth(0, head(notes)), ctx), head(notes), ctx)
        return xa_tr_chk_supers(tail(notes), ctx)

# Pass A entry point: `(forms . ctx)` with traits validated, impls lowered and declarations removed. The unit's ADT
# variants ride in the context for the carried-contract capture check (`xa-tr-ref-tn`).
def xa_tr_pass_a(forms, seedctx):
    _rsv = xa_tr_chk_reserved(forms)
    ctx00 = xa_tr_alias_env(forms, seedctx)
    ctx0 = xa_avl_put(" ?rtn", xa_ref_collect_vars(forms, None), ctx00)
    r = xa_trdyn_pass_a(
        forms,
        xa_tr_lower_loop(forms, xa_tr_collect_traits(forms, xa_tr_collect_types(forms, ctx0)), None)
    )
    _sup = xa_tr_chk_supers(xa_tr_impl_notes(tail(r)), tail(r))
    _msup = xa_trmp_chk_supers(xa_trmp_notes(tail(r)), tail(r))
    return xa_trxu_pass_a_post(forms, r)

# Renders one trait method as its metadata tuple `(<method> ((<param> <type>) ...) <ret> (<effect> ...))`, with a
# fifth `((requires ...) (ensures ...) ...)` slot when the method declares contracts, so an impl in a sibling
# unit carries the trait's contracts exactly as an impl in the declaring unit does.
def xa_tr_meta_methods(recs, acc):
    if (recs is None):
        return reverse(acc)
    else:
        r = head(recs)
        ctrs = xa_nth_safe(6, r)
        base = [nth(1, r), xa_tr_meta_params(nth(2, r), None), nth(3, r), nth(4, r)]
        return xa_tr_meta_methods(tail(recs), cons((base if (ctrs is None) else xa_append_fast(base, [ctrs])), acc))

# Renders a trait method's parameters as `(<name> <type>)` lists, the one shape the XIF1 line protocol, the
# linker's validator and `xa-tr-seed-params` all agree on (the trait table's own `(name . type)` pairs never
# cross a unit boundary).
def xa_tr_meta_params(ps, acc):
    if (pairp(ps) is None):
        return reverse(acc)
    else:
        return xa_tr_meta_params(tail(ps), cons([head(head(ps)), tail(head(ps))], acc))

# Rebuilds the `(name . type)` parameter pairs of a seeded trait method from its metadata tuple.
def xa_tr_seed_params(ps, acc):
    if (pairp(ps) is None):
        return reverse(acc)
    else:
        return xa_tr_seed_params(tail(ps), cons(cons(nth(0, head(ps)), nth(1, head(ps))), acc))

# Metadata record of one trait the unit declares itself, read back from the validated trait table. A trait
# with supertraits carries them in a sixth slot, so a sibling unit's `(impl (Ord T) ...)` is held to the same
# supertrait obligation as one written beside the declaration; a trait with none keeps the five-slot record.
def xa_tr_trait_meta(tlow, ctx):
    hit = xa_avl_get(("t:" + tlow), ctx)
    if (hit is None):
        return None
    else:
        v = tail(hit)
        sup = xa_nth_safe(3, v)
        base = [sym("__xa_trait_meta"), tlow, nth(0, v), nth(1, v), xa_tr_meta_methods(nth(2, v), None)]
        if (sup is None):
            return base
        else:
            return xa_append_fast(base, [sup])

# Metadata record of one impl the unit provides, naming each method it defines under the shared mangling contract,
# read from the impl block itself rather than the trait table. A parameterized impl passes its type-parameter list as `bp`: its record names the target CONSTRUCTOR, lists the `__xat_bimpl_` templates and carries a fifth constraint slot, so the linker rejects two units implementing one trait for one whole constructor.
def xa_tr_impl_meta(f, tlow, tylow, bp):
    ms = (
        None
        if (tylow is None)
        else xa_tr_impl_meta_methods((tail(tail(tail(f))) if al_truthy(bp) else tail(tail(f))), tlow, tylow, bp, None)
    )
    if (ms is None):
        return None
    elif al_truthy(bp):
        return [sym("__xa_impl_meta"), tlow, tylow, ms, xa_tr_bimpl_cons(bp, None)]
    else:
        return [sym("__xa_impl_meta"), tlow, tylow, ms]

# Collects the `(<method> <mangled>)` pairs of the methods one impl block defines.
def xa_tr_impl_meta_methods(ds, tlow, tylow, bp, acc):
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
                al_truthy(xa_str_in(string_downcase(str(head(d))), "def", "defun", "def-", "defun-local")))
            else None
        )
        return xa_tr_impl_meta_methods(tail(ds), tlow, tylow, bp, (
            acc
            if (nm is None)
            else cons(
                [
                    nm,
                    (
                        xa_tr_bimpl_name(tlow, xa_tr_zenc(tylow), nm)
                        if al_truthy(bp)
                        else xa_tr_impl_name(tlow, tylow, nm)
                    )
                ],
                acc
            )
        ))

# Walks the unit's own top level, emitting one metadata record per `trait` and per `impl` it declares. A trait
# or impl seeded from a sibling's interface is deliberately not re-emitted: exactly one unit owns each, which
# is what lets the linker reject a duplicate across units.
def xa_tr_metas_loop(forms, ctx, acc):
    if (forms is None):
        return reverse(acc)
    else:
        f = head(forms)
        if (pairp(f) and symbolp(head(f)) and pairp(tail(f))):
            hn = string_downcase(str(head(f)))
            hdr = nth(1, f)
            hok = (pairp(hdr) and symbolp(head(hdr)))
            if (al_equal(hn, "trait") and al_truthy(hok)):
                return xa_tr_metas_loop(tail(forms), ctx, xa_tr_cons_meta(xa_trmp_trait_meta_any(string_downcase(str(head(hdr))), ctx), acc))
            elif al_equal(hn, "impl"):
                return xa_tr_metas_loop(tail(forms), ctx, xa_tr_cons_meta(xa_trmp_impl_meta_any(f, hdr, ctx), acc))
            else:
                return xa_tr_metas_loop(tail(forms), ctx, acc)
        else:
            return xa_tr_metas_loop(tail(forms), ctx, acc)

# Accumulates one metadata record, dropping the nil a malformed declaration yields (the unit's own compile
# reports it; interface derivation never turns a diagnostic into a crash).
def xa_tr_cons_meta(m, acc):
    if (m is None):
        return acc
    else:
        return cons(m, acc)

# Exposes a unit's own trait and impl metadata for cross-unit seeding, nil for the common unit that declares
# neither. `xa-xao-iface` emits each record as an XIF1 `M` line.
def xa_tr_metas(forms):
    if (xa_tr_decl_p(forms) is None):
        return None
    else:
        return xa_tr_metas_loop(forms, xa_tr_collect_traits(forms, xa_avl_put(" ?iface", True, xa_tr_alias_env(forms, None))), None)

# Cheap gate: does the unit declare any `trait` or `impl` of its own?
def xa_tr_decl_p(forms):
    if (forms is None):
        return None
    elif (pairp(head(forms)) and
        symbolp(head(head(forms))) and
        pairp(tail(head(forms))) and
        al_truthy(xa_str_in(string_downcase(str(head(head(forms)))), "trait", "impl"))):
        return True
    else:
        return xa_tr_decl_p(tail(forms))

# Rebuilds the trait table of a sibling unit from its `__xa_trait_meta` records, the supertraits of its
# optional sixth slot included, so a supertrait obligation a sibling unit declared is enforced on an impl
# written here exactly as on one written beside the declaration.
def xa_tr_seed_trait(f, ctx):
    tlow = nth(1, f)
    recs = xa_tr_seed_methods(nth(4, f), nth(3, f), None)
    sup = xa_tr_seed_supers(xa_nth_safe(5, f), None)
    ctx1 = xa_avl_put(("t:" + tlow), [nth(2, f), nth(3, f), recs, sup], ctx)
    return xa_tr_add_methods(recs, tlow, ctx1)

# Lowercases the supertrait names of a seeded trait record; the trait table holds every trait name lowercased.
def xa_tr_seed_supers(ss, acc):
    if (pairp(ss) is None):
        return reverse(acc)
    elif stringp(head(ss)):
        return xa_tr_seed_supers(tail(ss), cons(string_downcase(head(ss)), acc))
    else:
        return xa_tr_seed_supers(tail(ss), acc)

# Rebuilds the method records of a seeded trait, recomputing each dispatch index and keeping the contracts its
# optional fifth slot carries.
def xa_tr_seed_methods(ms, tp, acc):
    if (ms is None):
        return reverse(acc)
    else:
        m = head(ms)
        ps = xa_tr_seed_params(nth(1, m), None)
        return xa_tr_seed_methods(tail(ms), tp, cons(
            [
                string_downcase(nth(0, m)),
                nth(0, m),
                ps,
                nth(2, m),
                nth(3, m),
                xa_tr_disp_idx(ps, tp, 0),
                xa_nth_safe(4, m)
            ],
            acc
        ))

# Registers one seeded `__xa_impl_meta` record so its methods dispatch like a local impl. Seeded impls always name a
# plain type, so the mangled component is that name's own z-encoding; a 5-slot blanket-impl coherence record names a constructor, not a type, and seeds nothing (the linker alone enforces it).
def xa_tr_seed_impl(f, ctx):
    trhit = xa_avl_get(("t:" + nth(1, f)), ctx)
    if ((trhit is None) or al_equal(xa_list_len(f), 5)):
        return ctx
    else:
        return xa_trmp_seed_note_old(
            f,
            tail(trhit),
            xa_tr_reg_impl_methods(nth(2, tail(trhit)), nth(1, f), nth(2, f), xa_tr_zenc(nth(2, f)), xa_avl_put(("i:" + xa_tr_k2(nth(1, f), nth(2, f))), nth(2, f), ctx))
        )

# Tests whether a metadata slot holds a non-empty string, the shape every name slot of a trait or impl record
# must take before it may seed this unit's trait table.
def xa_tr_meta_str_p(x):
    return (stringp(x) and al_bool((al_len(x) > 0)))

# Validates the `(("<param>" <type>) ...)` parameter list of one seeded trait method.
def xa_tr_valid_params_p(ps):
    if (ps is None):
        return True
    elif (pairp(ps) is None):
        return None
    elif (pairp(head(ps)) and
        al_truthy(xa_proper_list_p(head(ps))) and
        al_equal(xa_list_len(head(ps)), 2) and
        al_truthy(xa_tr_meta_str_p(head(head(ps))))):
        return xa_tr_valid_params_p(tail(ps))
    else:
        return None

# Validates the effect clause of one seeded trait method: a list of lowercase effect names.
def xa_tr_valid_effs_p(es):
    if (es is None):
        return True
    elif (pairp(es) is None):
        return None
    elif al_truthy(xa_tr_meta_str_p(head(es))):
        return xa_tr_valid_effs_p(tail(es))
    else:
        return None

# Validates the optional contract slot of a seeded trait method: a non-empty proper list of `requires` / `ensures`
# / `decreases` clauses, each a proper list with at least one predicate.
def xa_tr_valid_ctrs_p(cs):
    if (cs is None):
        return True
    elif (pairp(cs) is None):
        return None
    elif (pairp(head(cs)) and
        al_truthy(xa_proper_list_p(head(cs))) and
        symbolp(head(head(cs))) and
        pairp(tail(head(cs))) and
        al_truthy(xa_str_in(string_downcase(str(head(head(cs)))), "requires", "ensures", "decreases"))):
        return xa_tr_valid_ctrs_p(tail(cs))
    else:
        return None

# Validates the optional supertrait slot of a seeded `__xa_trait_meta` record: a proper list of non-empty
# trait names. It mirrors `xal-xif-trait-supers-p` in `tools/xa_xao_linker.aln` exactly, so both ends of the
# XIF1 interface accept the same records.
def xa_tr_valid_supers_p(ss):
    if (ss is None):
        return True
    elif (pairp(ss) is None):
        return None
    elif al_truthy(xa_tr_meta_str_p(head(ss))):
        return xa_tr_valid_supers_p(tail(ss))
    else:
        return None

# Validates the method list of a seeded `__xa_trait_meta` record (four slots, or five with contracts).
def xa_tr_valid_methods_p(ms):
    if (ms is None):
        return True
    elif (pairp(ms) is None):
        return None
    elif (pairp(head(ms)) and
        al_truthy(xa_proper_list_p(head(ms))) and
        (al_equal(xa_list_len(head(ms)), 4) or
            (al_equal(xa_list_len(head(ms)), 5) and
                pairp(nth(4, head(ms))) and
                al_truthy(xa_tr_valid_ctrs_p(nth(4, head(ms)))))) and
        al_truthy(xa_tr_meta_str_p(nth(0, head(ms)))) and
        al_truthy(xa_tr_valid_params_p(nth(1, head(ms)))) and
        (not (nth(2, head(ms)) is None)) and
        al_truthy(xa_tr_valid_effs_p(nth(3, head(ms))))):
        return xa_tr_valid_methods_p(tail(ms))
    else:
        return None

# Validates the `(("<method>" "<mangled>") ...)` list of a seeded `__xa_impl_meta` record.
def xa_tr_valid_impl_methods_p(ms):
    if (ms is None):
        return True
    elif (pairp(ms) is None):
        return None
    elif (pairp(head(ms)) and
        al_truthy(xa_proper_list_p(head(ms))) and
        al_equal(xa_list_len(head(ms)), 2) and
        al_truthy(xa_tr_meta_str_p(nth(0, head(ms)))) and
        al_truthy(xa_tr_meta_str_p(nth(1, head(ms))))):
        return xa_tr_valid_impl_methods_p(tail(ms))
    else:
        return None

# Tests whether a sibling unit's interface record is a well-formed trait or impl record; `xa-xao-chk-ifitems`
# fails closed on anything else, so `xa-tr-seed-ctx` only ever walks shapes it can trust. The checks mirror
# `xal-xif-valid-meta-p` in `tools/xa_xao_linker.aln` exactly, so both ends accept the same records.
def xa_tr_valid_meta_p(m):
    h = string_downcase(str(head(m)))
    if al_truthy(xa_str_in(h, "__xa_trait_meta2", "__xa_impl_meta2", "__xa_xif_feat")):
        return xa_trmp_valid_meta_p(m)
    elif al_equal(h, "__xa_trait_meta"):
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
                                                True
                                                if al_equal(xa_list_len(m), 5)
                                                else (xa_tr_valid_supers_p(nth(5, m)) if al_truthy(xa_proper_list_p(nth(5, m))) else None)
                                            )
                                            if al_truthy(xa_tr_valid_methods_p(nth(4, m)))
                                            else None
                                        )
                                        if al_truthy(xa_proper_list_p(nth(4, m)))
                                        else None
                                    )
                                    if pairp(nth(4, m))
                                    else None
                                )
                                if al_truthy(xa_tr_meta_str_p(nth(3, m)))
                                else None
                            )
                            if al_truthy(xa_tr_meta_str_p(nth(2, m)))
                            else None
                        )
                        if al_truthy(xa_tr_meta_str_p(nth(1, m)))
                        else None
                    )
                    if (xa_list_len(m) <= 6)
                    else None
                )
                if (xa_list_len(m) >= 5)
                else None
            )
            if al_truthy(xa_proper_list_p(m))
            else None
        )
    elif al_equal(h, "__xa_impl_meta"):
        return (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (True if al_equal(xa_list_len(m), 4) else xa_tr_valid_impl_cons_p(nth(4, m)))
                                        if al_truthy(xa_tr_valid_impl_methods_p(nth(3, m)))
                                        else None
                                    )
                                    if al_truthy(xa_proper_list_p(nth(3, m)))
                                    else None
                                )
                                if pairp(nth(3, m))
                                else None
                            )
                            if al_truthy(xa_tr_meta_str_p(nth(2, m)))
                            else None
                        )
                        if al_truthy(xa_tr_meta_str_p(nth(1, m)))
                        else None
                    )
                    if (xa_list_len(m) <= 5)
                    else None
                )
                if (xa_list_len(m) >= 4)
                else None
            )
            if al_truthy(xa_proper_list_p(m))
            else None
        )
    else:
        return None

# Seeds the trait table from a sibling unit's interface metadata before Pass A validates this unit, stashing the
# interface forms themselves so `xa-tr-alias-env` can read the type aliases they export.
def xa_tr_seed_ctx(forms, ctx):
    return xa_tr_seed_loop(xa_trmp_impls_last(forms, None, None), xa_avl_put(" ?ifm", forms, ctx))

# Records the variant constructors of a sibling ADT (`(("<variant>" tag (field ...) ...) ...)` of its
# `__xa_data_meta`) so a constructor call there infers the data type, as for a local `data` declaration.
def xa_tr_seed_variants(vs, tlow, ctx):
    if (pairp(vs) is None):
        return ctx
    elif (pairp(head(vs)) and stringp(head(head(vs)))):
        return xa_tr_seed_variants(tail(vs), tlow, xa_avl_put(("var:" + string_downcase(head(head(vs)))), tlow, ctx))
    else:
        return xa_tr_seed_variants(tail(vs), tlow, ctx)

# Seeds the trait table with every trait and impl the sibling interface exports, and with the struct and ADT types
# its `__xa_struct_meta` / `__xa_data_meta` records declare, so this unit may implement a trait for a sibling's type.
def xa_tr_seed_loop(forms, ctx):
    if (forms is None):
        return ctx
    else:
        f = head(forms)
        if (pairp(f) and symbolp(head(f)) and pairp(tail(f))):
            hn = string_downcase(str(head(f)))
            if al_equal(hn, "__xa_trait_meta"):
                return xa_tr_seed_loop(tail(forms), xa_tr_seed_trait(f, ctx))
            elif al_equal(hn, "__xa_impl_meta"):
                return xa_tr_seed_loop(tail(forms), xa_tr_seed_impl(f, ctx))
            elif al_equal(hn, "__xa_trait_meta2"):
                return xa_tr_seed_loop(tail(forms), xa_trmp_seed_trait2(f, ctx))
            elif al_equal(hn, "__xa_impl_meta2"):
                return xa_tr_seed_loop(tail(forms), xa_trmp_seed_impl2(f, ctx))
            elif al_truthy(xa_trxu_tdef_head_p(hn)):
                return xa_tr_seed_loop(tail(forms), xa_trxu_seed_tdef(f, ctx))
            elif (al_equal(hn, "__xa_struct_meta") and stringp(nth(1, f))):
                low = string_downcase(nth(1, f))
                return xa_tr_seed_loop(tail(forms), xa_avl_put(("mk:make-" + low), low, xa_avl_put(("ty:" + low), low, ctx)))
            elif (al_equal(hn, "__xa_data_meta") and stringp(nth(1, f))):
                low = string_downcase(nth(1, f))
                return xa_tr_seed_loop(tail(forms), xa_trxu_seed_vfields(
                    f,
                    low,
                    xa_tr_seed_variants((nth(3, f) if pairp(tail(tail(tail(f)))) else None), low, xa_avl_put(("ty:" + low), low, xa_tr_collect_dmeta(f, ctx)))
                ))
            else:
                return xa_tr_seed_loop(tail(forms), ctx)
        else:
            return xa_tr_seed_loop(tail(forms), ctx)

# Unwraps a definition module flattening left inside a `__xa_mod_top` wrapper.
def xa_tgx_unwrap(f):
    if (pairp(f) and
        al_equal(head(f), sym("__xa_mod_top")) and
        pairp(tail(f)) and
        pairp(tail(tail(f)))):
        return nth(2, f)
    else:
        return f

# Lowercase name of a well-formed `def`/`def-`/`defun`/`defun-local` form, or nil for any other form.
def xa_tgx_def_name(f):
    if (pairp(f) and
        symbolp(head(f)) and
        pairp(tail(f)) and
        pairp(tail(tail(f))) and
        al_truthy(xa_str_in(string_downcase(str(head(f))), "def", "def-", "defun", "defun-local"))):
        return xa_tr_def_name(f)
    else:
        return None

# Maps every definition name of an expanded unit to its form (a later definition wins, as it does when compiled);
# generated `__xat_` names (impl helpers, blanket templates) never cross a unit boundary this way.
def xa_tgx_def_table(forms, acc):
    if (pairp(forms) is None):
        return acc
    else:
        f = xa_tgx_unwrap(head(forms))
        nm = xa_tgx_def_name(f)
        return xa_tgx_def_table(tail(forms), (acc if ((nm is None) or al_truthy(xa_tr_reserved_name_p(nm))) else xa_avl_put(nm, f, acc)))

# Tests whether a definition is public: a `def`/`defun` head the module privacy map does not mark private.
def xa_tgx_pub_p(f, nm, privmap):
    return (
        (al_bool((privmap is None)) or al_bool((xa_mod_priv_hit(nm, privmap) is None)))
        if al_truthy(xa_str_in(string_downcase(str(head(f))), "def", "defun"))
        else None
    )

# Tests whether a definition is a trait-constrained generic template.
def xa_tgx_tmpl_p(f):
    return xa_tr_cparam_hdr_p(nth(1, f))

# Pushes every element of a (possibly dotted) list onto a walk stack, a non-nil dotted tail included.
def xa_tgx_push_elems(xs, stk):
    if pairp(xs):
        return xa_tgx_push_elems(tail(xs), cons(head(xs), stk))
    elif (xs is None):
        return stk
    else:
        return cons(xs, stk)

# Explicit-stack walk collecting the lowercase names of every symbol a form mentions outside quoted data.
def xa_tgx_syms(stk, acc):
    if (stk is None):
        return acc
    else:
        x = head(stk)
        rem = tail(stk)
        if (symbolp(x) and (not (x is None))):
            return xa_tgx_syms(rem, xa_avl_put(string_downcase(str(x)), True, acc))
        elif (pairp(x) is None):
            return xa_tgx_syms(rem, acc)
        elif (symbolp(head(x)) and
            (not (head(x) is None)) and
            al_equal(string_downcase(str(head(x))), "quote")):
            return xa_tgx_syms(rem, acc)
        else:
            return xa_tgx_syms(xa_tgx_push_elems(x, rem), acc)

# Sorted lowercase names one definition's parameters, signature and body mention.
def xa_tgx_def_syms(f):
    return xa_avl_keys_stk([xa_tgx_syms([tail(tail(f))], None)], None)

# Sorts the names one template body mentions into templates still to visit and ordinary unit functions.
def xa_tgx_classify(ks, self, dtab, work, fs):
    if (ks is None):
        return cons(work, fs)
    else:
        k = head(ks)
        hit = (None if al_equal(k, self) else xa_avl_get(k, dtab))
        if (hit is None):
            return xa_tgx_classify(tail(ks), self, dtab, work, fs)
        elif al_truthy(xa_tgx_tmpl_p(tail(hit))):
            return xa_tgx_classify(tail(ks), self, dtab, cons(k, work), fs)
        else:
            return xa_tgx_classify(tail(ks), self, dtab, work, xa_avl_put(k, True, fs))

# Template closure of a worklist: `(templates . functions)`, the templates reachable through template bodies and
# the ordinary unit functions those bodies name, both as AVL name sets.
def xa_tgx_closure(work, dtab, ts, fs):
    if (work is None):
        return cons(ts, fs)
    else:
        nm = head(work)
        if al_truthy(xa_sb_has_p(nm, ts)):
            return xa_tgx_closure(tail(work), dtab, ts, fs)
        else:
            r = xa_tgx_classify(xa_tgx_def_syms(tail(xa_avl_get(nm, dtab))), nm, dtab, tail(work), fs)
            return xa_tgx_closure(head(r), dtab, xa_avl_put(nm, True, ts), tail(r))

# Tests whether an ordinary function a template calls can be linked from a sibling unit: a private one only when
# module-qualified, and never a variadic or effect-polymorphic definition whose calling convention an untyped
# extern call cannot reproduce (its `&rest` packing and effect instantiation live in the defining unit).
def xa_tgx_linkable_p(nm, f, privmap):
    hdr = nth(1, f)
    ps = nth(2, f)
    return (
        (
            (
                al_or(xa_tgx_pub_p(f, nm, privmap), lambda: al_bool((string_find(nm, "/", 0) > 0)))
                if ((pairp(hdr) is None) or (xa_xif_hdr_has_effvar_p(tail(hdr)) is None))
                else None
            )
            if (xa_rest_marker_idx(ps, 0) < 0)
            else None
        )
        if al_truthy(xa_proper_list_p(ps))
        else None
    )

# Tests every function of a closure with `xa-tgx-linkable-p`.
def xa_tgx_all_linkable_p(ks, dtab, privmap):
    if (ks is None):
        return True
    elif al_truthy(xa_tgx_linkable_p(head(ks), tail(xa_avl_get(head(ks), dtab)), privmap)):
        return xa_tgx_all_linkable_p(tail(ks), dtab, privmap)
    else:
        return None

# Adds every name of a list to an AVL set.
def xa_tgx_union(ks, set_2):
    if (ks is None):
        return set_2
    else:
        return xa_tgx_union(tail(ks), xa_avl_put(head(ks), True, set_2))

# Names of the public constrained generics of a unit, the roots of everything it publishes.
def xa_tgx_pub_roots(ks, dtab, privmap, acc):
    if (ks is None):
        return reverse(acc)
    else:
        f = tail(xa_avl_get(head(ks), dtab))
        return xa_tgx_pub_roots(tail(ks), dtab, privmap, (
            cons(head(ks), acc)
            if (al_truthy(xa_tgx_tmpl_p(f)) and al_truthy(xa_tgx_pub_p(f, head(ks), privmap)))
            else acc
        ))

# Unions the closures of the roots whose closure is entirely linkable: `(templates functions refused)`, where
# `refused` pairs every other root with the first function of its closure a sibling unit cannot link.
def xa_tgx_plan_roots(roots, dtab, privmap, ts, fs, bad):
    if (roots is None):
        return [ts, fs, reverse(bad)]
    else:
        c = xa_tgx_closure([head(roots)], dtab, None, None)
        fks = xa_avl_keys_stk([tail(c)], None)
        nk = xa_tgx_first_unlinkable(fks, dtab, privmap)
        return xa_tgx_plan_roots(tail(roots), dtab, privmap, (xa_tgx_union(xa_avl_keys_stk([head(c)], None), ts) if (nk is None) else ts), (xa_tgx_union(fks, fs) if (nk is None) else fs), (bad if (nk is None) else cons(cons(head(roots), nk), bad)))

# First function of a closure that fails `xa-tgx-linkable-p`, or nil when all of them link.
def xa_tgx_first_unlinkable(ks, dtab, privmap):
    if (ks is None):
        return None
    elif al_truthy(xa_tgx_linkable_p(head(ks), tail(xa_avl_get(head(ks), dtab)), privmap)):
        return xa_tgx_first_unlinkable(tail(ks), dtab, privmap)
    else:
        return head(ks)

# `(__xa_tgen_none "<name>" "<reason>")` records for the public constrained generics a unit cannot publish, so a
# sibling that calls one gets this diagnostic at compile time instead of an unresolved symbol at link time.
def xa_tgx_none_records(bad, acc):
    if (bad is None):
        return reverse(acc)
    else:
        return xa_tgx_none_records(tail(bad), cons(
            [
                sym("__xa_tgen_none"),
                head(head(bad)),
                ("it calls " + (tail(head(bad)) + ", which no sibling unit can link (a private top-level helper, or a variadic or effect-polymorphic one)"))
            ],
            acc
        ))

# Link-list entry `("<fn>" <arity> <umask> <cmask> <pub> <stub>)` of one ordinary function a published template
# calls: the arity, unique-parameter mask and declared capability mask its compiled export carries, and its
# body-less signature stub (parameters, return type and capability spec), from which a caller's Pass B infers the
# types the call returns and its compile records the unique, typed and effectful signature, exactly as a sibling's
# `S` line would (`xa-tgx-ext-items`).
def xa_tgx_link_entry(nm, f, privmap):
    ps = nth(2, f)
    sig = xa_split_defun_sig(tail(tail(tail(f))))
    caps = (head(head(xa_parse_fn_cap_spec_in(nth(3, sig), None))) if al_truthy(nth(2, sig)) else None)
    sp = xa_xif_strip_params(ps, None)
    ctail = ([nth(3, sig), None] if al_truthy(nth(2, sig)) else [None])
    stub = cons(
        sym("defun"),
        cons(
            nth(1, f),
            cons(sp, (cons(sym("->"), cons(nth(1, sig), ctail)) if al_truthy(nth(0, sig)) else ctail))
        )
    )
    return [
        nm,
        xa_xif_param_count(ps, 0),
        xa_xao_pu_mask(head(xa_parse_param_uniques(ps, None, None)), 0, 0),
        xa_caps_to_mask(caps),
        (True if al_truthy(xa_tgx_pub_p(f, nm, privmap)) else None),
        stub
    ]

# Link list of one template: an entry for every ordinary unit function its body names.
def xa_tgx_links(ks, self, dtab, privmap, acc):
    if (ks is None):
        return reverse(acc)
    else:
        hit = (None if al_equal(head(ks), self) else xa_avl_get(head(ks), dtab))
        return xa_tgx_links(tail(ks), self, dtab, privmap, (
            acc
            if ((hit is None) or al_truthy(xa_tgx_tmpl_p(tail(hit))))
            else cons(xa_tgx_link_entry(head(ks), tail(hit), privmap), acc)
        ))

# Builds the `__xa_tgen_meta` records of a set of template names.
def xa_tgx_records(ks, dtab, privmap, acc):
    if (ks is None):
        return reverse(acc)
    else:
        f = tail(xa_avl_get(head(ks), dtab))
        return xa_tgx_records(tail(ks), dtab, privmap, cons(
            [
                sym("__xa_tgen_meta"),
                head(ks),
                (True if al_truthy(xa_tgx_pub_p(f, head(ks), privmap)) else None),
                f,
                xa_tgx_links(xa_tgx_def_syms(f), head(ks), dtab, privmap, None),
                xa_tgx_frees(f, dtab)
            ],
            acc
        ))

# Free references of a template outside its own unit's definitions, sorted and lowercased: the stdlib, builtin
# and sibling-unit names its instances call in the caller's scope. The linker turns exactly these (with the link
# list) into the caller's candidate references, and the caller refuses to define any of them, so every instance of
# one specialization resolves them to the same symbols whichever unit emits it.
def xa_tgx_frees(f, dtab):
    sig = xa_split_defun_sig(tail(tail(tail(f))))
    bnd = xa_sym_set_add_list(xa_pure_param_names(nth(2, f), None), None)
    fv = xa_free_vars_loop(xa_push_exprs_with(bnd, None, nth(4, sig)), None, None, None)
    return xa_tgx_frees_keep(xa_avl_keys_stk([xa_tgx_lower_set(tail(fv), None)], None), dtab, None)

# Lowercases a list of names into an AVL set.
def xa_tgx_lower_set(xs, acc):
    if (xs is None):
        return acc
    else:
        return xa_tgx_lower_set(tail(xs), xa_avl_put(string_downcase(str(head(xs))), True, acc))

# Keeps the free names that are not definitions of the template's own unit (templates and linked functions
# travel by their own records), nor the reserved `__xat_` names Pass B generates.
def xa_tgx_frees_keep(ks, dtab, acc):
    if (ks is None):
        return reverse(acc)
    elif ((not (xa_avl_get(head(ks), dtab) is None)) or
        al_truthy(xa_tr_reserved_name_p(head(ks))) or
        al_equal(head(ks), "")):
        return xa_tgx_frees_keep(tail(ks), dtab, acc)
    else:
        return xa_tgx_frees_keep(tail(ks), dtab, cons(head(ks), acc))

# The private functions of a set, which the defining unit must compile as linkable symbols.
def xa_tgx_private_fns(ks, dtab, privmap, acc):
    if (ks is None):
        return reverse(acc)
    else:
        return xa_tgx_private_fns(tail(ks), dtab, privmap, (
            acc
            if al_truthy(xa_tgx_pub_p(tail(xa_avl_get(head(ks), dtab)), head(ks), privmap))
            else cons(head(ks), acc)
        ))

# Plans a unit's cross-unit templates from its forms before Pass B: `(records linked private)`, the published
# records, every unit function they call and the private ones among those. Interface derivation and the unit's
# own compile both call it on the same expansion, so the interface promises exactly the symbols the object defines.
# `ctx` is the unit's Pass A trait table, from which the Wave-T18E parameterized impls and default methods are
# planned too (`xa-trxu-plan-xu`).
def xa_tgx_plan(forms, privmap, ctx):
    dtab = xa_tgx_def_table(forms, None)
    roots = xa_tgx_pub_roots(xa_avl_keys_stk([dtab], None), dtab, privmap, None)
    pr = xa_tgx_plan_roots(roots, dtab, privmap, None, None, None)
    xu = xa_trxu_plan_xu(forms, dtab, privmap, ctx, nth(0, pr), nth(1, pr))
    if ((roots is None) and (nth(0, xu) is None)):
        return [None, None, None]
    else:
        fks = xa_avl_keys_stk([nth(2, xu)], None)
        return [
            xa_append_fast(
                xa_tgx_records(xa_avl_keys_stk([nth(1, xu)], None), dtab, privmap, None),
                xa_append_fast(xa_tgx_none_records(nth(2, pr), None), nth(0, xu))
            ),
            fks,
            xa_tgx_private_fns(fks, dtab, privmap, None)
        ]

# Cheap gate: does a unit's source (a `module` body included) define any public constrained generic?
def xa_tgx_maybe_p(forms):
    if (pairp(forms) is None):
        return None
    elif (pairp(head(forms)) and symbolp(head(head(forms))) and pairp(tail(head(forms)))):
        hn = string_downcase(str(head(head(forms))))
        if (al_truthy(xa_str_in(hn, "def", "defun")) and
            al_truthy(xa_tr_cparam_hdr_p(nth(1, head(forms))))):
            return True
        elif al_truthy(xa_trxu_maybe_form_p(hn, head(forms))):
            return True
        elif (al_equal(hn, "module") and al_truthy(xa_proper_list_p(head(forms)))):
            return xa_tgx_maybe_p(xa_append_fast(tail(tail(head(forms))), tail(forms)))
        else:
            return xa_tgx_maybe_p(tail(forms))
    else:
        return xa_tgx_maybe_p(tail(forms))

# Whole-program (sibling-free) expansion entry of a unit compile: `(forms . linked)` as
# `xa-expand-macros-seeded-x` returns it.
def xa_tgx_expand_plain(forms, privmap, plan_p):
    if ((xa_mac_top_needs_p(forms) is None) and (xa_tr_needs_p(forms) is None)):
        return cons(forms, None)
    elif ((plan_p is None) or (xa_tgx_maybe_p(forms) is None)):
        return cons(xa_expand_macros_body(forms, 0), None)
    else:
        pre = xa_expand_macros_pre_b(forms, 0)
        return cons(
            xa_expand_macros_post_b(pre, 0),
            (None if (nth(1, pre) is None) else tail(xa_tgx_plan(nth(0, pre), privmap, tail(nth(1, pre)))))
        )

# Expanded forms of a unit before Pass B for interface derivation, through the same front end its compile runs
# (`xa-expand-program-if`, module flattening, seeded or whole-program expansion), paired with its Pass A trait
# table as `(forms . ctx)`, or nil when it uses no traits.
# !caps: !jit
def xa_tgx_iface_pre_b(forms0, ifm, pins):
    mf0 = xa_expand_program_if(forms0, ifm)
    mf = (xa_expand_modules_if(mf0, ifm) if al_truthy(xa_mod_has_forms_p(mf0)) else mf0)
    ifa = xa_append_fast(ifm, pins)
    if ((xa_mac_top_needs_p(mf) is None) and (xa_tr_needs_p(mf) is None)):
        return None
    elif (ifa is None):
        pre = xa_expand_macros_pre_b(mf, 0)
        if (nth(1, pre) is None):
            return None
        else:
            return cons(nth(0, pre), tail(nth(1, pre)))
    else:
        pre = xa_expand_seeded_pre_b(mf, ifa, None)
        if (tail(pre) is None):
            return None
        else:
            return cons(head(pre), tail(tail(pre)))

# The `__xa_tgen_meta` records a unit publishes. Without sibling metas (interface phase 1, `partial`) a unit whose
# templates need sibling declarations cannot expand yet: the attempt is trapped, and the unit publishes the
# `(__xa_tgen_retry)` marker instead, which makes the linker re-derive its interface with sibling metas (phase 2),
# where any failure is the real diagnostic its own compile would report.
# !caps: (!jit !try)
def xa_tgx_iface_records(forms0, ifm, pins, privmap, partial):
    if (xa_tgx_maybe_p(forms0) is None):
        return None
    elif al_truthy(partial):
        r = xa_try((lambda : xa_tgx_iface_records_core(forms0, ifm, pins, privmap)))
        if al_equal(al_at(r, 0), sym("ok")):
            return al_at(r, 1)
        else:
            return [[sym("__xa_tgen_retry")]]
    else:
        return xa_tgx_iface_records_core(forms0, ifm, pins, privmap)

# Untrapped body of `xa-tgx-iface-records`.
# !caps: !jit
def xa_tgx_iface_records_core(forms0, ifm, pins, privmap):
    pre = xa_tgx_iface_pre_b(forms0, ifm, pins)
    if (pre is None):
        return None
    else:
        return head(xa_tgx_plan(head(pre), privmap, tail(pre)))

# Lowercase names of the published templates of a record list, the extra `T` triggers of their unit.
def xa_tgx_trigger_names(recs, acc):
    if (recs is None):
        return acc
    elif (al_truthy(xa_str_in(string_downcase(str(head(head(recs)))), "__xa_tgen_meta", "__xa_tgen_none")) and
        stringp(nth(1, head(recs)))):
        return xa_tgx_trigger_names(tail(recs), cons(nth(1, head(recs)), acc))
    else:
        return xa_tgx_trigger_names(tail(recs), acc)

# The `__xa_tgen_meta` records of a list of interface items, the template imports of a unit compile.
def xa_tgx_pick_items(items, acc):
    if (items is None):
        return reverse(acc)
    else:
        it = head(items)
        m = (nth(1, it) if (al_truthy(xa_xif_item_kind_p(it, "xif-meta")) and pairp(tail(it))) else None)
        return xa_tgx_pick_items(tail(items), (
            cons(m, acc)
            if (al_truthy(xa_tgx_meta_p(m)) or al_truthy(xa_trxu_tdef_head_p(xa_trxu_head(m))))
            else acc
        ))

# Tests whether a metadata form is a Wave-T14 record (`__xa_tgen_meta`, `__xa_tgen_none` or the
# `__xa_tgen_retry` marker) or a Wave-T18E parameterized-impl record, case-insensitively: the records that reach
# Pass B only, never the trait table seeding (`xa-xif-pick-item-metas`).
def xa_tgx_meta_p(m):
    return (
        (
            (
                al_or(
                    xa_str_in(string_downcase(str(head(m))), "__xa_tgen_meta", "__xa_tgen_none", "__xa_tgen_retry"),
                    lambda: xa_trxu_pimpl_head_p(string_downcase(str(head(m))))
                )
                if (not (head(m) is None))
                else None
            )
            if symbolp(head(m))
            else None
        )
        if pairp(m)
        else None
    )

# Tests whether a Wave-T14 record is a refusal (`__xa_tgen_none`).
def xa_tgx_none_p(m):
    return al_equal(string_downcase(str(head(m))), "__xa_tgen_none")

# Splits Wave-T14 records into `(templates . refusals)`.
def xa_tgx_split_none(recs, ts, ns):
    if (recs is None):
        return cons(reverse(ts), reverse(ns))
    elif al_truthy(xa_tgx_none_p(head(recs))):
        return xa_tgx_split_none(tail(recs), ts, cons(head(recs), ns))
    else:
        return xa_tgx_split_none(tail(recs), cons(head(recs), ts), ns)

# Rejects this unit's call of a constrained generic its defining unit could not publish, with that unit's reason.
def xa_tgx_chk_none(ns, used):
    if (ns is None):
        return True
    elif al_truthy(xa_sb_has_p(nth(1, head(ns)), used)):
        raise RuntimeError(("Trait error: constrained generic " + (nth(1, head(ns)) + (" of a separately compiled unit cannot be instantiated across units: " + nth(2, head(ns))))))
    else:
        return xa_tgx_chk_none(tail(ns), used)

# Validates a `(__xa_tgen_none "<name>" "<reason>")` record.
def xa_tgx_valid_none_p(m):
    return (
        (
            (
                (
                    (
                        (
                            (stringp(nth(2, m)) and al_bool((al_len(nth(2, m)) > 0)))
                            if al_truthy(xa_tgx_valid_name_p(nth(1, m)))
                            else None
                        )
                        if al_truthy(xa_tgx_none_p(m))
                        else None
                    )
                    if symbolp(head(m))
                    else None
                )
                if al_equal(xa_list_len(m), 3)
                else None
            )
            if al_truthy(xa_proper_list_p(m))
            else None
        )
        if pairp(m)
        else None
    )

# Tests whether an imported template or linked function is private to its unit: its record says so, or it is
# module-qualified and its module's `__xa_mod_meta` (when this unit sees it) does not export it, which wins over a
# record claiming otherwise.
def xa_tgx_priv_p(nm, pub, mods):
    return (
        True
        if (pub is None)
        else (
            lambda m:
                (
                    None
                    if (m is None)
                    else (
                        lambda hit:
                            (
                                al_bool((not (hit is None))) and
                                al_bool((xa_sb_has_p(tail(xa_split_mod_prefix(nm)), nth(0, tail(hit))) is None))
                            )
                    )(xa_avl_get(m, mods))
                )
        )(xa_tr_name_mod(nm))
    )

# Rejects an imported template or linked function name this unit defines itself: the unit's definition would stand
# in for the one the template calls, capturing every instance (a public twin is a duplicate definition anyway).
def xa_tgx_chk_capture(nm, own):
    if al_truthy(xa_sb_has_p(nm, own)):
        raise RuntimeError(("Trait error: this unit defines " + (nm + ", which a constrained generic of a separately compiled unit calls; rename the local definition")))
    else:
        return True

# Rejects every free reference of an imported template that this unit defines privately (`def-`, `defun-local`, a
# private module member, a private stdlib override): the instance would call this unit's local definition instead
# of the one every other instance of the same specialization calls. A public definition is the one global symbol of
# that name in the manifest, so it is exactly what the reference means in every unit.
def xa_tgx_chk_capture_all(names, own):
    if (pairp(names) is None):
        return True
    else:
        hit = xa_avl_get(head(names), own)
        _c = (
            xa_tgx_chk_capture(head(names), own)
            if (al_truthy(hit) and (xa_tgx_pub_p(tail(hit), head(names), None) is None))
            else True
        )
        return xa_tgx_chk_capture_all(tail(names), own)

# Folds one template's link list into the private-name set, rejecting any linked name this unit redefines and any
# entry that claims a module function public which its module does not export (`xa-trxu-chk-pub-link`).
def xa_tgx_link_privs(ls, own, mods, priv):
    if (pairp(ls) is None):
        return priv
    else:
        e = head(ls)
        _cap = xa_tgx_chk_capture(nth(0, e), own)
        _pub = xa_trxu_chk_pub_link(nth(0, e), nth(4, e), mods)
        return xa_tgx_link_privs(tail(ls), own, mods, (
            xa_avl_put(nth(0, e), True, priv)
            if al_truthy(xa_tgx_priv_p(nth(0, e), nth(4, e), mods))
            else priv
        ))

# Prepends the signature stubs of one template's link list onto `acc`.
def xa_tgx_link_stubs(ls, acc):
    if (pairp(ls) is None):
        return acc
    else:
        return xa_tgx_link_stubs(tail(ls), cons(nth(5, head(ls)), acc))

# Collects the imported template definitions with the signature stubs of the functions they link, and the private
# names among them: `(defs . private-set)`.
def xa_tgx_imports(recs, own, mods, defs, priv):
    if (recs is None):
        return cons(reverse(defs), priv)
    else:
        r = head(recs)
        nm = nth(1, r)
        _cap = xa_tgx_chk_capture(nm, own)
        _fcap = xa_tgx_chk_capture_all(nth(5, r), own)
        priv1 = (xa_avl_put(nm, True, priv) if al_truthy(xa_tgx_priv_p(nm, nth(2, r), mods)) else priv)
        return xa_tgx_imports(tail(recs), own, mods, xa_tgx_link_stubs(nth(4, r), cons(nth(3, r), defs)), xa_tgx_link_privs(nth(4, r), own, mods, priv1))

# First name of a sorted list that a private set holds, or nil.
def xa_tgx_first_priv(ks, priv):
    if (ks is None):
        return None
    elif al_truthy(xa_sb_has_p(head(ks), priv)):
        return head(ks)
    else:
        return xa_tgx_first_priv(tail(ks), priv)

# Templates imported from sibling units for Pass B (`xa-tr-pass-b-x`). This unit's own code (`forms`, before the
# templates join it) may name neither a private template nor a private linked function, exactly as module privacy
# forbids in a whole-program build, while the instances Pass B builds from a template keep its module-qualified
# name and so belong to the template's own module.
def xa_tgx_inject(forms, ifm, tgen):
    if (tgen is None):
        return None
    else:
        own = xa_tgx_def_table(forms, None)
        sp = xa_tgx_split_none(xa_trxu_norm_recs(tgen, None), None, None)
        used = xa_tgx_syms([forms], None)
        _none = xa_tgx_chk_none(tail(sp), used)
        r = xa_tgx_imports(head(sp), own, xa_mod_ifm_mods(ifm, None), None, None)
        hit = (None if (tail(r) is None) else xa_tgx_first_priv(xa_avl_keys_stk([used], None), tail(r)))
        if (hit is None):
            return head(r)
        else:
            raise RuntimeError(("Module error: " + (hit + " is private to the separately compiled unit that defines it")))

# Rewrites the definitions of a unit's linked private functions to the public `defun` head, after privacy checks
# and module-private localization ran, so the object defines them as linkable symbols with the ordinary calling
# convention and guards (no closed-world assumption about their callers).
def xa_tgx_globalize(forms, names, acc):
    if (names is None):
        return forms
    elif (forms is None):
        return reverse(acc)
    else:
        f = head(forms)
        nm = xa_tgx_def_name(f)
        return xa_tgx_globalize(tail(forms), names, cons(
            (cons(sym("defun"), tail(f)) if (al_truthy(nm) and al_truthy(xa_sb_has_p(nm, names))) else f),
            acc
        ))

# Records a unit's linked functions `(linked private)` in its globals: every one under `" ?tgx-keep"`, the roots tree
# shaking keeps (`xa-shake-mod-opts`), and the private ones under `" ?tgx"`, which the name-addressable export table
# leaves out (`xa-export-names-for`).
def xa_tgx_mark_mod(lk, mod):
    if (head(lk) is None):
        return mod
    else:
        return xa_cmod_upd(
            mod,
            _globs,
            xa_sb_put(" ?tgx-keep", head(lk), xa_sb_put(" ?tgx", nth(1, lk), xa_cmod_xcmglobs(mod)))
        )

# The linked private functions recorded by `xa-tgx-mark-mod` (left out of the export table), or nil.
def xa_tgx_marked(mod):
    globs = xa_cmod_xcmglobs(mod)
    if (globs is None):
        return None
    else:
        return xa_sb_get_val(" ?tgx", globs)

# Every linked function recorded by `xa-tgx-mark-mod`, public ones included (tree-shaking roots), or nil.
def xa_tgx_keep(mod):
    globs = xa_cmod_xcmglobs(mod)
    if (globs is None):
        return None
    else:
        return xa_sb_get_val(" ?tgx-keep", globs)

# Tests whether a value is an integer in `[lo, hi)` (fixnum bounds, so the value is a fixnum).
def xa_tgx_fx_in_p(x, lo, hi):
    return (numberp(x) and (al_bool((f64p(x) is None)) and (al_bool((x >= lo)) and al_bool((x < hi)))))

# Validates one generic header entry of a published template: a bare type or effect parameter, or a constrained
# `(a Trait ...)` list of symbols.
def xa_tgx_valid_tp_p(x):
    return (
        True
        if (symbolp(x) and (not (x is None)))
        else (
            ((xa_tgx_all_syms_p(x) if pairp(tail(x)) else None) if al_truthy(xa_proper_list_p(x)) else None)
            if pairp(x)
            else None
        )
    )

# Tests whether a proper list holds only non-nil symbols.
def xa_tgx_all_syms_p(xs):
    if (xs is None):
        return True
    elif (symbolp(head(xs)) and (not (head(xs) is None))):
        return xa_tgx_all_syms_p(tail(xs))
    else:
        return None

# Tests every entry of a generic header tail with `xa-tgx-valid-tp-p`.
def xa_tgx_valid_tps_p(xs):
    if (xs is None):
        return True
    elif (pairp(xs) and al_truthy(xa_trmp_kw_p(head(xs)))):
        return xa_trmp_tgx_where_p(head(xs), tail(xs))
    elif (pairp(xs) and al_truthy(xa_tgx_valid_tp_p(head(xs)))):
        return xa_tgx_valid_tps_p(tail(xs))
    else:
        return None

# Validates a published name: a non-empty lowercase string outside the reserved `__xat_` namespace.
def xa_tgx_valid_name_p(nm):
    return (
        stringp(nm) and
        (
            al_bool((al_len(nm) > 0)) and
            (al_equal(nm, string_downcase(nm)) and al_bool((xa_tr_reserved_name_p(nm) is None)))
        )
    )

# Validates the template definition of a `__xa_tgen_meta` record: a proper `def`/`def-`/`defun`/`defun-local`
# form defining exactly `nm` under a constrained generic header, with a proper parameter list and a body.
def xa_tgx_valid_def_p(f, nm):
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
                                                        (xa_tgx_has_body_p(tail(tail(tail(f)))) if al_truthy(xa_proper_list_p(nth(2, f))) else None)
                                                        if al_truthy(xa_tr_cparam_hdr_p(nth(1, f)))
                                                        else None
                                                    )
                                                    if al_truthy(xa_tgx_valid_tps_p(tail(nth(1, f))))
                                                    else None
                                                )
                                                if al_equal(string_downcase(str(head(nth(1, f)))), nm)
                                                else None
                                            )
                                            if (not (head(nth(1, f)) is None))
                                            else None
                                        )
                                        if symbolp(head(nth(1, f)))
                                        else None
                                    )
                                    if al_truthy(xa_proper_list_p(nth(1, f)))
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
            if al_truthy(xa_proper_list_p(f))
            else None
        )
        if pairp(f)
        else None
    )

# Tests whether a body follows a definition's parameters, an optional `-> <ret>` and an optional capability spec,
# mirroring the linker's `xal-tgen-has-body-p`.
def xa_tgx_has_body_p(xs):
    r1 = (tail(tail(xs)) if (pairp(xs) and al_equal(head(xs), sym("->")) and pairp(tail(xs))) else xs)
    r2 = (tail(r1) if (pairp(r1) and pairp(tail(r1)) and al_truthy(xa_tgx_cap_spec_p(head(r1)))) else r1)
    return pairp(r2)

# Validates a template's link list: `("<fn>" <arity> <umask> <cmask> <pub> <stub>)` entries naming functions of the
# template's own module (a top-level template may link only public top-level functions), with an in-range arity,
# a unique mask of at most 60 parameter bits, a capability mask of defined bits (0..9) and a body-less `defun` stub
# of exactly that name and arity.
def xa_tgx_valid_links_p(ls, mod):
    if (ls is None):
        return True
    elif (pairp(ls) is None):
        return None
    else:
        e = head(ls)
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
                                                            (
                                                                xa_tgx_valid_links_p(tail(ls), mod)
                                                                if al_truthy(xa_tgx_valid_stub_p(nth(5, e), nth(0, e), nth(1, e)))
                                                                else None
                                                            )
                                                            if ((not (mod is None)) or al_equal(nth(4, e), True))
                                                            else None
                                                        )
                                                        if ((nth(4, e) is None) or al_equal(nth(4, e), True))
                                                        else None
                                                    )
                                                    if al_truthy(xa_tgx_fx_in_p(nth(3, e), 0, 1024))
                                                    else None
                                                )
                                                if (nth(2, e) >= 0)
                                                else None
                                            )
                                            if al_truthy(xa_fixnum_fits(nth(2, e)))
                                            else None
                                        )
                                        if (f64p(nth(2, e)) is None)
                                        else None
                                    )
                                    if numberp(nth(2, e))
                                    else None
                                )
                                if al_truthy(xa_tgx_fx_in_p(nth(1, e), 0, 4096))
                                else None
                            )
                            if al_equal(xa_tr_name_mod(nth(0, e)), mod)
                            else None
                        )
                        if al_truthy(xa_tgx_valid_name_p(nth(0, e)))
                        else None
                    )
                    if al_equal(xa_list_len(e), 6)
                    else None
                )
                if al_truthy(xa_proper_list_p(e))
                else None
            )
            if pairp(e)
            else None
        )

# Validates a link-list signature stub: `(defun <hdr> (<params>) [-> <ret>] [<caps>] nil)` defining exactly `nm` (a
# plain or generic header without trait constraints) with `ar` parameters and no `&rest` tail.
# Validates the tail of a signature stub after its parameter list: an optional `-> <ret>`, an optional capability
# spec (a `!cap` symbol or a proper list of them), then the `nil` body and nothing else.
def xa_tgx_valid_stub_tail_p(xs):
    r1 = (tail(tail(xs)) if (pairp(xs) and al_equal(head(xs), sym("->")) and pairp(tail(xs))) else xs)
    r2 = (tail(r1) if (pairp(r1) and pairp(tail(r1)) and al_truthy(xa_tgx_cap_spec_p(head(r1)))) else r1)
    return (pairp(r2) and (al_bool((head(r2) is None)) and al_bool((tail(r2) is None))))

# A capability spec: a `!cap` symbol or a non-empty proper list of them.
def xa_tgx_cap_spec_p(x):
    return al_or(
        xa_sym_bang_p(x),
        lambda: ((xa_tgx_all_bang_p(x) if al_truthy(xa_proper_list_p(x)) else None) if pairp(x) else None)
    )

# Tests whether a proper list holds only `!`-prefixed symbols.
def xa_tgx_all_bang_p(xs):
    if (xs is None):
        return True
    elif al_truthy(xa_sym_bang_p(head(xs))):
        return xa_tgx_all_bang_p(tail(xs))
    else:
        return None

def xa_tgx_valid_stub_p(st, nm, ar):
    return (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        al_bool((xa_rest_marker_idx(nth(2, st), 0) < 0)) and
                                        al_equal(xa_xif_param_count(nth(2, st), 0), ar)
                                    )
                                    if al_truthy(xa_proper_list_p(nth(2, st)))
                                    else None
                                )
                                if al_truthy((
                                    lambda hdr:
                                        (
                                            True
                                            if (symbolp(hdr) and (not (hdr is None)) and al_equal(string_downcase(str(hdr)), nm))
                                            else (
                                                (
                                                    (
                                                        (
                                                            (xa_tgx_all_syms_p(tail(hdr)) if al_equal(string_downcase(str(head(hdr))), nm) else None)
                                                            if (not (head(hdr) is None))
                                                            else None
                                                        )
                                                        if symbolp(head(hdr))
                                                        else None
                                                    )
                                                    if al_truthy(xa_proper_list_p(hdr))
                                                    else None
                                                )
                                                if pairp(hdr)
                                                else None
                                            )
                                        )
                                )(nth(1, st)))
                                else None
                            )
                            if al_truthy(xa_tgx_valid_stub_tail_p(tail(tail(tail(st)))))
                            else None
                        )
                        if (xa_list_len(st) >= 4)
                        else None
                    )
                    if al_equal(head(st), sym("defun"))
                    else None
                )
                if symbolp(head(st))
                else None
            )
            if al_truthy(xa_proper_list_p(st))
            else None
        )
        if pairp(st)
        else None
    )

# Validates a sibling's `__xa_tgen_meta` record before it may join this unit's Pass B, mirroring
# `xal-tgen-valid-p` in `tools/xao_linker/xa_xao_build.aln`, so both ends accept the same records.
def xa_tgx_valid_meta_p(m):
    return (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        xa_tgx_valid_frees_p(nth(5, m))
                                        if al_truthy(xa_tgx_valid_links_p(nth(4, m), xa_tr_name_mod(nth(1, m))))
                                        else None
                                    )
                                    if al_truthy(xa_tgx_valid_def_p(nth(3, m), nth(1, m)))
                                    else None
                                )
                                if ((nth(2, m) is None) or al_equal(nth(2, m), True))
                                else None
                            )
                            if al_truthy(xa_tgx_valid_name_p(nth(1, m)))
                            else None
                        )
                        if al_equal(string_downcase(str(head(m))), "__xa_tgen_meta")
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

# Validates a template's free-reference list: a proper list of non-empty lowercase names outside `__xat_`.
def xa_tgx_valid_frees_p(xs):
    if (xs is None):
        return True
    elif (pairp(xs) and al_truthy(xa_tgx_valid_name_p(head(xs)))):
        return xa_tgx_valid_frees_p(tail(xs))
    else:
        return None

# Drops every name an AVL set holds from a list, keeping order.
def xa_tgx_drop_names(names, set_2, acc):
    if (names is None):
        return reverse(acc)
    elif al_truthy(xa_sb_has_p(head(names), set_2)):
        return xa_tgx_drop_names(tail(names), set_2, acc)
    else:
        return xa_tgx_drop_names(tail(names), set_2, cons(head(names), acc))

# Check-copy stubs for the imported templates this unit's own template check copies call. A check copy rewrites a
# call of another template to that template's `<fn>__xat__chk` copy (`xa-tr-rw-generic`), which an imported
# template never gets here (its defining unit checked it), so each one named is declared as a never-called
# `defun-local` with the template's abstract header, parameters, return type and capability spec, enough for the
# caller's check copy to typecheck and capability-check against.
def xa_tgx_chk_stubs(out, extra, ctx):
    used = xa_tgx_syms([out], None)
    return xa_tgx_chk_stubs_loop(extra, used, ctx, None)

# Builds one stub per imported template definition whose check-copy name `used` holds.
def xa_tgx_chk_stubs_loop(defs, used, ctx, acc):
    if (defs is None):
        return reverse(acc)
    else:
        nm = xa_tgx_def_name(head(defs))
        hit = (
            None
            if ((nm is None) or (xa_tgx_tmpl_p(head(defs)) is None))
            else xa_avl_get(("g:" + nm), ctx)
        )
        return xa_tgx_chk_stubs_loop(tail(defs), used, ctx, (
            cons(xa_tgx_chk_stub(nm, tail(hit), ctx), acc)
            if (al_truthy(hit) and al_truthy(xa_sb_has_p(xa_tr_chk_name(nm), used)))
            else acc
        ))

# The check-copy stub of one imported template from its Pass B signature record `g`.
def xa_tgx_chk_stub(nm, g, ctx):
    ab = xa_trmp_chk_tps(nm, g, xa_avl_put(" ?abs", True, xa_tr_abs_tps(nth(10, g), nth(8, g), None)), ctx)
    hps = xa_append_fast(
        xa_tr_syms(nth(10, g), None),
        xa_append_fast(tail(ab), xa_tr_eff_syms(nth(11, g), None))
    )
    nhdr = cons(string_to_symbol(xa_tr_chk_name(nm)), hps)
    body = [[sym("error"), "unreachable: cross-unit template check stub"]]
    tail_2 = (cons(nth(6, g), body) if al_truthy(nth(5, g)) else body)
    ret = xa_trat_fix_ty(nth(4, g), head(ab), ctx)
    full = (cons(sym("->"), cons(head(xa_tr_split_ret(ret)), tail_2)) if al_truthy(nth(3, g)) else tail_2)
    return cons(sym("defun-local"), cons(nhdr, cons(xa_trmp_fix_params(nth(2, g), head(ab), ctx, None), full)))

# Interface items of a unit compile extended with one `(xif-sig "<fn>" <arity> <stub>)` item per function the link
# lists of its imported templates name that no sibling `S` line already covers, so a linked private helper's unique
# return, typed parameters and capability spec reach the unit's signature tables like any sibling function's.
def xa_tgx_ext_items(items):
    recs = xa_trxu_norm_recs(xa_tgx_pick_items(items, None), None)
    if (recs is None):
        return items
    else:
        return xa_append_fast(items, xa_tgx_link_sig_items(recs, xa_tgx_sig_names(items, None), None))

# Names the `xif-sig` items of an item list declare, as an AVL set.
def xa_tgx_sig_names(items, acc):
    if (items is None):
        return acc
    elif (al_truthy(xa_xif_item_kind_p(head(items), "xif-sig")) and stringp(nth(1, head(items)))):
        return xa_tgx_sig_names(tail(items), xa_avl_put(string_downcase(nth(1, head(items))), True, acc))
    else:
        return xa_tgx_sig_names(tail(items), acc)

# Builds the `xif-sig` items of the link lists of a record list, skipping names `seen` already holds.
def xa_tgx_link_sig_items(recs, seen, acc):
    if (recs is None):
        return reverse(acc)
    elif al_truthy(xa_tgx_none_p(head(recs))):
        return xa_tgx_link_sig_items(tail(recs), seen, acc)
    else:
        r = xa_tgx_link_sig_one(nth(4, head(recs)), seen, acc)
        return xa_tgx_link_sig_items(tail(recs), head(r), tail(r))

# Adds one link list's `xif-sig` items: `(seen . acc)`.
def xa_tgx_link_sig_one(ls, seen, acc):
    if (pairp(ls) is None):
        return cons(seen, acc)
    elif al_truthy(xa_sb_has_p(nth(0, head(ls)), seen)):
        return xa_tgx_link_sig_one(tail(ls), seen, acc)
    else:
        return xa_tgx_link_sig_one(tail(ls), xa_avl_put(nth(0, head(ls)), True, seen), cons([sym("xif-sig"), nth(0, head(ls)), nth(1, head(ls)), nth(5, head(ls))], acc))

# Key part `<len>:<s>`, whose byte-length prefix delimits `s` whatever bytes it holds.
def xa_tr_klen(s):
    return (str(al_len(s)) + (":" + s))

# Injective trait-table key of two components, `<len a>:<a>|<b>`. `|` is legal inside a symbol (`a|b` reads as one
# name), so the old `<a>|<b>` spelling let trait `a|b` at type `c` and trait `a` at type `b|c` share one key (a false
# duplicate impl, or one impl's method helper answering another impl's call); the length prefix rules that out.
def xa_tr_k2(a, b):
    return (xa_tr_klen(a) + ("|" + b))

# Injective key of three components (`im:` method helpers, `normalize|` paths): `xa-tr-k2` nested on the last two.
def xa_tr_k3(a, b, c):
    return xa_tr_k2(a, xa_tr_k2(b, c))

# Decimal value of the bytes of `k` in [i, e), or -1 when one of them is not a digit.
def xa_tr_k_num(k, i, e, acc):
    if (i >= e):
        return acc
    elif ((al_at(k, i) >= 48) and (al_at(k, i) <= 57)):
        return xa_tr_k_num(k, (i + 1), e, ((acc * 10) + (al_at(k, i) - 48)))
    else:
        return -1

# Components `(a . b)` of the `xa-tr-k2` key that starts at byte `off` of `k` (after its table tag), or nil when the
# text there is not one.
def xa_tr_k2_split(k, off):
    c = string_find(k, ":", off)
    n = (xa_tr_k_num(k, off, c, 0) if (c > off) else -1)
    e = (c + (1 + n))
    if ((n < 0) or (e >= al_len(k)) or (not al_equal(al_at(k, e), 124))):
        return None
    else:
        return cons(al_sub(k, (c + 1), e), al_sub(k, (e + 1), al_len(k)))

