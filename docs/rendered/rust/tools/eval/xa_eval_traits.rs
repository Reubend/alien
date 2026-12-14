// [Alien pure view (rust) | 237 fns, 0 structs | 0 effectful]
// effects: pmap=1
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
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Registry key of a declared trait record inside the struct/type metadata map.
pub fn xae_trait_key(nm: String) -> Symbol {
    string_to_symbol(concat("__trait:", nm))
}

/// Registry key mapping one trait method name back to the trait that declares it.
pub fn xae_trait_m_key(nm: String) -> Symbol {
    string_to_symbol(concat("__trait_m:", nm))
}

/// Registry key of the method table of one (trait, concrete type) impl.
pub fn xae_impl_key(tr: String, ty: String) -> Symbol {
    string_to_symbol(concat("__impl:", tr, ":", ty))
}

/// Reads a registered trait record #(name tparam methods), or nil when no trait owns the name.
pub fn xae_lookup_trait(nm: String, smap: Val) -> Val {
    smap.get(xae_trait_key(nm))
}

/// Reads the trait that declares a method name, or nil when the symbol is not a trait method.
pub fn xae_trait_of_method(nm: String, smap: Val) -> Val {
    smap.get(xae_trait_m_key(nm))
}

/// Global binding symbol holding one impl method's closure. The `__xae_b_` prefix is rejected in user source, so
/// the binding is unforgeable, and keeping the closure in the binding map (not in the type registry) leaves the
/// registry pure data that can cross an OS-thread actor snapshot.
pub fn xae_impl_fn_sym(tr: String, ty: String, m: String) -> Symbol {
    string_to_symbol(concat("__xae_b_impl:", tr, ":", ty, ":", m))
}

/// Reads the method-name set of one impl, or nil when the type does not implement the trait.
pub fn xae_lookup_impl(tr: String, ty: String, smap: Val) -> Val {
    smap.get(xae_impl_key(tr, ty))
}

/// Finds one method record #(name params ret eff self-idx arity) of a trait by lowercase method name.
pub fn xae_trait_method_rec(ms: Val, nm: String) -> Val {
    if (!pairp(ms)) {
        None
    } else if (al_at(head(ms), 0) == nm) {
        head(ms)
    } else if (xae_base_name(al_at(head(ms), 0)) == xae_base_name(nm)) {
        head(ms)
    } else {
        xae_trait_method_rec(tail(ms), nm)
    }
}

/// Impl targets are the five primitive type names, the Wave-T11 numeric types int and num, and any struct or data
/// type already declared.
pub fn xae_impl_target_ok_p(ty: String, smap: Val) -> bool {
    (
        (ty == "i64") ||
        (
            (ty == "f64") ||
            (
                (ty == "str") ||
                (
                    (ty == "sym") ||
                    (
                        (ty == "bool") ||
                        (
                            (ty == "int") ||
                            (
                                (ty == "num") ||
                                (
                                    (!((smap.get(string_to_symbol(concat("__stype:", ty)))).is_none())) ||
                                    (!((smap.get(string_to_symbol(concat("__dtype:", ty)))).is_none()))
                                )
                            )
                        )
                    )
                )
            )
        )
    )
}

/// Maps a struct tag symbol or ADT variant tag integer back to the declared type name used for impl lookup.
pub fn xae_trait_tag_tyname(tg: Val, smap: Val) -> String {
    if symbolp(tg) {
        let s = string_downcase(tg.to_string());
        if ((s.len() > 9) &&
            ((&s[0..9] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__struct_")) {
            (&s[9..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else {
            "vec"
        }
    } else if (numberp(tg) && (!f64p(tg)) && al_truthy(&(xae_fix61p(tg))) && (tg >= 1000)) {
        let base = (tg - al_mod((tg - 1000), 64));
        let nm = smap.get(string_to_symbol(concat("__data_base:", base.to_string())));
        if stringp(nm) {
            nm
        } else {
            "vec"
        }
    } else {
        "vec"
    }
}

/// Concrete type name a value dispatches on: the five primitives plus the declared struct/data type of a tagged
/// instance (a BigInt names int). t and nil dispatch as bool (never as sym), matching the typechecker's view of
/// boolean literals. A persistent vector names pvec, never vec, since the compiler types it `(pvec T)`.
pub fn xae_trait_val_tyname(v: Val, smap: Val) -> String {
    if v.is_none() {
        "bool"
    } else if al_eq(v, true) {
        "bool"
    } else if f64p(v) {
        "f64"
    } else if numberp(v) {
        if al_truthy(&(xae_fix61p(v))) {
            "i64"
        } else {
            "int"
        }
    } else if stringp(v) {
        "str"
    } else if symbolp(v) {
        "sym"
    } else if al_truthy(&(xae_raw_struct_p(v))) {
        let iv = xae_raw_struct_inner(v);
        if (iv.len() >= 1) {
            xae_trait_tag_tyname(al_at(iv, 0), smap)
        } else {
            xae_type_name(v)
        }
    } else if (al_truthy(&(xae_plain_vec_p(v))) && al_truthy(&(pvecp(v)))) {
        "pvec"
    } else if al_truthy(&(xae_plain_vec_p(v))) {
        if (v.len() >= 1) {
            xae_trait_tag_tyname(al_at(v, 0), smap)
        } else {
            xae_type_name(v)
        }
    } else {
        xae_type_name(v)
    }
}

/// Wave-T11 most-specific-impl rule. A value may dispatch to several impl keys; the candidates are listed most
/// specific first and the first registered impl wins: an exact i64 or f64 impl beats int, int beats num (a BigInt
/// starts at int and falls back to an i64 impl last, whose parameter guard then reports the i64 overflow as before),
/// nil is a bool before it is the empty list, and a cons is a list (only when it is a proper list, see
/// xae-trait-cand-ok-p) before it is a pair. A persistent vector is only a pvec: as in compiled code, an impl over
/// `(vec a)` never answers it.
pub fn xae_trait_val_cands(v: Val, smap: Val) -> Val {
    if v.is_none() {
        vec!["bool", "list"]
    } else if al_eq(v, true) {
        vec!["bool"]
    } else if f64p(v) {
        vec!["f64", "num"]
    } else if numberp(v) {
        if al_truthy(&(xae_fix61p(v))) {
            vec!["i64", "int", "num"]
        } else {
            vec!["int", "num", "i64"]
        }
    } else if stringp(v) {
        vec!["str"]
    } else if symbolp(v) {
        vec!["sym"]
    } else if pairp(v) {
        vec!["list", "pair"]
    } else {
        vec![xae_trait_val_tyname(v, smap)]
    }
}

/// Whether candidate key `c` really applies to the value: the list key takes nil and a cons whose cdr is nil or another
/// cons (one step, O(1), the same shallow view the `list` parameter guard takes), so a dotted `(cons 1 2)` is a pair.
pub fn xae_trait_cand_ok_p(c: String, v: Val) -> bool {
    ((!(c == "list")) || ((!pairp(v)) || (tail(v).is_none() || pairp(tail(v)))))
}

/// First candidate key with a registered impl of the trait that applies to the runtime value, or nil.
pub fn xae_trait_pick_impl_val(tr: String, cands: Val, v: Val, smap: Val) -> Val {
    if (!pairp(cands)) {
        None
    } else if ((!((xae_lookup_impl(tr, head(cands), smap)).is_none())) &&
        al_truthy(&(xae_trait_cand_ok_p(head(cands), v)))) {
        head(cands)
    } else {
        xae_trait_pick_impl_val(tr, tail(cands), v, smap)
    }
}

/// Static mirror of xae-trait-val-cands: the impl keys a value statically typed `ty` may select, most specific first.
pub fn xae_trait_name_cands(ty: String) -> Val {
    if (ty == "i64") {
        vec!["i64", "int", "num"]
    } else if (ty == "int") {
        vec!["int", "num"]
    } else if (ty == "f64") {
        vec!["f64", "num"]
    } else {
        vec![ty]
    }
}

/// First candidate key holding a registered impl of the trait, or nil when none does.
pub fn xae_trait_pick_impl(tr: String, cands: Val, smap: Val) -> Val {
    if (!pairp(cands)) {
        None
    } else if (!((xae_lookup_impl(tr, head(cands), smap)).is_none())) {
        head(cands)
    } else {
        xae_trait_pick_impl(tr, tail(cands), smap)
    }
}

/// Impl key a statically typed value selects for a trait under the most-specific rule, or nil.
pub fn xae_trait_resolve_name(tr: String, ty: String, smap: Val) -> Val {
    xae_trait_pick_impl(tr, xae_trait_name_cands(ty), smap)
}

/// Impl key a runtime value selects for a trait under the most-specific rule, or nil.
pub fn xae_trait_resolve_val(tr: String, v: Val, smap: Val) -> Val {
    xae_trait_pick_impl_val(tr, xae_trait_val_cands(v, smap), v, smap)
}

/// Static numeric subtype order of type names (i64 <: int <: num, f64 <: num); any other name is only itself.
pub fn xae_tyname_sub_p(a: String, b: String) -> bool {
    (
        (a == b) ||
        (
            ((b == "int") && (a == "i64")) ||
            ((b == "num") && ((a == "i64") || ((a == "int") || (a == "f64"))))
        )
    )
}

/// Least upper bound of two type names in that order, or "" when they do not join (i64 and f64 stay a conflict).
pub fn xae_tyname_join(a: String, b: String) -> String {
    if al_truthy(&(xae_tyname_sub_p(a, b))) {
        b
    } else if al_truthy(&(xae_tyname_sub_p(b, a))) {
        a
    } else {
        ""
    }
}

/// Whether a runtime value may stand where a trait signature demands type key `want`. An i64 slot takes any exact
/// integer so the impl's own parameter guard still reports a BigInt with the i64 overflow message.
pub fn xae_trait_val_fits_p(v: Val, want: String, smap: Val) -> bool {
    al_or(
        if al_truthy(&(xae_eff_member_p(want, xae_trait_val_cands(v, smap)))) {
            xae_trait_cand_ok_p(want, v)
        } else {
            None
        },
        || ((want == "i64") && numberp(v))
    )
}

/// Impl key of one argument for a trait: the impl it selects, else its own runtime type name.
pub fn xae_trait_arg_key(tr: String, v: Val, smap: Val) -> String {
    let k = xae_trait_resolve_val(tr, v, smap);
    if k.is_none() {
        xae_trait_val_tyname(v, smap)
    } else {
        k
    }
}

/// Joins the impl keys of every argument a trait method declares with the trait's type variable, or "" on conflict.
pub fn xae_trait_join_keys(ps: Val, args: Val, tp: String, tr: String, smap: Val, acc: String) -> String {
    if ((!pairp(ps)) || (!pairp(args))) {
        acc
    } else {
        let p = head(ps);
        if (pairp(p) &&
            pairp(tail(p)) &&
            symbolp(head(tail(p))) &&
            (!head(tail(p)).is_none()) &&
            (string_downcase(head(tail(p)).to_string()) == tp)) {
            let k = xae_trait_arg_key(tr, head(args), smap);
            let j = (if (acc == "") { k } else { xae_tyname_join(acc, k) });
            if (j == "") {
                ""
            } else {
                xae_trait_join_keys(tail(ps), tail(args), tp, tr, smap, j)
            }
        } else {
            xae_trait_join_keys(tail(ps), tail(args), tp, tr, smap, acc)
        }
    }
}

/// Wave-T11 order-independent dispatch: the impl is chosen from every argument declared with the trait's type
/// variable, joining their keys with the most-specific join of xae-tcon-bind-loop (fixnum with BigInt selects int,
/// an int or i64 with an f64 under a num impl selects num). When the keys do not join (or the join has no impl) the
/// self argument decides, and the argument checks then report the mismatch. Returns nil when no impl applies.
/// Fast trait dispatch helper reusing pre-fetched `trec` to avoid duplicate trait registry lookups and symbol interning.
pub fn xae_trait_disp_key_trec(trec: Val, tr: String, m: String, self_: i64, arg_vals: Val, smap: Val) -> Val {
    let rec = (if trec.is_none() { None } else { xae_trait_method_rec(al_at(trec, 2), m) });
    let j = if rec.is_none() {
        ""
    } else {
        xae_trait_join_keys(al_at(rec, 1), arg_vals, al_at(trec, 1), tr, smap, "")
    };
    if ((!(j == "")) && (!((xae_lookup_impl(tr, j, smap)).is_none()))) {
        j
    } else {
        xae_trait_resolve_val(tr, nth(self_, arg_vals), smap)
    }
}

/// Resolves the concrete impl type name for a trait method call via `xae-lookup-trait` and `xae-trait-disp-key-trec`.
pub fn xae_trait_disp_key(tr: String, m: String, self_: i64, arg_vals: Val, smap: Val) -> Val {
    xae_trait_disp_key_trec(xae_lookup_trait(tr, smap), tr, m, self_, arg_vals, smap)
}

/// Registry key of a parameterized impl's element constraints #(kind position-names position-traits).
pub fn xae_impl_par_key(tr: String, ty: String) -> Symbol {
    string_to_symbol(concat("__impl_par:", tr, ":", ty))
}

/// Rejects a value at one parameterized-impl position whose type lacks an impl of a constraint trait, then checks the
/// selected impl's own element constraints, so `(list (list Point))` is validated down its head elements.
pub fn xae_trait_sat_chk(v: Val, tpn: String, traits: Val, tr: String, key: String, smap: Val) -> bool {
    if (!pairp(traits)) {
        true
    } else {
        let k = xae_trait_resolve_val(head(traits), v, smap);
        if k.is_none() {
            xae_raise(concat("Type error: type ", xae_trait_val_tyname(v, smap), " does not implement trait ", head(traits), " (required by type parameter ", tpn, " of impl ", tr, " for ", key, ")"))
        } else {
            xae_trait_par_chk(head(traits), k, v, smap);
            xae_trait_sat_chk(v, tpn, tail(traits), tr, key, smap)
        }
    }
}

/// First value of a host map or wrapped nan-map (enumerating its keys), or the unbound sentinel when it is empty.
pub fn xae_map_first_val(m: Val) -> Val {
    let ks = map_keys((if al_truthy(&(xae_nan_map_p(m))) { xae_nan_map_base(m) } else { m }));
    if pairp(ks) {
        (if al_truthy(&(xae_nan_map_p(m))) { xae_nan_map_base(m) } else { m }).get(head(ks))
    } else if (al_truthy(&(xae_nan_map_p(m))) && pairp(xae_nan_map_entries(m))) {
        tail(head(xae_nan_map_entries(m)))
    } else {
        xae_unbound_sentinel
    }
}

/// Head element a container-shaped slot is probed through (list car, vec/pvec slot 0, first map value), or the unbound
/// sentinel for an empty or mis-shaped container.
pub fn xae_trait_desc_head(kind: Symbol, x: Val) -> Val {
    if al_eq(kind, sym("list")) {
        if pairp(x) {
            head(x)
        } else {
            xae_unbound_sentinel
        }
    } else if al_eq(kind, sym("map")) {
        if al_truthy(&(xae_mapp(x))) {
            xae_map_first_val(x)
        } else {
            xae_unbound_sentinel
        }
    } else if al_truthy(&(pvecp(x))) {
        al_vec_get_or(x, 0, xae_unbound_sentinel)
    } else if (al_truthy(&(xae_plain_vec_p(x))) && (x.len() > 0)) {
        al_at(x, 0)
    } else {
        xae_unbound_sentinel
    }
}

/// Checks one slot value against its descriptor (see xae-gslot-desc). Directly typed positions (a bare parameter,
/// `(? u)`, the car and cdr of `(pair ...)`, tuple slots) are checked in full; a list/vec/pvec/map-valued position
/// probes only its head element (O(1) in its length); a later element is checked when dispatch reaches it.
pub fn xae_trait_desc_chk(x: Val, d: Val, names: Val, trss: Val, tr: String, key: String, smap: Val) -> bool {
    if (numberp(d) && (d >= 0)) {
        xae_trait_sat_chk(x, nth(d, names), nth(d, trss), tr, key, smap)
    } else if (!pairp(d)) {
        true
    } else if al_eq(head(d), sym("opt")) {
        if x.is_none() {
            true
        } else {
            xae_trait_desc_chk(x, tail(d), names, trss, tr, key, smap)
        }
    } else if al_eq(head(d), sym("pair")) {
        if pairp(x) {
            if al_truthy(&(xae_trait_desc_chk(head(x), head(tail(d)), names, trss, tr, key, smap))) {
                xae_trait_desc_chk(tail(x), tail(tail(d)), names, trss, tr, key, smap)
            } else {
                None
            }
        } else {
            true
        }
    } else if al_eq(head(d), sym("tup")) {
        if al_truthy(&(xae_plain_vec_p(x))) {
            xae_trait_tup_chk(x, 0, tail(d), names, trss, tr, key, smap)
        } else {
            true
        }
    } else {
        let h = xae_trait_desc_head(head(d), x);
        if al_eq(h, xae_unbound_sentinel) {
            true
        } else {
            xae_trait_desc_chk(h, tail(d), names, trss, tr, key, smap)
        }
    }
}

/// Checks the slots of a tuple value against per-position descriptors.
pub fn xae_trait_tup_chk(x: Val, i: i64, ds: Val, names: Val, trss: Val, tr: String, key: String, smap: Val) -> bool {
    if ((!pairp(ds)) || (i >= x.len())) {
        true
    } else {
        if al_truthy(&(xae_trait_desc_chk(al_at(x, i), head(ds), names, trss, tr, key, smap))) {
            xae_trait_tup_chk(x, al_wrap((i + 1)), tail(ds), names, trss, tr, key, smap)
        } else {
            None
        }
    }
}

/// Checks the field slots of a generic struct/ADT instance from slot i against their descriptors.
pub fn xae_trait_slots_chk(v: Val, descs: Val, i: i64, names: Val, trss: Val, tr: String, key: String, smap: Val) -> bool {
    if ((!pairp(descs)) || (i >= v.len())) {
        true
    } else {
        if al_truthy(&(xae_trait_desc_chk(al_at(v, i), head(descs), names, trss, tr, key, smap))) {
            xae_trait_slots_chk(v, tail(descs), al_wrap((i + 1)), names, trss, tr, key, smap)
        } else {
            None
        }
    }
}

/// Element-constraint check of a generic struct or ADT value through its `__gslots:` descriptors.
pub fn xae_trait_user_par_chk(v: Val, key: String, names: Val, trss: Val, tr: String, smap: Val) -> bool {
    let gs = smap.get(string_to_symbol(concat("__gslots:", key)));
    if (gs.is_none() || (!al_truthy(&(xae_plain_vec_p(v)))) || (v.len() < 1)) {
        true
    } else if al_eq(al_at(gs, 0), sym("struct")) {
        xae_trait_slots_chk(v, al_at(gs, 1), 1, names, trss, tr, key, smap)
    } else {
        let tg = al_at(v, 0);
        let dt = smap.get(string_to_symbol(concat("__dtype:", key)));
        if (numberp(tg) && (!f64p(tg)) && pairp(dt) && (tg >= head(dt)) && (tg < (head(dt) + tail(dt)))) {
            xae_trait_slots_chk(v, nth((tg - head(dt)), al_at(gs, 1)), 1, names, trss, tr, key, smap)
        } else {
            true
        }
    }
}

/// Validates, for one value a trait dispatches through impl `key`, the element constraints of that impl and of the
/// impls the trait's supertraits select for the same value (so a `(Ord (list e))` call also meets the constraints of
/// the `(Eq (list e))` impl its supertrait needs). Wave-T11 rule: each dispatch to a parameterized impl checks the
/// values in directly typed positions in full and only the first element of each list, vector, pvec or map-valued
/// position (recursively through nested parameterized impls), so the check is O(1) in container length; any later
/// element of the wrong type is rejected when a trait method is dispatched on it. An empty container is vacuously valid.
pub fn xae_trait_par_chk(tr: String, key: String, v: Val, smap: Val) -> bool {
    let par = smap.get(xae_impl_par_key(tr, key));
    if par.is_none() {
        true;
    } else {
        let kind = al_at(par, 0);
        let names = al_at(par, 1);
        let trss = al_at(par, 2);
        if (kind == "list") {
            xae_trait_desc_chk(v, cons(sym("list"), 0), names, trss, tr, key, smap);
        } else if ((kind == "vec") || (kind == "pvec")) {
            xae_trait_desc_chk(v, cons(sym("vec"), 0), names, trss, tr, key, smap);
        } else if (kind == "?") {
            xae_trait_desc_chk(v, cons(sym("opt"), 0), names, trss, tr, key, smap);
        } else if (kind == "pair") {
            xae_trait_desc_chk(v, cons(sym("pair"), cons(0, 1)), names, trss, tr, key, smap);
        } else {
            xae_trait_user_par_chk(v, key, names, trss, tr, smap);
        }
    }
    xae_trait_super_par_chk(xae_trait_supers_of(tr, smap), v, smap)
}

/// Direct supertraits of a declared trait (nil for an unknown one).
pub fn xae_trait_supers_of(tr: String, smap: Val) -> Val {
    let trec = xae_lookup_trait(tr, smap);
    if (vecp(trec) && (trec.len() >= 4)) {
        al_at(trec, 3)
    } else {
        None
    }
}

/// Runs the element-constraint check of the impl each supertrait selects for the value (a missing supertrait impl is
/// reported by the end-of-program supertrait audit instead).
pub fn xae_trait_super_par_chk(sups: Val, v: Val, smap: Val) -> bool {
    if (!pairp(sups)) {
        true
    } else {
        let k = xae_trait_resolve_val(head(sups), v, smap);
        if k.is_none() {
            true;
        } else {
            xae_trait_par_chk(head(sups), k, v, smap);
        }
        xae_trait_super_par_chk(tail(sups), v, smap)
    }
}

/// Concrete type one trait method parameter demands at a dispatched call, or "" when the evaluator cannot compare
/// it against a runtime value: the trait's own type parameter resolves to the impl target, a bare primitive or
/// declared struct/data name stands for itself, and anything else (container, fn type, alias) is left to the
/// ordinary parameter guard.
pub fn xae_trait_param_want(pty: Val, tp: String, ty: String, smap: Val) -> String {
    if ((!symbolp(pty)) || pty.is_none()) {
        ""
    } else {
        let nm = string_downcase(pty.to_string());
        if (nm == tp) {
            ty
        } else if (!((xae_lookup_alias(nm, smap)).is_none())) {
            ""
        } else if al_truthy(&(xae_impl_target_ok_p(nm, smap))) {
            nm
        } else {
            ""
        }
    }
}

/// Rejects an argument whose runtime type cannot stand where the trait signature demands at a dispatched call: one
/// argument picks the impl, every comparable parameter must then fit the instantiated signature, and every
/// argument at the impl's own type is checked against a parameterized impl's element constraints.
pub fn xae_trait_chk_arg_loop(ps: Val, args: Val, tp: String, ty: String, tr: String, m: String, i: i64, smap: Val) -> bool {
    if ((!pairp(ps)) || (!pairp(args))) {
        true
    } else {
        let p = head(ps);
        let v = head(args);
        let want = if (pairp(p) && pairp(tail(p))) {
            xae_trait_param_want(head(tail(p)), tp, ty, smap)
        } else {
            ""
        };
        if (want == "") {
            xae_trait_chk_arg_loop(tail(ps), tail(args), tp, ty, tr, m, al_wrap((i + 1)), smap)
        } else if (!(al_truthy(&(xae_trait_val_fits_p(v, want, smap))))) {
            xae_raise(concat("Type error: argument ", i.to_string(), " of trait method ", m, " expects ", want, " but got ", xae_trait_val_tyname(v, smap)))
        } else {
            if (want == ty) {
                xae_trait_par_chk(tr, ty, v, smap);
            } else {
                true;
            }
            xae_trait_chk_arg_loop(tail(ps), tail(args), tp, ty, tr, m, al_wrap((i + 1)), smap)
        }
    }
}

/// Gives a dispatched trait-method call the typechecker's argument-type diagnostic instead of the generic
/// parameter guard, so `alien-eval` rejects a mixed-type call with the same message the compiler emits.
/// Fast argument-type check reusing pre-fetched `trec` to skip redundant trait table interning.
pub fn xae_trait_chk_arg_tys_trec(trec: Val, tr: String, m: String, ty: String, arg_vals: Val, smap: Val) -> bool {
    if trec.is_none() {
        true
    } else {
        let rec = xae_trait_method_rec(al_at(trec, 2), m);
        if rec.is_none() {
            true
        } else {
            xae_trait_chk_arg_loop(al_at(rec, 1), arg_vals, al_at(trec, 1), ty, tr, m, 1, smap)
        }
    }
}

/// Checks dispatched trait-method arguments against the trait signature, delegating to `xae-trait-chk-arg-tys-trec`.
pub fn xae_trait_chk_arg_tys(tr: String, m: String, ty: String, arg_vals: Val, smap: Val) -> bool {
    xae_trait_chk_arg_tys_trec(xae_lookup_trait(tr, smap), tr, m, ty, arg_vals, smap)
}

/// Wraps a trait method in a dispatcher descriptor closure with pre-interned trait registry key and method symbol.
pub fn xae_make_trait_disp(tr: String, m: String, self_: i64, ar: i64) -> XaeCallable {
    let desc = vec![sym("xae-trait-disp"), tr, m, self_, ar, xae_trait_key(tr), string_to_symbol(m)];
    (|| {
        desc
    })
}

/// Validates the `(Name a)` header of a trait declaration, returning (values lowercase-name tparam).
pub fn xae_parse_trait_hdr(hdr: Val, smap: Val) -> Val {
    if ((!pairp(hdr)) ||
        (!al_truthy(&(xae_proper_list_p(hdr)))) ||
        (!symbolp(head(hdr))) ||
        head(hdr).is_none()) {
        xae_raise("Trait error: expected (trait (Name a) (method ((x a) ...) -> T) ...)")
    } else {
        let raw = head(hdr).to_string();
        let _sp = xae_t15_chk_no_lead_space(raw);
        let low = string_downcase(raw);
        let one = (
            (xae_proper_list_len_loop(hdr, 0) == 2) &&
            (symbolp(head(tail(hdr))) && (!head(tail(hdr)).is_none()))
        );
        let tplow = (if al_truthy(&(one)) { string_downcase(head(tail(hdr)).to_string()) } else { "" });
        if (!al_truthy(&(one))) {
            xae_raise(concat("Trait error: trait ", low, " expects exactly 1 type parameter"))
        } else if al_truthy(&(xae_sym_bang_p(head(tail(hdr))))) {
            xae_raise(concat("Trait error: effect parameters are not supported in the header of trait ", low))
        } else if al_truthy(&(xae_known_type_sym_p(head(tail(hdr))))) {
            xae_raise(concat("Trait error: invalid type parameter ", tplow, " in trait ", low))
        } else if (al_truthy(&(xae_sym_bang_p(head(hdr)))) ||
            al_truthy(&(xae_user_type_name_clash_p(string_to_symbol(xae_base_name(low))))) ||
            al_truthy(&(xae_t15_kw_sym_p(xae_base_name(low)))) ||
            (!al_truthy(&(xae_qual_name_ok_p(low))))) {
            xae_raise(concat("Trait error: invalid trait name ", low))
        } else if (!((xae_lookup_trait(low, smap)).is_none())) {
            xae_raise(concat("Trait error: duplicate trait ", low))
        } else if ((!((smap.get(string_to_symbol(concat("__stype:", low)))).is_none())) ||
            (!((smap.get(string_to_symbol(concat("__dtype:", low)))).is_none())) ||
            (!((xae_lookup_alias(low, smap)).is_none()))) {
            xae_raise(concat("Trait error: trait ", low, " conflicts with an existing type"))
        } else {
            (low, tplow)
        }
    }
}

/// Index of the first parameter declared with the trait's own type parameter (the dispatch position), or -1.
pub fn xae_trait_self_idx(ps: Val, tp: String, i: i64) -> i64 {
    if (!pairp(ps)) {
        -1
    } else if (pairp(head(ps)) &&
        pairp(tail(head(ps))) &&
        symbolp(head(tail(head(ps)))) &&
        (!head(tail(head(ps))).is_none()) &&
        (string_downcase(head(tail(head(ps))).to_string()) == tp)) {
        i
    } else {
        xae_trait_self_idx(tail(ps), tp, al_wrap((i + 1)))
    }
}

/// Validates every `(name type)` entry of a trait method signature inside the trait's type-parameter scope.
pub fn xae_trait_chk_params(ps: Val, mlow: String, tname: String, smap: Val, tpset: Val) -> Val {
    if ps.is_none() {
        true
    } else if (!pairp(ps)) {
        xae_raise(concat("Trait error: malformed parameter list of method ", mlow, " in trait ", tname))
    } else {
        let p = head(ps);
        if ((!pairp(p)) ||
            (!(xae_proper_list_len_loop(p, 0) == 2)) ||
            (!symbolp(head(p))) ||
            head(p).is_none()) {
            xae_raise(concat("Trait error: method ", mlow, " of trait ", tname, " requires typed parameters ((x a) ...)"))
        } else {
            xae_validate_and_expand_ret_type(head(tail(p)), smap, tpset, HashMap::new());
            xae_trait_chk_params(tail(ps), mlow, tname, smap, tpset)
        }
    }
}

/// Tests whether a datum is a capability clause: a `!cap` symbol or a list headed by one.
pub fn xae_trait_cap_form_p(x: Val) -> bool {
    al_or(xae_sym_bang_p(x), || (if pairp(x) { xae_sym_bang_p(head(x)) } else { None }))
}

/// Validates the `(requires e)` / `(ensures e)` / `(decreases e ...)` clauses that may follow a trait method's return
/// type and effect clause, with the compiler's diagnostic for anything else.
pub fn xae_trait_chk_contracts(cs: Val, mlow: String, tname: String) -> bool {
    if (!pairp(cs)) {
        true
    } else if (pairp(head(cs)) &&
        al_truthy(&(xae_proper_list_p(head(cs)))) &&
        symbolp(head(head(cs))) &&
        pairp(tail(head(cs))) &&
        al_truthy(&({
            let h = string_downcase(head(head(cs)).to_string());
            ((h == "requires") || ((h == "ensures") || (h == "decreases")))
        }))) {
        xae_trait_chk_contracts(tail(cs), mlow, tname)
    } else {
        xae_raise(concat("Trait error: method ", mlow, " of trait ", tname, " has a malformed effect clause"))
    }
}

/// Parses one `(m ((x a) ...) -> T [!eff] [contracts ...])` trait method signature into
/// #(name params ret eff self-idx arity contracts), rejecting duplicates, names another trait already owns, and
/// signatures with no dispatchable parameter. Refined parameters and returns are kept at their base types with their
/// predicates moved into the contracts every impl inherits (`xae-t12-trait-sig`).
pub fn xae_parse_trait_method(msig: Val, tname: String, tp: String, seen: Val, smap: Val) -> Val {
    let n = xae_proper_list_len_loop(msig, 0);
    if ((!pairp(msig)) || (!symbolp(head(msig))) || head(msig).is_none()) {
        xae_raise(concat("Trait error: malformed method signature in trait ", tname))
    } else {
        let mraw = head(msig).to_string();
        let mlow = string_downcase(mraw);
        let params = (if (n >= 2) { head(tail(msig)) } else { None });
        let arrow = (if (n >= 3) { nth(2, msig) } else { None });
        let ret = (if (n >= 4) { nth(3, msig) } else { None });
        let tail_2 = (if (n >= 4) { tail(tail(tail(tail(msig)))) } else { None });
        let has_eff = (if pairp(tail_2) { xae_trait_cap_form_p(head(tail_2)) } else { None });
        let eff = (if al_truthy(&(has_eff)) { head(tail_2) } else { None });
        let ctrs = (if al_truthy(&(has_eff)) { tail(tail_2) } else { tail_2 });
        let tpset = xae_tparam_set(vec![tp], HashMap::new());
        let owner = xae_trait_of_method(mlow, smap);
        if ((mraw.len() == 0) ||
            (!al_truthy(&(xae_qual_name_ok_p(mlow)))) ||
            al_truthy(&(xae_sym_bang_p(head(msig))))) {
            xae_raise(concat("Trait error: invalid method name ", mlow, " in trait ", tname))
        } else if seen.contains_key(mlow) {
            xae_raise(concat("Trait error: duplicate method ", mlow, " in trait ", tname))
        } else if (!owner.is_none()) {
            xae_raise(concat("Trait error: method ", mlow, " of trait ", tname, " collides with trait ", owner))
        } else if ((n < 4) || (!symbolp(arrow)) || (!(string_downcase(arrow.to_string()) == "->"))) {
            xae_raise(concat("Trait error: method ", mlow, " of trait ", tname, " must declare a return type"))
        } else if (xae_proper_list_len_loop(params, 0) < 1) {
            xae_raise(concat("Trait error: method ", mlow, " of trait ", tname, " requires at least 1 parameter"))
        } else if al_truthy(&(xae_params_bind_result_p(params))) {
            xae_raise(concat("Trait error: method ", mlow, " of trait ", tname, " may not name a parameter result (result names the return value in contracts)"))
        } else {
            let _rn = xae_chk_reserved_name(string_to_symbol(mlow));
            let _ct = xae_trait_chk_contracts(ctrs, mlow, tname);
            let _ef = xae_t18b_chk_method_eff(eff, HashMap::new(), mlow, tname);
            let _uq = xae_trait_chk_unique(params, ret, mlow, tname);
            let _pc = xae_trait_chk_params(params, mlow, tname, smap, tpset);
            let _rt = xae_validate_and_expand_ret_type(
                head(xae_split_ret_refinement(ret, smap, tpset)),
                smap,
                tpset,
                HashMap::new()
            );
            let self_ = xae_trait_self_idx(params, tp, 0);
            if (self_ < 0) {
                xae_raise(concat("Trait error: method ", mlow, " of trait ", tname, " must take a parameter of type ", tp))
            } else {
                let ds = xae_t12_trait_sig(params, ret, ctrs, smap, tpset);
                vec![
                    mlow,
                    al_at(ds, 0),
                    al_at(ds, 1),
                    eff,
                    self_,
                    xae_proper_list_len_loop(params, 0),
                    al_at(ds, 2)
                ]
            }
        }
    }
}

/// Splits the leading `(requires e)` / `(ensures e)` / `(decreases e ...)` clauses off a default method's body.
pub fn xae_trait_split_ctrs(xs: Val, acc: Val) -> Val {
    if (pairp(xs) &&
        pairp(head(xs)) &&
        symbolp(head(head(xs))) &&
        (!head(head(xs)).is_none()) &&
        al_truthy(&({
            let h = string_downcase(head(head(xs)).to_string());
            ((h == "requires") || ((h == "ensures") || (h == "decreases")))
        }))) {
        xae_trait_split_ctrs(tail(xs), cons(head(xs), acc))
    } else {
        (reverse(acc), xs)
    }
}

/// Parses a Wave-T11 default method `(def m ((x a) ...) -> R [!eff] [contracts ...] body ...)`: its signature gets
/// every check a bodyless one gets, its body is validated in the trait's type scope, and the record gains slot 7
/// #(effect-clause-list body) that an impl omitting the method inherits. A capability form right after the return
/// type is always the effect clause, so `(def m ((x a)) -> i64 !io)` is a default with no body.
pub fn xae_parse_trait_default(dform: Val, tname: String, tp: String, seen: Val, smap: Val) -> Val {
    if ((xae_proper_list_len_loop(dform, 0) < 3) ||
        (!symbolp(head(tail(dform)))) ||
        head(tail(dform)).is_none()) {
        xae_raise(concat("Trait error: default method of trait ", tname, " expects (def <method> ((x a) ...) -> R body ...)"))
    } else {
        let after = tail(tail(tail(dform)));
        let tail_2 = (if (pairp(after) && pairp(tail(after))) { tail(tail(after)) } else { None });
        let has_eff = (if pairp(tail_2) { xae_trait_cap_form_p(head(tail_2)) } else { None });
        let eff_l = (if al_truthy(&(has_eff)) { vec![head(tail_2)] } else { None });
        let rest = (if al_truthy(&(has_eff)) { tail(tail_2) } else { tail_2 });
        let (ctrs, body) = xae_trait_split_ctrs(rest, None);
        let sig = append(vec![head(tail(dform)), nth(2, dform)], append(xae_list_head(after, 2), append(eff_l, ctrs)));
        let rec = xae_parse_trait_method(sig, tname, tp, seen, smap);
        if (!pairp(body)) {
            xae_raise(concat("Trait error: default method ", al_at(rec, 0), " of trait ", tname, " has no body"))
        } else {
            let _bv = xae_validate_exprs_types(body, smap, xae_tparam_set(vec![tp], HashMap::new()), HashMap::new());
            vec![
                al_at(rec, 0),
                al_at(rec, 1),
                al_at(rec, 2),
                al_at(rec, 3),
                al_at(rec, 4),
                al_at(rec, 5),
                al_at(rec, 6),
                vec![eff_l, body]
            ]
        }
    }
}

/// First n elements of a list (fewer when it is shorter).
pub fn xae_list_head(xs: Val, n: i64) -> Val {
    if ((n <= 0) || (!pairp(xs))) {
        None
    } else {
        cons(head(xs), xae_list_head(tail(xs), al_wrap((n - 1))))
    }
}

/// Parses every method signature or default method of a trait declaration in order, threading the duplicate set.
pub fn xae_parse_trait_methods(sigs: Val, tname: String, tp: String, seen: Val, smap: Val, acc: Val) -> Val {
    if sigs.is_none() {
        reverse(acc)
    } else if (!pairp(sigs)) {
        xae_raise(concat("Trait error: malformed method list in trait ", tname))
    } else {
        let rec = if (pairp(head(sigs)) && al_truthy(&(xae_impl_def_head_p(head(head(sigs)))))) {
            xae_parse_trait_default(head(sigs), tname, tp, seen, smap)
        } else {
            xae_parse_trait_method(head(sigs), tname, tp, seen, smap)
        };
        xae_parse_trait_methods(tail(sigs), tname, tp, map_put(seen, al_at(rec, 0), true), smap, cons(rec, acc))
    }
}

/// Registers each method of a newly declared trait: its owning-trait metadata plus a global dispatcher binding.
pub fn xae_trait_register_methods(ms: Val, tname: String, genv: Val) -> Val {
    if ms.is_none() {
        genv
    } else {
        let rec = head(ms);
        let mlow = al_at(rec, 0);
        let __th_1 = xae_genv_with_structs(genv, map_put(xae_genv_structs(genv), xae_trait_m_key(mlow), tname));
        let __th_2 = xae_env_define_global(
            string_to_symbol(mlow),
            xae_make_trait_disp(tname, mlow, al_at(rec, 4), al_at(rec, 5)),
            __th_1
        );
        xae_trait_register_methods(tail(ms), tname, __th_2)
    }
}

/// Rejects a trait method that would take over a special form or an existing global binding (a builtin, a
/// definition, an FFI import, a struct or ADT helper): its dispatcher would silently replace the binding, the
/// capture the compiler refuses with the same diagnostics.
pub fn xae_trait_chk_free(ms: Val, tname: String, genv: Val) -> Val {
    if (!pairp(ms)) {
        true
    } else {
        let mlow = al_at(head(ms), 0);
        let mbase = xae_base_name(mlow);
        let v = al_map_get_or(xae_genv_bindings(genv), string_to_symbol(mlow), xae_unbound_sentinel);
        let bv = al_map_get_or(xae_genv_bindings(genv), string_to_symbol(mbase), xae_unbound_sentinel);
        if (al_truthy(&(xae_mac_reserved_p(mbase))) ||
            (al_truthy(&(functionp(bv))) &&
                (!(al_eq(bv, xae_unbound_sentinel))) &&
                al_eq(al_at(bv(), 0), sym("xae-builtin"))) ||
            (al_truthy(&(functionp(v))) &&
                (!(al_eq(v, xae_unbound_sentinel))) &&
                al_eq(al_at(v(), 0), sym("xae-builtin")))) {
            xae_raise(concat("Trait error: method ", mlow, " of trait ", tname, " may not take the name of a builtin, special form or keyword"))
        } else if (!(al_eq(v, xae_unbound_sentinel))) {
            xae_raise(concat("Trait error: method ", mlow, " of trait ", tname, " collides with the definition of ", mlow, " in this unit"))
        } else {
            xae_trait_chk_free(tail(ms), tname, genv)
        }
    }
}

/// Fails closed when a trait method is not owned by the module declaring the trait: module flattening qualifies
/// every method of a trait declared inside `(module m ...)` with that module, so a method naming another one
/// could only come from a forged flattened form.
pub fn xae_trait_chk_method_mods(ms: Val, tname: String) -> bool {
    if (!pairp(ms)) {
        true
    } else if (xae_name_mod(al_at(head(ms), 0)) == xae_name_mod(tname)) {
        xae_trait_chk_method_mods(tail(ms), tname)
    } else {
        xae_raise(concat("Trait error: method ", al_at(head(ms), 0), " of trait ", tname, " is not owned by the module declaring the trait"))
    }
}

/// Recognizes the `:super` keyword that introduces a trait's supertrait clause.
pub fn xae_super_kw_p(x: Val) -> bool {
    (symbolp(x) && ((!x.is_none()) && (string_downcase(x.to_string()) == ":super")))
}

/// Method items of a trait body with its leading `:super <spec>` clause removed.
pub fn xae_trait_body_items(xs: Val) -> Val {
    if (pairp(xs) && al_truthy(&(xae_super_kw_p(head(xs))))) {
        if pairp(tail(xs)) {
            tail(tail(xs))
        } else {
            None
        }
    } else {
        xs
    }
}

/// Name symbol one trait body item declares: a signature's head, an associated type `(:type Name ...)`,
/// or a default `(def m ...)`'s method name, or nil.
pub fn xae_trait_item_head(m: Val) -> Val {
    if (!pairp(m)) {
        None
    } else if (symbolp(head(m)) &&
        (!head(m).is_none()) &&
        (string_downcase(head(m).to_string()) == ":type") &&
        pairp(tail(m)) &&
        symbolp(head(tail(m))) &&
        (!head(tail(m)).is_none())) {
        head(tail(m))
    } else if (al_truthy(&(xae_impl_def_head_p(head(m)))) &&
        pairp(tail(m)) &&
        symbolp(head(tail(m))) &&
        (!head(tail(m)).is_none())) {
        head(tail(m))
    } else if symbolp(head(m)) {
        head(m)
    } else {
        None
    }
}

/// Normalizes a `:super` spec, either one `(Eq a)` or a list `((Eq a) (Show a))`, into its list of entries.
pub fn xae_super_spec_entries(spec: Val) -> Val {
    if (pairp(spec) && symbolp(head(spec)) && (!head(spec).is_none())) {
        vec![spec]
    } else if (pairp(spec) && al_truthy(&(xae_proper_list_p(spec)))) {
        spec
    } else {
        None
    }
}

/// Validates each `(Name a)` supertrait entry (applied to the trait's own type parameter, no repeats) and returns the
/// lowercase supertrait names in declaration order.
pub fn xae_parse_super_entries(es: Val, tname: String, tp: String, seen: Val, acc: Val) -> Val {
    if (!pairp(es)) {
        reverse(acc)
    } else {
        let e = head(es);
        if (!(pairp(e) &&
            (xae_proper_list_len_loop(e, 0) == 2) &&
            symbolp(head(e)) &&
            (!head(e).is_none()) &&
            symbolp(head(tail(e))) &&
            (!head(tail(e)).is_none()))) {
            xae_raise(concat("Trait error: malformed supertrait ", xae_format_sexp(e), " in trait ", tname, " (expected (Super ", tp, "))"))
        } else {
            let sn = string_downcase(head(e).to_string());
            if (!(string_downcase(head(tail(e)).to_string()) == tp)) {
                xae_raise(concat("Trait error: supertrait ", sn, " of trait ", tname, " must be applied to type parameter ", tp))
            } else if seen.contains_key(sn) {
                xae_raise(concat("Trait error: duplicate supertrait ", sn, " in trait ", tname))
            } else {
                xae_parse_super_entries(tail(es), tname, tp, map_put(seen, sn, true), cons(sn, acc))
            }
        }
    }
}

/// Splits a trait body into (values supertrait-names method-items), parsing its optional leading `:super` clause.
pub fn xae_trait_split_super(body: Val, tname: String, tp: String) -> Val {
    if (pairp(body) && al_truthy(&(xae_super_kw_p(head(body))))) {
        if (!pairp(tail(body))) {
            xae_raise(concat("Trait error: :super of trait ", tname, " names no supertrait"))
        } else {
            let es = xae_super_spec_entries(head(tail(body)));
            if es.is_none() {
                xae_raise(concat("Trait error: malformed :super clause in trait ", tname))
            } else {
                (xae_parse_super_entries(es, tname, tp, HashMap::new(), None), tail(tail(body)))
            }
        }
    } else {
        (None, body)
    }
}

/// Rejects a supertrait naming the trait itself or a trait that is not declared. Declared traits form an acyclic
/// graph (each is registered after its supertraits), so a longer cycle is caught by xae-trait-order before any
/// trait runs and can only reach here as an undeclared name.
pub fn xae_trait_chk_supers(sups: Val, tname: String, smap: Val) -> bool {
    if (!pairp(sups)) {
        true
    } else if (head(sups) == tname) {
        xae_raise(concat("Trait error: supertrait cycle: ", tname, " -> ", tname))
    } else if (xae_lookup_trait(head(sups), smap)).is_none() {
        xae_raise(concat("Trait error: unknown supertrait ", head(sups), " of trait ", tname))
    } else {
        xae_trait_chk_supers(tail(sups), tname, smap)
    }
}

/// Audits every default method body of a newly registered trait for trait calls on its type parameter: the trait
/// itself and its transitive supertraits are granted, any other trait's method is the unconstrained-call error.
pub fn xae_trait_chk_defaults(ms: Val, tname: String, tp: String, sups: Val, smap: Val) -> bool {
    if (!pairp(ms)) {
        true
    } else if ((head(ms).len() >= 8) && vecp(al_at(head(ms), 7))) {
        xae_tcall_chk_body(al_at(al_at(head(ms), 7), 1), al_at(head(ms), 1), xae_tparam_set(vec![tp], HashMap::new()), vec![cons(tp, cons(tname, sups))], smap);
        xae_trait_chk_defaults(tail(ms), tname, tp, sups, smap)
    } else {
        xae_trait_chk_defaults(tail(ms), tname, tp, sups, smap)
    }
}

/// Evaluates a `(trait (Name a) [:super spec] (m ((x a) ...) -> T) (def d ((x a) ...) -> T body) ...)` declaration,
/// registering the trait record #(name tparam methods supertraits), its method signatures and default bodies, and
/// one dispatcher per method. A trait with supertraits may declare no methods of its own.
pub fn xae_eval_trait(args: Val, genv: Val) -> Val {
    if ((!pairp(args)) || (!al_truthy(&(xae_proper_list_p(args))))) {
        xae_raise("Trait error: expected (trait (Name a) (method ((x a) ...) -> T) ...)")
    } else if al_truthy(&(xae_t18b_trait_has_eff_p(args))) {
        xae_t18b_eval_trait(args, genv)
    } else if al_truthy(&(xae_t15_trait_needs_mp_p(args))) {
        xae_t15_eval_trait(args, genv)
    } else {
        let smap = xae_genv_structs(genv);
        let (tname, tp) = xae_parse_trait_hdr(head(args), smap);
        let (sups, items) = xae_trait_split_super(tail(args), tname, tp);
        if ((!pairp(items)) && sups.is_none()) {
            xae_raise(concat("Trait error: trait ", tname, " declares no methods"))
        } else {
            let _sp = xae_trait_chk_supers(sups, tname, smap);
            let ms = xae_parse_trait_methods(items, tname, tp, HashMap::new(), smap, None);
            let _mm = xae_trait_chk_method_mods(ms, tname);
            let _fr = xae_trait_chk_free(ms, tname, genv);
            let g1 = xae_genv_with_structs(
                genv,
                map_put(map_put(smap, sym("__xat_any_trait"), true), xae_trait_key(tname), vec![tname, tp, ms, sups])
            );
            let g2 = xae_trait_register_methods(ms, tname, g1);
            let _dc = xae_trait_chk_defaults(ms, tname, tp, sups, xae_genv_structs(g2));
            (string_to_symbol(tname), g2)
        }
    }
}

/// Substitutes a trait's type parameter with the impl's concrete type inside a surface type expression.
pub fn xae_subst_tparam(texpr: Val, tp: String, tysym: Val) -> Val {
    if (symbolp(texpr) && (!texpr.is_none()) && (string_downcase(texpr.to_string()) == tp)) {
        tysym
    } else if pairp(texpr) {
        cons(xae_subst_tparam(head(texpr), tp, tysym), xae_subst_tparam(tail(texpr), tp, tysym))
    } else {
        texpr
    }
}

/// Flattens a capability specification into the list of effect names it mentions.
pub fn xae_eff_names(c0: Val, acc: Val) -> Val {
    if c0.is_none() {
        acc
    } else if symbolp(c0) {
        cons(string_downcase(c0.to_string()), acc)
    } else if pairp(c0) {
        xae_eff_names(tail(c0), xae_eff_names(head(c0), acc))
    } else {
        acc
    }
}

/// Membership test over flattened effect names.
pub fn xae_eff_member_p(e: String, xs: Val) -> bool {
    if (!pairp(xs)) {
        None
    } else if (e == head(xs)) {
        true
    } else {
        xae_eff_member_p(e, tail(xs))
    }
}

/// Containment test over flattened effect names.
pub fn xae_eff_subset_p(as_: Val, bs: Val) -> bool {
    if (!pairp(as_)) {
        true
    } else if (!(al_truthy(&(xae_eff_member_p(head(as_), bs))))) {
        None
    } else {
        xae_eff_subset_p(tail(as_), bs)
    }
}

/// Compares two capability specifications as sets, so declaration order never decides agreement.
pub fn xae_eff_same_p(a: Val, b: Val) -> bool {
    let xs = xae_eff_names(a, None);
    let ys = xae_eff_names(b, None);
    (if al_truthy(&(xae_eff_subset_p(xs, ys))) { xae_eff_subset_p(ys, xs) } else { None })
}

/// Effect set of a capability specification or effect type argument: its effect names in source order with `!pure`
/// (no effect) dropped, so `!pure`, `()` and an absent clause all denote the empty set.
pub fn xae_eff_set(c0: Val) -> Val {
    xae_eff_drop_pure(reverse(xae_eff_names(c0, None)), None)
}

/// Removes `!pure` from a flattened effect-name list.
pub fn xae_eff_drop_pure(xs: Val, acc: Val) -> Val {
    if (!pairp(xs)) {
        reverse(acc)
    } else if (head(xs) == "!pure") {
        xae_eff_drop_pure(tail(xs), acc)
    } else {
        xae_eff_drop_pure(tail(xs), cons(head(xs), acc))
    }
}

/// Wave-T11 covariant effects: whether effect argument `a` (a value's) performs no effect outside `b` (the expected
/// position's).
pub fn xae_eff_sub_spec_p(a: Val, b: Val) -> bool {
    xae_eff_subset_p(xae_eff_set(a), xae_eff_set(b))
}

/// Case-insensitive structural identity of two type expressions (the pre-T11 impl signature comparison).
pub fn xae_ty_same_p(a: Val, b: Val) -> bool {
    (string_downcase(xae_format_sexp(a)) == string_downcase(xae_format_sexp(b)))
}

/// Pairwise xae-ty-flows-p over two type-argument lists of equal length.
pub fn xae_ty_list_flows_p(xs: Val, ys: Val, smap: Val) -> bool {
    if (xs.is_none() && ys.is_none()) {
        true
    } else if (pairp(xs) && pairp(ys)) {
        if al_truthy(&(xae_ty_flows_p(head(xs), head(ys), smap))) {
            xae_ty_list_flows_p(tail(xs), tail(ys), smap)
        } else {
            None
        }
    } else {
        None
    }
}

/// Registry key of the per-type-parameter variance list of a struct or data type ('co for an effect parameter that
/// occurs only in positive positions of its fields, 'inv otherwise; value type parameters are always 'inv).
pub fn xae_evar_key(nm: String) -> Symbol {
    string_to_symbol(concat("__eff_var:", nm))
}

/// Type-argument lists of one constructor under its variance list `vl`: an effect argument at a 'co position may widen
/// (subset), any other effect argument and every value type argument must match exactly.
pub fn xae_ty_args_flows_p(xs: Val, ys: Val, vl: Val) -> bool {
    if (xs.is_none() && ys.is_none()) {
        true
    } else if (pairp(xs) && pairp(ys)) {
        if al_truthy(&(if (al_truthy(&(xae_eff_arg_shape_p(head(xs)))) && al_truthy(&(xae_eff_arg_shape_p(head(ys))))) {
                if (pairp(vl) && al_eq(head(vl), sym("co"))) {
                    xae_eff_sub_spec_p(head(xs), head(ys))
                } else {
                    if al_truthy(&(xae_eff_sub_spec_p(head(xs), head(ys)))) {
                        xae_eff_sub_spec_p(head(ys), head(xs))
                    } else {
                        None
                    }
                }
            } else {
                xae_ty_same_p(head(xs), head(ys))
            })) {
            xae_ty_args_flows_p(tail(xs), tail(ys), (if pairp(vl) { tail(vl) } else { None }))
        } else {
            None
        }
    } else {
        None
    }
}

/// Flow check of `(fn (A ...) R [eff])` bodies: parameters are contravariant, the result covariant, and the effect
/// clause covariant (an absent clause is the empty effect set).
pub fn xae_fn_ty_flows_p(sa: Val, da: Val, smap: Val) -> bool {
    if pairp(sa) {
        if pairp(da) {
            if pairp(tail(sa)) {
                if pairp(tail(da)) {
                    if (head(sa).is_none() || pairp(head(sa))) {
                        if (head(da).is_none() || pairp(head(da))) {
                            if (xae_proper_list_len_loop(sa, 0) <= 3) {
                                if (xae_proper_list_len_loop(da, 0) <= 3) {
                                    if al_truthy(&(xae_ty_list_flows_p(head(da), head(sa), smap))) {
                                        if al_truthy(&(xae_ty_flows_p(head(tail(sa)), head(tail(da)), smap))) {
                                            xae_eff_sub_spec_p((if pairp(tail(tail(sa))) { head(tail(tail(sa))) } else { None }), (if pairp(tail(tail(da))) { head(tail(tail(da))) } else { None }))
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

/// Wave-T11 covariant `!e`: whether a value of type `src` may flow where type `dst` is expected. Types agree by
/// case-insensitive structure except that an effect argument may widen (src's effect set a subset of dst's) only at a
/// position the declared type's variance marks 'co (its effect parameter occurs only positively, xae-evar-of), and a
/// fn type is contravariant in its parameters and covariant in its result and effects; every other effect argument
/// and every value type argument stays invariant. A narrower effect set flows into a wider position, never the reverse.
pub fn xae_ty_flows_p(src: Val, dst: Val, smap: Val) -> bool {
    if (pairp(src) &&
        pairp(dst) &&
        symbolp(head(src)) &&
        symbolp(head(dst)) &&
        (!head(src).is_none()) &&
        (!head(dst).is_none()) &&
        al_truthy(&(xae_proper_list_p(src))) &&
        al_truthy(&(xae_proper_list_p(dst))) &&
        (string_downcase(head(src).to_string()) == string_downcase(head(dst).to_string()))) {
        let h = string_downcase(head(src).to_string());
        if ((h == "fn") || (h == "function")) {
            xae_fn_ty_flows_p(tail(src), tail(dst), smap)
        } else {
            xae_ty_args_flows_p(tail(src), tail(dst), smap.get(xae_evar_key(h)))
        }
    } else {
        xae_ty_same_p(src, dst)
    }
}

/// Union of two effect sets as an effect argument: `!pure` when empty, the single effect, or the effect list.
pub fn xae_eff_union_arg(a: Val, b: Val) -> Val {
    let xs = xae_pt_dedup(append(xae_eff_set(a), xae_eff_set(b)), None);
    if xs.is_none() {
        sym("!pure")
    } else if tail(xs).is_none() {
        string_to_symbol(head(xs))
    } else {
        xae_syms_of(xs, None)
    }
}

/// Interns a list of effect-name strings as symbols.
pub fn xae_syms_of(xs: Val, acc: Val) -> Val {
    if (!pairp(xs)) {
        reverse(acc)
    } else {
        xae_syms_of(tail(xs), cons(string_to_symbol(head(xs)), acc))
    }
}

/// Joins the type arguments of one constructor under its variance list: effect arguments at 'co positions union
/// their sets, every other argument must be identical (equal effect sets for an invariant effect argument);
/// returns the marker 'xae-no-join when one argument pair has no join.
pub fn xae_ty_list_join(xs: Val, ys: Val, vl: Val, acc: Val) -> Val {
    if (xs.is_none() && ys.is_none()) {
        reverse(acc)
    } else if (pairp(xs) && pairp(ys)) {
        let co = (pairp(vl) && al_eq(head(vl), sym("co")));
        let j = (if (al_truthy(&(xae_eff_arg_shape_p(head(xs)))) && al_truthy(&(xae_eff_arg_shape_p(head(ys))))) { if (al_truthy(&(co)) ||
                (al_truthy(&(xae_eff_sub_spec_p(head(xs), head(ys)))) &&
                    al_truthy(&(xae_eff_sub_spec_p(head(ys), head(xs)))))) {
            xae_eff_union_arg(head(xs), head(ys))
        } else {
            sym("xae-no-join")
        } } else { (if al_truthy(&(xae_ty_same_p(head(xs), head(ys)))) { head(xs) } else { sym("xae-no-join") }) });
        if al_eq(j, sym("xae-no-join")) {
            j
        } else {
            xae_ty_list_join(tail(xs), tail(ys), (if pairp(vl) { tail(vl) } else { None }), cons(j, acc))
        }
    } else {
        sym("xae-no-join")
    }
}

/// Wave-T11 join of two effect-parameterized types under covariant `!e`: effect arguments of a shared constructor
/// join to the union of their effect sets where the constructor's variance allows it ('co), value type arguments must
/// agree (invariant), and anything else (fn types included) joins only when identical. Returns 'xae-no-join when the
/// types have no join.
pub fn xae_ty_join(a: Val, b: Val, smap: Val) -> Val {
    if al_truthy(&(xae_ty_same_p(a, b))) {
        a
    } else if (pairp(a) &&
        pairp(b) &&
        symbolp(head(a)) &&
        symbolp(head(b)) &&
        (!head(a).is_none()) &&
        (!head(b).is_none()) &&
        al_truthy(&(xae_proper_list_p(a))) &&
        al_truthy(&(xae_proper_list_p(b))) &&
        (string_downcase(head(a).to_string()) == string_downcase(head(b).to_string())) &&
        (!(al_truthy(&({
            let h = string_downcase(head(a).to_string());
            ((h == "fn") || (h == "function"))
        }))))) {
        let js = xae_ty_list_join(tail(a), tail(b), smap.get(xae_evar_key(string_downcase(head(a).to_string()))), None);
        if al_eq(js, sym("xae-no-join")) {
            js
        } else {
            cons(head(a), js)
        }
    } else {
        sym("xae-no-join")
    }
}

/// Combines a recorded polarity (0 none, 1 positive, 2 negative, 3 both) with a new occurrence.
pub fn xae_evar_pol_or(old: i64, pol: i64) -> i64 {
    if ((old == 0) || (old == pol)) {
        pol
    } else {
        3
    }
}

/// Opposite polarity of a contravariant position (both stays both).
pub fn xae_evar_flip(pol: i64) -> i64 {
    if (pol == 1) {
        2
    } else if (pol == 2) {
        1
    } else {
        3
    }
}

/// Records one occurrence of an effect symbol at a polarity when it is one of the declaration's effect parameters.
pub fn xae_evar_mark(x: Val, pol: i64, effps: Val, acc: Val) -> Val {
    let low = string_downcase(x.to_string());
    if effps.contains_key(low) {
        map_put(acc, low, xae_evar_pol_or(al_map_get_or(acc, low, 0), pol))
    } else {
        acc
    }
}

/// Walks a list of type expressions at one polarity.
pub fn xae_evar_walk_l(ts: Val, pol: i64, effps: Val, self_: String, smap: Val, acc: Val) -> Val {
    if (!pairp(ts)) {
        acc
    } else {
        xae_evar_walk_l(tail(ts), pol, effps, self_, smap, xae_evar_walk(head(ts), pol, effps, self_, smap, acc))
    }
}

/// Walks the arguments of a user type application: an effect argument at a 'co position of that type keeps the
/// polarity (the declaration being registered, `self`, is assumed covariant: positivity is then checked by its own
/// fields), any other effect argument and every value argument occur both ways (invariant).
pub fn xae_evar_walk_args(as_: Val, vl: Val, pol: i64, effps: Val, self_: String, isself: bool, smap: Val, acc: Val) -> Val {
    if (!pairp(as_)) {
        acc
    } else {
        let p = if (al_truthy(&(xae_eff_arg_shape_p(head(as_)))) &&
                (al_truthy(&(isself)) || (pairp(vl) && al_eq(head(vl), sym("co"))))) {
            pol
        } else {
            3
        };
        xae_evar_walk_args(tail(as_), (if pairp(vl) { tail(vl) } else { None }), pol, effps, self_, isself, smap, xae_evar_walk(head(as_), p, effps, self_, smap, acc))
    }
}

/// Polarity walk of one alias-expanded field type for effect-parameter variance: fn parameters are negative, a fn
/// result and effect clause keep the polarity, the mutable vec/map containers are invariant, the other builtin
/// constructors keep it, and user type arguments follow that type's own variance.
pub fn xae_evar_walk(ty: Val, pol: i64, effps: Val, self_: String, smap: Val, acc: Val) -> Val {
    if al_truthy(&(xae_sym_bang_p(ty))) {
        xae_evar_mark(ty, pol, effps, acc)
    } else if (!pairp(ty)) {
        acc
    } else if (!al_truthy(&(xae_proper_list_p(ty)))) {
        acc
    } else if al_truthy(&(xae_eff_arg_shape_p(ty))) {
        xae_evar_walk_l(ty, pol, effps, self_, smap, acc)
    } else if (!(symbolp(head(ty)) && (!head(ty).is_none()))) {
        xae_evar_walk_l(ty, 3, effps, self_, smap, acc)
    } else {
        let h = xae_unbang_type_str(head(ty));
        let as_ = tail(ty);
        if ((h == "fn") || (h == "function")) {
            let a1 = xae_evar_walk_l((if (pairp(as_) && pairp(head(as_))) { head(as_) } else { None }), xae_evar_flip(pol), effps, self_, smap, acc);
            let a2 = if (pairp(as_) && pairp(tail(as_))) {
                xae_evar_walk(head(tail(as_)), pol, effps, self_, smap, a1)
            } else {
                a1
            };
            if (pairp(as_) && pairp(tail(as_)) && pairp(tail(tail(as_)))) {
                xae_evar_walk(head(tail(tail(as_))), pol, effps, self_, smap, a2)
            } else {
                a2
            }
        } else if ((h == "vec") || (h == "map")) {
            xae_evar_walk_l(as_, 3, effps, self_, smap, acc)
        } else if al_truthy(&(xae_builtin_type_ctor_p(h))) {
            xae_evar_walk_l(as_, pol, effps, self_, smap, acc)
        } else {
            xae_evar_walk_args(as_, smap.get(xae_evar_key(h)), pol, effps, self_, (h == self_), smap, acc)
        }
    }
}

/// Variance list of a declaration's type parameters from the polarities recorded for its effect parameters.
pub fn xae_evar_list(tparams: Val, pols: Val, acc: Val) -> Val {
    if (!pairp(tparams)) {
        reverse(acc)
    } else {
        xae_evar_list(tail(tparams), pols, cons(
            if ((head(tparams).len() > 0) &&
                    (al_at(head(tparams), 0) == 33) &&
                    (al_map_get_or(pols, head(tparams), 0) <= 1)) {
                sym("co")
            } else {
                sym("inv")
            },
            acc
        ))
    }
}

/// Registers the variance of a struct/data declaration's effect parameters (nothing for one without any): an effect
/// parameter is covariant only when every occurrence in the alias-expanded field types is positive, and invariant as
/// soon as one occurrence is negative (a fn parameter) or under a mutable container (conservative, never inferred
/// partially).
pub fn xae_evar_register(smap: Val, nm: String, tparams: Val, ftypes: Val) -> Val {
    let effps = xae_evar_effps(tparams, HashMap::new());
    if (effps.len() == 0) {
        smap
    } else {
        let pols = xae_evar_walk_l(xae_evar_expand(ftypes, smap, xae_tparam_set(tparams, HashMap::new()), None), 1, effps, nm, smap, HashMap::new());
        map_put(smap, xae_evar_key(nm), xae_evar_list(tparams, pols, None))
    }
}

/// The `!`-prefixed effect parameters of a declaration header as a set.
pub fn xae_evar_effps(tparams: Val, acc: Val) -> Val {
    if (!pairp(tparams)) {
        acc
    } else if ((head(tparams).len() > 0) && (al_at(head(tparams), 0) == 33)) {
        xae_evar_effps(tail(tparams), map_put(acc, head(tparams), true))
    } else {
        xae_evar_effps(tail(tparams), acc)
    }
}

/// Alias-expands each field type so an alias such as `(Cb !e)` contributes its fn type's polarities.
pub fn xae_evar_expand(ts: Val, smap: Val, tpset: Val, acc: Val) -> Val {
    if (!pairp(ts)) {
        reverse(acc)
    } else {
        xae_evar_expand(tail(ts), smap, tpset, cons(xae_expand_type(head(ts), smap, tpset, HashMap::new(), HashMap::new()), acc))
    }
}

/// Declared field types of a struct's or variant's raw field list (untyped fields contribute nothing).
pub fn xae_field_types(fields: Val, acc: Val) -> Val {
    if (!pairp(fields)) {
        acc
    } else {
        xae_field_types(tail(fields), if (pairp(head(fields)) && pairp(tail(head(fields)))) {
            cons(head(tail(head(fields))), acc)
        } else {
            acc
        })
    }
}

/// Declared field types of every variant of a data declaration.
pub fn xae_variant_field_types(vs: Val, acc: Val) -> Val {
    if (!pairp(vs)) {
        acc
    } else {
        xae_variant_field_types(tail(vs), (if pairp(head(vs)) { xae_field_types(tail(head(vs)), acc) } else { acc }))
    }
}

/// Reads back the optional capability specification xae-split-defun-cap consumes, without validating it twice.
pub fn xae_defun_cap_spec(rest: Val) -> Val {
    if (pairp(rest) && pairp(tail(rest))) {
        let c0 = head(rest);
        if (al_truthy(&(xae_sym_bang_p(c0))) || (pairp(c0) && al_truthy(&(xae_sym_bang_p(head(c0)))))) {
            c0
        } else {
            None
        }
    } else {
        None
    }
}

/// Tests whether a surface type expression mentions a `!` uniqueness annotation anywhere inside it. Any `!` type in a
/// type position (`!io` or `!vec` as a whole type, a `(!vec T)` head) counts, as in the compiler; only an effect
/// argument of a user-declared type (`(Router !io)`, `(Router (!io !fs))`) and a fn effect clause are not annotations.
pub fn xae_type_has_unique_p(texpr: Val) -> bool {
    if al_truthy(&(xae_sym_bang_p(texpr))) {
        true
    } else if (!pairp(texpr)) {
        None
    } else if (!al_truthy(&(xae_proper_list_p(texpr)))) {
        al_or(xae_type_has_unique_p(head(texpr)), || xae_type_has_unique_p(tail(texpr)))
    } else if al_truthy(&(xae_sym_bang_p(head(texpr)))) {
        true
    } else if al_truthy(&(xae_t18b_dyn_form_p(texpr))) {
        xae_t18b_dyn_has_unique_p(texpr)
    } else if (symbolp(head(texpr)) &&
        (!head(texpr).is_none()) &&
        al_truthy(&({
            let h = string_downcase(head(texpr).to_string());
            ((h == "fn") || (h == "function"))
        }))) {
        al_or(
            xae_type_list_has_unique_p((if pairp(tail(texpr)) { head(tail(texpr)) } else { None }), None),
            || if pairp(tail(texpr)) {
                (if pairp(tail(tail(texpr))) { xae_type_has_unique_p(head(tail(tail(texpr)))) } else { None })
            } else {
                None
            }
        )
    } else if (symbolp(head(texpr)) &&
        (!head(texpr).is_none()) &&
        (!al_truthy(&(xae_builtin_type_ctor_p(string_downcase(head(texpr).to_string())))))) {
        xae_type_list_has_unique_p(tail(texpr), true)
    } else {
        xae_type_list_has_unique_p(texpr, None)
    }
}

/// Tests whether any `(name type)` entry of a signature parameter list has a uniqueness annotation in its type (a
/// malformed entry is checked as a whole, as before).
pub fn xae_params_have_unique_p(ps: Val) -> bool {
    if (!pairp(ps)) {
        xae_type_has_unique_p(ps)
    } else if (pairp(head(ps)) && symbolp(head(head(ps))) && pairp(tail(head(ps)))) {
        al_or(xae_type_has_unique_p(tail(head(ps))), || xae_params_have_unique_p(tail(ps)))
    } else {
        al_or(xae_type_has_unique_p(head(ps)), || xae_params_have_unique_p(tail(ps)))
    }
}

/// Element walk of xae-type-has-unique-p; with `eff-ok` an effect-argument element (a user type's `!e` slot) is skipped.
pub fn xae_type_list_has_unique_p(xs: Val, eff_ok: bool) -> bool {
    if (!pairp(xs)) {
        xae_type_has_unique_p(xs)
    } else if (al_truthy(&(eff_ok)) && al_truthy(&(xae_eff_arg_shape_p(head(xs))))) {
        xae_type_list_has_unique_p(tail(xs), eff_ok)
    } else if al_truthy(&(xae_type_has_unique_p(head(xs)))) {
        true
    } else {
        xae_type_list_has_unique_p(tail(xs), eff_ok)
    }
}

/// Rejects a uniqueness annotation in a trait method signature: a trait method is dispatched, so no impl could
/// honour the affine ownership transfer the annotation promises.
pub fn xae_trait_chk_unique(params: Val, ret: Val, mlow: String, tname: String) -> bool {
    if (al_truthy(&(xae_params_have_unique_p(params))) || al_truthy(&(xae_type_has_unique_p(ret)))) {
        xae_raise(concat("Trait error: uniqueness annotation ! is not supported in the signature of method ", mlow, " of trait ", tname))
    } else {
        true
    }
}

/// Recognizes the def spellings accepted for an impl method clause.
pub fn xae_impl_def_head_p(hd: Val) -> bool {
    if symbolp(hd) {
        if (!hd.is_none()) {
            {
                let s = string_downcase(hd.to_string());
                ((s == "def") || ((s == "def-") || ((s == "defun") || (s == "defun-local"))))
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Rejects an impl method whose parameter count differs from the trait signature.
pub fn xae_impl_chk_arity(params: Val, rec: Val, mlow: String, tname: String, ty: String) -> Val {
    let n = xae_proper_list_len_loop(params, 0);
    if (n == al_at(rec, 5)) {
        true
    } else {
        xae_raise(concat("Impl error: method ", mlow, " of trait ", tname, " for ", ty, " has the wrong parameter count (takes ", n.to_string(), ", trait declares ", (al_at(rec, 5)).to_string(), ")"))
    }
}

/// Tests whether every list in a worklist of type annotation trees is proper: the alias expander walks nested lists
/// with car/cdr, so an unvalidated annotation holding a dotted pair anywhere must not reach it.
pub fn xae_type_tree_proper_p(stk: Val) -> bool {
    if (!pairp(stk)) {
        true
    } else if (!pairp(head(stk))) {
        xae_type_tree_proper_p(tail(stk))
    } else if (xae_proper_list_len_loop(head(stk), 0) < 0) {
        None
    } else {
        xae_type_tree_proper_p(append(head(stk), tail(stk)))
    }
}

/// Recognizes a `(struct X)` reference, the spelling alias expansion writes for a struct type.
pub fn xae_struct_ref_type_p(ty: Val) -> bool {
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

/// Replaces every `(struct X)` reference inside a type expression with `X`, as the compiler's xa-tr-unstruct does
/// before it compares signature types (a dotted tail is kept as it is).
pub fn xae_type_unstruct(ty: Val) -> Val {
    if al_truthy(&(xae_struct_ref_type_p(ty))) {
        head(tail(ty))
    } else if pairp(ty) {
        xae_type_unstruct_list(ty, None)
    } else {
        ty
    }
}

/// Spine walk of xae-type-unstruct over the elements of one type expression.
pub fn xae_type_unstruct_list(xs: Val, acc: Val) -> Val {
    if pairp(xs) {
        xae_type_unstruct_list(tail(xs), cons(xae_type_unstruct(head(xs)), acc))
    } else {
        xae_rev_onto(acc, xs)
    }
}

/// Alias-expanded, struct-unwrapped and refinement-stripped form of one side of an impl signature check, the type the
/// compiler's xa-tr-exp-ty gives it after desugaring refinements into contracts, with record fields in canonical key
/// order (records are field-order insensitive). A malformed annotation comes back unexpanded (the expander leaves it
/// to validation). The variables of `tpset` (a parameterized impl's own) shadow aliases of the same name, as in the
/// compiler.
pub fn xae_impl_sig_type(texpr: Val, smap: Val, tpset: Val) -> Val {
    xae_t15_canon_ty(
        xae_t12_unrefine(
            xae_type_unstruct(xae_expand_type(texpr, smap, tpset, HashMap::new(), HashMap::new())),
            smap
        )
    )
}

/// Rejects an impl parameter or return type that is not the trait signature type with the type parameter bound
/// to the impl's concrete type. Both sides are compared as the compiler's xa-tr-ty-key compares them, by the
/// case-insensitive structure of their alias-expanded, struct-unwrapped forms: aliases and `(struct X)` spellings
/// agree, while a different type and a malformed one (`(fn i64 str)`, `(fn i64)`, `(list Bogus 1 2)`, `(1 2)`, an
/// annotation holding a dotted pair) never equal the validated trait type and are the compiler's mismatch, reported
/// before any later parameter validation. An alias arity error in the annotation is raised by the expansion, as
/// in the compiler. `pre` names the offending position and `verb` carries the compiler's wording for it. Wave-T11
/// makes positively occurring effect arguments covariant: an impl return may narrow the trait's effects and an impl
/// parameter may widen them (xae-ty-flows-p), so only the unsound direction is the mismatch. As in the compiler, the
/// trait type is alias-expanded with its own parameter shadowing aliases before the target is substituted, and the
/// impl's variables `btp` shadow aliases on the impl side.
pub fn xae_impl_chk_type(actual: Val, expected: Val, pre: String, verb: String, tname: String, ty: String, tp: String, tysym: Val, smap: Val, is_ret: bool, btp: Val) -> Val {
    let want = xae_impl_sig_type(xae_subst_tparam(xae_expand_type(
        xae_t15r_strip_refine(expected, smap, map_put(HashMap::new(), tp, true)),
        smap,
        map_put(HashMap::new(), tp, true),
        HashMap::new(),
        HashMap::new()
    ), tp, tysym), smap, btp);
    if (al_truthy(&(xae_type_tree_proper_p(vec![actual]))) &&
        al_truthy(&({
            let got = xae_impl_sig_type(xae_t15r_strip_refine(actual, smap, btp), smap, btp);
            if al_truthy(&(is_ret)) {
                xae_ty_flows_p(got, want, smap)
            } else {
                xae_ty_flows_p(want, got, smap)
            }
        }))) {
        true
    } else {
        xae_raise(concat("Impl error: ", pre, " of trait ", tname, " for ", ty, " ", verb, " ", xae_format_sexp(want), ", got ", xae_format_sexp(actual)))
    }
}

/// Checks each parameter type of an impl method against the substituted trait signature in declaration order.
/// A `(name type pred)` entry is an inline parameter refinement (Wave-T11): its type is checked here and the
/// predicate becomes a `requires` of the lowered method, exactly as it does on a plain typed `def`.
pub fn xae_impl_chk_param_types(ps: Val, sigs: Val, mlow: String, tname: String, ty: String, tp: String, tysym: Val, smap: Val, btp: Val) -> Val {
    if ((!pairp(ps)) || (!pairp(sigs))) {
        true
    } else if ((!pairp(head(ps))) ||
        (!(al_truthy(&({
            let pn = xae_proper_list_len_loop(head(ps), 0);
            ((pn == 2) || ((pn == 3) && pairp(nth(2, head(ps)))))
        })))) ||
        (!symbolp(head(head(ps)))) ||
        head(head(ps)).is_none()) {
        xae_raise(concat("Impl error: method ", mlow, " of trait ", tname, " for ", ty, " requires typed parameters"))
    } else {
        xae_impl_chk_type(head(tail(head(ps))), head(tail(head(sigs))), concat("parameter ", string_downcase(head(head(ps)).to_string()), " of method ", mlow), "must have type", tname, ty, tp, tysym, smap, None, btp);
        xae_impl_chk_param_types(tail(ps), tail(sigs), mlow, tname, ty, tp, tysym, smap, btp)
    }
}

/// Tests whether a parameter list binds the name `result`, the name contracts give the return value: a trait or impl
/// method parameter so named would be read by every `ensures` clause instead of the return value.
pub fn xae_params_bind_result_p(ps: Val) -> bool {
    if (!pairp(ps)) {
        None
    } else if (symbolp(head(ps)) &&
        (!head(ps).is_none()) &&
        (string_downcase(head(ps).to_string()) == "result")) {
        true
    } else if (pairp(head(ps)) &&
        symbolp(head(head(ps))) &&
        (!head(head(ps)).is_none()) &&
        (string_downcase(head(head(ps)).to_string()) == "result")) {
        true
    } else {
        xae_params_bind_result_p(tail(ps))
    }
}

/// Positional `let` bindings carrying a trait method's parameters onto one impl's: `(x n)` binds the trait's name
/// `x` to the impl parameter `n` in the same slot. Slots whose names agree, and `result`, need no binding.
pub fn xae_trait_ctr_binds(tps: Val, ips: Val, acc: Val) -> Val {
    if ((!pairp(tps)) || (!pairp(ips))) {
        reverse(acc)
    } else {
        let tq = head(tps);
        let iq = head(ips);
        let tn = (if (pairp(tq) && symbolp(head(tq)) && (!head(tq).is_none())) { head(tq) } else { None });
        let in_ = (if (pairp(iq) && symbolp(head(iq)) && (!head(iq).is_none())) { head(iq) } else { None });
        xae_trait_ctr_binds(tail(tps), tail(ips), if (tn.is_none() ||
                in_.is_none() ||
                (string_downcase(tn.to_string()) == string_downcase(in_.to_string())) ||
                (string_downcase(tn.to_string()) == "result")) {
            acc
        } else {
            cons(vec![tn, in_], acc)
        })
    }
}

/// Wraps each contract predicate in the `let` of `binds` (when there is any).
pub fn xae_trait_wrap_preds(ps: Val, binds: Val, acc: Val) -> Val {
    if (!pairp(ps)) {
        reverse(acc)
    } else {
        xae_trait_wrap_preds(tail(ps), binds, cons((if binds.is_none() { head(ps) } else { vec![sym("let"), binds, head(ps)] }), acc))
    }
}

/// The predicates of every `requires` (kind "requires") or `ensures` clause of a trait method, in order, each in
/// scope of the trait's parameter names bound to the impl's: capture-free by construction, the meaning the
/// compiler and alien-lean's capture-avoiding substitution give the same contract.
pub fn xae_trait_ctr_preds(cs: Val, kind: String, binds: Val, acc: Val) -> Val {
    if (!pairp(cs)) {
        reverse(acc)
    } else if (pairp(head(cs)) &&
        symbolp(head(head(cs))) &&
        (string_downcase(head(head(cs)).to_string()) == kind)) {
        xae_trait_ctr_preds(tail(cs), kind, binds, xae_rev_append(xae_trait_wrap_preds(tail(head(cs)), binds, None), acc))
    } else {
        xae_trait_ctr_preds(tail(cs), kind, binds, acc)
    }
}

/// Rejects an impl whose return does not carry exactly the signature predicate of the trait method's return, as the
/// compiler's signature check does: a plain two-element `-> (T pred)` predicate is part of a method signature, never
/// carried onto an impl, so an impl declared `-> T` was accepted with the trait's predicate silently dropped, and an impl
/// declared `-> (i64 (> result 0))` against a trait's `-> i64` or `-> Even` was accepted though every compiled build
/// refuses it. A refinement (`-> Even`, `-> (i64 r (> r 0))`) is an `ensures`, never part of the signature. The trait's
/// return is read in the trait's own type scope, where its parameter `a` never names a refined alias `A`.
pub fn xae_impl_chk_ret_pred(rawret: Val, tret: Val, mlow: String, tname: String, ty: String, tp: String, tysym: Val, smap: Val, btp: Val) -> Val {
    if (xae_t12_sig_pred(rawret, smap, btp) == xae_t12_sig_pred(tret, smap, map_put(btp, tp, true))) {
        true
    } else {
        xae_raise(concat("Impl error: method ", mlow, " of trait ", tname, " for ", ty, " must return ", xae_format_sexp(xae_subst_tparam(tret, tp, tysym)), ", got ", xae_format_sexp(rawret)))
    }
}

/// The predicate a `->` return keeps in a method signature: that of the plain two-element Wave-T11 `(T pred)` shape,
/// nil for a refinement the compiler carries as an `ensures` instead (`xae-t12-trait-ret`) and for any other return.
pub fn xae_t12_sig_pred(rawret: Val, smap: Val, tpset: Val) -> Val {
    if (xae_t12_trait_ret(rawret, smap, tpset)).is_none() {
        tail(xae_split_ret_refinement_tp(rawret, smap, tpset))
    } else {
        None
    }
}

/// Rejects an impl method parameter named like a function the trait's carried `requires` / `ensures` clauses call, or
/// like any other free name they read, with the compiler's diagnostic (`xa-tr-chk-ctr-capture`): the clauses run inside
/// the impl, where that parameter shadows the name, so a trait method refined with `Even` (or written `(requires (even-p
/// y))` or `(requires (funcall even-p y))`) reached an impl parameter `even-p` instead. A trait parameter's name is
/// exempt: the carried clause rebinds it to the impl argument in its slot.
pub fn xae_trait_chk_ctr_capture(cs: Val, tps: Val, ips: Val, mlow: String, tname: String, ty: String, smap: Val) -> Val {
    let tset = xae_t12_fv_add_names(tps, HashMap::new());
    let iset = xae_t12_fv_add_names(ips, HashMap::new());
    let hit = xae_trait_capture_hit(cs, tset, iset, smap, None);
    let vhit = (if hit.is_none() { xae_trait_capture_hit(cs, tset, iset, smap, true) } else { None });
    if (hit.is_none() && vhit.is_none()) {
        true
    } else {
        xae_raise(concat("Impl error: a contract of method ", mlow, " of trait ", tname, " carried onto its impl for ", ty, (if hit.is_none() { " references " } else { " calls " }), (if hit.is_none() { vhit } else { hit }), ", which an impl parameter of the same name shadows there; rename that parameter"))
    }
}

/// First function name a `requires` / `ensures` clause of `cs` calls (or, with `refs`, first free name it calls or reads)
/// that `iset` binds and `tset` does not, or nil.
pub fn xae_trait_capture_hit(cs: Val, tset: Val, iset: Val, smap: Val, refs: bool) -> Val {
    if (!pairp(cs)) {
        None
    } else if (pairp(head(cs)) &&
        symbolp(head(head(cs))) &&
        (!head(head(cs)).is_none()) &&
        al_truthy(&({
            let h = string_downcase(head(head(cs)).to_string());
            ((h == "requires") || (h == "ensures"))
        }))) {
        let ns = if al_truthy(&(refs)) {
            xae_t12_free_refs(tail(head(cs)), smap, HashMap::new())
        } else {
            xae_t12_hy_heads(tail(head(cs)), smap, HashMap::new())
        };
        let hit = xae_trait_capture_key(map_keys(ns), tset, iset);
        if hit.is_none() {
            xae_trait_capture_hit(tail(cs), tset, iset, smap, refs)
        } else {
            hit
        }
    } else {
        xae_trait_capture_hit(tail(cs), tset, iset, smap, refs)
    }
}

/// First key of `ks` that `iset` binds and `tset` does not, or nil.
pub fn xae_trait_capture_key(ks: Val, tset: Val, iset: Val) -> Val {
    if (!pairp(ks)) {
        None
    } else if (iset.contains_key(head(ks)) && (!tset.contains_key(head(ks)))) {
        head(ks)
    } else {
        xae_trait_capture_key(tail(ks), tset, iset)
    }
}

/// Builds the closure of one `(def m ((x T) ...) -> R body ...)` impl clause after checking it against the trait
/// signature, giving it the same runtime parameter and return guards an ordinary typed def gets. `btp` is the type
/// scope of a parameterized impl's type parameters (and a default body's trait parameter). Its declared effects must
/// equal the trait method's as a set (compiler parity; covariance applies to effect type arguments only). Its own
/// `requires`/`ensures`/`decreases` clauses are split off like a def's, and the trait's contracts (renamed onto the
/// impl's parameters) precede them, so `--check-contracts` checks an impl exactly as the compiler does.
pub fn xae_impl_build_method(dform: Val, rec: Val, tname: String, ty: String, tysym: Val, tp: String, btp: Val, genv: Val) -> Val {
    let n = xae_proper_list_len_loop(dform, 0);
    if ((n < 4) || (!al_truthy(&(xae_impl_def_head_p(head(dform)))))) {
        xae_raise(concat("Impl error: impl of trait ", tname, " for ", ty, " expects (def <method> ((x T) ...) -> R body ...)"))
    } else {
        let hdr = head(tail(dform));
        let params = nth(2, dform);
        let after = tail(tail(tail(dform)));
        let mlow = al_at(rec, 0);
        if ((!symbolp(hdr)) || hdr.is_none()) {
            xae_raise(concat("Impl error: impl method of trait ", tname, " for ", ty, " must have a plain name"))
        } else if (!(xae_base_name(string_downcase(hdr.to_string())) == xae_base_name(mlow))) {
            xae_raise(concat("Impl error: expected method ", mlow, " of trait ", tname))
        } else if al_truthy(&(xae_params_bind_result_p(params))) {
            xae_raise(concat("Impl error: method ", mlow, " of trait ", tname, " for ", ty, " may not name a parameter result (result names the return value in contracts)"))
        } else if (!(pairp(after) &&
            symbolp(head(after)) &&
            (string_downcase(head(after).to_string()) == "->") &&
            pairp(tail(after)) &&
            pairp(tail(tail(after))))) {
            xae_raise(concat("Impl error: method ", mlow, " of trait ", tname, " for ", ty, " requires a -> return type and a body"))
        } else {
            let smap = xae_genv_structs(genv);
            let rawret = head(tail(after));
            let rpair = xae_split_ret_refinement(rawret, smap, btp);
            let ret = head(rpair);
            let rpred = tail(rpair);
            let rem = xae_split_defun_cap(tail(tail(after)), HashMap::new());
            let cinfo = xae_split_contracts_loop(rem, None, None, None);
            let body = al_at(cinfo, 3);
            let binds = xae_trait_ctr_binds(al_at(rec, 1), params, None);
            let tctrs = (if (rec.len() >= 7) { al_at(rec, 6) } else { None });
            let _cc = xae_trait_chk_ctr_capture(tctrs, al_at(rec, 1), params, mlow, tname, ty, smap);
            let treqs = xae_trait_ctr_preds(tctrs, "requires", binds, None);
            let tens = xae_trait_ctr_preds(tctrs, "ensures", binds, None);
            let _ar = xae_impl_chk_arity(params, rec, mlow, tname, ty);
            let _pt = xae_impl_chk_param_types(params, al_at(rec, 1), mlow, tname, ty, tp, tysym, smap, btp);
            let _rt = xae_impl_chk_type(ret, head(xae_split_ret_refinement(al_at(rec, 2), smap, btp)), concat("method ", mlow), "must return", tname, ty, tp, tysym, smap, true, btp);
            let _r2 = xae_impl_chk_ret_pred(rawret, al_at(rec, 2), mlow, tname, ty, tp, tysym, smap, btp);
            let _ec = if al_truthy(&(xae_eff_same_p(xae_defun_cap_spec(tail(tail(after))), al_at(rec, 3)))) {
                true
            } else {
                xae_raise(concat("Impl error: method ", mlow, " of trait ", tname, " for ", ty, " declares effects that differ from the trait"))
            };
            let pinfo = xae_parse_params_with_reqs(params, "impl method", smap, btp, HashMap::new());
            let _rv = if (al_at(pinfo, 2) >= 0) {
                xae_raise(concat("Impl error: method ", mlow, " of trait ", tname, " cannot take &rest parameters"))
            } else {
                true
            };
            let reqs = append(al_at(pinfo, 1), append(treqs, al_at(cinfo, 0)));
            let ens = append(tens, append(al_at(cinfo, 1), (if rpred.is_none() { None } else { vec![rpred] })));
            let decs = al_at(cinfo, 2);
            let _bv = xae_validate_exprs_types(body, smap, btp, HashMap::new());
            let _qv = xae_validate_exprs_types(reqs, smap, btp, HashMap::new());
            let _ev = xae_validate_exprs_types(ens, smap, btp, HashMap::new());
            let _dv = xae_validate_exprs_types(decs, smap, btp, HashMap::new());
            let sh0 = xae_xat_shadow_params(params, HashMap::new(), btp, smap);
            let _au = xae_xat_audit_def_parts(body, reqs, ens, decs, sh0, xae_xat_decl_tyname(ret, btp, smap), smap, None);
            xae_make_clo_trc(
                al_at(pinfo, 0),
                body,
                if (btp.len() == 0) {
                    None
                } else {
                    vec![cons(sym("__xa_tscope"), cons(btp, HashMap::new()))]
                },
                genv,
                mlow,
                reqs,
                ens,
                decs,
                xae_opt_pts(xae_params_ptypes(params, btp, smap)),
                xae_ret_marker(ret, btp, smap),
                -1,
                xae_caps_spec_mask(xae_defun_cap_spec(tail(tail(after))), HashMap::new(), true)
            )
        }
    }
}

/// Builds the method-name set of an impl and defines each method closure in the global binding map, rejecting
/// unknown method names and duplicate definitions.
pub fn xae_impl_methods_loop(dfs: Val, trec: Val, tname: String, ty: String, tysym: Val, tp: String, btp: Val, genv: Val, acc: Val) -> Val {
    if dfs.is_none() {
        (acc, genv)
    } else if (!pairp(dfs)) {
        xae_raise(concat("Impl error: malformed impl of trait ", tname, " for ", ty))
    } else {
        let dform = head(dfs);
        let mraw = if (pairp(dform) &&
                pairp(tail(dform)) &&
                symbolp(head(tail(dform))) &&
                (!head(tail(dform)).is_none())) {
            string_downcase(head(tail(dform)).to_string())
        } else {
            ""
        };
        let rec = (if (mraw == "") { None } else { xae_trait_method_rec(al_at(trec, 2), mraw) });
        let mnm = (if rec.is_none() { mraw } else { al_at(rec, 0) });
        if (mraw == "") {
            xae_raise(concat("Impl error: malformed method clause in impl of trait ", tname, " for ", ty))
        } else if rec.is_none() {
            xae_raise(concat("Impl error: trait ", tname, " has no method ", mraw))
        } else if acc.contains_key(string_to_symbol(mnm)) {
            xae_raise(concat("Impl error: duplicate method ", mnm, " in impl of trait ", tname, " for ", ty))
        } else {
            let clo = xae_impl_build_method(dform, rec, tname, ty, tysym, tp, btp, genv);
            xae_impl_methods_loop(tail(dfs), trec, tname, ty, tysym, tp, btp, xae_env_define_global(
                string_to_symbol(xae_xat_impl_name(tname, ty, mnm)),
                clo,
                xae_env_define_global(xae_impl_fn_sym(tname, ty, mnm), clo, genv)
            ), map_put(acc, string_to_symbol(mnm), true))
        }
    }
}

/// Substitutes the trait's type parameter inside the type of every `(name type)` parameter (never inside a name).
pub fn xae_subst_param_types(ps: Val, tp: String, tysym: Val, acc: Val) -> Val {
    if (!pairp(ps)) {
        reverse(acc)
    } else {
        let p = head(ps);
        xae_subst_param_types(tail(ps), tp, tysym, cons(
            if (pairp(p) && pairp(tail(p))) {
                cons(head(p), cons(xae_subst_tparam(head(tail(p)), tp, tysym), tail(tail(p))))
            } else {
                p
            },
            acc
        ))
    }
}

/// The impl clause a trait's default method stands for at one impl: `(def m <params> -> <ret> [eff] body ...)` with
/// the trait's type parameter bound to the impl target in its signature.
pub fn xae_trait_default_form(rec: Val, tp: String, tysym: Val) -> Val {
    let dflt = al_at(rec, 7);
    append(
        vec![
            sym("def"),
            string_to_symbol(al_at(rec, 0)),
            xae_subst_param_types(al_at(rec, 1), tp, tysym, None),
            sym("->"),
            xae_subst_tparam(al_at(rec, 2), tp, tysym)
        ],
        append(al_at(dflt, 0), al_at(dflt, 1))
    )
}

/// Inherits every default method an impl omits: each is built as the impl's own clause (same checks, guards and
/// published names), and a method the impl defines overrides its default.
pub fn xae_impl_fill_defaults(ms: Val, tname: String, ty: String, tysym: Val, tp: String, btp: Val, genv: Val, tbl: Val) -> Val {
    if (!pairp(ms)) {
        (tbl, genv)
    } else {
        let rec = head(ms);
        let mnm = al_at(rec, 0);
        if (tbl.contains_key(string_to_symbol(mnm)) || (rec.len() < 8) || (!(vecp(al_at(rec, 7))))) {
            xae_impl_fill_defaults(tail(ms), tname, ty, tysym, tp, btp, genv, tbl)
        } else {
            let clo = xae_impl_build_method(xae_t21n_default_form(rec, tp, tysym, tname, ty, xae_genv_structs(genv)), rec, tname, ty, tysym, tp, map_put(btp, tp, true), genv);
            xae_impl_fill_defaults(tail(ms), tname, ty, tysym, tp, btp, xae_env_define_global(
                string_to_symbol(xae_xat_impl_name(tname, ty, mnm)),
                clo,
                xae_env_define_global(xae_impl_fn_sym(tname, ty, mnm), clo, genv)
            ), map_put(tbl, string_to_symbol(mnm), true))
        }
    }
}

/// True when every method of a trait carries a default body, so an impl block may define none of them.
pub fn xae_trait_all_default_p(ms: Val) -> bool {
    if (!pairp(ms)) {
        true
    } else if ((head(ms).len() >= 8) && vecp(al_at(head(ms), 7))) {
        xae_trait_all_default_p(tail(ms))
    } else {
        None
    }
}

/// Rejects an impl whose target lacks an impl of a direct supertrait (each supertrait impl is itself checked against
/// its own supertraits, so the whole chain holds).
pub fn xae_impl_chk_supers(sups: Val, tname: String, ty: String, smap: Val) -> bool {
    if (!pairp(sups)) {
        true
    } else if (xae_trait_resolve_name(head(sups), ty, smap)).is_none() {
        xae_raise(concat("Impl error: impl of trait ", tname, " for ", ty, " requires an impl of supertrait ", head(sups), " for ", ty))
    } else {
        xae_impl_chk_supers(tail(sups), tname, ty, smap)
    }
}

/// Records an impl whose supertraits must have impls once every top-level impl is registered (impls are evaluated in
/// source order, so the check is deferred to xae-impl-chk-pending and declaration order never matters).
pub fn xae_impl_defer_supers(sups: Val, tname: String, ty: String, smap: Val) -> Val {
    if (!pairp(sups)) {
        smap
    } else {
        map_put(smap, sym("__xat_pending_sup"), cons(vec![tname, ty, sups], al_map_get_or(smap, sym("__xat_pending_sup"), None)))
    }
}

/// End-of-load supertrait audit over every deferred impl, in source order.
pub fn xae_impl_chk_pending(ps: Val, smap: Val) -> bool {
    if (!pairp(ps)) {
        true
    } else {
        xae_impl_chk_supers(al_at(head(ps), 2), al_at(head(ps), 0), al_at(head(ps), 1), smap);
        xae_impl_chk_pending(tail(ps), smap)
    }
}

/// Picks elements from `xs` at 0-based indices `idxs` in order for index-mapped supertrait obligations.
// local
fn xae_t15_pick_idxs(xs: Val, idxs: Val, acc: Val) -> Val {
    if (!pairp(idxs)) {
        reverse(acc)
    } else {
        xae_t15_pick_idxs(xs, tail(idxs), cons(xae_list_nth(xs, head(idxs)), acc))
    }
}

/// True when `want` is in `trs` or in the transitive supertraits of any trait in `trs`.
// local
fn xae_t15_traits_cover_p(trs: Val, want: String, smap: Val, depth: i64) -> bool {
    if ((!pairp(trs)) || (depth > 16)) {
        None
    } else if (head(trs) == want) {
        true
    } else {
        let trec = xae_lookup_trait(head(trs), smap);
        let sups = (if ((!trec.is_none()) && (trec.len() >= 4)) { al_at(trec, 3) } else { None });
        if al_truthy(&(xae_t15_traits_cover_p(sups, want, smap, al_wrap((depth + 1))))) {
            true
        } else {
            xae_t15_traits_cover_p(tail(trs), want, smap, depth)
        }
    }
}

/// Expands non-variable type aliases on a single target expression while leaving impl variables intact.
// local
fn xae_t15_expand_req_ty(ty: Val, tpset: Val, smap: Val) -> Val {
    if (symbolp(ty) && (!ty.is_none()) && tpset.contains_key(string_downcase(ty.to_string()))) {
        ty
    } else {
        xae_expand_type(ty, smap, tpset, HashMap::new(), HashMap::new())
    }
}

/// Expands non-variable elements across a target tuple.
// local
fn xae_t15_expand_req_tuple(xs: Val, tpset: Val, smap: Val, acc: Val) -> Val {
    if (!pairp(xs)) {
        reverse(acc)
    } else {
        xae_t15_expand_req_tuple(tail(xs), tpset, smap, cons(xae_t15_expand_req_ty(head(xs), tpset, smap), acc))
    }
}

/// True when every element of `xs` is a concrete symbol not in `tpset`.
// local
fn xae_t15_all_conc_syms_p(xs: Val, tpset: Val) -> bool {
    if (!pairp(xs)) {
        true
    } else if (symbolp(head(xs)) &&
        (!head(xs).is_none()) &&
        (!tpset.contains_key(string_downcase(head(xs).to_string())))) {
        xae_t15_all_conc_syms_p(tail(xs), tpset)
    } else {
        None
    }
}

/// Binds constructor pattern variables `vars` to argument types `args` in `sub`.
// local
fn xae_t15_bind_pat_vars(vars: Val, args: Val, sub: Val) -> Val {
    if ((!pairp(vars)) || (!pairp(args))) {
        sub
    } else {
        xae_t15_bind_pat_vars(tail(vars), tail(args), map_put(sub, head(vars), head(args)))
    }
}

/// Matches a registered impl pattern tuple `epats` against `req`, returning `(values ok sub)`.
// local
fn xae_t15_match_epats(epats: Val, req: Val, tpset: Val, smap: Val, sub: Val) -> Val {
    if (epats.is_none() && req.is_none()) {
        (true, sub)
    } else if (epats.is_none() || req.is_none()) {
        (None, sub)
    } else {
        let pat = head(epats);
        let k = al_at(pat, 0);
        let a = xae_t15_expand_req_ty(head(req), tpset, smap);
        if al_eq(k, sym("var")) {
            xae_t15_match_epats(tail(epats), tail(req), tpset, smap, map_put(sub, al_at(pat, 1), a))
        } else if al_eq(k, sym("conc")) {
            if (symbolp(a) &&
                (!a.is_none()) &&
                (!tpset.contains_key(string_downcase(a.to_string()))) &&
                (string_downcase(a.to_string()) == al_at(pat, 1))) {
                xae_t15_match_epats(tail(epats), tail(req), tpset, smap, sub)
            } else {
                (None, sub)
            }
        } else if al_eq(k, sym("ctor")) {
            if (pairp(a) &&
                al_truthy(&(xae_proper_list_p(a))) &&
                symbolp(head(a)) &&
                (!head(a).is_none()) &&
                (string_downcase(head(a).to_string()) == al_at(pat, 1)) &&
                (xae_proper_list_len_loop(tail(a), 0) == xae_proper_list_len_loop(al_at(pat, 2), 0))) {
                xae_t15_match_epats(tail(epats), tail(req), tpset, smap, xae_t15_bind_pat_vars(al_at(pat, 2), tail(a), sub))
            } else {
                (None, sub)
            }
        } else {
            (None, sub)
        }
    }
}

/// Checks every trait in `trs` is entailed for single type `ty` under `tpset`/`cns`.
// local
fn xae_t15_entail_ty_traits_p(trs: Val, ty: Val, tpset: Val, cns: Val, smap: Val, depth: i64) -> bool {
    if (!pairp(trs)) {
        true
    } else if al_truthy(&(xae_t15_entail_tuple_p(head(trs), vec![ty], tpset, cns, smap, depth))) {
        xae_t15_entail_ty_traits_p(tail(trs), ty, tpset, cns, smap, depth)
    } else {
        None
    }
}

/// Checks every element constraint `(var tr ...)` of a matched parameterized impl against `sub`.
// local
fn xae_t15_entail_cns_p(ecns: Val, sub: Val, tpset: Val, cns: Val, smap: Val, depth: i64) -> bool {
    if (!pairp(ecns)) {
        true
    } else if al_truthy(&(xae_t15_entail_ty_traits_p(tail(head(ecns)), sub.get(head(head(ecns))), tpset, cns, smap, depth))) {
        xae_t15_entail_cns_p(tail(ecns), sub, tpset, cns, smap, depth)
    } else {
        None
    }
}

/// Checks Wave-T11 parameterized impl element trait lists against constructor argument types.
// local
fn xae_t15_entail_par_args_p(args: Val, traits_list: Val, tpset: Val, cns: Val, smap: Val, depth: i64) -> bool {
    if ((!pairp(args)) || (!pairp(traits_list))) {
        true
    } else if al_truthy(&(xae_t15_entail_ty_traits_p(head(traits_list), head(args), tpset, cns, smap, depth))) {
        xae_t15_entail_par_args_p(tail(args), tail(traits_list), tpset, cns, smap, depth)
    } else {
        None
    }
}

/// Searches T15 `__impl_pats` entries for a matching impl whose own element constraints hold under `tpset`/`cns`.
// local
fn xae_t15_entail_pats_loop(entries: Val, req: Val, tpset: Val, cns: Val, smap: Val, depth: i64) -> bool {
    if (!pairp(entries)) {
        None
    } else {
        let e = head(entries);
        let (ok, sub) = xae_t15_match_epats(al_at(e, 1), req, tpset, smap, HashMap::new());
        if (al_truthy(&(ok)) &&
            al_truthy(&(xae_t15_entail_cns_p(al_at(e, 2), sub, tpset, cns, smap, al_wrap((depth + 1)))))) {
            true
        } else {
            xae_t15_entail_pats_loop(tail(entries), req, tpset, cns, smap, depth)
        }
    }
}

/// Lowercases concrete symbol elements into a list of strings for tuple-key lookup.
// local
fn xae_t15_req_sym_strs(xs: Val, acc: Val) -> Val {
    if (!pairp(xs)) {
        reverse(acc)
    } else {
        xae_t15_req_sym_strs(tail(xs), cons(string_downcase(head(xs).to_string()), acc))
    }
}

/// True when target tuple `req` implements trait `tr` under impl variables `tpset` and bounds `cns`.
// local
fn xae_t15_entail_tuple_p(tr: String, req: Val, tpset: Val, cns: Val, smap: Val, depth: i64) -> bool {
    if ((depth > 16) || (!pairp(req))) {
        None
    } else if tail(req).is_none() {
        let ty = xae_t15_expand_req_ty(head(req), tpset, smap);
        if (symbolp(ty) && (!ty.is_none()) && tpset.contains_key(string_downcase(ty.to_string()))) {
            xae_t15_traits_cover_p(xae_tcon_traits_of(cns, string_downcase(ty.to_string())), tr, smap, 0)
        } else if (symbolp(ty) && (!ty.is_none())) {
            if (!((xae_trait_resolve_name(tr, string_downcase(ty.to_string()), smap)).is_none())) {
                true
            } else {
                xae_t15_entail_pats_loop(al_map_get_or(smap, string_to_symbol(concat("__impl_pats:", tr)), None), vec![ty], tpset, cns, smap, depth)
            }
        } else if (pairp(ty) && al_truthy(&(xae_proper_list_p(ty))) && symbolp(head(ty)) && (!head(ty).is_none())) {
            let ctor = string_downcase(head(ty).to_string());
            let par = smap.get(xae_impl_par_key(tr, ctor));
            if ((!par.is_none()) &&
                (xae_proper_list_len_loop(al_at(par, 1), 0) == xae_proper_list_len_loop(tail(ty), 0)) &&
                al_truthy(&(xae_t15_entail_par_args_p(tail(ty), al_at(par, 2), tpset, cns, smap, al_wrap((depth + 1)))))) {
                true
            } else {
                xae_t15_entail_pats_loop(al_map_get_or(smap, string_to_symbol(concat("__impl_pats:", tr)), None), vec![ty], tpset, cns, smap, depth)
            }
        } else {
            None
        }
    } else {
        let ereq = xae_t15_expand_req_tuple(req, tpset, smap, None);
        al_or(
            if al_truthy(&(xae_t15_all_conc_syms_p(ereq, tpset))) {
                (!((xae_lookup_impl(tr, xae_t15_tuple_key(xae_t15_req_sym_strs(ereq, None)), smap)).is_none()))
            } else {
                None
            },
            || xae_t15_entail_pats_loop(al_map_get_or(smap, string_to_symbol(concat("__impl_pats:", tr)), None), ereq, tpset, cns, smap, depth)
        )
    }
}

/// Checks all index-mapped supertrait obligations of one Wave-T15 impl.
// local
fn xae_t15_chk_pending_supers(smaps: Val, tname: String, targets: Val, tpset: Val, cns: Val, smap: Val) -> bool {
    if (!pairp(smaps)) {
        true
    } else {
        let sm = head(smaps);
        let slow = head(sm);
        let req = xae_t15_pick_idxs(targets, tail(sm), None);
        if al_truthy(&(xae_t15_entail_tuple_p(slow, req, tpset, cns, smap, 0))) {
            xae_t15_chk_pending_supers(tail(smaps), tname, targets, tpset, cns, smap)
        } else {
            xae_raise(
                concat("Impl error: ", if tail(req).is_none() {
                    concat("type ", xae_format_sexp(head(req)))
                } else {
                    concat("types ", xae_format_sexp(req))
                }, " must implement supertrait ", slow, " required by ", tname)
            )
        }
    }
}

/// Checks one associated type's declared trait bounds against the type an impl bound it to.
// local
fn xae_t15_chk_one_abound(bnds: Val, anm: String, tname: String, key: String, bty: Val, tpset: Val, cns: Val, smap: Val) -> bool {
    if (!pairp(bnds)) {
        true
    } else if al_truthy(&(xae_t15_entail_tuple_p(head(bnds), vec![bty], tpset, cns, smap, 0))) {
        xae_t15_chk_one_abound(tail(bnds), anm, tname, key, bty, tpset, cns, smap)
    } else {
        xae_raise(concat("Impl error: associated type ", anm, " of impl of trait ", tname, " for ", key, " is bound to ", xae_format_sexp(bty), ", which does not implement its bound ", head(bnds)))
    }
}

/// Checks all declared associated-type bounds for one Wave-T15 impl.
// local
fn xae_t15_chk_pending_abounds(assocs: Val, tname: String, key: String, abinds: Val, tpset: Val, cns: Val, smap: Val) -> bool {
    if (!pairp(assocs)) {
        true
    } else {
        let a = head(assocs);
        let anm = al_at(a, 0);
        let bnds = al_at(a, 1);
        let bty = (if abinds.contains_key(anm) { abinds.get(anm) } else { abinds.get(xae_base_name(anm)) });
        if (pairp(bnds) && (!bty.is_none())) {
            xae_t15_chk_one_abound(bnds, anm, tname, key, bty, tpset, cns, smap);
        } else {
            true;
        }
        xae_t15_chk_pending_abounds(tail(assocs), tname, key, abinds, tpset, cns, smap)
    }
}

/// End-of-load audit verifying index-mapped supertraits and associated-type bounds for every Wave-T15 impl.
pub fn xae_t15_chk_pending(ps: Val, smap: Val) -> bool {
    if (!pairp(ps)) {
        true
    } else {
        let p = head(ps);
        let tname = al_at(p, 0);
        let key = al_at(p, 1);
        let targets = al_at(p, 2);
        let tpset = al_at(p, 3);
        let cns = al_at(p, 4);
        let abinds = al_at(p, 5);
        let trec = al_at(p, 6);
        let smaps = (if (trec.len() >= 7) { al_at(trec, 6) } else { None });
        let assocs = xae_t15_trec_assocs(trec);
        xae_t15_chk_pending_supers(smaps, tname, targets, tpset, cns, smap);
        xae_t15_chk_pending_abounds(assocs, tname, key, abinds, tpset, cns, smap);
        xae_t15_chk_pending(tail(ps), smap)
    }
}

/// Shared tail of plain and parameterized impls: method clauses, inherited defaults, completeness, then registration
/// of the method table (and of a parameterized impl's element constraints `par`) plus the deferred supertrait audit.
pub fn xae_impl_finish(dfs: Val, trec: Val, tname: String, ty: String, tysym: Val, btp: Val, par: Val, genv: Val) -> Val {
    let smap = xae_genv_structs(genv);
    let _nm = if ((!pairp(dfs)) && (!(al_truthy(&(xae_trait_all_default_p(al_at(trec, 2))))))) {
        xae_raise(concat("Impl error: impl of trait ", tname, " for ", ty, " defines no methods"))
    } else {
        true
    };
    let (tbl, g1) = xae_impl_methods_loop(dfs, trec, tname, ty, tysym, al_at(trec, 1), btp, genv, HashMap::new());
    let (tbl2, g2) = xae_impl_fill_defaults(al_at(trec, 2), tname, ty, tysym, al_at(trec, 1), btp, g1, tbl);
    let _cc = xae_impl_chk_complete(al_at(trec, 2), tbl2, tname, ty);
    let s2 = xae_impl_defer_supers((if (trec.len() >= 4) { al_at(trec, 3) } else { None }), tname, ty, map_put(xae_genv_structs(g2), xae_impl_key(tname, ty), tbl2));
    (string_to_symbol(concat(tname, "/", ty)), xae_genv_with_structs(
        g2,
        (if par.is_none() { s2 } else { map_put(s2, xae_impl_par_key(tname, ty), par) })
    ))
}

/// Rejects an impl that omits any method the trait declares.
pub fn xae_impl_chk_complete(ms: Val, tbl: Val, tname: String, ty: String) -> Val {
    if (!pairp(ms)) {
        true
    } else if (!(tbl.contains_key(string_to_symbol(al_at(head(ms), 0))))) {
        xae_raise(concat("Impl error: impl of trait ", tname, " for ", ty, " is missing method ", al_at(head(ms), 0)))
    } else {
        xae_impl_chk_complete(tail(ms), tbl, tname, ty)
    }
}

/// Evaluates an `(impl (Trait Type) (def m ...) ...)` declaration: validates the target type, rejects duplicate or
/// unknown traits, checks every method against the trait signature, and registers the impl for dispatch. The
/// parameterized `(impl ((a Ord) ...) (Trait (Ctor a ...)) ...)` shape is handled by xae-eval-impl-par. A structural
/// record target is rejected first, with the compiler's wording, whichever shape the impl has.
pub fn xae_eval_impl(args: Val, genv: Val) -> Val {
    if al_truthy(&({
        xae_t15r_chk_rec_targets(args, xae_genv_structs(genv));
        None
    })) {
        None
    } else if al_truthy(&(xae_t18b_impl_needs_p(args, xae_genv_structs(genv)))) {
        xae_t18b_eval_impl(args, genv)
    } else if al_truthy(&(xae_t15_impl_needs_mp_p(args, xae_genv_structs(genv)))) {
        xae_t15_eval_impl(args, genv)
    } else if (al_truthy(&(xae_impl_par_form_p(args))) &&
        (!(al_truthy(&(xae_impl_plain_hdr_p(head(args), xae_genv_structs(genv))))))) {
        xae_eval_impl_par(args, genv)
    } else if ((!pairp(args)) ||
        (!al_truthy(&(xae_proper_list_p(args)))) ||
        (!pairp(head(args))) ||
        (!(xae_proper_list_len_loop(head(args), 0) == 2)) ||
        (!symbolp(head(head(args)))) ||
        head(head(args)).is_none()) {
        xae_raise("Impl error: expected (impl (Trait Type) (def method ((x Type) ...) -> R body ...) ...)")
    } else {
        let smap = xae_genv_structs(genv);
        let tname = string_downcase(head(head(args)).to_string());
        let tysym = head(tail(head(args)));
        let tyok = (symbolp(tysym) && (!tysym.is_none()));
        let ty = (if al_truthy(&(tyok)) { string_downcase(tysym.to_string()) } else { "" });
        let trec = xae_lookup_trait(tname, smap);
        if trec.is_none() {
            xae_raise(concat("Impl error: unknown trait ", tname))
        } else if (!al_truthy(&(tyok))) {
            xae_raise(concat("Impl error: invalid target type ", xae_format_sexp(tysym), " for trait ", tname))
        } else if (!(al_truthy(&(xae_impl_target_ok_p(ty, smap))))) {
            xae_raise(concat("Impl error: invalid target type ", ty, " for trait ", tname))
        } else if (!((xae_lookup_impl(tname, ty, smap)).is_none())) {
            xae_raise(concat("Impl error: duplicate impl of trait ", tname, " for ", ty))
        } else {
            xae_impl_finish(tail(args), trec, tname, ty, tysym, HashMap::new(), None, genv)
        }
    }
}

/// Recognizes a parameterized impl using the shared Section 2.2 rule: the second element is a proper list
/// whose head is a symbol whose base name is none of def/defun/def-/defun-local and is not a keyword.
pub fn xae_impl_par_form_p(args: Val) -> bool {
    xae_t15_impl_par_form_p(args)
}

/// Recognizes a plain `(KnownTrait Type)` impl header, so a malformed plain impl whose first method clause happens to
/// look like a `(Trait (Ctor a))` header still reports the plain impl's own diagnostic.
pub fn xae_impl_plain_hdr_p(h: Val, smap: Val) -> bool {
    (
        pairp(h) &&
        (
            (xae_proper_list_len_loop(h, 0) == 2) &&
            (
                symbolp(head(h)) &&
                (
                    (!head(h).is_none()) &&
                    (
                        symbolp(head(tail(h))) &&
                        (
                            (!head(tail(h)).is_none()) &&
                            (!((xae_lookup_trait(string_downcase(head(h).to_string()), smap)).is_none()))
                        )
                    )
                )
            )
        )
    )
}

/// Kind and type-argument count of a parameterized impl's type constructor: list, vec, pvec, the option `?` and pair
/// are built in (the compiler's `xa-tr-ctor-arity`), any other name must be a declared generic struct or data type;
/// (values "" 0) when it is none of them.
pub fn xae_impl_par_ctor(ctor: String, smap: Val) -> Val {
    if ((ctor == "list") || (ctor == "vec") || (ctor == "pvec") || (ctor == "?")) {
        (ctor, 1)
    } else if (ctor == "pair") {
        (ctor, 2)
    } else if (((!((smap.get(string_to_symbol(concat("__stype:", ctor)))).is_none())) ||
            (!((smap.get(string_to_symbol(concat("__dtype:", ctor)))).is_none()))) &&
        numberp(xae_lookup_tdecl_arity(ctor, smap)) &&
        (xae_lookup_tdecl_arity(ctor, smap) > 0)) {
        ("user", xae_lookup_tdecl_arity(ctor, smap))
    } else {
        ("", 0)
    }
}

/// Rejects a constraint naming an undeclared trait in a parameterized impl's type-parameter list.
pub fn xae_impl_par_chk_cons(cns: Val, tname: String, key: String, smap: Val) -> bool {
    if (!pairp(cns)) {
        true
    } else {
        let bad = xae_impl_first_unknown_trait(tail(head(cns)), smap);
        if bad.is_none() {
            xae_impl_par_chk_cons(tail(cns), tname, key, smap)
        } else {
            xae_raise(concat("Impl error: unknown trait ", bad, " in constraint on type parameter ", head(head(cns)), " of impl ", tname, " for ", key))
        }
    }
}

/// First trait of a list that is not declared, or nil.
pub fn xae_impl_first_unknown_trait(trs: Val, smap: Val) -> Val {
    if (!pairp(trs)) {
        None
    } else if (xae_lookup_trait(head(trs), smap)).is_none() {
        head(trs)
    } else {
        xae_impl_first_unknown_trait(tail(trs), smap)
    }
}

/// Validates the type arguments of a parameterized impl target, each a distinct impl type parameter (an effect
/// argument such as `!e` is erased and binds nothing), returning the per-position parameter names ("" for effects).
pub fn xae_impl_par_targs(targs: Val, tpset: Val, tname: String, key: String, seen: Val, acc: Val) -> Val {
    if (!pairp(targs)) {
        reverse(acc)
    } else {
        let a = head(targs);
        if al_truthy(&(xae_eff_sym_shape_p(a))) {
            xae_impl_par_targs(tail(targs), tpset, tname, key, seen, cons("", acc))
        } else if (symbolp(a) &&
            (!a.is_none()) &&
            tpset.contains_key(string_downcase(a.to_string())) &&
            (!seen.contains_key(string_downcase(a.to_string())))) {
            let nm = string_downcase(a.to_string());
            xae_impl_par_targs(tail(targs), tpset, tname, key, map_put(seen, nm, true), cons(nm, acc))
        } else {
            xae_raise(concat("Impl error: type argument ", xae_format_sexp(a), " of the target of impl ", tname, " for ", key, " must be a distinct type parameter of the impl"))
        }
    }
}

/// Rejects a parameterized impl type parameter that its target type never mentions (nothing could bind it).
pub fn xae_impl_par_chk_used(tps: Val, names: Val, tname: String, key: String) -> bool {
    if (!pairp(tps)) {
        true
    } else if al_truthy(&(xae_eff_member_p(head(tps), names))) {
        xae_impl_par_chk_used(tail(tps), names, tname, key)
    } else {
        xae_raise(concat("Impl error: type parameter ", head(tps), " of impl ", tname, " for ", key, " does not appear in its target type"))
    }
}

/// Constraint traits of each target position (nil for an unconstrained parameter or an effect argument).
pub fn xae_impl_par_traits(names: Val, cns: Val, acc: Val) -> Val {
    if (!pairp(names)) {
        reverse(acc)
    } else {
        xae_impl_par_traits(tail(names), cns, cons((if (head(names) == "") { None } else { xae_tcon_traits_of(cns, head(names)) }), acc))
    }
}

/// Evaluates a Wave-T11 parameterized impl `(impl ((a Ord) ...) (Trait (Ctor a ...)) defs ...)`. The impl is keyed by
/// its type constructor (list, vec, pair or a generic struct/ADT), so a second impl of the same trait for the same
/// constructor (parameterized or not) is the duplicate-impl coherence error. Each dispatch validates the elements
/// the constrained positions hold against their traits (xae-trait-par-chk); an empty container is vacuously valid.
pub fn xae_eval_impl_par(args: Val, genv: Val) -> Val {
    let smap = xae_genv_structs(genv);
    let hdr = head(tail(args));
    let tname = string_downcase(head(hdr).to_string());
    let tysym = head(tail(hdr));
    let trec = xae_lookup_trait(tname, smap);
    if trec.is_none() {
        xae_raise(concat("Impl error: unknown trait ", tname))
    } else if ((!al_truthy(&(xae_proper_list_p(tysym)))) || (!symbolp(head(tysym))) || head(tysym).is_none()) {
        xae_raise(concat("Impl error: invalid target type ", xae_format_sexp(tysym), " for trait ", tname))
    } else {
        let key = string_downcase(head(tysym).to_string());
        let (kind, arity) = xae_impl_par_ctor(key, smap);
        let (tps, eps, cns, _wc) = xae_parse_fn_tparams_loop(head(args), concat("impl ", tname), HashMap::new(), None, None, None);
        if (kind == "") {
            xae_raise(concat("Impl error: invalid target type ", xae_format_sexp(tysym), " for trait ", tname))
        } else if pairp(eps) {
            xae_raise(concat("Impl error: effect parameters are not supported in the type parameters of impl ", tname, " for ", key))
        } else if tps.is_none() {
            xae_raise(concat("Impl error: parameterized impl of trait ", tname, " for ", key, " declares no type parameters"))
        } else if (!(xae_proper_list_len_loop(tail(tysym), 0) == arity)) {
            xae_raise(concat("Impl error: target type ", xae_format_sexp(tysym), " of impl ", tname, " expects ", arity.to_string(), " type arguments"))
        } else if (!((xae_lookup_impl(tname, key, smap)).is_none())) {
            xae_raise(concat("Impl error: duplicate impl of trait ", tname, " for ", key))
        } else {
            let _cv = xae_impl_par_chk_cons(cns, tname, key, smap);
            let tpset = xae_tparam_set(tps, HashMap::new());
            let names = xae_impl_par_targs(tail(tysym), tpset, tname, key, HashMap::new(), None);
            let _us = xae_impl_par_chk_used(tps, names, tname, key);
            let par = vec![kind, names, xae_impl_par_traits(names, cns, None)];
            xae_impl_finish(tail(tail(args)), trec, tname, key, tysym, tpset, par, genv)
        }
    }
}

/// Collects the parameter names a constrained generic header declares with exactly one type parameter.
pub fn xae_tcon_params_of(ps: Val, tp: String, acc: Val) -> Val {
    if (!pairp(ps)) {
        reverse(acc)
    } else {
        let p = head(ps);
        xae_tcon_params_of(tail(ps), tp, if (pairp(p) &&
                symbolp(head(p)) &&
                (!head(p).is_none()) &&
                pairp(tail(p)) &&
                symbolp(head(tail(p))) &&
                (!head(tail(p)).is_none()) &&
                (string_downcase(head(tail(p)).to_string()) == tp)) {
            cons(head(p), acc)
        } else {
            acc
        })
    }
}

/// Builds the runtime spec `((tp (trait ...) (param ...)) ...)` a constrained generic checks on entry, skipping
/// constraints whose type parameter types no parameter (nothing observable to check).
pub fn xae_tcon_spec(cs: Val, params: Val, acc: Val) -> Val {
    if (!pairp(cs)) {
        reverse(acc)
    } else {
        let c = head(cs);
        let names = xae_tcon_params_of(params, head(c), None);
        xae_tcon_spec(tail(cs), params, (if names.is_none() { acc } else { cons(vec![head(c), tail(c), names], acc) }))
    }
}

/// Rejects a constrained generic header naming a trait that is not declared.
pub fn xae_validate_constraint_traits(traits: Val, tp: String, fname: String, smap: Val) -> Val {
    if (!pairp(traits)) {
        true
    } else if (xae_lookup_trait(head(traits), smap)).is_none() {
        xae_raise(concat("Type error: unknown trait ", head(traits), " in constraint on type parameter ", tp, " of ", fname))
    } else {
        xae_validate_constraint_traits(tail(traits), tp, fname, smap)
    }
}

/// Validates every trait constraint of a def/defun header against the declared traits.
pub fn xae_validate_constraints(cs: Val, fname: String, smap: Val) -> Val {
    if (!pairp(cs)) {
        true
    } else {
        xae_validate_constraint_traits(tail(head(cs)), head(head(cs)), fname, smap);
        xae_validate_constraints(tail(cs), fname, smap)
    }
}

/// Rejects a constrained generic call whose concrete type implements none of the required traits (an int or num
/// impl covers a narrower numeric type under the most-specific-impl rule).
pub fn xae_tcon_chk_traits(traits: Val, tp: String, ty: String, smap: Val) -> Val {
    if (!pairp(traits)) {
        true
    } else if (xae_trait_resolve_name(head(traits), ty, smap)).is_none() {
        xae_raise(concat("Type error: type ", ty, " does not implement trait ", head(traits), " (required by type parameter ", tp, ")"))
    } else {
        xae_tcon_chk_traits(tail(traits), tp, ty, smap)
    }
}

/// Collects the values the calling frame binds to the parameters declared with one constrained type parameter.
pub fn xae_tcon_arg_vals(names: Val, lenv: Val, acc: Val) -> Val {
    if (!pairp(names)) {
        reverse(acc)
    } else {
        let ent = xae_lenv_find(head(names), lenv);
        xae_tcon_arg_vals(tail(names), lenv, (if ent.is_none() { acc } else { cons(tail(ent), acc) }))
    }
}

/// Type key one argument binds a constrained type parameter to: the impl its first trait selects, else its own
/// runtime type name.
pub fn xae_tcon_bind_key(v: Val, traits: Val, smap: Val) -> String {
    let k = (if pairp(traits) { xae_trait_resolve_val(head(traits), v, smap) } else { None });
    if k.is_none() {
        xae_trait_val_tyname(v, smap)
    } else {
        k
    }
}

/// Resolves the single type a constrained type parameter is bound to in this call, joining fixnum and BigInt
/// arguments to int and rejecting a call that binds the parameter to two types that do not join.
pub fn xae_tcon_bind_loop(vals: Val, traits: Val, tp: String, smap: Val, found: String) -> String {
    if (!pairp(vals)) {
        found
    } else {
        let k = xae_tcon_bind_key(head(vals), traits, smap);
        let j = (if (found == "") { k } else { xae_tyname_join(found, k) });
        if (j == "") {
            xae_raise(concat("Type error: type parameter ", tp, " is bound to both ", found, " and ", k, " in the same call"))
        } else {
            xae_tcon_bind_loop(tail(vals), traits, tp, smap, j)
        }
    }
}

/// Checks every argument bound to one constrained type parameter against each required trait, including the
/// element constraints of a parameterized impl it selects.
pub fn xae_tcon_vals_chk(vals: Val, traits: Val, tp: String, smap: Val) -> bool {
    if (!pairp(vals)) {
        true
    } else {
        xae_tcon_val_traits_chk(head(vals), traits, tp, smap);
        xae_tcon_vals_chk(tail(vals), traits, tp, smap)
    }
}

/// Checks one argument against each trait a constrained type parameter requires.
pub fn xae_tcon_val_traits_chk(v: Val, traits: Val, tp: String, smap: Val) -> bool {
    if (!pairp(traits)) {
        true
    } else {
        let k = xae_trait_resolve_val(head(traits), v, smap);
        if k.is_none() {
            xae_raise(concat("Type error: type ", xae_trait_val_tyname(v, smap), " does not implement trait ", head(traits), " (required by type parameter ", tp, ")"))
        } else {
            xae_trait_par_chk(head(traits), k, v, smap);
            xae_tcon_val_traits_chk(v, tail(traits), tp, smap)
        }
    }
}

/// Checks one constrained type parameter of the calling frame: a consistent binding first, then its traits.
pub fn xae_tcon_check_one(ent: Val, lenv: Val, genv: Val) -> Val {
    let smap = xae_genv_structs(genv);
    let vals = xae_tcon_arg_vals(nth(2, ent), lenv, None);
    let _b = xae_tcon_bind_loop(vals, head(tail(ent)), head(ent), smap, "");
    xae_tcon_vals_chk(vals, head(tail(ent)), head(ent), smap)
}

/// Verifies every trait constraint of a constrained generic call before its body runs.
pub fn xae_tcon_check(spec: Val, lenv: Val, genv: Val) -> Val {
    if (!pairp(spec)) {
        true
    } else {
        xae_tcon_check_one(head(spec), lenv, genv);
        xae_tcon_check(tail(spec), lenv, genv)
    }
}

/// Reads the trait list of one type parameter from a parsed constraint list.
pub fn xae_tcon_traits_of(cs: Val, tp: String) -> Val {
    if (!pairp(cs)) {
        None
    } else if (head(head(cs)) == tp) {
        tail(head(cs))
    } else {
        xae_tcon_traits_of(tail(cs), tp)
    }
}

/// Tests whether a trait name appears in a constraint's trait list.
pub fn xae_tcon_has_trait_p(tr: String, xs: Val) -> bool {
    if (!pairp(xs)) {
        None
    } else if (head(xs) == tr) {
        true
    } else {
        xae_tcon_has_trait_p(tr, tail(xs))
    }
}

/// Transitive supertrait closure of a trait list, deduplicated: a `(a Ord)` constraint grants every trait Ord inherits.
pub fn xae_trait_closure(todo: Val, smap: Val, acc: Val) -> Val {
    if (!pairp(todo)) {
        reverse(acc)
    } else if al_truthy(&(xae_eff_member_p(head(todo), acc))) {
        xae_trait_closure(tail(todo), smap, acc)
    } else {
        let trec = xae_lookup_trait(head(todo), smap);
        xae_trait_closure(append((if (vecp(trec) && (trec.len() >= 4)) { al_at(trec, 3) } else { None }), tail(todo)), smap, cons(head(todo), acc))
    }
}

/// Maps each parameter whose declared type is a generic type parameter to `(tparam . traits)` for the audit below,
/// the traits being the transitive supertrait closure of the declared constraints.
pub fn xae_tcall_pmap(ps: Val, tpset: Val, cs: Val, smap: Val, acc: Val) -> Val {
    if (!pairp(ps)) {
        acc
    } else {
        let p = head(ps);
        xae_tcall_pmap(tail(ps), tpset, cs, smap, if (pairp(p) &&
                symbolp(head(p)) &&
                (!head(p).is_none()) &&
                pairp(tail(p)) &&
                symbolp(head(tail(p))) &&
                (!head(tail(p)).is_none()) &&
                tpset.contains_key(string_downcase(head(tail(p)).to_string()))) {
            {
                let tp = string_downcase(head(tail(p)).to_string());
                map_put(acc, string_downcase(head(p).to_string()), cons(tp, xae_trait_closure(xae_tcon_traits_of(cs, tp), smap, None)))
            }
        } else {
            acc
        })
    }
}

/// Removes let/let*/par-let binder names from the trait-call audit scope.
pub fn xae_tcall_drop_let(bnds: Val, pmap: Val) -> Val {
    if (!pairp(bnds)) {
        pmap
    } else {
        let b = head(bnds);
        xae_tcall_drop_let(tail(bnds), (if (!pairp(b)) { pmap } else { (if (symbolp(head(b)) && (!head(b).is_none())) { map_del(pmap, string_downcase(head(b).to_string())) } else { (if (pairp(head(b)) && symbolp(head(head(b))) && (!head(head(b)).is_none())) { map_del(pmap, string_downcase(head(head(b)).to_string())) } else { pmap }) }) }))
    }
}

/// Removes lambda/bind/mv-let binder names from the trait-call audit scope.
pub fn xae_tcall_drop_params(ps: Val, pmap: Val) -> Val {
    if (!pairp(ps)) {
        pmap
    } else {
        let p = head(ps);
        xae_tcall_drop_params(tail(ps), (if (symbolp(p) && (!p.is_none())) { map_del(pmap, string_downcase(p.to_string())) } else { (if (pairp(p) && symbolp(head(p)) && (!head(p).is_none())) { map_del(pmap, string_downcase(head(p).to_string())) } else { pmap }) }))
    }
}

/// Rejects a trait method applied to a value whose declared type is a type parameter the header does not constrain
/// with that trait: no instantiation could pick an impl, so the typechecker rejects it and so does the evaluator.
pub fn xae_tcall_chk_args(args: Val, hn: String, tr: String, pmap: Val) -> Val {
    if (!pairp(args)) {
        true
    } else {
        let a = head(args);
        let ent = (if (symbolp(a) && (!a.is_none())) { pmap.get(string_downcase(a.to_string())) } else { None });
        if ((!ent.is_none()) && (xae_tcon_has_trait_p(tr, tail(ent))).is_none()) {
            xae_raise(concat("Type error: type parameter ", head(ent), " lacks required trait constraint ", tr))
        } else {
            xae_tcall_chk_args(tail(args), hn, tr, pmap)
        }
    }
}

/// Audits one call head: only a registered trait method can make its arguments an unconstrained trait call.
pub fn xae_tcall_chk_call(hn: String, args: Val, pmap: Val, smap: Val) -> Val {
    let tr = xae_trait_of_method(hn, smap);
    if tr.is_none() {
        true
    } else {
        xae_tcall_chk_args(args, hn, tr, pmap)
    }
}

/// Walks a list of body forms for unconstrained trait calls.
pub fn xae_tcall_walk(forms: Val, pmap: Val, smap: Val) -> Val {
    if (!pairp(forms)) {
        true
    } else {
        xae_tcall_walk_one(head(forms), pmap, smap);
        xae_tcall_walk(tail(forms), pmap, smap)
    }
}

/// Walks `let` / `par-let` binding RHS forms under outer `pmap`, then returns `pmap` with bound names dropped.
pub fn xae_tcall_walk_let_bnds(bnds: Val, pmap: Val, bmap: Val, is_star: Val, smap: Val) -> Val {
    if (!pairp(bnds)) {
        bmap
    } else {
        let b = head(bnds);
        let rhs = (if (pairp(b) && pairp(tail(b))) { tail(b) } else { None });
        let _r = if rhs.is_none() {
            true
        } else {
            xae_tcall_walk(rhs, (if al_truthy(&(is_star)) { bmap } else { pmap }), smap)
        };
        let nbmap = xae_tcall_drop_let(vec![b], bmap);
        xae_tcall_walk_let_bnds(tail(bnds), pmap, nbmap, is_star, smap)
    }
}

/// Walks `cond` clauses as expression lists rather than calls.
pub fn xae_tcall_walk_cond(cls: Val, pmap: Val, smap: Val) -> Val {
    if (!pairp(cls)) {
        true
    } else {
        if pairp(head(cls)) {
            xae_tcall_walk(head(cls), pmap, smap);
        } else {
            true;
        }
        xae_tcall_walk_cond(tail(cls), pmap, smap)
    }
}

/// Walks `case` clause bodies without mistaking datum keys for calls.
pub fn xae_tcall_walk_case(cls: Val, pmap: Val, smap: Val) -> Val {
    if (!pairp(cls)) {
        true
    } else {
        if pairp(head(cls)) {
            xae_tcall_walk(tail(head(cls)), pmap, smap);
        } else {
            true;
        }
        xae_tcall_walk_case(tail(cls), pmap, smap)
    }
}

/// Removes every pattern-bound variable (skipping quoted data, wildcards, and ADT constructors) from `pmap`.
pub fn xae_tcall_drop_pat_loop(pat: Val, pmap: Val, smap: Val) -> Val {
    if (pat.is_none() || al_eq(pat, true) || numberp(pat) || stringp(pat)) {
        pmap
    } else if symbolp(pat) {
        let s = string_downcase(pat.to_string());
        if ((s == "_") || (s == "nil") || (s == "t") || (!((xae_dvar_lookup(pat, smap)).is_none()))) {
            pmap
        } else {
            map_del(pmap, s)
        }
    } else if pairp(pat) {
        if (symbolp(head(pat)) &&
            (!head(pat).is_none()) &&
            al_truthy(&({
                let h = string_downcase(head(pat).to_string());
                ((h == "quote") || ((h == "quasiquote") || (h == "__xa_vec_lit")))
            }))) {
            pmap
        } else {
            xae_tcall_drop_pat_loop(tail(pat), xae_tcall_drop_pat_loop(head(pat), pmap, smap), smap)
        }
    } else {
        pmap
    }
}

/// Drops pattern-bound names of a match/recv-match arm (`else` catch-all binds nothing).
pub fn xae_tcall_drop_pat(pat: Val, pmap: Val, smap: Val) -> Val {
    if (symbolp(pat) && (!pat.is_none()) && (string_downcase(pat.to_string()) == "else")) {
        pmap
    } else {
        xae_tcall_drop_pat_loop(pat, pmap, smap)
    }
}

/// Audits `match` / `recv-match` arms, dropping each clause's pattern binders for its guard and body.
pub fn xae_tcall_walk_match_cls(cls: Val, is_recv: bool, pmap: Val, smap: Val) -> Val {
    if (!pairp(cls)) {
        true
    } else {
        let c = head(cls);
        if pairp(c) {
            let pat = head(c);
            let crem = tail(c);
            if (al_truthy(&(is_recv)) &&
                pairp(pat) &&
                symbolp(head(pat)) &&
                (!head(pat).is_none()) &&
                (string_downcase(head(pat).to_string()) == ":after")) {
                xae_tcall_walk(tail(pat), pmap, smap);
                xae_tcall_walk(crem, pmap, smap);
            } else {
                let pm2 = xae_tcall_drop_pat(pat, pmap, smap);
                if (pairp(crem) &&
                    symbolp(head(crem)) &&
                    (!head(crem).is_none()) &&
                    (string_downcase(head(crem).to_string()) == ":when") &&
                    pairp(tail(crem))) {
                    xae_tcall_walk_one(head(tail(crem)), pm2, smap);
                    xae_tcall_walk(tail(tail(crem)), pm2, smap);
                } else {
                    xae_tcall_walk(crem, pm2, smap);
                }
            }
        } else {
            true;
        }
        xae_tcall_walk_match_cls(tail(cls), is_recv, pmap, smap)
    }
}

/// Audits depth-0 unquote holes inside a quasiquote template for unconstrained trait-method calls.
pub fn xae_tcall_walk_qq(q: Val, depth: i64, pmap: Val, smap: Val) -> Val {
    if (!pairp(q)) {
        true
    } else if (symbolp(head(q)) && (!head(q).is_none()) && pairp(tail(q)) && tail(tail(q)).is_none()) {
        let hn = string_downcase(head(q).to_string());
        if ((hn == "unquote") || (hn == "unquote-splicing")) {
            if (depth == 0) {
                xae_tcall_walk_one(head(tail(q)), pmap, smap)
            } else {
                xae_tcall_walk_qq(head(tail(q)), al_wrap((depth - 1)), pmap, smap)
            }
        } else if (hn == "quasiquote") {
            xae_tcall_walk_qq(head(tail(q)), al_wrap((depth + 1)), pmap, smap)
        } else {
            xae_tcall_walk_qq(head(q), depth, pmap, smap);
            xae_tcall_walk_qq(tail(q), depth, pmap, smap)
        }
    } else {
        xae_tcall_walk_qq(head(q), depth, pmap, smap);
        xae_tcall_walk_qq(tail(q), depth, pmap, smap)
    }
}

/// Walks one body form, auditing initializers, RHSes, scrutinees, and unquoted quasiquote holes in their true
/// lexical scope and dropping names rebound by let/let*/par-let/lambda/bind/mv-let/match/recv-match.
pub fn xae_tcall_walk_one(f: Val, pmap: Val, smap: Val) -> Val {
    if (pmap.len() == 0) {
        true
    } else if (!pairp(f)) {
        true
    } else if (!al_truthy(&(xae_proper_list_p(f)))) {
        true
    } else if (!(symbolp(head(f)) && (!head(f).is_none()))) {
        xae_tcall_walk(f, pmap, smap)
    } else {
        let hn = string_downcase(head(f).to_string());
        let rest = tail(f);
        if (hn == "quote") {
            true
        } else if (hn == "pack-dyn") {
            if (pairp(rest) && pairp(tail(rest))) {
                xae_tcall_walk_one(head(tail(rest)), pmap, smap)
            } else {
                true
            }
        } else if (hn == "quasiquote") {
            if pairp(rest) {
                xae_tcall_walk_qq(head(rest), 0, pmap, smap)
            } else {
                true
            }
        } else if (hn == "match") {
            if pairp(rest) {
                xae_tcall_walk_one(head(rest), pmap, smap);
                xae_tcall_walk_match_cls(tail(rest), None, pmap, smap)
            } else {
                true
            }
        } else if (hn == "recv-match") {
            xae_tcall_walk_match_cls(rest, true, pmap, smap)
        } else if (hn == "case") {
            if pairp(rest) {
                xae_tcall_walk_one(head(rest), pmap, smap);
                xae_tcall_walk_case(tail(rest), pmap, smap)
            } else {
                true
            }
        } else if (hn == "cond") {
            xae_tcall_walk_cond(rest, pmap, smap)
        } else if ((hn == "let") || (hn == "let*") || (hn == "par-let")) {
            if pairp(rest) {
                let bmap = xae_tcall_walk_let_bnds(head(rest), pmap, pmap, (hn == "let*"), smap);
                xae_tcall_walk(tail(rest), bmap, smap)
            } else {
                true
            }
        } else if ((hn == "bind") || (hn == "mv-let")) {
            if (pairp(rest) && pairp(tail(rest))) {
                xae_tcall_walk_one(head(tail(rest)), pmap, smap);
                xae_tcall_walk(tail(tail(rest)), xae_tcall_drop_params(head(rest), pmap), smap)
            } else {
                true
            }
        } else if (hn == "lambda") {
            if pairp(rest) {
                xae_tcall_walk(tail(rest), xae_tcall_drop_params(head(rest), pmap), smap)
            } else {
                true
            }
        } else {
            xae_tcall_chk_call(hn, rest, pmap, smap);
            xae_tcall_walk(rest, pmap, smap)
        }
    }
}

/// Audits a generic def body for trait calls on unconstrained type parameters (a no-op without type parameters).
pub fn xae_tcall_chk_body(body: Val, params: Val, tpset: Val, cs: Val, smap: Val) -> Val {
    let pmap = xae_tcall_pmap(params, tpset, cs, smap, HashMap::new());
    if (pmap.len() == 0) {
        true
    } else {
        xae_tcall_walk(body, pmap, smap)
    }
}

/// Rejects a top-level definition that would replace a trait method's dispatcher with an ordinary function, with
/// the compiler's diagnostic for the same collision.
pub fn xae_chk_not_trait_method(nm: Symbol, smap: Val) -> bool {
    let low = string_downcase(nm.to_string());
    let tr = xae_trait_of_method(low, smap);
    if tr.is_none() {
        true
    } else {
        xae_raise(concat("Trait error: method ", low, " of trait ", tr, " collides with the definition of ", low, " in this unit"))
    }
}

/// Lowercase hex digit of one nibble, the alphabet of the `z<hh>` byte escape.
pub fn xae_xat_hex(v: i64) -> String {
    (&"0123456789abcdef"[v..al_wrap((v + 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
}

/// Z-encodes one already lowercased name component in O(N) time using chunk accumulation and `bytes-concat`.
// local
fn xae_xat_sanitize_chunks(s: String, i: i64, n: i64, seg: i64, acc: Val) -> String {
    if (i >= n) {
        if (acc.is_none() && (seg == 0)) {
            s
        } else {
            bytes_concat(
                reverse(
                    if (seg < n) {
                        cons((&s[seg..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)
                    } else {
                        acc
                    }
                )
            )
        }
    } else {
        let c = al_at(s, i);
        if ((!(c == 122)) && (((c >= 97) && (c <= 122)) || ((c >= 48) && (c <= 57)))) {
            xae_xat_sanitize_chunks(s, al_wrap((i + 1)), n, seg, acc)
        } else {
            let acc1 = if (i > seg) {
                cons((&s[seg..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)
            } else {
                acc
            };
            let esc = (if (c == 122) { "zz" } else { concat("z", xae_xat_hex((c >> 4)), xae_xat_hex((c & 15))) });
            xae_xat_sanitize_chunks(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons(esc, acc1))
        }
    }
}

/// Z-encodes one already lowercased name component, the compiler's shared mangling contract (`xa-tr-zenc`).
pub fn xae_xat_sanitize_loop(s: String, i: i64, n: i64, acc: String) -> String {
    let body = xae_xat_sanitize_chunks(s, i, n, i, None);
    if (acc.len() == 0) {
        body
    } else {
        concat(acc, body)
    }
}

/// Lowercases and z-encodes a trait, type or method component of a generated name.
pub fn xae_xat_sanitize(s: String) -> String {
    let low = string_downcase(s);
    xae_xat_sanitize_chunks(low, 0, low.len(), 0, None)
}

/// Value of one lowercase hex digit of a `z<hh>` escape, or -1 for any other byte.
pub fn xae_xat_hex_val(c: i64) -> i64 {
    if ((c >= 48) && (c <= 57)) {
        al_wrap((c - 48))
    } else if ((c >= 97) && (c <= 102)) {
        al_wrap((c - 87))
    } else {
        -1
    }
}

/// Decodes one z-encoded component left to right in O(N) time using chunk accumulation; nil on malformed input.
// local
fn xae_xat_unsanitize_chunks(s: String, i: i64, n: i64, seg: i64, acc: Val) -> Val {
    if (i >= n) {
        if (acc.is_none() && (seg == 0)) {
            s
        } else {
            bytes_concat(
                reverse(
                    if (seg < n) {
                        cons((&s[seg..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)
                    } else {
                        acc
                    }
                )
            )
        }
    } else if (!(al_at(s, i) == 122)) {
        xae_xat_unsanitize_chunks(s, al_wrap((i + 1)), n, seg, acc)
    } else if ((al_wrap((i + 1)) < n) && (al_at(s, al_wrap((i + 1))) == 122)) {
        let acc1 = if (i > seg) {
            cons((&s[seg..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)
        } else {
            acc
        };
        xae_xat_unsanitize_chunks(s, al_wrap((i + 2)), n, al_wrap((i + 2)), cons("z", acc1))
    } else if (al_wrap((i + 2)) >= n) {
        None
    } else {
        let hi = xae_xat_hex_val(al_at(s, al_wrap((i + 1))));
        let lo = xae_xat_hex_val(al_at(s, al_wrap((i + 2))));
        if ((hi < 0) || (lo < 0)) {
            None
        } else {
            let acc1 = if (i > seg) {
                cons((&s[seg..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)
            } else {
                acc
            };
            xae_xat_unsanitize_chunks(s, al_wrap((i + 3)), n, al_wrap((i + 3)), cons(bytes_byte(al_wrap((al_wrap((hi * 16)) + lo))), acc1))
        }
    }
}

/// Decodes one z-encoded component left to right, the inverse of `xae-xat-sanitize-loop` (the compiler's
/// `xa-tr-zdec-loop`); nil when the component is not a well-formed encoding.
pub fn xae_xat_unsanitize_loop(s: String, i: i64, n: i64, acc: String) -> Val {
    let body = xae_xat_unsanitize_chunks(s, i, n, i, None);
    if body.is_none() {
        None
    } else if (acc.len() == 0) {
        body
    } else {
        concat(acc, body)
    }
}

/// Trait an impl helper `__xat_impl_<trait>_<type>_<method>` implements a method of (`mz2ford` -> `m/ord`), or nil for
/// any other name; module privacy checks a helper reference as this trait (the compiler's `xa-tr-helper-trait`).
pub fn xae_xat_helper_trait(nm: String) -> Val {
    if ((nm.len() > 11) &&
        (al_at(nm, 0) == 95) &&
        (al_at(nm, 4) == 116) &&
        ((&nm[0..11] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__xat_impl_")) {
        let e = string_find(nm, "_", 11);
        if (e < 12) {
            None
        } else {
            xae_xat_unsanitize_loop((&nm[11..e] /* approximate: byte-string sub, panics off a UTF-8 boundary */), 0, al_wrap((e - 11)), "")
        }
    } else {
        None
    }
}

/// Builds the impl helper name `__xat_impl_<trait>_<type>_<method>` an impl method is also bound to. The method
/// component is the trait's base name: a trait declared inside `(module m ...)` names its methods `m/cmp` and an
/// impl written in another module defines them under its own prefix, while both describe the one method `cmp`
/// of the one trait `m/Ord`, whose qualified name already keeps the helper apart from every other trait's.
pub fn xae_xat_impl_name(tr: String, ty: String, m: String) -> String {
    concat("__xat_impl_", xae_xat_sanitize(tr), "_", xae_xat_sanitize(ty), "_", xae_xat_sanitize(xae_base_name(m)))
}

/// Last start index of `pat` in `s`, or -1: the split point of a `<fn>__xat_<type>` specialization name.
pub fn xae_xat_rfind_loop(s: String, pat: String, i: i64, best: i64) -> i64 {
    if (i < 0) {
        best
    } else {
        xae_xat_rfind_loop(s, pat, string_find(s, pat, al_wrap((i + 1))), i)
    }
}

/// Entry point of the reverse search, seeded with the first occurrence.
pub fn xae_xat_rfind(s: String, pat: String) -> i64 {
    xae_xat_rfind_loop(s, pat, string_find(s, pat, 0), -1)
}

/// Splits a mangled type suffix on `_`, one component per constrained type parameter of the specialization.
pub fn xae_xat_split_us(s: String, i: i64, st: i64, acc: Val) -> Val {
    if (i >= s.len()) {
        reverse(cons((&s[st..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc))
    } else if (al_at(s, i) == 95) {
        xae_xat_split_us(s, al_wrap((i + 1)), al_wrap((i + 1)), cons((&s[st..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc))
    } else {
        xae_xat_split_us(s, al_wrap((i + 1)), st, acc)
    }
}

/// Tests that a concrete type implements every trait one constrained type parameter requires.
pub fn xae_xat_impls_all_p(traits: Val, ty: String, smap: Val) -> bool {
    if (!pairp(traits)) {
        true
    } else if (xae_trait_resolve_name(head(traits), ty, smap)).is_none() {
        None
    } else {
        xae_xat_impls_all_p(tail(traits), ty, smap)
    }
}

/// Tests that the type components of a specialization name match the generic's constraints one for one.
pub fn xae_xat_spec_tys_ok_p(cns: Val, tys: Val, smap: Val) -> bool {
    if ((!pairp(cns)) && (!pairp(tys))) {
        true
    } else if ((!pairp(cns)) || (!pairp(tys))) {
        None
    } else if (!(al_truthy(&(xae_xat_impls_all_p(tail(head(cns)), head(tys), smap))))) {
        None
    } else {
        xae_xat_spec_tys_ok_p(tail(cns), tail(tys), smap)
    }
}

/// Concrete type one z-encoded component of a specialization name denotes: a primitive or a declared struct or data
/// type whose encoded name equals it (the encoding is injective, so at most one does), or nil.
pub fn xae_xat_comp_type(comp: String, smap: Val) -> Val {
    let prim = xae_xat_comp_prim(comp, vec!["i64", "f64", "str", "sym", "bool", "int", "num"]);
    if prim.is_none() {
        xae_xat_comp_decl(comp, map_keys(smap))
    } else {
        prim
    }
}

/// Primitive type whose encoded name equals a component, or nil.
pub fn xae_xat_comp_prim(comp: String, cands: Val) -> Val {
    if (!pairp(cands)) {
        None
    } else if (xae_xat_sanitize(head(cands)) == comp) {
        head(cands)
    } else {
        xae_xat_comp_prim(comp, tail(cands))
    }
}

/// Declared struct or data type (an `__stype:` / `__dtype:` registry key) whose encoded name equals a component.
pub fn xae_xat_comp_decl(comp: String, ks: Val) -> Val {
    if (!pairp(ks)) {
        None
    } else {
        let k = head(ks).to_string();
        let ty = if ((k.len() > 8) &&
                (((&k[0..8] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__stype:") ||
                    ((&k[0..8] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__dtype:"))) {
            (&k[8..k.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else {
            None
        };
        if ((!ty.is_none()) && (xae_xat_sanitize(ty) == comp)) {
            ty
        } else {
            xae_xat_comp_decl(comp, tail(ks))
        }
    }
}

/// Concrete types of every component of a specialization suffix, or nil when one denotes no type.
pub fn xae_xat_comp_types(comps: Val, smap: Val, acc: Val) -> Val {
    if (!pairp(comps)) {
        reverse(acc)
    } else {
        let ty = xae_xat_comp_type(head(comps), smap);
        if ty.is_none() {
            None
        } else {
            xae_xat_comp_types(tail(comps), smap, cons(ty, acc))
        }
    }
}

/// Resolves a `<fn>__xat_<type>...` specialization name to the constrained generic it instantiates, so source
/// written against the compiler's naming contract runs unchanged. The last `__xat_` splits the name (z-encoded
/// components never contain `_`, so a suffix never holds another marker), and only a name whose components all
/// denote types satisfying the generic's constraints resolves; anything else stays an unbound symbol.
pub fn xae_xat_spec_lookup(s: Symbol, genv: Vec<Val>) -> Val {
    let nm = string_downcase(s.to_string());
    let i = xae_xat_rfind(nm, "__xat_");
    if (i <= 0) {
        None
    } else {
        let fnm = (&nm[0..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        let sfx = (&nm[al_wrap((i + 6))..nm.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        let smap = xae_genv_structs(genv);
        let cns = smap.get(string_to_symbol(concat("__xat_gcons:", fnm)));
        let clo = al_map_get_or(xae_genv_bindings(genv), string_to_symbol(fnm), xae_unbound_sentinel);
        let tys = if cns.is_none() {
            None
        } else {
            xae_xat_comp_types(xae_xat_split_us(sfx, 0, 0, None), smap, None)
        };
        if (cns.is_none() ||
            al_eq(clo, xae_unbound_sentinel) ||
            (!(al_truthy(&(xae_xat_spec_tys_ok_p(cns, tys, smap)))))) {
            None
        } else {
            clo
        }
    }
}

/// Collects the head name of every call form in one expression, leaving quoted data alone.
pub fn xae_xat_heads(f: Val, acc: Val) -> Val {
    if (!pairp(f)) {
        acc
    } else if (!al_truthy(&(xae_proper_list_p(f)))) {
        acc
    } else if (!(symbolp(head(f)) && (!head(f).is_none()))) {
        xae_xat_heads_l(f, acc)
    } else {
        let hn = string_downcase(head(f).to_string());
        if ((hn == "quote") || (hn == "quasiquote")) {
            acc
        } else {
            xae_xat_heads_l(tail(f), cons(hn, acc))
        }
    }
}

/// Walks a list of forms for call heads.
pub fn xae_xat_heads_l(fs: Val, acc: Val) -> Val {
    if (!pairp(fs)) {
        acc
    } else {
        xae_xat_heads_l(tail(fs), xae_xat_heads(head(fs), acc))
    }
}

/// All call heads of a def body, the raw edge list the specialization-depth audit filters later (a callee defined
/// after this def is still an edge, so the list is kept unfiltered).
pub fn xae_xat_heads_all(body: Val) -> Val {
    xae_xat_heads_l(body, None)
}

/// Tests whether the compiler can see a static type for one argument expression. Only a call to a user def that
/// declares no return type is opaque; literals, variables, builtins and typed defs all carry a type.
pub fn xae_xat_ty_known_p(e: Val, smap: Val) -> bool {
    if (!pairp(e)) {
        true
    } else if (!al_truthy(&(xae_proper_list_p(e)))) {
        true
    } else if (!(symbolp(head(e)) && (!head(e).is_none()))) {
        true
    } else {
        (smap.get(string_to_symbol(concat("__xat_noret:", string_downcase(head(e).to_string()))))).is_none()
    }
}

/// Tests whether some argument sitting at a parameter declared with type parameter `tp` has a visible type.
pub fn xae_xat_tp_inferable_p(ps: Val, args: Val, tp: String, smap: Val) -> bool {
    if ((!pairp(ps)) || (!pairp(args))) {
        None
    } else if (pairp(head(ps)) &&
        pairp(tail(head(ps))) &&
        symbolp(head(tail(head(ps)))) &&
        (!head(tail(head(ps))).is_none()) &&
        (string_downcase(head(tail(head(ps))).to_string()) == tp) &&
        al_truthy(&(xae_xat_ty_known_p(head(args), smap)))) {
        true
    } else {
        xae_xat_tp_inferable_p(tail(ps), tail(args), tp, smap)
    }
}

/// Rejects a call that leaves a constrained type parameter undetermined: with no call-site type to unify against,
/// the monomorphizer has no instance to emit, so this is a compile-time error and never a run-time dispatch.
pub fn xae_xat_chk_cons(cns: Val, ps: Val, args: Val, hn: String, smap: Val) -> Val {
    if (!pairp(cns)) {
        true
    } else {
        let tp = head(head(cns));
        let pos = xae_tcon_params_of(ps, tp, None);
        if (pos.is_none() || al_truthy(&(xae_xat_tp_inferable_p(ps, args, tp, smap)))) {
            xae_xat_chk_cons(tail(cns), ps, args, hn, smap)
        } else {
            xae_raise(concat("Type error: cannot infer type argument ", tp, " of constrained generic ", hn))
        }
    }
}

/// Resolves a declared type expression to a concrete impl target type name (expanding aliases and ignoring active
/// type parameters), or "" when the type is generic, container-shaped, unknown, or not well formed. The prescan and
/// the audits read unvalidated annotations, so a malformed one (dotted, bad arity) is left to the def's own check.
pub fn xae_xat_decl_tyname(texpr: Val, tpset: Val, smap: Val) -> String {
    if (texpr.is_none() || (!(al_truthy(&(xae_type_expr_p(texpr, smap, tpset)))))) {
        ""
    } else {
        let typ = xae_expand_type(texpr, smap, tpset, HashMap::new(), HashMap::new());
        if (symbolp(typ) && (!typ.is_none())) {
            let nm = string_downcase(typ.to_string());
            if tpset.contains_key(nm) {
                ""
            } else if (nm == "fixnum") {
                "i64"
            } else if (nm == "number") {
                "num"
            } else if (nm == "float") {
                "f64"
            } else if (nm == "string") {
                "str"
            } else if (nm == "symbol") {
                "sym"
            } else if (nm == "boolean") {
                "bool"
            } else if al_truthy(&(xae_impl_target_ok_p(nm, smap))) {
                nm
            } else if ((xae_lookup_alias(nm, smap)).is_none() &&
                (smap.get(string_to_symbol(concat("__typ_decl:", nm))) == 0)) {
                nm
            } else {
                ""
            }
        } else {
            ""
        }
    }
}

/// Returns the owning ADT type name of a registered variant symbol, or "" when `s` is not an ADT variant.
pub fn xae_xat_dvar_owner(s: Symbol, smap: Val) -> String {
    let hit = xae_dvar_lookup(s, smap);
    if hit.is_none() {
        ""
    } else {
        let tg = head(hit);
        let base = if (numberp(tg) && (!f64p(tg)) && al_truthy(&(xae_fix61p(tg))) && (tg >= 1000)) {
            (tg - al_mod((tg - 1000), 64))
        } else {
            -1
        };
        let nm = if (base >= 0) {
            smap.get(string_to_symbol(concat("__data_base:", base.to_string())))
        } else {
            None
        };
        if stringp(nm) {
            nm
        } else {
            ""
        }
    }
}

/// Concrete type of a quoted literal datum, matching xa-tr-quote-ty in src/xa_comp_traits.aln.
pub fn xae_xat_quote_ty(args: Val) -> String {
    if (!pairp(args)) {
        ""
    } else {
        let q = head(args);
        if q.is_none() {
            ""
        } else if stringp(q) {
            "str"
        } else if f64p(q) {
            "f64"
        } else if numberp(q) {
            if al_truthy(&(xae_fix61p(q))) {
                "i64"
            } else {
                ""
            }
        } else if symbolp(q) {
            "sym"
        } else {
            ""
        }
    }
}

/// Tests whether every inferred type in a non-empty list equals `want`.
pub fn xae_xat_all_ty_p(tys: Val, want: String) -> bool {
    if (!pairp(tys)) {
        true
    } else if (head(tys) == want) {
        xae_xat_all_ty_p(tail(tys), want)
    } else {
        None
    }
}

/// Conservative static return type of an ordinary call: checks user-defined functions first (including
/// untyped/forward definitions that shadow builtins), then constructors, ADT variants, and core builtins.
pub fn xae_xat_call_ret_ty(hn: String, atys: Val, smap: Val) -> String {
    let fk = string_to_symbol(concat("__xat_fn:", hn));
    if smap.contains_key(fk) {
        let ret = smap.get(fk);
        if stringp(ret) {
            ret
        } else {
            ""
        }
    } else if ((hn.len() > 5) &&
        ((&hn[0..5] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "make-") &&
        (!((smap.get(string_to_symbol(concat("__stype:", (&hn[5..hn.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))))).is_none()))) {
        (&hn[5..hn.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    } else {
        let own = xae_xat_dvar_owner(string_to_symbol(hn), smap);
        if (!(own == "")) {
            own
        } else if ((hn == "len") ||
            (hn == "fx+") ||
            (hn == "fx-") ||
            (hn == "fx*") ||
            (hn == "fx/") ||
            (hn == "string-find") ||
            (hn == "int") ||
            (hn == "byte")) {
            "i64"
        } else if ((hn == "cat") ||
            (hn == "str") ||
            (hn == "sub") ||
            (hn == "string-downcase") ||
            (hn == "string-upcase") ||
            (hn == "format-sexp")) {
            "str"
        } else if (hn == "sym") {
            "sym"
        } else if ((hn == "f64+") || (hn == "f64-") || (hn == "f64*") || (hn == "f64/") || (hn == "float")) {
            "f64"
        } else if ((hn == "null") ||
            (hn == "pairp") ||
            (hn == "vecp") ||
            (hn == "mapp") ||
            (hn == "numberp") ||
            (hn == "stringp") ||
            (hn == "symbolp") ||
            (hn == "f64p") ||
            (hn == "not") ||
            (hn == "equal") ||
            (hn == "eq") ||
            (hn == "<") ||
            (hn == ">") ||
            (hn == "<=") ||
            (hn == ">=") ||
            (hn == "=") ||
            (hn == "fx<") ||
            (hn == "fx>") ||
            (hn == "fx<=") ||
            (hn == "fx>=") ||
            (hn == "fx=") ||
            (hn == "f64<") ||
            (hn == "f64>") ||
            (hn == "f64=")) {
            "bool"
        } else if (((hn == "+") || (hn == "-") || (hn == "*")) && pairp(atys)) {
            if al_truthy(&(xae_xat_all_ty_p(atys, "i64"))) {
                "i64"
            } else if al_truthy(&(xae_xat_all_ty_p(atys, "f64"))) {
                "f64"
            } else {
                ""
            }
        } else {
            ""
        }
    }
}

/// Adds the names a def/lambda/bind/mv-let parameter list introduces to the shadow/type map (skipping &rest).
pub fn xae_xat_shadow_params(ps: Val, sh: Val, tpset: Val, smap: Val) -> Val {
    if (!pairp(ps)) {
        sh
    } else {
        let p = head(ps);
        xae_xat_shadow_params(tail(ps), (if al_truthy(&(xae_rest_marker_p(p))) { sh } else { (if (symbolp(p) && (!p.is_none())) { map_put(sh, string_downcase(p.to_string()), "") } else { (if (pairp(p) && symbolp(head(p)) && (!head(p).is_none())) { {
            let ty = (if pairp(tail(p)) { xae_xat_decl_tyname(head(tail(p)), tpset, smap) } else { "" });
            map_put(sh, string_downcase(head(p).to_string()), ty)
        } } else { sh }) }) }), tpset, smap)
    }
}

/// Pushes every element (and dotted tail) of a sub-pattern list onto the pattern-binder extraction stack.
pub fn xae_xat_pat_push(xs: Val, stk: Val) -> Val {
    if xs.is_none() {
        stk
    } else if pairp(xs) {
        xae_xat_pat_push(tail(xs), cons(head(xs), stk))
    } else {
        cons(xs, stk)
    }
}

/// Extracts pattern-bound variable names into `sh` (mapped to unknown type "") so match/recv-match binders
/// shadow generics, trait methods, and outer typed bindings without treating constructors or literals as binders.
pub fn xae_xat_shadow_pat_loop(stk: Val, sh: Val, smap: Val) -> Val {
    if stk.is_none() {
        sh
    } else {
        let p = head(stk);
        let rem = tail(stk);
        if (p.is_none() || al_eq(p, true) || numberp(p) || stringp(p)) {
            xae_xat_shadow_pat_loop(rem, sh, smap)
        } else if symbolp(p) {
            let s = string_downcase(p.to_string());
            if ((s == "_") || (s == "nil") || (s == "t") || (!((xae_dvar_lookup(p, smap)).is_none()))) {
                xae_xat_shadow_pat_loop(rem, sh, smap)
            } else {
                xae_xat_shadow_pat_loop(rem, map_put(sh, s, ""), smap)
            }
        } else if pairp(p) {
            if (symbolp(head(p)) &&
                al_truthy(&({
                    let hn = string_downcase(head(p).to_string());
                    ((hn == "quote") || (hn == "__xa_vec_lit"))
                }))) {
                xae_xat_shadow_pat_loop(rem, sh, smap)
            } else {
                xae_xat_shadow_pat_loop(xae_xat_pat_push(tail(p), rem), sh, smap)
            }
        } else {
            xae_xat_shadow_pat_loop(rem, sh, smap)
        }
    }
}

/// Shadowing scope of one match/recv-match arm pattern: a bare top-level `else` catch-all binds nothing.
pub fn xae_xat_shadow_pat(pat: Val, sh: Val, smap: Val) -> Val {
    if (symbolp(pat) && (!pat.is_none()) && (string_downcase(pat.to_string()) == "else")) {
        sh
    } else {
        xae_xat_shadow_pat_loop(vec![pat], sh, smap)
    }
}

/// Concrete type one trait parameter or return demands at a statically known dispatch type `dty`, or "".
pub fn xae_xat_trait_param_want(pty: Val, tp: String, dty: String, smap: Val) -> String {
    if (symbolp(pty) && (!pty.is_none()) && (string_downcase(pty.to_string()) == tp)) {
        dty
    } else {
        xae_xat_decl_tyname(pty, HashMap::new(), smap)
    }
}

/// Rejects a trait-method call whose statically known arguments disagree with the trait signature at `dty`.
pub fn xae_xat_chk_trait_args(ps: Val, atys: Val, tp: String, dty: String, hn: String, i: i64, smap: Val) -> Val {
    if ((!pairp(ps)) || (!pairp(atys))) {
        true
    } else {
        let p = head(ps);
        let want = if (pairp(p) && pairp(tail(p))) {
            xae_xat_trait_param_want(head(tail(p)), tp, dty, smap)
        } else {
            ""
        };
        let got = head(atys);
        if ((!(want == "")) && (!(got == "")) && (!(al_truthy(&(xae_tyname_sub_p(got, want)))))) {
            xae_raise(concat("Type error: argument ", i.to_string(), " of trait method ", hn, " expects ", want, " but got ", got))
        } else {
            xae_xat_chk_trait_args(tail(ps), tail(atys), tp, dty, hn, al_wrap((i + 1)), smap)
        }
    }
}

/// Resolves the unique type a constrained generic type parameter is bound to by statically typed args, each argument
/// standing for the impl key its type selects under the first constraint trait (as at run time), joined up the
/// i64 <: int <: num order; two keys that do not join (i64 and f64 impls both present) are the conflict error.
pub fn xae_xat_chk_gen_tp_ty(ps: Val, atys: Val, tp: String, traits: Val, smap: Val, found: String) -> String {
    if ((!pairp(ps)) || (!pairp(atys))) {
        found
    } else {
        let p = head(ps);
        let matches = (
            pairp(p) &&
            (
                pairp(tail(p)) &&
                (
                    symbolp(head(tail(p))) &&
                    ((!head(tail(p)).is_none()) && (string_downcase(head(tail(p)).to_string()) == tp))
                )
            )
        );
        let got = (if (al_truthy(&(matches)) && pairp(traits)) { xae_xat_arg_key(head(traits), head(atys), smap) } else { (if al_truthy(&(matches)) { head(atys) } else { "" }) });
        if (got == "") {
            xae_xat_chk_gen_tp_ty(tail(ps), tail(atys), tp, traits, smap, found)
        } else if (found == "") {
            xae_xat_chk_gen_tp_ty(tail(ps), tail(atys), tp, traits, smap, got)
        } else if (!(xae_tyname_join(found, got) == "")) {
            xae_xat_chk_gen_tp_ty(tail(ps), tail(atys), tp, traits, smap, xae_tyname_join(found, got))
        } else {
            xae_raise(concat("Type error: type parameter ", tp, " is bound to both ", found, " and ", got, " in the same call"))
        }
    }
}

/// Checks statically known type-parameter bindings of a constrained generic call for conflicts and missing impls.
pub fn xae_xat_chk_gen_impls(cns: Val, ps: Val, atys: Val, smap: Val, chk_impls: bool) -> Val {
    if (!pairp(cns)) {
        true
    } else {
        let tp = head(head(cns));
        let ty = xae_xat_chk_gen_tp_ty(ps, atys, tp, tail(head(cns)), smap, "");
        if (al_truthy(&(chk_impls)) && (!(ty == ""))) {
            xae_tcon_chk_traits(tail(head(cns)), tp, ty, smap);
        } else {
            true;
        }
        xae_xat_chk_gen_impls(tail(cns), ps, atys, smap, chk_impls)
    }
}

/// Static impl key of one statically typed argument: the impl its type selects, else the type itself ("" unknown).
pub fn xae_xat_arg_key(tr: String, ty: String, smap: Val) -> String {
    if (ty == "") {
        ""
    } else {
        let k = xae_trait_resolve_name(tr, ty, smap);
        if k.is_none() {
            ty
        } else {
            k
        }
    }
}

/// Joins the static impl keys of the arguments declared with the trait's type variable (unknown ones skipped), or ""
/// on conflict; the static mirror of xae-trait-join-keys.
pub fn xae_xat_join_keys(ps: Val, atys: Val, tp: String, tr: String, smap: Val, acc: String) -> String {
    if ((!pairp(ps)) || (!pairp(atys))) {
        acc
    } else {
        let p = head(ps);
        let k = if (pairp(p) &&
                pairp(tail(p)) &&
                symbolp(head(tail(p))) &&
                (!head(tail(p)).is_none()) &&
                (string_downcase(head(tail(p)).to_string()) == tp)) {
            xae_xat_arg_key(tr, head(atys), smap)
        } else {
            ""
        };
        if (k == "") {
            xae_xat_join_keys(tail(ps), tail(atys), tp, tr, smap, acc)
        } else if (acc == "") {
            xae_xat_join_keys(tail(ps), tail(atys), tp, tr, smap, k)
        } else if (xae_tyname_join(acc, k) == "") {
            ""
        } else {
            xae_xat_join_keys(tail(ps), tail(atys), tp, tr, smap, xae_tyname_join(acc, k))
        }
    }
}

/// Static dispatch type of a trait call, mirroring xae-trait-disp-key: the joined key of the type-variable arguments
/// when it joins, else the self argument's static type ("" when unknown).
pub fn xae_xat_disp_ty(ps: Val, atys: Val, tp: String, tr: String, self_: i64, got: i64, smap: Val) -> String {
    let j = xae_xat_join_keys(ps, atys, tp, tr, smap, "");
    if (!(j == "")) {
        j
    } else if ((self_ >= 0) && (self_ < got)) {
        nth(self_, atys)
    } else {
        ""
    }
}

/// Audits one call head: checks unshadowed trait methods (arity, missing impl when `chk-impls`, arg types) and
/// constrained generics (arity, inferability, conflicting/missing impls), returning the inferred concrete type.
pub fn xae_xat_audit_call(hn: String, args: Val, atys: Val, sh: Val, smap: Val, chk_impls: bool) -> String {
    if sh.contains_key(hn) {
        ""
    } else {
        let tr = xae_trait_of_method(hn, smap);
        if (!tr.is_none()) {
            let trec = xae_lookup_trait(tr, smap);
            let mrec = (if trec.is_none() { None } else { xae_trait_method_rec(al_at(trec, 2), hn) });
            if mrec.is_none() {
                ""
            } else {
                let ps = al_at(mrec, 1);
                let ret = al_at(mrec, 2);
                let self_ = al_at(mrec, 4);
                let ar = al_at(mrec, 5);
                let tp = al_at(trec, 1);
                let got = xae_proper_list_len_loop(args, 0);
                if (!(got == ar)) {
                    xae_raise(concat("Type error: trait method ", hn, " expects ", ar.to_string(), " arguments"))
                } else if al_truthy(&(xae_t15_mp_trait_p(trec))) {
                    ""
                } else {
                    let dty = xae_xat_disp_ty(ps, atys, tp, tr, self_, got, smap);
                    if (al_truthy(&(chk_impls)) && (!(dty == "")) && (xae_trait_resolve_name(tr, dty, smap)).is_none()) {
                        xae_raise(concat("Type error: type ", dty, " does not implement trait ", tr, " (calling trait method ", hn, ")"));
                    } else {
                        true;
                    }
                    xae_xat_chk_trait_args(ps, atys, tp, dty, hn, 1, smap);
                    xae_xat_trait_param_want(ret, tp, dty, smap)
                }
            }
        } else {
            let cns = smap.get(string_to_symbol(concat("__xat_gcons:", hn)));
            if cns.is_none() {
                xae_xat_call_ret_ty(hn, atys, smap)
            } else {
                let ps = smap.get(string_to_symbol(concat("__xat_gparams:", hn)));
                let declared = xae_proper_list_len_loop(ps, 0);
                let got = xae_proper_list_len_loop(args, 0);
                if (!(declared == got)) {
                    xae_raise(concat("Type error: constrained generic ", hn, " expects ", declared.to_string(), " arguments"))
                } else {
                    xae_xat_chk_cons(cns, ps, args, hn, smap);
                    xae_xat_chk_gen_impls(cns, ps, atys, smap, chk_impls);
                    let ret = smap.get(string_to_symbol(concat("__xat_fn:", hn)));
                    if stringp(ret) {
                        ret
                    } else {
                        ""
                    }
                }
            }
        }
    }
}

/// Audits a list of call arguments in order, returning their inferred static type names.
pub fn xae_xat_audit_args(fs: Val, sh: Val, smap: Val, chk_impls: bool, acc: Val) -> Val {
    if (!pairp(fs)) {
        reverse(acc)
    } else {
        let ty = xae_xat_audit_form(head(fs), sh, smap, chk_impls);
        xae_xat_audit_args(tail(fs), sh, smap, chk_impls, cons(ty, acc))
    }
}

/// Audits the steps of a `->>` pipeline, including bare-symbol steps, threading the prior expression and type as
/// each step's trailing argument.
pub fn xae_xat_audit_thread(steps: Val, cur_expr: Val, cur_ty: String, sh: Val, smap: Val, chk_impls: bool) -> String {
    if (!pairp(steps)) {
        cur_ty
    } else {
        let s = head(steps);
        if (symbolp(s) && (!s.is_none())) {
            let hn = string_downcase(s.to_string());
            let nt = xae_xat_audit_call(hn, vec![cur_expr], vec![cur_ty], sh, smap, chk_impls);
            xae_xat_audit_thread(tail(steps), vec![s, cur_expr], nt, sh, smap, chk_impls)
        } else if (pairp(s) && al_truthy(&(xae_proper_list_p(s))) && symbolp(head(s)) && (!head(s).is_none())) {
            let hn = string_downcase(head(s).to_string());
            if ((hn == "quote") || (hn == "quasiquote")) {
                xae_xat_audit_thread(tail(steps), s, "", sh, smap, chk_impls)
            } else {
                let atys0 = xae_xat_audit_args(tail(s), sh, smap, chk_impls, None);
                let args = append(tail(s), vec![cur_expr]);
                let atys = append(atys0, vec![cur_ty]);
                let nt = xae_xat_audit_call(hn, args, atys, sh, smap, chk_impls);
                xae_xat_audit_thread(tail(steps), cons(head(s), args), nt, sh, smap, chk_impls)
            }
        } else {
            xae_xat_audit_form(s, sh, smap, chk_impls);
            xae_xat_audit_thread(tail(steps), s, "", sh, smap, chk_impls)
        }
    }
}

/// Audits `case` clause bodies while leaving each clause's literal datum key list alone.
pub fn xae_xat_audit_case_cls(cls: Val, sh: Val, smap: Val, chk_impls: bool) -> Val {
    if (!pairp(cls)) {
        true
    } else {
        if pairp(head(cls)) {
            xae_xat_audit_seq(tail(head(cls)), sh, smap, chk_impls);
        } else {
            "";
        }
        xae_xat_audit_case_cls(tail(cls), sh, smap, chk_impls)
    }
}

/// Audits `cond` clauses as expression lists rather than calls, returning the common type if all arms agree.
pub fn xae_xat_audit_cond_cls(cls: Val, sh: Val, smap: Val, chk_impls: bool, cur: String, first: bool) -> String {
    if (!pairp(cls)) {
        if al_truthy(&(first)) {
            ""
        } else {
            cur
        }
    } else {
        let cl = head(cls);
        let ty = (if pairp(cl) { xae_xat_audit_seq(cl, sh, smap, chk_impls) } else { "" });
        let next = (if al_truthy(&(first)) { ty } else { (if ((!(cur == "")) && (cur == ty)) { cur } else { "" }) });
        xae_xat_audit_cond_cls(tail(cls), sh, smap, chk_impls, next, None)
    }
}

/// Audits `match` / `recv-match` arms (including `:when` guards and `recv-match` `(:after ms)` timeouts) with
/// per-arm pattern-bound variables shadowing outer generics, trait methods, and typed locals.
pub fn xae_xat_audit_match_cls(cls: Val, is_recv: bool, sh: Val, smap: Val, chk_impls: bool) -> Val {
    if (!pairp(cls)) {
        true
    } else {
        let cl = head(cls);
        if pairp(cl) {
            let pat = head(cl);
            let crem = tail(cl);
            if (al_truthy(&(is_recv)) &&
                pairp(pat) &&
                symbolp(head(pat)) &&
                (string_downcase(head(pat).to_string()) == ":after") &&
                pairp(tail(pat))) {
                xae_xat_audit_form(head(tail(pat)), sh, smap, chk_impls);
                xae_xat_audit_seq(crem, sh, smap, chk_impls);
            } else {
                let sh2 = xae_xat_shadow_pat(pat, sh, smap);
                if (pairp(crem) &&
                    symbolp(head(crem)) &&
                    (string_downcase(head(crem).to_string()) == ":when") &&
                    pairp(tail(crem))) {
                    xae_xat_audit_form(head(tail(crem)), sh2, smap, chk_impls);
                    xae_xat_audit_seq(tail(tail(crem)), sh2, smap, chk_impls);
                } else {
                    xae_xat_audit_seq(crem, sh2, smap, chk_impls);
                }
            }
        } else {
            "";
        }
        xae_xat_audit_match_cls(tail(cls), is_recv, sh, smap, chk_impls)
    }
}

/// Audits `let` / `par-let` / `let*` bindings: `let` and `par-let` audit every RHS under `outer-sh` before adding
/// any new name, while `let*` adds each name sequentially after auditing its own RHS.
pub fn xae_xat_audit_let_bnds(bnds: Val, outer_sh: Val, cur_sh: Val, is_star: bool, smap: Val, chk_impls: bool) -> Val {
    if (!pairp(bnds)) {
        cur_sh
    } else {
        let b = head(bnds);
        if (!pairp(b)) {
            xae_xat_audit_let_bnds(tail(bnds), outer_sh, cur_sh, is_star, smap, chk_impls)
        } else {
            let lhs = head(b);
            let nm = (if (symbolp(lhs) && (!lhs.is_none())) { string_downcase(lhs.to_string()) } else { (if (pairp(lhs) && symbolp(head(lhs)) && (!head(lhs).is_none())) { string_downcase(head(lhs).to_string()) } else { "" }) });
            let dty = if (pairp(lhs) && pairp(tail(lhs))) {
                xae_xat_decl_tyname(head(tail(lhs)), HashMap::new(), smap)
            } else {
                ""
            };
            let rhs_sh = (if al_truthy(&(is_star)) { cur_sh } else { outer_sh });
            let rhs_ty = (if pairp(tail(b)) { xae_xat_audit_seq(tail(b), rhs_sh, smap, chk_impls) } else { "" });
            let vty = (if (!(dty == "")) { dty } else { rhs_ty });
            let next_sh = (if (nm == "") { cur_sh } else { map_put(cur_sh, nm, vty) });
            xae_xat_audit_let_bnds(tail(bnds), outer_sh, next_sh, is_star, smap, chk_impls)
        }
    }
}

/// Walks depth-0 unquote holes inside a quasiquote template for static trait/generic checks.
pub fn xae_xat_audit_qq(q: Val, depth: i64, sh: Val, smap: Val, chk_impls: bool) -> Val {
    if (!pairp(q)) {
        true
    } else if (symbolp(head(q)) && pairp(tail(q)) && tail(tail(q)).is_none()) {
        let hn = string_downcase(head(q).to_string());
        if ((hn == "unquote") || (hn == "unquote-splicing")) {
            if (depth == 0) {
                xae_xat_audit_form(head(tail(q)), sh, smap, chk_impls);
                true
            } else {
                xae_xat_audit_qq(head(tail(q)), al_wrap((depth - 1)), sh, smap, chk_impls)
            }
        } else if (hn == "quasiquote") {
            xae_xat_audit_qq(head(tail(q)), al_wrap((depth + 1)), sh, smap, chk_impls)
        } else {
            xae_xat_audit_qq(head(q), depth, sh, smap, chk_impls);
            xae_xat_audit_qq(tail(q), depth, sh, smap, chk_impls)
        }
    } else {
        xae_xat_audit_qq(head(q), depth, sh, smap, chk_impls);
        xae_xat_audit_qq(tail(q), depth, sh, smap, chk_impls)
    }
}

/// Walks one body form for static trait/generic checks (bare trait/generic values, wrong arity, arg-type
/// mismatches, uninferable generics, and missing impls) while respecting every lexical binding scope.
pub fn xae_xat_audit_form(f: Val, sh: Val, smap: Val, chk_impls: bool) -> String {
    if f.is_none() {
        ""
    } else if al_eq(f, true) {
        "bool"
    } else if stringp(f) {
        "str"
    } else if f64p(f) {
        "f64"
    } else if numberp(f) {
        if al_truthy(&(xae_fix61p(f))) {
            "i64"
        } else {
            ""
        }
    } else if symbolp(f) {
        let s = string_downcase(f.to_string());
        if sh.contains_key(s) {
            al_map_get_or(sh, s, "")
        } else if (!((xae_trait_of_method(s, smap)).is_none())) {
            xae_raise(concat("Unbound variable: ", f.to_string()))
        } else if (!((smap.get(string_to_symbol(concat("__xat_gcons:", s)))).is_none())) {
            xae_raise(concat("Unbound variable: ", f.to_string()))
        } else {
            ""
        }
    } else if (!pairp(f)) {
        ""
    } else if (!al_truthy(&(xae_proper_list_p(f)))) {
        ""
    } else if (!(symbolp(head(f)) && (!head(f).is_none()))) {
        xae_xat_audit_seq(f, sh, smap, chk_impls);
        ""
    } else {
        let hn = string_downcase(head(f).to_string());
        let rest = tail(f);
        if (hn == "quote") {
            xae_xat_quote_ty(rest)
        } else if (hn == "pack-dyn") {
            if (pairp(rest) && pairp(tail(rest))) {
                xae_xat_audit_form(head(tail(rest)), sh, smap, chk_impls);
            } else {
                "";
            }
            ""
        } else if ((hn == "__xa_vec_lit") || (hn == "ffi-callback")) {
            ""
        } else if (hn == "quasiquote") {
            if pairp(rest) {
                xae_xat_audit_qq(head(rest), 0, sh, smap, chk_impls);
            } else {
                true;
            }
            ""
        } else if (hn == "match") {
            if pairp(rest) {
                xae_xat_audit_form(head(rest), sh, smap, chk_impls);
                xae_xat_audit_match_cls(tail(rest), None, sh, smap, chk_impls);
            } else {
                true;
            }
            ""
        } else if (hn == "recv-match") {
            xae_xat_audit_match_cls(rest, true, sh, smap, chk_impls);
            ""
        } else if (hn == "case") {
            if pairp(rest) {
                xae_xat_audit_form(head(rest), sh, smap, chk_impls);
                xae_xat_audit_case_cls(tail(rest), sh, smap, chk_impls);
            } else {
                true;
            }
            ""
        } else if (hn == "cond") {
            xae_xat_audit_cond_cls(rest, sh, smap, chk_impls, "", true)
        } else if ((hn == "let") || (hn == "let*") || (hn == "par-let")) {
            if pairp(rest) {
                let sh2 = xae_xat_audit_let_bnds(head(rest), sh, sh, (hn == "let*"), smap, chk_impls);
                xae_xat_audit_seq(tail(rest), sh2, smap, chk_impls)
            } else {
                ""
            }
        } else if ((hn == "bind") || (hn == "mv-let")) {
            if (pairp(rest) && pairp(tail(rest))) {
                xae_xat_audit_form(head(tail(rest)), sh, smap, chk_impls);
                xae_xat_audit_seq(tail(tail(rest)), xae_xat_shadow_params(head(rest), sh, HashMap::new(), smap), smap, chk_impls)
            } else {
                ""
            }
        } else if (hn == "lambda") {
            if pairp(rest) {
                let after = tail(rest);
                let body = if (pairp(after) &&
                        symbolp(head(after)) &&
                        (string_downcase(head(after).to_string()) == "->") &&
                        pairp(tail(after))) {
                    tail(tail(after))
                } else {
                    after
                };
                xae_xat_audit_seq(body, xae_xat_shadow_params(head(rest), sh, HashMap::new(), smap), smap, chk_impls);
            } else {
                "";
            }
            ""
        } else if (hn == "->>") {
            if pairp(rest) {
                let t0 = xae_xat_audit_form(head(rest), sh, smap, chk_impls);
                xae_xat_audit_thread(tail(rest), head(rest), t0, sh, smap, chk_impls)
            } else {
                ""
            }
        } else if (hn == "if") {
            let atys = xae_xat_audit_args(rest, sh, smap, chk_impls, None);
            if ((xae_proper_list_len_loop(atys, 0) == 3) &&
                (!(head(tail(atys)) == "")) &&
                (head(tail(atys)) == nth(2, atys))) {
                head(tail(atys))
            } else {
                ""
            }
        } else if ((hn == "progn") || (hn == "with-arena") || (hn == "catch-return")) {
            xae_xat_audit_seq(rest, sh, smap, chk_impls)
        } else if ((hn == "and") || (hn == "or")) {
            xae_xat_audit_seq(rest, sh, smap, chk_impls);
            ""
        } else {
            let atys = xae_xat_audit_args(rest, sh, smap, chk_impls, None);
            xae_xat_audit_call(hn, rest, atys, sh, smap, chk_impls)
        }
    }
}

/// Walks a sequence of expression forms, returning the inferred static type of the last expression (or "").
pub fn xae_xat_audit_seq(fs: Val, sh: Val, smap: Val, chk_impls: bool) -> String {
    if (!pairp(fs)) {
        ""
    } else {
        let ty = xae_xat_audit_form(head(fs), sh, smap, chk_impls);
        if pairp(tail(fs)) {
            xae_xat_audit_seq(tail(fs), sh, smap, chk_impls)
        } else {
            ty
        }
    }
}

/// Audits the body and contract clauses of one def or impl method under its parameter shadow/type map.
pub fn xae_xat_audit_def_parts(body: Val, reqs: Val, ens: Val, decs: Val, sh: Val, rty: String, smap: Val, chk_impls: bool) -> Val {
    xae_xat_audit_seq(reqs, sh, smap, chk_impls);
    xae_xat_audit_seq(decs, sh, smap, chk_impls);
    xae_xat_audit_seq(body, sh, smap, chk_impls);
    if pairp(ens) {
        xae_xat_audit_seq(ens, map_put(sh, "result", rty), smap, chk_impls);
    } else {
        "";
    }
    true
}

