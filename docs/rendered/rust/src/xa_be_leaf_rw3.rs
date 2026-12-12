// [Alien pure view (rust) | 49 fns, 0 structs | 0 effectful]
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

/// Nontrapping-read proof (N1)-(N3) at the load block (N0 is Invariant I1): tag-0 base and offset words, base
/// `lo >= 8`, and an exact sum inside `[8, 2^63 - 8]` or a dominating positive `l.add` of congruent words.
pub fn xa_be_leaf_rw_r3_safe_p(ref_: Val, an: Val, m: Val) -> Val {
    let ld = nth(5, m);
    let lbn = head(xa_be_leaf_rw_def(ref_, ld));
    let ad = xa_be_leaf_rw_load_addr(ref_, ld);
    let cfg = an.get("cfg");
    let pv = nth(7, m);
    let ov = nth(8, m);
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
                if (xa_be_leaf_iv_ckey(cfg, nth(0, ad)) == xa_be_leaf_iv_vkey(cfg, pvn)) {
                    if (nth(1, ad)).is_none() {
                        if al_truthy(&(cn)) {
                            (if al_truthy(&(xa_be_leaf_iv_fix_p(cn))) { (cn == nth(2, ad)) } else { None })
                        } else {
                            None
                        }
                    } else {
                        (xa_be_leaf_iv_ckey(cfg, nth(1, ad)) == xa_be_leaf_iv_vkey(cfg, ovn))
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
                if (xa_be_leaf_iv_ckey(cfg, xa_be_leaf_rw_vname(a)) == xa_be_leaf_iv_ckey(cfg, wp)) {
                    if al_truthy(&(if wo.is_none() {
                            xa_be_leaf_rw_imm_p(b, k)
                        } else {
                            if al_truthy(&(xa_be_leaf_rw_vname(b))) {
                                (xa_be_leaf_iv_ckey(cfg, xa_be_leaf_rw_vname(b)) == xa_be_leaf_iv_ckey(cfg, wo))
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
    let ra = xa_be_leaf_rw_an(ref_);
    let ref1 = head(ra);
    let an = tail(ra);
    let m = (if al_eq(an, sym("fail")) { None } else { xa_be_leaf_rw_r3_match(ref1, jn) });
    let r = if al_truthy(&(m)) {
        head(head(xa_be_leaf_rb_params(xa_be_leaf_rw_blk(ref1, jn))))
    } else {
        None
    };
    let pset = (if al_truthy(&(r)) { xa_be_leaf_rw_pass_closure(ref1, vec![r]) } else { None });
    let cl = if (al_truthy(&(m)) && al_truthy(&(xa_be_leaf_rw_r3_safe_p(ref1, an, m)))) {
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
        (xa_be_leaf_rw_touched(ref1).contains_key(bn) || al_truthy(&(xa_be_leaf_rw_nonpre_blk_p(b))))) {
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

/// W2 witness of divisor dv at block dbn: a surviving zero test `(l.ne x 0)` (true edge) / `(l.eq x 0)` (false edge)
/// on dv itself, or on a word w with `Z(w)` and `dv = (l.sar w' 3)` (w, w' congruent), whose nonzero-edge target has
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
    let op = (if al_truthy(&(ci)) { xa_be_leaf_rw_op(ci) } else { "" });
    let x = if (al_truthy(&(ci)) &&
            ((op == "l.ne") || (op == "l.eq")) &&
            al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ci, 1), 0)))) {
        xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ci, 0))
    } else {
        None
    };
    let nz = if al_truthy(&(x)) {
        nth(1, (if (op == "l.ne") { nth(1, ta) } else { nth(2, ta) }))
    } else {
        None
    };
    let cfg = (if al_eq(an, sym("fail")) { None } else { an.get("cfg") });
    let si = xa_be_leaf_rw_dop(ref_, dv, "l.sar");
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
        ((x == dv) || al_truthy(&(sar_p))) &&
        al_truthy(&(xa_be_leaf_rw_single_entry_p(ref_, nz, tn, (if (op == "l.ne") { 1 } else { 2 })))) &&
        al_truthy(&(xa_be_leaf_iv_bidx(an, nz))) &&
        al_truthy(&(xa_be_leaf_iv_bidx(an, dbn))) &&
        al_truthy(&(xa_be_leaf_iv_dom_p(an.get("idom"), xa_be_leaf_iv_bidx(an, nz), xa_be_leaf_iv_bidx(an, dbn))))) {
        cons(sym("w2"), sar_p)
    } else {
        None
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
        let dvo = xa_be_leaf_rw_arg(i, 1);
        let w1 = (
            pairp(dvo) &&
            (
                al_eq(head(dvo), sym("imm-i")) &&
                (numberp(nth(1, dvo)) && (!(tail(xa_be_leaf_iv_word(nth(1, dvo))) == 0)))
            )
        );
        let wit = (if al_truthy(&(w1)) { cons(sym("w1"), tail(xa_be_leaf_iv_word(nth(1, dvo)))) } else { (if al_truthy(&(xa_be_leaf_rw_vname(dvo))) { xa_be_leaf_rw_w2(ref1, an, head(d), xa_be_leaf_rw_alias_src(ref1, xa_be_leaf_rw_vname(dvo), 8)) } else { None }) });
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

