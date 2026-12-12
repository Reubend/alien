// [Alien pure view (rust) | 4 fns, 0 structs | 0 effectful]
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
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Verifies ret operand count and types against the function's return signature (honoring var-results).
pub fn xa_air_v_check_ret_types(targs: Val, rets: Val, var_results: Val, idx: Val, fn_name: Val, blk_name: Val, src: Val, valtbl: Val, errs: Val) -> Val {
    if (targs.is_none() && (al_truthy(&(var_results)) || rets.is_none())) {
        errs
    } else if (targs.is_none() || rets.is_none()) {
        xa_air_v_push_err(
            errs,
            fn_name,
            blk_name,
            src,
            "Return operand count does not match function signature"
        )
    } else {
        let aty = xa_air_v_op_type(head(targs), valtbl);
        let rty = head(rets);
        let e1 = if (aty.is_none() ||
                rty.is_none() ||
                (!al_truthy(&(xa_air_type_valid_p(rty)))) ||
                al_truthy(&(xa_air_type_eq_p(aty, rty)))) {
            if (aty.is_none() && (!(al_eq(xa_air_v_op_tag(head(targs)), sym("var"))))) {
                xa_air_v_push_err(
                    errs,
                    fn_name,
                    blk_name,
                    src,
                    xa_cat4("Invalid ret operand #", idx.to_string(), " for expected type ", format_sexp(rty))
                )
            } else {
                errs
            }
        } else {
            xa_air_v_push_err(
                errs,
                fn_name,
                blk_name,
                src,
                xa_cat4(
                    "Return type mismatch at #",
                    idx.to_string(),
                    ": expected ",
                    xa_cat3(format_sexp(rty), ", got ", format_sexp(aty))
                )
            )
        };
        xa_air_v_check_ret_types(tail(targs), tail(rets), var_results, al_wrap((idx + 1)), fn_name, blk_name, src, valtbl, e1)
    }
}

/// Normalize a trap terminator kind operand exactly as every accepted spelling reads (`imm-kind`, `imm-sym`,
/// `imm-str`, or a bare string/symbol), returning the kind string or nil.
pub fn xa_air_v_trap_kind_norm(a0: Val) -> Val {
    let tag = xa_air_v_op_tag(a0);
    if (al_eq(tag, sym("imm-kind")) || al_eq(tag, sym("imm-sym")) || al_eq(tag, sym("imm-str"))) {
        xa_air_v_op_arg1(a0).to_string()
    } else if (stringp(a0) || symbolp(a0)) {
        a0.to_string()
    } else {
        None
    }
}

/// Verifies that a trap terminator supplies a recognized AIR runtime trap kind. The internal leaf-clone bailout kind
/// `"leaf_bail"` (normalized over every accepted spelling) is accepted ONLY when `allow-leaf-bail-p` is `t` (the
/// unprivileged leaf-clone entry `xa-air-v-verify-fn-opts2`), and then only with zero extra operands.
pub fn xa_air_v_check_trap_term(targs: Val, fn_name: Val, blk_name: Val, src: Val, allow_leaf_bail_p: Val, errs: Val) -> Val {
    if targs.is_none() {
        xa_air_v_push_err(errs, fn_name, blk_name, src, "trap terminator missing kind operand")
    } else {
        let a0 = head(targs);
        let k = xa_air_v_trap_kind_norm(a0);
        if ((k == "leaf_bail") && (!al_truthy(&(allow_leaf_bail_p)))) {
            xa_air_v_push_err(
                errs,
                fn_name,
                blk_name,
                src,
                "Trap kind leaf_bail is reserved for verified leaf clones"
            )
        } else if (k == "leaf_bail") {
            if tail(targs).is_none() {
                errs
            } else {
                xa_air_v_push_err(errs, fn_name, blk_name, src, "Trap kind leaf_bail takes no extra operands")
            }
        } else if (k.is_none() || xa_air_trap_valid_p(k).is_none()) {
            xa_air_v_push_err(errs, fn_name, blk_name, src, concat("Invalid trap kind ", format_sexp(a0)))
        } else {
            errs
        }
    }
}

/// Verifies that a switch terminator has unique arm keys and ends with a default blk-ref.
pub fn xa_air_v_check_switch_arms(rest: Val, seen_keys: Val, fn_name: Val, blk_name: Val, src: Val, errs: Val) -> Val {
    if rest.is_none() {
        xa_air_v_push_err(errs, fn_name, blk_name, src, "switch missing default blk-ref")
    } else if tail(rest).is_none() {
        if al_eq(xa_air_v_op_tag(head(rest)), sym("blk-ref")) {
            errs
        } else {
            xa_air_v_push_err(errs, fn_name, blk_name, src, "switch final arg must be default blk-ref")
        }
    } else {
        let a = head(rest);
        if (!(al_eq(xa_air_v_op_tag(a), sym("sw-arm")))) {
            xa_air_v_push_err(errs, fn_name, blk_name, src, "switch arm must be sw-arm")
        } else {
            let k = xa_air_v_op_arg1(a);
            if al_truthy(&(xa_sb_has_p(k, seen_keys))) {
                xa_air_v_check_switch_arms(tail(rest), seen_keys, fn_name, blk_name, src, xa_air_v_push_err(errs, fn_name, blk_name, src, concat("Duplicate switch arm key ", format_sexp(k))))
            } else {
                xa_air_v_check_switch_arms(tail(rest), xa_sb_put(k, true, seen_keys), fn_name, blk_name, src, errs)
            }
        }
    }
}

