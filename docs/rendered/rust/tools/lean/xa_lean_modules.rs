// [Alien pure view (rust) | 174 fns, 0 structs | 1 effectful]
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

/// Recursively verifies that every typed-vector op (`i64`/`i32`/`u8`/`f32`) has provable bounds, ranges, or matching lengths.
pub fn xal_check_i64vec_expr(expr: Val, vt: Val, fn_name: Val, vmap: Val) -> Val {
    if vecp(expr) {
        cons(true, None)
    } else if (!pairp(expr)) {
        cons(true, None)
    } else {
        let hd = head(expr);
        if (!symbolp(hd)) {
            if al_truthy(&(xal_proper_list_p(expr))) {
                xal_check_i64vec_list(expr, vt, fn_name, vmap)
            } else {
                cons(true, None)
            }
        } else if (al_eq(hd, sym("quote")) || al_eq(hd, sym("__xa_vec_lit"))) {
            cons(true, None)
        } else if ((al_eq(hd, sym("let")) || al_eq(hd, sym("par-let")) || al_eq(hd, sym("let*"))) &&
            pairp(tail(expr)) &&
            al_truthy(&(xal_proper_list_p(head(tail(expr)))))) {
            xal_let_ok(
                (rb(xal_check_i64vec_let_binds(head(tail(expr)), vt, vt, al_eq(hd, sym("let*")), fn_name, vmap)))(),
                xal_check_i64vec_list(tail(tail(expr)), rb, fn_name, vmap)
            )
        } else if ((al_eq(hd, sym("mv-let")) || al_eq(hd, sym("bind"))) &&
            pairp(tail(expr)) &&
            pairp(tail(tail(expr)))) {
            xal_let_ok(
                (rv(xal_check_i64vec_expr(nth(2, expr), vt, fn_name, vmap)))(),
                {
                    let vt1 = if al_truthy(&(xal_proper_list_p(head(tail(expr))))) {
                        xal_vt_clear_syms(vt, xal_extract_bind_syms(head(tail(expr)), None))
                    } else {
                        vt
                    };
                    xal_check_i64vec_list(tail(tail(tail(expr))), vt1, fn_name, vmap)
                }
            )
        } else if (al_eq(hd, sym("lambda")) && pairp(tail(expr))) {
            let vt1 = if al_truthy(&(xal_proper_list_p(head(tail(expr))))) {
                xal_bind_lambda_vlen_params(
                    head(tail(expr)),
                    xal_vt_clear_syms(vt, xal_extract_bind_syms(head(tail(expr)), None))
                )
            } else {
                vt
            };
            let rest = tail(tail(expr));
            let body = if (pairp(rest) &&
                    al_truthy(&(xal_arrow_sym_p(head(rest)))) &&
                    pairp(tail(rest)) &&
                    pairp(tail(tail(rest)))) {
                tail(tail(rest))
            } else {
                rest
            };
            xal_check_i64vec_list(body, vt1, fn_name, vmap)
        } else if (al_eq(hd, sym("if")) &&
            al_truthy(&(xal_proper_list_p(expr))) &&
            ((xal_proper_list_len(expr) == 3) || (xal_proper_list_len(expr) == 4))) {
            let cond_e = nth(1, expr);
            xal_let_ok(
                (rc(xal_check_i64vec_expr(cond_e, vt, fn_name, vmap)))(),
                {
                    let rt = xal_check_i64vec_expr(nth(2, expr), xal_vt_add_nz_from_pred(cond_e, vt), fn_name, vmap);
                    if head(rt).is_none() {
                        rt
                    } else if (xal_proper_list_len(expr) == 4) {
                        xal_check_i64vec_expr(nth(3, expr), xal_vt_add_nz_from_pred(vec![sym("not"), cond_e], vt), fn_name, vmap)
                    } else {
                        cons(true, None)
                    }
                }
            )
        } else if al_eq(hd, sym("cond")) {
            xal_check_i64vec_cond(tail(expr), vt, fn_name, vmap)
        } else if ((al_eq(hd, sym("match")) || al_eq(hd, sym("case"))) && pairp(tail(expr))) {
            xal_let_ok(
                (rs(xal_check_i64vec_expr(head(tail(expr)), vt, fn_name, vmap)))(),
                xal_check_i64vec_match_clauses(tail(tail(expr)), vt, al_eq(hd, sym("match")), fn_name, vmap)
            )
        } else if al_truthy(&(xal_t21c_vecx_op_p(hd))) {
            let args = tail(expr);
            let ra = if al_truthy(&(xal_proper_list_p(args))) {
                xal_check_i64vec_list(args, vt, fn_name, vmap)
            } else {
                cons(true, None)
            };
            if head(ra).is_none() {
                ra
            } else {
                xal_t21c_audit_vecx_expr(hd, args, vt, fn_name)
            }
        } else if al_truthy(&(xal_vec_safe_op_p(hd))) {
            let args = tail(expr);
            let ra = if al_truthy(&(xal_proper_list_p(args))) {
                xal_check_i64vec_list(args, vt, fn_name, vmap)
            } else {
                cons(true, None)
            };
            if head(ra).is_none() {
                ra
            } else if (al_truthy(&(xal_proper_list_p(args))) && al_truthy(&(xal_vec_safe_p(hd, args, vt)))) {
                cons(true, None)
            } else {
                cons(
                    None,
                    concat("Lean verify error: unsafe ", hd.to_string(), " in ", fn_name, " (missing provable bounds, range, or matching length guard)")
                )
            }
        } else {
            if al_truthy(&(xal_proper_list_p(tail(expr)))) {
                xal_check_i64vec_list(tail(expr), vt, fn_name, vmap)
            } else {
                cons(true, None)
            }
        }
    }
}

/// Audits `requires` clauses for typed-vector safety while accumulating their predicate facts into `vt`.
pub fn xal_check_i64vec_reqs(reqs: Val, vt: Val, fn_name: Val, vmap: Val) -> Val {
    if reqs.is_none() {
        cons(true, vt)
    } else {
        xal_let_ok(
            (r(xal_check_i64vec_expr(head(reqs), vt, fn_name, vmap)))(),
            xal_check_i64vec_reqs(tail(reqs), xal_vt_add_nz_from_pred(head(reqs), vt), fn_name, vmap)
        )
    }
}

/// Worklist scan checking whether any expression references a typed-vector safe op so top-level i64-vec checking can skip irrelevant forms.
pub fn xal_has_vec_safe_op_loop(stk: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let expr = head(stk);
        let rem = tail(stk);
        if pairp(expr) {
            let hd = head(expr);
            let tl = tail(expr);
            if symbolp(hd) {
                if (al_truthy(&(xal_vec_safe_op_p(hd))) || al_truthy(&(xal_t21c_vecx_op_p(hd)))) {
                    true
                } else {
                    xal_has_vec_safe_op_loop((if tl.is_none() { rem } else { cons(tl, rem) }))
                }
            } else if pairp(hd) {
                xal_has_vec_safe_op_loop((if tl.is_none() { cons(hd, rem) } else { cons(hd, cons(tl, rem)) }))
            } else {
                xal_has_vec_safe_op_loop((if tl.is_none() { rem } else { cons(tl, rem) }))
            }
        } else if vecp(expr) {
            xal_has_vec_safe_op_loop(rem)
        } else {
            xal_has_vec_safe_op_loop(rem)
        }
    }
}

/// One pass verifying non-recursive zero-`requires` defuns whose bodies statically match their declared packed-vector return length.
// local
fn xal_collect_defun_ret_vlens_pass(defuns: Val, smap: Val, dmap: Val, acc: Val, changed: Val) -> Val {
    if defuns.is_none() {
        cons(changed, acc)
    } else {
        let d = head(defuns);
        let nm = al_at(d, 0);
        let vl = xal_packed_vec_type_len(al_at(d, 4));
        if (vl.is_none() ||
            acc.contains_key(nm) ||
            (!((al_at(d, 6)).is_none())) ||
            (!((al_at(d, 12)).is_none()))) {
            xal_collect_defun_ret_vlens_pass(tail(defuns), smap, dmap, acc, changed)
        } else {
            let vt0a = xal_bind_i64_params_only(al_at(d, 1), al_at(d, 3), HashMap::new(), smap, dmap, None);
            let vt0 = (if map_keys(acc).is_none() { vt0a } else { map_put(vt0a, 14, acc) });
            if (xal_progn_exact_vec_len(al_at(d, 2), vt0, None) == vl) {
                xal_collect_defun_ret_vlens_pass(tail(defuns), smap, dmap, map_put(acc, nm, cons(vl, xal_param_vlens_list(al_at(d, 3), None))), true)
            } else {
                xal_collect_defun_ret_vlens_pass(tail(defuns), smap, dmap, acc, changed)
            }
        }
    }
}

/// Fixed-point collection of `{fn-sym -> (ret-len . param-vlens)}` only for zero-`requires` defuns with verified body length.
// local
fn xal_collect_defun_ret_vlens(defuns: Val, smap: Val, dmap: Val, acc: Val) -> Val {
    let res = xal_collect_defun_ret_vlens_pass(defuns, smap, dmap, acc, None);
    if al_truthy(&(head(res))) {
        xal_collect_defun_ret_vlens(defuns, smap, dmap, tail(res))
    } else {
        tail(res)
    }
}

/// Runs the typed-vector soundness audit across every pure function's preconditions, body, postconditions, and measures.
// local
fn xal_check_i64vec_defuns_loop(defuns: Val, smap: Val, dmap: Val, vmap: Val, fn_vlens: Val) -> Val {
    if defuns.is_none() {
        cons(true, None)
    } else {
        let d = head(defuns);
        let body = al_at(d, 2);
        let reqs = al_at(d, 6);
        let ens = al_at(d, 7);
        let decs = al_at(d, 8);
        let stk = xal_rev_append(reqs, xal_rev_append(ens, xal_rev_append(decs, body)));
        if (!al_truthy(&(xal_has_vec_safe_op_loop(stk)))) {
            xal_check_i64vec_defuns_loop(tail(defuns), smap, dmap, vmap, fn_vlens)
        } else {
            let nm = (al_at(d, 0)).to_string();
            let params = al_at(d, 1);
            let ptypes = al_at(d, 3);
            let ret_ty = al_at(d, 4);
            let fn_tparams = al_at(d, 12);
            let smap1 = xal_map_del_syms(smap, fn_tparams);
            let dmap1 = xal_map_del_syms(dmap, fn_tparams);
            let ret_k = xal_type_kind(ret_ty, smap1, dmap1);
            let allow_big = (if pairp(ret_k) { xaln_tag_p(ret_k, sym("struct")) } else { None });
            let vt0a = xal_bind_i64_params_only(params, ptypes, HashMap::new(), smap1, dmap1, allow_big);
            let vt0 = (if map_keys(fn_vlens).is_none() { vt0a } else { map_put(vt0a, 14, fn_vlens) });
            xal_let_ok(
                (vt(xal_check_i64vec_reqs(reqs, vt0, nm, vmap)))(
                    rb(xal_check_i64vec_list(body, vt, nm, vmap)),
                    re(xal_check_i64vec_list(ens, vt, nm, vmap)),
                    rd(xal_check_i64vec_list(decs, vt, nm, vmap))
                ),
                xal_check_i64vec_defuns_loop(tail(defuns), smap, dmap, vmap, fn_vlens)
            )
        }
    }
}

/// Entry point running the typed-vector soundness audit across all pure functions with verified return-length propagation.
pub fn xal_check_i64vec_defuns(defuns: Val, smap: Val, dmap: Val, vmap: Val) -> Val {
    xal_check_i64vec_defuns_loop(defuns, smap, dmap, vmap, xal_collect_defun_ret_vlens(defuns, smap, dmap, HashMap::new()))
}

/// Verify typed-vector safety across both sides of every parsed `law`, `bidi-law`, or `verify-theorem`.
pub fn xal_check_i64vec_laws(laws: Val, vmap: Val) -> Val {
    if laws.is_none() {
        cons(true, None)
    } else {
        let f = head(laws);
        xal_let_ok(
            (r(
                xal_check_i64vec_list(
                    vec![nth(3, f), nth(4, f)],
                    HashMap::new(),
                    concat("law ", head(tail(f)).to_string()),
                    vmap
                )
            ))(),
            xal_check_i64vec_laws(tail(laws), vmap)
        )
    }
}

/// Verify typed-vector safety for non-declaration top-level expressions when a vector-safe op is present.
pub fn xal_check_i64vec_top_other(top_other: Val, vmap: Val) -> Val {
    if top_other.is_none() {
        cons(true, None)
    } else {
        xal_let_ok(
            (r(xal_check_i64vec_expr(head(top_other), HashMap::new(), "top-level", vmap)))(),
            xal_check_i64vec_top_other(tail(top_other), vmap)
        )
    }
}

/// Run typed-vector safety verification across pre-parsed defuns, laws, and (when vector-safe ops appear) other top-level expressions.
pub fn xal_check_i64vec_parsed(defuns: Val, laws: Val, top_other: Val, tenv: Val) -> Val {
    let smap = xal_tenv_smap(tenv);
    let dmap = xal_tenv_dmap(tenv);
    let vmap = xal_tenv_vmap(tenv);
    xal_let_ok(
        (rd(xal_check_i64vec_defuns(defuns, smap, dmap, vmap)))(rl((if laws.is_none() { cons(true, None) } else { xal_check_i64vec_laws(laws, vmap) }))),
        if (top_other.is_none() || (!al_truthy(&(xal_has_vec_safe_op_loop(top_other))))) {
            cons(true, None)
        } else {
            xal_check_i64vec_top_other(top_other, vmap)
        }
    )
}

/// Classifies a type annotation as the exact `int` ('intx), the numeric union `num` ('num), or neither,
/// looking through `(? T)` and `(or ...)` so an optional or union-typed value keeps its tag.
pub fn xal_in_tag_of_type(ty: Val) -> Val {
    if al_truthy(&(xal_int_exact_type_p(ty))) {
        sym("intx")
    } else if al_truthy(&(xal_num_type_p(ty))) {
        sym("num")
    } else if (!(pairp(ty) && al_truthy(&(xal_proper_list_p(ty))) && symbolp(head(ty)) && (!head(ty).is_none()))) {
        None
    } else {
        let h = xal_unbang_type_str(head(ty));
        if ((h == "?") && (xal_proper_list_len(tail(ty)) == 1)) {
            xal_in_tag_of_type(head(tail(ty)))
        } else if (h == "or") {
            xal_in_tag_of_list(tail(ty), None)
        } else {
            None
        }
    }
}

/// Joins the tags of a union's members: `num` dominates, then `intx`.
pub fn xal_in_tag_of_list(tys: Val, acc: Val) -> Val {
    if (!pairp(tys)) {
        acc
    } else {
        let tg = xal_in_tag_of_type(head(tys));
        xal_in_tag_of_list(tail(tys), (if al_eq(acc, sym("num")) { acc } else { (if tg.is_none() { acc } else { tg }) }))
    }
}

/// Element type of a container type, the type a `car`, `at`, `nth` or `vec-ref` read yields.
pub fn xal_in_elem_ty(ty: Val) -> Val {
    if (!(pairp(ty) && al_truthy(&(xal_proper_list_p(ty))) && symbolp(head(ty)) && (!head(ty).is_none()))) {
        None
    } else {
        let h = xal_unbang_type_str(head(ty));
        let n = xal_proper_list_len(tail(ty));
        if (((h == "list") || (h == "pvec")) && (n == 1)) {
            head(tail(ty))
        } else if ((h == "vec") && (n >= 1)) {
            head(tail(ty))
        } else if ((h == "pair") && (n == 2)) {
            head(tail(ty))
        } else if ((h == "?") && (n == 1)) {
            xal_in_elem_ty(head(tail(ty)))
        } else {
            None
        }
    }
}

/// Recognizes every fixnum-only (`fx`-prefixed) operator, whose wrap/trap semantics need a proved fix61 range.
pub fn xal_in_fx_op_p(op: Val) -> Val {
    if symbolp(op) {
        if (!op.is_none()) {
            if (!(al_eq(op, true))) {
                {
                    let s = string_downcase(op.to_string());
                    ((s.len() >= 3) && ((al_at(s, 0) == 102) && (al_at(s, 1) == 120)))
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

/// Recognizes the arithmetic and comparison operators that have no faithful model over the `num` union.
pub fn xal_in_arith_op_p(op: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("+") {
        true
    } else if __xar_case_k == sym("-") {
        true
    } else if __xar_case_k == sym("*") {
        true
    } else if __xar_case_k == sym("/") {
        true
    } else if __xar_case_k == sym("mod") {
        true
    } else if __xar_case_k == sym("rem") {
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
    } else {
        xal_in_fx_op_p(op)
    }
}

/// Recognizes the integer arithmetic heads whose result type is the join of their operand types.
pub fn xal_in_arith_head_p(op: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("+") {
        true
    } else if __xar_case_k == sym("-") {
        true
    } else if __xar_case_k == sym("*") {
        true
    } else if __xar_case_k == sym("/") {
        true
    } else if __xar_case_k == sym("mod") {
        true
    } else if __xar_case_k == sym("rem") {
        true
    } else {
        None
    }
}

/// Recognizes the reads that yield a container's element type.
pub fn xal_in_elem_read_p(op: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("car") {
        true
    } else if __xar_case_k == sym("cadr") {
        true
    } else if __xar_case_k == sym("at") {
        true
    } else if __xar_case_k == sym("nth") {
        true
    } else if __xar_case_k == sym("vec-ref") {
        true
    } else if __xar_case_k == sym("pvec-ref") {
        true
    } else if __xar_case_k == sym("list-head-or") {
        true
    } else if __xar_case_k == sym("vec-get-or") {
        true
    } else if __xar_case_k == sym("pvec-get-or") {
        true
    } else {
        None
    }
}

/// Recognizes the packed-vector operations whose element argument the runtime range-checks as `i64` or `f32`.
pub fn xal_in_packed_op_p(op: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("i64-vec-make") {
        true
    } else if __xar_case_k == sym("i64-vec-set") {
        true
    } else if __xar_case_k == sym("i32-vec-make") {
        true
    } else if __xar_case_k == sym("i32-vec-set") {
        true
    } else if __xar_case_k == sym("u8-vec-make") {
        true
    } else if __xar_case_k == sym("u8-vec-set") {
        true
    } else if __xar_case_k == sym("f32-vec-make") {
        true
    } else if __xar_case_k == sym("f32-vec-set") {
        true
    } else if __xar_case_k == sym("f32-vec-scale") {
        true
    } else if __xar_case_k == sym("f64-vec-make") {
        true
    } else if __xar_case_k == sym("f64-vec-set") {
        true
    } else {
        None
    }
}

/// Joins two static types at a control-flow merge for tag purposes: the more dangerous tag wins.
pub fn xal_in_join_ty(a: Val, b: Val) -> Val {
    let ta = xal_in_tag_of_type(a);
    let tb = xal_in_tag_of_type(b);
    if (al_eq(ta, sym("num")) || al_eq(tb, sym("num"))) {
        sym("num")
    } else if al_eq(ta, sym("intx")) {
        a
    } else if al_eq(tb, sym("intx")) {
        b
    } else {
        None
    }
}

/// Joins the static types of a list of alternatives.
pub fn xal_in_join_list(es: Val, env: Val, acc: Val) -> Val {
    if (!pairp(es)) {
        acc
    } else {
        xal_in_join_list(tail(es), env, xal_in_join_ty(acc, xal_in_ty_of(head(es), env)))
    }
}

/// Static type of the last expression of a body, the value a `let`, `progn` or clause produces.
pub fn xal_in_last_ty(es: Val, env: Val) -> Val {
    if (!pairp(es)) {
        None
    } else if (!pairp(tail(es))) {
        xal_in_ty_of(head(es), env)
    } else {
        xal_in_last_ty(tail(es), env)
    }
}

/// Static types of the bodies of `cond`, `case` or `match` clauses, joined.
pub fn xal_in_clauses_ty(cls: Val, env: Val, skip: Val, acc: Val) -> Val {
    if (!pairp(cls)) {
        acc
    } else {
        let cl = head(cls);
        xal_in_clauses_ty(tail(cls), env, skip, if (pairp(cl) && al_truthy(&(xal_proper_list_p(cl)))) {
            xal_in_join_ty(acc, xal_in_last_ty((if al_truthy(&(skip)) { tail(cl) } else { cl }), env))
        } else {
            acc
        })
    }
}

/// Extends the variable-type environment with one `let`/`let*` binding list.
pub fn xal_in_bind_env(binds: Val, env: Val, cur: Val, seq_p: Val) -> Val {
    if (!pairp(binds)) {
        cur
    } else {
        let b = head(binds);
        if (!(pairp(b) && (xal_proper_list_len(b) == 2))) {
            xal_in_bind_env(tail(binds), env, cur, seq_p)
        } else {
            let lp = xal_let_lhs_parts(head(b));
            xal_in_bind_env(tail(binds), env, if lp.is_none() {
                cur
            } else {
                xal_in_env_put(cur, al_at(lp, 0), if al_truthy(&(al_at(lp, 1))) {
                    al_at(lp, 2)
                } else {
                    xal_in_ty_of(head(tail(b)), (if al_truthy(&(seq_p)) { cur } else { env }))
                })
            }, seq_p)
        }
    }
}

/// Records one variable's static type (nil clears a shadowed outer binding).
pub fn xal_in_env_put(env: Val, nm: Val, ty: Val) -> Val {
    if (symbolp(nm) && (!nm.is_none()) && (!(al_eq(nm, true)))) {
        vec![map_put(al_at(env, 0), nm, ty), al_at(env, 1), al_at(env, 2), al_at(env, 3), al_at(env, 4)]
    } else {
        env
    }
}

/// Clears a list of binder names so an inner binder never inherits an outer type.
pub fn xal_in_env_clear(env: Val, names: Val) -> Val {
    if names.is_none() {
        env
    } else {
        xal_in_env_clear(xal_in_env_put(env, head(names), None), tail(names))
    }
}

/// Extends the environment with a typed parameter list (`(x int)` annotations; bare names clear).
pub fn xal_in_env_params(ps: Val, env: Val) -> Val {
    if (!pairp(ps)) {
        env
    } else {
        let p = head(ps);
        let nm = (if pairp(p) { head(p) } else { p });
        let ty = (if (pairp(p) && (xal_proper_list_len(p) >= 2)) { head(tail(p)) } else { None });
        xal_in_env_params(tail(ps), xal_in_env_put(env, nm, ty))
    }
}

/// Binds a `match` pattern: a bare variable takes the scrutinee's type, a data-variant pattern binds each
/// field to its declared field type, and every other binder is cleared.
pub fn xal_in_bind_pat(pat: Val, sty: Val, env: Val) -> Val {
    let vmap = al_at(env, 2);
    let env0 = xal_in_env_clear(env, xal_collect_pat_vars(pat, vmap, None));
    if (symbolp(pat) && (!pat.is_none()) && (!(al_eq(pat, true))) && (!vmap.contains_key(pat))) {
        xal_in_env_put(env0, pat, sty)
    } else {
        xal_in_bind_pat_fields(pat, env0, vmap)
    }
}

/// Binds the positional fields of a data-variant pattern to their declared field types, at any depth.
pub fn xal_in_bind_pat_fields(pat: Val, env: Val, vmap: Val) -> Val {
    if (!(pairp(pat) && al_truthy(&(xal_proper_list_p(pat))))) {
        env
    } else if (symbolp(head(pat)) && (!head(pat).is_none()) && vmap.contains_key(head(pat))) {
        xal_in_bind_pat_args(tail(pat), al_at(vmap.get(head(pat)), 3), env, vmap)
    } else {
        xal_in_bind_pat_list(pat, env, vmap)
    }
}

/// Binds one data-variant pattern's arguments to the variant's declared field types.
pub fn xal_in_bind_pat_args(args: Val, ftypes: Val, env: Val, vmap: Val) -> Val {
    if (!pairp(args)) {
        env
    } else {
        let a = head(args);
        let ft = al_list_head_or(ftypes, None);
        let env1 = if (symbolp(a) && (!a.is_none()) && (!(al_eq(a, true)))) {
            xal_in_env_put(env, a, ft)
        } else {
            xal_in_bind_pat_fields(a, env, vmap)
        };
        xal_in_bind_pat_args(tail(args), (if pairp(ftypes) { tail(ftypes) } else { None }), env1, vmap)
    }
}

/// Walks a sub-pattern list rebinding every nested data-variant pattern it contains.
pub fn xal_in_bind_pat_list(xs: Val, env: Val, vmap: Val) -> Val {
    if (!pairp(xs)) {
        env
    } else {
        xal_in_bind_pat_list(tail(xs), xal_in_bind_pat_fields(head(xs), env, vmap), vmap)
    }
}

/// Static types of a `match`/`recv-match` arm body list, joined, with pattern binders bound.
pub fn xal_in_match_ty(cls: Val, sty: Val, env: Val, acc: Val) -> Val {
    if (!pairp(cls)) {
        acc
    } else {
        let cl = head(cls);
        if (!(pairp(cl) && al_truthy(&(xal_proper_list_p(cl))))) {
            xal_in_match_ty(tail(cls), sty, env, acc)
        } else {
            let sr = xal_split_match_clause(cl);
            if (al_at(sr, 0)).is_none() {
                xal_in_match_ty(tail(cls), sty, env, acc)
            } else {
                xal_in_match_ty(tail(cls), sty, env, xal_in_join_ty(acc, xal_in_last_ty(al_at(sr, 4), xal_in_bind_pat(al_at(sr, 1), sty, env))))
            }
        }
    }
}

/// Binds the targets of a `bind`/`mv-let` to the component types of a direct `(values ...)` producer.
pub fn xal_in_bind_mv(vars: Val, prod: Val, env: Val) -> Val {
    let vs = xal_mv_binder_syms(vars, None);
    if (pairp(prod) &&
        al_truthy(&(xaln_tag_p(prod, sym("values")))) &&
        al_truthy(&(xal_proper_list_p(prod)))) {
        xal_in_bind_mv_loop(vs, tail(prod), env)
    } else {
        xal_in_env_clear(env, vs)
    }
}

/// Binds each `bind` target to the static type of the matching `(values ...)` component.
pub fn xal_in_bind_mv_loop(vs: Val, es: Val, env: Val) -> Val {
    if vs.is_none() {
        env
    } else {
        xal_in_bind_mv_loop(tail(vs), (if pairp(es) { tail(es) } else { None }), xal_in_env_put(env, head(vs), (if pairp(es) { xal_in_ty_of(head(es), env) } else { None })))
    }
}

/// Static type of an applied lambda `((lambda (p ...) body) arg ...)`, with its parameters bound to the
/// argument types so a value passed into an untyped lambda keeps its type.
pub fn xal_in_lambda_app_ty(hd: Val, args: Val, env: Val) -> Val {
    if (!(al_truthy(&(xal_proper_list_p(hd))) &&
        (xal_proper_list_len(hd) >= 3) &&
        al_truthy(&(xal_proper_list_p(head(tail(hd))))))) {
        None
    } else {
        xal_in_last_ty(tail(tail(hd)), xal_in_lambda_env(head(tail(hd)), args, env))
    }
}

/// Binds an applied lambda's parameters to the static types of the arguments at the call.
pub fn xal_in_lambda_env(ps: Val, args: Val, env: Val) -> Val {
    if (!pairp(ps)) {
        env
    } else {
        let p = head(ps);
        let nm = (if pairp(p) { head(p) } else { p });
        let dty = (if (pairp(p) && (xal_proper_list_len(p) >= 2)) { head(tail(p)) } else { None });
        let aty = (if pairp(args) { xal_in_ty_of(head(args), env) } else { None });
        xal_in_lambda_env(tail(ps), (if pairp(args) { tail(args) } else { None }), xal_in_env_put(env, nm, (if dty.is_none() { aty } else { dty })))
    }
}

/// Static type of an expression: tracked variables, callee results, struct and variant field reads, element
/// reads, arithmetic joins and every control-flow merge.  nil means "not tracked", never "safe to wrap".
pub fn xal_in_ty_of(e: Val, env: Val) -> Val {
    if numberp(e) {
        None
    } else if (symbolp(e) && (!e.is_none()) && (!(al_eq(e, true)))) {
        al_map_get_or(al_at(env, 0), e, None)
    } else if (!(pairp(e) && al_truthy(&(xal_proper_list_p(e))))) {
        None
    } else if (pairp(head(e)) && al_eq(head(head(e)), sym("lambda"))) {
        xal_in_lambda_app_ty(head(e), tail(e), env)
    } else if (!(symbolp(head(e)) && (!head(e).is_none()))) {
        None
    } else if (al_at(env, 0)).contains_key(head(e)) {
        None
    } else {
        let hd = head(e);
        let args = tail(e);
        let n = xal_proper_list_len(tail(e));
        if (al_eq(hd, sym("quote")) || al_eq(hd, sym("quasiquote"))) {
            None
        } else if (al_eq(hd, sym("if")) && (n >= 3)) {
            xal_in_join_ty(xal_in_ty_of(nth(2, e), env), xal_in_ty_of(nth(3, e), env))
        } else if (al_eq(hd, sym("if")) && (n == 2)) {
            xal_in_ty_of(nth(2, e), env)
        } else if al_eq(hd, sym("progn")) {
            xal_in_last_ty(args, env)
        } else if ((al_eq(hd, sym("let")) || al_eq(hd, sym("let*")) || al_eq(hd, sym("par-let"))) &&
            (n >= 1) &&
            al_truthy(&(xal_proper_list_p(head(args))))) {
            xal_in_last_ty(tail(args), xal_in_bind_env(head(args), env, env, (!(al_eq(hd, sym("let"))))))
        } else if al_eq(hd, sym("cond")) {
            xal_in_clauses_ty(args, env, true, None)
        } else if (al_eq(hd, sym("case")) && (n >= 1)) {
            xal_in_clauses_ty(tail(args), env, true, None)
        } else if ((al_eq(hd, sym("match")) || al_eq(hd, sym("recv-match"))) && (n >= 1)) {
            xal_in_match_ty(tail(args), xal_in_ty_of(head(args), env), env, None)
        } else if ((al_eq(hd, sym("bind")) || al_eq(hd, sym("mv-let"))) &&
            (n >= 2) &&
            al_truthy(&(xal_proper_list_p(head(args))))) {
            xal_in_last_ty(tail(tail(args)), xal_in_bind_mv(head(args), nth(1, args), env))
        } else if (al_eq(hd, sym("with-arena")) && (n >= 1)) {
            xal_in_last_ty(args, env)
        } else if (al_eq(hd, sym("catch-return")) && (n >= 1)) {
            xal_in_last_ty(args, env)
        } else if al_truthy(&(xal_in_arith_head_p(hd))) {
            xal_in_join_list(args, env, None)
        } else if (al_truthy(&(xal_in_elem_read_p(hd))) && (n >= 1)) {
            xal_in_elem_ty(xal_in_ty_of((if al_eq(hd, sym("nth")) { nth(2, e) } else { head(args) }), env))
        } else if (al_at(env, 3)).contains_key(hd) {
            let rec = (al_at(env, 3)).get(hd);
            if al_eq(al_at(rec, 0), sym("get")) {
                al_at(rec, 3)
            } else if al_eq(al_at(rec, 0), sym("make")) {
                al_at(rec, 1)
            } else {
                None
            }
        } else if (al_at(env, 1)).contains_key(hd) {
            (al_at(env, 1)).get(hd)
        } else {
            None
        }
    }
}

/// The static tag of an expression: the only two tags this pass acts on.
pub fn xal_in_tag(e: Val, env: Val) -> Val {
    xal_in_tag_of_type(xal_in_ty_of(e, env))
}

/// Reports the first argument carrying a rejected tag, or nil when every argument is acceptable.
pub fn xal_in_bad_arg(args: Val, env: Val, want_num_only: Val) -> Val {
    if (!pairp(args)) {
        None
    } else {
        let tg = xal_in_tag(head(args), env);
        if (al_eq(tg, sym("num")) || ((!al_truthy(&(want_num_only))) && al_eq(tg, sym("intx")))) {
            cons(tg, head(args))
        } else {
            xal_in_bad_arg(tail(args), env, want_num_only)
        }
    }
}

/// Rejects an operator application whose operand is statically `int` (fx ops) or `num` (all arithmetic).
pub fn xal_in_check_op(hd: Val, args: Val, env: Val, where_: Val) -> Val {
    let is_fx = xal_in_fx_op_p(hd);
    let is_ar = xal_in_arith_op_p(hd);
    if (!(al_truthy(&(is_fx)) || al_truthy(&(is_ar)))) {
        cons(true, None)
    } else {
        let bad = xal_in_bad_arg(args, env, (!al_truthy(&(is_fx))));
        if bad.is_none() {
            cons(true, None)
        } else if al_eq(head(bad), sym("intx")) {
            cons(
                None,
                concat("Type error: fixnum-only operator ", hd.to_string(), " applied to the exact integer ", format_sexp(tail(bad)), " in ", where_, ": an int carries no 61-bit fixnum range")
            )
        } else {
            cons(
                None,
                concat("Type error: operator ", hd.to_string(), " applied to the num value ", format_sexp(tail(bad)), " in ", where_, ": arithmetic over num is unmodelled float arithmetic")
            )
        }
    }
}

/// Rejects an `int` or `num` value flowing into a position the runtime range-checks as `i64`: narrowing is
/// never free, so it fails closed instead of extracting an unchecked boundary.
pub fn xal_in_check_narrow(ty: Val, e: Val, env: Val, where_: Val, what: Val) -> Val {
    let tg = xal_in_tag(e, env);
    if (tg.is_none() || (!(al_truthy(&(xal_i64_type_p(ty))) || al_truthy(&(xal_f64_type_p(ty)))))) {
        cons(true, None)
    } else {
        cons(
            None,
            concat("Type error: ", (if al_eq(tg, sym("intx")) { "exact integer " } else { "num value " }), format_sexp(e), " flows into the ", xal_unbang_type_str(ty), " ", what, " in ", where_, ": narrowing needs a proved 61-bit fixnum range")
        )
    }
}

/// Checks every argument of a call against the callee's declared parameter types.
pub fn xal_in_check_args(args: Val, ptypes: Val, env: Val, where_: Val, callee: Val) -> Val {
    if ((!pairp(args)) || (!pairp(ptypes))) {
        cons(true, None)
    } else {
        xal_let_ok(
            (r(xal_in_check_narrow(head(ptypes), head(args), env, where_, concat("parameter of ", callee))))(),
            xal_in_check_args(tail(args), tail(ptypes), env, where_, callee)
        )
    }
}

/// Checks the element arguments of a packed-vector operation, whose values the runtime range-checks.
pub fn xal_in_check_packed(args: Val, env: Val, where_: Val, op: Val) -> Val {
    if (!pairp(args)) {
        cons(true, None)
    } else {
        let tg = xal_in_tag(head(args), env);
        if tg.is_none() {
            xal_in_check_packed(tail(args), env, where_, op)
        } else {
            cons(
                None,
                concat("Type error: ", (if al_eq(tg, sym("intx")) { "exact integer " } else { "num value " }), format_sexp(head(args)), " passed to ", op.to_string(), " in ", where_, ": a packed vector element needs a proved 61-bit fixnum range")
            )
        }
    }
}

/// Threads the audit across a list of expressions, stopping at the first rejection.
pub fn xal_in_check_list(es: Val, env: Val, where_: Val) -> Val {
    if (!pairp(es)) {
        cons(true, None)
    } else {
        xal_let_ok(
            (r(xal_in_check_expr(head(es), env, where_)))(),
            xal_in_check_list(tail(es), env, where_)
        )
    }
}

/// Checks one `let`/`let*` binding list and returns the extended environment.
pub fn xal_in_check_binds(binds: Val, env: Val, cur: Val, seq_p: Val, where_: Val) -> Val {
    if (!pairp(binds)) {
        cons(true, cur)
    } else {
        let b = head(binds);
        if (!(pairp(b) && (xal_proper_list_len(b) == 2))) {
            xal_in_check_binds(tail(binds), env, cur, seq_p, where_)
        } else {
            let ev = (if al_truthy(&(seq_p)) { cur } else { env });
            let lp = xal_let_lhs_parts(head(b));
            xal_let_ok(
                (r(xal_in_check_expr(head(tail(b)), ev, where_)))(
                    _n(
                        if ((!lp.is_none()) && al_truthy(&(al_at(lp, 1)))) {
                            xal_in_check_narrow(al_at(lp, 2), head(tail(b)), ev, where_, "binder")
                        } else {
                            cons(true, None)
                        }
                    )
                ),
                xal_in_check_binds(tail(binds), env, if lp.is_none() {
                    cur
                } else {
                    xal_in_env_put(cur, al_at(lp, 0), (if al_truthy(&(al_at(lp, 1))) { al_at(lp, 2) } else { xal_in_ty_of(head(tail(b)), ev) }))
                }, seq_p, where_)
            )
        }
    }
}

/// Audits every arm of a `match`/`recv-match` with its pattern binders bound.
pub fn xal_in_check_match(cls: Val, sty: Val, env: Val, where_: Val) -> Val {
    if (!pairp(cls)) {
        cons(true, None)
    } else {
        let cl = head(cls);
        if (!(pairp(cl) && al_truthy(&(xal_proper_list_p(cl))))) {
            xal_in_check_match(tail(cls), sty, env, where_)
        } else {
            let sr = xal_split_match_clause(cl);
            if (al_at(sr, 0)).is_none() {
                xal_in_check_match(tail(cls), sty, env, where_)
            } else {
                let env2 = xal_in_bind_pat(al_at(sr, 1), sty, env);
                xal_let_ok(
                    (rg(
                        if al_truthy(&(al_at(sr, 2))) {
                            xal_in_check_expr(al_at(sr, 3), env2, where_)
                        } else {
                            cons(true, None)
                        }
                    ))(rb(xal_in_check_list(al_at(sr, 4), env2, where_))),
                    xal_in_check_match(tail(cls), sty, env, where_)
                )
            }
        }
    }
}

/// Audits `case` clause bodies only: a clause head holds literal keys, never an applied operator.
pub fn xal_in_check_case(cls: Val, env: Val, where_: Val) -> Val {
    if (!pairp(cls)) {
        cons(true, None)
    } else {
        let cl = head(cls);
        if (!(pairp(cl) && al_truthy(&(xal_proper_list_p(cl))))) {
            xal_in_check_case(tail(cls), env, where_)
        } else {
            xal_let_ok(
                (rb(xal_in_check_list(tail(cl), env, where_)))(),
                xal_in_check_case(tail(cls), env, where_)
            )
        }
    }
}

/// Collects the binder names of a parameter list so they shadow any outer binding.
pub fn xal_in_param_syms(ps: Val, acc: Val) -> Val {
    if (!pairp(ps)) {
        reverse(acc)
    } else {
        let nm = (if pairp(head(ps)) { head(head(ps)) } else { head(ps) });
        xal_in_param_syms(tail(ps), (if (symbolp(nm) && (!nm.is_none()) && (!(al_eq(nm, true)))) { cons(nm, acc) } else { acc }))
    }
}

/// Recognizes `(fixnump x)` on a tracked variable: the Wave-T11 test whose true branch proves the value
/// is an exact integer inside the 61-bit fixnum range, so an `int` or `num` receiver narrows to `i64` there.
pub fn xal_in_fixnump_test_p(e: Val, env: Val) -> bool {
    if pairp(e) {
        if al_truthy(&(xal_proper_list_p(e))) {
            (
                (xal_proper_list_len(e) == 2) &&
                (
                    al_eq(head(e), sym("fixnump")) &&
                    (
                        (!((al_at(env, 0)).contains_key(sym("fixnump")))) &&
                        (symbolp(head(tail(e))) && ((!head(tail(e)).is_none()) && (!(al_eq(head(tail(e)), true)))))
                    )
                )
            )
        } else {
            None
        }
    } else {
        None
    }
}

/// Recursively audits one expression for every Wave-T11 fail-closed rule.
pub fn xal_in_check_expr(e: Val, env: Val, where_: Val) -> Val {
    if (!(pairp(e) && al_truthy(&(xal_proper_list_p(e))))) {
        cons(true, None)
    } else if (pairp(head(e)) && al_eq(head(head(e)), sym("lambda"))) {
        xal_let_ok(
            (ra(xal_in_check_list(tail(e), env, where_)))(),
            xal_in_check_list(tail(tail(head(e))), xal_in_lambda_env(head(tail(head(e))), tail(e), env), where_)
        )
    } else {
        let hd = head(e);
        let args = tail(e);
        let n = xal_proper_list_len(tail(e));
        if (al_eq(hd, sym("quote")) || al_eq(hd, sym("quasiquote"))) {
            cons(true, None)
        } else if ((al_eq(hd, sym("let")) || al_eq(hd, sym("let*")) || al_eq(hd, sym("par-let"))) &&
            (n >= 1) &&
            al_truthy(&(xal_proper_list_p(head(args))))) {
            xal_let_ok(
                (env2(xal_in_check_binds(head(args), env, env, (!(al_eq(hd, sym("let")))), where_)))(),
                xal_in_check_list(tail(args), env2, where_)
            )
        } else if (al_eq(hd, sym("lambda")) && (n >= 1) && al_truthy(&(xal_proper_list_p(head(args))))) {
            xal_in_check_list(tail(args), xal_in_env_params(head(args), xal_in_env_clear(env, xal_in_param_syms(head(args), None))), where_)
        } else if (al_eq(hd, sym("if")) && (n >= 2) && al_truthy(&(xal_in_fixnump_test_p(head(args), env)))) {
            xal_let_ok(
                (rc(xal_in_check_expr(head(args), env, where_)))(rt(xal_in_check_expr(nth(1, args), xal_in_env_put(env, head(tail(head(args))), sym("i64")), where_))),
                xal_in_check_list(tail(tail(args)), env, where_)
            )
        } else if ((al_eq(hd, sym("match")) || al_eq(hd, sym("recv-match"))) && (n >= 1)) {
            xal_let_ok(
                (rs(xal_in_check_expr(head(args), env, where_)))(
                    rn(
                        if al_truthy(&(xal_in_pats_all_var_p(tail(args)))) {
                            cons(true, None)
                        } else {
                            xal_in_check_no_num(head(args), env, where_, "match")
                        }
                    )
                ),
                xal_in_check_match(tail(args), xal_in_ty_of(head(args), env), env, where_)
            )
        } else if (al_eq(hd, sym("case")) && (n >= 1)) {
            xal_let_ok(
                (rs(xal_in_check_expr(head(args), env, where_)))(rn(xal_in_check_no_num(head(args), env, where_, "case"))),
                xal_in_check_case(tail(args), env, where_)
            )
        } else if ((al_eq(hd, sym("bind")) || al_eq(hd, sym("mv-let"))) &&
            (n >= 2) &&
            al_truthy(&(xal_proper_list_p(head(args))))) {
            xal_let_ok(
                (rp(xal_in_check_expr(nth(1, args), env, where_)))(),
                xal_in_check_list(tail(tail(args)), xal_in_bind_mv(head(args), nth(1, args), env), where_)
            )
        } else if (!(symbolp(hd) && (!hd.is_none()) && (!(al_eq(hd, true))))) {
            xal_in_check_list(e, env, where_)
        } else if (al_at(env, 0)).contains_key(hd) {
            xal_in_check_list(args, env, where_)
        } else {
            xal_let_ok(
                (ro(xal_in_check_op(hd, args, env, where_)))(
                    rp(
                        if al_truthy(&(xal_in_packed_op_p(hd))) {
                            xal_in_check_packed(tail(args), env, where_, hd)
                        } else {
                            cons(true, None)
                        }
                    ),
                    rc(
                        if (al_at(env, 4)).contains_key(hd) {
                            xal_in_check_args(args, (al_at(env, 4)).get(hd), env, where_, hd.to_string())
                        } else {
                            cons(true, None)
                        }
                    ),
                    rs(
                        if (al_at(env, 3)).contains_key(hd) {
                            xal_in_check_sop((al_at(env, 3)).get(hd), args, env, where_, hd)
                        } else {
                            cons(true, None)
                        }
                    ),
                    rv(
                        if (al_at(env, 2)).contains_key(hd) {
                            xal_in_check_args(args, al_at((al_at(env, 2)).get(hd), 3), env, where_, hd.to_string())
                        } else {
                            cons(true, None)
                        }
                    )
                ),
                xal_in_check_list(args, env, where_)
            )
        }
    }
}

/// Rejects dispatching on a `num` scrutinee: a literal key is compared with the runtime's `equal`, which
/// parts company with the model on a float value.
pub fn xal_in_check_no_num(e: Val, env: Val, where_: Val, what: Val) -> Val {
    if (!(al_eq(xal_in_tag(e, env), sym("num")))) {
        cons(true, None)
    } else {
        cons(
            None,
            concat("Type error: ", what, " dispatches on the num value ", format_sexp(e), " in ", where_, ": a num key comparison is unmodelled float equality")
        )
    }
}

/// True when every pattern of a `match` is a plain binder, which never compares the scrutinee.
pub fn xal_in_pats_all_var_p(cls: Val) -> Val {
    if (!pairp(cls)) {
        true
    } else if (!(pairp(head(cls)) && al_truthy(&(xal_proper_list_p(head(cls)))))) {
        true
    } else {
        let sr = xal_split_match_clause(head(cls));
        if al_truthy(&(if (al_at(sr, 0)).is_none() {
                true
            } else {
                {
                    let pat = al_at(sr, 1);
                    (symbolp(pat) && (!pat.is_none()))
                }
            })) {
            xal_in_pats_all_var_p(tail(cls))
        } else {
            None
        }
    }
}

/// Checks a struct constructor or `-with-` updater argument against the declared field type.
pub fn xal_in_check_sop(rec: Val, args: Val, env: Val, where_: Val, op: Val) -> Val {
    if al_eq(al_at(rec, 0), sym("make")) {
        xal_in_check_args(args, al_at(rec, 3), env, where_, op.to_string())
    } else if al_eq(al_at(rec, 0), sym("set")) {
        if (pairp(args) && pairp(tail(args))) {
            xal_in_check_narrow(al_at(rec, 3), nth(1, args), env, where_, concat("field of ", op.to_string()))
        } else {
            cons(true, None)
        }
    } else {
        cons(true, None)
    }
}

/// Indexes every pure function's declared return type and parameter types, so a callee result keeps its tag
/// and an argument is checked against the parameter the runtime range-checks.
pub fn xal_in_collect_sigs(defuns: Val, rets: Val, ptys: Val) -> Val {
    if defuns.is_none() {
        cons(rets, ptys)
    } else {
        xal_in_collect_sigs(tail(defuns), {
            let rt = al_at(head(defuns), 4);
            if rt.is_none() {
                rets
            } else {
                map_put(rets, al_at(head(defuns), 0), rt)
            }
        }, map_put(ptys, al_at(head(defuns), 0), al_at(head(defuns), 3)))
    }
}

/// Rebuilds `(name type)` pairs from a parsed defun's parallel parameter and parameter-type lists.
pub fn xal_in_zip_params(names: Val, types: Val, acc: Val) -> Val {
    if (!pairp(names)) {
        reverse(acc)
    } else {
        xal_in_zip_params(tail(names), (if pairp(types) { tail(types) } else { None }), cons(vec![head(names), al_list_head_or(types, None)], acc))
    }
}

/// Audits one function: its body, its contracts (where `result` carries the declared return type), its
/// termination measures, and the narrowing its own return position performs.
pub fn xal_in_check_defuns(defuns: Val, env: Val) -> Val {
    if defuns.is_none() {
        cons(true, None)
    } else {
        let d = head(defuns);
        let nm = concat("function ", (al_at(d, 0)).to_string());
        let ret = al_at(d, 4);
        let env1 = xal_in_env_params(xal_in_zip_params(al_at(d, 1), al_at(d, 3), None), env);
        let env2 = xal_in_env_put(env1, sym("result"), ret);
        xal_let_ok(
            (rb(xal_in_check_list(al_at(d, 2), env1, nm)))(
                rr(
                    if ret.is_none() {
                        cons(true, None)
                    } else {
                        xal_in_check_narrow(ret, xal_in_body_expr(al_at(d, 2)), env1, nm, "return")
                    }
                ),
                rq(xal_in_check_list(al_at(d, 6), env2, nm)),
                re(xal_in_check_list(al_at(d, 7), env2, nm)),
                rd(xal_in_check_list(al_at(d, 8), env2, nm))
            ),
            xal_in_check_defuns(tail(defuns), env)
        )
    }
}

/// The expression a function's body returns, the one its declared return type range-checks.
pub fn xal_in_body_expr(body: Val) -> Val {
    if (!pairp(body)) {
        None
    } else if (!pairp(tail(body))) {
        head(body)
    } else {
        xal_in_body_expr(tail(body))
    }
}

/// Audits both sides of every law under its quantified binders.
pub fn xal_in_check_laws(laws: Val, env: Val) -> Val {
    if laws.is_none() {
        cons(true, None)
    } else {
        let f = head(laws);
        let env2 = xal_in_env_params(nth(2, f), xal_in_env_clear(env, xal_in_param_syms(nth(2, f), None)));
        xal_let_ok(
            (r(xal_in_check_list(vec![nth(3, f), nth(4, f)], env2, concat("law ", head(tail(f)).to_string()))))(),
            xal_in_check_laws(tail(laws), env)
        )
    }
}

/// Entry point of the Wave-T11 exact-int / num audit over all parsed defuns, laws and top-level forms.
pub fn xal_check_intnum_parsed(defuns: Val, laws: Val, top_other: Val, tenv: Val) -> Val {
    let sigs = xal_in_collect_sigs(defuns, HashMap::new(), HashMap::new());
    let env = vec![HashMap::new(), head(sigs), xal_tenv_vmap(tenv), xal_tenv_sop(tenv), tail(sigs)];
    xal_let_ok(
        (rd(xal_in_check_defuns(defuns, env)))(rl(xal_in_check_laws(laws, env))),
        xal_in_check_list(top_other, env, "top-level")
    )
}

/// Checks whether a byte is an ASCII letter or underscore allowed to start a module path segment.
pub fn xal_mod_seg_start_p(c: Val) -> Val {
    (((c >= 65) && (c <= 90)) || (((c >= 97) && (c <= 122)) || (c == 95)))
}

/// Checks whether a byte is allowed inside a module path segment (alphanumeric, `_`, or `-`).
pub fn xal_mod_seg_char_p(c: Val) -> Val {
    al_or(xal_mod_seg_start_p(c), || (((c >= 48) && (c <= 57)) || (c == 45)))
}

/// Verifies that every trailing character of a module segment satisfies `xal-mod-seg-char-p`.
pub fn xal_mod_valid_seg_loop(s: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        true
    } else if al_truthy(&(xal_mod_seg_char_p(al_at(s, i)))) {
        xal_mod_valid_seg_loop(s, al_wrap((i + 1)), n)
    } else {
        None
    }
}

/// Validates a single module alias or segment name (1–64 chars, valid start and body characters).
pub fn xal_mod_valid_seg_p(s: Val) -> Val {
    if stringp(s) {
        if (s.len() >= 1) {
            if (s.len() <= 64) {
                if al_truthy(&(xal_mod_seg_start_p(al_at(s, 0)))) {
                    xal_mod_valid_seg_loop(s, 1, s.len())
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

/// Validates a dot-separated module path, enforcing non-empty segments and at most 8 segments.
pub fn xal_mod_valid_name_loop(s: Val, i: Val, n: Val, seg_len: Val, seg_cnt: Val) -> Val {
    if (i >= n) {
        ((seg_len > 0) && (seg_cnt <= 8))
    } else {
        let c = al_at(s, i);
        if (c == 46) {
            if ((seg_len == 0) || (seg_cnt >= 8)) {
                None
            } else {
                xal_mod_valid_name_loop(s, al_wrap((i + 1)), n, 0, al_wrap((seg_cnt + 1)))
            }
        } else if (seg_len == 0) {
            if al_truthy(&(xal_mod_seg_start_p(c))) {
                xal_mod_valid_name_loop(s, al_wrap((i + 1)), n, 1, seg_cnt)
            } else {
                None
            }
        } else if al_truthy(&(xal_mod_seg_char_p(c))) {
            xal_mod_valid_name_loop(s, al_wrap((i + 1)), n, al_wrap((seg_len + 1)), seg_cnt)
        } else {
            None
        }
    }
}

/// Validates a full dotted module name (1–64 chars, <= 8 segments) matching the compiler's module grammar.
pub fn xal_mod_valid_name_p(s: Val) -> Val {
    if stringp(s) {
        if (s.len() >= 1) {
            (if (s.len() <= 64) { xal_mod_valid_name_loop(s, 0, s.len(), 0, 1) } else { None })
        } else {
            None
        }
    } else {
        None
    }
}

/// Fast pre-check detecting whether a file contains any top-level `(module ...)` or `(import ...)` forms.
pub fn xal_mod_has_forms_p(forms: Val) -> Val {
    if forms.is_none() {
        None
    } else {
        let f = head(forms);
        if (pairp(f) && symbolp(head(f)) && (!head(f).is_none()) && (!(al_truthy(&(xaln_tag_p(f, true)))))) {
            let hn = string_downcase(head(f).to_string());
            if ((hn == "module") || (hn == "import")) {
                true
            } else {
                xal_mod_has_forms_p(tail(forms))
            }
        } else {
            xal_mod_has_forms_p(tail(forms))
        }
    }
}

/// Ensures a module-local declaration/export symbol contains no `/` and returns its lowercased name.
pub fn xal_mod_check_no_slash_sym(sym_2: Val, what: Val) -> Val {
    if ((!symbolp(sym_2)) || sym_2.is_none() || al_eq(sym_2, true)) {
        cons(None, concat("Module error: expected identifier for ", what))
    } else {
        let s = sym_2.to_string();
        if (xal_last_slash_loop(s, 0, -1) >= 0) {
            cons(None, concat("Module error: identifier cannot contain '/': ", s))
        } else {
            cons(true, string_downcase(s))
        }
    }
}

/// Converts a list of symbols/strings into a lowercased membership map (e.g. generic type params).
pub fn xal_mod_str_list_to_map(xs: Val, m: Val) -> Val {
    if xs.is_none() {
        m
    } else {
        xal_mod_str_list_to_map(tail(xs), map_put(m, string_downcase(head(xs).to_string()), true))
    }
}

/// Adds bare or `(name type)` parameter symbols (ignoring `&rest`) into a lowercased lexical-scope map.
pub fn xal_mod_sym_list_to_str_map(xs: Val, m: Val) -> Val {
    if xs.is_none() {
        m
    } else {
        let nm = (if pairp(head(xs)) { head(head(xs)) } else { head(xs) });
        xal_mod_sym_list_to_str_map(tail(xs), if (symbolp(nm) && (!al_truthy(&(xal_rest_sym_p(nm))))) {
            map_put(m, string_downcase(nm.to_string()), true)
        } else {
            m
        })
    }
}

/// Copies key-value entries from a source map into a destination map.
pub fn xal_mod_merge_maps(dst: Val, src_keys: Val, src: Val) -> Val {
    if src_keys.is_none() {
        dst
    } else {
        xal_mod_merge_maps(map_put(dst, head(src_keys), src.get(head(src_keys))), tail(src_keys), src)
    }
}

/// Pre-scans a module body for `struct`/`defstruct`/`data`/`type` declarations to map local type names to generic arity.
pub fn xal_mod_collect_body_tnames(body: Val, tmap: Val) -> Val {
    if body.is_none() {
        tmap
    } else {
        let f = head(body);
        if (pairp(f) && symbolp(head(f)) && (!head(f).is_none()) && (xal_proper_list_len(f) >= 2)) {
            let hn = string_downcase(head(f).to_string());
            if ((hn == "struct") || (hn == "defstruct") || (hn == "data") || (hn == "type")) {
                let hdr = xal_parse_type_header(head(tail(f)));
                if (!hdr.is_none()) {
                    xal_mod_collect_body_tnames(tail(body), map_put(tmap, al_at(hdr, 0), xal_tmap_entry_from_params(al_at(hdr, 1))))
                } else {
                    xal_mod_collect_body_tnames(tail(body), tmap)
                }
            } else {
                xal_mod_collect_body_tnames(tail(body), tmap)
            }
        } else {
            xal_mod_collect_body_tnames(tail(body), tmap)
        }
    }
}

/// Extracts the field name symbol from either a bare field or typed `(field type)` specifier.
pub fn xal_mod_field_name_sym(spec: Val) -> Val {
    if pairp(spec) {
        head(spec)
    } else {
        spec
    }
}

/// Registers a module struct's generated getter (`S-f`) and updater (`S-with-f`) names in the module defmap.
pub fn xal_mod_add_struct_defs(nstr: Val, fields: Val, defmap: Val) -> Val {
    if fields.is_none() {
        cons(true, defmap)
    } else {
        xal_let_ok(
            (fnm(xal_mod_check_no_slash_sym(xal_mod_field_name_sym(head(fields)), concat("field of struct ", nstr))))(),
            {
                let d1 = map_put(defmap, concat(nstr, "-", fnm), true);
                let d2 = map_put(d1, concat(nstr, "-with-", fnm), true);
                xal_mod_add_struct_defs(nstr, tail(fields), d2)
            }
        )
    }
}

/// Registers a module ADT variant's generated field accessor names (`V-f`) in the module defmap.
pub fn xal_mod_add_data_var_defs(vn: Val, fspecs: Val, defmap: Val) -> Val {
    if fspecs.is_none() {
        cons(true, defmap)
    } else {
        xal_let_ok(
            (fr(xal_mod_check_no_slash_sym(xal_mod_field_name_sym(head(fspecs)), concat("field of variant ", vn))))(),
            xal_mod_add_data_var_defs(vn, tail(fspecs), map_put(defmap, concat(vn, "-", fr), true))
        )
    }
}

/// Registers all variant constructors, predicates, field getters, and nullary/ctor tags for a module `data` form.
pub fn xal_mod_add_data_vars(tname: Val, vars: Val, defmap: Val, adtset: Val, mname: Val) -> Val {
    if vars.is_none() {
        cons(true, cons(defmap, adtset))
    } else {
        let v = head(vars);
        let vsym = (if symbolp(v) { v } else { (if pairp(v) { head(v) } else { None }) });
        xal_let_ok(
            (vn(xal_mod_check_no_slash_sym(vsym, concat("variant of ", tname))))(),
            {
                let fspecs = (if symbolp(v) { None } else { (if al_truthy(&(xal_proper_list_p(tail(v)))) { tail(v) } else { None }) });
                let d1 = map_put(map_put(defmap, concat(vn, "-p"), true), vn, true);
                xal_let_ok(
                    (dr(xal_mod_add_data_var_defs(vn, fspecs, d1)))(),
                    {
                        let a1 = map_put(adtset, vn, (if fspecs.is_none() { sym("nullary") } else { sym("ctor") }));
                        xal_mod_add_data_vars(tname, tail(vars), dr, a1, mname)
                    }
                )
            }
        )
    }
}

/// Validates and collects exported symbol names from an `(export ...)` form inside a module.
pub fn xal_mod_add_exports_loop(syms: Val, mname: Val, exps: Val) -> Val {
    if syms.is_none() {
        cons(true, exps)
    } else {
        xal_let_ok(
            (sr(xal_mod_check_no_slash_sym(head(syms), concat("export in module ", mname))))(),
            xal_mod_add_exports_loop(tail(syms), mname, cons(sr, exps))
        )
    }
}

/// Registers every member name of a module-scoped trait (bodyless specs, default `def` methods and Wave-T15
/// `(:type Elem)` associated types) in the module defmap, so they qualify to `m/cmp` / `m/elem` and can be exported.
pub fn xal_mod_scan_trait_methods(xs: Val, mname: Val, defmap: Val) -> Val {
    if xs.is_none() {
        cons(true, defmap)
    } else if (!pairp(xs)) {
        cons(None, concat("Trait error: malformed trait body in module ", mname))
    } else if al_truthy(&(xal_mod_super_kw_p(head(xs)))) {
        if (!pairp(tail(xs))) {
            cons(None, concat("Trait error: :super needs a supertrait list in module ", mname))
        } else {
            xal_mod_scan_trait_methods(tail(tail(xs)), mname, defmap)
        }
    } else if (!(pairp(head(xs)) && al_truthy(&(xal_proper_list_p(head(xs)))) && pairp(tail(head(xs))))) {
        cons(None, concat("Trait error: malformed method spec in module ", mname))
    } else {
        let m = head(xs);
        let h = (if symbolp(head(m)) { string_downcase(head(m).to_string()) } else { "" });
        let is_def = ((h == "def") || (h == "defun"));
        let nm = (if (al_truthy(&(is_def)) || (h == ":type")) { head(tail(m)) } else { head(m) });
        xal_let_ok(
            (hr(
                if al_truthy(&(is_def)) {
                    xal_parse_defun_header_checked(nm)
                } else {
                    cons(true, vec![nm, None])
                }
            ))(nr(xal_mod_check_no_slash_sym((if al_truthy(&(is_def)) { al_at(hr, 0) } else { nm }), concat("trait method in module ", mname)))),
            xal_mod_scan_trait_methods(tail(xs), mname, map_put(defmap, nr, true))
        )
    }
}

/// Returns (cons t (vec (reverse exps) defmap typmap adtset (reverse imps))) or (cons nil err)
pub fn xal_mod_scan_body(body: Val, mname: Val, body_tmap: Val, exps: Val, defmap: Val, typmap: Val, adtset: Val, imps: Val) -> Val {
    if body.is_none() {
        cons(true, vec![reverse(exps), defmap, typmap, adtset, reverse(imps)])
    } else {
        let f = head(body);
        if (pairp(f) && symbolp(head(f)) && (!head(f).is_none())) {
            let hn = string_downcase(head(f).to_string());
            if (hn == "module") {
                cons(None, "Module error: nested modules are not allowed")
            } else if (hn == "import") {
                let imps1 = if (al_truthy(&(xal_proper_list_p(f))) &&
                        pairp(tail(f)) &&
                        symbolp(head(tail(f))) &&
                        (!head(tail(f)).is_none()) &&
                        (!(al_eq(head(tail(f)), true)))) {
                    cons(string_downcase(head(tail(f)).to_string()), imps)
                } else {
                    imps
                };
                xal_mod_scan_body(tail(body), mname, body_tmap, exps, defmap, typmap, adtset, imps1)
            } else if (hn == "export") {
                if (!al_truthy(&(xal_proper_list_p(f)))) {
                    cons(None, concat("Module error: invalid export form in module ", mname))
                } else {
                    xal_let_ok(
                        (er(xal_mod_add_exports_loop(tail(f), mname, exps)))(),
                        xal_mod_scan_body(tail(body), mname, body_tmap, er, defmap, typmap, adtset, imps)
                    )
                }
            } else if ((hn == "def") || (hn == "def-") || (hn == "defun") || (hn == "defun-local")) {
                if (!(al_truthy(&(xal_proper_list_p(f))) && (xal_proper_list_len(f) >= 2))) {
                    cons(None, concat("Module error: malformed ", hn, " in module ", mname))
                } else if (al_truthy(&(xal_mod_where_def_p(f))) || al_truthy(&(xal_mod_constrained_def_p(f)))) {
                    xal_let_ok(
                        (nr(xal_mod_check_no_slash_sym(head(head(tail(f))), concat(hn, " in module ", mname))))(),
                        xal_mod_scan_body(tail(body), mname, body_tmap, exps, map_put(defmap, nr, true), typmap, adtset, imps)
                    )
                } else {
                    xal_let_ok(
                        hr(xal_parse_defun_header_checked(head(tail(f))))(nr(xal_mod_check_no_slash_sym(al_at(hr, 0), concat(hn, " in module ", mname)))),
                        xal_mod_scan_body(tail(body), mname, body_tmap, exps, map_put(defmap, nr, true), typmap, adtset, imps)
                    )
                }
            } else if (hn == "defvar") {
                if (!(al_truthy(&(xal_proper_list_p(f))) && (xal_proper_list_len(f) >= 2))) {
                    cons(None, concat("Module error: malformed ", hn, " in module ", mname))
                } else {
                    xal_let_ok(
                        (nr(xal_mod_check_no_slash_sym(head(tail(f)), concat(hn, " in module ", mname))))(),
                        xal_mod_scan_body(tail(body), mname, body_tmap, exps, map_put(defmap, nr, true), typmap, adtset, imps)
                    )
                }
            } else if (hn == "type") {
                if (!(al_truthy(&(xal_proper_list_p(f))) && (xal_proper_list_len(f) == 3))) {
                    cons(None, concat("Type error: malformed type alias in module ", mname))
                } else {
                    xal_let_ok(
                        hr(xal_parse_type_alias_header_checked(head(tail(f))))(aname(xal_mod_check_no_slash_sym(al_at(hr, 0), concat("type alias in module ", mname)))),
                        xal_mod_scan_body(tail(body), mname, body_tmap, exps, map_put(defmap, aname, true), map_put(typmap, aname, xal_tmap_entry_from_params(al_at(hr, 1))), adtset, imps)
                    )
                }
            } else if ((hn == "law") || (hn == "bidi-law") || (hn == "verify-theorem")) {
                if (al_truthy(&(xal_proper_list_p(f))) && (xal_proper_list_len(f) >= 5)) {
                    xal_let_ok(
                        (nr(xal_mod_check_no_slash_sym(head(tail(f)), concat(hn, " in module ", mname))))(),
                        xal_mod_scan_body(tail(body), mname, body_tmap, exps, defmap, typmap, adtset, imps)
                    )
                } else {
                    xal_mod_scan_body(tail(body), mname, body_tmap, exps, defmap, typmap, adtset, imps)
                }
            } else if (hn == "trait") {
                if (!(al_truthy(&(xal_proper_list_p(f))) &&
                    (xal_proper_list_len(f) >= 3) &&
                    pairp(head(tail(f))) &&
                    al_truthy(&(xal_proper_list_p(head(tail(f))))))) {
                    cons(None, concat("Trait error: malformed trait in module ", mname))
                } else {
                    xal_let_ok(
                        (tn(xal_mod_check_no_slash_sym(head(head(tail(f))), concat("trait in module ", mname))))(dr(xal_mod_scan_trait_methods(tail(tail(f)), mname, map_put(defmap, tn, true)))),
                        xal_mod_scan_body(tail(body), mname, body_tmap, exps, dr, xal_mod_assoc_typmap(tail(tail(f)), xal_proper_list_len(tail(head(tail(f)))), typmap), adtset, imps)
                    )
                }
            } else if (hn == "impl") {
                xal_mod_scan_body(tail(body), mname, body_tmap, exps, defmap, typmap, adtset, imps)
            } else if ((hn == "struct") || (hn == "defstruct")) {
                if (!(al_truthy(&(xal_proper_list_p(f))) && pairp(tail(f)))) {
                    cons(None, concat("Module error: invalid struct in module ", mname))
                } else {
                    let hdr = xal_parse_type_header(head(tail(f)));
                    if hdr.is_none() {
                        cons(None, concat("Module error: invalid struct header in module ", mname))
                    } else {
                        xal_let_ok(
                            (sname(xal_mod_check_no_slash_sym(al_at(hdr, 0), concat("struct in module ", mname))))(),
                            {
                                let tparams = al_at(hdr, 2);
                                let fields = xal_defstruct_raw_fields_with(tail(tail(f)), body_tmap, tparams);
                                let pres = xal_parse_param_list(fields);
                                if (head(pres).is_none() || (!((al_at(tail(pres), 3)).is_none()))) {
                                    cons(None, concat("Module error: invalid struct fields in ", sname))
                                } else {
                                    let d0 = map_put(map_put(map_put(defmap, concat(sname, "-p"), true), concat("make-", sname), true), sname, true);
                                    xal_let_ok(
                                        (dr(xal_mod_add_struct_defs(sname, fields, d0)))(),
                                        xal_mod_scan_body(tail(body), mname, body_tmap, exps, dr, map_put(typmap, sname, xal_tmap_entry_from_params(al_at(hdr, 1))), adtset, imps)
                                    )
                                }
                            }
                        )
                    }
                }
            } else if (hn == "data") {
                if (!(al_truthy(&(xal_proper_list_p(f))) && pairp(tail(f)))) {
                    cons(None, concat("Module error: invalid data type in module ", mname))
                } else {
                    let hdr = xal_parse_type_header(head(tail(f)));
                    if hdr.is_none() {
                        cons(None, concat("Module error: invalid data header in module ", mname))
                    } else {
                        xal_let_ok(
                            (tname(xal_mod_check_no_slash_sym(al_at(hdr, 0), concat("data type in module ", mname))))(),
                            {
                                let d0 = map_put(map_put(defmap, concat(tname, "-p"), true), tname, true);
                                xal_let_ok(
                                    (vr(xal_mod_add_data_vars(tname, tail(tail(f)), d0, adtset, mname)))(),
                                    xal_mod_scan_body(tail(body), mname, body_tmap, exps, head(vr), map_put(typmap, tname, xal_tmap_entry_from_params(al_at(hdr, 1))), tail(vr), imps)
                                )
                            }
                        )
                    }
                }
            } else {
                xal_mod_scan_body(tail(body), mname, body_tmap, exps, defmap, typmap, adtset, imps)
            }
        } else {
            xal_mod_scan_body(tail(body), mname, body_tmap, exps, defmap, typmap, adtset, imps)
        }
    }
}

/// Collects each module-scoped trait's method names, so exporting the trait exports its methods too (a trait
/// is useless to an importer without them, and the compiler exports them with it).
pub fn xal_mod_trait_methods_map(body: Val, acc: Val) -> Val {
    if (!pairp(body)) {
        acc
    } else {
        let f = head(body);
        if (pairp(f) &&
            al_truthy(&(xal_proper_list_p(f))) &&
            symbolp(head(f)) &&
            (!head(f).is_none()) &&
            (string_downcase(head(f).to_string()) == "trait") &&
            pairp(tail(f)) &&
            pairp(head(tail(f))) &&
            symbolp(head(head(tail(f))))) {
            xal_mod_trait_methods_map(tail(body), map_put(acc, string_downcase(head(head(tail(f))).to_string()), xal_mod_trait_method_names(tail(tail(f)), None)))
        } else {
            xal_mod_trait_methods_map(tail(body), acc)
        }
    }
}

/// Member names declared by one trait body: bodyless specs, default `def` methods and, as in the compiler's
/// module pass, associated types, so exporting a trait exports its `m/Elem` with it.
pub fn xal_mod_trait_method_names(xs: Val, acc: Val) -> Val {
    if (!pairp(xs)) {
        reverse(acc)
    } else if al_truthy(&(xal_mod_super_kw_p(head(xs)))) {
        if pairp(tail(xs)) {
            xal_mod_trait_method_names(tail(tail(xs)), acc)
        } else {
            reverse(acc)
        }
    } else if (pairp(head(xs)) &&
        al_truthy(&(xal_proper_list_p(head(xs)))) &&
        pairp(tail(head(xs))) &&
        symbolp(head(head(xs))) &&
        (!head(head(xs)).is_none())) {
        let m = head(xs);
        let h = string_downcase(head(m).to_string());
        let nm = (if ((h == "def") || (h == "defun")) { (if pairp(head(tail(m))) { head(head(tail(m))) } else { head(tail(m)) }) } else { (if (h == ":type") { head(tail(m)) } else { head(m) }) });
        xal_mod_trait_method_names(tail(xs), if (symbolp(nm) && (!nm.is_none())) {
            cons(string_downcase(nm.to_string()), acc)
        } else {
            acc
        })
    } else {
        xal_mod_trait_method_names(tail(xs), acc)
    }
}

/// Adds the method names of every exported trait to a module's export map.
pub fn xal_mod_add_trait_exports(keys: Val, tmeths: Val, exps: Val) -> Val {
    if keys.is_none() {
        exps
    } else {
        xal_mod_add_trait_exports(tail(keys), tmeths, if tmeths.contains_key(head(keys)) {
            xal_mod_str_list_to_map(tmeths.get(head(keys)), exps)
        } else {
            exps
        })
    }
}

/// Verifies that every symbol listed in a module's `(export ...)` clauses is actually defined in that module.
pub fn xal_mod_verify_exports(exps: Val, defmap: Val, mname: Val, acc: Val) -> Val {
    if exps.is_none() {
        cons(true, acc)
    } else {
        let e = head(exps);
        if (!defmap.contains_key(e)) {
            cons(None, concat("Module error: exported symbol ", e, " is not defined in module ", mname))
        } else {
            xal_mod_verify_exports(tail(exps), defmap, mname, map_put(acc, e, true))
        }
    }
}

/// Module record in modmap: (vec expmap defmap typmap adtset imps)
pub fn xal_mod_collect_loop(forms: Val, top_sym_tmap: Val, modmap: Val, mod_order: Val, topdefs: Val, toptypes: Val, topadt: Val) -> Val {
    if forms.is_none() {
        cons(true, vec![modmap, reverse(mod_order), topdefs, toptypes, topadt])
    } else {
        let f = head(forms);
        if (pairp(f) && symbolp(head(f)) && (!head(f).is_none())) {
            let hn = string_downcase(head(f).to_string());
            if (hn == "module") {
                if ((!al_truthy(&(xal_proper_list_p(f)))) ||
                    (!pairp(tail(f))) ||
                    (!symbolp(head(tail(f)))) ||
                    head(tail(f)).is_none() ||
                    al_eq(head(tail(f)), true)) {
                    cons(None, "Module error: expected (module name ...)")
                } else {
                    let mname = string_downcase(head(tail(f)).to_string());
                    if (!al_truthy(&(xal_mod_valid_name_p(mname)))) {
                        cons(None, concat("Module error: invalid module name ", head(tail(f)).to_string()))
                    } else if modmap.contains_key(mname) {
                        cons(None, concat("Module error: duplicate module ", mname))
                    } else {
                        let body = tail(tail(f));
                        let body_tmap = xal_mod_collect_body_tnames(body, top_sym_tmap);
                        xal_let_ok(
                            (sc(xal_mod_scan_body(body, mname, body_tmap, None, HashMap::new(), HashMap::new(), HashMap::new(), None)))(),
                            {
                                let exps = al_at(sc, 0);
                                let defmap = al_at(sc, 1);
                                let typmap = al_at(sc, 2);
                                let adtset = al_at(sc, 3);
                                let imps = al_at(sc, 4);
                                xal_let_ok(
                                    (vr0(xal_mod_verify_exports(exps, defmap, mname, HashMap::new())))(),
                                    {
                                        let tmeths = xal_mod_trait_methods_map(body, HashMap::new());
                                        let vr = xal_mod_add_trait_exports(map_keys(vr0), tmeths, vr0);
                                        let mrec = vec![vr, defmap, typmap, adtset, imps];
                                        xal_mod_collect_loop(tail(forms), top_sym_tmap, map_put(modmap, mname, mrec), cons(mname, mod_order), topdefs, toptypes, topadt)
                                    }
                                )
                            }
                        )
                    }
                }
            } else if ((hn == "def") || (hn == "def-") || (hn == "defun") || (hn == "defun-local")) {
                if (!(al_truthy(&(xal_proper_list_p(f))) && (xal_proper_list_len(f) >= 2))) {
                    xal_mod_collect_loop(tail(forms), top_sym_tmap, modmap, mod_order, topdefs, toptypes, topadt)
                } else if (al_truthy(&(xal_mod_where_def_p(f))) || al_truthy(&(xal_mod_constrained_def_p(f)))) {
                    xal_let_ok(
                        (nr(xal_mod_check_no_slash_sym(head(head(tail(f))), hn)))(),
                        xal_mod_collect_loop(tail(forms), top_sym_tmap, modmap, mod_order, map_put(topdefs, nr, true), toptypes, topadt)
                    )
                } else {
                    xal_let_ok(
                        hr(xal_parse_defun_header_checked(head(tail(f))))(nr(xal_mod_check_no_slash_sym(al_at(hr, 0), hn))),
                        xal_mod_collect_loop(tail(forms), top_sym_tmap, modmap, mod_order, map_put(topdefs, nr, true), toptypes, topadt)
                    )
                }
            } else if (hn == "defvar") {
                if (!(al_truthy(&(xal_proper_list_p(f))) && (xal_proper_list_len(f) >= 2))) {
                    xal_mod_collect_loop(tail(forms), top_sym_tmap, modmap, mod_order, topdefs, toptypes, topadt)
                } else {
                    xal_let_ok(
                        (nr(xal_mod_check_no_slash_sym(head(tail(f)), hn)))(),
                        xal_mod_collect_loop(tail(forms), top_sym_tmap, modmap, mod_order, map_put(topdefs, nr, true), toptypes, topadt)
                    )
                }
            } else if (hn == "type") {
                if (!(al_truthy(&(xal_proper_list_p(f))) && (xal_proper_list_len(f) == 3))) {
                    cons(None, "Type error: malformed type alias")
                } else {
                    xal_let_ok(
                        hr(xal_parse_type_alias_header_checked(head(tail(f))))(aname(xal_mod_check_no_slash_sym(al_at(hr, 0), "type alias"))),
                        xal_mod_collect_loop(tail(forms), top_sym_tmap, modmap, mod_order, topdefs, map_put(toptypes, aname, xal_tmap_entry_from_params(al_at(hr, 1))), topadt)
                    )
                }
            } else if ((hn == "struct") || (hn == "defstruct")) {
                if (!(al_truthy(&(xal_proper_list_p(f))) && pairp(tail(f)))) {
                    xal_mod_collect_loop(tail(forms), top_sym_tmap, modmap, mod_order, topdefs, toptypes, topadt)
                } else {
                    let hdr = xal_parse_type_header(head(tail(f)));
                    if hdr.is_none() {
                        xal_mod_collect_loop(tail(forms), top_sym_tmap, modmap, mod_order, topdefs, toptypes, topadt)
                    } else {
                        xal_let_ok(
                            (sr(xal_mod_check_no_slash_sym(al_at(hdr, 0), "struct")))(),
                            xal_mod_collect_loop(tail(forms), top_sym_tmap, modmap, mod_order, topdefs, map_put(toptypes, sr, xal_tmap_entry_from_params(al_at(hdr, 1))), topadt)
                        )
                    }
                }
            } else if (hn == "data") {
                if (!(al_truthy(&(xal_proper_list_p(f))) && pairp(tail(f)))) {
                    xal_mod_collect_loop(tail(forms), top_sym_tmap, modmap, mod_order, topdefs, toptypes, topadt)
                } else {
                    let hdr = xal_parse_type_header(head(tail(f)));
                    if hdr.is_none() {
                        xal_mod_collect_loop(tail(forms), top_sym_tmap, modmap, mod_order, topdefs, toptypes, topadt)
                    } else {
                        xal_let_ok(
                            (tr(xal_mod_check_no_slash_sym(al_at(hdr, 0), "data")))(vr(xal_mod_add_data_vars(tr, tail(tail(f)), topdefs, topadt, ""))),
                            xal_mod_collect_loop(tail(forms), top_sym_tmap, modmap, mod_order, head(vr), map_put(toptypes, tr, xal_tmap_entry_from_params(al_at(hdr, 1))), tail(vr))
                        )
                    }
                }
            } else {
                xal_mod_collect_loop(tail(forms), top_sym_tmap, modmap, mod_order, topdefs, toptypes, topadt)
            }
        } else {
            xal_mod_collect_loop(tail(forms), top_sym_tmap, modmap, mod_order, topdefs, toptypes, topadt)
        }
    }
}

/// Formats a circular module import path (`a -> b -> a`) from the DFS active stack for error reporting.
pub fn xal_mod_fmt_cycle_loop(active: Val, target: Val, acc: Val) -> Val {
    if active.is_none() {
        xal_join(cons(target, acc), " -> ")
    } else {
        let m = head(active);
        if (m == target) {
            xal_join(cons(m, acc), " -> ")
        } else {
            xal_mod_fmt_cycle_loop(tail(active), target, cons(m, acc))
        }
    }
}

/// Pushes known imported module names onto the cycle-detection DFS stack.
pub fn xal_mod_push_cycle_deps(imps: Val, modmap: Val, stk: Val) -> Val {
    if imps.is_none() {
        stk
    } else {
        let imp = head(imps);
        if modmap.contains_key(imp) {
            xal_mod_push_cycle_deps(tail(imps), modmap, cons(cons(sym("visit"), imp), stk))
        } else {
            xal_mod_push_cycle_deps(tail(imps), modmap, stk)
        }
    }
}

/// Tail-recursive 3-color DFS over module imports that fails closed on circular module dependencies.
pub fn xal_mod_cycle_dfs_loop(stk: Val, visiting: Val, active: Val, visited: Val, modmap: Val) -> Val {
    if stk.is_none() {
        cons(true, None)
    } else {
        let fr = head(stk);
        let rem = tail(stk);
        let tag = head(fr);
        let mname = tail(fr);
        if al_eq(tag, sym("finish")) {
            xal_mod_cycle_dfs_loop(rem, map_del(visiting, mname), tail(active), map_put(visited, mname, true), modmap)
        } else if visited.contains_key(mname) {
            xal_mod_cycle_dfs_loop(rem, visiting, active, visited, modmap)
        } else if visiting.contains_key(mname) {
            cons(
                None,
                concat("Module error: circular import detected: ", xal_mod_fmt_cycle_loop(active, mname, vec![mname]))
            )
        } else {
            let imps = al_at(modmap.get(mname), 4);
            let st1 = cons(cons(sym("finish"), mname), rem);
            let st2 = xal_mod_push_cycle_deps(reverse(imps), modmap, st1);
            xal_mod_cycle_dfs_loop(st2, map_put(visiting, mname, true), cons(mname, active), visited, modmap)
        }
    }
}

/// Builds the initial DFS worklist of `(visit . mod-name)` frames in module declaration order.
pub fn xal_mod_init_cycle_stk(mod_order: Val, acc: Val) -> Val {
    if mod_order.is_none() {
        reverse(acc)
    } else {
        xal_mod_init_cycle_stk(tail(mod_order), cons(cons(sym("visit"), head(mod_order)), acc))
    }
}

/// Checks the entire module dependency graph for circular imports before flattening.
pub fn xal_mod_check_cycles(mod_order: Val, modmap: Val) -> Val {
    xal_mod_cycle_dfs_loop(xal_mod_init_cycle_stk(mod_order, None), HashMap::new(), None, HashMap::new(), modmap)
}

/// Validates every symbol in an `(import mod :only (...))` list against the target module's export map.
pub fn xal_mod_parse_only_list(syms: Val, tname: Val, expmap: Val, onlyset: Val) -> Val {
    if syms.is_none() {
        cons(true, onlyset)
    } else {
        xal_let_ok(
            (s(xal_mod_check_no_slash_sym(head(syms), concat(":only import of ", tname))))(),
            if (!expmap.contains_key(s)) {
                cons(None, concat("Module error: symbol ", s, " is not exported by module ", tname))
            } else {
                xal_mod_parse_only_list(tail(syms), tname, expmap, map_put(onlyset, s, true))
            }
        )
    }
}

/// Parses `:as` alias and `:only` filter options on an `(import ...)` declaration, rejecting duplicates/unknowns.
pub fn xal_mod_parse_imp_opts(opts: Val, tname: Val, expmap: Val, alias: Val, onlyset: Val, hasonly: Val) -> Val {
    if opts.is_none() {
        cons(true, vec![alias, onlyset, hasonly])
    } else {
        let kw = head(opts);
        if (!symbolp(kw)) {
            cons(None, concat("Module error: invalid import option in import of ", tname))
        } else {
            let ks = string_downcase(kw.to_string());
            if (ks == ":as") {
                if (!alias.is_none()) {
                    cons(None, concat("Module error: duplicate :as option in import of ", tname))
                } else if ((!pairp(tail(opts))) ||
                    (!symbolp(head(tail(opts)))) ||
                    head(tail(opts)).is_none() ||
                    al_eq(head(tail(opts)), true)) {
                    cons(None, concat("Module error: invalid :as option in import of ", tname))
                } else {
                    let al = string_downcase(head(tail(opts)).to_string());
                    if (!al_truthy(&(xal_mod_valid_seg_p(al)))) {
                        cons(None, concat("Module error: invalid import alias ", head(tail(opts)).to_string()))
                    } else {
                        xal_mod_parse_imp_opts(tail(tail(opts)), tname, expmap, al, onlyset, hasonly)
                    }
                }
            } else if (ks == ":only") {
                if (al_truthy(&(hasonly)) ||
                    (!pairp(tail(opts))) ||
                    (!al_truthy(&(xal_proper_list_p(head(tail(opts))))))) {
                    cons(None, concat("Module error: invalid :only option in import of ", tname))
                } else {
                    xal_let_ok(
                        (xal_mod_parse_only_list(head(tail(opts)), tname, expmap, HashMap::new()))(),
                        xal_mod_parse_imp_opts(tail(tail(opts)), tname, expmap, alias, or, true)
                    )
                }
            } else {
                cons(None, concat("Module error: unknown import option ", ks))
            }
        }
    }
}

/// Binds unqualified imported names in scope while rejecting conflicts with local defs or other imports.
pub fn xal_mod_bind_unqual_keys(keys: Val, tname: Val, curmod: Val, localdefs: Val, unqual: Val) -> Val {
    if keys.is_none() {
        cons(true, unqual)
    } else {
        let k = head(keys);
        if ((!curmod.is_none()) && localdefs.contains_key(k)) {
            cons(
                None,
                concat("Module error: ambiguous import of ", k, " conflicts with local definition in ", curmod)
            )
        } else {
            let prev = unqual.get(k);
            let nq = concat(tname, "/", k);
            if ((!prev.is_none()) && (!(tail(prev) == nq))) {
                cons(
                    None,
                    concat("Module error: ambiguous unqualified import of ", k, " from ", head(prev), " and ", tname)
                )
            } else {
                xal_mod_bind_unqual_keys(tail(keys), tname, curmod, localdefs, map_put(unqual, k, cons(tname, nq)))
            }
        }
    }
}

/// Validates an `(import ...)` form (self-import, unknown module, alias clash) and updates unqualified/alias maps.
pub fn xal_mod_process_import(impform: Val, curmod: Val, localdefs: Val, unqual: Val, aliases: Val, modmap: Val) -> Val {
    if ((!al_truthy(&(xal_proper_list_p(impform)))) ||
        (!pairp(tail(impform))) ||
        (!symbolp(head(tail(impform)))) ||
        head(tail(impform)).is_none() ||
        al_eq(head(tail(impform)), true)) {
        cons(None, "Module error: invalid import declaration")
    } else {
        let tname = string_downcase(head(tail(impform)).to_string());
        if (!al_truthy(&(xal_mod_valid_name_p(tname)))) {
            cons(None, concat("Module error: invalid module name ", head(tail(impform)).to_string()))
        } else if ((!curmod.is_none()) && (tname == curmod)) {
            cons(None, concat("Module error: module cannot import itself: ", curmod))
        } else if (!modmap.contains_key(tname)) {
            cons(None, concat("Module error: unknown module ", tname))
        } else {
            let mrec = modmap.get(tname);
            let expmap = al_at(mrec, 0);
            xal_let_ok(
                (op(xal_mod_parse_imp_opts(tail(tail(impform)), tname, expmap, None, HashMap::new(), None)))(),
                {
                    let alias = al_at(op, 0);
                    let onlyset = al_at(op, 1);
                    let hasonly = al_at(op, 2);
                    let allowed = (if al_truthy(&(hasonly)) { onlyset } else { expmap });
                    let qallowed = (if alias.is_none() { expmap } else { allowed });
                    let apfx = (if alias.is_none() { tname } else { alias });
                    let aprev = aliases.get(apfx);
                    if ((!aprev.is_none()) && (!(al_at(aprev, 0) == tname))) {
                        cons(None, concat("Module error: duplicate import alias ", apfx))
                    } else {
                        let naliases = map_put(aliases, apfx, vec![tname, qallowed, expmap]);
                        if alias.is_none() {
                            xal_let_ok(
                                (ur(xal_mod_bind_unqual_keys(map_keys(allowed), tname, curmod, localdefs, unqual)))(),
                                cons(true, cons(ur, naliases))
                            )
                        } else {
                            cons(true, cons(unqual, naliases))
                        }
                    }
                }
            )
        }
    }
}

/// env = (vec curmod defmap typmap adtset unqual aliases modmap tpset toptypes)
/// Returns the generic arity of an exported type in a target module, or nil if absent or unexported.
pub fn xal_mod_type_arity_in_mod(tmod: Val, nm: Val, modmap: Val) -> Val {
    if (!modmap.contains_key(tmod)) {
        None
    } else {
        let mrec = modmap.get(tmod);
        let expmap = al_at(mrec, 0);
        let typmap = al_at(mrec, 2);
        if (expmap.contains_key(nm) && typmap.contains_key(nm)) {
            typmap.get(nm)
        } else {
            None
        }
    }
}

/// Tests whether a name is an exported `struct` or `data` type of a given module.
pub fn xal_mod_is_exported_type_p(tmod: Val, nm: Val, modmap: Val) -> Val {
    (!((xal_mod_type_arity_in_mod(tmod, nm, modmap)).is_none()))
}

/// Tests whether a symbol name is recorded as a nullary ADT constructor in an `adtset` map.
pub fn xal_mod_is_nullary_adt_p(nm: Val, adtset: Val) -> Val {
    ((!adtset.is_none()) && (adtset.contains_key(nm) && al_eq(adtset.get(nm), sym("nullary"))))
}

/// Checks whether an unqualified match-pattern symbol resolves to a local or imported nullary ADT constructor.
pub fn xal_mod_is_adt_ctor_p(nm: Val, unqual: Val, env: Val) -> Val {
    let curmod = al_at(env, 0);
    let adtset = al_at(env, 3);
    let modmap = al_at(env, 6);
    if ((!curmod.is_none()) && al_truthy(&(xal_mod_is_nullary_adt_p(nm, adtset)))) {
        true
    } else if (unqual.is_none() || (!unqual.contains_key(nm))) {
        None
    } else {
        let tmod = head(unqual.get(nm));
        if (!modmap.contains_key(tmod)) {
            None
        } else {
            let mrec = modmap.get(tmod);
            if (al_at(mrec, 0)).contains_key(nm) {
                xal_mod_is_nullary_adt_p(nm, al_at(mrec, 3))
            } else {
                None
            }
        }
    }
}

/// Rewrites a value or type symbol to its canonical `mod/name` form, enforcing export/import visibility rules.
pub fn xal_mod_rw_sym(s: Val, lex: Val, istype: Val, env: Val) -> Val {
    if ((!symbolp(s)) || s.is_none() || al_eq(s, true)) {
        cons(true, s)
    } else {
        let nm = string_downcase(s.to_string());
        if ((nm == "/") || (nm == "fx/") || (nm == "f64/")) {
            cons(true, s)
        } else if ((!lex.is_none()) && lex.contains_key(nm)) {
            cons(true, s)
        } else {
            let curmod = al_at(env, 0);
            let defmap = al_at(env, 1);
            let typmap = al_at(env, 2);
            let unqual = al_at(env, 4);
            let aliases = al_at(env, 5);
            let modmap = al_at(env, 6);
            let sl = xal_last_slash_loop(nm, 0, -1);
            if (sl >= 0) {
                let pfx = (&nm[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                let mem = (&nm[al_wrap((sl + 1))..nm.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                if ((pfx.len() == 0) || (mem.len() == 0)) {
                    cons(None, concat("Module error: invalid qualified symbol ", nm))
                } else if (!aliases.contains_key(pfx)) {
                    if (!modmap.contains_key(pfx)) {
                        cons(None, concat("Module error: undefined alias ", pfx, " in ", nm))
                    } else {
                        let expmap = al_at(modmap.get(pfx), 0);
                        if (!expmap.contains_key(mem)) {
                            cons(None, concat("Module error: symbol ", mem, " is not exported by module ", pfx))
                        } else {
                            cons(None, concat("Module error: module ", pfx, " is not imported for ", nm))
                        }
                    }
                } else {
                    let arec = aliases.get(pfx);
                    let tm = al_at(arec, 0);
                    let imp_allowed = al_at(arec, 1);
                    let exp_allowed = al_at(arec, 2);
                    if (!exp_allowed.contains_key(mem)) {
                        cons(None, concat("Module error: symbol ", mem, " is not exported by module ", tm))
                    } else if (!imp_allowed.contains_key(mem)) {
                        cons(None, concat("Module error: symbol ", mem, " is not imported from module ", tm))
                    } else {
                        cons(true, string_to_symbol(concat(tm, "/", mem)))
                    }
                }
            } else if al_truthy(&(istype)) {
                if ((!curmod.is_none()) && (!typmap.is_none()) && typmap.contains_key(nm)) {
                    cons(true, string_to_symbol(concat(curmod, "/", nm)))
                } else if ((!unqual.is_none()) && unqual.contains_key(nm)) {
                    let uhit = unqual.get(nm);
                    if al_truthy(&(xal_mod_is_exported_type_p(head(uhit), nm, modmap))) {
                        cons(true, string_to_symbol(tail(uhit)))
                    } else {
                        cons(true, s)
                    }
                } else {
                    cons(true, s)
                }
            } else if ((!curmod.is_none()) && (!defmap.is_none()) && defmap.contains_key(nm)) {
                cons(true, string_to_symbol(concat(curmod, "/", nm)))
            } else if ((!unqual.is_none()) && unqual.contains_key(nm)) {
                cons(true, string_to_symbol(tail(unqual.get(nm))))
            } else {
                cons(true, s)
            }
        }
    }
}

/// Adds unqualified imported exported types and their generic arities to the active type-arity map.
pub fn xal_mod_collect_typs_unqual(ks: Val, unqual: Val, modmap: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let k = head(ks);
        let tmod = head(unqual.get(k));
        let ar = xal_mod_type_arity_in_mod(tmod, k, modmap);
        xal_mod_collect_typs_unqual(tail(ks), unqual, modmap, (if ar.is_none() { acc } else { map_put(acc, k, ar) }))
    }
}

/// Combines top-level types, current-module types, and unqualified imported types into a unified type-arity map.
pub fn xal_mod_all_types_env(env: Val) -> Val {
    let typmap = al_at(env, 2);
    let unqual = al_at(env, 4);
    let modmap = al_at(env, 6);
    let toptypes = al_at(env, 8);
    let base0 = (if toptypes.is_none() { HashMap::new() } else { toptypes });
    let base1 = (if typmap.is_none() { base0 } else { xal_mod_merge_maps(base0, map_keys(typmap), typmap) });
    xal_mod_collect_typs_unqual((if unqual.is_none() { None } else { map_keys(unqual) }), unqual, modmap, base1)
}

/// Converts a string-keyed type-arity map into a symbol-keyed map for `xal-defstruct-raw-fields-with`.
pub fn xal_mod_to_sym_tmap(keys: Val, m: Val, acc: Val) -> Val {
    if keys.is_none() {
        acc
    } else {
        let k = head(keys);
        xal_mod_to_sym_tmap(tail(keys), m, map_put(acc, string_to_symbol(k), m.get(k)))
    }
}

/// Resolves the generic arity of a local, unqualified-imported, top-level, or alias-qualified type symbol.
pub fn xal_mod_type_arity_sym(t0: Val, env: Val) -> Val {
    if ((!symbolp(t0)) || t0.is_none() || al_eq(t0, true)) {
        None
    } else {
        let nm = string_downcase(t0.to_string());
        let sl = xal_last_slash_loop(nm, 0, -1);
        let modmap = al_at(env, 6);
        if (sl >= 0) {
            let pfx = (&nm[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            let mem = (&nm[al_wrap((sl + 1))..nm.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            let aliases = al_at(env, 5);
            if ((pfx.len() > 0) && (mem.len() > 0) && (!aliases.is_none()) && aliases.contains_key(pfx)) {
                let arec = aliases.get(pfx);
                let tm = al_at(arec, 0);
                if (al_at(arec, 1)).contains_key(mem) {
                    xal_mod_type_arity_in_mod(tm, mem, modmap)
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            let tpset = al_at(env, 7);
            let typmap = al_at(env, 2);
            let unqual = al_at(env, 4);
            let toptypes = al_at(env, 8);
            if ((!tpset.is_none()) && tpset.contains_key(nm)) {
                0
            } else if ((!typmap.is_none()) && typmap.contains_key(nm)) {
                typmap.get(nm)
            } else if ((!unqual.is_none()) && unqual.contains_key(nm)) {
                xal_mod_type_arity_in_mod(head(unqual.get(nm)), nm, modmap)
            } else if ((!toptypes.is_none()) && toptypes.contains_key(nm)) {
                toptypes.get(nm)
            } else {
                None
            }
        }
    }
}

/// Validates a list of type arguments against the module flattener's visibility environment.
pub fn xal_mod_type_expr_list_p(xs: Val, env: Val, allow_bang: Val) -> Val {
    if xs.is_none() {
        true
    } else if (pairp(xs) && al_truthy(&(xal_mod_type_expr_p_with(head(xs), env, allow_bang, true)))) {
        xal_mod_type_expr_list_p(tail(xs), env, allow_bang)
    } else {
        None
    }
}

/// Validates union `(or T1 T2 ...)` members in module-flattening visibility: forbids `!unique` and all-nil unions.
pub fn xal_mod_or_member_list_p(xs: Val, env: Val, has_non_nil: Val) -> Val {
    if xs.is_none() {
        has_non_nil
    } else if (!pairp(xs)) {
        None
    } else if head(xs).is_none() {
        xal_mod_or_member_list_p(tail(xs), env, has_non_nil)
    } else if al_truthy(&(xal_mod_type_expr_p_with(head(xs), env, None, true))) {
        xal_mod_or_member_list_p(tail(xs), env, true)
    } else {
        None
    }
}

/// Validates positional type and effect arguments in module-flattening visibility against a declaration's param-kind list.
// local
fn xal_mod_check_type_app_args_p(args: Val, kinds: Val, env: Val) -> Val {
    if (args.is_none() && kinds.is_none()) {
        true
    } else if (args.is_none() || kinds.is_none() || (!pairp(args)) || (!pairp(kinds))) {
        None
    } else if al_eq(head(kinds), sym("eff")) {
        if al_truthy(&(xal_fn_eff_spec_shape_p(head(args)))) {
            xal_mod_check_type_app_args_p(tail(args), tail(kinds), env)
        } else {
            None
        }
    } else if al_truthy(&(xal_mod_type_expr_p_with(head(args), env, None, true))) {
        xal_mod_check_type_app_args_p(tail(args), tail(kinds), env)
    } else {
        None
    }
}

/// Recognizes built-in and module-visible user type expressions while enforcing `!` and type-arg placement rules.
pub fn xal_mod_type_expr_p_with(expr: Val, env: Val, allow_bang: Val, in_arg: Val) -> Val {
    if expr.is_none() {
        in_arg.is_none()
    } else if symbolp(expr) {
        if (al_eq(expr, true) || al_eq(expr, sym("_"))) {
            in_arg.is_none()
        } else if al_truthy(&(xal_sym_bang_p(expr))) {
            (if al_truthy(&(allow_bang)) { xal_known_type_sym_p(expr) } else { None })
        } else {
            let ar = xal_mod_type_arity_sym(expr, env);
            al_or(xal_known_type_sym_p(expr), || xal_tmap_entry_is_zero_p(ar))
        }
    } else if (pairp(expr) &&
        al_truthy(&(xal_proper_list_p(expr))) &&
        symbolp(head(expr)) &&
        (!head(expr).is_none()) &&
        (!(al_truthy(&(xaln_tag_p(expr, true)))))) {
        let hd = head(expr);
        let args = tail(expr);
        let has_bang = xal_sym_bang_p(hd);
        let s = xal_unbang_type_str(hd);
        let n = xal_proper_list_len(args);
        if al_truthy(&(has_bang)) {
            if al_truthy(&(allow_bang)) {
                (if (s == "vec") { (if (n == 1) { xal_mod_type_expr_p_with(head(args), env, None, true) } else { (if (n == 2) { if al_truthy(&(xal_mod_type_expr_p_with(head(args), env, None, true))) {
                    xal_t21c_len_slot_k_p(head(tail(args)))
                } else {
                    None
                } } else { None }) }) } else { (if al_truthy(&(xal_packed_vec_base_p(s))) { (if (n == 1) { xal_t21c_len_slot_k_p(head(args)) } else { None }) } else { (if (s == "map") { (if (n == 2) { xal_mod_type_expr_list_p(args, env, None) } else { None }) } else { None }) }) })
            } else {
                None
            }
        } else if (s == "vec") {
            if (n == 1) {
                xal_mod_type_expr_p_with(head(args), env, None, true)
            } else if (n == 2) {
                if al_truthy(&(xal_mod_type_expr_p_with(head(args), env, None, true))) {
                    xal_t21c_len_slot_k_p(head(tail(args)))
                } else {
                    None
                }
            } else {
                None
            }
        } else if al_truthy(&(xal_packed_vec_base_p(s))) {
            (if (n == 1) { xal_t21c_len_slot_k_p(head(args)) } else { None })
        } else if ((s == "list") || (s == "pvec") || (s == "?") || (s == "future") || (s == "pid")) {
            (if (n == 1) { xal_mod_type_expr_p_with(head(args), env, None, true) } else { None })
        } else if (s == "or") {
            (if (n >= 2) { xal_mod_or_member_list_p(args, env, None) } else { None })
        } else if ((s == "map") || (s == "pair")) {
            (if (n == 2) { xal_mod_type_expr_list_p(args, env, None) } else { None })
        } else if (s == "tuple") {
            (if (n >= 1) { xal_mod_type_expr_list_p(args, env, None) } else { None })
        } else if (s == "values") {
            if in_arg.is_none() {
                (if (n >= 1) { xal_mod_type_expr_list_p(args, env, None) } else { None })
            } else {
                None
            }
        } else if (s == "struct") {
            if (n == 1) {
                if symbolp(head(args)) {
                    if (!head(args).is_none()) {
                        if (!(al_eq(head(args), true))) {
                            if (!al_truthy(&(xal_known_type_sym_p(head(args))))) {
                                xal_tmap_entry_is_zero_p(xal_mod_type_arity_sym(head(args), env))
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
        } else if ((s == "fn") || (s == "function")) {
            if ((n == 2) || (n == 3)) {
                if al_truthy(&(xal_proper_list_p(head(args)))) {
                    if al_truthy(&(xal_mod_type_expr_list_p(head(args), env, None))) {
                        if al_truthy(&(xal_mod_type_expr_p_with(head(tail(args)), env, None, true))) {
                            (if (n == 2) { true } else { xal_fn_eff_spec_shape_p(nth(2, args)) })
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
            let ar = xal_mod_type_arity_sym(hd, env);
            if pairp(ar) {
                if (n == xal_proper_list_len(ar)) {
                    xal_mod_check_type_app_args_p(args, ar, env)
                } else {
                    None
                }
            } else {
                None
            }
        }
    } else {
        None
    }
}

/// Tail-recursive type rewriter: returns (cons t new-type) or (cons nil err)
/// CPS helper initiating tail-recursive rewriting over a list of type-expression components.
pub fn xal_mod_rw_type_list(xs: Val, tpset: Val, env: Val, kstk: Val) -> Val {
    if xs.is_none() {
        xal_mod_rw_type_cont(cons(true, None), tpset, env, kstk)
    } else {
        xal_mod_rw_type_eval(head(xs), tpset, env, cons(vec![None, tail(xs)], kstk))
    }
}

/// CPS evaluator rewriting type symbols in a type expression while leaving `!`-prefixed linear types intact.
pub fn xal_mod_rw_type_eval(texpr: Val, tpset: Val, env: Val, kstk: Val) -> Val {
    if symbolp(texpr) {
        if (texpr.is_none() || al_eq(texpr, true)) {
            xal_mod_rw_type_cont(cons(true, texpr), tpset, env, kstk)
        } else {
            let s = texpr.to_string();
            if (((s.len() > 0) && (al_at(s, 0) == 33)) || (string_downcase(s) == "dyn") || (s == "=")) {
                xal_mod_rw_type_cont(cons(true, texpr), tpset, env, kstk)
            } else {
                xal_mod_rw_type_cont(xal_mod_rw_sym(texpr, tpset, true, env), tpset, env, kstk)
            }
        }
    } else if al_truthy(&(xal_t21_dyn_type_p(texpr))) {
        xal_mod_rw_type_cont(xal_t21_rw_dyn_type(texpr, tpset, env), tpset, env, kstk)
    } else if (pairp(texpr) && al_truthy(&(xal_proper_list_p(texpr)))) {
        xal_mod_rw_type_list(texpr, tpset, env, kstk)
    } else {
        xal_mod_rw_type_cont(cons(true, texpr), tpset, env, kstk)
    }
}

/// CPS continuation reconstructing rewritten compound type lists without recursion depth limits.
pub fn xal_mod_rw_type_cont(res: Val, tpset: Val, env: Val, kstk: Val) -> Val {
    if head(res).is_none() {
        res
    } else if kstk.is_none() {
        res
    } else {
        let fr = head(kstk);
        let rem = tail(kstk);
        let ndone = cons(tail(res), al_at(fr, 0));
        let todo = al_at(fr, 1);
        if todo.is_none() {
            xal_mod_rw_type_cont(cons(true, reverse(ndone)), tpset, env, rem)
        } else {
            xal_mod_rw_type_eval(head(todo), tpset, env, cons(vec![ndone, tail(todo)], rem))
        }
    }
}

/// Rewrites all module-local and imported type names inside a type expression into qualified `mod/type` symbols.
pub fn xal_mod_rw_type(texpr: Val, tpset: Val, env: Val) -> Val {
    let eff_tp = (if tpset.is_none() { al_at(env, 7) } else { tpset });
    xal_mod_rw_type_eval(texpr, eff_tp, env, None)
}

/// Tail-recursive match-pattern rewriter: returns (cons t (cons new-pat pvars)) or (cons nil err)
pub fn xal_mod_pat_eval(pat: Val, headp: Val, env: Val, pvars: Val, kstk: Val) -> Val {
    if (pat.is_none() || al_eq(pat, true) || numberp(pat) || stringp(pat)) {
        xal_mod_pat_cont(cons(true, pat), pvars, env, kstk)
    } else if symbolp(pat) {
        let sn = string_downcase(pat.to_string());
        if (sn == "_") {
            xal_mod_pat_cont(cons(true, pat), pvars, env, kstk)
        } else if al_truthy(&(headp)) {
            xal_mod_pat_cont(xal_mod_rw_sym(pat, None, None, env), pvars, env, kstk)
        } else if ((xal_last_slash_loop(sn, 0, -1) >= 0) ||
            al_truthy(&(xal_mod_is_adt_ctor_p(sn, al_at(env, 4), env)))) {
            xal_mod_pat_cont(xal_mod_rw_sym(pat, None, None, env), pvars, env, kstk)
        } else {
            xal_mod_pat_cont(cons(true, pat), map_put(pvars, sn, true), env, kstk)
        }
    } else if ((!pairp(pat)) || (!al_truthy(&(xal_proper_list_p(pat))))) {
        xal_mod_pat_cont(cons(true, pat), pvars, env, kstk)
    } else {
        let hd = head(pat);
        if ((!symbolp(hd)) || hd.is_none() || al_eq(hd, true)) {
            xal_mod_pat_cont(cons(true, pat), pvars, env, kstk)
        } else {
            let hn = string_downcase(hd.to_string());
            if ((hn == "quote") || (hn == "__xa_vec_lit")) {
                xal_mod_pat_cont(cons(true, pat), pvars, env, kstk)
            } else {
                xal_let_ok(
                    (hdr(
                        if ((hn == "cons") || (hn == "vec") || (hn == "list") || (hn == "or")) {
                            cons(true, hd)
                        } else {
                            xal_mod_rw_sym(hd, None, None, env)
                        }
                    ))(),
                    xal_mod_pat_list(tail(pat), env, pvars, cons(vec![0, hdr, None], kstk))
                )
            }
        }
    }
}

/// CPS helper rewriting sub-patterns of a compound `match` pattern while collecting bound pattern vars.
pub fn xal_mod_pat_list(xs: Val, env: Val, pvars: Val, kstk: Val) -> Val {
    if xs.is_none() {
        xal_mod_pat_cont(cons(true, None), pvars, env, kstk)
    } else {
        xal_mod_pat_eval(head(xs), None, env, pvars, cons(vec![1, None, tail(xs)], kstk))
    }
}

/// CPS continuation reassembling rewritten `match` patterns and threading collected pattern variables.
pub fn xal_mod_pat_cont(res: Val, pvars: Val, env: Val, kstk: Val) -> Val {
    if head(res).is_none() {
        res
    } else if kstk.is_none() {
        cons(true, cons(tail(res), pvars))
    } else {
        let fr = head(kstk);
        let rem = tail(kstk);
        let tag = al_at(fr, 0);
        if (tag == 0) {
            xal_mod_pat_cont(cons(true, cons(al_at(fr, 1), tail(res))), pvars, env, rem)
        } else {
            let ndone = cons(tail(res), al_at(fr, 1));
            let todo = al_at(fr, 2);
            if todo.is_none() {
                xal_mod_pat_cont(cons(true, reverse(ndone)), pvars, env, rem)
            } else {
                xal_mod_pat_eval(head(todo), None, env, pvars, cons(vec![1, ndone, tail(todo)], rem))
            }
        }
    }
}

/// Rewrites type annotations on typed `bind`/`mv-let` binders `(x T)` while preserving bare variable symbols.
pub fn xal_mod_rw_mv_binders(bnds: Val, tpset: Val, env: Val, acc: Val) -> Val {
    if bnds.is_none() {
        cons(true, reverse(acc))
    } else {
        let b = head(bnds);
        if (pairp(b) &&
            al_truthy(&(xal_proper_list_p(b))) &&
            (xal_proper_list_len(b) == 2) &&
            symbolp(head(b))) {
            xal_let_ok(
                (tr(xal_mod_rw_type(head(tail(b)), tpset, env)))(),
                xal_mod_rw_mv_binders(tail(bnds), tpset, env, cons(vec![head(b), tr], acc))
            )
        } else {
            xal_mod_rw_mv_binders(tail(bnds), tpset, env, cons(b, acc))
        }
    }
}

/// Rewrites any type annotation on a `let`/`let*` binding LHS `(x ty)` without qualifying the bound variable name.
pub fn xal_mod_rw_bnd_pair(b: Val, tpset: Val, env: Val) -> Val {
    if (!pairp(b)) {
        cons(true, b)
    } else {
        let lhs = head(b);
        if (pairp(lhs) &&
            al_truthy(&(xal_proper_list_p(lhs))) &&
            pairp(tail(lhs)) &&
            tail(tail(lhs)).is_none()) {
            xal_let_ok((tr(xal_mod_rw_type(head(tail(lhs)), tpset, env)))(), cons(true, vec![head(lhs), tr]))
        } else {
            cons(true, lhs)
        }
    }
}

/// Extracts the lowercased bound variable name from a bare or typed `let` binding LHS.
pub fn xal_mod_bnd_var_name(lhs: Val) -> Val {
    let s = (if pairp(lhs) { head(lhs) } else { lhs });
    if (symbolp(s) && (!s.is_none()) && (!(al_eq(s, true)))) {
        string_downcase(s.to_string())
    } else {
        None
    }
}

/// Adds all variable names from a parallel `let` binding list into the lexical-shadowing map.
pub fn xal_mod_add_bnds_lex(bnds: Val, lex: Val) -> Val {
    if bnds.is_none() {
        lex
    } else {
        let b = head(bnds);
        let vn = (if pairp(b) { xal_mod_bnd_var_name(head(b)) } else { None });
        xal_mod_add_bnds_lex(tail(bnds), (if vn.is_none() { lex } else { map_put(lex, vn, true) }))
    }
}

/// Rewrites parameter type annotations and refinement predicates in a function or lambda parameter list.
pub fn xal_mod_rw_params_loop(ps: Val, lex: Val, env: Val, acc: Val) -> Val {
    if ps.is_none() {
        cons(true, cons(reverse(acc), lex))
    } else if (!pairp(ps)) {
        cons(None, "Module error: malformed parameter list")
    } else {
        let p = head(ps);
        if symbolp(p) {
            xal_mod_rw_params_loop(tail(ps), lex, env, cons(p, acc))
        } else if (pairp(p) && al_truthy(&(xal_proper_list_p(p))) && (xal_proper_list_len(p) == 2)) {
            xal_let_ok(
                (tr(xal_mod_rw_type(head(tail(p)), None, env)))(),
                xal_mod_rw_params_loop(tail(ps), lex, env, cons(vec![head(p), tr], acc))
            )
        } else if (pairp(p) && al_truthy(&(xal_proper_list_p(p))) && (xal_proper_list_len(p) == 3)) {
            xal_let_ok(
                (tr(xal_mod_rw_type(head(tail(p)), None, env)))(pr(xal_mod_rw_expr_eval(nth(2, p), lex, env, None))),
                xal_mod_rw_params_loop(tail(ps), lex, env, cons(vec![head(p), tr, pr], acc))
            )
        } else {
            xal_mod_rw_params_loop(tail(ps), lex, env, cons(p, acc))
        }
    }
}

/// Extends lexical scope with parameter names before rewriting their type annotations and refinement clauses.
pub fn xal_mod_rw_params(ps: Val, lex: Val, env: Val) -> Val {
    let nlex = (if al_truthy(&(xal_proper_list_p(ps))) { xal_mod_sym_list_to_str_map(ps, (if lex.is_none() { HashMap::new() } else { lex })) } else { (if lex.is_none() { HashMap::new() } else { lex }) });
    xal_mod_rw_params_loop(ps, nlex, env, None)
}

/// Tail-recursive expression rewriter: returns (cons t new-expr) or (cons nil err)
/// CPS helper rewriting a list of expressions under a shared lexical environment.
pub fn xal_mod_rw_expr_list(xs: Val, lex: Val, env: Val, kstk: Val) -> Val {
    if xs.is_none() {
        xal_mod_rw_expr_cont(cons(true, None), lex, env, kstk)
    } else {
        xal_mod_rw_expr_eval(head(xs), lex, env, cons(vec![0, None, tail(xs), lex], kstk))
    }
}

/// CPS helper rewriting each `cond` clause's test and body expressions in sequence.
pub fn xal_mod_rw_cond_step(cls: Val, ndone: Val, lex: Val, env: Val, kstk: Val) -> Val {
    if cls.is_none() {
        xal_mod_rw_expr_cont(cons(true, reverse(ndone)), lex, env, kstk)
    } else {
        let cl0 = head(cls);
        if (pairp(cl0) && al_truthy(&(xal_proper_list_p(cl0)))) {
            xal_mod_rw_expr_list(cl0, lex, env, cons(vec![5, ndone, tail(cls), lex], kstk))
        } else {
            cons(None, "Module error: malformed cond clause")
        }
    }
}

/// CPS helper rewriting `case` clause bodies while leaving quoted datum key lists untouched.
pub fn xal_mod_rw_case_step(cls: Val, ndone: Val, lex: Val, env: Val, kstk: Val) -> Val {
    if cls.is_none() {
        xal_mod_rw_expr_cont(cons(true, reverse(ndone)), lex, env, kstk)
    } else {
        let cl0 = head(cls);
        if (pairp(cl0) && al_truthy(&(xal_proper_list_p(cl0)))) {
            xal_mod_rw_expr_list(tail(cl0), lex, env, cons(vec![7, ndone, tail(cls), head(cl0), lex], kstk))
        } else {
            cons(None, "Module error: malformed case clause")
        }
    }
}

/// CPS helper rewriting `match` arm patterns, optional `:when` guards, and bodies under pattern-extended lexical scope.
pub fn xal_mod_rw_match_step(cls: Val, ndone: Val, lex: Val, env: Val, kstk: Val) -> Val {
    if cls.is_none() {
        xal_mod_rw_expr_cont(cons(true, reverse(ndone)), lex, env, kstk)
    } else {
        let cl0 = head(cls);
        let sr = xal_split_match_clause(cl0);
        if (al_at(sr, 0)).is_none() {
            cons(None, "Module error: malformed match clause")
        } else {
            let pat = al_at(sr, 1);
            let hasg = al_at(sr, 2);
            let guard = al_at(sr, 3);
            let body = al_at(sr, 4);
            xal_let_ok(
                (pr(xal_mod_pat_eval(pat, None, env, (if lex.is_none() { HashMap::new() } else { lex }), None)))(),
                {
                    let npat = head(pr);
                    let clex = tail(pr);
                    if al_truthy(&(hasg)) {
                        xal_mod_rw_expr_eval(guard, clex, env, cons(vec![9, ndone, tail(cls), npat, body, clex, lex], kstk))
                    } else {
                        xal_mod_rw_expr_list(body, clex, env, cons(vec![8, ndone, tail(cls), npat, None, None, lex], kstk))
                    }
                }
            )
        }
    }
}

/// CPS expression rewriter qualifying module/imported references while respecting lexical shadowing and special forms.
pub fn xal_mod_rw_expr_eval(expr: Val, lex: Val, env: Val, kstk: Val) -> Val {
    if vecp(expr) {
        xal_mod_rw_expr_cont(cons(true, expr), lex, env, kstk)
    } else if (!pairp(expr)) {
        if symbolp(expr) {
            xal_mod_rw_expr_cont(xal_mod_rw_sym(expr, lex, None, env), lex, env, kstk)
        } else {
            xal_mod_rw_expr_cont(cons(true, expr), lex, env, kstk)
        }
    } else if (!al_truthy(&(xal_proper_list_p(expr)))) {
        xal_mod_rw_expr_cont(cons(true, expr), lex, env, kstk)
    } else {
        let hd = head(expr);
        let args = tail(expr);
        if ((!symbolp(hd)) || hd.is_none() || al_eq(hd, true)) {
            xal_mod_rw_expr_list(expr, lex, env, kstk)
        } else {
            let hn = string_downcase(hd.to_string());
            if ((hn == "quote") || (hn == "__xa_vec_lit")) {
                xal_mod_rw_expr_cont(cons(true, expr), lex, env, kstk)
            } else if (hn == "module") {
                cons(None, "Module error: module must be at top level")
            } else if ((hn == "let") || (hn == "par-let") || (hn == "let*")) {
                if ((!pairp(args)) || (!al_truthy(&(xal_proper_list_p(head(args)))))) {
                    xal_mod_rw_expr_cont(cons(true, expr), lex, env, kstk)
                } else {
                    let bnds = head(args);
                    let body = tail(args);
                    if bnds.is_none() {
                        xal_mod_rw_expr_list(body, lex, env, cons(vec![1, vec![hd, None]], kstk))
                    } else {
                        let b0 = head(bnds);
                        if (!(pairp(b0) && al_truthy(&(xal_proper_list_p(b0))) && (xal_proper_list_len(b0) == 2))) {
                            xal_mod_rw_expr_cont(cons(true, expr), lex, env, kstk)
                        } else {
                            xal_let_ok(
                                (lr(xal_mod_rw_bnd_pair(b0, None, env)))(),
                                xal_mod_rw_expr_eval(head(tail(b0)), lex, env, cons(vec![2, hd, None, tail(bnds), body, lr, lex, (hn == "let*"), lex], kstk))
                            )
                        }
                    }
                }
            } else if ((hn == "mv-let") || (hn == "bind")) {
                if ((!pairp(args)) || (!pairp(tail(args))) || (!al_truthy(&(xal_proper_list_p(head(args)))))) {
                    xal_mod_rw_expr_cont(cons(true, expr), lex, env, kstk)
                } else {
                    xal_let_ok(
                        (nbnds(xal_mod_rw_mv_binders(head(args), None, env, None)))(),
                        {
                            let nlex = xal_mod_sym_list_to_str_map(nbnds, (if lex.is_none() { HashMap::new() } else { lex }));
                            xal_mod_rw_expr_eval(head(tail(args)), lex, env, cons(vec![3, hd, nbnds, tail(tail(args)), nlex], kstk))
                        }
                    )
                }
            } else if (hn == "lambda") {
                if (!pairp(args)) {
                    xal_mod_rw_expr_cont(cons(true, expr), lex, env, kstk)
                } else {
                    xal_let_ok(
                        (pr(xal_mod_rw_params(head(args), lex, env)))(),
                        {
                            let nparams = head(pr);
                            let nlex = tail(pr);
                            let rest = tail(args);
                            if (pairp(rest) &&
                                al_truthy(&(xal_arrow_sym_p(head(rest)))) &&
                                pairp(tail(rest)) &&
                                pairp(tail(tail(rest)))) {
                                xal_let_ok(
                                    (rt(xal_mod_rw_type(head(tail(rest)), None, env)))(),
                                    xal_mod_rw_expr_list(tail(tail(rest)), nlex, env, cons(vec![1, vec![hd, nparams, head(rest), rt]], kstk))
                                )
                            } else {
                                xal_mod_rw_expr_list(rest, nlex, env, cons(vec![1, vec![hd, nparams]], kstk))
                            }
                        }
                    )
                }
            } else if (hn == "case") {
                if (!pairp(args)) {
                    xal_mod_rw_expr_cont(cons(true, expr), lex, env, kstk)
                } else {
                    xal_mod_rw_expr_eval(head(args), lex, env, cons(vec![4, hd, tail(args), lex], kstk))
                }
            } else if (hn == "cond") {
                xal_mod_rw_cond_step(args, None, lex, env, cons(vec![1, vec![hd]], kstk))
            } else if (hn == "match") {
                if (!pairp(args)) {
                    xal_mod_rw_expr_cont(cons(true, expr), lex, env, kstk)
                } else {
                    xal_mod_rw_expr_eval(head(args), lex, env, cons(vec![6, hd, tail(args), lex], kstk))
                }
            } else if ((hn == "pack-dyn") && (xal_proper_list_len(args) == 2)) {
                xal_let_ok(
                    (sp(xal_t21_rw_dyn_spec(head(args), None, env)))(),
                    xal_mod_rw_expr_list(tail(args), lex, env, cons(vec![1, vec![hd, sp]], kstk))
                )
            } else if ((hn == "if") ||
                (hn == "and") ||
                (hn == "or") ||
                (hn == "progn") ||
                (hn == "while") ||
                (hn == "with-arena") ||
                (hn == "values") ||
                (hn == "future") ||
                (hn == "->>")) {
                xal_mod_rw_expr_list(args, lex, env, cons(vec![1, vec![hd]], kstk))
            } else if ((hn == "setq") || (hn == "defvar")) {
                if (!pairp(args)) {
                    xal_mod_rw_expr_cont(cons(true, expr), lex, env, kstk)
                } else {
                    xal_let_ok(
                        (vr(xal_mod_rw_sym(head(args), lex, None, env)))(),
                        xal_mod_rw_expr_list(tail(args), lex, env, cons(vec![1, vec![hd, vr]], kstk))
                    )
                }
            } else {
                xal_let_ok(
                    (hr(xal_mod_rw_sym(hd, lex, None, env)))(),
                    xal_mod_rw_expr_list(args, lex, env, cons(vec![1, vec![hr]], kstk))
                )
            }
        }
    }
}

/// CPS continuation machine reassembling rewritten expressions across list, `let`/`let*`, `bind`, `case`, `cond`, and `match` frames.
pub fn xal_mod_rw_expr_cont(res: Val, lex: Val, env: Val, kstk: Val) -> Val {
    if head(res).is_none() {
        res
    } else if kstk.is_none() {
        res
    } else {
        let val = tail(res);
        let fr = head(kstk);
        let rem = tail(kstk);
        let kind = al_at(fr, 0);
        match kind {
            0 => {
                let ndone = cons(val, al_at(fr, 1));
                let todo = al_at(fr, 2);
                let clex = al_at(fr, 3);
                if todo.is_none() {
                    xal_mod_rw_expr_cont(cons(true, reverse(ndone)), lex, env, rem)
                } else {
                    xal_mod_rw_expr_eval(head(todo), clex, env, cons(vec![0, ndone, tail(todo), clex], rem))
                }
            }
            1 => {
                xal_mod_rw_expr_cont(cons(true, xal_append_fast(al_at(fr, 1), val)), lex, env, rem)
            }
            2 => {
                let hd = al_at(fr, 1);
                let ndone = cons(vec![al_at(fr, 5), val], al_at(fr, 2));
                let btodo = al_at(fr, 3);
                let body = al_at(fr, 4);
                let curlex = al_at(fr, 6);
                let isstar = al_at(fr, 7);
                let baselex = al_at(fr, 8);
                let vn = xal_mod_bnd_var_name(al_at(fr, 5));
                let nextlex = if (al_truthy(&(isstar)) && (!vn.is_none())) {
                    map_put((if curlex.is_none() { HashMap::new() } else { curlex }), vn, true)
                } else {
                    curlex
                };
                if btodo.is_none() {
                    let rbnds = reverse(ndone);
                    let flex = if al_truthy(&(isstar)) {
                        nextlex
                    } else {
                        xal_mod_add_bnds_lex(rbnds, (if baselex.is_none() { HashMap::new() } else { baselex }))
                    };
                    xal_mod_rw_expr_list(body, flex, env, cons(vec![1, vec![hd, rbnds]], rem))
                } else {
                    let bn = head(btodo);
                    if (!(pairp(bn) && al_truthy(&(xal_proper_list_p(bn))) && (xal_proper_list_len(bn) == 2))) {
                        cons(None, "Module error: malformed let/let* binding")
                    } else {
                        xal_let_ok(
                            (lr(xal_mod_rw_bnd_pair(bn, None, env)))(),
                            xal_mod_rw_expr_eval(head(tail(bn)), nextlex, env, cons(vec![2, hd, ndone, tail(btodo), body, lr, nextlex, isstar, baselex], rem))
                        )
                    }
                }
            }
            3 => {
                xal_mod_rw_expr_list(al_at(fr, 3), al_at(fr, 4), env, cons(vec![1, vec![al_at(fr, 1), al_at(fr, 2), val]], rem))
            }
            4 => {
                xal_mod_rw_case_step(al_at(fr, 2), None, al_at(fr, 3), env, cons(vec![1, vec![al_at(fr, 1), val]], rem))
            }
            5 => {
                xal_mod_rw_cond_step(al_at(fr, 2), cons(val, al_at(fr, 1)), al_at(fr, 3), env, rem)
            }
            6 => {
                xal_mod_rw_match_step(al_at(fr, 2), None, al_at(fr, 3), env, cons(vec![1, vec![al_at(fr, 1), val]], rem))
            }
            7 => {
                let ncl = cons(al_at(fr, 3), val);
                xal_mod_rw_case_step(al_at(fr, 2), cons(ncl, al_at(fr, 1)), al_at(fr, 4), env, rem)
            }
            8 => {
                let npat = al_at(fr, 3);
                let hasg = al_at(fr, 4);
                let gval = al_at(fr, 5);
                let ncl = if al_truthy(&(hasg)) {
                    cons(npat, cons(sym(":when"), cons(gval, val)))
                } else {
                    cons(npat, val)
                };
                xal_mod_rw_match_step(al_at(fr, 2), cons(ncl, al_at(fr, 1)), al_at(fr, 6), env, rem)
            }
            9 => {
                xal_mod_rw_expr_list(al_at(fr, 4), al_at(fr, 5), env, cons(vec![8, al_at(fr, 1), al_at(fr, 2), al_at(fr, 3), true, val, al_at(fr, 6)], rem))
            }
            _ => {
                xal_mod_rw_expr_cont(cons(true, apply(vec, val)), lex, env, rem)
            }
        }
    }
}

/// Entry point rewriting all module-qualified and imported references inside a single expression.
pub fn xal_mod_rw_expr(expr: Val, lex: Val, env: Val) -> Val {
    xal_mod_rw_expr_eval(expr, lex, env, None)
}

/// Rewrites a list of top-level or contract expressions sequentially under a lexical environment.
pub fn xal_mod_rw_exprs_loop(xs: Val, lex: Val, env: Val, acc: Val) -> Val {
    if xs.is_none() {
        cons(true, reverse(acc))
    } else {
        xal_let_ok(
            (er(xal_mod_rw_expr(head(xs), lex, env)))(),
            xal_mod_rw_exprs_loop(tail(xs), lex, env, cons(er, acc))
        )
    }
}

/// Decides whether a 2-element module return spec `(t0 p0)` is a return refinement `(ty pred)` vs a compound type.
pub fn xal_mod_ret_is_refinement_p(rawret: Val, env: Val) -> Val {
    let t0 = head(rawret);
    let p0 = head(tail(rawret));
    let tpset = al_at(env, 7);
    let res_is_tp = ((!tpset.is_none()) && tpset.contains_key("result"));
    if (al_eq(p0, sym("result")) &&
        (!al_truthy(&(res_is_tp))) &&
        (!(al_truthy(&(xal_mod_type_expr_p_with(p0, env, None, true)))))) {
        true
    } else if (!pairp(p0)) {
        None
    } else if symbolp(t0) {
        let ts = string_downcase(t0.to_string());
        let mres = (if (!al_truthy(&(res_is_tp))) { xal_ret_mentions_result_p(p0) } else { None });
        if ((ts == "values") ||
            (ts == "fn") ||
            (ts == "function") ||
            (ts == "struct") ||
            (ts == "?") ||
            (ts == "tuple") ||
            (ts == "or")) {
            None
        } else if ((ts == "list") ||
            (ts == "vec") ||
            (ts == "pvec") ||
            (ts == "!vec") ||
            (ts == "map") ||
            (ts == "!map") ||
            (ts == "pair") ||
            (ts == "future") ||
            (ts == "pid")) {
            if ((!al_truthy(&(mres))) &&
                symbolp(head(p0)) &&
                (string_downcase(head(p0).to_string()) == "or") &&
                al_truthy(&(xal_mod_type_expr_p_with(p0, env, None, true)))) {
                None
            } else {
                (if al_truthy(&(mres)) { mres } else { xal_ret_pred_head_p(p0) })
            }
        } else {
            let ent = xal_mod_type_arity_sym(t0, env);
            let ar = xal_tmap_entry_arity(ent);
            if (ar > 0) {
                if ((ar == 1) &&
                    (!al_truthy(&(mres))) &&
                    pairp(ent) &&
                    al_truthy(&(if al_eq(head(ent), sym("eff")) {
                        xal_fn_eff_spec_shape_p(p0)
                    } else {
                        xal_mod_type_expr_p_with(p0, env, None, true)
                    }))) {
                    None
                } else if al_truthy(&(mres)) {
                    true
                } else {
                    None
                }
            } else {
                true
            }
        }
    } else {
        true
    }
}

/// Rewrites a function's return type and optional `(ty pred)` refinement predicate (with `result` in lexical scope).
pub fn xal_mod_rw_ret_sig(rawret: Val, lex: Val, env: Val) -> Val {
    if (pairp(rawret) &&
        al_truthy(&(xal_proper_list_p(rawret))) &&
        (xal_proper_list_len(rawret) == 2) &&
        al_truthy(&(xal_mod_ret_is_refinement_p(rawret, env)))) {
        let t0 = head(rawret);
        let p0 = head(tail(rawret));
        xal_let_ok(
            (tr(xal_mod_rw_type(t0, None, env)))(),
            {
                let elex = map_put((if lex.is_none() { HashMap::new() } else { lex }), "result", true);
                xal_let_ok((pr(xal_mod_rw_expr(p0, elex, env)))(), cons(true, vec![tr, pr]))
            }
        )
    } else {
        xal_mod_rw_type(rawret, None, env)
    }
}

/// Splits the tail of a `def`/`defun` after parameters into optional `-> ret`, optional `!cap`, and body forms.
pub fn xal_mod_split_defun_sig(rest: Val) -> Val {
    let hasret = if pairp(rest) {
        if al_truthy(&(xal_arrow_sym_p(head(rest)))) {
            (pairp(tail(rest)) && pairp(tail(tail(rest))))
        } else {
            None
        }
    } else {
        None
    };
    let rawret = (if al_truthy(&(hasret)) { head(tail(rest)) } else { None });
    let afterret = (if al_truthy(&(hasret)) { tail(tail(rest)) } else { rest });
    let hascap = if pairp(afterret) {
        (if pairp(tail(afterret)) { xal_cap_form_p(head(afterret)) } else { None })
    } else {
        None
    };
    let rawcap = (if al_truthy(&(hascap)) { head(afterret) } else { None });
    let bforms = (if al_truthy(&(hascap)) { tail(afterret) } else { afterret });
    vec![hasret, rawret, hascap, rawcap, bforms]
}

/// Rewrites leading `requires`/`ensures`/`decreases` clauses (adding `result` for `ensures`) followed by body expressions.
pub fn xal_mod_rw_contracts_body(xs: Val, lex: Val, env: Val, acc: Val) -> Val {
    if xs.is_none() {
        cons(true, reverse(acc))
    } else {
        let f = head(xs);
        if (pairp(f) && symbolp(head(f)) && (!head(f).is_none())) {
            let hn = string_downcase(head(f).to_string());
            if (hn == "ensures") {
                let elex = map_put((if lex.is_none() { HashMap::new() } else { lex }), "result", true);
                xal_let_ok(
                    (er(xal_mod_rw_exprs_loop(tail(f), elex, env, None)))(),
                    xal_mod_rw_contracts_body(tail(xs), lex, env, cons(cons(head(f), er), acc))
                )
            } else if ((hn == "requires") || (hn == "decreases")) {
                xal_let_ok(
                    (er(xal_mod_rw_exprs_loop(tail(f), lex, env, None)))(),
                    xal_mod_rw_contracts_body(tail(xs), lex, env, cons(cons(head(f), er), acc))
                )
            } else {
                xal_let_ok(
                    (er(xal_mod_rw_exprs_loop(xs, lex, env, None)))(),
                    cons(true, xal_append_fast(reverse(acc), er))
                )
            }
        } else {
            xal_let_ok(
                (er(xal_mod_rw_exprs_loop(xs, lex, env, None)))(),
                cons(true, xal_append_fast(reverse(acc), er))
            )
        }
    }
}

/// Rewrites field type annotations inside a `struct` or `data` variant definition under its generic type parameters.
pub fn xal_mod_rw_struct_fields(fields: Val, tpset: Val, env: Val, acc: Val) -> Val {
    if fields.is_none() {
        cons(true, reverse(acc))
    } else {
        let sp = head(fields);
        if (pairp(sp) && pairp(tail(sp))) {
            xal_let_ok(
                (tr(xal_mod_rw_type(head(tail(sp)), tpset, env)))(),
                xal_mod_rw_struct_fields(tail(fields), tpset, env, cons(vec![head(sp), tr], acc))
            )
        } else {
            xal_mod_rw_struct_fields(tail(fields), tpset, env, cons(sp, acc))
        }
    }
}

/// Qualifies every variant constructor name of a module `data` declaration and rewrites its field types.
pub fn xal_mod_rw_data_vars(vars: Val, curmod: Val, tpset: Val, env: Val, acc: Val) -> Val {
    if vars.is_none() {
        cons(true, reverse(acc))
    } else {
        let v = head(vars);
        if symbolp(v) {
            let nv = if curmod.is_none() {
                v
            } else {
                string_to_symbol(concat(curmod, "/", string_downcase(v.to_string())))
            };
            xal_mod_rw_data_vars(tail(vars), curmod, tpset, env, cons(nv, acc))
        } else if pairp(v) {
            let vn = string_downcase(head(v).to_string());
            let nv = (if curmod.is_none() { head(v) } else { string_to_symbol(concat(curmod, "/", vn)) });
            xal_let_ok(
                (fr(xal_mod_rw_struct_fields(tail(v), tpset, env, None)))(),
                xal_mod_rw_data_vars(tail(vars), curmod, tpset, env, cons(cons(nv, fr), acc))
            )
        } else {
            xal_mod_rw_data_vars(tail(vars), curmod, tpset, env, cons(v, acc))
        }
    }
}

/// Qualifies a `struct` or `data` header type name with `curmod/` while preserving generic type parameters.
pub fn xal_mod_rw_top_hdr(hdr: Val, curmod: Val) -> Val {
    if curmod.is_none() {
        hdr
    } else if symbolp(hdr) {
        string_to_symbol(concat(curmod, "/", string_downcase(hdr.to_string())))
    } else {
        cons(string_to_symbol(concat(curmod, "/", string_downcase(head(hdr).to_string()))), tail(hdr))
    }
}

/// Qualifies a module `def`/`defun` name (preserving explicit type parameters) and rewrites its parameters, return signature, contracts, and body.
pub fn xal_mod_rw_def_form(f: Val, env: Val) -> Val {
    if ((!al_truthy(&(xal_proper_list_p(f)))) || (xal_proper_list_len(f) < 4)) {
        cons(true, f)
    } else {
        xal_let_ok(
            hr(xal_parse_defun_header_checked(head(tail(f))))(),
            {
                let curmod = al_at(env, 0);
                let fnm = al_at(hr, 0);
                let tparams = al_at(hr, 1);
                let nfnm = if curmod.is_none() {
                    fnm
                } else {
                    string_to_symbol(concat(curmod, "/", string_downcase(fnm.to_string())))
                };
                let nhdr = (if symbolp(head(tail(f))) { nfnm } else { cons(nfnm, tail(head(tail(f)))) });
                let tpset = (if tparams.is_none() { None } else { xal_mod_str_list_to_map(tparams, HashMap::new()) });
                let env2 = if tpset.is_none() {
                    env
                } else {
                    vec![
                        al_at(env, 0),
                        al_at(env, 1),
                        al_at(env, 2),
                        al_at(env, 3),
                        al_at(env, 4),
                        al_at(env, 5),
                        al_at(env, 6),
                        tpset,
                        al_at(env, 8)
                    ]
                };
                xal_let_ok(
                    (pr(xal_mod_rw_params(nth(2, f), None, env2)))(),
                    {
                        let nparams = head(pr);
                        let lex0 = tail(pr);
                        let sig = xal_mod_split_defun_sig(tail(tail(tail(f))));
                        let hasret = al_at(sig, 0);
                        xal_let_ok(
                            (rr(
                                if al_truthy(&(hasret)) {
                                    xal_mod_rw_ret_sig(al_at(sig, 1), lex0, env2)
                                } else {
                                    cons(true, None)
                                }
                            ))(),
                            {
                                let hascap = al_at(sig, 2);
                                let rawcap = al_at(sig, 3);
                                xal_let_ok(
                                    (br(xal_mod_rw_contracts_body(al_at(sig, 4), lex0, env2, None)))(),
                                    {
                                        let withcap = (if al_truthy(&(hascap)) { cons(rawcap, br) } else { br });
                                        let nrest = (if al_truthy(&(hasret)) { cons(sym("->"), cons(rr, withcap)) } else { withcap });
                                        cons(true, cons(head(f), cons(nhdr, cons(nparams, nrest))))
                                    }
                                )
                            }
                        )
                    }
                )
            }
        )
    }
}

/// Qualifies a module `law`/`bidi-law`/`verify-theorem` name and rewrites its LHS/RHS under its quantified vars.
pub fn xal_mod_rw_law_form(f: Val, env: Val) -> Val {
    if (!al_truthy(&(xal_law_form_valid_p(f)))) {
        xal_malformed_law(f)
    } else {
        let curmod = al_at(env, 0);
        let lnm = head(tail(f));
        let nlnm = if curmod.is_none() {
            lnm
        } else {
            string_to_symbol(concat(curmod, "/", string_downcase(lnm.to_string())))
        };
        let vars = nth(2, f);
        let lex = xal_mod_sym_list_to_str_map(vars, HashMap::new());
        xal_let_ok(
            (lr(xal_mod_rw_expr(nth(3, f), lex, env)))(rr(xal_mod_rw_expr(nth(4, f), lex, env))),
            cons(true, vec![head(f), nlnm, vars, lr, rr])
        )
    }
}

/// Qualifies a module-scoped trait or trait-method name with `curmod/`, leaving a top-level name untouched.
pub fn xal_mod_qual_name(nm: Val, curmod: Val) -> Val {
    if curmod.is_none() {
        nm
    } else {
        string_to_symbol(concat(curmod, "/", string_downcase(nm.to_string())))
    }
}

/// Builds the module rewriting env with one trait or impl type-variable set in scope.
pub fn xal_mod_env_with_tpset(env: Val, tpset: Val) -> Val {
    vec![
        al_at(env, 0),
        al_at(env, 1),
        al_at(env, 2),
        al_at(env, 3),
        al_at(env, 4),
        al_at(env, 5),
        al_at(env, 6),
        tpset,
        al_at(env, 8)
    ]
}

/// Recognizes the `:super` trait-header keyword in any ASCII case.
pub fn xal_mod_super_kw_p(x: Val) -> Val {
    (symbolp(x) && ((!x.is_none()) && (string_downcase(x.to_string()) == ":super")))
}

/// Resolves one supertrait reference `(Eq a)` or `Eq` to its qualified trait name under import visibility.
pub fn xal_mod_rw_super_one(s: Val, env: Val) -> Val {
    if (pairp(s) && al_truthy(&(xal_proper_list_p(s))) && symbolp(head(s)) && (!head(s).is_none())) {
        xal_let_ok((tr(xal_mod_rw_sym(head(s), None, None, env)))(), cons(true, cons(tr, tail(s))))
    } else if (symbolp(s) && (!s.is_none())) {
        xal_mod_rw_sym(s, None, None, env)
    } else {
        cons(None, "Trait error: malformed supertrait reference")
    }
}

/// Resolves every supertrait of a `:super ((Eq a) (Show a))` list.
pub fn xal_mod_rw_super_many(ss: Val, env: Val, acc: Val) -> Val {
    if ss.is_none() {
        cons(true, reverse(acc))
    } else {
        xal_let_ok(
            (sr(xal_mod_rw_super_one(head(ss), env)))(),
            xal_mod_rw_super_many(tail(ss), env, cons(sr, acc))
        )
    }
}

/// Resolves a `:super` argument, accepting one supertrait application or a list of them.
pub fn xal_mod_rw_super_list(ss: Val, env: Val) -> Val {
    if (pairp(ss) && al_truthy(&(xal_proper_list_p(ss))) && symbolp(head(ss)) && (!head(ss).is_none())) {
        xal_mod_rw_super_one(ss, env)
    } else if (pairp(ss) && al_truthy(&(xal_proper_list_p(ss)))) {
        xal_mod_rw_super_many(ss, env, None)
    } else {
        cons(None, "Trait error: malformed :super supertrait list")
    }
}

/// Rejects a trait or trait-method name that another name already owns in this scope: the flattener rewrites
/// call sites by name, so a trait method shadowed by an unqualified import would be silently uncallable.
pub fn xal_mod_check_trait_name(nm: Val, curmod: Val, env: Val, what: Val) -> Val {
    let want = xal_mod_qual_name(nm, curmod);
    xal_let_ok(
        (got(xal_mod_rw_sym(nm, None, None, env)))(),
        if al_eq(got, want) {
            cons(true, want)
        } else {
            cons(
                None,
                concat("Trait error: ", what, " ", string_downcase(nm.to_string()), " collides with the imported name ", string_downcase(got.to_string()))
            )
        }
    )
}

/// Rewrites one bodyless trait method spec, qualifying its name and rewriting its types and contracts.
pub fn xal_mod_rw_trait_spec(m: Val, curmod: Val, env2: Val) -> Val {
    if (!(pairp(m) &&
        al_truthy(&(xal_proper_list_p(m))) &&
        (xal_proper_list_len(m) >= 4) &&
        symbolp(head(m)) &&
        (!head(m).is_none()) &&
        al_eq(nth(2, m), sym("->")))) {
        cons(None, "Trait error: malformed method spec in a module trait")
    } else {
        xal_let_ok(
            (_n(xal_mod_check_no_slash_sym(head(m), "trait method")))(
                nnm(xal_mod_check_trait_name(head(m), curmod, env2, "trait method")),
                pr(xal_mod_rw_params(head(tail(m)), None, env2))
            ),
            {
                let lex0 = tail(pr);
                let tail0 = tail(tail(tail(tail(m))));
                let has_cap = if pairp(tail0) {
                    al_or(
                        xal_sym_bang_p(head(tail0)),
                        || (if pairp(head(tail0)) { xal_sym_bang_p(head(head(tail0))) } else { None })
                    )
                } else {
                    None
                };
                let tail1 = (if al_truthy(&(has_cap)) { tail(tail0) } else { tail0 });
                xal_let_ok(
                    (rr(xal_mod_rw_ret_sig(nth(3, m), lex0, env2)))(cr(xal_mod_rw_contracts_body(tail1, lex0, env2, None))),
                    {
                        let tail2 = (if al_truthy(&(has_cap)) { cons(head(tail0), cr) } else { cr });
                        cons(true, cons(nnm, cons(head(pr), cons(sym("->"), cons(rr, tail2)))))
                    }
                )
            }
        )
    }
}

/// Rewrites a trait body: `:super` options, associated types, bodyless method specs and default-method `def` forms.
pub fn xal_mod_rw_trait_body(xs: Val, curmod: Val, env2: Val, acc: Val) -> Val {
    if xs.is_none() {
        cons(true, reverse(acc))
    } else if (!pairp(xs)) {
        cons(None, "Trait error: malformed trait body")
    } else if al_truthy(&(xal_mod_super_kw_p(head(xs)))) {
        if (!pairp(tail(xs))) {
            cons(None, "Trait error: :super needs a supertrait list")
        } else {
            xal_let_ok(
                (sr(xal_mod_rw_super_list(head(tail(xs)), env2)))(),
                xal_mod_rw_trait_body(tail(tail(xs)), curmod, env2, cons(sr, cons(head(xs), acc)))
            )
        }
    } else if al_truthy(&(xal_mod_assoc_entry_p(head(xs)))) {
        xal_let_ok(
            (ar(xal_mod_rw_assoc_decl(head(xs), curmod, env2)))(),
            xal_mod_rw_trait_body(tail(xs), curmod, env2, cons(ar, acc))
        )
    } else if (pairp(head(xs)) &&
        al_truthy(&(xal_proper_list_p(head(xs)))) &&
        symbolp(head(head(xs))) &&
        (!head(head(xs)).is_none()) &&
        al_truthy(&({
            let h = string_downcase(head(head(xs)).to_string());
            ((h == "def") || (h == "defun"))
        }))) {
        xal_let_ok(
            hr(xal_parse_defun_header_checked(head(tail(head(xs)))))(
                _c(xal_mod_check_trait_name(al_at(hr, 0), curmod, env2, "trait default method")),
                dr(xal_mod_rw_def_form(head(xs), env2))
            ),
            xal_mod_rw_trait_body(tail(xs), curmod, env2, cons(dr, acc))
        )
    } else {
        xal_let_ok(
            (mr(xal_mod_rw_trait_spec(head(xs), curmod, env2)))(),
            xal_mod_rw_trait_body(tail(xs), curmod, env2, cons(mr, acc))
        )
    }
}

/// True when every entry of a trait header's parameter list is a non-nil symbol; distinctness, keywords and
/// reserved spellings are still checked by the trait passes after flattening, as for a top-level trait.
pub fn xal_mod_tyvar_list_p(xs: Val) -> Val {
    if xs.is_none() {
        true
    } else if (!(pairp(xs) && symbolp(head(xs)) && (!head(xs).is_none()) && (!(al_eq(head(xs), true))))) {
        None
    } else {
        xal_mod_tyvar_list_p(tail(xs))
    }
}

/// A Wave-T15 associated type entry `(:type Name ...)` of a trait or impl body.
pub fn xal_mod_assoc_entry_p(e: Val) -> Val {
    (
        pairp(e) &&
        (
            symbolp(head(e)) &&
            ((!head(e).is_none()) && (string_downcase(head(e).to_string()) == ":type"))
        )
    )
}

/// Records every associated type a module trait declares in the module typmap with the trait's arity, as the
/// compiler's module scan does, so `Elem` and `(Elem c)` resolve to `m/elem` in the module's type scope.
pub fn xal_mod_assoc_typmap(xs: Val, n: Val, typmap: Val) -> Val {
    if (!pairp(xs)) {
        typmap
    } else if (al_truthy(&(xal_mod_assoc_entry_p(head(xs)))) &&
        pairp(tail(head(xs))) &&
        symbolp(head(tail(head(xs)))) &&
        (!head(tail(head(xs))).is_none())) {
        xal_mod_assoc_typmap(tail(xs), n, map_put(typmap, string_downcase(head(tail(head(xs))).to_string()), n))
    } else {
        xal_mod_assoc_typmap(tail(xs), n, typmap)
    }
}

/// Rewrites a trait's `(:type Name Bound ...)` declaration: the name becomes the member `m/name` (the spelling
/// the module's type scope resolves it to) and each bound resolves as a trait name.
pub fn xal_mod_rw_assoc_decl(e: Val, curmod: Val, env: Val) -> Val {
    if (!(al_truthy(&(xal_proper_list_p(e))) && pairp(tail(e)))) {
        cons(None, "Trait error: malformed associated type declaration, expected (:type Name Bound ...)")
    } else {
        xal_let_ok(
            (_n(xal_mod_check_no_slash_sym(head(tail(e)), "associated type")))(bs(xal_mod_rw_super_many(tail(tail(e)), env, None))),
            cons(true, cons(head(e), cons(xal_mod_qual_name(head(tail(e)), curmod), bs)))
        )
    }
}

/// Rewrites an impl's `(:type Name T)` binding: the name resolves through the module's type scope and imports
/// to the trait's `m/name` member (an unresolvable one stays bare and the trait pass refuses it), `T` as a type.
pub fn xal_mod_rw_assoc_bind(e: Val, env: Val, tpset: Val) -> Val {
    if (!(al_truthy(&(xal_proper_list_p(e))) &&
        (xal_proper_list_len(e) == 3) &&
        symbolp(head(tail(e))) &&
        (!head(tail(e)).is_none()))) {
        cons(None, "Trait error: malformed associated type binding, expected (:type Name T)")
    } else {
        xal_let_ok(
            (nr(xal_mod_rw_sym(head(tail(e)), None, true, env)))(tr(xal_mod_rw_type(nth(2, e), tpset, env))),
            cons(true, vec![head(e), nr, tr])
        )
    }
}

/// Flattens one `(trait (Ord a ...) ...)` declaration, qualifying the trait and all of its method and associated
/// type names. A Wave-T15 trait may take several type parameters; all of them stay unqualified in its members.
pub fn xal_mod_rw_trait_form(f: Val, env: Val) -> Val {
    let curmod = al_at(env, 0);
    let hdr = (if (al_truthy(&(xal_proper_list_p(f))) && pairp(tail(f))) { head(tail(f)) } else { None });
    if (!(pairp(hdr) &&
        al_truthy(&(xal_proper_list_p(hdr))) &&
        (xal_proper_list_len(hdr) >= 2) &&
        symbolp(head(hdr)) &&
        (!head(hdr).is_none()) &&
        (!(al_eq(head(hdr), true))) &&
        al_truthy(&(xal_mod_tyvar_list_p(tail(hdr)))))) {
        cons(None, "Trait error: malformed trait header, expected (TraitName tyvar ...)")
    } else {
        xal_let_ok(
            (_n(xal_mod_check_no_slash_sym(head(hdr), "trait name")))(ntn(xal_mod_check_trait_name(head(hdr), curmod, env, "trait"))),
            {
                let tvs = tail(hdr);
                let tpset = xal_mod_str_list_to_map(tvs, HashMap::new());
                let env2 = xal_mod_env_with_tpset(env, tpset);
                let nhdr = cons(ntn, tvs);
                xal_let_ok(
                    (mr(xal_mod_rw_trait_body(tail(tail(f)), curmod, env2, None)))(),
                    cons(true, cons(head(f), cons(nhdr, mr)))
                )
            }
        )
    }
}

/// Rewrites one impl member `def`, renaming it to the trait method it implements (resolved through imports).
pub fn xal_mod_rw_impl_member(f: Val, env: Val, tpfx: Val) -> Val {
    if (!(pairp(f) &&
        al_truthy(&(xal_proper_list_p(f))) &&
        (xal_proper_list_len(f) >= 4) &&
        symbolp(head(f)) &&
        (!head(f).is_none()))) {
        cons(None, "Trait error: an impl member must be a (def name params -> type body) form")
    } else {
        let hn = string_downcase(head(f).to_string());
        if (!((hn == "def") || (hn == "defun"))) {
            cons(None, concat("Trait error: unsupported form (", hn, ") inside an impl block"))
        } else {
            xal_let_ok(
                hr(xal_parse_defun_header_checked(head(tail(f))))(
                    mn(xal_mod_check_no_slash_sym(al_at(hr, 0), "impl member")),
                    dr(xal_mod_rw_def_form(f, env))
                ),
                cons(true, cons(head(dr), cons(xal_sym_perm(concat(tpfx, mn)), tail(tail(dr)))))
            )
        }
    }
}

/// Rewrites every member of an impl block in source order under the trait's own module prefix; an associated
/// type binding resolves its name in the type scope instead.
pub fn xal_mod_rw_impl_members(ms: Val, env: Val, tpfx: Val, acc: Val) -> Val {
    if ms.is_none() {
        cons(true, reverse(acc))
    } else {
        xal_let_ok(
            (mr(
                if al_truthy(&(xal_mod_assoc_entry_p(head(ms)))) {
                    xal_mod_rw_assoc_bind(head(ms), env, al_at(env, 7))
                } else {
                    xal_mod_rw_impl_member(head(ms), env, tpfx)
                }
            ))(),
            xal_mod_rw_impl_members(tail(ms), env, tpfx, cons(mr, acc))
        )
    }
}

/// Module prefix (`m/` or the empty string) of a resolved trait symbol, the prefix its methods carry.
pub fn xal_mod_trait_prefix(tr: Val) -> Val {
    head(xal_mod_split_prefix(tr))
}

/// Rewrites an `(Ord T ...)` impl head: the trait name through import visibility, every type (one per
/// Wave-T15 trait parameter) as a type expression.
pub fn xal_mod_rw_impl_head(hdr: Val, env: Val, tpset: Val) -> Val {
    if (!(pairp(hdr) &&
        al_truthy(&(xal_proper_list_p(hdr))) &&
        (xal_proper_list_len(hdr) >= 2) &&
        symbolp(head(hdr)) &&
        (!head(hdr).is_none()) &&
        (!(al_eq(head(hdr), true))))) {
        cons(None, "Trait error: malformed impl header, expected (TraitName ConcreteType ...)")
    } else {
        xal_let_ok(
            (tr(xal_mod_rw_sym(head(hdr), None, None, env)))(tys(xal_mod_rw_type_all(tail(hdr), tpset, env, None))),
            cons(true, cons(tr, tys))
        )
    }
}

/// Rewrites every type of a list as a type expression.
pub fn xal_mod_rw_type_all(ts: Val, tpset: Val, env: Val, acc: Val) -> Val {
    if ts.is_none() {
        cons(true, reverse(acc))
    } else {
        xal_let_ok(
            (r(xal_mod_rw_type(head(ts), tpset, env)))(),
            xal_mod_rw_type_all(tail(ts), tpset, env, cons(r, acc))
        )
    }
}

/// Collects the type variables of a parameterized impl's `((a Ord) b !e :where ...)` parameter list.
pub fn xal_mod_impl_cstr_tvs(cs: Val, acc: Val) -> Val {
    if (!pairp(cs)) {
        acc
    } else if al_eq(head(cs), sym(":where")) {
        acc
    } else {
        xal_mod_impl_cstr_tvs(tail(cs), (if (pairp(head(cs)) && symbolp(head(head(cs)))) { map_put(acc, string_downcase(head(head(cs)).to_string()), true) } else { (if (symbolp(head(cs)) && (!head(cs).is_none()) && (!al_truthy(&(xal_sym_bang_p(head(cs)))))) { map_put(acc, string_downcase(head(cs).to_string()), true) } else { acc }) }))
    }
}

/// Resolves the trait names inside a parameterized impl's parameter list `((a Ord) b !e :where ...)`.
pub fn xal_mod_rw_impl_cstrs(cs: Val, env: Val, acc: Val) -> Val {
    if cs.is_none() {
        cons(true, reverse(acc))
    } else if (!pairp(cs)) {
        cons(None, "Trait error: malformed impl constraint list")
    } else if al_eq(head(cs), sym(":where")) {
        xal_let_ok(
            (wr(xal_mod_rw_where_cons(tail(cs), env, None)))(),
            cons(true, xal_mod_rev_onto(acc, cons(head(cs), wr)))
        )
    } else if (symbolp(head(cs)) && (!head(cs).is_none()) && (!(al_eq(head(cs), true)))) {
        xal_mod_rw_impl_cstrs(tail(cs), env, cons(head(cs), acc))
    } else if (!(pairp(head(cs)) &&
        al_truthy(&(xal_proper_list_p(head(cs)))) &&
        (xal_proper_list_len(head(cs)) >= 2))) {
        cons(None, "Trait error: malformed impl constraint, expected (tyvar Trait ...)")
    } else {
        xal_let_ok(
            (br(xal_mod_rw_super_many(tail(head(cs)), env, None)))(),
            xal_mod_rw_impl_cstrs(tail(cs), env, cons(cons(head(head(cs)), br), acc))
        )
    }
}

/// Flattens one `(impl ...)` block, plain or parameterized, qualifying its trait, types and member names.
pub fn xal_mod_rw_impl_form(f: Val, env: Val) -> Val {
    if (!(al_truthy(&(xal_proper_list_p(f))) && (xal_proper_list_len(f) >= 2))) {
        cons(None, "Trait error: malformed impl block")
    } else {
        let a1 = head(tail(f));
        if al_truthy(&(xal_t15_pimpl_p(f))) {
            if (!(al_truthy(&(xal_proper_list_p(f))) && (xal_proper_list_len(f) >= 3))) {
                cons(None, "Trait error: a parameterized impl needs a trait head after its constraints")
            } else {
                let tpset = xal_mod_impl_cstr_tvs(a1, HashMap::new());
                let env2 = xal_mod_env_with_tpset(env, tpset);
                xal_let_ok(
                    (cr(xal_mod_rw_impl_cstrs(a1, env2, None)))(hr(xal_mod_rw_impl_head(nth(2, f), env2, tpset))),
                    xal_let_ok(
                        (mr(xal_mod_rw_impl_members(tail(tail(tail(f))), env2, xal_mod_trait_prefix(head(hr)), None)))(),
                        cons(true, cons(head(f), cons(cr, cons(hr, mr))))
                    )
                )
            }
        } else {
            xal_let_ok(
                (hr(xal_mod_rw_impl_head(a1, env, HashMap::new())))(),
                xal_let_ok(
                    (mr(xal_mod_rw_impl_members(tail(tail(f)), env, xal_mod_trait_prefix(head(hr)), None)))(),
                    cons(true, cons(head(f), cons(hr, mr)))
                )
            )
        }
    }
}

/// Rewrites the type-parameter list of a module-scoped constrained generic, resolving every trait name through
/// import visibility; `!e` effect binders are carried through unchanged. In a Wave-T15 `:where` header (`wm`) a
/// bare type variable is allowed before `:where` and the constraint tail is rewritten by `xal-mod-rw-where-cons`.
pub fn xal_mod_rw_gen_hdr(xs: Val, env: Val, wm: Val, acc: Val) -> Val {
    if xs.is_none() {
        cons(true, reverse(acc))
    } else if (!pairp(xs)) {
        cons(None, "Trait error: malformed constrained generic header")
    } else if (al_truthy(&(wm)) && al_eq(head(xs), sym(":where"))) {
        xal_let_ok(
            (wr(xal_mod_rw_where_cons(tail(xs), env, None)))(),
            cons(true, xal_mod_rev_onto(acc, cons(head(xs), wr)))
        )
    } else if al_truthy(&(xal_sym_bang_p(head(xs)))) {
        xal_mod_rw_gen_hdr(tail(xs), env, wm, cons(head(xs), acc))
    } else if (al_truthy(&(wm)) && symbolp(head(xs)) && (!head(xs).is_none())) {
        xal_mod_rw_gen_hdr(tail(xs), env, wm, cons(head(xs), acc))
    } else if (!(pairp(head(xs)) &&
        al_truthy(&(xal_proper_list_p(head(xs)))) &&
        (xal_proper_list_len(head(xs)) >= 2) &&
        symbolp(head(head(xs))))) {
        cons(
            None,
            "Trait error: every type parameter of a constrained generic must be a (tyvar Trait ...) constraint"
        )
    } else {
        xal_let_ok(
            (br(xal_mod_rw_super_many(tail(head(xs)), env, None)))(),
            xal_mod_rw_gen_hdr(tail(xs), env, wm, cons(cons(head(head(xs)), br), acc))
        )
    }
}

/// Prepends the reverse of `acc` onto `tail`.
pub fn xal_mod_rev_onto(acc: Val, tail_2: Val) -> Val {
    if acc.is_none() {
        tail_2
    } else {
        xal_mod_rev_onto(tail(acc), cons(head(acc), tail_2))
    }
}

/// Rewrites the constraints of a Wave-T15 `:where` tail exactly as the compiler's module pass does: each trait
/// name resolves through import visibility, and every type argument and both sides of an `(= (m/Elem c) T)`
/// equality are rewritten as types with the header's type variables (in `env`'s type-parameter set) kept.
pub fn xal_mod_rw_where_cons(cs: Val, env: Val, acc: Val) -> Val {
    if cs.is_none() {
        cons(true, reverse(acc))
    } else if (!pairp(cs)) {
        cons(None, "Trait error: malformed :where constraint list")
    } else {
        let c = head(cs);
        if (pairp(c) && al_truthy(&(xal_proper_list_p(c))) && al_eq(head(c), sym("="))) {
            xal_let_ok(
                (r(xal_mod_rw_type_all(tail(c), al_at(env, 7), env, None)))(),
                xal_mod_rw_where_cons(tail(cs), env, cons(cons(head(c), r), acc))
            )
        } else if (pairp(c) &&
            al_truthy(&(xal_proper_list_p(c))) &&
            symbolp(head(c)) &&
            (!head(c).is_none()) &&
            (!(al_eq(head(c), true)))) {
            xal_let_ok(
                (tn(xal_mod_rw_sym(head(c), None, None, env)))(r(xal_mod_rw_type_all(tail(c), al_at(env, 7), env, None))),
                xal_mod_rw_where_cons(tail(cs), env, cons(cons(tn, r), acc))
            )
        } else {
            xal_mod_rw_where_cons(tail(cs), env, cons(c, acc))
        }
    }
}

/// Collects the type variables bound by a constrained generic header (bare or `(tyvar Trait ...)`, up to a
/// `:where` tail) so its parameter types and constraints resolve locally.
pub fn xal_mod_gen_tvs(xs: Val, acc: Val) -> Val {
    if (!pairp(xs)) {
        acc
    } else if al_eq(head(xs), sym(":where")) {
        acc
    } else if (pairp(head(xs)) && symbolp(head(head(xs)))) {
        xal_mod_gen_tvs(tail(xs), map_put(acc, string_downcase(head(head(xs)).to_string()), true))
    } else if (symbolp(head(xs)) && (!head(xs).is_none()) && (!al_truthy(&(xal_sym_bang_p(head(xs)))))) {
        xal_mod_gen_tvs(tail(xs), map_put(acc, string_downcase(head(xs).to_string()), true))
    } else {
        xal_mod_gen_tvs(tail(xs), acc)
    }
}

/// Flattens a module-scoped constrained generic `(def (f (a Ord)) ...)` or Wave-T15 `(def (f a b :where ...) ...)`:
/// the function name is qualified and every trait bound and constraint is resolved, so the trait passes see an
/// ordinary top-level generic over `m/ord`.
pub fn xal_mod_rw_generic_def(f: Val, env: Val) -> Val {
    let curmod = al_at(env, 0);
    let hdr = head(tail(f));
    let fnm = head(hdr);
    let wm = xal_mod_where_def_p(f);
    let env2 = xal_mod_env_with_tpset(env, xal_mod_gen_tvs(tail(hdr), HashMap::new()));
    xal_let_ok(
        (_n(xal_mod_check_no_slash_sym(fnm, "constrained generic")))(
            nf(xal_mod_check_trait_name(fnm, curmod, env, "constrained generic")),
            cr(xal_mod_rw_gen_hdr(tail(hdr), env2, wm, None))
        ),
        xal_let_ok(
            (pr(xal_mod_rw_params(nth(2, f), None, env2)))(),
            {
                let lex0 = tail(pr);
                let sig = xal_mod_split_defun_sig(tail(tail(tail(f))));
                let hasret = al_at(sig, 0);
                xal_let_ok(
                    (rr(
                        if al_truthy(&(hasret)) {
                            xal_mod_rw_ret_sig(al_at(sig, 1), lex0, env2)
                        } else {
                            cons(true, None)
                        }
                    ))(br(xal_mod_rw_contracts_body(al_at(sig, 4), lex0, env2, None))),
                    {
                        let withcap = (if al_truthy(&(al_at(sig, 2))) { cons(al_at(sig, 3), br) } else { br });
                        let nrest = (if al_truthy(&(hasret)) { cons(sym("->"), cons(rr, withcap)) } else { withcap });
                        cons(true, cons(head(f), cons(cons(nf, cr), cons(head(pr), nrest))))
                    }
                )
            }
        )
    )
}

/// True for a `def` whose generic header carries a Wave-T15 `:where` constraint tail.
pub fn xal_mod_where_def_p(f: Val) -> Val {
    if al_truthy(&(xal_proper_list_p(f))) {
        if pairp(tail(f)) {
            if pairp(head(tail(f))) {
                if al_truthy(&(xal_proper_list_p(head(tail(f))))) {
                    (
                        symbolp(head(head(tail(f)))) &&
                        (
                            (!head(head(tail(f))).is_none()) &&
                            (!((member(sym(":where"), tail(head(tail(f))))).is_none()))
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
    } else {
        None
    }
}

/// True for a `def` whose header carries a `(tyvar Trait ...)` trait constraint.
pub fn xal_mod_constrained_def_p(f: Val) -> Val {
    if al_truthy(&(xal_proper_list_p(f))) {
        if pairp(tail(f)) {
            if pairp(head(tail(f))) {
                if al_truthy(&(xal_proper_list_p(head(tail(f))))) {
                    if symbolp(head(head(tail(f)))) {
                        if (!head(head(tail(f))).is_none()) {
                            xal_t9c_has_constraint_p(tail(head(tail(f))))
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

/// Flattens `(module ...)` blocks and `(import ...)` forms into qualified top-level forms matching compiler semantics.
pub fn xal_mod_rw_top_list(forms: Val, env: Val, stk: Val, acc: Val) -> Val {
    if forms.is_none() {
        if stk.is_none() {
            cons(true, reverse(acc))
        } else {
            let top = head(stk);
            xal_mod_rw_top_list(tail(top), head(top), tail(stk), acc)
        }
    } else {
        let f = head(forms);
        let curmod = al_at(env, 0);
        if (pairp(f) && symbolp(head(f)) && (!head(f).is_none())) {
            let hn = string_downcase(head(f).to_string());
            if (hn == "module") {
                let mname = string_downcase(head(tail(f)).to_string());
                let mrec = (al_at(env, 6)).get(mname);
                let menv = vec![
                    mname,
                    al_at(mrec, 1),
                    al_at(mrec, 2),
                    al_at(mrec, 3),
                    HashMap::new(),
                    HashMap::new(),
                    al_at(env, 6),
                    None,
                    al_at(env, 8)
                ];
                xal_mod_rw_top_list(tail(tail(f)), menv, cons(cons(env, tail(forms)), stk), acc)
            } else if (hn == "import") {
                xal_let_ok(
                    (ir(xal_mod_process_import(f, curmod, al_at(env, 1), al_at(env, 4), al_at(env, 5), al_at(env, 6))))(),
                    {
                        let nenv = vec![
                            curmod,
                            al_at(env, 1),
                            al_at(env, 2),
                            al_at(env, 3),
                            head(ir),
                            tail(ir),
                            al_at(env, 6),
                            None,
                            al_at(env, 8)
                        ];
                        xal_mod_rw_top_list(tail(forms), nenv, stk, acc)
                    }
                )
            } else if (hn == "export") {
                if curmod.is_none() {
                    xal_mod_rw_top_list(tail(forms), env, stk, cons(f, acc))
                } else {
                    xal_mod_rw_top_list(tail(forms), env, stk, acc)
                }
            } else if (hn == "type") {
                if (!(al_truthy(&(xal_proper_list_p(f))) && (xal_proper_list_len(f) == 3))) {
                    cons(None, "Type error: malformed type alias")
                } else {
                    xal_let_ok(
                        hr(xal_parse_type_alias_header_checked(head(tail(f))))(),
                        {
                            let tpset = xal_mod_str_list_to_map(al_at(hr, 2), HashMap::new());
                            let nhdr = xal_mod_rw_top_hdr(head(tail(f)), curmod);
                            xal_let_ok(
                                (tr(xal_mod_rw_type(nth(2, f), tpset, env)))(),
                                xal_mod_rw_top_list(tail(forms), env, stk, cons(vec![sym("type"), nhdr, tr], acc))
                            )
                        }
                    )
                }
            } else if ((hn == "def") || (hn == "def-") || (hn == "defun") || (hn == "defun-local")) {
                if (al_truthy(&(xal_mod_where_def_p(f))) || al_truthy(&(xal_mod_constrained_def_p(f)))) {
                    xal_let_ok(
                        (gr(xal_mod_rw_generic_def(f, env)))(),
                        xal_mod_rw_top_list(tail(forms), env, stk, cons(gr, acc))
                    )
                } else {
                    xal_let_ok(
                        (dr(xal_mod_rw_def_form(f, env)))(),
                        xal_mod_rw_top_list(tail(forms), env, stk, cons(dr, acc))
                    )
                }
            } else if ((hn == "law") || (hn == "bidi-law") || (hn == "verify-theorem")) {
                xal_let_ok(
                    (lr(xal_mod_rw_law_form(f, env)))(),
                    xal_mod_rw_top_list(tail(forms), env, stk, cons(lr, acc))
                )
            } else if (hn == "trait") {
                xal_let_ok(
                    (tr(xal_mod_rw_trait_form(f, env)))(),
                    xal_mod_rw_top_list(tail(forms), env, stk, cons(tr, acc))
                )
            } else if (hn == "impl") {
                xal_let_ok(
                    (ir(xal_mod_rw_impl_form(f, env)))(),
                    xal_mod_rw_top_list(tail(forms), env, stk, cons(ir, acc))
                )
            } else if ((hn == "struct") || (hn == "defstruct")) {
                let hdr = (if pairp(tail(f)) { xal_parse_type_header(head(tail(f))) } else { None });
                if hdr.is_none() {
                    cons(None, "Module error: invalid struct definition")
                } else {
                    let tparams = al_at(hdr, 2);
                    let tpset = xal_mod_str_list_to_map(tparams, HashMap::new());
                    let all_tm = xal_mod_all_types_env(env);
                    let sym_tm = xal_mod_to_sym_tmap(map_keys(all_tm), all_tm, HashMap::new());
                    let fields = xal_defstruct_raw_fields_with(tail(tail(f)), sym_tm, tparams);
                    let nhdr = xal_mod_rw_top_hdr(head(tail(f)), curmod);
                    xal_let_ok(
                        (fr(xal_mod_rw_struct_fields(fields, tpset, env, None)))(),
                        xal_mod_rw_top_list(tail(forms), env, stk, cons(cons(head(f), cons(nhdr, fr)), acc))
                    )
                }
            } else if (hn == "data") {
                let hdr = (if pairp(tail(f)) { xal_parse_type_header(head(tail(f))) } else { None });
                if hdr.is_none() {
                    cons(None, "Module error: invalid data definition")
                } else {
                    let tpset = xal_mod_str_list_to_map(al_at(hdr, 2), HashMap::new());
                    let nhdr = xal_mod_rw_top_hdr(head(tail(f)), curmod);
                    xal_let_ok(
                        (vr(xal_mod_rw_data_vars(tail(tail(f)), curmod, tpset, env, None)))(),
                        xal_mod_rw_top_list(tail(forms), env, stk, cons(cons(sym("data"), cons(nhdr, vr)), acc))
                    )
                }
            } else if (hn == "defvar") {
                if (!(xal_proper_list_len(f) == 3)) {
                    xal_mod_rw_top_list(tail(forms), env, stk, cons(f, acc))
                } else {
                    let nv = if curmod.is_none() {
                        head(tail(f))
                    } else {
                        string_to_symbol(concat(curmod, "/", string_downcase(head(tail(f)).to_string())))
                    };
                    xal_let_ok(
                        (rr(xal_mod_rw_expr(nth(2, f), None, env)))(),
                        xal_mod_rw_top_list(tail(forms), env, stk, cons(vec![head(f), nv, rr], acc))
                    )
                }
            } else {
                xal_let_ok(
                    (er(xal_mod_rw_expr(f, None, env)))(),
                    xal_mod_rw_top_list(tail(forms), env, stk, cons(er, acc))
                )
            }
        } else {
            xal_let_ok(
                (er(xal_mod_rw_expr(f, None, env)))(),
                xal_mod_rw_top_list(tail(forms), env, stk, cons(er, acc))
            )
        }
    }
}

/// Top-level module flattener: collects modules, checks import cycles, validates exports, and rewrites all forms.
pub fn xal_expand_modules(forms: Val) -> Val {
    if (!al_truthy(&(xal_mod_has_forms_p(forms)))) {
        cons(true, forms)
    } else {
        let top_sym_tmap = xal_mod_collect_body_tnames(forms, HashMap::new());
        xal_let_ok(
            (col(xal_mod_collect_loop(forms, top_sym_tmap, HashMap::new(), None, HashMap::new(), HashMap::new(), HashMap::new())))(_cyc(xal_mod_check_cycles(al_at(col, 1), al_at(col, 0)))),
            {
                let env0 = vec![
                    None,
                    al_at(col, 2),
                    al_at(col, 3),
                    al_at(col, 4),
                    HashMap::new(),
                    HashMap::new(),
                    al_at(col, 0),
                    None,
                    al_at(col, 3)
                ];
                xal_mod_rw_top_list(forms, env0, None, None)
            }
        )
    }
}

/// True for an exact borrow head name (lowercased), never a prefix: `&rest` and `&open` are not borrows.
pub fn xal_t18c_lean_bor_head_p(s: Val) -> bool {
    (
        stringp(s) &&
        (
            (s == "&vec") ||
            (
                (s == "&map") ||
                (
                    (s == "&record") ||
                    (
                        (s == "&strbuf") ||
                        (
                            (s == "&i64-vec") ||
                            ((s == "&f64-vec") || ((s == "&f32-vec") || ((s == "&i32-vec") || (s == "&u8-vec"))))
                        )
                    )
                )
            )
        )
    )
}

/// The base type of a borrow type (`(&vec T)` -> `(vec T)`, `&strbuf` -> `strbuf`); any other type unchanged.
pub fn xal_t18c_lean_erase_type(ty: Val) -> Val {
    if (symbolp(ty) &&
        (!ty.is_none()) &&
        al_truthy(&(xal_t18c_lean_bor_head_p(string_downcase(ty.to_string()))))) {
        string_to_symbol((&ty.to_string()[1..ty.to_string().len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else if (pairp(ty) &&
        symbolp(head(ty)) &&
        (!head(ty).is_none()) &&
        al_truthy(&(xal_t18c_lean_bor_head_p(string_downcase(head(ty).to_string()))))) {
        cons(
            string_to_symbol((&head(ty).to_string()[1..head(ty).to_string().len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)),
            tail(ty)
        )
    } else {
        ty
    }
}

/// Reverses `acc` in front of an (improper) tail.
pub fn xal_t18c_lean_rev_tail(acc: Val, tail_2: Val) -> Val {
    if acc.is_none() {
        tail_2
    } else {
        xal_t18c_lean_rev_tail(tail(acc), cons(head(acc), tail_2))
    }
}

/// A parameter list with the top-level type of every `(name Type ...)` parameter erased.
pub fn xal_t18c_lean_erase_params(ps: Val, acc: Val) -> Val {
    if (!pairp(ps)) {
        xal_t18c_lean_rev_tail(acc, ps)
    } else {
        let p = head(ps);
        xal_t18c_lean_erase_params(tail(ps), cons(
            if (pairp(p) && pairp(tail(p))) {
                cons(head(p), cons(xal_t18c_lean_erase_type(head(tail(p))), tail(tail(p))))
            } else {
                p
            },
            acc
        ))
    }
}

/// One top-level form with borrow parameter types erased (`def` / `def-` and long forms; `module` bodies).
pub fn xal_t18c_lean_erase_form(f: Val) -> Val {
    if (!(pairp(f) && symbolp(head(f)) && (!head(f).is_none()) && pairp(tail(f)))) {
        f
    } else {
        let h = string_downcase(head(f).to_string());
        if (((h == "def") || (h == "def-") || (h == "defun") || (h == "defun-local")) &&
            pairp(tail(tail(f)))) {
            cons(
                head(f),
                cons(
                    head(tail(f)),
                    cons(xal_t18c_lean_erase_params(head(tail(tail(f))), None), tail(tail(tail(f))))
                )
            )
        } else if (h == "module") {
            cons(head(f), cons(head(tail(f)), xal_t18c_lean_erase_forms(tail(tail(f)), None)))
        } else {
            f
        }
    }
}

/// Every top-level form with borrow parameter types erased.
pub fn xal_t18c_lean_erase_forms(forms: Val, acc: Val) -> Val {
    if (!pairp(forms)) {
        xal_t18c_lean_rev_tail(acc, forms)
    } else {
        xal_t18c_lean_erase_forms(tail(forms), cons(xal_t18c_lean_erase_form(head(forms)), acc))
    }
}

/// Self-test source using `&` borrow parameters (`bor` t) or the same program with plain base types (`bor` nil).
pub fn xal_t18c_lean_st_src(bor: bool) -> String {
    concat("(def rd ((v ", (if al_truthy(&(bor)) { "(&vec i64)" } else { "(vec i64)" }), ") (m ", (if al_truthy(&(bor)) { "(&map str i64)" } else { "(map str i64)" }), ")) -> i64\n", "  (+ (len v) (map-get-or m \"k\" 0)))\n", "(def- tot ((v ", (if al_truthy(&(bor)) { "(&vec i64)" } else { "(vec i64)" }), ") (i i64) (acc i64)) -> i64\n", "  (if (>= i (len v)) acc (tot v (+ i 1) (+ acc 1))))\n")
}

/// Wave-T18 self-check: extracting a program with `&` borrow parameters gives byte-identical Lean to the same program
/// with plain base types (the erasure is exact), and a borrow type outside a parameter fails closed.
// !caps: !io
pub fn xal_st_t18c_lean_erasure() -> bool {
    let pb = xal_parse_lisp_guarded(xal_t18c_lean_st_src(true));
    let pp = xal_parse_lisp_guarded(xal_t18c_lean_st_src(None));
    let pf = xal_parse_lisp_guarded("(struct S (a (&vec i64)))\n(def f ((s S)) -> i64 1)\n");
    let ok = if al_truthy(&(head(pb))) {
        if al_truthy(&(head(pp))) {
            if al_truthy(&(head(pf))) {
                {
                    let (ok1, r1, _d1, _l1) = xal_translate_program_roots(xal_t18c_lean_erase_forms(tail(pb), None), "T18c", None, None);
                    let (ok2, r2, _d2, _l2) = xal_translate_program_roots(tail(pp), "T18c", None, None);
                    let (ok3, _r3, _d3, _l3) = xal_translate_program_roots(xal_t18c_lean_erase_forms(tail(pf), None), "T18c", None, None);
                    if al_truthy(&(ok1)) {
                        (if al_truthy(&(ok2)) { ((r1 == r2) && ok3.is_none()) } else { None })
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
    };
    print(concat((if al_truthy(&(ok)) { "[PASS] " } else { "[FAIL] " }), "Wave-T18 & borrow erasure: borrow program extracts byte-identically to its base-type twin; a borrow field fails closed"));
    ok
}

