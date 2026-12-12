// [Alien pure view (rust) | 89 fns, 0 structs | 0 effectful]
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

/// Expands a length slot under `subst` into a bounded work form `(list c0 terms)`
/// for solving and canonicalization; returns `nil` on budget overflow or unknown `nil`.
pub fn xa_vlu_subst_work(slot: Val, subst: Val) -> Val {
    xa_vlu_subst_work_n(slot, subst, 16)
}

/// Depth-bounded worker of `xa-vlu-subst-work` following flexible variable chains safely.
pub fn xa_vlu_subst_work_n(slot: Val, subst: Val, depth: Val) -> Val {
    if (slot.is_none() || (depth <= 0)) {
        None
    } else if al_truthy(&(xa_vecn_int_lit_p(slot))) {
        if al_truthy(&(xa_vlin_in_bound_p(slot, 1073741824))) {
            vec![slot, None]
        } else {
            None
        }
    } else if al_truthy(&(xa_vecn_len_rigid_p(slot))) {
        vec![0, vec![cons(slot, 1)]]
    } else if al_truthy(&(xa_vecn_len_var_p(slot))) {
        let d = xa_gtyp_deref(slot, subst);
        if d.is_none() {
            None
        } else if al_truthy(&(xa_vecn_len_var_p(d))) {
            vec![0, vec![cons(d, 1)]]
        } else {
            xa_vlu_subst_work_n(d, subst, (depth - 1))
        }
    } else if al_truthy(&(xa_vlin_p(slot))) {
        let c0 = nth(1, slot);
        if al_truthy(&(xa_vlin_in_bound_p(c0, 1073741824))) {
            xa_vlu_subst_terms(nth(2, slot), subst, (depth - 1), vec![c0, None])
        } else {
            None
        }
    } else {
        None
    }
}

/// Accumulates substituted linear terms into a work form using intermediate work arithmetic.
pub fn xa_vlu_subst_terms(ts: Val, subst: Val, depth: Val, acc: Val) -> Val {
    if acc.is_none() {
        None
    } else if ts.is_none() {
        acc
    } else {
        let it = head(ts);
        let vw = xa_vlu_subst_work_n(head(it), subst, depth);
        let sw = xa_vlin_work_scale(vw, tail(it));
        xa_vlu_subst_terms(tail(ts), subst, depth, xa_vlin_work_add(acc, sw))
    }
}

/// Dereferences any canonical length slot under `subst`, folding bound variables inside `"lin"`
/// and returning `nil` if a length variable resolved to `any` or overflowed the canonical bound.
pub fn xa_vlu_deref_len(l: Val, subst: Val) -> Val {
    if al_truthy(&(xa_vecn_int_lit_p(l))) {
        l
    } else if al_truthy(&(xa_vecn_len_rigid_p(l))) {
        l
    } else if al_truthy(&(xa_vecn_len_var_p(l))) {
        let d = xa_gtyp_deref(l, subst);
        if d.is_none() {
            None
        } else if al_truthy(&(xa_vlin_p(d))) {
            xa_vlin_work_slot(xa_vlu_subst_work(d, subst))
        } else {
            d
        }
    } else if al_truthy(&(xa_vlin_p(l))) {
        xa_vlin_work_slot(xa_vlu_subst_work(l, subst))
    } else {
        l
    }
}

/// Refreshes every variable inside a `"lin"` slot via `tmap` and `uvmap`, returning `(slot uvmap gid)`.
pub fn xa_vlu_fresh_len(l: Val, tmap: Val, uvmap: Val, gid: Val) -> Val {
    xa_vlu_fresh_terms(nth(2, l), tmap, uvmap, gid, vec![nth(1, l), None])
}

/// Worker of `xa-vlu-fresh-len` threading `uvmap`, `gid`, and the accumulated work form.
pub fn xa_vlu_fresh_terms(ts: Val, tmap: Val, uvmap: Val, gid: Val, wacc: Val) -> Val {
    if wacc.is_none() {
        vec![None, uvmap, gid]
    } else if ts.is_none() {
        vec![xa_vlin_work_slot(wacc), uvmap, gid]
    } else {
        let it = head(ts);
        let fr = xa_vecn_fresh_len(head(it), tmap, uvmap, gid);
        let fw = xa_vlin_parts(nth(0, fr));
        let sw = xa_vlin_work_scale(fw, tail(it));
        xa_vlu_fresh_terms(tail(ts), tmap, nth(1, fr), nth(2, fr), xa_vlin_work_add(wacc, sw))
    }
}

/// Instantiates lambda-local length UVs (`uid >= min_gid`) inside an atomic or compound length slot.
pub fn xa_vlu_inst_poly_len(l: Val, min_gid: Val, uvmap: Val, gid: Val) -> Val {
    if (al_truthy(&(xa_vecn_len_var_p(l))) && (nth(1, l) >= min_gid)) {
        let uk = (nth(1, l)).to_string();
        let uh = xa_avl_get(uk, uvmap);
        if (!uh.is_none()) {
            vec![tail(uh), uvmap, gid]
        } else {
            let nv = vec!["uv", gid];
            vec![nv, xa_avl_put(uk, nv, uvmap), (gid + 1)]
        }
    } else if al_truthy(&(xa_vlin_p(l))) {
        xa_vlu_inst_poly_terms(nth(2, l), min_gid, uvmap, gid, vec![nth(1, l), None])
    } else {
        vec![l, uvmap, gid]
    }
}

/// Worker of `xa-vlu-inst-poly-len` over `"lin"` coefficient terms.
pub fn xa_vlu_inst_poly_terms(ts: Val, min_gid: Val, uvmap: Val, gid: Val, wacc: Val) -> Val {
    if wacc.is_none() {
        vec![None, uvmap, gid]
    } else if ts.is_none() {
        vec![xa_vlin_work_slot(wacc), uvmap, gid]
    } else {
        let it = head(ts);
        let ir = xa_vlu_inst_poly_len(head(it), min_gid, uvmap, gid);
        let sw = xa_vlin_work_scale(xa_vlin_parts(nth(0, ir)), tail(it));
        xa_vlu_inst_poly_terms(tail(ts), min_gid, nth(1, ir), nth(2, ir), xa_vlin_work_add(wacc, sw))
    }
}

/// Tests whether a length slot contains any unbound flexible variable with `uid >= min_gid`.
pub fn xa_vlu_len_has_uv_ge_p(l: Val, min_gid: Val, subst: Val) -> Val {
    let d = xa_vlu_deref_len(l, subst);
    if al_truthy(&(xa_vecn_len_var_p(d))) {
        (nth(1, d) >= min_gid)
    } else if al_truthy(&(xa_vlin_p(d))) {
        xa_vlu_terms_uv_ge_p(nth(2, d), min_gid)
    } else {
        None
    }
}

/// Worker of `xa-vlu-len-has-uv-ge-p` scanning canonical `"lin"` terms.
pub fn xa_vlu_terms_uv_ge_p(ts: Val, min_gid: Val) -> Val {
    if ts.is_none() {
        None
    } else if (al_truthy(&(xa_vecn_len_var_p(head(head(ts))))) && (nth(1, head(head(ts))) >= min_gid)) {
        true
    } else {
        xa_vlu_terms_uv_ge_p(tail(ts), min_gid)
    }
}

/// Tests whether a length slot mentions any flexible variable whose id string is in `uvset`.
pub fn xa_vlu_len_has_uv_in_p(l: Val, uvset: Val) -> Val {
    if uvset.is_none() {
        None
    } else if al_truthy(&(xa_vecn_len_var_p(l))) {
        (!((xa_sb_has_p((nth(1, l)).to_string(), uvset)).is_none()))
    } else if al_truthy(&(xa_vlin_p(l))) {
        xa_vlu_terms_uv_in_p(nth(2, l), uvset)
    } else {
        None
    }
}

/// Worker of `xa-vlu-len-has-uv-in-p` scanning `"lin"` terms.
pub fn xa_vlu_terms_uv_in_p(ts: Val, uvset: Val) -> Val {
    if ts.is_none() {
        None
    } else if (al_truthy(&(xa_vecn_len_var_p(head(head(ts))))) &&
        (!((xa_sb_has_p((nth(1, head(head(ts)))).to_string(), uvset)).is_none()))) {
        true
    } else {
        xa_vlu_terms_uv_in_p(tail(ts), uvset)
    }
}

/// Pushes every variable term of a `"lin"` alist onto an explicit traversal stack.
pub fn xa_vlu_push_vars(ts: Val, rem: Val) -> Val {
    if ts.is_none() {
        rem
    } else {
        xa_vlu_push_vars(tail(ts), cons(head(head(ts)), rem))
    }
}

/// Records `uv-key -> param-name` entries from a call's `tmap` for C4/C5/C6 diagnostic spelling.
pub fn xa_vlu_tmap_names(tmap: Val, acc: Val) -> Val {
    if tmap.is_none() {
        acc
    } else {
        xa_vlu_tmap_names_loop(map_keys(tmap), tmap, acc)
    }
}

/// Worker of `xa-vlu-tmap-names` iterating over `tmap` keys.
pub fn xa_vlu_tmap_names_loop(ks: Val, tmap: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let nm = head(ks);
        let v = tmap.get(nm);
        xa_vlu_tmap_names_loop(tail(ks), tmap, if al_truthy(&(xa_vecn_len_var_p(v))) {
            xa_avl_put(xa_gtyp_uv_key(nth(1, v)), xa_gtyp_lr_plain(nm), acc)
        } else {
            acc
        })
    }
}

/// Merges `tmap` length display names into `subst`'s `" ?vlnames"` map when `tmap` is non-empty.
pub fn xa_vlu_note_tmap_names(tmap: Val, subst: Val) -> Val {
    if tmap.is_none() {
        subst
    } else {
        let nm = xa_vlu_tmap_names(tmap, (if subst.is_none() { None } else { subst.get(" ?vlnames") }));
        if nm.is_none() {
            subst
        } else {
            xa_avl_put(" ?vlnames", nm, subst)
        }
    }
}

/// Looks up the diagnostic display name of a flexible variable, falling back to `"_"`.
pub fn xa_vlu_uv_disp_name(u: Val, names: Val) -> Val {
    let hit = (if names.is_none() { None } else { xa_avl_get(xa_gtyp_uv_key(nth(1, u)), names) });
    if (!hit.is_none()) {
        tail(hit)
    } else {
        "_"
    }
}

/// Replaces flexible variables inside a `"lin"` term list with their display strings for printing.
pub fn xa_vlu_map_disp_terms(ts: Val, names: Val, acc: Val) -> Val {
    if ts.is_none() {
        reverse(acc)
    } else {
        let it = head(ts);
        let v = head(it);
        let nv = (if al_truthy(&(xa_vecn_len_var_p(v))) { xa_vlu_uv_disp_name(v, names) } else { (if al_truthy(&(xa_vecn_len_rigid_p(v))) { nth(1, v) } else { v }) });
        xa_vlu_map_disp_terms(tail(ts), names, cons(cons(nv, tail(it)), acc))
    }
}

/// Formats a canonical length slot for user diagnostics, preserving signed ints and named variables.
pub fn xa_vlu_fmt_slot(slot: Val, names: Val) -> Val {
    if slot.is_none() {
        "_"
    } else if al_truthy(&(xa_vecn_int_lit_p(slot))) {
        slot.to_string()
    } else if al_truthy(&(xa_vecn_len_rigid_p(slot))) {
        nth(1, slot)
    } else if al_truthy(&(xa_vecn_len_var_p(slot))) {
        xa_vlu_uv_disp_name(slot, names)
    } else if al_truthy(&(xa_vlin_p(slot))) {
        let mapped = xa_vlu_map_disp_terms(nth(2, slot), names, None);
        xa_vlin_fmt_user(vec!["lin", nth(1, slot), mapped])
    } else {
        slot.to_string()
    }
}

/// Formats a length slot after dereferencing under `subst`, keeping `_` for unbound flexible vars
/// to preserve Wave-T12 argument diagnostics while printing `"lin"` slots in user-facing form.
pub fn xa_vlu_fmt_len(l: Val, subst: Val) -> Val {
    xa_vlu_fmt_slot(xa_vlu_deref_len(l, subst), None)
}

/// Tests whether a generic type term contains any `"vn"` length-indexed vector (bounded explicit stack).
pub fn xa_vlu_type_has_vn_p(tp: Val, subst: Val) -> Val {
    xa_vlu_has_vn_loop(vec![tp], subst, 0)
}

/// Worker of `xa-vlu-type-has-vn-p` walking compound generic type constructors.
pub fn xa_vlu_has_vn_loop(stk: Val, subst: Val, n: Val) -> Val {
    if (stk.is_none() || (n > 256)) {
        None
    } else {
        let t0 = xa_gtyp_deref(head(stk), subst);
        let rem = tail(stk);
        let n1 = (n + 1);
        if (!pairp(t0)) {
            xa_vlu_has_vn_loop(rem, subst, n1)
        } else if (head(t0) == "vn") {
            true
        } else if ((head(t0) == "g") || (head(t0) == "m")) {
            xa_vlu_has_vn_loop(xa_rev_prepend(nth(2, t0), rem), subst, n1)
        } else if (head(t0) == "fn") {
            xa_vlu_has_vn_loop(cons(nth(2, t0), xa_rev_prepend(nth(1, t0), rem)), subst, n1)
        } else if ((head(t0) == "or") || (head(t0) == "values")) {
            xa_vlu_has_vn_loop(xa_rev_prepend(nth(1, t0), rem), subst, n1)
        } else if (head(t0) == "?") {
            xa_vlu_has_vn_loop(cons(nth(1, t0), rem), subst, n1)
        } else if (head(t0) == "u") {
            xa_vlu_has_vn_loop(cons(nth(1, t0), cons(nth(2, t0), rem)), subst, n1)
        } else {
            xa_vlu_has_vn_loop(rem, subst, n1)
        }
    }
}

/// Widens any `"vn"` in a call result `r0` whose length still mentions an unbound UV from `terms`,
/// so an expected return type at the caller can never bind or invent a callee length variable.
pub fn xa_vlu_widen_call_ret(r0: Val, terms: Val) -> Val {
    if (!pairp(r0)) {
        r0
    } else {
        let uvset = xa_gtyp_collect_uvs_loop(terms, None);
        if uvset.is_none() {
            r0
        } else {
            xa_vlu_widen_vn_eval(r0, uvset, None)
        }
    }
}

/// Explicit-stack walker widening only `"vn"` slots whose length contains a UV in `uvset`.
pub fn xa_vlu_widen_vn_eval(t0: Val, uvset: Val, kstk: Val) -> Val {
    if (!pairp(t0)) {
        xa_vlu_widen_vn_cont(t0, uvset, kstk)
    } else if (head(t0) == "vn") {
        let len0 = (if al_truthy(&(xa_vlu_len_has_uv_in_p(nth(3, t0), uvset))) { None } else { nth(3, t0) });
        xa_vlu_widen_vn_eval(nth(2, t0), uvset, cons(vec![10, nth(1, t0), len0, xa_nth_safe(4, t0)], kstk))
    } else if ((head(t0) == "g") || (head(t0) == "m")) {
        let as_ = nth(2, t0);
        if as_.is_none() {
            xa_vlu_widen_vn_cont(t0, uvset, kstk)
        } else {
            xa_vlu_widen_vn_eval(head(as_), uvset, cons(vec![0, head(t0), nth(1, t0), None, tail(as_)], kstk))
        }
    } else if (head(t0) == "fn") {
        let ps = nth(1, t0);
        let rt = nth(2, t0);
        let ef = xa_gtyp_fn_eff(t0);
        if ps.is_none() {
            xa_vlu_widen_vn_eval(rt, uvset, cons(vec![2, None, ef], kstk))
        } else {
            xa_vlu_widen_vn_eval(head(ps), uvset, cons(vec![1, None, tail(ps), rt, ef], kstk))
        }
    } else if (head(t0) == "values") {
        let ts = nth(1, t0);
        if ts.is_none() {
            xa_vlu_widen_vn_cont(t0, uvset, kstk)
        } else {
            xa_vlu_widen_vn_eval(head(ts), uvset, cons(vec![5, None, tail(ts), xa_nth_safe(2, t0)], kstk))
        }
    } else if (head(t0) == "?") {
        xa_vlu_widen_vn_eval(nth(1, t0), uvset, cons(vec![6], kstk))
    } else if al_truthy(&(xa_gtyp_or_p(t0))) {
        let ms = nth(1, t0);
        xa_vlu_widen_vn_eval(head(ms), uvset, cons(vec![9, None, tail(ms), xa_nth_safe(2, t0)], kstk))
    } else if (head(t0) == "u") {
        xa_vlu_widen_vn_eval(nth(1, t0), uvset, cons(vec![3, nth(2, t0)], kstk))
    } else {
        xa_vlu_widen_vn_cont(t0, uvset, kstk)
    }
}

/// Continuation dispatcher for `xa-vlu-widen-vn-eval`.
pub fn xa_vlu_widen_vn_cont(val: Val, uvset: Val, kstk: Val) -> Val {
    if kstk.is_none() {
        val
    } else {
        let fr = head(kstk);
        let rem = tail(kstk);
        let kind = head(fr);
        if (kind == 0) {
            let ndone = cons(val, nth(3, fr));
            let rest = nth(4, fr);
            if rest.is_none() {
                xa_vlu_widen_vn_cont(vec![nth(1, fr), nth(2, fr), reverse(ndone)], uvset, rem)
            } else {
                xa_vlu_widen_vn_eval(head(rest), uvset, cons(vec![0, nth(1, fr), nth(2, fr), ndone, tail(rest)], rem))
            }
        } else if (kind == 1) {
            let ndone = cons(val, nth(1, fr));
            let rest = nth(2, fr);
            if rest.is_none() {
                xa_vlu_widen_vn_eval(nth(3, fr), uvset, cons(vec![2, reverse(ndone), nth(4, fr)], rem))
            } else {
                xa_vlu_widen_vn_eval(head(rest), uvset, cons(vec![1, ndone, tail(rest), nth(3, fr), nth(4, fr)], rem))
            }
        } else if (kind == 2) {
            xa_vlu_widen_vn_cont(xa_gtyp_mk_fn(nth(1, fr), val, nth(2, fr)), uvset, rem)
        } else if (kind == 3) {
            xa_vlu_widen_vn_eval(nth(1, fr), uvset, cons(vec![4, val], rem))
        } else if (kind == 4) {
            xa_vlu_widen_vn_cont(vec!["u", nth(1, fr), val], uvset, rem)
        } else if (kind == 5) {
            let ndone = cons(val, nth(1, fr));
            let rest = nth(2, fr);
            let expl = nth(3, fr);
            if rest.is_none() {
                xa_vlu_widen_vn_cont(if al_truthy(&(expl)) {
                    vec!["values", reverse(ndone), true]
                } else {
                    vec!["values", reverse(ndone)]
                }, uvset, rem)
            } else {
                xa_vlu_widen_vn_eval(head(rest), uvset, cons(vec![5, ndone, tail(rest), expl], rem))
            }
        } else if (kind == 9) {
            let ndone = cons(val, nth(1, fr));
            let rest = nth(2, fr);
            let inf = nth(3, fr);
            if rest.is_none() {
                xa_vlu_widen_vn_cont(xa_gtyp_mk_or_k(reverse(ndone), inf), uvset, rem)
            } else {
                xa_vlu_widen_vn_eval(head(rest), uvset, cons(vec![9, ndone, tail(rest), inf], rem))
            }
        } else if (kind == 10) {
            xa_vlu_widen_vn_cont(if (nth(2, fr)).is_none() {
                (if (nth(1, fr) == "vec") { vec!["g", "vec", vec![val]] } else { nth(1, fr) })
            } else {
                xa_gtyp_mk_vn_k(nth(1, fr), val, nth(2, fr), nth(3, fr))
            }, uvset, rem)
        } else {
            xa_vlu_widen_vn_cont(xa_gtyp_mk_opt(val), uvset, rem)
        }
    }
}

/// Returns the list of non-negativity length facts established by the enclosing function's entry guards.
pub fn xa_vlu_facts(subst: Val) -> Val {
    if subst.is_none() {
        None
    } else {
        subst.get(" ?vlfacts")
    }
}

/// Adds `l` to `acc` only when it is a compound length whose non-negativity is not already syntactic.
pub fn xa_vlu_add_fact(l: Val, acc: Val) -> Val {
    if (al_truthy(&(xa_vlin_p(l))) && xa_vlin_nonneg_syn_p(l).is_none()) {
        cons(l, acc)
    } else {
        acc
    }
}

/// Collects guaranteed non-negativity facts from top-level non-nullable `"vn"` parameter types.
pub fn xa_vlu_param_facts(pts: Val, acc: Val) -> Val {
    if pts.is_none() {
        acc
    } else {
        let p = head(pts);
        xa_vlu_param_facts(tail(pts), (if al_truthy(&(xa_gtyp_vn_p(p))) { xa_vlu_add_fact(nth(3, p), acc) } else { acc }))
    }
}

/// Collects guaranteed non-negativity facts from a function's return type (guarded at entry).
pub fn xa_vlu_ret_facts(ret: Val, acc: Val) -> Val {
    if al_truthy(&(xa_gtyp_vn_p(ret))) {
        xa_vlu_add_fact(nth(3, ret), acc)
    } else if (pairp(ret) && (head(ret) == "?")) {
        xa_vlu_ret_facts(nth(1, ret), acc)
    } else if al_truthy(&(xa_gtyp_or_p(ret))) {
        xa_vlu_ret_or_facts(nth(1, ret), acc)
    } else {
        acc
    }
}

/// Collects guaranteed non-negativity facts from every `"vn"` member of a union return type.
pub fn xa_vlu_ret_or_facts(ms: Val, acc: Val) -> Val {
    if ms.is_none() {
        acc
    } else {
        xa_vlu_ret_or_facts(tail(ms), xa_vlu_ret_facts(head(ms), acc))
    }
}

/// Attaches the enclosing definition's entry-guarded length facts to `dyn` under `" ?vlfacts"`.
pub fn xa_vlu_with_facts(dyn_: Val, ptypes: Val, ret: Val) -> Val {
    let fs = xa_vlu_ret_facts(ret, xa_vlu_param_facts(ptypes, None));
    if fs.is_none() {
        dyn_
    } else {
        cons(xa_avl_put(" ?vlfacts", fs, head(dyn_)), tail(dyn_))
    }
}

/// Opens a new call-level length transaction on `dyn`, saving any outer transaction for restoration.
pub fn xa_vlu_tx_open(dyn_: Val) -> Val {
    let s0 = head(dyn_);
    let outer = (if s0.is_none() { None } else { s0.get(" ?vltx") });
    cons(xa_avl_put(" ?vltx", vec![None, None, outer, None], s0), tail(dyn_))
}

/// Restores the outer transaction slot after a transaction finishes or rolls back.
pub fn xa_vlu_tx_restore(subst: Val, outer: Val) -> Val {
    xa_avl_put(" ?vltx", outer, subst)
}

/// Records one length equation `(actual expected)` into the active transaction in `subst`.
pub fn xa_vlu_tx_add(l1: Val, l2: Val, subst: Val) -> Val {
    let tx = subst.get(" ?vltx");
    xa_avl_put(
        " ?vltx",
        vec![cons(vec![l1, l2], nth(0, tx)), nth(1, tx), nth(2, tx), nth(3, tx)],
        subst
    )
}

/// Marks every flexible variable inside length slot `l` as absorbed by a gradual argument.
pub fn xa_vlu_tx_absorb_len(l: Val, abs_2: Val) -> Val {
    if al_truthy(&(xa_vecn_len_var_p(l))) {
        xa_avl_put(xa_gtyp_uv_key(nth(1, l)), true, abs_2)
    } else if al_truthy(&(xa_vlin_p(l))) {
        xa_vlu_tx_absorb_terms(nth(2, l), abs_2)
    } else {
        abs_2
    }
}

/// Worker of `xa-vlu-tx-absorb-len` over `"lin"` terms.
pub fn xa_vlu_tx_absorb_terms(ts: Val, abs_2: Val) -> Val {
    if ts.is_none() {
        abs_2
    } else {
        xa_vlu_tx_absorb_terms(tail(ts), xa_vlu_tx_absorb_len(head(head(ts)), abs_2))
    }
}

/// Marks flexible length variables inside a single length slot `l` as absorbed when a tx is active.
pub fn xa_vlu_tx_absorb_slot(l: Val, subst: Val) -> Val {
    let tx = (if subst.is_none() { None } else { subst.get(" ?vltx") });
    if tx.is_none() {
        subst
    } else {
        let abs1 = xa_vlu_tx_absorb_len(xa_vlu_deref_len(l, subst), nth(1, tx));
        xa_avl_put(" ?vltx", vec![nth(0, tx), abs1, nth(2, tx), nth(3, tx)], subst)
    }
}

/// Marks every flexible length variable in `tk` as absorbed when a length transaction is active.
pub fn xa_vlu_tx_absorb_type(tk: Val, subst: Val) -> Val {
    let tx = (if subst.is_none() { None } else { subst.get(" ?vltx") });
    if tx.is_none() {
        subst
    } else {
        let abs1 = xa_vlu_tx_absorb_loop(vec![tk], subst, nth(1, tx), 0);
        xa_avl_put(" ?vltx", vec![nth(0, tx), abs1, nth(2, tx), nth(3, tx)], subst)
    }
}

/// Explicit-stack walker recording all `"vn"` length variables inside a skipped gradual parameter type.
pub fn xa_vlu_tx_absorb_loop(stk: Val, subst: Val, abs_2: Val, n: Val) -> Val {
    if (stk.is_none() || (n > 256)) {
        abs_2
    } else {
        let t0 = xa_gtyp_deref(head(stk), subst);
        let rem = tail(stk);
        let n1 = (n + 1);
        if (!pairp(t0)) {
            xa_vlu_tx_absorb_loop(rem, subst, abs_2, n1)
        } else if (head(t0) == "vn") {
            xa_vlu_tx_absorb_loop(cons(nth(2, t0), rem), subst, xa_vlu_tx_absorb_len(xa_vlu_deref_len(nth(3, t0), subst), abs_2), n1)
        } else if ((head(t0) == "g") || (head(t0) == "m")) {
            xa_vlu_tx_absorb_loop(xa_rev_prepend(nth(2, t0), rem), subst, abs_2, n1)
        } else if (head(t0) == "fn") {
            xa_vlu_tx_absorb_loop(cons(nth(2, t0), xa_rev_prepend(nth(1, t0), rem)), subst, abs_2, n1)
        } else if ((head(t0) == "or") || (head(t0) == "values")) {
            xa_vlu_tx_absorb_loop(xa_rev_prepend(nth(1, t0), rem), subst, abs_2, n1)
        } else if (head(t0) == "?") {
            xa_vlu_tx_absorb_loop(cons(nth(1, t0), rem), subst, abs_2, n1)
        } else if (head(t0) == "u") {
            xa_vlu_tx_absorb_loop(cons(nth(1, t0), cons(nth(2, t0), rem)), subst, abs_2, n1)
        } else {
            xa_vlu_tx_absorb_loop(rem, subst, abs_2, n1)
        }
    }
}

/// Exact integer division of signed `x` by positive `d > 0`, returning `nil` when `d` does not divide `x`.
pub fn xa_vlu_div_exact(x: Val, d: Val) -> Val {
    if (x == 0) {
        0
    } else if (x > 0) {
        let q = al_div(x, d);
        if ((q * d) == x) {
            q
        } else {
            None
        }
    } else {
        let ax = (0 - x);
        let q = al_div(ax, d);
        if ((q * d) == ax) {
            (0 - q)
        } else {
            None
        }
    }
}

/// Divides every coefficient in `ts` by positive `d > 0`, returning `(t . quotients)` or `nil`.
pub fn xa_vlu_div_terms(ts: Val, d: Val, acc: Val) -> Val {
    if ts.is_none() {
        cons(true, reverse(acc))
    } else {
        let it = head(ts);
        let q = xa_vlu_div_exact(tail(it), d);
        if q.is_none() {
            None
        } else {
            xa_vlu_div_terms(tail(ts), d, cons(cons(head(it), q), acc))
        }
    }
}

/// Partitions work-form terms into `(flex-terms . rigid-terms)`.
pub fn xa_vlu_split_flex(ts: Val, flex: Val, rest: Val) -> Val {
    if ts.is_none() {
        cons(reverse(flex), reverse(rest))
    } else {
        let it = head(ts);
        if al_truthy(&(xa_vecn_len_var_p(head(it)))) {
            xa_vlu_split_flex(tail(ts), cons(it, flex), rest)
        } else {
            xa_vlu_split_flex(tail(ts), flex, cons(it, rest))
        }
    }
}

/// Solves `a * u + (c0 + rest) = 0` for the single unbound flexible variable `u`, enforcing
/// exact divisibility, canonical bounds, and non-negativity under `facts`.
pub fn xa_vlu_solve_one_var(c0: Val, u: Val, a: Val, rest: Val, facts: Val) -> Val {
    let d = (if (a > 0) { a } else { (0 - a) });
    let rhs = xa_vlin_work_scale(vec![c0, rest], (if (a > 0) { -1 } else { 1 }));
    let qc = (if rhs.is_none() { None } else { xa_vlu_div_exact(head(rhs), d) });
    let qt = (if qc.is_none() { None } else { xa_vlu_div_terms(nth(1, rhs), d, None) });
    if rhs.is_none() {
        vec![sym("budget")]
    } else if (qc.is_none() || qt.is_none()) {
        vec![sym("mismatch")]
    } else {
        let sol = xa_vlin_work_slot(vec![qc, tail(qt)]);
        if sol.is_none() {
            vec![sym("budget")]
        } else if al_truthy(&(xa_vlin_nonneg_p(sol, facts))) {
            vec![sym("bind"), u, sol]
        } else {
            vec![sym("neg"), sol, u]
        }
    }
}

/// Runs one elimination pass over pending equations, binding every 1-variable equation found.
pub fn xa_vlu_solve_pass(eqs: Val, subst: Val, facts: Val, rem: Val, prog: Val) -> Val {
    if eqs.is_none() {
        vec![sym("pass"), subst, reverse(rem), prog]
    } else {
        let eq0 = head(eqs);
        let l1 = nth(0, eq0);
        let l2 = nth(1, eq0);
        let w1 = xa_vlu_subst_work(l1, subst);
        let w2 = xa_vlu_subst_work(l2, subst);
        let diff = if (al_truthy(&(w1)) && al_truthy(&(w2))) {
            xa_vlin_work_add(w1, xa_vlin_work_scale(w2, -1))
        } else {
            None
        };
        if diff.is_none() {
            vec![sym("budget"), l1, l2]
        } else {
            let sp = xa_vlu_split_flex(nth(1, diff), None, None);
            let fl = head(sp);
            let rg = tail(sp);
            let c0 = head(diff);
            if fl.is_none() {
                if ((c0 == 0) && rg.is_none()) {
                    xa_vlu_solve_pass(tail(eqs), subst, facts, rem, prog)
                } else {
                    let s1 = xa_vlin_work_slot(w1);
                    let s2 = xa_vlin_work_slot(w2);
                    vec![sym("mismatch"), (if s1.is_none() { l1 } else { s1 }), (if s2.is_none() { l2 } else { s2 })]
                }
            } else if tail(fl).is_none() {
                let u = head(head(fl));
                let a = tail(head(fl));
                let sr = xa_vlu_solve_one_var(c0, u, a, rg, facts);
                let tag = head(sr);
                if al_eq(tag, sym("bind")) {
                    xa_vlu_solve_pass(tail(eqs), xa_vecn_bind_len(nth(1, sr), nth(2, sr), subst), facts, rem, true)
                } else if al_eq(tag, sym("neg")) {
                    vec![sym("neg"), nth(1, sr), nth(2, sr)]
                } else {
                    let s1 = xa_vlin_work_slot(w1);
                    let s2 = xa_vlin_work_slot(w2);
                    vec![tag, (if s1.is_none() { l1 } else { s1 }), (if s2.is_none() { l2 } else { s2 })]
                }
            } else {
                xa_vlu_solve_pass(tail(eqs), subst, facts, cons(eq0, rem), prog)
            }
        }
    }
}

/// Repeats one-variable elimination to a fixed point, returning `(ok subst rem)` or an error tuple.
pub fn xa_vlu_solve_fix(eqs: Val, subst: Val, facts: Val) -> Val {
    let pr = xa_vlu_solve_pass(eqs, subst, facts, None, None);
    if (!(al_eq(head(pr), sym("pass")))) {
        pr
    } else {
        let s1 = nth(1, pr);
        let rem = nth(2, pr);
        let prog = nth(3, pr);
        if (rem.is_none() || prog.is_none()) {
            vec![sym("ok"), s1, rem]
        } else {
            xa_vlu_solve_fix(rem, s1, facts)
        }
    }
}

/// Tests whether any flexible variable in `fl` was touched by a gradual argument in `absorbed`.
pub fn xa_vlu_any_absorbed_p(fl: Val, absorbed: Val) -> Val {
    if (fl.is_none() || absorbed.is_none()) {
        None
    } else if (!((xa_sb_has_p(xa_gtyp_uv_key(nth(1, head(head(fl)))), absorbed)).is_none())) {
        true
    } else {
        xa_vlu_any_absorbed_p(tail(fl), absorbed)
    }
}

/// Checks remaining equations after fixed point: absorbs equations touching gradual arguments
/// and reports C4 for underdetermined equations among fully indexed arguments.
pub fn xa_vlu_chk_rem(rem: Val, subst: Val, absorbed: Val) -> Val {
    if rem.is_none() {
        vec![sym("ok")]
    } else {
        let eq0 = head(rem);
        let l1 = nth(0, eq0);
        let l2 = nth(1, eq0);
        let w1 = xa_vlu_subst_work(l1, subst);
        let w2 = xa_vlu_subst_work(l2, subst);
        let diff = if (al_truthy(&(w1)) && al_truthy(&(w2))) {
            xa_vlin_work_add(w1, xa_vlin_work_scale(w2, -1))
        } else {
            None
        };
        if diff.is_none() {
            vec![sym("budget"), l1, l2]
        } else {
            let fl = head(xa_vlu_split_flex(nth(1, diff), None, None));
            if al_truthy(&(xa_vlu_any_absorbed_p(fl, absorbed))) {
                xa_vlu_chk_rem(tail(rem), subst, absorbed)
            } else {
                vec![
                    sym("underdet"),
                    xa_vlin_work_slot(w1),
                    xa_vlin_work_slot(w2),
                    head(nth(0, fl)),
                    head(nth(1, fl))
                ]
            }
        }
    }
}

/// Tests whether any union member in `ms` contains a length-indexed `"vn"` vector.
pub fn xa_vlu_or_has_vn_p(ms: Val, subst: Val) -> Val {
    if ms.is_none() {
        None
    } else if al_truthy(&(xa_vlu_type_has_vn_p(head(ms), subst))) {
        true
    } else {
        xa_vlu_or_has_vn_p(tail(ms), subst)
    }
}

/// Merges all keys from absorbed-UV map `src` into `dst`.
pub fn xa_vlu_abs_merge(src: Val, dst: Val) -> Val {
    if src.is_none() {
        dst
    } else if dst.is_none() {
        src
    } else {
        xa_vlu_abs_merge_ks(map_keys(src), dst)
    }
}

/// Worker of `xa-vlu-abs-merge`.
pub fn xa_vlu_abs_merge_ks(ks: Val, dst: Val) -> Val {
    if ks.is_none() {
        dst
    } else {
        xa_vlu_abs_merge_ks(tail(ks), xa_avl_put(head(ks), true, dst))
    }
}

/// Strips probe substitutions from collected union branches, leaving `(eqs abs disjs t1 m)`.
pub fn xa_vlu_strip_branches(bs: Val, acc: Val) -> Val {
    if bs.is_none() {
        reverse(acc)
    } else {
        let b = head(bs);
        xa_vlu_strip_branches(tail(bs), cons(vec![nth(0, b), nth(1, b), nth(2, b), nth(4, b), nth(5, b)], acc))
    }
}

/// Probes every member of an expected union `(or ...)` under `" ?vlrec"` recording mode,
/// keeping only branches that unify and stay locally feasible against `outer-eqs`.
pub fn xa_vlu_or_some_probe(t1: Val, ms: Val, subst: Val, outer_eqs: Val, n: Val, acc: Val) -> Val {
    if ms.is_none() {
        reverse(acc)
    } else {
        let _c = xa_gtyp_size_chk(n, (4 * xa_gtyp_size_lim()));
        let m = head(ms);
        let sprobe = xa_avl_put(" ?vlrec", true, xa_avl_put(" ?vltx", vec![None, None, None, None], subst));
        let r = xa_gtyp_unify_loop_n(vec![cons(t1, m)], sprobe, n);
        if head(r).is_none() {
            xa_vlu_or_some_probe(t1, tail(ms), subst, outer_eqs, (n + 1), acc)
        } else {
            let bs = tail(r);
            let btx = bs.get(" ?vltx");
            let beqs = reverse(nth(0, btx));
            let check_eqs = xa_append_fast(outer_eqs, beqs);
            let sbase = xa_avl_put(" ?vlrec", None, xa_vlu_tx_restore(subst, None));
            let ok = (
                check_eqs.is_none() ||
                al_eq(head(xa_vlu_solve_fix(check_eqs, sbase, xa_vlu_facts(sbase))), sym("ok"))
            );
            xa_vlu_or_some_probe(t1, tail(ms), subst, outer_eqs, (n + 1), if al_truthy(&(ok)) {
                cons(vec![beqs, nth(1, btx), nth(3, btx), bs, t1, m], acc)
            } else {
                acc
            })
        }
    }
}

/// Handles `xa-gtyp-unify-or-some` inside an active length transaction: prunes infeasible
/// union members, commits unique surviving members inline, and defers 2+ feasible members as
/// a disjunction in `" ?vltx"` to be resolved by unit propagation and bounded search at commit.
pub fn xa_vlu_or_some(t1: Val, ms: Val, subst: Val, n: Val) -> Val {
    let tx = subst.get(" ?vltx");
    let outer_eqs = reverse(nth(0, tx));
    let prev_rec = subst.get(" ?vlrec");
    let bs = xa_vlu_or_some_probe(t1, ms, subst, outer_eqs, n, None);
    if bs.is_none() {
        cons(None, subst)
    } else if tail(bs).is_none() {
        let b = head(bs);
        let s1 = xa_avl_put(" ?vlrec", prev_rec, nth(3, b));
        let neqs = xa_rev_prepend(nth(0, b), nth(0, tx));
        let nabs = xa_vlu_abs_merge(nth(1, b), nth(1, tx));
        let ndisjs = xa_append_fast(nth(2, b), nth(3, tx));
        cons(true, xa_avl_put(" ?vltx", vec![neqs, nabs, nth(2, tx), ndisjs], s1))
    } else {
        let d = xa_vlu_strip_branches(bs, None);
        cons(
            true,
            xa_avl_put(" ?vltx", vec![nth(0, tx), nth(1, tx), nth(2, tx), cons(d, nth(3, tx))], subst)
        )
    }
}

/// Filters branches of one disjunction to those locally feasible under `(subst, rem, facts)`.
pub fn xa_vlu_filter_branches(bs: Val, subst: Val, rem: Val, facts: Val, acc: Val, last_err: Val) -> Val {
    if bs.is_none() {
        cons(reverse(acc), last_err)
    } else {
        let b = head(bs);
        let res = xa_vlu_solve_fix(xa_append_fast(rem, nth(0, b)), subst, facts);
        if al_eq(head(res), sym("ok")) {
            xa_vlu_filter_branches(tail(bs), subst, rem, facts, cons(b, acc), last_err)
        } else {
            xa_vlu_filter_branches(tail(bs), subst, rem, facts, acc, res)
        }
    }
}

/// Selects the disjunction with the fewest feasible branches (MRV + unit propagation: 0 prunes
/// immediately, 1 resolves deterministically without branching). Returns `(best-bs others err)`.
pub fn xa_vlu_pick_disj(disjs: Val, subst: Val, rem: Val, facts: Val, before: Val, best_c: Val, best_bs: Val, best_others: Val, last_err: Val) -> Val {
    if disjs.is_none() {
        vec![best_bs, best_others, last_err]
    } else {
        let d = head(disjs);
        let fr = xa_vlu_filter_branches(d, subst, rem, facts, None, last_err);
        let fbs = head(fr);
        let err1 = tail(fr);
        let cnt = xa_list_len(fbs);
        let others = xa_append_fast(reverse(before), tail(disjs));
        if (cnt == 0) {
            vec![None, others, err1]
        } else if ((best_c < 0) || (cnt < best_c)) {
            if (cnt == 1) {
                vec![fbs, others, err1]
            } else {
                xa_vlu_pick_disj(tail(disjs), subst, rem, facts, cons(d, before), cnt, fbs, others, err1)
            }
        } else {
            xa_vlu_pick_disj(tail(disjs), subst, rem, facts, cons(d, before), best_c, best_bs, best_others, err1)
        }
    }
}

/// Pushes candidate search states for each feasible branch onto `work` in source order.
pub fn xa_vlu_push_branch_states(rbs: Val, subst: Val, rem: Val, abs_2: Val, others: Val, replays: Val, work: Val) -> Val {
    if rbs.is_none() {
        work
    } else {
        let b = head(rbs);
        let st = vec![
            subst,
            xa_append_fast(rem, nth(0, b)),
            xa_vlu_abs_merge(nth(1, b), abs_2),
            xa_append_fast(nth(2, b), others),
            cons(cons(nth(3, b), nth(4, b)), replays)
        ];
        xa_vlu_push_branch_states(tail(rbs), subst, rem, abs_2, others, replays, cons(st, work))
    }
}

/// Replays value-type unification pairs for every chosen union branch after lengths commit.
pub fn xa_vlu_replay_pairs(replays: Val, subst: Val) -> Val {
    if replays.is_none() {
        cons(true, subst)
    } else {
        let pr = head(replays);
        let s0 = xa_avl_put(" ?vlrec", None, xa_vlu_tx_restore(subst, None));
        let r = xa_gtyp_unify_loop_n(vec![pr], s0, 0);
        if al_truthy(&(head(r))) {
            xa_vlu_replay_pairs(tail(replays), tail(r))
        } else {
            cons(None, vec![sym("replay"), head(pr), tail(pr)])
        }
    }
}

/// Explicit-stack bounded backtracking search with MRV unit propagation over deferred union
/// length disjunctions. Returns `(t . subst')` on the first consistent assignment or `(nil . err)`.
pub fn xa_vlu_search_disjs(work: Val, budget: Val, last_err: Val) -> Val {
    if work.is_none() {
        cons(None, (if last_err.is_none() { vec![sym("mismatch"), None, None] } else { last_err }))
    } else if (budget <= 0) {
        cons(None, vec![sym("budget"), None, None])
    } else {
        let st = head(work);
        let rest_work = tail(work);
        let subst = nth(0, st);
        let eqs = nth(1, st);
        let abs_2 = nth(2, st);
        let disjs = nth(3, st);
        let replays = nth(4, st);
        let facts = xa_vlu_facts(subst);
        let res = (if eqs.is_none() { vec![sym("ok"), subst, None] } else { xa_vlu_solve_fix(eqs, subst, facts) });
        if (!(al_eq(head(res), sym("ok")))) {
            xa_vlu_search_disjs(rest_work, (budget - 1), res)
        } else {
            let s1 = nth(1, res);
            let rem = nth(2, res);
            if disjs.is_none() {
                let cr = xa_vlu_chk_rem(rem, s1, abs_2);
                if (!(al_eq(head(cr), sym("ok")))) {
                    xa_vlu_search_disjs(rest_work, (budget - 1), cr)
                } else {
                    let rr = xa_vlu_replay_pairs(reverse(replays), s1);
                    if al_truthy(&(head(rr))) {
                        rr
                    } else {
                        xa_vlu_search_disjs(rest_work, (budget - 1), tail(rr))
                    }
                }
            } else {
                let pk = xa_vlu_pick_disj(disjs, s1, rem, facts, None, -1, None, None, last_err);
                if (nth(0, pk)).is_none() {
                    xa_vlu_search_disjs(rest_work, (budget - 1), nth(2, pk))
                } else {
                    xa_vlu_search_disjs(xa_vlu_push_branch_states(reverse(nth(0, pk)), s1, rem, abs_2, nth(1, pk), replays, rest_work), (budget - 1), nth(2, pk))
                }
            }
        }
    }
}

/// Non-raising commit of the active transaction on `dyn`: returns `(t . dyn')` on success or `(nil . err)`.
pub fn xa_vlu_tx_commit(dyn_: Val) -> Val {
    let s0 = head(dyn_);
    let tx = (if s0.is_none() { None } else { s0.get(" ?vltx") });
    if tx.is_none() {
        cons(true, dyn_)
    } else {
        let eqs = nth(0, tx);
        let abs_2 = nth(1, tx);
        let outer = nth(2, tx);
        let disjs = nth(3, tx);
        if (eqs.is_none() && disjs.is_none()) {
            cons(true, cons(xa_vlu_tx_restore(s0, outer), tail(dyn_)))
        } else if disjs.is_none() {
            let s1 = xa_vlu_tx_restore(s0, outer);
            let res = xa_vlu_solve_fix(reverse(eqs), s1, xa_vlu_facts(s1));
            if (!(al_eq(head(res), sym("ok")))) {
                cons(None, res)
            } else {
                let cr = xa_vlu_chk_rem(nth(2, res), nth(1, res), abs_2);
                if al_eq(head(cr), sym("ok")) {
                    cons(true, cons(nth(1, res), tail(dyn_)))
                } else {
                    cons(None, cr)
                }
            }
        } else {
            let s1 = xa_avl_put(" ?vlrec", None, xa_vlu_tx_restore(s0, None));
            let sr = xa_vlu_search_disjs(vec![vec![s1, reverse(eqs), abs_2, reverse(disjs), None]], 256, None);
            if al_truthy(&(head(sr))) {
                cons(true, cons(xa_vlu_tx_restore(tail(sr), outer), tail(dyn_)))
            } else {
                cons(None, tail(sr))
            }
        }
    }
}

/// Feasibility check for a single union alternative trial: rejects provably inconsistent,
/// non-divisible, or negative trials while allowing still-underdetermined multi-variable equations.
pub fn xa_vlu_tx_trial_ok_p(subst: Val) -> Val {
    let tx = (if subst.is_none() { None } else { subst.get(" ?vltx") });
    if (tx.is_none() || (nth(0, tx)).is_none()) {
        true
    } else {
        let s1 = xa_vlu_tx_restore(subst, None);
        let res = xa_vlu_solve_fix(reverse(nth(0, tx)), s1, xa_vlu_facts(s1));
        al_eq(head(res), sym("ok"))
    }
}

/// Raises the exact Wave-T21 C4, C5, C6, or C7 diagnostic for a failed length transaction.
pub fn xa_vlu_tx_raise(err: Val, subst: Val) -> Val {
    let tag = head(err);
    let names = (if subst.is_none() { None } else { subst.get(" ?vlnames") });
    if al_eq(tag, sym("underdet")) {
        let a1 = nth(1, err);
        let a2 = nth(2, err);
        let s1 = xa_vlu_fmt_slot((if al_truthy(&(xa_vlin_p(a2))) { a2 } else { a1 }), names);
        let s2 = xa_vlu_fmt_slot((if al_truthy(&(xa_vlin_p(a2))) { a1 } else { a2 }), names);
        let u1 = xa_vlu_uv_disp_name(nth(3, err), names);
        let u2 = xa_vlu_uv_disp_name(nth(4, err), names);
        panic!("{}", concat("Type error: underdetermined length: cannot solve ", concat(s1, concat(" = ", concat(s2, concat(" for both ", concat(u1, concat(" and ", concat(u2, "; give one argument a known length")))))))));
    } else if al_eq(tag, sym("neg")) {
        panic!("{}", concat("Type error: length ", concat(xa_vlu_fmt_slot(nth(1, err), names), concat(" inferred for ", concat(xa_vlu_uv_disp_name(nth(2, err), names), " may be negative")))));
    } else if al_eq(tag, sym("budget")) {
        panic!("{}", concat("Type error: length ", concat(xa_vlu_fmt_slot((if al_truthy(&(xa_vlin_p(nth(2, err)))) { nth(2, err) } else { nth(1, err) }), names), " exceeds the length budget")));
    } else if al_eq(tag, sym("replay")) {
        panic!("{}", concat("Type error: argument expected ", concat(xa_gtyp_fmt_eval(nth(2, err), subst, None), concat(", got ", xa_gtyp_fmt_eval(nth(1, err), subst, None)))));
    } else {
        panic!("{}", concat("Type error: length mismatch: ", concat(xa_vlu_fmt_slot(nth(2, err), names), concat(" vs ", xa_vlu_fmt_slot(nth(1, err), names)))));
    }
}

/// Commits the active transaction on `dyn` or raises the exact C4/C5/C6/C7 diagnostic.
pub fn xa_vlu_tx_commit_or_raise(dyn_: Val) -> Val {
    let r = xa_vlu_tx_commit(dyn_);
    if al_truthy(&(head(r))) {
        tail(r)
    } else {
        xa_vlu_tx_raise(tail(r), head(dyn_))
    }
}

/// Runs `xa-gtyp-chk-arg-pairs` with `tmap` display names installed for length diagnostics.
pub fn xa_vlu_chk_arg_pairs_tmap(hn: Val, args: Val, exps: Val, tmap: Val, state: Val, dyn_: Val) -> Val {
    if tmap.is_none() {
        xa_gtyp_chk_arg_pairs(hn, args, exps, state, dyn_)
    } else {
        let s0 = head(dyn_);
        let prev = (if s0.is_none() { None } else { s0.get(" ?vlnames") });
        let dyn1 = cons(xa_vlu_note_tmap_names(tmap, s0), tail(dyn_));
        let dyn2 = xa_gtyp_chk_arg_pairs(hn, args, exps, state, dyn1);
        cons(xa_avl_put(" ?vlnames", prev, head(dyn2)), tail(dyn2))
    }
}

/// Replaces unknown-tail parameter slots carrying `"vn"` (without definite effect claims) with `nil`
/// so gradual absorption handles them cleanly instead of flagging C4 on partial prefix arguments.
pub fn xa_vlu_apply_unk_tail(ps: Val, npre: Val, subst: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        let p = head(ps);
        xa_vlu_apply_unk_tail(tail(ps), (npre - 1), subst, cons(
            if ((npre <= 0) &&
                    al_truthy(&(xa_vlu_type_has_vn_p(p, subst))) &&
                    (xa_gtyp_eff_cast_bad_p(p, subst)).is_none()) {
                None
            } else {
                p
            },
            acc
        ))
    }
}

/// Handles `(apply fn ...)` when `ft0` mentions a length-indexed vector: reconstructs exact args
/// when possible and widens unresolved lengths when the spread tail is unknown.
pub fn xa_vlu_apply_vn(hn: Val, ft0: Val, args_orig: Val, arg_vals: Val, env: Val, state: Val, dyn_: Val) -> Val {
    let rem_orig = (if pairp(args_orig) { tail(args_orig) } else { None });
    let ap = xa_gtyp_apply_args(ft0, tail(arg_vals), rem_orig, env, state, dyn_);
    if al_truthy(&(nth(3, ap))) {
        xa_gtyp_call_fn_type(hn, ft0, nth(0, ap), nth(1, ap), env, state, nth(2, ap))
    } else {
        let dyn1 = xa_gtyp_chk_apply_claims(hn, tail(arg_vals), rem_orig, nth(1, ft0), env, state, nth(2, ap));
        let npre = (if pairp(tail(arg_vals)) { (xa_list_len(tail(arg_vals)) - 1) } else { 0 });
        let av = xa_vlu_apply_unk_tail(nth(0, ap), npre, head(dyn1), None);
        let r = xa_gtyp_call_fn_type(hn, ft0, av, nth(1, ap), env, state, dyn1);
        cons(xa_vlu_widen_call_ret(head(r), vec![ft0]), tail(r))
    }
}

/// Verifies that `raw-hn` resolves to its builtin identity (not shadowed locally, in module defs,
/// or by an imported function signature).
pub fn xa_vlu_unshadowed_bi_p(raw_hn: Val, env: Val, state: Val) -> Val {
    al_or(
        xa_bi_alias_p(raw_hn),
        || (
            (xa_avl_get(raw_hn, head(env))).is_none() &&
            (
                (xa_sb_has_p(raw_hn, state[1])).is_none() &&
                ((xa_gtyp_raw_signature(raw_hn, state)).is_none() && (xa_sb_has_p(raw_hn, state[2])).is_none())
            )
        )
    )
}

/// Maps a vector-length builtin name to the vector family it measures (`'any` for polymorphic `len`).
pub fn xa_vlu_len_bi_kind(bn: Val) -> Val {
    if (bn == "len") {
        sym("any")
    } else if (bn == "vec-len") {
        "vec"
    } else if (bn == "f64-vec-len") {
        "f64-vec"
    } else if (bn == "i64-vec-len") {
        "i64-vec"
    } else if (bn == "f32-vec-len") {
        "f32-vec"
    } else if (bn == "i32-vec-len") {
        "i32-vec"
    } else if (bn == "u8-vec-len") {
        "u8-vec"
    } else {
        None
    }
}

/// Looks up the indexed length slot of a variable symbol `vsym` when `lk` matches its vector family.
pub fn xa_vlu_var_vec_len(vsym: Val, lk: Val, env: Val, subst: Val) -> Val {
    if (symbolp(vsym).is_none() || vsym.is_none()) {
        None
    } else {
        let bh = xa_avl_get(vsym.to_string(), head(env));
        if bh.is_none() {
            None
        } else {
            let tv = xa_gtyp_deref(tail(bh), subst);
            if (al_truthy(&(xa_gtyp_vn_p(tv))) && (al_eq(lk, sym("any")) || (lk == nth(1, tv)))) {
                xa_vlu_subst_work(nth(3, tv), subst)
            } else if (pairp(tv) &&
                (head(tv) == "g") &&
                (nth(1, tv) == "vec") &&
                (al_eq(lk, sym("any")) || (lk == "vec")) &&
                (!xa_gtyp_vec_lit_len(tv).is_none())) {
                vec![xa_gtyp_vec_lit_len(tv), None]
            } else if (pairp(tv) &&
                (head(tv) == "g") &&
                (nth(1, tv) == "tuple") &&
                (al_eq(lk, sym("any")) || (lk == "vec"))) {
                vec![xa_list_len(nth(2, tv)), None]
            } else {
                None
            }
        }
    }
}

/// Reads a pure `i64` expression as a bounded canonical length slot, or `nil` if unanalyzable.
pub fn xa_vlu_len_expr(expr: Val, env: Val, state: Val, subst: Val) -> Val {
    xa_vlin_work_slot(xa_vlu_le_eval(expr, env, state, subst, 1, 0, None))
}

/// Explicit-stack evaluator for `xa-vlu-len-expr` (bounded at depth <= 8, nodes <= 32).
pub fn xa_vlu_le_eval(expr: Val, env: Val, state: Val, subst: Val, depth: Val, nodes: Val, kstk: Val) -> Val {
    if ((depth > 8) || (nodes >= 32)) {
        None
    } else {
        let n1 = (nodes + 1);
        if al_truthy(&(xa_vecn_int_lit_p(expr))) {
            if al_truthy(&(xa_vlin_in_bound_p(expr, 1048576))) {
                xa_vlu_le_cont(vec![expr, None], env, state, subst, depth, n1, kstk)
            } else {
                None
            }
        } else if (symbolp(expr) && (!expr.is_none())) {
            let nm = expr.to_string();
            let mset = state[4];
            let lh = if al_truthy(&(xa_sb_has_p(nm, mset))) {
                None
            } else {
                xa_avl_get(concat(" ?le:", nm), tail(env))
            };
            if ((!lh.is_none()) && (!tail(lh).is_none())) {
                xa_vlu_le_cont(xa_vlu_subst_work(tail(lh), subst), env, state, subst, depth, n1, kstk)
            } else {
                None
            }
        } else if (pairp(expr) && symbolp(head(expr)) && al_truthy(&(xa_proper_list_p(expr)))) {
            let raw_hn = string_downcase(head(expr).to_string());
            let args = tail(expr);
            let argc = xa_list_len(args);
            if (xa_vlu_unshadowed_bi_p(raw_hn, env, state)).is_none() {
                None
            } else {
                let bn = xa_bi_name(raw_hn);
                let lk = (if (argc == 1) { xa_vlu_len_bi_kind(bn) } else { None });
                if (!lk.is_none()) {
                    let w = xa_vlu_var_vec_len(head(args), lk, env, subst);
                    if w.is_none() {
                        None
                    } else {
                        xa_vlu_le_cont(w, env, state, subst, depth, n1, kstk)
                    }
                } else if ((bn == "+") && (argc >= 2) && (argc <= 8)) {
                    xa_vlu_le_eval(head(args), env, state, subst, (depth + 1), n1, cons(vec![sym("add"), vec![0, None], tail(args), depth], kstk))
                } else if ((bn == "-") && (argc == 2)) {
                    xa_vlu_le_eval(head(args), env, state, subst, (depth + 1), n1, cons(vec![sym("sub1"), nth(1, args), depth], kstk))
                } else if ((bn == "*") && (argc == 2)) {
                    if (al_truthy(&(xa_vecn_int_lit_p(head(args)))) && (head(args) >= 0) && (head(args) <= 1048576)) {
                        xa_vlu_le_eval(nth(1, args), env, state, subst, (depth + 1), n1, cons(vec![sym("mul"), head(args), depth], kstk))
                    } else if (al_truthy(&(xa_vecn_int_lit_p(nth(1, args)))) &&
                        (nth(1, args) >= 0) &&
                        (nth(1, args) <= 1048576)) {
                        xa_vlu_le_eval(head(args), env, state, subst, (depth + 1), n1, cons(vec![sym("mul"), nth(1, args), depth], kstk))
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
}

/// Continuation step of `xa-vlu-le-eval` combining `+`, `-`, and literal `*` work forms.
pub fn xa_vlu_le_cont(w: Val, env: Val, state: Val, subst: Val, depth: Val, nodes: Val, kstk: Val) -> Val {
    if w.is_none() {
        None
    } else if kstk.is_none() {
        w
    } else {
        let fr = head(kstk);
        let rem = tail(kstk);
        let kind = head(fr);
        if al_eq(kind, sym("add")) {
            let acc1 = xa_vlin_work_add(nth(1, fr), w);
            let todo = nth(2, fr);
            if acc1.is_none() {
                None
            } else if todo.is_none() {
                xa_vlu_le_cont(acc1, env, state, subst, nth(3, fr), nodes, rem)
            } else {
                xa_vlu_le_eval(head(todo), env, state, subst, (nth(3, fr) + 1), nodes, cons(vec![sym("add"), acc1, tail(todo), nth(3, fr)], rem))
            }
        } else if al_eq(kind, sym("sub1")) {
            xa_vlu_le_eval(nth(1, fr), env, state, subst, (nth(2, fr) + 1), nodes, cons(vec![sym("sub2"), w, nth(2, fr)], rem))
        } else if al_eq(kind, sym("sub2")) {
            xa_vlu_le_cont(xa_vlin_work_add(nth(1, fr), xa_vlin_work_scale(w, -1)), env, state, subst, nth(2, fr), nodes, rem)
        } else {
            xa_vlu_le_cont(xa_vlin_work_scale(w, nth(1, fr)), env, state, subst, nth(2, fr), nodes, rem)
        }
    }
}

/// Records `vn`'s length-expression value in `env` when `vn` is never assigned via `setq`.
pub fn xa_vlu_env_bind_len(vn: Val, rhs: Val, evalenv: Val, mset: Val, state: Val, subst: Val, env: Val) -> Val {
    if (!((xa_sb_has_p(vn, mset)).is_none())) {
        env
    } else {
        let l = xa_vlu_len_expr(rhs, evalenv, state, subst);
        if l.is_none() {
            env
        } else {
            cons(head(env), map_put(tail(env), concat(" ?le:", vn), l))
        }
    }
}

/// Recognizes the six Wave-T21 length-aware vector builtins at their exact arities.
pub fn xa_vlu_bi_p(hn: Val, argc: Val) -> Val {
    if ((argc == 2) && al_truthy(&(xa_str_in(hn, "vec-append", "vec-push", "vec-take", "vec-drop")))) {
        true
    } else if ((argc == 3) && (hn == "vec-sub")) {
        true
    } else if ((argc == 1) && (hn == "vec-tail")) {
        true
    } else {
        None
    }
}

/// Checks whether a closed-union member list consists solely of one vector family, returning `(fam elem nil nil)`.
pub fn xa_vlu_or_vec_info(ms: Val, subst: Val, fam: Val, elem: Val) -> Val {
    if ms.is_none() {
        if fam.is_none() {
            sym("bad")
        } else {
            vec![fam, elem, None, None]
        }
    } else {
        let mi = xa_vlu_vec_info(xa_gtyp_deref(head(ms), subst), subst);
        if (!pairp(mi)) {
            sym("bad")
        } else if fam.is_none() {
            xa_vlu_or_vec_info(tail(ms), subst, nth(0, mi), nth(1, mi))
        } else if (!(fam == nth(0, mi))) {
            sym("bad")
        } else {
            let e1 = (if (elem == nth(1, mi)) { elem } else { (if ((!elem.is_none()) &&
                (!((nth(1, mi)).is_none())) &&
                (al_truthy(&(xa_gtyp_subst_strict_p(subst))) ||
                    al_truthy(&(xa_gtyp_any_typed_pid_p(vec![elem, nth(1, mi)], subst))) ||
                    al_truthy(&(xa_gtyp_type_has_eff_p(vec![elem, nth(1, mi)]))) ||
                    al_truthy(&(xa_gtyp_any_neg_p(vec![elem, nth(1, mi)], subst))))) { xa_gtyp_mk_or(xa_gtyp_resolve_list(vec![elem, nth(1, mi)], subst, None)) } else { None }) });
            xa_vlu_or_vec_info(tail(ms), subst, fam, e1)
        }
    }
}

/// Classifies a dereferenced operand for the six vector builtins into `(list fam elem len empty-p)`,
/// `'unk` (gradual/open UV), `'err` (bottom), or `'bad` (provably non-vector).
pub fn xa_vlu_vec_info(t0: Val, subst: Val) -> Val {
    if t0.is_none() {
        sym("unk")
    } else if (t0 == "__err__") {
        sym("err")
    } else if (pairp(t0) && (head(t0) == "uv")) {
        sym("unk")
    } else if al_truthy(&(xa_gtyp_vn_p(t0))) {
        let vl = xa_vlu_deref_len(nth(3, t0), subst);
        vec![nth(1, t0), nth(2, t0), vl, ((nth(1, t0) == "vec") && ((nth(2, t0)).is_none() && (vl == 0)))]
    } else if (t0 == "vec") {
        vec!["vec", None, None, None]
    } else if al_truthy(&(xa_vecn_packed_kind_p(t0))) {
        vec![t0, xa_vecn_packed_elem(t0), None, None]
    } else if (pairp(t0) && (head(t0) == "g") && (nth(1, t0) == "vec") && (xa_list_len(nth(2, t0)) == 1)) {
        let ll = xa_gtyp_vec_lit_len(t0);
        vec!["vec", head(nth(2, t0)), ll, al_eq(xa_nth_safe(3, t0), sym("empty"))]
    } else if (pairp(t0) && (head(t0) == "h") && (nth(1, t0) == "vec")) {
        let ls = xa_nth_safe(2, t0);
        vec![
            "vec",
            (if pairp(ls) { xa_vlu_tuple_elem(ls, subst) } else { None }),
            (if pairp(ls) { xa_list_len(ls) } else { None }),
            None
        ]
    } else if (pairp(t0) && (head(t0) == "g") && (nth(1, t0) == "tuple")) {
        let es = nth(2, t0);
        vec!["vec", xa_vlu_tuple_elem(es, subst), xa_list_len(es), es.is_none()]
    } else if (pairp(t0) && (head(t0) == "tp") && (xa_gtyp_tp_ref_kind(t0) == "vec")) {
        vec!["vec", None, None, None]
    } else if al_truthy(&(xa_gtyp_or_p(t0))) {
        xa_vlu_or_vec_info(nth(1, t0), subst, None, None)
    } else {
        sym("bad")
    }
}

/// Common element type of a tuple or heterogeneous vector when all slots agree nominally, closing to `(or ...)`
/// under `--strict-types` or when slots carry typed pids/effects/negative obligations, else `nil`.
pub fn xa_vlu_tuple_elem(es: Val, subst: Val) -> Val {
    if es.is_none() {
        None
    } else {
        let same = xa_vlu_tuple_elem_loop(tail(es), xa_gtyp_deref(head(es), subst), subst);
        if (!same.is_none()) {
            same
        } else if (al_truthy(&(xa_gtyp_subst_strict_p(subst))) ||
            al_truthy(&(xa_gtyp_any_typed_pid_p(es, subst))) ||
            al_truthy(&(xa_gtyp_type_has_eff_p(es))) ||
            al_truthy(&(xa_gtyp_any_neg_p(es, subst)))) {
            xa_gtyp_mk_or(xa_gtyp_resolve_list(es, subst, None))
        } else {
            None
        }
    }
}

/// Worker of `xa-vlu-tuple-elem`.
pub fn xa_vlu_tuple_elem_loop(es: Val, e0: Val, subst: Val) -> Val {
    if es.is_none() {
        e0
    } else if (xa_gtyp_deref(head(es), subst) == e0) {
        xa_vlu_tuple_elem_loop(tail(es), e0, subst)
    } else {
        None
    }
}

/// Builds a length-indexed vector type when `len` is valid and non-negativity is entailed, else unindexed.
pub fn xa_vlu_mk_vec_res(fam: Val, elem: Val, len_2: Val, facts: Val) -> Val {
    if ((!len_2.is_none()) && al_truthy(&(xa_vlin_nonneg_p(len_2, facts)))) {
        xa_gtyp_mk_vn_k(fam, elem, len_2, sym("inf"))
    } else if (!(fam == "vec")) {
        fam
    } else if elem.is_none() {
        "vec"
    } else {
        vec!["g", "vec", vec![elem]]
    }
}

/// Unifies two `"vec"` element types nominally and invariantly for `vec-append`, returning `(elem . dyn')`.
pub fn xa_vlu_elem_unify_nom(e1: Val, e2: Val, empty1: Val, empty2: Val, state: Val, dyn_: Val) -> Val {
    let d1 = xa_gtyp_deref(e1, head(dyn_));
    let d2 = xa_gtyp_deref(e2, head(dyn_));
    if (al_truthy(&(empty1)) && d1.is_none()) {
        cons(d2, dyn_)
    } else if (al_truthy(&(empty2)) && d2.is_none()) {
        cons(d1, dyn_)
    } else if (d1.is_none() && d2.is_none()) {
        cons(None, dyn_)
    } else if d1.is_none() {
        if al_truthy(&(xa_gtyp_eff_claim_neg_p(d2, head(dyn_)))) {
            panic!("{}", concat("Type error in ", concat(state[0], ": argument to vec-append cannot erase effect obligation")));
        } else {
            cons(None, dyn_)
        }
    } else if d2.is_none() {
        if al_truthy(&(xa_gtyp_eff_claim_neg_p(d1, head(dyn_)))) {
            panic!("{}", concat("Type error in ", concat(state[0], ": argument to vec-append cannot erase effect obligation")));
        } else {
            cons(None, dyn_)
        }
    } else {
        let u1 = xa_gtyp_unify_one(d1, d2, dyn_);
        if head(u1).is_none() {
            panic!("{}", concat("Type error in ", concat(state[0], concat(": argument to vec-append element type mismatch: ", concat(xa_gtyp_fmt_eval(d1, head(dyn_), None), concat(" vs ", xa_gtyp_fmt_eval(d2, head(dyn_), None)))))));
        } else {
            let dyn1 = tail(u1);
            let u2 = xa_gtyp_unify_one(d2, d1, dyn1);
            if (al_truthy(&(head(u2))) &&
                al_truthy(&(xa_gtyp_inv_eq_loop(vec![cons(d1, d2)], head(tail(u2)))))) {
                let dyn2 = tail(u2);
                cons(xa_gtyp_resolve_eval(xa_gtyp_bot_keep(d1, d2, head(dyn2)), head(dyn2), None), dyn2)
            } else {
                panic!("{}", concat("Type error in ", concat(state[0], concat(": argument to vec-append element type mismatch: ", concat(xa_gtyp_fmt_eval(d1, head(dyn_), None), concat(" vs ", xa_gtyp_fmt_eval(d2, head(dyn_), None)))))));
            }
        }
    }
}

/// Types `(vec-append a b)` across all six vector families with nominal invariant element unification.
pub fn xa_vlu_eval_append(arg_vals: Val, state: Val, dyn_: Val) -> Val {
    let subst = head(dyn_);
    let d1 = xa_gtyp_deref(nth(0, arg_vals), subst);
    let d2 = xa_gtyp_deref(nth(1, arg_vals), subst);
    let i1 = xa_vlu_vec_info(d1, subst);
    let i2 = xa_vlu_vec_info(d2, subst);
    if al_eq(i1, sym("bad")) {
        panic!("{}", concat("Type error in ", concat(state[0], concat(": argument to vec-append expected vector, got ", xa_gtyp_fmt_eval(d1, subst, None)))));
    } else if al_eq(i2, sym("bad")) {
        panic!("{}", concat("Type error in ", concat(state[0], concat(": argument to vec-append expected vector, got ", xa_gtyp_fmt_eval(d2, subst, None)))));
    } else if ((!pairp(i1)) && (!pairp(i2))) {
        cons((if (al_eq(i1, sym("err")) || al_eq(i2, sym("err"))) { "__err__" } else { None }), dyn_)
    } else if (!pairp(i1)) {
        let f2 = nth(0, i2);
        if ((f2 == "vec") && al_truthy(&(xa_gtyp_eff_claim_neg_p(nth(1, i2), subst)))) {
            panic!("{}", concat("Type error in ", concat(state[0], ": argument to vec-append cannot erase effect obligation")));
        } else {
            cons((if (f2 == "vec") { "vec" } else { f2 }), dyn_)
        }
    } else if (!pairp(i2)) {
        let f1 = nth(0, i1);
        if ((f1 == "vec") && al_truthy(&(xa_gtyp_eff_claim_neg_p(nth(1, i1), subst)))) {
            panic!("{}", concat("Type error in ", concat(state[0], ": argument to vec-append cannot erase effect obligation")));
        } else {
            cons((if (f1 == "vec") { "vec" } else { f1 }), dyn_)
        }
    } else if (!(nth(0, i1) == nth(0, i2))) {
        panic!("{}", concat("Type error in ", concat(state[0], concat(": argument to vec-append expected ", concat(nth(0, i1), concat(", got ", xa_gtyp_fmt_eval(d2, subst, None)))))));
    } else {
        let fam = nth(0, i1);
        let er = if (fam == "vec") {
            xa_vlu_elem_unify_nom(nth(1, i1), nth(1, i2), nth(3, i1), nth(3, i2), state, dyn_)
        } else {
            cons(nth(1, i1), dyn_)
        };
        let dyn1 = tail(er);
        let l1 = nth(2, i1);
        let l2 = nth(2, i2);
        let lsum = (if ((!l1.is_none()) && (!l2.is_none())) { xa_vlin_add(l1, l2) } else { None });
        cons(xa_vlu_mk_vec_res(fam, head(er), lsum, xa_vlu_facts(head(dyn1))), dyn1)
    }
}

/// Types `(vec-push v x)` across all six vector families, returning `(fam (+ L 1))` when `v` is indexed.
pub fn xa_vlu_eval_push(args_orig: Val, arg_vals: Val, state: Val, dyn_: Val) -> Val {
    let subst = head(dyn_);
    let d0 = xa_gtyp_deref(nth(0, arg_vals), subst);
    let tx = nth(1, arg_vals);
    let info = xa_vlu_vec_info(d0, subst);
    if al_eq(info, sym("bad")) {
        panic!("{}", concat("Type error in ", concat(state[0], concat(": argument to vec-push expected vector, got ", xa_gtyp_fmt_eval(d0, subst, None)))));
    } else if (!pairp(info)) {
        let _sl = xa_gtyp_chk_strict_lam_args(args_orig, None, state, dyn_);
        cons((if al_eq(info, sym("err")) { "__err__" } else { None }), dyn_)
    } else {
        let fam = nth(0, info);
        let elem = nth(1, info);
        let len0 = nth(2, info);
        let empty0 = nth(3, info);
        let _sl = xa_gtyp_chk_strict_lam_args(
            args_orig,
            (if ((fam == "vec") && (!elem.is_none())) { vec![None, elem] } else { None }),
            state,
            dyn_
        );
        let er = xa_vlu_push_chk_elem(fam, elem, empty0, tx, state, dyn_);
        let dyn1 = tail(er);
        let l1 = (if len0.is_none() { None } else { xa_vlin_add(len0, 1) });
        cons(xa_vlu_mk_vec_res(fam, head(er), l1, xa_vlu_facts(head(dyn1))), dyn1)
    }
}

/// Checks the pushed element `tx` against `fam`/`elem`, returning `(result-elem . dyn')`.
pub fn xa_vlu_push_chk_elem(fam: Val, elem: Val, empty0: Val, tx: Val, state: Val, dyn_: Val) -> Val {
    let dt = xa_gtyp_deref(tx, head(dyn_));
    if ((fam == "f64-vec") || (fam == "f32-vec")) {
        let ur = xa_gtyp_compat_one(tx, "num", dyn_);
        if al_truthy(&(head(ur))) {
            cons("f64", tail(ur))
        } else {
            panic!("{}", concat("Type error in ", concat(state[0], concat(": argument to vec-push expected num, got ", xa_gtyp_fmt_eval(tx, head(dyn_), None)))));
        }
    } else if (!(fam == "vec")) {
        let ur = xa_gtyp_compat_one(tx, "i64", dyn_);
        if al_truthy(&(head(ur))) {
            cons("i64", tail(ur))
        } else {
            panic!("{}", concat("Type error in ", concat(state[0], concat(": argument to vec-push expected i64, got ", xa_gtyp_fmt_eval(tx, head(dyn_), None)))));
        }
    } else if (al_truthy(&(empty0)) && (xa_gtyp_deref(elem, head(dyn_))).is_none()) {
        cons((if (dt == "__err__") { None } else { dt }), dyn_)
    } else if (xa_gtyp_deref(elem, head(dyn_))).is_none() {
        if al_truthy(&(xa_gtyp_eff_claim_neg_p(tx, head(dyn_)))) {
            panic!("{}", concat("Type error in ", concat(state[0], ": argument to vec-push cannot erase effect obligation")));
        } else {
            cons(None, dyn_)
        }
    } else {
        let exp = xa_gtyp_bot_exp(tx, elem, head(dyn_));
        let ur = xa_gtyp_compat_one(tx, exp, dyn_);
        if al_truthy(&(head(ur))) {
            let dyn1 = tail(ur);
            cons(xa_gtyp_resolve_eval(xa_gtyp_bot_keep(tx, elem, head(dyn1)), head(dyn1), None), dyn1)
        } else {
            panic!("{}", concat("Type error in ", concat(state[0], concat(": argument to vec-push expected ", concat(xa_gtyp_fmt_eval(elem, head(dyn_), None), concat(", got ", xa_gtyp_fmt_eval(tx, head(dyn_), None)))))));
        }
    }
}

/// Verifies an index argument of `vec-sub`/`vec-take`/`vec-drop` fits `i64`.
pub fn xa_vlu_chk_idx_arg(hn: Val, ta: Val, state: Val, dyn_: Val) -> Val {
    let ur = xa_gtyp_compat_one(ta, "i64", dyn_);
    if al_truthy(&(head(ur))) {
        tail(ur)
    } else {
        panic!("{}", concat("Type error in ", concat(state[0], concat(": argument to ", concat(hn, concat(" expected i64, got ", xa_gtyp_fmt_eval(ta, head(dyn_), None)))))));
    }
}

/// Types `vec-sub`, `vec-take`, `vec-drop`, and `vec-tail`, returning an indexed slice length only
/// when `0 <= lo`, `lo <= hi`, and `hi <= L` are all entailed under body facts.
pub fn xa_vlu_eval_slice(hn: Val, argc: Val, args_orig: Val, arg_vals: Val, env: Val, state: Val, dyn_: Val) -> Val {
    let subst = head(dyn_);
    let d0 = xa_gtyp_deref(nth(0, arg_vals), subst);
    let info = xa_vlu_vec_info(d0, subst);
    if al_eq(info, sym("bad")) {
        panic!("{}", concat("Type error in ", concat(state[0], concat(": argument to ", concat(hn, concat(" expected vector, got ", xa_gtyp_fmt_eval(d0, subst, None)))))));
    } else {
        let dyn1 = (if (hn == "vec-sub") { xa_vlu_chk_idx_arg(hn, nth(2, arg_vals), state, xa_vlu_chk_idx_arg(hn, nth(1, arg_vals), state, dyn_)) } else { (if ((hn == "vec-take") || (hn == "vec-drop")) { xa_vlu_chk_idx_arg(hn, nth(1, arg_vals), state, dyn_) } else { dyn_ }) });
        if (!pairp(info)) {
            cons((if al_eq(info, sym("err")) { "__err__" } else { None }), dyn1)
        } else {
            let fam = nth(0, info);
            let elem = nth(1, info);
            let vlen = nth(2, info);
            let s1 = head(dyn1);
            let facts = xa_vlu_facts(s1);
            let lo = (if (hn == "vec-sub") { xa_vlu_len_expr(nth(1, args_orig), env, state, s1) } else { (if (hn == "vec-take") { 0 } else { (if (hn == "vec-drop") { xa_vlu_len_expr(nth(1, args_orig), env, state, s1) } else { 1 }) }) });
            let hi = (if (hn == "vec-sub") { xa_vlu_len_expr(nth(2, args_orig), env, state, s1) } else { (if (hn == "vec-take") { xa_vlu_len_expr(nth(1, args_orig), env, state, s1) } else { vlen }) });
            let dres = if ((!vlen.is_none()) && (!lo.is_none()) && (!hi.is_none())) {
                xa_vlin_sub(hi, lo)
            } else {
                None
            };
            let dtop = (if dres.is_none() { None } else { xa_vlin_sub(vlen, hi) });
            let ok = if (!dres.is_none()) {
                if (!dtop.is_none()) {
                    if al_truthy(&(xa_vlin_nonneg_p(lo, facts))) {
                        (if al_truthy(&(xa_vlin_nonneg_p(dres, facts))) { xa_vlin_nonneg_p(dtop, facts) } else { None })
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            };
            cons(xa_vlu_mk_vec_res(fam, elem, (if al_truthy(&(ok)) { dres } else { None }), facts), dyn1)
        }
    }
}

/// Dispatches the six Wave-T21 length-aware vector builtins in the generic checker. A `vecp`-refined type parameter
/// operand (`("tp" a "vec")`, `xa-vlu-tp-operands`) holds elements nothing types here: one whose instance owes a
/// negative effect obligation is refused as an element read of it is (`xa-vlu-tp-neg-chk`), and under
/// `--strict-types` the result stays an opaque vector derived from the parameter, as `vec-set` keeps it, rather than a
/// bare `vec`.
pub fn xa_vlu_eval_bi(hn: Val, argc: Val, args_orig: Val, arg_vals: Val, env: Val, state: Val, dyn_: Val) -> Val {
    let tps = xa_vlu_tp_operands(hn, argc, arg_vals, head(dyn_));
    let _ng = xa_vlu_tp_neg_chk(hn, tps, state, dyn_);
    let res = (if ((hn == "vec-append") && (argc == 2)) { xa_vlu_eval_append(arg_vals, state, dyn_) } else { (if ((hn == "vec-push") && (argc == 2)) { xa_vlu_eval_push(args_orig, arg_vals, state, dyn_) } else { xa_vlu_eval_slice(hn, argc, args_orig, arg_vals, env, state, dyn_) }) });
    if (pairp(tps) && al_truthy(&(state[10])) && (!(head(res) == "__err__"))) {
        cons(xa_gtyp_tp_derived(head(tps), "#vx", "vec"), tail(res))
    } else {
        res
    }
}

/// The `vecp`-refined type parameter operands (`("tp" a "vec")`) of vector builtin `hn`: its receiver, and the second
/// vector of `vec-append`.
pub fn xa_vlu_tp_operands(hn: Val, argc: Val, arg_vals: Val, subst: Val) -> Val {
    let d0 = xa_gtyp_deref(nth(0, arg_vals), subst);
    let d1 = if ((hn == "vec-append") && (argc == 2)) {
        xa_gtyp_deref(nth(1, arg_vals), subst)
    } else {
        None
    };
    let r1 = (if al_truthy(&(xa_gtyp_vec_tp_p(d1))) { vec![d1] } else { None });
    if al_truthy(&(xa_gtyp_vec_tp_p(d0))) {
        cons(d0, r1)
    } else {
        r1
    }
}

/// Refuses vector builtin `hn` copying the elements of a type parameter operand of `tps` whose instance owes a negative
/// effect obligation (`xa-gtyp-vecref-neg-chk`); returns t otherwise.
pub fn xa_vlu_tp_neg_chk(hn: Val, tps: Val, state: Val, dyn_: Val) -> Val {
    if tps.is_none() {
        true
    } else {
        let _r = xa_gtyp_vecref_neg_chk(hn, head(tps), None, state, cons(None, dyn_));
        xa_vlu_tp_neg_chk(hn, tail(tps), state, dyn_)
    }
}

/// Maps a mono-checker type code to its vector family string, `'unk`, or `'bad`.
pub fn xa_vlu_mono_vec_kind(t0: Val) -> Val {
    if ((t0 == 0) || (t0 == "__err__")) {
        sym("unk")
    } else if al_truthy(&(xa_typ_is_vecn_p(t0))) {
        xa_typ_vecn_kind(t0)
    } else if al_truthy(&(xa_typ_is_tup_p(t0))) {
        "vec"
    } else if (stringp(t0) && ((t0 == "vec") || al_truthy(&(xa_vecn_packed_kind_p(t0))))) {
        t0
    } else if al_truthy(&(xa_typ_is_opt_p(t0))) {
        xa_vlu_mono_vec_kind(xa_typ_opt_inner(t0))
    } else if (pairp(t0) && al_eq(head(t0), sym("opt"))) {
        sym("unk")
    } else if al_truthy(&(xa_norm_or_desc_p(t0))) {
        sym("unk")
    } else {
        sym("bad")
    }
}

/// Validates arguments of the six vector builtins in the default mono checker.
pub fn xa_vlu_mono_chk_bi(hn: Val, argc: Val, args: Val, env: Val, state: Val) -> Val {
    let t0 = xa_typ_infer_val(nth(0, args), env, state);
    let k0 = xa_vlu_mono_vec_kind(t0);
    if al_eq(k0, sym("bad")) {
        panic!("{}", concat("Type error in ", concat(head(state), concat(": argument to ", concat(hn, concat(" expected vector, got ", xa_typ_name(t0)))))));
    } else if ((hn == "vec-append") && (argc == 2)) {
        let t1 = xa_typ_infer_val(nth(1, args), env, state);
        let k1 = xa_vlu_mono_vec_kind(t1);
        if al_eq(k1, sym("bad")) {
            panic!("{}", concat("Type error in ", concat(head(state), concat(": argument to vec-append expected vector, got ", xa_typ_name(t1)))));
        } else if (stringp(k0) && stringp(k1) && (!(k0 == k1))) {
            panic!("{}", concat("Type error in ", concat(head(state), concat(": argument to vec-append expected ", concat(k0, concat(", got ", xa_typ_name(t1)))))));
        } else {
            true
        }
    } else if ((hn == "vec-push") && (argc == 2)) {
        let t1 = xa_typ_infer_val(nth(1, args), env, state);
        if (stringp(k0) &&
            ((k0 == "f64-vec") || (k0 == "f32-vec")) &&
            (!(al_truthy(&(xa_typ_compat_p(t1, "num")))))) {
            panic!("{}", concat("Type error in ", concat(head(state), concat(": argument to vec-push expected num, got ", xa_typ_name(t1)))));
        } else if (stringp(k0) &&
            (!(k0 == "vec")) &&
            (!((k0 == "f64-vec") || (k0 == "f32-vec"))) &&
            (!(al_truthy(&(xa_typ_compat_p(t1, 1)))))) {
            panic!("{}", concat("Type error in ", concat(head(state), concat(": argument to vec-push expected i64, got ", xa_typ_name(t1)))));
        } else {
            true
        }
    } else if ((hn == "vec-sub") && (argc == 3)) {
        let t1 = xa_typ_infer_val(nth(1, args), env, state);
        let t2 = xa_typ_infer_val(nth(2, args), env, state);
        if (!(al_truthy(&(xa_typ_compat_p(t1, 1))))) {
            panic!("{}", concat("Type error in ", concat(head(state), concat(": argument to vec-sub expected i64, got ", xa_typ_name(t1)))));
        } else if (!(al_truthy(&(xa_typ_compat_p(t2, 1))))) {
            panic!("{}", concat("Type error in ", concat(head(state), concat(": argument to vec-sub expected i64, got ", xa_typ_name(t2)))));
        } else {
            true
        }
    } else if (((hn == "vec-take") || (hn == "vec-drop")) && (argc == 2)) {
        let t1 = xa_typ_infer_val(nth(1, args), env, state);
        if al_truthy(&(xa_typ_compat_p(t1, 1))) {
            true
        } else {
            panic!("{}", concat("Type error in ", concat(head(state), concat(": argument to ", concat(hn, concat(" expected i64, got ", xa_typ_name(t1)))))));
        }
    } else {
        true
    }
}

