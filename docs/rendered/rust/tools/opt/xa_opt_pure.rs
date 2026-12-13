// [Alien pure view (rust) | 232 fns, 0 structs | 0 effectful]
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
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Conservative pure (non-effectful) allowlist: ops with no side effects,
/// I/O, actor, JIT, or mutation. Totality / trap-freedom is tracked separately
/// by xao-total-expr-p so partial pure ops (car, f32-vec-ref, *-get-or,
/// list-head-or, try-parse-lisp, etc.) are never dropped or reordered across traps.
pub fn xao_pure_op_p(sym_2: Val) -> Val {
    let __xar_case_k = sym_2;
    if __xar_case_k == sym("+") {
        true
    } else if __xar_case_k == sym("-") {
        true
    } else if __xar_case_k == sym("*") {
        true
    } else if __xar_case_k == sym("fx+") {
        true
    } else if __xar_case_k == sym("fx-") {
        true
    } else if __xar_case_k == sym("fx*") {
        true
    } else if __xar_case_k == sym("fxand") {
        true
    } else if __xar_case_k == sym("fxor") {
        true
    } else if __xar_case_k == sym("fxxor") {
        true
    } else if __xar_case_k == sym("fxshl") {
        true
    } else if __xar_case_k == sym("fxshr") {
        true
    } else if __xar_case_k == sym("fx<") {
        true
    } else if __xar_case_k == sym("fx>") {
        true
    } else if __xar_case_k == sym("fx<=") {
        true
    } else if __xar_case_k == sym("fx>=") {
        true
    } else if __xar_case_k == sym("fx=") {
        true
    } else if __xar_case_k == sym("<") {
        true
    } else if __xar_case_k == sym(">") {
        true
    } else if __xar_case_k == sym("<=") {
        true
    } else if __xar_case_k == sym(">=") {
        true
    } else if __xar_case_k == sym("=") {
        true
    } else if __xar_case_k == sym("eq") {
        true
    } else if __xar_case_k == sym("equal") {
        true
    } else if __xar_case_k == sym("not") {
        true
    } else if __xar_case_k == sym("null") {
        true
    } else if __xar_case_k == sym("pairp") {
        true
    } else if __xar_case_k == sym("numberp") {
        true
    } else if __xar_case_k == sym("stringp") {
        true
    } else if __xar_case_k == sym("symbolp") {
        true
    } else if __xar_case_k == sym("vecp") {
        true
    } else if __xar_case_k == sym("mapp") {
        true
    } else if __xar_case_k == sym("pidp") {
        true
    } else if __xar_case_k == sym("cons") {
        true
    } else if __xar_case_k == sym("list") {
        true
    } else if __xar_case_k == sym("vec") {
        true
    } else if __xar_case_k == sym("vec-make") {
        true
    } else if __xar_case_k == sym("car") {
        true
    } else if __xar_case_k == sym("cdr") {
        true
    } else if __xar_case_k == sym("len") {
        true
    } else if __xar_case_k == sym("length") {
        true
    } else if __xar_case_k == sym("string-length") {
        true
    } else if __xar_case_k == sym("vec-len") {
        true
    } else if __xar_case_k == sym("vec-append") {
        true
    } else if __xar_case_k == sym("vec-push") {
        true
    } else if __xar_case_k == sym("vec-sub") {
        true
    } else if __xar_case_k == sym("vec-take") {
        true
    } else if __xar_case_k == sym("vec-drop") {
        true
    } else if __xar_case_k == sym("vec-tail") {
        true
    } else if __xar_case_k == sym("map-len") {
        true
    } else if __xar_case_k == sym("map-get-or") {
        true
    } else if __xar_case_k == sym("get-or") {
        true
    } else if __xar_case_k == sym("vec-get-or") {
        true
    } else if __xar_case_k == sym("pvec-get-or") {
        true
    } else if __xar_case_k == sym("list-head-or") {
        true
    } else if __xar_case_k == sym("try-parse-lisp") {
        true
    } else if __xar_case_k == sym("f64") {
        true
    } else if __xar_case_k == sym("%f64") {
        true
    } else if __xar_case_k == sym("f64+") {
        true
    } else if __xar_case_k == sym("f64-") {
        true
    } else if __xar_case_k == sym("f64*") {
        true
    } else if __xar_case_k == sym("f64<") {
        true
    } else if __xar_case_k == sym("f64>") {
        true
    } else if __xar_case_k == sym("f64=") {
        true
    } else if __xar_case_k == sym("f64-floor") {
        true
    } else if __xar_case_k == sym("f64-ceil") {
        true
    } else if __xar_case_k == sym("f64-trunc") {
        true
    } else if __xar_case_k == sym("f64-vec-make") {
        true
    } else if __xar_case_k == sym("f32-vec-make") {
        true
    } else if __xar_case_k == sym("f32-vec-from-list") {
        true
    } else if __xar_case_k == sym("f32-vecp") {
        true
    } else if __xar_case_k == sym("f64-vecp") {
        true
    } else if __xar_case_k == sym("f32-vec-len") {
        true
    } else if __xar_case_k == sym("f32-vec-ref") {
        true
    } else if __xar_case_k == sym("f32-vec-set") {
        true
    } else if __xar_case_k == sym("f32-vec-dot") {
        true
    } else if __xar_case_k == sym("f32-vec-add") {
        true
    } else if __xar_case_k == sym("f32-vec-scale") {
        true
    } else if __xar_case_k == sym("f32-vec-sum") {
        true
    } else if __xar_case_k == sym("i32-vec-make") {
        true
    } else if __xar_case_k == sym("i32-vec-from-list") {
        true
    } else if __xar_case_k == sym("i32-vecp") {
        true
    } else if __xar_case_k == sym("i32-vec-len") {
        true
    } else if __xar_case_k == sym("i32-vec-ref") {
        true
    } else if __xar_case_k == sym("i32-vec-set") {
        true
    } else if __xar_case_k == sym("i32-vec-add") {
        true
    } else if __xar_case_k == sym("i32-vec-dot") {
        true
    } else if __xar_case_k == sym("i32-vec-sum") {
        true
    } else if __xar_case_k == sym("u8-vec-make") {
        true
    } else if __xar_case_k == sym("u8-vec-from-list") {
        true
    } else if __xar_case_k == sym("u8-vecp") {
        true
    } else if __xar_case_k == sym("u8-vec-len") {
        true
    } else if __xar_case_k == sym("u8-vec-ref") {
        true
    } else if __xar_case_k == sym("u8-vec-set") {
        true
    } else if __xar_case_k == sym("u8-vec-u16-at") {
        true
    } else if __xar_case_k == sym("u8-vec-u32-at") {
        true
    } else if __xar_case_k == sym("u8-vec-u56-at") {
        true
    } else if __xar_case_k == sym("u8-vec-set-u16") {
        true
    } else if __xar_case_k == sym("u8-vec-set-u32") {
        true
    } else if __xar_case_k == sym("u8-vec-set-u56") {
        true
    } else if __xar_case_k == sym("u8-vec-copy") {
        true
    } else if __xar_case_k == sym("u8-vec-fill") {
        true
    } else if __xar_case_k == sym("u8-vec-eq-range") {
        true
    } else if __xar_case_k == sym("u8-vec-find") {
        true
    } else if __xar_case_k == sym("u8-vec-sum") {
        true
    } else if __xar_case_k == sym("crc32-ieee-str") {
        true
    } else if __xar_case_k == sym("crc32-ieee-u8-vec") {
        true
    } else if __xar_case_k == sym("adler32-update") {
        true
    } else if __xar_case_k == sym("adler32-combine") {
        true
    } else {
        None
    }
}

/// Return true if a symbol starts with '!' (capability tag or linear type sigil).
pub fn xao_sym_bang_p(x: Val) -> Val {
    if symbolp(x) {
        {
            let s = x.to_string();
            ((s.len() > 0) && (al_at(s, 0) == 33))
        }
    } else {
        None
    }
}

/// Check whether a type annotation names the fixnum-backed machine integer (i64 or fixnum): the only integer type
/// whose values are known to carry the 61-bit fix61 range the fixnum-only rewrite families assume.
pub fn xao_i64_type_p(ty: Val) -> Val {
    if symbolp(ty) {
        {
            let s = string_downcase(ty.to_string());
            ((s == "i64") || (s == "fixnum"))
        }
    } else {
        None
    }
}

/// Check whether a type annotation names the exact arbitrary-precision integer `int` (alias `integer`). It carries no
/// fix61 range, so wrap-or-trap fixnum reasoning is unavailable on it even though its values are exact integers.
pub fn xao_exact_int_type_p(ty: Val) -> Val {
    if symbolp(ty) {
        {
            let s = string_downcase(ty.to_string());
            ((s == "int") || (s == "integer"))
        }
    } else {
        None
    }
}

/// Check whether a type annotation names the numeric union `num` (alias `number`), which widens from i64, int and
/// f64; a `num` value may be a float, so arithmetic over it is unmodelled here and every such rewrite fails closed.
pub fn xao_num_type_p(ty: Val) -> Val {
    if symbolp(ty) {
        {
            let s = string_downcase(ty.to_string());
            ((s == "num") || (s == "number"))
        }
    } else {
        None
    }
}

/// Check whether a type annotation names an exact integer type: the fixnum-backed i64/fixnum or the
/// arbitrary-precision int/integer. Exactness alone never licenses a fixnum-only rewrite (see xao-i64-type-p).
pub fn xao_int_type_p(ty: Val) -> Val {
    al_or(xao_i64_type_p(ty), || xao_exact_int_type_p(ty))
}

/// Unwrap a Wave-T12 refinement type `(Base binder pred ...)` to its base, bounded so a malformed or cyclic
/// annotation cannot loop; any other annotation is returned unchanged.
// local
fn xao_decl_type_base(ty: Val, depth: i64) -> Val {
    if ((depth < 32) && al_truthy(&(xao_refine_type_form_p(ty, None, None)))) {
        xao_decl_type_base(head(ty), al_wrap((depth + 1)))
    } else {
        ty
    }
}

/// Map a declared binder or parameter annotation to the type-environment kind it forces, or nil when the annotation
/// decides nothing: `int` binds the exact-integer kind (no fix61 facts) and `num` the fail-closed numeric kind, so
/// neither can ever be refined into a fixnum fact by the surrounding RHS or call-site inference. A Wave-T12
/// refinement is classified by its base, so `(int p (>= p 0))` keeps the exact-integer kind of `int`.
pub fn xao_declared_type_kind(ty: Val) -> Val {
    let base = xao_decl_type_base(ty, 0);
    if al_truthy(&(xao_exact_int_type_p(base))) {
        sym("exact-int")
    } else if al_truthy(&(xao_num_type_p(base))) {
        sym("num")
    } else {
        xao_t15_decl_kind(base, None, None)
    }
}

/// Resolve a declared annotation to the fail-closed kind it forces, following `(type ...)` aliases (0-parameter and
/// generic, substituting the arguments at the use site) and unwrapping Wave-T12 refinements, with the usual cycle
/// and depth guards, so `(type PosInt (int p (>= p 0)))`, a plain `(type MyInt int)` and `(type (Id a) a)` applied
/// as `(Id num)` all keep the fail-closed kind of their base instead of looking like an unknown type.
// local
fn xao_decl_kind_resolve(ty: Val, subst: Val, aliases: Val, visiting: Val, depth: i64) -> Val {
    let base = xao_decl_type_base(ty, 0);
    if al_truthy(&(xao_exact_int_type_p(base))) {
        sym("exact-int")
    } else if al_truthy(&(xao_num_type_p(base))) {
        sym("num")
    } else if (!((xao_t15_decl_kind(base, subst, aliases)).is_none())) {
        sym("num")
    } else if (depth >= 24) {
        None
    } else if al_truthy(&(xao_non_nil_sym_p(base))) {
        let s = string_downcase(base.to_string());
        if ((!subst.is_none()) && subst.contains_key(s)) {
            xao_decl_kind_resolve(subst.get(s), None, aliases, visiting, al_wrap((depth + 1)))
        } else if (aliases.is_none() || visiting.contains_key(s) || (!aliases.contains_key(s))) {
            None
        } else {
            let entry = aliases.get(s);
            if (al_eq(al_at(entry, 0), sym("alias")) && (al_at(entry, 1)).is_none()) {
                let eal = if ((entry.len() > 3) && (!((al_at(entry, 3)).is_none()))) {
                    al_at(entry, 3)
                } else {
                    aliases
                };
                xao_decl_kind_resolve(al_at(entry, 2), None, eal, map_put(visiting, s, true), al_wrap((depth + 1)))
            } else {
                None
            }
        }
    } else if (pairp(base) &&
        al_truthy(&(xao_proper_list_p(base))) &&
        al_truthy(&(xao_non_nil_sym_p(head(base)))) &&
        (!aliases.is_none())) {
        let s = string_downcase(head(base).to_string());
        let args = tail(base);
        if (visiting.contains_key(s) || (!aliases.contains_key(s))) {
            None
        } else {
            let entry = aliases.get(s);
            if (al_eq(al_at(entry, 0), sym("alias")) &&
                (!((al_at(entry, 1)).is_none())) &&
                (xao_proper_list_len(args) == xao_proper_list_len(al_at(entry, 1)))) {
                let eal = if ((entry.len() > 3) && (!((al_at(entry, 3)).is_none()))) {
                    al_at(entry, 3)
                } else {
                    aliases
                };
                xao_decl_kind_resolve(al_at(entry, 2), xao_tyuse_bind(al_at(entry, 1), args, subst, HashMap::new()), eal, map_put(visiting, s, true), al_wrap((depth + 1)))
            } else {
                None
            }
        }
    } else {
        None
    }
}

/// Alias-aware declared kind: same contract as xao-declared-type-kind, but an annotation naming a declared alias is
/// followed to its target first, so an `int` or `num` reached through an alias still fails closed.
pub fn xao_declared_type_kind_al(ty: Val, aliases: Val) -> Val {
    if aliases.is_none() {
        xao_declared_type_kind(ty)
    } else {
        xao_decl_kind_resolve(ty, None, aliases, HashMap::new(), 0)
    }
}

/// Check whether a type annotation names a list type (bare list or parameterized (list T)).
pub fn xao_list_type_p(ty: Val) -> Val {
    (
        (symbolp(ty) && (string_downcase(ty.to_string()) == "list")) ||
        (pairp(ty) && (symbolp(head(ty)) && (string_downcase(head(ty).to_string()) == "list")))
    )
}

/// Extract the bound variable symbol from an untyped or typed let/let* binding pair (rejecting `&rest` and malformed shapes).
pub fn xao_bind_var_sym(b: Val) -> Val {
    if (!pairp(b)) {
        None
    } else if head(b).is_none() {
        sym("__xa_nil_sym")
    } else if (symbolp(head(b)) && (!al_truthy(&(xao_rest_kw_p(head(b)))))) {
        head(b)
    } else if (pairp(head(b)) && al_truthy(&(xao_list_len_eq(head(b), 2))) && head(head(b)).is_none()) {
        sym("__xa_nil_sym")
    } else if (pairp(head(b)) &&
        al_truthy(&(xao_list_len_eq(head(b), 2))) &&
        symbolp(head(head(b))) &&
        (!al_truthy(&(xao_rest_kw_p(head(head(b))))))) {
        head(head(b))
    } else {
        None
    }
}

/// Extract the optional type annotation from a typed let/let* binding pair.
pub fn xao_bind_var_type(b: Val) -> Val {
    if (pairp(b) && pairp(head(b)) && pairp(tail(head(b))) && tail(tail(head(b))).is_none()) {
        head(tail(head(b)))
    } else {
        None
    }
}

/// Return true if a form is the `&rest` variadic parameter keyword symbol.
pub fn xao_rest_kw_p(x: Val) -> bool {
    if al_truthy(&(xao_non_nil_sym_p(x))) {
        (string_downcase(x.to_string()) == "&rest")
    } else {
        None
    }
}

/// Return true if a declared type annotation is non-empty and names no exact integer type (so neither i64/fixnum nor
/// int/integer); such a binder gets no integer facts at all.
pub fn xao_non_int_type_p(ty: Val) -> bool {
    ((!ty.is_none()) && (!al_truthy(&(xao_int_type_p(ty)))))
}

/// Extract the parameter symbol from a bare, typed, or refined function parameter spec, skipping `&rest`.
pub fn xao_param_sym(p: Val) -> Val {
    if p.is_none() {
        sym("__xa_nil_sym")
    } else if al_truthy(&(xao_rest_kw_p(p))) {
        None
    } else if symbolp(p) {
        p
    } else if (pairp(p) &&
        (head(p).is_none() || symbolp(head(p))) &&
        (!al_truthy(&(xao_rest_kw_p(head(p))))) &&
        pairp(tail(p)) &&
        (tail(tail(p)).is_none() || (pairp(tail(tail(p))) && tail(tail(tail(p))).is_none()))) {
        if head(p).is_none() {
            sym("__xa_nil_sym")
        } else {
            head(p)
        }
    } else {
        None
    }
}

/// Extract the optional type annotation from a typed or refined function parameter spec.
pub fn xao_param_type(p: Val) -> Val {
    if (pairp(p) &&
        (head(p).is_none() || symbolp(head(p))) &&
        (!al_truthy(&(xao_rest_kw_p(head(p))))) &&
        pairp(tail(p)) &&
        (tail(tail(p)).is_none() || (pairp(tail(tail(p))) && tail(tail(tail(p))).is_none()))) {
        head(tail(p))
    } else {
        None
    }
}

/// Record all parameter names from a parameter list into the lexical shadow map.
pub fn xao_shadow_add_params(params: Vec<Val>, shadow: XaoShadowSet) -> XaoShadowSet {
    if params.is_none() {
        shadow
    } else {
        let ps = xao_param_sym(head(params));
        if ps.is_none() {
            xao_shadow_add_params(tail(params), shadow)
        } else {
            xao_shadow_add_params(tail(params), map_put(shadow, ps, true))
        }
    }
}

/// Record a list of bound variable symbols (including nil sentinel) into the lexical shadow map.
pub fn xao_shadow_add_syms(syms: Vec<Val>, shadow: XaoShadowSet) -> XaoShadowSet {
    if syms.is_none() {
        shadow
    } else {
        let s = head(syms);
        if s.is_none() {
            xao_shadow_add_syms(tail(syms), map_put(shadow, sym("__xa_nil_sym"), true))
        } else if symbolp(s) {
            xao_shadow_add_syms(tail(syms), map_put(shadow, s, true))
        } else {
            xao_shadow_add_syms(tail(syms), shadow)
        }
    }
}

/// Remove shadowed symbols from the known integer/list/non-int type environment.
pub fn xao_intvars_del_syms(syms: Vec<Val>, iv: XaoSymAnyMap) -> XaoSymAnyMap {
    if syms.is_none() {
        iv
    } else {
        let s = head(syms);
        if symbolp(s) {
            xao_intvars_del_syms(tail(syms), map_del(iv, s))
        } else {
            xao_intvars_del_syms(tail(syms), iv)
        }
    }
}

/// Mark setq-mutated symbols as `'non-int` so mutation invalidates integer/list facts and blocks i64 laws on reassigned variables.
/// A variable whose kind came from an `int` or `num` type keeps a fail-closed numeric kind instead: its value is no
/// longer a known exact integer, but it may still be one, so no fixnum-only or custom rewrite may observe it.
pub fn xao_intvars_del_mut_syms(syms: Vec<Val>, iv: XaoSymAnyMap) -> XaoSymAnyMap {
    if syms.is_none() {
        iv
    } else {
        let s = head(syms);
        if symbolp(s) {
            xao_intvars_del_mut_syms(tail(syms), map_put(iv, s, (if al_truthy(&(xao_var_is_nonfix_typed_p(s, iv))) { sym("num") } else { sym("non-int") })))
        } else {
            xao_intvars_del_mut_syms(tail(syms), iv)
        }
    }
}

/// Mark a list of newly bound pattern or binder symbols as `'non-int` in the type environment.
pub fn xao_intvars_mark_non_int_syms(syms: Vec<Val>, iv: XaoSymAnyMap) -> XaoSymAnyMap {
    if syms.is_none() {
        iv
    } else {
        let s = head(syms);
        if symbolp(s) {
            xao_intvars_mark_non_int_syms(tail(syms), map_put(iv, s, sym("non-int")))
        } else {
            xao_intvars_mark_non_int_syms(tail(syms), iv)
        }
    }
}

/// Remove parameter names from the known integer/list type environment on inner binder entry.
pub fn xao_intvars_del_params(params: Vec<Val>, iv: XaoSymAnyMap) -> XaoSymAnyMap {
    if params.is_none() {
        iv
    } else {
        let ps = xao_param_sym(head(params));
        if ps.is_none() {
            xao_intvars_del_params(tail(params), iv)
        } else {
            xao_intvars_del_params(tail(params), map_del(iv, ps))
        }
    }
}

/// Build a typed `'non-int` type-env entry carrying the declared type and its defining alias map for match-binder resolution.
pub fn xao_mk_non_int_iv(ty: Val, aliases: Val) -> Val {
    if ty.is_none() {
        sym("non-int")
    } else {
        cons(sym("non-int"), cons(ty, aliases))
    }
}

/// Build a typed `'list` type-env entry carrying the declared list type and its defining alias map.
pub fn xao_mk_list_iv(ty: Val, aliases: Val) -> Val {
    if ty.is_none() {
        sym("list")
    } else {
        cons(sym("list"), cons(ty, aliases))
    }
}

/// Return true if a type-environment entry represents a non-integer value (bare `'non-int` or typed `('non-int . (ty . al))`).
pub fn xao_ivk_non_int_p(k: Val) -> bool {
    (al_eq(k, sym("non-int")) || (pairp(k) && al_eq(head(k), sym("non-int"))))
}

/// Return true if a type-environment entry represents a list value (bare `'list` or typed `('list . (ty . al))`).
pub fn xao_ivk_list_p(k: Val) -> bool {
    (al_eq(k, sym("list")) || (pairp(k) && al_eq(head(k), sym("list"))))
}

/// Extract the `(ty . aliases)` pair from a typed `'non-int` or `'list` type-environment entry, or nil if untyped.
pub fn xao_ivk_type_env(k: Val) -> Val {
    if (pairp(k) && (al_eq(head(k), sym("non-int")) || al_eq(head(k), sym("list"))) && pairp(tail(k))) {
        tail(k)
    } else {
        None
    }
}

/// Tail-recursive binder parameter environment updater tracking `&rest` so both typed and bare rest params are marked `'non-int`;
/// a declared `int` or `num` binder takes its fail-closed kind instead of inheriting any outer fixnum fact.
pub fn xao_intvars_update_binder_params_loop(params: Vec<Val>, iv: XaoSymAnyMap, after_rest: bool, aliases: Val) -> XaoSymAnyMap {
    if params.is_none() {
        iv
    } else {
        let p = head(params);
        if al_truthy(&(xao_rest_kw_p(p))) {
            xao_intvars_update_binder_params_loop(tail(params), iv, true, aliases)
        } else {
            let ps = xao_param_sym(p);
            let pt = xao_param_type(p);
            let dk = xao_declared_type_kind_al(pt, aliases);
            if ps.is_none() {
                xao_intvars_update_binder_params_loop(tail(params), iv, after_rest, aliases)
            } else {
                xao_intvars_update_binder_params_loop(tail(params), (if al_truthy(&(after_rest)) { map_put(iv, ps, sym("non-int")) } else { (if (!dk.is_none()) { map_put(iv, ps, dk) } else { (if al_truthy(&(xao_non_int_type_p(pt))) { map_put(iv, ps, xao_mk_non_int_iv(pt, aliases)) } else { map_del(iv, ps) }) }) }), after_rest, aliases)
            }
        }
    }
}

/// Update the type environment on lambda or bind/mv-let entry: drop outer facts and mark rest or non-int binders as `'non-int`.
pub fn xao_intvars_update_binder_params(params: Vec<Val>, iv: XaoSymAnyMap) -> XaoSymAnyMap {
    xao_intvars_update_binder_params_loop(params, iv, None, None)
}

/// Alias-aware lambda binder environment update: a binder annotated with a declared alias of `int` or `num` keeps
/// that fail-closed kind instead of reading as an unknown, non-integer type.
pub fn xao_intvars_update_binder_params_al(params: Vec<Val>, iv: XaoSymAnyMap, aliases: Val) -> XaoSymAnyMap {
    xao_intvars_update_binder_params_loop(params, iv, None, aliases)
}

/// Collect variable symbols bound by a match/recv-match pattern, skipping wildcards and literals. A bare
/// top-level `else` clause head is the catch-all and binds nothing; an `else` nested in a pattern is a variable.
pub fn xao_collect_match_pat_vars(pat: Val, acc: Val) -> Val {
    if al_eq(pat, sym("else")) {
        acc
    } else {
        xao_collect_match_subpat_vars(pat, acc)
    }
}

/// Collect variable symbols bound by a (sub-)pattern, where every symbol except `_`, `nil` and `t` binds.
pub fn xao_collect_match_subpat_vars(pat: Val, acc: Val) -> Val {
    if (pat.is_none() || al_eq(pat, true) || numberp(pat) || stringp(pat)) {
        acc
    } else if symbolp(pat) {
        if al_eq(pat, sym("_")) {
            acc
        } else {
            cons(pat, acc)
        }
    } else if pairp(pat) {
        if (symbolp(head(pat)) &&
            (al_eq(head(pat), sym("quote")) || al_eq(head(pat), sym("__xa_vec_lit")))) {
            acc
        } else if al_truthy(&(xao_t18_ty_pat_p(pat))) {
            if (pairp(tail(pat)) && pairp(tail(tail(pat)))) {
                xao_collect_match_subpat_vars(head(tail(pat)), acc)
            } else {
                acc
            }
        } else if al_truthy(&(xao_t18_rec_pat_p(pat))) {
            xao_t18_collect_rec_pat_vars(tail(pat), acc)
        } else {
            xao_collect_match_pat_vars_list(tail(pat), acc)
        }
    } else {
        acc
    }
}

/// Collect bound pattern variables across a proper or dotted list of sub-patterns.
pub fn xao_collect_match_pat_vars_list(pats: Val, acc: Val) -> Val {
    if pats.is_none() {
        acc
    } else if pairp(pats) {
        xao_collect_match_pat_vars_list(tail(pats), xao_collect_match_subpat_vars(head(pats), acc))
    } else {
        xao_collect_match_subpat_vars(pats, acc)
    }
}

/// Iteratively scan expressions (skipping quote) for variables mutated by setq so type facts are invalidated.
pub fn xao_collect_setq_vars_loop(stk: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else {
        let e = head(stk);
        let rem = tail(stk);
        if (!pairp(e)) {
            xao_collect_setq_vars_loop(rem, acc)
        } else {
            let hd = head(e);
            if (!symbolp(hd)) {
                xao_collect_setq_vars_loop(xao_push_vec_or_pair(e, rem), acc)
            } else if (al_eq(hd, sym("pack-dyn")) && pairp(tail(e))) {
                xao_collect_setq_vars_loop(xao_push_vec_or_pair(tail(tail(e)), rem), acc)
            } else if (al_eq(hd, sym("setq")) && pairp(tail(e)) && symbolp(head(tail(e)))) {
                xao_collect_setq_vars_loop(xao_push_vec_or_pair(tail(tail(e)), rem), cons(head(tail(e)), acc))
            } else {
                xao_collect_setq_vars_loop(xao_push_vec_or_pair(tail(e), rem), acc)
            }
        }
    }
}

/// Push elements of a list or dotted pair onto an iterative traversal stack.
pub fn xao_push_vec_or_pair(xs: Val, stk: Val) -> Val {
    if xs.is_none() {
        stk
    } else if pairp(xs) {
        xao_push_vec_or_pair(tail(xs), cons(head(xs), stk))
    } else {
        cons(xs, stk)
    }
}

/// Collect all variable symbols targeted by setq anywhere within a single expression.
pub fn xao_collect_setq_vars(expr: Val, acc: Val) -> Val {
    xao_collect_setq_vars_loop(vec![expr], acc)
}

/// Collect all variable symbols targeted by setq across a sequence of expressions.
pub fn xao_collect_setq_vars_list(exprs: Val, acc: Val) -> Val {
    xao_collect_setq_vars_loop(xao_push_vec_or_pair(exprs, None), acc)
}

/// Recognize built-in Alien type names to distinguish them from user-defined structs.
pub fn xao_builtin_type_name_p(s: Val) -> Val {
    (
        (s == "any") ||
        (
            (s == "val") ||
            (
                (s == "t") ||
                (
                    (s == "nil") ||
                    (
                        (s == "i64") ||
                        (
                            (s == "int") ||
                            (
                                (s == "fixnum") ||
                                (
                                    (s == "f64") ||
                                    (
                                        (s == "float") ||
                                        (
                                            (s == "bool") ||
                                            (
                                                (s == "boolean") ||
                                                (
                                                    (s == "str") ||
                                                    (
                                                        (s == "string") ||
                                                        (
                                                            (s == "sym") ||
                                                            (
                                                                (s == "symbol") ||
                                                                (
                                                                    (s == "slice") ||
                                                                    (
                                                                        (s == "f64-vec") ||
                                                                        (
                                                                            (s == "i64-vec") ||
                                                                            (
                                                                                (s == "f32-vec") ||
                                                                                (
                                                                                    (s == "i32-vec") ||
                                                                                    (
                                                                                        (s == "u8-vec") ||
                                                                                        (
                                                                                            (s == "vec") ||
                                                                                            (
                                                                                                (s == "vector") ||
                                                                                                (
                                                                                                    (s == "pvec") ||
                                                                                                    (
                                                                                                        (s == "map") ||
                                                                                                        (
                                                                                                            (s == "pid") ||
                                                                                                            (
                                                                                                                (s == "pair") ||
                                                                                                                (
                                                                                                                    (s == "list") ||
                                                                                                                    (
                                                                                                                        (s == "fn") ||
                                                                                                                        (
                                                                                                                            (s == "function") ||
                                                                                                                            (
                                                                                                                                (s == "values") ||
                                                                                                                                ((s == "struct") || ((s == "future") || ((s == "tuple") || ((s == "?") || (s == "or")))))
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
}

/// Recognize container base types eligible for the ! uniqueness prefix.
pub fn xao_type_fbip_base_p(s: Val) -> Val {
    (
        (s == "vec") ||
        (
            (s == "map") ||
            (
                (s == "i64-vec") ||
                ((s == "f64-vec") || ((s == "f32-vec") || ((s == "i32-vec") || (s == "u8-vec"))))
            )
        )
    )
}

/// Recognize specialized typed-vector constructors eligible for a length literal argument N.
// local
fn xao_typed_vec_ctor_p(s: String) -> bool {
    (
        (s == "i64-vec") ||
        ((s == "f64-vec") || ((s == "f32-vec") || ((s == "i32-vec") || (s == "u8-vec"))))
    )
}

/// Recognize unique (!-prefixed) specialized typed-vector constructors eligible for a length literal argument N.
// local
fn xao_uniq_typed_vec_ctor_p(s: String) -> bool {
    (
        (s == "!i64-vec") ||
        ((s == "!f64-vec") || ((s == "!f32-vec") || ((s == "!i32-vec") || (s == "!u8-vec"))))
    )
}

/// Return true if a form is an exact non-negative integer literal within the length-indexed vector bound (0..1048576).
// local
fn xao_valid_vec_len_p(x: Val) -> bool {
    (numberp(x) && ((!f64p(x)) && ((x >= 0) && (x <= 1048576))))
}

/// Wave-T12 #5 / Wave-T21 Pillar C: a vector length slot is a literal, header length variable, or bounded linear length expression.
// local
fn xao_vec_len_ctx_p(x: Val, tpset: Val, subst: Val, depth: i64) -> bool {
    xao_t21_vec_len_ctx_p(x, tpset, subst, depth)
}

/// Position legality for a vector length slot (compound lengths allowed at top-level, `(? ...)`, and `fn`; atomic in record fields).
// local
fn xao_vec_len_pos_ok_p(x: Val, intarg: Val) -> bool {
    xao_t21_len_pos_ok_p(x, intarg)
}

/// One header binder is either the element type or a length variable of a vector type, never both.
// local
fn xao_vec_elem_len_clash_p(elem: Val, lenx: Val) -> bool {
    xao_t21_len_mentions_p(elem, lenx)
}

/// Record a header binder occurrence; only names bound by the enclosing generic header matter, since a free symbol
/// is rejected elsewhere.
// local
fn xao_tyuse_note(s: String, tpset: Val, acc: Val) -> Val {
    if ((!tpset.is_none()) && tpset.contains_key(s)) {
        map_put(acc, s, true)
    } else {
        acc
    }
}

/// Follow a symbol through the alias-argument substitution so a binder passed into a generic alias is scored in the
/// position the alias actually uses it in, not the position it was written in.
// local
fn xao_tyuse_resolve(ty: Val, subst: Val, depth: i64) -> Val {
    if ((depth < 16) &&
        al_truthy(&(xao_non_nil_sym_p(ty))) &&
        (!subst.is_none()) &&
        subst.contains_key(string_downcase(ty.to_string()))) {
        xao_tyuse_resolve(subst.get(string_downcase(ty.to_string())), subst, al_wrap((depth + 1)))
    } else {
        ty
    }
}

/// Score a vector length slot (atomic or compound linear expression), resolving through alias substitutions.
// local
fn xao_tyuse_len_note(x: Val, subst: Val, tpset: Val, lset: Val) -> Val {
    xao_t21_tyuse_len_note(x, subst, tpset, lset)
}

/// Queue every argument of an applied type for scanning in the enclosing substitution scope.
// local
fn xao_tyuse_push(args: Val, subst: Val, depth: i64, stk: Val) -> Val {
    if (!pairp(args)) {
        stk
    } else {
        xao_tyuse_push(tail(args), subst, depth, cons(vec![head(args), subst, depth], stk))
    }
}

/// Bind a generic alias's parameters to the concrete arguments at this use site, resolving each argument in the
/// caller's own substitution so nested alias applications stay accurate.
// local
fn xao_tyuse_bind(aparams: Val, args: Val, subst: Val, acc: Val) -> Val {
    if ((!pairp(aparams)) || (!pairp(args))) {
        acc
    } else {
        xao_tyuse_bind(tail(aparams), tail(args), subst, map_put(acc, head(aparams), xao_tyuse_resolve(head(args), subst, 0)))
    }
}

/// Explicit-stack scan of a signature's surface types collecting, per header binder, whether it is used as a vector
/// LENGTH index and whether it is used as an element or ordinary type, expanding declared generic aliases on the
/// way. Returns `(lset . eset)`, or nil when the fuel runs out so the caller can fail safe.
// local
fn xao_tyuse_loop(stk: Val, tpset: Val, aliases: Val, fuel: i64, lset: Val, eset: Val) -> Val {
    if (fuel <= 0) {
        None
    } else if stk.is_none() {
        cons(lset, eset)
    } else {
        let it = head(stk);
        let ty = al_at(it, 0);
        let subst = al_at(it, 1);
        let depth = al_at(it, 2);
        let rem = tail(stk);
        if al_truthy(&(xao_non_nil_sym_p(ty))) {
            let s = string_downcase(ty.to_string());
            if ((!subst.is_none()) && subst.contains_key(s) && (depth < 24)) {
                xao_tyuse_loop(cons(vec![subst.get(s), None, al_wrap((depth + 1))], rem), tpset, aliases, al_wrap((fuel - 1)), lset, eset)
            } else {
                xao_tyuse_loop(rem, tpset, aliases, al_wrap((fuel - 1)), lset, xao_tyuse_note(s, tpset, eset))
            }
        } else if (pairp(ty) && al_truthy(&(xao_proper_list_p(ty))) && al_truthy(&(xao_non_nil_sym_p(head(ty))))) {
            let s = string_downcase(head(ty).to_string());
            let args = tail(ty);
            let argc = xao_proper_list_len(args);
            let entry = (if ((!aliases.is_none()) && aliases.contains_key(s)) { aliases.get(s) } else { None });
            if (s == "quote") {
                xao_tyuse_loop(rem, tpset, aliases, al_wrap((fuel - 1)), lset, eset)
            } else if (((s == "vec") || (s == "!vec") || (s == "&vec")) && (argc == 2)) {
                xao_tyuse_loop(cons(vec![head(args), subst, depth], rem), tpset, aliases, al_wrap((fuel - 1)), xao_tyuse_len_note(head(tail(args)), subst, tpset, lset), eset)
            } else if (al_truthy(&(xao_t21_any_packed_vec_ctor_p(s))) && (argc == 1)) {
                xao_tyuse_loop(rem, tpset, aliases, al_wrap((fuel - 1)), xao_tyuse_len_note(head(args), subst, tpset, lset), eset)
            } else if ((!entry.is_none()) &&
                al_eq(al_at(entry, 0), sym("alias")) &&
                (depth < 24) &&
                (argc == xao_proper_list_len(al_at(entry, 1)))) {
                xao_tyuse_loop(cons(
                    vec![
                        al_at(entry, 2),
                        xao_tyuse_bind(al_at(entry, 1), args, subst, HashMap::new()),
                        al_wrap((depth + 1))
                    ],
                    rem
                ), tpset, aliases, al_wrap((fuel - 1)), lset, eset)
            } else {
                xao_tyuse_loop(xao_tyuse_push(args, subst, depth, rem), tpset, aliases, al_wrap((fuel - 1)), lset, xao_tyuse_note(s, tpset, eset))
            }
        } else {
            xao_tyuse_loop(rem, tpset, aliases, al_wrap((fuel - 1)), lset, eset)
        }
    }
}

/// Return true when any scanned binder is used both ways.
// local
fn xao_tyuse_clash_loop(ks: Vec<String>, eset: Val) -> bool {
    if ks.is_none() {
        None
    } else if eset.contains_key(head(ks)) {
        true
    } else {
        xao_tyuse_clash_loop(tail(ks), eset)
    }
}

/// Collect the declared type of every parameter spec (bare, typed or refined) for the signature scan.
// local
fn xao_tyuse_param_types(params: Val, acc: Val) -> Val {
    if (!pairp(params)) {
        acc
    } else {
        let pt = xao_param_type(head(params));
        xao_tyuse_param_types(tail(params), (if pt.is_none() { acc } else { cons(pt, acc) }))
    }
}

/// A header binder that is both a vector length index and an element or ordinary type makes the whole signature
/// unclassifiable (`alien-verify` rejects it), so alien-opt must keep such a def verbatim rather than optimize
/// around an annotation it cannot read. Fails safe: an exhausted scan budget also reports a clash.
pub fn xao_def_length_clash_p(params: Val, rawret: Val, tpset: Val, aliases: Val) -> bool {
    if (tpset.is_none() || map_keys(tpset).is_none()) {
        None
    } else {
        let tys = xao_tyuse_param_types(params, (if rawret.is_none() { None } else { vec![rawret] }));
        let r = xao_tyuse_loop(xao_tyuse_push(tys, None, 0, None), tpset, aliases, 4096, HashMap::new(), HashMap::new());
        if r.is_none() {
            true
        } else {
            xao_tyuse_clash_loop(map_keys(head(r)), tail(r))
        }
    }
}

/// Wave-T12 #4: a singleton symbol literal type `'ok` reads as `(quote ok)`; only a real symbol qualifies, so
/// `'nil`, `'t`, `'3`, `'"s"` and `'(a b)` are not singleton symbol types.
// local
fn xao_sym_lit_type_p(x: Val) -> bool {
    if pairp(x) {
        if al_truthy(&(xao_list_len_eq(x, 2))) {
            if al_eq(head(x), sym("quote")) {
                if al_truthy(&(xao_non_nil_sym_p(head(tail(x))))) {
                    ((!(al_eq(head(tail(x)), true))) && (head(tail(x)).to_string().len() > 0))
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

/// A singleton symbol type declares one exact symbol value, so it is legal only in parameter, return, union member
/// and struct or ADT field positions, never nested inside a container type argument.
// local
fn xao_sym_lit_type_pos_p(intarg: Val) -> bool {
    (intarg.is_none() || (al_eq(intarg, sym("or")) || al_eq(intarg, sym("field"))))
}

/// Membership test for one quoted symbol among the remaining members of a union type.
// local
fn xao_sym_lit_member_p(s: Val, rest: Val) -> bool {
    if (!pairp(rest)) {
        None
    } else if (al_truthy(&(xao_sym_lit_type_p(head(rest)))) && al_eq(head(tail(head(rest))), s)) {
        true
    } else {
        xao_sym_lit_member_p(s, tail(rest))
    }
}

/// Does this union member tree contain a singleton symbol literal? A nested union carrying one cannot be checked
/// for coverage or duplicates by a flat scan, so a union mixing nesting with singletons is treated as malformed.
// local
fn xao_union_has_sym_lit_p(args: Val, depth: i64) -> bool {
    if ((!pairp(args)) || (depth >= 16)) {
        None
    } else if al_truthy(&(xao_sym_lit_type_p(head(args)))) {
        true
    } else if (pairp(head(args)) &&
        al_truthy(&(xao_proper_list_p(head(args)))) &&
        al_truthy(&(xao_non_nil_sym_p(head(head(args))))) &&
        (string_downcase(head(head(args)).to_string()) == "or") &&
        al_truthy(&(xao_union_has_sym_lit_p(tail(head(args)), al_wrap((depth + 1)))))) {
        true
    } else {
        xao_union_has_sym_lit_p(tail(args), depth)
    }
}

/// A nested union inside a union whose members include singleton symbol literals is rejected, matching the
/// verifier, which only reads a FLAT closed union of singleton symbols.
// local
fn xao_union_nested_sym_p(args: Val) -> bool {
    if (!pairp(args)) {
        None
    } else if (pairp(head(args)) &&
        al_truthy(&(xao_proper_list_p(head(args)))) &&
        al_truthy(&(xao_non_nil_sym_p(head(head(args))))) &&
        (string_downcase(head(head(args)).to_string()) == "or") &&
        al_truthy(&(xao_union_has_sym_lit_p(tail(head(args)), 0)))) {
        true
    } else {
        xao_union_nested_sym_p(tail(args))
    }
}

/// A union repeating one singleton symbol literal is rejected by the Wave-T12 grammar, so alien-opt treats it as
/// malformed and keeps the declaration verbatim rather than optimizing around it.
// local
fn xao_or_dup_sym_lit_p(args: Val) -> bool {
    if (!pairp(args)) {
        None
    } else if (al_truthy(&(xao_sym_lit_type_p(head(args)))) &&
        al_truthy(&(xao_sym_lit_member_p(head(tail(head(args))), tail(args))))) {
        true
    } else {
        xao_or_dup_sym_lit_p(tail(args))
    }
}

/// Wave-T12 #6: every predicate of a refinement type is a contract form, so a non-pair in the predicate tail means
/// the form is an ordinary applied type rather than a refinement.
// local
fn xao_refine_preds_p(ps: Val) -> bool {
    if ps.is_none() {
        true
    } else if (!pairp(ps)) {
        None
    } else if (pairp(head(ps)) && (!al_truthy(&(xao_fl_form_p(head(ps)))))) {
        xao_refine_preds_p(tail(ps))
    } else {
        None
    }
}

/// A refinement binder names the refined value itself, so it must be a fresh plain symbol: `t`, an effect sigil, a
/// qualified name, a builtin type name or a declared nominal `struct`/`data` name would make the form an ordinary
/// applied type instead. Type aliases are per-declaration and do not block binders in other aliases, so
/// `(type P (i64 p (>= p 1)))` and `(type Q (i64 p (<= p 10)))` coexist cleanly.
// local
fn xao_refine_binder_p(b: Val, cur_al: Val, visiting: Val) -> bool {
    if al_truthy(&(xao_non_nil_sym_p(b))) {
        if (!(al_eq(b, true))) {
            if (!al_truthy(&(xao_sym_bang_p(b)))) {
                {
                    let s = string_downcase(b.to_string());
                    (
                        (s.len() > 0) &&
                        (
                            (!al_truthy(&(xao_str_has_slash(s)))) &&
                            (
                                (!(s == "_")) &&
                                (
                                    (!al_truthy(&(xao_builtin_type_name_p(s)))) &&
                                    (
                                        (!al_truthy(&(xao_builtin_type_ctor_p(s)))) &&
                                        (
                                            cur_al.is_none() ||
                                            (
                                                (!cur_al.contains_key(s)) ||
                                                (
                                                    (!(al_eq(al_at(cur_al.get(s), 0), sym("nominal")))) ||
                                                    ((!visiting.is_none()) && visiting.contains_key(s))
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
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

/// A refinement type expression is `(Base binder pred ...)` of length >= 3; alien-opt recognizes the shape only to
/// accept it, keeps every predicate verbatim and never reasons about any of them.
// local
fn xao_refine_type_form_p(expr: Val, cur_al: Val, visiting: Val) -> bool {
    if pairp(expr) {
        if al_truthy(&(xao_proper_list_p(expr))) {
            if (xao_proper_list_len(expr) >= 3) {
                if (xao_proper_list_len(tail(tail(expr))) <= 64) {
                    if al_truthy(&(xao_non_nil_sym_p(head(expr)))) {
                        if al_truthy(&(xao_refine_binder_p(head(tail(expr)), cur_al, visiting))) {
                            xao_refine_preds_p(tail(tail(expr)))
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

/// A refinement TYPE is confined to an alias target and to struct or ADT fields. Written directly as a parameter
/// or return type it is shape-identical to a parameterized type application, so alien-verify and alien-lean reject
/// it and alien-opt must treat the def carrying one as unclassifiable and keep it verbatim. No declaration target
/// is being read at a parameter or return position, so no binder is exempt from the shadowing rule here.
pub fn xao_inline_refine_type_p(ty: Val, tpset: Val, tctx: Val) -> bool {
    let al = xao_tctx_aliases(tctx);
    if pairp(ty) {
        if al_truthy(&(xao_proper_list_p(ty))) {
            if al_truthy(&(xao_non_nil_sym_p(head(ty)))) {
                if al_truthy(&(xao_refine_type_form_p(ty, al, None))) {
                    {
                        let s = string_downcase(head(ty).to_string());
                        if (!(al_truthy(&(xao_decl_generic_head_p(s, al))))) {
                            al_or(xao_refine_base_known_p(s, tpset, al), || xao_builtin_type_ctor_p(s))
                        } else {
                            None
                        }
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

/// A refinement rides on a parameter, return or field declaration; a nested container position cannot discharge the
/// predicate, so refinements stay rejected there exactly as a length index is.
// local
fn xao_refine_type_pos_p(intarg: Val) -> bool {
    (intarg.is_none() || al_eq(intarg, sym("field")))
}

/// A head naming a declared generic alias or nominal type is an ordinary type application with arguments, never a
/// refinement over a 0-arity base.
// local
fn xao_decl_generic_head_p(s: String, cur_al: Val) -> bool {
    ((!cur_al.is_none()) && (cur_al.contains_key(s) && (!((al_at(cur_al.get(s), 1)).is_none()))))
}

/// A refinement base is 0-arity: a builtin type name, an in-scope type parameter, or a declared 0-arity alias or
/// nominal type. Anything else is only a base when the file may name user types at all.
// local
fn xao_refine_base_known_p(s: String, tpset: Val, cur_al: Val) -> bool {
    al_or(
        xao_builtin_type_name_p(s),
        || (
            ((!tpset.is_none()) && tpset.contains_key(s)) ||
            ((!cur_al.is_none()) && (cur_al.contains_key(s) && (al_at(cur_al.get(s), 1)).is_none()))
        )
    )
}

/// Every predicate heads with a comparison, boolean or type-test operator. Required only of a refinement over an
/// UNDECLARED user base, where the shape is otherwise indistinguishable from a malformed applied type, so a
/// previously rejected form such as `(MyType a (!vec i64))` keeps failing closed.
// local
fn xao_refine_preds_strict_p(ps: Val) -> bool {
    if ps.is_none() {
        true
    } else if (!pairp(ps)) {
        None
    } else if al_truthy(&(xao_ret_pred_head_p(head(ps)))) {
        xao_refine_preds_strict_p(tail(ps))
    } else {
        None
    }
}

/// Guard the refinement reading of an applied form: a known 0-arity base accepts any contract predicate, while an
/// undeclared user base must neither be an expression, effect or definition head nor carry non-predicate arguments.
// local
fn xao_refine_head_ok_p(s: String, tpset: Val, cur_al: Val) -> bool {
    xao_refine_base_known_p(s, tpset, cur_al)
}

/// Recognize built-in parameterized type constructors including length-indexed typed vectors.
pub fn xao_builtin_type_ctor_p(s: Val) -> Val {
    if (s == "vec") {
        true
    } else {
        if (s == "!vec") {
            true
        } else {
            if (s == "&vec") {
                true
            } else {
                if (s == "list") {
                    true
                } else {
                    if (s == "pvec") {
                        true
                    } else {
                        if (s == "map") {
                            true
                        } else {
                            if (s == "!map") {
                                true
                            } else {
                                if (s == "pair") {
                                    true
                                } else {
                                    if (s == "values") {
                                        true
                                    } else {
                                        if (s == "fn") {
                                            true
                                        } else {
                                            if (s == "struct") {
                                                true
                                            } else {
                                                if (s == "?") {
                                                    true
                                                } else {
                                                    if (s == "tuple") {
                                                        true
                                                    } else {
                                                        if (s == "future") {
                                                            true
                                                        } else {
                                                            if (s == "pid") {
                                                                true
                                                            } else {
                                                                (if (s == "or") { true } else { xao_t21_any_packed_vec_ctor_p(s) })
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

/// Extract the effect-parameter set from a bare `epset` map, a `(epset . aliases)` pair, or a `#(tctx epset aliases tpset [ctors])` vector.
pub fn xao_tctx_epset(tctx: Val) -> Val {
    if (vecp(tctx) && (tctx.len() >= 4) && al_eq(al_at(tctx, 0), sym("tctx"))) {
        al_at(tctx, 1)
    } else if pairp(tctx) {
        head(tctx)
    } else {
        tctx
    }
}

/// Extract the type-declaration map from a type context pair or vector, or nil for a bare `epset` map.
pub fn xao_tctx_aliases(tctx: Val) -> Val {
    if (vecp(tctx) && (tctx.len() >= 4) && al_eq(al_at(tctx, 0), sym("tctx"))) {
        al_at(tctx, 2)
    } else if pairp(tctx) {
        tail(tctx)
    } else {
        None
    }
}

/// Extract the enclosing value type-parameter set from a `#(tctx epset aliases tpset [ctors])` vector, or nil otherwise.
// local
fn xao_tctx_tpset(tctx: Val) -> Val {
    if (vecp(tctx) && (tctx.len() >= 4) && al_eq(al_at(tctx, 0), sym("tctx"))) {
        al_at(tctx, 3)
    } else {
        None
    }
}

/// Remove every key in `ks` from an alias map so generic function type parameters shadow same-named top-level aliases.
// local
fn xao_del_str_keys_loop(ks: Vec<Val>, al: Val) -> Val {
    if ks.is_none() {
        al
    } else {
        xao_del_str_keys_loop(tail(ks), map_del(al, head(ks)))
    }
}

/// Return `aliases` with any names bound by `tpset` removed (O(1) no-op when `tpset` is empty).
pub fn xao_aliases_without_tpset(aliases: Val, tpset: Val) -> Val {
    if (aliases.is_none() || tpset.is_none() || (tpset.len() == 0)) {
        aliases
    } else {
        xao_del_str_keys_loop(map_keys(tpset), aliases)
    }
}

/// Extract the caller-scoped alias map from `tctx` with any enclosing generic type parameters shadowed out.
pub fn xao_tctx_caller_aliases(tctx: Val) -> Val {
    xao_aliases_without_tpset(xao_tctx_aliases(tctx), xao_tctx_tpset(tctx))
}

/// Extract the cached ADT/struct constructor index from `tctx`, building it from `aliases` on demand when absent.
pub fn xao_tctx_ctors(tctx: Val) -> Val {
    if (vecp(tctx) &&
        (tctx.len() >= 5) &&
        al_eq(al_at(tctx, 0), sym("tctx")) &&
        (!((al_at(tctx, 4)).is_none()))) {
        al_at(tctx, 4)
    } else {
        let al = xao_tctx_aliases(tctx);
        if al.is_none() {
            HashMap::new()
        } else {
            xao_build_ctors_from_aliases(al)
        }
    }
}

/// Build a compact `(epset . aliases)` type context pair (nil when both components are absent).
pub fn xao_make_tctx(epset: Val, aliases: Val) -> Val {
    if (epset.is_none() && aliases.is_none()) {
        None
    } else {
        cons(epset, aliases)
    }
}

/// Build a full type context carrying effect params, top-level type declarations, and enclosing value type params.
// local
fn xao_make_tctx_full(epset: Val, aliases: Val, tpset: Val) -> Val {
    if (epset.is_none() && aliases.is_none() && tpset.is_none()) {
        None
    } else if tpset.is_none() {
        cons(epset, aliases)
    } else {
        vec![sym("tctx"), epset, aliases, tpset]
    }
}

/// Build a full type context also carrying the precomputed ADT/struct constructor index for match-binder typing.
// local
fn xao_make_tctx_full_ctors(epset: Val, aliases: Val, tpset: Val, ctors: Val) -> Val {
    if ctors.is_none() {
        xao_make_tctx_full(epset, aliases, tpset)
    } else {
        vec![sym("tctx"), epset, aliases, tpset, ctors]
    }
}

/// Iterative worklist checking that an `(or ...)` union contains at least one non-nil member after flattening nested `(or ...)`.
pub fn xao_or_has_non_nil_loop(stk: Val) -> bool {
    if stk.is_none() {
        None
    } else {
        let e = head(stk);
        let rem = tail(stk);
        if e.is_none() {
            xao_or_has_non_nil_loop(rem)
        } else if (pairp(e) &&
            al_truthy(&(xao_proper_list_p(e))) &&
            symbolp(head(e)) &&
            (!head(e).is_none()) &&
            (string_downcase(head(e).to_string()) == "or")) {
            xao_or_has_non_nil_loop(xao_append_fast(tail(e), rem))
        } else {
            true
        }
    }
}

/// Return true if a union member list contains at least one non-nil type member (rejecting all-nil `(or nil nil)`).
pub fn xao_or_has_non_nil_p(args: Val) -> bool {
    xao_or_has_non_nil_loop(args)
}

/// Lowercase a list of type-parameter symbols into a string list for generic alias instantiation.
pub fn xao_lower_syms_loop(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        xao_lower_syms_loop(tail(xs), cons(string_downcase(head(xs).to_string()), acc))
    }
}

/// Push type arguments onto an explicit validation worklist tagged with inner-argument context.
pub fn xao_push_targs_tag<A, B>(xs: Vec<A>, tag: B, stk: Vec<(A, B)>) -> Vec<(A, B)> {
    if xs.is_none() {
        stk
    } else {
        xao_push_targs_tag(tail(xs), tag, cons(cons(head(xs), tag), stk))
    }
}

/// Push type arguments onto the alias-aware validation worklist, preserving each item's subst, visiting set, depth, and active decl table.
pub fn xao_push_targs_ctx(xs: Val, tag: Val, subst: Val, visiting: Val, depth: i64, stk: Val) -> Val {
    if xs.is_none() {
        stk
    } else {
        xao_push_targs_ctx(tail(xs), tag, subst, visiting, depth, cons(vec![head(xs), tag, subst, visiting, depth, None], stk))
    }
}

/// Push type arguments onto the alias-aware worklist with an explicit active declaration table `cur-al`.
// local
fn xao_push_targs_ctx_al(xs: Val, tag: Val, subst: Val, visiting: Val, depth: i64, cur_al: Val, stk: Val) -> Val {
    if xs.is_none() {
        stk
    } else {
        xao_push_targs_ctx_al(tail(xs), tag, subst, visiting, depth, cur_al, cons(vec![head(xs), tag, subst, visiting, depth, cur_al], stk))
    }
}

/// Convert a legacy `(expr . intarg)` stack list into alias-aware worklist entries.
pub fn xao_lift_targs_stk(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let it = head(xs);
        xao_lift_targs_stk(tail(xs), cons(vec![head(it), tail(it), None, HashMap::new(), 0, None], acc))
    }
}

/// Validate a single effect symbol (concrete cap or in-scope/substituted effect variable) under `epset` and alias `subst`.
// local
fn xao_valid_eff_sym_ctx_p(sym_2: Val, epset: Val, subst: Val, depth: i64) -> bool {
    if al_truthy(&(xao_valid_cap_sym_p(sym_2))) {
        true
    } else if (!al_truthy(&(xao_eparam_sym_p(sym_2)))) {
        None
    } else {
        let low = string_downcase(sym_2.to_string());
        if ((!subst.is_none()) && subst.contains_key(low)) {
            if (depth >= 32) {
                None
            } else {
                let bnd = subst.get(low);
                if al_eq(al_at(bnd, 3), sym("eff")) {
                    xao_valid_fn_eff_spec_ctx_p(al_at(bnd, 0), epset, al_at(bnd, 1), al_wrap((depth + 1)))
                } else {
                    None
                }
            }
        } else if ((!epset.is_none()) && epset.contains_key(low)) {
            true
        } else {
            None
        }
    }
}

/// Validate every entry of a parenthesized effect list `(!io !e ...)` under `epset` and alias `subst`.
// local
fn xao_valid_eff_list_ctx_p(xs: Val, epset: Val, subst: Val, depth: i64) -> bool {
    if xs.is_none() {
        true
    } else if (pairp(xs) && al_truthy(&(xao_valid_eff_sym_ctx_p(head(xs), epset, subst, depth)))) {
        xao_valid_eff_list_ctx_p(tail(xs), epset, subst, depth)
    } else {
        None
    }
}

/// Validate an effect spec (`()`, `!pure`, `!cap`, in-scope/substituted `!e`, or `(!c1 !e ...)`) under `epset` and alias `subst`.
// local
fn xao_valid_fn_eff_spec_ctx_p(eff: Val, epset: Val, subst: Val, depth: i64) -> bool {
    if eff.is_none() {
        true
    } else if (symbolp(eff) && (string_downcase(eff.to_string()) == "!pure")) {
        true
    } else if al_truthy(&(xao_valid_eff_sym_ctx_p(eff, epset, subst, depth))) {
        true
    } else if (pairp(eff) && al_truthy(&(xao_valid_eff_list_ctx_p(eff, epset, subst, depth)))) {
        true
    } else {
        None
    }
}

/// Push union arguments onto the substitution-aware non-nil union checker worklist.
// local
fn xao_push_or_ctx_args(xs: Val, subst: Val, visiting: Val, depth: i64, aliases: Val, stk: Val) -> Val {
    if xs.is_none() {
        stk
    } else {
        xao_push_or_ctx_args(tail(xs), subst, visiting, depth, aliases, cons(vec![head(xs), subst, visiting, depth, aliases], stk))
    }
}

/// Bind alias parameters for substitution-aware union non-nil checking without mutating caller state.
// local
fn xao_bind_or_subst(aparams: Val, args: Val, caller_subst: Val, caller_vis: Val, caller_al: Val, acc: Val) -> Val {
    if (aparams.is_none() || args.is_none()) {
        acc
    } else {
        let ap = head(aparams);
        let kind = (if ((ap.len() > 0) && (al_at(ap, 0) == 33)) { sym("eff") } else { sym("val") });
        xao_bind_or_subst(tail(aparams), tail(args), caller_subst, caller_vis, caller_al, map_put(acc, ap, vec![head(args), caller_subst, caller_vis, kind, caller_al]))
    }
}

/// Iterative worklist checking that an `(or ...)` union contains at least one non-nil member after alias and subst expansion.
// local
fn xao_or_has_non_nil_ctx_loop(stk: Val) -> bool {
    if stk.is_none() {
        None
    } else {
        let it = head(stk);
        let e = al_at(it, 0);
        let subst = al_at(it, 1);
        let visiting = al_at(it, 2);
        let depth = al_at(it, 3);
        let aliases = al_at(it, 4);
        let rem = tail(stk);
        if e.is_none() {
            xao_or_has_non_nil_ctx_loop(rem)
        } else if (symbolp(e) && (!e.is_none())) {
            let s = string_downcase(e.to_string());
            if ((!subst.is_none()) && subst.contains_key(s)) {
                if (depth >= 32) {
                    None
                } else {
                    let bnd = subst.get(s);
                    xao_or_has_non_nil_ctx_loop(cons(vec![al_at(bnd, 0), al_at(bnd, 1), al_at(bnd, 2), al_wrap((depth + 1)), al_at(bnd, 4)], rem))
                }
            } else if ((!aliases.is_none()) && aliases.contains_key(s)) {
                let entry = aliases.get(s);
                if (al_eq(al_at(entry, 0), sym("alias")) && (al_at(entry, 1)).is_none()) {
                    if ((depth >= 32) || visiting.contains_key(s)) {
                        None
                    } else {
                        let eal = if ((entry.len() > 3) && (!((al_at(entry, 3)).is_none()))) {
                            al_at(entry, 3)
                        } else {
                            aliases
                        };
                        xao_or_has_non_nil_ctx_loop(cons(vec![al_at(entry, 2), None, map_put(visiting, s, true), al_wrap((depth + 1)), eal], rem))
                    }
                } else {
                    true
                }
            } else {
                true
            }
        } else if (pairp(e) && al_truthy(&(xao_proper_list_p(e))) && symbolp(head(e)) && (!head(e).is_none())) {
            let s = string_downcase(head(e).to_string());
            let args = tail(e);
            if (s == "or") {
                xao_or_has_non_nil_ctx_loop(xao_push_or_ctx_args(reverse(args), subst, visiting, depth, aliases, rem))
            } else if ((!aliases.is_none()) && aliases.contains_key(s)) {
                let entry = aliases.get(s);
                if (al_eq(al_at(entry, 0), sym("alias")) &&
                    (!((al_at(entry, 1)).is_none())) &&
                    (xao_proper_list_len(args) == xao_proper_list_len(al_at(entry, 1)))) {
                    if ((depth >= 32) || visiting.contains_key(s)) {
                        None
                    } else {
                        let bs = xao_bind_or_subst(al_at(entry, 1), args, subst, visiting, aliases, HashMap::new());
                        let eal = if ((entry.len() > 3) && (!((al_at(entry, 3)).is_none()))) {
                            al_at(entry, 3)
                        } else {
                            aliases
                        };
                        xao_or_has_non_nil_ctx_loop(cons(vec![al_at(entry, 2), bs, map_put(visiting, s, true), al_wrap((depth + 1)), eal], rem))
                    }
                } else {
                    true
                }
            } else {
                true
            }
        } else {
            true
        }
    }
}

/// Return true if a union member list contains at least one non-nil member after expanding aliases and generic substitutions.
// local
fn xao_or_has_non_nil_ctx_p(args: Val, subst: Val, visiting: Val, depth: i64, aliases: Val) -> bool {
    xao_or_has_non_nil_ctx_loop(xao_push_or_ctx_args(reverse(args), subst, visiting, depth, aliases, None))
}

/// Bind generic alias parameters to concrete arguments, validating `!e` slots as effect specs and queueing value slots for eager validation in the caller's scope.
// local
fn xao_bind_alias_subst_eff(aparams: Val, args: Val, epset: Val, caller_subst: Val, caller_vis: Val, caller_al: Val, depth: i64, acc: Val, stk: Val) -> Val {
    if (aparams.is_none() && args.is_none()) {
        vec![true, acc, stk]
    } else if (aparams.is_none() || args.is_none()) {
        vec![None, acc, stk]
    } else {
        let ap = head(aparams);
        let arg = head(args);
        if ((ap.len() > 0) && (al_at(ap, 0) == 33)) {
            if al_truthy(&(xao_valid_fn_eff_spec_ctx_p(arg, epset, caller_subst, depth))) {
                xao_bind_alias_subst_eff(tail(aparams), tail(args), epset, caller_subst, caller_vis, caller_al, depth, map_put(acc, ap, vec![arg, caller_subst, caller_vis, sym("eff"), caller_al]), stk)
            } else {
                vec![None, acc, stk]
            }
        } else {
            xao_bind_alias_subst_eff(tail(aparams), tail(args), epset, caller_subst, caller_vis, caller_al, depth, map_put(acc, ap, vec![arg, caller_subst, caller_vis, sym("val"), caller_al]), cons(vec![arg, true, caller_subst, caller_vis, al_wrap((depth + 1)), caller_al], stk))
        }
    }
}

/// Validate concrete arguments against a declared struct/data parameter list, checking `!e` slots as effect specs and queueing value slots.
// local
fn xao_push_nominal_args(aparams: Val, args: Val, epset: Val, subst: Val, visiting: Val, cur_al: Val, depth: i64, stk: Val) -> Val {
    if (aparams.is_none() && args.is_none()) {
        cons(true, stk)
    } else if (aparams.is_none() || args.is_none()) {
        cons(None, stk)
    } else {
        let ap = head(aparams);
        let arg = head(args);
        if ((ap.len() > 0) && (al_at(ap, 0) == 33)) {
            if al_truthy(&(xao_valid_fn_eff_spec_ctx_p(arg, epset, subst, depth))) {
                xao_push_nominal_args(tail(aparams), tail(args), epset, subst, visiting, cur_al, depth, stk)
            } else {
                cons(None, stk)
            }
        } else {
            xao_push_nominal_args(tail(aparams), tail(args), epset, subst, visiting, cur_al, depth, cons(vec![arg, true, subst, visiting, depth, cur_al], stk))
        }
    }
}

/// Bind generic alias parameters to their concrete argument expressions, capturing the caller's substitution map per arg.
pub fn xao_bind_alias_subst(aparams: Val, args: Val, caller_subst: Val, acc: Val) -> Val {
    let r = xao_bind_alias_subst_eff(aparams, args, None, caller_subst, HashMap::new(), None, 0, acc, None);
    cons(al_at(r, 0), al_at(r, 1))
}

/// Follow top-level `(type ...)` aliases (with cycle and depth guard) to test whether a type resolves to `list` or `(list T)`.
pub fn xao_expand_alias_for_list_loop(ty: Val, aliases: Val, visiting: Val, depth: i64) -> bool {
    if al_truthy(&(xao_list_type_p(ty))) {
        true
    } else if (aliases.is_none() || (depth >= 32)) {
        None
    } else if (symbolp(ty) && (!ty.is_none())) {
        let s = string_downcase(ty.to_string());
        if (visiting.contains_key(s) || (!aliases.contains_key(s))) {
            None
        } else {
            let entry = aliases.get(s);
            if (al_eq(al_at(entry, 0), sym("alias")) && (al_at(entry, 1)).is_none()) {
                let eal = if ((entry.len() > 3) && (!((al_at(entry, 3)).is_none()))) {
                    al_at(entry, 3)
                } else {
                    aliases
                };
                xao_expand_alias_for_list_loop(al_at(entry, 2), eal, map_put(visiting, s, true), al_wrap((depth + 1)))
            } else {
                None
            }
        }
    } else if (pairp(ty) && al_truthy(&(xao_proper_list_p(ty))) && symbolp(head(ty)) && (!head(ty).is_none())) {
        let s = string_downcase(head(ty).to_string());
        let argc = xao_proper_list_len(tail(ty));
        if (visiting.contains_key(s) || (!aliases.contains_key(s))) {
            None
        } else {
            let entry = aliases.get(s);
            if (al_eq(al_at(entry, 0), sym("alias")) && (argc == xao_proper_list_len(al_at(entry, 1)))) {
                let eal = if ((entry.len() > 3) && (!((al_at(entry, 3)).is_none()))) {
                    al_at(entry, 3)
                } else {
                    aliases
                };
                xao_expand_alias_for_list_loop(al_at(entry, 2), eal, map_put(visiting, s, true), al_wrap((depth + 1)))
            } else {
                None
            }
        }
    } else {
        None
    }
}

/// Return true when `ty` is directly a list type or expands via `aliases` to `list` or `(list T)`.
pub fn xao_expand_alias_for_list_p(ty: Val, aliases: Val) -> bool {
    xao_expand_alias_for_list_loop(ty, aliases, HashMap::new(), 0)
}

/// Return true if a lowercased name is reserved and cannot be redefined by `(type ...)`, `(struct ...)`, or `(data ...)`.
pub fn xao_reserved_type_alias_name_p(s: String) -> bool {
    al_or(
        xao_builtin_type_name_p(s),
        || al_or(
            xao_builtin_type_ctor_p(s),
            || if (s == "_") {
                true
            } else {
                if (s == "data") {
                    true
                } else {
                    if (s == "module") {
                        true
                    } else {
                        if (s == "import") {
                            true
                        } else {
                            if (s == "type") {
                                true
                            } else {
                                if (s == "record") {
                                    true
                                } else {
                                    if (s == "dyn") {
                                        true
                                    } else {
                                        (if (s == "pack-dyn") { true } else { xao_t15_space_name_p(s) })
                                    }
                                }
                            }
                        }
                    }
                }
            }
        )
    )
}

/// Explicit-stack validator checking well-formedness, arity, effect specs, length-indexed vectors, and declaration-aware expansion.
pub fn xao_type_expr_loop_eff_ctx(stk: Val, tpset: Val, epset: Val, allow_user: Val, aliases: Val) -> Val {
    if stk.is_none() {
        true
    } else {
        let item = head(stk);
        let expr = al_at(item, 0);
        let intarg = al_at(item, 1);
        let subst = al_at(item, 2);
        let visiting = al_at(item, 3);
        let depth = al_at(item, 4);
        let cur_al = (if ((item.len() > 5) && (!((al_at(item, 5)).is_none()))) { al_at(item, 5) } else { aliases });
        let rem = tail(stk);
        if al_truthy(&(xao_fl_form_p(expr))) {
            None
        } else if expr.is_none() {
            if (al_eq(intarg, sym("or")) ||
                al_eq(intarg, sym("or-nested")) ||
                al_eq(intarg, sym("uarg")) ||
                al_eq(intarg, sym("field"))) {
                xao_type_expr_loop_eff_ctx(rem, tpset, epset, allow_user, aliases)
            } else {
                None
            }
        } else if (symbolp(expr) && (!expr.is_none())) {
            xao_type_expr_sym_step(expr, intarg, subst, visiting, depth, cur_al, rem, tpset, epset, allow_user, aliases)
        } else if (pairp(expr) &&
            al_truthy(&(xao_proper_list_p(expr))) &&
            symbolp(head(expr)) &&
            (!head(expr).is_none())) {
            xao_type_expr_app_step(expr, intarg, subst, visiting, depth, cur_al, rem, tpset, epset, allow_user, aliases)
        } else {
            None
        }
    }
}

/// Validates one symbol type atom popped by xao-type-expr-loop-eff-ctx (substitution, effect var, builtin,
/// type param, alias or user type) and continues with the remaining stack, or returns nil.
pub fn xao_type_expr_sym_step(expr: Val, intarg: Val, subst: Val, visiting: Val, depth: Val, cur_al: Val, rem: Val, tpset: Val, epset: Val, allow_user: Val, aliases: Val) -> Val {
    let s = string_downcase(expr.to_string());
    if ((!subst.is_none()) && subst.contains_key(s)) {
        if (depth >= 32) {
            None
        } else {
            let bnd = subst.get(s);
            let bkind = al_at(bnd, 3);
            let eff_intarg = (if (al_eq(bkind, sym("val")) && al_eq(intarg, sym("uarg"))) { true } else { (if (al_eq(bkind, sym("eff")) && (!(al_eq(intarg, sym("uarg"))))) { sym("bad") } else { intarg }) });
            if al_eq(eff_intarg, sym("bad")) {
                None
            } else {
                xao_type_expr_loop_eff_ctx(cons(
                    vec![al_at(bnd, 0), eff_intarg, al_at(bnd, 1), al_at(bnd, 2), al_wrap((depth + 1)), al_at(bnd, 4)],
                    rem
                ), tpset, epset, allow_user, aliases)
            }
        }
    } else if ((s.len() >= 1) && (al_at(s, 0) == 33)) {
        if (intarg.is_none() &&
            (((s.len() > 1) &&
                    al_truthy(&(xao_type_fbip_base_p((&s[1..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))))) ||
                al_truthy(&(xao_t21a_bang_newtype_p(s, cur_al))))) {
            xao_type_expr_loop_eff_ctx(rem, tpset, epset, allow_user, aliases)
        } else if (al_eq(intarg, sym("uarg")) &&
            al_truthy(&(xao_valid_fn_eff_spec_ctx_p(expr, epset, subst, depth)))) {
            xao_type_expr_loop_eff_ctx(rem, tpset, epset, allow_user, aliases)
        } else {
            None
        }
    } else if (intarg.is_none() && ((s == "&vec") || al_truthy(&(xao_t21_bor_typed_vec_ctor_p(s))))) {
        xao_type_expr_loop_eff_ctx(rem, tpset, epset, allow_user, aliases)
    } else if al_truthy(&(xao_builtin_type_name_p(s))) {
        if ((s == "values") ||
            (s == "struct") ||
            (s == "t") ||
            (s == "nil") ||
            (s == "?") ||
            (s == "tuple") ||
            (s == "or")) {
            None
        } else {
            xao_type_expr_loop_eff_ctx(rem, tpset, epset, allow_user, aliases)
        }
    } else if ((!tpset.is_none()) && tpset.contains_key(s)) {
        xao_type_expr_loop_eff_ctx(rem, tpset, epset, allow_user, aliases)
    } else if ((!cur_al.is_none()) && cur_al.contains_key(s)) {
        let entry = cur_al.get(s);
        if (!((al_at(entry, 1)).is_none())) {
            None
        } else if al_eq(al_at(entry, 0), sym("alias")) {
            if ((depth >= 32) || visiting.contains_key(s)) {
                None
            } else {
                let eal = (if ((entry.len() > 3) && (!((al_at(entry, 3)).is_none()))) { al_at(entry, 3) } else { cur_al });
                xao_type_expr_loop_eff_ctx(cons(
                    vec![al_at(entry, 2), intarg, None, map_put(visiting, s, true), al_wrap((depth + 1)), eal],
                    rem
                ), tpset, epset, allow_user, aliases)
            }
        } else {
            xao_type_expr_loop_eff_ctx(rem, tpset, epset, allow_user, aliases)
        }
    } else if (al_truthy(&(allow_user)) &&
        (s.len() > 0) &&
        (!al_truthy(&(xao_str_has_slash(s)))) &&
        (!(s == "_")) &&
        (!(s == "record")) &&
        (!al_truthy(&(xao_t15_space_name_p(s)))) &&
        (!(s == "data")) &&
        (!(s == "module")) &&
        (!(s == "import")) &&
        (!(s == "type"))) {
        xao_type_expr_loop_eff_ctx(rem, tpset, epset, allow_user, aliases)
    } else {
        None
    }
}

/// Validates one applied type form popped by xao-type-expr-loop-eff-ctx (effect spec, container ctor, fn,
/// or alias/nominal/user application) and continues with its args pushed, or returns nil.
pub fn xao_type_expr_app_step(expr: Val, intarg: Val, subst: Val, visiting: Val, depth: Val, cur_al: Val, rem: Val, tpset: Val, epset: Val, allow_user: Val, aliases: Val) -> Val {
    let hd = head(expr);
    let s = string_downcase(hd.to_string());
    let args = tail(expr);
    let argc = xao_proper_list_len(args);
    if (al_eq(intarg, sym("uarg")) &&
        al_truthy(&(xao_sym_bang_p(hd))) &&
        (!(s == "!vec")) &&
        (!(s == "!map")) &&
        (!al_truthy(&(xao_uniq_typed_vec_ctor_p(s))))) {
        if al_truthy(&(xao_valid_fn_eff_spec_ctx_p(expr, epset, subst, depth))) {
            xao_type_expr_loop_eff_ctx(rem, tpset, epset, allow_user, aliases)
        } else {
            None
        }
    } else if (s == "quote") {
        if (al_truthy(&(xao_sym_lit_type_pos_p(intarg))) && al_truthy(&(xao_sym_lit_type_p(expr)))) {
            xao_type_expr_loop_eff_ctx(rem, tpset, epset, allow_user, aliases)
        } else {
            None
        }
    } else if (s == "dyn") {
        let payload = xao_t18b_dyn_types(args);
        if (!(al_eq(payload, sym("bad")))) {
            xao_type_expr_loop_eff_ctx(xao_push_targs_ctx_al(payload, sym("field"), subst, visiting, depth, cur_al, rem), tpset, epset, allow_user, aliases)
        } else {
            None
        }
    } else if al_truthy(&(xao_t15_rec_head_p(hd))) {
        let fts = xao_t15_rec_app_fields(expr, intarg, tpset);
        if al_eq(fts, sym("bad")) {
            None
        } else {
            xao_type_expr_loop_eff_ctx(xao_push_targs_ctx_al(reverse(fts), sym("field"), subst, visiting, depth, cur_al, rem), tpset, epset, allow_user, aliases)
        }
    } else if (al_truthy(&(xao_refine_type_pos_p(intarg))) &&
        al_truthy(&(xao_builtin_type_ctor_p(s))) &&
        al_truthy(&(xao_refine_type_form_p(expr, cur_al, visiting))) &&
        al_truthy(&(xao_refine_preds_strict_p(tail(tail(expr)))))) {
        xao_type_expr_loop_eff_ctx(cons(vec![hd, intarg, subst, visiting, depth, cur_al], rem), tpset, epset, allow_user, aliases)
    } else if ((s == "!vec") || (s == "&vec")) {
        if (intarg.is_none() && (argc == 1)) {
            xao_type_expr_loop_eff_ctx(xao_push_targs_ctx_al(reverse(args), true, subst, visiting, depth, cur_al, rem), tpset, epset, allow_user, aliases)
        } else if (intarg.is_none() &&
            (argc == 2) &&
            al_truthy(&(xao_vec_len_ctx_p(head(tail(args)), tpset, subst, 0))) &&
            (!(al_truthy(&(xao_vec_elem_len_clash_p(head(args), head(tail(args)))))))) {
            xao_type_expr_loop_eff_ctx(cons(vec![head(args), true, subst, visiting, depth, cur_al], rem), tpset, epset, allow_user, aliases)
        } else {
            None
        }
    } else if (s == "!map") {
        if (intarg.is_none() && (argc == 2)) {
            xao_type_expr_loop_eff_ctx(xao_push_targs_ctx_al(reverse(args), true, subst, visiting, depth, cur_al, rem), tpset, epset, allow_user, aliases)
        } else {
            None
        }
    } else if (al_truthy(&(xao_uniq_typed_vec_ctor_p(s))) || al_truthy(&(xao_t21_bor_typed_vec_ctor_p(s)))) {
        if (intarg.is_none() &&
            (argc == 1) &&
            al_truthy(&(xao_vec_len_ctx_p(head(args), tpset, subst, 0)))) {
            xao_type_expr_loop_eff_ctx(rem, tpset, epset, allow_user, aliases)
        } else {
            None
        }
    } else if (s == "vec") {
        if (argc == 1) {
            xao_type_expr_loop_eff_ctx(xao_push_targs_ctx_al(reverse(args), true, subst, visiting, depth, cur_al, rem), tpset, epset, allow_user, aliases)
        } else if ((argc == 2) &&
            al_truthy(&(xao_vec_len_ctx_p(head(tail(args)), tpset, subst, 0))) &&
            al_truthy(&(xao_vec_len_pos_ok_p(head(tail(args)), intarg))) &&
            (!(al_truthy(&(xao_vec_elem_len_clash_p(head(args), head(tail(args)))))))) {
            xao_type_expr_loop_eff_ctx(cons(vec![head(args), true, subst, visiting, depth, cur_al], rem), tpset, epset, allow_user, aliases)
        } else {
            None
        }
    } else if al_truthy(&(xao_typed_vec_ctor_p(s))) {
        if ((argc == 1) &&
            al_truthy(&(xao_vec_len_ctx_p(head(args), tpset, subst, 0))) &&
            al_truthy(&(xao_vec_len_pos_ok_p(head(args), intarg)))) {
            xao_type_expr_loop_eff_ctx(rem, tpset, epset, allow_user, aliases)
        } else {
            None
        }
    } else if ((s == "list") || (s == "pvec") || (s == "?") || (s == "future") || (s == "pid")) {
        if (argc == 1) {
            xao_type_expr_loop_eff_ctx(xao_push_targs_ctx_al(reverse(args), (if ((s == "?") && intarg.is_none()) { sym("opt") } else { true }), subst, visiting, depth, cur_al, rem), tpset, epset, allow_user, aliases)
        } else {
            None
        }
    } else if (s == "or") {
        if ((argc >= 2) &&
            ((argc <= 512) || (!(al_truthy(&(xao_union_has_sym_lit_p(args, 0)))))) &&
            (!al_truthy(&(xao_or_dup_sym_lit_p(args)))) &&
            (!al_truthy(&(xao_union_nested_sym_p(args)))) &&
            al_truthy(&(xao_or_has_non_nil_ctx_p(args, subst, visiting, depth, cur_al)))) {
            xao_type_expr_loop_eff_ctx(xao_push_targs_ctx_al(reverse(args), (if al_truthy(&(xao_sym_lit_type_pos_p(intarg))) { sym("or") } else { sym("or-nested") }), subst, visiting, depth, cur_al, rem), tpset, epset, allow_user, aliases)
        } else {
            None
        }
    } else if ((s == "map") || (s == "pair")) {
        if (argc == 2) {
            xao_type_expr_loop_eff_ctx(xao_push_targs_ctx_al(reverse(args), true, subst, visiting, depth, cur_al, rem), tpset, epset, allow_user, aliases)
        } else {
            None
        }
    } else if (s == "values") {
        if (intarg.is_none() && (argc >= 1)) {
            xao_type_expr_loop_eff_ctx(xao_push_targs_ctx_al(reverse(args), true, subst, visiting, depth, cur_al, rem), tpset, epset, allow_user, aliases)
        } else {
            None
        }
    } else if (s == "tuple") {
        if (argc >= 1) {
            xao_type_expr_loop_eff_ctx(xao_push_targs_ctx_al(reverse(args), true, subst, visiting, depth, cur_al, rem), tpset, epset, allow_user, aliases)
        } else {
            None
        }
    } else if (s == "struct") {
        if ((argc == 1) &&
            symbolp(head(args)) &&
            (!head(args).is_none()) &&
            (head(args).to_string().len() > 0) &&
            (!al_truthy(&(xao_sym_bang_p(head(args)))))) {
            xao_type_expr_loop_eff_ctx(rem, tpset, epset, allow_user, aliases)
        } else {
            None
        }
    } else if (s == "fn") {
        if ((argc == 2) && al_truthy(&(xao_proper_list_p(head(args))))) {
            xao_type_expr_loop_eff_ctx(xao_push_targs_ctx_al(reverse(head(args)), (if intarg.is_none() { sym("fn") } else { true }), subst, visiting, depth, cur_al, cons(
                vec![
                    head(tail(args)),
                    (if intarg.is_none() { sym("fn") } else { true }),
                    subst,
                    visiting,
                    depth,
                    cur_al
                ],
                rem
            )), tpset, epset, allow_user, aliases)
        } else if ((argc == 3) &&
            al_truthy(&(xao_proper_list_p(head(args)))) &&
            al_truthy(&(xao_valid_fn_eff_spec_ctx_p(nth(2, args), epset, subst, depth)))) {
            xao_type_expr_loop_eff_ctx(xao_push_targs_ctx_al(reverse(head(args)), (if intarg.is_none() { sym("fn") } else { true }), subst, visiting, depth, cur_al, cons(
                vec![
                    head(tail(args)),
                    (if intarg.is_none() { sym("fn") } else { true }),
                    subst,
                    visiting,
                    depth,
                    cur_al
                ],
                rem
            )), tpset, epset, allow_user, aliases)
        } else {
            None
        }
    } else if (al_truthy(&(xao_refine_type_pos_p(intarg))) &&
        al_truthy(&(xao_refine_type_form_p(expr, cur_al, visiting))) &&
        (!(al_truthy(&(xao_decl_generic_head_p(s, cur_al))))) &&
        al_truthy(&(xao_refine_head_ok_p(s, tpset, cur_al)))) {
        xao_type_expr_loop_eff_ctx(cons(vec![hd, intarg, subst, visiting, depth, cur_al], rem), tpset, epset, allow_user, aliases)
    } else if ((!cur_al.is_none()) && cur_al.contains_key(s)) {
        let entry = cur_al.get(s);
        let aparams = al_at(entry, 1);
        if aparams.is_none() {
            None
        } else if al_eq(al_at(entry, 0), sym("alias")) {
            if ((depth >= 32) || visiting.contains_key(s)) {
                None
            } else {
                let bs = xao_bind_alias_subst_eff(aparams, args, epset, subst, visiting, cur_al, depth, HashMap::new(), rem);
                if (al_at(bs, 0)).is_none() {
                    None
                } else {
                    let eal = (if ((entry.len() > 3) && (!((al_at(entry, 3)).is_none()))) { al_at(entry, 3) } else { cur_al });
                    xao_type_expr_loop_eff_ctx(cons(
                        vec![al_at(entry, 2), intarg, al_at(bs, 1), map_put(visiting, s, true), al_wrap((depth + 1)), eal],
                        al_at(bs, 2)
                    ), tpset, epset, allow_user, aliases)
                }
            }
        } else {
            let nr = xao_push_nominal_args(aparams, args, epset, subst, visiting, cur_al, depth, rem);
            if head(nr).is_none() {
                None
            } else {
                xao_type_expr_loop_eff_ctx(tail(nr), tpset, epset, allow_user, aliases)
            }
        }
    } else if (al_truthy(&(allow_user)) &&
        (argc >= 1) &&
        (s.len() > 0) &&
        (!al_truthy(&(xao_str_has_slash(s)))) &&
        (!(al_at(s, 0) == 33)) &&
        (!al_truthy(&(xao_t15_space_name_p(s)))) &&
        (!al_truthy(&(xao_builtin_type_name_p(s)))) &&
        (!(s == "_")) &&
        (!(s == "data")) &&
        (!(s == "module")) &&
        (!(s == "import")) &&
        (!(s == "type")) &&
        (!al_truthy(&(xao_ret_pred_head_p(expr)))) &&
        (!al_truthy(&(xao_pure_op_p(hd)))) &&
        (!al_truthy(&(xao_special_opaque_head_p(hd)))) &&
        (!al_truthy(&(xao_defun_head_p(hd)))) &&
        (!(al_eq(hd, sym("if"))))) {
        xao_type_expr_loop_eff_ctx(xao_push_targs_ctx_al(reverse(args), sym("uarg"), subst, visiting, depth, cur_al, rem), tpset, epset, allow_user, aliases)
    } else {
        None
    }
}

/// Explicit-stack validator checking syntactic well-formedness, arity, and effect specs of surface type expressions (accepting bare `epset`, `(epset . aliases)`, or full `tctx`).
pub fn xao_type_expr_loop_eff(stk: Val, tpset: Val, tctx: Val, allow_user: Val) -> Val {
    let eff_tpset = (if tpset.is_none() { xao_tctx_tpset(tctx) } else { tpset });
    xao_type_expr_loop_eff_ctx(xao_lift_targs_stk(stk, None), eff_tpset, xao_tctx_epset(tctx), allow_user, xao_tctx_aliases(tctx))
}

/// Explicit-stack validator checking syntactic well-formedness and arity of surface type expressions without effect vars.
pub fn xao_type_expr_loop(stk: Val, tpset: Val, allow_user: Val) -> Val {
    xao_type_expr_loop_eff(stk, tpset, None, allow_user)
}

/// Check whether an expression is a well-formed surface type within type-parameter scope `tpset` and effect/alias context `tctx`.
pub fn xao_type_expr_p_with_eff(expr: Val, tpset: Val, tctx: Val, allow_user: Val) -> Val {
    xao_type_expr_loop_eff(vec![cons(expr, None)], tpset, tctx, allow_user)
}

/// Check whether an expression is a well-formed built-in/parameterized type within type-parameter scope `tpset`.
pub fn xao_type_expr_p_with(expr: Val, tpset: Val, allow_user: Val) -> Val {
    xao_type_expr_loop_eff(vec![cons(expr, None)], tpset, None, allow_user)
}

/// Split a list of lowercased header parameter strings into `(tpset . epset)` string sets.
// local
fn xao_split_param_sets_loop(ps: Val, tpset: Val, epset: Val) -> Val {
    if ps.is_none() {
        cons(tpset, epset)
    } else {
        let p = head(ps);
        if ((p.len() > 0) && (al_at(p, 0) == 33)) {
            xao_split_param_sets_loop(tail(ps), tpset, map_put(epset, p, true))
        } else {
            xao_split_param_sets_loop(tail(ps), map_put(tpset, p, true), epset)
        }
    }
}

/// Extract struct field specs while recognizing declared type aliases and nominal types in single-field forms.
// local
fn xao_extract_struct_fields_with_aliases(r2: Val, tpset: XaoStrSet, aliases: Val) -> Val {
    if r2.is_none() {
        None
    } else if (tail(r2).is_none() && head(r2).is_none()) {
        None
    } else if (tail(r2).is_none() && pairp(head(r2))) {
        let f0 = head(r2);
        if pairp(head(f0)) {
            f0
        } else if (al_truthy(&(xao_list_len_eq(f0, 2))) &&
            (al_truthy(&(xao_known_field_type_p(head(tail(f0))))) ||
                (symbolp(head(tail(f0))) &&
                    al_truthy(&({
                        let low = string_downcase(head(tail(f0)).to_string());
                        (tpset.contains_key(low) || ((!aliases.is_none()) && aliases.contains_key(low)))
                    }))))) {
            r2
        } else {
            f0
        }
    } else {
        r2
    }
}

/// Validate every field spec in a struct or ADT variant under `(tpset, epset)` and `aliases`, rejecting duplicates and unique fields.
// local
fn xao_validate_field_specs_loop(fields: Val, tpset: Val, epset: Val, aliases: Val, seen: Val) -> bool {
    if fields.is_none() {
        true
    } else if (!pairp(fields)) {
        None
    } else {
        let sp = head(fields);
        if al_truthy(&(xao_non_nil_sym_p(sp))) {
            let fnm = string_downcase(sp.to_string());
            if ((fnm.len() == 0) || seen.contains_key(fnm)) {
                None
            } else {
                xao_validate_field_specs_loop(tail(fields), tpset, epset, aliases, map_put(seen, fnm, true))
            }
        } else if (pairp(sp) && al_truthy(&(xao_list_len_eq(sp, 2))) && al_truthy(&(xao_non_nil_sym_p(head(sp))))) {
            let fnm = string_downcase(head(sp).to_string());
            if ((fnm.len() == 0) || seen.contains_key(fnm)) {
                None
            } else if al_truthy(&(xao_type_expr_loop_eff_ctx(vec![vec![head(tail(sp)), sym("field"), None, HashMap::new(), 0, None]], tpset, epset, true, aliases))) {
                xao_validate_field_specs_loop(tail(fields), tpset, epset, aliases, map_put(seen, fnm, true))
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Validate every variant and its field type annotations in a `(data ...)` declaration, rejecting reserved, duplicate, or >64 variants.
// local
fn xao_validate_data_variants_loop(vs: Val, tpset: Val, epset: Val, aliases: Val, seen_vars: Val, idx: i64) -> Val {
    if vs.is_none() {
        cons(true, seen_vars)
    } else if ((!pairp(vs)) || (idx >= 64)) {
        cons(None, seen_vars)
    } else {
        let v = head(vs);
        if al_truthy(&(xao_non_nil_sym_p(v))) {
            let vname = string_downcase(v.to_string());
            if ((vname.len() == 0) ||
                (vname == "nil") ||
                (vname == "t") ||
                (vname == "_") ||
                seen_vars.contains_key(vname)) {
                cons(None, seen_vars)
            } else {
                xao_validate_data_variants_loop(tail(vs), tpset, epset, aliases, map_put(seen_vars, vname, true), al_wrap((idx + 1)))
            }
        } else if (pairp(v) && al_truthy(&(xao_proper_list_p(v))) && al_truthy(&(xao_non_nil_sym_p(head(v))))) {
            let vname = string_downcase(head(v).to_string());
            if ((vname.len() == 0) ||
                (vname == "nil") ||
                (vname == "t") ||
                (vname == "_") ||
                seen_vars.contains_key(vname)) {
                cons(None, seen_vars)
            } else if al_truthy(&(xao_validate_field_specs_loop(tail(v), tpset, epset, aliases, HashMap::new()))) {
                xao_validate_data_variants_loop(tail(vs), tpset, epset, aliases, map_put(seen_vars, vname, true), al_wrap((idx + 1)))
            } else {
                cons(None, seen_vars)
            }
        } else {
            cons(None, seen_vars)
        }
    }
}

/// Collect local `(type ...)`, `(struct ...)`, `(defstruct ...)`, and `(data ...)` declarations in one scope, rejecting duplicate names per scope.
// local
fn xao_collect_type_decls_loop(forms: Val, aliases: Val, decls: Val, seen: Val) -> Val {
    if forms.is_none() {
        vec![true, aliases, reverse(decls), seen]
    } else {
        let f = head(forms);
        if (pairp(f) && symbolp(head(f))) {
            let hd = head(f);
            if al_eq(hd, sym("type")) {
                if (!(al_truthy(&(xao_proper_list_p(f))) &&
                    al_truthy(&(xao_list_len_eq(f, 3))) &&
                    al_truthy(&(xao_type_hdr_valid_p(head(tail(f))))))) {
                    vec![None, aliases, None, seen]
                } else {
                    let hdr = head(tail(f));
                    let name = string_downcase(xao_type_hdr_name(hdr).to_string());
                    let aps = xao_lower_syms_loop(xao_type_hdr_params(hdr), None);
                    let ent = vec![sym("alias"), aps, nth(2, f)];
                    if (al_truthy(&(xao_reserved_type_alias_name_p(name))) ||
                        al_truthy(&(xao_str_has_slash(name))) ||
                        seen.contains_key(name)) {
                        vec![None, aliases, None, seen]
                    } else {
                        xao_collect_type_decls_loop(tail(forms), map_put(aliases, name, ent), cons(cons(name, ent), decls), map_put(seen, name, true))
                    }
                }
            } else if (al_eq(hd, sym("struct")) || al_eq(hd, sym("defstruct"))) {
                if (!(al_truthy(&(xao_proper_list_p(f))) &&
                    (xao_proper_list_len(f) >= 2) &&
                    al_truthy(&(xao_type_hdr_valid_p(head(tail(f))))))) {
                    vec![None, aliases, None, seen]
                } else {
                    let hdr = head(tail(f));
                    let name = string_downcase(xao_type_hdr_name(hdr).to_string());
                    let aps = xao_lower_syms_loop(xao_type_hdr_params(hdr), None);
                    let ent = vec![sym("nominal"), aps, tail(tail(f)), sym("struct")];
                    if (al_truthy(&(xao_reserved_type_alias_name_p(name))) ||
                        al_truthy(&(xao_str_has_slash(name))) ||
                        seen.contains_key(name)) {
                        vec![None, aliases, None, seen]
                    } else {
                        xao_collect_type_decls_loop(tail(forms), map_put(aliases, name, ent), cons(cons(name, ent), decls), map_put(seen, name, true))
                    }
                }
            } else if al_eq(hd, sym("newtype")) {
                let nr = xao_t21a_collect_entry(f, seen);
                if (al_at(nr, 0)).is_none() {
                    vec![None, aliases, None, seen]
                } else {
                    let nm = al_at(nr, 1);
                    let ent = al_at(nr, 2);
                    xao_collect_type_decls_loop(tail(forms), map_put(aliases, nm, ent), cons(cons(nm, ent), decls), map_put(seen, nm, true))
                }
            } else if al_eq(hd, sym("data")) {
                if (!(al_truthy(&(xao_proper_list_p(f))) &&
                    (xao_proper_list_len(f) >= 2) &&
                    al_truthy(&(xao_type_hdr_valid_p(head(tail(f))))))) {
                    vec![None, aliases, None, seen]
                } else {
                    let hdr = head(tail(f));
                    let name = string_downcase(xao_type_hdr_name(hdr).to_string());
                    let aps = xao_lower_syms_loop(xao_type_hdr_params(hdr), None);
                    let ent = vec![sym("nominal"), aps, tail(tail(f)), sym("data")];
                    if (al_truthy(&(xao_reserved_type_alias_name_p(name))) ||
                        al_truthy(&(xao_str_has_slash(name))) ||
                        seen.contains_key(name)) {
                        vec![None, aliases, None, seen]
                    } else {
                        xao_collect_type_decls_loop(tail(forms), map_put(aliases, name, ent), cons(cons(name, ent), decls), map_put(seen, name, true))
                    }
                }
            } else {
                xao_collect_type_decls_loop(tail(forms), aliases, decls, seen)
            }
        } else {
            xao_collect_type_decls_loop(tail(forms), aliases, decls, seen)
        }
    }
}

/// Collect top-level `(type ...)`, `(struct ...)`, `(defstruct ...)`, and `(data ...)` declarations into a declaration map.
pub fn xao_collect_type_aliases_loop(forms: Val, aliases: Val) -> Val {
    let r = xao_collect_type_decls_loop(forms, aliases, None, HashMap::new());
    cons(al_at(r, 0), al_at(r, 1))
}

/// Build a lowercased string set from a list of lowercased type-parameter names.
pub fn xao_str_list_to_set(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xao_str_list_to_set(tail(xs), map_put(acc, head(xs), true))
    }
}

/// Validate every collected `(type ...)`, `(struct ...)`, `(defstruct ...)`, and `(data ...)` body under its own `(tpset, epset)` and per-scope variant tracking.
// local
fn xao_validate_type_decls_loop(decls: Val, aliases: Val, seen_vars: Val) -> bool {
    if decls.is_none() {
        true
    } else {
        let d = head(decls);
        let k = head(d);
        let entry = tail(d);
        let psets = xao_split_param_sets_loop(al_at(entry, 1), HashMap::new(), HashMap::new());
        let tpset = head(psets);
        let epset = tail(psets);
        if al_eq(al_at(entry, 0), sym("alias")) {
            if al_truthy(&(xao_type_expr_loop_eff_ctx(vec![vec![al_at(entry, 2), None, None, map_put(HashMap::new(), k, true), 0, None]], tpset, epset, true, aliases))) {
                xao_validate_type_decls_loop(tail(decls), aliases, seen_vars)
            } else {
                None
            }
        } else if al_eq(al_at(entry, 3), sym("newtype")) {
            if al_truthy(&(xao_t21a_validate_base(al_at(entry, 2), tpset, epset, aliases))) {
                xao_validate_type_decls_loop(tail(decls), aliases, seen_vars)
            } else {
                None
            }
        } else if al_eq(al_at(entry, 3), sym("struct")) {
            let fields = xao_extract_struct_fields_with_aliases(al_at(entry, 2), tpset, aliases);
            if al_truthy(&(xao_validate_field_specs_loop(fields, tpset, epset, aliases, HashMap::new()))) {
                xao_validate_type_decls_loop(tail(decls), aliases, seen_vars)
            } else {
                None
            }
        } else {
            let vr = xao_validate_data_variants_loop(al_at(entry, 2), tpset, epset, aliases, seen_vars, 0);
            if al_truthy(&(head(vr))) {
                xao_validate_type_decls_loop(tail(decls), aliases, tail(vr))
            } else {
                None
            }
        }
    }
}

/// Validate every collected declaration entry in `aliases` by key list.
pub fn xao_validate_type_aliases_loop(ks: Val, aliases: Val) -> bool {
    if ks.is_none() {
        true
    } else {
        let k = head(ks);
        let entry = aliases.get(k);
        if al_truthy(&(xao_validate_type_decls_loop(vec![cons(k, entry)], aliases, HashMap::new()))) {
            xao_validate_type_aliases_loop(tail(ks), aliases)
        } else {
            None
        }
    }
}

/// Project one module's validated local type declarations onto its export set, capturing local alias scope on exported aliases.
// local
fn xao_project_exported_tdecls_loop(ks: Val, al: Val, has_exp: Val, exp_map: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let k = head(ks);
        let ok = (has_exp.is_none() || exp_map.contains_key(string_to_symbol(k)));
        if (!al_truthy(&(ok))) {
            xao_project_exported_tdecls_loop(tail(ks), al, has_exp, exp_map, acc)
        } else {
            let ent = al.get(k);
            let e2 = (if al_eq(al_at(ent, 0), sym("alias")) { vec![sym("alias"), al_at(ent, 1), al_at(ent, 2), al] } else { (if al_eq(al_at(ent, 0), sym("nominal")) { vec![sym("nominal"), al_at(ent, 1), al_at(ent, 2), al_at(ent, 3), al] } else { ent }) });
            xao_project_exported_tdecls_loop(tail(ks), al, has_exp, exp_map, map_put(acc, k, e2))
        }
    }
}

/// Insert qualified `pfx/tname` entries for every exported type declaration in `tmap` into `aliases`.
// local
fn xao_put_prefixed_tdecls_loop(ks: Val, tmap: Val, pfx: String, aliases: Val) -> Val {
    if ks.is_none() {
        aliases
    } else {
        let k = head(ks);
        xao_put_prefixed_tdecls_loop(tail(ks), tmap, pfx, map_put(aliases, concat(pfx, "/", k), tmap.get(k)))
    }
}

/// Insert unqualified entries for every exported type declaration in `tmap` into `aliases`.
// local
fn xao_put_unqual_tdecls_loop(ks: Val, tmap: Val, aliases: Val) -> Val {
    if ks.is_none() {
        aliases
    } else {
        let k = head(ks);
        xao_put_unqual_tdecls_loop(tail(ks), tmap, map_put(aliases, k, tmap.get(k)))
    }
}

/// Insert unqualified entries only for names listed in an `(import M :only (...))` list.
// local
fn xao_put_only_tdecls_loop(xs: Val, tmap: Val, aliases: Val) -> Val {
    if xs.is_none() {
        aliases
    } else if symbolp(head(xs)) {
        let k = string_downcase(head(xs).to_string());
        if tmap.contains_key(k) {
            xao_put_only_tdecls_loop(tail(xs), tmap, map_put(aliases, k, tmap.get(k)))
        } else {
            xao_put_only_tdecls_loop(tail(xs), tmap, aliases)
        }
    } else {
        xao_put_only_tdecls_loop(tail(xs), tmap, aliases)
    }
}

/// Register qualified `mname/tname` entries for all modules present in `mod-tdecls`.
// local
fn xao_seed_mod_qualified_tdecls_loop(mks: Val, mod_tdecls: Val, aliases: Val) -> Val {
    if mks.is_none() {
        aliases
    } else {
        let mn = head(mks);
        let tm = mod_tdecls.get(mn);
        xao_seed_mod_qualified_tdecls_loop(tail(mks), mod_tdecls, xao_put_prefixed_tdecls_loop(map_keys(tm), tm, mn, aliases))
    }
}

/// Apply all `(import ...)` forms in `forms` against `mod-tdecls` to bring imported type declarations into `aliases`.
// local
fn xao_apply_imports_tdecls_loop(forms: Val, mod_tdecls: Val, aliases: Val) -> Val {
    if forms.is_none() {
        aliases
    } else {
        let f = head(forms);
        if (pairp(f) && al_eq(head(f), sym("import")) && pairp(tail(f)) && symbolp(head(tail(f)))) {
            let mname = string_downcase(head(tail(f)).to_string());
            let opts = if al_truthy(&(xao_proper_list_p(tail(tail(f))))) {
                xao_parse_import_opts_strict(tail(tail(f)), None, None, None)
            } else {
                vec![None, None, None, None]
            };
            let opts_ok = al_at(opts, 0);
            let alias = al_at(opts, 1);
            let has_only = al_at(opts, 2);
            let only_list = al_at(opts, 3);
            if (opts_ok.is_none() || mod_tdecls.is_none() || (!mod_tdecls.contains_key(mname))) {
                xao_apply_imports_tdecls_loop(tail(forms), mod_tdecls, aliases)
            } else {
                let tm = mod_tdecls.get(mname);
                let ks = map_keys(tm);
                let al1 = (if (!alias.is_none()) { xao_put_prefixed_tdecls_loop(ks, tm, alias, aliases) } else { (if al_truthy(&(has_only)) { xao_put_only_tdecls_loop(only_list, tm, aliases) } else { xao_put_unqual_tdecls_loop(ks, tm, aliases) }) });
                xao_apply_imports_tdecls_loop(tail(forms), mod_tdecls, al1)
            }
        } else {
            xao_apply_imports_tdecls_loop(tail(forms), mod_tdecls, aliases)
        }
    }
}

/// Collect and validate exported type declarations for every in-file `(module M ...)` form into `mod-tdecls`.
// local
fn xao_collect_in_file_mod_tdecls_loop(forms: Val, base_aliases: Val, mod_tdecls: Val) -> Val {
    if forms.is_none() {
        cons(true, mod_tdecls)
    } else {
        let f = head(forms);
        if (pairp(f) &&
            al_eq(head(f), sym("module")) &&
            (xao_proper_list_len(f) >= 2) &&
            symbolp(head(tail(f)))) {
            let mname = string_downcase(head(tail(f)).to_string());
            let mbody = tail(tail(f));
            let mr = xao_collect_and_validate_aliases_with(mbody, base_aliases, mod_tdecls);
            if (al_at(mr, 0)).is_none() {
                cons(None, mod_tdecls)
            } else {
                let mal = al_at(mr, 1);
                let mseen = al_at(mr, 3);
                let er = xao_collect_mod_body_exps(mbody, HashMap::new(), None);
                let exptm = xao_project_exported_tdecls_loop(map_keys(mseen), mal, head(er), tail(er), HashMap::new());
                xao_collect_in_file_mod_tdecls_loop(tail(forms), base_aliases, map_put(mod_tdecls, mname, exptm))
            }
        } else {
            xao_collect_in_file_mod_tdecls_loop(tail(forms), base_aliases, mod_tdecls)
        }
    }
}

/// Collect and validate all `(type ...)`, `(struct ...)`, `(defstruct ...)`, `(data ...)`, and module-exported declarations over `base-aliases` and `mod-tdecls`,
/// with every Wave-T15 associated type name registered first so projections taint.
// local
fn xao_collect_and_validate_aliases_with(forms: Val, base_aliases: Val, mod_tdecls: Val) -> Val {
    let base_al = xao_t15_reg_assoc(forms, "", (if base_aliases.is_none() { HashMap::new() } else { base_aliases }));
    let mt0 = (if mod_tdecls.is_none() { HashMap::new() } else { mod_tdecls });
    let mr = xao_collect_in_file_mod_tdecls_loop(forms, base_al, mt0);
    if head(mr).is_none() {
        vec![None, base_al, mt0, HashMap::new()]
    } else {
        let mt1 = tail(mr);
        let al0 = xao_seed_mod_qualified_tdecls_loop(map_keys(mt1), mt1, base_al);
        let al1 = xao_apply_imports_tdecls_loop(forms, mt1, al0);
        let r = xao_collect_type_decls_loop(forms, al1, None, HashMap::new());
        if (al_at(r, 0)).is_none() {
            vec![None, al_at(r, 1), mt1, al_at(r, 3)]
        } else {
            let al2 = al_at(r, 1);
            let decls = al_at(r, 2);
            let seen = al_at(r, 3);
            if al_truthy(&(xao_validate_type_decls_loop(decls, al2, HashMap::new()))) {
                vec![true, al2, mt1, seen]
            } else {
                vec![None, al2, mt1, seen]
            }
        }
    }
}

/// Collect and validate all `(type ...)`, `(struct ...)`, `(defstruct ...)`, and `(data ...)` declarations in `forms` over `base-aliases`, returning `(ok-p . aliases)`.
pub fn xao_collect_and_validate_aliases(forms: Val, base_aliases: Val) -> Val {
    let r = xao_collect_and_validate_aliases_with(forms, base_aliases, HashMap::new());
    cons(al_at(r, 0), al_at(r, 1))
}

/// Explicit-stack walk checking whether an expression contains an unquoted reference to `result` (excluding `(Result T ...)` ADT type heads under `tpset`/`epset`).
// local
fn xao_ret_mentions_result_loop_with(stk: Val, tpset: Val, epset: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let expr = head(stk);
        let rem = tail(stk);
        if (symbolp(expr) && (!expr.is_none())) {
            if (string_downcase(expr.to_string()) == "result") {
                true
            } else {
                xao_ret_mentions_result_loop_with(rem, tpset, epset)
            }
        } else if pairp(expr) {
            let hd = head(expr);
            if (symbolp(hd) &&
                (!hd.is_none()) &&
                al_truthy(&({
                    let hs = string_downcase(hd.to_string());
                    ((hs == "quote") || ((hs == "__xa_vec_lit") || (hs == "%f64")))
                }))) {
                xao_ret_mentions_result_loop_with(rem, tpset, epset)
            } else if (symbolp(hd) &&
                (!hd.is_none()) &&
                (string_downcase(hd.to_string()) == "result") &&
                pairp(tail(expr)) &&
                al_truthy(&(xao_proper_list_p(tail(expr)))) &&
                al_truthy(&(xao_type_expr_loop_eff(xao_push_targs_tag(reverse(tail(expr)), true, None), tpset, epset, true)))) {
                xao_ret_mentions_result_loop_with(cons(tail(expr), rem), tpset, epset)
            } else {
                xao_ret_mentions_result_loop_with(cons(head(expr), cons(tail(expr), rem)), tpset, epset)
            }
        } else {
            xao_ret_mentions_result_loop_with(rem, tpset, epset)
        }
    }
}

/// Explicit-stack walk checking whether an expression contains an unquoted reference to `result` (excluding `(Result T ...)` ADT type heads).
pub fn xao_ret_mentions_result_loop(stk: Val) -> Val {
    xao_ret_mentions_result_loop_with(stk, None, None)
}

/// Return true when a return-annotation subform mentions `result` unquoted under `tpset`/`epset` (indicating a refinement predicate).
// local
fn xao_ret_mentions_result_with_p(expr: Val, tpset: Val, epset: Val) -> Val {
    xao_ret_mentions_result_loop_with(vec![expr], tpset, epset)
}

/// Return true when a return-annotation subform mentions `result` unquoted (indicating a refinement predicate).
pub fn xao_ret_mentions_result_p(expr: Val) -> Val {
    xao_ret_mentions_result_loop_with(vec![expr], None, None)
}

/// Recognize known refinement predicate heads to distinguish refinements from nested parameterized types.
pub fn xao_ret_pred_head_p(p0: Val) -> Val {
    if pairp(p0) {
        if symbolp(head(p0)) {
            if (!head(p0).is_none()) {
                {
                    let s = string_downcase(head(p0).to_string());
                    (
                        (s == "=") ||
                        (
                            (s == "<") ||
                            (
                                (s == ">") ||
                                (
                                    (s == "<=") ||
                                    (
                                        (s == ">=") ||
                                        (
                                            (s == "fx=") ||
                                            (
                                                (s == "fx<") ||
                                                (
                                                    (s == "fx>") ||
                                                    (
                                                        (s == "fx<=") ||
                                                        (
                                                            (s == "fx>=") ||
                                                            (
                                                                (s == "f64=") ||
                                                                (
                                                                    (s == "f64<") ||
                                                                    (
                                                                        (s == "f64>") ||
                                                                        (
                                                                            (s == "and") ||
                                                                            (
                                                                                (s == "or") ||
                                                                                (
                                                                                    (s == "not") ||
                                                                                    (
                                                                                        (s == "eq") ||
                                                                                        (
                                                                                            (s == "equal") ||
                                                                                            (
                                                                                                (s == "null") ||
                                                                                                (
                                                                                                    (s == "pairp") ||
                                                                                                    (
                                                                                                        (s == "vecp") ||
                                                                                                        (
                                                                                                            (s == "pvecp") ||
                                                                                                            (
                                                                                                                (s == "mapp") ||
                                                                                                                (
                                                                                                                    (s == "pidp") ||
                                                                                                                    (
                                                                                                                        (s == "futurep") ||
                                                                                                                        ((s == "numberp") || ((s == "stringp") || ((s == "symbolp") || (s == "->>"))))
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

/// Tail-recursive check whether an `(or ...)` form contains an expression/predicate branch (including nested call arguments or defined functions in `val-env`) rather than type arguments.
pub fn xao_or_looks_like_pred_loop(stk: Val, val_env: Val) -> bool {
    if stk.is_none() {
        None
    } else {
        let e = head(stk);
        let rem = tail(stk);
        if (numberp(e) || stringp(e) || al_eq(e, true) || al_truthy(&(xao_fl_form_p(e)))) {
            true
        } else if e.is_none() {
            xao_or_looks_like_pred_loop(rem, val_env)
        } else if symbolp(e) {
            if (string_downcase(e.to_string()) == "result") {
                true
            } else {
                xao_or_looks_like_pred_loop(rem, val_env)
            }
        } else if (pairp(e) && al_truthy(&(xao_proper_list_p(e))) && symbolp(head(e)) && (!head(e).is_none())) {
            let hd = head(e);
            let hs = string_downcase(hd.to_string());
            if (hs == "or") {
                xao_or_looks_like_pred_loop(xao_append_fast(tail(e), rem), val_env)
            } else if (al_truthy(&(xao_t21_any_packed_vec_ctor_p(hs))) &&
                (!((!val_env.is_none()) && al_eq(al_map_get_or(val_env, hd, None), true)))) {
                xao_or_looks_like_pred_loop(rem, val_env)
            } else if (((hs == "vec") || (hs == "!vec") || (hs == "&vec")) &&
                al_truthy(&(xao_list_len_eq(tail(e), 2))) &&
                al_truthy(&(xao_t21_len_shape_p(nth(2, e))))) {
                xao_or_looks_like_pred_loop(cons(head(tail(e)), rem), val_env)
            } else if al_truthy(&(xao_sym_lit_type_p(e))) {
                xao_or_looks_like_pred_loop(rem, val_env)
            } else if (al_truthy(&(xao_ret_pred_head_p(e))) ||
                al_truthy(&(xao_pure_op_p(hd))) ||
                al_truthy(&(xao_special_opaque_head_p(hd))) ||
                al_truthy(&(xao_defun_head_p(hd))) ||
                al_eq(hd, sym("if"))) {
                true
            } else if (hs == "fn") {
                xao_or_looks_like_pred_loop(rem, val_env)
            } else if ((!val_env.is_none()) &&
                ((!al_truthy(&(xao_builtin_type_ctor_p(hs)))) || al_truthy(&(xao_typed_vec_ctor_p(hs)))) &&
                al_eq(al_map_get_or(val_env, hd, None), true)) {
                true
            } else {
                xao_or_looks_like_pred_loop(xao_append_fast(tail(e), rem), val_env)
            }
        } else {
            true
        }
    }
}

/// Return true when an `(or ...)` return subform looks like a boolean refinement predicate rather than a union type.
pub fn xao_or_looks_like_pred_with_p(p0: Val, val_env: Val) -> bool {
    xao_or_looks_like_pred_loop(tail(p0), val_env)
}

/// Return true when an `(or ...)` return subform looks like a boolean refinement predicate without value-scope lookup.
pub fn xao_or_looks_like_pred_p(p0: Val) -> bool {
    xao_or_looks_like_pred_loop(tail(p0), None)
}

/// Distinguish a refinement predicate from a nested type argument using optional `val-env` for defined predicate functions.
pub fn xao_ret_is_pred_with_p(p0: Val, tpset: Val, epset: Val, val_env: Val) -> bool {
    if al_truthy(&(xao_ret_mentions_result_with_p(p0, tpset, epset))) {
        true
    } else if (pairp(p0) &&
        al_truthy(&(xao_proper_list_p(p0))) &&
        symbolp(head(p0)) &&
        (!head(p0).is_none()) &&
        (string_downcase(head(p0).to_string()) == "or")) {
        xao_or_looks_like_pred_with_p(p0, val_env)
    } else {
        xao_ret_pred_head_p(p0)
    }
}

/// Distinguish a refinement predicate from a nested type argument, treating type-like `(or ...)` forms as union types so invalid unions stay in the base type.
pub fn xao_ret_is_pred_p(p0: Val, tpset: Val, epset: Val) -> bool {
    xao_ret_is_pred_with_p(p0, tpset, epset, None)
}

/// Validate generic type and effect parameters in a struct, data, or type header, rejecting empty, slash-containing, reserved, duplicate, and invalid `!` names.
pub fn xao_type_hdr_params_valid_loop(xs: Val, seen: Val) -> bool {
    if xs.is_none() {
        true
    } else if (!pairp(xs)) {
        None
    } else {
        let p = head(xs);
        if (!al_truthy(&(xao_non_nil_sym_p(p)))) {
            None
        } else {
            let low = string_downcase(p.to_string());
            if (low.len() == 0) {
                None
            } else if al_truthy(&(xao_str_has_slash(low))) {
                None
            } else if seen.contains_key(low) {
                None
            } else if (al_at(low, 0) == 33) {
                if al_truthy(&(xao_eparam_sym_p(p))) {
                    xao_type_hdr_params_valid_loop(tail(xs), map_put(seen, low, true))
                } else {
                    None
                }
            } else if al_truthy(&(xao_reserved_type_alias_name_p(low))) {
                None
            } else {
                xao_type_hdr_params_valid_loop(tail(xs), map_put(seen, low, true))
            }
        }
    }
}

/// Validate a struct, data, or type declaration header (accepting type vars and valid `!e` effect binders, rejecting invalid binders and duplicates).
pub fn xao_type_hdr_valid_p(hdr: Val) -> bool {
    if (al_truthy(&(xao_non_nil_sym_p(hdr))) &&
        (hdr.to_string().len() > 0) &&
        (!al_truthy(&(xao_sym_bang_p(hdr))))) {
        true
    } else if (pairp(hdr) &&
        al_truthy(&(xao_proper_list_p(hdr))) &&
        al_truthy(&(xao_non_nil_sym_p(head(hdr)))) &&
        (head(hdr).to_string().len() > 0) &&
        (!al_truthy(&(xao_sym_bang_p(head(hdr))))) &&
        pairp(tail(hdr)) &&
        al_truthy(&(xao_type_hdr_params_valid_loop(tail(hdr), HashMap::new())))) {
        true
    } else {
        None
    }
}

/// Extract the type name symbol from a valid plain or generic struct/data/type header, or nil if invalid.
pub fn xao_type_hdr_name(hdr: Val) -> Val {
    if al_truthy(&(xao_type_hdr_valid_p(hdr))) {
        if pairp(hdr) {
            head(hdr)
        } else {
            hdr
        }
    } else {
        None
    }
}

/// Extract all header parameters (value type params and `!e` effect params in positional order) from a valid parameterized struct/data/type header.
pub fn xao_type_hdr_params(hdr: Val) -> Val {
    if (pairp(hdr) && al_truthy(&(xao_type_hdr_valid_p(hdr)))) {
        tail(hdr)
    } else {
        None
    }
}

/// Extract value type parameters (excluding `!e` effect params) from a valid parameterized struct/data/type header, or nil.
pub fn xao_type_hdr_tparams(hdr: Val) -> Val {
    if (pairp(hdr) && al_truthy(&(xao_type_hdr_valid_p(hdr)))) {
        xao_fn_hdr_filter_params_loop(tail(hdr), None, None)
    } else {
        None
    }
}

/// Extract `!e` effect parameters from a valid parameterized struct/data/type header, or nil.
pub fn xao_type_hdr_eparams(hdr: Val) -> Val {
    if (pairp(hdr) && al_truthy(&(xao_type_hdr_valid_p(hdr)))) {
        xao_fn_hdr_filter_params_loop(tail(hdr), true, None)
    } else {
        None
    }
}

/// Split a return spec into (base-type . pred-or-nil), decoding reader float atoms and respecting parameterized containers, length-indexed vectors, effect-parameterized types, unions, pids, type/effect scopes, aliases, and defined predicate functions in `val-env`.
pub fn xao_split_ret_refinement_with_ctx(rawret: Val, tpset: Val, epset: Val, val_env: Val) -> Val {
    if (pairp(rawret) &&
        al_truthy(&(xao_list_len_eq(rawret, 2))) &&
        pairp(head(tail(rawret))) &&
        (!al_truthy(&(xao_fl_form_p(head(tail(rawret))))))) {
        let t0 = head(rawret);
        let p0 = head(tail(rawret));
        if al_truthy(&(xao_sym_lit_type_p(p0))) {
            cons(rawret, None)
        } else if (symbolp(t0) && (!t0.is_none())) {
            let ts = string_downcase(t0.to_string());
            if ((ts == "values") ||
                (ts == "fn") ||
                (ts == "struct") ||
                (ts == "?") ||
                (ts == "tuple") ||
                (ts == "or") ||
                al_truthy(&(xao_t15_rec_head_p(t0)))) {
                cons(rawret, None)
            } else if ((ts == "list") ||
                (ts == "vec") ||
                (ts == "pvec") ||
                (ts == "!vec") ||
                (ts == "&vec") ||
                (ts == "future") ||
                (ts == "pid")) {
                if al_truthy(&(xao_ret_is_pred_with_p(p0, tpset, epset, val_env))) {
                    cons(t0, p0)
                } else {
                    cons(rawret, None)
                }
            } else if (al_truthy(&(xao_t21_any_packed_vec_ctor_p(ts))) &&
                al_truthy(&(xao_t21_len_head_p(p0, tpset, epset)))) {
                cons(rawret, None)
            } else if (al_truthy(&(xao_sym_bang_p(t0))) ||
                al_truthy(&(xao_builtin_type_name_p(ts))) ||
                ((!tpset.is_none()) && tpset.contains_key(ts))) {
                cons(t0, p0)
            } else if al_truthy(&(xao_ret_is_pred_with_p(p0, tpset, epset, val_env))) {
                cons(t0, p0)
            } else if (pairp(p0) &&
                symbolp(head(p0)) &&
                (!head(p0).is_none()) &&
                ((string_downcase(head(p0).to_string()) == "or") ||
                    al_truthy(&(xao_valid_cap_sym_p(head(p0)))) ||
                    al_truthy(&(xao_eparam_sym_p(head(p0)))))) {
                cons(rawret, None)
            } else if al_truthy(&(xao_type_expr_loop_eff(vec![cons(p0, true)], tpset, epset, true))) {
                cons(rawret, None)
            } else {
                cons(t0, p0)
            }
        } else {
            cons(t0, p0)
        }
    } else {
        cons(rawret, None)
    }
}

/// Split a return spec into (base-type . pred-or-nil), respecting parameterized containers, unions, pids, type params, and effect params.
pub fn xao_split_ret_refinement_with_eff(rawret: Val, tpset: Val, epset: Val) -> Val {
    xao_split_ret_refinement_with_ctx(rawret, tpset, epset, None)
}

/// Split a return spec into (base-type . pred-or-nil), respecting parameterized containers and in-scope type params.
pub fn xao_split_ret_refinement_with(rawret: Val, tpset: Val) -> Val {
    xao_split_ret_refinement_with_eff(rawret, tpset, None)
}

/// Strip a refinement predicate from a return-type spec within type- and effect-parameter scopes.
pub fn xao_split_ret_base_type_with_eff(rawret: Val, tpset: Val, epset: Val) -> Val {
    head(xao_split_ret_refinement_with_eff(rawret, tpset, epset))
}

/// Strip a refinement predicate from a return-type spec within type-parameter scope `tpset`.
pub fn xao_split_ret_base_type_with(rawret: Val, tpset: Val) -> Val {
    head(xao_split_ret_refinement_with_eff(rawret, tpset, None))
}

/// Strip a refinement predicate from a return-type spec to obtain its underlying base type.
pub fn xao_split_ret_base_type(rawret: Val) -> Val {
    head(xao_split_ret_refinement_with_eff(rawret, None, None))
}

/// Detect user-defined struct (or unresolved type-param) return types within type- and effect-parameter scopes.
pub fn xao_user_struct_ret_p_with_eff(ret_ty: Val, tpset: Val, epset: Val) -> Val {
    let base = xao_split_ret_base_type_with_eff(ret_ty, tpset, epset);
    if (base.is_none() || al_truthy(&(xao_fl_form_p(base)))) {
        None
    } else if al_truthy(&(xao_sym_bang_p(base))) {
        None
    } else if symbolp(base) {
        (!al_truthy(&(xao_builtin_type_name_p(string_downcase(base.to_string())))))
    } else if (pairp(base) && symbolp(head(base))) {
        let hs = string_downcase(head(base).to_string());
        ((hs == "struct") || (!al_truthy(&(xao_builtin_type_ctor_p(hs)))))
    } else {
        None
    }
}

/// Detect user-defined struct (or unresolved type-param) return types whose i64 params may carry BigInts.
pub fn xao_user_struct_ret_p_with(ret_ty: Val, tpset: Val) -> Val {
    xao_user_struct_ret_p_with_eff(ret_ty, tpset, None)
}

/// Detect user-defined struct return types without enclosing function type parameters.
pub fn xao_user_struct_ret_p(ret_ty: Val) -> Val {
    xao_user_struct_ret_p_with_eff(ret_ty, None, None)
}

/// True when a def header prefix carries an (ensures ...) contract.
pub fn xao_prefix_has_ensures_p(prefix: Val) -> bool {
    if (!pairp(prefix)) {
        None
    } else if (pairp(head(prefix)) &&
        symbolp(head(head(prefix))) &&
        (string_downcase(head(head(prefix)).to_string()) == "ensures")) {
        true
    } else {
        xao_prefix_has_ensures_p(tail(prefix))
    }
}

/// Declared return class enabling the root exception: a plain i64/fixnum, str/string, f64/float or sym/symbol
/// return type on a non-generic def with a single body form and no ensures clause; nil otherwise. An exact `int`
/// or a `num` return yields nil, so the i64-only root folds and narrowing rewrites fail closed there.
pub fn xao_def_root_class(fhdr: Val, prefix: Val, body: Val) -> Val {
    let rt = xao_prefix_ret_type(prefix);
    if (rt.is_none() ||
        (!symbolp(rt)) ||
        pairp(fhdr) ||
        (!(al_truthy(&(xao_list_len_eq(body, 1))))) ||
        al_truthy(&(xao_prefix_has_ensures_p(prefix)))) {
        None
    } else {
        let s = string_downcase(rt.to_string());
        if ((s == "i64") || (s == "fixnum")) {
            sym("i64")
        } else if ((s == "str") || (s == "string")) {
            sym("str")
        } else if ((s == "f64") || (s == "float")) {
            sym("f64")
        } else if ((s == "sym") || (s == "symbol")) {
            sym("sym")
        } else {
            None
        }
    }
}

/// Optimize a single-form def body as the return-position root with declared class root-k; same result shape as
/// xao-opt-expr-list.
pub fn xao_opt_root_body(e: Val, laws: Val, max_iters: Val, node_cap: Val, impure_fns: Val, shadow: Val, int_vars: Val, has_setq: Val, epset: Val, root_k: Val) -> Val {
    let (oe, _steps, ok, chg, pcert) = xao_optimize_expr_rec_k(
    e,
    laws,
    max_iters,
    node_cap,
    impure_fns,
    shadow,
    int_vars,
    has_setq,
    epset,
    root_k
);
    (vec![oe], ok, chg, vec![pcert])
}

/// Extract the declared return type after '->' from a parsed def/defun header prefix.
pub fn xao_prefix_ret_type(prefix: Val) -> Val {
    if (pairp(prefix) &&
        symbolp(head(prefix)) &&
        (string_downcase(head(prefix).to_string()) == "->") &&
        pairp(tail(prefix))) {
        head(tail(prefix))
    } else {
        None
    }
}

/// Tail-recursive parameter info collector tracking `&rest` so both typed and bare rest params are marked `'non-int`;
/// `int` parameters bind the exact-integer kind and `num` parameters the fail-closed numeric kind, never a fixnum fact.
pub fn xao_split_param_info_loop(params: Val, shadow: Val, iv: Val, allow_big: Val, after_rest: bool, aliases: Val) -> Val {
    if params.is_none() {
        (shadow, iv)
    } else {
        let p = head(params);
        if al_truthy(&(xao_rest_kw_p(p))) {
            xao_split_param_info_loop(tail(params), shadow, iv, allow_big, true, aliases)
        } else {
            let ps = xao_param_sym(p);
            let pt = xao_param_type(p);
            let dk = xao_declared_type_kind_al(pt, aliases);
            if ps.is_none() {
                xao_split_param_info_loop(tail(params), shadow, iv, allow_big, after_rest, aliases)
            } else {
                let sh1 = map_put(shadow, ps, true);
                let iv1 = (if al_truthy(&(after_rest)) { map_put(iv, ps, sym("non-int")) } else { (if (!dk.is_none()) { map_put(iv, ps, dk) } else { (if al_truthy(&(xao_i64_type_p(pt))) { map_put(iv, ps, (if al_truthy(&(allow_big)) { sym("int") } else { sym("fix") })) } else { (if al_truthy(&(xao_non_int_type_p(pt))) { map_put(iv, ps, xao_mk_non_int_iv(pt, aliases)) } else { map_del(iv, ps) }) }) }) });
                xao_split_param_info_loop(tail(params), sh1, iv1, allow_big, after_rest, aliases)
            }
        }
    }
}

/// Extend lexical shadow and known integer/non-int type maps from a defun's parameter list, following declared
/// `(type ...)` aliases so an `int` or `num` parameter spelled through an alias keeps its fail-closed kind.
pub fn xao_split_param_info_al(params: Val, shadow: Val, iv: Val, allow_big: Val, aliases: Val) -> Val {
    xao_split_param_info_loop(params, shadow, iv, allow_big, None, aliases)
}

/// Extend lexical shadow and known integer/non-int type maps from a defun's parameter list (skipping `&rest`).
pub fn xao_split_param_info(params: Val, shadow: Val, iv: Val, allow_big: Val) -> Val {
    xao_split_param_info_loop(params, shadow, iv, allow_big, None, None)
}

/// Return true if a form head introduces a top-level function definition (defun, defun-local, def, def-).
pub fn xao_defun_head_p(sym_2: Val) -> Val {
    (
        al_eq(sym_2, sym("defun")) ||
        (al_eq(sym_2, sym("defun-local")) || (al_eq(sym_2, sym("def")) || al_eq(sym_2, sym("def-"))))
    )
}

/// Separate leading (requires ...), (ensures ...), and (decreases ...) clauses from a function body.
pub fn xao_split_contracts_loop(rem: Val, prefix: Val) -> Val {
    if (pairp(rem) && pairp(tail(rem)) && pairp(head(rem)) && symbolp(head(head(rem)))) {
        let hn = string_downcase(head(head(rem)).to_string());
        if ((hn == "requires") || (hn == "ensures") || (hn == "decreases")) {
            xao_split_contracts_loop(tail(rem), cons(head(rem), prefix))
        } else {
            (reverse(prefix), rem)
        }
    } else {
        (reverse(prefix), rem)
    }
}

/// Check whether a lowercased capability name after '!' is a valid Alien effect capability.
pub fn xao_cap_name_valid_p(low: Val) -> Val {
    (
        (low == "io") ||
        (
            (low == "fs-ro") ||
            (
                (low == "fs-rw") ||
                (
                    (low == "fs") ||
                    (
                        (low == "net") ||
                        (
                            (low == "exec") ||
                            ((low == "actors") || ((low == "jit") || ((low == "try") || (low == "dyn"))))
                        )
                    )
                )
            )
        )
    )
}

/// Validate a single capability symbol such as !io, !fs-ro, or !dyn.
pub fn xao_valid_cap_sym_p(sym_2: Val) -> bool {
    if al_truthy(&(xao_sym_bang_p(sym_2))) {
        {
            let raw = sym_2.to_string();
            let low = string_downcase((&raw[1..raw.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
            xao_cap_name_valid_p(low)
        }
    } else {
        None
    }
}

/// Validate a capability symbol or an in-scope effect variable !e declared in `epset`.
pub fn xao_valid_cap_sym_with_p(sym_2: Val, epset: Val) -> bool {
    al_or(
        xao_valid_cap_sym_p(sym_2),
        || if al_truthy(&(xao_eparam_sym_p(sym_2))) {
            ((!epset.is_none()) && epset.contains_key(string_downcase(sym_2.to_string())))
        } else {
            None
        }
    )
}

/// Validate that every element in a parenthesized capability list is a valid builtin cap or in-scope effect variable.
pub fn xao_valid_cap_list_with_p(xs: Val, epset: Val) -> bool {
    if xs.is_none() {
        true
    } else if (pairp(xs) && al_truthy(&(xao_valid_cap_sym_with_p(head(xs), epset)))) {
        xao_valid_cap_list_with_p(tail(xs), epset)
    } else {
        None
    }
}

/// Validate that every element in a parenthesized capability list is a valid builtin capability symbol.
pub fn xao_valid_cap_list_p(xs: Val) -> bool {
    xao_proper_list_all_p(xs, xao_valid_cap_sym_p)
}

/// Recognize a valid def-header capability spec (single cap/!e or non-empty list of caps/!e) under effect scope `epset`.
pub fn xao_valid_cap_spec_with_p(c0: Val, epset: Val) -> bool {
    al_or(
        xao_valid_cap_sym_with_p(c0, epset),
        || (if pairp(c0) { xao_valid_cap_list_with_p(c0, epset) } else { None })
    )
}

/// Recognize a valid single capability symbol or list of capability symbols in a def header.
pub fn xao_valid_cap_spec_p(c0: Val) -> Val {
    xao_valid_cap_spec_with_p(c0, None)
}

/// Validate the 3rd-argument effect spec of (fn (A ...) R eff): (), !pure, !cap/!e, or (!c1 !e).
pub fn xao_valid_fn_eff_spec_p(eff: Val, epset: Val) -> bool {
    if eff.is_none() {
        true
    } else if (symbolp(eff) && (string_downcase(eff.to_string()) == "!pure")) {
        true
    } else if al_truthy(&(xao_valid_cap_sym_with_p(eff, epset))) {
        true
    } else if (pairp(eff) && al_truthy(&(xao_valid_cap_list_with_p(eff, epset)))) {
        true
    } else {
        None
    }
}

/// Capability slot exactly as the compiler's xa-defun-split-cap reads it: any `!` symbol or a list headed by one
/// (invalid names are its error to report, never body expressions to optimize).
pub fn xao_cap_slot_p(c0: Val) -> bool {
    al_or(xao_sym_bang_p(c0), || (if pairp(c0) { xao_sym_bang_p(head(c0)) } else { None }))
}

/// Return true if a parsed def header prefix includes a capability or effect-variable clause.
pub fn xao_prefix_has_cap_p(prefix: Val, epset: Val) -> bool {
    let rem = if (pairp(prefix) &&
            symbolp(head(prefix)) &&
            (string_downcase(head(prefix).to_string()) == "->") &&
            pairp(tail(prefix))) {
        tail(tail(prefix))
    } else {
        prefix
    };
    if pairp(rem) {
        al_or(xao_valid_cap_spec_with_p(head(rem), epset), || xao_cap_slot_p(head(rem)))
    } else {
        None
    }
}

/// Split optional return type, capability spec, and contract clauses from a defun's executable body, mirroring the
/// compiler's xa-split-defun-sig + xa-split-defun-contracts.
pub fn xao_split_def_parts(rest: Val) -> Val {
    let has_ret = (
        pairp(rest) &&
        (
            symbolp(head(rest)) &&
            (
                (string_downcase(head(rest).to_string()) == "->") &&
                (pairp(tail(rest)) && pairp(tail(tail(rest))))
            )
        )
    );
    let pre0 = (if al_truthy(&(has_ret)) { vec![head(tail(rest)), head(rest)] } else { None });
    let rem0 = (if al_truthy(&(has_ret)) { tail(tail(rest)) } else { rest });
    let has_cap = if pairp(rem0) {
        (if pairp(tail(rem0)) { xao_cap_slot_p(head(rem0)) } else { None })
    } else {
        None
    };
    let pre1 = (if al_truthy(&(has_cap)) { cons(head(rem0), pre0) } else { pre0 });
    let rem1 = (if al_truthy(&(has_cap)) { tail(rem0) } else { rem0 });
    xao_split_contracts_loop(rem1, pre1)
}

/// Split optional return type, capability/effect spec, and contract clauses from a defun's body under `epset`.
pub fn xao_split_def_parts_with(rest: Val, _epset: Val) -> Val {
    xao_split_def_parts(rest)
}

/// Def-tail item some compiler pass may read as header syntax: `->`, a capability slot, or a contract form. The module
/// rewriter (xa-mod-rw-contracts-body) peels a leading contract even when no body form follows it.
pub fn xao_hdr_like_p(x: Val) -> bool {
    if (symbolp(x) && (x.to_string() == "->")) {
        true
    } else {
        al_or(
            xao_cap_slot_p(x),
            || if pairp(x) {
                if symbolp(head(x)) {
                    {
                        let hn = string_downcase(head(x).to_string());
                        ((hn == "requires") || ((hn == "ensures") || (hn == "decreases")))
                    }
                } else {
                    None
                }
            } else {
                None
            }
        )
    }
}

/// Keep a rewritten def tail parsing as before: a first body form newly turned into header-like syntax gets the original
/// first form back, and if the compiler's header split still differs the whole original body is kept.
pub fn xao_def_body_keep_header(prefix: Val, body: Val, obody: Val) -> Val {
    let n0 = xao_proper_list_len(prefix);
    let ob1 = if (pairp(obody) &&
            al_truthy(&(xao_hdr_like_p(head(obody)))) &&
            (!al_truthy(&(xao_hdr_like_p(head(body)))))) {
        cons(head(body), tail(obody))
    } else {
        obody
    };
    let (p1, _b1) = xao_split_def_parts(xao_append_fast(prefix, ob1));
    if (xao_proper_list_len(p1) == n0) {
        ob1
    } else {
        let ob2 = cons(head(body), tail(obody));
        let (p2, _b2) = xao_split_def_parts(xao_append_fast(prefix, ob2));
        if (xao_proper_list_len(p2) == n0) {
            ob2
        } else {
            body
        }
    }
}

/// Validate a type annotation appearing in a lambda param or bind/mv-let binder under effect scope `epset`, rejecting ! unique types.
pub fn xao_binder_type_ok_with_p(ty: Val, epset: Val) -> bool {
    xao_type_expr_loop_eff(vec![cons(ty, true)], None, epset, true)
}

/// Validate a type annotation appearing in a lambda param or bind/mv-let binder without effect params, rejecting ! unique types.
pub fn xao_binder_type_ok_p(ty: Val) -> bool {
    xao_binder_type_ok_with_p(ty, None)
}

/// Validate one bare or typed (sym T) binder for lambda or bind/mv-let under effect scope `epset` (rejecting ! unique types and `&rest`).
pub fn xao_valid_typed_binder_with_p(b: Val, epset: Val) -> bool {
    if (b.is_none() || (symbolp(b) && (!al_truthy(&(xao_rest_kw_p(b)))))) {
        true
    } else if (pairp(b) &&
        al_truthy(&(xao_list_len_eq(b, 2))) &&
        (head(b).is_none() || (symbolp(head(b)) && (!al_truthy(&(xao_rest_kw_p(head(b)))))))) {
        xao_binder_type_ok_with_p(head(tail(b)), epset)
    } else {
        None
    }
}

/// Validate one bare or typed (sym T) binder for lambda or bind/mv-let without effect params (rejecting ! unique types).
pub fn xao_valid_typed_binder_p(b: Val) -> bool {
    xao_valid_typed_binder_with_p(b, None)
}

/// Validate a proper list of mixed bare and typed (sym T) binders under effect scope `epset`.
pub fn xao_valid_typed_binders_with_p(bs: Val, epset: Val) -> bool {
    if bs.is_none() {
        true
    } else if (pairp(bs) && al_truthy(&(xao_valid_typed_binder_with_p(head(bs), epset)))) {
        xao_valid_typed_binders_with_p(tail(bs), epset)
    } else {
        None
    }
}

/// Validate a proper list of mixed bare and typed (sym T) binders for lambda or bind/mv-let without effect params.
pub fn xao_valid_typed_binders_p(bs: Val) -> bool {
    xao_valid_typed_binders_with_p(bs, None)
}

/// Validate a trailing `&rest` parameter spec (`xs`, `(xs (list T))`, `(xs list)`, aliased list types, or refined in def), rejecting `t`, `&rest`, non-list, or `!unique` types.
pub fn xao_valid_rest_param_with_p(p: Val, allow_ref: bool, tpset: Val, epset: Val) -> bool {
    if (al_truthy(&(xao_non_nil_sym_p(p))) && (!(al_eq(p, true))) && (!al_truthy(&(xao_rest_kw_p(p))))) {
        true
    } else if (pairp(p) &&
        al_truthy(&(xao_proper_list_p(p))) &&
        al_truthy(&(xao_non_nil_sym_p(head(p)))) &&
        (!(al_eq(head(p), true))) &&
        (!al_truthy(&(xao_rest_kw_p(head(p)))))) {
        let n = xao_proper_list_len(p);
        if al_truthy(&((if (n == 2) { true } else { (if al_truthy(&(allow_ref)) { (n == 3) } else { None }) }))) {
            if al_truthy(&(xao_expand_alias_for_list_p(head(tail(p)), xao_tctx_aliases(epset)))) {
                xao_type_expr_loop_eff(vec![cons(head(tail(p)), true)], tpset, epset, true)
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

/// Validate one fixed def/defun parameter spec (bare, typed `(sym T)`, or refined `(sym T pred)`) under type/effect scopes.
pub fn xao_valid_def_param_with_p(p: Val, tpset: Val, epset: Val) -> bool {
    if (p.is_none() || (symbolp(p) && (!al_truthy(&(xao_rest_kw_p(p)))))) {
        true
    } else if (pairp(p) &&
        al_truthy(&(xao_proper_list_p(p))) &&
        (head(p).is_none() || (symbolp(head(p)) && (!al_truthy(&(xao_rest_kw_p(head(p)))))))) {
        let n = xao_proper_list_len(p);
        if ((n == 2) || (n == 3)) {
            if (!(al_truthy(&(xao_inline_refine_type_p(head(tail(p)), tpset, epset))))) {
                xao_type_expr_p_with_eff(head(tail(p)), tpset, epset, true)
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

/// Check whether a parameter name duplicates a prior non-`_` parameter (case-insensitively) and extend `seen`.
pub fn xao_param_seen_add(p: Val, seen: XaoStrSet) -> (bool, XaoStrSet) {
    let ps = xao_param_sym(p);
    if ps.is_none() {
        cons(None, seen)
    } else {
        let low = string_downcase(ps.to_string());
        if (low == "_") {
            cons(true, seen)
        } else if seen.contains_key(low) {
            cons(None, seen)
        } else {
            cons(true, map_put(seen, low, true))
        }
    }
}

/// Tail-recursive parser for fixed parameters plus an optional trailing `&rest <param>` entry, rejecting duplicate parameter names.
pub fn xao_parse_params_loop(rem: Val, allow_ref: bool, allow_uniq: bool, tpset: Val, epset: Val, seen: XaoStrSet, acc: Val) -> Val {
    if rem.is_none() {
        (true, reverse(acc), None)
    } else if (!pairp(rem)) {
        (None, None, None)
    } else {
        let p = head(rem);
        if al_truthy(&(xao_rest_kw_p(p))) {
            if (pairp(tail(rem)) &&
                tail(tail(rem)).is_none() &&
                al_truthy(&(xao_valid_rest_param_with_p(head(tail(rem)), allow_ref, tpset, epset))) &&
                al_truthy(&(head(xao_param_seen_add(head(tail(rem)), seen))))) {
                (true, reverse(acc), head(tail(rem)))
            } else {
                (None, None, None)
            }
        } else {
            let ok = if al_truthy(&(allow_uniq)) {
                xao_valid_def_param_with_p(p, tpset, epset)
            } else {
                xao_valid_typed_binder_with_p(p, epset)
            };
            if ok.is_none() {
                (None, None, None)
            } else {
                let sr = xao_param_seen_add(p, seen);
                if head(sr).is_none() {
                    (None, None, None)
                } else {
                    xao_parse_params_loop(tail(rem), allow_ref, allow_uniq, tpset, epset, tail(sr), cons(p, acc))
                }
            }
        }
    }
}

/// Parse and validate a function or lambda parameter list into `(values ok-p fixed-params rest-param)`, accepting trailing `&rest (xs (list T))`.
pub fn xao_parse_params_with(params: Val, allow_ref: bool, allow_uniq: bool, tpset: Val, epset: Val) -> Val {
    if (!al_truthy(&(xao_proper_list_p(params)))) {
        (None, None, None)
    } else {
        xao_parse_params_loop(params, allow_ref, allow_uniq, tpset, epset, HashMap::new(), None)
    }
}

/// Parse and validate a parameter list with def-style options (refinements and top-level `!unique` allowed, trailing `&rest (xs (list T))` supported).
pub fn xao_parse_params(params: Val) -> Val {
    xao_parse_params_with(params, true, true, None, None)
}

/// Validate a lambda parameter list under effect scope `epset`, accepting typed binders and optional trailing `&rest (xs (list T))`.
pub fn xao_valid_lambda_params_with_p(params: Val, epset: Val) -> bool {
    let (ok, _fps, _rp) = xao_parse_params_with(params, None, None, None, epset);
    ok
}

/// Split a lambda form into (values valid-p params ret-prefix body) under effect scope `epset`, validating typed/rest params and optional -> RetType.
pub fn xao_split_lambda_parts_with(expr: Val, epset: Val) -> Val {
    if (!(pairp(expr) &&
        al_truthy(&(xao_proper_list_p(expr))) &&
        (xao_proper_list_len(expr) >= 3) &&
        al_truthy(&(xao_proper_list_p(head(tail(expr))))) &&
        al_truthy(&(xao_valid_lambda_params_with_p(head(tail(expr)), epset))))) {
        (None, None, None, None)
    } else {
        let params = head(tail(expr));
        let rest = tail(tail(expr));
        if (pairp(rest) && symbolp(head(rest)) && (string_downcase(head(rest).to_string()) == "->")) {
            if (pairp(tail(rest)) &&
                pairp(tail(tail(rest))) &&
                al_truthy(&(xao_binder_type_ok_with_p(head(tail(rest)), epset)))) {
                (true, params, vec![head(rest), head(tail(rest))], tail(tail(rest)))
            } else {
                (None, None, None, None)
            }
        } else {
            (true, params, None, rest)
        }
    }
}

/// Split a lambda form into (values valid-p params ret-prefix body) without enclosing effect params.
pub fn xao_split_lambda_parts(expr: Val) -> Val {
    xao_split_lambda_parts_with(expr, None)
}

/// Return true if a lambda form has valid (non-unique) typed/bare params and optional -> RetType under `epset`.
pub fn xao_valid_lambda_form_with_p(expr: Val, epset: Val) -> bool {
    let (ok, _ps, _rp, _body) = xao_split_lambda_parts_with(expr, epset);
    ok
}

/// Return true if a lambda form has valid (non-unique) typed/bare params and a valid optional -> RetType before a non-empty body.
pub fn xao_valid_lambda_form_p(expr: Val) -> bool {
    xao_valid_lambda_form_with_p(expr, None)
}

/// Push let/par-let binding RHS expressions with their enclosing shadow map onto the purity worklist.
pub fn xao_push_bind_vals_sh(binds: Val, sh: Val, stk: Val) -> Val {
    if binds.is_none() {
        stk
    } else {
        let b = head(binds);
        if (pairp(b) && pairp(tail(b))) {
            xao_push_bind_vals_sh(tail(binds), sh, cons(cons(head(tail(b)), sh), stk))
        } else {
            xao_push_bind_vals_sh(tail(binds), sh, stk)
        }
    }
}

/// Add all variable names bound by a let/par-let binding list to the shadow map.
pub fn xao_extend_bind_shadow(binds: Val, sh: Val) -> Val {
    if binds.is_none() {
        sh
    } else {
        let vs = xao_bind_var_sym(head(binds));
        if vs.is_none() {
            xao_extend_bind_shadow(tail(binds), sh)
        } else {
            xao_extend_bind_shadow(tail(binds), map_put(sh, vs, true))
        }
    }
}

/// Push let* binding RHSes and body onto the purity worklist while incrementally updating shadowing.
pub fn xao_push_letstar_sh(binds: Val, sh: Val, body: Val, stk: Val) -> Val {
    if binds.is_none() {
        xao_push_exprs_sh(body, sh, stk)
    } else {
        let b = head(binds);
        let vs = xao_bind_var_sym(b);
        let stk1 = (if (pairp(b) && pairp(tail(b))) { cons(cons(head(tail(b)), sh), stk) } else { stk });
        let sh1 = (if vs.is_none() { sh } else { map_put(sh, vs, true) });
        xao_push_letstar_sh(tail(binds), sh1, body, stk1)
    }
}

/// Push a list of expressions paired with a shared shadow map onto the purity worklist.
pub fn xao_push_exprs_sh<A, B>(exprs: Vec<A>, sh: B, stk: Vec<(A, B)>) -> Vec<(A, B)> {
    if exprs.is_none() {
        stk
    } else {
        xao_push_exprs_sh(tail(exprs), sh, cons(cons(head(exprs), sh), stk))
    }
}

/// Push all subexpressions of cond clauses onto the purity worklist.
pub fn xao_push_cond_clauses_sh(clauses: Val, sh: Val, stk: Val) -> Val {
    if clauses.is_none() {
        stk
    } else {
        let cl = head(clauses);
        if (pairp(cl) && al_truthy(&(xao_proper_list_p(cl)))) {
            xao_push_cond_clauses_sh(tail(clauses), sh, xao_push_exprs_sh(cl, sh, stk))
        } else {
            xao_push_cond_clauses_sh(tail(clauses), sh, stk)
        }
    }
}

/// Push case branch body expressions (skipping literal match keys) onto the purity worklist.
pub fn xao_push_case_clauses_sh(clauses: Val, sh: Val, stk: Val) -> Val {
    if clauses.is_none() {
        stk
    } else {
        let cl = head(clauses);
        if (pairp(cl) && al_truthy(&(xao_proper_list_p(cl))) && pairp(tail(cl))) {
            xao_push_case_clauses_sh(tail(clauses), sh, xao_push_exprs_sh(tail(cl), sh, stk))
        } else {
            xao_push_case_clauses_sh(tail(clauses), sh, stk)
        }
    }
}

/// Return true if an expression is a non-zero integer literal (making / and mod safe from division by zero).
pub fn xao_nonzero_int_lit_p(x: Val) -> Val {
    (numberp(x) && ((!f64p(x)) && (!(x == 0))))
}

/// Validate one let/let*/par-let binding pair `(var rhs)` or `((var T) rhs)` under type/effect scopes (allowing top-level `!unique`, rejecting `&rest` and invalid types).
pub fn xao_valid_let_bind_with_p(b: Val, tpset: Val, epset: Val) -> bool {
    if (!(pairp(b) && al_truthy(&(xao_list_len_eq(b, 2))))) {
        None
    } else {
        let lhs = head(b);
        if (lhs.is_none() || (symbolp(lhs) && (!al_truthy(&(xao_rest_kw_p(lhs)))))) {
            true
        } else if (pairp(lhs) &&
            al_truthy(&(xao_list_len_eq(lhs, 2))) &&
            (head(lhs).is_none() || (symbolp(head(lhs)) && (!al_truthy(&(xao_rest_kw_p(head(lhs)))))))) {
            xao_type_expr_p_with_eff(head(tail(lhs)), tpset, epset, true)
        } else {
            None
        }
    }
}

/// Verify that a let/let*/par-let binding list has valid binder shapes and valid type annotations under `tpset`/`epset`.
pub fn xao_valid_let_binds_with_p(binds: Val, tpset: Val, epset: Val) -> bool {
    if binds.is_none() {
        true
    } else if (!pairp(binds)) {
        None
    } else if al_truthy(&(xao_valid_let_bind_with_p(head(binds), tpset, epset))) {
        xao_valid_let_binds_with_p(tail(binds), tpset, epset)
    } else {
        None
    }
}

/// Verify that a let/let* binding list consists solely of well-formed 2-element (var rhs) or ((var T) rhs) entries.
pub fn xao_valid_let_binds_p(binds: Val) -> bool {
    xao_valid_let_binds_with_p(binds, None, None)
}

/// Verify that every cond clause is a non-empty proper list.
pub fn xao_valid_cond_clauses_p(clauses: Val) -> Val {
    if clauses.is_none() {
        true
    } else if (!pairp(clauses)) {
        None
    } else {
        let cl = head(clauses);
        if (pairp(cl) && al_truthy(&(xao_proper_list_p(cl)))) {
            xao_valid_cond_clauses_p(tail(clauses))
        } else {
            None
        }
    }
}

/// Verify that every case clause is a proper list with at least a key and body expression.
pub fn xao_valid_case_clauses_p(clauses: Val) -> Val {
    if clauses.is_none() {
        true
    } else if (!pairp(clauses)) {
        None
    } else {
        let cl = head(clauses);
        if (pairp(cl) && al_truthy(&(xao_proper_list_p(cl))) && pairp(tail(cl))) {
            xao_valid_case_clauses_p(tail(clauses))
        } else {
            None
        }
    }
}

/// Split a match/recv-match clause into pattern, optional :when guard, and body expressions.
pub fn xao_split_match_clause(cl: Val) -> Val {
    let pat = head(cl);
    let crest = tail(cl);
    if (pairp(crest) &&
        symbolp(head(crest)) &&
        (string_downcase(head(crest).to_string()) == ":when") &&
        pairp(tail(crest)) &&
        pairp(tail(tail(crest)))) {
        (pat, true, head(tail(crest)), tail(tail(crest)), head(crest))
    } else {
        (pat, None, None, crest, None)
    }
}

/// Verify that every match clause is well-formed, including any :when guard and body.
pub fn xao_valid_match_clauses_p(clauses: Val) -> Val {
    if clauses.is_none() {
        true
    } else if (!pairp(clauses)) {
        None
    } else {
        let cl = head(clauses);
        if (pairp(cl) && al_truthy(&(xao_proper_list_p(cl))) && pairp(tail(cl))) {
            let crest = tail(cl);
            if (pairp(crest) && symbolp(head(crest)) && (string_downcase(head(crest).to_string()) == ":when")) {
                if (pairp(tail(crest)) && pairp(tail(tail(crest)))) {
                    xao_valid_match_clauses_p(tail(clauses))
                } else {
                    None
                }
            } else {
                xao_valid_match_clauses_p(tail(clauses))
            }
        } else {
            None
        }
    }
}

/// Push match defaults (in outer scope), guards, and bodies onto the purity worklist with pattern-bound variables shadowed.
pub fn xao_push_match_clauses_sh(clauses: Val, sh: Val, stk: Val) -> Val {
    if clauses.is_none() {
        stk
    } else {
        let cl = head(clauses);
        let (pat, has_g, guard, body, _wkw) = xao_split_match_clause(cl);
        let pvars = xao_collect_match_pat_vars(pat, None);
        let csh = xao_shadow_add_syms(pvars, sh);
        let stk0 = xao_t18_push_pat_dflts_sh(pat, sh, stk);
        let stk1 = xao_push_exprs_sh(body, csh, stk0);
        let stk2 = (if al_truthy(&(has_g)) { cons(cons(guard, csh), stk1) } else { stk1 });
        xao_push_match_clauses_sh(tail(clauses), sh, stk2)
    }
}

/// Iterative shadow-, impurity-, and type-context-aware classifier certifying expressions are non-effectful (totality is checked separately by xao-total-expr-ctx-p).
pub fn xao_pure_expr_loop_ctx(stk: Val, impure_fns: Val, tctx: Val) -> Val {
    if stk.is_none() {
        true
    } else {
        let item = head(stk);
        let expr = head(item);
        let sh = tail(item);
        let rem = tail(stk);
        if (!pairp(expr)) {
            xao_pure_expr_loop_ctx(rem, impure_fns, tctx)
        } else {
            let hd = head(expr);
            if (!symbolp(hd)) {
                None
            } else if al_eq(hd, sym("quote")) {
                xao_pure_expr_loop_ctx(rem, impure_fns, tctx)
            } else if al_eq(hd, sym("lambda")) {
                if al_truthy(&(xao_valid_lambda_form_with_p(expr, tctx))) {
                    xao_pure_expr_loop_ctx(rem, impure_fns, tctx)
                } else {
                    None
                }
            } else if (al_eq(hd, sym("recv-match")) ||
                al_eq(hd, sym("module")) ||
                al_eq(hd, sym("import")) ||
                al_eq(hd, sym("future")) ||
                al_eq(hd, sym("->>"))) {
                None
            } else if ((al_eq(hd, sym("let")) || al_eq(hd, sym("par-let"))) && pairp(tail(expr))) {
                let binds = head(tail(expr));
                let body = tail(tail(expr));
                if (al_truthy(&(xao_proper_list_p(binds))) &&
                    al_truthy(&(xao_proper_list_p(body))) &&
                    al_truthy(&(xao_valid_let_binds_with_p(binds, None, tctx)))) {
                    let bsh = xao_extend_bind_shadow(binds, sh);
                    let stk1 = xao_push_exprs_sh(body, bsh, rem);
                    let stk2 = xao_push_bind_vals_sh(binds, sh, stk1);
                    xao_pure_expr_loop_ctx(stk2, impure_fns, tctx)
                } else {
                    None
                }
            } else if (al_eq(hd, sym("let*")) && pairp(tail(expr))) {
                let binds = head(tail(expr));
                let body = tail(tail(expr));
                if (al_truthy(&(xao_proper_list_p(binds))) &&
                    al_truthy(&(xao_proper_list_p(body))) &&
                    al_truthy(&(xao_valid_let_binds_with_p(binds, None, tctx)))) {
                    xao_pure_expr_loop_ctx(xao_push_letstar_sh(binds, sh, body, rem), impure_fns, tctx)
                } else {
                    None
                }
            } else if ((al_eq(hd, sym("mv-let")) || al_eq(hd, sym("bind"))) &&
                pairp(tail(expr)) &&
                pairp(tail(tail(expr)))) {
                let vars = head(tail(expr));
                let rhs = nth(2, expr);
                let body = tail(tail(tail(expr)));
                if (al_truthy(&(xao_proper_list_p(vars))) &&
                    al_truthy(&(xao_proper_list_p(body))) &&
                    pairp(body) &&
                    al_truthy(&(xao_valid_typed_binders_with_p(vars, tctx)))) {
                    let bsh = xao_shadow_add_params(vars, sh);
                    let stk1 = xao_push_exprs_sh(body, bsh, rem);
                    xao_pure_expr_loop_ctx(cons(cons(rhs, sh), stk1), impure_fns, tctx)
                } else {
                    None
                }
            } else if al_eq(hd, sym("cond")) {
                if (al_truthy(&(xao_proper_list_p(tail(expr)))) &&
                    al_truthy(&(xao_valid_cond_clauses_p(tail(expr))))) {
                    xao_pure_expr_loop_ctx(xao_push_cond_clauses_sh(tail(expr), sh, rem), impure_fns, tctx)
                } else {
                    None
                }
            } else if (al_eq(hd, sym("case")) && pairp(tail(expr))) {
                if (al_truthy(&(xao_proper_list_p(tail(tail(expr))))) &&
                    al_truthy(&(xao_valid_case_clauses_p(tail(tail(expr)))))) {
                    let scrut = head(tail(expr));
                    let stk1 = xao_push_case_clauses_sh(tail(tail(expr)), sh, rem);
                    xao_pure_expr_loop_ctx(cons(cons(scrut, sh), stk1), impure_fns, tctx)
                } else {
                    None
                }
            } else if (al_eq(hd, sym("match")) && pairp(tail(expr))) {
                if (al_truthy(&(xao_proper_list_p(tail(tail(expr))))) &&
                    al_truthy(&(xao_valid_match_clauses_p(tail(tail(expr)))))) {
                    let scrut = head(tail(expr));
                    let stk1 = xao_push_match_clauses_sh(tail(tail(expr)), sh, rem);
                    xao_pure_expr_loop_ctx(cons(cons(scrut, sh), stk1), impure_fns, tctx)
                } else {
                    None
                }
            } else if (al_eq(hd, sym("if-some")) || al_eq(hd, sym("when-some"))) {
                let r = xao_t18_push_some_sh(expr, sh, rem, tctx);
                if r.is_none() {
                    None
                } else {
                    xao_pure_expr_loop_ctx(tail(r), impure_fns, tctx)
                }
            } else if (al_eq(hd, sym("if-match")) || al_eq(hd, sym("when-match"))) {
                let r = xao_t18_push_ifmatch_sh(expr, sh, rem);
                if r.is_none() {
                    None
                } else {
                    xao_pure_expr_loop_ctx(tail(r), impure_fns, tctx)
                }
            } else if (al_eq(hd, sym("if")) ||
                al_eq(hd, sym("and")) ||
                al_eq(hd, sym("or")) ||
                al_eq(hd, sym("progn")) ||
                al_eq(hd, sym("with-arena"))) {
                if al_truthy(&(xao_proper_list_p(tail(expr)))) {
                    xao_pure_expr_loop_ctx(xao_push_exprs_sh(tail(expr), sh, rem), impure_fns, tctx)
                } else {
                    None
                }
            } else if (sh.contains_key(hd) || ((!impure_fns.is_none()) && impure_fns.contains_key(hd))) {
                None
            } else if ((al_eq(hd, sym("/")) || al_eq(hd, sym("mod"))) &&
                al_truthy(&(xao_list_len_eq(tail(expr), 2))) &&
                al_truthy(&(xao_nonzero_int_lit_p(nth(2, expr))))) {
                xao_pure_expr_loop_ctx(xao_push_exprs_sh(tail(expr), sh, rem), impure_fns, tctx)
            } else if al_truthy(&(xao_pure_op_p(hd))) {
                if al_truthy(&(xao_proper_list_p(tail(expr)))) {
                    xao_pure_expr_loop_ctx(xao_push_exprs_sh(tail(expr), sh, rem), impure_fns, tctx)
                } else {
                    None
                }
            } else {
                None
            }
        }
    }
}

/// Iterative shadow- and impurity-aware classifier certifying expressions are non-effectful without extra effect/alias context.
pub fn xao_pure_expr_loop(stk: Val, impure_fns: Val) -> Val {
    xao_pure_expr_loop_ctx(stk, impure_fns, None)
}

/// Check expression purity under a given lexical shadow map, impure-function set, and effect/alias context `tctx`.
pub fn xao_pure_expr_sh_ctx_p(expr: Val, sh: Val, impure_fns: Val, tctx: Val) -> Val {
    xao_pure_expr_loop_ctx(vec![cons(expr, sh)], impure_fns, tctx)
}

/// Check expression purity under a given lexical shadow map and interprocedural impure-function set.
pub fn xao_pure_expr_sh_p(expr: Val, sh: Val, impure_fns: Val) -> Val {
    xao_pure_expr_loop_ctx(vec![cons(expr, sh)], impure_fns, None)
}

/// Check expression purity with an empty shadow map and a given interprocedural impure-function set.
pub fn xao_pure_expr_with_p(expr: Val, impure_fns: Val) -> Val {
    xao_pure_expr_loop_ctx(vec![cons(expr, HashMap::new())], impure_fns, None)
}

/// Check expression purity using only built-in pure operators and empty shadowing.
pub fn xao_pure_expr_p(expr: Val) -> Val {
    xao_pure_expr_loop_ctx(vec![cons(expr, HashMap::new())], None, None)
}

/// Return the module qualifier prefix up to and including the last `'/'` of a type key, or `""` when unqualified.
// local
fn xao_key_mod_prefix(k: String) -> String {
    let idx = xao_last_slash(k, al_wrap((k.len() - 1)));
    if (idx < 0) {
        ""
    } else {
        (&k[0..al_wrap((idx + 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    }
}

/// Map struct or ADT variant field specs to their declared type expressions, using `'any` for untyped fields.
// local
fn xao_extract_field_types(fields: Vec<Val>, acc: Val) -> Vec<Val> {
    if fields.is_none() {
        reverse(acc)
    } else {
        let sp = head(fields);
        xao_extract_field_types(tail(fields), cons(
            if (pairp(sp) && al_truthy(&(xao_list_len_eq(sp, 2))) && symbolp(head(sp))) {
                head(tail(sp))
            } else {
                sym("any")
            },
            acc
        ))
    }
}

/// Insert one constructor record into the constructor index, marking conflicting duplicate keys `'ambiguous` so callers fail closed.
// local
fn xao_ctors_put(ctors: Val, key: String, info: Val) -> Val {
    if (!ctors.contains_key(key)) {
        map_put(ctors, key, info)
    } else {
        let prev = ctors.get(key);
        if ((!(al_eq(prev, sym("ambiguous")))) && (prev == info)) {
            ctors
        } else {
            map_put(ctors, key, sym("ambiguous"))
        }
    }
}

/// Index every variant of a `(data ...)` declaration under `pfx` as `#(tname tparams field-types def-al nil)`.
// local
fn xao_ctors_add_variants(vs: Vec<Val>, pfx: String, tname: String, tparams: Val, def_al: Val, ctors: Val) -> Val {
    if vs.is_none() {
        ctors
    } else {
        let v = head(vs);
        if al_truthy(&(xao_non_nil_sym_p(v))) {
            let k = concat(pfx, string_downcase(v.to_string()));
            xao_ctors_add_variants(tail(vs), pfx, tname, tparams, def_al, xao_ctors_put(ctors, k, vec![tname, tparams, None, def_al, None]))
        } else if (pairp(v) && al_truthy(&(xao_proper_list_p(v))) && al_truthy(&(xao_non_nil_sym_p(head(v))))) {
            let k = concat(pfx, string_downcase(head(v).to_string()));
            let ftys = xao_extract_field_types(tail(v), None);
            xao_ctors_add_variants(tail(vs), pfx, tname, tparams, def_al, xao_ctors_put(ctors, k, vec![tname, tparams, ftys, def_al, None]))
        } else {
            xao_ctors_add_variants(tail(vs), pfx, tname, tparams, def_al, ctors)
        }
    }
}

/// Index one `'nominal` struct or ADT entry from `aliases` into the match constructor table.
// local
fn xao_ctors_add_entry(k: String, ent: Val, aliases: Val, ctors: Val) -> Val {
    if (!(vecp(ent) && (ent.len() >= 4) && al_eq(al_at(ent, 0), sym("nominal")))) {
        ctors
    } else {
        let tparams = al_at(ent, 1);
        let raw = al_at(ent, 2);
        let kind = al_at(ent, 3);
        let def_al = (if ((ent.len() > 4) && (!((al_at(ent, 4)).is_none()))) { al_at(ent, 4) } else { aliases });
        if al_eq(kind, sym("newtype")) {
            ctors
        } else if al_eq(kind, sym("struct")) {
            let psets = xao_split_param_sets_loop(tparams, HashMap::new(), HashMap::new());
            let fields = xao_extract_struct_fields_with_aliases(raw, head(psets), def_al);
            let ftys = xao_extract_field_types(fields, None);
            xao_ctors_put(ctors, k, vec![k, tparams, ftys, def_al, true])
        } else {
            xao_ctors_add_variants(raw, xao_key_mod_prefix(k), k, tparams, def_al, ctors)
        }
    }
}

/// Fold over `aliases` keys to populate the ADT variant and struct constructor index for match-binder typing.
// local
fn xao_build_ctors_loop(ks: Vec<Val>, aliases: Val, ctors: Val) -> Val {
    if ks.is_none() {
        ctors
    } else {
        let k = head(ks);
        xao_build_ctors_loop(tail(ks), aliases, (if stringp(k) { xao_ctors_add_entry(k, aliases.get(k), aliases, ctors) } else { ctors }))
    }
}

/// Build the constructor index mapping lowercased variant/struct names (plain and module-qualified) to field-type records.
pub fn xao_build_ctors_from_aliases(aliases: Val) -> Val {
    if aliases.is_none() {
        HashMap::new()
    } else {
        xao_build_ctors_loop(map_keys(aliases), aliases, HashMap::new())
    }
}

/// Recognize the `#(tdecls aliases mod-tdecls taints [ctors])` type-declaration bundle.
// local
fn xao_tdecls_bundle_p(env: Val) -> bool {
    (vecp(env) && ((env.len() >= 4) && al_eq(al_at(env, 0), sym("tdecls"))))
}

/// Unwrap the active type-declaration map from either a bare map or a type-declaration bundle.
// local
fn xao_env_al(env: Val) -> Val {
    if al_truthy(&(xao_tdecls_bundle_p(env))) {
        al_at(env, 1)
    } else {
        env
    }
}

/// Unwrap the module type-declaration table from a type-declaration bundle, or nil.
// local
fn xao_env_mt(env: Val) -> Val {
    if al_truthy(&(xao_tdecls_bundle_p(env))) {
        al_at(env, 2)
    } else {
        None
    }
}

/// Unwrap the declared `int`/`num` taint map (callee return types and struct/ADT field types) from a
/// type-declaration bundle, or an empty map when the environment carries none.
// local
fn xao_env_taints(env: Val) -> Val {
    if al_truthy(&(xao_tdecls_bundle_p(env))) {
        al_at(env, 3)
    } else {
        HashMap::new()
    }
}

/// Unwrap the precomputed ADT/struct constructor index from a type-declaration bundle, or nil if absent.
// local
fn xao_env_ctors(env: Val) -> Val {
    if (al_truthy(&(xao_tdecls_bundle_p(env))) && (env.len() >= 5)) {
        al_at(env, 4)
    } else {
        None
    }
}

/// Pack a type-declaration map, module type-declaration table, declared-taint map and constructor index into one opaque bundle.
// local
fn xao_pack_tdecls(al: Val, mt: Val, taints: Val) -> Val {
    vec![sym("tdecls"), al, mt, taints, xao_build_ctors_from_aliases(al)]
}

/// Inter-procedural impurity fixpoint across top-level def/defun forms with `(type ...)` alias scope `aliases`.
pub fn xao_scan_defuns_impure_pass_mod_a(forms: Vec<Val>, mod_pfx: Val, imp: XaoSymSet, chg: bool, aliases: Val) -> (bool, XaoSymSet) {
    if forms.is_none() {
        cons(chg, imp)
    } else {
        let f = head(forms);
        if (pairp(f) &&
            al_eq(head(f), sym("module")) &&
            (xao_proper_list_len(f) >= 2) &&
            symbolp(head(tail(f)))) {
            let mpfx = string_downcase(head(tail(f)).to_string());
            let mar = xao_collect_and_validate_aliases_with(tail(tail(f)), xao_env_al(aliases), xao_env_mt(aliases));
            let mal = if al_truthy(&(al_at(mar, 0))) {
                xao_pack_tdecls(al_at(mar, 1), al_at(mar, 2), xao_env_taints(aliases))
            } else {
                aliases
            };
            let sub = xao_scan_defuns_impure_pass_mod_a(tail(tail(f)), mpfx, imp, chg, mal);
            xao_scan_defuns_impure_pass_mod_a(tail(forms), mod_pfx, tail(sub), (if al_truthy(&(chg)) { chg } else { head(sub) }), aliases)
        } else if (pairp(f) &&
            al_truthy(&(xao_defun_head_p(head(f)))) &&
            (xao_proper_list_len(f) >= 4) &&
            al_truthy(&(xao_fn_hdr_valid_p(head(tail(f)))))) {
            let fhdr = head(tail(f));
            let fname = xao_fn_hdr_name(fhdr);
            let eparams = xao_fn_hdr_eparams(fhdr);
            let epset = xao_eparams_set(eparams, HashMap::new());
            let tpset = xao_tparams_set(xao_fn_hdr_tparams(fhdr), HashMap::new());
            let tctx = xao_make_tctx_full(epset, xao_env_al(aliases), tpset);
            let qsym = if mod_pfx.is_none() {
                fname
            } else {
                string_to_symbol(concat(mod_pfx, "/", string_downcase(fname.to_string())))
            };
            let params = nth(2, f);
            if (imp.contains_key(fname) && imp.contains_key(qsym)) {
                xao_scan_defuns_impure_pass_mod_a(tail(forms), mod_pfx, imp, chg, aliases)
            } else {
                let (pre, body) = xao_split_def_parts_with(tail(tail(tail(f))), epset);
                let pok = {
                    let (ok, _fps, _rp) = xao_parse_params_with(params, true, true, tpset, tctx);
                    ok
                };
                let sh = (if al_truthy(&(pok)) { xao_shadow_add_params(params, HashMap::new()) } else { HashMap::new() });
                let has_eff = (if (!eparams.is_none()) { true } else { xao_prefix_has_cap_p(pre, epset) });
                if (al_truthy(&(pok)) &&
                    has_eff.is_none() &&
                    al_truthy(&(xao_pure_expr_loop_ctx(xao_push_exprs_sh(body, sh, None), imp, tctx)))) {
                    xao_scan_defuns_impure_pass_mod_a(tail(forms), mod_pfx, imp, chg, aliases)
                } else {
                    xao_scan_defuns_impure_pass_mod_a(tail(forms), mod_pfx, map_put(map_put(imp, fname, true), qsym, true), true, aliases)
                }
            }
        } else {
            xao_scan_defuns_impure_pass_mod_a(tail(forms), mod_pfx, imp, chg, aliases)
        }
    }
}

/// Inter-procedural impurity fixpoint across top-level def/defun forms without pre-collected aliases.
pub fn xao_scan_defuns_impure_pass_mod(forms: Vec<Val>, mod_pfx: Val, imp: XaoSymSet, chg: bool) -> (bool, XaoSymSet) {
    xao_scan_defuns_impure_pass_mod_a(forms, mod_pfx, imp, chg, None)
}

/// Run one top-level pass marking functions with impure bodies in the interprocedural impurity map.
pub fn xao_scan_defuns_impure_pass_a(forms: Vec<Val>, imp: XaoSymSet, chg: bool, aliases: Val) -> (bool, XaoSymSet) {
    xao_scan_defuns_impure_pass_mod_a(forms, None, imp, chg, aliases)
}

/// Run one top-level pass marking functions with impure bodies without alias context.
pub fn xao_scan_defuns_impure_pass(forms: Vec<Val>, imp: XaoSymSet, chg: bool) -> (bool, XaoSymSet) {
    xao_scan_defuns_impure_pass_mod_a(forms, None, imp, chg, None)
}

/// Iterate the interprocedural impurity scan until fixed point or pass cap with alias context `aliases`.
pub fn xao_find_impure_defuns_loop_a(forms: Vec<Val>, imp: XaoSymSet, lim: i64, aliases: Val) -> XaoSymSet {
    if (lim <= 0) {
        imp
    } else {
        let res = xao_scan_defuns_impure_pass_a(forms, imp, None, aliases);
        if head(res).is_none() {
            tail(res)
        } else {
            xao_find_impure_defuns_loop_a(forms, tail(res), al_wrap((lim - 1)), aliases)
        }
    }
}

/// Compute the set of top-level and module-qualified functions that may have side effects under `aliases`.
pub fn xao_find_impure_defuns_with(forms: Vec<Val>, aliases: Val) -> XaoSymSet {
    xao_find_impure_defuns_loop_a(forms, HashMap::new(), 16, aliases)
}

/// Compute the set of top-level and module-qualified functions that may have side effects (auto-collecting top-level aliases).
pub fn xao_find_impure_defuns(forms: Vec<Val>) -> XaoSymSet {
    let ar = xao_collect_and_validate_aliases(forms, HashMap::new());
    xao_find_impure_defuns_loop_a(forms, HashMap::new(), 16, (if al_truthy(&(head(ar))) { tail(ar) } else { None }))
}

