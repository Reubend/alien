// [Alien pure view (rust) | 88 fns, 0 structs | 0 effectful]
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

/// Apply one script step `(round rule a b)` to ref through its checked applier, returning the new ref or 'fail. A step
/// of a later round first discards the cached analysis, so every round re-proves on a fresh post-fixpoint.
pub fn xa_be_leaf_ub_step(ref_: Val, step: Val) -> Val {
    let rnd = nth(0, step);
    let rule = nth(1, step);
    let a = nth(2, step);
    let b = nth(3, step);
    let ref0 = if (rnd > ref_.get("round")) {
        xa_be_leaf_rw_dirty(map_put(ref_, "round", rnd))
    } else {
        ref_
    };
    if (rnd < ref_.get("round")) {
        sym("fail")
    } else if al_eq(rule, sym("r0")) {
        xa_be_leaf_rw_r0(ref0, a)
    } else if al_eq(rule, sym("r1")) {
        xa_be_leaf_rw_r1(ref0, a)
    } else if al_eq(rule, sym("r2")) {
        xa_be_leaf_rw_r2(ref0, a)
    } else if al_eq(rule, sym("r2z")) {
        xa_be_leaf_rw_r2z(ref0, a)
    } else if al_eq(rule, sym("r3")) {
        xa_be_leaf_rw_r3(ref0, a)
    } else if al_eq(rule, sym("r3w")) {
        xa_be_leaf_rw_r3w(ref0, a)
    } else if al_eq(rule, sym("r5")) {
        xa_be_leaf_rw_r5(ref0, a)
    } else if al_eq(rule, sym("r5u")) {
        xa_be_leaf_rw_r5u(ref0, a)
    } else if al_eq(rule, sym("r5f")) {
        xa_be_leaf_rw_r5f(ref0)
    } else if al_eq(rule, sym("r6")) {
        xa_be_leaf_rw_r6(ref0, a)
    } else if al_eq(rule, sym("r6final")) {
        xa_be_leaf_rw_r6_final(ref0)
    } else if al_eq(rule, sym("r7")) {
        xa_be_leaf_rw_r7(ref0, a)
    } else if al_eq(rule, sym("r7b")) {
        xa_be_leaf_rw_r7b(ref0)
    } else if al_eq(rule, sym("r8")) {
        xa_be_leaf_rw_r8(ref0, a)
    } else if al_eq(rule, sym("r9")) {
        xa_be_leaf_rw_r9(ref0, a)
    } else if al_eq(rule, sym("r10")) {
        xa_be_leaf_rw_r10(ref0, a)
    } else if al_eq(rule, sym("r10p")) {
        xa_be_leaf_rw_r10p(ref0, a, b)
    } else if al_eq(rule, sym("r11u")) {
        xa_be_leaf_rw_r11_u64(ref0, a)
    } else if al_eq(rule, sym("r11b")) {
        xa_be_leaf_rw_r11_bool(ref0, a)
    } else if al_eq(rule, sym("r11bj")) {
        xa_be_leaf_rw_r11_bool_joint(ref0)
    } else if al_eq(rule, sym("r11f")) {
        xa_be_leaf_rw_r11_f64(ref0)
    } else {
        sym("fail")
    }
}

/// Search state `(ref script-rev applied-p)`: try step; on success record it.
pub fn xa_be_leaf_ub_try(s: Val, step: Val) -> Val {
    let r = xa_be_leaf_ub_step(nth(0, s), step);
    if al_eq(r, sym("fail")) {
        s
    } else {
        vec![r, cons(step, nth(1, s)), true]
    }
}

/// Try `(rnd rule x)` for every x of xs.
pub fn xa_be_leaf_ub_try_each(s: Val, rnd: Val, rule: Val, xs: Val) -> Val {
    if xs.is_none() {
        s
    } else {
        xa_be_leaf_ub_try_each(xa_be_leaf_ub_try(s, vec![rnd, rule, head(xs)]), rnd, rule, tail(xs))
    }
}

/// Blocks of ref carrying `cold` with at least two incoming references (Step 3b candidates).
pub fn xa_be_leaf_ub_shared_cold(ref_: Val, ns: Val) -> Val {
    xa_be_leaf_ub_shared_cold_acc(ref_, ns, None)
}

pub fn xa_be_leaf_ub_shared_cold_acc(ref_: Val, ns: Val, acc: Val) -> Val {
    if ns.is_none() {
        reverse(acc)
    } else if (al_truthy(&(xa_be_leaf_rw_cold_p(xa_be_leaf_rw_blk(ref_, head(ns))))) &&
        (xa_list_len(xa_be_leaf_rw_refs_to(ref_, head(ns))) >= 2)) {
        xa_be_leaf_ub_shared_cold_acc(ref_, tail(ns), cons(head(ns), acc))
    } else {
        xa_be_leaf_ub_shared_cold_acc(ref_, tail(ns), acc)
    }
}

/// Names of blocks of ref ending in `br` / `ret`, and of cold-or-trap blocks.
pub fn xa_be_leaf_ub_blks_by_top(ref_: Val, ns: Val, top: Val) -> Val {
    xa_be_leaf_ub_blks_by_top_acc(ref_, ns, top, None)
}

pub fn xa_be_leaf_ub_blks_by_top_acc(ref_: Val, ns: Val, top: Val, acc: Val) -> Val {
    if ns.is_none() {
        reverse(acc)
    } else if (xa_be_leaf_rw_top(xa_be_leaf_rw_blk(ref_, head(ns))) == top) {
        xa_be_leaf_ub_blks_by_top_acc(ref_, tail(ns), top, cons(head(ns), acc))
    } else {
        xa_be_leaf_ub_blks_by_top_acc(ref_, tail(ns), top, acc)
    }
}

pub fn xa_be_leaf_ub_bail_cands(ref_: Val, ns: Val) -> Val {
    xa_be_leaf_ub_bail_cands_acc(ref_, ns, None)
}

pub fn xa_be_leaf_ub_bail_cands_acc(ref_: Val, ns: Val, acc: Val) -> Val {
    if ns.is_none() {
        reverse(acc)
    } else if al_truthy(&({
        let b = xa_be_leaf_rw_blk(ref_, head(ns));
        if (!al_truthy(&(xa_be_leaf_rw_bail_term_p(xa_be_leaf_rb_term(b))))) {
            al_or(xa_be_leaf_rw_cold_p(b), || (xa_be_leaf_rw_top(b) == "trap"))
        } else {
            None
        }
    })) {
        xa_be_leaf_ub_bail_cands_acc(ref_, tail(ns), cons(head(ns), acc))
    } else {
        xa_be_leaf_ub_bail_cands_acc(ref_, tail(ns), acc)
    }
}

/// Destinations of every `val` select (R7 candidates) and every division (R9 candidates).
pub fn xa_be_leaf_ub_insts_where(ref_: Val, ns: Val, ops: Val, ty: Val, acc: Val) -> Val {
    if ns.is_none() {
        reverse(acc)
    } else {
        xa_be_leaf_ub_insts_where(ref_, tail(ns), ops, ty, xa_be_leaf_ub_iw(xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(ref_, head(ns))), ops, ty, acc))
    }
}

pub fn xa_be_leaf_ub_iw(is: Val, ops: Val, ty: Val, acc: Val) -> Val {
    if is.is_none() {
        acc
    } else if (al_truthy(&(member(xa_be_leaf_rw_op(head(is)), ops))) &&
        (ty.is_none() || (xa_be_leaf_rw_dty(head(is)) == ty))) {
        xa_be_leaf_ub_iw(tail(is), ops, ty, cons(xa_be_leaf_rw_d0(head(is)), acc))
    } else {
        xa_be_leaf_ub_iw(tail(is), ops, ty, acc)
    }
}

/// Unused parameters `(blk . j)` of non-entry blocks (R10 all-edge prune candidates), highest index first.
pub fn xa_be_leaf_ub_dead_params(ref_: Val, ns: Val, acc: Val) -> Val {
    if ns.is_none() {
        acc
    } else {
        xa_be_leaf_ub_dead_params(ref_, tail(ns), xa_be_leaf_ub_dp(ref_, head(ns), xa_be_leaf_rb_params(xa_be_leaf_rw_blk(ref_, head(ns))), 0, acc))
    }
}

pub fn xa_be_leaf_ub_dp(ref_: Val, bn: Val, ps: Val, j: Val, acc: Val) -> Val {
    if ps.is_none() {
        acc
    } else if (xa_be_leaf_rw_nuses(ref_, head(head(ps))) == 0) {
        xa_be_leaf_ub_dp(ref_, bn, tail(ps), al_wrap((j + 1)), cons(cons(bn, j), acc))
    } else {
        xa_be_leaf_ub_dp(ref_, bn, tail(ps), al_wrap((j + 1)), acc)
    }
}

pub fn xa_be_leaf_ub_try_dps(s: Val, rnd: Val, dps: Val) -> Val {
    if dps.is_none() {
        s
    } else {
        xa_be_leaf_ub_try_dps(xa_be_leaf_ub_try(s, vec![rnd, sym("r10p"), head(head(dps)), tail(head(dps))]), rnd, tail(dps))
    }
}

/// R10 to a fixpoint over every dead pure instruction.
pub fn xa_be_leaf_ub_dce(s: Val, rnd: Val, fuel: Val) -> Val {
    let s1 = xa_be_leaf_ub_try_each(vec![nth(0, s), nth(1, s), None], rnd, sym("r10"), reverse(xa_be_leaf_rw_all_dsts(nth(0, s))));
    if ((!(al_truthy(&(nth(2, s1))))) || (fuel <= 0)) {
        vec![nth(0, s1), nth(1, s1), al_or(nth(2, s), || nth(2, s1))]
    } else {
        xa_be_leaf_ub_dce(vec![nth(0, s1), nth(1, s1), true], rnd, al_wrap((fuel - 1)))
    }
}

/// Phase 0 (Steps 3b, 3a, R11 carriers): split shared cold blocks, try each parameter carrier, the joint `raw-bool`
/// and `raw-f64` batches, the I1 sandbox folds (both `br` and loop-versioning `l.zext`), and box-only R5f.
pub fn xa_be_leaf_ub_phase0(s: Val) -> Val {
    let ref_ = nth(0, s);
    let s1 = xa_be_leaf_ub_try_each(s, 0, sym("r0"), xa_be_leaf_ub_shared_cold(ref_, ref_.get("order")));
    let s2 = xa_be_leaf_ub_carriers(s1, (nth(0, s1)).get("params"));
    let s2b = if pairp(xa_be_leaf_rw_pending_bool(nth(0, s2), (nth(0, s2)).get("params"))) {
        xa_be_leaf_ub_try(s2, vec![0, sym("r11bj")])
    } else {
        s2
    };
    let s3 = if pairp(xa_be_leaf_rw_pending_f64(nth(0, s2b), (nth(0, s2b)).get("params"))) {
        xa_be_leaf_ub_try(s2b, vec![0, sym("r11f")])
    } else {
        s2b
    };
    let s4 = xa_be_leaf_ub_try_each(s3, 0, sym("r2"), xa_be_leaf_ub_blks_by_top(nth(0, s3), (nth(0, s3)).get("order"), "br"));
    let s4z = xa_be_leaf_ub_try_each(s4, 0, sym("r2z"), xa_be_leaf_ub_insts_where(nth(0, s4), (nth(0, s4)).get("order"), vec!["l.zext"], "i64", None));
    xa_be_leaf_ub_try(s4z, vec![0, sym("r5f")])
}

pub fn xa_be_leaf_ub_carriers(s: Val, ps: Val) -> Val {
    if ps.is_none() {
        s
    } else {
        let pn = head(head(ps));
        let tg = ((nth(0, s)).get("tags")).get(pn);
        xa_be_leaf_ub_carriers((if (tg == "val-bool-pending") { xa_be_leaf_ub_try(s, vec![0, sym("r11b"), pn]) } else { (if ((tg == "tagged-60-unsigned") || (tg == "tagged-61-signed")) { xa_be_leaf_ub_try(s, vec![0, sym("r11u"), pn]) } else { s }) }), tail(ps))
    }
}

/// One Step 3e round r: fold proven-constant branches (prune), collapse wide reads and wide writes, return boxes and
/// fixnum-range u64/i64 boxes, booleans (single select and closed networks), fresh f64 boxes, delete dead code, then
/// rewrite every cold/trap block strictly inside PRE to `(trap "leaf_bail")`.
pub fn xa_be_leaf_ub_round(s: Val, r: Val) -> Val {
    let s0 = vec![nth(0, s), nth(1, s), None];
    let s1 = xa_be_leaf_ub_try_each(s0, r, sym("r1"), xa_be_leaf_ub_blks_by_top(nth(0, s0), (nth(0, s0)).get("order"), "br"));
    let s2 = xa_be_leaf_ub_try_each(s1, r, sym("r3"), (nth(0, s1)).get("order"));
    let s2w = xa_be_leaf_ub_try_each(s2, r, sym("r3w"), (nth(0, s2)).get("order"));
    let s3 = xa_be_leaf_ub_try_each(s2w, r, sym("r5"), xa_be_leaf_ub_blks_by_top(nth(0, s2w), (nth(0, s2w)).get("order"), "ret"));
    let s3u = xa_be_leaf_ub_try_each(s3, r, sym("r5u"), xa_be_leaf_ub_insts_where(nth(0, s3), (nth(0, s3)).get("order"), vec!["call.rt"], "val", None));
    let s4 = xa_be_leaf_ub_try_each(s3u, r, sym("r7"), xa_be_leaf_ub_insts_where(nth(0, s3u), (nth(0, s3u)).get("order"), vec!["l.select"], "val", None));
    let s4b = xa_be_leaf_ub_try(s4, vec![r, sym("r7b")]);
    let s5 = xa_be_leaf_ub_try(s4b, vec![r, sym("r5f")]);
    let s6 = xa_be_leaf_ub_dce(s5, r, 64);
    let s7 = xa_be_leaf_ub_try_dps(s6, r, xa_be_leaf_ub_dead_params(nth(0, s6), tail((nth(0, s6)).get("order")), None));
    let s8 = xa_be_leaf_ub_try_each(s7, r, sym("r8"), xa_be_leaf_ub_bail_cands(nth(0, s7), (nth(0, s7)).get("order")));
    s8
}

/// Iterate Step 3e rounds until no block changes (the CFG only shrinks, so at most one round per edge plus slack).
pub fn xa_be_leaf_ub_rounds(s: Val, r: Val, cap: Val) -> Val {
    let s1 = xa_be_leaf_ub_round(s, r);
    if ((!(al_truthy(&(nth(2, s1))))) || (r >= cap)) {
        cons(s1, r)
    } else {
        xa_be_leaf_ub_rounds(s1, al_wrap((r + 1)), cap)
    }
}

/// Step 3d tail and Step 3e division work in the final round f: per-`ret` conversions, the uniform return type,
/// `u32` stripping / witnessed `nz`, and dead-code removal.
pub fn xa_be_leaf_ub_finish(s: Val, f: Val) -> Val {
    let s1 = xa_be_leaf_ub_try_each(vec![nth(0, s), nth(1, s), None], f, sym("r6"), xa_be_leaf_ub_blks_by_top(nth(0, s), (nth(0, s)).get("order"), "ret"));
    let s2 = xa_be_leaf_ub_try(s1, vec![f, sym("r6final")]);
    let s3 = xa_be_leaf_ub_try_each(s2, f, sym("r9"), xa_be_leaf_ub_insts_where(nth(0, s2), (nth(0, s2)).get("order"), vec!["l.sdiv", "l.srem", "l.udiv", "l.urem"], None, None));
    let s4 = xa_be_leaf_ub_dce(s3, f, 64);
    xa_be_leaf_ub_try_dps(s4, f, xa_be_leaf_ub_dead_params(nth(0, s4), tail((nth(0, s4)).get("order")), None))
}

/// Audited AIR-L allowlist of unified leaf clones (Section 3.3): pure scalar ops, scalar FP, `ffi`-capable foreign
/// memory ops, carry/overflow, and division (destination `i64`). Every other opcode fails closed.
pub fn xa_be_leaf_ub_op_ok_p(op: Val) -> Val {
    al_or(
        xa_be_x64_leaf_air_op_ok_p(op),
        || xa_be_x64_leaf_in_p(
            op,
            vec![
                "l.fadd",
                "l.fsub",
                "l.fmul",
                "l.fdiv",
                "l.fsqrt",
                "l.fmin",
                "l.fmax",
                "l.fcmp",
                "l.cvt.f64.i64",
                "l.bitcast",
                "l.i64.to.ptr",
                "l.load",
                "l.loadx",
                "l.store",
                "l.storex",
                "l.memcpy",
                "l.cvt.f64.f32",
                "l.cvt.f32.f64",
                "l.umulh",
                "l.mulh",
                "l.add.c",
                "l.sub.c",
                "l.add.ovf",
                "l.sub.ovf",
                "l.mul.ovf",
                "l.sdiv",
                "l.srem",
                "l.udiv",
                "l.urem"
            ]
        )
    )
}

/// True when operand o names a `ptr-raw` value (produced by `l.i64.to.ptr`).
pub fn xa_be_leaf_ub_ptr_p(ref_: Val, o: Val) -> Val {
    (!((xa_be_leaf_rw_dop(ref_, xa_be_leaf_rw_vname(o), "l.i64.to.ptr")).is_none()))
}

/// Per-instruction obligation: allowlisted op; `h.const` only an in-range fixnum `val`; foreign memory on `ptr-raw`
/// bases with an admitted width; `l.memcpy` length `0 <= k <= 64`; `l.i64.to.ptr` carrying `("cap" "ffi")`; no residual
/// `"u32"` on a division; overflow/division destinations `i64`.
pub fn xa_be_leaf_ub_inst_ok_p(ref_: Val, i: Val) -> Val {
    let op = xa_be_leaf_rw_op(i);
    let a0 = xa_be_leaf_rw_arg(i, 0);
    let as_ = xa_air_inst_args(i);
    if al_truthy(&(xa_be_leaf_ub_op_ok_p(op))) {
        (if (op == "h.const") { if (xa_be_leaf_rw_dty(i) == "val") {
            if pairp(a0) {
                (if al_eq(head(a0), sym("imm-i")) { xa_be_leaf_iv_fix_p(nth(1, a0)) } else { None })
            } else {
                None
            }
        } else {
            None
        } } else { (if ((op == "l.load") || (op == "l.loadx") || (op == "l.store") || (op == "l.storex")) { if pairp(a0) {
            if al_eq(head(a0), sym("imm-type")) {
                if al_truthy(&(member((nth(1, a0)).to_string(), vec!["i8", "i16", "i32", "i64", "f32", "f64"]))) {
                    xa_be_leaf_ub_ptr_p(ref_, xa_be_leaf_rw_arg(i, 1))
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        } } else { (if (op == "l.memcpy") { if (xa_list_len(as_) == 3) {
            if al_truthy(&(xa_be_leaf_ub_ptr_p(ref_, nth(0, as_)))) {
                if al_truthy(&(xa_be_leaf_ub_ptr_p(ref_, nth(1, as_)))) {
                    (
                        pairp(nth(2, as_)) &&
                        (
                            al_eq(head(nth(2, as_)), sym("imm-i")) &&
                            ((nth(1, nth(2, as_)) >= 0) && (nth(1, nth(2, as_)) <= 64))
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
        } } else { (if (op == "l.i64.to.ptr") { {
            let c = xa_air_v_get_attr(xa_air_inst_attrs(i), "cap");
            (if al_truthy(&(c)) { (tail(c).to_string() == "ffi") } else { None })
        } } else { (if al_truthy(&(xa_be_x64_leaf_in_p(op, vec!["l.sdiv", "l.srem", "l.udiv", "l.urem"]))) { ((xa_be_leaf_rw_dty(i) == "i64") && (xa_air_v_get_attr(xa_air_inst_attrs(i), "u32")).is_none()) } else { true }) }) }) }) })
    } else {
        None
    }
}

/// Every instruction of every block satisfies its obligation.
pub fn xa_be_leaf_ub_insts_ok_p(ref_: Val, ns: Val) -> Val {
    if ns.is_none() {
        true
    } else if al_truthy(&(xa_be_leaf_ub_is_ok_p(ref_, xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(ref_, head(ns)))))) {
        xa_be_leaf_ub_insts_ok_p(ref_, tail(ns))
    } else {
        None
    }
}

pub fn xa_be_leaf_ub_is_ok_p(ref_: Val, is: Val) -> Val {
    if is.is_none() {
        true
    } else if al_truthy(&(xa_be_leaf_ub_inst_ok_p(ref_, head(is)))) {
        xa_be_leaf_ub_is_ok_p(ref_, tail(is))
    } else {
        None
    }
}

/// Terminator obligation: `jump`, `br`, `switch`, `ret`, or `(trap "leaf_bail")` with zero extra operands at
/// `touched-effect == false` (Step 3f: no surviving `call.rt`/`tailcall`/other trap anywhere).
pub fn xa_be_leaf_ub_terms_ok_p(ref_: Val, ns: Val, tch: Val) -> Val {
    if ns.is_none() {
        true
    } else if al_truthy(&({
        let b = xa_be_leaf_rw_blk(ref_, head(ns));
        let op = xa_be_leaf_rw_top(b);
        al_or(
            member(op, vec!["jump", "br", "switch", "ret"]),
            || if al_truthy(&(xa_be_leaf_rw_bail_term_p(xa_be_leaf_rb_term(b)))) {
                (!tch.contains_key(head(ns)))
            } else {
                None
            }
        )
    })) {
        xa_be_leaf_ub_terms_ok_p(ref_, tail(ns), tch)
    } else {
        None
    }
}

/// Closed-sort obligation for every `val` value (instruction destinations and block/function parameters): it must be
/// `val-fx` (re-derived `Z` at its definition); any `val` with no sort (nil, BigInt, heap, boxes) declines.
pub fn xa_be_leaf_ub_vals_fx_p(ref_: Val, an: Val, ns: Val) -> Val {
    if ns.is_none() {
        true
    } else if al_truthy(&(xa_be_leaf_ub_blk_vals_fx_p(ref_, an, head(ns)))) {
        xa_be_leaf_ub_vals_fx_p(ref_, an, tail(ns))
    } else {
        None
    }
}

pub fn xa_be_leaf_ub_blk_vals_fx_p(ref_: Val, an: Val, bn: Val) -> Val {
    let b = xa_be_leaf_rw_blk(ref_, bn);
    if al_truthy(&(xa_be_leaf_ub_names_fx_p(an, bn, xa_be_leaf_ub_val_names(xa_be_leaf_rb_params(b), None)))) {
        xa_be_leaf_ub_names_fx_p(an, bn, xa_be_leaf_ub_val_dsts(xa_be_leaf_rb_insts(b), None))
    } else {
        None
    }
}

pub fn xa_be_leaf_ub_val_names(ps: Val, acc: Val) -> Val {
    if ps.is_none() {
        acc
    } else if (xa_air_v_param_type(head(ps)).to_string() == "val") {
        xa_be_leaf_ub_val_names(tail(ps), cons(head(head(ps)), acc))
    } else {
        xa_be_leaf_ub_val_names(tail(ps), acc)
    }
}

pub fn xa_be_leaf_ub_val_dsts(is: Val, acc: Val) -> Val {
    if is.is_none() {
        acc
    } else {
        xa_be_leaf_ub_val_dsts(tail(is), xa_be_leaf_ub_val_names(xa_air_inst_dsts(head(is)), acc))
    }
}

pub fn xa_be_leaf_ub_names_fx_p(an: Val, bn: Val, ns: Val) -> Val {
    if ns.is_none() {
        true
    } else if al_truthy(&(xa_be_leaf_iv_z(xa_be_leaf_rw_av(an, bn, vec![sym("var"), head(ns)])))) {
        xa_be_leaf_ub_names_fx_p(an, bn, tail(ns))
    } else {
        None
    }
}

/// Representation tags are final and agree with the parameter carriers: `val` for `tagged-*`/`raw-i32`/`raw-u32`,
/// `i64` for `raw-u64-mod`/`raw-bool`, `f64` for `raw-f64`.
pub fn xa_be_leaf_ub_tags_ok_p(ref_: Val, ps: Val) -> Val {
    if ps.is_none() {
        true
    } else if al_truthy(&({
        let tg = ref_.get("tags").get(head(head(ps)));
        let ty = xa_air_v_param_type(head(ps)).to_string();
        if al_truthy(&(member(tg, vec!["tagged-61-signed", "tagged-60-unsigned", "tagged-56-ptr", "raw-i32", "raw-u32"]))) {
            (ty == "val")
        } else if al_truthy(&(member(tg, vec!["raw-u64-mod", "raw-bool"]))) {
            (ty == "i64")
        } else if (tg == "raw-f64") {
            (ty == "f64")
        } else {
            None
        }
    })) {
        xa_be_leaf_ub_tags_ok_p(ref_, tail(ps))
    } else {
        None
    }
}

/// True when ref contains a `(trap "leaf_bail")`.
pub fn xa_be_leaf_ub_has_bail_p(ref_: Val, ns: Val) -> Val {
    if ns.is_none() {
        None
    } else if al_truthy(&(xa_be_leaf_rw_bail_term_p(xa_be_leaf_rb_term(xa_be_leaf_rw_blk(ref_, head(ns)))))) {
        true
    } else {
        xa_be_leaf_ub_has_bail_p(ref_, tail(ns))
    }
}

/// True when some instruction of ref is `l.i64.to.ptr`.
pub fn xa_be_leaf_ub_has_i2p_p(ref_: Val) -> Val {
    pairp(xa_be_leaf_ub_insts_where(ref_, ref_.get("order"), vec!["l.i64.to.ptr"], None, None))
}

/// Re-derived final obligations on ref (shared by the unboxer and the validator): the final post-fixpoint exists,
/// tags and carriers agree, every instruction and terminator is admitted (Step 3f), every `val` is `val-fx`, the
/// return type is the uniform type, and `(caps ffi)` covers every `l.i64.to.ptr`.
pub fn xa_be_leaf_ub_final_ok_p(ref_: Val) -> Val {
    let ra = xa_be_leaf_rw_an(ref_);
    let ref1 = head(ra);
    let an = tail(ra);
    let ns = ref1.get("order");
    if (!(al_eq(an, sym("fail")))) {
        if al_truthy(&(xa_be_leaf_ub_tags_ok_p(ref1, ref1.get("params")))) {
            if (ref1.get("rets") == vec![xa_be_leaf_rw_uniform_ret(ref1.get("cret"))]) {
                if al_truthy(&(xa_be_leaf_ub_insts_ok_p(ref1, ns))) {
                    if al_truthy(&(xa_be_leaf_ub_terms_ok_p(ref1, ns, xa_be_leaf_rw_touched(ref1)))) {
                        if al_truthy(&(xa_be_leaf_ub_vals_fx_p(ref1, an, ns))) {
                            if (!al_truthy(&(xa_be_leaf_ub_has_i2p_p(ref1)))) {
                                true
                            } else {
                                xa_air_cap_allowed_p(
                                    xa_air_cap_bit("ffi"),
                                    {
                                        let c = ref1.get("caps");
                                        if c.is_none() {
                                            0
                                        } else {
                                            c
                                        }
                                    }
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

/// Used effect mask of AIR function f (body ops plus the loop `div` bit, as `xa-air-v-check-caps-and-effects`).
pub fn xa_be_leaf_ub_used_eff(f: Val) -> Val {
    let blks = xa_air_fn_blocks(f);
    let res = xa_air_v_caps_eff_blks(
        blks,
        0,
        xa_air_v_nblks(blks),
        None,
        xa_air_fn_caps(f),
        HashMap::new(),
        xa_air_fn_name(f),
        0,
        None
    );
    let cfg = xa_be_leaf_iv_cfg(f);
    let rpo = (if al_eq(cfg, sym("fail")) { None } else { xa_be_leaf_iv_rpo(cfg) });
    let pos = xa_be_leaf_iv_rpo_pos(rpo, 0, HashMap::new());
    let loop_p = (if (!(al_eq(cfg, sym("fail")))) { xa_be_leaf_ub_retreat_p(cfg, rpo, pos) } else { None });
    (head(res) | if (al_truthy(&(loop_p)) && (xa_air_v_has_attr_p(xa_air_fn_attrs(f), "total")).is_none()) {
        64
    } else {
        0
    })
}

pub fn xa_be_leaf_ub_retreat_p(cfg: Val, rpo: Val, pos: Val) -> Val {
    if rpo.is_none() {
        None
    } else if al_truthy(&(xa_be_leaf_ub_retreat_rs(xa_be_leaf_iv_succs(cfg, head(rpo)), head(rpo), pos))) {
        true
    } else {
        xa_be_leaf_ub_retreat_p(cfg, tail(rpo), pos)
    }
}

pub fn xa_be_leaf_ub_retreat_rs(rs: Val, b: Val, pos: Val) -> Val {
    if rs.is_none() {
        None
    } else if (pos.get(nth(1, head(rs))) <= pos.get(b)) {
        true
    } else {
        xa_be_leaf_ub_retreat_rs(tail(rs), b, pos)
    }
}

/// Build the unprivileged clone function from ref: recomputed `used-eff`, caps verbatim, fn-pre attributes, and NO
/// `"no-tc"` / `"noguard"`.
pub fn xa_be_leaf_ub_mk_unpriv(ref_: Val) -> Val {
    let f0 = xa_be_leaf_rw_to_fn(ref_);
    let ue = xa_be_leaf_ub_used_eff(f0);
    xa_air_mk_fn(
        xa_air_fn_name(f0),
        xa_air_fn_params(f0),
        xa_air_fn_rets(f0),
        ue,
        xa_air_fn_caps(f0),
        xa_air_fn_blocks(f0),
        xa_air_fn_valtbl(f0),
        xa_air_fn_valord(f0),
        xa_air_fn_blkidx(f0),
        xa_air_fn_attrs(f0)
    )
}

/// Comparable form of an instruction: destinations, op, operands, attributes (facts and source spans excluded).
pub fn xa_be_leaf_ub_inst_key(i: Val) -> Val {
    vec![xa_air_inst_dsts(i), xa_air_inst_op(i).to_string(), xa_air_inst_args(i), xa_air_inst_attrs(i)]
}

pub fn xa_be_leaf_ub_term_key(tm: Val) -> Val {
    vec![xa_air_term_op(tm).to_string(), xa_air_term_args(tm)]
}

pub fn xa_be_leaf_ub_insts_key(is: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        reverse(acc)
    } else {
        xa_be_leaf_ub_insts_key(is, al_wrap((i + 1)), n, cons(xa_be_leaf_ub_inst_key(xa_air_v_inst_at(is, i)), acc))
    }
}

pub fn xa_be_leaf_ub_blk_key(b: Val) -> Val {
    vec![
        xa_air_blk_name(b),
        xa_air_blk_params(b),
        xa_be_leaf_ub_insts_key(xa_air_blk_insts(b), 0, xa_air_v_ninsts(xa_air_blk_insts(b)), None),
        xa_be_leaf_ub_term_key(xa_air_blk_term(b)),
        xa_air_blk_attrs(b)
    ]
}

pub fn xa_be_leaf_ub_blks_key(bs: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        reverse(acc)
    } else {
        xa_be_leaf_ub_blks_key(bs, al_wrap((i + 1)), n, cons(xa_be_leaf_ub_blk_key(xa_air_v_blk_at(bs, i)), acc))
    }
}

/// Exact equality of two AIR functions in name, parameters, return types, function attributes, `used-eff`, caps, and
/// every block (labels, block parameters, ordered instructions with operands and attributes, terminators).
pub fn xa_be_leaf_ub_fn_equal_p(a: Val, b: Val) -> Val {
    if (xa_air_fn_name(a).to_string() == xa_air_fn_name(b).to_string()) {
        if (xa_air_fn_params(a) == xa_air_fn_params(b)) {
            if (xa_air_fn_rets(a) == xa_air_fn_rets(b)) {
                if (xa_air_fn_attrs(a) == xa_air_fn_attrs(b)) {
                    if (xa_air_fn_effects(a) == xa_air_fn_effects(b)) {
                        if (xa_air_fn_caps(a) == xa_air_fn_caps(b)) {
                            {
                                let ba = xa_air_fn_blocks(a);
                                let bb = xa_air_fn_blocks(b);
                                (
                                    (xa_air_v_nblks(ba) == xa_air_v_nblks(bb)) &&
                                    (xa_be_leaf_ub_blks_key(ba, 0, xa_air_v_nblks(ba), None) == xa_be_leaf_ub_blks_key(bb, 0, xa_air_v_nblks(bb), None))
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

/// Effect trace of a block: in-order `(op . dst)` of its allocation, memory, TC, call, division, and FP instructions.
pub fn xa_be_leaf_ub_effects(is: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        reverse(acc)
    } else {
        let ins = xa_air_v_inst_at(is, i);
        xa_be_leaf_ub_effects(is, al_wrap((i + 1)), n, if al_truthy(&(xa_be_leaf_rw_effect_op_p(xa_be_leaf_rw_op(ins)))) {
            cons(cons(xa_be_leaf_rw_op(ins), xa_be_leaf_rw_d0(ins)), acc)
        } else {
            acc
        })
    }
}

/// Origin of clone block name bn in fn-pre through the replay log: itself, or the shared cold block it was split from
/// (with the copy suffix); nil for a fresh R6 block.
pub fn xa_be_leaf_ub_origin(log: Val, bn: Val) -> Val {
    if log.is_none() {
        cons(bn, "")
    } else if (al_eq(nth(0, head(log)), sym("r0")) &&
        pairp(nth(2, head(log))) &&
        al_truthy(&(member(bn, nth(2, head(log)))))) {
        cons(
            nth(1, head(log)),
            (&bn[(nth(1, head(log))).len()..bn.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        )
    } else if (al_eq(nth(0, head(log)), sym("r0")) &&
        (nth(1, head(log)) == bn) &&
        al_eq(nth(2, head(log)), sym("bail"))) {
        None
    } else if (al_eq(nth(0, head(log)), sym("r6ok")) && (nth(1, head(log)) == bn)) {
        None
    } else {
        xa_be_leaf_ub_origin(tail(log), bn)
    }
}

/// Deleted `(op . dst)` effects of block bn recorded in the log (by any footprint), and whether R8 replaced its body.
pub fn xa_be_leaf_ub_deleted(log: Val, bn: Val, acc: Val) -> Val {
    if log.is_none() {
        acc
    } else if (pairp(head(log)) && (xa_list_len(head(log)) == 4) && (nth(1, head(log)) == bn)) {
        xa_be_leaf_ub_deleted(tail(log), bn, cons(cons(nth(3, head(log)), nth(2, head(log))), acc))
    } else {
        xa_be_leaf_ub_deleted(tail(log), bn, acc)
    }
}

pub fn xa_be_leaf_ub_r8_p(log: Val, bn: Val) -> Val {
    if log.is_none() {
        None
    } else if (al_eq(nth(0, head(log)), sym("r8")) && (nth(1, head(log)) == bn)) {
        true
    } else {
        xa_be_leaf_ub_r8_p(tail(log), bn)
    }
}

/// Remove from effect list es every `(op . dst)` whose dst (suffixed) was deleted; a destination-less effect (a store)
/// consumes one logged `(op . nil)` deletion of the same block, in order (a multiset, never a wildcard).
pub fn xa_be_leaf_ub_minus_dels(es: Val, dels: Val, sfx: Val) -> Val {
    xa_be_leaf_ub_minus_dels_acc(es, dels, sfx, None)
}

pub fn xa_be_leaf_ub_minus_dels_acc(es: Val, dels: Val, sfx: Val, acc: Val) -> Val {
    if es.is_none() {
        reverse(acc)
    } else if (al_truthy(&(tail(head(es)))) &&
        al_truthy(&(member(cons(head(head(es)), concat(tail(head(es)), sfx)), dels)))) {
        xa_be_leaf_ub_minus_dels_acc(tail(es), dels, sfx, acc)
    } else if (tail(head(es)).is_none() && al_truthy(&(member(cons(head(head(es)), None), dels)))) {
        xa_be_leaf_ub_minus_dels_acc(tail(es), xa_be_leaf_rw_list_rm(dels, cons(head(head(es)), None)), sfx, acc)
    } else {
        xa_be_leaf_ub_minus_dels_acc(tail(es), dels, sfx, cons(
            cons(
                head(head(es)),
                (if al_truthy(&(tail(head(es)))) { concat(tail(head(es)), sfx) } else { None })
            ),
            acc
        ))
    }
}

/// Complete, ordered effect accounting (Section 3.4 (b)), checked independently of the appliers: for every surviving
/// clone block, the fn-pre effects of its origin block minus exactly the logged footprint deletions equal the clone
/// block's effects in the same order (an R8 bailout block keeps none); a deleted, duplicated, or reordered effect
/// rejects.
pub fn xa_be_leaf_ub_effects_ok_p(fn_pre: Val, lfn: Val, log: Val) -> Val {
    let pb = xa_be_leaf_ub_blk_index(xa_air_fn_blocks(fn_pre), 0, HashMap::new());
    let lb = xa_air_fn_blocks(lfn);
    xa_be_leaf_ub_effects_blks(pb, lb, 0, xa_air_v_nblks(lb), log)
}

pub fn xa_be_leaf_ub_blk_index(bs: Val, i: Val, m: Val) -> Val {
    if (i >= xa_air_v_nblks(bs)) {
        m
    } else {
        xa_be_leaf_ub_blk_index(bs, al_wrap((i + 1)), map_put(m, xa_air_blk_name(xa_air_v_blk_at(bs, i)), xa_air_v_blk_at(bs, i)))
    }
}

pub fn xa_be_leaf_ub_effects_blks(pb: Val, lb: Val, i: Val, n: Val, log: Val) -> Val {
    if (i >= n) {
        true
    } else {
        let b = xa_air_v_blk_at(lb, i);
        let bn = xa_air_blk_name(b);
        let o = xa_be_leaf_ub_origin(log, bn);
        let le = xa_be_leaf_ub_effects(xa_air_blk_insts(b), 0, xa_air_v_ninsts(xa_air_blk_insts(b)), None);
        if al_truthy(&((if o.is_none() { le.is_none() } else { (if (!pb.contains_key(head(o))) { None } else { (if al_truthy(&(xa_be_leaf_ub_r8_p(log, bn))) { (if le.is_none() { xa_be_leaf_rw_bail_term_p(xa_air_blk_term(b)) } else { None }) } else { {
                let p = pb.get(head(o));
                let pe = xa_be_leaf_ub_effects(xa_air_blk_insts(p), 0, xa_air_v_ninsts(xa_air_blk_insts(p)), None);
                (xa_be_leaf_ub_minus_dels(pe, xa_be_leaf_ub_deleted(log, bn, None), tail(o)) == le)
            } }) }) }))) {
            xa_be_leaf_ub_effects_blks(pb, lb, al_wrap((i + 1)), n, log)
        } else {
            None
        }
    }
}

/// True when the log records the removal of fn-pre block bn (pruned unreachable, or deleted by an R3/R4 footprint).
pub fn xa_be_leaf_ub_removed_p(log: Val, bn: Val) -> Val {
    if log.is_none() {
        None
    } else if (al_eq(nth(0, head(log)), sym("prune")) && (nth(1, head(log)) == bn)) {
        true
    } else if (al_eq(nth(0, head(log)), sym("r0")) && (nth(1, head(log)) == bn) && pairp(nth(2, head(log)))) {
        true
    } else {
        xa_be_leaf_ub_removed_p(tail(log), bn)
    }
}

/// Exit accounting (Section 3.4 (b)): every `ret` / `trap` exit block of fn-pre appears in the clone in the same block
/// (a `ret` stays a `ret`, or becomes the `br` of its R6 range check; a `trap` becomes an R8 `(trap "leaf_bail")`), or
/// the log proves its block removed; the clone never gains an exit the replay does not explain.
pub fn xa_be_leaf_ub_exits_ok_p(fn_pre: Val, lfn: Val, log: Val) -> Val {
    xa_be_leaf_ub_exits_blks(xa_air_fn_blocks(fn_pre), 0, xa_be_leaf_ub_blk_index(xa_air_fn_blocks(lfn), 0, HashMap::new()), log)
}

pub fn xa_be_leaf_ub_exits_blks(bs: Val, i: Val, lm: Val, log: Val) -> Val {
    if (i >= xa_air_v_nblks(bs)) {
        true
    } else {
        let b = xa_air_v_blk_at(bs, i);
        let bn = xa_air_blk_name(b);
        let op = xa_air_term_op(xa_air_blk_term(b)).to_string();
        let c = (if lm.contains_key(bn) { lm.get(bn) } else { None });
        let cop = (if al_truthy(&(c)) { xa_air_term_op(xa_air_blk_term(c)).to_string() } else { "" });
        if al_truthy(&((if (!((op == "ret") || (op == "trap"))) { true } else { (if c.is_none() { al_or(xa_be_leaf_ub_removed_p(log, bn), || xa_be_leaf_ub_r0_split_p(log, bn)) } else { (if (op == "ret") { ((cop == "ret") || (cop == "br")) } else { if al_truthy(&(xa_be_leaf_rw_bail_term_p(xa_air_blk_term(c)))) {
                al_or(xa_be_leaf_ub_r8_p(log, bn), || xa_be_leaf_rw_bail_term_p(xa_air_blk_term(b)))
            } else {
                None
            } }) }) }))) {
            xa_be_leaf_ub_exits_blks(bs, al_wrap((i + 1)), lm, log)
        } else {
            None
        }
    }
}

/// True when bn was split by R0 (its exits live on in the copies, each checked through its own origin).
pub fn xa_be_leaf_ub_r0_split_p(log: Val, bn: Val) -> Val {
    if log.is_none() {
        None
    } else if (al_eq(nth(0, head(log)), sym("r0")) && (nth(1, head(log)) == bn) && pairp(nth(2, head(log)))) {
        true
    } else {
        xa_be_leaf_ub_r0_split_p(tail(log), bn)
    }
}

/// Replay script steps from ref, returning the final ref or 'fail at the first step that fails to re-prove.
pub fn xa_be_leaf_ub_replay(ref_: Val, steps: Val) -> Val {
    if steps.is_none() {
        ref_
    } else {
        let r = xa_be_leaf_ub_step(ref_, head(steps));
        if al_eq(r, sym("fail")) {
            sym("fail")
        } else {
            xa_be_leaf_ub_replay(r, tail(steps))
        }
    }
}

/// The translation validator: both functions within the Section 6.3 size caps, then replay the untrusted ordered script
/// from `ref := fn-pre` through the checked appliers, re-derive every final obligation on `ref`, require
/// `ref == lfn-unpriv` EXACTLY (lfn-unpriv carrying neither `"no-tc"` nor `"noguard"`), the recomputed `used-eff` within
/// `fn-pre`'s effects (plus `trap | noreturn` with a bailout), and the independent ordered effect accounting. Returns t
/// or nil.
pub fn xa_be_leaf_ub_verify_fn(fn_pre: Val, lfn_unpriv: Val, cps: Val, cret: Val, script: Val) -> Val {
    (!((xa_be_leaf_ub_verify_fn_ref(fn_pre, lfn_unpriv, cps, cret, script)).is_none()))
}

/// The translation validator returning its final replay state `ref` (whose re-derived division witnesses the MIR
/// verifiers consume), or nil.
pub fn xa_be_leaf_ub_verify_fn_ref(fn_pre: Val, lfn_unpriv: Val, cps: Val, cret: Val, script: Val) -> Val {
    let ref_ = if (al_truthy(&(xa_be_leaf_ub_size_ok_p(fn_pre))) &&
            al_truthy(&(xa_be_leaf_ub_size_ok_p(lfn_unpriv)))) {
        xa_be_leaf_ub_replay(xa_be_leaf_rw_of_fn(fn_pre, cps, cret), script)
    } else {
        sym("fail")
    };
    if ((!(al_eq(ref_, sym("fail")))) &&
        (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(lfn_unpriv), "no-tc"))))) &&
        (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(lfn_unpriv), "noguard"))))) &&
        al_truthy(&(xa_be_leaf_ub_final_ok_p(ref_))) &&
        al_truthy(&({
            let rf = xa_be_leaf_ub_mk_unpriv(ref_);
            let de = {
                let e = xa_air_fn_effects(fn_pre);
                if e.is_none() {
                    0
                } else {
                    e
                }
            };
            let allow = (de | (if al_truthy(&(xa_be_leaf_ub_has_bail_p(ref_, ref_.get("order")))) { 288 } else { 0 }));
            let ue = xa_air_fn_effects(rf);
            if ((ue & allow) == ue) {
                if al_truthy(&(xa_be_leaf_ub_fn_equal_p(rf, lfn_unpriv))) {
                    if al_truthy(&(xa_be_leaf_ub_effects_ok_p(fn_pre, lfn_unpriv, ref_.get("log")))) {
                        xa_be_leaf_ub_exits_ok_p(fn_pre, lfn_unpriv, ref_.get("log"))
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        }))) {
        ref_
    } else {
        None
    }
}

/// Per-division witness table of clone f in AIR order (blocks, then instructions): one record `(name kind . val)` per AIR
/// division keyed by its SSA destination name (the identity the selector tags its MIR division with in a clone context),
/// with the validator's re-derived R9 witness `('w1 . u)` / `('w2 . sar-p)` from replay map nz, or `('none . nil)` for a
/// division without one (Section 3.4: the validator passes the MIR verifier, per division, the witness kind and the
/// expected copy-chain shape).
pub fn xa_be_leaf_ub_wits(f: Val, nz: Val) -> Val {
    xa_be_leaf_ub_wits_b(xa_air_fn_blocks(f), 0, (if nz.is_none() { HashMap::new() } else { nz }), None)
}

pub fn xa_be_leaf_ub_wits_b(bs: Val, i: Val, nz: Val, acc: Val) -> Val {
    if (i >= xa_air_v_nblks(bs)) {
        reverse(acc)
    } else {
        xa_be_leaf_ub_wits_b(bs, al_wrap((i + 1)), nz, xa_be_leaf_ub_wits_is(xa_air_blk_insts(xa_air_v_blk_at(bs, i)), 0, nz, acc))
    }
}

pub fn xa_be_leaf_ub_wits_is(is: Val, k: Val, nz: Val, acc: Val) -> Val {
    if (k >= xa_air_v_ninsts(is)) {
        acc
    } else {
        let ins = xa_air_v_inst_at(is, k);
        let d = xa_be_leaf_rw_d0(ins);
        xa_be_leaf_ub_wits_is(is, al_wrap((k + 1)), nz, if al_truthy(&(xa_be_x64_leaf_in_p(xa_be_leaf_rw_op(ins), vec!["l.sdiv", "l.srem", "l.udiv", "l.urem"]))) {
            cons(
                cons(
                    d,
                    if (al_truthy(&(d)) && nz.contains_key(d) && pairp(nz.get(d))) {
                        nz.get(d)
                    } else {
                        cons(sym("none"), None)
                    }
                ),
                acc
            )
        } else {
            acc
        })
    }
}

/// Verify an AIR function unprivileged through `xa-air-v-verify-fn-opts2` with the given `allow-leaf-bail-p`.
pub fn xa_be_leaf_ub_verify_air_p(f: Val, allow_leaf_bail_p: Val) -> Val {
    head(xa_air_v_verify_fn_opts2(
        f,
        None,
        map_put(HashMap::new(), xa_air_fn_name(f), f),
        HashMap::new(),
        None,
        allow_leaf_bail_p
    ))
}

/// Section 6.3 per-export clone caps (Sol R1 C4): at most 96 blocks and 640 AIR-L instructions (terminators excluded),
/// enforced on `fn-pre` at admission and on both `fn-pre` and `lfn-unpriv` by the replay validator.
pub fn xa_be_leaf_ub_max_blks() -> Val {
    96
}

pub fn xa_be_leaf_ub_max_insts() -> Val {
    640
}

pub fn xa_be_leaf_ub_ninsts(bs: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        xa_be_leaf_ub_ninsts(bs, al_wrap((i + 1)), n, al_wrap((acc + xa_air_v_ninsts(xa_air_blk_insts(xa_air_v_blk_at(bs, i))))))
    }
}

pub fn xa_be_leaf_ub_size_ok_p(f: Val) -> Val {
    let bs = xa_air_fn_blocks(f);
    let nb = xa_air_v_nblks(bs);
    (
        (nb <= xa_be_leaf_ub_max_blks()) &&
        (xa_be_leaf_ub_ninsts(bs, 0, nb, 0) <= xa_be_leaf_ub_max_insts())
    )
}

/// True when every C parameter type and the C return type are in the unified leaf signature gate (Section 3.1).
pub fn xa_be_leaf_ub_sig_p(cps: Val, cret: Val) -> Val {
    if al_truthy(&(xa_be_x64_leaf_in_p(cret, vec!["i64", "int", "u64", "i32", "u32", "bool", "void", "f64"]))) {
        xa_be_leaf_ub_cps_ok_p(cps)
    } else {
        None
    }
}

pub fn xa_be_leaf_ub_cps_ok_p(cps: Val) -> Val {
    if cps.is_none() {
        true
    } else if al_truthy(&(xa_be_x64_leaf_in_p(
        xa_be_x64_param_fty(head(cps)),
        vec!["i64", "int", "u64", "c-ptr", "i32", "u32", "bool", "f64"]
    ))) {
        xa_be_leaf_ub_cps_ok_p(tail(cps))
    } else {
        None
    }
}

/// Run the unboxer search on fn-pre: `(lfn-unpriv script ref)` or nil.
pub fn xa_be_leaf_ub_search(fn_pre: Val, cps: Val, cret: Val) -> Val {
    let ref0 = xa_be_leaf_rw_of_fn(fn_pre, cps, cret);
    let s0 = xa_be_leaf_ub_phase0(vec![ref0, None, None]);
    let rr = xa_be_leaf_ub_rounds(s0, 1, al_wrap((xa_list_len((nth(0, s0)).get("order")) + 8)));
    let s1 = xa_be_leaf_ub_finish(head(rr), al_wrap((tail(rr) + 1)));
    let ref_ = nth(0, s1);
    if al_truthy(&(xa_be_leaf_ub_final_ok_p(ref_))) {
        vec![xa_be_leaf_ub_mk_unpriv(ref_), reverse(nth(1, s1)), ref_]
    } else {
        None
    }
}

/// Unified AIR-L leaf pipeline (Section 3.1 Steps 2-4) for export fn with C parameters cps and C return cret:
/// returns `(lfn lfn-unpriv script tags wits)` with `lfn = lfn-unpriv + ("no-tc" "noguard")` and the tags and per-division
/// witnesses re-derived by the validator's replay, or nil to decline cleanly.
pub fn xa_be_leaf_unify(fn_: Val, cps: Val, cret: Val) -> Val {
    if ((!(al_truthy(&(xa_be_leaf_ub_sig_p(cps, cret))))) ||
        (!(xa_list_len(xa_air_fn_params(fn_)) == xa_list_len(cps))) ||
        (!al_truthy(&(xa_be_leaf_ub_size_ok_p(fn_)))) ||
        (!(al_truthy(&(xa_be_leaf_ub_verify_air_p(fn_, None)))))) {
        None
    } else {
        let sr = xa_be_leaf_ub_search(fn_, cps, cret);
        let vref = if (al_truthy(&(sr)) && al_truthy(&(xa_be_leaf_ub_verify_air_p(nth(0, sr), true)))) {
            xa_be_leaf_ub_verify_fn_ref(fn_, nth(0, sr), cps, cret, nth(1, sr))
        } else {
            None
        };
        if vref.is_none() {
            None
        } else {
            let u = nth(0, sr);
            let lfn = xa_air_mk_fn(
                xa_air_fn_name(u),
                xa_air_fn_params(u),
                xa_air_fn_rets(u),
                xa_air_fn_effects(u),
                xa_air_fn_caps(u),
                xa_air_fn_blocks(u),
                xa_air_fn_valtbl(u),
                xa_air_fn_valord(u),
                xa_air_fn_blkidx(u),
                xa_append_fast(xa_air_fn_attrs(u), vec!["no-tc", "noguard"])
            );
            if al_truthy(&(xa_be_leaf_ub_attrs_delta_p(lfn, u))) {
                vec![lfn, u, nth(1, sr), vref.get("tags"), xa_be_leaf_ub_wits(u, vref.get("nz"))]
            } else {
                None
            }
        }
    }
}

/// `lfn` differs from `lfn-unpriv` in exactly the two function attributes `"no-tc"` and `"noguard"` and nothing else.
pub fn xa_be_leaf_ub_attrs_delta_p(lfn: Val, u: Val) -> Val {
    (
        (xa_air_fn_attrs(lfn) == xa_append_fast(xa_air_fn_attrs(u), vec!["no-tc", "noguard"])) &&
        (
            (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(u), "no-tc"))))) &&
            (
                (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(u), "noguard"))))) &&
                (
                    (xa_air_fn_params(lfn) == xa_air_fn_params(u)) &&
                    (
                        (xa_air_fn_rets(lfn) == xa_air_fn_rets(u)) &&
                        (
                            al_eq(xa_air_fn_blocks(lfn), xa_air_fn_blocks(u)) &&
                            ((xa_air_fn_effects(lfn) == xa_air_fn_effects(u)) && (xa_air_fn_caps(lfn) == xa_air_fn_caps(u)))
                        )
                    )
                )
            )
        )
    )
}

/// True when AIR function f contains a `(trap "leaf_bail")` terminator.
pub fn xa_be_leaf_fn_has_bail_p(f: Val) -> Val {
    xa_be_leaf_fn_bail_blks(xa_air_fn_blocks(f), 0)
}

pub fn xa_be_leaf_fn_bail_blks(bs: Val, i: Val) -> Val {
    if (i >= xa_air_v_nblks(bs)) {
        None
    } else if al_truthy(&(xa_be_leaf_rw_bail_term_p(xa_air_blk_term(xa_air_v_blk_at(bs, i))))) {
        true
    } else {
        xa_be_leaf_fn_bail_blks(bs, al_wrap((i + 1)))
    }
}

/// Representation tags of the C parameters in order, from the unified result's tag map.
pub fn xa_be_leaf_ub_tag_list(fps: Val, m: Val) -> Val {
    xa_be_leaf_ub_tag_list_acc(fps, m, None)
}

pub fn xa_be_leaf_ub_tag_list_acc(fps: Val, m: Val, acc: Val) -> Val {
    if fps.is_none() {
        reverse(acc)
    } else {
        xa_be_leaf_ub_tag_list_acc(tail(fps), m, cons(m.get(xa_air_v_param_name(head(fps))), acc))
    }
}

/// Backend entry: the unified clone `(lfn . tags)` (tags in C parameter order) of export fn, or nil.
pub fn xa_be_leaf_unbox_air_tags(fn_: Val, params: Val, ret_ty: Val) -> Val {
    let r = xa_be_leaf_unify(fn_, params, ret_ty);
    if r.is_none() {
        None
    } else {
        cons(nth(0, r), xa_be_leaf_ub_tag_list(xa_air_fn_params(fn_), nth(3, r)))
    }
}

/// Unified AIR-L leaf pipeline with optional Wave 4A-2 helper splicing (Section 3.1 Step 2): when fn contains direct
/// module-local calls/tailcalls, splices the acyclic helper DAG from fn-map into `fn-pre` first, then runs Step 3-4.
pub fn xa_be_leaf_unify_mod(fn_: Val, fn_map: Val, cps: Val, cret: Val) -> Val {
    let fn_pre = xa_be_leaf_splice_helpers(fn_, fn_map);
    if fn_pre.is_none() {
        None
    } else {
        xa_be_leaf_unify(fn_pre, cps, cret)
    }
}

/// Backend entry of the unified clone drivers with optional helper splicing: `(lfn tags wits)` or nil.
pub fn xa_be_leaf_unbox_air_wits_mod(fn_: Val, fn_map: Val, params: Val, ret_ty: Val) -> Val {
    let r = xa_be_leaf_unify_mod(fn_, fn_map, params, ret_ty);
    if r.is_none() {
        None
    } else {
        vec![nth(0, r), xa_be_leaf_ub_tag_list(xa_air_fn_params(fn_), nth(3, r)), nth(4, r)]
    }
}

/// Backend entry of the unified clone drivers: `(lfn tags wits)` (tags in C parameter order, wits the validator's
/// per-division witnesses in AIR order for the MIR division check), or nil.
pub fn xa_be_leaf_unbox_air_wits(fn_: Val, params: Val, ret_ty: Val) -> Val {
    xa_be_leaf_unbox_air_wits_mod(fn_, None, params, ret_ty)
}

/// Backend entry: the verified unified clone `lfn` of export fn (with exactly `("no-tc" "noguard")`), or nil.
pub fn xa_be_leaf_unbox_air(fn_: Val, params: Val, ret_ty: Val) -> Val {
    let r = xa_be_leaf_unbox_air_tags(fn_, params, ret_ty);
    if r.is_none() {
        None
    } else {
        head(r)
    }
}

/// True when tags only use the representations the shared legacy (freestanding) leaf entries pack identically.
pub fn xa_be_leaf_legacy_tags_p(tags: Val) -> Val {
    if tags.is_none() {
        true
    } else if al_truthy(&(member(head(tags), vec!["tagged-61-signed", "tagged-60-unsigned", "raw-i32", "raw-u32", "raw-f64"]))) {
        xa_be_leaf_legacy_tags_p(tail(tags))
    } else {
        None
    }
}

/// Entry-packing view of C parameters under representation tags: `raw-u64-mod` -> "leaf-raw64" (no check, raw
/// register), `raw-bool` -> "leaf-rawbool" (`zext(low8 != 0)`), `tagged-56-ptr` -> "leaf-ptr56" (`x >> 56 == 0`, `shl 3`);
/// every other parameter keeps its C type.
pub fn xa_be_leaf_entry_params(params: Val, tags: Val) -> Val {
    xa_be_leaf_entry_params_acc(params, tags, None)
}

pub fn xa_be_leaf_entry_params_acc(params: Val, tags: Val, acc: Val) -> Val {
    if params.is_none() {
        reverse(acc)
    } else {
        let tg = (if pairp(tags) { head(tags) } else { None });
        let nm = (if pairp(head(params)) { head(head(params)) } else { "p" });
        xa_be_leaf_entry_params_acc(tail(params), (if pairp(tags) { tail(tags) } else { None }), cons(
            (if (tg == "raw-u64-mod") { cons(nm, "leaf-raw64") } else { (if (tg == "raw-bool") { cons(nm, "leaf-rawbool") } else { (if (tg == "tagged-56-ptr") { cons(nm, "leaf-ptr56") } else { head(params) }) }) }),
            acc
        ))
    }
}

/// True when entry-packed parameter type fty holds a tagged fixnum after packing.
pub fn xa_be_leaf_tagged_fty_p(fty: Val) -> Val {
    al_or(xa_be_x64_leaf_int_fty_p(fty), || (fty == "leaf-ptr56"))
}

/// MIR return-conversion selector of a unified clone: none (`"raw"`) for the uniform `i64`, `"f64"` for `f64`.
pub fn xa_be_leaf_clone_ret_ty(lfn: Val) -> Val {
    if (xa_air_fn_rets(lfn) == vec!["f64"]) {
        "f64"
    } else {
        "raw"
    }
}

