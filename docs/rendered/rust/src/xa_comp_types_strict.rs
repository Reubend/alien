// [Alien pure view (rust) | 126 fns, 0 structs | 0 effectful]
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

/// Binds every unbound unification variable inside expected type `t2` to a fresh unforgeable opaque rigid type
/// `("tp" (nil . "#ap:<gid>"))` rather than gradual `any`, so a `--strict-types` `apply` mismatch on a rigid or
/// heterogeneous argument never erases the callee's return type into `any` and never collides with user names.
pub fn xa_gtyp_absorb_opaque_deep(t2: Val, dyn_: Val) -> Val {
    xa_gtyp_absorb_opaque_loop(vec![t2], head(dyn_), tail(dyn_), 0)
}

/// Worker of `xa-gtyp-absorb-opaque-deep` over a worklist of type terms (bounded by 4x `xa-gtyp-size-lim` nodes).
pub fn xa_gtyp_absorb_opaque_loop(stk: Val, subst: Val, gid: Val, n: Val) -> Val {
    if stk.is_none() {
        cons(subst, gid)
    } else {
        let _c = xa_gtyp_size_chk(n, (4 * xa_gtyp_size_lim()));
        let t0 = xa_gtyp_deref(head(stk), subst);
        let rem = tail(stk);
        if pairp(t0).is_none() {
            xa_gtyp_absorb_opaque_loop(rem, subst, gid, (n + 1))
        } else if (head(t0) == "uv") {
            xa_gtyp_absorb_opaque_loop(rem, xa_avl_put(
                xa_gtyp_uv_key(nth(1, t0)),
                vec!["tp", cons(None, concat("#ap:", gid.to_string()))],
                subst
            ), (gid + 1), (n + 1))
        } else if ((head(t0) == "g") || (head(t0) == "m")) {
            let lits = xa_nth_safe(3, t0);
            xa_gtyp_absorb_opaque_loop(xa_rev_prepend(nth(2, t0), (if pairp(lits) { xa_rev_prepend(lits, rem) } else { rem })), subst, gid, (n + 1))
        } else if (head(t0) == "fn") {
            xa_gtyp_absorb_opaque_loop(cons(nth(2, t0), xa_rev_prepend(nth(1, t0), rem)), subst, gid, (n + 1))
        } else if (head(t0) == "h") {
            let lits = xa_nth_safe(2, t0);
            xa_gtyp_absorb_opaque_loop((if pairp(lits) { xa_rev_prepend(lits, rem) } else { rem }), subst, gid, (n + 1))
        } else if ((head(t0) == "or") || (head(t0) == "values")) {
            xa_gtyp_absorb_opaque_loop(xa_rev_prepend(nth(1, t0), rem), subst, gid, (n + 1))
        } else if (head(t0) == "?") {
            xa_gtyp_absorb_opaque_loop(cons(nth(1, t0), rem), subst, gid, (n + 1))
        } else if (head(t0) == "u") {
            xa_gtyp_absorb_opaque_loop(cons(nth(1, t0), cons(nth(2, t0), rem)), subst, gid, (n + 1))
        } else if (head(t0) == "vn") {
            xa_gtyp_absorb_opaque_loop(cons(nth(2, t0), rem), subst, gid, (n + 1))
        } else {
            xa_gtyp_absorb_opaque_loop(rem, subst, gid, (n + 1))
        }
    }
}

/// Formats a rigid `"tp"` identifier: user names are strings, while derived opaque identifiers are `(root . path)` pairs
/// rendered in angle brackets (`<a#0>`, `<#ap:2>`) so diagnostics never visually alias user type-parameter names.
pub fn xa_gtyp_tp_fmt_name(nm: Val) -> Val {
    if stringp(nm) {
        nm
    } else if pairp(nm) {
        concat("<", concat((if stringp(head(nm)) { concat(head(nm), tail(nm)) } else { tail(nm) }), ">"))
    } else {
        "?"
    }
}

/// Extracts the root user type-parameter name from a rigid `"tp"` identifier (`("a" . "#0#v")` -> `"a"`, `"a"` -> `"a"`),
/// so effect-carrying marks in `" ?efftp"` apply to values unpacked from a refined rigid type parameter.
pub fn xa_gtyp_tp_root_name(nm: Val) -> Val {
    if pairp(nm) {
        if stringp(head(nm)) {
            head(nm)
        } else {
            ""
        }
    } else if stringp(nm) {
        nm
    } else {
        ""
    }
}

/// True when `t0` names a user struct or ADT in `" ?pidnoms"` whose declared fields transitively carry a typed `(pid M)`.
pub fn xa_gtyp_nom_pid_p(t0: Val, subst: Val) -> Val {
    let tbl = (if subst.is_none() { None } else { subst.get(" ?pidnoms") });
    if (!tbl.is_none()) {
        {
            let nm = xa_gtyp_claim_nom_name(t0);
            ((!nm.is_none()) && (!tbl.get(nm).is_none()))
        }
    } else {
        None
    }
}

/// `st0` with its typed-pid nominal table (`xa-gtyp-pid-noms` over `keys`) stored under `" ?pidnoms"` when non-empty.
pub fn xa_gtyp_with_pid_noms(keys: Val, st0: Val) -> Val {
    let tbl = xa_gtyp_pid_noms(keys, st0);
    if tbl.is_none() {
        st0
    } else {
        map_put(st0, " ?pidnoms", tbl)
    }
}

/// Least-fixpoint table (`name -> t`) of user structs/ADTs whose declared fields transitively carry a typed `(pid M)`.
pub fn xa_gtyp_pid_noms(keys: Val, st0: Val) -> Val {
    let decls = xa_gtyp_claim_decls(keys, st0, None);
    if decls.is_none() {
        None
    } else {
        xa_gtyp_pid_fix(decls, None)
    }
}

/// Fixpoint loop of `xa-gtyp-pid-noms`; terminates in at most one pass per declaration (cycle-safe on recursive nominals).
pub fn xa_gtyp_pid_fix(decls: Val, tbl: Val) -> Val {
    let r = xa_gtyp_pid_pass(decls, tbl, None, None);
    if al_truthy(&(nth(0, r))) {
        xa_gtyp_pid_fix(nth(2, r), nth(1, r))
    } else {
        tbl
    }
}

/// One pass of `xa-gtyp-pid-fix`, returning `(moved-p tbl pending)`.
pub fn xa_gtyp_pid_pass(decls: Val, tbl: Val, moved: Val, pend: Val) -> Val {
    if decls.is_none() {
        vec![moved, tbl, pend]
    } else {
        let d = head(decls);
        let s0 = xa_avl_put(" ?pidnoms", tbl, None);
        if al_truthy(&(xa_gtyp_any_typed_pid_p(tail(d), s0))) {
            xa_gtyp_pid_pass(tail(decls), xa_avl_put(head(d), true, tbl), true, pend)
        } else {
            xa_gtyp_pid_pass(tail(decls), tbl, moved, cons(d, pend))
        }
    }
}

/// True when `t0` names a user struct or ADT in `" ?fnnoms"` whose declared fields transitively carry a function type.
pub fn xa_gtyp_nom_fn_p(t0: Val, subst: Val) -> Val {
    let tbl = (if subst.is_none() { None } else { subst.get(" ?fnnoms") });
    if (!tbl.is_none()) {
        {
            let nm = xa_gtyp_claim_nom_name(t0);
            ((!nm.is_none()) && (!tbl.get(nm).is_none()))
        }
    } else {
        None
    }
}

/// `st0` with its function-carrying nominal table (`xa-gtyp-fn-noms` over `keys`) stored under `" ?fnnoms"` when non-empty.
pub fn xa_gtyp_with_fn_noms(keys: Val, st0: Val) -> Val {
    let tbl = xa_gtyp_fn_noms(keys, st0);
    if tbl.is_none() {
        st0
    } else {
        map_put(st0, " ?fnnoms", tbl)
    }
}

/// Least-fixpoint table (`name -> t`) of user structs/ADTs whose declared fields transitively carry a `fn` type.
pub fn xa_gtyp_fn_noms(keys: Val, st0: Val) -> Val {
    let decls = xa_gtyp_claim_decls(keys, st0, None);
    if decls.is_none() {
        None
    } else {
        xa_gtyp_fn_fix(decls, None)
    }
}

/// Fixpoint loop of `xa-gtyp-fn-noms`; terminates in at most one pass per declaration (cycle-safe on recursive nominals).
pub fn xa_gtyp_fn_fix(decls: Val, tbl: Val) -> Val {
    let r = xa_gtyp_fn_pass(decls, tbl, None, None);
    if al_truthy(&(nth(0, r))) {
        xa_gtyp_fn_fix(nth(2, r), nth(1, r))
    } else {
        tbl
    }
}

/// One pass of `xa-gtyp-fn-fix`, returning `(moved-p tbl pending)`.
pub fn xa_gtyp_fn_pass(decls: Val, tbl: Val, moved: Val, pend: Val) -> Val {
    if decls.is_none() {
        vec![moved, tbl, pend]
    } else {
        let d = head(decls);
        let s0 = xa_avl_put(" ?fnnoms", tbl, None);
        if al_truthy(&(xa_gtyp_any_fn_p(tail(d), s0))) {
            xa_gtyp_fn_pass(tail(decls), xa_avl_put(head(d), true, tbl), true, pend)
        } else {
            xa_gtyp_fn_pass(tail(decls), tbl, moved, cons(d, pend))
        }
    }
}

/// True when any type term in `ts` contains a function type (directly or inside a nominal's fields).
pub fn xa_gtyp_any_fn_p(ts: Val, subst: Val) -> Val {
    if ts.is_none() {
        None
    } else if al_truthy(&(xa_gtyp_type_has_fn_p(head(ts), subst))) {
        true
    } else {
        xa_gtyp_any_fn_p(tail(ts), subst)
    }
}

/// Explicit-stack walk testing whether any dereferenced node of a type term is a function type or a nominal carrying one.
pub fn xa_gtyp_type_has_fn_loop(stk: Val, subst: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let d = xa_gtyp_deref(head(stk), subst);
        let rem = tail(stk);
        if d.is_none() {
            xa_gtyp_type_has_fn_loop(rem, subst)
        } else if stringp(d) {
            if al_truthy(&(xa_gtyp_nom_fn_p(d, subst))) {
                true
            } else {
                xa_gtyp_type_has_fn_loop(rem, subst)
            }
        } else if (!pairp(d)) {
            xa_gtyp_type_has_fn_loop(rem, subst)
        } else if (head(d) == "fn") {
            true
        } else if ((head(d) == "g") || (head(d) == "m")) {
            if al_truthy(&(xa_gtyp_nom_fn_p(d, subst))) {
                true
            } else {
                let s1 = xa_rev_prepend(nth(2, d), rem);
                let lits = xa_nth_safe(3, d);
                let s2 = (if pairp(lits) { xa_rev_prepend(lits, s1) } else { s1 });
                xa_gtyp_type_has_fn_loop(s2, subst)
            }
        } else if (head(d) == "h") {
            let lits = xa_nth_safe(2, d);
            xa_gtyp_type_has_fn_loop((if pairp(lits) { xa_rev_prepend(lits, rem) } else { rem }), subst)
        } else if ((head(d) == "?") && pairp(tail(d))) {
            xa_gtyp_type_has_fn_loop(cons(nth(1, d), rem), subst)
        } else if al_truthy(&(xa_gtyp_or_p(d))) {
            xa_gtyp_type_has_fn_loop(xa_rev_prepend(nth(1, d), rem), subst)
        } else if al_truthy(&(xa_gtyp_vn_p(d))) {
            xa_gtyp_type_has_fn_loop(cons(nth(2, d), rem), subst)
        } else if ((head(d) == "u") && pairp(tail(tail(d)))) {
            xa_gtyp_type_has_fn_loop(cons(nth(1, d), cons(nth(2, d), rem)), subst)
        } else if ((head(d) == "values") && pairp(tail(d))) {
            xa_gtyp_type_has_fn_loop(xa_rev_prepend(nth(1, d), rem), subst)
        } else {
            xa_gtyp_type_has_fn_loop(rem, subst)
        }
    }
}

/// True iff type term `t0` contains a `fn` type directly or inside a container or user nominal's declared fields.
pub fn xa_gtyp_type_has_fn_p(t0: Val, subst: Val) -> Val {
    let d = xa_gtyp_deref(t0, subst);
    if d.is_none() {
        None
    } else if stringp(d) {
        xa_gtyp_nom_fn_p(d, subst)
    } else if (!pairp(d)) {
        None
    } else {
        xa_gtyp_type_has_fn_loop(vec![d], subst)
    }
}

/// True when `t0` names a user struct or ADT in `" ?ntnoms"` whose declared fields transitively carry a newtype.
pub fn xa_gtyp_nom_nt_p(t0: Val, st0: Val) -> Val {
    let tbl = (if st0.is_none() { None } else { xa_sb_get_val(" ?ntnoms", st0) });
    if (!tbl.is_none()) {
        {
            let nm = xa_gtyp_claim_nom_name(t0);
            ((!nm.is_none()) && (!tbl.get(nm).is_none()))
        }
    } else {
        None
    }
}

/// `st0` with its newtype-carrying nominal table (`xa-gtyp-nt-noms` over `keys`) stored under `" ?ntnoms"` when non-empty.
pub fn xa_gtyp_with_nt_noms(keys: Val, st0: Val) -> Val {
    if xa_nte_needed_p(st0).is_none() {
        st0
    } else {
        let tbl = xa_gtyp_nt_noms(keys, st0);
        if tbl.is_none() {
            st0
        } else {
            map_put(st0, " ?ntnoms", tbl)
        }
    }
}

/// Least-fixpoint table (`name -> t`) of user structs/ADTs whose declared fields transitively carry a nominal newtype.
pub fn xa_gtyp_nt_noms(keys: Val, st0: Val) -> Val {
    let decls = xa_gtyp_claim_decls(keys, st0, None);
    if decls.is_none() {
        None
    } else {
        xa_gtyp_nt_fix(decls, None, st0)
    }
}

/// Fixpoint loop of `xa-gtyp-nt-noms`; terminates in at most one pass per declaration (cycle-safe on recursive nominals).
pub fn xa_gtyp_nt_fix(decls: Val, tbl: Val, st0: Val) -> Val {
    let r = xa_gtyp_nt_pass(decls, tbl, st0, None, None);
    if al_truthy(&(nth(0, r))) {
        xa_gtyp_nt_fix(nth(2, r), nth(1, r), st0)
    } else {
        tbl
    }
}

/// One pass of `xa-gtyp-nt-fix`, returning `(moved-p tbl pending)`.
pub fn xa_gtyp_nt_pass(decls: Val, tbl: Val, st0: Val, moved: Val, pend: Val) -> Val {
    if decls.is_none() {
        vec![moved, tbl, pend]
    } else {
        let d = head(decls);
        let st1 = (if tbl.is_none() { st0 } else { map_put(st0, " ?ntnoms", tbl) });
        if al_truthy(&(xa_gtyp_any_nt_p(tail(d), st1))) {
            xa_gtyp_nt_pass(tail(decls), xa_avl_put(head(d), true, tbl), st0, true, pend)
        } else {
            xa_gtyp_nt_pass(tail(decls), tbl, st0, moved, cons(d, pend))
        }
    }
}

/// True when any type term in `ts` contains a nominal newtype (directly or inside a nominal's declared fields).
pub fn xa_gtyp_any_nt_p(ts: Val, st0: Val) -> Val {
    if ts.is_none() {
        None
    } else if al_truthy(&(xa_gtyp_type_has_nt_p(head(ts), st0, None))) {
        true
    } else {
        xa_gtyp_any_nt_p(tail(ts), st0)
    }
}

/// Explicit-stack walk testing whether any dereferenced node of a type term is an erased newtype (`nt:` code,
/// generic newtype application, or a user nominal whose declared fields transitively carry a newtype).
pub fn xa_gtyp_type_has_nt_loop(stk: Val, st0: Val, subst: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let d = xa_gtyp_deref(head(stk), subst);
        let rem = tail(stk);
        if d.is_none() {
            xa_gtyp_type_has_nt_loop(rem, st0, subst)
        } else if stringp(d) {
            if (al_truthy(&(xa_nt_code_p(d))) || al_truthy(&(xa_gtyp_nom_nt_p(d, st0)))) {
                true
            } else {
                xa_gtyp_type_has_nt_loop(rem, st0, subst)
            }
        } else if (!pairp(d)) {
            xa_gtyp_type_has_nt_loop(rem, st0, subst)
        } else if ((head(d) == "g") || (head(d) == "m")) {
            if ((stringp(nth(1, d)) && (!((xa_nt_rep(nth(1, d), st0)).is_none()))) ||
                al_truthy(&(xa_gtyp_nom_nt_p(d, st0)))) {
                true
            } else {
                let s1 = xa_rev_prepend(nth(2, d), rem);
                let lits = xa_nth_safe(3, d);
                let s2 = (if pairp(lits) { xa_rev_prepend(lits, s1) } else { s1 });
                xa_gtyp_type_has_nt_loop(s2, st0, subst)
            }
        } else if (head(d) == "h") {
            let lits = xa_nth_safe(2, d);
            xa_gtyp_type_has_nt_loop((if pairp(lits) { xa_rev_prepend(lits, rem) } else { rem }), st0, subst)
        } else if ((head(d) == "?") && pairp(tail(d))) {
            xa_gtyp_type_has_nt_loop(cons(nth(1, d), rem), st0, subst)
        } else if al_truthy(&(xa_gtyp_or_p(d))) {
            xa_gtyp_type_has_nt_loop(xa_rev_prepend(nth(1, d), rem), st0, subst)
        } else if al_truthy(&(xa_gtyp_vn_p(d))) {
            xa_gtyp_type_has_nt_loop(cons(nth(2, d), rem), st0, subst)
        } else if ((head(d) == "u") && pairp(tail(tail(d)))) {
            xa_gtyp_type_has_nt_loop(cons(nth(1, d), cons(nth(2, d), rem)), st0, subst)
        } else if ((head(d) == "fn") && pairp(tail(tail(d)))) {
            xa_gtyp_type_has_nt_loop(cons(nth(2, d), xa_rev_prepend(nth(1, d), rem)), st0, subst)
        } else if ((head(d) == "values") && pairp(tail(d))) {
            xa_gtyp_type_has_nt_loop(xa_rev_prepend(nth(1, d), rem), st0, subst)
        } else {
            xa_gtyp_type_has_nt_loop(rem, st0, subst)
        }
    }
}

/// True iff type term `t0` contains a nominal newtype anywhere inside it (directly or inside a user nominal's
/// declared fields; O(1) nil when the module declares no newtypes).
pub fn xa_gtyp_type_has_nt_p(t0: Val, st0: Val, subst: Val) -> Val {
    if xa_nte_needed_p(st0).is_none() {
        None
    } else {
        let d = xa_gtyp_deref(t0, subst);
        if d.is_none() {
            None
        } else if stringp(d) {
            al_or(xa_nt_code_p(d), || xa_gtyp_nom_nt_p(d, st0))
        } else if (!pairp(d)) {
            None
        } else {
            xa_gtyp_type_has_nt_loop(vec![d], st0, subst)
        }
    }
}

/// True when any type term in `ts` contains a nominal newtype under substitution `subst`.
pub fn xa_gtyp_any_nt_subst_p(ts: Val, st0: Val, subst: Val) -> Val {
    if ts.is_none() {
        None
    } else if al_truthy(&(xa_gtyp_type_has_nt_p(head(ts), st0, subst))) {
        true
    } else {
        xa_gtyp_any_nt_subst_p(tail(ts), st0, subst)
    }
}

/// True under `--strict-types` when either side of an incompatible join carries a nominal newtype, so the join
/// closes to `(or d1 d2)` instead of widening to gradual `any` (`ja`) and silently forging erased newtypes.
pub fn xa_gtyp_strict_nt_split_p(d1: Val, d2: Val, subst: Val) -> Val {
    if al_truthy(&(xa_gtyp_subst_strict_p(subst))) {
        {
            let st0 = xa_sb_get_val(" ?st0", subst);
            if (!st0.is_none()) {
                al_or(xa_gtyp_type_has_nt_p(d1, st0, subst), || xa_gtyp_type_has_nt_p(d2, st0, subst))
            } else {
                None
            }
        }
    } else {
        None
    }
}

/// True under `--strict-types` when any slot type in `ts` carries a nominal newtype.
pub fn xa_gtyp_strict_any_nt_p(ts: Val, subst: Val) -> Val {
    if al_truthy(&(xa_gtyp_subst_strict_p(subst))) {
        {
            let st0 = xa_sb_get_val(" ?st0", subst);
            (if (!st0.is_none()) { xa_gtyp_any_nt_subst_p(ts, st0, subst) } else { None })
        }
    } else {
        None
    }
}

/// True under `--strict-types` when type `r` carries a typed `(pid M)`, nominal newtype, or function type that
/// container/control-flow lookups must preserve instead of erasing to gradual `any`.
pub fn xa_gtyp_strict_keep_val_p(r: Val, subst: Val) -> Val {
    if al_truthy(&(xa_gtyp_subst_strict_p(subst))) {
        al_or(
            xa_gtyp_type_has_typed_pid_p(r, subst),
            || al_or(xa_gtyp_strict_any_nt_p(vec![r], subst), || xa_gtyp_type_has_fn_p(r, subst))
        )
    } else {
        None
    }
}

/// True under `--strict-types` when any type in `ts` carries a typed `(pid M)`, nominal newtype, or function type.
pub fn xa_gtyp_strict_any_keep_p(ts: Val, subst: Val) -> Val {
    if al_truthy(&(xa_gtyp_subst_strict_p(subst))) {
        al_or(
            xa_gtyp_any_typed_pid_p(ts, subst),
            || al_or(xa_gtyp_strict_any_nt_p(ts, subst), || xa_gtyp_any_fn_p(ts, subst))
        )
    } else {
        None
    }
}

/// Extracts `(keys . vals)` from a list of pair types `("g" "pair" (K V))`, returning nil if any element is not a 2-slot pair.
pub fn xa_gtyp_pair_list_kvs(xs: Val, subst: Val, ks: Val, vs: Val) -> Val {
    if xs.is_none() {
        cons(reverse(ks), reverse(vs))
    } else {
        let d = xa_gtyp_deref(head(xs), subst);
        if (pairp(d) && (head(d) == "g") && (nth(1, d) == "pair") && (xa_list_len(nth(2, d)) == 2)) {
            xa_gtyp_pair_list_kvs(tail(xs), subst, cons(nth(0, nth(2, d)), ks), cons(nth(1, nth(2, d)), vs))
        } else {
            None
        }
    }
}

/// Under `--strict-types`, types `(map-from-pairs xs)` on a heterogeneous pair list `("h" "list" lits)` by closing
/// the key and value unions into `(map K V)` instead of erasing to untyped `map`; returns nil when elements are not pairs.
pub fn xa_gtyp_map_from_pairs_hlist(lits: Val, state: Val, dyn_: Val) -> Val {
    let kvs = xa_gtyp_pair_list_kvs(lits, head(dyn_), None, None);
    if kvs.is_none() {
        None
    } else {
        let kr = xa_gtyp_close_or_join(head(kvs), state, dyn_);
        let vr = xa_gtyp_close_or_join(tail(kvs), state, tail(kr));
        cons(vec!["g", "map", vec![head(kr), head(vr)]], tail(vr))
    }
}

/// Joins two bare type names `d1` and `d2`, closing incompatible newtype joins to `(or d1 d2)` under `--strict-types`.
pub fn xa_gtyp_join_strs_strict(d1: Val, d2: Val, subst: Val) -> Val {
    let jr = xa_gtyp_join_strs(d1, d2);
    if (jr.is_none() && al_truthy(&(xa_gtyp_strict_nt_split_p(d1, d2, subst)))) {
        xa_gtyp_mk_or_in(vec![d1, d2], subst)
    } else {
        xa_gtyp_join_keep_neg(jr, d1, d2, subst)
    }
}

/// Returns the flow-refined kind string of a refined rigid type parameter `("tp" name kind)`, else `nil`.
pub fn xa_gtyp_tp_ref_kind(tp: Val) -> Val {
    if (pairp(tp) && (head(tp) == "tp") && stringp(xa_nth_safe(2, tp))) {
        nth(2, tp)
    } else {
        None
    }
}

/// Builds an unforgeable derived opaque identifier `(root . path)` (always a pair, never equal to any user type-parameter
/// string) from rigid parameter `tp` and suffix `sfx`.
pub fn xa_gtyp_tp_derive_id(tp: Val, sfx: Val) -> Val {
    let nm = nth(1, tp);
    if pairp(nm) {
        cons(head(nm), concat(tail(nm), sfx))
    } else {
        cons(nm, sfx)
    }
}

/// Builds an opaque rigid element type derived from rigid parameter `tp` and tag `sfx` (e.g. `"#0"`, `"#e"`, `"#v"`),
/// keeping unpacked container elements and call results closed against `send`, `(pid M)`, and concrete forging.
pub fn xa_gtyp_tp_elem(tp: Val, sfx: Val) -> Val {
    vec!["tp", xa_gtyp_tp_derive_id(tp, sfx)]
}

/// Builds a derived opaque container rigid type with flow-refined kind `rk` (e.g. `"vec"`, `"map"`, `"pair"`, `"pvec"`).
pub fn xa_gtyp_tp_derived(tp: Val, sfx: Val, rk: Val) -> Val {
    vec!["tp", xa_gtyp_tp_derive_id(tp, sfx), rk]
}

/// True when refined kind `rk` is a scalar, packed numeric vector, or verified-safe concrete struct/ADT that cannot
/// carry an untyped `(pid M)` or closure payload, so directional upcasting and same-kind joins stay sound.
pub fn xa_gtyp_tp_scalar_ref_p(rk: Val) -> Val {
    if stringp(rk) {
        al_or(
            xa_str_in(
                rk,
                "nil",
                "i64",
                "int",
                "num",
                "f64",
                "str",
                "sym",
                "slice",
                "strbuf",
                "ext-bytes",
                "mut-bytes",
                "i64-vec",
                "f64-vec",
                "f32-vec",
                "i32-vec",
                "u8-vec"
            ),
            || xa_typ_is_struct_p(rk)
        )
    } else {
        None
    }
}

/// True when refined kind `rk` is a polymorphic container or callable (`pair`, `vec`, `map`, `pvec`, `future`, `fn`)
/// whose unpacked elements/results must stay opaque rigid types rather than erasing to gradual `any`.
pub fn xa_gtyp_tp_poly_ref_p(rk: Val) -> Val {
    (if stringp(rk) { xa_str_in(rk, "pair", "vec", "map", "pvec", "future", "fn") } else { None })
}

/// True when `d` is an opaque derived element `("tp" (root . path))` or a polymorphic container/callable-refined rigid
/// parameter `("tp" a kind)`, whose incompatible branch joins must stay closed unions under `--strict-types`.
pub fn xa_gtyp_tp_closed_join_p(d: Val) -> Val {
    if pairp(d) {
        if (head(d) == "tp") {
            al_or(xa_gtyp_tp_poly_ref_p(xa_gtyp_tp_ref_kind(d)), || pairp(nth(1, d)))
        } else {
            None
        }
    } else {
        None
    }
}

/// Structural container view of a polymorphic refined rigid parameter `tp` against expected type `dk0`: under
/// `--strict-types` (`strict-p`), binds open element variables to unforgeable opaque derived rigid types instead of
/// absorbing `any`; in gradual mode, keeps `any` element slots for box-idiom parity (`"fn"` never upcasts to `(fn ...)`).
pub fn xa_gtyp_tp_poly_view(tp: Val, dk0: Val, strict_p: Val) -> Val {
    let rk = xa_gtyp_tp_ref_kind(tp);
    if (rk == "pair") {
        if (pairp(dk0) && (head(dk0) == "g") && (nth(1, dk0) == "pair")) {
            vec![
                "g",
                "pair",
                if al_truthy(&(strict_p)) {
                    vec![xa_gtyp_tp_elem(tp, "#0"), xa_gtyp_tp_elem(tp, "#1")]
                } else {
                    vec![None, None]
                }
            ]
        } else {
            vec!["g", "list", vec![(if al_truthy(&(strict_p)) { xa_gtyp_tp_elem(tp, "#e") } else { None })]]
        }
    } else if (rk == "vec") {
        vec!["g", "vec", vec![(if al_truthy(&(strict_p)) { xa_gtyp_tp_elem(tp, "#e") } else { None })]]
    } else if (rk == "map") {
        vec![
            "g",
            "map",
            if al_truthy(&(strict_p)) {
                vec![xa_gtyp_tp_elem(tp, "#k"), xa_gtyp_tp_elem(tp, "#v")]
            } else {
                vec![None, None]
            }
        ]
    } else if (rk == "pvec") {
        vec!["g", "pvec", vec![(if al_truthy(&(strict_p)) { xa_gtyp_tp_elem(tp, "#e") } else { None })]]
    } else if (rk == "future") {
        vec!["g", "future", vec![(if al_truthy(&(strict_p)) { xa_gtyp_tp_elem(tp, "#v") } else { None })]]
    } else {
        None
    }
}

/// Join two function types `d1`/`d2`: rejects unequal arities under `--strict-types`, meets parameters contravariantly,
/// joins effects, and continues on returns.
pub fn xa_gtyp_join_fn(d1: Val, d2: Val, subst: Val, kstk: Val, dyn_: Val, n1: Val, strict_p: Val) -> Val {
    let p1 = nth(1, d1);
    let p2 = nth(1, d2);
    if (!(xa_list_len(p1) == xa_list_len(p2))) {
        panic!("{}", concat("Strict type error: branches join function types ", concat(xa_gtyp_fmt_eval(d1, subst, None), concat(" and ", concat(xa_gtyp_fmt_eval(d2, subst, None), " with different arities")))));
    } else {
        let je = xa_gtyp_join_eff(xa_gtyp_fn_eff(d1), xa_gtyp_fn_eff(d2));
        let mp = xa_gtyp_meet_param_list(p1, p2, dyn_, None);
        if (!mp.is_none()) {
            xa_gtyp_join_eval(nth(2, d1), nth(2, d2), cons(vec![2, head(mp), je], kstk), tail(mp), n1, strict_p)
        } else if al_truthy(&(xa_gtyp_subst_strict_p(subst))) {
            panic!("{}", concat("Strict type error: branches join function types ", concat(xa_gtyp_fmt_eval(d1, subst, None), concat(" and ", concat(xa_gtyp_fmt_eval(d2, subst, None), " whose parameter types admit no common argument")))));
        } else {
            xa_gtyp_join_cont(xa_gtyp_join_keep_neg("fn", d1, d2, subst), kstk, dyn_, n1, strict_p)
        }
    }
}

/// Explicit-stack verifier checking whether a concrete non-generic struct/ADT has only closed, pid-free,
/// function-free, future-free, effect-free field types across nested nominals so compiler-generated `<base>-p` can
/// soundly refine a rigid `("tp" a)` or `("tp" a "vec")` to `("tp" a "struct:<base>")`.
pub fn xa_gtyp_struct_tp_safe_loop(stk: Val, st0: Val, subst: Val, seen: Val, n: Val) -> Val {
    if stk.is_none() {
        true
    } else if (n > xa_gtyp_size_lim()) {
        None
    } else {
        let t0 = xa_gtyp_deref(head(stk), subst);
        let rem = tail(stk);
        if (t0.is_none() || (t0 == "__err__") || (t0 == "__het__")) {
            None
        } else if stringp(t0) {
            if al_truthy(&(xa_str_in(
                t0,
                "i64",
                "int",
                "num",
                "f64",
                "bool",
                "str",
                "sym",
                "slice",
                "strbuf",
                "ext-bytes",
                "mut-bytes",
                "nil",
                "i64-vec",
                "f64-vec",
                "f32-vec",
                "i32-vec",
                "u8-vec"
            ))) {
                xa_gtyp_struct_tp_safe_loop(rem, st0, subst, seen, (n + 1))
            } else if al_truthy(&(xa_typ_is_struct_p(t0))) {
                let nm = (&t0[7..t0.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                if al_truthy(&(xa_sb_has_p(nm, seen))) {
                    xa_gtyp_struct_tp_safe_loop(rem, st0, subst, seen, (n + 1))
                } else if al_truthy(&(xa_gtyp_nom_claim_p(t0, subst))) {
                    None
                } else {
                    let tm = (if st0.is_none() { None } else { xa_sb_get_val(concat(" ?typmeta:", nm), st0) });
                    if (tm.is_none() || (nth(0, tm) > 0)) {
                        None
                    } else {
                        let raws = (if al_truthy(&(nth(3, tm))) { xa_data_vars_raw_types(nth(2, tm), None) } else { nth(2, tm) });
                        let fts = xa_gtyp_raw_list(raws, None, st0, None);
                        xa_gtyp_struct_tp_safe_loop(xa_rev_prepend(fts, rem), st0, subst, xa_sb_put(nm, true, seen), (n + 1))
                    }
                }
            } else {
                None
            }
        } else if (!pairp(t0)) {
            None
        } else if (head(t0) == "?") {
            xa_gtyp_struct_tp_safe_loop(cons(nth(1, t0), rem), st0, subst, seen, (n + 1))
        } else if al_truthy(&(xa_gtyp_or_p(t0))) {
            xa_gtyp_struct_tp_safe_loop(xa_rev_prepend(nth(1, t0), rem), st0, subst, seen, (n + 1))
        } else if al_truthy(&(xa_gtyp_vn_p(t0))) {
            xa_gtyp_struct_tp_safe_loop(cons(nth(2, t0), rem), st0, subst, seen, (n + 1))
        } else if ((head(t0) == "g") || (head(t0) == "m")) {
            let nm = nth(1, t0);
            let as_ = nth(2, t0);
            if al_truthy(&(xa_str_in(nm, "pid", "future"))) {
                None
            } else if al_truthy(&(xa_str_in(nm, "list", "vec", "pvec", "map", "pair", "tuple"))) {
                xa_gtyp_struct_tp_safe_loop(xa_rev_prepend(as_, rem), st0, subst, seen, (n + 1))
            } else if al_truthy(&(xa_gtyp_nom_claim_p(t0, subst))) {
                None
            } else if al_truthy(&(xa_sb_has_p(nm, seen))) {
                xa_gtyp_struct_tp_safe_loop(xa_rev_prepend(as_, rem), st0, subst, seen, (n + 1))
            } else {
                let tm = (if st0.is_none() { None } else { xa_sb_get_val(concat(" ?typmeta:", nm), st0) });
                if (tm.is_none() ||
                    al_truthy(&(xa_gtyp_tparams_has_eff_p(nth(1, tm)))) ||
                    (xa_list_len(as_) < nth(0, tm))) {
                    None
                } else {
                    let tmap = xa_ta_bind_submap(nth(1, tm), as_, None);
                    let raws = (if al_truthy(&(nth(3, tm))) { xa_data_vars_raw_types(nth(2, tm), None) } else { nth(2, tm) });
                    let fts = xa_gtyp_raw_list(raws, tmap, st0, None);
                    xa_gtyp_struct_tp_safe_loop(xa_rev_prepend(fts, xa_rev_prepend(as_, rem)), st0, subst, xa_sb_put(nm, true, seen), (n + 1))
                }
            }
        } else {
            None
        }
    }
}

/// Reports whether compiler-generated `<base>-p` may refine a rigid `("tp" a)` or `("tp" a "vec")` to
/// `("tp" a "struct:<base>")`: `base` must be concrete (non-generic) with no effect claims, pids, closures,
/// futures, `any`, or bare containers anywhere in its transitive layout.
pub fn xa_gtyp_struct_tp_narrow_ok_p(base: Val, st0: Val, subst: Val) -> Val {
    xa_gtyp_struct_tp_safe_loop(vec![concat("struct:", base)], st0, subst, None, 0)
}

/// Maps a non-`pid` 1-arg builtin type predicate to the flow-refined kind string stored on `("tp" a kind)`;
/// returns `nil` for `pidp` (keeping `(pid M)` closed against generic erasure). `numberp` tests exact integers
/// (fixnum or BigInt, excluding `f64`), so it refines rigid type parameters to `"int"`; only `fixnump` yields `"i64"`.
pub fn xa_gtyp_tp_pred_kind(bn: Val) -> Val {
    if ((bn == "vecp") || (bn == "__xa_plain_vec_p")) {
        "vec"
    } else if (bn == "pairp") {
        "pair"
    } else if (bn == "stringp") {
        "str"
    } else if (bn == "fixnump") {
        "i64"
    } else if (bn == "integerp") {
        "int"
    } else if (bn == "numberp") {
        "int"
    } else if (bn == "f64p") {
        "f64"
    } else if (bn == "symbolp") {
        "sym"
    } else if (bn == "slicep") {
        "slice"
    } else if (bn == "strbufp") {
        "strbuf"
    } else if (bn == "ext-bytes-p") {
        "ext-bytes"
    } else if (bn == "mut-bytes-p") {
        "mut-bytes"
    } else if (bn == "i64-vecp") {
        "i64-vec"
    } else if (bn == "f64-vecp") {
        "f64-vec"
    } else if (bn == "f32-vecp") {
        "f32-vec"
    } else if (bn == "i32-vecp") {
        "i32-vec"
    } else if (bn == "u8-vecp") {
        "u8-vec"
    } else if (bn == "pvecp") {
        "pvec"
    } else if (bn == "mapp") {
        "map"
    } else if (bn == "functionp") {
        "fn"
    } else if (bn == "futurep") {
        "future"
    } else {
        None
    }
}

/// `--strict-types` closure of generic instantiation (rev sol2-r61 MED-2 & rev-1-r57 MED-3): unification binds a type
/// variable on first sight and only checks later arguments gradually against it, so `(pick c (self) p)` with
/// `p : (pid i64)` bound `a` to the bare `pid` of `(self)`, erasing the protocol of the result. When an argument
/// carries a typed pid, every variable whose binding holds a bare `pid` where an argument supplies `(pid M)` (across
/// containers, `fn`, `tuple`/`vec`, `or`, `values`, and `(? ...)`) is rebound to their strict join (the typed protocol
/// wins, as in container and branch joins), and the call is re-checked under the new bindings, so two different
/// protocols meeting through `(self)` are rejected as they are in any other argument order.
pub fn xa_gtyp_strict_pid_fix(hn: Val, args: Val, exps: Val, state: Val, dyn_: Val) -> Val {
    if (al_truthy(&(state[10])) && al_truthy(&(xa_gtyp_any_typed_pid_p(args, head(dyn_))))) {
        let rb = xa_gtyp_strict_pid_rebind_loop(reverse(xa_gtyp_push_pairs(args, exps, None)), dyn_, 0, None);
        if head(rb).is_none() {
            dyn_
        } else {
            let dyn1 = tail(rb);
            let dyn1r = cons(xa_avl_put(" ?spid_rechk", true, head(dyn1)), tail(dyn1));
            let r = xa_gtyp_arg_pairs_fit(args, exps, dyn1r, 0);
            if (head(r) < 0) {
                cons(xa_avl_put(" ?spid_rechk", None, head(tail(r))), tail(tail(r)))
            } else {
                xa_gtyp_chk_arg_pairs_raise(hn, args, exps, state, dyn1r)
            }
        }
    } else {
        dyn_
    }
}

/// True when any type term in `ts` contains a typed actor handle `(pid M)` (see `xa-gtyp-type-has-typed-pid-p`).
pub fn xa_gtyp_any_typed_pid_p(ts: Val, subst: Val) -> Val {
    if ts.is_none() {
        None
    } else if al_truthy(&(xa_gtyp_type_has_typed_pid_p(head(ts), subst))) {
        true
    } else {
        xa_gtyp_any_typed_pid_p(tail(ts), subst)
    }
}

/// Follows a unification-variable chain from `tp` to its last variable (the one holding a non-variable binding or
/// none), or nil when `tp` is not a variable.
pub fn xa_gtyp_deref_last_uv(tp: Val, subst: Val) -> Val {
    if (pairp(tp) && (head(tp) == "uv")) {
        let val = subst.get(xa_gtyp_uv_key(nth(1, tp)));
        if (pairp(val) && (head(val) == "uv")) {
            xa_gtyp_deref_last_uv(val, subst)
        } else {
            tp
        }
    } else {
        None
    }
}

/// Pushes `(da . k)` for every union member `k` in `ks` compatible with `da` under `dyn` onto `stk`.
pub fn xa_gtyp_push_or_compat_loop(da: Val, ks: Val, dyn_: Val, stk: Val) -> Val {
    if ks.is_none() {
        stk
    } else {
        let k = head(ks);
        if al_truthy(&(head(xa_gtyp_compat_one(da, k, dyn_)))) {
            xa_gtyp_push_or_compat_loop(da, tail(ks), dyn_, cons(cons(da, k), stk))
        } else {
            xa_gtyp_push_or_compat_loop(da, tail(ks), dyn_, stk)
        }
    }
}

/// Pushes compatible `(d . k)` pairs for every typed-pid-carrying member `d` of union `ds` against union `ks`.
pub fn xa_gtyp_push_or_pairs_loop(ds: Val, ks: Val, dyn_: Val, stk: Val) -> Val {
    if ds.is_none() {
        stk
    } else {
        let d = head(ds);
        if al_truthy(&(xa_gtyp_type_has_typed_pid_p(d, head(dyn_)))) {
            xa_gtyp_push_or_pairs_loop(tail(ds), ks, dyn_, xa_gtyp_push_or_compat_loop(d, ks, dyn_, stk))
        } else {
            xa_gtyp_push_or_pairs_loop(tail(ds), ks, dyn_, stk)
        }
    }
}

/// Explicit-stack walk of `(actual . expected)` argument pairs for `xa-gtyp-strict-pid-fix`: descends through matching
/// `(? T)`, `fn`, `values`, `or`, `tuple`/`vec`/`h`, `list`/`pair` and generic container shapes, and rebinds each type
/// variable of the expected side whose binding holds a bare `pid` while the actual side holds a typed pid to their
/// `xa-gtyp-strict-pid-merge2` join. Returns `(changed . dyn)`; bounded by `xa-gtyp-size-lim` visited pairs.
pub fn xa_gtyp_strict_pid_rebind_loop(stk: Val, dyn_: Val, n: Val, chg: Val) -> Val {
    if (stk.is_none() || (n > xa_gtyp_size_lim())) {
        cons(chg, dyn_)
    } else {
        let pr = head(stk);
        let rem = tail(stk);
        let subst = head(dyn_);
        let ta = head(pr);
        let tk = tail(pr);
        let da = xa_gtyp_deref(ta, subst);
        if (ta.is_none() || tk.is_none() || da.is_none()) {
            xa_gtyp_strict_pid_rebind_loop(rem, dyn_, (n + 1), chg)
        } else if (pairp(tk) && (head(tk) == "uv")) {
            let lv = xa_gtyp_deref_last_uv(tk, subst);
            let b = xa_gtyp_deref(tk, subst);
            if (b.is_none() || al_truthy(&(xa_gtyp_open_uv_p(b)))) {
                xa_gtyp_strict_pid_rebind_loop(rem, dyn_, (n + 1), chg)
            } else if (al_truthy(&(xa_gtyp_type_has_bare_pid_p(b, subst))) &&
                al_truthy(&(xa_gtyp_type_has_typed_pid_p(da, subst)))) {
                let mr = xa_gtyp_strict_pid_merge2(da, b, b, dyn_, true);
                if ((!head(mr).is_none()) && al_truthy(&(xa_gtyp_type_has_typed_pid_p(head(mr), head(tail(mr)))))) {
                    xa_gtyp_strict_pid_rebind_loop(rem, cons(xa_avl_put(xa_gtyp_uv_key(nth(1, lv)), head(mr), head(tail(mr))), tail(tail(mr))), (n + 1), true)
                } else {
                    xa_gtyp_strict_pid_rebind_loop(rem, dyn_, (n + 1), chg)
                }
            } else {
                xa_gtyp_strict_pid_rebind_loop(cons(cons(da, b), rem), dyn_, (n + 1), chg)
            }
        } else if (!pairp(tk)) {
            xa_gtyp_strict_pid_rebind_loop(rem, dyn_, (n + 1), chg)
        } else if (head(tk) == "?") {
            xa_gtyp_strict_pid_rebind_loop(cons(cons((if (pairp(da) && (head(da) == "?")) { nth(1, da) } else { da }), nth(1, tk)), rem), dyn_, (n + 1), chg)
        } else if al_truthy(&(xa_gtyp_or_p(tk))) {
            let nstk = if al_truthy(&(xa_gtyp_or_p(da))) {
                xa_gtyp_push_or_pairs_loop(nth(1, da), nth(1, tk), dyn_, rem)
            } else {
                xa_gtyp_push_or_compat_loop(da, nth(1, tk), dyn_, rem)
            };
            xa_gtyp_strict_pid_rebind_loop(nstk, dyn_, (n + 1), chg)
        } else if (!pairp(da)) {
            xa_gtyp_strict_pid_rebind_loop(rem, dyn_, (n + 1), chg)
        } else if al_truthy(&(xa_gtyp_or_p(da))) {
            xa_gtyp_strict_pid_rebind_loop(xa_air_opt_kd_add_ref_aliases(nth(1, da), tk, rem), dyn_, (n + 1), chg)
        } else if ((head(tk) == "fn") &&
            (head(da) == "fn") &&
            (xa_list_len(nth(1, tk)) == xa_list_len(nth(1, da)))) {
            xa_gtyp_strict_pid_rebind_loop(cons(cons(nth(2, da), nth(2, tk)), xa_gtyp_push_pairs(nth(1, da), nth(1, tk), rem)), dyn_, (n + 1), chg)
        } else if ((head(tk) == "values") &&
            (head(da) == "values") &&
            (xa_list_len(nth(1, tk)) == xa_list_len(nth(1, da)))) {
            xa_gtyp_strict_pid_rebind_loop(xa_gtyp_push_pairs(nth(1, da), nth(1, tk), rem), dyn_, (n + 1), chg)
        } else if (((head(tk) == "g") || (head(tk) == "m")) &&
            ((head(da) == "g") || (head(da) == "m")) &&
            (nth(1, tk) == nth(1, da)) &&
            (xa_list_len(nth(2, tk)) == xa_list_len(nth(2, da)))) {
            xa_gtyp_strict_pid_rebind_loop(xa_gtyp_push_pairs(nth(2, da), nth(2, tk), rem), dyn_, (n + 1), chg)
        } else if ((head(tk) == "g") && (nth(1, tk) == "tuple") && (head(da) == "h") && (nth(1, da) == "vec")) {
            let lits = xa_nth_safe(2, da);
            let es = nth(2, tk);
            xa_gtyp_strict_pid_rebind_loop(if (pairp(lits) && (xa_list_len(lits) == xa_list_len(es))) {
                xa_gtyp_push_pairs(lits, es, rem)
            } else {
                rem
            }, dyn_, (n + 1), chg)
        } else if ((head(tk) == "g") && (nth(1, tk) == "tuple") && (head(da) == "g") && (nth(1, da) == "vec")) {
            let lits = xa_nth_safe(3, da);
            let es = nth(2, tk);
            xa_gtyp_strict_pid_rebind_loop((if (pairp(lits) && (xa_list_len(lits) == xa_list_len(es))) { xa_gtyp_push_pairs(lits, es, rem) } else { (if pairp(nth(2, da)) { xa_trdyn_push_ms(head(nth(2, da)), es, rem) } else { rem }) }), dyn_, (n + 1), chg)
        } else if ((head(tk) == "g") &&
            (nth(1, tk) == "vec") &&
            (xa_list_len(nth(2, tk)) == 1) &&
            (head(da) == "g") &&
            (nth(1, da) == "tuple")) {
            xa_gtyp_strict_pid_rebind_loop(xa_air_opt_kd_add_ref_aliases(nth(2, da), head(nth(2, tk)), rem), dyn_, (n + 1), chg)
        } else if ((head(tk) == "g") &&
            ((nth(1, tk) == "vec") || (nth(1, tk) == "list")) &&
            (xa_list_len(nth(2, tk)) == 1) &&
            (head(da) == "h") &&
            (nth(1, da) == nth(1, tk)) &&
            pairp(xa_nth_safe(2, da))) {
            xa_gtyp_strict_pid_rebind_loop(xa_air_opt_kd_add_ref_aliases(nth(2, da), head(nth(2, tk)), rem), dyn_, (n + 1), chg)
        } else if ((head(tk) == "g") &&
            (nth(1, tk) == "list") &&
            (xa_list_len(nth(2, tk)) == 1) &&
            (head(da) == "g") &&
            (nth(1, da) == "pair") &&
            (xa_list_len(nth(2, da)) == 2)) {
            xa_gtyp_strict_pid_rebind_loop(cons(cons(nth(0, nth(2, da)), nth(0, nth(2, tk))), cons(cons(nth(1, nth(2, da)), tk), rem)), dyn_, (n + 1), chg)
        } else {
            xa_gtyp_strict_pid_rebind_loop(rem, dyn_, (n + 1), chg)
        }
    }
}

/// True when non-union `da` (carrying a typed pid) matches at least one member of union `ks` yet every compatible
/// member of `ks` erases a typed pid to bare `pid` (no preserving member such as `(pid M)` itself accepts `da`).
pub fn xa_gtyp_strict_pid_or_erased_p(da: Val, ks: Val, dyn_: Val, any_hit: Val) -> Val {
    if ks.is_none() {
        any_hit
    } else {
        let k = head(ks);
        if al_truthy(&(head(xa_gtyp_compat_one(da, k, dyn_)))) {
            if al_truthy(&(xa_gtyp_strict_pid_bare_erasure_loop(vec![cons(da, k)], dyn_, 0))) {
                xa_gtyp_strict_pid_or_erased_p(da, tail(ks), dyn_, true)
            } else {
                None
            }
        } else {
            xa_gtyp_strict_pid_or_erased_p(da, tail(ks), dyn_, any_hit)
        }
    }
}

/// Explicit-stack walk detecting `--strict-types` typed-pid erasure into bare `pid` across direct calls, containers,
/// `values`, `tuple`/`vec`/`h`, `or`, and contravariant `fn` parameters (closing `M12`/`M40` generic `(fn (a) a)`
/// closures instantiated on `(self)` as well as higher-order contravariant erasure).
pub fn xa_gtyp_strict_pid_bare_erasure_loop(stk: Val, dyn_: Val, n: Val) -> Val {
    if (stk.is_none() || (n > xa_gtyp_size_lim())) {
        None
    } else {
        let pr = head(stk);
        let rem = tail(stk);
        let subst = head(dyn_);
        let da = xa_gtyp_deref(head(pr), subst);
        let dk = xa_gtyp_deref(tail(pr), subst);
        if (da.is_none() || dk.is_none()) {
            xa_gtyp_strict_pid_bare_erasure_loop(rem, dyn_, (n + 1))
        } else if ((dk == "pid") && al_truthy(&(xa_gtyp_type_has_typed_pid_p(da, subst)))) {
            true
        } else if (pairp(dk) && (head(dk) == "?")) {
            xa_gtyp_strict_pid_bare_erasure_loop(cons(cons((if (pairp(da) && (head(da) == "?")) { nth(1, da) } else { da }), nth(1, dk)), rem), dyn_, (n + 1))
        } else if (pairp(da) && (head(da) == "?")) {
            xa_gtyp_strict_pid_bare_erasure_loop(cons(cons(nth(1, da), dk), rem), dyn_, (n + 1))
        } else if al_truthy(&(xa_gtyp_or_p(da))) {
            xa_gtyp_strict_pid_bare_erasure_loop(xa_air_opt_kd_add_ref_aliases(nth(1, da), dk, rem), dyn_, (n + 1))
        } else if al_truthy(&(xa_gtyp_or_p(dk))) {
            if (al_truthy(&(xa_gtyp_type_has_typed_pid_p(da, subst))) &&
                al_truthy(&(xa_gtyp_strict_pid_or_erased_p(da, nth(1, dk), dyn_, None)))) {
                true
            } else {
                xa_gtyp_strict_pid_bare_erasure_loop(rem, dyn_, (n + 1))
            }
        } else if ((!pairp(da)) || (!pairp(dk))) {
            xa_gtyp_strict_pid_bare_erasure_loop(rem, dyn_, (n + 1))
        } else if ((head(da) == "fn") &&
            (head(dk) == "fn") &&
            (xa_list_len(nth(1, da)) == xa_list_len(nth(1, dk)))) {
            xa_gtyp_strict_pid_bare_erasure_loop(cons(cons(nth(2, da), nth(2, dk)), xa_gtyp_push_pairs(nth(1, dk), nth(1, da), rem)), dyn_, (n + 1))
        } else if ((head(da) == "values") &&
            (head(dk) == "values") &&
            (xa_list_len(nth(1, da)) == xa_list_len(nth(1, dk)))) {
            xa_gtyp_strict_pid_bare_erasure_loop(xa_gtyp_push_pairs(nth(1, da), nth(1, dk), rem), dyn_, (n + 1))
        } else if (((head(da) == "g") || (head(da) == "m")) &&
            ((head(dk) == "g") || (head(dk) == "m")) &&
            (nth(1, da) == nth(1, dk)) &&
            (xa_list_len(nth(2, da)) == xa_list_len(nth(2, dk)))) {
            xa_gtyp_strict_pid_bare_erasure_loop(xa_gtyp_push_pairs(nth(2, da), nth(2, dk), rem), dyn_, (n + 1))
        } else if ((head(dk) == "g") && (nth(1, dk) == "tuple") && (head(da) == "h") && (nth(1, da) == "vec")) {
            let lits = xa_nth_safe(2, da);
            let es = nth(2, dk);
            xa_gtyp_strict_pid_bare_erasure_loop(if (pairp(lits) && (xa_list_len(lits) == xa_list_len(es))) {
                xa_gtyp_push_pairs(lits, es, rem)
            } else {
                rem
            }, dyn_, (n + 1))
        } else if ((head(dk) == "g") && (nth(1, dk) == "tuple") && (head(da) == "g") && (nth(1, da) == "vec")) {
            let lits = xa_nth_safe(3, da);
            let es = nth(2, dk);
            xa_gtyp_strict_pid_bare_erasure_loop((if (pairp(lits) && (xa_list_len(lits) == xa_list_len(es))) { xa_gtyp_push_pairs(lits, es, rem) } else { (if pairp(nth(2, da)) { xa_trdyn_push_ms(head(nth(2, da)), es, rem) } else { rem }) }), dyn_, (n + 1))
        } else if ((head(dk) == "g") &&
            (nth(1, dk) == "vec") &&
            (xa_list_len(nth(2, dk)) == 1) &&
            (head(da) == "g") &&
            (nth(1, da) == "tuple")) {
            xa_gtyp_strict_pid_bare_erasure_loop(xa_air_opt_kd_add_ref_aliases(nth(2, da), head(nth(2, dk)), rem), dyn_, (n + 1))
        } else if ((head(dk) == "g") &&
            ((nth(1, dk) == "vec") || (nth(1, dk) == "list")) &&
            (xa_list_len(nth(2, dk)) == 1) &&
            (head(da) == "h") &&
            (nth(1, da) == nth(1, dk)) &&
            pairp(xa_nth_safe(2, da))) {
            xa_gtyp_strict_pid_bare_erasure_loop(xa_air_opt_kd_add_ref_aliases(nth(2, da), head(nth(2, dk)), rem), dyn_, (n + 1))
        } else if ((head(dk) == "g") &&
            (nth(1, dk) == "list") &&
            (xa_list_len(nth(2, dk)) == 1) &&
            (head(da) == "g") &&
            (nth(1, da) == "pair") &&
            (xa_list_len(nth(2, da)) == 2)) {
            xa_gtyp_strict_pid_bare_erasure_loop(cons(cons(nth(0, nth(2, da)), nth(0, nth(2, dk))), cons(cons(nth(1, nth(2, da)), dk), rem)), dyn_, (n + 1))
        } else if ((head(dk) == "g") &&
            (nth(1, dk) == "pair") &&
            (xa_list_len(nth(2, dk)) == 2) &&
            (head(da) == "g") &&
            (nth(1, da) == "list") &&
            (xa_list_len(nth(2, da)) == 1)) {
            xa_gtyp_strict_pid_bare_erasure_loop(cons(cons(nth(0, nth(2, da)), nth(0, nth(2, dk))), cons(cons(da, nth(1, nth(2, dk))), rem)), dyn_, (n + 1))
        } else {
            xa_gtyp_strict_pid_bare_erasure_loop(rem, dyn_, (n + 1))
        }
    }
}

/// Under `--strict-types`, rejects passing a typed `(pid M)` (or a container/closure carrying one) into a non-builtin
/// function or closure parameter of bare `pid` (or contravariantly passing `(fn (pid) ...)` where `(fn ((pid M)) ...)`
/// is expected).
pub fn xa_gtyp_strict_pid_chk_erasure(hn: Val, args: Val, exps: Val, state: Val, dyn_: Val) -> Val {
    if (state[10].is_none() || args.is_none() || exps.is_none()) {
        true
    } else {
        let ta = head(args);
        let tk = head(exps);
        if ((!ta.is_none()) &&
            (!tk.is_none()) &&
            al_truthy(&(xa_gtyp_strict_pid_bare_erasure_loop(vec![cons(ta, tk)], dyn_, 0)))) {
            panic!("{}", concat("Type error in ", concat(state[0], concat(": argument to ", concat(hn, concat(" expected ", concat(xa_gtyp_fmt_eval(tk, head(dyn_), None), concat(", got ", xa_gtyp_fmt_eval(ta, head(dyn_), None)))))))));
        } else {
            xa_gtyp_strict_pid_chk_erasure(hn, tail(args), tail(exps), state, dyn_)
        }
    }
}

/// Explicit-stack walk testing whether an expected type contains a non-covariant container/nominal (`(pid M)`,
/// `(map K V)`, `(pair A B)`, `(future T)`, or a generic user type with an invariant/contravariant position) or a
/// function type directly or wrapped in `(? ...)`, `(list ...)`, `(vec ...)`, `(pvec ...)`, `(or ...)`, or `(values ...)`.
pub fn xa_gtyp_has_inv_container_loop(stk: Val, subst: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let d = xa_gtyp_deref(head(stk), subst);
        let rem = tail(stk);
        if (!pairp(d)) {
            xa_gtyp_has_inv_container_loop(rem, subst)
        } else if ((head(d) == "g") || (head(d) == "m")) {
            if (stringp(nth(1, d)) &&
                al_truthy(&(xa_gtyp_has_noncov_pos_p(nth(1, d), xa_gtyp_inv_mode(nth(1, d)), 0, xa_list_len(nth(2, d)), subst)))) {
                true
            } else {
                xa_gtyp_has_inv_container_loop(xa_rev_prepend(nth(2, d), rem), subst)
            }
        } else if (head(d) == "fn") {
            true
        } else if ((head(d) == "?") && pairp(tail(d))) {
            xa_gtyp_has_inv_container_loop(cons(nth(1, d), rem), subst)
        } else if al_truthy(&(xa_gtyp_or_p(d))) {
            xa_gtyp_has_inv_container_loop(xa_rev_prepend(nth(1, d), rem), subst)
        } else if ((head(d) == "values") && pairp(tail(d))) {
            xa_gtyp_has_inv_container_loop(xa_rev_prepend(nth(1, d), rem), subst)
        } else {
            xa_gtyp_has_inv_container_loop(rem, subst)
        }
    }
}

/// Tests whether expected type `tk` contains an invariant/contravariant container or function parameter.
pub fn xa_gtyp_has_inv_container_p(tk: Val, subst: Val) -> Val {
    xa_gtyp_has_inv_container_loop(vec![tk], subst)
}

/// Stably partitions parallel `(args, exps)` so every argument whose expected type contains a non-covariant container
/// precedes the remaining arguments, returning `(reordered-args . reordered-exps)`.
pub fn xa_gtyp_partition_inv_args(args: Val, exps: Val, subst: Val, inv_a: Val, inv_e: Val, rest_a: Val, rest_e: Val) -> Val {
    if (args.is_none() || exps.is_none()) {
        cons(
            xa_rev_prepend(inv_a, xa_append_fast(reverse(rest_a), args)),
            xa_rev_prepend(inv_e, xa_append_fast(reverse(rest_e), exps))
        )
    } else if al_truthy(&(xa_gtyp_has_inv_container_p(head(exps), subst))) {
        xa_gtyp_partition_inv_args(tail(args), tail(exps), subst, cons(head(args), inv_a), cons(head(exps), inv_e), rest_a, rest_e)
    } else {
        xa_gtyp_partition_inv_args(tail(args), tail(exps), subst, inv_a, inv_e, cons(head(args), rest_a), cons(head(exps), rest_e))
    }
}

/// Explicit-stack walk testing whether any dereferenced node of a type term is a typed actor handle `("g" "pid" ...)`
/// or a user nominal in `" ?pidnoms"` whose declared fields transitively carry one, descending into heterogeneous
/// literal lists `("h" C lits)` and `"g" "vec"` literal element lists as well.
pub fn xa_gtyp_type_has_typed_pid_loop(stk: Val, subst: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let d = xa_gtyp_deref(head(stk), subst);
        let rem = tail(stk);
        if d.is_none() {
            xa_gtyp_type_has_typed_pid_loop(rem, subst)
        } else if stringp(d) {
            if al_truthy(&(xa_gtyp_nom_pid_p(d, subst))) {
                true
            } else {
                xa_gtyp_type_has_typed_pid_loop(rem, subst)
            }
        } else if (!pairp(d)) {
            xa_gtyp_type_has_typed_pid_loop(rem, subst)
        } else if ((head(d) == "g") && (nth(1, d) == "pid")) {
            true
        } else if ((head(d) == "g") || (head(d) == "m")) {
            if al_truthy(&(xa_gtyp_nom_pid_p(d, subst))) {
                true
            } else {
                let s1 = xa_rev_prepend(nth(2, d), rem);
                let lits = xa_nth_safe(3, d);
                let s2 = (if pairp(lits) { xa_rev_prepend(lits, s1) } else { s1 });
                xa_gtyp_type_has_typed_pid_loop(s2, subst)
            }
        } else if (head(d) == "h") {
            let lits = xa_nth_safe(2, d);
            xa_gtyp_type_has_typed_pid_loop((if pairp(lits) { xa_rev_prepend(lits, rem) } else { rem }), subst)
        } else if ((head(d) == "?") && pairp(tail(d))) {
            xa_gtyp_type_has_typed_pid_loop(cons(nth(1, d), rem), subst)
        } else if al_truthy(&(xa_gtyp_or_p(d))) {
            xa_gtyp_type_has_typed_pid_loop(xa_rev_prepend(nth(1, d), rem), subst)
        } else if al_truthy(&(xa_gtyp_vn_p(d))) {
            xa_gtyp_type_has_typed_pid_loop(cons(nth(2, d), rem), subst)
        } else if ((head(d) == "u") && pairp(tail(tail(d)))) {
            xa_gtyp_type_has_typed_pid_loop(cons(nth(1, d), cons(nth(2, d), rem)), subst)
        } else if ((head(d) == "fn") && pairp(tail(tail(d)))) {
            xa_gtyp_type_has_typed_pid_loop(cons(nth(2, d), xa_rev_prepend(nth(1, d), rem)), subst)
        } else if ((head(d) == "values") && pairp(tail(d))) {
            xa_gtyp_type_has_typed_pid_loop(xa_rev_prepend(nth(1, d), rem), subst)
        } else {
            xa_gtyp_type_has_typed_pid_loop(rem, subst)
        }
    }
}

/// Explicit-stack walk testing whether any dereferenced node of a type term is the bare untyped `pid` of `self`,
/// `spawn` and `make-pid` (see `xa-gtyp-type-has-typed-pid-loop`).
pub fn xa_gtyp_type_has_bare_pid_loop(stk: Val, subst: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let d = xa_gtyp_deref(head(stk), subst);
        let rem = tail(stk);
        if (d == "pid") {
            true
        } else if (!pairp(d)) {
            xa_gtyp_type_has_bare_pid_loop(rem, subst)
        } else if ((head(d) == "g") || (head(d) == "m")) {
            let s1 = xa_rev_prepend(nth(2, d), rem);
            let lits = xa_nth_safe(3, d);
            let s2 = (if pairp(lits) { xa_rev_prepend(lits, s1) } else { s1 });
            xa_gtyp_type_has_bare_pid_loop(s2, subst)
        } else if (head(d) == "h") {
            let lits = xa_nth_safe(2, d);
            xa_gtyp_type_has_bare_pid_loop((if pairp(lits) { xa_rev_prepend(lits, rem) } else { rem }), subst)
        } else if ((head(d) == "?") && pairp(tail(d))) {
            xa_gtyp_type_has_bare_pid_loop(cons(nth(1, d), rem), subst)
        } else if al_truthy(&(xa_gtyp_or_p(d))) {
            xa_gtyp_type_has_bare_pid_loop(xa_rev_prepend(nth(1, d), rem), subst)
        } else if al_truthy(&(xa_gtyp_vn_p(d))) {
            xa_gtyp_type_has_bare_pid_loop(cons(nth(2, d), rem), subst)
        } else if ((head(d) == "u") && pairp(tail(tail(d)))) {
            xa_gtyp_type_has_bare_pid_loop(cons(nth(1, d), cons(nth(2, d), rem)), subst)
        } else if ((head(d) == "fn") && pairp(tail(tail(d)))) {
            xa_gtyp_type_has_bare_pid_loop(cons(nth(2, d), xa_rev_prepend(nth(1, d), rem)), subst)
        } else if ((head(d) == "values") && pairp(tail(d))) {
            xa_gtyp_type_has_bare_pid_loop(xa_rev_prepend(nth(1, d), rem), subst)
        } else {
            xa_gtyp_type_has_bare_pid_loop(rem, subst)
        }
    }
}

/// True iff type term `t0` contains the bare untyped `pid` anywhere inside it.
pub fn xa_gtyp_type_has_bare_pid_p(t0: Val, subst: Val) -> Val {
    xa_gtyp_type_has_bare_pid_loop(vec![t0], subst)
}

/// Fast predicate returning true iff type term `t0` contains a typed `(pid M)` anywhere inside it or in a nominal's fields.
pub fn xa_gtyp_type_has_typed_pid_p(t0: Val, subst: Val) -> Val {
    let d = xa_gtyp_deref(t0, subst);
    if d.is_none() {
        None
    } else if stringp(d) {
        xa_gtyp_nom_pid_p(d, subst)
    } else if (!pairp(d)) {
        None
    } else {
        xa_gtyp_type_has_typed_pid_loop(vec![d], subst)
    }
}

/// Explicit-stack walk testing whether any dereferenced node of a type term is a rigid type parameter `("tp" ...)`.
pub fn xa_gtyp_type_has_tp_loop(stk: Val, subst: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let d = xa_gtyp_deref(head(stk), subst);
        let rem = tail(stk);
        if (!pairp(d)) {
            xa_gtyp_type_has_tp_loop(rem, subst)
        } else if (head(d) == "tp") {
            true
        } else if ((head(d) == "g") || (head(d) == "m")) {
            let s1 = xa_rev_prepend(nth(2, d), rem);
            let lits = xa_nth_safe(3, d);
            let s2 = (if pairp(lits) { xa_rev_prepend(lits, s1) } else { s1 });
            xa_gtyp_type_has_tp_loop(s2, subst)
        } else if (head(d) == "h") {
            let lits = xa_nth_safe(2, d);
            xa_gtyp_type_has_tp_loop((if pairp(lits) { xa_rev_prepend(lits, rem) } else { rem }), subst)
        } else if ((head(d) == "?") && pairp(tail(d))) {
            xa_gtyp_type_has_tp_loop(cons(nth(1, d), rem), subst)
        } else if al_truthy(&(xa_gtyp_or_p(d))) {
            xa_gtyp_type_has_tp_loop(xa_rev_prepend(nth(1, d), rem), subst)
        } else if al_truthy(&(xa_gtyp_vn_p(d))) {
            xa_gtyp_type_has_tp_loop(cons(nth(2, d), rem), subst)
        } else if ((head(d) == "u") && pairp(tail(tail(d)))) {
            xa_gtyp_type_has_tp_loop(cons(nth(1, d), cons(nth(2, d), rem)), subst)
        } else if ((head(d) == "fn") && pairp(tail(tail(d)))) {
            xa_gtyp_type_has_tp_loop(cons(nth(2, d), xa_rev_prepend(nth(1, d), rem)), subst)
        } else if ((head(d) == "values") && pairp(tail(d))) {
            xa_gtyp_type_has_tp_loop(xa_rev_prepend(nth(1, d), rem), subst)
        } else {
            xa_gtyp_type_has_tp_loop(rem, subst)
        }
    }
}

/// True iff type term `t0` contains a rigid type parameter `("tp" ...)` anywhere inside it.
pub fn xa_gtyp_type_has_tp_p(t0: Val, subst: Val) -> Val {
    let d = xa_gtyp_deref(t0, subst);
    if (!pairp(d)) {
        None
    } else {
        xa_gtyp_type_has_tp_loop(vec![d], subst)
    }
}

/// Joins two compatible types `d1` and `d2` after unification, preserving typed `(pid M)` protocols recursively across
/// nested containers under `--strict-types` (`strict-p`) instead of letting bare `pid` overwrite them; falls back to
/// `fb` with bottom slots filled from the partner (`xa-gtyp-bot-keep`) when `strict-p` is off or neither side mentions
/// a typed pid.
pub fn xa_gtyp_strict_pid_merge2(d1: Val, d2: Val, fb: Val, dyn_: Val, strict_p: Val) -> Val {
    let fb1 = (if (fb == d2) { xa_gtyp_bot_keep(d1, fb, head(dyn_)) } else { (if (fb == d1) { xa_gtyp_bot_keep(d2, fb, head(dyn_)) } else { xa_gtyp_bot_keep(d1, xa_gtyp_bot_keep(d2, fb, head(dyn_)), head(dyn_)) }) });
    if (al_truthy(&(strict_p)) &&
        (al_truthy(&(xa_gtyp_type_has_typed_pid_p(d1, head(dyn_)))) ||
            al_truthy(&(xa_gtyp_type_has_typed_pid_p(d2, head(dyn_)))))) {
        let jr = xa_gtyp_join_eval(d1, d2, None, dyn_, 0, true);
        if head(jr).is_none() {
            cons(fb1, dyn_)
        } else {
            cons(xa_gtyp_resolve_eval(head(jr), head(tail(jr)), None), tail(jr))
        }
    } else {
        cons(fb1, dyn_)
    }
}

/// Tests for the bare untyped `pid` (the type of `self`, `spawn` and `make-pid` results) or its nullable `(? pid)`.
pub fn xa_gtyp_bare_pid_p(d: Val) -> Val {
    ((d == "pid") || (pairp(d) && ((head(d) == "?") && (pairp(tail(d)) && (nth(1, d) == "pid")))))
}

/// True when a join meets a bare `pid` and a typed pid, a closed union of typed pids or a nullable one, in either
/// order: the gradual unification of the two takes whichever side comes last, which can drop the typed protocol.
pub fn xa_gtyp_pid_gradual_pair_p(d1: Val, d2: Val) -> Val {
    al_or(
        (if al_truthy(&(xa_gtyp_bare_pid_p(d1))) { xa_gtyp_typed_pids_p(d2) } else { None }),
        || (if al_truthy(&(xa_gtyp_bare_pid_p(d2))) { xa_gtyp_typed_pids_p(d1) } else { None })
    )
}

/// `--strict-types` join of an `xa-gtyp-pid-gradual-pair-p` pair: the typed side, nullable when the bare side is,
/// so a container mixing a typed pid with `(self)` still checks every `send` read back out of it against the protocol.
pub fn xa_gtyp_pid_strict_join(d1: Val, d2: Val) -> Val {
    let d1_typed = xa_gtyp_typed_pids_p(d1);
    let typed = (if al_truthy(&(d1_typed)) { d1 } else { d2 });
    let bare = (if al_truthy(&(d1_typed)) { d2 } else { d1 });
    if pairp(bare) {
        xa_gtyp_mk_opt_k(typed, true)
    } else {
        typed
    }
}

/// Resolve a literal slot read `(vec-ref|at target idx)` (`idx >= 1`) against struct/ADT metadata or match-narrowed
/// variant field types, falling back to `xa-gtyp-eval-vecref-prim` for primitive containers.
pub fn xa_gtyp_eval_vecref_slot(hn: Val, arg0: Val, idx: Val, t0: Val, args_orig: Val, arg_vals: Val, env: Val, st0: Val, state: Val, dyn_: Val) -> Val {
    let dyn1 = xa_gtyp_chk_arg_pairs(hn, vec![nth(1, arg_vals)], vec!["i64"], state, dyn_);
    let vhit = if (symbolp(arg0) && (!tail(env).is_none())) {
        xa_avl_get(arg0.to_string(), tail(env))
    } else {
        None
    };
    if ((!vhit.is_none()) && (idx <= xa_list_len(tail(vhit)))) {
        cons(nth((idx - 1), tail(vhit)), dyn1)
    } else if (pairp(t0) && (head(t0) == "g")) {
        let tm = xa_sb_get_val(concat(" ?typmeta:", nth(1, t0)), st0);
        if tm.is_none() {
            cons(None, dyn1)
        } else if (nth(3, tm)).is_none() {
            let rawfields = nth(2, tm);
            if (idx <= xa_list_len(rawfields)) {
                let tmap = xa_ta_bind_submap(nth(1, tm), nth(2, t0), None);
                cons(xa_gtyp_raw_eval(nth((idx - 1), rawfields), tmap, st0, None), dyn1)
            } else {
                cons((if al_truthy(&(state[10])) { "__unk__" } else { None }), dyn1)
            }
        } else {
            let tmap = xa_ta_bind_submap(nth(1, tm), nth(2, t0), None);
            xa_gtyp_adt_const_slot(nth(2, tm), idx, tmap, st0, state, dyn1)
        }
    } else if (stringp(t0) && al_truthy(&(xa_typ_is_struct_p(t0)))) {
        let tm = xa_sb_get_val(
            concat(" ?typmeta:", (&t0[7..t0.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)),
            st0
        );
        if ((!tm.is_none()) && (nth(3, tm)).is_none() && (idx <= xa_list_len(nth(2, tm)))) {
            cons(xa_gtyp_raw_eval(nth((idx - 1), nth(2, tm)), xa_gtyp_tm_own_tmap(tm), st0, None), dyn1)
        } else if ((!tm.is_none()) && al_truthy(&(nth(3, tm)))) {
            xa_gtyp_adt_const_slot(nth(2, tm), idx, xa_gtyp_tm_own_tmap(tm), st0, state, dyn1)
        } else if ((!tm.is_none()) && al_truthy(&(state[10]))) {
            cons("__unk__", dyn1)
        } else {
            xa_gtyp_nom_at_type(t0, idx, tm, st0, dyn1)
        }
    } else if al_truthy(&(xa_gtyp_or_p(t0))) {
        xa_gtyp_eval_vecref_or(hn, nth(1, t0), t0, idx, args_orig, arg_vals, env, state, dyn1)
    } else {
        xa_gtyp_vecref_neg_chk(hn, t0, idx, state, xa_gtyp_eval_vecref_prim(t0, dyn1))
    }
}

/// Joins a non-empty list of element types via `xa-gtyp-join2-strict` so `append` over typed pids or rigid type
/// parameters preserves their union under `--strict-types` instead of falling back to untyped `("h" "list")`.
pub fn xa_gtyp_append_join_strict(xs: Val, acc: Val, dyn_: Val) -> Val {
    if xs.is_none() {
        cons(acc, dyn_)
    } else {
        let jr = xa_gtyp_join2_strict(acc, head(xs), dyn_, true);
        if head(jr).is_none() {
            cons(None, tail(jr))
        } else {
            xa_gtyp_append_join_strict(tail(xs), head(jr), tail(jr))
        }
    }
}

/// Collects element types from `append` operands that are typed lists `("g" "list" (E))`, heterogeneous list literals
/// `("h" "list" lits)`, proper `("g" "pair" ...)` spines, `pairp`/`null`-refined rigid type parameters, or `"nil"`,
/// returning `(elems . t)` when any element carries a typed `(pid M)`, rigid `("tp" ...)`, nominal newtype, or function
/// type under `--strict-types`, else `nil`.
pub fn xa_gtyp_append_strict_elems(xs: Val, subst: Val, acc: Val, has_strict: Val) -> Val {
    if xs.is_none() {
        if al_truthy(&(has_strict)) {
            cons(reverse(acc), true)
        } else {
            None
        }
    } else {
        let d = xa_gtyp_deref(head(xs), subst);
        if ((d == "nil") || (d == "__err__") || (xa_gtyp_tp_ref_kind(d) == "nil")) {
            xa_gtyp_append_strict_elems(tail(xs), subst, acc, has_strict)
        } else if (xa_gtyp_tp_ref_kind(d) == "pair") {
            xa_gtyp_append_strict_elems(tail(xs), subst, cons(xa_gtyp_tp_elem(d, "#e"), acc), true)
        } else if (pairp(d) && (head(d) == "g") && (nth(1, d) == "list") && (xa_list_len(nth(2, d)) == 1)) {
            let el = head(nth(2, d));
            xa_gtyp_append_strict_elems(tail(xs), subst, cons(el, acc), if al_truthy(&(has_strict)) {
                has_strict
            } else {
                al_or(xa_gtyp_strict_keep_val_p(el, subst), || xa_gtyp_type_has_tp_p(el, subst))
            })
        } else if (pairp(d) && (head(d) == "h") && (nth(1, d) == "list") && pairp(xa_nth_safe(2, d))) {
            let lits = xa_nth_safe(2, d);
            xa_gtyp_append_strict_elems(tail(xs), subst, xa_rev_prepend(lits, acc), if al_truthy(&(has_strict)) {
                has_strict
            } else {
                al_or(xa_gtyp_strict_any_keep_p(lits, subst), || xa_gtyp_any_tp_p(lits, subst))
            })
        } else if (pairp(d) && (head(d) == "g") && (nth(1, d) == "pair") && (xa_list_len(nth(2, d)) == 2)) {
            let sp = xa_gtyp_pair_spine(d, subst, None);
            let es = head(sp);
            let tl = tail(sp);
            let all = (if (tl == "nil") { es } else { (if (pairp(tl) && (head(tl) == "g") && (nth(1, tl) == "list") && (xa_list_len(nth(2, tl)) == 1)) { cons(head(nth(2, tl)), es) } else { (if (pairp(tl) && (head(tl) == "h") && (nth(1, tl) == "list") && pairp(xa_nth_safe(2, tl))) { xa_append_fast(xa_nth_safe(2, tl), es) } else { (if (xa_gtyp_tp_ref_kind(tl) == "pair") { cons(xa_gtyp_tp_elem(tl, "#e"), es) } else { None }) }) }) });
            if all.is_none() {
                None
            } else {
                xa_gtyp_append_strict_elems(tail(xs), subst, xa_rev_prepend(all, acc), if al_truthy(&(has_strict)) {
                    has_strict
                } else {
                    al_or(xa_gtyp_strict_any_keep_p(all, subst), || xa_gtyp_any_tp_p(all, subst))
                })
            }
        } else {
            None
        }
    }
}

/// Repeats `x` `n` times into a list tail-recursively.
pub fn xa_gtyp_repeat_val(n: Val, x: Val, acc: Val) -> Val {
    if (n <= 0) {
        acc
    } else {
        xa_gtyp_repeat_val((n - 1), x, cons(x, acc))
    }
}

/// Drops the first `n` elements of `xs` tail-recursively.
pub fn xa_gtyp_drop_n(n: Val, xs: Val) -> Val {
    if ((n <= 0) || xs.is_none()) {
        xs
    } else {
        xa_gtyp_drop_n((n - 1), tail(xs))
    }
}

/// Evaluates a list of AST expressions under `env`/`state`/`dyn`, returning `(types . dyn')`.
pub fn xa_gtyp_eval_exprs(xs: Val, env: Val, state: Val, dyn_: Val, acc: Val) -> Val {
    if xs.is_none() {
        cons(reverse(acc), dyn_)
    } else {
        let er = xa_gtyp_eval(head(xs), env, None, state, dyn_);
        xa_gtyp_eval_exprs(tail(xs), env, state, tail(er), cons(head(er), acc))
    }
}

/// Peels nested `("g" "pair" (A B))` cells off an `apply` tail argument to recover `rem-n` positional argument types,
/// returning `nil` when the tail structure does not match `rem-n`.
pub fn xa_gtyp_apply_peel_pairs(t0: Val, rem_n: Val, subst: Val, acc: Val) -> Val {
    let d = xa_gtyp_deref(t0, subst);
    if ((rem_n == 0) && (d == "nil")) {
        reverse(acc)
    } else if ((rem_n > 0) &&
        pairp(d) &&
        (head(d) == "g") &&
        (nth(1, d) == "pair") &&
        (xa_list_len(nth(2, d)) == 2)) {
        xa_gtyp_apply_peel_pairs(nth(1, nth(2, d)), (rem_n - 1), subst, cons(nth(0, nth(2, d)), acc))
    } else if (pairp(d) && (head(d) == "g") && (nth(1, d) == "list") && (xa_list_len(nth(2, d)) == 1)) {
        xa_append_fast(reverse(acc), xa_gtyp_repeat_val(rem_n, head(nth(2, d)), None))
    } else {
        None
    }
}

/// Explicit-worklist extractor yielding `(elem-type . dyn')` for an `apply` spread tail across lists, heterogeneous
/// lists, proper pair spines, nullable lists, and unions of lists; returns `(nil . dyn')` if any member has unknown elements.
// local
fn xa_gtyp_apply_spread_loop(stk: Val, state: Val, dyn_: Val, acc: Val, n: Val) -> Val {
    if stk.is_none() {
        if acc.is_none() {
            cons(None, dyn_)
        } else {
            xa_gtyp_close_or_join(reverse(acc), state, dyn_)
        }
    } else if (n <= 0) {
        cons(None, dyn_)
    } else {
        let d = xa_gtyp_deref(head(stk), head(dyn_));
        let rem = tail(stk);
        if (d == "nil") {
            xa_gtyp_apply_spread_loop(rem, state, dyn_, acc, (n - 1))
        } else if (pairp(d) && (head(d) == "g") && (nth(1, d) == "list") && (xa_list_len(nth(2, d)) == 1)) {
            xa_gtyp_apply_spread_loop(rem, state, dyn_, cons(head(nth(2, d)), acc), (n - 1))
        } else if (pairp(d) && (head(d) == "h") && (nth(1, d) == "list")) {
            let r = xa_gtyp_hlist_elem(xa_nth_safe(2, d), state, dyn_);
            if head(r).is_none() {
                cons(None, tail(r))
            } else {
                xa_gtyp_apply_spread_loop(rem, state, tail(r), cons(head(r), acc), (n - 1))
            }
        } else if (pairp(d) && (head(d) == "g") && (nth(1, d) == "pair") && (xa_list_len(nth(2, d)) == 2)) {
            let es = xa_gtyp_pair_elems(d, state, head(dyn_));
            if pairp(es).is_none() {
                cons(None, dyn_)
            } else {
                xa_gtyp_apply_spread_loop(rem, state, dyn_, xa_rev_prepend(es, acc), (n - 1))
            }
        } else if (pairp(d) && (head(d) == "?") && pairp(tail(d))) {
            xa_gtyp_apply_spread_loop(cons(nth(1, d), rem), state, dyn_, acc, (n - 1))
        } else if al_truthy(&(xa_gtyp_or_p(d))) {
            xa_gtyp_apply_spread_loop(xa_rev_prepend(nth(1, d), rem), state, dyn_, acc, (n - 1))
        } else {
            cons(None, dyn_)
        }
    }
}

/// Returns `(list arg-types orig-exprs dyn)` when `rem-vals` has a statically known wrong arity for `want`, else `nil`.
// local
fn xa_gtyp_apply_bad_arity(want: Val, rem_vals: Val, rem_orig: Val, env: Val, state: Val, dyn_: Val) -> Val {
    if rem_vals.is_none() {
        None
    } else {
        let sv = xa_air_rt_s_split_last(rem_vals, None);
        let pvals = head(sv);
        let lval = tail(sv);
        let so = (if pairp(rem_orig) { xa_air_rt_s_split_last(rem_orig, None) } else { cons(None, None) });
        let porig = head(so);
        let lorig = tail(so);
        let npre = xa_list_len(pvals);
        let dlval = xa_gtyp_deref(lval, head(dyn_));
        if (npre > want) {
            vec![pvals, porig, dyn_]
        } else if (lorig.is_none() ||
            (dlval == "nil") ||
            (pairp(lorig) &&
                (head(lorig) == sym("quote")) &&
                pairp(tail(lorig)) &&
                (nth(1, lorig)).is_none())) {
            if (npre == want) {
                None
            } else {
                vec![pvals, porig, dyn_]
            }
        } else if (pairp(lorig) &&
            symbolp(head(lorig)) &&
            (xa_bi_name(head(lorig).to_string()) == "list") &&
            al_truthy(&(xa_gtyp_builtin_head_p(head(lorig).to_string(), env, state)))) {
            let telems = tail(lorig);
            if ((npre + xa_list_len(telems)) == want) {
                None
            } else {
                let er = xa_gtyp_eval_exprs(telems, env, state, dyn_, None);
                vec![xa_append_fast(pvals, head(er)), xa_append_fast(porig, telems), tail(er)]
            }
        } else if (pairp(dlval) &&
            (head(dlval) == "g") &&
            (nth(1, dlval) == "pair") &&
            (xa_list_len(nth(2, dlval)) == 2)) {
            let spn = xa_gtyp_pair_spine(dlval, head(dyn_), None);
            if ((tail(spn) == "nil") && (!((npre + xa_list_len(head(spn))) == want))) {
                vec![xa_append_fast(pvals, head(spn)), None, dyn_]
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// 6-arg entry point of `xa-gtyp-apply-args-opt` with `spread-p = nil` (for `strict-pid` and `vecn` callers).
pub fn xa_gtyp_apply_args(ft: Val, rem_vals: Val, rem_orig: Val, env: Val, state: Val, dyn_: Val) -> Val {
    xa_gtyp_apply_args_opt(ft, rem_vals, rem_orig, env, state, dyn_, None)
}

/// Reconstructs positional `(arg-types orig-exprs dyn' exact-p)` for `(apply fn prefix... tail)` against callee type
/// `ft` when `tail` is `nil`, a literal `(list ...)`, a typed/heterogeneous/union list (when `spread-p` is set), or a
/// `(pair ...)` chain; falls back to `ft`'s parameter types (`exact-p = nil`) on unknown tail shapes so
/// `xa-gtyp-chk-apply-claims` still binds open vars.
pub fn xa_gtyp_apply_args_opt(ft: Val, rem_vals: Val, rem_orig: Val, env: Val, state: Val, dyn_: Val, spread_p: Val) -> Val {
    let fps = nth(1, ft);
    if rem_vals.is_none() {
        vec![fps, None, dyn_, None]
    } else {
        let want = xa_list_len(fps);
        let sp = state[10];
        let sv = xa_air_rt_s_split_last(rem_vals, None);
        let pvals = head(sv);
        let lval = tail(sv);
        let so = (if pairp(rem_orig) { xa_air_rt_s_split_last(rem_orig, None) } else { cons(None, None) });
        let porig = head(so);
        let lorig = tail(so);
        let npre = xa_list_len(pvals);
        let dlval = xa_gtyp_deref(lval, head(dyn_));
        if (lorig.is_none() ||
            (al_truthy(&(sp)) && al_truthy(&(spread_p)) && (dlval == "nil")) ||
            (pairp(lorig) &&
                (head(lorig) == sym("quote")) &&
                pairp(tail(lorig)) &&
                (nth(1, lorig)).is_none())) {
            if (al_truthy(&(sp)) || (npre == want)) {
                vec![pvals, porig, dyn_, true]
            } else {
                vec![fps, None, dyn_, None]
            }
        } else if (pairp(lorig) &&
            symbolp(head(lorig)) &&
            (xa_bi_name(head(lorig).to_string()) == "list") &&
            al_truthy(&(xa_gtyp_builtin_head_p(head(lorig).to_string(), env, state)))) {
            let telems = tail(lorig);
            let nt = xa_list_len(telems);
            if (al_truthy(&(sp)) || ((npre + nt) == want)) {
                let er = xa_gtyp_eval_exprs(telems, env, state, dyn_, None);
                vec![xa_append_fast(pvals, head(er)), xa_append_fast(porig, telems), tail(er), true]
            } else {
                vec![fps, None, dyn_, None]
            }
        } else if (pairp(dlval) &&
            (head(dlval) == "g") &&
            (nth(1, dlval) == "list") &&
            (xa_list_len(nth(2, dlval)) == 1) &&
            (npre <= want)) {
            vec![
                xa_append_fast(pvals, xa_gtyp_repeat_val((want - npre), head(nth(2, dlval)), None)),
                None,
                dyn_,
                true
            ]
        } else if (pairp(dlval) &&
            (head(dlval) == "g") &&
            (nth(1, dlval) == "pair") &&
            (xa_list_len(nth(2, dlval)) == 2) &&
            (npre <= want)) {
            let peeled = xa_gtyp_apply_peel_pairs(dlval, (want - npre), head(dyn_), None);
            if (!peeled.is_none()) {
                vec![xa_append_fast(pvals, peeled), None, dyn_, true]
            } else if (al_truthy(&(sp)) && al_truthy(&(spread_p))) {
                let spn = xa_gtyp_pair_spine(dlval, head(dyn_), None);
                if (tail(spn) == "nil") {
                    vec![xa_append_fast(pvals, head(spn)), None, dyn_, true]
                } else {
                    let sr = xa_gtyp_apply_spread_loop(vec![dlval], state, dyn_, None, 64);
                    if (!head(sr).is_none()) {
                        vec![xa_append_fast(pvals, xa_gtyp_repeat_val((want - npre), head(sr), None)), None, tail(sr), true]
                    } else if (npre > 0) {
                        vec![xa_append_fast(pvals, xa_gtyp_drop_n(npre, fps)), None, tail(sr), None]
                    } else {
                        vec![fps, None, tail(sr), None]
                    }
                }
            } else if ((npre > 0) && (npre <= want)) {
                vec![xa_append_fast(pvals, xa_gtyp_drop_n(npre, fps)), None, dyn_, None]
            } else {
                vec![fps, None, dyn_, None]
            }
        } else if (al_truthy(&(sp)) &&
            al_truthy(&(spread_p)) &&
            (npre <= want) &&
            ((pairp(dlval) && (head(dlval) == "h") && (nth(1, dlval) == "list")) ||
                al_truthy(&(xa_gtyp_or_p(dlval))) ||
                (pairp(dlval) && (head(dlval) == "?") && pairp(tail(dlval))))) {
            let sr = xa_gtyp_apply_spread_loop(vec![dlval], state, dyn_, None, 64);
            if (!head(sr).is_none()) {
                vec![xa_append_fast(pvals, xa_gtyp_repeat_val((want - npre), head(sr), None)), None, tail(sr), true]
            } else if (npre > 0) {
                vec![xa_append_fast(pvals, xa_gtyp_drop_n(npre, fps)), None, tail(sr), None]
            } else {
                vec![fps, None, tail(sr), None]
            }
        } else if ((npre > 0) && (npre <= want)) {
            vec![xa_append_fast(pvals, xa_gtyp_drop_n(npre, fps)), None, dyn_, None]
        } else if (al_truthy(&(sp)) && (npre > want)) {
            vec![pvals, porig, dyn_, true]
        } else {
            vec![fps, None, dyn_, None]
        }
    }
}

/// True when `(apply f ...)` has no prefix arguments and a spread tail statically known to be empty (`nil`, `'()`,
/// `(list)`, or a `null`-refined type parameter).
pub fn xa_gtyp_apply_known_empty_p(rem_vals: Val, rem_orig: Val, env: Val, state: Val, subst: Val) -> Val {
    if (pairp(rem_vals) && tail(rem_vals).is_none()) {
        let d = xa_gtyp_deref(head(rem_vals), subst);
        let lo = (if pairp(rem_orig) { head(rem_orig) } else { None });
        if (d == "nil") {
            true
        } else {
            if (xa_gtyp_tp_ref_kind(d) == "nil") {
                true
            } else {
                if pairp(rem_orig) {
                    if lo.is_none() {
                        true
                    } else {
                        if (pairp(lo) && (head(lo) == sym("quote")) && pairp(tail(lo)) && (nth(1, lo)).is_none()) {
                            true
                        } else {
                            if pairp(lo) {
                                if symbolp(head(lo)) {
                                    if (xa_bi_name(head(lo).to_string()) == "list") {
                                        if al_truthy(&(xa_gtyp_builtin_head_p(head(lo).to_string(), env, state))) {
                                            tail(lo).is_none()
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
                } else {
                    None
                }
            }
        }
    } else {
        None
    }
}

/// True when every member of a union type `ms` is a valid proper-list tail for `apply`/`spawn`/`append`.
pub fn xa_gtyp_proper_list_tail_all_p(ms: Val, subst: Val, strict_p: Val, n: Val) -> Val {
    if ms.is_none() {
        true
    } else if al_truthy(&(xa_gtyp_proper_list_tail_ok_p(head(ms), subst, strict_p, n))) {
        xa_gtyp_proper_list_tail_all_p(tail(ms), subst, strict_p, n)
    } else {
        None
    }
}

/// True when `t0` can be a proper list at runtime (`nil`, `list`, `(list T)`, proper `(pair ...)` spine, `?`/union of
/// proper lists, or gradual unknown/`uv`). Rejects non-lists (`i64`, `str`, `vec`, ...) and dotted pairs `(cons 1 2)`.
pub fn xa_gtyp_proper_list_tail_ok_p(t0: Val, subst: Val, strict_p: Val, n: Val) -> Val {
    if (n <= 0) {
        true
    } else {
        let d = xa_gtyp_deref(t0, subst);
        if (d.is_none() || (d == "__err__") || (d == "list") || (d == "nil") || (d == "pair")) {
            true
        } else if pairp(d).is_none() {
            None
        } else if (head(d) == "uv") {
            true
        } else if ((head(d) == "h") && (nth(1, d) == "list")) {
            true
        } else if (((head(d) == "g") || (head(d) == "m")) && (nth(1, d) == "list")) {
            true
        } else if ((head(d) == "g") && (nth(1, d) == "pair") && (xa_list_len(nth(2, d)) == 2)) {
            xa_gtyp_proper_list_tail_ok_p(nth(1, nth(2, d)), subst, strict_p, (n - 1))
        } else if (head(d) == "?") {
            xa_gtyp_proper_list_tail_ok_p(nth(1, d), subst, strict_p, (n - 1))
        } else if al_truthy(&(xa_gtyp_or_p(d))) {
            xa_gtyp_proper_list_tail_all_p(nth(1, d), subst, strict_p, (n - 1))
        } else if (head(d) == "tp") {
            let rk = xa_gtyp_tp_ref_kind(d);
            if al_truthy(&(strict_p)) {
                ((rk == "nil") || ((rk == "list") || (rk == "pair")))
            } else {
                (rk.is_none() || ((rk == "nil") || ((rk == "list") || (rk == "pair"))))
            }
        } else {
            None
        }
    }
}

/// Validates under `--strict-types` that the final spread argument of `apply` or `spawn` can be a proper list at
/// runtime, rejecting non-lists (`i64`, `str`, `vec`) and improper dotted pairs (`(cons 1 2)`).
pub fn xa_gtyp_chk_apply_tail(hn: Val, rem_vals: Val, state: Val, subst: Val) -> Val {
    if (rem_vals.is_none() || state[10].is_none()) {
        true
    } else {
        let dlval = xa_gtyp_deref(tail(xa_air_rt_s_split_last(rem_vals, None)), subst);
        if al_truthy(&(xa_gtyp_proper_list_tail_ok_p(dlval, subst, true, 64))) {
            true
        } else {
            panic!("{}", concat("Type error in ", concat(state[0], concat(": ", concat(hn, concat(" spread argument must be a typed list under --strict-types, got ", xa_gtyp_fmt_eval(dlval, subst, None)))))));
        }
    }
}

/// Validates that `xa-try`'s argument `ft` is a 0-argument callable (or gradual unknown/unification variable),
/// rejecting non-functions and non-nullary functions so runtime `xa-try expects a 0-arg function` cannot escape.
pub fn xa_gtyp_chk_xatry_thunk(ft: Val, state: Val, subst: Val) -> Val {
    let d = xa_gtyp_deref(ft, subst);
    if (d.is_none() || (d == "fn") || (d == "__err__")) {
        true
    } else if (pairp(d) && (head(d) == "uv")) {
        true
    } else if (pairp(d) && (head(d) == "tp") && (xa_gtyp_tp_ref_kind(d) == "fn")) {
        true
    } else if (pairp(d) && (head(d) == "fn")) {
        if pairp(nth(1, d)) {
            panic!("{}", concat("Type error in ", concat(state[0], concat(": xa-try expects a 0-argument thunk, got ", concat((xa_list_len(nth(1, d))).to_string(), "-arg function")))));
        } else {
            true
        }
    } else {
        panic!("{}", concat("Type error in ", concat(state[0], concat(": xa-try expects a 0-argument thunk, got ", xa_gtyp_fmt_eval(d, subst, None)))));
    }
}

/// Rejects non-list or improper-pair arguments to `append` under `--strict-types` so `(append xs 42)` cannot be typed
/// as a proper `list` and crash downstream `car`/`cdr` with `Expected pair`.
pub fn xa_gtyp_chk_append_args(xs: Val, state: Val, subst: Val) -> Val {
    if (xs.is_none() || state[10].is_none()) {
        true
    } else {
        let d = xa_gtyp_deref(head(xs), subst);
        if al_truthy(&(xa_gtyp_proper_list_tail_ok_p(d, subst, true, 64))) {
            xa_gtyp_chk_append_args(tail(xs), state, subst)
        } else {
            panic!("{}", concat("Type error in ", concat(state[0], concat(": argument to append expected list, got ", xa_gtyp_fmt_eval(d, subst, None)))));
        }
    }
}

/// True when any dereferenced type in `ts` is gradual `any` (`nil`).
pub fn xa_gtyp_any_nil_p(ts: Val, subst: Val) -> Val {
    if ts.is_none() {
        None
    } else if (xa_gtyp_deref(head(ts), subst)).is_none() {
        true
    } else {
        xa_gtyp_any_nil_p(tail(ts), subst)
    }
}

/// Positional `--strict-types` `apply`/`spawn` check covering both monomorphic and generic callees: exact positional
/// lists run `xa-gtyp-call-fn-type` so concrete and repeated-type-parameter mismatches never get swallowed, while
/// generic callees receiving an `any` element run `xa-gtyp-chk-apply-claims` first so open variables absorb opaque `#ap`.
pub fn xa_gtyp_apply_strict_pos(hn: Val, ft0: Val, rem_vals: Val, rem_orig: Val, env: Val, state: Val, dyn_: Val) -> Val {
    let ap = xa_gtyp_apply_args_opt(ft0, rem_vals, rem_orig, env, state, dyn_, true);
    if al_truthy(&(nth(3, ap))) {
        if (al_truthy(&(xa_gtyp_has_uv_ge_p(nth(1, ft0), 0, head(dyn_)))) &&
            al_truthy(&(xa_gtyp_any_nil_p(nth(0, ap), head(nth(2, ap)))))) {
            let dyn1 = xa_gtyp_chk_apply_claims(hn, rem_vals, rem_orig, nth(1, ft0), env, state, nth(2, ap));
            xa_gtyp_call_fn_type(hn, ft0, nth(0, ap), nth(1, ap), env, state, dyn1)
        } else {
            let r0 = xa_gtyp_call_fn_type(hn, ft0, nth(0, ap), nth(1, ap), env, state, nth(2, ap));
            let dyn1 = xa_gtyp_chk_apply_claims(hn, rem_vals, rem_orig, nth(1, ft0), env, state, tail(r0));
            cons(head(r0), dyn1)
        }
    } else {
        let dyn1 = xa_gtyp_chk_apply_claims(hn, rem_vals, rem_orig, nth(1, ft0), env, state, nth(2, ap));
        xa_gtyp_call_fn_type(hn, ft0, nth(0, ap), nth(1, ap), env, state, dyn1)
    }
}

/// Check an `apply`-shaped call (`apply` or strict-mode `spawn`) against callee type `ft0`: rejects non-function or
/// `functionp`-refined rigid callables with arguments (in every mode once the instance owes a negative effect
/// obligation, `xa-gtyp-tp-fn-neg-chk`), rejects untyped callables receiving typed `(pid ...)` under
/// `--strict-types`, validates the spread tail is a proper list, reconstructs positional arg types under
/// `--strict-types`, and checks claims/effects.
pub fn xa_gtyp_eval_apply_like(hn: Val, args_orig: Val, arg_vals: Val, env: Val, state: Val, dyn_: Val) -> Val {
    let ft0 = xa_gtyp_deref(head(arg_vals), head(dyn_));
    if (pairp(ft0) && (head(ft0) == "tp")) {
        if (xa_gtyp_tp_ref_kind(ft0) == "fn") {
            if (al_truthy(&(state[10])) &&
                (!(al_truthy(&(xa_gtyp_apply_known_empty_p(tail(arg_vals), (if pairp(args_orig) { tail(args_orig) } else { None }), env, state, head(dyn_))))))) {
                panic!("{}", concat("Type error in ", concat(state[0], concat(": cannot ", concat(hn, concat(" functionp-refined type parameter of type ", concat(xa_gtyp_fmt_eval(ft0, head(dyn_), None), " with arguments under --strict-types")))))));
            } else {
                let _tl = xa_gtyp_chk_apply_tail(hn, tail(arg_vals), state, head(dyn_));
                let _ng = xa_gtyp_tp_fn_neg_chk(hn, ft0, state, head(dyn_));
                let _sl0 = if pairp(args_orig) {
                    xa_gtyp_chk_strict_lam_args(vec![head(args_orig)], None, state, dyn_)
                } else {
                    true
                };
                cons(
                    (if (hn == "spawn") { "pid" } else { (if al_truthy(&(state[10])) { xa_gtyp_tp_elem(ft0, "#r") } else { None }) }),
                    dyn_
                )
            }
        } else {
            panic!("{}", concat("Type error in ", concat(state[0], concat(": argument to ", concat(hn, concat(" expected function, got ", xa_gtyp_fmt_eval(ft0, head(dyn_), None)))))));
        }
    } else if (al_truthy(&(state[10])) &&
        (ft0.is_none() || (ft0 == "fn")) &&
        al_truthy(&(xa_gtyp_any_typed_pid_p(tail(arg_vals), head(dyn_))))) {
        panic!("{}", concat("Type error in ", concat(state[0], concat(": cannot ", concat(hn, " untyped callable to typed (pid ...) argument under --strict-types")))));
    } else if (pairp(ft0) && (head(ft0) == "fn")) {
        let _tl = xa_gtyp_chk_apply_tail(hn, tail(arg_vals), state, head(dyn_));
        let sp = state[10];
        let strict_pid_args = (if al_truthy(&(sp)) { xa_gtyp_any_typed_pid_p(tail(arg_vals), head(dyn_)) } else { None });
        let strict_pid = if al_truthy(&(strict_pid_args)) {
            strict_pid_args
        } else {
            al_or(
                (if al_truthy(&(sp)) { xa_gtyp_any_typed_pid_p(nth(1, ft0), head(dyn_)) } else { None }),
                || if al_truthy(&(sp)) {
                    xa_gtyp_type_has_tp_p(vec!["values", nth(1, ft0)], head(dyn_))
                } else {
                    None
                }
            )
        };
        let has_vn = xa_vlu_type_has_vn_p(ft0, head(dyn_));
        let is_rest = (
            pairp(args_orig) &&
            (
                symbolp(head(args_orig)) &&
                (
                    (!head(args_orig).is_none()) &&
                    (!((xa_sb_get(concat(" ?rest:", head(args_orig).to_string()), state[3])).is_none()))
                )
            )
        );
        let strict_pos = if al_truthy(&(sp)) {
            (
                has_vn.is_none() &&
                (
                    is_rest.is_none() &&
                    (!(al_truthy(&(xa_gtyp_has_uv_ge_p(nth(1, ft0), 0, head(dyn_)))) &&
                        al_truthy(&(xa_gtyp_any_tp_p(tail(arg_vals), head(dyn_))))))
                )
            )
        } else {
            None
        };
        let _pe = if (al_truthy(&(strict_pid_args)) &&
                al_truthy(&(xa_gtyp_type_has_bare_pid_p(vec!["values", nth(1, ft0)], head(dyn_))))) {
            panic!("{}", concat("Type error in ", concat(state[0], concat(": argument to ", concat(hn, concat(" cannot pass typed (pid ...) to bare pid function ", xa_gtyp_fmt_eval(ft0, head(dyn_), None)))))))
        } else {
            true
        };
        let _sl0 = if pairp(args_orig) {
            xa_gtyp_chk_strict_lam_args(vec![head(args_orig)], None, state, dyn_)
        } else {
            true
        };
        let rem_orig = (if pairp(args_orig) { tail(args_orig) } else { None });
        let r = (if al_truthy(&(strict_pid)) { {
            let ap = xa_gtyp_apply_args(ft0, tail(arg_vals), rem_orig, env, state, dyn_);
            if al_truthy(&(nth(3, ap))) {
                let r0 = xa_gtyp_call_fn_type(hn, ft0, nth(0, ap), nth(1, ap), env, state, nth(2, ap));
                let dyn1 = xa_gtyp_chk_apply_claims(hn, tail(arg_vals), rem_orig, nth(1, ft0), env, state, tail(r0));
                cons(head(r0), dyn1)
            } else {
                let tl = xa_gtyp_deref(tail(xa_air_rt_s_split_last(tail(arg_vals), None)), head(dyn_));
                let _rt = if (al_truthy(&(sp)) && pairp(tl) && (head(tl) == "tp")) {
                    panic!("{}", concat("Type error in ", concat(state[0], concat(": ", concat(hn, concat(" spread argument must be a typed list under --strict-types, got ", xa_gtyp_fmt_eval(tl, head(dyn_), None)))))))
                } else {
                    true
                };
                let dyn1 = xa_gtyp_chk_apply_claims(hn, tail(arg_vals), rem_orig, nth(1, ft0), env, state, nth(2, ap));
                xa_gtyp_call_fn_type(hn, ft0, nth(0, ap), nth(1, ap), env, state, dyn1)
            }
        } } else { (if al_truthy(&(has_vn)) { xa_vlu_apply_vn(hn, ft0, args_orig, arg_vals, env, state, dyn_) } else { (if al_truthy(&(strict_pos)) { xa_gtyp_apply_strict_pos(hn, ft0, tail(arg_vals), rem_orig, env, state, dyn_) } else { {
            let bad = if (al_truthy(&(sp)) && has_vn.is_none() && is_rest.is_none()) {
                xa_gtyp_apply_bad_arity(xa_list_len(nth(1, ft0)), tail(arg_vals), rem_orig, env, state, dyn_)
            } else {
                None
            };
            if (!bad.is_none()) {
                xa_gtyp_call_fn_type(hn, ft0, nth(0, bad), nth(1, bad), env, state, nth(2, bad))
            } else {
                let dyn1 = xa_gtyp_chk_apply_claims(hn, tail(arg_vals), rem_orig, nth(1, ft0), env, state, dyn_);
                xa_gtyp_call_fn_type(hn, ft0, nth(1, ft0), None, env, state, dyn1)
            }
        } }) }) });
        if (hn == "spawn") {
            cons("pid", tail(r))
        } else {
            r
        }
    } else if (ft0.is_none() || (ft0 == "fn") || (ft0 == "__err__") || (pairp(ft0) && (head(ft0) == "uv"))) {
        let _tl = xa_gtyp_chk_apply_tail(hn, tail(arg_vals), state, head(dyn_));
        None
    } else {
        panic!("{}", concat("Type error in ", concat(state[0], concat(": argument to ", concat(hn, concat(" expected function, got ", xa_gtyp_fmt_eval(ft0, head(dyn_), None)))))));
    }
}

/// Joins a fold's initial accumulator type `tinit` and step-result type `tret`: preserves typed `(pid M)` protocols
/// (including nested containers) under `--strict-types` instead of letting bare `pid` overwrite them via gradual
/// unification.
pub fn xa_gtyp_strict_fold_acc_join(tinit: Val, tret: Val, dyn_: Val, strict_p: Val) -> Val {
    if (tinit == "__err__") {
        cons(tret, dyn_)
    } else if (tret == "__err__") {
        cons(tinit, dyn_)
    } else if (tinit.is_none() || al_truthy(&(xa_gtyp_ea_p(tinit))) || al_truthy(&(xa_gtyp_ja_p(tinit)))) {
        cons(xa_gtyp_fold_unk_join(tinit, tret, head(dyn_)), dyn_)
    } else if (tret.is_none() || al_truthy(&(xa_gtyp_ea_p(tret))) || al_truthy(&(xa_gtyp_ja_p(tret)))) {
        cons(xa_gtyp_fold_unk_join(tret, tinit, head(dyn_)), dyn_)
    } else if al_truthy(&(xa_gtyp_ja_wash_p(tinit, tret, head(dyn_)))) {
        xa_gtyp_join2_strict(tinit, tret, dyn_, strict_p)
    } else if (al_truthy(&(strict_p)) && al_truthy(&(xa_gtyp_pid_gradual_pair_p(tinit, tret)))) {
        cons(xa_gtyp_pid_strict_join(tinit, tret), dyn_)
    } else {
        let ur = xa_gtyp_unify_one(tinit, tret, dyn_);
        if al_truthy(&(head(ur))) {
            let dyn5 = tail(ur);
            xa_gtyp_strict_pid_merge2(tinit, tret, xa_gtyp_bot_keep(tinit, tret, head(dyn5)), dyn5, strict_p)
        } else {
            let ur2 = xa_gtyp_unify_one(tret, tinit, dyn_);
            if al_truthy(&(head(ur2))) {
                let dyn5 = tail(ur2);
                xa_gtyp_strict_pid_merge2(tret, tinit, xa_gtyp_bot_keep(tret, tinit, head(dyn5)), dyn5, strict_p)
            } else {
                cons(vec!["u", tinit, tret], dyn_)
            }
        }
    }
}

/// Summarizes the value type of a dereferenced record `tm` for map-level operations (`map-fold`, `map-merge`):
/// returns `('open . dyn)` for open records, `('empty . dyn)` for empty closed records, `('het . dyn)` for plain
/// non-effect heterogeneous records in gradual mode, or `(val-type . dyn)` (closed union when strict or carrying
/// effects, negative obligations, or typed pids).
pub fn xa_gtyp_rec_val_type(tm: Val, dyn_: Val, strict_p: Val) -> Val {
    let fv = xa_gtrec_flat(tm, head(dyn_));
    let fs = xa_gtrec_f_fields(fv);
    if al_truthy(&(xa_gtrec_f_open(fv))) {
        cons(sym("open"), dyn_)
    } else {
        let ftys = xa_gtrec_field_types(fs, None);
        if ftys.is_none() {
            cons(sym("empty"), dyn_)
        } else {
            let jr = xa_gtyp_join_list(ftys, dyn_, strict_p);
            let jv = head(jr);
            let dyn1 = tail(jr);
            let sub = head(dyn1);
            if (jv.is_none() || (jv == "__het__") || al_truthy(&(xa_gtyp_ja_p(jv)))) {
                if (al_truthy(&(strict_p)) ||
                    al_truthy(&(xa_gtyp_type_has_eff_p(ftys))) ||
                    al_truthy(&(xa_gtyp_any_neg_p(ftys, sub))) ||
                    al_truthy(&(xa_gtyp_any_typed_pid_p(ftys, sub)))) {
                    cons(xa_gtyp_mk_or(xa_gtyp_resolve_list(ftys, sub, None)), dyn1)
                } else {
                    cons(sym("het"), dyn1)
                }
            } else {
                cons(jv, dyn1)
            }
        }
    }
}

/// Joins two map key/value slot types `a` and `b` for record/map merging: closes heterogeneous joins to `(or a b)`
/// when `strict-p` or when either slot carries effects, negative obligations, or typed pids; returns `('wide . dyn)`
/// only in plain gradual mode.
pub fn xa_gtyp_merge_slot_closed(a: Val, b: Val, dyn_: Val, strict_p: Val) -> Val {
    let jr = xa_gtyp_join2_strict(a, b, dyn_, true);
    let jv = head(jr);
    let dyn1 = tail(jr);
    let sub = head(dyn1);
    if (!(jv.is_none() || (jv == "__het__") || al_truthy(&(xa_gtyp_ja_p(jv))))) {
        cons(jv, dyn1)
    } else {
        let pair_ls = vec![a, b];
        if (al_truthy(&(strict_p)) ||
            al_truthy(&(xa_gtyp_type_has_eff_p(pair_ls))) ||
            al_truthy(&(xa_gtyp_any_neg_p(pair_ls, sub))) ||
            al_truthy(&(xa_gtyp_any_typed_pid_p(pair_ls, sub)))) {
            cons(xa_gtyp_mk_or(xa_gtyp_resolve_list(pair_ls, sub, None)), dyn1)
        } else {
            cons(sym("wide"), dyn1)
        }
    }
}

/// Merges a closed record `rec-t` with a typed or inferred map `map-t` (`("g"|"m" "map" (K V))`): returns
/// `(result-type . dyn)`, or `nil` when widening to bare `map` is required.
pub fn xa_gtyp_rec_merge_map(rec_t: Val, map_t: Val, dyn_: Val, strict_p: Val) -> Val {
    let rr = xa_gtyp_rec_val_type(rec_t, dyn_, strict_p);
    if al_eq(head(rr), sym("empty")) {
        cons(map_t, tail(rr))
    } else if (al_eq(head(rr), sym("open")) || al_eq(head(rr), sym("het"))) {
        None
    } else {
        let rv = head(rr);
        let dyn1 = tail(rr);
        let mk = nth(0, nth(2, map_t));
        let mv = nth(1, nth(2, map_t));
        let rk = xa_gtyp_merge_slot_closed("sym", mk, dyn1, strict_p);
        if al_eq(head(rk), sym("wide")) {
            None
        } else {
            let rv2 = xa_gtyp_merge_slot_closed(rv, mv, tail(rk), strict_p);
            if al_eq(head(rv2), sym("wide")) {
                None
            } else {
                cons(vec!["g", "map", vec![head(rk), head(rv2)]], tail(rv2))
            }
        }
    }
}

/// Widens a variable-index update `(vec-set|put tup idx val)` when `val` does not fit every slot of `tup`: under
/// `--strict-types` (or whenever any slot/value carries positive effects or typed pids), produces
/// `(vec <joined-or-union>)` instead of `(vec any)` so slot types, effects, and `(pid M)` protocols stay sound,
/// while gradual negative-obligation cases keep `xa-gtyp-vecset-widen`.
pub fn xa_gtyp_vecset_tuple_dyn(t0: Val, ts: Val, tval: Val, state: Val, dyn1: Val) -> Val {
    let strict_p = state[10];
    let all = cons(tval, ts);
    let sub = head(dyn1);
    let must_close = if al_truthy(&(strict_p)) {
        strict_p
    } else {
        al_or(
            xa_gtyp_any_typed_pid_p(all, sub),
            || if (!(al_truthy(&(xa_gtyp_any_neg_p(all, sub))))) {
                xa_gtyp_type_has_eff_p(all)
            } else {
                None
            }
        )
    };
    if (!al_truthy(&(must_close))) {
        cons(xa_gtyp_vecset_widen(t0, tval, vec!["g", "vec", vec![None]], sub), dyn1)
    } else {
        let jr = xa_gtyp_join_list(all, dyn1, strict_p);
        let jt = head(jr);
        let dyn2 = tail(jr);
        let el = if (jt.is_none() || (jt == "__het__") || al_truthy(&(xa_gtyp_ja_p(jt)))) {
            xa_gtyp_mk_or(xa_gtyp_resolve_list(all, head(dyn2), None))
        } else {
            jt
        };
        cons(vec!["g", "vec", vec![el]], dyn2)
    }
}

/// Types a dynamic-index read of heterogeneous vector literal slots `lits`: closes to a union under `--strict-types`
/// for concrete slots (or whenever any slot carries typed pids, strict newtypes, or positive effects without negative
/// obligations), while keeping gradual `ja` (and `lib/result`'s rigid-`tp` dynamic-index coercion) otherwise.
pub fn xa_gtyp_vecref_het_dyn(lits: Val, state: Val, dyn1: Val) -> Val {
    let sub = head(dyn1);
    if (!pairp(lits)) {
        cons(None, dyn1)
    } else if ((al_truthy(&(state[10])) &&
            (xa_gtyp_any_tp_p(lits, sub)).is_none() &&
            (xa_gtyp_any_nil_p(lits, sub)).is_none()) ||
        al_truthy(&(xa_gtyp_any_typed_pid_p(lits, sub))) ||
        al_truthy(&(xa_gtyp_strict_any_nt_p(lits, sub))) ||
        ((!(al_truthy(&(xa_gtyp_any_neg_p(lits, sub))))) && al_truthy(&(xa_gtyp_type_has_eff_p(lits))))) {
        let jr = xa_gtyp_join_list(lits, dyn1, state[10]);
        let jt = head(jr);
        let dyn2 = tail(jr);
        let el = if (jt.is_none() || (jt == "__het__") || al_truthy(&(xa_gtyp_ja_p(jt)))) {
            xa_gtyp_mk_or(xa_gtyp_resolve_list(lits, head(dyn2), None))
        } else {
            jt
        };
        cons(el, dyn2)
    } else {
        cons(xa_gtyp_mk_ja(xa_gtyp_resolve_list(lits, sub, None)), dyn1)
    }
}

/// Types a dynamic-index or slot-0 `(vec-ref|at nom idx)` on a nominal struct/ADT `t0`: slot 0 yields its header
/// type (`sym` for structs, `i64` for ADTs); a dynamic index under `--strict-types` (or when fields carry positive
/// effects without negative obligations, or typed pids) closes to the union of the header and all field types.
pub fn xa_gtyp_vecref_nom_dyn(hn: Val, t0: Val, idx: Val, state: Val, dyn1: Val) -> Val {
    let st0 = state[3];
    let nm = (if (stringp(t0) && al_truthy(&(xa_typ_is_struct_p(t0)))) { (&t0[7..t0.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */) } else { (if (pairp(t0) &&
        (head(t0) == "g") &&
        (!(al_truthy(&(xa_str_in(nth(1, t0), "vec", "list", "pvec", "map", "pair", "tuple", "pid", "future"))))) &&
        (xa_gtrec_name_p(nth(1, t0))).is_none()) { nth(1, t0) } else { None }) });
    let tm = (if nm.is_none() { None } else { xa_sb_get_val(concat(" ?typmeta:", nm), st0) });
    if tm.is_none() {
        xa_gtyp_vecref_neg_chk(hn, t0, idx, state, xa_gtyp_eval_vecref_prim(t0, dyn1))
    } else {
        let hdr_ty = (if al_truthy(&(nth(3, tm))) { "i64" } else { "sym" });
        if (numberp(idx) && (!f64p(idx)) && (idx == 0)) {
            cons(hdr_ty, dyn1)
        } else {
            let tmap = if pairp(t0) {
                xa_ta_bind_submap(nth(1, tm), nth(2, t0), None)
            } else {
                xa_gtyp_tm_own_tmap(tm)
            };
            let rawts = (if al_truthy(&(nth(3, tm))) { xa_data_vars_raw_types(nth(2, tm), None) } else { nth(2, tm) });
            let ftys = xa_gtyp_raw_list(rawts, tmap, st0, None);
            let all = cons(hdr_ty, ftys);
            let sub = head(dyn1);
            if (al_truthy(&(state[10])) ||
                al_truthy(&(xa_gtyp_any_typed_pid_p(all, sub))) ||
                ((!(al_truthy(&(xa_gtyp_any_neg_p(all, sub))))) && al_truthy(&(xa_gtyp_type_has_eff_p(all))))) {
                cons(xa_gtyp_mk_or(xa_gtyp_resolve_list(all, sub, None)), dyn1)
            } else {
                xa_gtyp_vecref_neg_chk(hn, t0, idx, state, xa_gtyp_eval_vecref_prim(t0, dyn1))
            }
        }
    }
}

/// True when any type term in `ts` contains a rigid type parameter `("tp" ...)`.
pub fn xa_gtyp_any_tp_p(ts: Val, subst: Val) -> Val {
    if ts.is_none() {
        None
    } else if al_truthy(&(xa_gtyp_type_has_tp_p(head(ts), subst))) {
        true
    } else {
        xa_gtyp_any_tp_p(tail(ts), subst)
    }
}

/// True when dereferenced `t0` names a user struct or ADT (monomorphic `"struct:..."` or generic `("g" Name ...)`).
pub fn xa_gtyp_nom_struct_or_adt_p(t0: Val) -> Val {
    al_or(
        (if stringp(t0) { xa_typ_is_struct_p(t0) } else { None }),
        || (
            pairp(t0) &&
            (
                (head(t0) == "g") &&
                (
                    (!(al_truthy(&(xa_str_in(nth(1, t0), "vec", "list", "pvec", "map", "pair", "tuple", "pid", "future"))))) &&
                    (xa_gtrec_name_p(nth(1, t0))).is_none()
                )
            )
        )
    )
}

/// Joins a non-empty list of types `ts`, closing heterogeneous results to `(or ...)` so neither `--strict-types` nor
/// typed-pid/effect slots decay to `any`.
pub fn xa_gtyp_close_or_join(ts: Val, state: Val, dyn_: Val) -> Val {
    let jr = xa_gtyp_join_list(ts, dyn_, state[10]);
    let jt = head(jr);
    let dyn2 = tail(jr);
    let el = if (jt.is_none() || (jt == "__het__") || al_truthy(&(xa_gtyp_ja_p(jt)))) {
        xa_gtyp_mk_or(xa_gtyp_resolve_list(ts, head(dyn2), None))
    } else {
        jt
    };
    cons(el, dyn2)
}

/// Types a constant-index `(vec-ref|at adt idx)` (`idx >= 1`) on an ADT: collects slot `idx` across every variant
/// holding it and returns their union under `--strict-types` or when carrying typed pids/effects/negative obligations.
pub fn xa_gtyp_adt_const_slot(vars: Val, idx: Val, tmap: Val, st0: Val, state: Val, dyn1: Val) -> Val {
    let nt = xa_gtyp_adt_held_slots(vars, idx, tmap, st0, None);
    if nt.is_none() {
        cons((if al_truthy(&(state[10])) { "__unk__" } else { None }), dyn1)
    } else if (al_truthy(&(state[10])) ||
        al_truthy(&(xa_gtyp_type_has_eff_p(nt))) ||
        al_truthy(&(xa_gtyp_any_typed_pid_p(nt, head(dyn1)))) ||
        al_truthy(&(xa_gtyp_any_neg_p(nt, head(dyn1))))) {
        cons((if tail(nt).is_none() { head(nt) } else { xa_gtyp_mk_or(nt) }), dyn1)
    } else {
        cons(xa_gtyp_adt_slot_type(vars, idx, tmap, st0), dyn1)
    }
}

/// Types a read from a heterogeneous list `("h" "list" lits)`: closes `lits` to a union under `--strict-types` or when
/// any element carries typed pids or positive effects (without negative obligations), else returns gradual `any`.
pub fn xa_gtyp_hlist_elem(lits: Val, state: Val, dyn_: Val) -> Val {
    let sub = head(dyn_);
    if (pairp(lits) &&
        (al_truthy(&(state[10])) ||
            al_truthy(&(xa_gtyp_any_typed_pid_p(lits, sub))) ||
            ((!(al_truthy(&(xa_gtyp_any_neg_p(lits, sub))))) && al_truthy(&(xa_gtyp_type_has_eff_p(lits)))))) {
        xa_gtyp_close_or_join(lits, state, dyn_)
    } else {
        cons(None, dyn_)
    }
}

/// Walks a `("g" "pair" (A B))` chain tail-recursively, returning `(elems-in-order . terminal-tail)`.
pub fn xa_gtyp_pair_spine(t0: Val, subst: Val, acc: Val) -> Val {
    let d = xa_gtyp_deref(t0, subst);
    if (pairp(d) && (head(d) == "g") && (nth(1, d) == "pair") && (xa_list_len(nth(2, d)) == 2)) {
        xa_gtyp_pair_spine(nth(1, nth(2, d)), subst, cons(nth(0, nth(2, d)), acc))
    } else {
        cons(reverse(acc), d)
    }
}

/// Walks `idx` steps down a `("g" "pair" ...)` chain for constant-index `nth`/`elt`.
pub fn xa_gtyp_pair_nth_step(cur: Val, idx: Val, state: Val, dyn_: Val) -> Val {
    let d = xa_gtyp_deref(cur, head(dyn_));
    if (d == "nil") {
        cons("nil", dyn_)
    } else if (pairp(d) && (head(d) == "g") && (nth(1, d) == "pair") && (xa_list_len(nth(2, d)) == 2)) {
        if (idx == 0) {
            cons(xa_gtyp_resolve_eval(nth(0, nth(2, d)), head(dyn_), None), dyn_)
        } else {
            xa_gtyp_pair_nth_step(nth(1, nth(2, d)), (idx - 1), state, dyn_)
        }
    } else if (pairp(d) && (head(d) == "g") && (nth(1, d) == "list") && (xa_list_len(nth(2, d)) == 1)) {
        cons(xa_gtyp_resolve_eval(head(nth(2, d)), head(dyn_), None), dyn_)
    } else if (pairp(d) && (head(d) == "h") && (nth(1, d) == "list")) {
        xa_gtyp_hlist_elem(xa_nth_safe(2, d), state, dyn_)
    } else if (xa_gtyp_tp_ref_kind(d) == "pair") {
        cons((if al_truthy(&(state[10])) { xa_gtyp_tp_elem(d, "#e") } else { None }), dyn_)
    } else {
        cons(None, dyn_)
    }
}

/// Collects all element types of a proper `("g" "pair" ...)` spine (`nil` when improper/unknown).
pub fn xa_gtyp_pair_elems(t0: Val, state: Val, subst: Val) -> Val {
    let sp = xa_gtyp_pair_spine(t0, subst, None);
    let es = head(sp);
    let tl = tail(sp);
    if (tl == "nil") {
        es
    } else if (pairp(tl) && (head(tl) == "g") && (nth(1, tl) == "list") && (xa_list_len(nth(2, tl)) == 1)) {
        xa_append_fast(es, vec![head(nth(2, tl))])
    } else if (pairp(tl) && (head(tl) == "h") && (nth(1, tl) == "list") && pairp(xa_nth_safe(2, tl))) {
        xa_append_fast(es, xa_nth_safe(2, tl))
    } else if (xa_gtyp_tp_ref_kind(tl) == "pair") {
        if al_truthy(&(state[10])) {
            xa_append_fast(es, vec![xa_gtyp_tp_elem(tl, "#e")])
        } else {
            None
        }
    } else {
        None
    }
}

/// Types `(nth idx pair)` and `(elt pair idx)` on a `("g" "pair" ...)` chain: steps exact literal indices and closes
/// dynamic indices to a union under `--strict-types` or when elements carry typed pids/positive effects.
pub fn xa_gtyp_pair_nth(idx: Val, t0: Val, state: Val, dyn_: Val) -> Val {
    if (numberp(idx) && (!f64p(idx)) && (idx >= 0)) {
        xa_gtyp_pair_nth_step(t0, idx, state, dyn_)
    } else {
        let all = xa_gtyp_pair_elems(t0, state, head(dyn_));
        if (pairp(all) &&
            (al_truthy(&(state[10])) ||
                al_truthy(&(xa_gtyp_any_typed_pid_p(all, head(dyn_)))) ||
                ((!(al_truthy(&(xa_gtyp_any_neg_p(all, head(dyn_)))))) &&
                    al_truthy(&(xa_gtyp_type_has_eff_p(all)))))) {
            xa_gtyp_close_or_join(all, state, dyn_)
        } else {
            cons(None, dyn_)
        }
    }
}

/// Types `(reverse p)` on a `("g" "pair" ...)` chain: preserves single-element `(pair A nil)` and joins multi-element
/// proper spines into `(list E)` (closing heterogeneous spines under `--strict-types` or typed-pid/effect elements).
pub fn xa_gtyp_reverse_pair(t0: Val, state: Val, dyn_: Val) -> Val {
    let sub = head(dyn_);
    let sp = xa_gtyp_pair_spine(t0, sub, None);
    let es = head(sp);
    let tl = tail(sp);
    if ((tl == "nil") && pairp(es) && tail(es).is_none()) {
        cons(t0, dyn_)
    } else {
        let all = xa_gtyp_pair_elems(t0, state, sub);
        if all.is_none() {
            cons(None, dyn_)
        } else {
            let jr = xa_gtyp_join_list(all, dyn_, state[10]);
            let jt = head(jr);
            let dyn1 = tail(jr);
            if (jt == "__het__") {
                if (al_truthy(&(state[10])) ||
                    al_truthy(&(xa_gtyp_any_typed_pid_p(all, head(dyn1)))) ||
                    ((!(al_truthy(&(xa_gtyp_any_neg_p(all, head(dyn1)))))) &&
                        al_truthy(&(xa_gtyp_type_has_eff_p(all))))) {
                    cons(vec!["g", "list", vec![xa_gtyp_mk_or(xa_gtyp_resolve_list(all, head(dyn1), None))]], dyn1)
                } else {
                    cons(xa_gtyp_mk_het_list(all, head(dyn1)), dyn1)
                }
            } else if jt.is_none() {
                cons("list", dyn1)
            } else {
                cons(vec!["g", "list", vec![jt]], dyn1)
            }
        }
    }
}

/// Extracts the element type of a typed list, proper pair spine, or heterogeneous list for `assoc`/`member`, or `nil`.
pub fn xa_gtyp_seq_list_elem(t1: Val, state: Val, dyn_: Val) -> Val {
    let uw = xa_gtyp_unwrap_opt_loop(t1, head(dyn_), None);
    let d = head(uw);
    if (pairp(d) && (head(d) == "g") && (nth(1, d) == "list") && (xa_list_len(nth(2, d)) == 1)) {
        cons(xa_gtyp_resolve_eval(head(nth(2, d)), head(dyn_), None), dyn_)
    } else if (pairp(d) && (head(d) == "g") && (nth(1, d) == "pair") && (xa_list_len(nth(2, d)) == 2)) {
        let all = xa_gtyp_pair_elems(d, state, head(dyn_));
        if pairp(all) {
            xa_gtyp_close_or_join(all, state, dyn_)
        } else {
            cons(None, dyn_)
        }
    } else if (pairp(d) && (head(d) == "h") && (nth(1, d) == "list")) {
        xa_gtyp_hlist_elem(xa_nth_safe(2, d), state, dyn_)
    } else {
        cons(None, dyn_)
    }
}

/// Types `(assoc k xs)` and `(member x xs)` on typed lists/pairs/heterogeneous lists: `assoc` returns `(? E)` under
/// `--strict-types` (or when elements carry typed pids); `member` returns `(list E)` when elements carry typed pids or
/// rigid type parameters (preserving `-> bool` predicate uses of `(member s strs)`), else falls back to gradual `any`.
pub fn xa_gtyp_eval_assoc_member(hn: Val, t1: Val, state: Val, dyn_: Val) -> Val {
    if (t1 == "nil") {
        cons("nil", dyn_)
    } else if (pairp(t1) && (head(t1) == "tp")) {
        if (xa_gtyp_tp_ref_kind(t1) == "nil") {
            cons("nil", dyn_)
        } else if (hn == "assoc") {
            xa_gtyp_vecref_neg_chk(
                hn,
                t1,
                None,
                state,
                cons((if al_truthy(&(state[10])) { xa_gtyp_mk_opt(xa_gtyp_tp_elem(t1, "#0")) } else { None }), dyn_)
            )
        } else {
            xa_gtyp_vecref_neg_chk(
                hn,
                t1,
                None,
                state,
                cons(
                    if al_truthy(&(state[10])) {
                        xa_gtyp_mk_opt(xa_gtyp_tp_derived(t1, "#m", "pair"))
                    } else {
                        None
                    },
                    dyn_
                )
            )
        }
    } else {
        let er = xa_gtyp_seq_list_elem(t1, state, dyn_);
        let el = head(er);
        let dyn1 = tail(er);
        let sub = head(dyn1);
        if el.is_none() {
            None
        } else if (hn == "assoc") {
            if (al_truthy(&(state[10])) || al_truthy(&(xa_gtyp_type_has_typed_pid_p(el, sub)))) {
                cons(xa_gtyp_mk_opt(el), dyn1)
            } else {
                None
            }
        } else if (al_truthy(&(xa_gtyp_type_has_typed_pid_p(el, sub))) ||
            al_truthy(&(xa_gtyp_strict_keep_val_p(el, sub))) ||
            (al_truthy(&(state[10])) && al_truthy(&(xa_gtyp_type_has_tp_p(el, sub))))) {
            cons(vec!["g", "list", vec![el]], dyn1)
        } else {
            None
        }
    }
}

/// Types a dynamic-index `(vec-get-or tup idx def)` on a tuple: closes all slot types plus `def` to a union under
/// `--strict-types` or when any member carries typed pids/positive effects, preserving gradual fallback otherwise.
pub fn xa_gtyp_tuple_getor_dyn(hn: Val, t0: Val, ts: Val, tdef: Val, state: Val, dyn1: Val) -> Val {
    let all = cons(tdef, ts);
    let sub = head(dyn1);
    if (al_truthy(&(state[10])) ||
        al_truthy(&(xa_gtyp_any_typed_pid_p(all, sub))) ||
        ((!(al_truthy(&(xa_gtyp_any_neg_p(all, sub))))) && al_truthy(&(xa_gtyp_type_has_eff_p(all))))) {
        xa_gtyp_close_or_join(all, state, dyn1)
    } else {
        let _k = xa_gtyp_neg_kept_chk(hn, vec![t0, tdef], None, state, sub);
        cons(None, dyn1)
    }
}

/// Result type of `(xa-try thunk)` for evaluated thunk type `ft`: under `--strict-types`, returns the exact
/// disjoint tagged-tuple union `(or (tuple 'ok R) (tuple 'err str))` whenever the thunk has a known return type `R`
/// (or `(tuple 'err str)` for diverging `"__err__"`), so `(at r 1)` cannot erase `R` to gradual `any` while
/// `(if (eq (at r 0) 'ok) (at r 1) ...)` narrows `(at r 1)` cleanly to `R`.
pub fn xa_gtyp_xatry_ret(ft: Val, state: Val, subst: Val) -> Val {
    let d = xa_gtyp_deref(ft, subst);
    if (al_truthy(&(state[10])) && pairp(d) && (head(d) == "fn")) {
        let r = xa_gtyp_deref(nth(2, d), subst);
        if r.is_none() {
            "vec"
        } else if (r == "__err__") {
            vec!["g", "tuple", vec!["sym:err", "str"]]
        } else {
            let rr = xa_gtyp_resolve_eval(nth(2, d), subst, None);
            xa_gtyp_mk_or(vec![vec!["g", "tuple", vec!["sym:ok", rr]], vec!["g", "tuple", vec!["sym:err", "str"]]])
        }
    } else {
        "vec"
    }
}

/// Continuation handler for `xa-gtyp-cont-at` kind-12 frames (`xa-try`, `catch-return`, `return-val`): runs
/// `xa-gtyp-chk-any-args` and preserves strict results of `xa-try` under `--strict-types`.
pub fn xa_gtyp_cont_at_12(val: Val, fr: Val, rem: Val, state: Val, dyn_: Val) -> Val {
    let dyn1 = xa_gtyp_chk_any_args(fr[3], vec![val], state, dyn_);
    let rt = (if (fr[3] == "xa-try") { xa_gtyp_xatry_ret(val, state, head(dyn1)) } else { fr[1] });
    xa_gtyp_cont(rt, fr[2], rem, state, dyn1)
}

/// Types `car`/`cadr` on a heterogeneous list `base` (`("h" "list" lits)`), preserving optional wrapping `optp`.
pub fn xa_gtyp_hlist_car_res(base: Val, optp: Val, state: Val, dyn_: Val) -> Val {
    let r = xa_gtyp_hlist_elem(xa_nth_safe(2, base), state, dyn_);
    cons(
        (if head(r).is_none() { None } else { xa_gtyp_opt_res(head(r), optp, head(tail(r))) }),
        tail(r)
    )
}

/// True when `cdr`/`cddr` on heterogeneous list `base` should preserve its element list under `--strict-types`
/// (leaving negative-obligation lists to fail at `cdr` via `xa-gtyp-read-neg-chk`).
pub fn xa_gtyp_hlist_cdr_keep_p(base: Val, state: Val, subst: Val) -> Val {
    if pairp(base) {
        if (head(base) == "h") {
            if (nth(1, base) == "list") {
                (if al_truthy(&(state[10])) { (xa_gtyp_eff_claim_neg_p(base, subst)).is_none() } else { None })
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

/// Common type of all field types when they are equal, closing heterogeneous closed records carrying typed `(pid M)`
/// protocols (or nominal newtypes, function types, or rigid type parameters under `--strict-types`) to `(or ...)` so
/// widening to `(map sym V)` cannot erase them, else nil (gradual `any`).
pub fn xa_gtrec_common_type_close(fields: Val, subst: Val) -> Val {
    let ct = xa_gtrec_common_type_loop(tail(fields), subst, xa_gtyp_resolve_eval(nth(2, head(fields)), subst, None));
    if (!ct.is_none()) {
        ct
    } else {
        let ftys = xa_gtrec_field_types(fields, None);
        if (al_truthy(&(xa_gtyp_any_typed_pid_p(ftys, subst))) ||
            al_truthy(&(xa_gtyp_strict_any_keep_p(ftys, subst)))) {
            xa_gtyp_mk_or(xa_gtyp_resolve_list(ftys, subst, None))
        } else {
            None
        }
    }
}

/// Worker of `xa-gtrec-common-type-close` checking whether every remaining field resolves to `acc`.
pub fn xa_gtrec_common_type_loop(fields: Val, subst: Val, acc: Val) -> Val {
    if fields.is_none() {
        acc
    } else if (xa_gtyp_resolve_eval(nth(2, head(fields)), subst, None) == acc) {
        xa_gtrec_common_type_loop(tail(fields), subst, acc)
    } else {
        None
    }
}

/// Types `(vec-set|put v idx val)` on bare `"vec"` or heterogeneous `("h" "vec" lits)`: preserves closed element unions
/// for literal heterogeneous vectors under `--strict-types` or when slots/value carry typed pids.
pub fn xa_gtyp_vecset_het_arm(hn: Val, t0: Val, t1: Val, tval: Val, state: Val, dyn_: Val) -> Val {
    let dyn2 = xa_gtyp_chk_arg_pairs(hn, vec![t1], vec!["i64"], state, dyn_);
    let lits = (if (pairp(t0) && (head(t0) == "h")) { xa_nth_safe(2, t0) } else { None });
    let sub = head(dyn2);
    if (pairp(lits) &&
        (al_truthy(&(state[10])) || al_truthy(&(xa_gtyp_any_typed_pid_p(cons(tval, lits), sub))))) {
        xa_gtyp_vecset_tuple_dyn(t0, lits, tval, state, dyn2)
    } else {
        cons(xa_gtyp_vecset_widen(t0, tval, "vec", sub), dyn2)
    }
}

/// Types `at`/`vec-ref` on a closed union by checking negative-obligation refusal first, then joining each member's element type.
pub fn xa_gtyp_eval_vecref_or(hn: Val, ms: Val, t0: Val, idx: Val, args_orig: Val, arg_vals: Val, env: Val, state: Val, dyn_: Val) -> Val {
    let _nc = xa_gtyp_vecref_neg_chk(hn, t0, idx, state, cons(None, dyn_));
    xa_gtyp_eval_vecref_or_loop(hn, ms, args_orig, arg_vals, env, state, dyn_, None)
}

/// Worker of `xa-gtyp-eval-vecref-or`.
pub fn xa_gtyp_eval_vecref_or_loop(hn: Val, ms: Val, args_orig: Val, arg_vals: Val, env: Val, state: Val, dyn_: Val, acc: Val) -> Val {
    if ms.is_none() {
        xa_mty_join_all(reverse(acc), None, dyn_)
    } else {
        let r = xa_gtyp_eval_vecref(hn, args_orig, cons(head(ms), tail(arg_vals)), env, state, dyn_);
        xa_gtyp_eval_vecref_or_loop(hn, tail(ms), args_orig, arg_vals, env, state, tail(r), cons(head(r), acc))
    }
}

/// Types `vec-set`/`put` on a closed union by checking the index and value against every member and joining the results.
pub fn xa_gtyp_eval_vecset_or(hn: Val, ms: Val, args_orig: Val, arg_vals: Val, state: Val, dyn_: Val) -> Val {
    xa_gtyp_eval_vecset_or_loop(hn, ms, args_orig, arg_vals, state, dyn_, None)
}

/// Worker of `xa-gtyp-eval-vecset-or`.
pub fn xa_gtyp_eval_vecset_or_loop(hn: Val, ms: Val, args_orig: Val, arg_vals: Val, state: Val, dyn_: Val, acc: Val) -> Val {
    if ms.is_none() {
        xa_mty_join_all(reverse(acc), None, dyn_)
    } else {
        let r = xa_gtyp_eval_vecset(hn, args_orig, cons(head(ms), tail(arg_vals)), state, dyn_);
        xa_gtyp_eval_vecset_or_loop(hn, tail(ms), args_orig, arg_vals, state, tail(r), cons(head(r), acc))
    }
}

/// Types `at`/`vec-ref` on a tuple `("g" "tuple" ts)` with constant-index bounds checking or dynamic slot join.
pub fn xa_gtyp_eval_vecref_tuple(hn: Val, idx: Val, ts: Val, arg_vals: Val, state: Val, dyn_: Val) -> Val {
    let dyn1 = xa_gtyp_chk_arg_pairs(hn, vec![nth(1, arg_vals)], vec!["i64"], state, dyn_);
    let n = xa_list_len(ts);
    if (numberp(idx) && (!f64p(idx))) {
        let ridx = (if (idx < 0) { (n + idx) } else { idx });
        if ((ridx < 0) || (ridx >= n)) {
            panic!("{}", concat("Type error in ", concat(state[0], concat(": tuple index ", concat(idx.to_string(), concat(" out of bounds for ", concat(n.to_string(), "-tuple")))))));
        } else {
            cons(xa_gtyp_resolve_eval(nth(ridx, ts), head(dyn1), None), dyn1)
        }
    } else {
        let jr = xa_gtyp_join_list(ts, dyn1, state[10]);
        if ((head(jr) == "__het__") &&
            (al_truthy(&(state[10])) ||
                al_truthy(&(xa_gtyp_type_has_eff_p(ts))) ||
                al_truthy(&(xa_gtyp_any_neg_p(ts, head(tail(jr))))) ||
                al_truthy(&(xa_gtyp_any_typed_pid_p(ts, head(tail(jr))))))) {
            cons(xa_gtyp_mk_or(xa_gtyp_resolve_list(ts, head(tail(jr)), None)), tail(jr))
        } else {
            cons(
                if (head(jr) == "__het__") {
                    xa_gtyp_mk_ja(xa_gtyp_resolve_list(ts, head(tail(jr)), None))
                } else {
                    head(jr)
                },
                tail(jr)
            )
        }
    }
}

/// Types `vec-set`/`put` on a tuple `t0 = ("g" "tuple" ts)` with constant-index bounds checking or dynamic slot update.
pub fn xa_gtyp_eval_vecset_tuple(hn: Val, t0: Val, idx: Val, t1: Val, tval: Val, state: Val, dyn_: Val) -> Val {
    let dyn1 = xa_gtyp_chk_arg_pairs(hn, vec![t1], vec!["i64"], state, dyn_);
    let ts = nth(2, t0);
    let n = xa_list_len(ts);
    if (numberp(idx) && (!f64p(idx))) {
        let ridx = (if (idx < 0) { (n + idx) } else { idx });
        if ((ridx < 0) || (ridx >= n)) {
            panic!("{}", concat("Type error in ", concat(state[0], concat(": tuple index ", concat(idx.to_string(), concat(" out of bounds for ", concat(n.to_string(), "-tuple")))))));
        } else {
            let dyn2 = xa_gtyp_chk_arg_pairs(
                hn,
                vec![tval],
                vec![xa_gtyp_bot_exp(tval, nth(ridx, ts), head(dyn1))],
                state,
                dyn1
            );
            cons(
                xa_gtyp_resolve_eval(
                    vec!["g", "tuple", xa_gtyp_bot_keep_slots(ts, tval, ridx, 0, head(dyn2), None)],
                    head(dyn2),
                    None
                ),
                dyn2
            )
        }
    } else {
        let fr = xa_gtyp_fits_all_slots(ts, tval, dyn1);
        if al_truthy(&(head(fr))) {
            cons(
                xa_gtyp_resolve_eval(
                    vec!["g", "tuple", xa_gtyp_bot_keep_slots(ts, tval, None, 0, head(tail(fr)), None)],
                    head(tail(fr)),
                    None
                ),
                tail(fr)
            )
        } else {
            xa_gtyp_vecset_tuple_dyn(t0, ts, tval, state, dyn1)
        }
    }
}

/// Extracts the lowercase struct name from `(quote __struct_<name>)`, or nil.
pub fn xa_gtyp_quoted_struct_tag(q: Val) -> Val {
    if (pairp(q) &&
        (head(q) == sym("quote")) &&
        pairp(tail(q)) &&
        tail(tail(q)).is_none() &&
        symbolp(nth(1, q))) {
        let qs = string_downcase((nth(1, q)).to_string());
        if ((qs.len() >= 10) &&
            ((&qs[0..9] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__struct_")) {
            (&qs[9..qs.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else {
            None
        }
    } else {
        None
    }
}

/// Extracts the lowercase symbol name from `(quote <sym>)`, or nil.
pub fn xa_gtyp_quoted_sym_tag(q: Val) -> Val {
    if (pairp(q) &&
        (head(q) == sym("quote")) &&
        pairp(tail(q)) &&
        tail(tail(q)).is_none() &&
        symbolp(nth(1, q)) &&
        (!((nth(1, q)).is_none()))) {
        string_downcase((nth(1, q)).to_string())
    } else {
        None
    }
}

/// Extracts `(var-name . is-vecref)` from an unshadowed `(at v 0)` or `(vec-ref v 0)` expression, or nil.
pub fn xa_gtyp_slot0_var(e: Val, env: Val, state: Val) -> Val {
    if (pairp(e) &&
        symbolp(head(e)) &&
        al_truthy(&({
            let bn = xa_bi_name(head(e).to_string());
            if ((bn == "vec-ref") || (bn == "at")) {
                xa_gtyp_unshadowed_bi_p(head(e).to_string(), env, state)
            } else {
                None
            }
        })) &&
        (xa_list_len(tail(e)) == 2) &&
        symbolp(nth(1, e)) &&
        (!((nth(1, e)).is_none())) &&
        (nth(2, e) == 0)) {
        cons((nth(1, e)).to_string(), (xa_bi_name(head(e).to_string()) == "vec-ref"))
    } else {
        None
    }
}

/// True when union member `m` is NOT a tagged tuple whose slot-0 singleton symbol provably differs from `tag`.
pub fn xa_gtyp_tuple_tag_may_p(m: Val, tag: Val, subst: Val) -> Val {
    let d = xa_gtyp_deref(m, subst);
    if (pairp(d) && (head(d) == "g") && (nth(1, d) == "tuple") && pairp(nth(2, d))) {
        let s0 = xa_gtyp_deref(head(nth(2, d)), subst);
        if al_truthy(&(xa_sym_lit_p(s0))) {
            (xa_sym_lit_name(s0) == tag)
        } else {
            true
        }
    } else {
        true
    }
}

/// Filters closed-union members `ms` to those whose slot-0 tag can equal `tag`.
pub fn xa_gtyp_narrow_tuple_tag_ms(ms: Val, tag: Val, subst: Val, acc: Val) -> Val {
    if ms.is_none() {
        reverse(acc)
    } else {
        xa_gtyp_narrow_tuple_tag_ms(tail(ms), tag, subst, if al_truthy(&(xa_gtyp_tuple_tag_may_p(head(ms), tag, subst))) {
            cons(head(ms), acc)
        } else {
            acc
        })
    }
}

/// Narrows a closed-union local in `env` on an unshadowed boxed-struct tag test `(eq (vec-ref v 0) '__struct_<base>)`
/// or tagged-tuple discriminant test `(eq (at|vec-ref v 0) '<sym>)`. Only `vec-ref` narrows structs because `at` also
/// indexes lists and pairs that can carry a struct tag symbol at index 0.
pub fn xa_gtyp_narrow_struct_tag_env(c: Val, mset: Val, env: Val, state: Val, dyn_: Val) -> Val {
    if (pairp(c) &&
        symbolp(head(c)) &&
        (xa_list_len(tail(c)) == 2) &&
        al_truthy(&({
            let rhn = head(c).to_string();
            (if (xa_bi_name(rhn) == "eq") { xa_gtyp_unshadowed_bi_p(rhn, env, state) } else { None })
        }))) {
        let a = nth(1, c);
        let b = nth(2, c);
        let va = xa_gtyp_slot0_var(a, env, state);
        let vb = (if va.is_none() { xa_gtyp_slot0_var(b, env, state) } else { None });
        let vpr = (if (!va.is_none()) { va } else { vb });
        let vn = (if pairp(vpr) { head(vpr) } else { None });
        let is_vr = (if pairp(vpr) { tail(vpr) } else { None });
        let qexpr = (if (!va.is_none()) { b } else { a });
        let stag = (if ((!vn.is_none()) && al_truthy(&(is_vr))) { xa_gtyp_quoted_struct_tag(qexpr) } else { None });
        let qsym = (if (vn.is_none() || (!stag.is_none())) { None } else { xa_gtyp_quoted_sym_tag(qexpr) });
        if (vn.is_none() || (stag.is_none() && qsym.is_none()) || al_truthy(&(xa_sb_has_p(vn, mset)))) {
            env
        } else {
            let hit = xa_avl_get(vn, head(env));
            if hit.is_none() {
                env
            } else {
                let cur = xa_gtyp_deref_raw(tail(hit), head(dyn_));
                if xa_gtyp_or_p(cur).is_none() {
                    env
                } else if (!stag.is_none()) {
                    let sres = xa_gtyp_narrow_struct_type(stag, cur, true, true, true, head(dyn_), state[3]);
                    if sres.is_none() {
                        env
                    } else {
                        xa_gtyp_env_put(vn, tail(sres), env)
                    }
                } else {
                    let ms = nth(1, cur);
                    let kept = xa_gtyp_narrow_tuple_tag_ms(ms, qsym, head(dyn_), None);
                    if (pairp(kept) && (xa_list_len(kept) < xa_list_len(ms))) {
                        xa_gtyp_env_put(vn, (if tail(kept).is_none() { head(kept) } else { xa_gtyp_mk_or(kept) }), env)
                    } else {
                        env
                    }
                }
            }
        }
    } else {
        env
    }
}

