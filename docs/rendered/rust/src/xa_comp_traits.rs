// [Alien pure view (rust) | 259 fns, 0 structs | 3 effectful]
fn cons<A, B, A0: Into<A>, B0: Into<B>>(a: A0, b: B0) -> (A, B) { (a.into(), b.into()) }
fn concat(a: impl AsRef<str>, b: impl AsRef<str>) -> String { format!("{}{}", a.as_ref(), b.as_ref()) }
// Alien semantics helpers used below
// al_truthy(v): false only for nil (0, "", empty vec are true); al_or(a, f): first non-nil
// al_eq(a, b): identity (numbers by value); al_equal: structural; al_at(v, i): string -> byte, i < 0 counts from the end
// al_vec_ref(v, i): negative i counts from the end, out of range is an error
// al_map_get_or(m, k, d): lookup preserving nil; al_map_fold(fn, init, m): unordered entry fold; al_vec_get_or(v, i, d): safe indexed get; al_list_head_or(xs, d): head or default
pub trait AlienTruthy { fn is_alien_truthy(&self) -> bool; } // nil is the only false value
impl AlienTruthy for bool { fn is_alien_truthy(&self) -> bool { *self } }
impl<T> AlienTruthy for Option<T> { fn is_alien_truthy(&self) -> bool { self.is_some() } } // nil is spelled None
impl<T> AlienTruthy for Vec<T> { fn is_alien_truthy(&self) -> bool { true } } // an empty vec is true in Alien
impl<T> AlienTruthy for [T] { fn is_alien_truthy(&self) -> bool { true } }
impl<T: AlienTruthy + ?Sized> AlienTruthy for &T { fn is_alien_truthy(&self) -> bool { (**self).is_alien_truthy() } }
macro_rules! alien_truthy_always { ($($t:ty),+) => { $(impl AlienTruthy for $t { fn is_alien_truthy(&self) -> bool { true } })+ }; }
alien_truthy_always!(i8, i16, i32, i64, i128, isize, u8, u16, u32, u64, u128, usize, f32, f64, char, str, String);
fn al_truthy<T: AlienTruthy + ?Sized>(x: &T) -> bool { x.is_alien_truthy() }
fn al_or<T: AlienTruthy>(a: T, b: impl FnOnce() -> T) -> T { if a.is_alien_truthy() { a } else { b() } } // first non-nil operand
fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored

/// Caps the monomorphization chain so mutually instantiating constrained generics fail closed instead of
/// specializing forever.
pub fn xa_tr_depth_cap() -> Val {
    16
}

/// Tests whether a character code is ASCII lowercase or a digit, the bytes a z-encoded component keeps verbatim
/// (`z` itself excepted, which `xa-tr-zenc-loop` doubles).
pub fn xa_tr_mangle_ok_p(c: Val) -> Val {
    (((c >= 97) && (c <= 122)) || ((c >= 48) && (c <= 57)))
}

/// Lowercase hex digit of one nibble, the alphabet of the `z<hh>` byte escape.
pub fn xa_tr_hex_digit(v: Val) -> Val {
    (&"0123456789abcdef"[v..(v + 1)] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
}

/// Z-encodes a lowercased component byte by byte: `z` doubles to `zz`, `[a-y0-9]` is kept and any other byte
/// becomes `z` plus its two hex digits. Decoding is left to right and unambiguous (a `z` is followed by `z` or by
/// a hex digit), and the result never contains `_`, the separator of every generated name.
pub fn xa_tr_zenc_loop(s: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        let c = al_at(s, i);
        xa_tr_zenc_loop(s, (i + 1), n, concat(acc, (if (c == 122) { "zz" } else { (if al_truthy(&(xa_tr_mangle_ok_p(c))) { (&s[i..(i + 1)] /* approximate: byte-string sub, panics off a UTF-8 boundary */) } else { concat("z", concat(xa_tr_hex_digit(al_div(c, 16)), xa_tr_hex_digit((c - (16 * al_div(c, 16)))))) }) })))
    }
}

/// Lowercases a trait, type or method name and z-encodes it into one component of a generated name.
pub fn xa_tr_zenc(s: Val) -> Val {
    let low = string_downcase(s);
    xa_tr_zenc_loop(low, 0, low.len(), "")
}

/// Value of one lowercase hex digit of a `z<hh>` escape, or -1 for any other byte.
pub fn xa_tr_hex_val(c: Val) -> Val {
    if ((c >= 48) && (c <= 57)) {
        (c - 48)
    } else if ((c >= 97) && (c <= 102)) {
        (c - 87)
    } else {
        -1
    }
}

/// Decodes one z-encoded component left to right, the inverse of `xa-tr-zenc-loop` (`zz` is `z`, `z<hh>` the byte
/// with those hex digits, any other byte itself); nil when the component is not a well-formed encoding.
pub fn xa_tr_zdec_loop(s: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else if (!(al_at(s, i) == 122)) {
        xa_tr_zdec_loop(s, (i + 1), n, concat(acc, (&s[i..(i + 1)] /* approximate: byte-string sub, panics off a UTF-8 boundary */)))
    } else if (((i + 1) < n) && (al_at(s, (i + 1)) == 122)) {
        xa_tr_zdec_loop(s, (i + 2), n, concat(acc, "z"))
    } else if ((i + 2) >= n) {
        None
    } else {
        let hi = xa_tr_hex_val(al_at(s, (i + 1)));
        let lo = xa_tr_hex_val(al_at(s, (i + 2)));
        if ((hi < 0) || (lo < 0)) {
            None
        } else {
            xa_tr_zdec_loop(s, (i + 3), n, concat(acc, bytes_byte(((hi * 16) + lo))))
        }
    }
}

/// Returns the trait-name start offset in an impl helper (`__xat_impl_` -> 11) or parameterized-impl template
/// (`__xat_bimpl_` -> 12), or 0 for any other symbol name.
pub fn xa_tr_helper_trait_off(nm: Val) -> Val {
    if ((nm.len() > 11) &&
        (al_at(nm, 0) == 95) &&
        (al_at(nm, 4) == 116) &&
        ((&nm[0..11] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__xat_impl_")) {
        11
    } else if ((nm.len() > 12) &&
        (al_at(nm, 0) == 95) &&
        (al_at(nm, 4) == 116) &&
        ((&nm[0..12] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__xat_bimpl_")) {
        12
    } else {
        0
    }
}

/// Trait an impl helper `__xat_impl_<trait>_<type>_<method>` or parameterized-impl template
/// `__xat_bimpl_<trait>_<ctor>_<method>` implements a method of, decoded from the first component (`mz2ford` -> `m/ord`),
/// or nil for any other name. Module privacy checks a helper reference as this trait (`xa-mod-priv-fail`).
pub fn xa_tr_helper_trait(nm: Val) -> Val {
    let off = xa_tr_helper_trait_off(nm);
    if (off == 0) {
        None
    } else {
        let e = string_find(nm, "_", off);
        if (e <= off) {
            None
        } else {
            xa_tr_zdec_loop((&nm[off..e] /* approximate: byte-string sub, panics off a UTF-8 boundary */), 0, (e - off), "")
        }
    }
}

/// Base name of a possibly module-qualified lowercase name: everything after the last `/`, the name itself when
/// it carries no module prefix.
pub fn xa_tr_base_name(nm: Val) -> Val {
    let sl = xa_mod_last_slash(nm, 0, -1);
    if (sl < 0) {
        nm
    } else {
        (&nm[(sl + 1)..nm.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    }
}

/// Module a qualified lowercase name belongs to, or nil for an unqualified one.
pub fn xa_tr_name_mod(nm: Val) -> Val {
    let sl = xa_mod_last_slash(nm, 0, -1);
    if (sl <= 0) {
        None
    } else {
        (&nm[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    }
}

/// Tests whether a declared trait or trait-method name is a plain name, or the `mod/name` form module flattening
/// gives a declaration written inside `(module ...)`: one `/`, a valid module name before it and a non-empty base
/// name after it. User source can spell neither (`xa-mod-rw-mem-name` rejects a `/` in a declared name), so this
/// keeps a forged qualified name out of the trait table.
pub fn xa_tr_qual_name_ok_p(nm: Val) -> Val {
    let sl = xa_mod_last_slash(nm, 0, -1);
    if (nm.len() == 0) {
        None
    } else if (sl < 0) {
        true
    } else if ((sl == 0) || (sl == (nm.len() - 1))) {
        None
    } else if (string_find((&nm[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */), "/", 0) >= 0) {
        None
    } else {
        xa_mod_valid_name_p((&nm[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    }
}

/// Builds the impl helper name `__xat_impl_<trait>_<type>_<method>` of the shared naming contract from an
/// already-mangled type component, which is one z-encoded name for a named target and the `_`-joined components
/// of the constructor and its arguments for a structured one (`list_i64`).
pub fn xa_tr_impl_name_c(tr: Val, comp: Val, m: Val) -> Val {
    concat("__xat_impl_", concat(xa_tr_zenc(tr), concat("_", concat(comp, concat("_", xa_tr_zenc(xa_tr_base_name(m)))))))
}

/// Builds the impl helper name `__xat_impl_<trait>_<type>_<method>` of the shared naming contract. The method
/// component is the trait's own base name: a trait declared inside `(module m ...)` names its methods `m/cmp`
/// and an impl written inside another module defines them under its own prefix, while both describe the one
/// method `cmp` of the one trait `m/Ord`, whose qualified name already keeps the helper apart from every other
/// trait's.
pub fn xa_tr_impl_name(tr: Val, ty: Val, m: Val) -> Val {
    xa_tr_impl_name_c(tr, xa_tr_zenc(ty), m)
}

/// Name of the template definition one method of a parameterized impl lowers to. The template is an ordinary
/// constrained generic over the impl's own type parameters, from which Pass B monomorphizes the
/// `__xat_impl_<trait>_<target>_<method>` helper of each concrete target type it is asked for.
pub fn xa_tr_bimpl_name(tr: Val, hcomp: Val, m: Val) -> Val {
    concat("__xat_bimpl_", concat(xa_tr_zenc(tr), concat("_", concat(hcomp, concat("_", xa_tr_zenc(xa_tr_base_name(m)))))))
}

/// Tests whether a lowered name is a parameterized impl's method template. Pass B registers one as a
/// constrained generic even when the impl constrains none of its type parameters, so an unconstrained blanket
/// impl is monomorphized through the same worklist as a constrained one.
pub fn xa_tr_bimpl_name_p(nm: Val) -> Val {
    (
        (!nm.is_none()) &&
        (
            (nm.len() > 12) &&
            ((&nm[0..12] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__xat_bimpl_")
        )
    )
}

/// Appends one `_<component>` per concrete type argument of a monomorphized instance.
pub fn xa_tr_spec_sfx(comps: Val, acc: Val) -> Val {
    if comps.is_none() {
        acc
    } else {
        xa_tr_spec_sfx(tail(comps), concat(acc, concat("_", head(comps))))
    }
}

/// Builds the specialization name `<fn>__xat_<type>...` of the shared naming contract from the mangled
/// components of its concrete type arguments.
pub fn xa_tr_spec_name(fn_: Val, comps: Val) -> Val {
    concat(string_downcase(fn_), concat("__xat", xa_tr_spec_sfx(comps, "")))
}

/// Builds the name `<fn>__xat__chk` of a template's abstract check copy. Its empty first type component sets it
/// apart from every specialization, whose components are never empty.
pub fn xa_tr_chk_name(fn_: Val) -> Val {
    concat(string_downcase(fn_), "__xat__chk")
}

/// Primitive types a trait may be implemented for, alongside named struct and ADT types. `int` and `num` are the
/// long-form spellings of the numeric builtins: an impl may target either, and a trait method signature or a
/// specialization may name either. Each keys as itself, so `int` and `i64` never share one impl.
pub fn xa_tr_prim_type_p(s: Val) -> Val {
    xa_str_in(s, "i64", "f64", "str", "sym", "bool", "int", "num")
}

/// Tests whether a type expression is a `(struct X)` reference, the spelling the alias expander gives a bare struct
/// or ADT name inside an alias body.
pub fn xa_tr_struct_ref_p(ty: Val) -> Val {
    (
        pairp(ty) &&
        (
            symbolp(head(ty)) &&
            (
                (!head(ty).is_none()) &&
                (
                    (string_downcase(head(ty).to_string()) == "struct") &&
                    (
                        pairp(tail(ty)) &&
                        (tail(tail(ty)).is_none() && (symbolp(head(tail(ty))) && (!head(tail(ty)).is_none())))
                    )
                )
            )
        )
    )
}

/// Returns the lowercase name of a named type expression (a `(struct X)` reference names `x`), or nil for compound
/// and non-type shapes.
pub fn xa_tr_tyname(ty: Val) -> Val {
    if ty.is_none() {
        None
    } else if symbolp(ty) {
        string_downcase(ty.to_string())
    } else if al_truthy(&(xa_tr_struct_ref_p(ty))) {
        string_downcase(head(tail(ty)).to_string())
    } else {
        None
    }
}

/// Renders a type expression for an error message or for structural type comparison.
pub fn xa_tr_ty_show(ty: Val) -> Val {
    if ty.is_none() {
        "?"
    } else if symbolp(ty) {
        ty.to_string()
    } else if stringp(ty) {
        ty
    } else {
        format_sexp(ty)
    }
}

/// Case-insensitive structural key of a type expression, the comparison used by every signature check. A
/// `(struct X)` reference left by alias expansion keys as `x`, the type it names, and every structural record keys
/// in its canonical field order, so two spellings of one record type share one key.
pub fn xa_tr_ty_key(ty: Val) -> Val {
    string_downcase(xa_tr_ty_show(xa_tr_unstruct(xa_tr_rec_canon(ty), None)))
}

/// Canonical spelling of a type expression: every `(record ...)` inside it with its fields sorted by key label
/// (`&open`, its row variable and `!record` kept, via Feature B's `xa-rec-sort-raw`); the identity when none.
pub fn xa_tr_rec_canon(ty: Val) -> Val {
    if al_truthy(&(xa_tr_has_rec_p(vec![ty]))) {
        xa_rec_sort_raw(ty)
    } else {
        ty
    }
}

/// Explicit-stack test for a `record` / `!record` head anywhere inside a type expression.
pub fn xa_tr_has_rec_p(stk: Val) -> Val {
    if stk.is_none() {
        None
    } else if pairp(head(stk)).is_none() {
        xa_tr_has_rec_p(tail(stk))
    } else if al_truthy(&(xa_rec_type_p(head(stk)))) {
        true
    } else {
        xa_tr_has_rec_p(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))))
    }
}

/// Replaces every `(struct X)` reference inside a type expression with `X` itself, unless `X` is one of the type
/// variables `tvs` in scope (there the reference is what keeps the struct apart from the variable).
pub fn xa_tr_unstruct(ty: Val, tvs: Val) -> Val {
    if pairp(ty).is_none() {
        ty
    } else if al_truthy(&(xa_tr_struct_ref_p(ty))) {
        if al_truthy(&(xa_str_in_list_p(string_downcase(head(tail(ty)).to_string()), tvs))) {
            ty
        } else {
            head(tail(ty))
        }
    } else {
        xa_tr_unstruct_list(ty, tvs, None)
    }
}

/// Spine walk of `xa-tr-unstruct`, preserving a dotted tail.
pub fn xa_tr_unstruct_list(xs: Val, tvs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if pairp(xs).is_none() {
        xa_tr_rev_onto(acc, xs)
    } else {
        xa_tr_unstruct_list(tail(xs), tvs, cons(xa_tr_unstruct(head(xs), tvs), acc))
    }
}

/// Canonical identity of an impl target type: the lowercase name of a named type, or the structural key of a
/// constructor application such as `(list i64)`. It keys the `i:` impl table and the `im:` method table, so a
/// concrete impl and the call site that dispatches to it always agree on one spelling for one type.
pub fn xa_tr_ty_ident(ty: Val) -> Val {
    let nm = xa_tr_tyname(ty);
    if (!nm.is_none()) {
        nm
    } else if pairp(ty) {
        xa_tr_ty_key(ty)
    } else {
        None
    }
}

/// Mangled name component of a type expression: a named type gives its own z-encoding, and a constructor
/// application joins the z-encoded head and arguments with `_`, so `(list i64)` reads `list_i64` and
/// `(pair i64 str)` reads `pair_i64_str`. A `_` separator is the one byte a component may contain that a
/// z-encoded name may not, so two types of different nesting could in principle share a component;
/// `xa-tr-chk-impl-name-uniq` and `xa-tr-enqueue` compare the canonical owner key and reject that fail-closed,
/// which keeps one generated helper from silently answering two targets. Records mangle in canonical field order,
/// and the empty closed record `(record)` reads `record`. An argument no component spells gets one anyway
/// (`xa-tr-ty-arg-comp`), so `(list (fn (i64) i64))` reads `list_fn_z28i64z29_i64`. Every `(struct X)` reference is
/// read as `X` first, as `xa-tr-ty-key` reads it, so an alias-expanded `(fn ((struct Pt) i64) i64)` and the written
/// `(fn (Pt i64) i64)` share one component. nil for a non-type shape.
pub fn xa_tr_ty_comp(ty: Val) -> Val {
    xa_tr_ty_comp_1(xa_tr_unstruct(xa_tr_rec_canon(ty), None))
}

/// Worker of `xa-tr-ty-comp` over an already canonical type expression with no `(struct X)` reference.
pub fn xa_tr_ty_comp_1(ty: Val) -> Val {
    let nm = xa_tr_tyname(ty);
    if (!nm.is_none()) {
        xa_tr_zenc(nm)
    } else if (al_truthy(&(xa_rec_type_p(ty))) && tail(ty).is_none()) {
        xa_tr_zenc(string_downcase(head(ty).to_string()))
    } else if (pairp(ty) &&
        al_truthy(&(xa_proper_list_p(ty))) &&
        symbolp(head(ty)) &&
        (!head(ty).is_none()) &&
        pairp(tail(ty))) {
        xa_tr_ty_comp_args(tail(ty), xa_tr_zenc(head(ty).to_string()))
    } else {
        None
    }
}

/// Appends one `_<component>` per type argument of a constructor application (`xa-tr-ty-arg-comp`).
pub fn xa_tr_ty_comp_args(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else if (pairp(xs).is_none() || acc.is_none()) {
        None
    } else {
        xa_tr_ty_comp_args(tail(xs), xa_tr_ty_comp_join(acc, xa_tr_ty_arg_comp(head(xs))))
    }
}

/// Component of one constructor argument: its own (`xa-tr-ty-comp-1`), else the z-encoding of its printed form (`()`
/// for nil) for a shape no component spells, such as a `fn` type's parameter list `(i64)`, `()` or
/// `((list i64) str)`, a pure `()` effect set or a literal vector length. Printing is injective under the One Reader
/// rule and the encoding holds no `_`, so no two such arguments share a component; a printed form can still meet a type
/// name (`(i64)` and a struct named `|(i64)|`) or a `_` join, which the owner-key checks above and in
/// `xa-trdyn-thunk` reject.
pub fn xa_tr_ty_arg_comp(x: Val) -> Val {
    let c = xa_tr_ty_comp_1(x);
    if (!c.is_none()) {
        c
    } else if x.is_none() {
        xa_tr_zenc("()")
    } else {
        xa_tr_zenc(format_sexp(x))
    }
}

/// Joins one more mangled component onto a constructor's; a nil component (none since `xa-tr-ty-arg-comp`) propagates.
pub fn xa_tr_ty_comp_join(acc: Val, c: Val) -> Val {
    if c.is_none() {
        None
    } else {
        concat(acc, concat("_", c))
    }
}

/// Arity of a built-in impl target constructor, or -1 when the head names no built-in container. These are the
/// container types a parameterized or structured impl may target besides the program's own generic types.
pub fn xa_tr_ctor_arity(h: Val) -> Val {
    if al_truthy(&(xa_str_in(h, "list", "vec", "pvec", "?"))) {
        1
    } else if (h == "pair") {
        2
    } else {
        -1
    }
}

/// Diagnostic for a structured impl target whose constructor is applied to the wrong number of arguments.
pub fn xa_tr_ctor_arity_err(h: Val, n: Val, tdisp: Val, tydisp: Val) -> Val {
    panic!("{}", concat("Impl error: target ", concat(tydisp, concat(" of trait ", concat(tdisp, concat(" applies ", concat(h, concat(" to ", concat(n.to_string(), " type arguments")))))))));
}

/// Validates the constructor of a structured impl target: one of the built-in containers at its own arity, or a
/// declared generic struct or ADT at its declared arity. A type seeded from a sibling interface publishes no
/// arity, so any non-empty one is accepted there and the typechecker reports a wrong one.
pub fn xa_tr_chk_ctor(h: Val, n: Val, tdisp: Val, tydisp: Val, ctx: Val) -> Val {
    let a = xa_tr_ctor_arity(h);
    let hit = xa_avl_get(concat("tyn:", h), ctx);
    if (a >= 0) {
        if (a == n) {
            true
        } else {
            xa_tr_ctor_arity_err(h, n, tdisp, tydisp)
        }
    } else if (xa_sb_has_p(concat("ty:", h), ctx)).is_none() {
        panic!("{}", concat("Impl error: unknown target constructor ", concat(h, concat(" in ", concat(tydisp, concat(" for trait ", tdisp))))));
    } else if (hit.is_none() || (tail(hit) == n)) {
        true
    } else {
        xa_tr_ctor_arity_err(h, n, tdisp, tydisp)
    }
}

/// Records the program's type aliases in the trait table when it has any: its own `(type ...)` declarations and the
/// `__xa_type_meta` records of the sibling interface `xa-tr-seed-ctx` stashed, with the struct and ADT names they
/// may not shadow. Pass A runs before the alias pass, so it expands trait signatures, impl signatures and field
/// types with the same tables the alias pass then applies to the rest of the program.
pub fn xa_tr_alias_env(forms: Val, ctx: Val) -> Val {
    let hit = xa_avl_get(" ?ifm", ctx);
    let ifm = (if hit.is_none() { None } else { tail(hit) });
    if (xa_ta_has_alias_p(forms, ifm)).is_none() {
        ctx
    } else {
        let sdmap = xa_ta_collect_sd_loop(ifm, xa_ta_collect_sd_loop(forms, None));
        let tamap = head(xa_ta_collect_aliases(forms, sdmap, xa_ta_seed_metas(ifm, sdmap, None), None));
        let ctx1 = xa_avl_put(" ?ta", cons(sdmap, tamap), ctx);
        xa_tr_exp_seeded(xa_avl_keys_stk(vec![ctx1], None), ctx1)
    }
}

/// Re-reads every trait seeded from a sibling interface through the alias tables, so a sibling's signature written
/// against an alias it exports compares like this unit's own (expansion is idempotent on expanded types).
pub fn xa_tr_exp_seeded(ks: Val, ctx: Val) -> Val {
    if ks.is_none() {
        ctx
    } else {
        let k = head(ks);
        let hit = if (stringp(k) &&
                (k.len() > 2) &&
                ((&k[0..2] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "t:")) {
            xa_avl_get(k, ctx)
        } else {
            None
        };
        xa_tr_exp_seeded(tail(ks), if hit.is_none() {
            ctx
        } else {
            {
                let rec = tail(hit);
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
            }
        })
    }
}

/// Expands the type aliases of one type expression the trait passes compare, the type variables `tvs` in scope
/// shadowing aliases of the same name, and unwraps the `(struct X)` references expansion writes. The identity
/// when the program declares no alias.
pub fn xa_tr_exp_ty(ty: Val, tvs: Val, ctx: Val) -> Val {
    let ta = xa_avl_get(" ?ta", ctx);
    if (ta.is_none() || ty.is_none()) {
        ty
    } else {
        xa_tr_unstruct(xa_ta_rw_type(ty, xa_ta_tpset_submap(tvs, None), head(tail(ta)), tail(tail(ta)), xa_ta_type_lim(0)), tvs)
    }
}

/// Expands the declared type of every `(name . type)` parameter pair.
pub fn xa_tr_exp_params(ps: Val, tvs: Val, ctx: Val, acc: Val) -> Val {
    if pairp(ps).is_none() {
        reverse(acc)
    } else {
        xa_tr_exp_params(tail(ps), tvs, ctx, cons(cons(head(head(ps)), xa_tr_exp_ty(tail(head(ps)), tvs, ctx)), acc))
    }
}

/// Re-reads a trait's method signatures after alias expansion (the trait parameter shadowing any alias of the same
/// name), so call sites, impl checks and interface metadata all see the types the alias pass gives the program: a
/// `(k Num)` parameter under `(type Num i64)` then accepts an `i64` argument as an ordinary function does. A
/// defaulted method keeps its body in the eighth slot untouched: only its signature is expanded.
pub fn xa_tr_exp_recs(recs: Val, tp: Val, ctx: Val, acc: Val) -> Val {
    if (xa_avl_get(" ?ta", ctx)).is_none() {
        recs
    } else if recs.is_none() {
        reverse(acc)
    } else {
        let r = head(recs);
        let tvs = (if pairp(tp) { tp } else { vec![tp] });
        xa_tr_exp_recs(tail(recs), tp, ctx, cons(
            vec![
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
    }
}

/// Lowercase names of the type parameters of a struct or ADT header `(Name a ...)`, nil for a plain name.
pub fn xa_tr_hdr_tvs(hdr: Val, acc: Val) -> Val {
    if pairp(hdr).is_none() {
        reverse(acc)
    } else if (symbolp(head(hdr)) && (!head(hdr).is_none())) {
        xa_tr_hdr_tvs(tail(hdr), cons(string_downcase(head(hdr).to_string()), acc))
    } else {
        xa_tr_hdr_tvs(tail(hdr), acc)
    }
}

/// Tests whether any `!`-prefixed uniqueness or effect token appears inside a type expression.
pub fn xa_tr_has_bang_loop(stk: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if x.is_none() {
            xa_tr_has_bang_loop(rem)
        } else if symbolp(x) {
            if (al_truthy(&(xa_sym_bang_p(x))) && xa_tref_efftok_p(x).is_none()) {
                true
            } else {
                xa_tr_has_bang_loop(rem)
            }
        } else if pairp(x) {
            xa_tr_has_bang_loop(cons(head(x), cons(tail(x), rem)))
        } else {
            xa_tr_has_bang_loop(rem)
        }
    }
}

/// Entry point of the `!unique` / `!effect` ban inside trait method parameter and return types.
pub fn xa_tr_has_bang_p(x: Val) -> Val {
    xa_tr_has_bang_loop(vec![x])
}

/// Substitutes one type-parameter name with a concrete type inside a declared type expression.
pub fn xa_tr_subst_tp(ty: Val, tp: Val, tysym: Val) -> Val {
    if tp.is_none() {
        xa_trmp_subst_mode(ty, tysym)
    } else if ty.is_none() {
        ty
    } else if symbolp(ty) {
        if (string_downcase(ty.to_string()) == tp) {
            tysym
        } else {
            ty
        }
    } else if pairp(ty) {
        cons(xa_tr_subst_tp1(head(ty), tp, tysym), xa_tr_subst_tp1(tail(ty), tp, tysym))
    } else {
        ty
    }
}

/// Indirection keeping `xa-tr-subst-tp` free of non-tail direct self-recursion.
pub fn xa_tr_subst_tp1(ty: Val, tp: Val, tysym: Val) -> Val {
    xa_tr_subst_tp(ty, tp, tysym)
}

/// Substitutes a whole type-parameter environment inside a declared type expression.
pub fn xa_tr_subst_env(ty: Val, tyenv: Val) -> Val {
    if ty.is_none() {
        ty
    } else if symbolp(ty) {
        let hit = xa_avl_get(string_downcase(ty.to_string()), tyenv);
        if hit.is_none() {
            ty
        } else {
            tail(hit)
        }
    } else if pairp(ty) {
        cons(xa_tr_subst_one(head(ty), tyenv), xa_tr_subst_one(tail(ty), tyenv))
    } else {
        ty
    }
}

/// Indirection keeping `xa-tr-subst-env` free of non-tail direct self-recursion.
pub fn xa_tr_subst_one(ty: Val, tyenv: Val) -> Val {
    xa_tr_subst_env(ty, tyenv)
}

/// Flattens a `(!io !fs)` capability list into lowercase names for order-insensitive comparison.
pub fn xa_tr_norm_effs_loop(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if pairp(xs) {
        xa_tr_norm_effs_loop(tail(xs), cons(string_downcase(head(xs).to_string()), acc))
    } else {
        reverse(acc)
    }
}

/// Normalizes the optional effect clause of a trait or impl method into a comparable name list.
pub fn xa_tr_norm_effs(has: Val, raw: Val) -> Val {
    if has.is_none() {
        None
    } else if symbolp(raw) {
        vec![string_downcase(raw.to_string())]
    } else {
        xa_tr_norm_effs_loop(raw, None)
    }
}

/// Tests membership of one effect name inside a normalized clause.
pub fn xa_tr_eff_member_p(e: Val, xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if (e == head(xs)) {
        true
    } else {
        xa_tr_eff_member_p(e, tail(xs))
    }
}

/// Tests that every effect of the first clause appears in the second.
pub fn xa_tr_eff_subset_p(as_: Val, bs: Val) -> Val {
    if as_.is_none() {
        true
    } else if al_truthy(&(xa_tr_eff_member_p(head(as_), bs))) {
        xa_tr_eff_subset_p(tail(as_), bs)
    } else {
        None
    }
}

/// Compares two effect clauses as sets so declaration order never changes acceptance.
pub fn xa_tr_eff_same_p(as_: Val, bs: Val) -> Val {
    (if al_truthy(&(xa_tr_eff_subset_p(as_, bs))) { xa_tr_eff_subset_p(bs, as_) } else { None })
}

/// Validates one typed trait method parameter, returning `(name . type)`. A parameter may not be named `result`,
/// the name a contract gives the return value: carried onto an impl, an `ensures` clause would read the argument.
pub fn xa_tr_parse_param(p: Val, mdisp: Val, tdisp: Val) -> Val {
    if (pairp(p) &&
        al_truthy(&(xa_proper_list_p(p))) &&
        symbolp(head(p)) &&
        pairp(tail(p)) &&
        tail(tail(p)).is_none()) {
        if (string_downcase(head(p).to_string()) == "result") {
            panic!("{}", concat("Trait error: method ", concat(mdisp, concat(" of trait ", concat(tdisp, " may not name a parameter result (result names the return value in contracts)")))));
        } else {
            cons(string_downcase(head(p).to_string()), nth(1, p))
        }
    } else {
        panic!("{}", concat("Trait error: method ", concat(mdisp, concat(" of trait ", concat(tdisp, " requires typed parameters ((x a) ...)")))));
    }
}

/// Tests whether a parameter list binds the name `result`.
pub fn xa_tr_params_bind_result_p(ps: Val) -> Val {
    if pairp(ps).is_none() {
        None
    } else if (symbolp(head(ps)) && (string_downcase(head(ps).to_string()) == "result")) {
        true
    } else if (pairp(head(ps)) &&
        symbolp(head(head(ps))) &&
        (string_downcase(head(head(ps)).to_string()) == "result")) {
        true
    } else {
        xa_tr_params_bind_result_p(tail(ps))
    }
}

/// Collects and validates the typed parameter list of one trait method.
pub fn xa_tr_parse_params(ps: Val, mdisp: Val, tdisp: Val, seen: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else if pairp(ps).is_none() {
        panic!("{}", concat("Trait error: method ", concat(mdisp, concat(" of trait ", concat(tdisp, " has a malformed parameter list")))));
    } else {
        let pr = xa_tr_parse_param(head(ps), mdisp, tdisp);
        let _dup = if al_truthy(&(xa_sb_has_p(head(pr), seen))) {
            panic!("{}", concat("Trait error: duplicate parameter ", concat(head(pr), concat(" in method ", concat(mdisp, concat(" of trait ", tdisp))))))
        } else {
            true
        };
        xa_tr_parse_params(tail(ps), mdisp, tdisp, xa_avl_put(head(pr), true, seen), cons(pr, acc))
    }
}

/// Index of the first parameter declared with the trait's own type parameter: the dispatch position.
pub fn xa_tr_disp_idx(ps: Val, tp: Val, i: Val) -> Val {
    if ps.is_none() {
        -1
    } else if (xa_tr_tyname(tail(head(ps))) == tp) {
        i
    } else {
        xa_tr_disp_idx(tail(ps), tp, (i + 1))
    }
}

/// Tests whether a lowercase name belongs to the language itself: a runtime builtin, a special form or definition
/// keyword, a builtin type, a public embedded-stdlib helper, or a contract or declaration keyword. Calls resolve
/// by head name, so a trait method so named would redirect every ordinary call of the builtin (in this unit and in
/// every sibling seeded with the trait) to an impl of the trait author's choosing.
pub fn xa_tr_builtin_name_p(nm: Val) -> Val {
    if (!xa_builtin_info(nm).is_none()) {
        true
    } else {
        al_or(
            xa_mac_thread_bad_head_p(nm),
            || al_or(
                xa_chk_shape_special_p(nm),
                || al_or(
                    xa_builtin_type_name_p(nm),
                    || al_or(
                        xa_pub_std_name_p(nm),
                        || xa_str_in(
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
    }
}

/// Tests whether a datum is a capability clause: a `!cap` symbol or a list headed by one.
pub fn xa_tr_cap_spec_p(x: Val) -> Val {
    al_or(xa_sym_bang_p(x), || (if pairp(x) { xa_sym_bang_p(head(x)) } else { None }))
}

/// Validates the contract clauses that may follow a trait method's return type and effect clause: each must be a
/// `(requires e)`, `(ensures e)` or `(decreases e ...)` form; anything else is a malformed effect clause.
pub fn xa_tr_chk_contracts(cs: Val, mdisp: Val, tdisp: Val) -> Val {
    if cs.is_none() {
        true
    } else if (pairp(cs) &&
        pairp(head(cs)) &&
        al_truthy(&(xa_proper_list_p(head(cs)))) &&
        symbolp(head(head(cs))) &&
        pairp(tail(head(cs))) &&
        al_truthy(&(xa_str_in(string_downcase(head(head(cs)).to_string()), "requires", "ensures", "decreases")))) {
        xa_tr_chk_contracts(tail(cs), mdisp, tdisp)
    } else {
        panic!("{}", concat("Trait error: method ", concat(mdisp, concat(" of trait ", concat(tdisp, " has a malformed effect clause")))));
    }
}

/// Validates one trait method form `(m ((x a) ...) -> R [!eff] [(requires ...) (ensures ...) ...])` into
/// `(mlow mdisp params ret effs dispatch-index contracts)`. The method name may not contain `/`, take a reserved
/// `__xat_` name, or name a builtin, so a trait can never capture a module helper or a builtin call.
pub fn xa_tr_parse_method(m: Val, tdisp: Val, tp: Val) -> Val {
    let _sh = if (pairp(m) &&
            al_truthy(&(xa_proper_list_p(m))) &&
            symbolp(head(m)) &&
            (!head(m).is_none()) &&
            pairp(tail(m))) {
        true
    } else {
        panic!("{}", concat("Trait error: malformed method in trait ", tdisp))
    };
    let mdisp = head(m).to_string();
    let mlow = string_downcase(mdisp);
    let _nm = (if ((mdisp.len() == 0) ||
        xa_tr_qual_name_ok_p(mlow).is_none() ||
        al_truthy(&(xa_sym_bang_p(head(m))))) { panic!("{}", concat("Trait error: invalid method name ", concat(mdisp, concat(" in trait ", tdisp)))) } else { (if al_truthy(&(xa_tr_reserved_name_p(mlow))) { panic!("{}", concat("Trait error: forbidden internal compiler name ", concat(mlow, ": the __xat_ prefix is reserved for trait lowering"))) } else { (if al_truthy(&(xa_tr_builtin_name_p(xa_tr_base_name(mlow)))) { panic!("{}", concat("Trait error: method ", concat(mdisp, concat(" of trait ", concat(tdisp, " may not take the name of a builtin, special form or keyword"))))) } else { true }) }) });
    let ps = nth(1, m);
    let rest = tail(tail(m));
    let _ret = if (pairp(rest) && symbolp(head(rest)) && (head(rest).to_string() == "->") && pairp(tail(rest))) {
        true
    } else {
        panic!("{}", concat("Trait error: method ", concat(mdisp, concat(" of trait ", concat(tdisp, " must declare a return type")))))
    };
    let ret = nth(1, rest);
    let tail_2 = tail(tail(rest));
    let has = (if pairp(tail_2) { xa_tr_cap_spec_p(head(tail_2)) } else { None });
    let ctrs = (if al_truthy(&(has)) { tail(tail_2) } else { tail_2 });
    let _eok = xa_tr_chk_contracts(ctrs, mdisp, tdisp);
    let effs = xa_tr_norm_effs(has, (if al_truthy(&(has)) { head(tail_2) } else { None }));
    let _bor = xa_bor_chk_trait_sig(ps, ret, mdisp, tdisp);
    let _bang = if (al_truthy(&(xa_tr_has_bang_p(ps))) || al_truthy(&(xa_tr_has_bang_p(ret)))) {
        panic!("{}", concat("Trait error: uniqueness annotation ! is not supported in the signature of method ", concat(mdisp, concat(" of trait ", tdisp))))
    } else {
        true
    };
    let params = xa_tr_parse_params(ps, mdisp, tdisp, None, None);
    let idx = xa_tr_disp_idx(params, tp, 0);
    let _idx = if (al_truthy(&(tp)) && (idx < 0)) {
        panic!("{}", concat("Trait error: method ", concat(mdisp, concat(" of trait ", concat(tdisp, concat(" must take a parameter of type ", tp))))))
    } else {
        true
    };
    vec![mlow, mdisp, params, ret, effs, idx, ctrs]
}

/// Tests whether a trait body entry is a default method definition rather than a body-less method header. The
/// head is matched by base name: module flattening qualifies the method name (`m/le`) and leaves the `def`
/// keyword bare, but a lowered form carrying an older qualified head (`m/def`) still reads as a default.
pub fn xa_tr_dmethod_p(m: Val) -> Val {
    if pairp(m) {
        if al_truthy(&(xa_proper_list_p(m))) {
            if symbolp(head(m)) {
                if (!head(m).is_none()) {
                    if al_truthy(&(xa_str_in(xa_tr_base_name(string_downcase(head(m).to_string())), "def", "defun"))) {
                        (pairp(tail(m)) && (symbolp(nth(1, m)) && ((!((nth(1, m)).is_none())) && pairp(tail(tail(m))))))
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Splits the leading `requires` / `ensures` / `decreases` clauses off a default method body, returning
/// `(contract-clauses . remaining-body)`.
pub fn xa_tr_split_ctrs(body: Val, acc: Val) -> Val {
    if (pairp(body) &&
        pairp(head(body)) &&
        symbolp(head(head(body))) &&
        (!head(head(body)).is_none()) &&
        al_truthy(&(xa_str_in(string_downcase(head(head(body)).to_string()), "requires", "ensures", "decreases")))) {
        xa_tr_split_ctrs(tail(body), cons(head(body), acc))
    } else {
        cons(reverse(acc), body)
    }
}

/// Validates one default method `(def m ((x a) ...) -> R [!eff] [contracts] body ...)` written inside a trait.
/// Its signature is rebuilt into the body-less header shape and validated by `xa-tr-parse-method`, so a default
/// is held to the same rules as a required method (declared return type, typed parameters, no `!unique`, a
/// parameter at the trait's own type parameter). The record's eighth slot keeps the body, which an impl that
/// omits the method inherits at its own target type.
pub fn xa_tr_parse_dmethod(m: Val, tdisp: Val, tp: Val) -> Val {
    let mdisp = (nth(1, m)).to_string();
    let sig = xa_split_defun_sig(tail(tail(tail(m))));
    let _r = if al_truthy(&(nth(0, sig))) {
        true
    } else {
        panic!("{}", concat("Trait error: default method ", concat(mdisp, concat(" of trait ", concat(tdisp, " must declare a return type")))))
    };
    let sp = xa_tr_split_ctrs(nth(4, sig), None);
    let body = tail(sp);
    let _b = if pairp(body) {
        true
    } else {
        panic!("{}", concat("Trait error: default method ", concat(mdisp, concat(" of trait ", concat(tdisp, " has no body")))))
    };
    let hdr = xa_append_fast(
        vec![nth(1, m), nth(2, m), sym("->"), nth(1, sig)],
        xa_append_fast((if al_truthy(&(nth(2, sig))) { vec![nth(3, sig)] } else { None }), head(sp))
    );
    xa_append_fast(xa_tr_parse_method(hdr, tdisp, tp), vec![body])
}

/// Validates every method of one trait, rejecting duplicates and collisions with other traits in scope. A
/// `(def m ...)` entry declares a default method, a bare `(m ((x a) ...) -> R)` entry a required one.
/// True for the two definition heads a `(trait ...)` body may use to introduce a default method. A trait method
/// is always a member of the trait, so the private `def-` and `defun-local` heads are not among them. Module
/// flattening, the interface scanner, the CLI scanners, the self-test audit and Stage-0 all answer this same
/// question, so none of them ever reads an entry as a default method that Pass A then rejects.
pub fn xa_tr_trait_def_head_p(hn: Val) -> Val {
    xa_str_in(xa_tr_base_name(hn), "def", "defun")
}

/// Rejects a `def-` or `defun-local` entry in a trait body by name, instead of letting it fall through to the
/// bare-signature parser and be reported as a method called `def-`.
pub fn xa_tr_chk_trait_entry(m: Val, tdisp: Val) -> Val {
    if (pairp(m) &&
        symbolp(head(m)) &&
        (!head(m).is_none()) &&
        al_truthy(&(xa_str_in(xa_tr_base_name(string_downcase(head(m).to_string())), "def-", "defun-local")))) {
        panic!("{}", concat("Trait error: trait ", concat(tdisp, concat(" may not declare a private ", concat(head(m).to_string(), " method; every method of a trait is a member of it, so a default method is written (def ...)")))));
    } else {
        true
    }
}

/// Parses and validates all required and default method entries of a trait declaration, rejecting duplicates.
pub fn xa_tr_parse_methods(ms: Val, tdisp: Val, tp: Val, ctx: Val, seen: Val, acc: Val) -> Val {
    if ms.is_none() {
        reverse(acc)
    } else if pairp(ms).is_none() {
        panic!("{}", concat("Trait error: malformed trait ", tdisp));
    } else {
        let _pv = xa_tr_chk_trait_entry(head(ms), tdisp);
        let rec = if al_truthy(&(xa_tr_dmethod_p(head(ms)))) {
            xa_tr_parse_dmethod(head(ms), tdisp, tp)
        } else {
            xa_tr_parse_method(head(ms), tdisp, tp)
        };
        let mlow = nth(0, rec);
        let _bal = xa_bor_chk_trait_rec(rec, tdisp, ctx);
        let _dup = if al_truthy(&(xa_sb_has_p(mlow, seen))) {
            panic!("{}", concat("Trait error: duplicate method ", concat(nth(1, rec), concat(" in trait ", tdisp))))
        } else {
            true
        };
        let hit = if al_truthy(&(xa_sb_has_p(concat("at:", mlow), ctx))) {
            xa_avl_get(concat("at:", mlow), ctx)
        } else {
            xa_avl_get(concat("m:", mlow), ctx)
        };
        let _col = if hit.is_none() {
            true
        } else {
            panic!("{}", concat("Trait error: method ", concat(nth(1, rec), concat(" of trait ", concat(tdisp, concat(" collides with trait ", tail(hit)))))))
        };
        xa_tr_parse_methods(tail(ms), tdisp, tp, ctx, xa_avl_put(mlow, true, seen), cons(rec, acc))
    }
}

/// Registers each method of a trait in the global method-to-trait index.
pub fn xa_tr_add_methods(recs: Val, tlow: Val, ctx: Val) -> Val {
    if recs.is_none() {
        ctx
    } else {
        xa_tr_add_methods(tail(recs), tlow, xa_avl_put(concat("m:", nth(0, head(recs))), tlow, ctx))
    }
}

/// Fails closed when a trait method is not owned by the trait's own module: module flattening qualifies every
/// method of a trait declared inside `(module m ...)` with that module, so a record naming another module (or a
/// qualified method on an unqualified trait) could only come from a forged lowered form. A default method is
/// the one exception: module flattening puts the module prefix on the `def` keyword that heads its entry
/// rather than on the method name, so its name arrives unqualified and stays a plain global call name.
pub fn xa_tr_chk_method_mods(recs: Val, tmod: Val, tdisp: Val) -> Val {
    if recs.is_none() {
        true
    } else if (xa_tr_name_mod(nth(0, head(recs))) == tmod) {
        xa_tr_chk_method_mods(tail(recs), tmod, tdisp)
    } else if ((!((xa_nth_safe(7, head(recs))).is_none())) && (xa_tr_name_mod(nth(0, head(recs)))).is_none()) {
        xa_tr_chk_method_mods(tail(recs), tmod, tdisp)
    } else {
        panic!("{}", concat("Trait error: method ", concat(nth(1, head(recs)), concat(" of trait ", concat(tdisp, " is not owned by the module declaring the trait")))));
    }
}

/// Bound on the supertrait closure walk, so a forged or future cyclic trait table stops instead of looping.
pub fn xa_tr_super_cap() -> Val {
    256
}

/// Tests whether a trait body entry is the `:super` keyword introducing the supertrait clause.
pub fn xa_tr_super_kw_p(x: Val) -> Val {
    (symbolp(x) && ((!x.is_none()) && (string_downcase(x.to_string()) == ":super")))
}

/// Splits an optional `:super <spec>` clause off a trait body, returning `(spec-entries . remaining-methods)`.
/// A single supertrait may be written `(Eq a)` and several `((Eq a) (Show a))`; the two are told apart by
/// whether the first element of the spec is the trait name or a nested clause.
pub fn xa_tr_split_super(xs: Val, disp: Val) -> Val {
    if (if pairp(xs) { xa_tr_super_kw_p(head(xs)) } else { None }).is_none() {
        cons(None, xs)
    } else {
        let _p = if pairp(tail(xs)) {
            true
        } else {
            panic!("{}", concat("Trait error: trait ", concat(disp, " declares :super with no supertrait")))
        };
        let spec = nth(1, xs);
        let _s = if (pairp(spec) && al_truthy(&(xa_proper_list_p(spec)))) {
            true
        } else {
            panic!("{}", concat("Trait error: trait ", concat(disp, " has a malformed :super clause")))
        };
        let entries = (if symbolp(head(spec)) { vec![spec] } else { spec });
        cons(entries, tail(tail(xs)))
    }
}

/// Validates one `(Super a)` entry of a `:super` clause into the supertrait's lowercase name: the name must be
/// a trait already declared (a module-qualified `m/Eq` included) and must be applied to the declaring trait's
/// own type parameter, so a supertrait can never constrain an unrelated type.
pub fn xa_tr_super_name(e: Val, disp: Val, tp: Val, low: Val, ctx: Val) -> Val {
    let _sh = if (pairp(e) &&
            al_truthy(&(xa_proper_list_p(e))) &&
            symbolp(head(e)) &&
            (!head(e).is_none()) &&
            pairp(tail(e)) &&
            tail(tail(e)).is_none() &&
            symbolp(nth(1, e)) &&
            (!((nth(1, e)).is_none()))) {
        true
    } else {
        panic!("{}", concat("Trait error: trait ", concat(disp, " has a malformed :super clause")))
    };
    let sdisp = head(e).to_string();
    let slow = string_downcase(sdisp);
    let _tv = if (string_downcase((nth(1, e)).to_string()) == tp) {
        true
    } else {
        panic!("{}", concat("Trait error: supertrait ", concat(sdisp, concat(" of trait ", concat(disp, concat(" must be applied to the type parameter ", tp))))))
    };
    let _self = if (slow == low) {
        panic!("{}", concat("Trait error: trait ", concat(disp, " is its own supertrait")))
    } else {
        true
    };
    let _k = if al_truthy(&(xa_sb_has_p(concat("t:", slow), ctx))) {
        true
    } else {
        panic!("{}", concat("Trait error: unknown supertrait ", concat(sdisp, concat(" of trait ", disp))))
    };
    let _cy = if al_truthy(&(xa_tr_eff_member_p(low, xa_tr_all_supers(slow, ctx)))) {
        panic!("{}", concat("Trait error: supertrait cycle between ", concat(disp, concat(" and ", sdisp))))
    } else {
        true
    };
    slow
}

/// Validates every entry of a `:super` clause, dropping a repeated supertrait.
pub fn xa_tr_super_names(es: Val, disp: Val, tp: Val, low: Val, ctx: Val, acc: Val) -> Val {
    if pairp(es).is_none() {
        reverse(acc)
    } else {
        let s = xa_tr_super_name(head(es), disp, tp, low, ctx);
        xa_tr_super_names(tail(es), disp, tp, low, ctx, (if al_truthy(&(xa_tr_eff_member_p(s, acc))) { acc } else { cons(s, acc) }))
    }
}

/// Direct supertraits recorded for one trait, nil for a trait with none and for one seeded from a sibling
/// interface (the XIF1 metadata carries no supertrait slot, so a seeded trait is read as having none).
pub fn xa_tr_supers_of(tlow: Val, ctx: Val) -> Val {
    let h = xa_avl_get(concat("t:", tlow), ctx);
    if h.is_none() {
        None
    } else {
        xa_nth_safe(3, tail(h))
    }
}

/// Breadth-first supertrait closure of a work list, each trait visited once and the walk bounded.
pub fn xa_tr_super_close(work: Val, ctx: Val, seen: Val, acc: Val, n: Val) -> Val {
    if (pairp(work).is_none() || (n > xa_tr_super_cap())) {
        reverse(acc)
    } else if al_truthy(&(xa_sb_has_p(head(work), seen))) {
        xa_tr_super_close(tail(work), ctx, seen, acc, (n + 1))
    } else {
        xa_tr_super_close(xa_append_fast(tail(work), xa_tr_supers_of(head(work), ctx)), ctx, xa_avl_put(head(work), true, seen), cons(head(work), acc), (n + 1))
    }
}

/// Every supertrait of one trait, transitively and without the trait itself: the constraints a `(a Ord)` bound
/// implies and the impls an `(impl (Ord T) ...)` must find for `T`.
pub fn xa_tr_all_supers(tlow: Val, ctx: Val) -> Val {
    xa_tr_super_close(xa_tr_supers_of(tlow, ctx), ctx, xa_avl_put(tlow, true, None), None, 0)
}

/// Display name of a declared trait, falling back to its lowercase name for one seeded without a record.
pub fn xa_tr_trait_disp(tlow: Val, ctx: Val) -> Val {
    let h = xa_avl_get(concat("t:", tlow), ctx);
    if h.is_none() {
        tlow
    } else {
        nth(0, tail(h))
    }
}

/// Validates one `(trait (Name a) [:super ...] (method ...) ...)` declaration into the shared trait table.
pub fn xa_tr_add_trait(f: Val, ctx: Val) -> Val {
    if al_truthy(&(xa_trmp_trait_form_p(f))) {
        xa_trmp_add_trait(f, ctx)
    } else {
        xa_tr_add_trait_1(f, ctx)
    }
}

/// The Wave-T11 single-parameter path of `xa-tr-add-trait`.
pub fn xa_tr_add_trait_1(f: Val, ctx: Val) -> Val {
    let hdr = (if pairp(tail(f)) { nth(1, f) } else { None });
    let _sh = if (al_truthy(&(xa_proper_list_p(f))) &&
            pairp(hdr) &&
            al_truthy(&(xa_proper_list_p(hdr))) &&
            symbolp(head(hdr))) {
        true
    } else {
        panic!("{}", "Trait error: expected (trait (Name a) (method ((x a) ...) -> R) ...)")
    };
    let disp = head(hdr).to_string();
    let low = string_downcase(disp);
    let _sp = xa_rec_chk_decl_name(disp);
    let tps = tail(hdr);
    let _np = if (pairp(tps) && tail(tps).is_none() && symbolp(head(tps))) {
        true
    } else {
        panic!("{}", concat("Trait error: trait ", concat(disp, " expects exactly 1 type parameter")))
    };
    let _eff = (if xa_sym_bang_p(head(tps)).is_none() { true } else { (if al_truthy(&(xa_tref_evar_name(head(tps)))) { panic!("{}", concat("Trait error: trait ", concat(disp, " expects at least 1 type parameter"))) } else { panic!("{}", concat("Trait error: invalid effect parameter ", concat(head(tps).to_string(), concat(" in the header of trait ", disp)))) }) });
    let tpraw = head(tps).to_string();
    let tp = string_downcase(tpraw);
    let _tpok = if (al_truthy(&(xa_prim_type_name_p(tp))) || (string_find(tpraw, "/", 0) >= 0)) {
        panic!("{}", concat("Trait error: invalid type parameter ", concat(tpraw, concat(" in trait ", disp))))
    } else {
        true
    };
    let _nmok = if (al_truthy(&(xa_builtin_type_name_p(xa_tr_base_name(low)))) ||
            xa_tr_qual_name_ok_p(low).is_none() ||
            al_truthy(&(xa_decl_name_bad_p(head(hdr))))) {
        panic!("{}", concat("Trait error: invalid trait name ", disp))
    } else {
        true
    };
    let _dup = if al_truthy(&(xa_sb_has_p(concat("t:", low), ctx))) {
        panic!("{}", concat("Trait error: duplicate trait ", disp))
    } else {
        true
    };
    let sp = xa_tr_split_super(tail(tail(f)), disp);
    let supers = xa_tr_super_names(head(sp), disp, tp, low, ctx, None);
    let ms = tail(sp);
    let _m0 = if pairp(ms) {
        true
    } else {
        panic!("{}", concat("Trait error: trait ", concat(disp, " declares no methods")))
    };
    let recs = xa_tr_exp_recs(xa_tr_parse_methods(ms, disp, tp, ctx, None, None), tp, ctx, None);
    let _mm = xa_tr_chk_method_mods(recs, xa_tr_name_mod(low), disp);
    let _ef = xa_tref_chk_trait(recs, None, disp);
    let ctx1 = xa_avl_put(concat("t:", low), vec![disp, tp, recs, supers], ctx);
    xa_tr_add_methods(recs, low, ctx1)
}

/// Records a struct or variant field accessor so monomorphization can infer the type it reads back (after alias
/// expansion, the owner's type parameters `tvs` shadowing aliases of the same name).
pub fn xa_tr_add_fields(owner: Val, fields: Val, tvs: Val, ctx: Val) -> Val {
    if pairp(fields).is_none() {
        ctx
    } else {
        let fl = head(fields);
        let fname = (if symbolp(fl) { string_downcase(fl.to_string()) } else { (if (pairp(fl) && symbolp(head(fl))) { string_downcase(head(fl).to_string()) } else { None }) });
        let fty = if (pairp(fl) && pairp(tail(fl))) {
            xa_tr_exp_ty(xa_nt_strip_marker(nth(1, fl)), tvs, ctx)
        } else {
            None
        };
        let ctx1 = if fname.is_none() {
            ctx
        } else {
            xa_avl_put(concat("acc:", concat(owner, concat("-", fname))), fty, ctx)
        };
        xa_tr_add_fields(owner, tail(fields), tvs, ctx1)
    }
}

/// Records every ADT variant constructor and its accessors under the owning data type.
pub fn xa_tr_add_variants(tlow: Val, vars: Val, tvs: Val, ctx: Val) -> Val {
    if pairp(vars).is_none() {
        ctx
    } else {
        let v = head(vars);
        let vlow = (if symbolp(v) { string_downcase(v.to_string()) } else { (if (pairp(v) && symbolp(head(v))) { string_downcase(head(v).to_string()) } else { None }) });
        let ctx1 = (if vlow.is_none() { ctx } else { xa_avl_put(concat("var:", vlow), tlow, ctx) });
        let ctx2 = if (al_truthy(&(vlow)) && pairp(v)) {
            xa_trmp_note_fields(
                concat("vf:", vlow),
                tlow,
                tvs,
                tail(v),
                xa_tr_add_fields(vlow, tail(v), tvs, ctx1)
            )
        } else {
            ctx1
        };
        xa_tr_add_variants(tlow, tail(vars), tvs, ctx2)
    }
}

/// Display name of a user type header, or nil when the header is malformed.
pub fn xa_tr_hdr_disp(hdr: Val) -> Val {
    if hdr.is_none() {
        None
    } else if symbolp(hdr) {
        hdr.to_string()
    } else if (pairp(hdr) && symbolp(head(hdr))) {
        head(hdr).to_string()
    } else {
        None
    }
}

/// Collects every user type name, constructor and accessor a trait impl or type inference may name.
pub fn xa_tr_collect_types(forms: Val, ctx: Val) -> Val {
    if forms.is_none() {
        ctx
    } else {
        let f = head(forms);
        if (pairp(f) && symbolp(head(f)) && pairp(tail(f))) {
            let hn = string_downcase(head(f).to_string());
            let disp = xa_tr_hdr_disp(nth(1, f));
            if (al_truthy(&(disp)) && ((hn == "struct") || (hn == "defstruct"))) {
                let low = string_downcase(disp);
                let tvs = xa_tr_hdr_tvs((if pairp(nth(1, f)) { tail(nth(1, f)) } else { None }), None);
                let c1 = xa_avl_put(concat("ty:", low), disp, ctx);
                let c2 = xa_avl_put(concat("tyn:", low), xa_list_len(tvs), xa_avl_put(concat("mk:make-", low), low, c1));
                xa_tr_collect_types(tail(forms), xa_trmp_note_fields(
                    concat("mkf:make-", low),
                    low,
                    tvs,
                    tail(tail(f)),
                    xa_tr_add_fields(low, tail(tail(f)), tvs, c2)
                ))
            } else if (al_truthy(&(disp)) && (hn == "data")) {
                let low = string_downcase(disp);
                let tvs = xa_tr_hdr_tvs((if pairp(nth(1, f)) { tail(nth(1, f)) } else { None }), None);
                let c1 = xa_avl_put(concat("tyn:", low), xa_list_len(tvs), xa_avl_put(concat("ty:", low), disp, ctx));
                xa_tr_collect_types(tail(forms), xa_tr_add_variants(low, tail(tail(f)), tvs, c1))
            } else if ((hn == "__xa_struct_meta") && stringp(nth(1, f))) {
                let low = string_downcase(nth(1, f));
                xa_tr_collect_types(tail(forms), xa_avl_put(concat("mk:make-", low), low, xa_avl_put(concat("ty:", low), low, ctx)))
            } else if ((hn == "__xa_data_meta") && stringp(nth(1, f))) {
                let low = string_downcase(nth(1, f));
                xa_tr_collect_types(tail(forms), xa_avl_put(concat("ty:", low), low, ctx))
            } else if (al_truthy(&(disp)) && (hn == "type")) {
                xa_tr_collect_types(tail(forms), xa_trat_note_alias(f, disp, ctx))
            } else {
                xa_tr_collect_types(tail(forms), ctx)
            }
        } else {
            xa_tr_collect_types(tail(forms), ctx)
        }
    }
}

/// Collects and validates every `(trait ...)` declaration of the program.
pub fn xa_tr_collect_traits(forms: Val, ctx: Val) -> Val {
    if forms.is_none() {
        ctx
    } else {
        let f = head(forms);
        if (pairp(f) && symbolp(head(f)) && (string_downcase(head(f).to_string()) == "trait")) {
            xa_tr_collect_traits(tail(forms), xa_tr_add_trait(f, ctx))
        } else {
            xa_tr_collect_traits(tail(forms), ctx)
        }
    }
}

/// Display name of an impl target type, falling back to the lowercase name for primitives.
pub fn xa_tr_type_disp(tylow: Val, ctx: Val) -> Val {
    let hit = (if tylow.is_none() { None } else { xa_avl_get(concat("ty:", tylow), ctx) });
    if hit.is_none() {
        if tylow.is_none() {
            "?"
        } else {
            tylow
        }
    } else {
        tail(hit)
    }
}

/// Looks up one declared method of a trait by its lowercase name.
pub fn xa_tr_find_method(recs: Val, mlow: Val) -> Val {
    if recs.is_none() {
        None
    } else if (nth(0, head(recs)) == mlow) {
        head(recs)
    } else if (xa_tr_base_name(nth(0, head(recs))) == xa_tr_base_name(mlow)) {
        head(recs)
    } else {
        xa_tr_find_method(tail(recs), mlow)
    }
}

/// Lowercase names of a parameterized impl's type parameters, read from its lowered header parameters `hps` (`a` or
/// `(a Trait ...)`), so the impl's method signatures expand aliases with those variables shadowing same-named aliases.
pub fn xa_tr_hps_names(hps: Val, acc: Val) -> Val {
    if pairp(hps).is_none() {
        reverse(acc)
    } else if pairp(head(hps)) {
        xa_tr_hps_names(tail(hps), cons(string_downcase(head(head(hps)).to_string()), acc))
    } else {
        xa_tr_hps_names(tail(hps), cons(string_downcase(head(hps).to_string()), acc))
    }
}

/// Validates that an impl method's declared parameters match the trait signature at the target type, both sides
/// compared after type alias expansion (the impl's type variables `tvs` shadowing aliases of the same name).
pub fn xa_tr_chk_params(ips: Val, tps: Val, tp: Val, tysym: Val, mdisp: Val, tdisp: Val, tydisp: Val, i: Val, ctx: Val, tvs: Val) -> Val {
    if (ips.is_none() && tps.is_none()) {
        true
    } else if (ips.is_none() || tps.is_none()) {
        panic!("{}", concat("Impl error: method ", concat(mdisp, concat(" of trait ", concat(tdisp, concat(" for ", concat(tydisp, " has the wrong parameter count")))))));
    } else {
        let ip = head(ips);
        let want = xa_tr_subst_tp(tail(head(tps)), tp, tysym);
        let _sh = if (pairp(ip) && al_truthy(&(xa_proper_list_p(ip))) && symbolp(head(ip)) && pairp(tail(ip))) {
            true
        } else {
            panic!("{}", concat("Impl error: method ", concat(mdisp, concat(" of trait ", concat(tdisp, concat(" for ", concat(tydisp, " requires typed parameters")))))))
        };
        let _ty = if (xa_tr_ty_key(xa_tr_exp_ty(nth(1, ip), tvs, ctx)) == xa_tr_ty_key(want)) {
            true
        } else {
            panic!("{}", concat("Impl error: parameter ", concat(head(ip).to_string(), concat(" of method ", concat(mdisp, concat(" of trait ", concat(tdisp, concat(" for ", concat(tydisp, concat(" must have type ", xa_tr_ty_show(want)))))))))))
        };
        xa_tr_chk_params(tail(ips), tail(tps), tp, tysym, mdisp, tdisp, tydisp, (i + 1), ctx, tvs)
    }
}

/// Generated name of one lowered impl method: the shared `__xat_impl_` contract for a concrete target, or the
/// `__xat_bimpl_` template name when `hps` names the type parameters of a parameterized impl.
pub fn xa_tr_method_sym(tlow: Val, tycomp: Val, mlow: Val, hps: Val) -> Val {
    string_to_symbol(if hps.is_none() {
        xa_tr_impl_name_c(tlow, tycomp, mlow)
    } else {
        xa_tr_bimpl_name(tlow, tycomp, mlow)
    })
}

/// Header of one lowered impl method: the bare helper name, or a constrained generic header over the type
/// parameters of a parameterized impl.
pub fn xa_tr_method_hdr(nm: Val, hps: Val) -> Val {
    if hps.is_none() {
        nm
    } else {
        cons(nm, hps)
    }
}

/// Lowers one impl method `def` to its mangled definition after checking it against the trait signature.
pub fn xa_tr_lower_method(d: Val, trec: Val, tlow: Val, tdisp: Val, tycomp: Val, tydisp: Val, tysym: Val, hps: Val, seen: Val, ctx: Val) -> Val {
    let _sh = if (pairp(d) &&
            symbolp(head(d)) &&
            al_truthy(&(xa_proper_list_p(d))) &&
            al_truthy(&(xa_str_in(string_downcase(head(d).to_string()), "def", "defun", "def-", "defun-local"))) &&
            pairp(tail(d)) &&
            symbolp(nth(1, d)) &&
            pairp(tail(tail(d)))) {
        true
    } else {
        panic!("{}", concat("Impl error: expected (def method ((x T) ...) -> R body) in impl of trait ", concat(tdisp, concat(" for ", tydisp))))
    };
    let mdisp = (nth(1, d)).to_string();
    let mlow0 = string_downcase(mdisp);
    let tp = nth(1, trec);
    let mrec = xa_tr_find_method(nth(2, trec), mlow0);
    let mlow = (if mrec.is_none() { mlow0 } else { nth(0, mrec) });
    let _known = if mrec.is_none() {
        panic!("{}", concat("Impl error: trait ", concat(tdisp, concat(" has no method ", mdisp))))
    } else {
        true
    };
    let _dup = if al_truthy(&(xa_sb_has_p(mlow, seen))) {
        panic!("{}", concat("Impl error: duplicate method ", concat(mdisp, concat(" in impl of trait ", concat(tdisp, concat(" for ", tydisp))))))
    } else {
        true
    };
    let ips = nth(2, d);
    let sig = xa_split_defun_sig(tail(tail(tail(d))));
    let hasret = nth(0, sig);
    let rawret = nth(1, sig);
    let hascap = nth(2, sig);
    let rawcap = nth(3, sig);
    let body = nth(4, sig);
    let _r = if al_truthy(&(hasret)) {
        true
    } else {
        panic!("{}", concat("Impl error: method ", concat(mdisp, concat(" of trait ", concat(tdisp, concat(" for ", concat(tydisp, " must declare a return type")))))))
    };
    let _b = if pairp(body) {
        true
    } else {
        panic!("{}", concat("Impl error: method ", concat(mdisp, concat(" of trait ", concat(tdisp, concat(" for ", concat(tydisp, " has no body")))))))
    };
    let _res = if al_truthy(&(xa_tr_params_bind_result_p(ips))) {
        panic!("{}", concat("Impl error: method ", concat(mdisp, concat(" of trait ", concat(tdisp, concat(" for ", concat(tydisp, " may not name a parameter result (result names the return value in contracts)")))))))
    } else {
        true
    };
    let tvs = xa_tr_hps_names(hps, None);
    let _p = xa_tr_chk_params(ips, nth(2, mrec), tp, tysym, mdisp, tdisp, tydisp, 0, ctx, tvs);
    let _cc = xa_tr_chk_ctr_capture(xa_nth_safe(6, mrec), nth(2, mrec), ips, mdisp, tdisp, tydisp, xa_tr_ref_tn(ctx));
    let want = xa_tr_subst_tp(nth(3, mrec), tp, tysym);
    let _rt = if (xa_tr_ty_key(xa_tr_exp_ty(rawret, tvs, ctx)) == xa_tr_ty_key(want)) {
        true
    } else {
        panic!("{}", concat("Impl error: method ", concat(mdisp, concat(" of trait ", concat(tdisp, concat(" for ", concat(tydisp, concat(" must return ", xa_tr_ty_show(want)))))))))
    };
    let _ef = if al_truthy(&(xa_tref_set_eq_p(
            xa_tref_norm((if al_truthy(&(hascap)) { rawcap } else { None }), None),
            xa_tref_norm(nth(4, mrec), None)
        ))) {
        true
    } else {
        panic!("{}", concat("Impl error: method ", concat(mdisp, concat(" of trait ", concat(tdisp, concat(" for ", concat(tydisp, " declares effects that differ from the trait")))))))
    };
    let nm = xa_tr_method_sym(tlow, tycomp, mlow, hps);
    let tctr = xa_tr_carry_ctrs(xa_nth_safe(6, mrec), xa_tr_ctr_binds(nth(2, mrec), ips, None), None);
    let body2 = xa_append_fast(tctr, body);
    let tail_2 = (if al_truthy(&(hascap)) { cons(rawcap, body2) } else { body2 });
    cons(
        mlow,
        cons(sym("def"), cons(xa_tr_method_hdr(nm, hps), cons(ips, cons(sym("->"), cons(rawret, tail_2)))))
    )
}

/// Positional `let` bindings carrying a trait method's parameters onto one impl's: `(x n)` binds the trait's name
/// `x` to the impl parameter `n` in the same slot. Slots whose names agree, and `result`, need no binding.
pub fn xa_tr_ctr_binds(tps: Val, ips: Val, acc: Val) -> Val {
    if (pairp(tps).is_none() || pairp(ips).is_none()) {
        reverse(acc)
    } else {
        let tn = head(head(tps));
        let ip = head(ips);
        let in_ = (if (pairp(ip) && symbolp(head(ip)) && (!head(ip).is_none())) { head(ip) } else { None });
        xa_tr_ctr_binds(tail(tps), tail(ips), if (in_.is_none() || tn.is_none() || (tn == string_downcase(in_.to_string())) || (tn == "result")) {
            acc
        } else {
            cons(vec![string_to_symbol(tn), in_], acc)
        })
    }
}

/// Pushes the reversed prefix back onto a list tail, rebuilding a list in source order.
pub fn xa_tr_rev_onto(acc: Val, tail_2: Val) -> Val {
    if acc.is_none() {
        tail_2
    } else {
        xa_tr_rev_onto(tail(acc), cons(head(acc), tail_2))
    }
}

/// Rejects an impl method parameter named like a function the trait's carried `requires` / `ensures` clauses call, or
/// like any other free name they read. The clauses run inside the impl method, where that parameter shadows the name: a
/// trait method refined with `Even`, or written `(requires (even-p y))` or `(requires (funcall even-p y))`, reached an
/// impl parameter `even-p` instead, waiving the contract or trapping "Not callable" on valid data. A trait parameter's
/// name is exempt, since the carried clause rebinds it to the impl argument in its slot (`xa-tr-ctr-binds`). `tn` holds
/// the unit's ADT variants (`xa-tr-ref-tn`), so a nullary variant `F1` in a carried `match` arm is a constructor, not a
/// pattern variable that hid the arm's `(F1)` call from the check.
pub fn xa_tr_chk_ctr_capture(cs: Val, tps: Val, ips: Val, mdisp: Val, tdisp: Val, tydisp: Val, tn: Val) -> Val {
    let tset = xa_tr_pname_set(tps, None);
    let iset = xa_ref_fv_add_names(ips, None);
    let hit = xa_tr_ctr_capture_hit(cs, tset, iset, None, tn);
    let vhit = (if hit.is_none() { xa_tr_ctr_capture_hit(cs, tset, iset, true, tn) } else { None });
    if (hit.is_none() && vhit.is_none()) {
        true
    } else {
        panic!("{}", concat("Impl error: a contract of method ", concat(mdisp, concat(" of trait ", concat(tdisp, concat(" carried onto its impl for ", concat(tydisp, concat((if hit.is_none() { " references " } else { " calls " }), concat((if hit.is_none() { vhit } else { hit }), ", which an impl parameter of the same name shadows there; rename that parameter")))))))));
    }
}

/// Lowercase names of a trait method's parsed `(name . type)` parameters as a lookup set.
pub fn xa_tr_pname_set(tps: Val, acc: Val) -> Val {
    if pairp(tps).is_none() {
        acc
    } else {
        xa_tr_pname_set(tail(tps), xa_avl_put(head(head(tps)), true, acc))
    }
}

/// First function name a `requires` / `ensures` clause of `cs` calls (or, with `refs`, first free name it calls or reads)
/// that an impl parameter of `iset` binds and no trait parameter of `tset` does, or nil.
pub fn xa_tr_ctr_capture_hit(cs: Val, tset: Val, iset: Val, refs: Val, tn: Val) -> Val {
    if pairp(cs).is_none() {
        None
    } else if (pairp(head(cs)) &&
        symbolp(head(head(cs))) &&
        al_truthy(&(xa_str_in(string_downcase(head(head(cs)).to_string()), "requires", "ensures")))) {
        let hit = xa_tr_capture_preds(tail(head(cs)), tset, iset, refs, tn);
        if hit.is_none() {
            xa_tr_ctr_capture_hit(tail(cs), tset, iset, refs, tn)
        } else {
            hit
        }
    } else {
        xa_tr_ctr_capture_hit(tail(cs), tset, iset, refs, tn)
    }
}

/// `xa-tr-ctr-capture-hit` over the predicates of one clause, each read for its free call heads (`xa-ref-hy-heads`) or,
/// with `refs`, for every free name, a function passed by value included (`xa-ref-free-refs`).
pub fn xa_tr_capture_preds(ps: Val, tset: Val, iset: Val, refs: Val, tn: Val) -> Val {
    if pairp(ps).is_none() {
        None
    } else {
        let ns = if al_truthy(&(refs)) {
            xa_ref_free_refs(head(ps), tn)
        } else {
            xa_ref_hy_heads(head(ps), tn)
        };
        let hit = xa_tr_capture_key(xa_avl_keys_stk(vec![ns], None), tset, iset);
        if hit.is_none() {
            xa_tr_capture_preds(tail(ps), tset, iset, refs, tn)
        } else {
            hit
        }
    }
}

/// The unit's ADT variant names under `__data_var:`, the key the refinement scans read (`xa-ref-collect-vars`), as Pass
/// A records them under `" ?rtn"`, or nil.
pub fn xa_tr_ref_tn(ctx: Val) -> Val {
    let h = xa_avl_get(" ?rtn", ctx);
    if h.is_none() {
        None
    } else {
        tail(h)
    }
}

/// First key of `ks` that `iset` binds and `tset` does not, or nil.
pub fn xa_tr_capture_key(ks: Val, tset: Val, iset: Val) -> Val {
    if ks.is_none() {
        None
    } else if ((!((xa_sb_has_p(head(ks), iset)).is_none())) && (xa_sb_has_p(head(ks), tset)).is_none()) {
        head(ks)
    } else {
        xa_tr_capture_key(tail(ks), tset, iset)
    }
}

/// Wraps every predicate of one contract clause in the `let` of `binds`.
pub fn xa_tr_wrap_preds(ps: Val, binds: Val, acc: Val) -> Val {
    if pairp(ps).is_none() {
        reverse(acc)
    } else {
        xa_tr_wrap_preds(tail(ps), binds, cons(vec![sym("let"), binds, head(ps)], acc))
    }
}

/// The `requires`/`ensures` clauses of a trait method carried onto one impl, in declaration order, every predicate
/// in scope of the trait's parameter names bound to the impl's: capture-free by construction (a local binder of the
/// contract shadows nothing it should not), the meaning alien-lean's capture-avoiding substitution gives the same
/// contract. They precede the impl's own contracts in its lowered body, so `--check-contracts` checks every impl
/// against the trait; a `decreases` clause only describes the trait and is skipped.
pub fn xa_tr_carry_ctrs(cs: Val, binds: Val, acc: Val) -> Val {
    if pairp(cs).is_none() {
        reverse(acc)
    } else if al_truthy(&(xa_str_in(string_downcase(head(head(cs)).to_string()), "requires", "ensures"))) {
        xa_tr_carry_ctrs(tail(cs), binds, cons(
            if binds.is_none() {
                head(cs)
            } else {
                cons(head(head(cs)), xa_tr_wrap_preds(tail(head(cs)), binds, None))
            },
            acc
        ))
    } else {
        xa_tr_carry_ctrs(tail(cs), binds, acc)
    }
}

/// Lowers each method of one impl, returning `(lowered-defs . implemented-method-set)`.
pub fn xa_tr_lower_methods(ds: Val, trec: Val, tlow: Val, tdisp: Val, tycomp: Val, tydisp: Val, tysym: Val, hps: Val, seen: Val, acc: Val, ctx: Val) -> Val {
    if ds.is_none() {
        cons(reverse(acc), seen)
    } else {
        let r = xa_tr_lower_method(head(ds), trec, tlow, tdisp, tycomp, tydisp, tysym, hps, seen, ctx);
        xa_tr_lower_methods(tail(ds), trec, tlow, tdisp, tycomp, tydisp, tysym, hps, xa_avl_put(head(r), true, seen), cons(tail(r), acc), ctx)
    }
}

/// Typed parameters of an inherited default method at one impl's target type: the trait's own parameter names
/// keep their spelling, so the default body binds exactly the names it was written against.
pub fn xa_tr_default_params(ps: Val, tp: Val, tysym: Val, acc: Val) -> Val {
    if pairp(ps).is_none() {
        reverse(acc)
    } else {
        xa_tr_default_params(tail(ps), tp, tysym, cons(vec![string_to_symbol(head(head(ps))), xa_tr_subst_tp(tail(head(ps)), tp, tysym)], acc))
    }
}

/// Substitutes the trait's type parameter `tp` with one impl's target type inside every type annotation of an
/// inherited default method body. Module flattening already qualified the body's member references when the
/// trait was declared inside `(module m ...)` (`xa-mod-rw-trait-method` rewrites a default entry exactly as an
/// impl method), so nothing here touches a call head, a binder name or quoted data: re-qualifying them here
/// renamed the `cmp` of `(let ((cmp ...)) ...)` into a module member and unbound the body's own local.
pub fn xa_tr_dm_subst(xs: Val, tp: Val, tysym: Val) -> Val {
    if pairp(xs).is_none() {
        xs
    } else {
        xa_tr_dm_list(xs, tp, tysym, None)
    }
}

/// Rewrites each element of a form's spine, preserving a dotted tail.
pub fn xa_tr_dm_list(xs: Val, tp: Val, tysym: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if pairp(xs).is_none() {
        xa_tr_rev_onto(acc, xs)
    } else {
        xa_tr_dm_list(tail(xs), tp, tysym, cons(xa_tr_dm_expr(head(xs), tp, tysym), acc))
    }
}

/// Rewrites one expression, descending into the binding forms that carry type annotations and stopping at
/// quoted data.
pub fn xa_tr_dm_expr(x: Val, tp: Val, tysym: Val) -> Val {
    if pairp(x).is_none() {
        x
    } else {
        let hn = (if symbolp(head(x)) { string_downcase(head(x).to_string()) } else { None });
        if hn.is_none() {
            xa_tr_dm_list(x, tp, tysym, None)
        } else if al_truthy(&(xa_str_in(hn, "quote", "quasiquote", "__xa_vec_lit"))) {
            x
        } else if (al_truthy(&(xa_str_in(hn, "let", "let*", "par-let"))) && pairp(tail(x)) && pairp(nth(1, x))) {
            cons(
                head(x),
                cons(xa_tr_dm_bnds(nth(1, x), tp, tysym, None), xa_tr_dm_list(tail(tail(x)), tp, tysym, None))
            )
        } else if ((hn == "lambda") && pairp(tail(x))) {
            xa_tr_dm_lambda(x, tp, tysym)
        } else if (al_truthy(&(xa_str_in(hn, "bind", "mv-let"))) && pairp(tail(x)) && pairp(tail(tail(x)))) {
            cons(
                head(x),
                cons(xa_tr_dm_binders(nth(1, x), tp, tysym, None), xa_tr_dm_list(tail(tail(x)), tp, tysym, None))
            )
        } else {
            xa_tr_dm_list(x, tp, tysym, None)
        }
    }
}

/// Rewrites one `let`/`let*`/`par-let` binding list: a typed `((x T) init)` binder substitutes `T` and every
/// initializer is rewritten, while the binder's own name is left exactly as written.
pub fn xa_tr_dm_bnds(bs: Val, tp: Val, tysym: Val, acc: Val) -> Val {
    if pairp(bs).is_none() {
        reverse(acc)
    } else {
        xa_tr_dm_bnds(tail(bs), tp, tysym, cons(xa_tr_dm_bnd(head(bs), tp, tysym), acc))
    }
}

/// Rewrites one binding entry's binder and initializer.
pub fn xa_tr_dm_bnd(b: Val, tp: Val, tysym: Val) -> Val {
    if pairp(b).is_none() {
        b
    } else {
        cons(xa_tr_dm_binder(head(b), tp, tysym), xa_tr_dm_list(tail(b), tp, tysym, None))
    }
}

/// Rewrites one binder: `(x T)` and `(x T pred)` substitute `T` (and rewrite the refinement predicate); a bare
/// `x` is a value name and is never substituted, so a local spelled like the type parameter keeps its name.
pub fn xa_tr_dm_binder(v: Val, tp: Val, tysym: Val) -> Val {
    if (pairp(v) && pairp(tail(v))) {
        cons(
            head(v),
            cons(xa_tr_subst_tp(nth(1, v), tp, tysym), xa_tr_dm_list(tail(tail(v)), tp, tysym, None))
        )
    } else {
        v
    }
}

/// Rewrites a typed binder list (`lambda` parameters, `bind` and `mv-let` binders).
pub fn xa_tr_dm_binders(ps: Val, tp: Val, tysym: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else if pairp(ps).is_none() {
        xa_tr_rev_onto(acc, ps)
    } else {
        xa_tr_dm_binders(tail(ps), tp, tysym, cons(xa_tr_dm_binder(head(ps), tp, tysym), acc))
    }
}

/// Rewrites a nested `lambda`: its typed parameters, then its optional `-> R` return annotation and body.
pub fn xa_tr_dm_lambda(x: Val, tp: Val, tysym: Val) -> Val {
    cons(
        head(x),
        cons(xa_tr_dm_binders(nth(1, x), tp, tysym, None), xa_tr_dm_lam_rest(tail(tail(x)), tp, tysym))
    )
}

/// Rewrites a lambda's optional `-> R` return annotation and then everything after it.
pub fn xa_tr_dm_lam_rest(rest: Val, tp: Val, tysym: Val) -> Val {
    if (pairp(rest) && symbolp(head(rest)) && (head(rest).to_string() == "->") && pairp(tail(rest))) {
        cons(
            head(rest),
            cons(xa_tr_subst_tp(nth(1, rest), tp, tysym), xa_tr_dm_list(tail(tail(rest)), tp, tysym, None))
        )
    } else {
        xa_tr_dm_list(rest, tp, tysym, None)
    }
}

/// Capability clause of an inherited default method, or nil when the trait declares it pure: the clause a `def`
/// takes, which names no capability at all for a pure method.
pub fn xa_tr_default_caps(effs: Val) -> Val {
    if effs.is_none() {
        None
    } else if tail(effs).is_none() {
        string_to_symbol(head(effs))
    } else {
        xa_tr_syms(effs, None)
    }
}

/// Builds the lowered definition one impl inherits for a defaulted trait method it omits: the trait's own
/// parameter names, signature, contracts and body at the impl's target type, under the impl helper name of the
/// shared naming contract. Every parameter is concrete there, so Pass B resolves the sibling and supertrait
/// method calls of the body to the target's own impls and the inherited method dispatches no more than a
/// written one. The trait's `requires`/`ensures`/`decreases` clauses travel with the body, exactly as
/// `xa-tr-lower-method` carries them onto a written impl method, and the trait's type parameter is substituted
/// through every type annotation the body declares.
pub fn xa_tr_default_def(mrec: Val, tlow: Val, tp: Val, tycomp: Val, tysym: Val, hps: Val, ctx: Val) -> Val {
    let nm = xa_tr_method_sym(tlow, tycomp, nth(0, mrec), hps);
    let ps = xa_tr_default_params(nth(2, mrec), tp, tysym, None);
    let ret = xa_tr_subst_tp(nth(3, mrec), tp, tysym);
    let cap = xa_tr_default_caps(nth(4, mrec));
    let ctrs = xa_tr_dm_subst(xa_tr_carry_ctrs(xa_nth_safe(6, mrec), None, None), tp, tysym);
    let body = xa_tr_dm_subst(nth(7, mrec), tp, tysym);
    let body2 = xa_append_fast(ctrs, body);
    let tail_2 = (if cap.is_none() { body2 } else { cons(cap, body2) });
    cons(sym("def"), cons(xa_tr_method_hdr(nm, hps), cons(ps, cons(sym("->"), cons(ret, tail_2)))))
}

/// Fails closed when an impl leaves a required trait method unimplemented, and generates the inherited
/// definition of every defaulted method it omits.
pub fn xa_tr_inherit_methods(recs: Val, seen: Val, tlow: Val, tp: Val, tdisp: Val, tycomp: Val, tydisp: Val, tysym: Val, hps: Val, ctx: Val, acc: Val) -> Val {
    if recs.is_none() {
        reverse(acc)
    } else if al_truthy(&(xa_sb_has_p(nth(0, head(recs)), seen))) {
        xa_tr_inherit_methods(tail(recs), seen, tlow, tp, tdisp, tycomp, tydisp, tysym, hps, ctx, acc)
    } else if (xa_nth_safe(7, head(recs))).is_none() {
        xa_tr_inherit_methods(tail(recs), seen, tlow, tp, tdisp, tycomp, tydisp, tysym, hps, ctx, cons(xa_trxu_inherit_x(head(recs), tlow, tp, tdisp, tycomp, tydisp, tysym, hps, ctx), acc))
    } else {
        xa_tr_inherit_methods(tail(recs), seen, tlow, tp, tdisp, tycomp, tydisp, tysym, hps, ctx, cons(xa_tr_default_def(head(recs), tlow, tp, tycomp, tysym, hps, ctx), acc))
    }
}

/// Fail-closed backstop for the naming contract: rejects two distinct `(trait, type, method)` triples that would
/// generate one `__xat_impl_` name. The z-encoding of `xa-tr-zenc` is injective, so `(impl (Ord A-B) ...)` and
/// `(impl (Ord A_B) ...)` lower to `__xat_impl_ord_az2db_cmp` and `__xat_impl_ord_az5fb_cmp` and this never fires;
/// it keeps a later generated `def` from silently answering both dispatch sites should the encoding ever regress.
pub fn xa_tr_chk_impl_name_uniq(mangled: Val, owner: Val, ctx: Val) -> Val {
    let prev = xa_avl_get(concat("mn:", mangled), ctx);
    if (prev.is_none() || (tail(prev) == owner)) {
        xa_avl_put(concat("mn:", mangled), owner, ctx)
    } else {
        panic!("{}", concat("Impl error: trait impl methods ", concat(tail(prev), concat(" and ", concat(owner, concat(" both generate ", concat(mangled, "; rename one so the generated names stay distinct")))))));
    }
}

/// Binds each of a trait's methods for one impl target to its generated helper name, checking first that no
/// other impl method already claims that name.
pub fn xa_tr_reg_impl_methods(recs: Val, tlow: Val, tyident: Val, tycomp: Val, ctx: Val) -> Val {
    if recs.is_none() {
        ctx
    } else {
        let m = nth(0, head(recs));
        let owner = xa_tr_k3(tlow, tyident, m);
        let mangled = xa_tr_impl_name_c(tlow, tycomp, m);
        let ctx1 = xa_tr_chk_impl_name_uniq(mangled, owner, ctx);
        xa_tr_reg_impl_methods(tail(recs), tlow, tyident, tycomp, xa_avl_put(concat("im:", owner), mangled, ctx1))
    }
}

/// Records one impl of the program for the supertrait check that runs once the whole top level is lowered.
pub fn xa_tr_note_impl(tlow: Val, tdisp: Val, tysym: Val, tydisp: Val, pat: Val, ctx: Val) -> Val {
    xa_avl_put(" ?impls", cons(vec![tlow, tdisp, tysym, tydisp, pat], xa_tr_impl_notes(ctx)), ctx)
}

/// The impl records noted so far, in reverse declaration order.
pub fn xa_tr_impl_notes(ctx: Val) -> Val {
    let h = xa_avl_get(" ?impls", ctx);
    if h.is_none() {
        None
    } else {
        tail(h)
    }
}

/// Validates one `(impl (Trait Type) (def method ...) ...)` and returns `(lowered-defs . ctx)`. The target is a
/// named type: a structured one such as `(list i64)` is implemented through a parameterized impl of its
/// constructor (`xa-tr-lower-pimpl`), which keeps one impl per trait and constructor and so keeps coherence
/// decidable without an overlap search.
pub fn xa_tr_lower_impl(f: Val, ctx: Val) -> Val {
    let hdr = (if pairp(tail(f)) { nth(1, f) } else { None });
    let _sh = if (al_truthy(&(xa_proper_list_p(f))) &&
            pairp(hdr) &&
            al_truthy(&(xa_proper_list_p(hdr))) &&
            symbolp(head(hdr)) &&
            pairp(tail(hdr)) &&
            tail(tail(hdr)).is_none()) {
        true
    } else {
        panic!("{}", "Impl error: expected (impl (Trait Type) (def method ((x T) ...) -> R body) ...)")
    };
    let tdisp = head(hdr).to_string();
    let tlow = string_downcase(tdisp);
    let trhit = xa_avl_get(concat("t:", tlow), ctx);
    let _tk = (if trhit.is_none() { panic!("{}", concat("Impl error: unknown trait ", tdisp)) } else { true });
    let trec = tail(trhit);
    let tysym = nth(1, hdr);
    let tydisp = xa_tr_ty_show(tysym);
    let tylow = xa_tr_tyname(tysym);
    let tyhit = (if tylow.is_none() { None } else { xa_avl_get(concat("ty:", tylow), ctx) });
    let _tyk = if ((al_truthy(&(tylow)) && al_truthy(&(xa_tr_prim_type_p(tylow)))) || (!tyhit.is_none())) {
        true
    } else {
        panic!("{}", concat("Impl error: invalid target type ", concat(tydisp, concat(" for trait ", concat(tdisp, "; a structured target is implemented by (impl ((a Trait) ...) (Trait (C a ...)) ...)")))))
    };
    let tycomp = xa_tr_zenc(tylow);
    let ikey = concat("i:", xa_tr_k2(tlow, tylow));
    let _dup = if al_truthy(&(xa_sb_has_p(ikey, ctx))) {
        panic!("{}", concat("Impl error: duplicate impl of trait ", concat(tdisp, concat(" for ", tydisp))))
    } else {
        true
    };
    let ds = tail(tail(f));
    let _d0 = if pairp(ds) {
        true
    } else {
        panic!("{}", concat("Impl error: impl of trait ", concat(tdisp, concat(" for ", concat(tydisp, " has no methods")))))
    };
    let lr = xa_tr_lower_methods(ds, trec, tlow, tdisp, tycomp, tydisp, tysym, None, None, None, ctx);
    let inh = xa_tr_inherit_methods(nth(2, trec), tail(lr), tlow, nth(1, trec), tdisp, tycomp, tydisp, tysym, None, ctx, None);
    let ctx1 = xa_avl_put(ikey, tydisp, ctx);
    cons(
        xa_append_fast(head(lr), inh),
        xa_tr_reg_impl_methods(nth(2, trec), tlow, tylow, tycomp, xa_tr_note_impl(tlow, tdisp, tysym, tydisp, None, xa_tr_note_inherited(inh, xa_tr_name_mod(tlow), ctx1)))
    )
}

/// Tests whether an `(impl ...)` form is parameterized: its second element is the trait application and its
/// first the type-parameter list, where a concrete impl already holds a method definition.
pub fn xa_tr_pimpl_form_p(f: Val) -> Val {
    xa_trmp_pimpl_form_p(f)
}

/// Parses the type-parameter list of a parameterized impl into `((name Trait ...) ...)` in declaration order,
/// accepting a bare `a` for an unconstrained parameter and `(a Ord ...)` for a constrained one.
pub fn xa_tr_pimpl_tps(xs: Val, disp: Val, seen: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if pairp(xs).is_none() {
        panic!("{}", concat("Impl error: malformed type parameter list of impl of trait ", disp));
    } else {
        let p = head(xs);
        let s = (if (symbolp(p) && (!p.is_none())) { p } else { (if (pairp(p) && al_truthy(&(xa_proper_list_p(p))) && symbolp(head(p)) && (!head(p).is_none())) { head(p) } else { panic!("{}", concat("Impl error: malformed type parameter list of impl of trait ", disp)) }) });
        let nm = string_downcase(s.to_string());
        let _v = if (al_truthy(&(xa_prim_type_name_p(nm))) ||
                al_truthy(&(xa_sym_bang_p(s))) ||
                (string_find(s.to_string(), "/", 0) >= 0) ||
                al_truthy(&(xa_sb_has_p(nm, seen)))) {
            panic!("{}", concat("Impl error: invalid type parameter ", concat(s.to_string(), concat(" of impl of trait ", disp))))
        } else {
            true
        };
        let ts = if pairp(p) {
            xa_tr_cnames(tail(p), concat("impl of trait ", disp), s.to_string(), None)
        } else {
            None
        };
        xa_tr_pimpl_tps(tail(xs), disp, xa_avl_put(nm, true, seen), cons(cons(nm, ts), acc))
    }
}

/// Header type parameters of the templates one parameterized impl lowers to, mirroring its own declaration.
pub fn xa_tr_pimpl_hps(tps: Val, acc: Val) -> Val {
    if tps.is_none() {
        reverse(acc)
    } else {
        let p = head(tps);
        xa_tr_pimpl_hps(tail(tps), cons(
            if tail(p).is_none() {
                string_to_symbol(head(p))
            } else {
                cons(string_to_symbol(head(p)), xa_tr_syms(tail(p), None))
            },
            acc
        ))
    }
}

/// Lowercase names of the target arguments of a parameterized impl `(C a b)`, or nil when any argument is not a
/// distinct type parameter the impl declares: a blanket impl abstracts over its whole target, never over part.
pub fn xa_tr_targ_names(xs: Val, tps: Val, seen: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if pairp(xs).is_none() {
        None
    } else if (symbolp(head(xs)) && (!head(xs).is_none())).is_none() {
        None
    } else {
        let nm = string_downcase(head(xs).to_string());
        if ((xa_tr_cp_member_p(nm, tps)).is_none() || al_truthy(&(xa_sb_has_p(nm, seen)))) {
            None
        } else {
            xa_tr_targ_names(tail(xs), tps, xa_avl_put(nm, true, seen), cons(nm, acc))
        }
    }
}

/// Validates every constraint of a parameterized impl's type parameters against the declared traits.
pub fn xa_tr_chk_pimpl_tps(tps: Val, disp: Val, ctx: Val) -> Val {
    if tps.is_none() {
        true
    } else {
        let _c = xa_tr_chk_traits(tail(head(tps)), head(head(tps)), concat("impl of trait ", disp), ctx);
        xa_tr_chk_pimpl_tps(tail(tps), disp, ctx)
    }
}

/// Validates one `(impl ((a Trait) ...) (Trait (C a ...)) (def method ...) ...)` and returns
/// `(method-templates . ctx)`. Coherence is enforced here: one parameterized impl per trait and constructor,
/// and never alongside a concrete impl of the same trait for a target of that constructor.
pub fn xa_tr_lower_pimpl(f: Val, ctx: Val) -> Val {
    let tpsraw = nth(1, f);
    let hdr = nth(2, f);
    let _sh = if (al_truthy(&(xa_proper_list_p(f))) &&
            al_truthy(&(xa_proper_list_p(hdr))) &&
            symbolp(head(hdr)) &&
            pairp(tail(hdr)) &&
            tail(tail(hdr)).is_none()) {
        true
    } else {
        panic!("{}", "Impl error: expected (impl ((a Trait) ...) (Trait (C a ...)) (def method ...) ...)")
    };
    let tdisp = head(hdr).to_string();
    let tlow = string_downcase(tdisp);
    let trhit = xa_avl_get(concat("t:", tlow), ctx);
    let _tk = (if trhit.is_none() { panic!("{}", concat("Impl error: unknown trait ", tdisp)) } else { true });
    let trec = tail(trhit);
    let psplit = xa_tref_pimpl_split(tpsraw, tdisp, None, None, None);
    let tps0 = xa_tr_pimpl_tps(head(psplit), tdisp, None, None);
    let _ct = xa_tr_chk_pimpl_tps(tps0, tdisp, ctx);
    let _cs = xa_tref_chk_shorthand(tps0, concat("impl of trait ", tdisp), ctx);
    let wcons = xa_tref_wcons(nth(2, psplit), nth(1, psplit), concat("impl of trait ", tdisp), ctx, None);
    let _dt = xa_tref_chk_determined(nth(1, psplit), wcons, tdisp);
    let tps = xa_tref_merge_ivars(tps0, wcons, None);
    let tysym = nth(1, hdr);
    let tydisp = xa_tr_ty_show(tysym);
    let _tc = if (pairp(tysym) &&
            al_truthy(&(xa_proper_list_p(tysym))) &&
            symbolp(head(tysym)) &&
            (!head(tysym).is_none()) &&
            pairp(tail(tysym))) {
        true
    } else {
        panic!("{}", concat("Impl error: invalid target type ", concat(tydisp, concat(" for trait ", tdisp))))
    };
    let chead = string_downcase(head(tysym).to_string());
    let targs = xa_tr_targ_names(tail(tysym), tps, None, None);
    let _ta = if (al_truthy(&(targs)) && (xa_list_len(targs) == xa_list_len(tps))) {
        true
    } else {
        panic!("{}", concat("Impl error: target ", concat(tydisp, concat(" of trait ", concat(tdisp, " must apply its constructor to each declared type parameter exactly once")))))
    };
    let _ca = xa_tr_chk_ctor(chead, xa_list_len(targs), tdisp, tydisp, ctx);
    let pkey = concat("p:", xa_tr_k2(tlow, chead));
    let _dup = if al_truthy(&(xa_sb_has_p(pkey, ctx))) {
        panic!("{}", concat("Impl error: overlapping impls of trait ", concat(tdisp, concat(" for ", concat(tydisp, " and for an earlier target of the same constructor")))))
    } else {
        true
    };
    let hps = xa_tref_pimpl_hps(xa_tr_pimpl_hps(tps0, None), nth(1, psplit), nth(2, psplit));
    let hcomp = xa_tr_zenc(chead);
    let ds = tail(tail(tail(f)));
    let _d0 = if pairp(ds) {
        true
    } else {
        panic!("{}", concat("Impl error: impl of trait ", concat(tdisp, concat(" for ", concat(tydisp, " has no methods")))))
    };
    let lr = xa_tr_lower_methods(ds, trec, tlow, tdisp, hcomp, tydisp, tysym, hps, None, None, ctx);
    let inh = xa_tr_inherit_methods(nth(2, trec), tail(lr), tlow, nth(1, trec), tdisp, hcomp, tydisp, tysym, hps, ctx, None);
    let ctx1 = xa_avl_put(pkey, vec![tps, targs, tysym, tydisp], ctx);
    cons(
        xa_append_fast(head(lr), inh),
        xa_tr_note_impl(tlow, tdisp, tysym, tydisp, tps, xa_tr_note_inherited(inh, xa_tr_name_mod(tlow), ctx1))
    )
}

/// Tests whether any header parameter carries a `(a Trait ...)` constraint list.
pub fn xa_tr_cparam_list_p(ps: Val) -> Val {
    if ps.is_none() {
        None
    } else if pairp(ps).is_none() {
        None
    } else if pairp(head(ps)) {
        true
    } else if (symbolp(head(ps)) &&
        (!head(ps).is_none()) &&
        (string_downcase(head(ps).to_string()) == ":where")) {
        true
    } else {
        xa_tr_cparam_list_p(tail(ps))
    }
}

/// Tests whether a `def` header declares at least one trait-constrained type parameter.
pub fn xa_tr_cparam_hdr_p(hdr: Val) -> Val {
    if (pairp(hdr) && al_truthy(&(xa_proper_list_p(hdr)))) {
        xa_tr_cparam_list_p(tail(hdr))
    } else {
        None
    }
}

/// Lowercase name a `def`/`def-`/`defun`/`defun-local` header declares, or nil for a malformed header; both the
/// plain `(def f ...)` and the generic `(def (f a) ...)` spellings are accepted without validating them yet.
pub fn xa_tr_def_name(f: Val) -> Val {
    let nm = xa_def_hdr_name(nth(1, f));
    if (nm.is_none() || symbolp(nm).is_none()) {
        None
    } else {
        string_downcase(nm.to_string())
    }
}

/// Tests whether a name intrudes on the `__xat_` namespace the trait lowering owns (impl helpers
/// `__xat_impl_<trait>_<type>_<method>`, specializations `<fn>__xat_<type>...` and template checks).
pub fn xa_tr_reserved_name_p(nm: Val) -> Val {
    if nm.is_none() {
        None
    } else {
        (string_find(nm, "__xat_", 0) >= 0)
    }
}

/// Lowercase names of the fields of a struct or of one ADT variant (`f` or `(f T)` entries): every generated
/// accessor and updater name is derived from one of them.
pub fn xa_tr_field_names(fields: Val, acc: Val) -> Val {
    if pairp(fields).is_none() {
        acc
    } else {
        let fl = head(fields);
        let nm = (if (symbolp(fl) && (!fl.is_none())) { string_downcase(fl.to_string()) } else { (if (pairp(fl) && symbolp(head(fl)) && (!head(fl).is_none())) { string_downcase(head(fl).to_string()) } else { None }) });
        xa_tr_field_names(tail(fields), (if nm.is_none() { acc } else { cons(nm, acc) }))
    }
}

/// Lowercase names the variants of one `data` declaration bind: each constructor and its field names.
pub fn xa_tr_variant_names(vars: Val, acc: Val) -> Val {
    if pairp(vars).is_none() {
        acc
    } else {
        let v = head(vars);
        xa_tr_variant_names(tail(vars), (if (symbolp(v) && (!v.is_none())) { cons(string_downcase(v.to_string()), acc) } else { (if (pairp(v) && symbolp(head(v)) && (!head(v).is_none())) { xa_tr_field_names(tail(v), cons(string_downcase(head(v).to_string()), acc)) } else { acc }) }))
    }
}

/// Lowercase names of the methods a trait declaration introduces as global call names, a default method's own
/// name included (its entry is headed by the `def` keyword, not by the method name).
pub fn xa_tr_method_names(ms: Val, acc: Val) -> Val {
    if pairp(ms).is_none() {
        acc
    } else {
        xa_tr_method_names(tail(ms), xa_tr_cons_method_name(head(ms), acc))
    }
}

/// Name one trait body entry binds as a global call name, or the accumulator unchanged for an entry that binds
/// none (the `:super` keyword and the supertrait clauses that follow it).
pub fn xa_tr_cons_method_name(m: Val, acc: Val) -> Val {
    if al_truthy(&(xa_tr_dmethod_p(m))) {
        cons(string_downcase((nth(1, m)).to_string()), acc)
    } else if (pairp(m) && symbolp(head(m)) && (!head(m).is_none())) {
        cons(string_downcase(head(m).to_string()), acc)
    } else {
        acc
    }
}

/// Lowercase names one top-level form binds: a definition, macro, FFI import or `defvar` name, a struct or ADT
/// with its fields, variants and variant fields, a type alias, or a trait with its methods. A form left wrapped
/// by module flattening is read through its `__xa_mod_top` wrapper. Every name a generated helper (`make-`, `-p`,
/// accessor, updater, constructor) can be derived from is included.
pub fn xa_tr_binder_names(f: Val) -> Val {
    if (pairp(f) && (symbolp(head(f)) && pairp(tail(f)))).is_none() {
        None
    } else {
        let hn = string_downcase(head(f).to_string());
        let disp = xa_tr_hdr_disp(nth(1, f));
        if (hn == "__xa_mod_top") {
            if pairp(tail(tail(f))) {
                xa_tr_binder_names(nth(2, f))
            } else {
                None
            }
        } else if al_truthy(&(xa_str_in(hn, "def", "def-", "defun", "defun-local"))) {
            let nm = xa_tr_def_name(f);
            if nm.is_none() {
                None
            } else {
                vec![nm]
            }
        } else if al_truthy(&(xa_str_in(hn, "defmacro", "extern-c", "defvar"))) {
            if (symbolp(nth(1, f)) && (!((nth(1, f)).is_none()))) {
                vec![string_downcase((nth(1, f)).to_string())]
            } else {
                None
            }
        } else if disp.is_none() {
            None
        } else if al_truthy(&(xa_str_in(hn, "struct", "defstruct"))) {
            xa_tr_field_names(tail(tail(f)), vec![string_downcase(disp)])
        } else if (hn == "data") {
            xa_tr_variant_names(tail(tail(f)), vec![string_downcase(disp)])
        } else if (hn == "type") {
            vec![string_downcase(disp)]
        } else if (hn == "trait") {
            xa_tr_method_names(tail(tail(f)), vec![string_downcase(disp)])
        } else {
            None
        }
    }
}

/// First name of a list that intrudes on the reserved `__xat_` namespace, or nil.
pub fn xa_tr_first_reserved(nms: Val) -> Val {
    if nms.is_none() {
        None
    } else if al_truthy(&(xa_tr_reserved_name_p(head(nms)))) {
        head(nms)
    } else {
        xa_tr_first_reserved(tail(nms))
    }
}

/// Fails closed before the trait passes lower anything when user source binds a `__xat_` name at the top level:
/// a definition, an ADT constructor or field, a struct, macro, FFI import or alias so named would otherwise
/// silently take the place of a generated impl helper or specialization. Only binders are rejected, so a program
/// may still call a generated name by the shared naming contract.
pub fn xa_tr_chk_reserved(forms: Val) -> Val {
    if forms.is_none() {
        true
    } else {
        let bad = xa_tr_first_reserved(xa_tr_binder_names(head(forms)));
        if bad.is_none() {
            xa_tr_chk_reserved(tail(forms))
        } else {
            panic!("{}", concat("Trait error: forbidden internal compiler name ", concat(bad, ": the __xat_ prefix is reserved for trait lowering")));
        }
    }
}

/// Detects forms the compiler itself prepared: the embedded stdlib region `(__xa_std_begin)` is only added by
/// `xa-prep-std-forms` after a full expansion, and user source can never spell an `__xa_` form. The sandbox and
/// JIT front ends re-scan their own expansion through `xa-scan-top-loop`, so this marks a second run in which
/// every `__xat_` definition is a helper the first run generated.
pub fn xa_tr_prepared_p(forms: Val) -> Val {
    if forms.is_none() {
        None
    } else if (pairp(head(forms)) && (head(head(forms)) == sym("__xa_std_begin"))) {
        true
    } else {
        xa_tr_prepared_p(tail(forms))
    }
}

/// Scans the top level for trait syntax, constrained generic headers, or a binder taking a reserved name.
pub fn xa_tr_needs_loop(forms: Val) -> Val {
    if forms.is_none() {
        None
    } else {
        let f = head(forms);
        if (pairp(f) && symbolp(head(f)) && pairp(tail(f))) {
            let hn = string_downcase(head(f).to_string());
            if ((hn == "trait") || (hn == "impl")) {
                true
            } else if (al_truthy(&(xa_str_in(hn, "def", "def-", "defun", "defun-local"))) &&
                al_truthy(&(xa_tr_cparam_hdr_p(nth(1, f))))) {
                true
            } else if (!xa_tr_first_reserved(xa_tr_binder_names(f)).is_none()) {
                true
            } else if al_truthy(&(xa_trdyn_needs_p(vec![f], 0))) {
                true
            } else {
                xa_tr_needs_loop(tail(forms))
            }
        } else {
            xa_tr_needs_loop(tail(forms))
        }
    }
}

/// Whole-program gate: both trait passes are skipped unless the program uses the feature at all. A binder taking
/// a reserved `__xat_` name counts, so Pass A reaches it and rejects it even in a trait-free program. Forms the
/// compiler already expanded (`xa-tr-prepared-p`) never need the passes again: re-running Pass A there would
/// reject the impl helpers and specializations the first run generated, so the passes are idempotent.
pub fn xa_tr_needs_p(forms: Val) -> Val {
    if al_truthy(&(xa_tr_prepared_p(forms))) {
        None
    } else {
        xa_tr_needs_loop(forms)
    }
}

/// Separate-compilation gate: a unit with no trait syntax of its own still needs both passes when a sibling's
/// XIF1 preamble carries trait or impl metadata, which is the only way its trait-method calls resolve.
pub fn xa_tr_ifm_needs_p(ifm: Val) -> Val {
    if ifm.is_none() {
        None
    } else {
        let f = head(ifm);
        if (pairp(f) &&
            symbolp(head(f)) &&
            al_truthy(&(xa_str_in(
                string_downcase(head(f).to_string()),
                "__xa_trait_meta",
                "__xa_impl_meta",
                "__xa_trait_meta2",
                "__xa_impl_meta2"
            )))) {
            true
        } else {
            xa_tr_ifm_needs_p(tail(ifm))
        }
    }
}

/// Module a surface `(impl ...)` block was written in: the prefix module flattening gave its method definitions,
/// or nil for an impl written at the top level. The lowered helpers of a module's impl keep that module's
/// privacy, so its methods may call the module's own private helpers exactly as its functions do.
pub fn xa_tr_impl_owner(f: Val) -> Val {
    xa_tr_impl_owner_loop(tail(f))
}

/// First module prefix a method definition inside an impl block carries, skipping the header forms that
/// precede it (a parameterized impl writes its type parameters and target before the first `def`).
pub fn xa_tr_impl_owner_loop(xs: Val) -> Val {
    if pairp(xs).is_none() {
        None
    } else if (pairp(head(xs)) &&
        symbolp(head(head(xs))) &&
        (!head(head(xs)).is_none()) &&
        al_truthy(&(xa_str_in(string_downcase(head(head(xs)).to_string()), "def", "defun", "def-", "defun-local"))) &&
        pairp(tail(head(xs))) &&
        symbolp(nth(1, head(xs))) &&
        (!((nth(1, head(xs))).is_none()))) {
        xa_tr_name_mod(string_downcase((nth(1, head(xs))).to_string()))
    } else {
        xa_tr_impl_owner_loop(tail(xs))
    }
}

/// Records the module that wrote one impl against each helper its methods lowered to, under the `io:` keys
/// `xa-tr-own-privs` reads back. The helpers carry the shared global naming contract, so their own names cannot
/// say which module's private helpers their bodies may call.
pub fn xa_tr_note_owners(ds: Val, owner: Val, ctx: Val) -> Val {
    if ds.is_none() {
        ctx
    } else {
        let nm = xa_tr_def_name(head(ds));
        xa_tr_note_owners(tail(ds), owner, if (nm.is_none() || al_truthy(&(xa_sb_has_p(concat("io:", nm), ctx)))) {
            ctx
        } else {
            xa_avl_put(concat("io:", nm), owner, ctx)
        })
    }
}

/// Records the trait's own module as the owner of every default method body an impl inherits. That body is the
/// trait declaration's code, copied verbatim from inside `(module m ...)`, so it keeps the privacy of the
/// module that wrote it and may call that module's `def-` helpers even when the impl itself is written outside
/// `m`. A written impl method records the module that wrote the impl instead, which `xa-tr-lower-loop` does
/// afterwards and which never overwrites an owner recorded here.
pub fn xa_tr_note_inherited(ds: Val, tmod: Val, ctx: Val) -> Val {
    if tmod.is_none() {
        ctx
    } else {
        xa_tr_note_owners(ds, tmod, ctx)
    }
}

/// Rewrites the program, dropping trait declarations and replacing each impl with its lowered methods.
pub fn xa_tr_lower_loop(forms: Val, ctx: Val, acc: Val) -> Val {
    if forms.is_none() {
        cons(reverse(acc), ctx)
    } else {
        let f = head(forms);
        if (pairp(f) && symbolp(head(f))) {
            let hn = string_downcase(head(f).to_string());
            if (hn == "trait") {
                xa_tr_lower_loop(tail(forms), ctx, acc)
            } else if (hn == "impl") {
                let _rt = xa_trmp_chk_rec_targets(f, ctx);
                let r = (if al_truthy(&(xa_trmp_impl_form_p(f, ctx))) { xa_trmp_lower_impl(f, ctx) } else { (if al_truthy(&(xa_tr_pimpl_form_p(f))) { xa_tr_lower_pimpl(f, ctx) } else { xa_tr_lower_impl(f, ctx) }) });
                let own = xa_tr_impl_owner(f);
                let ctx1 = (if own.is_none() { tail(r) } else { xa_tr_note_owners(head(r), own, tail(r)) });
                xa_tr_lower_loop(tail(forms), ctx1, xa_append_fast(reverse(head(r)), acc))
            } else {
                xa_tr_lower_loop(tail(forms), ctx, cons(f, acc))
            }
        } else {
            xa_tr_lower_loop(tail(forms), ctx, cons(f, acc))
        }
    }
}

/// Tests whether a type implements a trait through a registered impl of its exact shape, or through the
/// parameterized impl of its constructor: the structural coherence question a supertrait obligation asks.
pub fn xa_tr_has_any_impl_p(tlow: Val, ty: Val, ctx: Val) -> Val {
    let ident = xa_tr_ty_ident(ty);
    let head_2 = xa_tr_ty_head(ty);
    al_or(
        (if al_truthy(&(ident)) { xa_sb_has_p(concat("i:", xa_tr_k2(tlow, ident)), ctx) } else { None }),
        || if pairp(ty) {
            if al_truthy(&(head_2)) {
                xa_sb_has_p(concat("p:", xa_tr_k2(tlow, head_2)), ctx)
            } else {
                None
            }
        } else {
            None
        }
    )
}

/// Fails closed when one impl's target type implements the trait but not every supertrait the trait requires.
pub fn xa_tr_chk_super_list(ss: Val, rec: Val, ctx: Val) -> Val {
    if ss.is_none() {
        true
    } else if al_truthy(&(xa_tr_super_ok_p(head(ss), rec, ctx))) {
        xa_tr_chk_super_list(tail(ss), rec, ctx)
    } else {
        panic!("{}", concat("Impl error: type ", concat(nth(3, rec), concat(" must implement supertrait ", concat(xa_tr_trait_disp(head(ss), ctx), concat(" required by ", nth(1, rec)))))));
    }
}

/// Tests one supertrait obligation of one impl. A concrete impl asks only whether its target implements the
/// supertrait; a parameterized impl is held to the same obligation structurally, over its whole constructor.
pub fn xa_tr_super_ok_p(slow: Val, rec: Val, ctx: Val) -> Val {
    let ty = nth(2, rec);
    let cps = xa_nth_safe(4, rec);
    if cps.is_none() {
        xa_tr_has_any_impl_p(slow, ty, ctx)
    } else {
        xa_tr_psuper_ok_p(slow, ty, cps, ctx)
    }
}

/// Tests the supertrait obligation of a parameterized impl `(impl ((a Bounds) ...) (Trait (C a ...)) ...)`.
/// A concrete impl of the exact target satisfies it; otherwise the supertrait needs a parameterized impl of
/// the same constructor whose own element constraints this impl's bounds already entail. That is what rejects
/// `(impl (a) (Ord (list a)) ...)` beside `(impl ((a Eq)) (Eq (list a)) ...)`: the unconstrained `a` cannot
/// promise the `Eq a` the supertrait's impl demands, so no `Eq (list a)` exists for every `a`.
pub fn xa_tr_psuper_ok_p(slow: Val, ty: Val, cps: Val, ctx: Val) -> Val {
    let ident = xa_tr_ty_ident(ty);
    let head_2 = (if (pairp(ty) && al_truthy(&(xa_proper_list_p(ty)))) { xa_tr_ty_head(ty) } else { None });
    let hit = (if head_2.is_none() { None } else { xa_avl_get(concat("p:", xa_tr_k2(slow, head_2)), ctx) });
    if (al_truthy(&(ident)) && al_truthy(&(xa_sb_has_p(concat("i:", xa_tr_k2(slow, ident)), ctx)))) {
        true
    } else if hit.is_none() {
        None
    } else {
        xa_tr_entail_args(nth(0, tail(hit)), tail(ty), cps, ctx)
    }
}

/// Tests that every element constraint the supertrait's parameterized impl places on its type argument in one
/// position is already carried by the bound this impl declares on the parameter in that position.
pub fn xa_tr_entail_args(stps: Val, targs: Val, cps: Val, ctx: Val) -> Val {
    if stps.is_none() {
        true
    } else if pairp(targs).is_none() {
        None
    } else if al_truthy(&(xa_tr_entail_one(tail(head(stps)), head(targs), cps, ctx))) {
        xa_tr_entail_args(tail(stps), tail(targs), cps, ctx)
    } else {
        None
    }
}

/// Tests that the bounds this impl declares on one of its type parameters cover every trait `need` lists, the
/// supertrait closure of those bounds included.
pub fn xa_tr_entail_one(need: Val, a: Val, cps: Val, ctx: Val) -> Val {
    let nm = (if (symbolp(a) && (!a.is_none())) { string_downcase(a.to_string()) } else { None });
    let hit = (if nm.is_none() { None } else { xa_tr_cp_assoc(nm, cps) });
    let have = (if hit.is_none() { None } else { xa_tr_low_list(xa_tr_close_bounds(tail(hit), ctx), None) });
    xa_tr_traits_cover_p(xa_tr_low_list(need, None), have)
}

/// The `(name . bounds)` entry one type parameter has in a constraint list, or nil when it is not there.
pub fn xa_tr_cp_assoc(nm: Val, cps: Val) -> Val {
    if cps.is_none() {
        None
    } else if (nm == head(head(cps))) {
        head(cps)
    } else {
        xa_tr_cp_assoc(nm, tail(cps))
    }
}

/// Tests that every lowercase trait name of `need` occurs in `have`.
pub fn xa_tr_traits_cover_p(need: Val, have: Val) -> Val {
    if need.is_none() {
        true
    } else if al_truthy(&(xa_tr_eff_member_p(head(need), have))) {
        xa_tr_traits_cover_p(tail(need), have)
    } else {
        None
    }
}

/// Checks the supertrait obligation of every impl the unit lowered, concrete and parameterized alike. It runs
/// once the whole top level is lowered, so an `(impl (Eq T) ...)` may be written after the `(impl (Ord T) ...)`
/// whose supertrait it satisfies, and a parameterized target is satisfied by a parameterized supertrait impl of
/// the same constructor.
pub fn xa_tr_chk_supers(notes: Val, ctx: Val) -> Val {
    if notes.is_none() {
        true
    } else {
        let _c = xa_tr_chk_super_list(xa_tr_all_supers(nth(0, head(notes)), ctx), head(notes), ctx);
        xa_tr_chk_supers(tail(notes), ctx)
    }
}

/// Pass A entry point: `(forms . ctx)` with traits validated, impls lowered and declarations removed. The unit's ADT
/// variants ride in the context for the carried-contract capture check (`xa-tr-ref-tn`).
pub fn xa_tr_pass_a(forms: Val, seedctx: Val) -> Val {
    let _rsv = xa_tr_chk_reserved(forms);
    let ctx00 = xa_tr_alias_env(forms, seedctx);
    let ctx0 = xa_avl_put(" ?rtn", xa_ref_collect_vars(forms, None), ctx00);
    let r = xa_trdyn_pass_a(
        forms,
        xa_tr_lower_loop(forms, xa_tr_collect_traits(forms, xa_tr_collect_types(forms, ctx0)), None)
    );
    let _sup = xa_tr_chk_supers(xa_tr_impl_notes(tail(r)), tail(r));
    let _msup = xa_trmp_chk_supers(xa_trmp_notes(tail(r)), tail(r));
    xa_trxu_pass_a_post(forms, r)
}

/// Renders one trait method as its metadata tuple `(<method> ((<param> <type>) ...) <ret> (<effect> ...))`, with a
/// fifth `((requires ...) (ensures ...) ...)` slot when the method declares contracts, so an impl in a sibling
/// unit carries the trait's contracts exactly as an impl in the declaring unit does.
pub fn xa_tr_meta_methods(recs: Val, acc: Val) -> Val {
    if recs.is_none() {
        reverse(acc)
    } else {
        let r = head(recs);
        let ctrs = xa_nth_safe(6, r);
        let base = vec![nth(1, r), xa_tr_meta_params(nth(2, r), None), nth(3, r), nth(4, r)];
        xa_tr_meta_methods(tail(recs), cons((if ctrs.is_none() { base } else { xa_append_fast(base, vec![ctrs]) }), acc))
    }
}

/// Renders a trait method's parameters as `(<name> <type>)` lists, the one shape the XIF1 line protocol, the
/// linker's validator and `xa-tr-seed-params` all agree on (the trait table's own `(name . type)` pairs never
/// cross a unit boundary).
pub fn xa_tr_meta_params(ps: Val, acc: Val) -> Val {
    if pairp(ps).is_none() {
        reverse(acc)
    } else {
        xa_tr_meta_params(tail(ps), cons(vec![head(head(ps)), tail(head(ps))], acc))
    }
}

/// Rebuilds the `(name . type)` parameter pairs of a seeded trait method from its metadata tuple.
pub fn xa_tr_seed_params(ps: Val, acc: Val) -> Val {
    if pairp(ps).is_none() {
        reverse(acc)
    } else {
        xa_tr_seed_params(tail(ps), cons(cons(nth(0, head(ps)), nth(1, head(ps))), acc))
    }
}

/// Metadata record of one trait the unit declares itself, read back from the validated trait table. A trait
/// with supertraits carries them in a sixth slot, so a sibling unit's `(impl (Ord T) ...)` is held to the same
/// supertrait obligation as one written beside the declaration; a trait with none keeps the five-slot record.
pub fn xa_tr_trait_meta(tlow: Val, ctx: Val) -> Val {
    let hit = xa_avl_get(concat("t:", tlow), ctx);
    if hit.is_none() {
        None
    } else {
        let v = tail(hit);
        let sup = xa_nth_safe(3, v);
        let base = vec![sym("__xa_trait_meta"), tlow, nth(0, v), nth(1, v), xa_tr_meta_methods(nth(2, v), None)];
        if sup.is_none() {
            base
        } else {
            xa_append_fast(base, vec![sup])
        }
    }
}

/// Metadata record of one impl the unit provides, naming each method it defines under the shared mangling contract,
/// read from the impl block itself rather than the trait table. A parameterized impl passes its type-parameter list as `bp`: its record names the target CONSTRUCTOR, lists the `__xat_bimpl_` templates and carries a fifth constraint slot, so the linker rejects two units implementing one trait for one whole constructor.
pub fn xa_tr_impl_meta(f: Val, tlow: Val, tylow: Val, bp: Val) -> Val {
    let ms = if tylow.is_none() {
        None
    } else {
        xa_tr_impl_meta_methods((if al_truthy(&(bp)) { tail(tail(tail(f))) } else { tail(tail(f)) }), tlow, tylow, bp, None)
    };
    if ms.is_none() {
        None
    } else if al_truthy(&(bp)) {
        vec![sym("__xa_impl_meta"), tlow, tylow, ms, xa_tr_bimpl_cons(bp, None)]
    } else {
        vec![sym("__xa_impl_meta"), tlow, tylow, ms]
    }
}

/// Collects the `(<method> <mangled>)` pairs of the methods one impl block defines.
pub fn xa_tr_impl_meta_methods(ds: Val, tlow: Val, tylow: Val, bp: Val, acc: Val) -> Val {
    if pairp(ds).is_none() {
        reverse(acc)
    } else {
        let d = head(ds);
        let nm = if (pairp(d) &&
                symbolp(head(d)) &&
                pairp(tail(d)) &&
                symbolp(nth(1, d)) &&
                al_truthy(&(xa_str_in(string_downcase(head(d).to_string()), "def", "defun", "def-", "defun-local")))) {
            xa_tr_base_name(string_downcase((nth(1, d)).to_string()))
        } else {
            None
        };
        xa_tr_impl_meta_methods(tail(ds), tlow, tylow, bp, if nm.is_none() {
            acc
        } else {
            cons(
                vec![
                    nm,
                    if al_truthy(&(bp)) {
                        xa_tr_bimpl_name(tlow, xa_tr_zenc(tylow), nm)
                    } else {
                        xa_tr_impl_name(tlow, tylow, nm)
                    }
                ],
                acc
            )
        })
    }
}

/// Walks the unit's own top level, emitting one metadata record per `trait` and per `impl` it declares. A trait
/// or impl seeded from a sibling's interface is deliberately not re-emitted: exactly one unit owns each, which
/// is what lets the linker reject a duplicate across units.
pub fn xa_tr_metas_loop(forms: Val, ctx: Val, acc: Val) -> Val {
    if forms.is_none() {
        reverse(acc)
    } else {
        let f = head(forms);
        if (pairp(f) && symbolp(head(f)) && pairp(tail(f))) {
            let hn = string_downcase(head(f).to_string());
            let hdr = nth(1, f);
            let hok = (pairp(hdr) && symbolp(head(hdr)));
            if ((hn == "trait") && al_truthy(&(hok))) {
                xa_tr_metas_loop(tail(forms), ctx, xa_tr_cons_meta(xa_trmp_trait_meta_any(string_downcase(head(hdr).to_string()), ctx), acc))
            } else if (hn == "impl") {
                xa_tr_metas_loop(tail(forms), ctx, xa_tr_cons_meta(xa_trmp_impl_meta_any(f, hdr, ctx), acc))
            } else {
                xa_tr_metas_loop(tail(forms), ctx, acc)
            }
        } else {
            xa_tr_metas_loop(tail(forms), ctx, acc)
        }
    }
}

/// Accumulates one metadata record, dropping the nil a malformed declaration yields (the unit's own compile
/// reports it; interface derivation never turns a diagnostic into a crash).
pub fn xa_tr_cons_meta(m: Val, acc: Val) -> Val {
    if m.is_none() {
        acc
    } else {
        cons(m, acc)
    }
}

/// Exposes a unit's own trait and impl metadata for cross-unit seeding, nil for the common unit that declares
/// neither. `xa-xao-iface` emits each record as an XIF1 `M` line.
pub fn xa_tr_metas(forms: Val) -> Val {
    if xa_tr_decl_p(forms).is_none() {
        None
    } else {
        xa_tr_metas_loop(forms, xa_tr_collect_traits(forms, xa_avl_put(" ?iface", true, xa_tr_alias_env(forms, None))), None)
    }
}

/// Cheap gate: does the unit declare any `trait` or `impl` of its own?
pub fn xa_tr_decl_p(forms: Val) -> Val {
    if forms.is_none() {
        None
    } else if (pairp(head(forms)) &&
        symbolp(head(head(forms))) &&
        pairp(tail(head(forms))) &&
        al_truthy(&(xa_str_in(string_downcase(head(head(forms)).to_string()), "trait", "impl")))) {
        true
    } else {
        xa_tr_decl_p(tail(forms))
    }
}

/// Rebuilds the trait table of a sibling unit from its `__xa_trait_meta` records, the supertraits of its
/// optional sixth slot included, so a supertrait obligation a sibling unit declared is enforced on an impl
/// written here exactly as on one written beside the declaration.
pub fn xa_tr_seed_trait(f: Val, ctx: Val) -> Val {
    let tlow = nth(1, f);
    let recs = xa_tr_seed_methods(nth(4, f), nth(3, f), None);
    let sup = xa_tr_seed_supers(xa_nth_safe(5, f), None);
    let ctx1 = xa_avl_put(concat("t:", tlow), vec![nth(2, f), nth(3, f), recs, sup], ctx);
    xa_tr_add_methods(recs, tlow, ctx1)
}

/// Lowercases the supertrait names of a seeded trait record; the trait table holds every trait name lowercased.
pub fn xa_tr_seed_supers(ss: Val, acc: Val) -> Val {
    if pairp(ss).is_none() {
        reverse(acc)
    } else if stringp(head(ss)) {
        xa_tr_seed_supers(tail(ss), cons(string_downcase(head(ss)), acc))
    } else {
        xa_tr_seed_supers(tail(ss), acc)
    }
}

/// Rebuilds the method records of a seeded trait, recomputing each dispatch index and keeping the contracts its
/// optional fifth slot carries.
pub fn xa_tr_seed_methods(ms: Val, tp: Val, acc: Val) -> Val {
    if ms.is_none() {
        reverse(acc)
    } else {
        let m = head(ms);
        let ps = xa_tr_seed_params(nth(1, m), None);
        xa_tr_seed_methods(tail(ms), tp, cons(
            vec![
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
    }
}

/// Registers one seeded `__xa_impl_meta` record so its methods dispatch like a local impl. Seeded impls always name a
/// plain type, so the mangled component is that name's own z-encoding; a 5-slot blanket-impl coherence record names a constructor, not a type, and seeds nothing (the linker alone enforces it).
pub fn xa_tr_seed_impl(f: Val, ctx: Val) -> Val {
    let trhit = xa_avl_get(concat("t:", nth(1, f)), ctx);
    if (trhit.is_none() || (xa_list_len(f) == 5)) {
        ctx
    } else {
        xa_trmp_seed_note_old(
            f,
            tail(trhit),
            xa_tr_reg_impl_methods(nth(2, tail(trhit)), nth(1, f), nth(2, f), xa_tr_zenc(nth(2, f)), xa_avl_put(concat("i:", xa_tr_k2(nth(1, f), nth(2, f))), nth(2, f), ctx))
        )
    }
}

/// Tests whether a metadata slot holds a non-empty string, the shape every name slot of a trait or impl record
/// must take before it may seed this unit's trait table.
pub fn xa_tr_meta_str_p(x: Val) -> Val {
    (stringp(x) && (x.len() > 0))
}

/// Validates the `(("<param>" <type>) ...)` parameter list of one seeded trait method.
pub fn xa_tr_valid_params_p(ps: Val) -> Val {
    if ps.is_none() {
        true
    } else if pairp(ps).is_none() {
        None
    } else if (pairp(head(ps)) &&
        al_truthy(&(xa_proper_list_p(head(ps)))) &&
        (xa_list_len(head(ps)) == 2) &&
        al_truthy(&(xa_tr_meta_str_p(head(head(ps)))))) {
        xa_tr_valid_params_p(tail(ps))
    } else {
        None
    }
}

/// Validates the effect clause of one seeded trait method: a list of lowercase effect names.
pub fn xa_tr_valid_effs_p(es: Val) -> Val {
    if es.is_none() {
        true
    } else if pairp(es).is_none() {
        None
    } else if al_truthy(&(xa_tr_meta_str_p(head(es)))) {
        xa_tr_valid_effs_p(tail(es))
    } else {
        None
    }
}

/// Validates the optional contract slot of a seeded trait method: a non-empty proper list of `requires` / `ensures`
/// / `decreases` clauses, each a proper list with at least one predicate.
pub fn xa_tr_valid_ctrs_p(cs: Val) -> Val {
    if cs.is_none() {
        true
    } else if pairp(cs).is_none() {
        None
    } else if (pairp(head(cs)) &&
        al_truthy(&(xa_proper_list_p(head(cs)))) &&
        symbolp(head(head(cs))) &&
        pairp(tail(head(cs))) &&
        al_truthy(&(xa_str_in(string_downcase(head(head(cs)).to_string()), "requires", "ensures", "decreases")))) {
        xa_tr_valid_ctrs_p(tail(cs))
    } else {
        None
    }
}

/// Validates the optional supertrait slot of a seeded `__xa_trait_meta` record: a proper list of non-empty
/// trait names. It mirrors `xal-xif-trait-supers-p` in `tools/xa_xao_linker.aln` exactly, so both ends of the
/// XIF1 interface accept the same records.
pub fn xa_tr_valid_supers_p(ss: Val) -> Val {
    if ss.is_none() {
        true
    } else if pairp(ss).is_none() {
        None
    } else if al_truthy(&(xa_tr_meta_str_p(head(ss)))) {
        xa_tr_valid_supers_p(tail(ss))
    } else {
        None
    }
}

/// Validates the method list of a seeded `__xa_trait_meta` record (four slots, or five with contracts).
pub fn xa_tr_valid_methods_p(ms: Val) -> Val {
    if ms.is_none() {
        true
    } else if pairp(ms).is_none() {
        None
    } else if (pairp(head(ms)) &&
        al_truthy(&(xa_proper_list_p(head(ms)))) &&
        ((xa_list_len(head(ms)) == 4) ||
            ((xa_list_len(head(ms)) == 5) &&
                pairp(nth(4, head(ms))) &&
                al_truthy(&(xa_tr_valid_ctrs_p(nth(4, head(ms))))))) &&
        al_truthy(&(xa_tr_meta_str_p(nth(0, head(ms))))) &&
        al_truthy(&(xa_tr_valid_params_p(nth(1, head(ms))))) &&
        (!((nth(2, head(ms))).is_none())) &&
        al_truthy(&(xa_tr_valid_effs_p(nth(3, head(ms)))))) {
        xa_tr_valid_methods_p(tail(ms))
    } else {
        None
    }
}

/// Validates the `(("<method>" "<mangled>") ...)` list of a seeded `__xa_impl_meta` record.
pub fn xa_tr_valid_impl_methods_p(ms: Val) -> Val {
    if ms.is_none() {
        true
    } else if pairp(ms).is_none() {
        None
    } else if (pairp(head(ms)) &&
        al_truthy(&(xa_proper_list_p(head(ms)))) &&
        (xa_list_len(head(ms)) == 2) &&
        al_truthy(&(xa_tr_meta_str_p(nth(0, head(ms))))) &&
        al_truthy(&(xa_tr_meta_str_p(nth(1, head(ms)))))) {
        xa_tr_valid_impl_methods_p(tail(ms))
    } else {
        None
    }
}

/// Tests whether a sibling unit's interface record is a well-formed trait or impl record; `xa-xao-chk-ifitems`
/// fails closed on anything else, so `xa-tr-seed-ctx` only ever walks shapes it can trust. The checks mirror
/// `xal-xif-valid-meta-p` in `tools/xa_xao_linker.aln` exactly, so both ends accept the same records.
pub fn xa_tr_valid_meta_p(m: Val) -> Val {
    let h = string_downcase(head(m).to_string());
    if al_truthy(&(xa_str_in(h, "__xa_trait_meta2", "__xa_impl_meta2", "__xa_xif_feat"))) {
        xa_trmp_valid_meta_p(m)
    } else if (h == "__xa_trait_meta") {
        if al_truthy(&(xa_proper_list_p(m))) {
            if (xa_list_len(m) >= 5) {
                if (xa_list_len(m) <= 6) {
                    if al_truthy(&(xa_tr_meta_str_p(nth(1, m)))) {
                        if al_truthy(&(xa_tr_meta_str_p(nth(2, m)))) {
                            if al_truthy(&(xa_tr_meta_str_p(nth(3, m)))) {
                                if pairp(nth(4, m)) {
                                    if al_truthy(&(xa_proper_list_p(nth(4, m)))) {
                                        if al_truthy(&(xa_tr_valid_methods_p(nth(4, m)))) {
                                            if (xa_list_len(m) == 5) {
                                                true
                                            } else {
                                                (if al_truthy(&(xa_proper_list_p(nth(5, m)))) { xa_tr_valid_supers_p(nth(5, m)) } else { None })
                                            }
                                        } else {
                                            None
                                        }
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    } else if (h == "__xa_impl_meta") {
        if al_truthy(&(xa_proper_list_p(m))) {
            if (xa_list_len(m) >= 4) {
                if (xa_list_len(m) <= 5) {
                    if al_truthy(&(xa_tr_meta_str_p(nth(1, m)))) {
                        if al_truthy(&(xa_tr_meta_str_p(nth(2, m)))) {
                            if pairp(nth(3, m)) {
                                if al_truthy(&(xa_proper_list_p(nth(3, m)))) {
                                    if al_truthy(&(xa_tr_valid_impl_methods_p(nth(3, m)))) {
                                        (if (xa_list_len(m) == 4) { true } else { xa_tr_valid_impl_cons_p(nth(4, m)) })
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Seeds the trait table from a sibling unit's interface metadata before Pass A validates this unit, stashing the
/// interface forms themselves so `xa-tr-alias-env` can read the type aliases they export.
pub fn xa_tr_seed_ctx(forms: Val, ctx: Val) -> Val {
    xa_tr_seed_loop(xa_trmp_impls_last(forms, None, None), xa_avl_put(" ?ifm", forms, ctx))
}

/// Records the variant constructors of a sibling ADT (`(("<variant>" tag (field ...) ...) ...)` of its
/// `__xa_data_meta`) so a constructor call there infers the data type, as for a local `data` declaration.
pub fn xa_tr_seed_variants(vs: Val, tlow: Val, ctx: Val) -> Val {
    if pairp(vs).is_none() {
        ctx
    } else if (pairp(head(vs)) && stringp(head(head(vs)))) {
        xa_tr_seed_variants(tail(vs), tlow, xa_avl_put(concat("var:", string_downcase(head(head(vs)))), tlow, ctx))
    } else {
        xa_tr_seed_variants(tail(vs), tlow, ctx)
    }
}

/// Seeds the trait table with every trait and impl the sibling interface exports, and with the struct and ADT types
/// its `__xa_struct_meta` / `__xa_data_meta` records declare, so this unit may implement a trait for a sibling's type.
pub fn xa_tr_seed_loop(forms: Val, ctx: Val) -> Val {
    if forms.is_none() {
        ctx
    } else {
        let f = head(forms);
        if (pairp(f) && symbolp(head(f)) && pairp(tail(f))) {
            let hn = string_downcase(head(f).to_string());
            if (hn == "__xa_trait_meta") {
                xa_tr_seed_loop(tail(forms), xa_tr_seed_trait(f, ctx))
            } else if (hn == "__xa_impl_meta") {
                xa_tr_seed_loop(tail(forms), xa_tr_seed_impl(f, ctx))
            } else if (hn == "__xa_trait_meta2") {
                xa_tr_seed_loop(tail(forms), xa_trmp_seed_trait2(f, ctx))
            } else if (hn == "__xa_impl_meta2") {
                xa_tr_seed_loop(tail(forms), xa_trmp_seed_impl2(f, ctx))
            } else if al_truthy(&(xa_trxu_tdef_head_p(hn))) {
                xa_tr_seed_loop(tail(forms), xa_trxu_seed_tdef(f, ctx))
            } else if ((hn == "__xa_struct_meta") && stringp(nth(1, f))) {
                let low = string_downcase(nth(1, f));
                xa_tr_seed_loop(tail(forms), xa_avl_put(concat("mk:make-", low), low, xa_avl_put(concat("ty:", low), low, ctx)))
            } else if ((hn == "__xa_data_meta") && stringp(nth(1, f))) {
                let low = string_downcase(nth(1, f));
                xa_tr_seed_loop(tail(forms), xa_trxu_seed_vfields(
                    f,
                    low,
                    xa_tr_seed_variants((if pairp(tail(tail(tail(f)))) { nth(3, f) } else { None }), low, xa_avl_put(concat("ty:", low), low, xa_tr_collect_dmeta(f, ctx)))
                ))
            } else {
                xa_tr_seed_loop(tail(forms), ctx)
            }
        } else {
            xa_tr_seed_loop(tail(forms), ctx)
        }
    }
}

/// Unwraps a definition module flattening left inside a `__xa_mod_top` wrapper.
pub fn xa_tgx_unwrap(f: Val) -> Val {
    if (pairp(f) && (head(f) == sym("__xa_mod_top")) && pairp(tail(f)) && pairp(tail(tail(f)))) {
        nth(2, f)
    } else {
        f
    }
}

/// Lowercase name of a well-formed `def`/`def-`/`defun`/`defun-local` form, or nil for any other form.
pub fn xa_tgx_def_name(f: Val) -> Val {
    if (pairp(f) &&
        symbolp(head(f)) &&
        pairp(tail(f)) &&
        pairp(tail(tail(f))) &&
        al_truthy(&(xa_str_in(string_downcase(head(f).to_string()), "def", "def-", "defun", "defun-local")))) {
        xa_tr_def_name(f)
    } else {
        None
    }
}

/// Maps every definition name of an expanded unit to its form (a later definition wins, as it does when compiled);
/// generated `__xat_` names (impl helpers, blanket templates) never cross a unit boundary this way.
pub fn xa_tgx_def_table(forms: Val, acc: Val) -> Val {
    if pairp(forms).is_none() {
        acc
    } else {
        let f = xa_tgx_unwrap(head(forms));
        let nm = xa_tgx_def_name(f);
        xa_tgx_def_table(tail(forms), if (nm.is_none() || al_truthy(&(xa_tr_reserved_name_p(nm)))) {
            acc
        } else {
            xa_avl_put(nm, f, acc)
        })
    }
}

/// Tests whether a definition is public: a `def`/`defun` head the module privacy map does not mark private.
pub fn xa_tgx_pub_p(f: Val, nm: Val, privmap: Val) -> Val {
    if al_truthy(&(xa_str_in(string_downcase(head(f).to_string()), "def", "defun"))) {
        (privmap.is_none() || (xa_mod_priv_hit(nm, privmap)).is_none())
    } else {
        None
    }
}

/// Tests whether a definition is a trait-constrained generic template.
pub fn xa_tgx_tmpl_p(f: Val) -> Val {
    xa_tr_cparam_hdr_p(nth(1, f))
}

/// Pushes every element of a (possibly dotted) list onto a walk stack, a non-nil dotted tail included.
pub fn xa_tgx_push_elems(xs: Val, stk: Val) -> Val {
    if pairp(xs) {
        xa_tgx_push_elems(tail(xs), cons(head(xs), stk))
    } else if xs.is_none() {
        stk
    } else {
        cons(xs, stk)
    }
}

/// Explicit-stack walk collecting the lowercase names of every symbol a form mentions outside quoted data.
pub fn xa_tgx_syms(stk: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if (symbolp(x) && (!x.is_none())) {
            xa_tgx_syms(rem, xa_avl_put(string_downcase(x.to_string()), true, acc))
        } else if pairp(x).is_none() {
            xa_tgx_syms(rem, acc)
        } else if (symbolp(head(x)) && (!head(x).is_none()) && (string_downcase(head(x).to_string()) == "quote")) {
            xa_tgx_syms(rem, acc)
        } else {
            xa_tgx_syms(xa_tgx_push_elems(x, rem), acc)
        }
    }
}

/// Sorted lowercase names one definition's parameters, signature and body mention.
pub fn xa_tgx_def_syms(f: Val) -> Val {
    xa_avl_keys_stk(vec![xa_tgx_syms(vec![tail(tail(f))], None)], None)
}

/// Sorts the names one template body mentions into templates still to visit and ordinary unit functions.
pub fn xa_tgx_classify(ks: Val, self_: Val, dtab: Val, work: Val, fs: Val) -> Val {
    if ks.is_none() {
        cons(work, fs)
    } else {
        let k = head(ks);
        let hit = (if (k == self_) { None } else { xa_avl_get(k, dtab) });
        if hit.is_none() {
            xa_tgx_classify(tail(ks), self_, dtab, work, fs)
        } else if al_truthy(&(xa_tgx_tmpl_p(tail(hit)))) {
            xa_tgx_classify(tail(ks), self_, dtab, cons(k, work), fs)
        } else {
            xa_tgx_classify(tail(ks), self_, dtab, work, xa_avl_put(k, true, fs))
        }
    }
}

/// Template closure of a worklist: `(templates . functions)`, the templates reachable through template bodies and
/// the ordinary unit functions those bodies name, both as AVL name sets.
pub fn xa_tgx_closure(work: Val, dtab: Val, ts: Val, fs: Val) -> Val {
    if work.is_none() {
        cons(ts, fs)
    } else {
        let nm = head(work);
        if al_truthy(&(xa_sb_has_p(nm, ts))) {
            xa_tgx_closure(tail(work), dtab, ts, fs)
        } else {
            let r = xa_tgx_classify(xa_tgx_def_syms(tail(xa_avl_get(nm, dtab))), nm, dtab, tail(work), fs);
            xa_tgx_closure(head(r), dtab, xa_avl_put(nm, true, ts), tail(r))
        }
    }
}

/// Tests whether an ordinary function a template calls can be linked from a sibling unit: a private one only when
/// module-qualified, and never a variadic or effect-polymorphic definition whose calling convention an untyped
/// extern call cannot reproduce (its `&rest` packing and effect instantiation live in the defining unit).
pub fn xa_tgx_linkable_p(nm: Val, f: Val, privmap: Val) -> Val {
    let hdr = nth(1, f);
    let ps = nth(2, f);
    if al_truthy(&(xa_proper_list_p(ps))) {
        if (xa_rest_marker_idx(ps, 0) < 0) {
            if (pairp(hdr).is_none() || xa_xif_hdr_has_effvar_p(tail(hdr)).is_none()) {
                al_or(xa_tgx_pub_p(f, nm, privmap), || (string_find(nm, "/", 0) > 0))
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Tests every function of a closure with `xa-tgx-linkable-p`.
pub fn xa_tgx_all_linkable_p(ks: Val, dtab: Val, privmap: Val) -> Val {
    if ks.is_none() {
        true
    } else if al_truthy(&(xa_tgx_linkable_p(head(ks), tail(xa_avl_get(head(ks), dtab)), privmap))) {
        xa_tgx_all_linkable_p(tail(ks), dtab, privmap)
    } else {
        None
    }
}

/// Adds every name of a list to an AVL set.
pub fn xa_tgx_union(ks: Val, set_2: Val) -> Val {
    if ks.is_none() {
        set_2
    } else {
        xa_tgx_union(tail(ks), xa_avl_put(head(ks), true, set_2))
    }
}

/// Names of the public constrained generics of a unit, the roots of everything it publishes.
pub fn xa_tgx_pub_roots(ks: Val, dtab: Val, privmap: Val, acc: Val) -> Val {
    if ks.is_none() {
        reverse(acc)
    } else {
        let f = tail(xa_avl_get(head(ks), dtab));
        xa_tgx_pub_roots(tail(ks), dtab, privmap, if (al_truthy(&(xa_tgx_tmpl_p(f))) && al_truthy(&(xa_tgx_pub_p(f, head(ks), privmap)))) {
            cons(head(ks), acc)
        } else {
            acc
        })
    }
}

/// Unions the closures of the roots whose closure is entirely linkable: `(templates functions refused)`, where
/// `refused` pairs every other root with the first function of its closure a sibling unit cannot link.
pub fn xa_tgx_plan_roots(roots: Val, dtab: Val, privmap: Val, ts: Val, fs: Val, bad: Val) -> Val {
    if roots.is_none() {
        vec![ts, fs, reverse(bad)]
    } else {
        let c = xa_tgx_closure(vec![head(roots)], dtab, None, None);
        let fks = xa_avl_keys_stk(vec![tail(c)], None);
        let nk = xa_tgx_first_unlinkable(fks, dtab, privmap);
        xa_tgx_plan_roots(tail(roots), dtab, privmap, (if nk.is_none() { xa_tgx_union(xa_avl_keys_stk(vec![head(c)], None), ts) } else { ts }), (if nk.is_none() { xa_tgx_union(fks, fs) } else { fs }), (if nk.is_none() { bad } else { cons(cons(head(roots), nk), bad) }))
    }
}

/// First function of a closure that fails `xa-tgx-linkable-p`, or nil when all of them link.
pub fn xa_tgx_first_unlinkable(ks: Val, dtab: Val, privmap: Val) -> Val {
    if ks.is_none() {
        None
    } else if al_truthy(&(xa_tgx_linkable_p(head(ks), tail(xa_avl_get(head(ks), dtab)), privmap))) {
        xa_tgx_first_unlinkable(tail(ks), dtab, privmap)
    } else {
        head(ks)
    }
}

/// `(__xa_tgen_none "<name>" "<reason>")` records for the public constrained generics a unit cannot publish, so a
/// sibling that calls one gets this diagnostic at compile time instead of an unresolved symbol at link time.
pub fn xa_tgx_none_records(bad: Val, acc: Val) -> Val {
    if bad.is_none() {
        reverse(acc)
    } else {
        xa_tgx_none_records(tail(bad), cons(
            vec![
                sym("__xa_tgen_none"),
                head(head(bad)),
                concat("it calls ", concat(tail(head(bad)), ", which no sibling unit can link (a private top-level helper, or a variadic or effect-polymorphic one)"))
            ],
            acc
        ))
    }
}

/// Link-list entry `("<fn>" <arity> <umask> <cmask> <pub> <stub>)` of one ordinary function a published template
/// calls: the arity, unique-parameter mask and declared capability mask its compiled export carries, and its
/// body-less signature stub (parameters, return type and capability spec), from which a caller's Pass B infers the
/// types the call returns and its compile records the unique, typed and effectful signature, exactly as a sibling's
/// `S` line would (`xa-tgx-ext-items`).
pub fn xa_tgx_link_entry(nm: Val, f: Val, privmap: Val) -> Val {
    let ps = nth(2, f);
    let sig = xa_split_defun_sig(tail(tail(tail(f))));
    let caps = if al_truthy(&(nth(2, sig))) {
        head(head(xa_parse_fn_cap_spec_in(nth(3, sig), None)))
    } else {
        None
    };
    let sp = xa_xif_strip_params(ps, None);
    let ctail = (if al_truthy(&(nth(2, sig))) { vec![nth(3, sig), None] } else { vec![None] });
    let stub = cons(
        sym("defun"),
        cons(
            nth(1, f),
            cons(
                sp,
                (if al_truthy(&(nth(0, sig))) { cons(sym("->"), cons(nth(1, sig), ctail)) } else { ctail })
            )
        )
    );
    vec![
        nm,
        xa_xif_param_count(ps, 0),
        xa_xao_pu_mask(head(xa_parse_param_uniques(ps, None, None)), 0, 0),
        xa_caps_to_mask(caps),
        (if al_truthy(&(xa_tgx_pub_p(f, nm, privmap))) { true } else { None }),
        stub
    ]
}

/// Link list of one template: an entry for every ordinary unit function its body names.
pub fn xa_tgx_links(ks: Val, self_: Val, dtab: Val, privmap: Val, acc: Val) -> Val {
    if ks.is_none() {
        reverse(acc)
    } else {
        let hit = (if (head(ks) == self_) { None } else { xa_avl_get(head(ks), dtab) });
        xa_tgx_links(tail(ks), self_, dtab, privmap, if (hit.is_none() || al_truthy(&(xa_tgx_tmpl_p(tail(hit))))) {
            acc
        } else {
            cons(xa_tgx_link_entry(head(ks), tail(hit), privmap), acc)
        })
    }
}

/// Builds the `__xa_tgen_meta` records of a set of template names.
pub fn xa_tgx_records(ks: Val, dtab: Val, privmap: Val, acc: Val) -> Val {
    if ks.is_none() {
        reverse(acc)
    } else {
        let f = tail(xa_avl_get(head(ks), dtab));
        xa_tgx_records(tail(ks), dtab, privmap, cons(
            vec![
                sym("__xa_tgen_meta"),
                head(ks),
                (if al_truthy(&(xa_tgx_pub_p(f, head(ks), privmap))) { true } else { None }),
                f,
                xa_tgx_links(xa_tgx_def_syms(f), head(ks), dtab, privmap, None),
                xa_tgx_frees(f, dtab)
            ],
            acc
        ))
    }
}

/// Free references of a template outside its own unit's definitions, sorted and lowercased: the stdlib, builtin
/// and sibling-unit names its instances call in the caller's scope. The linker turns exactly these (with the link
/// list) into the caller's candidate references, and the caller refuses to define any of them, so every instance of
/// one specialization resolves them to the same symbols whichever unit emits it.
pub fn xa_tgx_frees(f: Val, dtab: Val) -> Val {
    let sig = xa_split_defun_sig(tail(tail(tail(f))));
    let bnd = xa_sym_set_add_list(xa_pure_param_names(nth(2, f), None), None);
    let fv = xa_free_vars_loop(xa_push_exprs_with(bnd, None, nth(4, sig)), None, None, None);
    xa_tgx_frees_keep(xa_avl_keys_stk(vec![xa_tgx_lower_set(tail(fv), None)], None), dtab, None)
}

/// Lowercases a list of names into an AVL set.
pub fn xa_tgx_lower_set(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xa_tgx_lower_set(tail(xs), xa_avl_put(string_downcase(head(xs).to_string()), true, acc))
    }
}

/// Keeps the free names that are not definitions of the template's own unit (templates and linked functions
/// travel by their own records), nor the reserved `__xat_` names Pass B generates.
pub fn xa_tgx_frees_keep(ks: Val, dtab: Val, acc: Val) -> Val {
    if ks.is_none() {
        reverse(acc)
    } else if ((!((xa_avl_get(head(ks), dtab)).is_none())) ||
        al_truthy(&(xa_tr_reserved_name_p(head(ks)))) ||
        (head(ks) == "")) {
        xa_tgx_frees_keep(tail(ks), dtab, acc)
    } else {
        xa_tgx_frees_keep(tail(ks), dtab, cons(head(ks), acc))
    }
}

/// The private functions of a set, which the defining unit must compile as linkable symbols.
pub fn xa_tgx_private_fns(ks: Val, dtab: Val, privmap: Val, acc: Val) -> Val {
    if ks.is_none() {
        reverse(acc)
    } else {
        xa_tgx_private_fns(tail(ks), dtab, privmap, if al_truthy(&(xa_tgx_pub_p(tail(xa_avl_get(head(ks), dtab)), head(ks), privmap))) {
            acc
        } else {
            cons(head(ks), acc)
        })
    }
}

/// Plans a unit's cross-unit templates from its forms before Pass B: `(records linked private)`, the published
/// records, every unit function they call and the private ones among those. Interface derivation and the unit's
/// own compile both call it on the same expansion, so the interface promises exactly the symbols the object defines.
/// `ctx` is the unit's Pass A trait table, from which the Wave-T18E parameterized impls and default methods are
/// planned too (`xa-trxu-plan-xu`).
pub fn xa_tgx_plan(forms: Val, privmap: Val, ctx: Val) -> Val {
    let dtab = xa_tgx_def_table(forms, None);
    let roots = xa_tgx_pub_roots(xa_avl_keys_stk(vec![dtab], None), dtab, privmap, None);
    let pr = xa_tgx_plan_roots(roots, dtab, privmap, None, None, None);
    let xu = xa_trxu_plan_xu(forms, dtab, privmap, ctx, nth(0, pr), nth(1, pr));
    if (roots.is_none() && (nth(0, xu)).is_none()) {
        vec![None, None, None]
    } else {
        let fks = xa_avl_keys_stk(vec![nth(2, xu)], None);
        vec![
            xa_append_fast(
                xa_tgx_records(xa_avl_keys_stk(vec![nth(1, xu)], None), dtab, privmap, None),
                xa_append_fast(xa_tgx_none_records(nth(2, pr), None), nth(0, xu))
            ),
            fks,
            xa_tgx_private_fns(fks, dtab, privmap, None)
        ]
    }
}

/// Cheap gate: does a unit's source (a `module` body included) define any public constrained generic?
pub fn xa_tgx_maybe_p(forms: Val) -> Val {
    if pairp(forms).is_none() {
        None
    } else if (pairp(head(forms)) && symbolp(head(head(forms))) && pairp(tail(head(forms)))) {
        let hn = string_downcase(head(head(forms)).to_string());
        if (al_truthy(&(xa_str_in(hn, "def", "defun"))) &&
            al_truthy(&(xa_tr_cparam_hdr_p(nth(1, head(forms)))))) {
            true
        } else if al_truthy(&(xa_trxu_maybe_form_p(hn, head(forms)))) {
            true
        } else if ((hn == "module") && al_truthy(&(xa_proper_list_p(head(forms))))) {
            xa_tgx_maybe_p(xa_append_fast(tail(tail(head(forms))), tail(forms)))
        } else {
            xa_tgx_maybe_p(tail(forms))
        }
    } else {
        xa_tgx_maybe_p(tail(forms))
    }
}

/// Whole-program (sibling-free) expansion entry of a unit compile: `(forms . linked)` as
/// `xa-expand-macros-seeded-x` returns it.
pub fn xa_tgx_expand_plain(forms: Val, privmap: Val, plan_p: Val) -> Val {
    if (xa_mac_top_needs_p(forms).is_none() && xa_tr_needs_p(forms).is_none()) {
        cons(forms, None)
    } else if (plan_p.is_none() || xa_tgx_maybe_p(forms).is_none()) {
        cons(xa_expand_macros_body(forms, 0), None)
    } else {
        let pre = xa_expand_macros_pre_b(forms, 0);
        cons(
            xa_expand_macros_post_b(pre, 0),
            if (nth(1, pre)).is_none() {
                None
            } else {
                tail(xa_tgx_plan(nth(0, pre), privmap, tail(nth(1, pre))))
            }
        )
    }
}

/// Expanded forms of a unit before Pass B for interface derivation, through the same front end its compile runs
/// (`xa-expand-program-if`, module flattening, seeded or whole-program expansion), paired with its Pass A trait
/// table as `(forms . ctx)`, or nil when it uses no traits.
// !caps: !jit
pub fn xa_tgx_iface_pre_b(forms0: Val, ifm: Val, pins: Val) -> Val {
    let mf0 = xa_expand_program_if(forms0, ifm);
    let mf = (if al_truthy(&(xa_mod_has_forms_p(mf0))) { xa_expand_modules_if(mf0, ifm) } else { mf0 });
    let ifa = xa_append_fast(ifm, pins);
    if (xa_mac_top_needs_p(mf).is_none() && xa_tr_needs_p(mf).is_none()) {
        None
    } else if ifa.is_none() {
        let pre = xa_expand_macros_pre_b(mf, 0);
        if (nth(1, pre)).is_none() {
            None
        } else {
            cons(nth(0, pre), tail(nth(1, pre)))
        }
    } else {
        let pre = xa_expand_seeded_pre_b(mf, ifa, None);
        if tail(pre).is_none() {
            None
        } else {
            cons(head(pre), tail(tail(pre)))
        }
    }
}

/// The `__xa_tgen_meta` records a unit publishes. Without sibling metas (interface phase 1, `partial`) a unit whose
/// templates need sibling declarations cannot expand yet: the attempt is trapped, and the unit publishes the
/// `(__xa_tgen_retry)` marker instead, which makes the linker re-derive its interface with sibling metas (phase 2),
/// where any failure is the real diagnostic its own compile would report.
// !caps: (!jit !try)
pub fn xa_tgx_iface_records(forms0: Val, ifm: Val, pins: Val, privmap: Val, partial: Val) -> Val {
    if xa_tgx_maybe_p(forms0).is_none() {
        None
    } else if al_truthy(&(partial)) {
        let r = xa_try(
            (|| {
                xa_tgx_iface_records_core(forms0, ifm, pins, privmap)
            })
        );
        if (al_at(r, 0) == sym("ok")) {
            al_at(r, 1)
        } else {
            vec![vec![sym("__xa_tgen_retry")]]
        }
    } else {
        xa_tgx_iface_records_core(forms0, ifm, pins, privmap)
    }
}

/// Untrapped body of `xa-tgx-iface-records`.
// !caps: !jit
pub fn xa_tgx_iface_records_core(forms0: Val, ifm: Val, pins: Val, privmap: Val) -> Val {
    let pre = xa_tgx_iface_pre_b(forms0, ifm, pins);
    if pre.is_none() {
        None
    } else {
        head(xa_tgx_plan(head(pre), privmap, tail(pre)))
    }
}

/// Lowercase names of the published templates of a record list, the extra `T` triggers of their unit.
pub fn xa_tgx_trigger_names(recs: Val, acc: Val) -> Val {
    if recs.is_none() {
        acc
    } else if (al_truthy(&(xa_str_in(string_downcase(head(head(recs)).to_string()), "__xa_tgen_meta", "__xa_tgen_none"))) &&
        stringp(nth(1, head(recs)))) {
        xa_tgx_trigger_names(tail(recs), cons(nth(1, head(recs)), acc))
    } else {
        xa_tgx_trigger_names(tail(recs), acc)
    }
}

/// The `__xa_tgen_meta` records of a list of interface items, the template imports of a unit compile.
pub fn xa_tgx_pick_items(items: Val, acc: Val) -> Val {
    if items.is_none() {
        reverse(acc)
    } else {
        let it = head(items);
        let m = if (al_truthy(&(xa_xif_item_kind_p(it, "xif-meta"))) && pairp(tail(it))) {
            nth(1, it)
        } else {
            None
        };
        xa_tgx_pick_items(tail(items), if (al_truthy(&(xa_tgx_meta_p(m))) || al_truthy(&(xa_trxu_tdef_head_p(xa_trxu_head(m))))) {
            cons(m, acc)
        } else {
            acc
        })
    }
}

/// Tests whether a metadata form is a Wave-T14 record (`__xa_tgen_meta`, `__xa_tgen_none` or the
/// `__xa_tgen_retry` marker) or a Wave-T18E parameterized-impl record, case-insensitively: the records that reach
/// Pass B only, never the trait table seeding (`xa-xif-pick-item-metas`).
pub fn xa_tgx_meta_p(m: Val) -> Val {
    if pairp(m) {
        if symbolp(head(m)) {
            if (!head(m).is_none()) {
                al_or(
                    xa_str_in(
                        string_downcase(head(m).to_string()),
                        "__xa_tgen_meta",
                        "__xa_tgen_none",
                        "__xa_tgen_retry"
                    ),
                    || xa_trxu_pimpl_head_p(string_downcase(head(m).to_string()))
                )
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Tests whether a Wave-T14 record is a refusal (`__xa_tgen_none`).
pub fn xa_tgx_none_p(m: Val) -> Val {
    (string_downcase(head(m).to_string()) == "__xa_tgen_none")
}

/// Splits Wave-T14 records into `(templates . refusals)`.
pub fn xa_tgx_split_none(recs: Val, ts: Val, ns: Val) -> Val {
    if recs.is_none() {
        cons(reverse(ts), reverse(ns))
    } else if al_truthy(&(xa_tgx_none_p(head(recs)))) {
        xa_tgx_split_none(tail(recs), ts, cons(head(recs), ns))
    } else {
        xa_tgx_split_none(tail(recs), cons(head(recs), ts), ns)
    }
}

/// Rejects this unit's call of a constrained generic its defining unit could not publish, with that unit's reason.
pub fn xa_tgx_chk_none(ns: Val, used: Val) -> Val {
    if ns.is_none() {
        true
    } else if al_truthy(&(xa_sb_has_p(nth(1, head(ns)), used))) {
        panic!("{}", concat("Trait error: constrained generic ", concat(nth(1, head(ns)), concat(" of a separately compiled unit cannot be instantiated across units: ", nth(2, head(ns))))));
    } else {
        xa_tgx_chk_none(tail(ns), used)
    }
}

/// Validates a `(__xa_tgen_none "<name>" "<reason>")` record.
pub fn xa_tgx_valid_none_p(m: Val) -> Val {
    if pairp(m) {
        if al_truthy(&(xa_proper_list_p(m))) {
            if (xa_list_len(m) == 3) {
                if symbolp(head(m)) {
                    if al_truthy(&(xa_tgx_none_p(m))) {
                        if al_truthy(&(xa_tgx_valid_name_p(nth(1, m)))) {
                            (stringp(nth(2, m)) && ((nth(2, m)).len() > 0))
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Tests whether an imported template or linked function is private to its unit: its record says so, or it is
/// module-qualified and its module's `__xa_mod_meta` (when this unit sees it) does not export it, which wins over a
/// record claiming otherwise.
pub fn xa_tgx_priv_p(nm: Val, pub_: Val, mods: Val) -> Val {
    if pub_.is_none() {
        true
    } else {
        {
            let m = xa_tr_name_mod(nm);
            if m.is_none() {
                None
            } else {
                let hit = xa_avl_get(m, mods);
                ((!hit.is_none()) && (xa_sb_has_p(tail(xa_split_mod_prefix(nm)), nth(0, tail(hit)))).is_none())
            }
        }
    }
}

/// Rejects an imported template or linked function name this unit defines itself: the unit's definition would stand
/// in for the one the template calls, capturing every instance (a public twin is a duplicate definition anyway).
pub fn xa_tgx_chk_capture(nm: Val, own: Val) -> Val {
    if al_truthy(&(xa_sb_has_p(nm, own))) {
        panic!("{}", concat("Trait error: this unit defines ", concat(nm, ", which a constrained generic of a separately compiled unit calls; rename the local definition")));
    } else {
        true
    }
}

/// Rejects every free reference of an imported template that this unit defines privately (`def-`, `defun-local`, a
/// private module member, a private stdlib override): the instance would call this unit's local definition instead
/// of the one every other instance of the same specialization calls. A public definition is the one global symbol of
/// that name in the manifest, so it is exactly what the reference means in every unit.
pub fn xa_tgx_chk_capture_all(names: Val, own: Val) -> Val {
    if pairp(names).is_none() {
        true
    } else {
        let hit = xa_avl_get(head(names), own);
        let _c = if (al_truthy(&(hit)) && (xa_tgx_pub_p(tail(hit), head(names), None)).is_none()) {
            xa_tgx_chk_capture(head(names), own)
        } else {
            true
        };
        xa_tgx_chk_capture_all(tail(names), own)
    }
}

/// Folds one template's link list into the private-name set, rejecting any linked name this unit redefines and any
/// entry that claims a module function public which its module does not export (`xa-trxu-chk-pub-link`).
pub fn xa_tgx_link_privs(ls: Val, own: Val, mods: Val, priv_: Val) -> Val {
    if pairp(ls).is_none() {
        priv_
    } else {
        let e = head(ls);
        let _cap = xa_tgx_chk_capture(nth(0, e), own);
        let _pub = xa_trxu_chk_pub_link(nth(0, e), nth(4, e), mods);
        xa_tgx_link_privs(tail(ls), own, mods, if al_truthy(&(xa_tgx_priv_p(nth(0, e), nth(4, e), mods))) {
            xa_avl_put(nth(0, e), true, priv_)
        } else {
            priv_
        })
    }
}

/// Prepends the signature stubs of one template's link list onto `acc`.
pub fn xa_tgx_link_stubs(ls: Val, acc: Val) -> Val {
    if pairp(ls).is_none() {
        acc
    } else {
        xa_tgx_link_stubs(tail(ls), cons(nth(5, head(ls)), acc))
    }
}

/// Collects the imported template definitions with the signature stubs of the functions they link, and the private
/// names among them: `(defs . private-set)`.
pub fn xa_tgx_imports(recs: Val, own: Val, mods: Val, defs: Val, priv_: Val) -> Val {
    if recs.is_none() {
        cons(reverse(defs), priv_)
    } else {
        let r = head(recs);
        let nm = nth(1, r);
        let _cap = xa_tgx_chk_capture(nm, own);
        let _fcap = xa_tgx_chk_capture_all(nth(5, r), own);
        let priv1 = if al_truthy(&(xa_tgx_priv_p(nm, nth(2, r), mods))) {
            xa_avl_put(nm, true, priv_)
        } else {
            priv_
        };
        xa_tgx_imports(tail(recs), own, mods, xa_tgx_link_stubs(nth(4, r), cons(nth(3, r), defs)), xa_tgx_link_privs(nth(4, r), own, mods, priv1))
    }
}

/// First name of a sorted list that a private set holds, or nil.
pub fn xa_tgx_first_priv(ks: Val, priv_: Val) -> Val {
    if ks.is_none() {
        None
    } else if al_truthy(&(xa_sb_has_p(head(ks), priv_))) {
        head(ks)
    } else {
        xa_tgx_first_priv(tail(ks), priv_)
    }
}

/// Templates imported from sibling units for Pass B (`xa-tr-pass-b-x`). This unit's own code (`forms`, before the
/// templates join it) may name neither a private template nor a private linked function, exactly as module privacy
/// forbids in a whole-program build, while the instances Pass B builds from a template keep its module-qualified
/// name and so belong to the template's own module.
pub fn xa_tgx_inject(forms: Val, ifm: Val, tgen: Val) -> Val {
    if tgen.is_none() {
        None
    } else {
        let own = xa_tgx_def_table(forms, None);
        let sp = xa_tgx_split_none(xa_trxu_norm_recs(tgen, None), None, None);
        let used = xa_tgx_syms(vec![forms], None);
        let _none = xa_tgx_chk_none(tail(sp), used);
        let r = xa_tgx_imports(head(sp), own, xa_mod_ifm_mods(ifm, None), None, None);
        let hit = if tail(r).is_none() {
            None
        } else {
            xa_tgx_first_priv(xa_avl_keys_stk(vec![used], None), tail(r))
        };
        if hit.is_none() {
            head(r)
        } else {
            panic!("{}", concat("Module error: ", concat(hit, " is private to the separately compiled unit that defines it")));
        }
    }
}

/// Rewrites the definitions of a unit's linked private functions to the public `defun` head, after privacy checks
/// and module-private localization ran, so the object defines them as linkable symbols with the ordinary calling
/// convention and guards (no closed-world assumption about their callers).
pub fn xa_tgx_globalize(forms: Val, names: Val, acc: Val) -> Val {
    if names.is_none() {
        forms
    } else if forms.is_none() {
        reverse(acc)
    } else {
        let f = head(forms);
        let nm = xa_tgx_def_name(f);
        xa_tgx_globalize(tail(forms), names, cons(
            if (al_truthy(&(nm)) && al_truthy(&(xa_sb_has_p(nm, names)))) {
                cons(sym("defun"), tail(f))
            } else {
                f
            },
            acc
        ))
    }
}

/// Records a unit's linked functions `(linked private)` in its globals: every one under `" ?tgx-keep"`, the roots tree
/// shaking keeps (`xa-shake-mod-opts`), and the private ones under `" ?tgx"`, which the name-addressable export table
/// leaves out (`xa-export-names-for`).
pub fn xa_tgx_mark_mod(lk: Val, mod_: Val) -> Val {
    if head(lk).is_none() {
        mod_
    } else {
        xa_cmod_upd(
            mod_,
            _globs,
            xa_sb_put(" ?tgx-keep", head(lk), xa_sb_put(" ?tgx", nth(1, lk), xa_cmod_xcmglobs(mod_)))
        )
    }
}

/// The linked private functions recorded by `xa-tgx-mark-mod` (left out of the export table), or nil.
pub fn xa_tgx_marked(mod_: Val) -> Val {
    let globs = xa_cmod_xcmglobs(mod_);
    if globs.is_none() {
        None
    } else {
        xa_sb_get_val(" ?tgx", globs)
    }
}

/// Every linked function recorded by `xa-tgx-mark-mod`, public ones included (tree-shaking roots), or nil.
pub fn xa_tgx_keep(mod_: Val) -> Val {
    let globs = xa_cmod_xcmglobs(mod_);
    if globs.is_none() {
        None
    } else {
        xa_sb_get_val(" ?tgx-keep", globs)
    }
}

/// Tests whether a value is an integer in `[lo, hi)` (fixnum bounds, so the value is a fixnum).
pub fn xa_tgx_fx_in_p(x: Val, lo: Val, hi: Val) -> Val {
    (numberp(x) && (f64p(x).is_none() && ((x >= lo) && (x < hi))))
}

/// Validates one generic header entry of a published template: a bare type or effect parameter, or a constrained
/// `(a Trait ...)` list of symbols.
pub fn xa_tgx_valid_tp_p(x: Val) -> Val {
    if (symbolp(x) && (!x.is_none())) {
        true
    } else {
        if pairp(x) {
            if al_truthy(&(xa_proper_list_p(x))) {
                (if pairp(tail(x)) { xa_tgx_all_syms_p(x) } else { None })
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Tests whether a proper list holds only non-nil symbols.
pub fn xa_tgx_all_syms_p(xs: Val) -> Val {
    if xs.is_none() {
        true
    } else if (symbolp(head(xs)) && (!head(xs).is_none())) {
        xa_tgx_all_syms_p(tail(xs))
    } else {
        None
    }
}

/// Tests every entry of a generic header tail with `xa-tgx-valid-tp-p`.
pub fn xa_tgx_valid_tps_p(xs: Val) -> Val {
    if xs.is_none() {
        true
    } else if (pairp(xs) && al_truthy(&(xa_trmp_kw_p(head(xs))))) {
        xa_trmp_tgx_where_p(head(xs), tail(xs))
    } else if (pairp(xs) && al_truthy(&(xa_tgx_valid_tp_p(head(xs))))) {
        xa_tgx_valid_tps_p(tail(xs))
    } else {
        None
    }
}

/// Validates a published name: a non-empty lowercase string outside the reserved `__xat_` namespace.
pub fn xa_tgx_valid_name_p(nm: Val) -> Val {
    (
        stringp(nm) &&
        ((nm.len() > 0) && ((nm == string_downcase(nm)) && xa_tr_reserved_name_p(nm).is_none()))
    )
}

/// Validates the template definition of a `__xa_tgen_meta` record: a proper `def`/`def-`/`defun`/`defun-local`
/// form defining exactly `nm` under a constrained generic header, with a proper parameter list and a body.
pub fn xa_tgx_valid_def_p(f: Val, nm: Val) -> Val {
    if pairp(f) {
        if al_truthy(&(xa_proper_list_p(f))) {
            if (xa_list_len(f) >= 4) {
                if symbolp(head(f)) {
                    if (!head(f).is_none()) {
                        if al_truthy(&(xa_str_in(string_downcase(head(f).to_string()), "def", "def-", "defun", "defun-local"))) {
                            if pairp(nth(1, f)) {
                                if al_truthy(&(xa_proper_list_p(nth(1, f)))) {
                                    if symbolp(head(nth(1, f))) {
                                        if (!((head(nth(1, f))).is_none())) {
                                            if (string_downcase((head(nth(1, f))).to_string()) == nm) {
                                                if al_truthy(&(xa_tgx_valid_tps_p(tail(nth(1, f))))) {
                                                    if al_truthy(&(xa_tr_cparam_hdr_p(nth(1, f)))) {
                                                        if al_truthy(&(xa_proper_list_p(nth(2, f)))) {
                                                            xa_tgx_has_body_p(tail(tail(tail(f))))
                                                        } else {
                                                            None
                                                        }
                                                    } else {
                                                        None
                                                    }
                                                } else {
                                                    None
                                                }
                                            } else {
                                                None
                                            }
                                        } else {
                                            None
                                        }
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Tests whether a body follows a definition's parameters, an optional `-> <ret>` and an optional capability spec,
/// mirroring the linker's `xal-tgen-has-body-p`.
pub fn xa_tgx_has_body_p(xs: Val) -> Val {
    let r1 = (if (pairp(xs) && (head(xs) == sym("->")) && pairp(tail(xs))) { tail(tail(xs)) } else { xs });
    let r2 = if (pairp(r1) && pairp(tail(r1)) && al_truthy(&(xa_tgx_cap_spec_p(head(r1))))) {
        tail(r1)
    } else {
        r1
    };
    pairp(r2)
}

/// Validates a template's link list: `("<fn>" <arity> <umask> <cmask> <pub> <stub>)` entries naming functions of the
/// template's own module (a top-level template may link only public top-level functions), with an in-range arity,
/// a unique mask of at most 60 parameter bits, a capability mask of defined bits (0..9) and a body-less `defun` stub
/// of exactly that name and arity.
pub fn xa_tgx_valid_links_p(ls: Val, mod_: Val) -> Val {
    if ls.is_none() {
        true
    } else if pairp(ls).is_none() {
        None
    } else {
        let e = head(ls);
        if pairp(e) {
            if al_truthy(&(xa_proper_list_p(e))) {
                if (xa_list_len(e) == 6) {
                    if al_truthy(&(xa_tgx_valid_name_p(nth(0, e)))) {
                        if (xa_tr_name_mod(nth(0, e)) == mod_) {
                            if al_truthy(&(xa_tgx_fx_in_p(nth(1, e), 0, 4096))) {
                                if numberp(nth(2, e)) {
                                    if (f64p(nth(2, e))).is_none() {
                                        if al_truthy(&(xa_fixnum_fits(nth(2, e)))) {
                                            if (nth(2, e) >= 0) {
                                                if al_truthy(&(xa_tgx_fx_in_p(nth(3, e), 0, 1024))) {
                                                    if ((nth(4, e)).is_none() || (nth(4, e) == true)) {
                                                        if ((!mod_.is_none()) || (nth(4, e) == true)) {
                                                            if al_truthy(&(xa_tgx_valid_stub_p(nth(5, e), nth(0, e), nth(1, e)))) {
                                                                xa_tgx_valid_links_p(tail(ls), mod_)
                                                            } else {
                                                                None
                                                            }
                                                        } else {
                                                            None
                                                        }
                                                    } else {
                                                        None
                                                    }
                                                } else {
                                                    None
                                                }
                                            } else {
                                                None
                                            }
                                        } else {
                                            None
                                        }
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Validates a link-list signature stub: `(defun <hdr> (<params>) [-> <ret>] [<caps>] nil)` defining exactly `nm` (a
/// plain or generic header without trait constraints) with `ar` parameters and no `&rest` tail.
/// Validates the tail of a signature stub after its parameter list: an optional `-> <ret>`, an optional capability
/// spec (a `!cap` symbol or a proper list of them), then the `nil` body and nothing else.
pub fn xa_tgx_valid_stub_tail_p(xs: Val) -> Val {
    let r1 = (if (pairp(xs) && (head(xs) == sym("->")) && pairp(tail(xs))) { tail(tail(xs)) } else { xs });
    let r2 = if (pairp(r1) && pairp(tail(r1)) && al_truthy(&(xa_tgx_cap_spec_p(head(r1))))) {
        tail(r1)
    } else {
        r1
    };
    (pairp(r2) && (head(r2).is_none() && tail(r2).is_none()))
}

/// A capability spec: a `!cap` symbol or a non-empty proper list of them.
pub fn xa_tgx_cap_spec_p(x: Val) -> Val {
    al_or(
        xa_sym_bang_p(x),
        || if pairp(x) {
            (if al_truthy(&(xa_proper_list_p(x))) { xa_tgx_all_bang_p(x) } else { None })
        } else {
            None
        }
    )
}

/// Tests whether a proper list holds only `!`-prefixed symbols.
pub fn xa_tgx_all_bang_p(xs: Val) -> Val {
    if xs.is_none() {
        true
    } else if al_truthy(&(xa_sym_bang_p(head(xs)))) {
        xa_tgx_all_bang_p(tail(xs))
    } else {
        None
    }
}

pub fn xa_tgx_valid_stub_p(st: Val, nm: Val, ar: Val) -> Val {
    if pairp(st) {
        if al_truthy(&(xa_proper_list_p(st))) {
            if symbolp(head(st)) {
                if (head(st) == sym("defun")) {
                    if (xa_list_len(st) >= 4) {
                        if al_truthy(&(xa_tgx_valid_stub_tail_p(tail(tail(tail(st)))))) {
                            if al_truthy(&({
                                    let hdr = nth(1, st);
                                    if (symbolp(hdr) && (!hdr.is_none()) && (string_downcase(hdr.to_string()) == nm)) {
                                        true
                                    } else {
                                        if pairp(hdr) {
                                            if al_truthy(&(xa_proper_list_p(hdr))) {
                                                if symbolp(head(hdr)) {
                                                    if (!head(hdr).is_none()) {
                                                        if (string_downcase(head(hdr).to_string()) == nm) {
                                                            xa_tgx_all_syms_p(tail(hdr))
                                                        } else {
                                                            None
                                                        }
                                                    } else {
                                                        None
                                                    }
                                                } else {
                                                    None
                                                }
                                            } else {
                                                None
                                            }
                                        } else {
                                            None
                                        }
                                    }
                                })) {
                                if al_truthy(&(xa_proper_list_p(nth(2, st)))) {
                                    ((xa_rest_marker_idx(nth(2, st), 0) < 0) && (xa_xif_param_count(nth(2, st), 0) == ar))
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Validates a sibling's `__xa_tgen_meta` record before it may join this unit's Pass B, mirroring
/// `xal-tgen-valid-p` in `tools/xao_linker/xa_xao_build.aln`, so both ends accept the same records.
pub fn xa_tgx_valid_meta_p(m: Val) -> Val {
    if pairp(m) {
        if al_truthy(&(xa_proper_list_p(m))) {
            if (xa_list_len(m) == 6) {
                if symbolp(head(m)) {
                    if (string_downcase(head(m).to_string()) == "__xa_tgen_meta") {
                        if al_truthy(&(xa_tgx_valid_name_p(nth(1, m)))) {
                            if ((nth(2, m)).is_none() || (nth(2, m) == true)) {
                                if al_truthy(&(xa_tgx_valid_def_p(nth(3, m), nth(1, m)))) {
                                    if al_truthy(&(xa_tgx_valid_links_p(nth(4, m), xa_tr_name_mod(nth(1, m))))) {
                                        xa_tgx_valid_frees_p(nth(5, m))
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Validates a template's free-reference list: a proper list of non-empty lowercase names outside `__xat_`.
pub fn xa_tgx_valid_frees_p(xs: Val) -> Val {
    if xs.is_none() {
        true
    } else if (pairp(xs) && al_truthy(&(xa_tgx_valid_name_p(head(xs))))) {
        xa_tgx_valid_frees_p(tail(xs))
    } else {
        None
    }
}

/// Drops every name an AVL set holds from a list, keeping order.
pub fn xa_tgx_drop_names(names: Val, set_2: Val, acc: Val) -> Val {
    if names.is_none() {
        reverse(acc)
    } else if al_truthy(&(xa_sb_has_p(head(names), set_2))) {
        xa_tgx_drop_names(tail(names), set_2, acc)
    } else {
        xa_tgx_drop_names(tail(names), set_2, cons(head(names), acc))
    }
}

/// Check-copy stubs for the imported templates this unit's own template check copies call. A check copy rewrites a
/// call of another template to that template's `<fn>__xat__chk` copy (`xa-tr-rw-generic`), which an imported
/// template never gets here (its defining unit checked it), so each one named is declared as a never-called
/// `defun-local` with the template's abstract header, parameters, return type and capability spec, enough for the
/// caller's check copy to typecheck and capability-check against.
pub fn xa_tgx_chk_stubs(out: Val, extra: Val, ctx: Val) -> Val {
    let used = xa_tgx_syms(vec![out], None);
    xa_tgx_chk_stubs_loop(extra, used, ctx, None)
}

/// Builds one stub per imported template definition whose check-copy name `used` holds.
pub fn xa_tgx_chk_stubs_loop(defs: Val, used: Val, ctx: Val, acc: Val) -> Val {
    if defs.is_none() {
        reverse(acc)
    } else {
        let nm = xa_tgx_def_name(head(defs));
        let hit = if (nm.is_none() || xa_tgx_tmpl_p(head(defs)).is_none()) {
            None
        } else {
            xa_avl_get(concat("g:", nm), ctx)
        };
        xa_tgx_chk_stubs_loop(tail(defs), used, ctx, if (al_truthy(&(hit)) && al_truthy(&(xa_sb_has_p(xa_tr_chk_name(nm), used)))) {
            cons(xa_tgx_chk_stub(nm, tail(hit), ctx), acc)
        } else {
            acc
        })
    }
}

/// The check-copy stub of one imported template from its Pass B signature record `g`.
pub fn xa_tgx_chk_stub(nm: Val, g: Val, ctx: Val) -> Val {
    let ab = xa_trmp_chk_tps(nm, g, xa_avl_put(" ?abs", true, xa_tr_abs_tps(nth(10, g), nth(8, g), None)), ctx);
    let hps = xa_append_fast(
        xa_tr_syms(nth(10, g), None),
        xa_append_fast(tail(ab), xa_tr_eff_syms(nth(11, g), None))
    );
    let nhdr = cons(string_to_symbol(xa_tr_chk_name(nm)), hps);
    let body = vec![vec![sym("error"), "unreachable: cross-unit template check stub"]];
    let tail_2 = (if al_truthy(&(nth(5, g))) { cons(nth(6, g), body) } else { body });
    let ret = xa_trat_fix_ty(nth(4, g), head(ab), ctx);
    let full = if al_truthy(&(nth(3, g))) {
        cons(sym("->"), cons(head(xa_tr_split_ret(ret)), tail_2))
    } else {
        tail_2
    };
    cons(sym("defun-local"), cons(nhdr, cons(xa_trmp_fix_params(nth(2, g), head(ab), ctx, None), full)))
}

/// Interface items of a unit compile extended with one `(xif-sig "<fn>" <arity> <stub>)` item per function the link
/// lists of its imported templates name that no sibling `S` line already covers, so a linked private helper's unique
/// return, typed parameters and capability spec reach the unit's signature tables like any sibling function's.
pub fn xa_tgx_ext_items(items: Val) -> Val {
    let recs = xa_trxu_norm_recs(xa_tgx_pick_items(items, None), None);
    if recs.is_none() {
        items
    } else {
        xa_append_fast(items, xa_tgx_link_sig_items(recs, xa_tgx_sig_names(items, None), None))
    }
}

/// Names the `xif-sig` items of an item list declare, as an AVL set.
pub fn xa_tgx_sig_names(items: Val, acc: Val) -> Val {
    if items.is_none() {
        acc
    } else if (al_truthy(&(xa_xif_item_kind_p(head(items), "xif-sig"))) && stringp(nth(1, head(items)))) {
        xa_tgx_sig_names(tail(items), xa_avl_put(string_downcase(nth(1, head(items))), true, acc))
    } else {
        xa_tgx_sig_names(tail(items), acc)
    }
}

/// Builds the `xif-sig` items of the link lists of a record list, skipping names `seen` already holds.
pub fn xa_tgx_link_sig_items(recs: Val, seen: Val, acc: Val) -> Val {
    if recs.is_none() {
        reverse(acc)
    } else if al_truthy(&(xa_tgx_none_p(head(recs)))) {
        xa_tgx_link_sig_items(tail(recs), seen, acc)
    } else {
        let r = xa_tgx_link_sig_one(nth(4, head(recs)), seen, acc);
        xa_tgx_link_sig_items(tail(recs), head(r), tail(r))
    }
}

/// Adds one link list's `xif-sig` items: `(seen . acc)`.
pub fn xa_tgx_link_sig_one(ls: Val, seen: Val, acc: Val) -> Val {
    if pairp(ls).is_none() {
        cons(seen, acc)
    } else if al_truthy(&(xa_sb_has_p(nth(0, head(ls)), seen))) {
        xa_tgx_link_sig_one(tail(ls), seen, acc)
    } else {
        xa_tgx_link_sig_one(tail(ls), xa_avl_put(nth(0, head(ls)), true, seen), cons(vec![sym("xif-sig"), nth(0, head(ls)), nth(1, head(ls)), nth(5, head(ls))], acc))
    }
}

/// Key part `<len>:<s>`, whose byte-length prefix delimits `s` whatever bytes it holds.
pub fn xa_tr_klen(s: Val) -> Val {
    concat(s.len().to_string(), concat(":", s))
}

/// Injective trait-table key of two components, `<len a>:<a>|<b>`. `|` is legal inside a symbol (`a|b` reads as one
/// name), so the old `<a>|<b>` spelling let trait `a|b` at type `c` and trait `a` at type `b|c` share one key (a false
/// duplicate impl, or one impl's method helper answering another impl's call); the length prefix rules that out.
pub fn xa_tr_k2(a: Val, b: Val) -> Val {
    concat(xa_tr_klen(a), concat("|", b))
}

/// Injective key of three components (`im:` method helpers, `normalize|` paths): `xa-tr-k2` nested on the last two.
pub fn xa_tr_k3(a: Val, b: Val, c: Val) -> Val {
    xa_tr_k2(a, xa_tr_k2(b, c))
}

/// Decimal value of the bytes of `k` in [i, e), or -1 when one of them is not a digit.
pub fn xa_tr_k_num(k: Val, i: Val, e: Val, acc: Val) -> Val {
    if (i >= e) {
        acc
    } else if ((al_at(k, i) >= 48) && (al_at(k, i) <= 57)) {
        xa_tr_k_num(k, (i + 1), e, ((acc * 10) + (al_at(k, i) - 48)))
    } else {
        -1
    }
}

/// Components `(a . b)` of the `xa-tr-k2` key that starts at byte `off` of `k` (after its table tag), or nil when the
/// text there is not one.
pub fn xa_tr_k2_split(k: Val, off: Val) -> Val {
    let c = string_find(k, ":", off);
    let n = (if (c > off) { xa_tr_k_num(k, off, c, 0) } else { -1 });
    let e = (c + (1 + n));
    if ((n < 0) || (e >= k.len()) || (!(al_at(k, e) == 124))) {
        None
    } else {
        cons(
            (&k[(c + 1)..e] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
            (&k[(e + 1)..k.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        )
    }
}

