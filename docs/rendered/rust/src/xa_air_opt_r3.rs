// [Alien pure view (rust) | 305 fns, 0 structs | 0 effectful]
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

// local
fn xa_air_r3u_const_fix(op: Val, def_m: Val, vt: Val) -> Val {
    if (!(al_eq(xa_air_v_op_tag(op), sym("var")))) {
        None
    } else {
        let vn = xa_air_v_op_arg1(op);
        let ins = def_m.get(vn);
        if ((!ins.is_none()) &&
            (xa_air_inst_op(ins).to_string() == "h.const") &&
            pairp(xa_air_inst_args(ins)) &&
            al_eq(xa_air_v_op_tag(head(xa_air_inst_args(ins))), sym("imm-i"))) {
            let k = xa_air_v_op_arg1(head(xa_air_inst_args(ins)));
            if (al_truthy(&(xa_air_s3_fixnum_p(k))) && (k >= -1000000000) && (k <= 1000000000)) {
                k
            } else {
                None
            }
        } else {
            let fs = xa_air_v_val_facts(vn, vt);
            let rg = if al_truthy(&(xa_air_opt_tags_has_p(fs, "fix"))) {
                xa_air_opt_bw_range_fact(fs)
            } else {
                None
            };
            if ((!rg.is_none()) &&
                al_truthy(&(xa_air_s3_fixnum_p(head(rg)))) &&
                (head(rg) == tail(rg)) &&
                (head(rg) >= -1000000000) &&
                (head(rg) <= 1000000000)) {
                head(rg)
            } else {
                None
            }
        }
    }
}

// local
fn xa_air_r3u_part_edges(eds: Val, hbid: i64, idom: Val, nb: i64, def_m: Val, vt: Val, exts: Val, backs: Val) -> Val {
    if eds.is_none() {
        if (exts.is_none() || backs.is_none()) {
            None
        } else {
            cons(exts, backs)
        }
    } else {
        let e = head(eds);
        let pb = head(e);
        let op = tail(e);
        if al_truthy(&(xa_air_r1_dom_p(hbid, pb, idom, nb))) {
            xa_air_r3u_part_edges(tail(eds), hbid, idom, nb, def_m, vt, exts, cons(e, backs))
        } else {
            let k = xa_air_r3u_const_fix(op, def_m, vt);
            if k.is_none() {
                None
            } else {
                xa_air_r3u_part_edges(tail(eds), hbid, idom, nb, def_m, vt, cons(cons(pb, k), exts), backs)
            }
        }
    }
}

// local
fn xa_air_r3u_match_backs(backs: Val, iv_bits: Val, def_m: Val, ucnt_m: Val, fw_m: Val, add_m: Val) -> Val {
    if backs.is_none() {
        cons(fw_m, add_m)
    } else {
        let op = tail(head(backs));
        if (!(al_eq(xa_air_v_op_tag(op), sym("var")))) {
            None
        } else {
            let bv = xa_air_v_op_arg1(op);
            let fi = def_m.get(bv);
            let fas = if ((!fi.is_none()) &&
                    (xa_air_inst_op(fi).to_string() == "l.fix.word") &&
                    xa_air_inst_facts(fi).is_none()) {
                xa_air_inst_args(fi)
            } else {
                None
            };
            let av = if (pairp(fas) && tail(fas).is_none() && al_eq(xa_air_v_op_tag(head(fas)), sym("var"))) {
                xa_air_v_op_arg1(head(fas))
            } else {
                None
            };
            let ai = (if ((!av.is_none()) && (ucnt_m.get(av) == 1)) { def_m.get(av) } else { None });
            let aas = if ((!ai.is_none()) &&
                    (xa_air_inst_op(ai).to_string() == "l.add") &&
                    xa_air_inst_facts(ai).is_none() &&
                    al_truthy(&(xa_air_r2jt_attrs_ok_p(xa_air_inst_attrs(ai))))) {
                xa_air_inst_args(ai)
            } else {
                None
            };
            let st8 = if ((xa_list_len(aas) == 2) &&
                    al_eq(xa_air_v_op_tag(nth(0, aas)), sym("var")) &&
                    (xa_air_v_op_arg1(nth(0, aas)) == iv_bits) &&
                    al_eq(xa_air_v_op_tag(nth(1, aas)), sym("imm-i")) &&
                    al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, aas)))))) {
                xa_air_v_op_arg1(nth(1, aas))
            } else {
                -1
            };
            let stp = (if ((st8 > 0) && (st8 <= 8192) && ((st8 & 7) == 0)) { (st8 >> 3) } else { -1 });
            if (stp <= 0) {
                None
            } else {
                xa_air_r3u_match_backs(tail(backs), iv_bits, def_m, ucnt_m, map_put(fw_m, bv, av), map_put(add_m, av, stp))
            }
        }
    }
}

// local
fn xa_air_r3u_hdr_bound_ok(hblk: Val, iv_bits: Val, hbid: i64, blocks: Val, blkidx: Val, idom: Val, nb: i64) -> Val {
    let tm = xa_air_blk_term(hblk);
    let is = xa_air_blk_insts(hblk);
    if (tm.is_none() || (!(xa_air_term_op(tm).to_string() == "br")) || (is.len() < 2)) {
        None
    } else {
        let tas = xa_air_term_args(tm);
        let ci = al_vec_ref(is, al_wrap((is.len() - 1)));
        let cop = xa_air_inst_op(ci).to_string();
        let cas = xa_air_inst_args(ci);
        let cds = xa_air_inst_dsts(ci);
        let ok = if ((cop == "l.gt") || (cop == "l.ge")) {
            if pairp(cds) {
                if tail(cds).is_none() {
                    if (xa_list_len(cas) == 2) {
                        if al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var")) {
                            if (xa_air_v_op_arg1(nth(0, cas)) == iv_bits) {
                                if al_eq(xa_air_v_op_tag(nth(1, cas)), sym("imm-i")) {
                                    if al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, cas))))) {
                                        (
                                            (xa_air_v_op_arg1(nth(1, cas)) >= 0) &&
                                            (
                                                (xa_air_v_op_arg1(nth(1, cas)) <= 8000000000) &&
                                                (
                                                    ((xa_air_v_op_arg1(nth(1, cas)) & 7) == 0) &&
                                                    (
                                                        (xa_list_len(tas) >= 3) &&
                                                        (
                                                            al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) &&
                                                            (
                                                                (xa_air_v_op_arg1(nth(0, tas)) == xa_air_v_dst_name(head(cds))) &&
                                                                al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref"))
                                                            )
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
        let ebid = (if al_truthy(&(ok)) { blkidx.get((xa_air_v_op_arg1(nth(1, tas))).to_string()) } else { None });
        let etm = (if ebid.is_none() { None } else { xa_air_blk_term(al_vec_ref(blocks, ebid)) });
        ((!etm.is_none()) && (xa_air_term_op(etm).to_string() == "ret"))
    }
}

// local
fn xa_air_r3u_chk_insts(insts: Vec<Val>, i: i64, n: i64, iv: Val, iv_bits: Val, fw_m: Val, add_m: Val, ucnt_m: Val, sar_m: Val, off_m: Val, cmp_m: Val) -> Val {
    if (i >= n) {
        vec![sar_m, off_m, cmp_m]
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let ds = xa_air_inst_dsts(ins);
        let one = (pairp(ds) && tail(ds).is_none());
        let dn = (if al_truthy(&(one)) { xa_air_v_dst_name(head(ds)) } else { "" });
        let use_iv = (!(al_truthy(&(xa_air_r2u_no_esc_ops(as_, map_put(HashMap::new(), iv, true))))));
        let use_vb = (!(al_truthy(&(xa_air_r2u_no_esc_ops(as_, map_put(HashMap::new(), iv_bits, true))))));
        let use_fw = (!(al_truthy(&(xa_air_r2u_no_esc_ops(as_, fw_m)))));
        if al_truthy(&(use_fw)) {
            None
        } else if al_truthy(&(use_iv)) {
            if (al_truthy(&(one)) && (op == "l.val.bits") && (dn == iv_bits)) {
                xa_air_r3u_chk_insts(insts, al_wrap((i + 1)), n, iv, iv_bits, fw_m, add_m, ucnt_m, sar_m, off_m, cmp_m)
            } else {
                None
            }
        } else if (!al_truthy(&(use_vb))) {
            xa_air_r3u_chk_insts(insts, al_wrap((i + 1)), n, iv, iv_bits, fw_m, add_m, ucnt_m, sar_m, off_m, cmp_m)
        } else if add_m.contains_key(dn) {
            xa_air_r3u_chk_insts(insts, al_wrap((i + 1)), n, iv, iv_bits, fw_m, add_m, ucnt_m, sar_m, off_m, cmp_m)
        } else if (al_truthy(&(one)) &&
            (op == "l.sar") &&
            xa_air_inst_facts(ins).is_none() &&
            xa_air_inst_attrs(ins).is_none() &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, as_)) == iv_bits) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == 3)) {
            xa_air_r3u_chk_insts(insts, al_wrap((i + 1)), n, iv, iv_bits, fw_m, add_m, ucnt_m, map_put(sar_m, dn, true), off_m, cmp_m)
        } else if (al_truthy(&(one)) &&
            ((op == "l.add") || (op == "l.sub")) &&
            xa_air_inst_facts(ins).is_none() &&
            xa_air_inst_attrs(ins).is_none() &&
            (ucnt_m.get(dn) == 1) &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, as_)) == iv_bits) &&
            ((al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
                    al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_))))) &&
                    (xa_air_v_op_arg1(nth(1, as_)) >= -8000000000) &&
                    (xa_air_v_op_arg1(nth(1, as_)) <= 8000000000) &&
                    ((xa_air_v_op_arg1(nth(1, as_)) & 7) == 0)) ||
                ((op == "l.add") &&
                    al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
                    (xa_air_v_op_arg1(nth(1, as_)) == iv_bits)))) {
            let kind = if al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) {
                sym("dbl")
            } else {
                cons(op, al_div(xa_air_v_op_arg1(nth(1, as_)), 8))
            };
            xa_air_r3u_chk_insts(insts, al_wrap((i + 1)), n, iv, iv_bits, fw_m, add_m, ucnt_m, sar_m, map_put(off_m, dn, kind), cmp_m)
        } else if (al_truthy(&(one)) &&
            ((op == "l.gt") ||
                (op == "l.ge") ||
                (op == "l.lt") ||
                (op == "l.le") ||
                (op == "l.eq") ||
                (op == "l.ne")) &&
            xa_air_inst_facts(ins).is_none() &&
            al_truthy(&(xa_air_r2jt_attrs_ok_p(xa_air_inst_attrs(ins)))) &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, as_)) == iv_bits) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_))))) &&
            (xa_air_v_op_arg1(nth(1, as_)) >= -8000000000) &&
            (xa_air_v_op_arg1(nth(1, as_)) <= 8000000000) &&
            ((xa_air_v_op_arg1(nth(1, as_)) & 7) == 0)) {
            xa_air_r3u_chk_insts(insts, al_wrap((i + 1)), n, iv, iv_bits, fw_m, add_m, ucnt_m, sar_m, off_m, map_put(cmp_m, dn, cons(op, al_div(xa_air_v_op_arg1(nth(1, as_)), 8))))
        } else {
            None
        }
    }
}

// local
fn xa_air_r3u_chk_blks(blocks: Vec<Val>, b: i64, nb: i64, hname: Val, pos: i64, iv: Val, iv_bits: Val, fw_m: Val, add_m: Val, ucnt_m: Val, sar_m: Val, off_m: Val, cmp_m: Val) -> Val {
    if (b >= nb) {
        vec![sar_m, off_m, cmp_m]
    } else {
        let blk = al_vec_ref(blocks, b);
        let iv0 = xa_air_blk_insts(blk);
        let tm = xa_air_blk_term(blk);
        let r = xa_air_r3u_chk_insts(iv0, 0, iv0.len(), iv, iv_bits, fw_m, add_m, ucnt_m, sar_m, off_m, cmp_m);
        let tm_ok = if (!r.is_none()) {
            if tm.is_none() {
                true
            } else {
                xa_air_r3u_term_ok(xa_air_term_args(tm), hname, pos, iv, iv_bits, fw_m)
            }
        } else {
            None
        };
        if (!al_truthy(&(tm_ok))) {
            None
        } else {
            xa_air_r3u_chk_blks(blocks, al_wrap((b + 1)), nb, hname, pos, iv, iv_bits, fw_m, add_m, ucnt_m, nth(0, r), nth(1, r), nth(2, r))
        }
    }
}

/// Verify every argument at index != `skip-pos` on a `blk-ref` to `hname` never references `iv`, `iv-bits`, or `fw-m`.
// local
fn xa_air_r3u_bref_other_ok(as_: Val, i: i64, skip_pos: i64, iv: Val, iv_bits: Val, fw_m: Val) -> Val {
    if as_.is_none() {
        true
    } else if (i == skip_pos) {
        xa_air_r3u_bref_other_ok(tail(as_), al_wrap((i + 1)), skip_pos, iv, iv_bits, fw_m)
    } else {
        let a = head(as_);
        if (al_eq(xa_air_v_op_tag(a), sym("var")) &&
            al_truthy(&({
                let v = xa_air_v_op_arg1(a);
                ((v == iv) || ((v == iv_bits) || fw_m.contains_key(v)))
            }))) {
            None
        } else {
            xa_air_r3u_bref_other_ok(tail(as_), al_wrap((i + 1)), skip_pos, iv, iv_bits, fw_m)
        }
    }
}

// local
fn xa_air_r3u_term_ok(ops: Val, hname: Val, pos: i64, iv: Val, iv_bits: Val, fw_m: Val) -> Val {
    if ops.is_none() {
        true
    } else {
        let o = head(ops);
        let tg = xa_air_v_op_tag(o);
        if al_eq(tg, sym("var")) {
            let v = xa_air_v_op_arg1(o);
            if ((v == iv) || (v == iv_bits) || fw_m.contains_key(v)) {
                None
            } else {
                xa_air_r3u_term_ok(tail(ops), hname, pos, iv, iv_bits, fw_m)
            }
        } else if al_eq(tg, sym("blk-ref")) {
            if (xa_air_v_op_arg1(o).to_string() == hname) {
                if al_truthy(&(xa_air_r3u_bref_other_ok(nth(2, o), 0, pos, iv, iv_bits, fw_m))) {
                    xa_air_r3u_term_ok(tail(ops), hname, pos, iv, iv_bits, fw_m)
                } else {
                    None
                }
            } else if (al_truthy(&(xa_air_r2u_no_esc_ops(nth(2, o), map_put(map_put(HashMap::new(), iv, true), iv_bits, true)))) &&
                al_truthy(&(xa_air_r2u_no_esc_ops(nth(2, o), fw_m)))) {
                xa_air_r3u_term_ok(tail(ops), hname, pos, iv, iv_bits, fw_m)
            } else {
                None
            }
        } else if al_eq(tg, sym("sw-arm")) {
            xa_air_r3u_term_ok(cons(nth(2, o), tail(ops)), hname, pos, iv, iv_bits, fw_m)
        } else {
            xa_air_r3u_term_ok(tail(ops), hname, pos, iv, iv_bits, fw_m)
        }
    }
}

// local
fn xa_air_r3u_chk_offs(blocks: Vec<Val>, b: i64, nb: i64, off_m: Val, off_sar_m: Val) -> Val {
    if (b >= nb) {
        off_sar_m
    } else {
        let blk = al_vec_ref(blocks, b);
        let iv0 = xa_air_blk_insts(blk);
        let tm = xa_air_blk_term(blk);
        let tm_ok = (if tm.is_none() { true } else { xa_air_r2u_no_esc_ops(xa_air_term_args(tm), off_m) });
        if (!al_truthy(&(tm_ok))) {
            None
        } else {
            let r = xa_air_r3u_co_insts(iv0, 0, iv0.len(), off_m, off_sar_m);
            if r.is_none() {
                None
            } else {
                xa_air_r3u_chk_offs(blocks, al_wrap((b + 1)), nb, off_m, r)
            }
        }
    }
}

// local
fn xa_air_r3u_co_insts(insts: Vec<Val>, i: i64, n: i64, off_m: Val, off_sar_m: Val) -> Val {
    if (i >= n) {
        off_sar_m
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let ds = xa_air_inst_dsts(ins);
        let uses_o = (!(al_truthy(&(xa_air_r2u_no_esc_ops(as_, off_m)))));
        if (!al_truthy(&(uses_o))) {
            xa_air_r3u_co_insts(insts, al_wrap((i + 1)), n, off_m, off_sar_m)
        } else if ((op == "l.sar") &&
            pairp(ds) &&
            tail(ds).is_none() &&
            xa_air_inst_facts(ins).is_none() &&
            xa_air_inst_attrs(ins).is_none() &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            off_m.contains_key(xa_air_v_op_arg1(nth(0, as_))) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == 3)) {
            xa_air_r3u_co_insts(insts, al_wrap((i + 1)), n, off_m, map_put(off_sar_m, xa_air_v_dst_name(head(ds)), xa_air_v_op_arg1(nth(0, as_))))
        } else {
            None
        }
    }
}

// local
fn xa_air_r3u_rw_insts(insts: Vec<Val>, i: i64, n: i64, iv_bits: Val, iv_u: Val, fw_m: Val, add_m: Val, sar_m: Val, off_m: Val, off_sar_m: Val, cmp_m: Val, acc: Val) -> Val {
    if (i >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let ins = al_vec_ref(insts, i);
        let ds = xa_air_inst_dsts(ins);
        let one = (pairp(ds) && tail(ds).is_none());
        let dn = (if al_truthy(&(one)) { xa_air_v_dst_name(head(ds)) } else { "" });
        if ((dn == iv_bits) ||
            fw_m.contains_key(dn) ||
            sar_m.contains_key(dn) ||
            off_sar_m.contains_key(dn)) {
            xa_air_r3u_rw_insts(insts, al_wrap((i + 1)), n, iv_bits, iv_u, fw_m, add_m, sar_m, off_m, off_sar_m, cmp_m, acc)
        } else if add_m.contains_key(dn) {
            let ni = xa_air_mk_inst(
                ds,
                "l.add",
                vec![vec![sym("var"), iv_u], vec![sym("imm-i"), add_m.get(dn)]],
                None,
                xa_air_inst_src(ins),
                None
            );
            xa_air_r3u_rw_insts(insts, al_wrap((i + 1)), n, iv_bits, iv_u, fw_m, add_m, sar_m, off_m, off_sar_m, cmp_m, cons(ni, acc))
        } else if off_m.contains_key(dn) {
            let k = off_m.get(dn);
            let ni = if al_eq(k, sym("dbl")) {
                xa_air_mk_inst(
                    ds,
                    "l.add",
                    vec![vec![sym("var"), iv_u], vec![sym("var"), iv_u]],
                    None,
                    xa_air_inst_src(ins),
                    None
                )
            } else {
                xa_air_mk_inst(
                    ds,
                    head(k),
                    vec![vec![sym("var"), iv_u], vec![sym("imm-i"), tail(k)]],
                    None,
                    xa_air_inst_src(ins),
                    None
                )
            };
            xa_air_r3u_rw_insts(insts, al_wrap((i + 1)), n, iv_bits, iv_u, fw_m, add_m, sar_m, off_m, off_sar_m, cmp_m, cons(ni, acc))
        } else if cmp_m.contains_key(dn) {
            let c = cmp_m.get(dn);
            let ni = xa_air_mk_inst(
                ds,
                head(c),
                vec![vec![sym("var"), iv_u], vec![sym("imm-i"), tail(c)]],
                None,
                xa_air_inst_src(ins),
                None
            );
            xa_air_r3u_rw_insts(insts, al_wrap((i + 1)), n, iv_bits, iv_u, fw_m, add_m, sar_m, off_m, off_sar_m, cmp_m, cons(ni, acc))
        } else {
            xa_air_r3u_rw_insts(insts, al_wrap((i + 1)), n, iv_bits, iv_u, fw_m, add_m, sar_m, off_m, off_sar_m, cmp_m, cons(ins, acc))
        }
    }
}

// local
fn xa_air_r3u_rw_term(tm: Val, hname: Val, pos: i64, b: i64, ext_m: Val, fw_m: Val) -> Val {
    if tm.is_none() {
        tm
    } else {
        xa_air_mk_term(
            xa_air_term_op(tm),
            xa_air_r3u_rw_tops(xa_air_term_args(tm), hname, pos, b, ext_m, fw_m, None),
            xa_air_term_src(tm),
            xa_air_term_attrs(tm)
        )
    }
}

// local
fn xa_air_r3u_rw_bref(o: Val, hname: Val, pos: i64, b: i64, ext_m: Val, fw_m: Val) -> Val {
    if (al_eq(xa_air_v_op_tag(o), sym("blk-ref")) && (xa_air_v_op_arg1(o).to_string() == hname)) {
        let as_ = nth(2, o);
        let a = nth(pos, as_);
        let na = (if ext_m.contains_key(b) { vec![sym("imm-i"), ext_m.get(b)] } else { (if (al_eq(xa_air_v_op_tag(a), sym("var")) && fw_m.contains_key(xa_air_v_op_arg1(a))) { vec![sym("var"), fw_m.get(xa_air_v_op_arg1(a))] } else { a }) });
        vec![sym("blk-ref"), xa_air_v_op_arg1(o), xa_air_uiv_set_nth(as_, pos, na, None)]
    } else {
        o
    }
}

// local
fn xa_air_r3u_rw_tops(ops: Val, hname: Val, pos: i64, b: i64, ext_m: Val, fw_m: Val, acc: Val) -> Val {
    if ops.is_none() {
        reverse(acc)
    } else {
        let o = head(ops);
        let tg = xa_air_v_op_tag(o);
        let no = (if al_eq(tg, sym("blk-ref")) { xa_air_r3u_rw_bref(o, hname, pos, b, ext_m, fw_m) } else { (if al_eq(tg, sym("sw-arm")) { vec![sym("sw-arm"), nth(1, o), xa_air_r3u_rw_bref(nth(2, o), hname, pos, b, ext_m, fw_m)] } else { o }) });
        xa_air_r3u_rw_tops(tail(ops), hname, pos, b, ext_m, fw_m, cons(no, acc))
    }
}

// local
fn xa_air_r3u_build_sm(ks: Val, iv_u: Val, off_sar_m: Val, sm: Val) -> Val {
    if ks.is_none() {
        sm
    } else {
        xa_air_r3u_build_sm(tail(ks), iv_u, off_sar_m, map_put(sm, head(ks), vec![sym("var"), (if off_sar_m.is_none() { iv_u } else { off_sar_m.get(head(ks)) })]))
    }
}

/// Returns nil if the same predecessor block `pb` carries two conflicting external init constants.
// local
fn xa_air_r3u_put_pairs(ps: Val, m: Val) -> Val {
    if ps.is_none() {
        m
    } else {
        let pb = head(head(ps));
        let kv = tail(head(ps));
        if (m.contains_key(pb) && (!(m.get(pb) == kv))) {
            None
        } else {
            xa_air_r3u_put_pairs(tail(ps), map_put(m, pb, kv))
        }
    }
}

// local
fn xa_air_r3u_rw_blks(blocks: Vec<Val>, b: i64, nb: i64, hbid: i64, hname: Val, pos: i64, iv_bits: Val, iv_u: Val, ext_m: Val, fw_m: Val, add_m: Val, sar_m: Val, off_m: Val, off_sar_m: Val, cmp_m: Val, acc: Val) -> Val {
    if (b >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let blk = al_vec_ref(blocks, b);
        let nps = if (b == hbid) {
            xa_air_uiv_set_nth(xa_air_blk_params(blk), pos, vec![iv_u, "i64", None], None)
        } else {
            xa_air_blk_params(blk)
        };
        let nis = xa_air_r3u_rw_insts(xa_air_blk_insts(blk), 0, xa_air_blk_insts(blk).len(), iv_bits, iv_u, fw_m, add_m, sar_m, off_m, off_sar_m, cmp_m, None);
        let ntm = xa_air_r3u_rw_term(xa_air_blk_term(blk), hname, pos, b, ext_m, fw_m);
        xa_air_r3u_rw_blks(blocks, al_wrap((b + 1)), nb, hbid, hname, pos, iv_bits, iv_u, ext_m, fw_m, add_m, sar_m, off_m, off_sar_m, cmp_m, cons(xa_air_mk_blk(b, xa_air_blk_name(blk), nps, nis, ntm, xa_air_blk_attrs(blk)), acc))
    }
}

// local
fn xa_air_r3u_try_param(fn_: Val, blocks: Vec<Val>, hbid: i64, pos: i64, idom: Val, blkidx: Val, vt: Val, def_m: Val, ucnt_m: Val) -> Val {
    let nb = blocks.len();
    let hblk = al_vec_ref(blocks, hbid);
    let hname = xa_air_blk_name(hblk).to_string();
    let p = nth(pos, xa_air_blk_params(hblk));
    let iv = xa_air_v_param_name(p);
    let iv_fs = xa_air_v_param_facts(p);
    if (!((xa_air_v_param_type(p).to_string() == "val") &&
        al_truthy(&(xa_air_v_has_fact_p(iv_fs, "fix"))))) {
        None
    } else {
        let iv_bits = xa_air_uiv_find_vbits(xa_air_blk_insts(hblk), 0, xa_air_blk_insts(hblk).len(), iv);
        if (iv_bits.is_none() ||
            (!(al_truthy(&(xa_air_r3u_hdr_bound_ok(hblk, iv_bits, hbid, blocks, blkidx, idom, nb)))))) {
            None
        } else {
            let eds = xa_air_uiv_in_edges(blocks, 0, nb, hname, pos, None);
            let pe = if (xa_list_len(eds) >= 2) {
                xa_air_r3u_part_edges(eds, hbid, idom, nb, def_m, vt, None, None)
            } else {
                None
            };
            if pe.is_none() {
                None
            } else {
                let ext_m0 = xa_air_r3u_put_pairs(head(pe), HashMap::new());
                let bm = if ext_m0.is_none() {
                    None
                } else {
                    xa_air_r3u_match_backs(tail(pe), iv_bits, def_m, ucnt_m, HashMap::new(), HashMap::new())
                };
                if bm.is_none() {
                    None
                } else {
                    let fw_m = head(bm);
                    let add_m = tail(bm);
                    let cr = xa_air_r3u_chk_blks(blocks, 0, nb, hname, pos, iv, iv_bits, fw_m, add_m, ucnt_m, HashMap::new(), HashMap::new(), HashMap::new());
                    if cr.is_none() {
                        None
                    } else {
                        let sar_m = nth(0, cr);
                        let off_m = nth(1, cr);
                        let cmp_m = nth(2, cr);
                        let off_sar_m = if (off_m.len() == 0) {
                            HashMap::new()
                        } else {
                            xa_air_r3u_chk_offs(blocks, 0, nb, off_m, HashMap::new())
                        };
                        if (off_sar_m.is_none() ||
                            (!(off_sar_m.len() == off_m.len())) ||
                            ((sar_m.len() == 0) && (off_m.len() == 0))) {
                            None
                        } else {
                            let kill_m = xa_air_r2m_merge_map(
                                map_keys(off_m),
                                off_m,
                                xa_air_r2m_merge_map(
                                    map_keys(add_m),
                                    add_m,
                                    xa_air_r2m_merge_map(
                                        map_keys(off_sar_m),
                                        off_sar_m,
                                        xa_air_r2m_merge_map(
                                            map_keys(sar_m),
                                            sar_m,
                                            xa_air_r2m_merge_map(
                                                map_keys(fw_m),
                                                fw_m,
                                                map_put(map_put(HashMap::new(), iv, true), iv_bits, true)
                                            )
                                        )
                                    )
                                )
                            );
                            if (!(al_truthy(&(xa_air_r2u_facts_clean_p(fn_, blocks, kill_m))))) {
                                None
                            } else {
                                let iv_u = xa_air_opt_loop_fresh_blk(concat("_r3u_", iv), "", hbid, vt, HashMap::new());
                                let ext_m = ext_m0;
                                let b1 = xa_air_r3u_rw_blks(blocks, 0, nb, hbid, hname, pos, iv_bits, iv_u, ext_m, fw_m, add_m, sar_m, off_m, off_sar_m, cmp_m, None);
                                let sm0 = xa_air_r3u_build_sm(map_keys(sar_m), iv_u, None, HashMap::new());
                                let sm = xa_air_r3u_build_sm(map_keys(off_sar_m), iv_u, off_sar_m, sm0);
                                let b2 = (if (sm.len() == 0) { b1 } else { xa_air_opt_apply_subst_blks(b1, 0, nb, sm, None) });
                                xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn_, b2))
                            }
                        }
                    }
                }
            }
        }
    }
}

// local
fn xa_air_r3u_scan_ps(fn_: Val, blocks: Vec<Val>, hbid: i64, p: i64, np: i64, idom: Val, blkidx: Val, vt: Val, def_m: Val, ucnt_m: Val) -> Val {
    if (p >= np) {
        None
    } else {
        let r = xa_air_r3u_try_param(fn_, blocks, hbid, p, idom, blkidx, vt, def_m, ucnt_m);
        if (!r.is_none()) {
            r
        } else {
            xa_air_r3u_scan_ps(fn_, blocks, hbid, al_wrap((p + 1)), np, idom, blkidx, vt, def_m, ucnt_m)
        }
    }
}

// local
fn xa_air_r3u_scan_blks(fn_: Val, blocks: Vec<Val>, b: i64, nb: i64, idom: Val, blkidx: Val, vt: Val, inst_tgts: Val, def_m: Val, ucnt_m: Val) -> Val {
    if (b >= nb) {
        fn_
    } else {
        let blk = al_vec_ref(blocks, b);
        let at = xa_air_blk_attrs(blk);
        if (al_truthy(&(xa_air_v_has_attr_p(at, "loop-header"))) &&
            (!(al_truthy(&(xa_air_v_has_attr_p(at, "handler"))))) &&
            (!inst_tgts.contains_key(xa_air_blk_name(blk).to_string()))) {
            let r = xa_air_r3u_scan_ps(fn_, blocks, b, 0, xa_list_len(xa_air_blk_params(blk)), idom, blkidx, vt, def_m, ucnt_m);
            if (!r.is_none()) {
                r
            } else {
                xa_air_r3u_scan_blks(fn_, blocks, al_wrap((b + 1)), nb, idom, blkidx, vt, inst_tgts, def_m, ucnt_m)
            }
        } else {
            xa_air_r3u_scan_blks(fn_, blocks, al_wrap((b + 1)), nb, idom, blkidx, vt, inst_tgts, def_m, ucnt_m)
        }
    }
}

// local
fn xa_air_r3u_rounds(fn_: Val, rem: i64) -> Val {
    if (rem <= 0) {
        fn_
    } else {
        let blocks = xa_air_fn_blocks(fn_);
        let nb = blocks.len();
        if (nb < 3) {
            fn_
        } else {
            let bi = xa_air_fn_blkidx(fn_);
            let vt = xa_air_fn_valtbl(fn_);
            let idom = nth(2, xa_air_opt_blks_pri(blocks, bi));
            let it = xa_air_dbp_inst_tgts_blks(blocks, 0, nb, HashMap::new());
            let sc = xa_air_r1_scan_blks(blocks, 0, nb, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new());
            let ur = xa_air_r1_ucnt_blks(blocks, 0, nb, HashMap::new(), HashMap::new());
            let fn1 = xa_air_r3u_scan_blks(fn_, blocks, 1, nb, idom, bi, vt, it, nth(0, sc), head(ur));
            if al_eq(fn1, fn_) {
                fn_
            } else {
                xa_air_r3u_rounds(fn1, al_wrap((rem - 1)))
            }
        }
    }
}

/// Public R3-W1A entry: post-splice multi-backedge constant-bounded tagged-IV unboxer.
pub fn xa_air_opt_r3_unbox_cbound_iv_fn(fn_: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) {
        fn_
    } else {
        xa_air_r3u_rounds(fn_, 4)
    }
}

/// Nearest Common Dominator (NCA) of blocks `a` and `b` in dominator tree `idom`.
// local
fn xa_air_r3sd_dom_anc(x: i64, idom: Val, m: Val, fuel: i64) -> Val {
    if ((x < 0) || (fuel <= 0)) {
        m
    } else {
        let p = idom.get(x);
        if (p.is_none() || (p == x)) {
            map_put(m, x, true)
        } else {
            xa_air_r3sd_dom_anc(p, idom, map_put(m, x, true), al_wrap((fuel - 1)))
        }
    }
}

// local
fn xa_air_r3sd_climb(y: i64, idom: Val, am: Val, fuel: i64) -> Val {
    if ((y < 0) || (fuel <= 0)) {
        -1
    } else if am.contains_key(y) {
        y
    } else {
        let p = idom.get(y);
        if (p.is_none() || (p == y)) {
            -1
        } else {
            xa_air_r3sd_climb(p, idom, am, al_wrap((fuel - 1)))
        }
    }
}

// local
fn xa_air_r3sd_nca(a: i64, b: i64, idom: Val) -> i64 {
    if (a == b) {
        a
    } else if ((a < 0) || (b < 0)) {
        -1
    } else {
        xa_air_r3sd_climb(b, idom, xa_air_r3sd_dom_anc(a, idom, HashMap::new(), 64), 64)
    }
}

// local
fn xa_air_r3sd_mark_ops(ops: Val, b: i64, idom: Val, um: Val) -> Val {
    if ops.is_none() {
        um
    } else {
        let o = head(ops);
        let tg = xa_air_v_op_tag(o);
        if al_eq(tg, sym("var")) {
            let v = xa_air_v_op_arg1(o);
            let cur = um.get(v);
            let nv = (if cur.is_none() { b } else { (if (cur == b) { b } else { xa_air_r3sd_nca(cur, b, idom) }) });
            xa_air_r3sd_mark_ops(tail(ops), b, idom, map_put(um, v, nv))
        } else if al_eq(tg, sym("blk-ref")) {
            xa_air_r3sd_mark_ops(xa_append_fast(nth(2, o), tail(ops)), b, idom, um)
        } else if al_eq(tg, sym("sw-arm")) {
            xa_air_r3sd_mark_ops(cons(nth(2, o), tail(ops)), b, idom, um)
        } else {
            xa_air_r3sd_mark_ops(tail(ops), b, idom, um)
        }
    }
}

// local
fn xa_air_r3sd_ublks(blocks: Vec<Val>, b: i64, nb: i64, idom: Val, um: Val) -> Val {
    if (b >= nb) {
        um
    } else {
        let blk = al_vec_ref(blocks, b);
        let iv = xa_air_blk_insts(blk);
        let tm = xa_air_blk_term(blk);
        let u1 = xa_air_r3sd_uinsts(iv, 0, iv.len(), b, idom, um);
        let u2 = (if tm.is_none() { u1 } else { xa_air_r3sd_mark_ops(xa_air_term_args(tm), b, idom, u1) });
        xa_air_r3sd_ublks(blocks, al_wrap((b + 1)), nb, idom, u2)
    }
}

/// Mark every SSA var referenced in a pinned op's operands or `imm-fact` payload as un-sinkable (`-1`).
// local
fn xa_air_r3sd_pin_fact(stk: Val, um: Val) -> Val {
    if stk.is_none() {
        um
    } else {
        let x = head(stk);
        let tl = tail(stk);
        if pairp(x) {
            xa_air_r3sd_pin_fact(cons(head(x), cons(tail(x), tl)), um)
        } else if stringp(x) {
            xa_air_r3sd_pin_fact(tl, map_put(um, x, -1))
        } else if symbolp(x) {
            xa_air_r3sd_pin_fact(tl, map_put(um, x.to_string(), -1))
        } else {
            xa_air_r3sd_pin_fact(tl, um)
        }
    }
}

/// Mark all operands of a pinned instruction (`h.refine`) as un-sinkable (`-1`) so defs never sink past it.
// local
fn xa_air_r3sd_pin_ops(ops: Val, um: Val) -> Val {
    if ops.is_none() {
        um
    } else {
        let o = head(ops);
        let tg = xa_air_v_op_tag(o);
        if al_eq(tg, sym("var")) {
            xa_air_r3sd_pin_ops(tail(ops), map_put(um, xa_air_v_op_arg1(o), -1))
        } else if al_eq(tg, sym("imm-fact")) {
            xa_air_r3sd_pin_ops(tail(ops), xa_air_r3sd_pin_fact(vec![xa_air_v_op_arg1(o)], um))
        } else {
            xa_air_r3sd_pin_ops(tail(ops), um)
        }
    }
}

// local
fn xa_air_r3sd_uinsts(iv: Vec<Val>, i: i64, n: i64, b: i64, idom: Val, um: Val) -> Val {
    if (i >= n) {
        um
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let info = xa_air_op_info(op);
        let pinned = ((op == "h.refine") || ((!info.is_none()) && (!((nth(5, info) & 4) == 0))));
        let u1 = if al_truthy(&(pinned)) {
            xa_air_r3sd_pin_ops(xa_air_inst_args(ins), um)
        } else {
            xa_air_r3sd_mark_ops(xa_air_inst_args(ins), b, idom, um)
        };
        xa_air_r3sd_uinsts(iv, al_wrap((i + 1)), n, b, idom, u1)
    }
}

// local
fn xa_air_r3sd_path_ok(cur: i64, src: i64, blocks: Val, idom: Val, inst_tgts: Val, fuel: i64) -> Val {
    if (cur == src) {
        true
    } else if ((cur <= 0) || (fuel <= 0)) {
        None
    } else {
        let blk = al_vec_ref(blocks, cur);
        let at = xa_air_blk_attrs(blk);
        if (al_truthy(&(xa_air_v_has_attr_p(at, "loop-header"))) ||
            al_truthy(&(xa_air_v_has_attr_p(at, "handler"))) ||
            inst_tgts.contains_key(xa_air_blk_name(blk).to_string())) {
            None
        } else {
            let p = idom.get(cur);
            if (p.is_none() || (p == cur)) {
                None
            } else {
                xa_air_r3sd_path_ok(p, src, blocks, idom, inst_tgts, al_wrap((fuel - 1)))
            }
        }
    }
}

/// True when operand list `ops` references any variable present in map `m`.
pub fn xa_air_r3sd_ops_in_p(ops: Val, m: Val) -> Val {
    if ops.is_none() {
        None
    } else if (al_eq(xa_air_v_op_tag(head(ops)), sym("var")) && m.contains_key(xa_air_v_op_arg1(head(ops)))) {
        true
    } else {
        xa_air_r3sd_ops_in_p(tail(ops), m)
    }
}

/// Mark any block parameter of type `ptr` into `m`.
// local
fn xa_air_r3sd_raw_ps(ps: Val, m: Val) -> Val {
    if ps.is_none() {
        m
    } else {
        let p = head(ps);
        xa_air_r3sd_raw_ps(tail(ps), if (xa_air_v_param_type(p).to_string() == "ptr") {
            map_put(m, xa_air_v_param_name(p), true)
        } else {
            m
        })
    }
}

/// Mark dsts of `iv[i..n)` that are `ptr`, `l.val.bits` of a non-fixnum `val`, or `i64` derived from `m`.
// local
fn xa_air_r3sd_raw_is(iv: Vec<Val>, i: i64, n: i64, vt: Val, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let ds = xa_air_inst_dsts(ins);
        let as_ = xa_air_inst_args(ins);
        let one = (pairp(ds) && tail(ds).is_none());
        let dn = (if al_truthy(&(one)) { xa_air_v_dst_name(head(ds)) } else { None });
        let dty = (if al_truthy(&(one)) { xa_air_v_dst_type(head(ds)).to_string() } else { "" });
        let bad = if al_truthy(&(one)) {
            if (dty == "ptr") {
                true
            } else {
                if ((op == "l.val.bits") &&
                        (!(pairp(as_) &&
                            al_eq(xa_air_v_op_tag(head(as_)), sym("var")) &&
                            al_truthy(&(xa_air_opt_licm_tag_p(xa_air_v_val_facts(xa_air_v_op_arg1(head(as_)), vt), "fix")))))) {
                    true
                } else {
                    (if (dty == "i64") { xa_air_r3sd_ops_in_p(as_, m) } else { None })
                }
            }
        } else {
            None
        };
        xa_air_r3sd_raw_is(iv, al_wrap((i + 1)), n, vt, (if al_truthy(&(bad)) { map_put(m, dn, true) } else { m }))
    }
}

/// Collect variables holding raw heap pointers or non-fixnum `l.val.bits` (never sink their consumers across safepoints).
pub fn xa_air_r3sd_raw_blks(rpo: Val, blocks: Vec<Val>, vt: Val, m: Val) -> Val {
    if rpo.is_none() {
        m
    } else {
        let blk = al_vec_ref(blocks, head(rpo));
        let m1 = xa_air_r3sd_raw_ps(xa_air_blk_params(blk), m);
        let iv = xa_air_blk_insts(blk);
        xa_air_r3sd_raw_blks(tail(rpo), blocks, vt, xa_air_r3sd_raw_is(iv, 0, iv.len(), vt, m1))
    }
}

// local
fn xa_air_r3sd_scan_blk(iv: Vec<Val>, i: i64, n: i64, src: i64, blocks: Val, idom: Val, inst_tgts: Val, um: Val, frefs: Val, raw_m: Val, kept: Val, moved_m: Val) -> Val {
    if (i >= n) {
        cons(xa_air_list_to_vec(reverse(kept)), moved_m)
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let ds = xa_air_inst_dsts(ins);
        let one = (pairp(ds) && tail(ds).is_none());
        let dn = (if al_truthy(&(one)) { xa_air_v_dst_name(head(ds)) } else { "" });
        let dty = (if al_truthy(&(one)) { xa_air_v_dst_type(head(ds)).to_string() } else { "" });
        let tgt = (if al_truthy(&(one)) { um.get(dn) } else { None });
        let ok = if al_truthy(&(one)) {
            if (!tgt.is_none()) {
                if (tgt >= 0) {
                    if (!(tgt == src)) {
                        if al_truthy(&(xa_air_r2ss_pure_sink_p(op, dty))) {
                            if xa_air_inst_facts(ins).is_none() {
                                if xa_air_inst_attrs(ins).is_none() {
                                    if (!frefs.contains_key(dn)) {
                                        if (!(al_truthy(&(xa_air_r1_blk_pinned_uses_p(blocks, tgt, dn))))) {
                                            if (!(al_truthy(&(xa_air_r3sd_ops_in_p(xa_air_inst_args(ins), raw_m))))) {
                                                xa_air_r3sd_path_ok(tgt, src, blocks, idom, inst_tgts, 16)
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
        if al_truthy(&(ok)) {
            xa_air_r3sd_scan_blk(iv, al_wrap((i + 1)), n, src, blocks, idom, inst_tgts, um, frefs, raw_m, kept, map_put(moved_m, tgt, cons(ins, moved_m.get(tgt))))
        } else {
            xa_air_r3sd_scan_blk(iv, al_wrap((i + 1)), n, src, blocks, idom, inst_tgts, um, frefs, raw_m, cons(ins, kept), moved_m)
        }
    }
}

// local
fn xa_air_r3sd_pass(rpo: Val, blocks: Vec<Val>, idom: Val, inst_tgts: Val, um: Val, frefs: Val, raw_m: Val, strip_m: Val, moved_m: Val, chg: Val) -> Val {
    if rpo.is_none() {
        vec![strip_m, moved_m, chg]
    } else {
        let b = head(rpo);
        let blk = al_vec_ref(blocks, b);
        let at = xa_air_blk_attrs(blk);
        if (al_truthy(&(xa_air_v_has_attr_p(at, "handler"))) ||
            inst_tgts.contains_key(xa_air_blk_name(blk).to_string())) {
            xa_air_r3sd_pass(tail(rpo), blocks, idom, inst_tgts, um, frefs, raw_m, strip_m, moved_m, chg)
        } else {
            let iv = xa_air_blk_insts(blk);
            let r = xa_air_r3sd_scan_blk(iv, 0, iv.len(), b, blocks, idom, inst_tgts, um, frefs, raw_m, None, moved_m);
            let bchg = (!(head(r).len() == iv.len()));
            xa_air_r3sd_pass(tail(rpo), blocks, idom, inst_tgts, um, frefs, raw_m, (if al_truthy(&(bchg)) { map_put(strip_m, b, head(r)) } else { strip_m }), tail(r), (if al_truthy(&(chg)) { chg } else { bchg }))
        }
    }
}

/// True when no block in `blocks[b..nb)` contains an arena/catch region op (prevents sinking across `h.arena.exit`).
// local
fn xa_air_r3sd_no_reg_blks(blocks: Vec<Val>, b: i64, nb: i64) -> Val {
    if (b >= nb) {
        true
    } else {
        let iv = xa_air_blk_insts(al_vec_ref(blocks, b));
        if al_truthy(&(xa_air_r2rl_no_reg_p(iv, 0, iv.len()))) {
            xa_air_r3sd_no_reg_blks(blocks, al_wrap((b + 1)), nb)
        } else {
            None
        }
    }
}

// local
fn xa_air_r3sd_rebuild(blocks: Vec<Val>, b: i64, nb: i64, strip_m: Val, moved_m: Val, acc: Val) -> Val {
    if (b >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let blk = al_vec_ref(blocks, b);
        let iv0 = (if strip_m.contains_key(b) { strip_m.get(b) } else { xa_air_blk_insts(blk) });
        let mv = moved_m.get(b);
        let iv1 = (if mv.is_none() { iv0 } else { xa_air_r1_prepend_vec(reverse(mv), iv0, 0, iv0.len(), None) });
        let nbk = if ((!strip_m.contains_key(b)) && mv.is_none()) {
            blk
        } else {
            xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                iv1,
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            )
        };
        xa_air_r3sd_rebuild(blocks, al_wrap((b + 1)), nb, strip_m, moved_m, cons(nbk, acc))
    }
}

/// Public R3-W1B entry (3 rounds in RPO order so chains `a -> b -> c` sink in exact topological dominance order!).
// local
fn xa_air_r3sd_rounds(fn_: Val, rem: i64) -> Val {
    if (rem <= 0) {
        fn_
    } else {
        let blocks = xa_air_fn_blocks(fn_);
        let nb = blocks.len();
        if (nb < 3) {
            fn_
        } else {
            let bi = xa_air_fn_blkidx(fn_);
            let pri = xa_air_opt_blks_pri(blocks, bi);
            let rpo = nth(1, pri);
            let idom = nth(2, pri);
            if (!(xa_list_len(rpo) == nb)) {
                fn_
            } else {
                let it = xa_air_dbp_inst_tgts_blks(blocks, 0, nb, HashMap::new());
                let um = xa_air_r3sd_ublks(blocks, 0, nb, idom, HashMap::new());
                let frefs = xa_air_uiv_fact_refs(
                    fn_,
                    blocks,
                    0,
                    nb,
                    xa_air_dbp_mark_pfacts(xa_air_fn_params(fn_), HashMap::new())
                );
                let raw_m = xa_air_r3sd_raw_blks(rpo, blocks, xa_air_fn_valtbl(fn_), HashMap::new());
                let pr = xa_air_r3sd_pass(rpo, blocks, idom, it, um, frefs, raw_m, HashMap::new(), HashMap::new(), None);
                if (!(al_truthy(&(nth(2, pr))))) {
                    fn_
                } else {
                    xa_air_r3sd_rounds(xa_air_opt_rebuild_fn(fn_, xa_air_r3sd_rebuild(blocks, 0, nb, nth(0, pr), nth(1, pr), None)), al_wrap((rem - 1)))
                }
            }
        }
    }
}

// local
fn xa_air_r3ol_tiny_latch_p(blk: Val, blocks: Val, blkidx: Val) -> Val {
    let tm = xa_air_blk_term(blk);
    let at = xa_air_blk_attrs(blk);
    if xa_air_blk_params(blk).is_none() {
        if (xa_air_blk_insts(blk).len() <= 2) {
            if (!(al_truthy(&(xa_air_v_has_attr_p(at, "handler"))))) {
                if (!(al_truthy(&(xa_air_v_has_attr_p(at, "loop-header"))))) {
                    if (!tm.is_none()) {
                        if (xa_air_term_op(tm).to_string() == "jump") {
                            {
                                let as_ = xa_air_term_args(tm);
                                let tid = if (pairp(as_) && al_eq(xa_air_v_op_tag(head(as_)), sym("blk-ref"))) {
                                    blkidx.get(xa_air_v_op_arg1(head(as_)).to_string())
                                } else {
                                    None
                                };
                                if (!tid.is_none()) {
                                    xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, tid)), "loop-header")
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
}

// local
fn xa_air_r3ol_find(blocks: Vec<Val>, b: i64, nb: i64, blkidx: Val, pred_cnt: Val) -> Val {
    if (b >= nb) {
        None
    } else {
        let blk = al_vec_ref(blocks, b);
        let tm = xa_air_blk_term(blk);
        if (tm.is_none() || (!(xa_air_term_op(tm).to_string() == "br"))) {
            xa_air_r3ol_find(blocks, al_wrap((b + 1)), nb, blkidx, pred_cnt)
        } else {
            let tas = xa_air_term_args(tm);
            let tid = if ((xa_list_len(tas) >= 3) && al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref"))) {
                blkidx.get((xa_air_v_op_arg1(nth(1, tas))).to_string())
            } else {
                None
            };
            let fid = if ((xa_list_len(tas) >= 3) && al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref"))) {
                blkidx.get((xa_air_v_op_arg1(nth(2, tas))).to_string())
            } else {
                None
            };
            if ((!tid.is_none()) &&
                (!fid.is_none()) &&
                (!(fid == al_wrap((b + 1)))) &&
                (fid > 0) &&
                (pred_cnt.get(fid) == 1) &&
                al_truthy(&(xa_air_r3ol_tiny_latch_p(al_vec_ref(blocks, fid), blocks, blkidx))) &&
                (!(al_truthy(&(xa_air_r3ol_tiny_latch_p(al_vec_ref(blocks, tid), blocks, blkidx)))))) {
                cons(b, fid)
            } else {
                xa_air_r3ol_find(blocks, al_wrap((b + 1)), nb, blkidx, pred_cnt)
            }
        }
    }
}

// local
fn xa_air_r3ol_reorder(blocks: Vec<Val>, i: i64, nb: i64, after: i64, mv: i64, acc: Val) -> Val {
    if (i >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else if (i == mv) {
        xa_air_r3ol_reorder(blocks, al_wrap((i + 1)), nb, after, mv, acc)
    } else if (i == after) {
        xa_air_r3ol_reorder(blocks, al_wrap((i + 1)), nb, after, mv, cons(al_vec_ref(blocks, mv), cons(al_vec_ref(blocks, i), acc)))
    } else {
        xa_air_r3ol_reorder(blocks, al_wrap((i + 1)), nb, after, mv, cons(al_vec_ref(blocks, i), acc))
    }
}

pub fn xa_air_opt_r3_order_latch_fn(fn_: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) {
        fn_
    } else {
        let blocks = xa_air_fn_blocks(fn_);
        let nb = blocks.len();
        if (nb < 4) {
            fn_
        } else {
            let bi = xa_air_fn_blkidx(fn_);
            let pc = xa_air_opt_l_dp_pred_counts(blocks, 0, nb, bi, HashMap::new());
            let hit = xa_air_r3ol_find(blocks, 1, nb, bi, pc);
            if hit.is_none() {
                fn_
            } else {
                xa_air_opt_rebuild_fn(fn_, xa_air_r3ol_reorder(blocks, 0, nb, head(hit), tail(hit), None))
            }
        }
    }
}

/// Collect compiler-generated PTW fast twins `<base>__pwf` in `fns`: a function `nm` is verified as a compiler-generated
/// PTW twin ONLY when either (a) it carries `(ipa-owner base)` or (b) the same module `fns` defines the matching wrapper
/// `base` whose entry block 0 is the compiler-reserved `ptw_sb` stub tailcalling `nm`. User functions named `*__pwf`
/// never have a matching `ptw_sb` wrapper, so name collisions are impossible.
// local
fn xa_air_r3_ptw_sb_targets(blks: Vec<Val>, twin_nm: Val) -> Val {
    if (blks.len() < 1) {
        None
    } else {
        let b0 = blks[0];
        let tm = xa_air_blk_term(b0);
        if (xa_air_blk_name(b0).to_string() == "ptw_sb") {
            if (!tm.is_none()) {
                {
                    let top = xa_air_term_op(tm).to_string();
                    let tas = xa_air_term_args(tm);
                    if (((top == "tailcall") || (top == "tailcall.u")) &&
                            pairp(tas) &&
                            al_eq(xa_air_v_op_tag(head(tas)), sym("imm-sym")) &&
                            (xa_air_v_op_arg1(head(tas)).to_string() == twin_nm)) {
                        true
                    } else {
                        xa_air_r3_ptw_blk_tc_p(blks, 1, blks.len(), twin_nm)
                    }
                }
            } else {
                None
            }
        } else {
            None
        }
    }
}

// local
fn xa_air_r3_ptw_blk_tc_p(blks: Vec<Val>, b: i64, nb: i64, twin_nm: Val) -> Val {
    if (b >= nb) {
        None
    } else {
        let tm = xa_air_blk_term(al_vec_ref(blks, b));
        let ok = (
            (!tm.is_none()) &&
            (
                (
                    (xa_air_term_op(tm).to_string() == "tailcall") ||
                    (xa_air_term_op(tm).to_string() == "tailcall.u")
                ) &&
                (
                    pairp(xa_air_term_args(tm)) &&
                    (
                        al_eq(xa_air_v_op_tag(head(xa_air_term_args(tm))), sym("imm-sym")) &&
                        (xa_air_v_op_arg1(head(xa_air_term_args(tm))).to_string() == twin_nm)
                    )
                )
            )
        );
        if al_truthy(&(ok)) {
            true
        } else {
            xa_air_r3_ptw_blk_tc_p(blks, al_wrap((b + 1)), nb, twin_nm)
        }
    }
}

// local
fn xa_air_r3_ptw_wrap_map(fns: Val, acc: Val) -> Val {
    if fns.is_none() {
        acc
    } else {
        let fn_ = head(fns);
        let blks = xa_air_fn_blocks(fn_);
        xa_air_r3_ptw_wrap_map(tail(fns), if ((blks.len() >= 1) && (xa_air_blk_name(blks[0]).to_string() == "ptw_sb")) {
            map_put(acc, xa_air_fn_name(fn_), blks)
        } else {
            acc
        })
    }
}

/// Collect compiler-generated PTW fast twins `<base>__pwf` in `fns`: a function `nm` is admitted ONLY when:
/// 1) it carries verifier-backed module-private visibility (`mod-local` or `closed-world`, non-`entry`, non-`ffi-export`), AND
/// 2) the same module `fns` defines the matching `ptw_sb` wrapper `<base>` tailcalling `nm`.
/// Because `xa-air-ptw-twin-attrs` stamps `mod-local` on every compiler-generated twin (never externally exported),
/// no externally linkable XAO/`--lib` function can spoof visibility even with a crafted `ptw_sb` block.
// local
fn xa_air_r3_ptw_twins_loop(fns: Val, wm: Val, acc: Val) -> Val {
    if fns.is_none() {
        acc
    } else {
        let fn_ = head(fns);
        let nm = xa_air_fn_name(fn_);
        let at = xa_air_fn_attrs(fn_);
        let n = nm.len();
        let vis_ok = if al_truthy(&(al_or(xa_air_v_has_attr_p(at, "mod-local"), || xa_air_v_has_attr_p(at, "closed-world")))) {
            (
                (!(al_truthy(&(xa_air_v_has_attr_p(at, "entry"))))) &&
                (!(al_truthy(&(xa_air_v_has_attr_p(at, "ffi-export")))))
            )
        } else {
            None
        };
        let ok = if al_truthy(&(vis_ok)) {
            if (n > 5) {
                if al_truthy(&(string_eq_at(nm, al_wrap((n - 5)), "__pwf"))) {
                    {
                        let wblks = wm.get((&nm[0..al_wrap((n - 5))] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
                        (if (!wblks.is_none()) { xa_air_r3_ptw_sb_targets(wblks, nm) } else { None })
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
        xa_air_r3_ptw_twins_loop(tail(fns), wm, (if al_truthy(&(ok)) { map_put(acc, nm, true) } else { acc }))
    }
}

pub fn xa_air_r3_ptw_twins_map(fns: Val) -> Val {
    xa_air_r3_ptw_twins_loop(fns, xa_air_r3_ptw_wrap_map(fns, HashMap::new()), HashMap::new())
}

pub fn xa_air_r3ip_pwf_name_p(nm: Val) -> Val {
    let n = nm.len();
    (if (n >= 5) { string_eq_at(nm, al_wrap((n - 5)), "__pwf") } else { None })
}

// local
fn xa_air_r3ip_insts_ok(iv: Vec<Val>, i: i64, n: i64, top: String) -> Val {
    if (i >= n) {
        true
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let info = xa_air_op_info(op);
        let as_ = xa_air_inst_args(ins);
        if (((op == "call.rt") &&
                (i == al_wrap((n - 1))) &&
                (top == "unreachable") &&
                xa_air_inst_dsts(ins).is_none() &&
                (xa_list_len(as_) == 1) &&
                al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) &&
                al_truthy(&({
                    let sn = xa_air_v_op_arg1(head(as_)).to_string();
                    (
                        (sn == "rt_err_i32_rng") ||
                        ((sn == "rt_err_u8_rng") || ((sn == "rt_prim_oob") || (sn == "rt_div_zero")))
                    )
                }))) ||
            ((!info.is_none()) &&
                (!al_truthy(&(xa_air_v_any_call_op_p(op)))) &&
                (!(op == "l.alloc")) &&
                (!(op == "h.alloc")) &&
                ((nth(4, info) & 156) == 0))) {
            xa_air_r3ip_insts_ok(iv, al_wrap((i + 1)), n, top)
        } else {
            None
        }
    }
}

pub fn xa_air_r3ip_blks_ok(blocks: Vec<Val>, b: i64, nb: i64, vt: Val, blkidx: Val, ni: i64) -> i64 {
    if (b >= nb) {
        ni
    } else {
        let blk = al_vec_ref(blocks, b);
        let iv = xa_air_blk_insts(blk);
        let k = iv.len();
        let ni1 = al_wrap((ni + k));
        let at = xa_air_blk_attrs(blk);
        let tm = xa_air_blk_term(blk);
        let top = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
        let tas = (if tm.is_none() { None } else { xa_air_term_args(tm) });
        let tm_ok = if (!tm.is_none()) {
            if xa_air_term_attrs(tm).is_none() {
                if al_truthy(&(xa_air_opt_h_inline_term_refs_valid_p(tas, blkidx))) {
                    if (top == "jump") {
                        true
                    } else {
                        if (top == "br") {
                            true
                        } else {
                            if (top == "unreachable") {
                                true
                            } else {
                                al_or(
                                    xa_air_opt_nonuser_trap_p(top, tas),
                                    || if (top == "ret") {
                                        (if (xa_list_len(tas) == 1) { xa_air_opt_licm_var_p(head(tas)) } else { None })
                                    } else {
                                        None
                                    }
                                )
                            }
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
        if ((ni1 <= 480) &&
            al_truthy(&(tm_ok)) &&
            (!(al_truthy(&(xa_air_v_has_attr_p(at, "handler"))))) &&
            al_truthy(&(xa_air_opt_h_inline_params_ok_p(xa_air_blk_params(blk), vt))) &&
            al_truthy(&(xa_air_opt_ll_params_ok_p(xa_air_blk_params(blk)))) &&
            al_truthy(&(xa_air_r3ip_insts_ok(iv, 0, k, top)))) {
            xa_air_r3ip_blks_ok(blocks, al_wrap((b + 1)), nb, vt, blkidx, ni1)
        } else {
            -1
        }
    }
}

// local
fn xa_air_r3ip_cands(fns: Val, ptw_m: Val, bad_m: Val, acc: Val) -> Val {
    if fns.is_none() {
        acc
    } else {
        let fn_ = head(fns);
        let nm = xa_air_fn_name(fn_);
        let at = xa_air_fn_attrs(fn_);
        let blocks = xa_air_fn_blocks(fn_);
        let nb = blocks.len();
        let ok0 = if ptw_m.contains_key(nm) {
            if (!bad_m.contains_key(nm)) {
                if al_truthy(&(xa_air_opt_licm_tag_p(at, "loop-opt"))) {
                    (
                        (!(al_truthy(&(xa_air_v_has_attr_p(at, "opt-size"))))) &&
                        (
                            (!(al_truthy(&(xa_air_v_has_attr_p(at, "wproof-body"))))) &&
                            (
                                (!(al_truthy(&(xa_air_v_has_attr_p(at, "acr-preempt"))))) &&
                                (
                                    (!(al_truthy(&(xa_air_v_has_attr_p(at, "ffi-export"))))) &&
                                    (
                                        (!al_truthy(&(xa_air_opt_h_inline_fn_forbidden_attr_p(fn_)))) &&
                                        (
                                            (xa_list_len(xa_air_fn_rets(fn_)) == 1) &&
                                            (
                                                (nb >= 1) &&
                                                ((nb <= 24) && (xa_list_len(xa_air_blk_params(blocks[0])) == xa_air_fn_params_len(fn_)))
                                            )
                                        )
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
        };
        let ni = if al_truthy(&(ok0)) {
            xa_air_r3ip_blks_ok(blocks, 0, nb, xa_air_fn_valtbl(fn_), xa_air_fn_blkidx(fn_), 0)
        } else {
            -1
        };
        xa_air_r3ip_cands(tail(fns), ptw_m, bad_m, (if (ni >= 0) { map_put(acc, nm, cons(fn_, ni)) } else { acc }))
    }
}

// local
fn xa_air_fn_params_len(fn_: Val) -> i64 {
    xa_list_len(xa_air_fn_params(fn_))
}

// local
fn xa_air_r3ip_map(fns: Val, ptw_m: Val, cands: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else {
        let fn_ = head(fns);
        let nm = xa_air_fn_name(fn_);
        let at = xa_air_fn_attrs(fn_);
        let blocks = xa_air_fn_blocks(fn_);
        let nfn = if (ptw_m.contains_key(nm) &&
                al_truthy(&(xa_air_opt_licm_tag_p(at, "loop-opt"))) &&
                (!(al_truthy(&(xa_air_v_has_attr_p(at, "wproof-body"))))) &&
                (!(al_truthy(&(xa_air_v_has_attr_p(at, "acr-preempt"))))) &&
                (!(al_truthy(&(xa_air_opt_has_handler_p(blocks, 0, blocks.len())))))) {
            xa_air_opt_ll_fn_loop(fn_, cands, 8, 600)
        } else {
            fn_
        };
        xa_air_r3ip_map(tail(fns), ptw_m, cands, cons(nfn, acc))
    }
}

// local
fn xa_air_r3_unroll_mod(fns: Val, ptw_m: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else {
        let f = head(fns);
        let is_p = if al_truthy(&(xa_air_opt_loop_enabled_p(f))) {
            ptw_m.contains_key(xa_air_fn_name(f))
        } else {
            None
        };
        let fj = (if al_truthy(&(is_p)) { xa_air_r2j_loop(f, 64) } else { f });
        let f0 = (if al_eq(fj, f) { f } else { xa_air_opt_l_fn_core(fj) });
        let f1 = (if al_truthy(&(is_p)) { xa_air_r2u_rounds(f0, 10) } else { f0 });
        let f2 = (if al_eq(f1, f0) { f0 } else { xa_air_opt_l_fn_core(xa_air_r2j_loop(f1, 64)) });
        xa_air_r3_unroll_mod(tail(fns), ptw_m, cons(f2, acc))
    }
}

pub fn xa_air_opt_r3_inl_pwf_fns(fns: Val) -> Val {
    let ptw_m = xa_air_r3_ptw_twins_map(fns);
    let f0 = (if (ptw_m.len() == 0) { fns } else { xa_air_r3_unroll_mod(fns, ptw_m, None) });
    let bad0 = if (ptw_m.len() == 0) {
        HashMap::new()
    } else {
        tail(xa_air_r3lp_scan_c_fns(f0, HashMap::new(), HashMap::new()))
    };
    let c1 = if (ptw_m.len() == 0) {
        HashMap::new()
    } else {
        xa_air_r3ip_cands(f0, ptw_m, bad0, HashMap::new())
    };
    let f1 = (if (c1.len() == 0) { f0 } else { xa_air_r3ip_map(f0, ptw_m, c1, None) });
    let f1u = (if al_eq(f1, f0) { f1 } else { xa_air_r3_unroll_mod(f1, ptw_m, None) });
    let bad1 = if al_eq(f1u, f0) {
        bad0
    } else {
        tail(xa_air_r3lp_scan_c_fns(f1u, HashMap::new(), HashMap::new()))
    };
    let c2 = if al_eq(f1u, f0) {
        HashMap::new()
    } else {
        xa_air_r3ip_cands(f1u, ptw_m, bad1, HashMap::new())
    };
    let f2 = (if (c2.len() == 0) { f1u } else { xa_air_r3ip_map(f1u, ptw_m, c2, None) });
    if al_eq(f2, f1u) {
        f2
    } else {
        xa_air_r3_unroll_mod(f2, ptw_m, None)
    }
}

/// Public R2/R3 post-splice module pass driver (relocated from `xa_air_fmt` to keep it < 3000 LOC).
pub fn xa_air_opt_r2_post_fn(fn_: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) {
        fn_
    } else {
        let f0a = xa_air_opt_r2_rec_tc_peel_fn(fn_);
        let f0b = xa_air_opt_r2_rec_leaf_fn(f0a);
        let f0c = xa_air_opt_r2_split_dom_eq_fn(f0b);
        let f0 = xa_air_opt_r3_split_dom_ule_fn(f0c);
        let f1 = xa_air_r2u_rounds(f0, 10);
        let f1b0 = (if al_eq(f1, f0) { f1 } else { xa_air_r2j_loop(f1, 64) });
        let f1b = xa_air_opt_r3_fix_i32_param_fn(f1b0);
        let f1s = xa_air_opt_r1_sar3_fn_ex(f1b, true);
        let f1c0 = (if (al_eq(f1b, f0) && al_eq(f1s, f1b)) { f1s } else { xa_air_opt_l_fn_core(f1s) });
        let f1d = xa_air_opt_r3_dom_sar3_fn(f1c0);
        let f1c = xa_air_opt_r3_win_guard_fn((if al_eq(f1b, f0) { f1d } else { xa_air_opt_bw_fn(f1d) }));
        let f2a = xa_air_opt_r3_drop_dup_bce_fn(xa_air_opt_r3_wrap_cse_fn(xa_air_opt_r3_fold_i32_cmp_fn(xa_air_opt_r2_post_dom_fn(f1c))));
        let f2m = xa_air_opt_r3_pred_st_fwd_fn(f2a);
        let f2 = xa_air_opt_r16_f64_divsqrt_slp_fn(xa_air_opt_r3_dead_storex_fn(xa_air_opt_r2_memfwd_fn(xa_air_opt_r2_slp2_fn(f2m))));
        let f2u = xa_air_opt_r2_unswitch_leaf_fn(f2);
        let f2u2 = (if al_eq(f2u, f2) { f2u } else { xa_air_r2u_rounds(f2u, 4) });
        let f2j = xa_air_opt_r2_jthread_fn(f2u2);
        let f2s = xa_air_opt_r3_sink_dom_fn(f2j);
        let f2b = xa_air_opt_r2_sched_sel_fn(f2s);
        let f3 = xa_air_opt_r2_const_hoist_fn(f2b);
        let f3u0 = xa_air_opt_unbox_tag_iv_fn(f3);
        let f3u = xa_air_opt_r3_unbox_cbound_iv_fn(f3u0);
        let f4 = xa_air_opt_r2_unroll2_strided_fn(f3u);
        let f4s = (if al_eq(f4, f3u) { f4 } else { xa_air_opt_r1_sar3_fn_ex(f4, true) });
        let f5 = xa_air_opt_r3_ml_loop_fn(f4s);
        let f5b = xa_air_opt_r4_post_fn(f5);
        let f6 = xa_air_opt_r3_order_latch_fn(f5b);
        if al_eq(f6, fn_) {
            fn_
        } else {
            xa_air_opt_l_cse_imm64_fn(xa_air_opt_l_hoist_imm64_fn(f6))
        }
    }
}

/// Run R2/R3/R4/R5/R9/R10 post-splice module passes with `mod-data` escape tracking.
pub fn xa_air_opt_r2_post_mod_data(fns: Val, mod_data: Val) -> Val {
    let f1 = xa_air_opt_r3_inl_pwf_fns(fns);
    let f2 = xa_air_opt_r3_prop_len_ret_fns_data(xa_air_opt_r3_ipa_i32_pwf_fns_data(f1, mod_data), mod_data);
    xa_air_opt_r4_post_mod_data(xa_air_opt_r2_post_mod_loop(f2, None), mod_data)
}

/// Legacy 1-arg wrapper forwarding `nil` `mod-data`.
pub fn xa_air_opt_r2_post_mod(fns: Val) -> Val {
    xa_air_opt_r2_post_mod_data(fns, None)
}

// local
fn xa_air_opt_r2_post_mod_loop(fns: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else {
        xa_air_opt_r2_post_mod_loop(tail(fns), cons(xa_air_opt_r2_post_fn(head(fns)), acc))
    }
}

pub fn xa_air_opt_r3_sink_dom_fn(fn_: Val) -> Val {
    if ((!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) ||
        al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(fn_), "ffi-export"))) ||
        al_truthy(&({
            let blks = xa_air_fn_blocks(fn_);
            (!(al_truthy(&(xa_air_r3sd_no_reg_blks(blks, 0, blks.len())))))
        }))) {
        fn_
    } else {
        xa_air_r3sd_rounds(fn_, 3)
    }
}

/// R3-W5A: Dominating `l.ule x K` Short-Circuit Join Splitting (`and_5 -> els_3` where `0 <= x <= K` is proven!).
/// When `P` ends in `br (l.ule x (i K)) A J` and `A` (1-pred) branches to `J` (`pred-cnt[J] == 2`, `<= 14` non-loop
/// reachable blocks in `J`'s region containing `(l.gt x K)` or `(l.lt x 0)`), clone `J`'s region for `A -> J`
/// folding `(l.gt x K) -> 0` and `(l.lt x 0) -> 0` (100% sound: `x <=u K` implies `0 <= x <= K`!).
// local
fn xa_air_r3ul_has_cmp(iv: Vec<Val>, i: i64, n: i64, x: Val, k: i64) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        if ((xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, as_)) == x) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            (((op == "l.gt") && (xa_air_v_op_arg1(nth(1, as_)) == k)) ||
                ((op == "l.lt") && (xa_air_v_op_arg1(nth(1, as_)) == 0)))) {
            true
        } else {
            xa_air_r3ul_has_cmp(iv, al_wrap((i + 1)), n, x, k)
        }
    }
}

// local
fn xa_air_r3ul_fold_is(iv: Vec<Val>, i: i64, n: i64, x: Val, k: i64, acc: Val) -> Val {
    if (i >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let ds = xa_air_inst_dsts(ins);
        let hit = (
            pairp(ds) &&
            (
                tail(ds).is_none() &&
                (
                    (xa_list_len(as_) == 2) &&
                    (
                        al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                        (
                            (xa_air_v_op_arg1(nth(0, as_)) == x) &&
                            (
                                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
                                (
                                    ((op == "l.gt") && (xa_air_v_op_arg1(nth(1, as_)) == k)) ||
                                    ((op == "l.lt") && (xa_air_v_op_arg1(nth(1, as_)) == 0))
                                )
                            )
                        )
                    )
                )
            )
        );
        let nins = if al_truthy(&(hit)) {
            xa_air_mk_inst(
                ds,
                "l.eq",
                vec![vec![sym("imm-i"), 0], vec![sym("imm-i"), 1]],
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            )
        } else {
            ins
        };
        xa_air_r3ul_fold_is(iv, al_wrap((i + 1)), n, x, k, cons(nins, acc))
    }
}

// local
fn xa_air_r3ul_reach(wl: Val, blocks: Val, bi: Val, jbid: i64, seen: Val, lim: i64) -> Val {
    if wl.is_none() {
        seen
    } else if (lim <= 0) {
        None
    } else {
        let b = head(wl);
        if seen.contains_key(b) {
            xa_air_r3ul_reach(tail(wl), blocks, bi, jbid, seen, lim)
        } else {
            let blk = al_vec_ref(blocks, b);
            let at = xa_air_blk_attrs(blk);
            if (al_truthy(&(xa_air_v_has_attr_p(at, "handler"))) ||
                al_truthy(&(xa_air_v_has_attr_p(at, "loop-header")))) {
                if (b == jbid) {
                    None
                } else {
                    xa_air_r3ul_reach(tail(wl), blocks, bi, jbid, seen, lim)
                }
            } else {
                let tm = xa_air_blk_term(blk);
                let nx = (if tm.is_none() { None } else { xa_air_r2eq_targs(xa_air_term_args(tm), bi, None) });
                xa_air_r3ul_reach(xa_rev_prepend(nx, tail(wl)), blocks, bi, jbid, map_put(seen, b, true), al_wrap((lim - 1)))
            }
        }
    }
}

// local
fn xa_air_r3ul_clone(bids: Val, blocks: Val, vren: Val, bset_n: Val, sfx: Val, x: Val, k: i64, acc: Val) -> Val {
    if bids.is_none() {
        reverse(acc)
    } else {
        let blk = al_vec_ref(blocks, head(bids));
        let bn = concat(xa_air_blk_name(blk).to_string(), sfx);
        let nps = xa_air_r2u_ren_dsts(xa_air_blk_params(blk), vren, None);
        let iv0 = xa_air_r3ul_fold_is(xa_air_blk_insts(blk), 0, xa_air_blk_insts(blk).len(), x, k, None);
        let nis = xa_air_r2u_ren_insts(iv0, 0, iv0.len(), vren, bset_n, "", "", sfx, None);
        let tm = xa_air_blk_term(blk);
        let ntm = if tm.is_none() {
            None
        } else {
            xa_air_mk_term(
                xa_air_term_op(tm),
                xa_air_r2u_ren_ops(xa_air_term_args(tm), vren, bset_n, "", "", sfx, None),
                xa_air_term_src(tm),
                xa_air_term_attrs(tm)
            )
        };
        xa_air_r3ul_clone(tail(bids), blocks, vren, bset_n, sfx, x, k, cons(xa_air_mk_blk(-1, bn, nps, nis, ntm, xa_air_blk_attrs(blk)), acc))
    }
}

// local
fn xa_air_r3ul_scan(blocks: Vec<Val>, b: i64, nb: i64, bi: Val, pred_cnt: Val, def_m: Val) -> Val {
    if (b >= nb) {
        None
    } else {
        let blk = al_vec_ref(blocks, b);
        let tm = xa_air_blk_term(blk);
        if (tm.is_none() ||
            (!(xa_air_term_op(tm).to_string() == "br")) ||
            (!xa_air_term_attrs(tm).is_none())) {
            xa_air_r3ul_scan(blocks, al_wrap((b + 1)), nb, bi, pred_cnt, def_m)
        } else {
            let tas = xa_air_term_args(tm);
            let ci = if ((xa_list_len(tas) >= 3) && al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var"))) {
                def_m.get(xa_air_v_op_arg1(nth(0, tas)))
            } else {
                None
            };
            let cas = if ((!ci.is_none()) && (xa_air_inst_op(ci).to_string() == "l.ule")) {
                xa_air_inst_args(ci)
            } else {
                None
            };
            let abid = if ((xa_list_len(cas) == 2) &&
                    al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var")) &&
                    al_eq(xa_air_v_op_tag(nth(1, cas)), sym("imm-i")) &&
                    al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, cas))))) &&
                    (xa_air_v_op_arg1(nth(1, cas)) >= 0) &&
                    al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) &&
                    (nth(2, nth(1, tas))).is_none() &&
                    al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")) &&
                    (nth(2, nth(2, tas))).is_none()) {
                bi.get((xa_air_v_op_arg1(nth(1, tas))).to_string())
            } else {
                None
            };
            let jbid = (if abid.is_none() { None } else { bi.get((xa_air_v_op_arg1(nth(2, tas))).to_string()) });
            let ablk = if ((!abid.is_none()) &&
                    (!jbid.is_none()) &&
                    (!(abid == jbid)) &&
                    (pred_cnt.get(abid) == 1) &&
                    (pred_cnt.get(jbid) == 2)) {
                al_vec_ref(blocks, abid)
            } else {
                None
            };
            let atm = (if ablk.is_none() { None } else { xa_air_blk_term(ablk) });
            let atas = if ((!atm.is_none()) &&
                    (xa_air_term_op(atm).to_string() == "br") &&
                    xa_air_term_attrs(atm).is_none()) {
                xa_air_term_args(atm)
            } else {
                None
            };
            let jnm = (if jbid.is_none() { "" } else { (xa_air_blk_name(al_vec_ref(blocks, jbid))).to_string() });
            let a_to_j = (
                (xa_list_len(atas) >= 3) &&
                (
                    al_eq(xa_air_v_op_tag(nth(2, atas)), sym("blk-ref")) &&
                    (((xa_air_v_op_arg1(nth(2, atas))).to_string() == jnm) && (nth(2, nth(2, atas))).is_none())
                )
            );
            let x = (if al_truthy(&(a_to_j)) { xa_air_v_op_arg1(nth(0, cas)) } else { None });
            let k = (if al_truthy(&(a_to_j)) { xa_air_v_op_arg1(nth(1, cas)) } else { 0 });
            let rset = if (al_truthy(&(a_to_j)) &&
                    al_truthy(&(xa_air_r3ul_has_cmp(xa_air_blk_insts(al_vec_ref(blocks, jbid)), 0, (xa_air_blk_insts(al_vec_ref(blocks, jbid))).len(), x, k)))) {
                xa_air_r3ul_reach(vec![jbid], blocks, bi, jbid, HashMap::new(), 18)
            } else {
                None
            };
            if (!rset.is_none()) {
                vec![abid, jbid, x, k, rset, map_keys(rset)]
            } else {
                xa_air_r3ul_scan(blocks, al_wrap((b + 1)), nb, bi, pred_cnt, def_m)
            }
        }
    }
}

// local
fn xa_air_r3ul_find_clamp(iv: Vec<Val>, i: i64, n: i64, gt_m: Val, lt_m: Val, nsel: i64, b0_dset: Val, skip_x: Val) -> Val {
    if (i >= n) {
        if (nsel < 4) {
            None
        } else {
            xa_air_r3ul_match_clamp(map_keys(gt_m), gt_m, lt_m)
        }
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let ns1 = (if (op == "l.select") { al_wrap((nsel + 1)) } else { nsel });
        let two = (
            (xa_list_len(as_) == 2) &&
            (
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i"))
            )
        );
        let x = (if al_truthy(&(two)) { xa_air_v_op_arg1(nth(0, as_)) } else { None });
        let k = (if al_truthy(&(two)) { xa_air_v_op_arg1(nth(1, as_)) } else { 0 });
        let okx = if al_truthy(&(two)) {
            if (!(x == skip_x)) {
                (if (!b0_dset.contains_key(x)) { xa_air_s3_fixnum_p(k) } else { None })
            } else {
                None
            }
        } else {
            None
        };
        let gm1 = (if (al_truthy(&(okx)) && (op == "l.gt") && (k > 0)) { map_put(gt_m, x, k) } else { gt_m });
        let lm1 = (if (al_truthy(&(okx)) && (op == "l.lt") && (k == 0)) { map_put(lt_m, x, true) } else { lt_m });
        xa_air_r3ul_find_clamp(iv, al_wrap((i + 1)), n, gm1, lm1, ns1, b0_dset, skip_x)
    }
}

// local
fn xa_air_r3ul_match_clamp(ks: Val, gt_m: Val, lt_m: Val) -> Val {
    if ks.is_none() {
        None
    } else if lt_m.contains_key(head(ks)) {
        cons(head(ks), gt_m.get(head(ks)))
    } else {
        xa_air_r3ul_match_clamp(tail(ks), gt_m, lt_m)
    }
}

// local
fn xa_air_r3ul_add_dsts(ds: Val, acc: Val) -> Val {
    if ds.is_none() {
        acc
    } else {
        xa_air_r3ul_add_dsts(tail(ds), map_put(acc, xa_air_v_param_name(head(ds)), true))
    }
}

// local
fn xa_air_r3ul_blk_dset(iv: Vec<Val>, i: i64, n: i64, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        xa_air_r3ul_blk_dset(iv, al_wrap((i + 1)), n, xa_air_r3ul_add_dsts(xa_air_inst_dsts(al_vec_ref(iv, i)), acc))
    }
}

// local
fn xa_air_r3ul_guard_scan(blocks: Vec<Val>, b: i64, nb: i64, bi: Val, pc: Val, skip_x: Val, orig_jnm: Val) -> Val {
    if (b >= nb) {
        None
    } else {
        let blk = al_vec_ref(blocks, b);
        let at = xa_air_blk_attrs(blk);
        let iv = xa_air_blk_insts(blk);
        let ok0 = (
            (b > 0) &&
            (
                (xa_air_blk_name(blk).to_string() == orig_jnm) &&
                (
                    xa_air_blk_params(blk).is_none() &&
                    (
                        (pc.get(b) == 1) &&
                        (
                            (!(al_truthy(&(xa_air_v_has_attr_p(at, "handler"))))) &&
                            (
                                (!(al_truthy(&(xa_air_v_has_attr_p(at, "loop-header"))))) &&
                                ((!(al_truthy(&(xa_air_v_has_attr_p(at, "cold"))))) && (iv.len() >= 8))
                            )
                        )
                    )
                )
            )
        );
        let bd = (if al_truthy(&(ok0)) { xa_air_r3ul_blk_dset(iv, 0, iv.len(), HashMap::new()) } else { None });
        let cl = if al_truthy(&(ok0)) {
            xa_air_r3ul_find_clamp(iv, 0, iv.len(), HashMap::new(), HashMap::new(), 0, bd, skip_x)
        } else {
            None
        };
        let rset = if (!cl.is_none()) {
            xa_air_r3ul_reach(vec![b], blocks, bi, b, HashMap::new(), 18)
        } else {
            None
        };
        if (!rset.is_none()) {
            vec![b, head(cl), tail(cl), rset, map_keys(rset)]
        } else {
            xa_air_r3ul_guard_scan(blocks, al_wrap((b + 1)), nb, bi, pc, skip_x, orig_jnm)
        }
    }
}

// local
fn xa_air_r3ul_pick_vnm(pfx: Val, vt: Val, k: i64) -> Val {
    let c = concat(pfx, k.to_string());
    if vt.contains_key(c) {
        xa_air_r3ul_pick_vnm(pfx, vt, al_wrap((k + 1)))
    } else {
        c
    }
}

// local
fn xa_air_r3ul_pick_bnm(pfx: Val, bi: Val, k: i64) -> Val {
    let c = concat(pfx, k.to_string());
    if bi.contains_key(c) {
        xa_air_r3ul_pick_bnm(pfx, bi, al_wrap((k + 1)))
    } else {
        c
    }
}

/// On the FALSE branch of `l.ule x K` (`K >= 0`), `x` is NOT in `[0, K]`, so `(l.gt x K)` is equivalent to `(l.ge x 0)`
/// and `(l.select (l.lt x 0) a (l.select (l.gt x K) b c))` becomes `(l.select (l.lt x 0) a b)` (`c` dead!).
// local
fn xa_air_r3ul_fold_oob_is(iv: Vec<Val>, i: i64, n: i64, x: Val, k: i64, lt_v: Val, gt_v: Val, acc: Val) -> Val {
    if (i >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let ds = xa_air_inst_dsts(ins);
        let dnm = (if (pairp(ds) && tail(ds).is_none()) { xa_air_v_param_name(head(ds)) } else { None });
        let is_gt = (
            (!dnm.is_none()) &&
            (
                (op == "l.gt") &&
                (
                    (xa_list_len(as_) == 2) &&
                    (
                        al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                        (
                            (xa_air_v_op_arg1(nth(0, as_)) == x) &&
                            (al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) && (xa_air_v_op_arg1(nth(1, as_)) == k))
                        )
                    )
                )
            )
        );
        let is_lt = (
            (!dnm.is_none()) &&
            (
                (op == "l.lt") &&
                (
                    (xa_list_len(as_) == 2) &&
                    (
                        al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                        (
                            (xa_air_v_op_arg1(nth(0, as_)) == x) &&
                            (al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) && (xa_air_v_op_arg1(nth(1, as_)) == 0))
                        )
                    )
                )
            )
        );
        let gt1 = (if al_truthy(&(is_gt)) { dnm } else { gt_v });
        let lt1 = (if al_truthy(&(is_lt)) { dnm } else { lt_v });
        let nins = if al_truthy(&(is_gt)) {
            xa_air_mk_inst(
                ds,
                "l.ge",
                vec![vec![sym("var"), x], vec![sym("imm-i"), 0]],
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            )
        } else {
            ins
        };
        xa_air_r3ul_fold_oob_is(iv, al_wrap((i + 1)), n, x, k, lt1, gt1, cons(nins, acc))
    }
}

// local
fn xa_air_r3ul_simp_oob_sel(iv: Vec<Val>, i: i64, n: i64, lt_v: Val, gt_v: Val, lt_sel: Val, acc: Val) -> Val {
    if (i >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let ds = xa_air_inst_dsts(ins);
        let dnm = (if (pairp(ds) && tail(ds).is_none()) { xa_air_v_param_name(head(ds)) } else { None });
        let is_ls = (
            (!lt_v.is_none()) &&
            (
                (!dnm.is_none()) &&
                (
                    (op == "l.select") &&
                    (
                        (xa_list_len(as_) == 3) &&
                        (al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) && (xa_air_v_op_arg1(nth(0, as_)) == lt_v))
                    )
                )
            )
        );
        let ls1 = (if al_truthy(&(is_ls)) { map_put(lt_sel, dnm, nth(1, as_)) } else { lt_sel });
        let is_gs = (
            (!gt_v.is_none()) &&
            (
                (op == "l.select") &&
                (
                    (xa_list_len(as_) == 3) &&
                    (
                        al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                        (
                            (xa_air_v_op_arg1(nth(0, as_)) == gt_v) &&
                            (
                                al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var")) &&
                                ls1.contains_key(xa_air_v_op_arg1(nth(2, as_)))
                            )
                        )
                    )
                )
            )
        );
        let nins = if al_truthy(&(is_gs)) {
            xa_air_mk_inst(
                ds,
                "l.select",
                vec![nth(0, as_), nth(1, as_), ls1.get(xa_air_v_op_arg1(nth(2, as_)))],
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            )
        } else {
            ins
        };
        xa_air_r3ul_simp_oob_sel(iv, al_wrap((i + 1)), n, lt_v, gt_v, ls1, cons(nins, acc))
    }
}

// local
fn xa_air_r3ul_find_v(iv: Vec<Val>, i: i64, n: i64, op_s: Val, x: Val, k: i64) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let ds = xa_air_inst_dsts(ins);
        if (pairp(ds) &&
            tail(ds).is_none() &&
            (op == op_s) &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, as_)) == x) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == k)) {
            xa_air_v_param_name(head(ds))
        } else {
            xa_air_r3ul_find_v(iv, al_wrap((i + 1)), n, op_s, x, k)
        }
    }
}

// local
fn xa_air_r3ul_oob_blk(blk: Val, x: Val, k: i64) -> Val {
    let iv = xa_air_blk_insts(blk);
    let n = iv.len();
    let lt_v = xa_air_r3ul_find_v(iv, 0, n, "l.lt", x, 0);
    let gt_v = xa_air_r3ul_find_v(iv, 0, n, "l.gt", x, k);
    if (lt_v.is_none() || gt_v.is_none()) {
        blk
    } else {
        let iv1 = xa_air_r3ul_fold_oob_is(iv, 0, n, x, k, None, None, None);
        let iv2 = xa_air_r3ul_simp_oob_sel(iv1, 0, iv1.len(), lt_v, gt_v, HashMap::new(), None);
        xa_air_mk_blk(
            xa_air_blk_id(blk),
            xa_air_blk_name(blk),
            xa_air_blk_params(blk),
            iv2,
            xa_air_blk_term(blk),
            xa_air_blk_attrs(blk)
        )
    }
}

// local
fn xa_air_r3ul_guard_fn(fn_: Val, skip_x: Val, skip_k: i64, orig_jnm: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    let at = xa_air_fn_attrs(fn_);
    if ((!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) ||
        al_truthy(&(xa_air_v_has_attr_p(at, "opt-size"))) ||
        al_truthy(&(xa_air_v_has_attr_p(at, "wproof-body"))) ||
        (nb < 4) ||
        (nb > 64) ||
        al_truthy(&(xa_air_opt_has_handler_p(blocks, 0, nb)))) {
        fn_
    } else {
        let bi = xa_air_fn_blkidx(fn_);
        let vt = xa_air_fn_valtbl(fn_);
        let pc = xa_air_opt_l_dp_pred_counts(blocks, 0, nb, bi, HashMap::new());
        let it = xa_air_dbp_inst_tgts_blks(blocks, 0, nb, HashMap::new());
        let hit = xa_air_r3ul_guard_scan(blocks, 0, nb, bi, pc, skip_x, orig_jnm);
        if hit.is_none() {
            fn_
        } else {
            let jbid = nth(0, hit);
            let x = nth(1, hit);
            let k = nth(2, hit);
            let rset = nth(3, hit);
            let rbids = nth(4, hit);
            let db = xa_air_r2eq_dset(rbids, blocks, HashMap::new(), HashMap::new());
            if ((!(al_truthy(&(xa_air_r2eq_no_tgts_p(map_keys(tail(db)), it))))) ||
                (!(al_truthy(&(xa_air_r2u_no_esc(blocks, 0, nb, rset, head(db)))))) ||
                (!(al_truthy(&(xa_air_r2u_facts_clean_p(fn_, blocks, map_put(head(db), x, true))))))) {
                fn_
            } else {
                let sfx = xa_air_r2_pick_sfx("_ug", map_keys(head(db)), map_keys(tail(db)), vt, bi, 1);
                let cnm = xa_air_r3ul_pick_vnm("_ugc", vt, 1);
                let onm = xa_air_r3ul_pick_bnm(concat((xa_air_blk_name(al_vec_ref(blocks, jbid))).to_string(), "_uo"), bi, 1);
                let vren = xa_air_r2u_build_vren(map_keys(head(db)), sfx, HashMap::new());
                let jblk0 = xa_air_r3ul_oob_blk(al_vec_ref(blocks, jbid), skip_x, skip_k);
                let blks0 = xa_air_r2_apply_edits(blocks, 0, nb, map_put(HashMap::new(), jbid, jblk0), None);
                let clones = xa_air_r3ul_clone(rbids, blks0, vren, tail(db), sfx, x, k, None);
                let jnm = xa_air_blk_name(jblk0).to_string();
                let in_nm = concat(jnm, sfx);
                let gblk = xa_air_mk_blk(
                    jbid,
                    jnm,
                    None,
                    xa_air_list_to_vec(
                        vec![
                            xa_air_mk_inst(
                                vec![vec![cnm, "b1"]],
                                "l.ule",
                                vec![vec![sym("var"), x], vec![sym("imm-i"), k]],
                                None,
                                None,
                                None
                            )
                        ]
                    ),
                    xa_air_mk_term(
                        "br",
                        vec![vec![sym("var"), cnm], vec![sym("blk-ref"), in_nm, None], vec![sym("blk-ref"), onm, None]],
                        None,
                        None
                    ),
                    xa_air_blk_attrs(jblk0)
                );
                let oblk = xa_air_mk_blk(
                    -1,
                    onm,
                    None,
                    xa_air_blk_insts(jblk0),
                    xa_air_blk_term(jblk0),
                    cons("cold", xa_air_blk_attrs(jblk0))
                );
                let blks1 = xa_air_r2_apply_edits(blks0, 0, nb, map_put(HashMap::new(), jbid, gblk), None);
                xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn_, xa_air_opt_l_append_blks(blks1, 0, nb, cons(oblk, clones), None)))
            }
        }
    }
}

// local
fn xa_air_r3ul_map_oob(blks: Val, jcnm: Val, x: Val, k: i64, acc: Val) -> Val {
    if blks.is_none() {
        reverse(acc)
    } else {
        let b = head(blks);
        xa_air_r3ul_map_oob(tail(blks), jcnm, x, k, cons((if (xa_air_blk_name(b).to_string() == jcnm) { xa_air_r3ul_oob_blk(b, x, k) } else { b }), acc))
    }
}

pub fn xa_air_opt_r3_split_dom_ule_fn(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    let at = xa_air_fn_attrs(fn_);
    if ((!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) ||
        al_truthy(&(xa_air_v_has_attr_p(at, "opt-size"))) ||
        al_truthy(&(xa_air_v_has_attr_p(at, "wproof-body"))) ||
        (nb < 5) ||
        (nb > 48) ||
        al_truthy(&(xa_air_opt_has_handler_p(blocks, 0, nb)))) {
        fn_
    } else {
        let bi = xa_air_fn_blkidx(fn_);
        let vt = xa_air_fn_valtbl(fn_);
        let pc = xa_air_opt_l_dp_pred_counts(blocks, 0, nb, bi, HashMap::new());
        let def_m = nth(
            0,
            xa_air_r1_scan_blks(blocks, 0, nb, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new())
        );
        let it = xa_air_dbp_inst_tgts_blks(blocks, 0, nb, HashMap::new());
        let hit = xa_air_r3ul_scan(blocks, 0, nb, bi, pc, def_m);
        if hit.is_none() {
            fn_
        } else {
            let abid = nth(0, hit);
            let jbid = nth(1, hit);
            let x = nth(2, hit);
            let k = nth(3, hit);
            let rset = nth(4, hit);
            let rbids = nth(5, hit);
            let db = xa_air_r2eq_dset(rbids, blocks, HashMap::new(), HashMap::new());
            if ((!(al_truthy(&(xa_air_r2eq_no_tgts_p(map_keys(tail(db)), it))))) ||
                (!(al_truthy(&(xa_air_r2u_no_esc(blocks, 0, nb, rset, head(db)))))) ||
                (!(al_truthy(&(xa_air_r2u_facts_clean_p(fn_, blocks, map_put(head(db), x, true))))))) {
                fn_
            } else {
                let sfx = xa_air_r2_pick_sfx("_ul", map_keys(head(db)), map_keys(tail(db)), vt, bi, 1);
                let vren = xa_air_r2u_build_vren(map_keys(head(db)), sfx, HashMap::new());
                let ablk = al_vec_ref(blocks, abid);
                let atm = xa_air_blk_term(ablk);
                let atas = xa_air_term_args(atm);
                let aci = if al_eq(xa_air_v_op_tag(nth(0, atas)), sym("var")) {
                    def_m.get(xa_air_v_op_arg1(nth(0, atas)))
                } else {
                    None
                };
                let acas = if ((!aci.is_none()) && (xa_air_inst_op(aci).to_string() == "l.ule")) {
                    xa_air_inst_args(aci)
                } else {
                    None
                };
                let has_y = if (xa_list_len(acas) == 2) {
                    if al_eq(xa_air_v_op_tag(nth(0, acas)), sym("var")) {
                        if al_eq(xa_air_v_op_tag(nth(1, acas)), sym("imm-i")) {
                            if al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, acas))))) {
                                (xa_air_v_op_arg1(nth(1, acas)) >= 0)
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
                let clones0 = xa_air_r3ul_clone(rbids, blocks, vren, tail(db), sfx, x, k, None);
                let jcnm = concat((xa_air_blk_name(al_vec_ref(blocks, jbid))).to_string(), sfx);
                let clones = if al_truthy(&(has_y)) {
                    xa_air_r3ul_map_oob(clones0, jcnm, xa_air_v_op_arg1(nth(0, acas)), xa_air_v_op_arg1(nth(1, acas)), None)
                } else {
                    clones0
                };
                let jref = nth(2, atas);
                let nablk = xa_air_mk_blk(
                    abid,
                    xa_air_blk_name(ablk),
                    xa_air_blk_params(ablk),
                    xa_air_blk_insts(ablk),
                    xa_air_mk_term(
                        "br",
                        vec![
                            nth(0, atas),
                            nth(1, atas),
                            vec![sym("blk-ref"), concat(xa_air_v_op_arg1(jref).to_string(), sfx), nth(2, jref)]
                        ],
                        xa_air_term_src(atm),
                        None
                    ),
                    xa_air_blk_attrs(ablk)
                );
                let blks1 = xa_air_r2_apply_edits(blocks, 0, nb, map_put(HashMap::new(), abid, nablk), None);
                xa_air_r3ul_guard_fn(xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn_, xa_air_opt_l_append_blks(blks1, 0, nb, clones, None))), x, k, (xa_air_blk_name(al_vec_ref(blocks, jbid))).to_string())
            }
        }
    }
}

/// Collect block params that only ever receive `p0nm` (directly or across loop-header phis).
// local
fn xa_air_r3lp_rec_args(ps: Val, as_: Val, pm: Val) -> Val {
    if (ps.is_none() || as_.is_none()) {
        pm
    } else {
        let pn = xa_air_v_param_name(head(ps));
        let a = head(as_);
        let v = (if al_eq(xa_air_v_op_tag(a), sym("var")) { xa_air_v_op_arg1(a) } else { None });
        let cur = pm.get(pn);
        xa_air_r3lp_rec_args(tail(ps), tail(as_), map_put(pm, pn, (if v.is_none() { sym("bad") } else { (if al_eq(cur, sym("bad")) { sym("bad") } else { cons(v, cur) }) })))
    }
}

/// Scan terminator block-ref arguments for non-entry, non-handler, non-inst-target blocks into `pm`.
// local
fn xa_air_r3lp_scan_targs(tas: Val, bi: Val, blks: Val, it: Val, pm: Val) -> Val {
    if tas.is_none() {
        pm
    } else {
        let op = head(tas);
        let tg = xa_air_v_op_tag(op);
        if al_eq(tg, sym("blk-ref")) {
            let bnm = xa_air_v_op_arg1(op).to_string();
            let bid = bi.get(bnm);
            let blk = if ((!bid.is_none()) && (bid > 0) && (!it.contains_key(bnm))) {
                al_vec_ref(blks, bid)
            } else {
                None
            };
            let ok = ((!blk.is_none()) && (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))))));
            xa_air_r3lp_scan_targs(tail(tas), bi, blks, it, if al_truthy(&(ok)) {
                xa_air_r3lp_rec_args(xa_air_blk_params(blk), nth(2, op), pm)
            } else {
                pm
            })
        } else if al_eq(tg, sym("sw-arm")) {
            xa_air_r3lp_scan_targs(cons(nth(2, op), tail(tas)), bi, blks, it, pm)
        } else {
            xa_air_r3lp_scan_targs(tail(tas), bi, blks, it, pm)
        }
    }
}

/// Accumulate incoming terminator arguments per non-entry block param using precomputed `it` inst-target set.
// local
fn xa_air_r3lp_scan_blks_it(blks: Vec<Val>, b: i64, nb: i64, bi: Val, it: Val, pm: Val) -> Val {
    if (b >= nb) {
        pm
    } else {
        let tm = xa_air_blk_term(al_vec_ref(blks, b));
        xa_air_r3lp_scan_blks_it(blks, al_wrap((b + 1)), nb, bi, it, (if tm.is_none() { pm } else { xa_air_r3lp_scan_targs(xa_air_term_args(tm), bi, blks, it, pm) }))
    }
}

/// Collect incoming terminator args for non-entry, non-handler, non-inst-target block params across `blks`.
// local
fn xa_air_r3lp_scan_blks(blks: Vec<Val>, b: i64, nb: i64, bi: Val, pm: Val) -> Val {
    xa_air_r3lp_scan_blks_it(blks, b, nb, bi, xa_air_dbp_inst_tgts_blks(blks, 0, nb, HashMap::new()), pm)
}

// local
fn xa_air_r3lp_in_eq_p(vs: Val, eqm: Val, pn: Val) -> Val {
    if vs.is_none() {
        true
    } else if ((head(vs) == pn) || eqm.contains_key(head(vs))) {
        xa_air_r3lp_in_eq_p(tail(vs), eqm, pn)
    } else {
        None
    }
}

// local
fn xa_air_r3lp_eq_step(ks: Val, pm: Val, eqm: Val, chg: Val) -> Val {
    if ks.is_none() {
        cons(eqm, chg)
    } else {
        let k = head(ks);
        let vs = pm.get(k);
        if (eqm.contains_key(k) ||
            al_eq(vs, sym("bad")) ||
            vs.is_none() ||
            (!(al_truthy(&(xa_air_r3lp_in_eq_p(vs, eqm, k)))))) {
            xa_air_r3lp_eq_step(tail(ks), pm, eqm, chg)
        } else {
            xa_air_r3lp_eq_step(tail(ks), pm, map_put(eqm, k, true), true)
        }
    }
}

/// Injective length-prefixed pair key `(base, idx)`: collision-free for all SSA identifier strings.
// local
fn xa_air_r3lp_pair_key(a: Val, b: Val) -> Val {
    concat(a.len().to_string(), ":", a, ":", b)
}

/// Resolve the canonical vector base whose length is represented by `len-op`:
/// `(l.load (type i64) base (i 3))` where `base` has `(kind *-vec)` -> `base`; or nil.
// local
fn xa_air_r3lp_len_base(len_op: Val, def_m: Val, vt: Val) -> Val {
    if (!(al_eq(xa_air_v_op_tag(len_op), sym("var")))) {
        None
    } else {
        let ins = def_m.get(xa_air_v_op_arg1(len_op));
        if ins.is_none() {
            None
        } else {
            let iop = xa_air_inst_op(ins).to_string();
            let as_ = xa_air_inst_args(ins);
            if ((iop == "l.load") &&
                (xa_list_len(as_) == 3) &&
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
                ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "i64") &&
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
                al_truthy(&(xa_air_dp_vec_kind_p(xa_air_v_val_facts(xa_air_v_op_arg1(nth(1, as_)), vt)))) &&
                al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) &&
                (xa_air_v_op_arg1(nth(2, as_)) == 3)) {
                xa_air_v_op_arg1(nth(1, as_))
            } else {
                None
            }
        }
    }
}

/// True when `base` has `(len-is L)` (`L > 0`) and constant `k` satisfies `0 <= k < L`.
// local
fn xa_air_r3lp_const_in_base_p(base: Val, k: i64, vt: Val) -> Val {
    let lf = xa_air_r3lp_len_fact(xa_air_v_val_facts(base, vt));
    if pairp(lf) {
        if pairp(tail(lf)) {
            if al_truthy(&(xa_air_s3_fixnum_p(head(tail(lf))))) {
                ((k >= 0) && (k < head(tail(lf))))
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

/// True when `(base, idx-op)` is proven strictly in-bounds of `base`'s own element payload `[0, len(base))`!
// local
fn xa_air_r3lp_idx_safe_p(base: Val, idx_op: Val, vt: Val, nn_m: Val) -> Val {
    let tg = xa_air_v_op_tag(idx_op);
    if al_eq(tg, sym("imm-i")) {
        let k = xa_air_v_op_arg1(idx_op);
        if al_truthy(&(xa_air_s3_fixnum_p(k))) {
            xa_air_r3lp_const_in_base_p(base, k, vt)
        } else {
            None
        }
    } else if al_eq(tg, sym("var")) {
        let v = xa_air_v_op_arg1(idx_op);
        let rg = xa_air_opt_bw_range_fact(xa_air_v_val_facts(v, vt));
        let lf = xa_air_r3lp_len_fact(xa_air_v_val_facts(base, vt));
        if nn_m.contains_key(xa_air_r3lp_pair_key(base, concat("v:", v))) {
            true
        } else {
            if (!rg.is_none()) {
                if pairp(lf) {
                    if pairp(tail(lf)) {
                        if al_truthy(&(xa_air_s3_fixnum_p(head(rg)))) {
                            if al_truthy(&(xa_air_s3_fixnum_p(tail(rg)))) {
                                if al_truthy(&(xa_air_s3_fixnum_p(head(tail(lf))))) {
                                    ((head(rg) >= 0) && (tail(rg) < head(tail(lf))))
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
    } else {
        None
    }
}

// local
fn xa_air_r3lp_kind_is_p(fs: Val, k: Val) -> Val {
    if fs.is_none() {
        None
    } else if (pairp(head(fs)) &&
        (head(head(fs)).to_string() == "kind") &&
        pairp(tail(head(fs))) &&
        (head(tail(head(fs))).to_string() == k)) {
        true
    } else {
        xa_air_r3lp_kind_is_p(tail(fs), k)
    }
}

// local
fn xa_air_r3lp_elem_sz(fs: Val, ty_s: Val) -> i64 {
    if ((ty_s == "i32") && al_truthy(&(xa_air_r3lp_kind_is_p(fs, "i32-vec")))) {
        4
    } else if ((ty_s == "i64") && al_truthy(&(xa_air_r3lp_kind_is_p(fs, "i64-vec")))) {
        8
    } else if ((ty_s == "f64") && al_truthy(&(xa_air_r3lp_kind_is_p(fs, "f64-vec")))) {
        8
    } else if ((ty_s == "i8") && al_truthy(&(xa_air_r3lp_kind_is_p(fs, "u8-vec")))) {
        1
    } else if ((ty_s == "val") && al_truthy(&(xa_air_r3lp_kind_is_p(fs, "vec")))) {
        8
    } else {
        -1
    }
}

/// Optional inductive `l1` map (`var -> (len-is L)`) proven solely via entry facts + header-safe `lp-m` ret0 calls + phis.
/// By strong induction on execution step `t`, verifying every store in `fn` lies strictly in `[11, 11+L*esz)` under `l1`
/// proves zero headers are ever mutated, establishing `len(v) == L` for all `v in l1` at every step `t`!
// local
fn xa_air_r3lp_hdr_safe_op_p(op: Val, as_: Val, vt: Val, nn_m: Val, l1: Val, m8: Val) -> Val {
    if (al_truthy(&(xa_air_r3ds_pure_op_p(op))) ||
        (op == "l.fadd") ||
        (op == "l.fsub") ||
        (op == "l.fmul") ||
        (op == "l.fdiv") ||
        (op == "l.fsqrt") ||
        (op == "l.ffloor") ||
        (op == "l.fceil") ||
        (op == "l.ftrunc") ||
        (op == "l.bitcast") ||
        (op == "l.tag") ||
        (op == "l.sdiv") ||
        (op == "l.srem") ||
        (op == "l.udiv") ||
        (op == "l.urem") ||
        (op == "l.umulh") ||
        (op == "l.shr") ||
        (op == "l.lshr") ||
        (op == "l.fneg") ||
        (op == "l.fabs") ||
        (op == "l.i2f") ||
        (op == "l.f2i") ||
        (op == "l.feq") ||
        (op == "l.flt") ||
        (op == "l.fle") ||
        (op == "l.fgt") ||
        (op == "l.fge") ||
        (op == "v.load") ||
        (op == "v.add") ||
        (op == "v.sub") ||
        (op == "v.mul") ||
        (op == "v.div") ||
        (op == "v.sqrt") ||
        (op == "v.broadcast") ||
        (op == "v.pack") ||
        (op == "v.packh") ||
        (op == "v.extract")) {
        true
    } else if ((op == "l.store") &&
        (xa_list_len(as_) >= 3) &&
        al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
        al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) &&
        al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(2, as_)))))) {
        let base = xa_air_v_op_arg1(nth(1, as_));
        let fs = xa_air_v_val_facts(base, vt);
        let esz = xa_air_r3lp_elem_sz(fs, (xa_air_v_op_arg1(nth(0, as_))).to_string());
        let d = xa_air_v_op_arg1(nth(2, as_));
        if (esz > 0) {
            if (d >= 11) {
                if (al_wrap((d - 11)) == al_wrap((al_div(al_wrap((d - 11)), esz) * esz))) {
                    {
                        let k = al_div(al_wrap((d - 11)), esz);
                        al_or(
                            xa_air_r3lp_const_in_base_p(base, k, vt),
                            || al_or(
                                xa_air_r6_r3lp_l1_in_base_p(base, k, l1),
                                || if nn_m.contains_key(xa_air_r3lp_pair_key(base, concat("i:", k.to_string()))) {
                                    true
                                } else {
                                    {
                                        let ml = nn_m.get(concat("ml:", base));
                                        ((!ml.is_none()) && (k < ml))
                                    }
                                }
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
    } else if ((op == "l.storex") &&
        (xa_list_len(as_) >= 5) &&
        al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
        al_eq(xa_air_v_op_tag(nth(3, as_)), sym("imm-i")) &&
        al_eq(xa_air_v_op_tag(nth(4, as_)), sym("imm-i")) &&
        al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(4, as_)))))) {
        let base = xa_air_v_op_arg1(nth(1, as_));
        let fs = xa_air_v_val_facts(base, vt);
        let esz = xa_air_r3lp_elem_sz(fs, (xa_air_v_op_arg1(nth(0, as_))).to_string());
        let disp = xa_air_v_op_arg1(nth(4, as_));
        if (esz > 0) {
            if (xa_air_v_op_arg1(nth(3, as_)) == esz) {
                if (disp >= 11) {
                    if (al_wrap((disp - 11)) == al_wrap((al_div(al_wrap((disp - 11)), esz) * esz))) {
                        {
                            let c = al_div(al_wrap((disp - 11)), esz);
                            if (c == 0) {
                                xa_air_r3lp_idx_safe_p(base, nth(2, as_), vt, nn_m)
                            } else {
                                xa_air_r6_r3lp_storex_off_ok(base, nth(2, as_), c, fs, nn_m, l1, m8)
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
}

// local
fn xa_air_r3lp_insts_len_safe_p(iv: Vec<Val>, i: i64, n: i64, lp_m: Val, vt: Val, nn_m: Val, l1: Val, m8: Val) -> Val {
    if (i >= n) {
        true
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        if ((op == "call") || (op == "call.u")) {
            if ((xa_list_len(as_) >= 2) &&
                al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) &&
                lp_m.contains_key(xa_air_v_op_arg1(head(as_)).to_string())) {
                xa_air_r3lp_insts_len_safe_p(iv, al_wrap((i + 1)), n, lp_m, vt, nn_m, l1, m8)
            } else {
                None
            }
        } else if ((op == "call.rt") &&
            pairp(as_) &&
            al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) &&
            al_truthy(&(xa_be_x64_noreturn_rt_p(xa_air_v_op_arg1(head(as_)).to_string())))) {
            xa_air_r3lp_insts_len_safe_p(iv, al_wrap((i + 1)), n, lp_m, vt, nn_m, l1, m8)
        } else if al_truthy(&(xa_air_r3lp_hdr_safe_op_p(op, as_, vt, nn_m, l1, m8))) {
            xa_air_r3lp_insts_len_safe_p(iv, al_wrap((i + 1)), n, lp_m, vt, nn_m, l1, m8)
        } else {
            None
        }
    }
}

/// Extract list of `(base . idx-key)` facts from `(l.ult idx len_base)`:
// local
fn xa_air_r3lp_br_ult_pair(c_op: Val, def_m: Val, vt: Val) -> Val {
    if (!(al_eq(xa_air_v_op_tag(c_op), sym("var")))) {
        None
    } else {
        let ci = def_m.get(xa_air_v_op_arg1(c_op));
        let cas = if ((!ci.is_none()) && (xa_air_inst_op(ci).to_string() == "l.ult")) {
            xa_air_inst_args(ci)
        } else {
            None
        };
        let base = (if (xa_list_len(cas) == 2) { xa_air_r3lp_len_base(nth(1, cas), def_m, vt) } else { None });
        if base.is_none() {
            None
        } else {
            let a0 = nth(0, cas);
            if al_eq(xa_air_v_op_tag(a0), sym("var")) {
                cons(base, concat("v:", xa_air_v_op_arg1(a0)))
            } else if (al_eq(xa_air_v_op_tag(a0), sym("imm-i")) &&
                al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a0)))) &&
                (xa_air_v_op_arg1(a0) >= 0)) {
                cons(base, concat("i:", xa_air_v_op_arg1(a0).to_string()))
            } else {
                None
            }
        }
    }
}

/// `xa-air-r3lp-nn-edge` and `xa-air-r3lp-nn-add-ps` live in `src/xa_air_opt_r5.aln` (keeps `r3.aln` <= 3,000 LOC).
// local
fn xa_air_r3lp_hdr_dfs(wl: Val, blks: Vec<Val>, nb: i64, kids: Val, idom: Val, pc: Val, def_m: Val, lp_m: Val, vt: Val, l1: Val, m8: Val) -> Val {
    if wl.is_none() {
        true
    } else {
        let e = head(wl);
        let b = head(e);
        let nn0 = tail(e);
        let blk = al_vec_ref(blks, b);
        let nn1 = if (b > 0) {
            xa_air_r3lp_nn_add_ps(
                xa_air_blk_params(blk),
                0,
                blks,
                nb,
                xa_air_blk_name(blk).to_string(),
                idom,
                pc,
                def_m,
                vt,
                nn0,
                l1
            )
        } else {
            nn0
        };
        let iv = xa_air_blk_insts(blk);
        if (!(al_truthy(&(xa_air_r3lp_insts_len_safe_p(iv, 0, iv.len(), lp_m, vt, nn1, l1, m8))))) {
            None
        } else {
            xa_air_r3lp_hdr_dfs(xa_air_r3lp_hdr_push(kids.get(b), b, blks, pc, def_m, vt, nn1, l1, tail(wl)), blks, nb, kids, idom, pc, def_m, lp_m, vt, l1, m8)
        }
    }
}

// local
fn xa_air_r3lp_hdr_push(ks: Val, p: i64, blks: Vec<Val>, pc: Val, def_m: Val, vt: Val, nn_m: Val, l1: Val, wl: Val) -> Val {
    if ks.is_none() {
        wl
    } else {
        let k = head(ks);
        let nn1 = xa_air_r3lp_nn_edge(p, k, blks, pc, def_m, vt, nn_m, l1);
        xa_air_r3lp_hdr_push(tail(ks), p, blks, pc, def_m, vt, nn_m, l1, cons(cons(k, nn1), wl))
    }
}

pub fn xa_air_r3lp_fn_hdr_safe_p_ex(fn_: Val, blks: Vec<Val>, nb: i64, lp_m: Val, l1: Val) -> Val {
    let bi = xa_air_fn_blkidx(fn_);
    let vt = xa_air_fn_valtbl(fn_);
    let pri = xa_air_opt_blks_pri(blks, bi);
    let rpo = nth(1, pri);
    let idom = nth(2, pri);
    if (!(xa_list_len(rpo) == nb)) {
        None
    } else {
        let pc = xa_air_opt_l_dp_pred_counts(blks, 0, nb, bi, HashMap::new());
        let kids = xa_air_r3ic_build_kids(1, nb, idom, HashMap::new());
        let def_m = nth(
            0,
            xa_air_r1_scan_blks(blks, 0, nb, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new())
        );
        let m8_m = xa_air_r6_r3lp_collect_m8(blks, nb, def_m, vt);
        xa_air_r3lp_hdr_dfs(vec![cons(0, HashMap::new())], blks, nb, kids, idom, pc, def_m, lp_m, vt, l1, m8_m)
    }
}

// local
fn xa_air_r3lp_fn_hdr_safe_p(fn_: Val, blks: Vec<Val>, nb: i64, lp_m: Val) -> Val {
    xa_air_r3lp_fn_hdr_safe_p_ex(fn_, blks, nb, lp_m, None)
}

/// Seed `eqm` with `p0nm` + dsts of direct calls to `lp-m` functions whose arg 0 is in `eqm`, plus phis of `eqm`.
// local
fn xa_air_r3lp_eq_calls(blks: Vec<Val>, b: i64, nb: i64, lp_m: Val, eqm: Val, chg: Val) -> Val {
    if (b >= nb) {
        cons(eqm, chg)
    } else {
        let r = xa_air_r3lp_eq_cis(xa_air_blk_insts(al_vec_ref(blks, b)), 0, (xa_air_blk_insts(al_vec_ref(blks, b))).len(), lp_m, eqm, chg);
        xa_air_r3lp_eq_calls(blks, al_wrap((b + 1)), nb, lp_m, head(r), tail(r))
    }
}

// local
fn xa_air_r3lp_eq_cis(iv: Vec<Val>, i: i64, n: i64, lp_m: Val, eqm: Val, chg: Val) -> Val {
    if (i >= n) {
        cons(eqm, chg)
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let ds = xa_air_inst_dsts(ins);
        let dnm = if (((op == "call") || (op == "call.u")) &&
                pairp(ds) &&
                tail(ds).is_none() &&
                (xa_list_len(as_) >= 2) &&
                al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) &&
                lp_m.contains_key(xa_air_v_op_arg1(head(as_)).to_string()) &&
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
                eqm.contains_key(xa_air_v_op_arg1(nth(1, as_)))) {
            xa_air_v_param_name(head(ds))
        } else {
            None
        };
        if (dnm.is_none() || eqm.contains_key(dnm)) {
            xa_air_r3lp_eq_cis(iv, al_wrap((i + 1)), n, lp_m, eqm, chg)
        } else {
            xa_air_r3lp_eq_cis(iv, al_wrap((i + 1)), n, lp_m, map_put(eqm, dnm, true), true)
        }
    }
}

// local
fn xa_air_r3lp_eq_fix(blks: Val, nb: i64, lp_m: Val, ks: Val, pm: Val, eqm: Val, rem: i64) -> Val {
    if (rem <= 0) {
        eqm
    } else {
        let r1 = xa_air_r3lp_eq_calls(blks, 0, nb, lp_m, eqm, None);
        let r2 = xa_air_r3lp_eq_step(ks, pm, head(r1), tail(r1));
        if al_truthy(&(tail(r2))) {
            xa_air_r3lp_eq_fix(blks, nb, lp_m, ks, pm, head(r2), al_wrap((rem - 1)))
        } else {
            head(r2)
        }
    }
}

/// True when every `ret` returns a value in `eqm` and every `tailcall` targets `self-nm` or a callee in `lp-m` with arg 0 in `eqm`.
// local
fn xa_air_r3lp_blks_ret0_p(blocks: Vec<Val>, b: i64, nb: i64, self_nm: Val, lp_m: Val, eqm: Val) -> Val {
    if (b >= nb) {
        true
    } else {
        let blk = al_vec_ref(blocks, b);
        let tm = xa_air_blk_term(blk);
        let top = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
        if (top == "ret") {
            let as_ = xa_air_term_args(tm);
            if (pairp(as_) &&
                tail(as_).is_none() &&
                al_eq(xa_air_v_op_tag(head(as_)), sym("var")) &&
                eqm.contains_key(xa_air_v_op_arg1(head(as_)))) {
                xa_air_r3lp_blks_ret0_p(blocks, al_wrap((b + 1)), nb, self_nm, lp_m, eqm)
            } else {
                None
            }
        } else if ((top == "tailcall") || (top == "tailcall.u")) {
            let as_ = xa_air_term_args(tm);
            if ((xa_list_len(as_) >= 2) &&
                al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) &&
                al_truthy(&({
                    let cnm = xa_air_v_op_arg1(head(as_)).to_string();
                    ((cnm == self_nm) || lp_m.contains_key(cnm))
                })) &&
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
                eqm.contains_key(xa_air_v_op_arg1(nth(1, as_)))) {
                xa_air_r3lp_blks_ret0_p(blocks, al_wrap((b + 1)), nb, self_nm, lp_m, eqm)
            } else {
                None
            }
        } else if ((top == "tailcall.ind") || (top == "tailcall.rt")) {
            None
        } else {
            xa_air_r3lp_blks_ret0_p(blocks, al_wrap((b + 1)), nb, self_nm, lp_m, eqm)
        }
    }
}

// local
fn xa_air_r3lp_collect_step(fns: Val, ptw_m: Val, bad_m: Val, lp_m: Val, chg: Val) -> Val {
    if fns.is_none() {
        cons(lp_m, chg)
    } else {
        let fn_ = head(fns);
        let nm = xa_air_fn_name(fn_);
        let at = xa_air_fn_attrs(fn_);
        let blks = xa_air_fn_blocks(fn_);
        let nb = blks.len();
        let ps0 = (if (nb >= 1) { xa_air_blk_params(blks[0]) } else { None });
        let p0nm = (if pairp(ps0) { xa_air_v_param_name(head(ps0)) } else { None });
        let vis_ok = if (!bad_m.contains_key(nm)) {
            if (!(al_truthy(&(xa_air_v_has_attr_p(at, "ffi-export"))))) {
                if ptw_m.contains_key(nm) {
                    true
                } else {
                    al_or(xa_air_v_has_attr_p(at, "mod-local"), || xa_air_v_has_attr_p(at, "closed-world"))
                }
            } else {
                None
            }
        } else {
            None
        };
        let ok0 = if al_truthy(&(vis_ok)) {
            if (!lp_m.contains_key(nm)) {
                if (xa_list_len(xa_air_fn_rets(fn_)) == 1) {
                    (if (!p0nm.is_none()) { xa_air_r3lp_fn_hdr_safe_p(fn_, blks, nb, lp_m) } else { None })
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        };
        let pm = if al_truthy(&(ok0)) {
            xa_air_r3lp_scan_blks(blks, 0, nb, xa_air_fn_blkidx(fn_), HashMap::new())
        } else {
            None
        };
        let eqm = if al_truthy(&(ok0)) {
            xa_air_r3lp_eq_fix(blks, nb, lp_m, map_keys(pm), pm, map_put(HashMap::new(), p0nm, true), 8)
        } else {
            None
        };
        let p0_eds = if al_truthy(&(ok0)) {
            xa_air_uiv_in_edges(blks, 0, nb, xa_air_blk_name(blks[0]).to_string(), 0, None)
        } else {
            None
        };
        let b0_ok = (if p0_eds.is_none() { true } else { xa_air_r3lp_eds_in_eqm_p(p0_eds, eqm) });
        let ok = if al_truthy(&(ok0)) {
            (if al_truthy(&(b0_ok)) { xa_air_r3lp_blks_ret0_p(blks, 0, nb, nm, lp_m, eqm) } else { None })
        } else {
            None
        };
        xa_air_r3lp_collect_step(tail(fns), ptw_m, bad_m, (if al_truthy(&(ok)) { map_put(lp_m, nm, true) } else { lp_m }), (if al_truthy(&(chg)) { chg } else { ok }))
    }
}

// local
fn xa_air_r3lp_collect(fns: Val, ptw_m: Val, bad_m: Val, lp_m: Val, rem: i64) -> Val {
    if (rem <= 0) {
        lp_m
    } else {
        let r = xa_air_r3lp_collect_step(fns, ptw_m, bad_m, lp_m, None);
        if al_truthy(&(tail(r))) {
            xa_air_r3lp_collect(fns, ptw_m, bad_m, head(r), al_wrap((rem - 1)))
        } else {
            head(r)
        }
    }
}

// local
fn xa_air_r3lp_len_fact(fs: Val) -> Val {
    if fs.is_none() {
        None
    } else if (pairp(head(fs)) && (head(head(fs)).to_string() == "len-is")) {
        head(fs)
    } else {
        xa_air_r3lp_len_fact(tail(fs))
    }
}

// local
fn xa_air_r3lp_add_facts(vs: Val, fs: Val) -> Val {
    if vs.is_none() {
        fs
    } else {
        let v = head(vs);
        let vfs = xa_air_v_param_facts(v);
        let lf = (if al_truthy(&(xa_air_dp_vec_kind_p(vfs))) { xa_air_r3lp_len_fact(vfs) } else { None });
        xa_air_r3lp_add_facts(tail(vs), (if lf.is_none() { fs } else { map_put(fs, xa_air_v_param_name(v), lf) }))
    }
}

// local
fn xa_air_r3lp_init_blks(blks: Vec<Val>, b: i64, nb: i64, acc: Val) -> Val {
    if (b >= nb) {
        acc
    } else {
        let blk = al_vec_ref(blks, b);
        let a1 = xa_air_r3lp_add_facts(xa_air_blk_params(blk), acc);
        xa_air_r3lp_init_blks(blks, al_wrap((b + 1)), nb, xa_air_r3lp_init_is(xa_air_blk_insts(blk), 0, xa_air_blk_insts(blk).len(), a1))
    }
}

// local
fn xa_air_r3lp_init_is(iv: Vec<Val>, i: i64, n: i64, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        let ins = al_vec_ref(iv, i);
        let ds = xa_air_inst_dsts(ins);
        let ifs = xa_air_inst_facts(ins);
        let lf = (if al_truthy(&(xa_air_dp_vec_kind_p(ifs))) { xa_air_r3lp_len_fact(ifs) } else { None });
        xa_air_r3lp_init_is(iv, al_wrap((i + 1)), n, if (pairp(ds) && tail(ds).is_none() && (!lf.is_none())) {
            map_put(acc, xa_air_v_param_name(head(ds)), lf)
        } else {
            acc
        })
    }
}

// local
fn xa_air_r3lp_edge_len(vs: Val, lmap: Val, pn: Val, cur: Val) -> Val {
    if vs.is_none() {
        cur
    } else if (head(vs) == pn) {
        xa_air_r3lp_edge_len(tail(vs), lmap, pn, cur)
    } else {
        let lf = lmap.get(head(vs));
        if lf.is_none() {
            None
        } else if cur.is_none() {
            xa_air_r3lp_edge_len(tail(vs), lmap, pn, lf)
        } else if (cur == lf) {
            xa_air_r3lp_edge_len(tail(vs), lmap, pn, cur)
        } else {
            None
        }
    }
}

// local
fn xa_air_r3lp_prop_calls(blks: Vec<Val>, b: i64, nb: i64, lp_m: Val, lmap: Val, chg: Val) -> Val {
    if (b >= nb) {
        cons(lmap, chg)
    } else {
        let r = xa_air_r3lp_prop_cis(xa_air_blk_insts(al_vec_ref(blks, b)), 0, (xa_air_blk_insts(al_vec_ref(blks, b))).len(), lp_m, lmap, chg);
        xa_air_r3lp_prop_calls(blks, al_wrap((b + 1)), nb, lp_m, head(r), tail(r))
    }
}

// local
fn xa_air_r3lp_prop_cis(iv: Vec<Val>, i: i64, n: i64, lp_m: Val, lmap: Val, chg: Val) -> Val {
    if (i >= n) {
        cons(lmap, chg)
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let ds = xa_air_inst_dsts(ins);
        let dnm = if (((op == "call") || (op == "call.u")) &&
                pairp(ds) &&
                tail(ds).is_none() &&
                (xa_list_len(as_) >= 2) &&
                al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) &&
                lp_m.contains_key(xa_air_v_op_arg1(head(as_)).to_string()) &&
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))) {
            xa_air_v_param_name(head(ds))
        } else {
            None
        };
        let lf = if ((!dnm.is_none()) && (!lmap.contains_key(dnm))) {
            lmap.get(xa_air_v_op_arg1(nth(1, as_)))
        } else {
            None
        };
        if lf.is_none() {
            xa_air_r3lp_prop_cis(iv, al_wrap((i + 1)), n, lp_m, lmap, chg)
        } else {
            xa_air_r3lp_prop_cis(iv, al_wrap((i + 1)), n, lp_m, map_put(lmap, dnm, lf), true)
        }
    }
}

// local
fn xa_air_r3lp_prop_ps(ks: Val, pm: Val, lmap: Val, chg: Val) -> Val {
    if ks.is_none() {
        cons(lmap, chg)
    } else {
        let k = head(ks);
        let vs = pm.get(k);
        if (lmap.contains_key(k) || al_eq(vs, sym("bad")) || vs.is_none()) {
            xa_air_r3lp_prop_ps(tail(ks), pm, lmap, chg)
        } else {
            let lf = xa_air_r3lp_edge_len(vs, lmap, k, None);
            if lf.is_none() {
                xa_air_r3lp_prop_ps(tail(ks), pm, lmap, chg)
            } else {
                xa_air_r3lp_prop_ps(tail(ks), pm, map_put(lmap, k, lf), true)
            }
        }
    }
}

/// Mark every parameter in `ps` as `'bad` in `pm` so intraprocedural CFG-edge propagation never stamps them.
// local
fn xa_air_r3lp_mark_ps_bad(ps: Val, pm: Val) -> Val {
    if ps.is_none() {
        pm
    } else {
        xa_air_r3lp_mark_ps_bad(tail(ps), map_put(pm, xa_air_v_param_name(head(ps)), sym("bad")))
    }
}

/// Exclude block-0 entry parameters (which receive caller arguments) and `handler` parameters from phi fact inference.
// local
fn xa_air_r3lp_mask_unsafe_pm(blks: Vec<Val>, b: i64, nb: i64, pm: Val) -> Val {
    if (b >= nb) {
        pm
    } else {
        let blk = al_vec_ref(blks, b);
        let pm1 = if ((b == 0) || al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")))) {
            xa_air_r3lp_mark_ps_bad(xa_air_blk_params(blk), pm)
        } else {
            pm
        };
        xa_air_r3lp_mask_unsafe_pm(blks, al_wrap((b + 1)), nb, pm1)
    }
}

/// Bounded fixpoint loop propagating `(len-is K)` / `(kind K)` across `lp-m` call sites and non-entry CFG phis.
// local
fn xa_air_r3lp_fix_loop(blks: Val, nb: i64, lp_m: Val, pm: Val, ks: Val, lmap: Val, rem: i64) -> Val {
    if (rem <= 0) {
        lmap
    } else {
        let r1 = xa_air_r3lp_prop_calls(blks, 0, nb, lp_m, lmap, None);
        let r2 = xa_air_r3lp_prop_ps(ks, pm, head(r1), tail(r1));
        if al_truthy(&(tail(r2))) {
            xa_air_r3lp_fix_loop(blks, nb, lp_m, pm, ks, head(r2), al_wrap((rem - 1)))
        } else {
            head(r2)
        }
    }
}

/// Run bounded intraprocedural fact fixpoint after masking entry and handler parameters in `pm`.
// local
fn xa_air_r3lp_fix(blks: Val, nb: i64, lp_m: Val, pm: Val, ks: Val, lmap: Val, rem: i64) -> Val {
    xa_air_r3lp_fix_loop(blks, nb, lp_m, xa_air_r3lp_mask_unsafe_pm(blks, 0, nb, pm), ks, lmap, rem)
}

// local
fn xa_air_r3lp_rw_ps(ps: Val, lmap: Val, acc: Val, chg: Val) -> Val {
    if ps.is_none() {
        cons(reverse(acc), chg)
    } else {
        let p = head(ps);
        let pn = xa_air_v_param_name(p);
        let lf = lmap.get(pn);
        if (lf.is_none() || (!xa_air_r3lp_len_fact(xa_air_v_param_facts(p)).is_none())) {
            xa_air_r3lp_rw_ps(tail(ps), lmap, cons(p, acc), chg)
        } else {
            xa_air_r3lp_rw_ps(tail(ps), lmap, cons(vec![pn, xa_air_v_param_type(p), cons(lf, xa_air_v_param_facts(p))], acc), true)
        }
    }
}

// local
fn xa_air_r3lp_rw_is(iv: Vec<Val>, i: i64, n: i64, lmap: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        cons((if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { iv }), chg)
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let ds = xa_air_inst_dsts(ins);
        let is_ll = (
            (op == "l.load") &&
            (
                pairp(ds) &&
                (
                    tail(ds).is_none() &&
                    (
                        (xa_list_len(as_) == 3) &&
                        (
                            xa_air_inst_attrs(ins).is_none() &&
                            (
                                xa_air_inst_facts(ins).is_none() &&
                                (
                                    al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
                                    (
                                        ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "i64") &&
                                        (
                                            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
                                            (al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) && (xa_air_v_op_arg1(nth(2, as_)) == 3))
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        );
        let llf = (if al_truthy(&(is_ll)) { lmap.get(xa_air_v_op_arg1(nth(1, as_))) } else { None });
        let llk = if (pairp(llf) && pairp(tail(llf)) && al_truthy(&(xa_air_s3_fixnum_p(head(tail(llf)))))) {
            head(tail(llf))
        } else {
            None
        };
        if (!llk.is_none()) {
            xa_air_r3lp_rw_is(iv, al_wrap((i + 1)), n, lmap, cons(
                xa_air_mk_inst(
                    ds,
                    "l.add",
                    vec![vec![sym("imm-i"), llk], vec![sym("imm-i"), 0]],
                    None,
                    xa_air_inst_src(ins),
                    None
                ),
                acc
            ), true)
        } else {
            let dnm = if (pairp(ds) && tail(ds).is_none() && xa_air_r3lp_len_fact(xa_air_inst_facts(ins)).is_none()) {
                xa_air_v_param_name(head(ds))
            } else {
                None
            };
            let lf = (if dnm.is_none() { None } else { lmap.get(dnm) });
            if lf.is_none() {
                xa_air_r3lp_rw_is(iv, al_wrap((i + 1)), n, lmap, cons(ins, acc), chg)
            } else {
                xa_air_r3lp_rw_is(iv, al_wrap((i + 1)), n, lmap, cons(
                    xa_air_mk_inst(
                        ds,
                        xa_air_inst_op(ins),
                        as_,
                        cons(lf, xa_air_inst_facts(ins)),
                        xa_air_inst_src(ins),
                        xa_air_inst_attrs(ins)
                    ),
                    acc
                ), true)
            }
        }
    }
}

// local
fn xa_air_r3lp_rw_fn(fn_: Val, lp_m: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) {
        fn_
    } else {
        let blks = xa_air_fn_blocks(fn_);
        let nb = blks.len();
        let l0 = xa_air_r3lp_init_blks(blks, 0, nb, HashMap::new());
        if ((l0.len() == 0) || (!(al_truthy(&(xa_air_r3lp_fn_hdr_safe_p(fn_, blks, nb, lp_m)))))) {
            fn_
        } else {
            let pm = xa_air_r3lp_scan_blks(blks, 0, nb, xa_air_fn_blkidx(fn_), HashMap::new());
            let l1 = xa_air_r3lp_fix(blks, nb, lp_m, pm, map_keys(pm), l0, 8);
            let r = xa_air_r3lp_rw_blks(blks, 0, nb, l1, None, None);
            if al_truthy(&(tail(r))) {
                xa_air_opt_l_fn_post_ro(xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn_, head(r))), None)
            } else {
                fn_
            }
        }
    }
}

// local
fn xa_air_r3lp_rw_blks(blks: Vec<Val>, b: i64, nb: i64, lmap: Val, acc: Val, chg: Val) -> Val {
    if (b >= nb) {
        cons(xa_air_list_to_vec(reverse(acc)), chg)
    } else {
        let blk = al_vec_ref(blks, b);
        let rp = if (b == 0) {
            cons(xa_air_blk_params(blk), None)
        } else {
            xa_air_r3lp_rw_ps(xa_air_blk_params(blk), lmap, None, None)
        };
        let ri = xa_air_r3lp_rw_is(xa_air_blk_insts(blk), 0, xa_air_blk_insts(blk).len(), lmap, None, None);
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
        xa_air_r3lp_rw_blks(blks, al_wrap((b + 1)), nb, lmap, cons(nbk, acc), (if al_truthy(&(chg)) { chg } else { c1 }))
    }
}

// local
fn xa_air_r3lp_mark_syms(ops: Val, bad_m: Val) -> Val {
    if ops.is_none() {
        bad_m
    } else {
        let o = head(ops);
        let tg = xa_air_v_op_tag(o);
        if al_eq(tg, sym("imm-sym")) {
            xa_air_r3lp_mark_syms(tail(ops), map_put(bad_m, xa_air_v_op_arg1(o).to_string(), true))
        } else if al_eq(tg, sym("blk-ref")) {
            xa_air_r3lp_mark_syms(xa_append_fast(nth(2, o), tail(ops)), bad_m)
        } else if al_eq(tg, sym("sw-arm")) {
            xa_air_r3lp_mark_syms(cons(nth(2, o), tail(ops)), bad_m)
        } else {
            xa_air_r3lp_mark_syms(tail(ops), bad_m)
        }
    }
}

// local
fn xa_air_r3lp_call_len_add(cnm: Val, as_: Val, self_nm: Val, p0nm: Val, vt: Val, cs_m: Val) -> Val {
    if (as_.is_none() || (!(al_eq(xa_air_v_op_tag(head(as_)), sym("var"))))) {
        map_put(cs_m, cnm, sym("bad"))
    } else {
        let anm = xa_air_v_op_arg1(head(as_));
        if ((cnm == self_nm) && (anm == p0nm)) {
            cs_m
        } else {
            let lf = xa_air_r3lp_len_fact(xa_air_v_val_facts(anm, vt));
            let cur = cs_m.get(cnm);
            if lf.is_none() {
                map_put(cs_m, cnm, sym("bad"))
            } else if al_eq(cur, sym("bad")) {
                cs_m
            } else if cur.is_none() {
                map_put(cs_m, cnm, lf)
            } else if (cur == lf) {
                cs_m
            } else {
                map_put(cs_m, cnm, sym("bad"))
            }
        }
    }
}

// local
fn xa_air_r3lp_scan_c_is(iv: Vec<Val>, i: i64, n: i64, self_nm: Val, p0nm: Val, vt: Val, cs_m: Val, bad_m: Val) -> Val {
    if (i >= n) {
        cons(cs_m, bad_m)
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let is_c = (
            ((op == "call") || (op == "call.u")) &&
            (pairp(as_) && al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")))
        );
        let cs1 = if al_truthy(&(is_c)) {
            xa_air_r3lp_call_len_add(xa_air_v_op_arg1(head(as_)).to_string(), tail(as_), self_nm, p0nm, vt, cs_m)
        } else {
            cs_m
        };
        let bm1 = xa_air_r3lp_mark_syms((if al_truthy(&(is_c)) { tail(as_) } else { as_ }), bad_m);
        xa_air_r3lp_scan_c_is(iv, al_wrap((i + 1)), n, self_nm, p0nm, vt, cs1, bm1)
    }
}

// local
fn xa_air_r3lp_scan_c_blks(blks: Vec<Val>, b: i64, nb: i64, self_nm: Val, p0nm: Val, vt: Val, cs_m: Val, bad_m: Val) -> Val {
    if (b >= nb) {
        cons(cs_m, bad_m)
    } else {
        let blk = al_vec_ref(blks, b);
        let r = xa_air_r3lp_scan_c_is(xa_air_blk_insts(blk), 0, xa_air_blk_insts(blk).len(), self_nm, p0nm, vt, cs_m, bad_m);
        let tm = xa_air_blk_term(blk);
        let top = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
        let tas = (if tm.is_none() { None } else { xa_air_term_args(tm) });
        let is_tc = (
            ((top == "tailcall") || (top == "tailcall.u")) &&
            (pairp(tas) && al_eq(xa_air_v_op_tag(head(tas)), sym("imm-sym")))
        );
        let cs1 = if al_truthy(&(is_tc)) {
            xa_air_r3lp_call_len_add(xa_air_v_op_arg1(head(tas)).to_string(), tail(tas), self_nm, p0nm, vt, head(r))
        } else {
            head(r)
        };
        let bm1 = xa_air_r3lp_mark_syms((if al_truthy(&(is_tc)) { tail(tas) } else { tas }), tail(r));
        xa_air_r3lp_scan_c_blks(blks, al_wrap((b + 1)), nb, self_nm, p0nm, vt, cs1, bm1)
    }
}

// local
fn xa_air_r3lp_scan_c_fns(fns: Val, cs_m: Val, bad_m: Val) -> Val {
    if fns.is_none() {
        cons(cs_m, bad_m)
    } else {
        let fn_ = head(fns);
        let blks = xa_air_fn_blocks(fn_);
        let nb = blks.len();
        let ps0 = (if (nb >= 1) { xa_air_blk_params(blks[0]) } else { None });
        let p0nm = (if pairp(ps0) { xa_air_v_param_name(head(ps0)) } else { "" });
        let r = xa_air_r3lp_scan_c_blks(blks, 0, nb, xa_air_fn_name(fn_), p0nm, xa_air_fn_valtbl(fn_), cs_m, bad_m);
        xa_air_r3lp_scan_c_fns(tail(fns), head(r), tail(r))
    }
}

/// Verify every internal back-edge targeting `b0` passes a value proven equivalent in length to `p0nm` (in `eqm`).
// local
fn xa_air_r3lp_b0_in_ok_p(fn_: Val, blks: Vec<Val>, nb: i64, bi: Val, b0nm: Val, p0nm: Val, lp_m: Val) -> Val {
    let eds = xa_air_uiv_in_edges(blks, 0, nb, b0nm, 0, None);
    if eds.is_none() {
        true
    } else if (!(al_truthy(&(xa_air_r3lp_fn_hdr_safe_p(fn_, blks, nb, lp_m))))) {
        None
    } else {
        let pm = xa_air_r3lp_scan_blks(blks, 0, nb, bi, HashMap::new());
        let eqm = xa_air_r3lp_eq_fix(blks, nb, lp_m, map_keys(pm), pm, map_put(HashMap::new(), p0nm, true), 8);
        xa_air_r3lp_eds_in_eqm_p(eds, eqm)
    }
}

// local
fn xa_air_r3lp_eds_in_eqm_p(eds: Val, eqm: Val) -> Val {
    if eds.is_none() {
        true
    } else {
        let o = tail(head(eds));
        if (al_eq(xa_air_v_op_tag(o), sym("var")) && eqm.contains_key(xa_air_v_op_arg1(o))) {
            xa_air_r3lp_eds_in_eqm_p(tail(eds), eqm)
        } else {
            None
        }
    }
}

// local
fn xa_air_r3lp_add_p0_fns(fns: Val, ptw_m: Val, cs_m: Val, bad_m: Val, lp_m: Val, acc: Val, chg: Val) -> Val {
    if fns.is_none() {
        cons((if al_truthy(&(chg)) { reverse(acc) } else { None }), chg)
    } else {
        let fn_ = head(fns);
        let nm = xa_air_fn_name(fn_);
        let at = xa_air_fn_attrs(fn_);
        let blks = xa_air_fn_blocks(fn_);
        let nb = blks.len();
        let lf = cs_m.get(nm);
        let ps0 = (if (nb >= 1) { xa_air_blk_params(blks[0]) } else { None });
        let ok = if (!lf.is_none()) {
            if (!(al_eq(lf, sym("bad")))) {
                if (!bad_m.contains_key(nm)) {
                    if al_truthy(&(if ptw_m.contains_key(nm) {
                            true
                        } else {
                            al_or(xa_air_v_has_attr_p(at, "mod-local"), || xa_air_v_has_attr_p(at, "closed-world"))
                        })) {
                        if al_truthy(&(xa_air_opt_loop_enabled_p(fn_))) {
                            if pairp(ps0) {
                                if (!(al_truthy(&(xa_air_v_has_attr_p(at, "entry"))))) {
                                    if (!(al_truthy(&(xa_air_v_has_attr_p(at, "ffi-export"))))) {
                                        if (!(al_truthy(&(xa_air_v_has_attr_p(at, "wproof-body"))))) {
                                            if al_truthy(&(xa_air_dp_vec_kind_p(xa_air_v_param_facts(head(ps0))))) {
                                                if xa_air_r3lp_len_fact(xa_air_v_param_facts(head(ps0))).is_none() {
                                                    xa_air_r3lp_b0_in_ok_p(fn_, blks, nb, xa_air_fn_blkidx(fn_), xa_air_blk_name(blks[0]).to_string(), xa_air_v_param_name(head(ps0)), lp_m)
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
        if (!al_truthy(&(ok))) {
            xa_air_r3lp_add_p0_fns(tail(fns), ptw_m, cs_m, bad_m, lp_m, cons(fn_, acc), chg)
        } else {
            let b0 = blks[0];
            let p0 = head(ps0);
            let np0 = vec![xa_air_v_param_name(p0), xa_air_v_param_type(p0), cons(lf, xa_air_v_param_facts(p0))];
            let nps0 = cons(np0, tail(ps0));
            let nb0 = xa_air_mk_blk(
                0,
                xa_air_blk_name(b0),
                nps0,
                xa_air_blk_insts(b0),
                xa_air_blk_term(b0),
                xa_air_blk_attrs(b0)
            );
            let nblks = xa_air_r2_apply_edits(blks, 0, nb, map_put(HashMap::new(), 0, nb0), None);
            let fn1 = xa_air_mk_fn(
                nm,
                nps0,
                xa_air_fn_rets(fn_),
                xa_air_fn_effects(fn_),
                xa_air_fn_caps(fn_),
                nblks,
                xa_air_fn_valtbl(fn_),
                xa_air_fn_valord(fn_),
                xa_air_fn_blkidx(fn_),
                at
            );
            let nfn = xa_air_opt_l_fn_post_ro(xa_air_opt_rebuild_fn(fn1, nblks), None);
            xa_air_r3lp_add_p0_fns(tail(fns), ptw_m, cs_m, bad_m, lp_m, cons(nfn, acc), true)
        }
    }
}

// local
fn xa_air_r3lp_rounds(fns: Val, ptw_m: Val, lp_m: Val, dref: Val, rem: i64) -> Val {
    if (rem <= 0) {
        fns
    } else {
        let sc = xa_air_r3lp_scan_c_fns(fns, HashMap::new(), dref);
        let r1 = xa_air_r3lp_add_p0_fns(fns, ptw_m, head(sc), tail(sc), lp_m, None, None);
        let f1 = (if al_truthy(&(tail(r1))) { head(r1) } else { fns });
        let r2 = (if (lp_m.len() == 0) { cons(f1, None) } else { xa_air_r3lp_map_fns(f1, lp_m, None, None) });
        if ((!al_truthy(&(tail(r1)))) && (!al_truthy(&(tail(r2))))) {
            f1
        } else {
            xa_air_r3lp_rounds((if al_truthy(&(tail(r2))) { head(r2) } else { f1 }), ptw_m, lp_m, dref, al_wrap((rem - 1)))
        }
    }
}

pub fn xa_air_opt_r3_prop_len_ret_fns_data(fns: Val, mod_data: Val) -> Val {
    let dref = if mod_data.is_none() {
        HashMap::new()
    } else {
        xa_air_ipa2_scan_data(mod_data, HashMap::new())
    };
    let ptw_m = xa_air_r3_ptw_twins_map(fns);
    let bad0 = tail(xa_air_r3lp_scan_c_fns(fns, HashMap::new(), dref));
    xa_air_r3lp_rounds(fns, ptw_m, xa_air_r3lp_collect(fns, ptw_m, bad0, HashMap::new(), 6), dref, 6)
}

pub fn xa_air_opt_r3_prop_len_ret_fns(fns: Val) -> Val {
    xa_air_opt_r3_prop_len_ret_fns_data(fns, None)
}

// local
fn xa_air_r3lp_map_fns(fns: Val, lp_m: Val, acc: Val, chg: Val) -> Val {
    if fns.is_none() {
        cons((if al_truthy(&(chg)) { reverse(acc) } else { None }), chg)
    } else {
        let f0 = head(fns);
        let f1 = xa_air_r3lp_rw_fn(f0, lp_m);
        xa_air_r3lp_map_fns(tail(fns), lp_m, cons(f1, acc), (if al_truthy(&(chg)) { chg } else { (!(al_eq(f1, f0))) }))
    }
}

/// R3-W5C: Intra-block & dominating redundant `l.storex` elimination: when `(l.storex (type i32) base idx 4 off v)`
/// stores back the exact `i32` value already loaded from `(base, idx, 4, off)` with zero intervening aliasing writes,
/// drop the no-op store (e.g. `Bounce` `x`-only bounce storing unchanged `yv` back to `b[idx+3]`).
/// Uses injective length-prefixed keys `(len(base):base:len(idx):idx:off)` and stores `(list base idx off dnm)`.
// local
fn xa_air_r3ds_key(base: Val, idx: Val, off: i64) -> Val {
    concat(base.len().to_string(), ":", base, ":", idx.len().to_string(), ":", idx, ":", off.to_string())
}

/// Retain ONLY entries with the EXACT same SSA `base` AND EXACT same SSA `idx` AND disjoint offset (`|e.off - off| >= 4`);
/// ALL entries with any different SSA base, any different SSA index, or overlapping offset are conservatively dropped!
// local
fn xa_air_r3ds_kill_base(lm: Val, base: Val, idx: Val, off: i64, same_idx_p: Val) -> Val {
    if (!al_truthy(&(same_idx_p))) {
        HashMap::new()
    } else {
        xa_air_r3ds_kill_k(map_keys(lm), lm, base, idx, off, HashMap::new())
    }
}

// local
fn xa_air_r3ds_kill_k(ks: Val, lm: Val, base: Val, idx: Val, off: i64, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let k = head(ks);
        let e = lm.get(k);
        let keep = (
            (nth(0, e) == base) &&
            ((nth(1, e) == idx) && ((al_wrap((nth(2, e) - off)) >= 4) || (al_wrap((off - nth(2, e))) >= 4)))
        );
        xa_air_r3ds_kill_k(tail(ks), lm, base, idx, off, (if al_truthy(&(keep)) { map_put(acc, k, e) } else { acc }))
    }
}

// local
fn xa_air_r3ds_pure_op_p(op: Val) -> Val {
    (
        (op == "l.load") ||
        (
            (op == "l.loadx") ||
            (
                (op == "l.val.bits") ||
                (
                    (op == "l.fix.word") ||
                    (
                        (op == "l.add") ||
                        (
                            (op == "l.sub") ||
                            (
                                (op == "l.mul") ||
                                (
                                    (op == "l.sar") ||
                                    (
                                        (op == "l.shl") ||
                                        (
                                            (op == "l.sext") ||
                                            (
                                                (op == "l.zext") ||
                                                (
                                                    (op == "l.trunc") ||
                                                    (
                                                        (op == "l.and") ||
                                                        (
                                                            (op == "l.or") ||
                                                            (
                                                                (op == "l.xor") ||
                                                                (
                                                                    (op == "l.eq") ||
                                                                    (
                                                                        (op == "l.ne") ||
                                                                        (
                                                                            (op == "l.lt") ||
                                                                            (
                                                                                (op == "l.le") ||
                                                                                (
                                                                                    (op == "l.gt") ||
                                                                                    (
                                                                                        (op == "l.ge") ||
                                                                                        (
                                                                                            (op == "l.ult") ||
                                                                                            (
                                                                                                (op == "l.ule") ||
                                                                                                ((op == "l.ugt") || ((op == "l.uge") || ((op == "l.select") || (op == "h.const"))))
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

// local
fn xa_air_r3ds_scan_is(iv: Vec<Val>, i: i64, n: i64, lm: Val, sx_m: Val, tr_m: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        cons((if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { iv }), chg)
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let ds = xa_air_inst_dsts(ins);
        let dnm = (if (pairp(ds) && tail(ds).is_none()) { xa_air_v_param_name(head(ds)) } else { None });
        if ((op == "l.loadx") &&
            (!dnm.is_none()) &&
            (xa_list_len(as_) == 5) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
            ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "i32") &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(3, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(3, as_)) == 4) &&
            al_eq(xa_air_v_op_tag(nth(4, as_)), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(4, as_)))))) {
            let b = xa_air_v_op_arg1(nth(1, as_));
            let idx = xa_air_v_op_arg1(nth(2, as_));
            let off = xa_air_v_op_arg1(nth(4, as_));
            let k = xa_air_r3ds_key(b, idx, off);
            xa_air_r3ds_scan_is(iv, al_wrap((i + 1)), n, map_put(lm, k, vec![b, idx, off, dnm]), sx_m, tr_m, cons(ins, acc), chg)
        } else if ((op == "l.sext") &&
            (!dnm.is_none()) &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))) {
            xa_air_r3ds_scan_is(iv, al_wrap((i + 1)), n, lm, map_put(sx_m, dnm, xa_air_v_op_arg1(nth(1, as_))), tr_m, cons(ins, acc), chg)
        } else if ((op == "l.trunc") &&
            (!dnm.is_none()) &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
            ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "i32") &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))) {
            let src = xa_air_v_op_arg1(nth(1, as_));
            let orig = sx_m.get(src);
            xa_air_r3ds_scan_is(iv, al_wrap((i + 1)), n, lm, sx_m, (if orig.is_none() { tr_m } else { map_put(tr_m, dnm, orig) }), cons(ins, acc), chg)
        } else if ((op == "l.storex") &&
            (xa_list_len(as_) == 6) &&
            xa_air_inst_attrs(ins).is_none() &&
            xa_air_inst_facts(ins).is_none() &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
            ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "i32") &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(3, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(3, as_)) == 4) &&
            al_eq(xa_air_v_op_tag(nth(4, as_)), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(4, as_))))) &&
            al_eq(xa_air_v_op_tag(nth(5, as_)), sym("var"))) {
            let b = xa_air_v_op_arg1(nth(1, as_));
            let idx = xa_air_v_op_arg1(nth(2, as_));
            let off = xa_air_v_op_arg1(nth(4, as_));
            let v = xa_air_v_op_arg1(nth(5, as_));
            let orig = {
                let t0 = tr_m.get(v);
                if t0.is_none() {
                    v
                } else {
                    t0
                }
            };
            let e = lm.get(xa_air_r3ds_key(b, idx, off));
            if ((!e.is_none()) && (nth(3, e) == orig)) {
                xa_air_r3ds_scan_is(iv, al_wrap((i + 1)), n, lm, sx_m, tr_m, acc, true)
            } else {
                xa_air_r3ds_scan_is(iv, al_wrap((i + 1)), n, xa_air_r3ds_kill_base(lm, b, idx, off, true), sx_m, tr_m, cons(ins, acc), chg)
            }
        } else if al_truthy(&(xa_air_r3ds_pure_op_p(op))) {
            xa_air_r3ds_scan_is(iv, al_wrap((i + 1)), n, lm, sx_m, tr_m, cons(ins, acc), chg)
        } else {
            xa_air_r3ds_scan_is(iv, al_wrap((i + 1)), n, HashMap::new(), sx_m, tr_m, cons(ins, acc), chg)
        }
    }
}

// local
fn xa_air_r3ds_dom_chain(b: i64, idom: Val, pred_cnt: Val, rem: i64, acc: Val) -> Val {
    let p = idom.get(b);
    if ((rem <= 0) || p.is_none() || (p < 0) || (p == b)) {
        acc
    } else {
        let a1 = cons(p, acc);
        if (pred_cnt.get(p) == 1) {
            xa_air_r3ds_dom_chain(p, idom, pred_cnt, al_wrap((rem - 1)), a1)
        } else {
            a1
        }
    }
}

// local
fn xa_air_r3ds_dom_fold(ps: Val, blks: Vec<Val>, lm: Val, sx_m: Val, tr_m: Val) -> Val {
    if ps.is_none() {
        vec![lm, sx_m, tr_m]
    } else {
        let piv = xa_air_blk_insts(al_vec_ref(blks, head(ps)));
        let st = xa_air_r3ds_collect_blk(piv, 0, piv.len(), lm, sx_m, tr_m);
        xa_air_r3ds_dom_fold(tail(ps), blks, nth(0, st), nth(1, st), nth(2, st))
    }
}

// local
fn xa_air_r3ds_dom_in(blks: Vec<Val>, b: i64, idom: Val, pred_cnt: Val) -> Val {
    xa_air_r3ds_dom_fold(xa_air_r3ds_dom_chain(b, idom, pred_cnt, 4, None), blks, HashMap::new(), HashMap::new(), HashMap::new())
}

// local
fn xa_air_r3ds_collect_blk(iv: Vec<Val>, i: i64, n: i64, lm: Val, sx_m: Val, tr_m: Val) -> Val {
    if (i >= n) {
        vec![lm, sx_m, tr_m]
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let ds = xa_air_inst_dsts(ins);
        let dnm = (if (pairp(ds) && tail(ds).is_none()) { xa_air_v_param_name(head(ds)) } else { None });
        if ((op == "l.loadx") &&
            (!dnm.is_none()) &&
            (xa_list_len(as_) == 5) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
            ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "i32") &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(3, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(3, as_)) == 4) &&
            al_eq(xa_air_v_op_tag(nth(4, as_)), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(4, as_)))))) {
            let b = xa_air_v_op_arg1(nth(1, as_));
            let idx = xa_air_v_op_arg1(nth(2, as_));
            let off = xa_air_v_op_arg1(nth(4, as_));
            let k = xa_air_r3ds_key(b, idx, off);
            xa_air_r3ds_collect_blk(iv, al_wrap((i + 1)), n, map_put(lm, k, vec![b, idx, off, dnm]), sx_m, tr_m)
        } else if ((op == "l.sext") &&
            (!dnm.is_none()) &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))) {
            xa_air_r3ds_collect_blk(iv, al_wrap((i + 1)), n, lm, map_put(sx_m, dnm, xa_air_v_op_arg1(nth(1, as_))), tr_m)
        } else if al_truthy(&(xa_air_r3ds_pure_op_p(op))) {
            xa_air_r3ds_collect_blk(iv, al_wrap((i + 1)), n, lm, sx_m, tr_m)
        } else {
            xa_air_r3ds_collect_blk(iv, al_wrap((i + 1)), n, HashMap::new(), sx_m, tr_m)
        }
    }
}

// local
fn xa_air_r3ds_blks(blks: Vec<Val>, b: i64, nb: i64, idom: Val, pred_cnt: Val, acc: Val, chg: Val) -> Val {
    if (b >= nb) {
        cons((if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { blks }), chg)
    } else {
        let blk = al_vec_ref(blks, b);
        let iv = xa_air_blk_insts(blk);
        let st = if ((b > 0) && (pred_cnt.get(b) == 1)) {
            xa_air_r3ds_dom_in(blks, b, idom, pred_cnt)
        } else {
            vec![HashMap::new(), HashMap::new(), HashMap::new()]
        };
        let r = xa_air_r3ds_scan_is(iv, 0, iv.len(), nth(0, st), nth(1, st), nth(2, st), None, None);
        let nbk = if al_truthy(&(tail(r))) {
            xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                head(r),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            )
        } else {
            blk
        };
        xa_air_r3ds_blks(blks, al_wrap((b + 1)), nb, idom, pred_cnt, cons(nbk, acc), (if al_truthy(&(chg)) { chg } else { tail(r) }))
    }
}

pub fn xa_air_opt_r3_dead_storex_fn(fn_: Val) -> Val {
    let blks = xa_air_fn_blocks(fn_);
    let nb = blks.len();
    if ((!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) ||
        (nb < 2) ||
        (nb > 128) ||
        al_truthy(&(xa_air_opt_has_handler_p(blks, 0, nb)))) {
        fn_
    } else {
        let bi = xa_air_fn_blkidx(fn_);
        let pc = xa_air_opt_l_dp_pred_counts(blks, 0, nb, bi, HashMap::new());
        let idom = nth(2, xa_air_opt_blks_pri(blks, bi));
        let r = xa_air_r3ds_blks(blks, 0, nb, idom, pc, None, None);
        if al_truthy(&(tail(r))) {
            xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn_, head(r)))
        } else {
            fn_
        }
    }
}

/// R3-W5D: Dominator-tree exact `i32`-range closure (`[-2^31, 2^31-1]`): folds `l.ge x -2^31`, `l.le x 2^31-1`,
/// `l.lt x -2^31`, `l.gt x 2^31-1` for sign-extended `i32`/`i16`/`i8`, zero-extended `i16`/`i8`/`b1`, `l.sar`,
/// bitwise `l.and`/`l.or`/`l.xor` of `i32` operands, and `l.select` of `i32` operands (eliminates ~180 overflow checks in Richards!).
// local
fn xa_air_r3ic_op_ok_p(op: Val, i32m: Val) -> Val {
    let t0 = xa_air_v_op_tag(op);
    if al_eq(t0, sym("var")) {
        i32m.contains_key(xa_air_v_op_arg1(op))
    } else if al_eq(t0, sym("imm-i")) {
        let k = xa_air_v_op_arg1(op);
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
fn xa_air_r3ic_dst_ok_p(op: Val, as_: Val, vt: Val, i32m: Val) -> Val {
    if ((op == "l.sext") && (xa_list_len(as_) == 2) && al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))) {
        let st = (xa_air_v_val_type(xa_air_v_op_arg1(nth(1, as_)), vt)).to_string();
        ((st == "i32") || ((st == "i16") || (st == "i8")))
    } else if ((op == "l.zext") && (xa_list_len(as_) == 2) && al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))) {
        let st = (xa_air_v_val_type(xa_air_v_op_arg1(nth(1, as_)), vt)).to_string();
        ((st == "i16") || ((st == "i8") || (st == "b1")))
    } else if ((op == "l.sar") &&
        (xa_list_len(as_) == 2) &&
        al_truthy(&(xa_air_r3ic_op_ok_p(nth(0, as_), i32m))) &&
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
        al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_))))) &&
        (xa_air_v_op_arg1(nth(1, as_)) >= 0) &&
        (xa_air_v_op_arg1(nth(1, as_)) <= 63)) {
        true
    } else if (((op == "l.or") || (op == "l.and") || (op == "l.xor")) && (xa_list_len(as_) == 2)) {
        if al_truthy(&(xa_air_r3ic_op_ok_p(nth(0, as_), i32m))) {
            xa_air_r3ic_op_ok_p(nth(1, as_), i32m)
        } else {
            None
        }
    } else if ((op == "l.select") && (xa_list_len(as_) == 3)) {
        if al_truthy(&(xa_air_r3ic_op_ok_p(nth(1, as_), i32m))) {
            xa_air_r3ic_op_ok_p(nth(2, as_), i32m)
        } else {
            None
        }
    } else {
        None
    }
}

// local
fn xa_air_r3ic_fold_cmp(op: Val, as_: Val, i32m: Val) -> Val {
    if ((xa_list_len(as_) == 2) &&
        al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
        i32m.contains_key(xa_air_v_op_arg1(nth(0, as_))) &&
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
        al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))))) {
        let k = xa_air_v_op_arg1(nth(1, as_));
        if ((op == "l.ge") && (k <= -2147483648)) {
            1
        } else if ((op == "l.le") && (k >= 2147483647)) {
            1
        } else if ((op == "l.lt") && (k <= -2147483648)) {
            0
        } else if ((op == "l.gt") && (k >= 2147483647)) {
            0
        } else {
            -1
        }
    } else {
        -1
    }
}

// local
fn xa_air_r3ic_insts(iv: Vec<Val>, i: i64, n: i64, i32m: Val, vt: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        vec![(if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { iv }), chg, i32m]
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let ds = xa_air_inst_dsts(ins);
        let dnm = (if (pairp(ds) && tail(ds).is_none()) { xa_air_v_param_name(head(ds)) } else { None });
        let i32m1 = if ((!dnm.is_none()) && al_truthy(&(xa_air_r3ic_dst_ok_p(op, as_, vt, i32m)))) {
            map_put(i32m, dnm, true)
        } else {
            i32m
        };
        let fv = if (pairp(ds) && tail(ds).is_none() && xa_air_inst_facts(ins).is_none()) {
            xa_air_r3ic_fold_cmp(op, as_, i32m1)
        } else {
            -1
        };
        if (fv >= 0) {
            let ni = xa_air_mk_inst(
                ds,
                "l.eq",
                vec![vec![sym("imm-i"), 0], vec![sym("imm-i"), (if (fv == 1) { 0 } else { 1 })]],
                None,
                xa_air_inst_src(ins),
                None
            );
            xa_air_r3ic_insts(iv, al_wrap((i + 1)), n, i32m1, vt, cons(ni, acc), true)
        } else {
            xa_air_r3ic_insts(iv, al_wrap((i + 1)), n, i32m1, vt, cons(ins, acc), chg)
        }
    }
}

// local
fn xa_air_r3ic_build_kids(b: i64, nb: i64, idom: Val, acc: Val) -> Val {
    if (b >= nb) {
        acc
    } else {
        let p = idom.get(b);
        xa_air_r3ic_build_kids(al_wrap((b + 1)), nb, idom, (if ((!p.is_none()) && (!(p == b))) { map_put(acc, p, cons(b, acc.get(p))) } else { acc }))
    }
}

// local
fn xa_air_r3ic_push(ks: Val, i32m: Val, wl: Val) -> Val {
    if ks.is_none() {
        wl
    } else {
        xa_air_r3ic_push(tail(ks), i32m, cons(cons(head(ks), i32m), wl))
    }
}

// local
fn xa_air_r3ic_dfs(wl: Val, blks: Vec<Val>, kids: Val, vt: Val, edits: Val, chg: Val) -> Val {
    if wl.is_none() {
        cons(edits, chg)
    } else {
        let e = head(wl);
        let b = head(e);
        let i32m0 = tail(e);
        let blk = al_vec_ref(blks, b);
        let iv = xa_air_blk_insts(blk);
        let r = xa_air_r3ic_insts(iv, 0, iv.len(), i32m0, vt, None, None);
        let chg1 = (if al_truthy(&(chg)) { chg } else { nth(1, r) });
        let ed1 = if al_truthy(&(nth(1, r))) {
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
        xa_air_r3ic_dfs(xa_air_r3ic_push(kids.get(b), nth(2, r), tail(wl)), blks, kids, vt, ed1, chg1)
    }
}

pub fn xa_air_opt_r3_fold_i32_cmp_fn(fn_: Val) -> Val {
    let blks = xa_air_fn_blocks(fn_);
    let nb = blks.len();
    let at = xa_air_fn_attrs(fn_);
    if ((!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) ||
        al_truthy(&(xa_air_v_has_attr_p(at, "wproof-body"))) ||
        (nb < 2)) {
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
            let kids = xa_air_r3ic_build_kids(1, nb, idom, HashMap::new());
            let r = xa_air_r3ic_dfs(vec![cons(0, HashMap::new())], blks, kids, vt, HashMap::new(), None);
            if (!al_truthy(&(tail(r)))) {
                fn_
            } else {
                xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn_, xa_air_r2_apply_edits(blks, 0, nb, head(r), None)))
            }
        }
    }
}

/// R3-W5E: Predecessor-Store -> Merge-Block-Load Phi Forwarding (partial `jump` fallback, up to 4 rounds).
/// When merge block `M` (`pred-cnt >= 2`, non-loop-header, non-handler, non-inst-tgt) starts with
/// `(= (d i32) (l.load (type i32) base (i off)))`, every predecessor `P` ending in `(l.store (type i32) base_P (i off) v_P)`
/// (zero intervening memory writes) passes `v_P` directly as a new `i32` block param on `M`; any remaining unconditional
/// `jump` predecessor `Q` materializes the exact same `l.load` right before `(jump M ...)` (0 speculative loads!).
// local
fn xa_air_r3pf_param_idx(ps: Val, nm: Val, idx: i64) -> Val {
    if ps.is_none() {
        -1
    } else if (xa_air_v_param_name(head(ps)) == nm) {
        idx
    } else {
        xa_air_r3pf_param_idx(tail(ps), nm, al_wrap((idx + 1)))
    }
}

// local
fn xa_air_r3pf_find_st(iv: Vec<Val>, i: i64, bnm: Val, off: i64) -> Val {
    if (i < 0) {
        None
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        if ((op == "l.store") &&
            (xa_list_len(as_) == 4) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
            ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "i32") &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == bnm) &&
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(2, as_)) == off)) {
            nth(3, as_)
        } else if al_truthy(&(xa_air_r3ds_pure_op_p(op))) {
            xa_air_r3pf_find_st(iv, al_wrap((i - 1)), bnm, off)
        } else {
            None
        }
    }
}

// local
fn xa_air_r3pf_edge_base(as_: Val, pidx: i64, bnm: Val) -> Val {
    if (pidx >= 0) {
        if ((pidx < xa_list_len(as_)) && al_eq(xa_air_v_op_tag(nth(pidx, as_)), sym("var"))) {
            xa_air_v_op_arg1(nth(pidx, as_))
        } else {
            None
        }
    } else {
        bnm
    }
}

// local
fn xa_air_r3pf_edge_val(blk: Vec<Val>, as_: Val, pidx: i64, bnm: Val, off: i64, vt: Val) -> Val {
    let eb = xa_air_r3pf_edge_base(as_, pidx, bnm);
    let v = (if eb.is_none() { None } else { xa_air_r3pf_find_st(blk, al_wrap((blk.len() - 1)), eb, off) });
    if ((!v.is_none()) &&
        ((al_eq(xa_air_v_op_tag(v), sym("imm-i")) &&
                al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(v)))) &&
                (xa_air_v_op_arg1(v) >= -2147483648) &&
                (xa_air_v_op_arg1(v) <= 2147483647)) ||
            ((xa_air_v_op_type(v, vt)).to_string() == "i32"))) {
        v
    } else {
        None
    }
}

/// Returns `(cons hits misses)` or `nil` if any predecessor targeting `mnm` cannot safely supply the value.
// local
fn xa_air_r3pf_check_preds(blks: Vec<Val>, b: i64, nb: i64, mbid: i64, mnm: Val, pidx: i64, bnm: Val, off: i64, vt: Val, hits: i64, miss: i64) -> Val {
    if (b >= nb) {
        if ((hits >= 2) && (hits >= miss)) {
            cons(hits, miss)
        } else {
            None
        }
    } else {
        let blk = al_vec_ref(blks, b);
        let tm = xa_air_blk_term(blk);
        if tm.is_none() {
            xa_air_r3pf_check_preds(blks, al_wrap((b + 1)), nb, mbid, mnm, pidx, bnm, off, vt, hits, miss)
        } else {
            let r = xa_air_r3pf_check_targs(xa_air_term_args(tm), xa_air_term_op(tm).to_string(), (b == mbid), mnm, xa_air_blk_insts(blk), pidx, bnm, off, vt, hits, miss);
            if r.is_none() {
                None
            } else {
                xa_air_r3pf_check_preds(blks, al_wrap((b + 1)), nb, mbid, mnm, pidx, bnm, off, vt, head(r), tail(r))
            }
        }
    }
}

// local
fn xa_air_r3pf_check_targs(tas: Val, top: Val, self_p: Val, mnm: Val, iv: Vec<Val>, pidx: i64, bnm: Val, off: i64, vt: Val, hits: i64, miss: i64) -> Val {
    if tas.is_none() {
        cons(hits, miss)
    } else {
        let o = head(tas);
        let tg = xa_air_v_op_tag(o);
        if (al_eq(tg, sym("blk-ref")) && (xa_air_v_op_arg1(o).to_string() == mnm)) {
            if al_truthy(&(self_p)) {
                None
            } else {
                let v = xa_air_r3pf_edge_val(iv, nth(2, o), pidx, bnm, off, vt);
                if (!v.is_none()) {
                    xa_air_r3pf_check_targs(tail(tas), top, self_p, mnm, iv, pidx, bnm, off, vt, al_wrap((hits + 1)), miss)
                } else if ((top == "jump") && (!((xa_air_r3pf_edge_base(nth(2, o), pidx, bnm)).is_none()))) {
                    xa_air_r3pf_check_targs(tail(tas), top, self_p, mnm, iv, pidx, bnm, off, vt, hits, al_wrap((miss + 1)))
                } else {
                    None
                }
            }
        } else if (al_eq(tg, sym("sw-arm")) &&
            al_truthy(&({
                let br = nth(2, o);
                (al_eq(xa_air_v_op_tag(br), sym("blk-ref")) && (xa_air_v_op_arg1(br).to_string() == mnm))
            }))) {
            None
        } else {
            xa_air_r3pf_check_targs(tail(tas), top, self_p, mnm, iv, pidx, bnm, off, vt, hits, miss)
        }
    }
}

// local
fn xa_air_r3pf_scan(blks: Vec<Val>, b: i64, nb: i64, pc: Val, it: Val, vt: Val) -> Val {
    if (b >= nb) {
        None
    } else {
        let blk = al_vec_ref(blks, b);
        let at = xa_air_blk_attrs(blk);
        let iv = xa_air_blk_insts(blk);
        let mnm = xa_air_blk_name(blk).to_string();
        let ok0 = (
            (b > 0) &&
            (
                ({
                    let c = pc.get(b);
                    if c.is_none() {
                        0
                    } else {
                        c
                    }
                } >= 2) &&
                (
                    (!it.contains_key(mnm)) &&
                    (
                        (!(al_truthy(&(xa_air_v_has_attr_p(at, "loop-header"))))) &&
                        ((!(al_truthy(&(xa_air_v_has_attr_p(at, "handler"))))) && (iv.len() >= 1))
                    )
                )
            )
        );
        if (!al_truthy(&(ok0))) {
            xa_air_r3pf_scan(blks, al_wrap((b + 1)), nb, pc, it, vt)
        } else {
            let ins0 = iv[0];
            let op = xa_air_inst_op(ins0).to_string();
            let as_ = xa_air_inst_args(ins0);
            let ds = xa_air_inst_dsts(ins0);
            let ok1 = if (op == "l.load") {
                if pairp(ds) {
                    if tail(ds).is_none() {
                        if (xa_list_len(as_) == 3) {
                            if xa_air_inst_attrs(ins0).is_none() {
                                if xa_air_inst_facts(ins0).is_none() {
                                    if al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) {
                                        if ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "i32") {
                                            if al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) {
                                                if al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) {
                                                    xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(2, as_)))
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
            if (!al_truthy(&(ok1))) {
                xa_air_r3pf_scan(blks, al_wrap((b + 1)), nb, pc, it, vt)
            } else {
                let bnm = xa_air_v_op_arg1(nth(1, as_));
                let off = xa_air_v_op_arg1(nth(2, as_));
                let pidx = xa_air_r3pf_param_idx(xa_air_blk_params(blk), bnm, 0);
                if (!((xa_air_r3pf_check_preds(blks, 0, nb, b, mnm, pidx, bnm, off, vt, 0, 0)).is_none())) {
                    vec![b, mnm, pidx, bnm, off, head(ds), xa_air_inst_src(ins0)]
                } else {
                    xa_air_r3pf_scan(blks, al_wrap((b + 1)), nb, pc, it, vt)
                }
            }
        }
    }
}

// local
fn xa_air_r3pf_rw_targs(tas: Val, mnm: Val, iv: Vec<Val>, pidx: i64, bnm: Val, off: i64, vt: Val, lsrc: Val, b: i64, acc: Val, chg: Val, extra: Val) -> Val {
    if tas.is_none() {
        vec![reverse(acc), chg, extra]
    } else {
        let o = head(tas);
        if (al_eq(xa_air_v_op_tag(o), sym("blk-ref")) && (xa_air_v_op_arg1(o).to_string() == mnm)) {
            let v = xa_air_r3pf_edge_val(iv, nth(2, o), pidx, bnm, off, vt);
            if (!v.is_none()) {
                xa_air_r3pf_rw_targs(tail(tas), mnm, iv, pidx, bnm, off, vt, lsrc, b, cons(vec![sym("blk-ref"), xa_air_v_op_arg1(o), xa_append_fast(nth(2, o), vec![v])], acc), true, extra)
            } else {
                let eb = xa_air_r3pf_edge_base(nth(2, o), pidx, bnm);
                let ldn = xa_air_r3ul_pick_vnm(concat("_pf", b.to_string(), "_"), vt, 1);
                let ldi = xa_air_mk_inst(
                    vec![vec![ldn, "i32"]],
                    "l.load",
                    vec![vec![sym("imm-type"), "i32"], vec![sym("var"), eb], vec![sym("imm-i"), off]],
                    None,
                    lsrc,
                    None
                );
                xa_air_r3pf_rw_targs(tail(tas), mnm, iv, pidx, bnm, off, vt, lsrc, b, cons(
                    vec![sym("blk-ref"), xa_air_v_op_arg1(o), xa_append_fast(nth(2, o), vec![vec![sym("var"), ldn]])],
                    acc
                ), true, cons(ldi, extra))
            }
        } else {
            xa_air_r3pf_rw_targs(tail(tas), mnm, iv, pidx, bnm, off, vt, lsrc, b, cons(o, acc), chg, extra)
        }
    }
}

// local
fn xa_air_r3pf_apply_blks(blks: Vec<Val>, b: i64, nb: i64, mbid: i64, mnm: Val, pidx: i64, bnm: Val, off: i64, ndst: Val, lsrc: Val, vt: Val, acc: Val) -> Val {
    if (b >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let blk = al_vec_ref(blks, b);
        let iv = xa_air_blk_insts(blk);
        let tm = xa_air_blk_term(blk);
        let rt = if tm.is_none() {
            vec![None, None, None]
        } else {
            xa_air_r3pf_rw_targs(xa_air_term_args(tm), mnm, iv, pidx, bnm, off, vt, lsrc, b, None, None, None)
        };
        let ntm = if al_truthy(&(nth(1, rt))) {
            xa_air_mk_term(xa_air_term_op(tm), nth(0, rt), xa_air_term_src(tm), xa_air_term_attrs(tm))
        } else {
            tm
        };
        let niv = if (nth(2, rt)).is_none() {
            iv
        } else {
            xa_air_opt_licm_vec_append(iv, 0, iv.len(), reverse(nth(2, rt)), None)
        };
        let nbk = (if (b == mbid) { xa_air_mk_blk(
            b,
            xa_air_blk_name(blk),
            xa_append_fast(xa_air_blk_params(blk), vec![ndst]),
            xa_air_r1_vec_slice(iv, 1, iv.len(), None),
            ntm,
            xa_air_blk_attrs(blk)
        ) } else { (if al_truthy(&(nth(1, rt))) { xa_air_mk_blk(b, xa_air_blk_name(blk), xa_air_blk_params(blk), niv, ntm, xa_air_blk_attrs(blk)) } else { blk }) });
        xa_air_r3pf_apply_blks(blks, al_wrap((b + 1)), nb, mbid, mnm, pidx, bnm, off, ndst, lsrc, vt, cons(nbk, acc))
    }
}

// local
fn xa_air_r3pf_rounds(fn_: Val, rem: i64) -> Val {
    let blks = xa_air_fn_blocks(fn_);
    let nb = blks.len();
    let at = xa_air_fn_attrs(fn_);
    if ((rem <= 0) ||
        (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) ||
        al_truthy(&(xa_air_v_has_attr_p(at, "wproof-body"))) ||
        (nb < 3) ||
        al_truthy(&(xa_air_opt_has_handler_p(blks, 0, nb)))) {
        fn_
    } else {
        let bi = xa_air_fn_blkidx(fn_);
        let vt = xa_air_fn_valtbl(fn_);
        let rpo = nth(1, xa_air_opt_blks_pri(blks, bi));
        if (!(xa_list_len(rpo) == nb)) {
            fn_
        } else {
            let pc = xa_air_opt_l_dp_pred_counts(blks, 0, nb, bi, HashMap::new());
            let it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, HashMap::new());
            let h = xa_air_r3pf_scan(blks, 0, nb, pc, it, vt);
            if h.is_none() {
                fn_
            } else {
                let nblks = xa_air_r3pf_apply_blks(blks, 0, nb, nth(0, h), nth(1, h), nth(2, h), nth(3, h), nth(4, h), nth(5, h), nth(6, h), vt, None);
                let fn1 = xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn_, nblks));
                xa_air_r3pf_rounds(fn1, al_wrap((rem - 1)))
            }
        }
    }
}

pub fn xa_air_opt_r3_pred_st_fwd_fn(fn_: Val) -> Val {
    xa_air_r3pf_rounds(fn_, 12)
}

/// R3-W6A: Dominated-`l.ult` Exact `sar 3` Distribution (`DeltaBlue` 98% of runtime!).
/// When `s = (l.sar x (i 3))` is guarded by a dominating `(br (l.ult s len) T F)` (where `len` is a vector header length
/// `< 2^56` or non-negative `imm-i < 2^56`) and `x` is provably divisible by 8 (`x & 7 == 0`), then on every block
/// dominated by `T`, `0 <= x < 2^59`, so `(l.sar (l.add x (i 8*K)) (i 3))` (`|K| <= 128`) cannot overflow 64-bit signed
/// and equals `(l.add s (i K))` bit-for-bit, immediately unlocking `bw-fn` and `r3-win-guard` across all struct fields!
// local
fn xa_air_r3ds3_mul8_p(v: Val, def_m: Val, vt: Val, fuel: i64) -> Val {
    if (fuel <= 0) {
        None
    } else {
        let ins = def_m.get(v);
        if ins.is_none() {
            None
        } else {
            let op = xa_air_inst_op(ins).to_string();
            let as_ = xa_air_inst_args(ins);
            if ((op == "l.val.bits") &&
                (xa_list_len(as_) == 1) &&
                al_eq(xa_air_v_op_tag(head(as_)), sym("var"))) {
                xa_air_v_has_fact_p(xa_air_v_val_facts(xa_air_v_op_arg1(head(as_)), vt), "fix")
            } else if ((op == "l.shl") &&
                (xa_list_len(as_) == 2) &&
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
                al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_))))) &&
                (xa_air_v_op_arg1(nth(1, as_)) >= 3)) {
                true
            } else if (((op == "l.add") || (op == "l.sub")) && (xa_list_len(as_) == 2)) {
                if al_truthy(&(xa_air_r3ds3_op_mul8_p(nth(0, as_), def_m, vt, al_wrap((fuel - 1))))) {
                    xa_air_r3ds3_op_mul8_p(nth(1, as_), def_m, vt, al_wrap((fuel - 1)))
                } else {
                    None
                }
            } else {
                None
            }
        }
    }
}

// local
fn xa_air_r3ds3_op_mul8_p(op: Val, def_m: Val, vt: Val, fuel: i64) -> Val {
    let t0 = xa_air_v_op_tag(op);
    if al_eq(t0, sym("var")) {
        xa_air_r3ds3_mul8_p(xa_air_v_op_arg1(op), def_m, vt, fuel)
    } else if al_eq(t0, sym("imm-i")) {
        if al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(op)))) {
            ((xa_air_v_op_arg1(op) & 7) == 0)
        } else {
            None
        }
    } else {
        None
    }
}

// local
fn xa_air_r3ds3_len_ok_p(op: Val, def_m: Val, vt: Val) -> Val {
    let t0 = xa_air_v_op_tag(op);
    if al_eq(t0, sym("imm-i")) {
        if al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(op)))) {
            ((xa_air_v_op_arg1(op) >= 0) && (xa_air_v_op_arg1(op) < 72057594037927936))
        } else {
            None
        }
    } else if al_eq(t0, sym("var")) {
        let ins = def_m.get(xa_air_v_op_arg1(op));
        if ins.is_none() {
            None
        } else {
            let iop = xa_air_inst_op(ins).to_string();
            let as_ = xa_air_inst_args(ins);
            if (iop == "l.load") {
                if (xa_list_len(as_) == 3) {
                    if al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) {
                        if ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "i64") {
                            if al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) {
                                if al_truthy(&(xa_air_dp_vec_kind_p(xa_air_v_val_facts(xa_air_v_op_arg1(nth(1, as_)), vt)))) {
                                    (al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) && (xa_air_v_op_arg1(nth(2, as_)) == 3))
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
    } else {
        None
    }
}

/// True when `wbid` is a single-pred wrap-check block `(br (l.ult (l.add s len) len) k _)` proving `-len <= s < 0` on `wbid -> k`.
// local
fn xa_air_r3ds3_wrap_ok_p(wbid: i64, knm: Val, s: Val, len_op: Val, blks: Vec<Val>, def_m: Val, pc: Val) -> Val {
    if (!(pc.get(wbid) == 1)) {
        None
    } else {
        let wblk = al_vec_ref(blks, wbid);
        let tm = xa_air_blk_term(wblk);
        if (tm.is_none() || (!(xa_air_term_op(tm).to_string() == "br"))) {
            None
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
            let ci = if (al_truthy(&(is_t)) && al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var"))) {
                def_m.get(xa_air_v_op_arg1(nth(0, tas)))
            } else {
                None
            };
            let cas = if ((!ci.is_none()) && (xa_air_inst_op(ci).to_string() == "l.ult")) {
                xa_air_inst_args(ci)
            } else {
                None
            };
            let ai = if ((xa_list_len(cas) == 2) &&
                    al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var")) &&
                    (nth(1, cas) == len_op)) {
                def_m.get(xa_air_v_op_arg1(nth(0, cas)))
            } else {
                None
            };
            let aas = if ((!ai.is_none()) && (xa_air_inst_op(ai).to_string() == "l.add")) {
                xa_air_inst_args(ai)
            } else {
                None
            };
            (
                (xa_list_len(aas) == 2) &&
                (
                    (
                        al_eq(xa_air_v_op_tag(nth(0, aas)), sym("var")) &&
                        ((xa_air_v_op_arg1(nth(0, aas)) == s) && (nth(1, aas) == len_op))
                    ) ||
                    (
                        al_eq(xa_air_v_op_tag(nth(1, aas)), sym("var")) &&
                        ((xa_air_v_op_arg1(nth(1, aas)) == s) && (nth(0, aas) == len_op))
                    )
                )
            )
        }
    }
}

// local
fn xa_air_r3ds3_edge_add(p: i64, k: i64, blks: Vec<Val>, bi: Val, pc: Val, def_m: Val, vt: Val, x2s: Val) -> Val {
    let pblk = al_vec_ref(blks, p);
    let tm = xa_air_blk_term(pblk);
    let knm = (xa_air_blk_name(al_vec_ref(blks, k))).to_string();
    let kpc = pc.get(k);
    if (tm.is_none() || (!(xa_air_term_op(tm).to_string() == "br")) || (!((kpc == 1) || (kpc == 2)))) {
        x2s
    } else {
        let tas = xa_air_term_args(tm);
        let is_t = (
            (xa_list_len(tas) >= 3) &&
            (
                al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) &&
                (
                    ((xa_air_v_op_arg1(nth(1, tas))).to_string() == knm) &&
                    (
                        al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")) &&
                        (!((xa_air_v_op_arg1(nth(2, tas))).to_string() == knm))
                    )
                )
            )
        );
        let ci = if (al_truthy(&(is_t)) && al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var"))) {
            def_m.get(xa_air_v_op_arg1(nth(0, tas)))
        } else {
            None
        };
        let cas = if ((!ci.is_none()) && (xa_air_inst_op(ci).to_string() == "l.ult")) {
            xa_air_inst_args(ci)
        } else {
            None
        };
        let s = if ((xa_list_len(cas) == 2) &&
                al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var")) &&
                al_truthy(&(xa_air_r3ds3_len_ok_p(nth(1, cas), def_m, vt)))) {
            xa_air_v_op_arg1(nth(0, cas))
        } else {
            None
        };
        let fbid = if ((!s.is_none()) && (kpc == 2)) {
            bi.get((xa_air_v_op_arg1(nth(2, tas))).to_string())
        } else {
            None
        };
        let edge_ok = if (!s.is_none()) {
            if (kpc == 1) {
                true
            } else {
                if (!fbid.is_none()) {
                    xa_air_r3ds3_wrap_ok_p(fbid, knm, s, nth(1, cas), blks, def_m, pc)
                } else {
                    None
                }
            }
        } else {
            None
        };
        let si = (if al_truthy(&(edge_ok)) { def_m.get(s) } else { None });
        let sas = if ((!si.is_none()) && (xa_air_inst_op(si).to_string() == "l.sar")) {
            xa_air_inst_args(si)
        } else {
            None
        };
        let x = if ((xa_list_len(sas) == 2) &&
                al_eq(xa_air_v_op_tag(nth(0, sas)), sym("var")) &&
                al_eq(xa_air_v_op_tag(nth(1, sas)), sym("imm-i")) &&
                (xa_air_v_op_arg1(nth(1, sas)) == 3) &&
                al_truthy(&(xa_air_r3ds3_mul8_p(xa_air_v_op_arg1(nth(0, sas)), def_m, vt, 5)))) {
            xa_air_v_op_arg1(nth(0, sas))
        } else {
            None
        };
        if x.is_none() {
            x2s
        } else {
            map_put(x2s, x, s)
        }
    }
}

// local
fn xa_air_r3ds3_rw_is(iv: Vec<Val>, i: i64, n: i64, x2s: Val, def_m: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        cons((if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { iv }), chg)
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let ds = xa_air_inst_dsts(ins);
        let ai = if ((op == "l.sar") &&
                pairp(ds) &&
                tail(ds).is_none() &&
                xa_air_inst_facts(ins).is_none() &&
                (xa_list_len(as_) == 2) &&
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
                (xa_air_v_op_arg1(nth(1, as_)) == 3)) {
            def_m.get(xa_air_v_op_arg1(nth(0, as_)))
        } else {
            None
        };
        let aas = if ((!ai.is_none()) &&
                (xa_air_inst_op(ai).to_string() == "l.add") &&
                (xa_list_len(xa_air_inst_args(ai)) == 2)) {
            xa_air_inst_args(ai)
        } else {
            None
        };
        let hit = (if aas.is_none() { None } else { (if (al_eq(xa_air_v_op_tag(nth(0, aas)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, aas)), sym("imm-i")) &&
            x2s.contains_key(xa_air_v_op_arg1(nth(0, aas))) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, aas))))) &&
            ((xa_air_v_op_arg1(nth(1, aas)) & 7) == 0) &&
            (xa_air_v_op_arg1(nth(1, aas)) >= -1024) &&
            (xa_air_v_op_arg1(nth(1, aas)) <= 1024)) { cons(x2s.get(xa_air_v_op_arg1(nth(0, aas))), al_div(xa_air_v_op_arg1(nth(1, aas)), 8)) } else { (if (al_eq(xa_air_v_op_tag(nth(1, aas)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(0, aas)), sym("imm-i")) &&
            x2s.contains_key(xa_air_v_op_arg1(nth(1, aas))) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(0, aas))))) &&
            ((xa_air_v_op_arg1(nth(0, aas)) & 7) == 0) &&
            (xa_air_v_op_arg1(nth(0, aas)) >= -1024) &&
            (xa_air_v_op_arg1(nth(0, aas)) <= 1024)) { cons(x2s.get(xa_air_v_op_arg1(nth(1, aas))), al_div(xa_air_v_op_arg1(nth(0, aas)), 8)) } else { None }) }) });
        if hit.is_none() {
            xa_air_r3ds3_rw_is(iv, al_wrap((i + 1)), n, x2s, def_m, cons(ins, acc), chg)
        } else {
            xa_air_r3ds3_rw_is(iv, al_wrap((i + 1)), n, x2s, def_m, cons(
                xa_air_mk_inst(
                    ds,
                    "l.add",
                    vec![vec![sym("var"), head(hit)], vec![sym("imm-i"), tail(hit)]],
                    None,
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins)
                ),
                acc
            ), true)
        }
    }
}

// local
fn xa_air_r3ds3_push(ks: Val, p: i64, blks: Vec<Val>, bi: Val, pc: Val, def_m: Val, vt: Val, x2s: Val, wl: Val) -> Val {
    if ks.is_none() {
        wl
    } else {
        let k = head(ks);
        let m1 = xa_air_r3ds3_edge_add(p, k, blks, bi, pc, def_m, vt, x2s);
        xa_air_r3ds3_push(tail(ks), p, blks, bi, pc, def_m, vt, x2s, cons(cons(k, m1), wl))
    }
}

// local
fn xa_air_r3ds3_dfs(wl: Val, blks: Vec<Val>, kids: Val, bi: Val, pc: Val, def_m: Val, vt: Val, edits: Val, chg: Val) -> Val {
    if wl.is_none() {
        cons(edits, chg)
    } else {
        let e = head(wl);
        let b = head(e);
        let x2s = tail(e);
        let blk = al_vec_ref(blks, b);
        let iv = xa_air_blk_insts(blk);
        let r = if (x2s.len() == 0) {
            cons(iv, None)
        } else {
            xa_air_r3ds3_rw_is(iv, 0, iv.len(), x2s, def_m, None, None)
        };
        let ed1 = if al_truthy(&(tail(r))) {
            map_put(edits, b, xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                head(r),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            ))
        } else {
            edits
        };
        xa_air_r3ds3_dfs(xa_air_r3ds3_push(kids.get(b), b, blks, bi, pc, def_m, vt, x2s, tail(wl)), blks, kids, bi, pc, def_m, vt, ed1, (if al_truthy(&(chg)) { chg } else { tail(r) }))
    }
}

// local
fn xa_air_r3ds3_no_calls_is(iv: Vec<Val>, i: i64, n: i64) -> Val {
    if (i >= n) {
        true
    } else {
        let op = (xa_air_inst_op(al_vec_ref(iv, i))).to_string();
        if ((op == "call") || (op == "call.u") || (op == "call.ind")) {
            None
        } else {
            xa_air_r3ds3_no_calls_is(iv, al_wrap((i + 1)), n)
        }
    }
}

// local
fn xa_air_r3ds3_no_calls_blks(blks: Vec<Val>, b: i64, nb: i64) -> Val {
    if (b >= nb) {
        true
    } else {
        let iv = xa_air_blk_insts(al_vec_ref(blks, b));
        if al_truthy(&(xa_air_r3ds3_no_calls_is(iv, 0, iv.len()))) {
            xa_air_r3ds3_no_calls_blks(blks, al_wrap((b + 1)), nb)
        } else {
            None
        }
    }
}

pub fn xa_air_opt_r3_dom_sar3_fn(fn_: Val) -> Val {
    let blks = xa_air_fn_blocks(fn_);
    let nb = blks.len();
    let at = xa_air_fn_attrs(fn_);
    if ((!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) ||
        al_truthy(&(xa_air_v_has_attr_p(at, "wproof-body"))) ||
        (nb < 3) ||
        (!(al_truthy(&(xa_air_r3ds3_no_calls_blks(blks, 0, nb)))))) {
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
            let pc = xa_air_opt_l_dp_pred_counts(blks, 0, nb, bi, HashMap::new());
            let kids = xa_air_r3ic_build_kids(1, nb, idom, HashMap::new());
            let def_m = nth(
                0,
                xa_air_r1_scan_blks(blks, 0, nb, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new())
            );
            let r = xa_air_r3ds3_dfs(vec![cons(0, HashMap::new())], blks, kids, bi, pc, def_m, vt, HashMap::new(), None);
            if (!al_truthy(&(tail(r)))) {
                fn_
            } else {
                xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn_, xa_air_r2_apply_edits(blks, 0, nb, head(r), None)))
            }
        }
    }
}

// local
fn xa_air_r3wc_lim_key(lim: Val, len_m: Val) -> Val {
    if (al_eq(xa_air_v_op_tag(lim), sym("var")) && len_m.contains_key(xa_air_v_op_arg1(lim))) {
        concat("v:", xa_air_v_op_arg1(lim))
    } else if (al_eq(xa_air_v_op_tag(lim), sym("imm-i")) &&
        al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(lim)))) &&
        (xa_air_v_op_arg1(lim) > 0) &&
        (xa_air_v_op_arg1(lim) < 72057594037927936)) {
        concat("i:", number_to_string(xa_air_v_op_arg1(lim)))
    } else {
        None
    }
}

/// Match wrap-diamond starting at block `b`: returns `(list key jid jnm p0 wid)` or nil.
// local
fn xa_air_r3wc_match(b: i64, blocks: Val, blkidx: Val, pred_cnt: Val, def_m: Val, len_m: Val, inst_tgts: Val) -> Val {
    let blk = al_vec_ref(blocks, b);
    let tm = xa_air_blk_term(blk);
    if (tm.is_none() ||
        (!(xa_air_term_op(tm).to_string() == "br")) ||
        (!xa_air_term_attrs(tm).is_none())) {
        None
    } else {
        let tas = xa_air_term_args(tm);
        if ((xa_list_len(tas) < 3) ||
            (!(al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")))) ||
            (!(al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")))) ||
            (!(al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")))) ||
            (!((nth(2, nth(2, tas))).is_none()))) {
            None
        } else {
            let ci = def_m.get(xa_air_v_op_arg1(nth(0, tas)));
            let cas = if ((!ci.is_none()) && (xa_air_inst_op(ci).to_string() == "l.ult")) {
                xa_air_inst_args(ci)
            } else {
                None
            };
            let jnm = (xa_air_v_op_arg1(nth(1, tas))).to_string();
            let wnm = (xa_air_v_op_arg1(nth(2, tas))).to_string();
            let jid = blkidx.get(jnm);
            let wid = blkidx.get(wnm);
            let jas = nth(2, nth(1, tas));
            if (jid.is_none() ||
                wid.is_none() ||
                (jid == b) ||
                (wid == b) ||
                (jid == wid) ||
                (!(xa_list_len(cas) == 2)) ||
                (!(al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var")))) ||
                (!pairp(jas)) ||
                pairp(tail(jas)) ||
                (!(head(jas) == nth(0, cas))) ||
                (!(pred_cnt.get(wid) == 1)) ||
                inst_tgts.contains_key(wnm) ||
                inst_tgts.contains_key(jnm)) {
                None
            } else {
                let idx = xa_air_v_op_arg1(nth(0, cas));
                let lim = nth(1, cas);
                let lk = xa_air_r3wc_lim_key(lim, len_m);
                let wblk = al_vec_ref(blocks, wid);
                let wis = xa_air_blk_insts(wblk);
                let wtm = xa_air_blk_term(wblk);
                let jblk = al_vec_ref(blocks, jid);
                let jps = xa_air_blk_params(jblk);
                let jat = xa_air_blk_attrs(jblk);
                let wat = xa_air_blk_attrs(wblk);
                if (lk.is_none() ||
                    (jid == 0) ||
                    al_truthy(&(xa_air_v_has_attr_p(wat, "handler"))) ||
                    al_truthy(&(xa_air_v_has_attr_p(wat, "loop-header"))) ||
                    al_truthy(&(xa_air_v_has_attr_p(jat, "handler"))) ||
                    al_truthy(&(xa_air_v_has_attr_p(jat, "loop-header"))) ||
                    (!xa_air_blk_params(wblk).is_none()) ||
                    (!(wis.len() == 2)) ||
                    wtm.is_none() ||
                    (!(xa_air_term_op(wtm).to_string() == "br")) ||
                    (!xa_air_term_attrs(wtm).is_none()) ||
                    (!pairp(jps)) ||
                    pairp(tail(jps)) ||
                    (!(xa_air_v_param_type(head(jps)).to_string() == "i64"))) {
                    None
                } else {
                    let wi0 = wis[0];
                    let wi1 = wis[1];
                    let wa0 = xa_air_inst_args(wi0);
                    let wa1 = xa_air_inst_args(wi1);
                    let wd0 = xa_air_inst_dsts(wi0);
                    let wd1 = xa_air_inst_dsts(wi1);
                    let wtas = xa_air_term_args(wtm);
                    let w_ok = if (xa_air_inst_op(wi0).to_string() == "l.add") {
                        if pairp(wd0) {
                            if tail(wd0).is_none() {
                                if (xa_list_len(wa0) == 2) {
                                    if (((nth(0, wa0) == nth(0, cas)) && (nth(1, wa0) == lim)) ||
                                            ((nth(1, wa0) == nth(0, cas)) && (nth(0, wa0) == lim))) {
                                        if (xa_air_inst_op(wi1).to_string() == "l.ult") {
                                            if pairp(wd1) {
                                                if tail(wd1).is_none() {
                                                    if (xa_list_len(wa1) == 2) {
                                                        if al_eq(xa_air_v_op_tag(nth(0, wa1)), sym("var")) {
                                                            if (xa_air_v_op_arg1(nth(0, wa1)) == xa_air_v_dst_name(head(wd0))) {
                                                                if (nth(1, wa1) == lim) {
                                                                    if (xa_list_len(wtas) >= 3) {
                                                                        if al_eq(xa_air_v_op_tag(nth(0, wtas)), sym("var")) {
                                                                            if (xa_air_v_op_arg1(nth(0, wtas)) == xa_air_v_dst_name(head(wd1))) {
                                                                                if al_eq(xa_air_v_op_tag(nth(1, wtas)), sym("blk-ref")) {
                                                                                    if ((xa_air_v_op_arg1(nth(1, wtas))).to_string() == jnm) {
                                                                                        if pairp(nth(2, nth(1, wtas))) {
                                                                                            if (tail(nth(2, nth(1, wtas)))).is_none() {
                                                                                                if al_eq(xa_air_v_op_tag(head(nth(2, nth(1, wtas)))), sym("var")) {
                                                                                                    if (xa_air_v_op_arg1(head(nth(2, nth(1, wtas)))) == xa_air_v_dst_name(head(wd0))) {
                                                                                                        if al_eq(xa_air_v_op_tag(nth(2, wtas)), sym("blk-ref")) {
                                                                                                            {
                                                                                                                let tbid = blkidx.get((xa_air_v_op_arg1(nth(2, wtas))).to_string());
                                                                                                                (if (!tbid.is_none()) { xa_air_r2rl_cold_trap_p(al_vec_ref(blocks, tbid)) } else { None })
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
                    if al_truthy(&(w_ok)) {
                        vec![xa_air_r3lp_pair_key(idx, lk), jid, jnm, xa_air_v_param_name(head(jps)), wid]
                    } else {
                        None
                    }
                }
            }
        }
    }
}

/// RPO dominator walk recording `key -> p0` at `J` and rewriting any dominated duplicate wrap diamond `B2` to `(jump (J2 p0))`!
// local
fn xa_air_r3wc_walk(rpo: Val, blocks: Val, blkidx: Val, idom: Val, pred_cnt: Val, def_m: Val, len_m: Val, inst_tgts: Val, j_in_m: Val, ex_m: Val, edits: Val, chg: Val) -> Val {
    if rpo.is_none() {
        cons(edits, chg)
    } else {
        let b = head(rpo);
        let blk = al_vec_ref(blocks, b);
        let is_h = al_or(
            xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"),
            || inst_tgts.contains_key(xa_air_blk_name(blk).to_string())
        );
        let pid = (if ((b == 0) || al_truthy(&(is_h))) { None } else { idom.get(b) });
        let wm0 = if pid.is_none() {
            HashMap::new()
        } else {
            {
                let s = ex_m.get(pid);
                if s.is_none() {
                    HashMap::new()
                } else {
                    s
                }
            }
        };
        let jadd = j_in_m.get(b);
        let wm = (if jadd.is_none() { wm0 } else { map_put(wm0, head(jadd), tail(jadd)) });
        let m = if al_truthy(&(is_h)) {
            None
        } else {
            xa_air_r3wc_match(b, blocks, blkidx, pred_cnt, def_m, len_m, inst_tgts)
        };
        if m.is_none() {
            xa_air_r3wc_walk(tail(rpo), blocks, blkidx, idom, pred_cnt, def_m, len_m, inst_tgts, j_in_m, map_put(ex_m, b, wm), edits, chg)
        } else if wm.contains_key(nth(0, m)) {
            let p0 = wm.get(nth(0, m));
            let jnm = nth(2, m);
            let tm = xa_air_blk_term(blk);
            let nbk = xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                xa_air_blk_insts(blk),
                xa_air_mk_term(
                    "jump",
                    vec![vec![sym("blk-ref"), jnm, vec![vec![sym("var"), p0]]]],
                    xa_air_term_src(tm),
                    None
                ),
                xa_air_blk_attrs(blk)
            );
            xa_air_r3wc_walk(tail(rpo), blocks, blkidx, idom, pred_cnt, def_m, len_m, inst_tgts, j_in_m, map_put(ex_m, b, wm), map_put(edits, b, nbk), true)
        } else {
            let j1 = if (pred_cnt.get(nth(1, m)) == 2) {
                map_put(j_in_m, nth(1, m), cons(nth(0, m), nth(3, m)))
            } else {
                j_in_m
            };
            xa_air_r3wc_walk(tail(rpo), blocks, blkidx, idom, pred_cnt, def_m, len_m, inst_tgts, j1, map_put(ex_m, b, wm), edits, chg)
        }
    }
}

pub fn xa_air_opt_r3_wrap_cse_fn(fn_: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) {
        fn_
    } else {
        let blocks = xa_air_fn_blocks(fn_);
        let nb = blocks.len();
        if (nb < 5) {
            fn_
        } else {
            let bi = xa_air_fn_blkidx(fn_);
            let vt = xa_air_fn_valtbl(fn_);
            let pri = xa_air_opt_blks_pri(blocks, bi);
            if (!(xa_list_len(nth(1, pri)) == nb)) {
                fn_
            } else {
                let len_m = xa_air_bp_objlen_def_blk(blocks, 0, nb, vt, HashMap::new());
                let def_m = nth(
                    0,
                    xa_air_r1_scan_blks(blocks, 0, nb, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new())
                );
                let pc = xa_air_opt_l_dp_pred_counts(blocks, 0, nb, bi, HashMap::new());
                let it = xa_air_dbp_inst_tgts_blks(blocks, 0, nb, HashMap::new());
                let wr = xa_air_r3wc_walk(nth(1, pri), blocks, bi, nth(2, pri), pc, def_m, len_m, it, HashMap::new(), HashMap::new(), HashMap::new(), None);
                if (!al_truthy(&(tail(wr)))) {
                    fn_
                } else {
                    xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn_, xa_air_r2_apply_edits(blocks, 0, nb, head(wr), None)))
                }
            }
        }
    }
}

/// SLP load-pairing helpers (relocated from `xa_air_lower_h2l` to keep it < 3000 LOC).
pub fn xa_air_r2v_f64_lim_scan(fs: Val, ln: i64, has_k: Val) -> i64 {
    if fs.is_none() {
        if (al_truthy(&(has_k)) && (ln > 0)) {
            al_wrap((11 + al_wrap((8 * ln))))
        } else {
            -1
        }
    } else {
        let f = head(fs);
        if (pairp(f) &&
            (head(f).to_string() == "len-is") &&
            pairp(tail(f)) &&
            numberp(head(tail(f))) &&
            al_truthy(&(xa_air_s3_fixnum_p(head(tail(f)))))) {
            xa_air_r2v_f64_lim_scan(tail(fs), head(tail(f)), has_k)
        } else if (pairp(f) &&
            (head(f).to_string() == "kind") &&
            pairp(tail(f)) &&
            (head(tail(f)).to_string() == "f64-vec")) {
            xa_air_r2v_f64_lim_scan(tail(fs), ln, true)
        } else {
            xa_air_r2v_f64_lim_scan(tail(fs), ln, has_k)
        }
    }
}

// local
fn xa_air_r2v_no_store_p(insts: Vec<Val>, i: i64, end: i64, base: Val, blim: i64) -> Val {
    if (i >= end) {
        true
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let ok = al_or(
            xa_air_r2v_ro_pure_p(op),
            || if (blim > 0) {
                if (op == "l.load") {
                    if (xa_list_len(as_) == 3) {
                        if al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) {
                            if ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "f64") {
                                if al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) {
                                    if (xa_air_v_op_arg1(nth(1, as_)) == base) {
                                        if al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) {
                                            if al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(2, as_))))) {
                                                (
                                                    (xa_air_v_op_arg1(nth(2, as_)) >= 11) &&
                                                    (al_wrap((xa_air_v_op_arg1(nth(2, as_)) + 8)) <= blim)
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
        );
        if al_truthy(&(ok)) {
            xa_air_r2v_no_store_p(insts, al_wrap((i + 1)), end, base, blim)
        } else {
            None
        }
    }
}

pub fn xa_air_r2v_build_ld_maps(ks: Val, want_ld: Val, pos_m: Val, insts: Val, vt: Val, p0_m: Val, p1_m: Val) -> Val {
    if ks.is_none() {
        cons(p0_m, p1_m)
    } else {
        let pr = want_ld.get(head(ks));
        let p0 = head(pr);
        let p1 = tail(pr);
        let i0 = pos_m.get(p0);
        let i1 = pos_m.get(p1);
        let a0 = (if i0.is_none() { None } else { xa_air_inst_args(al_vec_ref(insts, i0)) });
        let base = (if a0.is_none() { "" } else { xa_air_v_op_arg1(nth(1, a0)) });
        let d0 = (if a0.is_none() { -1 } else { xa_air_v_op_arg1(nth(2, a0)) });
        let blim0 = if a0.is_none() {
            -1
        } else {
            xa_air_r2v_f64_lim_scan(xa_air_v_val_facts(base, vt), -1, None)
        };
        let blim = (if ((blim0 > 0) && (d0 >= 11) && (al_wrap((d0 + 16)) <= blim0)) { blim0 } else { -1 });
        let ok = if (!i0.is_none()) {
            if (!i1.is_none()) {
                if (i0 < i1) {
                    if (!p0_m.contains_key(p0)) {
                        if (!p1_m.contains_key(p0)) {
                            if (!p0_m.contains_key(p1)) {
                                if (!p1_m.contains_key(p1)) {
                                    xa_air_r2v_no_store_p(insts, al_wrap((i0 + 1)), i1, base, blim)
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
        xa_air_r2v_build_ld_maps(tail(ks), want_ld, pos_m, insts, vt, (if al_truthy(&(ok)) { map_put(p0_m, p0, p1) } else { p0_m }), (if al_truthy(&(ok)) { map_put(p1_m, p1, true) } else { p1_m }))
    }
}

// local
fn xa_air_r3i32_op_ok_p(op: Val, pnm: Val, def_m: Val, vt: Val) -> Val {
    if (!(al_eq(xa_air_v_op_tag(op), sym("var")))) {
        None
    } else if (xa_air_v_op_arg1(op) == pnm) {
        true
    } else {
        let vn = xa_air_v_op_arg1(op);
        let fs = xa_air_v_val_facts(vn, vt);
        let rg = if al_truthy(&(xa_air_opt_tags_has_p(fs, "fix"))) {
            xa_air_opt_bw_range_fact(fs)
        } else {
            None
        };
        if ((!rg.is_none()) &&
            al_truthy(&(xa_air_s3_fixnum_p(head(rg)))) &&
            al_truthy(&(xa_air_s3_fixnum_p(tail(rg)))) &&
            (head(rg) >= -2147483648) &&
            (tail(rg) <= 2147483647)) {
            true
        } else {
            let ins = def_m.get(vn);
            if ins.is_none() {
                None
            } else {
                let iop = xa_air_inst_op(ins).to_string();
                let ias = xa_air_inst_args(ins);
                if ((iop == "h.const") &&
                    pairp(ias) &&
                    al_eq(xa_air_v_op_tag(head(ias)), sym("imm-i")) &&
                    al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(head(ias))))) &&
                    (xa_air_v_op_arg1(head(ias)) >= -2147483648) &&
                    (xa_air_v_op_arg1(head(ias)) <= 2147483647)) {
                    true
                } else if ((iop == "l.fix.word") &&
                    pairp(ias) &&
                    al_eq(xa_air_v_op_tag(head(ias)), sym("imm-i")) &&
                    al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(head(ias))))) &&
                    ((xa_air_v_op_arg1(head(ias)) & 7) == 0) &&
                    (al_div(xa_air_v_op_arg1(head(ias)), 8) >= -2147483648) &&
                    (al_div(xa_air_v_op_arg1(head(ias)), 8) <= 2147483647)) {
                    true
                } else if ((iop == "l.fix.word") && pairp(ias) && al_eq(xa_air_v_op_tag(head(ias)), sym("var"))) {
                    let sins = def_m.get(xa_air_v_op_arg1(head(ias)));
                    let sas = if ((!sins.is_none()) && (xa_air_inst_op(sins).to_string() == "l.shl")) {
                        xa_air_inst_args(sins)
                    } else {
                        None
                    };
                    let xins = if ((xa_list_len(sas) == 2) &&
                            al_eq(xa_air_v_op_tag(nth(0, sas)), sym("var")) &&
                            al_eq(xa_air_v_op_tag(nth(1, sas)), sym("imm-i")) &&
                            (xa_air_v_op_arg1(nth(1, sas)) == 3)) {
                        def_m.get(xa_air_v_op_arg1(nth(0, sas)))
                    } else {
                        None
                    };
                    if (!xins.is_none()) {
                        if (xa_air_inst_op(xins).to_string() == "l.sext") {
                            if (xa_list_len(xa_air_inst_args(xins)) == 2) {
                                if al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(xins))), sym("var")) {
                                    {
                                        let st = (xa_air_v_val_type(xa_air_v_op_arg1(nth(1, xa_air_inst_args(xins))), vt)).to_string();
                                        ((st == "i32") || ((st == "i16") || (st == "i8")))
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
    }
}

// local
fn xa_air_r3i32_all_eds_ok(eds: Val, pnm: Val, def_m: Val, vt: Val) -> Val {
    if eds.is_none() {
        true
    } else if al_truthy(&(xa_air_r3i32_op_ok_p(tail(head(eds)), pnm, def_m, vt))) {
        xa_air_r3i32_all_eds_ok(tail(eds), pnm, def_m, vt)
    } else {
        None
    }
}

// local
fn xa_air_r3i32_rw_params(ps: Val, pos: i64, hname: Val, blocks: Vec<Val>, def_m: Val, vt: Val, acc: Val, chg: Val) -> Val {
    if ps.is_none() {
        cons(reverse(acc), chg)
    } else {
        let p = head(ps);
        let pn = xa_air_v_param_name(p);
        let pt = xa_air_v_param_type(p).to_string();
        let fs = xa_air_v_param_facts(p);
        let need = if (pt == "val") {
            if al_truthy(&(xa_air_v_has_fact_p(fs, "fix"))) {
                xa_air_opt_bw_range_fact(fs).is_none()
            } else {
                None
            }
        } else {
            None
        };
        let eds = if al_truthy(&(need)) {
            xa_air_uiv_in_edges(blocks, 0, blocks.len(), hname, pos, None)
        } else {
            None
        };
        let ok = if al_truthy(&(need)) {
            (if pairp(eds) { xa_air_r3i32_all_eds_ok(eds, pn, def_m, vt) } else { None })
        } else {
            None
        };
        let np = if al_truthy(&(ok)) {
            vec![pn, xa_air_v_param_type(p), cons(vec!["range", -2147483648, 2147483647], fs)]
        } else {
            p
        };
        xa_air_r3i32_rw_params(tail(ps), al_wrap((pos + 1)), hname, blocks, def_m, vt, cons(np, acc), (if al_truthy(&(chg)) { chg } else { ok }))
    }
}

// local
fn xa_air_r3i32_blks(blocks: Vec<Val>, b: i64, nb: i64, inst_tgts: Val, def_m: Val, vt: Val, acc: Val, chg: Val) -> Val {
    if (b >= nb) {
        cons(xa_air_list_to_vec(reverse(acc)), chg)
    } else {
        let blk = al_vec_ref(blocks, b);
        let at = xa_air_blk_attrs(blk);
        let bn = xa_air_blk_name(blk).to_string();
        if ((b > 0) &&
            al_truthy(&(xa_air_v_has_attr_p(at, "loop-header"))) &&
            (!(al_truthy(&(xa_air_v_has_attr_p(at, "handler"))))) &&
            (!inst_tgts.contains_key(bn)) &&
            pairp(xa_air_blk_params(blk))) {
            let pr = xa_air_r3i32_rw_params(xa_air_blk_params(blk), 0, bn, blocks, def_m, vt, None, None);
            let nbk = if al_truthy(&(tail(pr))) {
                xa_air_mk_blk(b, xa_air_blk_name(blk), head(pr), xa_air_blk_insts(blk), xa_air_blk_term(blk), at)
            } else {
                blk
            };
            xa_air_r3i32_blks(blocks, al_wrap((b + 1)), nb, inst_tgts, def_m, vt, cons(nbk, acc), (if al_truthy(&(chg)) { chg } else { tail(pr) }))
        } else {
            xa_air_r3i32_blks(blocks, al_wrap((b + 1)), nb, inst_tgts, def_m, vt, cons(blk, acc), chg)
        }
    }
}

pub fn xa_air_opt_r3_fix_i32_param_fn(fn_: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) {
        fn_
    } else {
        let blocks = xa_air_fn_blocks(fn_);
        let nb = blocks.len();
        if (nb < 2) {
            fn_
        } else {
            let vt = xa_air_fn_valtbl(fn_);
            let it = xa_air_dbp_inst_tgts_blks(blocks, 0, nb, HashMap::new());
            let def_m = nth(
                0,
                xa_air_r1_scan_blks(blocks, 0, nb, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new())
            );
            let r = xa_air_r3i32_blks(blocks, 0, nb, it, def_m, vt, None, None);
            if al_truthy(&(tail(r))) {
                xa_air_opt_rebuild_fn(fn_, head(r))
            } else {
                fn_
            }
        }
    }
}

/// Relocated from `xa_comp_rec_ty` to keep it < 3000 LOC.
pub fn xa_air_r1_shl_imm_add_p(op: Val, as_: Val, ctx: Val) -> Val {
    if ((op == "l.add") || (op == "l.sub")) {
        if (xa_list_len(as_) == 2) {
            {
                let a0 = nth(0, as_);
                let a1 = nth(1, as_);
                let swp = (
                    (op == "l.add") &&
                    (al_eq(xa_air_v_op_tag(a0), sym("imm-i")) && al_eq(xa_air_v_op_tag(a1), sym("var")))
                );
                let vo = (if al_truthy(&(swp)) { a1 } else { a0 });
                let io = (if al_truthy(&(swp)) { a0 } else { a1 });
                if al_eq(xa_air_v_op_tag(vo), sym("var")) {
                    if al_eq(xa_air_v_op_tag(io), sym("imm-i")) {
                        if al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(io)))) {
                            if ((xa_air_v_op_arg1(io) & 7) == 0) {
                                {
                                    let di = ctx[0].get(xa_air_v_op_arg1(vo));
                                    if (!di.is_none()) {
                                        if (xa_air_inst_op(di).to_string() == "l.shl") {
                                            if (xa_list_len(xa_air_inst_args(di)) == 2) {
                                                if al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(di))), sym("var")) {
                                                    if al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(di))), sym("imm-i")) {
                                                        if al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, xa_air_inst_args(di)))))) {
                                                            {
                                                                let s = xa_air_v_op_arg1(nth(1, xa_air_inst_args(di)));
                                                                let wx = xa_air_r1_op_sw(nth(0, xa_air_inst_args(di)), ctx[1]);
                                                                ((s >= 3) && ((s <= 12) && (al_wrap((wx + s)) <= 62)))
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
}

/// Recursively mark any `imm-sym` (including inside `blk-ref` args and `sw-arm` targets) as address-taken.
// local
fn xa_air_r3ip32_collect_ops(ops: Val, fnm: Val, bad_m: Val) -> Val {
    xa_air_r3lp_mark_syms(ops, bad_m)
}

// local
fn xa_air_r3ip32_scan_insts(iv: Vec<Val>, i: i64, n: i64, def_m: Val, vt: Val, calls_m: Val, bad_m: Val) -> Val {
    if (i >= n) {
        cons(calls_m, bad_m)
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        if (((op == "call") || (op == "call.u")) &&
            pairp(as_) &&
            al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym"))) {
            let cnm = xa_air_v_op_arg1(head(as_)).to_string();
            let b1 = xa_air_r3ip32_collect_ops(tail(as_), cnm, bad_m);
            let c1 = map_put(calls_m, cnm, cons(vec![tail(as_), def_m, vt], calls_m.get(cnm)));
            xa_air_r3ip32_scan_insts(iv, al_wrap((i + 1)), n, def_m, vt, c1, b1)
        } else {
            xa_air_r3ip32_scan_insts(iv, al_wrap((i + 1)), n, def_m, vt, calls_m, xa_air_r3ip32_collect_ops(as_, "", bad_m))
        }
    }
}

// local
fn xa_air_r3ip32_scan_blks(blocks: Vec<Val>, b: i64, nb: i64, def_m: Val, vt: Val, calls_m: Val, bad_m: Val) -> Val {
    if (b >= nb) {
        cons(calls_m, bad_m)
    } else {
        let blk = al_vec_ref(blocks, b);
        let iv = xa_air_blk_insts(blk);
        let tm = xa_air_blk_term(blk);
        let r1 = xa_air_r3ip32_scan_insts(iv, 0, iv.len(), def_m, vt, calls_m, bad_m);
        let cm1 = head(r1);
        let bm1 = tail(r1);
        if tm.is_none() {
            xa_air_r3ip32_scan_blks(blocks, al_wrap((b + 1)), nb, def_m, vt, cm1, bm1)
        } else {
            let top = xa_air_term_op(tm).to_string();
            let tas = xa_air_term_args(tm);
            if (((top == "tailcall") || (top == "tailcall.u")) &&
                pairp(tas) &&
                al_eq(xa_air_v_op_tag(head(tas)), sym("imm-sym"))) {
                let cnm = xa_air_v_op_arg1(head(tas)).to_string();
                let bm2 = xa_air_r3ip32_collect_ops(tail(tas), cnm, bm1);
                let cm2 = map_put(cm1, cnm, cons(vec![tail(tas), def_m, vt], cm1.get(cnm)));
                xa_air_r3ip32_scan_blks(blocks, al_wrap((b + 1)), nb, def_m, vt, cm2, bm2)
            } else {
                xa_air_r3ip32_scan_blks(blocks, al_wrap((b + 1)), nb, def_m, vt, cm1, xa_air_r3ip32_collect_ops(tas, "", bm1))
            }
        }
    }
}

// local
fn xa_air_r3ip32_scan_fns(fns: Val, dead_m: Val, calls_m: Val, bad_m: Val) -> Val {
    if fns.is_none() {
        cons(calls_m, bad_m)
    } else {
        let fn_ = head(fns);
        let nm = xa_air_fn_name(fn_);
        if dead_m.contains_key(nm) {
            xa_air_r3ip32_scan_fns(tail(fns), dead_m, calls_m, bad_m)
        } else {
            let blocks = xa_air_fn_blocks(fn_);
            let nb = blocks.len();
            let def_m = nth(
                0,
                xa_air_r1_scan_blks(blocks, 0, nb, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new())
            );
            let r = xa_air_r3ip32_scan_blks(blocks, 0, nb, def_m, xa_air_fn_valtbl(fn_), calls_m, bad_m);
            xa_air_r3ip32_scan_fns(tail(fns), dead_m, head(r), tail(r))
        }
    }
}

// local
fn xa_air_r3ip32_sites_ok(sites: Val, pos: i64, np: i64) -> Val {
    if sites.is_none() {
        true
    } else {
        let s = head(sites);
        let cargs = nth(0, s);
        if ((xa_list_len(cargs) == np) &&
            al_truthy(&(xa_air_r3i32_op_ok_p(nth(pos, cargs), "", nth(1, s), nth(2, s))))) {
            xa_air_r3ip32_sites_ok(tail(sites), pos, np)
        } else {
            None
        }
    }
}

// local
fn xa_air_r3ip32_rw_ps(ps: Val, pos: i64, np: i64, b0name: Val, blocks: Vec<Val>, sites: Val, def_m: Val, vt: Val, acc: Val, chg: Val) -> Val {
    if ps.is_none() {
        cons(reverse(acc), chg)
    } else {
        let p = head(ps);
        let pn = xa_air_v_param_name(p);
        let pt = xa_air_v_param_type(p).to_string();
        let fs = xa_air_v_param_facts(p);
        let need = if (pt == "val") {
            if al_truthy(&(xa_air_v_has_fact_p(fs, "fix"))) {
                xa_air_opt_bw_range_fact(fs).is_none()
            } else {
                None
            }
        } else {
            None
        };
        let eds = if al_truthy(&(need)) {
            xa_air_uiv_in_edges(blocks, 0, blocks.len(), b0name, pos, None)
        } else {
            None
        };
        let ok = if al_truthy(&(need)) {
            if al_truthy(&(xa_air_r3ip32_sites_ok(sites, pos, np))) {
                (if eds.is_none() { true } else { xa_air_r3i32_all_eds_ok(eds, pn, def_m, vt) })
            } else {
                None
            }
        } else {
            None
        };
        let np1 = if al_truthy(&(ok)) {
            vec![pn, xa_air_v_param_type(p), cons(vec!["range", -2147483648, 2147483647], fs)]
        } else {
            p
        };
        xa_air_r3ip32_rw_ps(tail(ps), al_wrap((pos + 1)), np, b0name, blocks, sites, def_m, vt, cons(np1, acc), (if al_truthy(&(chg)) { chg } else { ok }))
    }
}

// local
fn xa_air_r3ip32_apply_fns(fns: Val, ptw_m: Val, calls_m: Val, bad_m: Val, acc: Val, chg: Val) -> Val {
    if fns.is_none() {
        cons(reverse(acc), chg)
    } else {
        let fn_ = head(fns);
        let nm = xa_air_fn_name(fn_);
        let at = xa_air_fn_attrs(fn_);
        let sites = calls_m.get(nm);
        let ok0 = if ptw_m.contains_key(nm) {
            if al_truthy(&(xa_air_opt_loop_enabled_p(fn_))) {
                (
                    pairp(sites) &&
                    (
                        (!bad_m.contains_key(nm)) &&
                        (
                            (!(al_truthy(&(xa_air_v_has_attr_p(at, "entry"))))) &&
                            (
                                (!(al_truthy(&(xa_air_v_has_attr_p(at, "ffi-export"))))) &&
                                (!(al_truthy(&(xa_air_v_has_attr_p(at, "wproof-body")))))
                            )
                        )
                    )
                )
            } else {
                None
            }
        } else {
            None
        };
        let nfn = if (!al_truthy(&(ok0))) {
            fn_
        } else {
            {
                let blocks = xa_air_fn_blocks(fn_);
                let nb = blocks.len();
                if (nb < 1) {
                    fn_
                } else {
                    let b0 = blocks[0];
                    let fps = xa_air_fn_params(fn_);
                    let bps = xa_air_blk_params(b0);
                    if (!(xa_list_len(fps) == xa_list_len(bps))) {
                        fn_
                    } else {
                        let def_m = nth(
                            0,
                            xa_air_r1_scan_blks(blocks, 0, nb, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new())
                        );
                        let pr = xa_air_r3ip32_rw_ps(bps, 0, xa_list_len(bps), xa_air_blk_name(b0).to_string(), blocks, sites, def_m, xa_air_fn_valtbl(fn_), None, None);
                        if (!al_truthy(&(tail(pr)))) {
                            fn_
                        } else {
                            let nb0 = xa_air_mk_blk(
                                0,
                                xa_air_blk_name(b0),
                                head(pr),
                                xa_air_blk_insts(b0),
                                xa_air_blk_term(b0),
                                xa_air_blk_attrs(b0)
                            );
                            let nblks = xa_air_r2_apply_edits(blocks, 0, nb, map_put(HashMap::new(), 0, nb0), None);
                            let fn1 = xa_air_mk_fn(
                                nm,
                                head(pr),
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
                    }
                }
            }
        };
        xa_air_r3ip32_apply_fns(tail(fns), ptw_m, calls_m, bad_m, cons(nfn, acc), (if al_truthy(&(chg)) { chg } else { (!(al_eq(nfn, fn_))) }))
    }
}

// local
fn xa_air_r3ip32_rounds(fns: Val, ptw_m: Val, dead_m: Val, rem: i64) -> Val {
    if ((rem <= 0) || (ptw_m.len() == 0)) {
        fns
    } else {
        let sr = xa_air_r3ip32_scan_fns(fns, dead_m, HashMap::new(), HashMap::new());
        if (head(sr).len() == 0) {
            fns
        } else {
            let r = xa_air_r3ip32_apply_fns(fns, ptw_m, head(sr), tail(sr), None, None);
            if (!al_truthy(&(tail(r)))) {
                fns
            } else {
                xa_air_r3ip32_rounds(head(r), ptw_m, dead_m, al_wrap((rem - 1)))
            }
        }
    }
}

pub fn xa_air_opt_r3_ipa_i32_pwf_fns_data(fns: Val, mod_data: Val) -> Val {
    let ptw_m = xa_air_r3_ptw_twins_map(fns);
    let dead_m = xa_air_r7m_dead_ptw_map_data(fns, ptw_m, mod_data);
    xa_air_r3ip32_rounds(fns, ptw_m, dead_m, 4)
}

pub fn xa_air_opt_r3_ipa_i32_pwf_fns(fns: Val) -> Val {
    xa_air_opt_r3_ipa_i32_pwf_fns_data(fns, None)
}

/// R3-W4D: Struct-in-Array Bounds-Check Window Fast-Path Guarding (`(base+k_min) <u (L-span)` ==> `(base+k) <u L` in Z/2^64Z).
// local
fn xa_air_r3wg_base_off(v: Val, def_m: Val) -> Val {
    let ins = def_m.get(v);
    if ((!ins.is_none()) && (xa_air_inst_op(ins).to_string() == "l.add")) {
        let as_ = xa_air_inst_args(ins);
        if ((xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_))))) &&
            (xa_air_v_op_arg1(nth(1, as_)) >= 0) &&
            (xa_air_v_op_arg1(nth(1, as_)) <= 64)) {
            cons(xa_air_v_op_arg1(nth(0, as_)), xa_air_v_op_arg1(nth(1, as_)))
        } else if ((xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(0, as_))))) &&
            (xa_air_v_op_arg1(nth(0, as_)) >= 0) &&
            (xa_air_v_op_arg1(nth(0, as_)) <= 64)) {
            cons(xa_air_v_op_arg1(nth(1, as_)), xa_air_v_op_arg1(nth(0, as_)))
        } else {
            cons(v, 0)
        }
    } else {
        cons(v, 0)
    }
}

/// Scan all `l.ult` sites in `blocks[b..nb)` belonging to `dset` matching `(base, lk)`; returns `(list cnt kmin kmax)`.
// local
fn xa_air_r3wg_scan_dom(blocks: Vec<Val>, b: i64, nb: i64, dset: Val, base: Val, lk: Val, def_m: Val, len_m: Val, cnt: i64, kmin: i64, kmax: i64) -> Val {
    if (b >= nb) {
        vec![cnt, kmin, kmax]
    } else if ((!dset.contains_key(b)) ||
        al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, b)), "cold")))) {
        xa_air_r3wg_scan_dom(blocks, al_wrap((b + 1)), nb, dset, base, lk, def_m, len_m, cnt, kmin, kmax)
    } else {
        let iv = xa_air_blk_insts(al_vec_ref(blocks, b));
        let r = xa_air_r3wg_scan_is(iv, 0, iv.len(), base, lk, def_m, len_m, cnt, kmin, kmax);
        xa_air_r3wg_scan_dom(blocks, al_wrap((b + 1)), nb, dset, base, lk, def_m, len_m, nth(0, r), nth(1, r), nth(2, r))
    }
}

// local
fn xa_air_r3wg_scan_is(iv: Vec<Val>, i: i64, n: i64, base: Val, lk: Val, def_m: Val, len_m: Val, cnt: i64, kmin: i64, kmax: i64) -> Val {
    if (i >= n) {
        vec![cnt, kmin, kmax]
    } else {
        let ins = al_vec_ref(iv, i);
        let as_ = xa_air_inst_args(ins);
        let hit = (
            (xa_air_inst_op(ins).to_string() == "l.ult") &&
            (
                (xa_list_len(as_) == 2) &&
                (
                    al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                    (xa_air_r3wc_lim_key(nth(1, as_), len_m) == lk)
                )
            )
        );
        let bo = if al_truthy(&(hit)) {
            xa_air_r3wg_base_off(xa_air_v_op_arg1(nth(0, as_)), def_m)
        } else {
            None
        };
        if (al_truthy(&(hit)) && (head(bo) == base)) {
            let k = tail(bo);
            xa_air_r3wg_scan_is(iv, al_wrap((i + 1)), n, base, lk, def_m, len_m, al_wrap((cnt + 1)), (if ((cnt == 0) || (k < kmin)) { k } else { kmin }), (if ((cnt == 0) || (k > kmax)) { k } else { kmax }))
        } else {
            xa_air_r3wg_scan_is(iv, al_wrap((i + 1)), n, base, lk, def_m, len_m, cnt, kmin, kmax)
        }
    }
}

/// Collect `dset` (all blocks dominated by `b0`) and verify no handler/inst-tgts inside `dset` and <= 900 blocks.
/// Inner `loop-header`s strictly dominated by `b0` have all their back-edges inside `dset` and rename cleanly in `bset-n`.
// local
fn xa_air_r3wg_dom_set(blocks: Vec<Val>, b: i64, nb: i64, b0: i64, idom: Val, inst_tgts: Val, acc: Val, n: i64) -> Val {
    if (n > 1500) {
        None
    } else if (b >= nb) {
        cons(acc, n)
    } else if (!(al_truthy(&(xa_air_r1_dom_p(b0, b, idom, nb))))) {
        xa_air_r3wg_dom_set(blocks, al_wrap((b + 1)), nb, b0, idom, inst_tgts, acc, n)
    } else {
        let blk = al_vec_ref(blocks, b);
        let at = xa_air_blk_attrs(blk);
        if (al_truthy(&(xa_air_v_has_attr_p(at, "handler"))) ||
            inst_tgts.contains_key(xa_air_blk_name(blk).to_string())) {
            None
        } else {
            xa_air_r3wg_dom_set(blocks, al_wrap((b + 1)), nb, b0, idom, inst_tgts, map_put(acc, b, true), al_wrap((n + 1)))
        }
    }
}

/// Collect all SSA defs & block names in `bids`, excluding `b0`'s prefix `0..split-idx-1` and `b0`'s params.
// local
fn xa_air_r3wg_dset(bids: Val, b0: i64, sp: i64, blocks: Val, dset: Val, bset_n: Val) -> Val {
    if bids.is_none() {
        cons(dset, bset_n)
    } else {
        let b = head(bids);
        let blk = al_vec_ref(blocks, b);
        let iv = xa_air_blk_insts(blk);
        let d1 = if (b == b0) {
            xa_air_opt_loop_dset_insts(iv, sp, iv.len(), dset)
        } else {
            xa_air_opt_loop_dset(xa_air_blk_params(blk), xa_air_opt_loop_dset_insts(iv, 0, iv.len(), dset))
        };
        xa_air_r3wg_dset(tail(bids), b0, sp, blocks, d1, map_put(bset_n, xa_air_blk_name(blk).to_string(), true))
    }
}

/// Find first `l.ult` in `b0` on `(base, lim)` where `base` & `lim` are defined strictly before `idx` (or in strict dominator of `b0`).
// local
fn xa_air_r3wg_b0_ult(iv: Vec<Val>, i: i64, n: i64, b0: i64, dpos_m: Val, idom: Val, nb: i64, def_m: Val, len_m: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(iv, i);
        let as_ = xa_air_inst_args(ins);
        let ok = (
            (xa_air_inst_op(ins).to_string() == "l.ult") &&
            ((xa_list_len(as_) == 2) && al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")))
        );
        let lk = (if al_truthy(&(ok)) { xa_air_r3wc_lim_key(nth(1, as_), len_m) } else { None });
        if lk.is_none() {
            xa_air_r3wg_b0_ult(iv, al_wrap((i + 1)), n, b0, dpos_m, idom, nb, def_m, len_m)
        } else {
            let bo = xa_air_r3wg_base_off(xa_air_v_op_arg1(nth(0, as_)), def_m);
            let base = head(bo);
            let lim = nth(1, as_);
            let bp = dpos_m.get(base);
            let b_avail = if bp.is_none() {
                true
            } else {
                if ((head(bp) == b0) && (tail(bp) < i)) {
                    true
                } else {
                    (if (!(head(bp) == b0)) { xa_air_r1_dom_p(head(bp), b0, idom, nb) } else { None })
                }
            };
            let lp = (if al_eq(xa_air_v_op_tag(lim), sym("var")) { dpos_m.get(xa_air_v_op_arg1(lim)) } else { None });
            let l_avail = if (!(al_eq(xa_air_v_op_tag(lim), sym("var")))) {
                true
            } else {
                if lp.is_none() {
                    true
                } else {
                    if ((head(lp) == b0) && (tail(lp) < i)) {
                        true
                    } else {
                        (if (!(head(lp) == b0)) { xa_air_r1_dom_p(head(lp), b0, idom, nb) } else { None })
                    }
                }
            };
            if (al_truthy(&(b_avail)) && al_truthy(&(l_avail))) {
                let b_dom = if bp.is_none() {
                    true
                } else {
                    (if (!(head(bp) == b0)) { xa_air_r1_dom_p(head(bp), b0, idom, nb) } else { None })
                };
                let l_dom = if (!(al_eq(xa_air_v_op_tag(lim), sym("var")))) {
                    true
                } else {
                    if lp.is_none() {
                        true
                    } else {
                        (if (!(head(lp) == b0)) { xa_air_r1_dom_p(head(lp), b0, idom, nb) } else { None })
                    }
                };
                let pfx = xa_air_opt_licm_sink_pfx(iv, 0, n);
                vec![(if (al_truthy(&(b_dom)) && al_truthy(&(l_dom))) { pfx } else { i }), base, lim, lk]
            } else {
                xa_air_r3wg_b0_ult(iv, al_wrap((i + 1)), n, b0, dpos_m, idom, nb, def_m, len_m)
            }
        }
    }
}

/// Find best candidate `(list b0 sp base lim lk kmin kmax dset cnt)` in RPO order (`cnt >= 3`, or `cnt >= 2` for const `L` / `span <= 8`).
// local
fn xa_air_r3wg_pick(rpo: Val, fn_: Val, blocks: Val, idom: Val, inst_tgts: Val, dpos_m: Val, def_m: Val, len_m: Val, best: Val) -> Val {
    if rpo.is_none() {
        best
    } else {
        let b0 = head(rpo);
        let blk = al_vec_ref(blocks, b0);
        let at = xa_air_blk_attrs(blk);
        let nb = blocks.len();
        if ((b0 == 0) ||
            al_truthy(&(xa_air_v_has_attr_p(at, "loop-header"))) ||
            al_truthy(&(xa_air_v_has_attr_p(at, "handler"))) ||
            al_truthy(&(xa_air_v_has_attr_p(at, "cold"))) ||
            al_truthy(&(xa_air_v_has_attr_p(at, "r3wg-done"))) ||
            inst_tgts.contains_key(xa_air_blk_name(blk).to_string())) {
            xa_air_r3wg_pick(tail(rpo), fn_, blocks, idom, inst_tgts, dpos_m, def_m, len_m, best)
        } else {
            let iv = xa_air_blk_insts(blk);
            let u = xa_air_r3wg_b0_ult(iv, 0, iv.len(), b0, dpos_m, idom, nb, def_m, len_m);
            if u.is_none() {
                xa_air_r3wg_pick(tail(rpo), fn_, blocks, idom, inst_tgts, dpos_m, def_m, len_m, best)
            } else {
                let sp = nth(0, u);
                let base = nth(1, u);
                let lim = nth(2, u);
                let lk = nth(3, u);
                let dsr = xa_air_r3wg_dom_set(blocks, 0, nb, b0, idom, inst_tgts, HashMap::new(), 0);
                let sc = if dsr.is_none() {
                    None
                } else {
                    xa_air_r3wg_scan_dom(blocks, 0, nb, head(dsr), base, lk, def_m, len_m, 0, 0, 0)
                };
                let cnt = (if sc.is_none() { 0 } else { nth(0, sc) });
                let kmin = (if sc.is_none() { 0 } else { nth(1, sc) });
                let kmax = (if sc.is_none() { 0 } else { nth(2, sc) });
                let span = al_wrap((kmax - kmin));
                let lim_ok = ((!(al_eq(xa_air_v_op_tag(lim), sym("imm-i")))) || (xa_air_v_op_arg1(lim) > span));
                let min_cnt = (if ((!dsr.is_none()) && (tail(dsr) > 400)) { 8 } else { (if ((!dsr.is_none()) && (tail(dsr) > 120)) { 4 } else { 3 }) });
                let db = if (al_truthy(&(lim_ok)) && (cnt >= min_cnt) && (span <= 32)) {
                    xa_air_r3wg_dset(map_keys(head(dsr)), b0, sp, blocks, HashMap::new(), HashMap::new())
                } else {
                    None
                };
                let ok = if (!db.is_none()) {
                    if al_truthy(&(xa_air_r2u_no_esc(blocks, 0, nb, head(dsr), head(db)))) {
                        xa_air_r2u_facts_clean_p(fn_, blocks, head(db))
                    } else {
                        None
                    }
                } else {
                    None
                };
                let nbest = if (al_truthy(&(ok)) && (best.is_none() || (cnt > nth(8, best)))) {
                    vec![b0, sp, base, lim, lk, kmin, kmax, head(dsr), cnt, head(db), tail(db)]
                } else {
                    best
                };
                xa_air_r3wg_pick(tail(rpo), fn_, blocks, idom, inst_tgts, dpos_m, def_m, len_m, nbest)
            }
        }
    }
}

/// Rewrite instructions in a cloned fast block: fold any `(l.ult (base + k) L)` with `kmin <= k <= kmax` to `(l.eq 0 0)`!
// local
fn xa_air_r3wg_fold_is(iv: Vec<Val>, i: i64, n: i64, base: Val, lk: Val, kmin: i64, kmax: i64, def_m: Val, len_m: Val, acc: Val) -> Val {
    if (i >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let ins = al_vec_ref(iv, i);
        let as_ = xa_air_inst_args(ins);
        let ds = xa_air_inst_dsts(ins);
        let hit = (
            (xa_air_inst_op(ins).to_string() == "l.ult") &&
            (
                pairp(ds) &&
                (
                    tail(ds).is_none() &&
                    (
                        (xa_list_len(as_) == 2) &&
                        (
                            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                            (xa_air_r3wc_lim_key(nth(1, as_), len_m) == lk)
                        )
                    )
                )
            )
        );
        let bo = if al_truthy(&(hit)) {
            xa_air_r3wg_base_off(xa_air_v_op_arg1(nth(0, as_)), def_m)
        } else {
            None
        };
        let fold = if al_truthy(&(hit)) {
            ((head(bo) == base) && ((tail(bo) >= kmin) && (tail(bo) <= kmax)))
        } else {
            None
        };
        let nins = if al_truthy(&(fold)) {
            xa_air_mk_inst(
                ds,
                "l.eq",
                vec![vec![sym("imm-i"), 0], vec![sym("imm-i"), 0]],
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            )
        } else {
            ins
        };
        xa_air_r3wg_fold_is(iv, al_wrap((i + 1)), n, base, lk, kmin, kmax, def_m, len_m, cons(nins, acc))
    }
}

// local
fn xa_air_r3wg_clone_blks(bids: Val, b0: i64, sp: i64, blocks: Val, vren: Val, bset_n: Val, sfx: Val, base: Val, lk: Val, kmin: i64, kmax: i64, def_m: Val, len_m: Val, acc: Val) -> Val {
    if bids.is_none() {
        reverse(acc)
    } else {
        let b = head(bids);
        let blk = al_vec_ref(blocks, b);
        let iv0 = xa_air_blk_insts(blk);
        let iv1 = (if (b == b0) { xa_air_r1_vec_slice(iv0, sp, iv0.len(), None) } else { iv0 });
        let iv2 = xa_air_r3wg_fold_is(iv1, 0, iv1.len(), base, lk, kmin, kmax, def_m, len_m, None);
        let nis = xa_air_r2u_ren_insts(iv2, 0, iv2.len(), vren, bset_n, "", "", sfx, None);
        let nps = (if (b == b0) { None } else { xa_air_r2u_ren_dsts(xa_air_blk_params(blk), vren, None) });
        let tm = xa_air_blk_term(blk);
        let ntm = if tm.is_none() {
            None
        } else {
            xa_air_mk_term(
                xa_air_term_op(tm),
                xa_air_r2u_ren_ops(xa_air_term_args(tm), vren, bset_n, "", "", sfx, None),
                xa_air_term_src(tm),
                xa_air_term_attrs(tm)
            )
        };
        let nat = (if (b == b0) { cons("r3wg-done", xa_air_blk_attrs(blk)) } else { xa_air_blk_attrs(blk) });
        xa_air_r3wg_clone_blks(tail(bids), b0, sp, blocks, vren, bset_n, sfx, base, lk, kmin, kmax, def_m, len_m, cons(xa_air_mk_blk(-1, concat(xa_air_blk_name(blk).to_string(), sfx), nps, nis, ntm, nat), acc))
    }
}

// local
fn xa_air_r3wg_mark_cold(blocks: Vec<Val>, b: i64, nb: i64, b0: i64, hb: i64, h_is: Val, dset: Val, nb0: Val, acc: Val) -> Val {
    if (b >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let blk = al_vec_ref(blocks, b);
        let nblk = (if (b == b0) { nb0 } else { (if (b == hb) { {
            let iv = xa_air_blk_insts(blk);
            xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                xa_air_opt_licm_vec_append(iv, 0, iv.len(), h_is, None),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            )
        } } else { (if dset.contains_key(b) { {
            let at = xa_air_blk_attrs(blk);
            xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                xa_air_blk_insts(blk),
                xa_air_blk_term(blk),
                (if al_truthy(&(xa_air_v_has_attr_p(at, "cold"))) { at } else { cons("cold", at) })
            )
        } } else { blk }) }) });
        xa_air_r3wg_mark_cold(blocks, al_wrap((b + 1)), nb, b0, hb, h_is, dset, nb0, cons(nblk, acc))
    }
}

// local
fn xa_air_r3wg_once(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    let at = xa_air_fn_attrs(fn_);
    if ((!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) ||
        al_truthy(&(xa_air_v_has_attr_p(at, "opt-size"))) ||
        al_truthy(&(xa_air_v_has_attr_p(at, "wproof-body"))) ||
        (nb < 6) ||
        (nb > 2400) ||
        al_truthy(&(xa_air_opt_has_handler_p(blocks, 0, nb)))) {
        fn_
    } else {
        let bi = xa_air_fn_blkidx(fn_);
        let vt = xa_air_fn_valtbl(fn_);
        let pri = xa_air_opt_blks_pri(blocks, bi);
        let rpo = nth(1, pri);
        let idom = nth(2, pri);
        if (!(xa_list_len(rpo) == nb)) {
            fn_
        } else {
            let it = xa_air_dbp_inst_tgts_blks(blocks, 0, nb, HashMap::new());
            let sc = xa_air_r1_scan_blks(blocks, 0, nb, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new());
            let len_m = xa_air_bp_objlen_def_blk(blocks, 0, nb, vt, HashMap::new());
            let hit = xa_air_r3wg_pick(rpo, fn_, blocks, idom, it, nth(1, sc), nth(0, sc), len_m, None);
            if hit.is_none() {
                fn_
            } else {
                let b0 = nth(0, hit);
                let sp = nth(1, hit);
                let base = nth(2, hit);
                let lim = nth(3, hit);
                let lk = nth(4, hit);
                let kmin = nth(5, hit);
                let kmax = nth(6, hit);
                let dset = nth(7, hit);
                let defset = nth(9, hit);
                let bset_n = nth(10, hit);
                let span = al_wrap((kmax - kmin));
                let blk0 = al_vec_ref(blocks, b0);
                let b0nm = xa_air_blk_name(blk0).to_string();
                let iv0 = xa_air_blk_insts(blk0);
                let snm = xa_air_opt_loop_fresh_blk(concat(b0nm, "_wgs"), "", b0, bi, HashMap::new());
                let anm = xa_air_opt_loop_fresh_blk("_wg_a", "", b0, vt, HashMap::new());
                let gnm = xa_air_opt_loop_fresh_blk("_wg_g", "", b0, vt, map_put(HashMap::new(), anm, true));
                let dnm = xa_air_opt_loop_fresh_blk(
                    "_wg_d",
                    "",
                    b0,
                    vt,
                    map_put(map_put(HashMap::new(), anm, true), gnm, true)
                );
                let lnm = xa_air_opt_loop_fresh_blk(
                    "_wg_l",
                    "",
                    b0,
                    vt,
                    map_put(map_put(map_put(HashMap::new(), anm, true), gnm, true), dnm, true)
                );
                let cnm = xa_air_opt_loop_fresh_blk(
                    "_wg_c",
                    "",
                    b0,
                    vt,
                    map_put(map_put(map_put(map_put(HashMap::new(), anm, true), gnm, true), dnm, true), lnm, true)
                );
                let vt1 = map_put(map_put(map_put(map_put(map_put(vt, anm, true), gnm, true), dnm, true), lnm, true), cnm, true);
                let bi1 = map_put(bi, snm, true);
                let sfx = xa_air_r2_pick_sfx("_wgf", map_keys(defset), map_keys(bset_n), vt1, bi1, 0);
                let vren = xa_air_r2u_build_vren(map_keys(defset), sfx, HashMap::new());
                let fnm = concat(b0nm, sfx);
                let a_op = (if (kmin == 0) { vec![sym("var"), base] } else { vec![sym("var"), anm] });
                let a_is = if (kmin == 0) {
                    None
                } else {
                    vec![
                        xa_air_mk_inst(
                            vec![vec![anm, "i64"]],
                            "l.add",
                            vec![vec![sym("var"), base], vec![sym("imm-i"), kmin]],
                            None,
                            None,
                            None
                        )
                    ]
                };
                let is_imm = al_eq(xa_air_v_op_tag(lim), sym("imm-i"));
                let l_op = (if al_truthy(&(is_imm)) { vec![
                    sym("imm-i"),
                    (if (xa_air_v_op_arg1(lim) >= span) { al_wrap((xa_air_v_op_arg1(lim) - span)) } else { 0 })
                ] } else { (if (span == 0) { lim } else { vec![sym("var"), lnm] }) });
                let l_is = if (al_truthy(&(is_imm)) || (span == 0)) {
                    None
                } else {
                    vec![
                        xa_air_mk_inst(
                            vec![vec![gnm, "b1"]],
                            "l.uge",
                            vec![lim, vec![sym("imm-i"), span]],
                            None,
                            None,
                            None
                        ),
                        xa_air_mk_inst(
                            vec![vec![dnm, "i64"]],
                            "l.sub",
                            vec![lim, vec![sym("imm-i"), span]],
                            None,
                            None,
                            None
                        ),
                        xa_air_mk_inst(
                            vec![vec![lnm, "i64"]],
                            "l.select",
                            vec![vec![sym("var"), gnm], vec![sym("var"), dnm], vec![sym("imm-i"), 0]],
                            None,
                            None,
                            None
                        )
                    ]
                };
                let lp = if ((!l_is.is_none()) && al_eq(xa_air_v_op_tag(lim), sym("var"))) {
                    (nth(1, sc)).get(xa_air_v_op_arg1(lim))
                } else {
                    None
                };
                let hb = if ((!lp.is_none()) &&
                        (!(head(lp) == b0)) &&
                        (!dset.contains_key(head(lp))) &&
                        al_truthy(&(xa_air_r1_dom_p(head(lp), b0, idom, nb)))) {
                    head(lp)
                } else {
                    -1
                };
                let b0_lis = (if (hb >= 0) { None } else { l_is });
                let c_is = vec![xa_air_mk_inst(vec![vec![cnm, "b1"]], "l.ult", vec![a_op, l_op], None, None, None)];
                let pre_is = reverse(xa_air_opt_gvn_prefix(iv0, 0, sp, None));
                let nb0 = xa_air_mk_blk(
                    b0,
                    xa_air_blk_name(blk0),
                    xa_air_blk_params(blk0),
                    xa_air_list_to_vec(xa_append_fast(pre_is, xa_append_fast(a_is, xa_append_fast(b0_lis, c_is)))),
                    xa_air_mk_term(
                        "br",
                        vec![vec![sym("var"), cnm], vec![sym("blk-ref"), fnm, None], vec![sym("blk-ref"), snm, None]],
                        None,
                        None
                    ),
                    cons("r3wg-done", xa_air_blk_attrs(blk0))
                );
                let sblk = xa_air_mk_blk(
                    -1,
                    snm,
                    None,
                    xa_air_r1_vec_slice(iv0, sp, iv0.len(), None),
                    xa_air_blk_term(blk0),
                    cons("cold", cons("r3wg-done", xa_air_blk_attrs(blk0)))
                );
                let fblks = xa_air_r3wg_clone_blks(map_keys(dset), b0, sp, blocks, vren, bset_n, sfx, base, lk, kmin, kmax, nth(0, sc), len_m, None);
                let blks1 = xa_air_r3wg_mark_cold(blocks, 0, nb, b0, hb, l_is, dset, nb0, None);
                let blks2 = xa_air_opt_l_append_blks(blks1, 0, nb, cons(sblk, fblks), None);
                xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn_, blks2))
            }
        }
    }
}

// local
fn xa_air_r3wg_rounds(fn_: Val, rem: i64) -> Val {
    if (rem <= 0) {
        fn_
    } else {
        let f1 = xa_air_r3wg_once(fn_);
        if al_eq(f1, fn_) {
            fn_
        } else {
            xa_air_r3wg_rounds(f1, al_wrap((rem - 1)))
        }
    }
}

pub fn xa_air_opt_r3_win_guard_fn(fn_: Val) -> Val {
    xa_air_r3wg_rounds(fn_, 8)
}

/// Multi-latch fixnum unbox, state-split, monotone-IV/arena BCE, and len-sub hoist.
/// Collect `var -> (dom-bid ...)` where dominating `l.ult`/`l.ule` on `len-m` proves `|var| < 2^56`.
// local
fn xa_air_r3us_domw(blocks: Vec<Val>, b: i64, nb: i64, bi: Val, pc: Val, def_m: Val, len_m: Val, dm: Val) -> Val {
    if (b >= nb) {
        dm
    } else {
        let tm = xa_air_blk_term(al_vec_ref(blocks, b));
        let tas = (if tm.is_none() { None } else { xa_air_term_args(tm) });
        let okb = (
            (!tm.is_none()) &&
            (
                (xa_air_term_op(tm).to_string() == "br") &&
                (
                    (xa_list_len(tas) >= 3) &&
                    (
                        al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) &&
                        (
                            al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) &&
                            al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref"))
                        )
                    )
                )
            )
        );
        let ci = (if al_truthy(&(okb)) { def_m.get(xa_air_v_op_arg1(nth(0, tas))) } else { None });
        let cop = (if ci.is_none() { "" } else { xa_air_inst_op(ci).to_string() });
        let cas = (if ((cop == "l.ult") || (cop == "l.ule")) { xa_air_inst_args(ci) } else { None });
        let ok = (
            (xa_list_len(cas) == 2) &&
            (
                al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var")) &&
                (
                    al_eq(xa_air_v_op_tag(nth(1, cas)), sym("var")) &&
                    len_m.contains_key(xa_air_v_op_arg1(nth(1, cas)))
                )
            )
        );
        let tid = (if al_truthy(&(ok)) { bi.get((xa_air_v_op_arg1(nth(1, tas))).to_string()) } else { None });
        let xv = (if al_truthy(&(ok)) { xa_air_v_op_arg1(nth(0, cas)) } else { "" });
        let tpc = (if tid.is_none() { 0 } else { pc.get(tid) });
        let hit = if al_truthy(&(ok)) {
            (
                (!tid.is_none()) &&
                (
                    (tpc == 1) ||
                    (
                        (cop == "l.ult") &&
                        (
                            (tpc == 2) &&
                            (!((xa_air_r3wc_match(b, blocks, bi, pc, def_m, len_m, HashMap::new())).is_none()))
                        )
                    )
                )
            )
        } else {
            None
        };
        xa_air_r3us_domw(blocks, al_wrap((b + 1)), nb, bi, pc, def_m, len_m, (if al_truthy(&(hit)) { map_put(dm, xv, cons(tid, dm.get(xv))) } else { dm }))
    }
}

/// Propagate `dom-w` backward from `l.add/l.sub x (imm-i c)` (`|c| <= 1024`) and `(l.sar (l.add/l.sub b0_fix (l.shl x 3)) 3)` (only when `sw0[x] <= 61`).
// local
fn xa_air_r3us_domw_add(ks: Val, dm0: Val, def_m: Val, shl_m: Val, sw0: Val, vt: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let k = head(ks);
        let ins = def_m.get(k);
        let op = (if ins.is_none() { "" } else { xa_air_inst_op(ins).to_string() });
        let as_ = (if ins.is_none() { None } else { xa_air_inst_args(ins) });
        let x0 = (if (((op == "l.add") || (op == "l.sub")) &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_))))) &&
            (xa_air_v_op_arg1(nth(1, as_)) >= -1024) &&
            (xa_air_v_op_arg1(nth(1, as_)) <= 1024)) { xa_air_v_op_arg1(nth(0, as_)) } else { (if ((op == "l.sar") &&
            (xa_list_len(as_) == 2) &&
            (nth(1, as_) == vec![sym("imm-i"), 3]) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var"))) { {
            let ai = def_m.get(xa_air_v_op_arg1(nth(0, as_)));
            let aop = (if ai.is_none() { "" } else { xa_air_inst_op(ai).to_string() });
            let aas = (if ai.is_none() { None } else { xa_air_inst_args(ai) });
            if (!(((aop == "l.add") || (aop == "l.sub")) &&
                (xa_list_len(aas) == 2) &&
                al_eq(xa_air_v_op_tag(nth(0, aas)), sym("var")) &&
                al_eq(xa_air_v_op_tag(nth(1, aas)), sym("var")))) {
                None
            } else {
                let v0 = xa_air_v_op_arg1(nth(0, aas));
                let v1 = xa_air_v_op_arg1(nth(1, aas));
                let s0 = shl_m.get(v0);
                let s1 = shl_m.get(v1);
                let cand = (if ((!s1.is_none()) && al_truthy(&(xa_air_r3us_b54_p(v0, def_m, vt)))) { s1 } else { (if ((!s0.is_none()) && al_truthy(&(xa_air_r3us_b54_p(v1, def_m, vt)))) { s0 } else { None }) });
                let cw = (if cand.is_none() { None } else { sw0.get(cand) });
                if ((!cw.is_none()) && (cw <= 61)) {
                    cand
                } else {
                    None
                }
            }
        } } else { None }) });
        xa_air_r3us_domw_add(tail(ks), dm0, def_m, shl_m, sw0, vt, (if (!x0.is_none()) { map_put(acc, x0, xa_append_fast(dm0.get(k), acc.get(x0))) } else { acc }))
    }
}

/// True when `v` is `(l.val.bits p)` for a fixnum `p` with range in `[-2^54, 2^54 - 1]`.
// local
fn xa_air_r3us_b54_p(v: Val, def_m: Val, vt: Val) -> Val {
    let ins = def_m.get(v);
    let as_ = if ((!ins.is_none()) && (xa_air_inst_op(ins).to_string() == "l.val.bits")) {
        xa_air_inst_args(ins)
    } else {
        None
    };
    if (xa_list_len(as_) == 1) {
        if al_eq(xa_air_v_op_tag(head(as_)), sym("var")) {
            {
                let fs = xa_air_v_val_facts(xa_air_v_op_arg1(head(as_)), vt);
                let rg = (if al_truthy(&(xa_air_v_has_fact_p(fs, "fix"))) { xa_air_opt_bw_range_fact(fs) } else { None });
                (pairp(rg) && ((head(rg) >= -18014398509481984) && (tail(rg) <= 18014398509481983)))
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// True if any block id in `bs` dominates `b`.
// local
fn xa_air_r3us_any_dom_p(bs: Val, b: i64, idom: Val, nb: i64) -> Val {
    if bs.is_none() {
        None
    } else if al_truthy(&(xa_air_r1_dom_p(head(bs), b, idom, nb))) {
        true
    } else {
        xa_air_r3us_any_dom_p(tail(bs), b, idom, nb)
    }
}

/// Signed bit-width of operand `op` at block `b` (`<= 58` means `|op| < 2^57`).
// local
fn xa_air_r3us_sw_at(op: Val, b: i64, sw_m: Val, dom_w: Val, idom: Val, nb: i64) -> i64 {
    let tg = xa_air_v_op_tag(op);
    if al_eq(tg, sym("imm-i")) {
        let k = xa_air_v_op_arg1(op);
        if (!(numberp(k) && (!f64p(k)))) {
            64
        } else if ((k >= -2147483648) && (k <= 2147483647)) {
            32
        } else if ((k >= -72057594037927936) && (k <= 72057594037927935)) {
            57
        } else if ((k >= -576460752303423488) && (k <= 576460752303423487)) {
            61
        } else {
            64
        }
    } else if al_eq(tg, sym("var")) {
        let vn = xa_air_v_op_arg1(op);
        let w0 = sw_m.get(vn);
        let w1 = (if w0.is_none() { 64 } else { w0 });
        if ((w1 > 57) && al_truthy(&(xa_air_r3us_any_dom_p(dom_w.get(vn), b, idom, nb)))) {
            57
        } else {
            w1
        }
    } else {
        64
    }
}

/// Signed bit-width of instruction `ins` at block `b`.
// local
fn xa_air_r3us_inst_sw(ins: Val, b: i64, sw_m: Val, dom_w: Val, idom: Val, nb: i64, def_m: Val, len_m: Val, vt: Val) -> i64 {
    let op = xa_air_inst_op(ins).to_string();
    let as_ = xa_air_inst_args(ins);
    let ds = xa_air_inst_dsts(ins);
    if (pairp(ds) && len_m.contains_key(xa_air_v_dst_name(head(ds)))) {
        57
    } else if ((op == "l.sext") && (xa_list_len(as_) == 2) && al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))) {
        let st = (xa_air_v_val_type(xa_air_v_op_arg1(nth(1, as_)), vt)).to_string();
        if ((st == "i32") || (st == "i16") || (st == "i8")) {
            32
        } else {
            64
        }
    } else if ((op == "l.zext") && (xa_list_len(as_) == 2) && al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))) {
        let st = (xa_air_v_val_type(xa_air_v_op_arg1(nth(1, as_)), vt)).to_string();
        if ((st == "i16") || (st == "i8")) {
            17
        } else {
            64
        }
    } else if ((op == "l.sar") &&
        (xa_list_len(as_) == 2) &&
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i"))) {
        let s = xa_air_v_op_arg1(nth(1, as_));
        if ((s == 3) && al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var"))) {
            let vi = def_m.get(xa_air_v_op_arg1(nth(0, as_)));
            let vop = (if vi.is_none() { "" } else { xa_air_inst_op(vi).to_string() });
            let vas = (if vi.is_none() { None } else { xa_air_inst_args(vi) });
            if ((vop == "l.val.bits") && pairp(vas) && al_eq(xa_air_v_op_tag(head(vas)), sym("var"))) {
                let rg = xa_air_opt_bw_range_fact(xa_air_v_val_facts(xa_air_v_op_arg1(head(vas)), vt));
                if (pairp(rg) && (head(rg) >= -18014398509481984) && (tail(rg) <= 18014398509481983)) {
                    55
                } else {
                    61
                }
            } else if (((vop == "l.add") || (vop == "l.sub")) &&
                (xa_list_len(vas) == 2) &&
                al_eq(xa_air_v_op_tag(nth(0, vas)), sym("var")) &&
                al_eq(xa_air_v_op_tag(nth(1, vas)), sym("imm-i"))) {
                let si = def_m.get(xa_air_v_op_arg1(nth(0, vas)));
                let sas = if ((!si.is_none()) && (xa_air_inst_op(si).to_string() == "l.shl")) {
                    xa_air_inst_args(si)
                } else {
                    None
                };
                let c8 = xa_air_v_op_arg1(nth(1, vas));
                if ((xa_list_len(sas) == 2) &&
                    (nth(1, sas) == vec![sym("imm-i"), 3]) &&
                    al_truthy(&(xa_air_s3_fixnum_p(c8))) &&
                    (c8 >= -8192) &&
                    (c8 <= 8192) &&
                    (xa_air_r3us_sw_at(nth(0, sas), b, sw_m, dom_w, idom, nb) <= 57)) {
                    58
                } else {
                    61
                }
            } else {
                61
            }
        } else if (al_truthy(&(xa_air_s3_fixnum_p(s))) && (s >= 3) && (s <= 60)) {
            al_wrap((64 - s))
        } else if (al_truthy(&(xa_air_s3_fixnum_p(s))) && (s >= 1) && (s <= 2)) {
            let w0 = xa_air_r3us_sw_at(nth(0, as_), b, sw_m, dom_w, idom, nb);
            if (w0 <= s) {
                1
            } else {
                al_wrap((w0 - s))
            }
        } else {
            64
        }
    } else if ((op == "l.and") &&
        (xa_list_len(as_) == 2) &&
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i"))) {
        let m = xa_air_v_op_arg1(nth(1, as_));
        if (numberp(m) && (!f64p(m)) && (m >= 0) && (m <= 2147483647)) {
            32
        } else if (numberp(m) && (!f64p(m)) && (m >= 0) && (m <= 1152921504606846975)) {
            61
        } else if (m == -8) {
            xa_air_r3us_sw_at(nth(0, as_), b, sw_m, dom_w, idom, nb)
        } else {
            64
        }
    } else if (((op == "l.xor") || (op == "l.or")) && (xa_list_len(as_) == 2)) {
        let w0 = xa_air_r3us_sw_at(nth(0, as_), b, sw_m, dom_w, idom, nb);
        let w1 = xa_air_r3us_sw_at(nth(1, as_), b, sw_m, dom_w, idom, nb);
        if (w0 > w1) {
            w0
        } else {
            w1
        }
    } else if (((op == "l.add") || (op == "l.sub")) && (xa_list_len(as_) == 2)) {
        let w0 = xa_air_r3us_sw_at(nth(0, as_), b, sw_m, dom_w, idom, nb);
        let w1 = xa_air_r3us_sw_at(nth(1, as_), b, sw_m, dom_w, idom, nb);
        let wm = (if (w0 > w1) { w0 } else { w1 });
        if (wm >= 63) {
            64
        } else {
            al_wrap((wm + 1))
        }
    } else if ((op == "l.shl") &&
        (xa_list_len(as_) == 2) &&
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
        al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_))))) &&
        (xa_air_v_op_arg1(nth(1, as_)) >= 0) &&
        (xa_air_v_op_arg1(nth(1, as_)) <= 60)) {
        let w = al_wrap((xa_air_r3us_sw_at(nth(0, as_), b, sw_m, dom_w, idom, nb) + xa_air_v_op_arg1(nth(1, as_))));
        if (w > 64) {
            64
        } else {
            w
        }
    } else {
        64
    }
}

/// Propagate signed bit-widths across all block params and instructions.
// local
fn xa_air_r3us_sw_pass(blocks: Vec<Val>, b: i64, nb: i64, sw_m: Val, dom_w: Val, idom: Val, def_m: Val, len_m: Val, vt: Val) -> Val {
    if (b >= nb) {
        sw_m
    } else {
        let blk = al_vec_ref(blocks, b);
        let iv = xa_air_blk_insts(blk);
        let s1 = if (b == 0) {
            sw_m
        } else {
            xa_air_r3us_sw_ps(xa_air_blk_params(blk), 0, xa_air_blk_name(blk).to_string(), blocks, nb, sw_m, dom_w, idom)
        };
        xa_air_r3us_sw_pass(blocks, al_wrap((b + 1)), nb, xa_air_r3us_sw_is(iv, 0, iv.len(), b, s1, dom_w, idom, nb, def_m, len_m, vt), dom_w, idom, def_m, len_m, vt)
    }
}

/// Update `sw-m` for `i64` block params of `bname`.
// local
fn xa_air_r3us_sw_ps(ps: Val, j: i64, bname: Val, blocks: Vec<Val>, nb: i64, sw_m: Val, dom_w: Val, idom: Val) -> Val {
    if ps.is_none() {
        sw_m
    } else {
        let p = head(ps);
        let pn = xa_air_v_param_name(p);
        let w = if (xa_air_v_param_type(p).to_string() == "i64") {
            xa_air_r3us_eds_maxw(xa_air_uiv2_edges(blocks, 0, nb, bname, j, None), pn, sw_m, dom_w, idom, nb, 1, None)
        } else {
            64
        };
        xa_air_r3us_sw_ps(tail(ps), al_wrap((j + 1)), bname, blocks, nb, (if (w < 64) { map_put(sw_m, pn, w) } else { sw_m }), dom_w, idom)
    }
}

/// Max signed width across non-self incoming edges to `pn`.
// local
fn xa_air_r3us_eds_maxw(eds: Val, pn: Val, sw_m: Val, dom_w: Val, idom: Val, nb: i64, mw: i64, got: Val) -> Val {
    if eds.is_none() {
        if al_truthy(&(got)) {
            mw
        } else {
            64
        }
    } else if (al_eq(xa_air_v_op_tag(tail(head(eds))), sym("var")) &&
        (xa_air_v_op_arg1(tail(head(eds))) == pn)) {
        xa_air_r3us_eds_maxw(tail(eds), pn, sw_m, dom_w, idom, nb, mw, got)
    } else {
        let w = xa_air_r3us_sw_at(tail(head(eds)), head(head(eds)), sw_m, dom_w, idom, nb);
        xa_air_r3us_eds_maxw(tail(eds), pn, sw_m, dom_w, idom, nb, (if (w > mw) { w } else { mw }), true)
    }
}

/// Update `sw-m` for `i64` instructions in block `b`.
// local
fn xa_air_r3us_sw_is(iv: Vec<Val>, i: i64, n: i64, b: i64, sw_m: Val, dom_w: Val, idom: Val, nb: i64, def_m: Val, len_m: Val, vt: Val) -> Val {
    if (i >= n) {
        sw_m
    } else {
        let ins = al_vec_ref(iv, i);
        let ds = xa_air_inst_dsts(ins);
        let w = if (pairp(ds) && tail(ds).is_none() && (xa_air_v_dst_type(head(ds)).to_string() == "i64")) {
            xa_air_r3us_inst_sw(ins, b, sw_m, dom_w, idom, nb, def_m, len_m, vt)
        } else {
            64
        };
        xa_air_r3us_sw_is(iv, al_wrap((i + 1)), n, b, (if (w < 64) { map_put(sw_m, xa_air_v_dst_name(head(ds)), w) } else { sw_m }), dom_w, idom, nb, def_m, len_m, vt)
    }
}

/// Collect `d -> x` for every `(= d (l.shl (var x) (i 3)))` across `blocks`.
// local
fn xa_air_r3us_shl3(blocks: Vec<Val>, b: i64, nb: i64, m: Val) -> Val {
    if (b >= nb) {
        m
    } else {
        xa_air_r3us_shl3(blocks, al_wrap((b + 1)), nb, xa_air_r3us_shl3_is(xa_air_blk_insts(al_vec_ref(blocks, b)), 0, (xa_air_blk_insts(al_vec_ref(blocks, b))).len(), "l.shl", None, m))
    }
}

/// Scan `iv[i..n)` for `(want (var x) (i 3))` (`rev` maps `x -> d`, else `d -> x`).
// local
fn xa_air_r3us_shl3_is(iv: Vec<Val>, i: i64, n: i64, want: Val, rev: Val, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        let ins = al_vec_ref(iv, i);
        let ds = xa_air_inst_dsts(ins);
        let as_ = xa_air_inst_args(ins);
        let ok = (
            (xa_air_inst_op(ins).to_string() == want) &&
            (
                pairp(ds) &&
                (
                    tail(ds).is_none() &&
                    (
                        (xa_list_len(as_) == 2) &&
                        (al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) && (nth(1, as_) == vec![sym("imm-i"), 3]))
                    )
                )
            )
        );
        xa_air_r3us_shl3_is(iv, al_wrap((i + 1)), n, want, rev, if al_truthy(&(ok)) {
            if al_truthy(&(rev)) {
                map_put(m, xa_air_v_op_arg1(nth(0, as_)), xa_air_v_dst_name(head(ds)))
            } else {
                map_put(m, xa_air_v_dst_name(head(ds)), xa_air_v_op_arg1(nth(0, as_)))
            }
        } else {
            m
        })
    }
}

/// Seed entry-invariant `(l.sar v (i 3))` right after `v` in non-loop block 0 (reusing only an immediately adjacent `l.sar`).
// local
fn xa_air_r3us_b0_seed(iv: Vec<Val>, i: i64, n: i64, def_m: Val, vt: Val, tid: i64, shl_m: Val, sw_m: Val, acc: Val) -> Val {
    if (i >= n) {
        vec![xa_air_list_to_vec(reverse(acc)), shl_m, sw_m, tid]
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let ds = xa_air_inst_dsts(ins);
        let as_ = xa_air_inst_args(ins);
        let one = (pairp(ds) && tail(ds).is_none());
        let dn = (if al_truthy(&(one)) { xa_air_v_dst_name(head(ds)) } else { "" });
        let w = (if (!al_truthy(&(one))) { 64 } else { (if ((op == "l.and") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i"))) { {
            let m = xa_air_v_op_arg1(nth(1, as_));
            if (numberp(m) && (!f64p(m)) && (m >= 0) && (m <= 2147483640) && (al_mod(m, 8) == 0)) {
                29
            } else if ((m == -8) && al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var"))) {
                let ai = def_m.get(xa_air_v_op_arg1(nth(0, as_)));
                let aas = if ((!ai.is_none()) && (xa_air_inst_op(ai).to_string() == "l.sar")) {
                    xa_air_inst_args(ai)
                } else {
                    None
                };
                let s = if ((xa_list_len(aas) == 2) && al_eq(xa_air_v_op_tag(nth(1, aas)), sym("imm-i"))) {
                    xa_air_v_op_arg1(nth(1, aas))
                } else {
                    0
                };
                if (al_truthy(&(xa_air_s3_fixnum_p(s))) && (s >= 10) && (s <= 56)) {
                    al_wrap((61 - s))
                } else {
                    64
                }
            } else {
                64
            }
        } } else { (if ((op == "l.val.bits") &&
            (xa_list_len(as_) == 1) &&
            al_eq(xa_air_v_op_tag(head(as_)), sym("var")) &&
            al_truthy(&(xa_air_r3us_b54_p(dn, def_m, vt)))) { 55 } else { 64 }) }) });
        let nx = (if ((w <= 55) && (al_wrap((i + 1)) < n)) { al_vec_ref(iv, al_wrap((i + 1))) } else { None });
        let nx_ds = (if nx.is_none() { None } else { xa_air_inst_dsts(nx) });
        let adj = if ((!nx.is_none()) &&
                (xa_air_inst_op(nx).to_string() == "l.sar") &&
                pairp(nx_ds) &&
                tail(nx_ds).is_none() &&
                (xa_air_inst_args(nx) == vec![vec![sym("var"), dn], vec![sym("imm-i"), 3]])) {
            xa_air_v_dst_name(head(nx_ds))
        } else {
            None
        };
        if (w > 55) {
            xa_air_r3us_b0_seed(iv, al_wrap((i + 1)), n, def_m, vt, tid, shl_m, sw_m, cons(ins, acc))
        } else if (!adj.is_none()) {
            xa_air_r3us_b0_seed(iv, al_wrap((i + 1)), n, def_m, vt, tid, map_put(shl_m, dn, adj), map_put(sw_m, adj, w), cons(ins, acc))
        } else {
            let fv = xa_air_opt_fresh_var("_us0_", tid, vt);
            let un = head(fv);
            xa_air_r3us_b0_seed(iv, al_wrap((i + 1)), n, def_m, map_put(vt, un, true), tail(fv), map_put(shl_m, dn, un), map_put(sw_m, un, w), cons(
                xa_air_mk_inst(
                    vec![vec![un, "i64"]],
                    "l.sar",
                    vec![vec![sym("var"), dn], vec![sym("imm-i"), 3]],
                    None,
                    xa_air_inst_src(ins),
                    None
                ),
                cons(ins, acc)
            ))
        }
    }
}

/// Unwrap `shl3`-tagged operand `op` to `(untagged-op . is-shl3-var)` when signed width at `b` is `<= maxw`.
// local
fn xa_air_r3us_unwrap(op: Val, b: i64, maxw: i64, shl3_m: Val, sw_m: Val, dom_w: Val, idom: Val, nb: i64) -> Val {
    let tg = xa_air_v_op_tag(op);
    if al_eq(tg, sym("var")) {
        let x = shl3_m.get(xa_air_v_op_arg1(op));
        if ((!x.is_none()) && (xa_air_r3us_sw_at(vec![sym("var"), x], b, sw_m, dom_w, idom, nb) <= maxw)) {
            cons(vec![sym("var"), x], true)
        } else {
            None
        }
    } else if al_eq(tg, sym("imm-i")) {
        let k8 = xa_air_v_op_arg1(op);
        if (numberp(k8) &&
            (!f64p(k8)) &&
            (al_mod(k8, 8) == 0) &&
            (k8 >= -4611686018427387904) &&
            (k8 <= 4611686018427387903)) {
            let k = al_div(k8, 8);
            if ((maxw >= 61) || ((k >= -72057594037927936) && (k <= 72057594037927935))) {
                cons(vec![sym("imm-i"), k], None)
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

/// Rewrite `shl3`-wrapped `l.sar 3`, singleton `(range k k)` unbox, `l.and`, and compares (never emitting new `l.shl 3`).
// local
fn xa_air_r3us_rw_is(iv: Vec<Val>, i: i64, n: i64, b: i64, shl3_m: Val, def_m: Val, sw_m: Val, dom_w: Val, idom: Val, nb: i64, vt: Val, tid: i64, sm: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        vec![xa_air_list_to_vec(reverse(acc)), sm, tid, chg]
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let ds = xa_air_inst_dsts(ins);
        let one = (pairp(ds) && (tail(ds).is_none() && xa_air_inst_facts(ins).is_none()));
        let dn = (if al_truthy(&(one)) { xa_air_v_dst_name(head(ds)) } else { "" });
        let src = xa_air_inst_src(ins);
        if (al_truthy(&(one)) &&
            (op == "l.sar") &&
            (xa_list_len(as_) == 2) &&
            (nth(1, as_) == vec![sym("imm-i"), 3]) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var"))) {
            let v = xa_air_v_op_arg1(nth(0, as_));
            let ux = xa_air_r3us_unwrap(nth(0, as_), b, 61, shl3_m, sw_m, dom_w, idom, nb);
            if ((!ux.is_none()) && al_truthy(&(tail(ux))) && (!(xa_air_v_op_arg1(head(ux)) == dn))) {
                xa_air_r3us_rw_is(iv, al_wrap((i + 1)), n, b, shl3_m, def_m, sw_m, dom_w, idom, nb, vt, tid, map_put(sm, dn, head(ux)), acc, true)
            } else {
                let di = def_m.get(v);
                let dop = (if di.is_none() { "" } else { xa_air_inst_op(di).to_string() });
                let das = (if di.is_none() { None } else { xa_air_inst_args(di) });
                if ((dop == "l.val.bits") &&
                    pairp(das) &&
                    al_eq(xa_air_v_op_tag(head(das)), sym("var")) &&
                    al_truthy(&({
                        let fs = xa_air_v_val_facts(xa_air_v_op_arg1(head(das)), vt);
                        let rg = (if al_truthy(&(xa_air_v_has_fact_p(fs, "fix"))) { xa_air_opt_bw_range_fact(fs) } else { None });
                        if pairp(rg) {
                            (if (head(rg) == tail(rg)) { xa_air_s3_fixnum_p(head(rg)) } else { None })
                        } else {
                            None
                        }
                    }))) {
                    xa_air_r3us_rw_is(iv, al_wrap((i + 1)), n, b, shl3_m, def_m, sw_m, dom_w, idom, nb, vt, tid, map_put(sm, dn, vec![
                        sym("imm-i"),
                        head(xa_air_opt_bw_range_fact(xa_air_v_val_facts(xa_air_v_op_arg1(head(das)), vt)))
                    ]), acc, true)
                } else if ((dop == "l.and") &&
                    (xa_list_len(das) == 2) &&
                    al_eq(xa_air_v_op_tag(nth(0, das)), sym("var")) &&
                    shl3_m.contains_key(xa_air_v_op_arg1(nth(0, das))) &&
                    al_eq(xa_air_v_op_tag(nth(1, das)), sym("imm-i")) &&
                    al_truthy(&({
                        let m = xa_air_v_op_arg1(nth(1, das));
                        (
                            numberp(m) &&
                            ((!f64p(m)) && ((m >= 0) && ((m <= 1152921504606846975) && (al_mod(m, 8) == 0))))
                        )
                    }))) {
                    xa_air_r3us_rw_is(iv, al_wrap((i + 1)), n, b, shl3_m, def_m, sw_m, dom_w, idom, nb, vt, tid, sm, cons(
                        xa_air_mk_inst(
                            ds,
                            "l.and",
                            vec![
                                vec![sym("var"), shl3_m.get(xa_air_v_op_arg1(nth(0, das)))],
                                vec![sym("imm-i"), al_div(xa_air_v_op_arg1(nth(1, das)), 8)]
                            ],
                            None,
                            src,
                            None
                        ),
                        acc
                    ), true)
                } else if (((dop == "l.add") || (dop == "l.sub")) && (xa_list_len(das) == 2)) {
                    let u0 = xa_air_r3us_unwrap(nth(0, das), b, 58, shl3_m, sw_m, dom_w, idom, nb);
                    let u1 = xa_air_r3us_unwrap(nth(1, das), b, 58, shl3_m, sw_m, dom_w, idom, nb);
                    if ((!u0.is_none()) && (!u1.is_none()) && (al_truthy(&(tail(u0))) || al_truthy(&(tail(u1))))) {
                        xa_air_r3us_rw_is(iv, al_wrap((i + 1)), n, b, shl3_m, def_m, sw_m, dom_w, idom, nb, vt, tid, sm, cons(xa_air_mk_inst(ds, dop, vec![head(u0), head(u1)], None, src, None), acc), true)
                    } else {
                        xa_air_r3us_rw_is(iv, al_wrap((i + 1)), n, b, shl3_m, def_m, sw_m, dom_w, idom, nb, vt, tid, sm, cons(ins, acc), chg)
                    }
                } else {
                    xa_air_r3us_rw_is(iv, al_wrap((i + 1)), n, b, shl3_m, def_m, sw_m, dom_w, idom, nb, vt, tid, sm, cons(ins, acc), chg)
                }
            }
        } else if (al_truthy(&(one)) &&
            ((op == "l.eq") ||
                (op == "l.ne") ||
                (op == "l.lt") ||
                (op == "l.le") ||
                (op == "l.gt") ||
                (op == "l.ge")) &&
            (xa_list_len(as_) == 2)) {
            let u0 = xa_air_r3us_unwrap(nth(0, as_), b, 61, shl3_m, sw_m, dom_w, idom, nb);
            let u1 = xa_air_r3us_unwrap(nth(1, as_), b, 61, shl3_m, sw_m, dom_w, idom, nb);
            if ((!u0.is_none()) && (!u1.is_none()) && (al_truthy(&(tail(u0))) || al_truthy(&(tail(u1))))) {
                xa_air_r3us_rw_is(iv, al_wrap((i + 1)), n, b, shl3_m, def_m, sw_m, dom_w, idom, nb, vt, tid, sm, cons(xa_air_mk_inst(ds, op, vec![head(u0), head(u1)], None, src, None), acc), true)
            } else {
                let di = if ((!u1.is_none()) && al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var"))) {
                    def_m.get(xa_air_v_op_arg1(nth(0, as_)))
                } else {
                    None
                };
                let dop = (if di.is_none() { "" } else { xa_air_inst_op(di).to_string() });
                let das = (if di.is_none() { None } else { xa_air_inst_args(di) });
                let a0u = if (((dop == "l.add") || (dop == "l.sub")) && (xa_list_len(das) == 2)) {
                    xa_air_r3us_unwrap(nth(0, das), b, 58, shl3_m, sw_m, dom_w, idom, nb)
                } else {
                    None
                };
                let a1u = if (!a0u.is_none()) {
                    xa_air_r3us_unwrap(nth(1, das), b, 58, shl3_m, sw_m, dom_w, idom, nb)
                } else {
                    None
                };
                if ((!a0u.is_none()) && (!a1u.is_none()) && (al_truthy(&(tail(a0u))) || al_truthy(&(tail(a1u))))) {
                    let f1 = xa_air_opt_fresh_var("_us_", tid, vt);
                    let tn = head(f1);
                    xa_air_r3us_rw_is(iv, al_wrap((i + 1)), n, b, shl3_m, def_m, sw_m, dom_w, idom, nb, map_put(vt, tn, true), tail(f1), sm, cons(
                        xa_air_mk_inst(ds, op, vec![vec![sym("var"), tn], head(u1)], None, src, None),
                        cons(xa_air_mk_inst(vec![vec![tn, "i64"]], dop, vec![head(a0u), head(a1u)], None, src, None), acc)
                    ), true)
                } else {
                    xa_air_r3us_rw_is(iv, al_wrap((i + 1)), n, b, shl3_m, def_m, sw_m, dom_w, idom, nb, vt, tid, sm, cons(ins, acc), chg)
                }
            }
        } else {
            xa_air_r3us_rw_is(iv, al_wrap((i + 1)), n, b, shl3_m, def_m, sw_m, dom_w, idom, nb, vt, tid, sm, cons(ins, acc), chg)
        }
    }
}

/// Apply `xa-air-r3us-rw-is` across all blocks of `fn`.
// local
fn xa_air_r3us_rw_blks(blocks: Vec<Val>, b: i64, nb: i64, shl3_m: Val, def_m: Val, sw_m: Val, dom_w: Val, idom: Val, vt: Val, tid: i64, sm: Val, acc: Val, chg: Val) -> Val {
    if (b >= nb) {
        vec![xa_air_list_to_vec(reverse(acc)), sm, chg]
    } else {
        let blk = al_vec_ref(blocks, b);
        let iv = xa_air_blk_insts(blk);
        let r = xa_air_r3us_rw_is(iv, 0, iv.len(), b, shl3_m, def_m, sw_m, dom_w, idom, nb, vt, tid, sm, None, None);
        xa_air_r3us_rw_blks(blocks, al_wrap((b + 1)), nb, shl3_m, def_m, sw_m, dom_w, idom, vt, nth(2, r), nth(1, r), cons(
            if al_truthy(&(nth(3, r))) {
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
            },
            acc
        ), (if al_truthy(&(chg)) { chg } else { nth(3, r) }))
    }
}

/// Run `rem` rounds of 61-bit signed-width-aware `shl3` unwrapping.
// local
fn xa_air_r3us_rounds(fn_: Val, rem: i64) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    let vt = xa_air_fn_valtbl(fn_);
    if ((rem <= 0) || (nb < 2)) {
        fn_
    } else {
        let bi = xa_air_fn_blkidx(fn_);
        let idom = nth(2, xa_air_opt_blks_pri(blocks, bi));
        let pc = xa_air_opt_l_dp_pred_counts(blocks, 0, nb, bi, HashMap::new());
        let def_m = nth(
            0,
            xa_air_r1_scan_blks(blocks, 0, nb, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new())
        );
        let len_m = xa_air_bp_objlen_def_blk(blocks, 0, nb, vt, HashMap::new());
        let shl_0 = xa_air_r3us_shl3(blocks, 0, nb, HashMap::new());
        let dm0 = xa_air_r3us_domw(blocks, 0, nb, bi, pc, def_m, len_m, HashMap::new());
        let sw0 = xa_air_r3us_sw_pass(blocks, 0, nb, xa_air_r3us_sw_pass(blocks, 0, nb, HashMap::new(), dm0, idom, def_m, len_m, vt), dm0, idom, def_m, len_m, vt);
        let dm1 = xa_air_r3us_domw_add(map_keys(dm0), dm0, def_m, shl_0, sw0, vt, dm0);
        let sw1 = xa_air_r3us_sw_pass(blocks, 0, nb, HashMap::new(), dm1, idom, def_m, len_m, vt);
        let sw3 = xa_air_r3us_sw_pass(blocks, 0, nb, xa_air_r3us_sw_pass(blocks, 0, nb, sw1, dm1, idom, def_m, len_m, vt), dm1, idom, def_m, len_m, vt);
        let b0 = blocks[0];
        let b0iv = xa_air_blk_insts(b0);
        let b0sr = if al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(b0), "loop-header"))) {
            vec![b0iv, shl_0, sw3, 0]
        } else {
            xa_air_r3us_b0_seed(b0iv, 0, b0iv.len(), def_m, vt, 0, shl_0, sw3, None)
        };
        let blocks0 = if ((nth(0, b0sr)).len() == b0iv.len()) {
            blocks
        } else {
            xa_air_r2_apply_edits(
                blocks,
                0,
                nb,
                map_put(HashMap::new(), 0, xa_air_mk_blk(
                    0,
                    xa_air_blk_name(b0),
                    xa_air_blk_params(b0),
                    nth(0, b0sr),
                    xa_air_blk_term(b0),
                    xa_air_blk_attrs(b0)
                )),
                None
            )
        };
        let r = xa_air_r3us_rw_blks(blocks0, 0, nb, nth(1, b0sr), def_m, nth(2, b0sr), dm1, idom, vt, nth(3, b0sr), HashMap::new(), None, None);
        if (!(al_truthy(&(nth(2, r))))) {
            fn_
        } else {
            let b1 = nth(0, r);
            let sm = nth(1, r);
            let f1 = xa_air_opt_l_cfg_dce(
                xa_air_opt_rebuild_fn(
                    fn_,
                    (if (sm.len() == 0) { b1 } else { xa_air_opt_apply_subst_blks(b1, 0, nb, sm, None) })
                )
            );
            if al_truthy(&(xa_air_opt_loop_fn_ok_p(f1))) {
                xa_air_r3us_rounds(f1, al_wrap((rem - 1)))
            } else {
                fn_
            }
        }
    }
}

/// Hoist/CSE `(l.val.bits p)` strictly inside pure loop bodies `body` (never across exit calls or safepoints).
// local
fn xa_air_r3us_hoist_vb_fn(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    let bi = xa_air_fn_blkidx(fn_);
    if ((nb < 3) || al_truthy(&(xa_air_opt_has_handler_p(blocks, 0, nb)))) {
        fn_
    } else {
        let pri = xa_air_opt_blks_pri(blocks, bi);
        let preds_m = nth(0, pri);
        let rpo = nth(1, pri);
        let idom = nth(2, pri);
        if ((!(xa_list_len(rpo) == nb)) || al_truthy(&(xa_air_opt_rpo_has_hcase_p(rpo, blocks)))) {
            fn_
        } else {
            let hm = xa_air_opt_licm_backedges(rpo, blocks, bi, idom, HashMap::new());
            let rn = xa_air_opt_build_rpo_num(rpo, 0, HashMap::new());
            let it = xa_air_dbp_inst_tgts_blks(blocks, 0, nb, HashMap::new());
            let r = xa_air_r3us_hvb_blks(blocks, 0, nb, preds_m, hm, idom, rn, it, HashMap::new(), HashMap::new(), HashMap::new(), None);
            if (!(al_truthy(&(nth(3, r))))) {
                fn_
            } else {
                let nfn = xa_air_opt_rebuild_fn(
                    fn_,
                    xa_air_opt_apply_subst_blks(
                        xa_air_r3us_hvb_apply(blocks, 0, nb, nth(0, r), nth(1, r), nth(2, r), None),
                        0,
                        nb,
                        nth(1, r),
                        None
                    )
                );
                if al_truthy(&(xa_air_opt_loop_fn_ok_p(nfn))) {
                    nfn
                } else {
                    fn_
                }
            }
        }
    }
}

/// Scan pure `loop-header` blocks and collect safepoint-free hoisted/CSE'd `(l.val.bits p)` defs.
// local
fn xa_air_r3us_hvb_blks(blocks: Vec<Val>, h: i64, nb: i64, preds_m: Val, hm: Val, idom: Val, rn: Val, it: Val, prep_m: Val, sub_m: Val, drop_m: Val, chg: Val) -> Val {
    if (h >= nb) {
        vec![prep_m, sub_m, drop_m, chg]
    } else {
        let blk = al_vec_ref(blocks, h);
        let at = xa_air_blk_attrs(blk);
        let backs = hm.get(h);
        let body = if ((h > 0) &&
                pairp(backs) &&
                al_truthy(&(xa_air_v_has_attr_p(at, "loop-header"))) &&
                (!(al_truthy(&(xa_air_v_has_attr_p(at, "handler"))))) &&
                (!it.contains_key(xa_air_blk_name(blk).to_string())) &&
                pairp(xa_air_blk_params(blk))) {
            xa_air_opt_licm_body_wl(backs, map_put(HashMap::new(), h, true), preds_m, rn)
        } else {
            None
        };
        if (body.is_none() || (!(al_truthy(&(xa_air_r3mb_pure_body_p(map_keys(body), blocks)))))) {
            xa_air_r3us_hvb_blks(blocks, al_wrap((h + 1)), nb, preds_m, hm, idom, rn, it, prep_m, sub_m, drop_m, chg)
        } else {
            let r = xa_air_r3us_hvb_ps(xa_air_blk_params(blk), h, body, blocks, nb, idom, prep_m, sub_m, drop_m, chg);
            xa_air_r3us_hvb_blks(blocks, al_wrap((h + 1)), nb, preds_m, hm, idom, rn, it, nth(0, r), nth(1, r), nth(2, r), nth(3, r))
        }
    }
}

/// Collect hoist/CSE entries for each `val (fix)` param of pure header `h` (requires `>= 1` occurrence in `body`).
// local
fn xa_air_r3us_hvb_ps(ps: Val, h: i64, body: Val, blocks: Vec<Val>, nb: i64, idom: Val, prep_m: Val, sub_m: Val, drop_m: Val, chg: Val) -> Val {
    if ps.is_none() {
        vec![prep_m, sub_m, drop_m, chg]
    } else {
        let p = head(ps);
        let pn = xa_air_v_param_name(p);
        let ok = if (xa_air_v_param_type(p).to_string() == "val") {
            xa_air_v_has_fact_p(xa_air_v_param_facts(p), "fix")
        } else {
            None
        };
        let dr = if al_truthy(&(ok)) {
            xa_air_r3us_hvb_find(blocks, 0, nb, h, body, pn, idom, None, None)
        } else {
            None
        };
        let ds = (if dr.is_none() { None } else { head(dr) });
        if (ds.is_none() || (!al_truthy(&(tail(dr)))) || (tail(ds).is_none() && (head(head(ds)) == h))) {
            xa_air_r3us_hvb_ps(tail(ps), h, body, blocks, nb, idom, prep_m, sub_m, drop_m, chg)
        } else {
            let hn = xa_air_r3us_hvb_pick(ds, h, head(ds));
            let kn = head(tail(hn));
            let hoist = (!(head(hn) == h));
            xa_air_r3us_hvb_ps(tail(ps), h, body, blocks, nb, idom, if al_truthy(&(hoist)) {
                map_put(prep_m, h, cons(tail(tail(hn)), prep_m.get(h)))
            } else {
                prep_m
            }, xa_air_r3us_hvb_subs(ds, kn, sub_m), (if al_truthy(&(hoist)) { map_put(drop_m, kn, true) } else { drop_m }), true)
        }
    }
}

/// Find `(l.val.bits pn)` defs strictly inside pure loop `body` blocks dominated by `h`, returning `(defs . any-in-body)`.
// local
fn xa_air_r3us_hvb_find(blocks: Vec<Val>, b: i64, nb: i64, h: i64, body: Val, pn: Val, idom: Val, acc: Val, in_b: Val) -> Val {
    if (b >= nb) {
        cons(acc, in_b)
    } else {
        let ok = (if body.contains_key(b) { xa_air_r1_dom_p(h, b, idom, nb) } else { None });
        let a1 = if al_truthy(&(ok)) {
            xa_air_r3us_hvb_is(xa_air_blk_insts(al_vec_ref(blocks, b)), 0, (xa_air_blk_insts(al_vec_ref(blocks, b))).len(), b, pn, acc)
        } else {
            acc
        };
        xa_air_r3us_hvb_find(blocks, al_wrap((b + 1)), nb, h, body, pn, idom, a1, (if al_truthy(&(in_b)) { in_b } else { (!(al_eq(a1, acc))) }))
    }
}

/// Scan instructions for metadata-free `(l.val.bits pn)`.
// local
fn xa_air_r3us_hvb_is(iv: Vec<Val>, i: i64, n: i64, b: i64, pn: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        let ins = al_vec_ref(iv, i);
        let ds = xa_air_inst_dsts(ins);
        let hit = (
            (xa_air_inst_op(ins).to_string() == "l.val.bits") &&
            (
                pairp(ds) &&
                (
                    tail(ds).is_none() &&
                    (
                        xa_air_inst_facts(ins).is_none() &&
                        (xa_air_inst_attrs(ins).is_none() && (xa_air_inst_args(ins) == vec![vec![sym("var"), pn]]))
                    )
                )
            )
        );
        xa_air_r3us_hvb_is(iv, al_wrap((i + 1)), n, b, pn, if al_truthy(&(hit)) {
            cons(cons(b, cons(xa_air_v_dst_name(head(ds)), ins)), acc)
        } else {
            acc
        })
    }
}

/// Pick `h`'s earliest `(l.val.bits p)` def if present (last match in `ds` since `hvb-is` prepends), else `best`.
// local
fn xa_air_r3us_hvb_pick(ds: Val, h: i64, best: Val) -> Val {
    if ds.is_none() {
        best
    } else if (head(head(ds)) == h) {
        xa_air_r3us_hvb_pick(tail(ds), h, head(ds))
    } else {
        xa_air_r3us_hvb_pick(tail(ds), h, best)
    }
}

/// Map redundant `(l.val.bits p)` dsts in `ds` to `kn`.
// local
fn xa_air_r3us_hvb_subs(ds: Val, kn: Val, sub_m: Val) -> Val {
    if ds.is_none() {
        sub_m
    } else {
        let dn = head(tail(head(ds)));
        xa_air_r3us_hvb_subs(tail(ds), kn, (if (dn == kn) { sub_m } else { map_put(sub_m, dn, vec![sym("var"), kn]) }))
    }
}

/// Apply hoisted/CSE'd `(l.val.bits p)` edits across `blocks`.
// local
fn xa_air_r3us_hvb_apply(blocks: Vec<Val>, b: i64, nb: i64, prep_m: Val, sub_m: Val, drop_m: Val, acc: Val) -> Val {
    if (b >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let blk = al_vec_ref(blocks, b);
        let iv = xa_air_blk_insts(blk);
        let pr = prep_m.get(b);
        let kept = xa_air_r3us_hvb_flt(iv, 0, iv.len(), sub_m, drop_m, None);
        xa_air_r3us_hvb_apply(blocks, al_wrap((b + 1)), nb, prep_m, sub_m, drop_m, cons(
            xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                xa_air_list_to_vec((if pr.is_none() { kept } else { xa_append_fast(reverse(pr), kept) })),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            ),
            acc
        ))
    }
}

/// Filter out hoisted or CSE'd `(l.val.bits p)` instructions.
// local
fn xa_air_r3us_hvb_flt(iv: Vec<Val>, i: i64, n: i64, sub_m: Val, drop_m: Val, acc: Val) -> Val {
    if (i >= n) {
        reverse(acc)
    } else {
        let ins = al_vec_ref(iv, i);
        let ds = xa_air_inst_dsts(ins);
        let dn = (if (pairp(ds) && tail(ds).is_none()) { xa_air_v_dst_name(head(ds)) } else { "" });
        xa_air_r3us_hvb_flt(iv, al_wrap((i + 1)), n, sub_m, drop_m, (if (sub_m.contains_key(dn) || drop_m.contains_key(dn)) { acc } else { cons(ins, acc) }))
    }
}

/// Public Pass 1 entry: safepoint-free `l.val.bits` hoist, multi-latch `uiv2` (skipping `call.rt` rebox `uiv2xv_`), and `shl3` unwrap.
pub fn xa_air_opt_r3_ml_unbox_iv_fn(fn_: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) {
        fn_
    } else {
        let f1 = xa_air_r3us_hoist_vb_fn(fn_);
        let f2a = head(xa_air_opt_uiv2_fn_ex(f1));
        let f2 = if (al_eq(f2a, f1) ||
                (xa_air_r3ml_scan_blks(xa_air_fn_blocks(f2a), 0, xa_air_fn_blocks(f2a).len(), sym("uivx"), 0) > 0)) {
            f1
        } else {
            f2a
        };
        xa_air_r3us_rounds((if al_eq(f2, f1) { f1 } else { xa_air_opt_l_fn_core(f2) }), 3)
    }
}

/// Shared cold-marker + preheader replacement for `r3ss-peel-entry` and `r3mb-ver`.
// local
fn xa_air_r3ml_mark_cold(blocks: Vec<Val>, b: i64, nb: i64, h: i64, flag: Val, pre: i64, npre: Val, dset: Val, acc: Val) -> Val {
    if (b >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let blk = al_vec_ref(blocks, b);
        let at = xa_air_blk_attrs(blk);
        let cat1 = (if al_truthy(&(xa_air_v_has_attr_p(at, "cold"))) { at } else { cons("cold", at) });
        let nbk = (if (b == pre) { npre } else { (if (b == h) { xa_air_mk_blk(
            b,
            xa_air_blk_name(blk),
            xa_air_blk_params(blk),
            xa_air_blk_insts(blk),
            xa_air_blk_term(blk),
            cons(flag, cat1)
        ) } else { (if dset.contains_key(b) { xa_air_mk_blk(
            b,
            xa_air_blk_name(blk),
            xa_air_blk_params(blk),
            xa_air_blk_insts(blk),
            xa_air_blk_term(blk),
            cat1
        ) } else { blk }) }) });
        xa_air_r3ml_mark_cold(blocks, al_wrap((b + 1)), nb, h, flag, pre, npre, dset, cons(nbk, acc))
    }
}

/// Shared `dset` cloner for `r3ss-peel-entry` (`sp = nil`) and `r3mb-ver` (folds strictly inside `body`).
// local
fn xa_air_r3ml_clone(bids: Val, h: i64, flag: Val, blocks: Vec<Val>, vren: Val, bset_n: Val, sfx: Val, sp: Val, body: Val, idom: Val, nb: i64, def_m: Val, acc: Val) -> Val {
    if bids.is_none() {
        reverse(acc)
    } else {
        let b = head(bids);
        let blk = al_vec_ref(blocks, b);
        let iv0 = xa_air_blk_insts(blk);
        let iv1 = if ((!sp.is_none()) && body.contains_key(b)) {
            xa_air_r3mb_fold_is(iv0, 0, iv0.len(), b, sp, idom, nb, def_m, None)
        } else {
            iv0
        };
        let nis = xa_air_r2u_ren_insts(iv1, 0, iv1.len(), vren, bset_n, "", "", sfx, None);
        let nps = xa_air_r2u_ren_dsts(xa_air_blk_params(blk), vren, None);
        let tm = xa_air_blk_term(blk);
        let ntm = if tm.is_none() {
            None
        } else {
            xa_air_mk_term(
                xa_air_term_op(tm),
                xa_air_r2u_ren_ops(xa_air_term_args(tm), vren, bset_n, "", "", sfx, None),
                xa_air_term_src(tm),
                xa_air_term_attrs(tm)
            )
        };
        let nat = (if (b == h) { cons(flag, xa_air_blk_attrs(blk)) } else { xa_air_blk_attrs(blk) });
        xa_air_r3ml_clone(tail(bids), h, flag, blocks, vren, bset_n, sfx, sp, body, idom, nb, def_m, cons(xa_air_mk_blk(-1, concat(xa_air_blk_name(blk).to_string(), sfx), nps, nis, ntm, nat), acc))
    }
}

/// Drop block params whose non-self incoming edges all carry the same dominating operand.
// local
fn xa_air_r3ss_elim_inv(fn_: Val, rem: i64) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    let bi = xa_air_fn_blkidx(fn_);
    let vt = xa_air_fn_valtbl(fn_);
    if ((rem <= 0) || (nb < 3)) {
        fn_
    } else {
        let idom = nth(2, xa_air_opt_blks_pri(blocks, bi));
        let it = xa_air_dbp_inst_tgts_blks(blocks, 0, nb, HashMap::new());
        let frefs = xa_air_uiv_fact_refs(
            fn_,
            blocks,
            0,
            nb,
            xa_air_dbp_mark_pfacts(xa_air_fn_params(fn_), HashMap::new())
        );
        let f1 = xa_air_r3ss_ei_scan(fn_, blocks, 1, nb, idom, it, frefs, vt);
        if al_eq(f1, fn_) {
            fn_
        } else {
            xa_air_r3ss_elim_inv(f1, al_wrap((rem - 1)))
        }
    }
}

/// Scan blocks `b..nb-1` for invariant block params and substitute them out.
// local
fn xa_air_r3ss_ei_scan(fn_: Val, blocks: Vec<Val>, b: i64, nb: i64, idom: Val, it: Val, frefs: Val, vt: Val) -> Val {
    if (b >= nb) {
        fn_
    } else {
        let blk = al_vec_ref(blocks, b);
        let bn = xa_air_blk_name(blk).to_string();
        let ps = xa_air_blk_params(blk);
        let at = xa_air_blk_attrs(blk);
        if (ps.is_none() || al_truthy(&(xa_air_v_has_attr_p(at, "handler"))) || it.contains_key(bn)) {
            xa_air_r3ss_ei_scan(fn_, blocks, al_wrap((b + 1)), nb, idom, it, frefs, vt)
        } else {
            let r = xa_air_r3ss_ei_part(ps, 0, b, bn, blocks, nb, idom, frefs, vt, HashMap::new(), HashMap::new(), None);
            if ((nth(0, r)).len() == 0) {
                xa_air_r3ss_ei_scan(fn_, blocks, al_wrap((b + 1)), nb, idom, it, frefs, vt)
            } else {
                let nbk = xa_air_mk_blk(b, xa_air_blk_name(blk), nth(2, r), xa_air_blk_insts(blk), xa_air_blk_term(blk), at);
                let b1 = xa_air_r3ss_drop_edges(xa_air_r2_apply_edits(blocks, 0, nb, map_put(HashMap::new(), b, nbk), None), 0, nb, bn, nth(0, r), None);
                let nfn = xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn_, xa_air_opt_apply_subst_blks(b1, 0, nb, nth(1, r), None)));
                if al_truthy(&(xa_air_opt_loop_fn_ok_p(nfn))) {
                    nfn
                } else {
                    xa_air_r3ss_ei_scan(fn_, blocks, al_wrap((b + 1)), nb, idom, it, frefs, vt)
                }
            }
        }
    }
}

/// Partition `ps` into `(list drop-idx-m sub-m kept-ps)`.
// local
fn xa_air_r3ss_ei_part(ps: Val, j: i64, b: i64, bn: Val, blocks: Vec<Val>, nb: i64, idom: Val, frefs: Val, vt: Val, dm: Val, sm: Val, kept: Val) -> Val {
    if ps.is_none() {
        vec![dm, sm, reverse(kept)]
    } else {
        let p = head(ps);
        let pn = xa_air_v_param_name(p);
        let v = if frefs.contains_key(pn) {
            None
        } else {
            xa_air_r3ss_ei_same(xa_air_uiv2_edges(blocks, 0, nb, bn, j, None), pn, None)
        };
        let ok = if (!v.is_none()) {
            if al_eq(xa_air_v_op_tag(v), sym("imm-i")) {
                true
            } else {
                if al_eq(xa_air_v_op_tag(v), sym("var")) {
                    {
                        let db = nth(3, xa_air_v_val_entry(xa_air_v_op_arg1(v), vt));
                        if (!db.is_none()) {
                            if (db < 0) {
                                true
                            } else {
                                (if (!(db == b)) { xa_air_r1_dom_p(db, b, idom, nb) } else { None })
                            }
                        } else {
                            None
                        }
                    }
                } else {
                    None
                }
            }
        } else {
            None
        };
        xa_air_r3ss_ei_part(tail(ps), al_wrap((j + 1)), b, bn, blocks, nb, idom, frefs, vt, (if al_truthy(&(ok)) { map_put(dm, j, true) } else { dm }), (if al_truthy(&(ok)) { map_put(sm, pn, v) } else { sm }), (if al_truthy(&(ok)) { kept } else { cons(p, kept) }))
    }
}

/// Return the single non-self operand shared by all edges in `eds`, or nil.
// local
fn xa_air_r3ss_ei_same(eds: Val, pn: Val, cur: Val) -> Val {
    if eds.is_none() {
        cur
    } else {
        let a = tail(head(eds));
        if (al_eq(xa_air_v_op_tag(a), sym("var")) && (xa_air_v_op_arg1(a) == pn)) {
            xa_air_r3ss_ei_same(tail(eds), pn, cur)
        } else if (cur.is_none() || (a == cur)) {
            xa_air_r3ss_ei_same(tail(eds), pn, a)
        } else {
            None
        }
    }
}

/// Drop arg indices in `dm` from every `blk-ref` to `bn`.
// local
fn xa_air_r3ss_drop_edges(blocks: Vec<Val>, b: i64, nb: i64, bn: Val, dm: Val, acc: Val) -> Val {
    if (b >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let blk = al_vec_ref(blocks, b);
        let tm = xa_air_blk_term(blk);
        let ntm = if tm.is_none() {
            None
        } else {
            xa_air_mk_term(
                xa_air_term_op(tm),
                xa_air_r3ss_drop_ops(xa_air_term_args(tm), bn, dm, None),
                xa_air_term_src(tm),
                xa_air_term_attrs(tm)
            )
        };
        xa_air_r3ss_drop_edges(blocks, al_wrap((b + 1)), nb, bn, dm, cons(
            xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                xa_air_blk_insts(blk),
                ntm,
                xa_air_blk_attrs(blk)
            ),
            acc
        ))
    }
}

/// Rewrite `blk-ref`/`sw-arm` args targeting `bn` by dropping indices in `dm`.
// local
fn xa_air_r3ss_drop_ops(ops: Val, bn: Val, dm: Val, acc: Val) -> Val {
    if ops.is_none() {
        reverse(acc)
    } else {
        let o = head(ops);
        let tg = xa_air_v_op_tag(o);
        let no = (if (al_eq(tg, sym("blk-ref")) && (xa_air_v_op_arg1(o).to_string() == bn)) { vec![sym("blk-ref"), xa_air_v_op_arg1(o), xa_air_r3ss_flt(nth(2, o), 0, dm, true, None)] } else { (if (al_eq(tg, sym("sw-arm")) && ((xa_air_v_op_arg1(nth(2, o))).to_string() == bn)) { vec![
            sym("sw-arm"),
            nth(1, o),
            vec![
                sym("blk-ref"),
                xa_air_v_op_arg1(nth(2, o)),
                xa_air_r3ss_flt(nth(2, nth(2, o)), 0, dm, true, None)
            ]
        ] } else { o }) });
        xa_air_r3ss_drop_ops(tail(ops), bn, dm, cons(no, acc))
    }
}

/// Keep elements of `xs` where `(has m j)` matches `(not neg)`.
// local
fn xa_air_r3ss_flt(xs: Val, j: i64, m: Val, neg: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        xa_air_r3ss_flt(tail(xs), al_wrap((j + 1)), m, neg, if al_truthy(&((if al_truthy(&(neg)) { (!m.contains_key(j)) } else { m.contains_key(j) }))) {
            cons(head(xs), acc)
        } else {
            acc
        })
    }
}

/// Map `H`'s param names to indices (nil if any param is referenced in a fact).
// local
fn xa_air_r3ss_pidx(ps: Val, j: i64, frefs: Val, m: Val) -> Val {
    if ps.is_none() {
        m
    } else {
        let pn = xa_air_v_param_name(head(ps));
        if frefs.contains_key(pn) {
            None
        } else {
            xa_air_r3ss_pidx(tail(ps), al_wrap((j + 1)), frefs, map_put(m, pn, j))
        }
    }
}

/// Verify every use of `p-idx` keys outside `h` lies in `dom_t` or `dom_f`, returning `(lt-m . lf-m)` or nil.
// local
fn xa_air_r3ss_chk_uses(blocks: Vec<Val>, b: i64, nb: i64, h: i64, p_idx: Val, dt: Val, df: Val, lt: Val, lf: Val) -> Val {
    if (b >= nb) {
        cons(lt, lf)
    } else if (b == h) {
        xa_air_r3ss_chk_uses(blocks, al_wrap((b + 1)), nb, h, p_idx, dt, df, lt, lf)
    } else {
        let blk = al_vec_ref(blocks, b);
        let iv = xa_air_blk_insts(blk);
        let tm = xa_air_blk_term(blk);
        let r1 = xa_air_r3ss_cu_is(iv, 0, iv.len(), p_idx, dt.contains_key(b), df.contains_key(b), lt, lf);
        let r2 = if (r1.is_none() || tm.is_none()) {
            r1
        } else {
            xa_air_r3ss_cu_ops(xa_air_term_args(tm), p_idx, dt.contains_key(b), df.contains_key(b), head(r1), tail(r1))
        };
        if r2.is_none() {
            None
        } else {
            xa_air_r3ss_chk_uses(blocks, al_wrap((b + 1)), nb, h, p_idx, dt, df, head(r2), tail(r2))
        }
    }
}

/// Check instruction args in one block for `xa-air-r3ss-chk-uses`.
// local
fn xa_air_r3ss_cu_is(iv: Vec<Val>, i: i64, n: i64, p_idx: Val, in_t: Val, in_f: Val, lt: Val, lf: Val) -> Val {
    if (i >= n) {
        cons(lt, lf)
    } else {
        let r = xa_air_r3ss_cu_ops(xa_air_inst_args(al_vec_ref(iv, i)), p_idx, in_t, in_f, lt, lf);
        if r.is_none() {
            None
        } else {
            xa_air_r3ss_cu_is(iv, al_wrap((i + 1)), n, p_idx, in_t, in_f, head(r), tail(r))
        }
    }
}

/// Record `lt`/`lf` liveness of `p-idx` keys across operand list `ops`.
// local
fn xa_air_r3ss_cu_ops(ops: Val, p_idx: Val, in_t: Val, in_f: Val, lt: Val, lf: Val) -> Val {
    if ops.is_none() {
        cons(lt, lf)
    } else {
        let o = head(ops);
        let tg = xa_air_v_op_tag(o);
        if al_eq(tg, sym("var")) {
            let idx = p_idx.get(xa_air_v_op_arg1(o));
            if (idx.is_none() || (idx < 0)) {
                if ((!idx.is_none()) && (!al_truthy(&(in_t))) && (!al_truthy(&(in_f)))) {
                    None
                } else {
                    xa_air_r3ss_cu_ops(tail(ops), p_idx, in_t, in_f, lt, lf)
                }
            } else if ((!al_truthy(&(in_t))) && (!al_truthy(&(in_f)))) {
                None
            } else {
                xa_air_r3ss_cu_ops(tail(ops), p_idx, in_t, in_f, (if al_truthy(&(in_t)) { map_put(lt, idx, true) } else { lt }), (if al_truthy(&(in_f)) { map_put(lf, idx, true) } else { lf }))
            }
        } else if al_eq(tg, sym("blk-ref")) {
            xa_air_r3ss_cu_ops(xa_append_fast(nth(2, o), tail(ops)), p_idx, in_t, in_f, lt, lf)
        } else if al_eq(tg, sym("sw-arm")) {
            xa_air_r3ss_cu_ops(cons(nth(2, o), tail(ops)), p_idx, in_t, in_f, lt, lf)
        } else {
            xa_air_r3ss_cu_ops(tail(ops), p_idx, in_t, in_f, lt, lf)
        }
    }
}

/// Build renamed params + subst-map for one split arm (`lm`).
// local
fn xa_air_r3ss_mk_arm_ps(hps: Val, j: i64, lm: Val, sfx: Val, vt: Val, ps: Val, sm: Val) -> Val {
    if hps.is_none() {
        cons(reverse(ps), sm)
    } else if (!lm.contains_key(j)) {
        xa_air_r3ss_mk_arm_ps(tail(hps), al_wrap((j + 1)), lm, sfx, vt, ps, sm)
    } else {
        let p = head(hps);
        let pn = xa_air_v_param_name(p);
        let nn = xa_air_opt_loop_fresh_blk(concat(pn, sfx), "", j, vt, HashMap::new());
        xa_air_r3ss_mk_arm_ps(tail(hps), al_wrap((j + 1)), lm, sfx, map_put(vt, nn, true), cons(vec![nn, xa_air_v_param_type(p), xa_air_v_param_facts(p)], ps), map_put(sm, pn, vec![sym("var"), nn]))
    }
}

/// Static arm `'t`, `'f`, or `'u` for edge from `pb` passing `arg` to dispatch `(cmp pd k)`.
// local
fn xa_air_r3ss_edge_dir(arg: Val, pb: i64, cmp: Val, pd: Val, k: Val, dt: Val, df: Val, def_m: Val, sw_m: Val, dm: Val, idom: Val, nb: i64) -> Val {
    if (al_eq(xa_air_v_op_tag(arg), sym("imm-i")) &&
        al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(arg))))) {
        let v = xa_air_v_op_arg1(arg);
        if al_truthy(&((if (cmp == "l.eq") { (v == k) } else { (if (cmp == "l.ne") { (!(v == k)) } else { (if (cmp == "l.lt") { (v < k) } else { (if (cmp == "l.le") { (v <= k) } else { (if (cmp == "l.gt") { (v > k) } else { (if (cmp == "l.ge") { (v >= k) } else { None }) }) }) }) }) }))) {
            true
        } else {
            sym("f")
        }
    } else if (al_eq(xa_air_v_op_tag(arg), sym("var")) && (xa_air_v_op_arg1(arg) == pd)) {
        if dt.contains_key(pb) {
            true
        } else if df.contains_key(pb) {
            sym("f")
        } else {
            sym("u")
        }
    } else if (al_eq(xa_air_v_op_tag(arg), sym("var")) &&
        (xa_air_r3us_sw_at(vec![sym("var"), pd], pb, sw_m, dm, idom, nb) <= 61)) {
        let ins = def_m.get(xa_air_v_op_arg1(arg));
        let iop = (if ins.is_none() { "" } else { xa_air_inst_op(ins).to_string() });
        let as_ = (if ins.is_none() { None } else { xa_air_inst_args(ins) });
        let d = if (((iop == "l.add") || (iop == "l.sub")) &&
                (xa_list_len(as_) == 2) &&
                (nth(0, as_) == vec![sym("var"), pd]) &&
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
                al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_))))) &&
                (xa_air_v_op_arg1(nth(1, as_)) >= -16) &&
                (xa_air_v_op_arg1(nth(1, as_)) <= 16)) {
            if (iop == "l.sub") {
                al_wrap((0 - xa_air_v_op_arg1(nth(1, as_))))
            } else {
                xa_air_v_op_arg1(nth(1, as_))
            }
        } else {
            0
        };
        if ((d > 0) && dt.contains_key(pb) && ((cmp == "l.gt") || (cmp == "l.ge"))) {
            true
        } else if ((d > 0) && df.contains_key(pb) && ((cmp == "l.lt") || (cmp == "l.le"))) {
            sym("f")
        } else if ((d < 0) && dt.contains_key(pb) && ((cmp == "l.lt") || (cmp == "l.le"))) {
            true
        } else if ((d < 0) && df.contains_key(pb) && ((cmp == "l.gt") || (cmp == "l.ge"))) {
            sym("f")
        } else {
            sym("u")
        }
    } else {
        sym("u")
    }
}

/// Redirect one `blk-ref` targeting `H` in block `pb`, returning `(list new-op ht-ed hf-ed)`.
// local
fn xa_air_r3ss_rw_one(o: Val, pb: i64, st: Val, ht_ed: Val, hf_ed: Val) -> Val {
    if (al_eq(xa_air_v_op_tag(o), sym("blk-ref")) && (xa_air_v_op_arg1(o).to_string() == st[1])) {
        let as_ = nth(2, o);
        let dir = xa_air_r3ss_edge_dir(nth(st[6], as_), pb, st[7], st[8], st[9], st[10], st[11], st[18], st[19], st[20], st[21], st[22]);
        if al_eq(dir, true) {
            vec![vec![sym("blk-ref"), st[3], xa_air_r3ss_flt(as_, 0, st[12], None, None)], true, hf_ed]
        } else if al_eq(dir, sym("f")) {
            vec![vec![sym("blk-ref"), st[5], xa_air_r3ss_flt(as_, 0, st[13], None, None)], ht_ed, true]
        } else {
            vec![o, ht_ed, hf_ed]
        }
    } else {
        vec![o, ht_ed, hf_ed]
    }
}

/// Redirect `blk-ref` edges to `H` in block `pb`, returning `(list ops ht-ed hf-ed)`.
// local
fn xa_air_r3ss_rw_ops(ops: Val, pb: i64, st: Val, ht_ed: Val, hf_ed: Val, acc: Val) -> Val {
    if ops.is_none() {
        vec![reverse(acc), ht_ed, hf_ed]
    } else {
        let o = head(ops);
        let r = if al_eq(xa_air_v_op_tag(o), sym("sw-arm")) {
            {
                let r1 = xa_air_r3ss_rw_one(nth(2, o), pb, st, ht_ed, hf_ed);
                vec![vec![sym("sw-arm"), nth(1, o), nth(0, r1)], nth(1, r1), nth(2, r1)]
            }
        } else {
            xa_air_r3ss_rw_one(o, pb, st, ht_ed, hf_ed)
        };
        xa_air_r3ss_rw_ops(tail(ops), pb, st, nth(1, r), nth(2, r), cons(nth(0, r), acc))
    }
}

/// True when prefix insts `iv[i..end)` are pure metadata-free scalar ops not in `frefs`/`skip`.
// local
fn xa_air_r3ss_pfx_ok(iv: Vec<Val>, i: i64, end: i64, frefs: Val, skip: Val) -> Val {
    if (i >= end) {
        true
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let ds = xa_air_inst_dsts(ins);
        if (pairp(ds) &&
            tail(ds).is_none() &&
            xa_air_inst_facts(ins).is_none() &&
            xa_air_inst_attrs(ins).is_none() &&
            (!frefs.contains_key(xa_air_v_dst_name(head(ds)))) &&
            (!(xa_air_v_dst_name(head(ds)) == skip)) &&
            ((op == "l.shl") ||
                (op == "l.sar") ||
                (op == "l.and") ||
                (op == "l.or") ||
                (op == "l.xor") ||
                (op == "l.add") ||
                (op == "l.sub") ||
                (op == "l.val.bits"))) {
            xa_air_r3ss_pfx_ok(iv, al_wrap((i + 1)), end, frefs, skip)
        } else {
            None
        }
    }
}

/// Clone prefix insts `iv[i..end)` with fresh dsts for one split arm, updating `sm`.
// local
fn xa_air_r3ss_clone_pfx(iv: Vec<Val>, i: i64, end: i64, sfx: Val, vt: Val, sm: Val, acc: Val) -> Val {
    if (i >= end) {
        cons(reverse(acc), sm)
    } else {
        let ins = al_vec_ref(iv, i);
        let d0 = head(xa_air_inst_dsts(ins));
        let dn = xa_air_v_dst_name(d0);
        let ndn = xa_air_opt_loop_fresh_blk(concat(dn, sfx), "", i, vt, HashMap::new());
        xa_air_r3ss_clone_pfx(iv, al_wrap((i + 1)), end, sfx, map_put(vt, ndn, true), map_put(sm, dn, vec![sym("var"), ndn]), cons(
            xa_air_mk_inst(
                vec![vec![ndn, xa_air_v_dst_type(d0)]],
                xa_air_inst_op(ins),
                xa_air_opt_subst_ops(xa_air_inst_args(ins), sm, None),
                None,
                xa_air_inst_src(ins),
                None
            ),
            acc
        ))
    }
}

/// Add prefix dsts (`-1`) into `p-idx` or mark prefix-referenced header params live in `m`.
// local
fn xa_air_r3ss_pfx_scan(iv: Vec<Val>, i: i64, end: i64, p_idx: Val, mode: Val, m: Val) -> Val {
    if (i >= end) {
        m
    } else {
        xa_air_r3ss_pfx_scan(iv, al_wrap((i + 1)), end, p_idx, mode, if al_eq(mode, sym("idx")) {
            map_put(m, xa_air_v_dst_name(head(xa_air_inst_dsts(al_vec_ref(iv, i)))), -1)
        } else {
            head(xa_air_r3ss_cu_ops(xa_air_inst_args(al_vec_ref(iv, i)), p_idx, true, None, m, m))
        })
    }
}

/// Rewrite all blocks for one dispatch state-split of header `h`.
// local
fn xa_air_r3ss_rw_blks(blocks: Vec<Val>, b: i64, nb: i64, st: Val, ht_ed: Val, hf_ed: Val, acc: Val) -> Val {
    if (b >= nb) {
        vec![xa_air_list_to_vec(reverse(acc)), ht_ed, hf_ed]
    } else {
        let blk = al_vec_ref(blocks, b);
        let iv0 = xa_air_blk_insts(blk);
        let tm0 = xa_air_blk_term(blk);
        let h = st[0];
        let bt = st[2];
        let bf = st[4];
        let lsm = (if st[10].contains_key(b) { st[16] } else { (if st[11].contains_key(b) { st[17] } else { None }) });
        let iv0b = (if (b == h) { xa_air_list_to_vec(vec![al_vec_ref(iv0, al_wrap((iv0.len() - 1)))]) } else { (if ((b == bt) && pairp(st[23])) { xa_air_list_to_vec(xa_append_fast(st[23], reverse(xa_air_opt_gvn_prefix(iv0, 0, iv0.len(), None)))) } else { (if ((b == bf) && pairp(st[24])) { xa_air_list_to_vec(xa_append_fast(st[24], reverse(xa_air_opt_gvn_prefix(iv0, 0, iv0.len(), None)))) } else { iv0 }) }) });
        let iv1 = (if lsm.is_none() { iv0b } else { xa_air_opt_subst_insts_if_changed(iv0b, 0, iv0b.len(), lsm) });
        let tm1 = (if (tm0.is_none() || lsm.is_none()) { tm0 } else { xa_air_opt_subst_term(tm0, lsm) });
        let tr = (if (b == h) { {
            let hvs = xa_air_opt_loop_param_vars(xa_air_blk_params(blk), None);
            vec![
                xa_air_mk_term(
                    "br",
                    vec![
                        head(xa_air_term_args(tm0)),
                        vec![sym("blk-ref"), st[3], xa_air_r3ss_flt(hvs, 0, st[12], None, None)],
                        vec![sym("blk-ref"), st[5], xa_air_r3ss_flt(hvs, 0, st[13], None, None)]
                    ],
                    xa_air_term_src(tm0),
                    xa_air_term_attrs(tm0)
                ),
                ht_ed,
                hf_ed
            ]
        } } else { (if tm1.is_none() { vec![None, ht_ed, hf_ed] } else { {
            let rr = xa_air_r3ss_rw_ops(xa_air_term_args(tm1), b, st, ht_ed, hf_ed, None);
            vec![
                xa_air_mk_term(xa_air_term_op(tm1), nth(0, rr), xa_air_term_src(tm1), xa_air_term_attrs(tm1)),
                nth(1, rr),
                nth(2, rr)
            ]
        } }) });
        let nps = (if (b == bt) { st[14] } else { (if (b == bf) { st[15] } else { xa_air_blk_params(blk) }) });
        let at0 = xa_air_blk_attrs(blk);
        let nat = if (((b == bt) || (b == bf)) && (!(al_truthy(&(xa_air_v_has_attr_p(at0, "loop-header")))))) {
            cons("loop-header", at0)
        } else {
            at0
        };
        xa_air_r3ss_rw_blks(blocks, al_wrap((b + 1)), nb, st, nth(1, tr), nth(2, tr), cons(xa_air_mk_blk(b, xa_air_blk_name(blk), nps, iv1, nth(0, tr), nat), acc))
    }
}

/// Strip `"loop-header"` from split arms that received zero redirected edges.
// local
fn xa_air_r3ss_fix_lh(blocks: Vec<Val>, bt: i64, ht_ed: Val, bf: i64, hf_ed: Val) -> Val {
    let e0 = if al_truthy(&(ht_ed)) {
        HashMap::new()
    } else {
        {
            let bk = al_vec_ref(blocks, bt);
            map_put(HashMap::new(), bt, xa_air_mk_blk(
                bt,
                xa_air_blk_name(bk),
                xa_air_blk_params(bk),
                xa_air_blk_insts(bk),
                xa_air_blk_term(bk),
                xa_air_r3ss_rm_lh(xa_air_blk_attrs(bk), None)
            ))
        }
    };
    let e1 = if al_truthy(&(hf_ed)) {
        e0
    } else {
        {
            let bk = al_vec_ref(blocks, bf);
            map_put(e0, bf, xa_air_mk_blk(
                bf,
                xa_air_blk_name(bk),
                xa_air_blk_params(bk),
                xa_air_blk_insts(bk),
                xa_air_blk_term(bk),
                xa_air_r3ss_rm_lh(xa_air_blk_attrs(bk), None)
            ))
        }
    };
    if (e1.len() == 0) {
        blocks
    } else {
        xa_air_r2_apply_edits(blocks, 0, blocks.len(), e1, None)
    }
}

/// Remove `"loop-header"` from an attribute list.
// local
fn xa_air_r3ss_rm_lh(at: Val, acc: Val) -> Val {
    if at.is_none() {
        reverse(acc)
    } else if (head(at) == "loop-header") {
        xa_air_r3ss_rm_lh(tail(at), acc)
    } else {
        xa_air_r3ss_rm_lh(tail(at), cons(head(at), acc))
    }
}

/// Count back-edges in `eds` passing constant `(i k)`.
// local
fn xa_air_r3ss_cnt_eq_t(eds: Val, body: Val, k: Val, nt: i64) -> i64 {
    if eds.is_none() {
        nt
    } else {
        let e = head(eds);
        xa_air_r3ss_cnt_eq_t(tail(eds), body, k, if (body.contains_key(head(e)) &&
                al_eq(xa_air_v_op_tag(tail(e)), sym("imm-i")) &&
                (xa_air_v_op_arg1(tail(e)) == k)) {
            al_wrap((nt + 1))
        } else {
            nt
        })
    }
}

/// Preheader dispatch specialization for unknown-entry `pre -> H` when `>= 2` back-edges pass `(i k)`.
// local
fn xa_air_r3ss_peel_entry(fn_: Val, blocks: Vec<Val>, nb: i64, h: i64, hnm: Val, dp: i64, k: Val, preds_m: Val, hm: Val, bi: Val, idom: Val, rn: Val, it: Val, vt: Val) -> Val {
    let hb = al_vec_ref(blocks, h);
    let hat = xa_air_blk_attrs(hb);
    let fat = xa_air_fn_attrs(fn_);
    let body = xa_air_opt_licm_body_wl(hm.get(h), map_put(HashMap::new(), h, true), preds_m, rn);
    let outs = xa_air_opt_licm_outside_preds(preds_m.get(h), body, None);
    let pre = if (pairp(outs) &&
            tail(outs).is_none() &&
            (!(head(outs) == h)) &&
            (!(al_truthy(&(xa_air_v_has_attr_p(hat, "r3ss-peeled"))))) &&
            (!(al_truthy(&(xa_air_v_has_attr_p(hat, "cold"))))) &&
            (!(al_truthy(&(xa_air_v_has_attr_p(fat, "opt-size"))))) &&
            (!(al_truthy(&(xa_air_v_has_attr_p(fat, "wproof-body"))))) &&
            (nb <= 800)) {
        head(outs)
    } else {
        -1
    };
    let pre_ea = (if (pre >= 0) { xa_air_opt_loop_edge_args(al_vec_ref(blocks, pre), hnm) } else { sym("no") });
    let need = (
        (pre >= 0) &&
        (
            pairp(pre_ea) &&
            (
                (!((nth(dp, pre_ea)).is_none())) &&
                (
                    (!(al_eq(xa_air_v_op_tag(nth(dp, pre_ea)), sym("imm-i")))) &&
                    (xa_air_r3ss_cnt_eq_t(xa_air_uiv2_edges(blocks, 0, nb, hnm, dp, None), body, k, 0) >= 2)
                )
            )
        )
    );
    let dsr = if al_truthy(&(need)) {
        xa_air_r3wg_dom_set(blocks, 0, nb, h, idom, it, HashMap::new(), 0)
    } else {
        None
    };
    let dset = (if ((!dsr.is_none()) && (tail(dsr) <= 500)) { head(dsr) } else { None });
    let dks = (if dset.is_none() { None } else { map_keys(dset) });
    let db = if dset.is_none() {
        None
    } else {
        xa_air_r3wg_dset(dks, -1, 0, blocks, HashMap::new(), HashMap::new())
    };
    let ok = if (!db.is_none()) {
        if al_truthy(&(xa_air_r2u_no_esc(blocks, 0, nb, dset, head(db)))) {
            xa_air_r2u_facts_clean_p(fn_, blocks, head(db))
        } else {
            None
        }
    } else {
        None
    };
    if (!al_truthy(&(ok))) {
        None
    } else {
        let sfx = xa_air_r2_pick_sfx("_sp", map_keys(head(db)), map_keys(tail(db)), vt, bi, 0);
        let vren = xa_air_r2u_build_vren(map_keys(head(db)), sfx, HashMap::new());
        let dp_nm = xa_air_opt_loop_fresh_blk(concat(hnm, "_spd"), "", h, bi, HashMap::new());
        let dps = head(xa_air_r3ss_mk_arm_ps(xa_air_blk_params(hb), 0, xa_air_r3mb_all_slots(xa_air_blk_params(hb), 0, HashMap::new()), "_sdp", vt, None, HashMap::new()));
        let dpvs = xa_air_opt_loop_param_vars(dps, None);
        let cnm = head(xa_air_opt_fresh_var("_spc_", 0, vt));
        let dblk = xa_air_mk_blk(
            -1,
            dp_nm,
            dps,
            xa_air_list_to_vec(
                vec![
                    xa_air_mk_inst(
                        vec![vec![cnm, "b1"]],
                        "l.eq",
                        vec![nth(dp, dpvs), vec![sym("imm-i"), k]],
                        None,
                        None,
                        None
                    )
                ]
            ),
            xa_air_mk_term(
                "br",
                vec![
                    vec![sym("var"), cnm],
                    vec![sym("blk-ref"), concat(hnm, sfx), xa_air_uiv_set_nth(dpvs, dp, vec![sym("imm-i"), k], None)],
                    vec![sym("blk-ref"), hnm, dpvs]
                ],
                None,
                None
            ),
            None
        );
        let fblks = xa_air_r3ml_clone(dks, h, "r3ss-peeled", blocks, vren, tail(db), sfx, None, None, None, nb, None, None);
        let npre = xa_air_opt_loop_retarget(al_vec_ref(blocks, pre), map_put(HashMap::new(), hnm, dp_nm), None, None);
        let f1 = xa_air_opt_l_fn_core(
            xa_air_opt_rebuild_fn(
                fn_,
                xa_air_opt_l_append_blks(
                    xa_air_r3ml_mark_cold(blocks, 0, nb, h, "r3ss-peeled", pre, npre, dset, None),
                    0,
                    nb,
                    cons(dblk, fblks),
                    None
                )
            )
        );
        if al_truthy(&(xa_air_opt_loop_fn_ok_p(f1))) {
            f1
        } else {
            None
        }
    }
}

/// Try state-splitting the first eligible dispatch loop-header in `hdrs`.
// local
fn xa_air_r3ss_scan(hdrs: Val, fn_: Val, blocks: Vec<Val>, nb: i64, preds_m: Val, hm: Val, bi: Val, idom: Val, pc: Val, rn: Val, it: Val, frefs: Val, def_m: Val, ucnt_m: Val, sw_m: Val, dm: Val, vt: Val) -> Val {
    if hdrs.is_none() {
        None
    } else {
        let h = head(hdrs);
        let hb = al_vec_ref(blocks, h);
        let hat = xa_air_blk_attrs(hb);
        let hnm = xa_air_blk_name(hb).to_string();
        let his = xa_air_blk_insts(hb);
        let ni = his.len();
        let htm = xa_air_blk_term(hb);
        let hps = xa_air_blk_params(hb);
        let ok0 = if (h > 0) {
            if al_truthy(&(xa_air_v_has_attr_p(hat, "loop-header"))) {
                (
                    (!(al_truthy(&(xa_air_v_has_attr_p(hat, "lv-bce-fh"))))) &&
                    (
                        (!(al_truthy(&(xa_air_v_has_attr_p(hat, "handler"))))) &&
                        (
                            (!(al_truthy(&(xa_air_v_has_attr_p(hat, "cold"))))) &&
                            (
                                (!it.contains_key(hnm)) &&
                                (
                                    (ni >= 1) &&
                                    (
                                        (ni <= 5) &&
                                        (
                                            pairp(hps) &&
                                            (
                                                (!htm.is_none()) &&
                                                ((xa_air_term_op(htm).to_string() == "br") && xa_air_term_attrs(htm).is_none())
                                            )
                                        )
                                    )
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
        };
        if (!al_truthy(&(ok0))) {
            xa_air_r3ss_scan(tail(hdrs), fn_, blocks, nb, preds_m, hm, bi, idom, pc, rn, it, frefs, def_m, ucnt_m, sw_m, dm, vt)
        } else {
            let ci = al_vec_ref(his, al_wrap((ni - 1)));
            let cmp = xa_air_inst_op(ci).to_string();
            let cas = xa_air_inst_args(ci);
            let cds = xa_air_inst_dsts(ci);
            let tas = xa_air_term_args(htm);
            let p_idx0 = xa_air_r3ss_pidx(hps, 0, frefs, HashMap::new());
            let ok1 = if (!p_idx0.is_none()) {
                if pairp(cds) {
                    if tail(cds).is_none() {
                        if (ucnt_m.get(xa_air_v_dst_name(head(cds))) == 1) {
                            if ((cmp == "l.eq") ||
                                    (cmp == "l.ne") ||
                                    (cmp == "l.lt") ||
                                    (cmp == "l.le") ||
                                    (cmp == "l.gt") ||
                                    (cmp == "l.ge")) {
                                if (xa_list_len(cas) == 2) {
                                    if al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var")) {
                                        if p_idx0.contains_key(xa_air_v_op_arg1(nth(0, cas))) {
                                            if al_eq(xa_air_v_op_tag(nth(1, cas)), sym("imm-i")) {
                                                if al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, cas))))) {
                                                    if al_truthy(&(xa_air_r3ss_pfx_ok(his, 0, al_wrap((ni - 1)), frefs, xa_air_v_op_arg1(nth(0, cas))))) {
                                                        (
                                                            (xa_list_len(tas) == 3) &&
                                                            (
                                                                (nth(0, tas) == vec![sym("var"), xa_air_v_dst_name(head(cds))]) &&
                                                                (
                                                                    al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) &&
                                                                    (
                                                                        (nth(2, nth(1, tas))).is_none() &&
                                                                        (al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")) && (nth(2, nth(2, tas))).is_none())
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
            let btnm = (if al_truthy(&(ok1)) { (xa_air_v_op_arg1(nth(1, tas))).to_string() } else { "" });
            let bfnm = (if al_truthy(&(ok1)) { (xa_air_v_op_arg1(nth(2, tas))).to_string() } else { "" });
            let bt = (if al_truthy(&(ok1)) { bi.get(btnm) } else { None });
            let bf = (if al_truthy(&(ok1)) { bi.get(bfnm) } else { None });
            let ok2 = if al_truthy(&(ok1)) {
                (
                    (!bt.is_none()) &&
                    (
                        (!bf.is_none()) &&
                        (
                            (!(bt == h)) &&
                            (
                                (!(bf == h)) &&
                                (
                                    (!(bt == bf)) &&
                                    (
                                        (pc.get(bt) == 1) &&
                                        (
                                            (pc.get(bf) == 1) &&
                                            (
                                                (xa_air_blk_params(al_vec_ref(blocks, bt))).is_none() &&
                                                (
                                                    (xa_air_blk_params(al_vec_ref(blocks, bf))).is_none() &&
                                                    (
                                                        (!it.contains_key(btnm)) &&
                                                        (
                                                            (!it.contains_key(bfnm)) &&
                                                            (
                                                                (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, bt)), "handler"))))) &&
                                                                (
                                                                    (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, bf)), "handler"))))) &&
                                                                    (
                                                                        (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, bt)), "loop-header"))))) &&
                                                                        (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, bf)), "loop-header")))))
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
            } else {
                None
            };
            let dt = if al_truthy(&(ok2)) {
                head(xa_air_r3wg_dom_set(blocks, 0, nb, bt, idom, it, HashMap::new(), 0))
            } else {
                None
            };
            let df = if al_truthy(&(ok2)) {
                head(xa_air_r3wg_dom_set(blocks, 0, nb, bf, idom, it, HashMap::new(), 0))
            } else {
                None
            };
            let cu = if ((!dt.is_none()) && (!df.is_none())) {
                xa_air_r3ss_chk_uses(blocks, 0, nb, h, xa_air_r3ss_pfx_scan(his, 0, al_wrap((ni - 1)), p_idx0, sym("idx"), p_idx0), dt, df, HashMap::new(), HashMap::new())
            } else {
                None
            };
            if cu.is_none() {
                xa_air_r3ss_scan(tail(hdrs), fn_, blocks, nb, preds_m, hm, bi, idom, pc, rn, it, frefs, def_m, ucnt_m, sw_m, dm, vt)
            } else {
                let pd = xa_air_v_op_arg1(nth(0, cas));
                let dp = p_idx0.get(pd);
                let kv = xa_air_v_op_arg1(nth(1, cas));
                let peeled = if (cmp == "l.eq") {
                    xa_air_r3ss_peel_entry(fn_, blocks, nb, h, hnm, dp, kv, preds_m, hm, bi, idom, rn, it, vt)
                } else {
                    None
                };
                if (!peeled.is_none()) {
                    peeled
                } else {
                    let lt = xa_air_r3ss_pfx_scan(his, 0, al_wrap((ni - 1)), p_idx0, sym("live"), head(cu));
                    let lf = xa_air_r3ss_pfx_scan(his, 0, al_wrap((ni - 1)), p_idx0, sym("live"), tail(cu));
                    let tp = xa_air_r3ss_mk_arm_ps(hps, 0, lt, "_st", vt, None, HashMap::new());
                    let fp = xa_air_r3ss_mk_arm_ps(hps, 0, lf, "_sf", vt, None, HashMap::new());
                    let pt = xa_air_r3ss_clone_pfx(his, 0, al_wrap((ni - 1)), "_pst", vt, tail(tp), None);
                    let pf = xa_air_r3ss_clone_pfx(his, 0, al_wrap((ni - 1)), "_psf", vt, tail(fp), None);
                    let rw = xa_air_r3ss_rw_blks(blocks, 0, nb, vec![
                        h,
                        hnm,
                        bt,
                        btnm,
                        bf,
                        bfnm,
                        dp,
                        cmp,
                        pd,
                        kv,
                        dt,
                        df,
                        lt,
                        lf,
                        head(tp),
                        head(fp),
                        tail(pt),
                        tail(pf),
                        def_m,
                        sw_m,
                        dm,
                        idom,
                        nb,
                        head(pt),
                        head(pf)
                    ], None, None, None);
                    if ((!(al_truthy(&(nth(1, rw))))) && (!(al_truthy(&(nth(2, rw)))))) {
                        xa_air_r3ss_scan(tail(hdrs), fn_, blocks, nb, preds_m, hm, bi, idom, pc, rn, it, frefs, def_m, ucnt_m, sw_m, dm, vt)
                    } else {
                        let f1 = xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn_, xa_air_r3ss_fix_lh(nth(0, rw), bt, nth(1, rw), bf, nth(2, rw))));
                        if al_truthy(&(xa_air_opt_loop_fn_ok_p(f1))) {
                            f1
                        } else {
                            xa_air_r3ss_scan(tail(hdrs), fn_, blocks, nb, preds_m, hm, bi, idom, pc, rn, it, frefs, def_m, ucnt_m, sw_m, dm, vt)
                        }
                    }
                }
            }
        }
    }
}

/// Run `rem` rounds of state-machine loop-header splitting + invariant param elimination.
// local
fn xa_air_r3ss_rounds(fn_: Val, rem: i64) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    if ((rem <= 0) || (nb < 4) || al_truthy(&(xa_air_opt_has_handler_p(blocks, 0, nb)))) {
        fn_
    } else {
        let bi = xa_air_fn_blkidx(fn_);
        let vt = xa_air_fn_valtbl(fn_);
        let pri = xa_air_opt_blks_pri(blocks, bi);
        let preds_m = nth(0, pri);
        let rpo = nth(1, pri);
        let idom = nth(2, pri);
        if ((!(xa_list_len(rpo) == nb)) || al_truthy(&(xa_air_opt_rpo_has_hcase_p(rpo, blocks)))) {
            fn_
        } else {
            let hm = xa_air_opt_licm_backedges(rpo, blocks, bi, idom, HashMap::new());
            let hdrs = xa_air_opt_licm_headers(rpo, hm, None);
            let pc = xa_air_opt_l_dp_pred_counts(blocks, 0, nb, bi, HashMap::new());
            let rn = xa_air_opt_build_rpo_num(rpo, 0, HashMap::new());
            let it = xa_air_dbp_inst_tgts_blks(blocks, 0, nb, HashMap::new());
            let frefs = xa_air_uiv_fact_refs(
                fn_,
                blocks,
                0,
                nb,
                xa_air_dbp_mark_pfacts(xa_air_fn_params(fn_), HashMap::new())
            );
            let def_m = nth(
                0,
                xa_air_r1_scan_blks(blocks, 0, nb, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new())
            );
            let ucnt_m = head(xa_air_r1_ucnt_blks(blocks, 0, nb, HashMap::new(), HashMap::new()));
            let len_m = xa_air_bp_objlen_def_blk(blocks, 0, nb, vt, HashMap::new());
            let dm = xa_air_r3us_domw(blocks, 0, nb, bi, pc, def_m, len_m, HashMap::new());
            let sw2 = xa_air_r3us_sw_pass(blocks, 0, nb, xa_air_r3us_sw_pass(blocks, 0, nb, HashMap::new(), dm, idom, def_m, len_m, vt), dm, idom, def_m, len_m, vt);
            let hit = xa_air_r3ss_scan(hdrs, fn_, blocks, nb, preds_m, hm, bi, idom, pc, rn, it, frefs, def_m, ucnt_m, sw2, dm, vt);
            if hit.is_none() {
                fn_
            } else {
                xa_air_r3ss_rounds(xa_air_r3ss_elim_inv(hit, 4), al_wrap((rem - 1)))
            }
        }
    }
}

/// Public Pass 2 entry: state-machine loop-header dispatch splitting.
pub fn xa_air_opt_r3_state_split_fn(fn_: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) {
        fn_
    } else {
        xa_air_r3ss_rounds(xa_air_r3ss_elim_inv(fn_, 4), 4)
    }
}

/// True when every block in `bids` has zero calls, allocs, resizes, or `< 11`-offset stores.
// local
fn xa_air_r3mb_pure_body_p(bids: Val, blocks: Vec<Val>) -> Val {
    if bids.is_none() {
        true
    } else if al_truthy(&(xa_air_r3mb_pure_iv_p(xa_air_blk_insts(al_vec_ref(blocks, head(bids))), 0, (xa_air_blk_insts(al_vec_ref(blocks, head(bids)))).len()))) {
        xa_air_r3mb_pure_body_p(tail(bids), blocks)
    } else {
        None
    }
}

/// True when `iv[i..n)` contains no call, alloc, safepoint, barrier, volatile/atomic op, or `< 11`-offset store.
// local
fn xa_air_r3mb_pure_iv_p(iv: Vec<Val>, i: i64, n: i64) -> Val {
    if (i >= n) {
        true
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let info = xa_air_op_info(op);
        let rem = if (pairp(as_) && al_eq(xa_air_v_op_tag(head(as_)), sym("imm-type"))) {
            tail(as_)
        } else {
            as_
        };
        let bad = if info.is_none() {
            true
        } else {
            al_or(
                xa_air_v_any_call_op_p(op),
                || (
                    (!((nth(5, info) & 481) == 0)) ||
                    (
                        (!((nth(4, info) & 156) == 0)) ||
                        (
                            (op == "l.memcpy") ||
                            (
                                (op == "l.memset") ||
                                (
                                    (op == "l.tc.store") ||
                                    (
                                        (op == "l.store.wb") ||
                                        (
                                            (
                                                ((op == "l.store") || (op == "v.store")) &&
                                                (
                                                    (xa_list_len(rem) < 2) ||
                                                    (
                                                        (!(al_eq(xa_air_v_op_tag(nth(1, rem)), sym("imm-i")))) ||
                                                        (
                                                            (!(al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, rem))))))) ||
                                                            (xa_air_v_op_arg1(nth(1, rem)) < 11)
                                                        )
                                                    )
                                                )
                                            ) ||
                                            (
                                                (op == "l.storex") &&
                                                (
                                                    (xa_list_len(rem) < 5) ||
                                                    (
                                                        (!(al_eq(xa_air_v_op_tag(nth(3, rem)), sym("imm-i")))) ||
                                                        (
                                                            (!(al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(3, rem))))))) ||
                                                            (xa_air_v_op_arg1(nth(3, rem)) < 11)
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
        };
        if al_truthy(&(bad)) {
            None
        } else {
            xa_air_r3mb_pure_iv_p(iv, al_wrap((i + 1)), n)
        }
    }
}

/// Mode 3A: collect dominating `L >= kmin` facts for `len-m` vars.
// local
fn xa_air_r3mb_da_scan(blocks: Vec<Val>, b: i64, nb: i64, h: i64, bi: Val, idom: Val, pc: Val, def_m: Val, len_m: Val, km: Val) -> Val {
    if (b >= nb) {
        km
    } else {
        let tm = xa_air_blk_term(al_vec_ref(blocks, b));
        let tas = (if tm.is_none() { None } else { xa_air_term_args(tm) });
        let okb = (
            (!tm.is_none()) &&
            (
                (xa_air_term_op(tm).to_string() == "br") &&
                (
                    (xa_list_len(tas) >= 3) &&
                    (
                        al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) &&
                        (
                            al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) &&
                            al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref"))
                        )
                    )
                )
            )
        );
        let ci = (if al_truthy(&(okb)) { def_m.get(xa_air_v_op_arg1(nth(0, tas))) } else { None });
        let cop = (if ci.is_none() { "" } else { xa_air_inst_op(ci).to_string() });
        let cas = (if ci.is_none() { None } else { xa_air_inst_args(ci) });
        let tid = (if al_truthy(&(okb)) { bi.get((xa_air_v_op_arg1(nth(1, tas))).to_string()) } else { None });
        let fid = (if al_truthy(&(okb)) { bi.get((xa_air_v_op_arg1(nth(2, tas))).to_string()) } else { None });
        let k1 = if ((!tid.is_none()) && (pc.get(tid) == 1) && al_truthy(&(xa_air_r1_dom_p(tid, h, idom, nb)))) {
            xa_air_r3mb_da_add(cop, cas, true, len_m, km)
        } else {
            km
        };
        let k2 = if ((!fid.is_none()) && (pc.get(fid) == 1) && al_truthy(&(xa_air_r1_dom_p(fid, h, idom, nb)))) {
            xa_air_r3mb_da_add(cop, cas, None, len_m, k1)
        } else {
            k1
        };
        xa_air_r3mb_da_scan(blocks, al_wrap((b + 1)), nb, h, bi, idom, pc, def_m, len_m, k2)
    }
}

/// Record a dominating `L >= lo` bound from one comparison edge.
// local
fn xa_air_r3mb_da_add(cop: Val, cas: Val, on_t: Val, len_m: Val, km: Val) -> Val {
    if (!((xa_list_len(cas) == 2) &&
        al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var")) &&
        len_m.contains_key(xa_air_v_op_arg1(nth(0, cas))) &&
        al_eq(xa_air_v_op_tag(nth(1, cas)), sym("imm-i")) &&
        al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, cas))))))) {
        km
    } else {
        let lv = xa_air_v_op_arg1(nth(0, cas));
        let k = xa_air_v_op_arg1(nth(1, cas));
        let old = km.get(lv);
        let lo = (if (al_truthy(&(on_t)) && ((cop == "l.gt") || (cop == "l.ugt")) && (k >= 0)) { al_wrap((k + 1)) } else { (if (al_truthy(&(on_t)) && ((cop == "l.ge") || (cop == "l.uge")) && (k >= 1)) { k } else { (if ((!al_truthy(&(on_t))) && ((cop == "l.lt") || (cop == "l.ult")) && (k >= 1)) { k } else { (if ((!al_truthy(&(on_t))) && ((cop == "l.le") || (cop == "l.ule")) && (k >= 0)) { al_wrap((k + 1)) } else { 0 }) }) }) });
        if ((lo > 0) && (old.is_none() || (lo > old))) {
            map_put(km, lv, lo)
        } else {
            km
        }
    }
}

/// Fold proven constant/masked `l.ult` checks across pure loop blocks (Mode 3A).
// local
fn xa_air_r3mb_da_blks(bids: Val, blocks: Vec<Val>, km: Val, def_m: Val, edits: Val, chg: Val) -> Val {
    if bids.is_none() {
        cons(edits, chg)
    } else {
        let b = head(bids);
        let blk = (if edits.contains_key(b) { edits.get(b) } else { al_vec_ref(blocks, b) });
        let r = xa_air_r3mb_da_fold_is(xa_air_blk_insts(blk), 0, xa_air_blk_insts(blk).len(), km, def_m, None, None);
        xa_air_r3mb_da_blks(tail(bids), blocks, km, def_m, if al_truthy(&(tail(r))) {
            map_put(edits, b, xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                head(r),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            ))
        } else {
            edits
        }, (if al_truthy(&(chg)) { chg } else { tail(r) }))
    }
}

/// Fold `(l.ult C L)`, `(l.ult (l.and _ M) L)`, `(l.ult (l.sar (l.and _ M8) 3) L)`, and `(l.ult (l.add (l.and _ M) O) L)`.
// local
fn xa_air_r3mb_da_fold_is(iv: Vec<Val>, i: i64, n: i64, km: Val, def_m: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        cons(xa_air_list_to_vec(reverse(acc)), chg)
    } else {
        let ins = al_vec_ref(iv, i);
        let as_ = xa_air_inst_args(ins);
        let ds = xa_air_inst_dsts(ins);
        let lo = if ((xa_air_inst_op(ins).to_string() == "l.ult") &&
                pairp(ds) &&
                tail(ds).is_none() &&
                (xa_list_len(as_) == 2) &&
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))) {
            km.get(xa_air_v_op_arg1(nth(1, as_)))
        } else {
            None
        };
        let hit = if lo.is_none() {
            None
        } else {
            {
                let a0 = nth(0, as_);
                if (al_eq(xa_air_v_op_tag(a0), sym("imm-i")) &&
                    al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a0))))) {
                    ((xa_air_v_op_arg1(a0) >= 0) && (xa_air_v_op_arg1(a0) < lo))
                } else if al_eq(xa_air_v_op_tag(a0), sym("var")) {
                    let di = def_m.get(xa_air_v_op_arg1(a0));
                    let dop = (if di.is_none() { "" } else { xa_air_inst_op(di).to_string() });
                    let das = (if di.is_none() { None } else { xa_air_inst_args(di) });
                    if ((dop == "l.and") &&
                        (xa_list_len(das) == 2) &&
                        al_eq(xa_air_v_op_tag(nth(1, das)), sym("imm-i")) &&
                        al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, das)))))) {
                        ((xa_air_v_op_arg1(nth(1, das)) >= 0) && (xa_air_v_op_arg1(nth(1, das)) < lo))
                    } else if ((dop == "l.sar") &&
                        (xa_list_len(das) == 2) &&
                        al_eq(xa_air_v_op_tag(nth(0, das)), sym("var")) &&
                        (nth(1, das) == vec![sym("imm-i"), 3])) {
                        let ai = def_m.get(xa_air_v_op_arg1(nth(0, das)));
                        let aas = if ((!ai.is_none()) && (xa_air_inst_op(ai).to_string() == "l.and")) {
                            xa_air_inst_args(ai)
                        } else {
                            None
                        };
                        if (xa_list_len(aas) == 2) {
                            if al_eq(xa_air_v_op_tag(nth(1, aas)), sym("imm-i")) {
                                if al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, aas))))) {
                                    ((xa_air_v_op_arg1(nth(1, aas)) >= 0) && ((xa_air_v_op_arg1(nth(1, aas)) >> 3) < lo))
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else if ((dop == "l.add") &&
                        (xa_list_len(das) == 2) &&
                        al_eq(xa_air_v_op_tag(nth(0, das)), sym("var")) &&
                        al_eq(xa_air_v_op_tag(nth(1, das)), sym("imm-i")) &&
                        al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, das))))) &&
                        (xa_air_v_op_arg1(nth(1, das)) >= 0) &&
                        (xa_air_v_op_arg1(nth(1, das)) <= 1024)) {
                        let ai = def_m.get(xa_air_v_op_arg1(nth(0, das)));
                        let aas = if ((!ai.is_none()) && (xa_air_inst_op(ai).to_string() == "l.and")) {
                            xa_air_inst_args(ai)
                        } else {
                            None
                        };
                        if (xa_list_len(aas) == 2) {
                            if al_eq(xa_air_v_op_tag(nth(1, aas)), sym("imm-i")) {
                                if al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, aas))))) {
                                    {
                                        let m = xa_air_v_op_arg1(nth(1, aas));
                                        let o = xa_air_v_op_arg1(nth(1, das));
                                        ((m >= 0) && ((m < lo) && (o < al_wrap((lo - m)))))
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
        };
        xa_air_r3mb_da_fold_is(iv, al_wrap((i + 1)), n, km, def_m, cons(
            if al_truthy(&(hit)) {
                xa_air_mk_inst(
                    ds,
                    "l.eq",
                    vec![vec![sym("imm-i"), 0], vec![sym("imm-i"), 0]],
                    xa_air_inst_facts(ins),
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins)
                )
            } else {
                ins
            },
            acc
        ), (if al_truthy(&(chg)) { chg } else { hit }))
    }
}

/// Mode 3A driver: zero-cloning dominating-fact arena BCE across pure loops.
// local
fn xa_air_r3mb_dom_arena(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    let bi = xa_air_fn_blkidx(fn_);
    let vt = xa_air_fn_valtbl(fn_);
    if ((nb < 3) || al_truthy(&(xa_air_opt_has_handler_p(blocks, 0, nb)))) {
        fn_
    } else {
        let pri = xa_air_opt_blks_pri(blocks, bi);
        let preds_m = nth(0, pri);
        let rpo = nth(1, pri);
        let idom = nth(2, pri);
        if ((!(xa_list_len(rpo) == nb)) || al_truthy(&(xa_air_opt_rpo_has_hcase_p(rpo, blocks)))) {
            fn_
        } else {
            let hm = xa_air_opt_licm_backedges(rpo, blocks, bi, idom, HashMap::new());
            let hdrs = xa_air_opt_licm_headers(rpo, hm, None);
            let pc = xa_air_opt_l_dp_pred_counts(blocks, 0, nb, bi, HashMap::new());
            let rn = xa_air_opt_build_rpo_num(rpo, 0, HashMap::new());
            let def_m = nth(
                0,
                xa_air_r1_scan_blks(blocks, 0, nb, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new())
            );
            let len_m = xa_air_bp_objlen_def_blk(blocks, 0, nb, vt, HashMap::new());
            let r = xa_air_r3mb_da_hdrs(hdrs, blocks, nb, preds_m, hm, bi, idom, pc, rn, def_m, len_m, HashMap::new(), None);
            if (!al_truthy(&(tail(r)))) {
                fn_
            } else {
                let f1 = xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn_, xa_air_r2_apply_edits(blocks, 0, nb, head(r), None)));
                if al_truthy(&(xa_air_opt_loop_fn_ok_p(f1))) {
                    f1
                } else {
                    fn_
                }
            }
        }
    }
}

/// Walk loop headers for Mode 3A dominating-arena BCE.
// local
fn xa_air_r3mb_da_hdrs(hdrs: Val, blocks: Vec<Val>, nb: i64, preds_m: Val, hm: Val, bi: Val, idom: Val, pc: Val, rn: Val, def_m: Val, len_m: Val, edits: Val, chg: Val) -> Val {
    if hdrs.is_none() {
        cons(edits, chg)
    } else {
        let h = head(hdrs);
        let km = xa_air_r3mb_da_scan(blocks, 0, nb, h, bi, idom, pc, def_m, len_m, HashMap::new());
        let bks = if (km.len() == 0) {
            None
        } else {
            map_keys(xa_air_opt_licm_body_wl(hm.get(h), map_put(HashMap::new(), h, true), preds_m, rn))
        };
        if (bks.is_none() || (!(al_truthy(&(xa_air_r3mb_pure_body_p(bks, blocks)))))) {
            xa_air_r3mb_da_hdrs(tail(hdrs), blocks, nb, preds_m, hm, bi, idom, pc, rn, def_m, len_m, edits, chg)
        } else {
            let r = xa_air_r3mb_da_blks(bks, blocks, km, def_m, edits, chg);
            xa_air_r3mb_da_hdrs(tail(hdrs), blocks, nb, preds_m, hm, bi, idom, pc, rn, def_m, len_m, head(r), tail(r))
        }
    }
}

/// Constant step `k` (`-2..2`) if `op` is `p`, `p +/- k`, or `(l.sar (l.add/sub (l.shl p 3) 8*k) 3)`, else `99`.
// local
fn xa_air_r3mb_step(op: Val, p: Val, def_m: Val) -> i64 {
    if (!(al_eq(xa_air_v_op_tag(op), sym("var")))) {
        99
    } else if (xa_air_v_op_arg1(op) == p) {
        0
    } else {
        let ins = def_m.get(xa_air_v_op_arg1(op));
        let iop = (if ins.is_none() { "" } else { xa_air_inst_op(ins).to_string() });
        let as_ = (if ins.is_none() { None } else { xa_air_inst_args(ins) });
        if (((iop == "l.add") || (iop == "l.sub")) &&
            (xa_list_len(as_) == 2) &&
            (nth(0, as_) == vec![sym("var"), p]) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_))))) &&
            (xa_air_v_op_arg1(nth(1, as_)) >= -2) &&
            (xa_air_v_op_arg1(nth(1, as_)) <= 2)) {
            if (iop == "l.sub") {
                al_wrap((0 - xa_air_v_op_arg1(nth(1, as_))))
            } else {
                xa_air_v_op_arg1(nth(1, as_))
            }
        } else if ((iop == "l.sar") &&
            (xa_list_len(as_) == 2) &&
            (nth(1, as_) == vec![sym("imm-i"), 3]) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var"))) {
            let ai = def_m.get(xa_air_v_op_arg1(nth(0, as_)));
            let aop = (if ai.is_none() { "" } else { xa_air_inst_op(ai).to_string() });
            let aas = (if ai.is_none() { None } else { xa_air_inst_args(ai) });
            if (((aop == "l.add") || (aop == "l.sub")) &&
                (xa_list_len(aas) == 2) &&
                al_eq(xa_air_v_op_tag(nth(0, aas)), sym("var")) &&
                al_eq(xa_air_v_op_tag(nth(1, aas)), sym("imm-i")) &&
                al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, aas))))) &&
                ((xa_air_v_op_arg1(nth(1, aas)) & 7) == 0) &&
                (xa_air_v_op_arg1(nth(1, aas)) >= -16) &&
                (xa_air_v_op_arg1(nth(1, aas)) <= 16) &&
                al_truthy(&({
                    let si = def_m.get(xa_air_v_op_arg1(nth(0, aas)));
                    (
                        (!si.is_none()) &&
                        (
                            (xa_air_inst_op(si).to_string() == "l.shl") &&
                            (xa_air_inst_args(si) == vec![vec![sym("var"), p], vec![sym("imm-i"), 3]])
                        )
                    )
                }))) {
                let k = (xa_air_v_op_arg1(nth(1, aas)) >> 3);
                if (aop == "l.sub") {
                    al_wrap((0 - k))
                } else {
                    k
                }
            } else {
                99
            }
        } else {
            99
        }
    }
}

/// Match header `h` guard on `i64` param `idx` (`'up` or `'down`), accepting `nz-d` (`idx == 0`) strictly on `'up` for `idx`.
// local
fn xa_air_r3mb_hdr_guard(h: i64, blocks: Vec<Val>, bi: Val, body: Val, def_m: Val) -> Val {
    let hb = al_vec_ref(blocks, h);
    let his = xa_air_blk_insts(hb);
    let tm = xa_air_blk_term(hb);
    let hps = xa_air_blk_params(hb);
    if (tm.is_none() ||
        (!(xa_air_term_op(tm).to_string() == "br")) ||
        hps.is_none() ||
        (his.len() == 0)) {
        None
    } else {
        let tas = xa_air_term_args(tm);
        let c0 = if ((xa_list_len(tas) >= 3) && al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var"))) {
            xa_air_v_op_arg1(nth(0, tas))
        } else {
            ""
        };
        let ci = def_m.get(c0);
        let cop = (if ci.is_none() { "" } else { xa_air_inst_op(ci).to_string() });
        let cas = (if ci.is_none() { None } else { xa_air_inst_args(ci) });
        let f0 = if ((xa_list_len(tas) >= 3) && al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref"))) {
            bi.get((xa_air_v_op_arg1(nth(2, tas))).to_string())
        } else {
            None
        };
        if ((cop == "l.eq") &&
            (xa_list_len(cas) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var")) &&
            (nth(1, cas) == vec![sym("imm-i"), 0]) &&
            (!f0.is_none()) &&
            (!(f0 == h)) &&
            (xa_air_blk_params(al_vec_ref(blocks, f0))).is_none()) {
            let g = xa_air_r3mb_cmp_blk(f0, hps, blocks, bi, body, def_m);
            if (g.is_none() ||
                (!(al_eq(head(g), sym("up")))) ||
                (!(nth(0, cas) == vec![sym("var"), nth(1, g)]))) {
                None
            } else {
                xa_append_fast(g, vec![c0])
            }
        } else {
            let g = xa_air_r3mb_cmp_blk(h, hps, blocks, bi, body, def_m);
            if g.is_none() {
                None
            } else {
                xa_append_fast(g, vec![None])
            }
        }
    }
}

/// Index of `i64` param `pn` in `ps`, or `-1`.
// local
fn xa_air_r3mb_ppos(ps: Val, pn: Val, j: i64) -> i64 {
    if ps.is_none() {
        -1
    } else if ((xa_air_v_param_name(head(ps)) == pn) && (xa_air_v_param_type(head(ps)).to_string() == "i64")) {
        j
    } else {
        xa_air_r3mb_ppos(tail(ps), pn, al_wrap((j + 1)))
    }
}

/// Match `'up` (`idx [+1] < lim`) or `'down` (`idx >= lo`) loop exit compare in block `b` using `body` membership.
// local
fn xa_air_r3mb_cmp_blk(b: i64, hps: Val, blocks: Vec<Val>, bi: Val, body: Val, def_m: Val) -> Val {
    let tm = xa_air_blk_term(al_vec_ref(blocks, b));
    let tas = (if tm.is_none() { None } else { xa_air_term_args(tm) });
    if (tm.is_none() ||
        (!(xa_air_term_op(tm).to_string() == "br")) ||
        (xa_list_len(tas) < 3) ||
        (!(al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")))) ||
        (!(al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")))) ||
        (!(al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref"))))) {
        None
    } else {
        let ci = def_m.get(xa_air_v_op_arg1(nth(0, tas)));
        let cop = (if ci.is_none() { "" } else { xa_air_inst_op(ci).to_string() });
        let cas = (if ci.is_none() { None } else { xa_air_inst_args(ci) });
        let tid = bi.get((xa_air_v_op_arg1(nth(1, tas))).to_string());
        let fid = bi.get((xa_air_v_op_arg1(nth(2, tas))).to_string());
        if (tid.is_none() || fid.is_none() || (!(xa_list_len(cas) == 2))) {
            None
        } else {
            let a0 = nth(0, cas);
            let a1 = nth(1, cas);
            let t_in = body.contains_key(tid);
            let f_in = body.contains_key(fid);
            let iv0 = (if (!(al_eq(xa_air_v_op_tag(a0), sym("var")))) { None } else { (if (xa_air_r3mb_ppos(hps, xa_air_v_op_arg1(a0), 0) >= 0) { cons(xa_air_v_op_arg1(a0), 0) } else { {
                let ai = def_m.get(xa_air_v_op_arg1(a0));
                let aas = if ((!ai.is_none()) && (xa_air_inst_op(ai).to_string() == "l.add")) {
                    xa_air_inst_args(ai)
                } else {
                    None
                };
                if ((xa_list_len(aas) == 2) &&
                    al_eq(xa_air_v_op_tag(nth(0, aas)), sym("var")) &&
                    (nth(1, aas) == vec![sym("imm-i"), 1]) &&
                    (xa_air_r3mb_ppos(hps, xa_air_v_op_arg1(nth(0, aas)), 0) >= 0)) {
                    cons(xa_air_v_op_arg1(nth(0, aas)), 1)
                } else {
                    None
                }
            } }) });
            if iv0.is_none() {
                None
            } else {
                let idx = head(iv0);
                let off = tail(iv0);
                let ip = xa_air_r3mb_ppos(hps, idx, 0);
                let lp = if al_eq(xa_air_v_op_tag(a1), sym("var")) {
                    xa_air_r3mb_ppos(hps, xa_air_v_op_arg1(a1), 0)
                } else {
                    -1
                };
                let lo_ok = if al_eq(xa_air_v_op_tag(a1), sym("var")) {
                    true
                } else {
                    if al_eq(xa_air_v_op_tag(a1), sym("imm-i")) {
                        if al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a1)))) {
                            (xa_air_v_op_arg1(a1) >= 0)
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                };
                if ((cop == "l.ge") &&
                    (off == 0) &&
                    al_truthy(&(f_in)) &&
                    ((lp >= 0) || al_eq(xa_air_v_op_tag(a1), sym("var")))) {
                    vec![sym("up"), idx, ip, a1, lp, 0, fid]
                } else if ((cop == "l.lt") && al_truthy(&(t_in)) && ((lp >= 0) || al_eq(xa_air_v_op_tag(a1), sym("var")))) {
                    vec![sym("up"), idx, ip, a1, lp, off, tid]
                } else if ((cop == "l.lt") && (off == 0) && al_truthy(&(f_in)) && al_truthy(&(lo_ok))) {
                    vec![sym("down"), idx, ip, a1, lp, 0, fid]
                } else if ((cop == "l.ge") && (off == 0) && al_truthy(&(t_in)) && al_truthy(&(lo_ok))) {
                    vec![sym("down"), idx, ip, a1, lp, 0, tid]
                } else {
                    None
                }
            }
        }
    }
}

/// Verify every back-edge advances `idx` (and optional `lim`) monotonically inside `tbid` (never both `ks > 0` and `ls < 0`).
// local
fn xa_air_r3mb_all_backs(backs: Val, h: i64, hnm: Val, dir: Val, idx: Val, ip: i64, lim: Val, lp: i64, tbid: i64, blocks: Vec<Val>, idom: Val, nb: i64, def_m: Val, s: i64, ld: i64) -> Val {
    if backs.is_none() {
        if (s == 0) {
            None
        } else {
            cons(s, ld)
        }
    } else {
        let pb = head(backs);
        let ea = xa_air_opt_loop_edge_args(al_vec_ref(blocks, pb), hnm);
        if (!pairp(ea)) {
            None
        } else {
            let ks = xa_air_r3mb_step(nth(ip, ea), idx, def_m);
            let ls = (if (lp >= 0) { xa_air_r3mb_step(nth(lp, ea), xa_air_v_op_arg1(lim), def_m) } else { 0 });
            let in_t = xa_air_r1_dom_p(tbid, pb, idom, nb);
            let ok = (if al_eq(dir, sym("up")) { if al_truthy(&(if (ks == 0) {
                    true
                } else {
                    (if al_truthy(&(in_t)) { ((ks == 1) || (ks == 2)) } else { None })
                })) {
                if al_truthy(&((if (ls == 0) { true } else { (if al_truthy(&(in_t)) { (ls == -2) } else { None }) }))) {
                    ((!((ks > 0) && (ls < 0))) && ((ks == 0) || ((s == 0) || (ks == s))))
                } else {
                    None
                }
            } else {
                None
            } } else { (if al_eq(dir, sym("down")) { if al_truthy(&((if (ks == 0) { true } else { (if al_truthy(&(in_t)) { (ks == -1) } else { None }) }))) {
                (ls == 0)
            } else {
                None
            } } else { None }) });
            if (!al_truthy(&(ok))) {
                None
            } else {
                xa_air_r3mb_all_backs(tail(backs), h, hnm, dir, idx, ip, lim, lp, tbid, blocks, idom, nb, def_m, (if (ks == 0) { s } else { ks }), (if (ls == 0) { ld } else { ls }))
            }
        }
    }
}

/// True when `a0` of `(l.ult a0 L)` inside `tbid` is guaranteed `<u L` by Mode-3B spec `sp` (`lim - 2` requires `s == 2` or `off == 1`).
// local
fn xa_air_r3mb_ult_hit_p(a0: Val, b: i64, sp: Val, idom: Val, nb: i64, def_m: Val) -> Val {
    if (!(al_truthy(&(xa_air_r1_dom_p(sp[6], b, idom, nb))))) {
        None
    } else {
        let dir = sp[0];
        let idx = sp[1];
        let lim = sp[2];
        let s = sp[3];
        let ld = sp[4];
        let base = sp[7];
        if al_eq(dir, sym("up")) {
            let ki = xa_air_r3mb_step(a0, idx, def_m);
            let kl = if al_eq(xa_air_v_op_tag(lim), sym("var")) {
                xa_air_r3mb_step(a0, xa_air_v_op_arg1(lim), def_m)
            } else {
                99
            };
            (
                (ki == 0) ||
                (
                    ((s == 2) && (ki == 1)) ||
                    ((ld == -2) && ((kl == -1) || ((kl == -2) && ((s == 2) || (sp[5] == 1)))))
                )
            )
        } else if al_eq(dir, sym("down")) {
            if base.is_none() {
                (xa_air_r3mb_step(a0, idx, def_m) == 0)
            } else {
                if al_eq(xa_air_v_op_tag(a0), sym("var")) {
                    {
                        let di = def_m.get(xa_air_v_op_arg1(a0));
                        let as_ = if ((!di.is_none()) && (xa_air_inst_op(di).to_string() == "l.add")) {
                            xa_air_inst_args(di)
                        } else {
                            None
                        };
                        (
                            (xa_list_len(as_) == 2) &&
                            (
                                ((nth(0, as_) == vec![sym("var"), base]) && (nth(1, as_) == vec![sym("var"), idx])) ||
                                ((nth(1, as_) == vec![sym("var"), base]) && (nth(0, as_) == vec![sym("var"), idx]))
                            )
                        )
                    }
                } else {
                    None
                }
            }
        } else {
            None
        }
    }
}

/// Count foldable `l.ult` sites in `bids` (or locate optional `'down` invariant `base` when `sp` is nil).
// local
fn xa_air_r3mb_scan_hits(bids: Val, blocks: Vec<Val>, sp: Val, idx: Val, lv: Val, idom: Val, nb: i64, def_m: Val, acc: Val) -> Val {
    if bids.is_none() {
        acc
    } else {
        let b = head(bids);
        let iv = xa_air_blk_insts(al_vec_ref(blocks, b));
        let r = xa_air_r3mb_scan_is(iv, 0, iv.len(), b, sp, idx, lv, idom, nb, def_m, acc);
        if (sp.is_none() && (!r.is_none())) {
            r
        } else {
            xa_air_r3mb_scan_hits(tail(bids), blocks, sp, idx, lv, idom, nb, def_m, r)
        }
    }
}

/// Instruction scan helper for `xa-air-r3mb-scan-hits`.
// local
fn xa_air_r3mb_scan_is(iv: Vec<Val>, i: i64, n: i64, b: i64, sp: Val, idx: Val, lv: Val, idom: Val, nb: i64, def_m: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        let ins = al_vec_ref(iv, i);
        let as_ = xa_air_inst_args(ins);
        let ok = (
            (xa_air_inst_op(ins).to_string() == "l.ult") &&
            (
                (xa_list_len(as_) == 2) &&
                (nth(1, as_) == vec![sym("var"), (if sp.is_none() { lv } else { sp[8] })])
            )
        );
        if (!sp.is_none()) {
            xa_air_r3mb_scan_is(iv, al_wrap((i + 1)), n, b, sp, idx, lv, idom, nb, def_m, if (al_truthy(&(ok)) && al_truthy(&(xa_air_r3mb_ult_hit_p(nth(0, as_), b, sp, idom, nb, def_m)))) {
                al_wrap((acc + 1))
            } else {
                acc
            })
        } else {
            let di = if (al_truthy(&(ok)) && al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var"))) {
                def_m.get(xa_air_v_op_arg1(nth(0, as_)))
            } else {
                None
            };
            let das = if ((!di.is_none()) && (xa_air_inst_op(di).to_string() == "l.add")) {
                xa_air_inst_args(di)
            } else {
                None
            };
            let b0 = (if ((xa_list_len(das) == 2) &&
                (nth(1, das) == vec![sym("var"), idx]) &&
                al_eq(xa_air_v_op_tag(nth(0, das)), sym("var"))) { xa_air_v_op_arg1(nth(0, das)) } else { (if ((xa_list_len(das) == 2) &&
                (nth(0, das) == vec![sym("var"), idx]) &&
                al_eq(xa_air_v_op_tag(nth(1, das)), sym("var"))) { xa_air_v_op_arg1(nth(1, das)) } else { None }) });
            if (!b0.is_none()) {
                b0
            } else {
                xa_air_r3mb_scan_is(iv, al_wrap((i + 1)), n, b, sp, idx, lv, idom, nb, def_m, acc)
            }
        }
    }
}

/// Pick first dominating `len-m` var `L` with `>= 1` foldable `l.ult` site in `bks`.
// local
fn xa_air_r3mb_pick_len(lks: Val, bks: Val, h: i64, blocks: Vec<Val>, dir: Val, idx: Val, lim: Val, s: i64, ld: i64, off: i64, tbid: i64, nz_d: Val, idom: Val, nb: i64, def_m: Val, len_m: Val, vt: Val) -> Val {
    if lks.is_none() {
        None
    } else {
        let lv = head(lks);
        let lb = len_m.get(lv);
        if (lb.is_none() || (lb == h) || (!(al_truthy(&(xa_air_r1_dom_p(lb, h, idom, nb)))))) {
            xa_air_r3mb_pick_len(tail(lks), bks, h, blocks, dir, idx, lim, s, ld, off, tbid, nz_d, idom, nb, def_m, len_m, vt)
        } else {
            let sp0 = vec![dir, idx, lim, s, ld, off, tbid, None, lv, nz_d];
            if (xa_air_r3mb_scan_hits(bks, blocks, sp0, idx, lv, idom, nb, def_m, 0) > 0) {
                sp0
            } else {
                let bs = if al_eq(dir, sym("down")) {
                    xa_air_r3mb_scan_hits(bks, blocks, None, idx, lv, idom, nb, def_m, None)
                } else {
                    None
                };
                let bdb = (if bs.is_none() { None } else { nth(3, xa_air_v_val_entry(bs, vt)) });
                let sp1 = if ((!bs.is_none()) &&
                        (!bdb.is_none()) &&
                        ((bdb < 0) || ((!(bdb == h)) && al_truthy(&(xa_air_r1_dom_p(bdb, h, idom, nb)))))) {
                    vec![dir, idx, lim, s, ld, off, tbid, bs, lv, nz_d]
                } else {
                    None
                };
                if ((!sp1.is_none()) && (xa_air_r3mb_scan_hits(bks, blocks, sp1, idx, lv, idom, nb, def_m, 0) > 0)) {
                    sp1
                } else {
                    xa_air_r3mb_pick_len(tail(lks), bks, h, blocks, dir, idx, lim, s, ld, off, tbid, nz_d, idom, nb, def_m, len_m, vt)
                }
            }
        }
    }
}

/// Fold proven `l.ult`, `nz-d`, and nowrap `shl3`-step `l.sar 3` on `idx` (and `'up` `lim`) inside cloned fast `body` blocks.
// local
fn xa_air_r3mb_fold_is(iv: Vec<Val>, i: i64, n: i64, b: i64, sp: Val, idom: Val, nb: i64, def_m: Val, acc: Val) -> Val {
    if (i >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let ds = xa_air_inst_dsts(ins);
        let one = (pairp(ds) && tail(ds).is_none());
        let dn = (if al_truthy(&(one)) { xa_air_v_dst_name(head(ds)) } else { "" });
        let nz_d = sp[9];
        let idx = sp[1];
        let is_s3 = if al_truthy(&(one)) {
            (
                (op == "l.sar") &&
                (
                    (xa_list_len(as_) == 2) &&
                    ((nth(1, as_) == vec![sym("imm-i"), 3]) && al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")))
                )
            )
        } else {
            None
        };
        let ki = (if al_truthy(&(is_s3)) { xa_air_r3mb_step(vec![sym("var"), dn], idx, def_m) } else { 99 });
        let kl = if (al_eq(sp[0], sym("up")) &&
                al_truthy(&(is_s3)) &&
                (ki == 99) &&
                al_eq(xa_air_v_op_tag(sp[2]), sym("var"))) {
            xa_air_r3mb_step(vec![sym("var"), dn], xa_air_v_op_arg1(sp[2]), def_m)
        } else {
            99
        };
        let ni = (if ((!nz_d.is_none()) && (dn == nz_d)) { xa_air_mk_inst(
            ds,
            "l.eq",
            vec![vec![sym("imm-i"), 0], vec![sym("imm-i"), 1]],
            xa_air_inst_facts(ins),
            xa_air_inst_src(ins),
            xa_air_inst_attrs(ins)
        ) } else { (if (al_truthy(&(one)) &&
            (op == "l.ult") &&
            (xa_list_len(as_) == 2) &&
            (nth(1, as_) == vec![sym("var"), sp[8]]) &&
            al_truthy(&(xa_air_r3mb_ult_hit_p(nth(0, as_), b, sp, idom, nb, def_m)))) { xa_air_mk_inst(
            ds,
            "l.eq",
            vec![vec![sym("imm-i"), 0], vec![sym("imm-i"), 0]],
            xa_air_inst_facts(ins),
            xa_air_inst_src(ins),
            xa_air_inst_attrs(ins)
        ) } else { (if ((ki >= -2) && (ki <= 2) && (!(ki == 0))) { xa_air_mk_inst(
            ds,
            "l.add",
            vec![vec![sym("var"), idx], vec![sym("imm-i"), ki]],
            None,
            xa_air_inst_src(ins),
            None
        ) } else { (if ((kl >= -2) && (kl <= 2) && (!(kl == 0))) { xa_air_mk_inst(ds, "l.add", vec![sp[2], vec![sym("imm-i"), kl]], None, xa_air_inst_src(ins), None) } else { ins }) }) }) });
        xa_air_r3mb_fold_is(iv, al_wrap((i + 1)), n, b, sp, idom, nb, def_m, cons(ni, acc))
    }
}

/// Chain dispatch guard clauses (`(insts . b1-var)`) into `br` blocks targeting `fast-ref` or `slow-ref`.
// local
fn xa_air_r3mb_chain(cls: Val, k: i64, dp_nm: Val, dps: Val, slow_ref: Val, fast_ref: Val, acc: Val) -> Val {
    let cl = head(cls);
    let nm = (if (k == 0) { dp_nm } else { concat(dp_nm, "_d", k.to_string()) });
    let tref = if tail(cls).is_none() {
        fast_ref
    } else {
        vec![sym("blk-ref"), concat(dp_nm, "_d", (al_wrap((k + 1))).to_string()), None]
    };
    let blk = xa_air_mk_blk(
        -1,
        nm,
        (if (k == 0) { dps } else { None }),
        xa_air_list_to_vec(head(cl)),
        xa_air_mk_term("br", vec![vec![sym("var"), tail(cl)], tref, slow_ref], None, None),
        None
    );
    if tail(cls).is_none() {
        reverse(cons(blk, acc))
    } else {
        xa_air_r3mb_chain(tail(cls), al_wrap((k + 1)), dp_nm, dps, slow_ref, fast_ref, cons(blk, acc))
    }
}

/// Build Mode-3B preheader dispatch blocks checking all overflow-free entry bounds.
// local
fn xa_air_r3mb_disp(dp_nm: Val, hnm: Val, fnm: Val, hps: Val, ip: i64, lp: i64, sp: Val, vt: Val) -> Val {
    let dps = head(xa_air_r3ss_mk_arm_ps(hps, 0, xa_air_r3mb_all_slots(hps, 0, HashMap::new()), "_mbd", vt, None, HashMap::new()));
    let dpvs = xa_air_opt_loop_param_vars(dps, None);
    let io = nth(ip, dpvs);
    let lo = (if (lp >= 0) { nth(lp, dpvs) } else { sp[2] });
    let lv = vec![sym("var"), sp[8]];
    let f0 = xa_air_opt_fresh_var("_mbc_", 0, vt);
    let f1 = xa_air_opt_fresh_var("_mbc_", tail(f0), vt);
    let f2 = xa_air_opt_fresh_var("_mbc_", tail(f1), vt);
    let f3 = xa_air_opt_fresh_var("_mbc_", tail(f2), vt);
    let f4 = xa_air_opt_fresh_var("_mbc_", tail(f3), vt);
    let f5 = xa_air_opt_fresh_var("_mbc_", tail(f4), vt);
    let c0 = head(f0);
    let c1 = head(f1);
    let c2 = head(f2);
    let c3 = head(f3);
    let c4 = head(f4);
    let c5 = head(f5);
    let cls = if al_eq(sp[0], sym("up")) {
        {
            let cl0 = vec![
                cons(
                    vec![
                        xa_air_mk_inst(
                            vec![vec![c0, "b1"]],
                            "l.ge",
                            vec![io, vec![sym("imm-i"), (if sp[9].is_none() { 0 } else { 1 })]],
                            None,
                            None,
                            None
                        )
                    ],
                    c0
                ),
                cons(vec![xa_air_mk_inst(vec![vec![c1, "b1"]], "l.ule", vec![io, lo], None, None, None)], c1),
                cons(vec![xa_air_mk_inst(vec![vec![c2, "b1"]], "l.ule", vec![lo, lv], None, None, None)], c2)
            ];
            if ((sp[3] == 2) && (sp[5] == 0)) {
                xa_append_fast(
                    cl0,
                    vec![
                        cons(
                            vec![
                                xa_air_mk_inst(vec![vec![c3, "i64"]], "l.xor", vec![io, lo], None, None, None),
                                xa_air_mk_inst(
                                    vec![vec![c4, "i64"]],
                                    "l.and",
                                    vec![vec![sym("var"), c3], vec![sym("imm-i"), 1]],
                                    None,
                                    None,
                                    None
                                ),
                                xa_air_mk_inst(
                                    vec![vec![c5, "b1"]],
                                    "l.eq",
                                    vec![vec![sym("var"), c4], vec![sym("imm-i"), 0]],
                                    None,
                                    None,
                                    None
                                )
                            ],
                            c5
                        )
                    ]
                )
            } else {
                cl0
            }
        }
    } else {
        {
            let bs = sp[7];
            let cl0 = if al_eq(xa_air_v_op_tag(lo), sym("imm-i")) {
                None
            } else {
                vec![
                    cons(
                        vec![xa_air_mk_inst(vec![vec![c0, "b1"]], "l.ge", vec![lo, vec![sym("imm-i"), 0]], None, None, None)],
                        c0
                    )
                ]
            };
            if bs.is_none() {
                xa_append_fast(
                    cl0,
                    vec![cons(vec![xa_air_mk_inst(vec![vec![c1, "b1"]], "l.ult", vec![io, lv], None, None, None)], c1)]
                )
            } else {
                xa_append_fast(
                    cl0,
                    vec![
                        cons(
                            vec![xa_air_mk_inst(vec![vec![c1, "b1"]], "l.ge", vec![io, vec![sym("imm-i"), 0]], None, None, None)],
                            c1
                        ),
                        cons(
                            vec![xa_air_mk_inst(vec![vec![c2, "b1"]], "l.ult", vec![vec![sym("var"), bs], lv], None, None, None)],
                            c2
                        ),
                        cons(
                            vec![
                                xa_air_mk_inst(vec![vec![c3, "i64"]], "l.add", vec![vec![sym("var"), bs], io], None, None, None),
                                xa_air_mk_inst(vec![vec![c4, "b1"]], "l.ult", vec![vec![sym("var"), c3], lv], None, None, None)
                            ],
                            c4
                        )
                    ]
                )
            }
        }
    };
    xa_air_r3mb_chain(cls, 0, dp_nm, dps, vec![sym("blk-ref"), hnm, dpvs], vec![sym("blk-ref"), fnm, dpvs], None)
}

/// Build a full index map `0..len(ps)-1 -> t`.
// local
fn xa_air_r3mb_all_slots(ps: Val, j: i64, m: Val) -> Val {
    if ps.is_none() {
        m
    } else {
        xa_air_r3mb_all_slots(tail(ps), al_wrap((j + 1)), map_put(m, j, true))
    }
}

/// Try Mode-3B preheader-versioned multi-latch BCE on the first eligible loop header in `hdrs` (`ml-only` prioritizes outer/multi-latch).
// local
fn xa_air_r3mb_ver_hdrs(hdrs: Val, fn_: Val, blocks: Vec<Val>, nb: i64, preds_m: Val, hm: Val, bi: Val, idom: Val, pc: Val, rn: Val, it: Val, def_m: Val, len_m: Val, lks: Val, vt: Val, ml_only: Val) -> Val {
    if hdrs.is_none() {
        None
    } else {
        let h = head(hdrs);
        let hb = al_vec_ref(blocks, h);
        let hnm = xa_air_blk_name(hb).to_string();
        let hat = xa_air_blk_attrs(hb);
        let backs = hm.get(h);
        let body = xa_air_opt_licm_body_wl(backs, map_put(HashMap::new(), h, true), preds_m, rn);
        let bks = map_keys(body);
        let outs = xa_air_opt_licm_outside_preds(preds_m.get(h), body, None);
        let pre = if ((h > 0) &&
                ((!al_truthy(&(ml_only))) || pairp(tail(backs))) &&
                pairp(outs) &&
                tail(outs).is_none() &&
                (!(head(outs) == h)) &&
                al_truthy(&(xa_air_v_has_attr_p(hat, "loop-header"))) &&
                (!(al_truthy(&(xa_air_v_has_attr_p(hat, "r3mlb-done"))))) &&
                (!(al_truthy(&(xa_air_v_has_attr_p(hat, "cold"))))) &&
                (!(al_truthy(&(xa_air_v_has_attr_p(hat, "handler"))))) &&
                (!it.contains_key(hnm)) &&
                al_truthy(&(xa_air_r3mb_pure_body_p(bks, blocks)))) {
            head(outs)
        } else {
            -1
        };
        let gd = (if (pre >= 0) { xa_air_r3mb_hdr_guard(h, blocks, bi, body, def_m) } else { None });
        let br = if gd.is_none() {
            None
        } else {
            xa_air_r3mb_all_backs(backs, h, hnm, nth(0, gd), nth(1, gd), nth(2, gd), nth(3, gd), nth(4, gd), nth(6, gd), blocks, idom, nb, def_m, 0, 0)
        };
        let lim_ok = if (!br.is_none()) {
            if (nth(4, gd) >= 0) {
                true
            } else {
                if al_eq(xa_air_v_op_tag(nth(3, gd)), sym("imm-i")) {
                    true
                } else {
                    {
                        let ldb = nth(3, xa_air_v_val_entry(xa_air_v_op_arg1(nth(3, gd)), vt));
                        if (!ldb.is_none()) {
                            if (ldb < 0) {
                                true
                            } else {
                                (if (!(ldb == h)) { xa_air_r1_dom_p(ldb, h, idom, nb) } else { None })
                            }
                        } else {
                            None
                        }
                    }
                }
            }
        } else {
            None
        };
        let sp = if al_truthy(&(lim_ok)) {
            xa_air_r3mb_pick_len(lks, bks, h, blocks, nth(0, gd), nth(1, gd), nth(3, gd), head(br), tail(br), nth(5, gd), nth(6, gd), nth(7, gd), idom, nb, def_m, len_m, vt)
        } else {
            None
        };
        let dsr = if sp.is_none() {
            None
        } else {
            xa_air_r3wg_dom_set(blocks, 0, nb, h, idom, it, HashMap::new(), 0)
        };
        let dset = (if ((!dsr.is_none()) && (tail(dsr) <= 900)) { head(dsr) } else { None });
        let dks = (if dset.is_none() { None } else { map_keys(dset) });
        let db = if dset.is_none() {
            None
        } else {
            xa_air_r3wg_dset(dks, -1, 0, blocks, HashMap::new(), HashMap::new())
        };
        let ok = if (!db.is_none()) {
            if al_truthy(&(xa_air_r2u_no_esc(blocks, 0, nb, dset, head(db)))) {
                xa_air_r2u_facts_clean_p(fn_, blocks, head(db))
            } else {
                None
            }
        } else {
            None
        };
        if (!al_truthy(&(ok))) {
            xa_air_r3mb_ver_hdrs(tail(hdrs), fn_, blocks, nb, preds_m, hm, bi, idom, pc, rn, it, def_m, len_m, lks, vt, ml_only)
        } else {
            let sfx = xa_air_r2_pick_sfx("_mlf", map_keys(head(db)), map_keys(tail(db)), vt, bi, 0);
            let vren = xa_air_r2u_build_vren(map_keys(head(db)), sfx, HashMap::new());
            let dp_nm = xa_air_opt_loop_fresh_blk(concat(hnm, "_mld"), "", h, bi, HashMap::new());
            let dblks = xa_air_r3mb_disp(dp_nm, hnm, concat(hnm, sfx), xa_air_blk_params(hb), nth(2, gd), nth(4, gd), sp, vt);
            let fblks = xa_air_r3ml_clone(dks, h, "r3mlb-done", blocks, vren, tail(db), sfx, sp, body, idom, nb, def_m, None);
            let npre = xa_air_opt_loop_retarget(al_vec_ref(blocks, pre), map_put(HashMap::new(), hnm, dp_nm), None, None);
            let f1 = xa_air_opt_l_fn_core(
                xa_air_opt_rebuild_fn(
                    fn_,
                    xa_air_opt_l_append_blks(
                        xa_air_r3ml_mark_cold(blocks, 0, nb, h, "r3mlb-done", pre, npre, dset, None),
                        0,
                        nb,
                        xa_append_fast(dblks, fblks),
                        None
                    )
                )
            );
            if al_truthy(&(xa_air_opt_loop_fn_ok_p(f1))) {
                f1
            } else {
                xa_air_r3mb_ver_hdrs(tail(hdrs), fn_, blocks, nb, preds_m, hm, bi, idom, pc, rn, it, def_m, len_m, lks, vt, ml_only)
            }
        }
    }
}

/// Run `rem` rounds of Mode-3B preheader-versioned multi-latch BCE (multi-latch headers before inner single-latch).
// local
fn xa_air_r3mb_ver_rounds(fn_: Val, rem: i64) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    let at = xa_air_fn_attrs(fn_);
    if ((rem <= 0) ||
        (nb < 4) ||
        (nb > 1600) ||
        al_truthy(&(xa_air_v_has_attr_p(at, "opt-size"))) ||
        al_truthy(&(xa_air_v_has_attr_p(at, "wproof-body"))) ||
        al_truthy(&(xa_air_opt_has_handler_p(blocks, 0, nb)))) {
        fn_
    } else {
        let bi = xa_air_fn_blkidx(fn_);
        let vt = xa_air_fn_valtbl(fn_);
        let pri = xa_air_opt_blks_pri(blocks, bi);
        let preds_m = nth(0, pri);
        let rpo = nth(1, pri);
        let idom = nth(2, pri);
        if ((!(xa_list_len(rpo) == nb)) || al_truthy(&(xa_air_opt_rpo_has_hcase_p(rpo, blocks)))) {
            fn_
        } else {
            let hm = xa_air_opt_licm_backedges(rpo, blocks, bi, idom, HashMap::new());
            let hdrs = xa_air_opt_licm_headers(rpo, hm, None);
            let pc = xa_air_opt_l_dp_pred_counts(blocks, 0, nb, bi, HashMap::new());
            let rn = xa_air_opt_build_rpo_num(rpo, 0, HashMap::new());
            let it = xa_air_dbp_inst_tgts_blks(blocks, 0, nb, HashMap::new());
            let def_m = nth(
                0,
                xa_air_r1_scan_blks(blocks, 0, nb, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new())
            );
            let len_m = xa_air_bp_objlen_def_blk(blocks, 0, nb, vt, HashMap::new());
            let lks = map_keys(len_m);
            let hit = {
                let h0 = xa_air_r3mb_ver_hdrs(hdrs, fn_, blocks, nb, preds_m, hm, bi, idom, pc, rn, it, def_m, len_m, lks, vt, true);
                if (!h0.is_none()) {
                    h0
                } else {
                    xa_air_r3mb_ver_hdrs(hdrs, fn_, blocks, nb, preds_m, hm, bi, idom, pc, rn, it, def_m, len_m, lks, vt, None)
                }
            };
            if hit.is_none() {
                fn_
            } else {
                xa_air_r3mb_ver_rounds(hit, al_wrap((rem - 1)))
            }
        }
    }
}

/// Public Pass 3 entry: dominating-arena BCE (Mode 3A) + multi-latch monotone-IV BCE (Mode 3B).
pub fn xa_air_opt_r3_ml_bce_fn(fn_: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) {
        fn_
    } else {
        xa_air_r3mb_ver_rounds(xa_air_r3mb_dom_arena(fn_), 6)
    }
}

/// Pass 4: scan instructions for invariant `(l.uge L k); (l.sub L k); (l.select g d 0)` triples to hoist/CSE.
// local
fn xa_air_r3hl_scan(iv: Vec<Val>, i: i64, n: i64, b: i64, len_m: Val, idom: Val, nb: i64, ucnt_m: Val, seen: Val, hm: Val, sm: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        vec![xa_air_list_to_vec(reverse(acc)), seen, hm, sm, chg]
    } else {
        let i0 = al_vec_ref(iv, i);
        let as0 = xa_air_inst_args(i0);
        let ds0 = xa_air_inst_dsts(i0);
        let ok0 = if (al_wrap((i + 3)) <= n) {
            if (xa_air_inst_op(i0).to_string() == "l.uge") {
                if pairp(ds0) {
                    if tail(ds0).is_none() {
                        if (xa_list_len(as0) == 2) {
                            if al_eq(xa_air_v_op_tag(nth(0, as0)), sym("var")) {
                                if al_eq(xa_air_v_op_tag(nth(1, as0)), sym("imm-i")) {
                                    if al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as0))))) {
                                        {
                                            let lb = len_m.get(xa_air_v_op_arg1(nth(0, as0)));
                                            if (!lb.is_none()) {
                                                (if (!(lb == b)) { xa_air_r1_dom_p(lb, b, idom, nb) } else { None })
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
        let i1 = (if al_truthy(&(ok0)) { al_vec_ref(iv, al_wrap((i + 1))) } else { None });
        let i2 = (if al_truthy(&(ok0)) { al_vec_ref(iv, al_wrap((i + 2))) } else { None });
        let gn = (if al_truthy(&(ok0)) { xa_air_v_dst_name(head(ds0)) } else { "" });
        let dn = if (al_truthy(&(ok0)) && pairp(xa_air_inst_dsts(i1))) {
            xa_air_v_dst_name(head(xa_air_inst_dsts(i1)))
        } else {
            ""
        };
        let ok = if al_truthy(&(ok0)) {
            (
                (xa_air_inst_op(i1).to_string() == "l.sub") &&
                (
                    (xa_air_inst_args(i1) == as0) &&
                    (
                        (xa_air_inst_op(i2).to_string() == "l.select") &&
                        (
                            pairp(xa_air_inst_dsts(i2)) &&
                            (
                                (xa_air_inst_args(i2) == vec![vec![sym("var"), gn], vec![sym("var"), dn], vec![sym("imm-i"), 0]]) &&
                                ((ucnt_m.get(gn) == 1) && (ucnt_m.get(dn) == 1))
                            )
                        )
                    )
                )
            )
        } else {
            None
        };
        if (!al_truthy(&(ok))) {
            xa_air_r3hl_scan(iv, al_wrap((i + 1)), n, b, len_m, idom, nb, ucnt_m, seen, hm, sm, cons(i0, acc), chg)
        } else {
            let lv = xa_air_v_op_arg1(nth(0, as0));
            let lb = len_m.get(lv);
            let key = concat(lv, ":", (xa_air_v_op_arg1(nth(1, as0))).to_string());
            let ln = xa_air_v_dst_name(head(xa_air_inst_dsts(i2)));
            let ex = seen.get(key);
            if (!ex.is_none()) {
                xa_air_r3hl_scan(iv, al_wrap((i + 3)), n, b, len_m, idom, nb, ucnt_m, seen, hm, map_put(sm, ln, vec![sym("var"), ex]), acc, true)
            } else {
                xa_air_r3hl_scan(iv, al_wrap((i + 3)), n, b, len_m, idom, nb, ucnt_m, map_put(seen, key, ln), map_put(hm, lb, cons(i2, cons(i1, cons(i0, hm.get(lb))))), sm, acc, true)
            }
        }
    }
}

/// Scan all blocks for `xa-air-opt-r3-hoist-len-sub-fn`.
// local
fn xa_air_r3hl_blks(blocks: Vec<Val>, b: i64, nb: i64, len_m: Val, idom: Val, ucnt_m: Val, seen: Val, hm: Val, sm: Val, acc: Val, chg: Val) -> Val {
    if (b >= nb) {
        vec![xa_air_list_to_vec(reverse(acc)), hm, sm, chg]
    } else {
        let blk = al_vec_ref(blocks, b);
        let iv = xa_air_blk_insts(blk);
        let r = xa_air_r3hl_scan(iv, 0, iv.len(), b, len_m, idom, nb, ucnt_m, seen, hm, sm, None, None);
        xa_air_r3hl_blks(blocks, al_wrap((b + 1)), nb, len_m, idom, ucnt_m, nth(1, r), nth(2, r), nth(3, r), cons(
            if al_truthy(&(nth(4, r))) {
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
            },
            acc
        ), (if al_truthy(&(chg)) { chg } else { nth(4, r) }))
    }
}

/// Append hoisted `(l.uge; l.sub; l.select)` triples into their dominating defining blocks.
// local
fn xa_air_r3hl_ins(blocks: Vec<Val>, b: i64, nb: i64, hm: Val, acc: Val) -> Val {
    if (b >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let blk = al_vec_ref(blocks, b);
        let hi = hm.get(b);
        let iv = xa_air_blk_insts(blk);
        xa_air_r3hl_ins(blocks, al_wrap((b + 1)), nb, hm, cons(
            if hi.is_none() {
                blk
            } else {
                xa_air_mk_blk(
                    b,
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    xa_air_opt_licm_vec_append(iv, 0, iv.len(), reverse(hi), None),
                    xa_air_blk_term(blk),
                    xa_air_blk_attrs(blk)
                )
            },
            acc
        ))
    }
}

/// Public Pass 4 entry: hoist & CSE loop-invariant clamped `L - k` window-guard triples.
pub fn xa_air_opt_r3_hoist_len_sub_fn(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    let vt = xa_air_fn_valtbl(fn_);
    if ((!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) ||
        (nb < 3) ||
        al_truthy(&(xa_air_opt_has_handler_p(blocks, 0, nb)))) {
        fn_
    } else {
        let idom = nth(2, xa_air_opt_blks_pri(blocks, xa_air_fn_blkidx(fn_)));
        let len_m = xa_air_bp_objlen_def_blk(blocks, 0, nb, vt, HashMap::new());
        let r = if (len_m.len() == 0) {
            vec![blocks, HashMap::new(), HashMap::new(), None]
        } else {
            xa_air_r3hl_blks(blocks, 0, nb, len_m, idom, head(xa_air_r1_ucnt_blks(blocks, 0, nb, HashMap::new(), HashMap::new())), HashMap::new(), HashMap::new(), HashMap::new(), None, None)
        };
        if (!(al_truthy(&(nth(3, r))))) {
            fn_
        } else {
            let nfn = xa_air_opt_rebuild_fn(
                fn_,
                xa_air_opt_apply_subst_blks(
                    xa_air_r3hl_ins(nth(0, r), 0, nb, nth(1, r), None),
                    0,
                    nb,
                    nth(2, r),
                    None
                )
            );
            if al_truthy(&(xa_air_opt_loop_fn_ok_p(nfn))) {
                nfn
            } else {
                fn_
            }
        }
    }
}

/// True when operand list `as` references any `uiv2xv_` reboxed exit var.
// local
fn xa_air_r3ml_ops_uivx_p(as_: Val) -> Val {
    if as_.is_none() {
        None
    } else if (al_eq(xa_air_v_op_tag(head(as_)), sym("var")) &&
        al_truthy(&({
            let s = xa_air_v_op_arg1(head(as_));
            (
                (s.len() >= 7) &&
                ((&s[0..7] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "uiv2xv_")
            )
        }))) {
        true
    } else {
        xa_air_r3ml_ops_uivx_p(tail(as_))
    }
}

/// Scan `blocks` for pre-PTW `rt_fbip_*` (`'fbip`), `call.rt` `uiv2xv_` (`'uivx`), hot `(l.shl _ (i 3))` (`'shl3`), or hot `l.ult` (`'ult`).
// local
fn xa_air_r3ml_scan_blks(blocks: Vec<Val>, b: i64, nb: i64, mode: Val, acc: i64) -> i64 {
    if (b >= nb) {
        acc
    } else {
        let blk = al_vec_ref(blocks, b);
        let at = xa_air_blk_attrs(blk);
        let iv = xa_air_blk_insts(blk);
        let hot = (al_eq(mode, sym("shl3")) || al_eq(mode, sym("ult")));
        let n1 = if (al_truthy(&(hot)) &&
                (al_truthy(&(xa_air_v_has_attr_p(at, "cold"))) ||
                    al_truthy(&(xa_air_v_has_attr_p(at, "pwf-cold"))))) {
            acc
        } else {
            xa_air_r3ml_scan_iv(iv, 0, iv.len(), mode, acc)
        };
        if ((!al_truthy(&(hot))) && (n1 > 0)) {
            1
        } else {
            xa_air_r3ml_scan_blks(blocks, al_wrap((b + 1)), nb, mode, n1)
        }
    }
}

/// Instruction scan helper for `xa-air-r3ml-scan-blks`.
// local
fn xa_air_r3ml_scan_iv(iv: Vec<Val>, i: i64, n: i64, mode: Val, acc: i64) -> i64 {
    if (i >= n) {
        acc
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let hit = (if al_eq(mode, sym("fbip")) { if (op == "call.rt") {
            if pairp(as_) {
                if al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) {
                    {
                        let s = xa_air_v_op_arg1(head(as_)).to_string();
                        (
                            (s.len() >= 8) &&
                            ((&s[0..8] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "rt_fbip_")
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
        } } else { (if al_eq(mode, sym("uivx")) { if (op == "call.rt") {
            (if pairp(as_) { xa_air_r3ml_ops_uivx_p(tail(as_)) } else { None })
        } else {
            None
        } } else { (if al_eq(mode, sym("ult")) { (op == "l.ult") } else { ((op == "l.shl") && ((xa_list_len(as_) == 2) && (nth(1, as_) == vec![sym("imm-i"), 3]))) }) }) });
        xa_air_r3ml_scan_iv(iv, al_wrap((i + 1)), n, mode, (if al_truthy(&(hit)) { al_wrap((acc + 1)) } else { acc }))
    }
}

/// True when `hs` contains a pure (call/alloc/safepoint-free) multi-latch loop header (`>= 2` back-edges).
// local
fn xa_air_r3ml_any_ml_p(hs: Val, hm: Val, preds_m: Val, rn: Val, blocks: Vec<Val>) -> Val {
    if hs.is_none() {
        None
    } else {
        let h = head(hs);
        let backs = hm.get(h);
        let ok = if pairp(tail(backs)) {
            xa_air_r3mb_pure_body_p(map_keys(xa_air_opt_licm_body_wl(backs, map_put(HashMap::new(), h, true), preds_m, rn)), blocks)
        } else {
            None
        };
        if al_truthy(&(ok)) {
            true
        } else {
            xa_air_r3ml_any_ml_p(tail(hs), hm, preds_m, rn, blocks)
        }
    }
}

/// True when `fn` contains a pure multi-latch loop header (avoids perturbing single-latch AVX2 and call-containing loops).
// local
fn xa_air_r3ml_has_ml_p(fn_: Val, blocks: Vec<Val>, nb: i64) -> Val {
    let bi = xa_air_fn_blkidx(fn_);
    let pri = xa_air_opt_blks_pri(blocks, bi);
    let rpo = nth(1, pri);
    if (!(xa_list_len(rpo) == nb)) {
        None
    } else {
        let hm = xa_air_opt_licm_backedges(rpo, blocks, bi, nth(2, pri), HashMap::new());
        xa_air_r3ml_any_ml_p(map_keys(hm), hm, nth(0, pri), xa_air_opt_build_rpo_num(rpo, 0, HashMap::new()), blocks)
    }
}

/// Public combined multi-latch loop driver called from `xa-air-opt-loop-fn` (`m4b` + all targets) and `xa-air-opt-r2-post-fn`.
pub fn xa_air_opt_r3_ml_loop_fn(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = (if vecp(blocks) { blocks.len() } else { 0 });
    if ((!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) ||
        (nb < 3) ||
        (xa_air_r3ml_scan_blks(blocks, 0, nb, sym("fbip"), 0) > 0)) {
        fn_
    } else if (!(al_truthy(&(xa_air_r3ml_has_ml_p(fn_, blocks, nb))))) {
        let f1 = xa_air_opt_r3_hoist_len_sub_fn(xa_air_r3mb_dom_arena(fn_));
        if al_eq(f1, fn_) {
            fn_
        } else {
            xa_air_opt_l_fn_core(f1)
        }
    } else {
        let f0 = xa_air_opt_r3_ml_unbox_iv_fn(fn_);
        let f1 = (if al_eq(f0, fn_) { fn_ } else { xa_air_opt_r3_sink_dom_fn(f0) });
        let f2 = xa_air_opt_r3_state_split_fn(f1);
        let f2b = if al_eq(f2, f1) {
            f2
        } else {
            xa_air_opt_r3_sink_dom_fn(xa_air_r3us_rounds(xa_air_opt_l_fn_core(f2), 3))
        };
        let f3 = xa_air_opt_r3_ml_bce_fn(f2b);
        let f3b = (if al_eq(f3, f2b) { f3 } else { xa_air_r3us_rounds(f3, 3) });
        let f4 = xa_air_opt_r3_hoist_len_sub_fn(f3b);
        if al_eq(f4, fn_) {
            fn_
        } else {
            let did_bce = (!(al_eq(f3, f2b)));
            let did_big = (if al_truthy(&(did_bce)) { did_bce } else { ((!(al_eq(f2, f1))) || (!(al_eq(f4, f3b)))) });
            let f5 = if (!al_truthy(&(did_big))) {
                f4
            } else {
                xa_air_opt_r3_dead_storex_fn(xa_air_opt_r2_memfwd_fn(xa_air_opt_r3_wrap_cse_fn(xa_air_opt_r3_fold_i32_cmp_fn(xa_air_opt_r3_dom_sar3_fn(f4)))))
            };
            let out = xa_air_opt_r3_sink_dom_fn(xa_air_opt_r1_sar3_fn_ex(xa_air_r2j_loop(xa_air_opt_l_fn_core(f5), 64), true));
            let ob = xa_air_fn_blocks(out);
            let onb = ob.len();
            if (al_truthy(&(did_bce)) ||
                (xa_air_r3ml_scan_blks(ob, 0, onb, sym("ult"), 0) < xa_air_r3ml_scan_blks(blocks, 0, nb, sym("ult"), 0)) ||
                (xa_air_r3ml_scan_blks(ob, 0, onb, sym("shl3"), 0) <= xa_air_r3ml_scan_blks(blocks, 0, nb, sym("shl3"), 0))) {
                out
            } else {
                fn_
            }
        }
    }
}

/// Checks `iv[i..n)` for redundant-BCE collapse: `'slow` requires read-only pure non-trapping non-`l.ult` non-SIMD ops; `'fast` forbids `v.*` ops.
// local
fn xa_air_r3db_iv_ok_p(iv: Vec<Val>, i: i64, n: i64, mode: Val) -> bool {
    if (i >= n) {
        true
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        if ((op.len() >= 2) &&
            ((&op[0..2] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "v.")) {
            None
        } else if al_eq(mode, sym("fast")) {
            xa_air_r3db_iv_ok_p(iv, al_wrap((i + 1)), n, mode)
        } else {
            let info = xa_air_op_info(op);
            if (info.is_none() ||
                al_truthy(&(xa_air_v_any_call_op_p(op))) ||
                (op == "l.ult") ||
                (!((nth(4, info) & 510) == 0)) ||
                (!((nth(5, info) & 2031) == 0))) {
                None
            } else {
                xa_air_r3db_iv_ok_p(iv, al_wrap((i + 1)), n, mode)
            }
        }
    }
}

/// Pushes target block indices from terminator operand list `as` onto `wl`.
// local
fn xa_air_r3db_targs(as_: Val, bi: Val, wl: Val) -> Val {
    if as_.is_none() {
        wl
    } else if (pairp(head(as_)) && al_eq(head(head(as_)), sym("blk-ref"))) {
        let ti = bi.get(nth(1, head(as_)));
        xa_air_r3db_targs(tail(as_), bi, (if ti.is_none() { wl } else { cons(ti, wl) }))
    } else if (pairp(head(as_)) && al_eq(head(head(as_)), sym("sw-arm"))) {
        xa_air_r3db_targs(cons(nth(2, head(as_)), tail(as_)), bi, wl)
    } else {
        xa_air_r3db_targs(tail(as_), bi, wl)
    }
}

/// Verifies every block reachable from `wl` satisfies `mode` (`'slow` forbids traps/calls/side-effects/`l.ult`/SIMD; `'fast` forbids SIMD).
// local
fn xa_air_r3db_reach_ok_p(wl: Val, seen: Val, blocks: Vec<Val>, bi: Val, mode: Val) -> bool {
    if wl.is_none() {
        true
    } else if seen.contains_key(head(wl)) {
        xa_air_r3db_reach_ok_p(tail(wl), seen, blocks, bi, mode)
    } else {
        let b = head(wl);
        let blk = al_vec_ref(blocks, b);
        let iv = xa_air_blk_insts(blk);
        let tm = xa_air_blk_term(blk);
        let top = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
        if (!(al_truthy(&(xa_air_r3db_iv_ok_p(iv, 0, iv.len(), mode))))) {
            None
        } else if ((top == "jump") || (top == "br") || (top == "switch")) {
            xa_air_r3db_reach_ok_p(xa_air_r3db_targs(xa_air_term_args(tm), bi, tail(wl)), map_put(seen, b, true), blocks, bi, mode)
        } else if ((top == "ret") ||
            (top == "tailcall") ||
            (top == "tailcall.u") ||
            (al_eq(mode, sym("fast")) && ((top == "trap") || (top == "unreachable")))) {
            xa_air_r3db_reach_ok_p(tail(wl), map_put(seen, b, true), blocks, bi, mode)
        } else {
            None
        }
    }
}

/// Collapses redundant BCE-versioning dispatches whose slow fallback loop is already trap-free and `l.ult`-free.
// local
fn xa_air_r3db_scan(blocks: Vec<Val>, d: i64, nb: i64, bi: Val, acc: Val, chg: Val) -> Val {
    if (d >= nb) {
        cons((if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { blocks }), chg)
    } else {
        let blk = al_vec_ref(blocks, d);
        let tm = xa_air_blk_term(blk);
        let tas = (if tm.is_none() { None } else { xa_air_term_args(tm) });
        let r1 = if ((!tm.is_none()) &&
                (xa_air_term_op(tm).to_string() == "br") &&
                (xa_list_len(tas) == 3) &&
                xa_air_term_attrs(tm).is_none()) {
            nth(1, tas)
        } else {
            None
        };
        let r2 = (if r1.is_none() { None } else { nth(2, tas) });
        let si = (if (pairp(r1) && al_eq(head(r1), sym("blk-ref"))) { bi.get(nth(1, r1)) } else { None });
        let ti = if (pairp(r2) && al_eq(head(r2), sym("blk-ref")) && (nth(2, r2)).is_none()) {
            bi.get(nth(1, r2))
        } else {
            None
        };
        let tb = if ((!si.is_none()) && (!ti.is_none()) && (!(ti == d)) && (!(si == d)) && (!(ti == si))) {
            al_vec_ref(blocks, ti)
        } else {
            None
        };
        let ttm = if ((!tb.is_none()) &&
                xa_air_blk_params(tb).is_none() &&
                (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(tb), "lv-wdisp"))))) &&
                al_truthy(&(xa_air_r3db_iv_ok_p(xa_air_blk_insts(tb), 0, xa_air_blk_insts(tb).len(), sym("slow"))))) {
            xa_air_blk_term(tb)
        } else {
            None
        };
        let ttas = if ((!ttm.is_none()) &&
                (xa_air_term_op(ttm).to_string() == "br") &&
                (xa_list_len(xa_air_term_args(ttm)) == 3) &&
                xa_air_term_attrs(ttm).is_none()) {
            xa_air_term_args(ttm)
        } else {
            None
        };
        let fr = (if ttas.is_none() { None } else { nth(1, ttas) });
        let sr2 = (if ttas.is_none() { None } else { nth(2, ttas) });
        let fi = if (pairp(fr) &&
                al_eq(head(fr), sym("blk-ref")) &&
                pairp(sr2) &&
                al_eq(head(sr2), sym("blk-ref")) &&
                (nth(1, sr2) == nth(1, r1)) &&
                (nth(2, sr2) == nth(2, r1)) &&
                (nth(2, fr) == nth(2, r1))) {
            bi.get(nth(1, fr))
        } else {
            None
        };
        let fb = if ((!fi.is_none()) && (!(fi == si)) && (!(fi == ti)) && (!(fi == d))) {
            al_vec_ref(blocks, fi)
        } else {
            None
        };
        let hit = if (!fb.is_none()) {
            if al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(fb), "lv-bce-fh"))) {
                if (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(fb), "lv-wfh"))))) {
                    if al_truthy(&(xa_air_r3db_reach_ok_p(vec![si], HashMap::new(), blocks, bi, sym("slow")))) {
                        xa_air_r3db_reach_ok_p(vec![fi], HashMap::new(), blocks, bi, sym("fast"))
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
        let nbk = if al_truthy(&(hit)) {
            xa_air_mk_blk(
                d,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                xa_air_blk_insts(blk),
                xa_air_mk_term("jump", vec![r1], xa_air_term_src(tm), None),
                xa_air_blk_attrs(blk)
            )
        } else {
            blk
        };
        xa_air_r3db_scan(blocks, al_wrap((d + 1)), nb, bi, cons(nbk, acc), (if al_truthy(&(chg)) { chg } else { hit }))
    }
}

/// Public entry: drop duplicate BCE-free loop clones left behind when post-IPA dominator propagation clears the fallback loop.
pub fn xa_air_opt_r3_drop_dup_bce_fn(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = (if vecp(blocks) { blocks.len() } else { 0 });
    if ((!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) ||
        (nb < 4) ||
        al_truthy(&(xa_air_opt_has_handler_p(blocks, 0, nb)))) {
        fn_
    } else {
        let r = xa_air_r3db_scan(blocks, 0, nb, xa_air_fn_blkidx(fn_), None, None);
        if (!al_truthy(&(tail(r)))) {
            fn_
        } else {
            let out = xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn_, head(r)));
            if al_truthy(&(xa_air_opt_loop_fn_ok_p(out))) {
                out
            } else {
                fn_
            }
        }
    }
}

