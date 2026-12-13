// [Alien pure view (rust) | 93 fns, 0 structs | 0 effectful]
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
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Analysis AV of operand o at the block defining-or-using name bn (via the current ref analysis an).
pub fn xa_be_leaf_rw_av(an: Val, bn: Val, o: Val) -> Val {
    let bi = xa_be_leaf_iv_bidx(an, bn);
    if bi.is_none() {
        xa_be_leaf_iv_top()
    } else {
        xa_be_leaf_iv_at(an, bi, o)
    }
}

/// Cold reread instruction of an R3 cold block `cb`: either `((call.rt ...))` or `((= c (h.const (i k))) (call.rt ... c))`
/// where the cold-sunk pure fixnum offset constant `c` is used solely as the call's offset operand.
pub fn xa_be_leaf_rw_r3_cold_call(ref_: Val, cb: Val) -> Val {
    let ci = if (al_truthy(&(cb)) && al_truthy(&(xa_be_leaf_rw_cold_p(cb)))) {
        xa_be_leaf_rb_insts(cb)
    } else {
        None
    };
    if (pairp(ci) && tail(ci).is_none() && (xa_list_len(xa_air_inst_args(head(ci))) == 3)) {
        head(ci)
    } else if (pairp(ci) && pairp(tail(ci)) && tail(tail(ci)).is_none()) {
        let c0 = head(ci);
        let call = nth(1, ci);
        let ds = xa_air_inst_dsts(c0);
        let cn = (if (pairp(ds) && tail(ds).is_none()) { xa_air_v_dst_name(head(ds)) } else { None });
        let a0 = (if (xa_be_leaf_rw_op(c0) == "h.const") { xa_be_leaf_rw_arg(c0, 0) } else { None });
        if (al_truthy(&(cn)) &&
            (xa_list_len(xa_air_inst_args(c0)) == 1) &&
            pairp(a0) &&
            al_eq(head(a0), sym("imm-i")) &&
            numberp(nth(1, a0)) &&
            al_truthy(&(xa_be_leaf_iv_fix_p(nth(1, a0)))) &&
            (xa_list_len(xa_air_inst_args(call)) == 3) &&
            al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(call, 2), cn))) &&
            (xa_be_leaf_rw_nuses(ref_, cn) == 1)) {
            call
        } else {
            None
        }
    } else {
        None
    }
}

/// Match the R3 transaction at join block jn: `(L O C sym w ld lb fits-names pv offv)` or nil.
pub fn xa_be_leaf_rw_r3_match(ref_: Val, jn: Val) -> Val {
    let jb = xa_be_leaf_rw_blk(ref_, jn);
    let rs = (if al_truthy(&(jb)) { xa_be_leaf_rw_refs_to(ref_, jn) } else { None });
    let two = if al_truthy(&(jb)) {
        ((xa_list_len(xa_be_leaf_rb_params(jb)) == 1) && (xa_list_len(rs) == 2))
    } else {
        None
    };
    let c1 = (if al_truthy(&(two)) { xa_be_leaf_rw_blk(ref_, nth(0, head(rs))) } else { None });
    let cold_first = (if al_truthy(&(c1)) { xa_be_leaf_rw_cold_p(c1) } else { None });
    let cn = if al_truthy(&(two)) {
        nth(0, (if al_truthy(&(cold_first)) { head(rs) } else { nth(1, rs) }))
    } else {
        None
    };
    let on = if al_truthy(&(two)) {
        nth(0, (if al_truthy(&(cold_first)) { nth(1, rs) } else { head(rs) }))
    } else {
        None
    };
    let cb = (if al_truthy(&(cn)) { xa_be_leaf_rw_blk(ref_, cn) } else { None });
    let call = xa_be_leaf_rw_r3_cold_call(ref_, cb);
    let sym_2 = (if al_truthy(&(call)) { xa_be_leaf_rw_rt_sym(call) } else { "" });
    let crs = (if al_truthy(&(cn)) { xa_be_leaf_rw_refs_to(ref_, cn) } else { None });
    let ln = if (pairp(crs) && tail(crs).is_none() && (nth(1, head(crs)) == 2)) {
        nth(0, head(crs))
    } else {
        None
    };
    if (al_truthy(&(ln)) &&
        al_truthy(&(call)) &&
        ((sym_2 == "rt_ffi_read_i64") || (sym_2 == "rt_ffi_read_u64_be")) &&
        al_truthy(&(xa_be_leaf_rw_single_entry_p(ref_, on, ln, 1))) &&
        al_truthy(&(xa_be_leaf_rw_single_entry_p(ref_, cn, ln, 2))) &&
        (xa_be_leaf_rw_jump_tgt(xa_be_leaf_rb_term(cb), xa_be_leaf_rw_d0(call)) == jn)) {
        xa_be_leaf_rw_r3_match_load(ref_, jn, ln, on, cn, sym_2, call)
    } else {
        None
    }
}

/// Match the load block ln, the exact pure `ffok_` arm on, the fits test and the load/address/endian flow.
pub fn xa_be_leaf_rw_r3_match_load(ref_: Val, jn: Val, ln: Val, on: Val, cn: Val, sym_2: Val, call: Val) -> Val {
    let signed_p = (sym_2 == "rt_ffi_read_i64");
    let lb = xa_be_leaf_rw_blk(ref_, ln);
    let lta = xa_air_term_args(xa_be_leaf_rb_term(lb));
    let fits = (if (xa_be_leaf_rw_top(lb) == "br") { xa_be_leaf_rw_vname(head(lta)) } else { None });
    let fi = (if al_truthy(&(fits)) { xa_be_leaf_rw_dinst(ref_, fits) } else { None });
    let ob = xa_be_leaf_rw_blk(ref_, on);
    let oi = xa_be_leaf_rb_insts(ob);
    let x = xa_be_leaf_rw_ffok_x(ref_, oi, signed_p);
    let w = (if fi.is_none() { None } else { (if al_truthy(&(signed_p)) { xa_be_leaf_rw_fits_i64_w(ref_, fi, head(oi)) } else { (if ((xa_be_leaf_rw_op(fi) == "l.ult") &&
        al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(fi, 1), 1152921504606846976)))) { xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(fi, 0)) } else { None }) }) });
    let ld = (if w.is_none() { None } else { (if al_truthy(&(signed_p)) { w } else { {
        let bs = xa_be_leaf_rw_dop(ref_, w, "l.bswap");
        if al_truthy(&(bs)) {
            xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(bs, 0))
        } else {
            None
        }
    } }) });
    let u64_arm_ok = if al_truthy(&(signed_p)) {
        signed_p
    } else {
        (if al_truthy(&(x)) { xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(head(oi), 0), w) } else { None })
    };
    if (al_truthy(&(x)) &&
        al_truthy(&(w)) &&
        al_truthy(&(ld)) &&
        al_truthy(&(u64_arm_ok)) &&
        al_truthy(&(xa_be_leaf_rw_jump_tgt(xa_be_leaf_rb_term(ob), x))) &&
        (xa_be_leaf_rw_jump_tgt(xa_be_leaf_rb_term(ob), x) == jn) &&
        (nth(2, nth(1, lta))).is_none() &&
        (nth(2, nth(2, lta))).is_none()) {
        vec![ln, on, cn, sym_2, w, ld, fits, xa_be_leaf_rw_arg(call, 1), xa_be_leaf_rw_arg(call, 2)]
    } else {
        None
    }
}

/// The `ffok_` arm body is EXACTLY `(= x (l.fix.word h))` (i64) or `(= h' (l.shl w 3)) (= x (l.fix.word h'))` (u64-be);
/// returns x or nil (the `tag0` attribute is never trusted).
pub fn xa_be_leaf_rw_ffok_x(ref_: Val, oi: Val, signed_p: Val) -> Val {
    if (al_truthy(&(signed_p)) &&
        pairp(oi) &&
        tail(oi).is_none() &&
        (xa_be_leaf_rw_op(head(oi)) == "l.fix.word")) {
        xa_be_leaf_rw_d0(head(oi))
    } else if ((!al_truthy(&(signed_p))) &&
        pairp(oi) &&
        pairp(tail(oi)) &&
        tail(tail(oi)).is_none() &&
        (xa_be_leaf_rw_op(head(oi)) == "l.shl") &&
        al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(head(oi), 1), 3))) &&
        (xa_be_leaf_rw_op(nth(1, oi)) == "l.fix.word") &&
        al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(nth(1, oi), 0), xa_be_leaf_rw_d0(head(oi)))))) {
        xa_be_leaf_rw_d0(nth(1, oi))
    } else {
        None
    }
}

/// `rt_ffi_read_i64` fits test `(l.eq (l.sar h 3) w)` with `h = (l.shl w 3)` that the `ffok_` fix.word boxes; returns w.
pub fn xa_be_leaf_rw_fits_i64_w(ref_: Val, fi: Val, fx: Val) -> Val {
    let s = if (xa_be_leaf_rw_op(fi) == "l.eq") {
        xa_be_leaf_rw_dop(ref_, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(fi, 0)), "l.sar")
    } else {
        None
    };
    let h = if (al_truthy(&(s)) && al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(s, 1), 3)))) {
        xa_be_leaf_rw_dop(ref_, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(s, 0)), "l.shl")
    } else {
        None
    };
    let w = if (al_truthy(&(h)) && al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(h, 1), 3)))) {
        xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(h, 0))
    } else {
        None
    };
    if (al_truthy(&(w)) &&
        al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(fi, 1), w))) &&
        al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(fx, 0), xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(s, 0)))))) {
        w
    } else {
        None
    }
}

/// Address flow of load ld: `(base-word offset-word-or-nil disp-n)` for `(l.load i64 ptr d)` / `(l.loadx i64 ptr off 1 0)`
/// with `ptr = (l.i64.to.ptr (l.shr wp 3))` carrying `("cap" "ffi")`, or nil.
pub fn xa_be_leaf_rw_load_addr(ref_: Val, ld: Val) -> Val {
    let li = xa_be_leaf_rw_dinst(ref_, ld);
    let op = (if al_truthy(&(li)) { xa_be_leaf_rw_op(li) } else { "" });
    let pi = if (al_truthy(&(li)) &&
            al_truthy(&(xa_be_leaf_op_ty_p(xa_be_leaf_rw_arg(li, 0), "i64"))) &&
            (xa_be_leaf_rw_dty(li) == "i64")) {
        xa_be_leaf_rw_dop(ref_, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(li, 1)), "l.i64.to.ptr")
    } else {
        None
    };
    let cap = (if al_truthy(&(pi)) { xa_air_v_get_attr(xa_air_inst_attrs(pi), "cap") } else { None });
    let bi = if (al_truthy(&(pi)) && al_truthy(&(cap)) && (tail(cap).to_string() == "ffi")) {
        xa_be_leaf_rw_dop(ref_, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(pi, 0)), "l.shr")
    } else {
        None
    };
    let wp = if (al_truthy(&(bi)) && al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(bi, 1), 3)))) {
        xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(bi, 0))
    } else {
        None
    };
    if wp.is_none() {
        None
    } else if ((op == "l.load") &&
        (xa_list_len(xa_air_inst_args(li)) == 3) &&
        pairp(xa_be_leaf_rw_arg(li, 2)) &&
        al_eq(head(xa_be_leaf_rw_arg(li, 2)), sym("imm-i"))) {
        vec![wp, None, nth(1, xa_be_leaf_rw_arg(li, 2))]
    } else if ((op == "l.loadx") &&
        (xa_list_len(xa_air_inst_args(li)) == 5) &&
        al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(li, 3), 1))) &&
        al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(li, 4), 0)))) {
        let oi = xa_be_leaf_rw_dop(ref_, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(li, 2)), "l.sar");
        if (al_truthy(&(oi)) && al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(oi, 1), 3)))) {
            vec![wp, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(oi, 0)), None]
        } else {
            None
        }
    } else {
        None
    }
}

/// Proven-Z congruence key for R3/R3w address matching: unwraps `(l.fix.word w)` strictly when `Z(w)` holds at `lbn`.
pub fn xa_be_leaf_rw_zkey(cfg: Val, an: Val, lbn: Val, nm: Val) -> Val {
    xa_be_leaf_rw_zkey_f(cfg, an, lbn, nm, 16)
}

pub fn xa_be_leaf_rw_zkey_f(cfg: Val, an: Val, lbn: Val, nm: Val, fuel: Val) -> Val {
    let k = xa_be_leaf_iv_ckey(cfg, nm);
    let ins = (if (fuel > 0) { xa_be_leaf_iv_def(cfg, k) } else { None });
    let w = if (al_truthy(&(ins)) && (xa_air_inst_op(ins).to_string() == "l.fix.word")) {
        xa_be_leaf_iv_a0var(ins)
    } else {
        None
    };
    if (al_truthy(&(w)) &&
        al_truthy(&(xa_be_leaf_iv_z(xa_be_leaf_rw_av(an, lbn, vec![sym("var"), w]))))) {
        xa_be_leaf_rw_zkey_f(cfg, an, lbn, w, al_wrap((fuel - 1)))
    } else {
        k
    }
}

/// Nontrapping address proof (N1)-(N3) at block lbn for address tuple `(wp wo disp)` against cold call `(pv ov)`:
/// tag-0 base and offset words, base `lo >= 8`, and exact sum in `[8, 2^63 - 8]` or a dominating positive `l.add`.
pub fn xa_be_leaf_rw_addr_safe_p(ref_: Val, an: Val, lbn: Val, ad: Val, pv: Val, ov: Val) -> Val {
    let cfg = an.get("cfg");
    let pvn = xa_be_leaf_rw_vname(pv);
    let ovn = xa_be_leaf_rw_vname(ov);
    let oc = (if al_truthy(&(ovn)) { xa_be_leaf_rw_dop(ref_, ovn, "h.const") } else { None });
    let cn = if (al_truthy(&(oc)) &&
            pairp(xa_be_leaf_rw_arg(oc, 0)) &&
            al_eq(head(xa_be_leaf_rw_arg(oc, 0)), sym("imm-i"))) {
        nth(1, xa_be_leaf_rw_arg(oc, 0))
    } else {
        None
    };
    let addr_ok = if al_truthy(&(ad)) {
        if al_truthy(&(pvn)) {
            if al_truthy(&(ovn)) {
                if (xa_be_leaf_rw_zkey(cfg, an, lbn, nth(0, ad)) == xa_be_leaf_rw_zkey(cfg, an, lbn, pvn)) {
                    if (nth(1, ad)).is_none() {
                        if al_truthy(&(cn)) {
                            (if al_truthy(&(xa_be_leaf_iv_fix_p(cn))) { (cn == nth(2, ad)) } else { None })
                        } else {
                            None
                        }
                    } else {
                        (xa_be_leaf_rw_zkey(cfg, an, lbn, nth(1, ad)) == xa_be_leaf_rw_zkey(cfg, an, lbn, ovn))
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
    let awp = if al_truthy(&(addr_ok)) {
        xa_be_leaf_rw_av(an, lbn, vec![sym("var"), nth(0, ad)])
    } else {
        None
    };
    let awo = (if (!al_truthy(&(addr_ok))) { None } else { (if (nth(1, ad)).is_none() { xa_be_leaf_iv_const((8 * cn)) } else { xa_be_leaf_rw_av(an, lbn, vec![sym("var"), nth(1, ad)]) }) });
    if al_truthy(&(addr_ok)) {
        if al_truthy(&(xa_be_leaf_iv_z(awp))) {
            if al_truthy(&(xa_be_leaf_iv_z(awo))) {
                if (xa_be_leaf_iv_lo(awp) >= 8) {
                    if (((xa_be_leaf_iv_lo(awp) + xa_be_leaf_iv_lo(awo)) >= 8) &&
                            ((xa_be_leaf_iv_hi(awp) + xa_be_leaf_iv_hi(awo)) <= (xa_be_leaf_iv_p63() - 8))) {
                        true
                    } else {
                        xa_be_leaf_rw_sum_guard_p(ref_, an, lbn, nth(0, ad), nth(1, ad), (if (nth(1, ad)).is_none() { (8 * cn) } else { None }))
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

/// Nontrapping-read proof (N1)-(N3) at the load block (N0 is Invariant I1).
pub fn xa_be_leaf_rw_r3_safe_p(ref_: Val, an: Val, m: Val) -> Val {
    let ld = nth(5, m);
    let lbn = head(xa_be_leaf_rw_def(ref_, ld));
    xa_be_leaf_rw_addr_safe_p(ref_, an, lbn, xa_be_leaf_rw_load_addr(ref_, ld), nth(7, m), nth(8, m))
}

/// True when some `(= s (l.add a b))` with a congruent to the base word and b congruent to the offset word (or the
/// immediate 8n), defined in a block that DOMINATES the load block, has `S(s) lo > 0` at the load block (a surviving
/// dominating `(l.gt sum 0)` true edge). A sum computed in a sibling block carries that block's path refinement (for
/// example `off > 0`), which never holds at a load the sibling does not dominate (Neon R1 CRITICAL-4).
pub fn xa_be_leaf_rw_sum_guard_p(ref_: Val, an: Val, lbn: Val, wp: Val, wo: Val, k: Val) -> Val {
    xa_be_leaf_rw_sum_guard_ns(ref_, an, lbn, wp, wo, k, ref_.get("order"))
}

pub fn xa_be_leaf_rw_sum_guard_ns(ref_: Val, an: Val, lbn: Val, wp: Val, wo: Val, k: Val, ns: Val) -> Val {
    if ns.is_none() {
        None
    } else if (al_truthy(&({
            let bidx = xa_be_leaf_iv_bidx(an, head(ns));
            let lidx = xa_be_leaf_iv_bidx(an, lbn);
            if al_truthy(&(bidx)) {
                (if al_truthy(&(lidx)) { xa_be_leaf_iv_dom_p(an.get("idom"), bidx, lidx) } else { None })
            } else {
                None
            }
        })) &&
        al_truthy(&(xa_be_leaf_rw_sum_guard_is(ref_, an, lbn, wp, wo, k, xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(ref_, head(ns))))))) {
        true
    } else {
        xa_be_leaf_rw_sum_guard_ns(ref_, an, lbn, wp, wo, k, tail(ns))
    }
}

pub fn xa_be_leaf_rw_sum_guard_is(ref_: Val, an: Val, lbn: Val, wp: Val, wo: Val, k: Val, is: Val) -> Val {
    if is.is_none() {
        None
    } else if al_truthy(&({
        let i = head(is);
        let cfg = an.get("cfg");
        let a = xa_be_leaf_rw_arg(i, 0);
        let b = xa_be_leaf_rw_arg(i, 1);
        if (xa_be_leaf_rw_op(i) == "l.add") {
            if al_truthy(&(xa_be_leaf_rw_vname(a))) {
                if (xa_be_leaf_rw_zkey(cfg, an, lbn, xa_be_leaf_rw_vname(a)) == xa_be_leaf_rw_zkey(cfg, an, lbn, wp)) {
                    if al_truthy(&(if wo.is_none() {
                            xa_be_leaf_rw_imm_p(b, k)
                        } else {
                            if al_truthy(&(xa_be_leaf_rw_vname(b))) {
                                (xa_be_leaf_rw_zkey(cfg, an, lbn, xa_be_leaf_rw_vname(b)) == xa_be_leaf_rw_zkey(cfg, an, lbn, wo))
                            } else {
                                None
                            }
                        })) {
                        (xa_be_leaf_iv_lo(xa_be_leaf_rw_av(an, lbn, vec![sym("var"), xa_be_leaf_rw_d0(i)])) > 0)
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
    })) {
        true
    } else {
        xa_be_leaf_rw_sum_guard_is(ref_, an, lbn, wp, wo, k, tail(is))
    }
}

/// Classify the reads of the join parameter r: `ret`, edge arguments into pass-through parameters, the exact
/// `-> int` return-guard exemption, an R4 diamond head, or the cold `rt_w1d_val_to_low_u64` arm of an R4 diamond (each
/// head is then re-matched exactly by the collapse, and the empty-closure check rejects any arm left uncollapsed).
/// Returns `(guards words tags)` (the R4 heads' tags, swept with their compares after the collapse) or 'fail.
pub fn xa_be_leaf_rw_r3_closure(ref_: Val, pset: Val, r: Val, ss: Val, gs: Val, ws: Val) -> Val {
    xa_be_leaf_rw_r3_closure_t(ref_, pset, r, ss, gs, ws, None)
}

pub fn xa_be_leaf_rw_r3_closure_t(ref_: Val, pset: Val, r: Val, ss: Val, gs: Val, ws: Val, ts: Val) -> Val {
    if ss.is_none() {
        vec![gs, ws, ts]
    } else {
        let s = head(ss);
        let i = nth(2, s);
        if al_truthy(&(xa_be_leaf_rw_edge_site_p(ref_, s, r, pset))) {
            xa_be_leaf_rw_r3_closure_t(ref_, pset, r, tail(ss), gs, ws, ts)
        } else if (al_eq(nth(1, s), sym("term")) && (xa_air_term_op(i).to_string() == "ret")) {
            xa_be_leaf_rw_r3_closure_t(ref_, pset, r, tail(ss), gs, ws, ts)
        } else if (al_eq(nth(1, s), sym("inst")) &&
            (xa_be_leaf_rw_op(i) == "call.rt") &&
            (xa_be_leaf_rw_rt_sym(i) == "rt_w1d_val_to_low_u64")) {
            xa_be_leaf_rw_r3_closure_t(ref_, pset, r, tail(ss), gs, ws, ts)
        } else if (al_eq(nth(1, s), sym("inst")) && (xa_be_leaf_rw_op(i) == "l.val.bits")) {
            let w = xa_be_leaf_rw_d0(i);
            let g = xa_be_leaf_rw_int_guard(ref_, w);
            let wt = xa_be_leaf_rw_u64_w(ref_, w, xa_be_leaf_rw_sites(ref_, w), None);
            if (g.is_none() && al_eq(wt, sym("fail"))) {
                sym("fail")
            } else {
                xa_be_leaf_rw_r3_closure_t(ref_, pset, r, tail(ss), (if al_truthy(&(g)) { cons(g, gs) } else { gs }), cons(w, ws), (if al_eq(wt, sym("fail")) { ts } else { xa_append_fast(wt, ts) }))
            }
        } else {
            sym("fail")
        }
    }
}

/// (R3) Wide-read collapse at join jn: replace the join parameter by the raw loaded word (sort `i64-raw`, return
/// provenance signed for `rt_ffi_read_i64`, unsigned for `rt_ffi_read_u64_be`), delete the pure `ffok_` arm and the
/// cold reread (unobservable under the stable-storage precondition and the nontrapping-read proof), and consume every
/// use of the parameter in the same transaction.
pub fn xa_be_leaf_rw_r3(ref_: Val, jn: Val) -> Val {
    let m = xa_be_leaf_rw_r3_match(ref_, jn);
    if m.is_none() {
        sym("fail")
    } else {
        let ra = xa_be_leaf_rw_an(ref_);
        let ref1 = head(ra);
        let an = tail(ra);
        let r = if al_eq(an, sym("fail")) {
            None
        } else {
            head(head(xa_be_leaf_rb_params(xa_be_leaf_rw_blk(ref1, jn))))
        };
        let pset = (if al_truthy(&(r)) { xa_be_leaf_rw_pass_closure(ref1, vec![r]) } else { None });
        let cl = if (al_truthy(&(r)) && al_truthy(&(xa_be_leaf_rw_r3_safe_p(ref1, an, m)))) {
            xa_be_leaf_rw_r3_closure(ref1, pset, r, xa_be_leaf_rw_sites(ref1, r), None, None)
        } else {
            sym("fail")
        };
        if al_eq(cl, sym("fail")) {
            sym("fail")
        } else {
            let w = nth(4, m);
            let r1 = xa_be_leaf_rw_fold_guards(ref1, nth(0, cl));
            let r2 = xa_be_leaf_rw_collapse_q(r1, r, xa_be_leaf_rw_diamond_heads(r1, r, r1.get("order"), None, None));
            let sw = xa_append_fast(
                xa_be_leaf_rw_tag_eqs(ref1, nth(2, cl), None),
                xa_append_fast(nth(2, cl), nth(1, cl))
            );
            let r3 = if al_eq(r2, sym("fail")) {
                sym("fail")
            } else {
                xa_be_leaf_rw_sweep(xa_be_leaf_rw_r3_apply(r2, jn, m, r, w), sw)
            };
            if (al_eq(r3, sym("fail")) ||
                (!(al_truthy(&(xa_be_leaf_rw_closure_empty_p(r3, cons(w, xa_be_leaf_rw_list_rm(pset, r)))))))) {
                sym("fail")
            } else {
                xa_be_leaf_rw_dirty(
                    xa_be_leaf_rw_log(
                        map_put(xa_be_leaf_rw_retype_all(r3, xa_be_leaf_rw_list_rm(pset, r), "i64"), "rp", xa_be_leaf_rw_rp_all(r3.get("rp"), cons(w, xa_be_leaf_rw_list_rm(pset, r)), (if (nth(3, m) == "rt_ffi_read_i64") { sym("signed") } else { sym("unsigned") }))),
                        vec![sym("r3"), jn, nth(3, m)]
                    )
                )
            }
        }
    }
}

pub fn xa_be_leaf_rw_rp_all(m: Val, ns: Val, v: Val) -> Val {
    if ns.is_none() {
        m
    } else {
        xa_be_leaf_rw_rp_all(map_put(m, head(ns), v), tail(ns), v)
    }
}

pub fn xa_be_leaf_rw_fold_guards(ref_: Val, gs: Val) -> Val {
    if gs.is_none() {
        ref_
    } else {
        xa_be_leaf_rw_fold_guards(xa_be_leaf_rw_guard_fold_keep(ref_, head(gs)), tail(gs))
    }
}

/// Apply the matched R3 footprint: L jumps to J, O and C are deleted, J's parameter becomes the word w, and the dead
/// fits chain and the parameter's dead words are swept.
pub fn xa_be_leaf_rw_r3_apply(ref_: Val, jn: Val, m: Val, r: Val, w: Val) -> Val {
    let jb = xa_be_leaf_rw_blk(ref_, jn);
    let r1 = xa_be_leaf_rw_put_blk(
        ref_,
        xa_be_leaf_rb_mk(jn, None, xa_be_leaf_rb_insts(jb), xa_be_leaf_rb_term(jb), xa_be_leaf_rb_attrs(jb))
    );
    let r2 = xa_be_leaf_rw_set_term(
        r1,
        nth(0, m),
        xa_air_mk_term("jump", vec![vec![sym("blk-ref"), jn, None]], None, None)
    );
    let r3 = xa_be_leaf_rw_rm_blks(r2, vec![nth(1, m), nth(2, m)]);
    let r4 = xa_be_leaf_rw_subst(r3, r, vec![sym("var"), w]);
    xa_be_leaf_rw_sweep(r4, xa_be_leaf_rw_r3_chain(r4, nth(6, m), None))
}

/// The fits compare and its pure operand chain (sar/shl of w), collected by name.
pub fn xa_be_leaf_rw_r3_chain(ref_: Val, fits: Val, acc: Val) -> Val {
    let i = (if al_truthy(&(fits)) { xa_be_leaf_rw_dinst(ref_, fits) } else { None });
    if (i.is_none() ||
        (!al_truthy(&(xa_be_leaf_rw_pure_p(i)))) ||
        al_truthy(&(member(fits, acc))) ||
        (xa_list_len(acc) > 4)) {
        acc
    } else {
        xa_be_leaf_rw_r3_chain(ref_, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(i, 0)), cons(fits, acc))
    }
}

/// Cold write call of an R3w cold block `cb`: either `((call.rt ...))` (4 args) or `((= c (h.const (i k))) (call.rt ... c ...))`
/// where the cold-sunk pure fixnum offset constant c is used solely as arg 2 (offv).
pub fn xa_be_leaf_rw_r3w_cold_call(ref_: Val, cb: Val) -> Val {
    let ci = if (al_truthy(&(cb)) && al_truthy(&(xa_be_leaf_rw_cold_p(cb)))) {
        xa_be_leaf_rb_insts(cb)
    } else {
        None
    };
    if (pairp(ci) && tail(ci).is_none() && (xa_list_len(xa_air_inst_args(head(ci))) == 4)) {
        head(ci)
    } else if (pairp(ci) && pairp(tail(ci)) && tail(tail(ci)).is_none()) {
        let c0 = head(ci);
        let call = nth(1, ci);
        let ds = xa_air_inst_dsts(c0);
        let cn = (if (pairp(ds) && tail(ds).is_none()) { xa_air_v_dst_name(head(ds)) } else { None });
        let a0 = (if (xa_be_leaf_rw_op(c0) == "h.const") { xa_be_leaf_rw_arg(c0, 0) } else { None });
        if (al_truthy(&(cn)) &&
            (xa_list_len(xa_air_inst_args(c0)) == 1) &&
            pairp(a0) &&
            al_eq(head(a0), sym("imm-i")) &&
            numberp(nth(1, a0)) &&
            al_truthy(&(xa_be_leaf_iv_fix_p(nth(1, a0)))) &&
            (xa_list_len(xa_air_inst_args(call)) == 4) &&
            al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(call, 2), cn))) &&
            (xa_be_leaf_rw_nuses(ref_, cn) == 1)) {
            call
        } else {
            None
        }
    } else {
        None
    }
}

/// True when terminator tm is `(jump jn)` (0 args) or `(jump jn x)` (1 arg).
pub fn xa_be_leaf_rw_r3w_jmp_p(tm: Val, jn: Val) -> Val {
    let ta = xa_air_term_args(tm);
    (
        (xa_air_term_op(tm).to_string() == "jump") &&
        (pairp(ta) && ((nth(1, head(ta)) == jn) && (xa_list_len(nth(2, head(ta))) <= 1)))
    )
}

/// Address and value operand of an `i64` `l.store`/`l.storex` instruction: `(wp wo-or-nil disp val-op)` or nil.
pub fn xa_be_leaf_rw_store_addr(ref_: Val, st: Val) -> Val {
    let op = xa_be_leaf_rw_op(st);
    let as_ = xa_air_inst_args(st);
    let pi = if (((op == "l.store") || (op == "l.storex")) &&
            al_truthy(&(xa_be_leaf_op_ty_p(nth(0, as_), "i64")))) {
        xa_be_leaf_rw_dop(ref_, xa_be_leaf_rw_vname(nth(1, as_)), "l.i64.to.ptr")
    } else {
        None
    };
    let cap = (if al_truthy(&(pi)) { xa_air_v_get_attr(xa_air_inst_attrs(pi), "cap") } else { None });
    let bi = if (al_truthy(&(pi)) && al_truthy(&(cap)) && (tail(cap).to_string() == "ffi")) {
        xa_be_leaf_rw_dop(ref_, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(pi, 0)), "l.shr")
    } else {
        None
    };
    let wp = if (al_truthy(&(bi)) && al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(bi, 1), 3)))) {
        xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(bi, 0))
    } else {
        None
    };
    if wp.is_none() {
        None
    } else if ((op == "l.store") &&
        (xa_list_len(as_) == 4) &&
        pairp(nth(2, as_)) &&
        al_eq(head(nth(2, as_)), sym("imm-i"))) {
        vec![wp, None, nth(1, nth(2, as_)), nth(3, as_)]
    } else if ((op == "l.storex") &&
        (xa_list_len(as_) == 6) &&
        al_truthy(&(xa_be_leaf_rw_imm_p(nth(3, as_), 1))) &&
        al_truthy(&(xa_be_leaf_rw_imm_p(nth(4, as_), 0)))) {
        let oi = xa_be_leaf_rw_dop(ref_, xa_be_leaf_rw_vname(nth(2, as_)), "l.sar");
        if (al_truthy(&(oi)) && al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(oi, 1), 3)))) {
            vec![wp, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(oi, 0)), None, nth(5, as_)]
        } else {
            None
        }
    } else {
        None
    }
}

/// Single effect instruction of block sb (must be an `l.store`/`l.storex`, all other instructions pure), else nil.
pub fn xa_be_leaf_rw_r3w_only_store(is: Val, found: Val) -> Val {
    if is.is_none() {
        found
    } else if ((xa_be_leaf_rw_op(head(is)) == "l.store") || (xa_be_leaf_rw_op(head(is)) == "l.storex")) {
        if al_truthy(&(found)) {
            None
        } else {
            xa_be_leaf_rw_r3w_only_store(tail(is), head(is))
        }
    } else if al_truthy(&(xa_be_leaf_rw_pure_p(head(is)))) {
        xa_be_leaf_rw_r3w_only_store(tail(is), found)
    } else {
        None
    }
}

/// Unboxed word `(raw-name . rp)` of a boxed value `val-v` (`rt_w1d_u64_to_val` -> 'unsigned, `rt_w1d_i64_to_val` ->
/// 'signed), verified within the value domain of write builtin sym at block ffo; nil when unprovable.
pub fn xa_be_leaf_rw_r3w_raw(ref_: Val, an: Val, ffo: Val, sym_2: Val, val_v: Val) -> Val {
    let vn = xa_be_leaf_rw_vname(val_v);
    let vi = (if al_truthy(&(vn)) { xa_be_leaf_rw_dinst(ref_, vn) } else { None });
    let rs = (if al_truthy(&(vi)) { xa_be_leaf_rw_rt_sym(vi) } else { "" });
    let rw = if (al_truthy(&(vi)) && (xa_list_len(xa_air_inst_args(vi)) == 2)) {
        xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(vi, 1))
    } else {
        None
    };
    let av = if (al_truthy(&(rw)) && (xa_be_leaf_rw_ty(ref_, rw) == "i64")) {
        xa_be_leaf_rw_av(an, ffo, vec![sym("var"), rw])
    } else {
        None
    };
    if av.is_none() {
        None
    } else if ((sym_2 == "rt_ffi_write_i64") && (rs == "rt_w1d_i64_to_val")) {
        cons(rw, vn)
    } else if ((sym_2 == "rt_ffi_write_i64") &&
        (rs == "rt_w1d_u64_to_val") &&
        (xa_be_leaf_iv_uhi(av) <= xa_be_leaf_iv_smax())) {
        cons(rw, vn)
    } else if ((sym_2 == "rt_ffi_write_u64_be") && (rs == "rt_w1d_u64_to_val")) {
        cons(rw, vn)
    } else if ((sym_2 == "rt_ffi_write_u64_be") && (rs == "rt_w1d_i64_to_val") && (xa_be_leaf_iv_lo(av) >= 0)) {
        cons(rw, vn)
    } else {
        None
    }
}

/// Split predecessors rs of join jn into `(non-cold-list . cold-list)`.
pub fn xa_be_leaf_rw_r3w_split(ref_: Val, rs: Val, nc: Val, cl: Val) -> Val {
    if rs.is_none() {
        cons(reverse(nc), reverse(cl))
    } else {
        let bn = nth(0, head(rs));
        let b = xa_be_leaf_rw_blk(ref_, bn);
        if al_truthy(&(xa_be_leaf_rw_cold_p(b))) {
            xa_be_leaf_rw_r3w_split(ref_, tail(rs), nc, cons(bn, cl))
        } else {
            xa_be_leaf_rw_r3w_split(ref_, tail(rs), cons(bn, nc), cl)
        }
    }
}

/// Match the `rt_ffi_write_i64` or `rt_ffi_write_u64_be` value-tag diamond at join jn:
/// `(ffo store-blk st-ins shift-name bswap-ins-or-nil raw-name box-name sweep-names)` or nil.
pub fn xa_be_leaf_rw_r3w_match(ref_: Val, an: Val, jn: Val) -> Val {
    let jb = xa_be_leaf_rw_blk(ref_, jn);
    let ps = (if al_truthy(&(jb)) { xa_be_leaf_rb_params(jb) } else { None });
    let p_ok = if al_truthy(&(jb)) {
        (ps.is_none() || (tail(ps).is_none() && (xa_be_leaf_rw_nuses(ref_, head(head(ps))) == 0)))
    } else {
        None
    };
    let sp = if al_truthy(&(p_ok)) {
        xa_be_leaf_rw_r3w_split(ref_, xa_be_leaf_rw_refs_to(ref_, jn), None, None)
    } else {
        None
    };
    let nc = (if al_truthy(&(sp)) { head(sp) } else { None });
    let cl = (if al_truthy(&(sp)) { tail(sp) } else { None });
    let sbn = (if (pairp(nc) && tail(nc).is_none()) { head(nc) } else { None });
    let ncl = xa_list_len(cl);
    if (sbn.is_none() || (!((ncl == 1) || (ncl == 2)))) {
        None
    } else if (ncl == 1) {
        xa_be_leaf_rw_r3w_i64(ref_, an, jn, sbn, head(cl))
    } else {
        xa_be_leaf_rw_r3w_u64be(ref_, an, jn, sbn, nth(0, cl), nth(1, cl))
    }
}

/// Match `rt_ffi_write_i64` shape: `ffo -(fvf)-> sbn, cn -> jn`.
pub fn xa_be_leaf_rw_r3w_i64(ref_: Val, an: Val, jn: Val, sbn: Val, cn: Val) -> Val {
    let cb = xa_be_leaf_rw_blk(ref_, cn);
    let call = xa_be_leaf_rw_r3w_cold_call(ref_, cb);
    let crs = xa_be_leaf_rw_refs_to(ref_, cn);
    let ffo = if (al_truthy(&(call)) &&
            (xa_be_leaf_rw_rt_sym(call) == "rt_ffi_write_i64") &&
            pairp(crs) &&
            tail(crs).is_none() &&
            (nth(1, head(crs)) == 2)) {
        nth(0, head(crs))
    } else {
        None
    };
    let sb = xa_be_leaf_rw_blk(ref_, sbn);
    let st = if (al_truthy(&(ffo)) &&
            al_truthy(&(xa_be_leaf_rw_single_entry_p(ref_, sbn, ffo, 1))) &&
            al_truthy(&(xa_be_leaf_rw_single_entry_p(ref_, cn, ffo, 2))) &&
            al_truthy(&(xa_be_leaf_rw_r3w_jmp_p(xa_be_leaf_rb_term(sb), jn))) &&
            al_truthy(&(xa_be_leaf_rw_r3w_jmp_p(xa_be_leaf_rb_term(cb), jn)))) {
        xa_be_leaf_rw_r3w_only_store(xa_be_leaf_rb_insts(sb), None)
    } else {
        None
    };
    let ad = (if al_truthy(&(st)) { xa_be_leaf_rw_store_addr(ref_, st) } else { None });
    let val_v = (if al_truthy(&(call)) { xa_be_leaf_rw_arg(call, 3) } else { None });
    let fvf = if al_truthy(&(ffo)) {
        xa_be_leaf_rw_r3w_tag_br(ref_, ffo, xa_be_leaf_rw_vname(val_v))
    } else {
        None
    };
    let shi = if al_truthy(&(ad)) {
        xa_be_leaf_rw_dop(ref_, xa_be_leaf_rw_vname(nth(3, ad)), "l.sar")
    } else {
        None
    };
    let sh_ok = if al_truthy(&(shi)) {
        if al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(shi, 1), 3))) {
            xa_be_leaf_rw_word_of_p(
                ref_,
                xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(shi, 0)),
                xa_be_leaf_rw_vname(val_v)
            )
        } else {
            None
        }
    } else {
        None
    };
    let raw = if (al_truthy(&(fvf)) &&
            al_truthy(&(sh_ok)) &&
            al_truthy(&(xa_be_leaf_rw_addr_safe_p(ref_, an, sbn, ad, xa_be_leaf_rw_arg(call, 1), xa_be_leaf_rw_arg(call, 2))))) {
        xa_be_leaf_rw_r3w_raw(ref_, an, ffo, "rt_ffi_write_i64", val_v)
    } else {
        None
    };
    if al_truthy(&(raw)) {
        vec![ffo, sbn, st, xa_be_leaf_rw_d0(shi), None, head(raw), tail(raw), fvf]
    } else {
        None
    }
}

/// Match `rt_ffi_write_u64_be` shape: `ffo -(fvf)-> ffv, c0; ffv -(ffq: fvw >= 0)-> sbn, c1 -> jn`.
pub fn xa_be_leaf_rw_r3w_u64be(ref_: Val, an: Val, jn: Val, sbn: Val, ca: Val, cb0: Val) -> Val {
    let sbrs = xa_be_leaf_rw_refs_to(ref_, sbn);
    let ffv = if (pairp(sbrs) && tail(sbrs).is_none() && (nth(1, head(sbrs)) == 1)) {
        nth(0, head(sbrs))
    } else {
        None
    };
    let c1 = (if (al_truthy(&(ffv)) && al_truthy(&(xa_be_leaf_rw_single_entry_p(ref_, ca, ffv, 2)))) { ca } else { (if (al_truthy(&(ffv)) && al_truthy(&(xa_be_leaf_rw_single_entry_p(ref_, cb0, ffv, 2)))) { cb0 } else { None }) });
    let c0 = (if al_truthy(&(c1)) { (if (c1 == ca) { cb0 } else { ca }) } else { None });
    let vrs = (if al_truthy(&(ffv)) { xa_be_leaf_rw_refs_to(ref_, ffv) } else { None });
    let ffo = if (al_truthy(&(c0)) &&
            pairp(vrs) &&
            tail(vrs).is_none() &&
            (nth(1, head(vrs)) == 1) &&
            al_truthy(&(xa_be_leaf_rw_single_entry_p(ref_, c0, nth(0, head(vrs)), 2)))) {
        nth(0, head(vrs))
    } else {
        None
    };
    let b0 = (if al_truthy(&(c0)) { xa_be_leaf_rw_blk(ref_, c0) } else { None });
    let b1 = (if al_truthy(&(c1)) { xa_be_leaf_rw_blk(ref_, c1) } else { None });
    let k0 = xa_be_leaf_rw_r3w_cold_call(ref_, b0);
    let k1 = xa_be_leaf_rw_r3w_cold_call(ref_, b1);
    let val_v = if (al_truthy(&(k0)) &&
            al_truthy(&(k1)) &&
            (xa_be_leaf_rw_rt_sym(k0) == "rt_ffi_write_u64_be") &&
            (xa_be_leaf_rw_rt_sym(k1) == "rt_ffi_write_u64_be") &&
            (xa_be_leaf_rw_arg(k0, 1) == xa_be_leaf_rw_arg(k1, 1)) &&
            (xa_be_leaf_rw_arg(k0, 3) == xa_be_leaf_rw_arg(k1, 3))) {
        xa_be_leaf_rw_arg(k0, 3)
    } else {
        None
    };
    let vb = (if al_truthy(&(ffv)) { xa_be_leaf_rw_blk(ref_, ffv) } else { None });
    let vi = (if al_truthy(&(vb)) { xa_be_leaf_rb_insts(vb) } else { None });
    let ffq = if (al_truthy(&(val_v)) &&
            pairp(vi) &&
            tail(vi).is_none() &&
            (xa_be_leaf_rw_op(head(vi)) == "l.ge") &&
            al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(head(vi), 1), 0))) &&
            al_truthy(&(xa_be_leaf_rw_word_of_p(
                ref_,
                xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(head(vi), 0)),
                xa_be_leaf_rw_vname(val_v)
            ))) &&
            (xa_be_leaf_rw_top(vb) == "br") &&
            al_truthy(&(xa_be_leaf_rw_var_p(head(xa_air_term_args(xa_be_leaf_rb_term(vb))), xa_be_leaf_rw_d0(head(vi)))))) {
        xa_be_leaf_rw_d0(head(vi))
    } else {
        None
    };
    let sb = xa_be_leaf_rw_blk(ref_, sbn);
    let st = if (al_truthy(&(ffo)) &&
            al_truthy(&(ffq)) &&
            al_truthy(&(xa_be_leaf_rw_r3w_jmp_p(xa_be_leaf_rb_term(sb), jn))) &&
            al_truthy(&(xa_be_leaf_rw_r3w_jmp_p(xa_be_leaf_rb_term(b0), jn))) &&
            al_truthy(&(xa_be_leaf_rw_r3w_jmp_p(xa_be_leaf_rb_term(b1), jn)))) {
        xa_be_leaf_rw_r3w_only_store(xa_be_leaf_rb_insts(sb), None)
    } else {
        None
    };
    let ad = (if al_truthy(&(st)) { xa_be_leaf_rw_store_addr(ref_, st) } else { None });
    let bsi = if al_truthy(&(ad)) {
        xa_be_leaf_rw_dop(ref_, xa_be_leaf_rw_vname(nth(3, ad)), "l.bswap")
    } else {
        None
    };
    let shi = if al_truthy(&(bsi)) {
        xa_be_leaf_rw_dop(ref_, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(bsi, 0)), "l.shr")
    } else {
        None
    };
    let sh_ok = if al_truthy(&(shi)) {
        if al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(shi, 1), 3))) {
            xa_be_leaf_rw_word_of_p(
                ref_,
                xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(shi, 0)),
                xa_be_leaf_rw_vname(val_v)
            )
        } else {
            None
        }
    } else {
        None
    };
    let fvf = if al_truthy(&(ffo)) {
        xa_be_leaf_rw_r3w_tag_br(ref_, ffo, xa_be_leaf_rw_vname(val_v))
    } else {
        None
    };
    let raw = if (al_truthy(&(fvf)) &&
            al_truthy(&(sh_ok)) &&
            al_truthy(&(xa_be_leaf_rw_addr_safe_p(ref_, an, sbn, ad, xa_be_leaf_rw_arg(k0, 1), xa_be_leaf_rw_arg(k0, 2)))) &&
            al_truthy(&(xa_be_leaf_rw_addr_safe_p(ref_, an, sbn, ad, xa_be_leaf_rw_arg(k1, 1), xa_be_leaf_rw_arg(k1, 2))))) {
        xa_be_leaf_rw_r3w_raw(ref_, an, ffo, "rt_ffi_write_u64_be", val_v)
    } else {
        None
    };
    if al_truthy(&(raw)) {
        vec![ffo, sbn, st, xa_be_leaf_rw_d0(shi), bsi, head(raw), tail(raw), cons(ffq, fvf)]
    } else {
        None
    }
}

/// Match `br (l.eq (l.and (l.val.bits vn) 7) 0)` at block ffo; returns `(fvf fvt fvw)` or nil.
pub fn xa_be_leaf_rw_r3w_tag_br(ref_: Val, ffo: Val, vn: Val) -> Val {
    let b = xa_be_leaf_rw_blk(ref_, ffo);
    let ta = if (al_truthy(&(b)) && (xa_be_leaf_rw_top(b) == "br")) {
        xa_air_term_args(xa_be_leaf_rb_term(b))
    } else {
        None
    };
    let c = (if al_truthy(&(ta)) { xa_be_leaf_rw_vname(head(ta)) } else { None });
    let ci = xa_be_leaf_rw_dop(ref_, c, "l.eq");
    let t1 = if (al_truthy(&(ci)) && al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ci, 1), 0)))) {
        xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ci, 0))
    } else {
        None
    };
    let ti = xa_be_leaf_rw_dop(ref_, t1, "l.and");
    let w = if (al_truthy(&(ti)) && al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ti, 1), 7)))) {
        xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ti, 0))
    } else {
        None
    };
    if (al_truthy(&(vn)) && al_truthy(&(w)) && al_truthy(&(xa_be_leaf_rw_word_of_p(ref_, w, vn)))) {
        vec![c, t1, w]
    } else {
        None
    }
}

/// Fast structural pre-check for R3w candidate join jn (avoids running `iv-analyze` on non-join blocks).
pub fn xa_be_leaf_rw_r3w_pre_p(ref_: Val, jn: Val) -> Val {
    let jb = xa_be_leaf_rw_blk(ref_, jn);
    let ps = (if al_truthy(&(jb)) { xa_be_leaf_rb_params(jb) } else { None });
    let p_ok = if al_truthy(&(jb)) {
        (ps.is_none() || (tail(ps).is_none() && (xa_be_leaf_rw_nuses(ref_, head(head(ps))) == 0)))
    } else {
        None
    };
    let sp = if al_truthy(&(p_ok)) {
        xa_be_leaf_rw_r3w_split(ref_, xa_be_leaf_rw_refs_to(ref_, jn), None, None)
    } else {
        None
    };
    if al_truthy(&(sp)) {
        (
            pairp(head(sp)) &&
            (tail(head(sp)).is_none() && ((xa_list_len(tail(sp)) == 1) || (xa_list_len(tail(sp)) == 2)))
        )
    } else {
        None
    }
}

/// (R3w) Wide-write collapse at join jn: replace the stored word directly by raw_w, fold `ffo` to `(jump store-blk)`,
/// prune the cold write copy(s) and dead value checks, and delete/log the now-dead `rt_w1d_u64_to_val`/`i64_to_val` box.
pub fn xa_be_leaf_rw_r3w(ref_: Val, jn: Val) -> Val {
    if (!(al_truthy(&(xa_be_leaf_rw_r3w_pre_p(ref_, jn))))) {
        sym("fail")
    } else {
        let ra = xa_be_leaf_rw_an(ref_);
        let ref1 = head(ra);
        let an = tail(ra);
        let m = (if al_eq(an, sym("fail")) { None } else { xa_be_leaf_rw_r3w_match(ref1, an, jn) });
        if m.is_none() {
            sym("fail")
        } else {
            let ffo = nth(0, m);
            let sbn = nth(1, m);
            let st = nth(2, m);
            let shn = nth(3, m);
            let bsi = nth(4, m);
            let rw = nth(5, m);
            let boxn = nth(6, m);
            let sw = nth(7, m);
            let r1 = if al_truthy(&(bsi)) {
                xa_be_leaf_rw_repl_inst(
                    ref1,
                    sbn,
                    bsi,
                    xa_air_mk_inst(
                        xa_air_inst_dsts(bsi),
                        xa_air_inst_op(bsi),
                        vec![vec![sym("var"), rw]],
                        None,
                        xa_air_inst_src(bsi),
                        xa_air_inst_attrs(bsi)
                    )
                )
            } else {
                xa_be_leaf_rw_repl_inst(
                    ref1,
                    sbn,
                    st,
                    xa_air_mk_inst(
                        xa_air_inst_dsts(st),
                        xa_air_inst_op(st),
                        xa_be_leaf_rw_subst_ops(xa_air_inst_args(st), shn, vec![sym("var"), rw]),
                        None,
                        xa_air_inst_src(st),
                        xa_air_inst_attrs(st)
                    )
                )
            };
            let r2 = xa_be_leaf_rw_prune(
                xa_be_leaf_rw_set_term(
                    r1,
                    ffo,
                    xa_air_mk_term("jump", vec![vec![sym("blk-ref"), sbn, None]], None, None)
                )
            );
            let r3 = xa_be_leaf_rw_sweep(r2, cons(shn, sw));
            let r4 = if (xa_be_leaf_rw_nuses(r3, boxn) == 0) {
                xa_be_leaf_rw_del_def(r3, boxn, sym("r3w"))
            } else {
                r3
            };
            xa_be_leaf_rw_dirty(xa_be_leaf_rw_log(r4, vec![sym("r3w"), jn]))
        }
    }
}

/// (R5) `(ret (call.rt (sym rt_w1d_u64_to_val) r))` whose box is read only by that `ret` of a C `-> u64` export:
/// return r (sort `i64-raw`, `rp = unsigned`).
pub fn xa_be_leaf_rw_r5(ref_: Val, bn: Val) -> Val {
    let b = xa_be_leaf_rw_blk(ref_, bn);
    let ta = if (al_truthy(&(b)) && (xa_be_leaf_rw_top(b) == "ret")) {
        xa_air_term_args(xa_be_leaf_rb_term(b))
    } else {
        None
    };
    let v = (if (al_truthy(&(ta)) && tail(ta).is_none()) { xa_be_leaf_rw_vname(head(ta)) } else { None });
    let ci = (if al_truthy(&(v)) { xa_be_leaf_rw_dinst(ref_, v) } else { None });
    if (ci.is_none() ||
        (!(ref_.get("cret") == "u64")) ||
        (!(xa_be_leaf_rw_rt_sym(ci) == "rt_w1d_u64_to_val")) ||
        (!(xa_list_len(xa_air_inst_args(ci)) == 2)) ||
        (!(xa_be_leaf_rw_nuses(ref_, v) == 1)) ||
        (xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ci, 1))).is_none()) {
        sym("fail")
    } else {
        let x = xa_be_leaf_rw_arg(ci, 1);
        xa_be_leaf_rw_dirty(
            xa_be_leaf_rw_log(
                map_put(xa_be_leaf_rw_del_def(
                    xa_be_leaf_rw_set_term(ref_, bn, xa_air_mk_term("ret", vec![x], None, None)),
                    v,
                    sym("r5")
                ), "rp", map_put(ref_.get("rp"), xa_be_leaf_rw_vname(x), sym("unsigned"))),
                vec![sym("r5"), bn]
            )
        )
    }
}

/// (R5u) Interval-proved fixnum lowering of `(= (dn val) (call.rt (sym rt_w1d_u64_to_val) x))`:
/// when `U(x) <= 2^60 - 1`, `rt_w1d_u64_to_val`'s fast path ALWAYS returns `(l.fix.word (l.shl x 3))` without
/// allocating (`rt_w1d_i64_to_val` stays hot per Section 3.4 / Test #5). Replaces the call in place and logs `call.rt`.
pub fn xa_be_leaf_rw_r5u(ref_: Val, dn: Val) -> Val {
    let d = xa_be_leaf_rw_def(ref_, dn);
    let ci = (if (al_truthy(&(d)) && (!(al_eq(tail(d), sym("param"))))) { tail(d) } else { None });
    let xo = if (al_truthy(&(ci)) &&
            (xa_be_leaf_rw_rt_sym(ci) == "rt_w1d_u64_to_val") &&
            (xa_list_len(xa_air_inst_args(ci)) == 2)) {
        xa_be_leaf_rw_arg(ci, 1)
    } else {
        None
    };
    let xn = (if al_truthy(&(xo)) { xa_be_leaf_rw_vname(xo) } else { None });
    if (!(al_truthy(&(xn)) && (xa_be_leaf_rw_ty(ref_, xn) == "i64"))) {
        sym("fail")
    } else {
        let ra = xa_be_leaf_rw_an(ref_);
        let ref1 = head(ra);
        let an = tail(ra);
        let av = (if al_eq(an, sym("fail")) { None } else { xa_be_leaf_rw_av(an, head(d), xo) });
        if (av.is_none() || (xa_be_leaf_iv_uhi(av) > 1152921504606846975)) {
            sym("fail")
        } else {
            let fr = xa_be_leaf_rw_fresh(ref1, concat(dn, "_fx"));
            let sh = head(fr);
            let i1 = xa_be_leaf_rw_mk(sh, "i64", "l.shl", vec![xo, vec![sym("imm-i"), 3]]);
            let i2 = xa_be_leaf_rw_mk(dn, "val", "l.fix.word", vec![vec![sym("var"), sh]]);
            let r1 = xa_be_leaf_rw_repl_inst_many(tail(fr), head(d), ci, vec![i1, i2]);
            xa_be_leaf_rw_dirty(xa_be_leaf_rw_log(r1, vec![sym("r5u"), head(d), dn, "call.rt"]))
        }
    }
}

/// Canonical `val-bool` immediate of a `h.const t` / `h.const nil` value name, or nil.
pub fn xa_be_leaf_rw_bool_const(ref_: Val, n: Val) -> Val {
    let i = xa_be_leaf_rw_dop(ref_, n, "h.const");
    if i.is_none() {
        None
    } else if (xa_be_leaf_rw_arg(i, 0) == vec![sym("imm-t")]) {
        vec![sym("imm-i"), 1]
    } else if (xa_be_leaf_rw_arg(i, 0) == vec![sym("imm-nil")]) {
        vec![sym("imm-i"), 0]
    } else {
        None
    }
}

/// Canonical operand of a `val-bool` producer operand o (constant or member of the `val-bool` set), or nil.
pub fn xa_be_leaf_rw_vb_op(ref_: Val, o: Val) -> Val {
    let n = xa_be_leaf_rw_vname(o);
    if n.is_none() {
        None
    } else if al_truthy(&(xa_be_leaf_rw_bool_const(ref_, n))) {
        xa_be_leaf_rw_bool_const(ref_, n)
    } else if (if ref_.get("vb").is_none() { HashMap::new() } else { ref_.get("vb") }).contains_key(n) {
        o
    } else {
        None
    }
}

/// (R7) Canonicalize the `val` select sn of two `val-bool` operands to an `i64` select of `{0, 1}` words, rewriting its
/// whole consumer closure (`ret`, truthiness tests) in the same transaction.
pub fn xa_be_leaf_rw_r7(ref_: Val, sn: Val) -> Val {
    let si = xa_be_leaf_rw_dop(ref_, sn, "l.select");
    let o1 = (if al_truthy(&(si)) { xa_be_leaf_rw_vb_op(ref_, xa_be_leaf_rw_arg(si, 1)) } else { None });
    let o2 = (if al_truthy(&(si)) { xa_be_leaf_rw_vb_op(ref_, xa_be_leaf_rw_arg(si, 2)) } else { None });
    let ws = if (al_truthy(&(o1)) && al_truthy(&(o2)) && (xa_be_leaf_rw_dty(si) == "val")) {
        xa_be_leaf_rw_bool_closure(ref_, vec![sn], vec![sn], None)
    } else {
        sym("fail")
    };
    if al_eq(ws, sym("fail")) {
        sym("fail")
    } else {
        let r1 = xa_be_leaf_rw_retype_dst(ref_, sn, "i64", vec![xa_be_leaf_rw_arg(si, 0), o1, o2]);
        let r2 = xa_be_leaf_rw_truthy_rewrite(r1, ws);
        if (!(al_truthy(&(xa_be_leaf_rw_closure_empty_p(r2, vec![sn]))))) {
            sym("fail")
        } else {
            xa_be_leaf_rw_dirty(
                xa_be_leaf_rw_log(
                    map_put(r2, "vb", xa_be_leaf_rw_set_add(r2.get("vb"), vec![sn])),
                    vec![sym("r7"), sn]
                )
            )
        }
    }
}

/// Canonical `val-bool` operand relative to candidate set C (`h.const t`/`nil`, `vb`, or in C), or nil.
pub fn xa_be_leaf_rw_r7b_op(ref_: Val, cm: Val, o: Val) -> Val {
    let n = xa_be_leaf_rw_vname(o);
    if n.is_none() {
        None
    } else if al_truthy(&(xa_be_leaf_rw_bool_const(ref_, n))) {
        xa_be_leaf_rw_bool_const(ref_, n)
    } else if cm.contains_key(n) {
        o
    } else if (if ref_.get("vb").is_none() { HashMap::new() } else { ref_.get("vb") }).contains_key(n) {
        o
    } else {
        None
    }
}

/// Grow candidate `val-bool` set C: `val` `l.select` of two `val-bool` operands, and non-entry `val` block parameters
/// with `>= 1` use whose EVERY incoming reference passes a `val-bool` operand.
pub fn xa_be_leaf_rw_r7b_grow(ref_: Val, cm: Val) -> Val {
    let cm1 = xa_be_leaf_rw_r7b_grow_ns(ref_, ref_.get("order"), cm);
    if (cm1.len() == cm.len()) {
        cm
    } else {
        xa_be_leaf_rw_r7b_grow(ref_, cm1)
    }
}

pub fn xa_be_leaf_rw_r7b_grow_ns(ref_: Val, ns: Val, cm: Val) -> Val {
    if ns.is_none() {
        cm
    } else {
        let bn = head(ns);
        let b = xa_be_leaf_rw_blk(ref_, bn);
        let c1 = xa_be_leaf_rw_r7b_grow_is(ref_, xa_be_leaf_rb_insts(b), cm);
        let c2 = if (bn == head(ref_.get("order"))) {
            c1
        } else {
            xa_be_leaf_rw_r7b_grow_ps(ref_, xa_be_leaf_rb_params(b), 0, xa_be_leaf_rw_refs_to(ref_, bn), c1)
        };
        xa_be_leaf_rw_r7b_grow_ns(ref_, tail(ns), c2)
    }
}

pub fn xa_be_leaf_rw_r7b_grow_is(ref_: Val, is: Val, cm: Val) -> Val {
    if is.is_none() {
        cm
    } else if al_truthy(&({
        let i = head(is);
        if (xa_be_leaf_rw_op(i) == "l.select") {
            if (xa_be_leaf_rw_dty(i) == "val") {
                if (!cm.contains_key(xa_be_leaf_rw_d0(i))) {
                    if al_truthy(&(xa_be_leaf_rw_r7b_op(ref_, cm, xa_be_leaf_rw_arg(i, 1)))) {
                        xa_be_leaf_rw_r7b_op(ref_, cm, xa_be_leaf_rw_arg(i, 2))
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
    })) {
        xa_be_leaf_rw_r7b_grow_is(ref_, tail(is), map_put(cm, xa_be_leaf_rw_d0(head(is)), sym("sel")))
    } else {
        xa_be_leaf_rw_r7b_grow_is(ref_, tail(is), cm)
    }
}

pub fn xa_be_leaf_rw_r7b_grow_ps(ref_: Val, ps: Val, j: Val, rs: Val, cm: Val) -> Val {
    if ps.is_none() {
        cm
    } else if al_truthy(&({
        let pn = head(head(ps));
        if pairp(rs) {
            if (xa_air_v_param_type(head(ps)).to_string() == "val") {
                if (!cm.contains_key(pn)) {
                    if (xa_be_leaf_rw_nuses(ref_, pn) > 0) {
                        xa_be_leaf_rw_r7b_args_ok_p(ref_, cm, rs, j)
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
    })) {
        xa_be_leaf_rw_r7b_grow_ps(ref_, tail(ps), al_wrap((j + 1)), rs, map_put(cm, head(head(ps)), sym("param")))
    } else {
        xa_be_leaf_rw_r7b_grow_ps(ref_, tail(ps), al_wrap((j + 1)), rs, cm)
    }
}

pub fn xa_be_leaf_rw_r7b_args_ok_p(ref_: Val, cm: Val, rs: Val, j: Val) -> Val {
    if rs.is_none() {
        true
    } else if al_truthy(&(xa_be_leaf_rw_r7b_op(ref_, cm, nth(j, nth(2, head(rs)))))) {
        xa_be_leaf_rw_r7b_args_ok_p(ref_, cm, tail(rs), j)
    } else {
        None
    }
}

/// Prune C to the greatest closed subset whose every member has ONLY admitted `val-bool` producers and consumers.
pub fn xa_be_leaf_rw_r7b_prune(ref_: Val, cm: Val) -> Val {
    let cm1 = xa_be_leaf_rw_r7b_keep(ref_, cm, map_keys(cm), HashMap::new());
    if (cm1.len() == cm.len()) {
        cm
    } else {
        xa_be_leaf_rw_r7b_prune(ref_, cm1)
    }
}

pub fn xa_be_leaf_rw_r7b_keep(ref_: Val, cm: Val, ks: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let v = head(ks);
        xa_be_leaf_rw_r7b_keep(ref_, cm, tail(ks), if (al_truthy(&(xa_be_leaf_rw_r7b_prod_ok_p(ref_, cm, v))) &&
                al_truthy(&(xa_be_leaf_rw_r7b_uses_ok_p(ref_, cm, v, xa_be_leaf_rw_sites(ref_, v))))) {
            map_put(acc, v, cm.get(v))
        } else {
            acc
        })
    }
}

pub fn xa_be_leaf_rw_r7b_prod_ok_p(ref_: Val, cm: Val, v: Val) -> Val {
    let d = xa_be_leaf_rw_def(ref_, v);
    if d.is_none() {
        None
    } else if al_eq(tail(d), sym("param")) {
        let b = xa_be_leaf_rw_blk(ref_, head(d));
        let j = xa_be_leaf_rw_pidx(xa_be_leaf_rb_params(b), v, 0);
        if al_truthy(&(j)) {
            xa_be_leaf_rw_r7b_args_ok_p(ref_, cm, xa_be_leaf_rw_refs_to(ref_, head(d)), j)
        } else {
            None
        }
    } else {
        if al_truthy(&(xa_be_leaf_rw_r7b_op(ref_, cm, xa_be_leaf_rw_arg(tail(d), 1)))) {
            xa_be_leaf_rw_r7b_op(ref_, cm, xa_be_leaf_rw_arg(tail(d), 2))
        } else {
            None
        }
    }
}

pub fn xa_be_leaf_rw_r7b_uses_ok_p(ref_: Val, cm: Val, v: Val, ss: Val) -> Val {
    if ss.is_none() {
        true
    } else {
        let s = head(ss);
        let i = nth(2, s);
        let op = (if al_eq(nth(1, s), sym("inst")) { xa_be_leaf_rw_op(i) } else { "" });
        let ks = map_keys(cm);
        if al_truthy(&((if al_truthy(&(xa_be_leaf_rw_edge_site_p(ref_, s, v, ks))) { true } else { (if ((op == "l.select") &&
                cm.contains_key(xa_be_leaf_rw_d0(i)) &&
                (!(al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i, 0), v)))))) { true } else { (if (al_eq(nth(1, s), sym("term")) &&
                (xa_air_term_op(i).to_string() == "ret") &&
                ((ref_.get("cret") == "bool") || (ref_.get("cret") == "void"))) { true } else { (if ((op == "l.val.bits") &&
                al_truthy(&(xa_be_leaf_rw_bool_word_ok_p(
                    ref_,
                    ks,
                    xa_be_leaf_rw_sites(ref_, xa_be_leaf_rw_d0(i)),
                    xa_be_leaf_rw_d0(i)
                )))) { true } else { None }) }) }) }))) {
            xa_be_leaf_rw_r7b_uses_ok_p(ref_, cm, v, tail(ss))
        } else {
            None
        }
    }
}

/// Collect `(v . w)` for every `l.val.bits` word reading any v in ks.
pub fn xa_be_leaf_rw_r7b_words(ref_: Val, ks: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        xa_be_leaf_rw_r7b_words(ref_, tail(ks), xa_be_leaf_rw_r7b_words_v(head(ks), xa_be_leaf_rw_sites(ref_, head(ks)), acc))
    }
}

pub fn xa_be_leaf_rw_r7b_words_v(v: Val, ss: Val, acc: Val) -> Val {
    if ss.is_none() {
        acc
    } else if (al_eq(nth(1, head(ss)), sym("inst")) && (xa_be_leaf_rw_op(nth(2, head(ss))) == "l.val.bits")) {
        xa_be_leaf_rw_r7b_words_v(v, tail(ss), cons(cons(v, xa_be_leaf_rw_d0(nth(2, head(ss)))), acc))
    } else {
        xa_be_leaf_rw_r7b_words_v(v, tail(ss), acc)
    }
}

/// Rewrite `h.const t` / `h.const nil` edge arguments targeting block parameters in cm across all terminators.
pub fn xa_be_leaf_rw_r7b_edges(ref_: Val, cm: Val, ns: Val) -> Val {
    if ns.is_none() {
        ref_
    } else {
        let bn = head(ns);
        let tm = xa_be_leaf_rb_term(xa_be_leaf_rw_blk(ref_, bn));
        let ntm = xa_air_mk_term(
            xa_air_term_op(tm),
            xa_be_leaf_rw_r7b_eops(ref_, cm, xa_air_term_args(tm), None),
            xa_air_term_src(tm),
            xa_air_term_attrs(tm)
        );
        xa_be_leaf_rw_r7b_edges(xa_be_leaf_rw_set_term(ref_, bn, ntm), cm, tail(ns))
    }
}

pub fn xa_be_leaf_rw_r7b_eops(ref_: Val, cm: Val, os: Val, acc: Val) -> Val {
    if os.is_none() {
        reverse(acc)
    } else if (pairp(head(os)) && al_eq(head(head(os)), sym("blk-ref"))) {
        let b = xa_be_leaf_rw_blk(ref_, nth(1, head(os)));
        xa_be_leaf_rw_r7b_eops(ref_, cm, tail(os), cons(
            vec![
                sym("blk-ref"),
                nth(1, head(os)),
                xa_be_leaf_rw_r7b_eargs(ref_, cm, nth(2, head(os)), xa_be_leaf_rb_params(b), None)
            ],
            acc
        ))
    } else if (pairp(head(os)) &&
        al_eq(head(head(os)), sym("sw-arm")) &&
        pairp(nth(2, head(os))) &&
        al_eq(head(nth(2, head(os))), sym("blk-ref"))) {
        let br = nth(2, head(os));
        let b = xa_be_leaf_rw_blk(ref_, nth(1, br));
        xa_be_leaf_rw_r7b_eops(ref_, cm, tail(os), cons(
            vec![
                sym("sw-arm"),
                nth(1, head(os)),
                vec![
                    sym("blk-ref"),
                    nth(1, br),
                    xa_be_leaf_rw_r7b_eargs(ref_, cm, nth(2, br), xa_be_leaf_rb_params(b), None)
                ]
            ],
            acc
        ))
    } else {
        xa_be_leaf_rw_r7b_eops(ref_, cm, tail(os), cons(head(os), acc))
    }
}

pub fn xa_be_leaf_rw_r7b_eargs(ref_: Val, cm: Val, as_: Val, ps: Val, acc: Val) -> Val {
    if (as_.is_none() || ps.is_none()) {
        reverse(acc)
    } else {
        let a = head(as_);
        let pn = head(head(ps));
        let na = if cm.contains_key(pn) {
            {
                let c = xa_be_leaf_rw_r7b_op(ref_, cm, a);
                if al_truthy(&(c)) {
                    c
                } else {
                    a
                }
            }
        } else {
            a
        };
        xa_be_leaf_rw_r7b_eargs(ref_, cm, tail(as_), tail(ps), cons(na, acc))
    }
}

/// Retype every `l.select` and block parameter in cm to `i64` (rewriting select const operands to 0/1).
pub fn xa_be_leaf_rw_r7b_retype(ref_: Val, cm: Val, ks: Val) -> Val {
    if ks.is_none() {
        ref_
    } else {
        let v = head(ks);
        let k = cm.get(head(ks));
        xa_be_leaf_rw_r7b_retype(if al_eq(k, sym("param")) {
            xa_be_leaf_rw_retype_param(ref_, v, "i64")
        } else {
            {
                let si = xa_be_leaf_rw_dinst(ref_, v);
                xa_be_leaf_rw_retype_dst(
                    ref_,
                    v,
                    "i64",
                    vec![
                        xa_be_leaf_rw_arg(si, 0),
                        xa_be_leaf_rw_r7b_op(ref_, cm, xa_be_leaf_rw_arg(si, 1)),
                        xa_be_leaf_rw_r7b_op(ref_, cm, xa_be_leaf_rw_arg(si, 2))
                    ]
                )
            }
        }, cm, tail(ks))
    }
}

/// (R7b) Promote the maximal closed `val-bool` network of `val` `l.select`s and non-entry `val` block parameters to
/// canonical `{0, 1}` `i64` words (unlocking `-> bool` joins, boolean helpers, and `eq` of booleans without `rt_val_t`).
pub fn xa_be_leaf_rw_r7b(ref_: Val) -> Val {
    let cm = xa_be_leaf_rw_r7b_prune(ref_, xa_be_leaf_rw_r7b_grow(ref_, HashMap::new()));
    if (cm.len() == 0) {
        sym("fail")
    } else {
        let ks = map_keys(cm);
        let ws = xa_be_leaf_rw_r7b_words(ref_, ks, None);
        let r1 = xa_be_leaf_rw_r7b_edges(ref_, cm, ref_.get("order"));
        let r2 = xa_be_leaf_rw_r7b_retype(r1, cm, ks);
        let r3 = xa_be_leaf_rw_bool_words_rw(r2, ks, ws);
        if (!(al_truthy(&(xa_be_leaf_rw_closure_empty_p(r3, ks))))) {
            sym("fail")
        } else {
            xa_be_leaf_rw_dirty(xa_be_leaf_rw_log(map_put(r3, "vb", xa_be_leaf_rw_set_add(r3.get("vb"), ks)), vec![sym("r7b"), ks]))
        }
    }
}

/// Uniform AIR return type of C return type cret: `"f64"` for `f64`, `"i64"` for every other admitted type.
pub fn xa_be_leaf_rw_uniform_ret(cret: Val) -> Val {
    if (cret == "f64") {
        "f64"
    } else {
        "i64"
    }
}

/// AIR type of SSA name n in ref ("" when unknown).
pub fn xa_be_leaf_rw_ty(ref_: Val, n: Val) -> Val {
    let d = xa_be_leaf_rw_def(ref_, n);
    if d.is_none() {
        ""
    } else if al_eq(tail(d), sym("param")) {
        (xa_air_v_param_type(xa_be_leaf_rw_find_param(xa_be_leaf_rb_params(xa_be_leaf_rw_blk(ref_, head(d))), n))).to_string()
    } else {
        xa_be_leaf_rw_dty(tail(d))
    }
}

/// Sort class of the `ret` operand name v at block bn: `('fx n-or-nil av)` (`val-fx`, with the constant n of an
/// in-range `h.const`), `('vb)`, `('bool k)` (a `t`/`nil` constant), `('raw rp av)` (`i64-raw` with provenance),
/// `('f64)`, or nil (no sort: declines).
pub fn xa_be_leaf_rw_ret_class(ref_: Val, an: Val, bn: Val, v: Val) -> Val {
    let ty = xa_be_leaf_rw_ty(ref_, v);
    let hc = xa_be_leaf_rw_dop(ref_, v, "h.const");
    let av = xa_be_leaf_rw_av(an, bn, vec![sym("var"), v]);
    if (ty == "f64") {
        vec![sym("f64")]
    } else if ((ty == "i64") &&
        (if ref_.get("vb").is_none() { HashMap::new() } else { ref_.get("vb") }).contains_key(v)) {
        vec![sym("vb")]
    } else if (ty == "i64") {
        if ref_.get("rp").contains_key(v) {
            vec![sym("raw"), ref_.get("rp").get(v), av]
        } else {
            None
        }
    } else if ((ty == "val") && al_truthy(&(hc)) && al_truthy(&(xa_be_leaf_rw_bool_const(ref_, v)))) {
        vec![sym("bool"), nth(1, xa_be_leaf_rw_bool_const(ref_, v))]
    } else if ((ty == "val") &&
        al_truthy(&(hc)) &&
        pairp(xa_be_leaf_rw_arg(hc, 0)) &&
        al_eq(head(xa_be_leaf_rw_arg(hc, 0)), sym("imm-i")) &&
        al_truthy(&(xa_be_leaf_iv_fix_p(nth(1, xa_be_leaf_rw_arg(hc, 0)))))) {
        vec![sym("fx"), nth(1, xa_be_leaf_rw_arg(hc, 0)), av]
    } else if ((ty == "val") && al_truthy(&(xa_be_leaf_iv_z(av)))) {
        vec![sym("fx"), None, av]
    } else {
        None
    }
}

/// Conversion plan of class cl for C return type cret: `('imm n)`, `('var)`, `('sar)`, `('chk-sar lo hi)` (tagged
/// word range then `sar 3`), `('chk-s lo hi)` / `('chk-u hi)` (raw word range), or nil (declines).
pub fn xa_be_leaf_rw_r6_plan(cl: Val, cret: Val) -> Val {
    let k = (if pairp(cl) { head(cl) } else { None });
    if k.is_none() {
        if (cret == "void") {
            vec![sym("imm"), 0]
        } else {
            None
        }
    } else if (cret == "void") {
        vec![sym("imm"), 0]
    } else if (cret == "f64") {
        if al_eq(k, sym("f64")) {
            vec![sym("var")]
        } else {
            None
        }
    } else if (cret == "bool") {
        if al_eq(k, sym("vb")) {
            vec![sym("var")]
        } else if al_eq(k, sym("fx")) {
            vec![sym("imm"), 1]
        } else if al_eq(k, sym("bool")) {
            vec![sym("imm"), nth(1, cl)]
        } else {
            None
        }
    } else if al_eq(k, sym("fx")) {
        xa_be_leaf_rw_r6_fx(nth(1, cl), nth(2, cl), cret)
    } else if al_eq(k, sym("raw")) {
        xa_be_leaf_rw_r6_raw(nth(1, cl), nth(2, cl), cret)
    } else {
        None
    }
}

pub fn xa_be_leaf_rw_r6_fx(n: Val, av: Val, cret: Val) -> Val {
    let rng = (if ((cret == "i64") || (cret == "int")) { vec![xa_be_leaf_iv_smin(), xa_be_leaf_iv_smax()] } else { (if (cret == "u64") { vec![0, xa_be_leaf_iv_smax()] } else { (if (cret == "i32") { vec![(0 - xa_be_leaf_iv_pow2(34)), (xa_be_leaf_iv_pow2(34) - 8)] } else { (if (cret == "u32") { vec![0, (xa_be_leaf_iv_pow2(35) - 8)] } else { None }) }) }) });
    let lo = (if al_truthy(&(rng)) { nth(0, rng) } else { 0 });
    let hi = (if al_truthy(&(rng)) { nth(1, rng) } else { 0 });
    if rng.is_none() {
        None
    } else if (al_truthy(&(n)) && ((8 * n) >= lo) && ((8 * n) <= hi)) {
        vec![sym("imm"), n]
    } else if ((xa_be_leaf_iv_lo(av) >= lo) && (xa_be_leaf_iv_hi(av) <= hi)) {
        vec![sym("sar")]
    } else {
        vec![sym("chk-sar"), lo, hi]
    }
}

pub fn xa_be_leaf_rw_s_in_p(av: Val, lo: Val, hi: Val) -> Val {
    ((xa_be_leaf_iv_lo(av) >= lo) && (xa_be_leaf_iv_hi(av) <= hi))
}

pub fn xa_be_leaf_rw_r6_raw(rp: Val, av: Val, cret: Val) -> Val {
    let m63 = xa_be_leaf_iv_smax();
    let m31 = (xa_be_leaf_iv_pow2(31) - 1);
    let m32 = (xa_be_leaf_iv_pow2(32) - 1);
    let n31 = (0 - xa_be_leaf_iv_pow2(31));
    if ((cret == "i64") || (cret == "int")) {
        if al_eq(rp, sym("signed")) {
            vec![sym("var")]
        } else if (xa_be_leaf_iv_uhi(av) <= m63) {
            vec![sym("var")]
        } else {
            vec![sym("chk-u"), m63]
        }
    } else if (cret == "u64") {
        if al_eq(rp, sym("unsigned")) {
            vec![sym("var")]
        } else if (xa_be_leaf_iv_lo(av) >= 0) {
            vec![sym("var")]
        } else {
            vec![sym("chk-u"), m63]
        }
    } else if (cret == "i32") {
        if al_eq(rp, sym("signed")) {
            if al_truthy(&(xa_be_leaf_rw_s_in_p(av, n31, m31))) {
                vec![sym("var")]
            } else {
                vec![sym("chk-s"), n31, m31]
            }
        } else if (xa_be_leaf_iv_uhi(av) <= m31) {
            vec![sym("var")]
        } else {
            vec![sym("chk-u"), m31]
        }
    } else if (cret == "u32") {
        if al_truthy(&(if al_eq(rp, sym("signed")) {
            xa_be_leaf_rw_s_in_p(av, 0, m32)
        } else {
            (xa_be_leaf_iv_uhi(av) <= m32)
        })) {
            vec![sym("var")]
        } else {
            vec![sym("chk-u"), m32]
        }
    } else {
        None
    }
}

/// Fresh names `(n1 n2 ...)` from bases, threading ref: returns `(names . ref)`.
pub fn xa_be_leaf_rw_freshes(ref_: Val, bases: Val, acc: Val) -> Val {
    if bases.is_none() {
        cons(reverse(acc), ref_)
    } else {
        let r = xa_be_leaf_rw_fresh(ref_, head(bases));
        xa_be_leaf_rw_freshes(tail(r), tail(bases), cons(head(r), acc))
    }
}

/// Instruction `(= (d ty) (op args...))`.
pub fn xa_be_leaf_rw_mk(d: Val, ty: Val, op: Val, args: Val) -> Val {
    xa_air_mk_inst(vec![vec![d, ty]], op, args, None, None, None)
}

/// Range-check instructions on word operand x for `x in [lo, hi]` (signed view; `lo = 0` folds to one unsigned
/// compare) or unsigned `x <= hi` (lo nil): `(insts . ck-name)`, threading fresh names from base.
pub fn xa_be_leaf_rw_chk_insts(ref_: Val, base: Val, x: Val, lo: Val, hi: Val) -> Val {
    let fr = xa_be_leaf_rw_freshes(ref_, vec![concat(base, "_rca"), concat(base, "_rck")], None);
    let a = nth(0, head(fr));
    let ck = nth(1, head(fr));
    if (lo.is_none() || (lo == 0)) {
        vec![tail(fr), vec![xa_be_leaf_rw_mk(ck, "b1", "l.ule", vec![x, vec![sym("imm-i"), hi]])], ck]
    } else {
        vec![
            tail(fr),
            vec![
                xa_be_leaf_rw_mk(a, "i64", "l.sub", vec![x, vec![sym("imm-i"), lo]]),
                xa_be_leaf_rw_mk(ck, "b1", "l.ule", vec![vec![sym("var"), a], vec![sym("imm-i"), (hi - lo)]])
            ],
            ck
        ]
    }
}

/// (R6) Lower the C-ABI return conversion of the reachable `ret` of block bn in that block (Section 3.4 return matrix);
/// an unproven range inserts a `PRE` range check whose failure edge enters a fresh cold `(trap "leaf_bail")` block
/// (the R0 bail block), legal only at `touched-effect == false`.
pub fn xa_be_leaf_rw_r6(ref_: Val, bn: Val) -> Val {
    let ra = xa_be_leaf_rw_an(ref_);
    let ref1 = head(ra);
    let an = tail(ra);
    let b = xa_be_leaf_rw_blk(ref1, bn);
    let ta = if (al_truthy(&(b)) && (xa_be_leaf_rw_top(b) == "ret")) {
        xa_air_term_args(xa_be_leaf_rb_term(b))
    } else {
        None
    };
    let v = (if (al_truthy(&(ta)) && tail(ta).is_none()) { xa_be_leaf_rw_vname(head(ta)) } else { None });
    let done = (if ref1.get("conv").is_none() { HashMap::new() } else { ref1.get("conv") }).contains_key(bn);
    let cret = ref1.get("cret");
    let plan = (if (al_truthy(&(v)) && (!al_truthy(&(done))) && (!(al_eq(an, sym("fail"))))) { xa_be_leaf_rw_r6_plan(xa_be_leaf_rw_ret_class(ref1, an, bn, v), cret) } else { (if (al_truthy(&(ta)) && (!al_truthy(&(done))) && (cret == "void")) { vec![sym("imm"), 0] } else { None }) });
    if plan.is_none() {
        sym("fail")
    } else if ((head(plan).to_string().len() >= 3) &&
        ((&head(plan).to_string()[0..3] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "chk") &&
        (xa_be_leaf_rw_touched(ref1).contains_key(bn) ||
            al_truthy(&(xa_be_leaf_rw_nonpre_blk_at_p(ref1, an, bn, b))))) {
        sym("fail")
    } else {
        xa_be_leaf_rw_dirty(
            xa_be_leaf_rw_log(
                xa_be_leaf_rw_conv_add(xa_be_leaf_rw_r6_apply(ref1, bn, b, v, plan), bn),
                vec![sym("r6"), bn, head(plan)]
            )
        )
    }
}

/// Apply conversion plan to ret block bn returning v.
pub fn xa_be_leaf_rw_r6_apply(ref_: Val, bn: Val, b: Val, v: Val, plan: Val) -> Val {
    let k = head(plan);
    let is = xa_be_leaf_rb_insts(b);
    if al_eq(k, sym("imm")) {
        xa_be_leaf_rw_set_term(
            ref_,
            bn,
            xa_air_mk_term("ret", vec![vec![sym("imm-i"), nth(1, plan)]], None, None)
        )
    } else if al_eq(k, sym("var")) {
        ref_
    } else if al_eq(k, sym("sar")) {
        let fr = xa_be_leaf_rw_freshes(ref_, vec![concat(bn, "_rcw"), concat(bn, "_rcd")], None);
        let w = nth(0, head(fr));
        let d = nth(1, head(fr));
        xa_be_leaf_rw_put_blk(
            tail(fr),
            xa_be_leaf_rb_mk(
                bn,
                xa_be_leaf_rb_params(b),
                xa_append_fast(
                    is,
                    vec![
                        xa_be_leaf_rw_mk(w, "i64", "l.val.bits", vec![vec![sym("var"), v]]),
                        xa_be_leaf_rw_mk(d, "i64", "l.sar", vec![vec![sym("var"), w], vec![sym("imm-i"), 3]])
                    ]
                ),
                xa_air_mk_term("ret", vec![vec![sym("var"), d]], None, None),
                xa_be_leaf_rb_attrs(b)
            )
        )
    } else {
        xa_be_leaf_rw_r6_chk(ref_, bn, b, v, plan)
    }
}

/// Range-checked conversion: block bn ends `br ck ok bail`, `ok` returns the converted word, `bail` is cold
/// `(trap "leaf_bail")`.
pub fn xa_be_leaf_rw_r6_chk(ref_: Val, bn: Val, b: Val, v: Val, plan: Val) -> Val {
    let sar_p = al_eq(head(plan), sym("chk-sar"));
    let fr = xa_be_leaf_rw_freshes(ref_, vec![concat(bn, "_rcw"), concat(bn, "_rcd"), concat(bn, "_rok"), concat(bn, "_rbail")], None);
    let w = nth(0, head(fr));
    let d = nth(1, head(fr));
    let okn = nth(2, head(fr));
    let bln = nth(3, head(fr));
    let x = (if al_truthy(&(sar_p)) { vec![sym("var"), w] } else { vec![sym("var"), v] });
    let ci = xa_be_leaf_rw_chk_insts(tail(fr), bn, x, (if al_eq(head(plan), sym("chk-u")) { None } else { nth(1, plan) }), (if al_eq(head(plan), sym("chk-u")) { nth(1, plan) } else { nth(2, plan) }));
    let pre = if al_truthy(&(sar_p)) {
        vec![xa_be_leaf_rw_mk(w, "i64", "l.val.bits", vec![vec![sym("var"), v]])]
    } else {
        None
    };
    let r1 = xa_be_leaf_rw_put_blk(
        nth(0, ci),
        xa_be_leaf_rb_mk(
            bn,
            xa_be_leaf_rb_params(b),
            xa_append_fast(xa_be_leaf_rb_insts(b), xa_append_fast(pre, nth(1, ci))),
            xa_air_mk_term(
                "br",
                vec![vec![sym("var"), nth(2, ci)], vec![sym("blk-ref"), okn, None], vec![sym("blk-ref"), bln, None]],
                None,
                None
            ),
            xa_be_leaf_rb_attrs(b)
        )
    );
    let r2 = xa_be_leaf_rw_put_blk(
        r1,
        xa_be_leaf_rb_mk(
            okn,
            None,
            if al_truthy(&(sar_p)) {
                vec![xa_be_leaf_rw_mk(d, "i64", "l.sar", vec![vec![sym("var"), w], vec![sym("imm-i"), 3]])]
            } else {
                None
            },
            xa_air_mk_term(
                "ret",
                vec![(if al_truthy(&(sar_p)) { vec![sym("var"), d] } else { vec![sym("var"), v] })],
                None,
                None
            ),
            None
        )
    );
    let r3 = xa_be_leaf_rw_put_blk(
        r2,
        xa_be_leaf_rb_mk(bln, None, None, xa_be_leaf_rw_bail_term(), vec!["cold"])
    );
    xa_be_leaf_rw_conv_add(xa_be_leaf_rw_log(
        xa_be_leaf_rw_log(
            map_put(r3, "order", xa_be_leaf_rw_splice(r3.get("order"), bn, vec![bn, okn, bln])),
            vec![sym("r0"), bln, sym("bail")]
        ),
        vec![sym("r6ok"), okn]
    ), okn)
}

/// Mark ret block bn converted.
pub fn xa_be_leaf_rw_conv_add(ref_: Val, bn: Val) -> Val {
    map_put(ref_, "conv", map_put((if ref_.get("conv").is_none() { HashMap::new() } else { ref_.get("conv") }), bn, true))
}

/// Ret blocks of ref, in order.
pub fn xa_be_leaf_rw_ret_blks(ref_: Val, ns: Val) -> Val {
    xa_be_leaf_rw_ret_blks_acc(ref_, ns, None)
}

pub fn xa_be_leaf_rw_ret_blks_acc(ref_: Val, ns: Val, acc: Val) -> Val {
    if ns.is_none() {
        reverse(acc)
    } else if (xa_be_leaf_rw_top(xa_be_leaf_rw_blk(ref_, head(ns))) == "ret") {
        xa_be_leaf_rw_ret_blks_acc(ref_, tail(ns), cons(head(ns), acc))
    } else {
        xa_be_leaf_rw_ret_blks_acc(ref_, tail(ns), acc)
    }
}

/// True when the ret operand of block bn has the uniform type ty.
pub fn xa_be_leaf_rw_ret_ty_ok_p(ref_: Val, bn: Val, ty: Val) -> Val {
    let ta = xa_air_term_args(xa_be_leaf_rb_term(xa_be_leaf_rw_blk(ref_, bn)));
    let o = (if pairp(ta) { head(ta) } else { None });
    if pairp(ta) {
        if tail(ta).is_none() {
            (if (pairp(o) && al_eq(head(o), sym("imm-i"))) { (ty == "i64") } else { (if al_truthy(&(xa_be_leaf_rw_vname(o))) { (xa_be_leaf_rw_ty(ref_, xa_be_leaf_rw_vname(o)) == ty) } else { None }) })
        } else {
            None
        }
    } else {
        None
    }
}

/// (R6, final) Once every reachable `ret` is converted, the function return type becomes the uniform type.
pub fn xa_be_leaf_rw_r6_final(ref_: Val) -> Val {
    let ty = xa_be_leaf_rw_uniform_ret(ref_.get("cret"));
    let rb = xa_be_leaf_rw_ret_blks(ref_, ref_.get("order"));
    let conv = (if ref_.get("conv").is_none() { HashMap::new() } else { ref_.get("conv") });
    if (pairp(rb) && al_truthy(&(xa_be_leaf_rw_all_conv_p(ref_, rb, conv, ty)))) {
        xa_be_leaf_rw_dirty(xa_be_leaf_rw_log(map_put(ref_, "rets", vec![ty]), vec![sym("r6"), sym("final"), ty]))
    } else {
        sym("fail")
    }
}

pub fn xa_be_leaf_rw_all_conv_p(ref_: Val, rb: Val, conv: Val, ty: Val) -> Val {
    if rb.is_none() {
        true
    } else if (conv.contains_key(head(rb)) && al_truthy(&(xa_be_leaf_rw_ret_ty_ok_p(ref_, head(rb), ty)))) {
        xa_be_leaf_rw_all_conv_p(ref_, tail(rb), conv, ty)
    } else {
        None
    }
}

/// Instruction attrs without keys ks.
pub fn xa_be_leaf_rw_attrs_rm(as_: Val, ks: Val) -> Val {
    xa_be_leaf_rw_attrs_rm_acc(as_, ks, None)
}

pub fn xa_be_leaf_rw_attrs_rm_acc(as_: Val, ks: Val, acc: Val) -> Val {
    if as_.is_none() {
        reverse(acc)
    } else if (pairp(head(as_)) && al_truthy(&(member(head(head(as_)).to_string(), ks)))) {
        xa_be_leaf_rw_attrs_rm_acc(tail(as_), ks, acc)
    } else if al_truthy(&(member(head(as_).to_string(), ks))) {
        xa_be_leaf_rw_attrs_rm_acc(tail(as_), ks, acc)
    } else {
        xa_be_leaf_rw_attrs_rm_acc(tail(as_), ks, cons(head(as_), acc))
    }
}

/// Flip an integer compare opcode when swapping operands `(imm op x) -> (x op' imm)`.
pub fn xa_be_leaf_rw_swap_cmp(op: Val) -> Val {
    if (op == "l.eq") {
        "l.eq"
    } else if (op == "l.ne") {
        "l.ne"
    } else if (op == "l.lt") {
        "l.gt"
    } else if (op == "l.le") {
        "l.ge"
    } else if (op == "l.gt") {
        "l.lt"
    } else if (op == "l.ge") {
        "l.le"
    } else if (op == "l.ult") {
        "l.ugt"
    } else if (op == "l.ule") {
        "l.uge"
    } else if (op == "l.ugt") {
        "l.ult"
    } else if (op == "l.uge") {
        "l.ule"
    } else {
        ""
    }
}

/// Branch slot (`1` true edge, `2` false edge, or nil) of `(op x (imm-i k))` that proves 64-bit `x != 0`, restricted
/// to immediate bounds lowered directly by x86-64 `cmp r, i32` / `test r, r` and AArch64 `cmp-i`/`cmn-i`/`cbz`/`tbz`.
/// For `l.ne`/`l.eq` against 0, matches full-width zero tests; for ordered compares against small signed 32-bit
/// immediates, matches exact sign/range proofs (`x > c >= 0`, `x >= c >= 1`, `x < c <= 0`, `x <= c <= -1`, `u(x) > u`,
/// `u(x) >= u >= 1`) that both MIR verifiers independently re-verify on the final post-peephole machine stream.
pub fn xa_be_leaf_rw_w2_slot(op: Val, k: Val) -> Val {
    let w = xa_be_leaf_iv_word(k);
    let s = head(w);
    let u = tail(w);
    let i32_p = ((s >= -2147483648) && (s <= 2147483647));
    if ((op == "l.ne") && (u == 0)) {
        1
    } else if ((op == "l.eq") && (u == 0)) {
        2
    } else if (!al_truthy(&(i32_p))) {
        None
    } else if ((op == "l.gt") && (s >= 0)) {
        1
    } else if ((op == "l.gt") && (s <= -1)) {
        2
    } else if ((op == "l.le") && (s >= 0)) {
        2
    } else if ((op == "l.le") && (s <= -1)) {
        1
    } else if ((op == "l.ge") && (s >= 1)) {
        1
    } else if ((op == "l.ge") && (s <= 0)) {
        2
    } else if ((op == "l.lt") && (s <= 0)) {
        1
    } else if ((op == "l.lt") && (s >= 1)) {
        2
    } else if (op == "l.ugt") {
        1
    } else if (op == "l.ule") {
        2
    } else if ((op == "l.uge") && (u >= 1)) {
        1
    } else if ((op == "l.ult") && (u >= 1)) {
        2
    } else {
        None
    }
}

/// Extract `(x-name . nz-slot)` from a 64-bit compare instruction ci against an immediate proving `x != 0`, or nil.
pub fn xa_be_leaf_rw_w2_cmp(ci: Val) -> Val {
    let op = (if al_truthy(&(ci)) { xa_be_leaf_rw_op(ci) } else { "" });
    let as_ = (if al_truthy(&(ci)) { xa_air_inst_args(ci) } else { None });
    let a0 = (if pairp(as_) { head(as_) } else { None });
    let a1 = (if (pairp(as_) && pairp(tail(as_))) { nth(1, as_) } else { None });
    if (al_truthy(&(xa_be_leaf_rw_vname(a0))) &&
        pairp(a1) &&
        al_eq(head(a1), sym("imm-i")) &&
        numberp(nth(1, a1))) {
        let sl = xa_be_leaf_rw_w2_slot(op, nth(1, a1));
        if al_truthy(&(sl)) {
            cons(xa_be_leaf_rw_vname(a0), sl)
        } else {
            None
        }
    } else if (al_truthy(&(xa_be_leaf_rw_vname(a1))) &&
        pairp(a0) &&
        al_eq(head(a0), sym("imm-i")) &&
        numberp(nth(1, a0))) {
        let sl = xa_be_leaf_rw_w2_slot(xa_be_leaf_rw_swap_cmp(op), nth(1, a0));
        if al_truthy(&(sl)) {
            cons(xa_be_leaf_rw_vname(a1), sl)
        } else {
            None
        }
    } else {
        None
    }
}

/// W2 witness of divisor dv at block dbn: a surviving nonzero compare (`l.ne`/`l.eq` 0, or ordered nonzero compare
/// `l.gt`/`l.le`/`l.ge`/`l.lt`/`l.ugt`/`l.ule`/`l.uge`/`l.ult` against a signed 32-bit immediate) on a word congruent
/// to dv itself, or on a word w with `Z(w)` and `dv = (l.sar w' 3)` (w, w' congruent), whose nonzero-edge target has
/// that single incoming reference and dominates dbn. Returns `('w2 . sar-p)` or nil.
pub fn xa_be_leaf_rw_w2(ref_: Val, an: Val, dbn: Val, dv: Val) -> Val {
    xa_be_leaf_rw_w2_ns(ref_, an, dbn, dv, ref_.get("order"))
}

pub fn xa_be_leaf_rw_w2_ns(ref_: Val, an: Val, dbn: Val, dv: Val, ns: Val) -> Val {
    if ns.is_none() {
        None
    } else {
        let r = xa_be_leaf_rw_w2_at(ref_, an, dbn, dv, head(ns));
        if al_truthy(&(r)) {
            r
        } else {
            xa_be_leaf_rw_w2_ns(ref_, an, dbn, dv, tail(ns))
        }
    }
}

pub fn xa_be_leaf_rw_w2_at(ref_: Val, an: Val, dbn: Val, dv: Val, tn: Val) -> Val {
    let b = xa_be_leaf_rw_blk(ref_, tn);
    let ta = (if (xa_be_leaf_rw_top(b) == "br") { xa_air_term_args(xa_be_leaf_rb_term(b)) } else { None });
    let ci = (if al_truthy(&(ta)) { xa_be_leaf_rw_dinst(ref_, xa_be_leaf_rw_vname(head(ta))) } else { None });
    let cm = xa_be_leaf_rw_w2_cmp(ci);
    let x = (if al_truthy(&(cm)) { head(cm) } else { None });
    let sl = (if al_truthy(&(cm)) { tail(cm) } else { None });
    let nz = (if al_truthy(&(sl)) { nth(1, nth(sl, ta)) } else { None });
    let cfg = (if al_eq(an, sym("fail")) { None } else { an.get("cfg") });
    let dir_p = if al_truthy(&(x)) {
        if al_truthy(&(cfg)) {
            ((x == dv) || (xa_be_leaf_iv_ckey(cfg, x) == xa_be_leaf_iv_ckey(cfg, dv)))
        } else {
            None
        }
    } else {
        None
    };
    let si = (if al_truthy(&(dir_p)) { None } else { xa_be_leaf_rw_dop(ref_, dv, "l.sar") });
    let sar_p = if al_truthy(&(x)) {
        if al_truthy(&(cfg)) {
            if al_truthy(&(si)) {
                if al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(si, 1), 3))) {
                    if al_truthy(&(xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(si, 0)))) {
                        if (xa_be_leaf_iv_ckey(cfg, x) == xa_be_leaf_iv_ckey(cfg, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(si, 0)))) {
                            xa_be_leaf_iv_z(xa_be_leaf_rw_av(an, tn, vec![sym("var"), x]))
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
    if (al_truthy(&(nz)) &&
        al_truthy(&(cfg)) &&
        (al_truthy(&(dir_p)) || al_truthy(&(sar_p))) &&
        al_truthy(&(xa_be_leaf_rw_single_entry_p(ref_, nz, tn, sl))) &&
        al_truthy(&(xa_be_leaf_iv_bidx(an, nz))) &&
        al_truthy(&(xa_be_leaf_iv_bidx(an, dbn))) &&
        al_truthy(&(xa_be_leaf_iv_dom_p(an.get("idom"), xa_be_leaf_iv_bidx(an, nz), xa_be_leaf_iv_bidx(an, dbn))))) {
        cons(sym("w2"), sar_p)
    } else {
        None
    }
}

/// Index of candidate W2 nonzero-branch witnesses `ckey(x) -> list of (tn nz-bidx x sl)` under analysis an:
/// walks `order` checking `single-entry-p` (constant for 0/1 pred at this two-edge `br` site; in general `refs-to`
/// avoids an `order` scan for 0/1 distinct pred while inspecting terminator edges, and scans `order` on multi-pred joins).
pub fn xa_be_leaf_rw_w2_index(ref_: Val, an: Val) -> Val {
    if al_eq(an, sym("fail")) {
        HashMap::new()
    } else {
        xa_be_leaf_rw_w2i_ns(ref_, an, an.get("cfg"), ref_.get("order"), HashMap::new())
    }
}

pub fn xa_be_leaf_rw_w2i_ns(ref_: Val, an: Val, cfg: Val, ns: Val, wm: Val) -> Val {
    if ns.is_none() {
        wm
    } else {
        let tn = head(ns);
        let b = xa_be_leaf_rw_blk(ref_, tn);
        let ta = if (al_truthy(&(b)) && (xa_be_leaf_rw_top(b) == "br")) {
            xa_air_term_args(xa_be_leaf_rb_term(b))
        } else {
            None
        };
        let ci = (if al_truthy(&(ta)) { xa_be_leaf_rw_dinst(ref_, xa_be_leaf_rw_vname(head(ta))) } else { None });
        let cm = xa_be_leaf_rw_w2_cmp(ci);
        let x = (if al_truthy(&(cm)) { head(cm) } else { None });
        let sl = (if al_truthy(&(cm)) { tail(cm) } else { None });
        let nz = (if al_truthy(&(sl)) { nth(1, nth(sl, ta)) } else { None });
        let nzbi = if (al_truthy(&(nz)) && al_truthy(&(xa_be_leaf_rw_single_entry_p(ref_, nz, tn, sl)))) {
            xa_be_leaf_iv_bidx(an, nz)
        } else {
            None
        };
        if al_truthy(&(nzbi)) {
            let k = xa_be_leaf_iv_ckey(cfg, x);
            let e = vec![tn, nzbi, x, sl];
            let wm1 = map_put(wm, k, cons(e, (if wm.contains_key(k) { wm.get(k) } else { None })));
            xa_be_leaf_rw_w2i_ns(ref_, an, cfg, tail(ns), wm1)
        } else {
            xa_be_leaf_rw_w2i_ns(ref_, an, cfg, tail(ns), wm)
        }
    }
}

/// Indexed W2 lookup for divisor dv at block dbn via `wm` (walks `idom` in `xa-be-leaf-iv-dom-p` per candidate): returns `('w2 . sar-p)` or nil.
pub fn xa_be_leaf_rw_w2_wm(ref_: Val, an: Val, wm: Val, dbn: Val, dv: Val) -> Val {
    let dbi = (if al_eq(an, sym("fail")) { None } else { xa_be_leaf_iv_bidx(an, dbn) });
    if dbi.is_none() {
        None
    } else {
        let cfg = an.get("cfg");
        let idom = an.get("idom");
        let dk = xa_be_leaf_iv_ckey(cfg, dv);
        let d_hit = if wm.contains_key(dk) {
            xa_be_leaf_rw_w2i_hit(an, idom, dbi, wm.get(dk), None)
        } else {
            None
        };
        if al_truthy(&(d_hit)) {
            cons(sym("w2"), None)
        } else {
            let si = xa_be_leaf_rw_dop(ref_, dv, "l.sar");
            let v0 = if (al_truthy(&(si)) && al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(si, 1), 3)))) {
                xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(si, 0))
            } else {
                None
            };
            let sk = (if al_truthy(&(v0)) { xa_be_leaf_iv_ckey(cfg, v0) } else { None });
            if (al_truthy(&(sk)) &&
                wm.contains_key(sk) &&
                al_truthy(&(xa_be_leaf_rw_w2i_hit(an, idom, dbi, wm.get(sk), true)))) {
                cons(sym("w2"), true)
            } else {
                None
            }
        }
    }
}

pub fn xa_be_leaf_rw_w2i_hit(an: Val, idom: Val, dbi: Val, es: Val, need_z: Val) -> Val {
    if es.is_none() {
        None
    } else if al_truthy(&({
        let e = head(es);
        if al_truthy(&(xa_be_leaf_iv_dom_p(idom, nth(1, e), dbi))) {
            if (!al_truthy(&(need_z))) {
                true
            } else {
                xa_be_leaf_iv_z(xa_be_leaf_rw_av(an, nth(0, e), vec![sym("var"), nth(2, e)]))
            }
        } else {
            None
        }
    })) {
        nth(0, head(es))
    } else {
        xa_be_leaf_rw_w2i_hit(an, idom, dbi, tail(es), need_z)
    }
}

/// Return the SOLE W2 witness block name `tn` for divisor dv at block dbn via `wm` (walks `idom` per candidate), or nil when 0 or >= 2.
pub fn xa_be_leaf_rw_w2_sole_wm(ref_: Val, an: Val, wm: Val, dbn: Val, dv: Val) -> Val {
    let dbi = (if al_eq(an, sym("fail")) { None } else { xa_be_leaf_iv_bidx(an, dbn) });
    if dbi.is_none() {
        None
    } else {
        let cfg = an.get("cfg");
        let idom = an.get("idom");
        let dk = xa_be_leaf_iv_ckey(cfg, dv);
        let acc1 = if wm.contains_key(dk) {
            xa_be_leaf_rw_w2i_collect(an, idom, dbi, wm.get(dk), None, None)
        } else {
            None
        };
        if (pairp(acc1) && pairp(tail(acc1))) {
            None
        } else {
            let si = xa_be_leaf_rw_dop(ref_, dv, "l.sar");
            let v0 = if (al_truthy(&(si)) && al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(si, 1), 3)))) {
                xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(si, 0))
            } else {
                None
            };
            let sk = (if al_truthy(&(v0)) { xa_be_leaf_iv_ckey(cfg, v0) } else { None });
            let acc2 = if (al_truthy(&(sk)) && wm.contains_key(sk)) {
                xa_be_leaf_rw_w2i_collect(an, idom, dbi, wm.get(sk), true, acc1)
            } else {
                acc1
            };
            if (pairp(acc2) && tail(acc2).is_none()) {
                head(acc2)
            } else {
                None
            }
        }
    }
}

pub fn xa_be_leaf_rw_w2i_collect(an: Val, idom: Val, dbi: Val, es: Val, need_z: Val, acc: Val) -> Val {
    if (es.is_none() || (pairp(acc) && pairp(tail(acc)))) {
        acc
    } else if al_truthy(&({
        let e = head(es);
        if (!(al_truthy(&(member(nth(0, e), acc))))) {
            if al_truthy(&(xa_be_leaf_iv_dom_p(idom, nth(1, e), dbi))) {
                if (!al_truthy(&(need_z))) {
                    true
                } else {
                    xa_be_leaf_iv_z(xa_be_leaf_rw_av(an, nth(0, e), vec![sym("var"), nth(2, e)]))
                }
            } else {
                None
            }
        } else {
            None
        }
    })) {
        xa_be_leaf_rw_w2i_collect(an, idom, dbi, tail(es), need_z, cons(nth(0, head(es)), acc))
    } else {
        xa_be_leaf_rw_w2i_collect(an, idom, dbi, tail(es), need_z, acc)
    }
}

/// Indexed W1/W2 divisor witness derivation using precomputed `wm`.
pub fn xa_be_leaf_rw_div_wit_wm(ref_: Val, an: Val, wm: Val, dbn: Val, i: Val) -> Val {
    let op = (if al_truthy(&(i)) { xa_be_leaf_rw_op(i) } else { "" });
    if (!(al_truthy(&(i)) &&
        al_truthy(&(xa_be_x64_leaf_in_p(op, vec!["l.sdiv", "l.srem", "l.udiv", "l.urem"]))) &&
        (xa_be_leaf_rw_dty(i) == "i64"))) {
        None
    } else {
        let dvo = xa_be_leaf_rw_arg(i, 1);
        let w1 = (
            pairp(dvo) &&
            (
                al_eq(head(dvo), sym("imm-i")) &&
                (numberp(nth(1, dvo)) && (!(tail(xa_be_leaf_iv_word(nth(1, dvo))) == 0)))
            )
        );
        if al_truthy(&(w1)) {
            cons(sym("w1"), tail(xa_be_leaf_iv_word(nth(1, dvo))))
        } else if ((!(al_eq(an, sym("fail")))) && al_truthy(&(xa_be_leaf_rw_vname(dvo)))) {
            xa_be_leaf_rw_w2_wm(ref_, an, wm, dbn, xa_be_leaf_rw_alias_src(ref_, xa_be_leaf_rw_vname(dvo), 8))
        } else {
            None
        }
    }
}

/// Shared W1/W2 divisor witness derivation for a 64-bit integer division instruction `i` in block `dbn` of `ref`:
/// returns `('w1 . u)` (u nonzero normalized word), `('w2 . sar-p)`, or nil.
pub fn xa_be_leaf_rw_div_wit(ref_: Val, an: Val, dbn: Val, i: Val) -> Val {
    let op = (if al_truthy(&(i)) { xa_be_leaf_rw_op(i) } else { "" });
    if (!(al_truthy(&(i)) &&
        al_truthy(&(xa_be_x64_leaf_in_p(op, vec!["l.sdiv", "l.srem", "l.udiv", "l.urem"]))) &&
        (xa_be_leaf_rw_dty(i) == "i64"))) {
        None
    } else {
        let dvo = xa_be_leaf_rw_arg(i, 1);
        let w1 = (
            pairp(dvo) &&
            (
                al_eq(head(dvo), sym("imm-i")) &&
                (numberp(nth(1, dvo)) && (!(tail(xa_be_leaf_iv_word(nth(1, dvo))) == 0)))
            )
        );
        if al_truthy(&(w1)) {
            cons(sym("w1"), tail(xa_be_leaf_iv_word(nth(1, dvo))))
        } else if ((!(al_eq(an, sym("fail")))) && al_truthy(&(xa_be_leaf_rw_vname(dvo)))) {
            xa_be_leaf_rw_w2(ref_, an, dbn, xa_be_leaf_rw_alias_src(ref_, xa_be_leaf_rw_vname(dvo), 8))
        } else {
            None
        }
    }
}

/// The divisor value itself through single-source block parameters (a non-entry parameter every incoming reference
/// of which passes the same SSA value is that value).
pub fn xa_be_leaf_rw_alias_src(ref_: Val, nm: Val, fuel: Val) -> Val {
    let d = xa_be_leaf_rw_def(ref_, nm);
    let src = if (al_truthy(&(d)) &&
            al_eq(tail(d), sym("param")) &&
            (!(head(d) == head(ref_.get("order")))) &&
            (fuel > 0)) {
        xa_be_leaf_rw_single_src(xa_be_leaf_rw_refs_to(ref_, head(d)), xa_be_leaf_rw_pidx(xa_be_leaf_rb_params(xa_be_leaf_rw_blk(ref_, head(d))), nm, 0), None)
    } else {
        None
    };
    if al_truthy(&(src)) {
        xa_be_leaf_rw_alias_src(ref_, src, al_wrap((fuel - 1)))
    } else {
        nm
    }
}

pub fn xa_be_leaf_rw_single_src(rs: Val, j: Val, acc: Val) -> Val {
    if rs.is_none() {
        acc
    } else if al_truthy(&({
        let a = xa_be_leaf_rw_vname(nth(j, nth(2, head(rs))));
        (if al_truthy(&(a)) { (acc.is_none() || (a == acc)) } else { None })
    })) {
        xa_be_leaf_rw_single_src(tail(rs), j, xa_be_leaf_rw_vname(nth(j, nth(2, head(rs)))))
    } else {
        None
    }
}

/// (R9) Strip every `"u32"` attribute from division dn and attach `(attr nz t)` only with a re-derived full-width
/// witness (inherited `"nz"` is never trusted). Records the witness for the MIR verifier: `('w1 . u)` with u the
/// normalized nonzero divisor word, or `('w2 . sar-p)`.
pub fn xa_be_leaf_rw_r9(ref_: Val, dn: Val) -> Val {
    let ra = xa_be_leaf_rw_an(ref_);
    let ref1 = head(ra);
    let an = tail(ra);
    let d = xa_be_leaf_rw_def(ref1, dn);
    let i = (if (al_truthy(&(d)) && (!(al_eq(tail(d), sym("param"))))) { tail(d) } else { None });
    let op = (if al_truthy(&(i)) { xa_be_leaf_rw_op(i) } else { "" });
    if (i.is_none() ||
        (!(al_truthy(&(xa_be_x64_leaf_in_p(op, vec!["l.sdiv", "l.srem", "l.udiv", "l.urem"]))))) ||
        (!(xa_be_leaf_rw_dty(i) == "i64"))) {
        sym("fail")
    } else {
        let wit = xa_be_leaf_rw_div_wit(ref1, an, head(d), i);
        let as_ = xa_be_leaf_rw_attrs_rm(xa_air_inst_attrs(i), vec!["u32", "nz"]);
        let ni = xa_air_mk_inst(
            xa_air_inst_dsts(i),
            xa_air_inst_op(i),
            xa_air_inst_args(i),
            xa_air_inst_facts(i),
            xa_air_inst_src(i),
            (if al_truthy(&(wit)) { xa_append_fast(as_, vec![vec!["nz", true]]) } else { as_ })
        );
        xa_be_leaf_rw_log(
            map_put(xa_be_leaf_rw_repl_inst(ref1, head(d), i, ni), "nz", map_put((if ref1.get("nz").is_none() { HashMap::new() } else { ref1.get("nz") }), dn, (if al_truthy(&(wit)) { wit } else { sym("none") }))),
            vec![sym("r9"), dn, (if al_truthy(&(wit)) { head(wit) } else { sym("none") })]
        )
    }
}

