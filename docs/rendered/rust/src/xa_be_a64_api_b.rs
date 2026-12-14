// [Alien pure view (rust) | 157 fns, 0 structs | 0 effectful]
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
fn al_vec_ref<T: Clone>(v: impl AsRef<[T]>, i: i64) -> T { let s = v.as_ref(); let k = if i < 0 { (s.len() as i64) + i } else { i }; s[k as usize].clone() }
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Straight-line proof that caller-saved GPR `r` (`0..7`) is overwritten before read at the start of `xs` (never crosses branches/calls/labels).
// local
fn xa_be_a64_sw_reg_dead_body_p(xs: Val, r: Val, fuel: Val) -> Val {
    if (xs.is_none() || (fuel <= 0)) {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        if al_truthy(&(xa_be_a64_peep_kills_gpr_p(ins, r))) {
            true
        } else if al_truthy(&({
            let __xar_case_k = op;
            if __xar_case_k == sym("lbl") || __xar_case_k == sym("b") || __xar_case_k == sym("b-far") || __xar_case_k == sym("bcond") || __xar_case_k == sym("bcond-far") || __xar_case_k == sym("cbz") || __xar_case_k == sym("cbnz") || __xar_case_k == sym("cbz-far") || __xar_case_k == sym("cbnz-far") || __xar_case_k == sym("tbz") || __xar_case_k == sym("tbnz") || __xar_case_k == sym("tbz-far") || __xar_case_k == sym("tbnz-far") || __xar_case_k == sym("bl") || __xar_case_k == sym("blr") || __xar_case_k == sym("br") || __xar_case_k == sym("ret") || __xar_case_k == sym("svc") || __xar_case_k == sym("brk") {
                true
            } else {
                None
            }
        })) {
            None
        } else if al_truthy(&(xa_be_a64_peep_not_reads_gpr_p(ins, r))) {
            xa_be_a64_sw_reg_dead_body_p(tail(xs), r, al_wrap((fuel - 1)))
        } else {
            None
        }
    }
}

/// Skip leading labels at a target tail and test whether caller-saved GPR `r` is overwritten before any read.
// local
fn xa_be_a64_sw_reg_dead_at_p(xs: Val, r: Val) -> Val {
    let body = xa_be_a64_peep_first_nonlbl_tail(xs);
    if body.is_none() {
        None
    } else {
        xa_be_a64_sw_reg_dead_body_p(body, r, 8)
    }
}

/// Return true if any restore `(mov-rr _ s)` in `rs` reads GPR `r`.
// local
fn xa_be_a64_sw_restores_read_p(rs: Val, r: Val) -> Val {
    if rs.is_none() {
        None
    } else if (al_eq(head(head(rs)), sym("mov-rr")) && (nth(2, head(rs)) == r)) {
        true
    } else {
        xa_be_a64_sw_restores_read_p(tail(rs), r)
    }
}

/// Drop dead caller-saved (`x0..x7`) rename restores whose destination is proven overwritten before read at `target-xs`.
// local
fn xa_be_a64_sw_prune_restores(rs: Val, target_xs: Val, acc: Val) -> Val {
    if rs.is_none() {
        reverse(acc)
    } else if target_xs.is_none() {
        xa_append_fast(reverse(acc), rs)
    } else {
        let ins = head(rs);
        let r1 = tail(rs);
        if (al_eq(head(ins), sym("mov-rr")) &&
            (nth(1, ins) >= 0) &&
            (nth(1, ins) <= 7) &&
            (!(al_truthy(&(xa_be_a64_sw_restores_read_p(r1, nth(1, ins)))))) &&
            al_truthy(&(xa_be_a64_sw_reg_dead_at_p(target_xs, nth(1, ins))))) {
            xa_be_a64_sw_prune_restores(r1, target_xs, acc)
        } else {
            xa_be_a64_sw_prune_restores(r1, target_xs, cons(ins, acc))
        }
    }
}

/// Emit rewritten hoisted prefix, shared `.Lsw_*` / `.Lswp_*` direct, split, 2-way, inverted-split, and framed stubs.
/// If a `'framed` branch targets `rem-lbl` (with identical `restores`), it jumps directly to shared `fall-lbl` on `pro`.
pub fn xa_be_a64_sw_rewrite_pfx(xs: Val, pro: Val, rem_lbl: Val, fall_lbl: Val, fall_restores: Val, full_rest: Val, stub_lbl_m: Val, href_m: Val, cmod: Val, pfx_acc: Val, stubs_acc: Val) -> Val {
    if xs.is_none() {
        vec![reverse(pfx_acc), reverse(stubs_acc), href_m, cmod]
    } else {
        let it = head(xs);
        if al_eq(head(it), sym("sw-br")) {
            let br_ins = nth(1, it);
            let tgt = nth(2, it);
            let stub = nth(3, it);
            let stag = (if pairp(stub) { head(stub) } else { None });
            let hc = href_m.get(tgt);
            let href1 = if al_eq(stag, sym("framed")) {
                href_m
            } else {
                map_put(href_m, tgt, (if hc.is_none() { 1 } else { al_wrap((hc + 1)) }))
            };
            if al_eq(stag, sym("framed")) {
                if ((!rem_lbl.is_none()) &&
                    (!fall_lbl.is_none()) &&
                    (nth(1, stub) == rem_lbl) &&
                    (nth(2, stub) == fall_restores)) {
                    xa_be_a64_sw_rewrite_pfx(tail(xs), pro, rem_lbl, fall_lbl, fall_restores, full_rest, stub_lbl_m, href1, cmod, cons(xa_be_a64_sw_retarget_br(br_ins, fall_lbl), pfx_acc), stubs_acc)
                } else {
                    let lp = xa_cmod_label(".Lswp_", cmod);
                    let plbl = head(lp);
                    let cmod1 = tail(lp);
                    let rm1 = xa_be_a64_sw_prune_restores(nth(2, stub), xa_be_a64_sw_find_lbl_tail(full_rest, nth(1, stub)), None);
                    let st1 = cons(
                        vec![sym("b"), nth(1, stub)],
                        xa_rev_prepend(rm1, xa_rev_prepend(pro, cons(vec![sym("lbl"), plbl], stubs_acc)))
                    );
                    xa_be_a64_sw_rewrite_pfx(tail(xs), pro, rem_lbl, fall_lbl, fall_restores, full_rest, stub_lbl_m, href1, cmod1, cons(xa_be_a64_sw_retarget_br(br_ins, plbl), pfx_acc), st1)
                }
            } else if al_eq(stag, sym("split")) {
                let lp = xa_cmod_label(".Lsw_", cmod);
                let slbl = head(lp);
                let cmod1 = tail(lp);
                let lp2 = xa_cmod_label(".Lswp_", cmod1);
                let plbl = head(lp2);
                let cmod2 = tail(lp2);
                let rm1 = xa_be_a64_sw_prune_restores(nth(5, stub), xa_be_a64_sw_find_lbl_tail(full_rest, nth(3, stub)), None);
                let st1 = xa_rev_prepend(
                    nth(4, stub),
                    cons(
                        xa_be_a64_sw_retarget_br(nth(2, stub), plbl),
                        xa_rev_prepend(nth(1, stub), cons(vec![sym("lbl"), slbl], stubs_acc))
                    )
                );
                let st2 = cons(
                    vec![sym("b"), nth(3, stub)],
                    xa_rev_prepend(rm1, xa_rev_prepend(pro, cons(vec![sym("lbl"), plbl], st1)))
                );
                xa_be_a64_sw_rewrite_pfx(tail(xs), pro, rem_lbl, fall_lbl, fall_restores, full_rest, stub_lbl_m, href1, cmod2, cons(xa_be_a64_sw_retarget_br(br_ins, slbl), pfx_acc), st2)
            } else if al_eq(stag, sym("exit2")) {
                let lp = xa_cmod_label(".Lsw_", cmod);
                let slbl = head(lp);
                let cmod1 = tail(lp);
                let em = xa_be_a64_sw_emit_steps(
                    nth(1, stub),
                    pro,
                    cmod1,
                    HashMap::new(),
                    vec![vec![sym("lbl"), slbl]],
                    stubs_acc
                );
                let st1 = xa_rev_prepend(nth(2, stub), nth(0, em));
                let sa1 = xa_append_fast(st1, nth(1, em));
                xa_be_a64_sw_rewrite_pfx(tail(xs), pro, rem_lbl, fall_lbl, fall_restores, full_rest, stub_lbl_m, href1, nth(2, em), cons(xa_be_a64_sw_retarget_br(br_ins, slbl), pfx_acc), sa1)
            } else if al_eq(stag, sym("inv-split")) {
                let lp = xa_cmod_label(".Lsw_", cmod);
                let slbl = head(lp);
                let cmod1 = tail(lp);
                let lp2 = xa_cmod_label(".Lswp_", cmod1);
                let plbl = head(lp2);
                let cmod2 = tail(lp2);
                let rm1 = xa_be_a64_sw_prune_restores(nth(3, stub), xa_be_a64_sw_find_lbl_tail(full_rest, nth(1, stub)), None);
                let em = xa_be_a64_sw_emit_steps(
                    nth(2, stub),
                    pro,
                    cmod2,
                    HashMap::new(),
                    vec![vec![sym("lbl"), slbl]],
                    stubs_acc
                );
                let st1 = cons(vec![sym("b"), plbl], nth(0, em));
                let sa1 = xa_append_fast(st1, nth(1, em));
                let sa2 = cons(
                    vec![sym("b"), nth(1, stub)],
                    xa_rev_prepend(rm1, xa_rev_prepend(pro, cons(vec![sym("lbl"), plbl], sa1)))
                );
                xa_be_a64_sw_rewrite_pfx(tail(xs), pro, rem_lbl, fall_lbl, fall_restores, full_rest, stub_lbl_m, href1, nth(2, em), cons(xa_be_a64_sw_retarget_br(br_ins, slbl), pfx_acc), sa2)
            } else {
                let key = cons(tgt, stub);
                if stub_lbl_m.contains_key(key) {
                    xa_be_a64_sw_rewrite_pfx(tail(xs), pro, rem_lbl, fall_lbl, fall_restores, full_rest, stub_lbl_m, href1, cmod, cons(xa_be_a64_sw_retarget_br(br_ins, stub_lbl_m.get(key)), pfx_acc), stubs_acc)
                } else {
                    let lp = xa_cmod_label(".Lsw_", cmod);
                    let slbl = head(lp);
                    let cmod1 = tail(lp);
                    let st1 = xa_rev_prepend(stub, cons(vec![sym("lbl"), slbl], stubs_acc));
                    xa_be_a64_sw_rewrite_pfx(tail(xs), pro, rem_lbl, fall_lbl, fall_restores, full_rest, map_put(stub_lbl_m, key, slbl), href1, cmod1, cons(xa_be_a64_sw_retarget_br(br_ins, slbl), pfx_acc), st1)
                }
            }
        } else {
            xa_be_a64_sw_rewrite_pfx(tail(xs), pro, rem_lbl, fall_lbl, fall_restores, full_rest, stub_lbl_m, href_m, cmod, cons(it, pfx_acc), stubs_acc)
        }
    }
}

/// Build the set of original exit labels rendered completely dead after hoisting (all refs hoisted, no fall-in, no inner lbl).
pub fn xa_be_a64_sw_dead_lbls(ks: Val, href_m: Val, ref_m: Val, fall_m: Val, clean_m: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let l = head(ks);
        let hc = href_m.get(l);
        let rc = ref_m.get(l);
        let eb = clean_m.get(l);
        xa_be_a64_sw_dead_lbls(tail(ks), href_m, ref_m, fall_m, clean_m, if (al_truthy(&(xa_be_a64_peep_local_lbl_p(l))) &&
                (!fall_m.contains_key(l)) &&
                (!eb.is_none()) &&
                (al_eq(nth(0, eb), sym("ret")) ||
                    al_eq(nth(0, eb), sym("tail")) ||
                    al_eq(nth(0, eb), sym("trap"))) &&
                (!(al_truthy(&(nth(4, eb))))) &&
                (!hc.is_none()) &&
                (!rc.is_none()) &&
                (hc == rc)) {
            map_put(acc, l, true)
        } else {
            acc
        })
    }
}

/// Strip completely dead single-block exit bodies for labels in `dead-m` from `rem`, stopping before any other `(lbl ...)`.
pub fn xa_be_a64_sw_drop_dead_exits(xs: Val, dead_m: Val, skipping: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        let op = head(ins);
        if (al_truthy(&(skipping)) && al_eq(op, sym("lbl"))) {
            if dead_m.contains_key(nth(1, ins)) {
                xa_be_a64_sw_drop_dead_exits(tail(xs), dead_m, true, acc)
            } else {
                xa_be_a64_sw_drop_dead_exits(tail(xs), dead_m, None, cons(ins, acc))
            }
        } else if al_truthy(&(skipping)) {
            let is_end = (
                al_eq(op, sym("ret")) ||
                (
                    al_eq(op, sym("b")) ||
                    (al_eq(op, sym("b-far")) || (al_eq(op, sym("brk")) || al_eq(op, sym("br"))))
                )
            );
            xa_be_a64_sw_drop_dead_exits(tail(xs), dead_m, (!al_truthy(&(is_end))), acc)
        } else if (al_eq(op, sym("lbl")) && dead_m.contains_key(nth(1, ins))) {
            xa_be_a64_sw_drop_dead_exits(tail(xs), dead_m, true, acc)
        } else {
            xa_be_a64_sw_drop_dead_exits(tail(xs), dead_m, None, cons(ins, acc))
        }
    }
}

/// Scan a pure entry loop starting at `(lbl hdr)` up to `(b hdr)` (<= 32 pure ops, zero `x16`/`x17`/`x19..x28`),
/// returning `(list loop-insns int-lbl-m br-tgts)` or nil.
pub fn xa_be_a64_sw_scan_pure_loop(xs: Val, hdr: Val, k: Val, int_m: Val, tgts: Val, acc: Val) -> Val {
    if (xs.is_none() || (k > 32)) {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        if (al_eq(op, sym("b")) && (nth(1, ins) == hdr)) {
            vec![reverse(cons(ins, acc)), int_m, tgts]
        } else if (al_eq(op, sym("lbl")) && al_truthy(&(xa_be_a64_peep_local_lbl_p(nth(1, ins))))) {
            xa_be_a64_sw_scan_pure_loop(tail(xs), hdr, al_wrap((k + 1)), map_put(int_m, nth(1, ins), true), tgts, cons(ins, acc))
        } else if (!xa_be_a64_sw_br_info(ins).is_none()) {
            let bi = xa_be_a64_sw_br_info(ins);
            let rr = nth(1, bi);
            let tgt = nth(2, bi);
            if ((!al_truthy(&(xa_be_a64_peep_local_lbl_p(tgt)))) ||
                ((rr >= 0) && (!((al_wrap((1 << (rr & 63))) & 536805376) == 0)))) {
                None
            } else {
                xa_be_a64_sw_scan_pure_loop(tail(xs), hdr, al_wrap((k + 1)), int_m, cons(tgt, tgts), cons(ins, acc))
            }
        } else {
            let pi = xa_be_a64_sw_pure_info(ins);
            if ((!pi.is_none()) && ((head(pi) & 536805376) == 0) && ((tail(pi) & 536805376) == 0)) {
                xa_be_a64_sw_scan_pure_loop(tail(xs), hdr, al_wrap((k + 1)), int_m, tgts, cons(ins, acc))
            } else {
                None
            }
        }
    }
}

/// Find the instruction list immediately following `(lbl tgt)` in `xs`, or nil.
pub fn xa_be_a64_sw_find_lbl_tail(xs: Val, tgt: Val) -> Val {
    if xs.is_none() {
        None
    } else if (al_eq(head(head(xs)), sym("lbl")) && (nth(1, head(xs)) == tgt)) {
        tail(xs)
    } else {
        xa_be_a64_sw_find_lbl_tail(tail(xs), tgt)
    }
}

/// Classify every branch target of a pure entry loop into internal, frameless exit (direct, `'exit2`, or `'inv-split`),
/// or framed target (`<= 2`); returns `(list ok-p exit-stubs-m framed-lbls)` or nil.
pub fn xa_be_a64_sw_classify_loop_tgts(tgts: Val, int_m: Val, ex2_m: Val, full_rest: Val, x16_ok: Val, x17_ok: Val, exit_m: Val, fr_m: Val, fr_cnt: Val) -> Val {
    if tgts.is_none() {
        if ((exit_m.len() >= 1) && (fr_cnt <= 2)) {
            vec![true, exit_m, fr_m]
        } else {
            None
        }
    } else {
        let tgt = head(tgts);
        if (int_m.contains_key(tgt) || exit_m.contains_key(tgt) || fr_m.contains_key(tgt)) {
            xa_be_a64_sw_classify_loop_tgts(tail(tgts), int_m, ex2_m, full_rest, x16_ok, x17_ok, exit_m, fr_m, fr_cnt)
        } else if ex2_m.contains_key(tgt) {
            let st = xa_be_a64_sw_build_stub_r6(ex2_m.get(tgt), HashMap::new(), None, 536608768, None, None);
            if st.is_none() {
                None
            } else {
                xa_be_a64_sw_classify_loop_tgts(tail(tgts), int_m, ex2_m, full_rest, x16_ok, x17_ok, map_put(exit_m, tgt, st), fr_m, fr_cnt)
            }
        } else {
            let ltail = if ((al_truthy(&(x16_ok)) || al_truthy(&(xa_be_a64_sw_lbl_scratch_dead_p(full_rest, tgt, 16)))) &&
                    (al_truthy(&(x17_ok)) || al_truthy(&(xa_be_a64_sw_lbl_scratch_dead_p(full_rest, tgt, 17))))) {
                xa_be_a64_sw_find_lbl_tail(full_rest, tgt)
            } else {
                None
            };
            let inv = if ltail.is_none() {
                None
            } else {
                xa_be_a64_sw_parse_inv_split(tgt, ltail, 0, None, None, 0, ex2_m)
            };
            let inv_st = if inv.is_none() {
                None
            } else {
                xa_be_a64_sw_build_stub_r6(inv, HashMap::new(), None, 536608768, None, None)
            };
            if (!inv_st.is_none()) {
                xa_be_a64_sw_classify_loop_tgts(tail(tgts), int_m, ex2_m, full_rest, x16_ok, x17_ok, map_put(exit_m, tgt, inv_st), fr_m, fr_cnt)
            } else if ((fr_cnt < 2) && (!ltail.is_none())) {
                xa_be_a64_sw_classify_loop_tgts(tail(tgts), int_m, ex2_m, full_rest, x16_ok, x17_ok, exit_m, map_put(fr_m, tgt, true), al_wrap((fr_cnt + 1)))
            } else {
                None
            }
        }
    }
}

/// Allocate fresh `.Lswl_*`/`.Lsw_*`/`.Lswp_*` labels for a cloned pure entry loop.
pub fn xa_be_a64_sw_alloc_lbl_map(ks: Val, pfx: Val, cmod: Val, m: Val) -> Val {
    if ks.is_none() {
        cons(m, cmod)
    } else {
        let lp = xa_cmod_label(pfx, cmod);
        let nl = head(lp);
        xa_be_a64_sw_alloc_lbl_map(tail(ks), pfx, tail(lp), map_put(m, head(ks), nl))
    }
}

/// Rewrite labels and branch targets inside a cloned pure entry loop using `lmap`.
pub fn xa_be_a64_sw_clone_loop_insns(xs: Val, lmap: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        let op = head(ins);
        if al_eq(op, sym("lbl")) {
            xa_be_a64_sw_clone_loop_insns(tail(xs), lmap, cons(vec![sym("lbl"), lmap.get(nth(1, ins))], acc))
        } else if al_eq(op, sym("b")) {
            xa_be_a64_sw_clone_loop_insns(tail(xs), lmap, cons(vec![sym("b"), lmap.get(nth(1, ins))], acc))
        } else if (!xa_be_a64_sw_br_info(ins).is_none()) {
            let tgt = nth(2, xa_be_a64_sw_br_info(ins));
            xa_be_a64_sw_clone_loop_insns(tail(xs), lmap, cons(xa_be_a64_sw_retarget_br(ins, lmap.get(tgt)), acc))
        } else {
            xa_be_a64_sw_clone_loop_insns(tail(xs), lmap, cons(ins, acc))
        }
    }
}

/// Emit frameless exit stubs (flat, `'exit2`, or `'inv-split`) for a cloned pure entry loop; returns `(cons insns cmod)`.
pub fn xa_be_a64_sw_emit_loop_exits(ks: Val, exit_m: Val, lmap: Val, pro: Val, cmod: Val, acc: Val) -> Val {
    if ks.is_none() {
        cons(reverse(acc), cmod)
    } else {
        let k = head(ks);
        let slbl = lmap.get(k);
        let stub = exit_m.get(k);
        let stag = (if pairp(stub) { head(stub) } else { None });
        if al_eq(stag, sym("exit2")) {
            let em = xa_be_a64_sw_emit_steps(nth(1, stub), pro, cmod, HashMap::new(), vec![vec![sym("lbl"), slbl]], acc);
            let st1 = xa_rev_prepend(nth(2, stub), nth(0, em));
            let sa1 = xa_append_fast(st1, nth(1, em));
            xa_be_a64_sw_emit_loop_exits(tail(ks), exit_m, lmap, pro, nth(2, em), sa1)
        } else if al_eq(stag, sym("inv-split")) {
            let steps = nth(2, stub);
            let s0 = head(steps);
            let inv0 = if (pairp(s0) &&
                    pairp(tail(steps)) &&
                    pairp(nth(2, s0)) &&
                    (!(al_eq(head(nth(2, s0)), sym("exit2")))) &&
                    (xa_list_len(nth(2, s0)) <= 4)) {
                xa_be_a64_peep_invert_br(nth(1, s0), 0)
            } else {
                None
            };
            if (!inv0.is_none()) {
                let lp1 = xa_cmod_label(".Lsw_", cmod);
                let rlbl = head(lp1);
                let lp2 = xa_cmod_label(".Lswp_", tail(lp1));
                let plbl = head(lp2);
                let em = xa_be_a64_sw_emit_steps(
                    tail(steps),
                    pro,
                    tail(lp2),
                    HashMap::new(),
                    vec![vec![sym("lbl"), rlbl]],
                    acc
                );
                let fast = xa_rev_prepend(
                    nth(2, s0),
                    cons(xa_be_a64_sw_retarget_br(inv0, rlbl), xa_rev_prepend(nth(0, s0), vec![vec![sym("lbl"), slbl]]))
                );
                let rest_b = cons(vec![sym("b"), plbl], nth(0, em));
                let sa1 = xa_append_fast(rest_b, xa_append_fast(fast, nth(1, em)));
                let sa2 = cons(vec![sym("b"), nth(1, stub)], xa_rev_prepend(pro, cons(vec![sym("lbl"), plbl], sa1)));
                xa_be_a64_sw_emit_loop_exits(tail(ks), exit_m, lmap, pro, nth(2, em), sa2)
            } else {
                let lp2 = xa_cmod_label(".Lswp_", cmod);
                let plbl = head(lp2);
                let em = xa_be_a64_sw_emit_steps(steps, pro, tail(lp2), HashMap::new(), vec![vec![sym("lbl"), slbl]], acc);
                let st1 = cons(vec![sym("b"), plbl], nth(0, em));
                let sa1 = xa_append_fast(st1, nth(1, em));
                let sa2 = cons(vec![sym("b"), nth(1, stub)], xa_rev_prepend(pro, cons(vec![sym("lbl"), plbl], sa1)));
                xa_be_a64_sw_emit_loop_exits(tail(ks), exit_m, lmap, pro, nth(2, em), sa2)
            }
        } else {
            xa_be_a64_sw_emit_loop_exits(tail(ks), exit_m, lmap, pro, cmod, xa_rev_prepend(stub, cons(vec![sym("lbl"), slbl], acc)))
        }
    }
}

/// Emit framed transition stubs `<pro>; (b L_fr)` for a cloned pure entry loop.
pub fn xa_be_a64_sw_emit_loop_frs(ks: Val, pro: Val, lmap: Val, acc: Val) -> Val {
    if ks.is_none() {
        reverse(acc)
    } else {
        let k = head(ks);
        xa_be_a64_sw_emit_loop_frs(tail(ks), pro, lmap, cons(vec![sym("b"), k], xa_rev_prepend(pro, cons(vec![sym("lbl"), lmap.get(k)], acc))))
    }
}

/// Pure entry-loop frameless shrink-wrap (for flat-list loops like `bm-count-list`): clones a pure caller-saved-only
/// entry loop before `pro`, exiting framelessly on base cases and materializing `pro` lazily on the first framed branch.
pub fn xa_be_a64_sw_try_pure_loop(pre_pro: Val, pro: Val, rest: Val, ex2_m: Val, x16_ok: Val, x17_ok: Val, cmod: Val) -> Val {
    if (rest.is_none() ||
        (!(al_eq(head(head(rest)), sym("lbl")))) ||
        (!(al_truthy(&(xa_be_a64_peep_local_lbl_p(nth(1, head(rest))))))) ||
        (xa_list_len(pro) > 16)) {
        None
    } else {
        let hdr = nth(1, head(rest));
        let sc = xa_be_a64_sw_scan_pure_loop(tail(rest), hdr, 0, map_put(HashMap::new(), hdr, true), None, vec![head(rest)]);
        if sc.is_none() {
            None
        } else {
            let cl = xa_be_a64_sw_classify_loop_tgts(nth(2, sc), nth(1, sc), ex2_m, rest, x16_ok, x17_ok, HashMap::new(), HashMap::new(), 0);
            if cl.is_none() {
                None
            } else {
                let exit_m = nth(1, cl);
                let fr_m = nth(2, cl);
                let r1 = xa_be_a64_sw_alloc_lbl_map(map_keys(nth(1, sc)), ".Lswl_", cmod, HashMap::new());
                let r2 = xa_be_a64_sw_alloc_lbl_map(map_keys(exit_m), ".Lsw_", tail(r1), head(r1));
                let r3 = xa_be_a64_sw_alloc_lbl_map(map_keys(fr_m), ".Lswp_", tail(r2), head(r2));
                let lmap = head(r3);
                let cloop = xa_be_a64_sw_clone_loop_insns(nth(0, sc), lmap, None);
                let ex_pr = xa_be_a64_sw_emit_loop_exits(map_keys(exit_m), exit_m, lmap, pro, tail(r3), None);
                let fr_insns = xa_be_a64_sw_emit_loop_frs(map_keys(fr_m), pro, lmap, None);
                let ir1 = xa_append_fast(
                    pre_pro,
                    xa_append_fast(cloop, xa_append_fast(head(ex_pr), xa_append_fast(rest, fr_insns)))
                );
                cons(ir1, tail(ex_pr))
            }
        }
    }
}

/// Verify a framed function has no escaping `x29` addresses, no `[sp, ...]` outgoing arg stores, and at least one SV `bl`
/// candidate for sibling tail-call optimization.
pub fn xa_be_a64_tco_fn_ok_p(xs: Val, sv_m: Val, has_cand: Val) -> Val {
    if xs.is_none() {
        has_cand
    } else {
        let ins = head(xs);
        let op = head(ins);
        let __xar_case_k = op;
        if __xar_case_k == sym("bl") {
            let tgt = nth(1, ins);
            if (stringp(tgt) && al_truthy(&(xa_be_a64_str_pfx_p(tgt, "rt_acr_")))) {
                None
            } else {
                let cand = if stringp(tgt) {
                    if (!al_truthy(&(xa_be_a64_peep_noreturn_trap_p(tgt)))) {
                        al_or(
                            xa_be_a64_tco_rt_ok_p(tgt),
                            || ((!sv_m.is_none()) && ((!(al_eq(sv_m, true))) && sv_m.contains_key(tgt)))
                        )
                    } else {
                        None
                    }
                } else {
                    None
                };
                xa_be_a64_tco_fn_ok_p(tail(xs), sv_m, (if al_truthy(&(has_cand)) { has_cand } else { cand }))
            }
        } else if __xar_case_k == sym("add-i") || __xar_case_k == sym("sub-i") || __xar_case_k == sym("add-i12") || __xar_case_k == sym("sub-i12") || __xar_case_k == sym("adds-i") || __xar_case_k == sym("subs-i") || __xar_case_k == sym("adds-i12") || __xar_case_k == sym("subs-i12") {
            if (nth(2, ins) == 29) {
                None
            } else {
                xa_be_a64_tco_fn_ok_p(tail(xs), sv_m, has_cand)
            }
        } else if __xar_case_k == sym("add-r") || __xar_case_k == sym("sub-r") || __xar_case_k == sym("adds-r") || __xar_case_k == sym("subs-r") || __xar_case_k == sym("add-ext") || __xar_case_k == sym("sub-ext") || __xar_case_k == sym("add-r-lsl") || __xar_case_k == sym("add-r-lsr") || __xar_case_k == sym("add-r-asr") || __xar_case_k == sym("sub-r-lsl") || __xar_case_k == sym("sub-r-lsr") || __xar_case_k == sym("sub-r-asr") || __xar_case_k == sym("ldr-rx") || __xar_case_k == sym("ldr-rw") || __xar_case_k == sym("ldrsw-rx") || __xar_case_k == sym("ldr-rh") || __xar_case_k == sym("ldrsh-rx") || __xar_case_k == sym("ldr-rb") || __xar_case_k == sym("ldrsb-rx") || __xar_case_k == sym("ldr-rd") || __xar_case_k == sym("ldr-rs") || __xar_case_k == sym("ldr-rq") || __xar_case_k == sym("str-rx") || __xar_case_k == sym("str-rw") || __xar_case_k == sym("str-rh") || __xar_case_k == sym("str-rb") || __xar_case_k == sym("str-rd") || __xar_case_k == sym("str-rs") || __xar_case_k == sym("str-rq") {
            if ((nth(2, ins) == 29) || (nth(3, ins) == 29) || (nth(2, ins) == 31) || (nth(3, ins) == 31)) {
                None
            } else {
                xa_be_a64_tco_fn_ok_p(tail(xs), sv_m, has_cand)
            }
        } else if __xar_case_k == sym("mov-rr") {
            if ((nth(2, ins) == 29) && (!(nth(1, ins) == 31))) {
                None
            } else {
                xa_be_a64_tco_fn_ok_p(tail(xs), sv_m, has_cand)
            }
        } else if __xar_case_k == sym("str-x") || __xar_case_k == sym("stur-x") || __xar_case_k == sym("str-w") || __xar_case_k == sym("stur-w") || __xar_case_k == sym("str-h") || __xar_case_k == sym("stur-h") || __xar_case_k == sym("str-b") || __xar_case_k == sym("stur-b") || __xar_case_k == sym("str-d") || __xar_case_k == sym("stur-d") || __xar_case_k == sym("str-s") || __xar_case_k == sym("stur-s") || __xar_case_k == sym("str-q") || __xar_case_k == sym("stur-q") {
            if (nth(2, ins) == 31) {
                None
            } else {
                xa_be_a64_tco_fn_ok_p(tail(xs), sv_m, has_cand)
            }
        } else if __xar_case_k == sym("stp-off") || __xar_case_k == sym("stp-d-off") || __xar_case_k == sym("stp-q-off") {
            if (nth(3, ins) == 31) {
                None
            } else {
                xa_be_a64_tco_fn_ok_p(tail(xs), sv_m, has_cand)
            }
        } else {
            xa_be_a64_tco_fn_ok_p(tail(xs), sv_m, has_cand)
        }
    }
}

/// Parse a canonical framed epilogue `[optional str xzr,[x28,#224]]; 0..8 cs restores; mov sp,x29; ldp x29,x30; ret`
/// (or 1-hop `b L_epi` via `epi-m`), returning `(cons forward-epi-without-ret-or-mvclr tail)` or nil.
pub fn xa_be_a64_tco_match_epi(xs: Val, nrest: Val, seen_clr: Val, epi_m: Val, acc: Val) -> Val {
    if xs.is_none() {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        if ((!al_truthy(&(seen_clr))) && (nrest == 0) && (ins == vec![sym("str-x"), 31, 28, 224])) {
            xa_be_a64_tco_match_epi(tail(xs), nrest, true, epi_m, acc)
        } else if ((nrest < 8) &&
            al_eq(op, sym("ldur-x")) &&
            (nth(2, ins) == 29) &&
            (nth(3, ins) < 0) &&
            (nth(1, ins) >= 19) &&
            (nth(1, ins) <= 25)) {
            xa_be_a64_tco_match_epi(tail(xs), al_wrap((nrest + 1)), seen_clr, epi_m, cons(ins, acc))
        } else if ((nrest < 8) &&
            al_eq(op, sym("ldp-off")) &&
            (nth(3, ins) == 29) &&
            (nth(4, ins) < 0) &&
            (nth(1, ins) >= 19) &&
            (nth(1, ins) <= 25) &&
            (nth(2, ins) >= 19) &&
            (nth(2, ins) <= 25)) {
            xa_be_a64_tco_match_epi(tail(xs), al_wrap((nrest + 1)), seen_clr, epi_m, cons(ins, acc))
        } else if ((nrest < 8) &&
            al_eq(op, sym("ldur-d")) &&
            (nth(2, ins) == 29) &&
            (nth(3, ins) < 0) &&
            (nth(1, ins) >= 8) &&
            (nth(1, ins) <= 15)) {
            xa_be_a64_tco_match_epi(tail(xs), al_wrap((nrest + 1)), seen_clr, epi_m, cons(ins, acc))
        } else if ((nrest < 8) &&
            al_eq(op, sym("ldp-d-off")) &&
            (nth(3, ins) == 29) &&
            (nth(4, ins) < 0) &&
            (nth(1, ins) >= 8) &&
            (nth(1, ins) <= 15) &&
            (nth(2, ins) >= 8) &&
            (nth(2, ins) <= 15)) {
            xa_be_a64_tco_match_epi(tail(xs), al_wrap((nrest + 1)), seen_clr, epi_m, cons(ins, acc))
        } else if ((ins == vec![sym("mov-rr"), 31, 29]) &&
            pairp(tail(xs)) &&
            (nth(1, xs) == vec![sym("ldp-post"), 29, 30, 31, 2]) &&
            pairp(tail(tail(xs))) &&
            al_eq(head(nth(2, xs)), sym("ret"))) {
            cons(
                reverse(cons(vec![sym("ldp-post"), 29, 30, 31, 2], cons(vec![sym("mov-rr"), 31, 29], acc))),
                tail(tail(tail(xs)))
            )
        } else if ((nrest == 0) && al_eq(op, sym("b")) && (!epi_m.is_none()) && epi_m.contains_key(nth(1, ins))) {
            cons(epi_m.get(nth(1, ins)), tail(xs))
        } else {
            None
        }
    }
}

/// Collect local shared-epilogue labels (`L -> forward-epi-insns`) for sibling TCO.
pub fn xa_be_a64_tco_collect_epis(xs: Val, m: Val) -> Val {
    if xs.is_none() {
        m
    } else {
        let ins = head(xs);
        if (al_eq(head(ins), sym("lbl")) && al_truthy(&(xa_be_a64_peep_local_lbl_p(nth(1, ins))))) {
            let ep = xa_be_a64_tco_match_epi(tail(xs), 0, None, None, None);
            xa_be_a64_tco_collect_epis(tail(xs), (if ep.is_none() { m } else { map_put(m, nth(1, ins), head(ep)) }))
        } else {
            xa_be_a64_tco_collect_epis(tail(xs), m)
        }
    }
}

/// Rewrite `bl sv-callee; [str xzr,[x28,#224]]; <epi>; ret` into `<epi>; b sv-callee`.
pub fn xa_be_a64_tco_rewrite(xs: Val, sv_m: Val, epi_m: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        if (al_eq(head(ins), sym("bl")) &&
            al_truthy(&({
                let tgt = nth(1, ins);
                if stringp(tgt) {
                    if (!al_truthy(&(xa_be_a64_peep_noreturn_trap_p(tgt)))) {
                        al_or(
                            xa_be_a64_tco_rt_ok_p(tgt),
                            || ((!sv_m.is_none()) && ((!(al_eq(sv_m, true))) && sv_m.contains_key(tgt)))
                        )
                    } else {
                        None
                    }
                } else {
                    None
                }
            }))) {
            let ep = xa_be_a64_tco_match_epi(tail(xs), 0, None, epi_m, None);
            if ep.is_none() {
                xa_be_a64_tco_rewrite(tail(xs), sv_m, epi_m, cons(ins, acc))
            } else {
                xa_be_a64_tco_rewrite(tail(ep), sv_m, epi_m, cons(vec![sym("b"), nth(1, ins)], xa_rev_prepend(head(ep), acc)))
            }
        } else {
            xa_be_a64_tco_rewrite(tail(xs), sv_m, epi_m, cons(ins, acc))
        }
    }
}

/// Runtime helpers the sibling TCO may tail-jump to: single-value allocators (`xa-be-a64-peep-rt-sv-p`) whose only
/// failure, out of memory, is a fatal exit. Every other helper can raise a catchable error (`vec-ref` out of bounds,
/// `car` of a non-pair, a non-fixnum `+`), whose backtrace would lose the frame of the function that tail-jumped, the one
/// whose operation failed; x86-64 keeps that call a call, so both targets print the same frames.
pub fn xa_be_a64_tco_rt_ok_p(lbl: Val) -> Val {
    (stringp(lbl) && ((lbl == "rt_alloc") || ((lbl == "rt_alloc_slow") || (lbl == "rt_b_cons"))))
}

/// Sibling tail-call optimization for framed non-profiled functions without escaping `x29` or stack args:
/// turns `bl sv-callee; [str xzr,[x28,#224]]; <canonical epilogue>; ret` into `<canonical epilogue>; b sv-callee`.
pub fn xa_be_a64_peep_sibling_tco(ir: Val, fr: Val, has_fp_get_p: Val, sv_m: Val) -> Val {
    if (ir.is_none() ||
        al_truthy(&(xa_be_a64_fr_frameless_p(fr))) ||
        (!xa_be_a64_fr_prof_fid(fr).is_none()) ||
        (xa_be_a64_fr_alloca_base(fr) < 0) ||
        al_truthy(&(has_fp_get_p))) {
        ir
    } else if (!(al_truthy(&(xa_be_a64_tco_fn_ok_p(ir, sv_m, None))))) {
        ir
    } else {
        let epi_m = xa_be_a64_tco_collect_epis(ir, HashMap::new());
        xa_be_a64_tco_rewrite(ir, sv_m, epi_m, None)
    }
}

/// Identify cold slow-path runtime helpers eligible for cold-call frameless hot-path shrink-wrapping.
pub fn xa_be_a64_ccsw_cold_callee_p(lbl: Val) -> Val {
    (
        stringp(lbl) &&
        (
            (lbl.len() >= 6) &&
            (
                (al_at(lbl, 0) == 114) &&
                (
                    (al_at(lbl, 1) == 116) &&
                    (
                        (al_at(lbl, 2) == 95) &&
                        (
                            (lbl == "rt_b_char_code_at") ||
                            (
                                (lbl == "rt_b_vec_ref") ||
                                (
                                    (lbl == "rt_b_string_ref") ||
                                    (
                                        (lbl == "rt_alloc") ||
                                        (
                                            (lbl == "rt_alloc_slow") ||
                                            (
                                                (lbl == "rt_alloc_big") ||
                                                (
                                                    (lbl == "rt_add2") ||
                                                    (
                                                        (lbl == "rt_sub2") ||
                                                        (
                                                            (lbl == "rt_mul2") ||
                                                            (
                                                                (lbl == "rt_div2") ||
                                                                (
                                                                    (lbl == "rt_add2_fold") ||
                                                                    (
                                                                        (lbl == "rt_sub2_fold") ||
                                                                        (
                                                                            (lbl == "rt_mul2_fold") ||
                                                                            (
                                                                                (lbl == "rt_mod2") ||
                                                                                (
                                                                                    (lbl == "rt_neg") ||
                                                                                    (
                                                                                        (lbl == "rt_cmp") ||
                                                                                        (
                                                                                            (lbl == "rt_b_lt") ||
                                                                                            (
                                                                                                (lbl == "rt_b_gt") ||
                                                                                                (
                                                                                                    (lbl == "rt_b_le") ||
                                                                                                    (
                                                                                                        (lbl == "rt_b_ge") ||
                                                                                                        (
                                                                                                            (lbl == "rt_b_num_eq") ||
                                                                                                            (
                                                                                                                (lbl == "rt_b_at") ||
                                                                                                                (
                                                                                                                    (lbl == "rt_rem_slot") ||
                                                                                                                    (
                                                                                                                        (lbl == "rt_b_bytes_skip_ws") ||
                                                                                                                        ((lbl == "rt_b_bytes_scan_atom") || ((lbl == "rt_b_bytes_find_byte") || (lbl == "rt_b_error")))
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

/// True if `ins` reads NZCV flags.
pub fn xa_be_a64_ccsw_reads_flags_p(ins: Val) -> Val {
    let __xar_case_k = head(ins);
    if __xar_case_k == sym("bcond") || __xar_case_k == sym("bcond-far") || __xar_case_k == sym("cset") || __xar_case_k == sym("csel") || __xar_case_k == sym("csinc") || __xar_case_k == sym("csinv") || __xar_case_k == sym("csneg") || __xar_case_k == sym("ccmp-i") || __xar_case_k == sym("fcsel-d") {
        true
    } else {
        None
    }
}

/// Check whether straight-line `xs` reads `x16` or `x17` before defining it, or reads NZCV before defining it.
pub fn xa_be_a64_ccsw_setup_ok_p(xs: Val, d16: Val, d17: Val, df: Val) -> Val {
    if xs.is_none() {
        true
    } else {
        let ins = head(xs);
        let op = head(ins);
        if ((!al_truthy(&(df))) && al_truthy(&(xa_be_a64_ccsw_reads_flags_p(ins)))) {
            None
        } else if ((!al_truthy(&(d16))) && (!(al_truthy(&(xa_be_a64_peep_not_reads_gpr_p(ins, 16)))))) {
            None
        } else if ((!al_truthy(&(d17))) && (!(al_truthy(&(xa_be_a64_peep_not_reads_gpr_p(ins, 17)))))) {
            None
        } else {
            xa_be_a64_ccsw_setup_ok_p(tail(xs), (if al_truthy(&(d16)) { d16 } else { xa_be_a64_peep_kills_gpr_p(ins, 16) }), (if al_truthy(&(d17)) { d17 } else { xa_be_a64_peep_kills_gpr_p(ins, 17) }), (if al_truthy(&(df)) { df } else { xa_be_a64_peep_flag_sink_p(op) }))
        }
    }
}

/// Split a cold block starting right after `(lbl L_cold)` into a cold-block spec:
/// - `(list 'trap lbl setup callee rest-after bl-ins)` for noreturn trap blocks, or
/// - `(list 'cold lbl setup callee post term-ins uses-fp-p rest-after bl-ins)` for single cold-call blocks, or nil
/// (`bl-ins` the original call instruction, re-emitted as the same object; `callee` is it while parsing).
pub fn xa_be_a64_ccsw_parse_cold_blk(lbl: Val, xs: Val, seen_bl: Val, setup_rev: Val, callee: Val, post_rev: Val, uses_fp: Val, k: Val) -> Val {
    if (xs.is_none() || (k > 26)) {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        let r1 = tail(xs);
        if al_eq(op, sym("lbl")) {
            None
        } else if ((!al_truthy(&(seen_bl))) && al_eq(op, sym("bl"))) {
            let tgt = nth(1, ins);
            if ((!al_truthy(&(uses_fp))) &&
                al_truthy(&(xa_be_a64_peep_noreturn_trap_p(tgt))) &&
                pairp(r1) &&
                al_eq(head(head(r1)), sym("brk"))) {
                if al_truthy(&(xa_be_a64_ccsw_setup_ok_p(reverse(setup_rev), None, None, None))) {
                    vec![sym("trap"), lbl, reverse(setup_rev), tgt, tail(r1), ins]
                } else {
                    None
                }
            } else if al_truthy(&(xa_be_a64_ccsw_cold_callee_p(tgt))) {
                let setup = reverse(setup_rev);
                if al_truthy(&(xa_be_a64_ccsw_setup_ok_p(setup, None, None, None))) {
                    xa_be_a64_ccsw_parse_cold_blk(lbl, r1, true, setup, ins, None, uses_fp, al_wrap((k + 1)))
                } else {
                    None
                }
            } else {
                None
            }
        } else if (al_truthy(&(seen_bl)) &&
            al_eq(op, sym("b")) &&
            al_truthy(&(xa_be_a64_peep_local_lbl_p(nth(1, ins))))) {
            vec![sym("cold"), lbl, setup_rev, nth(1, callee), reverse(post_rev), ins, uses_fp, r1, callee]
        } else if (al_truthy(&(seen_bl)) &&
            (ins == vec![sym("mov-rr"), 31, 29]) &&
            pairp(r1) &&
            (head(r1) == vec![sym("ldp-post"), 29, 30, 31, 2]) &&
            pairp(tail(r1)) &&
            (al_eq(head(nth(1, r1)), sym("ret")) ||
                (al_eq(head(nth(1, r1)), sym("b")) &&
                    (!(al_truthy(&(xa_be_a64_peep_local_lbl_p(nth(1, nth(1, r1)))))))))) {
            vec![
                sym("cold"),
                lbl,
                setup_rev,
                nth(1, callee),
                reverse(post_rev),
                nth(1, r1),
                uses_fp,
                tail(tail(r1)),
                callee
            ]
        } else if al_truthy(&({
            let __xar_case_k = op;
            if __xar_case_k == sym("bl") || __xar_case_k == sym("blr") || __xar_case_k == sym("br") || __xar_case_k == sym("b") || __xar_case_k == sym("b-far") || __xar_case_k == sym("bcond") || __xar_case_k == sym("bcond-far") || __xar_case_k == sym("cbz") || __xar_case_k == sym("cbz-far") || __xar_case_k == sym("cbnz") || __xar_case_k == sym("cbnz-far") || __xar_case_k == sym("tbz") || __xar_case_k == sym("tbz-far") || __xar_case_k == sym("tbnz") || __xar_case_k == sym("tbnz-far") || __xar_case_k == sym("ret") || __xar_case_k == sym("brk") || __xar_case_k == sym("svc") || __xar_case_k == sym("stp-pre") || __xar_case_k == sym("ldp-post") {
                true
            } else {
                None
            }
        })) {
            None
        } else if (!al_truthy(&(xa_be_a64_rcs_known_op_p(op)))) {
            None
        } else if (al_eq(op, sym("adr-lbl")) && al_truthy(&(xa_be_a64_peep_local_lbl_p(nth(2, ins))))) {
            None
        } else if (al_truthy(&(seen_bl)) &&
            al_eq(op, sym("ldur-x")) &&
            (nth(2, ins) == 29) &&
            (nth(1, ins) >= 19) &&
            (nth(1, ins) <= 25)) {
            xa_be_a64_ccsw_parse_cold_blk(lbl, r1, true, setup_rev, callee, post_rev, uses_fp, al_wrap((k + 1)))
        } else if (al_truthy(&(seen_bl)) &&
            al_eq(op, sym("ldp-off")) &&
            (nth(3, ins) == 29) &&
            (nth(1, ins) >= 19) &&
            (nth(1, ins) <= 25) &&
            (nth(2, ins) >= 19) &&
            (nth(2, ins) <= 25)) {
            xa_be_a64_ccsw_parse_cold_blk(lbl, r1, true, setup_rev, callee, post_rev, uses_fp, al_wrap((k + 1)))
        } else if al_truthy(&(xa_be_a64_rcs_uses_fp_sp_lr_p(ins))) {
            if (((al_eq(op, sym("stur-x")) || al_eq(op, sym("ldur-x"))) &&
                    (nth(2, ins) == 29) &&
                    (nth(3, ins) < -8) &&
                    (nth(1, ins) < 29)) ||
                ((al_eq(op, sym("stp-off")) || al_eq(op, sym("ldp-off"))) &&
                    (nth(3, ins) == 29) &&
                    (nth(4, ins) < -1) &&
                    (nth(1, ins) < 29) &&
                    (nth(2, ins) < 29))) {
                xa_be_a64_ccsw_parse_cold_blk(lbl, r1, seen_bl, (if al_truthy(&(seen_bl)) { setup_rev } else { cons(ins, setup_rev) }), callee, (if al_truthy(&(seen_bl)) { cons(ins, post_rev) } else { post_rev }), true, al_wrap((k + 1)))
            } else {
                None
            }
        } else {
            if ((!al_truthy(&(seen_bl))) &&
                (!(((xa_be_a64_peep_live_ud(ins, 0, 0, None) >> 29) & 66584576) == 0))) {
                None
            } else {
                xa_be_a64_ccsw_parse_cold_blk(lbl, r1, seen_bl, (if al_truthy(&(seen_bl)) { setup_rev } else { cons(ins, setup_rev) }), callee, (if al_truthy(&(seen_bl)) { cons(ins, post_rev) } else { post_rev }), uses_fp, al_wrap((k + 1)))
            }
        }
    }
}

/// Skip a canonical framed hot epilogue `0..8 cs restores; mov sp,x29; ldp x29,x30; (ret | b ext)`,
/// returning `(cons term-ins tail)` or nil.
pub fn xa_be_a64_ccsw_match_hot_epi(xs: Val, nrest: Val) -> Val {
    if xs.is_none() {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        if ((nrest < 8) &&
            al_eq(op, sym("ldur-x")) &&
            (nth(2, ins) == 29) &&
            (nth(3, ins) < 0) &&
            (nth(1, ins) >= 19) &&
            (nth(1, ins) <= 25)) {
            xa_be_a64_ccsw_match_hot_epi(tail(xs), al_wrap((nrest + 1)))
        } else if ((nrest < 8) &&
            al_eq(op, sym("ldp-off")) &&
            (nth(3, ins) == 29) &&
            (nth(4, ins) < 0) &&
            (nth(1, ins) >= 19) &&
            (nth(1, ins) <= 25) &&
            (nth(2, ins) >= 19) &&
            (nth(2, ins) <= 25)) {
            xa_be_a64_ccsw_match_hot_epi(tail(xs), al_wrap((nrest + 1)))
        } else if ((ins == vec![sym("mov-rr"), 31, 29]) &&
            pairp(tail(xs)) &&
            (nth(1, xs) == vec![sym("ldp-post"), 29, 30, 31, 2]) &&
            pairp(tail(tail(xs))) &&
            al_truthy(&({
                let tm = nth(2, xs);
                (
                    al_eq(head(tm), sym("ret")) ||
                    (al_eq(head(tm), sym("b")) && (!(al_truthy(&(xa_be_a64_peep_local_lbl_p(nth(1, tm)))))))
                )
            }))) {
            cons(nth(2, xs), tail(tail(tail(xs))))
        } else {
            None
        }
    }
}

/// Partition `rest` into hot items (ordinary insns + `'epi-term` stripped epilogues + `'cold-blk` specs),
/// returning `(list ok-p items-rev n-cold any-cold-fp)` or `(list nil nil 0 nil)`.
pub fn xa_be_a64_ccsw_partition(xs: Val, prev_term: Val, n_cold: Val, any_fp: Val, acc: Val) -> Val {
    if xs.is_none() {
        vec![((n_cold >= 1) && (n_cold <= 12)), reverse(acc), n_cold, any_fp]
    } else {
        let ins = head(xs);
        let op = head(ins);
        let r1 = tail(xs);
        if (!al_truthy(&(xa_be_a64_rcs_known_op_p(op)))) {
            vec![None, None, 0, None]
        } else if (al_eq(op, sym("blr")) ||
            al_eq(op, sym("br")) ||
            al_eq(op, sym("svc")) ||
            al_eq(op, sym("stp-pre")) ||
            al_eq(op, sym("ldp-post"))) {
            vec![None, None, 0, None]
        } else if (al_eq(op, sym("adr-lbl")) && al_truthy(&(xa_be_a64_peep_local_lbl_p(nth(2, ins))))) {
            vec![None, None, 0, None]
        } else if (al_truthy(&(prev_term)) &&
            al_eq(op, sym("lbl")) &&
            al_truthy(&(xa_be_a64_peep_local_lbl_p(nth(1, ins))))) {
            let cb = xa_be_a64_ccsw_parse_cold_blk(nth(1, ins), r1, None, None, None, None, None, 0);
            if (!cb.is_none()) {
                let is_trap = al_eq(nth(0, cb), sym("trap"));
                xa_be_a64_ccsw_partition((if al_truthy(&(is_trap)) { nth(4, cb) } else { nth(7, cb) }), true, (if al_truthy(&(is_trap)) { n_cold } else { al_wrap((n_cold + 1)) }), if al_truthy(&(any_fp)) {
                    any_fp
                } else {
                    (if (!al_truthy(&(is_trap))) { nth(6, cb) } else { None })
                }, cons(cb, acc))
            } else {
                xa_be_a64_ccsw_partition(r1, None, n_cold, any_fp, cons(ins, acc))
            }
        } else if al_eq(op, sym("bl")) {
            vec![None, None, 0, None]
        } else if al_truthy(&(xa_be_a64_rcs_uses_fp_sp_lr_p(ins))) {
            let ep = xa_be_a64_ccsw_match_hot_epi(xs, 0);
            if ep.is_none() {
                vec![None, None, 0, None]
            } else {
                xa_be_a64_ccsw_partition(tail(ep), true, n_cold, any_fp, cons(head(ep), acc))
            }
        } else {
            let pt = (
                al_eq(op, sym("b")) ||
                (al_eq(op, sym("b-far")) || (al_eq(op, sym("ret")) || al_eq(op, sym("brk"))))
            );
            xa_be_a64_ccsw_partition(r1, pt, n_cold, any_fp, cons(ins, acc))
        }
    }
}

/// Return the exact argument GPR bitmask for known cold slow-path runtime helpers, defaulting conservatively to 255 (`x0..x7`).
pub fn xa_be_a64_ccsw_rt_arg_mask(lbl: Val) -> Val {
    if (lbl == "rt_neg") {
        1
    } else if ((lbl == "rt_b_char_code_at") ||
        (lbl == "rt_b_vec_ref") ||
        (lbl == "rt_b_string_ref") ||
        (lbl == "rt_add2") ||
        (lbl == "rt_sub2") ||
        (lbl == "rt_mul2") ||
        (lbl == "rt_div2") ||
        (lbl == "rt_mod2") ||
        (lbl == "rt_add2_fold") ||
        (lbl == "rt_sub2_fold") ||
        (lbl == "rt_mul2_fold") ||
        (lbl == "rt_cmp") ||
        (lbl == "rt_b_lt") ||
        (lbl == "rt_b_gt") ||
        (lbl == "rt_b_le") ||
        (lbl == "rt_b_ge") ||
        (lbl == "rt_b_num_eq") ||
        (lbl == "rt_b_at")) {
        3
    } else if ((lbl == "rt_b_bytes_skip_ws") || (lbl == "rt_b_bytes_scan_atom")) {
        7
    } else if (lbl == "rt_b_bytes_find_byte") {
        15
    } else {
        255
    }
}

/// Collect the 29-bit mask of all GPRs touched across partitioned items (including call argument masks for cold `bl`s).
pub fn xa_be_a64_ccsw_items_mask(items: Val, call_use_m: Val, mask: Val) -> Val {
    if items.is_none() {
        mask
    } else {
        let it = head(items);
        let tag = head(it);
        if al_eq(tag, sym("trap")) {
            let m1 = xa_be_a64_ccsw_insns_mask(nth(2, it), call_use_m, mask);
            xa_be_a64_ccsw_items_mask(tail(items), call_use_m, (m1 | 1))
        } else if al_eq(tag, sym("cold")) {
            let m1 = xa_be_a64_ccsw_insns_mask(nth(2, it), call_use_m, mask);
            let cm = if ((!call_use_m.is_none()) && call_use_m.contains_key(nth(3, it))) {
                {
                    let v = call_use_m.get(nth(3, it));
                    if pairp(v) {
                        head(v)
                    } else {
                        v
                    }
                }
            } else {
                xa_be_a64_ccsw_rt_arg_mask(nth(3, it))
            };
            let m2 = xa_be_a64_ccsw_insns_mask(nth(4, it), call_use_m, (m1 | (cm | 1)));
            xa_be_a64_ccsw_items_mask(tail(items), call_use_m, m2)
        } else {
            let ud = xa_be_a64_peep_live_ud(it, 0, 0, call_use_m);
            let m1 = (mask | ((ud & 536870911) | (ud >> 29)));
            xa_be_a64_ccsw_items_mask(tail(items), call_use_m, m1)
        }
    }
}

/// Accumulate 29-bit touched GPR mask over a flat instruction list.
pub fn xa_be_a64_ccsw_insns_mask(xs: Val, call_use_m: Val, mask: Val) -> Val {
    if xs.is_none() {
        mask
    } else {
        let ud = xa_be_a64_peep_live_ud(head(xs), 0, 0, call_use_m);
        let m1 = (mask | ((ud & 536870911) | (ud >> 29)));
        xa_be_a64_ccsw_insns_mask(tail(xs), call_use_m, m1)
    }
}

/// Collect leading entry copies `(mov-rr cs arg_r)` (stopping on duplicate `cs`) at start of
/// `items`, returning `(cons entry-copy-alist remaining-items)`.
pub fn xa_be_a64_ccsw_entry_copies(items: Val, acc: Val) -> Val {
    if items.is_none() {
        cons(reverse(acc), None)
    } else {
        let it = head(items);
        if (al_eq(head(it), sym("mov-rr")) &&
            (nth(1, it) >= 19) &&
            (nth(1, it) <= 25) &&
            (nth(2, it) >= 0) &&
            (nth(2, it) <= 7) &&
            (xa_be_a64_peep_al_get(nth(1, it), acc)).is_none()) {
            xa_be_a64_ccsw_entry_copies(tail(items), cons(cons(nth(1, it), nth(2, it)), acc))
        } else {
            cons(reverse(acc), items)
        }
    }
}

/// Extract sorted list of callee-saved GPR ids `19..25` present in 29-bit mask `m`.
pub fn xa_be_a64_ccsw_cs_list(m: Val, r: Val, acc: Val) -> Val {
    if (r > 25) {
        reverse(acc)
    } else if (!((m & al_wrap((1 << (r & 63)))) == 0)) {
        xa_be_a64_ccsw_cs_list(m, al_wrap((r + 1)), cons(r, acc))
    } else {
        xa_be_a64_ccsw_cs_list(m, al_wrap((r + 1)), acc)
    }
}

/// Bitmask of non-`x0` argument registers (`x1..x7`) read by leading entry copies in `ec-al`.
// local
fn xa_be_a64_ccsw_ec_src_mask(ec_al: Val, m: Val) -> Val {
    if ec_al.is_none() {
        m
    } else {
        let r = tail(head(ec_al));
        xa_be_a64_ccsw_ec_src_mask(tail(ec_al), (if (r >= 1) { (m | al_wrap((1 << (r & 63)))) } else { m }))
    }
}

/// Pass 1 of register assignment: coalesce `cs -> ec` (`1 <= ec <= 7`, dropped as a NOP) when untouched in `rest-mask`.
// local
fn xa_be_a64_ccsw_assign_prefs(cs_list: Val, ec_al: Val, rest_mask: Val, used_m: Val, remap_m: Val) -> Val {
    if cs_list.is_none() {
        cons(used_m, remap_m)
    } else {
        let cs = head(cs_list);
        let ec = xa_be_a64_peep_al_get(cs, ec_al);
        let ok = ((!ec.is_none()) && ((ec >= 1) && (((rest_mask | used_m) & al_wrap((1 << (ec & 63)))) == 0)));
        xa_be_a64_ccsw_assign_prefs(tail(cs_list), ec_al, rest_mask, (if al_truthy(&(ok)) { (used_m | al_wrap((1 << (ec & 63)))) } else { used_m }), (if al_truthy(&(ok)) { map_put(remap_m, cs, ec) } else { remap_m }))
    }
}

/// Pass 2 of register assignment: allocate distinct caller-saved GPRs avoiding `forbid-m` (body + entry-copy sources).
// local
fn xa_be_a64_ccsw_assign_rest(cs_list: Val, forbid_m: Val, used_m: Val, remap_m: Val) -> Val {
    if cs_list.is_none() {
        remap_m
    } else if remap_m.contains_key(head(cs_list)) {
        xa_be_a64_ccsw_assign_rest(tail(cs_list), forbid_m, used_m, remap_m)
    } else {
        let tr = xa_be_a64_rcs_pick_free(
            (forbid_m | used_m),
            vec![9, 10, 11, 12, 13, 14, 15, 8, 7, 6, 5, 4, 3, 2, 1]
        );
        if (tr < 0) {
            None
        } else {
            xa_be_a64_ccsw_assign_rest(tail(cs_list), forbid_m, (used_m | al_wrap((1 << (tr & 63)))), map_put(remap_m, head(cs_list), tr))
        }
    }
}

/// Assign distinct unused caller-saved GPRs (`x9..x15, x8..x1`, never `x0`) to each `cs` in `cs-list`,
/// coalescing self-moves first and keeping fallback targets disjoint from entry-copy source regs. Returns `remap-m` or nil.
pub fn xa_be_a64_ccsw_assign(cs_list: Val, ec_al: Val, rest_mask: Val, used_m: Val, remap_m: Val) -> Val {
    let p1 = xa_be_a64_ccsw_assign_prefs(cs_list, ec_al, rest_mask, used_m, remap_m);
    xa_be_a64_ccsw_assign_rest(cs_list, (rest_mask | xa_be_a64_ccsw_ec_src_mask(ec_al, 0)), head(p1), tail(p1))
}

/// Compute `live_after_bl` for every cold block label in `rest` via exact 29-bit liveness; returns `cold-live-m` or nil
/// if any callee-saved reg is live at entry or any caller-saved `x1..x17` is live across a cold `bl`.
pub fn xa_be_a64_ccsw_solve_cold_lives(rest: Val, cs_mask: Val, cs_off_m: Val, cold_lbl_m: Val, call_use_m: Val, raw_mv_p: Val) -> Val {
    let ir_m = xa_be_a64_rcs_mask_sr(rest, cs_off_m, None);
    let sp = xa_be_a64_rcs_split_blks_ex(
        ir_m,
        0,
        None,
        None,
        None,
        0,
        0,
        cs_mask,
        call_use_m,
        raw_mv_p,
        HashMap::new(),
        None
    );
    let rev_blks = head(sp);
    let lbl_m = tail(sp);
    if rev_blks.is_none() {
        None
    } else {
        let lin_m = xa_be_a64_rcs_live_solve(rev_blks, lbl_m, HashMap::new(), cs_mask, call_use_m, 12);
        if lin_m.is_none() {
            None
        } else {
            let e0 = lin_m.get(0);
            if (!(((if e0.is_none() { 0 } else { e0 }) & cs_mask) == 0)) {
                None
            } else {
                xa_be_a64_ccsw_extract_bl_lives(rev_blks, lbl_m, lin_m, cs_mask, cold_lbl_m, call_use_m, HashMap::new())
            }
        }
    }
}

/// Walk one reversed cold block backward from `lout` to find the exact 29-bit mask live immediately after its `bl`.
pub fn xa_be_a64_ccsw_find_bl_live(rev_insns: Val, live: Val, call_use_m: Val) -> Val {
    if rev_insns.is_none() {
        None
    } else {
        let ins = head(rev_insns);
        let op = head(ins);
        if al_eq(op, sym("bl")) {
            live
        } else if (al_eq(op, sym("ldp-post")) || (ins == vec![sym("mov-rr"), 31, 29])) {
            xa_be_a64_ccsw_find_bl_live(tail(rev_insns), live, call_use_m)
        } else {
            let ud = xa_be_a64_peep_live_ud(ins, 469766143, 469762049, call_use_m);
            let nlive = ((live & (536870911 ^ (ud >> 29))) | (ud & 536870911));
            xa_be_a64_ccsw_find_bl_live(tail(rev_insns), nlive, call_use_m)
        }
    }
}

/// Extract `L_cold -> live_after_bl` for all cold call blocks, failing closed if any `x1..x17` (`262142`) is live after `bl`.
pub fn xa_be_a64_ccsw_extract_bl_lives(rev_blks: Val, lbl_m: Val, lin_m: Val, cs_mask: Val, cold_lbl_m: Val, call_use_m: Val, acc: Val) -> Val {
    if rev_blks.is_none() {
        acc
    } else {
        let blk = head(rev_blks);
        let rins = nth(1, blk);
        let fwd0 = reverse(rins);
        let lbl = (if (pairp(fwd0) && al_eq(head(head(fwd0)), sym("lbl"))) { nth(1, head(fwd0)) } else { None });
        if ((!lbl.is_none()) && cold_lbl_m.contains_key(lbl)) {
            let bid = nth(0, blk);
            let lout = xa_be_a64_rcs_blk_live_out(
                nth(4, blk),
                nth(5, blk),
                nth(6, blk),
                al_wrap((bid + 1)),
                lbl_m,
                lin_m,
                cs_mask,
                call_use_m
            );
            let bl_live = xa_be_a64_ccsw_find_bl_live(rins, lout, call_use_m);
            if (bl_live.is_none() || (!((bl_live & 262142) == 0))) {
                None
            } else {
                xa_be_a64_ccsw_extract_bl_lives(tail(rev_blks), lbl_m, lin_m, cs_mask, cold_lbl_m, call_use_m, map_put(acc, lbl, bl_live))
            }
        } else {
            xa_be_a64_ccsw_extract_bl_lives(tail(rev_blks), lbl_m, lin_m, cs_mask, cold_lbl_m, call_use_m, acc)
        }
    }
}

/// Collect local labels of all `'cold` specs into a lookup set.
pub fn xa_be_a64_ccsw_cold_lbl_set(items: Val, m: Val) -> Val {
    if items.is_none() {
        m
    } else {
        let it = head(items);
        xa_be_a64_ccsw_cold_lbl_set(tail(items), (if al_eq(head(it), sym("cold")) { map_put(m, nth(1, it), true) } else { m }))
    }
}

/// Build a list of `(cons remapped-reg slot-off)` for live regs in `cs-list` starting at `off0` (stepping by -8).
pub fn xa_be_a64_ccsw_slot_pairs(cs_list: Val, live_m: Val, remap_m: Val, off: Val, acc: Val) -> Val {
    if cs_list.is_none() {
        cons(reverse(acc), off)
    } else {
        let r = head(cs_list);
        if (!((live_m & al_wrap((1 << (r & 63)))) == 0)) {
            xa_be_a64_ccsw_slot_pairs(tail(cs_list), live_m, remap_m, al_wrap((off - 8)), cons(cons(remap_m.get(r), off), acc))
        } else {
            xa_be_a64_ccsw_slot_pairs(tail(cs_list), live_m, remap_m, off, acc)
        }
    }
}

/// Emit `(stur-x r 29 off)` for every `(r . off)` pair onto reversed accumulator `acc`.
pub fn xa_be_a64_ccsw_emit_saves(pairs: Val, acc: Val) -> Val {
    if pairs.is_none() {
        acc
    } else {
        let p = head(pairs);
        xa_be_a64_ccsw_emit_saves(tail(pairs), cons(vec![sym("stur-x"), head(p), 29, tail(p)], acc))
    }
}

/// Emit `(ldur-x r 29 off)` for every `(r . off)` pair onto reversed accumulator `acc`.
pub fn xa_be_a64_ccsw_emit_loads(pairs: Val, acc: Val) -> Val {
    if pairs.is_none() {
        acc
    } else {
        let p = head(pairs);
        xa_be_a64_ccsw_emit_loads(tail(pairs), cons(vec![sym("ldur-x"), head(p), 29, tail(p)], acc))
    }
}

/// Emit `k` nil initializations `(stur-x 16 29 off)` starting at `off` (stepping by -8) onto reversed `acc`.
pub fn xa_be_a64_ccsw_emit_nils(k: Val, off: Val, acc: Val) -> Val {
    if (k <= 0) {
        acc
    } else {
        xa_be_a64_ccsw_emit_nils(al_wrap((k - 1)), al_wrap((off - 8)), cons(vec![sym("stur-x"), 16, 29, off], acc))
    }
}

/// Substitute `remap-m` across a forward instruction list onto reversed accumulator `acc` (dropping self-moves).
pub fn xa_be_a64_ccsw_subst_list(xs: Val, remap_m: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        let rw = xa_be_a64_rcs_subst_ins(head(xs), remap_m);
        xa_be_a64_ccsw_subst_list(tail(xs), remap_m, (if al_eq(rw, sym("drop")) { acc } else { cons(rw, acc) }))
    }
}

/// Emit one Case-A cold-call bridge block (with counted GC header/nil-fills when `counted-p`) onto reversed `acc`.
pub fn xa_be_a64_ccsw_emit_bridge_a(cb: Val, fr: Val, cs_gc: Val, cs_raw: Val, remap_m: Val, live_after: Val, acc: Val) -> Val {
    let lbl = nth(1, cb);
    let setup = nth(2, cb);
    let callee = nth(3, cb);
    let post = nth(4, cb);
    let term = nth(5, cb);
    let counted_p = xa_be_a64_fr_counted_p(fr);
    let n_tot = (if al_truthy(&(counted_p)) { xa_be_a64_fr_n_tot(fr) } else { 0 });
    let gc_pr = if al_truthy(&(counted_p)) {
        xa_be_a64_ccsw_slot_pairs(cs_gc, live_after, remap_m, -16, None)
    } else {
        cons(None, -16)
    };
    let gc_saves = head(gc_pr);
    let n_gc_used = xa_list_len(gc_saves);
    let n_nil = (if al_truthy(&(counted_p)) { al_wrap((n_tot - n_gc_used)) } else { 0 });
    let raw_off0 = al_wrap((-16 - al_wrap((8 * n_tot))));
    let raw_pr = xa_be_a64_ccsw_slot_pairs(cs_raw, live_after, remap_m, raw_off0, None);
    let raw_saves = head(raw_pr);
    let tot_slots = al_wrap((n_tot + xa_list_len(raw_saves)));
    let frame_sz = xa_be_a64_align_up(al_wrap((8 + al_wrap((8 * tot_slots)))), 16);
    let a0 = cons(
        vec![sym("sub-i"), 31, 31, frame_sz],
        cons(
            vec![sym("mov-rr"), 29, 31],
            cons(vec![sym("stp-pre"), 29, 30, 31, -2], cons(vec![sym("lbl"), lbl], acc))
        )
    );
    let a1 = if (n_tot > 0) {
        cons(vec![sym("stur-x"), 16, 29, -8], cons(vec![sym("movz"), 16, n_tot, 0], a0))
    } else {
        cons(vec![sym("stur-x"), 31, 29, -8], a0)
    };
    let a2 = xa_be_a64_ccsw_emit_saves(gc_saves, a1);
    let __th_1 = if (n_nil > 0) {
        xa_be_a64_ccsw_emit_nils(n_nil, tail(gc_pr), cons(vec![sym("movz"), 16, 7, 0], a2))
    } else {
        a2
    };
    let __th_2 = xa_be_a64_ccsw_emit_saves(raw_saves, __th_1);
    let __th_3 = xa_be_a64_ccsw_subst_list(setup, remap_m, __th_2);
    let __th_4 = cons(xa_be_a64_ccsw_bl(cb, 8), __th_3);
    let __th_5 = xa_be_a64_ccsw_emit_loads(gc_saves, __th_4);
    let __th_6 = xa_be_a64_ccsw_emit_loads(raw_saves, __th_5);
    let __th_7 = xa_be_a64_ccsw_subst_list(post, remap_m, __th_6);
    let __th_8 = cons(vec![sym("mov-rr"), 31, 29], __th_7);
    let __th_9 = cons(vec![sym("ldp-post"), 29, 30, 31, 2], __th_8);
    cons(term, __th_9)
}

/// The call instruction of cold-block spec `cb`: its original object (element `k`) when kept, else a fresh
/// `bl callee` (the dump evidence binds calls by object identity).
pub fn xa_be_a64_ccsw_bl(cb: Val, k: Val) -> Val {
    let o = (if (xa_list_len(cb) > k) { nth(k, cb) } else { None });
    if pairp(o) {
        o
    } else {
        vec![sym("bl"), nth(3, cb)]
    }
}

/// Emit all partitioned hot items and cold bridges onto reversed accumulator `acc`.
pub fn xa_be_a64_ccsw_emit_items(items: Val, fr: Val, pro: Val, any_fp: Val, cs_gc: Val, cs_raw: Val, remap_m: Val, cold_live_m: Val, acc: Val) -> Val {
    if items.is_none() {
        reverse(acc)
    } else {
        let it = head(items);
        let tag = head(it);
        if al_eq(tag, sym("trap")) {
            let a0 = xa_be_a64_ccsw_subst_list(nth(2, it), remap_m, cons(vec![sym("lbl"), nth(1, it)], acc));
            let a1 = cons(
                vec![sym("brk"), 0],
                cons(
                    xa_be_a64_ccsw_bl(it, 5),
                    cons(vec![sym("mov-rr"), 29, 31], cons(vec![sym("stp-pre"), 29, 30, 31, -2], a0))
                )
            );
            xa_be_a64_ccsw_emit_items(tail(items), fr, pro, any_fp, cs_gc, cs_raw, remap_m, cold_live_m, a1)
        } else if al_eq(tag, sym("cold")) {
            if al_truthy(&(any_fp)) {
                let a0 = xa_rev_prepend(pro, cons(vec![sym("lbl"), nth(1, it)], acc));
                let a1 = xa_rev_prepend(nth(2, it), a0);
                let a2 = cons(xa_be_a64_ccsw_bl(it, 8), a1);
                let a3 = xa_rev_prepend(nth(4, it), a2);
                let a4 = cons(nth(5, it), cons(vec![sym("ldp-post"), 29, 30, 31, 2], cons(vec![sym("mov-rr"), 31, 29], a3)));
                xa_be_a64_ccsw_emit_items(tail(items), fr, pro, any_fp, cs_gc, cs_raw, remap_m, cold_live_m, a4)
            } else {
                let a1 = xa_be_a64_ccsw_emit_bridge_a(it, fr, cs_gc, cs_raw, remap_m, cold_live_m.get(nth(1, it)), acc);
                xa_be_a64_ccsw_emit_items(tail(items), fr, pro, any_fp, cs_gc, cs_raw, remap_m, cold_live_m, a1)
            }
        } else {
            let rw = (if (remap_m.len() == 0) { it } else { xa_be_a64_rcs_subst_ins(it, remap_m) });
            xa_be_a64_ccsw_emit_items(tail(items), fr, pro, any_fp, cs_gc, cs_raw, remap_m, cold_live_m, (if al_eq(rw, sym("drop")) { acc } else { cons(rw, acc) }))
        }
    }
}

/// Cold-call frameless hot-path shrink-wrapping: when a framed function's ONLY calls are cold slow-path runtime helpers
/// (`rt_b_vec_ref`, `rt_b_char_code_at`, `rt_alloc`, `rt_add2`, etc.) or noreturn traps and its hot path uses zero
/// stack slots, strip the function prologue/epilogue completely, remap callee-saved `x19..x25` into free caller-saved
/// GPRs on the hot path, and materialize counted GC-safe bridge frames strictly inside each cold call block.
pub fn xa_be_a64_cold_call_sw_ex(ir: Val, fr: Val, clo_self_vids: Val, has_fp_get_p: Val, call_use_m: Val, raw_mv_p: Val, cmod: Val) -> Val {
    if (ir.is_none() ||
        al_truthy(&(xa_be_a64_fr_frameless_p(fr))) ||
        (!xa_be_a64_fr_prof_fid(fr).is_none()) ||
        al_truthy(&(xa_be_a64_fr_has_simd(fr))) ||
        (!xa_be_a64_fr_saved_fpsave(fr).is_none()) ||
        (xa_be_a64_fr_alloca_base(fr) < 0) ||
        al_truthy(&(has_fp_get_p)) ||
        al_truthy(&(xa_cmod_sandbox_p(cmod))) ||
        (xa_be_a64_fr_tot_below(fr) > 4095) ||
        (xa_be_a64_fr_n_tot(fr) > 24)) {
        ir
    } else {
        let sp = xa_be_a64_sw_split_pro(ir, 0, None, None, None, None, 0, 0);
        if (sp.is_none() || (!(nth(3, sp) == 0))) {
            ir
        } else {
            let pre_pro = nth(0, sp);
            let pro = nth(1, sp);
            let rest = nth(2, sp);
            let part = xa_be_a64_ccsw_partition(rest, None, 0, None, None);
            let ue1617 = if al_truthy(&(nth(0, part))) {
                al_or(xa_be_a64_peep_reg_ue_p(rest, 16, true), || xa_be_a64_peep_reg_ue_p(rest, 17, true))
            } else {
                true
            };
            if (al_truthy(&(ue1617)) || (!(al_truthy(&(nth(0, part)))))) {
                ir
            } else {
                let items = nth(1, part);
                let any_fp = nth(3, part);
                let all_mask = xa_be_a64_ccsw_items_mask(items, call_use_m, 0);
                let cs_used = xa_be_a64_ccsw_cs_list(all_mask, 19, None);
                if (al_truthy(&(any_fp)) && (!cs_used.is_none())) {
                    ir
                } else if cs_used.is_none() {
                    xa_append_fast(
                        pre_pro,
                        xa_be_a64_ccsw_emit_items(items, fr, pro, any_fp, None, None, HashMap::new(), HashMap::new(), None)
                    )
                } else {
                    let counted_p = xa_be_a64_fr_counted_p(fr);
                    let cs_gc = if al_truthy(&(counted_p)) {
                        xa_be_a64_ccsw_cs_list((all_mask & 7864320), 19, None)
                    } else {
                        None
                    };
                    let cs_raw = if al_truthy(&(counted_p)) {
                        xa_be_a64_ccsw_cs_list((all_mask & 58720256), 23, None)
                    } else {
                        cs_used
                    };
                    let ec_pr = xa_be_a64_ccsw_entry_copies(items, None);
                    let rest_mask = xa_be_a64_ccsw_items_mask(tail(ec_pr), call_use_m, (if pairp(clo_self_vids) { 512 } else { 0 }));
                    let remap_m = if (al_truthy(&(counted_p)) && (xa_list_len(cs_gc) > xa_be_a64_fr_n_tot(fr))) {
                        None
                    } else {
                        xa_be_a64_ccsw_assign(cs_used, head(ec_pr), rest_mask, 0, HashMap::new())
                    };
                    if remap_m.is_none() {
                        ir
                    } else {
                        let raw_offs = xa_append_fast(xa_be_a64_fr_saved_raw_offs(fr), xa_be_a64_fr_saved_rawsave(fr));
                        let sb = xa_be_a64_rcs_build_saved(raw_offs, None, HashMap::new(), 0);
                        let cs_off_m = nth(1, sb);
                        let cs_mask = (all_mask & 66584576);
                        let cold_lbl_m = xa_be_a64_ccsw_cold_lbl_set(items, HashMap::new());
                        let cold_live_m = xa_be_a64_ccsw_solve_cold_lives(rest, cs_mask, cs_off_m, cold_lbl_m, call_use_m, raw_mv_p);
                        if cold_live_m.is_none() {
                            ir
                        } else {
                            xa_append_fast(
                                pre_pro,
                                xa_be_a64_ccsw_emit_items(items, fr, pro, None, cs_gc, cs_raw, remap_m, cold_live_m, None)
                            )
                        }
                    }
                }
            }
        }
    }
}

/// Legacy wrapper for `xa-be-a64-cold-call-sw-ex` (`raw-mv-p = nil`).
pub fn xa_be_a64_cold_call_sw(ir: Val, fr: Val, clo_self_vids: Val, has_fp_get_p: Val, call_use_m: Val, cmod: Val) -> Val {
    xa_be_a64_cold_call_sw_ex(ir, fr, clo_self_vids, has_fp_get_p, call_use_m, None, cmod)
}

/// Early-exit AArch64 prologue shrink-wrapping: hoists pure entry checks, temp-renamed checks (`x10..x15, x8`),
/// framed-target prefix branches, direct/1-hop-split/2-way/inverted-split early exits, and pure entry loops above
/// `stp x29, x30, [sp, #-16]!` while keeping exact 16-byte `sp` alignment and `BTBL` backtraces on trap stubs.
pub fn xa_be_a64_shrink_wrap(ir: Val, fr: Val, noguard_p: Val, has_fp_get_p: Val, cmod: Val) -> Val {
    if (ir.is_none() ||
        al_truthy(&(xa_be_a64_fr_frameless_p(fr))) ||
        (!xa_be_a64_fr_prof_fid(fr).is_none()) ||
        (xa_be_a64_fr_alloca_base(fr) < 0) ||
        al_truthy(&(has_fp_get_p)) ||
        al_truthy(&(xa_cmod_sandbox_p(cmod)))) {
        cons(ir, cmod)
    } else {
        let sp = xa_be_a64_sw_split_pro(ir, 0, None, None, None, None, 0, 0);
        if sp.is_none() {
            cons(ir, cmod)
        } else {
            let pre_pro = nth(0, sp);
            let pro = nth(1, sp);
            let rest = nth(2, sp);
            let spill_m = nth(3, sp);
            let forbid_wm = (536608768 | spill_m);
            let pro_len = xa_list_len(pro);
            let allow_split = (pro_len <= 16);
            let may_ploop = if (spill_m == 0) {
                if al_truthy(&(allow_split)) {
                    if pairp(rest) {
                        if al_eq(head(head(rest)), sym("lbl")) {
                            xa_be_a64_peep_local_lbl_p(head(tail(head(rest))))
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
            };
            let ploop_sc = if al_truthy(&(may_ploop)) {
                {
                    let hdr = head(tail(head(rest)));
                    xa_be_a64_sw_scan_pure_loop(tail(rest), hdr, 0, map_put(HashMap::new(), hdr, true), None, vec![head(rest)])
                }
            } else {
                None
            };
            let cand_m = if (!ploop_sc.is_none()) {
                None
            } else {
                xa_be_a64_sw_prefix_cands(rest, HashMap::new(), HashMap::new(), forbid_wm, None, None, None, None)
            };
            if (ploop_sc.is_none() && cand_m.is_none()) {
                cons(ir, cmod)
            } else {
                let epi_lbl_m = xa_be_a64_sw_collect_epi_lbls(rest, HashMap::new());
                let all_exit_m = xa_be_a64_sw_collect_all_exits(rest, epi_lbl_m, HashMap::new());
                let ex2_m = if al_truthy(&(allow_split)) {
                    xa_be_a64_sw_collect_exit2s(rest, all_exit_m, epi_lbl_m, all_exit_m)
                } else {
                    all_exit_m
                };
                let ue1617 = xa_be_a64_peep_regs1617_ue_loop(rest, None, None, 0);
                let x16_ok = ((ue1617 & 1) == 0);
                let x17_ok = ((ue1617 & 2) == 0);
                let ploop = if (!ploop_sc.is_none()) {
                    xa_be_a64_sw_try_pure_loop(pre_pro, pro, rest, ex2_m, x16_ok, x17_ok, cmod)
                } else {
                    None
                };
                if (!ploop.is_none()) {
                    ploop
                } else {
                    let cand_m1 = if cand_m.is_none() {
                        xa_be_a64_sw_prefix_cands(rest, HashMap::new(), HashMap::new(), forbid_wm, None, None, None, None)
                    } else {
                        cand_m
                    };
                    if cand_m1.is_none() {
                        cons(ir, cmod)
                    } else {
                        let es = xa_be_a64_sw_scan_exits(
                            rest,
                            rest,
                            cand_m1,
                            epi_lbl_m,
                            ex2_m,
                            allow_split,
                            x16_ok,
                            x17_ok,
                            None,
                            HashMap::new(),
                            HashMap::new(),
                            HashMap::new()
                        );
                        let clean_m = nth(0, es);
                        let ref_m = nth(1, es);
                        let fall_m = nth(2, es);
                        if (clean_m.len() == 0) {
                            cons(ir, cmod)
                        } else {
                            let st = vec![rest, clean_m, allow_split, x16_ok, x17_ok, pro_len];
                            let cut = xa_be_a64_sw_scan_prefix_r6(
                                rest,
                                st,
                                HashMap::new(),
                                HashMap::new(),
                                None,
                                forbid_wm,
                                0,
                                0,
                                None,
                                0,
                                None,
                                None,
                                None,
                                None,
                                None
                            );
                            if cut.is_none() {
                                cons(ir, cmod)
                            } else {
                                let restores = nth(1, cut);
                                let rem0 = nth(2, cut);
                                let join_lbl = nth(3, cut);
                                let join_orig = nth(4, cut);
                                let rem_lbl = (if (pairp(rem0) && al_eq(head(head(rem0)), sym("lbl"))) { nth(1, head(rem0)) } else { None });
                                let flp = (if (!rem_lbl.is_none()) { xa_cmod_label(".Lswf_", cmod) } else { cons(None, cmod) });
                                let fall_lbl = head(flp);
                                let cmod0 = tail(flp);
                                let rw = xa_be_a64_sw_rewrite_pfx(reverse(nth(0, cut)), pro, rem_lbl, fall_lbl, restores, rest, HashMap::new(), HashMap::new(), cmod0, None, None);
                                let pfx_rw = nth(0, rw);
                                let stubs = nth(1, rw);
                                let href_m = nth(2, rw);
                                let cmod1 = nth(3, rw);
                                let pro_with_fl = (if fall_lbl.is_none() { pro } else { cons(vec![sym("lbl"), fall_lbl], pro) });
                                let restores1 = xa_be_a64_sw_prune_restores(restores, rem0, None);
                                if (!join_lbl.is_none()) {
                                    let lp = xa_cmod_label(".Lswb_", cmod1);
                                    let blbl = head(lp);
                                    let cmod2 = tail(lp);
                                    let tail0 = (if stubs.is_none() { rem0 } else { xa_append_fast(rem0, stubs) });
                                    let after_pro = xa_append_fast(
                                        restores1,
                                        cons(vec![sym("b"), blbl], xa_append_fast(join_orig, cons(vec![sym("lbl"), blbl], tail0)))
                                    );
                                    let ir1 = xa_append_fast(pre_pro, xa_append_fast(pfx_rw, xa_append_fast(pro_with_fl, after_pro)));
                                    cons(ir1, cmod2)
                                } else {
                                    let dead_m = xa_be_a64_sw_dead_lbls(map_keys(href_m), href_m, ref_m, fall_m, clean_m, HashMap::new());
                                    let rem1 = (if (dead_m.len() > 0) { xa_be_a64_sw_drop_dead_exits(rem0, dead_m, None, None) } else { rem0 });
                                    let tail_2 = (if stubs.is_none() { rem1 } else { xa_append_fast(rem1, stubs) });
                                    let body1 = (if restores1.is_none() { tail_2 } else { xa_append_fast(restores1, tail_2) });
                                    let ir1 = xa_append_fast(pre_pro, xa_append_fast(pfx_rw, xa_append_fast(pro_with_fl, body1)));
                                    cons(ir1, cmod1)
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

/// Allocate one direct string alias label (`xjtb_*`) for an edge-copy-free jump-table target block.
pub fn xa_be_a64_jtbl_reg_bref(bref0: Val, air_fn: Val, ctx0: Val, jmap: Val, cmod: Val) -> Val {
    let bjoin_m = al_at(ctx0, 9);
    let bref = (if bjoin_m.is_none() { bref0 } else { xa_be_a64_resolve_bref(bref0, bjoin_m, 6) });
    let dst_bid = (al_at(ctx0, 7)).get(xa_air_v_op_arg1(bref));
    if (dst_bid.is_none() ||
        jmap.contains_key(dst_bid) ||
        al_truthy(&(xa_be_a64_edge_has_const_p(xa_air_v_op_arg2(bref)))) ||
        pairp(xa_be_a64_bref_edge_movs(bref, air_fn, ctx0))) {
        cons(jmap, cmod)
    } else {
        let lp = xa_cmod_next_id(cmod);
        let cm1 = tail(lp);
        let lbl = xa_obj_sym("xjtb_", head(lp), cm1);
        cons(map_put(jmap, dst_bid, lbl), cm1)
    }
}

/// Register direct jump-table block labels for all arms of one dense switch.
pub fn xa_be_a64_jtbl_reg_arms(arms: Val, air_fn: Val, ctx0: Val, jmap: Val, cmod: Val) -> Val {
    if arms.is_none() {
        cons(jmap, cmod)
    } else {
        let r = xa_be_a64_jtbl_reg_bref(xa_air_v_op_arg2(head(arms)), air_fn, ctx0, jmap, cmod);
        xa_be_a64_jtbl_reg_arms(tail(arms), air_fn, ctx0, head(r), tail(r))
    }
}

/// Scan a function's blocks once to assign direct string labels to edge-copy-free jump-table target blocks.
pub fn xa_be_a64_collect_jtbl_blks(blks: Val, i: Val, n: Val, air_fn: Val, ctx0: Val, jmap: Val, cmod: Val) -> Val {
    if (i >= n) {
        cons(jmap, cmod)
    } else {
        let blk = xa_air_v_blk_at(blks, i);
        let tm = xa_air_blk_term(blk);
        if ((!tm.is_none()) && (xa_be_a64_op_str(xa_air_term_op(tm)) == "switch")) {
            let jinfo = xa_be_a64_switch_jtbl_info_fn(air_fn, xa_air_term_args(tm), xa_air_fn_valtbl(air_fn));
            if jinfo.is_none() {
                xa_be_a64_collect_jtbl_blks(blks, al_wrap((i + 1)), n, air_fn, ctx0, jmap, cmod)
            } else {
                let r1 = xa_be_a64_jtbl_reg_bref(nth(5, jinfo), air_fn, ctx0, jmap, cmod);
                let r2 = xa_be_a64_jtbl_reg_arms(nth(4, jinfo), air_fn, ctx0, head(r1), tail(r1));
                xa_be_a64_collect_jtbl_blks(blks, al_wrap((i + 1)), n, air_fn, ctx0, head(r2), tail(r2))
            }
        } else {
            xa_be_a64_collect_jtbl_blks(blks, al_wrap((i + 1)), n, air_fn, ctx0, jmap, cmod)
        }
    }
}

/// Scan emitted block order for cold single-GPR 0-FP `ret` blocks that can share a framed epilogue
/// without adding branches to any hot return path. Returns `(host-bid . cold-map)` or nil.
pub fn xa_be_a64_find_shared_epi(ord: Val, blks: Val, rets: Val, valtbl: Val, hot_bid: Val, first_cold: Val, cold_m: Val) -> Val {
    if ord.is_none() {
        let host = (if (!hot_bid.is_none()) { hot_bid } else { first_cold });
        let nc = cold_m.len();
        if ((!host.is_none()) && (((!hot_bid.is_none()) && (nc >= 1)) || (nc >= 2))) {
            cons(host, cold_m)
        } else {
            None
        }
    } else {
        let bid = head(ord);
        let blk = xa_air_v_blk_at(blks, bid);
        let tm = xa_air_blk_term(blk);
        if ((!tm.is_none()) && (xa_be_a64_op_str(xa_air_term_op(tm)) == "ret")) {
            let part = xa_be_a64_partition_ret_args(xa_air_term_args(tm), rets, valtbl, None, None);
            if (tail(part).is_none() && (xa_list_len(head(part)) <= 1)) {
                let cold_p = xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold");
                if al_truthy(&(cold_p)) {
                    xa_be_a64_find_shared_epi(tail(ord), blks, rets, valtbl, hot_bid, (if first_cold.is_none() { bid } else { first_cold }), map_put(cold_m, bid, true))
                } else {
                    xa_be_a64_find_shared_epi(tail(ord), blks, rets, valtbl, (if hot_bid.is_none() { bid } else { hot_bid }), first_cold, cold_m)
                }
            } else {
                xa_be_a64_find_shared_epi(tail(ord), blks, rets, valtbl, hot_bid, first_cold, cold_m)
            }
        } else {
            xa_be_a64_find_shared_epi(tail(ord), blks, rets, valtbl, hot_bid, first_cold, cold_m)
        }
    }
}

/// Emit one function's prologue, entry parameter setup, lowered blocks, shared cold epilogue, and cold stubs.
pub fn xa_be_a64_emit_fn_body_ex(air_l_fn: Val, ra_res: Val, loc_map: Val, vmap: Val, fr: Val, target: Val, clo_self_vids: Val, fn_lbl_map: Val, data_map: Val, blk_lbl_map: Val, bmap: Val, use_cnt_m: Val, bjoin_m: Val, emit_ord: Val, has_sw_p: Val, cmod1: Val, ev_p: Val) -> Val {
    let fname = xa_air_fn_name(air_l_fn);
    let fn_lbl = xa_be_a64_fn_lbl(fname, fn_lbl_map);
    let fattrs = xa_air_fn_attrs(air_l_fn);
    let noguard_p = xa_air_v_has_attr_p(fattrs, "noguard");
    let entry_aliases = xa_be_a64_fn_entry_aliases(fattrs, None);
    let splan_m = xa_be_a64_save_plan_map(xa_air_ra_res_save_plan(ra_res), HashMap::new());
    let ctx0 = vec![
        fn_lbl_map,
        data_map,
        loc_map,
        vmap,
        fr,
        ra_res,
        blk_lbl_map,
        bmap,
        use_cnt_m,
        bjoin_m,
        splan_m
    ];
    let blks = xa_air_fn_blocks(air_l_fn);
    let jres = if al_truthy(&(has_sw_p)) {
        xa_be_a64_collect_jtbl_blks(blks, 0, xa_air_v_nblks(blks), air_l_fn, ctx0, HashMap::new(), cmod1)
    } else {
        cons(None, cmod1)
    };
    let cmod2 = tail(jres);
    let epi_hit = if ((!al_truthy(&(xa_be_a64_fr_frameless_p(fr)))) && xa_be_a64_fr_prof_fid(fr).is_none()) {
        xa_be_a64_find_shared_epi(emit_ord, blks, xa_air_fn_rets(air_l_fn), xa_air_fn_valtbl(air_l_fn), None, None, HashMap::new())
    } else {
        None
    };
    let epi_r = (if epi_hit.is_none() { cons(None, cmod2) } else { xa_cmod_label(".Lepi_", cmod2) });
    let epi_info = (if epi_hit.is_none() { None } else { vec![head(epi_hit), head(epi_r), tail(epi_hit)] });
    let no_tc_p = xa_be_a64_fn_no_tc_p(air_l_fn);
    let ctx = vec![
        fn_lbl_map,
        data_map,
        loc_map,
        vmap,
        fr,
        ra_res,
        blk_lbl_map,
        bmap,
        use_cnt_m,
        bjoin_m,
        splan_m,
        head(jres),
        epi_info,
        cmod1,
        no_tc_p,
        ev_p
    ];
    let st0 = vec![None, None, xa_dws_x64_reset(tail(epi_r))];
    let st1 = xa_be_a64_emit_prologue_opts(fn_lbl, entry_aliases, noguard_p, fr, st0);
    let st2 = xa_be_a64_emit_entry_params_dm(
        air_l_fn,
        ra_res,
        loc_map,
        vmap,
        fr,
        target,
        clo_self_vids,
        data_map,
        st1
    );
    let st3 = xa_be_a64_lower_blks_loop(emit_ord, air_l_fn, ctx, st2);
    let cold = reverse(nth(1, st3));
    let ir_list = xa_rev_prepend(
        nth(0, st3),
        (if al_truthy(&(ev_p)) { cons(vec![sym("air-mark"), sym("cold")], cold) } else { cold })
    );
    cons(ir_list, xa_dws_a64_save_map(nth(2, st3), xa_dws_x64_map(st3)))
}

/// Emit one function's lowered AArch64 IR using default switch and bool-join settings.
pub fn xa_be_a64_emit_fn_body(air_l_fn: Val, ra_res: Val, loc_map: Val, vmap: Val, fr: Val, target: Val, clo_self_vids: Val, fn_lbl_map: Val, data_map: Val, blk_lbl_map: Val, bmap: Val, use_cnt_m: Val, emit_ord: Val, cmod1: Val) -> Val {
    xa_be_a64_emit_fn_body_ex(air_l_fn, ra_res, loc_map, vmap, fr, target, clo_self_vids, fn_lbl_map, data_map, blk_lbl_map, bmap, use_cnt_m, None, emit_ord, true, cmod1, None)
}

/// Scan one AIR-L function's block terminators to check single-value return eligibility, returning `(cons ok-p tail-dep-lbls)`.
pub fn xa_be_a64_sv_scan_blks(blks: Val, i: Val, n: Val, fn_lbl_map: Val, deps: Val) -> Val {
    if (i >= n) {
        cons(true, deps)
    } else {
        let blk = xa_air_v_blk_at(blks, i);
        let tm = xa_air_blk_term(blk);
        if tm.is_none() {
            xa_be_a64_sv_scan_blks(blks, al_wrap((i + 1)), n, fn_lbl_map, deps)
        } else {
            let top = xa_be_a64_op_str(xa_air_term_op(tm));
            let targs = xa_air_term_args(tm);
            if (top == "ret") {
                if (xa_list_len(targs) > 1) {
                    cons(None, None)
                } else {
                    xa_be_a64_sv_scan_blks(blks, al_wrap((i + 1)), n, fn_lbl_map, deps)
                }
            } else if ((top == "tailcall") || (top == "tailcall.u")) {
                let flbl = xa_be_a64_fn_lbl(xa_air_v_callee_name(targs), fn_lbl_map);
                xa_be_a64_sv_scan_blks(blks, al_wrap((i + 1)), n, fn_lbl_map, cons(flbl, deps))
            } else if (top == "tailcall.rt") {
                let rnm = xa_air_v_callee_name(targs);
                if al_truthy(&(xa_be_a64_peep_rt_sv_p(rnm))) {
                    xa_be_a64_sv_scan_blks(blks, al_wrap((i + 1)), n, fn_lbl_map, deps)
                } else {
                    cons(None, None)
                }
            } else if ((top == "tailcall.clo") || (top == "h.catch-ret")) {
                cons(None, None)
            } else {
                xa_be_a64_sv_scan_blks(blks, al_wrap((i + 1)), n, fn_lbl_map, deps)
            }
        }
    }
}

/// True when `blks[i..n)` contains at least one `ret` or `tailcall*` exit (excludes 0-exit noreturn functions).
// local
fn xa_be_a64_sv_has_exit_p(blks: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let tm = xa_air_blk_term(xa_air_v_blk_at(blks, i));
        let top = (if tm.is_none() { "" } else { xa_be_a64_op_str(xa_air_term_op(tm)) });
        if ((top == "ret") || (top == "tailcall") || (top == "tailcall.u") || (top == "tailcall.rt")) {
            true
        } else {
            xa_be_a64_sv_has_exit_p(blks, al_wrap((i + 1)), n)
        }
    }
}

/// Initial optimistic scan over `funcs`, returning `(cons sv-map dep-alist)` for greatest-fixpoint single-value pruning.
/// `raw-mv`, `sv-nomv*`, multi-value, `var-results`, and `noreturn`/0-exit functions never enter `sv-m`.
pub fn xa_be_a64_sv_init_loop(funcs: Val, fn_lbl_map: Val, sv_m: Val, deps: Val) -> Val {
    if funcs.is_none() {
        cons(sv_m, deps)
    } else {
        let fn_ = head(funcs);
        let blks = xa_air_fn_blocks(fn_);
        let nb = xa_air_v_nblks(blks);
        let attrs = xa_air_fn_attrs(fn_);
        let flbl = xa_be_a64_fn_lbl(xa_air_fn_name(fn_), fn_lbl_map);
        let sr = if (al_truthy(&(xa_air_fn_no_sv_clear_p(fn_))) ||
                (xa_list_len(xa_air_fn_rets(fn_)) > 1) ||
                al_truthy(&(xa_air_v_has_attr_p(attrs, "var-results"))) ||
                al_truthy(&(xa_air_v_has_attr_p(attrs, "noreturn"))) ||
                (!(al_truthy(&(xa_be_a64_sv_has_exit_p(blks, 0, nb)))))) {
            cons(None, None)
        } else {
            xa_be_a64_sv_scan_blks(blks, 0, nb, fn_lbl_map, None)
        };
        if al_truthy(&(head(sr))) {
            xa_be_a64_sv_init_loop(tail(funcs), fn_lbl_map, map_put(sv_m, flbl, true), (if tail(sr).is_none() { deps } else { cons(cons(flbl, tail(sr)), deps) }))
        } else {
            xa_be_a64_sv_init_loop(tail(funcs), fn_lbl_map, sv_m, deps)
        }
    }
}

/// Check whether every tailcall dependency label in `ds` remains present in `sv-m`.
pub fn xa_be_a64_sv_deps_ok_p(ds: Val, sv_m: Val) -> Val {
    if ds.is_none() {
        true
    } else if (!sv_m.contains_key(head(ds))) {
        None
    } else {
        xa_be_a64_sv_deps_ok_p(tail(ds), sv_m)
    }
}

/// One pruning pass of greatest-fixpoint single-value analysis over `deps`, returning `(list sv-m1 next-deps changed-p)`.
pub fn xa_be_a64_sv_prune_pass(deps: Val, sv_m: Val, keep: Val, chg: Val) -> Val {
    if deps.is_none() {
        vec![sv_m, keep, chg]
    } else {
        let ent = head(deps);
        let flbl = head(ent);
        if (!sv_m.contains_key(flbl)) {
            xa_be_a64_sv_prune_pass(tail(deps), sv_m, keep, chg)
        } else if al_truthy(&(xa_be_a64_sv_deps_ok_p(tail(ent), sv_m))) {
            xa_be_a64_sv_prune_pass(tail(deps), sv_m, cons(ent, keep), chg)
        } else {
            xa_be_a64_sv_prune_pass(tail(deps), map_del(sv_m, flbl), keep, true)
        }
    }
}

/// Iterate single-value tailcall pruning to a fixed point.
pub fn xa_be_a64_sv_fixpoint(deps: Val, sv_m: Val) -> Val {
    let pr = xa_be_a64_sv_prune_pass(deps, sv_m, None, None);
    if al_truthy(&(nth(2, pr))) {
        xa_be_a64_sv_fixpoint(nth(1, pr), nth(0, pr))
    } else {
        nth(0, pr)
    }
}

/// Compute the exact set of module function labels guaranteed to return with `[x28 + 224] == 0`.
pub fn xa_be_a64_compute_sv_lbls(funcs: Val, fn_lbl_map: Val) -> Val {
    let ir = xa_be_a64_sv_init_loop(funcs, fn_lbl_map, HashMap::new(), None);
    if tail(ir).is_none() {
        head(ir)
    } else {
        xa_be_a64_sv_fixpoint(tail(ir), head(ir))
    }
}

/// Zero-alloc prescan checking whether `xs` contains any fallthrough `(b L); (lbl L)` or adjacent same-reg reload.
// local
fn xa_be_a64_peep_has_final_reload_p(xs: Val, safe_slot_min: Val, prev: Val) -> Val {
    if xs.is_none() {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        if (al_eq(op, sym("b")) &&
            pairp(tail(xs)) &&
            al_eq(head(head(tail(xs))), sym("lbl")) &&
            (head(tail(ins)) == head(tail(head(tail(xs)))))) {
            true
        } else if ((safe_slot_min < -8) &&
            al_eq(op, sym("ldur-x")) &&
            (nth(2, ins) == 29) &&
            (head(tail(ins)) < 29) &&
            (nth(3, ins) < -8) &&
            (nth(3, ins) >= safe_slot_min) &&
            (!prev.is_none()) &&
            al_truthy(&({
                let __xar_case_k = head(prev);
                if __xar_case_k == sym("stur-x") {
                    (tail(prev) == tail(ins))
                } else if __xar_case_k == sym("stp-off") {
                    if (nth(3, prev) == 29) {
                        {
                            let off = al_wrap((nth(4, prev) * 8));
                            let rt = head(tail(ins));
                            (
                                ((nth(3, ins) == off) && (head(tail(prev)) == rt)) ||
                                ((nth(3, ins) == al_wrap((off + 8))) && (nth(2, prev) == rt))
                            )
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            }))) {
            true
        } else {
            xa_be_a64_peep_has_final_reload_p(tail(xs), safe_slot_min, ins)
        }
    }
}

/// Scan IR once to gather saturated label reference counts, non-fallthrough local labels, and whether any sinkable `mov-rr` exists.
// local
fn xa_be_a64_scm_scan(xs: Val, prev_term: Val, ref_m: Val, nf_m: Val, has_cand: Val) -> Val {
    if xs.is_none() {
        vec![ref_m, nf_m, has_cand]
    } else {
        let ins = head(xs);
        let op = head(ins);
        let __xar_case_k = op;
        if __xar_case_k == sym("lbl") {
            let l = head(tail(ins));
            let nf1 = if (al_truthy(&(prev_term)) && al_truthy(&(xa_be_a64_peep_local_lbl_p(l)))) {
                map_put(nf_m, l, true)
            } else {
                nf_m
            };
            xa_be_a64_scm_scan(tail(xs), None, ref_m, nf1, has_cand)
        } else if __xar_case_k == sym("b") || __xar_case_k == sym("b-far") {
            xa_be_a64_scm_scan(tail(xs), true, xa_be_a64_peep_bump_ref(ref_m, head(tail(ins))), nf_m, has_cand)
        } else if __xar_case_k == sym("br") || __xar_case_k == sym("ret") || __xar_case_k == sym("brk") {
            xa_be_a64_scm_scan(tail(xs), true, ref_m, nf_m, has_cand)
        } else if __xar_case_k == sym("u64-lbl") || __xar_case_k == sym("addr") {
            xa_be_a64_scm_scan(tail(xs), None, xa_be_a64_peep_bump_ref(ref_m, head(tail(ins))), nf_m, has_cand)
        } else if __xar_case_k == sym("bcond") || __xar_case_k == sym("bcond-far") || __xar_case_k == sym("cbz") || __xar_case_k == sym("cbz-far") || __xar_case_k == sym("cbnz") || __xar_case_k == sym("cbnz-far") || __xar_case_k == sym("adr-lbl") || __xar_case_k == sym("adr-lbl-add") || __xar_case_k == sym("adr-ldr-x") {
            xa_be_a64_scm_scan(tail(xs), None, xa_be_a64_peep_bump_ref(ref_m, nth(2, ins)), nf_m, has_cand)
        } else if __xar_case_k == sym("tbz") || __xar_case_k == sym("tbz-far") || __xar_case_k == sym("tbnz") || __xar_case_k == sym("tbnz-far") || __xar_case_k == sym("adr-str-x") {
            xa_be_a64_scm_scan(tail(xs), None, xa_be_a64_peep_bump_ref(ref_m, nth(3, ins)), nf_m, has_cand)
        } else if __xar_case_k == sym("mov-rr") {
            let d = head(tail(ins));
            let s = nth(2, ins);
            let ok = if al_truthy(&(has_cand)) {
                has_cand
            } else {
                (
                    (d >= 0) &&
                    (
                        (d <= 28) &&
                        (
                            (s >= 0) &&
                            (
                                (s <= 28) &&
                                ((!(d == s)) && ((!(d == 16)) && ((!(d == 17)) && ((!(s == 16)) && (!(s == 17))))))
                            )
                        )
                    )
                )
            };
            xa_be_a64_scm_scan(tail(xs), None, ref_m, nf_m, ok)
        } else {
            xa_be_a64_scm_scan(tail(xs), None, ref_m, nf_m, has_cand)
        }
    }
}

/// Prove GPR bit `dbit` is unconditionally overwritten before any read within `fuel` straight-line fallthrough ops.
// local
fn xa_be_a64_scm_dead_ft_p(xs: Val, dbit: Val, fuel: Val) -> Val {
    if (xs.is_none() || (fuel <= 0)) {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        let __xar_case_k = op;
        if __xar_case_k == sym("lbl") || __xar_case_k == sym("b") || __xar_case_k == sym("b-far") || __xar_case_k == sym("bcond") || __xar_case_k == sym("bcond-far") || __xar_case_k == sym("cbz") || __xar_case_k == sym("cbnz") || __xar_case_k == sym("cbz-far") || __xar_case_k == sym("cbnz-far") || __xar_case_k == sym("tbz") || __xar_case_k == sym("tbnz") || __xar_case_k == sym("tbz-far") || __xar_case_k == sym("tbnz-far") || __xar_case_k == sym("bl") || __xar_case_k == sym("blr") || __xar_case_k == sym("br") || __xar_case_k == sym("ret") || __xar_case_k == sym("svc") || __xar_case_k == sym("brk") {
            None
        } else {
            let ud = xa_be_a64_peep_live_ud(ins, 0, 0, None);
            let use_ = (ud & 536870911);
            let def = (ud >> 29);
            if (!((use_ & dbit) == 0)) {
                None
            } else if (!((def & dbit) == 0)) {
                true
            } else {
                xa_be_a64_scm_dead_ft_p(tail(xs), dbit, al_wrap((fuel - 1)))
            }
        }
    }
}

/// Match `(mov-rr d s)` followed by 0..4 non-conflicting ops and a conditional branch to a single-pred non-fallthrough label
/// where `d` is killed on the fallthrough path; returns the target label or nil.
// local
fn xa_be_a64_scm_match(xs: Val, d: Val, dbit: Val, sbit: Val, ref_m: Val, nf_m: Val, ins_m: Val, fuel: Val) -> Val {
    if (xs.is_none() || (fuel < 0)) {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        let __xar_case_k = op;
        if __xar_case_k == sym("lbl") || __xar_case_k == sym("b") || __xar_case_k == sym("b-far") || __xar_case_k == sym("bl") || __xar_case_k == sym("blr") || __xar_case_k == sym("br") || __xar_case_k == sym("ret") || __xar_case_k == sym("svc") || __xar_case_k == sym("brk") {
            None
        } else if __xar_case_k == sym("bcond") || __xar_case_k == sym("bcond-far") || __xar_case_k == sym("cbz") || __xar_case_k == sym("cbz-far") || __xar_case_k == sym("cbnz") || __xar_case_k == sym("cbnz-far") || __xar_case_k == sym("tbz") || __xar_case_k == sym("tbz-far") || __xar_case_k == sym("tbnz") || __xar_case_k == sym("tbnz-far") {
            let is_tb = (
                al_eq(op, sym("tbz")) ||
                (al_eq(op, sym("tbz-far")) || (al_eq(op, sym("tbnz")) || al_eq(op, sym("tbnz-far"))))
            );
            let is_bc = (al_eq(op, sym("bcond")) || al_eq(op, sym("bcond-far")));
            let tgt = (if al_truthy(&(is_tb)) { nth(3, ins) } else { nth(2, ins) });
            if ((al_truthy(&(is_bc)) || (!(head(tail(ins)) == d))) &&
                al_truthy(&(xa_be_a64_peep_local_lbl_p(tgt))) &&
                (ref_m.get(tgt) == 1) &&
                nf_m.contains_key(tgt) &&
                (!ins_m.contains_key(tgt)) &&
                al_truthy(&(xa_be_a64_scm_dead_ft_p(tail(xs), dbit, 5)))) {
                tgt
            } else {
                None
            }
        } else {
            if (fuel == 0) {
                None
            } else {
                let ud = xa_be_a64_peep_live_ud(ins, 0, 0, None);
                let use_ = (ud & 536870911);
                let def = (ud >> 29);
                if ((((use_ | def) & dbit) == 0) && ((def & sbit) == 0)) {
                    xa_be_a64_scm_match(tail(xs), d, dbit, sbit, ref_m, nf_m, ins_m, al_wrap((fuel - 1)))
                } else {
                    None
                }
            }
        }
    }
}

/// Collect `(drop-m . ins-m)` maps of hot-path `mov-rr` instructions safe to sink into single-pred cold targets.
// local
fn xa_be_a64_scm_collect(xs: Val, idx: Val, ref_m: Val, nf_m: Val, drop_m: Val, ins_m: Val) -> Val {
    if xs.is_none() {
        cons(drop_m, ins_m)
    } else {
        let ins = head(xs);
        let op = head(ins);
        if al_eq(op, sym("mov-rr")) {
            let d = head(tail(ins));
            let s = nth(2, ins);
            if ((d >= 0) &&
                (d <= 28) &&
                (s >= 0) &&
                (s <= 28) &&
                (!(d == s)) &&
                (!(d == 16)) &&
                (!(d == 17)) &&
                (!(s == 16)) &&
                (!(s == 17))) {
                let tgt = xa_be_a64_scm_match(tail(xs), d, xa_be_a64_peep_gbit(d), xa_be_a64_peep_gbit(s), ref_m, nf_m, ins_m, 4);
                if tgt.is_none() {
                    xa_be_a64_scm_collect(tail(xs), al_wrap((idx + 1)), ref_m, nf_m, drop_m, ins_m)
                } else {
                    xa_be_a64_scm_collect(tail(xs), al_wrap((idx + 1)), ref_m, nf_m, map_put(drop_m, idx, true), map_put(ins_m, tgt, ins))
                }
            } else {
                xa_be_a64_scm_collect(tail(xs), al_wrap((idx + 1)), ref_m, nf_m, drop_m, ins_m)
            }
        } else {
            xa_be_a64_scm_collect(tail(xs), al_wrap((idx + 1)), ref_m, nf_m, drop_m, ins_m)
        }
    }
}

/// Rewrite `xs` by dropping sunk `mov-rr` instructions at their original indices and inserting them at their target labels.
// local
fn xa_be_a64_scm_apply(xs: Val, idx: Val, drop_m: Val, ins_m: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        if drop_m.contains_key(idx) {
            xa_be_a64_scm_apply(tail(xs), al_wrap((idx + 1)), drop_m, ins_m, acc)
        } else if (al_eq(head(ins), sym("lbl")) && ins_m.contains_key(head(tail(ins)))) {
            xa_be_a64_scm_apply(tail(xs), al_wrap((idx + 1)), drop_m, ins_m, cons(ins_m.get(head(tail(ins))), cons(ins, acc)))
        } else {
            xa_be_a64_scm_apply(tail(xs), al_wrap((idx + 1)), drop_m, ins_m, cons(ins, acc))
        }
    }
}

/// Zero-alloc lookahead checking whether a `mov-rr d s` is followed within 0..4 ops by a local conditional branch
/// whose fallthrough kills `d`.
// local
fn xa_be_a64_scm_quick_hit_p(xs: Val, d: Val, dbit: Val, sbit: Val, fuel: Val) -> Val {
    if (xs.is_none() || (fuel < 0)) {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        let __xar_case_k = op;
        if __xar_case_k == sym("lbl") || __xar_case_k == sym("b") || __xar_case_k == sym("b-far") || __xar_case_k == sym("bl") || __xar_case_k == sym("blr") || __xar_case_k == sym("br") || __xar_case_k == sym("ret") || __xar_case_k == sym("svc") || __xar_case_k == sym("brk") {
            None
        } else if __xar_case_k == sym("bcond") || __xar_case_k == sym("bcond-far") || __xar_case_k == sym("cbz") || __xar_case_k == sym("cbz-far") || __xar_case_k == sym("cbnz") || __xar_case_k == sym("cbnz-far") || __xar_case_k == sym("tbz") || __xar_case_k == sym("tbz-far") || __xar_case_k == sym("tbnz") || __xar_case_k == sym("tbnz-far") {
            let is_tb = (
                al_eq(op, sym("tbz")) ||
                (al_eq(op, sym("tbz-far")) || (al_eq(op, sym("tbnz")) || al_eq(op, sym("tbnz-far"))))
            );
            let is_bc = (al_eq(op, sym("bcond")) || al_eq(op, sym("bcond-far")));
            let tgt = (if al_truthy(&(is_tb)) { nth(3, ins) } else { nth(2, ins) });
            if al_truthy(&((if al_truthy(&(is_bc)) { is_bc } else { (!(head(tail(ins)) == d)) }))) {
                if al_truthy(&(xa_be_a64_peep_local_lbl_p(tgt))) {
                    xa_be_a64_scm_dead_ft_p(tail(xs), dbit, 5)
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            if (fuel == 0) {
                None
            } else {
                let ud = xa_be_a64_peep_live_ud(ins, 0, 0, None);
                let use_ = (ud & 536870911);
                let def = (ud >> 29);
                if ((((use_ | def) & dbit) == 0) && ((def & sbit) == 0)) {
                    xa_be_a64_scm_quick_hit_p(tail(xs), d, dbit, sbit, al_wrap((fuel - 1)))
                } else {
                    None
                }
            }
        }
    }
}

/// Zero-alloc prescan checking whether `ir` has any potential cold-branch `mov-rr` candidate before building label maps.
// local
fn xa_be_a64_scm_quick_p(xs: Val) -> Val {
    if xs.is_none() {
        None
    } else {
        let ins = head(xs);
        if (al_eq(head(ins), sym("mov-rr")) &&
            al_truthy(&({
                let d = head(tail(ins));
                let s = nth(2, ins);
                if (d >= 0) {
                    if (d <= 28) {
                        if (s >= 0) {
                            if (s <= 28) {
                                if (!(d == s)) {
                                    if (!(d == 16)) {
                                        if (!(d == 17)) {
                                            if (!(s == 16)) {
                                                if (!(s == 17)) {
                                                    xa_be_a64_scm_quick_hit_p(tail(xs), d, xa_be_a64_peep_gbit(d), xa_be_a64_peep_gbit(s), 4)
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
            }))) {
            true
        } else {
            xa_be_a64_scm_quick_p(tail(xs))
        }
    }
}

/// Sink hot-path `mov-rr` instructions across 0..4 non-conflicting ops and a conditional branch into single-predecessor
/// non-fallthrough target blocks whenever the destination register is killed on the fallthrough path.
pub fn xa_be_a64_peep_sink_cold_mov(ir: Val) -> Val {
    if (ir.is_none() || (!al_truthy(&(xa_be_a64_scm_quick_p(ir))))) {
        ir
    } else {
        let sc = xa_be_a64_scm_scan(ir, None, HashMap::new(), HashMap::new(), None);
        let ref_m = nth(0, sc);
        let nf_m = nth(1, sc);
        let has_cand = nth(2, sc);
        if ((!al_truthy(&(has_cand))) || (nf_m.len() == 0)) {
            ir
        } else {
            let cm = xa_be_a64_scm_collect(ir, 0, ref_m, nf_m, HashMap::new(), HashMap::new());
            if (head(cm).len() == 0) {
                ir
            } else {
                xa_be_a64_scm_apply(ir, 0, head(cm), tail(cm), None)
            }
        }
    }
}

/// Drop unreachable dead `(b L)` (and its preceding unreferenced local labels) after an unconditional control transfer.
// local
fn xa_be_a64_peep_drop_dead_jmps(xs: Val, ref_m: Val, dead: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        let op = head(ins);
        if al_eq(op, sym("lbl")) {
            let l = head(tail(ins));
            if (al_truthy(&(xa_be_a64_peep_local_lbl_p(l))) && (!ref_m.contains_key(l))) {
                xa_be_a64_peep_drop_dead_jmps(tail(xs), ref_m, dead, acc)
            } else {
                xa_be_a64_peep_drop_dead_jmps(tail(xs), ref_m, None, cons(ins, acc))
            }
        } else if (al_truthy(&(dead)) && al_eq(op, sym("b"))) {
            xa_be_a64_peep_drop_dead_jmps(tail(xs), ref_m, true, acc)
        } else if (al_eq(op, sym("b")) ||
            al_eq(op, sym("b-far")) ||
            al_eq(op, sym("br")) ||
            al_eq(op, sym("ret")) ||
            al_eq(op, sym("brk"))) {
            xa_be_a64_peep_drop_dead_jmps(tail(xs), ref_m, true, cons(ins, acc))
        } else {
            xa_be_a64_peep_drop_dead_jmps(tail(xs), ref_m, None, cons(ins, acc))
        }
    }
}

/// Fast single-purpose scan collecting only local `L: b M` mappings (zero `cond-m` map allocation) and fallthrough `b L`.
// local
fn xa_be_a64_peep_build_jmp_only(xs: Val, jmp_m: Val, has_ft: Val) -> Val {
    if xs.is_none() {
        cons(jmp_m, has_ft)
    } else {
        let ins = head(xs);
        let r1 = tail(xs);
        let op = head(ins);
        if (al_eq(op, sym("lbl")) && al_truthy(&(xa_be_a64_peep_local_lbl_p(head(tail(ins)))))) {
            let l = head(tail(ins));
            let tl = xa_be_a64_peep_first_nonlbl_tail(r1);
            let nxt = (if tl.is_none() { None } else { head(tl) });
            if ((!nxt.is_none()) &&
                al_eq(head(nxt), sym("b")) &&
                al_truthy(&(xa_be_a64_peep_local_lbl_p(head(tail(nxt))))) &&
                (!(head(tail(nxt)) == l))) {
                xa_be_a64_peep_build_jmp_only(r1, map_put(jmp_m, l, head(tail(nxt))), has_ft)
            } else {
                xa_be_a64_peep_build_jmp_only(r1, jmp_m, has_ft)
            }
        } else if ((!al_truthy(&(has_ft))) &&
            al_eq(op, sym("b")) &&
            al_truthy(&(xa_be_a64_peep_leading_lbl_p(r1, head(tail(ins)))))) {
            xa_be_a64_peep_build_jmp_only(r1, jmp_m, true)
        } else {
            xa_be_a64_peep_build_jmp_only(r1, jmp_m, has_ft)
        }
    }
}

/// Fast late jump-threading pass after shrink-wrap/DCE: threads local `L: b M` chains (preserving `bp-lbls`) and drops orphaned `b M`.
// local
fn xa_be_a64_peep_thread_jmps_late(ir_list: Val, bp_lbls: Val) -> Val {
    let r = xa_be_a64_peep_build_jmp_only(ir_list, HashMap::new(), None);
    let jm = xa_be_a64_peep_drop_keys(head(r), bp_lbls);
    let has_jm = (jm.len() > 0);
    if (!(al_truthy(&(has_jm)) || al_truthy(&(tail(r))))) {
        ir_list
    } else {
        let rw = xa_be_a64_peep_rewrite_jmps_ex(ir_list, (if al_truthy(&(has_jm)) { jm } else { None }), None, None);
        let refs = (if al_truthy(&(has_jm)) { xa_be_a64_peep_count_refs(rw, HashMap::new()) } else { None });
        if refs.is_none() {
            rw
        } else {
            xa_be_a64_peep_drop_dead_jmps(rw, refs, None, None)
        }
    }
}

/// Drop an adjacent same-register reload of a private frame slot or a fallthrough `(b L); (lbl L)` after late passes.
/// Keep the store (including GC roots), and never cross a label, call, or other instruction.
pub fn xa_be_a64_peep_final_reloads(xs: Val, safe_slot_min: Val, acc: Val) -> Val {
    if (acc.is_none() && (!(al_truthy(&(xa_be_a64_peep_has_final_reload_p(xs, safe_slot_min, None)))))) {
        xs
    } else {
        xa_be_a64_peep_final_reloads_loop(xs, safe_slot_min, acc)
    }
}

/// Rewriting loop for `xa-be-a64-peep-final-reloads` invoked only when at least one reload or fallthrough jump exists.
// local
fn xa_be_a64_peep_final_reloads_loop(xs: Val, safe_slot_min: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        let previous = (if acc.is_none() { None } else { head(acc) });
        if (al_eq(head(ins), sym("b")) &&
            pairp(tail(xs)) &&
            al_eq(head(head(tail(xs))), sym("lbl")) &&
            (head(tail(ins)) == head(tail(head(tail(xs)))))) {
            xa_be_a64_peep_final_reloads_loop(tail(xs), safe_slot_min, acc)
        } else if ((safe_slot_min < -8) &&
            al_eq(head(ins), sym("ldur-x")) &&
            (nth(2, ins) == 29) &&
            (head(tail(ins)) < 29) &&
            (nth(3, ins) < -8) &&
            (nth(3, ins) >= safe_slot_min) &&
            (!previous.is_none()) &&
            al_truthy(&({
                let __xar_case_k = head(previous);
                if __xar_case_k == sym("stur-x") {
                    (tail(previous) == tail(ins))
                } else if __xar_case_k == sym("stp-off") {
                    if (nth(3, previous) == 29) {
                        {
                            let off = al_wrap((nth(4, previous) * 8));
                            let rt = head(tail(ins));
                            (
                                ((nth(3, ins) == off) && (head(tail(previous)) == rt)) ||
                                ((nth(3, ins) == al_wrap((off + 8))) && (nth(2, previous) == rt))
                            )
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            }))) {
            xa_be_a64_peep_final_reloads_loop(tail(xs), safe_slot_min, acc)
        } else {
            xa_be_a64_peep_final_reloads_loop(tail(xs), safe_slot_min, cons(ins, acc))
        }
    }
}

/// Check whether one block contains any volatile memory op (`l.load.vol` or `l.store.vol`).
// local
fn xa_be_a64_blk_has_vol_p(insts: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        None
    } else if al_truthy(&({
        let op = xa_air_inst_op(xa_air_v_inst_at(insts, i));
        (
            al_eq(op, sym("l.load.vol")) ||
            ((op == "l.load.vol") || (al_eq(op, sym("l.store.vol")) || (op == "l.store.vol")))
        )
    })) {
        true
    } else {
        xa_be_a64_blk_has_vol_p(insts, al_wrap((i + 1)), n)
    }
}

/// Check whether any block in `blks` contains a volatile load or store, so post-peephole LDP/STP pairing stays frame-only.
// local
fn xa_be_a64_fn_has_vol_p(blks: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let insts = xa_air_blk_insts(xa_air_v_blk_at(blks, i));
        if al_truthy(&(xa_be_a64_blk_has_vol_p(insts, 0, xa_air_v_ninsts(insts)))) {
            true
        } else {
            xa_be_a64_fn_has_vol_p(blks, al_wrap((i + 1)), n)
        }
    }
}

/// Bit `(1 << r)` for allocatable caller-saved AArch64 GPRs `x0..x15`, or 0 for callee-saved/reserved registers.
// local
fn xa_be_a64_ipra_rbit(r: Val) -> Val {
    if (numberp(r) && (!f64p(r)) && (r >= 0) && (r < 16)) {
        al_wrap((1 << (r & 63)))
    } else {
        0
    }
}

/// String labels defined in one AArch64 function IR list (its entry label and aliases).
// local
fn xa_be_a64_ipra_own_lbls(ir: Val, m: Val) -> Val {
    if ir.is_none() {
        m
    } else if (al_eq(head(head(ir)), sym("lbl")) && stringp(nth(1, head(ir)))) {
        xa_be_a64_ipra_own_lbls(tail(ir), map_put(m, nth(1, head(ir)), true))
    } else {
        xa_be_a64_ipra_own_lbls(tail(ir), m)
    }
}

/// Map every string label defined in `ir` to `mask`.
// local
fn xa_be_a64_ipra_put_lbls(ir: Val, mask: Val, m: Val) -> Val {
    if ir.is_none() {
        m
    } else if (al_eq(head(head(ir)), sym("lbl")) && stringp(nth(1, head(ir)))) {
        xa_be_a64_ipra_put_lbls(tail(ir), mask, map_put(m, nth(1, head(ir)), mask))
    } else {
        xa_be_a64_ipra_put_lbls(tail(ir), mask, m)
    }
}

/// Caller-saved GPR clobber mask contributed by one AArch64 instruction, or -1 if outside the audited integer set.
// local
fn xa_be_a64_ipra_ins_mask(ins: Val, own: Val, lbl_m: Val) -> Val {
    let op = head(ins);
    let __xar_case_k = op;
    if __xar_case_k == sym("lbl") || __xar_case_k == sym("align8") || __xar_case_k == sym("align16") || __xar_case_k == sym("align32") || __xar_case_k == sym("nop") || __xar_case_k == sym("ret") || __xar_case_k == sym("brk") || __xar_case_k == sym("dmb-ish") || __xar_case_k == sym("dmb-ishld") || __xar_case_k == sym("dmb-osh") || __xar_case_k == sym("dmb-oshld") || __xar_case_k == sym("dsb-ish") || __xar_case_k == sym("dsb-ishst") || __xar_case_k == sym("dsb-sy") || __xar_case_k == sym("isb") || __xar_case_k == sym("wfi") || __xar_case_k == sym("yield") || __xar_case_k == sym("clrex") || __xar_case_k == sym("cmp-r") || __xar_case_k == sym("cmp-sp") || __xar_case_k == sym("cmp-r-asr63") || __xar_case_k == sym("cmp-r-lsl") || __xar_case_k == sym("cmp-r-lsr") || __xar_case_k == sym("cmp-r-asr") || __xar_case_k == sym("cmp-i") || __xar_case_k == sym("cmp-i12") || __xar_case_k == sym("cmn-i") || __xar_case_k == sym("cmn-i12") || __xar_case_k == sym("ccmp-i") || __xar_case_k == sym("tst-r") || __xar_case_k == sym("tst-r-lsl") || __xar_case_k == sym("tst-r-lsr") || __xar_case_k == sym("tst-r-asr") || __xar_case_k == sym("tst-bm") || __xar_case_k == sym("tst-bm0") || __xar_case_k == sym("str-x") || __xar_case_k == sym("stur-x") || __xar_case_k == sym("str-w") || __xar_case_k == sym("stur-w") || __xar_case_k == sym("str-h") || __xar_case_k == sym("stur-h") || __xar_case_k == sym("str-b") || __xar_case_k == sym("stur-b") || __xar_case_k == sym("str-rx") || __xar_case_k == sym("str-rw") || __xar_case_k == sym("str-rh") || __xar_case_k == sym("str-rb") || __xar_case_k == sym("stlr-x") || __xar_case_k == sym("stlr-w") || __xar_case_k == sym("stlr-h") || __xar_case_k == sym("stlr-b") || __xar_case_k == sym("stp-off") {
        0
    } else if __xar_case_k == sym("stp-pre") {
        if (nth(3, ins) == 31) {
            0
        } else {
            -1
        }
    } else if __xar_case_k == sym("b") || __xar_case_k == sym("bl") {
        xa_be_x64_ipra_tgt_mask(head(tail(ins)), own, lbl_m)
    } else if __xar_case_k == sym("bcond") || __xar_case_k == sym("bcond-far") || __xar_case_k == sym("cbz") || __xar_case_k == sym("cbz-far") || __xar_case_k == sym("cbnz") || __xar_case_k == sym("cbnz-far") {
        xa_be_x64_ipra_tgt_mask(nth(2, ins), own, lbl_m)
    } else if __xar_case_k == sym("tbz") || __xar_case_k == sym("tbz-far") || __xar_case_k == sym("tbnz") || __xar_case_k == sym("tbnz-far") {
        xa_be_x64_ipra_tgt_mask(nth(3, ins), own, lbl_m)
    } else if __xar_case_k == sym("ldp-off") {
        (xa_be_a64_ipra_rbit(nth(1, ins)) | xa_be_a64_ipra_rbit(nth(2, ins)))
    } else if __xar_case_k == sym("ldp-post") {
        if (nth(3, ins) == 31) {
            (xa_be_a64_ipra_rbit(nth(1, ins)) | xa_be_a64_ipra_rbit(nth(2, ins)))
        } else {
            -1
        }
    } else if __xar_case_k == sym("mov-rr") || __xar_case_k == sym("movz") || __xar_case_k == sym("movn") || __xar_case_k == sym("movk") || __xar_case_k == sym("neg-r") || __xar_case_k == sym("mvn-r") || __xar_case_k == sym("add-i") || __xar_case_k == sym("sub-i") || __xar_case_k == sym("add-i12") || __xar_case_k == sym("sub-i12") || __xar_case_k == sym("adds-i") || __xar_case_k == sym("subs-i") || __xar_case_k == sym("adds-i12") || __xar_case_k == sym("subs-i12") || __xar_case_k == sym("add-r") || __xar_case_k == sym("sub-r") || __xar_case_k == sym("adds-r") || __xar_case_k == sym("subs-r") || __xar_case_k == sym("add-ext") || __xar_case_k == sym("sub-ext") || __xar_case_k == sym("add-r-lsl") || __xar_case_k == sym("add-r-lsr") || __xar_case_k == sym("add-r-asr") || __xar_case_k == sym("sub-r-lsl") || __xar_case_k == sym("sub-r-lsr") || __xar_case_k == sym("sub-r-asr") || __xar_case_k == sym("and-r") || __xar_case_k == sym("bic-r") || __xar_case_k == sym("orr-r") || __xar_case_k == sym("eor-r") || __xar_case_k == sym("orn-r") || __xar_case_k == sym("and-r-lsl") || __xar_case_k == sym("and-r-lsr") || __xar_case_k == sym("and-r-asr") || __xar_case_k == sym("orr-r-lsl") || __xar_case_k == sym("orr-r-lsr") || __xar_case_k == sym("orr-r-asr") || __xar_case_k == sym("eor-r-lsl") || __xar_case_k == sym("eor-r-lsr") || __xar_case_k == sym("eor-r-asr") || __xar_case_k == sym("and-bm") || __xar_case_k == sym("and-bm0") || __xar_case_k == sym("orr-bm") || __xar_case_k == sym("orr-bm0") || __xar_case_k == sym("eor-bm") || __xar_case_k == sym("eor-bm0") || __xar_case_k == sym("mul") || __xar_case_k == sym("smulh") || __xar_case_k == sym("umulh") || __xar_case_k == sym("madd") || __xar_case_k == sym("msub") || __xar_case_k == sym("sdiv") || __xar_case_k == sym("udiv") || __xar_case_k == sym("udiv32") || __xar_case_k == sym("lslv") || __xar_case_k == sym("lsrv") || __xar_case_k == sym("asrv") || __xar_case_k == sym("rorv") || __xar_case_k == sym("rorv32") || __xar_case_k == sym("ror-i32") || __xar_case_k == sym("ror-i64") || __xar_case_k == sym("ubfm") || __xar_case_k == sym("sbfm") || __xar_case_k == sym("rbit") || __xar_case_k == sym("clz") || __xar_case_k == sym("rev") || __xar_case_k == sym("rev32") || __xar_case_k == sym("cset") || __xar_case_k == sym("csel") || __xar_case_k == sym("csinc") || __xar_case_k == sym("csinv") || __xar_case_k == sym("csneg") || __xar_case_k == sym("adr-lbl") || __xar_case_k == sym("adr-lbl-add") || __xar_case_k == sym("adr-ldr-x") || __xar_case_k == sym("mrs-cntvct") || __xar_case_k == sym("ldr-x") || __xar_case_k == sym("ldur-x") || __xar_case_k == sym("ldr-w") || __xar_case_k == sym("ldur-w") || __xar_case_k == sym("ldrsw-x") || __xar_case_k == sym("ldursw-x") || __xar_case_k == sym("ldr-h") || __xar_case_k == sym("ldur-h") || __xar_case_k == sym("ldrsh-x") || __xar_case_k == sym("ldursh-x") || __xar_case_k == sym("ldr-b") || __xar_case_k == sym("ldur-b") || __xar_case_k == sym("ldrsb-x") || __xar_case_k == sym("ldursb-x") || __xar_case_k == sym("ldr-rx") || __xar_case_k == sym("ldr-rw") || __xar_case_k == sym("ldrsw-rx") || __xar_case_k == sym("ldr-rh") || __xar_case_k == sym("ldrsh-rx") || __xar_case_k == sym("ldr-rb") || __xar_case_k == sym("ldrsb-rx") || __xar_case_k == sym("ldar-x") || __xar_case_k == sym("ldar-w") || __xar_case_k == sym("ldar-h") || __xar_case_k == sym("ldar-b") || __xar_case_k == sym("ldaxr-x") || __xar_case_k == sym("ldaxr-w") || __xar_case_k == sym("ldaxr-h") || __xar_case_k == sym("ldaxr-b") || __xar_case_k == sym("stlxr-x") || __xar_case_k == sym("stlxr-w") || __xar_case_k == sym("stlxr-h") || __xar_case_k == sym("stlxr-b") || __xar_case_k == sym("casal-x") || __xar_case_k == sym("casal-w") || __xar_case_k == sym("casal-h") || __xar_case_k == sym("casal-b") {
        xa_be_a64_ipra_rbit(nth(1, ins))
    } else if __xar_case_k == sym("adr-str-x") || __xar_case_k == sym("ldaddal-x") || __xar_case_k == sym("ldaddal-w") || __xar_case_k == sym("ldaddal-h") || __xar_case_k == sym("ldaddal-b") || __xar_case_k == sym("swpal-x") || __xar_case_k == sym("swpal-w") || __xar_case_k == sym("swpal-h") || __xar_case_k == sym("swpal-b") || __xar_case_k == sym("ldsetal-x") || __xar_case_k == sym("ldsetal-w") || __xar_case_k == sym("ldclral-x") || __xar_case_k == sym("ldclral-w") {
        xa_be_a64_ipra_rbit(nth(2, ins))
    } else {
        -1
    }
}

/// Union of caller-saved `x0..x15` clobber bits across `ir`, or -1 if any instruction is outside the audited set.
// local
fn xa_be_a64_ipra_ir_mask(ir: Val, own: Val, lbl_m: Val, acc: Val) -> Val {
    if ir.is_none() {
        (acc & 65535)
    } else {
        let m = xa_be_a64_ipra_ins_mask(head(ir), own, lbl_m);
        if (m < 0) {
            -1
        } else {
            xa_be_a64_ipra_ir_mask(tail(ir), own, lbl_m, (acc | m))
        }
    }
}

/// True when instruction slice i..n-1 of one AIR block has no calls, safepoints, or GC ops (true leaf check).
// local
fn xa_be_a64_ipra_insts_nogc_p(insts: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        true
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let attrs = xa_air_inst_attrs(ins);
        if (al_truthy(&(xa_air_v_has_attr_p(attrs, "safepoint"))) ||
            (op == "l.gc.check") ||
            (op == "l.store.wb") ||
            (op == "h.case") ||
            (op == "h.catch.enter") ||
            (op == "call") ||
            (op == "call.u") ||
            (op == "call.ind") ||
            (op == "call.rt") ||
            (op == "call.clo") ||
            ((op.len() >= 7) && al_truthy(&(string_eq_at(op, 0, "h.alloc"))))) {
            None
        } else {
            xa_be_a64_ipra_insts_nogc_p(insts, al_wrap((i + 1)), n)
        }
    }
}

/// True when every block in `blks` has no calls, tailcalls, safepoints, or GC ops (transitively GC-free leaf).
// local
fn xa_be_a64_ipra_blks_nogc_p(blks: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        true
    } else {
        let blk = xa_air_v_blk_at(blks, i);
        let insts = xa_air_blk_insts(blk);
        let tm = xa_air_blk_term(blk);
        let top = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
        if ((!(top == "tailcall")) &&
            (!(top == "tailcall.u")) &&
            (!(top == "tailcall.rt")) &&
            (!(top == "tailcall.clo")) &&
            (!(top == "h.catch-ret")) &&
            al_truthy(&(xa_be_a64_ipra_insts_nogc_p(insts, 0, xa_air_v_ninsts(insts))))) {
            xa_be_a64_ipra_blks_nogc_p(blks, al_wrap((i + 1)), n)
        } else {
            None
        }
    }
}

/// Collect eligible GC-free `no-tc` integer/pointer leaf names in `funcs`.
// local
fn xa_be_a64_ipra_leaf_set(funcs: Val, m: Val) -> Val {
    if funcs.is_none() {
        m
    } else if al_truthy(&({
        let fn_ = head(funcs);
        if al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(fn_), "no-tc"))) {
            if al_truthy(&(xa_be_x64_ipra_int_params_p(xa_air_fn_params(fn_)))) {
                if al_truthy(&(xa_be_x64_ipra_int_tys_p(xa_air_fn_rets(fn_)))) {
                    {
                        let blks = xa_air_fn_blocks(fn_);
                        xa_be_a64_ipra_blks_nogc_p(blks, 0, xa_air_v_nblks(blks))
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
    })) {
        xa_be_a64_ipra_leaf_set(tail(funcs), map_put(m, xa_air_fn_name(head(funcs)), true))
    } else {
        xa_be_a64_ipra_leaf_set(tail(funcs), m)
    }
}

/// Initialize module IPRA state `(vec leaf-m fn-mask-m lbl-mask-m called-m)` for AArch64 `no-tc` modules, or nil.
// local
fn xa_be_a64_ipra_init(funcs: Val) -> Val {
    let leaf_m = xa_be_a64_ipra_leaf_set(funcs, HashMap::new());
    if (leaf_m.len() == 0) {
        None
    } else {
        vec![leaf_m, HashMap::new(), HashMap::new(), xa_be_x64_ipra_callees(funcs, leaf_m, HashMap::new())]
    }
}

/// Record one compiled eligible leaf's exact `x0..x15` clobber mask under its name and entry labels.
// local
fn xa_be_a64_ipra_record(ipra: Val, fn_: Val, ir: Val) -> Val {
    if (ipra.is_none() || (!ipra[0].contains_key(xa_air_fn_name(fn_)))) {
        ipra
    } else {
        let mask = xa_be_a64_ipra_ir_mask(ir, xa_be_a64_ipra_own_lbls(ir, HashMap::new()), ipra[2], 0);
        if (mask < 0) {
            ipra
        } else {
            vec![
                ipra[0],
                map_put(ipra[1], xa_air_fn_name(fn_), mask),
                xa_be_a64_ipra_put_lbls(ir, mask, ipra[2]),
                ipra[3]
            ]
        }
    }
}

/// Prepend `(align32)` before any raw leaf called by another function in the module.
// local
fn xa_be_a64_ipra_align(ir: Val, fn_: Val, ipra: Val) -> Val {
    if ((!ipra.is_none()) && ipra[3].contains_key(xa_air_fn_name(fn_))) {
        cons(vec![sym("align32")], ir)
    } else {
        ir
    }
}

/// Map AArch64 caller-saved GPR number `0..15` to its RA register name.
// local
fn xa_be_a64_ipra_gpr_name(r: Val) -> Val {
    match r {
        0 => {
            "x0"
        }
        1 => {
            "x1"
        }
        2 => {
            "x2"
        }
        3 => {
            "x3"
        }
        4 => {
            "x4"
        }
        5 => {
            "x5"
        }
        6 => {
            "x6"
        }
        7 => {
            "x7"
        }
        8 => {
            "x8"
        }
        9 => {
            "x9"
        }
        10 => {
            "x10"
        }
        11 => {
            "x11"
        }
        12 => {
            "x12"
        }
        13 => {
            "x13"
        }
        14 => {
            "x14"
        }
        15 => {
            "x15"
        }
        _ => {
            None
        }
    }
}

/// Build the RA clobber name list for bits set in `mask` across `0..15`.
// local
fn xa_be_a64_ipra_mask_names(r: Val, mask: Val, acc: Val) -> Val {
    if (r >= 16) {
        reverse(acc)
    } else if ((mask & al_wrap((1 << (r & 63)))) == 0) {
        xa_be_a64_ipra_mask_names(al_wrap((r + 1)), mask, acc)
    } else {
        xa_be_a64_ipra_mask_names(al_wrap((r + 1)), mask, cons(xa_be_a64_ipra_gpr_name(r), acc))
    }
}

/// Eligible AArch64 IPRA call-site clobber mask (callee mask | arg regs | x0), or -1 if ineligible.
// local
fn xa_be_a64_ipra_site_mask(ins: Val, mi: Val, ipra_m: Val, valtbl: Val) -> Val {
    let args = xa_air_inst_args(ins);
    let callee = (if pairp(args) { xa_air_v_callee_name(args) } else { None });
    let nargs = (if pairp(args) { xa_list_len(tail(args)) } else { 0 });
    if (stringp(callee) &&
        ipra_m.contains_key(callee) &&
        (mi[4] == 2) &&
        (nargs <= 8) &&
        al_truthy(&(xa_be_x64_ipra_int_args_p(tail(args), valtbl))) &&
        al_truthy(&(xa_be_x64_ipra_int_dsts_p(xa_air_inst_dsts(ins)))) &&
        al_truthy(&(xa_be_x64_leaf_call_p(xa_air_inst_op(ins).to_string(), callee, xa_air_inst_attrs(ins), ipra_m)))) {
        (ipra_m.get(callee) | (1 | al_wrap((al_wrap((1 << (nargs & 63))) - 1))))
    } else {
        -1
    }
}

/// Narrow clobbers on eligible leaf call minsts inside one block.
// local
fn xa_be_a64_ipra_apply_insts(insts: Val, j: Val, n: Val, minsts: Val, ipra_m: Val, valtbl: Val) -> Val {
    if (j >= n) {
        minsts
    } else {
        let mi = al_vec_ref(minsts, j);
        let mask = xa_be_a64_ipra_site_mask(xa_air_v_inst_at(insts, j), mi, ipra_m, valtbl);
        xa_be_a64_ipra_apply_insts(insts, al_wrap((j + 1)), n, if (mask >= 0) {
            vec_set(
                minsts,
                j,
                xa_air_ra_mk_minst(mi[0], mi[1], mi[2], cons("flags", xa_be_a64_ipra_mask_names(0, mask, None)), 0)
            )
        } else {
            minsts
        }, ipra_m, valtbl)
    }
}

/// Narrow clobbers across all MIR blocks for AArch64 IPRA.
// local
fn xa_be_a64_ipra_apply_blks(blocks: Val, i: Val, n: Val, mblks: Val, ipra_m: Val, valtbl: Val) -> Val {
    if (i >= n) {
        mblks
    } else {
        let insts = xa_air_blk_insts(xa_air_v_blk_at(blocks, i));
        let mb = al_vec_ref(mblks, i);
        let ms = xa_air_ra_mblk_minsts(mb);
        let ms1 = xa_be_a64_ipra_apply_insts(insts, 0, xa_air_v_ninsts(insts), ms, ipra_m, valtbl);
        xa_be_a64_ipra_apply_blks(blocks, al_wrap((i + 1)), n, (if al_eq(ms1, ms) { mblks } else { vec_set(mblks, i, vec_set(mb, 4, ms1)) }), ipra_m, valtbl)
    }
}

/// Apply AArch64 IPRA narrowed call clobbers to a `xa-be-a64-build-mir-with-scan` result (skipped with catch handlers).
// local
fn xa_be_a64_ipra_apply(mir: Val, air_fn: Val, ipra_m: Val) -> Val {
    let blocks = xa_air_fn_blocks(air_fn);
    if (ipra_m.is_none() ||
        (ipra_m.len() == 0) ||
        al_truthy(&(xa_air_ra_blocks_have_handler_p(blocks, 0, xa_air_v_nblks(blocks))))) {
        mir
    } else {
        let mfn = nth(0, mir);
        cons(
            vec_set(
                mfn,
                3,
                xa_be_a64_ipra_apply_blks(blocks, 0, xa_air_v_nblks(blocks), xa_air_ra_mfn_blks(mfn), ipra_m, xa_air_fn_valtbl(air_fn))
            ),
            tail(mir)
        )
    }
}

/// Patch `call-use-m` entries for recorded IPRA callees into `(cons arg-use-mask clobber-def-mask)` pairs.
// local
fn xa_be_a64_ipra_patch_cuse_loop(ks: Val, cuse: Val, ipra_lbl_m: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let k = head(ks);
        let u = cuse.get(k);
        xa_be_a64_ipra_patch_cuse_loop(tail(ks), cuse, ipra_lbl_m, if ((!pairp(u)) && ipra_lbl_m.contains_key(k)) {
            map_put(acc, k, cons(u, ((ipra_lbl_m.get(k) | 1) | 196608)))
        } else {
            acc
        })
    }
}

/// Return `call-use-m` enriched with exact IPRA clobber masks for downstream peephole/liveness passes.
// local
fn xa_be_a64_ipra_patch_cuse(cuse: Val, ipra_lbl_m: Val) -> Val {
    if (cuse.is_none() || ipra_lbl_m.is_none() || (ipra_lbl_m.len() == 0)) {
        cuse
    } else {
        xa_be_a64_ipra_patch_cuse_loop(map_keys(cuse), cuse, ipra_lbl_m, cuse)
    }
}

/// True when GPR `r` is dead at label `lbl` using `lbl-m` and `lin-m` (dense `i64-vec` or map) from AArch64 liveness.
// local
fn xa_be_a64_pp_dead_at_lbl_p(r: Val, lbl: Val, lbl_m: Val, lin_m: Val) -> Val {
    if lbl_m.contains_key(lbl) {
        {
            let bid = lbl_m.get(lbl);
            let lm = (if (!mapp(lin_m)) { (if ((bid >= 0) && (bid < lin_m.len())) { al_vec_ref(lin_m, bid) } else { 536870911 }) } else { (if lin_m.contains_key(bid) { lin_m.get(bid) } else { 536870911 }) });
            ((lm >= 0) && ((lm & al_wrap((1 << (r & 63)))) == 0))
        }
    } else {
        None
    }
}

/// True when GPR `r` (`0..25`) is provably dead immediately before `xs` using bounded forward scan + `lbl-m`/`lin-m`.
/// At `ret`, only `x0` is live when `single-ret-p` or when `(str-x 31 28 224)` clears MV-return state (non-`raw-mv-p`).
pub fn xa_be_a64_pp_dead_after_p(r: Val, xs: Val, lbl_m: Val, lin_m: Val, call_use_m: Val, single_ret_p: Val, orig_sr: Val, raw_mv_p: Val, fuel: Val) -> Val {
    if (xs.is_none() || (fuel <= 0) || (r < 0) || (r > 25)) {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        let rb = al_wrap((1 << (r & 63)));
        let __xar_case_k = op;
        if __xar_case_k == sym("ret") {
            if al_truthy(&(single_ret_p)) {
                (!(r == 0))
            } else {
                (r > 7)
            }
        } else if __xar_case_k == sym("brk") {
            true
        } else if __xar_case_k == sym("br") {
            None
        } else if __xar_case_k == sym("b") || __xar_case_k == sym("b-far") {
            xa_be_a64_pp_dead_at_lbl_p(r, head(tail(ins)), lbl_m, lin_m)
        } else if __xar_case_k == sym("lbl") {
            xa_be_a64_pp_dead_after_p(r, tail(xs), lbl_m, lin_m, call_use_m, single_ret_p, orig_sr, raw_mv_p, al_wrap((fuel - 1)))
        } else if __xar_case_k == sym("bcond") || __xar_case_k == sym("bcond-far") {
            if al_truthy(&(xa_be_a64_pp_dead_at_lbl_p(r, nth(2, ins), lbl_m, lin_m))) {
                xa_be_a64_pp_dead_after_p(r, tail(xs), lbl_m, lin_m, call_use_m, single_ret_p, orig_sr, raw_mv_p, al_wrap((fuel - 1)))
            } else {
                None
            }
        } else if __xar_case_k == sym("cbz") || __xar_case_k == sym("cbz-far") || __xar_case_k == sym("cbnz") || __xar_case_k == sym("cbnz-far") {
            if (!(head(tail(ins)) == r)) {
                if al_truthy(&(xa_be_a64_pp_dead_at_lbl_p(r, nth(2, ins), lbl_m, lin_m))) {
                    xa_be_a64_pp_dead_after_p(r, tail(xs), lbl_m, lin_m, call_use_m, single_ret_p, orig_sr, raw_mv_p, al_wrap((fuel - 1)))
                } else {
                    None
                }
            } else {
                None
            }
        } else if __xar_case_k == sym("tbz") || __xar_case_k == sym("tbz-far") || __xar_case_k == sym("tbnz") || __xar_case_k == sym("tbnz-far") {
            if (!(head(tail(ins)) == r)) {
                if al_truthy(&(xa_be_a64_pp_dead_at_lbl_p(r, nth(3, ins), lbl_m, lin_m))) {
                    xa_be_a64_pp_dead_after_p(r, tail(xs), lbl_m, lin_m, call_use_m, single_ret_p, orig_sr, raw_mv_p, al_wrap((fuel - 1)))
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            let ud = xa_be_a64_peep_live_ud(ins, 477630463, 477626369, call_use_m);
            let u = (ud & 536870911);
            let d = (ud >> 29);
            let sr1 = (if ((!al_truthy(&(raw_mv_p))) && (ins == vec![sym("str-x"), 31, 28, 224])) { true } else { (if (al_eq(op, sym("bl")) ||
                al_eq(op, sym("blr")) ||
                ((al_eq(op, sym("str-x")) || al_eq(op, sym("stur-x"))) && (nth(2, ins) == 28)) ||
                (al_eq(op, sym("stp-off")) && (nth(3, ins) == 28))) { orig_sr } else { single_ret_p }) });
            if (!((u & rb) == 0)) {
                None
            } else if (!((d & rb) == 0)) {
                true
            } else {
                xa_be_a64_pp_dead_after_p(r, tail(xs), lbl_m, lin_m, call_use_m, sr1, orig_sr, raw_mv_p, al_wrap((fuel - 1)))
            }
        }
    }
}

/// Bit width stored by a narrow/integer AArch64 store opcode (`8`, `16`, `32`, `64`), or `0` otherwise.
// local
fn xa_be_a64_pp_store_bits(op: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("stur-b") || __xar_case_k == sym("str-b") || __xar_case_k == sym("str-rb") {
        8
    } else if __xar_case_k == sym("stur-h") || __xar_case_k == sym("str-h") || __xar_case_k == sym("str-rh") {
        16
    } else if __xar_case_k == sym("stur-w") || __xar_case_k == sym("str-w") || __xar_case_k == sym("str-rw") {
        32
    } else if __xar_case_k == sym("stur-x") || __xar_case_k == sym("str-x") || __xar_case_k == sym("str-rx") {
        64
    } else {
        0
    }
}

/// Rewrite the stored value register of an AArch64 store instruction from `old-r` to `new-r` (only if not an address reg).
// local
fn xa_be_a64_pp_retgt_store(st: Val, old_r: Val, new_r: Val) -> Val {
    let op = head(st);
    let __xar_case_k = op;
    if __xar_case_k == sym("stur-x") || __xar_case_k == sym("str-x") || __xar_case_k == sym("stur-w") || __xar_case_k == sym("str-w") || __xar_case_k == sym("stur-h") || __xar_case_k == sym("str-h") || __xar_case_k == sym("stur-b") || __xar_case_k == sym("str-b") {
        if ((nth(1, st) == old_r) && (!(nth(2, st) == old_r))) {
            vec![op, new_r, nth(2, st), nth(3, st)]
        } else {
            None
        }
    } else if __xar_case_k == sym("str-rx") || __xar_case_k == sym("str-rw") || __xar_case_k == sym("str-rh") || __xar_case_k == sym("str-rb") {
        if ((nth(1, st) == old_r) && (!(nth(2, st) == old_r)) && (!(nth(3, st) == old_r))) {
            vec![op, new_r, nth(2, st), nth(3, st), nth(4, st)]
        } else {
            None
        }
    } else {
        None
    }
}

/// Decode 64-bit signed constant from 1-insn `(movz/movn r imm 0)` with `0 <= r <= 28`, or nil.
// local
fn xa_be_a64_pp_movw0_val(ins: Val) -> Val {
    let op = head(ins);
    if ((al_eq(op, sym("movz")) || al_eq(op, sym("movn"))) &&
        (nth(1, ins) >= 0) &&
        (nth(1, ins) < 29) &&
        (nth(3, ins) == 0)) {
        if al_eq(op, sym("movz")) {
            nth(2, ins)
        } else {
            al_wrap((-1 - nth(2, ins)))
        }
    } else {
        None
    }
}

/// True when `cmp-r`/`cmp-i` instruction `ins` reads GPR `r`.
// local
fn xa_be_a64_pp_cmp_uses_p(ins: Val, r: Val) -> Val {
    ((nth(1, ins) == r) || (al_eq(head(ins), sym("cmp-r")) && (nth(2, ins) == r)))
}

/// Try to fold `(movz/movn rA kA 0); (movz/movn rB kB 0); (cmp-r/cmp-i ...); (csel d rA rB cc)` into 3 insns
/// (`movz/movn keep; cmp; csinc/csneg/csinv`) when the dropped constant reg is unused by `cmp` and dead after `csel`.
// local
fn xa_be_a64_pp_fold_mov2_csel(i0: Val, i1: Val, i2: Val, i3: Val, tail_2: Val, lbl_m: Val, lin_m: Val, call_use_m: Val, single_ret_p: Val, raw_mv_p: Val) -> Val {
    let v0 = xa_be_a64_pp_movw0_val(i0);
    let v1 = xa_be_a64_pp_movw0_val(i1);
    let op2 = head(i2);
    if (v0.is_none() ||
        v1.is_none() ||
        (nth(1, i0) == nth(1, i1)) ||
        (!(al_eq(op2, sym("cmp-r")) || al_eq(op2, sym("cmp-i")))) ||
        (!(al_eq(head(i3), sym("csel")))) ||
        (nth(1, i3) < 0) ||
        (nth(1, i3) >= 29)) {
        None
    } else {
        let r0 = nth(1, i0);
        let r1 = nth(1, i1);
        let d = nth(1, i3);
        let a = nth(2, i3);
        let b = nth(3, i3);
        let cc = nth(4, i3);
        let inv = (if (xa_be_a64_cc_code(cc) < 14) { xa_be_a64_invert_cc(cc) } else { None });
        if inv.is_none() {
            None
        } else if ((a == r0) && (b == r1)) {
            let r1_ok = if (!(al_truthy(&(xa_be_a64_pp_cmp_uses_p(i2, r1))))) {
                if (d == r1) {
                    true
                } else {
                    xa_be_a64_pp_dead_after_p(r1, tail_2, lbl_m, lin_m, call_use_m, single_ret_p, single_ret_p, raw_mv_p, 32)
                }
            } else {
                None
            };
            let r0_ok = if (!(al_truthy(&(xa_be_a64_pp_cmp_uses_p(i2, r0))))) {
                if (d == r0) {
                    true
                } else {
                    xa_be_a64_pp_dead_after_p(r0, tail_2, lbl_m, lin_m, call_use_m, single_ret_p, single_ret_p, raw_mv_p, 32)
                }
            } else {
                None
            };
            if (al_truthy(&(r1_ok)) && (v1 == al_wrap((0 - v0)))) {
                vec![i0, i2, vec![sym("csneg"), d, r0, r0, cc]]
            } else if (al_truthy(&(r1_ok)) && (v1 == al_wrap((-1 - v0)))) {
                vec![i0, i2, vec![sym("csinv"), d, r0, r0, cc]]
            } else if (al_truthy(&(r1_ok)) && (v1 == al_wrap((v0 + 1)))) {
                vec![i0, i2, vec![sym("csinc"), d, r0, r0, cc]]
            } else if (al_truthy(&(r0_ok)) && (v0 == al_wrap((0 - v1)))) {
                vec![i1, i2, vec![sym("csneg"), d, r1, r1, inv]]
            } else if (al_truthy(&(r0_ok)) && (v0 == al_wrap((-1 - v1)))) {
                vec![i1, i2, vec![sym("csinv"), d, r1, r1, inv]]
            } else if (al_truthy(&(r0_ok)) && (v0 == al_wrap((v1 + 1)))) {
                vec![i1, i2, vec![sym("csinc"), d, r1, r1, inv]]
            } else {
                None
            }
        } else if ((a == r1) && (b == r0)) {
            let r0_ok = if (!(al_truthy(&(xa_be_a64_pp_cmp_uses_p(i2, r0))))) {
                if (d == r0) {
                    true
                } else {
                    xa_be_a64_pp_dead_after_p(r0, tail_2, lbl_m, lin_m, call_use_m, single_ret_p, single_ret_p, raw_mv_p, 32)
                }
            } else {
                None
            };
            let r1_ok = if (!(al_truthy(&(xa_be_a64_pp_cmp_uses_p(i2, r1))))) {
                if (d == r1) {
                    true
                } else {
                    xa_be_a64_pp_dead_after_p(r1, tail_2, lbl_m, lin_m, call_use_m, single_ret_p, single_ret_p, raw_mv_p, 32)
                }
            } else {
                None
            };
            if (al_truthy(&(r0_ok)) && (v0 == al_wrap((0 - v1)))) {
                vec![i1, i2, vec![sym("csneg"), d, r1, r1, cc]]
            } else if (al_truthy(&(r0_ok)) && (v0 == al_wrap((-1 - v1)))) {
                vec![i1, i2, vec![sym("csinv"), d, r1, r1, cc]]
            } else if (al_truthy(&(r0_ok)) && (v0 == al_wrap((v1 + 1)))) {
                vec![i1, i2, vec![sym("csinc"), d, r1, r1, cc]]
            } else if (al_truthy(&(r1_ok)) && (v1 == al_wrap((0 - v0)))) {
                vec![i0, i2, vec![sym("csneg"), d, r0, r0, inv]]
            } else if (al_truthy(&(r1_ok)) && (v1 == al_wrap((-1 - v0)))) {
                vec![i0, i2, vec![sym("csinv"), d, r0, r0, inv]]
            } else if (al_truthy(&(r1_ok)) && (v1 == al_wrap((v0 + 1)))) {
                vec![i0, i2, vec![sym("csinc"), d, r0, r0, inv]]
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Post-liveness AArch64 micro-peepholes (`mvn+and -> bic`, dead `sbfm`/`ubfm`/`movz 0` before narrow store, `cmp+bcond+sub -> subs+bcond`,
/// `add1/neg/mvn + csel`, `cset+cmp0+csel*`, `cset+cbz/cbnz -> bcond/cbz/tbz`, `and+cmp0 -> tst/tbz`, and dead `add-i 16`).
// local
fn xa_be_a64_post_peep_loop(xs: Val, lbl_m: Val, lin_m: Val, flag_m: Val, call_use_m: Val, single_ret_p: Val, raw_mv_p: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        let r1 = tail(xs);
        let op = head(ins);
        if (al_eq(op, sym("mvn-r")) &&
            pairp(r1) &&
            al_eq(head(head(r1)), sym("and-r")) &&
            al_truthy(&({
                let r = nth(1, ins);
                let d = nth(1, head(r1));
                let a = nth(2, head(r1));
                let b = nth(3, head(r1));
                if ((a == r) || (b == r)) {
                    if (!((a == r) && (b == r))) {
                        if (d == r) {
                            true
                        } else {
                            xa_be_a64_pp_dead_after_p(r, tail(r1), lbl_m, lin_m, call_use_m, single_ret_p, single_ret_p, raw_mv_p, 32)
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            }))) {
            let r = nth(1, ins);
            let s = nth(2, ins);
            let a2 = head(r1);
            let other = (if (nth(3, a2) == r) { nth(2, a2) } else { nth(3, a2) });
            xa_be_a64_post_peep_loop(tail(r1), lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p, cons(vec![sym("bic-r"), nth(1, a2), other, s], acc))
        } else if ((al_eq(op, sym("sbfm")) || al_eq(op, sym("ubfm"))) &&
            (nth(3, ins) == 0) &&
            (nth(2, ins) < 31) &&
            ((nth(4, ins) == 7) || (nth(4, ins) == 15) || (nth(4, ins) == 31)) &&
            pairp(r1) &&
            al_truthy(&({
                let sb = xa_be_a64_pp_store_bits(head(head(r1)));
                if (sb > 0) {
                    if (sb <= al_wrap((nth(4, ins) + 1))) {
                        if (!((xa_be_a64_pp_retgt_store(head(r1), nth(1, ins), nth(2, ins))).is_none())) {
                            xa_be_a64_pp_dead_after_p(nth(1, ins), tail(r1), lbl_m, lin_m, call_use_m, single_ret_p, single_ret_p, raw_mv_p, 32)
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
            let nst = xa_be_a64_pp_retgt_store(head(r1), nth(1, ins), nth(2, ins));
            xa_be_a64_post_peep_loop(tail(r1), lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p, cons(nst, acc))
        } else if (al_eq(op, sym("movz")) &&
            (nth(2, ins) == 0) &&
            (nth(3, ins) == 0) &&
            pairp(r1) &&
            (!((xa_be_a64_pp_retgt_store(head(r1), nth(1, ins), 31)).is_none())) &&
            al_truthy(&(xa_be_a64_pp_dead_after_p(nth(1, ins), tail(r1), lbl_m, lin_m, call_use_m, single_ret_p, single_ret_p, raw_mv_p, 32)))) {
            let nst = xa_be_a64_pp_retgt_store(head(r1), nth(1, ins), 31);
            xa_be_a64_post_peep_loop(tail(r1), lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p, cons(nst, acc))
        } else if (al_eq(op, sym("cmp-i")) &&
            (nth(1, ins) < 31) &&
            pairp(r1) &&
            al_eq(head(head(r1)), sym("bcond")) &&
            pairp(tail(r1)) &&
            al_truthy(&({
                let sins = head(tail(r1));
                let r = nth(1, ins);
                let k = nth(2, ins);
                if al_eq(head(sins), sym("sub-i")) {
                    if (nth(1, sins) == r) {
                        if (nth(2, sins) == r) {
                            if (nth(3, sins) == k) {
                                xa_be_a64_pp_dead_at_lbl_p(r, nth(2, head(r1)), lbl_m, lin_m)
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
            }))) {
            let r = nth(1, ins);
            let k = nth(2, ins);
            let br = head(r1);
            xa_be_a64_post_peep_loop(tail(tail(r1)), lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p, cons(br, cons(vec![sym("subs-i"), r, r, k], acc)))
        } else if ((al_eq(op, sym("add-i")) || al_eq(op, sym("neg-r")) || al_eq(op, sym("mvn-r"))) &&
            pairp(r1) &&
            al_eq(head(head(r1)), sym("csel")) &&
            (!((xa_be_a64_peep_fold_csel_op(ins, head(r1))).is_none())) &&
            ((nth(1, head(r1)) == nth(1, ins)) ||
                al_truthy(&(xa_be_a64_pp_dead_after_p(nth(1, ins), tail(r1), lbl_m, lin_m, call_use_m, single_ret_p, single_ret_p, raw_mv_p, 32))))) {
            xa_be_a64_post_peep_loop(tail(r1), lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p, cons(xa_be_a64_peep_fold_csel_op(ins, head(r1)), acc))
        } else if ((al_eq(op, sym("movz")) || al_eq(op, sym("movn"))) &&
            pairp(r1) &&
            pairp(tail(r1)) &&
            pairp(tail(tail(r1))) &&
            (!((xa_be_a64_pp_fold_mov2_csel(ins, head(r1), head(tail(r1)), head(tail(tail(r1))), tail(tail(tail(r1))), lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p)).is_none()))) {
            let rep = xa_be_a64_pp_fold_mov2_csel(ins, head(r1), head(tail(r1)), head(tail(tail(r1))), tail(tail(tail(r1))), lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p);
            xa_be_a64_post_peep_loop(tail(tail(tail(r1))), lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p, xa_rev_prepend(rep, acc))
        } else if (al_eq(op, sym("add-i")) &&
            (nth(3, ins) == 16) &&
            (nth(1, ins) < 26) &&
            al_truthy(&(xa_be_a64_pp_dead_after_p(nth(1, ins), r1, lbl_m, lin_m, call_use_m, single_ret_p, single_ret_p, raw_mv_p, 48)))) {
            xa_be_a64_post_peep_loop(r1, lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p, acc)
        } else if (al_eq(op, sym("cset")) &&
            (nth(1, ins) < 31) &&
            (xa_be_a64_cc_code(nth(2, ins)) < 14) &&
            pairp(r1) &&
            (al_eq(head(head(r1)), sym("cbz")) || al_eq(head(head(r1)), sym("cbnz"))) &&
            (nth(1, head(r1)) == nth(1, ins)) &&
            al_truthy(&(xa_be_a64_pp_dead_at_lbl_p(nth(1, ins), nth(2, head(r1)), lbl_m, lin_m))) &&
            al_truthy(&(xa_be_a64_pp_dead_after_p(nth(1, ins), tail(r1), lbl_m, lin_m, call_use_m, single_ret_p, single_ret_p, raw_mv_p, 32)))) {
            let br = head(r1);
            let tgt = nth(2, br);
            let eff_cc = (if al_eq(head(br), sym("cbnz")) { nth(2, ins) } else { xa_be_a64_invert_cc(nth(2, ins)) });
            let c0_br = if (pairp(acc) &&
                    (!flag_m.is_none()) &&
                    al_truthy(&(xa_be_a64_peep_flags_dead_both_p(tail(r1), tgt, flag_m)))) {
                xa_be_a64_pp_cmp0_br(head(acc), eff_cc, tgt)
            } else {
                None
            };
            if (!c0_br.is_none()) {
                xa_be_a64_post_peep_loop(tail(r1), lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p, cons(c0_br, tail(acc)))
            } else {
                xa_be_a64_post_peep_loop(tail(r1), lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p, cons(vec![sym("bcond"), eff_cc, tgt], acc))
            }
        } else if (al_eq(op, sym("cset")) &&
            (!((xa_be_a64_pp_fold_cset_csel(ins, r1, lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p)).is_none()))) {
            let ch = xa_be_a64_pp_fold_cset_csel(ins, r1, lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p);
            let out_xs = head(ch);
            let tail_2 = tail(ch);
            let cs1 = head(out_xs);
            let cs2 = if (tail(out_xs).is_none() &&
                    pairp(acc) &&
                    al_eq(head(cs1), sym("csel")) &&
                    al_truthy(&({
                        let p = head(acc);
                        if (al_eq(head(p), sym("add-i")) || al_eq(head(p), sym("neg-r")) || al_eq(head(p), sym("mvn-r"))) {
                            if (!(nth(2, p) == nth(1, ins))) {
                                if (!((xa_be_a64_peep_fold_csel_op(p, cs1)).is_none())) {
                                    if (nth(1, cs1) == nth(1, p)) {
                                        true
                                    } else {
                                        xa_be_a64_pp_dead_after_p(nth(1, p), tail_2, lbl_m, lin_m, call_use_m, single_ret_p, single_ret_p, raw_mv_p, 32)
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
                    }))) {
                xa_be_a64_peep_fold_csel_op(head(acc), cs1)
            } else {
                None
            };
            if (!cs2.is_none()) {
                xa_be_a64_post_peep_loop(tail_2, lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p, cons(cs2, tail(acc)))
            } else {
                xa_be_a64_post_peep_loop(tail_2, lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p, xa_rev_prepend(out_xs, acc))
            }
        } else if ((al_eq(op, sym("and-bm")) || al_eq(op, sym("and-bm0")) || al_eq(op, sym("and-r"))) &&
            (!((xa_be_a64_pp_fold_and_cmp0(ins, r1, lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p)).is_none()))) {
            let rw = xa_be_a64_pp_fold_and_cmp0(ins, r1, lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p);
            xa_be_a64_post_peep_loop(tail(rw), lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p, cons(head(rw), acc))
        } else if (al_truthy(&({
                let __xar_case_k = op;
                if __xar_case_k == sym("orr-bm") || __xar_case_k == sym("orr-bm0") || __xar_case_k == sym("movz") || __xar_case_k == sym("movn") || __xar_case_k == sym("add-i") || __xar_case_k == sym("sub-i") || __xar_case_k == sym("sbfm") || __xar_case_k == sym("ubfm") {
                    true
                } else {
                    None
                }
            })) &&
            (nth(1, ins) < 29) &&
            al_truthy(&(xa_be_a64_pp_dead_after_p(nth(1, ins), r1, lbl_m, lin_m, call_use_m, single_ret_p, single_ret_p, raw_mv_p, 160)))) {
            xa_be_a64_post_peep_loop(r1, lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p, acc)
        } else if al_truthy(&({
            let cg = xa_be_a64_pp_try_cset_gap(ins, r1, lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p);
            (!cg.is_none())
        })) {
            let cg = xa_be_a64_pp_try_cset_gap(ins, r1, lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p);
            xa_be_a64_post_peep_loop(tail(cg), lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p, xa_rev_prepend(head(cg), acc))
        } else if al_truthy(&({
            let ex = xa_be_a64_pp_ext_rule(ins, r1, lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p);
            (!ex.is_none())
        })) {
            let ex = xa_be_a64_pp_ext_rule(ins, r1, lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p);
            xa_be_a64_post_peep_loop(cons(head(ex), tail(ex)), lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p, acc)
        } else if al_truthy(&({
            let em = xa_be_a64_pp_ext_multi(ins, r1, lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p);
            (!em.is_none())
        })) {
            let em = xa_be_a64_pp_ext_multi(ins, r1, lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p);
            xa_be_a64_post_peep_loop(tail(em), lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p, xa_rev_prepend(head(em), acc))
        } else {
            xa_be_a64_post_peep_loop(r1, lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p, cons(ins, acc))
        }
    }
}

/// True when `tgt` is a non-GC-walking immediate fatal exit trap (never scans `[x29, #-8]` or unwinds catch frames).
// local
fn xa_be_a64_compact_exit_trap_p(tgt: Val) -> Val {
    (
        stringp(tgt) &&
        (
            (tgt == "rt_prim_oob") ||
            (
                (tgt == "rt_prim_oob_val") ||
                (
                    (tgt == "rt_div_zero") ||
                    (
                        (tgt == "rt_fx_ovf") ||
                        (
                            (tgt == "rt_err_i64raw_ovf") ||
                            (
                                (tgt == "rt_err_type") ||
                                (
                                    (tgt == "rt_err_pair") ||
                                    (
                                        (tgt == "rt_err_not_num") ||
                                        (
                                            (tgt == "rt_err_i64_val") ||
                                            (
                                                (tgt == "rt_err_arity") ||
                                                (
                                                    (tgt == "rt_sb_stack_err") ||
                                                    ((tgt == "rt_sb_cap_err") || ((tgt == "rt_sandbox_fuel_err") || (tgt == "rt_gc_oom")))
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

/// Validate a spill-free `no-tc` + `noguard` AArch64 IR list for empty 16B GC-header compaction:
/// requires exactly one paired `(sub-i 31 31 16); (stur-x 31 29 -8)` prologue, zero other `sp`/`x29` uses,
/// no `blr`/`svc`, and every `bl` targeting a proven call-free GC-free leaf in `ipra-lbl-m` or a non-walking exit trap.
// local
fn xa_be_a64_compact_scan(xs: Val, ipra_lbl_m: Val, pro_cnt: Val) -> Val {
    if xs.is_none() {
        (pro_cnt == 1)
    } else {
        let ins = head(xs);
        let r1 = tail(xs);
        let op = head(ins);
        if ((ins == vec![sym("sub-i"), 31, 31, 16]) &&
            pairp(r1) &&
            (head(r1) == vec![sym("stur-x"), 31, 29, -8])) {
            if (pro_cnt == 0) {
                xa_be_a64_compact_scan(tail(r1), ipra_lbl_m, 1)
            } else {
                None
            }
        } else if ((ins == vec![sym("mov-rr"), 31, 29]) &&
            pairp(r1) &&
            (head(r1) == vec![sym("ldp-post"), 29, 30, 31, 2])) {
            if (pro_cnt == 1) {
                xa_be_a64_compact_scan(tail(r1), ipra_lbl_m, pro_cnt)
            } else {
                None
            }
        } else if ((ins == vec![sym("mov-rr"), 29, 31]) ||
            (ins == vec![sym("stp-pre"), 29, 30, 31, -2]) ||
            (ins == vec![sym("ldp-post"), 29, 30, 31, 2])) {
            xa_be_a64_compact_scan(r1, ipra_lbl_m, pro_cnt)
        } else if (al_eq(op, sym("blr")) || al_eq(op, sym("svc"))) {
            None
        } else if al_eq(op, sym("bl")) {
            let tgt = head(tail(ins));
            if (al_truthy(&(xa_be_a64_compact_exit_trap_p(tgt))) ||
                ((!ipra_lbl_m.is_none()) && ipra_lbl_m.contains_key(tgt))) {
                xa_be_a64_compact_scan(r1, ipra_lbl_m, pro_cnt)
            } else {
                None
            }
        } else if al_truthy(&(xa_be_a64_chk_neg_fp_p(ins))) {
            None
        } else if al_truthy(&({
            let __xar_case_k = op;
            if __xar_case_k == sym("sub-i") || __xar_case_k == sym("add-i") || __xar_case_k == sym("sub-i12") || __xar_case_k == sym("add-i12") {
                ((nth(1, ins) == 31) || ((nth(2, ins) == 31) || ((nth(1, ins) == 29) || (nth(2, ins) == 29))))
            } else if __xar_case_k == sym("ldr-x") || __xar_case_k == sym("ldur-x") || __xar_case_k == sym("str-x") || __xar_case_k == sym("stur-x") || __xar_case_k == sym("ldr-w") || __xar_case_k == sym("ldur-w") || __xar_case_k == sym("str-w") || __xar_case_k == sym("stur-w") || __xar_case_k == sym("ldr-h") || __xar_case_k == sym("ldur-h") || __xar_case_k == sym("str-h") || __xar_case_k == sym("stur-h") || __xar_case_k == sym("ldr-b") || __xar_case_k == sym("ldur-b") || __xar_case_k == sym("str-b") || __xar_case_k == sym("stur-b") || __xar_case_k == sym("ldr-d") || __xar_case_k == sym("ldur-d") || __xar_case_k == sym("str-d") || __xar_case_k == sym("stur-d") || __xar_case_k == sym("ldr-s") || __xar_case_k == sym("ldur-s") || __xar_case_k == sym("str-s") || __xar_case_k == sym("stur-s") || __xar_case_k == sym("ldr-q") || __xar_case_k == sym("ldur-q") || __xar_case_k == sym("str-q") || __xar_case_k == sym("stur-q") {
                ((nth(2, ins) == 31) || (nth(2, ins) == 29))
            } else if __xar_case_k == sym("stp-off") || __xar_case_k == sym("ldp-off") || __xar_case_k == sym("stp-pre") || __xar_case_k == sym("ldp-post") || __xar_case_k == sym("stp-d-off") || __xar_case_k == sym("ldp-d-off") || __xar_case_k == sym("stp-q-off") || __xar_case_k == sym("ldp-q-off") {
                ((nth(3, ins) == 31) || (nth(3, ins) == 29))
            } else if __xar_case_k == sym("mov-rr") {
                ((nth(1, ins) == 31) || ((nth(2, ins) == 31) || ((nth(1, ins) == 29) || (nth(2, ins) == 29))))
            } else {
                None
            }
        })) {
            None
        } else {
            xa_be_a64_compact_scan(r1, ipra_lbl_m, pro_cnt)
        }
    }
}

/// Strip the validated paired prologue `(sub-i 31 31 16); (stur-x 31 29 -8)` and matching epilogue `(mov-rr 31 29)`
/// before `(ldp-post 29 30 31 2)` only after the prologue has matched.
// local
fn xa_be_a64_compact_strip_loop(xs: Val, pro_seen: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        let r1 = tail(xs);
        if ((!al_truthy(&(pro_seen))) &&
            (ins == vec![sym("sub-i"), 31, 31, 16]) &&
            pairp(r1) &&
            (head(r1) == vec![sym("stur-x"), 31, 29, -8])) {
            xa_be_a64_compact_strip_loop(tail(r1), true, acc)
        } else if (al_truthy(&(pro_seen)) &&
            (ins == vec![sym("mov-rr"), 31, 29]) &&
            pairp(r1) &&
            (head(r1) == vec![sym("ldp-post"), 29, 30, 31, 2])) {
            xa_be_a64_compact_strip_loop(r1, pro_seen, acc)
        } else {
            xa_be_a64_compact_strip_loop(r1, pro_seen, cons(ins, acc))
        }
    }
}

/// Compact empty 16-byte frames in spill-free GC-free `no-tc` + `noguard` leaves: elide the entire `x29`/`x30`
/// frame for pure zero-call leaves, or strip the empty 16B slot down to bare `stp/mov x29,sp ... ldp/ret`.
// local
fn xa_be_a64_compact_raw_frame(ir: Val, no_tc_p: Val, noguard_p: Val, counted_p: Val, has_fp: Val, ipra_lbl_m: Val) -> Val {
    let ir0 = xa_be_a64_elide_pure_leaf_frame(ir, no_tc_p, noguard_p, counted_p, has_fp);
    if (!(al_eq(ir0, ir))) {
        ir0
    } else if (al_truthy(&(no_tc_p)) &&
        al_truthy(&(noguard_p)) &&
        (!al_truthy(&(counted_p))) &&
        (!al_truthy(&(has_fp))) &&
        al_truthy(&(xa_be_a64_compact_scan(ir, ipra_lbl_m, 0)))) {
        xa_be_a64_compact_strip_loop(ir, None, None)
    } else {
        ir
    }
}

/// True when no block in `blks` forwards multi-value returns via tailcall or `h.catch-ret`.
// local
fn xa_be_a64_no_mv_fwd_blks_p(blks: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        true
    } else {
        let tm = xa_air_blk_term(xa_air_v_blk_at(blks, i));
        let top = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
        if ((top == "tailcall") ||
            (top == "tailcall.u") ||
            (top == "tailcall.rt") ||
            (top == "tailcall.clo") ||
            (top == "h.catch-ret")) {
            None
        } else {
            xa_be_a64_no_mv_fwd_blks_p(blks, al_wrap((i + 1)), n)
        }
    }
}

/// Narrow `ret` exit-live from `x0..x7` (`536346879`) to `x0` only (`536346625`) for single-return `no-tc` functions.
// local
fn xa_be_a64_pp_fix_ret_live(rblks: Val, acc: Val) -> Val {
    if rblks.is_none() {
        reverse(acc)
    } else {
        let b = head(rblks);
        xa_be_a64_pp_fix_ret_live(tail(rblks), cons(
            if (nth(5, b) == 536346879) {
                vec![nth(0, b), nth(1, b), nth(2, b), nth(3, b), nth(4, b), 536346625, nth(6, b)]
            } else {
                b
            },
            acc
        ))
    }
}

/// Run AArch64 post-peepholes (`val-cse`, `bic-r`, narrow-store `sbfm`/`ubfm`/`movz 0` elision, `subs-i`, `cset+cmp0+csel`,
/// `and+cmp0`, CFG bitmask/shift/madd/tbz/retarget extensions, fp reload forwarding, adjacent re-pairing, rotation, and loop base hoist).
// local
fn xa_be_a64_post_peep_ex(ir: Val, call_use_m: Val, single_ret_p: Val, raw_mv_p: Val, safe_min: Val, fp_only: Val) -> Val {
    let sp0 = xa_be_a64_peep_split_blks_ex(
        ir,
        0,
        None,
        None,
        None,
        0,
        0,
        477630463,
        477626369,
        call_use_m,
        raw_mv_p,
        None,
        HashMap::new(),
        None
    );
    let ladr_p = nth(2, sp0);
    if al_truthy(&(ladr_p)) {
        ir
    } else {
        let ir0a = xa_be_a64_pp_val_cse(ir);
        let ir0 = xa_be_a64_pp_clean_rev_mov(xa_be_a64_pp_fwd_fp_reloads(ir0a, safe_min));
        let sp = if al_eq(ir0, ir) {
            sp0
        } else {
            xa_be_a64_peep_split_blks_ex(
                ir0,
                0,
                None,
                None,
                None,
                0,
                0,
                477630463,
                477626369,
                call_use_m,
                raw_mv_p,
                None,
                HashMap::new(),
                None
            )
        };
        let rev_blks0 = nth(0, sp);
        let rev_blks = if al_truthy(&(single_ret_p)) {
            xa_be_a64_pp_fix_ret_live(rev_blks0, None)
        } else {
            rev_blks0
        };
        let lbl_m = nth(1, sp);
        let lin_m = xa_be_a64_peep_live_solve(rev_blks, lbl_m, HashMap::new(), 477626369, call_use_m, 8);
        let flag_m = nth(
            1,
            xa_be_a64_peep_label_info_ex(
                ir0,
                HashMap::new(),
                HashMap::new(),
                HashMap::new(),
                HashMap::new(),
                HashMap::new()
            )
        );
        let ir1 = xa_be_a64_post_peep_loop(ir0, lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p, None);
        let ir2 = xa_be_a64_pp_clean_rev_mov(xa_be_a64_pp_fwd_fp_reloads(ir1, safe_min));
        let ir3 = xa_be_a64_pp_fold_dead_fp_st(xa_be_a64_pp_re_pair(ir2, fp_only, safe_min), safe_min);
        let ir4 = xa_be_a64_rot_run(ir3);
        let sp2 = xa_be_a64_peep_split_blks_ex(
            ir4,
            0,
            None,
            None,
            None,
            0,
            0,
            477630463,
            477626369,
            call_use_m,
            raw_mv_p,
            None,
            HashMap::new(),
            None
        );
        let rb2 = if al_truthy(&(single_ret_p)) {
            xa_be_a64_pp_fix_ret_live(nth(0, sp2), None)
        } else {
            nth(0, sp2)
        };
        let lm2 = nth(1, sp2);
        let li2 = xa_be_a64_peep_live_solve(rb2, lm2, HashMap::new(), 477626369, call_use_m, 8);
        let ir5 = xa_be_a64_pp_hoist_base_off(ir4, lm2, li2, call_use_m, single_ret_p, raw_mv_p);
        let sp3 = if al_eq(ir5, ir4) {
            sp2
        } else {
            xa_be_a64_peep_split_blks_ex(
                ir5,
                0,
                None,
                None,
                None,
                0,
                0,
                477630463,
                477626369,
                call_use_m,
                raw_mv_p,
                None,
                HashMap::new(),
                None
            )
        };
        let lm3 = (if al_eq(ir5, ir4) { lm2 } else { nth(1, sp3) });
        let li3 = if al_eq(ir5, ir4) {
            li2
        } else {
            xa_be_a64_peep_live_solve(
                if al_truthy(&(single_ret_p)) {
                    xa_be_a64_pp_fix_ret_live(nth(0, sp3), None)
                } else {
                    nth(0, sp3)
                },
                lm3,
                HashMap::new(),
                477626369,
                call_use_m,
                8
            )
        };
        let ir6 = xa_be_a64_pp_hoist_arg_base(ir5, lm3, li3, call_use_m, single_ret_p, raw_mv_p);
        let sp4 = if al_eq(ir6, ir5) {
            sp3
        } else {
            xa_be_a64_peep_split_blks_ex(
                ir6,
                0,
                None,
                None,
                None,
                0,
                0,
                477630463,
                477626369,
                call_use_m,
                raw_mv_p,
                None,
                HashMap::new(),
                None
            )
        };
        let lm4 = (if al_eq(ir6, ir5) { lm3 } else { nth(1, sp4) });
        let li4 = if al_eq(ir6, ir5) {
            li3
        } else {
            xa_be_a64_peep_live_solve(
                if al_truthy(&(single_ret_p)) {
                    xa_be_a64_pp_fix_ret_live(nth(0, sp4), None)
                } else {
                    nth(0, sp4)
                },
                lm4,
                HashMap::new(),
                477626369,
                call_use_m,
                8
            )
        };
        xa_be_a64_pp_hoist_seg_base(ir6, lm4, li4, call_use_m, single_ret_p, raw_mv_p)
    }
}

/// Selftest-compatible 4-arg wrapper for `xa-be-a64-post-peep-ex`.
// local
fn xa_be_a64_post_peep(ir: Val, call_use_m: Val, single_ret_p: Val, raw_mv_p: Val) -> Val {
    xa_be_a64_post_peep_ex(ir, call_use_m, single_ret_p, raw_mv_p, 0, None)
}

/// Recover the ordered vector inputs of one scalarized fused-subtract lane. None of the erased SSA names may escape.
// local
fn xa_be_a64_fmls_lane(is: Val, i: Val, k: Val, ety: Val, dst: Val, off: Val, base_d: Val, uses: Val) -> Val {
    let ia = al_vec_ref(is, i);
    let ib = al_vec_ref(is, al_wrap((i + 1)));
    let ic = al_vec_ref(is, al_wrap((i + 2)));
    let f = al_vec_ref(is, al_wrap((i + 3)));
    let st = al_vec_ref(is, al_wrap((i + 4)));
    let a = xa_be_a64_fmls_extract(ia, k, ety, uses);
    let b = xa_be_a64_fmls_extract(ib, k, ety, uses);
    let c = xa_be_a64_fmls_extract(ic, k, ety, uses);
    let sd = xa_be_a64_fmls_single_dst(f, ety, uses);
    let delta = al_wrap((base_d + al_wrap((k * (if (ety == "f64") { 8 } else { 4 })))));
    if (al_truthy(&(a)) &&
        al_truthy(&(b)) &&
        al_truthy(&(c)) &&
        al_truthy(&(sd)) &&
        (xa_air_inst_op(f) == "l.fmsub") &&
        (xa_air_inst_args(f) == vec![tail(a), tail(b), tail(c)]) &&
        (xa_air_inst_op(st) == "l.storex") &&
        xa_air_inst_attrs(st).is_none() &&
        (xa_air_inst_args(st) == vec![vec![sym("imm-type"), ety], dst, off, vec![sym("imm-i"), 1], vec![sym("imm-i"), delta], sd])) {
        vec![head(a), head(b), head(c)]
    } else {
        None
    }
}

/// Match one scalar destination consumed exactly once, so deleting or retyping it cannot affect another use.
// local
fn xa_be_a64_fmls_single_dst(ins: Val, ety: Val, uses: Val) -> Val {
    let ds = xa_air_inst_dsts(ins);
    let nm = xa_air_v_dst_name(head(ds));
    if (pairp(ds) && tail(ds).is_none() && (xa_air_v_dst_type(head(ds)) == ety) && (uses.get(nm) == 1)) {
        vec![sym("var"), nm]
    } else {
        None
    }
}

/// Match a lane extraction precisely; using bitcasts or a different lane number is not equivalent.
// local
fn xa_be_a64_fmls_extract(ins: Val, k: Val, ety: Val, uses: Val) -> Val {
    if (xa_air_inst_op(ins) == "v.extract") {
        let as_ = xa_air_inst_args(ins);
        let v = nth(1, as_);
        let d = xa_be_a64_fmls_single_dst(ins, ety, uses);
        if (al_truthy(&(d)) &&
            al_eq(xa_air_v_op_tag(v), sym("var")) &&
            (as_ == vec![vec![sym("imm-type"), ety], v, vec![sym("imm-i"), k]])) {
            cons(v, d)
        } else {
            None
        }
    } else {
        None
    }
}

/// Require the same ordered inputs, base and offset for all contiguous lane stores.
// local
fn xa_be_a64_fmls_lanes_p(is: Val, i: Val, k: Val, n: Val, ety: Val, dst: Val, off: Val, base_d: Val, uses: Val, args: Val) -> Val {
    if (k == n) {
        true
    } else {
        if (xa_be_a64_fmls_lane(is, i, k, ety, dst, off, base_d, uses) == args) {
            xa_be_a64_fmls_lanes_p(is, al_wrap((i + 5)), al_wrap((k + 1)), n, ety, dst, off, base_d, uses, args)
        } else {
            None
        }
    }
}

/// Keep the portable AIR scalarized. AArch64 can combine exactly 16 bytes into FMLS + STR Q on an Alien vector,
/// preserving non-zero folded `l.storex` base displacements (e.g. +11 header offset) via an `l.add` offset op.
// local
fn xa_be_a64_fmls_group(is: Val, i: Val, vt: Val, uses: Val, tid: Val) -> Val {
    let f = al_vec_ref(is, al_wrap((i + 3)));
    let st = al_vec_ref(is, al_wrap((i + 4)));
    let sa = xa_air_inst_args(st);
    let ety = xa_air_v_dst_type(head(xa_air_inst_dsts(f)));
    let n = (if (ety == "f64") { 2 } else { (if (ety == "f32") { 4 } else { 0 }) });
    let ty = vec![sym("vec"), ety, n];
    let has_st = (
        (xa_air_inst_op(st) == "l.storex") &&
        ((xa_list_len(sa) == 6) && al_eq(xa_air_v_op_tag(nth(4, sa)), sym("imm-i")))
    );
    let dst = (if al_truthy(&(has_st)) { nth(1, sa) } else { None });
    let off = (if al_truthy(&(has_st)) { nth(2, sa) } else { None });
    let base_d = (if al_truthy(&(has_st)) { xa_air_v_op_arg1(nth(4, sa)) } else { -1 });
    let as_ = if (al_truthy(&(has_st)) &&
            numberp(base_d) &&
            (!f64p(base_d)) &&
            al_truthy(&(xa_air_l_fixnum_fits(base_d))) &&
            (base_d >= 0) &&
            (base_d <= 4095) &&
            (n > 0) &&
            (al_wrap((i + al_wrap((n * 5)))) <= is.len()) &&
            al_truthy(&(xa_air_v_type_is_p(xa_air_v_op_type(dst, vt), "val"))) &&
            al_truthy(&(xa_air_v_type_is_p(xa_air_v_op_type(off, vt), "i64")))) {
        xa_be_a64_fmls_lane(is, i, 0, ety, dst, off, base_d, uses)
    } else {
        None
    };
    if (al_truthy(&(as_)) &&
        al_truthy(&(xa_air_type_eq_p(xa_air_v_op_type(nth(0, as_), vt), ty))) &&
        al_truthy(&(xa_air_type_eq_p(xa_air_v_op_type(nth(1, as_), vt), ty))) &&
        al_truthy(&(xa_air_type_eq_p(xa_air_v_op_type(nth(2, as_), vt), ty))) &&
        al_truthy(&(xa_be_a64_fmls_lanes_p(is, al_wrap((i + 5)), 1, n, ety, dst, off, base_d, uses, as_)))) {
        let nm = xa_air_v_dst_name(head(xa_air_inst_dsts(f)));
        let op = xa_air_mk_inst(vec![vec![nm, ty]], "v.a64.fmls", as_, None, xa_air_inst_src(f), None);
        if (base_d == 0) {
            let ss = xa_air_mk_inst(
                None,
                "v.store",
                vec![vec![sym("imm-type"), ty], dst, off, vec![sym("var"), nm]],
                None,
                None,
                None
            );
            cons(tid, vec![al_wrap((n * 5)), op, ss])
        } else if al_eq(xa_air_v_op_tag(off), sym("imm-i")) {
            let ss = xa_air_mk_inst(
                None,
                "v.store",
                vec![
                    vec![sym("imm-type"), ty],
                    dst,
                    vec![sym("imm-i"), (xa_air_v_op_arg1(off) + base_d)],
                    vec![sym("var"), nm]
                ],
                None,
                None,
                None
            );
            cons(tid, vec![al_wrap((n * 5)), op, ss])
        } else {
            let fr = xa_air_opt_fresh_var("_a64_fmls_off_", tid, vt);
            let onm = head(fr);
            let oa = xa_air_mk_inst(
                vec![vec![onm, "i64"]],
                "l.add",
                vec![off, vec![sym("imm-i"), base_d]],
                None,
                None,
                None
            );
            let ss = xa_air_mk_inst(
                None,
                "v.store",
                vec![vec![sym("imm-type"), ty], dst, vec![sym("var"), onm], vec![sym("var"), nm]],
                None,
                None,
                None
            );
            cons(tail(fr), vec![al_wrap((n * 5)), oa, op, ss])
        }
    } else {
        None
    }
}

/// Cheap prefilter for the first lane; exact validation happens before the backend changes any instruction.
// local
fn xa_be_a64_fmls_candidate_p(is: Val, i: Val) -> Val {
    (
        (al_wrap((i + 10)) <= is.len()) &&
        (
            (xa_air_inst_op(al_vec_ref(is, i)) == "v.extract") &&
            (xa_air_inst_op(al_vec_ref(is, al_wrap((i + 3)))) == "l.fmsub")
        )
    )
}

/// Rebuild only changed blocks, and compute function-wide use counts lazily on the first candidate.
// local
fn xa_be_a64_fmls_walk(bs: Val, b: Val, i: Val, vt: Val, uses: Val, tid: Val, changed: Val) -> Val {
    if (b == bs.len()) {
        if al_truthy(&(changed)) {
            bs
        } else {
            None
        }
    } else {
        let blk = al_vec_ref(bs, b);
        let is = xa_air_blk_insts(blk);
        if (i == is.len()) {
            xa_be_a64_fmls_walk(bs, al_wrap((b + 1)), 0, vt, uses, tid, changed)
        } else if (!(al_truthy(&(xa_be_a64_fmls_candidate_p(is, i))))) {
            xa_be_a64_fmls_walk(bs, b, al_wrap((i + 1)), vt, uses, tid, changed)
        } else {
            let um = if al_truthy(&(uses)) {
                uses
            } else {
                xa_air_opt_count_uses_blks(bs, 0, bs.len(), HashMap::new())
            };
            let gr = xa_be_a64_fmls_group(is, i, vt, um, tid);
            if gr.is_none() {
                xa_be_a64_fmls_walk(bs, b, al_wrap((i + 1)), vt, um, tid, changed)
            } else {
                let r = tail(gr);
                let out = xa_be_a64_fmls_replace(is, i, r);
                let bb = xa_air_mk_blk(
                    b,
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    out,
                    xa_air_blk_term(blk),
                    xa_air_blk_attrs(blk)
                );
                xa_be_a64_fmls_walk(vec_set(bs, b, bb), b, al_wrap((i + xa_list_len(tail(r)))), vt, um, head(gr), true)
            }
        }
    }
}

/// Replace the verified run and retain the surrounding instruction order.
// local
fn xa_be_a64_fmls_replace(is: Val, i: Val, r: Val) -> Val {
    xa_air_list_to_vec(
        xa_rev_prepend(
            xa_air_opt_vec_to_rev_list(is, 0, i, None),
            xa_append_fast(
                tail(r),
                reverse(xa_air_opt_vec_to_rev_list(is, al_wrap((i + head(r))), is.len(), None))
            )
        )
    )
}

/// Run the combine before allocation so all three packed inputs and any spilled result get correct live ranges.
// local
fn xa_be_a64_fmls_combine(fn_: Val) -> Val {
    let bs = xa_air_fn_blocks(fn_);
    let out = xa_be_a64_fmls_walk(bs, 0, 0, xa_air_fn_valtbl(fn_), None, 0, None);
    if al_truthy(&(out)) {
        xa_air_opt_rebuild_fn_bi(fn_, out, xa_air_fn_blkidx(fn_))
    } else {
        fn_
    }
}

/// MIR build plus allocation `(air-fn mir-res ra-res)` with optional NHR non-safepoint map and AArch64 IPRA leaf clobbers,
/// after every dual-width `lv-avx2` arm is legalized into paired 2x128-bit NEON ops (xa-be-a64-neon-w256-fn, falling back
/// to xa-air-opt-lv-avx2-strip-fn on unsupported shapes) and the GC-root rule R1 product tag legalization (xa-air-l-r1w-fn).
pub fn xa_be_a64_ra_remat_nhr_ipra(air_fn00: Val, fast_ra_p: Val, check_p: Val, target: Val, fn_lbl_map: Val, nhr_m: Val, ipra_m: Val, csp_on: Val) -> Val {
    let air_fn0 = xa_be_a64_neon_f32_quiet_fn(xa_be_a64_fmls_combine(xa_air_l_r1w_fn(xa_be_a64_neon_w256_fn(air_fn00))));
    let air_fn = (if al_truthy(&(fast_ra_p)) { air_fn0 } else { xa_air_ra_remat_presplit(air_fn0, target) });
    let mir0 = xa_be_a64_ipra_apply(xa_be_a64_build_mir_with_scan_nhr_csp(air_fn, target, fn_lbl_map, nhr_m, csp_on), air_fn, ipra_m);
    let ra0 = if al_truthy(&(fast_ra_p)) {
        xa_air_ra_allocate_fast_opts(nth(0, mir0), target, check_p)
    } else {
        xa_air_ra_allocate_opts(nth(0, mir0), target, check_p)
    };
    let fn1 = if al_truthy(&(fast_ra_p)) {
        None
    } else {
        xa_air_ra_remat_fn(air_fn, nth(0, mir0), ra0, target)
    };
    if fn1.is_none() {
        vec![air_fn, mir0, ra0]
    } else {
        let mir1 = xa_be_a64_ipra_apply(xa_be_a64_build_mir_with_scan_nhr_csp(fn1, target, fn_lbl_map, nhr_m, csp_on), fn1, ipra_m);
        let ra1 = xa_air_ra_allocate_opts(nth(0, mir1), target, check_p);
        if al_truthy(&(xa_air_ra_remat_better_p(ra0, ra1))) {
            vec![fn1, mir1, ra1]
        } else {
            vec![air_fn, mir0, ra0]
        }
    }
}

/// `xa-be-a64-ra-remat` lowering direct calls to members of the NHR callee map `nhr-m` as non-safepoint calls.
pub fn xa_be_a64_ra_remat_nhr(air_fn0: Val, fast_ra_p: Val, check_p: Val, target: Val, fn_lbl_map: Val, nhr_m: Val) -> Val {
    xa_be_a64_ra_remat_nhr_ipra(air_fn0, fast_ra_p, check_p, target, fn_lbl_map, nhr_m, None, true)
}

/// MIR build plus allocation `(air-fn mir-res ra-res)` with optional AArch64 IPRA narrowed leaf call clobbers.
pub fn xa_be_a64_ra_remat_ipra(air_fn0: Val, fast_ra_p: Val, check_p: Val, target: Val, fn_lbl_map: Val, ipra_m: Val) -> Val {
    xa_be_a64_ra_remat_nhr_ipra(air_fn0, fast_ra_p, check_p, target, fn_lbl_map, None, ipra_m, true)
}

/// MIR build plus allocation `(air-fn mir-res ra-res)`: small constants live across a safepoint are first cloned at
/// their uses (xa-air-ra-remat-presplit); if the allocator still spills one, the function is re-lowered once with the
/// spilled constants rematerialized (xa-air-ra-remat-fn) when that keeps the frame no larger. The O(N) fast
/// allocator does neither.
pub fn xa_be_a64_ra_remat(air_fn0: Val, fast_ra_p: Val, check_p: Val, target: Val, fn_lbl_map: Val) -> Val {
    xa_be_a64_ra_remat_ipra(air_fn0, fast_ra_p, check_p, target, fn_lbl_map, None)
}

/// True when every RA remat fixture source rematerializes through both real backend MIR builders with a smaller frame.
pub fn xa_be_a64_remat_st_loop(srcs: Val, tx: Val, ta: Val) -> Val {
    if srcs.is_none() {
        true
    } else {
        let f = tail(xa_air_parse_func(head(xa_std_parse_lisp(head(srcs)))));
        if (al_truthy(&(xa_air_ra_bs_remat_ok_p(
                f,
                xa_be_x64_build_mir(f, tx),
                xa_be_x64_ra_remat(f, None, true, tx, None),
                tx
            ))) &&
            al_truthy(&(xa_air_ra_bs_remat_ok_p(
                f,
                xa_be_a64_build_mir_with_scan(f, ta, None),
                xa_be_a64_ra_remat(f, None, true, ta, None),
                ta
            )))) {
            xa_be_a64_remat_st_loop(tail(srcs), tx, ta)
        } else {
            None
        }
    }
}

/// Backend-level remat gate (`--call xa-be-a64-remat-selftest`): `(t "remat" 2)` when both fixtures pass on both targets.
pub fn xa_be_a64_remat_selftest() -> Val {
    let srcs = vec![xa_air_ra_bs_remat_src(), xa_air_ra_bs_remat_src2()];
    vec![
        xa_be_a64_remat_st_loop(srcs, xa_air_ra_target_x64(), xa_air_ra_target_a64()),
        "remat",
        xa_list_len(srcs)
    ]
}

/// `xa-be-a64-compile-fn-with-tgt-sv` with no-heap-regs facts `nhr` and optional module IPRA state `ipra`.
pub fn xa_be_a64_compile_fn_with_tgt_sv_nhr_ipra(air_l_fn0: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, fast_ra_p: Val, check_p: Val, target: Val, sv_m: Val, nhr: Val, ipra: Val) -> Val {
    let fattrs = xa_air_fn_attrs(air_l_fn0);
    if al_truthy(&(xa_air_v_has_attr_p(fattrs, "a64-aead-hw"))) {
        let fname = xa_air_fn_name(air_l_fn0);
        xa_air_ok(
            vec![
                xa_a64_aead_leaf_ir(fname, xa_be_a64_fn_lbl(fname, fn_lbl_map)),
                cmod,
                vec![0, 0, 0, sym("fast")]
            ]
        )
    } else if al_truthy(&(xa_air_v_has_attr_p(fattrs, "a64-media-hw"))) {
        let fname = xa_air_fn_name(air_l_fn0);
        xa_air_ok(
            vec![
                xa_a64_media_leaf_ir(fname, xa_be_a64_fn_lbl(fname, fn_lbl_map)),
                cmod,
                vec![0, 0, 0, sym("fast")]
            ]
        )
    } else if (al_truthy(&(xa_air_v_has_attr_p(fattrs, "hw-sha1"))) &&
        al_truthy(&(xa_air_v_has_attr_p(fattrs, "noguard"))) &&
        (xa_air_fn_name(air_l_fn0) == "rt_sha1_blocks_shani")) {
        xa_air_ok(
            vec![
                xa_a64_sha1_hw_ir(xa_be_a64_fn_lbl("rt_sha1_blocks_shani", fn_lbl_map)),
                cmod,
                vec![0, 0, 0, sym("fast")]
            ]
        )
    } else {
        xa_be_a64_compile_air_fn_sv_ipra(air_l_fn0, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target, sv_m, nhr, ipra, None)
    }
}

/// Dump-evidence compile of one AIR-L function (checked, no IPRA): the payload of xa-be-a64-compile-fn-with-tgt-sv-nhr
/// extended with the entry's ` (ev 1 ...)` text bound to the compiled AIR-L function (xa-be-a64-csp-bind-ev) and that
/// function itself, which the dump prints as its AIR-L.
pub fn xa_be_a64_compile_fn_ev(air_l_fn0: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, target: Val, sv_m: Val, nhr: Val) -> Val {
    let fattrs = xa_air_fn_attrs(air_l_fn0);
    if al_truthy(&(xa_air_v_has_attr_p(fattrs, "a64-aead-hw"))) {
        let fname = xa_air_fn_name(air_l_fn0);
        let ir = xa_a64_aead_leaf_ir(fname, xa_be_a64_fn_lbl(fname, fn_lbl_map));
        xa_air_ok(vec![ir, cmod, vec![0, 0, 0, sym("fast")], xa_be_a64_mir_dump_ev(air_l_fn0, ir), air_l_fn0])
    } else if al_truthy(&(xa_air_v_has_attr_p(fattrs, "a64-media-hw"))) {
        let fname = xa_air_fn_name(air_l_fn0);
        let ir = xa_a64_media_leaf_ir(fname, xa_be_a64_fn_lbl(fname, fn_lbl_map));
        xa_air_ok(vec![ir, cmod, vec![0, 0, 0, sym("fast")], xa_be_a64_mir_dump_ev(air_l_fn0, ir), air_l_fn0])
    } else if (al_truthy(&(xa_air_v_has_attr_p(fattrs, "hw-sha1"))) &&
        al_truthy(&(xa_air_v_has_attr_p(fattrs, "noguard"))) &&
        (xa_air_fn_name(air_l_fn0) == "rt_sha1_blocks_shani")) {
        let ir = xa_a64_sha1_hw_ir(xa_be_a64_fn_lbl("rt_sha1_blocks_shani", fn_lbl_map));
        xa_air_ok(vec![ir, cmod, vec![0, 0, 0, sym("fast")], xa_be_a64_mir_dump_ev(air_l_fn0, ir), air_l_fn0])
    } else {
        xa_be_a64_compile_air_fn_sv_ipra(air_l_fn0, fn_lbl_map, data_map, cmod, None, true, target, sv_m, nhr, None, true)
    }
}

/// `xa-be-a64-compile-fn-with-tgt-sv` with no-heap-regs facts `nhr` (nil, `'local`, or a module NHR map).
pub fn xa_be_a64_compile_fn_with_tgt_sv_nhr(air_l_fn0: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, fast_ra_p: Val, check_p: Val, target: Val, sv_m: Val, nhr: Val) -> Val {
    xa_be_a64_compile_fn_with_tgt_sv_nhr_ipra(air_l_fn0, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target, sv_m, nhr, None)
}

/// Compile one AIR-L function to peephole-optimized AArch64 IR using a prebuilt RA target, optional `sv-m`, and optional IPRA state.
pub fn xa_be_a64_compile_fn_with_tgt_ipra(air_l_fn0: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, fast_ra_p: Val, check_p: Val, target: Val, sv_m: Val, ipra: Val) -> Val {
    xa_be_a64_compile_fn_with_tgt_sv_nhr_ipra(air_l_fn0, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target, sv_m, None, ipra)
}

/// Compile one AIR-L function body to peephole-optimized AArch64 IR with resolved NHR call facts `nhr` and optional IPRA state.
// local
fn xa_be_a64_compile_air_fn_sv_ipra(air_l_fn0: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, fast_ra_p: Val, check_p: Val, target: Val, sv_m: Val, nhr: Val, ipra: Val, ev_p: Val) -> Val {
    let air_l_fn0b = (if al_truthy(&(fast_ra_p)) { air_l_fn0 } else { xa_be_a64_hoist_loop_consts(air_l_fn0) });
    let ipra_m = (if ipra.is_none() { None } else { ipra[1] });
    let ipra_lbl_m = (if ipra.is_none() { None } else { ipra[2] });
    let rm = xa_be_a64_ra_remat_nhr_ipra(air_l_fn0b, fast_ra_p, check_p, target, fn_lbl_map, xa_be_a64_nhr_resolve(nhr, air_l_fn0b, cmod, fast_ra_p), ipra_m, xa_be_a64_csp_mode_ok_p(cmod, fast_ra_p, fn_lbl_map));
    let air_l_fn = nth(0, rm);
    let mir_res = nth(1, rm);
    let mfn = nth(0, mir_res);
    let vmap = nth(1, mir_res);
    let bmap = nth(3, mir_res);
    let clo_self_vids = nth(4, mir_res);
    let fscan = nth(5, mir_res);
    let call_use_m = xa_be_a64_ipra_patch_cuse(nth(6, mir_res), ipra_lbl_m);
    let ra_res = nth(2, rm);
    let ra_chk = if al_truthy(&(check_p)) {
        xa_air_ra_check_result(mfn, target, ra_res)
    } else {
        vec![true, None]
    };
    if (nth(0, ra_chk)).is_none() {
        xa_air_err(concat("Post-RA check failed in ", concat(xa_air_fn_name(air_l_fn), concat(": ", xa_be_a64_join_errs(nth(1, ra_chk))))))
    } else {
        let fname = xa_air_fn_name(air_l_fn);
        let noguard_p = xa_air_v_has_attr_p(xa_air_fn_attrs(air_l_fn), "noguard");
        let blks = xa_air_fn_blocks(air_l_fn);
        let nblks = xa_air_v_nblks(blks);
        let bl_res = xa_be_a64_reserve_blk_lbls(nblks, cmod);
        let blk_lbl_map = head(bl_res);
        let cmod1 = tail(bl_res);
        let loc_map = al_or(xa_air_ra_res_loc_vec(ra_res), || xa_air_ra_res_loc_map(ra_res));
        let n_vregs = xa_air_ra_mfn_vregs(mfn).len();
        let use_cnt_m = cons(vmap, xa_be_a64_count_fn_uses_v(blks, nblks, vmap, n_vregs));
        let has_sw = nth(2, fscan);
        let has_fp = nth(3, fscan);
        let bjoin_m0 = xa_be_a64_build_bool_joins(blks, 0, nblks, use_cnt_m, HashMap::new());
        let bjoin_m = (if (bjoin_m0.len() == 0) { None } else { bjoin_m0 });
        let emit_ord0 = xa_be_a64_partition_cold_order_ex(xa_air_ra_res_order(ra_res), blks, bjoin_m, None, None);
        let emit_ord = head(xa_air_opt_loop_layout(emit_ord0, blks, bmap, None, None));
        let leaf_plan = xa_be_leaf_c_abi_plan(data_map);
        let leaf_cabi_p = (!leaf_plan.is_none());
        let fr0 = xa_be_a64_build_frame_with_scan(air_l_fn, mfn, ra_res, nth(2, mir_res), fscan, leaf_cabi_p);
        let em0r = xa_be_a64_emit_fn_body_ex(air_l_fn, ra_res, loc_map, vmap, fr0, target, clo_self_vids, fn_lbl_map, data_map, blk_lbl_map, bmap, use_cnt_m, bjoin_m, emit_ord, has_sw, cmod1, ev_p);
        let em0 = xa_be_a64_ev_strip_em(ev_p, em0r);
        let need_retry = if al_truthy(&(xa_be_a64_fr_frameless_p(fr0))) {
            xa_be_a64_ir_uses_neg_fp_p(head(em0))
        } else {
            None
        };
        let fr = if al_truthy(&(need_retry)) {
            xa_be_a64_build_frame_with_scan(air_l_fn, mfn, ra_res, nth(2, mir_res), fscan, true)
        } else {
            fr0
        };
        let emr = if al_truthy(&(need_retry)) {
            xa_be_a64_emit_fn_body_ex(air_l_fn, ra_res, loc_map, vmap, fr, target, clo_self_vids, fn_lbl_map, data_map, blk_lbl_map, bmap, use_cnt_m, bjoin_m, emit_ord, has_sw, cmod1, ev_p)
        } else {
            em0r
        };
        let em = (if al_truthy(&(need_retry)) { xa_be_a64_ev_strip_em(ev_p, emr) } else { em0 });
        let safe_slot_min = (if al_truthy(&(has_fp)) { 0 } else { (if (xa_be_a64_fr_alloca_base(fr) < 0) { xa_be_a64_fr_tmp3(fr) } else { -1000000000 }) });
        let isr_p = xa_air_v_has_attr_p(xa_air_fn_attrs(air_l_fn), "isr");
        let raw_mv_p = xa_air_int_fn_raw_mv_p(air_l_fn);
        let bp_lbls = xa_be_a64_bp_lbl_map(blks, 0, nblks, blk_lbl_map, HashMap::new());
        let ir_pre = (if al_truthy(&(isr_p)) { head(em) } else { xa_be_a64_peep_pre(head(em)) });
        let ir_peep = if al_truthy(&(isr_p)) {
            ir_pre
        } else {
            xa_be_a64_peephole_core_sv_bp(ir_pre, safe_slot_min, has_sw, call_use_m, sv_m, raw_mv_p, bp_lbls)
        };
        let ir_tco = if (al_truthy(&(isr_p)) || al_truthy(&(raw_mv_p)) || al_truthy(&(leaf_cabi_p))) {
            ir_peep
        } else {
            xa_be_a64_peep_sibling_tco(ir_peep, fr, has_fp, sv_m)
        };
        let ir_rcs = if (al_truthy(&(isr_p)) || al_truthy(&(leaf_cabi_p))) {
            ir_tco
        } else {
            xa_be_a64_remap_callee_saved_ex(ir_tco, fr, clo_self_vids, has_fp, call_use_m, raw_mv_p)
        };
        let ir_dss = if al_truthy(&(isr_p)) {
            ir_rcs
        } else {
            xa_be_a64_dead_slot_stores(ir_rcs, fr, safe_slot_min, has_fp)
        };
        let ir_trim = xa_be_a64_trim_frame(ir_dss, fr);
        let ir_ccsw = if (al_truthy(&(isr_p)) || al_truthy(&(leaf_cabi_p))) {
            ir_trim
        } else {
            xa_be_a64_cold_call_sw_ex(ir_trim, fr, clo_self_vids, has_fp, call_use_m, raw_mv_p, tail(em))
        };
        let sw_res = if (al_truthy(&(isr_p)) ||
                al_truthy(&(leaf_cabi_p)) ||
                (al_truthy(&(raw_mv_p)) &&
                    al_truthy(&(xa_be_a64_ir_has_exact_op_p(ir_ccsw, vec![sym("str-x"), 31, 28, 224]))))) {
            cons(ir_ccsw, tail(em))
        } else {
            xa_be_a64_shrink_wrap(ir_ccsw, fr, noguard_p, has_fp, tail(em))
        };
        let ir_scm = (if al_truthy(&(isr_p)) { head(sw_res) } else { xa_be_a64_peep_sink_cold_mov(head(sw_res)) });
        let ir_thr = xa_be_a64_peep_thread_jmps_late(ir_scm, bp_lbls);
        let has_vol = xa_be_a64_fn_has_vol_p(blks, 0, nblks);
        let ir_post = (if al_truthy(&(isr_p)) { ir_thr } else { xa_be_a64_peep_post(ir_thr) });
        let ir_pair = if al_truthy(&(leaf_cabi_p)) {
            ir_post
        } else {
            xa_be_a64_peep_pair_ldst_bp(ir_post, (if al_truthy(&(has_vol)) { has_vol } else { isr_p }), bp_lbls)
        };
        let ir_relo = if al_truthy(&(isr_p)) {
            ir_pair
        } else {
            xa_be_a64_peep_final_reloads(ir_pair, safe_slot_min, None)
        };
        let no_tc_p = xa_air_v_has_attr_p(xa_air_fn_attrs(air_l_fn), "no-tc");
        let single_ret_p = if al_truthy(&(no_tc_p)) {
            if (!al_truthy(&(raw_mv_p))) {
                if (xa_list_len(xa_air_fn_rets(air_l_fn)) <= 1) {
                    xa_be_a64_no_mv_fwd_blks_p(blks, 0, nblks)
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        };
        let ir_pp = if (al_truthy(&(isr_p)) || al_truthy(&(leaf_cabi_p))) {
            ir_relo
        } else {
            xa_be_a64_strip_sv_nomv(
                xa_be_a64_post_peep_ex(ir_relo, call_use_m, single_ret_p, raw_mv_p, safe_slot_min, (if al_truthy(&(has_vol)) { has_vol } else { isr_p })),
                air_l_fn
            )
        };
        let new_cmod = tail(sw_res);
        let n_gc_slots = xa_be_a64_fr_n_tot(fr);
        let tot_bytes = xa_be_a64_fr_tot_below(fr);
        let ir_list = if (al_truthy(&(isr_p)) || al_truthy(&(leaf_cabi_p))) {
            ir_pp
        } else {
            xa_be_a64_compact_raw_frame(ir_pp, no_tc_p, noguard_p, xa_be_a64_fr_counted_p(fr), has_fp, ipra_lbl_m)
        };
        let min_guard = (if al_truthy(&(xa_be_a64_fr_frameless_p(fr))) { 0 } else { al_wrap((tot_bytes + 16)) });
        let chk = if al_truthy(&(check_p)) {
            xa_be_a64_check_ir_full(ir_list, xa_be_a64_fr_counted_p(fr), n_gc_slots, noguard_p, min_guard)
        } else {
            cons(true, None)
        };
        let dfin = xa_dws_a64_finish_fn(
            ir_list,
            tail(em),
            xa_be_a64_fn_lbl(fname, fn_lbl_map),
            air_l_fn,
            loc_map,
            vmap,
            fr,
            (!(al_eq(ir_rcs, ir_tco))),
            (!(al_eq(ir_list, ir_pp))),
            new_cmod,
            ev_p
        );
        if head(chk).is_none() {
            xa_air_err(concat("Post-emission A64 IR check failed in ", concat(fname, concat(": ", xa_be_a64_join_errs(tail(chk))))))
        } else {
            xa_air_ok(
                xa_be_a64_ev_payload(
                    ev_p,
                    head(dfin),
                    tail(dfin),
                    vec![
                        n_vregs,
                        n_gc_slots,
                        tot_bytes,
                        xa_air_ra_res_mode(ra_res),
                        if al_truthy(&(leaf_cabi_p)) {
                            xa_be_a64_leaf_param_homes(air_l_fn, leaf_plan, loc_map, vmap, fr)
                        } else {
                            None
                        }
                    ],
                    vec![
                        air_l_fn,
                        mfn,
                        ra_res,
                        emit_ord,
                        fn_lbl_map,
                        head(emr),
                        head(em),
                        vmap,
                        loc_map,
                        blk_lbl_map,
                        xa_be_a64_own_chain(
                            ev_p,
                            if al_truthy(&(ev_p)) {
                                tail(xa_be_a64_ev_split(head(emr), -1, -1, None, None, None, None))
                            } else {
                                None
                            },
                            vec![
                                head(em),
                                ir_pre,
                                ir_peep,
                                ir_tco,
                                ir_rcs,
                                ir_dss,
                                ir_trim,
                                ir_ccsw,
                                head(sw_res),
                                ir_scm,
                                ir_thr,
                                ir_post,
                                ir_pair,
                                ir_relo,
                                ir_pp,
                                ir_list
                            ]
                        ),
                        None,
                        fr
                    ]
                )
            )
        }
    }
}

/// Compile one AIR-L function to peephole-optimized AArch64 IR using a prebuilt RA target and optional `sv-m`.
pub fn xa_be_a64_compile_fn_with_tgt_sv(air_l_fn0: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, fast_ra_p: Val, check_p: Val, target: Val, sv_m: Val) -> Val {
    xa_be_a64_compile_fn_with_tgt_ipra(air_l_fn0, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target, sv_m, None)
}

/// Compile one AIR-L function to peephole-optimized AArch64 IR using a prebuilt RA target: MIR build,
/// full or fast RA, optimistic frameless emission with automatic framed retry, and optional IR check.
pub fn xa_be_a64_compile_fn_with_tgt(air_l_fn: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, fast_ra_p: Val, check_p: Val, target: Val) -> Val {
    xa_be_a64_compile_fn_with_tgt_sv(air_l_fn, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target, None)
}

/// Compile one AIR-L function to peephole-optimized AArch64 IR using a fresh AArch64 RA target.
pub fn xa_be_a64_compile_fn_opts(air_l_fn: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, fast_ra_p: Val, check_p: Val) -> Val {
    xa_be_a64_compile_fn_with_tgt(air_l_fn, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, xa_air_ra_target_a64())
}

/// Compile one AIR-L function to AArch64 IR with post-RA and post-emission checks enabled.
pub fn xa_be_a64_compile_fn(air_l_fn: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, fast_ra_p: Val) -> Val {
    xa_be_a64_compile_fn_opts(air_l_fn, fn_lbl_map, data_map, cmod, fast_ra_p, true)
}

/// Build a lookup map from AIR module `(data name kind payload)` declarations.
pub fn xa_be_a64_build_data_map_loop(entries: Val, dm: Val) -> Val {
    if entries.is_none() {
        dm
    } else {
        let d = head(entries);
        xa_be_a64_build_data_map_loop(tail(entries), map_put(dm, (nth(0, d)).to_string(), vec![(nth(1, d)).to_string(), nth(2, d)]))
    }
}

/// Compile a list of AIR-L functions sequentially with a hoisted RA target and optional module IPRA while threading `cmod`.
// local
fn xa_be_a64_compile_mod_loop_ipra(funcs: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, fast_ra_p: Val, check_p: Val, target: Val, ipra: Val, acc: Val) -> Val {
    if funcs.is_none() {
        xa_air_ok(vec![reverse(acc), cmod])
    } else {
        let fn_ = head(funcs);
        let res = xa_be_a64_compile_fn_with_tgt_ipra(fn_, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target, None, ipra);
        if al_truthy(&(xa_air_err_p(res))) {
            res
        } else {
            let payload = tail(res);
            let fn_ir = nth(0, payload);
            let cmod1 = nth(1, payload);
            let ipra1 = xa_be_a64_ipra_record(ipra, fn_, fn_ir);
            xa_be_a64_compile_mod_loop_ipra(tail(funcs), fn_lbl_map, data_map, cmod1, fast_ra_p, check_p, target, ipra1, cons(xa_be_a64_ipra_align(fn_ir, fn_, ipra), acc))
        }
    }
}

/// Compile a list of AIR-L functions sequentially with a hoisted RA target while threading `cmod`.
pub fn xa_be_a64_compile_mod_loop_with_tgt(funcs: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, fast_ra_p: Val, check_p: Val, target: Val, acc: Val) -> Val {
    xa_be_a64_compile_mod_loop_ipra(funcs, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target, xa_be_a64_ipra_init(funcs), acc)
}

/// Compile a list of AIR-L functions sequentially while hoisting the AArch64 RA target once.
pub fn xa_be_a64_compile_mod_loop_opts(funcs: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, fast_ra_p: Val, check_p: Val, acc: Val) -> Val {
    xa_be_a64_compile_mod_loop_with_tgt(funcs, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, xa_air_ra_target_a64(), acc)
}

/// Compile a module's functions sequentially with post-RA and post-emission checks enabled.
pub fn xa_be_a64_compile_mod_loop(funcs: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, fast_ra_p: Val, acc: Val) -> Val {
    xa_be_a64_compile_mod_loop_opts(funcs, fn_lbl_map, data_map, cmod, fast_ra_p, true, acc)
}

/// Fork a clean per-worker `cmod` with a disjoint label-id base and empty local intern logs for parallel compilation.
pub fn xa_be_a64_cmod_chunk_init(mod_: Val, base_id: Val) -> Val {
    let v = tail(tail(tail(mod_)));
    let nv = map_put(map_put(map_put(map_put(map_put(map_put(map_put(v, 5, None), 7, None), 9, None), 11, None), 12, None), 13, None), 23, xa_dws_dbg_worker(al_at(v, 23), base_id));
    cons(None, cons(None, cons(base_id, nv)))
}

/// Write merged symbol/string/bigint/quote/data intern tables and advanced id counter back into `cmod`.
pub fn xa_be_a64_cmod_merge_final(mod_: Val, new_id: Val, syms: Val, symord: Val, strs: Val, strord: Val, bigs: Val, bigord: Val, quos: Val, data: Val) -> Val {
    let v = tail(tail(tail(mod_)));
    let v1 = map_put(map_put(map_put(map_put(v, 6, syms), 7, symord), 8, strs), 9, strord);
    let v2 = map_put(map_put(map_put(map_put(v1, 10, bigs), 11, bigord), 12, quos), 13, data);
    cons(None, cons(None, cons(new_id, map_put(v2, 5, None))))
}

/// Split the first `k` items off a work list to partition functions across parallel compiler workers.
pub fn xa_be_a64_par_take_drop(xs: Val, k: Val, acc: Val) -> Val {
    if ((k <= 0) || xs.is_none()) {
        cons(reverse(acc), xs)
    } else {
        xa_be_a64_par_take_drop(tail(xs), (k - 1), cons(head(xs), acc))
    }
}

/// Merge a worker's newly interned symbol, string, or bigint entries into the master lookup map.
pub fn xa_be_a64_par_merge_intern(ord: Val, tbl: Val) -> Val {
    if ord.is_none() {
        tbl
    } else {
        let it = head(ord);
        let t0 = (if tbl.is_none() { HashMap::new() } else { tbl });
        if (!t0.contains_key(tail(it))) {
            xa_be_a64_par_merge_intern(tail(ord), map_put(t0, tail(it), head(it)))
        } else {
            xa_be_a64_par_merge_intern(tail(ord), t0)
        }
    }
}

/// Partition a function list into `nworkers` balanced worker tasks with disjoint `cmod` id ranges and optional `sv-m`.
pub fn xa_be_a64_par_split_tasks_sv(funcs: Val, k: Val, nworkers: Val, q: Val, r: Val, id0: Val, id_step: Val, cmod: Val, fn_lbl_map: Val, data_map: Val, fast_ra_p: Val, check_p: Val, sv_m: Val, acc: Val) -> Val {
    if (k >= nworkers) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let ck = (q + (if (k < r) { 1 } else { 0 }));
        let pr = xa_be_a64_par_take_drop(funcs, ck, None);
        let task = vec![(id0 + ((k + 1) * id_step)), head(pr), cmod, fn_lbl_map, data_map, fast_ra_p, check_p, sv_m];
        xa_be_a64_par_split_tasks_sv(tail(pr), (k + 1), nworkers, q, r, id0, id_step, cmod, fn_lbl_map, data_map, fast_ra_p, check_p, sv_m, cons(task, acc))
    }
}

/// Partition a function list into `nworkers` balanced worker tasks with disjoint `cmod` id ranges.
pub fn xa_be_a64_par_split_tasks(funcs: Val, k: Val, nworkers: Val, q: Val, r: Val, id0: Val, id_step: Val, cmod: Val, fn_lbl_map: Val, data_map: Val, fast_ra_p: Val, check_p: Val, acc: Val) -> Val {
    xa_be_a64_par_split_tasks_sv(funcs, k, nworkers, q, r, id0, id_step, cmod, fn_lbl_map, data_map, fast_ra_p, check_p, None, acc)
}

/// Worker entry point compiling one chunk of AIR-L functions to AArch64 IR lists.
pub fn xa_be_a64_par_compile_chunk(task: Val) -> Val {
    let base_id = nth(0, task);
    let chunk_funcs = nth(1, task);
    let cmod = nth(2, task);
    let fn_lbl_map = nth(3, task);
    let data_map = nth(4, task);
    let fast_ra_p = nth(5, task);
    let check_p = nth(6, task);
    let m0 = xa_be_a64_cmod_chunk_init(cmod, base_id);
    xa_be_a64_compile_mod_loop_opts(chunk_funcs, fn_lbl_map, data_map, m0, fast_ra_p, check_p, None)
}

/// Merge parallel worker IR lists and intern tables back into deterministic order.
pub fn xa_be_a64_par_merge_res(res_vec: Val, idx: Val, nchunks: Val, cmod: Val, new_id: Val, irs_rev: Val, syms: Val, symord: Val, strs: Val, strord: Val, bigs: Val, bigord: Val, quos: Val, data: Val) -> Val {
    if (idx >= nchunks) {
        xa_air_ok(
            vec![
                reverse(irs_rev),
                xa_be_a64_cmod_merge_final(cmod, new_id, syms, symord, strs, strord, bigs, bigord, quos, data)
            ]
        )
    } else {
        let cr = al_at(res_vec, idx);
        if al_truthy(&(xa_air_err_p(cr))) {
            cr
        } else {
            let pl = tail(cr);
            let cirs = nth(0, pl);
            let cm = nth(1, pl);
            let csymord = xa_cmod_xcmsymord(cm);
            let cstrord = xa_cmod_xcmstrord(cm);
            let cbigord = xa_cmod_xcmbigord(cm);
            let cquos = xa_cmod_xcmquos(cm);
            let cdata = xa_cmod_xcmdata(cm);
            xa_be_a64_par_merge_res(res_vec, al_wrap((idx + 1)), nchunks, xa_dws_merge_dbg_cm(cmod, cm), new_id, xa_rev_prepend(cirs, irs_rev), xa_be_a64_par_merge_intern(csymord, syms), xa_append_fast(csymord, symord), xa_be_a64_par_merge_intern(cstrord, strs), xa_append_fast(cstrord, strord), xa_be_a64_par_merge_intern(cbigord, bigs), xa_append_fast(cbigord, bigord), xa_append_fast(cquos, quos), xa_append_fast(cdata, data))
        }
    }
}

/// True when `iv[j, lim)` reaches `(lbl tgt)` after at least one non-label instruction (`seen`).
pub fn xa_be_a64_ev_has_body_lbl_p(iv: Val, j: Val, lim: Val, tgt: Val, seen: Val) -> Val {
    if (j >= lim) {
        None
    } else if al_eq(head(al_at(iv, j)), sym("lbl")) {
        if (nth(1, al_at(iv, j)) == tgt) {
            seen
        } else {
            xa_be_a64_ev_has_body_lbl_p(iv, al_wrap((j + 1)), lim, tgt, seen)
        }
    } else {
        xa_be_a64_ev_has_body_lbl_p(iv, al_wrap((j + 1)), lim, tgt, true)
    }
}

/// Scan straight-line shrink-wrap prologue/restore instructions from `j` to `lim` for `(b blbl) (lbl lh) ... (lbl blbl)`.
pub fn xa_be_a64_ev_sw_join_scan(iv: Val, j: Val, lim: Val, n: Val) -> Val {
    if (j >= lim) {
        None
    } else {
        let ins = al_at(iv, j);
        let op = head(ins);
        if al_eq(op, sym("b")) {
            if (al_wrap((j + 1)) < n) {
                if al_eq(head(al_at(iv, al_wrap((j + 1)))), sym("lbl")) {
                    xa_be_a64_ev_has_body_lbl_p(iv, al_wrap((j + 2)), (if (al_wrap((j + 256)) < n) { al_wrap((j + 256)) } else { n }), nth(1, ins), None)
                } else {
                    None
                }
            } else {
                None
            }
        } else if (al_truthy(&(member(op, vec![sym("bl"), sym("blr"), sym("brk"), sym("ret"), sym("lbl")]))) ||
            al_truthy(&(xa_be_a64_ev_br_p(ins)))) {
            None
        } else {
            xa_be_a64_ev_sw_join_scan(iv, al_wrap((j + 1)), lim, n)
        }
    }
}

/// True when frame push at `p` opens a `join-lbl` shrink-wrap prologue (`pfx-rw + pro + restores + (b blbl) + join-orig + (lbl blbl)`).
pub fn xa_be_a64_ev_sw_join_p(iv: Val, p: Val, n: Val) -> Val {
    if (p > 4) {
        if (!(al_truthy(&(xa_be_a64_ev_stub_after_p(iv, al_wrap((p + 1)), n))))) {
            xa_be_a64_ev_sw_join_scan(iv, al_wrap((p + 1)), (if (al_wrap((p + 100)) < n) { al_wrap((p + 100)) } else { n }), n)
        } else {
            None
        }
    } else {
        None
    }
}

/// Tail-recursive scan for the last non-move register write in duplicate run `v[s, hi)`, falling back to `fb`.
pub fn xa_be_a64_ev_last_dup_loop(v: Val, s: Val, hi: Val, fb: Val) -> Val {
    let j = xa_be_a64_ev_last_nonaddr(v, s, hi);
    if (j < 0) {
        fb
    } else if al_truthy(&(member(head(al_at(v, j)), vec![sym("mov-rr"), sym("fmov-dd")]))) {
        xa_be_a64_ev_last_dup_loop(v, s, j, (if (fb < 0) { j } else { fb }))
    } else {
        j
    }
}

/// Collect the set of hot `main` block IDs present in owner vector `ov[j, n)`.
pub fn xa_be_a64_ev_hot_blks(ov: Val, j: Val, n: Val, m: Val) -> Val {
    if (j >= n) {
        m
    } else {
        let k = xa_be_a64_ev_pos_key(al_at(ov, j));
        xa_be_a64_ev_hot_blks(ov, al_wrap((j + 1)), n, (if pairp(k) { map_put(m, head(k), true) } else { m }))
    }
}

