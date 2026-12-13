// [Alien pure view (rust) | 213 fns, 0 structs | 0 effectful]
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

/// Matches an `i8` load index as unit-stride `(cons 'zero nil)` or offset `(cons 'tag off)` / `(cons 'raw off)`.
pub fn xa_air_opt_lv_u8_idx_off(idx: Val, lp: Val, iv: Val, fx: Val) -> Val {
    let pn = iv[1];
    let pval = iv[2];
    let op = xa_air_opt_loop_def_op(idx, fx);
    let args = xa_air_opt_loop_def_args(idx, fx);
    if al_truthy(&(xa_air_opt_loop_u_p(idx, pn, pval, fx))) {
        cons(sym("zero"), None)
    } else if (al_truthy(&(pval)) &&
        (op == "l.sar") &&
        (xa_list_len(args) == 2) &&
        (xa_air_opt_loop_imm(nth(1, args)) == 3) &&
        (xa_air_opt_loop_def_op(nth(0, args), fx) == "l.add")) {
        let aa = xa_air_opt_loop_def_args(nth(0, args), fx);
        if (al_truthy(&(xa_air_opt_loop_x_p(nth(0, aa), pn, true, fx))) &&
            al_truthy(&(xa_air_opt_loop_inv_i64_p(nth(1, aa), lp, fx)))) {
            cons(sym("tag"), nth(1, aa))
        } else if (al_truthy(&(xa_air_opt_loop_x_p(nth(1, aa), pn, true, fx))) &&
            al_truthy(&(xa_air_opt_loop_inv_i64_p(nth(0, aa), lp, fx)))) {
            cons(sym("tag"), nth(0, aa))
        } else {
            None
        }
    } else if ((op == "l.add") && (xa_list_len(args) == 2)) {
        if (al_truthy(&(xa_air_opt_loop_u_p(nth(0, args), pn, pval, fx))) &&
            al_truthy(&(xa_air_opt_loop_inv_i64_p(nth(1, args), lp, fx)))) {
            cons(sym("raw"), nth(1, args))
        } else if (al_truthy(&(xa_air_opt_loop_u_p(nth(1, args), pn, pval, fx))) &&
            al_truthy(&(xa_air_opt_loop_inv_i64_p(nth(0, args), lp, fx)))) {
            cons(sym("raw"), nth(0, args))
        } else {
            None
        }
    } else {
        None
    }
}

/// Matches `(l.loadx (type i8) base idx 1 11)` from invariant `u8-vec` with unit-stride or offset index.
pub fn xa_air_opt_lv_u8_loadx_off(a: Val, lp: Val, iv: Val, fx: Val) -> Val {
    let ins = (if al_truthy(&(xa_air_opt_licm_var_p(a))) { xa_air_opt_loop_def(nth(1, a), fx) } else { None });
    let args = if ((!ins.is_none()) && (xa_air_opt_licm_opstr(xa_air_inst_op(ins)) == "l.loadx")) {
        xa_air_inst_args(ins)
    } else {
        None
    };
    let io = if ((xa_list_len(args) == 5) &&
            pairp(nth(0, args)) &&
            al_eq(head(nth(0, args)), sym("imm-type")) &&
            ((nth(1, nth(0, args))).to_string() == "i8") &&
            (xa_air_opt_loop_imm(nth(3, args)) == 1) &&
            (xa_air_opt_loop_imm(nth(4, args)) == 11) &&
            al_truthy(&(xa_air_opt_licm_var_p(nth(1, args)))) &&
            al_truthy(&(xa_air_opt_loop_kind_p(xa_air_opt_licm_facts_of(nth(1, nth(1, args)), fx[2]), "u8-vec"))) &&
            al_truthy(&(xa_air_opt_loop_inv_p(nth(1, args), lp, fx)))) {
        xa_air_opt_lv_u8_idx_off(nth(2, args), lp, iv, fx)
    } else {
        None
    };
    if io.is_none() {
        None
    } else {
        cons(nth(1, args), io)
    }
}

/// Matches `(l.zext i64 ld)` (untagged) or `(l.shl (l.zext i64 ld) 3)` (tagged) over `u8-vec`: `(base . off)` or nil.
pub fn xa_air_opt_lv_u8_zext_off(a: Val, tag_p: Val, lp: Val, iv: Val, fx: Val) -> Val {
    let op = xa_air_opt_loop_def_op(a, fx);
    let args = xa_air_opt_loop_def_args(a, fx);
    let z = (if (!al_truthy(&(tag_p))) { a } else { (if ((op == "l.shl") && (xa_list_len(args) == 2) && (xa_air_opt_loop_imm(nth(1, args)) == 3)) { nth(0, args) } else { None }) });
    let za = if ((!z.is_none()) && (xa_air_opt_loop_def_op(z, fx) == "l.zext")) {
        xa_air_opt_loop_def_args(z, fx)
    } else {
        None
    };
    if (pairp(za) && (xa_list_len(za) == 2)) {
        xa_air_opt_lv_u8_loadx_off(nth(1, za), lp, iv, fx)
    } else {
        None
    }
}

/// Matches a signed byte `s8` or masked u7 (`b & m`, `0 <= m <= 127`) `u8-vec` operand: `(list kind base off mask)`.
pub fn xa_air_opt_lv_s8_term(a: Val, tag_p: Val, lp: Val, iv: Val, fx: Val) -> Val {
    let op = xa_air_opt_loop_def_op(a, fx);
    let args = xa_air_opt_loop_def_args(a, fx);
    let bias = (if al_truthy(&(tag_p)) { 1024 } else { 128 });
    let a0 = (if pairp(args) { nth(0, args) } else { None });
    let a1 = (if (xa_list_len(args) >= 2) { nth(1, args) } else { None });
    let k1 = (if a1.is_none() { None } else { xa_air_opt_loop_imm(a1) });
    if ((!al_truthy(&(tag_p))) && (op == "l.sar") && (k1 == 3)) {
        xa_air_opt_lv_s8_term(a0, true, lp, iv, fx)
    } else if (al_truthy(&(tag_p)) && (op == "l.shl") && (k1 == 3)) {
        xa_air_opt_lv_s8_term(a0, None, lp, iv, fx)
    } else if ((op == "l.sub") && (k1 == bias) && (xa_air_opt_loop_def_op(a0, fx) == "l.xor")) {
        let xa = xa_air_opt_loop_def_args(a0, fx);
        let y = (if (xa_air_opt_loop_imm(nth(1, xa)) == bias) { nth(0, xa) } else { (if (xa_air_opt_loop_imm(nth(0, xa)) == bias) { nth(1, xa) } else { None }) });
        let ld = (if y.is_none() { None } else { xa_air_opt_lv_u8_zext_off(y, tag_p, lp, iv, fx) });
        if ld.is_none() {
            None
        } else {
            vec![sym("s8"), head(ld), tail(ld), None]
        }
    } else if ((!al_truthy(&(tag_p))) && (op == "l.sext") && (xa_list_len(args) == 2)) {
        let ld = xa_air_opt_lv_u8_loadx_off(a1, lp, iv, fx);
        if ld.is_none() {
            None
        } else {
            vec![sym("s8"), head(ld), tail(ld), None]
        }
    } else if ((!al_truthy(&(tag_p))) &&
        (op == "l.sar") &&
        (k1 == 56) &&
        (xa_air_opt_loop_def_op(a0, fx) == "l.shl") &&
        (xa_air_opt_loop_imm(nth(1, xa_air_opt_loop_def_args(a0, fx))) == 56)) {
        let ld = xa_air_opt_lv_u8_zext_off(nth(0, xa_air_opt_loop_def_args(a0, fx)), None, lp, iv, fx);
        if ld.is_none() {
            None
        } else {
            vec![sym("s8"), head(ld), tail(ld), None]
        }
    } else if ((op == "l.and") && (xa_list_len(args) == 2)) {
        let k = (if numberp(k1) { k1 } else { xa_air_opt_loop_imm(a0) });
        let y = (if numberp(k1) { a0 } else { a1 });
        let m = (if (!numberp(k)) { -1 } else { (if al_truthy(&(tag_p)) { (if ((k & 7) == 0) { (k >> 3) } else { -1 }) } else { k }) });
        let ld = (if ((m >= 0) && (m <= 127)) { xa_air_opt_lv_u8_zext_off(y, tag_p, lp, iv, fx) } else { None });
        if ld.is_none() {
            None
        } else {
            vec![sym("mask"), head(ld), tail(ld), m]
        }
    } else {
        None
    }
}

/// Matches `l.mul` operands `ma` of a Family-4 dot loop as signed-byte / masked-u7 `v.sdot` terms.
pub fn xa_air_opt_lv_match_u8_mul(ma: Val, k: Val, aval: Val, lp: Val, iv: Val, fx: Val) -> Val {
    let s0 = xa_air_opt_lv_s8_term(nth(0, ma), None, lp, iv, fx);
    let s1 = (if s0.is_none() { None } else { xa_air_opt_lv_s8_term(nth(1, ma), aval, lp, iv, fx) });
    let t0 = if (al_truthy(&(aval)) && (s0.is_none() || s1.is_none())) {
        xa_air_opt_lv_s8_term(nth(0, ma), true, lp, iv, fx)
    } else {
        None
    };
    let t1 = (if t0.is_none() { None } else { xa_air_opt_lv_s8_term(nth(1, ma), None, lp, iv, fx) });
    if ((!s0.is_none()) && (!s1.is_none())) {
        vec![sym("u8sdot"), s0, s1, k, aval]
    } else if ((!t0.is_none()) && (!t1.is_none())) {
        vec![sym("u8sdot"), t0, t1, k, aval]
    } else {
        None
    }
}

/// Emits overflow-free sum `(mo + hi)` and `(mo + lo)` bounds checks for an offset-indexed `u8-vec` term.
pub fn xa_air_opt_lv_u8_chk_off(mb: Val, os: Val, pr: Val, b0: Val, lm1: Val, iv: Val, lp: Val, fx: Val, am: Val, ms: Val) -> Val {
    let mo = xa_air_opt_loop_mat(tail(os), lp, fx, am, ms, 0);
    if mo.is_none() {
        None
    } else {
        let tag_p = al_eq(head(os), sym("tag"));
        let u0 = if ((!al_truthy(&(tag_p))) && al_truthy(&(iv[2]))) {
            xa_air_opt_loop_emit(tail(mo), "lv_u0", "i64", "l.sar", vec![b0, vec![sym("imm-i"), 3]], fx)
        } else {
            cons(b0, tail(mo))
        };
        let lo_r = xa_air_opt_loop_emit2(
            tail(u0),
            "lv_ol",
            "i64",
            "lv_ov0",
            "b1",
            "l.add.ovf",
            vec![head(mo), head(u0)],
            fx
        );
        let hi_r = xa_air_opt_loop_emit2(
            nth(2, lo_r),
            "lv_oh",
            "i64",
            "lv_ov1",
            "b1",
            "l.add.ovf",
            vec![head(mo), (if al_truthy(&(tag_p)) { lm1 } else { pr[3] })],
            fx
        );
        let z0 = xa_air_opt_loop_emit(
            nth(2, hi_r),
            "lv_z0",
            "i64",
            "l.zext",
            vec![vec![sym("imm-type"), "i64"], nth(1, lo_r)],
            fx
        );
        let z1 = xa_air_opt_loop_emit(
            tail(z0),
            "lv_z1",
            "i64",
            "l.zext",
            vec![vec![sym("imm-type"), "i64"], nth(1, hi_r)],
            fx
        );
        let zo = xa_air_opt_loop_emit(tail(z1), "lv_zo", "i64", "l.or", vec![head(z0), head(z1)], fx);
        let c_ov = xa_air_opt_loop_emit(tail(zo), "lv_no", "b1", "l.eq", vec![head(zo), vec![sym("imm-i"), 0]], fx);
        let ilo = if al_truthy(&(tag_p)) {
            xa_air_opt_loop_emit(
                tail(c_ov),
                "lv_il",
                "i64",
                "l.sar",
                vec![nth(0, lo_r), vec![sym("imm-i"), 3]],
                fx
            )
        } else {
            cons(nth(0, lo_r), tail(c_ov))
        };
        let ihi = if al_truthy(&(tag_p)) {
            xa_air_opt_loop_emit(
                tail(ilo),
                "lv_ih",
                "i64",
                "l.sar",
                vec![nth(0, hi_r), vec![sym("imm-i"), 3]],
                fx
            )
        } else {
            cons(nth(0, hi_r), tail(ilo))
        };
        let c_ge = xa_air_opt_loop_emit(tail(ihi), "lv_ge", "b1", "l.ge", vec![head(ilo), vec![sym("imm-i"), 0]], fx);
        let c_lt = xa_air_opt_lv_chk_len(mb, 3, head(ihi), tail(c_ge), fx);
        let ob = if al_truthy(&(tag_p)) {
            xa_air_opt_loop_emit(tail(c_lt), "lv_ou", "i64", "l.sar", vec![head(mo), vec![sym("imm-i"), 3]], fx)
        } else {
            cons(head(mo), tail(c_lt))
        };
        let boff = xa_air_opt_loop_emit(tail(ob), "lv_bo", "i64", "l.add", vec![head(ob), vec![sym("imm-i"), 11]], fx);
        let cs0 = vec![head(c_ov), head(c_ge), head(c_lt)];
        if al_truthy(&(tag_p)) {
            let al = xa_air_opt_loop_emit(tail(boff), "lv_oa", "i64", "l.and", vec![head(mo), vec![sym("imm-i"), 7]], fx);
            let c_al = xa_air_opt_loop_emit(tail(al), "lv_oc", "b1", "l.eq", vec![head(al), vec![sym("imm-i"), 0]], fx);
            vec![head(boff), cons(head(c_al), cs0), tail(c_al)]
        } else {
            vec![head(boff), cs0, tail(boff)]
        }
    }
}

/// Materializes base, preheader bounds/overflow guards, byte offset and optional mask broadcast for one `v.sdot` term.
pub fn xa_air_opt_lv_u8_chk_term(term: Val, pr: Val, b0: Val, lm1: Val, iv: Val, lp: Val, fx: Val, am: Val, ms: Val) -> Val {
    let mb = xa_air_opt_loop_mat(nth(1, term), lp, fx, am, ms, 0);
    let os = nth(2, term);
    let vbty = vec![sym("vec"), "i8", 16];
    let prep = (if mb.is_none() { None } else { (if al_eq(head(os), sym("zero")) { {
        let cl = xa_air_opt_lv_chk_len(head(mb), 3, pr[3], tail(mb), fx);
        vec![None, vec![head(cl)], tail(cl)]
    } } else { xa_air_opt_lv_u8_chk_off(head(mb), os, pr, b0, lm1, iv, lp, fx, am, tail(mb)) }) });
    if prep.is_none() {
        None
    } else if al_eq(head(term), sym("mask")) {
        let vm = xa_air_opt_loop_emit(
            nth(2, prep),
            "lv_vm",
            vbty,
            "v.broadcast",
            vec![vec![sym("imm-type"), vbty], vec![sym("imm-i"), nth(3, term)]],
            fx
        );
        vec![head(mb), nth(0, prep), head(vm), nth(1, prep), tail(vm)]
    } else {
        vec![head(mb), nth(0, prep), None, nth(1, prep), nth(2, prep)]
    }
}

/// Checks `b0 >= 0`, `(b0 & 7) == 0`, and `tc <= max_tc`, then builds the 16-wide `v.sdot` loop: `(fn . vhdr)` or nil.
pub fn xa_air_opt_lv_emit_u8_sdot(fn_: Val, fx: Val, lp: Val, iv: Val, spec: Val) -> Val {
    let dk = xa_air_opt_loop_disp(lp, fx, HashMap::new());
    let am = dk[2];
    let pr = xa_air_opt_lv_pre_range(lp, iv, fx, dk, 16);
    let b0 = (if pr.is_none() { None } else { xa_air_opt_loop_b0(iv, dk, pr[4], fx) });
    let lm1 = if b0.is_none() {
        None
    } else {
        xa_air_opt_loop_emit(tail(b0), "lv_lm", "i64", "l.sub", vec![pr[2], vec![sym("imm-i"), 1]], fx)
    };
    let tc = if lm1.is_none() {
        None
    } else {
        xa_air_opt_loop_emit(tail(lm1), "lv_tc", "i64", "l.sub", vec![pr[2], head(b0)], fx)
    };
    let c_tc = if tc.is_none() {
        None
    } else {
        xa_air_opt_loop_emit(
            tail(tc),
            "lv_cm",
            "b1",
            "l.le",
            vec![head(tc), vec![sym("imm-i"), (if al_truthy(&(iv[2])) { 4194176 } else { 524272 })]],
            fx
        )
    };
    let c_al = (if c_tc.is_none() { None } else { (if al_truthy(&(iv[2])) { {
        let ba = xa_air_opt_loop_emit(tail(c_tc), "lv_ba", "i64", "l.and", vec![head(b0), vec![sym("imm-i"), 7]], fx);
        xa_air_opt_loop_emit(tail(ba), "lv_bc", "b1", "l.eq", vec![head(ba), vec![sym("imm-i"), 0]], fx)
    } } else { cons(None, tail(c_tc)) }) });
    let ta = if c_al.is_none() {
        None
    } else {
        xa_air_opt_lv_u8_chk_term(spec[1], pr, head(b0), head(lm1), iv, lp, fx, am, tail(c_al))
    };
    let tb = if ta.is_none() {
        None
    } else {
        xa_air_opt_lv_u8_chk_term(spec[2], pr, head(b0), head(lm1), iv, lp, fx, am, nth(4, ta))
    };
    if tb.is_none() {
        None
    } else {
        let vty = vec![sym("vec"), "i32", 4];
        let vz = xa_air_opt_loop_emit(
            nth(4, tb),
            "lv_vz",
            vty,
            "v.broadcast",
            vec![vec![sym("imm-type"), vty], vec![sym("imm-i"), 0]],
            fx
        );
        let cs0 = append(nth(3, ta), append(nth(3, tb), cons(head(c_tc), pr[0])));
        let all = xa_air_opt_loop_all((if head(c_al).is_none() { cs0 } else { cons(head(c_al), cs0) }), tail(vz), fx);
        let tk0 = tail(all)[1];
        let vb_nm = xa_air_opt_loop_fresh_blk(lp[5], "_vb", 0, fx[1], tk0);
        let ve_nm = xa_air_opt_loop_fresh_blk(lp[5], "_ve", 0, fx[1], map_put(tk0, vb_nm, true));
        let tk1 = map_put(map_put(tk0, vb_nm, true), ve_nm, true);
        let va_n = xa_air_opt_licm_fresh("lv_va", "_", 0, fx[2], tk1);
        let vh = xa_air_opt_lv_mk_vhdr(
            lp,
            iv,
            fx,
            pr[1],
            vec![vec![va_n, vty]],
            vb_nm,
            ve_nm,
            map_put(tk1, va_n, true)
        );
        let vbody = xa_air_opt_lv_u8_sdot_body(vb_nm, nth(1, vh), nth(2, vh), nth(3, vh), nth(4, vh), ta, tb, iv, fx, nth(5, vh));
        let dps = xa_air_opt_loop_param_vars(dk[1], None);
        let dterm = xa_air_mk_term(
            "br",
            vec![
                head(all),
                vec![sym("blk-ref"), nth(1, vh), append(dps, vec![head(vz)])],
                vec![sym("blk-ref"), lp[5], dps]
            ],
            None,
            None
        );
        cons(
            xa_air_opt_loop_assemble(
                fn_,
                fx,
                lp,
                HashMap::new(),
                vec![
                    xa_air_opt_loop_disp_blk(dk, tail(all), dterm),
                    nth(0, vh),
                    head(vbody),
                    xa_air_opt_lv_u8_sdot_exit(ve_nm, lp, spec, fx, tail(vbody))
                ],
                dk[0]
            ),
            nth(1, vh)
        )
    }
}

/// Builds the 16-wide `v.sdot` loop body block: returns `(blk . taken)`.
pub fn xa_air_opt_lv_u8_sdot_body(vb_nm: Val, vh_nm: Val, hvars: Val, evars: Val, xv: Val, ta: Val, tb: Val, iv: Val, fx: Val, taken: Val) -> Val {
    let vbty = vec![sym("vec"), "i8", 16];
    let vty = vec![sym("vec"), "i32", 4];
    let ms0 = xa_air_opt_loop_ms(taken);
    let u = if al_truthy(&(iv[2])) {
        xa_air_opt_loop_emit(ms0, "lv_vu", "i64", "l.sar", vec![xv, vec![sym("imm-i"), 3]], fx)
    } else {
        cons(xv, ms0)
    };
    let oa = xa_air_opt_loop_emit(
        tail(u),
        "lv_oa",
        "i64",
        "l.add",
        vec![head(u), (if (nth(1, ta)).is_none() { vec![sym("imm-i"), 11] } else { nth(1, ta) })],
        fx
    );
    let ob = if ((nth(1, ta)).is_none() && (nth(1, tb)).is_none()) {
        oa
    } else {
        xa_air_opt_loop_emit(
            tail(oa),
            "lv_ob",
            "i64",
            "l.add",
            vec![head(u), (if (nth(1, tb)).is_none() { vec![sym("imm-i"), 11] } else { nth(1, tb) })],
            fx
        )
    };
    let la0 = xa_air_opt_loop_emit(
        tail(ob),
        "lv_la",
        vbty,
        "v.load",
        vec![vec![sym("imm-type"), vbty], nth(0, ta), head(oa)],
        fx
    );
    let la = if (nth(2, ta)).is_none() {
        la0
    } else {
        xa_air_opt_loop_emit(tail(la0), "lv_ma", vbty, "v.and", vec![head(la0), nth(2, ta)], fx)
    };
    let lb0 = xa_air_opt_loop_emit(
        tail(la),
        "lv_lb",
        vbty,
        "v.load",
        vec![vec![sym("imm-type"), vbty], nth(0, tb), head(ob)],
        fx
    );
    let lb = if (nth(2, tb)).is_none() {
        lb0
    } else {
        xa_air_opt_loop_emit(tail(lb0), "lv_mb", vbty, "v.and", vec![head(lb0), nth(2, tb)], fx)
    };
    let va2 = xa_air_opt_loop_emit(tail(lb), "lv_vd", vty, "v.sdot", vec![nth(0, evars), head(la), head(lb)], fx);
    let in_ = xa_air_opt_lv_step_iv(xv, iv, 16, tail(va2), fx);
    let blk = xa_air_mk_blk(
        -1,
        vb_nm,
        None,
        xa_air_list_to_vec(reverse(tail(in_)[0])),
        xa_air_opt_loop_jump(
            vec![
                sym("blk-ref"),
                vh_nm,
                append(xa_air_opt_lv_set_nth(hvars, iv[0], head(in_), 0, None), vec![head(va2)])
            ]
        ),
        None
    );
    cons(blk, tail(in_)[1])
}

/// Builds the `v.sdot` horizontal reduction exit block jumping to the scalar remainder loop.
pub fn xa_air_opt_lv_u8_sdot_exit(ve_nm: Val, lp: Val, spec: Val, fx: Val, taken: Val) -> Val {
    let vty = vec![sym("vec"), "i32", 4];
    let hps = xa_air_blk_params(al_vec_ref(fx[0], lp[0]));
    let r = xa_air_opt_loop_name_vals(hps, fx, HashMap::new(), taken);
    let eps0 = xa_air_opt_loop_ren_params(hps, head(r), None);
    let hvs = xa_air_opt_loop_param_vars(eps0, None);
    let va_n = xa_air_opt_licm_fresh("lv_ea", "_", 0, fx[2], tail(r));
    let sm = xa_air_opt_lv_red4_i32(
        vec![sym("var"), va_n],
        "l.add",
        xa_air_opt_loop_ms(map_put(tail(r), va_n, true)),
        fx
    );
    let aidx = spec[3];
    let comb = xa_air_opt_lv_add_acc(head(sm), nth(aidx, hvs), spec[4], tail(sm), fx);
    xa_air_mk_blk(
        -1,
        ve_nm,
        append(eps0, vec![vec![va_n, vty]]),
        xa_air_list_to_vec(reverse(tail(comb)[0])),
        xa_air_opt_loop_jump(vec![sym("blk-ref"), lp[5], xa_air_opt_lv_set_nth(hvs, aidx, head(comb), 0, None)]),
        None
    )
}

/// True when `op` with `attrs` is a plain non-safepoint memory store that cannot allocate, move objects, or run GC.
pub fn xa_air_opt_gvn_store_only_p(op: Val, attrs: Val) -> Val {
    (
        (!al_truthy(&(xa_air_opt_gvn_special_attrs_p(attrs)))) &&
        ((op == "l.store") || ((op == "l.storex") || (op == "v.store")))
    )
}

/// True when GVN key `k` remains valid across a plain non-safepoint store.
// local
fn xa_air_opt_gvn_store_keep_p(k: Val, valtbl: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_gvn_key_mem_p(k)))) {
        true
    } else if ((k.len() > 17) && al_truthy(&(string_eq_at(k, 0, "l.load:var:6:i64:")))) {
        xa_air_opt_licm_str_kind_p(
            xa_air_v_val_facts(
                (&k[17..k.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                valtbl
            )
        )
    } else if ((k.len() > 17) && al_truthy(&(string_eq_at(k, 0, "l.load:var:3:i64:")))) {
        xa_air_opt_licm_pvec_kind_p(
            xa_air_v_val_facts(
                (&k[17..k.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                valtbl
            )
        )
    } else {
        None
    }
}

/// True when every key of `ks` survives a plain store, letting the caller reuse `av` without allocation.
// local
fn xa_air_opt_gvn_store_all_p(ks: Val, valtbl: Val) -> Val {
    if ks.is_none() {
        true
    } else if al_truthy(&(xa_air_opt_gvn_store_keep_p(head(ks), valtbl))) {
        xa_air_opt_gvn_store_all_p(tail(ks), valtbl)
    } else {
        None
    }
}

/// Rebuilds a GVN pmap keeping only keys that survive a plain non-safepoint store.
// local
fn xa_air_opt_gvn_store_rebuild(ks: Val, src: Val, valtbl: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let k = head(ks);
        let keep = xa_air_opt_gvn_store_keep_p(k, valtbl);
        xa_air_opt_gvn_store_rebuild(tail(ks), src, valtbl, (if al_truthy(&(keep)) { xa_air_opt_pmap_put(acc, k, src.get(k)) } else { acc }))
    }
}

/// Handles a GVN barrier in `xa-air-opt-gvn-insts`.
pub fn xa_air_opt_gvn_on_barrier(op: Val, attrs: Val, av: Val, vctx: Val, valtbl: Val) -> Val {
    if ((!vctx.is_none()) && al_truthy(&(xa_air_opt_gvn_store_only_p(op, attrs)))) {
        let m = av[0];
        let ks = map_keys(m);
        if al_truthy(&(xa_air_opt_gvn_store_all_p(ks, valtbl))) {
            av
        } else {
            let pm = xa_air_opt_gvn_store_rebuild(ks, m, valtbl, xa_air_opt_pmap_empty());
            vec![pm[0], pm[1], pm[2], xa_air_opt_gvn_av_safe(av)]
        }
    } else {
        xa_air_opt_gvn_filter_pure(av)
    }
}

/// Extracts `(root-var . delta)` when `ins` is `(= (d i64) (l.add/l.sub (var x) (imm-i k)))` with `x : i64`, flattening `add-m`.
// local
fn xa_air_opt_l_idx_add_entry(op: Val, args: Val, add_m: Val, valtbl: Val) -> Val {
    if (!(pairp(args) && pairp(tail(args)) && tail(tail(args)).is_none())) {
        None
    } else {
        let a0 = nth(0, args);
        let a1 = nth(1, args);
        let t0 = xa_air_v_op_tag(a0);
        let t1 = xa_air_v_op_tag(a1);
        let pair = (if ((op == "l.add") && al_eq(t0, sym("var")) && al_eq(t1, sym("imm-i"))) { cons(xa_air_v_op_arg1(a0), xa_air_v_op_arg1(a1)) } else { (if ((op == "l.add") && al_eq(t0, sym("imm-i")) && al_eq(t1, sym("var"))) { cons(xa_air_v_op_arg1(a1), xa_air_v_op_arg1(a0)) } else { (if ((op == "l.sub") && al_eq(t0, sym("var")) && al_eq(t1, sym("imm-i"))) { {
            let k = xa_air_v_op_arg1(a1);
            if (numberp(k) && (!f64p(k)) && al_truthy(&(xa_air_l_fixnum_fits(k)))) {
                cons(xa_air_v_op_arg1(a0), (0 - k))
            } else {
                None
            }
        } } else { None }) }) });
        if (pair.is_none() ||
            (!numberp(tail(pair))) ||
            f64p(tail(pair)) ||
            (!al_truthy(&(xa_air_l_fixnum_fits(tail(pair))))) ||
            (!(al_truthy(&(xa_air_v_type_is_p(xa_air_v_val_type(head(pair), valtbl), "i64")))))) {
            None
        } else {
            let prev = add_m.get(head(pair));
            if (prev.is_none() || al_eq(head(prev), sym("shl"))) {
                pair
            } else {
                let sum_2 = (tail(prev) + tail(pair));
                if al_truthy(&(xa_air_l_fixnum_fits(sum_2))) {
                    cons(head(prev), sum_2)
                } else {
                    pair
                }
            }
        }
    }
}

/// Returns native scaled-index byte scale `4` (`i32`, `k=2`) or `8` (`i64`/`val`/`ptr`/`f64`, `k=3`) for `(l.shl x k)`, else 0.
// local
fn xa_air_opt_l_idx_shl_scale(tyop: Val, k: i64) -> i64 {
    let ts = xa_air_v_op_arg1(tyop).to_string();
    if ((k == 2) && (ts == "i32")) {
        4
    } else if ((k == 3) && ((ts == "i64") || (ts == "val") || (ts == "ptr") || (ts == "f64"))) {
        8
    } else {
        0
    }
}

/// Folds `(l.loadx (type T) base (l.add x k) sc [d])` into `(l.loadx (type T) base x sc (d + k*sc))` when disp is 0..
// local
fn xa_air_opt_l_idx_fold_loadx(ins: Val, args: Val, add_m: Val) -> Val {
    let n = xa_list_len(args);
    if ((n < 4) ||
        (n > 5) ||
        (!(al_eq(xa_air_v_op_tag(nth(0, args)), sym("imm-type")))) ||
        (!(al_eq(xa_air_v_op_tag(nth(2, args)), sym("var")))) ||
        (!(al_eq(xa_air_v_op_tag(nth(3, args)), sym("imm-i"))))) {
        None
    } else {
        let hit = add_m.get(xa_air_v_op_arg1(nth(2, args)));
        let sc = xa_air_v_op_arg1(nth(3, args));
        let d = (if (n == 4) { 0 } else { (if al_eq(xa_air_v_op_tag(nth(4, args)), sym("imm-i")) { xa_air_v_op_arg1(nth(4, args)) } else { None }) });
        if (hit.is_none() ||
            d.is_none() ||
            (!numberp(sc)) ||
            f64p(sc) ||
            (!al_truthy(&(xa_air_l_fixnum_fits(sc)))) ||
            (!numberp(d)) ||
            f64p(d)) {
            None
        } else if al_eq(head(hit), sym("shl")) {
            let nsc = (if (sc == 1) { xa_air_opt_l_idx_shl_scale(nth(0, args), nth(2, hit)) } else { 0 });
            if (nsc > 0) {
                xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    "l.loadx",
                    if (n == 5) {
                        vec![
                            nth(0, args),
                            nth(1, args),
                            vec![sym("var"), nth(1, hit)],
                            vec![sym("imm-i"), nsc],
                            nth(4, args)
                        ]
                    } else {
                        vec![nth(0, args), nth(1, args), vec![sym("var"), nth(1, hit)], vec![sym("imm-i"), nsc]]
                    },
                    xa_air_inst_facts(ins),
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins)
                )
            } else {
                None
            }
        } else if (!((sc == 1) || (sc == 2) || (sc == 4) || (sc == 8))) {
            None
        } else {
            let nd = (d + (tail(hit) * sc));
            if ((nd >= 0) && (nd <= 4095)) {
                xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    "l.loadx",
                    vec![nth(0, args), nth(1, args), vec![sym("var"), head(hit)], nth(3, args), vec![sym("imm-i"), nd]],
                    xa_air_inst_facts(ins),
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins)
                )
            } else {
                None
            }
        }
    }
}

/// Folds `(l.storex (type T) base (l.add x k) sc [d] val)` into `(l.storex (type T) base x sc (d + k*sc) val)`.
// local
fn xa_air_opt_l_idx_fold_storex(ins: Val, args: Val, add_m: Val) -> Val {
    let n = xa_list_len(args);
    if ((n < 5) ||
        (n > 6) ||
        (!(al_eq(xa_air_v_op_tag(nth(0, args)), sym("imm-type")))) ||
        (!(al_eq(xa_air_v_op_tag(nth(2, args)), sym("var")))) ||
        (!(al_eq(xa_air_v_op_tag(nth(3, args)), sym("imm-i"))))) {
        None
    } else {
        let hit = add_m.get(xa_air_v_op_arg1(nth(2, args)));
        let sc = xa_air_v_op_arg1(nth(3, args));
        let d = (if (n == 5) { 0 } else { (if al_eq(xa_air_v_op_tag(nth(4, args)), sym("imm-i")) { xa_air_v_op_arg1(nth(4, args)) } else { None }) });
        let vop = (if (n == 6) { nth(5, args) } else { nth(4, args) });
        if (hit.is_none() ||
            al_eq(head(hit), sym("shl")) ||
            d.is_none() ||
            (!numberp(sc)) ||
            f64p(sc) ||
            (!al_truthy(&(xa_air_l_fixnum_fits(sc)))) ||
            (!numberp(d)) ||
            f64p(d) ||
            (!((sc == 1) || (sc == 2) || (sc == 4) || (sc == 8)))) {
            None
        } else {
            let nd = (d + (tail(hit) * sc));
            if ((nd >= 0) && (nd <= 4095)) {
                xa_air_mk_inst(
                    None,
                    "l.storex",
                    vec![
                        nth(0, args),
                        nth(1, args),
                        vec![sym("var"), head(hit)],
                        nth(3, args),
                        vec![sym("imm-i"), nd],
                        vop
                    ],
                    xa_air_inst_facts(ins),
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins)
                )
            } else {
                None
            }
        }
    }
}

/// Rewrites one block's indexed loads and stores without crossing any safepoint barrier.
// local
fn xa_air_opt_l_idx_insts(insts: Vec<Val>, i: i64, n: i64, valtbl: Val, add_m: Val, sar3_m: Val, bsar_m: Val, safe_m: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        cons((if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { insts }), chg)
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
        let args = xa_air_inst_args(ins);
        let attrs = xa_air_inst_attrs(ins);
        let dsts = xa_air_inst_dsts(ins);
        let rw0 = (if (add_m.len() == 0) { None } else { (if (op == "l.loadx") { xa_air_opt_l_idx_fold_loadx(ins, args, add_m) } else { (if (op == "l.storex") { xa_air_opt_l_idx_fold_storex(ins, args, add_m) } else { None }) }) });
        let sr = if (rw0.is_none() && (sar3_m.len() > 0) && ((op == "l.loadx") || (op == "l.storex"))) {
            xa_air_opt_l_idx_fold_sar3(ins, op, args, sar3_m, bsar_m, safe_m, valtbl)
        } else {
            cons(None, bsar_m)
        };
        let rw = (if rw0.is_none() { head(sr) } else { rw0 });
        let bsar1 = tail(sr);
        let ins1 = (if rw.is_none() { ins } else { rw });
        let chg1 = (if al_truthy(&(chg)) { chg } else { (!rw.is_none()) });
        let nacc = (if al_truthy(&(chg)) { cons(ins1, acc) } else { (if (!rw.is_none()) { cons(ins1, xa_air_opt_gvn_prefix(insts, 0, i, None)) } else { None }) });
        let is_bar = if (op == "h.arena.exit") {
            true
        } else {
            if al_truthy(&(xa_air_opt_gvn_barrier_p(op, attrs))) {
                (!(al_truthy(&(xa_air_opt_gvn_store_only_p(op, attrs)))))
            } else {
                None
            }
        };
        let nadd = (if al_truthy(&(is_bar)) { HashMap::new() } else { (if (((op == "l.add") || (op == "l.sub")) &&
            pairp(dsts) &&
            tail(dsts).is_none() &&
            (xa_air_v_dst_type(head(dsts)) == "i64")) { {
            let e = xa_air_opt_l_idx_add_entry(op, args, add_m, valtbl);
            if e.is_none() {
                add_m
            } else {
                map_put(add_m, xa_air_v_dst_name(head(dsts)), e)
            }
        } } else { (if ((op == "l.shl") &&
            attrs.is_none() &&
            pairp(dsts) &&
            tail(dsts).is_none() &&
            (xa_air_v_dst_type(head(dsts)) == "i64") &&
            pairp(args) &&
            pairp(tail(args)) &&
            al_eq(xa_air_v_op_tag(nth(0, args)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")) &&
            al_truthy(&(xa_air_v_type_is_p(xa_air_v_val_type(xa_air_v_op_arg1(nth(0, args)), valtbl), "i64"))) &&
            al_truthy(&({
                let k = xa_air_v_op_arg1(nth(1, args));
                (numberp(k) && ((!f64p(k)) && ((k == 2) || (k == 3))))
            }))) { map_put(add_m, xa_air_v_dst_name(head(dsts)), vec![sym("shl"), xa_air_v_op_arg1(nth(0, args)), xa_air_v_op_arg1(nth(1, args))]) } else { add_m }) }) });
        let nsar3 = (if al_truthy(&(is_bar)) { HashMap::new() } else { (if ((op == "l.sar") &&
            pairp(dsts) &&
            tail(dsts).is_none() &&
            (xa_air_v_dst_type(head(dsts)) == "i64")) { {
            let se = xa_air_opt_l_idx_sar3_entry(args, add_m, valtbl);
            if se.is_none() {
                sar3_m
            } else {
                map_put(sar3_m, xa_air_v_dst_name(head(dsts)), se)
            }
        } } else { sar3_m }) });
        let nsafe = xa_air_opt_l_idx_safe_track(op, args, dsts, safe_m, valtbl);
        let nbsar = (if al_truthy(&(is_bar)) { HashMap::new() } else { bsar1 });
        xa_air_opt_l_idx_insts(insts, al_wrap((i + 1)), n, valtbl, nadd, nsar3, nbsar, nsafe, nacc, chg1)
    }
}

/// Applies `xa-air-opt-l-idx-insts` and `xa-air-opt-l-sink-cmp-sel` across blocks `b..nb-1`, returning `(blocks . changed)`.
// local
fn xa_air_opt_l_idx_blks(blocks: Vec<Val>, b: i64, nb: i64, valtbl: Val, acc: Val, chg: Val) -> Val {
    if (b >= nb) {
        cons((if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { blocks }), chg)
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let r0 = xa_air_opt_l_idx_insts(insts, 0, insts.len(), valtbl, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), None, None);
        let r1 = xa_air_opt_l_sink_cmp_sel(head(r0), 0, head(r0).len(), None, None);
        let bchg = al_or(tail(r0), || tail(r1));
        let nblk = if al_truthy(&(bchg)) {
            xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                head(r1),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            )
        } else {
            blk
        };
        xa_air_opt_l_idx_blks(blocks, al_wrap((b + 1)), nb, valtbl, cons(nblk, acc), (if al_truthy(&(chg)) { chg } else { bchg }))
    }
}

/// Post-loop `-O2` pass folding intra-block `(l.add x k)` offsets directly into `l.loadx`/`l.storex` displacements.
pub fn xa_air_opt_l_idx_disp_fn(fn_: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) {
        fn_
    } else {
        let blocks = xa_air_fn_blocks(fn_);
        let r = xa_air_opt_l_idx_blks(blocks, 0, blocks.len(), xa_air_fn_valtbl(fn_), None, None);
        if (!al_truthy(&(tail(r)))) {
            fn_
        } else {
            xa_air_opt_dce_fn(xa_air_opt_rebuild_fn_bi(fn_, head(r), xa_air_fn_blkidx(fn_)))
        }
    }
}

/// True when `insts[i..n)` contains an overflow-checked arithmetic op (`l.add.ovf`, `l.sub.ovf`.
// local
fn xa_air_opt_l_has_ovf_p(insts: Vec<Val>, i: i64, n: i64) -> Val {
    if (i >= n) {
        None
    } else {
        let op = xa_air_opt_licm_opstr(xa_air_inst_op(al_vec_ref(insts, i)));
        if ((op == "l.add.ovf") || (op == "l.sub.ovf") || (op == "l.mul.ovf")) {
            true
        } else {
            xa_air_opt_l_has_ovf_p(insts, al_wrap((i + 1)), n)
        }
    }
}

/// Canonical string representation of one scalar operand (`var` or `imm-i`) for intra-block CSE keys, else nil.
// local
fn xa_air_opt_l_ovf_op_str(opnd: Val) -> Val {
    let tg = xa_air_v_op_tag(opnd);
    if al_eq(tg, sym("var")) {
        let vn = xa_air_v_op_arg1(opnd);
        concat("v", vn.len().to_string(), ":", vn)
    } else if al_eq(tg, sym("imm-i")) {
        concat("i:", xa_air_v_op_arg1(opnd).to_string())
    } else if al_eq(tg, sym("imm-type")) {
        concat("t:", xa_air_v_op_arg1(opnd).to_string())
    } else {
        None
    }
}

/// Lexicographic `a > b` over strings in pure Stage-0 Lisp for canonicalizing commutative CSE keys.
// local
fn xa_air_opt_l_ovf_str_gt_loop(a: String, b: String, i: i64, na: i64, nb: i64) -> bool {
    if (i >= na) {
        None
    } else if (i >= nb) {
        true
    } else {
        let ca = al_at(a, i);
        let cb = al_at(b, i);
        if (ca > cb) {
            true
        } else if (ca < cb) {
            None
        } else {
            xa_air_opt_l_ovf_str_gt_loop(a, b, al_wrap((i + 1)), na, nb)
        }
    }
}

/// Builds a canonical key for a 1- or 2-arg pure op, ordering commutative operands lexicographically.
// local
fn xa_air_opt_l_ovf_key(op: Val, args: Val, comm_p: Val) -> Val {
    if (!pairp(args)) {
        None
    } else if tail(args).is_none() {
        let s0 = xa_air_opt_l_ovf_op_str(head(args));
        if s0.is_none() {
            None
        } else {
            concat(op, "|", s0)
        }
    } else if tail(tail(args)).is_none() {
        let s0 = xa_air_opt_l_ovf_op_str(nth(0, args));
        let s1 = xa_air_opt_l_ovf_op_str(nth(1, args));
        if (s0.is_none() || s1.is_none()) {
            None
        } else if (al_truthy(&(comm_p)) &&
            al_truthy(&(xa_air_opt_l_ovf_str_gt_loop(s0, s1, 0, s0.len(), s1.len())))) {
            concat(op, "|", s1, "|", s0)
        } else {
            concat(op, "|", s0, "|", s1)
        }
    } else {
        None
    }
}

/// Merges two small variable sets (maps `v -> t`) up to cap 48 for `l.and`/`l.or` idempotence tracking.
// local
fn xa_air_opt_l_ovf_set_merge(ks: Val, m: Val, cap: Val) -> Val {
    if (ks.is_none() || (m.len() >= cap)) {
        m
    } else {
        xa_air_opt_l_ovf_set_merge(tail(ks), map_put(m, head(ks), true), cap)
    }
}

/// Returns the combined operand set of `(op va vb)` for associative/idempotent `l.and` or `l.or`.
// local
fn xa_air_opt_l_ovf_chain_set(va: Val, vb: Val, cm: Val) -> Val {
    let sa = cm.get(va);
    let sb = cm.get(vb);
    let m0 = map_put(map_put((if sa.is_none() { HashMap::new() } else { sa }), va, true), vb, true);
    if sb.is_none() {
        m0
    } else {
        xa_air_opt_l_ovf_set_merge(map_keys(sb), m0, 48)
    }
}

/// Checks whether `(l.and va vb)` or `(l.or va vb)` is redundant with a same-typed operand already folded into the chain.
// local
fn xa_air_opt_l_ovf_idemp(a0: Val, a1: Val, d0ty: Val, cm: Val, valtbl: Val) -> Val {
    if (al_eq(xa_air_v_op_tag(a0), sym("var")) && al_eq(xa_air_v_op_tag(a1), sym("var"))) {
        let va = xa_air_v_op_arg1(a0);
        let vb = xa_air_v_op_arg1(a1);
        let sa = cm.get(va);
        let sb = cm.get(vb);
        let r = (if (va == vb) { a0 } else { (if ((!sa.is_none()) && sa.contains_key(vb)) { a0 } else { (if ((!sb.is_none()) && sb.contains_key(va)) { a1 } else { None }) }) });
        if ((!r.is_none()) &&
            al_truthy(&(xa_air_type_eq_p(d0ty, xa_air_v_val_type(xa_air_v_op_arg1(r), valtbl))))) {
            r
        } else {
            None
        }
    } else {
        None
    }
}

/// Classifies pure 1-result ops eligible for intra-block CSE alongside `*.ovf` dispatch deduplication.
// local
fn xa_air_opt_l_ovf_pure_comm(op: Val) -> Val {
    if ((op == "l.add") ||
        (op == "l.mul") ||
        (op == "l.and") ||
        (op == "l.or") ||
        (op == "l.eq") ||
        (op == "l.ne")) {
        sym("comm")
    } else if ((op == "l.zext") ||
        (op == "l.sub") ||
        (op == "l.lt") ||
        (op == "l.le") ||
        (op == "l.gt") ||
        (op == "l.ge") ||
        (op == "l.ult") ||
        (op == "l.ule") ||
        (op == "l.ugt") ||
        (op == "l.uge") ||
        (op == "l.sar") ||
        (op == "l.shl")) {
        sym("ord")
    } else {
        None
    }
}

/// Deduplicates 2-result `*.ovf`, 1-result pure ops, and redundant `l.and`/`l.or` chain ops inside one block.
// local
fn xa_air_opt_l_ovf_insts(insts: Vec<Val>, i: i64, n: i64, valtbl: Val, subst: Val, ovf_m: Val, pure_m: Val, and_m: Val, or_m: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        vec![(if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { insts }), subst, chg]
    } else {
        let orig = al_vec_ref(insts, i);
        let ins = (if (subst.len() == 0) { orig } else { xa_air_opt_subst_inst(orig, subst) });
        let sub_chg = (!(al_eq(ins, orig)));
        let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
        let args = xa_air_inst_args(ins);
        let dsts = xa_air_inst_dsts(ins);
        let facts = xa_air_inst_facts(ins);
        let attrs = xa_air_inst_attrs(ins);
        let nacc_keep = (if al_truthy(&(chg)) { cons(ins, acc) } else { (if al_truthy(&(sub_chg)) { cons(ins, xa_air_opt_gvn_prefix(insts, 0, i, None)) } else { None }) });
        let chg_keep = (if al_truthy(&(chg)) { chg } else { sub_chg });
        if ((op == "h.arena.exit") ||
            (al_truthy(&(xa_air_opt_gvn_barrier_p(op, attrs))) &&
                (!(al_truthy(&(xa_air_opt_gvn_store_only_p(op, attrs))))))) {
            xa_air_opt_l_ovf_insts(insts, al_wrap((i + 1)), n, valtbl, subst, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), nacc_keep, chg_keep)
        } else if (attrs.is_none() &&
            ((op == "l.add.ovf") || (op == "l.sub.ovf") || (op == "l.mul.ovf")) &&
            pairp(dsts) &&
            pairp(tail(dsts)) &&
            tail(tail(dsts)).is_none()) {
            let k = xa_air_opt_l_ovf_key(op, args, (!(op == "l.sub.ovf")));
            let hit = (if k.is_none() { None } else { ovf_m.get(k) });
            let d0 = xa_air_v_dst_name(nth(0, dsts));
            let d1 = xa_air_v_dst_name(nth(1, dsts));
            if ((!hit.is_none()) && (facts.is_none() || (facts == nth(2, hit)))) {
                xa_air_opt_l_ovf_insts(insts, al_wrap((i + 1)), n, valtbl, map_put(map_put(subst, d0, vec![sym("var"), nth(0, hit)]), d1, vec![sym("var"), nth(1, hit)]), ovf_m, pure_m, and_m, or_m, (if al_truthy(&(chg)) { acc } else { xa_air_opt_gvn_prefix(insts, 0, i, None) }), true)
            } else {
                xa_air_opt_l_ovf_insts(insts, al_wrap((i + 1)), n, valtbl, subst, (if (k.is_none() || (!hit.is_none())) { ovf_m } else { map_put(ovf_m, k, vec![d0, d1, facts]) }), pure_m, and_m, or_m, nacc_keep, chg_keep)
            }
        } else if (attrs.is_none() && pairp(dsts) && tail(dsts).is_none()) {
            let d0 = xa_air_v_dst_name(head(dsts));
            let d0ty = xa_air_v_dst_type(head(dsts));
            let is_and = ((op == "l.and") && (pairp(args) && pairp(tail(args))));
            let is_or = ((op == "l.or") && (pairp(args) && pairp(tail(args))));
            let idemp = (if (!facts.is_none()) { None } else { (if al_truthy(&(is_and)) { xa_air_opt_l_ovf_idemp(nth(0, args), nth(1, args), d0ty, and_m, valtbl) } else { (if al_truthy(&(is_or)) { xa_air_opt_l_ovf_idemp(nth(0, args), nth(1, args), d0ty, or_m, valtbl) } else { None }) }) });
            let pk = (if (!idemp.is_none()) { None } else { xa_air_opt_l_ovf_pure_comm(op) });
            let k0 = (if pk.is_none() { None } else { xa_air_opt_l_ovf_key(op, args, al_eq(pk, sym("comm"))) });
            let k = (if k0.is_none() { None } else { concat(d0ty.to_string(), "|", k0) });
            let hit = (if k.is_none() { None } else { pure_m.get(k) });
            if (!idemp.is_none()) {
                xa_air_opt_l_ovf_insts(insts, al_wrap((i + 1)), n, valtbl, map_put(subst, d0, idemp), ovf_m, pure_m, and_m, or_m, (if al_truthy(&(chg)) { acc } else { xa_air_opt_gvn_prefix(insts, 0, i, None) }), true)
            } else if ((!hit.is_none()) &&
                al_truthy(&(xa_air_type_eq_p(d0ty, nth(1, hit)))) &&
                (facts.is_none() || (facts == nth(2, hit)))) {
                xa_air_opt_l_ovf_insts(insts, al_wrap((i + 1)), n, valtbl, map_put(subst, d0, vec![sym("var"), nth(0, hit)]), ovf_m, pure_m, and_m, or_m, (if al_truthy(&(chg)) { acc } else { xa_air_opt_gvn_prefix(insts, 0, i, None) }), true)
            } else {
                let npure = if (k.is_none() || (!hit.is_none())) {
                    pure_m
                } else {
                    map_put(pure_m, k, vec![d0, d0ty, facts])
                };
                let vv_same = if al_truthy(&((if al_truthy(&(is_and)) { is_and } else { is_or }))) {
                    if al_eq(xa_air_v_op_tag(nth(0, args)), sym("var")) {
                        if al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) {
                            if al_truthy(&(xa_air_type_eq_p(d0ty, xa_air_v_val_type(xa_air_v_op_arg1(nth(0, args)), valtbl)))) {
                                xa_air_type_eq_p(d0ty, xa_air_v_val_type(xa_air_v_op_arg1(nth(1, args)), valtbl))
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
                let nand = if (al_truthy(&(is_and)) && al_truthy(&(vv_same))) {
                    map_put(and_m, d0, xa_air_opt_l_ovf_chain_set(xa_air_v_op_arg1(nth(0, args)), xa_air_v_op_arg1(nth(1, args)), and_m))
                } else {
                    and_m
                };
                let nor = if (al_truthy(&(is_or)) && al_truthy(&(vv_same))) {
                    map_put(or_m, d0, xa_air_opt_l_ovf_chain_set(xa_air_v_op_arg1(nth(0, args)), xa_air_v_op_arg1(nth(1, args)), or_m))
                } else {
                    or_m
                };
                xa_air_opt_l_ovf_insts(insts, al_wrap((i + 1)), n, valtbl, subst, ovf_m, npure, nand, nor, nacc_keep, chg_keep)
            }
        } else {
            xa_air_opt_l_ovf_insts(insts, al_wrap((i + 1)), n, valtbl, subst, ovf_m, pure_m, and_m, or_m, nacc_keep, chg_keep)
        }
    }
}

/// Walks blocks `b..nb-1`, running `xa-air-opt-l-ovf-insts` on any block that contains a `*.ovf` instruction.
// local
fn xa_air_opt_l_ovf_blks(blocks: Vec<Val>, b: i64, nb: i64, valtbl: Val, gsubst: Val, acc: Val, chg: Val) -> Val {
    if (b >= nb) {
        vec![(if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { blocks }), gsubst, chg]
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let ni = insts.len();
        if (!(al_truthy(&(xa_air_opt_l_has_ovf_p(insts, 0, ni))))) {
            xa_air_opt_l_ovf_blks(blocks, al_wrap((b + 1)), nb, valtbl, gsubst, cons(blk, acc), chg)
        } else {
            let r = xa_air_opt_l_ovf_insts(insts, 0, ni, valtbl, gsubst, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), None, None);
            let nsubst = nth(1, r);
            let term0 = xa_air_blk_term(blk);
            let nterm = (if (nsubst.len() == 0) { term0 } else { xa_air_opt_subst_term(term0, nsubst) });
            let bchg = al_or(nth(2, r), || (!(al_eq(nterm, term0))));
            let nblk = if al_truthy(&(bchg)) {
                xa_air_mk_blk(
                    xa_air_blk_id(blk),
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    nth(0, r),
                    nterm,
                    xa_air_blk_attrs(blk)
                )
            } else {
                blk
            };
            xa_air_opt_l_ovf_blks(blocks, al_wrap((b + 1)), nb, valtbl, nsubst, cons(nblk, acc), (if al_truthy(&(chg)) { chg } else { bchg }))
        }
    }
}

/// Post-loop `-O2` pass deduplicating 2-result `*.ovf` arithmetic and redundant `l.and`/`l.or` chains in dispatch blocks.
pub fn xa_air_opt_l_ovf_cse_fn(fn_: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) {
        fn_
    } else {
        let blocks = xa_air_fn_blocks(fn_);
        let nb = blocks.len();
        let r = xa_air_opt_l_ovf_blks(blocks, 0, nb, xa_air_fn_valtbl(fn_), HashMap::new(), None, None);
        if (!(al_truthy(&(nth(2, r))))) {
            fn_
        } else {
            let b1 = nth(0, r);
            let gs = nth(1, r);
            let b2 = (if (gs.len() > 0) { xa_air_opt_apply_subst_blks(b1, 0, nb, gs, None) } else { b1 });
            xa_air_opt_dce_fn(xa_air_opt_rebuild_fn_bi(fn_, b2, xa_air_fn_blkidx(fn_)))
        }
    }
}

/// True when any block of `blocks[b..nb)` contains an `l.fcmp` instruction (fast gate.
// local
fn xa_air_opt_l_fabs_has_fcmp_p(blocks: Vec<Val>, b: i64, nb: i64) -> Val {
    if (b >= nb) {
        None
    } else {
        let insts = xa_air_blk_insts(al_vec_ref(blocks, b));
        if al_truthy(&(xa_air_opt_l_fabs_insts_fcmp_p(insts, 0, insts.len()))) {
            true
        } else {
            xa_air_opt_l_fabs_has_fcmp_p(blocks, al_wrap((b + 1)), nb)
        }
    }
}

/// True when `insts[i..n)` contains an `l.fcmp` instruction.
// local
fn xa_air_opt_l_fabs_insts_fcmp_p(insts: Vec<Val>, i: i64, n: i64) -> Val {
    if (i >= n) {
        None
    } else if (xa_air_opt_licm_opstr(xa_air_inst_op(al_vec_ref(insts, i))) == "l.fcmp") {
        true
    } else {
        xa_air_opt_l_fabs_insts_fcmp_p(insts, al_wrap((i + 1)), n)
    }
}

/// True when `op` is a `var` defined by `(l.bitcast (type f64) (i 0))` (exact IEEE-754 +0.0).
// local
fn xa_air_opt_l_fabs_zero_p(op: Val, valtbl: Val, blocks: Val) -> Val {
    if (!(al_eq(xa_air_v_op_tag(op), sym("var")))) {
        None
    } else {
        let ins = xa_air_opt_l_kgf_def(xa_air_v_op_arg1(op), valtbl, blocks);
        if (!ins.is_none()) {
            if (xa_air_opt_licm_opstr(xa_air_inst_op(ins)) == "l.bitcast") {
                {
                    let as_ = xa_air_inst_args(ins);
                    (
                        pairp(as_) &&
                        (
                            pairp(tail(as_)) &&
                            (
                                tail(tail(as_)).is_none() &&
                                (
                                    al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
                                    (
                                        ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "f64") &&
                                        (al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) && (xa_air_v_op_arg1(nth(1, as_)) == 0))
                                    )
                                )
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
    }
}

/// Returns `(x-var z-var)` when `ins` is `(= (c b1) (l.fcmp (sym pred) (var x) (var z)))` with `z == +0.0`.
// local
fn xa_air_opt_l_fabs_match_cmp(ins: Val, pred: Val, valtbl: Val, blocks: Val) -> Val {
    if (ins.is_none() || (!(xa_air_opt_licm_opstr(xa_air_inst_op(ins)) == "l.fcmp"))) {
        None
    } else {
        let as_ = xa_air_inst_args(ins);
        if (pairp(as_) &&
            pairp(tail(as_)) &&
            pairp(tail(tail(as_))) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-sym")) &&
            ((xa_air_v_op_arg1(nth(0, as_))).to_string() == pred) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            al_truthy(&(xa_air_opt_l_fabs_zero_p(nth(2, as_), valtbl, blocks)))) {
            cons(xa_air_v_op_arg1(nth(1, as_)), xa_air_v_op_arg1(nth(2, as_)))
        } else {
            None
        }
    }
}

/// True when `ins` is `(= (nx f64) (l.fsub (var z) (var x)))`, returning `nx` or nil.
// local
fn xa_air_opt_l_fabs_fsub_dst(ins: Val, x: Val, z: Val) -> Val {
    if (ins.is_none() || (!(xa_air_opt_licm_opstr(xa_air_inst_op(ins)) == "l.fsub"))) {
        None
    } else {
        let as_ = xa_air_inst_args(ins);
        let ds = xa_air_inst_dsts(ins);
        if (pairp(ds) &&
            tail(ds).is_none() &&
            pairp(as_) &&
            pairp(tail(as_)) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, as_)) == z) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == x)) {
            xa_air_v_dst_name(head(ds))
        } else {
            None
        }
    }
}

/// True when `ins` is `(= (nv val) (h.const nil))`, returning `nv` or nil.
// local
fn xa_air_opt_l_fabs_nil_dst(ins: Val) -> Val {
    if (ins.is_none() || (!(xa_air_opt_licm_opstr(xa_air_inst_op(ins)) == "h.const"))) {
        None
    } else {
        let as_ = xa_air_inst_args(ins);
        let ds = xa_air_inst_dsts(ins);
        if (pairp(ds) &&
            tail(ds).is_none() &&
            pairp(as_) &&
            al_eq(xa_air_v_op_tag(head(as_)), sym("imm-nil"))) {
            xa_air_v_dst_name(head(ds))
        } else {
            None
        }
    }
}

/// Returns index where `xs` equals `(var vx)` and `ys` equals `(var vy)` with all other elements equal, else -1.
// local
fn xa_air_opt_l_fabs_diff_pos(xs: Val, ys: Val, vx: Val, vy: Val, i: i64, pos: i64) -> i64 {
    if (xs.is_none() && ys.is_none()) {
        pos
    } else if (xs.is_none() || ys.is_none()) {
        -1
    } else if (head(xs) == head(ys)) {
        xa_air_opt_l_fabs_diff_pos(tail(xs), tail(ys), vx, vy, al_wrap((i + 1)), pos)
    } else if ((pos < 0) && (head(xs) == vec![sym("var"), vx]) && (head(ys) == vec![sym("var"), vy])) {
        xa_air_opt_l_fabs_diff_pos(tail(xs), tail(ys), vx, vy, al_wrap((i + 1)), i)
    } else {
        -1
    }
}

/// Replaces element `pos` of list `xs` with `nv`.
// local
fn xa_air_opt_l_fabs_set_nth(xs: Val, pos: i64, nv: Val, i: i64, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        xa_air_opt_l_fabs_set_nth(tail(xs), pos, nv, al_wrap((i + 1)), cons((if (i == pos) { nv } else { head(xs) }), acc))
    }
}

/// True when operand list `ops` references variable `vn` (directly, not inside blk-refs).
// local
fn xa_air_opt_l_fabs_ops_has_p(ops: Val, vn: Val) -> Val {
    if ops.is_none() {
        None
    } else if (al_eq(xa_air_v_op_tag(head(ops)), sym("var")) && (xa_air_v_op_arg1(head(ops)) == vn)) {
        true
    } else {
        xa_air_opt_l_fabs_ops_has_p(tail(ops), vn)
    }
}

/// Collects target block parameter names that receive `vn` across `blk-ref` args in `ops`, or `'bad` on non-f64/other use.
// local
fn xa_air_opt_l_fabs_bref_targets(bargs: Val, params: Val, vn: Val, acc: Val) -> Val {
    if (bargs.is_none() || params.is_none()) {
        acc
    } else if (al_eq(xa_air_v_op_tag(head(bargs)), sym("var")) && (xa_air_v_op_arg1(head(bargs)) == vn)) {
        if (xa_air_v_param_type(head(params)) == "f64") {
            xa_air_opt_l_fabs_bref_targets(tail(bargs), tail(params), vn, cons(xa_air_v_param_name(head(params)), acc))
        } else {
            sym("bad")
        }
    } else {
        xa_air_opt_l_fabs_bref_targets(tail(bargs), tail(params), vn, acc)
    }
}

/// Walks `insts[i..n)` checking that every use of `vn` is an `l.fcmp` instruction.
// local
fn xa_air_opt_l_fabs_insts_fcmp_only_p(insts: Vec<Val>, i: i64, n: i64, vn: Val) -> Val {
    if (i >= n) {
        true
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
        if (al_truthy(&(xa_air_opt_l_fabs_ops_has_p(xa_air_inst_args(ins), vn))) && (!(op == "l.fcmp"))) {
            None
        } else {
            xa_air_opt_l_fabs_insts_fcmp_only_p(insts, al_wrap((i + 1)), n, vn)
        }
    }
}

/// Checks terminator uses of `vn` in block `blk`, pushing receiving `f64` block params onto `wl`, or returning `'bad`.
// local
fn xa_air_opt_l_fabs_term_flow(term: Val, vn: Val, blocks: Val, blkidx: Val, wl: Val) -> Val {
    if term.is_none() {
        wl
    } else {
        let op = xa_air_opt_licm_opstr(xa_air_term_op(term));
        let args = xa_air_term_args(term);
        if ((op == "jump") || (op == "br")) {
            xa_air_opt_l_fabs_term_brefs(args, vn, blocks, blkidx, wl)
        } else if al_truthy(&(xa_air_opt_licm_str_in_p(vn, xa_air_opt_licm_term_vars(args, None)))) {
            sym("bad")
        } else {
            wl
        }
    }
}

/// Walks `blk-ref` operands of a `jump`/`br` terminator collecting `f64` params receiving `vn`.
// local
fn xa_air_opt_l_fabs_term_brefs(args: Val, vn: Val, blocks: Val, blkidx: Val, wl: Val) -> Val {
    if args.is_none() {
        wl
    } else if al_eq(xa_air_v_op_tag(head(args)), sym("blk-ref")) {
        let tid = blkidx.get(xa_air_v_op_arg1(head(args)));
        let tblk = (if tid.is_none() { None } else { al_vec_ref(blocks, tid) });
        let r = if tblk.is_none() {
            sym("bad")
        } else {
            xa_air_opt_l_fabs_bref_targets(xa_air_v_op_arg2(head(args)), xa_air_blk_params(tblk), vn, wl)
        };
        if al_eq(r, sym("bad")) {
            sym("bad")
        } else {
            xa_air_opt_l_fabs_term_brefs(tail(args), vn, blocks, blkidx, r)
        }
    } else if (al_eq(xa_air_v_op_tag(head(args)), sym("var")) && (xa_air_v_op_arg1(head(args)) == vn)) {
        sym("bad")
    } else {
        xa_air_opt_l_fabs_term_brefs(tail(args), vn, blocks, blkidx, wl)
    }
}

/// Scans all blocks `b..nb-1` checking that `vn` only feeds `l.fcmp` and `f64` block params (returning new `wl` or `'bad`).
// local
fn xa_air_opt_l_fabs_scan_one(blocks: Vec<Val>, b: i64, nb: i64, blkidx: Val, vn: Val, wl: Val) -> Val {
    if (b >= nb) {
        wl
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        if (!(al_truthy(&(xa_air_opt_l_fabs_insts_fcmp_only_p(insts, 0, insts.len(), vn))))) {
            sym("bad")
        } else {
            let wl1 = xa_air_opt_l_fabs_term_flow(xa_air_blk_term(blk), vn, blocks, blkidx, wl);
            if al_eq(wl1, sym("bad")) {
                sym("bad")
            } else {
                xa_air_opt_l_fabs_scan_one(blocks, al_wrap((b + 1)), nb, blkidx, vn, wl1)
            }
        }
    }
}

/// True when `vn` (and every `f64` block parameter it flows into) is ONLY ever used by `l.fcmp` (bit-exact for -0.0 & -NaN).
// local
fn xa_air_opt_l_fabs_fcmp_only_p(wl: Val, seen: Val, blocks: Val, blkidx: Val, fuel: i64) -> Val {
    if wl.is_none() {
        true
    } else if (fuel <= 0) {
        None
    } else if seen.contains_key(head(wl)) {
        xa_air_opt_l_fabs_fcmp_only_p(tail(wl), seen, blocks, blkidx, fuel)
    } else {
        let r = xa_air_opt_l_fabs_scan_one(blocks, 0, blocks.len(), blkidx, head(wl), tail(wl));
        if al_eq(r, sym("bad")) {
            None
        } else {
            xa_air_opt_l_fabs_fcmp_only_p(r, map_put(seen, head(wl), true), blocks, blkidx, al_wrap((fuel - 1)))
        }
    }
}

/// True when `cvar` in `blk` is an ordered `l.fcmp` (`olt`/`ole`/`ogt`/`oge`/`oeq`) involving `vn` (so NaN is always false).
// local
fn xa_air_opt_l_fabs_ord_cmp_p(blk: Val, cvar: Val, vn: Val) -> Val {
    let insts = xa_air_blk_insts(blk);
    let ci = xa_air_opt_l_fmm_def(insts, al_wrap((insts.len() - 1)), cvar);
    if (ci.is_none() || (!(xa_air_opt_licm_opstr(xa_air_inst_op(ci)) == "l.fcmp"))) {
        None
    } else {
        let as_ = xa_air_inst_args(ci);
        let pr = if (pairp(as_) && al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-sym"))) {
            (xa_air_v_op_arg1(nth(0, as_))).to_string()
        } else {
            ""
        };
        (
            ((pr == "ogt") || ((pr == "oge") || ((pr == "olt") || ((pr == "ole") || (pr == "oeq"))))) &&
            ((nth(1, as_) == vec![sym("var"), vn]) || (nth(2, as_) == vec![sym("var"), vn]))
        )
    }
}

/// True when every use of `vn` in blocks `b..nb-1` is `l.fcmp` or on the TRUE arm of an ordered `l.fcmp` of `vn`.
// local
fn xa_air_opt_l_fabs_no_nan_blks_p(blocks: Vec<Val>, b: i64, nb: i64, vn: Val) -> Val {
    if (b >= nb) {
        true
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let term = xa_air_blk_term(blk);
        if (!(al_truthy(&(xa_air_opt_l_fabs_insts_fcmp_only_p(insts, 0, insts.len(), vn))))) {
            None
        } else {
            let op = (if term.is_none() { "" } else { xa_air_opt_licm_opstr(xa_air_term_op(term)) });
            let as_ = (if term.is_none() { None } else { xa_air_term_args(term) });
            let ok = (if term.is_none() { true } else { (if ((op == "br") &&
                (xa_list_len(as_) == 3) &&
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("blk-ref")) &&
                al_eq(xa_air_v_op_tag(nth(2, as_)), sym("blk-ref"))) { {
                let in_t = xa_air_opt_l_fabs_ops_has_p(xa_air_v_op_arg2(nth(1, as_)), vn);
                let in_f = xa_air_opt_l_fabs_ops_has_p(xa_air_v_op_arg2(nth(2, as_)), vn);
                if (!al_truthy(&(in_f))) {
                    if (!al_truthy(&(in_t))) {
                        true
                    } else {
                        xa_air_opt_l_fabs_ord_cmp_p(blk, xa_air_v_op_arg1(nth(0, as_)), vn)
                    }
                } else {
                    None
                }
            } } else { (!(al_truthy(&(xa_air_opt_licm_str_in_p(vn, xa_air_opt_licm_term_vars(as_, None)))))) }) });
            if al_truthy(&(ok)) {
                xa_air_opt_l_fabs_no_nan_blks_p(blocks, al_wrap((b + 1)), nb, vn)
            } else {
                None
            }
        }
    }
}

/// True when `b1` is the exact 3-inst f64-boxing return block storing companion `fvar`.
// local
fn xa_air_opt_l_fabs_box_ret_p(b1: Val, fvar: Val) -> Val {
    let ins = xa_air_blk_insts(b1);
    let tm = xa_air_blk_term(b1);
    if (!((ins.len() == 3) && (!tm.is_none()) && (xa_air_opt_licm_opstr(xa_air_term_op(tm)) == "ret"))) {
        None
    } else {
        let i0 = ins[0];
        let i1 = ins[1];
        let i2 = ins[2];
        let p0 = xa_air_sroa_dst1(i0);
        let r2 = xa_air_sroa_dst1(i2);
        if (!p0.is_none()) {
            if (!r2.is_none()) {
                if (xa_air_opt_licm_opstr(xa_air_inst_op(i0)) == "l.alloc") {
                    if (xa_air_inst_args(i0) == vec![vec![sym("imm-i"), 16], vec![sym("imm-i"), 4312]]) {
                        if (xa_air_opt_licm_opstr(xa_air_inst_op(i1)) == "l.store") {
                            if al_truthy(&({
                                    let a1 = xa_air_inst_args(i1);
                                    (
                                        (xa_list_len(a1) == 4) &&
                                        (
                                            al_eq(xa_air_v_op_tag(nth(0, a1)), sym("imm-type")) &&
                                            (
                                                ((xa_air_v_op_arg1(nth(0, a1))).to_string() == "f64") &&
                                                (
                                                    (nth(1, a1) == vec![sym("var"), p0]) &&
                                                    ((nth(2, a1) == vec![sym("imm-i"), 8]) && (nth(3, a1) == vec![sym("var"), fvar]))
                                                )
                                            )
                                        )
                                    )
                                })) {
                                (
                                    (xa_air_opt_licm_opstr(xa_air_inst_op(i2)) == "l.tag") &&
                                    (
                                        (xa_air_inst_args(i2) == vec![vec![sym("var"), p0], vec![sym("imm-i"), 5]]) &&
                                        (xa_air_term_args(tm) == vec![vec![sym("var"), r2]])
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
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// True when `blk` is a shadow-box nil-check block.
// local
fn xa_air_opt_l_fabs_nil_check_blk_p(blk: Val, fvar: Val, sb: Val, blocks: Val, blkidx: Val, pred_cnt: Val) -> Val {
    let insts = xa_air_blk_insts(blk);
    let ni = insts.len();
    let term = xa_air_blk_term(blk);
    if (!((ni == 2) && (!term.is_none()) && (xa_air_opt_licm_opstr(xa_air_term_op(term)) == "br"))) {
        None
    } else {
        let i0 = insts[0];
        let i1 = insts[1];
        let d0 = xa_air_sroa_dst1(i0);
        let d1 = xa_air_sroa_dst1(i1);
        let ta = xa_air_term_args(term);
        let t1 = if ((xa_list_len(ta) == 3) &&
                al_eq(xa_air_v_op_tag(nth(1, ta)), sym("blk-ref")) &&
                (xa_air_v_op_arg2(nth(1, ta))).is_none()) {
            blkidx.get(xa_air_v_op_arg1(nth(1, ta)))
        } else {
            None
        };
        let t2 = if ((xa_list_len(ta) == 3) &&
                al_eq(xa_air_v_op_tag(nth(2, ta)), sym("blk-ref")) &&
                (xa_air_v_op_arg2(nth(2, ta))).is_none()) {
            blkidx.get(xa_air_v_op_arg1(nth(2, ta)))
        } else {
            None
        };
        if (xa_air_opt_licm_opstr(xa_air_inst_op(i0)) == "l.val.bits") {
            if (xa_air_inst_args(i0) == vec![vec![sym("var"), sb]]) {
                if (xa_air_opt_licm_opstr(xa_air_inst_op(i1)) == "l.eq") {
                    if (xa_air_inst_args(i1) == vec![vec![sym("var"), d0], vec![sym("imm-i"), 7]]) {
                        if (nth(0, ta) == vec![sym("var"), d1]) {
                            if (!t1.is_none()) {
                                if (!t2.is_none()) {
                                    if (pred_cnt.get(t2) == 1) {
                                        {
                                            let b1 = al_vec_ref(blocks, t1);
                                            let b2 = al_vec_ref(blocks, t2);
                                            let tm2 = xa_air_blk_term(b2);
                                            if (xa_air_blk_insts(b2).len() == 0) {
                                                if (!tm2.is_none()) {
                                                    if (xa_air_opt_licm_opstr(xa_air_term_op(tm2)) == "ret") {
                                                        if (xa_air_term_args(tm2) == vec![vec![sym("var"), sb]]) {
                                                            xa_air_opt_l_fabs_box_ret_p(b1, fvar)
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
}

/// True when `blk` is a bare `(ret sb)` block entered solely as the non-nil return arm of a verified nil-check block.
// local
fn xa_air_opt_l_fabs_sb_ret_blk_p(blk: Val, fvar: Val, sb: Val, blocks: Val, blkidx: Val, pred_cnt: Val) -> Val {
    let tm = xa_air_blk_term(blk);
    if (xa_air_blk_insts(blk).len() == 0) {
        if (!tm.is_none()) {
            if (xa_air_opt_licm_opstr(xa_air_term_op(tm)) == "ret") {
                if (xa_air_term_args(tm) == vec![vec![sym("var"), sb]]) {
                    xa_air_opt_l_fabs_any_nil_check_for_p(blocks, 0, blocks.len(), xa_air_blk_name(blk), fvar, sb, blkidx, pred_cnt)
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

/// True when some block.
// local
fn xa_air_opt_l_fabs_any_nil_check_for_p(blocks: Vec<Val>, b: i64, nb: i64, rname: Val, fvar: Val, sb: Val, blkidx: Val, pred_cnt: Val) -> Val {
    if (b >= nb) {
        None
    } else {
        let blk = al_vec_ref(blocks, b);
        let tm = xa_air_blk_term(blk);
        let ta = if ((!tm.is_none()) && (xa_air_opt_licm_opstr(xa_air_term_op(tm)) == "br")) {
            xa_air_term_args(tm)
        } else {
            None
        };
        if ((xa_list_len(ta) == 3) &&
            al_eq(xa_air_v_op_tag(nth(2, ta)), sym("blk-ref")) &&
            (xa_air_v_op_arg1(nth(2, ta)) == rname) &&
            al_truthy(&(xa_air_opt_l_fabs_nil_check_blk_p(blk, fvar, sb, blocks, blkidx, pred_cnt)))) {
            true
        } else {
            xa_air_opt_l_fabs_any_nil_check_for_p(blocks, al_wrap((b + 1)), nb, rname, fvar, sb, blkidx, pred_cnt)
        }
    }
}

/// Collects paired `(f64-param . val-param)` targets receiving `(fvar . sb)` across `blk-ref`s, or `'bad` on any other use.
// local
fn xa_air_opt_l_fabs_sb_scan(blocks: Vec<Val>, b: i64, nb: i64, blkidx: Val, pred_cnt: Val, fvar: Val, sb: Val, wl: Val) -> Val {
    if (b >= nb) {
        wl
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let ni = insts.len();
        let used_i = xa_air_opt_l_fabs_insts_has_p(insts, 0, ni, sb);
        if (al_truthy(&(used_i)) &&
            (!(al_truthy(&(xa_air_opt_l_fabs_nil_check_blk_p(blk, fvar, sb, blocks, blkidx, pred_cnt)))))) {
            sym("bad")
        } else if al_truthy(&(used_i)) {
            xa_air_opt_l_fabs_sb_scan(blocks, al_wrap((b + 1)), nb, blkidx, pred_cnt, fvar, sb, wl)
        } else if al_truthy(&(xa_air_opt_l_fabs_sb_ret_blk_p(blk, fvar, sb, blocks, blkidx, pred_cnt))) {
            xa_air_opt_l_fabs_sb_scan(blocks, al_wrap((b + 1)), nb, blkidx, pred_cnt, fvar, sb, wl)
        } else {
            let term = xa_air_blk_term(blk);
            let op = (if term.is_none() { "" } else { xa_air_opt_licm_opstr(xa_air_term_op(term)) });
            let as_ = (if term.is_none() { None } else { xa_air_term_args(term) });
            if (term.is_none() || (op == "jump") || (op == "br")) {
                let wl1 = xa_air_opt_l_fabs_sb_brefs(as_, fvar, sb, blocks, blkidx, wl);
                if al_eq(wl1, sym("bad")) {
                    sym("bad")
                } else {
                    xa_air_opt_l_fabs_sb_scan(blocks, al_wrap((b + 1)), nb, blkidx, pred_cnt, fvar, sb, wl1)
                }
            } else if al_truthy(&(xa_air_opt_licm_str_in_p(sb, xa_air_opt_licm_term_vars(as_, None)))) {
                sym("bad")
            } else {
                xa_air_opt_l_fabs_sb_scan(blocks, al_wrap((b + 1)), nb, blkidx, pred_cnt, fvar, sb, wl)
            }
        }
    }
}

/// True when any instruction.
// local
fn xa_air_opt_l_fabs_insts_has_p(insts: Vec<Val>, i: i64, n: i64, vn: Val) -> Val {
    if (i >= n) {
        None
    } else if al_truthy(&(xa_air_opt_l_fabs_ops_has_p(xa_air_inst_args(al_vec_ref(insts, i)), vn))) {
        true
    } else {
        xa_air_opt_l_fabs_insts_has_p(insts, al_wrap((i + 1)), n, vn)
    }
}

/// Finds an `f64` block parameter receiving `(var fvar)` on an edge, else nil.
// local
fn xa_air_opt_l_fabs_find_fparam(bargs: Val, params: Val, fvar: Val) -> Val {
    if (bargs.is_none() || params.is_none()) {
        None
    } else if (al_eq(xa_air_v_op_tag(head(bargs)), sym("var")) &&
        (xa_air_v_op_arg1(head(bargs)) == fvar) &&
        (xa_air_v_param_type(head(params)) == "f64")) {
        xa_air_v_param_name(head(params))
    } else {
        xa_air_opt_l_fabs_find_fparam(tail(bargs), tail(params), fvar)
    }
}

/// Collects paired `(f64 . val)` block params receiving `(fvar . sb)` across `blk-ref` operands.
// local
fn xa_air_opt_l_fabs_sb_brefs(args: Val, fvar: Val, sb: Val, blocks: Val, blkidx: Val, wl: Val) -> Val {
    if args.is_none() {
        wl
    } else if al_eq(xa_air_v_op_tag(head(args)), sym("blk-ref")) {
        let tid = blkidx.get(xa_air_v_op_arg1(head(args)));
        let tblk = (if tid.is_none() { None } else { al_vec_ref(blocks, tid) });
        let bargs = xa_air_v_op_arg2(head(args));
        let ps = (if tblk.is_none() { None } else { xa_air_blk_params(tblk) });
        let pf = (if tblk.is_none() { None } else { xa_air_opt_l_fabs_find_fparam(bargs, ps, fvar) });
        let r = (if tblk.is_none() { sym("bad") } else { xa_air_opt_l_fabs_sb_params(bargs, ps, sb, pf, wl) });
        if al_eq(r, sym("bad")) {
            sym("bad")
        } else {
            xa_air_opt_l_fabs_sb_brefs(tail(args), fvar, sb, blocks, blkidx, r)
        }
    } else if (al_eq(xa_air_v_op_tag(head(args)), sym("var")) && (xa_air_v_op_arg1(head(args)) == sb)) {
        sym("bad")
    } else {
        xa_air_opt_l_fabs_sb_brefs(tail(args), fvar, sb, blocks, blkidx, wl)
    }
}

/// Collects paired `(pf . val-param)` entries for every `val` param receiving `sb` in one edge argument list.
// local
fn xa_air_opt_l_fabs_sb_params(bargs: Val, params: Val, sb: Val, pf: Val, wl: Val) -> Val {
    if (bargs.is_none() || params.is_none()) {
        wl
    } else if (al_eq(xa_air_v_op_tag(head(bargs)), sym("var")) && (xa_air_v_op_arg1(head(bargs)) == sb)) {
        if ((!pf.is_none()) && (xa_air_v_param_type(head(params)) == "val")) {
            xa_air_opt_l_fabs_sb_params(tail(bargs), tail(params), sb, pf, cons(cons(pf, xa_air_v_param_name(head(params))), wl))
        } else {
            sym("bad")
        }
    } else {
        xa_air_opt_l_fabs_sb_params(tail(bargs), tail(params), sb, pf, wl)
    }
}

/// True when every `(fvar . sb)` pair is strictly a shadow-box phi only checked against `nil` before boxing `fvar`.
// local
fn xa_air_opt_l_fabs_shadow_nil_p(wl: Val, seen: Val, blocks: Val, blkidx: Val, pred_cnt: Val, fuel: i64) -> Val {
    if wl.is_none() {
        true
    } else if (fuel <= 0) {
        None
    } else {
        let it = head(wl);
        let fv = head(it);
        let sb = tail(it);
        let sk = concat(fv, "|", sb);
        if seen.contains_key(sk) {
            xa_air_opt_l_fabs_shadow_nil_p(tail(wl), seen, blocks, blkidx, pred_cnt, fuel)
        } else {
            let r = xa_air_opt_l_fabs_sb_scan(blocks, 0, blocks.len(), blkidx, pred_cnt, fv, sb, tail(wl));
            if al_eq(r, sym("bad")) {
                None
            } else {
                xa_air_opt_l_fabs_shadow_nil_p(r, map_put(seen, sk, true), blocks, blkidx, pred_cnt, al_wrap((fuel - 1)))
            }
        }
    }
}

/// Matches Pattern A (2-arm `x < 0 ? 0 - x : x` with `fcmp`-only uses) or Pattern B.
// local
fn xa_air_opt_l_fabs_match(blk: Val, blocks: Val, blkidx: Val, valtbl: Val, pred_cnt: Val) -> Val {
    let term = xa_air_blk_term(blk);
    let ta = if ((!term.is_none()) && (xa_air_opt_licm_opstr(xa_air_term_op(term)) == "br")) {
        xa_air_term_args(term)
    } else {
        None
    };
    let cvar = if ((xa_list_len(ta) == 3) &&
            al_eq(xa_air_v_op_tag(nth(0, ta)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, ta)), sym("blk-ref")) &&
            al_eq(xa_air_v_op_tag(nth(2, ta)), sym("blk-ref"))) {
        xa_air_v_op_arg1(nth(0, ta))
    } else {
        None
    };
    let insts = xa_air_blk_insts(blk);
    let ci = if cvar.is_none() {
        None
    } else {
        xa_air_opt_l_fmm_def(insts, al_wrap((insts.len() - 1)), cvar)
    };
    let xz = xa_air_opt_l_fabs_match_cmp(ci, "olt", valtbl, blocks);
    let tref = (if xz.is_none() { None } else { nth(1, ta) });
    let fref = (if xz.is_none() { None } else { nth(2, ta) });
    let tid = if ((!tref.is_none()) && xa_air_v_op_arg2(tref).is_none()) {
        blkidx.get(xa_air_v_op_arg1(tref))
    } else {
        None
    };
    let tblk = if ((!tid.is_none()) &&
            (!(tid == xa_air_blk_id(blk))) &&
            (pred_cnt.get(tid) == 1) &&
            (xa_air_blk_params(al_vec_ref(blocks, tid))).is_none()) {
        al_vec_ref(blocks, tid)
    } else {
        None
    };
    if tblk.is_none() {
        None
    } else {
        let x = head(xz);
        let z = tail(xz);
        let tins = xa_air_blk_insts(tblk);
        let tni = tins.len();
        let ttm = xa_air_blk_term(tblk);
        let tjump = (
            (!ttm.is_none()) &&
            (
                (xa_air_opt_licm_opstr(xa_air_term_op(ttm)) == "jump") &&
                (
                    pairp(xa_air_term_args(ttm)) &&
                    al_eq(xa_air_v_op_tag(head(xa_air_term_args(ttm))), sym("blk-ref"))
                )
            )
        );
        let tjref = (if al_truthy(&(tjump)) { head(xa_air_term_args(ttm)) } else { None });
        let nx = if (al_truthy(&(tjump)) && (tni >= 1) && (tni <= 2)) {
            xa_air_opt_l_fabs_fsub_dst(tins[0], x, z)
        } else {
            None
        };
        if nx.is_none() {
            None
        } else if ((tni == 1) && (xa_air_v_op_arg1(tjref) == xa_air_v_op_arg1(fref))) {
            let pos = xa_air_opt_l_fabs_diff_pos(xa_air_v_op_arg2(tjref), xa_air_v_op_arg2(fref), nx, x, 0, -1);
            let jid = (if (pos >= 0) { blkidx.get(xa_air_v_op_arg1(tjref)) } else { None });
            let jp = (if jid.is_none() { None } else { nth(pos, xa_air_blk_params(al_vec_ref(blocks, jid))) });
            if ((!jp.is_none()) &&
                (xa_air_v_param_type(jp) == "f64") &&
                al_truthy(&(xa_air_opt_l_fabs_fcmp_only_p(vec![xa_air_v_param_name(jp)], HashMap::new(), blocks, blkidx, 64)))) {
                vec![sym("a"), x, xa_air_v_op_arg1(tjref), xa_air_v_op_arg2(fref), pos]
            } else {
                None
            }
        } else if xa_air_v_op_arg2(fref).is_none() {
            xa_air_opt_l_fabs_match_b(xa_air_blk_id(blk), tid, x, z, nx, tins, tni, tjref, fref, blocks, blkidx, valtbl, pred_cnt)
        } else {
            None
        }
    }
}

/// True when `zblk`'s 1-inst shadow-box value `zb` is either `(h.const nil)` or a proven `+0.0` `(h.const (data ...))`.
// local
fn xa_air_opt_l_fabs_zbox_ok_p(zblk: Val, zargs: Val) -> Val {
    if (!(pairp(zargs) &&
        pairp(tail(zargs)) &&
        tail(tail(zargs)).is_none() &&
        al_eq(xa_air_v_op_tag(nth(1, zargs)), sym("var")))) {
        None
    } else {
        let zins = xa_air_blk_insts(zblk);
        let zni = zins.len();
        let zbv = xa_air_v_op_arg1(nth(1, zargs));
        if (!(zni == 1)) {
            None
        } else {
            let i0 = zins[0];
            let as_ = xa_air_inst_args(i0);
            if (xa_air_sroa_dst1(i0) == zbv) {
                if (xa_air_opt_licm_opstr(xa_air_inst_op(i0)) == "h.const") {
                    if pairp(as_) {
                        if al_eq(xa_air_v_op_tag(head(as_)), sym("imm-nil")) {
                            true
                        } else {
                            if al_eq(xa_air_v_op_tag(head(as_)), sym("imm-data")) {
                                xa_air_v_has_attr_p(xa_air_inst_attrs(i0), "f64-zero")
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
            }
        }
    }
}

/// Matches Pattern B (`els_blk` testing `x == 0.0` -> `zero_blk` -> `J`) and checks NaN non-escape + shadow box.
// local
fn xa_air_opt_l_fabs_match_b(bid: i64, tid: i64, x: Val, z: Val, nx: Val, tins: Vec<Val>, tni: i64, tjref: Val, fref: Val, blocks: Val, blkidx: Val, valtbl: Val, pred_cnt: Val) -> Val {
    let fid = blkidx.get(xa_air_v_op_arg1(fref));
    let fblk = if ((!fid.is_none()) &&
            (!(fid == bid)) &&
            (!(fid == tid)) &&
            (pred_cnt.get(fid) == 1) &&
            (xa_air_blk_params(al_vec_ref(blocks, fid))).is_none()) {
        al_vec_ref(blocks, fid)
    } else {
        None
    };
    let fins = (if fblk.is_none() { None } else { xa_air_blk_insts(fblk) });
    let fni = (if fins.is_none() { 0 } else { fins.len() });
    let ftm = (if fblk.is_none() { None } else { xa_air_blk_term(fblk) });
    let fta = if ((!ftm.is_none()) && (xa_air_opt_licm_opstr(xa_air_term_op(ftm)) == "br")) {
        xa_air_term_args(ftm)
    } else {
        None
    };
    let eq_xz = if ((fni >= 1) &&
            (fni <= 2) &&
            (xa_list_len(fta) == 3) &&
            al_eq(xa_air_v_op_tag(nth(0, fta)), sym("var"))) {
        xa_air_opt_l_fabs_match_cmp(fins[0], "oeq", valtbl, blocks)
    } else {
        None
    };
    let c2v = (if eq_xz.is_none() { None } else { xa_air_sroa_dst1(fins[0]) });
    let zref = if ((!c2v.is_none()) &&
            (xa_air_v_op_arg1(nth(0, fta)) == c2v) &&
            (head(eq_xz) == x) &&
            (tail(eq_xz) == z) &&
            al_eq(xa_air_v_op_tag(nth(1, fta)), sym("blk-ref")) &&
            (xa_air_v_op_arg2(nth(1, fta))).is_none() &&
            al_eq(xa_air_v_op_tag(nth(2, fta)), sym("blk-ref"))) {
        nth(1, fta)
    } else {
        None
    };
    let jnm = xa_air_v_op_arg1(tjref);
    let zid = if ((!zref.is_none()) && (xa_air_v_op_arg1(nth(2, fta)) == jnm)) {
        blkidx.get(xa_air_v_op_arg1(zref))
    } else {
        None
    };
    let zblk = if ((!zid.is_none()) &&
            (!(zid == bid)) &&
            (!(zid == tid)) &&
            (!(zid == fid)) &&
            (pred_cnt.get(zid) == 1) &&
            (xa_air_blk_params(al_vec_ref(blocks, zid))).is_none()) {
        al_vec_ref(blocks, zid)
    } else {
        None
    };
    let ztm = (if zblk.is_none() { None } else { xa_air_blk_term(zblk) });
    let zjref = if ((!ztm.is_none()) &&
            (xa_air_opt_licm_opstr(xa_air_term_op(ztm)) == "jump") &&
            pairp(xa_air_term_args(ztm)) &&
            al_eq(xa_air_v_op_tag(head(xa_air_term_args(ztm))), sym("blk-ref"))) {
        head(xa_air_term_args(ztm))
    } else {
        None
    };
    let jid = (if ((!zjref.is_none()) && (xa_air_v_op_arg1(zjref) == jnm)) { blkidx.get(jnm) } else { None });
    let jps = (if jid.is_none() { None } else { xa_air_blk_params(al_vec_ref(blocks, jid)) });
    if jps.is_none() {
        None
    } else if ((tni == 1) &&
        (fni == 1) &&
        (xa_air_blk_insts(zblk).len() == 0) &&
        (xa_list_len(jps) == 1) &&
        (xa_air_v_param_type(head(jps)) == "f64") &&
        (xa_air_v_op_arg2(tjref) == vec![vec![sym("var"), nx]]) &&
        (xa_air_v_op_arg2(nth(2, fta)) == vec![vec![sym("var"), x]]) &&
        (xa_air_v_op_arg2(zjref) == vec![vec![sym("var"), z]]) &&
        al_truthy(&(xa_air_opt_l_fabs_no_nan_blks_p(blocks, 0, blocks.len(), xa_air_v_param_name(head(jps)))))) {
        vec![sym("b1"), x, jnm, None, 0]
    } else if ((tni == 2) &&
        (fni == 2) &&
        (xa_air_blk_insts(zblk).len() == 1) &&
        (xa_list_len(jps) == 2) &&
        (xa_air_v_param_type(nth(0, jps)) == "f64") &&
        (xa_air_v_param_type(nth(1, jps)) == "val") &&
        al_truthy(&({
            let tn = xa_air_opt_l_fabs_nil_dst(tins[1]);
            let fn_ = xa_air_opt_l_fabs_nil_dst(fins[1]);
            if (!tn.is_none()) {
                if (!fn_.is_none()) {
                    if (xa_air_v_op_arg2(tjref) == vec![vec![sym("var"), nx], vec![sym("var"), tn]]) {
                        if (xa_air_v_op_arg2(nth(2, fta)) == vec![vec![sym("var"), x], vec![sym("var"), fn_]]) {
                            if pairp(xa_air_v_op_arg2(zjref)) {
                                if (head(xa_air_v_op_arg2(zjref)) == vec![sym("var"), z]) {
                                    xa_air_opt_l_fabs_zbox_ok_p(zblk, xa_air_v_op_arg2(zjref))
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
        })) &&
        al_truthy(&(xa_air_opt_l_fabs_no_nan_blks_p(blocks, 0, blocks.len(), xa_air_v_param_name(nth(0, jps))))) &&
        al_truthy(&(xa_air_opt_l_fabs_shadow_nil_p(vec![cons(xa_air_v_param_name(nth(0, jps)), xa_air_v_param_name(nth(1, jps)))], HashMap::new(), blocks, blkidx, pred_cnt, 64)))) {
        vec![sym("b2"), x, jnm, None, 0]
    } else {
        None
    }
}

/// Emits branchless sign-bit clear (`l.bitcast i64`, `l.and 0x7fffffffffffffff`, `l.bitcast f64`) on block `blk`.
// local
fn xa_air_opt_l_fabs_rewrite(blk: Val, m: Val, valtbl: Val, taken: Val) -> Val {
    let kind = nth(0, m);
    let x = nth(1, m);
    let jnm = nth(2, m);
    let vi = xa_air_opt_licm_fresh("fa_i", "_", 0, valtbl, taken);
    let t1 = map_put(taken, vi, true);
    let va = xa_air_opt_licm_fresh("fa_a", "_", 0, valtbl, t1);
    let t2 = map_put(t1, va, true);
    let vr = xa_air_opt_licm_fresh("fa_r", "_", 0, valtbl, t2);
    let t3 = map_put(t2, vr, true);
    let vn = (if al_eq(kind, sym("b2")) { xa_air_opt_licm_fresh("fa_n", "_", 0, valtbl, t3) } else { None });
    let t4 = (if vn.is_none() { t3 } else { map_put(t3, vn, true) });
    let i1 = xa_air_mk_inst(
        vec![vec![vi, "i64"]],
        "l.bitcast",
        vec![vec![sym("imm-type"), "i64"], vec![sym("var"), x]],
        None,
        None,
        None
    );
    let i2 = xa_air_mk_inst(
        vec![vec![va, "i64"]],
        "l.and",
        vec![vec![sym("var"), vi], vec![sym("imm-i"), 9223372036854775807]],
        None,
        None,
        None
    );
    let i3 = xa_air_mk_inst(
        vec![vec![vr, "f64"]],
        "l.bitcast",
        vec![vec![sym("imm-type"), "f64"], vec![sym("var"), va]],
        None,
        None,
        None
    );
    let added = if vn.is_none() {
        vec![i1, i2, i3]
    } else {
        vec![
            i1,
            i2,
            i3,
            xa_air_mk_inst(vec![vec![vn, "val"]], "h.const", vec![vec![sym("imm-nil")]], None, None, None)
        ]
    };
    let jargs = (if al_eq(kind, sym("a")) { xa_air_opt_l_fabs_set_nth(nth(3, m), nth(4, m), vec![sym("var"), vr], 0, None) } else { (if al_eq(kind, sym("b1")) { vec![vec![sym("var"), vr]] } else { vec![vec![sym("var"), vr], vec![sym("var"), vn]] }) });
    let insts = xa_air_blk_insts(blk);
    let nblk = xa_air_mk_blk(
        xa_air_blk_id(blk),
        xa_air_blk_name(blk),
        xa_air_blk_params(blk),
        xa_air_opt_licm_vec_append(insts, 0, insts.len(), added, None),
        xa_air_mk_term("jump", vec![vec![sym("blk-ref"), jnm, jargs]], None, None),
        xa_air_blk_attrs(blk)
    );
    cons(nblk, t4)
}

/// Scans blocks `b..nb-1` rewriting every verified branchless `f64-abs` diamond.
// local
fn xa_air_opt_l_fabs_scan(blocks: Vec<Val>, b: i64, nb: i64, blkidx: Val, valtbl: Val, pred_cnt: Val, taken: Val, acc: Val, chg: Val) -> Val {
    if (b >= nb) {
        cons((if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { blocks }), chg)
    } else {
        let blk = al_vec_ref(blocks, b);
        let m = xa_air_opt_l_fabs_match(blk, blocks, blkidx, valtbl, pred_cnt);
        if m.is_none() {
            xa_air_opt_l_fabs_scan(blocks, al_wrap((b + 1)), nb, blkidx, valtbl, pred_cnt, taken, cons(blk, acc), chg)
        } else {
            let rw = xa_air_opt_l_fabs_rewrite(blk, m, valtbl, taken);
            xa_air_opt_l_fabs_scan(blocks, al_wrap((b + 1)), nb, blkidx, valtbl, pred_cnt, tail(rw), cons(head(rw), acc), true)
        }
    }
}

/// Counts incoming CFG edges per block id across.
// local
// !unique: pm: !map, -> !map
fn xa_air_opt_l_fabs_count_preds(blocks: Vec<Val>, b: i64, nb: i64, blkidx: Val, pm: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if (b >= nb) {
        pm
    } else {
        let tm = xa_air_blk_term(al_vec_ref(blocks, b));
        xa_air_opt_l_fabs_count_preds(blocks, al_wrap((b + 1)), nb, blkidx, (if tm.is_none() { pm } else { xa_air_opt_l_dp_count_ops(xa_air_term_args(tm), blkidx, pm) }))
    }
}

/// `-O2` branchless `f64-abs` lowering.
pub fn xa_air_opt_l_fabs_fn(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    if ((nb < 3) ||
        (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) ||
        al_truthy(&(xa_air_opt_has_handler_p(blocks, 0, nb))) ||
        al_truthy(&(xa_air_opt_rpo_has_hcase_p(xa_air_opt_licm_iota(0, nb, None), blocks))) ||
        (!(al_truthy(&(xa_air_opt_l_fabs_has_fcmp_p(blocks, 0, nb)))))) {
        fn_
    } else {
        let blkidx = xa_air_fn_blkidx(fn_);
        let valtbl = xa_air_fn_valtbl(fn_);
        let pc = xa_air_opt_l_fabs_count_preds(blocks, 0, nb, blkidx, HashMap::new());
        let r = xa_air_opt_l_fabs_scan(blocks, 0, nb, blkidx, valtbl, pc, HashMap::new(), None, None);
        if (!al_truthy(&(tail(r)))) {
            fn_
        } else {
            xa_air_opt_dce_fn(xa_air_opt_prune_unreachable(xa_air_opt_rebuild_fn(fn_, head(r))))
        }
    }
}

/// Matches a 2-instruction upper-bound check block.
// local
fn xa_air_opt_l_ubnd_match_b2(blk: Val) -> Val {
    let insts = xa_air_blk_insts(blk);
    let tm = xa_air_blk_term(blk);
    if (!(xa_air_blk_params(blk).is_none() &&
        (insts.len() == 2) &&
        (!tm.is_none()) &&
        (xa_air_opt_licm_opstr(xa_air_term_op(tm)) == "br"))) {
        None
    } else {
        let i0 = insts[0];
        let i1 = insts[1];
        let ik = xa_air_sroa_dst1(i0);
        let c2 = xa_air_sroa_dst1(i1);
        let a0 = xa_air_inst_args(i0);
        let a1 = xa_air_inst_args(i1);
        let ta = xa_air_term_args(tm);
        if (!((!ik.is_none()) &&
            (!c2.is_none()) &&
            xa_air_inst_attrs(i0).is_none() &&
            xa_air_inst_attrs(i1).is_none() &&
            (xa_air_opt_licm_opstr(xa_air_inst_op(i0)) == "l.add") &&
            (xa_air_opt_licm_opstr(xa_air_inst_op(i1)) == "l.ult") &&
            (xa_list_len(a0) == 2) &&
            (xa_list_len(a1) == 2) &&
            (xa_list_len(ta) == 3) &&
            (nth(0, ta) == vec![sym("var"), c2]) &&
            al_eq(xa_air_v_op_tag(nth(1, ta)), sym("blk-ref")) &&
            al_eq(xa_air_v_op_tag(nth(2, ta)), sym("blk-ref")) &&
            (nth(0, a1) == vec![sym("var"), ik]) &&
            al_eq(xa_air_v_op_tag(nth(1, a1)), sym("var")))) {
            None
        } else {
            let p0 = nth(0, a0);
            let p1 = nth(1, a0);
            let ivk = (if (al_eq(xa_air_v_op_tag(p0), sym("var")) && al_eq(xa_air_v_op_tag(p1), sym("imm-i"))) { cons(xa_air_v_op_arg1(p0), xa_air_v_op_arg1(p1)) } else { (if (al_eq(xa_air_v_op_tag(p0), sym("imm-i")) && al_eq(xa_air_v_op_tag(p1), sym("var"))) { cons(xa_air_v_op_arg1(p1), xa_air_v_op_arg1(p0)) } else { None }) });
            if ((!ivk.is_none()) &&
                numberp(tail(ivk)) &&
                (!f64p(tail(ivk))) &&
                al_truthy(&(xa_air_l_fixnum_fits(tail(ivk)))) &&
                (tail(ivk) >= 1) &&
                (tail(ivk) <= 64)) {
                vec![head(ivk), tail(ivk), xa_air_v_op_arg1(nth(1, a1)), ik, c2, nth(1, ta), nth(2, ta)]
            } else {
                None
            }
        }
    }
}

/// Fast scan: true when any block.
// local
fn xa_air_opt_l_ubnd_has_cand_p(blocks: Vec<Val>, b: i64, nb: i64) -> Val {
    if (b >= nb) {
        None
    } else if (!((xa_air_opt_l_ubnd_match_b2(al_vec_ref(blocks, b))).is_none())) {
        true
    } else {
        xa_air_opt_l_ubnd_has_cand_p(blocks, al_wrap((b + 1)), nb)
    }
}

/// Runs the KB abstract walk on `fn` and returns its `av-m` map (`var -> (src s m lo hi)`).
// local
fn xa_air_opt_l_run_kb_av(blocks: Val, blkidx: Val, valtbl: Val) -> Val {
    let rr = xa_air_opt_blks_rpo_opt(blocks, blkidx, None);
    let rpo = head(rr);
    let rn = tail(rr);
    let back_m = xa_air_opt_kb_back(rpo, blocks, rn, blkidx, HashMap::new());
    let wr = xa_air_opt_kb_walk(
        rpo,
        blocks,
        blkidx,
        rn,
        valtbl,
        HashMap::new(),
        HashMap::new(),
        HashMap::new(),
        HashMap::new(),
        HashMap::new(),
        back_m,
        HashMap::new(),
        None
    );
    head(wr)
}

/// Returns a proven non-negative upper bound `<= max-hi` from KB abstract value `(src s m lo hi)`, using.
// local
fn xa_air_opt_l_kb_nonneg_hi(av: Val, max_hi: Val) -> Val {
    if av.is_none() {
        None
    } else {
        let m = nth(2, av);
        let lo0 = nth(3, av);
        let hi0 = nth(4, av);
        let m_ok = (numberp(m) && ((!f64p(m)) && (m >= 0)));
        let lo_ok = (numberp(lo0) && (!f64p(lo0)));
        let hi_ok = (numberp(hi0) && (!f64p(hi0)));
        let lo = (if (al_truthy(&(lo_ok)) && (lo0 >= 0)) { lo0 } else { (if al_truthy(&(m_ok)) { 0 } else { None }) });
        let hi = (if (al_truthy(&(hi_ok)) && al_truthy(&(m_ok))) { (if (hi0 < m) { hi0 } else { m }) } else { (if al_truthy(&(hi_ok)) { hi0 } else { (if al_truthy(&(m_ok)) { m } else { None }) }) });
        if ((!lo.is_none()) && (!hi.is_none()) && (lo >= 0) && (hi >= lo) && (hi <= max_hi)) {
            hi
        } else {
            None
        }
    }
}

/// Scans blocks `b..nb-1` fusing redundant `br (l.ult idx slen) B2 Trap` + `B2: br (l.ult (idx+K) slen) B_load Trap`.
// local
fn xa_air_opt_l_ubnd_scan(blocks: Vec<Val>, b: i64, nb: i64, blkidx: Val, valtbl: Val, pred_cnt: Val, av_m: Val, acc: Val, chg: Val) -> Val {
    if (b >= nb) {
        cons((if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { blocks }), chg)
    } else {
        let blk = al_vec_ref(blocks, b);
        let tm = xa_air_blk_term(blk);
        let ta = if ((!tm.is_none()) && (xa_air_opt_licm_opstr(xa_air_term_op(tm)) == "br")) {
            xa_air_term_args(tm)
        } else {
            None
        };
        let b2id = if ((xa_list_len(ta) == 3) &&
                al_eq(xa_air_v_op_tag(nth(0, ta)), sym("var")) &&
                al_eq(xa_air_v_op_tag(nth(1, ta)), sym("blk-ref")) &&
                (xa_air_v_op_arg2(nth(1, ta))).is_none() &&
                al_eq(xa_air_v_op_tag(nth(2, ta)), sym("blk-ref"))) {
            blkidx.get(xa_air_v_op_arg1(nth(1, ta)))
        } else {
            None
        };
        let b2 = if ((!b2id.is_none()) && (!(b2id == b)) && (pred_cnt.get(b2id) == 1)) {
            al_vec_ref(blocks, b2id)
        } else {
            None
        };
        let m2 = (if b2.is_none() { None } else { xa_air_opt_l_ubnd_match_b2(b2) });
        let insts = xa_air_blk_insts(blk);
        let c1i = if m2.is_none() {
            None
        } else {
            xa_air_opt_l_fmm_def_inst(xa_air_v_op_arg1(nth(0, ta)), blocks, valtbl)
        };
        let ok = (
            (!m2.is_none()) &&
            (
                (!c1i.is_none()) &&
                (
                    xa_air_inst_attrs(c1i).is_none() &&
                    (
                        (xa_air_opt_licm_opstr(xa_air_inst_op(c1i)) == "l.ult") &&
                        (
                            (xa_air_inst_args(c1i) == vec![vec![sym("var"), nth(0, m2)], vec![sym("var"), nth(2, m2)]]) &&
                            (
                                (nth(6, m2) == nth(2, ta)) &&
                                (
                                    (!((xa_air_opt_l_kb_nonneg_hi(av_m.get(nth(0, m2)), 4611686018427387903)).is_none())) &&
                                    (!(al_truthy(&(xa_air_opt_l_ubnd_used_outside_p(blocks, 0, nb, b2id, nth(3, m2), nth(4, m2))))))
                                )
                            )
                        )
                    )
                )
            )
        );
        if (!al_truthy(&(ok))) {
            xa_air_opt_l_ubnd_scan(blocks, al_wrap((b + 1)), nb, blkidx, valtbl, pred_cnt, av_m, cons(blk, acc), chg)
        } else {
            let b2i = xa_air_blk_insts(b2);
            let nblk = xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                xa_air_opt_licm_vec_append(insts, 0, insts.len(), vec![b2i[0], b2i[1]], None),
                xa_air_blk_term(b2),
                xa_air_blk_attrs(blk)
            );
            xa_air_opt_l_ubnd_scan(blocks, al_wrap((b + 1)), nb, blkidx, valtbl, pred_cnt, av_m, cons(nblk, acc), true)
        }
    }
}

/// True when either `v1` or `v2` (defined in block `skip-b`) is referenced in any other block.
// local
fn xa_air_opt_l_ubnd_used_outside_p(blocks: Vec<Val>, b: i64, nb: i64, skip_b: i64, v1: Val, v2: Val) -> Val {
    if (b >= nb) {
        None
    } else if (b == skip_b) {
        xa_air_opt_l_ubnd_used_outside_p(blocks, al_wrap((b + 1)), nb, skip_b, v1, v2)
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let ni = insts.len();
        let tm = xa_air_blk_term(blk);
        let tvs = (if tm.is_none() { None } else { xa_air_opt_licm_term_vars(xa_air_term_args(tm), None) });
        if (al_truthy(&(xa_air_opt_l_fabs_insts_has_p(insts, 0, ni, v1))) ||
            al_truthy(&(xa_air_opt_l_fabs_insts_has_p(insts, 0, ni, v2))) ||
            al_truthy(&(xa_air_opt_licm_str_in_p(v1, tvs))) ||
            al_truthy(&(xa_air_opt_licm_str_in_p(v2, tvs)))) {
            true
        } else {
            xa_air_opt_l_ubnd_used_outside_p(blocks, al_wrap((b + 1)), nb, skip_b, v1, v2)
        }
    }
}

/// `-O2` KnownBits double-bounds-check fusion.
pub fn xa_air_opt_l_ubnd_fuse_fn(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    if ((nb < 3) ||
        (nb > 1500) ||
        (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) ||
        al_truthy(&(xa_air_opt_has_handler_p(blocks, 0, nb))) ||
        al_truthy(&(xa_air_opt_rpo_has_hcase_p(xa_air_opt_licm_iota(0, nb, None), blocks))) ||
        (!(al_truthy(&(xa_air_opt_l_ubnd_has_cand_p(blocks, 0, nb)))))) {
        fn_
    } else {
        let blkidx = xa_air_fn_blkidx(fn_);
        let valtbl = xa_air_fn_valtbl(fn_);
        let av_m = xa_air_opt_l_run_kb_av(blocks, blkidx, valtbl);
        let pc = xa_air_opt_l_fabs_count_preds(blocks, 0, nb, blkidx, HashMap::new());
        let r = xa_air_opt_l_ubnd_scan(blocks, 0, nb, blkidx, valtbl, pc, av_m, None, None);
        if (!al_truthy(&(tail(r)))) {
            fn_
        } else {
            xa_air_opt_dce_fn(xa_air_opt_prune_unreachable(xa_air_opt_rebuild_fn(fn_, head(r))))
        }
    }
}

/// True when variable `v` is loop-invariant for header `h`.
// local
fn xa_air_opt_l_lut_inv_var_p(v: Val, h: i64, body: Val, largs: Val, fx: Val) -> Val {
    let db = xa_air_opt_loop_dblk(v, fx);
    if db.is_none() {
        None
    } else if (!body.contains_key(db)) {
        true
    } else if (db == h) {
        let pi = xa_air_opt_bw_pidx(xa_air_blk_params(al_vec_ref(fx[0], h)), v, 0);
        if (!pi.is_none()) {
            (if pairp(largs) { xa_air_opt_licm_all_pass_p(largs, pi, v) } else { None })
        } else {
            None
        }
    } else {
        None
    }
}

/// Matches `len-op` as a direct `l.load` of an immutable string (`'str6`) or packed-vector (`'pvec3`) length word.
// local
fn xa_air_opt_l_lut_load_spec(len_op: Val, h: i64, body: Val, largs: Val, fx: Val) -> Val {
    if (!(al_eq(xa_air_v_op_tag(len_op), sym("var")))) {
        None
    } else {
        let valtbl = fx[2];
        let ins = xa_air_opt_loop_def(xa_air_v_op_arg1(len_op), fx);
        let op = (if ins.is_none() { "" } else { xa_air_opt_licm_opstr(xa_air_inst_op(ins)) });
        let as_ = (if ins.is_none() { None } else { xa_air_inst_args(ins) });
        if ((op == "l.load") &&
            (xa_list_len(as_) == 3) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
            ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "i64") &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i"))) {
            let v = xa_air_v_op_arg1(nth(1, as_));
            let off = xa_air_v_op_arg1(nth(2, as_));
            let fs = xa_air_v_val_facts(v, valtbl);
            if (!(al_truthy(&(xa_air_opt_l_lut_inv_var_p(v, h, body, largs, fx))))) {
                None
            } else if ((off == 6) && al_truthy(&(xa_air_opt_licm_str_kind_p(fs)))) {
                cons(v, sym("str6"))
            } else if ((off == 3) && al_truthy(&(xa_air_opt_licm_pvec_kind_p(fs)))) {
                cons(v, sym("pvec3"))
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Matches `len-op` as an immutable length word of a loop-invariant string (`'str6`), packed vec (`'pvec3`).
// local
fn xa_air_opt_l_lut_len_spec(len_op: Val, h: i64, body: Val, largs: Val, fx: Val) -> Val {
    let direct = xa_air_opt_l_lut_load_spec(len_op, h, body, largs, fx);
    if (!direct.is_none()) {
        direct
    } else if (!(al_eq(xa_air_v_op_tag(len_op), sym("var")))) {
        None
    } else {
        let ins = xa_air_opt_loop_def(xa_air_v_op_arg1(len_op), fx);
        let op = (if ins.is_none() { "" } else { xa_air_opt_licm_opstr(xa_air_inst_op(ins)) });
        let as_ = (if ins.is_none() { None } else { xa_air_inst_args(ins) });
        if ((op == "l.shl") && (xa_list_len(as_) == 2) && (nth(1, as_) == vec![sym("imm-i"), 3])) {
            let sub = xa_air_opt_l_lut_load_spec(nth(0, as_), h, body, largs, fx);
            if ((!sub.is_none()) && al_eq(tail(sub), sym("pvec3"))) {
                cons(head(sub), sym("pvec3s"))
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Computes KnownBits upper bound `hi >= 0` for index operand `idx-op` (including `(l.add X K)` over KB-bounded `X`).
// local
fn xa_air_opt_l_lut_idx_hi(idx_op: Val, av_m: Val, fx: Val, max_hi: i64) -> Val {
    if (!(al_eq(xa_air_v_op_tag(idx_op), sym("var")))) {
        None
    } else {
        let vn = xa_air_v_op_arg1(idx_op);
        let h0 = xa_air_opt_l_kb_nonneg_hi(av_m.get(vn), max_hi);
        if (!h0.is_none()) {
            h0
        } else {
            let ins = xa_air_opt_loop_def(vn, fx);
            let op = (if ins.is_none() { "" } else { xa_air_opt_licm_opstr(xa_air_inst_op(ins)) });
            let as_ = (if ins.is_none() { None } else { xa_air_inst_args(ins) });
            if ((op == "l.add") && (xa_list_len(as_) == 2)) {
                let p0 = nth(0, as_);
                let p1 = nth(1, as_);
                let vk = (if (al_eq(xa_air_v_op_tag(p0), sym("var")) && al_eq(xa_air_v_op_tag(p1), sym("imm-i"))) { cons(xa_air_v_op_arg1(p0), xa_air_v_op_arg1(p1)) } else { (if (al_eq(xa_air_v_op_tag(p0), sym("imm-i")) && al_eq(xa_air_v_op_tag(p1), sym("var"))) { cons(xa_air_v_op_arg1(p1), xa_air_v_op_arg1(p0)) } else { None }) });
                let hx = if ((!vk.is_none()) &&
                        numberp(tail(vk)) &&
                        (!f64p(tail(vk))) &&
                        al_truthy(&(xa_air_l_fixnum_fits(tail(vk)))) &&
                        (tail(vk) >= 0) &&
                        (tail(vk) <= 65536)) {
                    xa_air_opt_l_kb_nonneg_hi(av_m.get(head(vk)), max_hi)
                } else {
                    None
                };
                if ((!hx.is_none()) && ((hx + tail(vk)) <= max_hi)) {
                    (hx + tail(vk))
                } else {
                    None
                }
            } else {
                None
            }
        }
    }
}

/// Collects KnownBits-bounded LUT bounds-check blocks in `bids` grouped by `container|form -> (v form umax bids)`.
// local
fn xa_air_opt_l_lut_collect(bids: Val, h: i64, body: Val, largs: Val, fx: Val, av_m: Val, grp: Val) -> Val {
    if bids.is_none() {
        grp
    } else {
        let b = head(bids);
        let blk = al_vec_ref(fx[0], b);
        let tm = xa_air_blk_term(blk);
        let ta = if ((!tm.is_none()) && (xa_air_opt_licm_opstr(xa_air_term_op(tm)) == "br")) {
            xa_air_term_args(tm)
        } else {
            None
        };
        let ci = if ((xa_list_len(ta) == 3) &&
                al_eq(xa_air_v_op_tag(nth(0, ta)), sym("var")) &&
                al_eq(xa_air_v_op_tag(nth(1, ta)), sym("blk-ref")) &&
                al_eq(xa_air_v_op_tag(nth(2, ta)), sym("blk-ref")) &&
                (!(xa_air_v_op_arg1(nth(1, ta)) == xa_air_v_op_arg1(nth(2, ta))))) {
            xa_air_opt_loop_def(xa_air_v_op_arg1(nth(0, ta)), fx)
        } else {
            None
        };
        let cas = if ((!ci.is_none()) &&
                xa_air_inst_attrs(ci).is_none() &&
                (xa_air_opt_licm_opstr(xa_air_inst_op(ci)) == "l.ult")) {
            xa_air_inst_args(ci)
        } else {
            None
        };
        let ls = if (xa_list_len(cas) == 2) {
            xa_air_opt_l_lut_len_spec(nth(1, cas), h, body, largs, fx)
        } else {
            None
        };
        let hi = if ls.is_none() {
            None
        } else {
            xa_air_opt_l_lut_idx_hi(nth(0, cas), av_m, fx, (if al_eq(tail(ls), sym("pvec3s")) { 8388608 } else { 1048576 }))
        };
        if hi.is_none() {
            xa_air_opt_l_lut_collect(tail(bids), h, body, largs, fx, av_m, grp)
        } else {
            let gk = concat(head(ls), "|", tail(ls).to_string());
            let old = grp.get(gk);
            let ne = if old.is_none() {
                vec![head(ls), tail(ls), hi, vec![b]]
            } else {
                vec![head(ls), tail(ls), (if (hi > nth(2, old)) { hi } else { nth(2, old) }), cons(b, nth(3, old))]
            };
            xa_air_opt_l_lut_collect(tail(bids), h, body, largs, fx, av_m, map_put(grp, gk, ne))
        }
    }
}

/// Versions one natural loop header `h` for KnownBits-bounded LUT bounds checks, returning `new-fn` or nil.
// local
fn xa_air_opt_l_lut_try_hdr(h: Val, fn_: Val, fx: Val, av_m: Val) -> Val {
    let blocks = fx[0];
    let preds_m = fx[3];
    let latches = fx[6].get(h);
    let body = xa_air_opt_licm_body_wl(latches, map_put(HashMap::new(), h, true), preds_m, fx[7]);
    let bids = xa_air_opt_licm_body_order(fx[4], body, None);
    let outs = xa_air_opt_licm_outside_preds(preds_m.get(h), body, None);
    let hname = xa_air_blk_name(al_vec_ref(blocks, h));
    let pre = (if (pairp(outs) && tail(outs).is_none()) { head(outs) } else { None });
    if (pre.is_none() || (xa_list_len(bids) > 160) || (string_find(hname, "_lut", 0) >= 0)) {
        None
    } else {
        let lp = vec![h, body, bids, head(latches), pre, hname, None, None];
        let rg = xa_air_opt_loop_region(lp, fx);
        let defs = xa_air_opt_loop_defs(tail(rg), blocks, HashMap::new());
        let out_us = map_keys(xa_air_opt_loop_out_uses(blocks, 0, blocks.len(), head(rg), defs, HashMap::new()));
        if (!out_us.is_none()) {
            None
        } else {
            let largs = xa_air_opt_licm_edge_args(latches, blocks, hname, None);
            let grp = xa_air_opt_l_lut_collect(bids, h, body, largs, fx, av_m, HashMap::new());
            let gs = xa_air_opt_l_lut_pick_groups(map_keys(grp), grp, None, 0, 0);
            if gs.is_none() {
                None
            } else {
                let ck_bids = xa_air_opt_l_lut_all_bids(gs, None);
                let dk = xa_air_opt_loop_disp(lp, fx, HashMap::new());
                let am = dk[2];
                let ms0 = xa_air_opt_loop_ms(dk[3]);
                let ok = xa_air_opt_l_lut_emit_conds(gs, am, ms0, None, fx);
                let cl = xa_air_opt_loop_clone(
                    xa_air_opt_loop_cur_blks(tail(rg), HashMap::new(), blocks, None),
                    fx,
                    "_lut",
                    tail(ok)[1]
                );
                let bmap = cl[1];
                let cblks = xa_air_opt_loop_force(cl[0], ck_bids, blocks, bmap, 1);
                let fh = bmap.get(hname);
                let dps = xa_air_opt_loop_param_vars(dk[1], None);
                let dterm = xa_air_mk_term(
                    "br",
                    vec![head(ok), vec![sym("blk-ref"), fh, dps], vec![sym("blk-ref"), hname, dps]],
                    None,
                    None
                );
                let dblk = xa_air_opt_loop_disp_blk(dk, tail(ok), dterm);
                let nfn = xa_air_opt_loop_assemble(fn_, fx, lp, HashMap::new(), cons(dblk, cblks), dk[0]);
                if al_truthy(&(xa_air_opt_loop_fn_ok_p(nfn))) {
                    nfn
                } else {
                    None
                }
            }
        }
    }
}

/// Walks loop headers trying LUT versioning; canonicalizes an entry header (block 0) on demand.
// local
fn xa_air_opt_l_lut_loop_hdrs(hdrs: Val, fn_: Val, fx: Val, av_m: Val) -> Val {
    if hdrs.is_none() {
        None
    } else {
        let h = head(hdrs);
        if (h == 0) {
            let fn1 = xa_air_opt_loop_canon_entry(fn_, fx);
            let fx1 = xa_air_opt_loop_fcx(fn1);
            if fx1.is_none() {
                None
            } else {
                let av1 = xa_air_opt_l_run_kb_av(fx1[0], fx1[1], fx1[2]);
                let r = xa_air_opt_l_lut_try_hdr(1, fn1, fx1, av1);
                if (!r.is_none()) {
                    r
                } else {
                    xa_air_opt_l_lut_loop_hdrs(tail(hdrs), fn_, fx, av_m)
                }
            }
        } else {
            let r = xa_air_opt_l_lut_try_hdr(h, fn_, fx, av_m);
            if (!r.is_none()) {
                r
            } else {
                xa_air_opt_l_lut_loop_hdrs(tail(hdrs), fn_, fx, av_m)
            }
        }
    }
}

/// `-O2` KnownBits-bounded LUT loop versioning.
pub fn xa_air_opt_l_lut_bce_fn(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    let blkidx = xa_air_fn_blkidx(fn_);
    if ((nb < 3) ||
        (nb > 250) ||
        blkidx.is_none() ||
        (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) ||
        (!(al_truthy(&(xa_air_opt_licm_has_retreat_p(blocks, 0, nb, blkidx))))) ||
        al_truthy(&(xa_air_opt_has_handler_p(blocks, 0, nb))) ||
        al_truthy(&(xa_air_opt_rpo_has_hcase_p(xa_air_opt_licm_iota(0, nb, None), blocks))) ||
        (!(al_truthy(&(xa_air_opt_bw_has_checks_p(blocks, 0, 3)))))) {
        fn_
    } else {
        let fx = xa_air_opt_loop_fcx(fn_);
        if fx.is_none() {
            fn_
        } else {
            let av_m = xa_air_opt_l_run_kb_av(fx[0], fx[1], fx[2]);
            let hdrs = xa_air_opt_licm_headers(fx[4], fx[6], None);
            let r = xa_air_opt_l_lut_loop_hdrs(hdrs, fn_, fx, av_m);
            if r.is_none() {
                fn_
            } else {
                xa_air_opt_l_fn_core(r)
            }
        }
    }
}

/// Pre-loop `-O2` AIR-L passes (branchless `f64-abs`, KB double-bounds-check fusion, KB LUT loop versioning).
pub fn xa_air_opt_l_o2_pre(fn_: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) {
        fn_
    } else {
        xa_air_opt_l_lut_bce_fn(xa_air_opt_l_ubnd_fuse_fn(xa_air_opt_l_fabs_fn(fn_)))
    }
}

/// Post-loop `-O2` AIR-L passes (shift-through-bitwise factoring, 2-result `*.ovf` CSE, `l.loadx`/`l.storex` disp fold).
pub fn xa_air_opt_l_o2_post(fn_: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) {
        fn_
    } else {
        xa_air_opt_l_demanded_mask_fn(xa_air_opt_l_idx_disp_fn(xa_air_opt_l_ovf_cse_fn(xa_air_opt_l_shl_factor_fn(xa_air_opt_l_norm_idx_fn(fn_)))))
    }
}

/// Extracts a single verified scalar/container fact ("fix" or (kind K)) from a `ret` operand, else nil.
// local
fn xa_air_opt_h_mv_op_fact(opnd: Val, valtbl: Val) -> Val {
    let tag = xa_air_v_op_tag(opnd);
    if al_eq(tag, sym("imm-i")) {
        let v = xa_air_v_op_arg1(opnd);
        if (numberp(v) && (!f64p(v)) && al_truthy(&(xa_air_l_fixnum_fits(v)))) {
            "fix"
        } else {
            None
        }
    } else if (al_eq(tag, sym("imm-sym")) || al_eq(tag, sym("imm-t"))) {
        vec!["kind", "symbol"]
    } else if al_eq(tag, sym("var")) {
        xa_air_opt_h_mv_pick_fact(xa_air_v_val_facts(xa_air_v_op_arg1(opnd), valtbl))
    } else {
        None
    }
}

/// Picks "fix" or a concrete container `(kind K)` from a verified AIR fact list, else nil.
// local
fn xa_air_opt_h_mv_pick_fact(fl: Val) -> Val {
    if fl.is_none() {
        None
    } else if (head(fl) == "fix") {
        "fix"
    } else if (pairp(head(fl)) &&
        (head(head(fl)) == "kind") &&
        pairp(tail(head(fl))) &&
        al_truthy(&(xa_air_opt_licm_str_in_p(
            nth(1, head(fl)),
            vec![
                "string",
                "map",
                "vec",
                "f64-vec",
                "i64-vec",
                "i32-vec",
                "f32-vec",
                "u8-vec",
                "strbuf",
                "pair",
                "symbol"
            ]
        )))) {
        head(fl)
    } else {
        xa_air_opt_h_mv_pick_fact(tail(fl))
    }
}

/// Lattice meet of two slot facts ('top = seed, nil = unknown, else exact fact match).
// local
fn xa_air_opt_h_mv_meet1(a: Val, b: Val) -> Val {
    if al_eq(a, sym("top")) {
        b
    } else if al_eq(b, sym("top")) {
        a
    } else if (a.is_none() || b.is_none()) {
        None
    } else if (a == b) {
        a
    } else {
        None
    }
}

/// Elementwise meet of two equal-length slot fact lists.
// local
fn xa_air_opt_h_mv_meet(xs: Val, ys: Val, acc: Val) -> Val {
    if (xs.is_none() || ys.is_none()) {
        reverse(acc)
    } else {
        xa_air_opt_h_mv_meet(tail(xs), tail(ys), cons(xa_air_opt_h_mv_meet1(head(xs), head(ys)), acc))
    }
}

/// Extracts per-slot facts for a `ret` operand list of length `nrets`.
// local
fn xa_air_opt_h_mv_ret_args(args: Val, valtbl: Val, i: i64, nrets: i64, acc: Val) -> Val {
    if (i >= nrets) {
        reverse(acc)
    } else {
        let a = (if (i < xa_list_len(args)) { nth(i, args) } else { None });
        xa_air_opt_h_mv_ret_args(args, valtbl, al_wrap((i + 1)), nrets, cons((if a.is_none() { None } else { xa_air_opt_h_mv_op_fact(a, valtbl) }), acc))
    }
}

/// Per-slot facts for one returning terminator (`ret` or direct `tailcall`/`tailcall.u`), else nil.
// local
fn xa_air_opt_h_mv_term_facts(term: Val, valtbl: Val, fm: Val, nrets: i64) -> Val {
    let op = xa_air_term_op(term).to_string();
    let args = xa_air_term_args(term);
    if (op == "ret") {
        xa_air_opt_h_mv_ret_args(args, valtbl, 0, nrets, None)
    } else if ((op == "tailcall") || (op == "tailcall.u")) {
        let cn = if (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))) {
            xa_air_v_op_arg1(head(args)).to_string()
        } else {
            None
        };
        let entry = (if cn.is_none() { None } else { fm.get(cn) });
        if ((!entry.is_none()) && (xa_list_len(entry) == nrets)) {
            entry
        } else {
            None
        }
    } else {
        None
    }
}

/// Visits blocks `b..nb-1` of one function meeting per-slot facts across returning exits (`trap` never returns).
// local
fn xa_air_opt_h_mv_visit_blks(blocks: Vec<Val>, b: i64, nb: i64, valtbl: Val, fm: Val, nrets: i64, acc: Val) -> Val {
    if (b >= nb) {
        if acc.is_none() {
            xa_air_opt_h_mkbs(nrets, None, None)
        } else {
            acc
        }
    } else {
        let term = xa_air_blk_term(al_vec_ref(blocks, b));
        let op = (if term.is_none() { None } else { xa_air_term_op(term).to_string() });
        if (op.is_none() || (op == "jump") || (op == "br") || (op == "switch") || (op == "trap")) {
            xa_air_opt_h_mv_visit_blks(blocks, al_wrap((b + 1)), nb, valtbl, fm, nrets, acc)
        } else if ((op == "ret") || (op == "tailcall") || (op == "tailcall.u")) {
            let this = xa_air_opt_h_mv_term_facts(term, valtbl, fm, nrets);
            let this2 = (if this.is_none() { xa_air_opt_h_mkbs(nrets, None, None) } else { this });
            let nacc = (if acc.is_none() { this2 } else { xa_air_opt_h_mv_meet(acc, this2, None) });
            xa_air_opt_h_mv_visit_blks(blocks, al_wrap((b + 1)), nb, valtbl, fm, nrets, nacc)
        } else {
            xa_air_opt_h_mkbs(nrets, None, None)
        }
    }
}

/// Seeds GFP map with `'top` per slot for every local multi-value function lacking `dynamic-ret`.
// local
// !unique: acc: !map, -> !map
fn xa_air_opt_h_mv_init(funcs: Val, acc: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if funcs.is_none() {
        acc
    } else {
        let fn_ = head(funcs);
        let nrets = xa_list_len(xa_air_fn_rets(fn_));
        xa_air_opt_h_mv_init(tail(funcs), if ((nrets >= 2) && (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(fn_), "dynamic-ret")))))) {
            map_put(acc, xa_air_fn_name(fn_), xa_air_opt_h_mkbs(nrets, sym("top"), None))
        } else {
            acc
        })
    }
}

/// One GFP iteration over multi-value functions `funcs`.
// local
// !unique: acc: !map
fn xa_air_opt_h_mv_iter(funcs: Val, acc: HashMap<Val, Val>, chg: Val, prev: Val) -> Val {
    if funcs.is_none() {
        cons(acc, chg)
    } else {
        let fn_ = head(funcs);
        let name = xa_air_fn_name(fn_);
        let nrets = xa_list_len(xa_air_fn_rets(fn_));
        if (!prev.contains_key(name)) {
            xa_air_opt_h_mv_iter(tail(funcs), acc, chg, prev)
        } else {
            let blks = xa_air_fn_blocks(fn_);
            let bs = xa_air_opt_h_mv_visit_blks(blks, 0, blks.len(), xa_air_fn_valtbl(fn_), prev, nrets, None);
            xa_air_opt_h_mv_iter(tail(funcs), map_put(acc, name, bs), (if al_truthy(&(chg)) { chg } else { (!(prev.get(name) == bs)) }), prev)
        }
    }
}

/// Replaces any unconverged `'top` slot with nil and reports whether any slot holds a concrete fact.
// local
fn xa_air_opt_h_mv_clean_slots(xs: Val, acc: Val, any: Val) -> Val {
    if xs.is_none() {
        if al_truthy(&(any)) {
            reverse(acc)
        } else {
            None
        }
    } else {
        let v = (if al_eq(head(xs), sym("top")) { None } else { head(xs) });
        xa_air_opt_h_mv_clean_slots(tail(xs), cons(v, acc), (if al_truthy(&(any)) { any } else { (!v.is_none()) }))
    }
}

/// Filters converged GFP map `m` to entries with at least one proven slot fact.
// local
// !unique: acc: !map, -> !map
fn xa_air_opt_h_mv_prune(ks: Val, m: Val, acc: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if ks.is_none() {
        acc
    } else {
        let cs = xa_air_opt_h_mv_clean_slots(m.get(head(ks)), None, None);
        xa_air_opt_h_mv_prune(tail(ks), m, (if cs.is_none() { acc } else { map_put(acc, head(ks), cs) }))
    }
}

/// Bounded GFP (<=8 sweeps) computing verified per-slot return facts for local multi-value functions.
// local
fn xa_air_opt_h_mv_fp(funcs: Val, prev: Val, iter: i64) -> Val {
    if (iter >= 8) {
        None
    } else {
        let r = xa_air_opt_h_mv_iter(funcs, HashMap::new(), None, prev);
        if (!al_truthy(&(tail(r)))) {
            let p = xa_air_opt_h_mv_prune(map_keys(head(r)), head(r), HashMap::new());
            if (p.len() > 0) {
                p
            } else {
                None
            }
        } else {
            xa_air_opt_h_mv_fp(funcs, head(r), al_wrap((iter + 1)))
        }
    }
}

/// Attaches `-O2` multi-value return-slot facts onto `literals` under key `'mv-fix-m` when `loop-opt` fns exist.
pub fn xa_air_opt_h_mv_attach_literals(literals: Val, funcs: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_par_any_loop_opt_p(funcs)))) {
        literals
    } else {
        let init = xa_air_opt_h_mv_init(funcs, HashMap::new());
        if (init.len() == 0) {
            literals
        } else {
            let mv_m = xa_air_opt_h_mv_fp(funcs, init, 0);
            if mv_m.is_none() {
                literals
            } else {
                map_put((if literals.is_none() { HashMap::new() } else { literals }), sym("mv-fix-m"), mv_m)
            }
        }
    }
}

/// True when `insts[i..n)` contains a direct multi-value `call` targeting a callee in `mv-m`.
// local
fn xa_air_opt_h_mv_insts_has_call_p(insts: Vec<Val>, i: i64, n: i64, mv_m: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins);
        let opstr = (if stringp(op) { op } else { op.to_string() });
        let dsts = xa_air_inst_dsts(ins);
        let args = xa_air_inst_args(ins);
        if ((opstr == "call") &&
            pairp(dsts) &&
            pairp(tail(dsts)) &&
            pairp(args) &&
            al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) &&
            (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_inst_attrs(ins), "ret-guard"))))) &&
            mv_m.contains_key(xa_air_v_op_arg1(head(args)).to_string())) {
            true
        } else {
            xa_air_opt_h_mv_insts_has_call_p(insts, al_wrap((i + 1)), n, mv_m)
        }
    }
}

/// True when any block in `blocks[b..nb)` calls a multi-value callee in `mv-m`.
// local
fn xa_air_opt_h_mv_blks_has_call_p(blocks: Vec<Val>, b: i64, nb: i64, mv_m: Val) -> Val {
    if (b >= nb) {
        None
    } else {
        let insts = xa_air_blk_insts(al_vec_ref(blocks, b));
        if al_truthy(&(xa_air_opt_h_mv_insts_has_call_p(insts, 0, insts.len(), mv_m))) {
            true
        } else {
            xa_air_opt_h_mv_blks_has_call_p(blocks, al_wrap((b + 1)), nb, mv_m)
        }
    }
}

/// Applies multi-value return-slot fact narrowing to every `loop-opt` caller in `funcs` with a call into `mv-m`.
// local
fn xa_air_opt_h_mv_stamp_loop(funcs: Val, orig: Val, mv_m: Val, acc: Val, chg: Val) -> Val {
    if funcs.is_none() {
        if al_truthy(&(chg)) {
            reverse(acc)
        } else {
            orig
        }
    } else {
        let fn_ = head(funcs);
        let blks = xa_air_fn_blocks(fn_);
        let hit = if al_truthy(&(xa_air_opt_licm_tag_p(xa_air_fn_attrs(fn_), "loop-opt"))) {
            if (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(fn_), "h-final"))))) {
                xa_air_opt_h_mv_blks_has_call_p(blks, 0, blks.len(), mv_m)
            } else {
                None
            }
        } else {
            None
        };
        if (!al_truthy(&(hit))) {
            xa_air_opt_h_mv_stamp_loop(tail(funcs), orig, mv_m, cons(fn_, acc), chg)
        } else {
            let pt = xa_air_opt_h_passthru_core(blks);
            let fr = xa_air_opt_h_facts_with_rpo_mv(head(pt), xa_air_fn_blkidx(fn_), mv_m);
            let fchg = al_or(tail(pt), || nth(1, fr));
            let nfn = (if al_truthy(&(fchg)) { xa_air_opt_rebuild_fn(fn_, nth(0, fr)) } else { fn_ });
            xa_air_opt_h_mv_stamp_loop(tail(funcs), orig, mv_m, cons(nfn, acc), (if al_truthy(&(chg)) { chg } else { fchg }))
        }
    }
}

/// Runs intra-function AIR-H fact narrowing on multi-value candidate callees in `init` so `h.fx.*` results.
// local
fn xa_air_opt_h_mv_prefact_loop(funcs: Val, orig: Val, init: Val, acc: Val, chg: Val) -> Val {
    if funcs.is_none() {
        if al_truthy(&(chg)) {
            reverse(acc)
        } else {
            orig
        }
    } else {
        let fn_ = head(funcs);
        let hit = if init.contains_key(xa_air_fn_name(fn_)) {
            if al_truthy(&(xa_air_opt_licm_tag_p(xa_air_fn_attrs(fn_), "loop-opt"))) {
                (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(fn_), "h-final")))))
            } else {
                None
            }
        } else {
            None
        };
        if (!al_truthy(&(hit))) {
            xa_air_opt_h_mv_prefact_loop(tail(funcs), orig, init, cons(fn_, acc), chg)
        } else {
            let pt = xa_air_opt_h_passthru_core(xa_air_fn_blocks(fn_));
            let fr = xa_air_opt_h_facts_with_rpo_mv(head(pt), xa_air_fn_blkidx(fn_), None);
            let fchg = al_or(tail(pt), || nth(1, fr));
            let nfn = (if al_truthy(&(fchg)) { xa_air_opt_rebuild_fn(fn_, nth(0, fr)) } else { fn_ });
            xa_air_opt_h_mv_prefact_loop(tail(funcs), orig, init, cons(nfn, acc), (if al_truthy(&(chg)) { chg } else { fchg }))
        }
    }
}

/// Module-level `-O2` multi-value return-slot fact propagation for native pipelines.
pub fn xa_air_opt_h_mv_stamp_fns(funcs: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_par_any_loop_opt_p(funcs)))) {
        funcs
    } else {
        let init = xa_air_opt_h_mv_init(funcs, HashMap::new());
        if (init.len() == 0) {
            funcs
        } else {
            let funcs1 = xa_air_opt_h_mv_prefact_loop(funcs, funcs, init, None, None);
            let mv_m = xa_air_opt_h_mv_fp(funcs1, init, 0);
            if mv_m.is_none() {
                funcs1
            } else {
                xa_air_opt_h_mv_stamp_loop(funcs1, funcs1, mv_m, None, None)
            }
        }
    }
}

/// Extracts the module multi-value return-slot fact map for `fn` when `fn` carries `loop-opt`, else nil.
pub fn xa_air_opt_h_mv_map_of(fn_: Val, literals: Val) -> Val {
    if ((!literals.is_none()) && al_truthy(&(xa_air_opt_licm_tag_p(xa_air_fn_attrs(fn_), "loop-opt")))) {
        literals.get(sym("mv-fix-m"))
    } else {
        None
    }
}

/// Seeds `fm` with verified per-slot facts for `val` destinations of a direct multi-value `call`.
pub fn xa_air_opt_h_mv_seed_loop(dsts: Val, fs: Val, fm: Val) -> Val {
    if (dsts.is_none() || fs.is_none()) {
        fm
    } else {
        let d = head(dsts);
        let f = head(fs);
        let nfm = if ((!f.is_none()) && (xa_air_v_dst_type(d) == "val")) {
            xa_air_opt_fmap_add(fm, xa_air_v_dst_name(d), f)
        } else {
            fm
        };
        xa_air_opt_h_mv_seed_loop(tail(dsts), tail(fs), nfm)
    }
}

/// Enriches `fm` with verified return-slot facts when `opstr` is a direct multi-value `call` in `mv-m`.
pub fn xa_air_opt_h_mv_seed_fm(opstr: Val, dsts: Val, args: Val, attrs: Val, mv_m: Val, fm: Val) -> Val {
    if ((!mv_m.is_none()) &&
        (opstr == "call") &&
        pairp(dsts) &&
        pairp(tail(dsts)) &&
        pairp(args) &&
        al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) &&
        (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "ret-guard")))))) {
        let fs = mv_m.get(xa_air_v_op_arg1(head(args)).to_string());
        if (pairp(fs) && (xa_list_len(fs) == xa_list_len(dsts))) {
            xa_air_opt_h_mv_seed_loop(dsts, fs, fm)
        } else {
            fm
        }
    } else {
        fm
    }
}

/// Rewrite `(l.sar (l.add x (i 8*k)) (i 3))` -> `(l.add idx0 (i k))` inside one block when `x` is proven.
// local
fn xa_word_l_fold_sar_insts(insts: Vec<Val>, i: i64, n: i64, xnm: Val, max_c: i64, idx0: Val, add_m: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        vec![(if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { insts }), idx0, add_m, chg]
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let dsts = xa_air_inst_dsts(ins);
        let args = xa_air_inst_args(ins);
        let dn = if (pairp(dsts) && tail(dsts).is_none() && (xa_air_v_dst_type(head(dsts)).to_string() == "i64")) {
            xa_air_v_dst_name(head(dsts))
        } else {
            None
        };
        if ((!dn.is_none()) &&
            (op == "l.sar") &&
            (xa_list_len(args) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, args)), sym("var")) &&
            (nth(1, args) == vec![sym("imm-i"), 3])) {
            let sn = xa_air_v_op_arg1(nth(0, args));
            if (sn == xnm) {
                xa_word_l_fold_sar_insts(insts, al_wrap((i + 1)), n, xnm, max_c, (if idx0.is_none() { dn } else { idx0 }), add_m, cons(ins, acc), chg)
            } else if ((!idx0.is_none()) && add_m.contains_key(sn)) {
                let nins = xa_air_mk_inst(
                    dsts,
                    "l.add",
                    vec![vec![sym("var"), idx0], vec![sym("imm-i"), al_div(add_m.get(sn), 8)]],
                    xa_air_inst_facts(ins),
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins)
                );
                xa_word_l_fold_sar_insts(insts, al_wrap((i + 1)), n, xnm, max_c, idx0, add_m, cons(nins, acc), true)
            } else {
                xa_word_l_fold_sar_insts(insts, al_wrap((i + 1)), n, xnm, max_c, idx0, add_m, cons(ins, acc), chg)
            }
        } else if ((!dn.is_none()) &&
            (op == "l.add") &&
            (xa_list_len(args) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, args)), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, args)) == xnm) &&
            al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i"))) {
            let c = xa_air_v_op_arg1(nth(1, args));
            if (numberp(c) && (!f64p(c)) && (c > 0) && (c <= max_c) && (al_mod(c, 8) == 0)) {
                xa_word_l_fold_sar_insts(insts, al_wrap((i + 1)), n, xnm, max_c, idx0, map_put(add_m, dn, c), cons(ins, acc), chg)
            } else {
                xa_word_l_fold_sar_insts(insts, al_wrap((i + 1)), n, xnm, max_c, idx0, add_m, cons(ins, acc), chg)
            }
        } else {
            xa_word_l_fold_sar_insts(insts, al_wrap((i + 1)), n, xnm, max_c, idx0, add_m, cons(ins, acc), chg)
        }
    }
}

/// Unroll factor of a canonical call/store/trap-free loop.
pub fn xa_word_loop_unroll_factor(bids: Val, blocks: Val, n: i64, sum_2: Val, lp: Val, fx: Val) -> Val {
    let nb = xa_list_len(bids);
    if ((nb > 4) ||
        al_truthy(&(nth(0, sum_2))) ||
        al_truthy(&(nth(1, sum_2))) ||
        al_truthy(&(nth(2, sum_2)))) {
        0
    } else if (!(al_truthy(&(xa_air_opt_loop_no_cold_p(bids, blocks))))) {
        0
    } else if (!(al_truthy(&(xa_air_opt_loop_closed_p(bids, lp[0], lp[1], blocks, fx[1]))))) {
        0
    } else if ((n <= 10) || ((nb <= 2) && (n <= 12))) {
        4
    } else if ((n <= 16) || ((nb <= 2) && (n <= 36))) {
        2
    } else {
        0
    }
}

/// Walk single-predecessor unrolled chain starting at `b`, folding `(l.sar (l.add x 8*m) 3)` for `0 < 8*m <= max-c`.
// local
fn xa_word_l_unroll_sar_chain(b: Val, blocks: Val, blkidx: Val, in_cnt: Val, xnm: Val, max_c: i64, idx0: Val, add_m: Val, bm: Val, chg: Val) -> Val {
    let blk = al_vec_ref(blocks, b);
    let insts = xa_air_blk_insts(blk);
    let r = xa_word_l_fold_sar_insts(insts, 0, insts.len(), xnm, max_c, idx0, add_m, None, None);
    let nbm = if al_truthy(&(nth(3, r))) {
        map_put(bm, b, xa_air_mk_blk(
            xa_air_blk_id(blk),
            xa_air_blk_name(blk),
            xa_air_blk_params(blk),
            nth(0, r),
            xa_air_blk_term(blk),
            xa_air_blk_attrs(blk)
        ))
    } else {
        bm
    };
    let term = xa_air_blk_term(blk);
    let nxt = if ((!term.is_none()) &&
            (xa_air_term_op(term).to_string() == "jump") &&
            pairp(xa_air_term_args(term)) &&
            al_eq(xa_air_v_op_tag(head(xa_air_term_args(term))), sym("blk-ref"))) {
        blkidx.get(xa_air_v_op_arg1(head(xa_air_term_args(term))))
    } else {
        None
    };
    if (numberp(nxt) && (!(nxt == b)) && (in_cnt.get(nxt) == 1) && (!nbm.contains_key(nxt))) {
        xa_word_l_unroll_sar_chain(nxt, blocks, blkidx, in_cnt, xnm, max_c, nth(1, r), nth(2, r), nbm, (if al_truthy(&(chg)) { chg } else { nth(3, r) }))
    } else {
        cons(nbm, (if al_truthy(&(chg)) { chg } else { nth(3, r) }))
    }
}

/// Scan `blocks` for unroll-guard `lv_lm = l.sub lim k` definitions (`var -> (lim k)`) and block in-degrees.
// local
fn xa_word_l_unroll_scan_lm(blocks: Vec<Val>, b: i64, nb: i64, blkidx: Val, lm_m: Val, in_cnt: Val) -> Val {
    if (b >= nb) {
        cons(lm_m, in_cnt)
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let lm1 = xa_word_l_unroll_scan_lm_insts(insts, 0, insts.len(), lm_m);
        let term = xa_air_blk_term(blk);
        let ic1 = if term.is_none() {
            in_cnt
        } else {
            xa_word_l_unroll_inc_refs(xa_air_term_args(term), blkidx, in_cnt)
        };
        xa_word_l_unroll_scan_lm(blocks, al_wrap((b + 1)), nb, blkidx, lm1, ic1)
    }
}

/// Collect `lv_lm = l.sub lim k` instructions (positive 8-aligned `k`) inside one block.
// local
fn xa_word_l_unroll_scan_lm_insts(insts: Vec<Val>, i: i64, n: i64, lm_m: Val) -> Val {
    if (i >= n) {
        lm_m
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let dsts = xa_air_inst_dsts(ins);
        let args = xa_air_inst_args(ins);
        if ((op == "l.sub") &&
            pairp(dsts) &&
            tail(dsts).is_none() &&
            (xa_list_len(args) == 2) &&
            al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")) &&
            al_truthy(&({
                let c = xa_air_v_op_arg1(nth(1, args));
                (numberp(c) && ((!f64p(c)) && ((c > 0) && (al_mod(c, 8) == 0))))
            }))) {
            xa_word_l_unroll_scan_lm_insts(insts, al_wrap((i + 1)), n, map_put(lm_m, xa_air_v_dst_name(head(dsts)), vec![nth(0, args), xa_air_v_op_arg1(nth(1, args))]))
        } else {
            xa_word_l_unroll_scan_lm_insts(insts, al_wrap((i + 1)), n, lm_m)
        }
    }
}

/// Increment target block in-degree counts across a terminator's operand list (including `sw-arm` nested `blk-ref`s).
// local
fn xa_word_l_unroll_inc_refs(ops: Val, blkidx: Val, in_cnt: Val) -> Val {
    if ops.is_none() {
        in_cnt
    } else {
        let a = head(ops);
        if (pairp(a) && al_eq(head(a), sym("blk-ref"))) {
            let id = blkidx.get(nth(1, a));
            if numberp(id) {
                xa_word_l_unroll_inc_refs(tail(ops), blkidx, map_put(in_cnt, id, al_wrap(((if in_cnt.contains_key(id) { in_cnt.get(id) } else { 0 }) + 1))))
            } else {
                xa_word_l_unroll_inc_refs(tail(ops), blkidx, in_cnt)
            }
        } else if (pairp(a) && al_eq(head(a), sym("sw-arm")) && pairp(tail(a)) && pairp(tail(tail(a)))) {
            xa_word_l_unroll_inc_refs(cons(nth(2, a), tail(ops)), blkidx, in_cnt)
        } else {
            xa_word_l_unroll_inc_refs(tail(ops), blkidx, in_cnt)
        }
    }
}

/// True when `cur` (the true target of `br (l.lt lv_lm lim)`) exclusively dominates `tgt` via single-pred `jump`.
// local
fn xa_word_l_unroll_guard_reaches_p(cur: Val, tgt: Val, tbid: Val, blocks: Val, blkidx: Val, in_cnt: Val, fuel: i64) -> Val {
    if (cur == tgt) {
        let inc = in_cnt.get(tgt);
        (
            (inc == 1) ||
            (
                (inc == 2) &&
                (
                    numberp(tbid) &&
                    (
                        (!(tbid == tgt)) &&
                        (!((xa_word_loop_pair_chain(tbid, blocks, blkidx, in_cnt, xa_air_blk_name(al_vec_ref(blocks, tgt)), None, HashMap::new(), 8)).is_none()))
                    )
                )
            )
        )
    } else if ((fuel <= 0) || (!(in_cnt.get(cur) == 1))) {
        None
    } else {
        let bt = xa_air_blk_term(al_vec_ref(blocks, cur));
        let bref = if ((!bt.is_none()) &&
                (xa_air_term_op(bt).to_string() == "jump") &&
                pairp(xa_air_term_args(bt)) &&
                al_eq(xa_air_v_op_tag(head(xa_air_term_args(bt))), sym("blk-ref"))) {
            head(xa_air_term_args(bt))
        } else {
            None
        };
        let nxt = (if bref.is_none() { None } else { blkidx.get(xa_air_v_op_arg1(bref)) });
        if (numberp(nxt) && (!(nxt == cur))) {
            xa_word_l_unroll_guard_reaches_p(nxt, tgt, tbid, blocks, blkidx, in_cnt, al_wrap((fuel - 1)))
        } else {
            None
        }
    }
}

/// Find the instruction defining single destination `vn` inside.
// local
fn xa_word_l_find_def(insts: Vec<Val>, i: i64, n: i64, vn: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(insts, i);
        let ds = xa_air_inst_dsts(ins);
        if (pairp(ds) && tail(ds).is_none() && (xa_air_v_dst_name(head(ds)) == vn)) {
            ins
        } else {
            xa_word_l_find_def(insts, al_wrap((i + 1)), n, vn)
        }
    }
}

/// Fold `(l.sar (l.add x 8*m) 3)` along every unrolled body guarded by `br (l.lt x lv_lm) T ...` with non-underflowing `lv_lm`.
// local
fn xa_word_l_unroll_sar_loop(blocks: Vec<Val>, b: i64, nb: i64, blkidx: Val, lm_m: Val, ok_lm: Val, in_cnt: Val, bm: Val, chg: Val) -> Val {
    if (b >= nb) {
        cons(bm, chg)
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let ni = insts.len();
        let term = xa_air_blk_term(blk);
        if ((ni > 0) &&
            (!term.is_none()) &&
            (xa_air_term_op(term).to_string() == "br") &&
            (xa_list_len(xa_air_term_args(term)) == 3) &&
            al_eq(xa_air_v_op_tag(nth(0, xa_air_term_args(term))), sym("var"))) {
            let targs = xa_air_term_args(term);
            let last = xa_word_l_find_def(insts, 0, ni, xa_air_v_op_arg1(nth(0, targs)));
            let lop = (if last.is_none() { "" } else { xa_air_inst_op(last).to_string() });
            let largs = (if last.is_none() { None } else { xa_air_inst_args(last) });
            let tref = nth(1, targs);
            let tbid = if al_eq(xa_air_v_op_tag(tref), sym("blk-ref")) {
                blkidx.get(xa_air_v_op_arg1(tref))
            } else {
                None
            };
            let ok_tbid = if ((lop == "l.lt") &&
                    (xa_list_len(largs) == 2) &&
                    al_eq(xa_air_v_op_tag(nth(1, largs)), sym("var"))) {
                ok_lm.get(xa_air_v_op_arg1(nth(1, largs)))
            } else {
                None
            };
            if (numberp(ok_tbid) &&
                al_eq(xa_air_v_op_tag(nth(0, largs)), sym("var")) &&
                numberp(tbid) &&
                (in_cnt.get(tbid) == 1) &&
                al_truthy(&(xa_word_l_unroll_guard_reaches_p(ok_tbid, b, tbid, blocks, blkidx, in_cnt, 8)))) {
                let k = nth(1, lm_m.get(xa_air_v_op_arg1(nth(1, largs))));
                let cr = xa_word_l_unroll_sar_chain(tbid, blocks, blkidx, in_cnt, xa_air_v_op_arg1(nth(0, largs)), k, None, HashMap::new(), bm, chg);
                xa_word_l_unroll_sar_loop(blocks, al_wrap((b + 1)), nb, blkidx, lm_m, ok_lm, in_cnt, head(cr), tail(cr))
            } else {
                xa_word_l_unroll_sar_loop(blocks, al_wrap((b + 1)), nb, blkidx, lm_m, ok_lm, in_cnt, bm, chg)
            }
        } else {
            xa_word_l_unroll_sar_loop(blocks, al_wrap((b + 1)), nb, blkidx, lm_m, ok_lm, in_cnt, bm, chg)
        }
    }
}

/// Collect `lv_lm -> true_target_bid` for `lv_lm` variables guarded by `br (l.lt lv_lm lim) T F`.
// local
fn xa_word_l_unroll_ok_lm(blocks: Vec<Val>, b: i64, nb: i64, blkidx: Val, lm_m: Val, ok_m: Val) -> Val {
    if (b >= nb) {
        ok_m
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let ni = insts.len();
        let term = xa_air_blk_term(blk);
        if ((ni > 0) &&
            (!term.is_none()) &&
            (xa_air_term_op(term).to_string() == "br") &&
            (xa_list_len(xa_air_term_args(term)) == 3) &&
            al_eq(xa_air_v_op_tag(nth(0, xa_air_term_args(term))), sym("var"))) {
            let targs = xa_air_term_args(term);
            let last = xa_word_l_find_def(insts, 0, ni, xa_air_v_op_arg1(nth(0, targs)));
            let largs = (if last.is_none() { None } else { xa_air_inst_args(last) });
            let tref = nth(1, targs);
            let tbid = if al_eq(xa_air_v_op_tag(tref), sym("blk-ref")) {
                blkidx.get(xa_air_v_op_arg1(tref))
            } else {
                None
            };
            if (numberp(tbid) &&
                (!last.is_none()) &&
                (xa_air_inst_op(last).to_string() == "l.lt") &&
                (xa_list_len(largs) == 2) &&
                al_eq(xa_air_v_op_tag(nth(0, largs)), sym("var")) &&
                al_truthy(&({
                    let ent = lm_m.get(xa_air_v_op_arg1(nth(0, largs)));
                    ((!ent.is_none()) && (nth(0, ent) == nth(1, largs)))
                }))) {
                xa_word_l_unroll_ok_lm(blocks, al_wrap((b + 1)), nb, blkidx, lm_m, map_put(ok_m, xa_air_v_op_arg1(nth(0, largs)), tbid))
            } else {
                xa_word_l_unroll_ok_lm(blocks, al_wrap((b + 1)), nb, blkidx, lm_m, ok_m)
            }
        } else {
            xa_word_l_unroll_ok_lm(blocks, al_wrap((b + 1)), nb, blkidx, lm_m, ok_m)
        }
    }
}

/// Fold unroll-guarded `(l.sar (l.add x 8*m) 3)` chains across `fn`, returning the rebuilt function or `fn`.
// local
fn xa_word_l_unroll_sar_fn(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    let blkidx = xa_air_fn_blkidx(fn_);
    let sc = xa_word_l_unroll_scan_lm(blocks, 0, nb, blkidx, HashMap::new(), map_put(HashMap::new(), 0, 1));
    let lm_m = head(sc);
    if (lm_m.len() == 0) {
        fn_
    } else {
        let ok_lm = xa_word_l_unroll_ok_lm(blocks, 0, nb, blkidx, lm_m, HashMap::new());
        if (ok_lm.len() == 0) {
            fn_
        } else {
            let r = xa_word_l_unroll_sar_loop(blocks, 0, nb, blkidx, lm_m, ok_lm, tail(sc), HashMap::new(), None);
            if al_truthy(&(tail(r))) {
                xa_air_opt_rebuild_fn(fn_, xa_air_opt_h_merge_blks(blocks, 0, nb, head(r), None))
            } else {
                fn_
            }
        }
    }
}

/// Scan one block's instructions for `l.val.bits`, `l.add lim c` + `l.gt lc lim` guard facts, and conjunction propagation.
// local
fn xa_word_l_bce_scan_insts(insts: Vec<Val>, i: i64, n: i64, vb_m: Val, add_m: Val, gt_m: Val) -> Val {
    if (i >= n) {
        vec![vb_m, add_m, gt_m]
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let dsts = xa_air_inst_dsts(ins);
        let args = xa_air_inst_args(ins);
        let dn = (if (pairp(dsts) && tail(dsts).is_none()) { xa_air_v_dst_name(head(dsts)) } else { None });
        if dn.is_none() {
            xa_word_l_bce_scan_insts(insts, al_wrap((i + 1)), n, vb_m, add_m, gt_m)
        } else if ((op == "l.val.bits") && pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("var"))) {
            xa_word_l_bce_scan_insts(insts, al_wrap((i + 1)), n, map_put(vb_m, dn, xa_air_v_op_arg1(head(args))), add_m, gt_m)
        } else if ((op == "l.add") &&
            (xa_list_len(args) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, args)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i"))) {
            let c = xa_air_v_op_arg1(nth(1, args));
            if (numberp(c) && (!f64p(c)) && (c > 0) && (al_mod(c, 8) == 0)) {
                xa_word_l_bce_scan_insts(insts, al_wrap((i + 1)), n, vb_m, map_put(add_m, dn, cons(xa_air_v_op_arg1(nth(0, args)), c)), gt_m)
            } else {
                xa_word_l_bce_scan_insts(insts, al_wrap((i + 1)), n, vb_m, add_m, gt_m)
            }
        } else if ((op == "l.gt") &&
            (xa_list_len(args) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, args)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, args)), sym("var"))) {
            let ad = add_m.get(xa_air_v_op_arg1(nth(0, args)));
            if (pairp(ad) && (head(ad) == xa_air_v_op_arg1(nth(1, args)))) {
                xa_word_l_bce_scan_insts(insts, al_wrap((i + 1)), n, vb_m, add_m, map_put(gt_m, dn, ad))
            } else {
                xa_word_l_bce_scan_insts(insts, al_wrap((i + 1)), n, vb_m, add_m, gt_m)
            }
        } else if ((op == "l.and") && (xa_list_len(args) == 2)) {
            let g0 = if al_eq(xa_air_v_op_tag(nth(0, args)), sym("var")) {
                gt_m.get(xa_air_v_op_arg1(nth(0, args)))
            } else {
                None
            };
            let g1 = if al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) {
                gt_m.get(xa_air_v_op_arg1(nth(1, args)))
            } else {
                None
            };
            xa_word_l_bce_scan_insts(insts, al_wrap((i + 1)), n, vb_m, add_m, (if (!g0.is_none()) { map_put(gt_m, dn, g0) } else { (if (!g1.is_none()) { map_put(gt_m, dn, g1) } else { gt_m }) }))
        } else if (
            (
                (op == "l.zext") &&
                ((xa_list_len(args) == 2) && al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")))
            ) ||
            (
                (op == "l.ne") &&
                (
                    (xa_list_len(args) == 2) &&
                    (al_eq(xa_air_v_op_tag(nth(0, args)), sym("var")) && (nth(1, args) == vec![sym("imm-i"), 0]))
                )
            )
        ) {
            let sv = xa_air_v_op_arg1((if (op == "l.zext") { nth(1, args) } else { nth(0, args) }));
            let g0 = gt_m.get(sv);
            xa_word_l_bce_scan_insts(insts, al_wrap((i + 1)), n, vb_m, add_m, (if g0.is_none() { gt_m } else { map_put(gt_m, dn, g0) }))
        } else {
            xa_word_l_bce_scan_insts(insts, al_wrap((i + 1)), n, vb_m, add_m, gt_m)
        }
    }
}

/// Scan all blocks for `vb-m`, `gt-m`, and block in-degrees.
// local
fn xa_word_l_bce_scan_blks(blocks: Vec<Val>, b: i64, nb: i64, blkidx: Val, vb_m: Val, add_m: Val, gt_m: Val, in_cnt: Val) -> Val {
    if (b >= nb) {
        vec![vb_m, gt_m, in_cnt]
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let r = xa_word_l_bce_scan_insts(insts, 0, insts.len(), vb_m, add_m, gt_m);
        let term = xa_air_blk_term(blk);
        let ic1 = if term.is_none() {
            in_cnt
        } else {
            xa_word_l_unroll_inc_refs(xa_air_term_args(term), blkidx, in_cnt)
        };
        xa_word_l_bce_scan_blks(blocks, al_wrap((b + 1)), nb, blkidx, nth(0, r), nth(1, r), nth(2, r), ic1)
    }
}

/// Find 0-based parameter index of `pname` in `params`, or -1.
// local
fn xa_word_l_bce_param_idx(params: Val, pname: Val, k: i64) -> Val {
    if params.is_none() {
        -1
    } else if (xa_air_v_param_name(head(params)) == pname) {
        k
    } else {
        xa_word_l_bce_param_idx(tail(params), pname, al_wrap((k + 1)))
    }
}

/// True when `lim2` matches `lim-v` directly, via the same `fix` `val`, or via a loop-invariant header parameter.
// local
fn xa_word_l_bce_lim_eq_p(lim2: Val, lim_v: Val, vb_m: Val, hblk: Val, d_args: Val, b_args: Val, valtbl: Val, blocks: Val) -> Val {
    if (lim2 == lim_v) {
        true
    } else if (vb_m.contains_key(lim2) && vb_m.contains_key(lim_v)) {
        let s1 = vb_m.get(lim_v);
        let s2 = vb_m.get(lim2);
        if ((s1 == s2) && al_truthy(&(xa_air_opt_l_val_has_fix_p(vec![sym("var"), s2], valtbl, blocks)))) {
            true
        } else {
            let k = xa_word_l_bce_param_idx(xa_air_blk_params(hblk), s2, 0);
            if (k >= 0) {
                if (k < xa_list_len(d_args)) {
                    if (k < xa_list_len(b_args)) {
                        if (nth(k, d_args) == vec![sym("var"), s1]) {
                            if (nth(k, b_args) == vec![sym("var"), s2]) {
                                xa_air_opt_l_val_has_fix_p(vec![sym("var"), s1], valtbl, blocks)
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
    } else {
        None
    }
}

/// Check whether header `hblk` branches on `x < lim` (`l.ge` false-edge or `l.lt` true-edge), returning.
// local
fn xa_word_l_bce_hdr_match(hblk: Val, blkidx: Val) -> Val {
    let insts = xa_air_blk_insts(hblk);
    let ni = insts.len();
    let term = xa_air_blk_term(hblk);
    if ((ni <= 0) ||
        term.is_none() ||
        (!(xa_air_term_op(term).to_string() == "br")) ||
        (!(xa_list_len(xa_air_term_args(term)) == 3))) {
        None
    } else {
        let last = al_vec_ref(insts, al_wrap((ni - 1)));
        let lop = xa_air_inst_op(last).to_string();
        let largs = xa_air_inst_args(last);
        let ldsts = xa_air_inst_dsts(last);
        let targs = xa_air_term_args(term);
        if (!(((lop == "l.ge") || (lop == "l.lt")) &&
            pairp(ldsts) &&
            (xa_list_len(largs) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, targs)), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, targs)) == xa_air_v_dst_name(head(ldsts))) &&
            al_eq(xa_air_v_op_tag(nth(0, largs)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, largs)), sym("var")))) {
            None
        } else {
            let bref = (if (lop == "l.ge") { nth(2, targs) } else { nth(1, targs) });
            let bid = if al_eq(xa_air_v_op_tag(bref), sym("blk-ref")) {
                blkidx.get(xa_air_v_op_arg1(bref))
            } else {
                None
            };
            if numberp(bid) {
                vec![xa_air_v_op_arg1(nth(0, largs)), bid, xa_air_v_op_arg1(nth(1, largs))]
            } else {
                None
            }
        }
    }
}

/// Fold `(l.sar (l.add x 8*k) 3)` in merged BCE fast loops whose dispatch verified `lim + c > lim`.
// local
fn xa_word_l_bce_sar_loop(blocks: Vec<Val>, b: i64, nb: i64, blkidx: Val, valtbl: Val, vb_m: Val, gt_m: Val, in_cnt: Val, bm: Val, chg: Val) -> Val {
    if (b >= nb) {
        cons(bm, chg)
    } else {
        let blk = al_vec_ref(blocks, b);
        let term = xa_air_blk_term(blk);
        let targs = (if term.is_none() { None } else { xa_air_term_args(term) });
        if ((!term.is_none()) &&
            (xa_air_term_op(term).to_string() == "br") &&
            (xa_list_len(targs) == 3) &&
            al_eq(xa_air_v_op_tag(nth(0, targs)), sym("var")) &&
            gt_m.contains_key(xa_air_v_op_arg1(nth(0, targs))) &&
            al_eq(xa_air_v_op_tag(nth(1, targs)), sym("blk-ref")) &&
            al_eq(xa_air_v_op_tag(nth(2, targs)), sym("blk-ref"))) {
            let gc = gt_m.get(xa_air_v_op_arg1(nth(0, targs)));
            let hnm = xa_air_v_op_arg1(nth(1, targs));
            let hid = blkidx.get(hnm);
            let hblk = if (numberp(hid) &&
                    (!(hid == b)) &&
                    (!(hnm == xa_air_v_op_arg1(nth(2, targs)))) &&
                    (in_cnt.get(hid) == 2)) {
                al_vec_ref(blocks, hid)
            } else {
                None
            };
            let hm = (if hblk.is_none() { None } else { xa_word_l_bce_hdr_match(hblk, blkidx) });
            let bid = (if pairp(hm) { nth(1, hm) } else { None });
            let bblk = if (numberp(bid) && (!(bid == b)) && (!(bid == hid)) && (in_cnt.get(bid) == 1)) {
                al_vec_ref(blocks, bid)
            } else {
                None
            };
            let bt = (if bblk.is_none() { None } else { xa_air_blk_term(bblk) });
            let bref = if ((!bt.is_none()) &&
                    (xa_air_term_op(bt).to_string() == "jump") &&
                    pairp(xa_air_term_args(bt)) &&
                    al_eq(xa_air_v_op_tag(head(xa_air_term_args(bt))), sym("blk-ref")) &&
                    (xa_air_v_op_arg1(head(xa_air_term_args(bt))) == hnm)) {
                head(xa_air_term_args(bt))
            } else {
                None
            };
            let lim_ok = if (!bref.is_none()) {
                xa_word_l_bce_lim_eq_p(nth(2, hm), head(gc), vb_m, hblk, xa_air_v_op_arg2(nth(1, targs)), xa_air_v_op_arg2(bref), valtbl, blocks)
            } else {
                None
            };
            if (!al_truthy(&(lim_ok))) {
                xa_word_l_bce_sar_loop(blocks, al_wrap((b + 1)), nb, blkidx, valtbl, vb_m, gt_m, in_cnt, bm, chg)
            } else {
                let bi = xa_air_blk_insts(bblk);
                let r = xa_word_l_fold_sar_insts(bi, 0, bi.len(), nth(0, hm), tail(gc), None, HashMap::new(), None, None);
                if al_truthy(&(nth(3, r))) {
                    xa_word_l_bce_sar_loop(blocks, al_wrap((b + 1)), nb, blkidx, valtbl, vb_m, gt_m, in_cnt, map_put(bm, bid, xa_air_mk_blk(
                        xa_air_blk_id(bblk),
                        xa_air_blk_name(bblk),
                        xa_air_blk_params(bblk),
                        nth(0, r),
                        bt,
                        xa_air_blk_attrs(bblk)
                    )), true)
                } else {
                    xa_word_l_bce_sar_loop(blocks, al_wrap((b + 1)), nb, blkidx, valtbl, vb_m, gt_m, in_cnt, bm, chg)
                }
            }
        } else {
            xa_word_l_bce_sar_loop(blocks, al_wrap((b + 1)), nb, blkidx, valtbl, vb_m, gt_m, in_cnt, bm, chg)
        }
    }
}

/// Post-BCE sar-offset fold: runs after `fn-core` merges BCE clone blocks so all `l.val.bits i` are deduplicated.
pub fn xa_word_l_bce_sar_fn(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    let blkidx = xa_air_fn_blkidx(fn_);
    let sc = xa_word_l_bce_scan_blks(blocks, 0, nb, blkidx, HashMap::new(), HashMap::new(), HashMap::new(), map_put(HashMap::new(), 0, 1));
    if ((nth(1, sc)).len() == 0) {
        fn_
    } else {
        let r = xa_word_l_bce_sar_loop(blocks, 0, nb, blkidx, xa_air_fn_valtbl(fn_), nth(0, sc), nth(1, sc), nth(2, sc), HashMap::new(), None);
        if al_truthy(&(tail(r))) {
            xa_air_opt_rebuild_fn(fn_, xa_air_opt_h_merge_blks(blocks, 0, nb, head(r), None))
        } else {
            fn_
        }
    }
}

/// Post-loop-pass cleanup.
// local
fn xa_word_loop_post_iter(fn_: Val, rem: i64) -> Val {
    if (rem <= 0) {
        fn_
    } else {
        let f1 = xa_air_opt_l_fn_core(fn_);
        let f2 = xa_word_l_unroll_sar_fn(f1);
        if (al_eq(f1, fn_) && al_eq(f2, f1)) {
            f2
        } else {
            xa_word_loop_post_iter(f2, al_wrap((rem - 1)))
        }
    }
}

/// Strip `(range ...)` facts from non-entry unrolled copy block parameters (`j >= 1`) so single-pred CFG.
// local
fn xa_word_loop_strip_range_facts(fs: Val, acc: Val) -> Val {
    if fs.is_none() {
        reverse(acc)
    } else if (pairp(head(fs)) && (head(head(fs)).to_string() == "range")) {
        xa_word_loop_strip_range_facts(tail(fs), acc)
    } else {
        xa_word_loop_strip_range_facts(tail(fs), cons(head(fs), acc))
    }
}

/// Apply `xa-word-loop-strip-range-facts` across every parameter in list `ps`.
pub fn xa_word_loop_strip_range_params(ps: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        let p = head(ps);
        let fs = xa_air_v_param_facts(p);
        let nfs = (if fs.is_none() { None } else { xa_word_loop_strip_range_facts(fs, None) });
        let np = if nfs.is_none() {
            vec![xa_air_v_param_name(p), xa_air_v_param_type(p)]
        } else {
            vec![xa_air_v_param_name(p), xa_air_v_param_type(p), nfs]
        };
        xa_word_loop_strip_range_params(tail(ps), cons(np, acc))
    }
}

/// Count occurrences of `(var vn)` across.
// local
fn xa_word_loop_count_var_uses(insts: Vec<Val>, i: i64, n: i64, vn: Val, cnt: i64, last: i64) -> Val {
    if (i >= n) {
        cons(cnt, last)
    } else if al_truthy(&(xa_word_l_ops_has_var_p(xa_air_inst_args(al_vec_ref(insts, i)), vn))) {
        xa_word_loop_count_var_uses(insts, al_wrap((i + 1)), n, vn, al_wrap((cnt + 1)), i)
    } else {
        xa_word_loop_count_var_uses(insts, al_wrap((i + 1)), n, vn, cnt, last)
    }
}

/// Substitute `(var old-vn)` -> `(var new-vn)` in operand list `ops`.
// local
fn xa_word_loop_subst_one(ops: Val, old_vn: Val, new_vn: Val, acc: Val) -> Val {
    if ops.is_none() {
        reverse(acc)
    } else {
        let a = head(ops);
        xa_word_loop_subst_one(tail(ops), old_vn, new_vn, cons(
            if (al_eq(xa_air_v_op_tag(a), sym("var")) && (xa_air_v_op_arg1(a) == old_vn)) {
                vec![sym("var"), new_vn]
            } else {
                a
            },
            acc
        ))
    }
}

/// Rebuild `insts[i..n)` inserting `(=)` immediately before index `k` and replacing `old-vn` at `k`.
// local
fn xa_word_loop_insert_remat(insts: Vec<Val>, i: i64, n: i64, k: i64, p: Val, old_vn: Val, rn: Val, acc: Val) -> Val {
    if (i >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let ins = al_vec_ref(insts, i);
        if (i == k) {
            let ri = xa_air_mk_inst(vec![vec![rn, "i64"]], "l.val.bits", vec![vec![sym("var"), p]], None, None, None);
            let ni = xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                xa_air_inst_op(ins),
                xa_word_loop_subst_one(xa_air_inst_args(ins), old_vn, rn, None),
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            );
            xa_word_loop_insert_remat(insts, al_wrap((i + 1)), n, k, p, old_vn, rn, cons(ni, cons(ri, acc)))
        } else {
            xa_word_loop_insert_remat(insts, al_wrap((i + 1)), n, k, p, old_vn, rn, cons(ins, acc))
        }
    }
}

/// Follow a single-predecessor unconditional-jump chain from `cur` back to header `hnm` (up to `fuel` hops).
// local
fn xa_word_loop_remat_chain(cur: Val, blocks: Val, blkidx: Val, in_cnt: Val, hnm: Val, lx: Val, tot: i64, fuel: i64) -> Val {
    if ((fuel <= 0) || (!(in_cnt.get(cur) == 1))) {
        None
    } else {
        let blk = al_vec_ref(blocks, cur);
        let bi = xa_air_blk_insts(blk);
        let bni = bi.len();
        let ntot = al_wrap((tot + bni));
        let bt = xa_air_blk_term(blk);
        let bref = if ((!bt.is_none()) &&
                (xa_air_term_op(bt).to_string() == "jump") &&
                pairp(xa_air_term_args(bt)) &&
                al_eq(xa_air_v_op_tag(head(xa_air_term_args(bt))), sym("blk-ref"))) {
            head(xa_air_term_args(bt))
        } else {
            None
        };
        if bref.is_none() {
            None
        } else {
            let tnm = xa_air_v_op_arg1(bref);
            let u = xa_word_loop_count_var_uses(bi, 0, bni, lx, 0, -1);
            let in_term = xa_word_l_ops_has_var_p(xa_air_v_op_arg2(bref), lx);
            if al_truthy(&(in_term)) {
                None
            } else if (tnm == hnm) {
                if ((ntot >= 10) && (head(u) == 1)) {
                    vec![cur, tail(u), ntot]
                } else {
                    None
                }
            } else if (head(u) > 0) {
                None
            } else {
                let nxt = blkidx.get(tnm);
                if (numberp(nxt) && (!(nxt == cur))) {
                    xa_word_loop_remat_chain(nxt, blocks, blkidx, in_cnt, hnm, lx, ntot, al_wrap((fuel - 1)))
                } else {
                    None
                }
            }
        }
    }
}

/// Rematerialize header `(l.val.bits fix_param)` at the bottom IV increment of long call-free unrolled loop chains.
// local
fn xa_word_loop_remat_iv_loop(blocks: Vec<Val>, b: i64, nb: i64, blkidx: Val, valtbl: Val, in_cnt: Val, bm: Val, chg: Val) -> Val {
    if (b >= nb) {
        cons(bm, chg)
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let ni = insts.len();
        let term = xa_air_blk_term(blk);
        if ((ni >= 2) &&
            (!term.is_none()) &&
            (xa_air_term_op(term).to_string() == "br") &&
            (xa_list_len(xa_air_term_args(term)) == 3)) {
            let i0 = insts[0];
            let op0 = xa_air_inst_op(i0).to_string();
            let d0s = xa_air_inst_dsts(i0);
            let a0s = xa_air_inst_args(i0);
            let tref = nth(1, xa_air_term_args(term));
            let tbid = if al_eq(xa_air_v_op_tag(tref), sym("blk-ref")) {
                blkidx.get(xa_air_v_op_arg1(tref))
            } else {
                None
            };
            if (numberp(tbid) &&
                (!(tbid == b)) &&
                (op0 == "l.val.bits") &&
                pairp(d0s) &&
                tail(d0s).is_none() &&
                pairp(a0s) &&
                al_eq(xa_air_v_op_tag(head(a0s)), sym("var")) &&
                al_truthy(&(xa_air_opt_l_val_has_fix_p(head(a0s), valtbl, blocks)))) {
                let lx = xa_air_v_dst_name(head(d0s));
                let pv = xa_air_v_op_arg1(head(a0s));
                let ch = xa_word_loop_remat_chain(tbid, blocks, blkidx, in_cnt, xa_air_blk_name(blk), lx, 0, 8);
                if ((!ch.is_none()) && (!(bm.contains_key(nth(0, ch))))) {
                    let lbid = nth(0, ch);
                    let lblk = al_vec_ref(blocks, lbid);
                    let bi = xa_air_blk_insts(lblk);
                    let rn = xa_air_opt_licm_fresh(lx, "_rm", 0, valtbl, HashMap::new());
                    let nbi = xa_word_loop_insert_remat(bi, 0, bi.len(), nth(1, ch), pv, lx, rn, None);
                    xa_word_loop_remat_iv_loop(blocks, al_wrap((b + 1)), nb, blkidx, valtbl, in_cnt, map_put(bm, lbid, xa_air_mk_blk(
                        xa_air_blk_id(lblk),
                        xa_air_blk_name(lblk),
                        xa_air_blk_params(lblk),
                        nbi,
                        xa_air_blk_term(lblk),
                        xa_air_blk_attrs(lblk)
                    )), true)
                } else {
                    xa_word_loop_remat_iv_loop(blocks, al_wrap((b + 1)), nb, blkidx, valtbl, in_cnt, bm, chg)
                }
            } else {
                xa_word_loop_remat_iv_loop(blocks, al_wrap((b + 1)), nb, blkidx, valtbl, in_cnt, bm, chg)
            }
        } else {
            xa_word_loop_remat_iv_loop(blocks, al_wrap((b + 1)), nb, blkidx, valtbl, in_cnt, bm, chg)
        }
    }
}

/// Function-level driver rematerializing header `(l.val.bits fix_param)` at unrolled loop latches.
// local
fn xa_word_loop_remat_iv_fn(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    let blkidx = xa_air_fn_blkidx(fn_);
    let sc = xa_word_l_unroll_scan_lm(blocks, 0, nb, blkidx, HashMap::new(), map_put(HashMap::new(), 0, 1));
    let r = xa_word_loop_remat_iv_loop(blocks, 0, nb, blkidx, xa_air_fn_valtbl(fn_), tail(sc), HashMap::new(), None);
    if al_truthy(&(tail(r))) {
        xa_air_opt_rebuild_fn(fn_, xa_air_opt_h_merge_blks(blocks, 0, nb, head(r), None))
    } else {
        fn_
    }
}

/// Collect distinct non-imm32 `imm-i` constants across.
// local
fn xa_word_loop_imm64_insts(insts: Vec<Val>, i: i64, n: i64, cm: Val) -> Val {
    if (i >= n) {
        cm
    } else {
        let ins = al_vec_ref(insts, i);
        let args = xa_air_inst_args(ins);
        let cm1 = if (pairp(args) &&
                pairp(tail(args)) &&
                al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")) &&
                al_truthy(&({
                    let c = xa_air_v_op_arg1(nth(1, args));
                    (numberp(c) && ((!f64p(c)) && (!al_truthy(&(xa_air_opt_kb_imm32_p(c))))))
                }))) {
            map_put(cm, number_to_string(xa_air_v_op_arg1(nth(1, args))), true)
        } else {
            cm
        };
        xa_word_loop_imm64_insts(insts, al_wrap((i + 1)), n, cm1)
    }
}

/// Collect single-predecessor unrolled chain block IDs starting at `cur` ending at backedge to `hnm`, plus distinct imm64s.
// local
fn xa_word_loop_pair_chain(cur: Val, blocks: Val, blkidx: Val, in_cnt: Val, hnm: Val, acc: Val, cm: Val, fuel: i64) -> Val {
    if ((fuel <= 0) || (!(in_cnt.get(cur) == 1))) {
        None
    } else {
        let blk = al_vec_ref(blocks, cur);
        let bi = xa_air_blk_insts(blk);
        let cm1 = xa_word_loop_imm64_insts(bi, 0, bi.len(), cm);
        let acc1 = cons(cur, acc);
        let bt = xa_air_blk_term(blk);
        let bref = if ((!bt.is_none()) &&
                (xa_air_term_op(bt).to_string() == "jump") &&
                pairp(xa_air_term_args(bt)) &&
                al_eq(xa_air_v_op_tag(head(xa_air_term_args(bt))), sym("blk-ref"))) {
            head(xa_air_term_args(bt))
        } else {
            None
        };
        if bref.is_none() {
            None
        } else {
            let tnm = xa_air_v_op_arg1(bref);
            if (tnm == hnm) {
                cons(reverse(acc1), cm1)
            } else {
                let nxt = blkidx.get(tnm);
                if (numberp(nxt) && (!(nxt == cur))) {
                    xa_word_loop_pair_chain(nxt, blocks, blkidx, in_cnt, hnm, acc1, cm1, al_wrap((fuel - 1)))
                } else {
                    None
                }
            }
        }
    }
}

/// Pair consecutive 64-bit constant stride additions `a1 = a0 + K; a2 = a1 + K` into `a2 = a0 + 2*K` across.
// local
fn xa_word_loop_pair_add_insts(insts: Vec<Val>, i: i64, n: i64, ak_m: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        vec![(if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { insts }), ak_m, chg]
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let ds = xa_air_inst_dsts(ins);
        let as_ = xa_air_inst_args(ins);
        if ((op == "l.add") &&
            pairp(ds) &&
            tail(ds).is_none() &&
            (xa_air_v_dst_type(head(ds)).to_string() == "i64") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i"))) {
            let dn = xa_air_v_dst_name(head(ds));
            let sn = xa_air_v_op_arg1(nth(0, as_));
            let k = xa_air_v_op_arg1(nth(1, as_));
            if ((!numberp(k)) || f64p(k) || al_truthy(&(xa_air_opt_kb_imm32_p(k)))) {
                xa_word_loop_pair_add_insts(insts, al_wrap((i + 1)), n, ak_m, cons(ins, acc), chg)
            } else {
                let prev = ak_m.get(sn);
                if (pairp(prev) && (tail(prev) == k)) {
                    let s0 = (k + k);
                    let k2 = (if (s0 < -9223372036854775808) { (s0 + 18446744073709551616i128) } else { (if (s0 > 9223372036854775807) { (s0 - 18446744073709551616i128) } else { s0 }) });
                    let nins = xa_air_mk_inst(
                        ds,
                        "l.add",
                        vec![vec![sym("var"), head(prev)], vec![sym("imm-i"), k2]],
                        xa_air_inst_facts(ins),
                        xa_air_inst_src(ins),
                        xa_air_inst_attrs(ins)
                    );
                    xa_word_loop_pair_add_insts(insts, al_wrap((i + 1)), n, ak_m, cons(nins, acc), true)
                } else {
                    xa_word_loop_pair_add_insts(insts, al_wrap((i + 1)), n, map_put(ak_m, dn, cons(sn, k)), cons(ins, acc), chg)
                }
            }
        } else {
            xa_word_loop_pair_add_insts(insts, al_wrap((i + 1)), n, ak_m, cons(ins, acc), chg)
        }
    }
}

/// Walk chain blocks `bids`, applying 2-step `add K` pairing across consecutive unrolled copies.
// local
fn xa_word_loop_pair_add_blks(bids: Val, blocks: Val, ak_m: Val, bm: Val, chg: Val) -> Val {
    if bids.is_none() {
        cons(bm, chg)
    } else {
        let bid = head(bids);
        let blk = al_vec_ref(blocks, bid);
        let bi = xa_air_blk_insts(blk);
        let r = xa_word_loop_pair_add_insts(bi, 0, bi.len(), ak_m, None, None);
        let nbm = if al_truthy(&(nth(2, r))) {
            map_put(bm, bid, xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                nth(0, r),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            ))
        } else {
            bm
        };
        xa_word_loop_pair_add_blks(tail(bids), blocks, nth(1, r), nbm, (if al_truthy(&(chg)) { chg } else { nth(2, r) }))
    }
}

/// Apply 2-step `add K` pairing across unrolled loop chains that hold <= 2 distinct non-imm32 constants (no register spill).
// local
fn xa_word_loop_pair_add_loop(blocks: Vec<Val>, b: i64, nb: i64, blkidx: Val, in_cnt: Val, bm: Val, chg: Val) -> Val {
    if (b >= nb) {
        cons(bm, chg)
    } else {
        let blk = al_vec_ref(blocks, b);
        let term = xa_air_blk_term(blk);
        if ((!term.is_none()) &&
            (xa_air_term_op(term).to_string() == "br") &&
            (xa_list_len(xa_air_term_args(term)) == 3)) {
            let tref = nth(1, xa_air_term_args(term));
            let tbid = if al_eq(xa_air_v_op_tag(tref), sym("blk-ref")) {
                blkidx.get(xa_air_v_op_arg1(tref))
            } else {
                None
            };
            let ch = if (numberp(tbid) && (!(tbid == b))) {
                xa_word_loop_pair_chain(tbid, blocks, blkidx, in_cnt, xa_air_blk_name(blk), None, HashMap::new(), 8)
            } else {
                None
            };
            if (pairp(ch) && (xa_list_len(head(ch)) >= 2) && (tail(ch).len() <= 2)) {
                let pr = xa_word_loop_pair_add_blks(head(ch), blocks, HashMap::new(), bm, chg);
                xa_word_loop_pair_add_loop(blocks, al_wrap((b + 1)), nb, blkidx, in_cnt, head(pr), tail(pr))
            } else {
                xa_word_loop_pair_add_loop(blocks, al_wrap((b + 1)), nb, blkidx, in_cnt, bm, chg)
            }
        } else {
            xa_word_loop_pair_add_loop(blocks, al_wrap((b + 1)), nb, blkidx, in_cnt, bm, chg)
        }
    }
}

/// Function-level driver pairing consecutive 64-bit constant stride additions across unrolled loop chains.
// local
fn xa_word_loop_pair_add_k_fn(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    let blkidx = xa_air_fn_blkidx(fn_);
    let sc = xa_word_l_unroll_scan_lm(blocks, 0, nb, blkidx, HashMap::new(), map_put(HashMap::new(), 0, 1));
    let r = xa_word_loop_pair_add_loop(blocks, 0, nb, blkidx, tail(sc), HashMap::new(), None);
    if al_truthy(&(tail(r))) {
        xa_air_opt_rebuild_fn(fn_, xa_air_opt_h_merge_blks(blocks, 0, nb, head(r), None))
    } else {
        fn_
    }
}

/// Collect constant tagged fixnum definitions (`l.fix.word (i c0)` or `h.const (i k)`) into map `vname -> raw_bits`.
// local
fn xa_word_ziv_fix_consts_insts(insts: Vec<Val>, i: i64, n: i64, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let ds = xa_air_inst_dsts(ins);
        let as_ = xa_air_inst_args(ins);
        let m1 = (if ((op == "l.fix.word") &&
            pairp(ds) &&
            tail(ds).is_none() &&
            pairp(as_) &&
            tail(as_).is_none() &&
            al_eq(xa_air_v_op_tag(head(as_)), sym("imm-i"))) { {
            let c = xa_air_v_op_arg1(head(as_));
            if (numberp(c) && (!f64p(c)) && (c >= 0) && (c <= 1152921504606846968) && ((c & 7) == 0)) {
                map_put(m, xa_air_v_dst_name(head(ds)), c)
            } else {
                m
            }
        } } else { (if ((op == "h.const") &&
            pairp(ds) &&
            tail(ds).is_none() &&
            pairp(as_) &&
            tail(as_).is_none() &&
            al_eq(xa_air_v_op_tag(head(as_)), sym("imm-i"))) { {
            let k = xa_air_v_op_arg1(head(as_));
            if (numberp(k) && (!f64p(k)) && (k >= 0) && (k <= 144115188075855871)) {
                map_put(m, xa_air_v_dst_name(head(ds)), al_wrap((k * 8)))
            } else {
                m
            }
        } } else { m }) });
        xa_word_ziv_fix_consts_insts(insts, al_wrap((i + 1)), n, m1)
    }
}

/// Collect constant non-negative fixnum definitions across all blocks `b..nb-1`.
// local
fn xa_word_ziv_fix_consts(blocks: Vec<Val>, b: i64, nb: i64, m: Val) -> Val {
    if (b >= nb) {
        m
    } else {
        let bi = xa_air_blk_insts(al_vec_ref(blocks, b));
        xa_word_ziv_fix_consts(blocks, al_wrap((b + 1)), nb, xa_word_ziv_fix_consts_insts(bi, 0, bi.len(), m))
    }
}

/// True when any operand in `ops` (including `blk-ref` and `sw-arm` argument lists) references a var in `ban-m`.
// local
fn xa_word_ziv_ops_ref_p(ops: Val, ban_m: Val) -> Val {
    if ops.is_none() {
        None
    } else {
        let op = head(ops);
        let tg = xa_air_v_op_tag(op);
        if (al_eq(tg, sym("var")) && ban_m.contains_key(xa_air_v_op_arg1(op))) {
            true
        } else if al_eq(tg, sym("blk-ref")) {
            xa_word_ziv_ops_ref_p(xa_append_fast(xa_air_v_op_arg2(op), tail(ops)), ban_m)
        } else if (al_eq(tg, sym("sw-arm")) && pairp(tail(op)) && pairp(tail(tail(op)))) {
            xa_word_ziv_ops_ref_p(cons(nth(2, op), tail(ops)), ban_m)
        } else {
            xa_word_ziv_ops_ref_p(tail(ops), ban_m)
        }
    }
}

/// True when any block in `blocks` outside `skip-m` mentions any var in `ban-m`.
// local
fn xa_word_ziv_other_ref_p(blocks: Vec<Val>, b: i64, nb: i64, skip_m: Val, ban_m: Val) -> Val {
    if (b >= nb) {
        None
    } else if skip_m.contains_key(b) {
        xa_word_ziv_other_ref_p(blocks, al_wrap((b + 1)), nb, skip_m, ban_m)
    } else {
        let blk = al_vec_ref(blocks, b);
        let bi = xa_air_blk_insts(blk);
        let ni = bi.len();
        let bt = xa_air_blk_term(blk);
        if (al_truthy(&(xa_word_ziv_insts_ref_p(bi, 0, ni, ban_m))) ||
            ((!bt.is_none()) && al_truthy(&(xa_word_ziv_ops_ref_p(xa_air_term_args(bt), ban_m))))) {
            true
        } else {
            xa_word_ziv_other_ref_p(blocks, al_wrap((b + 1)), nb, skip_m, ban_m)
        }
    }
}

/// True when any instruction.
// local
fn xa_word_ziv_insts_ref_p(insts: Vec<Val>, i: i64, n: i64, ban_m: Val) -> Val {
    if (i >= n) {
        None
    } else if al_truthy(&(xa_word_ziv_ops_ref_p(xa_air_inst_args(al_vec_ref(insts, i)), ban_m))) {
        true
    } else {
        xa_word_ziv_insts_ref_p(insts, al_wrap((i + 1)), n, ban_m)
    }
}

/// Locate and extract the pure IV increment sequence `(val.bits i_p)? + (l.add ib step) + (l.fix.word ib_next)`.
// local
fn xa_word_ziv_split_latch(insts: Vec<Val>, i: i64, n: i64, ip: Val, ib: Val, inext: Val, rem_v: Val, add_v: Val, step: Val, seen_fix: Val, oth: Val, ivs: Val) -> Val {
    if (i >= n) {
        if (al_truthy(&(seen_fix)) && numberp(step) && (step > 0) && (!add_v.is_none()) && pairp(ivs)) {
            let ban = map_put(map_put(map_put(map_put((if rem_v.is_none() { HashMap::new() } else { map_put(HashMap::new(), rem_v, true) }), ip, true), ib, true), add_v, true), inext, true);
            let ov = xa_air_list_to_vec(reverse(oth));
            if al_truthy(&(xa_word_ziv_insts_ref_p(ov, 0, ov.len(), ban))) {
                None
            } else {
                vec![ov, reverse(ivs), step, ban]
            }
        } else {
            None
        }
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let ds = xa_air_inst_dsts(ins);
        let as_ = xa_air_inst_args(ins);
        let dn = (if (pairp(ds) && tail(ds).is_none()) { xa_air_v_dst_name(head(ds)) } else { None });
        if ((op == "l.val.bits") &&
            (!dn.is_none()) &&
            rem_v.is_none() &&
            pairp(as_) &&
            tail(as_).is_none() &&
            al_eq(xa_air_v_op_tag(head(as_)), sym("var")) &&
            (xa_air_v_op_arg1(head(as_)) == ip)) {
            xa_word_ziv_split_latch(insts, al_wrap((i + 1)), n, ip, ib, inext, dn, add_v, step, seen_fix, oth, cons(ins, ivs))
        } else if ((op == "l.add") &&
            (!dn.is_none()) &&
            add_v.is_none() &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            ((xa_air_v_op_arg1(nth(0, as_)) == ib) ||
                ((!rem_v.is_none()) && (xa_air_v_op_arg1(nth(0, as_)) == rem_v))) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i"))) {
            let st = xa_air_v_op_arg1(nth(1, as_));
            if (numberp(st) && (!f64p(st)) && (st >= 8) && (st <= 1048576) && ((st & 7) == 0)) {
                xa_word_ziv_split_latch(insts, al_wrap((i + 1)), n, ip, ib, inext, rem_v, dn, st, seen_fix, oth, cons(ins, ivs))
            } else {
                None
            }
        } else if ((!al_truthy(&(seen_fix))) &&
            (op == "l.fix.word") &&
            (dn == inext) &&
            (!add_v.is_none()) &&
            pairp(as_) &&
            tail(as_).is_none() &&
            al_eq(xa_air_v_op_tag(head(as_)), sym("var")) &&
            (xa_air_v_op_arg1(head(as_)) == add_v) &&
            al_truthy(&(xa_air_opt_kd_attr_true_p(xa_air_inst_attrs(ins), "tag0")))) {
            xa_word_ziv_split_latch(insts, al_wrap((i + 1)), n, ip, ib, inext, rem_v, add_v, step, true, oth, cons(ins, ivs))
        } else {
            xa_word_ziv_split_latch(insts, al_wrap((i + 1)), n, ip, ib, inext, rem_v, add_v, step, seen_fix, cons(ins, oth), ivs)
        }
    }
}

/// Find the index of parameter `nm` in `params`, or -1.
// local
fn xa_word_ziv_param_idx(params: Val, nm: Val, idx: i64) -> Val {
    if params.is_none() {
        -1
    } else if (xa_air_v_param_name(head(params)) == nm) {
        idx
    } else {
        xa_word_ziv_param_idx(tail(params), nm, al_wrap((idx + 1)))
    }
}

/// Replace element `idx` in list `xs` with `val`.
// local
fn xa_word_ziv_list_set(xs: Val, idx: i64, val: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if (idx == 0) {
        xa_rev_prepend(acc, cons(val, tail(xs)))
    } else {
        xa_word_ziv_list_set(tail(xs), al_wrap((idx - 1)), val, cons(head(xs), acc))
    }
}

/// Replace every `(var old)` in `ops` with `(var new)`.
// local
fn xa_word_ziv_subst_ops(ops: Val, old: Val, new: Val, acc: Val) -> Val {
    if ops.is_none() {
        reverse(acc)
    } else {
        let o = head(ops);
        xa_word_ziv_subst_ops(tail(ops), old, new, cons(
            if (al_eq(xa_air_v_op_tag(o), sym("var")) && (xa_air_v_op_arg1(o) == old)) {
                vec![sym("var"), new]
            } else {
                o
            },
            acc
        ))
    }
}

/// Retain only the `"fix"` fact from fact list `fs` (dropping stale `(range ...)`, `"nonzero"`, etc.).
// local
fn xa_word_ziv_keep_fix_facts(fs: Val, acc: Val) -> Val {
    if fs.is_none() {
        reverse(acc)
    } else if ((!pairp(head(fs))) && (head(fs).to_string() == "fix")) {
        xa_word_ziv_keep_fix_facts(tail(fs), cons(head(fs), acc))
    } else {
        xa_word_ziv_keep_fix_facts(tail(fs), acc)
    }
}

/// Replace parameter `pidx` facts with `"fix"`-only facts, leaving all other parameters unchanged.
// local
fn xa_word_ziv_strip_param_range(params: Val, pidx: i64, acc: Val) -> Val {
    if params.is_none() {
        reverse(acc)
    } else {
        let p = head(params);
        let np = if (pidx == 0) {
            {
                let nfs = xa_word_ziv_keep_fix_facts(xa_air_v_param_facts(p), None);
                if nfs.is_none() {
                    vec![xa_air_v_param_name(p), xa_air_v_param_type(p)]
                } else {
                    vec![xa_air_v_param_name(p), xa_air_v_param_type(p), nfs]
                }
            }
        } else {
            p
        };
        xa_word_ziv_strip_param_range(tail(params), al_wrap((pidx - 1)), cons(np, acc))
    }
}

/// Clear stale value facts on shifted IV instructions in `xs`.
// local
fn xa_word_ziv_strip_insts_facts(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        xa_word_ziv_strip_insts_facts(tail(xs), cons(
            xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                xa_air_inst_op(ins),
                xa_air_inst_args(ins),
                None,
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            ),
            acc
        ))
    }
}

/// Find the unique non-latch preheader block `pbid` jumping directly to `hnm` (returns `pbid` or -1).
// local
fn xa_word_ziv_find_pre(blocks: Vec<Val>, b: i64, nb: i64, hnm: Val, lbid: Val, found: Val) -> Val {
    if (b >= nb) {
        found
    } else if (b == lbid) {
        xa_word_ziv_find_pre(blocks, al_wrap((b + 1)), nb, hnm, lbid, found)
    } else {
        let bt = xa_air_blk_term(al_vec_ref(blocks, b));
        let hit = (
            (!bt.is_none()) &&
            (
                (xa_air_term_op(bt).to_string() == "jump") &&
                (
                    pairp(xa_air_term_args(bt)) &&
                    (
                        al_eq(xa_air_v_op_tag(head(xa_air_term_args(bt))), sym("blk-ref")) &&
                        (xa_air_v_op_arg1(head(xa_air_term_args(bt))) == hnm)
                    )
                )
            )
        );
        if al_truthy(&(hit)) {
            if (found >= 0) {
                -1
            } else {
                xa_word_ziv_find_pre(blocks, al_wrap((b + 1)), nb, hnm, lbid, b)
            }
        } else {
            xa_word_ziv_find_pre(blocks, al_wrap((b + 1)), nb, hnm, lbid, found)
        }
    }
}

/// Last element of a non-empty list.
// local
fn xa_word_ziv_last(xs: Val) -> Val {
    if tail(xs).is_none() {
        head(xs)
    } else {
        xa_word_ziv_last(tail(xs))
    }
}

/// Convert vector slice.
// local
fn xa_word_ziv_v2l(v: Vec<Val>, i: i64, n: i64, acc: Val) -> Val {
    if (i >= n) {
        reverse(acc)
    } else {
        xa_word_ziv_v2l(v, al_wrap((i + 1)), n, cons(al_vec_ref(v, i), acc))
    }
}

/// Build the transformed preheader, header, latch, and optional exit trampoline for a matched zero-IV loop.
// local
fn xa_word_loop_zero_iv_build(blocks: Val, nb: Val, hbid: Val, pbid: Val, lbid: Val, hblk: Val, pblk: Val, lblk: Val, ip: Val, pidx: Val, c0: Val, lim: Val, d1: Val, i0: Val, i1: Val, ta: Val, tref: Val, fref: Val, pargs: Val, sp: Val, valtbl: Val, blkidx: Val, bm: Val, extra: Val, used: Val) -> Val {
    let sfx = concat("_", number_to_string(hbid));
    let hnm = xa_air_blk_name(hblk);
    let ht = xa_air_blk_term(hblk);
    let pt = xa_air_blk_term(pblk);
    let lt = xa_air_blk_term(lblk);
    let vn = xa_air_opt_licm_fresh("_ziv_v", sfx, 0, valtbl, used);
    let u1 = map_put(used, vn, true);
    let v_ins = xa_air_mk_inst(
        vec![vec![vn, "val"]],
        "l.fix.word",
        vec![vec![sym("imm-i"), al_wrap((c0 - lim))]],
        None,
        None,
        vec![vec!["tag0", true]]
    );
    let pi = xa_air_blk_insts(pblk);
    let npi = xa_air_list_to_vec(xa_append_fast(xa_word_ziv_v2l(pi, 0, pi.len(), None), vec![v_ins]));
    let npt = xa_air_mk_term(
        "jump",
        vec![vec![sym("blk-ref"), hnm, xa_word_ziv_list_set(pargs, pidx, vec![sym("var"), vn], None)]],
        xa_air_term_src(pt),
        xa_air_term_attrs(pt)
    );
    let npblk = xa_air_mk_blk(
        xa_air_blk_id(pblk),
        xa_air_blk_name(pblk),
        xa_air_blk_params(pblk),
        npi,
        npt,
        xa_air_blk_attrs(pblk)
    );
    let ib = xa_air_v_dst_name(head(xa_air_inst_dsts(i0)));
    let ni0 = xa_air_mk_inst(
        xa_air_inst_dsts(i0),
        xa_air_inst_op(i0),
        xa_air_inst_args(i0),
        None,
        xa_air_inst_src(i0),
        xa_air_inst_attrs(i0)
    );
    let nhi = vec![
        ni0,
        xa_air_mk_inst(
            d1,
            "l.lt",
            vec![vec![sym("var"), ib], vec![sym("imm-i"), 0]],
            None,
            xa_air_inst_src(i1),
            xa_air_inst_attrs(i1)
        )
    ];
    let fargs = xa_air_v_op_arg2(fref);
    let need_ex = xa_word_ziv_ops_ref_p(fargs, map_put(HashMap::new(), ip, true));
    let ex_nm = (if al_truthy(&(need_ex)) { xa_air_opt_licm_fresh("_ziv_ex", sfx, 0, blkidx, u1) } else { "" });
    let u2 = (if al_truthy(&(need_ex)) { map_put(u1, ex_nm, true) } else { u1 });
    let xb = (if al_truthy(&(need_ex)) { xa_air_opt_licm_fresh("_ziv_xb", sfx, 0, valtbl, u2) } else { "" });
    let u3 = (if al_truthy(&(need_ex)) { map_put(u2, xb, true) } else { u2 });
    let xr = (if al_truthy(&(need_ex)) { xa_air_opt_licm_fresh("_ziv_xr", sfx, 0, valtbl, u3) } else { "" });
    let u4 = (if al_truthy(&(need_ex)) { map_put(u3, xr, true) } else { u3 });
    let xv = (if al_truthy(&(need_ex)) { xa_air_opt_licm_fresh("_ziv_xv", sfx, 0, valtbl, u4) } else { "" });
    let u5 = (if al_truthy(&(need_ex)) { map_put(u4, xv, true) } else { u4 });
    let ex_blk = if al_truthy(&(need_ex)) {
        {
            let ei0 = xa_air_mk_inst(vec![vec![xb, "i64"]], "l.val.bits", vec![vec![sym("var"), ip]], None, None, None);
            let ei1 = xa_air_mk_inst(
                vec![vec![xr, "i64"]],
                "l.add",
                vec![vec![sym("var"), xb], vec![sym("imm-i"), lim]],
                None,
                None,
                None
            );
            let ei2 = xa_air_mk_inst(
                vec![vec![xv, "val"]],
                "l.fix.word",
                vec![vec![sym("var"), xr]],
                None,
                None,
                vec![vec!["tag0", true]]
            );
            let et = xa_air_mk_term(
                "jump",
                vec![vec![sym("blk-ref"), xa_air_v_op_arg1(fref), xa_word_ziv_subst_ops(fargs, ip, xv, None)]],
                None,
                None
            );
            xa_air_mk_blk(
                al_wrap((nb + xa_list_len(extra))),
                ex_nm,
                None,
                vec![ei0, ei1, ei2],
                et,
                vec!["cold"]
            )
        }
    } else {
        None
    };
    let nht = if al_truthy(&(need_ex)) {
        xa_air_mk_term(
            "br",
            vec![nth(0, ta), tref, vec![sym("blk-ref"), ex_nm, None]],
            xa_air_term_src(ht),
            xa_air_term_attrs(ht)
        )
    } else {
        ht
    };
    let nhblk = xa_air_mk_blk(
        xa_air_blk_id(hblk),
        hnm,
        xa_word_ziv_strip_param_range(xa_air_blk_params(hblk), pidx, None),
        nhi,
        nht,
        xa_air_blk_attrs(hblk)
    );
    let ov = nth(0, sp);
    let nli = xa_air_list_to_vec(
        xa_append_fast(
            xa_word_ziv_v2l(ov, 0, ov.len(), None),
            xa_word_ziv_strip_insts_facts(nth(1, sp), None)
        )
    );
    let nlblk = xa_air_mk_blk(
        xa_air_blk_id(lblk),
        xa_air_blk_name(lblk),
        xa_air_blk_params(lblk),
        nli,
        lt,
        xa_air_blk_attrs(lblk)
    );
    let bm1 = map_put(map_put(map_put(bm, pbid, npblk), hbid, nhblk), lbid, nlblk);
    vec![bm1, (if ex_blk.is_none() { extra } else { cons(ex_blk, extra) }), u5]
}

/// Shift pure trip-counter loop IVs.
// local
fn xa_word_loop_zero_iv_try(blocks: Vec<Val>, nb: i64, hbid: i64, blkidx: Val, valtbl: Val, in_cnt: Val, fconsts: Val, bm: Val, extra: Val, used: Val) -> Val {
    let hblk = al_vec_ref(blocks, hbid);
    let hnm = xa_air_blk_name(hblk);
    let hi = xa_air_blk_insts(hblk);
    let ht = xa_air_blk_term(hblk);
    if (!((hbid > 0) &&
        (in_cnt.get(hbid) == 2) &&
        (hi.len() == 2) &&
        (!ht.is_none()) &&
        (xa_air_term_op(ht).to_string() == "br") &&
        (xa_list_len(xa_air_term_args(ht)) == 3))) {
        None
    } else {
        let i0 = hi[0];
        let i1 = hi[1];
        let d0 = xa_air_inst_dsts(i0);
        let a0 = xa_air_inst_args(i0);
        let d1 = xa_air_inst_dsts(i1);
        let a1 = xa_air_inst_args(i1);
        let ta = xa_air_term_args(ht);
        let tref = nth(1, ta);
        let fref = nth(2, ta);
        if (!((xa_air_inst_op(i0).to_string() == "l.val.bits") &&
            pairp(d0) &&
            tail(d0).is_none() &&
            pairp(a0) &&
            tail(a0).is_none() &&
            al_eq(xa_air_v_op_tag(head(a0)), sym("var")) &&
            (xa_air_inst_op(i1).to_string() == "l.lt") &&
            pairp(d1) &&
            tail(d1).is_none() &&
            (xa_list_len(a1) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, a1)), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, a1)) == xa_air_v_dst_name(head(d0))) &&
            al_eq(xa_air_v_op_tag(nth(1, a1)), sym("imm-i")) &&
            al_eq(xa_air_v_op_tag(nth(0, ta)), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, ta)) == xa_air_v_dst_name(head(d1))) &&
            al_eq(xa_air_v_op_tag(tref), sym("blk-ref")) &&
            xa_air_v_op_arg2(tref).is_none() &&
            al_eq(xa_air_v_op_tag(fref), sym("blk-ref")))) {
            None
        } else {
            let ip = xa_air_v_op_arg1(head(a0));
            let ib = xa_air_v_dst_name(head(d0));
            let lim = xa_air_v_op_arg1(nth(1, a1));
            let pidx = xa_word_ziv_param_idx(xa_air_blk_params(hblk), ip, 0);
            let tbid = blkidx.get(xa_air_v_op_arg1(tref));
            if (!(numberp(lim) &&
                (!f64p(lim)) &&
                (lim >= 8) &&
                (lim <= 1152921504606846968) &&
                ((lim & 7) == 0) &&
                (pidx >= 0) &&
                ((xa_air_v_param_type(nth(pidx, xa_air_blk_params(hblk)))).to_string() == "val") &&
                numberp(tbid) &&
                (!(tbid == hbid)))) {
                None
            } else {
                let ch = xa_word_loop_pair_chain(tbid, blocks, blkidx, in_cnt, hnm, None, HashMap::new(), 8);
                if (ch.is_none() || head(ch).is_none()) {
                    None
                } else {
                    let cids = head(ch);
                    let lbid = xa_word_ziv_last(cids);
                    let pbid = xa_word_ziv_find_pre(blocks, 0, nb, hnm, lbid, -1);
                    if ((pbid < 0) || bm.contains_key(pbid) || bm.contains_key(hbid) || bm.contains_key(lbid)) {
                        None
                    } else {
                        let pblk = al_vec_ref(blocks, pbid);
                        let pt = xa_air_blk_term(pblk);
                        let pargs = xa_air_v_op_arg2(head(xa_air_term_args(pt)));
                        let init_op = nth(pidx, pargs);
                        let c0 = if al_eq(xa_air_v_op_tag(init_op), sym("var")) {
                            fconsts.get(xa_air_v_op_arg1(init_op))
                        } else {
                            None
                        };
                        let lblk = al_vec_ref(blocks, lbid);
                        let lt = xa_air_blk_term(lblk);
                        let largs = xa_air_v_op_arg2(head(xa_air_term_args(lt)));
                        let next_op = nth(pidx, largs);
                        if (!(numberp(c0) && al_eq(xa_air_v_op_tag(next_op), sym("var")))) {
                            None
                        } else {
                            let inext = xa_air_v_op_arg1(next_op);
                            let sp = xa_word_ziv_split_latch(xa_air_blk_insts(lblk), 0, xa_air_blk_insts(lblk).len(), ip, ib, inext, None, None, 0, None, None, None);
                            let skip_m = map_put(map_put(HashMap::new(), hbid, true), lbid, true);
                            if (sp.is_none() ||
                                al_truthy(&(xa_word_ziv_other_ref_p(blocks, 0, nb, skip_m, nth(3, sp)))) ||
                                al_truthy(&(xa_word_ziv_ops_ref_p(xa_air_v_op_arg2(fref), map_put(HashMap::new(), ib, true)))) ||
                                al_truthy(&(xa_word_ziv_ops_ref_p(xa_word_ziv_list_set(largs, pidx, vec![sym("imm-i"), 0], None), nth(3, sp))))) {
                                None
                            } else {
                                xa_word_loop_zero_iv_build(blocks, nb, hbid, pbid, lbid, hblk, pblk, lblk, ip, pidx, c0, lim, d1, i0, i1, ta, tref, fref, pargs, sp, valtbl, blkidx, bm, extra, used)
                            }
                        }
                    }
                }
            }
        }
    }
}

/// Scan blocks `b..nb-1`, shifting eligible pure counted-loop IVs to zero-based `rem = i - L`.
// local
fn xa_word_loop_zero_iv_scan(blocks: Vec<Val>, b: i64, nb: i64, blkidx: Val, valtbl: Val, in_cnt: Val, fconsts: Val, bm: Val, extra: Val, used: Val) -> Val {
    if (b >= nb) {
        cons(bm, extra)
    } else {
        let r = xa_word_loop_zero_iv_try(blocks, nb, b, blkidx, valtbl, in_cnt, fconsts, bm, extra, used);
        if r.is_none() {
            xa_word_loop_zero_iv_scan(blocks, al_wrap((b + 1)), nb, blkidx, valtbl, in_cnt, fconsts, bm, extra, used)
        } else {
            xa_word_loop_zero_iv_scan(blocks, al_wrap((b + 1)), nb, blkidx, valtbl, in_cnt, fconsts, nth(0, r), nth(1, r), nth(2, r))
        }
    }
}

/// Function-level driver applying zero-based trip-counter IV shifting across `fn`.
// local
fn xa_word_loop_zero_iv_fn(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    let blkidx = xa_air_fn_blkidx(fn_);
    let valtbl = xa_air_fn_valtbl(fn_);
    let sc = xa_word_l_unroll_scan_lm(blocks, 0, nb, blkidx, HashMap::new(), map_put(HashMap::new(), 0, 1));
    let fc = xa_word_ziv_fix_consts(blocks, 0, nb, HashMap::new());
    let r = xa_word_loop_zero_iv_scan(blocks, 0, nb, blkidx, valtbl, tail(sc), fc, HashMap::new(), None, HashMap::new());
    if (head(r).len() == 0) {
        fn_
    } else {
        let bl0 = xa_air_opt_h_merge_blks(blocks, 0, nb, head(r), None);
        let bl1 = if tail(r).is_none() {
            bl0
        } else {
            xa_air_list_to_vec(xa_append_fast(xa_word_ziv_v2l(bl0, 0, bl0.len(), None), reverse(tail(r))))
        };
        xa_air_opt_rebuild_fn(fn_, bl1)
    }
}

/// Public post-loop-pass cleanup driver called at the end of `xa-air-opt-loop-fn`, verified by `xa-air-opt-loop-fn-ok-p`.
pub fn xa_word_loop_post_opt(fn_: Val) -> Val {
    let out = xa_word_loop_zero_iv_fn(xa_word_loop_remat_iv_fn(xa_air_opt_licm_fn(xa_word_loop_pair_add_k_fn(xa_word_loop_post_iter(fn_, 4)))));
    if al_truthy(&(xa_air_opt_loop_fn_ok_p(out))) {
        out
    } else {
        fn_
    }
}

/// Helper for `xa-word-loop-post-selftest`: parse one single-function AIR-L module, run `fn-op`, and return printed IR.
// local
fn xa_word_loop_st_run(src: Val, use_bce: Val) -> Val {
    let pr = xa_air_parse_str(src);
    if (!al_truthy(&(head(pr)))) {
        ""
    } else {
        let fn0 = head(xa_air_mod_funcs(tail(pr)));
        let out = (if al_truthy(&(use_bce)) { xa_word_l_bce_sar_fn(fn0) } else { xa_word_loop_post_opt(fn0) });
        xa_air_print_fn(out)
    }
}

/// Soundness self-test for zero-IV, unroll/BCE sar folding (`in-cnt[0] = 1`, `seen-fix`, `largs` ban) and `mv-exact`.
pub fn xa_word_loop_post_selftest() -> Val {
    let z1 = xa_word_loop_st_run("(air-module m (func f ((i val (fix)) (m i64)) -> (i64) (attrs (effects div) loop-opt)\n                  (block entry ((i val (fix)) (m i64)) (= (ib i64) (l.val.bits i)) (= (c b1) (l.lt ib (i 80))) (br c latch done))\n                  (block latch () (= (ib2 i64) (l.add ib (i 8))) (= (inext val) (l.fix.word ib2) (attr tag0 t))\n                    (= (m2 i64) (l.add m (i 1))) (jump entry inext m2))\n                  (block done () (= (c2 b1) (l.eq m (i 0))) (br c2 pre retblk))\n                  (block pre () (= (z val) (h.const (i 0)) (facts fix)) (jump entry z (i 1)))\n                  (block retblk () (ret m))))", None);
    let z2 = xa_word_loop_st_run("(air-module m (func f () -> (i64) (attrs (effects div) loop-opt)\n                  (block entry () (= (z val) (h.const (i 0)) (facts fix)) (jump hdr z (i 0)))\n                  (block hdr ((ip val (fix)) (k i64)) (= (ib i64) (l.val.bits ip)) (= (c b1) (l.lt ib (i 80))) (br c latch done))\n                  (block latch () (= (ib2 i64) (l.add ib (i 8))) (= (inext val) (l.fix.word ib2) (attr tag0 t)) (jump hdr inext ib2))\n                  (block done () (ret k))))", None);
    let z3 = xa_word_loop_st_run("(air-module m (func f () -> (i64) (attrs (effects div) loop-opt)\n                  (block entry () (= (z val) (h.const (i 0)) (facts fix)) (= (c1 val) (h.const (i 10)) (facts fix)) (jump hdr z (i 0)))\n                  (block hdr ((ip val (fix)) (k i64)) (= (ib i64) (l.val.bits ip)) (= (c b1) (l.lt ib (i 80))) (br c latch done))\n                  (block latch () (= (ib2 i64) (l.add ib (i 8))) (jump hdr c1 ib2))\n                  (block done () (ret k))))", None);
    let zp = xa_word_loop_st_run("(air-module m (func f () -> (i64) (attrs (effects div) loop-opt)\n                  (block entry () (= (z val) (h.const (i 0)) (facts fix)) (jump hdr z (i 1)))\n                  (block hdr ((ip val (fix)) (acc i64)) (= (ib i64) (l.val.bits ip)) (= (c b1) (l.lt ib (i 80))) (br c latch done))\n                  (block latch () (= (ib2 i64) (l.add ib (i 8))) (= (inext val) (l.fix.word ib2) (attr tag0 t))\n                    (= (acc2 i64) (l.add acc (i 13))) (jump hdr inext acc2))\n                  (block done () (ret acc))))", None);
    let u1 = xa_word_loop_st_run("(air-module m (func f ((lim i64) (x i64)) -> (i64) (attrs (effects div) loop-opt)\n                  (block entry ((lim i64) (x i64)) (= (lv i64) (l.sub lim (i 16))) (= (c b1) (l.lt x lv)) (br c body done))\n                  (block body () (= (i0 i64) (l.sar x (i 3))) (= (x16 i64) (l.add x (i 16))) (= (i1 i64) (l.sar x16 (i 3)))\n                    (= (d i64) (l.sub i1 i0)) (= (g b1) (l.lt lv lim)) (br g (entry lim d) (done2 d)))\n                  (block done () (ret (i 0))) (block done2 ((r i64)) (ret r))))", None);
    let b1 = xa_word_loop_st_run("(air-module m (func f ((lim i64) (x i64)) -> (i64) (attrs (effects div) loop-opt)\n                  (block entry ((lim i64) (x i64)) (= (c b1) (l.lt x lim)) (br c body done))\n                  (block body () (= (i0 i64) (l.sar x (i 3))) (= (x16 i64) (l.add x (i 16))) (= (i1 i64) (l.sar x16 (i 3)))\n                    (= (d i64) (l.sub i1 i0)) (jump entry lim d))\n                  (block done () (= (lc i64) (l.add lim (i 16))) (= (g b1) (l.gt lc lim)) (br g (entry lim x) retblk))\n                  (block retblk () (ret x))))", true);
    let mp = xa_air_parse_str("(air-module m\n                  (func g ((x val)) -> (val val) (attrs noinline (effects div))\n                    (block entry ((x val)) (= (c val) (h.const (i 1))) (ret x c)))\n                  (func mid ((x val)) -> (val val) (attrs (effects div))\n                    (block entry ((x val)) (= (k b1) (h.null? x)) (br k fast slow))\n                    (block fast () (= (c val) (h.const (i 2))) (ret x c))\n                    (block slow () (tailcall (sym g) x)))\n                  (func top ((x val)) -> (val) (attrs (effects div))\n                    (block entry ((x val)) (= ((a val) (b val)) (call (sym mid) x) (attr mv-exact t)) (ret b))))");
    let mo = (if al_truthy(&(head(mp))) { xa_air_opt_h_mod(tail(mp)) } else { cons(None, None) });
    let mt = (if al_truthy(&(head(mo))) { xa_air_print_fn(nth(2, xa_air_mod_funcs(tail(mo)))) } else { "" });
    (
        (string_find(z1, "(l.lt ib (i 80))", 0) >= 0) &&
        (
            (string_find(z2, "(l.lt ib (i 80))", 0) >= 0) &&
            (
                (string_find(z3, "(l.lt ib (i 80))", 0) >= 0) &&
                (
                    (string_find(zp, "(l.lt ib (i 0))", 0) >= 0) &&
                    (
                        (string_find(u1, "(l.sar x16 (i 3))", 0) >= 0) &&
                        (
                            (string_find(b1, "(l.sar x16 (i 3))", 0) >= 0) &&
                            ((string_find(mt, "(call (sym g)", 0) >= 0) && (string_find(mt, "(attr mv-exact t)", 0) >= 0))
                        )
                    )
                )
            )
        )
    )
}

/// True when a static `f64` data payload represents exact IEEE-754 `+0.0` (never `-0.0` or non-zero).
// local
fn xa_air_opt_h_f64_pos_zero_p(payload: Val) -> Val {
    if f64p(payload) {
        ((payload == 0.0) && (f64_to_str(payload) == "0.0"))
    } else if stringp(payload) {
        ((payload == "0.0") || ((payload == "0") || (payload == "+0.0")))
    } else {
        None
    }
}

/// Records extra static-data metadata (`literal-vecs` and exact `+0.0` `f64-zeros`) into `data-kinds`.
// local
fn xa_air_opt_h_dk_extra(next: Val, acc: Val, name: Val, kind: Val, payload: Val) -> Val {
    if ((kind == "vec") && vecp(payload)) {
        let old = acc.get(sym("literal-vecs"));
        map_put(next, sym("literal-vecs"), map_put((if old.is_none() { HashMap::new() } else { old }), name, payload))
    } else if ((kind == "f64") && al_truthy(&(xa_air_opt_h_f64_pos_zero_p(payload)))) {
        let old = acc.get(sym("f64-zeros"));
        map_put(next, sym("f64-zeros"), map_put((if old.is_none() { HashMap::new() } else { old }), name, true))
    } else {
        next
    }
}

/// Indexes static data kinds for cloning, boxed literal payloads, `+0.0` labels, and symbol escapes (`'data-esc`).
pub fn xa_air_opt_h_inline_build_data_kinds(data_list: Val, acc: Val) -> Val {
    if data_list.is_none() {
        acc
    } else {
        let d = head(data_list);
        let name = (nth(0, d)).to_string();
        let kind = (nth(1, d)).to_string();
        let payload = nth(2, d);
        let acc0 = if acc.get(sym("data-esc")).is_none() {
            map_put(acc, sym("data-esc"), xa_air_ipa2_scan_data(data_list, HashMap::new()))
        } else {
            acc
        };
        let next = map_put(acc0, name, kind);
        xa_air_opt_h_inline_build_data_kinds(tail(data_list), xa_air_opt_h_dk_extra(next, acc0, name, kind, payload))
    }
}

/// Stamps `(attr f64-zero t)` onto `(h.const (data lbl))` instructions whose label is in `f0m`.
// local
fn xa_air_opt_h_stamp_f0_insts(insts: Vec<Val>, i: i64, n: i64, f0m: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        cons((if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { insts }), chg)
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins);
        let opstr = (if stringp(op) { op } else { op.to_string() });
        let args = xa_air_inst_args(ins);
        let attrs = xa_air_inst_attrs(ins);
        let hit = (
            (opstr == "h.const") &&
            (
                pairp(args) &&
                (
                    al_eq(xa_air_v_op_tag(head(args)), sym("imm-data")) &&
                    (
                        f0m.contains_key(xa_air_v_op_arg1(head(args)).to_string()) &&
                        (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "f64-zero")))))
                    )
                )
            )
        );
        let ins1 = if al_truthy(&(hit)) {
            xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                op,
                args,
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                cons(vec!["f64-zero", true], attrs)
            )
        } else {
            ins
        };
        let nacc = (if al_truthy(&(chg)) { cons(ins1, acc) } else { (if al_truthy(&(hit)) { cons(ins1, xa_air_opt_gvn_prefix(insts, 0, i, None)) } else { None }) });
        xa_air_opt_h_stamp_f0_insts(insts, al_wrap((i + 1)), n, f0m, nacc, (if al_truthy(&(chg)) { chg } else { hit }))
    }
}

/// Applies `xa-air-opt-h-stamp-f0-insts` across blocks `b..nb-1`, returning `(blocks . changed)`.
// local
fn xa_air_opt_h_stamp_f0_blks(blocks: Vec<Val>, b: i64, nb: i64, f0m: Val, acc: Val, chg: Val) -> Val {
    if (b >= nb) {
        cons((if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { blocks }), chg)
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let r = xa_air_opt_h_stamp_f0_insts(insts, 0, insts.len(), f0m, None, None);
        let nblk = if al_truthy(&(tail(r))) {
            xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                head(r),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            )
        } else {
            blk
        };
        xa_air_opt_h_stamp_f0_blks(blocks, al_wrap((b + 1)), nb, f0m, cons(nblk, acc), (if al_truthy(&(chg)) { chg } else { tail(r) }))
    }
}

/// Stamps verified `+0.0` data attributes on `loop-opt` functions for branchless `fabs` shadow-box soundness.
// local
fn xa_air_opt_h_stamp_f0_fns(funcs: Val, orig: Val, f0m: Val, acc: Val, chg: Val) -> Val {
    if funcs.is_none() {
        if al_truthy(&(chg)) {
            reverse(acc)
        } else {
            orig
        }
    } else {
        let fn_ = head(funcs);
        let ok = if al_truthy(&(xa_air_opt_licm_tag_p(xa_air_fn_attrs(fn_), "loop-opt"))) {
            (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(fn_), "h-final")))))
        } else {
            None
        };
        let r = if al_truthy(&(ok)) {
            xa_air_opt_h_stamp_f0_blks(xa_air_fn_blocks(fn_), 0, xa_air_fn_blocks(fn_).len(), f0m, None, None)
        } else {
            None
        };
        let fchg = (if (!r.is_none()) { tail(r) } else { None });
        let nfn = if al_truthy(&(fchg)) {
            xa_air_opt_rebuild_fn_bi(fn_, head(r), xa_air_fn_blkidx(fn_))
        } else {
            fn_
        };
        xa_air_opt_h_stamp_f0_fns(tail(funcs), orig, f0m, cons(nfn, acc), (if al_truthy(&(chg)) { chg } else { fchg }))
    }
}

/// Runs `-O2` multi-value return-slot fact stamping and exact `+0.0` `f64` data tagging with zero `-O1` allocation.
pub fn xa_air_opt_h_mv_stamp_fns_dk(funcs: Val, data_kinds: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_par_any_loop_opt_p(funcs)))) {
        funcs
    } else {
        let f1 = xa_air_opt_h_mv_stamp_fns(funcs);
        let f0m = (if mapp(data_kinds) { data_kinds.get(sym("f64-zeros")) } else { None });
        if (f0m.is_none() || (f0m.len() == 0)) {
            f1
        } else {
            xa_air_opt_h_stamp_f0_fns(f1, f1, f0m, None, None)
        }
    }
}

/// ---------------------------------------------------------------------------- Bit-Exact `(l.sar x (i 3))`.
pub fn xa_air_s3_inst_uw(op: Val, as_: Val, uw_m: Val, valtbl: Val) -> i64 {
    if ((op == "l.ctz") || (op == "l.clz") || (op == "l.popcnt")) {
        7
    } else if ((op == "l.zext") &&
        pairp(as_) &&
        pairp(tail(as_)) &&
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))) {
        let st = xa_air_v_val_type(xa_air_v_op_arg1(nth(1, as_)), valtbl);
        if al_truthy(&(xa_air_v_type_is_p(st, "i8"))) {
            8
        } else if al_truthy(&(xa_air_v_type_is_p(st, "i16"))) {
            16
        } else if al_truthy(&(xa_air_v_type_is_p(st, "i32"))) {
            32
        } else {
            64
        }
    } else if ((op == "l.shr") &&
        pairp(as_) &&
        pairp(tail(as_)) &&
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i"))) {
        let k = xa_air_v_op_arg1(nth(1, as_));
        if (al_truthy(&(xa_air_s3_fixnum_p(k))) && (k >= 1) && (k <= 63)) {
            al_wrap((64 - k))
        } else {
            64
        }
    } else if ((op == "l.and") &&
        pairp(as_) &&
        pairp(tail(as_)) &&
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i"))) {
        let m = xa_air_v_op_arg1(nth(1, as_));
        if ((!numberp(m)) || f64p(m) || (m < 0)) {
            64
        } else if (m <= 255) {
            8
        } else if (m <= 65535) {
            16
        } else if (m <= 4294967295) {
            32
        } else if (m <= 1152921504606846975) {
            60
        } else {
            64
        }
    } else if (((op == "l.or") || (op == "l.xor")) &&
        pairp(as_) &&
        pairp(tail(as_)) &&
        al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))) {
        let u0 = uw_m.get(xa_air_v_op_arg1(nth(0, as_)));
        let u1 = uw_m.get(xa_air_v_op_arg1(nth(1, as_)));
        let w0 = (if ((!u0.is_none()) && (u0 >= 0) && (u0 <= 64)) { u0 } else { 64 });
        let w1 = (if ((!u1.is_none()) && (u1 >= 0) && (u1 <= 64)) { u1 } else { 64 });
        if (w0 > w1) {
            w0
        } else {
            w1
        }
    } else if ((op == "l.shl") &&
        pairp(as_) &&
        pairp(tail(as_)) &&
        al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i"))) {
        let k = xa_air_v_op_arg1(nth(1, as_));
        let u0 = uw_m.get(xa_air_v_op_arg1(nth(0, as_)));
        let w0 = (if ((!u0.is_none()) && (u0 >= 0) && (u0 <= 64)) { u0 } else { 64 });
        if (al_truthy(&(xa_air_s3_fixnum_p(k))) && (k >= 0) && (k <= 63) && (al_wrap((w0 + k)) < 64)) {
            al_wrap((w0 + k))
        } else {
            64
        }
    } else {
        64
    }
}

/// True when `(l.sar (l.shl v (i 3)) (i 3)) === v` for all values of `v` (signed or unsigned <= 60 bits).
pub fn xa_air_s3_fits60_p(v: Val, def_m: Val, uw_m: Val, valtbl: Val) -> Val {
    let u = uw_m.get(v);
    if ((!u.is_none()) && (u >= 0) && (u <= 60)) {
        true
    } else {
        {
            let ins = def_m.get(v);
            if ins.is_none() {
                None
            } else {
                let op = xa_air_inst_op(ins).to_string();
                let as_ = xa_air_inst_args(ins);
                al_or(
                    if (op == "l.sext") {
                        if pairp(as_) {
                            if pairp(tail(as_)) {
                                if al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) {
                                    {
                                        let st = xa_air_v_val_type(xa_air_v_op_arg1(nth(1, as_)), valtbl);
                                        al_or(
                                            xa_air_v_type_is_p(st, "i32"),
                                            || al_or(xa_air_v_type_is_p(st, "i16"), || xa_air_v_type_is_p(st, "i8"))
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
                    },
                    || if (op == "l.sar") {
                        if pairp(as_) {
                            if pairp(tail(as_)) {
                                if al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) {
                                    {
                                        let k = xa_air_v_op_arg1(nth(1, as_));
                                        (if al_truthy(&(xa_air_s3_fixnum_p(k))) { ((k >= 3) && (k <= 63)) } else { None })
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
        }
    }
}

/// Rewrite `(l.sar v (i 3))` in one block using intra-block `def-m`/`uw-m`.
pub fn xa_air_s3_try_rw(v: Val, def_m: Val, uw_m: Val, valtbl: Val) -> Val {
    let ins = def_m.get(v);
    if ins.is_none() {
        None
    } else {
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        if ((op == "l.shl") &&
            pairp(as_) &&
            pairp(tail(as_)) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i"))) {
            let x = xa_air_v_op_arg1(nth(0, as_));
            let k = xa_air_v_op_arg1(nth(1, as_));
            let ux = uw_m.get(x);
            let wx = (if ((!ux.is_none()) && (ux >= 0) && (ux <= 64)) { ux } else { 64 });
            if ((k == 3) && al_truthy(&(xa_air_s3_fits60_p(x, def_m, uw_m, valtbl)))) {
                vec![sym("copy"), x]
            } else if (al_truthy(&(xa_air_s3_fixnum_p(k))) && (k > 3) && (k <= 60) && (al_wrap((wx + k)) <= 63)) {
                vec![sym("shl"), x, al_wrap((k - 3))]
            } else {
                None
            }
        } else {
            None
        }
    }
}

// local
fn xa_air_s3_rw_insts(insts: Vec<Val>, i: i64, n: i64, def_m: Val, uw_m: Val, valtbl: Val, pfx: Val, sub_m: Val, taken: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        vec![(if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { insts }), chg, taken, sub_m]
    } else {
        let orig = al_vec_ref(insts, i);
        let ins = if (sub_m.len() == 0) {
            orig
        } else {
            xa_air_mk_inst(
                xa_air_inst_dsts(orig),
                xa_air_inst_op(orig),
                xa_air_opt_subst_ops(xa_air_inst_args(orig), sub_m, None),
                xa_air_inst_facts(orig),
                xa_air_inst_src(orig),
                xa_air_inst_attrs(orig)
            )
        };
        let sub_c = (if al_truthy(&(chg)) { chg } else { (!(al_eq(orig, ins))) });
        let op = xa_air_inst_op(ins).to_string();
        let ds = xa_air_inst_dsts(ins);
        let as_ = xa_air_inst_args(ins);
        let one = (pairp(ds) && (tail(ds).is_none() && (xa_air_v_dst_type(head(ds)).to_string() == "i64")));
        let d0 = (if al_truthy(&(one)) { xa_air_v_dst_name(head(ds)) } else { None });
        let is_sar3 = if al_truthy(&(one)) {
            (
                (op == "l.sar") &&
                (
                    pairp(as_) &&
                    (
                        pairp(tail(as_)) &&
                        (
                            tail(tail(as_)).is_none() &&
                            (
                                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                                (al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) && (xa_air_v_op_arg1(nth(1, as_)) == 3))
                            )
                        )
                    )
                )
            )
        } else {
            None
        };
        let r0 = if al_truthy(&(is_sar3)) {
            xa_air_s3_try_op(nth(0, as_), def_m, uw_m, valtbl, 2)
        } else {
            None
        };
        let base_acc = (if al_truthy(&(chg)) { acc } else { xa_air_opt_gvn_prefix(insts, 0, i, None) });
        let cr = if (!r0.is_none()) {
            None
        } else {
            xa_air_s3_try_cmp(
                ins,
                op,
                ds,
                as_,
                def_m,
                uw_m,
                valtbl,
                concat(pfx, number_to_string(i)),
                taken,
                base_acc
            )
        };
        if ((!r0.is_none()) && al_eq(head(r0), sym("copy"))) {
            let xn = nth(1, r0);
            let nins = xa_air_mk_inst(
                ds,
                "l.add",
                vec![vec![sym("var"), xn], vec![sym("imm-i"), 0]],
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            );
            let ux = uw_m.get(xn);
            xa_air_s3_rw_insts(insts, al_wrap((i + 1)), n, map_put(def_m, d0, nins), (if ux.is_none() { uw_m } else { map_put(uw_m, d0, ux) }), valtbl, pfx, map_put(sub_m, d0, vec![sym("var"), xn]), taken, cons(nins, base_acc), true)
        } else if ((!r0.is_none()) && al_eq(head(r0), sym("shl"))) {
            let nins = xa_air_mk_inst(
                ds,
                "l.shl",
                vec![vec![sym("var"), nth(1, r0)], vec![sym("imm-i"), nth(2, r0)]],
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            );
            let nw = xa_air_s3_inst_uw("l.shl", xa_air_inst_args(nins), uw_m, valtbl);
            xa_air_s3_rw_insts(insts, al_wrap((i + 1)), n, map_put(def_m, d0, nins), (if (nw < 64) { map_put(uw_m, d0, nw) } else { uw_m }), valtbl, pfx, sub_m, taken, cons(nins, base_acc), true)
        } else if ((!r0.is_none()) && al_eq(head(r0), sym("bw"))) {
            let ipfx = concat(pfx, number_to_string(i));
            let ea = xa_air_s3_emit_r(nth(2, r0), concat(ipfx, "a"), valtbl, taken, base_acc);
            let eb = xa_air_s3_emit_r(nth(3, r0), concat(ipfx, "b"), valtbl, nth(2, ea), nth(1, ea));
            let nins = xa_air_mk_inst(
                ds,
                nth(1, r0),
                vec![nth(0, ea), nth(0, eb)],
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            );
            xa_air_s3_rw_insts(insts, al_wrap((i + 1)), n, map_put(def_m, d0, nins), uw_m, valtbl, pfx, sub_m, nth(2, eb), cons(nins, nth(1, eb)), true)
        } else if (!cr.is_none()) {
            xa_air_s3_rw_insts(insts, al_wrap((i + 1)), n, def_m, uw_m, valtbl, pfx, sub_m, nth(1, cr), nth(0, cr), true)
        } else {
            xa_air_s3_rw_insts(insts, al_wrap((i + 1)), n, def_m, uw_m, valtbl, pfx, sub_m, taken, (if al_truthy(&(chg)) { cons(ins, acc) } else { (if al_truthy(&(sub_c)) { cons(ins, base_acc) } else { None }) }), sub_c)
        }
    }
}

// local
fn xa_air_s3_rw_blks(blocks: Vec<Val>, b: i64, nb: i64, def_m: Val, uw_m: Val, valtbl: Val, taken: Val, sub_m: Val, acc: Val, chg: Val) -> Val {
    if (b >= nb) {
        vec![(if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { blocks }), chg, sub_m]
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let r = xa_air_s3_rw_insts(insts, 0, insts.len(), def_m, uw_m, valtbl, concat("_s3_", number_to_string(b), "_"), sub_m, taken, None, None);
        let tm0 = xa_air_blk_term(blk);
        let sm1 = nth(3, r);
        let tm1 = if (tm0.is_none() || (sm1.len() == 0)) {
            tm0
        } else {
            xa_air_mk_term(
                xa_air_term_op(tm0),
                xa_air_opt_subst_ops(xa_air_term_args(tm0), sm1, None),
                xa_air_term_src(tm0),
                xa_air_term_attrs(tm0)
            )
        };
        let bchg = al_or(nth(1, r), || (!(al_eq(tm0, tm1))));
        let nblk = if al_truthy(&(bchg)) {
            xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                nth(0, r),
                tm1,
                xa_air_blk_attrs(blk)
            )
        } else {
            blk
        };
        xa_air_s3_rw_blks(blocks, al_wrap((b + 1)), nb, def_m, uw_m, valtbl, nth(2, r), sm1, cons(nblk, acc), (if al_truthy(&(chg)) { chg } else { bchg }))
    }
}

/// Public entry: Bit-exact cross-block `(l.sar x 3)` / `l.cmp (l.shl x 3)` cancel + BCE pair merge + raw IV unbox.
pub fn xa_air_opt_sar3_cancel_fn(fn0: Val) -> Val {
    let fn_ = xa_air_opt_unbox_sar_fn(xa_air_opt_bce_pair_fn(fn0));
    if (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) {
        fn_
    } else {
        let blocks = xa_air_fn_blocks(fn_);
        let nb = blocks.len();
        let vt = xa_air_fn_valtbl(fn_);
        let def_m = xa_air_s3_collect_defs(blocks, 0, nb, HashMap::new());
        let uw_m = xa_air_s3_prop_uw(blocks, 3, HashMap::new(), vt);
        let r = xa_air_s3_rw_blks(blocks, 0, nb, def_m, uw_m, vt, HashMap::new(), HashMap::new(), None, None);
        if (!(al_truthy(&(nth(1, r))))) {
            fn_
        } else {
            let blks1 = nth(0, r);
            let sm = nth(2, r);
            let blks2 = (if (sm.len() == 0) { blks1 } else { xa_air_opt_apply_subst_blks(blks1, 0, nb, sm, None) });
            xa_air_opt_dce_fn(xa_air_opt_rebuild_fn_bi(fn_, blks2, xa_air_fn_blkidx(fn_)))
        }
    }
}

/// Match an `i32` min/max `l.select` node (`tag-p = nil`, untagged `i64`), returning `('mm vop A B)` or nil.
pub fn xa_air_opt_lv_mmt_i32_sel(b: Val, d: i64, lp: Val, iv: Val, fx: Val) -> Val {
    let sa = if ((d > 0) && (xa_air_opt_loop_def_op(b, fx) == "l.select")) {
        xa_air_opt_loop_def_args(b, fx)
    } else {
        None
    };
    let cm = (if (xa_list_len(sa) == 3) { xa_air_opt_lv_mmt_cmp(nth(0, sa), fx) } else { None });
    let c0 = (if cm.is_none() { None } else { nth(1, cm) });
    let c1 = (if cm.is_none() { None } else { nth(2, cm) });
    let ta = (if cm.is_none() { None } else { nth(1, sa) });
    let fa = (if cm.is_none() { None } else { nth(2, sa) });
    let ct = (if cm.is_none() { None } else { (if al_truthy(&(xa_air_opt_lv_mmt_sel_same_p(ta, c0, lp, fx))) { c0 } else { (if al_truthy(&(xa_air_opt_lv_mmt_sel_same_p(ta, c1, lp, fx))) { c1 } else { None }) }) });
    let cf = (if ct.is_none() { None } else { (if al_truthy(&(xa_air_opt_lv_mmt_sel_same_p(fa, c0, lp, fx))) { c0 } else { (if al_truthy(&(xa_air_opt_lv_mmt_sel_same_p(fa, c1, lp, fx))) { c1 } else { None }) }) });
    let dir = if (cf.is_none() || (ct == cf)) {
        None
    } else {
        xa_air_opt_lv_mm_dir(nth(0, cm), c0, c1, ct, cf, true)
    };
    let na = if dir.is_none() {
        None
    } else {
        xa_air_opt_lv_mmt_i32(ta, al_wrap((d - 1)), None, lp, iv, fx)
    };
    let nb = if na.is_none() {
        None
    } else {
        xa_air_opt_lv_mmt_i32(fa, al_wrap((d - 1)), None, lp, iv, fx)
    };
    if nb.is_none() {
        None
    } else {
        vec![sym("mm"), head(dir), na, nb]
    }
}

/// `('mm vop A B)` of an `i32` diamond dm (children resolved by xa-air-opt-lv-mmt-i32 at depth d - 1), or nil.
pub fn xa_air_opt_lv_mmt_i32_dm(dm: Val, d: i64, lp: Val, iv: Val, fx: Val) -> Val {
    let ct = xa_air_opt_lv_mmt_corr(nth(3, dm), nth(1, dm), nth(2, dm), fx);
    let cf = xa_air_opt_lv_mmt_corr(nth(4, dm), nth(1, dm), nth(2, dm), fx);
    let dir = if (ct.is_none() || cf.is_none() || (ct == cf)) {
        None
    } else {
        xa_air_opt_lv_mm_dir(nth(0, dm), nth(1, dm), nth(2, dm), ct, cf, true)
    };
    let na = if dir.is_none() {
        None
    } else {
        xa_air_opt_lv_mmt_i32(ct, al_wrap((d - 1)), true, lp, iv, fx)
    };
    let nb = if na.is_none() {
        None
    } else {
        xa_air_opt_lv_mmt_i32(cf, al_wrap((d - 1)), true, lp, iv, fx)
    };
    if nb.is_none() {
        None
    } else {
        vec![sym("mm"), head(dir), na, nb]
    }
}

/// True when `bid` is a 3-inst `f64` rebox block of `anm` jumping to `jnm` with the fresh box, or returning it if `jnm` nil.
// local
fn xa_air_opt_lv_mv_box_blk_p(bid: Val, anm: Val, jnm: Val, blocks: Val) -> Val {
    let blk = (if numberp(bid) { al_vec_ref(blocks, bid) } else { None });
    let ins = (if blk.is_none() { None } else { xa_air_blk_insts(blk) });
    let term = (if blk.is_none() { None } else { xa_air_blk_term(blk) });
    let p = if ((!ins.is_none()) && (ins.len() == 3)) {
        vec![sym("var"), nth(0, head(xa_air_inst_dsts(ins[0])))]
    } else {
        None
    };
    let sa = (if p.is_none() { None } else { xa_air_inst_args(ins[1]) });
    let bx = (if p.is_none() { None } else { vec![sym("var"), nth(0, head(xa_air_inst_dsts(ins[2])))] });
    let top = (if term.is_none() { "" } else { xa_air_opt_licm_opstr(xa_air_term_op(term)) });
    let tas = (if term.is_none() { None } else { xa_air_term_args(term) });
    if (!p.is_none()) {
        if xa_air_blk_params(blk).is_none() {
            if (xa_air_opt_licm_opstr(xa_air_inst_op(ins[0])) == "l.alloc") {
                if (xa_air_inst_args(ins[0]) == vec![vec![sym("imm-i"), 16], vec![sym("imm-i"), 4312]]) {
                    if (xa_air_opt_licm_opstr(xa_air_inst_op(ins[1])) == "l.store") {
                        if (xa_list_len(sa) == 4) {
                            if pairp(nth(0, sa)) {
                                if ((nth(1, nth(0, sa))).to_string() == "f64") {
                                    if (nth(1, sa) == p) {
                                        if (xa_air_opt_loop_imm(nth(2, sa)) == 8) {
                                            if (nth(3, sa) == vec![sym("var"), anm]) {
                                                if (xa_air_opt_licm_opstr(xa_air_inst_op(ins[2])) == "l.tag") {
                                                    if (xa_air_inst_args(ins[2]) == vec![p, vec![sym("imm-i"), 5]]) {
                                                        if jnm.is_none() {
                                                            ((top == "ret") && (tas == vec![bx]))
                                                        } else {
                                                            if (top == "jump") {
                                                                if (xa_list_len(tas) == 1) {
                                                                    if al_truthy(&(xa_air_opt_loop_ref_p(head(tas)))) {
                                                                        ((nth(1, head(tas)) == jnm) && (nth(2, head(tas)) == vec![bx]))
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

/// Walk a `raw-mv` exit chain from block `bid` collecting `(c-name . u-name)` pairs into `acc` (depth <= 6); else nil.
// local
fn xa_air_opt_lv_mv_exit_walk(bid: Val, blocks: Val, blkidx: Val, hps: Val, d: i64, acc: Val) -> Val {
    let blk = (if (numberp(bid) && (d <= 6)) { al_vec_ref(blocks, bid) } else { None });
    let ins = (if blk.is_none() { None } else { xa_air_blk_insts(blk) });
    let term = (if blk.is_none() { None } else { xa_air_blk_term(blk) });
    let top = (if term.is_none() { "" } else { xa_air_opt_licm_opstr(xa_air_term_op(term)) });
    let ta = (if term.is_none() { None } else { xa_air_term_args(term) });
    if blk.is_none() {
        None
    } else if ((ins.len() == 0) && (top == "ret")) {
        acc
    } else if ((ins.len() == 2) &&
        (top == "br") &&
        (xa_list_len(ta) == 3) &&
        (xa_air_opt_licm_opstr(xa_air_inst_op(ins[0])) == "l.val.bits") &&
        (xa_air_opt_licm_opstr(xa_air_inst_op(ins[1])) == "l.eq") &&
        al_truthy(&(xa_air_opt_licm_var_p(head(xa_air_inst_args(ins[0]))))) &&
        (xa_air_inst_args(ins[1]) == vec![vec![sym("var"), nth(0, head(xa_air_inst_dsts(ins[0])))], vec![sym("imm-i"), 7]]) &&
        (nth(0, ta) == vec![sym("var"), nth(0, head(xa_air_inst_dsts(ins[1])))]) &&
        al_truthy(&(xa_air_opt_loop_ref_p(nth(1, ta)))) &&
        al_truthy(&(xa_air_opt_loop_ref_p(nth(2, ta)))) &&
        (nth(2, nth(1, ta))).is_none()) {
        let cnm = nth(1, head(xa_air_inst_args(ins[0])));
        let bbid = blkidx.get(nth(1, nth(1, ta)));
        let jnm = nth(1, nth(2, ta));
        let jbid = blkidx.get(jnm);
        let jargs = nth(2, nth(2, ta));
        let bblk = (if numberp(bbid) { al_vec_ref(blocks, bbid) } else { None });
        let bins = (if bblk.is_none() { None } else { xa_air_blk_insts(bblk) });
        let uop = if ((!bins.is_none()) && (bins.len() == 3)) {
            nth(3, xa_air_inst_args(bins[1]))
        } else {
            None
        };
        let unm = (if al_truthy(&(xa_air_opt_licm_var_p(uop))) { nth(1, uop) } else { None });
        if (unm.is_none() || (!numberp(jbid))) {
            None
        } else if ((jargs == vec![vec![sym("var"), cnm]]) &&
            (xa_list_len(xa_air_blk_params(al_vec_ref(blocks, jbid))) == 1) &&
            al_truthy(&(xa_air_opt_lv_mv_box_blk_p(bbid, unm, jnm, blocks)))) {
            xa_air_opt_lv_mv_exit_walk(jbid, blocks, blkidx, hps, al_wrap((d + 1)), cons(cons(cnm, unm), acc))
        } else if (jargs.is_none() &&
            al_truthy(&(xa_air_opt_lv_ret_blk_p(jbid, vec![sym("var"), cnm], blocks))) &&
            al_truthy(&(xa_air_opt_lv_mv_box_blk_p(bbid, unm, None, blocks)))) {
            cons(cons(cnm, unm), acc)
        } else {
            None
        }
    } else {
        None
    }
}

/// Count operand occurrences of `cv` across blocks OUTSIDE `body` set.
// local
fn xa_air_opt_lv_out_uses(blocks: Val, b: i64, nb: i64, body: Val, cv: Val, acc: i64) -> Val {
    if (b >= nb) {
        acc
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let term = xa_air_blk_term(blk);
        xa_air_opt_lv_out_uses(blocks, al_wrap((b + 1)), nb, body, cv, if body.contains_key(b) {
            acc
        } else {
            xa_air_opt_lv_term_uses(
                (if term.is_none() { None } else { xa_air_term_args(term) }),
                cv,
                xa_air_opt_lv_inst_uses(insts, 0, insts.len(), cv, acc)
            )
        })
    }
}

/// Validate `(cnm . unm)` pairs from exit walk against header params and preheader entry: map `cidx -> uidx`.
// local
fn xa_air_opt_lv_mv_cache_val(prs: Val, hps: Val, lp: Val, iv: Val, fx: Val, m: Val) -> Val {
    if prs.is_none() {
        m
    } else {
        let cnm = head(head(prs));
        let unm = tail(head(prs));
        let cidx = xa_air_opt_loop_param_idx(hps, cnm, 0);
        let uidx = xa_air_opt_loop_param_idx(hps, unm, 0);
        let blocks = fx[0];
        let nb = blocks.len();
        let pc = (if (cidx >= 0) { nth(cidx, lp[7]) } else { None });
        let pu = (if (uidx >= 0) { nth(uidx, lp[7]) } else { None });
        let la = (if pu.is_none() { None } else { xa_air_opt_loop_def_args(pu, fx) });
        let pre_ok = if ((xa_air_opt_loop_def_op(pc, fx) == "h.const") &&
                (xa_air_opt_loop_def_args(pc, fx) == vec![vec![sym("imm-nil")]])) {
            true
        } else {
            if al_truthy(&(xa_air_opt_licm_var_p(pc))) {
                (
                    (xa_air_opt_loop_def_op(pu, fx) == "l.load") &&
                    (
                        (xa_list_len(la) == 3) &&
                        (
                            pairp(nth(0, la)) &&
                            (
                                ((nth(1, nth(0, la))).to_string() == "f64") &&
                                ((nth(1, la) == pc) && (xa_air_opt_loop_imm(nth(2, la)) == 3))
                            )
                        )
                    )
                )
            } else {
                None
            }
        };
        let iv_idx = (if iv.is_none() { -1 } else { iv[0] });
        let out_u = if ((cidx >= 0) &&
                (uidx >= 0) &&
                (!(cidx == iv_idx)) &&
                (!(uidx == iv_idx)) &&
                (nth(1, nth(cidx, hps)) == "val") &&
                (nth(1, nth(uidx, hps)) == "f64") &&
                al_truthy(&(pre_ok))) {
            xa_air_opt_lv_out_uses(blocks, 0, nb, lp[1], vec![sym("var"), cnm], 0)
        } else {
            -1
        };
        xa_air_opt_lv_mv_cache_val(tail(prs), hps, lp, iv, fx, (if (out_u == 2) { map_put(m, cidx, uidx) } else { m }))
    }
}

/// Extract the exit `blk-ref` of header `H` (from `iv` if given, else the `br` arm outside `lp`'s body set).
// local
fn xa_air_opt_lv_mv_eref(lp: Val, iv: Val, fx: Val) -> Val {
    if (!iv.is_none()) {
        iv[7]
    } else {
        let tm = xa_air_blk_term(al_vec_ref(fx[0], lp[0]));
        let ta = if ((!tm.is_none()) && (xa_air_opt_licm_opstr(xa_air_term_op(tm)) == "br")) {
            xa_air_term_args(tm)
        } else {
            None
        };
        let r1 = (if (xa_list_len(ta) == 3) { nth(1, ta) } else { None });
        let r2 = (if (xa_list_len(ta) == 3) { nth(2, ta) } else { None });
        let b1 = (if al_truthy(&(xa_air_opt_loop_ref_p(r1))) { fx[1].get(nth(1, r1)) } else { None });
        let b2 = (if al_truthy(&(xa_air_opt_loop_ref_p(r2))) { fx[1].get(nth(1, r2)) } else { None });
        if (numberp(b1) && (!lp[1].contains_key(b1))) {
            r1
        } else if (numberp(b2) && (!lp[1].contains_key(b2))) {
            r2
        } else {
            None
        }
    }
}

/// Proven lazy-rebox `f64` cache map `cidx -> uidx` of loop `lp` (supports 1..6 `(values f64 ...)` exit chains).
pub fn xa_air_opt_lv_mv_cache_map(lp: Val, iv: Val, fx: Val) -> Val {
    let eref = xa_air_opt_lv_mv_eref(lp, iv, fx);
    let eb = (if ((!eref.is_none()) && (nth(2, eref)).is_none()) { fx[1].get(nth(1, eref)) } else { None });
    let hps = xa_air_blk_params(al_vec_ref(fx[0], lp[0]));
    let eblk = (if numberp(eb) { al_vec_ref(fx[0], eb) } else { None });
    let prs = if ((!eblk.is_none()) && xa_air_blk_params(eblk).is_none()) {
        xa_air_opt_lv_mv_exit_walk(eb, fx[0], fx[1], hps, 0, None)
    } else {
        None
    };
    xa_air_opt_lv_mv_cache_val(prs, hps, lp, iv, fx, HashMap::new())
}

/// True when every attr in `ats` is an `alloc-batch-*` hint safe to strip when a batch member is deleted.
// local
fn xa_air_opt_lv_alloc_attrs_ok_p(ats: Val) -> Val {
    if ats.is_none() {
        true
    } else if (pairp(head(ats)) &&
        al_truthy(&({
            let k = head(head(ats)).to_string();
            ((k == "alloc-batch-total") || (k == "alloc-batch-member"))
        }))) {
        xa_air_opt_lv_alloc_attrs_ok_p(tail(ats))
    } else {
        None
    }
}

/// Strip `alloc-batch-*` attrs from `ats` so surviving `l.alloc`s in the block keep standalone heap-limit checks.
// local
fn xa_air_opt_lv_strip_batch(ats: Val, acc: Val) -> Val {
    if ats.is_none() {
        reverse(acc)
    } else if (pairp(head(ats)) &&
        al_truthy(&({
            let k = head(head(ats)).to_string();
            ((k == "alloc-batch-total") || (k == "alloc-batch-member"))
        }))) {
        xa_air_opt_lv_strip_batch(tail(ats), acc)
    } else {
        xa_air_opt_lv_strip_batch(tail(ats), cons(head(ats), acc))
    }
}

/// Match a fresh 16-byte `f64` box `(alloc 16 4312; store f64 +8 fv; tag 5)` defining `rnm`: `(list pnm fv bid)` or nil.
// local
fn xa_air_opt_lv_box_triple(rnm: Val, lp: Val, fx: Val) -> Val {
    let blocks = fx[0];
    let nb = blocks.len();
    let tins = xa_air_opt_loop_def(rnm, fx);
    let ta = if ((!tins.is_none()) && (xa_air_opt_licm_opstr(xa_air_inst_op(tins)) == "l.tag")) {
        xa_air_inst_args(tins)
    } else {
        None
    };
    let pnm = if ((xa_list_len(ta) == 2) &&
            al_truthy(&(xa_air_opt_licm_var_p(nth(0, ta)))) &&
            (xa_air_opt_loop_imm(nth(1, ta)) == 5)) {
        nth(1, nth(0, ta))
    } else {
        None
    };
    let ains = (if pnm.is_none() { None } else { xa_air_opt_loop_def(pnm, fx) });
    let asite = (if pnm.is_none() { None } else { xa_air_opt_licm_site(pnm, fx[2], blocks) });
    let tsite = (if pnm.is_none() { None } else { xa_air_opt_licm_site(rnm, fx[2], blocks) });
    if (!((!ains.is_none()) &&
        pairp(asite) &&
        pairp(tsite) &&
        (nth(0, asite) == nth(0, tsite)) &&
        lp[1].contains_key(nth(0, asite)) &&
        al_truthy(&(xa_air_opt_lv_alloc_attrs_ok_p(xa_air_inst_attrs(ains)))) &&
        (xa_air_opt_licm_opstr(xa_air_inst_op(ains)) == "l.alloc") &&
        (xa_air_inst_args(ains) == vec![vec![sym("imm-i"), 16], vec![sym("imm-i"), 4312]]) &&
        (xa_air_opt_lv_var_uses(blocks, 0, nb, vec![sym("var"), pnm], 0) == 2))) {
        None
    } else {
        let fv = xa_air_opt_lv_box_find_st(xa_air_blk_insts(al_vec_ref(blocks, nth(0, asite))), 0, pnm);
        if fv.is_none() {
            None
        } else {
            vec![pnm, fv, nth(0, asite)]
        }
    }
}

/// Find `(l.store (type f64) (var pnm) (i 8) fv)` in `insts[i..)` returning `fv` (var of type `f64`), else nil.
// local
fn xa_air_opt_lv_box_find_st(insts: Val, i: i64, pnm: Val) -> Val {
    if (i >= insts.len()) {
        None
    } else {
        let ins = al_vec_ref(insts, i);
        let sa = xa_air_inst_args(ins);
        if ((xa_air_opt_licm_opstr(xa_air_inst_op(ins)) == "l.store") &&
            (xa_list_len(sa) == 4) &&
            pairp(nth(0, sa)) &&
            ((nth(1, nth(0, sa))).to_string() == "f64") &&
            (nth(1, sa) == vec![sym("var"), pnm]) &&
            (xa_air_opt_loop_imm(nth(2, sa)) == 8) &&
            al_truthy(&(xa_air_opt_licm_var_p(nth(3, sa))))) {
            nth(3, sa)
        } else {
            xa_air_opt_lv_box_find_st(insts, al_wrap((i + 1)), pnm)
        }
    }
}

/// True when no instruction or block param in `blocks[b..nb)` holds a fact naming any var in `drop-m`.
// local
fn xa_air_opt_lv_facts_clean_p(blocks: Val, b: i64, nb: i64, drop_m: Val) -> Val {
    if (b >= nb) {
        true
    } else {
        let blk = al_vec_ref(blocks, b);
        let iv = xa_air_blk_insts(blk);
        if al_truthy(&(xa_air_opt_lv_pfacts_clean_p(xa_air_blk_params(blk), drop_m))) {
            if al_truthy(&(xa_air_opt_lv_ifacts_clean_p(iv, 0, iv.len(), drop_m))) {
                xa_air_opt_lv_facts_clean_p(blocks, al_wrap((b + 1)), nb, drop_m)
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// True when no param fact in `ps` references a var in `drop-m`.
// local
fn xa_air_opt_lv_pfacts_clean_p(ps: Val, drop_m: Val) -> Val {
    if ps.is_none() {
        true
    } else {
        if al_truthy(&(xa_air_opt_lv_flist_clean_p(xa_air_v_param_facts(head(ps)), drop_m))) {
            xa_air_opt_lv_pfacts_clean_p(tail(ps), drop_m)
        } else {
            None
        }
    }
}

/// True when no instruction fact in `iv[i..n)` references a var in `drop-m`.
// local
fn xa_air_opt_lv_ifacts_clean_p(iv: Val, i: i64, n: i64, drop_m: Val) -> Val {
    if (i >= n) {
        true
    } else {
        if al_truthy(&(xa_air_opt_lv_flist_clean_p(xa_air_inst_facts(al_vec_ref(iv, i)), drop_m))) {
            xa_air_opt_lv_ifacts_clean_p(iv, al_wrap((i + 1)), n, drop_m)
        } else {
            None
        }
    }
}

/// True when no compound fact in `fs` (e.g. `(len-of v)`) names a var in `drop-m`.
// local
fn xa_air_opt_lv_flist_clean_p(fs: Val, drop_m: Val) -> Val {
    if fs.is_none() {
        true
    } else if (pairp(head(fs)) &&
        pairp(tail(head(fs))) &&
        stringp(nth(1, head(fs))) &&
        drop_m.contains_key(nth(1, head(fs)))) {
        None
    } else {
        xa_air_opt_lv_flist_clean_p(tail(fs), drop_m)
    }
}

/// Collect all `(l.load (type f64) (var bp) (i 3))` dst names in `blocks[b..nb)` into `lm`; nil if any has facts/attrs.
// local
fn xa_air_opt_lv_f64_lds(blocks: Val, b: i64, nb: i64, bp: Val, lm: Val) -> Val {
    if (b >= nb) {
        lm
    } else {
        let iv = xa_air_blk_insts(al_vec_ref(blocks, b));
        let r = xa_air_opt_lv_f64_lds_i(iv, 0, iv.len(), bp, lm);
        if r.is_none() {
            None
        } else {
            xa_air_opt_lv_f64_lds(blocks, al_wrap((b + 1)), nb, bp, r)
        }
    }
}

/// Scan `iv[i..n)` for `(l.load (type f64) (var bp) (i 3))` instructions, adding dst names to `lm`.
// local
fn xa_air_opt_lv_f64_lds_i(iv: Val, i: i64, n: i64, bp: Val, lm: Val) -> Val {
    if (i >= n) {
        lm
    } else {
        let ins = al_vec_ref(iv, i);
        let as_ = xa_air_inst_args(ins);
        let ds = xa_air_inst_dsts(ins);
        if ((xa_air_opt_licm_opstr(xa_air_inst_op(ins)) == "l.load") &&
            (xa_list_len(as_) == 3) &&
            pairp(nth(0, as_)) &&
            ((nth(1, nth(0, as_))).to_string() == "f64") &&
            (nth(1, as_) == vec![sym("var"), bp]) &&
            (xa_air_opt_loop_imm(nth(2, as_)) == 3) &&
            pairp(ds) &&
            tail(ds).is_none()) {
            if ((!xa_air_inst_facts(ins).is_none()) || (!xa_air_inst_attrs(ins).is_none())) {
                None
            } else {
                xa_air_opt_lv_f64_lds_i(iv, al_wrap((i + 1)), n, bp, map_put(lm, nth(0, head(ds)), true))
            }
        } else {
            xa_air_opt_lv_f64_lds_i(iv, al_wrap((i + 1)), n, bp, lm)
        }
    }
}

/// Drop instructions whose dst is in `dd` or which are `(l.store ... (var pnm) ...)` from `iv[i..n)`.
// local
fn xa_air_opt_lv_unbox_drop_i(iv: Val, i: i64, n: i64, dd: Val, pnm: Val, acc: Val) -> Val {
    if (i >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let ins = al_vec_ref(iv, i);
        let ds = xa_air_inst_dsts(ins);
        let as_ = xa_air_inst_args(ins);
        let iop = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
        let drop_p = (
            (pairp(ds) && dd.contains_key(nth(0, head(ds)))) ||
            (
                (!pnm.is_none()) &&
                ((iop == "l.store") && ((xa_list_len(as_) == 4) && (nth(1, as_) == vec![sym("var"), pnm])))
            )
        );
        let ins2 = if ((!al_truthy(&(drop_p))) && (iop == "l.alloc") && pairp(xa_air_inst_attrs(ins))) {
            xa_air_mk_inst(
                ds,
                xa_air_inst_op(ins),
                as_,
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_opt_lv_strip_batch(xa_air_inst_attrs(ins), None)
            )
        } else {
            ins
        };
        xa_air_opt_lv_unbox_drop_i(iv, al_wrap((i + 1)), n, dd, pnm, (if al_truthy(&(drop_p)) { acc } else { cons(ins2, acc) }))
    }
}

/// Rewrite terminator args `as`, replacing arg `k` of any `blk-ref` targeting `hnm` with `nv`.
// local
fn xa_air_opt_lv_unbox_rw_ta(as_: Val, hnm: Val, k: i64, nv: Val, acc: Val) -> Val {
    if as_.is_none() {
        reverse(acc)
    } else {
        let a = head(as_);
        xa_air_opt_lv_unbox_rw_ta(tail(as_), hnm, k, nv, cons(
            if (al_truthy(&(xa_air_opt_loop_ref_p(a))) && (nth(1, a) == hnm)) {
                vec![sym("blk-ref"), hnm, xa_air_opt_lv_set_nth(nth(2, a), k, nv, 0, None)]
            } else {
                a
            },
            acc
        ))
    }
}

/// Replace operand `oldv` with `newv` in a flat operand list `as`.
// local
fn xa_air_opt_lv_unbox_rw_ret(as_: Val, oldv: Val, newv: Val, acc: Val) -> Val {
    if as_.is_none() {
        reverse(acc)
    } else {
        xa_air_opt_lv_unbox_rw_ret(tail(as_), oldv, newv, cons((if (head(as_) == oldv) { newv } else { head(as_) }), acc))
    }
}

/// Find single external `ret` block id returning `(var bp)` once: returns `bid` or `-1` (none) or `-2` (multiple).
// local
fn xa_air_opt_lv_unbox_find_ret(blocks: Val, b: i64, nb: i64, body: Val, bp: Val, found: i64) -> Val {
    if (b >= nb) {
        found
    } else {
        let blk = al_vec_ref(blocks, b);
        let tm = xa_air_blk_term(blk);
        let cnt = if ((!body.contains_key(b)) &&
                (!tm.is_none()) &&
                (xa_air_opt_licm_opstr(xa_air_term_op(tm)) == "ret")) {
            xa_air_opt_lv_flat_uses(xa_air_term_args(tm), vec![sym("var"), bp], 0)
        } else {
            0
        };
        if (cnt == 0) {
            xa_air_opt_lv_unbox_find_ret(blocks, al_wrap((b + 1)), nb, body, bp, found)
        } else if ((cnt == 1) && (found < 0)) {
            xa_air_opt_lv_unbox_find_ret(blocks, al_wrap((b + 1)), nb, body, bp, b)
        } else {
            -2
        }
    }
}

/// Rewrite one block for Pattern 1A boxed-`f64` unboxing (`info = #(hb pb lb rb k hnm bp bpu inu rbp rbx pa fv dd pnm)`).
// local
fn xa_air_opt_lv_unbox_1a_blk(blk: Val, b: i64, info: Val) -> Val {
    let hb = info[0];
    let pb = info[1];
    let lb = info[2];
    let rb = info[3];
    let k = info[4];
    let hnm = info[5];
    let bp = info[6];
    let bpu = info[7];
    let inu = info[8];
    let rbp = info[9];
    let rbx = info[10];
    let ps = if (b == hb) {
        xa_air_opt_lv_set_nth(xa_air_blk_params(blk), k, vec![bpu, "f64", None], 0, None)
    } else {
        xa_air_blk_params(blk)
    };
    let iv0 = xa_air_opt_lv_unbox_drop_i(xa_air_blk_insts(blk), 0, xa_air_blk_insts(blk).len(), info[13], info[14], None);
    let iv = (if (b == pb) { xa_air_opt_licm_vec_append(
        iv0,
        0,
        iv0.len(),
        vec![
            xa_air_mk_inst(
                vec![vec![inu, "f64"]],
                "l.load",
                vec![vec![sym("imm-type"), "f64"], info[11], vec![sym("imm-i"), 3]],
                None,
                None,
                None
            )
        ],
        None
    ) } else { (if ((rb >= 0) && (b == rb)) { xa_air_opt_licm_vec_append(
        iv0,
        0,
        iv0.len(),
        vec![
            xa_air_mk_inst(
                vec![vec![rbp, "ptr"]],
                "l.alloc",
                vec![vec![sym("imm-i"), 16], vec![sym("imm-i"), 4312]],
                None,
                None,
                None
            ),
            xa_air_mk_inst(
                None,
                "l.store",
                vec![
                    vec![sym("imm-type"), "f64"],
                    vec![sym("var"), rbp],
                    vec![sym("imm-i"), 8],
                    vec![sym("var"), bpu]
                ],
                None,
                None,
                None
            ),
            xa_air_mk_inst(
                vec![vec![rbx, "val"]],
                "l.tag",
                vec![vec![sym("var"), rbp], vec![sym("imm-i"), 5]],
                None,
                None,
                None
            )
        ],
        None
    ) } else { iv0 }) });
    let tm0 = xa_air_blk_term(blk);
    let ta = (if tm0.is_none() { None } else { xa_air_term_args(tm0) });
    let tm = (if ((b == pb) && (!tm0.is_none())) { xa_air_mk_term(
        xa_air_term_op(tm0),
        xa_air_opt_lv_unbox_rw_ta(ta, hnm, k, vec![sym("var"), inu], None),
        xa_air_term_src(tm0),
        xa_air_term_attrs(tm0)
    ) } else { (if ((b == lb) && pairp(ta) && al_truthy(&(xa_air_opt_loop_ref_p(head(ta))))) { xa_air_opt_loop_jump(vec![sym("blk-ref"), hnm, xa_air_opt_lv_set_nth(nth(2, head(ta)), k, info[12], 0, None)]) } else { (if ((rb >= 0) && (b == rb) && (!tm0.is_none())) { xa_air_mk_term(
        "ret",
        xa_air_opt_lv_unbox_rw_ret(ta, vec![sym("var"), bp], vec![sym("var"), rbx], None),
        xa_air_term_src(tm0),
        xa_air_term_attrs(tm0)
    ) } else { tm0 }) }) });
    xa_air_mk_blk(b, xa_air_blk_name(blk), ps, iv, tm, xa_air_blk_attrs(blk))
}

/// Try Pattern 1A unboxing on header param `k` of canonical loop `lp` (`jump` or `br` preheader; optional exit `ret` rebox).
// local
fn xa_air_opt_lv_unbox_1a_param(fn_: Val, fx: Val, lp: Val, hps: Val, k: i64) -> Val {
    if hps.is_none() {
        None
    } else {
        let p = head(hps);
        let bp = nth(0, p);
        let pre = lp[4];
        let blocks = fx[0];
        let nb = blocks.len();
        let pblk = (if numberp(pre) { al_vec_ref(blocks, pre) } else { None });
        let ptm = (if pblk.is_none() { None } else { xa_air_blk_term(pblk) });
        let ptop = (if ptm.is_none() { "" } else { xa_air_opt_licm_opstr(xa_air_term_op(ptm)) });
        let pre_arg = nth(k, lp[7]);
        let lat_arg = nth(k, lp[6]);
        let rnm = (if al_truthy(&(xa_air_opt_licm_var_p(lat_arg))) { nth(1, lat_arg) } else { None });
        let ok0 = if (nth(1, p) == "val") {
            if ((ptop == "jump") || (ptop == "br")) {
                if al_truthy(&(xa_air_opt_licm_var_p(pre_arg))) {
                    if (!rnm.is_none()) {
                        if al_truthy(&(xa_air_opt_loop_kind_p(xa_air_opt_licm_facts_of(nth(1, pre_arg), fx[2]), "f64"))) {
                            (xa_air_opt_lv_var_uses(blocks, 0, nb, vec![sym("var"), rnm], 0) == 1)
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
        let bt = (if al_truthy(&(ok0)) { xa_air_opt_lv_box_triple(rnm, lp, fx) } else { None });
        let lds = (if bt.is_none() { None } else { xa_air_opt_lv_f64_lds(blocks, 0, nb, bp, HashMap::new()) });
        let rb = (if lds.is_none() { -2 } else { xa_air_opt_lv_unbox_find_ret(blocks, 0, nb, lp[1], bp, -1) });
        let rb_ok = if (rb < 0) {
            true
        } else {
            if al_truthy(&(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_vec_ref(blocks, lp[0])), "lv-bce-fh"))) {
                xa_air_opt_lv_closed_or_trap_p(lp[2], lp[0], lp[1], blocks, fx[1])
            } else {
                None
            }
        };
        let ok = if (!lds.is_none()) {
            if (lds.len() > 0) {
                if (!(rb == -2)) {
                    if al_truthy(&(rb_ok)) {
                        if (al_wrap((lds.len() + (if (rb >= 0) { 1 } else { 0 }))) == xa_air_opt_lv_var_uses(blocks, 0, nb, vec![sym("var"), bp], 0)) {
                            if (xa_air_opt_licm_type_of(nth(1, nth(1, bt)), fx[2]) == "f64") {
                                xa_air_opt_lv_facts_clean_p(blocks, 0, nb, map_put(map_put(map_put(HashMap::new(), bp, true), rnm, true), nth(0, bt), true))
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
        if (!al_truthy(&(ok))) {
            xa_air_opt_lv_unbox_1a_param(fn_, fx, lp, tail(hps), al_wrap((k + 1)))
        } else {
            let vt = fx[2];
            let bpu = xa_air_opt_licm_fresh("lv_uf", "_", k, vt, HashMap::new());
            let t1 = map_put(HashMap::new(), bpu, true);
            let inu = xa_air_opt_licm_fresh("lv_ui", "_", k, vt, t1);
            let t2 = map_put(t1, inu, true);
            let rbp = xa_air_opt_licm_fresh("lv_up", "_", k, vt, t2);
            let rbx = xa_air_opt_licm_fresh("lv_ub", "_", k, vt, map_put(t2, rbp, true));
            let dd = map_put(map_put(lds, nth(0, bt), true), rnm, true);
            let sm = xa_air_opt_lv_unbox_sm(map_keys(lds), vec![sym("var"), bpu], HashMap::new());
            let info = vec![lp[0], pre, lp[3], rb, k, lp[5], bp, bpu, inu, rbp, rbx, pre_arg, nth(1, bt), dd, nth(0, bt)];
            let blks1 = xa_air_opt_lv_unbox_1a_blks(blocks, 0, nb, info, None);
            let blks2 = xa_air_opt_apply_subst_blks(blks1, 0, nb, sm, None);
            let nfn = xa_air_opt_rebuild_fn(fn_, blks2);
            if al_truthy(&(xa_air_opt_loop_fn_ok_p(nfn))) {
                nfn
            } else {
                None
            }
        }
    }
}

/// Build substitution map mapping every key in `ks` to `v`.
// local
fn xa_air_opt_lv_unbox_sm(ks: Val, v: Val, m: Val) -> Val {
    if ks.is_none() {
        m
    } else {
        xa_air_opt_lv_unbox_sm(tail(ks), v, map_put(m, head(ks), v))
    }
}

/// Map `xa-air-opt-lv-unbox-1a-blk` over `blocks[b..nb)`.
// local
fn xa_air_opt_lv_unbox_1a_blks(blocks: Val, b: i64, nb: i64, info: Val, acc: Val) -> Val {
    if (b >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        xa_air_opt_lv_unbox_1a_blks(blocks, al_wrap((b + 1)), nb, info, cons(xa_air_opt_lv_unbox_1a_blk(al_vec_ref(blocks, b), b, info), acc))
    }
}

/// Count `(l.select c rnm cnm)` uses of `rnm = box(fv)` matching `unm`'s update in `lset`.
// local
fn xa_air_opt_lv_1b_sel_cnt(blocks: Val, b: i64, nb: i64, rnm: Val, fv: Val, lset: Val, fx: Val, cnt: i64) -> Val {
    if (b >= nb) {
        cnt
    } else {
        let iv = xa_air_blk_insts(al_vec_ref(blocks, b));
        let c1 = xa_air_opt_lv_1b_sel_i(iv, 0, iv.len(), rnm, fv, lset, fx, cnt);
        xa_air_opt_lv_1b_sel_cnt(blocks, al_wrap((b + 1)), nb, rnm, fv, lset, fx, c1)
    }
}

/// Scan `iv[i..n)` for `l.select` instructions whose dst is in `lset` and whose condition/value match `unm`'s latch arg.
// local
fn xa_air_opt_lv_1b_sel_i(iv: Val, i: i64, n: i64, rnm: Val, fv: Val, lset: Val, fx: Val, cnt: i64) -> Val {
    if (i >= n) {
        cnt
    } else {
        let ins = al_vec_ref(iv, i);
        let ds = xa_air_inst_dsts(ins);
        let as_ = xa_air_inst_args(ins);
        let dn = (if (pairp(ds) && tail(ds).is_none()) { nth(0, head(ds)) } else { None });
        let ent = if ((!dn.is_none()) &&
                lset.contains_key(dn) &&
                (xa_air_opt_licm_opstr(xa_air_inst_op(ins)) == "l.select") &&
                (xa_list_len(as_) == 3)) {
            lset.get(dn)
        } else {
            None
        };
        let rt = (
            pairp(ent) &&
            ((nth(1, as_) == vec![sym("var"), rnm]) && (nth(2, as_) == vec![sym("var"), nth(0, ent)]))
        );
        let rf = (
            pairp(ent) &&
            ((nth(2, as_) == vec![sym("var"), rnm]) && (nth(1, as_) == vec![sym("var"), nth(0, ent)]))
        );
        let hit = if al_truthy(&((if al_truthy(&(rt)) { rt } else { rf }))) {
            xa_air_opt_lv_cache_sel_match_p(nth(0, as_), rt, fv, nth(1, ent), nth(2, ent), fx)
        } else {
            None
        };
        xa_air_opt_lv_1b_sel_i(iv, al_wrap((i + 1)), n, rnm, fv, lset, fx, (if al_truthy(&(hit)) { al_wrap((cnt + 1)) } else { cnt }))
    }
}

/// Build map `lnm -> (cnm unm ula)` of single-use cache latch vars whose cache param `cnm` has only 3 total uses.
// local
fn xa_air_opt_lv_1b_sets(cks: Val, cm: Val, hps: Val, lp: Val, blocks: Val, nb: Val, lset: Val) -> Val {
    if cks.is_none() {
        lset
    } else {
        let ci = head(cks);
        let cnm = nth(0, nth(ci, hps));
        let ui = cm.get(ci);
        let la = nth(ci, lp[6]);
        let lnm = (if al_truthy(&(xa_air_opt_licm_var_p(la))) { nth(1, la) } else { None });
        let l1 = if ((!lnm.is_none()) &&
                (xa_air_opt_lv_var_uses(blocks, 0, nb, la, 0) == 1) &&
                (xa_air_opt_lv_var_uses(blocks, 0, nb, vec![sym("var"), cnm], 0) == 3)) {
            map_put(lset, lnm, vec![cnm, nth(0, nth(ui, hps)), nth(ui, lp[6])])
        } else {
            lset
        };
        xa_air_opt_lv_1b_sets(tail(cks), cm, hps, lp, blocks, nb, l1)
    }
}

/// Try Pattern 1B lazy-cache `l.alloc` elimination on body blocks `bids` of loop `lp`: returns rewritten `fn` or nil.
// local
fn xa_air_opt_lv_unbox_1b_bids(bids: Val, fn_: Val, fx: Val, lp: Val, lset: Val) -> Val {
    if bids.is_none() {
        None
    } else {
        let bid = head(bids);
        let blk = al_vec_ref(fx[0], bid);
        let hit = xa_air_opt_lv_unbox_1b_scan(xa_air_blk_insts(blk), 0, xa_air_blk_insts(blk).len(), lp, fx, lset);
        if hit.is_none() {
            xa_air_opt_lv_unbox_1b_bids(tail(bids), fn_, fx, lp, lset)
        } else {
            let pnm = nth(0, hit);
            let rnm = nth(1, hit);
            let blocks = fx[0];
            let nb = blocks.len();
            let nln = xa_air_opt_licm_fresh("lv_cn", "_", 0, fx[2], HashMap::new());
            let dd = map_put(map_put(HashMap::new(), pnm, true), rnm, true);
            let blks1 = xa_air_opt_lv_unbox_1b_blks(blocks, 0, nb, bid, nln, dd, pnm, None);
            let blks2 = xa_air_opt_apply_subst_blks(blks1, 0, nb, map_put(HashMap::new(), rnm, vec![sym("var"), nln]), None);
            let nfn = xa_air_opt_rebuild_fn(fn_, blks2);
            if al_truthy(&(xa_air_opt_loop_fn_ok_p(nfn))) {
                nfn
            } else {
                None
            }
        }
    }
}

/// Find a fresh `f64` box `rnm` in `iv[i..n)` used only in a matching cache-update `l.select`: `(list pnm rnm)` or nil.
// local
fn xa_air_opt_lv_unbox_1b_scan(iv: Val, i: i64, n: i64, lp: Val, fx: Val, lset: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(iv, i);
        let ds = xa_air_inst_dsts(ins);
        let rnm = if (pairp(ds) && tail(ds).is_none() && (xa_air_opt_licm_opstr(xa_air_inst_op(ins)) == "l.tag")) {
            nth(0, head(ds))
        } else {
            None
        };
        let bt = (if rnm.is_none() { None } else { xa_air_opt_lv_box_triple(rnm, lp, fx) });
        let blocks = fx[0];
        let nb = blocks.len();
        let tu = (if bt.is_none() { 0 } else { xa_air_opt_lv_var_uses(blocks, 0, nb, vec![sym("var"), rnm], 0) });
        let su = if (tu == 1) {
            xa_air_opt_lv_1b_sel_cnt(blocks, 0, nb, rnm, nth(1, bt), lset, fx, 0)
        } else {
            -1
        };
        if ((tu == 1) &&
            (tu == su) &&
            al_truthy(&(xa_air_opt_lv_facts_clean_p(blocks, 0, nb, map_put(map_put(HashMap::new(), nth(0, bt), true), rnm, true))))) {
            vec![nth(0, bt), rnm]
        } else {
            xa_air_opt_lv_unbox_1b_scan(iv, al_wrap((i + 1)), n, lp, fx, lset)
        }
    }
}

/// Drop dead box triple and prepend `(= (nln val) (h.const nil))` into block `tbid` across `blocks[b..nb)`.
// local
fn xa_air_opt_lv_unbox_1b_blks(blocks: Val, b: i64, nb: i64, tbid: i64, nln: Val, dd: Val, pnm: Val, acc: Val) -> Val {
    if (b >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let blk = al_vec_ref(blocks, b);
        let iv0 = xa_air_opt_lv_unbox_drop_i(xa_air_blk_insts(blk), 0, xa_air_blk_insts(blk).len(), dd, pnm, None);
        let iv = if (b == tbid) {
            xa_air_list_to_vec(
                cons(
                    xa_air_mk_inst(vec![vec![nln, "val"]], "h.const", vec![vec![sym("imm-nil")]], None, None, None),
                    xa_air_opt_lv_vec_to_list(iv0, 0, iv0.len(), None)
                )
            )
        } else {
            iv0
        };
        xa_air_opt_lv_unbox_1b_blks(blocks, al_wrap((b + 1)), nb, tbid, nln, dd, pnm, cons(
            xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                iv,
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            ),
            acc
        ))
    }
}

/// Convert instruction vector `iv[i..n)` to a list.
// local
fn xa_air_opt_lv_vec_to_list(iv: Val, i: i64, n: i64, acc: Val) -> Val {
    if (i >= n) {
        reverse(acc)
    } else {
        xa_air_opt_lv_vec_to_list(iv, al_wrap((i + 1)), n, cons(al_vec_ref(iv, i), acc))
    }
}

/// Try Pattern 1A or 1B unboxing across loop headers `hdrs`: returns rewritten `fn` or nil.
// local
fn xa_air_opt_lv_unbox_hdrs(hdrs: Val, fn_: Val, fx: Val) -> Val {
    if hdrs.is_none() {
        None
    } else {
        let lp = xa_air_opt_loop_rec(head(hdrs), fx);
        let iv = (if lp.is_none() { None } else { xa_air_opt_loop_iv(lp, fx) });
        let hps = (if lp.is_none() { None } else { xa_air_blk_params(al_vec_ref(fx[0], lp[0])) });
        let r1 = (if lp.is_none() { None } else { xa_air_opt_lv_unbox_1a_param(fn_, fx, lp, hps, 0) });
        if (!r1.is_none()) {
            r1
        } else {
            let cm = (if lp.is_none() { HashMap::new() } else { xa_air_opt_lv_mv_cache_map(lp, iv, fx) });
            let lset = if (cm.len() == 0) {
                None
            } else {
                xa_air_opt_lv_1b_sets(map_keys(cm), cm, hps, lp, fx[0], fx[0].len(), HashMap::new())
            };
            let r2 = if (lset.is_none() || (lset.len() == 0)) {
                None
            } else {
                xa_air_opt_lv_unbox_1b_bids(lp[2], fn_, fx, lp, lset)
            };
            if (!r2.is_none()) {
                r2
            } else {
                xa_air_opt_lv_unbox_hdrs(tail(hdrs), fn_, fx)
            }
        }
    }
}

/// Unbox loop-carried boxed-`f64` accumulators (Pattern 1A) and `raw-mv` lazy-cache boxes (Pattern 1B), up to `rem` rounds.
pub fn xa_air_opt_lv_unbox_f64_fn(fn_: Val, rem: i64) -> Val {
    let fx = if ((rem <= 0) || (xa_air_fn_blocks(fn_).len() > 400)) {
        None
    } else {
        xa_air_opt_loop_fcx(fn_)
    };
    if fx.is_none() {
        fn_
    } else {
        let nfn = xa_air_opt_lv_unbox_hdrs(xa_air_opt_licm_headers(fx[4], fx[6], None), fn_, fx);
        if nfn.is_none() {
            fn_
        } else {
            xa_air_opt_lv_unbox_f64_fn(nfn, al_wrap((rem - 1)))
        }
    }
}

/// Sum invariant offset list `invs` via `l.add.ovf`: returns `(list mo ovfs ms)` or nil.
pub fn xa_air_opt_lv_fr_sum_invs(invs: Val, lp: Val, fx: Val, am: Val, ms: Val, cur: Val, ovfs: Val) -> Val {
    if invs.is_none() {
        vec![cur, ovfs, ms]
    } else {
        let m = xa_air_opt_loop_mat(head(invs), lp, fx, am, ms, 0);
        if m.is_none() {
            None
        } else if cur.is_none() {
            xa_air_opt_lv_fr_sum_invs(tail(invs), lp, fx, am, tail(m), head(m), ovfs)
        } else {
            let ad = xa_air_opt_loop_emit2(tail(m), "lv_mo", "i64", "lv_mv", "b1", "l.add.ovf", vec![cur, head(m)], fx);
            xa_air_opt_lv_fr_sum_invs(tail(invs), lp, fx, am, nth(2, ad), nth(0, ad), cons(nth(1, ad), ovfs))
        }
    }
}

/// Emit bounds/overflow guards for each load `(base . invs)` in `lds`: `(list conds lmap ms)` or nil.
pub fn xa_air_opt_lv_fr_chk_lds(lds: Val, x0: Val, hlim: Val, iv: Val, lp: Val, fx: Val, am: Val, conds: Val, lmap: Val, ms: Val) -> Val {
    if lds.is_none() {
        vec![conds, lmap, ms]
    } else {
        let lk = head(lds);
        let mb = xa_air_opt_loop_mat(head(lk), lp, fx, am, ms, 0);
        let pval = iv[2];
        if mb.is_none() {
            None
        } else {
            let ln = xa_air_opt_loop_emit(
                tail(mb),
                "lv_ln",
                "i64",
                "l.load",
                vec![vec![sym("imm-type"), "i64"], head(mb), vec![sym("imm-i"), 3]],
                fx
            );
            let lm = if al_truthy(&(pval)) {
                xa_air_opt_loop_emit(tail(ln), "lv_l8", "i64", "l.shl", vec![head(ln), vec![sym("imm-i"), 3]], fx)
            } else {
                ln
            };
            if tail(lk).is_none() {
                let c0 = xa_air_opt_loop_emit(tail(lm), "lv_g0", "b1", "l.ge", vec![x0, vec![sym("imm-i"), 0]], fx);
                let c1 = xa_air_opt_loop_emit(tail(c0), "lv_lt", "b1", "l.lt", vec![hlim, head(lm)], fx);
                xa_air_opt_lv_fr_chk_lds(tail(lds), x0, hlim, iv, lp, fx, am, cons(head(c1), cons(head(c0), conds)), map_put(lmap, lk.to_string(), cons(head(mb), None)), tail(c1))
            } else {
                let sm = xa_air_opt_lv_fr_sum_invs(tail(lk), lp, fx, am, tail(lm), None, None);
                if sm.is_none() {
                    None
                } else {
                    let mo = nth(0, sm);
                    let lo = xa_air_opt_loop_emit2(nth(2, sm), "lv_lo", "i64", "lv_o0", "b1", "l.add.ovf", vec![mo, x0], fx);
                    let hi = xa_air_opt_loop_emit2(nth(2, lo), "lv_hi", "i64", "lv_o1", "b1", "l.add.ovf", vec![mo, hlim], fx);
                    let ovfs = cons(nth(1, hi), cons(nth(1, lo), nth(1, sm)));
                    let nf = xa_air_opt_lv_u_noflags(ovfs, nth(2, hi), fx, conds);
                    let c0 = xa_air_opt_loop_emit(tail(nf), "lv_g0", "b1", "l.ge", vec![nth(0, lo), vec![sym("imm-i"), 0]], fx);
                    let c1 = xa_air_opt_loop_emit(tail(c0), "lv_lt", "b1", "l.lt", vec![nth(0, hi), head(lm)], fx);
                    let al = if al_truthy(&(pval)) {
                        {
                            let an = xa_air_opt_loop_emit(tail(c1), "lv_an", "i64", "l.and", vec![nth(0, lo), vec![sym("imm-i"), 7]], fx);
                            let az = xa_air_opt_loop_emit(tail(an), "lv_az", "b1", "l.eq", vec![head(an), vec![sym("imm-i"), 0]], fx);
                            cons(cons(head(az), cons(head(c1), cons(head(c0), head(nf)))), tail(az))
                        }
                    } else {
                        cons(cons(head(c1), cons(head(c0), head(nf))), tail(c1))
                    };
                    let mob = if al_truthy(&(pval)) {
                        cons(mo, tail(al))
                    } else {
                        xa_air_opt_loop_emit(tail(al), "lv_mb", "i64", "l.shl", vec![mo, vec![sym("imm-i"), 3]], fx)
                    };
                    xa_air_opt_lv_fr_chk_lds(tail(lds), x0, hlim, iv, lp, fx, am, head(al), map_put(lmap, lk.to_string(), cons(head(mb), head(mob))), tail(mob))
                }
            }
        }
    }
}

/// Materialize & broadcast invariant `f64` scalar leaves `scs` into `smap` at `(vec f64 2)`: `(smap . ms)` or nil.
pub fn xa_air_opt_lv_fr_bcast(scs: Val, vty: Val, lp: Val, fx: Val, am: Val, smap: Val, ms: Val) -> Val {
    if scs.is_none() {
        cons(smap, ms)
    } else {
        let sc = head(scs);
        let m = if ((xa_air_opt_loop_def_op(sc, fx) == "l.bitcast") &&
                (xa_list_len(xa_air_opt_loop_def_args(sc, fx)) == 2) &&
                numberp(xa_air_opt_loop_imm(nth(1, xa_air_opt_loop_def_args(sc, fx))))) {
            xa_air_opt_loop_emit(ms, "lv_kf", "f64", "l.bitcast", xa_air_opt_loop_def_args(sc, fx), fx)
        } else {
            xa_air_opt_loop_mat(sc, lp, fx, am, ms, 0)
        };
        if m.is_none() {
            None
        } else {
            let vb = xa_air_opt_loop_emit(
                tail(m),
                "lv_vs",
                vty,
                "v.broadcast",
                vec![vec![sym("imm-type"), vty], head(m)],
                fx
            );
            xa_air_opt_lv_fr_bcast(tail(scs), vty, lp, fx, am, map_put(smap, sc.to_string(), head(vb)), tail(vb))
        }
    }
}

/// Finds the unique non-IV header parameter index modified on the latch edge of `lp`, or -1.
// local
fn xa_air_opt_lv_beq_sel_aidx(hps: Val, j: i64, iv_idx: i64, largs: Val, found: i64) -> i64 {
    if hps.is_none() {
        found
    } else if ((j == iv_idx) || (head(largs) == vec![sym("var"), nth(0, head(hps))])) {
        xa_air_opt_lv_beq_sel_aidx(tail(hps), al_wrap((j + 1)), iv_idx, tail(largs), found)
    } else if (found >= 0) {
        -1
    } else {
        xa_air_opt_lv_beq_sel_aidx(tail(hps), al_wrap((j + 1)), iv_idx, tail(largs), j)
    }
}

/// Recognizes a 2-block if-converted (`l.select`) byte-equal-count loop: returns `#(src tgt tagged-cmp off loff acc-idx acc-val)` or nil.
pub fn xa_air_opt_lv_match_beq_sel(lp: Val, iv: Val, fx: Val, tblk: Val, tterm: Val) -> Val {
    let hps = xa_air_blk_params(al_vec_ref(fx[0], lp[0]));
    let aidx = if ((!tblk.is_none()) &&
            al_truthy(&(xa_air_opt_lv_pure_blk_p(tblk))) &&
            (!tterm.is_none()) &&
            (xa_air_opt_licm_opstr(xa_air_term_op(tterm)) == "jump") &&
            (xa_air_opt_lv_mem_counts(xa_air_blk_insts(tblk), 0, xa_air_blk_insts(tblk).len(), 0, 0) == cons(1, 0))) {
        xa_air_opt_lv_beq_sel_aidx(hps, 0, iv[0], lp[6], -1)
    } else {
        -1
    };
    if (aidx < 0) {
        None
    } else {
        let hp = nth(aidx, hps);
        let anm = nth(0, hp);
        let aty = nth(1, hp);
        let aval = (aty == "val");
        let la = nth(aidx, lp[6]);
        let sa = if (xa_air_opt_loop_def_op(la, fx) == "l.select") {
            xa_air_opt_loop_def_args(la, fx)
        } else {
            None
        };
        let cop = if (pairp(sa) && (xa_list_len(sa) == 3)) {
            xa_air_opt_loop_def_op(nth(0, sa), fx)
        } else {
            ""
        };
        let inc = (if ((cop == "l.eq") && (nth(2, sa) == vec![sym("var"), anm])) { nth(1, sa) } else { (if ((cop == "l.ne") && (nth(1, sa) == vec![sym("var"), anm])) { nth(2, sa) } else { None }) });
        let eqa = (if inc.is_none() { None } else { xa_air_opt_loop_def_args(nth(0, sa), fx) });
        let ok2 = (pairp(eqa) && (xa_list_len(eqa) == 2));
        let b0 = if al_truthy(&(ok2)) {
            xa_air_opt_lv_byte_op(nth(0, eqa), "u8-vec", 11, lp, iv, fx)
        } else {
            None
        };
        let b1 = if (al_truthy(&(ok2)) && b0.is_none()) {
            xa_air_opt_lv_byte_op(nth(0, eqa), "string", 14, lp, iv, fx)
        } else {
            None
        };
        let b2 = if (al_truthy(&(ok2)) && b0.is_none() && b1.is_none()) {
            xa_air_opt_lv_byte_op(nth(1, eqa), "u8-vec", 11, lp, iv, fx)
        } else {
            None
        };
        let b3 = if (al_truthy(&(ok2)) && b0.is_none() && b1.is_none() && b2.is_none()) {
            xa_air_opt_lv_byte_op(nth(1, eqa), "string", 14, lp, iv, fx)
        } else {
            None
        };
        let bt = (if (!b0.is_none()) { b0 } else { (if (!b1.is_none()) { b1 } else { (if (!b2.is_none()) { b2 } else { b3 }) }) });
        let str_p = ((!b1.is_none()) || (!b3.is_none()));
        let tgt = (if ((!b0.is_none()) || (!b1.is_none())) { nth(1, eqa) } else { nth(0, eqa) });
        if ((!bt.is_none()) &&
            al_truthy(&(xa_air_opt_loop_inv_i64_p(tgt, lp, fx))) &&
            ((aty == "i64") ||
                (al_truthy(&(aval)) && al_truthy(&(xa_air_opt_loop_fix_param_p(anm, lp, fx))))) &&
            (xa_air_opt_loop_plain_step(inc, anm, aval, fx) == (if al_truthy(&(aval)) { 8 } else { 1 }))) {
            vec![
                head(bt),
                tgt,
                tail(bt),
                (if al_truthy(&(str_p)) { 14 } else { 11 }),
                (if al_truthy(&(str_p)) { 6 } else { 3 }),
                aidx,
                aval
            ]
        } else {
            None
        }
    }
}

