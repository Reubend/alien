// [Alien pure view (rust) | 180 fns, 0 structs | 0 effectful]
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

/// Collect EVERY `int` type guard on word w across ref's blocks (unlike `int-guard` which stops at the first).
pub fn xa_be_leaf_rw_int_guards_all(ref_: Val, w: Val) -> Val {
    xa_be_leaf_rw_iga_ns(ref_, ref_.get("order"), w, None)
}

pub fn xa_be_leaf_rw_iga_ns(ref_: Val, ns: Val, w: Val, acc: Val) -> Val {
    if ns.is_none() {
        reverse(acc)
    } else {
        let m = xa_be_leaf_rw_int_guard_at(ref_, head(ns), w);
        xa_be_leaf_rw_iga_ns(ref_, tail(ns), w, (if al_truthy(&(m)) { cons(m, acc) } else { acc }))
    }
}

/// Exact constant operand key for R3-eq false-arm equivalence: `('imm . k)` for `(imm-i k)` or `(h.const (imm-i k))`,
/// `'nil` for `(h.const (imm-nil))`, else nil.
pub fn xa_be_leaf_rw_r3eq_const(ref_: Val, o: Val) -> Val {
    if (pairp(o) && al_eq(head(o), sym("imm-i")) && numberp(nth(1, o))) {
        cons(sym("imm"), nth(1, o))
    } else if al_truthy(&(xa_be_leaf_rw_vname(o))) {
        let hi = xa_be_leaf_rw_dop(ref_, xa_be_leaf_rw_vname(o), "h.const");
        let a0 = (if al_truthy(&(hi)) { xa_be_leaf_rw_arg(hi, 0) } else { None });
        if (pairp(a0) &&
            al_eq(head(a0), sym("imm-i")) &&
            numberp(nth(1, a0)) &&
            al_truthy(&(xa_be_leaf_iv_fix_p(nth(1, a0))))) {
            cons(sym("imm"), nth(1, a0))
        } else if (pairp(a0) && al_eq(head(a0), sym("imm-nil"))) {
            None
        } else {
            None
        }
    } else {
        None
    }
}

/// Match the `rt_b_num_eq` cold arm `cb` of an R3-eq diamond on carrier `r`: returns `(k ne-nm)` or nil.
pub fn xa_be_leaf_rw_r3eq_cold(ref_: Val, cb: Val, r: Val, signed_p: Val) -> Val {
    let hit = xa_be_leaf_rw_r3eq_cold_scan(ref_, xa_be_leaf_rb_insts(cb), r, None, None, None);
    if (hit.is_none() || al_eq(hit, sym("fail"))) {
        None
    } else {
        let k = nth(0, hit);
        let ne = nth(1, hit);
        if (numberp(k) &&
            al_truthy(&(xa_be_leaf_iv_fix_p(k))) &&
            (al_truthy(&(signed_p)) || (k >= 0)) &&
            al_truthy(&(ne))) {
            vec![k, ne]
        } else {
            None
        }
    }
}

pub fn xa_be_leaf_rw_r3eq_cold_scan(ref_: Val, is: Val, r: Val, call: Val, rb: Val, ne: Val) -> Val {
    if is.is_none() {
        if (al_truthy(&(call)) && al_truthy(&(rb)) && al_truthy(&(ne))) {
            vec![head(call), ne]
        } else {
            None
        }
    } else {
        let i = head(is);
        let op = xa_be_leaf_rw_op(i);
        let rs = xa_be_leaf_rw_rt_sym(i);
        if (call.is_none() && (rs == "rt_b_num_eq") && (xa_list_len(xa_air_inst_args(i)) == 3)) {
            let a1 = xa_be_leaf_rw_arg(i, 1);
            let a2 = xa_be_leaf_rw_arg(i, 2);
            let ko = (if al_truthy(&(xa_be_leaf_rw_var_p(a1, r))) { a2 } else { (if al_truthy(&(xa_be_leaf_rw_var_p(a2, r))) { a1 } else { None }) });
            let kc = (if al_truthy(&(ko)) { xa_be_leaf_rw_r3eq_const(ref_, ko) } else { None });
            if (pairp(kc) && al_eq(head(kc), sym("imm"))) {
                xa_be_leaf_rw_r3eq_cold_scan(ref_, tail(is), r, cons(tail(kc), xa_be_leaf_rw_d0(i)), rb, ne)
            } else {
                sym("fail")
            }
        } else if (!al_truthy(&(xa_be_leaf_rw_pure_p(i)))) {
            sym("fail")
        } else if (al_truthy(&(call)) &&
            rb.is_none() &&
            (op == "l.val.bits") &&
            al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i, 0), tail(call))))) {
            xa_be_leaf_rw_r3eq_cold_scan(ref_, tail(is), r, call, xa_be_leaf_rw_d0(i), ne)
        } else if (al_truthy(&(rb)) &&
            ne.is_none() &&
            (op == "l.ne") &&
            ((al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i, 0), rb))) &&
                    al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i, 1), 7)))) ||
                (al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i, 1), rb))) &&
                    al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i, 0), 7)))))) {
            xa_be_leaf_rw_r3eq_cold_scan(ref_, tail(is), r, call, rb, xa_be_leaf_rw_d0(i))
        } else {
            xa_be_leaf_rw_r3eq_cold_scan(ref_, tail(is), r, call, rb, ne)
        }
    }
}

/// Match `cmp = (l.eq w (imm-i 8*k))` (either order) in fast arm `fb` with NO other reads of `w` or `r`: returns `cmp-ins` or nil.
pub fn xa_be_leaf_rw_r3eq_fast_cmp(ref_: Val, fb: Val, r: Val, w: Val, k: Val) -> Val {
    let hit = xa_be_leaf_rw_r3eq_fc_scan(xa_be_leaf_rb_insts(fb), r, w, (8 * k), None);
    if (al_truthy(&(hit)) &&
        (!(al_eq(hit, sym("fail")))) &&
        (xa_be_leaf_rw_count_ops(xa_air_term_args(xa_be_leaf_rb_term(fb)), r, 0) == 0) &&
        (xa_be_leaf_rw_count_ops(xa_air_term_args(xa_be_leaf_rb_term(fb)), w, 0) == 0)) {
        hit
    } else {
        None
    }
}

pub fn xa_be_leaf_rw_r3eq_fc_scan(is: Val, r: Val, w: Val, k8: Val, found: Val) -> Val {
    if is.is_none() {
        found
    } else {
        let i = head(is);
        let op = xa_be_leaf_rw_op(i);
        let as_ = xa_air_inst_args(i);
        if (!al_truthy(&(xa_be_leaf_rw_pure_p(i)))) {
            sym("fail")
        } else if (found.is_none() &&
            (op == "l.eq") &&
            (xa_list_len(as_) == 2) &&
            ((al_truthy(&(xa_be_leaf_rw_var_p(head(as_), w))) &&
                    al_truthy(&(xa_be_leaf_rw_imm_p(nth(1, as_), k8)))) ||
                (al_truthy(&(xa_be_leaf_rw_var_p(nth(1, as_), w))) &&
                    al_truthy(&(xa_be_leaf_rw_imm_p(head(as_), k8)))))) {
            xa_be_leaf_rw_r3eq_fc_scan(tail(is), r, w, k8, i)
        } else if ((xa_be_leaf_rw_count_ops(as_, r, 0) > 0) || (xa_be_leaf_rw_count_ops(as_, w, 0) > 0)) {
            sym("fail")
        } else {
            xa_be_leaf_rw_r3eq_fc_scan(tail(is), r, w, k8, found)
        }
    }
}

/// Unwrap optional `(l.fix.word (l.shl sel 3))` around a `l.select` return value for R3-eq `"ret"` arm matching.
pub fn xa_be_leaf_rw_r3eq_ret_sel(ref_: Val, o: Val) -> Val {
    let vn = xa_be_leaf_rw_vname(o);
    let i0 = (if al_truthy(&(vn)) { xa_be_leaf_rw_dinst(ref_, vn) } else { None });
    if i0.is_none() {
        None
    } else if (xa_be_leaf_rw_op(i0) == "l.select") {
        i0
    } else if (xa_be_leaf_rw_op(i0) == "l.fix.word") {
        let s1 = xa_be_leaf_rw_dop(ref_, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(i0, 0)), "l.shl");
        let v2 = if (al_truthy(&(s1)) && al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(s1, 1), 3)))) {
            xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(s1, 0))
        } else {
            None
        };
        if al_truthy(&(v2)) {
            xa_be_leaf_rw_dop(ref_, v2, "l.select")
        } else {
            None
        }
    } else {
        None
    }
}

/// Verify false-case equivalence between fast arm `fb` (condition `fc`) and cold arm `cb` (condition `cc`).
pub fn xa_be_leaf_rw_r3eq_false_eq_p(ref_: Val, fb: Val, fc: Val, cb: Val, cc: Val) -> Val {
    let ft = xa_be_leaf_rw_top(fb);
    let ct = xa_be_leaf_rw_top(cb);
    let fta = xa_air_term_args(xa_be_leaf_rb_term(fb));
    let cta = xa_air_term_args(xa_be_leaf_rb_term(cb));
    if ((ft == "br") &&
        (ct == "br") &&
        al_truthy(&(xa_be_leaf_rw_var_p(head(fta), fc))) &&
        al_truthy(&(xa_be_leaf_rw_var_p(head(cta), cc))) &&
        (nth(2, fta) == nth(2, cta))) {
        true
    } else if ((ft == "jump") &&
        (ct == "jump") &&
        pairp(fta) &&
        pairp(cta) &&
        (nth(1, head(fta)) == nth(1, head(cta))) &&
        (xa_list_len(nth(2, head(fta))) == 1) &&
        (xa_list_len(nth(2, head(cta))) == 1)) {
        let sf = xa_be_leaf_rw_r3eq_ret_sel(ref_, head(nth(2, head(fta))));
        let sc = xa_be_leaf_rw_r3eq_ret_sel(ref_, head(nth(2, head(cta))));
        let fv = if (al_truthy(&(sf)) && al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(sf, 0), fc)))) {
            xa_be_leaf_rw_r3eq_const(ref_, xa_be_leaf_rw_arg(sf, 2))
        } else {
            None
        };
        let cv = if (al_truthy(&(sc)) && al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(sc, 0), cc)))) {
            xa_be_leaf_rw_r3eq_const(ref_, xa_be_leaf_rw_arg(sc, 2))
        } else {
            None
        };
        ((!fv.is_none()) && (fv == cv))
    } else if ((ft == "ret") &&
        (ct == "ret") &&
        pairp(fta) &&
        pairp(cta) &&
        tail(fta).is_none() &&
        tail(cta).is_none()) {
        let sf = xa_be_leaf_rw_r3eq_ret_sel(ref_, head(fta));
        let sc = xa_be_leaf_rw_r3eq_ret_sel(ref_, head(cta));
        let fv = if (al_truthy(&(sf)) && al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(sf, 0), fc)))) {
            xa_be_leaf_rw_r3eq_const(ref_, xa_be_leaf_rw_arg(sf, 2))
        } else {
            None
        };
        let cv = if (al_truthy(&(sc)) && al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(sc, 0), cc)))) {
            xa_be_leaf_rw_r3eq_const(ref_, xa_be_leaf_rw_arg(sc, 2))
        } else {
            None
        };
        ((!fv.is_none()) && (fv == cv))
    } else {
        None
    }
}

/// Match a tag-guarded fixnum-constant equality diamond headed by `hn` on wide-read carrier `r` (word `w`):
/// returns `(hn fn cn n1 tr cmp-ins k tn c0 g1)` or nil.
pub fn xa_be_leaf_rw_r3eq_at(ref_: Val, hn: Val, r: Val, w: Val, signed_p: Val) -> Val {
    let h = xa_be_leaf_rw_blk(ref_, hn);
    let ta = if (al_truthy(&(h)) && (xa_be_leaf_rw_top(h) == "br")) {
        xa_air_term_args(xa_be_leaf_rb_term(h))
    } else {
        None
    };
    let c0 = (if al_truthy(&(ta)) { xa_be_leaf_rw_vname(head(ta)) } else { None });
    let ci = xa_be_leaf_rw_dop(ref_, c0, "l.eq");
    let tn = if (al_truthy(&(ci)) && al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ci, 1), 0)))) {
        xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ci, 0))
    } else {
        None
    };
    let ti = xa_be_leaf_rw_dop(ref_, tn, "l.and");
    let fn_ = if (al_truthy(&(ti)) &&
            al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ti, 1), 7))) &&
            al_truthy(&(xa_be_leaf_rw_word_eq_p(ref_, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ti, 0)), w)))) {
        nth(1, nth(1, ta))
    } else {
        None
    };
    let n1c = (if al_truthy(&(fn_)) { nth(1, nth(2, ta)) } else { None });
    let fb = (if al_truthy(&(fn_)) { xa_be_leaf_rw_blk(ref_, fn_) } else { None });
    let nb = (if al_truthy(&(n1c)) { xa_be_leaf_rw_blk(ref_, n1c) } else { None });
    if (!(al_truthy(&(fb)) &&
        al_truthy(&(nb)) &&
        (!(fn_ == n1c)) &&
        (nth(2, nth(1, ta))).is_none() &&
        (nth(2, nth(2, ta))).is_none() &&
        al_truthy(&(xa_be_leaf_rw_single_entry_p(ref_, fn_, hn, 1))) &&
        al_truthy(&(xa_be_leaf_rw_single_entry_p(ref_, n1c, hn, 2))))) {
        None
    } else {
        let direct_cold = xa_be_leaf_rw_cold_p(nb);
        let nta = if ((!al_truthy(&(direct_cold))) && (xa_be_leaf_rw_top(nb) == "br")) {
            xa_air_term_args(xa_be_leaf_rb_term(nb))
        } else {
            None
        };
        let g1 = (if al_truthy(&(nta)) { xa_be_leaf_rw_vname(head(nta)) } else { None });
        let g1i = xa_be_leaf_rw_dop(ref_, g1, "l.eq");
        let n1_ok = if (!al_truthy(&(direct_cold))) {
            if al_truthy(&(g1i)) {
                if al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(g1i, 0), tn))) {
                    if al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(g1i, 1), 6))) {
                        (
                            (xa_be_leaf_rb_insts(nb) == vec![g1i]) &&
                            (
                                (xa_be_leaf_rw_nuses(ref_, g1) == 1) &&
                                ((nth(2, nth(1, nta))).is_none() && (nth(2, nth(2, nta))).is_none())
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
        };
        let cn = (if al_truthy(&(direct_cold)) { n1c } else { (if al_truthy(&(n1_ok)) { nth(1, nth(1, nta)) } else { None }) });
        let tr = (if al_truthy(&(n1_ok)) { nth(1, nth(2, nta)) } else { None });
        let cb = (if al_truthy(&(cn)) { xa_be_leaf_rw_blk(ref_, cn) } else { None });
        let trb = (if al_truthy(&(tr)) { xa_be_leaf_rw_blk(ref_, tr) } else { None });
        let tr_ok = if al_truthy(&(direct_cold)) {
            direct_cold
        } else {
            if al_truthy(&(trb)) {
                if al_truthy(&(xa_be_leaf_rw_cold_p(trb))) {
                    if xa_be_leaf_rb_insts(trb).is_none() {
                        if al_truthy(&(xa_be_leaf_rw_type_trap_p(xa_be_leaf_rb_term(trb)))) {
                            if al_truthy(&(xa_be_leaf_rw_single_entry_p(ref_, tr, n1c, 2))) {
                                xa_be_leaf_rw_single_entry_p(ref_, cn, n1c, 1)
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
        };
        let cm = if (al_truthy(&(cb)) &&
                al_truthy(&(tr_ok)) &&
                al_truthy(&(xa_be_leaf_rw_cold_p(cb))) &&
                al_truthy(&(xa_be_leaf_rw_local_defs_p(ref_, cb)))) {
            xa_be_leaf_rw_r3eq_cold(ref_, cb, r, signed_p)
        } else {
            None
        };
        let cmp = (if al_truthy(&(cm)) { xa_be_leaf_rw_r3eq_fast_cmp(ref_, fb, r, w, nth(0, cm)) } else { None });
        if (al_truthy(&(cmp)) &&
            al_truthy(&(xa_be_leaf_rw_r3eq_false_eq_p(ref_, fb, xa_be_leaf_rw_d0(cmp), cb, nth(1, cm))))) {
            vec![
                hn,
                fn_,
                cn,
                (if al_truthy(&(direct_cold)) { None } else { n1c }),
                tr,
                cmp,
                nth(0, cm),
                tn,
                c0,
                g1
            ]
        } else {
            None
        }
    }
}

/// Collect all matched R3-eq diamonds on `(r, w)` across ref's blocks.
pub fn xa_be_leaf_rw_r3eq_all(ref_: Val, r: Val, w: Val, signed_p: Val) -> Val {
    xa_be_leaf_rw_r3eq_all_ns(ref_, ref_.get("order"), r, w, signed_p, None)
}

pub fn xa_be_leaf_rw_r3eq_all_ns(ref_: Val, ns: Val, r: Val, w: Val, signed_p: Val, acc: Val) -> Val {
    if ns.is_none() {
        reverse(acc)
    } else {
        let m = xa_be_leaf_rw_r3eq_at(ref_, head(ns), r, w, signed_p);
        xa_be_leaf_rw_r3eq_all_ns(ref_, tail(ns), r, w, signed_p, (if al_truthy(&(m)) { cons(m, acc) } else { acc }))
    }
}

/// True when cold block `cbn` is the cold arm of a matched R3-eq diamond on `r`.
pub fn xa_be_leaf_rw_r3eq_cold_p(ref_: Val, cbn: Val, r: Val, signed_p: Val) -> Val {
    let prs = xa_be_leaf_rw_refs_to(ref_, cbn);
    if pairp(prs) {
        if tail(prs).is_none() {
            {
                let p0 = nth(0, head(prs));
                let prs2 = xa_be_leaf_rw_refs_to(ref_, p0);
                al_or(
                    xa_be_leaf_rw_r3eq_at_anyw_p(ref_, p0, r, cbn, signed_p),
                    || if pairp(prs2) {
                        if tail(prs2).is_none() {
                            xa_be_leaf_rw_r3eq_at_anyw_p(ref_, nth(0, head(prs2)), r, cbn, signed_p)
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                )
            }
        } else {
            None
        }
    } else {
        None
    }
}

pub fn xa_be_leaf_rw_r3eq_at_anyw_p(ref_: Val, hn: Val, r: Val, cbn: Val, signed_p: Val) -> Val {
    let h = xa_be_leaf_rw_blk(ref_, hn);
    let ta = if (al_truthy(&(h)) && (xa_be_leaf_rw_top(h) == "br")) {
        xa_air_term_args(xa_be_leaf_rb_term(h))
    } else {
        None
    };
    let c0 = (if al_truthy(&(ta)) { xa_be_leaf_rw_vname(head(ta)) } else { None });
    let ci = xa_be_leaf_rw_dop(ref_, c0, "l.eq");
    let tn = if (al_truthy(&(ci)) && al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ci, 1), 0)))) {
        xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ci, 0))
    } else {
        None
    };
    let ti = xa_be_leaf_rw_dop(ref_, tn, "l.and");
    let w = if (al_truthy(&(ti)) && al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ti, 1), 7)))) {
        xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ti, 0))
    } else {
        None
    };
    let m = if (al_truthy(&(w)) && al_truthy(&(xa_be_leaf_rw_word_of_p(ref_, w, r)))) {
        xa_be_leaf_rw_r3eq_at(ref_, hn, r, w, signed_p)
    } else {
        None
    };
    (if al_truthy(&(m)) { (nth(2, m) == cbn) } else { None })
}

/// Apply all matched R3-eq diamonds `(hn fn cn n1 tr cmp k tn c0 g1)` using raw loaded word `raw-w`.
pub fn xa_be_leaf_rw_r3eq_apply_all(ref_: Val, eqs: Val, raw_w: Val) -> Val {
    if eqs.is_none() {
        ref_
    } else {
        let e = head(eqs);
        let hn = nth(0, e);
        let fn_ = nth(1, e);
        let cn = nth(2, e);
        let n1 = nth(3, e);
        let tr = nth(4, e);
        let cmp = nth(5, e);
        let k = nth(6, e);
        let dead = xa_append_fast(vec![cn], (if al_truthy(&(n1)) { vec![n1, tr] } else { None }));
        let r1 = if al_truthy(&(xa_be_leaf_rw_blk(ref_, hn))) {
            {
                let ni = xa_air_mk_inst(
                    xa_air_inst_dsts(cmp),
                    "l.eq",
                    vec![vec![sym("var"), raw_w], vec![sym("imm-i"), k]],
                    xa_air_inst_facts(cmp),
                    xa_air_inst_src(cmp),
                    xa_air_inst_attrs(cmp)
                );
                let ra = xa_be_leaf_rw_repl_inst(ref_, fn_, cmp, ni);
                let rb = xa_be_leaf_rw_set_term(
                    ra,
                    hn,
                    xa_air_mk_term("jump", vec![vec![sym("blk-ref"), fn_, None]], None, None)
                );
                xa_be_leaf_rw_prune(xa_be_leaf_rw_rm_blks(rb, dead))
            }
        } else {
            ref_
        };
        xa_be_leaf_rw_r3eq_apply_all(r1, tail(eqs), raw_w)
    }
}

/// Classify the reads of the join parameter r: `ret`, edge arguments into pass-through parameters, the exact
/// `-> int` return-guard exemption, R3-eq fixnum-constant equality diamonds, an R4 diamond head, or the cold
/// `rt_w1d_val_to_low_u64` arm of an R4 diamond. Returns `(guards words tags eqs)` or 'fail.
pub fn xa_be_leaf_rw_r3_closure(ref_: Val, pset: Val, r: Val, ss: Val, gs: Val, ws: Val) -> Val {
    xa_be_leaf_rw_r3_closure_t(ref_, pset, r, ss, gs, ws, None, None, true)
}

pub fn xa_be_leaf_rw_r3_closure_t(ref_: Val, pset: Val, r: Val, ss: Val, gs: Val, ws: Val, ts: Val, eqs: Val, signed_p: Val) -> Val {
    if ss.is_none() {
        vec![gs, ws, ts, eqs]
    } else {
        let s = head(ss);
        let i = nth(2, s);
        if al_truthy(&(xa_be_leaf_rw_edge_site_p(ref_, s, r, pset))) {
            xa_be_leaf_rw_r3_closure_t(ref_, pset, r, tail(ss), gs, ws, ts, eqs, signed_p)
        } else if (al_eq(nth(1, s), sym("term")) && (xa_air_term_op(i).to_string() == "ret")) {
            xa_be_leaf_rw_r3_closure_t(ref_, pset, r, tail(ss), gs, ws, ts, eqs, signed_p)
        } else if (al_eq(nth(1, s), sym("inst")) &&
            (xa_be_leaf_rw_op(i) == "call.rt") &&
            (xa_be_leaf_rw_rt_sym(i) == "rt_w1d_val_to_low_u64")) {
            xa_be_leaf_rw_r3_closure_t(ref_, pset, r, tail(ss), gs, ws, ts, eqs, signed_p)
        } else if (al_eq(nth(1, s), sym("inst")) &&
            (xa_be_leaf_rw_op(i) == "call.rt") &&
            (xa_be_leaf_rw_rt_sym(i) == "rt_b_num_eq") &&
            al_truthy(&(xa_be_leaf_rw_r3eq_cold_p(ref_, nth(0, s), r, signed_p)))) {
            xa_be_leaf_rw_r3_closure_t(ref_, pset, r, tail(ss), gs, ws, ts, eqs, signed_p)
        } else if (al_eq(nth(1, s), sym("inst")) && (xa_be_leaf_rw_op(i) == "l.val.bits")) {
            let w = xa_be_leaf_rw_d0(i);
            let gs1 = xa_be_leaf_rw_int_guards_all(ref_, w);
            let eqs1 = xa_be_leaf_rw_r3eq_all(ref_, r, w, signed_p);
            let wt = xa_be_leaf_rw_u64_w(ref_, w, xa_be_leaf_rw_sites(ref_, w), None);
            if (gs1.is_none() && eqs1.is_none() && al_eq(wt, sym("fail"))) {
                sym("fail")
            } else {
                xa_be_leaf_rw_r3_closure_t(ref_, pset, r, tail(ss), xa_append_fast(gs1, gs), cons(w, ws), xa_append_fast(
                    (if al_eq(wt, sym("fail")) { None } else { wt }),
                    xa_append_fast(xa_be_leaf_rw_r3eq_tags(eqs1, None), ts)
                ), xa_append_fast(eqs1, eqs), signed_p)
            }
        } else {
            sym("fail")
        }
    }
}

pub fn xa_be_leaf_rw_r3eq_tags(eqs: Val, acc: Val) -> Val {
    if eqs.is_none() {
        acc
    } else {
        xa_be_leaf_rw_r3eq_tags(tail(eqs), cons(nth(7, head(eqs)), acc))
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
        let signed_p = (nth(3, m) == "rt_ffi_read_i64");
        let pset = (if al_truthy(&(r)) { xa_be_leaf_rw_pass_closure(ref1, vec![r]) } else { None });
        let cl = if (al_truthy(&(r)) && al_truthy(&(xa_be_leaf_rw_r3_safe_p(ref1, an, m)))) {
            xa_be_leaf_rw_r3_closure_t(ref1, pset, r, xa_be_leaf_rw_sites(ref1, r), None, None, None, None, signed_p)
        } else {
            sym("fail")
        };
        if al_eq(cl, sym("fail")) {
            sym("fail")
        } else {
            let w = nth(4, m);
            let r0 = xa_be_leaf_rw_r3eq_apply_all(ref1, nth(3, cl), w);
            let r1 = xa_be_leaf_rw_fold_guards(r0, nth(0, cl));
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
                        map_put(xa_be_leaf_rw_retype_all(r3, xa_be_leaf_rw_list_rm(pset, r), "i64"), "rp", xa_be_leaf_rw_rp_all(r3.get("rp"), cons(w, xa_be_leaf_rw_list_rm(pset, r)), (if al_truthy(&(signed_p)) { sym("signed") } else { sym("unsigned") }))),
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
        let g = head(gs);
        xa_be_leaf_rw_fold_guards(if (al_truthy(&(xa_be_leaf_rw_blk(ref_, nth(0, g)))) &&
                al_truthy(&(xa_be_leaf_rw_blk(ref_, nth(1, g))))) {
            xa_be_leaf_rw_guard_fold_keep(ref_, g)
        } else {
            ref_
        }, tail(gs))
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
/// return r (sort `i64-raw`, `rp = unsigned`), declining if r already carries conflicting `'signed` provenance.
pub fn xa_be_leaf_rw_r5(ref_: Val, bn: Val) -> Val {
    let b = xa_be_leaf_rw_blk(ref_, bn);
    let ta = if (al_truthy(&(b)) && (xa_be_leaf_rw_top(b) == "ret")) {
        xa_air_term_args(xa_be_leaf_rb_term(b))
    } else {
        None
    };
    let v = (if (al_truthy(&(ta)) && tail(ta).is_none()) { xa_be_leaf_rw_vname(head(ta)) } else { None });
    let ci = (if al_truthy(&(v)) { xa_be_leaf_rw_dinst(ref_, v) } else { None });
    let x = if (al_truthy(&(ci)) &&
            (ref_.get("cret") == "u64") &&
            (xa_be_leaf_rw_rt_sym(ci) == "rt_w1d_u64_to_val") &&
            (xa_list_len(xa_air_inst_args(ci)) == 2) &&
            (xa_be_leaf_rw_nuses(ref_, v) == 1)) {
        xa_be_leaf_rw_arg(ci, 1)
    } else {
        None
    };
    let xn = (if al_truthy(&(x)) { xa_be_leaf_rw_vname(x) } else { None });
    let rp = ref_.get("rp");
    if (xn.is_none() || (rp.contains_key(xn) && (!(al_eq(rp.get(xn), sym("unsigned")))))) {
        sym("fail")
    } else {
        xa_be_leaf_rw_dirty(
            xa_be_leaf_rw_log(
                map_put(xa_be_leaf_rw_del_def(
                    xa_be_leaf_rw_set_term(ref_, bn, xa_air_mk_term("ret", vec![x], None, None)),
                    v,
                    sym("r5")
                ), "rp", map_put(rp, xn, sym("unsigned"))),
                vec![sym("r5"), bn]
            )
        )
    }
}

/// (R5u) Interval-proved fixnum lowering of `(= (dn val) (call.rt (sym rt_w1d_u64_to_val|rt_u64_to_val) x))`:
/// when `U(x) <= 2^60 - 1`, the fast path ALWAYS returns `(l.fix.word (l.shl x 3))` (or `(h.const (i u))` for an
/// immediate operand) without allocating (`rt_w1d_i64_to_val` stays hot per Section 3.4 / Test #5).
pub fn xa_be_leaf_rw_u64_box_sym_p(s: Val) -> Val {
    ((s == "rt_w1d_u64_to_val") || (s == "rt_u64_to_val"))
}

pub fn xa_be_leaf_rw_r5u(ref_: Val, dn: Val) -> Val {
    let d = xa_be_leaf_rw_def(ref_, dn);
    let ci = (if (al_truthy(&(d)) && (!(al_eq(tail(d), sym("param"))))) { tail(d) } else { None });
    let xo = if (al_truthy(&(ci)) &&
            al_truthy(&(xa_be_leaf_rw_u64_box_sym_p(xa_be_leaf_rw_rt_sym(ci)))) &&
            (xa_list_len(xa_air_inst_args(ci)) == 2)) {
        xa_be_leaf_rw_arg(ci, 1)
    } else {
        None
    };
    let xn = (if al_truthy(&(xo)) { xa_be_leaf_rw_vname(xo) } else { None });
    let imm_u = if (al_truthy(&(xo)) && pairp(xo) && al_eq(head(xo), sym("imm-i")) && numberp(nth(1, xo))) {
        tail(xa_be_leaf_iv_word(nth(1, xo)))
    } else {
        None
    };
    if ((!imm_u.is_none()) && (imm_u <= 1152921504606846975)) {
        let r1 = xa_be_leaf_rw_repl_inst(
            ref_,
            head(d),
            ci,
            xa_be_leaf_rw_mk(dn, "val", "h.const", vec![vec![sym("imm-i"), imm_u]])
        );
        xa_be_leaf_rw_dirty(xa_be_leaf_rw_log(r1, vec![sym("r5u"), head(d), dn, "call.rt"]))
    } else if (!(al_truthy(&(xn)) && (xa_be_leaf_rw_ty(ref_, xn) == "i64"))) {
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

/// Non-negative fixnum constant operand `(h.const (i k))` with `0 <= k <= 2^60 - 1` -> `(imm-i k)`, else nil.
pub fn xa_be_leaf_rw_u64_const(ref_: Val, n: Val) -> Val {
    let i = xa_be_leaf_rw_dop(ref_, n, "h.const");
    let a0 = if (al_truthy(&(i)) && (xa_be_leaf_rw_dty(i) == "val")) {
        xa_be_leaf_rw_arg(i, 0)
    } else {
        None
    };
    if (pairp(a0) &&
        al_eq(head(a0), sym("imm-i")) &&
        numberp(nth(1, a0)) &&
        (nth(1, a0) >= 0) &&
        (nth(1, a0) <= 1152921504606846975)) {
        vec![sym("imm-i"), nth(1, a0)]
    } else {
        None
    }
}

/// Collect all fresh `u64` box calls `dn = (call.rt rt_w1d_u64_to_val|rt_u64_to_val xo)` into map `dn -> xo`.
pub fn xa_be_leaf_rw_r5u64_boxes(ref_: Val, ns: Val, m: Val) -> Val {
    if ns.is_none() {
        m
    } else {
        xa_be_leaf_rw_r5u64_boxes(ref_, tail(ns), xa_be_leaf_rw_r5u64_boxes_is(ref_, xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(ref_, head(ns))), m))
    }
}

pub fn xa_be_leaf_rw_r5u64_boxes_is(ref_: Val, is: Val, m: Val) -> Val {
    if is.is_none() {
        m
    } else {
        let i = head(is);
        let xo = if (al_truthy(&(xa_be_leaf_rw_u64_box_sym_p(xa_be_leaf_rw_rt_sym(i)))) &&
                (xa_be_leaf_rw_dty(i) == "val") &&
                (xa_list_len(xa_air_inst_args(i)) == 2)) {
            xa_be_leaf_rw_arg(i, 1)
        } else {
            None
        };
        let ok = if al_truthy(&(xo)) {
            if al_truthy(&(xa_be_leaf_rw_vname(xo))) {
                (xa_be_leaf_rw_ty(ref_, xa_be_leaf_rw_vname(xo)) == "i64")
            } else {
                None
            }
        } else {
            None
        };
        xa_be_leaf_rw_r5u64_boxes_is(ref_, tail(is), (if al_truthy(&(ok)) { map_put(m, xa_be_leaf_rw_d0(i), xo) } else { m }))
    }
}

/// Canonical raw `i64` operand of an admitted `u64` value relative to network `cm` and box map `bm`, or nil.
pub fn xa_be_leaf_rw_r5u64_op(ref_: Val, cm: Val, bm: Val, o: Val) -> Val {
    let n = xa_be_leaf_rw_vname(o);
    if n.is_none() {
        None
    } else if (cm.contains_key(n) && bm.contains_key(n)) {
        bm.get(n)
    } else if cm.contains_key(n) {
        o
    } else {
        xa_be_leaf_rw_u64_const(ref_, n)
    }
}

/// Grow candidate `u64` network `cm` from boxes `bm`: adds `val` `l.select`s and non-entry `val` block params whose
/// every incoming value is in `cm` or a non-negative fixnum constant.
pub fn xa_be_leaf_rw_r5u64_seed(ks: Val, m: Val) -> Val {
    if ks.is_none() {
        m
    } else {
        xa_be_leaf_rw_r5u64_seed(tail(ks), map_put(m, head(ks), sym("box")))
    }
}

pub fn xa_be_leaf_rw_r5u64_grow(ref_: Val, bm: Val, cm: Val) -> Val {
    let cm1 = xa_be_leaf_rw_r5u64_grow_ns(ref_, bm, ref_.get("order"), cm);
    if (cm1.len() == cm.len()) {
        cm
    } else {
        xa_be_leaf_rw_r5u64_grow(ref_, bm, cm1)
    }
}

pub fn xa_be_leaf_rw_r5u64_grow_ns(ref_: Val, bm: Val, ns: Val, cm: Val) -> Val {
    if ns.is_none() {
        cm
    } else {
        let bn = head(ns);
        let b = xa_be_leaf_rw_blk(ref_, bn);
        let c1 = xa_be_leaf_rw_r5u64_grow_is(ref_, bm, xa_be_leaf_rb_insts(b), cm);
        let c2 = if (bn == head(ref_.get("order"))) {
            c1
        } else {
            xa_be_leaf_rw_r5u64_grow_ps(ref_, bm, xa_be_leaf_rb_params(b), 0, xa_be_leaf_rw_refs_to(ref_, bn), c1)
        };
        xa_be_leaf_rw_r5u64_grow_ns(ref_, bm, tail(ns), c2)
    }
}

pub fn xa_be_leaf_rw_r5u64_grow_is(ref_: Val, bm: Val, is: Val, cm: Val) -> Val {
    if is.is_none() {
        cm
    } else if al_truthy(&({
        let i = head(is);
        if (xa_be_leaf_rw_op(i) == "l.select") {
            if (xa_be_leaf_rw_dty(i) == "val") {
                if (!cm.contains_key(xa_be_leaf_rw_d0(i))) {
                    if al_truthy(&(xa_be_leaf_rw_r5u64_op(ref_, cm, bm, xa_be_leaf_rw_arg(i, 1)))) {
                        xa_be_leaf_rw_r5u64_op(ref_, cm, bm, xa_be_leaf_rw_arg(i, 2))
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
        xa_be_leaf_rw_r5u64_grow_is(ref_, bm, tail(is), map_put(cm, xa_be_leaf_rw_d0(head(is)), sym("sel")))
    } else {
        xa_be_leaf_rw_r5u64_grow_is(ref_, bm, tail(is), cm)
    }
}

pub fn xa_be_leaf_rw_r5u64_grow_ps(ref_: Val, bm: Val, ps: Val, j: Val, rs: Val, cm: Val) -> Val {
    if ps.is_none() {
        cm
    } else if al_truthy(&({
        let pn = head(head(ps));
        if pairp(rs) {
            if (xa_air_v_param_type(head(ps)).to_string() == "val") {
                if (!cm.contains_key(pn)) {
                    if (xa_be_leaf_rw_nuses(ref_, pn) > 0) {
                        xa_be_leaf_rw_r5u64_args_ok_p(ref_, cm, bm, rs, j)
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
        xa_be_leaf_rw_r5u64_grow_ps(ref_, bm, tail(ps), al_wrap((j + 1)), rs, map_put(cm, head(head(ps)), sym("param")))
    } else {
        xa_be_leaf_rw_r5u64_grow_ps(ref_, bm, tail(ps), al_wrap((j + 1)), rs, cm)
    }
}

pub fn xa_be_leaf_rw_r5u64_args_ok_p(ref_: Val, cm: Val, bm: Val, rs: Val, j: Val) -> Val {
    if rs.is_none() {
        true
    } else if al_truthy(&(xa_be_leaf_rw_r5u64_op(ref_, cm, bm, nth(j, nth(2, head(rs)))))) {
        xa_be_leaf_rw_r5u64_args_ok_p(ref_, cm, bm, tail(rs), j)
    } else {
        None
    }
}

/// Match unsigned `< 0` comparison diamond headed by `hn` on `u64` carrier `v`: returns `(F C F_ref c tt w)` or nil.
pub fn xa_be_leaf_rw_u64_lt0_match(ref_: Val, hn: Val, v: Val) -> Val {
    let h = xa_be_leaf_rw_blk(ref_, hn);
    let ta = if (al_truthy(&(h)) && (xa_be_leaf_rw_top(h) == "br")) {
        xa_air_term_args(xa_be_leaf_rb_term(h))
    } else {
        None
    };
    let c = (if al_truthy(&(ta)) { xa_be_leaf_rw_vname(head(ta)) } else { None });
    let ci = xa_be_leaf_rw_dop(ref_, c, "l.eq");
    let tt = if (al_truthy(&(ci)) && al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ci, 1), 0)))) {
        xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ci, 0))
    } else {
        None
    };
    let ti = xa_be_leaf_rw_dop(ref_, tt, "l.and");
    let w = if (al_truthy(&(ti)) && al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ti, 1), 7)))) {
        xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ti, 0))
    } else {
        None
    };
    let fn_ = (if al_truthy(&(ta)) { nth(1, nth(1, ta)) } else { None });
    let cn = (if al_truthy(&(ta)) { nth(1, nth(2, ta)) } else { None });
    let fb = (if al_truthy(&(fn_)) { xa_be_leaf_rw_blk(ref_, fn_) } else { None });
    let cb = (if al_truthy(&(cn)) { xa_be_leaf_rw_blk(ref_, cn) } else { None });
    if (!(al_truthy(&(w)) &&
        al_truthy(&(xa_be_leaf_rw_word_of_p(ref_, w, v))) &&
        al_truthy(&(fb)) &&
        al_truthy(&(cb)) &&
        (!(fn_ == cn)) &&
        (nth(2, nth(1, ta))).is_none() &&
        (nth(2, nth(2, ta))).is_none() &&
        al_truthy(&(xa_be_leaf_rw_single_entry_p(ref_, fn_, hn, 1))) &&
        al_truthy(&(xa_be_leaf_rw_single_entry_p(ref_, cn, hn, 2))) &&
        al_truthy(&(xa_be_leaf_rw_cold_p(cb))) &&
        al_truthy(&(xa_be_leaf_rw_local_defs_p(ref_, fb))) &&
        al_truthy(&(xa_be_leaf_rw_local_defs_p(ref_, cb))) &&
        (xa_be_leaf_rw_top(fb) == "br") &&
        (xa_be_leaf_rw_top(cb) == "br"))) {
        None
    } else {
        let fis = xa_be_leaf_rb_insts(fb);
        let fta = xa_air_term_args(xa_be_leaf_rb_term(fb));
        let cis = xa_be_leaf_rb_insts(cb);
        let cta = xa_air_term_args(xa_be_leaf_rb_term(cb));
        let f_ok = if pairp(fis) {
            if tail(fis).is_none() {
                if (xa_be_leaf_rw_op(head(fis)) == "l.lt") {
                    if al_truthy(&(xa_be_leaf_rw_word_of_p(ref_, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(head(fis), 0)), v))) {
                        if al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(head(fis), 1), 0))) {
                            xa_be_leaf_rw_var_p(head(fta), xa_be_leaf_rw_d0(head(fis)))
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
        let c_ok = if al_truthy(&(f_ok)) {
            if (nth(1, fta) == nth(1, cta)) {
                if (nth(2, fta) == nth(2, cta)) {
                    xa_be_leaf_rw_u64_lt0_cold_p(ref_, cis, cta, v)
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        };
        if al_truthy(&(c_ok)) {
            vec![fn_, cn, nth(2, fta), c, tt, w]
        } else {
            None
        }
    }
}

pub fn xa_be_leaf_rw_u64_lt0_cold_p(ref_: Val, cis: Val, cta: Val, v: Val) -> Val {
    let n = xa_list_len(cis);
    let i0 = (if (n == 3) { nth(0, cis) } else { (if (n == 4) { nth(1, cis) } else { None }) });
    let i1 = (if (n == 3) { nth(1, cis) } else { (if (n == 4) { nth(2, cis) } else { None }) });
    let i2 = (if (n == 3) { nth(2, cis) } else { (if (n == 4) { nth(3, cis) } else { None }) });
    let z = if (al_truthy(&(i0)) &&
            (xa_be_leaf_rw_rt_sym(i0) == "rt_b_lt") &&
            (xa_list_len(xa_air_inst_args(i0)) == 3) &&
            al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i0, 1), v)))) {
        xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(i0, 2))
    } else {
        None
    };
    let zc = (if al_truthy(&(z)) { xa_be_leaf_rw_u64_const(ref_, z) } else { None });
    let c0_ok = ((n == 3) || ((n == 4) && (xa_be_leaf_rw_d0(nth(0, cis)) == z)));
    if al_truthy(&(zc)) {
        if (nth(1, zc) == 0) {
            if al_truthy(&(c0_ok)) {
                if (xa_be_leaf_rw_op(i1) == "l.val.bits") {
                    if al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i1, 0), xa_be_leaf_rw_d0(i0)))) {
                        if (xa_be_leaf_rw_op(i2) == "l.ne") {
                            if al_truthy(&(al_or(
                                    if al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i2, 0), xa_be_leaf_rw_d0(i1)))) {
                                        xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i2, 1), 7)
                                    } else {
                                        None
                                    },
                                    || if al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i2, 1), xa_be_leaf_rw_d0(i1)))) {
                                        xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i2, 0), 7)
                                    } else {
                                        None
                                    }
                                ))) {
                                xa_be_leaf_rw_var_p(head(cta), xa_be_leaf_rw_d0(i2))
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

/// Match positive-fixnum `rt_mod2` diamond headed by `hn` on `u64` carrier `v` under analysis `an`:
/// `hn` tests `((w_v | w_d) & 7) == 0` -> `(fn, cn)` where `fn` is either the fast `l.srem` block jumping to `jn`
/// (2-arm) OR a zero-test block `(br (l.ne wd 0) fn2 cn2)` preserved by `keep-w2` (3-arm, both `fn2` and cold `cn2`
/// jumping to `jn`), `d` proven positive fixnum (`Z(d) && lo(d) >= 8`) with W1 constant or W2 witness.
/// Returns `(dead-blks jn d k-or-nil c tt mv wv)` or nil.
pub fn xa_be_leaf_rw_u64_mod_match(ref_: Val, an: Val, hn: Val, v: Val) -> Val {
    let h = xa_be_leaf_rw_blk(ref_, hn);
    let ta = if (al_truthy(&(h)) && (xa_be_leaf_rw_top(h) == "br")) {
        xa_air_term_args(xa_be_leaf_rb_term(h))
    } else {
        None
    };
    let c = (if al_truthy(&(ta)) { xa_be_leaf_rw_vname(head(ta)) } else { None });
    let ci = xa_be_leaf_rw_dop(ref_, c, "l.eq");
    let tt = if (al_truthy(&(ci)) && al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ci, 1), 0)))) {
        xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ci, 0))
    } else {
        None
    };
    let ti = xa_be_leaf_rw_dop(ref_, tt, "l.and");
    let mv = if (al_truthy(&(ti)) && al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ti, 1), 7)))) {
        xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ti, 0))
    } else {
        None
    };
    let oi = xa_be_leaf_rw_dop(ref_, mv, "l.or");
    let direct_p = if oi.is_none() {
        (if al_truthy(&(mv)) { xa_be_leaf_rw_word_of_p(ref_, mv, v) } else { None })
    } else {
        None
    };
    let fn_ = (if al_truthy(&(ta)) { nth(1, nth(1, ta)) } else { None });
    let cn = (if al_truthy(&(ta)) { nth(1, nth(2, ta)) } else { None });
    let fb = (if al_truthy(&(fn_)) { xa_be_leaf_rw_blk(ref_, fn_) } else { None });
    let cb = (if al_truthy(&(cn)) { xa_be_leaf_rw_blk(ref_, cn) } else { None });
    if (!((al_truthy(&(oi)) || al_truthy(&(direct_p))) &&
        al_truthy(&(fb)) &&
        al_truthy(&(cb)) &&
        (!(fn_ == cn)) &&
        (nth(2, nth(1, ta))).is_none() &&
        (nth(2, nth(2, ta))).is_none() &&
        al_truthy(&(xa_be_leaf_rw_single_entry_p(ref_, fn_, hn, 1))) &&
        al_truthy(&(xa_be_leaf_rw_single_entry_p(ref_, cn, hn, 2))) &&
        al_truthy(&(xa_be_leaf_rw_cold_p(cb))) &&
        al_truthy(&(xa_be_leaf_rw_local_defs_p(ref_, fb))) &&
        al_truthy(&(xa_be_leaf_rw_local_defs_p(ref_, cb))))) {
        None
    } else {
        let call = xa_be_leaf_rw_u64_mod_cold(ref_, cb, v);
        let dn = (if al_truthy(&(call)) { xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(call, 2)) } else { None });
        let jn = if al_truthy(&(call)) {
            xa_be_leaf_rw_jump_tgt(xa_be_leaf_rb_term(cb), xa_be_leaf_rw_d0(call))
        } else {
            None
        };
        let jb = (if al_truthy(&(jn)) { xa_be_leaf_rw_blk(ref_, jn) } else { None });
        let o0 = (if al_truthy(&(oi)) { xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(oi, 0)) } else { None });
        let o1 = (if al_truthy(&(oi)) { xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(oi, 1)) } else { None });
        let wv = (if al_truthy(&(direct_p)) { mv } else { (if (al_truthy(&(xa_be_leaf_rw_word_of_p(ref_, o0, v))) &&
            al_truthy(&(xa_be_leaf_rw_word_of_p(ref_, o1, dn)))) { o0 } else { (if (al_truthy(&(xa_be_leaf_rw_word_of_p(ref_, o1, v))) &&
            al_truthy(&(xa_be_leaf_rw_word_of_p(ref_, o0, dn)))) { o1 } else { None }) }) });
        let wd = (if (!al_truthy(&(wv))) { None } else { (if al_truthy(&(direct_p)) { xa_be_leaf_rw_u64_mod_find_wd(xa_be_leaf_rb_insts(h), dn) } else { (if (wv == o0) { o1 } else { o0 }) }) });
        let avd = if (al_truthy(&(dn)) && (!(al_eq(an, sym("fail"))))) {
            xa_be_leaf_rw_av(an, hn, vec![sym("var"), dn])
        } else {
            None
        };
        let dc = (if al_truthy(&(dn)) { xa_be_leaf_rw_u64_const(ref_, dn) } else { None });
        let dk = (if (al_truthy(&(dc)) && (nth(1, dc) >= 1)) { nth(1, dc) } else { None });
        let wit_ok = if al_truthy(&(avd)) {
            if al_truthy(&(xa_be_leaf_iv_z(avd))) {
                if (xa_be_leaf_iv_lo(avd) >= 8) {
                    if (!dk.is_none()) {
                        true
                    } else {
                        (if al_truthy(&(wd)) { (!((xa_be_leaf_rw_w2(ref_, an, hn, wd)).is_none())) } else { None })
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
        let arms = if (al_truthy(&(wv)) &&
                al_truthy(&(wit_ok)) &&
                al_truthy(&(jb)) &&
                (xa_list_len(xa_be_leaf_rb_params(jb)) == 1)) {
            xa_be_leaf_rw_u64_mod_arms(ref_, fn_, fb, cn, jn, v, dn, dk)
        } else {
            None
        };
        if al_truthy(&(arms)) {
            vec![arms, jn, dn, dk, c, tt, (if al_truthy(&(direct_p)) { None } else { mv }), wv]
        } else {
            None
        }
    }
}

pub fn xa_be_leaf_rw_u64_mod_find_wd(is: Val, dn: Val) -> Val {
    if is.is_none() {
        None
    } else if ((xa_be_leaf_rw_op(head(is)) == "l.val.bits") &&
        al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(head(is), 0), dn)))) {
        xa_be_leaf_rw_d0(head(is))
    } else {
        xa_be_leaf_rw_u64_mod_find_wd(tail(is), dn)
    }
}

/// Follow up to `fuel` single-entry pure 0-arg `jump` hops from `(cur . acc)` before matching the fast `l.srem` arm.
pub fn xa_be_leaf_rw_u64_mod_arms(ref_: Val, fn_: Val, fb: Val, cn: Val, jn: Val, v: Val, dn: Val, dk: Val) -> Val {
    xa_be_leaf_rw_u64_mod_hop(ref_, fn_, fb, cn, jn, v, dn, dk, None, 4)
}

pub fn xa_be_leaf_rw_u64_mod_hop(ref_: Val, fn_: Val, fb: Val, cn: Val, jn: Val, v: Val, dn: Val, dk: Val, trail: Val, fuel: Val) -> Val {
    let top = xa_be_leaf_rw_top(fb);
    let jrefs = xa_list_len(xa_be_leaf_rw_refs_to(ref_, jn));
    if ((top == "jump") && (jrefs == 2)) {
        let fta = xa_air_term_args(xa_be_leaf_rb_term(fb));
        let tgt = if (pairp(fta) && pairp(head(fta)) && al_eq(head(head(fta)), sym("blk-ref"))) {
            nth(1, head(fta))
        } else {
            None
        };
        let targs = (if al_truthy(&(tgt)) { nth(2, head(fta)) } else { None });
        if ((tgt == jn) && (xa_list_len(targs) == 1)) {
            let fm = xa_be_leaf_rw_u64_mod_fast_eq(ref_, head(targs), v, dn, dk);
            if (al_truthy(&(fm)) &&
                al_truthy(&(xa_be_leaf_rw_u64_mod_fast_ok_p(xa_be_leaf_rb_insts(fb), tail(fm))))) {
                xa_append_fast(reverse(cons(fn_, trail)), vec![cn])
            } else {
                None
            }
        } else if (al_truthy(&(tgt)) &&
            targs.is_none() &&
            (fuel > 0) &&
            (!(tgt == cn)) &&
            (!(al_truthy(&(member(tgt, trail))))) &&
            al_truthy(&(xa_be_leaf_rw_single_entry_p(ref_, tgt, fn_, 0))) &&
            al_truthy(&(xa_be_leaf_rw_all_pure_p(xa_be_leaf_rb_insts(fb)))) &&
            al_truthy(&(xa_be_leaf_rw_local_defs_p(ref_, fb)))) {
            let tb = xa_be_leaf_rw_blk(ref_, tgt);
            if (al_truthy(&(tb)) &&
                (!al_truthy(&(xa_be_leaf_rw_cold_p(tb)))) &&
                al_truthy(&(xa_be_leaf_rw_local_defs_p(ref_, tb)))) {
                xa_be_leaf_rw_u64_mod_hop(ref_, tgt, tb, cn, jn, v, dn, dk, cons(fn_, trail), al_wrap((fuel - 1)))
            } else {
                None
            }
        } else {
            None
        }
    } else if ((top == "br") &&
        (jrefs == 3) &&
        al_truthy(&(xa_be_leaf_rw_all_pure_p(xa_be_leaf_rb_insts(fb))))) {
        let fta = xa_air_term_args(xa_be_leaf_rb_term(fb));
        let c2v = (if pairp(fta) { xa_be_leaf_rw_vname(head(fta)) } else { None });
        let c2i = xa_be_leaf_rw_dop(ref_, c2v, "l.ne");
        let nz_ok = if al_truthy(&(c2i)) {
            al_or(
                if al_truthy(&(xa_be_leaf_rw_word_of_p(ref_, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(c2i, 0)), dn))) {
                    xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(c2i, 1), 0)
                } else {
                    None
                },
                || if al_truthy(&(xa_be_leaf_rw_word_of_p(ref_, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(c2i, 1)), dn))) {
                    xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(c2i, 0), 0)
                } else {
                    None
                }
            )
        } else {
            None
        };
        let f2 = nth(1, nth(1, fta));
        let c2 = nth(1, nth(2, fta));
        let fb2 = xa_be_leaf_rw_blk(ref_, f2);
        let cb2 = xa_be_leaf_rw_blk(ref_, c2);
        let k2 = if (al_truthy(&(nz_ok)) && al_truthy(&(cb2)) && al_truthy(&(xa_be_leaf_rw_cold_p(cb2)))) {
            xa_be_leaf_rw_u64_mod_cold(ref_, cb2, v)
        } else {
            None
        };
        let fchain = if (al_truthy(&(k2)) &&
                al_truthy(&(fb2)) &&
                (!al_truthy(&(xa_be_leaf_rw_cold_p(fb2)))) &&
                (!(f2 == c2)) &&
                (!(c2 == cn)) &&
                (nth(2, nth(1, fta))).is_none() &&
                (nth(2, nth(2, fta))).is_none() &&
                al_truthy(&(xa_be_leaf_rw_single_entry_p(ref_, f2, fn_, 1))) &&
                al_truthy(&(xa_be_leaf_rw_single_entry_p(ref_, c2, fn_, 2))) &&
                al_truthy(&(xa_be_leaf_rw_local_defs_p(ref_, fb2))) &&
                al_truthy(&(xa_be_leaf_rw_local_defs_p(ref_, cb2))) &&
                (xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(k2, 2)) == dn) &&
                (xa_be_leaf_rw_jump_tgt(xa_be_leaf_rb_term(cb2), xa_be_leaf_rw_d0(k2)) == jn)) {
            xa_be_leaf_rw_u64_mod_fchain(ref_, f2, fb2, cn, c2, jn, v, dn, dk, None, 4)
        } else {
            None
        };
        if al_truthy(&(fchain)) {
            xa_append_fast(reverse(cons(fn_, trail)), xa_append_fast(fchain, vec![cn, c2]))
        } else {
            None
        }
    } else {
        None
    }
}

/// Follow up to `fuel` single-entry pure 0-arg jump hops on the 3-arm inner fast branch and verify exact mod equivalence.
pub fn xa_be_leaf_rw_u64_mod_fchain(ref_: Val, fn_: Val, fb: Val, cn: Val, c2: Val, jn: Val, v: Val, dn: Val, dk: Val, trail: Val, fuel: Val) -> Val {
    if (!(xa_be_leaf_rw_top(fb) == "jump")) {
        None
    } else {
        let fta = xa_air_term_args(xa_be_leaf_rb_term(fb));
        let tgt = if (pairp(fta) && pairp(head(fta)) && al_eq(head(head(fta)), sym("blk-ref"))) {
            nth(1, head(fta))
        } else {
            None
        };
        let targs = (if al_truthy(&(tgt)) { nth(2, head(fta)) } else { None });
        if ((tgt == jn) && (xa_list_len(targs) == 1)) {
            let fm = xa_be_leaf_rw_u64_mod_fast_eq(ref_, head(targs), v, dn, dk);
            if (al_truthy(&(fm)) &&
                al_truthy(&(xa_be_leaf_rw_u64_mod_fast_ok_p(xa_be_leaf_rb_insts(fb), tail(fm))))) {
                reverse(cons(fn_, trail))
            } else {
                None
            }
        } else if (al_truthy(&(tgt)) &&
            targs.is_none() &&
            (fuel > 0) &&
            (!(tgt == cn)) &&
            (!(tgt == c2)) &&
            (!(al_truthy(&(member(tgt, trail))))) &&
            al_truthy(&(xa_be_leaf_rw_single_entry_p(ref_, tgt, fn_, 0))) &&
            al_truthy(&(xa_be_leaf_rw_all_pure_p(xa_be_leaf_rb_insts(fb)))) &&
            al_truthy(&(xa_be_leaf_rw_local_defs_p(ref_, fb)))) {
            let tb = xa_be_leaf_rw_blk(ref_, tgt);
            if (al_truthy(&(tb)) &&
                (!al_truthy(&(xa_be_leaf_rw_cold_p(tb)))) &&
                al_truthy(&(xa_be_leaf_rw_local_defs_p(ref_, tb)))) {
                xa_be_leaf_rw_u64_mod_fchain(ref_, tgt, tb, cn, c2, jn, v, dn, dk, cons(fn_, trail), al_wrap((fuel - 1)))
            } else {
                None
            }
        } else {
            None
        }
    }
}

pub fn xa_be_leaf_rw_u64_mod_cold(ref_: Val, cb: Val, v: Val) -> Val {
    let cis = xa_be_leaf_rb_insts(cb);
    if (pairp(cis) &&
        tail(cis).is_none() &&
        (xa_be_leaf_rw_rt_sym(head(cis)) == "rt_mod2") &&
        (xa_list_len(xa_air_inst_args(head(cis))) == 3) &&
        al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(head(cis), 1), v)))) {
        head(cis)
    } else if (pairp(cis) &&
        pairp(tail(cis)) &&
        tail(tail(cis)).is_none() &&
        (xa_be_leaf_rw_rt_sym(nth(1, cis)) == "rt_mod2") &&
        (xa_list_len(xa_air_inst_args(nth(1, cis))) == 3) &&
        al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(nth(1, cis), 1), v))) &&
        al_truthy(&(xa_be_leaf_rw_u64_const(ref_, xa_be_leaf_rw_d0(head(cis))))) &&
        al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(nth(1, cis), 2), xa_be_leaf_rw_d0(head(cis)))))) {
        nth(1, cis)
    } else {
        None
    }
}

/// Verify every instruction in the fast mod arm is pure or the single matched `l.srem` destination `srem-nm`.
pub fn xa_be_leaf_rw_u64_mod_fast_ok_p(is: Val, srem_nm: Val) -> Val {
    if is.is_none() {
        true
    } else if al_truthy(&(xa_be_leaf_rw_pure_p(head(is)))) {
        xa_be_leaf_rw_u64_mod_fast_ok_p(tail(is), srem_nm)
    } else if (al_truthy(&(srem_nm)) &&
        (xa_be_leaf_rw_op(head(is)) == "l.srem") &&
        (xa_be_leaf_rw_d0(head(is)) == srem_nm)) {
        xa_be_leaf_rw_u64_mod_fast_ok_p(tail(is), srem_nm)
    } else {
        None
    }
}

/// True when operand o unboxes fixnum carrier nm via `(l.sar w 3)` on a word of nm.
pub fn xa_be_leaf_rw_u64_mod_unbox_p(ref_: Val, o: Val, nm: Val) -> Val {
    let si = xa_be_leaf_rw_dop(ref_, xa_be_leaf_rw_vname(o), "l.sar");
    if al_truthy(&(si)) {
        if al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(si, 1), 3))) {
            xa_be_leaf_rw_word_of_p(ref_, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(si, 0)), nm)
        } else {
            None
        }
    } else {
        None
    }
}

/// True when operand o is the exact unboxed divisor for `(dn, dk)`: `(l.sar wd 3)` or constant `dk`.
pub fn xa_be_leaf_rw_u64_mod_div_op_p(ref_: Val, o: Val, dn: Val, dk: Val) -> Val {
    al_or(
        xa_be_leaf_rw_u64_mod_unbox_p(ref_, o, dn),
        || (if (!dk.is_none()) { xa_be_leaf_rw_u64_mod_immk_p(ref_, o, dk) } else { None })
    )
}

/// Return the signed 64-bit immediate value of operand o, or nil.
pub fn xa_be_leaf_rw_u64_mod_imm(o: Val) -> Val {
    let w = xa_be_leaf_iv_immw(o);
    if al_truthy(&(w)) {
        head(w)
    } else {
        None
    }
}

/// True when `flr` matches `rem + adj` for constant or variable positive-divisor floored-mod sign adjustment.
pub fn xa_be_leaf_rw_u64_mod_adj_p(ref_: Val, rem: Val, adj: Val, dn: Val, dk: Val) -> Val {
    let ai = xa_be_leaf_rw_dop(ref_, adj, "l.and");
    let a0 = (if al_truthy(&(ai)) { xa_be_leaf_rw_arg(ai, 0) } else { None });
    let a1 = (if al_truthy(&(ai)) { xa_be_leaf_rw_arg(ai, 1) } else { None });
    if ai.is_none() {
        None
    } else {
        al_or(
            if al_truthy(&(xa_be_leaf_rw_u64_mod_div_op_p(ref_, a1, dn, dk))) {
                xa_be_leaf_rw_u64_mod_mask_p(ref_, xa_be_leaf_rw_vname(a0), rem, a1, dn, dk)
            } else {
                None
            },
            || if al_truthy(&(xa_be_leaf_rw_u64_mod_div_op_p(ref_, a0, dn, dk))) {
                xa_be_leaf_rw_u64_mod_mask_p(ref_, xa_be_leaf_rw_vname(a1), rem, a0, dn, dk)
            } else {
                None
            }
        )
    }
}

/// True when `mn` is the constant-divisor mask `(l.sar rem 63)` or variable-divisor mask `(((rem ^ sign) - sign) >> 63)`
/// (accepting both `(l.sar bu 63)` and `-O2`-folded `(l.sar wd 63)` since `sign(wd >> 3) == sign(wd)`).
pub fn xa_be_leaf_rw_u64_mod_mask_p(ref_: Val, mn: Val, rem: Val, bu: Val, dn: Val, dk: Val) -> Val {
    let mi = xa_be_leaf_rw_dop(ref_, mn, "l.sar");
    if (!(al_truthy(&(mi)) && al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(mi, 1), 63))))) {
        None
    } else {
        let src = xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(mi, 0));
        let di = xa_be_leaf_rw_dop(ref_, src, "l.sub");
        let flp = (if al_truthy(&(di)) { xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(di, 0)) } else { None });
        let sgn = (if al_truthy(&(di)) { xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(di, 1)) } else { None });
        let fi = xa_be_leaf_rw_dop(ref_, flp, "l.xor");
        let si = xa_be_leaf_rw_dop(ref_, sgn, "l.sar");
        if ((!dk.is_none()) && (src == rem)) {
            true
        } else {
            if al_truthy(&(fi)) {
                if al_truthy(&(si)) {
                    if al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(si, 1), 63))) {
                        if al_truthy(&(if (xa_be_leaf_rw_arg(si, 0) == bu) {
                                true
                            } else {
                                xa_be_leaf_rw_word_of_p(ref_, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(si, 0)), dn)
                            })) {
                            al_or(
                                if al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(fi, 0), rem))) {
                                    xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(fi, 1), sgn)
                                } else {
                                    None
                                },
                                || if al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(fi, 1), rem))) {
                                    xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(fi, 0), sgn)
                                } else {
                                    None
                                }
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
    }
}

/// Strip optional floored-mod sign adjustment from `flrn`, returning the underlying truncated-remainder SSA name.
pub fn xa_be_leaf_rw_u64_mod_unfloor(ref_: Val, flrn: Val, dn: Val, dk: Val) -> Val {
    let ai = xa_be_leaf_rw_dop(ref_, flrn, "l.add");
    if ai.is_none() {
        flrn
    } else {
        let n0 = xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ai, 0));
        let n1 = xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ai, 1));
        if (al_truthy(&(n0)) &&
            al_truthy(&(n1)) &&
            al_truthy(&(xa_be_leaf_rw_u64_mod_adj_p(ref_, n0, n1, dn, dk)))) {
            n0
        } else if (al_truthy(&(n0)) &&
            al_truthy(&(n1)) &&
            al_truthy(&(xa_be_leaf_rw_u64_mod_adj_p(ref_, n1, n0, dn, dk)))) {
            n1
        } else {
            flrn
        }
    }
}

/// True when `qd` matches the `-O2` power-of-2 strength-reduced quotient `q << p` for `au srem dk` (`dk = 2^p >= 2`).
pub fn xa_be_leaf_rw_u64_mod_sr_pow2_p(ref_: Val, qd: Val, au: Val, dk: Val) -> Val {
    let sh = xa_be_leaf_rw_dop(ref_, qd, "l.shl");
    let p = (if al_truthy(&(sh)) { xa_be_leaf_iv_shcnt(xa_be_leaf_rw_arg(sh, 1)) } else { None });
    let qi = if (al_truthy(&(p)) && (p >= 1) && (p <= 59) && (dk == xa_be_leaf_iv_pow2(p))) {
        xa_be_leaf_rw_dop(ref_, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(sh, 0)), "l.sar")
    } else {
        None
    };
    let ai = if (al_truthy(&(qi)) && al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(qi, 1), p)))) {
        xa_be_leaf_rw_dop(ref_, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(qi, 0)), "l.add")
    } else {
        None
    };
    let bias = (if ai.is_none() { None } else { (if al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(ai, 0), au))) { xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ai, 1)) } else { (if al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(ai, 1), au))) { xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ai, 0)) } else { None }) }) });
    let bi = xa_be_leaf_rw_dop(ref_, bias, "l.shr");
    if bi.is_none() {
        None
    } else if (p == 1) {
        if al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(bi, 0), au))) {
            xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(bi, 1), 63)
        } else {
            None
        }
    } else {
        let si = xa_be_leaf_rw_dop(ref_, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(bi, 0)), "l.sar");
        if al_truthy(&(si)) {
            if al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(bi, 1), al_wrap((64 - p))))) {
                if al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(si, 0), au))) {
                    xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(si, 1), 63)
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

/// True when `qd` matches the `-O2` signed Granlund-Montgomery strength-reduced `q * dk` for `0 <= au <= 2^60 - 1`.
pub fn xa_be_leaf_rw_u64_mod_sr_gm_p(ref_: Val, qd: Val, au: Val, dk: Val) -> Val {
    let mi = xa_be_leaf_rw_dop(ref_, qd, "l.mul");
    let q = (if mi.is_none() { xa_be_leaf_rw_u64_mod_shlk_q(ref_, qd, dk) } else { (if al_truthy(&(xa_be_leaf_rw_u64_mod_immk_p(ref_, xa_be_leaf_rw_arg(mi, 1), dk))) { xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(mi, 0)) } else { (if al_truthy(&(xa_be_leaf_rw_u64_mod_immk_p(ref_, xa_be_leaf_rw_arg(mi, 0), dk))) { xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(mi, 1)) } else { None }) }) });
    let qi = xa_be_leaf_rw_dop(ref_, q, "l.add");
    let v2 = if al_truthy(&(qi)) {
        xa_be_leaf_rw_u64_mod_gm_strip_sgn(ref_, xa_be_leaf_rw_arg(qi, 0), xa_be_leaf_rw_arg(qi, 1), au)
    } else {
        None
    };
    let si = xa_be_leaf_rw_dop(ref_, v2, "l.sar");
    let s = (if al_truthy(&(si)) { xa_be_leaf_iv_shcnt(xa_be_leaf_rw_arg(si, 1)) } else { 0 });
    let v1 = if (al_truthy(&(si)) && (!s.is_none()) && (s >= 1)) {
        xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(si, 0))
    } else {
        v2
    };
    let shn = (if (al_truthy(&(si)) && (!s.is_none()) && (s >= 1)) { s } else { 0 });
    let ai = xa_be_leaf_rw_dop(ref_, v1, "l.add");
    let t0 = (if ai.is_none() { v1 } else { (if al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(ai, 1), au))) { xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ai, 0)) } else { (if al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(ai, 0), au))) { xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ai, 1)) } else { None }) }) });
    let add_p = ((!ai.is_none()) && (!t0.is_none()));
    let hi = xa_be_leaf_rw_dop(ref_, t0, "l.mulh");
    let ms = (if hi.is_none() { None } else { (if al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(hi, 0), au))) { xa_be_leaf_rw_u64_mod_imm(xa_be_leaf_rw_arg(hi, 1)) } else { (if al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(hi, 1), au))) { xa_be_leaf_rw_u64_mod_imm(xa_be_leaf_rw_arg(hi, 0)) } else { None }) }) });
    if ((!ms.is_none()) && al_eq(add_p, (ms < 0))) {
        let m = (if al_truthy(&(add_p)) { (ms + xa_be_leaf_iv_p64()) } else { ms });
        let p = xa_be_leaf_iv_pow2(al_wrap((64 + shn)));
        let md = (m * dk);
        (
            (m > 0) &&
            ((md >= p) && (((xa_be_leaf_iv_fdiv(1152921504606846975, dk) * (md - p)) + ((dk - 1) * m)) < p))
        )
    } else {
        None
    }
}

/// True when operand o is the constant dk: `(imm-i dk)` or an `-O2` wide-constant materialization `(l.add (i dk) (i 0))`.
pub fn xa_be_leaf_rw_u64_mod_immk_p(ref_: Val, o: Val, dk: Val) -> Val {
    al_or(
        xa_be_leaf_rw_imm_p(o, dk),
        || {
            let ci = xa_be_leaf_rw_dop(ref_, xa_be_leaf_rw_vname(o), "l.add");
            if al_truthy(&(ci)) {
                al_or(
                    if al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ci, 0), dk))) {
                        xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ci, 1), 0)
                    } else {
                        None
                    },
                    || if al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ci, 1), dk))) {
                        xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ci, 0), 0)
                    } else {
                        None
                    }
                )
            } else {
                None
            }
        }
    )
}

/// Quotient q of `-O2` strength-reduced `q * dk`: `(l.sub (l.shl q k) q)` for `dk = 2^k - 1` or `(l.add (l.shl q k) q)` for `dk = 2^k + 1`.
pub fn xa_be_leaf_rw_u64_mod_shlk_q(ref_: Val, qd: Val, dk: Val) -> Val {
    let si = xa_be_leaf_rw_dop(ref_, qd, "l.sub");
    let ai = (if al_truthy(&(si)) { None } else { xa_be_leaf_rw_dop(ref_, qd, "l.add") });
    if al_truthy(&(si)) {
        let sh = xa_be_leaf_rw_dop(ref_, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(si, 0)), "l.shl");
        let k = (if al_truthy(&(sh)) { xa_be_leaf_iv_shcnt(xa_be_leaf_rw_arg(sh, 1)) } else { None });
        let q = (if al_truthy(&(sh)) { xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(sh, 0)) } else { None });
        if (al_truthy(&(k)) &&
            al_truthy(&(q)) &&
            (k >= 2) &&
            (k <= 60) &&
            (dk == (xa_be_leaf_iv_pow2(k) - 1)) &&
            al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(si, 1), q)))) {
            q
        } else {
            None
        }
    } else if al_truthy(&(ai)) {
        let s0 = xa_be_leaf_rw_dop(ref_, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ai, 0)), "l.shl");
        let s1 = xa_be_leaf_rw_dop(ref_, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ai, 1)), "l.shl");
        let sh = (if al_truthy(&(s0)) { s0 } else { s1 });
        let oth = (if al_truthy(&(s0)) { xa_be_leaf_rw_arg(ai, 1) } else { xa_be_leaf_rw_arg(ai, 0) });
        let k = (if al_truthy(&(sh)) { xa_be_leaf_iv_shcnt(xa_be_leaf_rw_arg(sh, 1)) } else { None });
        let q = (if al_truthy(&(sh)) { xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(sh, 0)) } else { None });
        if (al_truthy(&(k)) &&
            al_truthy(&(q)) &&
            (k >= 1) &&
            (k <= 59) &&
            (dk == (xa_be_leaf_iv_pow2(k) + 1)) &&
            al_truthy(&(xa_be_leaf_rw_var_p(oth, q)))) {
            q
        } else {
            None
        }
    } else {
        None
    }
}

/// Strip `+ (l.shr au 63)` from `(l.add o0 o1)` (either order), returning the sibling var name or nil.
pub fn xa_be_leaf_rw_u64_mod_gm_strip_sgn(ref_: Val, o0: Val, o1: Val, au: Val) -> Val {
    let i0 = xa_be_leaf_rw_dop(ref_, xa_be_leaf_rw_vname(o0), "l.shr");
    let i1 = xa_be_leaf_rw_dop(ref_, xa_be_leaf_rw_vname(o1), "l.shr");
    if (al_truthy(&(i1)) &&
        al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i1, 0), au))) &&
        al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i1, 1), 63)))) {
        xa_be_leaf_rw_vname(o0)
    } else if (al_truthy(&(i0)) &&
        al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i0, 0), au))) &&
        al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i0, 1), 63)))) {
        xa_be_leaf_rw_vname(o1)
    } else {
        None
    }
}

/// Strictly verify fast-arm join operand `arg0` computes exact reboxed `(v mod d)` for non-negative fixnum `v` and
/// positive fixnum `(dn, dk)`: returns `(t . srem-name-or-nil)` or nil.
pub fn xa_be_leaf_rw_u64_mod_fast_eq(ref_: Val, arg0: Val, v: Val, dn: Val, dk: Val) -> Val {
    let rv = xa_be_leaf_rw_vname(arg0);
    let fwi = xa_be_leaf_rw_dop(ref_, rv, "l.fix.word");
    let hc = (if al_truthy(&(fwi)) { None } else { xa_be_leaf_rw_u64_const(ref_, rv) });
    if rv.is_none() {
        None
    } else if ((!dk.is_none()) &&
        (dk == 1) &&
        ((al_truthy(&(fwi)) && al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(fwi, 0), 0)))) ||
            (al_truthy(&(hc)) && (nth(1, hc) == 0)))) {
        cons(true, None)
    } else if fwi.is_none() {
        None
    } else {
        let fwn = xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(fwi, 0));
        let p2_ok = if (!dk.is_none()) {
            if (dk >= 2) {
                if (xa_be_leaf_iv_bcm((dk - 1), 0) == (dk - 1)) {
                    {
                        let andi = xa_be_leaf_rw_dop(ref_, fwn, "l.and");
                        let msk = (8 * (dk - 1));
                        if al_truthy(&(andi)) {
                            al_or(
                                if al_truthy(&(xa_be_leaf_rw_word_of_p(ref_, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(andi, 0)), v))) {
                                    xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(andi, 1), msk)
                                } else {
                                    None
                                },
                                || if al_truthy(&(xa_be_leaf_rw_word_of_p(ref_, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(andi, 1)), v))) {
                                    xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(andi, 0), msk)
                                } else {
                                    None
                                }
                            )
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
        let shi = (if al_truthy(&(p2_ok)) { None } else { xa_be_leaf_rw_dop(ref_, fwn, "l.shl") });
        let flrn = if (al_truthy(&(shi)) && al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(shi, 1), 3)))) {
            xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(shi, 0))
        } else {
            None
        };
        let remn = (if al_truthy(&(flrn)) { xa_be_leaf_rw_u64_mod_unfloor(ref_, flrn, dn, dk) } else { None });
        let sri = xa_be_leaf_rw_dop(ref_, remn, "l.srem");
        let subi = (if al_truthy(&(sri)) { None } else { xa_be_leaf_rw_dop(ref_, remn, "l.sub") });
        if al_truthy(&(p2_ok)) {
            cons(true, None)
        } else if (al_truthy(&(sri)) &&
            al_truthy(&(xa_be_leaf_rw_u64_mod_unbox_p(ref_, xa_be_leaf_rw_arg(sri, 0), v))) &&
            al_truthy(&(xa_be_leaf_rw_u64_mod_div_op_p(ref_, xa_be_leaf_rw_arg(sri, 1), dn, dk)))) {
            cons(true, remn)
        } else if (al_truthy(&(subi)) &&
            (!dk.is_none()) &&
            (dk >= 2) &&
            al_truthy(&(xa_be_leaf_rw_u64_mod_unbox_p(ref_, xa_be_leaf_rw_arg(subi, 0), v))) &&
            al_truthy(&({
                let au = xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(subi, 0));
                let qd = xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(subi, 1));
                if al_truthy(&(au)) {
                    if al_truthy(&(qd)) {
                        al_or(
                            xa_be_leaf_rw_u64_mod_sr_pow2_p(ref_, qd, au, dk),
                            || xa_be_leaf_rw_u64_mod_sr_gm_p(ref_, qd, au, dk)
                        )
                    } else {
                        None
                    }
                } else {
                    None
                }
            }))) {
            cons(true, None)
        } else {
            None
        }
    }
}

/// Prune candidate `u64` network `cm` to the greatest closed subset whose every member has only admitted producers and
/// consumers (R4, bare `rt_w1d_val_to_low_u64`, exempt `int` guard, unsigned `< 0`, positive `rt_mod2`, `ret -> u64`,
/// admitted params/selects).
pub fn xa_be_leaf_rw_r5u64_prune(ref_: Val, an: Val, bm: Val, cm: Val) -> Val {
    let cm1 = xa_be_leaf_rw_r5u64_keep(ref_, an, bm, cm, map_keys(cm), HashMap::new());
    if (cm1.len() == cm.len()) {
        cm
    } else {
        xa_be_leaf_rw_r5u64_prune(ref_, an, bm, cm1)
    }
}

/// True when returning `u64` carrier `v` under C `-> u64` does not conflict with an existing `'signed` `rp` on its raw word.
pub fn xa_be_leaf_rw_r5u64_ret_ok_p(ref_: Val, bm: Val, v: Val) -> Val {
    let rp = ref_.get("rp");
    let rn = (if bm.contains_key(v) { xa_be_leaf_rw_vname(bm.get(v)) } else { v });
    (
        (ref_.get("cret") == "u64") &&
        (rn.is_none() || ((!rp.contains_key(rn)) || al_eq(rp.get(rn), sym("unsigned"))))
    )
}

pub fn xa_be_leaf_rw_r5u64_keep(ref_: Val, an: Val, bm: Val, cm: Val, ks: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let v = head(ks);
        xa_be_leaf_rw_r5u64_keep(ref_, an, bm, cm, tail(ks), if (al_truthy(&(xa_be_leaf_rw_r5u64_prod_ok_p(ref_, bm, cm, v))) &&
                al_truthy(&(xa_be_leaf_rw_r5u64_uses_ok_p(ref_, an, bm, cm, v, xa_be_leaf_rw_sites(ref_, v))))) {
            map_put(acc, v, cm.get(v))
        } else {
            acc
        })
    }
}

pub fn xa_be_leaf_rw_r5u64_prod_ok_p(ref_: Val, bm: Val, cm: Val, v: Val) -> Val {
    let k = cm.get(v);
    let d = xa_be_leaf_rw_def(ref_, v);
    if al_eq(k, sym("box")) {
        (if al_truthy(&(d)) { bm.contains_key(v) } else { None })
    } else if d.is_none() {
        None
    } else if al_eq(k, sym("param")) {
        let b = xa_be_leaf_rw_blk(ref_, head(d));
        let j = xa_be_leaf_rw_pidx(xa_be_leaf_rb_params(b), v, 0);
        if al_truthy(&(j)) {
            xa_be_leaf_rw_r5u64_args_ok_p(ref_, cm, bm, xa_be_leaf_rw_refs_to(ref_, head(d)), j)
        } else {
            None
        }
    } else {
        if al_truthy(&(xa_be_leaf_rw_r5u64_op(ref_, cm, bm, xa_be_leaf_rw_arg(tail(d), 1)))) {
            xa_be_leaf_rw_r5u64_op(ref_, cm, bm, xa_be_leaf_rw_arg(tail(d), 2))
        } else {
            None
        }
    }
}

pub fn xa_be_leaf_rw_r5u64_uses_ok_p(ref_: Val, an: Val, bm: Val, cm: Val, v: Val, ss: Val) -> Val {
    if ss.is_none() {
        true
    } else {
        let s = head(ss);
        let bn = nth(0, s);
        let i = nth(2, s);
        let op = (if al_eq(nth(1, s), sym("inst")) { xa_be_leaf_rw_op(i) } else { "" });
        let rsym = (if al_eq(nth(1, s), sym("inst")) { xa_be_leaf_rw_rt_sym(i) } else { "" });
        let ks = map_keys(cm);
        if al_truthy(&((if al_truthy(&(xa_be_leaf_rw_edge_site_p(ref_, s, v, ks))) { true } else { (if ((op == "l.select") &&
                cm.contains_key(xa_be_leaf_rw_d0(i)) &&
                (!(al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i, 0), v)))))) { true } else { (if (al_eq(nth(1, s), sym("term")) &&
                (xa_air_term_op(i).to_string() == "ret") &&
                al_truthy(&(xa_be_leaf_rw_r5u64_ret_ok_p(ref_, bm, v)))) { true } else { (if (rsym == "rt_w1d_val_to_low_u64") { true } else { (if (rsym == "rt_b_lt") { {
                let prs = xa_be_leaf_rw_refs_to(ref_, bn);
                (
                    pairp(prs) &&
                    (
                        tail(prs).is_none() &&
                        (!((xa_be_leaf_rw_u64_lt0_match(ref_, nth(0, head(prs)), v)).is_none()))
                    )
                )
            } } else { (if (rsym == "rt_mod2") { {
                let prs = xa_be_leaf_rw_refs_to(ref_, bn);
                if pairp(prs) {
                    if tail(prs).is_none() {
                        {
                            let p0 = nth(0, head(prs));
                            let prs2 = xa_be_leaf_rw_refs_to(ref_, p0);
                            (
                                (!((xa_be_leaf_rw_u64_mod_match(ref_, an, p0, v)).is_none())) ||
                                (
                                    pairp(prs2) &&
                                    (
                                        tail(prs2).is_none() &&
                                        (!((xa_be_leaf_rw_u64_mod_match(ref_, an, nth(0, head(prs2)), v)).is_none()))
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
            } } else { (if (op == "l.val.bits") { xa_be_leaf_rw_r5u64_w_ok_p(ref_, an, v, xa_be_leaf_rw_d0(i), xa_be_leaf_rw_sites(ref_, xa_be_leaf_rw_d0(i))) } else { None }) }) }) }) }) }) }))) {
            xa_be_leaf_rw_r5u64_uses_ok_p(ref_, an, bm, cm, v, tail(ss))
        } else {
            None
        }
    }
}

/// Verify every use of `w = (l.val.bits v)` is strictly consumed by a matched R4, lt0, mod, or `int`-guard rewrite.
pub fn xa_be_leaf_rw_r5u64_w_ok_p(ref_: Val, an: Val, v: Val, w: Val, ss: Val) -> Val {
    if ss.is_none() {
        true
    } else if al_truthy(&({
        let s = head(ss);
        let bn = nth(0, s);
        let i = nth(2, s);
        let op = (if al_eq(nth(1, s), sym("inst")) { xa_be_leaf_rw_op(i) } else { "" });
        al_or(
            if (op == "l.sar") {
                if al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i, 0), w))) {
                    if al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i, 1), 3))) {
                        xa_be_leaf_rw_r5u64_sar_ok_p(ref_, an, v, bn)
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            },
            || al_or(
                if (op == "l.lt") {
                    if al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i, 0), w))) {
                        if al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i, 1), 0))) {
                            xa_be_leaf_rw_r5u64_lt_ok_p(ref_, v, bn)
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                },
                || al_or(
                    if (op == "l.and") {
                        if al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i, 0), w))) {
                            if al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i, 1), 7))) {
                                xa_be_leaf_rw_r5u64_tag_ok_p(ref_, an, v, w, xa_be_leaf_rw_d0(i))
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    },
                    || al_or(
                        if (op == "l.and") {
                            if al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i, 0), w))) {
                                xa_be_leaf_rw_r5u64_mod_blk_p(ref_, an, v, bn, bn, 5)
                            } else {
                                None
                            }
                        } else {
                            None
                        },
                        || if (op == "l.or") {
                            xa_be_leaf_rw_r5u64_or_mod_p(ref_, an, v, xa_be_leaf_rw_d0(i))
                        } else {
                            None
                        }
                    )
                )
            )
        )
    })) {
        xa_be_leaf_rw_r5u64_w_ok_p(ref_, an, v, w, tail(ss))
    } else {
        None
    }
}

/// True when `bn` sits inside the fast arm of a matched R4 diamond or positive-divisor `u64-mod-match` on `v`.
pub fn xa_be_leaf_rw_r5u64_sar_ok_p(ref_: Val, an: Val, v: Val, bn: Val) -> Val {
    let prs = xa_be_leaf_rw_refs_to(ref_, bn);
    if pairp(prs) {
        if tail(prs).is_none() {
            {
                let m4 = xa_be_leaf_rw_r4_match(ref_, nth(0, head(prs)), v);
                al_or(
                    (if al_truthy(&(m4)) { (nth(0, m4) == bn) } else { None }),
                    || xa_be_leaf_rw_r5u64_mod_blk_p(ref_, an, v, bn, bn, 5)
                )
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Walk up to `fuel` single-predecessor hops from `cur` to confirm `bn` is in `dead-blks` of a matched `u64-mod-match`.
pub fn xa_be_leaf_rw_r5u64_mod_blk_p(ref_: Val, an: Val, v: Val, bn: Val, cur: Val, fuel: Val) -> Val {
    if (fuel <= 0) {
        None
    } else {
        let prs = xa_be_leaf_rw_refs_to(ref_, cur);
        if (!(pairp(prs) && tail(prs).is_none())) {
            None
        } else {
            let p0 = nth(0, head(prs));
            let mm = xa_be_leaf_rw_u64_mod_match(ref_, an, p0, v);
            if (al_truthy(&(mm)) && al_truthy(&(member(bn, nth(0, mm))))) {
                true
            } else {
                xa_be_leaf_rw_r5u64_mod_blk_p(ref_, an, v, bn, p0, al_wrap((fuel - 1)))
            }
        }
    }
}

/// True when `bn` is the fast arm of a matched `u64-lt0-match` on `v`.
pub fn xa_be_leaf_rw_r5u64_lt_ok_p(ref_: Val, v: Val, bn: Val) -> Val {
    let prs = xa_be_leaf_rw_refs_to(ref_, bn);
    if pairp(prs) {
        if tail(prs).is_none() {
            {
                let m = xa_be_leaf_rw_u64_lt0_match(ref_, nth(0, head(prs)), v);
                (if al_truthy(&(m)) { (nth(0, m) == bn) } else { None })
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// True when every use of tag `tn = (l.and w 7)` is `(l.eq tn 0|6)` feeding ONLY matched guard / lt0 / mod / R4 `br`s.
pub fn xa_be_leaf_rw_r5u64_tag_ok_p(ref_: Val, an: Val, v: Val, w: Val, tn: Val) -> Val {
    xa_be_leaf_rw_r5u64_tag_ss_p(ref_, an, v, w, tn, xa_be_leaf_rw_sites(ref_, tn))
}

pub fn xa_be_leaf_rw_r5u64_tag_ss_p(ref_: Val, an: Val, v: Val, w: Val, tn: Val, ss: Val) -> Val {
    if ss.is_none() {
        true
    } else {
        let s = head(ss);
        let i = nth(2, s);
        let ok = if al_eq(nth(1, s), sym("inst")) {
            if (xa_be_leaf_rw_op(i) == "l.eq") {
                if al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i, 0), tn))) {
                    (if al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i, 1), 0))) { xa_be_leaf_rw_r5u64_eq0_brs_p(ref_, an, v, w, xa_be_leaf_rw_sites(ref_, xa_be_leaf_rw_d0(i))) } else { (if al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i, 1), 6))) { xa_be_leaf_rw_r5u64_eq6_brs_p(ref_, w, xa_be_leaf_rw_sites(ref_, xa_be_leaf_rw_d0(i))) } else { None }) })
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
            xa_be_leaf_rw_r5u64_tag_ss_p(ref_, an, v, w, tn, tail(ss))
        } else {
            None
        }
    }
}

pub fn xa_be_leaf_rw_r5u64_eq0_brs_p(ref_: Val, an: Val, v: Val, w: Val, ss: Val) -> Val {
    if ss.is_none() {
        true
    } else {
        let s = head(ss);
        let hn = nth(0, s);
        let tm = nth(2, s);
        if al_eq(nth(1, s), sym("term")) {
            if (xa_air_term_op(tm).to_string() == "br") {
                if ((!((xa_be_leaf_rw_int_guard_at(ref_, hn, w)).is_none())) ||
                        (!((xa_be_leaf_rw_u64_lt0_match(ref_, hn, v)).is_none())) ||
                        (!((xa_be_leaf_rw_u64_mod_match(ref_, an, hn, v)).is_none())) ||
                        (!((xa_be_leaf_rw_r4_match(ref_, hn, v)).is_none()))) {
                    xa_be_leaf_rw_r5u64_eq0_brs_p(ref_, an, v, w, tail(ss))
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

pub fn xa_be_leaf_rw_r5u64_eq6_brs_p(ref_: Val, w: Val, ss: Val) -> Val {
    if ss.is_none() {
        true
    } else {
        let s = head(ss);
        let n1 = nth(0, s);
        let tm = nth(2, s);
        let prs = xa_be_leaf_rw_refs_to(ref_, n1);
        let g = if (pairp(prs) && tail(prs).is_none()) {
            xa_be_leaf_rw_int_guard_at(ref_, nth(0, head(prs)), w)
        } else {
            None
        };
        if al_eq(nth(1, s), sym("term")) {
            if (xa_air_term_op(tm).to_string() == "br") {
                if al_truthy(&(g)) {
                    (if (nth(1, g) == n1) { xa_be_leaf_rw_r5u64_eq6_brs_p(ref_, w, tail(ss)) } else { None })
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

pub fn xa_be_leaf_rw_r5u64_or_mod_p(ref_: Val, an: Val, v: Val, ov: Val) -> Val {
    let ss = xa_be_leaf_rw_sites(ref_, ov);
    let ti = if (pairp(ss) &&
            tail(ss).is_none() &&
            al_eq(nth(1, head(ss)), sym("inst")) &&
            (xa_be_leaf_rw_op(nth(2, head(ss))) == "l.and") &&
            al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(nth(2, head(ss)), 1), 7)))) {
        xa_be_leaf_rw_d0(nth(2, head(ss)))
    } else {
        None
    };
    let cs = (if al_truthy(&(ti)) { xa_be_leaf_rw_sites(ref_, ti) } else { None });
    let ci = if (pairp(cs) &&
            tail(cs).is_none() &&
            al_eq(nth(1, head(cs)), sym("inst")) &&
            (xa_be_leaf_rw_op(nth(2, head(cs))) == "l.eq") &&
            al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(nth(2, head(cs)), 1), 0)))) {
        xa_be_leaf_rw_d0(nth(2, head(cs)))
    } else {
        None
    };
    let bs = (if al_truthy(&(ci)) { xa_be_leaf_rw_sites(ref_, ci) } else { None });
    (
        pairp(bs) &&
        (
            tail(bs).is_none() &&
            (
                al_eq(nth(1, head(bs)), sym("term")) &&
                (!((xa_be_leaf_rw_u64_mod_match(ref_, an, nth(0, head(bs)), v)).is_none()))
            )
        )
    )
}

/// Apply all consumer rewrites for `v` in `cm`: exempt `int` guards, unsigned `< 0` diamonds, positive `rt_mod2`
/// diamonds, R4 `rt_w1d_val_to_low_u64` diamonds, and bare `rt_w1d_val_to_low_u64` calls.
pub fn xa_be_leaf_rw_r5u64_consumers(ref_: Val, an: Val, ks: Val) -> Val {
    if ks.is_none() {
        ref_
    } else {
        let r1 = xa_be_leaf_rw_r5u64_cons_v(ref_, an, head(ks));
        if al_eq(r1, sym("fail")) {
            sym("fail")
        } else {
            xa_be_leaf_rw_r5u64_consumers(r1, an, tail(ks))
        }
    }
}

pub fn xa_be_leaf_rw_r5u64_cons_v(ref_: Val, an: Val, v: Val) -> Val {
    let ws = xa_be_leaf_rw_r5u64_words(xa_be_leaf_rw_sites(ref_, v), None);
    let gs = xa_be_leaf_rw_r5u64_guards(ref_, ws, None);
    let r1 = xa_be_leaf_rw_fold_guards(ref_, gs);
    let r2 = xa_be_leaf_rw_r5u64_lt0s(r1, v, r1.get("order"));
    let r3 = xa_be_leaf_rw_r5u64_mods(r2, an, v, r2.get("order"));
    let r4 = if al_eq(r3, sym("fail")) {
        sym("fail")
    } else {
        xa_be_leaf_rw_collapse_q(r3, v, xa_be_leaf_rw_diamond_heads(r3, v, r3.get("order"), None, None))
    };
    let r5 = if al_eq(r4, sym("fail")) {
        sym("fail")
    } else {
        xa_be_leaf_rw_r5u64_bare_unbox(r4, v, xa_be_leaf_rw_sites(r4, v))
    };
    if al_eq(r5, sym("fail")) {
        sym("fail")
    } else {
        let ts = xa_be_leaf_rw_r5u64_wtags(r5, ws, None);
        let sw = xa_append_fast(xa_be_leaf_rw_tag_eqs(r5, ts, None), xa_append_fast(ts, ws));
        xa_be_leaf_rw_sweep(r5, sw)
    }
}

pub fn xa_be_leaf_rw_r5u64_words(ss: Val, acc: Val) -> Val {
    if ss.is_none() {
        acc
    } else if (al_eq(nth(1, head(ss)), sym("inst")) && (xa_be_leaf_rw_op(nth(2, head(ss))) == "l.val.bits")) {
        xa_be_leaf_rw_r5u64_words(tail(ss), cons(xa_be_leaf_rw_d0(nth(2, head(ss))), acc))
    } else {
        xa_be_leaf_rw_r5u64_words(tail(ss), acc)
    }
}

pub fn xa_be_leaf_rw_r5u64_guards(ref_: Val, ws: Val, acc: Val) -> Val {
    if ws.is_none() {
        acc
    } else {
        let g = xa_be_leaf_rw_int_guard(ref_, head(ws));
        xa_be_leaf_rw_r5u64_guards(ref_, tail(ws), if (al_truthy(&(g)) && (!(al_truthy(&(xa_be_leaf_rw_r5u64_guard_has_p(acc, nth(0, g))))))) {
            cons(g, acc)
        } else {
            acc
        })
    }
}

pub fn xa_be_leaf_rw_r5u64_guard_has_p(gs: Val, hn: Val) -> Val {
    if gs.is_none() {
        None
    } else if (nth(0, head(gs)) == hn) {
        true
    } else {
        xa_be_leaf_rw_r5u64_guard_has_p(tail(gs), hn)
    }
}

pub fn xa_be_leaf_rw_r5u64_lt0s(ref_: Val, v: Val, ns: Val) -> Val {
    if ns.is_none() {
        ref_
    } else {
        let m = xa_be_leaf_rw_u64_lt0_match(ref_, head(ns), v);
        if m.is_none() {
            xa_be_leaf_rw_r5u64_lt0s(ref_, v, tail(ns))
        } else {
            let r1 = xa_be_leaf_rw_set_term(ref_, head(ns), xa_air_mk_term("jump", vec![nth(2, m)], None, None));
            let r2 = xa_be_leaf_rw_sweep(xa_be_leaf_rw_prune(r1), vec![nth(3, m), nth(4, m), nth(5, m)]);
            xa_be_leaf_rw_r5u64_lt0s(xa_be_leaf_rw_log(r2, vec![sym("r5u64lt0"), head(ns)]), v, tail(ns))
        }
    }
}

pub fn xa_be_leaf_rw_r5u64_mods(ref_: Val, an: Val, v: Val, ns: Val) -> Val {
    if ns.is_none() {
        ref_
    } else {
        let m = xa_be_leaf_rw_u64_mod_match(ref_, an, head(ns), v);
        if m.is_none() {
            xa_be_leaf_rw_r5u64_mods(ref_, an, v, tail(ns))
        } else {
            let hn = head(ns);
            let hb = xa_be_leaf_rw_blk(ref_, hn);
            let dblks = nth(0, m);
            let jn = nth(1, m);
            let dn = nth(2, m);
            let dk = nth(3, m);
            let fr = xa_be_leaf_rw_freshes(ref_, vec![
                concat(hn, "_umw"),
                concat(hn, "_umd"),
                concat(hn, "_umr"),
                concat(hn, "_ums"),
                concat(hn, "_umf")
            ], None);
            let dw = nth(0, head(fr));
            let di = nth(1, head(fr));
            let rm = nth(2, head(fr));
            let sh = nth(3, head(fr));
            let fx = nth(4, head(fr));
            let add_is = if (!dk.is_none()) {
                vec![
                    xa_be_leaf_rw_mk(rm, "i64", "l.urem", vec![vec![sym("var"), v], vec![sym("imm-i"), dk]]),
                    xa_be_leaf_rw_mk(sh, "i64", "l.shl", vec![vec![sym("var"), rm], vec![sym("imm-i"), 3]]),
                    xa_be_leaf_rw_mk(fx, "val", "l.fix.word", vec![vec![sym("var"), sh]])
                ]
            } else {
                vec![
                    xa_be_leaf_rw_mk(dw, "i64", "l.val.bits", vec![vec![sym("var"), dn]]),
                    xa_be_leaf_rw_mk(di, "i64", "l.sar", vec![vec![sym("var"), dw], vec![sym("imm-i"), 3]]),
                    xa_be_leaf_rw_mk(rm, "i64", "l.urem", vec![vec![sym("var"), v], vec![sym("var"), di]]),
                    xa_be_leaf_rw_mk(sh, "i64", "l.shl", vec![vec![sym("var"), rm], vec![sym("imm-i"), 3]]),
                    xa_be_leaf_rw_mk(fx, "val", "l.fix.word", vec![vec![sym("var"), sh]])
                ]
            };
            let r1 = xa_be_leaf_rw_put_blk(
                tail(fr),
                xa_be_leaf_rb_mk(
                    hn,
                    xa_be_leaf_rb_params(hb),
                    xa_append_fast(xa_be_leaf_rb_insts(hb), add_is),
                    xa_air_mk_term("jump", vec![vec![sym("blk-ref"), jn, vec![vec![sym("var"), fx]]]], None, None),
                    xa_be_leaf_rb_attrs(hb)
                )
            );
            let r2 = xa_be_leaf_rw_sweep(xa_be_leaf_rw_rm_blks(r1, dblks), xa_be_leaf_rw_r5u64_mods_sw(m));
            xa_be_leaf_rw_r5u64_mods(xa_be_leaf_rw_log(r2, vec![sym("r5u64add"), hn, rm, "l.urem", sym("add")]), an, v, tail(ns))
        }
    }
}

pub fn xa_be_leaf_rw_r5u64_mods_sw(m: Val) -> Val {
    let base = vec![nth(4, m), nth(5, m), nth(7, m)];
    if al_truthy(&(nth(6, m))) {
        cons(nth(6, m), base)
    } else {
        base
    }
}

pub fn xa_be_leaf_rw_r5u64_bare_unbox(ref_: Val, v: Val, ss: Val) -> Val {
    if ss.is_none() {
        ref_
    } else {
        let s = head(ss);
        let i = nth(2, s);
        if (al_eq(nth(1, s), sym("inst")) &&
            (xa_be_leaf_rw_rt_sym(i) == "rt_w1d_val_to_low_u64") &&
            (xa_list_len(xa_air_inst_args(i)) == 2) &&
            al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i, 1), v)))) {
            let dn = xa_be_leaf_rw_d0(i);
            xa_be_leaf_rw_r5u64_bare_unbox(xa_be_leaf_rw_del_def(xa_be_leaf_rw_subst(ref_, dn, vec![sym("var"), v]), dn, sym("r5u64")), v, tail(ss))
        } else {
            xa_be_leaf_rw_r5u64_bare_unbox(ref_, v, tail(ss))
        }
    }
}

pub fn xa_be_leaf_rw_r5u64_wtags(ref_: Val, ws: Val, acc: Val) -> Val {
    if ws.is_none() {
        acc
    } else {
        xa_be_leaf_rw_r5u64_wtags(ref_, tail(ws), xa_be_leaf_rw_r5u64_wt_sites(xa_be_leaf_rw_sites(ref_, head(ws)), acc))
    }
}

pub fn xa_be_leaf_rw_r5u64_wt_sites(ss: Val, acc: Val) -> Val {
    if ss.is_none() {
        acc
    } else if (al_eq(nth(1, head(ss)), sym("inst")) &&
        ((xa_be_leaf_rw_op(nth(2, head(ss))) == "l.and") ||
            (xa_be_leaf_rw_op(nth(2, head(ss))) == "l.or"))) {
        xa_be_leaf_rw_r5u64_wt_sites(tail(ss), cons(xa_be_leaf_rw_d0(nth(2, head(ss))), acc))
    } else {
        xa_be_leaf_rw_r5u64_wt_sites(tail(ss), acc)
    }
}

/// Rewrite non-negative `h.const` edge args into `cm` params, retype `cm` params/selects to `i64`, and substitute/delete boxes.
pub fn xa_be_leaf_rw_r5u64_edges(ref_: Val, cm: Val, bm: Val, ns: Val) -> Val {
    if ns.is_none() {
        ref_
    } else {
        let bn = head(ns);
        let tm = xa_be_leaf_rb_term(xa_be_leaf_rw_blk(ref_, bn));
        let ntm = xa_air_mk_term(
            xa_air_term_op(tm),
            xa_be_leaf_rw_r5u64_eops(ref_, cm, bm, xa_air_term_args(tm), None),
            xa_air_term_src(tm),
            xa_air_term_attrs(tm)
        );
        xa_be_leaf_rw_r5u64_edges(xa_be_leaf_rw_set_term(ref_, bn, ntm), cm, bm, tail(ns))
    }
}

pub fn xa_be_leaf_rw_r5u64_eops(ref_: Val, cm: Val, bm: Val, os: Val, acc: Val) -> Val {
    if os.is_none() {
        reverse(acc)
    } else if (pairp(head(os)) && al_eq(head(head(os)), sym("blk-ref"))) {
        let b = xa_be_leaf_rw_blk(ref_, nth(1, head(os)));
        xa_be_leaf_rw_r5u64_eops(ref_, cm, bm, tail(os), cons(
            vec![
                sym("blk-ref"),
                nth(1, head(os)),
                xa_be_leaf_rw_r5u64_eargs(ref_, cm, bm, nth(2, head(os)), xa_be_leaf_rb_params(b), None)
            ],
            acc
        ))
    } else if (pairp(head(os)) &&
        al_eq(head(head(os)), sym("sw-arm")) &&
        pairp(nth(2, head(os))) &&
        al_eq(head(nth(2, head(os))), sym("blk-ref"))) {
        let br = nth(2, head(os));
        let b = xa_be_leaf_rw_blk(ref_, nth(1, br));
        xa_be_leaf_rw_r5u64_eops(ref_, cm, bm, tail(os), cons(
            vec![
                sym("sw-arm"),
                nth(1, head(os)),
                vec![
                    sym("blk-ref"),
                    nth(1, br),
                    xa_be_leaf_rw_r5u64_eargs(ref_, cm, bm, nth(2, br), xa_be_leaf_rb_params(b), None)
                ]
            ],
            acc
        ))
    } else {
        xa_be_leaf_rw_r5u64_eops(ref_, cm, bm, tail(os), cons(head(os), acc))
    }
}

pub fn xa_be_leaf_rw_r5u64_eargs(ref_: Val, cm: Val, bm: Val, as_: Val, ps: Val, acc: Val) -> Val {
    if (as_.is_none() || ps.is_none()) {
        reverse(acc)
    } else {
        let a = head(as_);
        let pn = head(head(ps));
        let na = if cm.contains_key(pn) {
            {
                let c = xa_be_leaf_rw_r5u64_op(ref_, cm, bm, a);
                if al_truthy(&(c)) {
                    c
                } else {
                    a
                }
            }
        } else {
            a
        };
        xa_be_leaf_rw_r5u64_eargs(ref_, cm, bm, tail(as_), tail(ps), cons(na, acc))
    }
}

pub fn xa_be_leaf_rw_r5u64_retype(ref_: Val, cm: Val, bm: Val, ks: Val) -> Val {
    if ks.is_none() {
        ref_
    } else {
        let v = head(ks);
        let k = cm.get(head(ks));
        xa_be_leaf_rw_r5u64_retype((if al_eq(k, sym("param")) { xa_be_leaf_rw_retype_param(ref_, v, "i64") } else { (if al_eq(k, sym("sel")) { {
            let si = xa_be_leaf_rw_dinst(ref_, v);
            xa_be_leaf_rw_retype_dst(
                ref_,
                v,
                "i64",
                vec![
                    xa_be_leaf_rw_arg(si, 0),
                    xa_be_leaf_rw_r5u64_op(ref_, cm, bm, xa_be_leaf_rw_arg(si, 1)),
                    xa_be_leaf_rw_r5u64_op(ref_, cm, bm, xa_be_leaf_rw_arg(si, 2))
                ]
            )
        } } else { ref_ }) }), cm, bm, tail(ks))
    }
}

pub fn xa_be_leaf_rw_r5u64_del_boxes(ref_: Val, cm: Val, bm: Val, ks: Val) -> Val {
    if ks.is_none() {
        ref_
    } else {
        let v = head(ks);
        if (al_eq(cm.get(v), sym("box")) && al_truthy(&(xa_be_leaf_rw_dinst(ref_, v)))) {
            xa_be_leaf_rw_r5u64_del_boxes(xa_be_leaf_rw_del_def(xa_be_leaf_rw_subst(ref_, v, bm.get(v)), v, sym("r5u64")), cm, bm, tail(ks))
        } else {
            xa_be_leaf_rw_r5u64_del_boxes(ref_, cm, bm, tail(ks))
        }
    }
}

pub fn xa_be_leaf_rw_r5u64_rp(rp: Val, cm: Val, bm: Val, ks: Val) -> Val {
    if ks.is_none() {
        rp
    } else {
        let v = head(ks);
        let k = cm.get(v);
        let rn = (if al_eq(k, sym("box")) { xa_be_leaf_rw_vname(bm.get(v)) } else { v });
        xa_be_leaf_rw_r5u64_rp(if (al_truthy(&(rn)) && (!rp.contains_key(rn))) {
            map_put(rp, rn, sym("unsigned"))
        } else {
            rp
        }, cm, bm, tail(ks))
    }
}

/// (R5u64) Promote the maximal closed network of `rt_w1d_u64_to_val`/`rt_u64_to_val` boxes, `val` block parameters,
/// and `val` selects whose every use is an R4 `rt_w1d_val_to_low_u64` diamond, bare `rt_w1d_val_to_low_u64`, exempt
/// `int` guard, unsigned `< 0` diamond, positive-fixnum `rt_mod2` diamond (with W1/W2 witness), or C `-> u64` `ret`.
pub fn xa_be_leaf_rw_r5u64(ref_: Val) -> Val {
    let bm = xa_be_leaf_rw_r5u64_boxes(ref_, ref_.get("order"), HashMap::new());
    if (bm.len() == 0) {
        sym("fail")
    } else {
        let ra = xa_be_leaf_rw_an(ref_);
        let ref1 = head(ra);
        let an = tail(ra);
        let cm0 = xa_be_leaf_rw_r5u64_grow(ref1, bm, xa_be_leaf_rw_r5u64_seed(map_keys(bm), HashMap::new()));
        let cm = if al_eq(an, sym("fail")) {
            HashMap::new()
        } else {
            xa_be_leaf_rw_r5u64_prune(ref1, an, bm, cm0)
        };
        if (cm.len() == 0) {
            sym("fail")
        } else {
            let ks = map_keys(cm);
            let r1 = xa_be_leaf_rw_r5u64_consumers(ref1, an, ks);
            let r2 = if al_eq(r1, sym("fail")) {
                sym("fail")
            } else {
                xa_be_leaf_rw_r5u64_edges(r1, cm, bm, r1.get("order"))
            };
            let r3 = (if al_eq(r2, sym("fail")) { sym("fail") } else { xa_be_leaf_rw_r5u64_retype(r2, cm, bm, ks) });
            let c3 = (if (!(al_eq(r3, sym("fail")))) { xa_be_leaf_rw_closure_empty_p(r3, ks) } else { None });
            let r4 = (if al_truthy(&(c3)) { xa_be_leaf_rw_r5u64_del_boxes(r3, cm, bm, ks) } else { sym("fail") });
            if (al_eq(r4, sym("fail")) ||
                (!(al_truthy(&(xa_be_leaf_rw_closure_empty_p(r4, xa_be_leaf_rw_f64_live(r4, ks))))))) {
                sym("fail")
            } else {
                xa_be_leaf_rw_dirty(
                    xa_be_leaf_rw_log(
                        map_put(r4, "rp", xa_be_leaf_rw_r5u64_rp(r4.get("rp"), cm, bm, ks)),
                        vec![sym("r5u64"), ks]
                    )
                )
            }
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
    let cached = ref_.get("r6-an");
    let ctch = (if (!cached.is_none()) { ref_.get("r6-tch") } else { None });
    let ra = (if (!cached.is_none()) { cons(ref_, cached) } else { xa_be_leaf_rw_an(ref_) });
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
    let chk_p = if al_truthy(&(plan)) {
        (
            (head(plan).to_string().len() >= 3) &&
            ((&head(plan).to_string()[0..3] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "chk")
        )
    } else {
        None
    };
    let tm = (if (!al_truthy(&(chk_p))) { None } else { (if (!ctch.is_none()) { ctch } else { xa_be_leaf_rw_touched(ref1) }) });
    if plan.is_none() {
        sym("fail")
    } else if (al_truthy(&(chk_p)) &&
        (tm.contains_key(bn) || al_truthy(&(xa_be_leaf_rw_nonpre_blk_at_p(ref1, an, bn, b))))) {
        sym("fail")
    } else {
        let r2 = xa_be_leaf_rw_dirty(
            xa_be_leaf_rw_log(
                xa_be_leaf_rw_conv_add(xa_be_leaf_rw_r6_apply(ref1, bn, b, v, plan), bn),
                vec![sym("r6"), bn, head(plan)]
            )
        );
        if al_eq(an, sym("fail")) {
            r2
        } else {
            map_put(map_put(r2, "r6-an", an), "r6-tch", (if tm.is_none() { ctch } else { tm }))
        }
    }
}

/// Seed the R6 caches of ref once before a run of R6 attempts: the interval analysis and the touched-effect map of the
/// current CFG, so attempts the gate rejects (which keep the previous state) do not recompute them.
pub fn xa_be_leaf_rw_r6_seed(ref_: Val) -> Val {
    let ra = xa_be_leaf_rw_an(ref_);
    let r1 = head(ra);
    let an = tail(ra);
    if al_eq(an, sym("fail")) {
        r1
    } else {
        let tr = xa_be_leaf_rw_touched_res(r1);
        map_put(map_put(head(tr), "r6-an", an), "r6-tch", tail(tr))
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

/// Split instruction list `is` at target instruction `ins`: returns `(pre . post)` with `(car post) == ins`, or nil.
pub fn xa_be_leaf_rw_r9g_split(is: Val, ins: Val, pre: Val) -> Val {
    if is.is_none() {
        None
    } else if al_eq(head(is), ins) {
        cons(reverse(pre), is)
    } else {
        xa_be_leaf_rw_r9g_split(tail(is), ins, cons(head(is), pre))
    }
}

/// True when every instruction in `pre` is replayable in PRE under `ref` and `an` (PRE_OPS, `bigs`, or witnessed division).
pub fn xa_be_leaf_rw_r9g_pre_ok_p(ref_: Val, an: Val, dbn: Val, pre: Val) -> Val {
    if pre.is_none() {
        true
    } else if (al_truthy(&(xa_be_leaf_rw_pre_inst_p(head(pre)))) ||
        al_truthy(&(xa_be_leaf_rw_pre_big_p(ref_, head(pre)))) ||
        ((!(al_eq(an, sym("fail")))) &&
            (!((xa_be_leaf_rw_div_wit(ref_, an, dbn, head(pre))).is_none())))) {
        xa_be_leaf_rw_r9g_pre_ok_p(ref_, an, dbn, tail(pre))
    } else {
        None
    }
}

/// True when a `('w2 . t)` witness on `dv = (l.sar w 3)` either comes from a loop-header parameter (where MIR `zwalk`
/// fails closed on revisited loop labels) OR its `l.sar` is defined in a block NOT dominated by the W2 branch (so the
/// `sar` is hoisted above the zero-test and MIR `wwalk` walks past the test on the shifted register).
pub fn xa_be_leaf_rw_r9g_sar_loop_p(ref_: Val, an: Val, dbn: Val, dv: Val) -> Val {
    let dv0 = xa_be_leaf_rw_alias_src(ref_, dv, 8);
    let sd = xa_be_leaf_rw_def(ref_, dv0);
    let si = (if (al_truthy(&(sd)) && (!(al_eq(tail(sd), sym("param"))))) { tail(sd) } else { None });
    let w = if (al_truthy(&(si)) &&
            (xa_be_leaf_rw_op(si) == "l.sar") &&
            al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(si, 1), 3)))) {
        xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(si, 0))
    } else {
        None
    };
    let cfg = (if (al_truthy(&(w)) && (!(al_eq(an, sym("fail"))))) { an.get("cfg") } else { None });
    let k = (if al_truthy(&(cfg)) { xa_be_leaf_iv_ckey(cfg, w) } else { None });
    let d = (if al_truthy(&(k)) { xa_be_leaf_rw_def(ref_, k) } else { None });
    let bi = if (al_truthy(&(d)) && al_eq(tail(d), sym("param"))) {
        xa_be_leaf_iv_bidx(an, head(d))
    } else {
        None
    };
    let sbi = (if (al_truthy(&(cfg)) && al_truthy(&(sd))) { xa_be_leaf_iv_bidx(an, head(sd)) } else { None });
    let w2_ok = if al_truthy(&(sbi)) {
        xa_be_leaf_rw_r9g_w2_doms_sar_p(ref_, an, sbi, dbn, dv0)
    } else {
        None
    };
    al_or(
        (if al_truthy(&(bi)) { an.get("loops").contains_key(bi) } else { None }),
        || (!al_truthy(&(w2_ok)))
    )
}

pub fn xa_be_leaf_rw_r9g_w2_doms_sar_p(ref_: Val, an: Val, sbi: Val, dbn: Val, dv0: Val) -> Val {
    xa_be_leaf_rw_r9g_w2ds_ns(ref_, an, sbi, dbn, dv0, ref_.get("order"))
}

pub fn xa_be_leaf_rw_r9g_w2ds_ns(ref_: Val, an: Val, sbi: Val, dbn: Val, dv0: Val, ns: Val) -> Val {
    if ns.is_none() {
        None
    } else {
        let tn = head(ns);
        let m = xa_be_leaf_rw_w2_at(ref_, an, dbn, dv0, tn);
        let tbi = (if al_truthy(&(m)) { xa_be_leaf_iv_bidx(an, tn) } else { None });
        if (al_truthy(&(m)) &&
            al_truthy(&(tbi)) &&
            al_truthy(&(xa_be_leaf_iv_dom_p(an.get("idom"), tbi, sbi)))) {
            true
        } else {
            xa_be_leaf_rw_r9g_w2ds_ns(ref_, an, sbi, dbn, dv0, tail(ns))
        }
    }
}

/// (R9g) Guarded division W2 injection at `touched-effect == false` for 64-bit `l.sdiv`/`l.srem`/`l.udiv`/`l.urem` `dn`
/// whose variable divisor `dv` has no W1/W2 witness (or a loop-header / hoisted-sar `('w2 . t)` witness whose MIR
/// `wwalk`/`zwalk` fails closed): splits block `dbn` right before `dn` into `(br (l.ne dv 0) ok bail)` where `bail` is
/// cold `(trap "leaf_bail")` and `ok` holds `dn` and the block's tail, giving both AIR `R9` and the independent
/// x86-64/AArch64 MIR verifiers a textbook dominating `('w2 . nil)` nonzero witness with zero `#DE` risk.
pub fn xa_be_leaf_rw_r9g(ref_: Val, dn: Val) -> Val {
    let ra = xa_be_leaf_rw_an(ref_);
    let ref1 = head(ra);
    let an = tail(ra);
    let d = xa_be_leaf_rw_def(ref1, dn);
    let dbn = (if (al_truthy(&(d)) && (!(al_eq(tail(d), sym("param"))))) { head(d) } else { None });
    let ins = (if al_truthy(&(dbn)) { tail(d) } else { None });
    let op = (if al_truthy(&(ins)) { xa_be_leaf_rw_op(ins) } else { "" });
    let dv = if (al_truthy(&(ins)) &&
            al_truthy(&(xa_be_x64_leaf_in_p(op, vec!["l.sdiv", "l.srem", "l.udiv", "l.urem"]))) &&
            (xa_be_leaf_rw_dty(ins) == "i64")) {
        xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ins, 1))
    } else {
        None
    };
    let wit = (if al_truthy(&(dv)) { xa_be_leaf_rw_div_wit(ref1, an, dbn, ins) } else { None });
    let need = if al_truthy(&(dv)) {
        if wit.is_none() {
            true
        } else {
            if al_eq(head(wit), sym("w2")) {
                (if al_truthy(&(tail(wit))) { xa_be_leaf_rw_r9g_sar_loop_p(ref1, an, dbn, dv) } else { None })
            } else {
                None
            }
        }
    } else {
        None
    };
    let b = (if al_truthy(&(need)) { xa_be_leaf_rw_blk(ref1, dbn) } else { None });
    let sp = if al_truthy(&(b)) {
        xa_be_leaf_rw_r9g_split(xa_be_leaf_rb_insts(b), ins, None)
    } else {
        None
    };
    if (sp.is_none() ||
        xa_be_leaf_rw_touched(ref1).contains_key(dbn) ||
        (!(al_truthy(&(xa_be_leaf_rw_r9g_pre_ok_p(ref1, an, dbn, head(sp))))))) {
        sym("fail")
    } else {
        let fr = xa_be_leaf_rw_freshes(ref1, vec![concat(dn, "_r9gc"), concat(dn, "_r9go"), concat(dn, "_r9gb")], None);
        let cn = nth(0, head(fr));
        let okn = nth(1, head(fr));
        let bln = nth(2, head(fr));
        let ci = xa_be_leaf_rw_mk(cn, "b1", "l.ne", vec![vec![sym("var"), dv], vec![sym("imm-i"), 0]]);
        let r1 = xa_be_leaf_rw_put_blk(
            tail(fr),
            xa_be_leaf_rb_mk(
                dbn,
                xa_be_leaf_rb_params(b),
                xa_append_fast(head(sp), vec![ci]),
                xa_air_mk_term(
                    "br",
                    vec![vec![sym("var"), cn], vec![sym("blk-ref"), okn, None], vec![sym("blk-ref"), bln, None]],
                    None,
                    None
                ),
                xa_be_leaf_rb_attrs(b)
            )
        );
        let r2 = xa_be_leaf_rw_put_blk(r1, xa_be_leaf_rb_mk(okn, None, tail(sp), xa_be_leaf_rb_term(b), None));
        let r3 = xa_be_leaf_rw_put_blk(
            r2,
            xa_be_leaf_rb_mk(bln, None, None, xa_be_leaf_rw_bail_term(), vec!["cold"])
        );
        let r4 = map_put(r3, "order", xa_be_leaf_rw_splice(r3.get("order"), dbn, vec![dbn, okn, bln]));
        xa_be_leaf_rw_dirty(xa_be_leaf_rw_log(r4, vec![sym("r9g"), dbn, okn, bln, dn]))
    }
}

