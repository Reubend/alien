// [Alien pure view (rust) | 158 fns, 0 structs | 0 effectful]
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

/// Marker spec heads the checker types itself.
pub fn xa_mty_spec_p(q: Val) -> Val {
    if pairp(q) {
        if symbolp(head(q)) {
            if (!head(q).is_none()) {
                xa_str_in(
                    head(q).to_string(),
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

/// Spec of a Wave-T18 marker `(__xa_uniq nil e nil (quote spec))` given its argument list, else nil.
pub fn xa_mty_marker_spec(args: Val) -> Val {
    if (pairp(args) &&
        head(args).is_none() &&
        pairp(tail(args)) &&
        pairp(tail(tail(args))) &&
        (nth(2, args)).is_none() &&
        pairp(tail(tail(tail(args)))) &&
        tail(tail(tail(tail(args)))).is_none()) {
        let q = nth(3, args);
        if (pairp(q) &&
            (head(q) == sym("quote")) &&
            pairp(tail(q)) &&
            al_truthy(&(xa_mty_spec_p(nth(1, q))))) {
            nth(1, q)
        } else {
            None
        }
    } else {
        None
    }
}

/// True for a marker whose wrapped code the legacy mono pass types as written (a typed match chain, a field
/// default, or an or-pattern binder cascade); the other markers wrap compiler reads the legacy pass leaves unknown.
pub fn xa_mty_legacy_inner_p(args: Val) -> Val {
    let spec = xa_mty_marker_spec(args);
    if pairp(spec) {
        xa_str_in(head(spec).to_string(), "__xa_mexh", "__xa_mdflt", "__xa_mor")
    } else {
        None
    }
}

/// Explicit-stack flattening of a type into its members: `or`, `?` and the two-sided fold union `("u" init ret)` (whose
/// value is either side) are spread, `?` adds `"nil"`; `any` is nil.
pub fn xa_mty_members_loop(stk: Val, subst: Val, acc: Val) -> Val {
    if stk.is_none() {
        reverse(acc)
    } else {
        let d = xa_gtyp_deref(head(stk), subst);
        let rem = tail(stk);
        if (pairp(d) && (head(d) == "?")) {
            xa_mty_members_loop(cons(nth(1, d), cons("nil", rem)), subst, acc)
        } else if (pairp(d) && (head(d) == "or") && pairp(nth(1, d))) {
            xa_mty_members_loop(xa_append_fast(nth(1, d), rem), subst, acc)
        } else if (pairp(d) && (head(d) == "u")) {
            xa_mty_members_loop(cons(nth(1, d), cons(nth(2, d), rem)), subst, acc)
        } else if al_truthy(&(xa_air_h2l_bce_mem_p(d, acc))) {
            xa_mty_members_loop(rem, subst, acc)
        } else {
            xa_mty_members_loop(rem, subst, cons(d, acc))
        }
    }
}

/// Members of type `t0`.
pub fn xa_mty_members(t0: Val, subst: Val) -> Val {
    xa_mty_members_loop(vec![t0], subst, None)
}

/// Nominal (struct or ADT) name a member denotes, else nil.
pub fn xa_mty_nom(m: Val) -> Val {
    if (stringp(m) && al_truthy(&(xa_typ_is_struct_p(m)))) {
        (&m[7..m.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    } else if (pairp(m) &&
        (head(m) == "g") &&
        stringp(nth(1, m)) &&
        (xa_gtrec_name_p(nth(1, m))).is_none() &&
        (xa_str_in(nth(1, m), "vec", "list", "pvec", "map", "pair", "tuple", "pid", "future")).is_none()) {
        nth(1, m)
    } else {
        None
    }
}

/// Variant classes `"D:<variant>"` of an ADT's raw variant list.
pub fn xa_mty_var_classes(rawvars: Val, acc: Val) -> Val {
    if rawvars.is_none() {
        reverse(acc)
    } else {
        let v = head(rawvars);
        xa_mty_var_classes(tail(rawvars), cons(concat("D:", string_downcase((if pairp(v) { head(v) } else { v }).to_string())), acc))
    }
}

/// Classes of a nominal: one per variant for an ADT, `"S"` for a struct.
pub fn xa_mty_nom_classes(nm: Val, st0: Val) -> Val {
    let tm = xa_sb_get_val(concat(" ?typmeta:", nm), st0);
    if (pairp(tm) && al_truthy(&(nth(3, tm)))) {
        xa_mty_var_classes(nth(2, tm), None)
    } else {
        vec!["S"]
    }
}

/// Classes a base-type string occupies (`"__unk__"` is an opaque unknown value of any runtime class).
pub fn xa_mty_base_classes(m: Val, st0: Val) -> Val {
    if (m == "__unk__") {
        vec!["ANY"]
    } else if al_truthy(&(xa_nt_code_p(m))) {
        xa_mty_nt_classes(xa_nt_code_name(m), st0)
    } else if al_truthy(&(xa_str_in(m, "i64", "fixnum"))) {
        vec!["FIX"]
    } else if al_truthy(&(xa_str_in(m, "int", "integer"))) {
        vec!["FIX", "BIG"]
    } else if al_truthy(&(xa_str_in(m, "num", "number"))) {
        vec!["FIX", "BIG", "F64"]
    } else if (m == "f64") {
        vec!["F64"]
    } else if (m == "str") {
        vec!["STR"]
    } else if (m == "sym") {
        vec!["SYM", "T"]
    } else if al_truthy(&(xa_sym_lit_p(m))) {
        vec![concat("SYM:", xa_sym_lit_name(m))]
    } else if (m == "bool") {
        vec!["T", "NIL"]
    } else if (m == "nil") {
        vec!["NIL"]
    } else if (m == "list") {
        vec!["NIL", "PAIR"]
    } else if (m == "pair") {
        vec!["PAIR"]
    } else if al_truthy(&(xa_str_in(m, "vec", "tuple"))) {
        vec!["VEC"]
    } else if (m == "pvec") {
        vec!["PVEC"]
    } else if (m == "map") {
        vec!["MAP"]
    } else if al_truthy(&(xa_typ_is_struct_p(m))) {
        xa_mty_nom_classes((&m[7..m.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */), st0)
    } else {
        vec![concat("K:", m)]
    }
}

/// Classes of a newtype member: those of its erased base (a newtype has no runtime identity of its own), member by
/// member (`xa-nt-members` spreads a nullable or union base), so a newtype over a record is a map.
pub fn xa_mty_nt_classes(n: Val, st0: Val) -> Val {
    xa_mty_nt_cls_loop(xa_nt_members(xa_nte_name_code(n, st0)), st0, None)
}

/// Classes of erased base member codes `cs`; an unknown, parametric or compound member is `"ANY"`.
pub fn xa_mty_nt_cls_loop(cs: Val, st0: Val, acc: Val) -> Val {
    if cs.is_none() {
        acc
    } else {
        let s = xa_mty_nt_base_str(head(cs));
        xa_mty_nt_cls_loop(tail(cs), st0, (if s.is_none() { cons("ANY", acc) } else { xa_append_fast(xa_mty_base_classes(s, st0), acc) }))
    }
}

/// Base-type string the class and kind tables read for one erased newtype base member (a mono code): `i64` for the
/// fixnum code, `map` for a record, `tuple` for a tuple, the kind of a length-indexed vector; nil when unknown,
/// parametric, nullable or compound.
pub fn xa_mty_nt_base_str(c: Val) -> Val {
    if (c == 1) {
        "i64"
    } else if stringp(c).is_none() {
        None
    } else if al_truthy(&(xa_typ_rec_code_p(c))) {
        "map"
    } else if al_truthy(&(xa_typ_is_tup_p(c))) {
        "tuple"
    } else if al_truthy(&(xa_typ_is_vecn_p(c))) {
        xa_typ_vecn_kind(c)
    } else if al_truthy(&(xa_typ_is_opt_p(c))) {
        None
    } else {
        c
    }
}

/// Whether newtype pattern member `n` may accept class `cls`: exactly when its erased base's test does. The base test
/// sees the member's runtime value, so a newtype member is read through its own erased base; a base the runtime test
/// cannot check (`xa-mty-nt-test-all-p`) passes every value.
pub fn xa_mty_nt_may_p(n: Val, m: Val, cls: Val, cx: Val) -> Val {
    let c = xa_nte_name_code(n, nth(1, cx));
    let rm = xa_mty_nt_rt_member(m, nth(1, cx));
    if al_truthy(&(xa_mty_nt_test_all_p(c))) {
        true
    } else if (c == 1) {
        xa_mty_str_may_p("i64", rm, cls, cx)
    } else {
        xa_mty_str_may_p(c, rm, cls, cx)
    }
}

/// True when the runtime test of a newtype over erased base code `c` (`xa-nt-rep-test`) is `t`: the base has no
/// primitive guard and is no struct or ADT (a record, tuple, `bool`, nullable, union or parametric base).
pub fn xa_mty_nt_test_all_p(c: Val) -> Val {
    if (c == 1) {
        None
    } else if stringp(c) {
        ((xa_air_l_cmod_prim_guard_expr(sym("v"), c)).is_none() && xa_typ_is_struct_p(c).is_none())
    } else {
        true
    }
}

/// Runtime view of a member for a base test: a newtype member (nominal code or generic term) carries no identity of
/// its own, so it reads as its erased base code (`P2` over struct `Pt` reads as `struct:pt`); other members are kept.
pub fn xa_mty_nt_rt_member(m: Val, st0: Val) -> Val {
    if al_truthy(&(xa_mty_nt_member_p(m, st0))) {
        xa_nte_name_code((if stringp(m) { xa_nt_code_name(m) } else { nth(1, m) }), st0)
    } else {
        m
    }
}

/// True when a value of member `m` may carry the runtime identity of struct or ADT `nm`, the member read through its
/// runtime view (`xa-mty-nt-rt-member`) with every nullable or union member of it spread (`xa-nt-members`), so a
/// newtype over `(? Pt)` or `(or Pt str)` carries `Pt` exactly as one over `Pt` does; an unknown base (`0`, a
/// parametric one included) may carry any.
pub fn xa_mty_rt_nom_p(m: Val, nm: Val, st0: Val) -> Val {
    xa_mty_rt_nom_loop(xa_nt_members(xa_mty_nt_rt_member(m, st0)), nm)
}

/// True when some member code of `cs` denotes the struct or ADT `nm` or is unknown.
pub fn xa_mty_rt_nom_loop(cs: Val, nm: Val) -> Val {
    if cs.is_none() {
        None
    } else if ((head(cs) == 0) || (xa_mty_nom(head(cs)) == nm)) {
        true
    } else {
        xa_mty_rt_nom_loop(tail(cs), nm)
    }
}

/// True for a newtype member, a nominal code or a generic newtype term: it is erased to its base, so every test of
/// that base (a type, struct or variant pattern, a predicate) passes its values as it passes the base's own.
pub fn xa_mty_nt_member_p(m: Val, st0: Val) -> Val {
    al_or(
        xa_nt_code_p(m),
        || (
            pairp(m) &&
            ((head(m) == "g") && (stringp(nth(1, m)) && (!((xa_nt_rep(nth(1, m), st0)).is_none()))))
        )
    )
}

/// Runtime classes of one member; unknown and parametric members are `"ANY"`.
pub fn xa_mty_classes(m: Val, st0: Val) -> Val {
    if m.is_none() {
        vec!["ANY"]
    } else if stringp(m) {
        xa_mty_base_classes(m, st0)
    } else if (pairp(m) && ((head(m) == "g") || (head(m) == "m"))) {
        let nm = nth(1, m);
        if (!((xa_nt_rep(nm, st0)).is_none())) {
            xa_mty_nt_classes(nm, st0)
        } else if al_truthy(&(xa_gtrec_name_p(nm))) {
            vec!["R"]
        } else if (nm == "list") {
            vec!["NIL", "PAIR"]
        } else if (nm == "pair") {
            vec!["PAIR"]
        } else if al_truthy(&(xa_str_in(nm, "vec", "tuple"))) {
            vec!["VEC"]
        } else if (nm == "pvec") {
            vec!["PVEC"]
        } else if (nm == "map") {
            vec!["MAP"]
        } else if al_truthy(&(xa_str_in(nm, "pid", "future"))) {
            vec![concat("K:", nm)]
        } else {
            xa_mty_nom_classes(nm, st0)
        }
    } else if (pairp(m) && (head(m) == "h")) {
        if (nth(1, m) == "vec") {
            vec!["VEC"]
        } else {
            vec!["NIL", "PAIR"]
        }
    } else if (pairp(m) && (head(m) == "vn")) {
        if (nth(1, m) == "vec") {
            vec!["VEC"]
        } else {
            vec![concat("K:", nth(1, m))]
        }
    } else if (pairp(m) && (head(m) == "fn")) {
        vec!["K:fn"]
    } else {
        vec!["ANY"]
    }
}

/// Atoms `(index . class)` of members `ms`.
pub fn xa_mty_atoms(ms: Val, i: Val, st0: Val, acc: Val) -> Val {
    if ms.is_none() {
        reverse(acc)
    } else {
        xa_mty_atoms(tail(ms), (i + 1), st0, xa_air_rt_qval_push_elems(xa_mty_classes(head(ms), st0), i, acc))
    }
}

/// True when an atom list holds an `"ANY"` atom.
pub fn xa_mty_has_any_p(atoms: Val) -> Val {
    if atoms.is_none() {
        None
    } else if (tail(head(atoms)) == "ANY") {
        true
    } else {
        xa_mty_has_any_p(tail(atoms))
    }
}

/// True when string `s` starts with `pfx`.
pub fn xa_mty_pfx_p(s: Val, pfx: Val) -> Val {
    if stringp(s) {
        (if (s.len() >= pfx.len()) { string_eq_at(s, 0, pfx) } else { None })
    } else {
        None
    }
}

/// True when any raw type on worklist `stk` (outside quotes) contains an inline refinement spec `(Base binder pred ...)`.
pub fn xa_mty_has_inline_ref_p(stk: Val) -> Val {
    if stk.is_none() {
        None
    } else if pairp(head(stk)).is_none() {
        xa_mty_has_inline_ref_p(tail(stk))
    } else if (xa_mpat_hn(head(stk)) == "quote") {
        xa_mty_has_inline_ref_p(tail(stk))
    } else if al_truthy(&(xa_mpat_refine_form_p(head(stk)))) {
        true
    } else if al_truthy(&(xa_asm_proper_list_p(head(stk)))) {
        xa_mty_has_inline_ref_p(xa_append_fast(tail(head(stk)), tail(stk)))
    } else {
        xa_mty_has_inline_ref_p(tail(stk))
    }
}

/// Explicit-stack stripper replacing inline refinement specs `(Base binder pred ...)` with `Base` (outside quotes).
pub fn xa_mty_strip_iref_eval(rt: Val, kstk: Val) -> Val {
    if pairp(rt).is_none() {
        xa_mty_strip_iref_cont(rt, kstk)
    } else if (xa_mpat_hn(rt) == "quote") {
        xa_mty_strip_iref_cont(rt, kstk)
    } else if al_truthy(&(xa_mpat_refine_form_p(rt))) {
        xa_mty_strip_iref_cont(head(rt), kstk)
    } else if (al_truthy(&(xa_asm_proper_list_p(rt))) && pairp(tail(rt))) {
        xa_mty_strip_iref_eval(nth(1, rt), cons(vec![vec![head(rt)], tail(tail(rt))], kstk))
    } else {
        xa_mty_strip_iref_cont(rt, kstk)
    }
}

/// Continuation step of `xa-mty-strip-iref-eval` rebuilding stripped compound raw types.
pub fn xa_mty_strip_iref_cont(val: Val, kstk: Val) -> Val {
    if kstk.is_none() {
        val
    } else {
        let fr = head(kstk);
        let ndone = cons(val, nth(0, fr));
        let todo = nth(1, fr);
        if pairp(todo) {
            xa_mty_strip_iref_eval(head(todo), cons(vec![ndone, tail(todo)], tail(kstk)))
        } else {
            xa_mty_strip_iref_cont(reverse(ndone), tail(kstk))
        }
    }
}

/// Evaluates a raw pattern type into `(term . refined-p)`; the expander wraps types naming a refined alias in
/// `(__xa_refined T)`, and inline refinement specs `(Base binder pred ...)` strip to `Base` while marking `refined-p`.
pub fn xa_mty_ty_term(rawt: Val, cx: Val) -> Val {
    if (xa_mpat_hn(rawt) == "__xa_refined") {
        cons(xa_gtyp_deref(xa_gtyp_raw_eval(nth(1, rawt), nth(2, cx), nth(1, cx), None), None), true)
    } else if al_truthy(&(xa_mty_has_inline_ref_p(vec![rawt]))) {
        cons(
            xa_gtyp_deref(
                xa_gtyp_raw_eval(xa_mty_strip_iref_eval(rawt, None), nth(2, cx), nth(1, cx), None),
                None
            ),
            true
        )
    } else {
        cons(xa_gtyp_deref(xa_gtyp_raw_eval(rawt, nth(2, cx), nth(1, cx), None), None), None)
    }
}

/// True when member `m` is statically a subtype of `tm`. `any` is never a subtype of a narrower type, and neither is a
/// member with an `any` hole (`(vec any)`, `(fn (any) i64)`) unless it equals `tm`: gradual unification would accept
/// it, but the runtime test checks no element, so the pattern would launder `any` into the narrower type.
pub fn xa_mty_sub_p(m: Val, tm: Val, cx: Val) -> Val {
    if (tm.is_none() || al_truthy(&(xa_gtyp_ea_p(tm)))) {
        true
    } else if (m.is_none() || al_truthy(&(xa_gtyp_ea_p(m))) || (m == "__unk__")) {
        None
    } else if (m == tm) {
        true
    } else if al_truthy(&(xa_mty_holes_p(vec![m], nth(0, cx), 0))) {
        None
    } else {
        (!((head(xa_gtyp_unify_one(m, tm, nth(3, cx)))).is_none()))
    }
}

/// True when a type term holds an `any` (nil), heterogeneous (`"__het__"`) or unresolved variable slot below its top
/// level (a length-indexed vector's element included), or is a bare container (`vec`, `list`, `map`, `fn`, ...)
/// whose elements are unknown.
pub fn xa_mty_holes_p(stk: Val, subst: Val, n: Val) -> Val {
    if (stk.is_none() || (n > 4096)) {
        None
    } else {
        let d = xa_gtyp_deref(head(stk), subst);
        let rem = tail(stk);
        if ((n > 0) && d.is_none()) {
            true
        } else if (pairp(d) &&
            al_truthy(&(xa_str_in(head(d), "g", "h", "m"))) &&
            pairp(tail(d)) &&
            pairp(tail(tail(d)))) {
            if (al_truthy(&(xa_air_dual_str_mem_p(None, nth(2, d)))) ||
                al_truthy(&(xa_air_dual_str_mem_p("__het__", nth(2, d))))) {
                true
            } else {
                xa_mty_holes_p(xa_append_fast(nth(2, d), rem), subst, (n + 1))
            }
        } else if (pairp(d) && (head(d) == "fn")) {
            if (al_truthy(&(xa_air_dual_str_mem_p(None, nth(1, d)))) || (nth(2, d)).is_none()) {
                true
            } else {
                xa_mty_holes_p(cons(nth(2, d), xa_append_fast(nth(1, d), rem)), subst, (n + 1))
            }
        } else if al_truthy(&(xa_gtyp_vn_p(d))) {
            if ((xa_gtyp_deref(nth(2, d), subst)).is_none() || (nth(2, d) == "__het__")) {
                true
            } else {
                xa_mty_holes_p(cons(nth(2, d), rem), subst, (n + 1))
            }
        } else if (pairp(d) && al_truthy(&(xa_str_in(head(d), "?", "or", "u")))) {
            xa_mty_holes_p(xa_append_fast(xa_mty_members(d, subst), rem), subst, (n + 1))
        } else if (pairp(d) && (head(d) == "uv")) {
            true
        } else if (stringp(d) &&
            al_truthy(&(xa_str_in(d, "vec", "list", "map", "pvec", "pair", "tuple", "fn", "pid", "future")))) {
            true
        } else {
            xa_mty_holes_p(rem, subst, (n + 1))
        }
    }
}

/// True when a type carries an effect claim of either polarity (what a runtime test cannot check).
pub fn xa_mty_claim_p(t0: Val, subst: Val) -> Val {
    al_or(
        xa_gtyp_eff_claim_pol_p(vec![cons(t0, true)], subst, 0),
        || xa_gtyp_eff_claim_pol_p(vec![cons(t0, None)], subst, 0)
    )
}

/// Explicit-stack exactness: passing the emitted test implies membership. Scalars, strict `bool`, singletons,
/// `any`, bare containers and monomorphic nominals are exact; records are exact when closed or anonymously open
/// with exact fields; parameterized types and row-variable records are not. A nominal's header test still passes a
/// plain vector or tuple forging its header, judged member by member (`xa-mty-forge-p`).
pub fn xa_mty_exact_loop(stk: Val, cx: Val) -> Val {
    if stk.is_none() {
        true
    } else {
        let d = xa_gtyp_deref(head(stk), nth(0, cx));
        let rem = tail(stk);
        if d.is_none() {
            xa_mty_exact_loop(rem, cx)
        } else if (pairp(d) && al_truthy(&(xa_str_in(head(d), "?", "or", "u")))) {
            xa_mty_exact_loop(xa_append_fast(xa_mty_members(d, nth(0, cx)), rem), cx)
        } else if al_truthy(&(xa_nt_code_p(d))) {
            None
        } else if (pairp(d) && (head(d) == "g") && (!((xa_nt_rep(nth(1, d), nth(1, cx))).is_none()))) {
            None
        } else if stringp(d) {
            if al_truthy(&(xa_typ_is_struct_p(d))) {
                let tm = xa_sb_get_val(
                    concat(" ?typmeta:", (&d[7..d.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)),
                    nth(1, cx)
                );
                if (tm.is_none() || (nth(0, tm) == 0)) {
                    xa_mty_exact_loop(rem, cx)
                } else {
                    None
                }
            } else {
                xa_mty_exact_loop(rem, cx)
            }
        } else if (pairp(d) && (head(d) == "g") && al_truthy(&(xa_gtrec_name_p(nth(1, d))))) {
            let fv = xa_gtrec_flat(d, nth(0, cx));
            if xa_gtrec_f_row(fv).is_none() {
                xa_mty_exact_loop(xa_mty_field_types(xa_gtrec_f_fields(fv), rem), cx)
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Pushes the types of record fields onto a worklist.
pub fn xa_mty_field_types(fs: Val, rem: Val) -> Val {
    if fs.is_none() {
        rem
    } else {
        xa_mty_field_types(tail(fs), cons(nth(2, head(fs)), rem))
    }
}

/// Exactness of a pattern type term (claims make any type inexact).
pub fn xa_mty_exact_p(tm: Val, refined: Val, cx: Val) -> Val {
    if refined.is_none() {
        if (xa_mty_claim_p(tm, nth(0, cx))).is_none() {
            xa_mty_exact_loop(vec![tm], cx)
        } else {
            None
        }
    } else {
        None
    }
}

/// Classes the plain-vector predicate `vecp` passes.
pub fn xa_mty_vecp_cls_p(cls: Val) -> Val {
    if (cls == "VEC") {
        true
    } else {
        if (cls == "S") {
            true
        } else {
            (if (cls == "PVEC") { true } else { xa_mty_pfx_p(cls, "D:") })
        }
    }
}

/// True when a vector member's slot 0 may hold the header of a nominal of header kind `hk` (`xa-mty-hdr-kind`), so a
/// forged value of it may hide in it: some member of the slot's type has a runtime class such a header may occupy
/// (`xa-mty-hdr-cls-p`), an erased newtype (`Tag0` over `i64`, `(Wrap i64)`, one over `(? i64)`) read through its base
/// as `xa-mty-classes` reads it, since its values are the base's own. A newtype member over a vector carries type
/// arguments, not slots, so it may hold one.
pub fn xa_mty_vec_sym_p(m: Val, hk: Val, cx: Val) -> Val {
    if (pairp(m) &&
        (head(m) == "g") &&
        pairp(nth(2, m)) &&
        (xa_mty_nt_member_p(m, nth(1, cx))).is_none()) {
        xa_mty_hdr_mems_p(xa_mty_members(head(nth(2, m)), nth(0, cx)), hk, nth(1, cx))
    } else if (pairp(m) && (head(m) == "vn") && (nth(1, m) == "vec")) {
        xa_mty_hdr_mems_p(xa_mty_members(nth(2, m), nth(0, cx)), hk, nth(1, cx))
    } else {
        true
    }
}

/// True when some member of `ms` may hold a header of kind `hk`: a heterogeneous slot, or one whose runtime classes may.
pub fn xa_mty_hdr_mems_p(ms: Val, hk: Val, st0: Val) -> Val {
    if ms.is_none() {
        None
    } else if ((head(ms) == "__het__") || al_truthy(&(xa_mty_hdr_cls_p(xa_mty_classes(head(ms), st0), hk)))) {
        true
    } else {
        xa_mty_hdr_mems_p(tail(ms), hk, st0)
    }
}

/// True when class list `cs` holds a class a header of kind `hk` may occupy: an unknown value, a symbol (`t` and
/// singletons included) for a struct's tag (`"S"`), an integer for an ADT's variant tag (`"D"`), either for `"B"`.
pub fn xa_mty_hdr_cls_p(cs: Val, hk: Val) -> Val {
    if cs.is_none() {
        None
    } else if ((head(cs) == "ANY") ||
        ((!(hk == "D")) &&
            (al_truthy(&(xa_str_in(head(cs), "SYM", "T"))) || al_truthy(&(xa_mty_pfx_p(head(cs), "SYM:"))))) ||
        ((!(hk == "S")) && al_truthy(&(xa_str_in(head(cs), "FIX", "BIG"))))) {
        true
    } else {
        xa_mty_hdr_cls_p(tail(cs), hk)
    }
}

/// Header kind of nominal `nm`, as its emitted tests compare slot 0 with `eq`: `"S"` for a struct (its tag symbol),
/// `"D"` for an ADT (an integer variant tag), `"B"` (both) when the nominal is unknown.
pub fn xa_mty_hdr_kind(nm: Val, cx: Val) -> Val {
    let tm = xa_sb_get_val(concat(" ?typmeta:", nm), nth(1, cx));
    if pairp(tm).is_none() {
        "B"
    } else if al_truthy(&(nth(3, tm))) {
        "D"
    } else {
        "S"
    }
}

/// Nominal predicate inclusion: the nominal's own atoms (a newtype member read through its erased base, as the
/// runtime test sees it), plus plain vectors that may hold its header (forgeries).
pub fn xa_mty_nom_may_p(nm: Val, m: Val, cls: Val, cx: Val) -> Val {
    al_or(
        (if (cls == "VEC") { xa_mty_vec_sym_p(m, xa_mty_hdr_kind(nm, cx), cx) } else { None }),
        || if al_truthy(&(xa_mty_rt_nom_p(m, nm, nth(1, cx)))) {
            (if (cls == "S") { true } else { xa_mty_pfx_p(cls, "D:") })
        } else {
            None
        }
    )
}

/// Predicate inclusion for a base-type string member `tm` of a pattern type.
pub fn xa_mty_str_may_p(tm: Val, m: Val, cls: Val, cx: Val) -> Val {
    if al_truthy(&(xa_nt_code_p(tm))) {
        xa_mty_nt_may_p(xa_nt_code_name(tm), m, cls, cx)
    } else if al_truthy(&(xa_str_in(tm, "i64", "fixnum"))) {
        (cls == "FIX")
    } else if al_truthy(&(xa_str_in(tm, "int", "integer"))) {
        xa_str_in(cls, "FIX", "BIG")
    } else if al_truthy(&(xa_str_in(tm, "num", "number"))) {
        xa_str_in(cls, "FIX", "BIG", "F64")
    } else if (tm == "f64") {
        (cls == "F64")
    } else if (tm == "str") {
        (cls == "STR")
    } else if (tm == "sym") {
        if (cls == "SYM") {
            true
        } else {
            (if (cls == "T") { true } else { xa_mty_pfx_p(cls, "SYM:") })
        }
    } else if al_truthy(&(xa_sym_lit_p(tm))) {
        ((cls == "SYM") || (cls == concat("SYM:", xa_sym_lit_name(tm))))
    } else if (tm == "bool") {
        xa_str_in(cls, "T", "NIL")
    } else if (tm == "nil") {
        (cls == "NIL")
    } else if (tm == "list") {
        xa_str_in(cls, "NIL", "PAIR")
    } else if (tm == "pair") {
        (cls == "PAIR")
    } else if al_truthy(&(xa_str_in(tm, "vec", "tuple"))) {
        xa_mty_vecp_cls_p(cls)
    } else if (tm == "pvec") {
        (cls == "PVEC")
    } else if (tm == "map") {
        xa_str_in(cls, "MAP", "R")
    } else if al_truthy(&(xa_typ_is_struct_p(tm))) {
        xa_mty_nom_may_p((&tm[7..tm.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */), m, cls, cx)
    } else {
        (cls == concat("K:", tm))
    }
}

/// True when a record type member `tm` and a record member `m` are provably disjoint: a closed side lacks a key the
/// other requires, or a shared key carries two different singleton symbol types.
pub fn xa_mty_recs_disjoint_p(tm: Val, m: Val, cx: Val) -> Val {
    let a = xa_gtrec_flat(tm, nth(0, cx));
    let b = xa_gtrec_flat(m, nth(0, cx));
    al_or(
        xa_mty_lacks_req_p(xa_gtrec_f_fields(a), b),
        || al_or(
            xa_mty_lacks_req_p(xa_gtrec_f_fields(b), a),
            || xa_mty_sing_clash_p(xa_gtrec_f_fields(a), xa_gtrec_f_fields(b), nth(0, cx))
        )
    )
}

/// True when closed record view `fv` lacks a key that field list `fs` requires.
pub fn xa_mty_lacks_req_p(fs: Val, fv: Val) -> Val {
    if al_truthy(&(xa_gtrec_f_open(fv))) {
        None
    } else if fs.is_none() {
        None
    } else if (al_truthy(&(nth(1, head(fs)))) &&
        (xa_air_opt_bw_head_group(xa_gtrec_f_fields(fv), head(head(fs)))).is_none()) {
        true
    } else {
        xa_mty_lacks_req_p(tail(fs), fv)
    }
}

/// True when some key of `as` and `bs` has two different singleton symbol types.
pub fn xa_mty_sing_clash_p(as_: Val, bs: Val, subst: Val) -> Val {
    if as_.is_none() {
        None
    } else {
        let f = head(as_);
        let g = xa_air_opt_bw_head_group(bs, head(f));
        let x = xa_gtyp_deref(nth(2, f), subst);
        let y = (if g.is_none() { None } else { xa_gtyp_deref(nth(2, g), subst) });
        if (al_truthy(&(xa_sym_lit_p(x))) && al_truthy(&(xa_sym_lit_p(y))) && (!(x == y))) {
            true
        } else {
            xa_mty_sing_clash_p(tail(as_), bs, subst)
        }
    }
}

/// Predicate inclusion for one member `tm` of a pattern type against atom `(m . cls)`.
pub fn xa_mty_tm_may_p(tm: Val, m: Val, cls: Val, cx: Val) -> Val {
    if al_truthy(&(xa_trdyn_mty_opaque_p(tm, m))) {
        xa_mty_err(cx, concat("dyn values are opaque; call a trait method of ", xa_trdyn_mty_trait(m)))
    } else if tm.is_none() {
        true
    } else if (cls == "ANY") {
        true
    } else if stringp(tm) {
        xa_mty_str_may_p(tm, m, cls, cx)
    } else if (pairp(tm) && (head(tm) == "g")) {
        let nm = nth(1, tm);
        if al_truthy(&(xa_gtrec_name_p(nm))) {
            ((cls == "MAP") || ((cls == "R") && (xa_mty_recs_disjoint_p(tm, m, cx)).is_none()))
        } else if (nm == "list") {
            xa_str_in(cls, "NIL", "PAIR")
        } else if (nm == "pair") {
            (cls == "PAIR")
        } else if al_truthy(&(xa_str_in(nm, "vec", "tuple"))) {
            xa_mty_vecp_cls_p(cls)
        } else if (nm == "pvec") {
            (cls == "PVEC")
        } else if (nm == "map") {
            xa_str_in(cls, "MAP", "R")
        } else if al_truthy(&(xa_str_in(nm, "pid", "future"))) {
            (cls == concat("K:", nm))
        } else if (!((xa_nt_rep(nm, nth(1, cx))).is_none())) {
            xa_mty_nt_may_p(nm, m, cls, cx)
        } else {
            xa_mty_nom_may_p(nm, m, cls, cx)
        }
    } else if (pairp(tm) && (head(tm) == "vn")) {
        if (nth(1, tm) == "vec") {
            xa_mty_vecp_cls_p(cls)
        } else {
            (cls == concat("K:", nth(1, tm)))
        }
    } else if (pairp(tm) && (head(tm) == "fn")) {
        (cls == "K:fn")
    } else {
        true
    }
}

/// True when every value of atom `(m . cls)` passes member `tm`'s test and is a value of `tm` (`ex`: `t` exact,
/// `nil` non-refined inexact, `'ref` refined alias or inline refinement). Exactness never covers a newtype member,
/// and a refined pattern whose predicate was erased never covers any atom.
pub fn xa_mty_tm_covers_p(tm: Val, m: Val, cls: Val, ex: Val, cx: Val) -> Val {
    if al_eq(ex, sym("ref")) {
        None
    } else if tm.is_none() {
        true
    } else if (cls == "ANY") {
        None
    } else if (xa_mty_tm_may_p(tm, m, cls, cx)).is_none() {
        None
    } else if (cls == "R") {
        xa_mty_sub_p(m, tm, cx)
    } else if ((cls == "SYM") && al_truthy(&(xa_sym_lit_p(tm)))) {
        None
    } else if ((cls == "VEC") && (!xa_mty_nom(tm).is_none())) {
        None
    } else if ((cls == "MAP") && pairp(tm) && (head(tm) == "g") && al_truthy(&(xa_gtrec_name_p(nth(1, tm))))) {
        None
    } else {
        if (al_eq(ex, true) && (xa_mty_nt_member_p(m, nth(1, cx))).is_none()) {
            true
        } else {
            xa_mty_sub_p(m, tm, cx)
        }
    }
}

/// True when some member of `tms` satisfies `xa-mty-tm-may-p`.
pub fn xa_mty_tms_may_p(tms: Val, m: Val, cls: Val, cx: Val) -> Val {
    if tms.is_none() {
        None
    } else if al_truthy(&(xa_mty_tm_may_p(head(tms), m, cls, cx))) {
        true
    } else {
        xa_mty_tms_may_p(tail(tms), m, cls, cx)
    }
}

/// True when some member of `tms` covers the atom.
pub fn xa_mty_tms_covers_p(tms: Val, m: Val, cls: Val, ex: Val, cx: Val) -> Val {
    if tms.is_none() {
        None
    } else if al_truthy(&(xa_mty_tm_covers_p(head(tms), m, cls, ex, cx))) {
        true
    } else {
        xa_mty_tms_covers_p(tail(tms), m, cls, ex, cx)
    }
}

/// `(members . exactness)` of a raw pattern type (`'ref` when refined, else `t`/`nil`).
pub fn xa_mty_ty_info(rawt: Val, cx: Val) -> Val {
    let tr = xa_mty_ty_term(rawt, cx);
    cons(
        xa_mty_members(head(tr), nth(0, cx)),
        (if al_truthy(&(tail(tr))) { sym("ref") } else { xa_mty_exact_p(head(tr), None, cx) })
    )
}

/// True when a record pattern summary (fields `fs`, closed flag) can never match record member `m`.
pub fn xa_mty_pat_rec_disjoint_p(closed: Val, fs: Val, m: Val, cx: Val) -> Val {
    let fv = xa_gtrec_flat(m, nth(0, cx));
    al_or(
        (if al_truthy(&(closed)) { xa_mty_omits_req_p(xa_gtrec_f_fields(fv), fs) } else { None }),
        || xa_mty_pat_key_clash_p(fs, fv, cx)
    )
}

/// True when a closed pattern's field summaries `fs` omit a required key of record fields `rfs`.
pub fn xa_mty_omits_req_p(rfs: Val, fs: Val) -> Val {
    if rfs.is_none() {
        None
    } else if (al_truthy(&(nth(1, head(rfs)))) && (assoc(head(head(rfs)), fs)).is_none()) {
        true
    } else {
        xa_mty_omits_req_p(tail(rfs), fs)
    }
}

/// True when a required pattern key is missing from a closed record, or a singleton literal sub-pattern meets a
/// different singleton field type.
pub fn xa_mty_pat_key_clash_p(fs: Val, fv: Val, cx: Val) -> Val {
    if fs.is_none() {
        None
    } else {
        let pf = head(fs);
        let rf = xa_air_opt_bw_head_group(xa_gtrec_f_fields(fv), head(pf));
        let sub = nth(2, pf);
        let ft = (if rf.is_none() { None } else { xa_gtyp_deref(nth(2, rf), nth(0, cx)) });
        if (rf.is_none() && xa_gtrec_f_open(fv).is_none() && (nth(1, pf) == "req")) {
            true
        } else if ((head(sub) == "sym") &&
            al_truthy(&(xa_sym_lit_p(ft))) &&
            (!(ft == concat("sym:", nth(1, sub))))) {
            true
        } else {
            xa_mty_pat_key_clash_p(tail(fs), fv, cx)
        }
    }
}

/// Raises a checker diagnostic in the current function.
pub fn xa_mty_err(cx: Val, msg: Val) -> Val {
    panic!("{}", concat("Type error in ", concat(nth(4, cx), concat(": ", msg))));
}

/// Display of a raw pattern type (a refined alias shows its own name).
pub fn xa_mty_raw_disp(rawt: Val) -> Val {
    if ((xa_mpat_hn(rawt) == "__xa_refined") && pairp(tail(tail(rawt))) && stringp(nth(2, rawt))) {
        nth(2, rawt)
    } else {
        format_sexp(rawt)
    }
}

/// Display of a checker type term.
pub fn xa_mty_fmt(t0: Val, cx: Val) -> Val {
    if t0.is_none() {
        "any"
    } else {
        xa_gtyp_fmt_eval(t0, nth(0, cx), None)
    }
}

/// Predicate inclusion for a literal pattern of kind `k`.
pub fn xa_mty_lit_may_p(k: Val, cls: Val) -> Val {
    if (k == "str") {
        (cls == "STR")
    } else if (k == "fix") {
        (cls == "FIX")
    } else if (k == "big") {
        (cls == "BIG")
    } else if (k == "f64") {
        (cls == "F64")
    } else if (k == "vec") {
        xa_mty_vecp_cls_p(cls)
    } else {
        true
    }
}

/// True when some summary of `ss` may match the atom.
pub fn xa_mty_sums_may_p(ss: Val, m: Val, cls: Val, cx: Val) -> Val {
    if ss.is_none() {
        None
    } else if al_truthy(&(xa_mty_sum_may_p(head(ss), m, cls, cx))) {
        true
    } else {
        xa_mty_sums_may_p(tail(ss), m, cls, cx)
    }
}

/// True when a value of atom `(m . cls)` may match an arm with summary `s`.
pub fn xa_mty_sum_may_p(s: Val, m: Val, cls: Val, cx: Val) -> Val {
    let k = head(s);
    if (k == "or") {
        xa_mty_sums_may_p(nth(1, s), m, cls, cx)
    } else if (k == "w") {
        true
    } else if (cls == "ANY") {
        true
    } else if (k == "nil") {
        (cls == "NIL")
    } else if (k == "t") {
        (cls == "T")
    } else if (k == "sym") {
        ((cls == "SYM") || (cls == concat("SYM:", nth(1, s))))
    } else if (k == "lit") {
        xa_mty_lit_may_p(nth(1, s), cls)
    } else if (k == "pair") {
        (cls == "PAIR")
    } else if (k == "vec") {
        xa_mty_vecp_cls_p(cls)
    } else if (k == "ty") {
        xa_mty_tms_may_p(head(xa_mty_ty_info(nth(1, s), cx)), m, cls, cx)
    } else if (k == "rec") {
        (
            (cls == "MAP") ||
            ((cls == "R") && (xa_mty_pat_rec_disjoint_p(nth(1, s), nth(2, s), m, cx)).is_none())
        )
    } else if (k == "var") {
        al_or(
            (if (cls == "VEC") { xa_mty_vec_sym_p(m, "D", cx) } else { None }),
            || if (cls == concat("D:", nth(2, s))) {
                xa_mty_rt_nom_p(m, nth(1, s), nth(1, cx))
            } else {
                None
            }
        )
    } else if (k == "struct") {
        al_or(
            (if (cls == "VEC") { xa_mty_vec_sym_p(m, "S", cx) } else { None }),
            || (if (cls == "S") { xa_mty_rt_nom_p(m, nth(1, s), nth(1, cx)) } else { None })
        )
    } else {
        true
    }
}

/// True when some summary of `ss` covers the atom.
pub fn xa_mty_sums_covers_p(ss: Val, m: Val, cls: Val, cx: Val) -> Val {
    if ss.is_none() {
        None
    } else if al_truthy(&(xa_mty_sum_covers_p(head(ss), m, cls, cx))) {
        true
    } else {
        xa_mty_sums_covers_p(tail(ss), m, cls, cx)
    }
}

/// True when every value of atom `(m . cls)` matches an (unguarded) arm with summary `s`.
pub fn xa_mty_sum_covers_p(s: Val, m: Val, cls: Val, cx: Val) -> Val {
    let k = head(s);
    if (k == "or") {
        xa_mty_sums_covers_p(nth(1, s), m, cls, cx)
    } else if (k == "w") {
        true
    } else if (k == "nil") {
        (cls == "NIL")
    } else if (k == "t") {
        (cls == "T")
    } else if (k == "sym") {
        (cls == concat("SYM:", nth(1, s)))
    } else if (k == "pair") {
        (if al_truthy(&(nth(1, s))) { (cls == "PAIR") } else { None })
    } else if (k == "ty") {
        if al_truthy(&(nth(2, s))) {
            {
                let ti = xa_mty_ty_info(nth(1, s), cx);
                xa_mty_tms_covers_p(head(ti), m, cls, tail(ti), cx)
            }
        } else {
            None
        }
    } else if (k == "rec") {
        xa_mty_rec_covers_p(nth(1, s), nth(2, s), m, cls, cx)
    } else if (k == "var") {
        if al_truthy(&(nth(3, s))) {
            ((cls == concat("D:", nth(2, s))) && (xa_mty_nom(m) == nth(1, s)))
        } else {
            None
        }
    } else if (k == "struct") {
        (if al_truthy(&(nth(2, s))) { ((cls == "S") && (xa_mty_nom(m) == nth(1, s))) } else { None })
    } else {
        None
    }
}

/// True when a record field sub-pattern summary accepts every value of field type `ft`.
pub fn xa_mty_sub_ok_p(sub: Val, ft: Val, cx: Val) -> Val {
    let d = xa_gtyp_deref(ft, nth(0, cx));
    if (head(sub) == "w") {
        true
    } else if (head(sub) == "sym") {
        (d == concat("sym:", nth(1, sub)))
    } else if (head(sub) == "nil") {
        (d == "nil")
    } else if (head(sub) == "rec") {
        if al_truthy(&(xa_gtrec_term_p(d))) {
            xa_mty_rec_covers_p(nth(1, sub), nth(2, sub), d, "R", cx)
        } else {
            None
        }
    } else if (head(sub) == "ty") {
        (if al_truthy(&(nth(2, sub))) { xa_mty_ty_covers_all_p(nth(1, sub), d, cx) } else { None })
    } else {
        None
    }
}

/// True when type pattern `rawt` covers every atom of type `d` (a nested type pattern on a record field).
pub fn xa_mty_ty_covers_all_p(rawt: Val, d: Val, cx: Val) -> Val {
    let ti = xa_mty_ty_info(rawt, cx);
    let ms = xa_mty_members(d, nth(0, cx));
    xa_mty_covers_atoms_p(xa_mty_atoms(ms, 0, nth(1, cx), None), ms, head(ti), tail(ti), cx)
}

/// True when every atom is covered by some member of `tms`.
pub fn xa_mty_covers_atoms_p(atoms: Val, ms: Val, tms: Val, ex: Val, cx: Val) -> Val {
    if atoms.is_none() {
        true
    } else if al_truthy(&(xa_mty_tms_covers_p(tms, nth(head(head(atoms)), ms), tail(head(atoms)), ex, cx))) {
        xa_mty_covers_atoms_p(tail(atoms), ms, tms, ex, cx)
    } else {
        None
    }
}

/// True when every pattern field summary matches every value of record view `fv`.
pub fn xa_mty_rec_fields_ok_p(fs: Val, fv: Val, cx: Val) -> Val {
    if fs.is_none() {
        true
    } else {
        let pf = head(fs);
        let mode = nth(1, pf);
        let rf = xa_air_opt_bw_head_group(xa_gtrec_f_fields(fv), head(pf));
        let ok = (if rf.is_none() { (
            (mode == "dflt") ||
            (
                (mode == "opt") &&
                ((head(nth(2, pf)) == "w") || ((head(nth(2, pf)) == "nil") && xa_gtrec_f_open(fv).is_none()))
            )
        ) } else { (if al_truthy(&(nth(1, rf))) { xa_mty_sub_ok_p(nth(2, pf), nth(2, rf), cx) } else { (if (mode == "req") { None } else { (if (mode == "dflt") { true } else { ((head(nth(2, pf)) == "w") && true) }) }) }) });
        (if al_truthy(&(ok)) { xa_mty_rec_fields_ok_p(tail(fs), fv, cx) } else { None })
    }
}

/// True when every key of record fields `rfs` is listed in pattern fields `fs`.
pub fn xa_mty_all_listed_p(rfs: Val, fs: Val) -> Val {
    if rfs.is_none() {
        true
    } else if (assoc(head(head(rfs)), fs)).is_none() {
        None
    } else {
        xa_mty_all_listed_p(tail(rfs), fs)
    }
}

/// Record pattern coverage: a closed pattern listing every key of a closed record, or an open pattern listing only
/// keys the record declares, with irrefutable (or the field's singleton) sub-patterns; `(record &open)` covers maps.
pub fn xa_mty_rec_covers_p(closed: Val, fs: Val, m: Val, cls: Val, cx: Val) -> Val {
    if (cls == "MAP") {
        ((!al_truthy(&(closed))) && fs.is_none())
    } else if (cls == "R") {
        let fv = xa_gtrec_flat(m, nth(0, cx));
        if al_truthy(&(if (!al_truthy(&(closed))) {
                true
            } else {
                if xa_gtrec_f_open(fv).is_none() {
                    xa_mty_all_listed_p(xa_gtrec_f_fields(fv), fs)
                } else {
                    None
                }
            })) {
            xa_mty_rec_fields_ok_p(fs, fv, cx)
        } else {
            None
        }
    } else {
        None
    }
}

/// Atoms of `atoms` not covered by any summary of `sums`.
pub fn xa_mty_uncovered(atoms: Val, sums: Val, ms: Val, cx: Val, acc: Val) -> Val {
    if atoms.is_none() {
        reverse(acc)
    } else {
        let a = head(atoms);
        xa_mty_uncovered(tail(atoms), sums, ms, cx, if al_truthy(&(xa_mty_sums_covers_p(sums, nth(head(a), ms), tail(a), cx))) {
            acc
        } else {
            cons(a, acc)
        })
    }
}

/// True when summary `s` may match some atom of `atoms`.
pub fn xa_mty_any_may_p(s: Val, atoms: Val, ms: Val, cx: Val) -> Val {
    if atoms.is_none() {
        None
    } else if al_truthy(&(xa_mty_sum_may_p(s, nth(head(head(atoms)), ms), tail(head(atoms)), cx))) {
        true
    } else {
        xa_mty_any_may_p(s, tail(atoms), ms, cx)
    }
}

/// Display of an atom for the exhaustiveness diagnostic.
pub fn xa_mty_atom_disp(a: Val, ms: Val, cx: Val) -> Val {
    let cls = tail(a);
    let m = nth(head(a), ms);
    if (cls == "FIX") {
        "i64"
    } else if (cls == "BIG") {
        "int outside i64"
    } else if (cls == "F64") {
        "f64"
    } else if (cls == "STR") {
        "str"
    } else if (cls == "SYM") {
        "sym"
    } else if (cls == "T") {
        "t"
    } else if (cls == "NIL") {
        "nil"
    } else if (cls == "PAIR") {
        "non-empty list"
    } else if al_truthy(&(xa_mty_pfx_p(cls, "SYM:"))) {
        concat("'", (&cls[4..cls.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else if al_truthy(&(xa_mty_pfx_p(cls, "D:"))) {
        concat("variant ", concat((&cls[2..cls.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */), concat(" of ", xa_mty_fmt(m, cx))))
    } else {
        xa_mty_fmt(m, cx)
    }
}

/// Admissibility (rule 2) of a top-level type pattern against the residual atoms.
pub fn xa_mty_chk_admissible(s: Val, res: Val, ms: Val, st: Val, cx: Val) -> Val {
    let tr = xa_mty_ty_term(nth(1, s), cx);
    let tms = xa_mty_members(head(tr), nth(0, cx));
    let ex = (if al_truthy(&(tail(tr))) { sym("ref") } else { xa_mty_exact_p(head(tr), None, cx) });
    xa_mty_adm_loop(res, tms, head(tr), ex, nth(1, s), ms, st, cx)
}

/// Walks the residual atoms for `xa-mty-chk-admissible`; an exact pattern decides every member but a newtype one,
/// whose erased values pass the test without being values of the pattern type, and a forgery of a nominal member of
/// the pattern (`xa-mty-tms-forge-p`).
pub fn xa_mty_adm_loop(res: Val, tms: Val, term: Val, ex: Val, rawt: Val, ms: Val, st: Val, cx: Val) -> Val {
    if res.is_none() {
        true
    } else {
        let a = head(res);
        let m = nth(head(a), ms);
        let cls = tail(a);
        if al_truthy(&(xa_mty_adm_bad_p(m, cls, tms, term, ex, cx))) {
            xa_mty_err(cx, concat("type pattern ", concat(xa_mty_raw_disp(rawt), concat(" cannot be decided against ", concat(xa_mty_fmt(st, cx), concat(": ", concat(xa_mty_fmt(m, cx), concat(" passes the same runtime test", xa_mty_adm_hint(m, al_or(xa_mty_nt_member_p(m, nth(1, cx)), || xa_mty_nt_tms_may_p(tms, m, cls, cx)), cx)))))))))
        } else {
            xa_mty_adm_loop(tail(res), tms, term, ex, rawt, ms, st, cx)
        }
    }
}

/// True when atom `(m . cls)` passes the test of pattern members `tms` (of type `term`, exact when `ex` is `t`,
/// refined when `ex` is `'ref`) without being a value of it: an erased refined pattern never decides any passing atom.
pub fn xa_mty_adm_bad_p(m: Val, cls: Val, tms: Val, term: Val, ex: Val, cx: Val) -> Val {
    if al_truthy(&(xa_mty_tms_may_p(tms, m, cls, cx))) {
        if (al_eq(ex, sym("ref")) || (cls == "ANY") || (xa_mty_sub_p(m, term, cx)).is_none()) {
            if (!(al_eq(ex, true))) {
                true
            } else {
                al_or(xa_mty_nt_member_p(m, nth(1, cx)), || xa_mty_tms_forge_p(tms, m, cls, cx))
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// True when atom `(m . cls)` passes the test of a struct or ADT member of pattern members `tms` as a forgery of it
/// (`xa-mty-forge-p`, every variant of an ADT considered), which no exactness of the pattern decides, or the test of a
/// record member holding such a field (`xa-mty-rec-fld-bad-p`).
pub fn xa_mty_tms_forge_p(tms: Val, m: Val, cls: Val, cx: Val) -> Val {
    if tms.is_none() {
        None
    } else if al_truthy(&(xa_mty_tm_forge_p(head(tms), m, cls, cx))) {
        true
    } else {
        xa_mty_tms_forge_p(tail(tms), m, cls, cx)
    }
}

/// `xa-mty-tms-forge-p` for one pattern member `tm` whose test the atom may pass: a nominal (no newtype), or a record.
pub fn xa_mty_tm_forge_p(tm: Val, m: Val, cls: Val, cx: Val) -> Val {
    let nm = xa_mty_nom(tm);
    if al_truthy(&(xa_mty_nt_member_p(tm, nth(1, cx)))) {
        None
    } else if (xa_mty_tm_may_p(tm, m, cls, cx)).is_none() {
        None
    } else if (!nm.is_none()) {
        xa_mty_forge_p(nm, None, m, cls, cx)
    } else if (pairp(tm) && (head(tm) == "g") && al_truthy(&(xa_gtrec_name_p(nth(1, tm))))) {
        xa_mty_rec_fld_bad_p(tm, m, cx)
    } else {
        None
    }
}

/// True when the record type pattern member `tm` (exact, so every field type is) would read a field of member `m` its
/// test does not decide: the field's type is not admissible (`xa-mty-adm-bad-p`) against the type `m` gives the key
/// (`xa-mty-key-type`), so `(: r (record (:d DO)))` cannot read a forging `(tuple i64 UserId)`, a type parameter or a
/// newtype over `DO` under `:d` as a `DO`, exactly as `(record (:d (: d DO)))` cannot.
pub fn xa_mty_rec_fld_bad_p(tm: Val, m: Val, cx: Val) -> Val {
    xa_mty_rec_fld_loop(xa_gtrec_f_fields(xa_gtrec_flat(tm, nth(0, cx))), m, cx)
}

/// Worker of `xa-mty-rec-fld-bad-p` over the pattern's fields `(key required type)`.
pub fn xa_mty_rec_fld_loop(fs: Val, m: Val, cx: Val) -> Val {
    if fs.is_none() {
        None
    } else if al_truthy(&({
        let kt = xa_mty_key_type(m, head(head(fs)), cx);
        if (!(al_eq(kt, sym("none")))) {
            xa_mty_type_adm_bad_p(nth(2, head(fs)), kt, cx)
        } else {
            None
        }
    })) {
        true
    } else {
        xa_mty_rec_fld_loop(tail(fs), m, cx)
    }
}

/// Value type member `m` gives key `k` under a record test: a record's declared field type (`'none` when a closed one
/// lacks the key or `m` is a length-indexed vector, never a map), a typed map's value type, a rigid member itself, and
/// for a key an open record does not declare a rigid unknown (its value may be anything, as `xa-mty-open-field` has
/// it, never a gradual `any`), else `any`.
pub fn xa_mty_key_type(m: Val, k: Val, cx: Val) -> Val {
    if m.is_none() {
        None
    } else if (pairp(m) && (head(m) == "g") && al_truthy(&(xa_gtrec_name_p(nth(1, m))))) {
        let fv = xa_gtrec_flat(m, nth(0, cx));
        let rf = xa_air_opt_bw_head_group(xa_gtrec_f_fields(fv), k);
        if (!rf.is_none()) {
            nth(2, rf)
        } else if al_truthy(&(xa_gtrec_f_open(fv))) {
            vec!["tp", "__xa_open_key"]
        } else {
            sym("none")
        }
    } else if (pairp(m) &&
        al_truthy(&(xa_str_in(head(m), "g", "m"))) &&
        (nth(1, m) == "map") &&
        pairp(tail(nth(2, m)))) {
        if (xa_gtyp_deref(nth(1, nth(2, m)), nth(0, cx)) == "__het__") {
            None
        } else {
            nth(1, nth(2, m))
        }
    } else if (pairp(m) && (head(m) == "vn")) {
        sym("none")
    } else if al_truthy(&(xa_mty_rigid_p(m))) {
        m
    } else {
        None
    }
}

/// True when pattern type `tk` is not admissible against some atom of type `kt` (`xa-mty-adm-bad-p`).
pub fn xa_mty_type_adm_bad_p(tk: Val, kt: Val, cx: Val) -> Val {
    let ms = xa_mty_members(kt, nth(0, cx));
    xa_mty_atoms_adm_bad_p(xa_mty_atoms(ms, 0, nth(1, cx), None), ms, xa_mty_members(tk, nth(0, cx)), tk, xa_mty_exact_p(tk, None, cx), cx)
}

/// Worker of `xa-mty-type-adm-bad-p` over the atoms of `ms`.
pub fn xa_mty_atoms_adm_bad_p(atoms: Val, ms: Val, tms: Val, tk: Val, ex: Val, cx: Val) -> Val {
    if atoms.is_none() {
        None
    } else if al_truthy(&(xa_mty_adm_bad_p(nth(head(head(atoms)), ms), tail(head(atoms)), tms, tk, ex, cx))) {
        true
    } else {
        xa_mty_atoms_adm_bad_p(tail(atoms), ms, tms, tk, ex, cx)
    }
}

/// Advice closing an admissibility diagnostic for member `m`: a newtype on either side (`nt`) shares its base's
/// representation, so no runtime test separates them; a type parameter or a length-indexed vector may hold any
/// representation (`xa-mty-rigid-p`); an `any` value may be a vector forging the header; otherwise an earlier arm or an
/// element test does.
pub fn xa_mty_adm_hint(m: Val, nt: Val, cx: Val) -> Val {
    if al_truthy(&(nt)) {
        " (a newtype is erased to its base representation, so no runtime test tells them apart)"
    } else if al_truthy(&(xa_mty_rigid_p(m))) {
        " (its values may have any representation, so no runtime test tells them apart)"
    } else if (m.is_none() || (m == "__unk__")) {
        " (an any value may be a vector forging its header, so no runtime test decides it; give the value a precise type)"
    } else {
        concat(" (match ", concat(xa_mty_fmt(m, cx), " first or test the elements)"))
    }
}

/// True when a newtype member of pattern members `tms` may accept atom `(m . cls)`.
pub fn xa_mty_nt_tms_may_p(tms: Val, m: Val, cls: Val, cx: Val) -> Val {
    if tms.is_none() {
        None
    } else if (al_truthy(&(xa_mty_nt_member_p(head(tms), nth(1, cx)))) &&
        al_truthy(&(xa_mty_tm_may_p(head(tms), m, cls, cx)))) {
        true
    } else {
        xa_mty_nt_tms_may_p(tail(tms), m, cls, cx)
    }
}

/// Admissibility of a struct, variant or record arm (summary `s`, an `or` of them included) against the residual atoms
/// `res`: a newtype member over that nominal (`(or P2 Pt)` for `(Pt a b)`, `(or Sh Shape)` for `(Circle r)`), or over a
/// map, record or unknown base for a record arm (`(or FakeRec (record (:f Port)))`), passes the arm's test exactly as
/// the base's own values do, so the arm could neither tell them apart nor keep its identity; a plain vector or an
/// unknown value forging the nominal's header is refused as a type pattern of that nominal is (`xa-mty-nom-forge-p`).
pub fn xa_mty_chk_nom_adm(s: Val, pat: Val, res: Val, ms: Val, st: Val, cx: Val) -> Val {
    let a = xa_mty_nom_nt_hit(vec![s], res, ms, cx);
    if a.is_none() {
        true
    } else {
        let m = nth(head(a), ms);
        xa_mty_err(cx, concat("pattern ", concat(format_sexp(pat), concat(" cannot be decided against ", concat(xa_mty_fmt(st, cx), concat(": ", concat(xa_mty_fmt(m, cx), concat(" passes the same runtime test", xa_mty_adm_hint(m, xa_mty_nt_member_p(m, nth(1, cx)), cx)))))))))
    }
}

/// First residual atom a struct, variant or record summary on the worklist `stk` (an `or` spread) cannot decide (a
/// newtype member matching through its erased base, or a forgery), else nil; an atom, so an `any` member is a hit too.
pub fn xa_mty_nom_nt_hit(stk: Val, res: Val, ms: Val, cx: Val) -> Val {
    if stk.is_none() {
        None
    } else if ((head(head(stk)) == "or") && pairp(nth(1, head(stk)))) {
        xa_mty_nom_nt_hit(xa_append_fast(nth(1, head(stk)), tail(stk)), res, ms, cx)
    } else if al_truthy(&(xa_str_in(head(head(stk)), "struct", "var", "rec"))) {
        let a = if (head(head(stk)) == "rec") {
            xa_mty_rec_nt_atom(head(stk), res, ms, cx)
        } else {
            xa_mty_nom_nt_atom(head(stk), res, ms, cx)
        };
        if a.is_none() {
            xa_mty_nom_nt_hit(tail(stk), res, ms, cx)
        } else {
            a
        }
    } else {
        xa_mty_nom_nt_hit(tail(stk), res, ms, cx)
    }
}

/// First atom of `res` with a newtype member that record summary `s` may match (its erased base is a map, a record or
/// unknown, `xa-mty-nt-classes`), else nil.
pub fn xa_mty_rec_nt_atom(s: Val, res: Val, ms: Val, cx: Val) -> Val {
    if res.is_none() {
        None
    } else {
        let m = nth(head(head(res)), ms);
        if (al_truthy(&(xa_mty_nt_member_p(m, nth(1, cx)))) &&
            al_truthy(&(xa_mty_sum_may_p(s, m, tail(head(res)), cx)))) {
            head(res)
        } else {
            xa_mty_rec_nt_atom(s, tail(res), ms, cx)
        }
    }
}

/// First atom of `res` that struct or variant summary `s` cannot decide: a newtype member whose erased base is the
/// nominal of `s` at the atom class `s` tests (`"S"`, or `"D:<variant>"`) or is unknown (an `"ANY"` atom: a parametric
/// base, a generic newtype over `(? (D a))` included), or a forgery of the nominal (`xa-mty-nom-forge-p`), else nil.
pub fn xa_mty_nom_nt_atom(s: Val, res: Val, ms: Val, cx: Val) -> Val {
    if res.is_none() {
        None
    } else {
        let m = nth(head(head(res)), ms);
        let cls = tail(head(res));
        if ((al_truthy(&(xa_mty_nt_member_p(m, nth(1, cx)))) &&
                ((cls == "ANY") ||
                    (al_truthy(&(xa_mty_rt_nom_p(m, nth(1, s), nth(1, cx)))) &&
                        al_truthy(&((if (head(s) == "var") { (cls == concat("D:", nth(2, s))) } else { (cls == "S") })))))) ||
            al_truthy(&(xa_mty_nom_forge_p(s, m, cls, cx)))) {
            head(res)
        } else {
            xa_mty_nom_nt_atom(s, tail(res), ms, cx)
        }
    }
}

/// True when atom `(m . cls)` may forge the nominal of struct or variant summary `s` (`xa-mty-forge-p`, for the
/// summary's own variant).
pub fn xa_mty_nom_forge_p(s: Val, m: Val, cls: Val, cx: Val) -> Val {
    xa_mty_forge_p(nth(1, s), (if (head(s) == "var") { nth(2, s) } else { None }), m, cls, cx)
}

/// True when atom `(m . cls)` may pass the header test of struct or ADT `nm` (of its variant `v`, of any variant when
/// `v` is nil) without being a value of it, so a pattern of `nm` would type what it reads as the declared fields: a
/// plain vector that may hold the header (`xa-mty-vec-sym-p`) when `nm` is inexact (parameterized, or holding a refined
/// newtype or an effect claim) or its slots do not soundly fill the fields (`xa-mty-vec-forge-bad-p`; the header test
/// checks the tag and the length, never a field, while no plain vector passes the test of a raw unboxed struct,
/// `xa-mty-raw-struct-p`), a value of a known type whose classes are unknown (`xa-mty-rigid-p`), or an `any` / `"__unk__"`
/// value when no unknown value may be cast to `nm` (`xa-gtyp-eff-cast-bad-p`), when `m` is `"__unk__"` on a boxed nominal,
/// or under `--strict-types` when a boxed nominal pattern would type a declared field (`xa-mty-payload-p`). Unboxed raw
/// structs are exempt for both `any` and `"__unk__"` because their module-qualified raw tag cannot be forged by a vector.
pub fn xa_mty_forge_p(nm: Val, v: Val, m: Val, cls: Val, cx: Val) -> Val {
    let nt = xa_mty_open_adt(concat("struct:", nm), cx);
    if (cls == "VEC") {
        if al_truthy(&(xa_mty_vec_sym_p(m, xa_mty_hdr_kind(nm, cx), cx))) {
            if (xa_mty_exact_p(nt, None, cx)).is_none() {
                true
            } else {
                if (xa_mty_raw_struct_p(nm, cx)).is_none() {
                    xa_mty_vec_forge_bad_p(nm, v, m, cx)
                } else {
                    None
                }
            }
        } else {
            None
        }
    } else if (cls == "ANY") {
        al_or(
            xa_mty_rigid_p(m),
            || if ((m == "__unk__") && (xa_mty_raw_struct_p(nm, cx)).is_none()) {
                true
            } else {
                al_or(
                    xa_gtyp_eff_cast_bad_p(nt, nth(0, cx)),
                    || if m.is_none() {
                        if (xa_mty_raw_struct_p(nm, cx)).is_none() {
                            if al_truthy(&(xa_gtyp_subst_strict_p(nth(0, cx)))) {
                                xa_mty_payload_p(nm, v, cx)
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                )
            }
        )
    } else {
        None
    }
}

/// True when a pattern of nominal `nm` types a declared field: its variant `v` has one (an unknown variant fails
/// closed), some variant has one when `v` is nil, the struct has one; an unknown nominal fails closed.
pub fn xa_mty_payload_p(nm: Val, v: Val, cx: Val) -> Val {
    let tm = xa_sb_get_val(concat(" ?typmeta:", nm), nth(1, cx));
    if pairp(tm).is_none() {
        true
    } else if al_truthy(&(nth(3, tm))) {
        xa_mty_vars_payload_p(nth(2, tm), v)
    } else {
        pairp(nth(2, tm))
    }
}

/// Worker of `xa-mty-payload-p` over an ADT's raw variants `(name T ...)` (a nullary one lists no type).
pub fn xa_mty_vars_payload_p(vs: Val, v: Val) -> Val {
    if vs.is_none() {
        (!v.is_none())
    } else if ((!v.is_none()) &&
        (!(string_downcase((if pairp(head(vs)) { head(head(vs)) } else { head(vs) }).to_string()) == v))) {
        xa_mty_vars_payload_p(tail(vs), v)
    } else if (pairp(head(vs)) && pairp(tail(head(vs)))) {
        true
    } else if v.is_none() {
        xa_mty_vars_payload_p(tail(vs), v)
    } else {
        None
    }
}

/// True when struct `nm` has the unboxed raw `f64` or `i64` representation codegen picks (a monomorphic struct of one to
/// six such fields, `xa-typ-all-f64-fields-p`, `xa-typ-all-i64-fields-p`), whose header test no plain vector passes.
pub fn xa_mty_raw_struct_p(nm: Val, cx: Val) -> Val {
    let rec = xa_sb_get_val(concat("struct:", nm), nth(1, cx));
    if pairp(rec) {
        if numberp(head(rec)) {
            if (head(rec) >= 0) {
                if (xa_typ_stypes_generic_p(concat("struct:", nm), nth(1, cx))).is_none() {
                    al_or(xa_typ_all_f64_fields_p(tail(rec)), || xa_typ_all_i64_fields_p(tail(rec)))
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

/// True for a member of a known type whose runtime classes are unknown (a rigid type parameter `("tp" a)`, a
/// length-indexed vector): unlike `any`, which casts gradually, its values are never values of a nominal, yet any of
/// them may pass the nominal's test (a type parameter may stand for a forging tuple, or for the nominal at other type
/// arguments). An unbound inference variable is gradual; applications, heterogeneous vectors and functions have
/// classes of their own (`xa-mty-classes`).
pub fn xa_mty_rigid_p(m: Val) -> Val {
    (pairp(m) && (!(al_truthy(&(xa_str_in(head(m), "uv", "g", "m", "h", "fn", "vn"))))))
}

/// True when vector member `m` may pass the header test of a variant `v` of the claim-free monomorphic nominal `nm` (of
/// every variant when `v` is nil, of the struct itself) holding slots that do not soundly fill the variant's declared
/// fields (`xa-mty-slots-ok-p`), which a pattern of it would read at their declared types; an unknown nominal fails
/// closed.
pub fn xa_mty_vec_forge_bad_p(nm: Val, v: Val, m: Val, cx: Val) -> Val {
    let tm = xa_sb_get_val(concat(" ?typmeta:", nm), nth(1, cx));
    if pairp(tm).is_none() {
        true
    } else if al_truthy(&(nth(3, tm))) {
        xa_mty_vars_bad_p(nth(2, tm), v, nth(1, tm), m, cx, None)
    } else {
        xa_mty_flds_bad_p(nth(2, tm), nth(1, tm), m, cx)
    }
}

/// Worker of `xa-mty-vec-forge-bad-p` over an ADT's raw variants `(name T ...)` (a nullary one lists no type); `hit`
/// records that variant `v` was met, so a variant missing from the declaration fails closed.
pub fn xa_mty_vars_bad_p(vs: Val, v: Val, tps: Val, m: Val, cx: Val, hit: Val) -> Val {
    if vs.is_none() {
        ((!v.is_none()) && hit.is_none())
    } else if (pairp(head(vs)) && (v.is_none() || (string_downcase(head(head(vs)).to_string()) == v))) {
        if al_truthy(&(xa_mty_flds_bad_p(tail(head(vs)), tps, m, cx))) {
            true
        } else {
            xa_mty_vars_bad_p(tail(vs), v, tps, m, cx, true)
        }
    } else {
        xa_mty_vars_bad_p(tail(vs), v, tps, m, cx, hit)
    }
}

/// True when vector member `m` may hold `n + 1` slots for the `n` raw field types `raws` (declared under parameters
/// `tps`, read as the claim tables read declarations) and its slots do not soundly fill them.
pub fn xa_mty_flds_bad_p(raws: Val, tps: Val, m: Val, cx: Val) -> Val {
    let ss = xa_mty_vec_slots(m, xa_list_len(raws), cx);
    if al_eq(ss, sym("none")) {
        None
    } else if al_eq(ss, sym("bad")) {
        true
    } else {
        (xa_mty_slots_ok_p(ss, xa_gtyp_raw_list(raws, xa_gtyp_claim_tmap(tps, None), nth(1, cx), None), cx)).is_none()
    }
}

/// Types of slots 1..`n` of a value of vector member `m` with the `n + 1` slots a header test for `n` fields requires:
/// a `(vec T)` repeats `T`, a tuple or a heterogeneous vector gives its own slots (an unknown one, and every slot of a
/// bare vector, is `any`); `'none` when no value of `m` has that length (a tuple of another arity), `'bad` for an erased
/// newtype, whose base slots are not read here.
pub fn xa_mty_vec_slots(m: Val, n: Val, cx: Val) -> Val {
    if al_truthy(&(xa_mty_nt_member_p(m, nth(1, cx)))) {
        sym("bad")
    } else if (pairp(m) &&
        al_truthy(&(xa_str_in(head(m), "g", "m"))) &&
        (nth(1, m) == "vec") &&
        pairp(nth(2, m))) {
        xa_mty_rep_n(head(nth(2, m)), n, None)
    } else if (pairp(m) &&
        al_truthy(&(xa_str_in(head(m), "g", "m"))) &&
        (nth(1, m) == "tuple") &&
        pairp(nth(2, m))) {
        if (xa_list_len(nth(2, m)) == (n + 1)) {
            tail(nth(2, m))
        } else {
            sym("none")
        }
    } else if (pairp(m) && (head(m) == "vn") && (nth(1, m) == "vec")) {
        let ln = xa_vlu_deref_len(nth(3, m), nth(0, cx));
        if (numberp(ln) && (!(ln == (n + 1)))) {
            sym("none")
        } else {
            xa_mty_rep_n(nth(2, m), n, None)
        }
    } else if (pairp(m) && (head(m) == "h")) {
        xa_mty_het_slots((if pairp(tail(tail(m))) { nth(2, m) } else { None }), 1, n, None)
    } else {
        xa_mty_rep_n(None, n, None)
    }
}

/// A list of `n` copies of `x`.
pub fn xa_mty_rep_n(x: Val, n: Val, acc: Val) -> Val {
    if (n > 0) {
        xa_mty_rep_n(x, (n - 1), cons(x, acc))
    } else {
        acc
    }
}

/// Slots `i`..`n` of heterogeneous slot types `ds` (`any` past its end).
pub fn xa_mty_het_slots(ds: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i > n) {
        reverse(acc)
    } else {
        xa_mty_het_slots(ds, (i + 1), n, cons(xa_nth_safe(i, ds), acc))
    }
}

/// True when slot types `ss` soundly fill field types `fs`, position by position (`xa-mty-slot-ok-p`).
pub fn xa_mty_slots_ok_p(ss: Val, fs: Val, cx: Val) -> Val {
    if (ss.is_none() || fs.is_none()) {
        true
    } else if al_truthy(&(xa_mty_slot_ok_p(head(ss), head(fs), cx))) {
        xa_mty_slots_ok_p(tail(ss), tail(fs), cx)
    } else {
        None
    }
}

/// True when every value of slot type `s` is a value of field type `f` (`xa-mty-sub-p`), or, outside `--strict-types`,
/// `s` is unknown or holds an `any` hole and unifies with `f` gradually (refused for a field making a claim, as an `any`
/// value cast to the nominal itself is).
pub fn xa_mty_slot_ok_p(s: Val, f: Val, cx: Val) -> Val {
    al_or(
        xa_mty_sub_p(s, f, cx),
        || if (xa_gtyp_subst_strict_p(nth(0, cx))).is_none() {
            if al_truthy(&(if (xa_gtyp_deref(s, nth(0, cx))).is_none() {
                    true
                } else {
                    xa_mty_holes_p(vec![s], nth(0, cx), 0)
                })) {
                (!((head(xa_gtyp_unify_one(s, f, nth(3, cx)))).is_none()))
            } else {
                None
            }
        } else {
            None
        }
    )
}

/// Record members of `ms`.
pub fn xa_mty_rec_members(ms: Val, acc: Val) -> Val {
    if ms.is_none() {
        reverse(acc)
    } else if (pairp(head(ms)) && (head(head(ms)) == "g") && al_truthy(&(xa_gtrec_name_p(nth(1, head(ms)))))) {
        xa_mty_rec_members(tail(ms), cons(head(ms), acc))
    } else {
        xa_mty_rec_members(tail(ms), acc)
    }
}

/// Record pattern rules (rule 5) against a scrutinee with exactly one record member `r`: unknown keys and
/// `:opt` on a required key.
pub fn xa_mty_chk_rec_single(fs: Val, r: Val, cx: Val) -> Val {
    if fs.is_none() {
        true
    } else {
        let pf = head(fs);
        let fv = xa_gtrec_flat(r, nth(0, cx));
        let rf = xa_air_opt_bw_head_group(xa_gtrec_f_fields(fv), head(pf));
        if (rf.is_none() && xa_gtrec_f_open(fv).is_none()) {
            xa_mty_err(cx, concat("record pattern key ", concat(head(pf), concat(" is not a key of ", xa_mty_fmt(r, cx)))))
        } else if ((!rf.is_none()) && al_truthy(&(nth(1, rf))) && (!(nth(1, pf) == "req"))) {
            xa_mty_err(cx, concat("key ", concat(head(pf), concat(" is required in ", concat(xa_mty_fmt(r, cx), "; drop :opt")))))
        } else {
            xa_mty_chk_rec_single(tail(fs), r, cx)
        }
    }
}

/// Rule 5 for a top-level record arm `i`.
pub fn xa_mty_chk_rec_arm(s: Val, pat: Val, i: Val, atoms: Val, ms: Val, st: Val, cx: Val) -> Val {
    let rms = xa_mty_rec_members(ms, None);
    if (pairp(rms) &&
        tail(rms).is_none() &&
        xa_mty_has_any_p(atoms).is_none() &&
        (xa_list_len(ms) == 1)) {
        xa_mty_chk_rec_single(nth(2, s), head(rms), cx)
    } else if (pairp(rms) && tail(rms).is_none()) {
        xa_mty_chk_rec_opt_only(nth(2, s), head(rms), cx)
    } else {
        true
    }
}

/// `:opt` on a key the single record member requires.
pub fn xa_mty_chk_rec_opt_only(fs: Val, r: Val, cx: Val) -> Val {
    if fs.is_none() {
        true
    } else {
        let pf = head(fs);
        let rf = xa_air_opt_bw_head_group(xa_gtrec_f_fields(xa_gtrec_flat(r, nth(0, cx))), head(pf));
        if ((!rf.is_none()) && al_truthy(&(nth(1, rf))) && (!(nth(1, pf) == "req"))) {
            xa_mty_err(cx, concat("key ", concat(head(pf), concat(" is required in ", concat(xa_mty_fmt(r, cx), "; drop :opt")))))
        } else {
            xa_mty_chk_rec_opt_only(tail(fs), r, cx)
        }
    }
}

/// Reachability (rule 8) and the never-matching arm diagnostic (rule 5).
pub fn xa_mty_chk_reach(s: Val, pat: Val, i: Val, res: Val, atoms: Val, ms: Val, st: Val, cx: Val) -> Val {
    if al_truthy(&(xa_mty_any_may_p(s, res, ms, cx))) {
        true
    } else if (xa_mty_any_may_p(s, atoms, ms, cx)).is_none() {
        xa_mty_err(cx, concat("match arm ", concat(i.to_string(), concat(" (", concat(format_sexp(pat), concat(") can never match ", xa_mty_fmt(st, cx)))))))
    } else {
        xa_mty_err(cx, concat("unreachable match arm ", concat(i.to_string(), concat(" (", concat(format_sexp(pat), "): every value it matches is matched by an earlier arm")))))
    }
}

/// Missing variants recorded by the expander's matrix for data type `d`, or `'all` when `d` has no entry.
pub fn xa_mty_info_missing(d: Val, info: Val) -> Val {
    if info.is_none() {
        sym("all")
    } else if (head(head(info)) == d) {
        nth(2, head(info))
    } else {
        xa_mty_info_missing(d, tail(info))
    }
}

/// True when an atom list holds a gradual `any` member (plain `any`, explicit `("ea")`, or an unbound inference
/// variable) rather than a rigid type parameter `("tp" ...)` or opaque `"__unk__"`.
pub fn xa_mty_gradual_any_p(atoms: Val, ms: Val) -> Val {
    if atoms.is_none() {
        None
    } else if ((tail(head(atoms)) == "ANY") &&
        al_truthy(&({
            let m = nth(head(head(atoms)), ms);
            (if m.is_none() { true } else { al_or(xa_gtyp_ea_p(m), || (pairp(m) && (head(m) == "uv"))) })
        }))) {
        true
    } else {
        xa_mty_gradual_any_p(tail(atoms), ms)
    }
}

/// Exhaustiveness (rule 7): every residual atom must be covered by the variant matrix, unless a gradual `any` atom
/// exists outside `--strict-types` (rigid type parameters `("tp" ...)` and opaque `"__unk__"` always require coverage).
pub fn xa_mty_chk_exhaust(res: Val, atoms: Val, ms: Val, st: Val, info: Val, cx: Val) -> Val {
    if ((xa_gtyp_subst_strict_p(nth(0, cx))).is_none() &&
        al_truthy(&(xa_mty_gradual_any_p(atoms, ms)))) {
        true
    } else if res.is_none() {
        true
    } else {
        let a = head(res);
        let cls = tail(a);
        let miss = if al_truthy(&(xa_mty_pfx_p(cls, "D:"))) {
            xa_mty_info_missing(xa_mty_nom(nth(head(a), ms)), info)
        } else {
            sym("all")
        };
        if ((!(al_eq(miss, sym("all")))) &&
            (xa_air_dual_str_mem_p(
                (&cls[2..cls.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                miss
            )).is_none()) {
            xa_mty_chk_exhaust(tail(res), atoms, ms, st, info, cx)
        } else {
            xa_mty_err(cx, concat("non-exhaustive match on ", concat(xa_mty_fmt(st, cx), concat(": missing ", xa_mty_atom_disp(a, ms, cx)))))
        }
    }
}

/// Applies rule 5 (`xa-mty-chk-rec-arm`) to a top-level record summary and every record leaf inside a top-level `or`.
pub fn xa_mty_chk_rec_arms(stk: Val, pat: Val, i: Val, atoms: Val, ms: Val, st: Val, cx: Val) -> Val {
    if stk.is_none() {
        true
    } else if ((head(head(stk)) == "or") && pairp(nth(1, head(stk)))) {
        xa_mty_chk_rec_arms(xa_append_fast(nth(1, head(stk)), tail(stk)), pat, i, atoms, ms, st, cx)
    } else if (head(head(stk)) == "rec") {
        let _ok = xa_mty_chk_rec_arm(head(stk), pat, i, atoms, ms, st, cx);
        xa_mty_chk_rec_arms(tail(stk), pat, i, atoms, ms, st, cx)
    } else {
        xa_mty_chk_rec_arms(tail(stk), pat, i, atoms, ms, st, cx)
    }
}

/// Walks the arms of a typed match: admissibility, record rules, reachability, then exhaustiveness.
pub fn xa_mty_arm_loop(arms: Val, i: Val, res: Val, atoms: Val, ms: Val, st: Val, info: Val, cx: Val) -> Val {
    if arms.is_none() {
        xa_mty_chk_exhaust(res, atoms, ms, st, info, cx)
    } else {
        let a = head(arms);
        let pat = nth(0, a);
        let s = nth(1, a);
        let _adm = (if (head(s) == "ty") { xa_mty_chk_admissible(s, res, ms, st, cx) } else { true });
        let _nom = if al_truthy(&(xa_str_in(head(s), "struct", "var", "or", "rec"))) {
            xa_mty_chk_nom_adm(s, pat, res, ms, st, cx)
        } else {
            true
        };
        let _rec = if al_truthy(&(xa_str_in(head(s), "rec", "or"))) {
            xa_mty_chk_rec_arms(vec![s], pat, i, atoms, ms, st, cx)
        } else {
            true
        };
        let _reach = if al_truthy(&(nth(3, a))) {
            true
        } else {
            xa_mty_chk_reach(s, pat, i, res, atoms, ms, st, cx)
        };
        let nres = (if al_truthy(&(nth(2, a))) { res } else { xa_mty_uncovered(res, vec![s], ms, cx, None) });
        xa_mty_arm_loop(tail(arms), (i + 1), nres, atoms, ms, st, info, cx)
    }
}

/// Analysis of a typed match over scrutinee type `st`.
pub fn xa_mty_analyze(st: Val, arms: Val, info: Val, cx: Val) -> Val {
    let ms = xa_mty_members(st, nth(0, cx));
    let atoms = xa_mty_atoms(ms, 0, nth(1, cx), None);
    xa_mty_arm_loop(arms, 1, atoms, atoms, ms, st, info, cx)
}

/// First newtype member of type `t0` erased to the struct or ADT named `nm` (its values pass every pattern of `nm`),
/// else nil.
pub fn xa_mty_nt_over_nom(t0: Val, nm: Val, cx: Val) -> Val {
    xa_mty_nt_over_loop(xa_mty_members(t0, nth(0, cx)), nm, cx)
}

/// Worker of `xa-mty-nt-over-nom` over the members `ms`.
pub fn xa_mty_nt_over_loop(ms: Val, nm: Val, cx: Val) -> Val {
    if ms.is_none() {
        None
    } else if (al_truthy(&(xa_mty_nt_member_p(head(ms), nth(1, cx)))) &&
        al_truthy(&(xa_mty_rt_nom_p(head(ms), nm, nth(1, cx))))) {
        head(ms)
    } else {
        xa_mty_nt_over_loop(tail(ms), nm, cx)
    }
}

/// Admissibility of a plain variant `match` arm of data type `nm` over a value of static type `t0` (the legacy match a
/// typed one is not, read at its field binders): a newtype over `nm` among the members passes the arm's test like the
/// base's own values, so the arm is refused as `xa-mty-chk-nom-adm` refuses one in a typed match.
pub fn xa_mty_chk_nom_member(t0: Val, nm: Val, cx: Val) -> Val {
    let m = xa_mty_nt_over_nom(t0, nm, cx);
    if m.is_none() {
        true
    } else {
        xa_mty_err(cx, concat("a ", concat(nm, concat(" variant pattern cannot be decided against ", concat(xa_mty_fmt(t0, cx), concat(": ", concat(xa_mty_fmt(m, cx), concat(" passes the same runtime test", xa_mty_adm_hint(m, true, cx)))))))))
    }
}

/// Resolves an ADT discriminant integer `tagk` to `(adt-name . variant-name)` via `st0`, or nil when unknown.
pub fn xa_mty_tag_var_info(tagk: Val, st0: Val) -> Val {
    let dt = xa_sb_get_val(concat("datatag:", tagk.to_string()), st0);
    if (stringp(dt) && al_truthy(&(xa_typ_is_struct_p(dt)))) {
        let adt = (&dt[7..dt.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        let dhit = xa_sb_get_val(concat("data:", adt), st0);
        let tm = xa_sb_get_val(concat(" ?typmeta:", adt), st0);
        if (pairp(dhit) && numberp(head(dhit)) && pairp(tm) && pairp(nth(2, tm))) {
            let idx = (tagk - head(dhit));
            let rvs = nth(2, tm);
            if ((idx >= 0) && (idx < xa_list_len(rvs))) {
                let v = nth(idx, rvs);
                cons(adt, string_downcase((if pairp(v) { head(v) } else { v }).to_string()))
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

/// Runs `xa-mty-chk-nom-adm` for a legacy struct/variant pattern when local `vnm` contains opaque `"__unk__"`.
pub fn xa_mty_chk_legacy_unk_nom(vnm: Val, sum_2: Val, pat: Val, env: Val, state: Val, dyn_: Val) -> Val {
    let hit = xa_avl_get(vnm, head(env));
    if hit.is_none() {
        true
    } else {
        let st = xa_gtyp_deref(tail(hit), head(dyn_));
        let ms = xa_mty_members(st, head(dyn_));
        if (xa_air_dual_str_mem_p("__unk__", ms)).is_none() {
            true
        } else {
            let cx = xa_mty_cx(state, dyn_);
            let atoms = xa_mty_atoms(ms, 0, nth(1, cx), None);
            xa_mty_chk_nom_adm(sum_2, pat, atoms, ms, st, cx)
        }
    }
}

/// Admissibility check for a legacy `match` boxed-struct or ADT-variant header `and`-test against `"__unk__"`,
/// emitting the clean typed-match diagnostic before the lowered `vec-len`/`vec-ref` checks run.
pub fn xa_mty_chk_legacy_and(expr: Val, env: Val, state: Val, dyn_: Val) -> Val {
    let spr = xa_struct_match_test_pair(expr);
    if (!spr.is_none()) {
        xa_mty_chk_legacy_unk_nom(head(spr), vec!["struct", tail(spr), true], string_to_symbol(tail(spr)), env, state, dyn_)
    } else if ((xa_list_len(tail(expr)) == 2) &&
        pairp(nth(1, expr)) &&
        (xa_list_len(tail(nth(1, expr))) == 1) &&
        symbolp(nth(1, nth(1, expr))) &&
        pairp(nth(2, expr)) &&
        symbolp(head(nth(2, expr))) &&
        ((head(nth(2, expr))).to_string() == "and") &&
        (xa_list_len(tail(nth(2, expr))) == 2)) {
        let p2b = nth(2, nth(2, expr));
        if (pairp(p2b) &&
            symbolp(head(p2b)) &&
            (head(p2b).to_string() == "__xa_b_eq") &&
            (xa_list_len(tail(p2b)) == 2) &&
            numberp(nth(2, p2b))) {
            let vi = xa_mty_tag_var_info(nth(2, p2b), state[3]);
            if vi.is_none() {
                true
            } else {
                xa_mty_chk_legacy_unk_nom((nth(1, nth(1, expr))).to_string(), vec!["var", head(vi), tail(vi), true], string_to_symbol(tail(vi)), env, state, dyn_)
            }
        } else {
            true
        }
    } else {
        true
    }
}

/// Tail-recursive arm loop for `xa-mty-chk-legacy-case` checking each numeric ADT tag clause against `"__unk__"`.
pub fn xa_mty_chk_legacy_case_arms(cls: Val, atoms: Val, ms: Val, st: Val, cx: Val) -> Val {
    if cls.is_none() {
        true
    } else {
        let cl = head(cls);
        let ks = (if pairp(cl) { head(cl) } else { None });
        if (pairp(ks) && tail(ks).is_none() && numberp(head(ks))) {
            let vi = xa_mty_tag_var_info(head(ks), nth(1, cx));
            let _c = if vi.is_none() {
                true
            } else {
                xa_mty_chk_nom_adm(vec!["var", head(vi), tail(vi), true], string_to_symbol(tail(vi)), atoms, ms, st, cx)
            };
            xa_mty_chk_legacy_case_arms(tail(cls), atoms, ms, st, cx)
        } else {
            xa_mty_chk_legacy_case_arms(tail(cls), atoms, ms, st, cx)
        }
    }
}

/// Admissibility check for a legacy `match` ADT jump-table `case` against `"__unk__"`, emitting the clean typed-match
/// diagnostic before the lowered `vec-len`/`vec-ref` tag probe runs.
pub fn xa_mty_chk_legacy_case(scrut: Val, cls: Val, env: Val, state: Val, dyn_: Val) -> Val {
    if (pairp(scrut) &&
        (head(scrut) == sym("if")) &&
        (xa_list_len(tail(scrut)) == 3) &&
        (nth(3, scrut) == -1)) {
        let vref = nth(2, scrut);
        if (pairp(vref) &&
            symbolp(head(vref)) &&
            (head(vref).to_string() == "__xa_b_vec-ref") &&
            (xa_list_len(tail(vref)) == 2) &&
            symbolp(nth(1, vref)) &&
            (nth(2, vref) == 0)) {
            let hit = xa_avl_get((nth(1, vref)).to_string(), head(env));
            if hit.is_none() {
                true
            } else {
                let st = xa_gtyp_deref(tail(hit), head(dyn_));
                let ms = xa_mty_members(st, head(dyn_));
                if (xa_air_dual_str_mem_p("__unk__", ms)).is_none() {
                    true
                } else {
                    let cx = xa_mty_cx(state, dyn_);
                    let atoms = xa_mty_atoms(ms, 0, nth(1, cx), None);
                    xa_mty_chk_legacy_case_arms(cls, atoms, ms, st, cx)
                }
            }
        } else {
            true
        }
    } else {
        true
    }
}

/// Analysis context from the checker state and the current `dyn`.
pub fn xa_mty_cx(state: Val, dyn_: Val) -> Val {
    vec![head(dyn_), state[3], state[7], dyn_, state[0]]
}

/// Distinct member indices of `atoms` whose atom passes `pred` over `(m cls)` (`kind` selects the predicate).
pub fn xa_mty_res_idx(atoms: Val, ms: Val, tms: Val, cx: Val, acc: Val) -> Val {
    if atoms.is_none() {
        reverse(acc)
    } else {
        let a = head(atoms);
        xa_mty_res_idx(tail(atoms), ms, tms, cx, if ((xa_air_dual_str_mem_p(head(a), acc)).is_none() &&
                al_truthy(&(xa_mty_tms_may_p(tms, nth(head(a), ms), tail(a), cx)))) {
            cons(head(a), acc)
        } else {
            acc
        })
    }
}

/// Join of candidate types; a `nil` candidate makes the join of the others optional (`str` + `nil` = `(? str)`)
/// rather than leaving it to the gradual join.
pub fn xa_mty_join_all(ts: Val, dflt: Val, dyn_: Val) -> Val {
    if al_truthy(&(xa_air_dual_str_mem_p("nil", ts))) {
        let r = xa_mty_join_raw(xa_gtyp_drop_nil_loop(ts, None), "nil", dyn_);
        cons((if (head(r) == "nil") { "nil" } else { xa_gtyp_mk_opt(head(r)) }), tail(r))
    } else {
        xa_mty_join_raw(ts, dflt, dyn_)
    }
}

/// Joins a list of types into one `(type . dyn)`; an empty list yields `dflt`. The gradual join stands only when it
/// keeps every candidate's precision; a lossy one (`xa-mty-join-lossy-p`) gives way to the closed union of the
/// candidates, so a later pattern, field read or call still sees each member (a tuple forging a nominal, a type
/// parameter, an erased newtype, a field type) instead of an `any` it would admit. When some candidate is already `any`,
/// the full gradual fold runs without early bailout so a negative-obligation candidate still keeps its obligation.
pub fn xa_mty_join_raw(ts: Val, dflt: Val, dyn_: Val) -> Val {
    if ts.is_none() {
        cons(dflt, dyn_)
    } else if tail(ts).is_none() {
        cons(head(ts), dyn_)
    } else if al_truthy(&(xa_gtyp_any_nil_p(ts, head(dyn_)))) {
        xa_mty_join_fold(ts, dyn_, None)
    } else {
        let r = xa_mty_join_fold(ts, dyn_, true);
        if al_truthy(&(xa_mty_join_lossy_p(head(r), ts, head(tail(r))))) {
            cons(xa_gtyp_mk_or(ts), dyn_)
        } else {
            r
        }
    }
}

/// Gradual join (`xa-gtyp-join2`) of two or more candidates, left to right; returns `(type . dyn)`. When `bail-p` holds
/// (no input candidate is `any`), an `any` or loose partial join (`xa-mty-loose-p`) with candidates left gives `any`, so
/// the caller keeps their closed union: a later step can drop the loose mark (an inferred `(vec T 2)` joined with
/// `(vec T 3)` or `(vec T)` is a plain `(vec T)`) or wash `any` into a negative-obligation candidate
/// (`xa-gtyp-join-any-claim`).
pub fn xa_mty_join_fold(ts: Val, dyn_: Val, bail_p: Val) -> Val {
    if tail(ts).is_none() {
        cons(head(ts), dyn_)
    } else {
        let r = xa_gtyp_join2(head(ts), nth(1, ts), dyn_);
        if (al_truthy(&(bail_p)) &&
            pairp(tail(tail(ts))) &&
            ((xa_gtyp_deref(head(r), head(tail(r)))).is_none() ||
                al_truthy(&(xa_mty_loose_p(head(r), head(tail(r))))))) {
            cons(None, tail(r))
        } else {
            xa_mty_join_fold(cons(head(r), tail(tail(ts))), tail(r), bail_p)
        }
    }
}

/// True when the gradual join `r` of candidates `ts`, none of them `any`, loses precision: `r` is `any`, or is loose
/// (`xa-mty-loose-p`: an `any` slot or field, a bare container, an open record tail, an inferred vector index) while
/// some candidate is not that same type (`(tuple i64 UserId)` with `DO` is `any`, `(record (:d UserId))` with
/// `(record (:d i64))` is `(record (:d any))`, `(vec i64)` with a bare `vec` is `any`, `(vec OrderId 2)` with a bare
/// `vec` is the inferred `(vec OrderId 2)` the bare member never promised).
pub fn xa_mty_join_lossy_p(r: Val, ts: Val, subst: Val) -> Val {
    if al_truthy(&(xa_gtyp_any_nil_p(ts, subst))) {
        None
    } else if (xa_gtyp_deref(r, subst)).is_none() {
        true
    } else if (xa_mty_loose_p(r, subst)).is_none() {
        None
    } else {
        (!(al_truthy(&(xa_mty_all_same_p(ts, xa_gtyp_resolve_eval(r, subst, None), subst)))))
    }
}

/// True when every candidate of `ts` resolves to the resolved type `rr`.
pub fn xa_mty_all_same_p(ts: Val, rr: Val, subst: Val) -> Val {
    if ts.is_none() {
        true
    } else if (xa_gtyp_resolve_eval(head(ts), subst, None) == rr) {
        xa_mty_all_same_p(tail(ts), rr, subst)
    } else {
        None
    }
}

/// True when type `t0` is loose: it holds a hole (`xa-mty-holes-p`), an open record or an inferred vector index at any
/// depth (`xa-mty-open-or-inf-p`).
pub fn xa_mty_loose_p(t0: Val, subst: Val) -> Val {
    al_or(xa_mty_holes_p(vec![t0], subst, 0), || xa_mty_open_or_inf_p(vec![t0], subst, 0))
}

/// True when a type term holds an open record (an anonymous tail or a row variable) or an inferred length-indexed
/// vector (`("vn" kind elem len 'inf)`): a record join with an open side drops into the tail every key one side alone
/// declares (`xa-gtrec-join-common`), and a later pattern reads it untyped; a join of `(vec T N)` with its bare kind
/// gives the bare side `T` and `N` (`xa-gtyp-join-vn-one`), which no runtime test checks for an erased `T`.
pub fn xa_mty_open_or_inf_p(stk: Val, subst: Val, n: Val) -> Val {
    if (stk.is_none() || (n > 4096)) {
        None
    } else {
        let d = xa_gtyp_deref(head(stk), subst);
        let rem = tail(stk);
        if (al_truthy(&(xa_gtrec_term_p(d))) && al_truthy(&(xa_gtrec_f_open(xa_gtrec_flat(d, subst))))) {
            true
        } else if al_truthy(&(xa_gtyp_vn_p(d))) {
            if al_truthy(&(xa_gtyp_vn_inferred_p(d))) {
                true
            } else {
                xa_mty_open_or_inf_p(cons(nth(2, d), rem), subst, (n + 1))
            }
        } else if (pairp(d) &&
            al_truthy(&(xa_str_in(head(d), "g", "h", "m"))) &&
            pairp(tail(d)) &&
            pairp(tail(tail(d))) &&
            pairp(nth(2, d))) {
            xa_mty_open_or_inf_p(xa_append_fast(nth(2, d), rem), subst, (n + 1))
        } else if (pairp(d) && (head(d) == "fn") && pairp(tail(d)) && pairp(tail(tail(d)))) {
            xa_mty_open_or_inf_p(cons(nth(2, d), xa_append_fast(nth(1, d), rem)), subst, (n + 1))
        } else if (pairp(d) && al_truthy(&(xa_str_in(head(d), "?", "or", "u")))) {
            xa_mty_open_or_inf_p(xa_append_fast(xa_mty_members(d, subst), rem), subst, (n + 1))
        } else {
            xa_mty_open_or_inf_p(rem, subst, (n + 1))
        }
    }
}

/// Clips each candidate member to the pattern type: a member already a subtype keeps its type, an opaque `"__unk__"`
/// keeps unknown payloads on bare containers/callables/pids, else the type must keep every obligation the member owes.
pub fn xa_mty_clip(idxs: Val, ms: Val, term: Val, cx: Val, acc: Val) -> Val {
    if idxs.is_none() {
        reverse(acc)
    } else {
        let m = nth(head(idxs), ms);
        xa_mty_clip(tail(idxs), ms, term, cx, cons(
            (if (al_truthy(&(xa_mty_sub_p(m, term, cx))) || al_truthy(&(xa_mty_same_adt_p(m, term, cx)))) { m } else { (if (m == "__unk__") { xa_mty_clip_unk_eval(term, nth(0, cx), None) } else { xa_mty_chk_widen(m, term, cx) }) }),
            acc
        ))
    }
}

/// Explicit-stack specialization of pattern type `t0` when clipping opaque `"__unk__"`: preserves `"__unk__"` inside
/// bare containers (`vec`/`tuple`/`pair`/`list`/`map`/`pvec`/`future`), record `any` fields, `fn`, and `pid`.
pub fn xa_mty_clip_unk_eval(t0: Val, subst: Val, kstk: Val) -> Val {
    let d = xa_gtyp_deref(t0, subst);
    if d.is_none() {
        xa_mty_clip_unk_cont("__unk__", subst, kstk)
    } else if al_truthy(&(xa_str_in(d, "vec", "tuple"))) {
        xa_mty_clip_unk_cont(vec!["g", "vec", vec!["__unk__"]], subst, kstk)
    } else if (d == "pair") {
        xa_mty_clip_unk_cont(vec!["g", "pair", vec!["__unk__", "__unk__"]], subst, kstk)
    } else if (d == "list") {
        xa_mty_clip_unk_cont(vec!["g", "list", vec!["__unk__"]], subst, kstk)
    } else if (d == "map") {
        xa_mty_clip_unk_cont(vec!["g", "map", vec!["__unk__", "__unk__"]], subst, kstk)
    } else if (d == "pvec") {
        xa_mty_clip_unk_cont(vec!["g", "pvec", vec!["__unk__"]], subst, kstk)
    } else if (d == "future") {
        xa_mty_clip_unk_cont(vec!["g", "future", vec!["__unk__"]], subst, kstk)
    } else if al_truthy(&(xa_str_in(d, "fn", "pid"))) {
        xa_mty_clip_unk_cont("__unk__", subst, kstk)
    } else if (pairp(d) && (head(d) == "?") && pairp(tail(d))) {
        xa_mty_clip_unk_eval(nth(1, d), subst, cons(vec![sym("opt")], kstk))
    } else if (pairp(d) && (head(d) == "or") && pairp(tail(d)) && pairp(nth(1, d))) {
        let ms = nth(1, d);
        xa_mty_clip_unk_eval(head(ms), subst, cons(vec![sym("or"), None, tail(ms)], kstk))
    } else if al_truthy(&(xa_gtrec_term_p(d))) {
        let fv = xa_gtrec_flat(d, subst);
        let fs = xa_gtrec_f_fields(fv);
        if fs.is_none() {
            xa_mty_clip_unk_cont(d, subst, kstk)
        } else {
            xa_mty_clip_unk_eval(nth(2, head(fs)), subst, cons(vec![sym("rec"), head(fs), None, tail(fs), fv], kstk))
        }
    } else {
        xa_mty_clip_unk_cont(d, subst, kstk)
    }
}

/// Continuation for `xa-mty-clip-unk-eval` rebuilding optional, union, and record pattern types over `"__unk__"`.
pub fn xa_mty_clip_unk_cont(val: Val, subst: Val, kstk: Val) -> Val {
    if kstk.is_none() {
        val
    } else {
        let fr = head(kstk);
        let rem = tail(kstk);
        let kind = head(fr);
        if al_eq(kind, sym("opt")) {
            xa_mty_clip_unk_cont(xa_gtyp_mk_opt(val), subst, rem)
        } else if al_eq(kind, sym("or")) {
            let ndone = cons(val, nth(1, fr));
            let todo = nth(2, fr);
            if todo.is_none() {
                xa_mty_clip_unk_cont(xa_gtyp_mk_or(reverse(ndone)), subst, rem)
            } else {
                xa_mty_clip_unk_eval(head(todo), subst, cons(vec![sym("or"), ndone, tail(todo)], rem))
            }
        } else {
            let f0 = nth(1, fr);
            let nf = vec![nth(0, f0), nth(1, f0), val];
            let ndone = cons(nf, nth(2, fr));
            let todo = nth(3, fr);
            let fv = nth(4, fr);
            if todo.is_none() {
                xa_mty_clip_unk_cont(xa_gtrec_mk(reverse(ndone), nth(1, fv), nth(2, fv), nth(3, fv)), subst, rem)
            } else {
                xa_mty_clip_unk_eval(nth(2, head(todo)), subst, cons(vec![sym("rec"), head(todo), ndone, tail(todo), fv], rem))
            }
        }
    }
}

/// Pattern type `term` bound for a known member `m` it does not contain. An exact pattern (`fn`, `vec`, `list`, `map`,
/// `(record (:f any))`, ...) widens `m`, so a function inside `m` expecting a refined newtype would then take any value
/// (message 18) and a value owing a negative effect obligation would lose it; both are refused.
pub fn xa_mty_chk_widen(m: Val, term: Val, cx: Val) -> Val {
    if (m.is_none() || al_truthy(&(xa_gtyp_ea_p(m)))) {
        term
    } else {
        let _nt = xa_nt_gchk_refined_in(m, term, nth(1, cx), nth(0, cx));
        if (al_truthy(&(xa_gtyp_eff_claim_neg_p(m, nth(0, cx)))) &&
            (xa_gtyp_eff_claim_neg_p(term, nth(0, cx))).is_none()) {
            xa_mty_err(cx, concat("type pattern ", concat(xa_mty_fmt(term, cx), concat(" would widen ", concat(xa_mty_fmt(m, cx), ", dropping the effect obligation it owes (match it at its own type)")))))
        } else {
            term
        }
    }
}

/// True when member `m` applies the parameterized nominal that a bare `"struct:<n>"` pattern type names (the variant
/// arm of a `(D T)` member): the bare name unifies with no instance, so the member keeps its own type arguments.
pub fn xa_mty_same_adt_p(m: Val, term: Val, cx: Val) -> Val {
    let d = xa_gtyp_deref(m, nth(0, cx));
    (
        stringp(term) &&
        (
            pairp(d) &&
            (
                (head(d) == "g") &&
                (pairp(tail(d)) && (stringp(nth(1, d)) && (term == concat("struct:", nth(1, d)))))
            )
        )
    )
}

/// Residual atoms of type `st` after the prior unguarded arm summaries `pri`, with its members: `(atoms . ms)`.
pub fn xa_mty_residual(st: Val, pri: Val, cx: Val) -> Val {
    let ms = xa_mty_members(st, nth(0, cx));
    let atoms = xa_mty_atoms(ms, 0, nth(1, cx), None);
    cons((if pri.is_none() { atoms } else { xa_mty_uncovered(atoms, pri, ms, cx, None) }), ms)
}

/// Admissibility (rule 2) of a type-pattern marker over the static type `st` of the value it reads (the residual
/// after `priors` at the top of an arm, the projection's type when nested); variant narrowing markers carry a fourth
/// element and are exempt, since their arm's header test decides them.
pub fn xa_mty_chk_adm_at(st: Val, spec: Val, cx: Val) -> Val {
    let rs = xa_mty_residual(st, nth(2, spec), cx);
    xa_mty_chk_admissible(vec!["ty", nth(1, spec), true], head(rs), tail(rs), st, cx)
}

/// Admissibility of a variant or struct pattern inside another pattern, read through the marker `(__xa_mty D nil variant
/// V priors)` (`(__xa_mty S nil struct S priors)` for a struct) over the static type `st` of the value it matches: a
/// typed match's variant or struct arm rule (`xa-mty-chk-nom-adm`) against the residual after `priors`, which only a
/// top-level position carries.
pub fn xa_mty_chk_var_at(st: Val, spec: Val, cx: Val) -> Val {
    let rs = xa_mty_residual(st, xa_nth_safe(5, spec), cx);
    let s = if ((nth(3, spec)).to_string() == "struct") {
        vec!["struct", (nth(1, spec)).to_string(), true]
    } else {
        vec!["var", (nth(1, spec)).to_string(), (nth(4, spec)).to_string(), true]
    };
    xa_mty_chk_nom_adm(s, nth(4, spec), head(rs), tail(rs), st, cx)
}

/// Rule 4 binder type under `(: x T)`: the join of the residual members whose atoms may pass `T`, each clipped to
/// `T`; returns `(type . dyn)`.
pub fn xa_mty_binder_type(st: Val, rawt: Val, pri: Val, cx: Val) -> Val {
    let tr = xa_mty_ty_term(rawt, cx);
    let term = xa_mty_open_adt(head(tr), cx);
    let rs = xa_mty_residual(st, pri, cx);
    let tms = xa_mty_members(term, nth(0, cx));
    let idxs = xa_mty_res_idx(head(rs), tail(rs), tms, cx, None);
    xa_mty_join_all(xa_mty_clip(idxs, tail(rs), term, cx, None), term, nth(3, cx))
}

/// A bare `"struct:<n>"` naming a parameterized ADT with no effect parameter becomes `(n ? ...)`, so an `any` member
/// clipped to a variant arm's type still reaches that ADT's accessors; any other type is returned unchanged.
pub fn xa_mty_open_adt(term: Val, cx: Val) -> Val {
    let n = if (stringp(term) &&
            (term.len() > 7) &&
            ((&term[0..7] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "struct:")) {
        (&term[7..term.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    } else {
        ""
    };
    let tm = (if (n == "") { None } else { xa_sb_get_val(concat(" ?typmeta:", n), nth(1, cx)) });
    if (pairp(tm) && (nth(0, tm) > 0) && al_truthy(&(xa_mty_no_eff_params_p(nth(1, tm))))) {
        vec!["g", n, xa_mty_nils(nth(0, tm), None)]
    } else {
        term
    }
}

/// True when no declared parameter name carries the effect `!` prefix.
pub fn xa_mty_no_eff_params_p(ps: Val) -> Val {
    if ps.is_none() {
        true
    } else if (stringp(head(ps)) && (head(ps).len() > 0) && (al_at(head(ps), 0) == 33)) {
        None
    } else {
        xa_mty_no_eff_params_p(tail(ps))
    }
}

/// A list of `n` gradual (`nil`) type arguments.
pub fn xa_mty_nils(n: Val, acc: Val) -> Val {
    if (n > 0) {
        xa_mty_nils((n - 1), cons(None, acc))
    } else {
        acc
    }
}

/// Field type of key `k` (mode `req`, `opt`, `dflt`) contributed by one member, or `'none` when no value of it reaches
/// the read (a closed record lacking the key under `req`/`dflt`, a member never a map); under `opt` such a record adds
/// `nil`, and an open record lacking the key is refused (`xa-mty-open-field`). A typed or inferred map gives its value
/// type; a member a map may hide in without one is `any` or refused.
pub fn xa_mty_member_field(m: Val, k: Val, mode: Val, cx: Val) -> Val {
    if m.is_none() {
        None
    } else if (m == "__unk__") {
        if (mode == "opt") {
            xa_gtyp_mk_opt("__unk__")
        } else {
            "__unk__"
        }
    } else if (pairp(m) && (head(m) == "g") && al_truthy(&(xa_gtrec_name_p(nth(1, m))))) {
        let fv = xa_gtrec_flat(m, nth(0, cx));
        let rf = xa_air_opt_bw_head_group(xa_gtrec_f_fields(fv), k);
        if rf.is_none() {
            if al_truthy(&(xa_gtrec_f_open(fv))) {
                xa_mty_open_field(m, k, cx)
            } else if (mode == "opt") {
                "nil"
            } else {
                sym("none")
            }
        } else if ((mode == "opt") && (nth(1, rf)).is_none()) {
            xa_gtyp_mk_opt(nth(2, rf))
        } else {
            nth(2, rf)
        }
    } else if (pairp(m) &&
        al_truthy(&(xa_str_in(head(m), "g", "m"))) &&
        (nth(1, m) == "map") &&
        pairp(tail(nth(2, m)))) {
        let v = nth(1, nth(2, m));
        if (xa_gtyp_deref(v, nth(0, cx)) == "__het__") {
            xa_mty_unk_field(m, cx)
        } else if (mode == "opt") {
            xa_gtyp_mk_opt(v)
        } else {
            v
        }
    } else if (m == "map") {
        None
    } else if al_truthy(&(xa_mty_nt_member_p(m, nth(1, cx)))) {
        xa_mty_nt_field(m, cx)
    } else if (pairp(m) && (head(m) == "tp")) {
        xa_mty_tp_field(m, mode, cx)
    } else if al_truthy(&(xa_mty_may_map_p(m, cx))) {
        xa_mty_unk_field(m, cx)
    } else {
        sym("none")
    }
}

/// An open record (an anonymous tail or a row variable) gives no type to a key it does not declare, while its values may
/// hold that key with any value, so a record pattern reading it is refused, in every mode, as `get` refuses it.
pub fn xa_mty_open_field(m: Val, k: Val, cx: Val) -> Val {
    xa_mty_err(cx, concat("record pattern key ", concat(k, concat(" is not a key of ", concat(xa_mty_fmt(m, cx), " (an open record leaves its other keys untyped; declare the key, with :opt when it may be absent)")))))
}

/// True when a value of member `m` may pass a record pattern's `mapp` test: a runtime class of it is a map, a record
/// or unknown (a length-indexed vector, which `xa-mty-classes` leaves unknown, is always a vector).
pub fn xa_mty_may_map_p(m: Val, cx: Val) -> Val {
    if (pairp(m) && (head(m) == "vn")).is_none() {
        xa_mty_cls_map_p(xa_mty_classes(m, nth(1, cx)))
    } else {
        None
    }
}

/// True when class list `cs` holds a map, record or unknown class.
pub fn xa_mty_cls_map_p(cs: Val) -> Val {
    if cs.is_none() {
        None
    } else if al_truthy(&(xa_str_in(head(cs), "MAP", "R", "ANY"))) {
        true
    } else {
        xa_mty_cls_map_p(tail(cs))
    }
}

/// Field type `any` of member `m`, a map whose value type is unknown (a `"__het__"` slot, a type parameter, an unknown
/// member); refused when `m` owes a negative effect obligation, as `xa-gtyp-vecref-neg-chk` refuses an `any` element.
pub fn xa_mty_unk_field(m: Val, cx: Val) -> Val {
    if al_truthy(&(xa_gtyp_eff_claim_neg_p(m, nth(0, cx)))) {
        xa_mty_err(cx, concat("record pattern cannot type a field of ", concat(xa_mty_fmt(m, cx), ", which holds a value owing an effect obligation (give it a precise record or map type)")))
    } else {
        None
    }
}

/// Field type a type parameter contributes: none once a predicate refined it to a kind never a map; under
/// `--strict-types` the opaque element `get` reads (`<a#v>`, nullable under `opt`); else `any` (`xa-mty-unk-field`).
pub fn xa_mty_tp_field(m: Val, mode: Val, cx: Val) -> Val {
    let rk = xa_gtyp_tp_ref_kind(m);
    if (stringp(rk) && (!(rk == "map"))) {
        sym("none")
    } else if al_truthy(&(xa_gtyp_subst_strict_p(nth(0, cx)))) {
        let e = xa_gtyp_tp_elem(m, "#v");
        if (mode == "opt") {
            xa_gtyp_mk_opt(e)
        } else {
            e
        }
    } else {
        xa_mty_unk_field(m, cx)
    }
}

/// A newtype member a record pattern may match (its erased base is a map, a record or unknown) is refused: the pattern
/// would read its representation without its accessor, stripping its identity; one never a map contributes nothing.
pub fn xa_mty_nt_field(m: Val, cx: Val) -> Val {
    if al_truthy(&(xa_mty_may_map_p(m, cx))) {
        xa_mty_err(cx, concat("record pattern cannot read a field of ", concat(xa_mty_fmt(m, cx), " (a newtype is erased to its base representation; unwrap it with its accessor first)")))
    } else {
        sym("none")
    }
}

/// Field types of the residual members (distinct indices) of a record position.
pub fn xa_mty_field_cands(atoms: Val, ms: Val, k: Val, mode: Val, cx: Val, seen: Val, acc: Val) -> Val {
    if atoms.is_none() {
        reverse(acc)
    } else {
        let i = head(head(atoms));
        if al_truthy(&(xa_air_dual_str_mem_p(i, seen))) {
            xa_mty_field_cands(tail(atoms), ms, k, mode, cx, seen, acc)
        } else {
            let ft = xa_mty_member_field(nth(i, ms), k, mode, cx);
            xa_mty_field_cands(tail(atoms), ms, k, mode, cx, cons(i, seen), (if al_eq(ft, sym("none")) { acc } else { cons(ft, acc) }))
        }
    }
}

/// Residual atoms of `atoms` that may match the enclosing record pattern summary `rsum`.
pub fn xa_mty_filter_rec(atoms: Val, ms: Val, rsum: Val, cx: Val, acc: Val) -> Val {
    if atoms.is_none() {
        reverse(acc)
    } else {
        let a = head(atoms);
        xa_mty_filter_rec(tail(atoms), ms, rsum, cx, if al_truthy(&(xa_mty_sum_may_p(rsum, nth(head(a), ms), tail(a), cx))) {
            cons(a, acc)
        } else {
            acc
        })
    }
}

/// Rule 4 field type over every matching record, map and `any` member the position may hold; returns `(type . dyn)`.
pub fn xa_mty_field_type(st: Val, k: Val, mode: Val, pri: Val, rsum: Val, cx: Val) -> Val {
    let rs = xa_mty_residual(st, pri, cx);
    let atoms = (if rsum.is_none() { head(rs) } else { xa_mty_filter_rec(head(rs), tail(rs), rsum, cx, None) });
    xa_mty_join_all(xa_mty_field_cands(atoms, tail(rs), k.to_string(), string_downcase(mode.to_string()), cx, None, None), None, nth(3, cx))
}

/// Non-`nil` part of a type (for `__xa_nn`).
pub fn xa_mty_nonnil(t0: Val, subst: Val) -> Val {
    let d = xa_gtyp_deref(t0, subst);
    if (pairp(d) && (head(d) == "?")) {
        nth(1, d)
    } else {
        d
    }
}

/// Synchronously types expression `e` in `env`; returns `(type . dyn)`.
pub fn xa_mty_sync(e: Val, env: Val, state: Val, dyn_: Val) -> Val {
    xa_gtyp_eval(e, env, None, state, dyn_)
}

/// Joins the types of several static descriptors (one per `or` alternative); returns `(type . dyn)`.
pub fn xa_mty_msrc(sdxs: Val, env: Val, state: Val, dyn_: Val, acc: Val) -> Val {
    if sdxs.is_none() {
        xa_mty_join_all(reverse(acc), None, dyn_)
    } else {
        let r = xa_mty_sync(head(sdxs), env, state, dyn_);
        xa_mty_msrc(tail(sdxs), env, state, tail(r), cons(head(r), acc))
    }
}

/// Types a defaulted field's default against the field type (rule 5 default diagnostic, unguarded record-cast ban,
/// and message 18: an `any` default never binds as a refined newtype); returns `(type . dyn)`.
pub fn xa_mty_eval_dflt(spec: Val, e: Val, env: Val, state: Val, dyn_: Val) -> Val {
    let mr = xa_mty_sync(nth(1, spec), env, state, dyn_);
    let fr = xa_mty_field_type(head(mr), nth(2, spec), sym("dflt"), nth(3, spec), xa_nth_safe(4, spec), xa_mty_cx(state, tail(mr)));
    let exp = head(fr);
    let dr = xa_mty_sync(e, env, state, tail(fr));
    let _bc = if (exp.is_none() || (head(dr) == "__err__")) {
        true
    } else {
        xa_gtrec_chk_binder_cast(head(dr), exp, head(tail(dr)), "record pattern default")
    };
    let _nt = (if exp.is_none() { true } else { xa_nt_gchk_refined(head(dr), exp, state, tail(dr)) });
    if exp.is_none() {
        dr
    } else if al_truthy(&(head(xa_gtyp_unify_one(head(dr), exp, tail(dr))))) {
        cons(exp, tail(dr))
    } else {
        xa_mty_err(xa_mty_cx(state, tail(dr)), concat("record pattern default for ", concat((nth(2, spec)).to_string(), concat(" expected ", concat(xa_mty_fmt(exp, xa_mty_cx(state, tail(dr))), concat(", got ", xa_mty_fmt(head(dr), xa_mty_cx(state, tail(dr)))))))))
    }
}

/// Extracts the `nv` binder slot types from one `or`-pattern disjunct result (`'mv` or `'vec`), or `'skip` on bottom.
pub fn xa_mty_mor_slots(atyp: Val, mode: Val, nv: Val, subst: Val) -> Val {
    let d = xa_gtyp_deref_raw(atyp, subst);
    if (d == "__err__") {
        sym("skip")
    } else if al_eq(mode, sym("mv")) {
        if (pairp(d) && (head(d) == "values") && pairp(nth(1, d)) && (xa_list_len(tail(nth(1, d))) == nv)) {
            tail(nth(1, d))
        } else {
            xa_mty_nils(nv, None)
        }
    } else if (pairp(d) &&
        (head(d) == "h") &&
        (nth(1, d) == "vec") &&
        pairp(nth(2, d)) &&
        (xa_list_len(tail(nth(2, d))) == nv)) {
        tail(nth(2, d))
    } else if (pairp(d) &&
        (head(d) == "g") &&
        (nth(1, d) == "vec") &&
        pairp(tail(tail(tail(d)))) &&
        pairp(nth(3, d)) &&
        (xa_list_len(tail(nth(3, d))) == nv)) {
        tail(nth(3, d))
    } else {
        xa_mty_nils(nv, None)
    }
}

/// Prepends each reachable (non-`"__err__"`) binder slot type onto its per-binder candidate list.
pub fn xa_mty_mor_add_cols(slots: Val, cols: Val, acc: Val) -> Val {
    if al_eq(slots, sym("skip")) {
        cols
    } else if cols.is_none() {
        reverse(acc)
    } else {
        let s = head(slots);
        let c = head(cols);
        xa_mty_mor_add_cols(tail(slots), tail(cols), cons((if (s == "__err__") { c } else { cons(s, c) }), acc))
    }
}

/// True when `cur` is the unmatched failure fallback emitted by `xa-mac-or-bind-once`.
pub fn xa_mty_mor_fail_p(cur: Val, mode: Val) -> Val {
    if al_eq(mode, sym("vec")) {
        cur.is_none()
    } else {
        (
            pairp(cur) &&
            (
                symbolp(head(cur)) &&
                ((head(cur).to_string() == "values") && (pairp(tail(cur)) && (nth(1, cur)).is_none()))
            )
        )
    }
}

/// Walks the `if`-cascade of an `or`-pattern binder producer, collecting per-binder types from each reachable disjunct.
pub fn xa_mty_mor_loop(cur: Val, mode: Val, nv: Val, env: Val, state: Val, dyn_: Val, cols: Val) -> Val {
    if (pairp(cur) &&
        symbolp(head(cur)) &&
        (head(cur).to_string() == "if") &&
        pairp(tail(cur)) &&
        pairp(tail(tail(cur))) &&
        pairp(tail(tail(tail(cur))))) {
        let tst = nth(1, cur);
        let arm = nth(2, cur);
        let rest = nth(3, cur);
        let dyn1 = tail(xa_mty_sync(tst, env, state, dyn_));
        let yes = xa_gtyp_f64_test_env(tst, true, env, state, head(dyn1));
        let no = xa_gtyp_f64_test_env(tst, None, env, state, head(dyn1));
        let tenv = (if al_truthy(&(yes)) { xa_gtyp_if_then_env(tst, tail(yes), state, dyn1) } else { None });
        let eenv = (if al_truthy(&(no)) { xa_gtyp_if_else_env(tst, tail(no), state, dyn1) } else { None });
        let ar = (if al_truthy(&(yes)) { xa_mty_sync(arm, tenv, state, dyn1) } else { None });
        let dyn2 = (if al_truthy(&(yes)) { tail(ar) } else { dyn1 });
        let cols1 = if al_truthy(&(yes)) {
            xa_mty_mor_add_cols(xa_mty_mor_slots(head(ar), mode, nv, head(dyn2)), cols, None)
        } else {
            cols
        };
        if al_truthy(&(no)) {
            xa_mty_mor_loop(rest, mode, nv, eenv, state, dyn2, cols1)
        } else {
            cons(cols1, dyn2)
        }
    } else if al_truthy(&(xa_mty_mor_fail_p(cur, mode))) {
        cons(cols, dyn_)
    } else {
        let ar = xa_mty_sync(cur, env, state, dyn_);
        let cols1 = xa_mty_mor_add_cols(xa_mty_mor_slots(head(ar), mode, nv, head(tail(ar))), cols, None);
        cons(cols1, tail(ar))
    }
}

/// Joins per-binder candidate lists with exact closed-union fallback (`xa-mty-join-all`) so incompatible alternatives never wash to `any`.
pub fn xa_mty_mor_join_cols(cols: Val, dyn_: Val, acc: Val) -> Val {
    if cols.is_none() {
        cons(reverse(acc), dyn_)
    } else {
        let col = head(cols);
        if col.is_none() {
            xa_mty_mor_join_cols(tail(cols), dyn_, cons("__err__", acc))
        } else {
            let jr = xa_mty_join_all(reverse(col), None, dyn_);
            xa_mty_mor_join_cols(tail(cols), tail(jr), cons(head(jr), acc))
        }
    }
}

/// Types an `(__xa_mor mode nv)` `or`-pattern binder cascade without `nil`-fallback poisoning or `any` erasure.
pub fn xa_mty_eval_mor(spec: Val, e: Val, env: Val, state: Val, dyn_: Val) -> Val {
    let mode = nth(1, spec);
    let nv = nth(2, spec);
    let cr = xa_mty_mor_loop(e, mode, nv, env, state, dyn_, xa_mty_nils(nv, None));
    let jr = xa_mty_mor_join_cols(head(cr), tail(cr), None);
    let res = if al_eq(mode, sym("mv")) {
        vec!["values", cons("bool", head(jr))]
    } else {
        vec!["?", vec!["g", "tuple", cons("bool", head(jr))]]
    };
    cons(res, tail(jr))
}

/// Evaluates a Wave-T18 marker for the generic checker (dispatched from `xa-gtyp-eval-uniq` before any ADT field
/// marker): binder types come from the spec, never from the wrapped probe read.
pub fn xa_mty_eval(spec: Val, args: Val, env: Val, kstk: Val, state: Val, dyn_: Val) -> Val {
    let hd = head(spec).to_string();
    let e = nth(1, args);
    if (hd == "__xa_many") {
        xa_gtyp_cont(None, env, kstk, state, dyn_)
    } else if (hd == "__xa_nn") {
        let r = xa_mty_sync(e, env, state, dyn_);
        xa_gtyp_cont(xa_mty_nonnil(head(r), head(tail(r))), env, kstk, state, tail(r))
    } else if (hd == "__xa_mty") {
        let r = xa_mty_sync(e, env, state, dyn_);
        let cx = xa_mty_cx(state, tail(r));
        let _adm = (if pairp(tail(tail(tail(spec)))).is_none() { xa_mty_chk_adm_at(head(r), spec, cx) } else { (if pairp(tail(tail(tail(tail(spec))))) { xa_mty_chk_var_at(head(r), spec, cx) } else { true }) });
        let bt = xa_mty_binder_type(head(r), nth(1, spec), nth(2, spec), cx);
        xa_gtyp_cont(head(bt), env, kstk, state, tail(bt))
    } else if (hd == "__xa_msrc") {
        let r = xa_mty_msrc(tail(spec), env, state, dyn_, None);
        xa_gtyp_cont(head(r), env, kstk, state, tail(r))
    } else if (hd == "__xa_mor") {
        let r = xa_mty_eval_mor(spec, e, env, state, dyn_);
        xa_gtyp_cont(head(r), env, kstk, state, tail(r))
    } else if (hd == "__xa_mfld") {
        let r = xa_mty_sync(nth(1, spec), env, state, dyn_);
        let ft = xa_mty_field_type(head(r), nth(2, spec), nth(3, spec), nth(4, spec), xa_nth_safe(5, spec), xa_mty_cx(state, tail(r)));
        xa_gtyp_cont(head(ft), env, kstk, state, tail(ft))
    } else if (hd == "__xa_mdflt") {
        let r = xa_mty_eval_dflt(spec, e, env, state, dyn_);
        xa_gtyp_cont(head(r), env, kstk, state, tail(r))
    } else if (hd == "__xa_mchk") {
        let r = xa_mty_sync(nth(1, spec), env, state, dyn_);
        xa_gtyp_cont("bool", env, kstk, state, tail(r))
    } else {
        let r = xa_mty_sync(nth(1, spec), env, state, dyn_);
        let _a = xa_mty_analyze(head(r), nth(2, spec), nth(3, spec), xa_mty_cx(state, tail(r)));
        xa_gtyp_eval(e, env, kstk, state, tail(r))
    }
}

