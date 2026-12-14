// [Alien pure view (rust) | 205 fns, 0 structs | 0 effectful]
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
fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Normalized relation (rel . t-on-true) of a header comparison `cop` read as `A rel B` with A its first operand, or
/// its second when `swapped` (`(l.lt B A)` is `not (A <= B)`); nil for any other opcode.
pub fn xa_air_opt_lv_u_rel(cop: Val, swapped: Val) -> Val {
    if (cop == "l.lt") {
        if al_truthy(&(swapped)) {
            cons(sym("le"), None)
        } else {
            cons(sym("lt"), true)
        }
    } else if (cop == "l.le") {
        if al_truthy(&(swapped)) {
            cons(sym("lt"), None)
        } else {
            cons(sym("le"), true)
        }
    } else if (cop == "l.gt") {
        if al_truthy(&(swapped)) {
            cons(sym("lt"), true)
        } else {
            cons(sym("le"), None)
        }
    } else if (cop == "l.ge") {
        if al_truthy(&(swapped)) {
            cons(sym("le"), true)
        } else {
            cons(sym("lt"), None)
        }
    } else {
        None
    }
}

/// IV side of a guard operand.
pub fn xa_air_opt_lv_u_xside(a: Val, h: Val, fx: Val) -> Val {
    let op = xa_air_opt_loop_def_op(a, fx);
    let aa = (if (op == "l.add") { xa_air_opt_loop_def_args(a, fx) } else { None });
    let c0 = (if (xa_list_len(aa) == 2) { xa_air_opt_loop_imm(nth(1, aa)) } else { None });
    let c1 = (if (xa_list_len(aa) == 2) { xa_air_opt_loop_imm(nth(0, aa)) } else { None });
    let xc = (if numberp(c0) { cons(nth(0, aa), c0) } else { (if numberp(c1) { cons(nth(1, aa), c1) } else { cons(a, 0) }) });
    let x = head(xc);
    let hps = xa_air_blk_params(al_vec_ref(fx[0], h));
    let xop = xa_air_opt_loop_def_op(x, fx);
    let pv = (if (!al_truthy(&(xa_air_opt_licm_var_p(x)))) { None } else { (if (xop == "l.val.bits") { head(xa_air_opt_loop_def_args(x, fx)) } else { x }) });
    let k = if al_truthy(&(xa_air_opt_licm_var_p(pv))) {
        xa_air_opt_loop_param_idx(hps, nth(1, pv), 0)
    } else {
        -1
    };
    let pty = (if (k < 0) { None } else { nth(1, nth(k, hps)) });
    let tagged = if (pty == "val") {
        (if (xop == "l.val.bits") { xa_air_opt_licm_tag_p(nth(2, nth(k, hps)), "fix") } else { None })
    } else {
        None
    };
    let c = tail(xc);
    if ((k >= 0) &&
        (c >= 0) &&
        (c < 1048576) &&
        (al_truthy(&(tagged)) || ((pty == "i64") && (!(xop == "l.val.bits")))) &&
        ((!al_truthy(&(tagged))) || ((c & 7) == 0)) &&
        (!(al_truthy(&(xa_air_opt_loop_all_latches_inv_p(
            fx[6].get(h),
            xa_air_blk_name(al_vec_ref(fx[0], h)),
            nth(1, pv),
            k,
            fx[0]
        )))))) {
        vec![k, nth(1, pv), tagged, c, x]
    } else {
        None
    }
}

/// Guard of a two-latch header `h`: #(t-ref e-ref pidx pname tagged c rel l-opnd x-opnd) where the main arm T runs
/// while `X + c REL L` (REL 'lt or 'le) holds and E is the remainder arm, or nil.
pub fn xa_air_opt_lv_u_guard(h: Val, fx: Val) -> Val {
    let term = xa_air_blk_term(al_vec_ref(fx[0], h));
    let args = (if term.is_none() { None } else { xa_air_term_args(term) });
    let ok = if (!term.is_none()) {
        if (xa_air_opt_licm_opstr(xa_air_term_op(term)) == "br") {
            if (xa_list_len(args) == 3) {
                if al_truthy(&(xa_air_opt_licm_var_p(nth(0, args)))) {
                    if al_truthy(&(xa_air_opt_loop_ref_p(nth(1, args)))) {
                        if al_truthy(&(xa_air_opt_loop_ref_p(nth(2, args)))) {
                            (xa_air_opt_loop_dblk(nth(1, nth(0, args)), fx) == h)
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
    };
    let cop = (if al_truthy(&(ok)) { xa_air_opt_loop_def_op(nth(0, args), fx) } else { None });
    let ca = (if al_truthy(&(ok)) { xa_air_opt_loop_def_args(nth(0, args), fx) } else { None });
    let s0 = (if (xa_list_len(ca) == 2) { xa_air_opt_lv_u_xside(nth(0, ca), h, fx) } else { None });
    let s1 = if (s0.is_none() && (xa_list_len(ca) == 2)) {
        xa_air_opt_lv_u_xside(nth(1, ca), h, fx)
    } else {
        None
    };
    let rl = (if (!s0.is_none()) { xa_air_opt_lv_u_rel(cop, None) } else { (if (!s1.is_none()) { xa_air_opt_lv_u_rel(cop, true) } else { None }) });
    let xs = (if s0.is_none() { s1 } else { s0 });
    if rl.is_none() {
        None
    } else {
        vec![
            nth((if al_truthy(&(tail(rl))) { 1 } else { 2 }), args),
            nth((if al_truthy(&(tail(rl))) { 2 } else { 1 }), args),
            nth(0, xs),
            nth(1, xs),
            nth(2, xs),
            nth(3, xs),
            head(rl),
            (if s0.is_none() { nth(0, ca) } else { nth(1, ca) }),
            nth(4, xs)
        ]
    }
}

/// True when no block of `bids` other than `h` lies in the block-id map `other`.
pub fn xa_air_opt_lv_u_disj_p(bids: Val, h: i64, other: Val) -> Val {
    if bids.is_none() {
        true
    } else if ((!(head(bids) == h)) && other.contains_key(head(bids))) {
        None
    } else {
        xa_air_opt_lv_u_disj_p(tail(bids), h, other)
    }
}

/// Virtual canonical loop #(h body bids latch pre hname la pa) of the main arm of two-latch header `h` with guard.
pub fn xa_air_opt_lv_u_rec(h: Val, g: Val, fx: Val) -> Val {
    let blocks = fx[0];
    let preds_m = fx[3];
    let latches = fx[6].get(h);
    let ti = fx[1].get(nth(1, g[0]));
    let ei = fx[1].get(nth(1, g[1]));
    let two = (
        pairp(latches) &&
        (pairp(tail(latches)) && (tail(tail(latches)).is_none() && (numberp(ti) && numberp(ei))))
    );
    let b1 = if al_truthy(&(two)) {
        xa_air_opt_licm_body_wl(vec![head(latches)], map_put(HashMap::new(), h, true), preds_m, fx[7])
    } else {
        None
    };
    let b2 = if al_truthy(&(two)) {
        xa_air_opt_licm_body_wl(vec![nth(1, latches)], map_put(HashMap::new(), h, true), preds_m, fx[7])
    } else {
        None
    };
    let m1 = if al_truthy(&(two)) {
        (
            b1.contains_key(ti) &&
            ((!b1.contains_key(ei)) && (b2.contains_key(ei) && (!b2.contains_key(ti))))
        )
    } else {
        None
    };
    let m2 = if al_truthy(&(two)) {
        (
            b2.contains_key(ti) &&
            ((!b2.contains_key(ei)) && (b1.contains_key(ei) && (!b1.contains_key(ti))))
        )
    } else {
        None
    };
    let bm = (if al_truthy(&(m1)) { b1 } else { (if al_truthy(&(m2)) { b2 } else { None }) });
    let bo = (if al_truthy(&(m1)) { b2 } else { b1 });
    let bids = (if bm.is_none() { None } else { xa_air_opt_licm_body_order(fx[4], bm, None) });
    let outs = if bm.is_none() {
        None
    } else {
        xa_air_opt_licm_outside_preds(xa_air_opt_licm_outside_preds(preds_m.get(h), bm, None), bo, None)
    };
    let pre = (if bm.is_none() { None } else { (if (h == 0) { (if outs.is_none() { sym("entry") } else { None }) } else { (if (pairp(outs) && tail(outs).is_none()) { head(outs) } else { None }) }) });
    let lat = (if al_truthy(&(m1)) { head(latches) } else { nth(1, latches) });
    let hname = xa_air_blk_name(al_vec_ref(blocks, h));
    if (pre.is_none() ||
        (xa_list_len(bids) > 96) ||
        (!(al_truthy(&(xa_air_opt_lv_u_disj_p(bids, h, bo))))) ||
        (!(preds_m.get(ti) == vec![h])) ||
        al_truthy(&(xa_air_opt_loop_nested_p(bids, h, fx[6])))) {
        None
    } else if al_eq(pre, sym("entry")) {
        sym("entry")
    } else {
        let la = xa_air_opt_loop_edge_args(al_vec_ref(blocks, lat), hname);
        let pa = xa_air_opt_loop_edge_args(al_vec_ref(blocks, pre), hname);
        if (al_eq(la, sym("no")) || al_eq(pa, sym("no"))) {
            None
        } else {
            vec![h, bm, bids, lat, pre, hname, la, pa]
        }
    }
}

/// IV record #(pidx pname pval x l step t-ref e-ref 'add nil nil nil k span) of a two-latch main arm, whose latch.
pub fn xa_air_opt_lv_u_iv(lp: Val, g: Val, fx: Val) -> Val {
    let pidx = g[2];
    let pval = g[4];
    let d = xa_air_opt_loop_plain_step(nth(pidx, lp[6]), g[3], pval, fx);
    let c = g[5];
    let kg = if al_eq(g[6], sym("lt")) {
        al_wrap((c + (if al_truthy(&(pval)) { 8 } else { 1 })))
    } else {
        c
    };
    let k = (if (numberp(d) && (d > kg)) { d } else { kg });
    if numberp(d) {
        vec![pidx, g[3], pval, g[8], g[7], d, g[0], g[1], sym("add"), None, None, None, k, 0]
    } else {
        None
    }
}

/// Operand `a` resolved through the hot-path block-parameter bindings `pb`.
pub fn xa_air_opt_lv_u_res(a: Val, pb: Val, d: i64) -> Val {
    if (al_truthy(&(xa_air_opt_licm_var_p(a))) && pb.contains_key(nth(1, a)) && (d < 64)) {
        xa_air_opt_lv_u_res(pb.get(nth(1, a)), pb, al_wrap((d + 1)))
    } else {
        a
    }
}

/// True when `(l.load (type f64|f32) V (i off))` reads an immutable constant datum (`(h.const (data ...))`) at off >= 0.
// local
fn xa_air_opt_lv_u_constld_p(args: Val, pb: Val, fx: Val) -> Val {
    if (xa_list_len(args) == 3) {
        if pairp(nth(0, args)) {
            if al_eq(head(nth(0, args)), sym("imm-type")) {
                if al_truthy(&({
                        let ty = (nth(1, nth(0, args))).to_string();
                        ((ty == "f64") || (ty == "f32"))
                    })) {
                    {
                        let v = xa_air_opt_lv_u_res(nth(1, args), pb, 0);
                        let off = xa_air_opt_loop_imm(nth(2, args));
                        let dins = (if al_truthy(&(xa_air_opt_licm_var_p(v))) { xa_air_opt_loop_def(nth(1, v), fx) } else { None });
                        let da = if ((!dins.is_none()) && (xa_air_opt_licm_opstr(xa_air_inst_op(dins)) == "h.const")) {
                            xa_air_inst_args(dins)
                        } else {
                            None
                        };
                        (
                            numberp(off) &&
                            (
                                (off >= 0) &&
                                (
                                    pairp(da) &&
                                    (tail(da).is_none() && (pairp(head(da)) && al_eq(head(head(da)), sym("imm-data"))))
                                )
                            )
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
}

/// True when `(l.load (type T) V (i off))` reads an immutable packed-vector/string length word or constant float datum.
pub fn xa_air_opt_lv_u_lenld_p(args: Val, pb: Val, fx: Val) -> Val {
    al_or(
        xa_air_opt_lv_u_constld_p(args, pb, fx),
        || if (xa_list_len(args) == 3) {
            if pairp(nth(0, args)) {
                if al_eq(head(nth(0, args)), sym("imm-type")) {
                    if ((nth(1, nth(0, args))).to_string() == "i64") {
                        {
                            let v = xa_air_opt_lv_u_res(nth(1, args), pb, 0);
                            let f = if al_truthy(&(xa_air_opt_licm_var_p(v))) {
                                xa_air_opt_licm_facts_of(nth(1, v), fx[2])
                            } else {
                                None
                            };
                            let off = xa_air_opt_loop_imm(nth(2, args));
                            al_or(
                                (if (off == 3) { xa_air_opt_licm_pvec_kind_p(f) } else { None }),
                                || (if (off == 6) { xa_air_opt_loop_kind_p(f, "string") } else { None })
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
    )
}

/// Walk class of a main-arm instruction.
pub fn xa_air_opt_lv_u_class(ins: Val, pb: Val, fx: Val) -> Val {
    let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    let args = xa_air_inst_args(ins);
    if (al_eq(xa_air_opt_licm_op_class(op), sym("pure")) && (!(op == "l.sym.addr"))) {
        sym("emit")
    } else if al_truthy(&(xa_air_opt_lv_cmp_op_p(op))) {
        sym("emit")
    } else if (op == "l.load") {
        if al_truthy(&(xa_air_opt_lv_u_lenld_p(args, pb, fx))) {
            sym("emit")
        } else {
            None
        }
    } else if (op == "l.loadx") {
        sym("ld")
    } else if (op == "l.storex") {
        if ((xa_list_len(args) == 6) &&
            pairp(nth(0, args)) &&
            al_eq(head(nth(0, args)), sym("imm-type")) &&
            al_truthy(&(xa_air_opt_licm_str_in_p(
                (nth(1, nth(0, args))).to_string(),
                vec!["f64", "i64", "i32", "i16", "i8", "f32"]
            )))) {
            sym("st")
        } else {
            None
        }
    } else if ((op == "call.rt") && (xa_air_v_callee_name(args) == "rt_w1d_vec_writable")) {
        sym("wr")
    } else if al_truthy(&(xa_air_opt_licm_sandbox_tc_p(op, args))) {
        sym("sb")
    } else {
        None
    }
}

/// Walk state #(env pb items lds sts chks taken n la lar) with field `i` replaced by `v`.
pub fn xa_air_opt_lv_u_ws(ws: Val, i: i64, v: Val) -> Val {
    vec![
        (if (i == 0) { v } else { ws[0] }),
        (if (i == 1) { v } else { ws[1] }),
        (if (i == 2) { v } else { ws[2] }),
        (if (i == 3) { v } else { ws[3] }),
        (if (i == 4) { v } else { ws[4] }),
        (if (i == 5) { v } else { ws[5] }),
        (if (i == 6) { v } else { ws[6] }),
        (if (i == 7) { v } else { ws[7] }),
        (if (i == 8) { v } else { ws[8] }),
        (if (i == 9) { v } else { ws[9] })
    ]
}

/// Appends main-arm instruction `ins` of class `cls` to the walk state.
pub fn xa_air_opt_lv_u_inst(ins: Val, cls: Val, ws: Val, fx: Val) -> Val {
    let ds = xa_air_inst_dsts(ins);
    if (al_eq(cls, sym("wr")) || al_eq(cls, sym("sb"))) {
        if (pairp(ds) && tail(ds).is_none()) {
            xa_air_opt_lv_u_ws(ws, 0, map_put(ws[0], nth(0, head(ds)), vec![sym("imm-i"), (if al_eq(cls, sym("wr")) { 1 } else { 0 })]))
        } else {
            None
        }
    } else {
        let r = xa_air_opt_loop_name_vals(ds, fx, ws[0], ws[6]);
        let si = xa_air_opt_subst_inst(ins, ws[0]);
        let ni = xa_air_mk_inst(
            xa_air_opt_loop_ren_ds(xa_air_inst_dsts(si), head(r), None),
            xa_air_inst_op(si),
            xa_air_inst_args(si),
            xa_air_inst_facts(si),
            xa_air_inst_src(si),
            xa_air_inst_attrs(si)
        );
        let pos = ws[7];
        vec![
            head(r),
            ws[1],
            cons(cons(cls, ni), ws[2]),
            if (al_eq(cls, sym("ld")) && pairp(ds)) {
                map_put(ws[3], nth(0, head(ds)), cons(pos, ins))
            } else {
                ws[3]
            },
            (if al_eq(cls, sym("st")) { cons(cons(pos, ins), ws[4]) } else { ws[4] }),
            ws[5],
            tail(r),
            al_wrap((pos + 1)),
            ws[8],
            ws[9]
        ]
    }
}

/// Appends the instructions.
pub fn xa_air_opt_lv_u_insts(insts: Val, i: i64, n: i64, ws: Val, fx: Val) -> Val {
    if (i >= n) {
        ws
    } else {
        let ins = al_vec_ref(insts, i);
        let cls = xa_air_opt_lv_u_class(ins, ws[1], fx);
        let w1 = (if cls.is_none() { None } else { xa_air_opt_lv_u_inst(ins, cls, ws, fx) });
        if w1.is_none() {
            None
        } else {
            xa_air_opt_lv_u_insts(insts, al_wrap((i + 1)), n, w1, fx)
        }
    }
}

/// Byte width of a supported SLP vector element type (`f64`/`i64` = 8, `f32`/`i32` = 4, `i8` = 1), else 0.
// local
fn xa_air_opt_lv_eb(ety: Val) -> Val {
    if ((ety == "f64") || (ety == "i64")) {
        8
    } else if ((ety == "f32") || (ety == "i32")) {
        4
    } else if (ety == "i8") {
        1
    } else {
        0
    }
}

/// 128-bit lane count of a supported SLP vector element type (`f64`/`i64` = 2, `f32`/`i32` = 4, `i8` = 16), else 0.
// local
fn xa_air_opt_lv_vf(ety: Val) -> Val {
    if ((ety == "f64") || (ety == "i64")) {
        2
    } else if ((ety == "f32") || (ety == "i32")) {
        4
    } else if (ety == "i8") {
        16
    } else {
        0
    }
}

/// Map of `pwfc-<name>` proven-writable flag header parameter names of header block `hblk`.
// local
fn xa_air_opt_lv_u_pwf_map(hps: Val, attrs: Val, m: Val) -> Val {
    if hps.is_none() {
        m
    } else if al_truthy(&(xa_air_opt_licm_tag_p(attrs, concat("pwfc-", nth(0, head(hps)))))) {
        xa_air_opt_lv_u_pwf_map(tail(hps), attrs, map_put(m, nth(0, head(hps)), true))
    } else {
        xa_air_opt_lv_u_pwf_map(tail(hps), attrs, m)
    }
}

/// True when block `bid` is a pure check-only PWF slow-check chain (`sandbox != 2` / `rt_w1d_vec_writable`, cold fail)
/// joining directly into `fnm` within `steps` blocks (no loads or stores).
// local
fn xa_air_opt_lv_u_pwf_ok_p(bid: i64, fnm: Val, pb: Val, fx: Val, steps: i64) -> Val {
    if (steps <= 0) {
        None
    } else {
        let blk = al_vec_ref(fx[0], bid);
        let insts = xa_air_blk_insts(blk);
        let term = xa_air_blk_term(blk);
        let args = (if term.is_none() { None } else { xa_air_term_args(term) });
        if (!(xa_air_blk_params(blk).is_none() &&
            (!(al_truthy(&(xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "cold"))))) &&
            al_truthy(&(xa_air_opt_lv_u_pwf_insts_p(insts, 0, insts.len(), pb, fx))) &&
            (!term.is_none()) &&
            (xa_air_opt_licm_opstr(xa_air_term_op(term)) == "br") &&
            (xa_list_len(args) == 3) &&
            al_truthy(&(xa_air_opt_licm_var_p(nth(0, args)))) &&
            al_truthy(&(xa_air_opt_loop_ref_p(nth(1, args)))) &&
            (nth(2, nth(1, args))).is_none() &&
            al_truthy(&(xa_air_opt_loop_ref_p(nth(2, args)))))) {
            None
        } else {
            let fi = fx[1].get(nth(1, nth(2, args)));
            let ck = xa_air_opt_lv_u_chk(nth(0, args), pb, fx);
            let tnm = nth(1, nth(1, args));
            if (!(numberp(fi) &&
                al_truthy(&(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_vec_ref(fx[0], fi)), "cold"))) &&
                pairp(ck) &&
                (al_eq(head(ck), sym("s")) || al_eq(head(ck), sym("w"))))) {
                None
            } else if (tnm == fnm) {
                true
            } else {
                let ti = fx[1].get(tnm);
                if numberp(ti) {
                    xa_air_opt_lv_u_pwf_ok_p(ti, fnm, pb, fx, al_wrap((steps - 1)))
                } else {
                    None
                }
            }
        }
    }
}

/// True when every instruction.
// local
fn xa_air_opt_lv_u_pwf_insts_p(insts: Val, i: i64, n: i64, pb: Val, fx: Val) -> Val {
    if (i >= n) {
        true
    } else {
        let cls = xa_air_opt_lv_u_class(al_vec_ref(insts, i), pb, fx);
        if (al_eq(cls, sym("emit")) || al_eq(cls, sym("wr")) || al_eq(cls, sym("sb"))) {
            xa_air_opt_lv_u_pwf_insts_p(insts, al_wrap((i + 1)), n, pb, fx)
        } else {
            None
        }
    }
}

/// Check record of hot-path branch condition `c`.
pub fn xa_air_opt_lv_u_chk(c: Val, pb: Val, fx: Val) -> Val {
    let cop = xa_air_opt_loop_def_op(c, fx);
    let ca = xa_air_opt_loop_def_args(c, fx);
    let c0 = (if (xa_list_len(ca) == 2) { nth(0, ca) } else { None });
    let w = if al_truthy(&(xa_air_opt_licm_var_p(c0))) {
        xa_air_opt_loop_def(nth(1, c0), fx)
    } else {
        None
    };
    let wop = (if w.is_none() { "" } else { xa_air_opt_licm_opstr(xa_air_inst_op(w)) });
    let wa = (if w.is_none() { None } else { xa_air_inst_args(w) });
    if (!(xa_list_len(ca) == 2)) {
        None
    } else if (cop == "l.ult") {
        vec![sym("b"), nth(0, ca), nth(1, ca)]
    } else if ((cop == "l.ge") && (nth(1, ca) == vec![sym("imm-i"), -2147483648])) {
        vec![sym("r32-lo"), xa_air_opt_lv_u_res(nth(0, ca), pb, 0)]
    } else if ((cop == "l.le") && (nth(1, ca) == vec![sym("imm-i"), 2147483647])) {
        vec![sym("r32-hi"), xa_air_opt_lv_u_res(nth(0, ca), pb, 0)]
    } else if ((cop == "l.ule") && (nth(1, ca) == vec![sym("imm-i"), 255])) {
        vec![sym("r8"), xa_air_opt_lv_u_res(nth(0, ca), pb, 0)]
    } else if (!(cop == "l.ne")) {
        None
    } else if ((nth(1, ca) == vec![sym("imm-i"), 0]) &&
        (wop == "call.rt") &&
        (xa_air_v_callee_name(wa) == "rt_w1d_vec_writable") &&
        (xa_list_len(wa) == 2) &&
        (xa_air_opt_loop_def_op(nth(1, wa), fx) == "l.sub") &&
        (nth(1, xa_air_opt_loop_def_args(nth(1, wa), fx)) == vec![sym("imm-i"), 5]) &&
        (xa_air_opt_loop_def_op(nth(0, xa_air_opt_loop_def_args(nth(1, wa), fx)), fx) == "l.val.bits")) {
        vec![
            sym("w"),
            xa_air_opt_lv_u_res(head(xa_air_opt_loop_def_args(nth(0, xa_air_opt_loop_def_args(nth(1, wa), fx)), fx)), pb, 0)
        ]
    } else if ((nth(1, ca) == vec![sym("imm-i"), 2]) &&
        (!w.is_none()) &&
        al_truthy(&(xa_air_opt_licm_sandbox_tc_p(wop, wa)))) {
        vec![sym("s")]
    } else {
        None
    }
}

/// Hot-path successor of main-arm block `blk`.
pub fn xa_air_opt_lv_u_next(blk: Val, pb: Val, pwfm: Val, fx: Val) -> Val {
    let term = xa_air_blk_term(blk);
    let op = (if term.is_none() { "" } else { xa_air_opt_licm_opstr(xa_air_term_op(term)) });
    let args = (if term.is_none() { None } else { xa_air_term_args(term) });
    if ((op == "jump") && (xa_list_len(args) == 1) && al_truthy(&(xa_air_opt_loop_ref_p(head(args))))) {
        cons(head(args), None)
    } else if (!((op == "br") &&
        (xa_list_len(args) == 3) &&
        al_truthy(&(xa_air_opt_licm_var_p(nth(0, args)))) &&
        al_truthy(&(xa_air_opt_loop_ref_p(nth(1, args)))) &&
        al_truthy(&(xa_air_opt_loop_ref_p(nth(2, args)))))) {
        None
    } else {
        let fi = fx[1].get(nth(1, nth(2, args)));
        let ck = xa_air_opt_lv_u_chk(nth(0, args), pb, fx);
        if (numberp(fi) &&
            (!ck.is_none()) &&
            al_truthy(&(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_vec_ref(fx[0], fi)), "cold")))) {
            cons(nth(1, args), ck)
        } else if ((pwfm.len() > 0) &&
            (nth(2, nth(1, args))).is_none() &&
            (nth(2, nth(2, args))).is_none() &&
            (xa_air_opt_loop_def_op(nth(0, args), fx) == "l.eq") &&
            al_truthy(&({
                let ea = xa_air_opt_loop_def_args(nth(0, args), fx);
                if (xa_list_len(ea) == 2) {
                    if (nth(1, ea) == vec![sym("imm-i"), 0]) {
                        {
                            let rv = xa_air_opt_lv_u_res(nth(0, ea), pb, 0);
                            (if al_truthy(&(xa_air_opt_licm_var_p(rv))) { pwfm.contains_key(nth(1, rv)) } else { None })
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            }))) {
            let ti = fx[1].get(nth(1, nth(1, args)));
            if (numberp(ti) && al_truthy(&(xa_air_opt_lv_u_pwf_ok_p(ti, nth(1, nth(2, args)), pb, fx, 2)))) {
                cons(nth(1, args), None)
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Binds hot-path block parameters `ps` to edge arguments `as`, resolved through the bindings, in both the binding map
/// and the rename environment: returns the state or nil on an arity mismatch.
pub fn xa_air_opt_lv_u_bind(ps: Val, as_: Val, ws: Val) -> Val {
    if (ps.is_none() && as_.is_none()) {
        ws
    } else if (ps.is_none() || as_.is_none()) {
        None
    } else {
        let ra = xa_air_opt_lv_u_res(head(as_), ws[1], 0);
        let pn = nth(0, head(ps));
        xa_air_opt_lv_u_bind(tail(ps), tail(as_), xa_air_opt_lv_u_ws(xa_air_opt_lv_u_ws(ws, 0, map_put(ws[0], pn, xa_air_opt_subst_op(ra, ws[0]))), 1, map_put(ws[1], pn, ra)))
    }
}

/// Resolved (through the bindings) or renamed (through the environment) forms of the operands `as`.
pub fn xa_air_opt_lv_u_args(as_: Val, ws: Val, ren: Val, acc: Val) -> Val {
    if as_.is_none() {
        reverse(acc)
    } else {
        let ra = xa_air_opt_lv_u_res(head(as_), ws[1], 0);
        xa_air_opt_lv_u_args(tail(as_), ws, ren, cons((if al_truthy(&(ren)) { xa_air_opt_subst_op(ra, ws[0]) } else { ra }), acc))
    }
}

/// Walks the hot path of the main arm from block `b` up to the main latch's jump to the header (at most 160 blocks and
/// 400 instructions): returns the final state carrying the resolved and renamed latch arguments, or nil.
pub fn xa_air_opt_lv_u_walk(b: i64, ws: Val, lp: Val, pwfm: Val, fx: Val, steps: i64) -> Val {
    if ((steps > 160) ||
        (ws[7] > 400) ||
        (!lp[1].contains_key(b)) ||
        (b == lp[0]) ||
        al_truthy(&(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_vec_ref(fx[0], b)), "cold")))) {
        None
    } else {
        let blk = al_vec_ref(fx[0], b);
        let w1 = xa_air_opt_lv_u_insts(xa_air_blk_insts(blk), 0, xa_air_blk_insts(blk).len(), ws, fx);
        let nx = (if w1.is_none() { None } else { xa_air_opt_lv_u_next(blk, w1[1], pwfm, fx) });
        let ref_ = (if nx.is_none() { None } else { head(nx) });
        let tid = (if ref_.is_none() { None } else { fx[1].get(nth(1, ref_)) });
        if ref_.is_none() {
            None
        } else if (nth(1, ref_) == lp[5]) {
            if ((b == lp[3]) && tail(nx).is_none()) {
                xa_air_opt_lv_u_ws(xa_air_opt_lv_u_ws(w1, 8, xa_air_opt_lv_u_args(nth(2, ref_), w1, None, None)), 9, xa_air_opt_lv_u_args(nth(2, ref_), w1, true, None))
            } else {
                None
            }
        } else if (!numberp(tid)) {
            None
        } else {
            let w2 = xa_air_opt_lv_u_bind(xa_air_blk_params(al_vec_ref(fx[0], tid)), nth(2, ref_), (if tail(nx).is_none() { w1 } else { xa_air_opt_lv_u_ws(w1, 5, cons(tail(nx), w1[5])) }));
            if w2.is_none() {
                None
            } else {
                xa_air_opt_lv_u_walk(tid, w2, lp, pwfm, fx, al_wrap((steps + 1)))
            }
        }
    }
}

/// Runs the hot-path walk of the main arm (the header's instructions, then T onwards) with initial rename environment
/// `env0` and name map `taken`: returns the final walk state or nil.
pub fn xa_air_opt_lv_u_run(lp: Val, iv: Val, fx: Val, env0: Val, taken: Val) -> Val {
    let hblk = al_vec_ref(fx[0], lp[0]);
    let pwfm = xa_air_opt_lv_u_pwf_map(xa_air_blk_params(hblk), xa_air_blk_attrs(hblk), HashMap::new());
    let w0 = vec![env0, HashMap::new(), None, HashMap::new(), None, None, taken, 0, None, None];
    let w1 = xa_air_opt_lv_u_insts(xa_air_blk_insts(hblk), 0, xa_air_blk_insts(hblk).len(), w0, fx);
    let tref = iv[6];
    let ti = fx[1].get(nth(1, tref));
    let w2 = if (w1.is_none() || (!numberp(ti))) {
        None
    } else {
        xa_air_opt_lv_u_bind(xa_air_blk_params(al_vec_ref(fx[0], ti)), nth(2, tref), w1)
    };
    if w2.is_none() {
        None
    } else {
        xa_air_opt_lv_u_walk(ti, w2, lp, pwfm, fx, 0)
    }
}

/// Count of `pwfc-` header parameters whose resolved latch argument is `(imm-i 1)` (excluding IV `pidx`).
// local
fn xa_air_opt_lv_u_pwf_cnt(hps: Val, la: Val, k: i64, pidx: i64, pwfm: Val, n: i64) -> Val {
    if (hps.is_none() || la.is_none()) {
        n
    } else if ((!(k == pidx)) && pwfm.contains_key(nth(0, head(hps))) && (head(la) == vec![sym("imm-i"), 1])) {
        xa_air_opt_lv_u_pwf_cnt(tail(hps), tail(la), al_wrap((k + 1)), pidx, pwfm, al_wrap((n + 1)))
    } else {
        xa_air_opt_lv_u_pwf_cnt(tail(hps), tail(la), al_wrap((k + 1)), pidx, pwfm, n)
    }
}

/// Header-parameter map of the names the resolved main latch arguments `la` pass back unchanged (the IV excluded).
pub fn xa_air_opt_lv_u_hinv(hps: Val, la: Val, k: i64, pidx: i64, m: Val) -> Val {
    if (hps.is_none() || la.is_none()) {
        m
    } else if ((!(k == pidx)) && (head(la) == vec![sym("var"), nth(0, head(hps))])) {
        xa_air_opt_lv_u_hinv(tail(hps), tail(la), al_wrap((k + 1)), pidx, map_put(m, nth(0, head(hps)), true))
    } else {
        xa_air_opt_lv_u_hinv(tail(hps), tail(la), al_wrap((k + 1)), pidx, m)
    }
}

/// Materializes main-arm operand `a` in the dispatch (context #(lp fx am pb ivname tagged hinv)) with the raw IV.
pub fn xa_air_opt_lv_ev(a: Val, cx: Val, xv: Val, ms: Val, flags: Val, d: i64) -> Val {
    let r = xa_air_opt_lv_u_res(a, cx[3], 0);
    let dkey = if (al_truthy(&(xa_air_opt_licm_var_p(r))) && (!xv.is_none())) {
        concat(nth(1, r), concat("@", xv.to_string()))
    } else {
        ""
    };
    if (!al_truthy(&(xa_air_opt_licm_var_p(r)))) {
        vec![r, ms, flags, None]
    } else if (d > 20) {
        None
    } else if ms[2].contains_key(nth(1, r)) {
        vec![ms[2].get(nth(1, r)), ms, flags, None]
    } else if ms[2].contains_key(dkey) {
        vec![ms[2].get(dkey), ms, flags, true]
    } else {
        xa_air_opt_lv_ev_var(nth(1, r), cx, xv, ms, flags, d)
    }
}

/// Variable case of xa-air-opt-lv-ev: outside values stay, hot-invariant header parameters read the dispatch copies,
/// an untagged IV reads `xv`, and main-arm instructions go to xa-air-opt-lv-ev-ins.
pub fn xa_air_opt_lv_ev_var(vn: Val, cx: Val, xv: Val, ms: Val, flags: Val, d: i64) -> Val {
    let lp = cx[0];
    let fx = cx[1];
    let site = xa_air_opt_licm_site(vn, fx[2], fx[0]);
    if site.is_none() {
        None
    } else if (!(lp[1].contains_key(nth(0, site)))) {
        vec![vec![sym("var"), vn], ms, flags, None]
    } else if (!((nth(1, site)).is_none())) {
        xa_air_opt_lv_ev_ins(nth(1, site), cx, xv, ms, flags, d)
    } else if (!(nth(0, site) == lp[0])) {
        None
    } else if (vn == cx[4]) {
        if (al_truthy(&(cx[5])) || xv.is_none()) {
            None
        } else {
            vec![xv, ms, flags, true]
        }
    } else if cx[6].contains_key(vn) {
        vec![cx[2].get(vn), ms, flags, None]
    } else {
        None
    }
}

/// Instruction case of xa-air-opt-lv-ev (one non-pointer, non-`b1` result).
pub fn xa_air_opt_lv_ev_ins(ins: Val, cx: Val, xv: Val, ms: Val, flags: Val, d: i64) -> Val {
    let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    let args = xa_air_inst_args(ins);
    let ds = xa_air_inst_dsts(ins);
    let dty = (if (pairp(ds) && tail(ds).is_none()) { nth(1, head(ds)) } else { None });
    if (!(stringp(dty) && (!(dty == "ptr")) && (!(dty == "b1")))) {
        None
    } else if ((op == "l.val.bits") &&
        al_truthy(&(cx[5])) &&
        (xa_air_opt_lv_u_res(head(args), cx[3], 0) == vec![sym("var"), cx[4]])) {
        if xv.is_none() {
            None
        } else {
            vec![xv, ms, flags, true]
        }
    } else if ((al_eq(xa_air_opt_licm_op_class(op), sym("pure")) && (!(op == "l.sym.addr"))) ||
        ((op == "l.load") && al_truthy(&(xa_air_opt_lv_u_lenld_p(args, cx[3], cx[1]))))) {
        let r = xa_air_opt_lv_ev_args(args, cx, xv, ms, flags, d, None, 0, 0, -1);
        if r.is_none() {
            None
        } else {
            xa_air_opt_lv_ev_op(op, nth(0, head(ds)), dty, nth(0, r), nth(1, r), nth(2, r), nth(3, r), nth(4, r), (if xv.is_none() { "" } else { concat(nth(0, head(ds)), concat("@", xv.to_string())) }), cx[1])
        }
    } else {
        None
    }
}

/// Materializes an operand list for xa-air-opt-lv-ev: (list ops ms flags ndep dpos), with ndep the number of
/// IV-dependent operands and dpos the index of the last one, or nil.
pub fn xa_air_opt_lv_ev_args(args: Val, cx: Val, xv: Val, ms: Val, flags: Val, d: i64, acc: Val, k: i64, ndep: i64, dpos: i64) -> Val {
    if args.is_none() {
        vec![reverse(acc), ms, flags, ndep, dpos]
    } else {
        let r = xa_air_opt_lv_ev(head(args), cx, xv, ms, flags, al_wrap((d + 1)));
        if r.is_none() {
            None
        } else {
            xa_air_opt_lv_ev_args(tail(args), cx, xv, nth(1, r), nth(2, r), d, cons(nth(0, r), acc), al_wrap((k + 1)), (if al_truthy(&(nth(3, r))) { al_wrap((ndep + 1)) } else { ndep }), (if al_truthy(&(nth(3, r))) { k } else { dpos }))
        }
    }
}

/// Small constant factor (|c| in 1..64) of a `l.mul` with its other operand at `dpos`, or 2^s of `l.shl` by 0 <= s <= 6.
pub fn xa_air_opt_lv_ev_factor(op: Val, ops: Val, dpos: i64) -> Val {
    let c = xa_air_opt_loop_imm(nth((if (dpos == 0) { 1 } else { 0 }), ops));
    if (!numberp(c)) {
        None
    } else if (op == "l.shl") {
        if ((dpos == 0) && (c >= 0) && (c <= 6)) {
            al_wrap((1 << (c & 63)))
        } else {
            None
        }
    } else if (op == "l.mul") {
        if ((c >= -64) && (c <= 64) && (!(c == 0))) {
            c
        } else {
            None
        }
    } else {
        None
    }
}

/// Emits one evaluated instruction for xa-air-opt-lv-ev.
pub fn xa_air_opt_lv_ev_op(op: Val, dn: Val, dty: Val, ops: Val, ms: Val, flags: Val, ndep: i64, dpos: i64, dkey: Val, fx: Val) -> Val {
    let fac = (if (ndep == 1) { xa_air_opt_lv_ev_factor(op, ops, dpos) } else { None });
    let e = (if (ndep == 0) { {
        let e0 = xa_air_opt_loop_emit(ms, dn, dty, op, ops, fx);
        vec![head(e0), None, tail(e0)]
    } } else { (if (!((ndep == 1) && (dty == "i64"))) { None } else { (if ((op == "l.add") || (op == "l.sub")) { xa_air_opt_loop_emit2(ms, dn, "i64", "lv_of", "b1", concat(op, ".ovf"), ops, fx) } else { (if ((op == "l.sar") && (dpos == 0) && numberp(xa_air_opt_loop_imm(nth(1, ops)))) { {
        let e0 = xa_air_opt_loop_emit(ms, dn, "i64", op, ops, fx);
        vec![head(e0), None, tail(e0)]
    } } else { (if numberp(fac) { xa_air_opt_loop_emit2(
        ms,
        dn,
        "i64",
        "lv_of",
        "b1",
        "l.mul.ovf",
        vec![nth(dpos, ops), vec![sym("imm-i"), fac]],
        fx
    ) } else { None }) }) }) }) });
    let m2 = (if e.is_none() { None } else { nth(2, e) });
    if e.is_none() {
        None
    } else {
        vec![
            nth(0, e),
            vec![m2[0], m2[1], map_put(m2[2], (if (ndep == 0) { dn } else { dkey }), nth(0, e))],
            (if (nth(1, e)).is_none() { flags } else { cons(nth(1, e), flags) }),
            (ndep > 0)
        ]
    }
}

/// One condition `no flag of fs is set` (their zero-extensions or-ed together and compared with 0) added to `conds`:
/// returns (conds . ms).
pub fn xa_air_opt_lv_u_noflags(fs: Val, ms: Val, fx: Val, conds: Val) -> Val {
    if fs.is_none() {
        cons(conds, ms)
    } else {
        let o = xa_air_opt_loop_fold("l.or", fs, ms, fx);
        let e = xa_air_opt_loop_emit(tail(o), "lv_nf", "b1", "l.eq", vec![head(o), vec![sym("imm-i"), 0]], fx);
        cons(cons(head(e), conds), tail(e))
    }
}

/// Structural key of main-arm operand `a`: immediates as is, outside values and parameters by name, pure ops and
/// length words of the main arm as (op keys...), anything else by name.
pub fn xa_air_opt_lv_sk(a: Val, cx: Val, d: i64) -> Val {
    let r = xa_air_opt_lv_u_res(a, cx[3], 0);
    let fx = cx[1];
    let site = if al_truthy(&(xa_air_opt_licm_var_p(r))) {
        xa_air_opt_licm_site(nth(1, r), fx[2], fx[0])
    } else {
        None
    };
    let ins = (if (site.is_none() || (!(cx[0][1].contains_key(nth(0, site))))) { None } else { nth(1, site) });
    let op = (if ins.is_none() { "" } else { xa_air_opt_licm_opstr(xa_air_inst_op(ins)) });
    if (!al_truthy(&(xa_air_opt_licm_var_p(r)))) {
        r
    } else if (ins.is_none() ||
        (d > 8) ||
        (!((al_eq(xa_air_opt_licm_op_class(op), sym("pure")) && (!(op == "l.sym.addr"))) ||
            ((op == "l.load") && al_truthy(&(xa_air_opt_lv_u_lenld_p(xa_air_inst_args(ins), cx[3], fx))))))) {
        vec![sym("n"), nth(1, r)]
    } else {
        cons(op, xa_air_opt_lv_sks(xa_air_inst_args(ins), cx, al_wrap((d + 1)), None))
    }
}

/// Structural keys of an operand list (xa-air-opt-lv-sk).
pub fn xa_air_opt_lv_sks(as_: Val, cx: Val, d: i64, acc: Val) -> Val {
    if as_.is_none() {
        reverse(acc)
    } else {
        xa_air_opt_lv_sks(tail(as_), cx, d, cons(xa_air_opt_lv_sk(head(as_), cx, d), acc))
    }
}

/// Constant `c` when |c| < 2^20, else nil.
pub fn xa_air_opt_lv_small(c: Val) -> Val {
    if (numberp(c) && (c < 1048576) && (c > -1048576)) {
        c
    } else {
        None
    }
}

/// Group record (key base s c n) of bounds check ('b I N).
pub fn xa_air_opt_lv_u_bkey(ck: Val, cx: Val) -> Val {
    let r = xa_air_opt_lv_u_res(nth(1, ck), cx[3], 0);
    let fx = cx[1];
    let s = (
        (xa_air_opt_loop_def_op(r, fx) == "l.sar") &&
        (nth(1, xa_air_opt_loop_def_args(r, fx)) == vec![sym("imm-i"), 3])
    );
    let in_ = xa_air_opt_lv_u_res((if al_truthy(&(s)) { head(xa_air_opt_loop_def_args(r, fx)) } else { r }), cx[3], 0);
    let op = xa_air_opt_loop_def_op(in_, fx);
    let ia = xa_air_opt_loop_def_args(in_, fx);
    let c1 = if (xa_list_len(ia) == 2) {
        xa_air_opt_lv_small(xa_air_opt_loop_imm(nth(1, ia)))
    } else {
        None
    };
    let c0 = if ((op == "l.add") && (xa_list_len(ia) == 2)) {
        xa_air_opt_lv_small(xa_air_opt_loop_imm(nth(0, ia)))
    } else {
        None
    };
    let bc = (if ((op == "l.add") && numberp(c1)) { cons(nth(0, ia), c1) } else { (if ((op == "l.sub") && numberp(c1)) { cons(nth(0, ia), al_wrap((0 - c1))) } else { (if numberp(c0) { cons(nth(1, ia), c0) } else { cons(in_, 0) }) }) });
    vec![
        (vec![xa_air_opt_lv_sk(head(bc), cx, 0), s, xa_air_opt_lv_sk(nth(2, ck), cx, 0)]).to_string(),
        head(bc),
        s,
        tail(bc),
        nth(2, ck)
    ]
}

/// Groups the bounds checks of `chks` by key: returns (groups . keys) with groups mapping a key to (base s n cmin
/// cmax) and keys in first-seen order.
pub fn xa_air_opt_lv_u_bgroups(chks: Val, cx: Val, gm: Val, keys: Val) -> Val {
    if chks.is_none() {
        cons(gm, keys)
    } else if (!(al_eq(head(head(chks)), sym("b")))) {
        xa_air_opt_lv_u_bgroups(tail(chks), cx, gm, keys)
    } else {
        let b = xa_air_opt_lv_u_bkey(head(chks), cx);
        let k = nth(0, b);
        let c = nth(3, b);
        let old = gm.get(k);
        if old.is_none() {
            xa_air_opt_lv_u_bgroups(tail(chks), cx, map_put(gm, k, vec![nth(1, b), nth(2, b), nth(4, b), c, c]), cons(k, keys))
        } else {
            xa_air_opt_lv_u_bgroups(tail(chks), cx, map_put(gm, k, vec![
                nth(0, old),
                nth(1, old),
                nth(2, old),
                (if (c < nth(3, old)) { c } else { nth(3, old) }),
                (if (c > nth(4, old)) { c } else { nth(4, old) })
            ]), keys)
        }
    }
}

/// Index `base + c` (a plain wrapping add, as in the trace), untagged when `s`, at IV bits `xv`: returns (list opnd ms
/// flags dep) or nil. The base itself is evaluated with flag-checked arithmetic.
pub fn xa_air_opt_lv_u_bidx(base: Val, s: Val, c: i64, cx: Val, xv: Val, ms: Val, flags: Val) -> Val {
    let fx = cx[1];
    let rb = xa_air_opt_lv_ev(base, cx, xv, ms, flags, 0);
    let ra = (if (rb.is_none() || (c == 0)) { rb } else { {
        let e = xa_air_opt_loop_emit(
            nth(1, rb),
            "lv_bc",
            "i64",
            "l.add",
            vec![nth(0, rb), vec![sym("imm-i"), c]],
            fx
        );
        vec![head(e), tail(e), nth(2, rb), nth(3, rb)]
    } });
    if (ra.is_none() || (!al_truthy(&(s)))) {
        ra
    } else {
        let e = xa_air_opt_loop_emit(
            nth(1, ra),
            "lv_bs",
            "i64",
            "l.sar",
            vec![nth(0, ra), vec![sym("imm-i"), 3]],
            fx
        );
        vec![head(e), tail(e), nth(2, ra), nth(3, ra)]
    }
}

/// Dispatch conditions of the bounds-check groups `keys` of `gm`, each with N invariant and below 2^58.
pub fn xa_air_opt_lv_u_bconds(keys: Val, gm: Val, cx: Val, x0: Val, xl: Val, ms: Val, conds: Val, flags: Val) -> Val {
    if keys.is_none() {
        vec![conds, ms, flags]
    } else {
        let g = gm.get(head(keys));
        let fx = cx[1];
        let rn = xa_air_opt_lv_ev(nth(2, g), cx, None, ms, flags, 0);
        let cb = if (rn.is_none() || al_truthy(&(nth(3, rn)))) {
            None
        } else {
            xa_air_opt_loop_emit(
                nth(1, rn),
                "lv_nb",
                "b1",
                "l.ult",
                vec![nth(0, rn), vec![sym("imm-i"), 288230376151711744]],
                fx
            )
        };
        let bn = xa_air_opt_lv_cn(nth(0, g), cx, 0);
        let dv = (if pairp(bn) { xa_air_opt_lv_dv(head(bn), cx, 8, 0) } else { None });
        let l0 = if cb.is_none() {
            None
        } else {
            xa_air_opt_lv_u_bidx(nth(0, g), nth(1, g), nth(3, g), cx, x0, tail(cb), nth(2, rn))
        };
        let h0 = if l0.is_none() {
            None
        } else {
            xa_air_opt_lv_u_bidx(nth(0, g), nth(1, g), nth(4, g), cx, x0, nth(1, l0), nth(2, l0))
        };
        let dep = (if (!h0.is_none()) { al_or(nth(3, l0), || nth(3, h0)) } else { None });
        let l1 = if al_truthy(&(dep)) {
            xa_air_opt_lv_u_bidx(nth(0, g), nth(1, g), nth(3, g), cx, xl, nth(1, h0), nth(2, h0))
        } else {
            h0
        };
        let h1 = if (al_truthy(&(dep)) && (!l1.is_none())) {
            xa_air_opt_lv_u_bidx(nth(0, g), nth(1, g), nth(4, g), cx, xl, nth(1, l1), nth(2, l1))
        } else {
            l1
        };
        let is = (if h1.is_none() { None } else { (if (!al_truthy(&(dep))) { vec![nth(0, l0), nth(0, h0)] } else { (if (numberp(dv) && (dv > 0)) { vec![nth(0, l0), nth(0, h1)] } else { (if (numberp(dv) && (dv < 0)) { vec![nth(0, l1), nth(0, h0)] } else { vec![nth(0, l0), nth(0, h0), nth(0, l1), nth(0, h1)] }) }) }) });
        if is.is_none() {
            None
        } else {
            let cs = xa_air_opt_lv_u_ults(is, nth(0, rn), nth(1, h1), fx, cons(head(cb), conds));
            xa_air_opt_lv_u_bconds(tail(keys), gm, cx, x0, xl, tail(cs), head(cs), nth(2, h1))
        }
    }
}

/// Conditions `(l.ult i n)` for every index operand of `is` (duplicates skipped): returns (conds . ms).
pub fn xa_air_opt_lv_u_ults(is: Val, n: Val, ms: Val, fx: Val, conds: Val) -> Val {
    if is.is_none() {
        cons(conds, ms)
    } else if al_truthy(&(xa_air_opt_lv_mem_op_p(head(is), tail(is)))) {
        xa_air_opt_lv_u_ults(tail(is), n, ms, fx, conds)
    } else {
        let e = xa_air_opt_loop_emit(ms, "lv_bk", "b1", "l.ult", vec![head(is), n], fx);
        xa_air_opt_lv_u_ults(tail(is), n, tail(e), fx, cons(head(e), conds))
    }
}

/// One `rt_w1d_vec_writable` probe per stored vector of the 'w checks in `chks` (keyed in `seen`), emitted before any
/// raw pointer bits are taken; then one sandbox test when an 's check exists. Returns (conds . ms) or nil.
pub fn xa_air_opt_lv_u_wchks(chks: Val, cx: Val, ms: Val, conds: Val, seen: Val) -> Val {
    if chks.is_none() {
        if seen.contains_key("s") {
            let fx = cx[1];
            let sb = xa_air_opt_loop_emit(
                ms,
                "lv_sb",
                "i64",
                "l.tc.load",
                vec![vec![sym("imm-type"), "i64"], vec![sym("imm-sym"), "sandbox"]],
                fx
            );
            let cs = xa_air_opt_loop_emit(tail(sb), "lv_ns", "b1", "l.ne", vec![head(sb), vec![sym("imm-i"), 2]], fx);
            cons(cons(head(cs), conds), tail(cs))
        } else {
            cons(conds, ms)
        }
    } else {
        let ck = head(chks);
        let fx = cx[1];
        let key = concat("w:", (nth(1, ck)).to_string());
        if al_eq(head(ck), sym("s")) {
            xa_air_opt_lv_u_wchks(tail(chks), cx, ms, conds, map_put(seen, "s", true))
        } else if ((!(al_eq(head(ck), sym("w")))) || seen.contains_key(key)) {
            xa_air_opt_lv_u_wchks(tail(chks), cx, ms, conds, seen)
        } else {
            let rd = xa_air_opt_lv_ev(nth(1, ck), cx, None, ms, None, 0);
            let bits = if (rd.is_none() || al_truthy(&(nth(3, rd)))) {
                None
            } else {
                xa_air_opt_loop_emit(nth(1, rd), "lv_d0", "i64", "l.val.bits", vec![nth(0, rd)], fx)
            };
            let dp = if bits.is_none() {
                None
            } else {
                xa_air_opt_loop_emit(
                    tail(bits),
                    "lv_dp",
                    "i64",
                    "l.sub",
                    vec![head(bits), vec![sym("imm-i"), 5]],
                    fx
                )
            };
            let wr = if dp.is_none() {
                None
            } else {
                xa_air_opt_loop_emit(
                    tail(dp),
                    "lv_wr",
                    "i64",
                    "call.rt",
                    vec![vec![sym("imm-sym"), "rt_w1d_vec_writable"], head(dp)],
                    fx
                )
            };
            let cw = if wr.is_none() {
                None
            } else {
                xa_air_opt_loop_emit(tail(wr), "lv_cw", "b1", "l.ne", vec![head(wr), vec![sym("imm-i"), 0]], fx)
            };
            if cw.is_none() {
                None
            } else {
                xa_air_opt_lv_u_wchks(tail(chks), cx, tail(cw), cons(head(cw), conds), map_put(seen, key, true))
            }
        }
    }
}

/// Tail-recursive worklist proof that every `(opnd tag-p depth)` item in `wl` stays inside signed `i32`.
// local
fn xa_air_opt_lv_in_range_p(wl: Val, is_u8: Val, cx: Val, lds: Val, acc: Val) -> Val {
    if wl.is_none() {
        cons(true, acc)
    } else {
        let it = head(wl);
        let r = xa_air_opt_lv_u_res(nth(0, it), cx[3], 0);
        let tag_p = nth(1, it);
        let d = nth(2, it);
        let fx = cx[1];
        let ev = if (d < 10) {
            xa_air_opt_lv_ev(r, cx, None, xa_air_opt_loop_ms(HashMap::new()), None, 0)
        } else {
            None
        };
        if (d > 10) {
            None
        } else if (pairp(ev) && (nth(3, ev)).is_none()) {
            xa_air_opt_lv_in_range_p(tail(wl), is_u8, cx, lds, cons(cons(r, tag_p), acc))
        } else if (!al_truthy(&(xa_air_opt_licm_var_p(r)))) {
            None
        } else {
            let op = xa_air_opt_loop_def_op(r, fx);
            let args = xa_air_opt_loop_def_args(r, fx);
            let msk = (if al_truthy(&(tag_p)) { 2040 } else { 255 });
            if ((!al_truthy(&(tag_p))) &&
                (op == "l.sar") &&
                (xa_list_len(args) == 2) &&
                (nth(1, args) == vec![sym("imm-i"), 3])) {
                xa_air_opt_lv_in_range_p(cons(vec![nth(0, args), true, al_wrap((d + 1))], tail(wl)), is_u8, cx, lds, acc)
            } else if (al_truthy(&(tag_p)) &&
                (op == "l.shl") &&
                (xa_list_len(args) == 2) &&
                (nth(1, args) == vec![sym("imm-i"), 3])) {
                xa_air_opt_lv_in_range_p(cons(vec![nth(0, args), None, al_wrap((d + 1))], tail(wl)), is_u8, cx, lds, acc)
            } else if (al_truthy(&(is_u8)) &&
                (op == "l.and") &&
                (xa_list_len(args) == 2) &&
                ((xa_air_opt_loop_imm(nth(1, args)) == msk) || (xa_air_opt_loop_imm(nth(0, args)) == msk))) {
                xa_air_opt_lv_in_range_p(tail(wl), is_u8, cx, lds, acc)
            } else if ((!al_truthy(&(tag_p))) &&
                (op == (if al_truthy(&(is_u8)) { "l.zext" } else { "l.sext" })) &&
                (xa_list_len(args) == 2) &&
                al_truthy(&(xa_air_opt_licm_var_p(nth(1, args)))) &&
                lds.contains_key(nth(1, nth(1, args))) &&
                ((nth(1, nth(0, xa_air_inst_args(tail(lds.get(nth(1, nth(1, args)))))))).to_string() == (if al_truthy(&(is_u8)) { "i8" } else { "i32" }))) {
                xa_air_opt_lv_in_range_p(tail(wl), is_u8, cx, lds, acc)
            } else if (((op == "l.xor") || (op == "l.and") || (op == "l.or")) && (xa_list_len(args) == 2)) {
                xa_air_opt_lv_in_range_p(cons(
                    vec![nth(0, args), tag_p, al_wrap((d + 1))],
                    cons(vec![nth(1, args), tag_p, al_wrap((d + 1))], tail(wl))
                ), is_u8, cx, lds, acc)
            } else {
                None
            }
        }
    }
}

/// Emit D2 range checks for each `(op . tag-p)` scalar leaf of a proven `i32` (`is-u8 = nil`) or `u8` (`is-u8 = t`)
/// expression: returns `(conds . ms)` or nil.
// local
fn xa_air_opt_lv_u_rsc_chks(scs: Val, is_u8: Val, cx: Val, ms: Val, conds: Val, seen: Val) -> Val {
    if scs.is_none() {
        cons(conds, ms)
    } else {
        let sc = head(scs);
        let key = concat((if al_truthy(&(is_u8)) { "ru8:" } else { "ri32:" }), sc.to_string());
        let fx = cx[1];
        if seen.contains_key(key) {
            xa_air_opt_lv_u_rsc_chks(tail(scs), is_u8, cx, ms, conds, seen)
        } else {
            let ri = xa_air_opt_lv_ev(head(sc), cx, None, ms, None, 0);
            if (ri.is_none() || al_truthy(&(nth(3, ri)))) {
                None
            } else {
                let tag_p = tail(sc);
                let tl = if al_truthy(&(tag_p)) {
                    xa_air_opt_loop_emit(
                        nth(1, ri),
                        "lv_tl",
                        "i64",
                        "l.and",
                        vec![nth(0, ri), vec![sym("imm-i"), 7]],
                        fx
                    )
                } else {
                    None
                };
                let ct = if al_truthy(&(tag_p)) {
                    xa_air_opt_loop_emit(tail(tl), "lv_tf", "b1", "l.eq", vec![head(tl), vec![sym("imm-i"), 0]], fx)
                } else {
                    None
                };
                let su = if al_truthy(&(tag_p)) {
                    xa_air_opt_loop_emit(tail(ct), "lv_su", "i64", "l.sar", vec![nth(0, ri), vec![sym("imm-i"), 3]], fx)
                } else {
                    cons(nth(0, ri), nth(1, ri))
                };
                let cs0 = (if al_truthy(&(tag_p)) { cons(head(ct), conds) } else { conds });
                if al_truthy(&(is_u8)) {
                    let cu = xa_air_opt_loop_emit(tail(su), "lv_r8", "b1", "l.ult", vec![head(su), vec![sym("imm-i"), 256]], fx);
                    xa_air_opt_lv_u_rsc_chks(tail(scs), is_u8, cx, tail(cu), cons(head(cu), cs0), map_put(seen, key, true))
                } else {
                    let c1 = xa_air_opt_loop_emit(
                        tail(su),
                        "lv_r1",
                        "b1",
                        "l.ge",
                        vec![head(su), vec![sym("imm-i"), -2147483648]],
                        fx
                    );
                    let c2 = xa_air_opt_loop_emit(
                        tail(c1),
                        "lv_r2",
                        "b1",
                        "l.le",
                        vec![head(su), vec![sym("imm-i"), 2147483647]],
                        fx
                    );
                    xa_air_opt_lv_u_rsc_chks(tail(scs), is_u8, cx, tail(c2), cons(head(c2), cons(head(c1), cs0)), map_put(seen, key, true))
                }
            }
        }
    }
}

/// Hoist or statically discharge every `'r32-lo`/`'r32-hi`/`'r8` value-range check in `chks` (SLP plans only): returns
/// `(conds . ms)` or nil.
// local
fn xa_air_opt_lv_u_rchks(chks: Val, cx: Val, lds: Val, slp_p: Val, ms: Val, conds: Val, seen: Val) -> Val {
    if chks.is_none() {
        cons(conds, ms)
    } else {
        let ck = head(chks);
        let k = head(ck);
        if (!(al_eq(k, sym("r32-lo")) || al_eq(k, sym("r32-hi")) || al_eq(k, sym("r8")))) {
            xa_air_opt_lv_u_rchks(tail(chks), cx, lds, slp_p, ms, conds, seen)
        } else if (!al_truthy(&(slp_p))) {
            None
        } else {
            let is_u8 = al_eq(k, sym("r8"));
            let pr = xa_air_opt_lv_in_range_p(vec![vec![nth(1, ck), None, 0]], is_u8, cx, lds, None);
            if pr.is_none() {
                None
            } else {
                let rc = xa_air_opt_lv_u_rsc_chks(tail(pr), is_u8, cx, ms, conds, seen);
                if rc.is_none() {
                    None
                } else {
                    xa_air_opt_lv_u_rchks(tail(chks), cx, lds, slp_p, tail(rc), head(rc), seen)
                }
            }
        }
    }
}

/// Hoists every recorded check of a trace into dispatch conditions.
pub fn xa_air_opt_lv_u_hoist(chks: Val, cx: Val, x0: Val, xl: Val, ms: Val, lds: Val, slp_p: Val) -> Val {
    let hw = xa_air_opt_lv_u_wchks(chks, cx, ms, None, HashMap::new());
    let hr = if hw.is_none() {
        None
    } else {
        xa_air_opt_lv_u_rchks(chks, cx, lds, slp_p, tail(hw), head(hw), HashMap::new())
    };
    let gk = (if hr.is_none() { None } else { xa_air_opt_lv_u_bgroups(chks, cx, HashMap::new(), None) });
    let hb = if hr.is_none() {
        None
    } else {
        xa_air_opt_lv_u_bconds(reverse(tail(gk)), head(gk), cx, x0, xl, tail(hr), head(hr), None)
    };
    if hb.is_none() {
        None
    } else {
        xa_air_opt_lv_u_noflags(nth(2, hb), nth(1, hb), cx[1], nth(0, hb))
    }
}

/// Canonical index form (root . c) of main-arm integer operand `a`, its value being root + c.
pub fn xa_air_opt_lv_cn(a: Val, cx: Val, d: i64) -> Val {
    let r = xa_air_opt_lv_u_res(a, cx[3], 0);
    if numberp(xa_air_opt_loop_imm(r)) {
        cons(None, xa_air_opt_loop_imm(r))
    } else if (!al_truthy(&(xa_air_opt_licm_var_p(r)))) {
        None
    } else if (d > 12) {
        cons(vec![sym("v"), nth(1, r)], 0)
    } else {
        xa_air_opt_lv_cn_var(nth(1, r), cx, d)
    }
}

/// Variable case of xa-air-opt-lv-cn.
pub fn xa_air_opt_lv_cn_var(vn: Val, cx: Val, d: i64) -> Val {
    let fx = cx[1];
    let site = xa_air_opt_licm_site(vn, fx[2], fx[0]);
    let ins = (if site.is_none() { None } else { nth(1, site) });
    let op = (if ins.is_none() { "" } else { xa_air_opt_licm_opstr(xa_air_inst_op(ins)) });
    let args = (if ins.is_none() { None } else { xa_air_inst_args(ins) });
    let two = (xa_list_len(args) == 2);
    if site.is_none() {
        None
    } else if (!(cx[0][1].contains_key(nth(0, site)))) {
        cons(vec![sym("o"), vn], 0)
    } else if ins.is_none() {
        cons(vec![sym("hp"), vn], 0)
    } else if (al_truthy(&(two)) && (op == "l.add")) {
        xa_air_opt_lv_cn_comb(xa_air_opt_lv_cn(nth(0, args), cx, al_wrap((d + 1))), xa_air_opt_lv_cn(nth(1, args), cx, al_wrap((d + 1))), 1)
    } else if (al_truthy(&(two)) && (op == "l.sub")) {
        xa_air_opt_lv_cn_comb(xa_air_opt_lv_cn(nth(0, args), cx, al_wrap((d + 1))), xa_air_opt_lv_cn(nth(1, args), cx, al_wrap((d + 1))), -1)
    } else if (al_truthy(&(two)) && (op == "l.sar") && (xa_air_opt_loop_imm(nth(1, args)) == 3)) {
        xa_air_opt_lv_cn_sar(xa_air_opt_lv_cn(nth(0, args), cx, al_wrap((d + 1))), cx)
    } else if ((op == "l.val.bits") && pairp(args)) {
        let x = xa_air_opt_lv_cn(head(args), cx, al_wrap((d + 1)));
        if (pairp(x) && (!head(x).is_none()) && (tail(x) == 0)) {
            cons(vec![sym("bits"), head(x)], 0)
        } else {
            cons(vec![sym("v"), vn], 0)
        }
    } else {
        cons(vec![sym("v"), vn], 0)
    }
}

/// Sum (sgn 1) or difference (sgn -1) of two canonical index forms, or nil.
pub fn xa_air_opt_lv_cn_comb(x: Val, y: Val, sgn: i64) -> Val {
    if (x.is_none() || y.is_none()) {
        None
    } else if head(y).is_none() {
        cons(head(x), al_wrap((tail(x) + al_wrap((sgn * tail(y))))))
    } else if (head(x).is_none() && (sgn == 1)) {
        cons(head(y), al_wrap((tail(x) + tail(y))))
    } else {
        cons(
            vec![(if (sgn == 1) { sym("add") } else { sym("sub") }), head(x), head(y)],
            al_wrap((tail(x) + al_wrap((sgn * tail(y)))))
        )
    }
}

/// Split of an untagging `(l.sar x 3)` of a canonical form: (('sar r) . c/8) when c is a multiple of 8, since floor((r
/// + 8k) / 8) = floor(r / 8) + k for the overflow-free indices the dispatch proves; else an opaque root.
pub fn xa_air_opt_lv_cn_sar(x: Val, cx: Val) -> Val {
    if x.is_none() {
        None
    } else if ((tail(x) & 7) == 0) {
        cons(
            (if head(x).is_none() { None } else { vec![sym("sar"), head(x)] }),
            al_wrap(al_div(tail(x), 8))
        )
    } else {
        cons(vec![sym("sar3"), head(x), tail(x)], 0)
    }
}

/// True when every root of the worklist `wl` is a multiple of 8: raw bits of a `fix` value, or sums and differences.
pub fn xa_air_opt_lv_m8_p(wl: Val, cx: Val) -> Val {
    if wl.is_none() {
        true
    } else {
        let r = head(wl);
        if r.is_none() {
            xa_air_opt_lv_m8_p(tail(wl), cx)
        } else if (al_eq(head(r), sym("add")) || al_eq(head(r), sym("sub"))) {
            xa_air_opt_lv_m8_p(cons(nth(1, r), cons(nth(2, r), tail(wl))), cx)
        } else if (al_eq(head(r), sym("bits")) &&
            pairp(nth(1, r)) &&
            (al_eq(head(nth(1, r)), sym("hp")) || al_eq(head(nth(1, r)), sym("o"))) &&
            al_truthy(&(xa_air_opt_licm_tag_p(xa_air_opt_licm_facts_of(nth(1, nth(1, r)), cx[1][2]), "fix")))) {
            xa_air_opt_lv_m8_p(tail(wl), cx)
        } else {
            None
        }
    }
}

/// Byte position (root . c) of an `l.loadx`/`l.storex` address `base + idx * sc` relative to its base.
pub fn xa_air_opt_lv_bpos(idx: Val, sc: i64, cx: Val) -> Val {
    let x = xa_air_opt_lv_cn(idx, cx, 0);
    if x.is_none() {
        None
    } else if (sc == 1) {
        x
    } else if (sc == 4) {
        if head(x).is_none() {
            cons(None, al_wrap((4 * tail(x))))
        } else {
            cons(vec![sym("x4"), head(x)], al_wrap((4 * tail(x))))
        }
    } else if (!(sc == 8)) {
        None
    } else if head(x).is_none() {
        cons(None, al_wrap((8 * tail(x))))
    } else if (al_eq(head(head(x)), sym("sar")) &&
        al_truthy(&(xa_air_opt_lv_m8_p(vec![nth(1, head(x))], cx)))) {
        cons(nth(1, head(x)), al_wrap((8 * tail(x))))
    } else {
        cons(vec![sym("x8"), head(x)], al_wrap((8 * tail(x))))
    }
}

/// Fields (ety vterm root cb sc off val idx) of a raw packed-vector `l.loadx`/`l.storex`.
pub fn xa_air_opt_lv_mem(ins: Val, cx: Val) -> Val {
    let args = xa_air_inst_args(ins);
    let st = (xa_air_opt_licm_opstr(xa_air_inst_op(ins)) == "l.storex");
    let ok = (xa_list_len(args) == (if al_truthy(&(st)) { 6 } else { 5 }));
    let ety = if (al_truthy(&(ok)) && pairp(nth(0, args)) && al_eq(head(nth(0, args)), sym("imm-type"))) {
        (nth(1, nth(0, args))).to_string()
    } else {
        ""
    };
    let eb = xa_air_opt_lv_eb(ety);
    let vt = (if (al_truthy(&(ok)) && (eb > 0)) { xa_air_opt_lv_cn(nth(1, args), cx, 0) } else { None });
    let sc = (if (al_truthy(&(ok)) && (eb > 0)) { xa_air_opt_loop_imm(nth(3, args)) } else { None });
    let off = (if (al_truthy(&(ok)) && (eb > 0)) { xa_air_opt_loop_imm(nth(4, args)) } else { None });
    let sc_ok = (numberp(sc) && ((sc == eb) || ((eb == 8) && (sc == 1))));
    let bp = (if al_truthy(&(sc_ok)) { xa_air_opt_lv_bpos(nth(2, args), sc, cx) } else { None });
    if ((eb > 0) &&
        pairp(vt) &&
        pairp(head(vt)) &&
        (tail(vt) == 0) &&
        (al_eq(head(head(vt)), sym("o")) ||
            (al_eq(head(head(vt)), sym("hp")) && cx[6].contains_key(nth(1, head(vt))))) &&
        (xa_air_opt_licm_type_of(nth(1, head(vt)), cx[1][2]) == "val") &&
        pairp(bp) &&
        numberp(off)) {
        vec![
            ety,
            head(vt),
            head(bp),
            al_wrap((tail(bp) + off)),
            sc,
            off,
            (if al_truthy(&(st)) { nth(5, args) } else { None }),
            xa_air_opt_lv_u_res(nth(2, args), cx[3], 0)
        ]
    } else {
        None
    }
}

/// Build an `'l` trace-load leaf `(list 'l vterm root cb sc off pos idx load-nm)` for load variable `lnm` of type
/// `ety`, or nil if `lnm` is not a matching trace load.
// local
fn xa_air_opt_lv_vt_ld(lnm: Val, cx: Val, ety: Val, lds: Val) -> Val {
    if (!lds.contains_key(lnm)) {
        None
    } else {
        let m = xa_air_opt_lv_mem(tail(lds.get(lnm)), cx);
        if (pairp(m) && (nth(0, m) == ety)) {
            vec![
                sym("l"),
                nth(1, m),
                nth(2, m),
                nth(3, m),
                nth(4, m),
                nth(5, m),
                head(lds.get(lnm)),
                nth(7, m),
                lnm
            ]
        } else {
            None
        }
    }
}

/// True when operand `r` is IV-free in `cx` (can be materialized in the dispatch block).
// local
fn xa_air_opt_lv_vt_inv_p(r: Val, cx: Val) -> Val {
    let e = xa_air_opt_lv_ev(r, cx, None, xa_air_opt_loop_ms(HashMap::new()), None, 0);
    (pairp(e) && (nth(3, e)).is_none())
}

/// Match one leaf of a widened `f32` op (`l.cvt.f64.f32` of a trace `f32` load, or an IV-free `f64` scalar guarded to
/// exact `f32` round-trip in D2): returns `'l` or `('if32 r)` or nil.
// local
fn xa_air_opt_lv_vt_f32_leaf(a: Val, cx: Val, lds: Val) -> Val {
    let r = xa_air_opt_lv_u_res(a, cx[3], 0);
    let fx = cx[1];
    if (al_truthy(&(xa_air_opt_licm_var_p(r))) && (xa_air_opt_loop_def_op(r, fx) == "l.cvt.f64.f32")) {
        let la = xa_air_opt_lv_u_res(head(xa_air_opt_loop_def_args(r, fx)), cx[3], 0);
        if al_truthy(&(xa_air_opt_licm_var_p(la))) {
            xa_air_opt_lv_vt_ld(nth(1, la), cx, "f32", lds)
        } else {
            None
        }
    } else if (((!al_truthy(&(xa_air_opt_licm_var_p(r)))) ||
            (xa_air_opt_licm_type_of(nth(1, r), fx[2]) == "f64")) &&
        al_truthy(&(xa_air_opt_lv_vt_inv_p(r, cx)))) {
        vec![sym("if32"), r]
    } else {
        None
    }
}

/// Match one operand of an explicit `f32` `l.fma` (raw trace `f32` load or IV-free `f32`): returns `'l`, `('i r)`, or nil.
// local
fn xa_air_opt_lv_vt_f32_raw(a: Val, cx: Val, lds: Val) -> Val {
    let r = xa_air_opt_lv_u_res(a, cx[3], 0);
    let fx = cx[1];
    if (al_truthy(&(xa_air_opt_licm_var_p(r))) && lds.contains_key(nth(1, r))) {
        xa_air_opt_lv_vt_ld(nth(1, r), cx, "f32", lds)
    } else if (al_truthy(&(xa_air_opt_licm_var_p(r))) &&
        (xa_air_opt_licm_type_of(nth(1, r), fx[2]) == "f32") &&
        al_truthy(&(xa_air_opt_lv_vt_inv_p(r, cx)))) {
        vec![sym("i"), r]
    } else {
        None
    }
}

/// Value tree of a stored `f32` operand `a`: IV-free `f32` fill, direct/widened-narrowed `f32` copy, single widened
/// `f64` op (`+`/`-`/`*`/`min`/`max`, zero double-rounding on `f32` leaves), or explicit `f32` `l.fma`.
// local
fn xa_air_opt_lv_vt_f32(a: Val, cx: Val, lds: Val) -> Val {
    let r = xa_air_opt_lv_u_res(a, cx[3], 0);
    let fx = cx[1];
    let ty = if al_truthy(&(xa_air_opt_licm_var_p(r))) {
        xa_air_opt_licm_type_of(nth(1, r), fx[2])
    } else {
        None
    };
    if (!(ty == "f32")) {
        None
    } else if al_truthy(&(xa_air_opt_lv_vt_inv_p(r, cx))) {
        vec![sym("i"), r]
    } else if lds.contains_key(nth(1, r)) {
        xa_air_opt_lv_vt_ld(nth(1, r), cx, "f32", lds)
    } else if ((xa_air_opt_loop_def_op(r, fx) == "l.fma") &&
        (xa_list_len(xa_air_opt_loop_def_args(r, fx)) == 3)) {
        let fa = xa_air_opt_loop_def_args(r, fx);
        let x = xa_air_opt_lv_vt_f32_raw(nth(0, fa), cx, lds);
        let y = (if al_truthy(&(x)) { xa_air_opt_lv_vt_f32_raw(nth(1, fa), cx, lds) } else { None });
        let z = (if al_truthy(&(y)) { xa_air_opt_lv_vt_f32_raw(nth(2, fa), cx, lds) } else { None });
        if al_truthy(&(z)) {
            vec![sym("f"), "v.fma", x, y, z]
        } else {
            None
        }
    } else if (xa_air_opt_loop_def_op(r, fx) == "l.cvt.f32.f64") {
        let w = xa_air_opt_lv_u_res(head(xa_air_opt_loop_def_args(r, fx)), cx[3], 0);
        let wop = (if al_truthy(&(xa_air_opt_licm_var_p(w))) { xa_air_opt_loop_def_op(w, fx) } else { "" });
        let wa = (if al_truthy(&(xa_air_opt_licm_var_p(w))) { xa_air_opt_loop_def_args(w, fx) } else { None });
        if (wop == "l.cvt.f64.f32") {
            let ld = xa_air_opt_lv_u_res(head(wa), cx[3], 0);
            if (al_truthy(&(xa_air_opt_licm_var_p(ld))) && lds.contains_key(nth(1, ld))) {
                let ll = xa_air_opt_lv_vt_ld(nth(1, ld), cx, "f32", lds);
                if al_truthy(&(ll)) {
                    vec![sym("o"), "v.add", ll, vec![sym("if32-nz")]]
                } else {
                    None
                }
            } else if (al_truthy(&(xa_air_opt_licm_var_p(ld))) && (xa_air_opt_loop_def_op(ld, fx) == "l.fma")) {
                xa_air_opt_lv_vt_f32(ld, cx, lds)
            } else {
                None
            }
        } else if ((xa_list_len(wa) == 2) &&
            ((wop == "l.fadd") ||
                (wop == "l.fsub") ||
                (wop == "l.fmul") ||
                (wop == "l.fmin") ||
                (wop == "l.fmax"))) {
            let vop = xa_air_opt_lv_map_vop(wop, "f32");
            let lx = xa_air_opt_lv_vt_f32_leaf(nth(0, wa), cx, lds);
            let ly0 = xa_air_opt_lv_vt_f32_leaf(nth(1, wa), cx, lds);
            let ly = if (pairp(ly0) && al_eq(head(ly0), sym("l")) && ((vop == "v.min") || (vop == "v.max"))) {
                vec![sym("o"), "v.add", ly0, vec![sym("if32-nz")]]
            } else {
                ly0
            };
            if (al_truthy(&(vop)) && al_truthy(&(lx)) && al_truthy(&(ly))) {
                vec![sym("o"), vop, lx, ly]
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

/// Value tree inside a peeled `i32` (`is-u8 = nil`) or `i8` (`is-u8 = t`) expression of `i64` ops.
// local
fn xa_air_opt_lv_vt_subint(a: Val, is_u8: Val, tag_p: Val, wrap_p: Val, cx: Val, lds: Val, d: i64) -> Val {
    let r = xa_air_opt_lv_u_res(a, cx[3], 0);
    let fx = cx[1];
    let ety = (if al_truthy(&(is_u8)) { "i8" } else { "i32" });
    if (d > 10) {
        None
    } else if ((numberp(xa_air_opt_loop_imm(r)) ||
            (al_truthy(&(xa_air_opt_licm_var_p(r))) && (xa_air_opt_licm_type_of(nth(1, r), fx[2]) == "i64"))) &&
        al_truthy(&(xa_air_opt_lv_vt_inv_p(r, cx)))) {
        vec![
            (if (!al_truthy(&(is_u8))) { sym("ii32") } else { (if al_truthy(&(wrap_p)) { sym("ii8w") } else { sym("ii8") }) }),
            r,
            tag_p
        ]
    } else if (!al_truthy(&(xa_air_opt_licm_var_p(r)))) {
        None
    } else {
        let op = xa_air_opt_loop_def_op(r, fx);
        let args = xa_air_opt_loop_def_args(r, fx);
        if (al_truthy(&(tag_p)) &&
            (op == "l.shl") &&
            (xa_list_len(args) == 2) &&
            (nth(1, args) == vec![sym("imm-i"), 3])) {
            xa_air_opt_lv_vt_subint(nth(0, args), is_u8, None, wrap_p, cx, lds, al_wrap((d + 1)))
        } else if ((!al_truthy(&(tag_p))) &&
            (op == (if al_truthy(&(is_u8)) { "l.zext" } else { "l.sext" })) &&
            (xa_list_len(args) == 2)) {
            let la = xa_air_opt_lv_u_res(nth(1, args), cx[3], 0);
            if al_truthy(&(xa_air_opt_licm_var_p(la))) {
                xa_air_opt_lv_vt_ld(nth(1, la), cx, ety, lds)
            } else {
                None
            }
        } else if (al_truthy(&(is_u8)) &&
            (!al_truthy(&(wrap_p))) &&
            (d == 0) &&
            (op == "l.and") &&
            (xa_list_len(args) == 2) &&
            al_truthy(&({
                let msk = (if al_truthy(&(tag_p)) { 2040 } else { 255 });
                ((xa_air_opt_loop_imm(nth(1, args)) == msk) || (xa_air_opt_loop_imm(nth(0, args)) == msk))
            }))) {
            let msk = (if al_truthy(&(tag_p)) { 2040 } else { 255 });
            let in_ = (if (xa_air_opt_loop_imm(nth(1, args)) == msk) { nth(0, args) } else { nth(1, args) });
            if (xa_air_opt_loop_def_op(in_, fx) == "l.add") {
                xa_air_opt_lv_vt_subint(in_, true, tag_p, true, cx, lds, al_wrap((d + 1)))
            } else {
                None
            }
        } else if ((xa_list_len(args) == 2) &&
            ((op == "l.xor") ||
                (op == "l.and") ||
                (op == "l.or") ||
                (al_truthy(&(is_u8)) && al_truthy(&(wrap_p)) && (op == "l.add")))) {
            xa_air_opt_lv_vt_subint_bin(op, args, ety, is_u8, tag_p, wrap_p, cx, lds, d)
        } else {
            None
        }
    }
}

/// Mutual helper for binary ops inside `xa-air-opt-lv-vt-subint` (keeps `vt-subint` free of non-tail self-recursion).
// local
fn xa_air_opt_lv_vt_subint_bin(op: Val, args: Val, ety: Val, is_u8: Val, tag_p: Val, wrap_p: Val, cx: Val, lds: Val, d: i64) -> Val {
    let vop = (if (op == "l.add") { "v.add" } else { xa_air_opt_lv_map_vop(op, ety) });
    let lx = xa_air_opt_lv_vt_subint(nth(0, args), is_u8, tag_p, wrap_p, cx, lds, al_wrap((d + 1)));
    let ly = xa_air_opt_lv_vt_subint(nth(1, args), is_u8, tag_p, wrap_p, cx, lds, al_wrap((d + 1)));
    if (al_truthy(&(vop)) && al_truthy(&(lx)) && al_truthy(&(ly))) {
        vec![sym("o"), vop, lx, ly]
    } else {
        None
    }
}

/// Value tree of a stored `i32` or `i8` operand `a`: direct trace load, or `(l.trunc ety x)` (peeling `(l.sar y 3)`).
// local
fn xa_air_opt_lv_vt_int(a: Val, cx: Val, ety: Val, lds: Val) -> Val {
    let r = xa_air_opt_lv_u_res(a, cx[3], 0);
    let fx = cx[1];
    let is_u8 = (ety == "i8");
    let ty = if al_truthy(&(xa_air_opt_licm_var_p(r))) {
        xa_air_opt_licm_type_of(nth(1, r), fx[2])
    } else {
        None
    };
    if (!(ty == ety)) {
        None
    } else if lds.contains_key(nth(1, r)) {
        xa_air_opt_lv_vt_ld(nth(1, r), cx, ety, lds)
    } else if ((xa_air_opt_loop_def_op(r, fx) == "l.trunc") &&
        (xa_list_len(xa_air_opt_loop_def_args(r, fx)) == 2)) {
        let ta = xa_air_opt_lv_u_res(nth(1, xa_air_opt_loop_def_args(r, fx)), cx[3], 0);
        let sar_p = if al_truthy(&(xa_air_opt_licm_var_p(ta))) {
            (
                (xa_air_opt_loop_def_op(ta, fx) == "l.sar") &&
                (nth(1, xa_air_opt_loop_def_args(ta, fx)) == vec![sym("imm-i"), 3])
            )
        } else {
            None
        };
        let v0 = (if al_truthy(&(sar_p)) { nth(0, xa_air_opt_loop_def_args(ta, fx)) } else { ta });
        xa_air_opt_lv_vt_subint(v0, is_u8, sar_p, None, cx, lds, 0)
    } else if al_truthy(&(xa_air_opt_lv_vt_inv_p(r, cx))) {
        vec![sym("i"), r]
    } else {
        None
    }
}

/// Value tree of lane operand `a` for SLP matching over element type `ety`.
pub fn xa_air_opt_lv_vt(a: Val, cx: Val, ety: Val, lds: Val, d: i64) -> Val {
    if (ety == "f32") {
        if (d == 0) {
            xa_air_opt_lv_vt_f32(a, cx, lds)
        } else {
            None
        }
    } else if ((ety == "i32") || (ety == "i8")) {
        if (d == 0) {
            xa_air_opt_lv_vt_int(a, cx, ety, lds)
        } else {
            None
        }
    } else {
        let r = xa_air_opt_lv_u_res(a, cx[3], 0);
        let fx = cx[1];
        let ty = (if al_truthy(&(xa_air_opt_licm_var_p(r))) { xa_air_opt_licm_type_of(nth(1, r), fx[2]) } else { (if numberp(xa_air_opt_loop_imm(r)) { "i64" } else { None }) });
        let inv = (if (ty == ety) { (if (d < 18) { xa_air_opt_lv_vt_inv_p(r, cx) } else { None }) } else { None });
        if ((d > 18) || (!(ty == ety))) {
            None
        } else if al_truthy(&(inv)) {
            vec![sym("i"), r]
        } else if lds.contains_key(nth(1, r)) {
            xa_air_opt_lv_vt_ld(nth(1, r), cx, ety, lds)
        } else {
            xa_air_opt_lv_vt_op(r, cx, ety, lds, d)
        }
    }
}

/// Arithmetic node case of xa-air-opt-lv-vt. A negative product can only feed a store because it is emitted per lane.
pub fn xa_air_opt_lv_vt_op(r: Val, cx: Val, ety: Val, lds: Val, d: i64) -> Val {
    let ins = xa_air_opt_loop_def(nth(1, r), cx[1]);
    let op = (if ins.is_none() { "" } else { xa_air_opt_licm_opstr(xa_air_inst_op(ins)) });
    let args = (if ins.is_none() { None } else { xa_air_inst_args(ins) });
    let vop = if ((ety == "f64") && (op == "l.fmsub") && (d == 0)) {
        "l.fmsub"
    } else {
        xa_air_opt_lv_map_vop(op, ety)
    };
    let un = (vop == "v.sqrt");
    let ternary = ((vop == "v.fma") || (vop == "l.fmsub"));
    let site = xa_air_opt_licm_site(nth(1, r), cx[1][2], cx[1][0]);
    if (vop.is_none() ||
        (!(xa_list_len(args) == (if al_truthy(&(un)) { 1 } else { (if al_truthy(&(ternary)) { 3 } else { 2 }) }))) ||
        site.is_none() ||
        (!(cx[0][1].contains_key(nth(0, site))))) {
        None
    } else {
        let x = xa_air_opt_lv_vt(nth(0, args), cx, ety, lds, al_wrap((d + 1)));
        let y = if al_truthy(&(un)) {
            None
        } else {
            xa_air_opt_lv_vt(nth(1, args), cx, ety, lds, al_wrap((d + 1)))
        };
        let z = if al_truthy(&(ternary)) {
            xa_air_opt_lv_vt(nth(2, args), cx, ety, lds, al_wrap((d + 1)))
        } else {
            None
        };
        if x.is_none() {
            None
        } else if al_truthy(&(un)) {
            vec![sym("u"), vop, x]
        } else if y.is_none() {
            None
        } else if al_truthy(&(ternary)) {
            if z.is_none() {
                None
            } else {
                vec![sym("f"), vop, x, y, z]
            }
        } else {
            vec![sym("o"), vop, x, y]
        }
    }
}

/// True when `node` is any SLP invariant leaf (`'i`, `'if32`, `'if32-nz`, `'ii32`, `'ii8`, or `'ii8w`).
// local
fn xa_air_opt_lv_vt_inv_node_p(node: Val) -> Val {
    (
        pairp(node) &&
        (
            al_eq(head(node), sym("i")) ||
            (
                al_eq(head(node), sym("if32")) ||
                (
                    al_eq(head(node), sym("if32-nz")) ||
                    (
                        al_eq(head(node), sym("ii32")) ||
                        (al_eq(head(node), sym("ii8")) || al_eq(head(node), sym("ii8w")))
                    )
                )
            )
        )
    )
}

/// Dispatch-table invariant payload for an invariant leaf node: operand itself for `'i`, whole node for typed scalars.
// local
fn xa_air_opt_lv_vt_inv_key(node: Val) -> Val {
    if al_eq(head(node), sym("i")) {
        nth(1, node)
    } else {
        node
    }
}

/// True when value tree `y` of lane l equals tree `x` of lane 0 with every load's byte position advanced by `eb * l`
/// (worklist `wl` of tree pairs).
pub fn xa_air_opt_lv_vt_eq(wl: Val, l: i64, eb: i64) -> Val {
    if wl.is_none() {
        true
    } else {
        let x = head(head(wl));
        let y = tail(head(wl));
        if (x.is_none() || y.is_none() || (!(al_eq(head(x), head(y))))) {
            None
        } else if al_truthy(&(xa_air_opt_lv_vt_inv_node_p(x))) {
            if (x == y) {
                xa_air_opt_lv_vt_eq(tail(wl), l, eb)
            } else {
                None
            }
        } else if al_eq(head(x), sym("l")) {
            if ((nth(1, x) == nth(1, y)) &&
                (nth(2, x) == nth(2, y)) &&
                (al_wrap((nth(3, x) + al_wrap((eb * l)))) == nth(3, y)) &&
                (nth(4, x) == nth(4, y))) {
                xa_air_opt_lv_vt_eq(tail(wl), l, eb)
            } else {
                None
            }
        } else if (al_eq(head(x), sym("o")) || al_eq(head(x), sym("f"))) {
            if (nth(1, x) == nth(1, y)) {
                let rest = (if al_eq(head(x), sym("f")) { cons(cons(nth(4, x), nth(4, y)), tail(wl)) } else { tail(wl) });
                xa_air_opt_lv_vt_eq(cons(cons(nth(2, x), nth(2, y)), cons(cons(nth(3, x), nth(3, y)), rest)), l, eb)
            } else {
                None
            }
        } else if al_eq(head(x), sym("u")) {
            if (nth(1, x) == nth(1, y)) {
                xa_air_opt_lv_vt_eq(cons(cons(nth(2, x), nth(2, y)), tail(wl)), l, eb)
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Load leaves ('l ...) and invariant leaves of the value trees in worklist `wl` (a unary node's missing second child
/// is nil and skipped): returns (loads . invs).
pub fn xa_air_opt_lv_vt_leaves(wl: Val, lds: Val, invs: Val) -> Val {
    if wl.is_none() {
        cons(lds, invs)
    } else if head(wl).is_none() {
        xa_air_opt_lv_vt_leaves(tail(wl), lds, invs)
    } else if al_eq(head(head(wl)), sym("l")) {
        xa_air_opt_lv_vt_leaves(tail(wl), cons(head(wl), lds), invs)
    } else if al_truthy(&(xa_air_opt_lv_vt_inv_node_p(head(wl)))) {
        xa_air_opt_lv_vt_leaves(tail(wl), lds, cons(xa_air_opt_lv_vt_inv_key(head(wl)), invs))
    } else if al_eq(head(head(wl)), sym("f")) {
        xa_air_opt_lv_vt_leaves(append(tail(tail(head(wl))), tail(wl)), lds, invs)
    } else {
        xa_air_opt_lv_vt_leaves(cons(nth(2, head(wl)), cons(nth(3, head(wl)), tail(wl))), lds, invs)
    }
}

/// Store entries `(pos inst ety vterm root cb sc off val idx)` of the trace store records `sts`.
pub fn xa_air_opt_lv_slp_ents(sts: Val, cx: Val, acc: Val) -> Val {
    if sts.is_none() {
        reverse(acc)
    } else {
        let m = xa_air_opt_lv_mem(tail(head(sts)), cx);
        if (m.is_none() || (nth(6, m)).is_none()) {
            None
        } else {
            xa_air_opt_lv_slp_ents(tail(sts), cx, cons(cons(head(head(sts)), cons(tail(head(sts)), m)), acc))
        }
    }
}

/// Store entry of `es` with the least byte position (ties keep the earlier one).
pub fn xa_air_opt_lv_slp_min(es: Val, best: Val) -> Val {
    if es.is_none() {
        best
    } else if (nth(5, head(es)) < nth(5, best)) {
        xa_air_opt_lv_slp_min(tail(es), head(es))
    } else {
        xa_air_opt_lv_slp_min(tail(es), best)
    }
}

/// Lane map ((cb - c0) / eb -> store entry) when every entry of `es` shares the element type, vector, root, scale and
/// displacement of `first` and the byte positions are distinct multiples of `eb` above c0 within g lanes; else nil.
pub fn xa_air_opt_lv_slp_lanes(es: Val, first: Val, c0: i64, g: i64, eb: i64, m: Val) -> Val {
    if es.is_none() {
        m
    } else {
        let e = head(es);
        let dc = al_wrap((nth(5, e) - c0));
        let k = al_wrap(al_div(dc, eb));
        if ((!(al_wrap((k * eb)) == dc)) ||
            (k < 0) ||
            (k >= g) ||
            m.contains_key(k) ||
            (!(nth(2, e) == nth(2, first))) ||
            (!(nth(3, e) == nth(3, first))) ||
            (!(nth(4, e) == nth(4, first))) ||
            (!(nth(6, e) == nth(6, first)))) {
            None
        } else {
            xa_air_opt_lv_slp_lanes(tail(es), first, c0, g, eb, map_put(m, k, e))
        }
    }
}

/// Value trees of lanes l..g-1, each checked against lane 0's tree `t0` advanced by its lane: returns all trees or nil.
pub fn xa_air_opt_lv_slp_trees(lanes: Val, l: i64, g: i64, eb: i64, cx: Val, ety: Val, lds: Val, t0: Val, acc: Val) -> Val {
    if (l >= g) {
        acc
    } else {
        let tl = xa_air_opt_lv_vt(nth(8, lanes.get(l)), cx, ety, lds, 0);
        if ((!tl.is_none()) && al_truthy(&(xa_air_opt_lv_vt_eq(vec![cons(t0, tl)], l, eb)))) {
            xa_air_opt_lv_slp_trees(lanes, al_wrap((l + 1)), g, eb, cx, ety, lds, t0, cons(tl, acc))
        } else {
            None
        }
    }
}

/// True when no store entry of `es` before trace position `pos` writes byte position `c`.
pub fn xa_air_opt_lv_slp_unwritten_p(es: Val, pos: i64, c: i64) -> Val {
    if es.is_none() {
        true
    } else if ((nth(0, head(es)) < pos) && (nth(5, head(es)) == c)) {
        None
    } else {
        xa_air_opt_lv_slp_unwritten_p(tail(es), pos, c)
    }
}

/// Same-vector screen of load leaf `x` against the lane group `gr` (#(g lanes dterm droot trees es c0 early)).
pub fn xa_air_opt_lv_ms_same_p(x: Val, gr: Val, mode: Val, u: i64, eb: i64) -> Val {
    let e = head(gr[5]);
    let dc = al_wrap((gr[6] - nth(3, x)));
    let k = al_wrap(al_div(dc, eb));
    if (nth(2, x) == gr[3]) {
        if (al_wrap((k * eb)) == dc) {
            (if al_eq(mode, sym("u")) { xa_air_opt_lv_slp_unwritten_p(gr[5], nth(6, x), nth(3, x)) } else { (if al_eq(mode, sym("s2")) { if al_truthy(&(xa_air_opt_lv_slp_unwritten_p(gr[5], nth(6, x), nth(3, x)))) {
                (!((k >= 1) && (k < al_wrap((2 * u)))))
            } else {
                None
            } } else { (!(((k >= 1) && (k < u)) || ((k == 0) && (nth(6, x) > nth(0, e))))) }) })
        } else {
            None
        }
    } else {
        None
    }
}

/// Vector pair list `ps` with the unordered pair (a . b) added unless present.
pub fn xa_air_opt_lv_pair_plus_(a: Val, b: Val, ps: Val) -> Val {
    if (al_truthy(&(xa_air_opt_lv_mem_op_p(cons(a, b), ps))) ||
        al_truthy(&(xa_air_opt_lv_mem_op_p(cons(b, a), ps)))) {
        ps
    } else {
        cons(cons(a, b), ps)
    }
}

/// Same-vector runtime non-overlap guard record `('noov d-idx d-sc d-off l-idx l-sc l-off wbytes lbef)` for a single-latch
/// `'s` load `x` reading group `gr`'s vector at a distinct root advancing `eb` bytes/iter; nil when unsupported.
// local
fn xa_air_opt_lv_ms_noov(x: Val, gr: Val, eb: i64, vf: i64) -> Val {
    let e = head(gr[5]);
    let wbytes = al_wrap((al_wrap((2 * vf)) * eb));
    if ((wbytes > 0) && (!((nth(9, e)).is_none())) && (!((nth(7, x)).is_none()))) {
        vec![
            sym("noov"),
            nth(9, e),
            nth(6, e),
            nth(7, e),
            nth(7, x),
            nth(4, x),
            nth(5, x),
            wbytes,
            (nth(6, x) < nth(0, e))
        ]
    } else {
        None
    }
}

/// Load leaf `x` against the lane groups `gs`: a group whose vector it reads must pass xa-air-opt-lv-ms-same-p (or emit
/// a `'noov` runtime offset guard on `'s`), every other group's vector is paired for a dispatch inequality test.
pub fn xa_air_opt_lv_ms_x(x: Val, gs: Val, mode: Val, u: i64, eb: i64, vf: i64, ps: Val) -> Val {
    if gs.is_none() {
        ps
    } else if (nth(1, x) == head(gs)[2]) {
        if al_truthy(&(xa_air_opt_lv_ms_same_p(x, head(gs), mode, u, eb))) {
            xa_air_opt_lv_ms_x(x, tail(gs), mode, u, eb, vf, ps)
        } else if al_eq(mode, sym("s")) {
            let nv = xa_air_opt_lv_ms_noov(x, head(gs), eb, vf);
            if nv.is_none() {
                sym("no")
            } else {
                xa_air_opt_lv_ms_x(x, tail(gs), mode, u, eb, vf, (if al_truthy(&(xa_air_opt_lv_mem_op_p(nv, ps))) { ps } else { cons(nv, ps) }))
            }
        } else {
            sym("no")
        }
    } else {
        xa_air_opt_lv_ms_x(x, tail(gs), mode, u, eb, vf, xa_air_opt_lv_pair_plus_(vec![sym("var"), nth(1, head(gs)[2])], vec![sym("var"), nth(1, nth(1, x))], ps))
    }
}

/// Alias and coverage screen of the load leaves `ls` against the lane groups `gs` (xa-air-opt-lv-ms-x).
pub fn xa_air_opt_lv_ms_alias(ls: Val, gs: Val, mode: Val, cx: Val, c: i64, u: i64, eb: i64, vf: i64, chk: Val, poss: Val, ps: Val) -> Val {
    if ls.is_none() {
        cons(poss, ps)
    } else {
        let x = head(ls);
        let ok = (if al_eq(mode, sym("u")) { chk.contains_key(xa_air_opt_lv_slp_idx_key(nth(7, x), cx[3], cx[1])) } else { (if al_eq(mode, sym("s2")) { (xa_air_opt_lv_dv(nth(2, x), cx, c, 0) == al_wrap((2 * eb))) } else { (xa_air_opt_lv_dv(nth(2, x), cx, c, 0) == eb) }) });
        let p2 = (if al_truthy(&(ok)) { xa_air_opt_lv_ms_x(x, gs, mode, u, eb, vf, ps) } else { sym("no") });
        if al_eq(p2, sym("no")) {
            None
        } else {
            xa_air_opt_lv_ms_alias(tail(ls), gs, mode, cx, c, u, eb, vf, chk, map_put(poss, nth(6, x), true), p2)
        }
    }
}

/// Inequality pairs `ps` extended with every pair of lane-group vectors (`rest` the groups after the first of `gs`):
/// 'no when two groups store the same vector, which a dispatch could not order.
pub fn xa_air_opt_lv_ms_gpairs(gs: Val, rest: Val, ps: Val) -> Val {
    if gs.is_none() {
        ps
    } else if rest.is_none() {
        xa_air_opt_lv_ms_gpairs(tail(gs), (if pairp(tail(gs)) { tail(tail(gs)) } else { None }), ps)
    } else if (head(gs)[2] == head(rest)[2]) {
        sym("no")
    } else {
        xa_air_opt_lv_ms_gpairs(gs, tail(rest), xa_air_opt_lv_pair_plus_(vec![sym("var"), nth(1, head(gs)[2])], vec![sym("var"), nth(1, head(rest)[2])], ps))
    }
}

/// Value trees of every lane group of `gs`, appended in group order.
pub fn xa_air_opt_lv_ms_trees(gs: Val, acc: Val) -> Val {
    if gs.is_none() {
        acc
    } else {
        xa_air_opt_lv_ms_trees(tail(gs), append(acc, head(gs)[4]))
    }
}

/// True when a load leaf of `ls` reads vector `dterm`.
pub fn xa_air_opt_lv_ms_ld_p(ls: Val, dterm: Val) -> Val {
    if ls.is_none() {
        None
    } else if (nth(1, head(ls)) == dterm) {
        true
    } else {
        xa_air_opt_lv_ms_ld_p(tail(ls), dterm)
    }
}

/// Lane groups `gs` with field 7 set: true when a single-latch group's vector no later group's value trees load, so
/// its stores may follow its own values at once (other vectors are proven distinct); two-latch groups store last.
pub fn xa_air_opt_lv_ms_early(gs: Val, mode: Val, acc: Val) -> Val {
    if gs.is_none() {
        reverse(acc)
    } else {
        let gr = head(gs);
        let ok = (
            al_eq(mode, sym("s")) &&
            (!(al_truthy(&(xa_air_opt_lv_ms_ld_p(head(xa_air_opt_lv_vt_leaves(xa_air_opt_lv_ms_trees(tail(gs), None), None, None)), gr[2])))))
        );
        xa_air_opt_lv_ms_early(tail(gs), mode, cons(vec![gr[0], gr[1], gr[2], gr[3], gr[4], gr[5], gr[6], ok], acc))
    }
}

/// Invariant first operands (deduplicated) of the `v.add`/`v.mul` nodes of the value trees in worklist `wl`.
pub fn xa_air_opt_lv_nn_scan(wl: Val, acc: Val) -> Val {
    if wl.is_none() {
        acc
    } else if head(wl).is_none() {
        xa_air_opt_lv_nn_scan(tail(wl), acc)
    } else if al_eq(head(head(wl)), sym("o")) {
        let x = head(wl);
        let a = nth(2, x);
        let hit = (
            ((nth(1, x) == "v.add") || (nth(1, x) == "v.mul")) &&
            (al_eq(head(a), sym("i")) && (!(al_truthy(&(xa_air_opt_lv_mem_op_p(nth(1, a), acc))))))
        );
        xa_air_opt_lv_nn_scan(cons(nth(2, x), cons(nth(3, x), tail(wl))), (if al_truthy(&(hit)) { cons(nth(1, a), acc) } else { acc }))
    } else if al_eq(head(head(wl)), sym("u")) {
        xa_air_opt_lv_nn_scan(cons(nth(2, head(wl)), tail(wl)), acc)
    } else {
        xa_air_opt_lv_nn_scan(tail(wl), acc)
    }
}

/// Plan #(ety u groups pairs invs mode nn) of the lane groups `gs` (nil on failure) whose load leaves pass the alias.
pub fn xa_air_opt_lv_ms_plan(gs: Val, ety: Val, u: i64, mode: Val, cx: Val, c: i64, chk: Val, lds: Val) -> Val {
    let eb = xa_air_opt_lv_eb(ety);
    let vf = xa_air_opt_lv_vf(ety);
    let ts = (if (gs.is_none() || (eb <= 0)) { None } else { xa_air_opt_lv_ms_trees(gs, None) });
    let lv = (if ts.is_none() { None } else { xa_air_opt_lv_vt_leaves(ts, None, None) });
    let gp = (if ts.is_none() { sym("no") } else { xa_air_opt_lv_ms_gpairs(gs, tail(gs), None) });
    let al = if al_eq(gp, sym("no")) {
        None
    } else {
        xa_air_opt_lv_ms_alias(head(lv), gs, mode, cx, c, u, eb, vf, chk, HashMap::new(), gp)
    };
    if (al.is_none() || (!(head(al).len() == lds.len()))) {
        None
    } else {
        vec![
            ety,
            u,
            xa_air_opt_lv_ms_early(gs, mode, None),
            tail(al),
            tail(lv),
            mode,
            (if ((ety == "f64") || (ety == "f32")) { xa_air_opt_lv_nn_scan(ts, None) } else { None })
        ]
    }
}

/// Canonical bounds-check key for `op`: normalizes `(l.val.bits v)` of a non-pointer `v` to `"vb:<v>"`.
pub fn xa_air_opt_lv_slp_idx_key(op: Val, pb: Val, fx: Val) -> Val {
    let da = if (xa_air_opt_loop_def_op(op, fx) == "l.val.bits") {
        xa_air_opt_loop_def_args(op, fx)
    } else {
        None
    };
    let v = (if (pairp(da) && tail(da).is_none()) { xa_air_opt_lv_u_res(head(da), pb, 0) } else { None });
    if (al_truthy(&(xa_air_opt_licm_var_p(v))) && al_truthy(&(xa_air_opt_bw_nonptr_p(nth(1, v), fx)))) {
        concat("vb:", nth(1, v))
    } else {
        op.to_string()
    }
}

/// Map of the resolved index operands (canonicalized keys) of the bounds checks among `chks`.
pub fn xa_air_opt_lv_slp_chk(chks: Val, pb: Val, fx: Val, m: Val) -> Val {
    if chks.is_none() {
        m
    } else if al_eq(head(head(chks)), sym("b")) {
        xa_air_opt_lv_slp_chk(tail(chks), pb, fx, map_put(m, xa_air_opt_lv_slp_idx_key(xa_air_opt_lv_u_res(nth(1, head(chks)), pb, 0), pb, fx), true))
    } else {
        xa_air_opt_lv_slp_chk(tail(chks), pb, fx, m)
    }
}

/// True when the index of every store entry of `es` is a checked index of `chk`.
pub fn xa_air_opt_lv_slp_st_chk_p(es: Val, chk: Val, pb: Val, fx: Val) -> Val {
    if es.is_none() {
        true
    } else if chk.contains_key(xa_air_opt_lv_slp_idx_key(nth(9, head(es)), pb, fx)) {
        xa_air_opt_lv_slp_st_chk_p(tail(es), chk, pb, fx)
    } else {
        None
    }
}

/// True when operand `a` is in the list `xs`.
pub fn xa_air_opt_lv_mem_op_p(a: Val, xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if (a == head(xs)) {
        true
    } else {
        xa_air_opt_lv_mem_op_p(a, tail(xs))
    }
}

/// Store entries `es` (in trace order) partitioned by element type, vector, root, scale and displacement into
/// lane-group candidates, in first-seen order (`keys` reversed), entries in trace order.
pub fn xa_air_opt_lv_slp_part(es: Val, keys: Val, m: Val) -> Val {
    if es.is_none() {
        xa_air_opt_lv_slp_part_out(keys, m, None)
    } else {
        let e = head(es);
        let k = (vec![nth(2, e), nth(3, e), nth(4, e), nth(6, e)]).to_string();
        xa_air_opt_lv_slp_part(tail(es), (if m.contains_key(k) { keys } else { cons(k, keys) }), map_put(m, k, cons(e, m.get(k))))
    }
}

/// Partitions of `m` for the reversed key list `rk`, returned in first-seen order with entries in trace order.
pub fn xa_air_opt_lv_slp_part_out(rk: Val, m: Val, acc: Val) -> Val {
    if rk.is_none() {
        acc
    } else {
        xa_air_opt_lv_slp_part_out(tail(rk), m, cons(reverse(m.get(head(rk))), acc))
    }
}

/// Lane groups #(g lanes dterm droot trees es c0 early) of the store partitions `ps` of a two-latch trace.
pub fn xa_air_opt_lv_slp_gbuild(ps: Val, cx: Val, ety: Val, lds: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        let eb = xa_air_opt_lv_eb(ety);
        let vf = xa_air_opt_lv_vf(ety);
        let es = head(ps);
        let g = xa_list_len(es);
        let first = xa_air_opt_lv_slp_min(tail(es), head(es));
        let lanes = if ((eb > 0) &&
                (g >= vf) &&
                (g <= al_wrap((8 * vf))) &&
                (al_mod(g, vf) == 0) &&
                (nth(2, first) == ety)) {
            xa_air_opt_lv_slp_lanes(es, first, nth(5, first), g, eb, HashMap::new())
        } else {
            None
        };
        let t0 = (if lanes.is_none() { None } else { xa_air_opt_lv_vt(nth(8, lanes.get(0)), cx, ety, lds, 0) });
        let ts = if t0.is_none() {
            None
        } else {
            xa_air_opt_lv_slp_trees(lanes, 1, g, eb, cx, ety, lds, t0, vec![t0])
        };
        if ts.is_none() {
            None
        } else {
            xa_air_opt_lv_slp_gbuild(tail(ps), cx, ety, lds, cons(vec![g, lanes, nth(3, first), nth(4, first), ts, es, nth(5, first), None], acc))
        }
    }
}

/// SLP plan (xa-air-opt-lv-ms-plan) of a two-latch trace with walk state `ws`.
pub fn xa_air_opt_lv_slp_plan(ws: Val, cx: Val) -> Val {
    let es = xa_air_opt_lv_slp_ents(reverse(ws[4]), cx, None);
    let chk = xa_air_opt_lv_slp_chk(ws[5], ws[1], cx[1], HashMap::new());
    let ety = (if pairp(es) { nth(2, head(es)) } else { "" });
    let ps = if (pairp(es) && al_truthy(&(xa_air_opt_lv_slp_st_chk_p(es, chk, ws[1], cx[1])))) {
        xa_air_opt_lv_slp_part(es, None, HashMap::new())
    } else {
        None
    };
    let gs = if (pairp(ps) && (xa_list_len(ps) <= 4)) {
        xa_air_opt_lv_slp_gbuild(ps, cx, ety, ws[3], None)
    } else {
        None
    };
    xa_air_opt_lv_ms_plan(gs, ety, 0, sym("u"), cx, 0, chk, ws[3])
}

/// Byte offset `idx * sc + off` of renamed element index `idx` (`sc` 1, 4, or 8): returns (opnd . ms).
pub fn xa_air_opt_lv_sv_boff(idx: Val, sc: i64, off: i64, env: Val, pb: Val, ms: Val, fx: Val) -> Val {
    let ri = xa_air_opt_subst_op(xa_air_opt_lv_u_res(idx, pb, 0), env);
    let sh = (if (sc == 8) { xa_air_opt_loop_emit(ms, "lv_sh", "i64", "l.shl", vec![ri, vec![sym("imm-i"), 3]], fx) } else { (if (sc == 4) { xa_air_opt_loop_emit(ms, "lv_s4", "i64", "l.shl", vec![ri, vec![sym("imm-i"), 2]], fx) } else { cons(ri, ms) }) });
    xa_air_opt_loop_emit(tail(sh), "lv_bo", "i64", "l.add", vec![head(sh), vec![sym("imm-i"), off]], fx)
}

/// Rematerializable `f64` constant descriptor `('bc imm-i)` or `('dl imm-data off)` for in-body broadcast, else nil.
// local
fn xa_air_opt_lv_kc_info(op: Val, fx: Val) -> Val {
    let ins = if al_truthy(&(xa_air_opt_licm_var_p(op))) {
        xa_air_opt_loop_def(nth(1, op), fx)
    } else {
        None
    };
    let iop = (if ins.is_none() { "" } else { xa_air_opt_licm_opstr(xa_air_inst_op(ins)) });
    let ia = (if ins.is_none() { None } else { xa_air_inst_args(ins) });
    if ((iop == "l.bitcast") &&
        (xa_list_len(ia) == 2) &&
        pairp(nth(1, ia)) &&
        al_eq(head(nth(1, ia)), sym("imm-i"))) {
        vec![sym("bc"), nth(1, ia)]
    } else if ((iop == "l.load") &&
        (xa_list_len(ia) == 3) &&
        al_truthy(&(xa_air_opt_licm_var_p(nth(1, ia)))) &&
        numberp(xa_air_opt_loop_imm(nth(2, ia)))) {
        let di = xa_air_opt_loop_def(nth(1, nth(1, ia)), fx);
        let da = if ((!di.is_none()) && (xa_air_opt_licm_opstr(xa_air_inst_op(di)) == "h.const")) {
            xa_air_inst_args(di)
        } else {
            None
        };
        if (pairp(da) && tail(da).is_none() && pairp(head(da)) && al_eq(head(head(da)), sym("imm-data"))) {
            vec![sym("dl"), head(da), nth(2, ia)]
        } else {
            None
        }
    } else {
        None
    }
}

/// Emit in-body scalar constant + `v.broadcast` for descriptor `kc` (`('bc imm)` or `('dl data off)`): returns `(op . ms)`.
// local
fn xa_air_opt_lv_sv_kc(kc: Val, vty: Val, ms: Val, fx: Val) -> Val {
    let sc = if al_eq(head(kc), sym("bc")) {
        xa_air_opt_loop_emit(
            ms,
            "lv_kf",
            "f64",
            "l.bitcast",
            vec![vec![sym("imm-type"), "f64"], nth(1, kc)],
            fx
        )
    } else {
        {
            let dc = xa_air_opt_loop_emit(ms, "lv_kd", "val", "h.const", vec![nth(1, kc)], fx);
            xa_air_opt_loop_emit(
                tail(dc),
                "lv_kl",
                "f64",
                "l.load",
                vec![vec![sym("imm-type"), "f64"], head(dc), nth(2, kc)],
                fx
            )
        }
    };
    xa_air_opt_loop_emit(
        tail(sc),
        "lv_kv",
        vty,
        "v.broadcast",
        vec![vec![sym("imm-type"), vty], head(sc)],
        fx
    )
}

/// Vector value of lane operand `a` for the sub-group that starts at its lane.
pub fn xa_air_opt_lv_sv(a: Val, cx: Val, env: Val, bm: Val, lds: Val, vty: Val, ms: Val, d: i64) -> Val {
    let r = xa_air_opt_lv_u_res(a, cx[3], 0);
    let fx = cx[1];
    let key = r.to_string();
    if (d > 20) {
        None
    } else if bm.contains_key(key) {
        cons(bm.get(key), ms)
    } else if bm.contains_key(concat("kc:", key)) {
        xa_air_opt_lv_sv_kc(bm.get(concat("kc:", key)), vty, ms, fx)
    } else if (!al_truthy(&(xa_air_opt_licm_var_p(r)))) {
        None
    } else if ms[2].contains_key(nth(1, r)) {
        cons(ms[2].get(nth(1, r)), ms)
    } else {
        let e = if lds.contains_key(nth(1, r)) {
            {
                let args = xa_air_inst_args(tail(lds.get(nth(1, r))));
                let bo = xa_air_opt_lv_sv_boff(nth(2, args), xa_air_opt_loop_imm(nth(3, args)), xa_air_opt_loop_imm(nth(4, args)), env, cx[3], ms, fx);
                let vb = xa_air_opt_subst_op(xa_air_opt_lv_u_res(nth(1, args), cx[3], 0), env);
                xa_air_opt_loop_emit(
                    tail(bo),
                    "lv_vl",
                    vty,
                    "v.load",
                    vec![vec![sym("imm-type"), vty], vb, head(bo)],
                    fx
                )
            }
        } else {
            xa_air_opt_lv_sv_op(r, cx, env, bm, lds, vty, ms, d)
        };
        if e.is_none() {
            None
        } else {
            cons(head(e), vec![tail(e)[0], tail(e)[1], map_put(tail(e)[2], nth(1, r), head(e))])
        }
    }
}

/// Unary-, binary-, and ternary-op case of xa-air-opt-lv-sv (evaluates `v.fma` arg 2 first so Horner chains need <= 4 YMMs).
pub fn xa_air_opt_lv_sv_op(r: Val, cx: Val, env: Val, bm: Val, lds: Val, vty: Val, ms: Val, d: i64) -> Val {
    let ins = xa_air_opt_loop_def(nth(1, r), cx[1]);
    let args = (if ins.is_none() { None } else { xa_air_inst_args(ins) });
    let vop = if ins.is_none() {
        None
    } else {
        xa_air_opt_lv_map_vop(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), nth(1, vty))
    };
    let un = (vop == "v.sqrt");
    let ternary = (vop == "v.fma");
    let ok = (
        (!vop.is_none()) &&
        (xa_list_len(args) == (if al_truthy(&(un)) { 1 } else { (if al_truthy(&(ternary)) { 3 } else { 2 }) }))
    );
    if (!al_truthy(&(ok))) {
        None
    } else if al_truthy(&(ternary)) {
        let z = xa_air_opt_lv_sv(nth(2, args), cx, env, bm, lds, vty, ms, al_wrap((d + 1)));
        let x = if al_truthy(&(z)) {
            xa_air_opt_lv_sv(nth(0, args), cx, env, bm, lds, vty, tail(z), al_wrap((d + 1)))
        } else {
            None
        };
        let y = if al_truthy(&(x)) {
            xa_air_opt_lv_sv(nth(1, args), cx, env, bm, lds, vty, tail(x), al_wrap((d + 1)))
        } else {
            None
        };
        if y.is_none() {
            None
        } else {
            xa_air_opt_loop_emit(tail(y), "lv_vo", vty, vop, vec![head(x), head(y), head(z)], cx[1])
        }
    } else {
        let cm = if (!al_truthy(&(un))) {
            xa_air_opt_lv_sv_comm_p(nth(0, args), vop, cx, bm, vty)
        } else {
            None
        };
        let rb = if ((!al_truthy(&(un))) && (!al_truthy(&(cm)))) {
            xa_air_opt_lv_sv_rebc(nth(0, args), cx, env, bm, vty, ms)
        } else {
            None
        };
        let x = (if al_truthy(&(cm)) { xa_air_opt_lv_sv(nth(1, args), cx, env, bm, lds, vty, ms, al_wrap((d + 1))) } else { (if (!rb.is_none()) { rb } else { xa_air_opt_lv_sv(nth(0, args), cx, env, bm, lds, vty, ms, al_wrap((d + 1))) }) });
        let y = (if (x.is_none() || al_truthy(&(un))) { x } else { (if al_truthy(&(cm)) { xa_air_opt_lv_sv(nth(0, args), cx, env, bm, lds, vty, tail(x), al_wrap((d + 1))) } else { xa_air_opt_lv_sv(nth(1, args), cx, env, bm, lds, vty, tail(x), al_wrap((d + 1))) }) });
        if y.is_none() {
            None
        } else {
            xa_air_opt_loop_emit(
                tail(y),
                "lv_vo",
                vty,
                vop,
                (if al_truthy(&(un)) { vec![head(x)] } else { vec![head(x), head(y)] }),
                cx[1]
            )
        }
    }
}

/// Pack the three vector inputs of a store-root FMSUB for ordered, fused lane stores.
pub fn xa_air_opt_lv_sv_fmsub(args: Val, cx: Val, env: Val, bm: Val, lds: Val, vty: Val, ms: Val, acc: Val) -> Val {
    if args.is_none() {
        cons(cons(sym("fmsub"), reverse(acc)), ms)
    } else {
        let r = xa_air_opt_lv_sv(head(args), cx, env, bm, lds, vty, ms, 1);
        if r.is_none() {
            None
        } else {
            xa_air_opt_lv_sv_fmsub(tail(args), cx, env, bm, lds, vty, tail(r), cons(head(r), acc))
        }
    }
}

/// True when the body may compute `a vop b` as `b vop a` with the hoisted broadcast of the invariant.
pub fn xa_air_opt_lv_sv_comm_p(a: Val, vop: Val, cx: Val, bm: Val, vty: Val) -> Val {
    let key = (xa_air_opt_lv_u_res(a, cx[3], 0)).to_string();
    if bm.contains_key("cm") {
        if bm.contains_key(key) {
            if ((nth(1, vty) == "f64") || (nth(1, vty) == "f32")) {
                (((vop == "v.add") || (vop == "v.mul")) && bm.contains_key(concat("nn:", key)))
            } else {
                ((vop == "v.add") || ((vop == "v.and") || ((vop == "v.or") || (vop == "v.xor"))))
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Emit vector value directly from a parsed `f32`/`i32`/`i8` value tree `node`, memoizing trace loads by load name in
/// `ms[2]` so multi-store bodies share loads across stores. Returns `(opnd . ms)` or nil.
// local
fn xa_air_opt_lv_sv_tree(node: Val, cx: Val, env: Val, bm: Val, lds: Val, vty: Val, ms: Val, d: i64) -> Val {
    let fx = cx[1];
    if (node.is_none() || (d > 12)) {
        None
    } else if al_truthy(&(xa_air_opt_lv_vt_inv_node_p(node))) {
        let key = xa_air_opt_lv_vt_inv_key(node).to_string();
        if bm.contains_key(key) {
            cons(bm.get(key), ms)
        } else {
            None
        }
    } else if al_eq(head(node), sym("l")) {
        let lnm = nth(8, node);
        if ms[2].contains_key(lnm) {
            cons(ms[2].get(lnm), ms)
        } else if (!lds.contains_key(lnm)) {
            None
        } else {
            let args = xa_air_inst_args(tail(lds.get(lnm)));
            let bo = xa_air_opt_lv_sv_boff(nth(2, args), xa_air_opt_loop_imm(nth(3, args)), xa_air_opt_loop_imm(nth(4, args)), env, cx[3], ms, fx);
            let vb = xa_air_opt_subst_op(xa_air_opt_lv_u_res(nth(1, args), cx[3], 0), env);
            let e = xa_air_opt_loop_emit(
                tail(bo),
                "lv_vl",
                vty,
                "v.load",
                vec![vec![sym("imm-type"), vty], vb, head(bo)],
                fx
            );
            cons(head(e), vec![tail(e)[0], tail(e)[1], map_put(tail(e)[2], lnm, head(e))])
        }
    } else if (al_eq(head(node), sym("f")) || al_eq(head(node), sym("o"))) {
        xa_air_opt_lv_sv_tree_op(node, cx, env, bm, lds, vty, ms, d)
    } else {
        None
    }
}

/// Mutual helper for `'f` and `'o` nodes of `xa-air-opt-lv-sv-tree` (keeps `sv-tree` free of non-tail self-recursion).
// local
fn xa_air_opt_lv_sv_tree_op(node: Val, cx: Val, env: Val, bm: Val, lds: Val, vty: Val, ms: Val, d: i64) -> Val {
    let fx = cx[1];
    if al_eq(head(node), sym("f")) {
        let rx = xa_air_opt_lv_sv_tree(nth(2, node), cx, env, bm, lds, vty, ms, al_wrap((d + 1)));
        let ry = if al_truthy(&(rx)) {
            xa_air_opt_lv_sv_tree(nth(3, node), cx, env, bm, lds, vty, tail(rx), al_wrap((d + 1)))
        } else {
            None
        };
        let rz = if al_truthy(&(ry)) {
            xa_air_opt_lv_sv_tree(nth(4, node), cx, env, bm, lds, vty, tail(ry), al_wrap((d + 1)))
        } else {
            None
        };
        if al_truthy(&(rz)) {
            xa_air_opt_loop_emit(tail(rz), "lv_vo", vty, nth(1, node), vec![head(rx), head(ry), head(rz)], fx)
        } else {
            None
        }
    } else {
        let vop = nth(1, node);
        let nx = nth(2, node);
        let ny = nth(3, node);
        let xkey = if al_truthy(&(xa_air_opt_lv_vt_inv_node_p(nx))) {
            xa_air_opt_lv_vt_inv_key(nx).to_string()
        } else {
            ""
        };
        let cm = if al_truthy(&(xa_air_opt_lv_vt_inv_node_p(nx))) {
            if bm.contains_key("cm") {
                if bm.contains_key(xkey) {
                    if (nth(1, vty) == "f32") {
                        (((vop == "v.add") || (vop == "v.mul")) && bm.contains_key(concat("nn:", xkey)))
                    } else {
                        ((vop == "v.add") || ((vop == "v.and") || ((vop == "v.or") || (vop == "v.xor"))))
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
        let r0 = xa_air_opt_lv_sv_tree((if al_truthy(&(cm)) { ny } else { nx }), cx, env, bm, lds, vty, ms, al_wrap((d + 1)));
        let r1 = if al_truthy(&(r0)) {
            xa_air_opt_lv_sv_tree((if al_truthy(&(cm)) { nx } else { ny }), cx, env, bm, lds, vty, tail(r0), al_wrap((d + 1)))
        } else {
            None
        };
        if al_truthy(&(r1)) {
            xa_air_opt_loop_emit(tail(r1), "lv_vo", vty, vop, vec![head(r0), head(r1)], fx)
        } else {
            None
        }
    }
}

/// In-body `v.broadcast` of an invariant first operand `a` that is a header parameter or an outside value.
pub fn xa_air_opt_lv_sv_rebc(a: Val, cx: Val, env: Val, bm: Val, vty: Val, ms: Val) -> Val {
    let fx = cx[1];
    let r = xa_air_opt_lv_u_res(a, cx[3], 0);
    let nm = (if al_truthy(&(xa_air_opt_licm_var_p(r))) { nth(1, r) } else { "" });
    let site = if al_truthy(&(xa_air_opt_licm_var_p(r))) {
        xa_air_opt_licm_site(nm, fx[2], fx[0])
    } else {
        None
    };
    let inv_ok = (
        pairp(site) &&
        (
            bm.contains_key(r.to_string()) &&
            ((!(cx[0][1].contains_key(nth(0, site)))) || cx[6].contains_key(nm))
        )
    );
    if al_truthy(&(inv_ok)) {
        xa_air_opt_loop_emit(
            ms,
            "lv_vr",
            vty,
            "v.broadcast",
            vec![vec![sym("imm-type"), vty], xa_air_opt_subst_op(r, env)],
            fx
        )
    } else {
        None
    }
}

/// Trace items kept by an SLP body from the item list `items` in trace order.
pub fn xa_air_opt_lv_slp_keep(items: Val, dropped: Val, acc: Val) -> Val {
    if items.is_none() {
        acc
    } else {
        let it = head(items);
        let ins = tail(it);
        let ds = xa_air_inst_dsts(ins);
        let iop = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
        let fconst = (
            pairp(ds) &&
            (
                ((nth(1, head(ds)) == "f64") || (nth(1, head(ds)) == "f32")) &&
                ((iop == "l.bitcast") || (iop == "l.load"))
            )
        );
        let ok = (
            al_eq(head(it), sym("emit")) &&
            (
                (!al_truthy(&(fconst))) &&
                (!(al_truthy(&(xa_air_opt_lv_uses_any_p(xa_air_inst_args(ins), dropped)))))
            )
        );
        if al_truthy(&(ok)) {
            xa_air_opt_lv_slp_keep(tail(items), dropped, cons(ins, acc))
        } else {
            xa_air_opt_lv_slp_keep(tail(items), xa_air_opt_lv_put_ds(ds, dropped), acc)
        }
    }
}

/// True when an operand list names a variable of the map `m`.
pub fn xa_air_opt_lv_uses_any_p(args: Val, m: Val) -> Val {
    if args.is_none() {
        None
    } else if (al_truthy(&(xa_air_opt_licm_var_p(head(args)))) && m.contains_key(nth(1, head(args)))) {
        true
    } else {
        xa_air_opt_lv_uses_any_p(tail(args), m)
    }
}

/// The map `m` with every destination name of `ds` added.
pub fn xa_air_opt_lv_put_ds(ds: Val, m: Val) -> Val {
    if ds.is_none() {
        m
    } else {
        xa_air_opt_lv_put_ds(tail(ds), map_put(m, nth(0, head(ds)), true))
    }
}

/// Materialize and guard one invariant payload of `invs` (`'if32`, `'if32-nz`, `'ii32`, `'ii8`, `'ii8w`, or plain
/// operand): returns `(list scalar-op conds ms nn-p)` or nil.
// local
fn xa_air_opt_lv_slp_inv_one(inv: Val, cx: Val, ms: Val, conds: Val) -> Val {
    let fx = cx[1];
    let tag = (if pairp(inv) { head(inv) } else { None });
    if al_eq(tag, sym("if32-nz")) {
        let f0 = xa_air_opt_loop_emit(
            ms,
            "lv_nz",
            "f64",
            "l.bitcast",
            vec![vec![sym("imm-type"), "f64"], vec![sym("imm-i"), -9223372036854775808]],
            fx
        );
        let s32 = xa_air_opt_loop_emit(tail(f0), "lv_nf", "f32", "l.cvt.f32.f64", vec![head(f0)], fx);
        vec![head(s32), conds, tail(s32), true]
    } else if al_eq(tag, sym("if32")) {
        let ri = xa_air_opt_lv_ev(nth(1, inv), cx, None, ms, None, 0);
        if (ri.is_none() || al_truthy(&(nth(3, ri)))) {
            None
        } else {
            let s32 = xa_air_opt_loop_emit(nth(1, ri), "lv_sf", "f32", "l.cvt.f32.f64", vec![nth(0, ri)], fx);
            let sb = xa_air_opt_loop_emit(tail(s32), "lv_sb", "f64", "l.cvt.f64.f32", vec![head(s32)], fx);
            let ceq = xa_air_opt_loop_emit(
                tail(sb),
                "lv_se",
                "b1",
                "l.fcmp",
                vec![vec![sym("imm-sym"), "oeq"], head(sb), nth(0, ri)],
                fx
            );
            vec![head(s32), cons(head(ceq), conds), tail(ceq), true]
        }
    } else if (al_eq(tag, sym("ii32")) || al_eq(tag, sym("ii8")) || al_eq(tag, sym("ii8w"))) {
        let ri = xa_air_opt_lv_ev(nth(1, inv), cx, None, ms, None, 0);
        if (ri.is_none() || al_truthy(&(nth(3, ri)))) {
            None
        } else {
            let tp = nth(2, inv);
            let tl = if al_truthy(&(tp)) {
                xa_air_opt_loop_emit(
                    nth(1, ri),
                    "lv_tl",
                    "i64",
                    "l.and",
                    vec![nth(0, ri), vec![sym("imm-i"), 7]],
                    fx
                )
            } else {
                None
            };
            let ct = if al_truthy(&(tp)) {
                xa_air_opt_loop_emit(tail(tl), "lv_tf", "b1", "l.eq", vec![head(tl), vec![sym("imm-i"), 0]], fx)
            } else {
                None
            };
            let su = if al_truthy(&(tp)) {
                xa_air_opt_loop_emit(tail(ct), "lv_su", "i64", "l.sar", vec![nth(0, ri), vec![sym("imm-i"), 3]], fx)
            } else {
                cons(nth(0, ri), nth(1, ri))
            };
            let cs0 = (if al_truthy(&(tp)) { cons(head(ct), conds) } else { conds });
            if al_eq(tag, sym("ii8w")) {
                vec![head(su), cs0, tail(su), None]
            } else if al_eq(tag, sym("ii8")) {
                let cu = xa_air_opt_loop_emit(tail(su), "lv_s8", "b1", "l.ult", vec![head(su), vec![sym("imm-i"), 256]], fx);
                vec![head(su), cons(head(cu), cs0), tail(cu), None]
            } else {
                let c1 = xa_air_opt_loop_emit(
                    tail(su),
                    "lv_s1",
                    "b1",
                    "l.ge",
                    vec![head(su), vec![sym("imm-i"), -2147483648]],
                    fx
                );
                let c2 = xa_air_opt_loop_emit(
                    tail(c1),
                    "lv_s2",
                    "b1",
                    "l.le",
                    vec![head(su), vec![sym("imm-i"), 2147483647]],
                    fx
                );
                vec![head(su), cons(head(c2), cons(head(c1), cs0)), tail(c2), None]
            }
        }
    } else {
        let ri = xa_air_opt_lv_ev(inv, cx, None, ms, None, 0);
        if (ri.is_none() || al_truthy(&(nth(3, ri)))) {
            None
        } else {
            vec![nth(0, ri), conds, nth(1, ri), None]
        }
    }
}

/// Materialize and guard all invariant leaves `invs` once in D2: returns `(list conds ms scmap bm)` or nil.
// local
fn xa_air_opt_lv_slp_inv_prep(invs: Val, cx: Val, ms: Val, conds: Val, scmap: Val, bm: Val) -> Val {
    if invs.is_none() {
        vec![conds, ms, scmap, bm]
    } else if scmap.contains_key(head(invs).to_string()) {
        xa_air_opt_lv_slp_inv_prep(tail(invs), cx, ms, conds, scmap, bm)
    } else {
        let r = xa_air_opt_lv_slp_inv_one(head(invs), cx, ms, conds);
        if r.is_none() {
            None
        } else {
            let k = head(invs).to_string();
            let bm1 = (if al_truthy(&(nth(3, r))) { map_put(bm, concat("nn:", k), true) } else { bm });
            xa_air_opt_lv_slp_inv_prep(tail(invs), cx, nth(2, r), nth(1, r), map_put(scmap, k, nth(0, r)), bm1)
        }
    }
}

/// Broadcast each pre-materialized invariant of `invs` (looked up in `scmap`) at vector type `vty`: returns `(ms . bm)`.
/// Under `ibc` (high-degree `f64` polynomials with > 6 invariants when `cm` is off), rematerializable constants go in-body.
// local
fn xa_air_opt_lv_slp_bcast(invs: Val, scmap: Val, vty: Val, ms: Val, bm: Val, fx: Val) -> Val {
    if invs.is_none() {
        cons(ms, bm)
    } else if (bm.contains_key(head(invs).to_string()) ||
        bm.contains_key(concat("kc:", head(invs).to_string()))) {
        xa_air_opt_lv_slp_bcast(tail(invs), scmap, vty, ms, bm, fx)
    } else {
        let k = head(invs).to_string();
        let kc = if (bm.contains_key("ibc") && (nth(1, vty) == "f64")) {
            xa_air_opt_lv_kc_info(head(invs), fx)
        } else {
            None
        };
        if (!kc.is_none()) {
            xa_air_opt_lv_slp_bcast(tail(invs), scmap, vty, ms, map_put(bm, concat("kc:", k), kc), fx)
        } else {
            let vb = xa_air_opt_loop_emit(
                ms,
                "lv_vs",
                vty,
                "v.broadcast",
                vec![vec![sym("imm-type"), vty], scmap.get(k)],
                fx
            );
            xa_air_opt_lv_slp_bcast(tail(invs), scmap, vty, tail(vb), map_put(map_put(bm, k, head(vb)), concat("bc:", nth(1, head(vb))), true), fx)
        }
    }
}

/// Evaluate one byte offset `idx * sc + off` at entry IV `x0`: returns `(list opnd ms flags)` or nil.
// local
fn xa_air_opt_lv_noov_off(idx: Val, sc: i64, off: i64, cx: Val, x0: Val, ms: Val, flags: Val) -> Val {
    let ri = xa_air_opt_lv_ev(idx, cx, x0, ms, flags, 0);
    if ri.is_none() {
        None
    } else {
        let fx = cx[1];
        let sh = (if (sc == 8) { xa_air_opt_loop_emit(
            nth(1, ri),
            "lv_ns",
            "i64",
            "l.shl",
            vec![nth(0, ri), vec![sym("imm-i"), 3]],
            fx
        ) } else { (if (sc == 4) { xa_air_opt_loop_emit(
            nth(1, ri),
            "lv_ns",
            "i64",
            "l.shl",
            vec![nth(0, ri), vec![sym("imm-i"), 2]],
            fx
        ) } else { cons(nth(0, ri), nth(1, ri)) }) });
        let ad = xa_air_opt_loop_emit(tail(sh), "lv_no", "i64", "l.add", vec![head(sh), vec![sym("imm-i"), off]], fx);
        vec![head(ad), tail(ad), nth(2, ri)]
    }
}

/// Emit one same-vector non-overlap guard `('noov d-idx d-sc d-off l-idx l-sc l-off wbytes lbef)` at `x0`: `(conds . ms)` or nil.
// local
fn xa_air_opt_lv_noov_chk(rec: Val, cx: Val, x0: Val, ms: Val, conds: Val) -> Val {
    let fx = cx[1];
    let rd = xa_air_opt_lv_noov_off(nth(1, rec), nth(2, rec), nth(3, rec), cx, x0, ms, None);
    let rl = if rd.is_none() {
        None
    } else {
        xa_air_opt_lv_noov_off(nth(4, rec), nth(5, rec), nth(6, rec), cx, x0, nth(1, rd), nth(2, rd))
    };
    if rl.is_none() {
        None
    } else {
        let nf = xa_air_opt_lv_u_noflags(nth(2, rl), nth(1, rl), fx, conds);
        let df = xa_air_opt_loop_emit(tail(nf), "lv_nd", "i64", "l.sub", vec![nth(0, rd), nth(0, rl)], fx);
        let wb = nth(7, rec);
        let ok = if al_truthy(&(nth(8, rec))) {
            {
                let dm = xa_air_opt_loop_emit(tail(df), "lv_nm", "i64", "l.sub", vec![head(df), vec![sym("imm-i"), 1]], fx);
                xa_air_opt_loop_emit(
                    tail(dm),
                    "lv_nk",
                    "b1",
                    "l.uge",
                    vec![head(dm), vec![sym("imm-i"), al_wrap((wb - 1))]],
                    fx
                )
            }
        } else {
            xa_air_opt_loop_emit(tail(df), "lv_nk", "b1", "l.uge", vec![head(df), vec![sym("imm-i"), wb]], fx)
        };
        cons(cons(head(ok), head(nf)), tail(ok))
    }
}

/// SLP dispatch extras after the hoisted checks: vector disjointness / `'noov` offset guards for `pairs`, guarded
/// materialization + optional `v.broadcast` (`vty` non-nil) per invariant leaf of `invs`, and NaN tests for `nn`.
pub fn xa_air_opt_lv_slp_pre(pairs: Val, invs: Val, nn: Val, cx: Val, vty: Val, x0: Val, ms: Val, conds: Val, bm: Val) -> Val {
    let fx = cx[1];
    if (pairp(pairs) && pairp(head(pairs)) && al_eq(head(head(pairs)), sym("noov"))) {
        let nv = xa_air_opt_lv_noov_chk(head(pairs), cx, x0, ms, conds);
        if nv.is_none() {
            None
        } else {
            xa_air_opt_lv_slp_pre(tail(pairs), invs, nn, cx, vty, x0, tail(nv), head(nv), bm)
        }
    } else if pairp(pairs) {
        let rd = xa_air_opt_lv_ev(head(head(pairs)), cx, None, ms, None, 0);
        let rs = if (rd.is_none() || al_truthy(&(nth(3, rd)))) {
            None
        } else {
            xa_air_opt_lv_ev(tail(head(pairs)), cx, None, nth(1, rd), None, 0)
        };
        let db = if (rs.is_none() || al_truthy(&(nth(3, rs)))) {
            None
        } else {
            xa_air_opt_loop_emit(nth(1, rs), "lv_db", "i64", "l.val.bits", vec![nth(0, rd)], fx)
        };
        let sb = if db.is_none() {
            None
        } else {
            xa_air_opt_loop_emit(tail(db), "lv_sb", "i64", "l.val.bits", vec![nth(0, rs)], fx)
        };
        let ne = if sb.is_none() {
            None
        } else {
            xa_air_opt_loop_emit(tail(sb), "lv_dj", "b1", "l.ne", vec![head(db), head(sb)], fx)
        };
        if ne.is_none() {
            None
        } else {
            xa_air_opt_lv_slp_pre(tail(pairs), invs, nn, cx, vty, x0, tail(ne), cons(head(ne), conds), bm)
        }
    } else {
        let ip = xa_air_opt_lv_slp_inv_prep(invs, cx, ms, conds, HashMap::new(), bm);
        if ip.is_none() {
            None
        } else {
            let bc = if vty.is_none() {
                cons(nth(1, ip), nth(3, ip))
            } else {
                xa_air_opt_lv_slp_bcast(invs, nth(2, ip), vty, nth(1, ip), nth(3, ip), fx)
            };
            let sn = xa_air_opt_lv_slp_nn(nn, invs, cx, head(bc), nth(0, ip), tail(bc));
            vec![nth(0, sn), nth(1, sn), nth(2, sn), nth(2, ip)]
        }
    }
}

/// Sub-group vector values (sub-group index k from 0, w = the lane count of `vty`) of every lane group of the plan.
pub fn xa_air_opt_lv_slp_groups(plan: Val, k: i64, cx: Val, env: Val, bm: Val, lds: Val, vty: Val, ms: Val, acc: Val) -> Val {
    let r = xa_air_opt_lv_slp_gk(plan[2], k, cx, env, bm, lds, vty, vec![ms[0], ms[1], HashMap::new()], acc, None);
    if r.is_none() {
        None
    } else if al_truthy(&(nth(2, r))) {
        xa_air_opt_lv_slp_groups(plan, al_wrap((k + 1)), cx, env, bm, lds, vty, nth(0, r), nth(1, r))
    } else {
        xa_air_opt_lv_slp_stores(reverse(nth(1, r)), cx, env, vty, nth(0, r))
    }
}

/// Sub-group k of each lane group of `gs`: its vector value (xa-air-opt-lv-sv for 8-byte lanes, xa-air-opt-lv-sv-tree
/// for sub-64-bit lanes), stored at once for an early group or queued in `acc`. Returns (list ms acc any) or nil.
pub fn xa_air_opt_lv_slp_gk(gs: Val, k: i64, cx: Val, env: Val, bm: Val, lds: Val, vty: Val, ms: Val, acc: Val, any: Val) -> Val {
    let w = nth(2, vty);
    let ety = nth(1, vty);
    if gs.is_none() {
        vec![ms, acc, any]
    } else if (al_wrap((k * w)) >= head(gs)[0]) {
        xa_air_opt_lv_slp_gk(tail(gs), k, cx, env, bm, lds, vty, ms, acc, any)
    } else {
        let e = head(gs)[1].get(al_wrap((k * w)));
        let a = xa_air_opt_lv_u_res(nth(8, e), cx[3], 0);
        let fx = cx[1];
        let v = (if ((ety == "f32") || (ety == "i32") || (ety == "i8")) { xa_air_opt_lv_sv_tree(xa_air_opt_lv_vt(a, cx, ety, lds, 0), cx, env, bm, lds, vty, ms, 0) } else { (if (xa_air_opt_loop_def_op(a, fx) == "l.fmsub") { xa_air_opt_lv_sv_fmsub(xa_air_opt_loop_def_args(a, fx), cx, env, bm, lds, vty, ms, None) } else { xa_air_opt_lv_sv(a, cx, env, bm, lds, vty, ms, 0) }) });
        if v.is_none() {
            None
        } else if al_truthy(&(head(gs)[7])) {
            xa_air_opt_lv_slp_gk(tail(gs), k, cx, env, bm, lds, vty, xa_air_opt_lv_slp_stores(vec![cons(e, head(v))], cx, env, vty, tail(v)), acc, true)
        } else {
            xa_air_opt_lv_slp_gk(tail(gs), k, cx, env, bm, lds, vty, tail(v), cons(cons(e, head(v)), acc), true)
        }
    }
}

/// Emits the `v.store` of each (store-entry . vector) pair at its first lane's byte offset: returns ms.
pub fn xa_air_opt_lv_slp_stores(evs: Val, cx: Val, env: Val, vty: Val, ms: Val) -> Val {
    if evs.is_none() {
        ms
    } else {
        let e = head(head(evs));
        let args = xa_air_inst_args(nth(1, e));
        let bo = xa_air_opt_lv_sv_boff(nth(2, args), nth(6, e), nth(7, e), env, cx[3], ms, cx[1]);
        let db = xa_air_opt_subst_op(xa_air_opt_lv_u_res(nth(1, args), cx[3], 0), env);
        let v = tail(head(evs));
        let m1 = tail(bo);
        let m2 = if al_eq(head(v), sym("fmsub")) {
            xa_air_opt_lv_fmsub_stores(tail(v), db, head(bo), vty, 0, m1, cx[1])
        } else {
            {
                let si = xa_air_mk_inst(None, "v.store", vec![vec![sym("imm-type"), vty], db, head(bo), v], None, None, None);
                vec![cons(si, m1[0]), m1[1], m1[2]]
            }
        };
        xa_air_opt_lv_slp_stores(tail(evs), cx, env, vty, m2)
    }
}

/// Constant addend (y . c) of a trace instruction `(l.add y (i c))`, `(l.add (i c) y)` or `(l.sub y (i c))` with an
/// `i64` result and |c| < 2^20, or nil.
pub fn xa_air_opt_lv_u_addk(ins: Val) -> Val {
    let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    let args = xa_air_inst_args(ins);
    let ds = xa_air_inst_dsts(ins);
    let c1 = (if (xa_list_len(args) == 2) { xa_air_opt_loop_imm(nth(1, args)) } else { None });
    let c0 = (if (xa_list_len(args) == 2) { xa_air_opt_loop_imm(nth(0, args)) } else { None });
    let r = (if (!(pairp(ds) && tail(ds).is_none() && (nth(1, head(ds)) == "i64"))) { None } else { (if ((op == "l.add") && numberp(c1) && al_truthy(&(xa_air_opt_licm_var_p(nth(0, args))))) { cons(nth(0, args), c1) } else { (if ((op == "l.add") && numberp(c0) && al_truthy(&(xa_air_opt_licm_var_p(nth(1, args))))) { cons(nth(1, args), c0) } else { (if ((op == "l.sub") && numberp(c1) && al_truthy(&(xa_air_opt_licm_var_p(nth(0, args))))) { cons(nth(0, args), al_wrap((0 - c1))) } else { None }) }) }) });
    if (pairp(r) && (tail(r) < 1048576) && (tail(r) > -1048576)) {
        r
    } else {
        None
    }
}

/// Index operand `idx` and displacement `off` of an access with scale `sc` after folding the constant addends.
pub fn xa_air_opt_lv_u_fold_idx(idx: Val, sc: i64, off: i64, adds: Val, d: i64) -> Val {
    let a = if (al_truthy(&(xa_air_opt_licm_var_p(idx))) && (d < 4)) {
        adds.get(nth(1, idx))
    } else {
        None
    };
    if (pairp(a) &&
        (al_wrap((off + al_wrap((sc * tail(a))))) < 1073741824) &&
        (al_wrap((off + al_wrap((sc * tail(a))))) > -1073741824)) {
        xa_air_opt_lv_u_fold_idx(head(a), sc, al_wrap((off + al_wrap((sc * tail(a))))), adds, al_wrap((d + 1)))
    } else {
        cons(idx, off)
    }
}

/// Instructions of the reversed trace item list `items` in trace order, every `l.loadx`/`l.storex` index's constant
/// addends folded into its displacement (xa-air-opt-lv-u-fold-idx).
pub fn xa_air_opt_lv_u_items(items: Val, acc: Val) -> Val {
    xa_air_opt_lv_u_fold(reverse(items), HashMap::new(), None)
}

/// Forward fold loop of xa-air-opt-lv-u-items over trace items `its` in order: returns the instruction list.
pub fn xa_air_opt_lv_u_fold(its: Val, adds: Val, acc: Val) -> Val {
    if its.is_none() {
        reverse(acc)
    } else {
        let ins = tail(head(its));
        let args = xa_air_inst_args(ins);
        let ak = xa_air_opt_lv_u_addk(ins);
        let sc = (if (xa_list_len(args) >= 5) { xa_air_opt_loop_imm(nth(3, args)) } else { None });
        let off = (if (xa_list_len(args) >= 5) { xa_air_opt_loop_imm(nth(4, args)) } else { None });
        let mem = (
            (al_eq(head(head(its)), sym("ld")) || al_eq(head(head(its)), sym("st"))) &&
            (numberp(sc) && numberp(off))
        );
        let fo = if al_truthy(&(mem)) {
            xa_air_opt_lv_u_fold_idx(nth(2, args), sc, off, adds, 0)
        } else {
            None
        };
        let ni = if (al_truthy(&(mem)) && (!(tail(fo) == off))) {
            xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                xa_air_inst_op(ins),
                xa_air_opt_lv_set_nth(
                    xa_air_opt_lv_set_nth(args, 2, head(fo), 0, None),
                    4,
                    vec![sym("imm-i"), tail(fo)],
                    0,
                    None
                ),
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            )
        } else {
            ins
        };
        xa_air_opt_lv_u_fold(tail(its), (if ak.is_none() { adds } else { map_put(adds, nth(0, head(xa_air_inst_dsts(ins))), ak) }), cons(ni, acc))
    }
}

/// Vector-loop body block.
pub fn xa_air_opt_lv_u_body(vb_nm: Val, vh: Val, wc: Val, plan: Val, cx: Val, bm: Val, iv: Val, w: i64) -> Val {
    let fx = cx[1];
    let ms = if plan.is_none() {
        None
    } else {
        xa_air_opt_lv_slp_groups(plan, 0, cx, wc[0], bm, wc[3], vec![sym("vec"), plan[0], w], vec![xa_air_opt_lv_slp_keep(reverse(wc[2]), HashMap::new(), None), wc[6], HashMap::new()], None)
    };
    let sv = ((!ms.is_none()) && (al_eq(plan[5], sym("s")) || al_eq(plan[5], sym("s2"))));
    let in_ = (if al_truthy(&(sv)) { xa_air_opt_lv_step_iv(nth(4, vh), iv, plan[1], ms, fx) } else { None });
    let ms2 = (if al_truthy(&(sv)) { tail(in_) } else { ms });
    let args = if al_truthy(&(sv)) {
        xa_air_opt_lv_set_nth(nth(2, vh), iv[0], head(in_), 0, None)
    } else {
        wc[9]
    };
    let term = xa_air_opt_loop_jump(vec![sym("blk-ref"), nth(1, vh), args]);
    if plan.is_none() {
        cons(
            xa_air_mk_blk(-1, vb_nm, None, xa_air_list_to_vec(xa_air_opt_lv_u_items(wc[2], None)), term, None),
            wc[6]
        )
    } else if ms2.is_none() {
        None
    } else {
        cons(
            xa_air_mk_blk(
                -1,
                vb_nm,
                None,
                xa_air_list_to_vec(xa_air_opt_lv_u_sink(reverse(ms2[0]), args)),
                term,
                None
            ),
            ms2[1]
        )
    }
}

/// SLP body instructions `insts` (in order) with every pure integer instruction whose results only the latch jump.
pub fn xa_air_opt_lv_u_sink(insts: Val, jargs: Val) -> Val {
    let lat = xa_air_opt_lv_u_sink_scan(reverse(insts), xa_air_opt_lv_u_sink_names(jargs, HashMap::new()), HashMap::new(), HashMap::new());
    if (lat.len() == 0) {
        insts
    } else {
        append(
            xa_air_opt_lv_u_sink_pick(insts, lat, None, None),
            xa_air_opt_lv_u_sink_pick(insts, lat, true, None)
        )
    }
}

/// The map `m` with the variable names among operands `as` added.
pub fn xa_air_opt_lv_u_sink_names(as_: Val, m: Val) -> Val {
    if as_.is_none() {
        m
    } else if al_truthy(&(xa_air_opt_licm_var_p(head(as_)))) {
        xa_air_opt_lv_u_sink_names(tail(as_), map_put(m, nth(1, head(as_)), true))
    } else {
        xa_air_opt_lv_u_sink_names(tail(as_), m)
    }
}

/// Backward scan of xa-air-opt-lv-u-sink over the reversed instructions `rv`: `luse` holds the names the latch jump or
/// a latch-only instruction reads, `nuse` the names any other instruction reads.
pub fn xa_air_opt_lv_u_sink_scan(rv: Val, luse: Val, nuse: Val, lat: Val) -> Val {
    if rv.is_none() {
        lat
    } else {
        let ins = head(rv);
        let ds = xa_air_inst_dsts(ins);
        let nm = (if pairp(ds) { nth(0, head(ds)) } else { None });
        let ok = if stringp(nm) {
            if tail(ds).is_none() {
                if luse.contains_key(nm) {
                    if (!nuse.contains_key(nm)) {
                        xa_air_opt_lv_u_sink_op_p(xa_air_opt_licm_opstr(xa_air_inst_op(ins)))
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
        if al_truthy(&(ok)) {
            xa_air_opt_lv_u_sink_scan(tail(rv), xa_air_opt_lv_u_sink_names(xa_air_inst_args(ins), luse), nuse, map_put(lat, nm, true))
        } else {
            xa_air_opt_lv_u_sink_scan(tail(rv), luse, xa_air_opt_lv_u_sink_names(xa_air_inst_args(ins), nuse), lat)
        }
    }
}

/// True for the pure, trap-free integer ops an SLP body may move toward its latch.
pub fn xa_air_opt_lv_u_sink_op_p(op: Val) -> Val {
    (
        (op == "l.add") ||
        (
            (op == "l.sub") ||
            (
                (op == "l.shl") ||
                (
                    (op == "l.sar") ||
                    (
                        (op == "l.and") ||
                        ((op == "l.or") || ((op == "l.xor") || ((op == "l.fix.word") || (op == "l.val.bits"))))
                    )
                )
            )
        )
    )
}

/// Instructions of `insts` in order whose first destination is (`moved` true) or is not (`moved` nil) in `lat`.
pub fn xa_air_opt_lv_u_sink_pick(insts: Val, lat: Val, moved: Val, acc: Val) -> Val {
    if insts.is_none() {
        reverse(acc)
    } else {
        let ds = xa_air_inst_dsts(head(insts));
        let in_p = (pairp(ds) && lat.contains_key(nth(0, head(ds))));
        xa_air_opt_lv_u_sink_pick(tail(insts), lat, moved, if al_eq((if al_truthy(&(in_p)) { true } else { None }), moved) {
            cons(head(insts), acc)
        } else {
            acc
        })
    }
}

/// First dispatch stage of a trace or SLP rewrite.
pub fn xa_air_opt_lv_u_d1(iv: Val, dk: Val, cx: Val, fx: Val, m: i64) -> Val {
    let b0 = xa_air_opt_loop_b0(iv, dk, xa_air_opt_loop_ms(dk[3]), fx);
    let rl = xa_air_opt_lv_ev(iv[4], cx, None, tail(b0), None, 0);
    let xl = if (rl.is_none() || al_truthy(&(nth(3, rl)))) {
        None
    } else {
        xa_air_opt_loop_emit2(
            nth(1, rl),
            "lv_xl",
            "i64",
            "lv_xo",
            "b1",
            "l.sub.ovf",
            vec![nth(0, rl), vec![sym("imm-i"), iv[12]]],
            fx
        )
    };
    let xm = if xl.is_none() {
        None
    } else {
        xa_air_opt_loop_emit2(
            nth(2, xl),
            "lv_xm",
            "i64",
            "lv_xo",
            "b1",
            "l.sub.ovf",
            vec![nth(0, xl), vec![sym("imm-i"), al_wrap((al_wrap((m - 1)) * iv[12]))]],
            fx
        )
    };
    if xm.is_none() {
        None
    } else {
        let nf = xa_air_opt_lv_u_noflags(vec![nth(1, xl), nth(1, xm)], nth(2, xm), fx, None);
        let c1 = xa_air_opt_loop_emit(tail(nf), "lv_x1", "b1", "l.le", vec![head(b0), nth(0, xm)], fx);
        let a1 = xa_air_opt_loop_all(vec![head(head(nf)), head(c1)], tail(c1), fx);
        vec![head(b0), nth(0, xl), head(a1), tail(a1), nth(0, xm)]
    }
}

/// Adds (name . entry-operand) for the vector operand of trace access `ins` to `acc` (deduplicated) when it resolves.
pub fn xa_air_opt_lv_u_route(ins: Val, cx: Val, hps: Val, dps: Val, acc: Val) -> Val {
    let fx = cx[1];
    let v = xa_air_opt_lv_u_res(nth(1, xa_air_inst_args(ins)), cx[3], 0);
    let nm = (if al_truthy(&(xa_air_opt_licm_var_p(v))) { nth(1, v) } else { "" });
    let site = if al_truthy(&(xa_air_opt_licm_var_p(v))) {
        xa_air_opt_licm_site(nm, fx[2], fx[0])
    } else {
        None
    };
    let j = xa_air_opt_loop_param_idx(hps, nm, 0);
    let op = (if (site.is_none() || acc.contains_key(nm) || (!(xa_air_opt_licm_type_of(nm, fx[2]) == "val"))) { None } else { (if (!(cx[0][1].contains_key(nth(0, site)))) { v } else { (if ((j >= 0) && cx[6].contains_key(nm)) { nth(j, dps) } else { None }) }) });
    if op.is_none() {
        acc
    } else {
        map_put(acc, nm, op)
    }
}

/// Map name -> entry operand of the outside or hot-invariant `val` vectors the trace's loads (keys `ks` of `lds`) and
/// stores (`sts`) address (for xa-air-opt-lv-u-rsel).
pub fn xa_air_opt_lv_u_routes(ks: Val, lds: Val, sts: Val, cx: Val, hps: Val, dps: Val, acc: Val) -> Val {
    if pairp(ks) {
        xa_air_opt_lv_u_routes(tail(ks), lds, sts, cx, hps, dps, xa_air_opt_lv_u_route(tail(lds.get(head(ks))), cx, hps, dps, acc))
    } else if pairp(sts) {
        xa_air_opt_lv_u_routes(None, lds, tail(sts), cx, hps, dps, xa_air_opt_lv_u_route(tail(head(sts)), cx, hps, dps, acc))
    } else {
        acc
    }
}

/// Rebinds every routed vector (names `ns` of map `rm`) in the dispatch block as `(l.select c v v)`.
pub fn xa_air_opt_lv_u_rsel(ns: Val, rm: Val, c: Val, hps: Val, ms: Val, fx: Val, env: Val, args: Val) -> Val {
    if ns.is_none() {
        vec![env, args, ms]
    } else {
        let e = xa_air_opt_loop_emit(
            ms,
            "lv_rb",
            "val",
            "l.select",
            vec![c, rm.get(head(ns)), rm.get(head(ns))],
            fx
        );
        let j = xa_air_opt_loop_param_idx(hps, head(ns), 0);
        xa_air_opt_lv_u_rsel(tail(ns), rm, c, hps, tail(e), fx, (if (j >= 0) { env } else { map_put(env, head(ns), head(e)) }), (if (j >= 0) { xa_air_opt_lv_set_nth(args, j, head(e), 0, None) } else { args }))
    }
}

/// Environment `env` extended with the entries `ks` of map `m`.
pub fn xa_air_opt_lv_u_env_plus_(ks: Val, m: Val, env: Val) -> Val {
    if ks.is_none() {
        env
    } else {
        xa_air_opt_lv_u_env_plus_(tail(ks), m, map_put(env, head(ks), m.get(head(ks))))
    }
}

/// Shared dispatch prefix of a trace or SLP rewrite: stage D1 (xa-air-opt-lv-u-d1, at least `m` vector iterations) and
/// the trace checks hoisted into D2 over IV bits [X0, XL + span]. Returns (list d1 hb), hb = (conds . ms), or nil.
pub fn xa_air_opt_lv_u_pfx(fx: Val, iv: Val, dk: Val, cx: Val, wa: Val, slp_p: Val, m: i64) -> Val {
    let d1 = xa_air_opt_lv_u_d1(iv, dk, cx, fx, m);
    let ms1 = (if d1.is_none() { None } else { nth(3, d1) });
    let xs = (if d1.is_none() { None } else { (if (iv[13] == 0) { cons(nth(1, d1), vec![None, ms1[1], ms1[2]]) } else { xa_air_opt_loop_emit(
        vec![None, ms1[1], ms1[2]],
        "lv_xs",
        "i64",
        "l.add",
        vec![nth(1, d1), vec![sym("imm-i"), iv[13]]],
        fx
    ) }) });
    let hb = if xs.is_none() {
        None
    } else {
        xa_air_opt_lv_u_hoist(wa[5], cx, nth(0, d1), head(xs), tail(xs), wa[3], slp_p)
    };
    if hb.is_none() {
        None
    } else {
        vec![d1, hb]
    }
}

/// D2 tail shared by the single- and dual-width builds over the D2 conditions `conds` and state `ms`.
pub fn xa_air_opt_lv_u_d2(fx: Val, lp: Val, dk: Val, cx: Val, wa: Val, conds: Val, ms: Val, c1: Val) -> Val {
    let a2 = (if conds.is_none() { None } else { xa_air_opt_loop_all(conds, ms, fx) });
    let ms2a = (if a2.is_none() { ms } else { tail(a2) });
    let hps = xa_air_blk_params(al_vec_ref(fx[0], lp[0]));
    let dps = xa_air_opt_loop_param_vars(dk[1], None);
    let rm = xa_air_opt_lv_u_routes(map_keys(wa[3]), wa[3], wa[4], cx, hps, dps, HashMap::new());
    vec![
        a2,
        xa_air_opt_lv_u_rsel(map_keys(rm), rm, (if a2.is_none() { c1 } else { head(a2) }), hps, ms2a, fx, HashMap::new(), dps),
        dps
    ]
}

/// Builds and assembles a trace or SLP rewrite.
pub fn xa_air_opt_lv_u_build(fn_: Val, fx: Val, lp: Val, iv: Val, dk: Val, cx: Val, plan: Val, wa: Val, cm: Val) -> Val {
    let w128 = (if plan.is_none() { 2 } else { xa_air_opt_lv_vf(plan[0]) });
    let pf = xa_air_opt_lv_u_pfx(fx, iv, dk, cx, wa, (!plan.is_none()), (if plan.is_none() { 3 } else { (if (w128 >= 16) { 1 } else { 2 }) }));
    let d1 = head(pf);
    let hb = nth(1, pf);
    let vty = (if plan.is_none() { None } else { vec![sym("vec"), plan[0], w128] });
    let sp = (if pf.is_none() { None } else { (if plan.is_none() { vec![head(hb), tail(hb), HashMap::new()] } else { xa_air_opt_lv_slp_pre(plan[3], plan[4], (if al_truthy(&(cm)) { plan[6] } else { None }), cx, vty, nth(0, d1), tail(hb), head(hb), (if al_truthy(&(cm)) { map_put(HashMap::new(), "cm", true) } else { (if ((plan[0] == "f64") && (xa_list_len(plan[4]) > 6)) { map_put(HashMap::new(), "ibc", true) } else { HashMap::new() }) })) }) });
    if sp.is_none() {
        None
    } else {
        let tk0 = (nth(1, sp))[1];
        let d2_nm = xa_air_opt_loop_fresh_blk(lp[5], "_lve", 0, fx[1], tk0);
        let vb_nm = xa_air_opt_loop_fresh_blk(lp[5], "_vb", 0, fx[1], map_put(tk0, d2_nm, true));
        let d2 = xa_air_opt_lv_u_d2(fx, lp, dk, cx, wa, nth(0, sp), nth(1, sp), nth(2, d1));
        let a2 = nth(0, d2);
        let rsel = nth(1, d2);
        let dps = nth(2, d2);
        let ms2 = nth(2, rsel);
        let hps = xa_air_blk_params(al_vec_ref(fx[0], lp[0]));
        let vh = xa_air_opt_lv_mk_vhdr(
            lp,
            iv,
            fx,
            nth(1, d1),
            None,
            vb_nm,
            None,
            map_put(map_put(ms2[1], d2_nm, true), vb_nm, true)
        );
        let env0 = xa_air_opt_lv_u_env_plus_(map_keys(nth(0, rsel)), nth(0, rsel), xa_air_opt_loop_am_from(hps, nth(2, vh), HashMap::new()));
        let wc = xa_air_opt_lv_u_run(lp, iv, fx, env0, nth(5, vh));
        let vbr = if wc.is_none() {
            None
        } else {
            xa_air_opt_lv_u_body(vb_nm, vh, wc, plan, cx, nth(2, sp), iv, w128)
        };
        let vb0 = (if vbr.is_none() { None } else { head(vbr) });
        let vb = if (vb0.is_none() ||
                plan.is_none() ||
                al_truthy(&(xa_air_opt_lv_press_ok_p(vb0, vh, nth(2, sp), fx, cm, pairp(tail(plan[2])))))) {
            vb0
        } else {
            None
        };
        if vb.is_none() {
            None
        } else {
            let href = vec![sym("blk-ref"), lp[5], dps];
            let vref = vec![sym("blk-ref"), nth(1, vh), nth(1, rsel)];
            let wf = (if (!a2.is_none()) { xa_air_opt_lv_u_has_w_p(wa[5]) } else { None });
            let b1 = xa_air_opt_loop_disp_blk(
                dk,
                nth(3, d1),
                xa_air_mk_term("br", vec![nth(2, d1), vec![sym("blk-ref"), d2_nm, None], href], None, None)
            );
            let b2 = xa_air_mk_blk(
                -1,
                d2_nm,
                None,
                xa_air_list_to_vec(reverse(ms2[0])),
                if a2.is_none() {
                    xa_air_opt_loop_jump(vref)
                } else {
                    xa_air_mk_term("br", vec![head(a2), vref, href], None, None)
                },
                (if al_truthy(&(wf)) { vec!["lv-wdisp"] } else { None })
            );
            let vhb = (if al_truthy(&(wf)) { xa_air_opt_lv_mark_wfh(nth(0, vh)) } else { nth(0, vh) });
            cons(
                xa_air_opt_loop_assemble(fn_, fx, lp, HashMap::new(), vec![b1, b2, vhb, vb], dk[0]),
                nth(1, vh)
            )
        }
    }
}

/// NaN tests of a dual-width SLP dispatch: an ordered self-comparison per plain scalar of `nn` that is an invariant
/// leaf of `invs`, marked "nn:" in `bm` for xa-air-opt-lv-sv-comm-p (skipping keys already marked).
pub fn xa_air_opt_lv_slp_nn(nn: Val, invs: Val, cx: Val, ms: Val, conds: Val, bm: Val) -> Val {
    if nn.is_none() {
        vec![conds, ms, bm]
    } else {
        let key = head(nn).to_string();
        let ri = if ((!(bm.contains_key(concat("nn:", key)))) &&
                al_truthy(&(xa_air_opt_lv_mem_op_p(head(nn), invs)))) {
            xa_air_opt_lv_ev(head(nn), cx, None, ms, None, 0)
        } else {
            None
        };
        let ce = if (ri.is_none() || al_truthy(&(nth(3, ri)))) {
            None
        } else {
            xa_air_opt_loop_emit(
                nth(1, ri),
                "lv_nn",
                "b1",
                "l.fcmp",
                vec![vec![sym("imm-sym"), "oeq"], nth(0, ri), nth(0, ri)],
                cx[1]
            )
        };
        if ce.is_none() {
            xa_air_opt_lv_slp_nn(tail(nn), invs, cx, ms, conds, bm)
        } else {
            xa_air_opt_lv_slp_nn(tail(nn), invs, cx, tail(ce), cons(head(ce), conds), map_put(bm, concat("nn:", key), true))
        }
    }
}

/// One arm of a dual-width SLP rewrite at `w` lanes per vector.
pub fn xa_air_opt_lv_u_arm(fx: Val, lp: Val, iv: Val, cx: Val, plan: Val, w: i64, lim: Val, pre_nm: Val, vb_nm: Val, vz_nm: Val, bm0: Val, scmap: Val, rsel: Val, memo: Val, taken: Val) -> Val {
    let hps = xa_air_blk_params(al_vec_ref(fx[0], lp[0]));
    let vh = xa_air_opt_lv_mk_vhdr(lp, iv, fx, lim, None, vb_nm, None, taken);
    let bc = xa_air_opt_lv_slp_bcast(plan[4], scmap, vec![sym("vec"), plan[0], w], vec![None, nth(5, vh), memo], bm0, fx);
    let bm = tail(bc);
    let env0 = xa_air_opt_lv_u_env_plus_(map_keys(nth(0, rsel)), nth(0, rsel), xa_air_opt_loop_am_from(hps, nth(2, vh), HashMap::new()));
    let wc = xa_air_opt_lv_u_run(lp, iv, fx, env0, head(bc)[1]);
    let vbr = (if wc.is_none() { None } else { xa_air_opt_lv_u_body(vb_nm, vh, wc, plan, cx, bm, iv, w) });
    let wide_p = (w > xa_air_opt_lv_vf(plan[0]));
    if (vbr.is_none() ||
        (!(al_truthy(&(xa_air_opt_lv_press_ok_p(head(vbr), vh, bm, fx, (if al_truthy(&(wide_p)) { wide_p } else { bm.contains_key("cm") }), pairp(tail(plan[2])))))))) {
        None
    } else {
        vec![
            (if vz_nm.is_none() { nth(0, vh) } else { xa_air_opt_lv_avx2_hexit(nth(0, vh), vz_nm) }),
            xa_air_mk_blk(
                -1,
                pre_nm,
                None,
                xa_air_list_to_vec(reverse(head(bc)[0])),
                xa_air_opt_loop_jump(vec![sym("blk-ref"), nth(1, vh), nth(1, rsel)]),
                None
            ),
            head(vbr),
            nth(1, vh),
            tail(vbr),
            nth(2, vh)
        ]
    }
}

/// Fresh block names #(d2 sel p4 p2 vb4 vb2 vz taken) of a dual-width rewrite of loop `lp`, `taken` extended with all.
pub fn xa_air_opt_lv_u_dual_names(lp: Val, fx: Val, taken: Val) -> Val {
    let h = lp[5];
    let bi = fx[1];
    let n0 = xa_air_opt_loop_fresh_blk(h, "_lve", 0, bi, taken);
    let t0 = map_put(taken, n0, true);
    let n1 = xa_air_opt_loop_fresh_blk(h, "_lvx", 0, bi, t0);
    let t1 = map_put(t0, n1, true);
    let n2 = xa_air_opt_loop_fresh_blk(h, "_vp", 0, bi, t1);
    let t2 = map_put(t1, n2, true);
    let n3 = xa_air_opt_loop_fresh_blk(h, "_vp", 0, bi, t2);
    let t3 = map_put(t2, n3, true);
    let n4 = xa_air_opt_loop_fresh_blk(h, "_vb", 0, bi, t3);
    let t4 = map_put(t3, n4, true);
    let n5 = xa_air_opt_loop_fresh_blk(h, "_vb", 0, bi, t4);
    let t5 = map_put(t4, n5, true);
    let n6 = xa_air_opt_loop_fresh_blk(h, "_vz", 0, bi, t5);
    vec![n0, n1, n2, n3, n4, n5, n6, map_put(t5, n6, true)]
}

/// Dual-width SLP rewrite of `plan` (128-bit, `w128` lanes) and `plan4` (256-bit, `2 * w128` lanes).
pub fn xa_air_opt_lv_u_dual(fn_: Val, fx: Val, lp: Val, iv: Val, dk: Val, cx: Val, plan: Val, plan4: Val, wa: Val, cm: Val) -> Val {
    let w128 = xa_air_opt_lv_vf(plan[0]);
    let pf = xa_air_opt_lv_u_pfx(fx, iv, dk, cx, wa, true, 2);
    let d1 = head(pf);
    let hb = nth(1, pf);
    let sp = if pf.is_none() {
        None
    } else {
        xa_air_opt_lv_slp_pre(plan[3], plan[4], (if al_truthy(&(cm)) { plan[6] } else { None }), cx, None, nth(0, d1), tail(hb), head(hb), (if al_truthy(&(cm)) { map_put(HashMap::new(), "cm", true) } else { (if ((plan[0] == "f64") && (xa_list_len(plan[4]) > 6)) { map_put(HashMap::new(), "ibc", true) } else { HashMap::new() }) }))
    };
    if sp.is_none() {
        None
    } else {
        let d2 = xa_air_opt_lv_u_d2(fx, lp, dk, cx, wa, nth(0, sp), nth(1, sp), nth(2, d1));
        let rsel = nth(1, d2);
        let ms2 = nth(2, rsel);
        let nm = xa_air_opt_lv_u_dual_names(lp, fx, ms2[1]);
        let arm2 = xa_air_opt_lv_u_arm(fx, lp, iv, cx, plan, w128, nth(1, d1), nm[3], nm[5], None, nth(2, sp), nth(3, sp), rsel, ms2[2], nm[7]);
        let lim4 = (if (al_eq(plan[5], sym("s")) || al_eq(plan4[5], sym("s2"))) { nth(4, d1) } else { nth(1, d1) });
        let arm4 = if arm2.is_none() {
            None
        } else {
            xa_air_opt_lv_u_arm(fx, lp, iv, cx, plan4, al_wrap((2 * w128)), lim4, nm[2], nm[4], nm[6], nth(2, sp), nth(3, sp), rsel, ms2[2], nth(4, arm2))
        };
        if arm4.is_none() {
            None
        } else {
            xa_air_opt_lv_u_dual_asm(fn_, fx, lp, dk, wa, d1, d2, nm, arm2, arm4)
        }
    }
}

/// Blocks of a dual-width rewrite.
pub fn xa_air_opt_lv_u_dual_asm(fn_: Val, fx: Val, lp: Val, dk: Val, wa: Val, d1: Val, d2: Val, nm: Val, arm2: Val, arm4: Val) -> Val {
    let a2 = nth(0, d2);
    let ms2 = nth(2, nth(1, d2));
    let href = vec![sym("blk-ref"), lp[5], nth(2, d2)];
    let sref = vec![sym("blk-ref"), nm[1], None];
    let wf = (if (!a2.is_none()) { xa_air_opt_lv_u_has_w_p(wa[5]) } else { None });
    let sel = xa_air_opt_lv_avx2_sel(nm[1], nm[2], nm[3], nth(4, arm4), fx);
    let b1 = xa_air_opt_loop_disp_blk(
        dk,
        nth(3, d1),
        xa_air_mk_term("br", vec![nth(2, d1), vec![sym("blk-ref"), nm[0], None], href], None, None)
    );
    let b2 = xa_air_mk_blk(
        -1,
        nm[0],
        None,
        xa_air_list_to_vec(reverse(ms2[0])),
        if a2.is_none() {
            xa_air_opt_loop_jump(sref)
        } else {
            xa_air_mk_term("br", vec![head(a2), sref, href], None, None)
        },
        (if al_truthy(&(wf)) { vec!["lv-wdisp"] } else { None })
    );
    let vz = xa_air_opt_lv_avx2_vz(nm[6], lp[5], nth(5, arm4));
    let h4 = (if al_truthy(&(wf)) { xa_air_opt_lv_mark_wfh(nth(0, arm4)) } else { nth(0, arm4) });
    let h2 = (if al_truthy(&(wf)) { xa_air_opt_lv_mark_wfh(nth(0, arm2)) } else { nth(0, arm2) });
    cons(
        xa_air_opt_lv_avx2_eff(
            xa_air_opt_loop_assemble(
                fn_,
                fx,
                lp,
                HashMap::new(),
                vec![b1, b2, head(sel), nth(1, arm4), h4, nth(2, arm4), vz, nth(1, arm2), h2, nth(2, arm2)],
                dk[0]
            )
        ),
        vec![nth(3, arm2), nth(3, arm4)]
    )
}

/// Vector header block `b` with the `lv-wfh` mark added (the fast header ACR revocation must find unreachable).
pub fn xa_air_opt_lv_mark_wfh(b: Val) -> Val {
    xa_air_mk_blk(
        xa_air_blk_id(b),
        xa_air_blk_name(b),
        xa_air_blk_params(b),
        xa_air_blk_insts(b),
        xa_air_blk_term(b),
        cons("lv-wfh", xa_air_blk_attrs(b))
    )
}

/// True when the check records `chks` hold a writability probe ('w): the dispatch then proves ownership once for the
/// whole vector loop, so ACR revocation (xa-air-opt-loop-unforce-fn) must be able to route it to the checked loop.
pub fn xa_air_opt_lv_u_has_w_p(chks: Val) -> Val {
    if chks.is_none() {
        None
    } else if al_eq(head(head(chks)), sym("w")) {
        true
    } else {
        xa_air_opt_lv_u_has_w_p(tail(chks))
    }
}

/// SLP rewrite of `plan`.
pub fn xa_air_opt_lv_u_slp(fn_: Val, fx: Val, lp: Val, iv: Val, dk: Val, cx: Val, plan: Val, wa: Val, plan4: Val) -> Val {
    let d0 = if plan4.is_none() {
        None
    } else {
        xa_air_opt_lv_u_dual(fn_, fx, lp, iv, dk, cx, plan, plan4, wa, true)
    };
    let d = if ((!d0.is_none()) || plan4.is_none()) {
        d0
    } else {
        xa_air_opt_lv_u_dual(fn_, fx, lp, iv, dk, cx, plan, plan4, wa, None)
    };
    if (!d.is_none()) {
        d
    } else {
        let r = xa_air_opt_lv_u_build(fn_, fx, lp, iv, dk, cx, plan, wa, true);
        if r.is_none() {
            xa_air_opt_lv_u_build(fn_, fx, lp, iv, dk, cx, plan, wa, None)
        } else {
            r
        }
    }
}

/// The plan of a two-latch trace when it also runs 256-bit vectors (every lane group a multiple of 2*vf lanes and
/// every value-tree op supported at 256-bit width by xa-air-opt-lv-w4-ety-p), else nil.
pub fn xa_air_opt_lv_w4_plan(plan: Val) -> Val {
    if ((!plan.is_none()) &&
        al_truthy(&(xa_air_opt_lv_w4_ety_p(plan[0], plan[2]))) &&
        al_truthy(&(xa_air_opt_lv_w4_gs_p(plan[2], al_wrap((2 * xa_air_opt_lv_vf(plan[0]))))))) {
        plan
    } else {
        None
    }
}

/// True when lane groups `gs` of element type `ety` have a register-resident 256-bit form for every value-tree op: any
/// `f64` tree, `i64` add/xor/or, `f32` add/mul/fma, or `i32`/`i8` xor/or (copies and fills always qualify).
pub fn xa_air_opt_lv_w4_ety_p(ety: Val, gs: Val) -> Val {
    if (ety == "f64") {
        true
    } else if (ety == "i64") {
        xa_air_opt_lv_w4_ops_p(xa_air_opt_lv_ms_trees(gs, None), vec!["v.add", "v.xor", "v.or"])
    } else if (ety == "f32") {
        xa_air_opt_lv_w4_ops_p(xa_air_opt_lv_ms_trees(gs, None), vec!["v.add", "v.mul", "v.fma"])
    } else if ((ety == "i32") || (ety == "i8")) {
        xa_air_opt_lv_w4_ops_p(xa_air_opt_lv_ms_trees(gs, None), vec!["v.xor", "v.or"])
    } else {
        None
    }
}

/// True when every op node of the value trees in worklist `wl` is in `allow` (no unary node).
pub fn xa_air_opt_lv_w4_ops_p(wl: Val, allow: Val) -> Val {
    if wl.is_none() {
        true
    } else if head(wl).is_none() {
        xa_air_opt_lv_w4_ops_p(tail(wl), allow)
    } else if al_eq(head(head(wl)), sym("o")) {
        if al_truthy(&(xa_air_opt_licm_str_in_p(nth(1, head(wl)), allow))) {
            xa_air_opt_lv_w4_ops_p(cons(nth(2, head(wl)), cons(nth(3, head(wl)), tail(wl))), allow)
        } else {
            None
        }
    } else if al_eq(head(head(wl)), sym("f")) {
        if al_truthy(&(xa_air_opt_licm_str_in_p(nth(1, head(wl)), allow))) {
            xa_air_opt_lv_w4_ops_p(append(tail(tail(head(wl))), tail(wl)), allow)
        } else {
            None
        }
    } else if al_eq(head(head(wl)), sym("u")) {
        None
    } else {
        xa_air_opt_lv_w4_ops_p(tail(wl), allow)
    }
}

/// True when every lane group of `gs` holds a multiple of `w256` lanes.
pub fn xa_air_opt_lv_w4_gs_p(gs: Val, w256: i64) -> Val {
    if gs.is_none() {
        true
    } else if ((w256 > 0) && (al_mod(head(gs)[0], w256) == 0)) {
        xa_air_opt_lv_w4_gs_p(tail(gs), w256)
    } else {
        None
    }
}

/// True when the vector body `vb` under the vector header `vh` fits the register budget (xa-air-opt-lv-press).
pub fn xa_air_opt_lv_press_ok_p(vb: Val, vh: Val, bm: Val, fx: Val, strict: Val, multi: Val) -> Val {
    let p = xa_air_opt_lv_press(vb, vh, bm, fx);
    (
        ((!(al_truthy(&(strict)) || al_truthy(&(multi)))) || (head(p) <= 14)) &&
        ((!al_truthy(&(multi))) || (tail(p) <= 11))
    )
}

/// Peak register demand (xmm . gpr) of the vector body `vb` under the vector header `vh`, after the repeated pure.
pub fn xa_air_opt_lv_press(vb: Val, vh: Val, bm: Val, fx: Val) -> Val {
    let hi = xa_air_blk_insts(nth(0, vh));
    let hg = xa_air_opt_lv_press_gvn(hi, 0, hi.len(), HashMap::new(), HashMap::new(), None);
    let bi = xa_air_blk_insts(vb);
    let g = xa_air_opt_lv_press_gvn(bi, 0, bi.len(), nth(1, hg), nth(2, hg), None);
    let insts = xa_air_list_to_vec(reverse(nth(0, g)));
    let n = insts.len();
    let bt = xa_air_opt_lv_press_defs(insts, 0, n, HashMap::new());
    let pt = xa_air_opt_lv_press_ds(xa_air_blk_params(nth(0, vh)), HashMap::new());
    let ta = xa_air_term_args(xa_air_blk_term(vb));
    let ja = if al_truthy(&(xa_air_opt_loop_ref_p(head(ta)))) {
        xa_air_opt_subst_ops(nth(2, head(ta)), nth(1, g), None)
    } else {
        None
    };
    let s0 = xa_air_opt_lv_press_use(ja, bt, pt, bm, fx, vec![HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), 0, 0]);
    let s = xa_air_opt_lv_press_scan(insts, n, bt, pt, bm, fx, s0);
    cons(al_wrap((s[4] + s[2].len())), al_wrap((al_wrap((s[5] + s[3].len())) + 1)))
}

/// Instructions of insts[i..n) (renamed through `cn`) without the repeats of a pure single-result computation (same.
pub fn xa_air_opt_lv_press_gvn(insts: Val, i: i64, n: i64, cn: Val, seen: Val, acc: Val) -> Val {
    if (i >= n) {
        vec![acc, cn, seen]
    } else {
        let si = xa_air_opt_subst_inst(al_vec_ref(insts, i), cn);
        let ds = xa_air_inst_dsts(si);
        let op = xa_air_opt_licm_opstr(xa_air_inst_op(si));
        let key = if (pairp(ds) && tail(ds).is_none() && al_eq(xa_air_opt_licm_op_class(op), sym("pure"))) {
            (vec![op, xa_air_inst_args(si), xa_air_inst_attrs(si)]).to_string()
        } else {
            None
        };
        let old = (if key.is_none() { None } else { seen.get(key) });
        if (!old.is_none()) {
            xa_air_opt_lv_press_gvn(insts, al_wrap((i + 1)), n, map_put(cn, nth(0, head(ds)), old), seen, acc)
        } else if key.is_none() {
            xa_air_opt_lv_press_gvn(insts, al_wrap((i + 1)), n, cn, seen, cons(si, acc))
        } else {
            xa_air_opt_lv_press_gvn(insts, al_wrap((i + 1)), n, cn, map_put(seen, key, vec![sym("var"), nth(0, head(ds))]), cons(si, acc))
        }
    }
}

/// Backward pressure scan over insts[0..i) from state #(lx lg ox og px.
pub fn xa_air_opt_lv_press_scan(insts: Val, i: i64, bt: Val, pt: Val, bm: Val, fx: Val, s: Val) -> Val {
    if (i <= 0) {
        s
    } else {
        let ins = al_vec_ref(insts, al_wrap((i - 1)));
        let ds = xa_air_opt_lv_press_dnames(xa_air_inst_dsts(ins), None);
        if (pairp(ds) && (!(al_truthy(&(xa_air_opt_lv_press_live_p(ds, s)))))) {
            xa_air_opt_lv_press_scan(insts, al_wrap((i - 1)), bt, pt, bm, fx, s)
        } else {
            let s1 = xa_air_opt_lv_press_use(ds, bt, pt, bm, fx, s);
            let nx = s1[0].len();
            let ng = s1[1].len();
            let s2 = xa_air_opt_lv_press_kill(ds, vec![
                s1[0],
                s1[1],
                s1[2],
                s1[3],
                (if (nx > s1[4]) { nx } else { s1[4] }),
                (if (ng > s1[5]) { ng } else { s1[5] })
            ]);
            xa_air_opt_lv_press_scan(insts, al_wrap((i - 1)), bt, pt, bm, fx, xa_air_opt_lv_press_use(xa_air_inst_args(ins), bt, pt, bm, fx, s2))
        }
    }
}

/// True when a destination operand of `ds` is live in the body sets of scan state `s`.
pub fn xa_air_opt_lv_press_live_p(ds: Val, s: Val) -> Val {
    if ds.is_none() {
        None
    } else if (s[0].contains_key(nth(1, head(ds))) || s[1].contains_key(nth(1, head(ds)))) {
        true
    } else {
        xa_air_opt_lv_press_live_p(tail(ds), s)
    }
}

/// Scan state `s` after the operands `as` are read: body values (typed in `bt`) join the live sets lx (XMM) / lg
/// (GPR), values from outside the body the whole-loop sets ox / og (classes from xa-air-opt-lv-press-of).
pub fn xa_air_opt_lv_press_use(as_: Val, bt: Val, pt: Val, bm: Val, fx: Val, s: Val) -> Val {
    if as_.is_none() {
        s
    } else if (!al_truthy(&(xa_air_opt_licm_var_p(head(as_))))) {
        xa_air_opt_lv_press_use(tail(as_), bt, pt, bm, fx, s)
    } else {
        let nm = nth(1, head(as_));
        let c = xa_air_opt_lv_press_of(nm, bt, pt, bm, fx);
        let j = (if al_eq(c, sym("x")) { (if bt.contains_key(nm) { 0 } else { 2 }) } else { (if bt.contains_key(nm) { 1 } else { 3 }) });
        xa_air_opt_lv_press_use(tail(as_), bt, pt, bm, fx, xa_air_opt_lv_ps_set(s, j, map_put(al_vec_ref(s, j), nm, true)))
    }
}

/// Scan state `s` with the destination operands `ds` removed from the live body sets.
pub fn xa_air_opt_lv_press_kill(ds: Val, s: Val) -> Val {
    if ds.is_none() {
        s
    } else {
        let nm = nth(1, head(ds));
        xa_air_opt_lv_press_kill(tail(ds), vec![
            (if s[0].contains_key(nm) { map_del(s[0], nm) } else { s[0] }),
            (if s[1].contains_key(nm) { map_del(s[1], nm) } else { s[1] }),
            s[2],
            s[3],
            s[4],
            s[5]
        ])
    }
}

/// Pressure scan state `s` with field j (0..5) replaced by `v`.
pub fn xa_air_opt_lv_ps_set(s: Val, j: i64, v: Val) -> Val {
    vec![
        (if (j == 0) { v } else { s[0] }),
        (if (j == 1) { v } else { s[1] }),
        (if (j == 2) { v } else { s[2] }),
        (if (j == 3) { v } else { s[3] }),
        (if (j == 4) { v } else { s[4] }),
        (if (j == 5) { v } else { s[5] })
    ]
}

/// Operands `(var name)` of the destination list `ds`.
pub fn xa_air_opt_lv_press_dnames(ds: Val, acc: Val) -> Val {
    if ds.is_none() {
        reverse(acc)
    } else {
        xa_air_opt_lv_press_dnames(tail(ds), cons(vec![sym("var"), nth(0, head(ds))], acc))
    }
}

/// Type map (name -> type) of the destinations.
pub fn xa_air_opt_lv_press_defs(insts: Val, i: i64, n: i64, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        xa_air_opt_lv_press_defs(insts, al_wrap((i + 1)), n, xa_air_opt_lv_press_ds(xa_air_inst_dsts(al_vec_ref(insts, i)), m))
    }
}

/// Type map `m` extended with the (name type ...) entries of a destination or parameter list.
pub fn xa_air_opt_lv_press_ds(ds: Val, m: Val) -> Val {
    if ds.is_none() {
        m
    } else {
        xa_air_opt_lv_press_ds(tail(ds), map_put(m, nth(0, head(ds)), nth(1, head(ds))))
    }
}

/// Register class ('x XMM or 'g GPR) of a value the vector body reads: its body type (`bt`), else its vector-header
/// parameter type (`pt`), a hoisted broadcast (marked "bc:" in `bm`), else its function-wide type.
pub fn xa_air_opt_lv_press_of(nm: Val, bt: Val, pt: Val, bm: Val, fx: Val) -> Val {
    xa_air_opt_lv_press_cls((if bt.contains_key(nm) { bt.get(nm) } else { (if pt.contains_key(nm) { pt.get(nm) } else { (if bm.contains_key(concat("bc:", nm)) { vec![sym("vec")] } else { xa_air_opt_licm_type_of(nm, fx[2]) }) }) }))
}

/// Register class of a value type: 'x for vector and floating-point types, else 'g (`b1` results live in GPRs too).
pub fn xa_air_opt_lv_press_cls(ty: Val) -> Val {
    if pairp(ty) {
        sym("x")
    } else if ((ty == "f64") || (ty == "f32")) {
        sym("x")
    } else {
        sym("g")
    }
}

/// Per-iteration change of byte-position root `r` (a canonical form) when the IV's raw bits advance by `c`.
pub fn xa_air_opt_lv_dv(r: Val, cx: Val, c: i64, d: i64) -> Val {
    if r.is_none() {
        0
    } else if (d > 12) {
        None
    } else if (al_eq(head(r), sym("bits")) && (nth(1, r) == vec![sym("hp"), cx[4]])) {
        if al_truthy(&(cx[5])) {
            c
        } else {
            None
        }
    } else if (al_eq(head(r), sym("hp")) && (nth(1, r) == cx[4])) {
        if al_truthy(&(cx[5])) {
            None
        } else {
            c
        }
    } else if (al_eq(head(r), sym("add")) || al_eq(head(r), sym("sub"))) {
        xa_air_opt_lv_dv2(r, cx, c, d)
    } else if (al_eq(head(r), sym("sar")) || al_eq(head(r), sym("x8")) || al_eq(head(r), sym("x4"))) {
        xa_air_opt_lv_dv1(r, cx, c, d)
    } else if (al_eq(head(r), sym("o")) || al_eq(head(r), sym("hp"))) {
        0
    } else if (al_eq(head(r), sym("bits")) &&
        pairp(nth(1, r)) &&
        (al_eq(head(nth(1, r)), sym("o")) || al_eq(head(nth(1, r)), sym("hp")))) {
        0
    } else if (al_eq(head(r), sym("v")) &&
        al_truthy(&({
            let e = xa_air_opt_lv_ev(vec![sym("var"), nth(1, r)], cx, None, xa_air_opt_loop_ms(HashMap::new()), None, 0);
            (pairp(e) && (nth(3, e)).is_none())
        }))) {
        0
    } else {
        None
    }
}

/// Change of an untagging ('sar r) (exact when the inner change is a multiple of 8) or a scaling ('x8 / 'x4 r) for
/// xa-air-opt-lv-dv.
pub fn xa_air_opt_lv_dv1(r: Val, cx: Val, c: i64, d: i64) -> Val {
    let x = xa_air_opt_lv_dv(nth(1, r), cx, c, al_wrap((d + 1)));
    if (!numberp(x)) {
        None
    } else if al_eq(head(r), sym("x8")) {
        al_wrap((8 * x))
    } else if al_eq(head(r), sym("x4")) {
        al_wrap((4 * x))
    } else if ((x & 7) == 0) {
        al_wrap(al_div(x, 8))
    } else {
        None
    }
}

/// Change of a sum or difference root for xa-air-opt-lv-dv.
pub fn xa_air_opt_lv_dv2(r: Val, cx: Val, c: i64, d: i64) -> Val {
    let x = xa_air_opt_lv_dv(nth(1, r), cx, c, al_wrap((d + 1)));
    let y = xa_air_opt_lv_dv(nth(2, r), cx, c, al_wrap((d + 1)));
    if (numberp(x) && numberp(y)) {
        if al_eq(head(r), sym("add")) {
            al_wrap((x + y))
        } else {
            al_wrap((x - y))
        }
    } else {
        None
    }
}

/// One-lane groups #(u lanes dterm droot trees es c0 early) of the single-latch store entries `es`: each stores
/// element type `ety` at a root advancing `eb` bytes per iteration (IV raw step `c`) and has a value tree.
pub fn xa_air_opt_lv_s_gbuild(es: Val, cx: Val, c: i64, u: i64, eb: i64, ety: Val, lds: Val, acc: Val) -> Val {
    if es.is_none() {
        reverse(acc)
    } else {
        let e = head(es);
        let t0 = if ((nth(2, e) == ety) && (xa_air_opt_lv_dv(nth(4, e), cx, c, 0) == eb)) {
            xa_air_opt_lv_vt(nth(8, e), cx, ety, lds, 0)
        } else {
            None
        };
        if t0.is_none() {
            None
        } else {
            xa_air_opt_lv_s_gbuild(tail(es), cx, c, u, eb, ety, lds, cons(
                vec![u, map_put(HashMap::new(), 0, e), nth(3, e), nth(4, e), vec![t0], vec![e], nth(5, e), None],
                acc
            ))
        }
    }
}

/// SLP plan (xa-air-opt-lv-ms-plan) of a single-latch trace whose lanes are `u` consecutive iterations.
pub fn xa_air_opt_lv_s_plan(ws: Val, cx: Val, c: i64, u: i64) -> Val {
    let es = xa_air_opt_lv_slp_ents(reverse(ws[4]), cx, None);
    let ety = (if pairp(es) { nth(2, head(es)) } else { "" });
    let eb = xa_air_opt_lv_eb(ety);
    let gs = if (pairp(es) && (eb > 0) && (xa_list_len(es) <= 4)) {
        xa_air_opt_lv_s_gbuild(es, cx, c, u, eb, ety, ws[3], None)
    } else {
        None
    };
    xa_air_opt_lv_ms_plan(gs, ety, u, sym("s"), cx, c, HashMap::new(), ws[3])
}

/// Element type of the first store in walk state `wa`, or "".
// local
fn xa_air_opt_lv_s_ety(wa: Val) -> Val {
    let sts = wa[4];
    let s0 = (if pairp(sts) { tail(head(sts)) } else { None });
    let a0 = (if s0.is_none() { None } else { head(xa_air_inst_args(s0)) });
    if (pairp(a0) && al_eq(head(a0), sym("imm-type"))) {
        (nth(1, a0)).to_string()
    } else {
        ""
    }
}

/// Validate/resize 2-lane groups `gs` for `u` iterations (1 -> 2 lanes, 2 -> 4 lanes) advancing `2*eb` bytes per iter.
// local
fn xa_air_opt_lv_s2_gs(gs: Val, cx: Val, c: i64, u: i64, eb: i64, acc: Val) -> Val {
    if gs.is_none() {
        reverse(acc)
    } else {
        let gr = head(gs);
        if ((gr[0] == 2) && (xa_air_opt_lv_dv(gr[3], cx, c, 0) == al_wrap((2 * eb)))) {
            xa_air_opt_lv_s2_gs(tail(gs), cx, c, u, eb, cons(vec![al_wrap((2 * u)), gr[1], gr[2], gr[3], gr[4], gr[5], gr[6], None], acc))
        } else {
            None
        }
    }
}

/// 2x-unrolled single-latch SLP plan (`mode = 's2`, `u = 1` for 128-bit or `u = 2` for 256-bit) over 2-lane groups.
// local
fn xa_air_opt_lv_s2_plan(ws: Val, cx: Val, c: i64, u: i64) -> Val {
    let es = xa_air_opt_lv_slp_ents(reverse(ws[4]), cx, None);
    let ety = (if pairp(es) { nth(2, head(es)) } else { "" });
    let eb = xa_air_opt_lv_eb(ety);
    let ps = if (pairp(es) && (xa_air_opt_lv_vf(ety) == 2)) {
        xa_air_opt_lv_slp_part(es, None, HashMap::new())
    } else {
        None
    };
    let gs0 = if (pairp(ps) && (xa_list_len(ps) <= 4)) {
        xa_air_opt_lv_slp_gbuild(ps, cx, ety, ws[3], None)
    } else {
        None
    };
    let gs = (if gs0.is_none() { None } else { xa_air_opt_lv_s2_gs(gs0, cx, c, u, eb, None) });
    xa_air_opt_lv_ms_plan(gs, ety, u, sym("s2"), cx, c, HashMap::new(), ws[3])
}

/// 256-bit `s2` plan doubling a 2-lane two-latch `plan` across 2 iterations when `iv.k == iv.step` and ops fit 256-bit.
// local
fn xa_air_opt_lv_w4_s2_plan(plan: Val, ws: Val, cx: Val, iv: Val) -> Val {
    let ety = (if plan.is_none() { "" } else { plan[0] });
    let eb = xa_air_opt_lv_eb(ety);
    let c = iv[5];
    if ((!plan.is_none()) &&
        (xa_air_opt_lv_vf(ety) == 2) &&
        (iv[12] == c) &&
        al_truthy(&(xa_air_opt_lv_w4_ety_p(ety, plan[2])))) {
        let gs = xa_air_opt_lv_s2_gs(plan[2], cx, c, 2, eb, None);
        if gs.is_none() {
            None
        } else {
            xa_air_opt_lv_ms_plan(gs, ety, 2, sym("s2"), cx, c, HashMap::new(), ws[3])
        }
    } else {
        None
    }
}

/// True when every dispatch pair or `'noov` guard of `ps` is in `qs` (so a 256-bit arm never drops a guard).
// local
fn xa_air_opt_lv_sub_p(ps: Val, qs: Val) -> Val {
    if ps.is_none() {
        true
    } else {
        if al_truthy(&(xa_air_opt_lv_mem_op_p(head(ps), qs))) {
            xa_air_opt_lv_sub_p(tail(ps), qs)
        } else {
            None
        }
    }
}

/// Attempts the iteration-lane SLP rewrite of a canonical single-latch loop (`lp`, `iv`, `step = 1` or 2x-unrolled `step = 2`).
pub fn xa_air_opt_lv_s_try(fn_: Val, fx: Val, lp: Val, iv: Val) -> Val {
    let c = iv[5];
    let unit = (if al_truthy(&(iv[2])) { 8 } else { 1 });
    let s2_p = (c == al_wrap((2 * unit)));
    let wa = if al_eq(iv[8], sym("add")) {
        xa_air_opt_lv_u_run(lp, iv, fx, HashMap::new(), HashMap::new())
    } else {
        None
    };
    let vf = (if wa.is_none() { 0 } else { xa_air_opt_lv_vf(xa_air_opt_lv_s_ety(wa)) });
    if ((vf <= 0) || (al_truthy(&(s2_p)) && (!(vf == 2)))) {
        None
    } else {
        let lp2 = vec![lp[0], lp[1], lp[2], lp[3], lp[4], lp[5], wa[8], lp[7]];
        let iv2 = vec![
            iv[0],
            iv[1],
            iv[2],
            iv[3],
            iv[4],
            c,
            iv[6],
            iv[7],
            sym("add"),
            None,
            None,
            None,
            (if al_truthy(&(s2_p)) { c } else { al_wrap((vf * c)) }),
            (if al_truthy(&(s2_p)) { 0 } else { al_wrap((al_wrap((vf - 1)) * c)) })
        ];
        let hblk = al_vec_ref(fx[0], lp[0]);
        let hps = xa_air_blk_params(hblk);
        let pwfm = xa_air_opt_lv_u_pwf_map(hps, xa_air_blk_attrs(hblk), HashMap::new());
        let hinv = xa_air_opt_lv_u_hinv(hps, lp2[6], 0, iv[0], HashMap::new());
        let npwf = xa_air_opt_lv_u_pwf_cnt(hps, lp2[6], 0, iv[0], pwfm, 0);
        let dk = xa_air_opt_loop_disp(lp2, fx, HashMap::new());
        let cx = vec![lp2, fx, dk[2], wa[1], iv[1], iv[2], hinv];
        let inv_ok = (al_wrap((hinv.len() + npwf)) == al_wrap((xa_list_len(hps) - 1)));
        let plan = (if (!al_truthy(&(inv_ok))) { None } else { (if al_truthy(&(s2_p)) { xa_air_opt_lv_s2_plan(wa, cx, c, 1) } else { xa_air_opt_lv_s_plan(wa, cx, c, vf) }) });
        let p4 = if ((!plan.is_none()) && al_truthy(&(xa_air_opt_lv_w4_ety_p(plan[0], plan[2])))) {
            if al_truthy(&(s2_p)) {
                xa_air_opt_lv_s2_plan(wa, cx, c, 2)
            } else {
                xa_air_opt_lv_s_plan(wa, cx, c, al_wrap((2 * vf)))
            }
        } else {
            None
        };
        let plan4 = (if ((!p4.is_none()) && al_truthy(&(xa_air_opt_lv_sub_p(p4[3], plan[3])))) { p4 } else { None });
        if plan.is_none() {
            None
        } else {
            xa_air_opt_lv_u_slp(fn_, fx, lp2, iv2, dk, cx, plan, wa, plan4)
        }
    }
}

/// True when a header parameter other than the IV (index `pidx`) is a loop-carried `f64` (not in `hinv`).
pub fn xa_air_opt_lv_u_facc_p(hps: Val, hinv: Val, pidx: i64, k: i64) -> Val {
    if hps.is_none() {
        None
    } else if ((!(k == pidx)) && (nth(1, head(hps)) == "f64") && (!(hinv.contains_key(nth(0, head(hps)))))) {
        true
    } else {
        xa_air_opt_lv_u_facc_p(tail(hps), hinv, pidx, al_wrap((k + 1)))
    }
}

/// Attempts the hot-path trace / SLP rewrite of the two-latch loop headed by `h`.
pub fn xa_air_opt_lv_u_try(fn_: Val, fx: Val, h: i64) -> Val {
    let g = if al_truthy(&(xa_air_opt_licm_tag_p(xa_air_fn_attrs(fn_), "acr-preempt"))) {
        None
    } else {
        xa_air_opt_lv_u_guard(h, fx)
    };
    let lp0 = (if g.is_none() { None } else { xa_air_opt_lv_u_rec(h, g, fx) });
    let iv = if (lp0.is_none() || al_eq(lp0, sym("entry"))) {
        None
    } else {
        xa_air_opt_lv_u_iv(lp0, g, fx)
    };
    let wa = if iv.is_none() {
        None
    } else {
        xa_air_opt_lv_u_run(lp0, iv, fx, HashMap::new(), HashMap::new())
    };
    if al_eq(lp0, sym("entry")) {
        sym("entry")
    } else if wa.is_none() {
        None
    } else {
        let lp = vec![lp0[0], lp0[1], lp0[2], lp0[3], lp0[4], lp0[5], wa[8], lp0[7]];
        let hps = xa_air_blk_params(al_vec_ref(fx[0], h));
        let hinv = xa_air_opt_lv_u_hinv(hps, lp[6], 0, iv[0], HashMap::new());
        let dk = xa_air_opt_loop_disp(lp, fx, HashMap::new());
        let cx = vec![lp, fx, dk[2], wa[1], iv[1], iv[2], hinv];
        let plan = if (hinv.len() == al_wrap((xa_list_len(hps) - 1))) {
            xa_air_opt_lv_slp_plan(wa, cx)
        } else {
            None
        };
        let p4a = xa_air_opt_lv_w4_plan(plan);
        let p4b = (if (!p4a.is_none()) { p4a } else { xa_air_opt_lv_w4_s2_plan(plan, wa, cx, iv) });
        let p4 = if ((!p4b.is_none()) && al_truthy(&(xa_air_opt_lv_sub_p(p4b[3], plan[3])))) {
            p4b
        } else {
            None
        };
        let r = (if plan.is_none() { None } else { xa_air_opt_lv_u_slp(fn_, fx, lp, iv, dk, cx, plan, wa, p4) });
        if (!r.is_none()) {
            r
        } else if ((!plan.is_none()) && tail(plan[2]).is_none()) {
            None
        } else if (wa[5].is_none() || al_truthy(&(xa_air_opt_lv_u_facc_p(hps, hinv, iv[0], 0)))) {
            None
        } else {
            xa_air_opt_lv_u_build(fn_, fx, lp, iv, dk, cx, None, wa, None)
        }
    }
}

/// True when `insts[i..n)` contains a `call.rt` to an `rt_ffi_*` routine.
// local
fn xa_air_opt_loop_ffi_has_rt_p(insts: Val, i: i64, n: i64) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
        if ((op == "call.rt") &&
            al_truthy(&({
                let cn = xa_air_v_callee_name(xa_air_inst_args(ins));
                (if stringp(cn) { string_eq_at(cn, 0, "rt_ffi_") } else { None })
            }))) {
            true
        } else {
            xa_air_opt_loop_ffi_has_rt_p(insts, al_wrap((i + 1)), n)
        }
    }
}

/// True when block id `bid` is a cold block containing a `call.rt rt_ffi_*`.
pub fn xa_air_opt_loop_ffi_cold_p(bid: Val, blocks: Val) -> Val {
    if (!numberp(bid)) {
        None
    } else {
        let blk = al_vec_ref(blocks, bid);
        let insts = xa_air_blk_insts(blk);
        if al_truthy(&(xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "cold"))) {
            xa_air_opt_loop_ffi_has_rt_p(insts, 0, insts.len())
        } else {
            None
        }
    }
}

/// Returns `(op . need-fix-p)` when `a` is an invariant `i64` (already materializable, `need-fix-p = nil`) or
/// `(l.val.bits pv)` for an invariant `val` var `pv` (`need-fix-p = t`), else nil.
// local
fn xa_air_opt_loop_ffi_inv_wp(a: Val, lp: Val, fx: Val) -> Val {
    if al_truthy(&(xa_air_opt_loop_inv_i64_p(a, lp, fx))) {
        cons(a, None)
    } else if ((xa_air_opt_loop_def_op(a, fx) == "l.val.bits") &&
        al_truthy(&({
            let va = head(xa_air_opt_loop_def_args(a, fx));
            if al_truthy(&(xa_air_opt_licm_var_p(va))) {
                if (xa_air_opt_licm_type_of(nth(1, va), fx[2]) == "val") {
                    xa_air_opt_loop_inv_p(va, lp, fx)
                } else {
                    None
                }
            } else {
                None
            }
        }))) {
        cons(head(xa_air_opt_loop_def_args(a, fx)), true)
    } else {
        None
    }
}

/// True when operand `a` is `(l.tc.load (type i64) (sym sandbox))`.
// local
fn xa_air_opt_loop_ffi_sb_op_p(a: Val, fx: Val) -> Val {
    let ins = (if al_truthy(&(xa_air_opt_licm_var_p(a))) { xa_air_opt_loop_def(nth(1, a), fx) } else { None });
    if (!ins.is_none()) {
        xa_air_opt_licm_sandbox_tc_p(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), xa_air_inst_args(ins))
    } else {
        None
    }
}

/// Match `(l.add a0 a1)` as `(wp-spec . wo-spec)` with one invariant base and one linear offset (`sar = nil`, <= 1 term).
// local
fn xa_air_opt_loop_ffi_sum_parts(a0: Val, a1: Val, lp: Val, iv: Val, fx: Val) -> Val {
    let w0 = xa_air_opt_loop_ffi_inv_wp(a0, lp, fx);
    let s1 = (if w0.is_none() { None } else { xa_air_opt_loop_idx(a1, lp, iv, fx) });
    if ((!s1.is_none()) && (!(al_truthy(&(nth(2, s1))))) && (xa_list_len(nth(2, nth(0, s1))) <= 1)) {
        cons(w0, s1)
    } else {
        let w1 = xa_air_opt_loop_ffi_inv_wp(a1, lp, fx);
        let s0 = (if w1.is_none() { None } else { xa_air_opt_loop_idx(a0, lp, iv, fx) });
        if ((!s0.is_none()) && (!(al_truthy(&(nth(2, s0))))) && (xa_list_len(nth(2, nth(0, s0))) <= 1)) {
            cons(w1, s0)
        } else {
            None
        }
    }
}

/// Inspect non-cold body block `b` for an FFI guard branching to a cold `rt_ffi_*` block: returns `(kind bid pass-arm
/// wp-spec extra)` or nil.
pub fn xa_air_opt_loop_ffi_check(b: Val, lp: Val, iv: Val, fx: Val) -> Val {
    let blocks = fx[0];
    let blkidx = fx[1];
    let term = xa_air_blk_term(al_vec_ref(blocks, b));
    let targs = (if term.is_none() { None } else { xa_air_term_args(term) });
    let c = if ((!term.is_none()) &&
            (xa_air_opt_licm_opstr(xa_air_term_op(term)) == "br") &&
            (xa_list_len(targs) == 3) &&
            al_truthy(&(xa_air_opt_licm_var_p(nth(0, targs))))) {
        nth(0, targs)
    } else {
        None
    };
    let cop = (if c.is_none() { "" } else { xa_air_opt_loop_def_op(c, fx) });
    let ca = (if c.is_none() { None } else { xa_air_opt_loop_def_args(c, fx) });
    let tbid = (if c.is_none() { None } else { blkidx.get(nth(1, nth(1, targs))) });
    let fbid = (if c.is_none() { None } else { blkidx.get(nth(1, nth(2, targs))) });
    if (c.is_none() || (!(xa_list_len(ca) == 2))) {
        None
    } else if ((cop == "l.eq") &&
        (xa_air_opt_loop_imm(nth(1, ca)) == 2) &&
        al_truthy(&(xa_air_opt_loop_ffi_sb_op_p(nth(0, ca), fx))) &&
        al_truthy(&(xa_air_opt_loop_ffi_cold_p(tbid, blocks)))) {
        vec![sym("sb"), b, 2, None, None]
    } else if ((cop == "l.ne") &&
        (xa_air_opt_loop_imm(nth(1, ca)) == 2) &&
        al_truthy(&(xa_air_opt_loop_ffi_sb_op_p(nth(0, ca), fx))) &&
        al_truthy(&(xa_air_opt_loop_ffi_cold_p(fbid, blocks)))) {
        vec![sym("sb"), b, 1, None, None]
    } else if (!(al_truthy(&(xa_air_opt_loop_ffi_cold_p(fbid, blocks))))) {
        None
    } else if ((cop == "l.eq") &&
        (xa_air_opt_loop_imm(nth(1, ca)) == 0) &&
        (xa_air_opt_loop_def_op(nth(0, ca), fx) == "l.and") &&
        al_truthy(&({
            let aa = xa_air_opt_loop_def_args(nth(0, ca), fx);
            ((xa_list_len(aa) == 2) && (xa_air_opt_loop_imm(nth(1, aa)) == 7))
        }))) {
        let ws = xa_air_opt_loop_ffi_inv_wp(nth(0, xa_air_opt_loop_def_args(nth(0, ca), fx)), lp, fx);
        if ws.is_none() {
            None
        } else {
            vec![sym("fix"), b, 1, ws, None]
        }
    } else if (((cop == "l.gt") || (cop == "l.ge")) && (xa_air_opt_loop_imm(nth(1, ca)) == 0)) {
        let lhs = nth(0, ca);
        let ge_p = (cop == "l.ge");
        let ws = xa_air_opt_loop_ffi_inv_wp(lhs, lp, fx);
        if (!ws.is_none()) {
            vec![sym("pos"), b, 1, ws, ge_p]
        } else if ((xa_air_opt_loop_def_op(lhs, fx) == "l.add") &&
            (xa_list_len(xa_air_opt_loop_def_args(lhs, fx)) == 2)) {
            let la = xa_air_opt_loop_def_args(lhs, fx);
            let sp = xa_air_opt_loop_ffi_sum_parts(nth(0, la), nth(1, la), lp, iv, fx);
            if sp.is_none() {
                None
            } else {
                vec![sym("sum"), b, 1, head(sp), vec![tail(sp), ge_p]]
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Collect FFI guards across non-cold body blocks dominated by the loop guard's continuing arm (up to 64).
pub fn xa_air_opt_loop_ffi_checks(bids: Val, lp: Val, iv: Val, fx: Val, acc: Val) -> Val {
    if (bids.is_none() || (xa_list_len(acc) >= 64)) {
        reverse(acc)
    } else if ((head(bids) == lp[0]) ||
        al_truthy(&(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_vec_ref(fx[0], head(bids))), "cold"))) ||
        (!(al_truthy(&(xa_air_v_dom_p(fx[1].get(nth(1, iv[6])), head(bids), fx[5])))))) {
        xa_air_opt_loop_ffi_checks(tail(bids), lp, iv, fx, acc)
    } else {
        let ck = xa_air_opt_loop_ffi_check(head(bids), lp, iv, fx);
        xa_air_opt_loop_ffi_checks(tail(bids), lp, iv, fx, (if ck.is_none() { acc } else { cons(ck, acc) }))
    }
}

/// Record each FFI guard's forced pass arm in forcing map `m`.
pub fn xa_air_opt_loop_ffi_fmap(fcks: Val, m: Val) -> Val {
    if fcks.is_none() {
        m
    } else {
        xa_air_opt_loop_ffi_fmap(tail(fcks), map_put(m, nth(1, head(fcks)), nth(2, head(fcks))))
    }
}

/// Force each FFI guard block in cloned blocks `cblks` to jump along its pass arm.
pub fn xa_air_opt_loop_ffi_force(fcks: Val, cblks: Val, blocks: Val, bmap: Val) -> Val {
    if fcks.is_none() {
        cblks
    } else {
        let fc = head(fcks);
        xa_air_opt_loop_ffi_force(tail(fcks), xa_air_opt_loop_force(cblks, vec![nth(1, fc)], blocks, bmap, nth(2, fc)), blocks, bmap)
    }
}

/// Materialize FFI base `ws = (op . need-fix-p)` into dispatch state `st`, adding `mwp & 7 == 0` when `need-fix-p`.
// local
fn xa_air_opt_loop_ffi_mat_wp(ws: Val, lp: Val, fx: Val, am: Val, st: Val) -> Val {
    let r = xa_air_opt_loop_mat(head(ws), lp, fx, am, st[2], 0);
    if r.is_none() {
        None
    } else {
        let st1 = vec![st[0], st[1], tail(r)];
        if (!al_truthy(&(tail(ws)))) {
            cons(head(r), st1)
        } else {
            let vb = xa_air_opt_loop_semit(st1, "lv_fw", "i64", "l.val.bits", vec![head(r)], fx);
            let tg = xa_air_opt_loop_semit(tail(vb), "lv_ft", "i64", "l.and", vec![head(vb), vec![sym("imm-i"), 7]], fx);
            let st2 = xa_air_opt_loop_good("l.eq", head(tg), vec![sym("imm-i"), 0], tail(tg), fx);
            cons(head(vb), st2)
        }
    }
}

/// Emit dispatch check for one FFI guard `fc` into `(st . seen)`, or nil if an operand cannot materialize.
// local
fn xa_air_opt_loop_ffi_cond1(fc: Val, lp: Val, iv: Val, fx: Val, am: Val, ep: Val, st: Val, seen: Val) -> Val {
    let k = nth(0, fc);
    if al_eq(k, sym("sb")) {
        if seen.contains_key("sb") {
            cons(st, seen)
        } else {
            let sb = xa_air_opt_loop_semit(
                st,
                "lv_sb",
                "i64",
                "l.tc.load",
                vec![vec![sym("imm-type"), "i64"], vec![sym("imm-sym"), "sandbox"]],
                fx
            );
            let st1 = xa_air_opt_loop_good("l.ne", head(sb), vec![sym("imm-i"), 2], tail(sb), fx);
            cons(st1, map_put(seen, "sb", true))
        }
    } else if al_eq(k, sym("fix")) {
        let mw = xa_air_opt_loop_ffi_mat_wp(nth(3, fc), lp, fx, am, st);
        if mw.is_none() {
            None
        } else {
            let key = concat("fx:", head(mw).to_string());
            if seen.contains_key(key) {
                cons(tail(mw), seen)
            } else {
                let tg = xa_air_opt_loop_semit(tail(mw), "lv_ft", "i64", "l.and", vec![head(mw), vec![sym("imm-i"), 7]], fx);
                let st1 = xa_air_opt_loop_good("l.eq", head(tg), vec![sym("imm-i"), 0], tail(tg), fx);
                cons(st1, map_put(seen, key, true))
            }
        }
    } else if al_eq(k, sym("pos")) {
        let mw = xa_air_opt_loop_ffi_mat_wp(nth(3, fc), lp, fx, am, st);
        if mw.is_none() {
            None
        } else {
            let op = (if al_truthy(&(nth(4, fc))) { "l.ge" } else { "l.gt" });
            let key = concat(op, concat(":", head(mw).to_string()));
            if seen.contains_key(key) {
                cons(tail(mw), seen)
            } else {
                cons(
                    xa_air_opt_loop_good(op, head(mw), vec![sym("imm-i"), 0], tail(mw), fx),
                    map_put(seen, key, true)
                )
            }
        }
    } else {
        let mw = xa_air_opt_loop_ffi_mat_wp(nth(3, fc), lp, fx, am, st);
        let sp = nth(0, nth(4, fc));
        let ge_p = nth(1, nth(4, fc));
        let l = nth(0, sp);
        let rs = if (mw.is_none() || (nth(1, l)).is_none()) {
            (if mw.is_none() { None } else { cons(None, tail(mw)[2]) })
        } else {
            xa_air_opt_loop_mat(nth(1, l), lp, fx, am, tail(mw)[2], 0)
        };
        let rt = if rs.is_none() {
            None
        } else {
            xa_air_opt_loop_mat_ts(nth(2, l), lp, fx, am, tail(rs), None)
        };
        if rt.is_none() {
            None
        } else {
            let st0 = vec![tail(mw)[0], tail(mw)[1], tail(rt)];
            let sv = head(rs);
            let s = nth(0, l);
            let bx = al_eq(nth(1, sp), sym("x"));
            let st1 = if sv.is_none() {
                st0
            } else {
                xa_air_opt_loop_good("l.ge", sv, vec![sym("imm-i"), 0], st0, fx)
            };
            let w0 = if sv.is_none() {
                cons(al_vec_ref(ep, (if al_truthy(&(bx)) { 0 } else { 2 })), st1)
            } else {
                xa_air_opt_loop_ovf(
                    "l.mul.ovf",
                    al_vec_ref(ep, (if al_truthy(&(bx)) { 0 } else { 2 })),
                    sv,
                    st1,
                    fx
                )
            };
            let w1 = if sv.is_none() {
                cons(al_vec_ref(ep, (if al_truthy(&(bx)) { 1 } else { 3 })), tail(w0))
            } else {
                xa_air_opt_loop_ovf(
                    "l.mul.ovf",
                    al_vec_ref(ep, (if al_truthy(&(bx)) { 1 } else { 3 })),
                    sv,
                    tail(w0),
                    fx
                )
            };
            let tt = xa_air_opt_loop_tsum(head(rt), None, tail(w1), fx);
            let lo = xa_air_opt_loop_gend(
                head((if (s < 0) { w1 } else { w0 })),
                s,
                head(tt),
                nth(3, l),
                None,
                tail(tt),
                fx
            );
            let hi = xa_air_opt_loop_gend(
                head((if (s < 0) { w0 } else { w1 })),
                s,
                head(tt),
                nth(3, l),
                None,
                tail(lo),
                fx
            );
            let sl = xa_air_opt_loop_ovf("l.add.ovf", head(mw), head(lo), tail(hi), fx);
            let sh = xa_air_opt_loop_ovf("l.add.ovf", head(mw), head(hi), tail(sl), fx);
            let op = (if al_truthy(&(ge_p)) { "l.ge" } else { "l.gt" });
            let st2 = xa_air_opt_loop_good(
                op,
                head(sh),
                vec![sym("imm-i"), 0],
                xa_air_opt_loop_good(op, head(sl), vec![sym("imm-i"), 0], tail(sh), fx),
                fx
            );
            cons(st2, seen)
        }
    }
}

/// Emit dispatch checks for all FFI guards `fcks` into `st`, returning updated state or nil.
pub fn xa_air_opt_loop_ffi_conds(fcks: Val, lp: Val, iv: Val, fx: Val, am: Val, ep: Val, st: Val, seen: Val) -> Val {
    if (fcks.is_none() || st.is_none()) {
        st
    } else {
        let r = xa_air_opt_loop_ffi_cond1(head(fcks), lp, iv, fx, am, ep, st, seen);
        if r.is_none() {
            None
        } else {
            xa_air_opt_loop_ffi_conds(tail(fcks), lp, iv, fx, am, ep, head(r), tail(r))
        }
    }
}

/// True when `args` forwards `ps` unchanged (`((var p0) ... (var pk))`) and (when `uses` is non-nil) every param has
/// at most one operand use.
pub fn xa_air_opt_lv_id_fwd_p(ps: Val, args: Val, uses: Val) -> Val {
    if (ps.is_none() && args.is_none()) {
        true
    } else if (ps.is_none() || args.is_none()) {
        None
    } else if al_truthy(&({
        let pn = xa_air_v_param_name(head(ps));
        if (head(args) == vec![sym("var"), pn]) {
            if uses.is_none() {
                true
            } else {
                {
                    let c = uses.get(pn);
                    (numberp(c) && (c <= 1))
                }
            }
        } else {
            None
        }
    })) {
        xa_air_opt_lv_id_fwd_p(tail(ps), tail(args), uses)
    } else {
        None
    }
}

/// True when any non-entry block has parameters, 0 insts, no attrs, and a `jump` forwarding its params unchanged.
pub fn xa_air_opt_lv_any_tramp_p(blocks: Val, b: Val, nb: Val) -> Val {
    if (b >= nb) {
        None
    } else {
        let blk = al_vec_ref(blocks, b);
        let ps = xa_air_blk_params(blk);
        let term = xa_air_blk_term(blk);
        let targs = (if term.is_none() { None } else { xa_air_term_args(term) });
        if (pairp(ps) &&
            (xa_air_v_ninsts(xa_air_blk_insts(blk)) == 0) &&
            xa_air_blk_attrs(blk).is_none() &&
            (!term.is_none()) &&
            (xa_air_term_op(term).to_string() == "jump") &&
            pairp(targs) &&
            tail(targs).is_none() &&
            al_eq(xa_air_v_op_tag(head(targs)), sym("blk-ref")) &&
            al_truthy(&(xa_air_opt_lv_id_fwd_p(ps, xa_air_v_op_arg2(head(targs)), None)))) {
            true
        } else {
            xa_air_opt_lv_any_tramp_p(blocks, al_wrap((b + 1)), nb)
        }
    }
}

/// Map of back-edge identity jump trampolines `B -> T`.
pub fn xa_air_opt_lv_id_tramps(blocks: Val, b: Val, nb: Val, idom: Val, irr: Val, uses: Val, blkidx: Val, m: Val) -> Val {
    if (b >= nb) {
        m
    } else {
        let blk = al_vec_ref(blocks, b);
        let ps = xa_air_blk_params(blk);
        let term = xa_air_blk_term(blk);
        let targs = (if term.is_none() { None } else { xa_air_term_args(term) });
        let bref = if (pairp(ps) &&
                (!irr.contains_key(b)) &&
                (xa_air_v_ninsts(xa_air_blk_insts(blk)) == 0) &&
                xa_air_blk_attrs(blk).is_none() &&
                (!term.is_none()) &&
                (xa_air_term_op(term).to_string() == "jump") &&
                pairp(targs) &&
                tail(targs).is_none() &&
                al_eq(xa_air_v_op_tag(head(targs)), sym("blk-ref"))) {
            head(targs)
        } else {
            None
        };
        let tn = (if bref.is_none() { None } else { xa_air_v_op_arg1(bref) });
        let ti = (if tn.is_none() { None } else { blkidx.get(tn) });
        xa_air_opt_lv_id_tramps(blocks, al_wrap((b + 1)), nb, idom, irr, uses, blkidx, if (numberp(ti) &&
                (!(ti == b)) &&
                al_truthy(&(xa_air_v_dom_p(ti, b, idom))) &&
                al_truthy(&(xa_air_opt_lv_id_fwd_p(ps, xa_air_v_op_arg2(bref), uses)))) {
            map_put(m, xa_air_blk_name(blk), tn)
        } else {
            m
        })
    }
}

/// Follows trampoline chains in `tm` from `nm` up to `left` steps; returns nil if a cycle or step cap is hit.
pub fn xa_air_opt_lv_tramp_tgt(nm: Val, tm: Val, seen: Val, left: i64) -> Val {
    let nx = tm.get(nm);
    if nx.is_none() {
        nm
    } else if ((left <= 0) || seen.contains_key(nx)) {
        None
    } else {
        xa_air_opt_lv_tramp_tgt(nx, tm, map_put(seen, nm, true), al_wrap((left - 1)))
    }
}

/// Resolves every key `ks` of `tm` to its final target, dropping any cycle or self-mapping entry.
pub fn xa_air_opt_lv_tramp_res(ks: Val, tm: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let t1 = xa_air_opt_lv_tramp_tgt(head(ks), tm, map_put(HashMap::new(), head(ks), true), 16);
        xa_air_opt_lv_tramp_res(tail(ks), tm, (if (t1.is_none() || (t1 == head(ks))) { acc } else { map_put(acc, head(ks), t1) }))
    }
}

/// Retargets terminators of `blocks[b..nb-1]` through trampoline map `tm`.
pub fn xa_air_opt_lv_tramp_rw(blocks: Val, b: Val, nb: Val, tm: Val, acc: Val) -> Val {
    if (b >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        xa_air_opt_lv_tramp_rw(blocks, al_wrap((b + 1)), nb, tm, cons(xa_air_opt_loop_retarget(al_vec_ref(blocks, b), tm, None, None), acc))
    }
}

/// Collapses back-edge parameterized identity jump trampolines (merged-latch forwarders left by loop BCE).
pub fn xa_air_opt_lv_id_tramp_fn(fn_: Val) -> Val {
    let b0 = xa_air_fn_blocks(fn_);
    let n0 = (if vecp(b0) { b0.len() } else { 0 });
    if ((n0 < 3) ||
        (n0 > 600) ||
        (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) ||
        (!(al_truthy(&(xa_air_opt_lv_any_tramp_p(b0, 1, n0)))))) {
        fn_
    } else {
        let pr0 = xa_air_opt_prune_unreachable_core(b0, xa_air_fn_blkidx(fn_));
        let f0 = (if al_truthy(&(nth(2, pr0))) { xa_air_opt_rebuild_fn(fn_, head(pr0)) } else { fn_ });
        let blks = xa_air_fn_blocks(f0);
        let nb = blks.len();
        let bi = xa_air_fn_blkidx(f0);
        let cfg = xa_air_pwf_cfg(blks, 0, nb, bi, HashMap::new(), HashMap::new());
        let idom = nth(2, xa_air_opt_blks_pri(blks, bi));
        let tm0 = xa_air_opt_lv_id_tramps(blks, 1, nb, idom, tail(cfg), xa_air_pwf_uses(blks, 0, nb, HashMap::new()), bi, HashMap::new());
        let tm = if (tm0.len() == 0) {
            tm0
        } else {
            xa_air_opt_lv_tramp_res(map_keys(tm0), tm0, HashMap::new())
        };
        if (tm.len() == 0) {
            fn_
        } else {
            let f1 = xa_air_opt_rebuild_fn(f0, xa_air_opt_lv_tramp_rw(blks, 0, nb, tm, None));
            let pr1 = xa_air_opt_prune_unreachable_core(xa_air_fn_blocks(f1), xa_air_fn_blkidx(f1));
            let f2 = (if al_truthy(&(nth(2, pr1))) { xa_air_opt_rebuild_fn(f1, head(pr1)) } else { f1 });
            if al_truthy(&(xa_air_opt_loop_fn_ok_p(f2))) {
                f2
            } else {
                fn_
            }
        }
    }
}

/// Emit a `(vec f64 2)` tree `nd` inside the loop body, memoizing loads in `ms[2]`: `(op . ms)`.
// local
fn xa_air_opt_lv_fr_emit_tree(nd: Val, off: Val, lmap: Val, smap: Val, vty: Val, ms: Val, fx: Val) -> Val {
    let tg = head(nd);
    if al_eq(tg, sym("sc")) {
        cons(smap.get((nth(1, nd)).to_string()), ms)
    } else if al_eq(tg, sym("ld")) {
        let k = (cons(nth(1, nd), nth(2, nd))).to_string();
        if ms[2].contains_key(k) {
            cons(ms[2].get(k), ms)
        } else {
            let ent = lmap.get(k);
            let bo = if tail(ent).is_none() {
                cons(off, ms)
            } else {
                xa_air_opt_loop_emit(ms, "lv_lo", "i64", "l.add", vec![off, tail(ent)], fx)
            };
            let ld = xa_air_opt_loop_emit(
                tail(bo),
                "lv_vl",
                vty,
                "v.load",
                vec![vec![sym("imm-type"), vty], head(ent), head(bo)],
                fx
            );
            cons(head(ld), vec![tail(ld)[0], tail(ld)[1], map_put(tail(ld)[2], k, head(ld))])
        }
    } else {
        xa_air_opt_lv_fr_emit_op(nd, off, lmap, smap, vty, ms, fx)
    }
}

/// Arithmetic node emitter for `xa-air-opt-lv-fr-emit-tree` (mutual helper, zero non-tail self-recursion).
// local
fn xa_air_opt_lv_fr_emit_op(nd: Val, off: Val, lmap: Val, smap: Val, vty: Val, ms: Val, fx: Val) -> Val {
    let tg = head(nd);
    if al_eq(tg, sym("un")) {
        let rx = xa_air_opt_lv_fr_emit_tree(nth(2, nd), off, lmap, smap, vty, ms, fx);
        xa_air_opt_loop_emit(tail(rx), "lv_vo", vty, nth(1, nd), vec![head(rx)], fx)
    } else if al_eq(tg, sym("bin")) {
        let rx = xa_air_opt_lv_fr_emit_tree(nth(2, nd), off, lmap, smap, vty, ms, fx);
        let ry = xa_air_opt_lv_fr_emit_tree(nth(3, nd), off, lmap, smap, vty, tail(rx), fx);
        xa_air_opt_loop_emit(tail(ry), "lv_vo", vty, nth(1, nd), vec![head(rx), head(ry)], fx)
    } else {
        let rx = xa_air_opt_lv_fr_emit_tree(nth(1, nd), off, lmap, smap, vty, ms, fx);
        let ry = xa_air_opt_lv_fr_emit_tree(nth(2, nd), off, lmap, smap, vty, tail(rx), fx);
        let rz = xa_air_opt_lv_fr_emit_tree(nth(3, nd), off, lmap, smap, vty, tail(ry), fx);
        xa_air_opt_loop_emit(tail(rz), "lv_vf", vty, "v.fma", vec![head(rx), head(ry), head(rz)], fx)
    }
}

/// Preheader init & bit-equality guards for Mode A pairs `prs`: `(list conds vinits ms)`.
// local
fn xa_air_opt_lv_fr_a_inits(prs: Val, dps: Val, vty: Val, conds: Val, vinits: Val, ms: Val, fx: Val) -> Val {
    if prs.is_none() {
        vec![conds, reverse(vinits), ms]
    } else {
        let a0 = nth(nth(0, head(prs)), dps);
        let a1 = nth(nth(1, head(prs)), dps);
        let b0 = xa_air_opt_loop_emit(ms, "lv_b0", "i64", "l.bitcast", vec![vec![sym("imm-type"), "i64"], a0], fx);
        let b1 = xa_air_opt_loop_emit(
            tail(b0),
            "lv_b1",
            "i64",
            "l.bitcast",
            vec![vec![sym("imm-type"), "i64"], a1],
            fx
        );
        let eq = xa_air_opt_loop_emit(tail(b1), "lv_eq", "b1", "l.eq", vec![head(b0), head(b1)], fx);
        let vi = xa_air_opt_loop_emit(
            tail(eq),
            "lv_vi",
            vty,
            "v.broadcast",
            vec![vec![sym("imm-type"), vty], a0],
            fx
        );
        xa_air_opt_lv_fr_a_inits(tail(prs), dps, vty, cons(head(eq), conds), cons(head(vi), vinits), tail(vi), fx)
    }
}

/// Emit Mode A body updates for pairs `prs` over vector acc vars `evars`: `(rev-new-vas . ms)`.
// local
fn xa_air_opt_lv_fr_a_steps(prs: Val, evars: Val, off: Val, lmap: Val, smap: Val, vty: Val, ms: Val, fx: Val, acc: Val) -> Val {
    if prs.is_none() {
        cons(reverse(acc), ms)
    } else {
        let u = nth(2, head(prs));
        let va = head(evars);
        let r = if al_eq(head(u), sym("ufma")) {
            {
                let rx = xa_air_opt_lv_fr_emit_tree(nth(1, u), off, lmap, smap, vty, ms, fx);
                let ry = xa_air_opt_lv_fr_emit_tree(nth(2, u), off, lmap, smap, vty, tail(rx), fx);
                xa_air_opt_loop_emit(tail(ry), "lv_va", vty, "v.fma", vec![head(rx), head(ry), va], fx)
            }
        } else {
            {
                let rt = xa_air_opt_lv_fr_emit_tree(nth(3, u), off, lmap, smap, vty, ms, fx);
                let as_ = (if al_truthy(&(nth(2, u))) { vec![va, head(rt)] } else { vec![head(rt), va] });
                xa_air_opt_loop_emit(tail(rt), "lv_va", vty, nth(1, u), as_, fx)
            }
        };
        xa_air_opt_lv_fr_a_steps(tail(prs), tail(evars), off, lmap, smap, vty, tail(r), fx, cons(head(r), acc))
    }
}

/// Emit Mode B body updates (exact lane 0 then lane 1 fold) for `bspecs`: `(hvars' . ms)`.
// local
fn xa_air_opt_lv_fr_b_steps(bspecs: Val, hvars: Val, off: Val, lmap: Val, smap: Val, vty: Val, ms: Val, fx: Val) -> Val {
    if bspecs.is_none() {
        cons(hvars, ms)
    } else {
        let sp = head(bspecs);
        let k = nth(0, sp);
        let sop = nth(1, sp);
        let af = nth(2, sp);
        let ak = nth(k, hvars);
        let rt = xa_air_opt_lv_fr_emit_tree(nth(3, sp), off, lmap, smap, vty, ms, fx);
        let e0 = xa_air_opt_loop_emit(
            tail(rt),
            "lv_e0",
            "f64",
            "v.extract",
            vec![vec![sym("imm-type"), "f64"], head(rt), vec![sym("imm-i"), 0]],
            fx
        );
        let e1 = xa_air_opt_loop_emit(
            tail(e0),
            "lv_e1",
            "f64",
            "v.extract",
            vec![vec![sym("imm-type"), "f64"], head(rt), vec![sym("imm-i"), 1]],
            fx
        );
        let a1 = xa_air_opt_loop_emit(
            tail(e1),
            "lv_a1",
            "f64",
            sop,
            (if al_truthy(&(af)) { vec![ak, head(e0)] } else { vec![head(e0), ak] }),
            fx
        );
        let a2 = xa_air_opt_loop_emit(
            tail(a1),
            "lv_a2",
            "f64",
            sop,
            (if al_truthy(&(af)) { vec![head(a1), head(e1)] } else { vec![head(e1), head(a1)] }),
            fx
        );
        xa_air_opt_lv_fr_b_steps(tail(bspecs), xa_air_opt_lv_set_nth(hvars, k, head(a2), 0, None), off, lmap, smap, vty, tail(a2), fx)
    }
}

/// Set every cache index in `cidxs` of `hvs` to `nl`.
// local
fn xa_air_opt_lv_fr_zero_caches(cidxs: Val, hvs: Val, nl: Val) -> Val {
    if cidxs.is_none() {
        hvs
    } else {
        xa_air_opt_lv_fr_zero_caches(tail(cidxs), xa_air_opt_lv_set_nth(hvs, head(cidxs), nl, 0, None), nl)
    }
}

/// Extract lanes 0 and 1 of each Mode A exit vector acc `evars` into `hvs`: `(hvs' . ms)`.
// local
fn xa_air_opt_lv_fr_a_ex(prs: Val, evars: Val, hvs: Val, ms: Val, fx: Val) -> Val {
    if prs.is_none() {
        cons(hvs, ms)
    } else {
        let p = head(prs);
        let e0 = xa_air_opt_loop_emit(
            ms,
            "lv_x0",
            "f64",
            "v.extract",
            vec![vec![sym("imm-type"), "f64"], head(evars), vec![sym("imm-i"), 0]],
            fx
        );
        let e1 = xa_air_opt_loop_emit(
            tail(e0),
            "lv_x1",
            "f64",
            "v.extract",
            vec![vec![sym("imm-type"), "f64"], head(evars), vec![sym("imm-i"), 1]],
            fx
        );
        let h1 = xa_air_opt_lv_set_nth(
            xa_air_opt_lv_set_nth(hvs, nth(0, p), head(e0), 0, None),
            nth(1, p),
            head(e1),
            0,
            None
        );
        xa_air_opt_lv_fr_a_ex(tail(prs), tail(evars), h1, tail(e1), fx)
    }
}

/// Allocate fresh `(name (vec f64 2))` header params for Mode A pairs: `(eps . taken)`.
// local
fn xa_air_opt_lv_fr_eps(prs: Val, vty: Val, fx: Val, taken: Val, acc: Val) -> Val {
    if prs.is_none() {
        cons(reverse(acc), taken)
    } else {
        let nm = xa_air_opt_licm_fresh("lv_va", "_", 0, fx[2], taken);
        xa_air_opt_lv_fr_eps(tail(prs), vty, fx, map_put(taken, nm, true), cons(vec![nm, vty], acc))
    }
}

/// Emit Mode A or Mode B `(vec f64 2)` reduction loop with D1 trip-count fast filter and optional 2x body unroll (4 elems/iter).
// local
fn xa_air_opt_lv_fr_emit(fn_: Val, fx: Val, lp: Val, iv: Val, mode: Val, specs: Val, cidxs: Val, lds: Val, scs: Val, nacc: i64) -> Val {
    let vty = vec![sym("vec"), "f64", 2];
    let unit = (if al_truthy(&(iv[2])) { 8 } else { 1 });
    let dk = xa_air_opt_loop_disp(lp, fx, HashMap::new());
    let u2 = ((xa_list_len(lds) <= 4) && (nacc <= 2));
    let ve = (if al_truthy(&(u2)) { 4 } else { 2 });
    let min_e = (if al_eq(mode, sym("b")) { 32 } else { 16 });
    let am = dk[2];
    let b0 = xa_air_opt_loop_b0(iv, dk, xa_air_opt_loop_ms(dk[3]), fx);
    let ml = xa_air_opt_loop_mat(iv[4], lp, fx, am, tail(b0), 0);
    let vl = if ml.is_none() {
        None
    } else {
        xa_air_opt_loop_emit2(
            tail(ml),
            "lv_vl",
            "i64",
            "lv_vo",
            "b1",
            "l.sub.ovf",
            vec![head(ml), vec![sym("imm-i"), al_wrap((ve * unit))]],
            fx
        )
    };
    let ml2 = if vl.is_none() {
        None
    } else {
        xa_air_opt_loop_emit2(
            nth(2, vl),
            "lv_ml",
            "i64",
            "lv_mo",
            "b1",
            "l.sub.ovf",
            vec![head(ml), vec![sym("imm-i"), al_wrap((min_e * unit))]],
            fx
        )
    };
    let nf1 = if ml2.is_none() {
        None
    } else {
        xa_air_opt_lv_u_noflags(vec![nth(1, vl), nth(1, ml2)], nth(2, ml2), fx, None)
    };
    let c1 = if nf1.is_none() {
        None
    } else {
        xa_air_opt_loop_emit(tail(nf1), "lv_ge", "b1", "l.le", vec![head(b0), nth(0, ml2)], fx)
    };
    let a1 = (if c1.is_none() { None } else { xa_air_opt_loop_all(cons(head(c1), head(nf1)), tail(c1), fx) });
    let hl = if a1.is_none() {
        None
    } else {
        xa_air_opt_loop_emit(
            xa_air_opt_loop_ms(tail(a1)[1]),
            "lv_hl",
            "i64",
            "l.add",
            vec![nth(0, vl), vec![sym("imm-i"), al_wrap((al_wrap((ve - 1)) * unit))]],
            fx
        )
    };
    let cl = if hl.is_none() {
        None
    } else {
        xa_air_opt_lv_fr_chk_lds(lds, head(b0), head(hl), iv, lp, fx, am, None, HashMap::new(), tail(hl))
    };
    let sb = if cl.is_none() {
        None
    } else {
        xa_air_opt_lv_fr_bcast(scs, vty, lp, fx, am, HashMap::new(), nth(2, cl))
    };
    if sb.is_none() {
        None
    } else {
        let dps = xa_air_opt_loop_param_vars(dk[1], None);
        let ai = if al_eq(mode, sym("a")) {
            xa_air_opt_lv_fr_a_inits(specs, dps, vty, nth(0, cl), None, tail(sb), fx)
        } else {
            vec![nth(0, cl), None, tail(sb)]
        };
        let all = xa_air_opt_loop_all(nth(0, ai), nth(2, ai), fx);
        let tk0 = tail(all)[1];
        let need_ex = (al_eq(mode, sym("a")) || pairp(cidxs));
        let d2_nm = xa_air_opt_loop_fresh_blk(lp[5], "_lve", 0, fx[1], tk0);
        let vb_nm = xa_air_opt_loop_fresh_blk(lp[5], "_vb", 0, fx[1], map_put(tk0, d2_nm, true));
        let ve_nm = if al_truthy(&(need_ex)) {
            xa_air_opt_loop_fresh_blk(lp[5], "_ve", 0, fx[1], map_put(map_put(tk0, d2_nm, true), vb_nm, true))
        } else {
            None
        };
        let tk1 = if al_truthy(&(need_ex)) {
            map_put(map_put(map_put(tk0, d2_nm, true), vb_nm, true), ve_nm, true)
        } else {
            map_put(map_put(tk0, d2_nm, true), vb_nm, true)
        };
        let epr = if al_eq(mode, sym("a")) {
            xa_air_opt_lv_fr_eps(specs, vty, fx, tk1, None)
        } else {
            cons(None, tk1)
        };
        let vh = xa_air_opt_lv_mk_vhdr(lp, iv, fx, nth(0, vl), head(epr), vb_nm, ve_nm, tail(epr));
        let off = xa_air_opt_lv_byte_off(nth(4, vh), iv, 8, 11, xa_air_opt_loop_ms(nth(5, vh)), fx);
        let st1 = if al_eq(mode, sym("a")) {
            xa_air_opt_lv_fr_a_steps(specs, nth(3, vh), head(off), nth(1, cl), head(sb), vty, tail(off), fx, None)
        } else {
            xa_air_opt_lv_fr_b_steps(specs, nth(2, vh), head(off), nth(1, cl), head(sb), vty, tail(off), fx)
        };
        let st = if (!al_truthy(&(u2))) {
            st1
        } else {
            {
                let m1 = vec![tail(st1)[0], tail(st1)[1], HashMap::new()];
                let o2 = xa_air_opt_loop_emit(m1, "lv_o2", "i64", "l.add", vec![head(off), vec![sym("imm-i"), 16]], fx);
                if al_eq(mode, sym("a")) {
                    xa_air_opt_lv_fr_a_steps(specs, head(st1), head(o2), nth(1, cl), head(sb), vty, tail(o2), fx, None)
                } else {
                    xa_air_opt_lv_fr_b_steps(specs, head(st1), head(o2), nth(1, cl), head(sb), vty, tail(o2), fx)
                }
            }
        };
        let in_ = xa_air_opt_lv_step_iv(
            nth(4, vh),
            iv,
            (if al_eq(mode, sym("a")) { (if al_truthy(&(u2)) { 2 } else { 1 }) } else { (if al_truthy(&(u2)) { 4 } else { 2 }) }),
            tail(st),
            fx
        );
        let jargs = if al_eq(mode, sym("a")) {
            append(xa_air_opt_lv_set_nth(nth(2, vh), iv[0], head(in_), 0, None), head(st))
        } else {
            xa_air_opt_lv_set_nth(head(st), iv[0], head(in_), 0, None)
        };
        let vbody = xa_air_mk_blk(
            -1,
            vb_nm,
            None,
            xa_air_list_to_vec(reverse(tail(in_)[0])),
            xa_air_opt_loop_jump(vec![sym("blk-ref"), nth(1, vh), jargs]),
            None
        );
        let vexit = if (!al_truthy(&(need_ex))) {
            None
        } else {
            xa_air_opt_lv_fr_mk_exit(ve_nm, lp, mode, specs, cidxs, vty, fx, tail(in_)[1])
        };
        let href = vec![sym("blk-ref"), lp[5], dps];
        let dblk = xa_air_opt_loop_disp_blk(
            dk,
            tail(a1),
            xa_air_mk_term("br", vec![head(a1), vec![sym("blk-ref"), d2_nm, None], href], None, None)
        );
        let d2blk = xa_air_mk_blk(
            -1,
            d2_nm,
            None,
            xa_air_list_to_vec(reverse(tail(all)[0])),
            xa_air_mk_term(
                "br",
                vec![head(all), vec![sym("blk-ref"), nth(1, vh), append(dps, nth(1, ai))], href],
                None,
                None
            ),
            None
        );
        let nblks = if al_truthy(&(need_ex)) {
            vec![dblk, d2blk, nth(0, vh), vbody, vexit]
        } else {
            vec![dblk, d2blk, nth(0, vh), vbody]
        };
        cons(xa_air_opt_loop_assemble(fn_, fx, lp, HashMap::new(), nblks, dk[0]), nth(1, vh))
    }
}

/// Build exit block `ve-nm` for Mode A (extract paired lanes) and/or lazy-rebox caches (reset `cidxs` to `nil`).
// local
fn xa_air_opt_lv_fr_mk_exit(ve_nm: Val, lp: Val, mode: Val, specs: Val, cidxs: Val, vty: Val, fx: Val, taken: Val) -> Val {
    let hps = xa_air_blk_params(al_vec_ref(fx[0], lp[0]));
    let rn = xa_air_opt_loop_name_vals(hps, fx, HashMap::new(), taken);
    let eps0 = xa_air_opt_loop_ren_params(hps, head(rn), None);
    let hvs0 = xa_air_opt_loop_param_vars(eps0, None);
    let epr = if al_eq(mode, sym("a")) {
        xa_air_opt_lv_fr_eps(specs, vty, fx, tail(rn), None)
    } else {
        cons(None, tail(rn))
    };
    let ms0 = xa_air_opt_loop_ms(tail(epr));
    let ex1 = if al_eq(mode, sym("a")) {
        xa_air_opt_lv_fr_a_ex(specs, xa_air_opt_loop_param_vars(head(epr), None), hvs0, ms0, fx)
    } else {
        cons(hvs0, ms0)
    };
    let nl = if pairp(cidxs) {
        xa_air_opt_loop_emit(tail(ex1), "lv_nl", "val", "h.const", vec![vec![sym("imm-nil")]], fx)
    } else {
        cons(None, tail(ex1))
    };
    let hvs2 = if pairp(cidxs) {
        xa_air_opt_lv_fr_zero_caches(cidxs, head(ex1), head(nl))
    } else {
        head(ex1)
    };
    xa_air_mk_blk(
        -1,
        ve_nm,
        append(eps0, head(epr)),
        xa_air_list_to_vec(reverse(tail(nl)[0])),
        xa_air_opt_loop_jump(vec![sym("blk-ref"), lp[5], hvs2]),
        None
    )
}

/// Collect all expression trees from Mode A pairs or Mode B specs for `xa-air-opt-lv-fr-scan`.
// local
fn xa_air_opt_lv_fr_trees(mode: Val, specs: Val, acc: Val) -> Val {
    if specs.is_none() {
        acc
    } else if al_eq(mode, sym("a")) {
        let u = nth(2, head(specs));
        xa_air_opt_lv_fr_trees(mode, tail(specs), if al_eq(head(u), sym("ufma")) {
            cons(nth(1, u), cons(nth(2, u), acc))
        } else {
            cons(nth(3, u), acc)
        })
    } else {
        xa_air_opt_lv_fr_trees(mode, tail(specs), cons(nth(3, head(specs)), acc))
    }
}

/// Count loads in `lds` carrying non-empty invariant offset addends (`invs`).
// local
fn xa_air_opt_lv_fr_noffs(lds: Val, n: i64) -> Val {
    if lds.is_none() {
        n
    } else {
        xa_air_opt_lv_fr_noffs(tail(lds), (if pairp(tail(head(lds))) { al_wrap((n + 1)) } else { n }))
    }
}

/// Try bit-exact `(vec f64 2)` reduction vectorization (Mode A: 2x-unrolled paired accs; Mode B: `2..4` acc term SIMD).
pub fn xa_air_opt_lv_try_f64_red(fn_: Val, fx: Val, lp: Val, iv: Val) -> Val {
    let blocks = fx[0];
    let bids = lp[2];
    let unit = (if al_truthy(&(iv[2])) { 8 } else { 1 });
    let mode = (if (iv[5] == al_wrap((2 * unit))) { sym("a") } else { (if (iv[5] == unit) { sym("b") } else { None }) });
    let tbid = fx[1].get(nth(1, iv[6]));
    let tblk = if ((!mode.is_none()) && (xa_list_len(bids) == 2) && numberp(tbid)) {
        al_vec_ref(blocks, tbid)
    } else {
        None
    };
    let mc = if ((!tblk.is_none()) && al_truthy(&(xa_air_opt_lv_pure_blk_p(tblk)))) {
        xa_air_opt_lv_mem_counts(xa_air_blk_insts(tblk), 0, xa_air_blk_insts(tblk).len(), 0, 0)
    } else {
        None
    };
    if (!(pairp(mc) && (head(mc) >= 1) && (tail(mc) == 0))) {
        None
    } else {
        let hps = xa_air_blk_params(al_vec_ref(blocks, lp[0]));
        let cmap = xa_air_opt_lv_mv_cache_map(lp, iv, fx);
        let pr = xa_air_opt_lv_fr_params(hps, 0, iv, lp, cmap, fx, None, None);
        let accs = (if pr.is_none() { None } else { head(pr) });
        let nacc = xa_list_len(accs);
        if (pr.is_none() || (nacc < 2) || (nacc > 4)) {
            None
        } else if al_eq(mode, sym("a")) {
            let sp = if ((nacc == 2) || (nacc == 4)) {
                xa_air_opt_lv_fr_split_a(accs, hps, lp, iv, fx, None, None)
            } else {
                None
            };
            let prs = if (pairp(sp) && (xa_list_len(head(sp)) == xa_list_len(tail(sp)))) {
                xa_air_opt_lv_fr_pair_a(head(sp), tail(sp), HashMap::new(), None)
            } else {
                None
            };
            let sc = if pairp(prs) {
                xa_air_opt_lv_fr_scan(xa_air_opt_lv_fr_trees(sym("a"), prs, None), None, None, None, 0)
            } else {
                None
            };
            if (pairp(sc) &&
                (xa_list_len(nth(0, sc)) >= 1) &&
                (xa_list_len(nth(0, sc)) <= 5) &&
                (xa_list_len(nth(1, sc)) <= 6)) {
                xa_air_opt_lv_fr_emit(fn_, fx, lp, iv, sym("a"), prs, tail(pr), nth(0, sc), nth(1, sc), nacc)
            } else {
                None
            }
        } else {
            let bs = xa_air_opt_lv_fr_match_b(accs, hps, lp, iv, fx, None);
            let sc = if pairp(bs) {
                xa_air_opt_lv_fr_scan(xa_air_opt_lv_fr_trees(sym("b"), bs, None), None, None, None, 0)
            } else {
                None
            };
            let nlds = (if pairp(sc) { xa_list_len(nth(0, sc)) } else { 0 });
            let noffs = (if pairp(sc) { xa_air_opt_lv_fr_noffs(nth(0, sc), 0) } else { 0 });
            if (pairp(sc) &&
                (al_wrap((nlds + nth(3, sc))) > al_wrap((noffs + nacc))) &&
                (nlds >= 1) &&
                (nlds <= 5) &&
                (xa_list_len(nth(1, sc)) <= 4)) {
                xa_air_opt_lv_fr_emit(fn_, fx, lp, iv, sym("b"), bs, tail(pr), nth(0, sc), nth(1, sc), nacc)
            } else {
                None
            }
        }
    }
}

/// True when a cache `l.select` with condition `cond-op` and new/nil on true arm iff `arm-t` matches `ula` of `unm`.
pub fn xa_air_opt_lv_cache_sel_match_p(cond_op: Val, arm_t: Val, fv_or_nil: Val, unm: Val, ula: Val, fx: Val) -> Val {
    let uop = xa_air_opt_loop_def_op(ula, fx);
    let uas = xa_air_opt_loop_def_args(ula, fx);
    let uv = vec![sym("var"), unm];
    if ((uop == "l.select") && (xa_list_len(uas) == 3) && (nth(0, uas) == cond_op)) {
        if al_truthy(&(arm_t)) {
            ((nth(2, uas) == uv) && (fv_or_nil.is_none() || (nth(1, uas) == fv_or_nil)))
        } else {
            ((nth(1, uas) == uv) && (fv_or_nil.is_none() || (nth(2, uas) == fv_or_nil)))
        }
    } else if (((uop == "l.fmin") || (uop == "l.fmax")) &&
        (xa_list_len(uas) == 2) &&
        (nth(1, uas) == uv) &&
        (fv_or_nil.is_none() || (nth(0, uas) == fv_or_nil)) &&
        (xa_air_opt_loop_def_op(cond_op, fx) == "l.fcmp")) {
        let fa = xa_air_opt_loop_def_args(cond_op, fx);
        let cc = if ((xa_list_len(fa) == 3) && pairp(nth(0, fa)) && al_eq(head(nth(0, fa)), sym("imm-sym"))) {
            (nth(1, nth(0, fa))).to_string()
        } else {
            None
        };
        let vop = (if (uop == "l.fmin") { "v.min" } else { "v.max" });
        (
            ((cc == "olt") || (cc == "ogt")) &&
            (xa_air_opt_lv_mm_dir(cc, nth(1, fa), nth(2, fa), nth(0, uas), uv, arm_t) == cons(vop, None))
        )
    } else {
        None
    }
}

/// True when `la` resets cache `cnm` (3 total uses) to `nil` on the exact min/max update condition of `uidx`.
pub fn xa_air_opt_lv_fmm_cache_la_ok_p(la: Val, cnm: Val, uidx: i64, lp: Val, fx: Val) -> Val {
    let blocks = fx[0];
    let hps = xa_air_blk_params(al_vec_ref(blocks, lp[0]));
    let as_ = if (xa_air_opt_loop_def_op(la, fx) == "l.select") {
        xa_air_opt_loop_def_args(la, fx)
    } else {
        None
    };
    let cv = vec![sym("var"), cnm];
    let nl_t = (
        (xa_list_len(as_) == 3) &&
        (
            (nth(2, as_) == cv) &&
            (
                (xa_air_opt_loop_def_op(nth(1, as_), fx) == "h.const") &&
                (xa_air_opt_loop_def_args(nth(1, as_), fx) == vec![vec![sym("imm-nil")]])
            )
        )
    );
    let nl_f = (
        (xa_list_len(as_) == 3) &&
        (
            (nth(1, as_) == cv) &&
            (
                (xa_air_opt_loop_def_op(nth(2, as_), fx) == "h.const") &&
                (xa_air_opt_loop_def_args(nth(2, as_), fx) == vec![vec![sym("imm-nil")]])
            )
        )
    );
    if al_truthy(&((if al_truthy(&(nl_t)) { nl_t } else { nl_f }))) {
        if (xa_air_opt_lv_var_uses(blocks, 0, blocks.len(), cv, 0) == 3) {
            xa_air_opt_lv_cache_sel_match_p(nth(0, as_), nl_t, None, nth(0, nth(uidx, hps)), nth(uidx, lp[6]), fx)
        } else {
            None
        }
    } else {
        None
    }
}

/// True when every `(cidx . uidx)` pair in `cidxs` targets a matched accumulator `uidx` in `items`.
pub fn xa_air_opt_lv_fmm_cidxs_ok_p(cidxs: Val, items: Val) -> Val {
    if cidxs.is_none() {
        true
    } else {
        if al_truthy(&(xa_air_opt_lv_fmm_has_uidx_p(tail(head(cidxs)), items))) {
            xa_air_opt_lv_fmm_cidxs_ok_p(tail(cidxs), items)
        } else {
            None
        }
    }
}

/// True when accumulator index `uidx` appears in Family 5 `items`.
// local
fn xa_air_opt_lv_fmm_has_uidx_p(uidx: i64, items: Val) -> Val {
    if pairp(items) {
        if (nth(2, head(items)) == uidx) {
            true
        } else {
            xa_air_opt_lv_fmm_has_uidx_p(uidx, tail(items))
        }
    } else {
        None
    }
}

