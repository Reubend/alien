// [Alien pure view (rust) | 135 fns, 0 structs | 0 effectful]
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
// local
fn xa_air_r5_sub_blks(blocks: Vec<Val>, b: i64, nb: i64, sub_m: Val, acc: Val) -> Val {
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
fn xa_air_r5ca_scan_iv(vt: Val, iv: Vec<Val>, i: i64, n: i64, sx_m: Val, tr_m: Val, ac_m: Val) -> Val {
    if (i >= n) {
        vec![sx_m, tr_m, ac_m]
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let d = xa_air_r4_one_dst(ins);
        if d.is_none() {
            xa_air_r5ca_scan_iv(vt, iv, al_wrap((i + 1)), n, sx_m, tr_m, ac_m)
        } else {
            let sx1 = if ((op == "l.sext") &&
                    (xa_list_len(as_) == 2) &&
                    al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
                    ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "i64") &&
                    al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
                    ((xa_air_v_op_type(nth(1, as_), vt)).to_string() == "i32")) {
                map_put(sx_m, d, xa_air_v_op_arg1(nth(1, as_)))
            } else {
                sx_m
            };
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
            xa_air_r5ca_scan_iv(vt, iv, al_wrap((i + 1)), n, sx1, tr1, ac1)
        }
    }
}

// local
fn xa_air_r5ca_scan_rpo(rpo: Val, blocks: Vec<Val>, vt: Val, sx_m: Val, tr_m: Val, ac_m: Val) -> Val {
    if rpo.is_none() {
        vec![sx_m, tr_m, ac_m]
    } else {
        let iv = xa_air_blk_insts(al_vec_ref(blocks, head(rpo)));
        let r = xa_air_r5ca_scan_iv(vt, iv, 0, iv.len(), sx_m, tr_m, ac_m);
        xa_air_r5ca_scan_rpo(tail(rpo), blocks, vt, nth(0, r), nth(1, r), nth(2, r))
    }
}

/// Count uses of every SSA var across `blocks`.
// local
fn xa_air_r5_uc_blks(blks: Vec<Val>, b: i64, nb: i64, m: Val) -> Val {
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
fn xa_air_r5ca_def_blks(blks: Vec<Val>, b: i64, nb: i64, m: Val) -> Val {
    if (b >= nb) {
        m
    } else {
        xa_air_r5ca_def_blks(blks, al_wrap((b + 1)), nb, xa_air_r5ca_db_iv(xa_air_blk_insts(al_vec_ref(blks, b)), 0, (xa_air_blk_insts(al_vec_ref(blks, b))).len(), b, m))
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
fn xa_air_r5ca_rw_iv(iv: Vec<Val>, i: i64, n: i64, b: i64, idom: Val, nb: i64, sx_m: Val, tr_m: Val, ac_m: Val, ab_m: Val, db_m: Val, uc_m: Val, sub_m: Val, acc: Val, chg: Val) -> Val {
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
            xa_air_r5ca_rw_iv(iv, al_wrap((i + 1)), n, b, idom, nb, sx_m, tr_m, ac_m, ab_m, db_m, uc_m, map_put(sub_m, d, rep), acc, true)
        } else if ((op == "l.sext") &&
            (!d.is_none()) &&
            xa_air_inst_facts(ins).is_none() &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
            ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "i64") &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            tr_m.contains_key(xa_air_v_op_arg1(nth(1, as_))) &&
            sx_m.contains_key(tr_m.get(xa_air_v_op_arg1(nth(1, as_))))) {
            let rep = xa_air_r5_resolve_sub(vec![sym("var"), tr_m.get(xa_air_v_op_arg1(nth(1, as_)))], sub_m, 16);
            xa_air_r5ca_rw_iv(iv, al_wrap((i + 1)), n, b, idom, nb, sx_m, tr_m, ac_m, ab_m, db_m, uc_m, map_put(sub_m, d, rep), acc, true)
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
            xa_air_r5ca_rw_iv(iv, al_wrap((i + 1)), n, b, idom, nb, sx_m, tr_m, ac_m, ab_m, db_m, uc_m, sub_m, cons(ni, acc), true)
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
                xa_air_r5ca_rw_iv(iv, al_wrap((i + 1)), n, b, idom, nb, sx_m, tr_m, ac_m, ab_m, db_m, uc_m, sub_m, cons(ni, acc), true)
            } else {
                xa_air_r5ca_rw_iv(iv, al_wrap((i + 1)), n, b, idom, nb, sx_m, tr_m, ac_m, ab_m, db_m, uc_m, sub_m, cons(ins, acc), chg)
            }
        } else {
            xa_air_r5ca_rw_iv(iv, al_wrap((i + 1)), n, b, idom, nb, sx_m, tr_m, ac_m, ab_m, db_m, uc_m, sub_m, cons(ins, acc), chg)
        }
    }
}

// local
fn xa_air_r5ca_rpo_loop(rpo: Val, blocks: Vec<Val>, idom: Val, nb: i64, sx_m: Val, tr_m: Val, ac_m: Val, ab_m: Val, db_m: Val, uc_m: Val, sub_m: Val, edits: Val, chg: Val) -> Val {
    if rpo.is_none() {
        vec![edits, sub_m, chg]
    } else {
        let b = head(rpo);
        let blk = al_vec_ref(blocks, b);
        let iv = xa_air_blk_insts(blk);
        let r = xa_air_r5ca_rw_iv(iv, 0, iv.len(), b, idom, nb, sx_m, tr_m, ac_m, ab_m, db_m, uc_m, sub_m, None, None);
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
        xa_air_r5ca_rpo_loop(tail(rpo), blocks, idom, nb, sx_m, tr_m, ac_m, ab_m, db_m, uc_m, nth(1, r), ed1, (if al_truthy(&(chg)) { chg } else { nth(2, r) }))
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
                let sc = xa_air_r5ca_scan_rpo(rpo, blks, vt, HashMap::new(), HashMap::new(), HashMap::new());
                let ab_m = xa_air_r5ca_scan_addb(rpo, blks, HashMap::new());
                let db_m = xa_air_r5ca_def_blks(blks, 0, nb, HashMap::new());
                let uc_m = xa_air_r5_uc_blks(blks, 0, nb, HashMap::new());
                let rw = xa_air_r5ca_rpo_loop(rpo, blks, idom, nb, nth(0, sc), nth(1, sc), nth(2, sc), ab_m, db_m, uc_m, HashMap::new(), HashMap::new(), None);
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
// local
fn xa_air_r5ua_param_alias_of(blks: Vec<Val>, b: i64, nb: i64, tnm: Val, pidx: i64, pnm: Val, init_var: Val) -> Val {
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
        } else {
            if ((op == "l.sext") &&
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
                let ep = inv_rf.get(xa_air_v_op_arg1(head(as_)));
                xa_air_r5ua_scan_iv(vt, iv, al_wrap((i + 1)), n, inv_rf, i32f_m, map_put(sw_m, d, 49), map_put(ut_m, d, vec![sym("vb"), ep]))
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
}

// local
fn xa_air_r5ua_scan_rpo(rpo: Val, blocks: Vec<Val>, vt: Val, inv_rf: Val, i32f_m: Val, sw_m: Val, ut_m: Val) -> Val {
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

// local
fn xa_air_r5ua_emit_sub(node: Val, vt: Val, taken: Val, hoist_m: Val) -> Val {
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
            add1.contains_key(xa_air_v_op_arg1(nth(0, as_))) &&
            al_truthy(&(xa_air_r5ua_dom_nonneg_p(b, blocks, idom, pc, it, ult_d, add1.get(xa_air_v_op_arg1(nth(0, as_))), 24)))) {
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
                let blks1 = xa_air_fn_blocks(f_mid);
                let nb1 = blks1.len();
                let bi1 = xa_air_fn_blkidx(f_mid);
                let vt1 = xa_air_fn_valtbl(f_mid);
                let pri1 = xa_air_opt_blks_pri(blks1, bi1);
                let preds1 = nth(0, pri1);
                let rpo1 = nth(1, pri1);
                let idom1 = nth(2, pri1);
                if (!(xa_list_len(rpo1) == nb1)) {
                    f_mid
                } else {
                    let it1 = xa_air_dbp_inst_tgts_blks(blks1, 0, nb1, HashMap::new());
                    let inv1 = xa_air_r5ua_collect_inv(blks1, nb1, preds1, it1);
                    let i32f1 = xa_air_r5ua_collect_i32f(blks1, 0, nb1, HashMap::new());
                    let sc2 = xa_air_r5ua_scan_rpo(rpo1, blks1, vt1, inv1, i32f1, HashMap::new(), HashMap::new());
                    let sw2 = xa_air_r5ua_i32_bparams(blks1, nb1, it1, nth(0, sc2));
                    let sc3 = xa_air_r5ua_scan_rpo(rpo1, blks1, vt1, inv1, i32f1, sw2, HashMap::new());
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
                        let f_next = xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(f_mid, b2));
                        xa_air_r5ua_round(f_next, al_wrap((rem - 1)))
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
        xa_air_r5ua_round(fn_, 2)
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
        } else {
            if ((op == "l.val.bits") &&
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
                ac_m.contains_key(xa_air_v_op_arg1(nth(0, as_))) &&
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
                al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_))))) &&
                (xa_air_v_op_arg1(nth(1, as_)) > 0) &&
                (xa_air_v_op_arg1(nth(1, as_)) <= 1048576)) {
                let pr = ac_m.get(xa_air_v_op_arg1(nth(0, as_)));
                let lv = xa_air_v_op_arg1(nth(1, as_));
                if (tail(pr) < lv) {
                    xa_air_r5sb_scan_iv(iv, al_wrap((i + 1)), n, fix_m, sh_m, ac_m, map_put(ul_m, d, vec![head(pr), tail(pr), lv]), eq_m)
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
                                                        (
                                                            (!u.is_none()) &&
                                                            (
                                                                (nth(0, u) == s) &&
                                                                (
                                                                    (nth(2, u) == lv) &&
                                                                    (
                                                                        (nth(1, u) <= c2) &&
                                                                        (al_div(al_wrap((al_wrap((lv - 1)) - nth(1, u))), m) == al_div(al_wrap((al_wrap((lv - 1)) - c2)), m))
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
            let m = sh_m.get(s);
            if al_truthy(&(xa_air_r5sb_dom_covered_p(b, blocks, idom, pc, it, ul_m, s, c, lv, m, 28))) {
                let ni = xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    "l.eq",
                    vec![vec![sym("imm-i"), 0], vec![sym("imm-i"), 0]],
                    None,
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins)
                );
                xa_air_r5sb_rw_iv(iv, al_wrap((i + 1)), n, b, blocks, idom, pc, it, sh_m, ul_m, eq_m, cons(ni, acc), true)
            } else if ((c > 0) &&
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
    } else if (xa_air_r4_inst_vars(al_vec_ref(iv, i), HashMap::new())).contains_key(pnm) {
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
            if (xa_air_r4_collect_vars_ops(xa_air_v_op_arg2(a), HashMap::new())).contains_key(pnm) {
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
        if (al_truthy(&(is_fix)) &&
            al_truthy(&(xa_air_r2u_facts_clean_p(fn_, blks, map_put(HashMap::new(), pnm, true))))) {
            let vb = xa_air_r5ub_find_vb(iv, 0, iv.len(), pnm);
            if vb.is_none() {
                xa_air_r5ub_find_ps(fn_, blks, b, nb, bnm, tail(ps), al_wrap((k + 1)), iv, idom, uc_m, t0_m)
            } else {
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
        xa_air_opt_l_fn_core(
            xa_air_opt_rebuild_fn(
                fn_,
                xa_air_r5ub_hoist_inv_blks(blks, 0, nb, hbid, hnm, k, vb_i, head(ip), pre_ins, None)
            )
        )
    } else if (hbid > 0) {
        xa_air_opt_l_fn_core(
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
            xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn_, all))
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
        if ((nb < 2) || (!(al_truthy(&(xa_air_r4_no_reg_p(blks, 0, nb)))))) {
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
        xa_air_r5ub_rounds(fn_, 4)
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
// local
fn xa_air_r5ai_check_edges(blks: Vec<Val>, b: i64, nb: i64, hbid: i64, hnm: Val, k: i64, idom: Val, inc_m: Val, uc_m: Val, pre_acc: Val) -> Val {
    if (b >= nb) {
        pre_acc
    } else {
        let tm = xa_air_blk_term(al_vec_ref(blks, b));
        if tm.is_none() {
            xa_air_r5ai_check_edges(blks, al_wrap((b + 1)), nb, hbid, hnm, k, idom, inc_m, uc_m, pre_acc)
        } else {
            let r = xa_air_r5ai_ce_ops(xa_air_term_args(tm), b, hbid, hnm, k, idom, nb, inc_m, uc_m, pre_acc);
            if al_eq(r, sym("bad")) {
                sym("bad")
            } else {
                xa_air_r5ai_check_edges(blks, al_wrap((b + 1)), nb, hbid, hnm, k, idom, inc_m, uc_m, r)
            }
        }
    }
}

// local
fn xa_air_r5ai_ce_ops(ops: Val, b: i64, hbid: i64, hnm: Val, k: i64, idom: Val, nb: i64, inc_m: Val, uc_m: Val, pre_acc: Val) -> Val {
    if ops.is_none() {
        pre_acc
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
                        xa_air_r5ai_ce_ops(tail(ops), b, hbid, hnm, k, idom, nb, inc_m, uc_m, pre_acc)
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
                    xa_air_r5ai_ce_ops(tail(ops), b, hbid, hnm, k, idom, nb, inc_m, uc_m, cons(b, op))
                }
            }
        } else if al_eq(tg, sym("sw-arm")) {
            sym("bad")
        } else {
            xa_air_r5ai_ce_ops(tail(ops), b, hbid, hnm, k, idom, nb, inc_m, uc_m, pre_acc)
        }
    }
}

/// Map `vb -> t` for every `vb = (l.val.bits p)` where `p` is a ranged-fix `[-2^31, 2^31-1]` param (in `i32f-m`)!
// local
fn xa_air_r5ai_rfix_vbs(blks: Vec<Val>, b: i64, nb: i64, i32f_m: Val, m: Val) -> Val {
    if (b >= nb) {
        m
    } else {
        xa_air_r5ai_rfix_vbs(blks, al_wrap((b + 1)), nb, i32f_m, xa_air_r5ai_rfv_iv(xa_air_blk_insts(al_vec_ref(blks, b)), 0, (xa_air_blk_insts(al_vec_ref(blks, b))).len(), i32f_m, m))
    }
}

// local
fn xa_air_r5ai_rfv_iv(iv: Vec<Val>, i: i64, n: i64, i32f_m: Val, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        let ins = al_vec_ref(iv, i);
        let d = xa_air_r4_one_dst(ins);
        let as_ = xa_air_inst_args(ins);
        if ((!d.is_none()) &&
            (xa_air_inst_op(ins).to_string() == "l.val.bits") &&
            (xa_list_len(as_) == 1) &&
            al_eq(xa_air_v_op_tag(head(as_)), sym("var")) &&
            i32f_m.contains_key(xa_air_v_op_arg1(head(as_)))) {
            xa_air_r5ai_rfv_iv(iv, al_wrap((i + 1)), n, i32f_m, map_put(m, d, true))
        } else {
            xa_air_r5ai_rfv_iv(iv, al_wrap((i + 1)), n, i32f_m, m)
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

/// Require strict `ranged-fix` (`[-2^45, 2^45]`) for `base-vb`, `lim-vb`, and `init-vb` (never relaxes to full 61-bit fix!),
/// plus guard domination proving `ivnm < lim-vb <= 2^48` before every `ivnm + 8` (zero 64-bit wrap ever!).
// local
fn xa_air_r5ai_find(fn_: Val, blks: Vec<Val>, b: i64, nb: i64, bi: Val, pc: Val, idom: Val, it: Val, uc_m: Val, db_m: Val, rfv_m: Val) -> Val {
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
            xa_air_r5ai_find(fn_, blks, al_wrap((b + 1)), nb, bi, pc, idom, it, uc_m, db_m, rfv_m)
        } else {
            let hit = xa_air_r5ai_try_ps(fn_, blks, b, nb, bnm, xa_air_blk_params(blk), 0, bi, pc, idom, it, uc_m, db_m, rfv_m);
            if (!hit.is_none()) {
                hit
            } else {
                xa_air_r5ai_find(fn_, blks, al_wrap((b + 1)), nb, bi, pc, idom, it, uc_m, db_m, rfv_m)
            }
        }
    }
}

// local
fn xa_air_r5ai_try_ps(fn_: Val, blks: Vec<Val>, b: i64, nb: i64, bnm: Val, ps: Val, k: i64, bi: Val, pc: Val, idom: Val, it: Val, uc_m: Val, db_m: Val, rfv_m: Val) -> Val {
    if ps.is_none() {
        None
    } else {
        let p = head(ps);
        let pnm = xa_air_v_param_name(p);
        let ty = xa_air_v_param_type(p).to_string();
        if ((!(ty == "i64")) || (xa_list_len(p) >= 3)) {
            xa_air_r5ai_try_ps(fn_, blks, b, nb, bnm, tail(ps), al_wrap((k + 1)), bi, pc, idom, it, uc_m, db_m, rfv_m)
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
            let pre = if ((!lim_vb.is_none()) &&
                    (sars.len() == add_m.len()) &&
                    rfv_m.contains_key(base_vb) &&
                    rfv_m.contains_key(lim_vb)) {
                xa_air_r5ai_check_edges(blks, 0, nb, b, bnm, k, idom, inc_m, uc_m, None)
            } else {
                sym("bad")
            };
            if ((!pre.is_none()) &&
                (!(al_eq(pre, sym("bad")))) &&
                al_truthy(&({
                    let iop = tail(pre);
                    (al_eq(xa_air_v_op_tag(iop), sym("imm-i")) || rfv_m.contains_key(xa_air_v_op_arg1(iop)))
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
                xa_air_r5ai_try_ps(fn_, blks, b, nb, bnm, tail(ps), al_wrap((k + 1)), bi, pc, idom, it, uc_m, db_m, rfv_m)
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
                let it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, HashMap::new());
                let pc = xa_air_opt_l_dp_pred_counts(blks, 0, nb, bi, HashMap::new());
                let uc_m = xa_air_r5_uc_blks(blks, 0, nb, HashMap::new());
                let db_m = xa_air_r5ca_def_blks(blks, 0, nb, HashMap::new());
                let rfix_m = xa_air_r5ai_collect_rfix(blks, 0, nb, HashMap::new());
                let rfv_m = xa_air_r5ai_rfix_vbs(blks, 0, nb, rfix_m, HashMap::new());
                let hit = xa_air_r5ai_find(fn_, blks, 0, nb, bi, pc, idom, it, uc_m, db_m, rfv_m);
                if hit.is_none() {
                    fn_
                } else {
                    xa_air_r5ai_rounds(xa_air_r5ai_apply(fn_, blks, nb, hit), al_wrap((rem - 1)))
                }
            }
        }
    }
}

pub fn xa_air_opt_r5_unbox_affine_iv_fn(fn_: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) {
        fn_
    } else {
        xa_air_r5ai_rounds(fn_, 2)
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

pub fn xa_air_opt_r5_post_fn(fn_: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) {
        fn_
    } else {
        let f1 = xa_air_opt_r5_untag_affine_fn(fn_);
        let f1b = (if al_eq(f1, fn_) { f1 } else { xa_air_opt_r4_i32_sar3_fn(xa_air_r2j_loop(f1, 16)) });
        let f2 = xa_air_opt_r5_stride_bce_fn(f1b);
        let f3 = xa_air_opt_r5_unbox_bits_lh_fn(f2);
        let f4 = xa_air_opt_r5_unbox_affine_iv_fn(f3);
        let f5 = xa_air_opt_r5_i32_range_fuse_fn(f4);
        let f6 = xa_air_opt_r5_cast_addr_fn(f5);
        let f7 = xa_air_opt_r5_sink_cold_use_fn(f6);
        f7
    }
}

pub fn xa_air_opt_r5_post_mod(fns: Val) -> Val {
    fns
}

