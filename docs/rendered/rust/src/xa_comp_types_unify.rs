// [Alien pure view (rust) | 172 fns, 0 structs | 0 effectful]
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

/// Sub-effecting check: returns `t` when actual effect `eff1` is permitted by expected effect `eff2`
/// (an unconstrained `nil` actual effect cannot satisfy an explicit monomorphic effect bound).
pub fn xa_gtyp_eff_sub_p(eff1: Val, eff2: Val) -> Val {
    if eff2.is_none() {
        true
    } else if al_truthy(&(xa_gtyp_evars_has_euv_p(nth(2, eff2)))) {
        true
    } else if eff1.is_none() {
        None
    } else {
        if ((nth(1, eff1) & nth(1, eff2)) == nth(1, eff1)) {
            xa_gtyp_evars_subset_p(nth(2, eff1), nth(2, eff2))
        } else {
            None
        }
    }
}

/// True when an effect record pins a DEFINITE effect (a capability set, `!pure` or a rigid effect variable) rather
/// than `!dyn`, which already admits every effect, or an instantiated call-site placeholder still to be bound.
pub fn xa_gtyp_eff_definite_p(ef: Val) -> Val {
    (
        pairp(ef) &&
        (
            (head(ef) == "eff") &&
            (((nth(1, ef) & 256) == 0) && (xa_gtyp_evars_has_euv_p(nth(2, ef))).is_none())
        )
    )
}

/// True when type `t0` (bound unification variables followed through `subst`) makes a definite effect claim in a
/// POSITIVE position: a nominal effect argument (`(Router !pure)`) or a function type's effect (`(fn (i64) i64 !e)`)
/// that is `xa-gtyp-eff-definite-p`, wherever the holder reads a value of the type (the type itself, a function's
/// effect and result, a container's elements) or receives one back through a callback (a parameter of a parameter).
/// A user nominal whose declared fields make such a claim (`xa-gtyp-nom-claim-p`) and a type parameter a generic
/// re-check marks (`xa-gtyp-tp-marked-p`, or `xa-gtyp-tp-nmarked-p` in the negative reading) claim too. A function's own parameters are negative: they only constrain
/// what the holder passes in. Effects are erased at runtime, so no value of unknown type may be cast to such a type:
/// a `(Router !pure)` forged from `any` would let an effect-tracked call through it run its real effect uncharged.
pub fn xa_gtyp_eff_claim_p(stk: Val, subst: Val, n: Val) -> Val {
    xa_gtyp_eff_claim_pol_p(xa_gtyp_claim_push_pol(stk, true, None), subst, n)
}

/// Pushes each type of `xs` onto worklist `rem` as a `(type . positive-p)` item of polarity `pol`.
pub fn xa_gtyp_claim_push_pol(xs: Val, pol: Val, rem: Val) -> Val {
    if pairp(xs).is_none() {
        rem
    } else {
        xa_gtyp_claim_push_pol(tail(xs), pol, cons(cons(head(xs), pol), rem))
    }
}

/// Pushes each type argument of a `("g"/"m" name args)` term onto `xa-gtyp-eff-claim-pol-p`'s worklist using
/// that parameter's computed variance (`'strict` pushes both polarities, `'contra` flips `pos`).
pub fn xa_gtyp_claim_push_g(name: Val, args: Val, pos: Val, idx: Val, subst: Val, rem: Val) -> Val {
    if pairp(args).is_none() {
        rem
    } else {
        let m = xa_gtyp_inv_mode_at(name, xa_gtyp_inv_mode(name), idx, subst);
        let a = head(args);
        let rem1 = (if al_eq(m, sym("strict")) { cons(cons(a, true), cons(cons(a, None), rem)) } else { (if al_eq(m, sym("contra")) { cons(cons(a, (!al_truthy(&(pos)))), rem) } else { cons(cons(a, pos), rem) }) });
        xa_gtyp_claim_push_g(name, tail(args), pos, (idx + 1), subst, rem1)
    }
}

/// Worker of `xa-gtyp-eff-claim-p` over `(type . positive-p)` items; a function type's parameters flip polarity,
/// parameterized containers/nominals apply each argument position's computed variance (`xa-gtyp-claim-push-g`), and a
/// user nominal claims through the table of its item's polarity (`xa-gtyp-nom-pol-claim-p`).
pub fn xa_gtyp_eff_claim_pol_p(stk: Val, subst: Val, n: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let it = head(stk);
        let t0 = xa_gtyp_deref(head(it), subst);
        let pos = tail(it);
        let rem = tail(stk);
        if (n > (4 * xa_gtyp_size_lim())) {
            true
        } else if pairp(t0).is_none() {
            if (stringp(t0) && al_truthy(&(xa_gtyp_nom_pol_claim_p(t0, pos, subst)))) {
                true
            } else {
                xa_gtyp_eff_claim_pol_p(rem, subst, (n + 1))
            }
        } else if (head(t0) == "eff") {
            if (al_truthy(&(pos)) && al_truthy(&(xa_gtyp_eff_definite_p(t0)))) {
                true
            } else {
                xa_gtyp_eff_claim_pol_p(rem, subst, (n + 1))
            }
        } else if (head(t0) == "fn") {
            if (al_truthy(&(pos)) && al_truthy(&(xa_gtyp_eff_definite_p(xa_gtyp_fn_eff(t0))))) {
                true
            } else {
                xa_gtyp_eff_claim_pol_p(cons(cons(nth(2, t0), pos), xa_gtyp_claim_push_pol(nth(1, t0), (!al_truthy(&(pos))), rem)), subst, (n + 1))
            }
        } else if ((head(t0) == "g") || (head(t0) == "m")) {
            if al_truthy(&(xa_gtyp_nom_pol_claim_p(t0, pos, subst))) {
                true
            } else {
                let lits = xa_nth_safe(3, t0);
                xa_gtyp_eff_claim_pol_p(xa_gtyp_claim_push_g(nth(1, t0), nth(2, t0), pos, 0, subst, (if pairp(lits) { xa_gtyp_claim_push_pol(lits, pos, rem) } else { rem })), subst, (n + 1))
            }
        } else if (head(t0) == "tp") {
            if al_truthy(&(if al_truthy(&(pos)) {
                xa_gtyp_tp_marked_p(nth(1, t0), subst)
            } else {
                xa_gtyp_tp_nmarked_p(nth(1, t0), subst)
            })) {
                true
            } else {
                xa_gtyp_eff_claim_pol_p(rem, subst, (n + 1))
            }
        } else if (head(t0) == "h") {
            let lits = xa_nth_safe(2, t0);
            xa_gtyp_eff_claim_pol_p(xa_gtyp_claim_push_pol(xa_gtyp_het_obl(t0), pos, (if pairp(lits) { xa_gtyp_claim_push_pol(lits, pos, rem) } else { rem })), subst, (n + 1))
        } else if ((head(t0) == "or") || (head(t0) == "values")) {
            xa_gtyp_eff_claim_pol_p(xa_gtyp_claim_push_pol(nth(1, t0), pos, rem), subst, (n + 1))
        } else if (head(t0) == "?") {
            xa_gtyp_eff_claim_pol_p(cons(cons(nth(1, t0), pos), rem), subst, (n + 1))
        } else if (head(t0) == "u") {
            xa_gtyp_eff_claim_pol_p(cons(cons(nth(1, t0), pos), cons(cons(nth(2, t0), pos), rem)), subst, (n + 1))
        } else if (head(t0) == "vn") {
            xa_gtyp_eff_claim_pol_p(cons(cons(nth(2, t0), pos), rem), subst, (n + 1))
        } else {
            xa_gtyp_eff_claim_pol_p(rem, subst, (n + 1))
        }
    }
}

/// True when an unknown actual (`any`, or the bare `fn` / container name standing for every instance) may NOT be
/// cast to expected type `t2` because `t2` makes a definite effect claim (`xa-gtyp-eff-claim-p`).
pub fn xa_gtyp_eff_cast_bad_p(t2: Val, subst: Val) -> Val {
    if (!t2.is_none()) {
        if (!(t2 == "__err__")) {
            al_or(xa_gtyp_claim_bot_p(vec![t2], subst), || xa_gtrec_cast_bad_p(t2, subst))
        } else {
            None
        }
    } else {
        None
    }
}

/// True when a type in `ts` makes a definite effect claim (`xa-gtyp-eff-claim-p`) or holds a bottom slot `"__err__"` in
/// a POSITIVE position (bound unification variables followed): a bottom slot claims its values never exist, which no
/// unknown or wider value satisfies, so every guard keeping a claiming type against `any` must keep bottom out too.
pub fn xa_gtyp_claim_bot_p(ts: Val, subst: Val) -> Val {
    al_or(
        xa_gtyp_eff_claim_p(ts, subst, 0),
        || xa_gtyp_bot_pos_loop(xa_gtyp_claim_push_pol(ts, true, None), subst, 0, None)
    )
}

/// Worker of `xa-gtyp-claim-bot-p` over `(type . positive-p)` items (a function type's parameters flip polarity, the
/// top-level bottom of an item counts only below the root), true on a positive `"__err__"` below the root.
pub fn xa_gtyp_bot_pos_loop(stk: Val, subst: Val, n: Val, seen: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let it = head(stk);
        let raw = head(it);
        let pos = tail(it);
        let mk = if (pairp(raw) && (head(raw) == "uv") && pairp(tail(raw))) {
            concat((xa_gtyp_uv_key(nth(1, raw))).to_string(), (if al_truthy(&(pos)) { "+" } else { "-" }))
        } else {
            None
        };
        let t0 = if ((!mk.is_none()) && (!((xa_sb_has_p(mk, seen)).is_none()))) {
            None
        } else {
            xa_gtyp_deref(raw, subst)
        };
        let seen_2 = (if mk.is_none() { seen } else { xa_avl_put(mk, true, seen) });
        let rem = tail(stk);
        if (n > (4 * xa_gtyp_size_lim())) {
            true
        } else if pairp(t0).is_none() {
            if (al_truthy(&(pos)) && (t0 == "__err__") && (n > 0)) {
                true
            } else {
                xa_gtyp_bot_pos_loop(rem, subst, (n + 1), seen_2)
            }
        } else if (head(t0) == "fn") {
            xa_gtyp_bot_pos_loop(cons(cons(nth(2, t0), pos), xa_gtyp_claim_push_pol(nth(1, t0), (!al_truthy(&(pos))), rem)), subst, (n + 1), seen_2)
        } else if ((head(t0) == "g") || (head(t0) == "m")) {
            let lits = xa_nth_safe(3, t0);
            xa_gtyp_bot_pos_loop(xa_gtyp_claim_push_g(nth(1, t0), nth(2, t0), pos, 0, subst, (if pairp(lits) { xa_gtyp_claim_push_pol(lits, pos, rem) } else { rem })), subst, (n + 1), seen_2)
        } else if (head(t0) == "h") {
            let lits = xa_nth_safe(2, t0);
            xa_gtyp_bot_pos_loop((if pairp(lits) { xa_gtyp_claim_push_pol(lits, pos, rem) } else { rem }), subst, (n + 1), seen_2)
        } else if ((head(t0) == "or") || (head(t0) == "values")) {
            xa_gtyp_bot_pos_loop(xa_gtyp_claim_push_pol(nth(1, t0), pos, rem), subst, (n + 1), seen_2)
        } else if (head(t0) == "?") {
            xa_gtyp_bot_pos_loop(cons(cons(nth(1, t0), pos), rem), subst, (n + 1), seen_2)
        } else if (head(t0) == "u") {
            xa_gtyp_bot_pos_loop(cons(cons(nth(1, t0), pos), cons(cons(nth(2, t0), pos), rem)), subst, (n + 1), seen_2)
        } else if (head(t0) == "vn") {
            xa_gtyp_bot_pos_loop(cons(cons(nth(2, t0), pos), rem), subst, (n + 1), seen_2)
        } else {
            xa_gtyp_bot_pos_loop(rem, subst, (n + 1), seen_2)
        }
    }
}

/// True when unification variable key `key` is RIGID in `subst`: its binding was fixed by a receiver (it flowed into a
/// type holding bottom), so its bottom slots must stay empty and are never refilled.
pub fn xa_gtyp_rigid_key_p(key: Val, subst: Val) -> Val {
    let rs = subst.get(" ?rigid");
    ((!rs.is_none()) && (!((xa_sb_has_p(key, rs)).is_none())))
}

/// `subst` with unification variable key `key` marked rigid (`xa-gtyp-rigid-key-p`).
pub fn xa_gtyp_rigid_mark(key: Val, subst: Val) -> Val {
    xa_avl_put(" ?rigid", xa_avl_put(key, true, subst.get(" ?rigid")), subst)
}

/// The binding key of the chain end of the raw term `r` when `r` is a bound, non-rigid unification variable whose binding
/// holds bottom (`xa-gtyp-has-bot-p`), else nil: such a FLEXIBLE binding only ever took values in, so a further value
/// refills its bottom slots (`xa-gtyp-bot-fill`).
pub fn xa_gtyp_flex_bot_key(r: Val, subst: Val) -> Val {
    if (pairp(r) &&
        (head(r) == "uv") &&
        pairp(tail(r)) &&
        (!((subst.get(xa_gtyp_uv_key(nth(1, r)))).is_none()))) {
        let key = xa_gtyp_uv_key(nth(1, xa_gtyp_uv_chain_end(r, subst)));
        if ((xa_gtyp_rigid_key_p(key, subst)).is_none() &&
            al_truthy(&(xa_gtyp_has_bot_p(subst.get(key), subst)))) {
            key
        } else {
            None
        }
    } else {
        None
    }
}

/// True when an invariant or contravariant argument of `("g"/"m" name args)` claims in either polarity, so a branch join or bare `let` annotation must keep that contract.
pub fn xa_gtyp_eff_erase_args_bad_p(name: Val, mode: Val, args: Val, idx: Val, subst: Val) -> Val {
    if pairp(args).is_none() {
        None
    } else {
        let m = xa_gtyp_inv_mode_at(name, mode, idx, subst);
        if ((al_eq(m, sym("strict")) || al_eq(m, sym("contra"))) &&
            al_truthy(&(xa_gtyp_eff_claim_either_p(head(args), subst)))) {
            true
        } else {
            xa_gtyp_eff_erase_args_bad_p(name, mode, tail(args), (idx + 1), subst)
        }
    }
}

/// Wrapper testing whether collapsing `t1` (`("g"/"m" name args)` or `("vn" ...)`) to a bare type string discards an
/// invariant or contravariant definite effect claim, or a negative effect obligation its readers would see as `any`
/// (`xa-gtyp-erase-neg-p`, `(list pure-g)` as `list`, `(vec pure-g 1)` as `vec`).
pub fn xa_gtyp_eff_erase_bad_p(t1: Val, subst: Val) -> Val {
    al_or(
        (if al_truthy(&(xa_gtyp_vn_p(t1))) { xa_gtyp_eff_claim_neg_p(nth(2, t1), subst) } else { None }),
        || if pairp(t1) {
            if ((head(t1) == "g") || (head(t1) == "m")) {
                al_or(
                    xa_gtyp_eff_erase_args_bad_p(nth(1, t1), xa_gtyp_inv_mode(nth(1, t1)), nth(2, t1), 0, subst),
                    || xa_gtyp_erase_neg_p(t1, subst)
                )
            } else {
                None
            }
        } else {
            None
        }
    )
}

/// Binds every unbound unification variable inside expected type `t2` to `any` when an unknown actual meets it,
/// as when `(g x)` passes an `any` to the open parameter of `(lambda (y) y)`, or `(pick x r)` of
/// `(def (pick A) ((xs (list A)) (d A)) -> A ...)` an `any` or bare-`list` `x`. A variable that absorbed an unknown
/// value is `any` from then on, exactly as one meeting a heterogeneous slot is: binding it later to `(Router !pure)`
/// (here through `d`) would let every value it types, the unknown one included, pass for a pure router. A variable
/// already bound is left alone, except that a flexible binding holding bottom (`xa-gtyp-flex-bot-key`) has its bottom
/// slots refilled with `any`: `(pick (None) x)` with an unknown `x` is an `(Opt any)`, never an `(Opt __err__)`.
pub fn xa_gtyp_absorb_unk_deep(t2: Val, subst: Val) -> Val {
    xa_gtyp_absorb_deep_loop(vec![t2], subst, 0)
}

/// Worker of `xa-gtyp-absorb-unk-deep` over a worklist of type terms (bounded by 4x `xa-gtyp-size-lim` nodes).
pub fn xa_gtyp_absorb_deep_loop(stk: Val, subst: Val, n: Val) -> Val {
    if stk.is_none() {
        subst
    } else {
        let _c = xa_gtyp_size_chk_in(n, (4 * xa_gtyp_size_lim()), subst);
        let fk = xa_gtyp_flex_bot_key(head(stk), subst);
        let subst_2 = if fk.is_none() {
            subst
        } else {
            xa_avl_put(
                fk,
                xa_gtyp_resolve_eval(xa_gtyp_bot_fill(None, subst.get(fk), subst), subst, None),
                subst
            )
        };
        let t0 = xa_gtyp_deref(head(stk), subst_2);
        let rem = tail(stk);
        if pairp(t0).is_none() {
            xa_gtyp_absorb_deep_loop(rem, subst_2, (n + 1))
        } else if (head(t0) == "uv") {
            xa_gtyp_absorb_deep_loop(rem, xa_avl_put(xa_gtyp_uv_key(nth(1, t0)), None, subst_2), (n + 1))
        } else if ((head(t0) == "g") || (head(t0) == "m")) {
            let lits = xa_nth_safe(3, t0);
            xa_gtyp_absorb_deep_loop(xa_rev_prepend(nth(2, t0), (if pairp(lits) { xa_rev_prepend(lits, rem) } else { rem })), subst_2, (n + 1))
        } else if (head(t0) == "fn") {
            xa_gtyp_absorb_deep_loop(cons(nth(2, t0), xa_rev_prepend(nth(1, t0), rem)), subst_2, (n + 1))
        } else if (head(t0) == "h") {
            let lits = xa_nth_safe(2, t0);
            xa_gtyp_absorb_deep_loop((if pairp(lits) { xa_rev_prepend(lits, rem) } else { rem }), subst_2, (n + 1))
        } else if ((head(t0) == "or") || (head(t0) == "values")) {
            xa_gtyp_absorb_deep_loop(xa_rev_prepend(nth(1, t0), rem), subst_2, (n + 1))
        } else if (head(t0) == "?") {
            xa_gtyp_absorb_deep_loop(cons(nth(1, t0), rem), subst_2, (n + 1))
        } else if (head(t0) == "u") {
            xa_gtyp_absorb_deep_loop(cons(nth(1, t0), cons(nth(2, t0), rem)), subst_2, (n + 1))
        } else if (head(t0) == "vn") {
            xa_gtyp_absorb_deep_loop(cons(nth(2, t0), rem), xa_vlu_tx_absorb_slot(nth(3, t0), subst_2), (n + 1))
        } else {
            xa_gtyp_absorb_deep_loop(rem, subst_2, (n + 1))
        }
    }
}

/// Name of the user nominal a resolved term refers to: the `"struct:<name>"` string a struct or ADT evaluates to
/// (`"data:"` / `"adt:"` too), the nominal code `"nt:<name>:<rk>"` of a newtype, or the head of a `("g" name args)`
/// application; else nil.
pub fn xa_gtyp_claim_nom_name(t0: Val) -> Val {
    if stringp(t0) {
        let n = t0.len();
        if ((n > 7) && al_truthy(&(string_eq_at(t0, 0, "struct:")))) {
            (&t0[7..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else if ((n > 5) && al_truthy(&(string_eq_at(t0, 0, "data:")))) {
            (&t0[5..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else if ((n > 4) && al_truthy(&(string_eq_at(t0, 0, "adt:")))) {
            (&t0[4..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else if al_truthy(&(xa_nt_code_p(t0))) {
            xa_nt_code_name(t0)
        } else {
            None
        }
    } else if (pairp(t0) && ((head(t0) == "g") || (head(t0) == "m")) && stringp(nth(1, t0))) {
        nth(1, t0)
    } else {
        None
    }
}

/// True when the user nominal `t0` names is in the effect-claim table `xa-gtyp-init-dyn` seeds into `subst` under
/// `" ?eclaims"` (`xa-gtyp-claim-noms`): one of its declared fields, such as the `r` of
/// `(struct Holder2 (r (Router !pure)))`, makes a definite effect claim no type argument of it covers.
pub fn xa_gtyp_nom_claim_p(t0: Val, subst: Val) -> Val {
    xa_gtyp_nom_tbl_claim_p(t0, " ?eclaims", subst)
}

/// True when the user nominal `t0` names is in the NEGATIVE effect-claim table (`" ?enclaims"`): a declared field owes
/// an obligation its holder must supply, as `(struct Box (f (fn ((fn (i64) i64 !pure)) i64)))` makes every caller of
/// `f` pass a pure callback, so a Box escaping into `any` would let an index read hand `f` an impure one.
pub fn xa_gtyp_nom_negclaim_p(t0: Val, subst: Val) -> Val {
    xa_gtyp_nom_tbl_claim_p(t0, " ?enclaims", subst)
}

/// The nominal claim read in polarity `pos`: the positive table for a positive item, the negative table otherwise.
pub fn xa_gtyp_nom_pol_claim_p(t0: Val, pos: Val, subst: Val) -> Val {
    if al_truthy(&(pos)) {
        xa_gtyp_nom_claim_p(t0, subst)
    } else {
        xa_gtyp_nom_negclaim_p(t0, subst)
    }
}

/// True when the user nominal `t0` names is an entry of the claim table stored under `key` in `subst`.
pub fn xa_gtyp_nom_tbl_claim_p(t0: Val, key: Val, subst: Val) -> Val {
    let tbl = (if subst.is_none() { None } else { subst.get(key) });
    if (!tbl.is_none()) {
        {
            let nm = xa_gtyp_claim_nom_name(t0);
            ((!nm.is_none()) && (!tbl.get(nm).is_none()))
        }
    } else {
        None
    }
}

/// True when rigid type parameter `nm` (or the root of a derived opaque pair) is marked effect-carrying in `subst`
/// (`" ?efftp"`, seeded by `xa-gtyp-init-dyn` for the generic re-check `xa-gtyp-eff-tp-recheck` runs on claiming calls).
pub fn xa_gtyp_tp_marked_p(nm: Val, subst: Val) -> Val {
    let ms = (if subst.is_none() { None } else { subst.get(" ?efftp") });
    let root = xa_gtyp_tp_root_name(nm);
    if (!ms.is_none()) {
        (if (!(root == "")) { xa_sb_has_p(root, ms) } else { None })
    } else {
        None
    }
}

/// True when rigid type parameter `nm` (or the root of a derived opaque pair) is marked as owing a negative effect
/// obligation (`" ?effntp"`): the re-check of a generic a call instantiates with such a type, as `(launder pure-g)`.
pub fn xa_gtyp_tp_nmarked_p(nm: Val, subst: Val) -> Val {
    let ms = (if subst.is_none() { None } else { subst.get(" ?effntp") });
    let root = xa_gtyp_tp_root_name(nm);
    if (!ms.is_none()) {
        (if (!(root == "")) { xa_sb_has_p(root, ms) } else { None })
    } else {
        None
    }
}

/// Joins two field-use variances in the lattice `'none < ('cov, 'contra) < 'inv` (`'invt`, invariant for type parameters but effect-transparent, normalizes to `'inv` at the parameter).
pub fn xa_gtyp_var_join(v1: Val, v2: Val) -> Val {
    if al_eq(v1, sym("none")) {
        v2
    } else if al_eq(v2, sym("none")) {
        v1
    } else if al_eq(v1, v2) {
        v1
    } else {
        sym("inv")
    }
}

/// Composes an enclosing polarity `outer` with a nested parameter variance `inner` (`contra * contra = cov`).
pub fn xa_gtyp_var_compose(outer: Val, inner: Val) -> Val {
    if (al_eq(outer, sym("none")) || al_eq(inner, sym("none"))) {
        sym("none")
    } else if (al_eq(outer, sym("inv")) ||
        al_eq(inner, sym("inv")) ||
        al_eq(outer, sym("invt")) ||
        al_eq(inner, sym("invt"))) {
        sym("inv")
    } else if al_eq(outer, sym("cov")) {
        inner
    } else if al_eq(inner, sym("cov")) {
        outer
    } else {
        sym("cov")
    }
}

/// Builds a list of `n` `'none` entries as the initial variance vector for a generic struct or ADT.
pub fn xa_gtyp_tvar_init_list(n: Val, acc: Val) -> Val {
    if (n <= 0) {
        acc
    } else {
        xa_gtyp_tvar_init_list((n - 1), cons(sym("none"), acc))
    }
}

/// Collects `(name tparams raw-fields)` records for every generic `" ?typmeta:<name>"` in `st0` and seeds
/// `tbl` with all-`'none` variance lists, returning `(decls . tbl)`.
pub fn xa_gtyp_tvar_decls(keys: Val, st0: Val, decls: Val, tbl: Val) -> Val {
    if keys.is_none() {
        cons(decls, tbl)
    } else {
        let k = head(keys);
        if (stringp(k) && (k.len() > 10) && al_truthy(&(string_eq_at(k, 0, " ?typmeta:")))) {
            let tm = st0.get(k);
            let ntp = nth(0, tm);
            if (numberp(ntp) && (ntp > 0)) {
                let nm = (&k[10..k.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                let tps = nth(1, tm);
                let raws = if al_truthy(&(xa_nth_safe(3, tm))) {
                    xa_data_vars_raw_types(nth(2, tm), None)
                } else {
                    nth(2, tm)
                };
                xa_gtyp_tvar_decls(tail(keys), st0, cons(vec![nm, tps, raws], decls), xa_avl_put(nm, xa_gtyp_tvar_init_list(xa_list_len(tps), None), tbl))
            } else {
                xa_gtyp_tvar_decls(tail(keys), st0, decls, tbl)
            }
        } else {
            xa_gtyp_tvar_decls(tail(keys), st0, decls, tbl)
        }
    }
}

/// Seeds a per-declaration parameter->variance AVL map from formal names `tps` and their current variances `vs`.
pub fn xa_gtyp_tvar_vmap_seed(tps: Val, vs: Val, acc: Val) -> Val {
    if (tps.is_none() || vs.is_none()) {
        acc
    } else {
        xa_gtyp_tvar_vmap_seed(tail(tps), tail(vs), xa_avl_put(head(tps), head(vs), acc))
    }
}

/// Reads back the ordered variance list for `tps` from `vmap`.
pub fn xa_gtyp_tvar_vmap_read(tps: Val, vmap: Val, acc: Val) -> Val {
    if tps.is_none() {
        reverse(acc)
    } else {
        let hit = xa_avl_get(head(tps), vmap);
        xa_gtyp_tvar_vmap_read(tail(tps), vmap, cons((if hit.is_none() { sym("inv") } else { tail(hit) }), acc))
    }
}

/// Pushes each raw type expression in `xs` onto worklist `rem` with polarity `pol` (skipping `'none`).
pub fn xa_gtyp_tvar_push_pol(xs: Val, pol: Val, rem: Val) -> Val {
    if (pairp(xs).is_none() || al_eq(pol, sym("none"))) {
        rem
    } else {
        xa_gtyp_tvar_push_pol(tail(xs), pol, cons(cons(head(xs), pol), rem))
    }
}

/// Pushes arguments `args` of a user generic application using its current parameter variances `vs` composed
/// with `pol`, skipping positions whose composed variance is `'none`.
pub fn xa_gtyp_tvar_push_nom(args: Val, vs: Val, pol: Val, rem: Val) -> Val {
    if (pairp(args).is_none() || pairp(vs).is_none()) {
        rem
    } else {
        let p1 = xa_gtyp_var_compose(pol, head(vs));
        xa_gtyp_tvar_push_nom(tail(args), tail(vs), pol, (if al_eq(p1, sym("none")) { rem } else { cons(cons(head(args), p1), rem) }))
    }
}

/// Marks every parameter in `tps` as `'inv` (fail-closed fallback on worklist budget exhaustion).
pub fn xa_gtyp_tvar_all_inv(tps: Val, acc: Val) -> Val {
    if tps.is_none() {
        acc
    } else {
        xa_gtyp_tvar_all_inv(tail(tps), xa_avl_put(head(tps), sym("inv"), acc))
    }
}

/// Explicit-stack walk over `(raw-type . polarity)` items updating `vmap` for one generic struct or ADT under
/// the current module variance table `tbl`. Builtin `pid` and mutable `!vec`/`!map` force `'inv`, `fn` params
/// flip polarity, immutable containers preserve polarity, and unknown nominals or budget overflow fail closed.
pub fn xa_gtyp_tvar_walk(stk: Val, tps: Val, tbl: Val, vmap: Val, n: Val) -> Val {
    if stk.is_none() {
        vmap
    } else if (n > (4 * xa_gtyp_size_lim())) {
        xa_gtyp_tvar_all_inv(tps, None)
    } else {
        let it = head(stk);
        let x = head(it);
        let pol = tail(it);
        let rem = tail(stk);
        if (x.is_none() || al_eq(pol, sym("none"))) {
            xa_gtyp_tvar_walk(rem, tps, tbl, vmap, (n + 1))
        } else if symbolp(x) {
            let low = string_downcase(x.to_string());
            let hit = xa_avl_get(low, vmap);
            xa_gtyp_tvar_walk(rem, tps, tbl, if hit.is_none() {
                vmap
            } else {
                xa_avl_put(
                    low,
                    xa_gtyp_var_join(tail(hit), (if al_eq(pol, sym("invt")) { sym("inv") } else { pol })),
                    vmap
                )
            }, (n + 1))
        } else if pairp(x).is_none() {
            xa_gtyp_tvar_walk(rem, tps, tbl, vmap, (n + 1))
        } else if al_truthy(&(xa_eff_list_targ_p(x))) {
            xa_gtyp_tvar_walk(xa_gtyp_tvar_push_pol(x, pol, rem), tps, tbl, vmap, (n + 1))
        } else if (al_truthy(&(xa_proper_list_p(x))) && symbolp(head(x))) {
            let hs = string_downcase(head(x).to_string());
            let args = tail(x);
            if (hs == "fn") {
                let fps = xa_nth_safe(0, args);
                let fret = xa_nth_safe(1, args);
                let feff = xa_nth_safe(2, args);
                let r1 = if feff.is_none() {
                    rem
                } else {
                    cons(cons(feff, (if al_eq(pol, sym("invt")) { sym("cov") } else { pol })), rem)
                };
                let r2 = cons(cons(fret, pol), r1);
                let r3 = if al_truthy(&(xa_proper_list_p(fps))) {
                    xa_gtyp_tvar_push_pol(fps, xa_gtyp_var_compose(pol, sym("contra")), r2)
                } else {
                    r2
                };
                xa_gtyp_tvar_walk(r3, tps, tbl, vmap, (n + 1))
            } else if al_truthy(&(xa_str_in(hs, "pid", "!vec", "!map"))) {
                xa_gtyp_tvar_walk(xa_gtyp_tvar_push_pol(args, sym("inv"), rem), tps, tbl, vmap, (n + 1))
            } else if al_truthy(&(xa_str_in(hs, "pair", "tuple", "future"))) {
                xa_gtyp_tvar_walk(xa_gtyp_tvar_push_pol(args, sym("invt"), rem), tps, tbl, vmap, (n + 1))
            } else if (hs == "map") {
                xa_gtyp_tvar_walk(xa_gtyp_tvar_push_map(args, pol, rem), tps, tbl, vmap, (n + 1))
            } else if al_truthy(&(xa_str_in(hs, "vec", "list", "pvec", "?", "or", "values"))) {
                xa_gtyp_tvar_walk(xa_gtyp_tvar_push_pol(args, pol, rem), tps, tbl, vmap, (n + 1))
            } else if al_truthy(&(xa_str_in(hs, "record", "!record"))) {
                xa_gtyp_tvar_walk(xa_gtyp_tvar_push_pol(xa_rec_raw_field_types(x), (if (hs == "record") { pol } else { sym("inv") }), rem), tps, tbl, vmap, (n + 1))
            } else if (hs == "struct") {
                xa_gtyp_tvar_walk(rem, tps, tbl, vmap, (n + 1))
            } else {
                let hit = xa_avl_get(hs, tbl);
                if ((!hit.is_none()) && (xa_list_len(tail(hit)) == xa_list_len(args))) {
                    xa_gtyp_tvar_walk(xa_gtyp_tvar_push_nom(args, tail(hit), pol, rem), tps, tbl, vmap, (n + 1))
                } else {
                    xa_gtyp_tvar_walk(xa_gtyp_tvar_push_pol(args, sym("inv"), rem), tps, tbl, vmap, (n + 1))
                }
            }
        } else {
            xa_gtyp_tvar_walk(cons(cons(head(x), sym("inv")), cons(cons(tail(x), sym("inv")), rem)), tps, tbl, vmap, (n + 1))
        }
    }
}

/// One fixpoint pass over all generic struct/ADT declarations `decls`, returning `(changed-p . updated-tbl)`.
pub fn xa_gtyp_tvar_pass(decls: Val, tbl: Val, changed: Val) -> Val {
    if decls.is_none() {
        cons(changed, tbl)
    } else {
        let d = head(decls);
        let nm = nth(0, d);
        let tps = nth(1, d);
        let raws = nth(2, d);
        let old = tail(xa_avl_get(nm, tbl));
        let vmap0 = xa_gtyp_tvar_vmap_seed(tps, old, None);
        let vmap1 = xa_gtyp_tvar_walk(xa_gtyp_tvar_push_pol(raws, sym("cov"), None), tps, tbl, vmap0, 0);
        let cur = xa_gtyp_tvar_vmap_read(tps, vmap1, None);
        if (cur == old) {
            xa_gtyp_tvar_pass(tail(decls), tbl, changed)
        } else {
            xa_gtyp_tvar_pass(tail(decls), xa_avl_put(nm, cur, tbl), true)
        }
    }
}

/// Iterates `xa-gtyp-tvar-pass` to a least fixpoint over the height-2 variance lattice (cycle-safe on recursive
/// and mutually recursive generic structs and ADTs).
pub fn xa_gtyp_tvar_fix(decls: Val, tbl: Val) -> Val {
    let r = xa_gtyp_tvar_pass(decls, tbl, None);
    if al_truthy(&(head(r))) {
        xa_gtyp_tvar_fix(decls, tail(r))
    } else {
        tail(r)
    }
}

/// Computes the field-use variance table (`name -> (v0 v1 ...)`) for all generic structs and ADTs in `st0`,
/// or `nil` when none exist.
pub fn xa_gtyp_tvar_noms(keys: Val, st0: Val) -> Val {
    let dt = xa_gtyp_tvar_decls(keys, st0, None, None);
    if head(dt).is_none() {
        None
    } else {
        xa_gtyp_tvar_fix(head(dt), tail(dt))
    }
}

/// Returns `st0` with its generic struct/ADT field-use variance table stored under `" ?tvar"` when non-empty.
pub fn xa_gtyp_with_tvar_noms(keys: Val, st0: Val) -> Val {
    let tbl = xa_gtyp_tvar_noms(keys, st0);
    if tbl.is_none() {
        st0
    } else {
        map_put(st0, " ?tvar", tbl)
    }
}

/// `st0` with the positive and negative effect-claim tables of its user nominals (`xa-gtyp-claim-noms` over its
/// `keys`) under `" ?eclaims"` and `" ?enclaims"`, each stored when non-empty.
pub fn xa_gtyp_with_claim_noms(keys: Val, st0: Val) -> Val {
    let tbls = xa_gtyp_claim_noms(keys, st0);
    let st1 = (if head(tbls).is_none() { st0 } else { map_put(st0, " ?eclaims", head(tbls)) });
    if tail(tbls).is_none() {
        st1
    } else {
        map_put(st1, " ?enclaims", tail(tbls))
    }
}

/// Effect-claim tables `(positive . negative)` (each `name -> t`, or nil) of the user nominals recorded in `st0`: a
/// struct or ADT whose declared field types make a definite effect claim by themselves in the positive reading
/// (`xa-gtyp-eff-claim-p`), or owe one in the negative reading (`xa-gtyp-eff-claim-neg-p`, as a field
/// `(fn ((fn (i64) i64 !pure)) i64)` does), with its own type parameters rigid and its effect parameters standing
/// for `!dyn` (its type arguments cover those), directly or through a field of another qualifying nominal; iterated
/// to a joint fixpoint over the finite set of declarations. A refined newtype claims positively from the start
/// (`xa-nt-refined-claims`): its predicate is erased like an effect, so no unknown value may be cast into it, and
/// every nominal, generic instantiation or function type holding one inherits the claim through the same guards.
pub fn xa_gtyp_claim_noms(keys: Val, st0: Val) -> Val {
    let decls = xa_gtyp_claim_decls(keys, st0, None);
    let tvtbl = xa_sb_get_val(" ?tvar", st0);
    let rtbl = if al_truthy(&(xa_sb_has_p(" ?nt", st0))) {
        xa_nt_refined_claims(keys, st0, None)
    } else {
        None
    };
    if decls.is_none() {
        cons(rtbl, None)
    } else {
        xa_gtyp_claim_fix(decls, rtbl, None, tvtbl)
    }
}

/// `(name . field-types)` for every user nominal recorded under `" ?typmeta:<name>"` among `keys` of `st0` (an
/// ADT's variants flattened), its field types evaluated with `xa-gtyp-claim-tmap`.
pub fn xa_gtyp_claim_decls(keys: Val, st0: Val, acc: Val) -> Val {
    if keys.is_none() {
        acc
    } else {
        let k = head(keys);
        if (stringp(k) && (k.len() > 10) && al_truthy(&(string_eq_at(k, 0, " ?typmeta:")))) {
            let tm = st0.get(k);
            let raws = if al_truthy(&(xa_nth_safe(3, tm))) {
                xa_data_vars_raw_types(nth(2, tm), None)
            } else {
                nth(2, tm)
            };
            let fts = xa_gtyp_raw_list(raws, xa_gtyp_claim_tmap(nth(1, tm), None), st0, None);
            xa_gtyp_claim_decls(tail(keys), st0, if fts.is_none() {
                acc
            } else {
                cons(
                    cons((&k[10..k.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */), fts),
                    acc
                )
            })
        } else {
            xa_gtyp_claim_decls(tail(keys), st0, acc)
        }
    }
}

/// Type-parameter map of `xa-gtyp-claim-decls`: a type parameter stays a rigid `("tp" name)` and an effect
/// parameter `"!e"` reads as `!dyn`, so only the claims a declaration pins itself count.
pub fn xa_gtyp_claim_tmap(tps: Val, acc: Val) -> Val {
    if pairp(tps).is_none() {
        acc
    } else if (stringp(head(tps)) && (head(tps).len() > 1) && (al_at(head(tps), 0) == 33)) {
        xa_gtyp_claim_tmap(tail(tps), xa_avl_put(head(tps), vec!["eff", 256, None], acc))
    } else if stringp(head(tps)) {
        xa_gtyp_claim_tmap(tail(tps), xa_avl_put(head(tps), vec!["tp", head(tps)], acc))
    } else {
        xa_gtyp_claim_tmap(tail(tps), acc)
    }
}

/// Joint fixpoint of `xa-gtyp-claim-noms` over the positive table `ptbl` and the negative table `ntbl`: each pass reads
/// every pending declaration's fields both ways under the current tables, enters it into the table of each reading
/// that claims and keeps it pending until it is in both; a pass that enters nothing ends the iteration (at most two
/// per declaration, as the tables only grow). Returns `(ptbl . ntbl)`.
pub fn xa_gtyp_claim_fix(decls: Val, ptbl: Val, ntbl: Val, tvtbl: Val) -> Val {
    let r = xa_gtyp_claim_pass(decls, ptbl, ntbl, tvtbl, None, None);
    if al_truthy(&(nth(0, r))) {
        xa_gtyp_claim_fix(nth(3, r), nth(1, r), nth(2, r), tvtbl)
    } else {
        cons(ptbl, ntbl)
    }
}

/// One pass of `xa-gtyp-claim-fix`, returning `(moved-p ptbl ntbl pending)`.
pub fn xa_gtyp_claim_pass(decls: Val, ptbl: Val, ntbl: Val, tvtbl: Val, moved: Val, pend: Val) -> Val {
    if decls.is_none() {
        vec![moved, ptbl, ntbl, pend]
    } else {
        let d = head(decls);
        let nm = head(d);
        let s0 = xa_avl_put(
            " ?enclaims",
            ntbl,
            xa_avl_put(
                " ?eclaims",
                ptbl,
                (if tvtbl.is_none() { None } else { xa_avl_put(" ?tvar", tvtbl, None) })
            )
        );
        let p0 = (!((xa_sb_get_val(nm, ptbl)).is_none()));
        let n0 = (!((xa_sb_get_val(nm, ntbl)).is_none()));
        let p1 = (if al_truthy(&(p0)) { p0 } else { xa_gtyp_eff_claim_p(tail(d), s0, 0) });
        let n1 = if al_truthy(&(n0)) {
            n0
        } else {
            xa_gtyp_eff_claim_pol_p(xa_gtyp_claim_push_pol(tail(d), None, None), s0, 0)
        };
        let moved1 = if al_truthy(&(moved)) {
            moved
        } else {
            al_or(
                (if al_truthy(&(p1)) { (!al_truthy(&(p0))) } else { None }),
                || (if al_truthy(&(n1)) { (!al_truthy(&(n0))) } else { None })
            )
        };
        xa_gtyp_claim_pass(tail(decls), (if (al_truthy(&(p1)) && (!al_truthy(&(p0)))) { xa_avl_put(nm, true, ptbl) } else { ptbl }), (if (al_truthy(&(n1)) && (!al_truthy(&(n0)))) { xa_avl_put(nm, true, ntbl) } else { ntbl }), tvtbl, moved1, (if (al_truthy(&(p1)) && al_truthy(&(n1))) { pend } else { cons(d, pend) }))
    }
}

/// Type parameters among `tps` that a generic instantiation `tmap` binds (under `subst`) to a type making a definite
/// effect claim (`neg` nil), or to one owing a negative effect obligation (`neg` t, `xa-gtyp-eff-claim-neg-p`).
pub fn xa_gtyp_eff_tp_bound(tps: Val, tmap: Val, subst: Val, acc: Val, neg: Val) -> Val {
    if tps.is_none() {
        acc
    } else {
        let hit = xa_avl_get(head(tps), tmap);
        let hot = if (!hit.is_none()) {
            if (!tail(hit).is_none()) {
                if al_truthy(&(neg)) {
                    xa_gtyp_eff_claim_neg_p(tail(hit), subst)
                } else {
                    xa_gtyp_eff_claim_p(vec![tail(hit)], subst, 0)
                }
            } else {
                None
            }
        } else {
            None
        };
        xa_gtyp_eff_tp_bound(tail(tps), tmap, subst, (if al_truthy(&(hot)) { cons(head(tps), acc) } else { acc }), neg)
    }
}

/// Type parameters among `tps` through which a value can flow from the generic back to its caller, judged on the
/// generic's raw signature `ghit` (`(params . ret)`): those occurring in the result type, in a parameter of a
/// function-typed parameter, or anywhere inside a user nominal or `pid` (whose variance is not tracked). A generic
/// declaring no result type returns the type inferred for its body, `grhit` from `grtbl` (`xa-gtyp-inf-ret-tp-out-p`).
/// A parameter met only in plain argument positions such as `(xs (list A))` only receives values, so the body, which
/// sees it rigid, can never hand a forged one to code trusting its instantiation.
pub fn xa_gtyp_tp_out_filter(tps: Val, ghit: Val, grhit: Val, acc: Val) -> Val {
    if tps.is_none() {
        reverse(acc)
    } else if (ghit.is_none() ||
        al_truthy(&(xa_gtyp_raw_tp_out_p(head(tps), cons(cons(tail(ghit), sym("pos")), xa_gtyp_raw_pol_push(head(ghit), sym("neg"), None)), 0))) ||
        (tail(ghit).is_none() && al_truthy(&(xa_gtyp_inf_ret_tp_out_p(head(tps), grhit))))) {
        xa_gtyp_tp_out_filter(tail(tps), ghit, grhit, cons(head(tps), acc))
    } else {
        xa_gtyp_tp_out_filter(tail(tps), ghit, grhit, acc)
    }
}

/// True when type parameter `nm` of a generic declaring no result type can flow back through the result inferred for
/// its body, `grhit` (rigid parameters read `("tp" nm)`): it occurs there at a positive or invariant position
/// (`xa-gtyp-res-tp-out-p`), or the inferred result is missing (`any`) or widened (`xa-gtyp-widened-p`), which fails
/// closed. `(def (sneak A) ((x A) (y any)) (mv-let ((r A)) y r))` returns its rigid `A` while declaring nothing.
pub fn xa_gtyp_inf_ret_tp_out_p(nm: Val, grhit: Val) -> Val {
    if grhit.is_none() {
        true
    } else {
        al_or(xa_gtyp_widened_p(grhit), || xa_gtyp_res_tp_out_p(nm, vec![cons(grhit, sym("pos"))], 0))
    }
}

/// `xa-gtyp-raw-tp-out-p` over resolved type terms: true when the rigid parameter `("tp" nm)` occurs at a positive or
/// invariant position of the `(term . polarity)` worklist `stk`. A function type flips the polarity of its parameters,
/// the builtin immutable containers keep it, any other application (a user nominal, `pid`) is invariant, and an
/// unknown form or a budget past 4x `xa-gtyp-size-lim` answers true (fails closed). An unbound variable of an inferred
/// result is generalized at every call (`xa-gtyp-fresh-uvs-eval`), so it never carries the parameter.
pub fn xa_gtyp_res_tp_out_p(nm: Val, stk: Val, n: Val) -> Val {
    if stk.is_none() {
        None
    } else if (n > (4 * xa_gtyp_size_lim())) {
        true
    } else {
        let it = head(stk);
        let x = head(it);
        let pol = tail(it);
        let rem = tail(stk);
        if pairp(x).is_none() {
            xa_gtyp_res_tp_out_p(nm, rem, (n + 1))
        } else if (head(x) == "tp") {
            if ((!(al_eq(pol, sym("neg")))) && (xa_gtyp_tp_root_name(nth(1, x)) == nm)) {
                true
            } else {
                xa_gtyp_res_tp_out_p(nm, rem, (n + 1))
            }
        } else if al_truthy(&(xa_str_in(head(x), "uv", "eff"))) {
            xa_gtyp_res_tp_out_p(nm, rem, (n + 1))
        } else if (head(x) == "fn") {
            xa_gtyp_res_tp_out_p(nm, cons(cons(nth(2, x), pol), xa_gtyp_raw_pol_push(nth(1, x), xa_gtyp_raw_pol_flip(pol), rem)), (n + 1))
        } else if ((head(x) == "g") || (head(x) == "m")) {
            let lits = xa_nth_safe(3, x);
            let p1 = if al_truthy(&(xa_str_in(nth(1, x), "list", "vec", "pvec", "pair", "tuple", "map", "future"))) {
                pol
            } else {
                sym("both")
            };
            xa_gtyp_res_tp_out_p(nm, xa_gtyp_raw_pol_push(nth(2, x), p1, (if pairp(lits) { xa_gtyp_raw_pol_push(lits, p1, rem) } else { rem })), (n + 1))
        } else if (head(x) == "h") {
            let lits = xa_nth_safe(2, x);
            xa_gtyp_res_tp_out_p(nm, (if pairp(lits) { xa_gtyp_raw_pol_push(lits, pol, rem) } else { rem }), (n + 1))
        } else if ((head(x) == "or") || (head(x) == "values")) {
            xa_gtyp_res_tp_out_p(nm, xa_gtyp_raw_pol_push(nth(1, x), pol, rem), (n + 1))
        } else if (head(x) == "?") {
            xa_gtyp_res_tp_out_p(nm, cons(cons(nth(1, x), pol), rem), (n + 1))
        } else if (head(x) == "u") {
            xa_gtyp_res_tp_out_p(nm, cons(cons(nth(1, x), pol), cons(cons(nth(2, x), pol), rem)), (n + 1))
        } else if (head(x) == "vn") {
            xa_gtyp_res_tp_out_p(nm, cons(cons(nth(2, x), pol), rem), (n + 1))
        } else {
            true
        }
    }
}

/// Pushes each raw type of `xs` with polarity `pol` (`'pos`, `'neg` or `'both`) onto `rem`.
pub fn xa_gtyp_raw_pol_push(xs: Val, pol: Val, rem: Val) -> Val {
    if pairp(xs).is_none() {
        rem
    } else {
        xa_gtyp_raw_pol_push(tail(xs), pol, cons(cons(head(xs), pol), rem))
    }
}

/// Flips a raw-type polarity across a function parameter (`'both` stays).
pub fn xa_gtyp_raw_pol_flip(pol: Val) -> Val {
    if al_eq(pol, sym("pos")) {
        sym("neg")
    } else if al_eq(pol, sym("neg")) {
        sym("pos")
    } else {
        sym("both")
    }
}

/// True when type parameter `nm` occurs at a positive or invariant position of the `(raw-type . polarity)`
/// worklist `stk`; a budget past 4x `xa-gtyp-size-lim` answers true (fails closed).
pub fn xa_gtyp_raw_tp_out_p(nm: Val, stk: Val, n: Val) -> Val {
    if stk.is_none() {
        None
    } else if (n > (4 * xa_gtyp_size_lim())) {
        true
    } else {
        let it = head(stk);
        let x = head(it);
        let pol = tail(it);
        let rem = tail(stk);
        if symbolp(x) {
            if ((!x.is_none()) && (!(al_eq(pol, sym("neg")))) && (string_downcase(x.to_string()) == nm)) {
                true
            } else {
                xa_gtyp_raw_tp_out_p(nm, rem, (n + 1))
            }
        } else if (pairp(x).is_none() || xa_proper_list_p(x).is_none()) {
            xa_gtyp_raw_tp_out_p(nm, rem, (n + 1))
        } else if (symbolp(head(x)) && (string_downcase(head(x).to_string()) == "fn")) {
            let ps = xa_nth_safe(1, x);
            xa_gtyp_raw_tp_out_p(nm, cons(
                cons(xa_nth_safe(2, x), pol),
                if al_truthy(&(xa_proper_list_p(ps))) {
                    xa_gtyp_raw_pol_push(ps, xa_gtyp_raw_pol_flip(pol), rem)
                } else {
                    rem
                }
            ), (n + 1))
        } else if (symbolp(head(x)) &&
            al_truthy(&(xa_str_in(
                string_downcase(head(x).to_string()),
                "list",
                "vec",
                "pvec",
                "pair",
                "tuple",
                "?",
                "or",
                "values",
                "map",
                "future"
            )))) {
            xa_gtyp_raw_tp_out_p(nm, xa_gtyp_raw_pol_push(tail(x), pol, rem), (n + 1))
        } else {
            xa_gtyp_raw_tp_out_p(nm, xa_gtyp_raw_pol_push(x, sym("both"), rem), (n + 1))
        }
    }
}

/// True when every type-parameter name in `tps` is in AVL set `done`.
pub fn xa_gtyp_str_list_in_avl_p(tps: Val, done: Val) -> Val {
    if tps.is_none() {
        true
    } else if (done.is_none() || (xa_sb_has_p(head(tps), done)).is_none()) {
        None
    } else {
        xa_gtyp_str_list_in_avl_p(tail(tps), done)
    }
}

/// Re-runs the generic checker over the body `frec` of `fn` with the type parameters in AVL set `tpavl` marked as
/// claiming (`" ?efftp"`, seeded into the substitution by `xa-gtyp-init-dyn`), so a body casting an unknown value into
/// one of them is refused, or with `neg` as owing a negative effect obligation (`" ?effntp"`), so a body letting one
/// escape into `any` is refused. A generic declaring no result type is checked against the result inferred for its body
/// (`grtbl`, its variables renamed apart by `xa-gtyp-fresh-uvs-eval`) unless that result is missing or widened. The set
/// is also kept as `" ?efftp-active:<fn>"` (`" ?effntp-active:<fn>"`), so polymorphic recursion re-checks only when it
/// marks a further parameter (at most `|tps|` nested re-checks per function and reading). Returns the sandbox work clock
/// `w`, advanced by the re-check when `state` has a budget.
pub fn xa_gtyp_eff_tp_recheck(fn_: Val, frec: Val, ghit: Val, tpavl: Val, neg: Val, state: Val, w: Val) -> Val {
    let st0a = state[3];
    let funs = state[1];
    let grtbl = state[5];
    let wlim = state[8];
    let st0 = if al_truthy(&(neg)) {
        xa_sb_put(
            " ?efftp",
            None,
            xa_sb_put(" ?effntp", tpavl, xa_sb_put(concat(" ?effntp-active:", fn_), tpavl, st0a))
        )
    } else {
        xa_sb_put(
            " ?effntp",
            None,
            xa_sb_put(" ?efftp", tpavl, xa_sb_put(concat(" ?efftp-active:", fn_), tpavl, st0a))
        )
    };
    let rawps = head(ghit);
    let fntps = xa_sb_get_val(concat(" ?gfntp:", fn_), st0);
    let sktmap = xa_gtyp_ret_only_tmap(
        fn_,
        rawps,
        st0,
        (if fntps.is_none() { None } else { xa_gtyp_skolem_tmap(fntps, None) })
    );
    let ptypes = xa_rest_fix_ptypes(fn_, st0, xa_gtyp_raw_list(rawps, sktmap, st0, None));
    let dyni = xa_gtyp_with_fn(fn_, xa_gtyp_init_dyn(st0, wlim, w));
    let gret = (if tail(ghit).is_none() { xa_sb_get_val(fn_, grtbl) } else { None });
    let gfr = if (gret.is_none() || al_truthy(&(xa_gtyp_widened_p(gret)))) {
        None
    } else {
        xa_gtyp_fresh_uvs_eval(gret, None, None, None, tail(dyni))
    };
    let ret = (if (!tail(ghit).is_none()) { xa_gtyp_raw_eval(tail(ghit), sktmap, st0, None) } else { (if gfr.is_none() { None } else { nth(0, gfr) }) });
    let env0 = xa_gtyp_env_bind_params(nth(2, frec), ptypes, cons(None, None));
    let msets = xa_sb_get_val(" ?gtyp-msets", st0);
    let st = xa_gtyp_make_state(
        fn_,
        funs,
        state[2],
        st0,
        (if msets.is_none() { None } else { msets.get(fn_) }),
        grtbl,
        None,
        sktmap,
        wlim
    );
    let dyn0 = xa_gtyp_chk_loop(
        xa_gtyp_chk_push_seq(nth(3, frec), env0, ret, None),
        st,
        (if gfr.is_none() { dyni } else { cons(head(dyni), nth(2, gfr)) })
    );
    let dyn_ = xa_gtyp_eff_tp_drain(st, dyn0);
    if wlim.is_none() {
        w
    } else {
        tail(dyn_)
    }
}

/// At an instantiation `tmap` of generic module function `hn` with type parameters `tps`, re-checks the body
/// (`xa-gtyp-eff-tp-recheck`) for the parameters a value can flow back through (`xa-gtyp-tp-out-filter`) that the
/// instantiation binds to a claiming type (`xa-gtyp-eff-tp-bound`), and for every parameter it binds to a type owing a
/// negative effect obligation (a value of it flows into the body, which must not hand it to `any`), each unless all of
/// them are already active for `hn`. A body the module does not hold, as for a generic imported from a separately
/// compiled unit, cannot be re-checked, so such an instantiation is refused (fail closed). Skipped while return types
/// are inferred. Returns `dyn`, its work clock advanced in a sandbox.
pub fn xa_gtyp_eff_tp_chk_call(hn: Val, tps: Val, tmap: Val, state: Val, dyn_: Val) -> Val {
    if (tps.is_none() || (!state[6].is_none())) {
        dyn_
    } else {
        let st0 = state[3];
        let ghit = xa_sb_get_val(concat(" ?gfn:", hn), st0);
        let grhit = (if (ghit.is_none() || (!tail(ghit).is_none())) { None } else { xa_sb_get_val(hn, state[5]) });
        let bound = if ghit.is_none() {
            None
        } else {
            xa_gtyp_eff_tp_bound(xa_gtyp_tp_out_filter(tps, ghit, grhit, None), tmap, head(dyn_), None, None)
        };
        let nbound = (if ghit.is_none() { None } else { xa_gtyp_eff_tp_bound(tps, tmap, head(dyn_), None, true) });
        let funs = state[1];
        let frec = (if funs.is_none() { None } else { funs.get(hn) });
        if (bound.is_none() && nbound.is_none()) {
            dyn_
        } else if (frec.is_none() || (nth(3, frec)).is_none()) {
            panic!("{}", concat("Capability error in ", concat(state[0], concat(": generic ", concat(hn, concat(" is defined in a separately compiled unit, so its body cannot be re-checked for the ", "effect-carrying instantiation of its type parameters; compile the units together"))))));
        } else {
            xa_gtyp_eff_tp_recheck_if(hn, frec, ghit, nbound, true, state, xa_gtyp_eff_tp_recheck_if(hn, frec, ghit, bound, None, state, dyn_))
        }
    }
}

/// Re-checks generic `hn` (`xa-gtyp-eff-tp-recheck`) with its type parameters `bound` marked claiming (`neg` nil) or
/// as owing a negative obligation (`neg` t), unless all of them are already active for `hn` in that reading; a length
/// or row variable instantiated under `xa-gtyp-lr-key` is marked by its own name, the one its body reads. Returns
/// `dyn`, its work clock advanced in a sandbox.
pub fn xa_gtyp_eff_tp_recheck_if(hn: Val, frec: Val, ghit: Val, bound0: Val, neg: Val, state: Val, dyn_: Val) -> Val {
    if bound0.is_none() {
        dyn_
    } else {
        let bound = xa_gtyp_lr_plain_list(bound0, None);
        let prev = xa_sb_get_val(
            concat((if al_truthy(&(neg)) { " ?effntp-active:" } else { " ?efftp-active:" }), hn),
            state[3]
        );
        if al_truthy(&(xa_gtyp_str_list_in_avl_p(bound, prev))) {
            dyn_
        } else {
            let w = xa_gtyp_eff_tp_recheck(hn, frec, ghit, xa_str_list_to_avl(bound, prev), neg, state, tail(dyn_));
            if state[8].is_none() {
                dyn_
            } else {
                cons(head(dyn_), w)
            }
        }
    }
}

/// `dyn` with an instantiation `tmap` of generic `nm` (type parameters `tps`), a direct call or a first-class
/// reference, recorded under `" ?efftp-refs"` in its substitution, so `xa-gtyp-eff-tp-drain` re-checks the body
/// against the bindings the instantiation has once the enclosing body is fully unified: `(funcall sneak r1 r2)`
/// binds `A` only after the reference is typed, and an empty `(vec)` argument may be bound to `(vec (Router !pure))`
/// by a later use.
pub fn xa_gtyp_eff_tp_note_ref(nm: Val, tps: Val, tmap: Val, state: Val, dyn_: Val) -> Val {
    if (tps.is_none() || (!state[6].is_none())) {
        dyn_
    } else {
        let s0 = head(dyn_);
        let old = (if s0.is_none() { None } else { s0.get(" ?efftp-refs") });
        cons(xa_avl_put(" ?efftp-refs", cons(vec![nm, tps, tmap], old), s0), tail(dyn_))
    }
}

/// Re-checks every generic instantiation recorded in `dyn` (`xa-gtyp-eff-tp-note-ref`: direct calls and first-class
/// references) against the bindings it has at the end of the enclosing body.
pub fn xa_gtyp_eff_tp_drain(state: Val, dyn_: Val) -> Val {
    let refs = (if head(dyn_).is_none() { None } else { head(dyn_).get(" ?efftp-refs") });
    if (refs.is_none() || (!state[6].is_none())) {
        dyn_
    } else {
        xa_gtyp_eff_tp_drain_loop(refs, state, dyn_)
    }
}

/// Worker of `xa-gtyp-eff-tp-drain`.
pub fn xa_gtyp_eff_tp_drain_loop(refs: Val, state: Val, dyn_: Val) -> Val {
    if refs.is_none() {
        dyn_
    } else {
        let r = head(refs);
        xa_gtyp_eff_tp_drain_loop(tail(refs), state, xa_gtyp_eff_tp_chk_call(nth(0, r), nth(1, r), nth(2, r), state, dyn_))
    }
}

/// The recorded generic references among `refs` whose instantiation shares a variable of a `let`-polymorphic
/// binding (an unbound variable with id >= `bgid`, at any depth: `xa-gtyp-has-uv-ge-deep-p`), which
/// `xa-gtyp-bind-val-type` keeps with the binding.
pub fn xa_gtyp_eff_refs_ge(refs: Val, bgid: Val, subst: Val, acc: Val) -> Val {
    if refs.is_none() {
        acc
    } else {
        let r = head(refs);
        xa_gtyp_eff_refs_ge(tail(refs), bgid, subst, if al_truthy(&(xa_gtyp_has_uv_ge_deep_p(xa_gtyp_tmap_vals(nth(1, r), nth(2, r), None), bgid, subst, 0))) {
            cons(r, acc)
        } else {
            acc
        })
    }
}

/// `xa-gtyp-has-uv-ge-p` over every constructor that can hold a variable, the literal element types of `"g"` and
/// `"h"` terms and the element of a length-indexed vector (`(sneak (vec x x) z)` binds `A` to `("vn" "vec" x 2)`)
/// included: true when a term of `stk` holds an unbound variable with id >= `min_gid`. A budget past 4x
/// `xa-gtyp-size-lim` nodes answers true (fails closed).
pub fn xa_gtyp_has_uv_ge_deep_p(stk: Val, min_gid: Val, subst: Val, n: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let t0 = xa_gtyp_deref(head(stk), subst);
        let rem = tail(stk);
        if (n > (4 * xa_gtyp_size_lim())) {
            true
        } else if pairp(t0).is_none() {
            xa_gtyp_has_uv_ge_deep_p(rem, min_gid, subst, (n + 1))
        } else if (head(t0) == "uv") {
            if (nth(1, t0) >= min_gid) {
                true
            } else {
                xa_gtyp_has_uv_ge_deep_p(rem, min_gid, subst, (n + 1))
            }
        } else if ((head(t0) == "g") || (head(t0) == "m")) {
            let lits = xa_nth_safe(3, t0);
            xa_gtyp_has_uv_ge_deep_p(xa_rev_prepend(nth(2, t0), (if pairp(lits) { xa_rev_prepend(lits, rem) } else { rem })), min_gid, subst, (n + 1))
        } else if (head(t0) == "fn") {
            xa_gtyp_has_uv_ge_deep_p(cons(nth(2, t0), xa_rev_prepend(nth(1, t0), rem)), min_gid, subst, (n + 1))
        } else if (head(t0) == "h") {
            let lits = xa_nth_safe(2, t0);
            xa_gtyp_has_uv_ge_deep_p((if pairp(lits) { xa_rev_prepend(lits, rem) } else { rem }), min_gid, subst, (n + 1))
        } else if ((head(t0) == "or") || (head(t0) == "values")) {
            xa_gtyp_has_uv_ge_deep_p(xa_rev_prepend(nth(1, t0), rem), min_gid, subst, (n + 1))
        } else if (head(t0) == "?") {
            xa_gtyp_has_uv_ge_deep_p(cons(nth(1, t0), rem), min_gid, subst, (n + 1))
        } else if (head(t0) == "u") {
            xa_gtyp_has_uv_ge_deep_p(cons(nth(1, t0), cons(nth(2, t0), rem)), min_gid, subst, (n + 1))
        } else if (head(t0) == "vn") {
            xa_gtyp_has_uv_ge_deep_p(cons(nth(2, t0), rem), min_gid, subst, (n + 1))
        } else {
            xa_gtyp_has_uv_ge_deep_p(rem, min_gid, subst, (n + 1))
        }
    }
}

/// Values of `tmap` for the names `tps`.
pub fn xa_gtyp_tmap_vals(tps: Val, tmap: Val, acc: Val) -> Val {
    if tps.is_none() {
        acc
    } else {
        let h = xa_avl_get(head(tps), tmap);
        xa_gtyp_tmap_vals(tail(tps), tmap, (if h.is_none() { acc } else { cons(tail(h), acc) }))
    }
}

/// Re-records the generic references `refs` a `let`-polymorphic binding kept for one use of it, renaming their
/// instantiation variables through `uvmap` to the use's fresh copies.
pub fn xa_gtyp_eff_remap_refs(refs: Val, uvmap: Val, subst: Val, acc: Val) -> Val {
    if refs.is_none() {
        acc
    } else {
        let r = head(refs);
        let tps = nth(1, r);
        let ntmap = xa_gtyp_eff_remap_tmap(tps, nth(2, r), uvmap, subst, None);
        xa_gtyp_eff_remap_refs(tail(refs), uvmap, subst, cons(vec![nth(0, r), tps, ntmap], acc))
    }
}

/// Renames each type parameter's binding in `tmap` through `uvmap` (keys are printed variable ids) at any depth
/// (`xa-gtyp-uv-rename`): `(sneak (list x) z)` in a `let`-polymorphic lambda binds `A` to `("g" "list" (x))`, whose
/// `x` must become the use's fresh copy too, or the use's bindings never reach the re-check.
pub fn xa_gtyp_eff_remap_tmap(tps: Val, tmap: Val, uvmap: Val, subst: Val, acc: Val) -> Val {
    if tps.is_none() {
        acc
    } else {
        let k = head(tps);
        let h = xa_avl_get(k, tmap);
        let nv = (if h.is_none() { None } else { xa_gtyp_uv_rename(tail(h), uvmap, subst) });
        xa_gtyp_eff_remap_tmap(tail(tps), tmap, uvmap, subst, xa_avl_put(k, nv, acc))
    }
}

/// Type `t0`, resolved under `subst`, with every unbound unification variable that `uvmap` renames (keys are printed
/// variable ids) replaced by its copy wherever it occurs: the renamings are added to `subst` as bindings of the old
/// variables (`xa-gtyp-uv-ren-subst`), which `xa-gtyp-resolve-eval` then substitutes through every constructor.
pub fn xa_gtyp_uv_rename(t0: Val, uvmap: Val, subst: Val) -> Val {
    if t0.is_none() {
        None
    } else {
        xa_gtyp_resolve_eval(t0, xa_gtyp_uv_ren_subst(vec![t0], uvmap, subst, subst, 0), None)
    }
}

/// `ren` (initially `subst`) extended with a binding of each unbound variable reachable from the terms of `stk`
/// under `subst` that `uvmap` renames, to its copy (bounded by 4x `xa-gtyp-size-lim` visited nodes).
pub fn xa_gtyp_uv_ren_subst(stk: Val, uvmap: Val, subst: Val, ren: Val, n: Val) -> Val {
    if stk.is_none() {
        ren
    } else {
        let _c = xa_gtyp_size_chk(n, (4 * xa_gtyp_size_lim()));
        let t0 = xa_gtyp_deref(head(stk), subst);
        let rem = tail(stk);
        if pairp(t0).is_none() {
            xa_gtyp_uv_ren_subst(rem, uvmap, subst, ren, (n + 1))
        } else if (head(t0) == "uv") {
            let uh = xa_avl_get((nth(1, t0)).to_string(), uvmap);
            xa_gtyp_uv_ren_subst(rem, uvmap, subst, (if uh.is_none() { ren } else { xa_avl_put(xa_gtyp_uv_key(nth(1, t0)), tail(uh), ren) }), (n + 1))
        } else if ((head(t0) == "g") || (head(t0) == "m")) {
            let lits = xa_nth_safe(3, t0);
            xa_gtyp_uv_ren_subst(xa_rev_prepend(nth(2, t0), (if pairp(lits) { xa_rev_prepend(lits, rem) } else { rem })), uvmap, subst, ren, (n + 1))
        } else if (head(t0) == "fn") {
            xa_gtyp_uv_ren_subst(cons(nth(2, t0), xa_rev_prepend(nth(1, t0), rem)), uvmap, subst, ren, (n + 1))
        } else if (head(t0) == "h") {
            let lits = xa_nth_safe(2, t0);
            xa_gtyp_uv_ren_subst((if pairp(lits) { xa_rev_prepend(lits, rem) } else { rem }), uvmap, subst, ren, (n + 1))
        } else if ((head(t0) == "or") || (head(t0) == "values")) {
            xa_gtyp_uv_ren_subst(xa_rev_prepend(nth(1, t0), rem), uvmap, subst, ren, (n + 1))
        } else if (head(t0) == "?") {
            xa_gtyp_uv_ren_subst(cons(nth(1, t0), rem), uvmap, subst, ren, (n + 1))
        } else if (head(t0) == "u") {
            xa_gtyp_uv_ren_subst(cons(nth(1, t0), cons(nth(2, t0), rem)), uvmap, subst, ren, (n + 1))
        } else if (head(t0) == "vn") {
            xa_gtyp_uv_ren_subst(cons(nth(2, t0), rem), uvmap, subst, ren, (n + 1))
        } else {
            xa_gtyp_uv_ren_subst(rem, uvmap, subst, ren, (n + 1))
        }
    }
}

/// Pushes `(src . target_i)` pairs for every expected slot in `ys`, so one actual element type is checked
/// against each slot of a wider expected tuple (`(vec T N)` widening to an N-slot tuple).
pub fn xa_gtyp_push_one_to_all(src: Val, ys: Val, stk: Val) -> Val {
    if ys.is_none() {
        stk
    } else {
        xa_gtyp_push_one_to_all(src, tail(ys), cons(cons(src, head(ys)), stk))
    }
}

/// Pushes `(elem_i . target)` pairs for every element of `xs` onto constraint stack `stk` (used for tuple-to-vec checks).
pub fn xa_gtyp_push_all_to_one(xs: Val, target: Val, stk: Val) -> Val {
    if xs.is_none() {
        stk
    } else {
        xa_gtyp_push_all_to_one(tail(xs), target, cons(cons(head(xs), target), stk))
    }
}

/// Tests whether a type term is a `vecp`-refined rigid type parameter `("tp" name "vec")`.
pub fn xa_gtyp_vec_tp_p(tp: Val) -> Val {
    (xa_gtyp_tp_ref_kind(tp) == "vec")
}

/// Tests if a type requires only the outer vector kind and makes no claim about its elements.
pub fn xa_gtyp_vec_any_p(tp: Val, subst: Val) -> Val {
    (
        (tp == "vec") ||
        (
            pairp(tp) &&
            (
                (head(tp) == "g") &&
                ((nth(1, tp) == "vec") && (xa_gtyp_deref(head(nth(2, tp)), subst)).is_none())
            )
        )
    )
}

/// Reports whether a type term contains any flow-refined rigid parameter `("tp" name kind)` or a
/// heterogeneous list type that records its element types.
pub fn xa_gtyp_has_vec_tp_p(stk: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let t0 = head(stk);
        let rem = tail(stk);
        if (!pairp(t0)) {
            xa_gtyp_has_vec_tp_p(rem)
        } else if (!xa_gtyp_tp_ref_kind(t0).is_none()) {
            true
        } else if ((head(t0) == "g") || (head(t0) == "m")) {
            let s1 = xa_rev_prepend(nth(2, t0), rem);
            let lits = xa_nth_safe(3, t0);
            let s2 = (if pairp(lits) { xa_rev_prepend(lits, s1) } else { s1 });
            xa_gtyp_has_vec_tp_p(s2)
        } else if (head(t0) == "h") {
            let lits = xa_nth_safe(2, t0);
            if pairp(lits).is_none() {
                xa_gtyp_has_vec_tp_p(rem)
            } else if (nth(1, t0) == "list") {
                true
            } else {
                xa_gtyp_has_vec_tp_p(xa_rev_prepend(lits, rem))
            }
        } else if (head(t0) == "values") {
            xa_gtyp_has_vec_tp_p(xa_rev_prepend(nth(1, t0), rem))
        } else if (head(t0) == "or") {
            xa_gtyp_has_vec_tp_p(xa_rev_prepend(nth(1, t0), rem))
        } else if (head(t0) == "?") {
            xa_gtyp_has_vec_tp_p(cons(nth(1, t0), rem))
        } else if (head(t0) == "fn") {
            xa_gtyp_has_vec_tp_p(cons(nth(2, t0), xa_rev_prepend(nth(1, t0), rem)))
        } else if (head(t0) == "u") {
            xa_gtyp_has_vec_tp_p(cons(nth(1, t0), cons(nth(2, t0), rem)))
        } else if (head(t0) == "vn") {
            xa_gtyp_has_vec_tp_p(cons(nth(2, t0), rem))
        } else {
            xa_gtyp_has_vec_tp_p(rem)
        }
    }
}

/// Explicit-stack worker replacing every flow-refined `("tp" name kind)` with `("tp" name)` inside a compound type
/// term and dropping the recorded element types of heterogeneous lists, preserving `"fn"` effect annotations, `"?"` /
/// `"values"` flags, and `"g"` / `"h"` vector literal slot lists.
pub fn xa_gtyp_strip_vec_tp_ev(t0: Val, kstk: Val) -> Val {
    if (!pairp(t0)) {
        xa_gtyp_strip_vec_tp_cont(t0, kstk)
    } else if (!xa_gtyp_tp_ref_kind(t0).is_none()) {
        xa_gtyp_strip_vec_tp_cont(vec!["tp", nth(1, t0)], kstk)
    } else if ((head(t0) == "g") || (head(t0) == "m")) {
        let as_ = nth(2, t0);
        let lits = xa_nth_safe(3, t0);
        if as_.is_none() {
            if pairp(lits) {
                xa_gtyp_strip_vec_tp_ev(head(lits), cons(vec![7, head(t0), nth(1, t0), None, None, tail(lits)], kstk))
            } else {
                xa_gtyp_strip_vec_tp_cont(t0, kstk)
            }
        } else {
            xa_gtyp_strip_vec_tp_ev(head(as_), cons(vec![0, head(t0), nth(1, t0), None, tail(as_), lits], kstk))
        }
    } else if ((head(t0) == "h") && (nth(1, t0) == "list")) {
        xa_gtyp_strip_vec_tp_cont(xa_gtyp_strip_het_list(t0), kstk)
    } else if ((head(t0) == "h") && pairp(xa_nth_safe(2, t0))) {
        let lits = nth(2, t0);
        xa_gtyp_strip_vec_tp_ev(head(lits), cons(vec![8, nth(1, t0), None, tail(lits), xa_gtyp_het_obl(t0)], kstk))
    } else if ((head(t0) == "values") && pairp(nth(1, t0))) {
        let ts = nth(1, t0);
        let expl = xa_nth_safe(2, t0);
        xa_gtyp_strip_vec_tp_ev(head(ts), cons(vec![5, None, tail(ts), expl], kstk))
    } else if al_truthy(&(xa_gtyp_or_p(t0))) {
        let ms = nth(1, t0);
        xa_gtyp_strip_vec_tp_ev(head(ms), cons(vec![9, None, tail(ms), xa_nth_safe(2, t0)], kstk))
    } else if (head(t0) == "?") {
        xa_gtyp_strip_vec_tp_ev(nth(1, t0), cons(vec![6, xa_nth_safe(2, t0)], kstk))
    } else if (head(t0) == "fn") {
        let ps = nth(1, t0);
        let rt = nth(2, t0);
        let feff = xa_gtyp_fn_eff(t0);
        if ps.is_none() {
            xa_gtyp_strip_vec_tp_ev(rt, cons(vec![2, None, feff], kstk))
        } else {
            xa_gtyp_strip_vec_tp_ev(head(ps), cons(vec![1, None, tail(ps), rt, feff], kstk))
        }
    } else if (head(t0) == "u") {
        xa_gtyp_strip_vec_tp_ev(nth(1, t0), cons(vec![3, nth(2, t0)], kstk))
    } else if (head(t0) == "vn") {
        xa_gtyp_strip_vec_tp_ev(nth(2, t0), cons(vec![10, nth(1, t0), nth(3, t0), xa_nth_safe(4, t0)], kstk))
    } else {
        xa_gtyp_strip_vec_tp_cont(t0, kstk)
    }
}

/// Continuation dispatcher for `xa-gtyp-strip-vec-tp-ev`.
pub fn xa_gtyp_strip_vec_tp_cont(val: Val, kstk: Val) -> Val {
    if kstk.is_none() {
        val
    } else {
        let fr = head(kstk);
        let rem = tail(kstk);
        let kind = head(fr);
        if (kind == 0) {
            let ndone = cons(val, nth(3, fr));
            let rest = nth(4, fr);
            let lits = nth(5, fr);
            if rest.is_none() {
                let rargs = reverse(ndone);
                if pairp(lits) {
                    xa_gtyp_strip_vec_tp_ev(head(lits), cons(vec![7, nth(1, fr), nth(2, fr), rargs, None, tail(lits)], rem))
                } else if (!lits.is_none()) {
                    xa_gtyp_strip_vec_tp_cont(vec![nth(1, fr), nth(2, fr), rargs, lits], rem)
                } else {
                    xa_gtyp_strip_vec_tp_cont(vec![nth(1, fr), nth(2, fr), rargs], rem)
                }
            } else {
                xa_gtyp_strip_vec_tp_ev(head(rest), cons(vec![0, nth(1, fr), nth(2, fr), ndone, tail(rest), lits], rem))
            }
        } else if (kind == 1) {
            let ndone = cons(val, nth(1, fr));
            let rest = nth(2, fr);
            if rest.is_none() {
                xa_gtyp_strip_vec_tp_ev(nth(3, fr), cons(vec![2, reverse(ndone), nth(4, fr)], rem))
            } else {
                xa_gtyp_strip_vec_tp_ev(head(rest), cons(vec![1, ndone, tail(rest), nth(3, fr), nth(4, fr)], rem))
            }
        } else if (kind == 2) {
            xa_gtyp_strip_vec_tp_cont(xa_gtyp_mk_fn(nth(1, fr), val, nth(2, fr)), rem)
        } else if (kind == 3) {
            xa_gtyp_strip_vec_tp_ev(nth(1, fr), cons(vec![4, val], rem))
        } else if (kind == 4) {
            xa_gtyp_strip_vec_tp_cont(vec!["u", nth(1, fr), val], rem)
        } else if (kind == 5) {
            let ndone = cons(val, nth(1, fr));
            let rest = nth(2, fr);
            let expl = nth(3, fr);
            if rest.is_none() {
                xa_gtyp_strip_vec_tp_cont(if al_truthy(&(expl)) {
                    vec!["values", reverse(ndone), true]
                } else {
                    vec!["values", reverse(ndone)]
                }, rem)
            } else {
                xa_gtyp_strip_vec_tp_ev(head(rest), cons(vec![5, ndone, tail(rest), expl], rem))
            }
        } else if (kind == 6) {
            xa_gtyp_strip_vec_tp_cont(xa_gtyp_mk_opt_k(val, nth(1, fr)), rem)
        } else if (kind == 7) {
            let ndone = cons(val, nth(4, fr));
            let rest = nth(5, fr);
            if rest.is_none() {
                xa_gtyp_strip_vec_tp_cont(vec![nth(1, fr), nth(2, fr), nth(3, fr), reverse(ndone)], rem)
            } else {
                xa_gtyp_strip_vec_tp_ev(head(rest), cons(vec![7, nth(1, fr), nth(2, fr), nth(3, fr), ndone, tail(rest)], rem))
            }
        } else if (kind == 9) {
            let ndone = cons(val, nth(1, fr));
            let rest = nth(2, fr);
            let inf = nth(3, fr);
            if rest.is_none() {
                xa_gtyp_strip_vec_tp_cont(xa_gtyp_mk_or_k(reverse(ndone), inf), rem)
            } else {
                xa_gtyp_strip_vec_tp_ev(head(rest), cons(vec![9, ndone, tail(rest), inf], rem))
            }
        } else if (kind == 10) {
            xa_gtyp_strip_vec_tp_cont(xa_gtyp_mk_vn_k(nth(1, fr), val, nth(2, fr), nth(3, fr)), rem)
        } else {
            let ndone = cons(val, nth(2, fr));
            let rest = nth(3, fr);
            if rest.is_none() {
                xa_gtyp_strip_vec_tp_cont(xa_gtyp_mk_h(nth(1, fr), reverse(ndone), nth(4, fr)), rem)
            } else {
                xa_gtyp_strip_vec_tp_ev(head(rest), cons(vec![8, nth(1, fr), ndone, tail(rest), nth(4, fr)], rem))
            }
        }
    }
}

/// Strips flow-sensitive predicate refinements from rigid `"tp"` parameters before storing into `subst` or containers,
/// together with the element types a heterogeneous list literal records: a type variable or container slot
/// may later hold other lists, which those element types would not cover. The obligations stay (slot 3).
pub fn xa_gtyp_strip_vec_tp(tp: Val) -> Val {
    if (!pairp(tp)) {
        tp
    } else if ((head(tp) == "h") && (nth(1, tp) == "list")) {
        if tail(tail(tp)).is_none() {
            tp
        } else {
            xa_gtyp_strip_het_list(tp)
        }
    } else if (!xa_gtyp_tp_ref_kind(tp).is_none()) {
        vec!["tp", nth(1, tp)]
    } else if al_truthy(&(xa_gtyp_has_vec_tp_p(vec![tp]))) {
        xa_gtyp_strip_vec_tp_ev(tp, None)
    } else {
        tp
    }
}

/// Element-less form of a heterogeneous list type `h` for a type-variable or container slot: its recorded element
/// types go, but the obligations it owes stay as slot 3 (`xa-gtyp-het-own-obl`).
pub fn xa_gtyp_strip_het_list(h: Val) -> Val {
    xa_gtyp_mk_h("list", None, xa_gtyp_het_own_obl(h, None))
}

/// Explicit-stack HM + gradual + subtyping unifier (`car` = actual, `cdr` = expected) supporting `any`, `"nil"`,
/// nullable `"?"`, `"values"`, `"tuple"`, `"future"`, `"fn"` sub-effecting, `"uv"`, `"tp"`, structs, and `"h"`.
pub fn xa_gtyp_unify_loop(stk: Val, subst: Val) -> Val {
    xa_gtyp_unify_loop_n(stk, subst, 0)
}

/// Worker of `xa-gtyp-unify-loop` threading the processed-pair count `n` (bounded by 4x `xa-gtyp-size-lim`); a uv
/// unified with a heterogeneous slot `"__het__"` binds to `any`, so the marker never escapes as a type. Gradual
/// `any`, bare `fn` and bare container names stay compatible with everything except a definite effect claim. A bound
/// uv whose binding has a bottom slot is rebound once a pair puts a type against that slot (`xa-gtyp-bot-rebind-p`), and
/// a heterogeneous vector literal type's recorded slots take in only matching slots (`xa-gtyp-unify-het-slots`).
pub fn xa_gtyp_unify_loop_n(stk: Val, subst: Val, n0: Val) -> Val {
    if stk.is_none() {
        cons(true, subst)
    } else {
        let pr = head(stk);
        let rem = tail(stk);
        let n = (n0 + 1);
        let _c = xa_gtyp_size_chk_in(n, (4 * xa_gtyp_size_lim()), subst);
        let t1 = xa_gtyp_deref(head(pr), subst);
        let t2 = xa_gtyp_deref(tail(pr), subst);
        if al_eq(t1, sym("xa-gtyp-inv-recheck")) {
            if al_truthy(&(xa_gtyp_inv_args_claim_ok_p(nth(0, t2), nth(1, t2), nth(2, t2), nth(3, t2), subst))) {
                xa_gtyp_unify_loop_n(rem, subst, n)
            } else {
                cons(None, subst)
            }
        } else if al_eq(t1, sym("xa-gtyp-bot-rebind")) {
            let key = xa_gtyp_uv_key(nth(1, t2));
            let nb = xa_gtyp_resolve_eval(xa_gtyp_bot_narrow(nth(2, t2), nth(3, t2), subst), subst, None);
            let s1 = xa_avl_put(key, nb, subst);
            xa_gtyp_unify_loop_n(rem, (if al_truthy(&(xa_gtyp_has_bot_p(nb, s1))) { xa_gtyp_rigid_mark(key, s1) } else { s1 }), n)
        } else if ((!(t1 == "__err__")) &&
            (!(pairp(t1) && (head(t1) == "uv"))) &&
            (!((xa_gtyp_flex_bot_key(tail(pr), subst)).is_none())) &&
            (xa_gtyp_occurs_p(nth(1, xa_gtyp_uv_chain_end(tail(pr), subst)), vec![t1], subst)).is_none()) {
            let key = xa_gtyp_flex_bot_key(tail(pr), subst);
            let nb = xa_gtyp_resolve_eval(xa_gtyp_bot_fill(t1, t2, subst), subst, None);
            xa_gtyp_unify_loop_n(cons(cons(t1, nb), rem), xa_avl_put(key, nb, subst), n)
        } else if (pairp(tail(pr)) &&
            (head(tail(pr)) == "uv") &&
            al_truthy(&(xa_gtyp_rigid_raw_p(tail(pr), subst))) &&
            al_truthy(&(xa_gtyp_bot_sink_bad_p(t1, t2, subst)))) {
            cons(None, subst)
        } else if al_truthy(&(xa_gtyp_bot_rebind_p(head(pr), t2, t1, subst))) {
            xa_gtyp_unify_loop_n(cons(cons(t1, t2), xa_gtyp_bot_rebind_push(pr, t1, t2, subst, rem)), subst, n)
        } else if al_eq(t1, sym("xa-gtyp-eff-cov")) {
            xa_gtyp_unify_eff_cov(t2, rem, subst, n)
        } else if (t1.is_none() &&
            (!t2.is_none()) &&
            (!(pairp(t2) && (head(t2) == "eff"))) &&
            al_truthy(&(xa_gtyp_eff_cast_bad_p(t2, xa_gtyp_absorb_unk_deep(tail(pr), subst))))) {
            cons(None, subst)
        } else if (t2.is_none() &&
            pairp(t1) &&
            (head(t1) == "eff") &&
            (xa_gtyp_evars_has_euv_p(nth(2, t1))).is_none()) {
            cons(None, subst)
        } else if (t2.is_none() && al_truthy(&(xa_gtyp_eff_claim_neg_p(t1, subst)))) {
            cons(None, subst)
        } else if (t1.is_none() && al_truthy(&(xa_gtrec_top_rec_p(t2, subst)))) {
            cons(None, subst)
        } else if (t1.is_none() &&
            pairp(t2) &&
            (head(t2) == "uv") &&
            (al_truthy(&(xa_gtyp_ja_p(xa_gtyp_deref_raw(head(pr), subst)))) ||
                al_truthy(&(xa_gtyp_ea_p(xa_gtyp_deref_raw(head(pr), subst)))))) {
            xa_gtyp_unify_loop_n(rem, xa_avl_put(xa_gtyp_uv_key(nth(1, t2)), xa_gtyp_deref_raw(head(pr), subst), subst), n)
        } else if (t1.is_none() && pairp(t2) && (!(head(t2) == "eff"))) {
            xa_gtyp_unify_loop_n(rem, xa_gtyp_absorb_unk_deep(tail(pr), subst), n)
        } else if ((t2 == "__err__") && pairp(t1) && (head(t1) == "uv")) {
            xa_gtyp_unify_loop_n(rem, xa_avl_put(xa_gtyp_uv_key(nth(1, t1)), "__err__", subst), n)
        } else if (t1.is_none() || t2.is_none() || (t1 == "__err__") || (t2 == "__err__")) {
            xa_gtyp_unify_loop_n(rem, subst, n)
        } else if (pairp(t1) && (head(t1) == "uv")) {
            xa_gtyp_unify_uv_t1(t1, t2, rem, subst, n)
        } else if (pairp(t2) && (head(t2) == "uv")) {
            xa_gtyp_unify_uv_t2(t1, t2, rem, subst, n)
        } else if (t1 == "nil") {
            xa_gtyp_unify_nil_t1(t2, rem, subst, n)
        } else if (t2 == "nil") {
            cons(None, subst)
        } else if (pairp(t2) && (head(t2) == "?")) {
            if (pairp(t1) && (head(t1) == "?")) {
                xa_gtyp_unify_loop_n(cons(cons(nth(1, t1), nth(1, t2)), rem), subst, n)
            } else {
                xa_gtyp_unify_loop_n(cons(cons(t1, nth(1, t2)), rem), subst, n)
            }
        } else if (pairp(t1) && (head(t1) == "?")) {
            cons(None, subst)
        } else if al_truthy(&(xa_gtyp_or_p(t1))) {
            xa_gtyp_unify_or_t1(t1, t2, rem, subst, n)
        } else if al_truthy(&(xa_gtyp_or_p(t2))) {
            xa_gtyp_unify_or_t2(t1, t2, rem, subst, n)
        } else if (pairp(t1) && (head(t1) == "eff") && pairp(t2) && (head(t2) == "eff")) {
            if (al_truthy(&(xa_gtyp_eff_sub_p(t1, t2))) && al_truthy(&(xa_gtyp_eff_sub_p(t2, t1)))) {
                xa_gtyp_unify_loop_n(rem, subst, n)
            } else {
                cons(None, subst)
            }
        } else if ((pairp(t1) && (head(t1) == "eff")) || (pairp(t2) && (head(t2) == "eff"))) {
            cons(None, subst)
        } else if (al_truthy(&(xa_gtyp_vn_p(t1))) || al_truthy(&(xa_gtyp_vn_p(t2)))) {
            let r = xa_gtyp_unify_vn(t1, t2, rem, subst, n);
            if al_truthy(&(head(r))) {
                r
            } else {
                cons(None, subst)
            }
        } else if (pairp(t1) && (head(t1) == "values") && pairp(t2) && (head(t2) == "values")) {
            if (xa_list_len(nth(1, t1)) == xa_list_len(nth(1, t2))) {
                xa_gtyp_unify_loop_n(xa_gtyp_push_pairs(nth(1, t1), nth(1, t2), rem), subst, n)
            } else {
                cons(None, subst)
            }
        } else if ((pairp(t1) && (head(t1) == "values")) || (pairp(t2) && (head(t2) == "values"))) {
            cons(None, subst)
        } else if (al_truthy(&(xa_gtrec_term_p(t1))) || al_truthy(&(xa_gtrec_term_p(t2)))) {
            xa_gtrec_unify(t1, t2, rem, subst, n)
        } else if (stringp(t1) && stringp(t2)) {
            xa_gtyp_unify_strs(t1, t2, rem, subst, n)
        } else if (pairp(t1) && (head(t1) == "h") && pairp(t2) && (head(t2) == "h")) {
            xa_gtyp_unify_h_h(t1, t2, rem, subst, n)
        } else if (pairp(t1) && (head(t1) == "h") && stringp(t2)) {
            if (al_truthy(&(xa_gtyp_het_compat_str_p(t1, t2))) &&
                (xa_gtyp_eff_claim_neg_p(t1, subst)).is_none()) {
                xa_gtyp_unify_loop_n(rem, subst, n)
            } else {
                cons(None, subst)
            }
        } else if (stringp(t1) && pairp(t2) && (head(t2) == "h")) {
            xa_gtyp_unify_str_h(t1, t2, rem, subst, n)
        } else if (pairp(t1) && (head(t1) == "h") && pairp(t2) && (head(t2) == "g")) {
            xa_gtyp_unify_h_g(t1, t2, rem, subst, n)
        } else if (pairp(t1) && (head(t1) == "g") && pairp(t2) && (head(t2) == "h")) {
            xa_gtyp_unify_g_h(t1, t2, rem, subst, n)
        } else if (pairp(t1) && ((head(t1) == "g") || (head(t1) == "m")) && stringp(t2)) {
            if (al_truthy(&(xa_gtyp_gradual_compat_p(t1, t2))) && (xa_gtyp_erase_neg_p(t1, subst)).is_none()) {
                xa_gtyp_unify_loop_n(rem, subst, n)
            } else {
                cons(None, subst)
            }
        } else if (stringp(t1) && pairp(t2) && ((head(t2) == "g") || (head(t2) == "m"))) {
            if (al_truthy(&(xa_gtyp_gradual_compat_p(t2, t1))) &&
                (xa_gtyp_eff_cast_bad_p(t2, subst)).is_none()) {
                xa_gtyp_unify_loop_n(rem, xa_gtyp_absorb_unk_deep(t2, subst), n)
            } else {
                cons(None, subst)
            }
        } else if (pairp(t1) && (head(t1) == "u")) {
            xa_gtyp_unify_loop_n(cons(cons(nth(1, t1), t2), cons(cons(nth(2, t1), t2), rem)), subst, n)
        } else if (pairp(t2) && (head(t2) == "u")) {
            xa_gtyp_unify_loop_n(cons(cons(t1, nth(1, t2)), cons(cons(t1, nth(2, t2)), rem)), subst, n)
        } else if ((pairp(t1) && (head(t1) == "fn")) || (pairp(t2) && (head(t2) == "fn"))) {
            xa_gtyp_unify_fn(t1, t2, rem, subst, n)
        } else if (pairp(t1) && pairp(t2) && (head(t1) == "tp") && (head(t2) == "tp")) {
            if (nth(1, t1) == nth(1, t2)) {
                xa_gtyp_unify_loop_n(rem, subst, n)
            } else {
                cons(None, subst)
            }
        } else if (pairp(t1) &&
            pairp(t2) &&
            ((head(t1) == "g") || (head(t1) == "m")) &&
            ((head(t2) == "g") || (head(t2) == "m"))) {
            xa_gtyp_unify_gm_gm(t1, t2, rem, subst, n)
        } else {
            cons(None, subst)
        }
    }
}

/// `unify-loop-n` uv-left arm: binds a free unification variable to `t2`, intercepts `uv == uv`, `__het__` erasure, and
/// the occurs check that would create a cyclic substitution.
// local
fn xa_gtyp_unify_uv_t1(t1: Val, t2: Val, rem: Val, subst: Val, n: Val) -> Val {
    if (pairp(t2) && (head(t2) == "uv") && (nth(1, t1) == nth(1, t2))) {
        xa_gtyp_unify_loop_n(rem, subst, n)
    } else if (t2 == "__het__") {
        xa_gtyp_unify_loop_n(rem, xa_avl_put(xa_gtyp_uv_key(nth(1, t1)), None, subst), n)
    } else if al_truthy(&(xa_gtyp_occurs_p(nth(1, t1), vec![t2], subst))) {
        cons(None, subst)
    } else {
        let s1 = xa_avl_put(xa_gtyp_uv_key(nth(1, t1)), xa_gtyp_strip_vec_tp(t2), subst);
        xa_gtyp_unify_loop_n(rem, if al_truthy(&(xa_gtyp_has_bot_p(t2, subst))) {
            xa_gtyp_rigid_mark(xa_gtyp_uv_key(nth(1, t1)), s1)
        } else {
            s1
        }, n)
    }
}

/// `unify-loop-n` uv-right arm: binds a free unification variable to `t1`, intercepting `__het__` and occurs.
// local
fn xa_gtyp_unify_uv_t2(t1: Val, t2: Val, rem: Val, subst: Val, n: Val) -> Val {
    if (t1 == "__het__") {
        xa_gtyp_unify_loop_n(rem, xa_avl_put(xa_gtyp_uv_key(nth(1, t2)), None, subst), n)
    } else if al_truthy(&(xa_gtyp_occurs_p(nth(1, t2), vec![t1], subst))) {
        cons(None, subst)
    } else {
        xa_gtyp_unify_loop_n(rem, xa_avl_put(
            xa_gtyp_uv_key(nth(1, t2)),
            xa_gtrec_bind_widen(xa_sym_widen_deep(xa_gtyp_strip_vec_tp(t1)), subst),
            subst
        ), n)
    }
}

/// `unify-loop-n` `nil`-left arm: `nil` accepts `nil`/`bool`/`list`/`(? T)`/`list`-head generic/`(u ...)` union/`(or ...)` carrying nil; fails otherwise.
// local
fn xa_gtyp_unify_nil_t1(t2: Val, rem: Val, subst: Val, n: Val) -> Val {
    if ((t2 == "nil") || (t2 == "bool") || (t2 == "list")) {
        xa_gtyp_unify_loop_n(rem, subst, n)
    } else if (pairp(t2) && (head(t2) == "?")) {
        xa_gtyp_unify_loop_n(rem, xa_vlu_tx_absorb_type(nth(1, t2), subst), n)
    } else if (pairp(t2) && ((head(t2) == "g") || (head(t2) == "h")) && (nth(1, t2) == "list")) {
        xa_gtyp_unify_loop_n(rem, subst, n)
    } else if (pairp(t2) && (head(t2) == "u")) {
        xa_gtyp_unify_loop_n(cons(cons("nil", nth(1, t2)), cons(cons("nil", nth(2, t2)), rem)), subst, n)
    } else if al_truthy(&(xa_gtyp_or_p(t2))) {
        if al_truthy(&(xa_gtyp_or_nil_ok_p(nth(1, t2)))) {
            xa_gtyp_unify_loop_n(rem, subst, n)
        } else {
            cons(None, subst)
        }
    } else {
        cons(None, subst)
    }
}

/// `unify-loop-n` `(or ...)`-left arm: unifies each `t1` member against `t2` (member-wise when `t2` is also `(or ...)`).
// local
fn xa_gtyp_unify_or_t1(t1: Val, t2: Val, rem: Val, subst: Val, n: Val) -> Val {
    if al_truthy(&(xa_gtyp_or_p(t2))) {
        let r = xa_gtyp_unify_or_all(nth(1, t1), nth(1, t2), subst, n);
        if al_truthy(&(head(r))) {
            xa_gtyp_unify_loop_n(rem, tail(r), n)
        } else {
            cons(None, subst)
        }
    } else {
        let r = xa_gtyp_unify_or_every(nth(1, t1), t2, subst, n);
        if al_truthy(&(head(r))) {
            xa_gtyp_unify_loop_n(rem, tail(r), n)
        } else {
            cons(None, subst)
        }
    }
}

/// `unify-loop-n` `(or ...)`-right arm: `t1` only needs to match one member of `t2`'s union.
// local
fn xa_gtyp_unify_or_t2(t1: Val, t2: Val, rem: Val, subst: Val, n: Val) -> Val {
    let r = xa_gtyp_unify_or_some(t1, nth(1, t2), subst, n);
    if al_truthy(&(head(r))) {
        xa_gtyp_unify_loop_n(rem, tail(r), n)
    } else {
        cons(None, subst)
    }
}

/// `unify-loop-n` bare-name/bare-name arm: identical, numeric-widenable, symbol-widenable, or the handful of accepted
/// vec/struct, list/pair relations unify; a bare `vec` never satisfies a struct's own field claims, and a struct owing
/// a negative effect obligation never passes for a bare `vec` (whose reads are `any`).
// local
fn xa_gtyp_unify_strs(t1: Val, t2: Val, rem: Val, subst: Val, n: Val) -> Val {
    if (t1 == t2) {
        xa_gtyp_unify_loop_n(rem, subst, n)
    } else if al_truthy(&(xa_gtyp_num_widen_ok_p(t1, t2))) {
        xa_gtyp_unify_loop_n(rem, subst, n)
    } else if ((t1 == "i64b") &&
        xa_gtyp_subst_strict_p(subst).is_none() &&
        xa_nt_code_p(t2).is_none() &&
        (xa_gtyp_eff_cast_bad_p(t2, subst)).is_none()) {
        xa_gtyp_unify_loop_n(rem, subst, n)
    } else if al_truthy(&(xa_sym_widen_ok_p(t1, t2))) {
        xa_gtyp_unify_loop_n(rem, subst, n)
    } else if ((t1 == "vec") &&
        al_truthy(&(xa_typ_is_struct_p(t2))) &&
        al_truthy(&(xa_gtyp_nom_claim_p(t2, subst)))) {
        cons(None, subst)
    } else if ((t2 == "vec") &&
        al_truthy(&(xa_typ_is_struct_p(t1))) &&
        al_truthy(&(xa_gtyp_nom_negclaim_p(t1, subst)))) {
        cons(None, subst)
    } else if ((al_truthy(&(xa_typ_is_struct_p(t1))) && (t2 == "vec")) ||
        (al_truthy(&(xa_typ_is_struct_p(t2))) && (t1 == "vec")) ||
        ((t1 == "list") && (t2 == "pair")) ||
        ((t1 == "pair") && (t2 == "list"))) {
        xa_gtyp_unify_loop_n(rem, subst, n)
    } else {
        cons(None, subst)
    }
}

/// `unify-loop-n` `h`/`h` arm: heterogeneous lists unify slot by slot or element by element; a mismatched head fails.
// local
fn xa_gtyp_unify_h_h(t1: Val, t2: Val, rem: Val, subst: Val, n: Val) -> Val {
    if (nth(1, t1) == nth(1, t2)).is_none() {
        cons(None, subst)
    } else if al_truthy(&(xa_gtyp_het_vec_slots_p(t2))) {
        xa_gtyp_unify_het_slots(xa_nth_safe(2, t1), t2, rem, subst, n)
    } else if xa_gtyp_het_list_elems_p(t2).is_none() {
        xa_gtyp_unify_loop_n(rem, subst, n)
    } else if al_truthy(&(xa_gtyp_het_list_elems_p(t1))) {
        let r = xa_gtyp_unify_or_all(nth(2, t1), nth(2, t2), subst, n);
        if al_truthy(&(head(r))) {
            xa_gtyp_unify_loop_n(rem, tail(r), n)
        } else {
            cons(None, subst)
        }
    } else {
        cons(None, subst)
    }
}

/// `unify-loop-n` bare-name / `h` arm: accepts when compatible and fills slot-typed vectors.
// local
fn xa_gtyp_unify_str_h(t1: Val, t2: Val, rem: Val, subst: Val, n: Val) -> Val {
    if (xa_gtyp_het_compat_str_p(t2, t1)).is_none() {
        cons(None, subst)
    } else if al_truthy(&(xa_gtyp_het_vec_slots_p(t2))) {
        xa_gtyp_unify_het_slots(None, t2, rem, subst, n)
    } else {
        xa_gtyp_unify_loop_n(rem, subst, n)
    }
}

/// `unify-loop-n` `h` / `g` arm: vec-literal into tuple pushes per-slot pairs, a monomorphic element covers an
/// `(or A B ...)` destination, and the compatible path checks each literal slot. A literal owing a negative effect
/// obligation never meets an `any` element slot (`(list any)`, `(pair any any)`, `(vec any)`), which would erase it.
// local
fn xa_gtyp_unify_h_g(t1: Val, t2: Val, rem: Val, subst: Val, n: Val) -> Val {
    if ((nth(1, t1) == "vec") && (nth(1, t2) == "tuple")) {
        let lits = xa_nth_safe(2, t1);
        let es = nth(2, t2);
        if (pairp(lits) && (xa_list_len(lits) == xa_list_len(es))) {
            xa_gtyp_unify_loop_n(xa_gtyp_push_pairs(lits, es, rem), subst, n)
        } else {
            cons(None, subst)
        }
    } else if al_truthy(&(xa_gtyp_het_or_elem_p(t1, t2, subst))) {
        xa_gtyp_unify_loop_n(xa_gtyp_push_all_to_one(nth(2, t1), head(nth(2, t2)), rem), subst, n)
    } else if al_truthy(&(xa_gtyp_het_compat_g_p(t1, t2, subst))) {
        if pairp(xa_nth_safe(3, t2)) {
            xa_gtyp_unify_lit_slots(xa_nth_safe(2, t1), nth(3, t2), t2, rem, subst, n)
        } else if al_truthy(&(xa_gtyp_eff_claim_neg_p(t1, subst))) {
            cons(None, subst)
        } else {
            xa_gtyp_unify_loop_n(rem, subst, n)
        }
    } else {
        cons(None, subst)
    }
}

/// `unify-loop-n` `g` / `h` arm: fills slot-typed vectors when the generic shape is compatible.
// local
fn xa_gtyp_unify_g_h(t1: Val, t2: Val, rem: Val, subst: Val, n: Val) -> Val {
    if (xa_gtyp_het_compat_g_p(t2, t1, subst)).is_none() {
        cons(None, subst)
    } else if al_truthy(&(xa_gtyp_het_vec_slots_p(t2))) {
        xa_gtyp_unify_het_slots(xa_nth_safe(3, t1), t2, rem, subst, n)
    } else {
        xa_gtyp_unify_loop_n(rem, subst, n)
    }
}

/// `unify-loop-n` `fn`/`fn` arm (merging the three fn-related dispatch cases): handles bare `fn` on either side
/// (claim-neg check / absorb) and full `(fn ...)`/`(fn ...)` with contravariant param, covariant return, and `!e <= !e'`.
// local
fn xa_gtyp_unify_fn(t1: Val, t2: Val, rem: Val, subst: Val, n: Val) -> Val {
    if (pairp(t1) && (head(t1) == "fn") && (t2 == "fn")) {
        if al_truthy(&(xa_gtyp_eff_claim_neg_p(t1, subst))) {
            cons(None, subst)
        } else {
            xa_gtyp_unify_loop_n(rem, subst, n)
        }
    } else if ((t1 == "fn") && pairp(t2) && (head(t2) == "fn")) {
        if al_truthy(&(xa_gtyp_eff_cast_bad_p(t2, subst))) {
            cons(None, subst)
        } else {
            xa_gtyp_unify_loop_n(rem, xa_gtyp_absorb_unk_deep(t2, subst), n)
        }
    } else if (pairp(t1) && (head(t1) == "fn") && pairp(t2) && (head(t2) == "fn")) {
        if ((xa_list_len(nth(1, t1)) == xa_list_len(nth(1, t2))) &&
            al_truthy(&(xa_gtyp_eff_sub_p(xa_gtyp_fn_eff(t1), xa_gtyp_fn_eff(t2)))) &&
            (xa_gtyp_bot_sinks_bad_p(nth(1, t2), nth(1, t1), subst)).is_none()) {
            xa_gtyp_unify_loop_n(cons(cons(nth(2, t1), nth(2, t2)), xa_gtyp_push_pairs(nth(1, t2), nth(1, t1), rem)), subst, n)
        } else {
            cons(None, subst)
        }
    } else {
        cons(None, subst)
    }
}

/// `unify-loop-n` `(g/m ...)` on both sides arm: identical nominal heads with per-arg invariance recheck, plus the
/// `vec`/`tuple`, `tuple`/`vec` 1-arg, and `list`/`pair` shape bridges.
// local
fn xa_gtyp_unify_gm_gm(t1: Val, t2: Val, rem: Val, subst: Val, n: Val) -> Val {
    if ((nth(1, t1) == nth(1, t2)) && (xa_list_len(nth(2, t1)) == xa_list_len(nth(2, t2)))) {
        let mode = xa_gtyp_inv_mode(nth(1, t1));
        if al_truthy(&(xa_gtyp_inv_args_claim_ok_p(nth(1, t1), mode, nth(2, t1), nth(2, t2), subst))) {
            if pairp(xa_nth_safe(3, t2)) {
                xa_gtyp_unify_lit_slots(xa_nth_safe(3, t1), nth(3, t2), t2, xa_gtyp_push_g_args(nth(1, t1), mode, nth(2, t1), nth(2, t2), subst, 0, xa_gtyp_inv_recheck_push(nth(1, t1), mode, nth(2, t1), nth(2, t2), subst, rem)), subst, n)
            } else {
                xa_gtyp_unify_loop_n(xa_gtyp_push_g_args(nth(1, t1), mode, nth(2, t1), nth(2, t2), subst, 0, xa_gtyp_inv_recheck_push(nth(1, t1), mode, nth(2, t1), nth(2, t2), subst, rem)), subst, n)
            }
        } else {
            cons(None, subst)
        }
    } else if ((nth(1, t1) == "vec") && (nth(1, t2) == "tuple")) {
        let lits = xa_nth_safe(3, t1);
        let es = nth(2, t2);
        if (pairp(lits) && (xa_list_len(lits) == xa_list_len(es))) {
            xa_gtyp_unify_loop_n(xa_gtyp_push_pairs(lits, es, rem), subst, n)
        } else {
            cons(None, subst)
        }
    } else if ((nth(1, t1) == "tuple") && (nth(1, t2) == "vec") && (xa_list_len(nth(2, t2)) == 1)) {
        xa_gtyp_unify_loop_n(xa_gtyp_push_all_to_one(nth(2, t1), head(nth(2, t2)), rem), subst, n)
    } else if ((nth(1, t1) == "list") &&
        (xa_list_len(nth(2, t1)) == 1) &&
        (nth(1, t2) == "pair") &&
        (xa_list_len(nth(2, t2)) == 2)) {
        xa_gtyp_unify_loop_n(cons(cons(nth(0, nth(2, t1)), nth(0, nth(2, t2))), cons(cons(t1, nth(1, nth(2, t2))), rem)), subst, n)
    } else if ((nth(1, t2) == "list") &&
        (xa_list_len(nth(2, t2)) == 1) &&
        (nth(1, t1) == "pair") &&
        (xa_list_len(nth(2, t1)) == 2)) {
        xa_gtyp_unify_loop_n(cons(cons(nth(0, nth(2, t1)), nth(0, nth(2, t2))), cons(cons(nth(1, nth(2, t1)), t2), rem)), subst, n)
    } else {
        cons(None, subst)
    }
}

/// Wave-T11 covariant-effect arm of `xa-gtyp-unify-loop-n`: a definite effect pair passes when the actual set is a
/// subset of the expected one, and anything else falls back to the invariant unify path.
pub fn xa_gtyp_unify_eff_cov(t2: Val, rem: Val, subst: Val, n: Val) -> Val {
    let ea = xa_gtyp_deref(head(t2), subst);
    let eb = xa_gtyp_deref(tail(t2), subst);
    if (pairp(ea) && (head(ea) == "eff") && pairp(eb) && (head(eb) == "eff")) {
        if al_truthy(&(xa_gtyp_eff_sub_p(ea, eb))) {
            xa_gtyp_unify_loop_n(rem, subst, n)
        } else {
            cons(None, subst)
        }
    } else {
        xa_gtyp_unify_loop_n(cons(cons(ea, eb), rem), subst, n)
    }
}

/// Unifies an actual vector whose literal slot types are `ls1` (nil when unknown) against the heterogeneous vector
/// literal type `t2`, whose recorded slots a tuple check reads as exact claims: equal-length slots pair up, other
/// recorded slots fail, and unknown slots pass only when no slot of `t2` makes a definite effect claim
/// (`xa-gtyp-eff-cast-bad-p`), binding `t2`'s open variables to `any` like any other unknown actual.
pub fn xa_gtyp_unify_het_slots(ls1: Val, t2: Val, rem: Val, subst: Val, n: Val) -> Val {
    if (pairp(ls1) && (xa_list_len(ls1) == xa_list_len(nth(2, t2)))) {
        xa_gtyp_unify_loop_n(xa_gtyp_push_pairs(ls1, nth(2, t2), rem), subst, n)
    } else if pairp(ls1) {
        cons(None, subst)
    } else if al_truthy(&(xa_gtyp_eff_cast_bad_p(t2, subst))) {
        cons(None, subst)
    } else {
        xa_gtyp_unify_loop_n(rem, xa_gtyp_absorb_unk_deep(t2, subst), n)
    }
}

/// Unifies the recorded literal slot types `ls1` of an actual vector (nil when unknown) against the recorded slots `ls2`
/// of an expected `("g" "vec" (E) ls2)` term `t2` (exact per-slot claims a tuple check reads): equal-length slots pair
/// up, other recorded slots fail, and unknown slots pass only when no slot makes a claim (`xa-gtyp-claim-bot-p`).
pub fn xa_gtyp_unify_lit_slots(ls1: Val, ls2: Val, t2: Val, rem: Val, subst: Val, n: Val) -> Val {
    if (pairp(ls1) && (xa_list_len(ls1) == xa_list_len(ls2))) {
        xa_gtyp_unify_loop_n(xa_gtyp_push_pairs(ls1, ls2, rem), subst, n)
    } else if pairp(ls1) {
        cons(None, subst)
    } else if al_truthy(&(xa_gtyp_claim_bot_p(ls2, subst))) {
        cons(None, subst)
    } else {
        xa_gtyp_unify_loop_n(rem, xa_gtyp_absorb_unk_deep(t2, subst), n)
    }
}

/// True when the raw term `r` is a bound unification variable whose chain end is rigid (`xa-gtyp-rigid-key-p`).
pub fn xa_gtyp_rigid_raw_p(r: Val, subst: Val) -> Val {
    if (!((subst.get(xa_gtyp_uv_key(nth(1, r)))).is_none())) {
        xa_gtyp_rigid_key_p(xa_gtyp_uv_key(nth(1, xa_gtyp_uv_chain_end(r, subst))), subst)
    } else {
        None
    }
}

/// True when a value of type `a` flowing into a receiver of type `e` would put a value into one of `e`'s bottom slots:
/// a `"__err__"` receiver slot met by anything but bottom or an open variable (which binds to it), followed through
/// matching constructors, with a function's parameters flowing back the other way. Such a receiver is RIGID (a
/// function's parameter, a rigid binding): its body or users assumed the slot empty, so the value must be refused.
/// Never inside a bottom-flag probe (`" ?probe"`, `xa-gtyp-probe-body`), whose parameters are bottom by construction.
pub fn xa_gtyp_bot_sink_bad_p(a: Val, e: Val, subst: Val) -> Val {
    if (subst.get(" ?probe")).is_none() {
        xa_gtyp_bot_sink_loop(vec![cons(a, e)], subst, 0, None)
    } else {
        None
    }
}

/// True when some argument type of `as` would put a value into a bottom slot of the matching receiver type in `es`.
pub fn xa_gtyp_bot_sinks_bad_p(as_: Val, es: Val, subst: Val) -> Val {
    if (pairp(as_).is_none() || pairp(es).is_none()) {
        None
    } else if al_truthy(&(xa_gtyp_bot_sink_bad_p(head(as_), head(es), subst))) {
        true
    } else {
        xa_gtyp_bot_sinks_bad_p(tail(as_), tail(es), subst)
    }
}

/// Worker of `xa-gtyp-bot-sink-bad-p` over `(source . receiver)` pairs aligned structurally; mismatched shapes stop the
/// walk there (the unifier itself decides whether they fit).
pub fn xa_gtyp_bot_sink_loop(stk: Val, subst: Val, n: Val, seen: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let ra = head(head(stk));
        let re = tail(head(stk));
        let mk = if ((pairp(ra) && (head(ra) == "uv")) || (pairp(re) && (head(re) == "uv"))) {
            concat((if pairp(ra) { nth(1, ra) } else { ra }).to_string(), concat("|", (if pairp(re) { nth(1, re) } else { re }).to_string()))
        } else {
            None
        };
        let dup = ((!mk.is_none()) && (!((xa_sb_has_p(mk, seen)).is_none())));
        let seen_2 = (if mk.is_none() { seen } else { xa_avl_put(mk, true, seen) });
        let a = (if al_truthy(&(dup)) { None } else { xa_gtyp_deref(ra, subst) });
        let e = (if al_truthy(&(dup)) { "__ok__" } else { xa_gtyp_deref(re, subst) });
        let rem = tail(stk);
        if (n > (4 * xa_gtyp_size_lim())) {
            true
        } else if al_truthy(&(dup)) {
            xa_gtyp_bot_sink_loop(rem, subst, (n + 1), seen_2)
        } else if (e == "__err__") {
            if ((a == "__err__") || (pairp(a) && (head(a) == "uv"))) {
                xa_gtyp_bot_sink_loop(rem, subst, (n + 1), seen_2)
            } else {
                true
            }
        } else if (pairp(e) &&
            (a.is_none() || (stringp(a) && (!(a == "nil")) && (!(a == "__err__")))) &&
            al_truthy(&(xa_gtyp_bot_pos_loop(vec![cons(e, true)], subst, 1, None)))) {
            true
        } else if (pairp(a).is_none() || pairp(e).is_none()) {
            xa_gtyp_bot_sink_loop(rem, subst, (n + 1), seen_2)
        } else if (head(e) == "?") {
            xa_gtyp_bot_sink_loop(cons(cons((if (head(a) == "?") { nth(1, a) } else { a }), nth(1, e)), rem), subst, (n + 1), seen_2)
        } else if (((head(a) == "g") || (head(a) == "m")) &&
            ((head(e) == "g") || (head(e) == "m")) &&
            (nth(1, a) == nth(1, e)) &&
            (xa_list_len(nth(2, a)) == xa_list_len(nth(2, e)))) {
            let la = xa_nth_safe(3, a);
            let le = xa_nth_safe(3, e);
            let r1 = if (pairp(la) && pairp(le) && (xa_list_len(la) == xa_list_len(le))) {
                xa_gtyp_push_pairs(la, le, rem)
            } else {
                rem
            };
            xa_gtyp_bot_sink_loop(xa_gtyp_push_g_args(nth(1, a), xa_gtyp_inv_mode(nth(1, a)), nth(2, a), nth(2, e), subst, 0, r1), subst, (n + 1), seen_2)
        } else if ((head(a) == "fn") && (head(e) == "fn") && (xa_list_len(nth(1, a)) == xa_list_len(nth(1, e)))) {
            xa_gtyp_bot_sink_loop(cons(cons(nth(2, a), nth(2, e)), xa_gtyp_push_pairs(nth(1, e), nth(1, a), rem)), subst, (n + 1), seen_2)
        } else if ((head(a) == "values") &&
            (head(e) == "values") &&
            (xa_list_len(nth(1, a)) == xa_list_len(nth(1, e)))) {
            xa_gtyp_bot_sink_loop(xa_gtyp_push_pairs(nth(1, a), nth(1, e), rem), subst, (n + 1), seen_2)
        } else if (al_truthy(&(xa_gtyp_vn_p(a))) && al_truthy(&(xa_gtyp_vn_p(e)))) {
            xa_gtyp_bot_sink_loop(cons(cons(nth(2, a), nth(2, e)), rem), subst, (n + 1), seen_2)
        } else if ((head(a) == "h") &&
            (head(e) == "h") &&
            pairp(xa_nth_safe(2, a)) &&
            pairp(xa_nth_safe(2, e)) &&
            (xa_list_len(nth(2, a)) == xa_list_len(nth(2, e)))) {
            xa_gtyp_bot_sink_loop(xa_gtyp_push_pairs(nth(2, a), nth(2, e), rem), subst, (n + 1), seen_2)
        } else {
            xa_gtyp_bot_sink_loop(rem, subst, (n + 1), seen_2)
        }
    }
}

/// Tries to unify actual type `t1` against each member of a closed union until one succeeds, returning
/// `(ok . subst)`; failed attempts never leak their bindings because `subst` is persistent, and the shared
/// step count `n` bounds the search.
pub fn xa_gtyp_unify_or_some(t1: Val, ms: Val, subst: Val, n: Val) -> Val {
    if (al_truthy(&(subst)) &&
        (!((subst.get(" ?vltx")).is_none())) &&
        al_truthy(&(xa_vlu_or_has_vn_p(ms, subst)))) {
        xa_vlu_or_some(t1, ms, subst, n)
    } else {
        xa_gtyp_unify_or_some_plain(t1, ms, subst, n)
    }
}

/// Plain member-by-member union matching when no active length-indexed disjunction is present.
pub fn xa_gtyp_unify_or_some_plain(t1: Val, ms: Val, subst: Val, n: Val) -> Val {
    if ms.is_none() {
        cons(None, subst)
    } else {
        let _c = xa_gtyp_size_chk_in(n, (4 * xa_gtyp_size_lim()), subst);
        let r = xa_gtyp_unify_loop_n(vec![cons(t1, head(ms))], subst, n);
        if (al_truthy(&(head(r))) && al_truthy(&(xa_vlu_tx_trial_ok_p(tail(r))))) {
            r
        } else {
            xa_gtyp_unify_or_some_plain(t1, tail(ms), subst, (n + 1))
        }
    }
}

/// Checks that every member of an actual closed union is accepted by some member of the expected union.
pub fn xa_gtyp_unify_or_all(ss: Val, ms: Val, subst: Val, n: Val) -> Val {
    if ss.is_none() {
        cons(true, subst)
    } else {
        let r = xa_gtyp_unify_or_some(head(ss), ms, subst, n);
        if al_truthy(&(head(r))) {
            xa_gtyp_unify_or_all(tail(ss), ms, tail(r), (n + 1))
        } else {
            cons(None, subst)
        }
    }
}

/// Upcasts a closed union to one non-union expected type: sound only when every member satisfies it.
pub fn xa_gtyp_unify_or_every(ss: Val, tk: Val, subst: Val, n: Val) -> Val {
    if ss.is_none() {
        cons(true, subst)
    } else {
        let _c = xa_gtyp_size_chk_in(n, (4 * xa_gtyp_size_lim()), subst);
        let r = xa_gtyp_unify_loop_n(vec![cons(head(ss), tk)], subst, n);
        if al_truthy(&(head(r))) {
            xa_gtyp_unify_or_every(tail(ss), tk, tail(r), (n + 1))
        } else {
            cons(None, subst)
        }
    }
}

/// Tests whether every member of `as` also appears in `bs` (closed unions compare as member sets, so
/// source order never matters).
pub fn xa_gtyp_or_subset_p(as_: Val, bs: Val) -> Val {
    if as_.is_none() {
        true
    } else if al_truthy(&(xa_gtyp_or_member_p(head(as_), bs))) {
        xa_gtyp_or_subset_p(tail(as_), bs)
    } else {
        None
    }
}

/// Set equality of two closed-union member lists.
pub fn xa_gtyp_or_set_eq_p(as_: Val, bs: Val) -> Val {
    (if (xa_list_len(as_) == xa_list_len(bs)) { xa_gtyp_or_subset_p(as_, bs) } else { None })
}

/// Tests for an unbound unification variable left by `xa-gtyp-deref`: inference may still bind it to any
/// type, a closed union included.
pub fn xa_gtyp_open_uv_p(d: Val) -> Val {
    (pairp(d) && (head(d) == "uv"))
}

/// Initial `(subst . next-uid)` state for one generic-checker run in module table `st0` (the uid starts at `w` under a
/// sandbox work budget `wlim`, else at 1). `subst` starts out holding `st0` itself under `" ?st0"`, so unifier guards
/// (`xa-gtyp-eff-opaque-p`) can resolve nominal struct/ADT field types without extra threading, plus the nominal
/// effect-claim tables (`" ?eclaims"`, `" ?enclaims"`) and the type parameters a generic re-check marks
/// (`" ?efftp"`, `" ?effntp"`), all read by `xa-gtyp-eff-claim-pol-p`. Unification variable ids are fixnums, so the string keys
/// never meet a binding.
pub fn xa_gtyp_init_dyn(st0: Val, wlim: Val, w: Val) -> Val {
    let gid = (if wlim.is_none() { 1 } else { w });
    if st0.is_none() {
        cons(None, gid)
    } else {
        let cl = xa_sb_get_val(" ?eclaims", st0);
        let ncl = xa_sb_get_val(" ?enclaims", st0);
        let tv = xa_sb_get_val(" ?tvar", st0);
        let pn = xa_sb_get_val(" ?pidnoms", st0);
        let fn_ = xa_sb_get_val(" ?fnnoms", st0);
        let mk = xa_sb_get_val(" ?efftp", st0);
        let nmk = xa_sb_get_val(" ?effntp", st0);
        let ec = xa_sb_get_val(" ?effcov", st0);
        let s0 = xa_avl_put(" ?st0", st0, None);
        let s1 = (if ncl.is_none() { s0 } else { xa_avl_put(" ?enclaims", ncl, s0) });
        let s2 = (if cl.is_none() { s1 } else { xa_avl_put(" ?eclaims", cl, s1) });
        let s3 = (if tv.is_none() { s2 } else { xa_avl_put(" ?tvar", tv, s2) });
        let s4 = (if ec.is_none() { s3 } else { xa_avl_put(" ?effcov", ec, s3) });
        let s5 = (if pn.is_none() { s4 } else { xa_avl_put(" ?pidnoms", pn, s4) });
        let s6 = (if fn_.is_none() { s5 } else { xa_avl_put(" ?fnnoms", fn_, s5) });
        let s7 = (if nmk.is_none() { s6 } else { xa_avl_put(" ?effntp", nmk, s6) });
        cons((if mk.is_none() { s7 } else { xa_avl_put(" ?efftp", mk, s7) }), gid)
    }
}

/// Records the enclosing function name `fn` in `dyn`'s substitution under `" ?fn"` so deep diagnostics name it.
pub fn xa_gtyp_with_fn(fn_: Val, dyn_: Val) -> Val {
    if stringp(fn_) {
        cons(xa_avl_put(" ?fn", fn_, head(dyn_)), tail(dyn_))
    } else {
        dyn_
    }
}

/// True when the substitution `subst` of a generic-checker run (`xa-gtyp-init-dyn`) belongs to a `--strict-types`
/// compile (`" ?strict_tc"` in the module table it holds under `" ?st0"`).
pub fn xa_gtyp_subst_strict_p(subst: Val) -> Val {
    let st0 = xa_sb_get_val(" ?st0", subst);
    ((!st0.is_none()) && (!((xa_sb_get_val(" ?strict_tc", st0)).is_none())))
}

/// True when string atom `s` is a known scalar or bare container name carrying no hidden effect parameter or
/// function type (`"fn"` and `"__het__"` are excluded, and unknown atoms fail closed).
pub fn xa_gtyp_eff_opaque_atom_ok_p(s: Val) -> Val {
    al_or(
        xa_sym_lit_p(s),
        || al_or(
            xa_str_in(
                s,
                "i64",
                "f64",
                "f32",
                "i32",
                "u8",
                "bool",
                "str",
                "sym",
                "nil",
                "slice",
                "strbuf",
                "ext-bytes",
                "mut-bytes",
                "pid"
            ),
            || al_or(
                xa_str_in(s, "i64-vec", "f64-vec", "f32-vec", "i32-vec", "u8-vec"),
                || xa_str_in(s, "vec", "list", "pvec", "map", "pair", "tuple", "future", "__err__")
            )
        )
    )
}

/// Builtin generic container constructors whose type arguments alone determine effect opacity.
pub fn xa_gtyp_eff_opaque_builtin_g_p(nm: Val) -> Val {
    xa_str_in(nm, "vec", "list", "pvec", "map", "pair", "tuple", "pid", "future")
}

/// True when a nominal type's formal parameter list `tps` declares any effect parameter (leading `!`).
pub fn xa_gtyp_tparams_has_eff_p(tps: Val) -> Val {
    if tps.is_none() {
        None
    } else if (stringp(head(tps)) && (head(tps).len() > 0) && (al_at(head(tps), 0) == 33)) {
        true
    } else {
        xa_gtyp_tparams_has_eff_p(tail(tps))
    }
}

/// Maps every non-effect formal type parameter in `tps` to the effect-free scalar `"i64"` so expanding a generic
/// nominal type's body checks only concrete types introduced by its declaration (its actual type arguments are
/// checked directly on the worklist).
pub fn xa_gtyp_eff_opaque_tmap(tps: Val, acc: Val) -> Val {
    if tps.is_none() {
        acc
    } else {
        xa_gtyp_eff_opaque_tmap(tail(tps), xa_avl_put(head(tps), "i64", acc))
    }
}

/// Resolves nominal struct/ADT `nm` through `st0`'s `" ?typmeta:"` table for `xa-gtyp-eff-opaque-p`, skipping
/// already-visited names (`seen`) to terminate on recursive declarations, failing closed on missing metadata,
/// effect-parameterized headers, or unapplied generics, and returning `(opaque . (rem . seen))`.
pub fn xa_gtyp_eff_opaque_nom_expand(nm: Val, targs: Val, has_args: Val, rem: Val, st0: Val, seen: Val) -> Val {
    if al_truthy(&(xa_sb_has_p(nm, seen))) {
        cons(None, cons(rem, seen))
    } else {
        let tm = (if st0.is_none() { None } else { xa_sb_get_val(concat(" ?typmeta:", nm), st0) });
        if tm.is_none() {
            cons(true, None)
        } else if (has_args.is_none() && (nth(0, tm) > 0)) {
            cons(true, None)
        } else if al_truthy(&(xa_gtyp_tparams_has_eff_p(nth(1, tm)))) {
            cons(true, None)
        } else if (al_truthy(&(has_args)) && (xa_list_len(targs) < nth(0, tm))) {
            cons(true, None)
        } else {
            let tmap = (if al_truthy(&(has_args)) { xa_gtyp_eff_opaque_tmap(nth(1, tm), None) } else { None });
            let rawts = (if al_truthy(&(nth(3, tm))) { xa_data_vars_raw_types(nth(2, tm), None) } else { nth(2, tm) });
            let ftys = xa_gtyp_raw_list(rawts, tmap, st0, None);
            let seen1 = xa_sb_put(nm, true, seen);
            cons(None, cons(xa_rev_prepend(ftys, rem), seen1))
        }
    }
}

/// Explicit-stack structural test whether a type term may carry an effect that runtime guards cannot see: a
/// function type (bare `"fn"` or `("fn" ...)`), an effect argument (`(Router !io)` and `(Router !pure)` share one
/// runtime layout), a type/unification variable, or a nominal `struct`/`data` type whose declared fields/payloads
/// transitively reach one (resolved via `st0` with cycle detection `seen`). Walks type-AST constructors explicitly
/// (never raw cons tails) and fails closed on unknown forms or budget exhaustion, so closed-union checking stays
/// member-order-independent and blocks monomorphic struct/ADT wrappers holding effect-parameterized values.
pub fn xa_gtyp_eff_opaque_p(stk: Val, subst: Val, st0: Val, seen: Val, n: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let t0 = xa_gtyp_deref(head(stk), subst);
        let rem = tail(stk);
        if (n > (4 * xa_gtyp_size_lim())) {
            true
        } else if t0.is_none() {
            xa_gtyp_eff_opaque_p(rem, subst, st0, seen, (n + 1))
        } else if stringp(t0) {
            if al_truthy(&(xa_gtyp_eff_opaque_atom_ok_p(t0))) {
                xa_gtyp_eff_opaque_p(rem, subst, st0, seen, (n + 1))
            } else if al_truthy(&(xa_typ_is_struct_p(t0))) {
                let er = xa_gtyp_eff_opaque_nom_expand((&t0[7..t0.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */), None, None, rem, st0, seen);
                if al_truthy(&(head(er))) {
                    true
                } else {
                    xa_gtyp_eff_opaque_p(head(tail(er)), subst, st0, tail(tail(er)), (n + 1))
                }
            } else {
                true
            }
        } else if pairp(t0).is_none() {
            true
        } else if al_truthy(&(xa_str_in(head(t0), "eff", "tp", "uv", "fn", "poly"))) {
            true
        } else if ((head(t0) == "g") || (head(t0) == "m")) {
            let nm = nth(1, t0);
            let targs = nth(2, t0);
            let lits = xa_nth_safe(3, t0);
            let s1 = xa_rev_prepend(targs, (if pairp(lits) { xa_rev_prepend(lits, rem) } else { rem }));
            if al_truthy(&(xa_gtyp_eff_opaque_builtin_g_p(nm))) {
                xa_gtyp_eff_opaque_p(s1, subst, st0, seen, (n + 1))
            } else {
                let er = xa_gtyp_eff_opaque_nom_expand(nm, targs, true, s1, st0, seen);
                if al_truthy(&(head(er))) {
                    true
                } else {
                    xa_gtyp_eff_opaque_p(head(tail(er)), subst, st0, tail(tail(er)), (n + 1))
                }
            }
        } else if (head(t0) == "h") {
            let lits = xa_nth_safe(2, t0);
            if pairp(lits) {
                xa_gtyp_eff_opaque_p(xa_rev_prepend(lits, rem), subst, st0, seen, (n + 1))
            } else {
                true
            }
        } else if ((head(t0) == "or") || (head(t0) == "values")) {
            xa_gtyp_eff_opaque_p(xa_rev_prepend(nth(1, t0), rem), subst, st0, seen, (n + 1))
        } else if (head(t0) == "?") {
            xa_gtyp_eff_opaque_p(cons(nth(1, t0), rem), subst, st0, seen, (n + 1))
        } else if (head(t0) == "u") {
            xa_gtyp_eff_opaque_p(cons(nth(1, t0), cons(nth(2, t0), rem)), subst, st0, seen, (n + 1))
        } else if (head(t0) == "vn") {
            xa_gtyp_eff_opaque_p(cons(nth(2, t0), rem), subst, st0, seen, (n + 1))
        } else {
            true
        }
    }
}

/// Gradual `any` (the unifier's `nil`) or an earlier `__err__` against a closed union in a container argument: `any`
/// is consistent with every type, a union included, exactly as `(pair sym i64)` meets `(pair sym any)`, unless the
/// union holds an effect-opaque member (`xa-gtyp-eff-opaque-p`), which keeps the closed-union guard.
pub fn xa_gtyp_gradual_union_ok_p(da: Val, db: Val, subst: Val) -> Val {
    let st0 = xa_sb_get_val(" ?st0", subst);
    if ((da.is_none() || (da == "__err__")) && al_truthy(&(xa_gtyp_or_p(db)))) {
        (xa_gtyp_eff_opaque_p(vec![db], subst, st0, None, 0)).is_none()
    } else if ((db.is_none() || (db == "__err__")) && al_truthy(&(xa_gtyp_or_p(da)))) {
        (xa_gtyp_eff_opaque_p(vec![da], subst, st0, None, 0)).is_none()
    } else {
        None
    }
}

/// Invariance guard for a container's type argument: a closed union may only meet an identical union
/// there, because `(map (or i64 str) V)` and `(map i64 V)` must stay distinct types. An open type variable
/// is the exception: `(get m 1)` instantiates `(map K V)`, and binding `K` to the union itself keeps both
/// sides identical, so union-keyed containers reach every generic builtin and user generic. Gradual `any`
/// meets an effect-free union in either direction (`xa-gtyp-gradual-union-ok-p`).
pub fn xa_gtyp_inv_arg_ok_p(a: Val, b: Val, subst: Val) -> Val {
    let da = xa_gtyp_deref(a, subst);
    let db = xa_gtyp_deref(b, subst);
    if (al_truthy(&(xa_gtyp_open_uv_p(da))) || al_truthy(&(xa_gtyp_open_uv_p(db)))) {
        true
    } else if al_truthy(&(xa_gtyp_gradual_union_ok_p(da, db, subst))) {
        true
    } else if al_truthy(&(xa_sym_union_widen_ok_p(da, db))) {
        true
    } else if (al_truthy(&(xa_gtyp_or_p(da))) && al_truthy(&(xa_gtyp_or_p(db)))) {
        xa_gtyp_or_set_eq_p(nth(1, da), nth(1, db))
    } else if al_truthy(&(xa_gtyp_or_p(da))) {
        None
    } else if al_truthy(&(xa_gtyp_or_p(db))) {
        None
    } else {
        true
    }
}

/// Element-position guard for the covariant containers `(list T)`, `(vec T)`, `(pvec T)` and `(map K V)` values:
/// a narrower actual element may flow into a wider closed union or a nullable `(? T)` whose inner type accepts it,
/// an open type variable binds to an actual union element, and an effect-free union element also flows into gradual
/// `any` (`xa-gtyp-gradual-union-ok-p`), while narrowing into a smaller union or concrete non-union element stays rejected.
pub fn xa_gtyp_cov_arg_ok_p(a: Val, b: Val, subst: Val) -> Val {
    let da = xa_gtyp_deref(a, subst);
    let db = xa_gtyp_deref(b, subst);
    if al_truthy(&(xa_gtyp_gradual_union_ok_p(da, db, subst))) {
        true
    } else if (pairp(db) && (head(db) == "?")) {
        xa_gtyp_cov_arg_ok_p(da, nth(1, db), subst)
    } else if al_truthy(&(xa_sym_union_widen_ok_p(da, db))) {
        true
    } else if (al_truthy(&(xa_gtyp_or_p(da))) && al_truthy(&(xa_gtyp_or_p(db)))) {
        xa_gtyp_or_subset_p(nth(1, da), nth(1, db))
    } else if (al_truthy(&(xa_gtyp_or_p(da))) && xa_gtyp_open_uv_p(db).is_none()) {
        None
    } else {
        true
    }
}

/// Order-insensitive equality of two optional effect terms (`nil` or `("eff" mask evars)`), used by invariant
/// container comparison (`(pid ...)`) so `(!e1 !e2)` and `(!e2 !e1)` denote the same effect set.
pub fn xa_gtyp_eff_eq_p(e1: Val, e2: Val) -> Val {
    if (e1.is_none() && e2.is_none()) {
        true
    } else if (e1.is_none() || e2.is_none()) {
        None
    } else {
        (if al_truthy(&(xa_gtyp_eff_sub_p(e1, e2))) { xa_gtyp_eff_sub_p(e2, e1) } else { None })
    }
}

/// Explicit-stack structural equality for invariant container arguments: `(pid M)` admits exactly one `M`,
/// so every compound (`(? T)`, `(fn ...)` with its effects, `(tuple ...)`, `(vec ...)`, `(pair ...)`,
/// `(list ...)`, `(map ...)`, `(or ...)`, `(pid ...)`, `(future ...)`, structs and ADTs) is compared
/// recursively instead of unifying with a wider or nullable partner. Gradual `any`, `__err__` and unbound
/// `("uv" ...)` slots stay open so inference can still bind them; during `--strict-types` pid re-checking
/// (`" ?spid_rechk"`), an actual bare `pid` outside any nested `(pid M)` protocol also meets a rebound `(pid M)`.
pub fn xa_gtyp_inv_eq_loop(stk: Val, subst: Val) -> Val {
    if stk.is_none() {
        true
    } else {
        let pr = head(stk);
        let rem = tail(stk);
        if al_eq(head(pr), sym("xa-spid-restore")) {
            xa_gtyp_inv_eq_loop(rem, xa_avl_put(" ?spid_rechk", tail(pr), subst))
        } else {
            let a = xa_gtyp_deref(head(pr), subst);
            let b = xa_gtyp_deref(tail(pr), subst);
            if (a.is_none() || b.is_none()) {
                xa_gtyp_inv_eq_loop(rem, subst)
            } else if ((a == "__err__") || (b == "__err__")) {
                xa_gtyp_inv_eq_loop(rem, subst)
            } else if ((pairp(a) && (head(a) == "uv")) || (pairp(b) && (head(b) == "uv"))) {
                xa_gtyp_inv_eq_loop(rem, subst)
            } else if ((!((subst.get(" ?spid_rechk")).is_none())) &&
                (a == "pid") &&
                pairp(b) &&
                (head(b) == "g") &&
                (nth(1, b) == "pid")) {
                xa_gtyp_inv_eq_loop(rem, subst)
            } else if (stringp(a) && stringp(b)) {
                if (a == b) {
                    xa_gtyp_inv_eq_loop(rem, subst)
                } else {
                    None
                }
            } else if (pairp(a).is_none() || pairp(b).is_none()) {
                if (a == b) {
                    xa_gtyp_inv_eq_loop(rem, subst)
                } else {
                    None
                }
            } else if (al_truthy(&(xa_gtrec_term_p(a))) && al_truthy(&(xa_gtrec_term_p(b)))) {
                let r = xa_gtrec_inv_eq_push(a, b, subst, rem);
                if al_eq(r, sym("fail")) {
                    None
                } else {
                    xa_gtyp_inv_eq_loop(r, subst)
                }
            } else if (head(a) == head(b)).is_none() {
                None
            } else if al_truthy(&(xa_gtyp_or_p(a))) {
                if (al_truthy(&(xa_gtyp_or_p(b))) && al_truthy(&(xa_gtyp_or_set_eq_p(nth(1, a), nth(1, b))))) {
                    xa_gtyp_inv_eq_loop(rem, subst)
                } else {
                    None
                }
            } else if (head(a) == "?") {
                xa_gtyp_inv_eq_loop(cons(cons(nth(1, a), nth(1, b)), rem), subst)
            } else if (head(a) == "u") {
                xa_gtyp_inv_eq_loop(cons(cons(nth(1, a), nth(1, b)), cons(cons(nth(2, a), nth(2, b)), rem)), subst)
            } else if (head(a) == "tp") {
                if (nth(1, a) == nth(1, b)) {
                    xa_gtyp_inv_eq_loop(rem, subst)
                } else {
                    None
                }
            } else if (head(a) == "eff") {
                if al_truthy(&(xa_gtyp_eff_eq_p(a, b))) {
                    xa_gtyp_inv_eq_loop(rem, subst)
                } else {
                    None
                }
            } else if (head(a) == "fn") {
                if ((xa_list_len(nth(1, a)) == xa_list_len(nth(1, b))) &&
                    al_truthy(&(xa_gtyp_eff_eq_p(xa_gtyp_fn_eff(a), xa_gtyp_fn_eff(b))))) {
                    xa_gtyp_inv_eq_loop(xa_gtyp_push_pairs(nth(1, a), nth(1, b), cons(cons(nth(2, a), nth(2, b)), rem)), subst)
                } else {
                    None
                }
            } else if (head(a) == "values") {
                if (xa_list_len(nth(1, a)) == xa_list_len(nth(1, b))) {
                    xa_gtyp_inv_eq_loop(xa_gtyp_push_pairs(nth(1, a), nth(1, b), rem), subst)
                } else {
                    None
                }
            } else if (head(a) == "vn") {
                if ((nth(1, a) == nth(1, b)) &&
                    (xa_vecn_deref_len(nth(3, a), subst) == xa_vecn_deref_len(nth(3, b), subst))) {
                    xa_gtyp_inv_eq_loop(cons(cons(nth(2, a), nth(2, b)), rem), subst)
                } else {
                    None
                }
            } else if ((head(a) == "g") || (head(a) == "m")) {
                if ((nth(1, a) == nth(1, b)) && (xa_list_len(nth(2, a)) == xa_list_len(nth(2, b)))) {
                    if ((nth(1, a) == "pid") && (!((subst.get(" ?spid_rechk")).is_none()))) {
                        xa_gtyp_inv_eq_loop(xa_gtyp_push_pairs(nth(2, a), nth(2, b), cons(cons(sym("xa-spid-restore"), true), rem)), xa_avl_put(" ?spid_rechk", None, subst))
                    } else {
                        xa_gtyp_inv_eq_loop(xa_gtyp_push_pairs(nth(2, a), nth(2, b), rem), subst)
                    }
                } else {
                    None
                }
            } else if ((head(a) == "h") &&
                (nth(1, a) == nth(1, b)) &&
                pairp(xa_nth_safe(2, a)) &&
                pairp(xa_nth_safe(2, b)) &&
                (xa_list_len(nth(2, a)) == xa_list_len(nth(2, b)))) {
                xa_gtyp_inv_eq_loop(xa_gtyp_push_pairs(nth(2, a), nth(2, b), rem), subst)
            } else if (a == b) {
                xa_gtyp_inv_eq_loop(rem, subst)
            } else {
                None
            }
        }
    }
}

/// True when `tps` declares at least one effect parameter (a `"!e"` entry).
pub fn xa_gtyp_has_effparam_p(tps: Val) -> Val {
    if pairp(tps).is_none() {
        None
    } else if (stringp(head(tps)) && (head(tps).len() > 1) && (al_at(head(tps), 0) == 33)) {
        true
    } else {
        xa_gtyp_has_effparam_p(tail(tps))
    }
}

/// `(name tps raw-field-types)` for every user nominal in `st0` declaring an effect parameter, an ADT's
/// variant field types flattened, forming the input of the variance fixpoint.
pub fn xa_gtyp_effvar_decls(keys: Val, st0: Val, acc: Val) -> Val {
    if keys.is_none() {
        acc
    } else {
        let k = head(keys);
        if (stringp(k) && (k.len() > 10) && al_truthy(&(string_eq_at(k, 0, " ?typmeta:")))) {
            let tm = st0.get(k);
            xa_gtyp_effvar_decls(tail(keys), st0, if al_truthy(&(xa_gtyp_has_effparam_p(nth(1, tm)))) {
                cons(
                    vec![
                        (&k[10..k.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                        nth(1, tm),
                        if al_truthy(&(xa_nth_safe(3, tm))) {
                            xa_data_vars_raw_types(nth(2, tm), None)
                        } else {
                            nth(2, tm)
                        }
                    ],
                    acc
                )
            } else {
                acc
            })
        } else {
            xa_gtyp_effvar_decls(tail(keys), st0, acc)
        }
    }
}

/// Flips the polarity of a stored function's parameter position; an invariant position stays invariant.
pub fn xa_gtyp_ev_flip(pol: Val) -> Val {
    if al_eq(pol, sym("pos")) {
        sym("neg")
    } else if al_eq(pol, sym("neg")) {
        sym("pos")
    } else {
        sym("inv")
    }
}

/// Pushes every member of `xs` onto the variance walk stack at polarity `pol`.
pub fn xa_gtyp_ev_push(xs: Val, pol: Val, rem: Val) -> Val {
    if pairp(xs).is_none() {
        rem
    } else {
        xa_gtyp_ev_push(tail(xs), pol, cons(cons(head(xs), pol), rem))
    }
}

/// Pushes a nominal application's type arguments at the polarity its own variance entry allows: a covariant
/// effect slot keeps `pol`, every other slot is invariant.
pub fn xa_gtyp_ev_push_nom(args: Val, flags: Val, pol: Val, rem: Val) -> Val {
    if pairp(args).is_none() {
        rem
    } else {
        xa_gtyp_ev_push_nom(tail(args), (if pairp(flags) { tail(flags) } else { None }), pol, cons(
            cons(head(args), (if (pairp(flags) && al_truthy(&(head(flags)))) { pol } else { sym("inv") })),
            rem
        ))
    }
}

/// Explicit-stack walk of one declaration's raw field types collecting, into AVL set `bad`, every effect
/// parameter occurring at a non-covariant position.
pub fn xa_gtyp_ev_scan(stk: Val, tbl: Val, bad: Val, n: Val) -> Val {
    if stk.is_none() {
        bad
    } else {
        let _c = xa_gtyp_size_chk(n, (4 * xa_gtyp_size_lim()));
        let it = head(stk);
        let x = head(it);
        let pol = tail(it);
        let rem = tail(stk);
        let n1 = (n + 1);
        if symbolp(x) {
            let sy = (if x.is_none() { "" } else { string_downcase(x.to_string()) });
            xa_gtyp_ev_scan(rem, tbl, if ((sy.len() > 1) && (al_at(sy, 0) == 33) && (al_eq(pol, sym("pos"))).is_none()) {
                xa_sb_put(sy, true, bad)
            } else {
                bad
            }, n1)
        } else if (pairp(x).is_none() || xa_proper_list_p(x).is_none()) {
            xa_gtyp_ev_scan(rem, tbl, bad, n1)
        } else if al_truthy(&(xa_eff_list_targ_p(x))) {
            xa_gtyp_ev_scan(xa_gtyp_ev_push(x, pol, rem), tbl, bad, n1)
        } else if symbolp(head(x)).is_none() {
            xa_gtyp_ev_scan(xa_gtyp_ev_push(x, sym("inv"), rem), tbl, bad, n1)
        } else {
            let hs = string_downcase(head(x).to_string());
            let hit = xa_avl_get(string_downcase(head(x).to_string()), tbl);
            if (hs == "fn") {
                let ps = xa_nth_safe(1, x);
                xa_gtyp_ev_scan(xa_gtyp_ev_push(tail(tail(x)), pol, if al_truthy(&(xa_proper_list_p(ps))) {
                    xa_gtyp_ev_push(ps, xa_gtyp_ev_flip(pol), rem)
                } else {
                    rem
                }), tbl, bad, n1)
            } else if al_truthy(&(xa_str_in(hs, "list", "vec", "pvec", "pair", "tuple", "?", "or", "values", "future"))) {
                xa_gtyp_ev_scan(xa_gtyp_ev_push(tail(x), pol, rem), tbl, bad, n1)
            } else if (hs == "map") {
                xa_gtyp_ev_scan(xa_gtyp_ev_push(tail(tail(x)), pol, xa_gtyp_ev_push(vec![xa_nth_safe(1, x)], sym("inv"), rem)), tbl, bad, n1)
            } else if (!hit.is_none()) {
                xa_gtyp_ev_scan(xa_gtyp_ev_push_nom(tail(x), tail(hit), pol, rem), tbl, bad, n1)
            } else {
                xa_gtyp_ev_scan(xa_gtyp_ev_push(tail(x), sym("inv"), rem), tbl, bad, n1)
            }
        }
    }
}

/// Variance flags for one declaration: an effect parameter is covariant (`t`) unless `bad` holds its name,
/// and every value type parameter stays invariant (`nil`).
pub fn xa_gtyp_ev_flags(tps: Val, bad: Val, acc: Val) -> Val {
    if pairp(tps).is_none() {
        reverse(acc)
    } else {
        xa_gtyp_ev_flags(tail(tps), bad, cons(
            (
                stringp(head(tps)) &&
                (
                    (head(tps).len() > 1) &&
                    ((al_at(head(tps), 0) == 33) && (xa_sb_has_p(string_downcase(head(tps)), bad)).is_none())
                )
            ),
            acc
        ))
    }
}

/// One fixpoint pass rescanning every declaration under the current table; returns `(changed . tbl)`.
pub fn xa_gtyp_ev_pass(decls: Val, tbl: Val, changed: Val) -> Val {
    if decls.is_none() {
        cons(changed, tbl)
    } else {
        let d = head(decls);
        let nm = nth(0, d);
        let nf = xa_gtyp_ev_flags(nth(1, d), xa_gtyp_ev_scan(xa_gtyp_ev_push(nth(2, d), sym("pos"), None), tbl, None, 0), None);
        let old = xa_avl_get(nm, tbl);
        if (tail(old) == nf) {
            xa_gtyp_ev_pass(tail(decls), tbl, changed)
        } else {
            xa_gtyp_ev_pass(tail(decls), xa_avl_put(nm, nf, tbl), true)
        }
    }
}

/// Greatest fixpoint of the variance table: each changing pass demotes at least one covariant effect parameter, so `rounds`
/// (one per declared effect parameter, plus the confirming pass) suffices; an exhausted budget fails closed with an empty, all-invariant table.
pub fn xa_gtyp_ev_fix(decls: Val, tbl: Val, rounds: Val) -> Val {
    if (rounds <= 0) {
        None
    } else {
        let r = xa_gtyp_ev_pass(decls, tbl, None);
        if al_truthy(&(head(r))) {
            xa_gtyp_ev_fix(decls, tail(r), al_wrap((rounds - 1)))
        } else {
            tail(r)
        }
    }
}

/// Seeds every declaration's effect parameters as covariant before the fixpoint demotes them.
pub fn xa_gtyp_ev_seed(decls: Val, tbl: Val) -> Val {
    if decls.is_none() {
        tbl
    } else {
        xa_gtyp_ev_seed(tail(decls), xa_avl_put(nth(0, head(decls)), xa_gtyp_ev_flags(nth(1, head(decls)), None, None), tbl))
    }
}

/// Effect-parameter variance table for every user nominal in `st0`, keyed by the lowercase declaration name
/// and holding one flag per declared type parameter (`t` marks a covariant effect parameter).
pub fn xa_gtyp_effvar_tbl(keys: Val, st0: Val) -> Val {
    if st0.is_none() {
        None
    } else {
        let decls = xa_gtyp_effvar_decls(keys, st0, None);
        if decls.is_none() {
            None
        } else {
            xa_gtyp_ev_fix(decls, xa_gtyp_ev_seed(decls, None), (xa_gtyp_ev_nparams(decls, 0) + 1))
        }
    }
}

/// True when type-argument position `idx` of user nominal `nm` is an effect parameter proven covariant, so a
/// narrower effect set may flow into it and two branches may union there.
pub fn xa_gtyp_eff_cov_at_p(nm: Val, idx: Val, subst: Val) -> Val {
    let tbl = xa_sb_get_val(" ?effcov", subst);
    if tbl.is_none() {
        None
    } else {
        let hit = xa_avl_get(nm, tbl);
        ((!hit.is_none()) && (!((xa_nth_safe(idx, tail(hit))).is_none())))
    }
}

/// Replaces each covariant effect argument of nominal `name` with the union of both branches' effects, so the
/// element-wise branch join widens `(Route !pure)` and `(Route !io)` to `(Route !io)`; every other position
/// keeps the value from `xs`.
pub fn xa_gtyp_join_ev_args(name: Val, xs: Val, ys: Val, idx: Val, subst: Val, acc: Val) -> Val {
    if (xs.is_none() || ys.is_none()) {
        reverse(acc)
    } else {
        let da = xa_gtyp_deref(head(xs), subst);
        let db = xa_gtyp_deref(head(ys), subst);
        xa_gtyp_join_ev_args(name, tail(xs), tail(ys), (idx + 1), subst, cons(
            if (al_truthy(&(xa_gtyp_eff_cov_at_p(name, idx, subst))) &&
                    pairp(da) &&
                    (head(da) == "eff") &&
                    pairp(db) &&
                    (head(db) == "eff")) {
                xa_gtyp_join_eff(da, db)
            } else {
                head(xs)
            },
            acc
        ))
    }
}

/// Variance of a container's type arguments: `strict` structural equality for `(pid M)` message protocols,
/// `cov` for immutable `list`/`vec`/`pvec` elements, and the closed-union guard for every other container.
pub fn xa_gtyp_inv_mode(name: Val) -> Val {
    if al_truthy(&(xa_gtrec_name_p(name))) {
        sym("cov")
    } else if (name == "pid") {
        sym("strict")
    } else if ((name == "list") || (name == "vec") || (name == "pvec")) {
        sym("cov")
    } else {
        sym("inv")
    }
}

/// Variance mode of one type-argument position: `pid` `'strict`, immutable `list`/`vec`/`pvec` and a `map` value
/// `'cov`, every other builtin `'inv` (read like `'strict` by `xa-gtyp-claim-any-args-bad-p`), a user generic its
/// `" ?tvar"` variance.
pub fn xa_gtyp_inv_mode_at(name: Val, mode: Val, idx: Val, subst: Val) -> Val {
    if al_truthy(&(xa_gtrec_name_p(name))) {
        sym("cov")
    } else if (name == "pid") {
        sym("strict")
    } else if al_truthy(&(xa_str_in(name, "list", "vec", "pvec"))) {
        sym("cov")
    } else if (name == "map") {
        if (idx == 1) {
            sym("cov")
        } else {
            sym("inv")
        }
    } else if al_truthy(&(xa_str_in(name, "pair", "tuple", "future"))) {
        sym("inv")
    } else {
        let tvtbl = (if subst.is_none() { None } else { xa_sb_get_val(" ?tvar", subst) });
        if tvtbl.is_none() {
            mode
        } else {
            let vs = xa_sb_get_val(name, tvtbl);
            if vs.is_none() {
                mode
            } else {
                let v = xa_nth_safe(idx, vs);
                if al_eq(v, sym("inv")) {
                    sym("strict")
                } else if al_eq(v, sym("contra")) {
                    sym("contra")
                } else if al_eq(v, sym("cov")) {
                    sym("cov")
                } else if al_eq(v, sym("none")) {
                    sym("inv")
                } else {
                    sym("strict")
                }
            }
        }
    }
}

/// Applies the variance `mode` to one container or nominal type-argument position.
pub fn xa_gtyp_inv_arg_mode_ok_p(mode: Val, a: Val, b: Val, subst: Val) -> Val {
    if al_eq(mode, sym("strict")) {
        xa_gtyp_inv_eq_loop(vec![cons(a, b)], subst)
    } else if al_eq(mode, sym("contra")) {
        xa_gtyp_cov_arg_ok_p(b, a, subst)
    } else if al_eq(mode, sym("cov")) {
        xa_gtyp_cov_arg_ok_p(a, b, subst)
    } else {
        xa_gtyp_inv_arg_ok_p(a, b, subst)
    }
}

/// Applies the container or nominal's per-position variance across two parallel type-argument lists.
pub fn xa_gtyp_inv_args_ok_p(name: Val, mode: Val, as_: Val, bs: Val, subst: Val, idx: Val) -> Val {
    if (as_.is_none() || bs.is_none()) {
        true
    } else if al_truthy(&(xa_gtyp_inv_arg_mode_ok_p(xa_gtyp_inv_mode_at(name, mode, idx, subst), head(as_), head(bs), if ((name == "pid") && (!((subst.get(" ?spid_rechk")).is_none()))) {
        xa_avl_put(" ?spid_rechk", None, subst)
    } else {
        subst
    }))) {
        xa_gtyp_inv_args_ok_p(name, mode, tail(as_), tail(bs), subst, (idx + 1))
    } else {
        None
    }
}

/// Tail-recursively pushes unification pairs for two matching `("g"/"m" name args)` applications honoring
/// per-position variance: `'cov`/`'inv` push `(a . b)`, `'contra` pushes `(b . a)`, and `'strict` pushes
/// both `(a . b)` and `(b . a)` so invariant positions also reject effect-claiming casts to `any`. Nominal
/// `("eff" ...)` arguments keep `(a . b)` because `xa-gtyp-unify-loop-n` already enforces exact effect equality
/// while allowing generated struct constructors (`(Sink any)` -> `(Sink !e)`) to typecheck.
pub fn xa_gtyp_push_g_args(name: Val, mode: Val, as_: Val, bs: Val, subst: Val, idx: Val, rem: Val) -> Val {
    if (as_.is_none() || bs.is_none()) {
        rem
    } else {
        let m = xa_gtyp_inv_mode_at(name, mode, idx, subst);
        let a = head(as_);
        let b = head(bs);
        let ad = xa_gtyp_deref(a, subst);
        let bd = xa_gtyp_deref(b, subst);
        let effp = ((pairp(ad) && (head(ad) == "eff")) || (pairp(bd) && (head(bd) == "eff")));
        let rem1 = (if al_truthy(&(effp)) { if al_truthy(&(xa_gtyp_eff_cov_at_p(name, idx, subst))) {
            cons(cons(sym("xa-gtyp-eff-cov"), cons(a, b)), rem)
        } else {
            cons(cons(a, b), rem)
        } } else { (if al_eq(m, sym("strict")) { cons(cons(a, b), cons(cons(b, a), rem)) } else { (if al_eq(m, sym("contra")) { cons(cons(b, a), rem) } else { cons(cons(a, b), rem) }) }) });
        xa_gtyp_push_g_args(name, mode, tail(as_), tail(bs), subst, (idx + 1), rem1)
    }
}

/// True when any position of `name` requires a post-unification variance re-check (`'strict` always, because
/// `xa-gtyp-inv-eq-loop` skips nested open variables; `'inv`/`'contra` when either top-level argument is open).
pub fn xa_gtyp_needs_recheck_p(name: Val, mode: Val, as_: Val, bs: Val, subst: Val, idx: Val) -> Val {
    if (as_.is_none() || bs.is_none()) {
        None
    } else {
        let m = xa_gtyp_inv_mode_at(name, mode, idx, subst);
        if al_eq(m, sym("strict")) {
            true
        } else if ((al_eq(m, sym("inv")) || al_eq(m, sym("contra"))) &&
            (al_truthy(&(xa_gtyp_open_uv_p(xa_gtyp_deref(head(as_), subst)))) ||
                al_truthy(&(xa_gtyp_open_uv_p(xa_gtyp_deref(head(bs), subst)))))) {
            true
        } else {
            xa_gtyp_needs_recheck_p(name, mode, tail(as_), tail(bs), subst, (idx + 1))
        }
    }
}

/// Queues a re-check of an invariant or contravariant container/nominal's arguments under the live substitution,
/// below the argument pairs so it runs after them.
pub fn xa_gtyp_inv_recheck_push(name: Val, mode: Val, as_: Val, bs: Val, subst: Val, rem: Val) -> Val {
    if al_truthy(&(xa_gtyp_needs_recheck_p(name, mode, as_, bs, subst, 0))) {
        cons(cons(sym("xa-gtyp-inv-recheck"), vec![name, mode, as_, bs]), rem)
    } else {
        rem
    }
}

/// Tests whether any type in `ts` dereferences to an unbound unification variable.
pub fn xa_gtyp_any_open_uv_p(ts: Val, subst: Val) -> Val {
    if ts.is_none() {
        None
    } else if al_truthy(&(xa_gtyp_open_uv_p(xa_gtyp_deref(head(ts), subst)))) {
        true
    } else {
        xa_gtyp_any_open_uv_p(tail(ts), subst)
    }
}

/// True when any invariant (`'strict`) or contravariant (`'contra`) argument position of two same-head generic
/// applications disagrees structurally (or pairs gradual `any` with an effect-claiming type), excluding nominal
/// `("eff" ...)` arguments so `xa-gtyp-join-eval` keeps raising the direct invariant-effect error on them.
pub fn xa_gtyp_args_split_p(name: Val, mode: Val, as_: Val, bs: Val, subst: Val, idx: Val) -> Val {
    if (as_.is_none() || bs.is_none()) {
        None
    } else {
        let m = xa_gtyp_inv_mode_at(name, mode, idx, subst);
        let a = xa_gtyp_deref(head(as_), subst);
        let b = xa_gtyp_deref(head(bs), subst);
        let effp = (pairp(a) && ((head(a) == "eff") && (pairp(b) && (head(b) == "eff"))));
        if ((al_eq(m, sym("strict")) || al_eq(m, sym("contra"))) &&
            effp.is_none() &&
            ((xa_gtyp_inv_eq_loop(vec![cons(a, b)], subst)).is_none() ||
                al_truthy(&(xa_gtyp_any_claim_pair_bad_p(vec![cons(a, b)], subst, 0))))) {
            true
        } else {
            xa_gtyp_args_split_p(name, mode, tail(as_), tail(bs), subst, (idx + 1))
        }
    }
}

/// True when a join meets two same-head `(pid M)` or invariant/contravariant user generic values whose
/// invariant/contravariant arguments differ. An element-wise join would widen a protocol or sink input, so
/// branch and container joins keep both as the closed union `(or d1 d2)` instead.
pub fn xa_gtyp_pid_split_p(d1: Val, d2: Val, subst: Val) -> Val {
    if pairp(d1) {
        if pairp(d2) {
            if (head(d1) == "g") {
                if (head(d2) == "g") {
                    if (nth(1, d1) == nth(1, d2)) {
                        if (xa_list_len(nth(2, d1)) == xa_list_len(nth(2, d2))) {
                            xa_gtyp_args_split_p(nth(1, d1), xa_gtyp_inv_mode(nth(1, d1)), nth(2, d1), nth(2, d2), subst, 0)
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

/// Unifies two generic type terms (`t1` actual against `t2` expected) against `(subst . next-uid)` and returns `(ok . updated-dyn)`;
/// an unknown actual fails only against a positively claiming expected type, an unknown expected type only against a negatively claiming actual, and an unknown actual binds the open expected variables to `any`.
pub fn xa_gtyp_unify_one(t1: Val, t2: Val, dyn_: Val) -> Val {
    let p1 = al_or(xa_gtyp_ja_p(t1), || xa_gtyp_ea_p(t1));
    let a1 = (if t1.is_none() { true } else { p1 });
    let a2 = (if t2.is_none() { true } else { al_or(xa_gtyp_ja_p(t2), || xa_gtyp_ea_p(t2)) });
    let d2 = (if al_truthy(&(p1)) { xa_gtyp_deref_raw(t2, head(dyn_)) } else { None });
    if (al_truthy(&(p1)) && al_truthy(&(xa_gtyp_open_uv_p(d2)))) {
        cons(true, cons(xa_avl_put(xa_gtyp_uv_key(nth(1, d2)), t1, head(dyn_)), tail(dyn_)))
    } else if (al_truthy(&(a1)) &&
        al_truthy(&(xa_gtyp_eff_cast_bad_p(t2, xa_gtyp_absorb_unk_deep(t2, head(dyn_)))))) {
        cons(None, dyn_)
    } else if al_truthy(&(a1)) {
        cons(true, cons(xa_gtyp_absorb_unk_deep(t2, head(dyn_)), tail(dyn_)))
    } else if al_truthy(&(xa_gtrec_map_boundary_p(t1, t2, head(dyn_)))) {
        cons(true, cons(xa_gtyp_absorb_unk_deep(t2, head(dyn_)), tail(dyn_)))
    } else if (al_truthy(&(a2)) && al_truthy(&(xa_gtyp_eff_claim_neg_p(t1, head(dyn_))))) {
        cons(None, dyn_)
    } else if (al_truthy(&(a2)) || (t1 == "__err__") || (t2 == "__err__") || (stringp(t1) && (t1 == t2))) {
        cons(true, dyn_)
    } else {
        let res = xa_gtyp_unify_loop(vec![cons(t1, t2)], head(dyn_));
        cons(head(res), cons(tail(res), tail(dyn_)))
    }
}

/// Directionally checks that actual type `ta` satisfies expected type `tk`: scalar/safe-struct refined rigid parameters
/// upcast to `rk`, polymorphic container refinements (`pair`/`vec`/`map`/`pvec`/`future`) unify through an opaque
/// rigid-element structural view (preventing `any` erasure and concrete element forging), and `"fn"` matches only bare
/// `"fn"`, never unifying in reverse or letting a concrete value forge `a`. A container or callable refinement whose
/// instance owes a negative effect obligation (a generic re-check marks it) meets neither: a bare `fn`, a bare container
/// or one of `any` elements would drop the obligation.
pub fn xa_gtyp_compat_one(ta: Val, tk: Val, dyn_: Val) -> Val {
    let subst = head(dyn_);
    let da = xa_gtyp_deref(ta, subst);
    let dk = xa_gtyp_deref(tk, subst);
    let dk0 = (if (pairp(dk) && (head(dk) == "?")) { xa_gtyp_deref(nth(1, dk), subst) } else { dk });
    let rk = xa_gtyp_tp_ref_kind(da);
    if ((!rk.is_none()) &&
        (!dk0.is_none()) &&
        (!(pairp(dk) && (head(dk) == "uv"))) &&
        (!(pairp(dk0) && (head(dk0) == "tp"))) &&
        (xa_gtyp_eff_cast_bad_p(dk, subst)).is_none() &&
        (xa_gtyp_type_has_typed_pid_p(dk, subst)).is_none()) {
        let ur = xa_gtyp_unify_one(ta, tk, dyn_);
        if al_truthy(&(head(ur))) {
            ur
        } else if al_truthy(&(xa_gtyp_tp_scalar_ref_p(rk))) {
            xa_gtyp_unify_one(rk, dk, dyn_)
        } else if al_truthy(&(xa_gtyp_eff_claim_neg_p(da, subst))) {
            cons(None, dyn_)
        } else if (rk == "fn") {
            if (dk0 == "fn") {
                cons(true, dyn_)
            } else {
                cons(None, dyn_)
            }
        } else if al_truthy(&(xa_gtyp_tp_poly_ref_p(rk))) {
            let vw = xa_gtyp_tp_poly_view(da, dk0, xa_gtyp_subst_strict_p(subst));
            if vw.is_none() {
                cons(None, dyn_)
            } else {
                xa_gtyp_unify_one(vw, dk, dyn_)
            }
        } else {
            cons(None, dyn_)
        }
    } else {
        xa_gtyp_unify_one(ta, tk, dyn_)
    }
}

/// Explicit-stack test whether the bottom type `"__err__"` occurs anywhere in the type term `t0` as written (bound
/// unification variables are not followed), visiting at most 4x `xa-gtyp-size-lim` cons cells (past that, `t`).
pub fn xa_gtyp_lit_bot_p(t0: Val) -> Val {
    xa_gtyp_lit_bot_loop(vec![t0], 0)
}

/// Worker of `xa-gtyp-lit-bot-p` walking every cons cell of the pending terms `stk`.
pub fn xa_gtyp_lit_bot_loop(stk: Val, n: Val) -> Val {
    if stk.is_none() {
        None
    } else if (n > (4 * xa_gtyp_size_lim())) {
        true
    } else if pairp(head(stk)) {
        xa_gtyp_lit_bot_loop(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), (n + 1))
    } else if (head(stk) == "__err__") {
        true
    } else {
        xa_gtyp_lit_bot_loop(tail(stk), (n + 1))
    }
}

/// Explicit-stack test whether the bottom type `"__err__"` occurs anywhere in the type term `t0`, also inside the
/// bindings `subst` gives its unification variables (bounded like `xa-gtyp-lit-bot-p`).
pub fn xa_gtyp_has_bot_p(t0: Val, subst: Val) -> Val {
    xa_gtyp_has_bot_loop(vec![t0], subst, 0, None)
}

/// Worker of `xa-gtyp-has-bot-p`; a bound `("uv" id)` cell also queues the binding it dereferences to, once per variable
/// (`seen`), so a binding shared through an exponential DAG of variables is walked a single time.
pub fn xa_gtyp_has_bot_loop(stk: Val, subst: Val, n: Val, seen: Val) -> Val {
    if stk.is_none() {
        None
    } else if (n > (4 * xa_gtyp_size_lim())) {
        true
    } else if pairp(head(stk)) {
        let x = head(stk);
        let s1 = cons(head(x), cons(tail(x), tail(stk)));
        let uvp = ((head(x) == "uv") && pairp(tail(x)));
        let key = (if al_truthy(&(uvp)) { xa_gtyp_uv_key(nth(1, x)) } else { None });
        if (al_truthy(&(uvp)) && (!((xa_sb_has_p(key, seen)).is_none()))) {
            xa_gtyp_has_bot_loop(tail(stk), subst, (n + 1), seen)
        } else if al_truthy(&(uvp)) {
            let d = xa_gtyp_deref(x, subst);
            xa_gtyp_has_bot_loop((if (pairp(d) && (head(d) == "uv")) { tail(stk) } else { cons(d, tail(stk)) }), subst, (n + 1), xa_avl_put(key, true, seen))
        } else {
            xa_gtyp_has_bot_loop(s1, subst, (n + 1), seen)
        }
    } else if (head(stk) == "__err__") {
        true
    } else {
        xa_gtyp_has_bot_loop(tail(stk), subst, (n + 1), seen)
    }
}

/// Bottom-filling retention for a check that accepted actual `a` into the expected or accumulated type `e`. The unifier
/// lets a bottom slot (`"__err__"`: a phantom `None` payload, a provably empty list) accept any value, so a check that
/// keeps `e` keeps it with each bottom slot replaced by `a`'s matching slot; otherwise `car`, `Some-v` and friends
/// would read a concrete (say `!io`-carrying) value back as bottom, which every type accepts. Slots `a` does not line
/// up with become gradual `any`, and function parameters keep `e`'s (contravariant) types.
pub fn xa_gtyp_bot_fill(a: Val, e: Val, subst: Val) -> Val {
    xa_gtyp_bot_fill_ev(a, e, subst, None, 0, None)
}

/// Constraint form of `xa-gtyp-bot-fill` for a value of type `e` (a bound variable's binding) that flowed into `a`: each
/// bottom slot takes `a`'s matching slot, so later values for the variable must also fit it, while slots `a` leaves
/// unknown or unaligned stay bottom, as `a` constrains nothing there.
pub fn xa_gtyp_bot_narrow(a: Val, e: Val, subst: Val) -> Val {
    xa_gtyp_bot_fill_ev(a, e, subst, None, 0, true)
}

/// Worker of `xa-gtyp-bot-fill` / `xa-gtyp-bot-narrow` (`cm`) over the continuation stack `kstk`, counting visited nodes
/// in `n`.
pub fn xa_gtyp_bot_fill_ev(a: Val, e: Val, subst: Val, kstk: Val, n: Val, cm: Val) -> Val {
    let n1 = (n + 1);
    let _c = xa_gtyp_size_chk(n1, (4 * xa_gtyp_size_lim()));
    let de = xa_gtyp_deref(e, subst);
    let d0 = xa_gtyp_deref(a, subst);
    let da = (if (d0 == "__het__") { None } else { d0 });
    if (de == "__err__") {
        xa_gtyp_bot_fill_cont((if (al_truthy(&(cm)) && da.is_none()) { "__err__" } else { da }), subst, kstk, n1, cm)
    } else if ((!pairp(de)) || (xa_gtyp_has_bot_p(de, subst)).is_none()) {
        xa_gtyp_bot_fill_cont(de, subst, kstk, n1, cm)
    } else if ((head(de) == "g") || (head(de) == "m")) {
        let args = nth(2, de);
        let dh = xa_gtyp_bot_fill_same_head(de, da, subst);
        let as_ = xa_gtyp_bot_fill_align(de, dh, subst);
        if (!pairp(args)) {
            xa_gtyp_bot_fill_cont(vec![head(de), nth(1, de), args], subst, kstk, n1, cm)
        } else if (al_truthy(&(cm)) && as_.is_none() && (!da.is_none())) {
            xa_gtyp_bot_fill_cont((if pairp(dh) { dh } else { da }), subst, kstk, n1, cm)
        } else {
            xa_gtyp_bot_fill_ev(head(as_), head(args), subst, cons(
                vec![
                    0,
                    head(de),
                    nth(1, de),
                    None,
                    tail(as_),
                    tail(args),
                    xa_nth_safe(3, de),
                    xa_gtyp_bot_fill_alits(de, dh)
                ],
                kstk
            ), n1, cm)
        }
    } else if (head(de) == "?") {
        xa_gtyp_bot_fill_ev((if (pairp(da) && (head(da) == "?")) { nth(1, da) } else { (if (da == "nil") { "__err__" } else { da }) }), nth(1, de), subst, cons(vec![1, xa_nth_safe(2, de)], kstk), n1, cm)
    } else if (head(de) == "fn") {
        xa_gtyp_bot_fill_ev(if (pairp(da) && (head(da) == "fn") && (xa_list_len(nth(1, da)) == xa_list_len(nth(1, de)))) {
            nth(2, da)
        } else {
            None
        }, nth(2, de), subst, cons(vec![2, nth(1, de), xa_gtyp_fn_eff(de)], kstk), n1, cm)
    } else if ((head(de) == "values") && pairp(nth(1, de))) {
        let ts = nth(1, de);
        let as_ = if (pairp(da) && (head(da) == "values") && (xa_list_len(nth(1, da)) == xa_list_len(nth(1, de)))) {
            nth(1, da)
        } else {
            None
        };
        xa_gtyp_bot_fill_ev(head(as_), head(ts), subst, cons(vec![3, None, tail(as_), tail(ts), xa_nth_safe(2, de)], kstk), n1, cm)
    } else if al_truthy(&(xa_gtyp_vn_p(de))) {
        xa_gtyp_bot_fill_ev((if (al_truthy(&(xa_gtyp_vn_p(da))) && (nth(1, da) == nth(1, de))) { nth(2, da) } else { (if (pairp(da) && (head(da) == "g") && (nth(1, da) == "vec") && (xa_list_len(nth(2, da)) == 1)) { head(nth(2, da)) } else { None }) }), nth(2, de), subst, cons(vec![4, nth(1, de), nth(3, de), xa_nth_safe(4, de)], kstk), n1, cm)
    } else if ((head(de) == "h") && pairp(xa_nth_safe(2, de))) {
        let ls = nth(2, de);
        let as_ = xa_gtyp_bot_fill_hlits(de, da);
        if pairp(as_) {
            xa_gtyp_bot_fill_ev(head(as_), head(ls), subst, cons(vec![5, nth(1, de), None, tail(as_), tail(ls), xa_gtyp_het_obl(de)], kstk), n1, cm)
        } else if (al_truthy(&(cm)) && (!da.is_none())) {
            xa_gtyp_bot_fill_cont(da, subst, kstk, n1, cm)
        } else {
            xa_gtyp_bot_fill_cont(if al_truthy(&(cm)) {
                de
            } else {
                xa_gtyp_mk_h(nth(1, de), None, xa_gtyp_het_own_obl(de, subst))
            }, subst, kstk, n1, cm)
        }
    } else if (al_truthy(&(cm)) && (!da.is_none())) {
        xa_gtyp_bot_fill_cont(da, subst, kstk, n1, cm)
    } else {
        xa_gtyp_bot_fill_cont((if al_truthy(&(cm)) { de } else { None }), subst, kstk, n1, cm)
    }
}

/// Continuation step of `xa-gtyp-bot-fill-ev` rebuilding `"g"`/`"m"` (arguments, then vector literal slots, which are
/// dropped when they hold bottom and `a` has no matching slots, unless `cm`), `"?"`, `"fn"`, `"values"`, `"vn"` and `"h"`
/// terms.
pub fn xa_gtyp_bot_fill_cont(val: Val, subst: Val, kstk: Val, n: Val, cm: Val) -> Val {
    if kstk.is_none() {
        val
    } else {
        let fr = head(kstk);
        let rem = tail(kstk);
        let kind = head(fr);
        if (kind == 0) {
            let ndone = cons(val, nth(3, fr));
            let as_ = nth(4, fr);
            let es = nth(5, fr);
            let lits = nth(6, fr);
            let alits = nth(7, fr);
            if pairp(es) {
                xa_gtyp_bot_fill_ev(head(as_), head(es), subst, cons(vec![0, nth(1, fr), nth(2, fr), ndone, tail(as_), tail(es), lits, alits], rem), n, cm)
            } else if lits.is_none() {
                xa_gtyp_bot_fill_cont(vec![nth(1, fr), nth(2, fr), reverse(ndone)], subst, rem, n, cm)
            } else if ((!pairp(lits)) || (xa_gtyp_has_bot_p(lits, subst)).is_none()) {
                xa_gtyp_bot_fill_cont(vec![nth(1, fr), nth(2, fr), reverse(ndone), lits], subst, rem, n, cm)
            } else if pairp(alits) {
                xa_gtyp_bot_fill_ev(head(alits), head(lits), subst, cons(vec![6, nth(1, fr), nth(2, fr), reverse(ndone), None, tail(alits), tail(lits)], rem), n, cm)
            } else if al_truthy(&(cm)) {
                xa_gtyp_bot_fill_cont(vec![nth(1, fr), nth(2, fr), reverse(ndone), lits], subst, rem, n, cm)
            } else {
                xa_gtyp_bot_fill_cont(vec![nth(1, fr), nth(2, fr), reverse(ndone)], subst, rem, n, cm)
            }
        } else if (kind == 1) {
            xa_gtyp_bot_fill_cont(xa_gtyp_mk_opt_k(val, nth(1, fr)), subst, rem, n, cm)
        } else if (kind == 2) {
            xa_gtyp_bot_fill_cont(xa_gtyp_mk_fn(nth(1, fr), val, nth(2, fr)), subst, rem, n, cm)
        } else if (kind == 3) {
            let ndone = cons(val, nth(1, fr));
            let as_ = nth(2, fr);
            let es = nth(3, fr);
            let expl = nth(4, fr);
            if pairp(es) {
                xa_gtyp_bot_fill_ev(head(as_), head(es), subst, cons(vec![3, ndone, tail(as_), tail(es), expl], rem), n, cm)
            } else {
                xa_gtyp_bot_fill_cont(if al_truthy(&(expl)) {
                    vec!["values", reverse(ndone), true]
                } else {
                    vec!["values", reverse(ndone)]
                }, subst, rem, n, cm)
            }
        } else if (kind == 4) {
            xa_gtyp_bot_fill_cont(xa_gtyp_mk_vn_k(nth(1, fr), val, nth(2, fr), nth(3, fr)), subst, rem, n, cm)
        } else if (kind == 5) {
            let ndone = cons(val, nth(2, fr));
            let as_ = nth(3, fr);
            let es = nth(4, fr);
            if pairp(es) {
                xa_gtyp_bot_fill_ev(head(as_), head(es), subst, cons(vec![5, nth(1, fr), ndone, tail(as_), tail(es), nth(5, fr)], rem), n, cm)
            } else {
                xa_gtyp_bot_fill_cont(xa_gtyp_mk_h(nth(1, fr), reverse(ndone), nth(5, fr)), subst, rem, n, cm)
            }
        } else {
            let ndone = cons(val, nth(4, fr));
            let as_ = nth(5, fr);
            let es = nth(6, fr);
            if pairp(es) {
                xa_gtyp_bot_fill_ev(head(as_), head(es), subst, cons(vec![6, nth(1, fr), nth(2, fr), nth(3, fr), ndone, tail(as_), tail(es)], rem), n, cm)
            } else {
                xa_gtyp_bot_fill_cont(vec![nth(1, fr), nth(2, fr), nth(3, fr), reverse(ndone)], subst, rem, n, cm)
            }
        }
    }
}

/// Slot types of actual `da` lined up with the type arguments of the `"g"`/`"m"` term `de` for `xa-gtyp-bot-fill`: the
/// same constructor's arguments, the head of a one-cell `(pair A nil)` for a list element, a list's element and the
/// list itself for a pair, or a vector literal's slots for a tuple; nil (every slot unknown) otherwise.
pub fn xa_gtyp_bot_fill_align(de: Val, da: Val, subst: Val) -> Val {
    let args = nth(2, de);
    let nm = nth(1, de);
    if (!pairp(da)) {
        None
    } else if (((head(da) == "g") || (head(da) == "m")) &&
        (nth(1, da) == nm) &&
        (xa_list_len(nth(2, da)) == xa_list_len(args))) {
        nth(2, da)
    } else if ((nm == "list") &&
        (xa_list_len(args) == 1) &&
        (head(da) == "g") &&
        (nth(1, da) == "pair") &&
        (xa_list_len(nth(2, da)) == 2) &&
        (xa_gtyp_deref(nth(1, nth(2, da)), subst) == "nil")) {
        vec![nth(0, nth(2, da))]
    } else if ((nm == "pair") &&
        (xa_list_len(args) == 2) &&
        (head(da) == "g") &&
        (nth(1, da) == "list") &&
        (xa_list_len(nth(2, da)) == 1)) {
        vec![head(nth(2, da)), da]
    } else if ((nm == "tuple") &&
        (head(da) == "g") &&
        (nth(1, da) == "vec") &&
        pairp(xa_nth_safe(3, da)) &&
        (xa_list_len(nth(3, da)) == xa_list_len(args))) {
        nth(3, da)
    } else if ((nm == "tuple") &&
        (head(da) == "h") &&
        (nth(1, da) == "vec") &&
        pairp(xa_nth_safe(2, da)) &&
        (xa_list_len(nth(2, da)) == xa_list_len(args))) {
        nth(2, da)
    } else {
        None
    }
}

/// The part of the other side `da` that lines up with the `"g"`/`"m"` term `de` in `xa-gtyp-bot-fill-ev`: the payload of a
/// nullable `(? T)`, the only closed-union member with `de`'s constructor and name (nil when none or several), or `da`.
pub fn xa_gtyp_bot_fill_same_head(de: Val, da: Val, subst: Val) -> Val {
    if (pairp(da) && (head(da) == "?")) {
        xa_gtyp_bot_fill_same_head(de, xa_gtyp_deref(nth(1, da), subst), subst)
    } else if al_truthy(&(xa_gtyp_or_p(da))) {
        xa_gtyp_bot_fill_or_member(de, nth(1, da), subst, None)
    } else {
        da
    }
}

/// The only member of the closed union `ms` sharing the constructor and name of the `"g"`/`"m"` term `de` (the one met so
/// far is `found`), else nil.
pub fn xa_gtyp_bot_fill_or_member(de: Val, ms: Val, subst: Val, found: Val) -> Val {
    if ms.is_none() {
        found
    } else {
        let m = xa_gtyp_deref(head(ms), subst);
        if (!(pairp(m) && ((head(m) == "g") || (head(m) == "m")) && (nth(1, m) == nth(1, de)))) {
            xa_gtyp_bot_fill_or_member(de, tail(ms), subst, found)
        } else if found.is_none() {
            xa_gtyp_bot_fill_or_member(de, tail(ms), subst, m)
        } else {
            None
        }
    }
}

/// Literal slot types of actual `da` lined up with the literal slot list of the `"g"`/`"m"` vector term `de`, else nil.
pub fn xa_gtyp_bot_fill_alits(de: Val, da: Val) -> Val {
    let ls = xa_nth_safe(3, de);
    if ((!pairp(ls)) || (!pairp(da))) {
        None
    } else if (((head(da) == "g") || (head(da) == "m")) &&
        pairp(xa_nth_safe(3, da)) &&
        (xa_list_len(nth(3, da)) == xa_list_len(ls))) {
        nth(3, da)
    } else if ((head(da) == "h") &&
        (nth(1, da) == nth(1, de)) &&
        pairp(xa_nth_safe(2, da)) &&
        (xa_list_len(nth(2, da)) == xa_list_len(ls))) {
        nth(2, da)
    } else {
        None
    }
}

/// Slot types of actual `da` lined up with the recorded slots of the heterogeneous vector term `de`, else nil (a
/// heterogeneous list records a set of distinct element types, which has no slots to line up).
pub fn xa_gtyp_bot_fill_hlits(de: Val, da: Val) -> Val {
    let ls = nth(2, de);
    if ((!(nth(1, de) == "vec")) || (!pairp(da))) {
        None
    } else if ((head(da) == "h") &&
        (nth(1, da) == "vec") &&
        pairp(xa_nth_safe(2, da)) &&
        (xa_list_len(nth(2, da)) == xa_list_len(ls))) {
        nth(2, da)
    } else if (((head(da) == "g") || (head(da) == "m")) &&
        (nth(1, da) == "vec") &&
        pairp(xa_nth_safe(3, da)) &&
        (xa_list_len(nth(3, da)) == xa_list_len(ls))) {
        nth(3, da)
    } else if ((head(da) == "g") && (nth(1, da) == "tuple") && (xa_list_len(nth(2, da)) == xa_list_len(ls))) {
        nth(2, da)
    } else {
        None
    }
}

/// The expected type a container update checks its value `ta` against: the element, slot, key or value type `tk` with
/// its bottom slots filled from `ta` (`xa-gtyp-bot-keep`, `any` for an unknown value), since the update keeps that
/// filled type; `tk` itself when it holds no bottom.
pub fn xa_gtyp_bot_exp(ta: Val, tk: Val, subst: Val) -> Val {
    if al_truthy(&(xa_gtyp_has_bot_p(tk, subst))) {
        xa_gtyp_bot_keep(ta, tk, subst)
    } else {
        tk
    }
}

/// The type a check keeps after accepting actual `ta` into the expected or accumulated type `tk`: `tk` resolved, with
/// its bottom slots filled from `ta` (`xa-gtyp-bot-fill`) when it has any.
pub fn xa_gtyp_bot_keep(ta: Val, tk: Val, subst: Val) -> Val {
    let rk = xa_gtyp_resolve_eval(tk, subst, None);
    if al_truthy(&(xa_gtyp_lit_bot_p(rk))) {
        xa_gtyp_resolve_eval(xa_gtyp_bot_fill(ta, rk, subst), subst, None)
    } else {
        rk
    }
}

/// Tuple slot types after `vec-set`/`put` stores a value of type `tval` at slot `ridx` (at every slot when `ridx` is
/// nil, a non-constant index): each such slot keeps its type with bottom slots filled from `tval` (`xa-gtyp-bot-keep`).
pub fn xa_gtyp_bot_keep_slots(ts: Val, tval: Val, ridx: Val, i: Val, subst: Val, acc: Val) -> Val {
    if ts.is_none() {
        reverse(acc)
    } else {
        xa_gtyp_bot_keep_slots(tail(ts), tval, ridx, (i + 1), subst, cons(
            if (ridx.is_none() || (i == ridx)) {
                xa_gtyp_bot_keep(tval, head(ts), subst)
            } else {
                head(ts)
            },
            acc
        ))
    }
}

/// The last unification variable on the binding chain from the bound variable term `tp`: the one bound to a term that
/// is not itself a bound variable, whose binding every alias on the chain shares.
pub fn xa_gtyp_uv_chain_end(tp: Val, subst: Val) -> Val {
    let v = subst.get(xa_gtyp_uv_key(nth(1, tp)));
    if (pairp(v) &&
        (head(v) == "uv") &&
        pairp(tail(v)) &&
        (!((subst.get(xa_gtyp_uv_key(nth(1, v)))).is_none()))) {
        xa_gtyp_uv_chain_end(v, subst)
    } else {
        tp
    }
}

/// True when the raw ACTUAL term `r` of a unifier pair is a bound, non-rigid unification variable whose binding `tb`
/// holds bottom (`xa-gtyp-has-bot-p`) and its values flow into a known receiver `to` (neither `any`, bottom,
/// `"__het__"` nor an open variable): the variable is then narrowed to the receiver's slot types once the pair unifies
/// (`xa-gtyp-bot-rebind-push`), so a later value cannot refill a slot a receiver already constrained.
pub fn xa_gtyp_bot_rebind_p(r: Val, to: Val, tb: Val, subst: Val) -> Val {
    if pairp(r) {
        if (head(r) == "uv") {
            if pairp(tail(r)) {
                if (!((subst.get(xa_gtyp_uv_key(nth(1, r)))).is_none())) {
                    if (xa_gtyp_rigid_raw_p(r, subst)).is_none() {
                        if (!to.is_none()) {
                            if (!(to == "__err__")) {
                                if (!(to == "__het__")) {
                                    if (!(pairp(to) && (head(to) == "uv"))) {
                                        (if (!(pairp(tb) && (head(tb) == "uv"))) { xa_gtyp_has_bot_p(tb, subst) } else { None })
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

/// Queues the `'xa-gtyp-bot-rebind` marker below a pair (it runs once the pair unified) narrowing the actual-side
/// variable of `(car pr)` to the receiver `t2` (`xa-gtyp-bot-narrow`), so `(app (None) pf (Some r))` of
/// `(def (app A) ((x A) (f (fn (A) i64)) (y A)) ...)` cannot hand an `!io` router to a `pf` typed for `!pure` ones.
pub fn xa_gtyp_bot_rebind_push(pr: Val, t1: Val, t2: Val, subst: Val, rem: Val) -> Val {
    cons(
        cons(
            sym("xa-gtyp-bot-rebind"),
            vec![sym("bot"), nth(1, xa_gtyp_uv_chain_end(head(pr), subst)), t2, t1, true]
        ),
        rem
    )
}

/// True when `h` is a heterogeneous vector literal type recording its per-slot types, which a tuple check reads as
/// exact slot claims (so an h-vec may only take in vectors whose slots satisfy them).
pub fn xa_gtyp_het_vec_slots_p(h: Val) -> Val {
    (pairp(h) && ((head(h) == "h") && ((nth(1, h) == "vec") && pairp(xa_nth_safe(2, h)))))
}

/// Joins two optional function effect annotations (`nil` if either is unconstrained, else bitwise union of caps and union of evars).
pub fn xa_gtyp_join_eff(e1: Val, e2: Val) -> Val {
    if (e1.is_none() || e2.is_none()) {
        None
    } else {
        vec!["eff", (nth(1, e1) | nth(1, e2)), xa_fncap_union_caps(nth(2, e1), nth(2, e2))]
    }
}

/// Joins `"nil"` with a dereferenced type `t0`: preserves `nil`/`bool`/`list`/`(? T)`, widens 1-element
/// `("g" "pair" (A "nil"))` to `(list A)`, and produces `(? T)` under `--strict-types` or gradual `any` otherwise.
pub fn xa_gtyp_join_nil_with(t0: Val, strict_p: Val) -> Val {
    if ((t0 == "nil") || (t0 == "bool") || (t0 == "list")) {
        t0
    } else if (pairp(t0) && (head(t0) == "?")) {
        t0
    } else if (pairp(t0) && ((head(t0) == "g") || (head(t0) == "h")) && (nth(1, t0) == "list")) {
        t0
    } else if (pairp(t0) && (head(t0) == "g") && (nth(1, t0) == "pair") && (nth(1, nth(2, t0)) == "nil")) {
        vec!["g", "list", vec![nth(0, nth(2, t0))]]
    } else if al_truthy(&(strict_p)) {
        xa_gtyp_mk_opt(t0)
    } else {
        None
    }
}

/// Reports whether parameter type `ta` is a definite subtype of `tb`, so a contravariant parameter meet can keep the
/// stricter side: a non-empty `(pair A (list A))` under `(list A)`, bare `pair` under `list`, and `T` under `(? T)`.
pub fn xa_gtyp_param_sub_p(ta: Val, tb: Val, subst: Val) -> Val {
    let da = xa_gtyp_deref(ta, subst);
    let db = xa_gtyp_deref(tb, subst);
    if (da.is_none() || db.is_none()) {
        None
    } else if (pairp(db) && (head(db) == "?")) {
        (xa_gtyp_resolve_eval(da, subst, None) == xa_gtyp_resolve_eval(nth(1, db), subst, None))
    } else if (pairp(da) &&
        (head(da) == "g") &&
        (nth(1, da) == "pair") &&
        (xa_list_len(nth(2, da)) == 2) &&
        pairp(db) &&
        (head(db) == "g") &&
        (nth(1, db) == "list") &&
        (xa_list_len(nth(2, db)) == 1)) {
        (
            (xa_gtyp_resolve_eval(nth(0, nth(2, da)), subst, None) == xa_gtyp_resolve_eval(head(nth(2, db)), subst, None)) &&
            (xa_gtyp_resolve_eval(nth(1, nth(2, da)), subst, None) == xa_gtyp_resolve_eval(db, subst, None))
        )
    } else if ((da == "pair") && (db == "list")) {
        true
    } else {
        None
    }
}

/// Contravariant meet of a `(list E)` parameter with a non-empty `(pair A B)` one, in either order, as `(type . dyn)`:
/// the pair side when it fits the list side (its head into `E` and its tail into `(list E)`, `xa-gtyp-unify-one`),
/// so every argument it admits suits both functions; nil for other shapes or when it does not fit, leaving the
/// general unification of `xa-gtyp-meet-param-list`. Keeping the pair side unchecked would let
/// `(if c f1 f2)` of `f1 ((xs (list (Router !pure))))` and `f2 ((p (pair (Router !io) (list (Router !io)))))` take an
/// `!io` router for `f1`, or a `(pair str (list str))` for a `(list i64)`.
pub fn xa_gtyp_meet_list_pair(da: Val, db: Val, dyn_: Val) -> Val {
    if al_truthy(&(xa_gtyp_list_pair_shapes_p(da, db))) {
        xa_gtyp_meet_pair_fit(db, da, dyn_)
    } else if al_truthy(&(xa_gtyp_list_pair_shapes_p(db, da))) {
        xa_gtyp_meet_pair_fit(da, db, dyn_)
    } else {
        None
    }
}

/// True when `dl` is a `("g" "list" (E))` term and `dp` a `("g" "pair" (A B))` term.
pub fn xa_gtyp_list_pair_shapes_p(dl: Val, dp: Val) -> Val {
    (
        pairp(dl) &&
        (
            (head(dl) == "g") &&
            (
                (nth(1, dl) == "list") &&
                (
                    (xa_list_len(nth(2, dl)) == 1) &&
                    (pairp(dp) && ((head(dp) == "g") && ((nth(1, dp) == "pair") && (xa_list_len(nth(2, dp)) == 2))))
                )
            )
        )
    )
}

/// `(dp . dyn)`, `dp` resolved, when the pair parameter type `dp` unifies into the list parameter type `dl`, else nil.
pub fn xa_gtyp_meet_pair_fit(dp: Val, dl: Val, dyn_: Val) -> Val {
    let ur = xa_gtyp_unify_one(dp, dl, dyn_);
    if al_truthy(&(head(ur))) {
        cons(xa_gtyp_resolve_eval(dp, head(tail(ur)), None), tail(ur))
    } else {
        None
    }
}

/// Computes the contravariant parameter meet of two function parameter lists for branch joins, returning `(params . dyn)` or `nil` when incompatible.
pub fn xa_gtyp_meet_param_list(p1: Val, p2: Val, dyn_: Val, acc: Val) -> Val {
    if p1.is_none() {
        cons(reverse(acc), dyn_)
    } else {
        let subst = head(dyn_);
        let da = xa_gtyp_deref(head(p1), subst);
        let db = xa_gtyp_deref(head(p2), subst);
        let lp = xa_gtyp_meet_list_pair(da, db, dyn_);
        if (da == db) {
            xa_gtyp_meet_param_list(tail(p1), tail(p2), dyn_, cons(da, acc))
        } else if da.is_none() {
            xa_gtyp_meet_param_list(tail(p1), tail(p2), dyn_, cons(db, acc))
        } else if db.is_none() {
            xa_gtyp_meet_param_list(tail(p1), tail(p2), dyn_, cons(da, acc))
        } else if al_truthy(&(xa_gtyp_param_sub_p(da, db, subst))) {
            xa_gtyp_meet_param_list(tail(p1), tail(p2), dyn_, cons(da, acc))
        } else if al_truthy(&(xa_gtyp_param_sub_p(db, da, subst))) {
            xa_gtyp_meet_param_list(tail(p1), tail(p2), dyn_, cons(db, acc))
        } else if (stringp(da) &&
            pairp(db) &&
            ((head(db) == "g") || (head(db) == "m")) &&
            al_truthy(&(xa_gtyp_gradual_compat_p(db, da)))) {
            xa_gtyp_meet_param_list(tail(p1), tail(p2), dyn_, cons(db, acc))
        } else if (stringp(db) &&
            pairp(da) &&
            ((head(da) == "g") || (head(da) == "m")) &&
            al_truthy(&(xa_gtyp_gradual_compat_p(da, db)))) {
            xa_gtyp_meet_param_list(tail(p1), tail(p2), dyn_, cons(da, acc))
        } else if (!lp.is_none()) {
            xa_gtyp_meet_param_list(tail(p1), tail(p2), tail(lp), cons(head(lp), acc))
        } else {
            let u1 = xa_gtyp_unify_one(da, db, dyn_);
            if al_truthy(&(head(u1))) {
                let dyn1 = tail(u1);
                xa_gtyp_meet_param_list(tail(p1), tail(p2), dyn1, cons(xa_gtyp_resolve_eval(da, head(dyn1), None), acc))
            } else {
                let u2 = xa_gtyp_unify_one(db, da, dyn_);
                if al_truthy(&(head(u2))) {
                    let dyn1 = tail(u2);
                    xa_gtyp_meet_param_list(tail(p1), tail(p2), dyn1, cons(xa_gtyp_resolve_eval(db, head(dyn1), None), acc))
                } else {
                    None
                }
            }
        }
    }
}

/// Unindexed widening of a length-indexed vector term, used when a branch join cannot keep the length.
pub fn xa_gtyp_vn_wide(d: Val) -> Val {
    if (nth(1, d) == "vec") {
        vec!["g", "vec", vec![nth(2, d)]]
    } else {
        nth(1, d)
    }
}

/// Joins a length-indexed vector with another type. The join never invents an element type: equal kind,
/// element and length keep the index; a differing length keeps the element and drops the index; a differing
/// element drops to the bare vector kind (which claims nothing about elements) or to gradual `any`.
pub fn xa_gtyp_join_vn(d1: Val, d2: Val, subst: Val) -> Val {
    if (al_truthy(&(xa_gtyp_vn_p(d1))) && al_truthy(&(xa_gtyp_vn_p(d2)))) {
        if (nth(1, d1) == nth(1, d2)).is_none() {
            None
        } else if (nth(2, d1) == nth(2, d2)).is_none() {
            if (nth(1, d1) == "vec") {
                None
            } else {
                nth(1, d1)
            }
        } else if ((!((xa_vecn_deref_len(nth(3, d1), subst)).is_none())) &&
            (xa_vecn_deref_len(nth(3, d1), subst) == xa_vecn_deref_len(nth(3, d2), subst))) {
            xa_gtyp_mk_vn_k(
                nth(1, d1),
                nth(2, d1),
                xa_vecn_deref_len(nth(3, d1), subst),
                al_or(xa_nth_safe(4, d1), || xa_nth_safe(4, d2))
            )
        } else {
            xa_gtyp_vn_wide(d1)
        }
    } else if al_truthy(&(xa_gtyp_vn_p(d1))) {
        xa_gtyp_join_vn_one(d1, d2, subst)
    } else {
        xa_gtyp_join_vn_one(d2, d1, subst)
    }
}

/// Element term of a non-indexed vector partner (`(vec T)`), or the marker `'none` when the partner claims
/// nothing about its elements, so a join can tell "unknown element" from "different element".
pub fn xa_gtyp_join_vn_other_elem(dother: Val) -> Val {
    if (pairp(dother) &&
        (head(dother) == "g") &&
        (nth(1, dother) == "vec") &&
        (xa_list_len(nth(2, dother)) == 1)) {
        head(nth(2, dother))
    } else {
        sym("none")
    }
}

/// Joins a length-indexed vector `dv` with a non-indexed partner. A bare polymorphic `"vec"` claims nothing about its
/// elements, so joining it with `(vec T N)` always drops to bare `"vec"` (never inventing `T` for the unknown elements).
/// A bare packed kind (`i64-vec`, `f64-vec`, ...) already guarantees its element type, so its gradual join keeps `dv`'s
/// length as an INFERRED index (static index rejection stays off, runtime guard stays on). A `(vec T)` partner with the
/// same element keeps that element and drops only the length; anything else falls back to `"vec"` or `nil`.
pub fn xa_gtyp_join_vn_one(dv: Val, dother: Val, subst: Val) -> Val {
    let oe = xa_gtyp_join_vn_other_elem(dother);
    if ((dother == nth(1, dv)) && (dother == "vec")) {
        "vec"
    } else if (dother == nth(1, dv)) {
        xa_gtyp_mk_vn_k(nth(1, dv), nth(2, dv), nth(3, dv), sym("inf"))
    } else if ((nth(1, dv) == "vec") && (!(al_eq(oe, sym("none")))) && (oe == nth(2, dv))) {
        dother
    } else if ((nth(1, dv) == "vec") && pairp(dother) && (head(dother) == "g") && (nth(1, dother) == "vec")) {
        "vec"
    } else if ((nth(1, dv) == "vec") && pairp(dother) && (head(dother) == "h") && (nth(1, dother) == "vec")) {
        "vec"
    } else {
        None
    }
}

/// Drops the length index from a vector term, leaving the unindexed shape the sequence builtins match on,
/// so a term whose length was merely INFERRED (`(i64-vec-from-list (list 1 2))`) is still accepted wherever
/// its unindexed kind is; non-indexed terms pass through untouched.
pub fn xa_gtyp_vn_unindex(t0: Val) -> Val {
    if al_truthy(&(xa_gtyp_vn_p(t0))) {
        xa_gtyp_vn_wide(t0)
    } else {
        t0
    }
}

