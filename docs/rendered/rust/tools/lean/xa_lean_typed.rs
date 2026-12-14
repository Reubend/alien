// [Alien pure view (rust) | 150 fns, 0 structs | 0 effectful]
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

/// Refines integer intervals, vector minimum/exact lengths, and `<`/`<=`/`=` vector relations from a comparison branch.
pub fn xal_vt_add_cmp_bounds(hd: Val, a: Val, b: Val, is_fx: Val, vt: Val) -> Val {
    let al = xal_vec_len_expr_sym(a, vt);
    let bl = xal_vec_len_expr_sym(b, vt);
    let ba = xal_expr_ibound(a, vt);
    let bb = xal_expr_ibound(b, vt);
    let blo = (if al_truthy(&(xal_safe_bound_for_cmp(head(bb), is_fx))) { head(bb) } else { None });
    let bhi = (if al_truthy(&(xal_safe_bound_for_cmp(tail(bb), is_fx))) { tail(bb) } else { None });
    let alo = (if al_truthy(&(xal_safe_bound_for_cmp(head(ba), is_fx))) { head(ba) } else { None });
    let ahi = (if al_truthy(&(xal_safe_bound_for_cmp(tail(ba), is_fx))) { tail(ba) } else { None });
    if (al_eq(hd, sym(">=")) || al_eq(hd, sym("fx>="))) {
        let vt1 = (if (symbolp(a) && (!blo.is_none())) { xal_vt_refine_ibound(vt, a, blo, None) } else { vt });
        let vt2 = (if (symbolp(b) && (!ahi.is_none())) { xal_vt_refine_ibound(vt1, b, None, ahi) } else { vt1 });
        let vt3 = if ((!al.is_none()) && (!blo.is_none()) && (blo >= 1)) {
            xal_vt_mark_vlen_min(vt2, al, blo)
        } else {
            vt2
        };
        let vt4 = (if ((!al.is_none()) && symbolp(b)) { xal_vt_mark_le_vlen(vt3, b, al) } else { vt3 });
        if (symbolp(a) && symbolp(b)) {
            xal_vt_mark_le_vlen(vt4, b, a)
        } else {
            vt4
        }
    } else if (al_eq(hd, sym(">")) || al_eq(hd, sym("fx>"))) {
        let vt1 = if (symbolp(a) && (!blo.is_none())) {
            xal_vt_refine_ibound(vt, a, (blo + 1), None)
        } else {
            vt
        };
        let vt2 = if (symbolp(b) && (!ahi.is_none())) {
            xal_vt_refine_ibound(vt1, b, None, (ahi - 1))
        } else {
            vt1
        };
        let vt3 = if ((!al.is_none()) && symbolp(b)) {
            xal_vt_mark_le_vlen(xal_vt_mark_lt_vlen(vt2, b, al), b, al)
        } else {
            vt2
        };
        let vt4 = if (symbolp(a) && symbolp(b)) {
            xal_vt_mark_le_vlen(xal_vt_mark_lt_vlen(vt3, b, a), b, a)
        } else {
            vt3
        };
        if ((!al.is_none()) && (!blo.is_none()) && (blo >= 0)) {
            xal_vt_mark_vlen_min(vt4, al, (blo + 1))
        } else {
            vt4
        }
    } else if (al_eq(hd, sym("<=")) || al_eq(hd, sym("fx<="))) {
        xal_vt_add_cmp_bounds((if al_truthy(&(is_fx)) { sym("fx>=") } else { sym(">=") }), b, a, is_fx, vt)
    } else if (al_eq(hd, sym("<")) || al_eq(hd, sym("fx<"))) {
        xal_vt_add_cmp_bounds((if al_truthy(&(is_fx)) { sym("fx>") } else { sym(">") }), b, a, is_fx, vt)
    } else if (al_eq(hd, sym("=")) || al_eq(hd, sym("fx="))) {
        let vt1 = xal_vt_add_cmp_bounds((if al_truthy(&(is_fx)) { sym("fx>=") } else { sym(">=") }), a, b, is_fx, vt);
        let vt2 = xal_vt_add_cmp_bounds((if al_truthy(&(is_fx)) { sym("fx>=") } else { sym(">=") }), b, a, is_fx, vt1);
        let vt3 = (if ((!al.is_none()) && (!bl.is_none())) { xal_vt_mark_eq_vlen(vt2, al, bl) } else { vt2 });
        let vt4 = (if ((!al.is_none()) && symbolp(b)) { xal_vt_mark_vlen_sym(vt3, al, b) } else { vt3 });
        let vt5 = (if ((!bl.is_none()) && symbolp(a)) { xal_vt_mark_vlen_sym(vt4, bl, a) } else { vt4 });
        let vt6 = if ((!al.is_none()) && (!blo.is_none()) && (!bhi.is_none()) && (blo == bhi) && (blo >= 0)) {
            xal_vt_mark_vlen_exact(vt5, al, blo)
        } else {
            vt5
        };
        if ((!bl.is_none()) && (!alo.is_none()) && (!ahi.is_none()) && (alo == ahi) && (alo >= 0)) {
            xal_vt_mark_vlen_exact(vt6, bl, alo)
        } else {
            vt6
        }
    } else {
        vt
    }
}

/// Retrieves the set of typed functions whose declared return type is `i64`, from `vt`.
pub fn xal_vt_get_fix61_fns(vt: HashMap<Val, Val>) -> HashMap<Val, Val> {
    al_map_get_or(vt, 15, HashMap::new())
}

/// A call to such a function is a valid `fx*` operand for exactly the reason a declared `i64` parameter is: the
/// runtime guards a typed `i64` return into the 61-bit fixnum range (an out-of-range result raises
/// "i64 overflow" instead of returning), so the call either fails or yields a fixnum.
pub fn xal_vt_is_fix61_call_p(vt: HashMap<Val, Val>, hd: Val) -> bool {
    (symbolp(hd) && xal_vt_get_fix61_fns(vt).contains_key(hd))
}

/// Checks that every operand in an argument list is statically proven to stay within the 61-bit fixnum range.
pub fn xal_fix61_expr_list_p(args: Val, vt: Val) -> Val {
    if args.is_none() {
        true
    } else if al_truthy(&(xal_fix61_expr_p(head(args), vt))) {
        xal_fix61_expr_list_p(tail(args), vt)
    } else {
        None
    }
}

/// Checks whether an expression is guaranteed to produce a 61-bit signed fixnum (preventing runtime trap mismatch).
pub fn xal_fix61_expr_p(expr: Val, vt: Val) -> Val {
    if numberp(expr) {
        xal_safe_const_for_cmp(expr, true)
    } else if symbolp(expr) {
        xal_vt_is_fix_p(vt, expr)
    } else if (pairp(expr) && al_truthy(&(xal_proper_list_p(expr))) && symbolp(head(expr))) {
        let hd = head(expr);
        let args = tail(expr);
        if (!xal_fx_bin_int_fn(hd).is_none()) {
            xal_fix61_expr_list_p(args, vt)
        } else if (al_eq(hd, sym("if")) && (xal_proper_list_len(args) == 3)) {
            if al_truthy(&(xal_fix61_expr_p(nth(1, args), vt))) {
                xal_fix61_expr_p(nth(2, args), vt)
            } else {
                None
            }
        } else if al_truthy(&(xal_vt_is_fix61_call_p(vt, hd))) {
            true
        } else {
            None
        }
    } else {
        None
    }
}

/// Applies De Morgan's law on `(not (or a b ...))` to record negated refinement facts for every disjunct.
pub fn xal_vt_add_nz_from_not_or(args: Val, vt: Val) -> Val {
    if args.is_none() {
        vt
    } else {
        xal_vt_add_nz_from_not_or(tail(args), xal_vt_add_nz_from_pred(vec![sym("not"), head(args)], vt))
    }
}

/// Folds a conjunction of predicate expressions into `vt` to refine nonzero, interval, and vector-length facts.
pub fn xal_vt_add_nz_from_preds(preds: Val, vt: Val) -> Val {
    if preds.is_none() {
        vt
    } else {
        xal_vt_add_nz_from_preds(tail(preds), xal_vt_add_nz_from_pred(head(preds), vt))
    }
}

/// Extracts nonzero-divisor and comparison-bound refinements from a branch condition or `requires` predicate.
pub fn xal_vt_add_nz_from_pred(pred: Val, vt: Val) -> Val {
    if (!(pairp(pred) && al_truthy(&(xal_proper_list_p(pred))) && symbolp(head(pred)))) {
        vt
    } else {
        let hd = head(pred);
        let args = tail(pred);
        let len_2 = xal_proper_list_len(args);
        if al_eq(hd, sym("and")) {
            xal_vt_add_nz_from_preds(args, vt)
        } else if (al_eq(hd, sym("not")) && (len_2 == 1)) {
            let inner = head(args);
            if (!(pairp(inner) && al_truthy(&(xal_proper_list_p(inner))) && symbolp(head(inner)))) {
                vt
            } else {
                let ihd = head(inner);
                let iargs = tail(inner);
                let ilen = xal_proper_list_len(tail(inner));
                if (al_eq(ihd, sym("not")) && (ilen == 1)) {
                    xal_vt_add_nz_from_pred(head(iargs), vt)
                } else if (al_eq(ihd, sym("null")) && (ilen == 1) && symbolp(head(iargs))) {
                    xal_t18_vt_mark_nonnull(vt, head(iargs))
                } else if al_eq(ihd, sym("or")) {
                    xal_vt_add_nz_from_not_or(iargs, vt)
                } else if ((al_eq(ihd, sym("eq")) || al_eq(ihd, sym("equal"))) && (ilen == 2)) {
                    xal_t12_vt_narrow_sym_eq(nth(0, iargs), nth(1, iargs), None, vt)
                } else if ((al_eq(ihd, sym("=")) || al_eq(ihd, sym("fx="))) && (ilen == 2)) {
                    let a = nth(0, iargs);
                    let b = nth(1, iargs);
                    let is_fx = al_eq(ihd, sym("fx="));
                    if (symbolp(a) && al_truthy(&(xal_zero_lit_p(b, is_fx)))) {
                        xal_vt_mark_nz(vt, a, is_fx)
                    } else if (symbolp(b) && al_truthy(&(xal_zero_lit_p(a, is_fx)))) {
                        xal_vt_mark_nz(vt, b, is_fx)
                    } else {
                        vt
                    }
                } else if (al_eq(ihd, sym("<=")) && (ilen == 2)) {
                    xal_vt_add_nz_from_pred(vec![sym(">"), nth(0, iargs), nth(1, iargs)], vt)
                } else if (al_eq(ihd, sym("fx<=")) && (ilen == 2)) {
                    xal_vt_add_nz_from_pred(vec![sym("fx>"), nth(0, iargs), nth(1, iargs)], vt)
                } else if (al_eq(ihd, sym(">=")) && (ilen == 2)) {
                    xal_vt_add_nz_from_pred(vec![sym("<"), nth(0, iargs), nth(1, iargs)], vt)
                } else if (al_eq(ihd, sym("fx>=")) && (ilen == 2)) {
                    xal_vt_add_nz_from_pred(vec![sym("fx<"), nth(0, iargs), nth(1, iargs)], vt)
                } else if (al_eq(ihd, sym("<")) && (ilen == 2)) {
                    xal_vt_add_nz_from_pred(vec![sym(">="), nth(0, iargs), nth(1, iargs)], vt)
                } else if (al_eq(ihd, sym("fx<")) && (ilen == 2)) {
                    xal_vt_add_nz_from_pred(vec![sym("fx>="), nth(0, iargs), nth(1, iargs)], vt)
                } else if (al_eq(ihd, sym(">")) && (ilen == 2)) {
                    xal_vt_add_nz_from_pred(vec![sym("<="), nth(0, iargs), nth(1, iargs)], vt)
                } else if (al_eq(ihd, sym("fx>")) && (ilen == 2)) {
                    xal_vt_add_nz_from_pred(vec![sym("fx<="), nth(0, iargs), nth(1, iargs)], vt)
                } else {
                    vt
                }
            }
        } else if (len_2 == 2) {
            let a = nth(0, args);
            let b = nth(1, args);
            let is_fx = xal_fx_cmp_op_p(hd);
            let vt1 = (if (al_eq(hd, sym(">")) || al_eq(hd, sym("fx>"))) { (if (symbolp(a) && al_truthy(&(xal_safe_const_for_cmp(b, is_fx))) && (b >= 0)) { xal_vt_mark_nz(vt, a, is_fx) } else { (if (symbolp(b) && al_truthy(&(xal_safe_const_for_cmp(a, is_fx))) && (a <= 0)) { xal_vt_mark_nz(vt, b, is_fx) } else { vt }) }) } else { (if (al_eq(hd, sym("<")) || al_eq(hd, sym("fx<"))) { (if (symbolp(a) && al_truthy(&(xal_safe_const_for_cmp(b, is_fx))) && (b <= 0)) { xal_vt_mark_nz(vt, a, is_fx) } else { (if (symbolp(b) && al_truthy(&(xal_safe_const_for_cmp(a, is_fx))) && (a >= 0)) { xal_vt_mark_nz(vt, b, is_fx) } else { vt }) }) } else { (if (al_eq(hd, sym(">=")) || al_eq(hd, sym("fx>="))) { (if (symbolp(a) && al_truthy(&(xal_safe_const_for_cmp(b, is_fx))) && (b >= 1)) { xal_vt_mark_nz(vt, a, is_fx) } else { (if (symbolp(b) && al_truthy(&(xal_safe_const_for_cmp(a, is_fx))) && (a <= -1)) { xal_vt_mark_nz(vt, b, is_fx) } else { vt }) }) } else { (if (al_eq(hd, sym("<=")) || al_eq(hd, sym("fx<="))) { (if (symbolp(a) && al_truthy(&(xal_safe_const_for_cmp(b, is_fx))) && (b <= -1)) { xal_vt_mark_nz(vt, a, is_fx) } else { (if (symbolp(b) && al_truthy(&(xal_safe_const_for_cmp(a, is_fx))) && (a >= 1)) { xal_vt_mark_nz(vt, b, is_fx) } else { vt }) }) } else { (if (al_eq(hd, sym("=")) || al_eq(hd, sym("fx="))) { (if (symbolp(a) && al_truthy(&(xal_nonzero_lit_p(b, is_fx)))) { xal_vt_mark_nz(vt, a, is_fx) } else { (if (symbolp(b) && al_truthy(&(xal_nonzero_lit_p(a, is_fx)))) { xal_vt_mark_nz(vt, b, is_fx) } else { vt }) }) } else { (if (al_eq(hd, sym("eq")) || al_eq(hd, sym("equal"))) { xal_t12_vt_narrow_sym_eq(a, b, true, vt) } else { (if (al_eq(hd, sym("has")) || al_eq(hd, sym("map-has"))) { xal_t18_vt_mark_has(vt, a, b) } else { vt }) }) }) }) }) }) });
            xal_vt_add_cmp_bounds(hd, a, b, is_fx, vt1)
        } else {
            vt
        }
    }
}

/// Verifies that a division/modulo divisor is statically known nonzero (unbounded or mod-2^61 for fixnum ops).
pub fn xal_div_divisor_safe_p(dexpr: Val, vt: Val, is_fx: Val) -> Val {
    if numberp(dexpr) {
        xal_nonzero_lit_p(dexpr, is_fx)
    } else if symbolp(dexpr) {
        xal_vt_is_nz_p(vt, dexpr, is_fx)
    } else {
        None
    }
}

/// Checks that a `*-vec-make` length argument is statically proven to lie in `[0, maxcap]`.
pub fn xal_vec_len_arg_safe_p(nexpr: Val, maxcap: Val, vt: Val) -> Val {
    let b = xal_expr_ibound(nexpr, vt);
    ((!head(b).is_none()) && ((head(b) >= 0) && ((!tail(b).is_none()) && (tail(b) <= maxcap))))
}

/// Proves a packed lane is either a fixnum or an integer within the full signed 64-bit range.
pub fn xal_i64_val_safe_p(vexpr: Val, vt: Val) -> Val {
    al_or(
        xal_fix61_expr_p(vexpr, vt),
        || {
            let b = xal_expr_ibound(vexpr, vt);
            (
                (!head(b).is_none()) &&
                ((head(b) >= xal_i64_min_val()) && ((!tail(b).is_none()) && (tail(b) <= xal_i64_max_val())))
            )
        }
    )
}

/// Verifies that an integer expression's interval fits inside signed 32-bit `[-2^31, 2^31-1]` without wrapping mismatch.
pub fn xal_i32_val_safe_p(vexpr: Val, vt: Val) -> Val {
    let b = xal_expr_ibound(vexpr, vt);
    (
        (!head(b).is_none()) &&
        ((head(b) >= xal_i32_min_val()) && ((!tail(b).is_none()) && (tail(b) <= xal_i32_max_val())))
    )
}

/// Verifies that an integer expression's interval fits inside unsigned byte range `[0, 255]`.
pub fn xal_u8_val_safe_p(vexpr: Val, vt: Val) -> Val {
    let b = xal_expr_ibound(vexpr, vt);
    ((!head(b).is_none()) && ((head(b) >= 0) && ((!tail(b).is_none()) && (tail(b) <= 255))))
}

/// Verifies that every operand of an arithmetic expression can safely convert to a runtime float value.
pub fn xal_f32_args_safe_p(args: Val, vt: Val) -> Val {
    if args.is_none() {
        true
    } else if al_truthy(&(xal_f32_val_safe_p(head(args), vt))) {
        xal_f32_args_safe_p(tail(args), vt)
    } else {
        None
    }
}

/// Checks that an expression is statically known numeric and trap-free so f32 conversion matches the Lean model.
pub fn xal_f32_val_safe_p(vexpr: Val, vt: Val) -> Val {
    if numberp(vexpr) {
        true
    } else if symbolp(vexpr) {
        let k = vt.get(vexpr);
        if al_eq(k, sym("float")) {
            true
        } else {
            if (al_eq(k, sym("int")) && (!(al_truthy(&(xal_vt_is_exact_int_p(vt, vexpr)))))) {
                true
            } else {
                al_or(
                    xal_vt_is_fix_p(vt, vexpr),
                    || (
                        (!((head(xal_vt_get_ibound(vt, vexpr))).is_none())) ||
                        (!((tail(xal_vt_get_ibound(vt, vexpr))).is_none()))
                    )
                )
            }
        }
    } else if (pairp(vexpr) && al_truthy(&(xal_proper_list_p(vexpr))) && symbolp(head(vexpr))) {
        let hd = head(vexpr);
        let args = tail(vexpr);
        let alen = xal_proper_list_len(args);
        if (al_eq(hd, sym("+")) || al_eq(hd, sym("*"))) {
            xal_f32_args_safe_p(args, vt)
        } else if al_eq(hd, sym("-")) {
            (if (alen >= 1) { xal_f32_args_safe_p(args, vt) } else { None })
        } else if (al_eq(hd, sym("/")) || al_eq(hd, sym("mod"))) {
            if (alen == 2) {
                if al_truthy(&(xal_f32_val_safe_p(nth(0, args), vt))) {
                    if al_truthy(&(xal_f32_val_safe_p(nth(1, args), vt))) {
                        xal_div_divisor_safe_p(nth(1, args), vt, None)
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else if (al_eq(hd, sym("f32-vec-ref")) ||
            al_eq(hd, sym("i32-vec-ref")) ||
            al_eq(hd, sym("u8-vec-ref")) ||
            al_eq(hd, sym("i64-vec-ref")) ||
            al_eq(hd, sym("i32-vec-dot"))) {
            xal_vec_safe_p(hd, args, vt)
        } else if ((al_eq(hd, sym("i32-vec-sum")) || al_eq(hd, sym("i32-vec-len"))) && (alen == 1)) {
            (symbolp(head(args)) && al_eq(vt.get(head(args)), sym("i32vec")))
        } else if ((al_eq(hd, sym("u8-vec-sum")) || al_eq(hd, sym("u8-vec-len"))) && (alen == 1)) {
            (symbolp(head(args)) && al_eq(vt.get(head(args)), sym("u8vec")))
        } else if ((al_eq(hd, sym("i64-vec-sum")) || al_eq(hd, sym("i64-vec-len"))) && (alen == 1)) {
            (symbolp(head(args)) && al_eq(vt.get(head(args)), sym("i64vec")))
        } else if (al_eq(hd, sym("f32-vec-len")) && (alen == 1)) {
            (symbolp(head(args)) && al_eq(vt.get(head(args)), sym("f32vec")))
        } else if ((al_eq(hd, sym("len")) || al_eq(hd, sym("length"))) && (alen == 1)) {
            true
        } else {
            None
        }
    } else {
        None
    }
}

/// Validates that every element in a literal list fits the target typed vector's element domain.
/// A quoted list is data, never code: its elements must be numeric literals (`(+ 1 2)` there traps at runtime).
pub fn xal_vec_elems_safe_p(kind: Val, xs: Val, vt: Val, quoted: Val) -> Val {
    if xs.is_none() {
        true
    } else {
        let x = head(xs);
        let lit_ok = (quoted.is_none() || (numberp(x) || (al_eq(kind, sym("f32")) && f64p(x))));
        let ok = if al_truthy(&(lit_ok)) {
            (if al_eq(kind, sym("i64")) { xal_i64_val_safe_p(x, vt) } else { (if al_eq(kind, sym("i32")) { xal_i32_val_safe_p(x, vt) } else { (if al_eq(kind, sym("u8")) { xal_u8_val_safe_p(x, vt) } else { xal_f32_val_safe_p(x, vt) }) }) })
        } else {
            None
        };
        if al_truthy(&(ok)) {
            xal_vec_elems_safe_p(kind, tail(xs), vt, quoted)
        } else {
            None
        }
    }
}

/// Proves a `*-vec-from-list` call uses a compile-time list within capacity whose elements cannot trap.
pub fn xal_vec_from_list_safe_p(kind: Val, lexpr: Val, maxcap: Val, vt: Val) -> Val {
    xal_let_ok_nil(
        elems(xal_literal_list_elems(lexpr))(),
        {
            let k = xal_proper_list_len(elems);
            if (k >= 0) {
                if (k <= maxcap) {
                    xal_vec_elems_safe_p(kind, elems, vt, xaln_tag_p(lexpr, sym("quote")))
                } else {
                    None
                }
            } else {
                None
            }
        }
    )
}

/// Is `isym < len(w)` known for some vector `w` proven to have the same length as `vexpr`?  This is
/// what discharges a symbolic length index: the entry precondition `(= (len b) (len a))` puts `a`
/// and `b` in the equal-length graph, so a bound proved against `a` also bounds `b`.
// local
fn xal_vt_lt_vlen_via_eq_p(vt: Val, isym: Val, vexpr: Val) -> Val {
    xal_t12_lt_vlen_peer_p(xal_vt_get_list_k(vt, 5), vt, isym, vexpr)
}

/// Scans the recorded `< length` facts for one whose vector shares a proven length with `vexpr`.
pub fn xal_t12_lt_vlen_peer_p(pairs: Val, vt: Val, isym: Val, vexpr: Val) -> Val {
    if pairs.is_none() {
        None
    } else if (al_eq(head(head(pairs)), isym) &&
        al_truthy(&(xal_vec_same_len_p(tail(head(pairs)), vexpr, vt)))) {
        true
    } else {
        xal_t12_lt_vlen_peer_p(tail(pairs), vt, isym, vexpr)
    }
}

/// Proves a vector index satisfies `0 <= idx < len(v)` via interval bounds or symbolic `< vlen` facts.
pub fn xal_vec_idx_safe_p(vexpr: Val, iexpr: Val, vt: Val) -> Val {
    let ib = xal_expr_ibound(iexpr, vt);
    let rg = xal_vec_known_len_range(vexpr, vt);
    let ml = head(rg);
    if ((!head(ib).is_none()) && (head(ib) >= 0) && (!tail(ib).is_none()) && (tail(ib) < ml)) {
        true
    } else if symbolp(iexpr) {
        let vsym = xal_vec_base_sym(vexpr, vt);
        let lsym = xal_vec_expr_len_sym(vexpr, vt);
        if (!head(ib).is_none()) {
            if (head(ib) >= 0) {
                al_or(
                    (if (!vsym.is_none()) { xal_vt_is_lt_vlen_p(vt, iexpr, vsym) } else { None }),
                    || al_or(
                        (if (!lsym.is_none()) { xal_vt_is_lt_vlen_p(vt, iexpr, lsym) } else { None }),
                        || (if (!vsym.is_none()) { xal_vt_lt_vlen_via_eq_p(vt, iexpr, vsym) } else { None })
                    )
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

/// Proves a `u8-vec-find` start offset satisfies `0 <= start <= len(v)` so it cannot trigger an OOB trap.
pub fn xal_vec_start_safe_p(vexpr: Val, sexpr: Val, vt: Val) -> Val {
    let sb = xal_expr_ibound(sexpr, vt);
    let rg = xal_vec_known_len_range(vexpr, vt);
    let ml = head(rg);
    if ((!head(sb).is_none()) && (head(sb) >= 0) && (!tail(sb).is_none()) && (tail(sb) <= ml)) {
        true
    } else if symbolp(sexpr) {
        let vsym = xal_vec_base_sym(vexpr, vt);
        let lsym = xal_vec_expr_len_sym(vexpr, vt);
        if (!head(sb).is_none()) {
            if (head(sb) >= 0) {
                al_or(
                    (if (!vsym.is_none()) { xal_vt_is_le_vlen_p(vt, sexpr, vsym) } else { None }),
                    || (if (!lsym.is_none()) { xal_vt_is_le_vlen_p(vt, sexpr, lsym) } else { None })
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

/// Lists typed-vector primitives that require static bounds, domain, or equal-length proofs before typed lowering.
pub fn xal_vec_safe_op_p(hd: Val) -> Val {
    (
        al_eq(hd, sym("i64-vec-make")) ||
        (
            al_eq(hd, sym("i64-vec-from-list")) ||
            (
                al_eq(hd, sym("i64-vec-ref")) ||
                (
                    al_eq(hd, sym("i64-vec-set")) ||
                    (
                        al_eq(hd, sym("i32-vec-make")) ||
                        (
                            al_eq(hd, sym("i32-vec-from-list")) ||
                            (
                                al_eq(hd, sym("i32-vec-ref")) ||
                                (
                                    al_eq(hd, sym("i32-vec-set")) ||
                                    (
                                        al_eq(hd, sym("i32-vec-add")) ||
                                        (
                                            al_eq(hd, sym("i32-vec-dot")) ||
                                            (
                                                al_eq(hd, sym("u8-vec-make")) ||
                                                (
                                                    al_eq(hd, sym("u8-vec-from-list")) ||
                                                    (
                                                        al_eq(hd, sym("u8-vec-ref")) ||
                                                        (
                                                            al_eq(hd, sym("u8-vec-set")) ||
                                                            (
                                                                al_eq(hd, sym("u8-vec-find")) ||
                                                                (
                                                                    al_eq(hd, sym("f32-vec-make")) ||
                                                                    (
                                                                        al_eq(hd, sym("f32-vec-from-list")) ||
                                                                        (
                                                                            al_eq(hd, sym("f32-vec-ref")) ||
                                                                            (
                                                                                al_eq(hd, sym("f32-vec-set")) ||
                                                                                (
                                                                                    al_eq(hd, sym("f32-vec-add")) ||
                                                                                    (al_eq(hd, sym("f32-vec-dot")) || al_eq(hd, sym("f32-vec-scale")))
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

/// Dispatches static trap-freedom proofs (capacity, bounds, element domain, equal length) for typed-vector ops.
pub fn xal_vec_safe_p(op: Val, args: Val, vt: Val) -> Val {
    let alen = xal_proper_list_len(args);
    if (al_eq(op, sym("i64-vec-make")) && (alen == 2)) {
        if al_truthy(&(xal_vec_len_arg_safe_p(nth(0, args), xal_i64vec_max_len(), vt))) {
            xal_i64_val_safe_p(nth(1, args), vt)
        } else {
            None
        }
    } else if (al_eq(op, sym("i64-vec-from-list")) && (alen == 1)) {
        xal_vec_from_list_safe_p(sym("i64"), nth(0, args), xal_i64vec_max_len(), vt)
    } else if (al_eq(op, sym("i64-vec-ref")) && (alen == 2)) {
        xal_vec_idx_safe_p(nth(0, args), nth(1, args), vt)
    } else if (al_eq(op, sym("i64-vec-set")) && (alen == 3)) {
        if al_truthy(&(xal_vec_idx_safe_p(nth(0, args), nth(1, args), vt))) {
            xal_i64_val_safe_p(nth(2, args), vt)
        } else {
            None
        }
    } else if (al_eq(op, sym("i32-vec-make")) && (alen == 2)) {
        if al_truthy(&(xal_vec_len_arg_safe_p(nth(0, args), xal_i32vec_max_len(), vt))) {
            xal_i32_val_safe_p(nth(1, args), vt)
        } else {
            None
        }
    } else if (al_eq(op, sym("i32-vec-from-list")) && (alen == 1)) {
        xal_vec_from_list_safe_p(sym("i32"), nth(0, args), xal_i32vec_max_len(), vt)
    } else if (al_eq(op, sym("i32-vec-ref")) && (alen == 2)) {
        xal_vec_idx_safe_p(nth(0, args), nth(1, args), vt)
    } else if (al_eq(op, sym("i32-vec-set")) && (alen == 3)) {
        if al_truthy(&(xal_vec_idx_safe_p(nth(0, args), nth(1, args), vt))) {
            xal_i32_val_safe_p(nth(2, args), vt)
        } else {
            None
        }
    } else if ((al_eq(op, sym("i32-vec-add")) || al_eq(op, sym("i32-vec-dot"))) && (alen == 2)) {
        xal_vec_same_len_p(nth(0, args), nth(1, args), vt)
    } else if (al_eq(op, sym("u8-vec-make")) && (alen == 2)) {
        if al_truthy(&(xal_vec_len_arg_safe_p(nth(0, args), xal_u8vec_max_len(), vt))) {
            xal_u8_val_safe_p(nth(1, args), vt)
        } else {
            None
        }
    } else if (al_eq(op, sym("u8-vec-from-list")) && (alen == 1)) {
        xal_vec_from_list_safe_p(sym("u8"), nth(0, args), xal_u8vec_max_len(), vt)
    } else if (al_eq(op, sym("u8-vec-ref")) && (alen == 2)) {
        xal_vec_idx_safe_p(nth(0, args), nth(1, args), vt)
    } else if (al_eq(op, sym("u8-vec-set")) && (alen == 3)) {
        if al_truthy(&(xal_vec_idx_safe_p(nth(0, args), nth(1, args), vt))) {
            xal_u8_val_safe_p(nth(2, args), vt)
        } else {
            None
        }
    } else if (al_eq(op, sym("u8-vec-find")) && (alen == 3)) {
        if al_truthy(&(xal_u8_val_safe_p(nth(1, args), vt))) {
            xal_vec_start_safe_p(nth(0, args), nth(2, args), vt)
        } else {
            None
        }
    } else if (al_eq(op, sym("f32-vec-make")) && (alen == 2)) {
        if al_truthy(&(xal_vec_len_arg_safe_p(nth(0, args), xal_f32vec_max_len(), vt))) {
            xal_f32_val_safe_p(nth(1, args), vt)
        } else {
            None
        }
    } else if (al_eq(op, sym("f32-vec-from-list")) && (alen == 1)) {
        xal_vec_from_list_safe_p(sym("f32"), nth(0, args), xal_f32vec_max_len(), vt)
    } else if (al_eq(op, sym("f32-vec-ref")) && (alen == 2)) {
        xal_vec_idx_safe_p(nth(0, args), nth(1, args), vt)
    } else if (al_eq(op, sym("f32-vec-set")) && (alen == 3)) {
        if al_truthy(&(xal_vec_idx_safe_p(nth(0, args), nth(1, args), vt))) {
            xal_f32_val_safe_p(nth(2, args), vt)
        } else {
            None
        }
    } else if ((al_eq(op, sym("f32-vec-add")) || al_eq(op, sym("f32-vec-dot"))) && (alen == 2)) {
        xal_vec_same_len_p(nth(0, args), nth(1, args), vt)
    } else if (al_eq(op, sym("f32-vec-scale")) && (alen == 2)) {
        xal_f32_val_safe_p(nth(1, args), vt)
    } else {
        None
    }
}

/// Alias delegating typed-vector safety checks to `xal-vec-safe-p`.
pub fn xal_i64vec_safe_p(op: Val, args: Val, vt: Val) -> Val {
    xal_vec_safe_p(op, args, vt)
}

/// Typed Native Emitter (<name>_typed for pure scalar, struct & ADT functions)
/// Converts all declared parameter types of a function into internal kinds, failing if any parameter is untyped/opaque.
pub fn xal_typed_param_kinds(ptypes: Val, smap: Val, dmap: Val, acc: Val) -> Val {
    if ptypes.is_none() {
        cons(true, reverse(acc))
    } else {
        let k = xal_type_kind(head(ptypes), smap, dmap);
        if k.is_none() {
            cons(None, None)
        } else {
            xal_typed_param_kinds(tail(ptypes), smap, dmap, cons(k, acc))
        }
    }
}

/// Zips generic type parameter names with instantiated kind arguments into a substitution map.
pub fn xal_make_tp_env(tps: Val, ks: Val, acc: Val) -> Val {
    if (tps.is_none() || ks.is_none()) {
        acc
    } else {
        xal_make_tp_env(tail(tps), tail(ks), map_put(acc, head(tps), head(ks)))
    }
}

/// Resolves a list of field types under a generic type-parameter map into concrete internal kinds.
pub fn xal_field_kinds_list_in(ftypes: Val, tp_env: Val, smap: Val, dmap: Val, acc: Val) -> Val {
    if ftypes.is_none() {
        reverse(acc)
    } else {
        xal_field_kinds_list_in(tail(ftypes), tp_env, smap, dmap, cons(xal_field_type_kind_in(head(ftypes), tp_env, smap, dmap), acc))
    }
}

/// Monomorphic wrapper resolving a struct or variant's field types into internal kinds.
pub fn xal_field_kinds_list(ftypes: Val, smap: Val, dmap: Val, acc: Val) -> Val {
    xal_field_kinds_list_in(ftypes, None, smap, dmap, acc)
}

/// Unifies parallel lists of generic field type templates and actual argument kinds to infer type parameters.
pub fn xal_unify_typelist(fts: Val, aks: Val, tps: Val, tp_env: Val, smap: Val, dmap: Val) -> Val {
    if (fts.is_none() && aks.is_none()) {
        cons(true, tp_env)
    } else if (fts.is_none() || aks.is_none()) {
        cons(None, None)
    } else {
        xal_let_ok(
            (r(xal_unify_type_term(head(fts), head(aks), tps, tp_env, smap, dmap)))(),
            xal_unify_typelist(tail(fts), tail(aks), tps, r, smap, dmap)
        )
    }
}

/// Unifies one generic type expression against an inferred argument kind, extending or checking `tp-env`.
pub fn xal_unify_type_term(ft: Val, arg_k: Val, tps: Val, tp_env: Val, smap: Val, dmap: Val) -> Val {
    if al_truthy(&(xal_t14_ref_type_p(ft))) {
        let rk = xal_t14_ref_kind(ft, tp_env, smap, dmap);
        if rk.is_none() {
            xal_unify_type_term(head(tail(ft)), arg_k, tps, tp_env, smap, dmap)
        } else if al_truthy(&(xal_kind_boundary_ok_p(arg_k, xal_t14_value_kind(rk), true))) {
            cons(true, tp_env)
        } else {
            cons(None, None)
        }
    } else if (symbolp(ft) && (!((member(ft, tps)).is_none()))) {
        if tp_env.contains_key(ft) {
            if (tp_env.get(ft) == arg_k) {
                cons(true, tp_env)
            } else {
                cons(None, None)
            }
        } else {
            cons(true, map_put(tp_env, ft, arg_k))
        }
    } else if (pairp(ft) && al_truthy(&(xal_proper_list_p(ft))) && symbolp(head(ft))) {
        let hs = string_downcase(head(ft).to_string());
        let fargs = tail(ft);
        if ((hs == "list") && (xal_proper_list_len(fargs) == 1) && al_truthy(&(xal_list_kind_p(arg_k)))) {
            xal_unify_type_term(head(fargs), head(tail(arg_k)), tps, tp_env, smap, dmap)
        } else if (pairp(arg_k) &&
            (al_truthy(&(xaln_tag_p(arg_k, sym("data")))) || al_truthy(&(xaln_tag_p(arg_k, sym("struct"))))) &&
            al_truthy(&(xaln_tag_p(ft, head(tail(arg_k)))))) {
            let nm = head(tail(arg_k));
            let all_ps = (if (al_truthy(&(xaln_tag_p(arg_k, sym("data")))) && (!dmap.is_none()) && dmap.contains_key(nm)) { xal_darec_all_params(dmap.get(nm)) } else { (if (al_truthy(&(xaln_tag_p(arg_k, sym("struct")))) && (!smap.is_none()) && smap.contains_key(nm)) { xal_srec_all_params(smap.get(nm)) } else { None }) });
            let vfargs = if ((!all_ps.is_none()) && (xal_proper_list_len(fargs) == xal_proper_list_len(all_ps))) {
                xal_filter_type_args(fargs, all_ps, None)
            } else {
                fargs
            };
            if (xal_proper_list_len(vfargs) == xal_proper_list_len(xal_kind_targs(arg_k))) {
                xal_unify_typelist(vfargs, xal_kind_targs(arg_k), tps, tp_env, smap, dmap)
            } else {
                cons(None, None)
            }
        } else {
            cons(None, None)
        }
    } else {
        let fk = xal_field_type_kind_in(ft, None, smap, dmap);
        if (fk == arg_k) {
            cons(true, tp_env)
        } else {
            cons(None, None)
        }
    }
}

/// Materializes the ordered list of inferred type arguments once unification has bound every type parameter.
pub fn xal_resolve_targs_from_map(tps: Val, tp_env: Val, acc: Val) -> Val {
    if tps.is_none() {
        cons(true, reverse(acc))
    } else if (!tp_env.contains_key(head(tps))) {
        cons(None, None)
    } else {
        xal_resolve_targs_from_map(tail(tps), tp_env, cons(tp_env.get(head(tps)), acc))
    }
}

/// Type-checks constructor arguments while unifying polymorphic type parameters left-to-right for typed emission
/// (an unvalidated argument unifies by its shape; generic payloads are read back as unvalidated).
pub fn xal_typed_infer_ctor_args(args: Val, ftypes: Val, tps: Val, tp_env: Val, vt: Val, tsigs: Val, tenv: Val, astrs: Val) -> Val {
    if (args.is_none() && ftypes.is_none()) {
        cons(true, cons(tp_env, reverse(astrs)))
    } else if (args.is_none() || ftypes.is_none()) {
        cons(None, None)
    } else {
        let ft = head(ftypes);
        let ref_ = if al_truthy(&(xal_t14_ref_type_p(ft))) {
            xal_t14_ref_kind(ft, tp_env, xal_tenv_smap(tenv), xal_tenv_dmap(tenv))
        } else {
            None
        };
        let ek = if (symbolp(ft) && al_truthy(&(member(ft, tps))) && tp_env.contains_key(ft)) {
            tp_env.get(ft)
        } else {
            None
        };
        let ar = xal_typed_expr(head(args), vt, tsigs, tenv, None, ek);
        if ar.is_none() {
            cons(None, None)
        } else {
            xal_let_ok_or(
                xal_fail_cons,
                (ur(xal_unify_type_term(ft, xal_strip_utd(head(ar)), tps, tp_env, xal_tenv_smap(tenv), xal_tenv_dmap(tenv))))(),
                xal_typed_infer_ctor_args(tail(args), tail(ftypes), tps, ur, vt, tsigs, tenv, cons(xal_t14_pack(ref_, tail(ar)), astrs))
            )
        }
    }
}

/// Type-checks constructor arguments inside contract terms while unifying generic type parameters (by shape).
pub fn xal_contract_infer_ctor_args(args: Val, ftypes: Val, tps: Val, tp_env: Val, vt: Val, tsigs: Val, tenv: Val, astrs: Val) -> Val {
    if (args.is_none() && ftypes.is_none()) {
        cons(true, cons(tp_env, reverse(astrs)))
    } else if (args.is_none() || ftypes.is_none()) {
        cons(None, None)
    } else {
        let ft = head(ftypes);
        let ref_ = if al_truthy(&(xal_t14_ref_type_p(ft))) {
            xal_t14_ref_kind(ft, tp_env, xal_tenv_smap(tenv), xal_tenv_dmap(tenv))
        } else {
            None
        };
        let ek = if (symbolp(ft) && al_truthy(&(member(ft, tps))) && tp_env.contains_key(ft)) {
            tp_env.get(ft)
        } else {
            None
        };
        let ar = xal_contract_term(head(args), vt, tsigs, tenv, ek);
        if ar.is_none() {
            cons(None, None)
        } else {
            xal_let_ok_or(
                xal_fail_cons,
                (ur(xal_unify_type_term(ft, xal_strip_utd(head(ar)), tps, tp_env, xal_tenv_smap(tenv), xal_tenv_dmap(tenv))))(),
                xal_contract_infer_ctor_args(tail(args), tail(ftypes), tps, ur, vt, tsigs, tenv, cons(xal_t14_pack(ref_, tail(ar)), astrs))
            )
        }
    }
}

/// PROOF-1: the runtime never checks `bool` guards, so a bool-typed input (param, struct field,
/// data payload, list element) can hold ANY value; only its truthiness is meaningful.  Such values
/// get kind 'tbool (modelled as the Lean Bool "is truthy").  'tbool is accepted ONLY where a truth
/// test happens (if/cond/guard tests, and/or/not operands, contract props).  Every other use
/// (eq/equal, return, t/nil match patterns, stored results) fails the kind checks, i.e. fails closed.
/// Taints untrusted stored/input `bool` kinds into `'tbool` because the runtime does not enforce boolean tags.
pub fn xal_taint_kind(k: Val) -> Val {
    if al_eq(k, sym("bool")) {
        sym("tbool")
    } else {
        k
    }
}

/// True for an unvalidated (utd . K) kind.
pub fn xal_utd_p(k: Val) -> Val {
    (if pairp(k) { xaln_tag_p(k, sym("utd")) } else { None })
}

/// Strip a top-level unvalidated wrapper.
pub fn xal_strip_utd(k: Val) -> Val {
    if al_truthy(&(xal_utd_p(k))) {
        tail(k)
    } else {
        k
    }
}

/// Kind of a value read from an unchecked position (`bool` keeps the truthiness-only 'tbool taint).
pub fn xal_utd_kind(k: Val) -> Val {
    if (al_eq(k, sym("bool")) || al_eq(k, sym("tbool"))) {
        sym("tbool")
    } else if (k.is_none() || al_eq(k, sym("aval")) || al_truthy(&(xal_utd_p(k)))) {
        k
    } else {
        cons(sym("utd"), k)
    }
}

/// True for an unvalidated int.
pub fn xal_utd_int_p(k: Val) -> Val {
    (if al_truthy(&(xal_utd_p(k))) { al_eq(tail(k), sym("int")) } else { None })
}

/// May a value of kind `actual` flow where `expected` is required at a re-validating boundary? Exact kinds, an
/// unvalidated value of the expected (non-bool) kind, a truthiness-only bool where the receiver re-taints it, or a
/// closed symbol union into a closed symbol union, whose membership the receiver proves (xal-t12-symset-flow-ok-p).
pub fn xal_kind_boundary_ok_p(actual: Val, expected: Val, allow_tbool: Val) -> Val {
    if (actual == expected) {
        true
    } else {
        al_or(
            if al_truthy(&(xal_utd_p(actual))) {
                ((tail(actual) == expected) && (!(al_eq(expected, sym("bool")))))
            } else {
                None
            },
            || al_or(
                if al_truthy(&(allow_tbool)) {
                    (al_eq(actual, sym("tbool")) && al_eq(expected, sym("bool")))
                } else {
                    None
                },
                || al_or(
                    xal_t12_symset_flow_ok_p(xal_strip_utd(actual), expected),
                    || xal_t18_kind_flow_ok_p(xal_strip_utd(actual), expected)
                )
            )
        )
    }
}

/// Join of two branch kinds at a control-flow merge: equal kinds, K with (utd . K) -> (utd . K), the union of two
/// closed symbol unions; nil otherwise.
pub fn xal_kind_join(a: Val, b: Val) -> Val {
    if (a == b) {
        a
    } else if (al_truthy(&(xal_utd_p(a))) && (tail(a) == b)) {
        a
    } else if (al_truthy(&(xal_utd_p(b))) && (tail(b) == a)) {
        b
    } else if (al_truthy(&(xal_t12_symset_kind_p(a))) && al_truthy(&(xal_t12_symset_kind_p(b)))) {
        xal_t12_symset_join(a, b)
    } else if al_truthy(&(xal_t18_kind_flow_ok_p(a, b))) {
        a
    } else {
        None
    }
}

/// Are two operand kinds admissible for an int arithmetic op or comparison? Both validated ints, or exactly one
/// unvalidated (non-fx only): the runtime raises "Expected integer" on a mixed int/float or non-number operand.
pub fn xal_int_operand_pair_ok_p(ka: Val, kb: Val, is_fx: Val) -> Val {
    if (al_eq(ka, sym("int")) && al_eq(kb, sym("int"))) {
        true
    } else {
        if (!al_truthy(&(is_fx))) {
            al_or(
                (if al_eq(ka, sym("int")) { xal_utd_int_p(kb) } else { None }),
                || (if al_truthy(&(xal_utd_int_p(ka))) { al_eq(kb, sym("int")) } else { None })
            )
        } else {
            None
        }
    }
}

/// Result kind of a non-fx int arithmetic op over operand kinds: a validated int when any operand is validated
/// (mixed int/float operands trap), else an unvalidated int (float + float does not trap).
pub fn xal_int_arith_kind(ks: Val) -> Val {
    if (member(sym("int"), ks)).is_none() {
        cons(sym("utd"), sym("int"))
    } else {
        sym("int")
    }
}

/// Left fold of the model-dependent aUtdInt over translated operands (runtime evaluation order).
pub fn xal_utd_arith_fold(aop: Val, items: Val, acc: Val) -> Val {
    if items.is_none() {
        acc
    } else {
        xal_utd_arith_fold(aop, tail(items), concat("(aUtdInt ", xal_lean_str(aop), " ", acc, " ", head(items), ")"))
    }
}

/// Lean term of an int arithmetic op over translated operands `rs` of kinds `ks`: exact Int arithmetic when any
/// operand is a validated int (a non-int operand traps there), else (F1) the model-dependent aUtdInt fold, since float op float
/// does not trap and an exact identity such as v - v = 0 would let a literal pattern or a proof see a wrong value.
pub fn xal_int_arith_term(aop: Val, ks: Val, rs: Val) -> Val {
    if al_truthy(&(xal_utd_p(xal_int_arith_kind(ks)))) {
        xal_utd_arith_fold(aop, tail(rs), head(rs))
    } else if ((aop == "Int.fdiv") || (aop == "Int.fmod")) {
        concat("(", aop, " ", nth(0, rs), " ", nth(1, rs), ")")
    } else {
        xal_fold_infix(aop, tail(rs), head(rs))
    }
}

/// Checks whether a typed expression result carries either a trusted `'bool` or truthiness-only `'tbool` kind.
pub fn xal_boolish_p(r: Val) -> Val {
    if (!r.is_none()) {
        al_or(xaln_tag_p(r, sym("bool")), || xaln_tag_p(r, sym("tbool")))
    } else {
        None
    }
}

/// Lists operators and typed user functions guaranteed to return canonical runtime booleans (`t`/`nil`).
pub fn xal_real_bool_head_p(hd: Val, tsigs: Val) -> Val {
    (
        ((!tsigs.is_none()) && tsigs.contains_key(hd)) ||
        (!((member(
            hd,
            vec![
                sym("eq"),
                sym("equal"),
                sym("not"),
                sym("null"),
                sym("pairp"),
                sym("has"),
                sym("map-has"),
                sym("and"),
                sym("or"),
                sym("if"),
                sym("cond"),
                sym("case"),
                sym("match"),
                sym("progn"),
                sym("with-arena"),
                sym("let"),
                sym("par-let"),
                sym("let*"),
                sym("->>"),
                sym("<"),
                sym("<="),
                sym(">"),
                sym(">="),
                sym("="),
                sym("fx<"),
                sym("fx<="),
                sym("fx>"),
                sym("fx>="),
                sym("fx=")
            ]
        )).is_none()))
    )
}

/// A bool-kind result of a call is only trusted (t/nil) for comparison/predicate/control forms and
/// calls to typed user functions; any other producer (accessor, list/vec getter, ...) is arbitrary.
pub fn xal_taint_result(expr: Val, tsigs: Val, r: Val) -> Val {
    if ((!r.is_none()) &&
        al_eq(head(r), sym("bool")) &&
        pairp(expr) &&
        symbolp(head(expr)) &&
        (!(al_truthy(&(xal_real_bool_head_p(head(expr), tsigs)))))) {
        cons(sym("tbool"), tail(r))
    } else {
        r
    }
}

/// Tests whether every operand kind in a list is a trusted canonical `'bool` rather than `'tbool`.
pub fn xal_kinds_all_real_p(ks: Val) -> Val {
    if ks.is_none() {
        true
    } else if al_eq(head(ks), sym("bool")) {
        xal_kinds_all_real_p(tail(ks))
    } else {
        None
    }
}

/// Returns the last element of a non-empty list of operand kinds (used for `and` result typing).
pub fn xal_last_kind(ks: Val) -> Val {
    if tail(ks).is_none() {
        head(ks)
    } else {
        xal_last_kind(tail(ks))
    }
}

/// and/or VALUE kind: (and ..) yields nil or its LAST operand; (or ..) yields its first truthy operand.
pub fn xal_andor_kind(hd: Val, ks: Val) -> Val {
    if ks.is_none() {
        sym("bool")
    } else if al_eq(hd, sym("and")) {
        xal_last_kind(ks)
    } else if al_truthy(&(xal_kinds_all_real_p(ks))) {
        sym("bool")
    } else {
        sym("tbool")
    }
}

/// Translates operands of `and`/`or` in typed mode, requiring every operand to be `'bool` or `'tbool`.
pub fn xal_typed_bool_operands(args: Val, vt: Val, tsigs: Val, tenv: Val, ks: Val, ss: Val) -> Val {
    if args.is_none() {
        cons(true, vec![reverse(ks), reverse(ss)])
    } else {
        let r = xal_typed_expr(head(args), vt, tsigs, tenv, None, sym("bool"));
        if al_truthy(&(xal_boolish_p(r))) {
            xal_typed_bool_operands(tail(args), vt, tsigs, tenv, cons(head(r), ks), cons(tail(r), ss))
        } else {
            cons(None, None)
        }
    }
}

/// Validates that every operand of a contract-level `and`/`or` is `'bool` or `'tbool`.
pub fn xal_contract_bool_operands(args: Val, vt: Val, tsigs: Val, tenv: Val, ks: Val) -> Val {
    if args.is_none() {
        cons(true, reverse(ks))
    } else {
        let r = xal_contract_term(head(args), vt, tsigs, tenv, sym("bool"));
        if al_truthy(&(xal_boolish_p(r))) {
            xal_contract_bool_operands(tail(args), vt, tsigs, tenv, cons(head(r), ks))
        } else {
            cons(None, None)
        }
    }
}

/// Seeds the typed companion's value tracker with parameter kinds (tainting `bool` -> `tbool`), marking a
/// 61-bit fixnum fact only for `i64`/`fixnum` parameters: an exact `int` parameter may hold a bigint, so it
/// is marked exact-int instead and never gains a wrap/trap assumption.
pub fn xal_typed_bind_vars(params: Val, kinds: Val, ptypes: Val, vt: Val, allow_big: Val) -> Val {
    if (params.is_none() || kinds.is_none()) {
        vt
    } else {
        let p = head(params);
        let pt = al_list_head_or(ptypes, None);
        let k = xal_taint_kind(head(kinds));
        let vt1 = map_put(vt, p, k);
        let vt2 = (if (al_eq(k, sym("int")) && al_truthy(&(xal_int_exact_type_p(pt)))) { xal_vt_mark_exact_int(vt1, p) } else { (if (al_eq(k, sym("int")) && allow_big.is_none() && (!al_truthy(&(xal_int_exact_type_p(pt))))) { xal_vt_mark_fix(vt1, p) } else { vt1 }) });
        xal_typed_bind_vars(tail(params), tail(kinds), (if pairp(ptypes) { tail(ptypes) } else { None }), vt2, allow_big)
    }
}

/// Formats typed companion parameters as Lean `(__xal_var_x : LeanType)` binders.
pub fn xal_fmt_typed_params_loop(params: Val, kinds: Val, acc: Val) -> Val {
    if params.is_none() {
        xal_join(reverse(acc), " ")
    } else {
        let tstr = xal_kind_lean_type(head(kinds));
        xal_fmt_typed_params_loop(tail(params), tail(kinds), cons(concat("(", xal_lean_var(head(params)), " : ", tstr, ")"), acc))
    }
}

/// Maps integer arithmetic operators to Lean infix symbols or `Int.fdiv`/`Int.fmod` helpers.
pub fn xal_typed_arith_op(op: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("+") {
        "+"
    } else if __xar_case_k == sym("-") {
        "-"
    } else if __xar_case_k == sym("*") {
        "*"
    } else if __xar_case_k == sym("/") {
        "Int.fdiv"
    } else if __xar_case_k == sym("mod") {
        "Int.fmod"
    } else {
        None
    }
}

/// Maps numeric and fixnum comparison operators to Lean comparison operators.
pub fn xal_typed_cmp_op(op: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("<") {
        "<"
    } else if __xar_case_k == sym("fx<") {
        "<"
    } else if __xar_case_k == sym("<=") {
        "<="
    } else if __xar_case_k == sym("fx<=") {
        "<="
    } else if __xar_case_k == sym(">") {
        ">"
    } else if __xar_case_k == sym("fx>") {
        ">"
    } else if __xar_case_k == sym(">=") {
        ">="
    } else if __xar_case_k == sym("fx>=") {
        ">="
    } else if __xar_case_k == sym("=") {
        "="
    } else if __xar_case_k == sym("fx=") {
        "="
    } else {
        None
    }
}

/// Translates a list of expressions in typed mode, optionally enforcing a uniform expected kind.
pub fn xal_typed_expr_list(args: Val, vt: Val, tsigs: Val, tenv: Val, expected_k: Val, acc: Val) -> Val {
    if args.is_none() {
        cons(true, reverse(acc))
    } else {
        let r = xal_typed_expr(head(args), vt, tsigs, tenv, None, expected_k);
        if (r.is_none() || ((!expected_k.is_none()) && (!(head(r) == expected_k)))) {
            cons(None, None)
        } else {
            xal_typed_expr_list(tail(args), vt, tsigs, tenv, expected_k, cons(tail(r), acc))
        }
    }
}

/// Translates int-operator operands in typed mode: each must be an int or an unvalidated int (the result kind is
/// xal-int-arith-kind of the returned kinds) -> (cons t (cons kinds lean-strs)) | (cons nil nil).
pub fn xal_int_args_typed(args: Val, vt: Val, tsigs: Val, tenv: Val, ks: Val, ss: Val) -> Val {
    if args.is_none() {
        cons(true, cons(reverse(ks), reverse(ss)))
    } else {
        let r = xal_typed_expr(head(args), vt, tsigs, tenv, None, sym("int"));
        if (r.is_none() || (!(al_eq(head(r), sym("int")) || al_truthy(&(xal_utd_int_p(head(r))))))) {
            cons(None, None)
        } else {
            xal_int_args_typed(tail(args), vt, tsigs, tenv, cons(head(r), ks), cons(tail(r), ss))
        }
    }
}

/// Translates call arguments against a typed callee's parameter kinds: exact kinds, or an unvalidated value the
/// callee's entry guard (or a constructor's field check) re-validates (xal-kind-boundary-ok-p).
pub fn xal_typed_call_args(args: Val, param_kinds: Val, vt: Val, tsigs: Val, tenv: Val, acc: Val) -> Val {
    if (args.is_none() && param_kinds.is_none()) {
        cons(true, reverse(acc))
    } else if (args.is_none() || param_kinds.is_none()) {
        cons(None, None)
    } else {
        let storage = head(param_kinds);
        let base = xal_t14_value_kind(storage);
        let r = xal_typed_expr(head(args), vt, tsigs, tenv, None, base);
        if (r.is_none() || (!(al_truthy(&(xal_kind_boundary_ok_p(head(r), base, true)))))) {
            cons(None, None)
        } else {
            xal_typed_call_args(tail(args), tail(param_kinds), vt, tsigs, tenv, cons(xal_t14_pack(storage, tail(r)), acc))
        }
    }
}

/// Collects the set of symbols bound by a parallel `let` header so aliases do not capture shadowed names.
pub fn xal_collect_let_bound_set(binds: Val, acc: Val) -> Val {
    if binds.is_none() {
        acc
    } else {
        let b = head(binds);
        if (pairp(b) && (xal_proper_list_len(b) == 2)) {
            let vs = (if symbolp(head(b)) { head(b) } else { (if (pairp(head(b)) && symbolp(head(head(b)))) { head(head(b)) } else { None }) });
            xal_collect_let_bound_set(tail(binds), (if vs.is_none() { acc } else { map_put(acc, vs, true) }))
        } else {
            xal_collect_let_bound_set(tail(binds), acc)
        }
    }
}

/// Extracts a parallel list of packed-vector exact lengths (`nil` or `N`) from a parameter type list.
// local
fn xal_param_vlens_list(ptypes: Val, acc: Val) -> Val {
    if ptypes.is_none() {
        reverse(acc)
    } else {
        xal_param_vlens_list(tail(ptypes), cons(xal_packed_vec_type_len(head(ptypes)), acc))
    }
}

/// Collects `(param . N)` pairs for parameters annotated with length-indexed packed numeric vectors.
// local
fn xal_vlen_param_facts(params: Val, ptypes: Val, acc: Val) -> Val {
    if (params.is_none() || ptypes.is_none()) {
        reverse(acc)
    } else {
        let vl = xal_packed_vec_type_len(head(ptypes));
        xal_vlen_param_facts(tail(params), tail(ptypes), (if vl.is_none() { acc } else { cons(cons(head(params), vl), acc) }))
    }
}

/// Seeds exact vector lengths for length-indexed packed-vector parameters into `vt`.
// local
fn xal_vt_mark_vlen_params(vfacts: Val, vt: Val) -> Val {
    if vfacts.is_none() {
        vt
    } else {
        xal_vt_mark_vlen_params(tail(vfacts), xal_vt_mark_vlen_exact(vt, head(head(vfacts)), tail(head(vfacts))))
    }
}

/// Emits auto-discharged `(_h_vlenN : x.length = K := by ...)` binders on `_typed` definitions.
// local
fn xal_vlen_typed_binders(vfacts: Val, idx: Val, acc: Val) -> Val {
    if vfacts.is_none() {
        reverse(acc)
    } else {
        let vf = head(vfacts);
        let lv = xal_lean_var(head(vf));
        let nstr = tail(vf).to_string();
        xal_vlen_typed_binders(tail(vfacts), al_wrap((idx + 1)), cons(
            concat("(_h_vlen", idx.to_string(), " : ", lv, ".length = ", nstr, " := by first | rfl | decide | omega | (simp_all; done) | (simp_all; omega) | (simp_all [Int.fdiv_eq_ediv, Int.fmod_eq_emod]; omega))"),
            acc
        ))
    }
}

/// Emits `(_h_vlenN : x.length = K)` hypothesis binders on `_spec` theorems.
// local
fn xal_vlen_spec_binders(vfacts: Val, idx: Val, acc: Val) -> Val {
    if vfacts.is_none() {
        reverse(acc)
    } else {
        let vf = head(vfacts);
        let lv = xal_lean_var(head(vf));
        let nstr = tail(vf).to_string();
        xal_vlen_spec_binders(tail(vfacts), al_wrap((idx + 1)), cons(concat("(_h_vlen", idx.to_string(), " : ", lv, ".length = ", nstr, ")"), acc))
    }
}

/// Generates ordered `_h_vlen0`, `_h_vlen1`, ... hypothesis names passed from `_spec` to `_typed`.
// local
fn xal_vlen_arg_names(vfacts: Val, idx: Val, acc: Val) -> Val {
    if vfacts.is_none() {
        reverse(acc)
    } else {
        xal_vlen_arg_names(tail(vfacts), al_wrap((idx + 1)), cons(concat("_h_vlen", idx.to_string()), acc))
    }
}

/// Threads `let`/`let*` exact vector-length facts across bindings for return-length verification.
// local
fn xal_exact_vlen_let_binds(binds: Val, vt: Val, vt_cur: Val, tsigs: Val, seq_p: Val, bound_set: Val) -> Val {
    if binds.is_none() {
        vt_cur
    } else {
        let b = head(binds);
        let lp = (if (pairp(b) && (xal_proper_list_len(b) == 2)) { xal_let_lhs_parts(head(b)) } else { None });
        if lp.is_none() {
            vt_cur
        } else {
            let vsym = al_at(lp, 0);
            let rhs = head(tail(b));
            let ev_vt = (if al_truthy(&(seq_p)) { vt_cur } else { vt });
            let vt1 = xal_vt_clear_nz(vt_cur, vsym);
            let vt2 = xal_vt_bind_i64vec_info_in(vt1, vsym, rhs, ev_vt, bound_set);
            let ex = xal_expr_exact_vec_len(rhs, ev_vt, tsigs);
            let vt3 = (if ex.is_none() { vt2 } else { xal_vt_mark_vlen_exact(vt2, vsym, ex) });
            xal_exact_vlen_let_binds(tail(binds), vt, vt3, tsigs, seq_p, bound_set)
        }
    }
}

/// Returns the statically verified exact length of a packed-vector expression, or nil if unknown.
// local
fn xal_expr_exact_vec_len(expr: Val, vt: Val, tsigs: Val) -> Val {
    if symbolp(expr) {
        tail(xal_vec_known_len_range(expr, vt))
    } else if (pairp(expr) && al_truthy(&(xal_proper_list_p(expr))) && symbolp(head(expr))) {
        let hd = head(expr);
        let args = tail(expr);
        let alen = xal_proper_list_len(args);
        if (((alen == 2) && (!xal_vec_make_max(hd).is_none())) ||
            ((alen == 1) && (!xal_vec_from_list_max(hd).is_none()))) {
            tail(xal_vec_known_len_range(expr, vt))
        } else if (((al_eq(hd, sym("i64-vec-set")) ||
                    al_eq(hd, sym("i32-vec-set")) ||
                    al_eq(hd, sym("u8-vec-set")) ||
                    al_eq(hd, sym("f32-vec-set"))) &&
                (alen == 3)) ||
            (al_eq(hd, sym("f32-vec-scale")) && (alen == 2))) {
            xal_expr_exact_vec_len(head(args), vt, tsigs)
        } else if ((al_eq(hd, sym("i32-vec-add")) || al_eq(hd, sym("f32-vec-add"))) && (alen == 2)) {
            let la = xal_expr_exact_vec_len(nth(0, args), vt, tsigs);
            let lb = xal_expr_exact_vec_len(nth(1, args), vt, tsigs);
            if ((!la.is_none()) && (!lb.is_none()) && (la == lb)) {
                la
            } else {
                None
            }
        } else if al_truthy(&(xal_t21c_vecx_op_p(hd))) {
            xal_t21c_exact_vec_len(hd, args, vt, tsigs)
        } else if (al_eq(hd, sym("progn")) || al_eq(hd, sym("with-arena"))) {
            xal_progn_exact_vec_len(args, vt, tsigs)
        } else if (al_eq(hd, sym("if")) && (alen == 3)) {
            let cond_e = nth(0, args);
            let lt = xal_expr_exact_vec_len(nth(1, args), xal_vt_add_nz_from_pred(cond_e, vt), tsigs);
            let lf = xal_expr_exact_vec_len(nth(2, args), xal_vt_add_nz_from_pred(vec![sym("not"), cond_e], vt), tsigs);
            if ((!lt.is_none()) && (!lf.is_none()) && (lt == lf)) {
                lt
            } else {
                None
            }
        } else if ((al_eq(hd, sym("let")) || al_eq(hd, sym("par-let")) || al_eq(hd, sym("let*"))) &&
            (alen >= 2) &&
            al_truthy(&(xal_proper_list_p(head(args))))) {
            let seq_p = al_eq(hd, sym("let*"));
            let bset = (if al_truthy(&(seq_p)) { None } else { xal_collect_let_bound_set(head(args), HashMap::new()) });
            let vt2 = xal_exact_vlen_let_binds(head(args), vt, vt, tsigs, seq_p, bset);
            xal_progn_exact_vec_len(tail(args), vt2, tsigs)
        } else if ((!tsigs.is_none()) && tsigs.contains_key(hd)) {
            let sig = tsigs.get(hd);
            let rvl = al_at(sig, 3);
            let pvlens = al_at(sig, 2);
            if ((!rvl.is_none()) && al_truthy(&(xal_call_vlens_ok_p(args, pvlens, vt, tsigs)))) {
                rvl
            } else {
                None
            }
        } else if (xal_vt_get_map_k(vt, 14)).contains_key(hd) {
            let ent = (xal_vt_get_map_k(vt, 14)).get(hd);
            let rvl = head(ent);
            let pvlens = tail(ent);
            if ((!rvl.is_none()) && al_truthy(&(xal_call_vlens_ok_p(args, pvlens, vt, tsigs)))) {
                rvl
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

/// Returns the statically verified exact length of the final expression in a `progn` body, or nil.
// local
fn xal_progn_exact_vec_len(exprs: Val, vt: Val, tsigs: Val) -> Val {
    if exprs.is_none() {
        None
    } else if tail(exprs).is_none() {
        xal_expr_exact_vec_len(head(exprs), vt, tsigs)
    } else {
        xal_progn_exact_vec_len(tail(exprs), vt, tsigs)
    }
}

/// Verifies that every call argument for a length-indexed callee parameter has the exact required length.
// local
fn xal_call_vlens_ok_p(args: Val, pvlens: Val, vt: Val, tsigs: Val) -> Val {
    if (args.is_none() && pvlens.is_none()) {
        true
    } else if (args.is_none() || pvlens.is_none()) {
        None
    } else if head(pvlens).is_none() {
        xal_call_vlens_ok_p(tail(args), tail(pvlens), vt, tsigs)
    } else if (xal_expr_exact_vec_len(head(args), vt, tsigs) == head(pvlens)) {
        xal_call_vlens_ok_p(tail(args), tail(pvlens), vt, tsigs)
    } else {
        None
    }
}

/// Type-checks and translates `let`/`let*` bindings while propagating fix61, vector-length, and interval facts.
pub fn xal_typed_let_binds_in(binds: Val, vt: Val, tsigs: Val, tenv: Val, seq_p: Val, bound_set: Val, pnames: Val, vstrs: Val, vt_cur: Val) -> Val {
    if binds.is_none() {
        cons(true, vec![reverse(pnames), reverse(vstrs), vt_cur])
    } else {
        let b = head(binds);
        let lp = (if (pairp(b) && (xal_proper_list_len(b) == 2)) { xal_let_lhs_parts(head(b)) } else { None });
        if (!lp.is_none()) {
            let vsym = al_at(lp, 0);
            let has_ty = al_at(lp, 1);
            let vty = al_at(lp, 2);
            let req_vl = (if al_truthy(&(has_ty)) { xal_packed_vec_type_len(vty) } else { None });
            let ek = if has_ty.is_none() {
                None
            } else {
                xal_type_kind(vty, xal_tenv_smap(tenv), xal_tenv_dmap(tenv))
            };
            if (al_truthy(&(has_ty)) && ek.is_none()) {
                cons(None, None)
            } else {
                let ev_vt = (if al_truthy(&(seq_p)) { vt_cur } else { vt });
                let r = xal_typed_expr(head(tail(b)), ev_vt, tsigs, tenv, None, ek);
                let rhs_vl = xal_expr_exact_vec_len(head(tail(b)), ev_vt, tsigs);
                if (r.is_none() ||
                    ((!ek.is_none()) && (!(head(r) == ek))) ||
                    ((!req_vl.is_none()) && (!(rhs_vl == req_vl)))) {
                    cons(None, None)
                } else {
                    let vt1 = xal_vt_put_var(vt_cur, vsym, head(r));
                    let vt1x = if (al_truthy(&(has_ty)) && al_truthy(&(xal_int_exact_type_p(vty)))) {
                        xal_vt_mark_exact_int(vt1, vsym)
                    } else {
                        vt1
                    };
                    let vt2a = if (al_truthy(&(xaln_tag_p(r, sym("int")))) &&
                            al_truthy(&(xal_fix61_expr_p(head(tail(b)), ev_vt)))) {
                        xal_vt_mark_fix(vt1x, vsym)
                    } else {
                        vt1x
                    };
                    let vt2b = xal_vt_bind_i64vec_info_in(vt2a, vsym, head(tail(b)), ev_vt, bound_set);
                    let vt2 = (if rhs_vl.is_none() { vt2b } else { xal_vt_mark_vlen_exact(vt2b, vsym, rhs_vl) });
                    xal_typed_let_binds_in(tail(binds), vt, tsigs, tenv, seq_p, bound_set, cons(xal_lean_var(vsym), pnames), cons(tail(r), vstrs), vt2)
                }
            }
        } else {
            cons(None, None)
        }
    }
}

/// Wrapper around `xal-typed-let-binds-in` computing the parallel bound-name set when not sequential.
pub fn xal_typed_let_binds(binds: Val, vt: Val, tsigs: Val, tenv: Val, seq_p: Val, pnames: Val, vstrs: Val, vt_cur: Val) -> Val {
    let bound_set = (if al_truthy(&(seq_p)) { None } else { xal_collect_let_bound_set(binds, HashMap::new()) });
    xal_typed_let_binds_in(binds, vt, tsigs, tenv, seq_p, bound_set, pnames, vstrs, vt_cur)
}

/// Emits sequential typed `let*` bindings as nested Lean `let` expressions.
pub fn xal_typed_let_star_emit(pnames: Val, vstrs: Val, bstr: Val) -> Val {
    if pnames.is_none() {
        bstr
    } else {
        concat("(let ", head(pnames), " := ", head(vstrs), "; ", xal_typed_let_star_emit(tail(pnames), tail(vstrs), bstr), ")")
    }
}

/// Emits sequential typed `progn` expressions, discarding intermediate values with `let _ := ...;`.
pub fn xal_typed_progn(exprs: Val, vt: Val, tsigs: Val, tenv: Val, expected_k: Val) -> Val {
    if exprs.is_none() {
        None
    } else if tail(exprs).is_none() {
        xal_typed_expr(head(exprs), vt, tsigs, tenv, None, expected_k)
    } else {
        let r1 = xal_typed_expr(head(exprs), vt, tsigs, tenv, None, None);
        let r2 = xal_typed_progn(tail(exprs), vt, tsigs, tenv, expected_k);
        if (r1.is_none() || r2.is_none()) {
            None
        } else {
            cons(head(r2), concat("(let _ := ", tail(r1), "; ", tail(r2), ")"))
        }
    }
}

/// Recognizes an unshadowed `t` branch in typed `cond` as the unconditional fallback.
pub fn xal_typed_cond_default_p(test: Val, vt: Val, tenv: Val) -> Val {
    (al_eq(test, true) && (!vt.contains_key(test)))
}

/// Translates typed `cond` into Lean dependent `if _h : ...` chains while propagating branch refinements.
pub fn xal_typed_cond(clauses: Val, vt: Val, tsigs: Val, tenv: Val, expected_k: Val) -> Val {
    if clauses.is_none() {
        if ((!expected_k.is_none()) && al_truthy(&(xal_list_kind_p(expected_k)))) {
            cons(expected_k, concat("([] : ", xal_kind_lean_type(expected_k), ")"))
        } else if al_eq(expected_k, sym("bool")) {
            cons(sym("bool"), "false")
        } else {
            None
        }
    } else {
        let cl = head(clauses);
        if (!(pairp(cl) && al_truthy(&(xal_proper_list_p(cl))))) {
            None
        } else {
            let test = head(cl);
            let body = tail(cl);
            let is_default = xal_typed_cond_default_p(test, vt, tenv);
            let vt_then = (if al_truthy(&(is_default)) { vt } else { xal_vt_add_nz_from_pred(test, vt) });
            let rb0 = (if (body.is_none() && al_truthy(&(is_default))) { if (expected_k.is_none() || al_eq(expected_k, sym("bool"))) {
                cons(sym("bool"), "true")
            } else {
                None
            } } else { (if body.is_none() { xal_typed_expr(test, vt, tsigs, tenv, None, expected_k) } else { xal_typed_progn(body, vt_then, tsigs, tenv, expected_k) }) });
            if al_truthy(&(is_default)) {
                rb0
            } else {
                let rc = xal_typed_expr(test, vt, tsigs, tenv, true, sym("bool"));
                let vt_else = xal_vt_add_nz_from_pred(vec![sym("not"), test], vt);
                let exp_rest = (if (!expected_k.is_none()) { expected_k } else { (if rb0.is_none() { None } else { head(rb0) }) });
                let rr = xal_typed_cond(tail(clauses), vt_else, tsigs, tenv, exp_rest);
                let rb = if (rb0.is_none() && (!rr.is_none()) && expected_k.is_none()) {
                    if body.is_none() {
                        xal_typed_expr(test, vt, tsigs, tenv, None, head(rr))
                    } else {
                        xal_typed_progn(body, vt_then, tsigs, tenv, head(rr))
                    }
                } else {
                    rb0
                };
                if ((!rc.is_none()) &&
                    al_truthy(&(xal_boolish_p(rc))) &&
                    (!rb.is_none()) &&
                    (!rr.is_none()) &&
                    (!((xal_kind_join(head(rb), head(rr))).is_none()))) {
                    cons(
                        xal_kind_join(head(rb), head(rr)),
                        concat("(if _h : ", tail(rc), " then ", tail(rb), " else ", tail(rr), ")")
                    )
                } else {
                    None
                }
            }
        }
    }
}

/// Translates one typed `case` datum literal against validated scalar scrutinee kind `sk` (`'int`, `'str`, or `'bool`).
pub fn xal_typed_case_one_key(k: Val, svar: Val, sk: Val) -> Val {
    if (al_truthy(&(xal_t12_symish_p(sk))) && al_truthy(&(xal_t12_sym_ok_p(k)))) {
        concat("(", svar, " = (AVal.sym ", xal_lean_str(k.to_string()), "))")
    } else if (al_eq(sk, sym("int")) && numberp(k) && al_truthy(&(xal_safe_const_for_cmp(k, None)))) {
        concat("(", svar, " = ", if (k < 0) {
            concat("(", k.to_string(), " : Int)")
        } else {
            concat("(", k.to_string(), " : Int)")
        }, ")")
    } else if (al_eq(sk, sym("str")) && stringp(k)) {
        concat("(", svar, " = ", xal_lean_bytes(k), ")")
    } else if (al_eq(sk, sym("bool")) && (k.is_none() || al_eq(k, true))) {
        concat("(", svar, " = ", (if k.is_none() { "false" } else { "true" }), ")")
    } else {
        None
    }
}

/// Builds a Lean `∨`-disjunction matching `svar` against every datum in `ks` (or nil on type mismatch).
pub fn xal_typed_case_keys_cond(ks: Val, svar: Val, sk: Val, acc: Val) -> Val {
    if ks.is_none() {
        let xs = reverse(acc);
        if xs.is_none() {
            None
        } else {
            xal_fold_infix("∨", tail(xs), head(xs))
        }
    } else {
        let c = xal_typed_case_one_key(head(ks), svar, sk);
        if c.is_none() {
            None
        } else {
            xal_typed_case_keys_cond(tail(ks), svar, sk, cons(c, acc))
        }
    }
}

/// Translates typed `case` clauses sequentially into Lean dependent `if _h : ...` chains with int refinements.
pub fn xal_typed_case_clauses(clauses: Val, svar: Val, sref: Val, sk: Val, vt: Val, tsigs: Val, tenv: Val, expected_k: Val) -> Val {
    if clauses.is_none() {
        if ((!expected_k.is_none()) && al_truthy(&(xal_list_kind_p(expected_k)))) {
            cons(expected_k, concat("([] : ", xal_kind_lean_type(expected_k), ")"))
        } else if al_eq(expected_k, sym("bool")) {
            cons(sym("bool"), "false")
        } else {
            None
        }
    } else {
        let cl = head(clauses);
        let keys = head(cl);
        let body = tail(cl);
        if (al_eq(keys, sym("else")) || al_eq(keys, true)) {
            xal_typed_progn(body, vt, tsigs, tenv, expected_k)
        } else if keys.is_none() {
            xal_typed_case_clauses(tail(clauses), svar, sref, sk, vt, tsigs, tenv, expected_k)
        } else {
            let klist = (if (pairp(keys) && al_truthy(&(xal_proper_list_p(keys)))) { keys } else { vec![keys] });
            let cstr = xal_typed_case_keys_cond(klist, svar, sk, None);
            if cstr.is_none() {
                None
            } else {
                let single_int = (al_eq(sk, sym("int")) && (symbolp(sref) && (tail(klist).is_none() && numberp(head(klist)))));
                let vt_then = if al_truthy(&(single_int)) {
                    xal_vt_add_nz_from_pred(vec![sym("="), sref, head(klist)], vt)
                } else {
                    vt
                };
                let vt_else = if al_truthy(&(single_int)) {
                    xal_vt_add_nz_from_pred(vec![sym("not"), vec![sym("="), sref, head(klist)]], vt)
                } else {
                    vt
                };
                let rb0 = xal_typed_progn(body, vt_then, tsigs, tenv, expected_k);
                let exp_rest = (if (!expected_k.is_none()) { expected_k } else { (if rb0.is_none() { None } else { head(rb0) }) });
                let rr = xal_typed_case_clauses(tail(clauses), svar, sref, sk, vt_else, tsigs, tenv, exp_rest);
                let rb = if (rb0.is_none() && (!rr.is_none()) && expected_k.is_none()) {
                    xal_typed_progn(body, vt_then, tsigs, tenv, head(rr))
                } else {
                    rb0
                };
                if ((!rb.is_none()) && (!rr.is_none()) && (!((xal_kind_join(head(rb), head(rr))).is_none()))) {
                    cons(
                        xal_kind_join(head(rb), head(rr)),
                        concat("(if _h : ", cstr, " then ", tail(rb), " else ", tail(rr), ")")
                    )
                } else {
                    None
                }
            }
        }
    }
}

/// Translates a typed `case` expression over a validated scalar scrutinee (`int`, `str`, or `bool`) into Lean.
pub fn xal_typed_case(scrut: Val, clauses: Val, vt: Val, tsigs: Val, tenv: Val, expected_k: Val) -> Val {
    if (clauses.is_none() || (!(al_truthy(&(xal_valid_case_clauses_p(clauses, None)))))) {
        None
    } else {
        let rs = xal_typed_expr(scrut, vt, tsigs, tenv, None, None);
        if rs.is_none() {
            None
        } else {
            let sk = head(rs);
            if (!(al_eq(sk, sym("int")) ||
                al_eq(sk, sym("str")) ||
                al_eq(sk, sym("bool")) ||
                al_truthy(&(xal_t12_symish_p(sk))))) {
                None
            } else {
                let use_let = (!(symbolp(scrut) && vt.contains_key(scrut)));
                let svar = (if al_truthy(&(use_let)) { "__xal_tc" } else { tail(rs) });
                let sref = (if al_truthy(&(use_let)) { None } else { scrut });
                let cls2 = (if symbolp(scrut) { xal_t12_case_exhaustive_else(clauses, sk) } else { clauses });
                let res = xal_typed_case_clauses(cls2, svar, sref, sk, vt, tsigs, tenv, expected_k);
                if res.is_none() {
                    None
                } else if al_truthy(&(use_let)) {
                    cons(head(res), concat("(let __xal_tc := ", tail(rs), "; ", tail(res), ")"))
                } else {
                    res
                }
            }
        }
    }
}

/// Checks whether every sub-pattern in a struct/constructor argument list is irrefutable.
pub fn xal_pat_list_irrefutable_p(pats: Val, tenv: Val) -> Val {
    if pats.is_none() {
        true
    } else if al_truthy(&(xal_pat_irrefutable_p(head(pats), tenv))) {
        xal_pat_list_irrefutable_p(tail(pats), tenv)
    } else {
        None
    }
}

/// Is a top-level match pattern a catch-all (`_`, `else`, `t`, or a variable binder rather than a nullary
/// constructor)? Used to fail closed on unvalidated ADT/struct scrutinees.
pub fn xal_pat_catch_all_like_p(pat: Val, tenv: Val) -> Val {
    if (al_eq(pat, sym("_")) || al_eq(pat, sym("else")) || al_eq(pat, true)) {
        true
    } else if (symbolp(pat) && (!pat.is_none())) {
        let vmap = xal_tenv_vmap(tenv);
        (!((!vmap.is_none()) && vmap.contains_key(pat) && (al_at(vmap.get(pat), 2)).is_none()))
    } else {
        None
    }
}

/// Determines whether a pattern always matches (wildcard, variable binder, or irrefutable single-ctor struct).
pub fn xal_pat_irrefutable_p(pat: Val, tenv: Val) -> Val {
    if (pat.is_none() || al_eq(pat, true)) {
        None
    } else if al_eq(pat, sym("_")) {
        true
    } else if symbolp(pat) {
        let vmap = xal_tenv_vmap(tenv);
        if ((!vmap.is_none()) && vmap.contains_key(pat) && (al_at(vmap.get(pat), 2)).is_none()) {
            None
        } else {
            true
        }
    } else if (pairp(pat) && al_truthy(&(xal_proper_list_p(pat))) && symbolp(head(pat))) {
        let smap = xal_tenv_smap(tenv);
        if ((!smap.is_none()) &&
            smap.contains_key(head(pat)) &&
            al_truthy(&(al_at(smap.get(head(pat)), 3)))) {
            xal_pat_list_irrefutable_p(tail(pat), tenv)
        } else {
            None
        }
    } else {
        None
    }
}

/// Returns the ADT variant name exhaustively covered by a pattern whose sub-patterns are all irrefutable.
pub fn xal_pat_top_ctor_covered(pat: Val, tenv: Val) -> Val {
    let vmap = xal_tenv_vmap(tenv);
    if (symbolp(pat) &&
        (!vmap.is_none()) &&
        vmap.contains_key(pat) &&
        (al_at(vmap.get(pat), 2)).is_none()) {
        al_at(vmap.get(pat), 1)
    } else if (pairp(pat) &&
        al_truthy(&(xal_proper_list_p(pat))) &&
        symbolp(head(pat)) &&
        (!vmap.is_none()) &&
        vmap.contains_key(head(pat)) &&
        al_truthy(&(xal_pat_list_irrefutable_p(tail(pat), tenv)))) {
        al_at(vmap.get(head(pat)), 1)
    } else {
        None
    }
}

/// Checks whether a set of covered variant names includes every constructor of an ADT.
pub fn xal_all_variants_covered_p(vs: Val, seen_ctors: Val) -> Val {
    if vs.is_none() {
        true
    } else if seen_ctors.contains_key(al_at(head(vs), 0)) {
        xal_all_variants_covered_p(tail(vs), seen_ctors)
    } else {
        None
    }
}

/// Tests whether remaining match clauses contain an unguarded catch-all arm for exhaustiveness checking.
pub fn xal_clauses_have_fallback_p(clauses: Val, tenv: Val) -> Val {
    if clauses.is_none() {
        None
    } else {
        let item = head(clauses);
        let cl = (if vecp(item) { al_at(item, 0) } else { item });
        let from_or = (if vecp(item) { al_at(item, 1) } else { None });
        let sr = xal_split_match_clause(cl);
        if ((!((al_at(sr, 0)).is_none())) && (al_at(sr, 2)).is_none()) {
            let p = al_at(sr, 1);
            if ((!(al_truthy(&(from_or)) && al_truthy(&(xal_pat_or_lit_t_p(p))))) &&
                (al_truthy(&(xal_pat_irrefutable_p(p, tenv))) || (al_eq(p, true) && pairp(clauses)))) {
                true
            } else {
                xal_clauses_have_fallback_p(tail(clauses), tenv)
            }
        } else {
            xal_clauses_have_fallback_p(tail(clauses), tenv)
        }
    }
}

/// Collects all ADT constructor names exhaustively matched by unguarded arms in a clause list.
pub fn xal_clauses_collect_top_ctors(clauses: Val, tenv: Val, m: Val) -> Val {
    if clauses.is_none() {
        m
    } else {
        let item = head(clauses);
        let cl = (if vecp(item) { al_at(item, 0) } else { item });
        let sr = xal_split_match_clause(cl);
        if ((!((al_at(sr, 0)).is_none())) && (al_at(sr, 2)).is_none()) {
            let vn = xal_pat_top_ctor_covered(al_at(sr, 1), tenv);
            xal_clauses_collect_top_ctors(tail(clauses), tenv, (if vn.is_none() { m } else { map_put(m, vn, true) }))
        } else {
            xal_clauses_collect_top_ctors(tail(clauses), tenv, m)
        }
    }
}

/// Filters previously seen guarded-arm constructors to those not covered by any later unguarded arm.
pub fn xal_filter_missing_unguarded(seen: Val, rem_ctors: Val, acc: Val) -> Val {
    if seen.is_none() {
        reverse(acc)
    } else {
        let item = head(seen);
        let vn = head(item);
        let cl = tail(item);
        xal_filter_missing_unguarded(tail(seen), rem_ctors, (if rem_ctors.contains_key(vn) { acc } else { cons(cl, acc) }))
    }
}

/// Lowers constructor fields, opening proof-carrying payloads and leaving ordinary fields unvalidated.
pub fn xal_typed_match_subpats(pats: Val, ftypes: Val, tp_env: Val, vt: Val, tenv: Val, acc: Val) -> Val {
    if (pats.is_none() && ftypes.is_none()) {
        cons(true, vec![reverse(acc), vt])
    } else if (pats.is_none() || ftypes.is_none()) {
        cons(None, None)
    } else {
        let smap = xal_tenv_smap(tenv);
        let dmap = xal_tenv_dmap(tenv);
        let fk = xal_field_type_kind_in(head(ftypes), tp_env, smap, dmap);
        xal_let_ok_or(
            xal_fail_cons,
            (pinfo(xal_t14_subpat(head(pats), fk, vt, tenv)))(),
            {
                let pstr = al_at(pinfo, 0);
                let vt1 = al_at(pinfo, 1);
                let seg = (if al_truthy(&(xal_str_contains_p(pstr, " "))) { concat("(", pstr, ")") } else { pstr });
                xal_typed_match_subpats(tail(pats), tail(ftypes), tp_env, vt1, tenv, cons(seg, acc))
            }
        )
    }
}

/// Compiles a typed Alien `match` pattern into native Lean pattern syntax and extends `vt` with bound vars. An
/// unvalidated (utd) scrutinee is matched on its stripped kind while variable binders keep the utd kind.
pub fn xal_typed_match_pat(pat: Val, expected_k: Val, vt: Val, tenv: Val, top_p: Val, is_last: Val) -> Val {
    xal_typed_match_pat_core(pat, xal_strip_utd(expected_k), expected_k, vt, tenv, top_p, is_last)
}

/// Is `pat` a literal match pattern (number, string, t/nil or a quoted datum)?
pub fn xal_literal_pat_p(pat: Val) -> Val {
    if pat.is_none() {
        true
    } else {
        if al_eq(pat, true) {
            true
        } else {
            if numberp(pat) {
                true
            } else {
                if stringp(pat) {
                    true
                } else {
                    (if pairp(pat) { xaln_tag_p(pat, sym("quote")) } else { None })
                }
            }
        }
    }
}

/// Pattern compiler behind xal-typed-match-pat: `expected-k` drives the structural checks, `bind-k` is the kind a
/// variable pattern binds (the possibly-unvalidated scrutinee kind).
pub fn xal_typed_match_pat_core(pat: Val, expected_k: Val, bind_k: Val, vt: Val, tenv: Val, top_p: Val, is_last: Val) -> Val {
    if (al_truthy(&(top_p)) &&
        (al_eq(pat, sym("_")) ||
            (al_eq(pat, true) && pairp(expected_k) && al_truthy(&(xaln_tag_p(expected_k, sym("data"))))))) {
        cons(true, vec!["_", vt])
    } else if (al_truthy(&(xal_utd_p(bind_k))) && al_truthy(&(xal_literal_pat_p(pat)))) {
        cons(None, None)
    } else if pat.is_none() {
        if (expected_k == sym("bool")) {
            cons(true, vec!["false", vt])
        } else {
            cons(None, None)
        }
    } else if al_eq(pat, true) {
        if (expected_k == sym("bool")) {
            cons(true, vec!["true", vt])
        } else {
            cons(None, None)
        }
    } else if numberp(pat) {
        if (expected_k == sym("int")) {
            cons(true, vec![xal_lean_int(pat), vt])
        } else {
            cons(None, None)
        }
    } else if stringp(pat) {
        if (expected_k == sym("str")) {
            cons(true, vec![xal_lean_bytes_pat(pat), vt])
        } else {
            cons(None, None)
        }
    } else if symbolp(pat) {
        let vmap = xal_tenv_vmap(tenv);
        if al_eq(pat, sym("_")) {
            cons(true, vec!["_", vt])
        } else if ((!vmap.is_none()) &&
            vmap.contains_key(pat) &&
            (al_at(vmap.get(pat), 2)).is_none() &&
            pairp(expected_k) &&
            al_truthy(&(xaln_tag_p(expected_k, sym("data")))) &&
            al_eq(head(tail(expected_k)), al_at(vmap.get(pat), 0))) {
            let vi = vmap.get(pat);
            cons(true, vec![concat(".", xal_lean_variant_ident(al_at(vi, 1))), vt])
        } else {
            cons(true, vec![xal_lean_var(pat), xal_vt_put_var(vt, pat, bind_k)])
        }
    } else if (pairp(pat) && al_truthy(&(xal_proper_list_p(pat))) && symbolp(head(pat))) {
        let hd = head(pat);
        let args = tail(pat);
        let vmap = xal_tenv_vmap(tenv);
        let smap = xal_tenv_smap(tenv);
        if (al_eq(hd, sym("quote")) && (xal_proper_list_len(args) == 1)) {
            let q = head(args);
            if (q.is_none() && (expected_k == sym("bool"))) {
                cons(true, vec!["false", vt])
            } else if (al_eq(q, true) && (expected_k == sym("bool"))) {
                cons(true, vec!["true", vt])
            } else if (numberp(q) && (expected_k == sym("int"))) {
                cons(true, vec![xal_lean_int(q), vt])
            } else if (stringp(q) && (expected_k == sym("str"))) {
                cons(true, vec![xal_lean_bytes_pat(q), vt])
            } else {
                cons(None, None)
            }
        } else if ((!vmap.is_none()) && vmap.contains_key(hd)) {
            let vi = vmap.get(hd);
            let tname = al_at(vi, 0);
            let vname = al_at(vi, 1);
            let fields = al_at(vi, 2);
            let ftypes = al_at(vi, 3);
            let tps = al_at(vi, 4);
            if (!(pairp(expected_k) &&
                al_truthy(&(xaln_tag_p(expected_k, sym("data")))) &&
                al_eq(head(tail(expected_k)), tname) &&
                (xal_proper_list_len(args) == xal_proper_list_len(fields)))) {
                cons(None, None)
            } else {
                let tp_env = xal_make_tp_env(tps, xal_kind_targs(expected_k), HashMap::new());
                xal_let_ok_or(
                    xal_fail_cons,
                    (sinfo(xal_typed_match_subpats(args, ftypes, tp_env, vt, tenv, None)))(),
                    {
                        let pstrs = al_at(sinfo, 0);
                        let vt1 = al_at(sinfo, 1);
                        let vn = xal_lean_variant_ident(vname);
                        let pstr = (if pstrs.is_none() { concat(".", vn) } else { concat(".", vn, " ", xal_join(pstrs, " ")) });
                        cons(true, vec![pstr, vt1])
                    }
                )
            }
        } else if (al_truthy(&(xal_utd_p(bind_k))) && (!smap.is_none()) && smap.contains_key(hd)) {
            cons(None, None)
        } else if ((!smap.is_none()) && smap.contains_key(hd) && al_truthy(&(al_at(smap.get(hd), 3)))) {
            let srec = smap.get(hd);
            let fields = al_at(srec, 1);
            let ftypes = al_at(srec, 2);
            let tps = al_at(srec, 4);
            if (!(pairp(expected_k) &&
                al_truthy(&(xaln_tag_p(expected_k, sym("struct")))) &&
                al_eq(head(tail(expected_k)), hd) &&
                (xal_proper_list_len(args) == xal_proper_list_len(fields)))) {
                cons(None, None)
            } else {
                let tp_env = xal_make_tp_env(tps, xal_kind_targs(expected_k), HashMap::new());
                xal_let_ok_or(
                    xal_fail_cons,
                    (sinfo(xal_typed_match_subpats(args, ftypes, tp_env, vt, tenv, None)))(),
                    {
                        let pstrs = al_at(sinfo, 0);
                        let vt1 = al_at(sinfo, 1);
                        cons(true, vec![concat("⟨", xal_join(pstrs, ", "), "⟩"), vt1])
                    }
                )
            }
        } else {
            cons(None, None)
        }
    } else {
        cons(None, None)
    }
}

/// Classifies a literal boolean pattern (`t`, `nil`, `'t`, `'nil`) for match exhaustiveness tracking.
pub fn xal_pat_bool_lit(pat: Val) -> Val {
    if pat.is_none() {
        sym("bool_false")
    } else if al_eq(pat, true) {
        sym("bool_true")
    } else if (pairp(pat) &&
        al_truthy(&(xal_proper_list_p(pat))) &&
        al_truthy(&(xaln_tag_p(pat, sym("quote")))) &&
        (xal_proper_list_len(pat) == 2)) {
        let q = head(tail(pat));
        if q.is_none() {
            sym("bool_false")
        } else if al_eq(q, true) {
            sym("bool_true")
        } else {
            None
        }
    } else {
        None
    }
}

/// Verifies that a typed `match` exhaustively covers its scrutinee (via wildcard, both bools, or all ADT variants).
pub fn xal_match_cov_complete_p(sk: Val, seen_ctors: Val, cov_wild: Val, tenv: Val) -> Val {
    if al_truthy(&(cov_wild)) {
        true
    } else if al_eq(sk, sym("bool")) {
        (seen_ctors.contains_key(sym("bool_true")) && seen_ctors.contains_key(sym("bool_false")))
    } else if (pairp(sk) && al_truthy(&(xaln_tag_p(sk, sym("data"))))) {
        let drec = xal_tenv_dmap(tenv).get(head(tail(sk)));
        (if (!drec.is_none()) { xal_all_variants_covered_p(al_at(drec, 1), seen_ctors) } else { None })
    } else {
        None
    }
}

/// True iff pattern `p` is catch-all-like (including inside `(or ...)` alternatives) for V-05 nested-payload checks.
pub fn xal_pat_wild_or_p(p: Val, tenv: Val) -> Val {
    if al_truthy(&(xal_pat_catch_all_like_p(p, tenv))) {
        true
    } else if (pairp(p) && al_truthy(&(xal_proper_list_p(p))) && al_truthy(&(xaln_tag_p(p, sym("or"))))) {
        xal_pats_any_wild_or_p(tail(p), tenv)
    } else {
        None
    }
}

/// True iff any pattern in `ps` satisfies `xal-pat-wild-or-p`.
pub fn xal_pats_any_wild_or_p(ps: Val, tenv: Val) -> Val {
    if (!pairp(ps)) {
        None
    } else if al_truthy(&(xal_pat_wild_or_p(head(ps), tenv))) {
        true
    } else {
        xal_pats_any_wild_or_p(tail(ps), tenv)
    }
}

/// True iff pattern `p` is a refutable ADT/struct constructor pattern (directly or inside `(or ...)`).
pub fn xal_pat_ctor_refut_p(p: Val, tenv: Val) -> Val {
    let vmap = xal_tenv_vmap(tenv);
    let smap = xal_tenv_smap(tenv);
    if (symbolp(p) &&
        (!p.is_none()) &&
        (!vmap.is_none()) &&
        vmap.contains_key(p) &&
        (al_at(vmap.get(p), 2)).is_none()) {
        true
    } else if (pairp(p) && al_truthy(&(xal_proper_list_p(p))) && al_truthy(&(xaln_tag_p(p, sym("or"))))) {
        xal_pats_any_ctor_refut_p(tail(p), tenv)
    } else if (pairp(p) &&
        al_truthy(&(xal_proper_list_p(p))) &&
        symbolp(head(p)) &&
        (((!vmap.is_none()) && vmap.contains_key(head(p))) ||
            ((!smap.is_none()) && smap.contains_key(head(p))))) {
        true
    } else {
        None
    }
}

/// True iff any pattern in `ps` is a refutable ADT/struct constructor pattern.
pub fn xal_pats_any_ctor_refut_p(ps: Val, tenv: Val) -> Val {
    if (!pairp(ps)) {
        None
    } else if al_truthy(&(xal_pat_ctor_refut_p(head(ps), tenv))) {
        true
    } else {
        xal_pats_any_ctor_refut_p(tail(ps), tenv)
    }
}

/// Pre-scan nested constructor sub-patterns inside `pat`, threading `marks` left-to-right across `(or ...)` alternatives.
pub fn xal_prescan_nested_pat(pat: Val, tenv: Val, marks: Val) -> Val {
    let vmap = xal_tenv_vmap(tenv);
    let smap = xal_tenv_smap(tenv);
    if (pairp(pat) &&
        al_truthy(&(xal_proper_list_p(pat))) &&
        symbolp(head(pat)) &&
        (((!vmap.is_none()) && vmap.contains_key(head(pat))) ||
            ((!smap.is_none()) && smap.contains_key(head(pat))))) {
        xal_prescan_ctor_args(head(pat).to_string(), tail(pat), 0, tenv, marks)
    } else {
        cons(true, marks)
    }
}

/// Pre-scan one constructor argument at key `k = "ctor:idx"`, walking nested `(or ...)` alternatives sequentially.
pub fn xal_prescan_ctor_arg(k: Val, a: Val, tenv: Val, marks: Val) -> Val {
    if (pairp(a) && al_truthy(&(xal_proper_list_p(a))) && al_truthy(&(xaln_tag_p(a, sym("or"))))) {
        xal_prescan_arg_or(k, tail(a), tenv, marks)
    } else if (marks.contains_key(k) && al_truthy(&(xal_pat_wild_or_p(a, tenv)))) {
        cons(None, true)
    } else {
        let r = xal_prescan_nested_pat(a, tenv, marks);
        if head(r).is_none() {
            r
        } else {
            cons(
                true,
                (if al_truthy(&(xal_pat_ctor_refut_p(a, tenv))) { map_put(tail(r), k, true) } else { tail(r) })
            )
        }
    }
}

/// Walk alternatives of a nested `(or ...)` inside a constructor argument, updating `marks` after each alternative.
pub fn xal_prescan_arg_or(k: Val, alts: Val, tenv: Val, marks: Val) -> Val {
    if (!pairp(alts)) {
        cons(true, marks)
    } else {
        let r = xal_prescan_ctor_arg(k, head(alts), tenv, marks);
        if head(r).is_none() {
            r
        } else {
            xal_prescan_arg_or(k, tail(alts), tenv, tail(r))
        }
    }
}

/// Walk constructor sub-patterns `args` left-to-right, rejecting marked catch-alls and updating `marks`.
pub fn xal_prescan_ctor_args(cname: Val, args: Val, idx: Val, tenv: Val, marks: Val) -> Val {
    if (!pairp(args)) {
        cons(true, marks)
    } else {
        let k = concat(cname, concat(":", idx.to_string()));
        let r = xal_prescan_ctor_arg(k, head(args), tenv, marks);
        if head(r).is_none() {
            r
        } else {
            xal_prescan_ctor_args(cname, tail(args), al_wrap((idx + 1)), tenv, tail(r))
        }
    }
}

/// Pre-scan one top-level clause pattern, threading `marks` sequentially across top-level `(or ...)` alternatives.
pub fn xal_prescan_top_pat(pat: Val, tenv: Val, marks: Val) -> Val {
    if (pairp(pat) && al_truthy(&(xal_proper_list_p(pat))) && al_truthy(&(xaln_tag_p(pat, sym("or"))))) {
        xal_prescan_top_or(tail(pat), tenv, marks)
    } else if ((marks.len() > 0) && al_truthy(&(xal_pat_wild_or_p(pat, tenv)))) {
        cons(None, true)
    } else {
        xal_prescan_nested_pat(pat, tenv, marks)
    }
}

/// Walk top-level `(or ...)` alternatives sequentially so later catch-alls after refutable patterns fail closed.
pub fn xal_prescan_top_or(alts: Val, tenv: Val, marks: Val) -> Val {
    if (!pairp(alts)) {
        cons(true, marks)
    } else {
        let r = xal_prescan_top_pat(head(alts), tenv, marks);
        if head(r).is_none() {
            r
        } else {
            xal_prescan_top_or(tail(alts), tenv, tail(r))
        }
    }
}

/// Return t iff a match clause list has a catch-all arm (outer, nested, or later inside an `(or ...)`) after a refutable
/// nested ADT/struct pattern over an unvalidated payload, which forged payloads can reach at runtime contrary to Lean.
pub fn xal_match_has_unsafe_nested_catchall_p(clauses: Val, tenv: Val, marks: Val) -> Val {
    if clauses.is_none() {
        None
    } else {
        let item = head(clauses);
        let cl = (if vecp(item) { al_at(item, 0) } else { item });
        let sr = xal_split_match_clause(cl);
        if ((al_at(sr, 0)).is_none() || (al_at(sr, 4)).is_none()) {
            None
        } else {
            let r = xal_prescan_top_pat(al_at(sr, 1), tenv, marks);
            if head(r).is_none() {
                true
            } else {
                xal_match_has_unsafe_nested_catchall_p(tail(clauses), tenv, tail(r))
            }
        }
    }
}

/// Resolve each constructor field type list under `tp-env` for eta-retyping compatibility checks.
pub fn xal_eta_field_kinds(ftypes: Val, tp_env: Val, tenv: Val, acc: Val) -> Val {
    if ftypes.is_none() {
        cons(true, reverse(acc))
    } else {
        let fk = xal_field_type_kind_in(head(ftypes), tp_env, xal_tenv_smap(tenv), xal_tenv_dmap(tenv));
        if fk.is_none() {
            cons(None, None)
        } else {
            xal_eta_field_kinds(tail(ftypes), tp_env, tenv, cons(fk, acc))
        }
    }
}

/// Check that every constructor sub-pattern is `_` or a variable symbol (no nested constructors/literals), returning
/// Lean binder identifiers (generating `__xal_rc<idx>` for `_`).
pub fn xal_eta_flat_binders(args: Val, idx: Val, vmap: Val, acc: Val) -> Val {
    if args.is_none() {
        cons(true, reverse(acc))
    } else {
        let a = head(args);
        if al_eq(a, sym("_")) {
            xal_eta_flat_binders(tail(args), al_wrap((idx + 1)), vmap, cons(concat("__xal_rc", idx.to_string()), acc))
        } else if (symbolp(a) &&
            (!a.is_none()) &&
            (!(al_eq(a, true))) &&
            (!((!vmap.is_none()) && vmap.contains_key(a) && (al_at(vmap.get(a), 2)).is_none()))) {
            xal_eta_flat_binders(tail(args), al_wrap((idx + 1)), vmap, cons(xal_lean_var(a), acc))
        } else {
            cons(None, None)
        }
    }
}

/// When a type-changing ADT match arm `((C p1..pk) scrut)` returns the scrutinee directly (e.g. hygienic `let-result`
/// / `let-some`) and `C`'s field types are identical under both `bk` and `ret-k`, emit the eta-equivalent Lean
/// constructor arm `(cons pstr bstr)` (`| .C b0.. => (D.C b0.. : D T1..Tn)`) so Lean 4 typechecks the retyping.
pub fn xal_typed_match_ctor_eta(pat: Val, body: Val, orig_scrut: Val, bk: Val, ret_k: Val, tenv: Val) -> Val {
    if (!(pairp(bk) &&
        al_truthy(&(xaln_tag_p(bk, sym("data")))) &&
        pairp(ret_k) &&
        al_truthy(&(xaln_tag_p(ret_k, sym("data")))) &&
        al_eq(head(tail(bk)), head(tail(ret_k))) &&
        (!(bk == ret_k)) &&
        pairp(body) &&
        tail(body).is_none() &&
        symbolp(head(body)) &&
        symbolp(orig_scrut) &&
        al_eq(head(body), orig_scrut) &&
        (member(orig_scrut, xal_collect_pat_vars(pat, xal_tenv_vmap(tenv), None))).is_none())) {
        None
    } else {
        let vmap = xal_tenv_vmap(tenv);
        let hd = (if (pairp(pat) && al_truthy(&(xal_proper_list_p(pat))) && symbolp(head(pat))) { head(pat) } else { (if (symbolp(pat) && (!pat.is_none())) { pat } else { None }) });
        let args = (if pairp(pat) { tail(pat) } else { None });
        if (hd.is_none() || vmap.is_none() || (!vmap.contains_key(hd))) {
            None
        } else {
            let vi = vmap.get(hd);
            let tname = al_at(vi, 0);
            let vname = al_at(vi, 1);
            let fields = al_at(vi, 2);
            let ftypes = al_at(vi, 3);
            let tps = al_at(vi, 4);
            if (!(al_eq(tname, head(tail(bk))) && (xal_proper_list_len(args) == xal_proper_list_len(fields)))) {
                None
            } else {
                let tp_b = xal_make_tp_env(tps, xal_kind_targs(bk), HashMap::new());
                let tp_r = xal_make_tp_env(tps, xal_kind_targs(ret_k), HashMap::new());
                let fkb = xal_eta_field_kinds(ftypes, tp_b, tenv, None);
                let fkr = xal_eta_field_kinds(ftypes, tp_r, tenv, None);
                let bnds = xal_eta_flat_binders(args, 0, vmap, None);
                if (!(al_truthy(&(head(fkb))) &&
                    al_truthy(&(head(fkr))) &&
                    (tail(fkb) == tail(fkr)) &&
                    al_truthy(&(head(bnds))))) {
                    None
                } else {
                    let vn = xal_lean_variant_ident(vname);
                    let tn = xal_lean_type_ident(tname);
                    let cname = concat(tn, ".", vn);
                    let bs = tail(bnds);
                    let pstr = (if bs.is_none() { concat(".", vn) } else { concat(".", vn, " ", xal_join(bs, " ")) });
                    let app = (if bs.is_none() { cname } else { concat(cname, " ", xal_join(bs, " ")) });
                    let bstr = concat("(", app, " : ", xal_kind_lean_type(ret_k), ")");
                    cons(pstr, bstr)
                }
            }
        }
    }
}

/// Inserts every symbol in a list into a map for O(1) binder-shadowing checks.
pub fn xal_syms_to_map(syms: Val, acc: Val) -> Val {
    if syms.is_none() {
        acc
    } else {
        xal_syms_to_map(tail(syms), map_put(acc, head(syms), true))
    }
}

/// Iteratively tests whether any expression in a worklist mentions a symbol present in `sym-set`.
pub fn xal_expr_mentions_any_sym_work(work: Val, sym_set: Val) -> Val {
    if work.is_none() {
        None
    } else {
        let cur = head(work);
        let rem = tail(work);
        if symbolp(cur) {
            if sym_set.contains_key(cur) {
                true
            } else {
                xal_expr_mentions_any_sym_work(rem, sym_set)
            }
        } else if pairp(cur) {
            xal_expr_mentions_any_sym_work(cons(head(cur), cons(tail(cur), rem)), sym_set)
        } else {
            xal_expr_mentions_any_sym_work(rem, sym_set)
        }
    }
}

/// Tests whether any clause in a tagged `match` clause list carries a `:when` guard.
pub fn xal_match_clauses_have_guard_p(clauses: Val) -> Val {
    if clauses.is_none() {
        None
    } else {
        let item = head(clauses);
        let cl = (if vecp(item) { al_at(item, 0) } else { item });
        let sr = xal_split_match_clause(cl);
        if ((!((al_at(sr, 0)).is_none())) && (!((al_at(sr, 2)).is_none()))) {
            true
        } else {
            xal_match_clauses_have_guard_p(tail(clauses))
        }
    }
}

/// Tests whether any clause pattern in a tagged `match` clause list binds `sym` (shadowing a symbol scrutinee).
pub fn xal_match_clauses_bind_sym_p(clauses: Val, sym_2: Val, vmap: Val) -> Val {
    if clauses.is_none() {
        None
    } else {
        let item = head(clauses);
        let cl = (if vecp(item) { al_at(item, 0) } else { item });
        let sr = xal_split_match_clause(cl);
        if ((!((al_at(sr, 0)).is_none())) &&
            (!((member(sym_2, xal_collect_pat_vars(al_at(sr, 1), vmap, None))).is_none()))) {
            true
        } else {
            xal_match_clauses_bind_sym_p(tail(clauses), sym_2, vmap)
        }
    }
}

/// Repeats pattern `x` `n` times for Maranget wildcard specialization rows.
pub fn xal_repeat_pat(n: Val, x: Val, acc: Val) -> Val {
    if (n <= 0) {
        acc
    } else {
        xal_repeat_pat(al_wrap((n - 1)), x, cons(x, acc))
    }
}

/// Extracts the first pattern of every matrix row.
pub fn xal_map_car_pats(rows: Val, acc: Val) -> Val {
    if rows.is_none() {
        reverse(acc)
    } else {
        xal_map_car_pats(tail(rows), cons(head(head(rows)), acc))
    }
}

/// Finds the first ADT type referenced in a column of patterns.
pub fn xal_first_adt_in_pats(pats: Val, vmap: Val) -> Val {
    if pats.is_none() {
        None
    } else {
        let a = xal_pat_adt_type(head(pats), vmap);
        if (!a.is_none()) {
            a
        } else {
            xal_first_adt_in_pats(tail(pats), vmap)
        }
    }
}

/// Checks whether any row in a pattern matrix has exclusively irrefutable field patterns.
pub fn xal_any_all_irref_row_p(rows: Val, tenv: Val) -> Val {
    if rows.is_none() {
        None
    } else if al_truthy(&(xal_pat_list_irrefutable_p(head(rows), tenv))) {
        true
    } else {
        xal_any_all_irref_row_p(tail(rows), tenv)
    }
}

/// Specializes a pattern matrix on column-0 ADT constructor `vn` of arity `nf`.
pub fn xal_spec_rows_ctor(vn: Val, nf: Val, rows: Val, tenv: Val, acc: Val) -> Val {
    if rows.is_none() {
        reverse(acc)
    } else {
        let row = head(rows);
        let p0 = head(row);
        let rest = tail(row);
        if ((nf == 0) && al_eq(p0, vn)) {
            xal_spec_rows_ctor(vn, nf, tail(rows), tenv, cons(rest, acc))
        } else if (pairp(p0) && al_eq(head(p0), vn) && (xal_proper_list_len(tail(p0)) == nf)) {
            xal_spec_rows_ctor(vn, nf, tail(rows), tenv, cons(xal_append_fast(tail(p0), rest), acc))
        } else if al_truthy(&(xal_pat_irrefutable_p(p0, tenv))) {
            xal_spec_rows_ctor(vn, nf, tail(rows), tenv, cons(xal_append_fast(xal_repeat_pat(nf, sym("_"), None), rest), acc))
        } else {
            xal_spec_rows_ctor(vn, nf, tail(rows), tenv, acc)
        }
    }
}

/// Filters matrix rows to those with an irrefutable column-0 pattern, dropping column 0.
pub fn xal_filter_irref_col0(rows: Val, tenv: Val, acc: Val) -> Val {
    if rows.is_none() {
        reverse(acc)
    } else {
        let row = head(rows);
        if al_truthy(&(xal_pat_irrefutable_p(head(row), tenv))) {
            xal_filter_irref_col0(tail(rows), tenv, cons(tail(row), acc))
        } else {
            xal_filter_irref_col0(tail(rows), tenv, acc)
        }
    }
}

/// Verifies that every variant of an ADT has an exhaustive specialized pattern matrix.
pub fn xal_all_variants_rows_cov_p(vlist: Val, rows: Val, tenv: Val, depth: Val) -> Val {
    if vlist.is_none() {
        true
    } else {
        let v = head(vlist);
        let vn = al_at(v, 0);
        let nf = xal_proper_list_len(al_at(v, 1));
        let srows = xal_spec_rows_ctor(vn, nf, rows, tenv, None);
        if al_truthy(&(xal_subpat_rows_exhaustive_p(srows, tenv, al_wrap((depth + 1))))) {
            xal_all_variants_rows_cov_p(tail(vlist), rows, tenv, depth)
        } else {
            None
        }
    }
}

/// Recursively checks whether a multi-column pattern matrix is exhaustive over nested ADTs (depth capped at 12).
pub fn xal_subpat_rows_exhaustive_p(rows: Val, tenv: Val, depth: Val) -> Val {
    if ((depth > 12) || rows.is_none()) {
        None
    } else if head(rows).is_none() {
        true
    } else if al_truthy(&(xal_any_all_irref_row_p(rows, tenv))) {
        true
    } else {
        let col0 = xal_map_car_pats(rows, None);
        let dname = xal_first_adt_in_pats(col0, xal_tenv_vmap(tenv));
        let dmap = xal_tenv_dmap(tenv);
        if ((!dname.is_none()) && (!dmap.is_none()) && dmap.contains_key(dname)) {
            xal_all_variants_rows_cov_p(al_at(dmap.get(dname), 1), rows, tenv, depth)
        } else {
            xal_subpat_rows_exhaustive_p(xal_filter_irref_col0(rows, tenv, None), tenv, al_wrap((depth + 1)))
        }
    }
}

/// Wraps a list of single-column patterns into 1-column matrix rows for `xal-subpat-rows-exhaustive-p`.
pub fn xal_pats_to_rows(pats: Val, acc: Val) -> Val {
    if pats.is_none() {
        reverse(acc)
    } else {
        xal_pats_to_rows(tail(pats), cons(vec![head(pats)], acc))
    }
}

/// Returns t iff a list of unguarded patterns exhausts ADT `dname` via nested constructor specialization.
pub fn xal_adt_pats_exhaustive_p(dname: Val, pats: Val, tenv: Val) -> Val {
    let dmap = xal_tenv_dmap(tenv);
    if (!dname.is_none()) {
        if (!dmap.is_none()) {
            if dmap.contains_key(dname) {
                xal_all_variants_rows_cov_p(al_at(dmap.get(dname), 1), xal_pats_to_rows(pats, None), tenv, 0)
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

/// Wraps any preceding unguarded arms `acc` around a guarded tail expression `gexpr`, omitting `| _ =>` when `acc`
/// already covers every value of `bk`.
pub fn xal_typed_match_wrap_acc(acc: Val, scrut_str: Val, bk: Val, syn_ctors: Val, syn_wild: Val, tenv: Val, gexpr: Val) -> Val {
    if acc.is_none() {
        gexpr
    } else if al_truthy(&(xal_match_cov_complete_p(bk, syn_ctors, syn_wild, tenv))) {
        concat("(match ", scrut_str, " with ", xal_join(reverse(acc), " "), ")")
    } else {
        concat("(match ", scrut_str, " with ", xal_join(reverse(cons(concat("| _ => ", gexpr), acc)), " "), ")")
    }
}

/// Lowers the pattern alternatives of a guarded `(or ...)` clause into nested Lean `match` arms whose guard-failure
/// and pattern-exhaustion paths both invoke hoisted `__xal_fall ()`.
pub fn xal_typed_match_guard_alts(alts: Val, from_or: Val, guard: Val, body: Val, scrut_str: Val, sk: Val, bk: Val, vt: Val, tsigs: Val, tenv: Val, ret_k: Val) -> Val {
    if alts.is_none() {
        if ret_k.is_none() {
            cons(None, None)
        } else {
            cons(ret_k, "__xal_fall ()")
        }
    } else {
        let pat = head(alts);
        let is_or_t_else = (if al_truthy(&(from_or)) { xal_pat_or_lit_t_p(pat) } else { None });
        if ((al_truthy(&(is_or_t_else)) && pairp(bk) && al_truthy(&(xaln_tag_p(bk, sym("data"))))) ||
            (al_truthy(&(xal_utd_p(sk))) &&
                pairp(bk) &&
                (al_truthy(&(xaln_tag_p(bk, sym("data")))) || al_truthy(&(xaln_tag_p(bk, sym("struct"))))) &&
                al_truthy(&(xal_pat_catch_all_like_p(pat, tenv))))) {
            cons(None, None)
        } else {
            xal_let_ok_or(
                xal_fail_cons,
                (pinfo(xal_typed_match_pat(pat, sk, vt, tenv, (!al_truthy(&(from_or))), None)))(),
                {
                    let pstr = al_at(pinfo, 0);
                    let vt1 = al_at(pinfo, 1);
                    let irref = (if al_truthy(&(is_or_t_else)) { None } else { xal_pat_irrefutable_p(pat, tenv) });
                    let gr = xal_typed_expr(guard, vt1, tsigs, tenv, true, sym("bool"));
                    let vt_body = xal_vt_add_nz_from_pred(guard, vt1);
                    let br = xal_typed_progn(body, vt_body, tsigs, tenv, ret_k);
                    let jk = (if br.is_none() { None } else { (if ret_k.is_none() { head(br) } else { xal_kind_join(ret_k, head(br)) }) });
                    if ((!al_truthy(&(xal_boolish_p(gr)))) || jk.is_none()) {
                        cons(None, None)
                    } else {
                        let cv = (if al_eq(bk, sym("bool")) { xal_pat_bool_lit(pat) } else { (if (al_eq(pat, true) && pairp(bk) && al_eq(head(bk), sym("data"))) { None } else { xal_pat_top_ctor_covered(pat, tenv) }) });
                        let is_wild_syn = if al_truthy(&(irref)) {
                            irref
                        } else {
                            ((!al_truthy(&(from_or))) && (al_eq(pat, true) && (pairp(bk) && al_eq(head(bk), sym("data")))))
                        };
                        let single_cov = xal_match_cov_complete_p(bk, (if cv.is_none() { HashMap::new() } else { map_put(HashMap::new(), cv, true) }), is_wild_syn, tenv);
                        let garm = concat("| ", pstr, " => (if _h_wg : ", tail(gr), " then ", tail(br), " else __xal_fall ())");
                        let rest_r = xal_typed_match_guard_alts(tail(alts), from_or, guard, body, scrut_str, sk, bk, vt, tsigs, tenv, jk);
                        if head(rest_r).is_none() {
                            cons(None, None)
                        } else if al_truthy(&(single_cov)) {
                            cons(head(rest_r), concat("(match ", scrut_str, " with ", garm, ")"))
                        } else {
                            cons(head(rest_r), concat("(match ", scrut_str, " with ", garm, " | _ => ", tail(rest_r), ")"))
                        }
                    }
                }
            )
        }
    }
}

/// Lowers the clauses a failed guarded arm continues with into an exhaustive Lean expression; for an ADT scrutinee
/// without a fallback, earlier unguarded constructor arms they miss are re-added so the nested match stays exhaustive.
pub fn xal_typed_match_rem_expr(rem0: Val, bk: Val, seen_ung: Val, scrut_str: Val, orig_scrut: Val, sk: Val, vt: Val, tsigs: Val, tenv: Val, rk: Val) -> Val {
    let rem_cls = if (pairp(bk) &&
            al_eq(head(bk), sym("data")) &&
            (!(al_truthy(&(xal_clauses_have_fallback_p(rem0, tenv)))))) {
        {
            let rct = xal_clauses_collect_top_ctors(rem0, tenv, HashMap::new());
            xal_append_fast(xal_filter_missing_unguarded(reverse(seen_ung), rct, None), rem0)
        }
    } else {
        rem0
    };
    xal_typed_match_clauses_with(rem_cls, scrut_str, orig_scrut, sk, vt, tsigs, tenv, rk, None, HashMap::new(), None, None, HashMap::new(), None, None)
}

/// Track exhaustiveness and avoid emitting redundant constructors while lowering unguarded arms.
// local
fn xal_typed_match_unguarded_arm(clauses: Val, scrut_str: Val, orig_scrut: Val, sk: Val, vt: Val, tsigs: Val, tenv: Val, ret_k: Val, acc: Val, seen_ctors: Val, seen_ung: Val, cov_wild: Val, syn_ctors: Val, syn_wild: Val, ung_pats: Val, bk: Val, pat: Val, body: Val, from_or: Val, is_last: Val, item: Val) -> Val {
    let is_or_t_else = (if al_truthy(&(from_or)) { xal_pat_or_lit_t_p(pat) } else { None });
    if ((al_truthy(&(is_or_t_else)) && pairp(bk) && al_truthy(&(xaln_tag_p(bk, sym("data"))))) ||
        (al_truthy(&(xal_utd_p(sk))) &&
            pairp(bk) &&
            (al_truthy(&(xaln_tag_p(bk, sym("data")))) || al_truthy(&(xaln_tag_p(bk, sym("struct"))))) &&
            al_truthy(&(xal_pat_catch_all_like_p(pat, tenv))))) {
        cons(None, None)
    } else {
        xal_let_ok_or(
            xal_fail_cons,
            (pinfo(xal_typed_match_pat(pat, sk, vt, tenv, (!al_truthy(&(from_or))), is_last)))(),
            {
                let pstr = al_at(pinfo, 0);
                let vt1 = al_at(pinfo, 1);
                let irref = (if al_truthy(&(is_or_t_else)) { None } else { xal_pat_irrefutable_p(pat, tenv) });
                let eta = xal_typed_match_ctor_eta(pat, body, orig_scrut, bk, ret_k, tenv);
                let pstr_use = (if eta.is_none() { pstr } else { head(eta) });
                let br = if eta.is_none() {
                    xal_typed_progn(body, vt1, tsigs, tenv, ret_k)
                } else {
                    cons(ret_k, tail(eta))
                };
                let jk = (if br.is_none() { None } else { (if ret_k.is_none() { head(br) } else { xal_kind_join(ret_k, head(br)) }) });
                if jk.is_none() {
                    cons(None, None)
                } else {
                    let rk = jk;
                    let arm = concat("| ", pstr_use, " => ", tail(br));
                    let is_wild_cov = if al_truthy(&(irref)) {
                        irref
                    } else {
                        ((!al_truthy(&(from_or))) && (al_eq(pat, true) && (pairp(bk) && al_eq(head(bk), sym("data")))))
                    };
                    let cv = (if al_eq(bk, sym("bool")) { xal_pat_bool_lit(pat) } else { (if (al_eq(pat, true) && pairp(bk) && al_eq(head(bk), sym("data"))) { None } else { xal_pat_top_ctor_covered(pat, tenv) }) });
                    let sc2 = (if cv.is_none() { seen_ctors } else { map_put(seen_ctors, cv, true) });
                    let syc2 = (if cv.is_none() { syn_ctors } else { map_put(syn_ctors, cv, true) });
                    let su2 = (if cv.is_none() { seen_ung } else { cons(cons(cv, item), seen_ung) });
                    let prev_all_syn = if (!acc.is_none()) {
                        al_or(
                            xal_match_cov_complete_p(bk, syn_ctors, syn_wild, tenv),
                            || if pairp(bk) {
                                if al_truthy(&(xaln_tag_p(bk, sym("data")))) {
                                    xal_adt_pats_exhaustive_p(head(tail(bk)), reverse(ung_pats), tenv)
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        )
                    } else {
                        None
                    };
                    let dup_ctor = ((!cv.is_none()) && syn_ctors.contains_key(cv));
                    let acc2 = (if (al_truthy(&(prev_all_syn)) || al_truthy(&(dup_ctor))) { acc } else { cons(arm, acc) });
                    xal_typed_match_clauses_with(tail(clauses), scrut_str, orig_scrut, sk, vt, tsigs, tenv, rk, acc2, sc2, su2, (if al_truthy(&(cov_wild)) { cov_wild } else { is_wild_cov }), syc2, (if al_truthy(&(syn_wild)) { syn_wild } else { is_wild_cov }), cons(pat, ung_pats))
                }
            }
        )
    }
}

/// Lower a guarded arm, refining fallthrough only when the guard has no bound variables.
// local
fn xal_typed_match_guarded_arm(clauses: Val, scrut_str: Val, orig_scrut: Val, sk: Val, vt: Val, tsigs: Val, tenv: Val, ret_k: Val, acc: Val, seen_ung: Val, syn_ctors: Val, syn_wild: Val, ung_pats: Val, bk: Val, pat: Val, guard: Val, body: Val, from_or: Val) -> Val {
    let is_or_t_else = (if al_truthy(&(from_or)) { xal_pat_or_lit_t_p(pat) } else { None });
    let rem0 = tail(clauses);
    if (rem0.is_none() ||
        (al_truthy(&(is_or_t_else)) && pairp(bk) && al_truthy(&(xaln_tag_p(bk, sym("data"))))) ||
        (al_truthy(&(xal_utd_p(sk))) &&
            pairp(bk) &&
            (al_truthy(&(xaln_tag_p(bk, sym("data")))) || al_truthy(&(xaln_tag_p(bk, sym("struct"))))) &&
            al_truthy(&(xal_pat_catch_all_like_p(pat, tenv))))) {
        cons(None, None)
    } else {
        xal_let_ok_or(
            xal_fail_cons,
            (pinfo(xal_typed_match_pat(pat, sk, vt, tenv, (!al_truthy(&(from_or))), None)))(),
            {
                let pstr = al_at(pinfo, 0);
                let vt1 = al_at(pinfo, 1);
                let irref = (if al_truthy(&(is_or_t_else)) { None } else { xal_pat_irrefutable_p(pat, tenv) });
                let gr = xal_typed_expr(guard, vt1, tsigs, tenv, true, sym("bool"));
                let vt_body = xal_vt_add_nz_from_pred(guard, vt1);
                let br = xal_typed_progn(body, vt_body, tsigs, tenv, ret_k);
                let jk = (if br.is_none() { None } else { (if ret_k.is_none() { head(br) } else { xal_kind_join(ret_k, head(br)) }) });
                if ((!al_truthy(&(xal_boolish_p(gr)))) || jk.is_none()) {
                    cons(None, None)
                } else {
                    let pvars = (if al_truthy(&(irref)) { xal_collect_pat_vars(pat, xal_tenv_vmap(tenv), None) } else { None });
                    let safe_vt_rem = if al_truthy(&(irref)) {
                        (
                            pvars.is_none() ||
                            (!(al_truthy(&(xal_expr_mentions_any_sym_work(vec![guard], xal_syms_to_map(pvars, HashMap::new()))))))
                        )
                    } else {
                        None
                    };
                    let vt_rem = if al_truthy(&(safe_vt_rem)) {
                        xal_vt_add_nz_from_pred(vec![sym("not"), guard], vt)
                    } else {
                        vt
                    };
                    let rr = xal_typed_match_rem_expr(rem0, bk, seen_ung, scrut_str, orig_scrut, sk, vt_rem, tsigs, tenv, jk);
                    if head(rr).is_none() {
                        cons(None, None)
                    } else {
                        let kres = xal_kind_join(jk, head(rr));
                        if kres.is_none() {
                            cons(None, None)
                        } else {
                            let fall_ty = xal_kind_lean_type(xal_strip_utd(kres));
                            let garm = concat("| ", pstr, " => (if _h_wg : ", tail(gr), " then ", tail(br), " else __xal_fall ())");
                            let cv = (if al_eq(bk, sym("bool")) { xal_pat_bool_lit(pat) } else { (if (al_eq(pat, true) && pairp(bk) && al_eq(head(bk), sym("data"))) { None } else { xal_pat_top_ctor_covered(pat, tenv) }) });
                            let is_wild_syn = if al_truthy(&(irref)) {
                                irref
                            } else {
                                ((!al_truthy(&(from_or))) && (al_eq(pat, true) && (pairp(bk) && al_eq(head(bk), sym("data")))))
                            };
                            let prev_all_syn = if (!acc.is_none()) {
                                al_or(
                                    xal_match_cov_complete_p(bk, syn_ctors, syn_wild, tenv),
                                    || if pairp(bk) {
                                        if al_truthy(&(xaln_tag_p(bk, sym("data")))) {
                                            xal_adt_pats_exhaustive_p(head(tail(bk)), reverse(ung_pats), tenv)
                                        } else {
                                            None
                                        }
                                    } else {
                                        None
                                    }
                                )
                            } else {
                                None
                            };
                            if al_truthy(&(prev_all_syn)) {
                                cons(kres, concat("(match ", scrut_str, " with ", xal_join(reverse(acc), " "), ")"))
                            } else if ((!cv.is_none()) && syn_ctors.contains_key(cv)) {
                                let inner = concat("(let __xal_fall : Unit → ", fall_ty, " := fun (_ : Unit) => ", tail(rr), "; (match ", scrut_str, " with ", garm, " | _ => __xal_fall ()))");
                                cons(kres, xal_typed_match_wrap_acc(acc, scrut_str, bk, syn_ctors, syn_wild, tenv, inner))
                            } else {
                                let syc2 = (if cv.is_none() { syn_ctors } else { map_put(syn_ctors, cv, true) });
                                let all_syn = xal_match_cov_complete_p(bk, syc2, (if al_truthy(&(syn_wild)) { syn_wild } else { is_wild_syn }), tenv);
                                let arms = if al_truthy(&(all_syn)) {
                                    reverse(cons(garm, acc))
                                } else {
                                    reverse(cons("| _ => __xal_fall ()", cons(garm, acc)))
                                };
                                cons(
                                    kres,
                                    concat("(let __xal_fall : Unit → ", fall_ty, " := fun (_ : Unit) => ", tail(rr), "; (match ", scrut_str, " with ", xal_join(arms, " "), "))")
                                )
                            }
                        }
                    }
                }
            }
        )
    }
}

/// Lower a guarded or-pattern and hoist its shared fallthrough outside all alternatives.
// local
fn xal_typed_match_guarded_or(clauses: Val, scrut_str: Val, orig_scrut: Val, sk: Val, vt: Val, tsigs: Val, tenv: Val, ret_k: Val, acc: Val, seen_ung: Val, syn_ctors: Val, syn_wild: Val, bk: Val, pat: Val, guard: Val, body: Val, top_or: Val) -> Val {
    let alts = if al_truthy(&(top_or)) {
        xal_or_pat_flat_alts(tail(pat), None)
    } else {
        xal_dist_pat_or(pat, 64)
    };
    let rem0 = tail(clauses);
    if (alts.is_none() || rem0.is_none()) {
        cons(None, None)
    } else {
        let gr_res = xal_typed_match_guard_alts(alts, true, guard, body, scrut_str, sk, bk, vt, tsigs, tenv, ret_k);
        if head(gr_res).is_none() {
            cons(None, None)
        } else {
            let gk = head(gr_res);
            let rr = xal_typed_match_rem_expr(rem0, bk, seen_ung, scrut_str, orig_scrut, sk, vt, tsigs, tenv, gk);
            if head(rr).is_none() {
                cons(None, None)
            } else {
                let kres = xal_kind_join(gk, head(rr));
                if kres.is_none() {
                    cons(None, None)
                } else {
                    let fall_ty = xal_kind_lean_type(xal_strip_utd(kres));
                    let gexpr = concat("(let __xal_fall : Unit → ", fall_ty, " := fun (_ : Unit) => ", tail(rr), "; ", tail(gr_res), ")");
                    cons(kres, xal_typed_match_wrap_acc(acc, scrut_str, bk, syn_ctors, syn_wild, tenv, gexpr))
                }
            }
        }
    }
}

/// Lowers typed `match` clauses (including `:when` guards and `or` patterns) into an exhaustive Lean expression,
/// hoisting guarded-arm continuations outside pattern binders so failed guards never read shadowed variables.
pub fn xal_typed_match_clauses_with(clauses: Val, scrut_str: Val, orig_scrut: Val, sk: Val, vt: Val, tsigs: Val, tenv: Val, ret_k: Val, acc: Val, seen_ctors: Val, seen_ung: Val, cov_wild: Val, syn_ctors: Val, syn_wild: Val, ung_pats: Val) -> Val {
    let bk = xal_strip_utd(sk);
    if clauses.is_none() {
        let cov_ok = al_or(
            xal_match_cov_complete_p(bk, seen_ctors, cov_wild, tenv),
            || if pairp(bk) {
                if al_truthy(&(xaln_tag_p(bk, sym("data")))) {
                    xal_adt_pats_exhaustive_p(head(tail(bk)), reverse(ung_pats), tenv)
                } else {
                    None
                }
            } else {
                None
            }
        );
        if (ret_k.is_none() || (!al_truthy(&(cov_ok)))) {
            cons(None, None)
        } else {
            cons(ret_k, concat("(match ", scrut_str, " with ", xal_join(reverse(acc), " "), ")"))
        }
    } else {
        let item = head(clauses);
        let cl = (if vecp(item) { al_at(item, 0) } else { item });
        let from_or = (if vecp(item) { al_at(item, 1) } else { None });
        let is_last = tail(clauses).is_none();
        let sr = xal_split_match_clause(cl);
        if ((al_at(sr, 0)).is_none() || (al_at(sr, 4)).is_none()) {
            cons(None, None)
        } else {
            let pat = al_at(sr, 1);
            let hasg = al_at(sr, 2);
            let guard = al_at(sr, 3);
            let body = al_at(sr, 4);
            let top_or = if pairp(pat) {
                (if al_truthy(&(xal_proper_list_p(pat))) { xaln_tag_p(pat, sym("or")) } else { None })
            } else {
                None
            };
            let nested_or = (if (!al_truthy(&(top_or))) { xal_pat_has_or_p(pat) } else { None });
            let is_or_pat = (if al_truthy(&(top_or)) { top_or } else { nested_or });
            if (al_truthy(&(is_or_pat)) && hasg.is_none()) {
                let alts = (if al_truthy(&(top_or)) { tail(pat) } else { xal_dist_pat_or(pat, 64) });
                if alts.is_none() {
                    cons(None, None)
                } else {
                    xal_typed_match_clauses_with(xal_match_expand_or_tagged_rev(reverse(alts), tail(cl), tail(clauses)), scrut_str, orig_scrut, sk, vt, tsigs, tenv, ret_k, acc, seen_ctors, seen_ung, cov_wild, syn_ctors, syn_wild, ung_pats)
                }
            } else if (al_truthy(&(is_or_pat)) && (!hasg.is_none())) {
                xal_typed_match_guarded_or(clauses, scrut_str, orig_scrut, sk, vt, tsigs, tenv, ret_k, acc, seen_ung, syn_ctors, syn_wild, bk, pat, guard, body, top_or)
            } else if (!hasg.is_none()) {
                xal_typed_match_guarded_arm(clauses, scrut_str, orig_scrut, sk, vt, tsigs, tenv, ret_k, acc, seen_ung, syn_ctors, syn_wild, ung_pats, bk, pat, guard, body, from_or)
            } else {
                xal_typed_match_unguarded_arm(clauses, scrut_str, orig_scrut, sk, vt, tsigs, tenv, ret_k, acc, seen_ctors, seen_ung, cov_wild, syn_ctors, syn_wild, ung_pats, bk, pat, body, from_or, is_last, item)
            }
        }
    }
}

/// Translates a typed `match` expression into Lean `match`, binding non-symbol or shadowed guarded scrutinees in `__xal_tm`.
pub fn xal_typed_match(scrut: Val, clauses: Val, vt: Val, tsigs: Val, tenv: Val, expected_k: Val) -> Val {
    if clauses.is_none() {
        None
    } else {
        let rs = xal_typed_expr(scrut, vt, tsigs, tenv, None, None);
        if rs.is_none() {
            None
        } else {
            let sstr = tail(rs);
            let tcls = xal_tag_match_clauses(clauses, None, None);
            let use_let = if (!symbolp(scrut)) {
                true
            } else {
                if al_truthy(&(xal_match_clauses_have_guard_p(tcls))) {
                    xal_match_clauses_bind_sym_p(tcls, scrut, xal_tenv_vmap(tenv))
                } else {
                    None
                }
            };
            let sc_id = (if al_truthy(&(use_let)) { "__xal_tm" } else { sstr });
            let cr = if al_truthy(&(xal_match_has_unsafe_nested_catchall_p(tcls, tenv, HashMap::new()))) {
                cons(None, None)
            } else {
                xal_typed_match_clauses_with(tcls, sc_id, scrut, head(rs), vt, tsigs, tenv, expected_k, None, HashMap::new(), None, None, HashMap::new(), None, None)
            };
            if head(cr).is_none() {
                None
            } else if al_truthy(&(use_let)) {
                cons(
                    head(cr),
                    concat("(let __xal_tm : ", xal_kind_lean_type(head(rs)), " := ", sstr, "; ", tail(cr), ")")
                )
            } else {
                cr
            }
        }
    }
}

/// Identifies typed packed-vector and length-indexed boxed-vector kinds whose `(len v)` lowers to `Int.ofNat v.length`.
pub fn xal_typed_vec_len_kind_p(k: Val) -> Val {
    (
        al_eq(k, sym("i64vec")) ||
        (
            al_eq(k, sym("f64vec")) ||
            (
                al_eq(k, sym("f32vec")) ||
                (al_eq(k, sym("i32vec")) || (al_eq(k, sym("u8vec")) || al_eq(k, sym("bvec"))))
            )
        )
    )
}

/// Wraps a translated non-optional value of kind `ik` into `(some ...)` when expected kind is `(opt ik)`.
pub fn xal_opt_coerce_res(r: Val, exp_k: Val) -> Val {
    if r.is_none() {
        None
    } else if (al_truthy(&(xal_opt_kind_p(exp_k))) &&
        (!al_truthy(&(xal_opt_kind_p(xal_strip_utd(head(r)))))) &&
        al_truthy(&(xal_kind_boundary_ok_p(head(r), head(tail(exp_k)), None)))) {
        cons(exp_k, concat("(some ", tail(r), ")"))
    } else {
        r
    }
}

/// Recognizes an `if` condition testing nullness of an `(opt ik)` variable in `vt`, returning `(vec var ik null-is-then)` or nil.
pub fn xal_opt_if_var(cond_e: Val, vt: Val) -> Val {
    if (symbolp(cond_e) &&
        (!cond_e.is_none()) &&
        vt.contains_key(cond_e) &&
        al_truthy(&(xal_opt_kind_p(vt.get(cond_e))))) {
        vec![cond_e, head(tail(vt.get(cond_e))), None]
    } else if (pairp(cond_e) &&
        al_truthy(&(xal_proper_list_p(cond_e))) &&
        (xal_proper_list_len(cond_e) == 2) &&
        al_eq(head(cond_e), sym("null")) &&
        symbolp(head(tail(cond_e))) &&
        vt.contains_key(head(tail(cond_e))) &&
        al_truthy(&(xal_opt_kind_p(vt.get(head(tail(cond_e))))))) {
        vec![head(tail(cond_e)), head(tail(vt.get(head(tail(cond_e))))), true]
    } else if (pairp(cond_e) &&
        al_truthy(&(xal_proper_list_p(cond_e))) &&
        (xal_proper_list_len(cond_e) == 2) &&
        al_eq(head(cond_e), sym("not"))) {
        let in_ = xal_opt_if_var(head(tail(cond_e)), vt);
        if in_.is_none() {
            None
        } else {
            vec![al_at(in_, 0), al_at(in_, 1), (!(al_truthy(&(al_at(in_, 2)))))]
        }
    } else {
        None
    }
}

/// Translates an f32 operation's input, rounding integers to f32 before widening for the typed model.
pub fn xal_typed_as_float(expr: Val, vt: Val, tsigs: Val, tenv: Val) -> Val {
    let r = xal_typed_expr(expr, vt, tsigs, tenv, None, sym("float"));
    if r.is_none() {
        None
    } else if al_truthy(&(xaln_tag_p(r, sym("float")))) {
        tail(r)
    } else if al_truthy(&(xaln_tag_p(r, sym("int")))) {
        concat("(aIntToF32Float ", tail(r), ")")
    } else {
        None
    }
}

/// Translates literal `f32-vec-from-list` elements into Lean `Float` expressions rounded via `aF32Cast`.
pub fn xal_typed_float_list(xs: Val, vt: Val, tsigs: Val, tenv: Val, acc: Val) -> Val {
    if xs.is_none() {
        cons(true, reverse(acc))
    } else {
        let s = xal_typed_as_float(head(xs), vt, tsigs, tenv);
        if s.is_none() {
            cons(None, None)
        } else {
            xal_typed_float_list(tail(xs), vt, tsigs, tenv, cons(concat("(aF32Cast ", s, ")"), acc))
        }
    }
}

/// Translates literal `i32`/`u8`-vec-from-list elements into Lean `Int` terms optionally wrapped with a range helper.
pub fn xal_typed_int_list(xs: Val, vt: Val, tsigs: Val, tenv: Val, wrap_fn: Val, acc: Val) -> Val {
    if xs.is_none() {
        cons(true, reverse(acc))
    } else {
        let r = xal_typed_expr(head(xs), vt, tsigs, tenv, None, sym("int"));
        if (r.is_none() || (!(al_truthy(&(xaln_tag_p(r, sym("int"))))))) {
            cons(None, None)
        } else {
            xal_typed_int_list(tail(xs), vt, tsigs, tenv, wrap_fn, cons((if wrap_fn.is_none() { tail(r) } else { concat("(", wrap_fn, " ", tail(r), ")") }), acc))
        }
    }
}

/// Detects calls to typed user functions inside `and`/`or` tails so short-circuiting uses dependent `if _h :`.
pub fn xal_expr_has_tsigs_call_p(work: Val, tsigs: Val) -> Val {
    if work.is_none() {
        None
    } else {
        let e = head(work);
        let rem = tail(work);
        if vecp(e) {
            xal_expr_has_tsigs_call_p(rem, tsigs)
        } else if (!pairp(e)) {
            xal_expr_has_tsigs_call_p(rem, tsigs)
        } else {
            let hd = head(e);
            if (symbolp(hd) && al_eq(hd, sym("quote"))) {
                xal_expr_has_tsigs_call_p(rem, tsigs)
            } else if (symbolp(hd) && tsigs.contains_key(hd)) {
                true
            } else {
                let next = (if al_truthy(&(xal_proper_list_p(e))) { xal_rev_append(e, rem) } else { rem });
                xal_expr_has_tsigs_call_p(next, tsigs)
            }
        }
    }
}

/// Emits short-circuiting `and` via nested dependent `if _h :` expressions so later clauses receive earlier refinements.
pub fn xal_typed_and_dep(args: Val, vt: Val, tsigs: Val, tenv: Val) -> Val {
    if args.is_none() {
        cons(sym("bool"), "true")
    } else if tail(args).is_none() {
        let r = xal_typed_expr(head(args), vt, tsigs, tenv, None, sym("bool"));
        if al_truthy(&(xal_boolish_p(r))) {
            r
        } else {
            None
        }
    } else {
        let r1 = xal_typed_expr(head(args), vt, tsigs, tenv, true, sym("bool"));
        if (!al_truthy(&(xal_boolish_p(r1)))) {
            None
        } else {
            let vt1 = xal_vt_add_nz_from_pred(head(args), vt);
            let r2 = xal_typed_and_dep(tail(args), vt1, tsigs, tenv);
            if r2.is_none() {
                None
            } else {
                cons(head(r2), concat("(if _h : ", tail(r1), " then ", tail(r2), " else false)"))
            }
        }
    }
}

/// Emits short-circuiting `or` via nested dependent `if _h :` expressions, refining later clauses with negated tests.
pub fn xal_typed_or_dep(args: Val, vt: Val, tsigs: Val, tenv: Val) -> Val {
    if args.is_none() {
        cons(sym("bool"), "false")
    } else if tail(args).is_none() {
        let r = xal_typed_expr(head(args), vt, tsigs, tenv, None, sym("bool"));
        if al_truthy(&(xal_boolish_p(r))) {
            r
        } else {
            None
        }
    } else {
        let r1 = xal_typed_expr(head(args), vt, tsigs, tenv, true, sym("bool"));
        if (!al_truthy(&(xal_boolish_p(r1)))) {
            None
        } else {
            let vt1 = xal_vt_add_nz_from_pred(vec![sym("not"), head(args)], vt);
            let r2 = xal_typed_or_dep(tail(args), vt1, tsigs, tenv);
            if r2.is_none() {
                None
            } else {
                cons(
                    xal_andor_kind(sym("or"), vec![head(r1), head(r2)]),
                    concat("(if _h : ", tail(r1), " then true else ", tail(r2), ")")
                )
            }
        }
    }
}

/// Evaluates parallel `let` initializers into sequential `__xal_pb_N` temps to preserve non-recursive scoping in Lean.
pub fn xal_emit_par_let_temps(pnames: Val, vstrs: Val, bstr: Val, idx: Val, tnames: Val) -> Val {
    if vstrs.is_none() {
        xal_typed_let_star_emit(pnames, reverse(tnames), bstr)
    } else {
        let tn = concat("__xal_pb_", idx.to_string());
        concat("(let ", tn, " := ", head(vstrs), "; ", xal_emit_par_let_temps(pnames, tail(vstrs), bstr, al_wrap((idx + 1)), cons(tn, tnames)), ")")
    }
}

/// Translates an expression into native Lean typed syntax and taints untrusted `bool` results into `'tbool` (a newtype
/// `<n>-p` predicate is canonical t/nil and stays `'bool`).
pub fn xal_typed_expr(expr: Val, vt: Val, tsigs: Val, tenv: Val, prop_ctx: Val, expected_k: Val) -> Val {
    let ek = xal_strip_utd(expected_k);
    let r = xal_typed_expr_core(expr, vt, tsigs, tenv, prop_ctx, ek);
    xal_opt_coerce_res(if (pairp(expr) &&
            symbolp(head(expr)) &&
            (!vt.contains_key(head(expr))) &&
            (!((xal_t21a_pred_nt(head(expr), xal_tenv_smap(tenv))).is_none()))) {
        r
    } else {
        xal_taint_result(expr, tsigs, r)
    }, ek)
}

/// Verify argument kinds and emit the selected ADT constructor.
// local
fn xal_typed_expr_adt(hd: Val, args: Val, len_2: Val, vt: Val, tsigs: Val, tenv: Val, expected_k: Val, vmap: Val, smap: Val, dmap: Val) -> Val {
    let vi = vmap.get(hd);
    let tname = al_at(vi, 0);
    let vname = al_at(vi, 1);
    let ftypes = al_at(vi, 3);
    let tps = al_at(vi, 4);
    let cname = concat(xal_lean_type_ident(tname), ".", xal_lean_variant_ident(vname));
    if (!(len_2 == xal_proper_list_len(ftypes))) {
        None
    } else if tps.is_none() {
        if al_truthy(&(xal_any_aval_field_guarded_p(ftypes, None, None, smap, dmap))) {
            None
        } else {
            let fkinds = xal_field_kinds_list(ftypes, smap, dmap, None);
            xal_let_ok_nil(
                (astrs(xal_typed_call_args(args, fkinds, vt, tsigs, tenv, None)))(),
                cons(
                    vec![sym("data"), tname, None],
                    (if astrs.is_none() { cname } else { concat("(", cname, " ", xal_join(astrs, " "), ")") })
                )
            )
        }
    } else {
        let exp_targs = if (pairp(expected_k) &&
                al_truthy(&(xaln_tag_p(expected_k, sym("data")))) &&
                al_eq(head(tail(expected_k)), tname)) {
            xal_kind_targs(expected_k)
        } else {
            None
        };
        if (!exp_targs.is_none()) {
            let tp_env = xal_make_tp_env(tps, exp_targs, HashMap::new());
            if al_truthy(&(xal_any_aval_field_guarded_p(ftypes, tps, tp_env, smap, dmap))) {
                None
            } else {
                let fkinds = xal_field_kinds_list_in(ftypes, tp_env, smap, dmap, None);
                xal_let_ok_nil(
                    (astrs(xal_typed_call_args(args, fkinds, vt, tsigs, tenv, None)))(),
                    {
                        let app = (if astrs.is_none() { cname } else { concat(cname, " ", xal_join(astrs, " ")) });
                        cons(expected_k, concat("(", app, " : ", xal_kind_lean_type(expected_k), ")"))
                    }
                )
            }
        } else {
            let ir = xal_typed_infer_ctor_args(args, ftypes, tps, HashMap::new(), vt, tsigs, tenv, None);
            if head(ir).is_none() {
                None
            } else {
                let tp_env = head(tail(ir));
                let astrs = tail(tail(ir));
                if al_truthy(&(xal_any_aval_field_guarded_p(ftypes, tps, tp_env, smap, dmap))) {
                    None
                } else {
                    xal_let_ok_nil(
                        (tr(xal_resolve_targs_from_map(tps, tp_env, None)))(),
                        {
                            let rk = vec![sym("data"), tname, tr];
                            let app = (if astrs.is_none() { cname } else { concat(cname, " ", xal_join(astrs, " ")) });
                            cons(rk, concat("(", app, " : ", xal_kind_lean_type(rk), ")"))
                        }
                    )
                }
            }
        }
    }
}

/// Check and emit structure construction, field reads, and functional updates.
// local
fn xal_typed_expr_struct(hd: Val, args: Val, len_2: Val, vt: Val, tsigs: Val, tenv: Val, expected_k: Val, sop: Val, smap: Val, dmap: Val) -> Val {
    let opinfo = sop.get(hd);
    let okind = al_at(opinfo, 0);
    let sn = al_at(opinfo, 1);
    let tps = al_at(opinfo, 4);
    if al_eq(okind, sym("make")) {
        let ftypes = al_at(opinfo, 3);
        let mkname = concat(xal_lean_type_ident(sn), ".mk");
        if (!(len_2 == xal_proper_list_len(ftypes))) {
            None
        } else if tps.is_none() {
            if al_truthy(&(xal_any_aval_field_guarded_p(ftypes, None, None, smap, dmap))) {
                None
            } else {
                let fkinds = xal_field_kinds_list(ftypes, smap, dmap, None);
                xal_let_ok_nil(
                    (astrs(xal_typed_call_args(args, fkinds, vt, tsigs, tenv, None)))(),
                    cons(
                        vec![sym("struct"), sn, None],
                        (if astrs.is_none() { mkname } else { concat("(", mkname, " ", xal_join(astrs, " "), ")") })
                    )
                )
            }
        } else {
            let exp_targs = if (pairp(expected_k) &&
                    al_truthy(&(xaln_tag_p(expected_k, sym("struct")))) &&
                    al_eq(head(tail(expected_k)), sn)) {
                xal_kind_targs(expected_k)
            } else {
                None
            };
            if (!exp_targs.is_none()) {
                let tp_env = xal_make_tp_env(tps, exp_targs, HashMap::new());
                if al_truthy(&(xal_any_aval_field_guarded_p(ftypes, tps, tp_env, smap, dmap))) {
                    None
                } else {
                    let fkinds = xal_field_kinds_list_in(ftypes, tp_env, smap, dmap, None);
                    xal_let_ok_nil(
                        (astrs(xal_typed_call_args(args, fkinds, vt, tsigs, tenv, None)))(),
                        {
                            let app = (if astrs.is_none() { mkname } else { concat(mkname, " ", xal_join(astrs, " ")) });
                            cons(expected_k, concat("(", app, " : ", xal_kind_lean_type(expected_k), ")"))
                        }
                    )
                }
            } else {
                let ir = xal_typed_infer_ctor_args(args, ftypes, tps, HashMap::new(), vt, tsigs, tenv, None);
                if head(ir).is_none() {
                    None
                } else {
                    let tp_env = head(tail(ir));
                    let astrs = tail(tail(ir));
                    if al_truthy(&(xal_any_aval_field_guarded_p(ftypes, tps, tp_env, smap, dmap))) {
                        None
                    } else {
                        xal_let_ok_nil(
                            (tr(xal_resolve_targs_from_map(tps, tp_env, None)))(),
                            {
                                let rk = vec![sym("struct"), sn, tr];
                                let app = (if astrs.is_none() { mkname } else { concat(mkname, " ", xal_join(astrs, " ")) });
                                cons(rk, concat("(", app, " : ", xal_kind_lean_type(rk), ")"))
                            }
                        )
                    }
                }
            }
        }
    } else if (al_eq(okind, sym("get")) && (len_2 == 1)) {
        let r0 = xal_typed_expr(head(args), vt, tsigs, tenv, None, None);
        if (r0.is_none() ||
            (!pairp(xal_strip_utd(head(r0)))) ||
            (!(al_truthy(&(xaln_tag_p(xal_strip_utd(head(r0)), sym("struct")))))) ||
            (!(al_eq(head(tail(xal_strip_utd(head(r0)))), sn)))) {
            None
        } else {
            let tp_env = xal_make_tp_env(tps, xal_kind_targs(xal_strip_utd(head(r0))), HashMap::new());
            if al_truthy(&(xal_aval_field_guarded_p(al_at(opinfo, 3), tps, tp_env, smap, dmap))) {
                None
            } else {
                let fk0 = xal_field_type_kind_in(al_at(opinfo, 3), tp_env, smap, dmap);
                let fk = (if tps.is_none() { fk0 } else { xal_utd_kind(fk0) });
                cons(fk, concat(tail(r0), ".", xal_lean_ident(al_at(opinfo, 2))))
            }
        }
    } else if (al_eq(okind, sym("set")) && (len_2 == 2)) {
        let r0 = xal_typed_expr(nth(0, args), vt, tsigs, tenv, None, None);
        if (r0.is_none() ||
            (!pairp(xal_strip_utd(head(r0)))) ||
            (!(al_truthy(&(xaln_tag_p(xal_strip_utd(head(r0)), sym("struct")))))) ||
            (!(al_eq(head(tail(xal_strip_utd(head(r0)))), sn)))) {
            None
        } else {
            let tp_env = xal_make_tp_env(tps, xal_kind_targs(xal_strip_utd(head(r0))), HashMap::new());
            if al_truthy(&(xal_aval_field_guarded_p(al_at(opinfo, 3), tps, tp_env, smap, dmap))) {
                None
            } else {
                let fk = xal_field_type_kind_in(al_at(opinfo, 3), tp_env, smap, dmap);
                let r1 = xal_typed_expr(nth(1, args), vt, tsigs, tenv, None, fk);
                if ((!r1.is_none()) && al_truthy(&(xal_kind_boundary_ok_p(head(r1), fk, true)))) {
                    cons(
                        xal_strip_utd(head(r0)),
                        concat("{ ", tail(r0), " with ", xal_lean_ident(al_at(opinfo, 2)), " := ", tail(r1), " }")
                    )
                } else {
                    None
                }
            }
        }
    } else {
        None
    }
}

/// Check i64-vector operations against index, length, and element facts.
// local
fn xal_typed_expr_i64_vectors(hd: Val, args: Val, len_2: Val, vt: Val, tsigs: Val, tenv: Val, prop_ctx: Val, expected_k: Val, vmap: Val, sop: Val, smap: Val, dmap: Val) -> Val {
    if al_truthy(&(xal_t21c_vecx_op_p(hd))) {
        xal_t21c_typed_expr(hd, args, len_2, vt, tsigs, tenv, None)
    } else if (al_eq(hd, sym("i64-vec-len")) && (len_2 == 1)) {
        let r = xal_typed_expr(head(args), vt, tsigs, tenv, None, sym("i64vec"));
        if ((!r.is_none()) && al_truthy(&(xaln_tag_p(r, sym("i64vec"))))) {
            cons(sym("int"), concat("(aI64VecLenTyped ", tail(r), ")"))
        } else {
            None
        }
    } else if (al_eq(hd, sym("i64-vec-make")) && (len_2 == 2)) {
        if (!(al_truthy(&(xal_i64vec_safe_p(sym("i64-vec-make"), args, vt))))) {
            None
        } else {
            let r0 = xal_typed_expr(nth(0, args), vt, tsigs, tenv, None, sym("int"));
            let r1 = xal_typed_expr(nth(1, args), vt, tsigs, tenv, None, sym("int"));
            if ((!r0.is_none()) &&
                (!r1.is_none()) &&
                al_truthy(&(xaln_tag_p(r0, sym("int")))) &&
                al_truthy(&(xaln_tag_p(r1, sym("int"))))) {
                cons(sym("i64vec"), concat("(aI64VecMakeTyped ", tail(r0), " ", tail(r1), ")"))
            } else {
                None
            }
        }
    } else if (al_eq(hd, sym("i64-vec-ref")) && (len_2 == 2)) {
        if (!(al_truthy(&(xal_i64vec_safe_p(sym("i64-vec-ref"), args, vt))))) {
            None
        } else {
            let r0 = xal_typed_expr(nth(0, args), vt, tsigs, tenv, None, sym("i64vec"));
            let r1 = xal_typed_expr(nth(1, args), vt, tsigs, tenv, None, sym("int"));
            if ((!r0.is_none()) &&
                (!r1.is_none()) &&
                al_truthy(&(xaln_tag_p(r0, sym("i64vec")))) &&
                al_truthy(&(xaln_tag_p(r1, sym("int"))))) {
                cons(sym("int"), concat("(aI64VecRefTyped ", tail(r0), " ", tail(r1), ")"))
            } else {
                None
            }
        }
    } else if (al_eq(hd, sym("i64-vec-set")) && (len_2 == 3)) {
        if (!(al_truthy(&(xal_i64vec_safe_p(sym("i64-vec-set"), args, vt))))) {
            None
        } else {
            let r0 = xal_typed_expr(nth(0, args), vt, tsigs, tenv, None, sym("i64vec"));
            let r1 = xal_typed_expr(nth(1, args), vt, tsigs, tenv, None, sym("int"));
            let r2 = xal_typed_expr(nth(2, args), vt, tsigs, tenv, None, sym("int"));
            if ((!r0.is_none()) &&
                (!r1.is_none()) &&
                (!r2.is_none()) &&
                al_truthy(&(xaln_tag_p(r0, sym("i64vec")))) &&
                al_truthy(&(xaln_tag_p(r1, sym("int")))) &&
                al_truthy(&(xaln_tag_p(r2, sym("int"))))) {
                cons(sym("i64vec"), concat("(aI64VecSetTyped ", tail(r0), " ", tail(r1), " ", tail(r2), ")"))
            } else {
                None
            }
        }
    } else if (al_eq(hd, sym("i64-vec-sum")) && (len_2 == 1)) {
        let r = xal_typed_expr(head(args), vt, tsigs, tenv, None, sym("i64vec"));
        if ((!r.is_none()) && al_truthy(&(xaln_tag_p(r, sym("i64vec"))))) {
            cons(sym("int"), concat("(aSumInts ", tail(r), ")"))
        } else {
            None
        }
    } else {
        xal_typed_expr_f32_vectors(hd, args, len_2, vt, tsigs, tenv, prop_ctx, expected_k, vmap, sop, smap, dmap)
    }
}

/// Lower f32-vector construction and lane operations after typed bounds checks.
// local
fn xal_typed_expr_f32_vectors(hd: Val, args: Val, len_2: Val, vt: Val, tsigs: Val, tenv: Val, prop_ctx: Val, expected_k: Val, vmap: Val, sop: Val, smap: Val, dmap: Val) -> Val {
    if (al_eq(hd, sym("f32-vec-len")) && (len_2 == 1)) {
        let r = xal_typed_expr(head(args), vt, tsigs, tenv, None, sym("f32vec"));
        if ((!r.is_none()) && al_truthy(&(xaln_tag_p(r, sym("f32vec"))))) {
            cons(sym("int"), concat("(aF32VecLenTyped ", tail(r), ")"))
        } else {
            None
        }
    } else if (al_eq(hd, sym("f32-vec-make")) && (len_2 == 2)) {
        if (!(al_truthy(&(xal_vec_safe_p(sym("f32-vec-make"), args, vt))))) {
            None
        } else {
            let r0 = xal_typed_expr(nth(0, args), vt, tsigs, tenv, None, sym("int"));
            let s1 = xal_typed_as_float(nth(1, args), vt, tsigs, tenv);
            if ((!r0.is_none()) && al_truthy(&(xaln_tag_p(r0, sym("int")))) && (!s1.is_none())) {
                cons(sym("f32vec"), concat("(aF32VecMakeTyped ", tail(r0), " ", s1, ")"))
            } else {
                None
            }
        }
    } else if (al_eq(hd, sym("f32-vec-from-list")) && (len_2 == 1)) {
        if (!(al_truthy(&(xal_vec_safe_p(sym("f32-vec-from-list"), args, vt))))) {
            None
        } else {
            xal_let_ok_nil(
                lr(xal_literal_list_elems(head(args)))(fr(xal_typed_float_list(lr, vt, tsigs, tenv, None))),
                cons(sym("f32vec"), concat("[", xal_join(fr, ", "), "]"))
            )
        }
    } else if (al_eq(hd, sym("f32-vec-ref")) && (len_2 == 2)) {
        if (!(al_truthy(&(xal_vec_safe_p(sym("f32-vec-ref"), args, vt))))) {
            None
        } else {
            xaln_emit_binop(
                xal_typed_expr(nth(0, args), vt, tsigs, tenv, None, sym("f32vec")),
                xal_typed_expr(nth(1, args), vt, tsigs, tenv, None, sym("int")),
                sym("f32vec"),
                sym("int"),
                sym("float"),
                "(aF32VecRefTyped "
            )
        }
    } else if (al_eq(hd, sym("f32-vec-set")) && (len_2 == 3)) {
        if (!(al_truthy(&(xal_vec_safe_p(sym("f32-vec-set"), args, vt))))) {
            None
        } else {
            let r0 = xal_typed_expr(nth(0, args), vt, tsigs, tenv, None, sym("f32vec"));
            let r1 = xal_typed_expr(nth(1, args), vt, tsigs, tenv, None, sym("int"));
            let s2 = xal_typed_as_float(nth(2, args), vt, tsigs, tenv);
            if ((!r0.is_none()) &&
                (!r1.is_none()) &&
                (!s2.is_none()) &&
                al_truthy(&(xaln_tag_p(r0, sym("f32vec")))) &&
                al_truthy(&(xaln_tag_p(r1, sym("int"))))) {
                cons(sym("f32vec"), concat("(aF32VecSetTyped ", tail(r0), " ", tail(r1), " ", s2, ")"))
            } else {
                None
            }
        }
    } else if (al_eq(hd, sym("f32-vec-add")) && (len_2 == 2)) {
        if (!(al_truthy(&(xal_vec_safe_p(sym("f32-vec-add"), args, vt))))) {
            None
        } else {
            xaln_emit_binop(
                xal_typed_expr(nth(0, args), vt, tsigs, tenv, None, sym("f32vec")),
                xal_typed_expr(nth(1, args), vt, tsigs, tenv, None, sym("f32vec")),
                sym("f32vec"),
                sym("f32vec"),
                sym("f32vec"),
                "(aF32VecAddTyped "
            )
        }
    } else if (al_eq(hd, sym("f32-vec-scale")) && (len_2 == 2)) {
        if (!(al_truthy(&(xal_vec_safe_p(sym("f32-vec-scale"), args, vt))))) {
            None
        } else {
            let r0 = xal_typed_expr(nth(0, args), vt, tsigs, tenv, None, sym("f32vec"));
            let s1 = xal_typed_as_float(nth(1, args), vt, tsigs, tenv);
            if ((!r0.is_none()) && al_truthy(&(xaln_tag_p(r0, sym("f32vec")))) && (!s1.is_none())) {
                cons(sym("f32vec"), concat("(aF32VecScaleTyped ", tail(r0), " ", s1, ")"))
            } else {
                None
            }
        }
    } else if (al_eq(hd, sym("f32-vec-dot")) && (len_2 == 2)) {
        if (!(al_truthy(&(xal_vec_safe_p(sym("f32-vec-dot"), args, vt))))) {
            None
        } else {
            xaln_emit_binop(
                xal_typed_expr(nth(0, args), vt, tsigs, tenv, None, sym("f32vec")),
                xal_typed_expr(nth(1, args), vt, tsigs, tenv, None, sym("f32vec")),
                sym("f32vec"),
                sym("f32vec"),
                sym("float"),
                "(aF32VecDotTyped "
            )
        }
    } else if (al_eq(hd, sym("f32-vec-sum")) && (len_2 == 1)) {
        let r = xal_typed_expr(head(args), vt, tsigs, tenv, None, sym("f32vec"));
        if ((!r.is_none()) && al_truthy(&(xaln_tag_p(r, sym("f32vec"))))) {
            cons(sym("float"), concat("(aF32VecSumTyped ", tail(r), ")"))
        } else {
            None
        }
    } else {
        xal_typed_expr_i32_vectors(hd, args, len_2, vt, tsigs, tenv, prop_ctx, expected_k, vmap, sop, smap, dmap)
    }
}

/// Lower signed narrow-vector operations in the unboxed model.
// local
fn xal_typed_expr_i32_vectors(hd: Val, args: Val, len_2: Val, vt: Val, tsigs: Val, tenv: Val, prop_ctx: Val, expected_k: Val, vmap: Val, sop: Val, smap: Val, dmap: Val) -> Val {
    if (al_eq(hd, sym("i32-vec-len")) && (len_2 == 1)) {
        let r = xal_typed_expr(head(args), vt, tsigs, tenv, None, sym("i32vec"));
        if ((!r.is_none()) && al_truthy(&(xaln_tag_p(r, sym("i32vec"))))) {
            cons(sym("int"), concat("(aI32VecLenTyped ", tail(r), ")"))
        } else {
            None
        }
    } else if (al_eq(hd, sym("i32-vec-make")) && (len_2 == 2)) {
        if (!(al_truthy(&(xal_vec_safe_p(sym("i32-vec-make"), args, vt))))) {
            None
        } else {
            xaln_emit_binop(
                xal_typed_expr(nth(0, args), vt, tsigs, tenv, None, sym("int")),
                xal_typed_expr(nth(1, args), vt, tsigs, tenv, None, sym("int")),
                sym("int"),
                sym("int"),
                sym("i32vec"),
                "(aI32VecMakeTyped "
            )
        }
    } else if (al_eq(hd, sym("i32-vec-from-list")) && (len_2 == 1)) {
        if (!(al_truthy(&(xal_vec_safe_p(sym("i32-vec-from-list"), args, vt))))) {
            None
        } else {
            xal_let_ok_nil(
                lr(xal_literal_list_elems(head(args)))(ir(xal_typed_int_list(lr, vt, tsigs, tenv, "aI32Wrap", None))),
                cons(sym("i32vec"), concat("[", xal_join(ir, ", "), "]"))
            )
        }
    } else if (al_eq(hd, sym("i32-vec-ref")) && (len_2 == 2)) {
        if (!(al_truthy(&(xal_vec_safe_p(sym("i32-vec-ref"), args, vt))))) {
            None
        } else {
            xaln_emit_binop(
                xal_typed_expr(nth(0, args), vt, tsigs, tenv, None, sym("i32vec")),
                xal_typed_expr(nth(1, args), vt, tsigs, tenv, None, sym("int")),
                sym("i32vec"),
                sym("int"),
                sym("int"),
                "(aI32VecRefTyped "
            )
        }
    } else if (al_eq(hd, sym("i32-vec-set")) && (len_2 == 3)) {
        if (!(al_truthy(&(xal_vec_safe_p(sym("i32-vec-set"), args, vt))))) {
            None
        } else {
            let r0 = xal_typed_expr(nth(0, args), vt, tsigs, tenv, None, sym("i32vec"));
            let r1 = xal_typed_expr(nth(1, args), vt, tsigs, tenv, None, sym("int"));
            let r2 = xal_typed_expr(nth(2, args), vt, tsigs, tenv, None, sym("int"));
            if ((!r0.is_none()) &&
                (!r1.is_none()) &&
                (!r2.is_none()) &&
                al_truthy(&(xaln_tag_p(r0, sym("i32vec")))) &&
                al_truthy(&(xaln_tag_p(r1, sym("int")))) &&
                al_truthy(&(xaln_tag_p(r2, sym("int"))))) {
                cons(sym("i32vec"), concat("(aI32VecSetTyped ", tail(r0), " ", tail(r1), " ", tail(r2), ")"))
            } else {
                None
            }
        }
    } else if (al_eq(hd, sym("i32-vec-add")) && (len_2 == 2)) {
        if (!(al_truthy(&(xal_vec_safe_p(sym("i32-vec-add"), args, vt))))) {
            None
        } else {
            xaln_emit_binop(
                xal_typed_expr(nth(0, args), vt, tsigs, tenv, None, sym("i32vec")),
                xal_typed_expr(nth(1, args), vt, tsigs, tenv, None, sym("i32vec")),
                sym("i32vec"),
                sym("i32vec"),
                sym("i32vec"),
                "(aI32VecAddTyped "
            )
        }
    } else if (al_eq(hd, sym("i32-vec-dot")) && (len_2 == 2)) {
        if (!(al_truthy(&(xal_vec_safe_p(sym("i32-vec-dot"), args, vt))))) {
            None
        } else {
            xaln_emit_binop(
                xal_typed_expr(nth(0, args), vt, tsigs, tenv, None, sym("i32vec")),
                xal_typed_expr(nth(1, args), vt, tsigs, tenv, None, sym("i32vec")),
                sym("i32vec"),
                sym("i32vec"),
                sym("int"),
                "(aI32VecDotTyped "
            )
        }
    } else if (al_eq(hd, sym("i32-vec-sum")) && (len_2 == 1)) {
        let r = xal_typed_expr(head(args), vt, tsigs, tenv, None, sym("i32vec"));
        if ((!r.is_none()) && al_truthy(&(xaln_tag_p(r, sym("i32vec"))))) {
            cons(sym("int"), concat("(aSumInts ((", tail(r), ").map aI32Wrap))"))
        } else {
            None
        }
    } else {
        xal_typed_expr_u8_vectors(hd, args, len_2, vt, tsigs, tenv, prop_ctx, expected_k, vmap, sop, smap, dmap)
    }
}

/// Check byte-vector operations and the bounded start index of a search.
// local
fn xal_typed_expr_u8_vectors(hd: Val, args: Val, len_2: Val, vt: Val, tsigs: Val, tenv: Val, prop_ctx: Val, expected_k: Val, vmap: Val, sop: Val, smap: Val, dmap: Val) -> Val {
    if (al_eq(hd, sym("u8-vec-len")) && (len_2 == 1)) {
        let r = xal_typed_expr(head(args), vt, tsigs, tenv, None, sym("u8vec"));
        if ((!r.is_none()) && al_truthy(&(xaln_tag_p(r, sym("u8vec"))))) {
            cons(sym("int"), concat("(aU8VecLenTyped ", tail(r), ")"))
        } else {
            None
        }
    } else if (al_eq(hd, sym("u8-vec-make")) && (len_2 == 2)) {
        if (!(al_truthy(&(xal_vec_safe_p(sym("u8-vec-make"), args, vt))))) {
            None
        } else {
            xaln_emit_binop(
                xal_typed_expr(nth(0, args), vt, tsigs, tenv, None, sym("int")),
                xal_typed_expr(nth(1, args), vt, tsigs, tenv, None, sym("int")),
                sym("int"),
                sym("int"),
                sym("u8vec"),
                "(aU8VecMakeTyped "
            )
        }
    } else if (al_eq(hd, sym("u8-vec-from-list")) && (len_2 == 1)) {
        if (!(al_truthy(&(xal_vec_safe_p(sym("u8-vec-from-list"), args, vt))))) {
            None
        } else {
            xal_let_ok_nil(
                lr(xal_literal_list_elems(head(args)))(ir(xal_typed_int_list(lr, vt, tsigs, tenv, "aU8Wrap", None))),
                cons(sym("u8vec"), concat("[", xal_join(ir, ", "), "]"))
            )
        }
    } else if (al_eq(hd, sym("u8-vec-ref")) && (len_2 == 2)) {
        if (!(al_truthy(&(xal_vec_safe_p(sym("u8-vec-ref"), args, vt))))) {
            None
        } else {
            xaln_emit_binop(
                xal_typed_expr(nth(0, args), vt, tsigs, tenv, None, sym("u8vec")),
                xal_typed_expr(nth(1, args), vt, tsigs, tenv, None, sym("int")),
                sym("u8vec"),
                sym("int"),
                sym("int"),
                "(aU8VecRefTyped "
            )
        }
    } else if (al_eq(hd, sym("u8-vec-set")) && (len_2 == 3)) {
        if (!(al_truthy(&(xal_vec_safe_p(sym("u8-vec-set"), args, vt))))) {
            None
        } else {
            let r0 = xal_typed_expr(nth(0, args), vt, tsigs, tenv, None, sym("u8vec"));
            let r1 = xal_typed_expr(nth(1, args), vt, tsigs, tenv, None, sym("int"));
            let r2 = xal_typed_expr(nth(2, args), vt, tsigs, tenv, None, sym("int"));
            if ((!r0.is_none()) &&
                (!r1.is_none()) &&
                (!r2.is_none()) &&
                al_truthy(&(xaln_tag_p(r0, sym("u8vec")))) &&
                al_truthy(&(xaln_tag_p(r1, sym("int")))) &&
                al_truthy(&(xaln_tag_p(r2, sym("int"))))) {
                cons(sym("u8vec"), concat("(aU8VecSetTyped ", tail(r0), " ", tail(r1), " ", tail(r2), ")"))
            } else {
                None
            }
        }
    } else if (al_eq(hd, sym("u8-vec-find")) && (len_2 == 3)) {
        if (!(al_truthy(&(xal_vec_safe_p(sym("u8-vec-find"), args, vt))))) {
            None
        } else {
            let r0 = xal_typed_expr(nth(0, args), vt, tsigs, tenv, None, sym("u8vec"));
            let r1 = xal_typed_expr(nth(1, args), vt, tsigs, tenv, None, sym("int"));
            let r2 = xal_typed_expr(nth(2, args), vt, tsigs, tenv, None, sym("int"));
            if ((!r0.is_none()) &&
                (!r1.is_none()) &&
                (!r2.is_none()) &&
                al_truthy(&(xaln_tag_p(r0, sym("u8vec")))) &&
                al_truthy(&(xaln_tag_p(r1, sym("int")))) &&
                al_truthy(&(xaln_tag_p(r2, sym("int"))))) {
                cons(sym("int"), concat("(aU8VecFindTyped ", tail(r0), " ", tail(r1), " ", tail(r2), ")"))
            } else {
                None
            }
        }
    } else if (al_eq(hd, sym("u8-vec-sum")) && (len_2 == 1)) {
        let r = xal_typed_expr(head(args), vt, tsigs, tenv, None, sym("u8vec"));
        if ((!r.is_none()) && al_truthy(&(xaln_tag_p(r, sym("u8vec"))))) {
            cons(sym("int"), concat("(aSumInts ((", tail(r), ").map aU8Wrap))"))
        } else {
            None
        }
    } else {
        xal_typed_expr_control(hd, args, len_2, vt, tsigs, tenv, prop_ctx, expected_k, vmap, sop, smap, dmap)
    }
}

/// Translate length tests and control flow with typed facts and proposition context.
// local
fn xal_typed_expr_control(hd: Val, args: Val, len_2: Val, vt: Val, tsigs: Val, tenv: Val, prop_ctx: Val, expected_k: Val, vmap: Val, sop: Val, smap: Val, dmap: Val) -> Val {
    if (al_eq(hd, sym("null")) && (len_2 == 1)) {
        let r = xal_typed_expr(head(args), vt, tsigs, tenv, None, None);
        if r.is_none() {
            None
        } else if al_truthy(&(xal_list_kind_p(head(r)))) {
            let em = concat("(", tail(r), ").isEmpty");
            cons(sym("bool"), (if al_truthy(&(prop_ctx)) { concat(em, " = true") } else { em }))
        } else if al_truthy(&(xal_opt_kind_p(head(r)))) {
            let em = concat("(", tail(r), ").isNone");
            cons(sym("bool"), (if al_truthy(&(prop_ctx)) { concat(em, " = true") } else { em }))
        } else if (pairp(head(r)) && al_eq(head(head(r)), sym("rlist"))) {
            let em = concat("(", tail(r), " = AVal.nil)");
            cons(sym("bool"), (if al_truthy(&(prop_ctx)) { em } else { concat("(decide ", em, ")") }))
        } else {
            None
        }
    } else if ((al_eq(hd, sym("length")) ||
            al_eq(hd, sym("len")) ||
            al_eq(hd, sym("string-length")) ||
            al_eq(hd, sym("vec-len"))) &&
        (len_2 == 1)) {
        let r = xal_typed_expr(head(args), vt, tsigs, tenv, None, None);
        if r.is_none() {
            None
        } else if (al_truthy(&(xaln_tag_p(r, sym("str")))) &&
            (al_eq(hd, sym("len")) || al_eq(hd, sym("string-length")))) {
            cons(sym("int"), concat("(Int.ofNat (", tail(r), ").length)"))
        } else if (al_eq(hd, sym("vec-len")) && al_eq(head(r), sym("bvec"))) {
            cons(sym("int"), concat("(Int.ofNat (", tail(r), ").length)"))
        } else if (((al_eq(hd, sym("length")) || al_eq(hd, sym("len"))) && al_truthy(&(xal_list_kind_p(head(r))))) ||
            (al_eq(hd, sym("len")) && al_truthy(&(xal_typed_vec_len_kind_p(head(r)))))) {
            cons(sym("int"), concat("(Int.ofNat (", tail(r), ").length)"))
        } else if al_truthy(&(xal_t18_aval_kind_p(head(r)))) {
            xal_t18_expr_dispatch(hd, args, len_2, vt, tsigs, tenv, prop_ctx, expected_k, None)
        } else {
            None
        }
    } else if al_eq(hd, sym("and")) {
        if (len_2 == 0) {
            cons(sym("bool"), "true")
        } else if (len_2 == 1) {
            let r = xal_typed_expr(head(args), vt, tsigs, tenv, None, sym("bool"));
            if al_truthy(&(xal_boolish_p(r))) {
                r
            } else {
                None
            }
        } else if al_truthy(&(xal_expr_has_tsigs_call_p(tail(args), tsigs))) {
            xal_typed_and_dep(args, vt, tsigs, tenv)
        } else {
            let ro = xal_typed_bool_operands(args, vt, tsigs, tenv, None, None);
            if head(ro).is_none() {
                None
            } else {
                cons(
                    xal_andor_kind(sym("and"), al_at(tail(ro), 0)),
                    xal_fold_infix("&&", tail(al_at(tail(ro), 1)), head(al_at(tail(ro), 1)))
                )
            }
        }
    } else if al_eq(hd, sym("or")) {
        if (len_2 == 0) {
            cons(sym("bool"), "false")
        } else if (len_2 == 1) {
            let r = xal_typed_expr(head(args), vt, tsigs, tenv, None, sym("bool"));
            if al_truthy(&(xal_boolish_p(r))) {
                r
            } else {
                None
            }
        } else if al_truthy(&(xal_expr_has_tsigs_call_p(tail(args), tsigs))) {
            xal_typed_or_dep(args, vt, tsigs, tenv)
        } else {
            let ro = xal_typed_bool_operands(args, vt, tsigs, tenv, None, None);
            if head(ro).is_none() {
                None
            } else {
                cons(
                    xal_andor_kind(sym("or"), al_at(tail(ro), 0)),
                    xal_fold_infix("||", tail(al_at(tail(ro), 1)), head(al_at(tail(ro), 1)))
                )
            }
        }
    } else if (al_eq(hd, sym("if")) && (len_2 == 3)) {
        let cond_e = nth(0, args);
        let ov = xal_opt_if_var(cond_e, vt);
        if (!ov.is_none()) {
            let v = al_at(ov, 0);
            let ik = al_at(ov, 1);
            let null_then = al_at(ov, 2);
            let lv = xal_lean_var(v);
            let e_none = (if al_truthy(&(null_then)) { nth(1, args) } else { nth(2, args) });
            let e_some = (if al_truthy(&(null_then)) { nth(2, args) } else { nth(1, args) });
            let vt_some = map_put(vt, v, ik);
            let rn0 = xal_typed_expr(e_none, vt, tsigs, tenv, None, expected_k);
            let exp_s = (if (!expected_k.is_none()) { expected_k } else { (if rn0.is_none() { None } else { head(rn0) }) });
            let rs = xal_typed_expr(e_some, vt_some, tsigs, tenv, None, exp_s);
            let rn = if (rn0.is_none() && (!rs.is_none()) && expected_k.is_none()) {
                xal_typed_expr(e_none, vt, tsigs, tenv, None, head(rs))
            } else {
                rn0
            };
            if ((!rn.is_none()) && (!rs.is_none()) && (!((xal_kind_join(head(rn), head(rs))).is_none()))) {
                cons(
                    xal_kind_join(head(rn), head(rs)),
                    concat("(match ", lv, " with | none => ", tail(rn), " | some ", lv, " => ", tail(rs), ")")
                )
            } else {
                None
            }
        } else {
            let rc = xal_typed_expr(cond_e, vt, tsigs, tenv, true, sym("bool"));
            let vt_t = xal_vt_add_nz_from_pred(cond_e, vt);
            let vt_f = xal_vt_add_nz_from_pred(vec![sym("not"), cond_e], vt);
            let rt0 = xal_typed_expr(nth(1, args), vt_t, tsigs, tenv, None, expected_k);
            let exp_b = (if (!expected_k.is_none()) { expected_k } else { (if rt0.is_none() { None } else { head(rt0) }) });
            let rf = xal_typed_expr(nth(2, args), vt_f, tsigs, tenv, None, exp_b);
            let rt = if (rt0.is_none() && (!rf.is_none()) && expected_k.is_none()) {
                xal_typed_expr(nth(1, args), vt_t, tsigs, tenv, None, head(rf))
            } else {
                rt0
            };
            if ((!rc.is_none()) &&
                (!rt.is_none()) &&
                (!rf.is_none()) &&
                al_truthy(&(xal_boolish_p(rc))) &&
                (!((xal_kind_join(head(rt), head(rf))).is_none()))) {
                cons(
                    xal_kind_join(head(rt), head(rf)),
                    concat("(if _h : ", tail(rc), " then ", tail(rt), " else ", tail(rf), ")")
                )
            } else {
                None
            }
        }
    } else if (al_eq(hd, sym("progn")) || al_eq(hd, sym("with-arena"))) {
        xal_typed_progn(args, vt, tsigs, tenv, expected_k)
    } else if al_eq(hd, sym("cond")) {
        xal_typed_cond(args, vt, tsigs, tenv, expected_k)
    } else if (al_eq(hd, sym("case")) && (len_2 >= 2)) {
        xal_typed_case(head(args), tail(args), vt, tsigs, tenv, expected_k)
    } else if (al_eq(hd, sym("match")) && (len_2 >= 2)) {
        xal_typed_match(head(args), tail(args), vt, tsigs, tenv, expected_k)
    } else if ((al_eq(hd, sym("let")) || al_eq(hd, sym("par-let")) || al_eq(hd, sym("let*"))) &&
        (len_2 >= 2) &&
        al_truthy(&(xal_proper_list_p(head(args))))) {
        let seq_p = al_eq(hd, sym("let*"));
        xal_let_ok_nil(
            (info(xal_typed_let_binds(head(args), vt, tsigs, tenv, seq_p, None, None, vt)))(),
            {
                let pnames = al_at(info, 0);
                let vstrs = al_at(info, 1);
                let vt2 = al_at(info, 2);
                let rbody = xal_typed_progn(tail(args), vt2, tsigs, tenv, expected_k);
                if rbody.is_none() {
                    None
                } else if (al_truthy(&(seq_p)) || pnames.is_none() || tail(pnames).is_none()) {
                    cons(head(rbody), xal_typed_let_star_emit(pnames, vstrs, tail(rbody)))
                } else {
                    cons(head(rbody), xal_emit_par_let_temps(pnames, vstrs, tail(rbody), 0, None))
                }
            }
        )
    } else {
        xal_typed_expr_call(hd, args, len_2, vt, tsigs, tenv, prop_ctx, expected_k, vmap, sop, smap, dmap)
    }
}

/// Resolve a constructor, structure operation, declared function signature, or Wave-T18 container/record op.
// local
fn xal_typed_expr_call(hd: Val, args: Val, len_2: Val, vt: Val, tsigs: Val, tenv: Val, prop_ctx: Val, expected_k: Val, vmap: Val, sop: Val, smap: Val, dmap: Val) -> Val {
    if ((!vmap.is_none()) && vmap.contains_key(hd)) {
        xal_typed_expr_adt(hd, args, len_2, vt, tsigs, tenv, expected_k, vmap, smap, dmap)
    } else if ((!sop.is_none()) && sop.contains_key(hd)) {
        xal_typed_expr_struct(hd, args, len_2, vt, tsigs, tenv, expected_k, sop, smap, dmap)
    } else if ((!vt.contains_key(hd)) && (!((xal_t21a_pred_nt(hd, smap)).is_none()))) {
        xal_t21a_typed_pred(xal_t21a_pred_nt(hd, smap), args, vt, tsigs, tenv)
    } else if tsigs.contains_key(hd) {
        let sig = tsigs.get(hd);
        let rk = al_at(sig, 0);
        let pks = al_at(sig, 1);
        let pvlens = al_at(sig, 2);
        if (!(al_truthy(&(xal_call_vlens_ok_p(args, pvlens, vt, tsigs))))) {
            None
        } else {
            xal_let_ok_nil(
                (ra(xal_typed_call_args(args, pks, vt, tsigs, tenv, None)))(),
                {
                    let cname = concat(xal_lean_ident(hd), "_typed");
                    let astrs = ra;
                    cons(rk, (if astrs.is_none() { cname } else { concat("(", cname, " ", xal_join(astrs, " "), ")") }))
                }
            )
        }
    } else {
        xal_t18_expr_dispatch(hd, args, len_2, vt, tsigs, tenv, prop_ctx, expected_k, None)
    }
}

/// Core native typed translator lowering scalars, structs, ADTs, typed vectors, and control flow to Lean terms.
pub fn xal_typed_expr_core(expr: Val, vt: Val, tsigs: Val, tenv: Val, prop_ctx: Val, expected_k: Val) -> Val {
    if numberp(expr) {
        cons(sym("int"), xal_lean_int(expr))
    } else if al_eq(expr, true) {
        cons(sym("bool"), "true")
    } else if expr.is_none() {
        if al_truthy(&(xal_opt_kind_p(expected_k))) {
            cons(expected_k, concat("(none : ", xal_kind_lean_type(expected_k), ")"))
        } else if (pairp(expected_k) && al_eq(head(expected_k), sym("rlist"))) {
            cons(expected_k, "AVal.nil")
        } else {
            cons(sym("bool"), "false")
        }
    } else if stringp(expr) {
        cons(sym("str"), xal_lean_bytes(expr))
    } else if (!xal_t12_symlit_name(expr).is_none()) {
        cons(xal_t12_symset_kind(expr), concat("(AVal.sym ", xal_lean_str(xal_t12_symlit_name(expr)), ")"))
    } else if symbolp(expr) {
        let k = vt.get(expr);
        if (!k.is_none()) {
            cons(k, xal_lean_var(expr))
        } else {
            let vmap = xal_tenv_vmap(tenv);
            if ((!vmap.is_none()) && vmap.contains_key(expr) && (al_at(vmap.get(expr), 2)).is_none()) {
                let vi = vmap.get(expr);
                let tname = al_at(vi, 0);
                let vname = al_at(vi, 1);
                let tps = al_at(vi, 4);
                let cname = concat(xal_lean_type_ident(tname), ".", xal_lean_variant_ident(vname));
                if tps.is_none() {
                    cons(vec![sym("data"), tname, None], cname)
                } else if (pairp(expected_k) &&
                    al_truthy(&(xaln_tag_p(expected_k, sym("data")))) &&
                    al_eq(head(tail(expected_k)), tname)) {
                    cons(expected_k, concat("(", cname, " : ", xal_kind_lean_type(expected_k), ")"))
                } else {
                    None
                }
            } else {
                None
            }
        }
    } else if (!pairp(expr)) {
        None
    } else if (!symbolp(head(expr))) {
        None
    } else if (!al_truthy(&(xal_proper_list_p(expr)))) {
        None
    } else {
        let hd = head(expr);
        let args = tail(expr);
        let len_2 = xal_proper_list_len(args);
        let aop = xal_typed_arith_op(hd);
        let fxop = xal_fx_bin_int_fn(hd);
        let cop = xal_typed_cmp_op(hd);
        let fx_ok = (!vt.get(19).is_none());
        let vt_2 = (if al_truthy(&(fx_ok)) { map_del(vt, 19) } else { vt });
        let vmap = xal_tenv_vmap(tenv);
        let sop = xal_tenv_sop(tenv);
        let smap = xal_tenv_smap(tenv);
        let dmap = xal_tenv_dmap(tenv);
        if (!aop.is_none()) {
            if ((aop == "Int.fdiv") || (aop == "Int.fmod")) {
                if ((!(len_2 == 2)) || (!(al_truthy(&(xal_div_divisor_safe_p(nth(1, args), vt_2, None)))))) {
                    None
                } else {
                    xal_let_ok_nil(
                        (ir(xal_int_args_typed(args, vt_2, tsigs, tenv, None, None)))(),
                        cons(xal_int_arith_kind(head(ir)), xal_int_arith_term(aop, head(ir), tail(ir)))
                    )
                }
            } else if (len_2 == 0) {
                if (aop == "+") {
                    cons(sym("int"), "0")
                } else if (aop == "*") {
                    cons(sym("int"), "1")
                } else {
                    None
                }
            } else if (len_2 == 1) {
                let r = xal_typed_expr(head(args), vt_2, tsigs, tenv, None, sym("int"));
                if (r.is_none() ||
                    (!(al_truthy(&(xaln_tag_p(r, sym("int")))) || al_truthy(&(xal_utd_int_p(head(r))))))) {
                    None
                } else if (aop == "-") {
                    cons(sym("int"), concat("(0 - ", tail(r), ")"))
                } else {
                    r
                }
            } else {
                xal_let_ok_nil(
                    (ir(xal_int_args_typed(args, vt_2, tsigs, tenv, None, None)))(),
                    cons(xal_int_arith_kind(head(ir)), xal_int_arith_term(aop, head(ir), tail(ir)))
                )
            }
        } else if (!fxop.is_none()) {
            if ((!al_truthy(&(fx_ok))) && (!(al_truthy(&(xal_fix61_expr_list_p(args, vt_2)))))) {
                None
            } else {
                let vt_fx = map_put(vt_2, 19, true);
                if (al_eq(hd, sym("fx-")) && (len_2 == 1)) {
                    let r = xal_typed_expr(head(args), vt_fx, tsigs, tenv, None, sym("int"));
                    if (r.is_none() || (!(al_truthy(&(xaln_tag_p(r, sym("int"))))))) {
                        None
                    } else {
                        cons(sym("int"), concat("(aFxSubInt 0 ", tail(r), ")"))
                    }
                } else if ((al_eq(hd, sym("fx+")) || al_eq(hd, sym("fx*"))) && (len_2 == 1)) {
                    let r = xal_typed_expr(head(args), vt_fx, tsigs, tenv, None, sym("int"));
                    if (r.is_none() || (!(al_truthy(&(xaln_tag_p(r, sym("int"))))))) {
                        None
                    } else {
                        cons(sym("int"), concat("(aFxWrap ", tail(r), ")"))
                    }
                } else if al_truthy(&(xal_fx_div_op_p(hd))) {
                    if ((!(len_2 == 2)) || (!(al_truthy(&(xal_div_divisor_safe_p(nth(1, args), vt_2, true)))))) {
                        None
                    } else {
                        xal_let_ok_nil(
                            (rs(xal_typed_expr_list(args, vt_fx, tsigs, tenv, sym("int"), None)))(),
                            cons(sym("int"), xal_fold_left(fxop, tail(rs), head(rs)))
                        )
                    }
                } else if al_truthy(&((if al_truthy(&(xal_int_bin_only_op_p(hd))) { (len_2 == 2) } else { (len_2 >= 2) }))) {
                    xal_let_ok_nil(
                        (rs(xal_typed_expr_list(args, vt_fx, tsigs, tenv, sym("int"), None)))(),
                        cons(sym("int"), xal_fold_left(fxop, tail(rs), head(rs)))
                    )
                } else {
                    None
                }
            }
        } else if (!cop.is_none()) {
            if ((!(len_2 == 2)) ||
                (al_truthy(&(xal_fx_cmp_op_p(hd))) && (!(al_truthy(&(xal_fix61_expr_list_p(args, vt_2))))))) {
                None
            } else {
                let r0 = xal_typed_expr(nth(0, args), vt_2, tsigs, tenv, None, None);
                let r1 = xal_typed_expr(nth(1, args), vt_2, tsigs, tenv, None, None);
                if ((!r0.is_none()) &&
                    (!r1.is_none()) &&
                    (al_truthy(&(xal_int_operand_pair_ok_p(head(r0), head(r1), xal_fx_cmp_op_p(hd)))) ||
                        ((head(r0) == head(r1)) && al_truthy(&(xal_t21a_nt_cmp_kind_p(hd, head(r0), tenv)))))) {
                    let is_fx = xal_fx_cmp_op_p(hd);
                    let s0 = if al_truthy(&(is_fx)) {
                        concat("(aFxWrap ", tail(r0), ")")
                    } else {
                        xal_t21a_nt_cmp_term(head(r0), tail(r0), tenv)
                    };
                    let s1 = if al_truthy(&(is_fx)) {
                        concat("(aFxWrap ", tail(r1), ")")
                    } else {
                        xal_t21a_nt_cmp_term(head(r1), tail(r1), tenv)
                    };
                    let cmp = concat(s0, " ", cop, " ", s1);
                    cons(sym("bool"), (if al_truthy(&(prop_ctx)) { cmp } else { concat("(decide (", cmp, "))") }))
                } else {
                    None
                }
            }
        } else if (al_eq(hd, sym("eq")) || al_eq(hd, sym("equal"))) {
            if (!(len_2 == 2)) {
                None
            } else {
                let r0a = xal_typed_expr(nth(0, args), vt_2, tsigs, tenv, None, None);
                let r1 = if (!r0a.is_none()) {
                    xal_typed_expr(nth(1, args), vt_2, tsigs, tenv, None, head(r0a))
                } else {
                    xal_typed_expr(nth(1, args), vt_2, tsigs, tenv, None, None)
                };
                let r0 = if (r0a.is_none() && (!r1.is_none())) {
                    xal_typed_expr(nth(0, args), vt_2, tsigs, tenv, None, head(r1))
                } else {
                    r0a
                };
                if ((!r0.is_none()) &&
                    (!r1.is_none()) &&
                    (al_truthy(&(xal_t12_sym_cmp_ok_p(head(r0), head(r1)))) ||
                        ((head(r0) == head(r1)) && al_truthy(&(xal_comparison_kind_p(hd, head(r0), tenv)))))) {
                    let cmp = concat(xal_t21a_nt_cmp_term(head(r0), tail(r0), tenv), " = ", xal_t21a_nt_cmp_term(head(r1), tail(r1), tenv));
                    cons(sym("bool"), (if al_truthy(&(prop_ctx)) { cmp } else { concat("(decide (", cmp, "))") }))
                } else {
                    None
                }
            }
        } else if al_eq(hd, sym("not")) {
            if (!(len_2 == 1)) {
                None
            } else {
                let r = xal_typed_expr(head(args), vt_2, tsigs, tenv, None, sym("bool"));
                if al_truthy(&(xal_boolish_p(r))) {
                    cons(sym("bool"), concat("(!", tail(r), ")"))
                } else {
                    None
                }
            }
        } else {
            xal_typed_expr_i64_vectors(hd, args, len_2, vt_2, tsigs, tenv, prop_ctx, expected_k, vmap, sop, smap, dmap)
        }
    }
}

