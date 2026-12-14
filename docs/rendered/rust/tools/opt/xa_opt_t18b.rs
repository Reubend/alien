// [Alien pure view (rust) | 17 fns, 0 structs | 0 effectful]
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

/// Classify effect arguments without mistaking !vec-style target types for effects.
pub fn xao_t18b_eff_token_p(x: Val) -> bool {
    if (symbolp(x) && (string_downcase(x.to_string()) == "!pure")) {
        true
    } else {
        al_or(xao_valid_cap_sym_p(x), || xao_eparam_sym_p(x))
    }
}

/// Recognize a non-empty grouped effect specification without treating a type application as an effect.
pub fn xao_t18b_eff_arg_p(x: Val) -> bool {
    al_or(
        xao_t18b_eff_token_p(x),
        || (if pairp(x) { xao_proper_list_all_p(x, xao_t18b_eff_token_p) } else { None })
    )
}

/// Check a trailing effect argument list once type positions have ended.
pub fn xao_t18b_eff_tail_p(xs: Val) -> bool {
    if xs.is_none() {
        true
    } else if (!pairp(xs)) {
        None
    } else if (head(xs).is_none() || al_truthy(&(xao_t18b_eff_arg_p(head(xs))))) {
        xao_t18b_eff_tail_p(tail(xs))
    } else {
        None
    }
}

/// Check the type sequence and optional effect tail of a trait constraint or impl application.
pub fn xao_t18b_trait_args_ok_p(xs: Val, valid_type: Val, have_type: bool) -> bool {
    if xs.is_none() {
        have_type
    } else if (!pairp(xs)) {
        None
    } else if (head(xs).is_none() || al_truthy(&(xao_t18b_eff_arg_p(head(xs))))) {
        (if al_truthy(&(have_type)) { xao_t18b_eff_tail_p(xs) } else { None })
    } else if al_truthy(&(valid_type(head(xs)))) {
        xao_t18b_trait_args_ok_p(tail(xs), valid_type, true)
    } else {
        None
    }
}

/// Check trait header entries without widening associated-type bounds to accept effect parameters.
pub fn xao_t18b_trait_params_ok_p(xs: Val, seen: XaoStrSet, have_type: bool) -> bool {
    if xs.is_none() {
        have_type
    } else if (!pairp(xs)) {
        None
    } else {
        let x = head(xs);
        let is_type = xao_t15_tvar_p(x);
        let name = (if symbolp(x) { string_downcase(x.to_string()) } else { "" });
        if al_truthy(&((if al_truthy(&(is_type)) { is_type } else { xao_eparam_sym_p(x) }))) {
            if (!(name == "!unique")) {
                if (!seen.contains_key(name)) {
                    xao_t18b_trait_params_ok_p(tail(xs), map_put(seen, name, true), (if al_truthy(&(have_type)) { have_type } else { is_type }))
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

/// Record whether any top-level trait header entries represent an effect parameter or binding.
pub fn xao_t18b_has_effect_p(xs: Val) -> bool {
    if pairp(xs) {
        if head(xs).is_none() {
            true
        } else {
            al_or(xao_t18b_eff_arg_p(head(xs)), || xao_t18b_has_effect_p(tail(xs)))
        }
    } else {
        None
    }
}

/// Put effect-trait metadata beside operator-shadow information, under a non-user type name.
// local
fn xao_t18b_trait_key(name: Val) -> Symbol {
    let low = string_downcase(name.to_string());
    let base = xao_t15_name_tail(low, 0, 0);
    string_to_symbol(concat((&low[0..al_wrap((low.len() - base.len()))] /* approximate: byte-string sub, panics off a UTF-8 boundary */), " xao:effect-trait:", base))
}

/// Track local effect traits so impls that omit their pure bindings also pass through untouched.
pub fn xao_t18b_shadow_trait(f: Val, acc: XaoUniqShadowSet) -> XaoUniqShadowSet {
    let hdr = head(tail(f));
    if (pairp(hdr) && al_truthy(&(xao_t18b_has_effect_p(tail(hdr))))) {
        map_put(acc, xao_t18b_trait_key(head(hdr)), sym("type"))
    } else {
        acc
    }
}

/// Preserve effect-aware impls as source forms without changing the existing optimizer for T15 impl members.
pub fn xao_t18b_preserve_impl_p(f: Val, shadow: XaoShadowSet) -> bool {
    if pairp(f) {
        if al_eq(head(f), sym("impl")) {
            if pairp(tail(f)) {
                {
                    let parameterized = xao_t15_pimpl_shape_p(f);
                    let hdr = (if al_truthy(&(parameterized)) { nth(2, f) } else { head(tail(f)) });
                    if pairp(hdr) {
                        if shadow.contains_key(xao_t18b_trait_key(head(hdr))) {
                            true
                        } else {
                            al_or(
                                xao_t18b_has_effect_p(tail(hdr)),
                                || if al_truthy(&(parameterized)) {
                                    al_or(
                                        xao_t18b_has_effect_p(xao_t15_hdr_pre(head(tail(f)))),
                                        || xao_t18b_effect_constraints_p(xao_t15_hdr_where(head(tail(f))))
                                    )
                                } else {
                                    None
                                }
                            )
                        }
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
}

/// Detect effect arguments supplied only in a parameterized impl's constraints.
// local
fn xao_t18b_effect_constraints_p(cs: Val) -> bool {
    if pairp(cs) {
        al_or(
            if pairp(head(cs)) {
                if (!(al_eq(head(head(cs)), sym("=")))) {
                    xao_t18b_has_effect_p(tail(head(cs)))
                } else {
                    None
                }
            } else {
                None
            },
            || xao_t18b_effect_constraints_p(tail(cs))
        )
    } else {
        None
    }
}

/// Validate a dyn associated binding and return its type payload for ordinary type validation.
// local
fn xao_t18b_dyn_assoc_p(x: Val) -> bool {
    if al_truthy(&(xao_list_len_eq(x, 3))) {
        if al_eq(head(x), sym("=")) {
            if al_truthy(&(xao_list_len_eq(head(tail(x)), 1))) {
                xao_t15_chead_p(head(head(tail(x))))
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

/// Collect associated types from a dyn spec, rejecting misplaced effects and malformed bindings.
// local
fn xao_t18b_dyn_payload(xs: Val, assoc_seen: bool, acc: Vec<Val>) -> Val {
    if xs.is_none() {
        acc
    } else if (!pairp(xs)) {
        sym("bad")
    } else if al_truthy(&(xao_t18b_dyn_assoc_p(head(xs)))) {
        xao_t18b_dyn_payload(tail(xs), true, cons(nth(2, head(xs)), acc))
    } else if ((!al_truthy(&(assoc_seen))) &&
        (head(xs).is_none() || al_truthy(&(xao_t18b_eff_arg_p(head(xs)))))) {
        xao_t18b_dyn_payload(tail(xs), None, acc)
    } else {
        sym("bad")
    }
}

/// Validate a dyn type while keeping trait names and erased effects out of ordinary type argument traversal.
pub fn xao_t18b_dyn_types(args: Val) -> Val {
    if (!(al_truthy(&(xao_list_len_eq(args, 1))))) {
        sym("bad")
    } else {
        let spec = head(args);
        if al_truthy(&(xao_t15_chead_p(spec))) {
            None
        } else if (pairp(spec) && al_truthy(&(xao_t15_chead_p(head(spec))))) {
            xao_t18b_dyn_payload(tail(spec), None, None)
        } else {
            sym("bad")
        }
    }
}

/// Depth-bounded literal-get rewrite on the value operand of pack-dyn without traversing the static trait spec.
pub fn xao_t18b_litget_pack_d(e: Val, shadow: Val, int_vars: Val, impure_fns: Val, depth: i64) -> Val {
    if al_truthy(&(xao_list_len_eq(e, 3))) {
        let out = xao_t15_lg_expr_d(nth(2, e), shadow, int_vars, impure_fns, depth);
        if (tail(out) == 0) {
            cons(e, 0)
        } else {
            cons(vec![sym("pack-dyn"), head(tail(e)), head(out)], tail(out))
        }
    } else {
        cons(e, 0)
    }
}

/// Rewrite literal map accesses in the receiver without traversing the static trait specification.
pub fn xao_t18b_litget_pack(e: Val, shadow: Val, int_vars: Val, impure_fns: Val) -> Val {
    xao_t18b_litget_pack_d(e, shadow, int_vars, impure_fns, 0)
}

/// Depth-bounded rewrite of only the value operand of pack-dyn: its trait spec is data, not an e-graph law node.
pub fn xao_t18b_opt_pack_d(expr: Val, laws: Val, max_iters: Val, node_cap: Val, impure_fns: Val, shadow: Val, int_vars: Val, has_setq: Val, epset: Val, depth: i64) -> Val {
    if al_truthy(&(xao_list_len_eq(expr, 3))) {
        let (value, _steps, ok, changed, _cert) = xao_optimize_expr_rec_d(
    nth(2, expr),
    laws,
    max_iters,
    node_cap,
    impure_fns,
    shadow,
    int_vars,
    has_setq,
    epset,
    depth
);
        ((if al_truthy(&(changed)) { vec![sym("pack-dyn"), head(tail(expr)), value] } else { expr }), None, ok, changed, None)
    } else {
        (expr, None, true, None, None)
    }
}

/// Rewrite only the value operand of pack-dyn: its trait spec is data, and the pack is not an e-graph law node.
pub fn xao_t18b_opt_pack(expr: Val, laws: Val, max_iters: Val, node_cap: Val, impure_fns: Val, shadow: Val, int_vars: Val, has_setq: Val, epset: Val) -> Val {
    xao_t18b_opt_pack_d(expr, laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, 0)
}

