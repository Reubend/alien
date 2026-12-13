// [Alien pure view (rust) | 158 fns, 0 structs | 0 effectful]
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

/// Return true when a lowercased name (without leading `!`) is an FBIP unique container base type.
pub fn xar_t18b_fbip_base_p(nm: String) -> bool {
    al_or(
        xar_str_eq2(nm, "vec", "map"),
        || al_or(
            xar_str_eq2(nm, "record", "strbuf"),
            || al_or(
                xar_str_eq2(nm, "i64-vec", "f64-vec"),
                || al_or(xar_str_eq2(nm, "f32-vec", "i32-vec"), || xar_str_eq2(nm, "u8-vec", "pvec"))
            )
        )
    )
}

/// Return true when `x` is an effect symbol (`!pure`, `!cap`, or `!e`), excluding `!`-prefixed FBIP types.
pub fn xar_t18b_eff_sym_p(x: Val) -> bool {
    if symbolp(x) {
        if (!x.is_none()) {
            {
                let s = string_downcase(x.to_string());
                (
                    (s.len() > 1) &&
                    (
                        (al_at(s, 0) == 33) &&
                        (!(al_truthy(&(xar_t18b_fbip_base_p((&s[1..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))))))
                    )
                )
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Return true when `x` is a trait/impl/constraint effect argument: `!e`, `!pure`, `!cap`, or `(!cap ...)`.
pub fn xar_t18b_eff_arg_p(x: Val) -> bool {
    al_or(
        xar_t18b_eff_sym_p(x),
        || if pairp(x) {
            (if al_truthy(&(xar_proper_list_p(x))) { xar_all_p(x, xar_t18b_eff_sym_p) } else { None })
        } else {
            None
        }
    )
}

/// Remove all effect arguments from a trait target, supertrait, or constraint argument list.
pub fn xar_t18b_strip_eff_args(xs: Val) -> Val {
    xar_filter(
        xs,
        (|x| {
            (!al_truthy(&(xar_t18b_eff_arg_p(x))))
        })
    )
}

/// Recognize a parameterized impl parameter list, including T18B `!e` effect vars and `:where` tails.
pub fn xar_t18b_impl_cons_shape_p(x: Val) -> bool {
    if pairp(x) {
        (if al_truthy(&(xar_proper_list_p(x))) { xar_t18b_impl_cons_tail_p(x) } else { None })
    } else {
        None
    }
}

/// Walk a parameterized impl header list, validating bare params, shorthand groups, and an optional `:where` tail.
// local
fn xar_t18b_impl_cons_tail_p(xs: Val) -> bool {
    if xs.is_none() {
        true
    } else if (!pairp(xs)) {
        None
    } else if al_eq(head(xs), sym(":where")) {
        if pairp(tail(xs)) {
            xar_all_p(
                tail(xs),
                (|c| {
                    if pairp(c) {
                        (if al_truthy(&(xar_proper_list_p(c))) { (symbolp(head(c)) && pairp(tail(c))) } else { None })
                    } else {
                        None
                    }
                })
            )
        } else {
            None
        }
    } else if (symbolp(head(xs)) && (!al_truthy(&(xar_t15_keyword_p(head(xs)))))) {
        xar_t18b_impl_cons_tail_p(tail(xs))
    } else if (pairp(head(xs)) &&
        al_truthy(&(xar_proper_list_p(head(xs)))) &&
        symbolp(head(head(xs))) &&
        al_truthy(&(xar_all_syms_p(tail(head(xs)))))) {
        xar_t18b_impl_cons_tail_p(tail(xs))
    } else {
        None
    }
}

/// Extract normalized non-effect type parameters from a parameterized impl header, stopping at `:where`.
pub fn xar_t18b_impl_params(f: Val) -> Val {
    if (!al_truthy(&(xar_t15_param_impl_p(f)))) {
        None
    } else {
        xar_t18b_impl_params_loop(head(tail(f)), None)
    }
}

/// Collect normalized `(var Trait...)` impl type-parameter entries while skipping `!e` and stopping at `:where`.
// local
fn xar_t18b_impl_params_loop(xs: Val, acc: Val) -> Val {
    if (!pairp(xs)) {
        reverse(acc)
    } else if al_eq(head(xs), sym(":where")) {
        reverse(acc)
    } else if al_truthy(&(xar_t18b_eff_sym_p(head(xs)))) {
        xar_t18b_impl_params_loop(tail(xs), acc)
    } else {
        xar_t18b_impl_params_loop(tail(xs), cons((if pairp(head(xs)) { head(xs) } else { vec![head(xs)] }), acc))
    }
}

/// Recognize a `(dyn <spec>)` existential type expression.
pub fn xar_t18b_dyn_type_p(ty: Val) -> bool {
    if pairp(ty) {
        if al_truthy(&(xar_proper_list_p(ty))) {
            (
                symbolp(head(ty)) &&
                (
                    (string_downcase(head(ty).to_string()) == "dyn") &&
                    (pairp(tail(ty)) && tail(tail(ty)).is_none())
                )
            )
        } else {
            None
        }
    } else {
        None
    }
}

/// Recognize a `(pack-dyn <spec> <expr>)` existential coercion form.
pub fn xar_t18b_pack_dyn_p(e: Val) -> bool {
    if pairp(e) {
        if al_truthy(&(xar_proper_list_p(e))) {
            (
                symbolp(head(e)) &&
                (
                    (string_downcase(head(e).to_string()) == "pack-dyn") &&
                    (pairp(tail(e)) && (pairp(tail(tail(e))) && tail(tail(tail(e))).is_none()))
                )
            )
        } else {
            None
        }
    } else {
        None
    }
}

/// Recognize renderer-internal T18B `dyn` pack and call markers.
pub fn xar_t18b_dyn_form_p(h: String) -> bool {
    xar_str_eq2(h, "__xar_t18b_dyn_pack", "__xar_t18b_dyn_call")
}

/// Return the inferred Alien type carried by a `__xar_t18b_dyn_pack` or `__xar_t18b_dyn_call` marker.
pub fn xar_t18b_marker_ty(e: Val) -> Val {
    if (pairp(e) && symbolp(head(e)) && pairp(tail(e)) && pairp(head(tail(e)))) {
        let hn = head(e).to_string();
        let meta = head(tail(e));
        if (hn == "__xar_t18b_dyn_pack") {
            nth(3, meta)
        } else if (hn == "__xar_t18b_dyn_call") {
            nth(4, meta)
        } else {
            None
        }
    } else {
        None
    }
}

/// Walk child expressions of a `__xar_t18b_dyn_pack` or `__xar_t18b_dyn_call` inside `xar-t15-expr`.
pub fn xar_t18b_walk_t15_dyn(x: Val, walk_fn: Val) -> Val {
    (cons(head(x), cons(head(tail(x)), xar_map_list(tail(tail(x)), walk_fn))), xar_t18b_marker_ty(x))
}

/// Recognize an associated-type binding `(= (Assoc) T)` inside a `dyn` spec.
// local
fn xar_t18b_dyn_assoc_p(x: Val) -> bool {
    if pairp(x) {
        if al_truthy(&(xar_proper_list_p(x))) {
            if al_eq(head(x), sym("=")) {
                if (xar_proper_list_len(x) == 3) {
                    if pairp(head(tail(x))) {
                        if al_truthy(&(xar_proper_list_p(head(tail(x))))) {
                            (symbolp(caar(tail(x))) && tail(head(tail(x))).is_none())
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

/// Check whether an effect argument list contains the forbidden `!dyn` capability.
// local
fn xar_t18b_has_bang_dyn_p(e: Val) -> bool {
    if symbolp(e) {
        (string_downcase(e.to_string()) == "!dyn")
    } else if pairp(e) {
        al_or(xar_t18b_has_bang_dyn_p(head(e)), || xar_t18b_has_bang_dyn_p(tail(e)))
    } else {
        None
    }
}

/// Partition trailing items of `(Trait E ... (= (Assoc) T) ...)` into effect args and assoc bindings.
// local
fn xar_t18b_parse_dyn_items(xs: Val, effs: Val, assocs: Val) -> Val {
    if xs.is_none() {
        (true, reverse(effs), reverse(assocs), "")
    } else if al_truthy(&(xar_t18b_dyn_assoc_p(head(xs)))) {
        let a = head(xs);
        xar_t18b_parse_dyn_items(tail(xs), effs, cons(cons(caar(tail(a)), nth(2, a)), assocs))
    } else if al_truthy(&(xar_t18b_eff_arg_p(head(xs)))) {
        if al_truthy(&(xar_t18b_has_bang_dyn_p(head(xs)))) {
            (None, None, None, "!dyn is not a valid effect argument")
        } else {
            xar_t18b_parse_dyn_items(tail(xs), cons(head(xs), effs), assocs)
        }
    } else {
        (None, None, None, concat("invalid dyn argument ", format_sexp(head(xs))))
    }
}

/// Parse a `dyn-spec` (`Trait` or `(Trait E ... (= (Assoc) T) ...)`) into `(values ok trait-sym effs assocs err)`.
pub fn xar_t18b_parse_dyn_spec(spec: Val) -> Val {
    if (symbolp(spec) && (!spec.is_none()) && (!(al_eq(spec, true)))) {
        (true, spec, None, None, "")
    } else if (pairp(spec) &&
        al_truthy(&(xar_proper_list_p(spec))) &&
        symbolp(head(spec)) &&
        (!head(spec).is_none())) {
        let (ok, effs, assocs, err) = xar_t18b_parse_dyn_items(tail(spec), None, None);
        (ok, head(spec), effs, assocs, err)
    } else {
        (None, None, None, None, concat("malformed dyn spec ", format_sexp(spec)))
    }
}

/// Build a lowercased `assoc-name -> type` lookup map from parsed `dyn` associated-type bindings.
pub fn xar_t18b_assoc_bind_map(assocs: Val, acc: Val) -> Val {
    if (!pairp(assocs)) {
        acc
    } else {
        xar_t18b_assoc_bind_map(tail(assocs), map_put(acc, string_downcase(head(head(assocs)).to_string()), tail(head(assocs))))
    }
}

/// Return the list of erased effect-parameter symbols recorded on a trait form, or `nil`.
pub fn xar_t18b_trait_effs(f: Val) -> Val {
    if (!(pairp(f) && pairp(tail(tail(f))))) {
        None
    } else {
        let hit = head(xar_filter(
            tail(tail(f)),
            (|x| {
                (pairp(x) && (symbolp(head(x)) && (head(x).to_string() == ":alien-eff-params")))
            })
        ));
        if hit.is_none() {
            None
        } else {
            tail(hit)
        }
    }
}

/// Format a sanitized single-line effect-parameter comment for a trait declaration, or `""` when none were erased.
pub fn xar_t18b_trait_eff_comment(f: Val, pfx: String) -> String {
    let es = xar_t18b_trait_effs(f);
    if es.is_none() {
        ""
    } else {
        let raw = string_join(
            xar_map_list(
                es,
                (|e| {
                    e.to_string()
                })
            ),
            " "
        );
        let is_blk = (pfx == " * ");
        concat(pfx, "Effects: ", xar_cpp_sanitize_comment(raw, is_blk), "\n")
    }
}

/// Return true when a trait form was marked `(:alien-t18b-dyn)` by the T18B pre-pass.
pub fn xar_t18b_trait_is_dyn_p(f: Val) -> bool {
    (
        pairp(f) &&
        (
            pairp(tail(tail(f))) &&
            (!((head(xar_filter(
                tail(tail(f)),
                (|x| {
                    (pairp(x) && (symbolp(head(x)) && (head(x).to_string() == ":alien-t18b-dyn")))
                })
            ))).is_none()))
        )
    )
}

/// Return true when a trait form resolved via `tkey` in `stbl` is marked `(:alien-t18b-dyn)`.
pub fn xar_t18b_tkey_is_dyn_p(tkey: String, stbl: Val) -> bool {
    let tf = xar_trait_form_of(tkey, stbl);
    (if (!tf.is_none()) { xar_t18b_trait_is_dyn_p(tf) } else { None })
}

/// Return true when a raw method name in `env`/`stbl` belongs to a dyn-used trait.
pub fn xar_t18b_method_is_dyn_p(raw: String, env: Val, stbl: Val) -> bool {
    if stbl.is_none() {
        None
    } else {
        let (tl, _mlow) = xar_method_trait_in(raw, env, stbl);
        (if (!tl.is_none()) { xar_t18b_tkey_is_dyn_p(tl, stbl) } else { None })
    }
}

/// Collect all methods of trait `tkey` and its transitive supertraits in canonical DFS pre-order
/// (first-visit deduplication per Design Section 4.3), returning `((owner-tkey . method-decl) ...)`.
pub fn xar_t18b_dyn_all_methods(tkey: String, stbl: Val) -> Val {
    let (ms, _seen) = xar_t18b_dyn_methods_dfs(tkey, stbl, HashMap::new(), None);
    reverse(ms)
}

/// Recursive DFS pre-order collector over a trait and its `:super` headers using `stbl`.
// local
fn xar_t18b_dyn_methods_dfs(tkey: String, stbl: Val, seen: Val, acc: Val) -> Val {
    if (tkey.is_none() || seen.contains_key(tkey)) {
        (acc, seen)
    } else {
        let tf = xar_trait_form_of(tkey, stbl);
        if tf.is_none() {
            (acc, map_put(seen, tkey, true))
        } else {
            let seen1 = map_put(seen, tkey, true);
            let acc1 = xar_t18b_add_owner_methods(tkey, xar_trait_methods(tf), acc);
            let skeys = xar_map_list(
                xar_trait_super_raws(tf),
                (|r| {
                    xar_t18b_resolve_key_in_mod(r, xar_key_mod(tkey), stbl)
                })
            );
            xar_t18b_dyn_methods_supers(skeys, stbl, seen1, acc1)
        }
    }
}

/// Prepend `(owner-tkey . method-decl)` pairs onto `acc` in declaration order.
// local
fn xar_t18b_add_owner_methods(tkey: String, ms: Val, acc: Val) -> Val {
    if ms.is_none() {
        acc
    } else {
        xar_t18b_add_owner_methods(tkey, tail(ms), cons(cons(tkey, head(ms)), acc))
    }
}

/// Visit supertrait keys left-to-right for `xar-t18b-dyn-methods-dfs`.
// local
fn xar_t18b_dyn_methods_supers(skeys: Val, stbl: Val, seen: Val, acc: Val) -> Val {
    if skeys.is_none() {
        (acc, seen)
    } else {
        let (acc1, seen1) = xar_t18b_dyn_methods_dfs(head(skeys), stbl, seen, acc);
        xar_t18b_dyn_methods_supers(tail(skeys), stbl, seen1, acc1)
    }
}

/// Resolve a supertrait name relative to `tmod` in `stbl`.
// local
fn xar_t18b_resolve_key_in_mod(raw: String, tmod: Val, stbl: Val) -> String {
    let low = string_downcase(raw);
    if (bytes_find_byte(low, 0, 47) >= 0) {
        low
    } else if ((!tmod.is_none()) && (!((xar_trait_form_of(concat(tmod, "/", low), stbl)).is_none()))) {
        concat(tmod, "/", low)
    } else {
        low
    }
}

/// Fast AST scan returning true when `forms` contains any T18B trait effect, impl effect, `:where` effect,
/// `(dyn ...)`, or `(pack-dyn ...)` construct.
pub fn xar_t18b_active_p(todo: Val) -> bool {
    if (!pairp(todo)) {
        None
    } else {
        let x = head(todo);
        let rest = tail(todo);
        if (!pairp(x)) {
            xar_t18b_active_p(rest)
        } else if (symbolp(head(x)) && al_truthy(&(xar_str_eq2(head(x).to_string(), "quote", "quasiquote")))) {
            xar_t18b_active_p(rest)
        } else if (al_truthy(&(xar_t18b_dyn_type_p(x))) || al_truthy(&(xar_t18b_pack_dyn_p(x)))) {
            true
        } else if (al_truthy(&(xar_trait_form_p(x))) && al_truthy(&(xar_t18b_trait_has_eff_p(x)))) {
            true
        } else if (al_truthy(&(xar_impl_form_p(x))) && al_truthy(&(xar_t18b_impl_has_eff_p(x)))) {
            true
        } else if (symbolp(head(x)) &&
            al_truthy(&(xar_t15_def_head_p(head(x)))) &&
            pairp(tail(x)) &&
            al_truthy(&(xar_t18b_hdr_has_where_eff_p(head(tail(x)))))) {
            true
        } else {
            xar_t18b_active_p(xar_push_list_rev(x, rest))
        }
    }
}

/// Check whether a trait header or `:super` spec carries any effect parameter or effect argument.
// local
fn xar_t18b_trait_has_eff_p(f: Val) -> bool {
    al_or(
        if pairp(head(tail(f))) {
            xar_t18b_any_p(tail(head(tail(f))), xar_t18b_eff_sym_p)
        } else {
            None
        },
        || xar_t18b_any_p(xar_trait_supers(f), (|s| {
            (if pairp(s) { xar_t18b_any_p(tail(s), xar_t18b_eff_arg_p) } else { None })
        }))
    )
}

/// Check whether any list element satisfies predicate `pred`.
// local
fn xar_t18b_any_p(xs: Val, pred: Val) -> bool {
    if (!pairp(xs)) {
        None
    } else if al_truthy(&(pred(head(xs)))) {
        true
    } else {
        xar_t18b_any_p(tail(xs), pred)
    }
}

/// Check whether an impl form carries effect parameters, `:where`, or target effect arguments.
// local
fn xar_t18b_impl_has_eff_p(f: Val) -> bool {
    al_or(
        xar_t18b_any_p(xar_t15_impl_types(f), xar_t18b_eff_arg_p),
        || if al_truthy(&(xar_t15_param_impl_p(f))) {
            xar_t18b_any_p(head(tail(f)), (|p| {
                (if al_eq(p, sym(":where")) { true } else { xar_t18b_eff_sym_p(p) })
            }))
        } else {
            None
        }
    )
}

/// Check whether a `def` header's `:where` tail carries any effect argument.
// local
fn xar_t18b_hdr_has_where_eff_p(hdr: Val) -> bool {
    let cs = xar_t15_where(hdr);
    if (!cs.is_none()) {
        xar_t18b_any_p(cs, (|c| {
            if pairp(c) {
                (if (!(al_eq(head(c), sym("=")))) { xar_t18b_any_p(tail(c), xar_t18b_eff_arg_p) } else { None })
            } else {
                None
            }
        }))
    } else {
        None
    }
}

/// Attach lexical module scope to a raw declaration name unless already slash-qualified.
// local
fn xar_t18b_scope_key(scope: String, raw: String) -> String {
    let low = string_downcase(raw);
    if ((scope == "") || (bytes_find_byte(low, 0, 47) >= 0)) {
        low
    } else {
        concat(scope, "/", low)
    }
}

/// Resolve a trait name within `scope` against an indexed trait map `tmap`.
// local
fn xar_t18b_resolve_tkey(raw: String, scope: String, tmap: Val) -> String {
    let low = string_downcase(raw);
    let loc = (if (scope == "") { low } else { concat(scope, "/", low) });
    if (bytes_find_byte(low, 0, 47) >= 0) {
        low
    } else if tmap.contains_key(loc) {
        loc
    } else {
        low
    }
}

/// Index every `trait` form in `forms` (including inside inline modules) by canonical scope key.
// local
fn xar_t18b_index_traits(forms: Val, scope: String, acc: Val) -> Val {
    if (!pairp(forms)) {
        acc
    } else {
        let f = head(forms);
        if (pairp(f) &&
            symbolp(head(f)) &&
            (head(f).to_string() == "module") &&
            pairp(tail(f)) &&
            symbolp(head(tail(f)))) {
            xar_t18b_index_traits(tail(forms), scope, xar_t18b_index_traits(tail(tail(f)), xar_t18b_scope_key(scope, head(tail(f)).to_string()), acc))
        } else if al_truthy(&(xar_trait_form_p(f))) {
            let (traw, _tv) = xar_trait_hdr(f);
            xar_t18b_index_traits(tail(forms), scope, map_put(acc, xar_t18b_scope_key(scope, traw), f))
        } else {
            xar_t18b_index_traits(tail(forms), scope, acc)
        }
    }
}

/// Value type parameters of a trait header (with effect parameters removed).
// local
fn xar_t18b_trait_vparams(tf: Val) -> Val {
    if pairp(head(tail(tf))) {
        xar_filter(
            tail(head(tail(tf))),
            (|p| {
                (!al_truthy(&(xar_t18b_eff_sym_p(p))))
            })
        )
    } else {
        None
    }
}

/// Effect parameter symbols of a trait header.
// local
fn xar_t18b_trait_eparams(tf: Val) -> Val {
    if pairp(head(tail(tf))) {
        xar_filter(tail(head(tail(tf))), xar_t18b_eff_sym_p)
    } else {
        None
    }
}

/// True when trait `tf` stays a Wave-T15 trait after effect erasure (>= 2 value params or >= 1 associated type).
// local
fn xar_t18b_trait_is_t15_p(tf: Val) -> bool {
    ((!tf.is_none()) && (pairp(tail(xar_t18b_trait_vparams(tf))) || pairp(xar_t15_assocs(tf))))
}

/// Check whether raw type expression `ty` mentions lowercased symbol `tv` outside associated-type projections in `aset`.
// local
fn xar_t18b_ty_mentions_p(ty: Val, tv: String, aset: Val) -> bool {
    if symbolp(ty) {
        let (_b, nm) = xar_strip_bang(string_downcase(ty.to_string()));
        (nm == tv)
    } else if (pairp(ty) &&
        symbolp(head(ty)) &&
        (!aset.is_none()) &&
        aset.contains_key(string_downcase(head(ty).to_string()))) {
        None
    } else if pairp(ty) {
        al_or(xar_t18b_ty_mentions_p(head(ty), tv, aset), || xar_t18b_ty_mentions_p(tail(ty), tv, aset))
    } else {
        None
    }
}

/// Check object safety rules O2 and O3 on each method of trait `tf` with Self variable `tv` and assoc set `aset`.
// local
fn xar_t18b_chk_methods_safe(ms: Val, tv: String, aset: Val) -> String {
    if (!pairp(ms)) {
        ""
    } else {
        let d = head(ms);
        let (mraw, params, has_ret, ret) = xar_trait_method_parts(d);
        if (!pairp(params)) {
            concat("method ", mraw, " does not take Self as its first parameter")
        } else {
            let (_p0, ht0, ty0) = xar_split_typed_item(head(params));
            if (!(al_truthy(&(ht0)) && symbolp(ty0) && (string_downcase(ty0.to_string()) == tv))) {
                concat("method ", mraw, " does not take Self as its first parameter")
            } else if al_truthy(&(xar_t18b_any_p(tail(params), (|p| {
                let (_pn, htp, typ) = xar_split_typed_item(p);
                (if al_truthy(&(htp)) { xar_t18b_ty_mentions_p(typ, tv, aset) } else { None })
            })))) {
                concat("method ", mraw, " mentions Self outside its receiver")
            } else if (al_truthy(&(has_ret)) && al_truthy(&(xar_t18b_ty_mentions_p(ret, tv, aset)))) {
                concat("method ", mraw, " mentions Self outside its receiver")
            } else {
                xar_t18b_chk_methods_safe(tail(ms), tv, aset)
            }
        }
    }
}

/// Validate object safety (O1-O4) for trait `tkey` and its transitive supertraits; returns `""` on ok or error reason.
// local
fn xar_t18b_chk_obj_safe(tkey: String, tmap: Val, seen: Val) -> String {
    if seen.contains_key(tkey) {
        ""
    } else {
        let tf = tmap.get(tkey);
        if tf.is_none() {
            ""
        } else {
            let vps = xar_t18b_trait_vparams(tf);
            if (!(pairp(vps) && tail(vps).is_none())) {
                concat("it has ", xar_proper_list_len(vps).to_string(), " type parameters (dyn needs exactly one)")
            } else {
                let tv = string_downcase(head(vps).to_string());
                let as_ = xar_t18b_trait_all_assocs(tkey, tmap, HashMap::new(), None);
                let aset = xar_tparam_strs_to_set(
                    xar_map_list(
                        as_,
                        (|a| {
                            string_downcase(a.to_string())
                        })
                    ),
                    HashMap::new()
                );
                let merr = xar_t18b_chk_methods_safe(xar_trait_methods(tf), tv, aset);
                if (merr.len() > 0) {
                    merr
                } else {
                    xar_t18b_chk_supers_safe(xar_trait_super_raws(tf), al_or(xar_key_mod(tkey), || ""), tmap, map_put(seen, tkey, true))
                }
            }
        }
    }
}

/// Validate object safety on every supertrait in `raws`.
// local
fn xar_t18b_chk_supers_safe(raws: Val, scope: String, tmap: Val, seen: Val) -> String {
    if (!pairp(raws)) {
        ""
    } else {
        let sk = xar_t18b_resolve_tkey(head(raws), scope, tmap);
        let err = xar_t18b_chk_obj_safe(sk, tmap, seen);
        if (err.len() > 0) {
            concat("supertrait ", head(raws), " is not object safe (", err, ")")
        } else {
            xar_t18b_chk_supers_safe(tail(raws), scope, tmap, seen)
        }
    }
}

/// Collect all associated-type names declared on `tkey` and its transitive supertraits.
// local
fn xar_t18b_trait_all_assocs(tkey: String, tmap: Val, seen: Val, acc: Val) -> Val {
    if seen.contains_key(tkey) {
        acc
    } else {
        let tf = tmap.get(tkey);
        if tf.is_none() {
            acc
        } else {
            let seen1 = map_put(seen, tkey, true);
            let acc1 = xar_rev_append(
                xar_map_list(
                    xar_t15_assocs(tf),
                    (|a| {
                        head(tail(a))
                    })
                ),
                acc
            );
            let scope = al_or(xar_key_mod(tkey), || "");
            xar_t18b_trait_all_assocs_supers(xar_trait_super_raws(tf), scope, tmap, seen1, acc1)
        }
    }
}

/// Accumulate associated types across supertrait names.
// local
fn xar_t18b_trait_all_assocs_supers(raws: Val, scope: String, tmap: Val, seen: Val, acc: Val) -> Val {
    if (!pairp(raws)) {
        acc
    } else {
        let sk = xar_t18b_resolve_tkey(head(raws), scope, tmap);
        xar_t18b_trait_all_assocs_supers(tail(raws), scope, tmap, seen, xar_t18b_trait_all_assocs(sk, tmap, seen, acc))
    }
}

/// Mark `tkey` and all its transitive supertraits in `dset` as dyn-used.
// local
fn xar_t18b_mark_dyn_closure(tkey: String, tmap: Val, dset: Val) -> Val {
    if dset.contains_key(tkey) {
        dset
    } else {
        let tf = tmap.get(tkey);
        let dset1 = map_put(dset, tkey, true);
        if tf.is_none() {
            dset1
        } else {
            xar_t18b_mark_dyn_supers(xar_trait_super_raws(tf), al_or(xar_key_mod(tkey), || ""), tmap, dset1)
        }
    }
}

/// Mark every supertrait in `raws` as dyn-used.
// local
fn xar_t18b_mark_dyn_supers(raws: Val, scope: String, tmap: Val, dset: Val) -> Val {
    if (!pairp(raws)) {
        dset
    } else {
        xar_t18b_mark_dyn_supers(tail(raws), scope, tmap, xar_t18b_mark_dyn_closure(xar_t18b_resolve_tkey(head(raws), scope, tmap), tmap, dset))
    }
}

/// Validate one `dyn-spec` and register its trait (and supertraits) in `dset`. As in the compiler, a `(dyn X)` list
/// whose `X` names no declared trait (a binding of a variable named `dyn`) is not a dyn type and is skipped.
// local
fn xar_t18b_validate_dyn_spec(spec: Val, scope: String, lang: String, tmap: Val, dset: Val) -> Val {
    let (ok, tsym, _effs, assocs, err) = xar_t18b_parse_dyn_spec(spec);
    if ((!al_truthy(&(ok))) ||
        (!(tmap.contains_key(xar_t18b_resolve_tkey(tsym.to_string(), scope, tmap))))) {
        dset
    } else {
        let tkey = xar_t18b_resolve_tkey(tsym.to_string(), scope, tmap);
        let oerr = xar_t18b_chk_obj_safe(tkey, tmap, HashMap::new());
        if (oerr.len() > 0) {
            panic!("{}", concat("render: (dyn ", tsym.to_string(), ") is not supported in ", lang, ": trait ", tsym.to_string(), " is not object safe (", oerr, ")"));
        } else {
            let all_as = xar_t18b_trait_all_assocs(tkey, tmap, HashMap::new(), None);
            let bmap = xar_t18b_assoc_bind_map(assocs, HashMap::new());
            let miss = xar_filter(
                all_as,
                (|a| {
                    (!bmap.contains_key(string_downcase(a.to_string())))
                })
            );
            if pairp(miss) {
                panic!("{}", concat("render: (dyn ", tsym.to_string(), ") is not supported in ", lang, ": must bind associated type ", head(miss).to_string()));
            } else {
                xar_t18b_mark_dyn_closure(tkey, tmap, dset)
            }
        }
    }
}

/// Scan `forms` for all `(dyn ...)` and `(pack-dyn ...)` sites, validating object safety and building `dset`.
// local
fn xar_t18b_collect_dyn_traits(forms: Val, scope: String, lang: String, tmap: Val, dset: Val) -> Val {
    if (!pairp(forms)) {
        dset
    } else {
        let x = head(forms);
        let rest = tail(forms);
        if (!pairp(x)) {
            xar_t18b_collect_dyn_traits(rest, scope, lang, tmap, dset)
        } else if (symbolp(head(x)) && al_truthy(&(xar_str_eq2(head(x).to_string(), "quote", "quasiquote")))) {
            xar_t18b_collect_dyn_traits(rest, scope, lang, tmap, dset)
        } else if (symbolp(head(x)) &&
            (head(x).to_string() == "module") &&
            pairp(tail(x)) &&
            symbolp(head(tail(x)))) {
            xar_t18b_collect_dyn_traits(rest, scope, lang, tmap, xar_t18b_collect_dyn_traits(tail(tail(x)), xar_t18b_scope_key(scope, head(tail(x)).to_string()), lang, tmap, dset))
        } else if al_truthy(&(xar_t18b_dyn_type_p(x))) {
            xar_t18b_collect_dyn_traits(rest, scope, lang, tmap, xar_t18b_validate_dyn_spec(head(tail(x)), scope, lang, tmap, dset))
        } else if al_truthy(&(xar_t18b_pack_dyn_p(x))) {
            let d1 = xar_t18b_validate_dyn_spec(head(tail(x)), scope, lang, tmap, dset);
            xar_t18b_collect_dyn_traits(cons(nth(2, x), rest), scope, lang, tmap, d1)
        } else {
            xar_t18b_collect_dyn_traits(xar_push_list_rev(x, rest), scope, lang, tmap, dset)
        }
    }
}

/// Remove erased effect variables in `evset` from a function's capability/effect clause, keeping concrete caps.
// local
fn xar_t18b_strip_evset_from_cap(c0: Val, evset: Val) -> Val {
    if symbolp(c0) {
        if evset.contains_key(string_downcase(c0.to_string())) {
            (None, None)
        } else {
            (true, c0)
        }
    } else if (pairp(c0) && al_truthy(&(xar_proper_list_p(c0)))) {
        let kept = xar_filter(
            c0,
            (|x| {
                (!(symbolp(x) && evset.contains_key(string_downcase(x.to_string()))))
            })
        );
        if kept.is_none() {
            (None, None)
        } else if tail(kept).is_none() {
            (true, head(kept))
        } else {
            (true, kept)
        }
    } else {
        (true, c0)
    }
}

/// Strip erased trait/impl effect variables `evset` from a `def` form's header capability clause.
// local
fn xar_t18b_erase_def_effvars(d: Val, evset: Val) -> Val {
    if (evset.is_none() ||
        (!(pairp(d) && al_truthy(&(xar_t15_def_head_p(head(d)))) && pairp(tail(tail(d)))))) {
        d
    } else {
        let rest = tail(tail(tail(d)));
        let has_ret = if pairp(rest) {
            if symbolp(head(rest)) {
                if al_truthy(&(xar_str_eq2(head(rest).to_string(), "->", "|->|"))) {
                    pairp(tail(rest))
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        };
        let after = (if al_truthy(&(has_ret)) { tail(tail(rest)) } else { rest });
        if (pairp(after) && al_truthy(&(xar_cap_spec_valid_ev_p(head(after), evset)))) {
            let (keep, nc) = xar_t18b_strip_evset_from_cap(head(after), evset);
            let tail_2 = (if al_truthy(&(keep)) { cons(nc, tail(after)) } else { tail(after) });
            let nrest = (if al_truthy(&(has_ret)) { cons(head(rest), cons(head(tail(rest)), tail_2)) } else { tail_2 });
            cons(head(d), cons(head(tail(d)), cons(nth(2, d), nrest)))
        } else {
            d
        }
    }
}

/// Erase effect arguments from one `:super` specification (single header or list of headers).
// local
fn xar_t18b_erase_super_spec(sp: Val) -> Val {
    if (pairp(sp) && symbolp(head(sp))) {
        cons(head(sp), xar_t18b_strip_eff_args(tail(sp)))
    } else if (pairp(sp) && al_truthy(&(xar_proper_list_p(sp)))) {
        xar_map_list(
            sp,
            (|h| {
                if (pairp(h) && symbolp(head(h))) {
                    cons(head(h), xar_t18b_strip_eff_args(tail(h)))
                } else {
                    h
                }
            })
        )
    } else {
        sp
    }
}

/// Rewrite trait body entries: strip effect args from `:super` and strip trait effect vars from method clauses.
// local
fn xar_t18b_erase_trait_body(xs: Val, evset: Val, acc: Val) -> Val {
    if (!pairp(xs)) {
        reverse(acc)
    } else if (symbolp(head(xs)) && (string_downcase(head(xs).to_string()) == ":super") && pairp(tail(xs))) {
        xar_t18b_erase_trait_body(tail(tail(xs)), evset, cons(xar_t18b_erase_super_spec(head(tail(xs))), cons(head(xs), acc)))
    } else if (pairp(head(xs)) &&
        al_truthy(&(xar_t15_def_head_p(head(head(xs))))) &&
        pairp(tail(tail(head(xs))))) {
        xar_t18b_erase_trait_body(tail(xs), evset, cons(xar_t18b_erase_def_effvars(head(xs), evset), acc))
    } else {
        xar_t18b_erase_trait_body(tail(xs), evset, cons(head(xs), acc))
    }
}

/// Rewrite a trait declaration: erase header effect params, record `(:alien-eff-params ...)` and `(:alien-t18b-dyn)`.
// local
fn xar_t18b_erase_trait(f: Val, scope: String, dset: Val) -> Val {
    let (traw, _tv) = xar_trait_hdr(f);
    let tkey = xar_t18b_scope_key(scope, traw);
    let vps = xar_t18b_trait_vparams(f);
    let eps = xar_t18b_trait_eparams(f);
    let evset = if eps.is_none() {
        None
    } else {
        xar_tparam_strs_to_set(
            xar_map_list(
                eps,
                (|e| {
                    string_downcase(e.to_string())
                })
            ),
            HashMap::new()
        )
    };
    let nhdr = (if pairp(head(tail(f))) { cons(head(head(tail(f))), vps) } else { head(tail(f)) });
    let nbody0 = xar_t18b_erase_trait_body(tail(tail(f)), evset, None);
    let nbody1 = if eps.is_none() {
        nbody0
    } else {
        xar_append_fast(nbody0, vec![cons(string_to_symbol(":alien-eff-params"), eps)])
    };
    let nbody = if dset.contains_key(tkey) {
        xar_append_fast(nbody1, vec![vec![string_to_symbol(":alien-t18b-dyn")]])
    } else {
        nbody1
    };
    cons(head(f), cons(nhdr, nbody))
}

/// Split a list at `:where` into `(values before after-where)`.
// local
fn xar_t18b_split_where(xs: Val, acc: Val) -> Val {
    if (!pairp(xs)) {
        (reverse(acc), None)
    } else if al_eq(head(xs), sym(":where")) {
        (reverse(acc), tail(xs))
    } else {
        xar_t18b_split_where(tail(xs), cons(head(xs), acc))
    }
}

/// Erase effect arguments from every non-equality constraint in a `:where` list.
// local
fn xar_t18b_erase_where(cs: Val) -> Val {
    xar_map_list(
        cs,
        (|c| {
            if (pairp(c) && symbolp(head(c)) && (!(al_eq(head(c), sym("="))))) {
                cons(head(c), xar_t18b_strip_eff_args(tail(c)))
            } else {
                c
            }
        })
    )
}

/// Check whether a single erased `:where` constraint `(Trait v)` can fold into shorthand on a declared param `v`.
// local
fn xar_t18b_foldable_unary_c_p(c: Val, pset: Val, scope: String, tmap: Val, allow_t15: Val) -> bool {
    if pairp(c) {
        if symbolp(head(c)) {
            if (!(al_eq(head(c), sym("=")))) {
                if pairp(tail(c)) {
                    if tail(tail(c)).is_none() {
                        if symbolp(head(tail(c))) {
                            if pset.contains_key(string_downcase(head(tail(c)).to_string())) {
                                if al_truthy(&(allow_t15)) {
                                    allow_t15
                                } else {
                                    {
                                        let tf = tmap.get(xar_t18b_resolve_tkey(head(c).to_string(), scope, tmap));
                                        (!al_truthy(&(xar_t18b_trait_is_t15_p(tf))))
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

/// Add trait `tr` to parameter `v`'s shorthand constraint list in `ps`.
// local
fn xar_t18b_add_shorthand_c(ps: Val, vlow: String, tr: Val) -> Val {
    xar_map_list(
        ps,
        (|p| {
            let pn = xar_tparam_elt_name(p);
            let cur = (if pairp(p) { p } else { vec![p] });
            if (pn == vlow) {
                xar_append_fast(cur, vec![tr])
            } else {
                p
            }
        })
    )
}

/// Fold every unary `:where` constraint in `cs` onto the matching parameter in `ps`.
// local
fn xar_t18b_fold_where_into_params(ps: Val, cs: Val) -> Val {
    if (!pairp(cs)) {
        ps
    } else {
        let c = head(cs);
        xar_t18b_fold_where_into_params(xar_t18b_add_shorthand_c(ps, string_downcase(head(tail(c)).to_string()), head(c)), tail(cs))
    }
}

/// Rewrite a generic `def` header: erase effect arguments from `:where`, folding pure-unary non-T15 constraints into shorthand.
// local
fn xar_t18b_erase_def_hdr(hdr: Val, scope: String, tmap: Val) -> Val {
    if (!pairp(hdr)) {
        hdr
    } else {
        let (ps0, cs0) = xar_t18b_split_where(tail(hdr), None);
        if cs0.is_none() {
            hdr
        } else {
            let cs = xar_t18b_erase_where(cs0);
            let vsyms = xar_filter(
                ps0,
                (|p| {
                    (!al_truthy(&(xar_t18b_eff_sym_p(p))))
                })
            );
            let pset = xar_tparam_strs_to_set(xar_map_list(vsyms, xar_tparam_elt_name), HashMap::new());
            let can_fold = xar_all_p(
                cs,
                (|c| {
                    xar_t18b_foldable_unary_c_p(c, pset, scope, tmap, None)
                })
            );
            if al_truthy(&(can_fold)) {
                cons(head(hdr), xar_t18b_fold_where_into_params(ps0, cs))
            } else {
                cons(head(hdr), xar_append_fast(ps0, cons(sym(":where"), cs)))
            }
        }
    }
}

/// Rewrite an `impl` declaration: strip target effect args, fold parameterized impl `:where`, strip impl effect vars from members.
// local
fn xar_t18b_erase_impl(f: Val, scope: String, lang: String, tmap: Val) -> Val {
    let is_param = xar_t15_param_impl_p(f);
    let hdr0 = (if al_truthy(&(is_param)) { nth(2, f) } else { head(tail(f)) });
    let nhdr = cons(head(hdr0), xar_t18b_strip_eff_args(tail(hdr0)));
    let body0 = (if al_truthy(&(is_param)) { tail(tail(tail(f))) } else { tail(tail(f)) });
    if (!al_truthy(&(is_param))) {
        cons(head(f), cons(nhdr, body0))
    } else {
        let (ps0, cs0) = xar_t18b_split_where(head(tail(f)), None);
        let vps = xar_filter(
            ps0,
            (|p| {
                (!al_truthy(&(xar_t18b_eff_sym_p(p))))
            })
        );
        let eps = xar_filter(ps0, xar_t18b_eff_sym_p);
        let evset = if eps.is_none() {
            None
        } else {
            xar_tparam_strs_to_set(
                xar_map_list(
                    eps,
                    (|e| {
                        string_downcase(e.to_string())
                    })
                ),
                HashMap::new()
            )
        };
        let cs = xar_t18b_erase_where(cs0);
        let pset = xar_tparam_strs_to_set(xar_map_list(vps, xar_tparam_elt_name), HashMap::new());
        let bad = xar_filter(
            cs,
            (|c| {
                (!(al_truthy(&(xar_t18b_foldable_unary_c_p(c, pset, scope, tmap, true)))))
            })
        );
        if pairp(bad) {
            panic!("{}", concat("render: non-unary :where constraint ", format_sexp(head(bad)), " in parameterized impl is not supported in ", lang));
        } else {
            let folded = xar_t18b_fold_where_into_params(vps, cs);
            let nbody = xar_map_list(
                body0,
                (|d| {
                    xar_t18b_erase_def_effvars(d, evset)
                })
            );
            if folded.is_none() {
                cons(head(f), cons(nhdr, nbody))
            } else {
                cons(head(f), cons(folded, cons(nhdr, nbody)))
            }
        }
    }
}

/// Rewrite top-level and inline-module forms in `xar-t18b-prepare-pre`.
// local
fn xar_t18b_erase_forms(forms: Val, scope: String, lang: String, tmap: Val, dset: Val, acc: Val) -> Val {
    if (!pairp(forms)) {
        reverse(acc)
    } else {
        let f = head(forms);
        let nf = (if (!(pairp(f) && symbolp(head(f)))) { f } else { (if ((head(f).to_string() == "module") && pairp(tail(f)) && symbolp(head(tail(f)))) { cons(
            head(f),
            cons(
                head(tail(f)),
                xar_t18b_erase_forms(tail(tail(f)), xar_t18b_scope_key(scope, head(tail(f)).to_string()), lang, tmap, dset, None)
            )
        ) } else { (if al_truthy(&(xar_trait_form_p(f))) { xar_t18b_erase_trait(f, scope, dset) } else { (if al_truthy(&(xar_impl_form_p(f))) { xar_t18b_erase_impl(f, scope, lang, tmap) } else { (if (al_truthy(&(xar_t15_def_head_p(head(f)))) && pairp(tail(f)) && pairp(tail(tail(f)))) { cons(head(f), cons(xar_t18b_erase_def_hdr(head(tail(f)), scope, tmap), tail(tail(f)))) } else { f }) }) }) }) });
        xar_t18b_erase_forms(tail(forms), scope, lang, tmap, dset, cons(nf, acc))
    }
}

/// Wave-T18B Phase 1 pre-pass (runs before `xar-t11-desugar`): erase effects from traits, impls, and `:where`
/// constraints, validate object safety for all `dyn` traits, and mark dyn-used traits.
pub fn xar_t18b_prepare_pre(forms: Val, lang: String) -> Val {
    if ((lang == "compact") || (!al_truthy(&(xar_t18b_active_p(forms))))) {
        forms
    } else {
        let tmap = xar_t18b_index_traits(forms, "", HashMap::new());
        let dset = xar_t18b_collect_dyn_traits(forms, "", lang, tmap, HashMap::new());
        xar_t18b_erase_forms(forms, "", lang, tmap, dset, None)
    }
}

/// Fast scan returning true when `forms` contains any `(dyn ...)` type or `(pack-dyn ...)` expression.
// local
fn xar_t18b_has_dyn_p(todo: Val) -> bool {
    if (!pairp(todo)) {
        None
    } else {
        let x = head(todo);
        let rest = tail(todo);
        if (!pairp(x)) {
            xar_t18b_has_dyn_p(rest)
        } else if (symbolp(head(x)) && al_truthy(&(xar_str_eq2(head(x).to_string(), "quote", "quasiquote")))) {
            xar_t18b_has_dyn_p(rest)
        } else if (al_truthy(&(xar_t18b_dyn_type_p(x))) || al_truthy(&(xar_t18b_pack_dyn_p(x)))) {
            true
        } else {
            xar_t18b_has_dyn_p(xar_push_list_rev(x, rest))
        }
    }
}

/// Index traits, struct constructors/accessors, ADT constructors, aliases, and function return types for dyn lowering.
// local
fn xar_t18b_dyn_index(forms: Val, scope: String, idx: Val) -> Val {
    if (!pairp(forms)) {
        idx
    } else {
        let f = head(forms);
        let hn = (if (pairp(f) && symbolp(head(f))) { string_downcase(head(f).to_string()) } else { "" });
        let idx1 = (if ((hn == "module") && pairp(tail(f)) && symbolp(head(tail(f)))) { xar_t18b_dyn_index(tail(tail(f)), xar_t18b_scope_key(scope, head(tail(f)).to_string()), idx) } else { (if al_truthy(&(xar_trait_form_p(f))) { xar_t18b_dyn_idx_trait(f, scope, idx) } else { (if (al_truthy(&(xar_str_eq2(hn, "struct", "defstruct"))) && pairp(tail(f))) { xar_t18b_dyn_idx_struct(head(tail(f)), tail(tail(f)), scope, idx) } else { (if (al_truthy(&(xar_str_eq2(hn, "data", "deftype"))) && pairp(tail(f))) { xar_t18b_dyn_idx_data(head(tail(f)), tail(tail(f)), scope, idx) } else { (if ((hn == "type") && pairp(tail(f)) && symbolp(head(tail(f))) && pairp(tail(tail(f)))) { map_put(idx, concat("alias/", xar_t18b_scope_key(scope, head(tail(f)).to_string())), nth(2, f)) } else { (if (pairp(f) &&
            al_truthy(&(xar_t15_def_head_p(head(f)))) &&
            pairp(tail(tail(f))) &&
            al_truthy(&(xar_fn_hdr_p(head(tail(f)))))) { {
            let hdr = head(tail(f));
            let nm = (if pairp(hdr) { head(hdr) } else { hdr }).to_string();
            let rt = xar_t15_return(tail(tail(tail(f))));
            if rt.is_none() {
                idx
            } else {
                map_put(idx, concat("ret/", xar_t18b_scope_key(scope, nm)), rt)
            }
        } } else { idx }) }) }) }) }) });
        xar_t18b_dyn_index(tail(forms), scope, idx1)
    }
}

/// Index a trait form and its method declarations into `idx`.
// local
fn xar_t18b_dyn_idx_trait(f: Val, scope: String, idx: Val) -> Val {
    let (traw, _tv) = xar_trait_hdr(f);
    let tkey = xar_t18b_scope_key(scope, traw);
    map_put(idx, concat("trait/", tkey), f)
}

/// Index struct constructors (`S`, `make-S`) and field accessors (`S-field`) into `idx`.
// local
fn xar_t18b_dyn_idx_struct(hdr: Val, fields: Val, scope: String, idx: Val) -> Val {
    let nm = (if pairp(hdr) { head(hdr) } else { hdr }).to_string();
    let k1 = xar_t18b_scope_key(scope, nm);
    let k2 = xar_t18b_scope_key(scope, concat("make-", nm));
    let i1 = map_put(map_put(idx, concat("ret/", k1), hdr), concat("ret/", k2), hdr);
    xar_t18b_dyn_idx_sfields(nm, fields, scope, i1)
}

/// Index each field accessor `S-field -> field-type` into `idx`.
// local
fn xar_t18b_dyn_idx_sfields(snm: String, fields: Val, scope: String, idx: Val) -> Val {
    if (!pairp(fields)) {
        idx
    } else {
        let (fsym, ht, fty) = xar_split_typed_item(head(fields));
        let idx1 = if al_truthy(&(ht)) {
            map_put(idx, concat("ret/", xar_t18b_scope_key(scope, concat(snm, "-", fsym.to_string()))), fty)
        } else {
            idx
        };
        xar_t18b_dyn_idx_sfields(snm, tail(fields), scope, idx1)
    }
}

/// Index ADT variant constructors into `idx`.
// local
fn xar_t18b_dyn_idx_data(hdr: Val, vs: Val, scope: String, idx: Val) -> Val {
    if (!pairp(vs)) {
        idx
    } else {
        let v = head(vs);
        let nm = (if pairp(v) { head(v) } else { v }).to_string();
        let k = xar_t18b_scope_key(scope, nm);
        xar_t18b_dyn_idx_data(hdr, tail(vs), scope, map_put(idx, concat("ret/", k), hdr))
    }
}

/// Look up an entry under `ns` in `idx`, checking lexical `scope` first then top level.
// local
fn xar_t18b_idx_get(idx: Val, ns: String, raw: String, scope: String) -> Val {
    let low = string_downcase(raw);
    let loc = (if (scope == "") { low } else { concat(scope, "/", low) });
    if (bytes_find_byte(low, 0, 47) >= 0) {
        idx.get(concat(ns, low))
    } else if idx.contains_key(concat(ns, loc)) {
        idx.get(concat(ns, loc))
    } else {
        idx.get(concat(ns, low))
    }
}

/// Expand top-level or scoped type aliases up to `lim` hops so `(type MyDyn (dyn Source))` resolves cleanly.
// local
fn xar_t18b_expand_alias(ty: Val, idx: Val, scope: String, lim: i64) -> Val {
    if ((lim <= 0) || (!symbolp(ty))) {
        ty
    } else {
        let hit = xar_t18b_idx_get(idx, "alias/", ty.to_string(), scope);
        if hit.is_none() {
            ty
        } else {
            xar_t18b_expand_alias(hit, idx, scope, al_wrap((lim - 1)))
        }
    }
}

/// Unwrap aliases and optional `(? T)` around a `(dyn ...)` type when resolving a method receiver.
// local
fn xar_t18b_as_dyn_type(ty: Val, idx: Val, scope: String) -> Val {
    let t1 = xar_t18b_expand_alias(ty, idx, scope, 8);
    if al_truthy(&(xar_t18b_dyn_type_p(t1))) {
        t1
    } else if (pairp(t1) && symbolp(head(t1)) && (head(t1).to_string() == "?") && pairp(tail(t1))) {
        let t2 = xar_t18b_expand_alias(head(tail(t1)), idx, scope, 8);
        if al_truthy(&(xar_t18b_dyn_type_p(t2))) {
            t2
        } else {
            None
        }
    } else {
        None
    }
}

/// Find method `mlow` on trait `tkey` or any transitive supertrait in `idx`, returning `(values owner-tkey method-decl)`.
// local
fn xar_t18b_find_dyn_method(tkey: String, mlow: String, idx: Val, seen: Val) -> Val {
    if seen.contains_key(tkey) {
        (None, None)
    } else {
        let tf = idx.get(concat("trait/", tkey));
        if tf.is_none() {
            (None, None)
        } else {
            let hit = head(xar_filter(
                xar_trait_methods(tf),
                (|d| {
                    (string_downcase(head(d).to_string()) == mlow)
                })
            ));
            if (!hit.is_none()) {
                (tkey, hit)
            } else {
                xar_t18b_find_dyn_method_supers(xar_trait_super_raws(tf), al_or(xar_key_mod(tkey), || ""), mlow, idx, map_put(seen, tkey, true))
            }
        }
    }
}

/// Search supertraits for method `mlow` in `xar-t18b-find-dyn-method`.
// local
fn xar_t18b_find_dyn_method_supers(raws: Val, scope: String, mlow: String, idx: Val, seen: Val) -> Val {
    if (!pairp(raws)) {
        (None, None)
    } else {
        let low = string_downcase(head(raws));
        let sk = (if ((scope == "") || (bytes_find_byte(low, 0, 47) >= 0)) { low } else { (if idx.contains_key(concat("trait/", scope, "/", low)) { concat(scope, "/", low) } else { low }) });
        let (ok, d) = xar_t18b_find_dyn_method(sk, mlow, idx, seen);
        if (!ok.is_none()) {
            (ok, d)
        } else {
            xar_t18b_find_dyn_method_supers(tail(raws), scope, mlow, idx, seen)
        }
    }
}

/// Substitute associated-type projections `(Elem s)` or bare `Elem` in `ty` using `dyn` spec bindings `bmap`.
pub fn xar_t18b_subst_assocs(ty: Val, bmap: Val) -> Val {
    if (ty.is_none() || bmap.is_none()) {
        ty
    } else if symbolp(ty) {
        al_map_get_or(bmap, string_downcase(ty.to_string()), ty)
    } else if (pairp(ty) && symbolp(head(ty))) {
        let hit = bmap.get(string_downcase(head(ty).to_string()));
        if (!hit.is_none()) {
            hit
        } else {
            cons(
                head(ty),
                xar_map_list(
                    tail(ty),
                    (|x| {
                        xar_t18b_subst_assocs(x, bmap)
                    })
                )
            )
        }
    } else if pairp(ty) {
        cons(xar_t18b_subst_assocs(head(ty), bmap), xar_t18b_subst_assocs(tail(ty), bmap))
    } else {
        ty
    }
}

/// Bind parameter types into `vmap` (`var-low -> raw-type-or-nil`) for `xar-t18b-dyn-walk-expr`.
// local
fn xar_t18b_bind_params(ps: Val, vmap: Val) -> Val {
    if (!pairp(ps)) {
        vmap
    } else if (symbolp(head(ps)) && (string_downcase(head(ps).to_string()) == "&rest")) {
        xar_t18b_bind_params(tail(ps), vmap)
    } else {
        let (psym, ht, ty) = xar_split_typed_item(head(ps));
        xar_t18b_bind_params(tail(ps), map_put(vmap, string_downcase(psym.to_string()), (if al_truthy(&(ht)) { ty } else { None })))
    }
}

/// Infer element type of a container type expression for `car`, `at`, `vec-ref`, `get`, etc.
// local
fn xar_t18b_elem_type(hn: String, cty0: Val, idx: Val, scope: String) -> Val {
    let cty = xar_t18b_expand_alias(cty0, idx, scope, 8);
    if (pairp(cty) && symbolp(head(cty)) && pairp(tail(cty))) {
        let (_b, chn) = xar_strip_bang(string_downcase(head(cty).to_string()));
        if (((hn == "car") || (hn == "list-head-or")) && ((chn == "list") || (chn == "pair"))) {
            head(tail(cty))
        } else if (((hn == "at") ||
                (hn == "vec-ref") ||
                (hn == "pvec-ref") ||
                (hn == "vec-get-or") ||
                (hn == "pvec-get-or") ||
                (hn == "nth") ||
                (hn == "elt")) &&
            ((chn == "vec") || (chn == "pvec") || (chn == "list"))) {
            head(tail(cty))
        } else if (((hn == "get") || (hn == "map-get") || (hn == "get-or") || (hn == "map-get-or")) &&
            (chn == "map") &&
            pairp(tail(tail(cty)))) {
            nth(2, cty)
        } else {
            None
        }
    } else {
        None
    }
}

/// Walk a list of expressions under `vmap`, returning `(values new-exprs inferred-types)`.
// local
fn xar_t18b_walk_exprs(xs: Val, vmap: Val, idx: Val, scope: String, lang: String, acc_e: Val, acc_t: Val) -> Val {
    if (!pairp(xs)) {
        (reverse(acc_e), reverse(acc_t))
    } else {
        let (e, ty) = xar_t18b_dyn_walk_expr(head(xs), vmap, idx, scope, lang);
        xar_t18b_walk_exprs(tail(xs), vmap, idx, scope, lang, cons(e, acc_e), cons(ty, acc_t))
    }
}

/// Walk `let` / `let*` / `par-let` bindings, threading inferred local types into `inner`.
// local
fn xar_t18b_walk_let(bs: Val, outer: Val, inner: Val, star: bool, idx: Val, scope: String, lang: String, acc: Val) -> Val {
    if (!pairp(bs)) {
        (reverse(acc), inner)
    } else {
        let b = head(bs);
        if (!(pairp(b) && pairp(tail(b)))) {
            xar_t18b_walk_let(tail(bs), outer, inner, star, idx, scope, lang, cons(b, acc))
        } else {
            let (sym_2, ht, dty) = xar_split_let_lhs(head(b));
            let (e, ity) = xar_t18b_dyn_walk_expr(head(tail(b)), (if al_truthy(&(star)) { inner } else { outer }), idx, scope, lang);
            let ty = (if al_truthy(&(ht)) { dty } else { ity });
            xar_t18b_walk_let(tail(bs), outer, map_put(inner, string_downcase(sym_2.to_string()), ty), star, idx, scope, lang, cons(cons(head(b), cons(e, tail(tail(b)))), acc))
        }
    }
}

/// Walk `match` / `cond` / `case` clauses while clearing shadowed match binders.
// local
fn xar_t18b_walk_clauses(cls: Val, mode: String, vmap: Val, idx: Val, scope: String, lang: String, acc: Val) -> Val {
    if (!pairp(cls)) {
        reverse(acc)
    } else {
        let c = head(cls);
        if (!pairp(c)) {
            xar_t18b_walk_clauses(tail(cls), mode, vmap, idx, scope, lang, cons(c, acc))
        } else {
            let (hd, _ht) = if (mode == "cond") {
    xar_t18b_dyn_walk_expr(head(c), vmap, idx, scope, lang)
} else {
    (head(c), None)
};
            let (bs, _ts) = xar_t18b_walk_exprs(tail(c), vmap, idx, scope, lang, None, None);
            xar_t18b_walk_clauses(tail(cls), mode, vmap, idx, scope, lang, cons(cons(hd, bs), acc))
        }
    }
}

/// Lower a `(pack-dyn spec expr)` expression into `(__xar_t18b_dyn_pack meta expr2)`.
// local
fn xar_t18b_lower_pack(x: Val, vmap: Val, idx: Val, scope: String, lang: String) -> Val {
    let spec = head(tail(x));
    let (_ok, tsym, _effs, _assocs, _err) = xar_t18b_parse_dyn_spec(spec);
    let (e2, cty0) = xar_t18b_dyn_walk_expr(nth(2, x), vmap, idx, scope, lang);
    let low = string_downcase(tsym.to_string());
    let tkey = (if ((scope == "") || (bytes_find_byte(low, 0, 47) >= 0)) { low } else { (if idx.contains_key(concat("trait/", scope, "/", low)) { concat(scope, "/", low) } else { low }) });
    let cty = (if cty0.is_none() { None } else { xar_t18b_expand_alias(cty0, idx, scope, 8) });
    let ret_ty = vec![sym("dyn"), spec];
    (vec![sym("__xar_t18b_dyn_pack"), vec![tkey, cty, spec, ret_ty], e2], ret_ty)
}

/// Lower a call expression, emitting `__xar_t18b_dyn_call` when arg 0 has a `(dyn ...)` type and callee is its method.
// local
fn xar_t18b_lower_call(x: Val, vmap: Val, idx: Val, scope: String, lang: String) -> Val {
    let hd = head(x);
    let hn = string_downcase(hd.to_string());
    let (es, ts) = xar_t18b_walk_exprs(tail(x), vmap, idx, scope, lang, None, None);
    let shadowed = vmap.contains_key(hn);
    let dty = if ((!al_truthy(&(shadowed))) && pairp(ts) && (!head(ts).is_none())) {
        xar_t18b_as_dyn_type(head(ts), idx, scope)
    } else {
        None
    };
    if (!dty.is_none()) {
        let (_ok, tsym, _effs, assocs, _err) = xar_t18b_parse_dyn_spec(head(tail(dty)));
        let low = string_downcase(tsym.to_string());
        let tkey = (if ((scope == "") || (bytes_find_byte(low, 0, 47) >= 0)) { low } else { (if idx.contains_key(concat("trait/", scope, "/", low)) { concat(scope, "/", low) } else { low }) });
        let mlow = xar_key_base(hn);
        let (owner, mdecl) = xar_t18b_find_dyn_method(tkey, mlow, idx, HashMap::new());
        if (!owner.is_none()) {
            let (mraw, _ps, has_ret, rty0) = xar_trait_method_parts(mdecl);
            let rty = if al_truthy(&(has_ret)) {
                xar_t18b_subst_assocs(rty0, xar_t18b_assoc_bind_map(assocs, HashMap::new()))
            } else {
                None
            };
            (cons(
                sym("__xar_t18b_dyn_call"),
                cons(vec![tkey, owner, string_to_symbol(mraw), head(tail(dty)), rty], es)
            ), rty)
        } else {
            (cons(hd, es), xar_t18b_infer_call_ty(hn, ts, idx, scope))
        }
    } else {
        (cons(hd, es), xar_t18b_infer_call_ty(hn, ts, idx, scope))
    }
}

/// Infer the result type of a non-dyn call expression from builtins, container accessors, and indexed signatures.
// local
fn xar_t18b_infer_call_ty(hn: String, ts: Val, idx: Val, scope: String) -> Val {
    if (((hn == "car") ||
            (hn == "list-head-or") ||
            (hn == "at") ||
            (hn == "vec-ref") ||
            (hn == "pvec-ref") ||
            (hn == "vec-get-or") ||
            (hn == "pvec-get-or") ||
            (hn == "get") ||
            (hn == "map-get") ||
            (hn == "get-or") ||
            (hn == "map-get-or")) &&
        pairp(ts) &&
        (!head(ts).is_none())) {
        xar_t18b_elem_type(hn, head(ts), idx, scope)
    } else if (((hn == "nth") || (hn == "elt")) &&
        pairp(ts) &&
        pairp(tail(ts)) &&
        (!head(tail(ts)).is_none())) {
        xar_t18b_elem_type(hn, head(tail(ts)), idx, scope)
    } else if ((hn == "cdr") && pairp(ts)) {
        head(ts)
    } else if (((hn == "vec-append") ||
            (hn == "vec-push") ||
            (hn == "vec-sub") ||
            (hn == "vec-take") ||
            (hn == "vec-drop") ||
            (hn == "vec-tail")) &&
        pairp(ts)) {
        head(ts)
    } else if ((hn == "list") && pairp(ts) && (!head(ts).is_none())) {
        vec![sym("list"), head(ts)]
    } else if ((hn == "vec") && pairp(ts) && (!head(ts).is_none())) {
        vec![sym("vec"), head(ts)]
    } else if ((hn == "+") || (hn == "-") || (hn == "*") || (hn == "fx+") || (hn == "fx-") || (hn == "len")) {
        sym("i64")
    } else if ((hn == "cat") || (hn == "str") || (hn == "sub")) {
        sym("str")
    } else if ((hn == "f64+") || (hn == "f64-")) {
        sym("f64")
    } else if ((hn == "=") || (hn == "not") || (hn == "null")) {
        sym("bool")
    } else {
        xar_t18b_idx_get(idx, "ret/", hn, scope)
    }
}

/// Walk one expression in `xar-t18b-prepare-dyn`, lowering `pack-dyn` and `dyn` method calls.
// local
fn xar_t18b_dyn_walk_expr(x: Val, vmap: Val, idx: Val, scope: String, lang: String) -> Val {
    if f64p(x) {
        (x, sym("f64"))
    } else if numberp(x) {
        (x, sym("i64"))
    } else if stringp(x) {
        (x, sym("str"))
    } else if al_eq(x, true) {
        (x, sym("bool"))
    } else if (symbolp(x) && (!x.is_none())) {
        (x, al_or(
            vmap.get(string_downcase(x.to_string())),
            || xar_t18b_idx_get(idx, "ret/", x.to_string(), scope)
        ))
    } else if (!(pairp(x) && al_truthy(&(xar_proper_list_p(x))))) {
        (x, None)
    } else if (!symbolp(head(x))) {
        let (es, _ts) = xar_t18b_walk_exprs(x, vmap, idx, scope, lang, None, None);
        (es, None)
    } else {
        let h = string_downcase(head(x).to_string());
        if al_truthy(&(xar_str_eq2(h, "quote", "quasiquote"))) {
            (x, None)
        } else if al_truthy(&(xar_t18b_pack_dyn_p(x))) {
            xar_t18b_lower_pack(x, vmap, idx, scope, lang)
        } else if (((h == "let") || (h == "let*") || (h == "par-let")) &&
            pairp(tail(x)) &&
            al_truthy(&(xar_proper_list_p(head(tail(x)))))) {
            let (bs, inner) = xar_t18b_walk_let(head(tail(x)), vmap, vmap, (h == "let*"), idx, scope, lang, None);
            let (es, ts) = xar_t18b_walk_exprs(tail(tail(x)), inner, idx, scope, lang, None, None);
            (cons(head(x), cons(bs, es)), (if ts.is_none() { None } else { xar_list_last(ts) }))
        } else if (al_truthy(&(xar_str_eq2(h, "bind", "mv-let"))) && pairp(tail(x)) && pairp(tail(tail(x)))) {
            let (prod, _pt) = xar_t18b_dyn_walk_expr(nth(2, x), vmap, idx, scope, lang);
            let inner = xar_t18b_bind_params(head(tail(x)), vmap);
            let (es, ts) = xar_t18b_walk_exprs(tail(tail(tail(x))), inner, idx, scope, lang, None, None);
            (cons(head(x), cons(head(tail(x)), cons(prod, es))), (if ts.is_none() { None } else { xar_list_last(ts) }))
        } else if ((h == "lambda") && pairp(tail(x))) {
            let inner = xar_t18b_bind_params(head(tail(x)), vmap);
            let (es, _ts) = xar_t18b_walk_exprs(tail(tail(x)), inner, idx, scope, lang, None, None);
            (cons(head(x), cons(head(tail(x)), es)), None)
        } else if ((h == "if") && pairp(tail(x))) {
            let (es, ts) = xar_t18b_walk_exprs(tail(x), vmap, idx, scope, lang, None, None);
            let ty = (if (pairp(tail(ts)) && (!head(tail(ts)).is_none())) { head(tail(ts)) } else { (if pairp(tail(tail(ts))) { head(tail(tail(ts))) } else { None }) });
            (cons(head(x), es), ty)
        } else if (h == "progn") {
            let (es, ts) = xar_t18b_walk_exprs(tail(x), vmap, idx, scope, lang, None, None);
            (cons(head(x), es), (if ts.is_none() { None } else { xar_list_last(ts) }))
        } else if (h == "cond") {
            (cons(head(x), xar_t18b_walk_clauses(tail(x), "cond", vmap, idx, scope, lang, None)), None)
        } else if (al_truthy(&(xar_str_eq2(h, "case", "match"))) && pairp(tail(x))) {
            let (sc, _st) = xar_t18b_dyn_walk_expr(head(tail(x)), vmap, idx, scope, lang);
            (cons(head(x), cons(sc, xar_t18b_walk_clauses(tail(tail(x)), h, vmap, idx, scope, lang, None))), None)
        } else {
            xar_t18b_lower_call(x, vmap, idx, scope, lang)
        }
    }
}

/// Walk a `def` / `def-` / `defun` / `defun-local` form in `xar-t18b-prepare-dyn`.
// local
fn xar_t18b_dyn_walk_def(f: Val, idx: Val, scope: String, lang: String) -> Val {
    let ps = nth(2, f);
    let rest = tail(tail(tail(f)));
    let has_ret = if pairp(rest) {
        if symbolp(head(rest)) {
            if al_truthy(&(xar_str_eq2(head(rest).to_string(), "->", "|->|"))) {
                pairp(tail(rest))
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    };
    let after_ret = (if al_truthy(&(has_ret)) { tail(tail(rest)) } else { rest });
    let vmap = xar_t18b_bind_params(ps, HashMap::new());
    let tps0 = if al_truthy(&(xar_fn_hdr_p(head(tail(f))))) {
        {
            let (_fs, _fr, ts) = xar_split_fn_hdr(head(tail(f)));
            ts
        }
    } else {
        None
    };
    let evars = {
        let (_vt, evs) = xar_partition_tparams(tps0);
        evs
    };
    let evset = (if evars.is_none() { None } else { xar_tparam_strs_to_set(evars, HashMap::new()) });
    let (has_cap, cap_spec, body0) = xar_split_defun_cap_ev(after_ret, evset);
    let (body, _ts) = xar_t18b_walk_exprs(body0, vmap, idx, scope, lang, None, None);
    let t1 = (if al_truthy(&(has_cap)) { cons(cap_spec, body) } else { body });
    let t2 = (if al_truthy(&(has_ret)) { cons(head(rest), cons(head(tail(rest)), t1)) } else { t1 });
    cons(head(f), cons(head(tail(f)), cons(ps, t2)))
}

/// Walk top-level and module forms in `xar-t18b-prepare-dyn`.
// local
fn xar_t18b_dyn_walk_forms(forms: Val, idx: Val, scope: String, lang: String, acc: Val) -> Val {
    if (!pairp(forms)) {
        reverse(acc)
    } else {
        let f = head(forms);
        let nf = (if (!(pairp(f) && symbolp(head(f)))) { f } else { (if ((head(f).to_string() == "module") && pairp(tail(f)) && symbolp(head(tail(f)))) { cons(
            head(f),
            cons(
                head(tail(f)),
                xar_t18b_dyn_walk_forms(tail(tail(f)), idx, xar_t18b_scope_key(scope, head(tail(f)).to_string()), lang, None)
            )
        ) } else { (if (al_truthy(&(xar_t15_def_head_p(head(f)))) &&
            pairp(tail(tail(f))) &&
            al_truthy(&(xar_fn_hdr_p(head(tail(f)))))) { xar_t18b_dyn_walk_def(f, idx, scope, lang) } else { (if al_truthy(&(xar_impl_form_p(f))) { {
            let isp = xar_t15_param_impl_p(f);
            let body = (if al_truthy(&(isp)) { tail(tail(tail(f))) } else { tail(tail(f)) });
            let nb = xar_map_list(
                body,
                (|d| {
                    if (pairp(d) && al_truthy(&(xar_t15_def_head_p(head(d)))) && pairp(tail(tail(d)))) {
                        xar_t18b_dyn_walk_def(d, idx, scope, lang)
                    } else {
                        d
                    }
                })
            );
            if al_truthy(&(isp)) {
                cons(head(f), cons(head(tail(f)), cons(nth(2, f), nb)))
            } else {
                cons(head(f), cons(head(tail(f)), nb))
            }
        } } else { (if (al_truthy(&(xar_trait_form_p(f))) ||
            al_truthy(&(xar_str_eq2(head(f).to_string(), "struct", "defstruct"))) ||
            al_truthy(&(xar_str_eq2(head(f).to_string(), "data", "type"))) ||
            al_truthy(&(xar_str_eq2(head(f).to_string(), "export", "import"))) ||
            (head(f).to_string() == "defmacro")) { f } else { {
            let (e, _ty) = xar_t18b_dyn_walk_expr(f, HashMap::new(), idx, scope, lang);
            e
        } }) }) }) }) });
        xar_t18b_dyn_walk_forms(tail(forms), idx, scope, lang, cons(nf, acc))
    }
}

/// Wave-T18B Phase 2 pass (runs after `xar-t11-desugar` and `xar-t11-num-pass`, before `xar-t15-prepare`):
/// lower `(pack-dyn ...)` and trait method calls on `(dyn ...)` receivers into target-consumed markers.
pub fn xar_t18b_prepare_dyn(forms: Val, lang: String) -> Val {
    if ((lang == "compact") || (!al_truthy(&(xar_t18b_has_dyn_p(forms))))) {
        forms
    } else {
        let idx = xar_t18b_dyn_index(forms, "", HashMap::new());
        xar_t18b_dyn_walk_forms(forms, idx, "", lang, None)
    }
}

/// Render a `(dyn <spec>)` existential type in `lang` per Design Section 10.2.
pub fn xar_t18b_render_dyn_type(ty: Val, lang: String, kw: Val, env: Val, stbl: Val, tpset: Val) -> String {
    let (ok, tsym, _effs, assocs, err) = xar_t18b_parse_dyn_spec(head(tail(ty)));
    if (!al_truthy(&(ok))) {
        panic!("{}", concat("render: dyn type is not supported in ", lang, ": ", err));
    } else {
        let traw = tsym.to_string();
        let tkey = if stbl.is_none() {
            string_downcase(traw)
        } else {
            xar_resolve_trait_key_env(traw, env, stbl)
        };
        let tf = xar_trait_form_of(tkey, stbl);
        let anames = (if tf.is_none() { xar_map_list(assocs, car) } else { xar_t15_nat_trait_assoc_names(tf) });
        let bmap = xar_t18b_assoc_bind_map(assocs, HashMap::new());
        if (lang == "py") {
            xar_trait_pascal_in(traw, env, stbl, kw, "py")
        } else if (lang == "js") {
            xar_trait_pascal_in(traw, env, stbl, kw, "js")
        } else if (lang == "ts") {
            let base = concat(xar_trait_pascal_in(traw, env, stbl, kw, "ts"), "Dyn");
            let aargs = xar_t18b_render_assoc_vals(anames, bmap, "ts", kw, env, stbl, tpset);
            if aargs.is_none() {
                base
            } else {
                concat(base, "<", string_join(aargs, ", "), ">")
            }
        } else if (lang == "rust") {
            let tname = xar_trait_pascal_in(traw, env, stbl, kw, "rust");
            let eqs = xar_t18b_render_rust_assoc_eqs(anames, bmap, kw, env, stbl, tpset);
            concat("Box<dyn ", tname, (if eqs.is_none() { "" } else { concat("<", string_join(eqs, ", "), ">") }), ">")
        } else if (lang == "go") {
            let tname = xar_go_trait_name_in(traw, env, stbl, kw);
            let aargs = xar_t18b_render_assoc_vals(anames, bmap, "go", kw, env, stbl, tpset);
            if anames.is_none() {
                tname
            } else {
                concat(tname, "Dyn[", string_join(aargs, ", "), "]")
            }
        } else if (lang == "erl") {
            "{dyn, atom(), any()}"
        } else if (lang == "cpp") {
            let base = concat(xar_cpp_trait_name_in(traw, env, stbl, kw), "Dyn");
            let aargs = xar_t18b_render_assoc_vals(anames, bmap, "cpp", kw, env, stbl, tpset);
            concat("std::shared_ptr<", base, (if aargs.is_none() { "" } else { concat("<", string_join(aargs, ", "), ">") }), ">")
        } else if (lang == "swift") {
            let tname = xar_sw_lookup_pascal(traw, env, stbl, kw);
            let aargs = xar_t18b_render_assoc_vals(anames, bmap, "swift", kw, env, stbl, tpset);
            concat("any ", tname, (if aargs.is_none() { "" } else { concat("<", string_join(aargs, ", "), ">") }))
        } else if (lang == "kotlin") {
            let tname = xar_kt_lookup_pascal(traw, env, stbl, kw);
            let aargs = xar_t18b_render_assoc_vals(anames, bmap, "kotlin", kw, env, stbl, tpset);
            concat(tname, (if aargs.is_none() { "" } else { concat("<", string_join(aargs, ", "), ">") }))
        } else {
            format_sexp(ty)
        }
    }
}

/// Render bound associated-type values in declaration order for generic `dyn` interfaces.
// local
fn xar_t18b_render_assoc_vals(anames: Val, bmap: Val, lang: String, kw: Val, env: Val, stbl: Val, tpset: Val) -> Val {
    xar_map_list(
        anames,
        (|a| {
            let at = bmap.get(string_downcase(a.to_string()));
            if at.is_none() {
                xar_t15_type_in(sym("any"), lang, kw, env, stbl, tpset)
            } else {
                xar_t15_type_in(at, lang, kw, env, stbl, tpset)
            }
        })
    )
}

/// Render Rust `Assoc = Type` bindings inside `Box<dyn Trait<Assoc = Type>>`.
// local
fn xar_t18b_render_rust_assoc_eqs(anames: Val, bmap: Val, kw: Val, env: Val, stbl: Val, tpset: Val) -> Val {
    xar_map_list(
        anames,
        (|a| {
            let at = bmap.get(string_downcase(a.to_string()));
            let rt = xar_render_type_in(
                (if at.is_none() { sym("any") } else { at }),
                "rust",
                kw,
                env,
                xar_stbl_with_tpset(stbl, tpset)
            );
            concat(xar_pascal_ident(a.to_string(), kw), " = ", rt)
        })
    )
}

/// Render a TypeScript receiver-bound `export interface <Trait>Dyn` companion for a dyn-used trait.
pub fn xar_t18b_ts_dyn_iface(f: Val, env: Val, stbl: Val) -> String {
    if (!al_truthy(&(xar_t18b_trait_is_dyn_p(f)))) {
        ""
    } else {
        let (traw, tyvar) = xar_trait_hdr(f);
        let kw = xar_env_kw(env);
        let tkey = xar_resolve_trait_key_env(traw, env, stbl);
        let tname = xar_trait_pascal_in(traw, env, stbl, kw, "ts");
        let anames = xar_t15_nat_trait_assoc_names(f);
        let avars = xar_map_list(
            anames,
            (|a| {
                xar_pascal_ident(a.to_string(), kw)
            })
        );
        let tpset = xar_t18b_assoc_tpset(anames, avars, HashMap::new());
        let stbl_tp = xar_stbl_with_tpset(stbl, tpset);
        let all_ms = xar_t18b_dyn_all_methods(tkey, stbl);
        let lines = xar_t18b_ts_dyn_methods(all_ms, env, stbl_tp, kw, None);
        concat("export interface ", tname, "Dyn", if avars.is_none() {
            ""
        } else {
            concat("<", string_join(
                xar_map_list(
                    avars,
                    (|v| {
                        concat(v, " = unknown")
                    })
                ),
                ", "
            ), ">")
        }, " {\n", lines, "}\n\n")
    }
}

/// Build `assoc-low -> RenderedVar` map for dyn interface rendering.
// local
fn xar_t18b_assoc_tpset(anames: Val, avars: Val, acc: Val) -> Val {
    if (anames.is_none() || avars.is_none()) {
        acc
    } else {
        xar_t18b_assoc_tpset(tail(anames), tail(avars), map_put(acc, string_downcase(head(anames).to_string()), head(avars)))
    }
}

/// Render receiver-less TypeScript method signatures for `<Trait>Dyn`.
// local
fn xar_t18b_ts_dyn_methods(oms: Val, env: Val, stbl_tp: Val, kw: Val, acc: Val) -> String {
    if oms.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let (mraw, params, has_ret, ret) = xar_trait_method_parts(tail(head(oms)));
        let (pn, pt) = xar_prep_struct_fields_in(
    (if pairp(params) { tail(params) } else { None }),
    env,
    stbl_tp,
    "ts",
    kw,
    None,
    None
);
        let pstr = xar_t18b_fmt_typed_params(pn, pt, "unknown", ": ", ", ", None);
        let rstr = if al_truthy(&(has_ret)) {
            xar_render_type_in(ret, "ts", kw, env, stbl_tp)
        } else {
            "unknown"
        };
        xar_t18b_ts_dyn_methods(tail(oms), env, stbl_tp, kw, cons(concat("  ", xar_sanitize_ident(mraw, "ts", kw), "(", pstr, "): ", rstr, ";\n"), acc))
    }
}

/// Format `name<sep>type` parameter lists joined by `jsep`.
// local
fn xar_t18b_fmt_typed_params(fs: Val, ts: Val, dflt: String, sep: String, jsep: String, acc: Val) -> String {
    if fs.is_none() {
        string_join(reverse(acc), jsep)
    } else {
        let ty = (if (ts.is_none() || head(ts).is_none()) { dflt } else { head(ts) });
        xar_t18b_fmt_typed_params(tail(fs), (if pairp(ts) { tail(ts) } else { None }), dflt, sep, jsep, cons(concat(head(fs), sep, ty), acc))
    }
}

/// Render a dyn-used Rust trait with `&self` receiver methods so `Box<dyn Trait>` is object safe.
pub fn xar_t18b_rust_dyn_trait(f: Val, env: Val, stbl: Val) -> String {
    let (traw, tyvar) = xar_trait_hdr(f);
    let kw = xar_env_kw(env);
    let cm = xar_env_curmod(env);
    let tkey = xar_resolve_trait_key_env(traw, env, stbl);
    let tname = xar_trait_pascal_in(traw, env, stbl, kw, "rust");
    let sups = xar_map_list(
        xar_trait_super_raws(f),
        (|r| {
            xar_trait_pascal_in(r, env, stbl, kw, "rust")
        })
    );
    let anames = xar_t15_nat_trait_assoc_names(f);
    let adcls = bytes_concat(
        xar_map_list(
            anames,
            (|a| {
                concat("    type ", xar_pascal_ident(a.to_string(), kw), ";\n")
            })
        )
    );
    let stbl_tp = xar_t18b_rust_assoc_stbl(map_put((if stbl.is_none() { HashMap::new() } else { stbl }), "__cur_trait_form", f), tyvar, anames, kw);
    let body = xar_t18b_rust_dyn_trait_methods(xar_trait_methods(f), f, env, stbl_tp, kw, None);
    let recs = xar_trait_impl_recs(tkey, stbl);
    let fwd = if ((!al_truthy(&(xar_t15_trait_p(f)))) &&
            (!recs.is_none()) &&
            (!(al_truthy(&(xar_trait_has_impl_in_mod_p(cm, recs)))))) {
        xar_rust_trait_forwarders(tkey, env, stbl)
    } else {
        ""
    };
    concat("// ", xar_sanitize_comment(xar_trait_note(tname), true), "\n", xar_t18b_trait_eff_comment(f, "// "), "pub trait ", tname, (if sups.is_none() { "" } else { concat(": ", string_join(sups, " + ")) }), " {\n", adcls, body, "}\n\n", fwd)
}

/// Bind `Self` and `Self::Assoc` into `stbl` for Rust dyn-trait method rendering.
// local
fn xar_t18b_rust_assoc_stbl(stbl: Val, tyvar: String, anames: Val, kw: Val) -> Val {
    let __th_1 = (if (tyvar == "") { HashMap::new() } else { map_put(HashMap::new(), tyvar, "Self") });
    let __th_2 = xar_t18b_add_self_assocs(anames, kw, __th_1);
    xar_stbl_with_tpset(stbl, __th_2)
}

/// Map each associated type name to `Self::<Assoc>` in a Rust trait type-parameter set.
// local
fn xar_t18b_add_self_assocs(anames: Val, kw: Val, m: Val) -> Val {
    if anames.is_none() {
        m
    } else {
        let a = head(anames);
        xar_t18b_add_self_assocs(tail(anames), kw, map_put(m, string_downcase(a.to_string()), concat("Self::", xar_pascal_ident(a.to_string(), kw))))
    }
}

/// Emit `&self` method items (required and default) inside a dyn-used Rust trait.
// local
fn xar_t18b_rust_dyn_trait_methods(ms: Val, tf: Val, env: Val, stbl_tp: Val, kw: Val, acc: Val) -> String {
    if ms.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let d = head(ms);
        let dd = xar_trait_dflt_of(d, stbl_tp);
        let (mraw, params, has_ret, ret) = xar_trait_method_parts(d);
        let nm = xar_sanitize_ident(mraw, "rust", kw);
        let p0 = if pairp(params) {
            {
                let (ps, _ht, _t) = xar_split_typed_item(head(params));
                xar_sanitize_ident(ps.to_string(), "rust", kw)
            }
        } else {
            "self"
        };
        let rest_ps = (if pairp(params) { tail(params) } else { None });
        let (pn, pt) = xar_prep_struct_fields_in(rest_ps, env, stbl_tp, "rust", kw, None, None);
        let pstr = xar_t18b_fmt_typed_params(pn, pt, "Val", ": ", ", ", None);
        let sig_ps = (if (pstr.len() == 0) { "&self" } else { concat("&self, ", pstr) });
        let rstr = (if al_truthy(&(has_ret)) { xar_render_type_in(ret, "rust", kw, env, stbl_tp) } else { "Val" });
        let line = if dd.is_none() {
            concat("    fn ", nm, "(", sig_ps, ") -> ", rstr, ";\n")
        } else {
            {
                let bstr = xar_t18b_rust_dyn_method_body(tf, dd, p0, None, env, stbl_tp);
                concat("    fn ", nm, "(", sig_ps, ") -> ", rstr, " {\n", bstr, "    }\n")
            }
        };
        xar_t18b_rust_dyn_trait_methods(tail(ms), tf, env, stbl_tp, kw, cons(line, acc))
    }
}

/// Render a Rust `&self` trait default or impl method body, binding the original receiver param `p0` to `self` or `self.clone()`.
// local
fn xar_t18b_rust_dyn_method_body(tf: Val, dd: Val, p0: String, do_clone: bool, env: Val, stbl: Val) -> String {
    let st0 = map_del(map_del(stbl, "__cur_trait_form"), "__cur_tpset");
    let st1 = if (al_truthy(&(do_clone)) || tf.is_none()) {
        map_put(st0, "__in_trait_impl", true)
    } else {
        {
            let (_tr, tyvar) = xar_trait_hdr(tf);
            if (tyvar == "") {
                map_put(st0, "__in_trait_impl", true)
            } else {
                let lookup = (|tl| {
                    xar_trait_form_of(tl, stbl)
                });
                map_put(map_put(map_put(st0, "__outer_tparams", vec![xar_trait_self_bound(tf, head(tail(head(tail(tf)))), lookup)]), "__outer_tp_names", map_put(HashMap::new(), tyvar, "Self")), "__in_trait_impl", true)
            }
        }
    };
    let code = xar_render_defun_env(cons(sym("def"), tail(dd)), None, env, st1, "rust");
    let open = string_find(code, " {\n", 0);
    let inner = if (open < 0) {
        ""
    } else {
        xar_trim_trailing_blank((&code[al_wrap((open + 3))..code.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    };
    let n = inner.len();
    let inner2 = if ((n >= 2) &&
            ((&inner[al_wrap((n - 2))..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "}\n")) {
        (&inner[0..al_wrap((n - 2))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    } else {
        inner
    };
    let bind_line = concat("        let ", p0, " = ", (if al_truthy(&(do_clone)) { "self.clone()" } else { "self" }), ";\n");
    concat(bind_line, xar_indent_block(inner2, "    "))
}

/// Render a Rust `impl Trait for Type` block for a dyn-used trait, emitting `&self` methods and associated type bindings.
pub fn xar_t18b_rust_dyn_impl(f: Val, env: Val, stbl: Val) -> String {
    let (traw, ty) = xar_impl_hdr(f);
    let kw = xar_env_kw(env);
    let cm = xar_env_curmod(env);
    let tkey = xar_resolve_trait_key_env(traw, env, stbl);
    let tmod = xar_key_mod(tkey);
    let tf = xar_trait_form_of(tkey, stbl);
    let tname = xar_trait_pascal_in(traw, env, stbl, kw, "rust");
    let note = xar_sanitize_comment(concat("Alien impl (", tname, " ", xar_ty_expr_label(ty), ")"), true);
    let recs = xar_trait_impl_recs(tkey, stbl);
    let rs_emit_fwd = if (!al_truthy(&(xar_t15_trait_p(tf)))) {
        (if (cm == tmod) { xar_impl_is_last_in_mod_p(f, cm, tmod, recs) } else { None })
    } else {
        None
    };
    let fwd = (if al_truthy(&(rs_emit_fwd)) { xar_rust_trait_forwarders(tkey, env, stbl) } else { "" });
    let (tvars, bounds, stbl_ip) = xar_impl_tparams(f, stbl, "rust", kw);
    let tystr = xar_render_type_in(ty, "rust", kw, env, xar_stbl_rust_dyn(stbl_ip, "rust"));
    let as_lines = bytes_concat(
        xar_map_list(
            xar_t15_assocs(f),
            (|a| {
                concat("    type ", xar_pascal_ident(head(tail(a)).to_string(), kw), " = ", xar_render_type_in(nth(2, a), "rust", kw, env, stbl_ip), ";\n")
            })
        )
    );
    let ds = xar_filter(
        xar_impl_members(f),
        (|d| {
            (!(al_truthy(&(xar_impl_member_stub_p(f, d)))))
        })
    );
    let st_m = if xar_impl_cons(f).is_none() {
        stbl
    } else {
        map_put((if stbl.is_none() { HashMap::new() } else { stbl }), "__outer_tparams", xar_impl_cons(f))
    };
    let items = xar_t18b_rust_dyn_impl_items(ds, tf, env, st_m, kw, None);
    concat("// ", note, "\nimpl", xar_br_tgen(tvars, bounds, env, stbl, kw, "rust", None), " ", tname, " for ", tystr, " {\n", as_lines, items, "}\n\n", fwd)
}

/// Render each `&self` method item inside a dyn-used Rust `impl` block.
// local
fn xar_t18b_rust_dyn_impl_items(ds: Val, tf: Val, env: Val, stbl: Val, kw: Val, acc: Val) -> String {
    if ds.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let d = head(ds);
        let mraw = xar_impl_member_name(d);
        let nm = xar_sanitize_ident(mraw, "rust", kw);
        let (params, has_ret, ret) = xar_def_sig_parts(d);
        let p0 = if pairp(params) {
            {
                let (ps, _ht, _t) = xar_split_typed_item(head(params));
                xar_sanitize_ident(ps.to_string(), "rust", kw)
            }
        } else {
            "_self"
        };
        let rest_ps = (if pairp(params) { tail(params) } else { None });
        let (pn, pt) = xar_prep_struct_fields_in(rest_ps, env, stbl, "rust", kw, None, None);
        let pstr = xar_t18b_fmt_typed_params(pn, pt, "Val", ": ", ", ", None);
        let sig_ps = (if (pstr.len() == 0) { "&self" } else { concat("&self, ", pstr) });
        let rstr = (if al_truthy(&(has_ret)) { xar_render_type_in(ret, "rust", kw, env, stbl) } else { "Val" });
        let bstr = xar_t18b_rust_dyn_method_body(tf, d, p0, true, env, stbl);
        xar_t18b_rust_dyn_impl_items(tail(ds), tf, env, stbl, kw, cons(concat("    fn ", nm, "(", sig_ps, ") -> ", rstr, " {\n", bstr, "    }\n"), acc))
    }
}

/// Emit `#[derive(Clone)]\n` on a Rust struct when it has no `dyn` fields and a dyn trait exists in the program.
pub fn xar_t18b_rust_struct_derive(f: Val, env: Val, stbl: Val) -> String {
    if ((!stbl.is_none()) &&
        al_truthy(&(xar_t18b_stbl_has_dyn_p(stbl))) &&
        (!al_truthy(&(xar_t18b_has_dyn_p(tail(tail(f))))))) {
        "#[derive(Clone)]\n"
    } else {
        ""
    }
}

/// Return true when `stbl` records at least one dyn-used trait declaration.
// local
fn xar_t18b_stbl_has_dyn_p(stbl: Val) -> bool {
    xar_t18b_any_p(map_keys(stbl), (|k| {
        if al_truthy(&(string_eq_at(k, 0, "__trait_"))) {
            if (!(al_truthy(&(string_eq_at(k, 0, "__trait_of_"))))) {
                if (!(al_truthy(&(string_eq_at(k, 0, "__trait_pascal_"))))) {
                    if (!(al_truthy(&(string_eq_at(k, 0, "__trait_methods_"))))) {
                        xar_t18b_trait_is_dyn_p(stbl.get(k))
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
    }))
}

/// Adjust Rust bound-call arguments when calling a `&self` method on a dyn-used trait bound (`&recv` for arg 0).
pub fn xar_t18b_rust_bound_args(raw_hd: String, vals: Val, env: Val, stbl: Val) -> Val {
    if (pairp(vals) && al_truthy(&(xar_t18b_method_is_dyn_p(raw_hd, env, stbl)))) {
        let a0 = head(vals);
        let n = a0.len();
        let base = if ((n > 8) &&
                ((&a0[al_wrap((n - 8))..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == ".clone()")) {
            (&a0[0..al_wrap((n - 8))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else {
            a0
        };
        cons(concat("&", base), tail(vals))
    } else {
        vals
    }
}

/// Adjust Rust monomorphic forwarder call expression when `tf` is a dyn-used trait (`x.m(args...)`).
pub fn xar_t18b_rust_fwd_call(tf: Val, tv: String, nm: String, pn: Val) -> String {
    if (al_truthy(&(xar_t18b_trait_is_dyn_p(tf))) && pairp(pn)) {
        concat(head(pn), ".", nm, "(", string_join(tail(pn), ", "), ")")
    } else {
        concat(tv, "::", nm, "(", string_join(pn, ", "), ")")
    }
}

/// Resolve the JS/TS impl dictionary expression for `(owner-tkey, concrete-ty)`, or `nil` when none matches.
// local
fn xar_t18b_jsts_impl_obj(owner_tkey: String, cty: Val, env: Val, stbl: Val, kw: Val, lang: String) -> Val {
    if cty.is_none() {
        None
    } else {
        let tf = xar_trait_form_of(owner_tkey, stbl);
        let recs = xar_trait_impl_recs(owner_tkey, stbl);
        let want = xar_ty_expr_label(cty);
        let want_head = xar_t15_nat_pattern_label(cty);
        let hit = xar_t18b_find_impl_for_ty(recs, want, want_head);
        if hit.is_none() {
            None
        } else {
            let imp = xar_impl_rec_form(hit);
            let is_t15 = xar_t15_trait_p(tf);
            let tname = xar_trait_pascal_in(owner_tkey, env, stbl, kw, lang);
            if al_truthy(&(is_t15)) {
                let wn = xar_t15_pjtr_witness_name(
                    xar_t15_impl_trait(imp).to_string(),
                    xar_t15_impl_types(imp),
                    env,
                    stbl,
                    kw,
                    lang
                );
                let cs = xar_impl_cons(imp);
                if ((lang == "ts") && (!cs.is_none())) {
                    concat(wn, "()")
                } else {
                    wn
                }
            } else {
                let (_tr, ity) = xar_impl_hdr(imp);
                let lbl = xar_impl_label_in(owner_tkey, tname, ity, env, stbl, kw, lang);
                let cs = xar_impl_cons(imp);
                if ((lang == "ts") && (!cs.is_none())) {
                    let targs = if (pairp(cty) && pairp(tail(cty))) {
                        xar_map_list(
                            tail(cty),
                            (|t0| {
                                xar_render_type_in(t0, "ts", kw, env, stbl)
                            })
                        )
                    } else {
                        xar_map_list(
                            cs,
                            (|_c| {
                                "any"
                            })
                        )
                    };
                    concat(lbl, "<", string_join(targs, ", "), ">()")
                } else {
                    lbl
                }
            }
        }
    }
}

/// Locate the impl record in `recs` matching exact type label `want`, or parameterized head `want-head`.
// local
fn xar_t18b_find_impl_for_ty(recs: Val, want: String, want_head: String) -> Val {
    let exact = head(xar_filter(
        recs,
        (|r| {
            let (_t, ity) = xar_impl_hdr(xar_impl_rec_form(r));
            (xar_ty_expr_label(ity) == want)
        })
    ));
    if (!exact.is_none()) {
        exact
    } else {
        head(xar_filter(
            recs,
            (|r| {
                let (_t, ity) = xar_impl_hdr(xar_impl_rec_form(r));
                (xar_t15_nat_pattern_label(ity) == want_head)
            })
        ))
    }
}

/// Render JS/TS method closure entries `{ m1: (a, b) => Impl.m1(__d, a, b), ... }` for `pack-dyn`.
// local
fn xar_t18b_jsts_pack_entries(oms: Val, cty: Val, env: Val, stbl: Val, kw: Val, lang: String, traw: String, acc: Val) -> String {
    if oms.is_none() {
        string_join(reverse(acc), ", ")
    } else {
        let owner = head(head(oms));
        let mdecl = tail(head(oms));
        let tf = xar_trait_form_of(owner, stbl);
        let obj = xar_t18b_jsts_impl_obj(owner, cty, env, stbl, kw, lang);
        let (mraw, params, _hr, _rt) = xar_trait_method_parts(mdecl);
        let mnm = xar_sanitize_ident(mraw, lang, kw);
        let rest_ps = (if pairp(params) { tail(params) } else { None });
        let pnames = xar_map_list(
            rest_ps,
            (|p| {
                let (ps, _ht, _t) = xar_split_typed_item(p);
                xar_sanitize_ident(ps.to_string(), lang, kw)
            })
        );
        let pstr = if (lang == "ts") {
            {
                let (pn, pt) = xar_prep_struct_fields_in(rest_ps, env, stbl, "ts", kw, None, None);
                xar_t18b_fmt_typed_params(pn, pt, "unknown", ": ", ", ", None)
            }
        } else {
            string_join(pnames, ", ")
        };
        let call_args = (if pnames.is_none() { "__d" } else { concat("__d, ", string_join(pnames, ", ")) });
        if (!obj.is_none()) {
            xar_t18b_jsts_pack_entries(tail(oms), cty, env, stbl, kw, lang, traw, cons(concat(mnm, ": (", pstr, ") => ", obj, ".", mnm, "(", call_args, ")"), acc))
        } else if ((!tf.is_none()) &&
            (!al_truthy(&(xar_t15_trait_p(tf)))) &&
            (!((xar_trait_impl_recs(owner, stbl)).is_none()))) {
            xar_t18b_jsts_pack_entries(tail(oms), cty, env, stbl, kw, lang, traw, cons(concat(mnm, ": (", pstr, ") => ", mnm, "(", call_args, ")"), acc))
        } else {
            panic!("{}", concat("render: (pack-dyn ", traw, ") requires a statically known receiver type in ", lang));
        }
    }
}

/// Render `(__xar_t18b_dyn_pack meta expr)` in Python, JavaScript, TypeScript, or Rust.
pub fn xar_t18b_pjtr_dyn_pack(args: Val, env: Val, stbl: Val, lang: String) -> String {
    let meta = head(args);
    let tkey = head(meta);
    let cty = head(tail(meta));
    let spec = nth(2, meta);
    let ret_ty = nth(3, meta);
    let e_str = xar_render_expr(head(tail(args)), env, stbl, lang);
    let kw = xar_env_kw(env);
    let tf = xar_trait_form_of(tkey, stbl);
    if (lang == "rust") {
        concat("(Box::new(", e_str, ") as ", xar_t18b_render_dyn_type(ret_ty, "rust", kw, env, stbl, None), ")")
    } else if (lang == "py") {
        if ((!tf.is_none()) && al_truthy(&(xar_t15_trait_p(tf)))) {
            let hit = if cty.is_none() {
                None
            } else {
                xar_t18b_find_impl_for_ty(xar_trait_impl_recs(tkey, stbl), xar_ty_expr_label(cty), xar_t15_nat_pattern_label(cty))
            };
            if hit.is_none() {
                panic!("{}", concat("render: (pack-dyn ", format_sexp(spec), ") requires a statically known receiver type in py"));
            } else {
                let wn = xar_t15_pjtr_witness_name(
                    xar_t15_impl_trait(xar_impl_rec_form(hit)).to_string(),
                    xar_t15_impl_types(xar_impl_rec_form(hit)),
                    env,
                    stbl,
                    kw,
                    "py"
                );
                concat("(", wn, ", ", e_str, ")")
            }
        } else {
            e_str
        }
    } else {
        if tf.is_none() {
            panic!("{}", concat("render: (pack-dyn ", format_sexp(spec), ") for undeclared trait is not supported in ", lang));
        } else {
            let oms = xar_t18b_dyn_all_methods(tkey, stbl);
            let ents = xar_t18b_jsts_pack_entries(oms, cty, env, stbl, kw, lang, format_sexp(spec), None);
            let dty = if ((lang == "ts") && (!cty.is_none())) {
                concat(": ", xar_render_type_in(cty, "ts", kw, env, stbl))
            } else {
                ""
            };
            let tann = if (lang == "ts") {
                concat(": ", xar_t18b_render_dyn_type(ret_ty, "ts", kw, env, stbl, None))
            } else {
                ""
            };
            concat("((__d", dty, ")", tann, " => ({ ", ents, " }))(", e_str, ")")
        }
    }
}

/// Coerce string literals to `String` on Rust `dyn` method call arguments whose trait method param is `str`.
// local
fn xar_t18b_rust_dyn_call_args(raw_args: Val, vals: Val, params: Val, stbl: Val, acc: Val) -> Val {
    if vals.is_none() {
        reverse(acc)
    } else {
        let v = head(vals);
        let r = (if pairp(raw_args) { head(raw_args) } else { None });
        let p = (if pairp(params) { head(params) } else { None });
        let is_str = if (!p.is_none()) {
            {
                let (_ps, ht, ty) = xar_split_typed_item(p);
                if al_truthy(&(ht)) {
                    (if symbolp(ty) { xar_str_eq2(string_downcase(ty.to_string()), "str", "string") } else { None })
                } else {
                    None
                }
            }
        } else {
            None
        };
        let out = if (al_truthy(&(is_str)) && (stringp(r) || al_eq(xar_infer_arg_ty(r, stbl), sym("str")))) {
            if al_truthy(&(xar_str_contains_p(v, ".to_string()"))) {
                v
            } else {
                concat(xar_wrap_recv(v), ".to_string()")
            }
        } else {
            v
        };
        xar_t18b_rust_dyn_call_args((if pairp(raw_args) { tail(raw_args) } else { None }), tail(vals), (if pairp(params) { tail(params) } else { None }), stbl, cons(out, acc))
    }
}

/// Render `(__xar_t18b_dyn_call meta recv args...)` in Python, JavaScript, TypeScript, or Rust.
pub fn xar_t18b_pjtr_dyn_call(args: Val, env: Val, stbl: Val, lang: String) -> String {
    let meta = head(args);
    let tkey = head(meta);
    let owner = head(tail(meta));
    let mraw = (nth(2, meta)).to_string();
    let recv_ast = head(tail(args));
    let call_asts = tail(tail(args));
    let kw = xar_env_kw(env);
    let tf = xar_trait_form_of(tkey, stbl);
    let otf = xar_trait_form_of(owner, stbl);
    let recv = xar_render_expr(recv_ast, env, stbl, lang);
    let vals0 = xar_render_expr_list(call_asts, env, stbl, lang, None);
    let mnm = xar_sanitize_ident(mraw, lang, kw);
    if (lang == "py") {
        if ((!tf.is_none()) && al_truthy(&(xar_t15_trait_p(tf)))) {
            let a = if vals0.is_none() {
                concat(xar_wrap_recv(recv), "[1]")
            } else {
                concat(xar_wrap_recv(recv), "[1], ", string_join(vals0, ", "))
            };
            concat(xar_wrap_recv(recv), "[0].", mnm, "(", a, ")")
        } else if (!((xar_trait_impl_recs(owner, stbl)).is_none())) {
            let fn_ = xar_env_lookup_in_opt(mraw, env, stbl, "py", None);
            concat(fn_, "(", string_join(cons(recv, vals0), ", "), ")")
        } else {
            concat(xar_wrap_recv(recv), ".", mnm, "(", string_join(vals0, ", "), ")")
        }
    } else if (lang == "rust") {
        let mdecl = if otf.is_none() {
            None
        } else {
            head(xar_filter(
                xar_trait_methods(otf),
                (|d| {
                    (string_downcase(head(d).to_string()) == string_downcase(mraw))
                })
            ))
        };
        let ps = if mdecl.is_none() {
            None
        } else {
            {
                let (_m, p0, _h, _r) = xar_trait_method_parts(mdecl);
                if pairp(p0) {
                    tail(p0)
                } else {
                    None
                }
            }
        };
        let vals = xar_t18b_rust_dyn_call_args(call_asts, vals0, ps, stbl, None);
        concat(xar_wrap_recv(recv), ".", mnm, "(", string_join(vals, ", "), ")")
    } else {
        concat(xar_wrap_recv(recv), ".", mnm, "(", string_join(vals0, ", "), ")")
    }
}

/// Return true when `ty` is a non-generic local struct defined in this Go package (can hold Go receiver methods directly).
// local
fn xar_t18b_go_local_struct_p(ty: Val, env: Val, stbl: Val) -> bool {
    if (stbl.is_none() || (!symbolp(ty))) {
        None
    } else {
        let low = string_downcase(ty.to_string());
        let cm = (if env.is_none() { None } else { xar_env_curmod(env) });
        let key = if ((!cm.is_none()) && stbl.contains_key(concat("__is_struct_", cm, "/", low))) {
            concat(cm, "/", low)
        } else {
            low
        };
        (
            stbl.contains_key(concat("__is_struct_", key)) &&
            (stbl.get(concat("__type_tparams_", key))).is_none()
        )
    }
}

/// Go wrapper struct name for a non-local or T15 impl packed into `dyn` (`sourceDynI64`).
// local
fn xar_t18b_go_wrap_name(tname: String, ty: Val, env: Val, stbl: Val, kw: Val) -> String {
    xar_go_sanitize_ident(concat(tname, "-dyn-", xar_go_impl_ty_label(ty, env, stbl)), kw)
}

/// Render a Go non-generic `type Source interface { readKey(k string) *string }` for a unary dyn-used trait.
pub fn xar_t18b_go_dyn_trait(f: Val, env: Val, stbl: Val) -> String {
    let (traw, _tyvar) = xar_trait_hdr(f);
    let kw = xar_env_kw(env);
    let tname = xar_go_trait_name_in(traw, env, stbl, kw);
    let sups = xar_map_list(
        xar_trait_super_raws(f),
        (|r| {
            concat("\t", xar_go_trait_name_in(r, env, stbl, kw), "\n")
        })
    );
    let body = xar_t18b_go_dyn_iface_methods(xar_trait_methods(f), env, stbl, kw, None, None);
    concat("// ", xar_sanitize_comment(xar_trait_note(tname), None), "\n", xar_t18b_trait_eff_comment(f, "// "), "type ", tname, " interface {\n", bytes_concat(sups), body, "}\n\n")
}

/// Render a companion `type SeqDyn[Elem any] interface { seqHead() Elem }` after a T15 dyn-used Go trait.
pub fn xar_t18b_go_t15_dyn_iface(f: Val, env: Val, stbl: Val) -> String {
    if (!al_truthy(&(xar_t18b_trait_is_dyn_p(f)))) {
        ""
    } else {
        let (traw, _tyvar) = xar_trait_hdr(f);
        let kw = xar_env_kw(env);
        let tkey = xar_resolve_trait_key_env(traw, env, stbl);
        let tname = xar_go_trait_name_in(traw, env, stbl, kw);
        let anames = xar_t15_nat_trait_assoc_names(f);
        let avars = xar_map_list(
            anames,
            (|a| {
                xar_go_pascal_ident(a.to_string(), kw)
            })
        );
        let tpset = xar_t18b_assoc_tpset(anames, avars, HashMap::new());
        let stbl_tp = xar_stbl_with_tpset(stbl, tpset);
        let all_ms = xar_map_list(xar_t18b_dyn_all_methods(tkey, stbl), cdr);
        let body = xar_t18b_go_dyn_iface_methods(all_ms, env, stbl_tp, kw, tpset, None);
        concat("type ", tname, "Dyn", if avars.is_none() {
            ""
        } else {
            concat("[", string_join(
                xar_map_list(
                    avars,
                    (|v| {
                        concat(v, " any")
                    })
                ),
                ", "
            ), "]")
        }, " interface {\n", body, "}\n\n")
    }
}

/// Emit receiver-less Go interface method signatures for a `dyn` interface.
// local
fn xar_t18b_go_dyn_iface_methods(ms: Val, env: Val, stbl: Val, kw: Val, tpset: Val, acc: Val) -> String {
    if ms.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let (mraw, params, has_ret, ret) = xar_trait_method_parts(head(ms));
        let rest_ps = (if pairp(params) { tail(params) } else { None });
        xar_t18b_go_dyn_iface_methods(tail(ms), env, stbl, kw, tpset, cons(
            concat("\t", xar_go_sanitize_ident(mraw, kw), "(", xar_go_sig_params(rest_ps, env, stbl, kw, tpset, None), ") ", if al_truthy(&(has_ret)) {
                xar_go_render_ret_type_tp(ret, kw, env, stbl, tpset)
            } else {
                "any"
            }, "\n"),
            acc
        ))
    }
}

/// Render Go receiver methods (on local structs) or a wrapper struct (for builtins/non-local/T15 types) for a dyn impl.
pub fn xar_t18b_go_dyn_impl_extra(f: Val, env: Val, stbl: Val) -> String {
    let (traw, ty) = xar_impl_hdr(f);
    let kw = xar_env_kw(env);
    let cm = xar_env_curmod(env);
    let tkey = xar_resolve_trait_key_env(traw, env, stbl);
    let tf = xar_trait_form_of(tkey, stbl);
    if (tf.is_none() || (!al_truthy(&(xar_t18b_trait_is_dyn_p(tf)))) || (!xar_impl_cons(f).is_none())) {
        ""
    } else {
        let tname = xar_go_trait_name_in(traw, env, stbl, kw);
        let is_t15 = xar_t15_trait_p(tf);
        let tystr = xar_go_render_type(ty, kw, env, stbl);
        let direct = (if (!al_truthy(&(is_t15))) { xar_t18b_go_local_struct_p(ty, env, stbl) } else { None });
        let base = xar_impl_base_raw_in(tkey, cm, ty);
        if al_truthy(&(direct)) {
            concat(xar_t18b_go_direct_methods(xar_impl_members(f), tystr, base, env, stbl, kw, None), "var _ ", tname, " = ", tystr, "{}\n\n")
        } else {
            let wn = xar_t18b_go_wrap_name(tname, ty, env, stbl, kw);
            let oms = xar_t18b_dyn_all_methods(tkey, stbl);
            let anames = xar_t15_nat_trait_assoc_names(tf);
            let bmap = xar_t18b_assoc_bind_map(xar_map_list(
                xar_t15_assocs(f),
                (|a| {
                    cons(head(tail(a)), nth(2, a))
                })
            ), HashMap::new());
            let aargs = xar_t18b_render_assoc_vals(anames, bmap, "go", kw, env, stbl, None);
            let iface = if (!al_truthy(&(is_t15))) {
                tname
            } else {
                concat(tname, "Dyn[", string_join(aargs, ", "), "]")
            };
            let ms_code = xar_t18b_go_wrap_methods(oms, wn, ty, bmap, env, stbl, kw, None);
            concat("type ", wn, " struct{ recv ", tystr, " }\n\n", ms_code, "var _ ", iface, " = ", wn, "{}\n\n")
        }
    }
}

/// Emit direct Go value-receiver methods on local struct `tystr` forwarding to per-impl functions.
// local
fn xar_t18b_go_direct_methods(ds: Val, tystr: String, base: String, env: Val, stbl: Val, kw: Val, acc: Val) -> String {
    if ds.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let d = head(ds);
        let mlow = string_downcase(xar_impl_member_name(d));
        let fn_ = xar_go_mod_fn_name(concat(base, "-", mlow), env, stbl, kw);
        let (params, has_ret, ret) = xar_def_sig_parts(d);
        let rest_ps = (if pairp(params) { tail(params) } else { None });
        let rargs = xar_go_sig_args(rest_ps, kw, None);
        let all_args = (if (rargs.len() == 0) { "x" } else { concat("x, ", rargs) });
        xar_t18b_go_direct_methods(tail(ds), tystr, base, env, stbl, kw, cons(
            concat("func (x ", tystr, ") ", xar_go_sanitize_ident(mlow, kw), "(", xar_go_sig_params(rest_ps, env, stbl, kw, None, None), ") ", (if al_truthy(&(has_ret)) { xar_go_render_ret_type(ret, kw, env, stbl) } else { "any" }), " {\n", "\treturn ", fn_, "(", all_args, ")\n}\n\n"),
            acc
        ))
    }
}

/// Emit wrapper methods on Go struct `wn` for all trait + supertrait methods.
// local
fn xar_t18b_go_wrap_methods(oms: Val, wn: String, ty: Val, bmap: Val, env: Val, stbl: Val, kw: Val, acc: Val) -> String {
    if oms.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let owner = head(head(oms));
        let mdecl = tail(head(oms));
        let otf = xar_trait_form_of(owner, stbl);
        let is_t15 = xar_t15_trait_p(otf);
        let cm = xar_env_curmod(env);
        let (mraw, params, has_ret, ret0) = xar_trait_method_parts(mdecl);
        let rest_ps = (if pairp(params) { tail(params) } else { None });
        let rargs = xar_go_sig_args(rest_ps, kw, None);
        let all_args = (if (rargs.len() == 0) { "w.recv" } else { concat("w.recv, ", rargs) });
        let ret = xar_t18b_subst_assocs(ret0, bmap);
        let call = if al_truthy(&(is_t15)) {
            concat(xar_t15_go_witness_name(string_to_symbol(xar_key_base(owner)), vec![ty], kw, stbl), "{}.", xar_t15_go_method_name(mraw, kw), "(", all_args, ")")
        } else {
            concat(xar_go_mod_fn_name(
                concat(xar_impl_base_raw_in(owner, cm, ty), "-", string_downcase(mraw)),
                env,
                stbl,
                kw
            ), "(", all_args, ")")
        };
        xar_t18b_go_wrap_methods(tail(oms), wn, ty, bmap, env, stbl, kw, cons(
            concat("func (w ", wn, ") ", xar_go_sanitize_ident(mraw, kw), "(", xar_go_sig_params(rest_ps, env, stbl, kw, None, None), ") ", (if al_truthy(&(has_ret)) { xar_go_render_ret_type(ret, kw, env, stbl) } else { "any" }), " {\n", "\treturn ", call, "\n}\n\n"),
            acc
        ))
    }
}

/// Render `(__xar_t18b_dyn_pack meta expr)` in Go as `Source(e)` (or `Source(sourceDynI64{recv: e})`).
pub fn xar_t18b_go_dyn_pack(args: Val, env: Val, stbl: Val) -> String {
    let meta = head(args);
    let tkey = head(meta);
    let cty = head(tail(meta));
    let spec = nth(2, meta);
    let ret_ty = nth(3, meta);
    let kw = xar_env_kw(env);
    let tf = xar_trait_form_of(tkey, stbl);
    let e_str = xar_go_render_expr(head(tail(args)), env, stbl);
    let iface = xar_t18b_render_dyn_type(ret_ty, "go", kw, env, stbl, None);
    if tf.is_none() {
        panic!("{}", concat("render: (pack-dyn ", format_sexp(spec), ") for undeclared trait is not supported in go"));
    } else if cty.is_none() {
        panic!("{}", concat("render: (pack-dyn ", format_sexp(spec), ") requires a statically known receiver type in go"));
    } else if ((!al_truthy(&(xar_t15_trait_p(tf)))) &&
        al_truthy(&(xar_t18b_go_local_struct_p(cty, env, stbl)))) {
        concat(iface, "(", e_str, ")")
    } else {
        let wn = xar_t18b_go_wrap_name(xar_go_trait_name_in(tkey, env, stbl, kw), cty, env, stbl, kw);
        concat(iface, "(", wn, "{recv: ", e_str, "})")
    }
}

/// Render `(__xar_t18b_dyn_call meta recv args...)` in Go as `d.readKey(k)` (direct slice index for `vec-ref`/`at`, narrowing `any` expressions when needed).
pub fn xar_t18b_go_dyn_call(args: Val, env: Val, stbl: Val) -> String {
    let meta = head(args);
    let mraw = (nth(2, meta)).to_string();
    let spec = nth(3, meta);
    let kw = xar_env_kw(env);
    let recv_ast = head(tail(args));
    let is_idx = if pairp(recv_ast) {
        if symbolp(head(recv_ast)) {
            if al_truthy(&(xar_str_eq2(string_downcase(head(recv_ast).to_string()), "vec-ref", "at"))) {
                (pairp(tail(recv_ast)) && pairp(tail(tail(recv_ast))))
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    };
    let iface = xar_t18b_render_dyn_type(vec![sym("dyn"), spec], "go", kw, env, stbl, None);
    let recv = (if al_truthy(&(is_idx)) { concat(xar_go_wrap_recv(xar_go_render_expr(head(tail(recv_ast)), env, stbl)), "[", xar_go_render_expr(nth(2, recv_ast), env, stbl), "]") } else { (if (symbolp(recv_ast) || (pairp(recv_ast) && al_eq(head(recv_ast), sym("__xar_t18b_dyn_pack")))) { xar_go_wrap_recv(xar_go_render_expr(recv_ast, env, stbl)) } else { concat("alNarrow[", iface, "](", xar_go_render_expr(recv_ast, env, stbl), ")") }) });
    let vals = xar_go_render_expr_list(tail(tail(args)), env, stbl, None);
    concat(recv, ".", xar_go_sanitize_ident(mraw, kw), "(", string_join(vals, ", "), ")")
}

/// Return the Go element type string when every element of a `list`/`vec` literal is a `__xar_t18b_dyn_pack` of the same dyn type.
pub fn xar_t18b_go_dyn_list_elem(args: Val, env: Val, stbl: Val) -> Val {
    if (!pairp(args)) {
        None
    } else {
        let t0 = xar_t18b_pack_ret_ty(head(args));
        if ((!t0.is_none()) &&
            al_truthy(&(xar_all_p(
                tail(args),
                (|a| {
                    (xar_t18b_pack_ret_ty(a) == t0)
                })
            )))) {
            xar_t18b_render_dyn_type(t0, "go", xar_env_kw(env), env, stbl, None)
        } else {
            None
        }
    }
}

/// Return true when `f` is a parameterized impl targeting a local generic struct `(StructName t1 ...)`.
pub fn xar_t18b_go_pstruct_impl_p(f: Val, env: Val, stbl: Val) -> bool {
    let cs = xar_impl_cons(f);
    if (cs.is_none() || stbl.is_none()) {
        None
    } else {
        let (_tr, ty) = xar_impl_hdr(f);
        if (pairp(ty) && symbolp(head(ty)) && pairp(tail(ty))) {
            let low = string_downcase(head(ty).to_string());
            let cm = (if env.is_none() { None } else { xar_env_curmod(env) });
            let key = if ((!cm.is_none()) && stbl.contains_key(concat("__is_struct_", cm, "/", low))) {
                concat(cm, "/", low)
            } else {
                low
            };
            (
                stbl.contains_key(concat("__is_struct_", key)) &&
                (!((stbl.get(concat("__type_tparams_", key))).is_none()))
            )
        } else {
            None
        }
    }
}

/// Return true when `ty` mentions any type parameter declared in `cs`.
// local
fn xar_t18b_ty_mentions_any_p(ty: Val, cs: Val) -> bool {
    xar_t18b_any_p(cs, (|c| {
        xar_t18b_ty_mentions_p(ty, string_downcase((if pairp(c) { head(c) } else { c }).to_string()), None)
    }))
}

/// Return true when impl method `d` can dispatch via a monomorphic Go interface method on receiver param 0.
// local
fn xar_t18b_go_pstruct_method_ok_p(d: Val, ty: Val, cs: Val) -> bool {
    let (params, has_ret, ret) = xar_def_sig_parts(d);
    if pairp(params) {
        if al_truthy(&({
                let (_p0, ht0, ty0) = xar_split_typed_item(head(params));
                (if al_truthy(&(ht0)) { (ty0 == ty) } else { None })
            })) {
            (
                (!(al_truthy(&(xar_t18b_any_p(tail(params), (|p| {
                    let (_pn, ht, pt) = xar_split_typed_item(p);
                    (if al_truthy(&(ht)) { xar_t18b_ty_mentions_any_p(pt, cs) } else { None })
                })))))) &&
                ((!al_truthy(&(has_ret))) || (!(al_truthy(&(xar_t18b_ty_mentions_any_p(ret, cs))))))
            )
        } else {
            None
        }
    } else {
        None
    }
}

/// Go interface-method name for a parameterized generic struct impl (`alDispStoreStoreGet`).
// local
fn xar_t18b_go_pstruct_mname(tkey: String, mlow: String, kw: Val) -> String {
    xar_go_sanitize_ident(concat("al-disp-", xar_slash_to_dash(tkey), "-", mlow), kw)
}

/// Format bare Go parameter types (`int64, string`) for an inline interface assertion signature.
// local
fn xar_t18b_go_param_types(ps: Val, env: Val, stbl: Val, kw: Val, acc: Val) -> String {
    if (!pairp(ps)) {
        string_join(reverse(acc), ", ")
    } else {
        let (_ps, ht, ty) = xar_split_typed_item(head(ps));
        xar_t18b_go_param_types(tail(ps), env, stbl, kw, cons((if al_truthy(&(ht)) { xar_go_render_type(ty, kw, env, stbl) } else { "any" }), acc))
    }
}

/// Go receiver declarations can name positional type variables, not partial or repeated type patterns.
// local
fn xar_t18b_go_pstruct_bare_args_p(args: Val, cs: Val, seen: Val) -> bool {
    if args.is_none() {
        true
    } else {
        let arg = head(args);
        let nm = (if symbolp(arg) { string_downcase(arg.to_string()) } else { "" });
        if (!(nm == "")) {
            if (!seen.contains_key(nm)) {
                if al_truthy(&(xar_t18b_any_p(cs, (|c| {
                        (nm == string_downcase((if pairp(c) { head(c) } else { c }).to_string()))
                    })))) {
                    xar_t18b_go_pstruct_bare_args_p(tail(args), cs, map_put(seen, nm, true))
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

/// Emit Go receiver methods on a local generic struct for a parameterized impl so multi-impl forwarders
/// dispatch any instantiation (`Wrap[Adder]`, `Wrap[Fixed]`) safely, or fail closed if Go cannot express the pattern.
pub fn xar_t18b_go_pstruct_methods(f: Val, tkey: String, base: String, tvars: Val, stbl_ip: Val, env: Val, stbl: Val, kw: Val) -> String {
    if (!(al_truthy(&(xar_t18b_go_pstruct_impl_p(f, env, stbl))))) {
        ""
    } else {
        let (traw, ty) = xar_impl_hdr(f);
        let cs = xar_impl_cons(f);
        let ds = xar_impl_members(f);
        let bad = xar_filter(
            ds,
            (|d| {
                (!(al_truthy(&(xar_t18b_go_pstruct_method_ok_p(d, ty, cs)))))
            })
        );
        if (pairp(bad) || (!(al_truthy(&(xar_t18b_go_pstruct_bare_args_p(tail(ty), cs, HashMap::new())))))) {
            panic!("{}", concat("render: parameterized generic struct impl ", traw, " ", format_sexp(ty), " is not supported in go"));
        } else {
            let recv_ty = xar_go_render_type(ty, kw, env, stbl_ip);
            let targs = concat("[", string_join(tvars, ", "), "]");
            xar_t18b_go_pstruct_methods_loop(ds, tkey, base, recv_ty, targs, env, stbl, kw, None)
        }
    }
}

/// Emit one Go receiver method per member of a parameterized generic struct impl.
// local
fn xar_t18b_go_pstruct_methods_loop(ds: Val, tkey: String, base: String, recv_ty: String, targs: String, env: Val, stbl: Val, kw: Val, acc: Val) -> String {
    if ds.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let d = head(ds);
        let mlow = string_downcase(xar_impl_member_name(d));
        let dm = xar_t18b_go_pstruct_mname(tkey, mlow, kw);
        let fn_ = concat(xar_go_mod_fn_name(concat(base, "-", mlow), env, stbl, kw), targs);
        let (params, has_ret, ret) = xar_def_sig_parts(d);
        let rest_ps = (if pairp(params) { tail(params) } else { None });
        let rargs = xar_go_sig_args(rest_ps, kw, None);
        let all_args = (if (rargs.len() == 0) { "x" } else { concat("x, ", rargs) });
        xar_t18b_go_pstruct_methods_loop(tail(ds), tkey, base, recv_ty, targs, env, stbl, kw, cons(
            concat("func (x ", recv_ty, ") ", dm, "(", xar_go_sig_params(rest_ps, env, stbl, kw, None, None), ") ", (if al_truthy(&(has_ret)) { xar_go_render_ret_type(ret, kw, env, stbl) } else { "any" }), " {\n", "\treturn ", fn_, "(", all_args, ")\n}\n\n"),
            acc
        ))
    }
}

/// Emit a Go forwarder clause dispatching a parameterized generic struct impl through its monomorphic interface method,
/// or `nil` when `f` is not a local generic struct impl.
pub fn xar_t18b_go_pstruct_fwd_clause(f: Val, d: Val, tkey: String, mlow: String, fnames: Val, vn: String, last: bool, ienv: Val, stbl: Val, kw: Val) -> Val {
    if (!(al_truthy(&(xar_t18b_go_pstruct_impl_p(f, ienv, stbl))))) {
        None
    } else {
        let (traw, ty) = xar_impl_hdr(f);
        let cs = xar_impl_cons(f);
        if ((!(al_truthy(&(xar_t18b_go_pstruct_method_ok_p(d, ty, cs))))) ||
            fnames.is_none() ||
            (!(vn == head(fnames)))) {
            panic!("{}", concat("render: parameterized generic struct impl ", traw, " ", format_sexp(ty), " is not supported in go"));
        } else {
            let (params, has_ret, ret) = xar_def_sig_parts(d);
            let dm = xar_t18b_go_pstruct_mname(tkey, mlow, kw);
            let rest_ps = (if pairp(params) { tail(params) } else { None });
            let ptys = xar_t18b_go_param_types(rest_ps, ienv, stbl, kw, None);
            let rty = (if al_truthy(&(has_ret)) { xar_go_render_ret_type(ret, kw, ienv, stbl) } else { "any" });
            let iface = concat("interface{ ", dm, "(", ptys, ") ", rty, " }");
            let aargs = xar_go_assert_args(tail(fnames), rest_ps, ienv, stbl, kw, None);
            if al_truthy(&(last)) {
                concat("\treturn ", vn, ".(", iface, ").", dm, "(", aargs, ")\n")
            } else {
                concat("\tif __w, ok := ", vn, ".(", iface, "); ok {\n\t\treturn __w.", dm, "(", aargs, ")\n\t}\n")
            }
        }
    }
}

/// Return the `(dyn ...)` result type of `e` when `e` is a `__xar_t18b_dyn_pack`, else `nil`.
// local
fn xar_t18b_pack_ret_ty(e: Val) -> Val {
    if (pairp(e) && al_eq(head(e), sym("__xar_t18b_dyn_pack")) && pairp(tail(e))) {
        nth(3, head(tail(e)))
    } else {
        None
    }
}

/// Canonical Erlang atom tag identifying `(tkey, concrete-ty)` inside `{dyn, Tag, Recv}` (e.g. `source_mem`).
// local
fn xar_t18b_erl_dyn_tag(tkey: String, ty: Val, env: Val, stbl: Val, kw: Val) -> String {
    xar_erl_flat_fn_name(concat(xar_key_base(tkey), "-", xar_ty_expr_label(ty)), None, kw, stbl)
}

/// Canonical Erlang dispatcher function name `al_dyn_<trait>_<method>` for a dyn-used trait method.
// local
fn xar_t18b_erl_dyn_fn(tkey: String, mraw: String, kw: Val, stbl: Val) -> String {
    xar_erl_flat_fn_name(
        concat("al-dyn-", xar_key_base(tkey), "-", string_downcase(mraw)),
        None,
        kw,
        stbl
    )
}

/// Emit `al_dyn_<trait>_<method>({dyn, Tag, Recv}, ...)` Erlang dispatchers for a dyn-used trait at its last impl.
pub fn xar_t18b_erl_dyn_dispatchers(tkey: String, recs: Val, env: Val, stbl: Val) -> String {
    let tf = xar_trait_form_of(tkey, stbl);
    if (tf.is_none() || (!al_truthy(&(xar_t18b_trait_is_dyn_p(tf))))) {
        ""
    } else {
        let oms = xar_t18b_dyn_all_methods(tkey, stbl);
        let kw = xar_erl_env_kw(env);
        xar_t18b_erl_dyn_disp_loop(oms, tkey, recs, env, stbl, kw, None)
    }
}

/// Emit one `al_dyn_<trait>_<method>` function per method in `oms`.
// local
fn xar_t18b_erl_dyn_disp_loop(oms: Val, tkey: String, recs: Val, env: Val, stbl: Val, kw: Val, acc: Val) -> String {
    if oms.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let owner = head(head(oms));
        let mdecl = tail(head(oms));
        let otf = xar_trait_form_of(owner, stbl);
        let is_t15 = xar_t15_trait_p(otf);
        let (mraw, params, _hr, _rt) = xar_trait_method_parts(mdecl);
        let dname = xar_t18b_erl_dyn_fn(tkey, mraw, kw, stbl);
        let pvars = xar_erl_param_vars((if pairp(params) { tail(params) } else { None }), None);
        let clauses = xar_t18b_erl_dyn_clauses(dname, tkey, owner, string_downcase(mraw), is_t15, recs, pvars, kw, stbl, None);
        xar_t18b_erl_dyn_disp_loop(tail(oms), tkey, recs, env, stbl, kw, cons(clauses, acc))
    }
}

/// Build the clauses of one `al_dyn_<trait>_<method>` Erlang dispatcher over every impl record in `recs`.
// local
fn xar_t18b_erl_dyn_clauses(dname: String, tkey: String, owner: String, mlow: String, is_t15: bool, recs: Val, pvars: Val, kw: Val, stbl: Val, acc: Val) -> String {
    if recs.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let rec = head(recs);
        let f = xar_impl_rec_form(rec);
        let imod = xar_impl_rec_mod(rec);
        let last = tail(recs).is_none();
        let (_tr, ty) = xar_impl_hdr(f);
        let tag = xar_t18b_erl_dyn_tag(tkey, ty, None, stbl, kw);
        let call_fn = if al_truthy(&(is_t15)) {
            xar_t15_erl_impl_fn_raw(mlow, xar_t15_impl_types(f), kw, stbl)
        } else {
            xar_erl_flat_fn_name(concat(xar_impl_base_raw_in(owner, imod, ty), "-", mlow), imod, kw, stbl)
        };
        let a_list = (if pvars.is_none() { "Recv" } else { concat("Recv, ", string_join(pvars, ", ")) });
        let h_args = if pvars.is_none() {
            concat("{dyn, ", tag, ", Recv}")
        } else {
            concat("{dyn, ", tag, ", Recv}, ", string_join(pvars, ", "))
        };
        let cl = concat(dname, "(", h_args, ") ->\n    ", call_fn, "(", a_list, ")", (if al_truthy(&(last)) { ".\n\n" } else { ";\n" }));
        xar_t18b_erl_dyn_clauses(dname, tkey, owner, mlow, is_t15, tail(recs), pvars, kw, stbl, cons(cl, acc))
    }
}

/// Render `(__xar_t18b_dyn_pack meta expr)` in Erlang as `{dyn, <tag>, <E>}` per Design Section 10.2.
pub fn xar_t18b_erl_dyn_pack(args: Val, env: Val, stbl: Val) -> Val {
    let meta = head(args);
    let tkey = head(meta);
    let cty = head(tail(meta));
    let spec = nth(2, meta);
    let kw = xar_erl_env_kw(env);
    let tf = xar_trait_form_of(tkey, stbl);
    if (tf.is_none() || cty.is_none()) {
        panic!("{}", concat("render: (pack-dyn ", format_sexp(spec), ") requires a statically known receiver type in erl"));
    } else {
        let hit = xar_t18b_find_impl_for_ty(xar_trait_impl_recs(tkey, stbl), xar_ty_expr_label(cty), xar_t15_nat_pattern_label(cty));
        if hit.is_none() {
            panic!("{}", concat("render: (pack-dyn ", format_sexp(spec), ") has no matching impl for ", format_sexp(cty), " in erl"));
        } else {
            let (_t, ity) = xar_impl_hdr(xar_impl_rec_form(hit));
            let (es, u1) = xar_erl_expr(head(tail(args)), env, stbl, None, 0);
            (concat("{dyn, ", xar_t18b_erl_dyn_tag(tkey, ity, env, stbl, kw), ", ", es, "}"), u1)
        }
    }
}

/// Render `(__xar_t18b_dyn_call meta recv args...)` in Erlang as `al_dyn_<trait>_<method>(Recv, Args...)`.
pub fn xar_t18b_erl_dyn_call(args: Val, env: Val, stbl: Val) -> Val {
    let meta = head(args);
    let tkey = head(meta);
    let mraw = (nth(2, meta)).to_string();
    let kw = xar_erl_env_kw(env);
    let dname = xar_t18b_erl_dyn_fn(tkey, mraw, kw, stbl);
    let (avals, u1) = xar_erl_expr_list(tail(args), env, stbl, None);
    (concat(dname, "(", string_join(avals, ", "), ")"), u1)
}

/// Build the C++20 `make_<trait>_dyn` factory function name for trait `traw` in `env`/`stbl`.
// local
fn xar_t18b_cpp_make_dyn_name(traw: String, env: Val, stbl: Val, kw: Val) -> String {
    let tkey = xar_resolve_trait_key_env(traw, env, stbl);
    let tmod = xar_key_mod(tkey);
    let cm = (if env.is_none() { None } else { xar_env_curmod(env) });
    let fn_ = xar_cpp_sanitize_ident(concat("make-", xar_key_base(tkey), "-dyn"), kw);
    if (tmod.is_none() || (tmod == cm)) {
        fn_
    } else {
        concat(xar_cpp_fmt_mod_path(tmod, kw), "::", fn_)
    }
}

/// Emit C++20 `SourceDyn` base class, `SourceDynModel<T>` wrapper, and `make_source_dyn<T>` factory for a dyn-used trait.
pub fn xar_t18b_cpp_dyn_companion(f: Val, env: Val, stbl: Val) -> String {
    if (!al_truthy(&(xar_t18b_trait_is_dyn_p(f)))) {
        ""
    } else {
        let (traw, tyvar) = xar_trait_hdr(f);
        let kw = xar_env_kw(env);
        let tkey = xar_resolve_trait_key_env(traw, env, stbl);
        let cname = xar_cpp_trait_name_in(traw, env, stbl, kw);
        let dname = concat(cname, "Dyn");
        let mname = concat(cname, "DynModel");
        let mk = xar_cpp_sanitize_ident(concat("make-", xar_key_base(tkey), "-dyn"), kw);
        let is_t15 = xar_t15_trait_p(f);
        let anames = xar_t15_nat_trait_assoc_names(f);
        let avars = xar_map_list(
            anames,
            (|a| {
                xar_pascal_ident(a.to_string(), kw)
            })
        );
        let tpset = xar_t18b_assoc_tpset(anames, avars, HashMap::new());
        let abmap = xar_t18b_assoc_bind_map(xar_map_list(
            anames,
            (|a| {
                cons(a, a)
            })
        ), HashMap::new());
        let stbl_tp = xar_stbl_with_tpset(stbl, tpset);
        let oms = xar_t18b_dyn_all_methods(tkey, stbl);
        let tpl_base = if avars.is_none() {
            ""
        } else {
            concat("template <", string_join(
                xar_map_list(
                    avars,
                    (|v| {
                        concat("typename ", v)
                    })
                ),
                ", "
            ), ">\n")
        };
        let base_targs = if anames.is_none() {
            ""
        } else {
            concat("<", string_join(
                xar_map_list(
                    anames,
                    (|a| {
                        concat("typename ", cname, "<T>::", xar_pascal_ident(a.to_string(), kw))
                    })
                ),
                ", "
            ), ">")
        };
        let base_inst = concat(dname, base_targs);
        let vdecls = xar_t18b_cpp_dyn_vdecls(oms, abmap, env, stbl_tp, kw, tpset, None);
        let overs = xar_t18b_cpp_dyn_overrides(oms, cname, tyvar, is_t15, anames, env, stbl_tp, kw, tpset, None);
        concat(tpl_base, "struct ", dname, " {\n", "  virtual ~", dname, "() = default;\n", vdecls, "};\n\n", "template <typename T>\n", "struct ", mname, " final : ", base_inst, " {\n", "  T recv;\n", "  explicit ", mname, "(T r) : recv(std::move(r)) {}\n", overs, "};\n\n", "template <typename T>\n", "[[nodiscard]] inline std::shared_ptr<", base_inst, "> ", mk, "(T x) {\n", "  return std::make_shared<", mname, "<std::decay_t<T>>>(std::move(x));\n", "}\n\n")
    }
}

/// Render pure-virtual method declarations inside C++20 `struct <Trait>Dyn`.
// local
fn xar_t18b_cpp_dyn_vdecls(oms: Val, abmap: Val, env: Val, stbl: Val, kw: Val, tpset: Val, acc: Val) -> String {
    if oms.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let (mraw, params, has_ret, ret0) = xar_trait_method_parts(tail(head(oms)));
        let rest_ps = (if pairp(params) { tail(params) } else { None });
        let pstr = xar_t18b_cpp_dyn_params(rest_ps, abmap, env, stbl, kw, tpset, None);
        let ret = (if al_truthy(&(has_ret)) { xar_t18b_subst_assocs(ret0, abmap) } else { None });
        let rstr = if al_truthy(&(has_ret)) {
            xar_cpp_render_type_tp(ret, kw, env, stbl, tpset)
        } else {
            "AlVal"
        };
        xar_t18b_cpp_dyn_vdecls(tail(oms), abmap, env, stbl, kw, tpset, cons(
            concat("  virtual ", rstr, " ", xar_cpp_sanitize_ident(mraw, kw), "(", pstr, ") const = 0;\n"),
            acc
        ))
    }
}

/// Render override method definitions inside C++20 `struct <Trait>DynModel<T>`.
// local
fn xar_t18b_cpp_dyn_overrides(oms: Val, cname: String, tyvar: String, is_t15: bool, anames: Val, env: Val, stbl: Val, kw: Val, tpset: Val, acc: Val) -> String {
    if oms.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let owner = head(head(oms));
        let mdecl = tail(head(oms));
        let omod = xar_key_mod(owner);
        let q_pfx = (if omod.is_none() { "::" } else { concat(xar_cpp_fmt_mod_path(omod, kw), "::") });
        let (mraw, params, has_ret, ret) = xar_trait_method_parts(mdecl);
        let rest_ps = (if pairp(params) { tail(params) } else { None });
        let m_tpset = xar_t18b_cpp_model_tpset(anames, cname, (if (tyvar == "") { HashMap::new() } else { map_put(HashMap::new(), tyvar, "T") }));
        let m_stbl = xar_stbl_with_tpset(stbl, m_tpset);
        let pstr = xar_t18b_cpp_dyn_params(rest_ps, None, env, m_stbl, kw, m_tpset, None);
        let mnm = xar_cpp_sanitize_ident(mraw, kw);
        let rstr = if al_truthy(&(has_ret)) {
            xar_cpp_render_type_tp(ret, kw, env, m_stbl, m_tpset)
        } else {
            "AlVal"
        };
        let a_exprs = xar_map_list(
            rest_ps,
            (|p| {
                let (ps, _h, _t) = xar_split_typed_item(p);
                concat("std::move(", xar_cpp_sanitize_ident(ps.to_string(), kw), ")")
            })
        );
        let call_args = (if a_exprs.is_none() { "recv" } else { concat("recv, ", string_join(a_exprs, ", ")) });
        let callee = (if al_truthy(&(is_t15)) { concat(cname, "<T>::", mnm) } else { concat(q_pfx, mnm) });
        xar_t18b_cpp_dyn_overrides(tail(oms), cname, tyvar, is_t15, anames, env, stbl, kw, tpset, cons(
            concat("  ", rstr, " ", mnm, "(", pstr, ") const override {\n", "    return ", callee, "(", call_args, ");\n  }\n"),
            acc
        ))
    }
}

/// Build `assoc-low -> typename Trait<T>::Assoc` substitution map for C++20 `DynModel<T>` overrides.
// local
fn xar_t18b_cpp_model_tpset(anames: Val, cname: String, acc: Val) -> Val {
    if anames.is_none() {
        acc
    } else {
        let a = head(anames);
        xar_t18b_cpp_model_tpset(tail(anames), cname, map_put(acc, string_downcase(a.to_string()), concat("typename ", cname, "<T>::", xar_pascal_ident(a.to_string(), HashMap::new()))))
    }
}

/// Format parameter declarations for a C++20 virtual method signature.
// local
fn xar_t18b_cpp_dyn_params(ps: Val, abmap: Val, env: Val, stbl: Val, kw: Val, tpset: Val, acc: Val) -> String {
    if (!pairp(ps)) {
        string_join(reverse(acc), ", ")
    } else {
        let (psym, ht, ty0) = xar_split_typed_item(head(ps));
        let ty = (if (al_truthy(&(ht)) && (!abmap.is_none())) { xar_t18b_subst_assocs(ty0, abmap) } else { ty0 });
        let tstr = (if al_truthy(&(ht)) { xar_cpp_render_type_tp(ty, kw, env, stbl, tpset) } else { "AlVal" });
        xar_t18b_cpp_dyn_params(tail(ps), abmap, env, stbl, kw, tpset, cons(concat(tstr, " ", xar_cpp_sanitize_ident(psym.to_string(), kw)), acc))
    }
}

/// Render `(__xar_t18b_dyn_pack meta expr)` in C++20 as `make_<trait>_dyn(expr)` per Design Section 10.2.
pub fn xar_t18b_cpp_dyn_pack(args: Val, env: Val, stbl: Val) -> String {
    let meta = head(args);
    let tkey = head(meta);
    let kw = xar_env_kw(env);
    let mk = xar_t18b_cpp_make_dyn_name(tkey, env, stbl, kw);
    concat(mk, "(", xar_cpp_render_expr(head(tail(args)), env, stbl), ")")
}

/// Render `(__xar_t18b_dyn_call meta recv args...)` in C++20 as `d->method(args...)`.
pub fn xar_t18b_cpp_dyn_call(args: Val, env: Val, stbl: Val) -> String {
    let meta = head(args);
    let mraw = (nth(2, meta)).to_string();
    let kw = xar_env_kw(env);
    let recv = xar_cpp_wrap_recv(xar_cpp_render_expr(head(tail(args)), env, stbl));
    let vals = xar_cpp_render_expr_list(tail(tail(args)), env, stbl, None);
    concat(recv, "->", xar_cpp_sanitize_ident(mraw, kw), "(", string_join(vals, ", "), ")")
}

/// Return the C++20 element type when every element of a `list`/`vec` literal is a `__xar_t18b_dyn_pack` of the same dyn type.
pub fn xar_t18b_cpp_dyn_list_elem(args: Val, env: Val, stbl: Val) -> Val {
    if (!pairp(args)) {
        None
    } else {
        let t0 = xar_t18b_pack_ret_ty(head(args));
        if ((!t0.is_none()) &&
            al_truthy(&(xar_all_p(
                tail(args),
                (|a| {
                    (xar_t18b_pack_ret_ty(a) == t0)
                })
            )))) {
            xar_t18b_render_dyn_type(t0, "cpp", xar_env_kw(env), env, stbl, None)
        } else {
            None
        }
    }
}

/// Render a dyn-used Swift `protocol` with receiver-less methods (and primary associated types when present).
pub fn xar_t18b_sw_dyn_trait(f: Val, lvl: i64, env: Val, stbl: Val) -> String {
    let (traw, _tyvar) = xar_trait_hdr(f);
    let kw = xar_env_kw(env);
    let pad = xar_sw_indent(lvl);
    let tname = xar_sw_lookup_pascal(traw, env, stbl, kw);
    let sups = xar_map_list(
        xar_trait_super_raws(f),
        (|r| {
            xar_sw_lookup_pascal(r, env, stbl, kw)
        })
    );
    let anames = xar_t15_nat_trait_assoc_names(f);
    let avars = xar_map_list(
        anames,
        (|a| {
            xar_pascal_ident(a.to_string(), kw)
        })
    );
    let tpset = xar_t18b_assoc_tpset(anames, avars, HashMap::new());
    let stbl_tp = xar_stbl_with_tpset(stbl, tpset);
    let at_lines = bytes_concat(
        xar_map_list(
            avars,
            (|v| {
                concat(xar_sw_indent(al_wrap((lvl + 1))), "associatedtype ", v, "\n")
            })
        )
    );
    let ms_code = xar_t18b_sw_dyn_methods(xar_trait_methods(f), al_wrap((lvl + 1)), env, stbl_tp, kw, tpset, None);
    concat(xar_t18b_trait_eff_comment(f, concat(pad, "// ")), pad, "protocol ", tname, (if avars.is_none() { "" } else { concat("<", string_join(avars, ", "), ">") }), (if sups.is_none() { "" } else { concat(": ", string_join(sups, ", ")) }), " {\n", at_lines, ms_code, pad, "}\n\n")
}

/// Render receiver-less Swift protocol method signatures for a dyn-used trait.
// local
fn xar_t18b_sw_dyn_methods(ms: Val, lvl: i64, env: Val, stbl: Val, kw: Val, tpset: Val, acc: Val) -> String {
    if ms.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let (mraw, params, has_ret, ret) = xar_trait_method_parts(head(ms));
        let rest_ps = (if pairp(params) { tail(params) } else { None });
        let (pn, pt, _hr, _pr, _uq, _e2) = xar_sw_bind_params(rest_ps, None, env, stbl);
        let rty = (if al_truthy(&(has_ret)) { xar_sw_render_type_tp(ret, kw, env, stbl, tpset) } else { "Any" });
        xar_t18b_sw_dyn_methods(tail(ms), lvl, env, stbl, kw, tpset, cons(
            concat(xar_sw_indent(lvl), "func ", xar_sw_sanitize_ident(mraw, kw), "(", xar_sw_fmt_fn_params(pn, pt, None, None), ") -> ", rty, "\n"),
            acc
        ))
    }
}

/// Render `(__xar_t18b_dyn_pack meta expr)` in Swift as `(e as any Source)` per Design Section 10.2.
pub fn xar_t18b_sw_dyn_pack(args: Val, env: Val, stbl: Val) -> String {
    let meta = head(args);
    let ret_ty = nth(3, meta);
    let e_str = xar_sw_render_expr(head(tail(args)), env, stbl);
    let dty = xar_t18b_render_dyn_type(ret_ty, "swift", xar_env_kw(env), env, stbl, None);
    concat("(", e_str, " as ", dty, ")")
}

/// Render `(__xar_t18b_dyn_call meta recv args...)` in Swift as `d.method(args...)`.
pub fn xar_t18b_sw_dyn_call(args: Val, env: Val, stbl: Val) -> String {
    let meta = head(args);
    let mraw = (nth(2, meta)).to_string();
    let kw = xar_env_kw(env);
    let recv = xar_sw_render_expr(head(tail(args)), env, stbl);
    let vals = xar_sw_render_expr_list(tail(tail(args)), env, stbl, None);
    concat(recv, ".", xar_sw_sanitize_ident(mraw, kw), "(", string_join(vals, ", "), ")")
}

/// Render a dyn-used Kotlin `interface` with receiver-less methods (and associated type params when present).
pub fn xar_t18b_kt_dyn_trait(f: Val, lvl: i64, env: Val, stbl: Val) -> String {
    let (traw, _tyvar) = xar_trait_hdr(f);
    let kw = xar_env_kw(env);
    let pad = xar_kt_indent(lvl);
    let tname = xar_kt_lookup_pascal(traw, env, stbl, kw);
    let sups = xar_map_list(
        xar_trait_super_raws(f),
        (|r| {
            xar_kt_lookup_pascal(r, env, stbl, kw)
        })
    );
    let anames = xar_t15_nat_trait_assoc_names(f);
    let avars = xar_map_list(
        anames,
        (|a| {
            xar_pascal_ident(a.to_string(), kw)
        })
    );
    let tpset = xar_t18b_assoc_tpset(anames, avars, HashMap::new());
    let stbl_tp = xar_stbl_with_tpset(stbl, tpset);
    let ms_code = xar_t18b_kt_dyn_methods(xar_trait_methods(f), al_wrap((lvl + 1)), env, stbl_tp, kw, tpset, None);
    concat(xar_t18b_trait_eff_comment(f, concat(pad, "// ")), pad, "interface ", tname, (if avars.is_none() { "" } else { concat("<", string_join(avars, ", "), ">") }), (if sups.is_none() { "" } else { concat(" : ", string_join(sups, ", ")) }), " {\n", ms_code, pad, "}\n\n")
}

/// Render receiver-less Kotlin interface method signatures for a dyn-used trait.
// local
fn xar_t18b_kt_dyn_methods(ms: Val, lvl: i64, env: Val, stbl: Val, kw: Val, tpset: Val, acc: Val) -> String {
    if ms.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let (mraw, params, has_ret, ret) = xar_trait_method_parts(head(ms));
        let rest_ps = (if pairp(params) { tail(params) } else { None });
        let (pn, pt, _hr, _pr, _uq, _e2) = xar_kt_bind_params(rest_ps, None, env, stbl);
        let rty = (if al_truthy(&(has_ret)) { xar_kt_render_type_tp(ret, kw, env, stbl, tpset) } else { "Any?" });
        xar_t18b_kt_dyn_methods(tail(ms), lvl, env, stbl, kw, tpset, cons(
            concat(xar_kt_indent(lvl), "fun ", xar_kt_sanitize_ident(mraw, kw), "(", xar_kt_fmt_fn_params(pn, pt, None, None), "): ", rty, "\n"),
            acc
        ))
    }
}

/// Render `(__xar_t18b_dyn_pack meta expr)` in Kotlin as `(e as Source)` per Design Section 10.2.
pub fn xar_t18b_kt_dyn_pack(args: Val, env: Val, stbl: Val) -> String {
    let meta = head(args);
    let ret_ty = nth(3, meta);
    let e_str = xar_kt_render_expr(head(tail(args)), env, stbl);
    let dty = xar_t18b_render_dyn_type(ret_ty, "kotlin", xar_env_kw(env), env, stbl, None);
    concat("(", e_str, " as ", dty, ")")
}

/// Render `(__xar_t18b_dyn_call meta recv args...)` in Kotlin as `d.method(args...)`.
pub fn xar_t18b_kt_dyn_call(args: Val, env: Val, stbl: Val) -> String {
    let meta = head(args);
    let mraw = (nth(2, meta)).to_string();
    let kw = xar_env_kw(env);
    let recv = xar_kt_render_expr(head(tail(args)), env, stbl);
    let vals = xar_kt_render_expr_list(tail(tail(args)), env, stbl, None);
    concat(recv, ".", xar_kt_sanitize_ident(mraw, kw), "(", string_join(vals, ", "), ")")
}

/// Render each method of a Kotlin dyn-used T15 witness object/class without `override`.
// local
fn xar_t18b_kt_dyn_impl_methods(ds: Val, lvl: i64, env: Val, stbl: Val, acc: Val) -> String {
    if (!pairp(ds)) {
        xar_t15_sk_trim_trail_nl(bytes_concat(reverse(acc)))
    } else {
        xar_t18b_kt_dyn_impl_methods(tail(ds), lvl, env, stbl, cons(xar_kt_render_defun_env(head(ds), "pub", lvl, env, stbl), acc))
    }
}

/// Render a T15 `(impl ...)` for a dyn-used trait (such as `Seq` with `(:type Elem)`) as a plain Kotlin witness
/// `object`/`class` so it does not clash with the receiver-less `interface Seq<Elem>` dyn surface.
pub fn xar_t18b_kt_dyn_t15_impl(f: Val, lvl: i64, env: Val, stbl: Val) -> String {
    let kw = xar_env_kw(env);
    let pad = xar_kt_indent(lvl);
    let trait_sym = xar_t15_impl_trait(f);
    let impl_tys = xar_t15_impl_types(f);
    let cons_list = xar_impl_cons(f);
    let is_param = pairp(cons_list);
    let wname = xar_t15_kt_witness_name(trait_sym, impl_tys, true, None, env, stbl);
    let raw_tps = if al_truthy(&(is_param)) {
        xar_tparam_strs(xar_map_list(cons_list, xar_t15_sk_cons_sym), None)
    } else {
        None
    };
    let (tvars, impl_tp) = xar_disambig_tparams(raw_tps, kw, true);
    let stbl_im = xar_stbl_with_tpset(stbl, impl_tp);
    let tdecl = (if tvars.is_none() { "" } else { concat("<", string_join(tvars, ", "), ">") });
    let rcmt = if al_truthy(&(is_param)) {
        xar_t15_sk_requires_cmt(cons_list, (if impl_tp.is_none() { HashMap::new() } else { impl_tp }), pad)
    } else {
        ""
    };
    let kw_decl = (if al_truthy(&(is_param)) { "class " } else { "object " });
    concat(rcmt, pad, kw_decl, wname, tdecl, " {\n", xar_t18b_kt_dyn_impl_methods(xar_impl_members(f), al_wrap((lvl + 1)), env, stbl_im, None), pad, "}\n\n")
}

