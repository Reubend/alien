// [Alien pure view (rust) | 229 fns, 0 structs | 0 effectful]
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
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Transitive operand lookup in `sub-m` (prevents multi-hop chains to deleted SSA defs).
// local
fn xa_air_r5_resolve_sub(op: Val, sub_m: Val, fuel: i64) -> Val {
    if ((fuel <= 0) || (!(al_eq(xa_air_v_op_tag(op), sym("var"))))) {
        op
    } else {
        let v = xa_air_v_op_arg1(op);
        if sub_m.contains_key(v) {
            xa_air_r5_resolve_sub(sub_m.get(v), sub_m, al_wrap((fuel - 1)))
        } else {
            op
        }
    }
}

/// Apply `sub-m` across all instructions and terminators of `blocks`.
pub fn xa_air_r5_sub_blks(blocks: Vec<Val>, b: i64, nb: i64, sub_m: Val, acc: Val) -> Val {
    if (b >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let blk = al_vec_ref(blocks, b);
        let tm = xa_air_blk_term(blk);
        let iv1 = xa_air_r2rl_sub_insts(xa_air_blk_insts(blk), sub_m);
        let tm1 = if tm.is_none() {
            None
        } else {
            xa_air_mk_term(
                xa_air_term_op(tm),
                xa_air_opt_subst_ops(xa_air_term_args(tm), sub_m, None),
                xa_air_term_src(tm),
                xa_air_term_attrs(tm)
            )
        };
        xa_air_r5_sub_blks(blocks, al_wrap((b + 1)), nb, sub_m, cons(
            xa_air_mk_blk(b, xa_air_blk_name(blk), xa_air_blk_params(blk), iv1, tm1, xa_air_blk_attrs(blk)),
            acc
        ))
    }
}

// local
fn xa_air_r5ca_i32_op_p(o: Val, i32v_m: Val) -> Val {
    let tg = xa_air_v_op_tag(o);
    if al_eq(tg, sym("var")) {
        i32v_m.contains_key(xa_air_v_op_arg1(o))
    } else if al_eq(tg, sym("imm-i")) {
        let k = xa_air_v_op_arg1(o);
        if al_truthy(&(xa_air_s3_fixnum_p(k))) {
            ((k >= -2147483648) && (k <= 2147483647))
        } else {
            None
        }
    } else {
        None
    }
}

// local
fn xa_air_r5ca_i32fix_p(fs: Val) -> Val {
    let rg = xa_air_opt_bw_range_fact(fs);
    if al_truthy(&(xa_air_r5sb_has_fix_p(fs))) {
        if (!rg.is_none()) {
            if al_truthy(&(xa_air_s3_fixnum_p(head(rg)))) {
                if al_truthy(&(xa_air_s3_fixnum_p(tail(rg)))) {
                    ((head(rg) >= -2147483648) && (tail(rg) <= 2147483647))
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

// local
fn xa_air_r5ca_scan_iv(vt: Val, iv: Vec<Val>, i: i64, n: i64, sx_m: Val, tr_m: Val, ac_m: Val, i32v_m: Val, vb32_m: Val) -> Val {
    if (i >= n) {
        vec![sx_m, tr_m, ac_m, i32v_m, vb32_m]
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let d = xa_air_r4_one_dst(ins);
        if d.is_none() {
            xa_air_r5ca_scan_iv(vt, iv, al_wrap((i + 1)), n, sx_m, tr_m, ac_m, i32v_m, vb32_m)
        } else {
            let is_sx = (
                (op == "l.sext") &&
                (
                    (xa_list_len(as_) == 2) &&
                    (
                        al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
                        (
                            ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "i64") &&
                            (
                                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
                                ((xa_air_v_op_type(nth(1, as_), vt)).to_string() == "i32")
                            )
                        )
                    )
                )
            );
            let sx1 = (if al_truthy(&(is_sx)) { map_put(sx_m, d, xa_air_v_op_arg1(nth(1, as_))) } else { sx_m });
            let vb1 = if ((op == "l.val.bits") &&
                    (xa_list_len(as_) == 1) &&
                    al_eq(xa_air_v_op_tag(head(as_)), sym("var")) &&
                    al_truthy(&(xa_air_r5ca_i32fix_p(xa_air_v_val_facts(xa_air_v_op_arg1(head(as_)), vt))))) {
                map_put(vb32_m, d, true)
            } else {
                vb32_m
            };
            let is_i32v = if al_truthy(&(is_sx)) {
                is_sx
            } else {
                al_or(
                    if (op == "l.select") {
                        if (xa_list_len(as_) == 3) {
                            if al_truthy(&(xa_air_r5ca_i32_op_p(nth(1, as_), i32v_m))) {
                                xa_air_r5ca_i32_op_p(nth(2, as_), i32v_m)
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
                        if (xa_list_len(as_) == 2) {
                            if al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) {
                                if al_truthy(&(if vb32_m.contains_key(xa_air_v_op_arg1(nth(0, as_))) {
                                        true
                                    } else {
                                        xa_air_r5ca_i32fix_p(xa_air_v_val_facts(xa_air_v_op_arg1(nth(0, as_)), vt))
                                    })) {
                                    (al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) && (xa_air_v_op_arg1(nth(1, as_)) == 3))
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
            };
            let iv1 = (if al_truthy(&(is_i32v)) { map_put(i32v_m, d, true) } else { i32v_m });
            let tr1 = if ((op == "l.trunc") &&
                    (xa_list_len(as_) == 2) &&
                    al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
                    ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "i32") &&
                    al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
                    ((xa_air_v_op_type(nth(1, as_), vt)).to_string() == "i64")) {
                map_put(tr_m, d, xa_air_v_op_arg1(nth(1, as_)))
            } else {
                tr_m
            };
            let ac1 = if ((op == "l.add") &&
                    (xa_list_len(as_) == 2) &&
                    (xa_air_v_dst_type(head(xa_air_inst_dsts(ins))).to_string() == "i64")) {
                {
                    let p0 = nth(0, as_);
                    let p1 = nth(1, as_);
                    if (al_eq(xa_air_v_op_tag(p0), sym("var")) &&
                        al_eq(xa_air_v_op_tag(p1), sym("imm-i")) &&
                        al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(p1)))) &&
                        (xa_air_v_op_arg1(p1) >= -262144) &&
                        (xa_air_v_op_arg1(p1) <= 262144)) {
                        map_put(ac_m, d, cons(xa_air_v_op_arg1(p0), xa_air_v_op_arg1(p1)))
                    } else if (al_eq(xa_air_v_op_tag(p1), sym("var")) &&
                        al_eq(xa_air_v_op_tag(p0), sym("imm-i")) &&
                        al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(p0)))) &&
                        (xa_air_v_op_arg1(p0) >= -262144) &&
                        (xa_air_v_op_arg1(p0) <= 262144)) {
                        map_put(ac_m, d, cons(xa_air_v_op_arg1(p1), xa_air_v_op_arg1(p0)))
                    } else {
                        ac_m
                    }
                }
            } else {
                ac_m
            };
            xa_air_r5ca_scan_iv(vt, iv, al_wrap((i + 1)), n, sx1, tr1, ac1, iv1, vb1)
        }
    }
}

// local
fn xa_air_r5ca_scan_rpo(rpo: Val, blocks: Vec<Val>, vt: Val, sx_m: Val, tr_m: Val, ac_m: Val, i32v_m: Val, vb32_m: Val) -> Val {
    if rpo.is_none() {
        vec![sx_m, tr_m, ac_m, i32v_m, vb32_m]
    } else {
        let iv = xa_air_blk_insts(al_vec_ref(blocks, head(rpo)));
        let r = xa_air_r5ca_scan_iv(vt, iv, 0, iv.len(), sx_m, tr_m, ac_m, i32v_m, vb32_m);
        xa_air_r5ca_scan_rpo(tail(rpo), blocks, vt, nth(0, r), nth(1, r), nth(2, r), nth(3, r), nth(4, r))
    }
}

/// Count uses of every SSA var across `blocks`.
pub fn xa_air_r5_uc_blks(blks: Vec<Val>, b: i64, nb: i64, m: Val) -> Val {
    if (b >= nb) {
        m
    } else {
        let blk = al_vec_ref(blks, b);
        let iv = xa_air_blk_insts(blk);
        let tm = xa_air_blk_term(blk);
        let m1 = xa_air_r5_uc_iv(iv, 0, iv.len(), m);
        let m2 = (if tm.is_none() { m1 } else { xa_air_r4sc_count_ops(xa_air_term_args(tm), m1) });
        xa_air_r5_uc_blks(blks, al_wrap((b + 1)), nb, m2)
    }
}

// local
fn xa_air_r5_uc_iv(iv: Vec<Val>, i: i64, n: i64, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        xa_air_r5_uc_iv(iv, al_wrap((i + 1)), n, xa_air_r4sc_count_ops(xa_air_inst_args(al_vec_ref(iv, i)), m))
    }
}

/// Reverse-unfold `(l.storex ty b s 4 (11+4*C) v)` -> `(l.storex ty b a 4 11 v)` when `a = (l.add s (i C))`
/// dominates and `s` has ONLY 2 uses (`a` and this `l.storex`), killing `s` at `a` so `add $C` runs in-place!
// local
fn xa_air_r5ca_addc_by_base(iv: Vec<Val>, i: i64, n: i64, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let d = xa_air_r4_one_dst(ins);
        if ((!d.is_none()) && (op == "l.add") && (xa_list_len(as_) == 2)) {
            let p0 = nth(0, as_);
            let p1 = nth(1, as_);
            if (al_eq(xa_air_v_op_tag(p0), sym("var")) &&
                al_eq(xa_air_v_op_tag(p1), sym("imm-i")) &&
                al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(p1)))) &&
                (xa_air_v_op_arg1(p1) > 0) &&
                (xa_air_v_op_arg1(p1) <= 1024)) {
                xa_air_r5ca_addc_by_base(iv, al_wrap((i + 1)), n, map_put(m, concat(xa_air_v_op_arg1(p0), ":", xa_air_v_op_arg1(p1).to_string()), cons(d, xa_air_v_op_arg1(p0))))
            } else if (al_eq(xa_air_v_op_tag(p1), sym("var")) &&
                al_eq(xa_air_v_op_tag(p0), sym("imm-i")) &&
                al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(p0)))) &&
                (xa_air_v_op_arg1(p0) > 0) &&
                (xa_air_v_op_arg1(p0) <= 1024)) {
                xa_air_r5ca_addc_by_base(iv, al_wrap((i + 1)), n, map_put(m, concat(xa_air_v_op_arg1(p1), ":", xa_air_v_op_arg1(p0).to_string()), cons(d, xa_air_v_op_arg1(p1))))
            } else {
                xa_air_r5ca_addc_by_base(iv, al_wrap((i + 1)), n, m)
            }
        } else {
            xa_air_r5ca_addc_by_base(iv, al_wrap((i + 1)), n, m)
        }
    }
}

// local
fn xa_air_r5ca_db_ps(ps: Val, b: i64, m: Val) -> Val {
    if ps.is_none() {
        m
    } else {
        xa_air_r5ca_db_ps(tail(ps), b, map_put(m, xa_air_v_param_name(head(ps)), b))
    }
}

pub fn xa_air_r5ca_def_blks(blks: Vec<Val>, b: i64, nb: i64, m: Val) -> Val {
    if (b >= nb) {
        m
    } else {
        let blk = al_vec_ref(blks, b);
        let m1 = xa_air_r5ca_db_ps(xa_air_blk_params(blk), b, m);
        xa_air_r5ca_def_blks(blks, al_wrap((b + 1)), nb, xa_air_r5ca_db_iv(xa_air_blk_insts(blk), 0, xa_air_blk_insts(blk).len(), b, m1))
    }
}

// local
fn xa_air_r5ca_db_iv(iv: Vec<Val>, i: i64, n: i64, b: i64, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        let d = xa_air_r4_one_dst(al_vec_ref(iv, i));
        xa_air_r5ca_db_iv(iv, al_wrap((i + 1)), n, b, (if d.is_none() { m } else { map_put(m, d, b) }))
    }
}

// local
fn xa_air_r5ca_scan_addb(rpo: Val, blks: Vec<Val>, m: Val) -> Val {
    if rpo.is_none() {
        m
    } else {
        let iv = xa_air_blk_insts(al_vec_ref(blks, head(rpo)));
        xa_air_r5ca_scan_addb(tail(rpo), blks, xa_air_r5ca_addc_by_base(iv, 0, iv.len(), m))
    }
}

/// Rewrite block `iv` in RPO:
///  (1) `d = l.trunc i32 (l.sext i64 x32)` -> sub `d -> x32`
///  (2) `d = l.sext i64 (l.trunc i32 (l.sext i64 x32))` -> sub `d -> sext`
///  (3) `l.loadx / l.storex ty b (l.add base c) scale off` -> `base, off + scale*c` ONLY when `uc[idx] == 1`
///  (4) `l.storex i32 b s 4 (11 + 4*c) v` -> `l.storex i32 b a 4 11 v` when dominating `a = (l.add s c)` exists and `uc[s] == 2`!
// local
fn xa_air_r5ca_rw_iv(iv: Vec<Val>, i: i64, n: i64, b: i64, idom: Val, nb: i64, sx_m: Val, i32v_m: Val, tr_m: Val, ac_m: Val, ab_m: Val, db_m: Val, uc_m: Val, sub_m: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        vec![(if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { iv }), sub_m, chg]
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let d = xa_air_r4_one_dst(ins);
        if ((op == "l.trunc") &&
            (!d.is_none()) &&
            xa_air_inst_facts(ins).is_none() &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
            ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "i32") &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            sx_m.contains_key(xa_air_v_op_arg1(nth(1, as_)))) {
            let rep = xa_air_r5_resolve_sub(vec![sym("var"), sx_m.get(xa_air_v_op_arg1(nth(1, as_)))], sub_m, 16);
            xa_air_r5ca_rw_iv(iv, al_wrap((i + 1)), n, b, idom, nb, sx_m, i32v_m, tr_m, ac_m, ab_m, db_m, uc_m, map_put(sub_m, d, rep), acc, true)
        } else if ((op == "l.sext") &&
            (!d.is_none()) &&
            xa_air_inst_facts(ins).is_none() &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
            ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "i64") &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            tr_m.contains_key(xa_air_v_op_arg1(nth(1, as_))) &&
            i32v_m.contains_key(tr_m.get(xa_air_v_op_arg1(nth(1, as_))))) {
            let rep = xa_air_r5_resolve_sub(vec![sym("var"), tr_m.get(xa_air_v_op_arg1(nth(1, as_)))], sub_m, 16);
            xa_air_r5ca_rw_iv(iv, al_wrap((i + 1)), n, b, idom, nb, sx_m, i32v_m, tr_m, ac_m, ab_m, db_m, uc_m, map_put(sub_m, d, rep), acc, true)
        } else if ((op == "l.storex") &&
            xa_air_inst_attrs(ins).is_none() &&
            (xa_list_len(as_) == 6) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
            ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "i32") &&
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var")) &&
            (uc_m.get(xa_air_v_op_arg1(nth(2, as_))) == 2) &&
            al_eq(xa_air_v_op_tag(nth(3, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(3, as_)) == 4) &&
            al_eq(xa_air_v_op_tag(nth(4, as_)), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(4, as_))))) &&
            (xa_air_v_op_arg1(nth(4, as_)) > 11) &&
            ((al_wrap((xa_air_v_op_arg1(nth(4, as_)) - 11)) & 3) == 0) &&
            al_truthy(&({
                let sv = xa_air_v_op_arg1(nth(2, as_));
                let c = al_div(al_wrap((xa_air_v_op_arg1(nth(4, as_)) - 11)), 4);
                let hit = ab_m.get(concat(sv, ":", c.to_string()));
                if (!hit.is_none()) {
                    {
                        let adb = db_m.get(head(hit));
                        if (!adb.is_none()) {
                            (if (!(adb == b)) { xa_air_r1_dom_p(adb, b, idom, nb) } else { None })
                        } else {
                            None
                        }
                    }
                } else {
                    None
                }
            }))) {
            let sv = xa_air_v_op_arg1(nth(2, as_));
            let c = al_div(al_wrap((xa_air_v_op_arg1(nth(4, as_)) - 11)), 4);
            let anm = head(ab_m.get(concat(sv, ":", c.to_string())));
            let ni = xa_air_mk_inst(
                None,
                "l.storex",
                vec![
                    nth(0, as_),
                    nth(1, as_),
                    vec![sym("var"), anm],
                    nth(3, as_),
                    vec![sym("imm-i"), 11],
                    nth(5, as_)
                ],
                None,
                xa_air_inst_src(ins),
                None
            );
            xa_air_r5ca_rw_iv(iv, al_wrap((i + 1)), n, b, idom, nb, sx_m, i32v_m, tr_m, ac_m, ab_m, db_m, uc_m, sub_m, cons(ni, acc), true)
        } else if (((op == "l.loadx") || (op == "l.storex")) &&
            xa_air_inst_attrs(ins).is_none() &&
            (xa_list_len(as_) >= 5) &&
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var")) &&
            ac_m.contains_key(xa_air_v_op_arg1(nth(2, as_))) &&
            (uc_m.get(xa_air_v_op_arg1(nth(2, as_))) == 1) &&
            al_eq(xa_air_v_op_tag(nth(3, as_)), sym("imm-i")) &&
            al_eq(xa_air_v_op_tag(nth(4, as_)), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(3, as_))))) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(4, as_)))))) {
            let sc = xa_air_v_op_arg1(nth(3, as_));
            let off = xa_air_v_op_arg1(nth(4, as_));
            let pr = ac_m.get(xa_air_v_op_arg1(nth(2, as_)));
            let c = tail(pr);
            let sc_ok = ((sc == 1) || ((sc == 2) || ((sc == 4) || (sc == 8))));
            let off2 = if (al_truthy(&(sc_ok)) && (off >= -1048576) && (off <= 1048576)) {
                al_wrap((off + al_wrap((sc * c))))
            } else {
                -1
            };
            if (al_truthy(&(sc_ok)) && (off2 >= 11) && (off2 <= 1048576)) {
                let as1 = if (op == "l.loadx") {
                    vec![nth(0, as_), nth(1, as_), vec![sym("var"), head(pr)], nth(3, as_), vec![sym("imm-i"), off2]]
                } else {
                    vec![
                        nth(0, as_),
                        nth(1, as_),
                        vec![sym("var"), head(pr)],
                        nth(3, as_),
                        vec![sym("imm-i"), off2],
                        nth(5, as_)
                    ]
                };
                let ni = xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    op,
                    as1,
                    xa_air_inst_facts(ins),
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins)
                );
                xa_air_r5ca_rw_iv(iv, al_wrap((i + 1)), n, b, idom, nb, sx_m, i32v_m, tr_m, ac_m, ab_m, db_m, uc_m, sub_m, cons(ni, acc), true)
            } else {
                xa_air_r5ca_rw_iv(iv, al_wrap((i + 1)), n, b, idom, nb, sx_m, i32v_m, tr_m, ac_m, ab_m, db_m, uc_m, sub_m, cons(ins, acc), chg)
            }
        } else {
            xa_air_r5ca_rw_iv(iv, al_wrap((i + 1)), n, b, idom, nb, sx_m, i32v_m, tr_m, ac_m, ab_m, db_m, uc_m, sub_m, cons(ins, acc), chg)
        }
    }
}

// local
fn xa_air_r5ca_rpo_loop(rpo: Val, blocks: Vec<Val>, idom: Val, nb: i64, sx_m: Val, i32v_m: Val, tr_m: Val, ac_m: Val, ab_m: Val, db_m: Val, uc_m: Val, sub_m: Val, edits: Val, chg: Val) -> Val {
    if rpo.is_none() {
        vec![edits, sub_m, chg]
    } else {
        let b = head(rpo);
        let blk = al_vec_ref(blocks, b);
        let iv = xa_air_blk_insts(blk);
        let r = xa_air_r5ca_rw_iv(iv, 0, iv.len(), b, idom, nb, sx_m, i32v_m, tr_m, ac_m, ab_m, db_m, uc_m, sub_m, None, None);
        let ed1 = if al_truthy(&(nth(2, r))) {
            map_put(edits, b, xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                nth(0, r),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            ))
        } else {
            edits
        };
        xa_air_r5ca_rpo_loop(tail(rpo), blocks, idom, nb, sx_m, i32v_m, tr_m, ac_m, ab_m, db_m, uc_m, nth(1, r), ed1, (if al_truthy(&(chg)) { chg } else { nth(2, r) }))
    }
}

pub fn xa_air_opt_r5_cast_addr_fn(fn_: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) {
        fn_
    } else {
        let blks = xa_air_fn_blocks(fn_);
        let nb = blks.len();
        if ((nb < 1) || (!(al_truthy(&(xa_air_r4_no_reg_p(blks, 0, nb)))))) {
            fn_
        } else {
            let bi = xa_air_fn_blkidx(fn_);
            let vt = xa_air_fn_valtbl(fn_);
            let pri = xa_air_opt_blks_pri(blks, bi);
            let rpo = nth(1, pri);
            let idom = nth(2, pri);
            if (!(xa_list_len(rpo) == nb)) {
                fn_
            } else {
                let sc = xa_air_r5ca_scan_rpo(rpo, blks, vt, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new());
                let ab_m = xa_air_r5ca_scan_addb(rpo, blks, HashMap::new());
                let db_m = xa_air_r5ca_def_blks(blks, 0, nb, HashMap::new());
                let uc_m = xa_air_r5_uc_blks(blks, 0, nb, HashMap::new());
                let rw = xa_air_r5ca_rpo_loop(rpo, blks, idom, nb, nth(0, sc), nth(3, sc), nth(1, sc), nth(2, sc), ab_m, db_m, uc_m, HashMap::new(), HashMap::new(), None);
                if (!(al_truthy(&(nth(2, rw))))) {
                    fn_
                } else {
                    let sub_m = nth(1, rw);
                    if ((sub_m.len() > 0) && (!(al_truthy(&(xa_air_r2u_facts_clean_p(fn_, blks, sub_m)))))) {
                        fn_
                    } else {
                        let b1 = xa_air_r2_apply_edits(blks, 0, nb, nth(0, rw), None);
                        let b2 = (if (sub_m.len() == 0) { b1 } else { xa_air_r5_sub_blks(b1, 0, nb, sub_m, None) });
                        xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn_, b2))
                    }
                }
            }
        }
    }
}

/// True when param `p` carries `(fix)` and `(range lo hi)` with `|lo|, |hi| <= 2^45`.
// local
fn xa_air_r5ua_ranged_fix_p(p: Val) -> Val {
    if ((!(xa_air_v_param_type(p).to_string() == "val")) || (xa_list_len(p) < 3)) {
        None
    } else {
        xa_air_r5ua_rf_facts(nth(2, p), None, None)
    }
}

// local
fn xa_air_r5ua_rf_facts(fs: Val, hf: Val, hr: Val) -> Val {
    if fs.is_none() {
        (if al_truthy(&(hf)) { hr } else { None })
    } else if (head(fs).to_string() == "fix") {
        xa_air_r5ua_rf_facts(tail(fs), true, hr)
    } else if (pairp(head(fs)) &&
        (head(head(fs)).to_string() == "range") &&
        (xa_list_len(head(fs)) == 3) &&
        al_truthy(&(xa_air_s3_fixnum_p(nth(1, head(fs))))) &&
        al_truthy(&(xa_air_s3_fixnum_p(nth(2, head(fs))))) &&
        (nth(1, head(fs)) >= -35184372088832) &&
        (nth(2, head(fs)) <= 35184372088832)) {
        xa_air_r5ua_rf_facts(tail(fs), hf, true)
    } else {
        xa_air_r5ua_rf_facts(tail(fs), hf, hr)
    }
}

/// True when block `tbid`'s param `pnm` at index `pidx` is passed ONLY `init-var` or `pnm` itself on every edge into `tbid`!
pub fn xa_air_r5ua_param_alias_of(blks: Vec<Val>, b: i64, nb: i64, tnm: Val, pidx: i64, pnm: Val, init_var: Val) -> Val {
    if (b >= nb) {
        true
    } else {
        let tm = xa_air_blk_term(al_vec_ref(blks, b));
        if (tm.is_none() ||
            al_truthy(&(xa_air_r5ua_ops_alias_p(xa_air_term_args(tm), tnm, pidx, pnm, init_var)))) {
            xa_air_r5ua_param_alias_of(blks, al_wrap((b + 1)), nb, tnm, pidx, pnm, init_var)
        } else {
            None
        }
    }
}

// local
fn xa_air_r5ua_ops_alias_p(ops: Val, tnm: Val, pidx: i64, pnm: Val, init_var: Val) -> Val {
    if ops.is_none() {
        true
    } else {
        let a = head(ops);
        let tg = xa_air_v_op_tag(a);
        if (al_eq(tg, sym("blk-ref")) && (xa_air_v_op_arg1(a).to_string() == tnm)) {
            let as_ = xa_air_v_op_arg2(a);
            if ((pidx < xa_list_len(as_)) &&
                al_eq(xa_air_v_op_tag(nth(pidx, as_)), sym("var")) &&
                ((xa_air_v_op_arg1(nth(pidx, as_)) == pnm) || (xa_air_v_op_arg1(nth(pidx, as_)) == init_var))) {
                xa_air_r5ua_ops_alias_p(tail(ops), tnm, pidx, pnm, init_var)
            } else {
                None
            }
        } else if al_eq(tg, sym("sw-arm")) {
            xa_air_r5ua_ops_alias_p(cons(nth(2, a), tail(ops)), tnm, pidx, pnm, init_var)
        } else {
            xa_air_r5ua_ops_alias_p(tail(ops), tnm, pidx, pnm, init_var)
        }
    }
}

/// Collect map `inv-rf`: `vnm -> entry-param-name` for every loop-invariant ranged-fix entry param AND every
/// loop-header block param proven identical to a loop-invariant ranged-fix entry param!
// local
fn xa_air_r5ua_collect_inv(blks: Vec<Val>, nb: i64, preds_m: Val, it: Val) -> Val {
    let b0 = blks[0];
    let b0nm = xa_air_blk_name(b0).to_string();
    let b0_np = preds_m.get(0).is_none();
    let m0 = xa_air_r5ua_b0_inv(xa_air_blk_params(b0), 0, blks, nb, b0nm, b0_np, HashMap::new());
    xa_air_r5ua_lh_inv(blks, 1, nb, it, m0)
}

// local
fn xa_air_r5ua_b0_inv(ps: Val, idx: i64, blks: Vec<Val>, nb: i64, b0nm: Val, b0_np: Val, m: Val) -> Val {
    if ps.is_none() {
        m
    } else {
        let p = head(ps);
        let pnm = xa_air_v_param_name(p);
        let m1 = if (al_truthy(&(xa_air_r5ua_ranged_fix_p(p))) &&
                (al_truthy(&(b0_np)) ||
                    al_truthy(&(xa_air_r5ua_param_alias_of(blks, 0, nb, b0nm, idx, pnm, pnm))))) {
            map_put(m, pnm, pnm)
        } else {
            m
        };
        xa_air_r5ua_b0_inv(tail(ps), al_wrap((idx + 1)), blks, nb, b0nm, b0_np, m1)
    }
}

// local
fn xa_air_r5ua_lh_inv(blks: Vec<Val>, b: i64, nb: i64, it: Val, m: Val) -> Val {
    if (b >= nb) {
        m
    } else {
        let blk = al_vec_ref(blks, b);
        let bnm = xa_air_blk_name(blk).to_string();
        if (al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))) || it.contains_key(bnm)) {
            xa_air_r5ua_lh_inv(blks, al_wrap((b + 1)), nb, it, m)
        } else {
            xa_air_r5ua_lh_inv(blks, al_wrap((b + 1)), nb, it, xa_air_r5ua_lh_ps(xa_air_blk_params(blk), 0, blks, nb, bnm, m))
        }
    }
}

/// Check whether block param `pnm` at `pidx` of `bnm` has all incoming args either `pnm` or one `ep` in `m`.
// local
fn xa_air_r5ua_find_ep(blks: Vec<Val>, b: i64, nb: i64, bnm: Val, pidx: i64, pnm: Val, m: Val, found: Val) -> Val {
    if (b >= nb) {
        found
    } else {
        let tm = xa_air_blk_term(al_vec_ref(blks, b));
        if tm.is_none() {
            xa_air_r5ua_find_ep(blks, al_wrap((b + 1)), nb, bnm, pidx, pnm, m, found)
        } else {
            let r = xa_air_r5ua_fep_ops(xa_air_term_args(tm), bnm, pidx, pnm, m, found);
            if al_eq(r, sym("bad")) {
                sym("bad")
            } else {
                xa_air_r5ua_find_ep(blks, al_wrap((b + 1)), nb, bnm, pidx, pnm, m, r)
            }
        }
    }
}

// local
fn xa_air_r5ua_fep_ops(ops: Val, bnm: Val, pidx: i64, pnm: Val, m: Val, found: Val) -> Val {
    if ops.is_none() {
        found
    } else {
        let a = head(ops);
        let tg = xa_air_v_op_tag(a);
        if (al_eq(tg, sym("blk-ref")) && (xa_air_v_op_arg1(a).to_string() == bnm)) {
            let as_ = xa_air_v_op_arg2(a);
            if ((pidx >= xa_list_len(as_)) || (!(al_eq(xa_air_v_op_tag(nth(pidx, as_)), sym("var"))))) {
                sym("bad")
            } else {
                let vn = xa_air_v_op_arg1(nth(pidx, as_));
                if (vn == pnm) {
                    xa_air_r5ua_fep_ops(tail(ops), bnm, pidx, pnm, m, found)
                } else if m.contains_key(vn) {
                    let ep = m.get(vn);
                    if (found.is_none() || (found == ep)) {
                        xa_air_r5ua_fep_ops(tail(ops), bnm, pidx, pnm, m, ep)
                    } else {
                        sym("bad")
                    }
                } else {
                    sym("bad")
                }
            }
        } else if al_eq(tg, sym("sw-arm")) {
            xa_air_r5ua_fep_ops(cons(nth(2, a), tail(ops)), bnm, pidx, pnm, m, found)
        } else {
            xa_air_r5ua_fep_ops(tail(ops), bnm, pidx, pnm, m, found)
        }
    }
}

// local
fn xa_air_r5ua_lh_ps(ps: Val, idx: i64, blks: Vec<Val>, nb: i64, bnm: Val, m: Val) -> Val {
    if ps.is_none() {
        m
    } else {
        let p = head(ps);
        let pnm = xa_air_v_param_name(p);
        let ep = if (xa_air_v_param_type(p).to_string() == "val") {
            xa_air_r5ua_find_ep(blks, 0, nb, bnm, idx, pnm, m, None)
        } else {
            None
        };
        let m1 = (if ((!ep.is_none()) && (!(al_eq(ep, sym("bad"))))) { map_put(m, pnm, ep) } else { m });
        xa_air_r5ua_lh_ps(tail(ps), al_wrap((idx + 1)), blks, nb, bnm, m1)
    }
}

/// Collect unboxed `i64` block params whose EVERY incoming arg is either `pnm`, `sext(i32)`, `sar (l.val.bits ranged-fix) 3`,
/// or an `i32`-range immediate -> proven signed width `<= 49` (or `<= 32` if `[-2^31, 2^31-1]`)!
// local
fn xa_air_r5ua_i32_bparams(blks: Vec<Val>, nb: i64, it: Val, sw_m: Val) -> Val {
    xa_air_r5ua_ibp_loop(blks, 1, nb, it, sw_m)
}

// local
fn xa_air_r5ua_ibp_loop(blks: Vec<Val>, b: i64, nb: i64, it: Val, sw_m: Val) -> Val {
    if (b >= nb) {
        sw_m
    } else {
        let blk = al_vec_ref(blks, b);
        let bnm = xa_air_blk_name(blk).to_string();
        if (al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))) || it.contains_key(bnm)) {
            xa_air_r5ua_ibp_loop(blks, al_wrap((b + 1)), nb, it, sw_m)
        } else {
            xa_air_r5ua_ibp_loop(blks, al_wrap((b + 1)), nb, it, xa_air_r5ua_ibp_ps(xa_air_blk_params(blk), 0, blks, nb, bnm, sw_m))
        }
    }
}

// local
fn xa_air_r5ua_ibp_ps(ps: Val, idx: i64, blks: Vec<Val>, nb: i64, bnm: Val, sw_m: Val) -> Val {
    if ps.is_none() {
        sw_m
    } else {
        let p = head(ps);
        let pnm = xa_air_v_param_name(p);
        let w = if (xa_air_v_param_type(p).to_string() == "i64") {
            xa_air_r5ua_ibp_width(blks, 0, nb, bnm, idx, pnm, sw_m, 0)
        } else {
            -1
        };
        let sw1 = (if ((w > 0) && (w <= 36)) { map_put(sw_m, pnm, w) } else { sw_m });
        xa_air_r5ua_ibp_ps(tail(ps), al_wrap((idx + 1)), blks, nb, bnm, sw1)
    }
}

// local
fn xa_air_r5ua_ibp_width(blks: Vec<Val>, b: i64, nb: i64, bnm: Val, pidx: i64, pnm: Val, sw_m: Val, mx: i64) -> Val {
    if ((mx < 0) || (b >= nb)) {
        mx
    } else {
        let tm = xa_air_blk_term(al_vec_ref(blks, b));
        if tm.is_none() {
            xa_air_r5ua_ibp_width(blks, al_wrap((b + 1)), nb, bnm, pidx, pnm, sw_m, mx)
        } else {
            let r = xa_air_r5ua_ibp_ops(xa_air_term_args(tm), bnm, pidx, pnm, sw_m, mx);
            xa_air_r5ua_ibp_width(blks, al_wrap((b + 1)), nb, bnm, pidx, pnm, sw_m, r)
        }
    }
}

// local
fn xa_air_r5ua_ibp_ops(ops: Val, bnm: Val, pidx: i64, pnm: Val, sw_m: Val, mx: i64) -> Val {
    if ((mx < 0) || ops.is_none()) {
        mx
    } else {
        let a = head(ops);
        let tg = xa_air_v_op_tag(a);
        if (al_eq(tg, sym("blk-ref")) && (xa_air_v_op_arg1(a).to_string() == bnm)) {
            let as_ = xa_air_v_op_arg2(a);
            if (pidx >= xa_list_len(as_)) {
                -1
            } else {
                let op = nth(pidx, as_);
                let otg = xa_air_v_op_tag(op);
                let w = (if (al_eq(otg, sym("var")) && (xa_air_v_op_arg1(op) == pnm)) { 1 } else { (if al_eq(otg, sym("var")) { {
                    let vw = sw_m.get(xa_air_v_op_arg1(op));
                    if vw.is_none() {
                        -1
                    } else {
                        vw
                    }
                } } else { (if al_eq(otg, sym("imm-i")) { {
                    let v = xa_air_v_op_arg1(op);
                    if (al_truthy(&(xa_air_s3_fixnum_p(v))) && (v >= -2147483648) && (v <= 2147483647)) {
                        32
                    } else {
                        -1
                    }
                } } else { -1 }) }) });
                if (w < 0) {
                    -1
                } else {
                    xa_air_r5ua_ibp_ops(tail(ops), bnm, pidx, pnm, sw_m, (if (w > mx) { w } else { mx }))
                }
            }
        } else if al_eq(tg, sym("sw-arm")) {
            xa_air_r5ua_ibp_ops(cons(nth(2, a), tail(ops)), bnm, pidx, pnm, sw_m, mx)
        } else {
            xa_air_r5ua_ibp_ops(tail(ops), bnm, pidx, pnm, sw_m, mx)
        }
    }
}

/// Check whether an operand `op` has a ZERO-COST / HOISTED untagged representation in `ut-m` (`'imm`, `'shl`, `'vb-inv`, `'bin`)!
// local
fn xa_air_r5ua_op_ut(op: Val, sw_m: Val, ut_m: Val) -> Val {
    let tg = xa_air_v_op_tag(op);
    if al_eq(tg, sym("var")) {
        let v = xa_air_v_op_arg1(op);
        if ut_m.contains_key(v) {
            cons(sw_m.get(v), ut_m.get(v))
        } else {
            None
        }
    } else if al_eq(tg, sym("imm-i")) {
        let c = xa_air_v_op_arg1(op);
        if (al_truthy(&(xa_air_s3_fixnum_p(c))) &&
            (c >= -1073741824) &&
            (c <= 1073741824) &&
            ((c & 7) == 0)) {
            cons(32, vec![sym("imm"), al_div(c, 8)])
        } else {
            None
        }
    } else {
        None
    }
}

/// True when param `p` carries `(fix)` and `(range lo hi)` with `-2^31 <= lo <= hi <= 2^31-1`.
// local
fn xa_air_r5ua_i32_fix_p(p: Val) -> Val {
    if ((!(xa_air_v_param_type(p).to_string() == "val")) || (xa_list_len(p) < 3)) {
        None
    } else {
        xa_air_r5ua_i32f_facts(nth(2, p), None, None)
    }
}

// local
fn xa_air_r5ua_i32f_facts(fs: Val, hf: Val, hr: Val) -> Val {
    if fs.is_none() {
        (if al_truthy(&(hf)) { hr } else { None })
    } else if (head(fs).to_string() == "fix") {
        xa_air_r5ua_i32f_facts(tail(fs), true, hr)
    } else if (pairp(head(fs)) &&
        (head(head(fs)).to_string() == "range") &&
        (xa_list_len(head(fs)) == 3) &&
        al_truthy(&(xa_air_s3_fixnum_p(nth(1, head(fs))))) &&
        al_truthy(&(xa_air_s3_fixnum_p(nth(2, head(fs))))) &&
        (nth(1, head(fs)) >= -2147483648) &&
        (nth(2, head(fs)) <= 2147483647)) {
        xa_air_r5ua_i32f_facts(tail(fs), hf, true)
    } else {
        xa_air_r5ua_i32f_facts(tail(fs), hf, hr)
    }
}

// local
fn xa_air_r5ua_collect_i32f(blks: Vec<Val>, b: i64, nb: i64, m: Val) -> Val {
    if (b >= nb) {
        m
    } else {
        xa_air_r5ua_collect_i32f(blks, al_wrap((b + 1)), nb, xa_air_r5ua_ci32_ps(xa_air_blk_params(al_vec_ref(blks, b)), m))
    }
}

// local
fn xa_air_r5ua_ci32_ps(ps: Val, m: Val) -> Val {
    if ps.is_none() {
        m
    } else {
        let p = head(ps);
        let m1 = if al_truthy(&(xa_air_r5ua_i32_fix_p(p))) {
            map_put(m, xa_air_v_param_name(p), true)
        } else {
            m
        };
        xa_air_r5ua_ci32_ps(tail(ps), m1)
    }
}

// local
fn xa_air_r5ua_scan_iv(vt: Val, iv: Vec<Val>, i: i64, n: i64, inv_rf: Val, i32f_m: Val, sw_m: Val, ut_m: Val) -> Val {
    if (i >= n) {
        vec![sw_m, ut_m]
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let d = xa_air_r4_one_dst(ins);
        let is_i64 = ((!d.is_none()) && (xa_air_v_dst_type(head(xa_air_inst_dsts(ins))).to_string() == "i64"));
        if (!al_truthy(&(is_i64))) {
            xa_air_r5ua_scan_iv(vt, iv, al_wrap((i + 1)), n, inv_rf, i32f_m, sw_m, ut_m)
        } else if ((op == "l.sext") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
            ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "i64") &&
            al_truthy(&({
                let sty = (xa_air_v_op_type(nth(1, as_), vt)).to_string();
                ((sty == "i32") || ((sty == "i16") || ((sty == "i8") || (sty == "b1"))))
            }))) {
            xa_air_r5ua_scan_iv(vt, iv, al_wrap((i + 1)), n, inv_rf, i32f_m, map_put(sw_m, d, 32), ut_m)
        } else if ((op == "l.sar") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == 3) &&
            al_truthy(&({
                let w0 = sw_m.get(xa_air_v_op_arg1(nth(0, as_)));
                ((!w0.is_none()) && ((w0 > 3) && (w0 <= 39)))
            }))) {
            xa_air_r5ua_scan_iv(vt, iv, al_wrap((i + 1)), n, inv_rf, i32f_m, map_put(sw_m, d, al_wrap((sw_m.get(xa_air_v_op_arg1(nth(0, as_))) - 3))), ut_m)
        } else if ((op == "l.val.bits") &&
            (xa_list_len(as_) == 1) &&
            al_eq(xa_air_v_op_tag(head(as_)), sym("var")) &&
            inv_rf.contains_key(xa_air_v_op_arg1(head(as_)))) {
            let vn = xa_air_v_op_arg1(head(as_));
            let ep = inv_rf.get(vn);
            let w = (if i32f_m.contains_key(vn) { 35 } else { 49 });
            xa_air_r5ua_scan_iv(vt, iv, al_wrap((i + 1)), n, inv_rf, i32f_m, map_put(sw_m, d, w), map_put(ut_m, d, vec![sym("vb"), ep]))
        } else if ((op == "l.val.bits") &&
            (xa_list_len(as_) == 1) &&
            al_eq(xa_air_v_op_tag(head(as_)), sym("var")) &&
            i32f_m.contains_key(xa_air_v_op_arg1(head(as_)))) {
            xa_air_r5ua_scan_iv(vt, iv, al_wrap((i + 1)), n, inv_rf, i32f_m, map_put(sw_m, d, 35), ut_m)
        } else if ((op == "l.shl") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))))) {
            let x = xa_air_v_op_arg1(nth(0, as_));
            let k = xa_air_v_op_arg1(nth(1, as_));
            let wx = sw_m.get(x);
            if ((!wx.is_none()) && (wx > 0) && (wx <= 36) && (k >= 3) && (k <= 16)) {
                xa_air_r5ua_scan_iv(vt, iv, al_wrap((i + 1)), n, inv_rf, i32f_m, map_put(sw_m, d, al_wrap((wx + k))), map_put(ut_m, d, vec![sym("shl"), x, k]))
            } else {
                xa_air_r5ua_scan_iv(vt, iv, al_wrap((i + 1)), n, inv_rf, i32f_m, sw_m, ut_m)
            }
        } else if (((op == "l.add") || (op == "l.sub")) && (xa_list_len(as_) == 2)) {
            let u0 = xa_air_r5ua_op_ut(nth(0, as_), sw_m, ut_m);
            let u1 = xa_air_r5ua_op_ut(nth(1, as_), sw_m, ut_m);
            if ((!u0.is_none()) && (!u1.is_none()) && (head(u0) <= 56) && (head(u1) <= 56)) {
                let mx = (if (head(u0) > head(u1)) { head(u0) } else { head(u1) });
                xa_air_r5ua_scan_iv(vt, iv, al_wrap((i + 1)), n, inv_rf, i32f_m, map_put(sw_m, d, al_wrap((mx + 1))), map_put(ut_m, d, vec![sym("bin"), op, tail(u0), tail(u1)]))
            } else {
                xa_air_r5ua_scan_iv(vt, iv, al_wrap((i + 1)), n, inv_rf, i32f_m, sw_m, ut_m)
            }
        } else {
            xa_air_r5ua_scan_iv(vt, iv, al_wrap((i + 1)), n, inv_rf, i32f_m, sw_m, ut_m)
        }
    }
}

pub fn xa_air_r5ua_scan_rpo(rpo: Val, blocks: Vec<Val>, vt: Val, inv_rf: Val, i32f_m: Val, sw_m: Val, ut_m: Val) -> Val {
    if rpo.is_none() {
        vec![sw_m, ut_m]
    } else {
        let iv = xa_air_blk_insts(al_vec_ref(blocks, head(rpo)));
        let r = xa_air_r5ua_scan_iv(vt, iv, 0, iv.len(), inv_rf, i32f_m, sw_m, ut_m);
        xa_air_r5ua_scan_rpo(tail(rpo), blocks, vt, inv_rf, i32f_m, nth(0, r), nth(1, r))
    }
}

// local
fn xa_air_r5ua_emit_leaf(node: Val, vt: Val, taken: Val, hoist_m: Val) -> Val {
    let tg = head(node);
    if al_eq(tg, sym("imm")) {
        vec![vec![sym("imm-i"), nth(1, node)], None, taken, hoist_m]
    } else if al_eq(tg, sym("shl")) {
        let x = nth(1, node);
        let k = nth(2, node);
        if (k == 3) {
            vec![vec![sym("var"), x], None, taken, hoist_m]
        } else {
            let tn = xa_air_opt_loop_fresh_blk("_r5us_", "", taken.len(), vt, taken);
            let ins = xa_air_mk_inst(
                vec![vec![tn, "i64"]],
                "l.shl",
                vec![vec![sym("var"), x], vec![sym("imm-i"), al_wrap((k - 3))]],
                None,
                None,
                None
            );
            vec![vec![sym("var"), tn], vec![ins], map_put(taken, tn, true), hoist_m]
        }
    } else if al_eq(tg, sym("vb")) {
        let ep = nth(1, node);
        if hoist_m.contains_key(ep) {
            vec![vec![sym("var"), nth(1, hoist_m.get(ep))], None, taken, hoist_m]
        } else {
            let hv = xa_air_opt_loop_fresh_blk("_r5hb_", "", taken.len(), vt, taken);
            let tk1 = map_put(taken, hv, true);
            let hs = xa_air_opt_loop_fresh_blk("_r5hs_", "", tk1.len(), vt, tk1);
            let tk2 = map_put(tk1, hs, true);
            vec![vec![sym("var"), hs], None, tk2, map_put(hoist_m, ep, vec![hv, hs])]
        }
    } else {
        None
    }
}

/// Depth-1 or depth-2 non-recursive untagged expression emitter (handles `base + (x<<k)` AND `(base + (x<<k)) + K8`!).
// local
fn xa_air_r5ua_emit_d1(node: Val, vt: Val, taken: Val, hoist_m: Val) -> Val {
    if (!(al_eq(head(node), sym("bin")))) {
        xa_air_r5ua_emit_leaf(node, vt, taken, hoist_m)
    } else {
        let r0 = xa_air_r5ua_emit_leaf(nth(2, node), vt, taken, hoist_m);
        if r0.is_none() {
            None
        } else {
            let r1 = xa_air_r5ua_emit_leaf(nth(3, node), vt, nth(2, r0), nth(3, r0));
            if r1.is_none() {
                None
            } else {
                let tn = xa_air_opt_loop_fresh_blk("_r5ua_", "", (nth(2, r1)).len(), vt, nth(2, r1));
                let ins = xa_air_mk_inst(vec![vec![tn, "i64"]], nth(1, node), vec![nth(0, r0), nth(0, r1)], None, None, None);
                vec![
                    vec![sym("var"), tn],
                    cons(ins, xa_append_fast(nth(1, r1), nth(1, r0))),
                    map_put(nth(2, r1), tn, true),
                    nth(3, r1)
                ]
            }
        }
    }
}

// local
fn xa_air_r5ua_emit_sub(node: Val, vt: Val, taken: Val, hoist_m: Val) -> Val {
    if (!(al_eq(head(node), sym("bin")))) {
        xa_air_r5ua_emit_leaf(node, vt, taken, hoist_m)
    } else {
        let r0 = xa_air_r5ua_emit_d1(nth(2, node), vt, taken, hoist_m);
        if r0.is_none() {
            None
        } else {
            let r1 = xa_air_r5ua_emit_d1(nth(3, node), vt, nth(2, r0), nth(3, r0));
            if r1.is_none() {
                None
            } else {
                let tn = xa_air_opt_loop_fresh_blk("_r5ua_", "", (nth(2, r1)).len(), vt, nth(2, r1));
                let ins = xa_air_mk_inst(vec![vec![tn, "i64"]], nth(1, node), vec![nth(0, r0), nth(0, r1)], None, None, None);
                vec![
                    vec![sym("var"), tn],
                    cons(ins, xa_append_fast(nth(1, r1), nth(1, r0))),
                    map_put(nth(2, r1), tn, true),
                    nth(3, r1)
                ]
            }
        }
    }
}

/// First pass on `blks`: fold `(l.ge (l.add d (i K)) (i 0))` (`0 <= K <= 1048576`) to TRUE when `d` is proven `sw <= 58`
/// and a dominating single-pred true-edge checked `(l.ult s L)` where `s = (l.sar d 3)` (`0 <= s < L <= 2^58 => d >= 0`)!
// local
fn xa_air_r5ua_collect_sar3(blks: Vec<Val>, b: i64, nb: i64, sw_m: Val, m: Val) -> Val {
    if (b >= nb) {
        m
    } else {
        xa_air_r5ua_collect_sar3(blks, al_wrap((b + 1)), nb, sw_m, xa_air_r5ua_cs3_iv(xa_air_blk_insts(al_vec_ref(blks, b)), 0, (xa_air_blk_insts(al_vec_ref(blks, b))).len(), sw_m, m))
    }
}

// local
fn xa_air_r5ua_cs3_iv(iv: Vec<Val>, i: i64, n: i64, sw_m: Val, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let d = xa_air_r4_one_dst(ins);
        if ((!d.is_none()) &&
            (op == "l.sar") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == 3) &&
            al_truthy(&({
                let w = sw_m.get(xa_air_v_op_arg1(nth(0, as_)));
                ((!w.is_none()) && (w <= 58))
            }))) {
            xa_air_r5ua_cs3_iv(iv, al_wrap((i + 1)), n, sw_m, map_put(m, d, xa_air_v_op_arg1(nth(0, as_))))
        } else {
            xa_air_r5ua_cs3_iv(iv, al_wrap((i + 1)), n, sw_m, m)
        }
    }
}

/// Collect set of `i64` vars proven to be `0 <= L <= 2^60`: vector lengths `(l.load i64 i32vec 3)` and
/// `(l.select cond (l.sub len K) 0)` ONLY when `cond` is literally `(l.uge len (i K))` for the exact same `(len, K)`!
// local
fn xa_air_r5ua_collect_pos_lim(fn_: Val, rpo: Val, blks: Vec<Val>, iv_set: Val, lset: Val) -> Val {
    if rpo.is_none() {
        lset
    } else {
        xa_air_r5ua_collect_pos_lim(fn_, tail(rpo), blks, iv_set, xa_air_r5ua_cpl_iv(xa_air_blk_insts(al_vec_ref(blks, head(rpo))), 0, (xa_air_blk_insts(al_vec_ref(blks, head(rpo)))).len(), iv_set, lset, HashMap::new(), HashMap::new()))
    }
}

// local
fn xa_air_r5ua_i32vec_params(ps: Val, m: Val) -> Val {
    if ps.is_none() {
        m
    } else {
        let p = head(ps);
        let pnm = xa_air_v_param_name(p);
        let ok = (if (xa_list_len(p) >= 3) { head(xa_air_r4_pvec_facts(nth(2, p), None, -1)) } else { None });
        xa_air_r5ua_i32vec_params(tail(ps), (if al_truthy(&(ok)) { map_put(m, pnm, true) } else { m }))
    }
}

// local
fn xa_air_r5ua_cpl_iv(iv: Vec<Val>, i: i64, n: i64, iv_set: Val, lset: Val, sub_m: Val, uge_m: Val) -> Val {
    if (i >= n) {
        lset
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let d = xa_air_r4_one_dst(ins);
        if ((!d.is_none()) &&
            (op == "l.load") &&
            (xa_list_len(as_) == 3) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
            ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "i64") &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            iv_set.contains_key(xa_air_v_op_arg1(nth(1, as_))) &&
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(2, as_)) == 3)) {
            xa_air_r5ua_cpl_iv(iv, al_wrap((i + 1)), n, iv_set, map_put(lset, d, true), sub_m, uge_m)
        } else if ((!d.is_none()) &&
            (op == "l.uge") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            lset.contains_key(xa_air_v_op_arg1(nth(0, as_))) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_))))) &&
            (xa_air_v_op_arg1(nth(1, as_)) >= 0) &&
            (xa_air_v_op_arg1(nth(1, as_)) <= 1048576)) {
            xa_air_r5ua_cpl_iv(iv, al_wrap((i + 1)), n, iv_set, lset, sub_m, map_put(uge_m, d, cons(xa_air_v_op_arg1(nth(0, as_)), xa_air_v_op_arg1(nth(1, as_)))))
        } else if ((!d.is_none()) &&
            (op == "l.sub") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            lset.contains_key(xa_air_v_op_arg1(nth(0, as_))) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_))))) &&
            (xa_air_v_op_arg1(nth(1, as_)) >= 0) &&
            (xa_air_v_op_arg1(nth(1, as_)) <= 1048576)) {
            xa_air_r5ua_cpl_iv(iv, al_wrap((i + 1)), n, iv_set, lset, map_put(sub_m, d, cons(xa_air_v_op_arg1(nth(0, as_)), xa_air_v_op_arg1(nth(1, as_)))), uge_m)
        } else if ((!d.is_none()) &&
            (op == "l.select") &&
            (xa_list_len(as_) == 3) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            uge_m.contains_key(xa_air_v_op_arg1(nth(0, as_))) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            sub_m.contains_key(xa_air_v_op_arg1(nth(1, as_))) &&
            (uge_m.get(xa_air_v_op_arg1(nth(0, as_))) == sub_m.get(xa_air_v_op_arg1(nth(1, as_)))) &&
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(2, as_)) == 0)) {
            xa_air_r5ua_cpl_iv(iv, al_wrap((i + 1)), n, iv_set, map_put(lset, d, true), sub_m, uge_m)
        } else {
            xa_air_r5ua_cpl_iv(iv, al_wrap((i + 1)), n, iv_set, lset, sub_m, uge_m)
        }
    }
}

/// Collect `c -> d` for `(c = l.ult s L)` where `s = (l.sar d 3)`, `d` has `sw <= 58`, and `0 <= L < 2^63`!
// local
fn xa_air_r5ua_collect_ult_d(blks: Vec<Val>, b: i64, nb: i64, sar3_m: Val, pos_lim: Val, m: Val) -> Val {
    if (b >= nb) {
        m
    } else {
        xa_air_r5ua_collect_ult_d(blks, al_wrap((b + 1)), nb, sar3_m, pos_lim, xa_air_r5ua_cud_iv(xa_air_blk_insts(al_vec_ref(blks, b)), 0, (xa_air_blk_insts(al_vec_ref(blks, b))).len(), sar3_m, pos_lim, m))
    }
}

// local
fn xa_air_r5ua_cud_iv(iv: Vec<Val>, i: i64, n: i64, sar3_m: Val, pos_lim: Val, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let d = xa_air_r4_one_dst(ins);
        if ((!d.is_none()) &&
            (op == "l.ult") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            sar3_m.contains_key(xa_air_v_op_arg1(nth(0, as_))) &&
            al_truthy(&({
                let op1 = nth(1, as_);
                if (al_eq(xa_air_v_op_tag(op1), sym("var")) && pos_lim.contains_key(xa_air_v_op_arg1(op1))) {
                    true
                } else {
                    if al_eq(xa_air_v_op_tag(op1), sym("imm-i")) {
                        if al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(op1)))) {
                            (xa_air_v_op_arg1(op1) >= 0)
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                }
            }))) {
            xa_air_r5ua_cud_iv(iv, al_wrap((i + 1)), n, sar3_m, pos_lim, map_put(m, d, sar3_m.get(xa_air_v_op_arg1(nth(0, as_)))))
        } else {
            xa_air_r5ua_cud_iv(iv, al_wrap((i + 1)), n, sar3_m, pos_lim, m)
        }
    }
}

// local
fn xa_air_r5ua_dom_nonneg_p(b: i64, blocks: Vec<Val>, idom: Val, pc: Val, it: Val, ult_d: Val, dnm: Val, fuel: i64) -> Val {
    if ((b <= 0) || (fuel <= 0)) {
        None
    } else {
        let p = (if vecp(idom) { al_vec_ref(idom, b) } else { idom.get(b) });
        if (p.is_none() || (p < 0) || (p == b)) {
            None
        } else {
            let pblk = al_vec_ref(blocks, p);
            let ptm = xa_air_blk_term(pblk);
            let bnm = (xa_air_blk_name(al_vec_ref(blocks, b))).to_string();
            let hit = (
                (pc.get(b) == 1) &&
                (
                    (!it.contains_key(bnm)) &&
                    (
                        (!ptm.is_none()) &&
                        (
                            (xa_air_term_op(ptm).to_string() == "br") &&
                            (
                                (xa_list_len(xa_air_term_args(ptm)) >= 3) &&
                                (
                                    al_eq(xa_air_v_op_tag(nth(0, xa_air_term_args(ptm))), sym("var")) &&
                                    (
                                        (ult_d.get(xa_air_v_op_arg1(nth(0, xa_air_term_args(ptm)))) == dnm) &&
                                        (
                                            al_eq(xa_air_v_op_tag(nth(1, xa_air_term_args(ptm))), sym("blk-ref")) &&
                                            (
                                                ((xa_air_v_op_arg1(nth(1, xa_air_term_args(ptm)))).to_string() == bnm) &&
                                                (
                                                    al_eq(xa_air_v_op_tag(nth(2, xa_air_term_args(ptm))), sym("blk-ref")) &&
                                                    (!((xa_air_v_op_arg1(nth(2, xa_air_term_args(ptm)))).to_string() == bnm))
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            );
            if al_truthy(&(hit)) {
                true
            } else {
                xa_air_r5ua_dom_nonneg_p(p, blocks, idom, pc, it, ult_d, dnm, al_wrap((fuel - 1)))
            }
        }
    }
}

/// Fold `(l.ge (l.add d (i K)) (i 0))` (`0 <= K <= 1048576`) when `d` is proven `0 <= d <= 2^58` by dominating `l.ult (d>>3) L`!
// local
fn xa_air_r5ua_fold_ge0_iv(iv: Vec<Val>, i: i64, n: i64, b: i64, blocks: Vec<Val>, idom: Val, pc: Val, it: Val, ult_d: Val, add_m: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        cons((if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { iv }), chg)
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let d = xa_air_r4_one_dst(ins);
        let add1 = if ((!d.is_none()) &&
                (op == "l.add") &&
                (xa_list_len(as_) == 2) &&
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
                al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_))))) &&
                (xa_air_v_op_arg1(nth(1, as_)) >= 0) &&
                (xa_air_v_op_arg1(nth(1, as_)) <= 1048576)) {
            map_put(add_m, d, xa_air_v_op_arg1(nth(0, as_)))
        } else {
            add_m
        };
        if ((!d.is_none()) &&
            xa_air_inst_facts(ins).is_none() &&
            (op == "l.ge") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == 0) &&
            al_truthy(&({
                let a0 = xa_air_v_op_arg1(nth(0, as_));
                let bd = (if add1.contains_key(a0) { add1.get(a0) } else { a0 });
                xa_air_r5ua_dom_nonneg_p(b, blocks, idom, pc, it, ult_d, bd, 24)
            }))) {
            let ni = xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                "l.eq",
                vec![vec![sym("imm-i"), 0], vec![sym("imm-i"), 0]],
                None,
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            );
            xa_air_r5ua_fold_ge0_iv(iv, al_wrap((i + 1)), n, b, blocks, idom, pc, it, ult_d, add1, cons(ni, acc), true)
        } else {
            xa_air_r5ua_fold_ge0_iv(iv, al_wrap((i + 1)), n, b, blocks, idom, pc, it, ult_d, add1, cons(ins, acc), chg)
        }
    }
}

// local
fn xa_air_r5ua_fold_ge0_blks(blks: Vec<Val>, b: i64, nb: i64, idom: Val, pc: Val, it: Val, ult_d: Val, acc: Val, chg: Val) -> Val {
    if (b >= nb) {
        cons((if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { blks }), chg)
    } else {
        let blk = al_vec_ref(blks, b);
        let iv = xa_air_blk_insts(blk);
        let r = xa_air_r5ua_fold_ge0_iv(iv, 0, iv.len(), b, blks, idom, pc, it, ult_d, HashMap::new(), None, None);
        if al_truthy(&(tail(r))) {
            xa_air_r5ua_fold_ge0_blks(blks, al_wrap((b + 1)), nb, idom, pc, it, ult_d, cons(
                xa_air_mk_blk(
                    b,
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    head(r),
                    xa_air_blk_term(blk),
                    xa_air_blk_attrs(blk)
                ),
                acc
            ), true)
        } else {
            xa_air_r5ua_fold_ge0_blks(blks, al_wrap((b + 1)), nb, idom, pc, it, ult_d, cons(blk, acc), chg)
        }
    }
}

/// Count non-cold uses of every SSA var (and map `d -> s` for `s = l.sar d 3` so cold-block uses of `d` can be
/// rematerialized as `(l.shl s 3)` right inside the cold block, completely killing `d` on the hot path!).
// local
fn xa_air_r5ua_hot_uc(blks: Vec<Val>, b: i64, nb: i64, m: Val) -> Val {
    if (b >= nb) {
        m
    } else {
        let blk = al_vec_ref(blks, b);
        if al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold"))) {
            xa_air_r5ua_hot_uc(blks, al_wrap((b + 1)), nb, m)
        } else {
            let iv = xa_air_blk_insts(blk);
            let tm = xa_air_blk_term(blk);
            let m1 = xa_air_r5_uc_iv(iv, 0, iv.len(), m);
            let m2 = (if tm.is_none() { m1 } else { xa_air_r4sc_count_ops(xa_air_term_args(tm), m1) });
            xa_air_r5ua_hot_uc(blks, al_wrap((b + 1)), nb, m2)
        }
    }
}

/// Verify every cold use of `d` lies in a block dominated by `s-blk` (so `(l.shl s 3)` is 100% SSA-valid!).
// local
fn xa_air_r5ua_cold_dom_ok(blks: Vec<Val>, b: i64, nb: i64, s_blk: i64, idom: Val, d: Val) -> Val {
    if (b >= nb) {
        true
    } else {
        let blk = al_vec_ref(blks, b);
        if (al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold"))) &&
            al_truthy(&(xa_air_r4jp_uses_in_p(vec![b], blks, d))) &&
            (!(al_truthy(&(xa_air_r1_dom_p(s_blk, b, idom, nb)))))) {
            None
        } else {
            xa_air_r5ua_cold_dom_ok(blks, al_wrap((b + 1)), nb, s_blk, idom, d)
        }
    }
}

/// Rematerialize `d` as `(l.shl s 3)` at top of each cold block that uses `d` (for every `(d -> s)` in `remat-m`)!
// local
fn xa_air_r5ua_remat_cold(blks: Vec<Val>, b: i64, nb: i64, remat_m: Val, vt: Val, taken: Val, acc: Val) -> Val {
    if (b >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let blk = al_vec_ref(blks, b);
        if (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold"))))) {
            xa_air_r5ua_remat_cold(blks, al_wrap((b + 1)), nb, remat_m, vt, taken, cons(blk, acc))
        } else {
            let rr = xa_air_r5ua_remat_one_blk(map_keys(remat_m), blk, b, remat_m, vt, taken, HashMap::new(), None);
            if (nth(2, rr)).is_none() {
                xa_air_r5ua_remat_cold(blks, al_wrap((b + 1)), nb, remat_m, vt, nth(0, rr), cons(blk, acc))
            } else {
                let sm = nth(1, rr);
                let iv0 = xa_air_blk_insts(blk);
                let tm0 = xa_air_blk_term(blk);
                let iv1 = xa_air_r2rl_sub_insts(iv0, sm);
                let tm1 = if tm0.is_none() {
                    None
                } else {
                    xa_air_mk_term(
                        xa_air_term_op(tm0),
                        xa_air_opt_subst_ops(xa_air_term_args(tm0), sm, None),
                        xa_air_term_src(tm0),
                        xa_air_term_attrs(tm0)
                    )
                };
                let iv2 = xa_air_list_to_vec(xa_append_fast(reverse(nth(2, rr)), reverse(xa_air_opt_gvn_prefix(iv1, 0, iv1.len(), None))));
                let nbk = xa_air_mk_blk(b, xa_air_blk_name(blk), xa_air_blk_params(blk), iv2, tm1, xa_air_blk_attrs(blk));
                xa_air_r5ua_remat_cold(blks, al_wrap((b + 1)), nb, remat_m, vt, nth(0, rr), cons(nbk, acc))
            }
        }
    }
}

// local
fn xa_air_r5ua_remat_one_blk(ks: Val, blk: Val, b: i64, remat_m: Val, vt: Val, taken: Val, sm: Val, ins_acc: Val) -> Val {
    if ks.is_none() {
        vec![taken, sm, ins_acc]
    } else {
        let d = head(ks);
        let s = remat_m.get(d);
        let iv = xa_air_blk_insts(blk);
        let tm = xa_air_blk_term(blk);
        let used = al_or(
            xa_air_r4jp_iv_uses(iv, 0, iv.len(), d),
            || (
                (!tm.is_none()) &&
                (xa_air_r4_collect_vars_ops(xa_air_term_args(tm), HashMap::new())).contains_key(d)
            )
        );
        if (!al_truthy(&(used))) {
            xa_air_r5ua_remat_one_blk(tail(ks), blk, b, remat_m, vt, taken, sm, ins_acc)
        } else {
            let tn = xa_air_opt_loop_fresh_blk("_r5rm_", "", al_wrap((b + taken.len())), vt, taken);
            let sh = xa_air_mk_inst(
                vec![vec![tn, "i64"]],
                "l.shl",
                vec![vec![sym("var"), s], vec![sym("imm-i"), 3]],
                None,
                None,
                None
            );
            xa_air_r5ua_remat_one_blk(tail(ks), blk, b, remat_m, vt, map_put(taken, tn, true), map_put(sm, d, vec![sym("var"), tn]), cons(sh, ins_acc))
        }
    }
}

/// Rewrite `(l.sar x 3)` when `x` is a `'bin` node in `ut-m` AND either `uc[x] == 1` OR `hot-uc[x] == 1` with all cold
/// uses dominated by `b` (rematerializing `x = s << 3` inside cold blocks so `x` dies 100% on the hot path!).
// local
fn xa_air_r5ua_rw_iv(iv: Vec<Val>, i: i64, n: i64, b: i64, blks: Vec<Val>, nb: i64, idom: Val, ut_m: Val, uc_m: Val, huc_m: Val, vt: Val, taken: Val, hoist_m: Val, remat_m: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        vec![
            (if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { iv }),
            taken,
            hoist_m,
            remat_m,
            chg
        ]
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let d = xa_air_r4_one_dst(ins);
        let x = if ((op == "l.sar") &&
                (!d.is_none()) &&
                xa_air_inst_facts(ins).is_none() &&
                (xa_air_v_dst_type(head(xa_air_inst_dsts(ins))).to_string() == "i64") &&
                (xa_list_len(as_) == 2) &&
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
                (xa_air_v_op_arg1(nth(1, as_)) == 3) &&
                ut_m.contains_key(xa_air_v_op_arg1(nth(0, as_))) &&
                al_eq(head(ut_m.get(xa_air_v_op_arg1(nth(0, as_)))), sym("bin"))) {
            xa_air_v_op_arg1(nth(0, as_))
        } else {
            None
        };
        let all_one = ((!x.is_none()) && (uc_m.get(x) == 1));
        let cold_ok = if (!x.is_none()) {
            if (!al_truthy(&(all_one))) {
                if (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blks, b)), "cold"))))) {
                    if (huc_m.get(x) == 1) {
                        if (!remat_m.contains_key(x)) {
                            xa_air_r5ua_cold_dom_ok(blks, 0, nb, b, idom, x)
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
        if (!(al_truthy(&(all_one)) || al_truthy(&(cold_ok)))) {
            xa_air_r5ua_rw_iv(iv, al_wrap((i + 1)), n, b, blks, nb, idom, ut_m, uc_m, huc_m, vt, taken, hoist_m, remat_m, cons(ins, acc), chg)
        } else {
            let node = ut_m.get(x);
            let r0 = xa_air_r5ua_emit_sub(nth(2, node), vt, taken, hoist_m);
            let r1 = if r0.is_none() {
                None
            } else {
                xa_air_r5ua_emit_sub(nth(3, node), vt, nth(2, r0), nth(3, r0))
            };
            if r1.is_none() {
                xa_air_r5ua_rw_iv(iv, al_wrap((i + 1)), n, b, blks, nb, idom, ut_m, uc_m, huc_m, vt, taken, hoist_m, remat_m, cons(ins, acc), chg)
            } else {
                let ni = xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    nth(1, node),
                    vec![nth(0, r0), nth(0, r1)],
                    None,
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins)
                );
                let a1 = xa_append_fast(nth(1, r0), acc);
                let a2 = xa_append_fast(nth(1, r1), a1);
                let rm1 = (if al_truthy(&(cold_ok)) { map_put(remat_m, x, d) } else { remat_m });
                xa_air_r5ua_rw_iv(iv, al_wrap((i + 1)), n, b, blks, nb, idom, ut_m, uc_m, huc_m, vt, nth(2, r1), nth(3, r1), rm1, cons(ni, a2), true)
            }
        }
    }
}

// local
fn xa_air_r5ua_rw_blks(blks: Vec<Val>, b: i64, nb: i64, idom: Val, ut_m: Val, uc_m: Val, huc_m: Val, vt: Val, taken: Val, hoist_m: Val, remat_m: Val, acc: Val, chg: Val) -> Val {
    if (b >= nb) {
        vec![
            (if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { blks }),
            hoist_m,
            remat_m,
            chg
        ]
    } else {
        let blk = al_vec_ref(blks, b);
        let iv = xa_air_blk_insts(blk);
        let r = xa_air_r5ua_rw_iv(iv, 0, iv.len(), b, blks, nb, idom, ut_m, uc_m, huc_m, vt, taken, hoist_m, remat_m, None, None);
        if al_truthy(&(nth(4, r))) {
            xa_air_r5ua_rw_blks(blks, al_wrap((b + 1)), nb, idom, ut_m, uc_m, huc_m, vt, nth(1, r), nth(2, r), nth(3, r), cons(
                xa_air_mk_blk(
                    b,
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    nth(0, r),
                    xa_air_blk_term(blk),
                    xa_air_blk_attrs(blk)
                ),
                acc
            ), true)
        } else {
            xa_air_r5ua_rw_blks(blks, al_wrap((b + 1)), nb, idom, ut_m, uc_m, huc_m, vt, nth(1, r), nth(2, r), nth(3, r), cons(blk, acc), chg)
        }
    }
}

// local
fn xa_air_r5ua_hoist_insts(ks: Val, hoist_m: Val, acc: Val) -> Val {
    if ks.is_none() {
        reverse(acc)
    } else {
        let pnm = head(ks);
        let pr = hoist_m.get(pnm);
        let hv = nth(0, pr);
        let hs = nth(1, pr);
        let i1 = xa_air_mk_inst(vec![vec![hv, "i64"]], "l.val.bits", vec![vec![sym("var"), pnm]], None, None, None);
        let i2 = xa_air_mk_inst(
            vec![vec![hs, "i64"]],
            "l.sar",
            vec![vec![sym("var"), hv], vec![sym("imm-i"), 3]],
            None,
            None,
            None
        );
        xa_air_r5ua_hoist_insts(tail(ks), hoist_m, cons(i2, cons(i1, acc)))
    }
}

// local
fn xa_air_r5ua_prefix_end(iv: Vec<Val>, i: i64, n: i64) -> Val {
    if (i >= n) {
        i
    } else {
        let op = (xa_air_inst_op(al_vec_ref(iv, i))).to_string();
        if ((op == "h.refine") || (op == "h.arena.enter") || (op == "h.arena.exit")) {
            xa_air_r5ua_prefix_end(iv, al_wrap((i + 1)), n)
        } else {
            i
        }
    }
}

// local
fn xa_air_r8ua_dist_iv(iv: Vec<Val>, i: i64, n: i64, b: i64, nb: i64, idom: Val, sd_m: Val, off_m: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        cons((if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { iv }), chg)
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let d = xa_air_r4_one_dst(ins);
        let ent = if ((!d.is_none()) &&
                xa_air_inst_facts(ins).is_none() &&
                (op == "l.sar") &&
                (xa_list_len(as_) == 2) &&
                (xa_air_v_dst_type(head(xa_air_inst_dsts(ins))).to_string() == "i64") &&
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
                (xa_air_v_op_arg1(nth(1, as_)) == 3)) {
            off_m.get(xa_air_v_op_arg1(nth(0, as_)))
        } else {
            None
        };
        let sd = (if ent.is_none() { None } else { sd_m.get(nth(1, ent)) });
        let dom_ok = if (!sd.is_none()) {
            {
                let bs = nth(1, sd);
                let is = nth(2, sd);
                if (bs == b) {
                    (is < i)
                } else {
                    xa_air_r1_dom_p(bs, b, idom, nb)
                }
            }
        } else {
            None
        };
        if (!al_truthy(&(dom_ok))) {
            xa_air_r8ua_dist_iv(iv, al_wrap((i + 1)), n, b, nb, idom, sd_m, off_m, cons(ins, acc), chg)
        } else {
            let ni = xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                nth(0, ent),
                vec![vec![sym("var"), nth(0, sd)], vec![sym("imm-i"), nth(2, ent)]],
                None,
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            );
            xa_air_r8ua_dist_iv(iv, al_wrap((i + 1)), n, b, nb, idom, sd_m, off_m, cons(ni, acc), true)
        }
    }
}

// local
fn xa_air_r8ua_dist_blks(blks: Vec<Val>, b: i64, nb: i64, idom: Val, sd_m: Val, off_m: Val, acc: Val, chg: Val) -> Val {
    if (b >= nb) {
        cons((if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { blks }), chg)
    } else {
        let blk = al_vec_ref(blks, b);
        let iv = xa_air_blk_insts(blk);
        let r = xa_air_r8ua_dist_iv(iv, 0, iv.len(), b, nb, idom, sd_m, off_m, None, None);
        if al_truthy(&(tail(r))) {
            xa_air_r8ua_dist_blks(blks, al_wrap((b + 1)), nb, idom, sd_m, off_m, cons(
                xa_air_mk_blk(
                    b,
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    head(r),
                    xa_air_blk_term(blk),
                    xa_air_blk_attrs(blk)
                ),
                acc
            ), true)
        } else {
            xa_air_r8ua_dist_blks(blks, al_wrap((b + 1)), nb, idom, sd_m, off_m, cons(blk, acc), chg)
        }
    }
}

// local
fn xa_air_r8ua_dist_pass(rpo: Val, blks: Vec<Val>, nb: i64, idom: Val, vt: Val, ut_m: Val) -> Val {
    let off_m = xa_air_r8ua_scan_off_blks(blks, 0, nb, ut_m, HashMap::new());
    if (off_m.len() == 0) {
        cons(blks, None)
    } else {
        let sd0 = xa_air_r8ua_scan_sars_rpo(rpo, blks, ut_m, HashMap::new());
        let cm = xa_air_r8ua_cnt_uses_blks(blks, 0, nb, idom, sd0, off_m, HashMap::new());
        let syn_m = xa_air_r8ua_mk_syn(map_keys(cm), cm, sd0, vt, HashMap::new(), HashMap::new());
        let b1 = (if (syn_m.len() == 0) { blks } else { xa_air_r8ua_ins_syn_blks(blks, 0, nb, syn_m, None) });
        let sd1 = if (syn_m.len() == 0) {
            sd0
        } else {
            xa_air_r8ua_scan_sars_rpo(rpo, b1, ut_m, HashMap::new())
        };
        if (sd1.len() == 0) {
            cons(blks, None)
        } else {
            let r = xa_air_r8ua_dist_blks(b1, 0, nb, idom, sd1, off_m, None, None);
            if al_truthy(&(tail(r))) {
                r
            } else {
                cons(blks, None)
            }
        }
    }
}

// local
fn xa_air_r5ua_round(fn_: Val, rem: i64) -> Val {
    if (rem <= 0) {
        fn_
    } else {
        let blks = xa_air_fn_blocks(fn_);
        let nb = blks.len();
        if ((nb < 1) || (!(al_truthy(&(xa_air_r4_no_reg_p(blks, 0, nb)))))) {
            fn_
        } else {
            let bi = xa_air_fn_blkidx(fn_);
            let vt = xa_air_fn_valtbl(fn_);
            let pri = xa_air_opt_blks_pri(blks, bi);
            let preds_m = nth(0, pri);
            let rpo = nth(1, pri);
            let idom = nth(2, pri);
            if (!(xa_list_len(rpo) == nb)) {
                fn_
            } else {
                let it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, HashMap::new());
                let pc = xa_air_opt_l_dp_pred_counts(blks, 0, nb, bi, HashMap::new());
                let inv_rf = xa_air_r5ua_collect_inv(blks, nb, preds_m, it);
                let i32f_m = xa_air_r5ua_collect_i32f(blks, 0, nb, HashMap::new());
                let sc0 = xa_air_r5ua_scan_rpo(rpo, blks, vt, inv_rf, i32f_m, HashMap::new(), HashMap::new());
                let sw1 = xa_air_r5ua_i32_bparams(blks, nb, it, nth(0, sc0));
                let sc1 = xa_air_r5ua_scan_rpo(rpo, blks, vt, inv_rf, i32f_m, sw1, HashMap::new());
                let iv_set = xa_air_r5ua_i32vec_params(xa_air_fn_params(fn_), HashMap::new());
                let pos_lim = xa_air_r5ua_collect_pos_lim(fn_, rpo, blks, iv_set, HashMap::new());
                let sar3_m = xa_air_r5ua_collect_sar3(blks, 0, nb, nth(0, sc1), HashMap::new());
                let ult_d = xa_air_r5ua_collect_ult_d(blks, 0, nb, sar3_m, pos_lim, HashMap::new());
                let gr = xa_air_r5ua_fold_ge0_blks(blks, 0, nb, idom, pc, it, ult_d, None, None);
                let f_mid = if al_truthy(&(tail(gr))) {
                    xa_air_opt_l_fn_core(xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn_, head(gr))))
                } else {
                    fn_
                };
                let blks1 = (if al_truthy(&(tail(gr))) { xa_air_fn_blocks(f_mid) } else { blks });
                let nb1 = blks1.len();
                let bi1 = (if al_truthy(&(tail(gr))) { xa_air_fn_blkidx(f_mid) } else { bi });
                let vt1 = (if al_truthy(&(tail(gr))) { xa_air_fn_valtbl(f_mid) } else { vt });
                let pri1 = (if al_truthy(&(tail(gr))) { xa_air_opt_blks_pri(blks1, bi1) } else { pri });
                let preds1 = nth(0, pri1);
                let rpo1 = nth(1, pri1);
                let idom1 = nth(2, pri1);
                if (!(xa_list_len(rpo1) == nb1)) {
                    f_mid
                } else {
                    let sc3 = if (!al_truthy(&(tail(gr)))) {
                        sc1
                    } else {
                        {
                            let it1 = xa_air_dbp_inst_tgts_blks(blks1, 0, nb1, HashMap::new());
                            let inv1 = xa_air_r5ua_collect_inv(blks1, nb1, preds1, it1);
                            let i32f1 = xa_air_r5ua_collect_i32f(blks1, 0, nb1, HashMap::new());
                            let sc2 = xa_air_r5ua_scan_rpo(rpo1, blks1, vt1, inv1, i32f1, HashMap::new(), HashMap::new());
                            let sw2 = xa_air_r5ua_i32_bparams(blks1, nb1, it1, nth(0, sc2));
                            xa_air_r5ua_scan_rpo(rpo1, blks1, vt1, inv1, i32f1, sw2, HashMap::new())
                        }
                    };
                    if ((nth(1, sc3)).len() == 0) {
                        f_mid
                    } else {
                        let dr = xa_air_r8ua_dist_pass(rpo1, blks1, nb1, idom1, vt1, nth(1, sc3));
                        if al_truthy(&(tail(dr))) {
                            xa_air_r5ua_round(xa_air_opt_l_cfg_dce(xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(f_mid, head(dr)))), al_wrap((rem - 1)))
                        } else {
                            let uc_m = xa_air_r5_uc_blks(blks1, 0, nb1, HashMap::new());
                            let huc_m = xa_air_r5ua_hot_uc(blks1, 0, nb1, HashMap::new());
                            let rw = xa_air_r5ua_rw_blks(blks1, 0, nb1, idom1, nth(1, sc3), uc_m, huc_m, vt1, HashMap::new(), HashMap::new(), HashMap::new(), None, None);
                            if (!(al_truthy(&(nth(3, rw))))) {
                                f_mid
                            } else {
                                let b1 = nth(0, rw);
                                let hm = nth(1, rw);
                                let rm = nth(2, rw);
                                let b1b = if (rm.len() == 0) {
                                    b1
                                } else {
                                    xa_air_r5ua_remat_cold(b1, 0, nb1, rm, vt1, HashMap::new(), None)
                                };
                                let b2 = if (hm.len() == 0) {
                                    b1b
                                } else {
                                    {
                                        let e0 = b1b[0];
                                        let iv0 = xa_air_blk_insts(e0);
                                        let n0 = iv0.len();
                                        let pe = xa_air_r5ua_prefix_end(iv0, 0, n0);
                                        let pre = reverse(xa_air_opt_gvn_prefix(iv0, 0, pe, None));
                                        let his = xa_air_r5ua_hoist_insts(map_keys(hm), hm, None);
                                        let tail_2 = reverse(xa_air_opt_gvn_prefix(iv0, pe, n0, None));
                                        let iv1 = xa_air_list_to_vec(xa_append_fast(pre, xa_append_fast(his, tail_2)));
                                        let ne0 = xa_air_mk_blk(
                                            0,
                                            xa_air_blk_name(e0),
                                            xa_air_blk_params(e0),
                                            iv1,
                                            xa_air_blk_term(e0),
                                            xa_air_blk_attrs(e0)
                                        );
                                        xa_air_r2_apply_edits(b1b, 0, nb1, map_put(HashMap::new(), 0, ne0), None)
                                    }
                                };
                                let f_next = xa_air_opt_l_cfg_dce(xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(f_mid, b2)));
                                xa_air_r5ua_round(f_next, al_wrap((rem - 1)))
                            }
                        }
                    }
                }
            }
        }
    }
}

pub fn xa_air_opt_r5_untag_affine_fn(fn_: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) {
        fn_
    } else {
        xa_air_r5ua_round(fn_, 4)
    }
}

// local
fn xa_air_r5rf_match(blks: Vec<Val>, b: i64, nb: i64, bi: Val, pc: Val, it: Val, fn_: Val, vt: Val) -> Val {
    let blk = al_vec_ref(blks, b);
    let iv = xa_air_blk_insts(blk);
    let n = iv.len();
    let tm = xa_air_blk_term(blk);
    if ((n < 1) ||
        tm.is_none() ||
        (!(xa_air_term_op(tm).to_string() == "br")) ||
        (!xa_air_term_attrs(tm).is_none())) {
        None
    } else {
        let ci = al_vec_ref(iv, al_wrap((n - 1)));
        let cd = xa_air_r4_one_dst(ci);
        let cas = xa_air_inst_args(ci);
        let tas = xa_air_term_args(tm);
        if (!((!cd.is_none()) &&
            xa_air_inst_facts(ci).is_none() &&
            (xa_air_inst_op(ci).to_string() == "l.ge") &&
            (xa_list_len(cas) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var")) &&
            ((xa_air_v_op_type(nth(0, cas), vt)).to_string() == "i64") &&
            al_eq(xa_air_v_op_tag(nth(1, cas)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(1, cas)) == -2147483648) &&
            (xa_list_len(tas) >= 3) &&
            al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, tas)) == cd) &&
            al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) &&
            (xa_air_v_op_arg2(nth(1, tas))).is_none() &&
            al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")))) {
            None
        } else {
            let x = xa_air_v_op_arg1(nth(0, cas));
            let b2id = bi.get((xa_air_v_op_arg1(nth(1, tas))).to_string());
            let fail_ref = nth(2, tas);
            if (b2id.is_none() ||
                (b2id == b) ||
                (b2id == 0) ||
                (!(pc.get(b2id) == 1)) ||
                it.contains_key((xa_air_blk_name(al_vec_ref(blks, b2id))).to_string())) {
                None
            } else {
                let b2 = al_vec_ref(blks, b2id);
                let iv2 = xa_air_blk_insts(b2);
                let tm2 = xa_air_blk_term(b2);
                if (pairp(xa_air_blk_params(b2)) ||
                    (!(iv2.len() == 1)) ||
                    al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(b2), "handler"))) ||
                    al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(b2), "loop-header"))) ||
                    tm2.is_none() ||
                    (!(xa_air_term_op(tm2).to_string() == "br")) ||
                    (!xa_air_term_attrs(tm2).is_none())) {
                    None
                } else {
                    let ci2 = iv2[0];
                    let cd2 = xa_air_r4_one_dst(ci2);
                    let cas2 = xa_air_inst_args(ci2);
                    let tas2 = xa_air_term_args(tm2);
                    if ((!cd2.is_none()) &&
                        xa_air_inst_facts(ci2).is_none() &&
                        (xa_air_inst_op(ci2).to_string() == "l.le") &&
                        (xa_list_len(cas2) == 2) &&
                        al_eq(xa_air_v_op_tag(nth(0, cas2)), sym("var")) &&
                        (xa_air_v_op_arg1(nth(0, cas2)) == x) &&
                        al_eq(xa_air_v_op_tag(nth(1, cas2)), sym("imm-i")) &&
                        (xa_air_v_op_arg1(nth(1, cas2)) == 2147483647) &&
                        (xa_list_len(tas2) >= 3) &&
                        al_eq(xa_air_v_op_tag(nth(0, tas2)), sym("var")) &&
                        (xa_air_v_op_arg1(nth(0, tas2)) == cd2) &&
                        al_eq(xa_air_v_op_tag(nth(1, tas2)), sym("blk-ref")) &&
                        (nth(2, tas2) == fail_ref) &&
                        (!((xa_air_r4_collect_vars_ops(xa_air_v_op_arg2(nth(1, tas2)), HashMap::new())).contains_key(cd2))) &&
                        (!((xa_air_r4_collect_vars_ops(xa_air_v_op_arg2(nth(2, tas2)), HashMap::new())).contains_key(cd2))) &&
                        (!((xa_air_r4_collect_vars_ops(xa_air_v_op_arg2(fail_ref), HashMap::new())).contains_key(cd))) &&
                        al_truthy(&(xa_air_r4jt_no_esc(blks, 0, nb, b, map_put(HashMap::new(), cd, true)))) &&
                        al_truthy(&(xa_air_r4jt_no_esc(blks, 0, nb, b2id, map_put(HashMap::new(), cd2, true)))) &&
                        al_truthy(&(xa_air_r2u_facts_clean_p(fn_, blks, map_put(map_put(HashMap::new(), cd, true), cd2, true))))) {
                        vec![x, nth(1, tas2), fail_ref]
                    } else {
                        None
                    }
                }
            }
        }
    }
}

// local
fn xa_air_r5rf_scan(fn_: Val, blks: Vec<Val>, b: i64, nb: i64, bi: Val, pc: Val, it: Val, vt: Val, taken: Val, acc: Val, chg: Val) -> Val {
    if (b >= nb) {
        cons((if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { blks }), chg)
    } else {
        let hit = xa_air_r5rf_match(blks, b, nb, bi, pc, it, fn_, vt);
        if hit.is_none() {
            xa_air_r5rf_scan(fn_, blks, al_wrap((b + 1)), nb, bi, pc, it, vt, taken, cons(al_vec_ref(blks, b), acc), chg)
        } else {
            let blk = al_vec_ref(blks, b);
            let iv = xa_air_blk_insts(blk);
            let n = iv.len();
            let x = nth(0, hit);
            let ok_ref = nth(1, hit);
            let fail_ref = nth(2, hit);
            let tn = xa_air_opt_loop_fresh_blk("_r5rt_", "", b, vt, taken);
            let tk1 = map_put(taken, tn, true);
            let sn = xa_air_opt_loop_fresh_blk("_r5rs_", "", b, vt, tk1);
            let tk2 = map_put(tk1, sn, true);
            let cn = xa_air_opt_loop_fresh_blk("_r5rc_", "", b, vt, tk2);
            let tk3 = map_put(tk2, cn, true);
            let pre = reverse(xa_air_opt_gvn_prefix(iv, 0, al_wrap((n - 1)), None));
            let i_tr = xa_air_mk_inst(
                vec![vec![tn, "i32"]],
                "l.trunc",
                vec![vec![sym("imm-type"), "i32"], vec![sym("var"), x]],
                None,
                None,
                None
            );
            let i_sx = xa_air_mk_inst(
                vec![vec![sn, "i64"]],
                "l.sext",
                vec![vec![sym("imm-type"), "i64"], vec![sym("var"), tn]],
                None,
                None,
                None
            );
            let i_eq = xa_air_mk_inst(
                vec![vec![cn, "b1"]],
                "l.eq",
                vec![vec![sym("var"), sn], vec![sym("var"), x]],
                None,
                None,
                None
            );
            let iv1 = xa_air_list_to_vec(xa_append_fast(pre, vec![i_tr, i_sx, i_eq]));
            let tm1 = xa_air_mk_term(
                "br",
                vec![vec![sym("var"), cn], ok_ref, fail_ref],
                xa_air_term_src(xa_air_blk_term(blk)),
                None
            );
            let nbk = xa_air_mk_blk(b, xa_air_blk_name(blk), xa_air_blk_params(blk), iv1, tm1, xa_air_blk_attrs(blk));
            xa_air_r5rf_scan(fn_, blks, al_wrap((b + 1)), nb, bi, pc, it, vt, tk3, cons(nbk, acc), true)
        }
    }
}

pub fn xa_air_opt_r5_i32_range_fuse_fn(fn_: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) {
        fn_
    } else {
        let blks = xa_air_fn_blocks(fn_);
        let nb = blks.len();
        if ((nb < 3) || (!(al_truthy(&(xa_air_r4_no_reg_p(blks, 0, nb)))))) {
            fn_
        } else {
            let bi = xa_air_fn_blkidx(fn_);
            let vt = xa_air_fn_valtbl(fn_);
            let pc = xa_air_opt_l_dp_pred_counts(blks, 0, nb, bi, HashMap::new());
            let it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, HashMap::new());
            let r = xa_air_r5rf_scan(fn_, blks, 0, nb, bi, pc, it, vt, HashMap::new(), None, None);
            if al_truthy(&(tail(r))) {
                xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn_, head(r)))
            } else {
                fn_
            }
        }
    }
}

/// Scan `blocks` for:
///  - `sh-m`: `s -> M` (`M = 2^k`) for `s = (l.shl x k)` (`1 <= k <= 6`) OR `s = (l.val.bits p)` where `p` has `(fix)` (`M = 8`)!
///  - `ac-m`: `a -> (cons s c)` for `a = (l.add s (i c))` (`s in sh-m`, `0 <= c <= 1048576`)
///  - `ul-m`: `cd -> (list s c L)` for `cd = (l.ult (l.add s c) (i L))`
///  - `ne-m`: `cd -> (cons s K)` for `cd = (l.eq s (i K))` / `(l.ne s (i K))` (`('eq s K)` / `('ne s K)`)
// local
fn xa_air_r5sb_fix_params(blks: Vec<Val>, b: i64, nb: i64, m: Val) -> Val {
    if (b >= nb) {
        m
    } else {
        xa_air_r5sb_fix_params(blks, al_wrap((b + 1)), nb, xa_air_r5sb_fp_ps(xa_air_blk_params(al_vec_ref(blks, b)), m))
    }
}

// local
fn xa_air_r5sb_fp_ps(ps: Val, m: Val) -> Val {
    if ps.is_none() {
        m
    } else {
        let p = head(ps);
        let pnm = xa_air_v_param_name(p);
        let is_fix = if (xa_air_v_param_type(p).to_string() == "val") {
            (if (xa_list_len(p) >= 3) { xa_air_r5sb_has_fix_p(nth(2, p)) } else { None })
        } else {
            None
        };
        xa_air_r5sb_fp_ps(tail(ps), (if al_truthy(&(is_fix)) { map_put(m, pnm, true) } else { m }))
    }
}

// local
fn xa_air_r5sb_has_fix_p(fs: Val) -> Val {
    if fs.is_none() {
        None
    } else if (head(fs).to_string() == "fix") {
        true
    } else {
        xa_air_r5sb_has_fix_p(tail(fs))
    }
}

// local
fn xa_air_r5sb_scan_iv(iv: Vec<Val>, i: i64, n: i64, fix_m: Val, sh_m: Val, ac_m: Val, ul_m: Val, eq_m: Val) -> Val {
    if (i >= n) {
        vec![sh_m, ac_m, ul_m, eq_m]
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let d = xa_air_r4_one_dst(ins);
        if d.is_none() {
            xa_air_r5sb_scan_iv(iv, al_wrap((i + 1)), n, fix_m, sh_m, ac_m, ul_m, eq_m)
        } else if ((op == "l.val.bits") &&
            (xa_list_len(as_) == 1) &&
            al_eq(xa_air_v_op_tag(head(as_)), sym("var")) &&
            fix_m.contains_key(xa_air_v_op_arg1(head(as_)))) {
            xa_air_r5sb_scan_iv(iv, al_wrap((i + 1)), n, fix_m, map_put(sh_m, d, 8), ac_m, ul_m, eq_m)
        } else if ((op == "l.shl") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_))))) &&
            (xa_air_v_op_arg1(nth(1, as_)) >= 1) &&
            (xa_air_v_op_arg1(nth(1, as_)) <= 6)) {
            xa_air_r5sb_scan_iv(iv, al_wrap((i + 1)), n, fix_m, map_put(sh_m, d, al_wrap((1 << (xa_air_v_op_arg1(nth(1, as_)) & 63)))), ac_m, ul_m, eq_m)
        } else if ((op == "l.add") && (xa_list_len(as_) == 2)) {
            let p0 = nth(0, as_);
            let p1 = nth(1, as_);
            if (al_eq(xa_air_v_op_tag(p0), sym("var")) &&
                sh_m.contains_key(xa_air_v_op_arg1(p0)) &&
                al_eq(xa_air_v_op_tag(p1), sym("imm-i")) &&
                al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(p1)))) &&
                (xa_air_v_op_arg1(p1) >= 0) &&
                (xa_air_v_op_arg1(p1) <= 1048576)) {
                xa_air_r5sb_scan_iv(iv, al_wrap((i + 1)), n, fix_m, sh_m, map_put(ac_m, d, cons(xa_air_v_op_arg1(p0), xa_air_v_op_arg1(p1))), ul_m, eq_m)
            } else if (al_eq(xa_air_v_op_tag(p1), sym("var")) &&
                sh_m.contains_key(xa_air_v_op_arg1(p1)) &&
                al_eq(xa_air_v_op_tag(p0), sym("imm-i")) &&
                al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(p0)))) &&
                (xa_air_v_op_arg1(p0) >= 0) &&
                (xa_air_v_op_arg1(p0) <= 1048576)) {
                xa_air_r5sb_scan_iv(iv, al_wrap((i + 1)), n, fix_m, sh_m, map_put(ac_m, d, cons(xa_air_v_op_arg1(p1), xa_air_v_op_arg1(p0))), ul_m, eq_m)
            } else {
                xa_air_r5sb_scan_iv(iv, al_wrap((i + 1)), n, fix_m, sh_m, ac_m, ul_m, eq_m)
            }
        } else if ((op == "l.ult") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_))))) &&
            (xa_air_v_op_arg1(nth(1, as_)) > 0) &&
            (xa_air_v_op_arg1(nth(1, as_)) <= 1048576)) {
            let v0 = xa_air_v_op_arg1(nth(0, as_));
            let lv = xa_air_v_op_arg1(nth(1, as_));
            let pr = ac_m.get(v0);
            if ((!pr.is_none()) && (tail(pr) < lv)) {
                xa_air_r5sb_scan_iv(iv, al_wrap((i + 1)), n, fix_m, sh_m, ac_m, map_put(ul_m, d, vec![head(pr), tail(pr), lv]), eq_m)
            } else if pr.is_none() {
                xa_air_r5sb_scan_iv(iv, al_wrap((i + 1)), n, fix_m, sh_m, ac_m, map_put(ul_m, d, vec![v0, 0, lv]), eq_m)
            } else {
                xa_air_r5sb_scan_iv(iv, al_wrap((i + 1)), n, fix_m, sh_m, ac_m, ul_m, eq_m)
            }
        } else if (((op == "l.eq") || (op == "l.ne")) &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))))) {
            xa_air_r5sb_scan_iv(iv, al_wrap((i + 1)), n, fix_m, sh_m, ac_m, ul_m, map_put(eq_m, d, vec![(op == "l.eq"), xa_air_v_op_arg1(nth(0, as_)), xa_air_v_op_arg1(nth(1, as_))]))
        } else {
            xa_air_r5sb_scan_iv(iv, al_wrap((i + 1)), n, fix_m, sh_m, ac_m, ul_m, eq_m)
        }
    }
}

// local
fn xa_air_r5sb_scan_rpo(rpo: Val, blocks: Vec<Val>, fix_m: Val, sh_m: Val, ac_m: Val, ul_m: Val, eq_m: Val) -> Val {
    if rpo.is_none() {
        vec![sh_m, ac_m, ul_m, eq_m]
    } else {
        let iv = xa_air_blk_insts(al_vec_ref(blocks, head(rpo)));
        let r = xa_air_r5sb_scan_iv(iv, 0, iv.len(), fix_m, sh_m, ac_m, ul_m, eq_m);
        xa_air_r5sb_scan_rpo(tail(rpo), blocks, fix_m, nth(0, r), nth(1, r), nth(2, r), nth(3, r))
    }
}

// local
fn xa_air_r5sb_dom_covered_p(b: i64, blocks: Vec<Val>, idom: Val, pc: Val, it: Val, ul_m: Val, s: Val, c2: i64, lv: i64, m: i64, fuel: i64) -> Val {
    if ((b <= 0) || (fuel <= 0)) {
        None
    } else {
        let p = (if vecp(idom) { al_vec_ref(idom, b) } else { idom.get(b) });
        if (p.is_none() || (p < 0) || (p == b)) {
            None
        } else {
            let pblk = al_vec_ref(blocks, p);
            let ptm = xa_air_blk_term(pblk);
            let bnm = (xa_air_blk_name(al_vec_ref(blocks, b))).to_string();
            let hit = if (pc.get(b) == 1) {
                if (!it.contains_key(bnm)) {
                    if (!ptm.is_none()) {
                        if (xa_air_term_op(ptm).to_string() == "br") {
                            if (xa_list_len(xa_air_term_args(ptm)) >= 3) {
                                if al_eq(xa_air_v_op_tag(nth(0, xa_air_term_args(ptm))), sym("var")) {
                                    if al_eq(xa_air_v_op_tag(nth(1, xa_air_term_args(ptm))), sym("blk-ref")) {
                                        if ((xa_air_v_op_arg1(nth(1, xa_air_term_args(ptm)))).to_string() == bnm) {
                                            if al_eq(xa_air_v_op_tag(nth(2, xa_air_term_args(ptm))), sym("blk-ref")) {
                                                if (!((xa_air_v_op_arg1(nth(2, xa_air_term_args(ptm)))).to_string() == bnm)) {
                                                    {
                                                        let u = ul_m.get(xa_air_v_op_arg1(nth(0, xa_air_term_args(ptm))));
                                                        if (!u.is_none()) {
                                                            if (nth(0, u) == s) {
                                                                {
                                                                    let c1 = nth(1, u);
                                                                    let l1 = nth(2, u);
                                                                    (
                                                                        (c1 >= 0) &&
                                                                        (
                                                                            (c2 >= 0) &&
                                                                            (
                                                                                (c1 < l1) &&
                                                                                (
                                                                                    (c2 < lv) &&
                                                                                    (
                                                                                        ((c1 == 0) && (al_wrap((l1 + c2)) <= lv)) ||
                                                                                        (
                                                                                            ((c1 == c2) && (l1 <= lv)) ||
                                                                                            (
                                                                                                (
                                                                                                    (m > 0) &&
                                                                                                    (
                                                                                                        (l1 <= lv) &&
                                                                                                        (
                                                                                                            (c1 <= c2) &&
                                                                                                            (al_div(al_wrap((al_wrap((l1 - 1)) - c1)), m) <= al_div(al_wrap((al_wrap((lv - 1)) - c2)), m))
                                                                                                        )
                                                                                                    )
                                                                                                ) ||
                                                                                                ((m > 0) && ((l1 <= lv) && ((c2 <= c1) && (al_div(c2, m) == al_div(c1, m)))))
                                                                                            )
                                                                                        )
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
            };
            if al_truthy(&(hit)) {
                true
            } else {
                xa_air_r5sb_dom_covered_p(p, blocks, idom, pc, it, ul_m, s, c2, lv, m, al_wrap((fuel - 1)))
            }
        }
    }
}

/// True when a dominating single-pred branch proves `s != kval`!
// local
fn xa_air_r5sb_dom_ne_p(b: i64, blocks: Vec<Val>, idom: Val, pc: Val, it: Val, eq_m: Val, s: Val, kval: i64, fuel: i64) -> Val {
    if ((b <= 0) || (fuel <= 0)) {
        None
    } else {
        let p = (if vecp(idom) { al_vec_ref(idom, b) } else { idom.get(b) });
        if (p.is_none() || (p < 0) || (p == b)) {
            None
        } else {
            let pblk = al_vec_ref(blocks, p);
            let ptm = xa_air_blk_term(pblk);
            let bnm = (xa_air_blk_name(al_vec_ref(blocks, b))).to_string();
            let hit = if (pc.get(b) == 1) {
                if (!it.contains_key(bnm)) {
                    if (!ptm.is_none()) {
                        if (xa_air_term_op(ptm).to_string() == "br") {
                            if (xa_list_len(xa_air_term_args(ptm)) >= 3) {
                                if al_eq(xa_air_v_op_tag(nth(0, xa_air_term_args(ptm))), sym("var")) {
                                    if al_eq(xa_air_v_op_tag(nth(1, xa_air_term_args(ptm))), sym("blk-ref")) {
                                        if al_eq(xa_air_v_op_tag(nth(2, xa_air_term_args(ptm))), sym("blk-ref")) {
                                            {
                                                let t_nm = (xa_air_v_op_arg1(nth(1, xa_air_term_args(ptm)))).to_string();
                                                let f_nm = (xa_air_v_op_arg1(nth(2, xa_air_term_args(ptm)))).to_string();
                                                let is_t = ((t_nm == bnm) && (!(f_nm == bnm)));
                                                let is_f = ((f_nm == bnm) && (!(t_nm == bnm)));
                                                let eqi = eq_m.get(xa_air_v_op_arg1(nth(0, xa_air_term_args(ptm))));
                                                if (!eqi.is_none()) {
                                                    if (nth(1, eqi) == s) {
                                                        if (nth(2, eqi) == kval) {
                                                            al_or(
                                                                (if al_truthy(&(nth(0, eqi))) { is_f } else { None }),
                                                                || (if (!(al_truthy(&(nth(0, eqi))))) { is_t } else { None })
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
            };
            if al_truthy(&(hit)) {
                true
            } else {
                xa_air_r5sb_dom_ne_p(p, blocks, idom, pc, it, eq_m, s, kval, al_wrap((fuel - 1)))
            }
        }
    }
}

/// Rewrite `(l.ult (l.add s c) (i L))`:
///   (R5-5) dominated same-bucket stride BCE -> `(l.eq (i 0) (i 0))` (TRUE)
///   (R5-6) `0 < c <= M` and (`c < M` or `s != -M` dominates) -> `(l.ult s (i (L - c)))` (drops `lea c(s)`!)
// local
fn xa_air_r5sb_rw_iv(iv: Vec<Val>, i: i64, n: i64, b: i64, blocks: Vec<Val>, idom: Val, pc: Val, it: Val, sh_m: Val, ul_m: Val, eq_m: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        cons((if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { iv }), chg)
    } else {
        let ins = al_vec_ref(iv, i);
        let d = xa_air_r4_one_dst(ins);
        let u = (if d.is_none() { None } else { ul_m.get(d) });
        if (u.is_none() || (!xa_air_inst_facts(ins).is_none())) {
            xa_air_r5sb_rw_iv(iv, al_wrap((i + 1)), n, b, blocks, idom, pc, it, sh_m, ul_m, eq_m, cons(ins, acc), chg)
        } else {
            let s = nth(0, u);
            let c = nth(1, u);
            let lv = nth(2, u);
            let m0 = sh_m.get(s);
            let m = (if m0.is_none() { 0 } else { m0 });
            if al_truthy(&(xa_air_r5sb_dom_covered_p(b, blocks, idom, pc, it, ul_m, s, c, lv, m, 48))) {
                let ni = xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    "l.eq",
                    vec![vec![sym("imm-i"), 0], vec![sym("imm-i"), 0]],
                    None,
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins)
                );
                xa_air_r5sb_rw_iv(iv, al_wrap((i + 1)), n, b, blocks, idom, pc, it, sh_m, ul_m, eq_m, cons(ni, acc), true)
            } else if ((m > 0) &&
                (c > 0) &&
                (c <= m) &&
                (c < lv) &&
                ((c < m) ||
                    al_truthy(&(xa_air_r5sb_dom_ne_p(b, blocks, idom, pc, it, eq_m, s, al_wrap((0 - m)), 24))))) {
                let ni = xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    "l.ult",
                    vec![vec![sym("var"), s], vec![sym("imm-i"), al_wrap((lv - c))]],
                    None,
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins)
                );
                xa_air_r5sb_rw_iv(iv, al_wrap((i + 1)), n, b, blocks, idom, pc, it, sh_m, ul_m, eq_m, cons(ni, acc), true)
            } else {
                xa_air_r5sb_rw_iv(iv, al_wrap((i + 1)), n, b, blocks, idom, pc, it, sh_m, ul_m, eq_m, cons(ins, acc), chg)
            }
        }
    }
}

// local
fn xa_air_r5sb_rw_blks(blks: Vec<Val>, b: i64, nb: i64, idom: Val, pc: Val, it: Val, sh_m: Val, ul_m: Val, eq_m: Val, acc: Val, chg: Val) -> Val {
    if (b >= nb) {
        cons((if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { blks }), chg)
    } else {
        let blk = al_vec_ref(blks, b);
        let iv = xa_air_blk_insts(blk);
        let r = xa_air_r5sb_rw_iv(iv, 0, iv.len(), b, blks, idom, pc, it, sh_m, ul_m, eq_m, None, None);
        if al_truthy(&(tail(r))) {
            xa_air_r5sb_rw_blks(blks, al_wrap((b + 1)), nb, idom, pc, it, sh_m, ul_m, eq_m, cons(
                xa_air_mk_blk(
                    b,
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    head(r),
                    xa_air_blk_term(blk),
                    xa_air_blk_attrs(blk)
                ),
                acc
            ), true)
        } else {
            xa_air_r5sb_rw_blks(blks, al_wrap((b + 1)), nb, idom, pc, it, sh_m, ul_m, eq_m, cons(blk, acc), chg)
        }
    }
}

pub fn xa_air_opt_r5_stride_bce_fn(fn_: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) {
        fn_
    } else {
        let blks = xa_air_fn_blocks(fn_);
        let nb = blks.len();
        if ((nb < 3) || (!(al_truthy(&(xa_air_r4_no_reg_p(blks, 0, nb)))))) {
            fn_
        } else {
            let bi = xa_air_fn_blkidx(fn_);
            let pri = xa_air_opt_blks_pri(blks, bi);
            let rpo = nth(1, pri);
            let idom = nth(2, pri);
            if (!(xa_list_len(rpo) == nb)) {
                fn_
            } else {
                let pc = xa_air_opt_l_dp_pred_counts(blks, 0, nb, bi, HashMap::new());
                let it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, HashMap::new());
                let fix_m = xa_air_r5sb_fix_params(blks, 0, nb, HashMap::new());
                let sc = xa_air_r5sb_scan_rpo(rpo, blks, fix_m, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new());
                let r = xa_air_r5sb_rw_blks(blks, 0, nb, idom, pc, it, nth(0, sc), nth(2, sc), nth(3, sc), None, None);
                if al_truthy(&(tail(r))) {
                    xa_air_opt_l_fn_core(xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn_, head(r))))
                } else {
                    fn_
                }
            }
        }
    }
}

/// Collect `v -> w` for every `v = (l.fix.word w)` carrying `(attr tag0 t)` (where `l.val.bits(v) == w` identically!).
// local
fn xa_air_r5ub_tag0_fws(blks: Vec<Val>, b: i64, nb: i64, m: Val) -> Val {
    if (b >= nb) {
        m
    } else {
        xa_air_r5ub_tag0_fws(blks, al_wrap((b + 1)), nb, xa_air_r5ub_t0_iv(xa_air_blk_insts(al_vec_ref(blks, b)), 0, (xa_air_blk_insts(al_vec_ref(blks, b))).len(), m))
    }
}

/// Verify `(attr tag0 t)` explicitly (reject `(attr tag0 nil)`!).
// local
fn xa_air_r5ub_tag0_true_p(attrs: Val) -> Val {
    if attrs.is_none() {
        None
    } else if (pairp(head(attrs)) &&
        (head(head(attrs)).to_string() == "tag0") &&
        pairp(tail(head(attrs))) &&
        al_eq(head(tail(head(attrs))), true)) {
        true
    } else {
        xa_air_r5ub_tag0_true_p(tail(attrs))
    }
}

// local
fn xa_air_r5ub_t0_iv(iv: Vec<Val>, i: i64, n: i64, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        let ins = al_vec_ref(iv, i);
        let d = xa_air_r4_one_dst(ins);
        let as_ = xa_air_inst_args(ins);
        if ((!d.is_none()) &&
            (xa_air_inst_op(ins).to_string() == "l.fix.word") &&
            (xa_list_len(as_) == 1) &&
            al_eq(xa_air_v_op_tag(head(as_)), sym("var")) &&
            al_truthy(&(xa_air_r5ub_tag0_true_p(xa_air_inst_attrs(ins))))) {
            xa_air_r5ub_t0_iv(iv, al_wrap((i + 1)), n, map_put(m, d, xa_air_v_op_arg1(head(as_))))
        } else {
            xa_air_r5ub_t0_iv(iv, al_wrap((i + 1)), n, m)
        }
    }
}

/// Check every edge targeting `hnm` at param index `k`: every arg must be a `var`; backedges (dominated by `hbid`)
/// MUST pass a `tag0` `l.fix.word` var (so zero `l.val.bits` is ever inserted inside the loop!).
// local
fn xa_air_r5ub_edges_ok(blks: Vec<Val>, b: i64, nb: i64, hbid: i64, hnm: Val, k: i64, idom: Val, t0_m: Val) -> Val {
    if (b >= nb) {
        true
    } else {
        let tm = xa_air_blk_term(al_vec_ref(blks, b));
        if (tm.is_none() ||
            al_truthy(&(xa_air_r5ub_ops_ok(xa_air_term_args(tm), b, hbid, hnm, k, idom, nb, t0_m)))) {
            xa_air_r5ub_edges_ok(blks, al_wrap((b + 1)), nb, hbid, hnm, k, idom, t0_m)
        } else {
            None
        }
    }
}

// local
fn xa_air_r5ub_ops_ok(ops: Val, b: i64, hbid: i64, hnm: Val, k: i64, idom: Val, nb: i64, t0_m: Val) -> Val {
    if ops.is_none() {
        true
    } else {
        let a = head(ops);
        let tg = xa_air_v_op_tag(a);
        if (al_eq(tg, sym("blk-ref")) && (xa_air_v_op_arg1(a).to_string() == hnm)) {
            let as_ = xa_air_v_op_arg2(a);
            if ((k >= xa_list_len(as_)) || (!(al_eq(xa_air_v_op_tag(nth(k, as_)), sym("var"))))) {
                None
            } else {
                let vn = xa_air_v_op_arg1(nth(k, as_));
                if (al_truthy(&(xa_air_r1_dom_p(hbid, b, idom, nb))) && (!t0_m.contains_key(vn))) {
                    None
                } else {
                    xa_air_r5ub_ops_ok(tail(ops), b, hbid, hnm, k, idom, nb, t0_m)
                }
            }
        } else if al_eq(tg, sym("sw-arm")) {
            None
        } else {
            xa_air_r5ub_ops_ok(tail(ops), b, hbid, hnm, k, idom, nb, t0_m)
        }
    }
}

/// Find `(list vb-idx vb-nm)` if `iv` of `H` contains `vb = (l.val.bits pnm)` with `null facts/attrs`, else nil.
// local
fn xa_air_r5ub_find_vb(iv: Vec<Val>, i: i64, n: i64, pnm: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(iv, i);
        let d = xa_air_r4_one_dst(ins);
        let as_ = xa_air_inst_args(ins);
        if ((!d.is_none()) &&
            xa_air_inst_facts(ins).is_none() &&
            xa_air_inst_attrs(ins).is_none() &&
            (xa_air_inst_op(ins).to_string() == "l.val.bits") &&
            (xa_list_len(as_) == 1) &&
            al_eq(xa_air_v_op_tag(head(as_)), sym("var")) &&
            (xa_air_v_op_arg1(head(as_)) == pnm)) {
            vec![i, d]
        } else {
            xa_air_r5ub_find_vb(iv, al_wrap((i + 1)), n, pnm)
        }
    }
}

/// Check if `hbid`'s `k`-th param `pnm` is loop-invariant: every backedge passes `pnm` itself, and a single non-backedge
/// preheader `pre-id` passes a `var` `init-var` (so `pnm` can be dropped from `H` and `vbnm = (l.val.bits init-var)`
/// hoisted directly into `pre-id`, eliminating loop-header parallel copies and exposing `vbnm` to `R5-8B`!).
// local
fn xa_air_r5ub_inv_pre(blks: Vec<Val>, b: i64, nb: i64, hbid: i64, hnm: Val, k: i64, pnm: Val, idom: Val, found: Val) -> Val {
    if (b >= nb) {
        found
    } else {
        let tm = xa_air_blk_term(al_vec_ref(blks, b));
        if tm.is_none() {
            xa_air_r5ub_inv_pre(blks, al_wrap((b + 1)), nb, hbid, hnm, k, pnm, idom, found)
        } else {
            let r = xa_air_r5ub_ip_ops(xa_air_term_args(tm), b, hbid, hnm, k, pnm, idom, nb, found);
            if al_eq(r, sym("bad")) {
                sym("bad")
            } else {
                xa_air_r5ub_inv_pre(blks, al_wrap((b + 1)), nb, hbid, hnm, k, pnm, idom, r)
            }
        }
    }
}

// local
fn xa_air_r5ub_ip_ops(ops: Val, b: i64, hbid: i64, hnm: Val, k: i64, pnm: Val, idom: Val, nb: i64, found: Val) -> Val {
    if ops.is_none() {
        found
    } else {
        let a = head(ops);
        let tg = xa_air_v_op_tag(a);
        if (al_eq(tg, sym("blk-ref")) && (xa_air_v_op_arg1(a).to_string() == hnm)) {
            let as_ = xa_air_v_op_arg2(a);
            if ((k >= xa_list_len(as_)) || (!(al_eq(xa_air_v_op_tag(nth(k, as_)), sym("var"))))) {
                sym("bad")
            } else {
                let vn = xa_air_v_op_arg1(nth(k, as_));
                if al_truthy(&(xa_air_r1_dom_p(hbid, b, idom, nb))) {
                    if (vn == pnm) {
                        xa_air_r5ub_ip_ops(tail(ops), b, hbid, hnm, k, pnm, idom, nb, found)
                    } else {
                        sym("bad")
                    }
                } else if (!found.is_none()) {
                    sym("bad")
                } else {
                    xa_air_r5ub_ip_ops(tail(ops), b, hbid, hnm, k, pnm, idom, nb, cons(b, vn))
                }
            }
        } else if al_eq(tg, sym("sw-arm")) {
            sym("bad")
        } else {
            xa_air_r5ub_ip_ops(tail(ops), b, hbid, hnm, k, pnm, idom, nb, found)
        }
    }
}

/// Drop `k`-th arg on every `blk-ref` targeting `hnm`.
// local
fn xa_air_r5ub_drop_k_ops(ops: Val, hnm: Val, k: i64, acc: Val) -> Val {
    if ops.is_none() {
        reverse(acc)
    } else {
        let a = head(ops);
        let tg = xa_air_v_op_tag(a);
        if (al_eq(tg, sym("blk-ref")) && (xa_air_v_op_arg1(a).to_string() == hnm)) {
            xa_air_r5ub_drop_k_ops(tail(ops), hnm, k, cons(vec![sym("blk-ref"), hnm, xa_air_r4d2_drop_nth(xa_air_v_op_arg2(a), k, 0, None)], acc))
        } else {
            xa_air_r5ub_drop_k_ops(tail(ops), hnm, k, cons(a, acc))
        }
    }
}

// local
fn xa_air_r5ub_hoist_inv_blks(blks: Vec<Val>, b: i64, nb: i64, hbid: i64, hnm: Val, k: i64, vb_i: i64, pre_id: i64, pre_ins: Val, acc: Val) -> Val {
    if (b >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let blk = al_vec_ref(blks, b);
        let iv0 = xa_air_blk_insts(blk);
        let tm = xa_air_blk_term(blk);
        let iv1 = (if (b == hbid) { xa_air_r5ub_drop_idx(iv0, 0, iv0.len(), vb_i, None) } else { (if (b == pre_id) { xa_air_list_to_vec(xa_append_fast(reverse(xa_air_opt_gvn_prefix(iv0, 0, iv0.len(), None)), vec![pre_ins])) } else { iv0 }) });
        let ps1 = if (b == hbid) {
            xa_air_r4d2_drop_nth(xa_air_blk_params(blk), k, 0, None)
        } else {
            xa_air_blk_params(blk)
        };
        let tm1 = if tm.is_none() {
            None
        } else {
            xa_air_mk_term(
                xa_air_term_op(tm),
                xa_air_r5ub_drop_k_ops(xa_air_term_args(tm), hnm, k, None),
                xa_air_term_src(tm),
                xa_air_term_attrs(tm)
            )
        };
        xa_air_r5ub_hoist_inv_blks(blks, al_wrap((b + 1)), nb, hbid, hnm, k, vb_i, pre_id, pre_ins, cons(xa_air_mk_blk(b, xa_air_blk_name(blk), ps1, iv1, tm1, xa_air_blk_attrs(blk)), acc))
    }
}

/// Find a qualifying `(list hbid k pnm vb-idx vb-nm inv-pre-or-nil)` on a loop-header block!
/// Matches BOTH:
///  (a) loop-invariant `val` param (`hbid > 0`, `pre-id` dominates `hbid`, `pnm` passed unchanged on all backedges -> hoisted!), AND
///  (b) `tag0` `l.fix.word` loop-varying `val` param (unboxed in-place to `i64`!).
// local
fn xa_air_r5ub_find(fn_: Val, blks: Vec<Val>, b: i64, nb: i64, idom: Val, it: Val, uc_m: Val, t0_m: Val) -> Val {
    if (b >= nb) {
        None
    } else {
        let blk = al_vec_ref(blks, b);
        let at = xa_air_blk_attrs(blk);
        let bnm = xa_air_blk_name(blk).to_string();
        if (((b == 0) && al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(fn_), "raw-mv")))) ||
            (!(al_truthy(&(xa_air_v_has_attr_p(at, "loop-header"))))) ||
            al_truthy(&(xa_air_v_has_attr_p(at, "handler"))) ||
            it.contains_key(bnm)) {
            xa_air_r5ub_find(fn_, blks, al_wrap((b + 1)), nb, idom, it, uc_m, t0_m)
        } else {
            let hit = xa_air_r5ub_find_ps(fn_, blks, b, nb, bnm, xa_air_blk_params(blk), 0, xa_air_blk_insts(blk), idom, uc_m, t0_m);
            if (!hit.is_none()) {
                hit
            } else {
                xa_air_r5ub_find(fn_, blks, al_wrap((b + 1)), nb, idom, it, uc_m, t0_m)
            }
        }
    }
}

/// True when any backedge to `hnm` at param `k` passes a `l.fix.word` wrapping `(l.add ...)` (counting IV at `b0`
/// belongs to x86-64's AVX2 u64 loop vectorizer, so `R5-8A` leaves `b0` counting IVs intact while unboxing pointer/list IVs!).
// local
fn xa_air_r5ub_is_add_var_p(blks: Vec<Val>, b: i64, nb: i64, vnm: Val) -> Val {
    if (b >= nb) {
        None
    } else if al_truthy(&(xa_air_r5ub_iv_is_add(xa_air_blk_insts(al_vec_ref(blks, b)), 0, (xa_air_blk_insts(al_vec_ref(blks, b))).len(), vnm))) {
        true
    } else {
        xa_air_r5ub_is_add_var_p(blks, al_wrap((b + 1)), nb, vnm)
    }
}

// local
fn xa_air_r5ub_iv_is_add(iv: Vec<Val>, i: i64, n: i64, vnm: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(iv, i);
        let d = xa_air_r4_one_dst(ins);
        if ((d == vnm) &&
            ((xa_air_inst_op(ins).to_string() == "l.add") || (xa_air_inst_op(ins).to_string() == "l.sub"))) {
            true
        } else {
            xa_air_r5ub_iv_is_add(iv, al_wrap((i + 1)), n, vnm)
        }
    }
}

// local
fn xa_air_r5ub_b0_counting_p(blks: Vec<Val>, b: i64, nb: i64, hnm: Val, k: i64, t0_m: Val) -> Val {
    if (b >= nb) {
        None
    } else {
        let tm = xa_air_blk_term(al_vec_ref(blks, b));
        if ((!tm.is_none()) &&
            al_truthy(&(xa_air_r5ub_ops_cnt_p(xa_air_term_args(tm), blks, nb, hnm, k, t0_m)))) {
            true
        } else {
            xa_air_r5ub_b0_counting_p(blks, al_wrap((b + 1)), nb, hnm, k, t0_m)
        }
    }
}

// local
fn xa_air_r5ub_ops_cnt_p(ops: Val, blks: Vec<Val>, nb: i64, hnm: Val, k: i64, t0_m: Val) -> Val {
    if ops.is_none() {
        None
    } else {
        let a = head(ops);
        let tg = xa_air_v_op_tag(a);
        if (al_eq(tg, sym("blk-ref")) && (xa_air_v_op_arg1(a).to_string() == hnm)) {
            let as_ = xa_air_v_op_arg2(a);
            let vn = xa_air_v_op_arg1(nth(k, as_));
            if (t0_m.contains_key(vn) && al_truthy(&(xa_air_r5ub_is_add_var_p(blks, 0, nb, t0_m.get(vn))))) {
                true
            } else {
                xa_air_r5ub_ops_cnt_p(tail(ops), blks, nb, hnm, k, t0_m)
            }
        } else {
            xa_air_r5ub_ops_cnt_p(tail(ops), blks, nb, hnm, k, t0_m)
        }
    }
}

/// True when `fn` contains `l.shr` (unsigned 64-bit shift used by x86-64 AVX2 u64 loop vectorizer Mode 1/2,
/// which expects its counting `val (fix)` IV at `+8` to stay intact for `add $0xc0, jo` lowering).
// local
fn xa_air_r5ub_has_ushr_p(blks: Vec<Val>, b: i64, nb: i64) -> Val {
    if (b >= nb) {
        None
    } else {
        let iv = xa_air_blk_insts(al_vec_ref(blks, b));
        if al_truthy(&(xa_air_r5ub_iv_has_ushr(iv, 0, iv.len()))) {
            true
        } else {
            xa_air_r5ub_has_ushr_p(blks, al_wrap((b + 1)), nb)
        }
    }
}

// local
fn xa_air_r5ub_iv_has_ushr(iv: Vec<Val>, i: i64, n: i64) -> Val {
    if (i >= n) {
        None
    } else if ((xa_air_inst_op(al_vec_ref(iv, i))).to_string() == "l.shr") {
        true
    } else {
        xa_air_r5ub_iv_has_ushr(iv, al_wrap((i + 1)), n)
    }
}

/// Verify EVERY use of `pnm` across ALL instructions & terminators in `blks` is ONLY:
///  (1) instruction `vb-i` in `hbid` (`vb = (l.val.bits pnm)`), OR
///  (2) arg index `k` of a `(blk-ref hnm ...)` targeting `hnm` (never any other inst, arg index, or non-`hnm` target!).
// local
fn xa_air_r5ub_inv_uses_ok(blks: Vec<Val>, b: i64, nb: i64, hbid: i64, hnm: Val, k: i64, vb_i: i64, pnm: Val) -> Val {
    if (b >= nb) {
        true
    } else {
        let blk = al_vec_ref(blks, b);
        let iv = xa_air_blk_insts(blk);
        let tm = xa_air_blk_term(blk);
        if (al_truthy(&(xa_air_r5ub_iu_iv(iv, 0, iv.len(), (b == hbid), vb_i, pnm))) &&
            (tm.is_none() || al_truthy(&(xa_air_r5ub_iu_ops(xa_air_term_args(tm), hnm, k, pnm))))) {
            xa_air_r5ub_inv_uses_ok(blks, al_wrap((b + 1)), nb, hbid, hnm, k, vb_i, pnm)
        } else {
            None
        }
    }
}

// local
fn xa_air_r5ub_iu_iv(iv: Vec<Val>, i: i64, n: i64, is_h: Val, vb_i: i64, pnm: Val) -> Val {
    if (i >= n) {
        true
    } else if (al_truthy(&(is_h)) && (i == vb_i)) {
        xa_air_r5ub_iu_iv(iv, al_wrap((i + 1)), n, is_h, vb_i, pnm)
    } else if al_truthy(&(xa_air_r5ub_ops_has_var(xa_air_inst_args(al_vec_ref(iv, i)), pnm))) {
        None
    } else {
        xa_air_r5ub_iu_iv(iv, al_wrap((i + 1)), n, is_h, vb_i, pnm)
    }
}

// local
fn xa_air_r5ub_iu_ops(ops: Val, hnm: Val, k: i64, pnm: Val) -> Val {
    if ops.is_none() {
        true
    } else {
        let a = head(ops);
        let tg = xa_air_v_op_tag(a);
        if (al_eq(tg, sym("var")) && (xa_air_v_op_arg1(a) == pnm)) {
            None
        } else if (al_eq(tg, sym("blk-ref")) && (xa_air_v_op_arg1(a).to_string() == hnm)) {
            if al_truthy(&(xa_air_r5ub_iu_bargs(xa_air_v_op_arg2(a), 0, k, pnm))) {
                xa_air_r5ub_iu_ops(tail(ops), hnm, k, pnm)
            } else {
                None
            }
        } else if al_eq(tg, sym("blk-ref")) {
            if al_truthy(&(xa_air_r5ub_ops_has_var(xa_air_v_op_arg2(a), pnm))) {
                None
            } else {
                xa_air_r5ub_iu_ops(tail(ops), hnm, k, pnm)
            }
        } else if al_eq(tg, sym("sw-arm")) {
            None
        } else {
            xa_air_r5ub_iu_ops(tail(ops), hnm, k, pnm)
        }
    }
}

// local
fn xa_air_r5ub_iu_bargs(as_: Val, i: i64, k: i64, pnm: Val) -> Val {
    if as_.is_none() {
        true
    } else if ((!(i == k)) &&
        al_eq(xa_air_v_op_tag(head(as_)), sym("var")) &&
        (xa_air_v_op_arg1(head(as_)) == pnm)) {
        None
    } else {
        xa_air_r5ub_iu_bargs(tail(as_), al_wrap((i + 1)), k, pnm)
    }
}

// local
fn xa_air_r5ub_find_ps(fn_: Val, blks: Vec<Val>, b: i64, nb: i64, bnm: Val, ps: Val, k: i64, iv: Vec<Val>, idom: Val, uc_m: Val, t0_m: Val) -> Val {
    if ps.is_none() {
        None
    } else {
        let p = head(ps);
        let pnm = xa_air_v_param_name(p);
        let ty = xa_air_v_param_type(p).to_string();
        let is_fix = if (ty == "val") {
            (if (xa_list_len(p) >= 3) { xa_air_r5sb_has_fix_p(nth(2, p)) } else { None })
        } else {
            None
        };
        let vb = (if al_truthy(&(is_fix)) { xa_air_r5ub_find_vb(iv, 0, iv.len(), pnm) } else { None });
        if ((!vb.is_none()) &&
            al_truthy(&(xa_air_r2u_facts_clean_p(fn_, blks, map_put(HashMap::new(), pnm, true))))) {
            let ip = if ((b > 0) && al_truthy(&(xa_air_r5ub_inv_uses_ok(blks, 0, nb, b, bnm, k, nth(0, vb), pnm)))) {
                xa_air_r5ub_inv_pre(blks, 0, nb, b, bnm, k, pnm, idom, None)
            } else {
                sym("bad")
            };
            if ((!ip.is_none()) &&
                (!(al_eq(ip, sym("bad")))) &&
                al_truthy(&(xa_air_r1_dom_p(head(ip), b, idom, nb)))) {
                vec![b, k, pnm, nth(0, vb), nth(1, vb), ip]
            } else if ((uc_m.get(pnm) == 1) &&
                al_truthy(&(xa_air_r5ub_edges_ok(blks, 0, nb, b, bnm, k, idom, t0_m))) &&
                ((!(al_truthy(&(xa_air_r5ub_b0_counting_p(blks, 0, nb, bnm, k, t0_m))))) ||
                    ((b > 0) && (!(al_truthy(&(xa_air_r5ub_has_ushr_p(blks, 0, nb)))))))) {
                vec![b, k, pnm, nth(0, vb), nth(1, vb), None]
            } else {
                xa_air_r5ub_find_ps(fn_, blks, b, nb, bnm, tail(ps), al_wrap((k + 1)), iv, idom, uc_m, t0_m)
            }
        } else {
            xa_air_r5ub_find_ps(fn_, blks, b, nb, bnm, tail(ps), al_wrap((k + 1)), iv, idom, uc_m, t0_m)
        }
    }
}

/// Rewrite edges targeting `hnm` at param `k`: `tag0` `l.fix.word` passes `w` directly; preheader `val` inserts `l.val.bits`!
// local
fn xa_air_r5ub_rw_ops(ops: Val, hnm: Val, k: i64, t0_m: Val, vt: Val, taken: Val, ins_acc: Val, acc: Val) -> Val {
    if ops.is_none() {
        vec![reverse(acc), reverse(ins_acc), taken]
    } else {
        let a = head(ops);
        let tg = xa_air_v_op_tag(a);
        if (al_eq(tg, sym("blk-ref")) && (xa_air_v_op_arg1(a).to_string() == hnm)) {
            let as_ = xa_air_v_op_arg2(a);
            let vn = xa_air_v_op_arg1(nth(k, as_));
            if t0_m.contains_key(vn) {
                xa_air_r5ub_rw_ops(tail(ops), hnm, k, t0_m, vt, taken, ins_acc, cons(
                    vec![sym("blk-ref"), hnm, xa_air_r4uf_set_nth(as_, k, vec![sym("var"), t0_m.get(vn)], 0, None)],
                    acc
                ))
            } else {
                let bn = xa_air_opt_loop_fresh_blk("_r5ub_", "", taken.len(), vt, taken);
                let bi = xa_air_mk_inst(vec![vec![bn, "i64"]], "l.val.bits", vec![vec![sym("var"), vn]], None, None, None);
                xa_air_r5ub_rw_ops(tail(ops), hnm, k, t0_m, vt, map_put(taken, bn, true), cons(bi, ins_acc), cons(vec![sym("blk-ref"), hnm, xa_air_r4uf_set_nth(as_, k, vec![sym("var"), bn], 0, None)], acc))
            }
        } else {
            xa_air_r5ub_rw_ops(tail(ops), hnm, k, t0_m, vt, taken, ins_acc, cons(a, acc))
        }
    }
}

// local
fn xa_air_r5ub_drop_idx(iv: Vec<Val>, i: i64, n: i64, drop_i: i64, acc: Val) -> Val {
    if (i >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        xa_air_r5ub_drop_idx(iv, al_wrap((i + 1)), n, drop_i, (if (i == drop_i) { acc } else { cons(al_vec_ref(iv, i), acc) }))
    }
}

// local
fn xa_air_r5ub_rw_blks(blks: Vec<Val>, b: i64, nb: i64, hbid: i64, hnm: Val, k: i64, vb_i: i64, vbnm: Val, t0_m: Val, vt: Val, taken: Val, acc: Val) -> Val {
    if (b >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let blk = al_vec_ref(blks, b);
        let iv0 = xa_air_blk_insts(blk);
        let tm = xa_air_blk_term(blk);
        let iv1 = (if (b == hbid) { xa_air_r5ub_drop_idx(iv0, 0, iv0.len(), vb_i, None) } else { iv0 });
        let ps1 = if (b == hbid) {
            xa_air_r4uf_set_nth(xa_air_blk_params(blk), k, vec![vbnm, "i64"], 0, None)
        } else {
            xa_air_blk_params(blk)
        };
        let rr = if tm.is_none() {
            vec![None, None, taken]
        } else {
            xa_air_r5ub_rw_ops(xa_air_term_args(tm), hnm, k, t0_m, vt, taken, None, None)
        };
        let iv2 = if (nth(1, rr)).is_none() {
            iv1
        } else {
            xa_air_list_to_vec(xa_append_fast(reverse(xa_air_opt_gvn_prefix(iv1, 0, iv1.len(), None)), nth(1, rr)))
        };
        let tm1 = if tm.is_none() {
            None
        } else {
            xa_air_mk_term(xa_air_term_op(tm), nth(0, rr), xa_air_term_src(tm), xa_air_term_attrs(tm))
        };
        let nbk = xa_air_mk_blk(b, xa_air_blk_name(blk), ps1, iv2, tm1, xa_air_blk_attrs(blk));
        xa_air_r5ub_rw_blks(blks, al_wrap((b + 1)), nb, hbid, hnm, k, vb_i, vbnm, t0_m, vt, nth(2, rr), cons(nbk, acc))
    }
}

// local
fn xa_air_r5ub_param_vars(ps: Val, k: i64, i: i64, rep_op: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        xa_air_r5ub_param_vars(tail(ps), k, al_wrap((i + 1)), rep_op, cons((if (i == k) { rep_op } else { vec![sym("var"), xa_air_v_param_name(head(ps))] }), acc))
    }
}

// local
fn xa_air_r5ub_fresh_ps(ps: Val, k: i64, i: i64, vbnm: Val, vt: Val, taken: Val, ps_acc: Val, sub_m: Val) -> Val {
    if ps.is_none() {
        vec![reverse(ps_acc), sub_m, taken]
    } else {
        let p = head(ps);
        let nm = xa_air_v_param_name(p);
        if (i == k) {
            xa_air_r5ub_fresh_ps(tail(ps), k, al_wrap((i + 1)), vbnm, vt, taken, cons(vec![vbnm, "i64"], ps_acc), sub_m)
        } else {
            let nn = xa_air_opt_loop_fresh_blk("_r5lp_", "", i, vt, taken);
            let np = (if (xa_list_len(p) >= 3) { vec![nn, nth(1, p), nth(2, p)] } else { vec![nn, nth(1, p)] });
            xa_air_r5ub_fresh_ps(tail(ps), k, al_wrap((i + 1)), vbnm, vt, map_put(taken, nn, true), cons(np, ps_acc), map_put(sub_m, nm, vec![sym("var"), nn]))
        }
    }
}

/// If `hbid == 0`, split a tiny entry preheader `pre0(fn-params) -> jump loop0(..., l.val.bits(p_k), ...)` and give
/// `loop0` fresh block-param names (updating all uses in `loop0..end` via `sub-m`, zero duplicate SSA defs!).
// local
fn xa_air_r5ub_apply(fn_: Val, blks: Vec<Val>, nb: i64, hit: Val, t0_m: Val) -> Val {
    let hbid = nth(0, hit);
    let k = nth(1, hit);
    let pnm = nth(2, hit);
    let vb_i = nth(3, hit);
    let vbnm = nth(4, hit);
    let ip = nth(5, hit);
    let vt = xa_air_fn_valtbl(fn_);
    let bi = xa_air_fn_blkidx(fn_);
    let hnm = (xa_air_blk_name(al_vec_ref(blks, hbid))).to_string();
    if (!ip.is_none()) {
        let pre_ins = xa_air_mk_inst(
            vec![vec![vbnm, "i64"]],
            "l.val.bits",
            vec![vec![sym("var"), tail(ip)]],
            None,
            None,
            None
        );
        xa_air_opt_l_cfg_dce(
            xa_air_opt_rebuild_fn(
                fn_,
                xa_air_r5ub_hoist_inv_blks(blks, 0, nb, hbid, hnm, k, vb_i, head(ip), pre_ins, None)
            )
        )
    } else if (hbid > 0) {
        xa_air_opt_l_cfg_dce(
            xa_air_opt_rebuild_fn(
                fn_,
                xa_air_r5ub_rw_blks(blks, 0, nb, hbid, hnm, k, vb_i, vbnm, t0_m, vt, HashMap::new(), None)
            )
        )
    } else {
        let b0 = blks[0];
        let ps0 = xa_air_blk_params(b0);
        let fp = xa_air_r5ub_fresh_ps(ps0, k, 0, vbnm, vt, HashMap::new(), None, HashMap::new());
        let lp_ps = nth(0, fp);
        let sub_m = nth(1, fp);
        let tk0 = nth(2, fp);
        if ((sub_m.len() > 0) && (!(al_truthy(&(xa_air_r2u_facts_clean_p(fn_, blks, sub_m)))))) {
            fn_
        } else {
            let pre_nm = xa_air_opt_loop_fresh_blk("_r5pre_", "", 0, bi, HashMap::new());
            let pb_nm = xa_air_opt_loop_fresh_blk("_r5pb_", "", 0, vt, tk0);
            let pre_i = xa_air_mk_inst(
                vec![vec![pb_nm, "i64"]],
                "l.val.bits",
                vec![vec![sym("var"), pnm]],
                None,
                None,
                None
            );
            let pre_args = xa_air_r5ub_param_vars(ps0, k, 0, vec![sym("var"), pb_nm], None);
            let pre_blk = xa_air_mk_blk(
                0,
                pre_nm,
                ps0,
                xa_air_list_to_vec(vec![pre_i]),
                xa_air_mk_term("jump", vec![vec![sym("blk-ref"), hnm, pre_args]], None, None),
                None
            );
            let b1 = xa_air_r5ub_rw_blks(blks, 0, nb, 0, hnm, k, vb_i, vbnm, t0_m, vt, map_put(tk0, pb_nm, true), None);
            let b1s = (if (sub_m.len() == 0) { b1 } else { xa_air_r5_sub_blks(b1, 0, nb, sub_m, None) });
            let h0 = b1s[0];
            let nh0 = xa_air_mk_blk(
                0,
                xa_air_blk_name(h0),
                lp_ps,
                xa_air_blk_insts(h0),
                xa_air_blk_term(h0),
                xa_air_blk_attrs(h0)
            );
            let b2 = xa_air_r2_apply_edits(b1s, 0, nb, map_put(HashMap::new(), 0, nh0), None);
            let all = xa_air_list_to_vec(cons(pre_blk, reverse(xa_air_opt_gvn_prefix(b2, 0, nb, None))));
            xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn_, all))
        }
    }
}

// local
fn xa_air_r5ub_rounds(fn_: Val, rem: i64) -> Val {
    if (rem <= 0) {
        fn_
    } else {
        let blks = xa_air_fn_blocks(fn_);
        let nb = blks.len();
        if ((nb < 2) ||
            (!(al_truthy(&(xa_air_r5_has_lh_p(blks, 0, nb))))) ||
            (!(al_truthy(&(xa_air_r4_no_reg_p(blks, 0, nb)))))) {
            fn_
        } else {
            let bi = xa_air_fn_blkidx(fn_);
            let pri = xa_air_opt_blks_pri(blks, bi);
            let rpo = nth(1, pri);
            let idom = nth(2, pri);
            if (!(xa_list_len(rpo) == nb)) {
                fn_
            } else {
                let it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, HashMap::new());
                let uc_m = xa_air_r5_uc_blks(blks, 0, nb, HashMap::new());
                let t0_m = xa_air_r5ub_tag0_fws(blks, 0, nb, HashMap::new());
                let hit = xa_air_r5ub_find(fn_, blks, 0, nb, idom, it, uc_m, t0_m);
                if hit.is_none() {
                    fn_
                } else {
                    let f1 = xa_air_r5ub_apply(fn_, blks, nb, hit, t0_m);
                    if al_eq(f1, fn_) {
                        fn_
                    } else {
                        xa_air_r5ub_rounds(f1, al_wrap((rem - 1)))
                    }
                }
            }
        }
    }
}

pub fn xa_air_opt_r5_unbox_bits_lh_fn(fn_: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) {
        fn_
    } else {
        let f1 = xa_air_r5ub_rounds(fn_, 4);
        if al_eq(f1, fn_) {
            fn_
        } else {
            xa_air_opt_l_fn_core(f1)
        }
    }
}

// local
fn xa_air_r5ai_find_uses(blks: Vec<Val>, b: i64, nb: i64, ivnm: Val, add_m: Val, cmp_m: Val, inc_m: Val, bad: Val) -> Val {
    if (al_truthy(&(bad)) || (b >= nb)) {
        vec![(!al_truthy(&(bad))), add_m, cmp_m, inc_m]
    } else {
        let blk = al_vec_ref(blks, b);
        let tm = xa_air_blk_term(blk);
        let tbad = (
            (!tm.is_none()) &&
            (xa_air_r4_collect_vars_ops(xa_air_term_args(tm), HashMap::new())).contains_key(ivnm)
        );
        if al_truthy(&(tbad)) {
            vec![None, add_m, cmp_m, inc_m]
        } else {
            let r = xa_air_r5ai_iv_uses(xa_air_blk_insts(blk), 0, xa_air_blk_insts(blk).len(), ivnm, add_m, cmp_m, inc_m);
            xa_air_r5ai_find_uses(blks, al_wrap((b + 1)), nb, ivnm, nth(1, r), nth(2, r), nth(3, r), (!(al_truthy(&(nth(0, r))))))
        }
    }
}

// local
fn xa_air_r5ai_iv_uses(iv: Vec<Val>, i: i64, n: i64, ivnm: Val, add_m: Val, cmp_m: Val, inc_m: Val) -> Val {
    if (i >= n) {
        vec![true, add_m, cmp_m, inc_m]
    } else {
        let ins = al_vec_ref(iv, i);
        let vs = xa_air_r4_inst_vars(ins, HashMap::new());
        if (!vs.contains_key(ivnm)) {
            xa_air_r5ai_iv_uses(iv, al_wrap((i + 1)), n, ivnm, add_m, cmp_m, inc_m)
        } else {
            let op = xa_air_inst_op(ins).to_string();
            let as_ = xa_air_inst_args(ins);
            let d = xa_air_r4_one_dst(ins);
            if ((op == "l.ge") &&
                (!d.is_none()) &&
                xa_air_inst_facts(ins).is_none() &&
                (xa_list_len(as_) == 2) &&
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                (xa_air_v_op_arg1(nth(0, as_)) == ivnm) &&
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))) {
                xa_air_r5ai_iv_uses(iv, al_wrap((i + 1)), n, ivnm, add_m, map_put(cmp_m, d, xa_air_v_op_arg1(nth(1, as_))), inc_m)
            } else if ((op == "l.add") &&
                (!d.is_none()) &&
                xa_air_inst_facts(ins).is_none() &&
                (xa_list_len(as_) == 2) &&
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                (xa_air_v_op_arg1(nth(0, as_)) == ivnm) &&
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
                (xa_air_v_op_arg1(nth(1, as_)) == 8)) {
                xa_air_r5ai_iv_uses(iv, al_wrap((i + 1)), n, ivnm, add_m, cmp_m, map_put(inc_m, d, true))
            } else if ((op == "l.add") &&
                (!d.is_none()) &&
                xa_air_inst_facts(ins).is_none() &&
                (xa_list_len(as_) == 2) &&
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
                ((xa_air_v_op_arg1(nth(0, as_)) == ivnm) || (xa_air_v_op_arg1(nth(1, as_)) == ivnm))) {
                let other = if (xa_air_v_op_arg1(nth(0, as_)) == ivnm) {
                    xa_air_v_op_arg1(nth(1, as_))
                } else {
                    xa_air_v_op_arg1(nth(0, as_))
                };
                xa_air_r5ai_iv_uses(iv, al_wrap((i + 1)), n, ivnm, map_put(add_m, d, other), cmp_m, inc_m)
            } else {
                vec![None, add_m, cmp_m, inc_m]
            }
        }
    }
}

/// Verify every var `a` in `add-m` has `uc[a] == 1` and its sole use is `(l.sar a 3)` (collecting `sar-m: sar-dst -> a`),
/// AND every var in `inc-m` is ONLY passed as backedge arg `k` to `H`, AND all `add-m` share one `base-vb`, all `cmp-m` share one `lim-vb`!
// local
fn xa_air_r5ai_same_val(ks: Val, m: Val, val: Val) -> Val {
    if ks.is_none() {
        val
    } else if val.is_none() {
        xa_air_r5ai_same_val(tail(ks), m, m.get(head(ks)))
    } else if (m.get(head(ks)) == val) {
        xa_air_r5ai_same_val(tail(ks), m, val)
    } else {
        None
    }
}

// local
fn xa_air_r5ai_scan_sars(blks: Vec<Val>, b: i64, nb: i64, add_m: Val, uc_m: Val, sars: Val) -> Val {
    if (b >= nb) {
        sars
    } else {
        xa_air_r5ai_scan_sars(blks, al_wrap((b + 1)), nb, add_m, uc_m, xa_air_r5ai_ss_iv(xa_air_blk_insts(al_vec_ref(blks, b)), 0, (xa_air_blk_insts(al_vec_ref(blks, b))).len(), add_m, uc_m, sars))
    }
}

// local
fn xa_air_r5ai_ss_iv(iv: Vec<Val>, i: i64, n: i64, add_m: Val, uc_m: Val, sars: Val) -> Val {
    if (i >= n) {
        sars
    } else {
        let ins = al_vec_ref(iv, i);
        let d = xa_air_r4_one_dst(ins);
        let as_ = xa_air_inst_args(ins);
        if ((!d.is_none()) &&
            xa_air_inst_facts(ins).is_none() &&
            (xa_air_inst_op(ins).to_string() == "l.sar") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            add_m.contains_key(xa_air_v_op_arg1(nth(0, as_))) &&
            (uc_m.get(xa_air_v_op_arg1(nth(0, as_))) == 1) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == 3)) {
            xa_air_r5ai_ss_iv(iv, al_wrap((i + 1)), n, add_m, uc_m, map_put(sars, d, xa_air_v_op_arg1(nth(0, as_))))
        } else {
            xa_air_r5ai_ss_iv(iv, al_wrap((i + 1)), n, add_m, uc_m, sars)
        }
    }
}

/// Verify EVERY edge into `H` is either: (a) a backedge (dominated by `H`) passing a var in `inc-m` (with `uc == 1`),
/// OR (b) the single non-backedge preheader `pre` passing a `var` `init-vb` (proven ranged-fix `l.val.bits`)!
/// Also collects `be-incs` (the exact subset of `inc-m` consumed by backedges) so callers verify EVERY `(l.add iv 8)`
/// in `inc-m` is exclusively a backedge increment and never escapes to an early exit or side computation!
// local
fn xa_air_r5ai_check_edges(blks: Vec<Val>, b: i64, nb: i64, hbid: i64, hnm: Val, k: i64, idom: Val, inc_m: Val, uc_m: Val, pre_acc: Val, be_incs: Val) -> Val {
    if (b >= nb) {
        cons(pre_acc, be_incs)
    } else {
        let tm = xa_air_blk_term(al_vec_ref(blks, b));
        if tm.is_none() {
            xa_air_r5ai_check_edges(blks, al_wrap((b + 1)), nb, hbid, hnm, k, idom, inc_m, uc_m, pre_acc, be_incs)
        } else {
            let r = xa_air_r5ai_ce_ops(xa_air_term_args(tm), b, hbid, hnm, k, idom, nb, inc_m, uc_m, pre_acc, be_incs);
            if al_eq(r, sym("bad")) {
                sym("bad")
            } else {
                xa_air_r5ai_check_edges(blks, al_wrap((b + 1)), nb, hbid, hnm, k, idom, inc_m, uc_m, head(r), tail(r))
            }
        }
    }
}

// local
fn xa_air_r5ai_ce_ops(ops: Val, b: i64, hbid: i64, hnm: Val, k: i64, idom: Val, nb: i64, inc_m: Val, uc_m: Val, pre_acc: Val, be_incs: Val) -> Val {
    if ops.is_none() {
        cons(pre_acc, be_incs)
    } else {
        let a = head(ops);
        let tg = xa_air_v_op_tag(a);
        if (al_eq(tg, sym("blk-ref")) && (xa_air_v_op_arg1(a).to_string() == hnm)) {
            let as_ = xa_air_v_op_arg2(a);
            if (k >= xa_list_len(as_)) {
                sym("bad")
            } else {
                let op = nth(k, as_);
                let otg = xa_air_v_op_tag(op);
                if al_truthy(&(xa_air_r1_dom_p(hbid, b, idom, nb))) {
                    if (al_eq(otg, sym("var")) &&
                        inc_m.contains_key(xa_air_v_op_arg1(op)) &&
                        (uc_m.get(xa_air_v_op_arg1(op)) == 1)) {
                        xa_air_r5ai_ce_ops(tail(ops), b, hbid, hnm, k, idom, nb, inc_m, uc_m, pre_acc, map_put(be_incs, xa_air_v_op_arg1(op), true))
                    } else {
                        sym("bad")
                    }
                } else if ((!pre_acc.is_none()) ||
                    (!(al_eq(otg, sym("var")) ||
                        (al_eq(otg, sym("imm-i")) &&
                            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(op)))) &&
                            (xa_air_v_op_arg1(op) >= -17179869184) &&
                            (xa_air_v_op_arg1(op) <= 17179869184) &&
                            ((xa_air_v_op_arg1(op) & 7) == 0))))) {
                    sym("bad")
                } else {
                    xa_air_r5ai_ce_ops(tail(ops), b, hbid, hnm, k, idom, nb, inc_m, uc_m, cons(b, op), be_incs)
                }
            }
        } else if al_eq(tg, sym("sw-arm")) {
            sym("bad")
        } else {
            xa_air_r5ai_ce_ops(tail(ops), b, hbid, hnm, k, idom, nb, inc_m, uc_m, pre_acc, be_incs)
        }
    }
}

/// Map `vb -> t` for every `vb = (l.val.bits p)` where `p` is a ranged-fix `[-2^31, 2^31-1]` param (in `i32f-m`)!
/// Collect `i64` vars proven to be multiples of 8 (`low3 == 0`) strictly within `[-2^48, 2^48]` (so `base + lim`
/// and `iv + 8` NEVER wrap signed 64-bit!):
///  (1) `(l.val.bits p)` for `ranged-fix` `p` in `[-2^45, 2^45]` (`[-2^48, 2^48]`),
///  (2) `(l.shl x 3)` for `x` proven `sext/zext(i32)` (`[-2^31, 2^32-1]` -> `[-2^34, 2^35-8]`),
///  (3) `(l.add/sub a b)` of two `s32x8` vars or `s32x8` + small mult-of-8 imm `|K8| <= 1048576` (`[-2^36, 2^36]`),
///  (4) `(l.val.bits fw)` where `fw = (l.fix.word w) (attr tag0 t)` and `w` is already in `rfv-m`!
// local
fn xa_air_r5ai_rfix_rpo(rpo: Val, blks: Vec<Val>, vt: Val, i32f_m: Val, s32_m: Val, sx8_m: Val, fw_m: Val, m: Val) -> Val {
    if rpo.is_none() {
        m
    } else {
        let iv = xa_air_blk_insts(al_vec_ref(blks, head(rpo)));
        let r = xa_air_r5ai_rfv_iv(iv, 0, iv.len(), vt, i32f_m, s32_m, sx8_m, fw_m, m);
        xa_air_r5ai_rfix_rpo(tail(rpo), blks, vt, i32f_m, nth(0, r), nth(1, r), nth(2, r), nth(3, r))
    }
}

// local
fn xa_air_r5ai_rfv_iv(iv: Vec<Val>, i: i64, n: i64, vt: Val, i32f_m: Val, s32_m: Val, sx8_m: Val, fw_m: Val, m: Val) -> Val {
    if (i >= n) {
        vec![s32_m, sx8_m, fw_m, m]
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let d = xa_air_r4_one_dst(ins);
        let as_ = xa_air_inst_args(ins);
        if d.is_none() {
            xa_air_r5ai_rfv_iv(iv, al_wrap((i + 1)), n, vt, i32f_m, s32_m, sx8_m, fw_m, m)
        } else if (((op == "l.sext") || (op == "l.zext")) &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
            ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "i64") &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            ((xa_air_v_op_type(nth(1, as_), vt)).to_string() == "i32")) {
            xa_air_r5ai_rfv_iv(iv, al_wrap((i + 1)), n, vt, i32f_m, map_put(s32_m, d, true), sx8_m, fw_m, m)
        } else if ((op == "l.shl") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            s32_m.contains_key(xa_air_v_op_arg1(nth(0, as_))) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == 3)) {
            xa_air_r5ai_rfv_iv(iv, al_wrap((i + 1)), n, vt, i32f_m, s32_m, map_put(sx8_m, d, true), fw_m, map_put(m, d, true))
        } else if (((op == "l.add") || (op == "l.sub")) &&
            (xa_list_len(as_) == 2) &&
            al_truthy(&({
                let a0 = nth(0, as_);
                let a1 = nth(1, as_);
                if (al_eq(xa_air_v_op_tag(a0), sym("var")) &&
                        sx8_m.contains_key(xa_air_v_op_arg1(a0)) &&
                        al_eq(xa_air_v_op_tag(a1), sym("var")) &&
                        sx8_m.contains_key(xa_air_v_op_arg1(a1))) {
                    true
                } else {
                    al_or(
                        if al_eq(xa_air_v_op_tag(a0), sym("var")) {
                            if sx8_m.contains_key(xa_air_v_op_arg1(a0)) {
                                if al_eq(xa_air_v_op_tag(a1), sym("imm-i")) {
                                    if al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a1)))) {
                                        (
                                            (xa_air_v_op_arg1(a1) >= -1048576) &&
                                            ((xa_air_v_op_arg1(a1) <= 1048576) && ((xa_air_v_op_arg1(a1) & 7) == 0))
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
                        },
                        || if al_eq(xa_air_v_op_tag(a1), sym("var")) {
                            if sx8_m.contains_key(xa_air_v_op_arg1(a1)) {
                                if al_eq(xa_air_v_op_tag(a0), sym("imm-i")) {
                                    if al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a0)))) {
                                        (
                                            (xa_air_v_op_arg1(a0) >= -1048576) &&
                                            ((xa_air_v_op_arg1(a0) <= 1048576) && ((xa_air_v_op_arg1(a0) & 7) == 0))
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
                    )
                }
            }))) {
            xa_air_r5ai_rfv_iv(iv, al_wrap((i + 1)), n, vt, i32f_m, s32_m, sx8_m, fw_m, map_put(m, d, true))
        } else if ((op == "l.fix.word") &&
            (xa_list_len(as_) == 1) &&
            al_eq(xa_air_v_op_tag(head(as_)), sym("var")) &&
            m.contains_key(xa_air_v_op_arg1(head(as_))) &&
            al_truthy(&(xa_air_r5ub_tag0_true_p(xa_air_inst_attrs(ins))))) {
            xa_air_r5ai_rfv_iv(iv, al_wrap((i + 1)), n, vt, i32f_m, s32_m, sx8_m, map_put(fw_m, d, true), m)
        } else if ((op == "l.val.bits") &&
            (xa_list_len(as_) == 1) &&
            al_eq(xa_air_v_op_tag(head(as_)), sym("var")) &&
            (i32f_m.contains_key(xa_air_v_op_arg1(head(as_))) ||
                fw_m.contains_key(xa_air_v_op_arg1(head(as_))))) {
            xa_air_r5ai_rfv_iv(iv, al_wrap((i + 1)), n, vt, i32f_m, s32_m, sx8_m, fw_m, map_put(m, d, true))
        } else {
            xa_air_r5ai_rfv_iv(iv, al_wrap((i + 1)), n, vt, i32f_m, s32_m, sx8_m, fw_m, m)
        }
    }
}

/// Verify `hblk` exits on `(l.ge ivnm lim-vb)` and its false successor `body-id` (sole pred `hbid`, `body != exit`)
/// dominates EVERY block defining an increment in `inc-m` (proves `ivnm < lim-vb <= 2^48` before EVERY `ivnm + 8`,
/// so `ivnm + 8` can NEVER wrap signed 64-bit on any reachable backedge!).
// local
fn xa_air_r5ai_incs_dom_by(ks: Val, db_m: Val, body_id: i64, idom: Val, nb: i64) -> Val {
    if ks.is_none() {
        true
    } else {
        let db = db_m.get(head(ks));
        if ((!db.is_none()) && al_truthy(&(xa_air_r1_dom_p(body_id, db, idom, nb)))) {
            xa_air_r5ai_incs_dom_by(tail(ks), db_m, body_id, idom, nb)
        } else {
            None
        }
    }
}

// local
fn xa_air_r5ai_guard_ok(hblk: Val, hbid: i64, cmp_m: Val, inc_m: Val, bi: Val, pc: Val, it: Val, db_m: Val, idom: Val, nb: i64) -> Val {
    let tm = xa_air_blk_term(hblk);
    if (tm.is_none() ||
        (!(xa_air_term_op(tm).to_string() == "br")) ||
        (!xa_air_term_attrs(tm).is_none())) {
        None
    } else {
        let tas = xa_air_term_args(tm);
        let c_ok = (
            (xa_list_len(tas) >= 3) &&
            (
                al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) &&
                (
                    cmp_m.contains_key(xa_air_v_op_arg1(nth(0, tas))) &&
                    (
                        al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) &&
                        al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref"))
                    )
                )
            )
        );
        let eid = (if al_truthy(&(c_ok)) { bi.get((xa_air_v_op_arg1(nth(1, tas))).to_string()) } else { None });
        let bid = (if al_truthy(&(c_ok)) { bi.get((xa_air_v_op_arg1(nth(2, tas))).to_string()) } else { None });
        if (!eid.is_none()) {
            if (!bid.is_none()) {
                if (!(bid == eid)) {
                    if (!(bid == hbid)) {
                        if (pc.get(bid) == 1) {
                            if (!(it.contains_key((xa_air_v_op_arg1(nth(2, tas))).to_string()))) {
                                xa_air_r5ai_incs_dom_by(map_keys(inc_m), db_m, bid, idom, nb)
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

/// Verify an `lv-bce-fh` preheader `pblk` (branching on `lv_ok -> hnm`) explicitly checks at runtime:
///  (1) `lim_vb + 8 > lim_vb` (so `lim_vb <= INT64_MAX - 8`, `iv + 8` can NEVER wrap while `iv < lim_vb`),
///  (2) `(base_vb >> 3) >= 0` (so `0 <= base_vb >> 3 <= 2^60 - 1`, and `(base_vb >> 3) + (lim_vb >> 3) in [-2^60, 2^61-2]`),
///  (3) `l.add.ovf (lim_vb - 1 - ((lim_vb - 1) & 7)) base_vb` has `ovf == 0` (so `base_vb + iv` NEVER overflows for any `0 <= iv < lim_vb`)!
/// When `init == 0` and both `base_vb, lim_vb` are `(l.val.bits fix)` (`low3 == 0`), this proves 100% wrap-free scaling!
// local
fn xa_air_r5ai_pre_ovf_ok(pblk: Val, hnm: Val, base_vb: Val, lim_vb: Val, iop: Val) -> Val {
    let tm = xa_air_blk_term(pblk);
    if (tm.is_none() ||
        (!(xa_air_term_op(tm).to_string() == "br")) ||
        (!(al_eq(xa_air_v_op_tag(iop), sym("imm-i")))) ||
        (!(xa_air_v_op_arg1(iop) == 0))) {
        None
    } else {
        let tas = xa_air_term_args(tm);
        let ok_t = (
            (xa_list_len(tas) >= 3) &&
            (
                al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) &&
                (
                    al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) &&
                    (
                        ((xa_air_v_op_arg1(nth(1, tas))).to_string() == hnm) &&
                        (
                            al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")) &&
                            (!((xa_air_v_op_arg1(nth(2, tas))).to_string() == hnm))
                        )
                    )
                )
            )
        );
        if (!al_truthy(&(ok_t))) {
            None
        } else {
            let iv = xa_air_blk_insts(pblk);
            let st = xa_air_r5ai_pre_scan(iv, 0, iv.len(), base_vb, lim_vb, HashMap::new(), None, None, None, None, None, None, None, None);
            xa_air_r5ai_pre_conj_ok(xa_air_v_op_arg1(nth(0, tas)), st)
        }
    }
}

// local
fn xa_air_r5ai_pre_scan(iv: Vec<Val>, i: i64, n: i64, bvb: Val, lvb: Val, dm: Val, lc: Val, lm1: Val, rm: Val, xh: Val, ovf_z: Val, c_gt: Val, c_ge: Val, c_nov: Val) -> Val {
    if (i >= n) {
        vec![dm, c_gt, c_ge, c_nov]
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let ds = xa_air_inst_dsts(ins);
        let d = xa_air_r4_one_dst(ins);
        let dm1 = (if d.is_none() { dm } else { map_put(dm, d, ins) });
        if ((!d.is_none()) &&
            (op == "l.add") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, as_)) == lvb) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == 8)) {
            xa_air_r5ai_pre_scan(iv, al_wrap((i + 1)), n, bvb, lvb, dm1, d, lm1, rm, xh, ovf_z, c_gt, c_ge, c_nov)
        } else if ((!d.is_none()) &&
            (op == "l.gt") &&
            (xa_list_len(as_) == 2) &&
            (!lc.is_none()) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, as_)) == lc) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == lvb)) {
            xa_air_r5ai_pre_scan(iv, al_wrap((i + 1)), n, bvb, lvb, dm1, lc, lm1, rm, xh, ovf_z, d, c_ge, c_nov)
        } else if ((!d.is_none()) &&
            (op == "l.sub") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, as_)) == lvb) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == 1)) {
            xa_air_r5ai_pre_scan(iv, al_wrap((i + 1)), n, bvb, lvb, dm1, lc, d, rm, xh, ovf_z, c_gt, c_ge, c_nov)
        } else if ((!d.is_none()) &&
            (op == "l.and") &&
            (xa_list_len(as_) == 2) &&
            (!lm1.is_none()) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, as_)) == lm1) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == 7)) {
            xa_air_r5ai_pre_scan(iv, al_wrap((i + 1)), n, bvb, lvb, dm1, lc, lm1, d, xh, ovf_z, c_gt, c_ge, c_nov)
        } else if ((!d.is_none()) &&
            (op == "l.sub") &&
            (xa_list_len(as_) == 2) &&
            (!lm1.is_none()) &&
            (!rm.is_none()) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, as_)) == lm1) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == rm)) {
            xa_air_r5ai_pre_scan(iv, al_wrap((i + 1)), n, bvb, lvb, dm1, lc, lm1, rm, d, ovf_z, c_gt, c_ge, c_nov)
        } else if ((op == "l.add.ovf") &&
            (xa_list_len(ds) == 2) &&
            (xa_list_len(as_) == 2) &&
            (!xh.is_none()) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            (((xa_air_v_op_arg1(nth(0, as_)) == xh) && (xa_air_v_op_arg1(nth(1, as_)) == bvb)) ||
                ((xa_air_v_op_arg1(nth(0, as_)) == bvb) && (xa_air_v_op_arg1(nth(1, as_)) == xh)))) {
            xa_air_r5ai_pre_scan(iv, al_wrap((i + 1)), n, bvb, lvb, dm1, lc, lm1, rm, xh, xa_air_v_param_name(nth(1, ds)), c_gt, c_ge, c_nov)
        } else if ((!d.is_none()) &&
            (op == "l.zext") &&
            (xa_list_len(as_) == 2) &&
            (!ovf_z.is_none()) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == ovf_z)) {
            xa_air_r5ai_pre_scan(iv, al_wrap((i + 1)), n, bvb, lvb, dm1, lc, lm1, rm, xh, d, c_gt, c_ge, c_nov)
        } else if ((!d.is_none()) &&
            (op == "l.eq") &&
            (xa_list_len(as_) == 2) &&
            (!ovf_z.is_none()) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, as_)) == ovf_z) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == 0)) {
            xa_air_r5ai_pre_scan(iv, al_wrap((i + 1)), n, bvb, lvb, dm1, lc, lm1, rm, xh, ovf_z, c_gt, c_ge, d)
        } else if ((!d.is_none()) &&
            (op == "l.ge") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == 0) &&
            al_truthy(&({
                let si = dm.get(xa_air_v_op_arg1(nth(0, as_)));
                (
                    (!si.is_none()) &&
                    (
                        (xa_air_inst_op(si).to_string() == "l.sar") &&
                        (
                            (xa_list_len(xa_air_inst_args(si)) == 2) &&
                            (
                                al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(si))), sym("var")) &&
                                (
                                    (xa_air_v_op_arg1(nth(0, xa_air_inst_args(si))) == bvb) &&
                                    (
                                        al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(si))), sym("imm-i")) &&
                                        (xa_air_v_op_arg1(nth(1, xa_air_inst_args(si))) == 3)
                                    )
                                )
                            )
                        )
                    )
                )
            }))) {
            xa_air_r5ai_pre_scan(iv, al_wrap((i + 1)), n, bvb, lvb, dm1, lc, lm1, rm, xh, ovf_z, c_gt, d, c_nov)
        } else {
            xa_air_r5ai_pre_scan(iv, al_wrap((i + 1)), n, bvb, lvb, dm1, lc, lm1, rm, xh, ovf_z, c_gt, c_ge, c_nov)
        }
    }
}

/// Collect all boolean atoms conjoined via `l.ne _ 0` / `l.and` / `l.zext` into `cond-v` (tail-recursive worklist).
// local
fn xa_air_r5ai_conj_wl(wl: Val, dm: Val, seen: Val, fuel: i64) -> Val {
    if (wl.is_none() || (fuel <= 0)) {
        seen
    } else {
        let v = head(wl);
        let rest = tail(wl);
        if seen.contains_key(v) {
            xa_air_r5ai_conj_wl(rest, dm, seen, al_wrap((fuel - 1)))
        } else {
            let s1 = map_put(seen, v, true);
            let ins = dm.get(v);
            if ins.is_none() {
                xa_air_r5ai_conj_wl(rest, dm, s1, al_wrap((fuel - 1)))
            } else {
                let op = xa_air_inst_op(ins).to_string();
                let as_ = xa_air_inst_args(ins);
                if ((op == "l.ne") &&
                    (xa_list_len(as_) == 2) &&
                    al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                    al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
                    (xa_air_v_op_arg1(nth(1, as_)) == 0)) {
                    xa_air_r5ai_conj_wl(cons(xa_air_v_op_arg1(nth(0, as_)), rest), dm, s1, al_wrap((fuel - 1)))
                } else if ((op == "l.zext") && (xa_list_len(as_) == 2) && al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))) {
                    xa_air_r5ai_conj_wl(cons(xa_air_v_op_arg1(nth(1, as_)), rest), dm, s1, al_wrap((fuel - 1)))
                } else if ((op == "l.and") &&
                    (xa_list_len(as_) == 2) &&
                    al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                    al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))) {
                    xa_air_r5ai_conj_wl(cons(xa_air_v_op_arg1(nth(0, as_)), cons(xa_air_v_op_arg1(nth(1, as_)), rest)), dm, s1, al_wrap((fuel - 1)))
                } else {
                    xa_air_r5ai_conj_wl(rest, dm, s1, al_wrap((fuel - 1)))
                }
            }
        }
    }
}

// local
fn xa_air_r5ai_pre_conj_ok(cond_v: Val, st: Val) -> Val {
    let dm = nth(0, st);
    let c_gt = nth(1, st);
    let c_ge = nth(2, st);
    let c_nov = nth(3, st);
    if (c_gt.is_none() || c_ge.is_none() || c_nov.is_none()) {
        None
    } else {
        let atoms = xa_air_r5ai_conj_wl(vec![cond_v], dm, HashMap::new(), 24);
        (atoms.contains_key(c_gt) && (atoms.contains_key(c_ge) && atoms.contains_key(c_nov)))
    }
}

/// Require EITHER strict `ranged-fix` (`[-2^48, 2^48]`) for `base-vb`, `lim-vb`, `init-vb`, OR an explicit
/// `lv-bce-fh` preheader checking `lim+8 > lim && base>>3 >= 0 && ovf(base + last_iv) == 0` with `init == 0`
/// and both `base-vb, lim-vb` proven `(l.val.bits fix)` (`low3 == 0`)!
// local
fn xa_air_r5ai_find(fn_: Val, blks: Vec<Val>, b: i64, nb: i64, bi: Val, pc: Val, idom: Val, it: Val, uc_m: Val, db_m: Val, rfv_m: Val, fixv_m: Val) -> Val {
    if (b >= nb) {
        None
    } else {
        let blk = al_vec_ref(blks, b);
        let at = xa_air_blk_attrs(blk);
        let bnm = xa_air_blk_name(blk).to_string();
        if ((b == 0) ||
            (!(al_truthy(&(xa_air_v_has_attr_p(at, "loop-header"))))) ||
            al_truthy(&(xa_air_v_has_attr_p(at, "handler"))) ||
            it.contains_key(bnm)) {
            xa_air_r5ai_find(fn_, blks, al_wrap((b + 1)), nb, bi, pc, idom, it, uc_m, db_m, rfv_m, fixv_m)
        } else {
            let hit = xa_air_r5ai_try_ps(fn_, blks, b, nb, bnm, xa_air_blk_params(blk), 0, bi, pc, idom, it, uc_m, db_m, rfv_m, fixv_m);
            if (!hit.is_none()) {
                hit
            } else {
                xa_air_r5ai_find(fn_, blks, al_wrap((b + 1)), nb, bi, pc, idom, it, uc_m, db_m, rfv_m, fixv_m)
            }
        }
    }
}

// local
fn xa_air_r5ai_try_ps(fn_: Val, blks: Vec<Val>, b: i64, nb: i64, bnm: Val, ps: Val, k: i64, bi: Val, pc: Val, idom: Val, it: Val, uc_m: Val, db_m: Val, rfv_m: Val, fixv_m: Val) -> Val {
    if ps.is_none() {
        None
    } else {
        let p = head(ps);
        let pnm = xa_air_v_param_name(p);
        let ty = xa_air_v_param_type(p).to_string();
        if ((!(ty == "i64")) || (xa_list_len(p) >= 3)) {
            xa_air_r5ai_try_ps(fn_, blks, b, nb, bnm, tail(ps), al_wrap((k + 1)), bi, pc, idom, it, uc_m, db_m, rfv_m, fixv_m)
        } else {
            let us = xa_air_r5ai_find_uses(blks, 0, nb, pnm, HashMap::new(), HashMap::new(), HashMap::new(), None);
            let add_m = nth(1, us);
            let cmp_m = nth(2, us);
            let inc_m = nth(3, us);
            let base_vb = if (al_truthy(&(nth(0, us))) && (add_m.len() > 0) && (cmp_m.len() > 0) && (inc_m.len() > 0)) {
                xa_air_r5ai_same_val(map_keys(add_m), add_m, None)
            } else {
                None
            };
            let lim_vb = (if base_vb.is_none() { None } else { xa_air_r5ai_same_val(map_keys(cmp_m), cmp_m, None) });
            let sars = if lim_vb.is_none() {
                HashMap::new()
            } else {
                xa_air_r5ai_scan_sars(blks, 0, nb, add_m, uc_m, HashMap::new())
            };
            let r_ok = ((!lim_vb.is_none()) && (rfv_m.contains_key(base_vb) && rfv_m.contains_key(lim_vb)));
            let f_ok = ((!lim_vb.is_none()) && (fixv_m.contains_key(base_vb) && fixv_m.contains_key(lim_vb)));
            let cer = if ((!lim_vb.is_none()) &&
                    (sars.len() == add_m.len()) &&
                    (al_truthy(&(r_ok)) || al_truthy(&(f_ok)))) {
                xa_air_r5ai_check_edges(blks, 0, nb, b, bnm, k, idom, inc_m, uc_m, None, HashMap::new())
            } else {
                sym("bad")
            };
            let pre = if (al_eq(cer, sym("bad")) || (!(tail(cer).len() == inc_m.len()))) {
                sym("bad")
            } else {
                head(cer)
            };
            if ((!pre.is_none()) &&
                (!(al_eq(pre, sym("bad")))) &&
                al_truthy(&({
                    let iop = tail(pre);
                    al_or(
                        if al_truthy(&(r_ok)) {
                            (al_eq(xa_air_v_op_tag(iop), sym("imm-i")) || rfv_m.contains_key(xa_air_v_op_arg1(iop)))
                        } else {
                            None
                        },
                        || if al_truthy(&(f_ok)) {
                            xa_air_r5ai_pre_ovf_ok(al_vec_ref(blks, head(pre)), bnm, base_vb, lim_vb, iop)
                        } else {
                            None
                        }
                    )
                })) &&
                al_truthy(&({
                    let bdb = db_m.get(base_vb);
                    let ldb = db_m.get(lim_vb);
                    if (!bdb.is_none()) {
                        if (!ldb.is_none()) {
                            if al_truthy(&(xa_air_r1_dom_p(bdb, head(pre), idom, nb))) {
                                xa_air_r1_dom_p(ldb, head(pre), idom, nb)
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
                al_truthy(&(xa_air_r5ai_guard_ok(al_vec_ref(blks, b), b, cmp_m, inc_m, bi, pc, it, db_m, idom, nb))) &&
                al_truthy(&(xa_air_r2u_facts_clean_p(fn_, blks, map_put(HashMap::new(), pnm, true)))) &&
                al_truthy(&(xa_air_r2u_facts_clean_p(fn_, blks, inc_m))) &&
                al_truthy(&(xa_air_r2u_facts_clean_p(fn_, blks, sars))) &&
                al_truthy(&(xa_air_r2u_facts_clean_p(fn_, blks, add_m)))) {
                vec![b, k, pnm, head(pre), tail(pre), base_vb, lim_vb, add_m, cmp_m, inc_m, sars]
            } else {
                xa_air_r5ai_try_ps(fn_, blks, b, nb, bnm, tail(ps), al_wrap((k + 1)), bi, pc, idom, it, uc_m, db_m, rfv_m, fixv_m)
            }
        }
    }
}

// local
fn xa_air_r5ai_rw_iv(iv: Vec<Val>, i: i64, n: i64, ivnm: Val, lim_new: Val, add_m: Val, cmp_m: Val, inc_m: Val, sars: Val, acc: Val) -> Val {
    if (i >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let ins = al_vec_ref(iv, i);
        let d = xa_air_r4_one_dst(ins);
        if ((!d.is_none()) && (add_m.contains_key(d) || sars.contains_key(d))) {
            xa_air_r5ai_rw_iv(iv, al_wrap((i + 1)), n, ivnm, lim_new, add_m, cmp_m, inc_m, sars, acc)
        } else if ((!d.is_none()) && inc_m.contains_key(d)) {
            let ni = xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                "l.add",
                vec![vec![sym("var"), ivnm], vec![sym("imm-i"), 1]],
                None,
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            );
            xa_air_r5ai_rw_iv(iv, al_wrap((i + 1)), n, ivnm, lim_new, add_m, cmp_m, inc_m, sars, cons(ni, acc))
        } else if ((!d.is_none()) && cmp_m.contains_key(d)) {
            let ni = xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                xa_air_inst_op(ins),
                vec![vec![sym("var"), ivnm], vec![sym("var"), lim_new]],
                None,
                xa_air_inst_src(ins),
                None
            );
            xa_air_r5ai_rw_iv(iv, al_wrap((i + 1)), n, ivnm, lim_new, add_m, cmp_m, inc_m, sars, cons(ni, acc))
        } else {
            xa_air_r5ai_rw_iv(iv, al_wrap((i + 1)), n, ivnm, lim_new, add_m, cmp_m, inc_m, sars, cons(ins, acc))
        }
    }
}

// local
fn xa_air_r5ai_rw_pre_ops(ops: Val, hnm: Val, k: i64, init_new: Val, acc: Val) -> Val {
    if ops.is_none() {
        reverse(acc)
    } else {
        let a = head(ops);
        let tg = xa_air_v_op_tag(a);
        if (al_eq(tg, sym("blk-ref")) && (xa_air_v_op_arg1(a).to_string() == hnm)) {
            xa_air_r5ai_rw_pre_ops(tail(ops), hnm, k, init_new, cons(
                vec![
                    sym("blk-ref"),
                    hnm,
                    xa_air_r4uf_set_nth(xa_air_v_op_arg2(a), k, vec![sym("var"), init_new], 0, None)
                ],
                acc
            ))
        } else {
            xa_air_r5ai_rw_pre_ops(tail(ops), hnm, k, init_new, cons(a, acc))
        }
    }
}

// local
fn xa_air_r5ai_build_sub(ks: Val, ivnm: Val, m: Val) -> Val {
    if ks.is_none() {
        m
    } else {
        xa_air_r5ai_build_sub(tail(ks), ivnm, map_put(m, head(ks), vec![sym("var"), ivnm]))
    }
}

// local
fn xa_air_r5ai_apply(fn_: Val, blks: Vec<Val>, nb: i64, hit: Val) -> Val {
    let hbid = nth(0, hit);
    let k = nth(1, hit);
    let ivnm = nth(2, hit);
    let pre_id = nth(3, hit);
    let init_vb = nth(4, hit);
    let base_vb = nth(5, hit);
    let lim_vb = nth(6, hit);
    let add_m = nth(7, hit);
    let cmp_m = nth(8, hit);
    let inc_m = nth(9, hit);
    let sars = nth(10, hit);
    let vt = xa_air_fn_valtbl(fn_);
    let hnm = (xa_air_blk_name(al_vec_ref(blks, hbid))).to_string();
    let bs = xa_air_opt_loop_fresh_blk("_r5ab_", "", 0, vt, HashMap::new());
    let tk1 = map_put(HashMap::new(), bs, true);
    let is = xa_air_opt_loop_fresh_blk("_r5ai_", "", 0, vt, tk1);
    let tk2 = map_put(tk1, is, true);
    let ls = xa_air_opt_loop_fresh_blk("_r5al_", "", 0, vt, tk2);
    let tk3 = map_put(tk2, ls, true);
    let in_ = xa_air_opt_loop_fresh_blk("_r5a0_", "", 0, vt, tk3);
    let tk4 = map_put(tk3, in_, true);
    let ln = xa_air_opt_loop_fresh_blk("_r5an_", "", 0, vt, tk4);
    let pre_is = if al_eq(xa_air_v_op_tag(init_vb), sym("imm-i")) {
        vec![
            xa_air_mk_inst(
                vec![vec![bs, "i64"]],
                "l.sar",
                vec![vec![sym("var"), base_vb], vec![sym("imm-i"), 3]],
                None,
                None,
                None
            ),
            xa_air_mk_inst(
                vec![vec![ls, "i64"]],
                "l.sar",
                vec![vec![sym("var"), lim_vb], vec![sym("imm-i"), 3]],
                None,
                None,
                None
            ),
            xa_air_mk_inst(
                vec![vec![in_, "i64"]],
                "l.add",
                vec![vec![sym("var"), bs], vec![sym("imm-i"), al_div(xa_air_v_op_arg1(init_vb), 8)]],
                None,
                None,
                None
            ),
            xa_air_mk_inst(
                vec![vec![ln, "i64"]],
                "l.add",
                vec![vec![sym("var"), bs], vec![sym("var"), ls]],
                None,
                None,
                None
            )
        ]
    } else {
        vec![
            xa_air_mk_inst(
                vec![vec![bs, "i64"]],
                "l.sar",
                vec![vec![sym("var"), base_vb], vec![sym("imm-i"), 3]],
                None,
                None,
                None
            ),
            xa_air_mk_inst(
                vec![vec![is, "i64"]],
                "l.sar",
                vec![init_vb, vec![sym("imm-i"), 3]],
                None,
                None,
                None
            ),
            xa_air_mk_inst(
                vec![vec![ls, "i64"]],
                "l.sar",
                vec![vec![sym("var"), lim_vb], vec![sym("imm-i"), 3]],
                None,
                None,
                None
            ),
            xa_air_mk_inst(
                vec![vec![in_, "i64"]],
                "l.add",
                vec![vec![sym("var"), bs], vec![sym("var"), is]],
                None,
                None,
                None
            ),
            xa_air_mk_inst(
                vec![vec![ln, "i64"]],
                "l.add",
                vec![vec![sym("var"), bs], vec![sym("var"), ls]],
                None,
                None,
                None
            )
        ]
    };
    let b1 = xa_air_r5ai_rw_blks(blks, 0, nb, pre_id, hnm, k, ivnm, in_, ln, pre_is, add_m, cmp_m, inc_m, sars, None);
    let sub_m = xa_air_r5ai_build_sub(map_keys(sars), ivnm, HashMap::new());
    let b2 = xa_air_r5_sub_blks(b1, 0, nb, sub_m, None);
    xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn_, b2))
}

// local
fn xa_air_r5ai_rw_blks(blks: Vec<Val>, b: i64, nb: i64, pre_id: i64, hnm: Val, k: i64, ivnm: Val, in_: Val, ln: Val, pre_is: Val, add_m: Val, cmp_m: Val, inc_m: Val, sars: Val, acc: Val) -> Val {
    if (b >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let blk = al_vec_ref(blks, b);
        let tm = xa_air_blk_term(blk);
        let iv1 = xa_air_r5ai_rw_iv(xa_air_blk_insts(blk), 0, xa_air_blk_insts(blk).len(), ivnm, ln, add_m, cmp_m, inc_m, sars, None);
        let iv2 = if (b == pre_id) {
            xa_air_list_to_vec(xa_append_fast(reverse(xa_air_opt_gvn_prefix(iv1, 0, iv1.len(), None)), pre_is))
        } else {
            iv1
        };
        let tm1 = if ((b == pre_id) && (!tm.is_none())) {
            xa_air_mk_term(
                xa_air_term_op(tm),
                xa_air_r5ai_rw_pre_ops(xa_air_term_args(tm), hnm, k, in_, None),
                xa_air_term_src(tm),
                xa_air_term_attrs(tm)
            )
        } else {
            tm
        };
        xa_air_r5ai_rw_blks(blks, al_wrap((b + 1)), nb, pre_id, hnm, k, ivnm, in_, ln, pre_is, add_m, cmp_m, inc_m, sars, cons(
            xa_air_mk_blk(b, xa_air_blk_name(blk), xa_air_blk_params(blk), iv2, tm1, xa_air_blk_attrs(blk)),
            acc
        ))
    }
}

/// Collect all entry & block params carrying `(fix)` + `(range lo hi)` within `[-2^45, 2^45]` (safe under `8*(base+lim)`!).
// local
fn xa_air_r5ai_collect_rfix(blks: Vec<Val>, b: i64, nb: i64, m: Val) -> Val {
    if (b >= nb) {
        m
    } else {
        xa_air_r5ai_collect_rfix(blks, al_wrap((b + 1)), nb, xa_air_r5ai_crf_ps(xa_air_blk_params(al_vec_ref(blks, b)), m))
    }
}

// local
fn xa_air_r5ai_crf_ps(ps: Val, m: Val) -> Val {
    if ps.is_none() {
        m
    } else {
        let p = head(ps);
        let m1 = if al_truthy(&(xa_air_r5ua_ranged_fix_p(p))) {
            map_put(m, xa_air_v_param_name(p), true)
        } else {
            m
        };
        xa_air_r5ai_crf_ps(tail(ps), m1)
    }
}

// local
fn xa_air_r5ai_rounds(fn_: Val, rem: i64) -> Val {
    if (rem <= 0) {
        fn_
    } else {
        let blks = xa_air_fn_blocks(fn_);
        let nb = blks.len();
        if ((nb < 3) ||
            (!(al_truthy(&(xa_air_r5_has_lh_p(blks, 0, nb))))) ||
            (!(al_truthy(&(xa_air_r4_no_reg_p(blks, 0, nb)))))) {
            fn_
        } else {
            let bi = xa_air_fn_blkidx(fn_);
            let pri = xa_air_opt_blks_pri(blks, bi);
            let rpo = nth(1, pri);
            let idom = nth(2, pri);
            if (!(xa_list_len(rpo) == nb)) {
                fn_
            } else {
                let it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, HashMap::new());
                let pc = xa_air_opt_l_dp_pred_counts(blks, 0, nb, bi, HashMap::new());
                let uc_m = xa_air_r5_uc_blks(blks, 0, nb, HashMap::new());
                let db_m = xa_air_r5ca_def_blks(blks, 0, nb, HashMap::new());
                let rfix_m = xa_air_r5ai_collect_rfix(blks, 0, nb, HashMap::new());
                let rfv_m = xa_air_r5ai_rfix_rpo(rpo, blks, xa_air_fn_valtbl(fn_), rfix_m, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new());
                let fix_m = xa_air_r5sb_fix_params(blks, 0, nb, HashMap::new());
                let fixv_m = xa_air_r5ai_rfix_rpo(rpo, blks, xa_air_fn_valtbl(fn_), fix_m, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new());
                let hit = xa_air_r5ai_find(fn_, blks, 0, nb, bi, pc, idom, it, uc_m, db_m, rfv_m, fixv_m);
                if hit.is_none() {
                    fn_
                } else {
                    xa_air_r5ai_rounds(xa_air_r5ai_apply(fn_, blks, nb, hit), al_wrap((rem - 1)))
                }
            }
        }
    }
}

/// Hoist loop-invariant `i64` (factless) or `val` (non-owning, facts covered by `init`!) loop-header params:
/// requires `init != pnm`, `idb != b` (strictly defined outside `H`), `dom(idb, pre-id)`, `dom(pre-id, b)`, and `r2u-facts-clean-p`.
// local
fn xa_air_r5ai_inv_val_safe_p(p: Val, init: Val, vt: Val) -> Val {
    let pfs = xa_air_v_param_facts(p);
    let ifs = xa_air_v_val_facts(init, vt);
    if al_truthy(&(xa_air_opt_ll_params_ok_p(vec![p]))) {
        if al_truthy(&(xa_air_opt_ll_params_ok_p(vec![vec![init, "val", ifs]]))) {
            xa_air_opt_ll_facts_cover_p(pfs, ifs)
        } else {
            None
        }
    } else {
        None
    }
}

// local
fn xa_air_r5ai_inv_find_ps(fn_: Val, blks: Vec<Val>, b: i64, nb: i64, bnm: Val, ps: Val, k: i64, idom: Val, db_m: Val) -> Val {
    if ps.is_none() {
        None
    } else {
        let p = head(ps);
        let pnm = xa_air_v_param_name(p);
        let ty = xa_air_v_param_type(p).to_string();
        let vt = xa_air_fn_valtbl(fn_);
        let ty_ok = (((ty == "i64") && (xa_list_len(p) < 3)) || (ty == "val"));
        if (al_truthy(&(ty_ok)) &&
            al_truthy(&(xa_air_r2u_facts_clean_p(fn_, blks, map_put(HashMap::new(), pnm, true))))) {
            let ip = xa_air_r5ub_inv_pre(blks, 0, nb, b, bnm, k, pnm, idom, None);
            if ((!ip.is_none()) &&
                (!(al_eq(ip, sym("bad")))) &&
                (!(tail(ip) == pnm)) &&
                ((xa_air_v_op_type(vec![sym("var"), tail(ip)], vt)).to_string() == ty) &&
                ((ty == "i64") || al_truthy(&(xa_air_r5ai_inv_val_safe_p(p, tail(ip), vt)))) &&
                al_truthy(&(xa_air_r1_dom_p(head(ip), b, idom, nb))) &&
                al_truthy(&({
                    let idb = db_m.get(tail(ip));
                    if (!idb.is_none()) {
                        (if (!(idb == b)) { xa_air_r1_dom_p(idb, head(ip), idom, nb) } else { None })
                    } else {
                        None
                    }
                }))) {
                vec![b, k, pnm, tail(ip)]
            } else {
                xa_air_r5ai_inv_find_ps(fn_, blks, b, nb, bnm, tail(ps), al_wrap((k + 1)), idom, db_m)
            }
        } else {
            xa_air_r5ai_inv_find_ps(fn_, blks, b, nb, bnm, tail(ps), al_wrap((k + 1)), idom, db_m)
        }
    }
}

// local
fn xa_air_r5ai_inv_find(fn_: Val, blks: Vec<Val>, b: i64, nb: i64, idom: Val, it: Val, db_m: Val) -> Val {
    if (b >= nb) {
        None
    } else {
        let blk = al_vec_ref(blks, b);
        let at = xa_air_blk_attrs(blk);
        let bnm = xa_air_blk_name(blk).to_string();
        if ((b == 0) ||
            (!(al_truthy(&(xa_air_v_has_attr_p(at, "loop-header"))))) ||
            al_truthy(&(xa_air_v_has_attr_p(at, "handler"))) ||
            it.contains_key(bnm)) {
            xa_air_r5ai_inv_find(fn_, blks, al_wrap((b + 1)), nb, idom, it, db_m)
        } else {
            let hit = xa_air_r5ai_inv_find_ps(fn_, blks, b, nb, bnm, xa_air_blk_params(blk), 0, idom, db_m);
            if (!hit.is_none()) {
                hit
            } else {
                xa_air_r5ai_inv_find(fn_, blks, al_wrap((b + 1)), nb, idom, it, db_m)
            }
        }
    }
}

// local
fn xa_air_r5ai_inv_drop_blks(blks: Vec<Val>, b: i64, nb: i64, hbid: i64, hnm: Val, k: i64, acc: Val) -> Val {
    if (b >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let blk = al_vec_ref(blks, b);
        let tm = xa_air_blk_term(blk);
        let nps = if (b == hbid) {
            xa_air_r4d2_drop_nth(xa_air_blk_params(blk), k, 0, None)
        } else {
            xa_air_blk_params(blk)
        };
        let ntm = if tm.is_none() {
            None
        } else {
            xa_air_mk_term(
                xa_air_term_op(tm),
                xa_air_r5ub_drop_k_ops(xa_air_term_args(tm), hnm, k, None),
                xa_air_term_src(tm),
                xa_air_term_attrs(tm)
            )
        };
        xa_air_r5ai_inv_drop_blks(blks, al_wrap((b + 1)), nb, hbid, hnm, k, cons(
            xa_air_mk_blk(b, xa_air_blk_name(blk), nps, xa_air_blk_insts(blk), ntm, xa_air_blk_attrs(blk)),
            acc
        ))
    }
}

// local
fn xa_air_r5ai_inv_rounds(fn_: Val, rem: i64) -> Val {
    if (rem <= 0) {
        fn_
    } else {
        let blks = xa_air_fn_blocks(fn_);
        let nb = blks.len();
        if ((nb < 2) ||
            (!(al_truthy(&(xa_air_r5_has_lh_p(blks, 1, nb))))) ||
            (!(al_truthy(&(xa_air_r4_no_reg_p(blks, 0, nb)))))) {
            fn_
        } else {
            let bi = xa_air_fn_blkidx(fn_);
            let pri = xa_air_opt_blks_pri(blks, bi);
            let rpo = nth(1, pri);
            let idom = nth(2, pri);
            if (!(xa_list_len(rpo) == nb)) {
                fn_
            } else {
                let it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, HashMap::new());
                let db_m = xa_air_r5ca_def_blks(blks, 0, nb, HashMap::new());
                let hit = xa_air_r5ai_inv_find(fn_, blks, 0, nb, idom, it, db_m);
                if hit.is_none() {
                    fn_
                } else {
                    let hbid = nth(0, hit);
                    let hnm = (xa_air_blk_name(al_vec_ref(blks, hbid))).to_string();
                    let b1 = xa_air_r5ai_inv_drop_blks(blks, 0, nb, hbid, hnm, nth(1, hit), None);
                    let b2 = xa_air_r5_sub_blks(b1, 0, nb, map_put(HashMap::new(), nth(2, hit), vec![sym("var"), nth(3, hit)]), None);
                    xa_air_r5ai_inv_rounds(xa_air_opt_rebuild_fn(fn_, b2), al_wrap((rem - 1)))
                }
            }
        }
    }
}

/// Hoist & CSE `(l.val.bits p)` for `(fix)` entry params `p` (`b0` params with 0 backedges to `b0`!) into `b0`
/// (100% GC-safe because `(fix)` is a non-heap immediate!), guaranteeing identical SSA `base-vb`/`lim-vb` across preheader & loop!
// local
fn xa_air_r5ai_eb_fix_ps(ps: Val, m: Val) -> Val {
    if ps.is_none() {
        m
    } else {
        let p = head(ps);
        let pnm = xa_air_v_param_name(p);
        let ty = xa_air_v_param_type(p).to_string();
        let ok = if (ty == "val") {
            (if (xa_list_len(p) >= 3) { xa_air_r5sb_has_fix_p(nth(2, p)) } else { None })
        } else {
            None
        };
        xa_air_r5ai_eb_fix_ps(tail(ps), (if al_truthy(&(ok)) { map_put(m, pnm, true) } else { m }))
    }
}

// local
fn xa_air_r5ai_eb_scan_iv(iv: Vec<Val>, i: i64, n: i64, b: i64, fp_m: Val, fn_: Val, blks: Vec<Val>, b0_m: Val, sub_m: Val, drop_m: Val, need_m: Val) -> Val {
    if (i >= n) {
        vec![b0_m, sub_m, drop_m, need_m]
    } else {
        let ins = al_vec_ref(iv, i);
        let d = xa_air_r4_one_dst(ins);
        let as_ = xa_air_inst_args(ins);
        if ((!d.is_none()) &&
            xa_air_inst_facts(ins).is_none() &&
            xa_air_inst_attrs(ins).is_none() &&
            (xa_air_inst_op(ins).to_string() == "l.val.bits") &&
            (xa_list_len(as_) == 1) &&
            al_eq(xa_air_v_op_tag(head(as_)), sym("var")) &&
            fp_m.contains_key(xa_air_v_op_arg1(head(as_)))) {
            let pnm = xa_air_v_op_arg1(head(as_));
            let b0d = b0_m.get(pnm);
            if ((b == 0) && b0d.is_none()) {
                xa_air_r5ai_eb_scan_iv(iv, al_wrap((i + 1)), n, b, fp_m, fn_, blks, map_put(b0_m, pnm, d), sub_m, drop_m, need_m)
            } else if ((!b0d.is_none()) &&
                al_truthy(&(xa_air_r2u_facts_clean_p(fn_, blks, map_put(HashMap::new(), d, true))))) {
                xa_air_r5ai_eb_scan_iv(iv, al_wrap((i + 1)), n, b, fp_m, fn_, blks, b0_m, map_put(sub_m, d, vec![sym("var"), b0d]), map_put(drop_m, d, true), need_m)
            } else if (b0d.is_none() &&
                (b > 0) &&
                al_truthy(&(xa_air_r2u_facts_clean_p(fn_, blks, map_put(HashMap::new(), d, true))))) {
                xa_air_r5ai_eb_scan_iv(iv, al_wrap((i + 1)), n, b, fp_m, fn_, blks, b0_m, sub_m, drop_m, map_put(need_m, pnm, cons(d, need_m.get(pnm))))
            } else {
                xa_air_r5ai_eb_scan_iv(iv, al_wrap((i + 1)), n, b, fp_m, fn_, blks, b0_m, sub_m, drop_m, need_m)
            }
        } else {
            xa_air_r5ai_eb_scan_iv(iv, al_wrap((i + 1)), n, b, fp_m, fn_, blks, b0_m, sub_m, drop_m, need_m)
        }
    }
}

// local
fn xa_air_r5ai_eb_scan_blks(blks: Vec<Val>, b: i64, nb: i64, fp_m: Val, fn_: Val, b0_m: Val, sub_m: Val, drop_m: Val, need_m: Val) -> Val {
    if (b >= nb) {
        vec![sub_m, drop_m, need_m]
    } else {
        let iv = xa_air_blk_insts(al_vec_ref(blks, b));
        let r = xa_air_r5ai_eb_scan_iv(iv, 0, iv.len(), b, fp_m, fn_, blks, b0_m, sub_m, drop_m, need_m);
        xa_air_r5ai_eb_scan_blks(blks, al_wrap((b + 1)), nb, fp_m, fn_, nth(0, r), nth(1, r), nth(2, r), nth(3, r))
    }
}

// local
fn xa_air_r5ai_eb_bind_ds(ds: Val, nv: Val, sub_m: Val, drop_m: Val) -> Val {
    if ds.is_none() {
        cons(sub_m, drop_m)
    } else {
        xa_air_r5ai_eb_bind_ds(tail(ds), nv, map_put(sub_m, head(ds), vec![sym("var"), nv]), map_put(drop_m, head(ds), true))
    }
}

// local
fn xa_air_r5ai_eb_add_need(ks: Val, need_m: Val, vt: Val, tk: Val, sub_m: Val, drop_m: Val, h_is: Val) -> Val {
    if ks.is_none() {
        vec![sub_m, drop_m, reverse(h_is)]
    } else {
        let pnm = head(ks);
        let ds = need_m.get(pnm);
        if (ds.is_none() || tail(ds).is_none()) {
            xa_air_r5ai_eb_add_need(tail(ks), need_m, vt, tk, sub_m, drop_m, h_is)
        } else {
            let nv = xa_air_opt_loop_fresh_blk("_r6ev_", "", 0, vt, tk);
            let ni = xa_air_mk_inst(vec![vec![nv, "i64"]], "l.val.bits", vec![vec![sym("var"), pnm]], None, None, None);
            let r = xa_air_r5ai_eb_bind_ds(ds, nv, sub_m, drop_m);
            xa_air_r5ai_eb_add_need(tail(ks), need_m, vt, map_put(tk, nv, true), head(r), tail(r), cons(ni, h_is))
        }
    }
}

// local
fn xa_air_r5ai_hoist_eb_fn(fn_: Val) -> Val {
    let blks = xa_air_fn_blocks(fn_);
    let nb = blks.len();
    if ((nb < 2) || (!(al_truthy(&(xa_air_r4_no_reg_p(blks, 0, nb)))))) {
        fn_
    } else {
        let b0 = blks[0];
        let b0nm = xa_air_blk_name(b0).to_string();
        let pc = xa_air_opt_l_dp_pred_counts(blks, 0, nb, xa_air_fn_blkidx(fn_), HashMap::new());
        let fp_m = if ({
                let c = pc.get(0);
                if c.is_none() {
                    0
                } else {
                    c
                }
            } > 2) {
            HashMap::new()
        } else {
            xa_air_r5ai_eb_fix_ps(xa_air_blk_params(b0), HashMap::new())
        };
        if (fp_m.len() == 0) {
            fn_
        } else {
            let sc = xa_air_r5ai_eb_scan_blks(blks, 0, nb, fp_m, fn_, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new());
            let ad = xa_air_r5ai_eb_add_need(map_keys(nth(2, sc)), nth(2, sc), xa_air_fn_valtbl(fn_), HashMap::new(), nth(0, sc), nth(1, sc), None);
            let sub_m = nth(0, ad);
            let drop_m = nth(1, ad);
            let h_is = nth(2, ad);
            if (drop_m.len() == 0) {
                fn_
            } else {
                let b1 = xa_air_r6vl_rw_blks(blks, 0, nb, sub_m, drop_m, None);
                let nb0 = b1[0];
                let iv0 = xa_air_blk_insts(nb0);
                let pe = xa_air_r5ua_prefix_end(iv0, 0, iv0.len());
                let niv0 = if h_is.is_none() {
                    iv0
                } else {
                    xa_air_list_to_vec(
                        xa_append_fast(
                            reverse(xa_air_opt_gvn_prefix(iv0, 0, pe, None)),
                            xa_append_fast(h_is, reverse(xa_air_opt_gvn_prefix(iv0, pe, iv0.len(), None)))
                        )
                    )
                };
                let b2 = if h_is.is_none() {
                    b1
                } else {
                    xa_air_r2_apply_edits(
                        b1,
                        0,
                        nb,
                        map_put(HashMap::new(), 0, xa_air_mk_blk(0, b0nm, xa_air_blk_params(nb0), niv0, xa_air_blk_term(nb0), xa_air_blk_attrs(nb0))),
                        None
                    )
                };
                xa_air_opt_rebuild_fn(fn_, b2)
            }
        }
    }
}

pub fn xa_air_opt_r5_unbox_affine_iv_fn(fn_: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) {
        fn_
    } else {
        xa_air_r5ai_rounds(xa_air_r5ai_hoist_eb_fn(xa_air_r5ai_inv_rounds(fn_, 6)), 2)
    }
}

// local
fn xa_air_r5scu_pure_op_p(op: String) -> Val {
    (
        (op == "l.shl") ||
        (
            (op == "l.shr") ||
            (
                (op == "l.sar") ||
                (
                    (op == "l.add") ||
                    (
                        (op == "l.sub") ||
                        (
                            (op == "l.and") ||
                            (
                                (op == "l.or") ||
                                (
                                    (op == "l.xor") ||
                                    (
                                        (op == "l.sext") ||
                                        ((op == "l.zext") || ((op == "l.trunc") || ((op == "l.select") || (op == "h.const"))))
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

/// Collect `v -> blk-id` (or `'multi` if used in > 1 block) across all blocks & terminators.
// local
fn xa_air_r5scu_use_blks(blks: Vec<Val>, b: i64, nb: i64, m: Val) -> Val {
    if (b >= nb) {
        m
    } else {
        let blk = al_vec_ref(blks, b);
        let iv = xa_air_blk_insts(blk);
        let tm = xa_air_blk_term(blk);
        let vs = xa_air_r4jt_blk_vars(
            iv,
            0,
            iv.len(),
            if tm.is_none() {
                HashMap::new()
            } else {
                xa_air_r4_collect_vars_ops(xa_air_term_args(tm), HashMap::new())
            }
        );
        xa_air_r5scu_use_blks(blks, al_wrap((b + 1)), nb, xa_air_r5scu_mark_vs(map_keys(vs), b, m))
    }
}

/// Collect `v -> list of blk-ids` (up to 4) where `v` is used across all blocks & terminators (or `'many`).
// local
fn xa_air_r5scu_mark_vs(ks: Val, b: i64, m: Val) -> Val {
    if ks.is_none() {
        m
    } else {
        let v = head(ks);
        let old = m.get(v);
        let nw = (if al_eq(old, sym("many")) { sym("many") } else { (if old.is_none() { vec![b] } else { (if (xa_list_len(old) >= 4) { sym("many") } else { cons(b, old) }) }) });
        xa_air_r5scu_mark_vs(tail(ks), b, map_put(m, v, nw))
    }
}

// local
fn xa_air_r5scu_all_cold_dom(tbs: Val, b: i64, blks: Vec<Val>, nb: i64, idom: Val) -> Val {
    if tbs.is_none() {
        true
    } else {
        let tb = head(tbs);
        let tblk = al_vec_ref(blks, tb);
        let tiv = xa_air_blk_insts(tblk);
        if ((!(tb == b)) &&
            al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(tblk), "cold"))) &&
            (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(tblk), "handler"))))) &&
            (xa_air_r5ua_prefix_end(tiv, 0, tiv.len()) == 0) &&
            al_truthy(&(xa_air_r1_dom_p(b, tb, idom, nb)))) {
            xa_air_r5scu_all_cold_dom(tail(tbs), b, blks, nb, idom)
        } else {
            None
        }
    }
}

/// Add `(cons orig-dst ins)` into `sink-m[tb]` for every cold block `tb` in `tbs`.
// local
fn xa_air_r5scu_add_sinks(tbs: Val, ins: Val, d: Val, sink_m: Val) -> Val {
    if tbs.is_none() {
        sink_m
    } else {
        let tb = head(tbs);
        let prev = sink_m.get(tb);
        xa_air_r5scu_add_sinks(tail(tbs), ins, d, map_put(sink_m, tb, cons(cons(d, ins), (if prev.is_none() { None } else { prev }))))
    }
}

// local
fn xa_air_r5scu_scan_iv(iv: Vec<Val>, i: i64, n: i64, b: i64, blks: Vec<Val>, nb: i64, idom: Val, ub_m: Val, fn_: Val, sink_m: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        vec![(if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { iv }), sink_m, chg]
    } else {
        let ins = al_vec_ref(iv, i);
        let d = xa_air_r4_one_dst(ins);
        let tbs = if ((!d.is_none()) &&
                xa_air_inst_facts(ins).is_none() &&
                xa_air_inst_attrs(ins).is_none() &&
                al_truthy(&(xa_air_r5scu_pure_op_p(xa_air_inst_op(ins).to_string())))) {
            ub_m.get(d)
        } else {
            None
        };
        let ok = if pairp(tbs) {
            if (!(al_eq(tbs, sym("many")))) {
                if al_truthy(&(xa_air_r5scu_all_cold_dom(tbs, b, blks, nb, idom))) {
                    xa_air_r2u_facts_clean_p(fn_, blks, map_put(HashMap::new(), d, true))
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
            xa_air_r5scu_scan_iv(iv, al_wrap((i + 1)), n, b, blks, nb, idom, ub_m, fn_, sink_m, cons(ins, acc), chg)
        } else {
            xa_air_r5scu_scan_iv(iv, al_wrap((i + 1)), n, b, blks, nb, idom, ub_m, fn_, xa_air_r5scu_add_sinks(tbs, ins, d, sink_m), acc, true)
        }
    }
}

// local
fn xa_air_r5scu_rpo(rpo: Val, blks: Vec<Val>, nb: i64, idom: Val, ub_m: Val, fn_: Val, edits: Val, sink_m: Val, chg: Val) -> Val {
    if rpo.is_none() {
        vec![edits, sink_m, chg]
    } else {
        let b = head(rpo);
        let blk = al_vec_ref(blks, b);
        if al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold"))) {
            xa_air_r5scu_rpo(tail(rpo), blks, nb, idom, ub_m, fn_, edits, sink_m, chg)
        } else {
            let iv = xa_air_blk_insts(blk);
            let r = xa_air_r5scu_scan_iv(iv, 0, iv.len(), b, blks, nb, idom, ub_m, fn_, sink_m, None, None);
            let ed1 = if al_truthy(&(nth(2, r))) {
                map_put(edits, b, xa_air_mk_blk(
                    b,
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    nth(0, r),
                    xa_air_blk_term(blk),
                    xa_air_blk_attrs(blk)
                ))
            } else {
                edits
            };
            xa_air_r5scu_rpo(tail(rpo), blks, nb, idom, ub_m, fn_, ed1, nth(1, r), (if al_truthy(&(chg)) { chg } else { nth(2, r) }))
        }
    }
}

/// Instantiate sunk instructions into cold block `b` with fresh SSA destination names (zero duplicate SSA defs across blocks!).
// local
fn xa_air_r5scu_inst_sinks(sk: Val, b: i64, vt: Val, taken: Val, sm: Val, acc: Val) -> Val {
    if sk.is_none() {
        vec![reverse(acc), sm, taken]
    } else {
        let pr = head(sk);
        let od = head(pr);
        let ins = tail(pr);
        let dty = xa_air_v_dst_type(head(xa_air_inst_dsts(ins)));
        let nd = xa_air_opt_loop_fresh_blk("_r5sc_", "", al_wrap((al_wrap((b * 64)) + taken.len())), vt, taken);
        let as1 = xa_air_opt_subst_ops(xa_air_inst_args(ins), sm, None);
        let ni = xa_air_mk_inst(vec![vec![nd, dty]], xa_air_inst_op(ins), as1, None, xa_air_inst_src(ins), None);
        xa_air_r5scu_inst_sinks(tail(sk), b, vt, map_put(taken, nd, true), map_put(sm, od, vec![sym("var"), nd]), cons(ni, acc))
    }
}

// local
fn xa_air_r5scu_apply_sinks(blks: Vec<Val>, b: i64, nb: i64, sink_m: Val, vt: Val, taken: Val, acc: Val) -> Val {
    if (b >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let blk = al_vec_ref(blks, b);
        let sk = sink_m.get(b);
        if sk.is_none() {
            xa_air_r5scu_apply_sinks(blks, al_wrap((b + 1)), nb, sink_m, vt, taken, cons(blk, acc))
        } else {
            let ir = xa_air_r5scu_inst_sinks(reverse(sk), b, vt, taken, HashMap::new(), None);
            let sis = nth(0, ir);
            let sm = nth(1, ir);
            let tk1 = nth(2, ir);
            let iv0 = xa_air_r2rl_sub_insts(xa_air_blk_insts(blk), sm);
            let n0 = iv0.len();
            let tm0 = xa_air_blk_term(blk);
            let tm1 = if tm0.is_none() {
                None
            } else {
                xa_air_mk_term(
                    xa_air_term_op(tm0),
                    xa_air_opt_subst_ops(xa_air_term_args(tm0), sm, None),
                    xa_air_term_src(tm0),
                    xa_air_term_attrs(tm0)
                )
            };
            let pe = xa_air_r5ua_prefix_end(iv0, 0, n0);
            let pre = reverse(xa_air_opt_gvn_prefix(iv0, 0, pe, None));
            let tail_2 = reverse(xa_air_opt_gvn_prefix(iv0, pe, n0, None));
            let iv1 = xa_air_list_to_vec(xa_append_fast(pre, xa_append_fast(sis, tail_2)));
            let nbk = xa_air_mk_blk(b, xa_air_blk_name(blk), xa_air_blk_params(blk), iv1, tm1, xa_air_blk_attrs(blk));
            xa_air_r5scu_apply_sinks(blks, al_wrap((b + 1)), nb, sink_m, vt, tk1, cons(nbk, acc))
        }
    }
}

// local
fn xa_air_r5scu_rounds(fn_: Val, rem: i64) -> Val {
    if (rem <= 0) {
        fn_
    } else {
        let blks = xa_air_fn_blocks(fn_);
        let nb = blks.len();
        if ((nb < 2) || (!(al_truthy(&(xa_air_r4_no_reg_p(blks, 0, nb)))))) {
            fn_
        } else {
            let bi = xa_air_fn_blkidx(fn_);
            let vt = xa_air_fn_valtbl(fn_);
            let pri = xa_air_opt_blks_pri(blks, bi);
            let rpo = nth(1, pri);
            let idom = nth(2, pri);
            if (!(xa_list_len(rpo) == nb)) {
                fn_
            } else {
                let ub_m = xa_air_r5scu_use_blks(blks, 0, nb, HashMap::new());
                let r = xa_air_r5scu_rpo(rpo, blks, nb, idom, ub_m, fn_, HashMap::new(), HashMap::new(), None);
                if (!(al_truthy(&(nth(2, r))))) {
                    fn_
                } else {
                    let b1 = xa_air_r2_apply_edits(blks, 0, nb, nth(0, r), None);
                    let b2 = xa_air_r5scu_apply_sinks(b1, 0, nb, nth(1, r), vt, HashMap::new(), None);
                    xa_air_r5scu_rounds(xa_air_opt_rebuild_fn(fn_, b2), al_wrap((rem - 1)))
                }
            }
        }
    }
}

pub fn xa_air_opt_r5_sink_cold_use_fn(fn_: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) {
        fn_
    } else {
        xa_air_r5scu_rounds(fn_, 3)
    }
}

// local
fn xa_air_r6vl_fixed_vec_p(fs: Val) -> Val {
    if fs.is_none() {
        None
    } else if (pairp(head(fs)) &&
        (head(head(fs)).to_string() == "kind") &&
        pairp(tail(head(fs))) &&
        al_truthy(&({
            let k = (nth(1, head(fs))).to_string();
            ((k == "i64-vec") || ((k == "i32-vec") || ((k == "f64-vec") || (k == "f32-vec"))))
        }))) {
        true
    } else {
        xa_air_r6vl_fixed_vec_p(tail(fs))
    }
}

// local
fn xa_air_r6vl_len_k(fs: Val) -> Val {
    let lf = xa_air_r3lp_len_fact(fs);
    if (pairp(lf) &&
        pairp(tail(lf)) &&
        al_truthy(&(xa_air_s3_fixnum_p(head(tail(lf))))) &&
        (head(tail(lf)) >= 0)) {
        head(tail(lf))
    } else {
        None
    }
}

// local
fn xa_air_r6vl_scan_iv(iv: Vec<Val>, i: i64, n: i64, b: i64, vt: Val, fn_: Val, blks: Vec<Val>, nb: i64, idom: Val, len_m: Val, sub_m: Val, drop_m: Val) -> Val {
    if (i >= n) {
        vec![len_m, sub_m, drop_m]
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let d = xa_air_r4_one_dst(ins);
        if ((!d.is_none()) &&
            xa_air_inst_facts(ins).is_none() &&
            xa_air_inst_attrs(ins).is_none() &&
            (op == "l.load") &&
            (xa_list_len(as_) == 3) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
            ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "i64") &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(2, as_)) == 3)) {
            let v = xa_air_v_op_arg1(nth(1, as_));
            let fs = xa_air_v_val_facts(v, vt);
            let lk = (if al_truthy(&(xa_air_dp_packed_vec_kind_p(fs))) { xa_air_r6vl_len_k(fs) } else { None });
            let prev = (if al_truthy(&(xa_air_r6vl_fixed_vec_p(fs))) { len_m.get(v) } else { None });
            if ((!lk.is_none()) &&
                al_truthy(&(xa_air_r2u_facts_clean_p(fn_, blks, map_put(HashMap::new(), d, true))))) {
                xa_air_r6vl_scan_iv(iv, al_wrap((i + 1)), n, b, vt, fn_, blks, nb, idom, len_m, map_put(sub_m, d, vec![sym("imm-i"), lk]), map_put(drop_m, d, true))
            } else if ((!prev.is_none()) &&
                al_truthy(&(xa_air_r1_dom_p(head(prev), b, idom, nb))) &&
                al_truthy(&(xa_air_r2u_facts_clean_p(fn_, blks, map_put(HashMap::new(), d, true))))) {
                xa_air_r6vl_scan_iv(iv, al_wrap((i + 1)), n, b, vt, fn_, blks, nb, idom, len_m, map_put(sub_m, d, vec![sym("var"), tail(prev)]), map_put(drop_m, d, true))
            } else if (prev.is_none() && al_truthy(&(xa_air_r6vl_fixed_vec_p(fs)))) {
                xa_air_r6vl_scan_iv(iv, al_wrap((i + 1)), n, b, vt, fn_, blks, nb, idom, map_put(len_m, v, cons(b, d)), sub_m, drop_m)
            } else {
                xa_air_r6vl_scan_iv(iv, al_wrap((i + 1)), n, b, vt, fn_, blks, nb, idom, len_m, sub_m, drop_m)
            }
        } else {
            xa_air_r6vl_scan_iv(iv, al_wrap((i + 1)), n, b, vt, fn_, blks, nb, idom, len_m, sub_m, drop_m)
        }
    }
}

// local
fn xa_air_r6vl_scan_rpo(rpo: Val, blks: Vec<Val>, nb: i64, vt: Val, fn_: Val, idom: Val, len_m: Val, sub_m: Val, drop_m: Val) -> Val {
    if rpo.is_none() {
        cons(sub_m, drop_m)
    } else {
        let b = head(rpo);
        let iv = xa_air_blk_insts(al_vec_ref(blks, b));
        let r = xa_air_r6vl_scan_iv(iv, 0, iv.len(), b, vt, fn_, blks, nb, idom, len_m, sub_m, drop_m);
        xa_air_r6vl_scan_rpo(tail(rpo), blks, nb, vt, fn_, idom, nth(0, r), nth(1, r), nth(2, r))
    }
}

// local
fn xa_air_r6vl_sub_op(o: Val, sub_m: Val) -> Val {
    let tg = xa_air_v_op_tag(o);
    if (al_eq(tg, sym("var")) && sub_m.contains_key(xa_air_v_op_arg1(o))) {
        sub_m.get(xa_air_v_op_arg1(o))
    } else if al_eq(tg, sym("blk-ref")) {
        vec![sym("blk-ref"), xa_air_v_op_arg1(o), xa_air_r6vl_sub_ops(xa_air_v_op_arg2(o), sub_m, None)]
    } else if al_eq(tg, sym("sw-arm")) {
        let a2 = xa_air_v_op_arg2(o);
        vec![
            sym("sw-arm"),
            xa_air_v_op_arg1(o),
            if al_eq(xa_air_v_op_tag(a2), sym("blk-ref")) {
                vec![sym("blk-ref"), xa_air_v_op_arg1(a2), xa_air_r6vl_sub_ops(xa_air_v_op_arg2(a2), sub_m, None)]
            } else {
                a2
            }
        ]
    } else {
        o
    }
}

// local
fn xa_air_r6vl_sub_ops(ops: Val, sub_m: Val, acc: Val) -> Val {
    if ops.is_none() {
        reverse(acc)
    } else {
        xa_air_r6vl_sub_ops(tail(ops), sub_m, cons(xa_air_r6vl_sub_op(head(ops), sub_m), acc))
    }
}

// local
fn xa_air_r6vl_fold_ins(ins: Val) -> Val {
    let op = xa_air_inst_op(ins).to_string();
    let as_ = xa_air_inst_args(ins);
    let ds = xa_air_inst_dsts(ins);
    let d = xa_air_r4_one_dst(ins);
    if (d.is_none() ||
        (!xa_air_inst_facts(ins).is_none()) ||
        (!(xa_list_len(as_) == 2)) ||
        (!(al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-i")))) ||
        (!(al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")))) ||
        (!(al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(0, as_))))))) ||
        (!(al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))))))) {
        ins
    } else if ((op == "l.ult") &&
        (xa_air_v_op_arg1(nth(0, as_)) >= 0) &&
        (xa_air_v_op_arg1(nth(1, as_)) >= 0)) {
        let ok = (xa_air_v_op_arg1(nth(0, as_)) < xa_air_v_op_arg1(nth(1, as_)));
        xa_air_mk_inst(
            ds,
            "l.eq",
            vec![vec![sym("imm-i"), (if al_truthy(&(ok)) { 0 } else { 1 })], vec![sym("imm-i"), 0]],
            None,
            xa_air_inst_src(ins),
            xa_air_inst_attrs(ins)
        )
    } else if ((op == "l.uge") &&
        (xa_air_v_op_arg1(nth(0, as_)) >= 0) &&
        (xa_air_v_op_arg1(nth(1, as_)) >= 0)) {
        let ok = (xa_air_v_op_arg1(nth(0, as_)) >= xa_air_v_op_arg1(nth(1, as_)));
        xa_air_mk_inst(
            ds,
            "l.eq",
            vec![vec![sym("imm-i"), (if al_truthy(&(ok)) { 0 } else { 1 })], vec![sym("imm-i"), 0]],
            None,
            xa_air_inst_src(ins),
            xa_air_inst_attrs(ins)
        )
    } else {
        ins
    }
}

// local
fn xa_air_r6vl_rw_iv(iv: Vec<Val>, i: i64, n: i64, sub_m: Val, drop_m: Val, acc: Val) -> Val {
    if (i >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let ins = al_vec_ref(iv, i);
        let d = xa_air_r4_one_dst(ins);
        if ((!d.is_none()) && drop_m.contains_key(d)) {
            xa_air_r6vl_rw_iv(iv, al_wrap((i + 1)), n, sub_m, drop_m, acc)
        } else {
            let ni = xa_air_r6vl_fold_ins(xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                xa_air_inst_op(ins),
                xa_air_r6vl_sub_ops(xa_air_inst_args(ins), sub_m, None),
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            ));
            xa_air_r6vl_rw_iv(iv, al_wrap((i + 1)), n, sub_m, drop_m, cons(ni, acc))
        }
    }
}

// local
fn xa_air_r6vl_rw_blks(blks: Vec<Val>, b: i64, nb: i64, sub_m: Val, drop_m: Val, acc: Val) -> Val {
    if (b >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let blk = al_vec_ref(blks, b);
        let iv = xa_air_blk_insts(blk);
        let tm = xa_air_blk_term(blk);
        let niv = xa_air_r6vl_rw_iv(iv, 0, iv.len(), sub_m, drop_m, None);
        let ntm = if tm.is_none() {
            None
        } else {
            xa_air_mk_term(
                xa_air_term_op(tm),
                xa_air_r6vl_sub_ops(xa_air_term_args(tm), sub_m, None),
                xa_air_term_src(tm),
                xa_air_term_attrs(tm)
            )
        };
        xa_air_r6vl_rw_blks(blks, al_wrap((b + 1)), nb, sub_m, drop_m, cons(
            xa_air_mk_blk(b, xa_air_blk_name(blk), xa_air_blk_params(blk), niv, ntm, xa_air_blk_attrs(blk)),
            acc
        ))
    }
}

pub fn xa_air_opt_r6_vec_len_opt_fn_ex(fn_: Val, lp_m: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) {
        fn_
    } else {
        let blks = xa_air_fn_blocks(fn_);
        let nb = blks.len();
        if ((nb < 1) ||
            (!(al_truthy(&(xa_air_r5_has_lenload_p(blks, 0, nb))))) ||
            (!(al_truthy(&(xa_air_r4_no_reg_p(blks, 0, nb))))) ||
            (!(al_truthy(&(xa_air_r3lp_fn_hdr_safe_p(fn_, blks, nb, lp_m)))))) {
            fn_
        } else {
            let bi = xa_air_fn_blkidx(fn_);
            let vt = xa_air_fn_valtbl(fn_);
            let pri = xa_air_opt_blks_pri(blks, bi);
            let rpo = nth(1, pri);
            let idom = nth(2, pri);
            if (!(xa_list_len(rpo) == nb)) {
                fn_
            } else {
                let r = xa_air_r6vl_scan_rpo(rpo, blks, nb, vt, fn_, idom, HashMap::new(), HashMap::new(), HashMap::new());
                if (tail(r).len() == 0) {
                    fn_
                } else {
                    xa_air_r2j_loop(
                        xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn_, xa_air_r6vl_rw_blks(blks, 0, nb, head(r), tail(r), None))),
                        16
                    )
                }
            }
        }
    }
}

pub fn xa_air_opt_r6_vec_len_opt_fn(fn_: Val) -> Val {
    xa_air_opt_r6_vec_len_opt_fn_ex(fn_, HashMap::new())
}

// local
fn xa_air_r6us_scan_iv(iv: Vec<Val>, i: i64, n: i64, vt: Val, s32_m: Val, sh3_m: Val, sh6_m: Val, add6_m: Val, sub3_m: Val, sub3k_m: Val) -> Val {
    if (i >= n) {
        vec![s32_m, sh3_m, sh6_m, add6_m, sub3_m, sub3k_m]
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let d = xa_air_r4_one_dst(ins);
        if d.is_none() {
            xa_air_r6us_scan_iv(iv, al_wrap((i + 1)), n, vt, s32_m, sh3_m, sh6_m, add6_m, sub3_m, sub3k_m)
        } else if (((op == "l.sext") || (op == "l.zext")) &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
            ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "i64") &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            ((xa_air_v_op_type(nth(1, as_), vt)).to_string() == "i32")) {
            xa_air_r6us_scan_iv(iv, al_wrap((i + 1)), n, vt, map_put(s32_m, d, true), sh3_m, sh6_m, add6_m, sub3_m, sub3k_m)
        } else if ((op == "l.shl") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            s32_m.contains_key(xa_air_v_op_arg1(nth(0, as_))) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i"))) {
            let x = xa_air_v_op_arg1(nth(0, as_));
            let k = xa_air_v_op_arg1(nth(1, as_));
            if (k == 3) {
                xa_air_r6us_scan_iv(iv, al_wrap((i + 1)), n, vt, s32_m, map_put(sh3_m, d, x), sh6_m, add6_m, sub3_m, sub3k_m)
            } else if (k == 6) {
                xa_air_r6us_scan_iv(iv, al_wrap((i + 1)), n, vt, s32_m, sh3_m, map_put(sh6_m, d, x), add6_m, sub3_m, sub3k_m)
            } else {
                xa_air_r6us_scan_iv(iv, al_wrap((i + 1)), n, vt, s32_m, sh3_m, sh6_m, add6_m, sub3_m, sub3k_m)
            }
        } else if (((op == "l.add") || (op == "l.sub")) && (xa_list_len(as_) == 2)) {
            let a0 = nth(0, as_);
            let a1 = nth(1, as_);
            if ((op == "l.add") &&
                al_eq(xa_air_v_op_tag(a0), sym("var")) &&
                sh6_m.contains_key(xa_air_v_op_arg1(a0)) &&
                al_eq(xa_air_v_op_tag(a1), sym("imm-i")) &&
                al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a1)))) &&
                (xa_air_v_op_arg1(a1) >= -8388608) &&
                (xa_air_v_op_arg1(a1) <= 8388608) &&
                ((xa_air_v_op_arg1(a1) & 7) == 0)) {
                xa_air_r6us_scan_iv(iv, al_wrap((i + 1)), n, vt, s32_m, sh3_m, sh6_m, map_put(add6_m, d, cons(sh6_m.get(xa_air_v_op_arg1(a0)), al_div(xa_air_v_op_arg1(a1), 8))), sub3_m, sub3k_m)
            } else if ((op == "l.add") &&
                al_eq(xa_air_v_op_tag(a1), sym("var")) &&
                sh6_m.contains_key(xa_air_v_op_arg1(a1)) &&
                al_eq(xa_air_v_op_tag(a0), sym("imm-i")) &&
                al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a0)))) &&
                (xa_air_v_op_arg1(a0) >= -8388608) &&
                (xa_air_v_op_arg1(a0) <= 8388608) &&
                ((xa_air_v_op_arg1(a0) & 7) == 0)) {
                xa_air_r6us_scan_iv(iv, al_wrap((i + 1)), n, vt, s32_m, sh3_m, sh6_m, map_put(add6_m, d, cons(sh6_m.get(xa_air_v_op_arg1(a1)), al_div(xa_air_v_op_arg1(a0), 8))), sub3_m, sub3k_m)
            } else if (al_eq(xa_air_v_op_tag(a0), sym("var")) &&
                sh3_m.contains_key(xa_air_v_op_arg1(a0)) &&
                al_eq(xa_air_v_op_tag(a1), sym("var")) &&
                sh3_m.contains_key(xa_air_v_op_arg1(a1))) {
                xa_air_r6us_scan_iv(iv, al_wrap((i + 1)), n, vt, s32_m, sh3_m, sh6_m, add6_m, map_put(sub3_m, d, vec![op, sh3_m.get(xa_air_v_op_arg1(a0)), sh3_m.get(xa_air_v_op_arg1(a1))]), sub3k_m)
            } else if (al_eq(xa_air_v_op_tag(a0), sym("var")) &&
                sh3_m.contains_key(xa_air_v_op_arg1(a0)) &&
                al_eq(xa_air_v_op_tag(a1), sym("imm-i")) &&
                al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a1)))) &&
                (xa_air_v_op_arg1(a1) >= -8388608) &&
                (xa_air_v_op_arg1(a1) <= 8388608) &&
                ((xa_air_v_op_arg1(a1) & 7) == 0)) {
                let k = al_div(xa_air_v_op_arg1(a1), 8);
                xa_air_r6us_scan_iv(iv, al_wrap((i + 1)), n, vt, s32_m, sh3_m, sh6_m, add6_m, sub3_m, map_put(sub3k_m, d, cons(sh3_m.get(xa_air_v_op_arg1(a0)), (if (op == "l.sub") { k } else { al_wrap((0 - k)) }))))
            } else if ((op == "l.add") &&
                al_eq(xa_air_v_op_tag(a1), sym("var")) &&
                sh3_m.contains_key(xa_air_v_op_arg1(a1)) &&
                al_eq(xa_air_v_op_tag(a0), sym("imm-i")) &&
                al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a0)))) &&
                (xa_air_v_op_arg1(a0) >= -8388608) &&
                (xa_air_v_op_arg1(a0) <= 8388608) &&
                ((xa_air_v_op_arg1(a0) & 7) == 0)) {
                xa_air_r6us_scan_iv(iv, al_wrap((i + 1)), n, vt, s32_m, sh3_m, sh6_m, add6_m, sub3_m, map_put(sub3k_m, d, cons(sh3_m.get(xa_air_v_op_arg1(a1)), al_wrap((0 - al_div(xa_air_v_op_arg1(a0), 8))))))
            } else {
                xa_air_r6us_scan_iv(iv, al_wrap((i + 1)), n, vt, s32_m, sh3_m, sh6_m, add6_m, sub3_m, sub3k_m)
            }
        } else {
            xa_air_r6us_scan_iv(iv, al_wrap((i + 1)), n, vt, s32_m, sh3_m, sh6_m, add6_m, sub3_m, sub3k_m)
        }
    }
}

// local
fn xa_air_r6us_scan_rpo(rpo: Val, blks: Vec<Val>, vt: Val, s32_m: Val, sh3_m: Val, sh6_m: Val, add6_m: Val, sub3_m: Val, sub3k_m: Val) -> Val {
    if rpo.is_none() {
        vec![add6_m, sub3_m, sub3k_m]
    } else {
        let iv = xa_air_blk_insts(al_vec_ref(blks, head(rpo)));
        let r = xa_air_r6us_scan_iv(iv, 0, iv.len(), vt, s32_m, sh3_m, sh6_m, add6_m, sub3_m, sub3k_m);
        xa_air_r6us_scan_rpo(tail(rpo), blks, vt, nth(0, r), nth(1, r), nth(2, r), nth(3, r), nth(4, r), nth(5, r))
    }
}

// local
fn xa_air_r6us_rw_iv(iv: Vec<Val>, i: i64, n: i64, b: i64, nb: i64, idom: Val, db_m: Val, vt: Val, add6_m: Val, sub3_m: Val, sub3k_m: Val, tk: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        vec![(if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { iv }), tk, chg]
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let d = xa_air_r4_one_dst(ins);
        if (d.is_none() || (!xa_air_inst_facts(ins).is_none()) || (!(xa_list_len(as_) == 2))) {
            xa_air_r6us_rw_iv(iv, al_wrap((i + 1)), n, b, nb, idom, db_m, vt, add6_m, sub3_m, sub3k_m, tk, cons(ins, acc), chg)
        } else if ((op == "l.sar") &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == 3) &&
            add6_m.contains_key(xa_air_v_op_arg1(nth(0, as_))) &&
            al_truthy(&({
                let pr = add6_m.get(xa_air_v_op_arg1(nth(0, as_)));
                let xdb = db_m.get(head(pr));
                (if (!xdb.is_none()) { xa_air_r1_dom_p(xdb, b, idom, nb) } else { None })
            }))) {
            let pr = add6_m.get(xa_air_v_op_arg1(nth(0, as_)));
            let snm = xa_air_opt_loop_fresh_blk("_r6s3_", "", 0, vt, tk);
            let si = xa_air_mk_inst(
                vec![vec![snm, "i64"]],
                "l.shl",
                vec![vec![sym("var"), head(pr)], vec![sym("imm-i"), 3]],
                None,
                None,
                None
            );
            let ai = xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                "l.add",
                vec![vec![sym("var"), snm], vec![sym("imm-i"), tail(pr)]],
                None,
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            );
            xa_air_r6us_rw_iv(iv, al_wrap((i + 1)), n, b, nb, idom, db_m, vt, add6_m, sub3_m, sub3k_m, map_put(tk, snm, true), cons(ai, cons(si, acc)), true)
        } else if ((op == "l.sar") &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == 3) &&
            sub3_m.contains_key(xa_air_v_op_arg1(nth(0, as_))) &&
            al_truthy(&({
                let tr = sub3_m.get(xa_air_v_op_arg1(nth(0, as_)));
                let da = db_m.get(nth(1, tr));
                let db = db_m.get(nth(2, tr));
                if (!da.is_none()) {
                    if (!db.is_none()) {
                        if al_truthy(&(xa_air_r1_dom_p(da, b, idom, nb))) {
                            xa_air_r1_dom_p(db, b, idom, nb)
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
            let tr = sub3_m.get(xa_air_v_op_arg1(nth(0, as_)));
            let ni = xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                nth(0, tr),
                vec![vec![sym("var"), nth(1, tr)], vec![sym("var"), nth(2, tr)]],
                None,
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            );
            xa_air_r6us_rw_iv(iv, al_wrap((i + 1)), n, b, nb, idom, db_m, vt, add6_m, sub3_m, sub3k_m, tk, cons(ni, acc), true)
        } else if (((op == "l.eq") || (op == "l.ne")) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == 0) &&
            sub3k_m.contains_key(xa_air_v_op_arg1(nth(0, as_))) &&
            al_truthy(&({
                let pr = sub3k_m.get(xa_air_v_op_arg1(nth(0, as_)));
                let xdb = db_m.get(head(pr));
                (if (!xdb.is_none()) { xa_air_r1_dom_p(xdb, b, idom, nb) } else { None })
            }))) {
            let pr = sub3k_m.get(xa_air_v_op_arg1(nth(0, as_)));
            let ni = xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                op,
                vec![vec![sym("var"), head(pr)], vec![sym("imm-i"), tail(pr)]],
                None,
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            );
            xa_air_r6us_rw_iv(iv, al_wrap((i + 1)), n, b, nb, idom, db_m, vt, add6_m, sub3_m, sub3k_m, tk, cons(ni, acc), true)
        } else {
            xa_air_r6us_rw_iv(iv, al_wrap((i + 1)), n, b, nb, idom, db_m, vt, add6_m, sub3_m, sub3k_m, tk, cons(ins, acc), chg)
        }
    }
}

// local
fn xa_air_r6us_rw_blks(blks: Vec<Val>, b: i64, nb: i64, idom: Val, db_m: Val, vt: Val, add6_m: Val, sub3_m: Val, sub3k_m: Val, tk: Val, acc: Val, chg: Val) -> Val {
    if (b >= nb) {
        cons((if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { blks }), chg)
    } else {
        let blk = al_vec_ref(blks, b);
        let iv = xa_air_blk_insts(blk);
        let r = xa_air_r6us_rw_iv(iv, 0, iv.len(), b, nb, idom, db_m, vt, add6_m, sub3_m, sub3k_m, tk, None, None);
        let nb1 = if al_truthy(&(nth(2, r))) {
            xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                nth(0, r),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            )
        } else {
            blk
        };
        xa_air_r6us_rw_blks(blks, al_wrap((b + 1)), nb, idom, db_m, vt, add6_m, sub3_m, sub3k_m, nth(1, r), cons(nb1, acc), (if al_truthy(&(chg)) { chg } else { nth(2, r) }))
    }
}

pub fn xa_air_opt_r6_untag_shl_fn(fn_: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) {
        fn_
    } else {
        let blks = xa_air_fn_blocks(fn_);
        let nb = blks.len();
        if ((nb < 1) || (!(al_truthy(&(xa_air_r4_no_reg_p(blks, 0, nb)))))) {
            fn_
        } else {
            let bi = xa_air_fn_blkidx(fn_);
            let vt = xa_air_fn_valtbl(fn_);
            let pri = xa_air_opt_blks_pri(blks, bi);
            let rpo = nth(1, pri);
            let idom = nth(2, pri);
            if (!(xa_list_len(rpo) == nb)) {
                fn_
            } else {
                let db_m = xa_air_r5ca_def_blks(blks, 0, nb, HashMap::new());
                let sc = xa_air_r6us_scan_rpo(rpo, blks, vt, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new());
                let r = xa_air_r6us_rw_blks(blks, 0, nb, idom, db_m, vt, nth(0, sc), nth(1, sc), nth(2, sc), HashMap::new(), None, None);
                if (!al_truthy(&(tail(r)))) {
                    fn_
                } else {
                    xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn_, head(r)))
                }
            }
        }
    }
}

pub fn xa_air_opt_r5_post_fn(fn_: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) {
        fn_
    } else {
        let fn0 = xa_air_r5ai_inv_rounds(xa_air_opt_l_cfg_dce(fn_), 6);
        let blks = xa_air_fn_blocks(fn0);
        let nb = blks.len();
        let fl = xa_air_r5_scan_flags(blks, 0, nb, 0);
        let f0 = (if (!((fl & 2) == 0)) { xa_air_opt_r6_vec_len_opt_fn(fn0) } else { fn0 });
        let f1 = if ((!(al_eq(f0, fn0))) || (!((fl & 4) == 0))) {
            xa_air_opt_r5_untag_affine_fn(f0)
        } else {
            f0
        };
        let f1b = if al_eq(f1, f0) {
            f1
        } else {
            xa_air_opt_l_cfg_dce(xa_air_opt_r3_win_guard_fn(xa_air_opt_r4_i32_sar3_fn(xa_air_r2j_loop(f1, 16))))
        };
        let f1c = if ((!(al_eq(f1b, fn0))) || (!((fl & 8) == 0))) {
            xa_air_opt_r6_untag_shl_fn(f1b)
        } else {
            f1b
        };
        let f2 = if ((!(al_eq(f1c, fn0))) || (!((fl & 16) == 0))) {
            xa_air_opt_l_cfg_dce(xa_air_opt_r5_stride_bce_fn(f1c))
        } else {
            f1c
        };
        let f3 = if ((!(al_eq(f2, fn0))) || (!((fl & 1) == 0))) {
            xa_air_opt_r5_unbox_bits_lh_fn(f2)
        } else {
            f2
        };
        let f4 = xa_air_opt_r5_unbox_affine_iv_fn(f3);
        let f4b = if (al_eq(f4, f3) && al_eq(f3, f2)) {
            f4
        } else {
            {
                let u = xa_air_opt_r5_untag_affine_fn(f4);
                if al_eq(u, f4) {
                    f4
                } else {
                    xa_air_opt_l_cfg_dce(xa_air_opt_r3_win_guard_fn(xa_air_opt_r4_i32_sar3_fn(xa_air_r2j_loop(u, 16))))
                }
            }
        };
        let f5 = if ((!(al_eq(f4b, fn0))) || (!((fl & 32) == 0))) {
            xa_air_opt_r5_i32_range_fuse_fn(f4b)
        } else {
            f4b
        };
        let f6 = (if ((!(al_eq(f5, fn0))) || (!((fl & 64) == 0))) { xa_air_opt_r5_cast_addr_fn(f5) } else { f5 });
        let f7 = if ((!(al_eq(f6, fn0))) || (!((fl & 128) == 0))) {
            xa_air_opt_r5_sink_cold_use_fn(f6)
        } else {
            f6
        };
        let f8 = xa_air_opt_r7_fuse_bitmask_or_fn(f7);
        let f9 = xa_air_opt_r6_post_fn(f8);
        f9
    }
}

/// R6-4M: Post-inline module-wide fixed-typed-vector `(kind K)` & `(len-is N)` return-0 propagation!
/// Propagates `(kind i32-vec/i64-vec/f64-vec/f32-vec)` + `(len-is N)` across direct calls to proven
/// header-safe `ret0` module-local functions (`lp-m` from `xa-air-r3lp-collect`) AND across join-block phis
/// (fixing tailcall-inlined call dsts like `_tc_r44` and join phis like `mr_82` that lost `(kind i32-vec)` + `(len-is 128)`!),
/// then re-runs `vec-len-opt` + `stride-bce` on any updated function!
pub fn xa_air_r6m_kind_fact(fs: Val) -> Val {
    if fs.is_none() {
        None
    } else if (pairp(head(fs)) &&
        (head(head(fs)).to_string() == "kind") &&
        pairp(tail(head(fs))) &&
        al_truthy(&({
            let k = (nth(1, head(fs))).to_string();
            ((k == "i64-vec") || ((k == "i32-vec") || ((k == "f64-vec") || (k == "f32-vec"))))
        }))) {
        head(fs)
    } else {
        xa_air_r6m_kind_fact(tail(fs))
    }
}

// local
fn xa_air_r6m_init_ps(ps: Val, km: Val) -> Val {
    if ps.is_none() {
        km
    } else {
        let p = head(ps);
        let kf = xa_air_r6m_kind_fact(xa_air_v_param_facts(p));
        xa_air_r6m_init_ps(tail(ps), (if kf.is_none() { km } else { map_put(km, xa_air_v_param_name(p), kf) }))
    }
}

// local
fn xa_air_r6m_init_is(iv: Vec<Val>, i: i64, n: i64, km: Val) -> Val {
    if (i >= n) {
        km
    } else {
        let ins = al_vec_ref(iv, i);
        let ds = xa_air_inst_dsts(ins);
        let kf = xa_air_r6m_kind_fact(xa_air_inst_facts(ins));
        xa_air_r6m_init_is(iv, al_wrap((i + 1)), n, if (pairp(ds) && tail(ds).is_none() && (!kf.is_none())) {
            map_put(km, xa_air_v_param_name(head(ds)), kf)
        } else {
            km
        })
    }
}

// local
fn xa_air_r6m_init_blks(blks: Vec<Val>, b: i64, nb: i64, km: Val) -> Val {
    if (b >= nb) {
        km
    } else {
        let blk = al_vec_ref(blks, b);
        let k1 = xa_air_r6m_init_ps(xa_air_blk_params(blk), km);
        xa_air_r6m_init_blks(blks, al_wrap((b + 1)), nb, xa_air_r6m_init_is(xa_air_blk_insts(blk), 0, xa_air_blk_insts(blk).len(), k1))
    }
}

// local
fn xa_air_r6m_rw_ps(ps: Val, km: Val, acc: Val, chg: Val) -> Val {
    if ps.is_none() {
        cons(reverse(acc), chg)
    } else {
        let p = head(ps);
        let pn = xa_air_v_param_name(p);
        let kf = km.get(pn);
        if (kf.is_none() || (!xa_air_r6m_kind_fact(xa_air_v_param_facts(p)).is_none())) {
            xa_air_r6m_rw_ps(tail(ps), km, cons(p, acc), chg)
        } else {
            xa_air_r6m_rw_ps(tail(ps), km, cons(vec![pn, xa_air_v_param_type(p), cons(kf, xa_air_v_param_facts(p))], acc), true)
        }
    }
}

// local
fn xa_air_r6m_rw_is(iv: Vec<Val>, i: i64, n: i64, km: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        cons((if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { iv }), chg)
    } else {
        let ins = al_vec_ref(iv, i);
        let ds = xa_air_inst_dsts(ins);
        let dnm = if (pairp(ds) && tail(ds).is_none() && xa_air_r6m_kind_fact(xa_air_inst_facts(ins)).is_none()) {
            xa_air_v_param_name(head(ds))
        } else {
            None
        };
        let kf = (if dnm.is_none() { None } else { km.get(dnm) });
        if kf.is_none() {
            xa_air_r6m_rw_is(iv, al_wrap((i + 1)), n, km, cons(ins, acc), chg)
        } else {
            xa_air_r6m_rw_is(iv, al_wrap((i + 1)), n, km, cons(
                xa_air_mk_inst(
                    ds,
                    xa_air_inst_op(ins),
                    xa_air_inst_args(ins),
                    cons(kf, xa_air_inst_facts(ins)),
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins)
                ),
                acc
            ), true)
        }
    }
}

// local
fn xa_air_r6m_rw_blks(blks: Vec<Val>, b: i64, nb: i64, km: Val, acc: Val, chg: Val) -> Val {
    if (b >= nb) {
        cons((if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { blks }), chg)
    } else {
        let blk = al_vec_ref(blks, b);
        let rp = if (b == 0) {
            cons(xa_air_blk_params(blk), None)
        } else {
            xa_air_r6m_rw_ps(xa_air_blk_params(blk), km, None, None)
        };
        let ri = xa_air_r6m_rw_is(xa_air_blk_insts(blk), 0, xa_air_blk_insts(blk).len(), km, None, None);
        let c1 = al_or(tail(rp), || tail(ri));
        let nbk = if al_truthy(&(c1)) {
            xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                (if al_truthy(&(tail(rp))) { head(rp) } else { xa_air_blk_params(blk) }),
                head(ri),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            )
        } else {
            blk
        };
        xa_air_r6m_rw_blks(blks, al_wrap((b + 1)), nb, km, cons(nbk, acc), (if al_truthy(&(chg)) { chg } else { c1 }))
    }
}

// local
fn xa_air_r6m_sync_fn(fn_: Val, nblks: Vec<Val>) -> Val {
    let ps0 = xa_air_blk_params(nblks[0]);
    let fn1 = xa_air_mk_fn(
        xa_air_fn_name(fn_),
        ps0,
        xa_air_fn_rets(fn_),
        xa_air_fn_effects(fn_),
        xa_air_fn_caps(fn_),
        nblks,
        xa_air_fn_valtbl(fn_),
        xa_air_fn_valord(fn_),
        xa_air_fn_blkidx(fn_),
        xa_air_fn_attrs(fn_)
    );
    xa_air_opt_rebuild_fn(fn1, nblks)
}

// local
fn xa_air_r6m_prop_kind_fn(fn_: Val, lp_m: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) {
        fn_
    } else {
        let blks = xa_air_fn_blocks(fn_);
        let nb = blks.len();
        let k0 = xa_air_r6m_init_blks(blks, 0, nb, HashMap::new());
        if (k0.len() == 0) {
            fn_
        } else {
            let pm = xa_air_r3lp_scan_blks(blks, 0, nb, xa_air_fn_blkidx(fn_), HashMap::new());
            let k1 = xa_air_r3lp_fix(blks, nb, lp_m, pm, map_keys(pm), k0, 8);
            let r = xa_air_r6m_rw_blks(blks, 0, nb, k1, None, None);
            if al_truthy(&(tail(r))) {
                xa_air_r6m_sync_fn(fn_, head(r))
            } else {
                fn_
            }
        }
    }
}

// local
fn xa_air_r6m_prop_len_fn(fn_: Val, lp_m: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) {
        fn_
    } else {
        let fn0 = xa_air_opt_l_cfg_dce(fn_);
        let blks = xa_air_fn_blocks(fn0);
        let nb = blks.len();
        let l0 = xa_air_r3lp_init_blks(blks, 0, nb, HashMap::new());
        if (l0.len() == 0) {
            fn_
        } else {
            let pm = xa_air_r3lp_scan_blks(blks, 0, nb, xa_air_fn_blkidx(fn0), HashMap::new());
            let l1 = xa_air_r3lp_fix(blks, nb, lp_m, pm, map_keys(pm), l0, 8);
            if (!(al_truthy(&(xa_air_r3lp_fn_hdr_safe_p_ex(fn0, blks, nb, lp_m, l1))))) {
                fn_
            } else {
                let r = xa_air_r3lp_rw_blks(blks, 0, nb, l1, None, None);
                if al_truthy(&(tail(r))) {
                    let sf = xa_air_r6m_sync_fn(fn0, head(r));
                    if al_truthy(&(xa_air_ptw_cold_wrap_p(sf))) {
                        sf
                    } else {
                        xa_air_opt_l_cfg_dce(xa_air_opt_l_fn_post_ro(xa_air_r2j_loop(xa_air_opt_l_fn_core(sf), 16), None))
                    }
                } else {
                    fn_
                }
            }
        }
    }
}

// local
fn xa_air_r6m_map_one(f0: Val, lp_m: Val) -> Val {
    let f1 = xa_air_r6m_prop_kind_fn(f0, lp_m);
    let f2 = xa_air_r6m_prop_len_fn(f1, lp_m);
    if ((al_eq(f1, f0) && al_eq(f2, f1)) || al_truthy(&(xa_air_ptw_cold_wrap_p(f2)))) {
        cons(f2, (!(al_eq(f2, f0))))
    } else {
        let f3 = xa_air_r2j_loop(
            xa_air_opt_r5_cast_addr_fn(xa_air_opt_r5_stride_bce_fn(xa_air_opt_r6_vec_len_opt_fn_ex(xa_air_opt_r3_win_guard_fn(f2), lp_m))),
            16
        );
        cons(f3, (!(al_eq(f3, f0))))
    }
}

// local
fn xa_air_r6m_par_task(t0: Val) -> Val {
    xa_air_r6m_map_one(head(t0), tail(t0))
}

// local
fn xa_air_r6m_par_mk(fns: Val, lp_m: Val, acc: Val) -> Val {
    if fns.is_none() {
        xa_air_list_to_vec(reverse(acc))
    } else {
        xa_air_r6m_par_mk(tail(fns), lp_m, cons(cons(head(fns), lp_m), acc))
    }
}

// local
fn xa_air_r6m_par_unp(v: Vec<Val>, i: i64, n: i64, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        cons(reverse(acc), chg)
    } else {
        let p = al_vec_ref(v, i);
        xa_air_r6m_par_unp(v, al_wrap((i + 1)), n, cons(head(p), acc), (if al_truthy(&(chg)) { chg } else { tail(p) }))
    }
}

// local
fn xa_air_r6m_map_fns(fns: Val, lp_m: Val, acc: Val, chg: Val) -> Val {
    if (acc.is_none() && (xa_list_len(fns) >= 8)) {
        let rv = pmap_vec(xa_air_r6m_par_task, xa_air_r6m_par_mk(fns, lp_m, None));
        xa_air_r6m_par_unp(rv, 0, rv.len(), None, None)
    } else if fns.is_none() {
        cons(reverse(acc), chg)
    } else {
        let r = xa_air_r6m_map_one(head(fns), lp_m);
        xa_air_r6m_map_fns(tail(fns), lp_m, cons(head(r), acc), (if al_truthy(&(chg)) { chg } else { tail(r) }))
    }
}

/// Extract `(cons base-var c0)` from `a0 = (var v)` where `v = (l.add base-var (i c0))` (`c0 > 0`) or `(cons v 0)`!
// local
fn xa_air_r6_r3lp_add_base_c(v: Val, def_m: Val) -> Val {
    let di = def_m.get(v);
    if (di.is_none() ||
        (!(xa_air_inst_op(di).to_string() == "l.add")) ||
        (!(xa_list_len(xa_air_inst_args(di)) == 2))) {
        cons(v, 0)
    } else {
        let p0 = nth(0, xa_air_inst_args(di));
        let p1 = nth(1, xa_air_inst_args(di));
        if (al_eq(xa_air_v_op_tag(p0), sym("var")) &&
            al_eq(xa_air_v_op_tag(p1), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(p1)))) &&
            (xa_air_v_op_arg1(p1) > 0) &&
            (xa_air_v_op_arg1(p1) <= 1048576)) {
            cons(xa_air_v_op_arg1(p0), xa_air_v_op_arg1(p1))
        } else if (al_eq(xa_air_v_op_tag(p1), sym("var")) &&
            al_eq(xa_air_v_op_tag(p0), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(p0)))) &&
            (xa_air_v_op_arg1(p0) > 0) &&
            (xa_air_v_op_arg1(p0) <= 1048576)) {
            cons(xa_air_v_op_arg1(p1), xa_air_v_op_arg1(p0))
        } else {
            cons(v, 0)
        }
    }
}

/// Record downward mod-8 bucket max `d:<len>:<vn>:<c1/8> -> c1` when `v = (l.add vn c1)` (`c1 >= 0`) and `vn` is
/// provably a multiple of 8 (`l.shl _ k` with `k >= 3` or `l.val.bits (fix)`): since `vn % 8 == 0`, `(u64)(vn + c1) < len`
/// proves `0 <= vn + c <= vn + c1 < len` for EVERY `0 <= c <= c1` with `floor(c/8) == floor(c1/8)`!
pub fn xa_air_r6_r3lp_add_mod8_hi(base: Val, v: Val, def_m: Val, vt: Val, nn_m: Val) -> Val {
    let bc = xa_air_r6_r3lp_add_base_c(v, def_m);
    let vn = head(bc);
    let c1 = tail(bc);
    if (c1 <= 0) {
        nn_m
    } else {
        let si = def_m.get(vn);
        let m8 = if (!si.is_none()) {
            al_or(
                if (xa_air_inst_op(si).to_string() == "l.shl") {
                    if (xa_list_len(xa_air_inst_args(si)) == 2) {
                        if al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(si))), sym("imm-i")) {
                            if al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, xa_air_inst_args(si)))))) {
                                (
                                    (xa_air_v_op_arg1(nth(1, xa_air_inst_args(si))) >= 3) &&
                                    (xa_air_v_op_arg1(nth(1, xa_air_inst_args(si))) <= 6)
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
                },
                || if (xa_air_inst_op(si).to_string() == "l.val.bits") {
                    if (xa_list_len(xa_air_inst_args(si)) == 1) {
                        if al_eq(xa_air_v_op_tag(head(xa_air_inst_args(si))), sym("var")) {
                            xa_air_r5sb_has_fix_p(xa_air_v_val_facts(xa_air_v_op_arg1(head(xa_air_inst_args(si))), vt))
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
        } else {
            None
        };
        if (!al_truthy(&(m8))) {
            nn_m
        } else {
            let dk = xa_air_r3lp_pair_key(
                base,
                concat("d:", vn.len().to_string(), ":", vn, ":", (al_div(c1, 8)).to_string())
            );
            let od = nn_m.get(dk);
            if (od.is_none() || (c1 > od)) {
                map_put(nn_m, dk, c1)
            } else {
                nn_m
            }
        }
    }
}

/// Relocated verbatim from `src/xa_air_opt_r3.aln` to keep `r3.aln` <= 3,000 LOC.
pub fn xa_air_r3lp_pvk_of(vt: Val, l1: Val) -> Val {
    cons(
        sym("pvk"),
        al_map_fold((|acc, base, ent| {
            let fs = nth(2, ent);
            if (al_truthy(&(xa_air_dp_packed_vec_kind_p(fs))) &&
                (!((xa_air_r6_r3lp_len_k_ex(base, fs, l1)).is_none()))) {
                cons(base, acc)
            } else {
                acc
            }
        }), None, vt)
    )
}

// local
fn xa_air_r3lp_nn_const_ult(a0: Val, kv: i64, def_m: Val, vt: Val, nn_m: Val, l1: Val) -> Val {
    let pv = nn_m.get("x00pvk");
    let ks = (if pairp(pv) { tail(pv) } else { tail(xa_air_r3lp_pvk_of(vt, l1)) });
    if ks.is_none() {
        nn_m
    } else {
        xa_air_r6_r3lp_add_const_ult(ks, a0, if al_eq(xa_air_v_op_tag(a0), sym("var")) {
            xa_air_r6_r3lp_add_key(xa_air_v_op_arg1(a0), def_m)
        } else {
            None
        }, kv, xa_air_r6_r3lp_ult_min_len(a0, def_m, vt), def_m, vt, nn_m, l1)
    }
}

pub fn xa_air_r3lp_nn_edge(p: i64, k: i64, blks: Vec<Val>, pc: Val, def_m: Val, vt: Val, nn_m: Val, l1: Val) -> Val {
    let pblk = al_vec_ref(blks, p);
    let tm = xa_air_blk_term(pblk);
    let knm = (xa_air_blk_name(al_vec_ref(blks, k))).to_string();
    if (tm.is_none() || (!(xa_air_term_op(tm).to_string() == "br")) || (!(pc.get(k) == 1))) {
        nn_m
    } else {
        let tas = xa_air_term_args(tm);
        let is_t = (
            (xa_list_len(tas) >= 3) &&
            (
                al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) &&
                (
                    ((xa_air_v_op_arg1(nth(1, tas))).to_string() == knm) &&
                    (
                        (!(al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")))) ||
                        (!((xa_air_v_op_arg1(nth(2, tas))).to_string() == knm))
                    )
                )
            )
        );
        let pr = (if al_truthy(&(is_t)) { xa_air_r3lp_br_ult_pair(nth(0, tas), def_m, vt) } else { None });
        if (!pr.is_none()) {
            let base = head(pr);
            let nn1 = map_put(nn_m, xa_air_r3lp_pair_key(base, tail(pr)), true);
            let ci = def_m.get(xa_air_v_op_arg1(nth(0, tas)));
            let a0 = (if (!ci.is_none()) { nth(0, xa_air_inst_args(ci)) } else { None });
            let ak = if ((!a0.is_none()) && al_eq(xa_air_v_op_tag(a0), sym("var"))) {
                xa_air_r6_r3lp_add_key(xa_air_v_op_arg1(a0), def_m)
            } else {
                None
            };
            let nn2 = (if ak.is_none() { nn1 } else { map_put(nn1, xa_air_r3lp_pair_key(base, ak), true) });
            let nn2b = if ((!a0.is_none()) && al_eq(xa_air_v_op_tag(a0), sym("var"))) {
                xa_air_r6_r3lp_add_mod8_hi(base, xa_air_v_op_arg1(a0), def_m, vt, nn2)
            } else {
                nn2
            };
            let ml = (if a0.is_none() { 0 } else { xa_air_r6_r3lp_ult_min_len(a0, def_m, vt) });
            let oml = nn2b.get(concat("ml:", base));
            if ((ml > 0) && (oml.is_none() || (ml > oml))) {
                map_put(nn2b, concat("ml:", base), ml)
            } else {
                nn2b
            }
        } else if (al_truthy(&(is_t)) && al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var"))) {
            let ci = def_m.get(xa_air_v_op_arg1(nth(0, tas)));
            let cas = if ((!ci.is_none()) && (xa_air_inst_op(ci).to_string() == "l.ult")) {
                xa_air_inst_args(ci)
            } else {
                None
            };
            if ((xa_list_len(cas) == 2) &&
                al_eq(xa_air_v_op_tag(nth(1, cas)), sym("imm-i")) &&
                al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, cas))))) &&
                (xa_air_v_op_arg1(nth(1, cas)) > 0)) {
                xa_air_r3lp_nn_const_ult(nth(0, cas), xa_air_v_op_arg1(nth(1, cas)), def_m, vt, nn_m, l1)
            } else if (xa_list_len(cas) == 2) {
                xa_air_r6_r3lp_add_wg_ult(nth(0, cas), nth(1, cas), def_m, vt, nn_m)
            } else {
                nn_m
            }
        } else {
            nn_m
        }
    }
}

// local
fn xa_air_r3lp_nn_param_base(preds: Val, blks: Vec<Val>, knm: Val, pi: i64, idom: Val, pc: Val, def_m: Val, vt: Val, nn_m: Val, cand_b: Val) -> Val {
    if preds.is_none() {
        cand_b
    } else {
        let b = head(preds);
        let tm = xa_air_blk_term(al_vec_ref(blks, b));
        if tm.is_none() {
            xa_air_r3lp_nn_param_base(tail(preds), blks, knm, pi, idom, pc, def_m, vt, nn_m, cand_b)
        } else {
            let top = xa_air_term_op(tm).to_string();
            let tas = xa_air_term_args(tm);
            let bpr = if ((top == "br") && (xa_list_len(tas) >= 3)) {
                xa_air_r3lp_br_ult_pair(nth(0, tas), def_m, vt)
            } else {
                None
            };
            let ppr = xa_air_r6_r3lp_sole_pred_ult(b, blks, idom, pc, def_m, vt);
            let nb1 = xa_air_r3lp_nn_targs(tas, knm, pi, bpr, ppr, true, vt, nn_m, cand_b);
            if al_eq(nb1, sym("bad")) {
                sym("bad")
            } else {
                xa_air_r3lp_nn_param_base(tail(preds), blks, knm, pi, idom, pc, def_m, vt, nn_m, nb1)
            }
        }
    }
}

// local
fn xa_air_r3lp_nn_targs(tas: Val, knm: Val, pi: i64, bpr: Val, ppr: Val, first_br_p: Val, vt: Val, nn_m: Val, cand_b: Val) -> Val {
    if tas.is_none() {
        cand_b
    } else {
        let o = head(tas);
        let tg = xa_air_v_op_tag(o);
        if (al_eq(tg, sym("blk-ref")) && (xa_air_v_op_arg1(o).to_string() == knm)) {
            let as_ = nth(2, o);
            let a = (if (pi < xa_list_len(as_)) { nth(pi, as_) } else { None });
            let eb = (if a.is_none() { sym("bad") } else { (if (al_truthy(&(first_br_p)) &&
                (!bpr.is_none()) &&
                al_eq(xa_air_v_op_tag(a), sym("var")) &&
                (concat("v:", xa_air_v_op_arg1(a)) == tail(bpr))) { head(bpr) } else { (if ((!ppr.is_none()) &&
                al_eq(xa_air_v_op_tag(a), sym("var")) &&
                (concat("v:", xa_air_v_op_arg1(a)) == tail(ppr))) { head(ppr) } else { (if ((!cand_b.is_none()) && al_truthy(&(xa_air_r3lp_idx_safe_p(cand_b, a, vt, nn_m)))) { cand_b } else { sym("bad") }) }) }) });
            if al_eq(eb, sym("bad")) {
                sym("bad")
            } else if ((!cand_b.is_none()) && (!(cand_b == eb))) {
                sym("bad")
            } else {
                xa_air_r3lp_nn_targs(tail(tas), knm, pi, bpr, ppr, None, vt, nn_m, eb)
            }
        } else if al_eq(tg, sym("sw-arm")) {
            xa_air_r3lp_nn_targs(cons(nth(2, o), tail(tas)), knm, pi, None, ppr, None, vt, nn_m, cand_b)
        } else {
            xa_air_r3lp_nn_targs(tail(tas), knm, pi, bpr, ppr, (if al_eq(tg, sym("blk-ref")) { None } else { first_br_p }), vt, nn_m, cand_b)
        }
    }
}

pub fn xa_air_r3lp_nn_add_ps(ps: Val, pi: i64, blks: Vec<Val>, preds: Val, knm: Val, idom: Val, pc: Val, def_m: Val, vt: Val, nn_m: Val, l1: Val) -> Val {
    if (ps.is_none() || preds.is_none()) {
        nn_m
    } else {
        let p = head(ps);
        let pn = xa_air_v_param_name(p);
        let is_i64 = (xa_air_v_param_type(p).to_string() == "i64");
        let base = if al_truthy(&(is_i64)) {
            xa_air_r3lp_nn_param_base(preds, blks, knm, pi, idom, pc, def_m, vt, nn_m, None)
        } else {
            sym("bad")
        };
        let nn1 = (if (stringp(base) && (base.len() > 0)) { map_put(nn_m, xa_air_r3lp_pair_key(base, concat("v:", pn)), true) } else { (if al_truthy(&(is_i64)) { xa_air_r6_r3lp_add_const_param(pn, pi, preds, blks, knm, idom, pc, def_m, vt, nn_m, l1) } else { nn_m }) });
        xa_air_r3lp_nn_add_ps(tail(ps), al_wrap((pi + 1)), blks, preds, knm, idom, pc, def_m, vt, nn1, l1)
    }
}

// local
fn xa_air_r6_r3lp_len_k_ex(base: Val, fs: Val, l1: Val) -> Val {
    let k0 = xa_air_r6vl_len_k(fs);
    if (!k0.is_none()) {
        k0
    } else if l1.is_none() {
        None
    } else {
        let lf = l1.get(base);
        if (pairp(lf) &&
            pairp(tail(lf)) &&
            al_truthy(&(xa_air_s3_fixnum_p(head(tail(lf))))) &&
            (head(tail(lf)) >= 0)) {
            head(tail(lf))
        } else {
            None
        }
    }
}

pub fn xa_air_r6_r3lp_l1_in_base_p(base: Val, k: i64, l1: Val) -> Val {
    if (l1.is_none() || (k < 0)) {
        None
    } else {
        let lf = l1.get(base);
        if pairp(lf) {
            if pairp(tail(lf)) {
                (if al_truthy(&(xa_air_s3_fixnum_p(head(tail(lf))))) { (k < head(tail(lf))) } else { None })
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Collect `i64` vars provably multiples of 8 (`vn % 8 == 0`):
///  (1) `(l.shl _ k)` (`3 <= k <= 6`), `(l.val.bits (fix))`, `(l.add/sub a b)` of two mult-of-8 ops,
///  (2) block params whose EVERY incoming edge passes a var already in `m8` (or a mult-of-8 `imm-i` or self)!
// local
fn xa_air_r6_r3lp_m8_op_p(o: Val, m8: Val) -> Val {
    let tg = xa_air_v_op_tag(o);
    if al_eq(tg, sym("var")) {
        m8.contains_key(xa_air_v_op_arg1(o))
    } else if al_eq(tg, sym("imm-i")) {
        if al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(o)))) {
            ((xa_air_v_op_arg1(o) & 7) == 0)
        } else {
            None
        }
    } else {
        None
    }
}

// local
fn xa_air_r6_r3lp_m8_iv(iv: Vec<Val>, i: i64, n: i64, vt: Val, m8: Val, chg: Val) -> Val {
    if (i >= n) {
        cons(m8, chg)
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let d = xa_air_r4_one_dst(ins);
        if (d.is_none() || m8.contains_key(d)) {
            xa_air_r6_r3lp_m8_iv(iv, al_wrap((i + 1)), n, vt, m8, chg)
        } else {
            let ok = al_or(
                if (op == "l.shl") {
                    if (xa_list_len(as_) == 2) {
                        if al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) {
                            if al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_))))) {
                                ((xa_air_v_op_arg1(nth(1, as_)) >= 3) && (xa_air_v_op_arg1(nth(1, as_)) <= 6))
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
                || al_or(
                    if (op == "l.val.bits") {
                        if (xa_list_len(as_) == 1) {
                            if al_eq(xa_air_v_op_tag(head(as_)), sym("var")) {
                                xa_air_r5sb_has_fix_p(xa_air_v_val_facts(xa_air_v_op_arg1(head(as_)), vt))
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    },
                    || if ((op == "l.add") || (op == "l.sub")) {
                        if (xa_list_len(as_) == 2) {
                            if al_truthy(&(xa_air_r6_r3lp_m8_op_p(nth(0, as_), m8))) {
                                xa_air_r6_r3lp_m8_op_p(nth(1, as_), m8)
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
            );
            xa_air_r6_r3lp_m8_iv(iv, al_wrap((i + 1)), n, vt, (if al_truthy(&(ok)) { map_put(m8, d, true) } else { m8 }), (if al_truthy(&(chg)) { chg } else { ok }))
        }
    }
}

// local
fn xa_air_r6_r3lp_m8_blks(blks: Vec<Val>, b: i64, nb: i64, vt: Val, m8: Val, chg: Val) -> Val {
    if (b >= nb) {
        cons(m8, chg)
    } else {
        let iv = xa_air_blk_insts(al_vec_ref(blks, b));
        let r = xa_air_r6_r3lp_m8_iv(iv, 0, iv.len(), vt, m8, chg);
        xa_air_r6_r3lp_m8_blks(blks, al_wrap((b + 1)), nb, vt, head(r), tail(r))
    }
}

// local
fn xa_air_r6_r3lp_m8_args_ok(argss: Val, pi: i64, pn: Val, m8: Val, seen: Val) -> Val {
    if argss.is_none() {
        seen
    } else {
        let as_ = head(argss);
        let a = (if (pi < xa_list_len(as_)) { nth(pi, as_) } else { None });
        if a.is_none() {
            None
        } else if (al_eq(xa_air_v_op_tag(a), sym("var")) && (xa_air_v_op_arg1(a) == pn)) {
            xa_air_r6_r3lp_m8_args_ok(tail(argss), pi, pn, m8, seen)
        } else if al_truthy(&(xa_air_r6_r3lp_m8_op_p(a, m8))) {
            xa_air_r6_r3lp_m8_args_ok(tail(argss), pi, pn, m8, true)
        } else {
            None
        }
    }
}

// local
fn xa_air_r6_r3lp_m8_ps(ps: Val, pi: i64, argss: Val, m8: Val, chg: Val) -> Val {
    if (ps.is_none() || argss.is_none()) {
        cons(m8, chg)
    } else {
        let p = head(ps);
        let pn = xa_air_v_param_name(p);
        if (m8.contains_key(pn) || (!(xa_air_v_param_type(p).to_string() == "i64"))) {
            xa_air_r6_r3lp_m8_ps(tail(ps), al_wrap((pi + 1)), argss, m8, chg)
        } else {
            let ok = xa_air_r6_r3lp_m8_args_ok(argss, pi, pn, m8, None);
            xa_air_r6_r3lp_m8_ps(tail(ps), al_wrap((pi + 1)), argss, (if al_truthy(&(ok)) { map_put(m8, pn, true) } else { m8 }), (if al_truthy(&(chg)) { chg } else { ok }))
        }
    }
}

// local
fn xa_air_r6_r3lp_m8_pblks(blks: Vec<Val>, b: i64, nb: i64, it: Val, inc_m: Val, m8: Val, chg: Val) -> Val {
    if (b >= nb) {
        cons(m8, chg)
    } else {
        let blk = al_vec_ref(blks, b);
        let knm = xa_air_blk_name(blk).to_string();
        if (al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))) || it.contains_key(knm)) {
            xa_air_r6_r3lp_m8_pblks(blks, al_wrap((b + 1)), nb, it, inc_m, m8, chg)
        } else {
            let r = xa_air_r6_r3lp_m8_ps(xa_air_blk_params(blk), 0, inc_m.get(knm), m8, chg);
            xa_air_r6_r3lp_m8_pblks(blks, al_wrap((b + 1)), nb, it, inc_m, head(r), tail(r))
        }
    }
}

// local
fn xa_air_r6_r3lp_m8_fix(blks: Vec<Val>, nb: i64, it: Val, inc_m: Val, vt: Val, m8: Val, rem: i64) -> Val {
    if (rem <= 0) {
        m8
    } else {
        let r1 = xa_air_r6_r3lp_m8_blks(blks, 0, nb, vt, m8, None);
        let r2 = xa_air_r6_r3lp_m8_pblks(blks, 1, nb, it, inc_m, head(r1), tail(r1));
        if al_truthy(&(tail(r2))) {
            xa_air_r6_r3lp_m8_fix(blks, nb, it, inc_m, vt, head(r2), al_wrap((rem - 1)))
        } else {
            head(r2)
        }
    }
}

pub fn xa_air_r6_r3lp_collect_m8(blks: Vec<Val>, nb: i64, def_m: Val, vt: Val) -> Val {
    xa_air_r6_r3lp_m8_fix(blks, nb, xa_air_dbp_inst_tgts_blks(blks, 0, nb, HashMap::new()), xa_air_r5_collect_inc_args(blks, 0, nb, HashMap::new()), vt, HashMap::new(), 4)
}

/// Relocated from `xa_air_opt_r3.aln`: verify offset-folded `(l.storex ... base idx esz (11 + c*esz))` (`c > 0`)
/// is strictly in-bounds of `base` via exact `a:`, downward mod-8 `d:`, window-guard `w:`, or `(len-is L)` `b:`
/// (including exact upward mod-8 bucket `vn % 8 == 0 && floor((kv-1-c0)/8) <= floor((L-1-c)/8)`!).
pub fn xa_air_r6_r3lp_storex_off_ok(base: Val, idx_op: Val, c: i64, fs: Val, nn_m: Val, l1: Val, m8: Val) -> Val {
    if al_eq(xa_air_v_op_tag(idx_op), sym("var")) {
        {
            let vn = xa_air_v_op_arg1(idx_op);
            if nn_m.contains_key(xa_air_r3lp_pair_key(base, concat("a:", vn.len().to_string(), ":", vn, ":", c.to_string()))) {
                true
            } else {
                al_or(
                    {
                        let dc = nn_m.get(xa_air_r3lp_pair_key(
                            base,
                            concat("d:", vn.len().to_string(), ":", vn, ":", (al_div(c, 8)).to_string())
                        ));
                        ((!dc.is_none()) && (c <= dc))
                    },
                    || al_or(
                        {
                            let wk = nn_m.get(xa_air_r3lp_pair_key(base, concat("w:", vn.len().to_string(), ":", vn)));
                            (
                                pairp(wk) &&
                                (
                                    (head(wk) >= 0) &&
                                    ((tail(wk) >= 0) && ((c >= head(wk)) && (al_wrap((c - head(wk))) <= tail(wk))))
                                )
                            )
                        },
                        || {
                            let bk = nn_m.get(xa_air_r3lp_pair_key(base, concat("b:", vn.len().to_string(), ":", vn)));
                            let lk = xa_air_r6_r3lp_len_k_ex(base, fs, l1);
                            (
                                pairp(bk) &&
                                (
                                    (!lk.is_none()) &&
                                    (
                                        (head(bk) >= 0) &&
                                        (
                                            (tail(bk) > 0) &&
                                            (
                                                (head(bk) < tail(bk)) &&
                                                (
                                                    (c < lk) &&
                                                    (
                                                        ((c >= head(bk)) && ((tail(bk) <= lk) && (al_wrap((c - head(bk))) <= al_wrap((lk - tail(bk)))))) ||
                                                        (
                                                            (
                                                                (!m8.is_none()) &&
                                                                (
                                                                    m8.contains_key(vn) &&
                                                                    (
                                                                        (tail(bk) <= lk) &&
                                                                        (
                                                                            (c >= head(bk)) &&
                                                                            (al_div(al_wrap((al_wrap((tail(bk) - 1)) - head(bk))), 8) <= al_div(al_wrap((al_wrap((lk - 1)) - c)), 8))
                                                                        )
                                                                    )
                                                                )
                                                            ) ||
                                                            (
                                                                (!m8.is_none()) &&
                                                                (
                                                                    m8.contains_key(vn) &&
                                                                    ((tail(bk) <= lk) && ((c <= head(bk)) && (al_div(c, 8) == al_div(head(bk), 8))))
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
                    )
                )
            }
        }
    } else {
        None
    }
}

/// Extract dominating `(base . "v:x")` from `b`'s sole predecessor `p = idom[b]` when `pc[b] == 1` and `p` ends in
/// `(br (l.ult x len(base)) b other)` (`other != b`), proving `0 <= x < len(base)` on every exit of `b`!
pub fn xa_air_r6_r3lp_sole_pred_ult(b: i64, blks: Vec<Val>, idom: Val, pc: Val, def_m: Val, vt: Val) -> Val {
    if ((b <= 0) || (!(pc.get(b) == 1))) {
        None
    } else {
        let p = (if vecp(idom) { al_vec_ref(idom, b) } else { idom.get(b) });
        if (p.is_none() || (p < 0) || (p == b)) {
            None
        } else {
            let ptm = xa_air_blk_term(al_vec_ref(blks, p));
            let bnm = (xa_air_blk_name(al_vec_ref(blks, b))).to_string();
            if (ptm.is_none() || (!(xa_air_term_op(ptm).to_string() == "br"))) {
                None
            } else {
                let tas = xa_air_term_args(ptm);
                if ((xa_list_len(tas) >= 3) &&
                    al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) &&
                    ((xa_air_v_op_arg1(nth(1, tas))).to_string() == bnm) &&
                    ((!(al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")))) ||
                        (!((xa_air_v_op_arg1(nth(2, tas))).to_string() == bnm)))) {
                    xa_air_r3lp_br_ult_pair(nth(0, tas), def_m, vt)
                } else {
                    None
                }
            }
        }
    }
}

/// Constant-limit analog of `xa-air-r3lp-br-ult-pair`: matches `(l.ult (var x) (imm-i K))` (`K > 0`) -> `(cons x K)`.
// local
fn xa_air_r6_r3lp_const_ult_pair(c_op: Val, def_m: Val) -> Val {
    if (!(al_eq(xa_air_v_op_tag(c_op), sym("var")))) {
        None
    } else {
        let ci = def_m.get(xa_air_v_op_arg1(c_op));
        let cas = if ((!ci.is_none()) && (xa_air_inst_op(ci).to_string() == "l.ult")) {
            xa_air_inst_args(ci)
        } else {
            None
        };
        if ((xa_list_len(cas) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, cas)), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, cas))))) &&
            (xa_air_v_op_arg1(nth(1, cas)) > 0)) {
            cons(xa_air_v_op_arg1(nth(0, cas)), xa_air_v_op_arg1(nth(1, cas)))
        } else {
            None
        }
    }
}

// local
fn xa_air_r6_r3lp_sole_pred_cult(b: i64, blks: Vec<Val>, idom: Val, pc: Val, def_m: Val) -> Val {
    if ((b <= 0) || (!(pc.get(b) == 1))) {
        None
    } else {
        let p = (if vecp(idom) { al_vec_ref(idom, b) } else { idom.get(b) });
        if (p.is_none() || (p < 0) || (p == b)) {
            None
        } else {
            let ptm = xa_air_blk_term(al_vec_ref(blks, p));
            let bnm = (xa_air_blk_name(al_vec_ref(blks, b))).to_string();
            if (ptm.is_none() || (!(xa_air_term_op(ptm).to_string() == "br"))) {
                None
            } else {
                let tas = xa_air_term_args(ptm);
                if ((xa_list_len(tas) >= 3) &&
                    al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) &&
                    ((xa_air_v_op_arg1(nth(1, tas))).to_string() == bnm) &&
                    ((!(al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")))) ||
                        (!((xa_air_v_op_arg1(nth(2, tas))).to_string() == bnm)))) {
                    xa_air_r6_r3lp_const_ult_pair(nth(0, tas), def_m)
                } else {
                    None
                }
            }
        }
    }
}

/// Compute tight constant upper bound `kmax` (> 0, or -1 if any incoming edge is unproven) across EVERY incoming
/// edge to block `knm` for param index `pi` (handling `(l.ult a (i K))` on true edges or sole-pred true edges!).
// local
fn xa_air_r6_r3lp_cub_targs(tas: Val, knm: Val, pi: i64, bpr: Val, ppr: Val, first_br_p: Val, kmax: i64) -> i64 {
    if tas.is_none() {
        kmax
    } else {
        let o = head(tas);
        let tg = xa_air_v_op_tag(o);
        if (al_eq(tg, sym("blk-ref")) && (xa_air_v_op_arg1(o).to_string() == knm)) {
            let as_ = nth(2, o);
            let a = (if (pi < xa_list_len(as_)) { nth(pi, as_) } else { None });
            let ek = (if a.is_none() { -1 } else { (if (al_truthy(&(first_br_p)) &&
                (!bpr.is_none()) &&
                al_eq(xa_air_v_op_tag(a), sym("var")) &&
                (xa_air_v_op_arg1(a) == head(bpr))) { tail(bpr) } else { (if ((!ppr.is_none()) &&
                al_eq(xa_air_v_op_tag(a), sym("var")) &&
                (xa_air_v_op_arg1(a) == head(ppr))) { tail(ppr) } else { (if (al_eq(xa_air_v_op_tag(a), sym("imm-i")) &&
                al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a)))) &&
                (xa_air_v_op_arg1(a) >= 0)) { al_wrap((xa_air_v_op_arg1(a) + 1)) } else { -1 }) }) }) });
            if (ek <= 0) {
                -1
            } else {
                xa_air_r6_r3lp_cub_targs(tail(tas), knm, pi, bpr, ppr, None, (if (ek > kmax) { ek } else { kmax }))
            }
        } else if al_eq(tg, sym("sw-arm")) {
            xa_air_r6_r3lp_cub_targs(cons(nth(2, o), tail(tas)), knm, pi, None, ppr, None, kmax)
        } else {
            xa_air_r6_r3lp_cub_targs(tail(tas), knm, pi, bpr, ppr, (if al_eq(tg, sym("blk-ref")) { None } else { first_br_p }), kmax)
        }
    }
}

// local
fn xa_air_r6_r3lp_cub_blks(preds: Val, blks: Vec<Val>, knm: Val, pi: i64, idom: Val, pc: Val, def_m: Val, kmax: i64) -> i64 {
    if preds.is_none() {
        kmax
    } else {
        let b = head(preds);
        let tm = xa_air_blk_term(al_vec_ref(blks, b));
        if tm.is_none() {
            xa_air_r6_r3lp_cub_blks(tail(preds), blks, knm, pi, idom, pc, def_m, kmax)
        } else {
            let top = xa_air_term_op(tm).to_string();
            let tas = xa_air_term_args(tm);
            let bpr = if ((top == "br") && (xa_list_len(tas) >= 3)) {
                xa_air_r6_r3lp_const_ult_pair(nth(0, tas), def_m)
            } else {
                None
            };
            let ppr = xa_air_r6_r3lp_sole_pred_cult(b, blks, idom, pc, def_m);
            let k1 = xa_air_r6_r3lp_cub_targs(tas, knm, pi, bpr, ppr, true, kmax);
            if (k1 < 0) {
                -1
            } else {
                xa_air_r6_r3lp_cub_blks(tail(preds), blks, knm, pi, idom, pc, def_m, k1)
            }
        }
    }
}

// local
fn xa_air_r6_r3lp_mark_const_p(ks: Val, pn: Val, kmax: i64, vt: Val, nn_m: Val, l1: Val) -> Val {
    if ks.is_none() {
        nn_m
    } else {
        let base = head(ks);
        let fs = xa_air_v_val_facts(base, vt);
        let lk = if al_truthy(&(xa_air_dp_packed_vec_kind_p(fs))) {
            xa_air_r6_r3lp_len_k_ex(base, fs, l1)
        } else {
            None
        };
        xa_air_r6_r3lp_mark_const_p(tail(ks), pn, kmax, vt, if ((!lk.is_none()) && (kmax <= lk)) {
            map_put(nn_m, xa_air_r3lp_pair_key(base, concat("v:", pn)), true)
        } else {
            nn_m
        }, l1)
    }
}

pub fn xa_air_r6_r3lp_add_const_param(pn: Val, pi: i64, preds: Val, blks: Vec<Val>, knm: Val, idom: Val, pc: Val, def_m: Val, vt: Val, nn_m: Val, l1: Val) -> Val {
    let pv = nn_m.get("x00pvk");
    let ks = (if pairp(pv) { tail(pv) } else { tail(xa_air_r3lp_pvk_of(vt, l1)) });
    let kmax = if ks.is_none() {
        0
    } else {
        xa_air_r6_r3lp_cub_blks(preds, blks, knm, pi, idom, pc, def_m, 0)
    };
    if (kmax <= 0) {
        nn_m
    } else {
        xa_air_r6_r3lp_mark_const_p(ks, pn, kmax, vt, nn_m, l1)
    }
}

/// Match window-guard limit `wg = (l.select (l.uge len W) (l.sub len W) 0)` (`0 < W <= 1048576`) where
/// `len = (l.load i64 base 3)` (`base` packed-vec): on true branch of `(l.ult a0 wg)`, `len >= W` and
/// `0 <= a0 < len - W`, proving `0 <= v + c < len` for EVERY `c0 <= c <= c0 + W`!
pub fn xa_air_r6_r3lp_add_wg_ult(a0: Val, len_op: Val, def_m: Val, vt: Val, nn_m: Val) -> Val {
    if (!(al_eq(xa_air_v_op_tag(len_op), sym("var")))) {
        nn_m
    } else {
        let si = def_m.get(xa_air_v_op_arg1(len_op));
        if (si.is_none() ||
            (!(xa_air_inst_op(si).to_string() == "l.select")) ||
            (!(xa_list_len(xa_air_inst_args(si)) == 3))) {
            nn_m
        } else {
            let sas = xa_air_inst_args(si);
            let ci = if al_eq(xa_air_v_op_tag(nth(0, sas)), sym("var")) {
                def_m.get(xa_air_v_op_arg1(nth(0, sas)))
            } else {
                None
            };
            let di = if al_eq(xa_air_v_op_tag(nth(1, sas)), sym("var")) {
                def_m.get(xa_air_v_op_arg1(nth(1, sas)))
            } else {
                None
            };
            let ok = if (!ci.is_none()) {
                if (!di.is_none()) {
                    if (xa_air_inst_op(ci).to_string() == "l.uge") {
                        if (xa_list_len(xa_air_inst_args(ci)) == 2) {
                            if (xa_air_inst_op(di).to_string() == "l.sub") {
                                if (xa_list_len(xa_air_inst_args(di)) == 2) {
                                    if al_eq(xa_air_v_op_tag(nth(2, sas)), sym("imm-i")) {
                                        if (xa_air_v_op_arg1(nth(2, sas)) == 0) {
                                            if (nth(0, xa_air_inst_args(ci)) == nth(0, xa_air_inst_args(di))) {
                                                if (nth(1, xa_air_inst_args(ci)) == nth(1, xa_air_inst_args(di))) {
                                                    if al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(ci))), sym("imm-i")) {
                                                        if al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, xa_air_inst_args(ci)))))) {
                                                            (
                                                                (xa_air_v_op_arg1(nth(1, xa_air_inst_args(ci))) > 0) &&
                                                                (xa_air_v_op_arg1(nth(1, xa_air_inst_args(ci))) <= 1048576)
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
            let base = if al_truthy(&(ok)) {
                xa_air_r3lp_len_base(nth(0, xa_air_inst_args(ci)), def_m, vt)
            } else {
                None
            };
            if base.is_none() {
                nn_m
            } else {
                let w = xa_air_v_op_arg1(nth(1, xa_air_inst_args(ci)));
                let ml = {
                    let m0 = xa_air_r6_r3lp_ult_min_len(a0, def_m, vt);
                    if (w > m0) {
                        w
                    } else {
                        m0
                    }
                };
                let oml = nn_m.get(concat("ml:", base));
                let n1 = (if (oml.is_none() || (ml > oml)) { map_put(nn_m, concat("ml:", base), ml) } else { nn_m });
                if (!(al_eq(xa_air_v_op_tag(a0), sym("var")))) {
                    n1
                } else {
                    let v = xa_air_v_op_arg1(a0);
                    let n2 = map_put(n1, xa_air_r3lp_pair_key(base, concat("v:", v)), true);
                    let ak = xa_air_r6_r3lp_add_key(v, def_m);
                    let n3 = (if ak.is_none() { n2 } else { map_put(n2, xa_air_r3lp_pair_key(base, ak), true) });
                    let n4 = xa_air_r6_r3lp_add_mod8_hi(base, v, def_m, vt, n3);
                    let bc = xa_air_r6_r3lp_add_base_c(v, def_m);
                    let vn = head(bc);
                    let c0 = tail(bc);
                    map_put(n4, xa_air_r3lp_pair_key(base, concat("w:", vn.len().to_string(), ":", vn)), cons(c0, w))
                }
            }
        }
    }
}

/// Relocated helper for `xa-air-r3lp-nn-const-ult`: for every packed-vec var `base` in `vt` carrying `(len-is L)` with
/// `0 < kv <= L`, record `(l.ult a0 kv)` in `nn-m` (`v:<v>`, `a:<base>:<c>`, `i:<k>`, `ml:<base>`, and `b:<v> -> (c0 . kv)`
/// proving `0 <= v + c0 < kv <= L`, so any `c >= c0` with `kv + (c - c0) <= L` satisfies `0 <= v + c < L`!).
pub fn xa_air_r6_r3lp_add_const_ult(ks: Val, a0: Val, ak: Val, kv: i64, ml: i64, def_m: Val, vt: Val, nn_m: Val, l1: Val) -> Val {
    if ks.is_none() {
        nn_m
    } else {
        let base = head(ks);
        let fs = xa_air_v_val_facts(base, vt);
        let lk = if al_truthy(&(xa_air_dp_packed_vec_kind_p(fs))) {
            xa_air_r6_r3lp_len_k_ex(base, fs, l1)
        } else {
            None
        };
        if (lk.is_none() || (kv > lk)) {
            xa_air_r6_r3lp_add_const_ult(tail(ks), a0, ak, kv, ml, def_m, vt, nn_m, l1)
        } else {
            let k1 = (if al_eq(xa_air_v_op_tag(a0), sym("var")) { concat("v:", xa_air_v_op_arg1(a0)) } else { (if (al_eq(xa_air_v_op_tag(a0), sym("imm-i")) &&
                al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a0)))) &&
                (xa_air_v_op_arg1(a0) >= 0)) { concat("i:", xa_air_v_op_arg1(a0).to_string()) } else { None }) });
            let n1 = (if k1.is_none() { nn_m } else { map_put(nn_m, xa_air_r3lp_pair_key(base, k1), true) });
            let n2 = (if ak.is_none() { n1 } else { map_put(n1, xa_air_r3lp_pair_key(base, ak), true) });
            let oml = n2.get(concat("ml:", base));
            let n3 = if ((ml > 0) && (oml.is_none() || (ml > oml))) {
                map_put(n2, concat("ml:", base), ml)
            } else {
                n2
            };
            let n3b = if al_eq(xa_air_v_op_tag(a0), sym("var")) {
                xa_air_r6_r3lp_add_mod8_hi(base, xa_air_v_op_arg1(a0), def_m, vt, n3)
            } else {
                n3
            };
            let n4 = if al_eq(xa_air_v_op_tag(a0), sym("var")) {
                {
                    let bc = xa_air_r6_r3lp_add_base_c(xa_air_v_op_arg1(a0), def_m);
                    let vn = head(bc);
                    let c0 = tail(bc);
                    let bk = xa_air_r3lp_pair_key(base, concat("b:", vn.len().to_string(), ":", vn));
                    let ob = n3b.get(bk);
                    if (ob.is_none() || ((c0 <= head(ob)) && (al_wrap((kv - c0)) <= al_wrap((tail(ob) - head(ob)))))) {
                        map_put(n3b, bk, cons(c0, kv))
                    } else {
                        n3b
                    }
                }
            } else {
                n3b
            };
            xa_air_r6_r3lp_add_const_ult(tail(ks), a0, ak, kv, ml, def_m, vt, n4, l1)
        }
    }
}

/// Helpers relocated from `xa_air_opt_r3.aln` to keep it <= 3,000 LOC:
/// `xa-air-r6-r3lp-add-key`: extract injective offset-folded store key `"a:<len>:<base>:<c>"` from `v = (l.add base (i c))`.
/// `xa-air-r6-r3lp-ult-min-len`: extract proven minimum vector length `min-len > k` from `(l.ult a0 len(base))`.
pub fn xa_air_r6_r3lp_add_key(v: Val, def_m: Val) -> Val {
    let di = def_m.get(v);
    if (di.is_none() || (!(xa_air_inst_op(di).to_string() == "l.add"))) {
        None
    } else {
        let das = xa_air_inst_args(di);
        if (!(xa_list_len(das) == 2)) {
            None
        } else {
            let p0 = nth(0, das);
            let p1 = nth(1, das);
            if (al_eq(xa_air_v_op_tag(p0), sym("var")) &&
                al_eq(xa_air_v_op_tag(p1), sym("imm-i")) &&
                al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(p1)))) &&
                (xa_air_v_op_arg1(p1) > 0)) {
                let bn = xa_air_v_op_arg1(p0);
                concat("a:", bn.len().to_string(), ":", bn, ":", xa_air_v_op_arg1(p1).to_string())
            } else if (al_eq(xa_air_v_op_tag(p1), sym("var")) &&
                al_eq(xa_air_v_op_tag(p0), sym("imm-i")) &&
                al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(p0)))) &&
                (xa_air_v_op_arg1(p0) > 0)) {
                let bn = xa_air_v_op_arg1(p1);
                concat("a:", bn.len().to_string(), ":", bn, ":", xa_air_v_op_arg1(p0).to_string())
            } else {
                None
            }
        }
    }
}

pub fn xa_air_r6_r3lp_ult_min_len(a0: Val, def_m: Val, vt: Val) -> i64 {
    if (al_eq(xa_air_v_op_tag(a0), sym("imm-i")) &&
        al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a0)))) &&
        (xa_air_v_op_arg1(a0) >= 0)) {
        al_wrap((xa_air_v_op_arg1(a0) + 1))
    } else if al_eq(xa_air_v_op_tag(a0), sym("var")) {
        let di = def_m.get(xa_air_v_op_arg1(a0));
        if (di.is_none() ||
            (!(xa_air_inst_op(di).to_string() == "l.add")) ||
            (!(xa_list_len(xa_air_inst_args(di)) == 2))) {
            0
        } else {
            let p0 = nth(0, xa_air_inst_args(di));
            let p1 = nth(1, xa_air_inst_args(di));
            let vp = (if (al_eq(xa_air_v_op_tag(p0), sym("var")) && al_eq(xa_air_v_op_tag(p1), sym("imm-i"))) { cons(xa_air_v_op_arg1(p0), xa_air_v_op_arg1(p1)) } else { (if (al_eq(xa_air_v_op_tag(p1), sym("var")) && al_eq(xa_air_v_op_tag(p0), sym("imm-i"))) { cons(xa_air_v_op_arg1(p1), xa_air_v_op_arg1(p0)) } else { None }) });
            let si = if ((!vp.is_none()) && al_truthy(&(xa_air_s3_fixnum_p(tail(vp)))) && (tail(vp) >= 0)) {
                def_m.get(head(vp))
            } else {
                None
            };
            let sh = (if ((!si.is_none()) &&
                (xa_air_inst_op(si).to_string() == "l.shl") &&
                (xa_list_len(xa_air_inst_args(si)) == 2) &&
                al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(si))), sym("imm-i")) &&
                al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, xa_air_inst_args(si)))))) &&
                (xa_air_v_op_arg1(nth(1, xa_air_inst_args(si))) >= 1) &&
                (xa_air_v_op_arg1(nth(1, xa_air_inst_args(si))) <= 6)) { xa_air_v_op_arg1(nth(1, xa_air_inst_args(si))) } else { (if ((!vp.is_none()) &&
                (!si.is_none()) &&
                (xa_air_inst_op(si).to_string() == "l.val.bits") &&
                (xa_list_len(xa_air_inst_args(si)) == 1) &&
                al_eq(xa_air_v_op_tag(head(xa_air_inst_args(si))), sym("var")) &&
                al_truthy(&(xa_air_r5sb_has_fix_p(xa_air_v_val_facts(xa_air_v_op_arg1(head(xa_air_inst_args(si))), vt))))) { 3 } else { (if ((!vp.is_none()) && al_truthy(&(xa_air_r5sb_has_fix_p(xa_air_v_val_facts(head(vp), vt))))) { 3 } else { 0 }) }) });
            if (sh > 0) {
                al_wrap(((tail(vp) & al_wrap((al_wrap((1 << (sh & 63))) - 1))) + 1))
            } else {
                0
            }
        }
    } else {
        0
    }
}

/// Collect set of dead uncalled module-local PTW wrapper names (`w = ptw-m[twin]` with 0 references in `fns`
/// and no `entry`/`ffi-export`/`wproof-body` attr) so unreachable wrappers never poison `(len-is K)` on live `__pwf` twins!
// local
fn xa_air_r7m_ref_ops(ops: Val, m: Val) -> Val {
    if ops.is_none() {
        m
    } else {
        let o = head(ops);
        let tg = xa_air_v_op_tag(o);
        if al_eq(tg, sym("imm-sym")) {
            xa_air_r7m_ref_ops(tail(ops), map_put(m, xa_air_v_op_arg1(o).to_string(), true))
        } else if al_eq(tg, sym("blk-ref")) {
            xa_air_r7m_ref_ops(xa_append_fast(nth(2, o), tail(ops)), m)
        } else if al_eq(tg, sym("sw-arm")) {
            xa_air_r7m_ref_ops(cons(nth(2, o), tail(ops)), m)
        } else {
            xa_air_r7m_ref_ops(tail(ops), m)
        }
    }
}

// local
fn xa_air_r7m_ref_iv(iv: Vec<Val>, i: i64, n: i64, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        xa_air_r7m_ref_iv(iv, al_wrap((i + 1)), n, xa_air_r7m_ref_ops(xa_air_inst_args(al_vec_ref(iv, i)), m))
    }
}

// local
fn xa_air_r7m_ref_blks(blks: Vec<Val>, b: i64, nb: i64, m: Val) -> Val {
    if (b >= nb) {
        m
    } else {
        let blk = al_vec_ref(blks, b);
        let tm = xa_air_blk_term(blk);
        let m1 = xa_air_r7m_ref_iv(xa_air_blk_insts(blk), 0, xa_air_blk_insts(blk).len(), m);
        xa_air_r7m_ref_blks(blks, al_wrap((b + 1)), nb, (if tm.is_none() { m1 } else { xa_air_r7m_ref_ops(xa_air_term_args(tm), m1) }))
    }
}

pub fn xa_air_r7m_ref_fns(fns: Val, m: Val) -> Val {
    if fns.is_none() {
        m
    } else {
        let blks = xa_air_fn_blocks(head(fns));
        xa_air_r7m_ref_fns(tail(fns), xa_air_r7m_ref_blks(blks, 0, blks.len(), m))
    }
}

pub fn xa_air_r7m_ptw_wrappers(ks: Val, ptw_m: Val, m: Val) -> Val {
    if ks.is_none() {
        m
    } else {
        let k = head(ks);
        let v = ptw_m.get(k);
        let wn = (if stringp(v) { v } else { (if (stringp(k) && (k.len() > 5) && al_truthy(&(string_eq_at(k, al_wrap((k.len() - 5)), "__pwf")))) { (&k[0..al_wrap((k.len() - 5))] /* approximate: byte-string sub, panics off a UTF-8 boundary */) } else { None }) });
        xa_air_r7m_ptw_wrappers(tail(ks), ptw_m, (if wn.is_none() { m } else { map_put(m, wn, true) }))
    }
}

pub fn xa_air_r7m_dead_wrappers(fns: Val, wr_m: Val, ref_m: Val, acc: Val) -> Val {
    if fns.is_none() {
        acc
    } else {
        let fn_ = head(fns);
        let nm = xa_air_fn_name(fn_);
        let at = xa_air_fn_attrs(fn_);
        let is_dead = if wr_m.contains_key(nm) {
            if (!ref_m.contains_key(nm)) {
                if (!(nm == "main")) {
                    if al_truthy(&(al_or(xa_air_v_has_attr_p(at, "mod-local"), || xa_air_v_has_attr_p(at, "closed-world")))) {
                        (
                            (!(al_truthy(&(xa_air_v_has_attr_p(at, "entry"))))) &&
                            (
                                (!(al_truthy(&(xa_air_v_has_attr_p(at, "ffi-export"))))) &&
                                (
                                    (!(al_truthy(&(xa_air_v_has_attr_p(at, "wproof-body"))))) &&
                                    (
                                        (!(al_truthy(&(xa_air_v_has_attr_p(at, "isr"))))) &&
                                        (
                                            (!(al_truthy(&(xa_air_v_has_attr_p(at, "no-tc"))))) &&
                                            (!(al_truthy(&(xa_air_v_has_attr_p(at, "noguard")))))
                                        )
                                    )
                                )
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
        xa_air_r7m_dead_wrappers(tail(fns), wr_m, ref_m, (if al_truthy(&(is_dead)) { map_put(acc, nm, true) } else { acc }))
    }
}

// local
fn xa_air_r7m_scan_live_fns(fns: Val, dead_m: Val, cs_m: Val, bad_m: Val) -> Val {
    if fns.is_none() {
        cons(cs_m, bad_m)
    } else {
        let fn_ = head(fns);
        let nm = xa_air_fn_name(fn_);
        if dead_m.contains_key(nm) {
            xa_air_r7m_scan_live_fns(tail(fns), dead_m, cs_m, bad_m)
        } else {
            let blks = xa_air_fn_blocks(fn_);
            let nb = blks.len();
            let ps0 = (if (nb >= 1) { xa_air_blk_params(blks[0]) } else { None });
            let p0nm = (if pairp(ps0) { xa_air_v_param_name(head(ps0)) } else { "" });
            let r = xa_air_r3lp_scan_c_blks(blks, 0, nb, nm, p0nm, xa_air_fn_valtbl(fn_), cs_m, bad_m);
            xa_air_r7m_scan_live_fns(tail(fns), dead_m, head(r), tail(r))
        }
    }
}

pub fn xa_air_r6m_rounds_data(fns: Val, ptw_m: Val, lp_m: Val, dead_m: Val, dref: Val, rem: i64) -> Val {
    if (rem <= 0) {
        fns
    } else {
        let sc = xa_air_r7m_scan_live_fns(fns, dead_m, HashMap::new(), dref);
        let r1 = xa_air_r3lp_add_p0_fns(fns, ptw_m, head(sc), tail(sc), lp_m, None, None);
        let f1 = (if al_truthy(&(tail(r1))) { head(r1) } else { fns });
        let r2 = xa_air_r6m_map_fns(f1, lp_m, None, None);
        if ((!al_truthy(&(tail(r1)))) && (!al_truthy(&(tail(r2))))) {
            f1
        } else {
            xa_air_r6m_rounds_data((if al_truthy(&(tail(r2))) { head(r2) } else { f1 }), ptw_m, lp_m, dead_m, dref, al_wrap((rem - 1)))
        }
    }
}

pub fn xa_air_r6m_rounds(fns: Val, ptw_m: Val, lp_m: Val, dead_m: Val, rem: i64) -> Val {
    xa_air_r6m_rounds_data(fns, ptw_m, lp_m, dead_m, HashMap::new(), rem)
}

/// True when terminator `(top tas)` is a non-user trap (runtime guard, not an explicit `(error ...)` backtrace site).
pub fn xa_air_opt_nonuser_trap_p(top: Val, tas: Val) -> Val {
    ((top == "trap") && (!(pairp(tas) && (xa_air_v_op_arg1(head(tas)).to_string() == "user"))))
}

// local
fn xa_air_opt_lv_imm_sel_aidx(hps: Val, k: i64, iv_idx: i64, largs: Val, found: i64) -> i64 {
    if (hps.is_none() || largs.is_none()) {
        found
    } else if ((k == iv_idx) || (head(largs) == vec![sym("var"), nth(0, head(hps))])) {
        xa_air_opt_lv_imm_sel_aidx(tail(hps), al_wrap((k + 1)), iv_idx, tail(largs), found)
    } else if (found >= 0) {
        -1
    } else {
        xa_air_opt_lv_imm_sel_aidx(tail(hps), al_wrap((k + 1)), iv_idx, tail(largs), k)
    }
}

/// Extracts integer compare `(cop c0 c1 x-val t-is-x acc-idx aval pn)` from an if-converted latch `l.select` in `cblk`.
pub fn xa_air_opt_lv_int_mm_sel(cblk: Val, lp: Val, iv: Val, fx: Val) -> Val {
    let blocks = fx[0];
    let lblk = al_vec_ref(blocks, lp[3]);
    let cterm = xa_air_blk_term(cblk);
    let hps = xa_air_blk_params(al_vec_ref(blocks, lp[0]));
    let aidx = if ((!cterm.is_none()) &&
            (xa_air_blk_name(cblk) == xa_air_blk_name(lblk)) &&
            (xa_air_opt_licm_opstr(xa_air_term_op(cterm)) == "jump")) {
        xa_air_opt_lv_imm_sel_aidx(hps, 0, iv[0], lp[6], -1)
    } else {
        -1
    };
    if (aidx < 0) {
        None
    } else {
        let p = nth(aidx, hps);
        let pn = nth(0, p);
        let pty = nth(1, p);
        let aval = (pty == "val");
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
        let ca = (if (cop.len() > 0) { xa_air_opt_loop_def_args(nth(0, sa), fx) } else { None });
        let ta = (if pairp(sa) { nth(1, sa) } else { None });
        let fa = (if (pairp(sa) && (xa_list_len(sa) == 3)) { nth(2, sa) } else { None });
        let t_is_a = (ta == vec![sym("var"), pn]);
        let f_is_a = (fa == vec![sym("var"), pn]);
        if (!((xa_list_len(ca) == 2) &&
            ((pty == "i64") ||
                (al_truthy(&(aval)) && al_truthy(&(xa_air_opt_loop_fix_param_p(pn, lp, fx))))) &&
            ((al_truthy(&(t_is_a)) && (!al_truthy(&(f_is_a)))) ||
                (al_truthy(&(f_is_a)) && (!al_truthy(&(t_is_a))))))) {
            None
        } else {
            vec![
                cop,
                nth(0, ca),
                nth(1, ca),
                (if al_truthy(&(f_is_a)) { ta } else { fa }),
                f_is_a,
                aidx,
                aval,
                pn
            ]
        }
    }
}

