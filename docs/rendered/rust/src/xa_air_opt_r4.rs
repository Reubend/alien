// [Alien pure view (rust) | 222 fns, 0 structs | 0 effectful]
// effects: pmap=3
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

// local
fn xa_air_r4_no_reg_p(blocks: Vec<Val>, b: i64, nb: i64) -> Val {
    if (b >= nb) {
        true
    } else {
        let blk = al_vec_ref(blocks, b);
        let at = xa_air_blk_attrs(blk);
        let iv = xa_air_blk_insts(blk);
        if (al_truthy(&(xa_air_v_has_attr_p(at, "handler"))) ||
            (!(al_truthy(&(xa_air_r2rl_no_reg_p(iv, 0, iv.len())))))) {
            None
        } else {
            xa_air_r4_no_reg_p(blocks, al_wrap((b + 1)), nb)
        }
    }
}

// local
fn xa_air_r4_collect_vars_wl(ops: Val, wl: Val, acc: Val) -> Val {
    if ops.is_none() {
        if wl.is_none() {
            acc
        } else {
            xa_air_r4_collect_vars_wl(head(wl), tail(wl), acc)
        }
    } else {
        let a = head(ops);
        let tg = xa_air_v_op_tag(a);
        if al_eq(tg, sym("var")) {
            xa_air_r4_collect_vars_wl(tail(ops), wl, map_put(acc, xa_air_v_op_arg1(a), true))
        } else if al_eq(tg, sym("blk-ref")) {
            xa_air_r4_collect_vars_wl(xa_air_v_op_arg2(a), cons(tail(ops), wl), acc)
        } else if al_eq(tg, sym("sw-arm")) {
            xa_air_r4_collect_vars_wl(vec![nth(2, a)], cons(tail(ops), wl), acc)
        } else {
            xa_air_r4_collect_vars_wl(tail(ops), wl, acc)
        }
    }
}

// local
fn xa_air_r4_collect_vars_ops(ops: Val, acc: Val) -> Val {
    xa_air_r4_collect_vars_wl(ops, None, acc)
}

// local
fn xa_air_r4_inst_vars(ins: Val, acc: Val) -> Val {
    xa_air_r4_collect_vars_ops(xa_air_inst_args(ins), acc)
}

// local
fn xa_air_r4_one_dst(ins: Val) -> Val {
    let ds = xa_air_inst_dsts(ins);
    if (pairp(ds) && tail(ds).is_none()) {
        xa_air_v_dst_name(head(ds))
    } else {
        None
    }
}

/// Return `(cons has-i32vec len-or--1)` from parameter `p`'s facts (fail-closed if no `(kind i32-vec)`).
// local
fn xa_air_r4_param_i32vec_info(ps: Val, vnm: Val) -> Val {
    if ps.is_none() {
        cons(None, -1)
    } else if (xa_air_v_param_name(head(ps)) == vnm) {
        if (xa_list_len(head(ps)) < 3) {
            cons(None, -1)
        } else {
            xa_air_r4_pvec_facts(nth(2, head(ps)), None, -1)
        }
    } else {
        xa_air_r4_param_i32vec_info(tail(ps), vnm)
    }
}

// local
fn xa_air_r4_pvec_facts(fs: Val, is_iv: Val, lv: i64) -> Val {
    if fs.is_none() {
        cons(is_iv, lv)
    } else if (pairp(head(fs)) &&
        (head(head(fs)).to_string() == "kind") &&
        (xa_list_len(head(fs)) == 2) &&
        ((nth(1, head(fs))).to_string() == "i32-vec")) {
        xa_air_r4_pvec_facts(tail(fs), true, lv)
    } else if (pairp(head(fs)) &&
        (head(head(fs)).to_string() == "len-is") &&
        (xa_list_len(head(fs)) == 2) &&
        al_truthy(&(xa_air_s3_fixnum_p(nth(1, head(fs))))) &&
        (nth(1, head(fs)) >= 0) &&
        (nth(1, head(fs)) <= 1048576)) {
        xa_air_r4_pvec_facts(tail(fs), is_iv, nth(1, head(fs)))
    } else {
        xa_air_r4_pvec_facts(tail(fs), is_iv, lv)
    }
}

/// True when `base` is an entry parameter with `((len-is L) (kind i32-vec))` and `[off, off+4)` lies strictly in bounds.
// local
fn xa_air_r4_i32vec_inbounds_p(fn_: Val, base: Val, off: i64) -> Val {
    let inf = xa_air_r4_param_i32vec_info(xa_air_fn_params(fn_), base);
    if al_truthy(&(head(inf))) {
        (
            (tail(inf) > 0) &&
            (
                (off >= 11) &&
                ((off <= 1048576) && (al_wrap((off + 4)) <= al_wrap((11 + al_wrap((4 * tail(inf)))))))
            )
        )
    } else {
        None
    }
}

/// True when `ins` is a provably non-trapping, non-volatile `(l.load (type i32) base (i off))` on an in-bounds `i32-vec` param.
// local
fn xa_air_r4sb0_safe_load_p(fn_: Val, ins: Val) -> Val {
    let as_ = xa_air_inst_args(ins);
    if (xa_air_inst_op(ins).to_string() == "l.load") {
        if xa_air_inst_attrs(ins).is_none() {
            if xa_air_inst_facts(ins).is_none() {
                if (xa_list_len(as_) == 3) {
                    if al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) {
                        if ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "i32") {
                            if al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) {
                                if al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) {
                                    if al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(2, as_))))) {
                                        xa_air_r4_i32vec_inbounds_p(fn_, xa_air_v_op_arg1(nth(1, as_)), xa_air_v_op_arg1(nth(2, as_)))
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

// local
fn xa_air_r4sb0_pure_op_p(op: String) -> Val {
    (
        (op == "l.sext") ||
        (
            (op == "l.zext") ||
            (
                (op == "l.trunc") ||
                (
                    (op == "l.eq") ||
                    ((op == "l.ne") || ((op == "l.lt") || ((op == "l.le") || ((op == "l.gt") || (op == "l.ge")))))
                )
            )
        )
    )
}

// local
fn xa_air_r4sb0_nontrap_alu_p(op: String) -> Val {
    (
        (op == "l.sar") ||
        (
            (op == "l.shl") ||
            (
                (op == "l.shr") ||
                (
                    (op == "l.add") ||
                    (
                        (op == "l.sub") ||
                        (
                            (op == "l.and") ||
                            (
                                (op == "l.or") ||
                                ((op == "l.xor") || ((op == "l.sext") || ((op == "l.zext") || (op == "l.trunc"))))
                            )
                        )
                    )
                )
            )
        )
    )
}

// local
fn xa_air_r4sb0_split_insts(fn_: Val, iv: Vec<Val>, i: i64, n: i64, keep_vars: Val, keep_acc: Val, sink_acc: Val) -> Val {
    if (i >= n) {
        vec![true, reverse(keep_acc), reverse(sink_acc)]
    } else {
        let ins = al_vec_ref(iv, i);
        let d = xa_air_r4_one_dst(ins);
        let op = xa_air_inst_op(ins).to_string();
        if al_truthy(&(xa_air_r4sd_store_p(ins))) {
            vec![None, None, None]
        } else if ((!d.is_none()) && keep_vars.contains_key(d)) {
            xa_air_r4sb0_split_insts(fn_, iv, al_wrap((i + 1)), n, keep_vars, cons(ins, keep_acc), sink_acc)
        } else if ((!d.is_none()) &&
            xa_air_inst_facts(ins).is_none() &&
            xa_air_inst_attrs(ins).is_none() &&
            (al_truthy(&(xa_air_r4sb0_pure_op_p(op))) || al_truthy(&(xa_air_r4sb0_safe_load_p(fn_, ins))))) {
            xa_air_r4sb0_split_insts(fn_, iv, al_wrap((i + 1)), n, keep_vars, keep_acc, cons(ins, sink_acc))
        } else {
            vec![None, None, None]
        }
    }
}

/// Backward closure of `need` inside `iv[0 .. n - 1]`.
// local
fn xa_air_r4sb0_keep_set(iv: Vec<Val>, i: i64, need: Val) -> Val {
    if (i < 0) {
        need
    } else {
        let ins = al_vec_ref(iv, i);
        let d = xa_air_r4_one_dst(ins);
        if ((!d.is_none()) && need.contains_key(d)) {
            xa_air_r4sb0_keep_set(iv, al_wrap((i - 1)), xa_air_r4_inst_vars(ins, need))
        } else {
            xa_air_r4sb0_keep_set(iv, al_wrap((i - 1)), need)
        }
    }
}

// local
fn xa_air_r4sb0_has_b1_p(is: Val) -> Val {
    if is.is_none() {
        None
    } else if (xa_air_v_dst_type(head(xa_air_inst_dsts(head(is)))).to_string() == "b1") {
        true
    } else {
        xa_air_r4sb0_has_b1_p(tail(is))
    }
}

/// Append only across strictly non-trapping ALU/cast instructions that do not reference `dset` (preserves trap order!).
// local
fn xa_air_r4sb0_can_append_p(iv: Vec<Val>, i: i64, n: i64, dset: Val) -> Val {
    if (i >= n) {
        true
    } else {
        let ins = al_vec_ref(iv, i);
        if ((!al_truthy(&(xa_air_r4sb0_nontrap_alu_p(xa_air_inst_op(ins).to_string())))) ||
            al_truthy(&(xa_air_r4jt_overlap_p(map_keys(dset), xa_air_r4_inst_vars(ins, HashMap::new()))))) {
            None
        } else {
            xa_air_r4sb0_can_append_p(iv, al_wrap((i + 1)), n, dset)
        }
    }
}

// local
fn xa_air_r4sb0_dsts_map(is: Val, m: Val) -> Val {
    if is.is_none() {
        m
    } else {
        let d = xa_air_r4_one_dst(head(is));
        xa_air_r4sb0_dsts_map(tail(is), (if d.is_none() { m } else { map_put(m, d, true) }))
    }
}

// local
fn xa_air_r4sb0_clone_insts(is: Val, dren: Val, vren: Val, acc: Val) -> Val {
    if is.is_none() {
        reverse(acc)
    } else {
        let ins = head(is);
        let d = xa_air_r4_one_dst(ins);
        let dty = xa_air_v_dst_type(head(xa_air_inst_dsts(ins)));
        let nd = dren.get(d);
        let nargs = xa_air_opt_subst_ops(xa_air_inst_args(ins), vren, None);
        xa_air_r4sb0_clone_insts(tail(is), dren, vren, cons(
            xa_air_mk_inst(
                vec![vec![nd, dty]],
                xa_air_inst_op(ins),
                nargs,
                None,
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            ),
            acc
        ))
    }
}

// local
fn xa_air_r4sb0_mk_vren(ks: Val, sfx: Val, m: Val) -> Val {
    if ks.is_none() {
        m
    } else {
        xa_air_r4sb0_mk_vren(tail(ks), sfx, map_put(m, head(ks), vec![sym("var"), concat(head(ks), sfx)]))
    }
}

// local
fn xa_air_r4sb0_mk_dren(ks: Val, sfx: Val, m: Val) -> Val {
    if ks.is_none() {
        m
    } else {
        xa_air_r4sb0_mk_dren(tail(ks), sfx, map_put(m, head(ks), concat(head(ks), sfx)))
    }
}

// local
fn xa_air_r4sb0_reach(wl: Val, blocks: Vec<Val>, bi: Val, seen: Val) -> Val {
    if wl.is_none() {
        seen
    } else {
        let b = head(wl);
        if seen.contains_key(b) {
            xa_air_r4sb0_reach(tail(wl), blocks, bi, seen)
        } else {
            let tm = xa_air_blk_term(al_vec_ref(blocks, b));
            let tgs = (if tm.is_none() { None } else { xa_air_r2eq_targs(xa_air_term_args(tm), bi, None) });
            xa_air_r4sb0_reach(xa_rev_prepend(tgs, tail(wl)), blocks, bi, map_put(seen, b, true))
        }
    }
}

// local
fn xa_air_r4sb0_disj_p(ks: Val, m: Val) -> Val {
    if ks.is_none() {
        true
    } else if m.contains_key(head(ks)) {
        None
    } else {
        xa_air_r4sb0_disj_p(tail(ks), m)
    }
}

// local
fn xa_air_r4sb0_sub_subset(blocks: Vec<Val>, b: i64, nb: i64, tset: Val, sub_m: Val, acc: Val) -> Val {
    if (b >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else if (!tset.contains_key(b)) {
        xa_air_r4sb0_sub_subset(blocks, al_wrap((b + 1)), nb, tset, sub_m, cons(al_vec_ref(blocks, b), acc))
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
        xa_air_r4sb0_sub_subset(blocks, al_wrap((b + 1)), nb, tset, sub_m, cons(
            xa_air_mk_blk(b, xa_air_blk_name(blk), xa_air_blk_params(blk), iv1, tm1, xa_air_blk_attrs(blk)),
            acc
        ))
    }
}

pub fn xa_air_opt_r4_sink_b0_cmp_fn(fn_: Val) -> Val {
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
            let pri = xa_air_opt_blks_pri(blks, bi);
            let preds_m = nth(0, pri);
            let rpo = nth(1, pri);
            if (!(xa_list_len(rpo) == nb)) {
                fn_
            } else {
                let b0 = blks[0];
                let iv0 = xa_air_blk_insts(b0);
                let n0 = iv0.len();
                let tm0 = xa_air_blk_term(b0);
                let it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, HashMap::new());
                if ((n0 < 4) ||
                    (n0 > 8) ||
                    tm0.is_none() ||
                    (!(xa_air_term_op(tm0).to_string() == "br")) ||
                    (!xa_air_term_attrs(tm0).is_none()) ||
                    al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(b0), "loop-header")))) {
                    fn_
                } else {
                    let tas = xa_air_term_args(tm0);
                    if (!((xa_list_len(tas) >= 3) &&
                        al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) &&
                        al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) &&
                        (xa_air_v_op_arg2(nth(1, tas))).is_none() &&
                        al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")) &&
                        (xa_air_v_op_arg2(nth(2, tas))).is_none())) {
                        fn_
                    } else {
                        let tid = bi.get((xa_air_v_op_arg1(nth(1, tas))).to_string());
                        let fid = bi.get((xa_air_v_op_arg1(nth(2, tas))).to_string());
                        let keep_vs = xa_air_r4sb0_keep_set(iv0, al_wrap((n0 - 1)), map_put(HashMap::new(), xa_air_v_op_arg1(nth(0, tas)), true));
                        let sp = xa_air_r4sb0_split_insts(fn_, iv0, 0, n0, keep_vs, None, None);
                        let sink_is = nth(2, sp);
                        if ((!(al_truthy(&(nth(0, sp))))) ||
                            sink_is.is_none() ||
                            (!al_truthy(&(xa_air_r4sb0_has_b1_p(sink_is)))) ||
                            tid.is_none() ||
                            fid.is_none() ||
                            (tid == fid) ||
                            (!(xa_list_len(preds_m.get(tid)) == 1)) ||
                            (!(xa_list_len(preds_m.get(fid)) == 1)) ||
                            pairp(xa_air_blk_params(al_vec_ref(blks, tid))) ||
                            pairp(xa_air_blk_params(al_vec_ref(blks, fid))) ||
                            it.contains_key((xa_air_blk_name(al_vec_ref(blks, tid))).to_string()) ||
                            it.contains_key((xa_air_blk_name(al_vec_ref(blks, fid))).to_string())) {
                            fn_
                        } else {
                            let tset = xa_air_r4sb0_reach(vec![tid], blks, bi, HashMap::new());
                            let fset = xa_air_r4sb0_reach(vec![fid], blks, bi, HashMap::new());
                            let dset = xa_air_r4sb0_dsts_map(sink_is, HashMap::new());
                            if (tset.contains_key(0) ||
                                fset.contains_key(0) ||
                                (!(al_truthy(&(xa_air_r4sb0_disj_p(map_keys(tset), fset))))) ||
                                (!(al_truthy(&(xa_air_r2u_facts_clean_p(fn_, blks, dset)))))) {
                                fn_
                            } else {
                                let dks = map_keys(dset);
                                let sfx = xa_air_r2_pick_sfx("_r4sk", dks, None, vt, bi, 0);
                                let vren = xa_air_r4sb0_mk_vren(dks, sfx, HashMap::new());
                                let dren = xa_air_r4sb0_mk_dren(dks, sfx, HashMap::new());
                                let cl_sink = xa_air_r4sb0_clone_insts(sink_is, dren, vren, None);
                                let nb0 = xa_air_mk_blk(
                                    0,
                                    xa_air_blk_name(b0),
                                    xa_air_blk_params(b0),
                                    xa_air_list_to_vec(nth(1, sp)),
                                    tm0,
                                    xa_air_blk_attrs(b0)
                                );
                                let tblk = al_vec_ref(blks, tid);
                                let tiv = xa_air_blk_insts(tblk);
                                let ntblk = xa_air_mk_blk(
                                    tid,
                                    xa_air_blk_name(tblk),
                                    None,
                                    xa_air_list_to_vec(xa_append_fast(cl_sink, reverse(xa_air_opt_gvn_prefix(tiv, 0, tiv.len(), None)))),
                                    xa_air_blk_term(tblk),
                                    xa_air_blk_attrs(tblk)
                                );
                                let fblk = al_vec_ref(blks, fid);
                                let fiv = xa_air_blk_insts(fblk);
                                let fiv_l = reverse(xa_air_opt_gvn_prefix(fiv, 0, fiv.len(), None));
                                let app_f = xa_air_r4sb0_can_append_p(fiv, 0, fiv.len(), dset);
                                let nfblk = xa_air_mk_blk(
                                    fid,
                                    xa_air_blk_name(fblk),
                                    None,
                                    xa_air_list_to_vec(
                                        if al_truthy(&(app_f)) {
                                            xa_append_fast(fiv_l, sink_is)
                                        } else {
                                            xa_append_fast(sink_is, fiv_l)
                                        }
                                    ),
                                    xa_air_blk_term(fblk),
                                    xa_air_blk_attrs(fblk)
                                );
                                let b1 = xa_air_r2_apply_edits(
                                    blks,
                                    0,
                                    nb,
                                    map_put(map_put(map_put(HashMap::new(), 0, nb0), tid, ntblk), fid, nfblk),
                                    None
                                );
                                let b2 = xa_air_r4sb0_sub_subset(b1, 0, nb, tset, vren, None);
                                xa_air_opt_rebuild_fn(fn_, b2)
                            }
                        }
                    }
                }
            }
        }
    }
}

// local
fn xa_air_r4d2_drop_nth(xs: Val, k: i64, i: i64, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if (i == k) {
        xa_air_r4d2_drop_nth(tail(xs), k, al_wrap((i + 1)), acc)
    } else {
        xa_air_r4d2_drop_nth(tail(xs), k, al_wrap((i + 1)), cons(head(xs), acc))
    }
}

// local
fn xa_air_r4d2_find_sub_k(iv: Vec<Val>, i: i64, n: i64, l0_nm: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(iv, i);
        let d = xa_air_r4_one_dst(ins);
        let as_ = xa_air_inst_args(ins);
        if ((!d.is_none()) &&
            (xa_air_inst_op(ins).to_string() == "l.sub") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, as_)) == l0_nm) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_))))) &&
            (xa_air_v_op_arg1(nth(1, as_)) > 0)) {
            cons(d, xa_air_v_op_arg1(nth(1, as_)))
        } else {
            xa_air_r4d2_find_sub_k(iv, al_wrap((i + 1)), n, l0_nm)
        }
    }
}

/// Find single backedge block jumping to `hnm` passing `(l.fix.word (l.sub l0-nm step))` at `pidx`.
// local
fn xa_air_r4d2_find_backedge(blocks: Vec<Val>, b: i64, nb: i64, hnm: Val, pidx: i64, l0_nm: Val, step: i64, found: Val) -> Val {
    if (b >= nb) {
        found
    } else {
        let blk = al_vec_ref(blocks, b);
        let tm = xa_air_blk_term(blk);
        if ((!tm.is_none()) && (xa_air_term_op(tm).to_string() == "jump")) {
            let bref = head(xa_air_term_args(tm));
            if (!(xa_air_v_op_arg1(bref).to_string() == hnm)) {
                xa_air_r4d2_find_backedge(blocks, al_wrap((b + 1)), nb, hnm, pidx, l0_nm, step, found)
            } else if (!found.is_none()) {
                sym("multi")
            } else {
                let bargs = xa_air_v_op_arg2(bref);
                let iv = xa_air_blk_insts(blk);
                let ak = (if (pidx < xa_list_len(bargs)) { nth(pidx, bargs) } else { None });
                let ok = if (!ak.is_none()) {
                    if al_eq(xa_air_v_op_tag(ak), sym("var")) {
                        xa_air_r4d2_is_fix_sub_p(iv, xa_air_v_op_arg1(ak), l0_nm, step)
                    } else {
                        None
                    }
                } else {
                    None
                };
                if al_truthy(&(ok)) {
                    xa_air_r4d2_find_backedge(blocks, al_wrap((b + 1)), nb, hnm, pidx, l0_nm, step, cons(b, bargs))
                } else {
                    sym("multi")
                }
            }
        } else {
            xa_air_r4d2_find_backedge(blocks, al_wrap((b + 1)), nb, hnm, pidx, l0_nm, step, found)
        }
    }
}

// local
fn xa_air_r4d2_is_fix_sub_p(iv: Vec<Val>, vnm: Val, l0_nm: Val, step: i64) -> Val {
    let def_m = xa_air_r4d2_iv_defs(iv, 0, iv.len(), HashMap::new());
    let fi = def_m.get(vnm);
    if ((!fi.is_none()) &&
        (xa_air_inst_op(fi).to_string() == "l.fix.word") &&
        (xa_list_len(xa_air_inst_args(fi)) == 1) &&
        al_eq(xa_air_v_op_tag(head(xa_air_inst_args(fi))), sym("var"))) {
        let si = def_m.get(xa_air_v_op_arg1(head(xa_air_inst_args(fi))));
        (
            (!si.is_none()) &&
            (
                (xa_air_inst_op(si).to_string() == "l.sub") &&
                (
                    (xa_list_len(xa_air_inst_args(si)) == 2) &&
                    (
                        al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(si))), sym("var")) &&
                        (
                            (xa_air_v_op_arg1(nth(0, xa_air_inst_args(si))) == l0_nm) &&
                            (
                                al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(si))), sym("imm-i")) &&
                                (xa_air_v_op_arg1(nth(1, xa_air_inst_args(si))) == step)
                            )
                        )
                    )
                )
            )
        )
    } else {
        None
    }
}

// local
fn xa_air_r4d2_iv_defs(iv: Vec<Val>, i: i64, n: i64, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        let ins = al_vec_ref(iv, i);
        let d = xa_air_r4_one_dst(ins);
        xa_air_r4d2_iv_defs(iv, al_wrap((i + 1)), n, (if d.is_none() { m } else { map_put(m, d, ins) }))
    }
}

/// Verify `jargs` matches `dsts` in exact 1-to-1 order (`(var d0) ... (var d_{k-1})`).
// local
fn xa_air_r4d2_args_match_dsts(dsts: Val, jargs: Val) -> Val {
    if (dsts.is_none() && jargs.is_none()) {
        true
    } else if (dsts.is_none() || jargs.is_none()) {
        None
    } else if (al_eq(xa_air_v_op_tag(head(jargs)), sym("var")) &&
        (xa_air_v_op_arg1(head(jargs)) == xa_air_v_dst_name(head(dsts)))) {
        xa_air_r4d2_args_match_dsts(tail(dsts), tail(jargs))
    } else {
        None
    }
}

/// Verify none of `dsts` escape `sid` (only used inside `sid`'s `(jump cont d0 ...)` so cloning `cins` keeps SSA dominance).
// local
fn xa_air_r4d2_dsts_local_p(dsts: Val, blocks: Vec<Val>, nb: i64, sid: i64) -> Val {
    if dsts.is_none() {
        true
    } else if al_truthy(&(xa_air_r4jp_uses_outside_p(blocks, 0, nb, sid, HashMap::new(), xa_air_v_dst_name(head(dsts))))) {
        None
    } else {
        xa_air_r4d2_dsts_local_p(tail(dsts), blocks, nb, sid)
    }
}

/// Strictly validate `rec_blk` -> `(br (l.eq lsub K) peeled slow)` where `slow` has sole pred `rec_blk`, 0 params,
/// 1 inst `cins = (call fname ... (l.fix.word lsub) ...)` and `(jump cont d0 ... d_{nrets-1})` with all `d_i` local to `slow`.
// local
fn xa_air_r4d2_match_slow(rblk: Val, rec_id: i64, blocks: Vec<Val>, nb: i64, bi: Val, preds_m: Val, fname: Val, np: i64, nrets: i64, pidx: i64, lsub_nm: Val, kval: i64) -> Val {
    let riv = xa_air_blk_insts(rblk);
    let rtm = xa_air_blk_term(rblk);
    let rdefs = xa_air_r4d2_iv_defs(riv, 0, riv.len(), HashMap::new());
    if (rtm.is_none() ||
        (!(xa_air_term_op(rtm).to_string() == "br")) ||
        (!xa_air_term_attrs(rtm).is_none())) {
        None
    } else {
        let tas = xa_air_term_args(rtm);
        let ci = if ((xa_list_len(tas) >= 3) && al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var"))) {
            rdefs.get(xa_air_v_op_arg1(nth(0, tas)))
        } else {
            None
        };
        let cas = if ((!ci.is_none()) && (xa_air_inst_op(ci).to_string() == "l.eq")) {
            xa_air_inst_args(ci)
        } else {
            None
        };
        let c_ok = (
            (xa_list_len(cas) == 2) &&
            (
                al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var")) &&
                (
                    (xa_air_v_op_arg1(nth(0, cas)) == lsub_nm) &&
                    (
                        al_eq(xa_air_v_op_tag(nth(1, cas)), sym("imm-i")) &&
                        (
                            (xa_air_v_op_arg1(nth(1, cas)) == kval) &&
                            (
                                al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) &&
                                (
                                    (xa_air_v_op_arg2(nth(1, tas))).is_none() &&
                                    (
                                        al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")) &&
                                        (xa_air_v_op_arg2(nth(2, tas))).is_none()
                                    )
                                )
                            )
                        )
                    )
                )
            )
        );
        let sid = (if al_truthy(&(c_ok)) { bi.get((xa_air_v_op_arg1(nth(2, tas))).to_string()) } else { None });
        if (sid.is_none() || (!(preds_m.get(sid) == vec![rec_id]))) {
            None
        } else {
            let sblk = al_vec_ref(blocks, sid);
            let siv = xa_air_blk_insts(sblk);
            let stm = xa_air_blk_term(sblk);
            if (pairp(xa_air_blk_params(sblk)) ||
                (!(siv.len() == 1)) ||
                stm.is_none() ||
                (!(xa_air_term_op(stm).to_string() == "jump")) ||
                (!xa_air_term_attrs(stm).is_none())) {
                None
            } else {
                let cins = siv[0];
                let as_ = xa_air_inst_args(cins);
                let jref = head(xa_air_term_args(stm));
                let cargs = (if pairp(as_) { tail(as_) } else { None });
                let ak = (if (pidx < xa_list_len(cargs)) { nth(pidx, cargs) } else { None });
                let fwi = if ((!ak.is_none()) && al_eq(xa_air_v_op_tag(ak), sym("var"))) {
                    rdefs.get(xa_air_v_op_arg1(ak))
                } else {
                    None
                };
                let ak_ok = (
                    (!fwi.is_none()) &&
                    (
                        (xa_air_inst_op(fwi).to_string() == "l.fix.word") &&
                        (
                            (xa_list_len(xa_air_inst_args(fwi)) == 1) &&
                            (
                                al_eq(xa_air_v_op_tag(head(xa_air_inst_args(fwi))), sym("var")) &&
                                (xa_air_v_op_arg1(head(xa_air_inst_args(fwi))) == lsub_nm)
                            )
                        )
                    )
                );
                if (al_truthy(&(ak_ok)) &&
                    (xa_air_inst_op(cins).to_string() == "call") &&
                    (xa_list_len(xa_air_inst_dsts(cins)) == nrets) &&
                    al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) &&
                    (xa_air_v_op_arg1(head(as_)).to_string() == fname) &&
                    (xa_list_len(cargs) == np) &&
                    xa_air_inst_facts(cins).is_none() &&
                    al_truthy(&(xa_air_r4d2_args_match_dsts(xa_air_inst_dsts(cins), xa_air_v_op_arg2(jref)))) &&
                    al_truthy(&(xa_air_r4d2_dsts_local_p(xa_air_inst_dsts(cins), blocks, nb, sid)))) {
                    vec![sid, cins, jref]
                } else {
                    None
                }
            }
        }
    }
}

/// Rebuild raw-mv `abi` attr with parameter `pidx` dropped (7 -> 6 params so 100% fits in SysV registers!).
// local
fn xa_air_r4d2_drop_abi_param(attrs: Val, pidx: i64, acc: Val) -> Val {
    if attrs.is_none() {
        reverse(acc)
    } else {
        let a = head(attrs);
        if (pairp(a) && (head(a).to_string() == "abi") && pairp(tail(a)) && pairp(head(tail(a)))) {
            let spec = head(tail(a));
            let tag = nth(0, spec);
            let ps = nth(1, spec);
            let rs = nth(2, spec);
            let ps1 = if (pairp(ps) && (head(ps).to_string() == "params")) {
                cons(head(ps), xa_air_r4d2_drop_nth(tail(ps), pidx, 0, None))
            } else {
                ps
            };
            xa_air_r4d2_drop_abi_param(tail(attrs), pidx, cons(vec!["abi", vec![tag, ps1, rs]], acc))
        } else {
            xa_air_r4d2_drop_abi_param(tail(attrs), pidx, cons(a, acc))
        }
    }
}

/// Check whether `fn` qualifies for 6-arg constant-step specialization (`F__r4d2` & `F__r4d3`).
// local
fn xa_air_r4d2_match(fn_: Val, fn_names: Val) -> Val {
    let at = xa_air_fn_attrs(fn_);
    let fname = xa_air_fn_name(fn_).to_string();
    let ps = xa_air_fn_params(fn_);
    let np = xa_list_len(ps);
    let nrets = xa_list_len(xa_air_fn_rets(fn_));
    if ((!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) ||
        (!(al_truthy(&(xa_air_v_has_attr_p(at, "raw-mv"))))) ||
        al_truthy(&(xa_air_v_has_attr_p(at, "opt-size"))) ||
        al_truthy(&(xa_air_v_has_attr_p(at, "wproof-body"))) ||
        al_truthy(&(xa_air_v_has_attr_p(at, "ffi-export"))) ||
        (!(al_truthy(&(xa_air_v_has_attr_p(at, "closed-world"))) ||
            al_truthy(&(xa_air_v_has_attr_p(at, "mod-local"))))) ||
        (!(np == 7)) ||
        (nrets < 2) ||
        fn_names.contains_key(concat(fname, "__r4d2")) ||
        fn_names.contains_key(concat(fname, "__r4d3"))) {
        None
    } else {
        let blocks = xa_air_fn_blocks(fn_);
        let nb = blocks.len();
        let bi = xa_air_fn_blkidx(fn_);
        if ((nb < 6) || (!(al_truthy(&(xa_air_r4_no_reg_p(blocks, 0, nb)))))) {
            None
        } else {
            let pri = xa_air_opt_blks_pri(blocks, bi);
            let preds_m = nth(0, pri);
            let rpo = nth(1, pri);
            if (!(xa_list_len(rpo) == nb)) {
                None
            } else {
                let it = xa_air_dbp_inst_tgts_blks(blocks, 0, nb, HashMap::new());
                let spec = xa_air_r4ml_match_entry(fn_, blocks, bi, it);
                if spec.is_none() {
                    None
                } else {
                    let pidx = nth(0, spec);
                    let kval = nth(1, spec);
                    let base_id = nth(2, spec);
                    let rec_id = nth(3, spec);
                    let bset = nth(4, spec);
                    let l0_nm = nth(5, spec);
                    let b0 = blocks[0];
                    let iv0 = xa_air_blk_insts(b0);
                    let pknm = xa_air_v_param_name(nth(pidx, ps));
                    let rblk = al_vec_ref(blocks, rec_id);
                    let riv = xa_air_blk_insts(rblk);
                    let sub = xa_air_r4d2_find_sub_k(riv, 0, riv.len(), l0_nm);
                    if (sub.is_none() ||
                        (!(iv0.len() == 2)) ||
                        al_truthy(&(xa_air_r4jp_iv_uses(iv0, 1, 2, pknm))) ||
                        al_truthy(&(xa_air_r4jp_uses_outside_p(blocks, 0, nb, 0, HashMap::new(), pknm)))) {
                        None
                    } else {
                        let lsub_nm = head(sub);
                        let step = tail(sub);
                        let k2 = (kval + step);
                        let s2 = (step * 2);
                        let k3 = (kval + s2);
                        let k_ok = if al_truthy(&(xa_air_s3_fixnum_p(kval))) {
                            if al_truthy(&(xa_air_s3_fixnum_p(step))) {
                                if al_truthy(&(xa_air_s3_fixnum_p(k2))) {
                                    if al_truthy(&(xa_air_s3_fixnum_p(s2))) {
                                        if al_truthy(&(xa_air_s3_fixnum_p(k3))) {
                                            (((kval & 7) == 0) && ((step & 7) == 0))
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
                        let be = if al_truthy(&(k_ok)) {
                            xa_air_r4d2_find_backedge(blocks, 1, nb, xa_air_blk_name(b0).to_string(), pidx, l0_nm, step, None)
                        } else {
                            None
                        };
                        let be_ok = if (!be.is_none()) {
                            if (!(al_eq(be, sym("multi")))) {
                                if (preds_m.get(0) == vec![head(be)]) {
                                    if (!it.contains_key(xa_air_blk_name(b0).to_string())) {
                                        xa_air_r2u_facts_clean_p(
                                            fn_,
                                            blocks,
                                            xa_air_r4jt_pnames(xa_air_blk_params(b0), map_put(HashMap::new(), l0_nm, true))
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
                        let sl = if al_truthy(&(be_ok)) {
                            xa_air_r4d2_match_slow(rblk, rec_id, blocks, nb, bi, preds_m, fname, np, nrets, pidx, lsub_nm, kval)
                        } else {
                            None
                        };
                        if (sl.is_none() || it.contains_key((xa_air_blk_name(al_vec_ref(blocks, nth(0, sl)))).to_string())) {
                            None
                        } else {
                            vec![pidx, kval, step, base_id, rec_id, bset, l0_nm, lsub_nm, be, sl]
                        }
                    }
                }
            }
        }
    }
}

/// Build `F__r4d2` (`p_k = K + step`, 6 params, 0 calls, 0 loops) or `F__r4d3` (`K + 2*step`, 6 params, calls `F__r4d2`).
// local
fn xa_air_r4d2_build_spec(fn_: Val, spec: Val, sname: Val, kconst: i64, next_call_nm: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    let vt = xa_air_fn_valtbl(fn_);
    let bi = xa_air_fn_blkidx(fn_);
    let pidx = nth(0, spec);
    let kval = nth(1, spec);
    let base_id = nth(3, spec);
    let bset = nth(5, spec);
    let l0_nm = nth(6, spec);
    let be = nth(8, spec);
    let be_id = head(be);
    let be_args = tail(be);
    let sl = nth(9, spec);
    let sl_id = nth(0, sl);
    let sl_ins = nth(1, sl);
    let b0 = blocks[0];
    let ps0 = xa_air_blk_params(b0);
    let ps6 = xa_air_r4d2_drop_nth(ps0, pidx, 0, None);
    let fn_at6 = xa_air_r4d2_drop_abi_param(xa_air_fn_attrs(fn_), pidx, None);
    let k_ins = xa_air_mk_inst(
        vec![vec![l0_nm, "i64"]],
        "l.add",
        vec![vec![sym("imm-i"), kconst], vec![sym("imm-i"), 0]],
        None,
        None,
        None
    );
    let i1_b0 = xa_air_blk_insts(b0)[1];
    let nb0 = xa_air_mk_blk(
        0,
        xa_air_blk_name(b0),
        ps6,
        xa_air_list_to_vec(vec![k_ins, i1_b0]),
        xa_air_blk_term(b0),
        xa_air_r2u_strip_lh(xa_air_blk_attrs(b0), None)
    );
    let be_blk = al_vec_ref(blocks, be_id);
    let be6 = xa_air_r4d2_drop_nth(be_args, pidx, 0, None);
    if (!next_call_nm.is_none()) {
        let sl_args6 = xa_air_r4d2_drop_nth(tail(xa_air_inst_args(sl_ins)), pidx, 0, None);
        let sl_at6 = xa_air_r4d2_drop_abi_param(xa_air_inst_attrs(sl_ins), pidx, None);
        let sl_ins6 = xa_air_mk_inst(
            xa_air_inst_dsts(sl_ins),
            "call",
            cons(vec![sym("imm-sym"), next_call_nm], sl_args6),
            None,
            xa_air_inst_src(sl_ins),
            sl_at6
        );
        let nsl = xa_air_mk_blk(
            sl_id,
            xa_air_blk_name(al_vec_ref(blocks, sl_id)),
            None,
            xa_air_list_to_vec(vec![sl_ins6]),
            xa_air_blk_term(al_vec_ref(blocks, sl_id)),
            None
        );
        let be_tc = xa_air_mk_term("tailcall", cons(vec![sym("imm-sym"), next_call_nm], be6), None, sl_at6);
        let nbe = xa_air_mk_blk(
            be_id,
            xa_air_blk_name(be_blk),
            xa_air_blk_params(be_blk),
            xa_air_blk_insts(be_blk),
            be_tc,
            xa_air_blk_attrs(be_blk)
        );
        let b1 = xa_air_r2_apply_edits(
            blocks,
            0,
            nb,
            map_put(map_put(map_put(HashMap::new(), 0, nb0), sl_id, nsl), be_id, nbe),
            None
        );
        let sfn = xa_air_mk_fn(
            sname,
            ps6,
            xa_air_fn_rets(fn_),
            xa_air_fn_effects(fn_),
            xa_air_fn_caps(fn_),
            b1,
            HashMap::new(),
            None,
            HashMap::new(),
            fn_at6
        );
        xa_air_opt_l_fn_core(xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(sfn, b1)))
    } else {
        let bbids = map_keys(bset);
        let ds = xa_air_r2eq_dset(bbids, blocks, HashMap::new(), HashMap::new());
        let dset = head(ds);
        let bset_n = tail(ds);
        let sfx = xa_air_r2_pick_sfx("_r4d2", map_keys(dset), map_keys(bset_n), vt, bi, 0);
        let vren = xa_air_r2u_build_vren(map_keys(dset), sfx, HashMap::new());
        let pmap0 = xa_air_r2j_bind_params(ps6, be6, HashMap::new());
        let pmap = map_put(pmap0, l0_nm, vec![sym("imm-i"), kval]);
        let clones = xa_air_r4d2_clone_base(bbids, blocks, vren, bset_n, sfx, pmap, None);
        let nbe = xa_air_mk_blk(
            be_id,
            xa_air_blk_name(be_blk),
            xa_air_blk_params(be_blk),
            xa_air_blk_insts(be_blk),
            xa_air_mk_term(
                "jump",
                vec![vec![sym("blk-ref"), concat((xa_air_blk_name(al_vec_ref(blocks, base_id))).to_string(), sfx), None]],
                None,
                None
            ),
            xa_air_blk_attrs(be_blk)
        );
        let b1 = xa_air_r2_apply_edits(blocks, 0, nb, map_put(map_put(HashMap::new(), 0, nb0), be_id, nbe), None);
        let b2 = xa_air_opt_l_append_blks(b1, 0, nb, clones, None);
        let sfn = xa_air_mk_fn(
            sname,
            ps6,
            xa_air_fn_rets(fn_),
            xa_air_fn_effects(fn_),
            xa_air_fn_caps(fn_),
            b2,
            HashMap::new(),
            None,
            HashMap::new(),
            fn_at6
        );
        xa_air_opt_l_fn_core(xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(sfn, b2)))
    }
}

// local
fn xa_air_r4d2_clone_base(bbids: Val, blocks: Vec<Val>, vren: Val, bset_n: Val, sfx: Val, pmap: Val, acc: Val) -> Val {
    if bbids.is_none() {
        reverse(acc)
    } else {
        let b = head(bbids);
        let blk = al_vec_ref(blocks, b);
        let bnm = concat(xa_air_blk_name(blk).to_string(), sfx);
        let ps1 = xa_air_r4ml_ren_params(xa_air_blk_params(blk), vren, None);
        let iv0 = xa_air_r2u_ren_insts(
            xa_air_blk_insts(blk),
            0,
            xa_air_blk_insts(blk).len(),
            vren,
            bset_n,
            "",
            "",
            sfx,
            None
        );
        let iv1 = xa_air_r2rl_sub_insts(iv0, pmap);
        let tm = xa_air_blk_term(blk);
        let targs1 = xa_air_opt_subst_ops(
            xa_air_r2u_ren_ops(xa_air_term_args(tm), vren, bset_n, "", "", sfx, None),
            pmap,
            None
        );
        let tm1 = xa_air_mk_term(xa_air_term_op(tm), targs1, xa_air_term_src(tm), xa_air_term_attrs(tm));
        xa_air_r4d2_clone_base(tail(bbids), blocks, vren, bset_n, sfx, pmap, cons(xa_air_mk_blk(-1, bnm, ps1, iv1, tm1, xa_air_r2u_strip_lh(xa_air_blk_attrs(blk), None)), acc))
    }
}

/// Dispatch `sl_blk` in original `F`: `lsub == K+step -> F__r4d2`, `lsub == K+2*step -> F__r4d3`, else `F`!
// local
fn xa_air_r4d2_patch_orig(fn_: Val, spec: Val, d2nm: Val, d3nm: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    let vt = xa_air_fn_valtbl(fn_);
    let bi = xa_air_fn_blkidx(fn_);
    let pidx = nth(0, spec);
    let kval = nth(1, spec);
    let step = nth(2, spec);
    let lsub_nm = nth(7, spec);
    let sl = nth(9, spec);
    let sl_id = nth(0, sl);
    let sl_ins = nth(1, sl);
    let sl_jref = nth(2, sl);
    let sl_blk = al_vec_ref(blocks, sl_id);
    let args6 = xa_air_r4d2_drop_nth(tail(xa_air_inst_args(sl_ins)), pidx, 0, None);
    let at6 = xa_air_r4d2_drop_abi_param(xa_air_inst_attrs(sl_ins), pidx, None);
    let c2nm = xa_air_opt_loop_fresh_blk("_r4d2c_", "", 0, vt, HashMap::new());
    let c3nm = xa_air_opt_loop_fresh_blk("_r4d3c_", "", 0, vt, map_put(HashMap::new(), c2nm, true));
    let fd2 = xa_air_r4ml_mk_fresh_dsts(xa_air_inst_dsts(sl_ins), vt, map_put(map_put(HashMap::new(), c2nm, true), c3nm, true), 10, None, None);
    let fd3 = xa_air_r4ml_mk_fresh_dsts(xa_air_inst_dsts(sl_ins), vt, nth(2, fd2), 20, None, None);
    let b2nm = xa_air_opt_loop_fresh_blk("r4d2_c_", "", 0, bi, HashMap::new());
    let b3chk = xa_air_opt_loop_fresh_blk("r4d3_k_", "", 0, bi, map_put(HashMap::new(), b2nm, true));
    let b3nm = xa_air_opt_loop_fresh_blk(
        "r4d3_c_",
        "",
        0,
        bi,
        map_put(map_put(HashMap::new(), b2nm, true), b3chk, true)
    );
    let brnm = xa_air_opt_loop_fresh_blk(
        "r4d2_r_",
        "",
        0,
        bi,
        map_put(map_put(map_put(HashMap::new(), b2nm, true), b3chk, true), b3nm, true)
    );
    let cnm = xa_air_v_op_arg1(sl_jref).to_string();
    let nsl = xa_air_mk_blk(
        sl_id,
        xa_air_blk_name(sl_blk),
        None,
        xa_air_list_to_vec(
            vec![
                xa_air_mk_inst(
                    vec![vec![c2nm, "b1"]],
                    "l.eq",
                    vec![vec![sym("var"), lsub_nm], vec![sym("imm-i"), al_wrap((kval + step))]],
                    None,
                    None,
                    None
                )
            ]
        ),
        xa_air_mk_term(
            "br",
            vec![vec![sym("var"), c2nm], vec![sym("blk-ref"), b2nm, None], vec![sym("blk-ref"), b3chk, None]],
            None,
            None
        ),
        None
    );
    let bd2 = xa_air_mk_blk(
        -1,
        b2nm,
        None,
        xa_air_list_to_vec(
            vec![
                xa_air_mk_inst(
                    nth(0, fd2),
                    "call",
                    cons(vec![sym("imm-sym"), d2nm], args6),
                    None,
                    xa_air_inst_src(sl_ins),
                    at6
                )
            ]
        ),
        xa_air_mk_term("jump", vec![vec![sym("blk-ref"), cnm, nth(1, fd2)]], None, None),
        None
    );
    let bk3 = xa_air_mk_blk(
        -1,
        b3chk,
        None,
        xa_air_list_to_vec(
            vec![
                xa_air_mk_inst(
                    vec![vec![c3nm, "b1"]],
                    "l.eq",
                    vec![vec![sym("var"), lsub_nm], vec![sym("imm-i"), al_wrap((kval + al_wrap((step * 2))))]],
                    None,
                    None,
                    None
                )
            ]
        ),
        xa_air_mk_term(
            "br",
            vec![vec![sym("var"), c3nm], vec![sym("blk-ref"), b3nm, None], vec![sym("blk-ref"), brnm, None]],
            None,
            None
        ),
        None
    );
    let bd3 = xa_air_mk_blk(
        -1,
        b3nm,
        None,
        xa_air_list_to_vec(
            vec![
                xa_air_mk_inst(
                    nth(0, fd3),
                    "call",
                    cons(vec![sym("imm-sym"), d3nm], args6),
                    None,
                    xa_air_inst_src(sl_ins),
                    at6
                )
            ]
        ),
        xa_air_mk_term("jump", vec![vec![sym("blk-ref"), cnm, nth(1, fd3)]], None, None),
        None
    );
    let brec = xa_air_mk_blk(-1, brnm, None, xa_air_blk_insts(sl_blk), xa_air_blk_term(sl_blk), None);
    let b1 = xa_air_r2_apply_edits(blocks, 0, nb, map_put(HashMap::new(), sl_id, nsl), None);
    let b2 = xa_air_opt_l_append_blks(b1, 0, nb, vec![bd2, bk3, bd3, brec], None);
    xa_air_opt_rebuild_fn(fn_, b2)
}

// local
fn xa_air_r4d2_fn_names(fns: Val, m: Val) -> Val {
    if fns.is_none() {
        m
    } else {
        xa_air_r4d2_fn_names(tail(fns), map_put(m, xa_air_fn_name(head(fns)).to_string(), true))
    }
}

// local
fn xa_air_r4d2_mod_loop(fns: Val, fn_names: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else {
        let fn_ = head(fns);
        let spec = xa_air_r4d2_match(fn_, fn_names);
        if spec.is_none() {
            xa_air_r4d2_mod_loop(tail(fns), fn_names, cons(fn_, acc))
        } else {
            let blks = xa_air_fn_blocks(fn_);
            let pknm = xa_air_v_param_name(nth(nth(0, spec), xa_air_fn_params(fn_)));
            if al_truthy(&(xa_air_r4jp_uses_outside_p(blks, 0, blks.len(), 0, HashMap::new(), pknm))) {
                xa_air_r4d2_mod_loop(tail(fns), fn_names, cons(fn_, acc))
            } else {
                let fname = xa_air_fn_name(fn_).to_string();
                let d2nm = concat(fname, "__r4d2");
                let d3nm = concat(fname, "__r4d3");
                let kval = nth(1, spec);
                let step = nth(2, spec);
                let f_d2 = xa_air_opt_r4_split_enum_fn(xa_air_r4d2_build_spec(fn_, spec, d2nm, al_wrap((kval + step)), None));
                let f_d3 = xa_air_r4d2_build_spec(fn_, spec, d3nm, al_wrap((kval + al_wrap((step * 2)))), d2nm);
                let fn1 = xa_air_r4d2_patch_orig(fn_, spec, d2nm, d3nm);
                xa_air_r4d2_mod_loop(tail(fns), map_put(map_put(fn_names, d2nm, true), d3nm, true), cons(f_d3, cons(f_d2, cons(fn1, acc))))
            }
        }
    }
}

pub fn xa_air_opt_r4_spec_rec_d2_fns(fns: Val) -> Val {
    xa_air_r4d2_mod_loop(fns, xa_air_r4d2_fn_names(fns, HashMap::new()), None)
}

// local
fn xa_air_r4sd_store_p(ins: Val) -> Val {
    let op = xa_air_inst_op(ins).to_string();
    (
        (op == "l.store") ||
        (
            (op == "l.storex") ||
            (
                (op == "v.store") ||
                (
                    (op == "call") ||
                    (
                        (op == "call.u") ||
                        (
                            (op == "call.ind") ||
                            (
                                (op == "call.rt") ||
                                ((op == "l.alloc") || ((op == "l.gc.wb") || ((op == "l.atomic.cas") || (op == "l.atomic.rmw"))))
                            )
                        )
                    )
                )
            )
        )
    )
}

// local
fn xa_air_r4ss_neg_cmp_op(op: String) -> Val {
    if (op == "l.ge") {
        "l.lt"
    } else if (op == "l.lt") {
        "l.ge"
    } else if (op == "l.gt") {
        "l.le"
    } else if (op == "l.le") {
        "l.gt"
    } else if (op == "l.eq") {
        "l.ne"
    } else if (op == "l.ne") {
        "l.eq"
    } else if (op == "l.uge") {
        "l.ult"
    } else if (op == "l.ult") {
        "l.uge"
    } else if (op == "l.ugt") {
        "l.ule"
    } else if (op == "l.ule") {
        "l.ugt"
    } else {
        ""
    }
}

// local
fn xa_air_r4ss_op_key(op: Val) -> Val {
    let tg = xa_air_v_op_tag(op);
    if al_eq(tg, sym("var")) {
        let s = xa_air_v_op_arg1(op).to_string();
        concat("v", concat(s.len().to_string(), concat(":", s)))
    } else if al_eq(tg, sym("imm-i")) {
        concat("i:", xa_air_v_op_arg1(op).to_string())
    } else {
        ""
    }
}

// local
fn xa_air_r4ss_cmp_key(op: String, a: Val, b: Val) -> Val {
    let ka = xa_air_r4ss_op_key(a);
    let kb = xa_air_r4ss_op_key(b);
    if ((ka == "") || (kb == "")) {
        ""
    } else {
        concat(op, concat("|", concat(ka, concat("|", kb))))
    }
}

// local
fn xa_air_r4ss_sel_key(dty: String, c: Val, a: Val, b: Val) -> Val {
    let kc = xa_air_r4ss_op_key(c);
    let ka = xa_air_r4ss_op_key(a);
    let kb = xa_air_r4ss_op_key(b);
    if ((kc == "") || (ka == "") || (kb == "")) {
        ""
    } else {
        concat(dty, concat("|", concat(kc, concat("|", concat(ka, concat("|", kb))))))
    }
}

/// Collect block-level `def-blk`, `cmp-m` (integer compares only!), `sel-m`, `ldx-m` (unattributed `i32` loads on
/// writable `i32-vec` params), and `tm` (ONLY exact width-preserving `l.sext i64 (i32)` and `l.trunc i32 (i64)`!).
// local
fn xa_air_r4ss_int_op_p(op: Val, vt: Val) -> Val {
    let tg = xa_air_v_op_tag(op);
    if al_eq(tg, sym("imm-i")) {
        true
    } else if al_eq(tg, sym("var")) {
        let ty = (xa_air_v_op_type(op, vt)).to_string();
        ((ty == "i64") || ((ty == "i32") || ((ty == "i16") || (ty == "i8"))))
    } else {
        None
    }
}

// local
fn xa_air_r4ss_scan_inst(fn_: Val, vt: Val, iv: Vec<Val>, i: i64, n: i64, b: i64, db: Val, cm: Val, sm: Val, lm: Val, tm: Val) -> Val {
    if (i >= n) {
        vec![db, cm, sm, lm, tm]
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let d = xa_air_r4_one_dst(ins);
        if d.is_none() {
            xa_air_r4ss_scan_inst(fn_, vt, iv, al_wrap((i + 1)), n, b, db, cm, sm, lm, tm)
        } else {
            let db1 = map_put(db, d, b);
            let cm1 = if ((!(xa_air_r4ss_neg_cmp_op(op) == "")) &&
                    (xa_list_len(as_) == 2) &&
                    al_truthy(&(xa_air_r4ss_int_op_p(nth(0, as_), vt))) &&
                    al_truthy(&(xa_air_r4ss_int_op_p(nth(1, as_), vt)))) {
                map_put(cm, d, vec![op, nth(0, as_), nth(1, as_)])
            } else {
                cm
            };
            let sm1 = if ((op == "l.select") && (xa_list_len(as_) == 3) && xa_air_inst_facts(ins).is_none()) {
                map_put(sm, d, vec![nth(0, as_), nth(1, as_), nth(2, as_)])
            } else {
                sm
            };
            let lm1 = if ((op == "l.loadx") &&
                    xa_air_inst_attrs(ins).is_none() &&
                    (xa_list_len(as_) == 5) &&
                    al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
                    ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "i32") &&
                    al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
                    al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var")) &&
                    al_eq(xa_air_v_op_tag(nth(3, as_)), sym("imm-i")) &&
                    al_eq(xa_air_v_op_tag(nth(4, as_)), sym("imm-i")) &&
                    al_truthy(&(head(xa_air_r4_param_i32vec_info(xa_air_fn_params(fn_), xa_air_v_op_arg1(nth(1, as_))))))) {
                {
                    let kb = xa_air_r4ss_op_key(nth(1, as_));
                    let ki = xa_air_r4ss_op_key(nth(2, as_));
                    map_put(lm, d, vec![
                        b,
                        xa_air_v_op_arg1(nth(1, as_)),
                        concat(kb, concat("|", concat(ki, concat("|", concat((xa_air_v_op_arg1(nth(3, as_))).to_string(), concat("|", (xa_air_v_op_arg1(nth(4, as_))).to_string()))))))
                    ])
                }
            } else {
                lm
            };
            let tm1 = (if ((op == "l.sext") &&
                (xa_list_len(as_) == 2) &&
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
                ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "i64") &&
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
                ((xa_air_v_op_type(nth(1, as_), vt)).to_string() == "i32")) { map_put(tm, d, cons(sym("sx64"), xa_air_v_op_arg1(nth(1, as_)))) } else { (if ((op == "l.trunc") &&
                (xa_list_len(as_) == 2) &&
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
                ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "i32") &&
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
                ((xa_air_v_op_type(nth(1, as_), vt)).to_string() == "i64")) { map_put(tm, d, cons(sym("tr32"), xa_air_v_op_arg1(nth(1, as_)))) } else { tm }) });
            xa_air_r4ss_scan_inst(fn_, vt, iv, al_wrap((i + 1)), n, b, db1, cm1, sm1, lm1, tm1)
        }
    }
}

// local
fn xa_air_r4ss_scan_blks(fn_: Val, vt: Val, blocks: Vec<Val>, b: i64, nb: i64, db: Val, cm: Val, sm: Val, lm: Val, tm: Val) -> Val {
    if (b >= nb) {
        vec![db, cm, sm, lm, tm]
    } else {
        let iv = xa_air_blk_insts(al_vec_ref(blocks, b));
        let r = xa_air_r4ss_scan_inst(fn_, vt, iv, 0, iv.len(), b, db, cm, sm, lm, tm);
        xa_air_r4ss_scan_blks(fn_, vt, blocks, al_wrap((b + 1)), nb, nth(0, r), nth(1, r), nth(2, r), nth(3, r), nth(4, r))
    }
}

// local
fn xa_air_r4ss_blk_writes_p(iv: Vec<Val>, i: i64, n: i64) -> Val {
    if (i >= n) {
        None
    } else if al_truthy(&(xa_air_r4sd_store_p(al_vec_ref(iv, i)))) {
        true
    } else {
        xa_air_r4ss_blk_writes_p(iv, al_wrap((i + 1)), n)
    }
}

/// True when no instruction in `iv[lo .. hi - 1]` writes memory or calls.
// local
fn xa_air_r4ss_range_clean_p(iv: Vec<Val>, lo: i64, hi: i64) -> Val {
    if (lo >= hi) {
        true
    } else if al_truthy(&(xa_air_r4sd_store_p(al_vec_ref(iv, lo)))) {
        None
    } else {
        xa_air_r4ss_range_clean_p(iv, al_wrap((lo + 1)), hi)
    }
}

/// Reverse-BFS from `preds[cur]` back to `ld-b`, ensuring zero writes/calls occur on any path `(ld-b -> ... -> cur)`.
// local
fn xa_air_r4ss_paths_clean_p(wl: Val, ld_b: i64, blocks: Vec<Val>, preds_m: Val, seen: Val, fuel: i64) -> Val {
    if wl.is_none() {
        true
    } else if (fuel <= 0) {
        None
    } else {
        let b = head(wl);
        if ((b == ld_b) || seen.contains_key(b)) {
            xa_air_r4ss_paths_clean_p(tail(wl), ld_b, blocks, preds_m, seen, fuel)
        } else if al_truthy(&(xa_air_r4ss_blk_writes_p(xa_air_blk_insts(al_vec_ref(blocks, b)), 0, (xa_air_blk_insts(al_vec_ref(blocks, b))).len()))) {
            None
        } else {
            let ps = preds_m.get(b);
            if ps.is_none() {
                None
            } else {
                xa_air_r4ss_paths_clean_p(xa_rev_prepend(ps, tail(wl)), ld_b, blocks, preds_m, map_put(seen, b, true), al_wrap((fuel - 1)))
            }
        }
    }
}

/// Resolve ONLY direct `ld` or exact identity `(l.trunc i32 (l.sext i64 ld))` back to `lm` entry.
// local
fn xa_air_r4ss_ld_of(v: Val, lm: Val, tm: Val) -> Val {
    if lm.contains_key(v) {
        lm.get(v)
    } else if (tm.contains_key(v) && al_eq(head(tm.get(v)), sym("tr32"))) {
        let s = tm.get(tail(tm.get(v)));
        if ((!s.is_none()) && al_eq(head(s), sym("sx64")) && lm.contains_key(tail(s))) {
            lm.get(tail(s))
        } else {
            None
        }
    } else {
        None
    }
}

/// Walk block `b` in RPO order: fold negated-cond nested selects, CSE dominating selects, drop redundant same-val `l.storex`.
// local
fn xa_air_r4ss_rw_insts(iv: Vec<Val>, i: i64, n: i64, b: i64, blocks: Vec<Val>, preds_m: Val, idom: Val, nb: i64, cm: Val, sm: Val, lm: Val, tm: Val, sel_dom: Val, sub_m: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        vec![(if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { iv }), sel_dom, sub_m, chg]
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let d = xa_air_r4_one_dst(ins);
        if ((op == "l.storex") &&
            xa_air_inst_attrs(ins).is_none() &&
            (xa_list_len(as_) == 6) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
            ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "i32") &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(3, as_)), sym("imm-i")) &&
            al_eq(xa_air_v_op_tag(nth(4, as_)), sym("imm-i")) &&
            al_eq(xa_air_v_op_tag(nth(5, as_)), sym("var"))) {
            let kb = xa_air_r4ss_op_key(nth(1, as_));
            let ki = xa_air_r4ss_op_key(nth(2, as_));
            let skey = concat(kb, concat("|", concat(ki, concat("|", concat((xa_air_v_op_arg1(nth(3, as_))).to_string(), concat("|", (xa_air_v_op_arg1(nth(4, as_))).to_string()))))));
            let ld = xa_air_r4ss_ld_of(xa_air_v_op_arg1(nth(5, as_)), lm, tm);
            let same_p = if (!ld.is_none()) {
                if (nth(2, ld) == skey) {
                    if al_truthy(&(xa_air_r1_dom_p(nth(0, ld), b, idom, nb))) {
                        if (nth(0, ld) == b) {
                            xa_air_r4ss_range_clean_p(iv, 0, i)
                        } else {
                            if al_truthy(&(xa_air_r4ss_range_clean_p(iv, 0, i))) {
                                if al_truthy(&({
                                        let liv = xa_air_blk_insts(al_vec_ref(blocks, nth(0, ld)));
                                        (!(al_truthy(&(xa_air_r4ss_blk_writes_p(liv, 0, liv.len())))))
                                    })) {
                                    xa_air_r4ss_paths_clean_p(preds_m.get(b), nth(0, ld), blocks, preds_m, HashMap::new(), 48)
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
            };
            if al_truthy(&(same_p)) {
                xa_air_r4ss_rw_insts(iv, al_wrap((i + 1)), n, b, blocks, preds_m, idom, nb, cm, sm, lm, tm, sel_dom, sub_m, acc, true)
            } else {
                xa_air_r4ss_rw_insts(iv, al_wrap((i + 1)), n, b, blocks, preds_m, idom, nb, cm, sm, lm, tm, sel_dom, sub_m, cons(ins, acc), chg)
            }
        } else if ((op == "l.select") &&
            (xa_list_len(as_) == 3) &&
            (!d.is_none()) &&
            xa_air_inst_facts(ins).is_none()) {
            let c1 = nth(0, as_);
            let a1 = nth(1, as_);
            let b1 = nth(2, as_);
            let b_sel = (if al_eq(xa_air_v_op_tag(b1), sym("var")) { sm.get(xa_air_v_op_arg1(b1)) } else { None });
            let c1_inf = (if al_eq(xa_air_v_op_tag(c1), sym("var")) { cm.get(xa_air_v_op_arg1(c1)) } else { None });
            let c2_inf = if ((!b_sel.is_none()) && al_eq(xa_air_v_op_tag(nth(0, b_sel)), sym("var"))) {
                cm.get(xa_air_v_op_arg1(nth(0, b_sel)))
            } else {
                None
            };
            let k1 = if (!c1_inf.is_none()) {
                xa_air_r4ss_cmp_key("x", nth(1, c1_inf), nth(2, c1_inf))
            } else {
                ""
            };
            let k2 = if (!c2_inf.is_none()) {
                xa_air_r4ss_cmp_key("x", nth(1, c2_inf), nth(2, c2_inf))
            } else {
                ""
            };
            let neg_hit = (
                (!c1_inf.is_none()) &&
                (
                    (!c2_inf.is_none()) &&
                    ((!(k1 == "")) && ((k1 == k2) && (xa_air_r4ss_neg_cmp_op(nth(0, c1_inf)) == nth(0, c2_inf))))
                )
            );
            let nb1 = (if al_truthy(&(neg_hit)) { nth(1, b_sel) } else { b1 });
            let ins1 = if al_truthy(&(neg_hit)) {
                xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    "l.select",
                    vec![c1, a1, nb1],
                    None,
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins)
                )
            } else {
                ins
            };
            let skey = xa_air_r4ss_sel_key(xa_air_v_dst_type(head(xa_air_inst_dsts(ins))).to_string(), c1, a1, nb1);
            let prev = (if (skey == "") { None } else { sel_dom.get(skey) });
            let cse_hit = (if (!prev.is_none()) { xa_air_r1_dom_p(tail(prev), b, idom, nb) } else { None });
            if al_truthy(&(cse_hit)) {
                xa_air_r4ss_rw_insts(iv, al_wrap((i + 1)), n, b, blocks, preds_m, idom, nb, cm, sm, lm, tm, sel_dom, map_put(sub_m, d, vec![sym("var"), head(prev)]), acc, true)
            } else {
                let sd1 = if ((skey == "") || sel_dom.contains_key(skey)) {
                    sel_dom
                } else {
                    map_put(sel_dom, skey, cons(d, b))
                };
                xa_air_r4ss_rw_insts(iv, al_wrap((i + 1)), n, b, blocks, preds_m, idom, nb, cm, sm, lm, tm, sd1, sub_m, cons(ins1, acc), (if al_truthy(&(chg)) { chg } else { neg_hit }))
            }
        } else {
            xa_air_r4ss_rw_insts(iv, al_wrap((i + 1)), n, b, blocks, preds_m, idom, nb, cm, sm, lm, tm, sel_dom, sub_m, cons(ins, acc), chg)
        }
    }
}

// local
fn xa_air_r4ss_rpo_loop(rpo: Val, blocks: Vec<Val>, preds_m: Val, idom: Val, nb: i64, cm: Val, sm: Val, lm: Val, tm: Val, sel_dom: Val, sub_m: Val, edits: Val, chg: Val) -> Val {
    if rpo.is_none() {
        vec![edits, sub_m, chg]
    } else {
        let b = head(rpo);
        let blk = al_vec_ref(blocks, b);
        let iv = xa_air_blk_insts(blk);
        let r = xa_air_r4ss_rw_insts(iv, 0, iv.len(), b, blocks, preds_m, idom, nb, cm, sm, lm, tm, sel_dom, sub_m, None, None);
        let ed1 = if al_truthy(&(nth(3, r))) {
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
        xa_air_r4ss_rpo_loop(tail(rpo), blocks, preds_m, idom, nb, cm, sm, lm, tm, nth(1, r), nth(2, r), ed1, (if al_truthy(&(chg)) { chg } else { nth(3, r) }))
    }
}

// local
fn xa_air_r4ss_sub_blks(blocks: Vec<Val>, b: i64, nb: i64, sub_m: Val, acc: Val) -> Val {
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
        xa_air_r4ss_sub_blks(blocks, al_wrap((b + 1)), nb, sub_m, cons(
            xa_air_mk_blk(b, xa_air_blk_name(blk), xa_air_blk_params(blk), iv1, tm1, xa_air_blk_attrs(blk)),
            acc
        ))
    }
}

pub fn xa_air_opt_r4_simp_select_store_fn(fn_: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) {
        fn_
    } else {
        let blks = xa_air_fn_blocks(fn_);
        let nb = blks.len();
        if ((nb < 1) || (!(al_truthy(&(xa_air_r4_no_reg_p(blks, 0, nb)))))) {
            fn_
        } else {
            let bi = xa_air_fn_blkidx(fn_);
            let pri = xa_air_opt_blks_pri(blks, bi);
            let preds_m = nth(0, pri);
            let rpo = nth(1, pri);
            let idom = nth(2, pri);
            if (!(xa_list_len(rpo) == nb)) {
                fn_
            } else {
                let sc = xa_air_r4ss_scan_blks(fn_, xa_air_fn_valtbl(fn_), blks, 0, nb, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new());
                let rw = xa_air_r4ss_rpo_loop(rpo, blks, preds_m, idom, nb, nth(1, sc), nth(2, sc), nth(3, sc), nth(4, sc), HashMap::new(), HashMap::new(), HashMap::new(), None);
                if (!(al_truthy(&(nth(2, rw))))) {
                    fn_
                } else {
                    let sub_m = nth(1, rw);
                    if ((sub_m.len() > 0) && (!(al_truthy(&(xa_air_r2u_facts_clean_p(fn_, blks, sub_m)))))) {
                        fn_
                    } else {
                        let b1 = xa_air_r2_apply_edits(blks, 0, nb, nth(0, rw), None);
                        let b2 = (if (sub_m.len() == 0) { b1 } else { xa_air_r4ss_sub_blks(b1, 0, nb, sub_m, None) });
                        xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn_, b2))
                    }
                }
            }
        }
    }
}

/// Collect all blocks in natural loop headed by `hbid` via reverse-walk from backedge preds.
// local
fn xa_air_r4sp_loop_blks(wl: Val, hbid: i64, preds_m: Val, lset: Val) -> Val {
    if wl.is_none() {
        lset
    } else {
        let b = head(wl);
        if (lset.contains_key(b) || (b == hbid)) {
            xa_air_r4sp_loop_blks(tail(wl), hbid, preds_m, map_put(lset, b, true))
        } else {
            xa_air_r4sp_loop_blks(xa_rev_prepend(preds_m.get(b), tail(wl)), hbid, preds_m, map_put(lset, b, true))
        }
    }
}

// local
fn xa_air_r4sp_backedges(ps: Val, hbid: i64, idom: Val, nb: i64, acc: Val) -> Val {
    if ps.is_none() {
        acc
    } else {
        let p = head(ps);
        xa_air_r4sp_backedges(tail(ps), hbid, idom, nb, (if al_truthy(&(xa_air_r1_dom_p(hbid, p, idom, nb))) { cons(p, acc) } else { acc }))
    }
}

// local
fn xa_air_r4sp_preheaders(ps: Val, hbid: i64, idom: Val, nb: i64, acc: Val) -> Val {
    if ps.is_none() {
        acc
    } else {
        let p = head(ps);
        xa_air_r4sp_preheaders(tail(ps), hbid, idom, nb, (if al_truthy(&(xa_air_r1_dom_p(hbid, p, idom, nb))) { acc } else { cons(p, acc) }))
    }
}

/// Verify `hbid` dominates every block in `bids`, and every pred of every `b != hbid` in `bids` stays inside `lset`.
// local
fn xa_air_r4sp_reducible_p(bids: Val, hbid: i64, lset: Val, preds_m: Val, idom: Val, nb: i64) -> Val {
    if bids.is_none() {
        true
    } else {
        let b = head(bids);
        if (al_truthy(&(xa_air_r1_dom_p(hbid, b, idom, nb))) &&
            ((b == hbid) || al_truthy(&(xa_air_r4sp_all_in_lset(preds_m.get(b), lset))))) {
            xa_air_r4sp_reducible_p(tail(bids), hbid, lset, preds_m, idom, nb)
        } else {
            None
        }
    }
}

// local
fn xa_air_r4sp_all_in_lset(ps: Val, lset: Val) -> Val {
    if ps.is_none() {
        true
    } else if lset.contains_key(head(ps)) {
        xa_air_r4sp_all_in_lset(tail(ps), lset)
    } else {
        None
    }
}

/// Strict allowlist of pure non-memory ops allowed inside a scalar-promoted natural loop.
// local
fn xa_air_r4sp_pure_op_p(op: String) -> Val {
    (
        (op == "l.add") ||
        (
            (op == "l.sub") ||
            (
                (op == "l.mul") ||
                (
                    (op == "l.and") ||
                    (
                        (op == "l.or") ||
                        (
                            (op == "l.xor") ||
                            (
                                (op == "l.shl") ||
                                (
                                    (op == "l.shr") ||
                                    (
                                        (op == "l.sar") ||
                                        (
                                            (op == "l.sext") ||
                                            (
                                                (op == "l.zext") ||
                                                (
                                                    (op == "l.trunc") ||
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
                                                                                    (
                                                                                        (op == "l.ugt") ||
                                                                                        (
                                                                                            (op == "l.uge") ||
                                                                                            ((op == "l.select") || ((op == "l.val.bits") || ((op == "l.fix.word") || (op == "h.const"))))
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

/// Extract `(list iv-name start step lim)` from a simple single-IV natural loop header `hblk` + preheader `pblk`, else nil.
/// Matches preheader `(jump H ... (i start) ...)` and header `(l.ge iv (i lim))` + `br exit body` (or `l.lt` inverted),
/// where every backedge passes `(l.add iv (i step))` for `iv` with `start >= 0, step > 0, lim > start`.
// local
fn xa_air_r4sp_find_iv_pos(hps: Val, iv: Val, k: i64) -> Val {
    if hps.is_none() {
        -1
    } else if (xa_air_v_param_name(head(hps)) == iv) {
        k
    } else {
        xa_air_r4sp_find_iv_pos(tail(hps), iv, al_wrap((k + 1)))
    }
}

// local
fn xa_air_r4sp_backedge_step(bes: Val, hbid: i64, hnm: Val, pos: i64, iv: Val, blocks: Vec<Val>, def_m: Val, step: Val) -> Val {
    if bes.is_none() {
        step
    } else {
        let blk = al_vec_ref(blocks, head(bes));
        let tm = xa_air_blk_term(blk);
        if (tm.is_none() || (!(xa_air_term_op(tm).to_string() == "jump"))) {
            -1
        } else {
            let bref = head(xa_air_term_args(tm));
            let bargs = xa_air_v_op_arg2(bref);
            if ((!(xa_air_v_op_arg1(bref).to_string() == hnm)) || (pos >= xa_list_len(bargs))) {
                -1
            } else {
                let aop = nth(pos, bargs);
                let ins = (if al_eq(xa_air_v_op_tag(aop), sym("var")) { def_m.get(xa_air_v_op_arg1(aop)) } else { None });
                if ((!ins.is_none()) &&
                    (xa_air_inst_op(ins).to_string() == "l.add") &&
                    (xa_list_len(xa_air_inst_args(ins)) == 2) &&
                    al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(ins))), sym("var")) &&
                    (xa_air_v_op_arg1(nth(0, xa_air_inst_args(ins))) == iv) &&
                    al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(ins))), sym("imm-i"))) {
                    let st = xa_air_v_op_arg1(nth(1, xa_air_inst_args(ins)));
                    if (al_truthy(&(xa_air_s3_fixnum_p(st))) && (st > 0) && ((step == 0) || (step == st))) {
                        xa_air_r4sp_backedge_step(tail(bes), hbid, hnm, pos, iv, blocks, def_m, st)
                    } else {
                        -1
                    }
                } else {
                    -1
                }
            }
        }
    }
}

// local
fn xa_air_r4sp_match_iv(hblk: Val, pblk: Val, hbid: i64, bes: Val, lset: Val, bi: Val, blocks: Vec<Val>, def_m: Val) -> Val {
    let hiv = xa_air_blk_insts(hblk);
    let htm = xa_air_blk_term(hblk);
    let ptm = xa_air_blk_term(pblk);
    let hps = xa_air_blk_params(hblk);
    if ((!(hiv.len() == 1)) ||
        htm.is_none() ||
        (!(xa_air_term_op(htm).to_string() == "br")) ||
        ptm.is_none() ||
        (!(xa_air_term_op(ptm).to_string() == "jump"))) {
        None
    } else {
        let ci = hiv[0];
        let cd = xa_air_r4_one_dst(ci);
        let cop = xa_air_inst_op(ci).to_string();
        let cas = xa_air_inst_args(ci);
        let tas = xa_air_term_args(htm);
        let tid = if ((xa_list_len(tas) >= 3) && al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref"))) {
            bi.get((xa_air_v_op_arg1(nth(1, tas))).to_string())
        } else {
            None
        };
        let fid = if ((xa_list_len(tas) >= 3) && al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref"))) {
            bi.get((xa_air_v_op_arg1(nth(2, tas))).to_string())
        } else {
            None
        };
        let pol_ok = (
            (!cd.is_none()) &&
            (
                (!tid.is_none()) &&
                (
                    (!fid.is_none()) &&
                    (
                        al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) &&
                        (
                            (xa_air_v_op_arg1(nth(0, tas)) == cd) &&
                            (
                                ((cop == "l.ge") && ((!lset.contains_key(tid)) && lset.contains_key(fid))) ||
                                ((cop == "l.lt") && (lset.contains_key(tid) && (!lset.contains_key(fid))))
                            )
                        )
                    )
                )
            )
        );
        if (al_truthy(&(pol_ok)) &&
            (xa_list_len(cas) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, cas)), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, cas)))))) {
            let iv = xa_air_v_op_arg1(nth(0, cas));
            let lim = xa_air_v_op_arg1(nth(1, cas));
            let pos = xa_air_r4sp_find_iv_pos(hps, iv, 0);
            let pargs = xa_air_v_op_arg2(head(xa_air_term_args(ptm)));
            if ((pos < 0) ||
                (!((xa_air_v_param_type(nth(pos, hps))).to_string() == "i64")) ||
                (pos >= xa_list_len(pargs)) ||
                (!(al_eq(xa_air_v_op_tag(nth(pos, pargs)), sym("imm-i")))) ||
                (!(al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(pos, pargs)))))))) {
                None
            } else {
                let start = xa_air_v_op_arg1(nth(pos, pargs));
                let stp = xa_air_r4sp_backedge_step(bes, hbid, xa_air_blk_name(hblk).to_string(), pos, iv, blocks, def_m, 0);
                if ((start >= 0) && (stp > 0) && (stp <= 1048576) && (lim > start) && (lim <= 1048576)) {
                    let max_iv = al_wrap((start + al_wrap((al_div(al_wrap((al_wrap((lim - 1)) - start)), stp) * stp))));
                    vec![iv, start, stp, lim, max_iv]
                } else {
                    None
                }
            }
        } else {
            None
        }
    }
}

/// Scan all instructions in `lset` using a fail-closed pure allowlist + exact `i32` load/store collection.
/// Marks any `(base, off)` slot in `bad-m` if any load has facts/attrs or any store stores a non-`i32` var/has attrs!
// local
fn xa_air_r4sp_scan_lset_insts(iv: Vec<Val>, i: i64, n: i64, vt: Val, lds: Val, sts: Val, bad_m: Val) -> Val {
    if (i >= n) {
        vec![true, lds, sts, bad_m]
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        if al_truthy(&(xa_air_r4sp_pure_op_p(op))) {
            xa_air_r4sp_scan_lset_insts(iv, al_wrap((i + 1)), n, vt, lds, sts, bad_m)
        } else if ((op == "l.loadx") || (op == "l.storex")) {
            xa_air_r4sp_scan_lset_insts(iv, al_wrap((i + 1)), n, vt, lds, sts, bad_m)
        } else if ((op == "l.load") &&
            (xa_list_len(as_) == 3) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
            ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "i32") &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(2, as_)))))) {
            let k = concat(xa_air_v_op_arg1(nth(1, as_)), concat(":", (xa_air_v_op_arg1(nth(2, as_))).to_string()));
            let ok_ld = (
                xa_air_inst_facts(ins).is_none() &&
                (xa_air_inst_attrs(ins).is_none() && (!xa_air_r4_one_dst(ins).is_none()))
            );
            xa_air_r4sp_scan_lset_insts(iv, al_wrap((i + 1)), n, vt, map_put(lds, k, cons(xa_air_v_op_arg1(nth(1, as_)), xa_air_v_op_arg1(nth(2, as_)))), sts, (if al_truthy(&(ok_ld)) { bad_m } else { map_put(bad_m, k, true) }))
        } else if ((op == "l.store") &&
            (xa_list_len(as_) == 4) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
            ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "i32") &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(2, as_)))))) {
            let k = concat(xa_air_v_op_arg1(nth(1, as_)), concat(":", (xa_air_v_op_arg1(nth(2, as_))).to_string()));
            let vop = nth(3, as_);
            let ok_st = (
                xa_air_inst_attrs(ins).is_none() &&
                (al_eq(xa_air_v_op_tag(vop), sym("var")) && ((xa_air_v_op_type(vop, vt)).to_string() == "i32"))
            );
            xa_air_r4sp_scan_lset_insts(iv, al_wrap((i + 1)), n, vt, lds, map_put(sts, k, cons(xa_air_v_op_arg1(nth(1, as_)), xa_air_v_op_arg1(nth(2, as_)))), (if al_truthy(&(ok_st)) { bad_m } else { map_put(bad_m, k, true) }))
        } else if ((op == "l.load") || (op == "l.store")) {
            xa_air_r4sp_scan_lset_insts(iv, al_wrap((i + 1)), n, vt, lds, sts, bad_m)
        } else {
            vec![None, lds, sts, bad_m]
        }
    }
}

// local
fn xa_air_r4sp_has_swarm_p(ops: Val) -> Val {
    if ops.is_none() {
        None
    } else if al_eq(xa_air_v_op_tag(head(ops)), sym("sw-arm")) {
        true
    } else {
        xa_air_r4sp_has_swarm_p(tail(ops))
    }
}

// local
fn xa_air_r4sp_scan_lset(bids: Val, blocks: Vec<Val>, vt: Val, lds: Val, sts: Val, bad_m: Val) -> Val {
    if bids.is_none() {
        vec![true, lds, sts, bad_m]
    } else {
        let blk = al_vec_ref(blocks, head(bids));
        let tm = xa_air_blk_term(blk);
        let iv = xa_air_blk_insts(blk);
        if (al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))) ||
            ((!tm.is_none()) && al_truthy(&(xa_air_r4sp_has_swarm_p(xa_air_term_args(tm)))))) {
            vec![None, lds, sts, bad_m]
        } else {
            let r = xa_air_r4sp_scan_lset_insts(iv, 0, iv.len(), vt, lds, sts, bad_m);
            if (!(al_truthy(&(nth(0, r))))) {
                r
            } else {
                xa_air_r4sp_scan_lset(tail(bids), blocks, vt, nth(1, r), nth(2, r), nth(3, r))
            }
        }
    }
}

/// Resolve operand `op` transitively through `sub-m` so `sub-m` never holds multi-hop chains to deleted SSA defs.
// local
fn xa_air_r4_resolve_sub(op: Val, sub_m: Val, fuel: i64) -> Val {
    if ((fuel <= 0) || (!(al_eq(xa_air_v_op_tag(op), sym("var"))))) {
        op
    } else {
        let v = xa_air_v_op_arg1(op);
        if sub_m.contains_key(v) {
            xa_air_r4_resolve_sub(sub_m.get(v), sub_m, al_wrap((fuel - 1)))
        } else {
            op
        }
    }
}

/// Filter `rpo` to members of `lset` so loop blocks are always visited in strict RPO (dominator) order.
// local
fn xa_air_r4sp_rpo_in_lset(rpo: Val, lset: Val, acc: Val) -> Val {
    if rpo.is_none() {
        reverse(acc)
    } else if lset.contains_key(head(rpo)) {
        xa_air_r4sp_rpo_in_lset(tail(rpo), lset, cons(head(rpo), acc))
    } else {
        xa_air_r4sp_rpo_in_lset(tail(rpo), lset, acc)
    }
}

/// True when `[lo, hi)` lies strictly inside `i32-vec` param `base`'s proven `(len-is L)` payload `[11, 11 + 4*L)`.
// local
fn xa_air_r4_i32vec_range_inbounds_p(fn_: Val, base: Val, lo: i64, hi: i64) -> Val {
    let inf = xa_air_r4_param_i32vec_info(xa_air_fn_params(fn_), base);
    if al_truthy(&(head(inf))) {
        (
            (tail(inf) > 0) &&
            ((lo >= 11) && ((lo <= hi) && (hi <= al_wrap((11 + al_wrap((4 * tail(inf))))))))
        )
    } else {
        None
    }
}

/// Verify `(base, K)` is provably disjoint from EVERY other memory instruction in `lset`, AND every memory instruction
/// in `lset` has zero attributes (non-volatile) and lies strictly within proven `(len-is L)` bounds (non-trapping!).
// local
fn xa_air_r4sp_slot_disj_insts(fn_: Val, iv: Vec<Val>, i: i64, n: i64, base: Val, k: i64, iv_info: Val) -> Val {
    if (i >= n) {
        true
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        if ((op == "l.load") || (op == "l.store")) {
            if (xa_air_inst_attrs(ins).is_none() &&
                (xa_list_len(as_) >= 3) &&
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
                al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) &&
                al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(2, as_))))) &&
                (xa_air_v_op_arg1(nth(1, as_)) == base)) {
                let ty = (xa_air_v_op_arg1(nth(0, as_))).to_string();
                let o2 = xa_air_v_op_arg1(nth(2, as_));
                let sz2 = (if (ty == "i32") { 4 } else { (if (ty == "i64") { 8 } else { (if (ty == "f64") { 8 } else { (if (ty == "val") { 8 } else { 0 }) }) }) });
                let ib = if ((op == "l.load") && (o2 == 3) && (sz2 == 8)) {
                    true
                } else {
                    xa_air_r4_i32vec_range_inbounds_p(fn_, base, o2, al_wrap((o2 + sz2)))
                };
                if ((sz2 > 0) &&
                    (o2 >= 0) &&
                    (o2 <= 1048576) &&
                    al_truthy(&(ib)) &&
                    (((ty == "i32") && (o2 == k)) || (al_wrap((o2 + sz2)) <= k) || (al_wrap((k + 4)) <= o2))) {
                    xa_air_r4sp_slot_disj_insts(fn_, iv, al_wrap((i + 1)), n, base, k, iv_info)
                } else {
                    None
                }
            } else {
                None
            }
        } else if ((op == "l.loadx") || (op == "l.storex")) {
            if (xa_air_inst_attrs(ins).is_none() &&
                (!iv_info.is_none()) &&
                (xa_list_len(as_) >= 5) &&
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
                ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "i32") &&
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
                (xa_air_v_op_arg1(nth(1, as_)) == base) &&
                al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var")) &&
                (xa_air_v_op_arg1(nth(2, as_)) == nth(0, iv_info)) &&
                al_eq(xa_air_v_op_tag(nth(3, as_)), sym("imm-i")) &&
                (xa_air_v_op_arg1(nth(3, as_)) == 4) &&
                al_eq(xa_air_v_op_tag(nth(4, as_)), sym("imm-i")) &&
                al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(4, as_)))))) {
                let off = xa_air_v_op_arg1(nth(4, as_));
                if ((off < 0) || (off > 1048576)) {
                    None
                } else {
                    let lo_b = al_wrap((off + al_wrap((4 * nth(1, iv_info)))));
                    let hi_b = al_wrap((off + al_wrap((al_wrap((4 * nth(4, iv_info))) + 4))));
                    if (al_truthy(&(xa_air_r4_i32vec_range_inbounds_p(fn_, base, lo_b, hi_b))) &&
                        ((al_wrap((k + 4)) <= lo_b) || (hi_b <= k))) {
                        xa_air_r4sp_slot_disj_insts(fn_, iv, al_wrap((i + 1)), n, base, k, iv_info)
                    } else {
                        None
                    }
                }
            } else {
                None
            }
        } else {
            xa_air_r4sp_slot_disj_insts(fn_, iv, al_wrap((i + 1)), n, base, k, iv_info)
        }
    }
}

// local
fn xa_air_r4sp_slot_disj_blks(fn_: Val, bids: Val, blocks: Vec<Val>, base: Val, k: i64, iv_info: Val) -> Val {
    if bids.is_none() {
        true
    } else {
        let iv = xa_air_blk_insts(al_vec_ref(blocks, head(bids)));
        if al_truthy(&(xa_air_r4sp_slot_disj_insts(fn_, iv, 0, iv.len(), base, k, iv_info))) {
            xa_air_r4sp_slot_disj_blks(fn_, tail(bids), blocks, base, k, iv_info)
        } else {
            None
        }
    }
}

// local
fn xa_air_r4sp_pick_slot(fn_: Val, ks: Val, sts: Val, bad_m: Val, bids: Val, blocks: Vec<Val>, iv_info: Val, hbid: i64, hps_m: Val, idom: Val, nb: i64, def_blk_m: Val) -> Val {
    if ks.is_none() {
        None
    } else {
        let k = head(ks);
        if ((!sts.contains_key(k)) || bad_m.contains_key(k)) {
            xa_air_r4sp_pick_slot(fn_, tail(ks), sts, bad_m, bids, blocks, iv_info, hbid, hps_m, idom, nb, def_blk_m)
        } else {
            let pr = sts.get(k);
            let base = head(pr);
            let off = tail(pr);
            let db = def_blk_m.get(base);
            if (al_truthy(&(xa_air_r4_i32vec_inbounds_p(fn_, base, off))) &&
                (!hps_m.contains_key(base)) &&
                (db.is_none() || ((!(db == hbid)) && al_truthy(&(xa_air_r1_dom_p(db, hbid, idom, nb))))) &&
                al_truthy(&(xa_air_r4sp_slot_disj_blks(fn_, bids, blocks, base, off, iv_info)))) {
                pr
            } else {
                xa_air_r4sp_pick_slot(fn_, tail(ks), sts, bad_m, bids, blocks, iv_info, hbid, hps_m, idom, nb, def_blk_m)
            }
        }
    }
}

/// Rewrite instructions of one loop block `b` promoting `(base, off)` from SSA var `cur` (transitively resolving `sub-m`!).
// local
fn xa_air_r4sp_rw_loop_insts(iv: Vec<Val>, i: i64, n: i64, base: Val, off: i64, cur: Val, sub_m: Val, acc: Val) -> Val {
    if (i >= n) {
        vec![xa_air_list_to_vec(reverse(acc)), cur, sub_m]
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let d = xa_air_r4_one_dst(ins);
        if ((op == "l.load") &&
            (!d.is_none()) &&
            xa_air_inst_facts(ins).is_none() &&
            (xa_list_len(as_) == 3) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
            ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "i32") &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == base) &&
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(2, as_)) == off)) {
            xa_air_r4sp_rw_loop_insts(iv, al_wrap((i + 1)), n, base, off, cur, map_put(sub_m, d, xa_air_r4_resolve_sub(cur, sub_m, 16)), acc)
        } else if ((op == "l.store") &&
            (xa_list_len(as_) == 4) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
            ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "i32") &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == base) &&
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(2, as_)) == off)) {
            let v1 = xa_air_r4_resolve_sub(nth(3, as_), sub_m, 16);
            xa_air_r4sp_rw_loop_insts(iv, al_wrap((i + 1)), n, base, off, v1, sub_m, acc)
        } else {
            xa_air_r4sp_rw_loop_insts(iv, al_wrap((i + 1)), n, base, off, cur, sub_m, cons(ins, acc))
        }
    }
}

/// Rewrite outgoing `blk-ref` args of a block in `lset`: append `cur` for targets inside `lset`; for EVERY exit target
/// outside `lset`, route through a guarded trampoline `(br (l.ne cur v-init) wb-do orig-exit)` so non-storing runs
/// perform ZERO memory writes while storing runs ALWAYS flush `cur` before exit (including trap/unreachable exits!).
// local
fn xa_air_r4sp_rw_targs(ops: Val, lset: Val, blocks: Vec<Val>, bi: Val, vt: Val, base: Val, off: i64, cur: Val, v_init: Val, taken: Val, vtaken: Val, extra: Val, acc: Val) -> Val {
    if ops.is_none() {
        vec![reverse(acc), taken, vtaken, extra]
    } else {
        let a = head(ops);
        let tg = xa_air_v_op_tag(a);
        if (!(al_eq(tg, sym("blk-ref")))) {
            xa_air_r4sp_rw_targs(tail(ops), lset, blocks, bi, vt, base, off, cur, v_init, taken, vtaken, extra, cons(a, acc))
        } else {
            let tnm = xa_air_v_op_arg1(a).to_string();
            let tid = bi.get(tnm);
            if ((!tid.is_none()) && lset.contains_key(tid)) {
                xa_air_r4sp_rw_targs(tail(ops), lset, blocks, bi, vt, base, off, cur, v_init, taken, vtaken, extra, cons(vec![sym("blk-ref"), tnm, xa_append_fast(xa_air_v_op_arg2(a), vec![cur])], acc))
            } else {
                let k = xa_list_len(extra);
                let gnm = xa_air_opt_loop_fresh_blk("_r4wg_", "", k, bi, taken);
                let tk1 = map_put(taken, gnm, true);
                let wnm = xa_air_opt_loop_fresh_blk("_r4wb_", "", k, bi, tk1);
                let tk2 = map_put(tk1, wnm, true);
                let cnm = xa_air_opt_loop_fresh_blk("_r4wc_", "", k, vt, vtaken);
                let vt1 = map_put(vtaken, cnm, true);
                let cmp_ins = xa_air_mk_inst(vec![vec![cnm, "b1"]], "l.ne", vec![cur, vec![sym("var"), v_init]], None, None, None);
                let g_blk = xa_air_mk_blk(
                    -1,
                    gnm,
                    None,
                    xa_air_list_to_vec(vec![cmp_ins]),
                    xa_air_mk_term("br", vec![vec![sym("var"), cnm], vec![sym("blk-ref"), wnm, None], a], None, None),
                    None
                );
                let wb_ins = xa_air_mk_inst(
                    None,
                    "l.store",
                    vec![vec![sym("imm-type"), "i32"], vec![sym("var"), base], vec![sym("imm-i"), off], cur],
                    None,
                    None,
                    None
                );
                let wb_blk = xa_air_mk_blk(
                    -1,
                    wnm,
                    None,
                    xa_air_list_to_vec(vec![wb_ins]),
                    xa_air_mk_term("jump", vec![a], None, None),
                    None
                );
                xa_air_r4sp_rw_targs(tail(ops), lset, blocks, bi, vt, base, off, cur, v_init, tk2, vt1, cons(wb_blk, cons(g_blk, extra)), cons(vec![sym("blk-ref"), gnm, None], acc))
            }
        }
    }
}

// local
fn xa_air_r4sp_build_pnames(bids: Val, vt: Val, taken: Val, acc: Val) -> Val {
    if bids.is_none() {
        cons(acc, taken)
    } else {
        let b = head(bids);
        let vnm = xa_air_opt_loop_fresh_blk("_r4sp_", "", b, vt, taken);
        xa_air_r4sp_build_pnames(tail(bids), vt, map_put(taken, vnm, true), map_put(acc, b, vnm))
    }
}

// local
fn xa_air_r4sp_rw_all_loop(bids: Val, blocks: Vec<Val>, bi: Val, vt: Val, lset: Val, base: Val, off: i64, pnm_m: Val, v_init: Val, edits: Val, sub_m: Val, taken: Val, vtaken: Val, extra: Val) -> Val {
    if bids.is_none() {
        vec![edits, sub_m, extra]
    } else {
        let b = head(bids);
        let blk = al_vec_ref(blocks, b);
        let vnm = pnm_m.get(b);
        let r1 = xa_air_r4sp_rw_loop_insts(xa_air_blk_insts(blk), 0, xa_air_blk_insts(blk).len(), base, off, vec![sym("var"), vnm], sub_m, None);
        let tm = xa_air_blk_term(blk);
        let r2 = if tm.is_none() {
            vec![None, taken, vtaken, extra]
        } else {
            xa_air_r4sp_rw_targs(xa_air_term_args(tm), lset, blocks, bi, vt, base, off, nth(1, r1), v_init, taken, vtaken, extra, None)
        };
        let tm1 = if tm.is_none() {
            None
        } else {
            xa_air_mk_term(xa_air_term_op(tm), nth(0, r2), xa_air_term_src(tm), xa_air_term_attrs(tm))
        };
        let nbk = xa_air_mk_blk(
            b,
            xa_air_blk_name(blk),
            xa_append_fast(xa_air_blk_params(blk), vec![vec![vnm, "i32"]]),
            nth(0, r1),
            tm1,
            xa_air_blk_attrs(blk)
        );
        xa_air_r4sp_rw_all_loop(tail(bids), blocks, bi, vt, lset, base, off, pnm_m, v_init, map_put(edits, b, nbk), nth(2, r1), nth(1, r2), nth(2, r2), nth(3, r2))
    }
}

// local
fn xa_air_r4sp_try_hdr(fn_: Val, blocks: Vec<Val>, hbid: i64, nb: i64, bi: Val, rpo: Val, preds_m: Val, idom: Val, def_m: Val, def_blk_m: Val, inst_tgts: Val) -> Val {
    let hblk = al_vec_ref(blocks, hbid);
    let hat = xa_air_blk_attrs(hblk);
    let ps = preds_m.get(hbid);
    if ((!(al_truthy(&(xa_air_v_has_attr_p(hat, "loop-header"))))) ||
        al_truthy(&(xa_air_v_has_attr_p(hat, "handler"))) ||
        inst_tgts.contains_key(xa_air_blk_name(hblk).to_string()) ||
        (xa_list_len(ps) < 2)) {
        None
    } else {
        let pres = xa_air_r4sp_preheaders(ps, hbid, idom, nb, None);
        let bes = xa_air_r4sp_backedges(ps, hbid, idom, nb, None);
        if ((!(xa_list_len(pres) == 1)) || bes.is_none()) {
            None
        } else {
            let pre = head(pres);
            let pblk = al_vec_ref(blocks, pre);
            let ptm = xa_air_blk_term(pblk);
            let lset = xa_air_r4sp_loop_blks(bes, hbid, preds_m, map_put(HashMap::new(), hbid, true));
            let bids = xa_air_r4sp_rpo_in_lset(rpo, lset, None);
            if (ptm.is_none() ||
                (!(xa_air_term_op(ptm).to_string() == "jump")) ||
                lset.contains_key(pre) ||
                lset.contains_key(0) ||
                (xa_list_len(bids) > 48) ||
                (!(al_truthy(&(xa_air_r4sp_reducible_p(bids, hbid, lset, preds_m, idom, nb)))))) {
                None
            } else {
                let iv_info = xa_air_r4sp_match_iv(hblk, pblk, hbid, bes, lset, bi, blocks, def_m);
                let sc = if iv_info.is_none() {
                    None
                } else {
                    xa_air_r4sp_scan_lset(bids, blocks, xa_air_fn_valtbl(fn_), HashMap::new(), HashMap::new(), HashMap::new())
                };
                if (sc.is_none() || (!(al_truthy(&(nth(0, sc)))))) {
                    None
                } else {
                    let hps_m = xa_air_opt_loop_dset(xa_air_blk_params(hblk), HashMap::new());
                    let slot = xa_air_r4sp_pick_slot(fn_, map_keys(nth(1, sc)), nth(2, sc), nth(3, sc), bids, blocks, iv_info, hbid, hps_m, idom, nb, def_blk_m);
                    if slot.is_none() {
                        None
                    } else {
                        vec![hbid, pre, lset, bids, head(slot), tail(slot)]
                    }
                }
            }
        }
    }
}

// local
fn xa_air_r4sp_find(fn_: Val, blocks: Vec<Val>, b: i64, nb: i64, bi: Val, rpo: Val, preds_m: Val, idom: Val, def_m: Val, def_blk_m: Val, inst_tgts: Val) -> Val {
    if (b >= nb) {
        None
    } else {
        let hit = xa_air_r4sp_try_hdr(fn_, blocks, b, nb, bi, rpo, preds_m, idom, def_m, def_blk_m, inst_tgts);
        if (!hit.is_none()) {
            hit
        } else {
            xa_air_r4sp_find(fn_, blocks, al_wrap((b + 1)), nb, bi, rpo, preds_m, idom, def_m, def_blk_m, inst_tgts)
        }
    }
}

// local
fn xa_air_r4sp_def_blks(blocks: Vec<Val>, b: i64, nb: i64, m: Val) -> Val {
    if (b >= nb) {
        m
    } else {
        let blk = al_vec_ref(blocks, b);
        let iv = xa_air_blk_insts(blk);
        let m1 = xa_air_r4sp_db_params(xa_air_blk_params(blk), b, m);
        xa_air_r4sp_def_blks(blocks, al_wrap((b + 1)), nb, xa_air_r4sp_db_insts(iv, 0, iv.len(), b, m1))
    }
}

// local
fn xa_air_r4sp_db_params(ps: Val, b: i64, m: Val) -> Val {
    if ps.is_none() {
        m
    } else {
        xa_air_r4sp_db_params(tail(ps), b, map_put(m, xa_air_v_param_name(head(ps)), b))
    }
}

// local
fn xa_air_r4sp_db_insts(iv: Vec<Val>, i: i64, n: i64, b: i64, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        let d = xa_air_r4_one_dst(al_vec_ref(iv, i));
        xa_air_r4sp_db_insts(iv, al_wrap((i + 1)), n, b, (if d.is_none() { m } else { map_put(m, d, b) }))
    }
}

pub fn xa_air_opt_r4_promote_loop_slot_fn(fn_: Val) -> Val {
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
            let pri = xa_air_opt_blks_pri(blks, bi);
            let preds_m = nth(0, pri);
            let rpo = nth(1, pri);
            let idom = nth(2, pri);
            if (!(xa_list_len(rpo) == nb)) {
                fn_
            } else {
                let def_m = nth(
                    0,
                    xa_air_r1_scan_blks(blks, 0, nb, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new())
                );
                let db_m = xa_air_r4sp_def_blks(blks, 0, nb, HashMap::new());
                let it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, HashMap::new());
                let hit = xa_air_r4sp_find(fn_, blks, 0, nb, bi, rpo, preds_m, idom, def_m, db_m, it);
                if hit.is_none() {
                    fn_
                } else {
                    let hbid = nth(0, hit);
                    let pre = nth(1, hit);
                    let lset = nth(2, hit);
                    let bids = nth(3, hit);
                    let base = nth(4, hit);
                    let off = nth(5, hit);
                    let pnr = xa_air_r4sp_build_pnames(bids, vt, HashMap::new(), HashMap::new());
                    let pnm_m = head(pnr);
                    let v_init = xa_air_opt_loop_fresh_blk("_r4si_", "", hbid, vt, tail(pnr));
                    let vt0 = map_put(tail(pnr), v_init, true);
                    let r = xa_air_r4sp_rw_all_loop(bids, blks, bi, vt, lset, base, off, pnm_m, v_init, HashMap::new(), HashMap::new(), HashMap::new(), vt0, None);
                    let sub_m = nth(1, r);
                    if ((sub_m.len() > 0) && (!(al_truthy(&(xa_air_r2u_facts_clean_p(fn_, blks, sub_m)))))) {
                        fn_
                    } else {
                        let pblk = al_vec_ref(blks, pre);
                        let piv = xa_air_blk_insts(pblk);
                        let ptm = xa_air_blk_term(pblk);
                        let pbref = head(xa_air_term_args(ptm));
                        let ld_init = xa_air_mk_inst(
                            vec![vec![v_init, "i32"]],
                            "l.load",
                            vec![vec![sym("imm-type"), "i32"], vec![sym("var"), base], vec![sym("imm-i"), off]],
                            None,
                            None,
                            None
                        );
                        let piv1 = xa_air_list_to_vec(xa_append_fast(reverse(xa_air_opt_gvn_prefix(piv, 0, piv.len(), None)), vec![ld_init]));
                        let ptm1 = xa_air_mk_term(
                            "jump",
                            vec![
                                vec![
                                    sym("blk-ref"),
                                    xa_air_v_op_arg1(pbref).to_string(),
                                    xa_append_fast(xa_air_v_op_arg2(pbref), vec![vec![sym("var"), v_init]])
                                ]
                            ],
                            xa_air_term_src(ptm),
                            xa_air_term_attrs(ptm)
                        );
                        let npblk = xa_air_mk_blk(
                            pre,
                            xa_air_blk_name(pblk),
                            xa_air_blk_params(pblk),
                            piv1,
                            ptm1,
                            xa_air_blk_attrs(pblk)
                        );
                        let ed1 = map_put(nth(0, r), pre, npblk);
                        let b1 = xa_air_r2_apply_edits(blks, 0, nb, ed1, None);
                        let b2 = xa_air_opt_l_append_blks(b1, 0, nb, reverse(nth(2, r)), None);
                        let b3 = (if (sub_m.len() == 0) { b2 } else { xa_air_r4ss_sub_blks(b2, 0, b2.len(), sub_m, None) });
                        xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn_, b3))
                    }
                }
            }
        }
    }
}

/// Walk single-entry subgraph rooted at `tid`, stopping at `mid` and shared trap/unreachable blocks (rejecting any
/// `handler` or `inst-tgts` block inside `tset` so `tid` strictly dominates every exit into `mid`!).
// local
fn xa_air_r4jp_sub(wl: Val, mid: i64, jid: i64, blocks: Vec<Val>, bi: Val, inst_tgts: Val, tset: Val, exits: Val, traps: Val, fuel: i64) -> Val {
    if wl.is_none() {
        vec![true, tset, exits, traps]
    } else if (fuel <= 0) {
        vec![None, tset, exits, traps]
    } else {
        let b = head(wl);
        if (b == mid) {
            xa_air_r4jp_sub(tail(wl), mid, jid, blocks, bi, inst_tgts, tset, exits, traps, fuel)
        } else if (b == jid) {
            vec![None, tset, exits, traps]
        } else if (tset.contains_key(b) || traps.contains_key(b)) {
            xa_air_r4jp_sub(tail(wl), mid, jid, blocks, bi, inst_tgts, tset, exits, traps, fuel)
        } else {
            let blk = al_vec_ref(blocks, b);
            let tm = xa_air_blk_term(blk);
            let top = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
            if (al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))) ||
                inst_tgts.contains_key(xa_air_blk_name(blk).to_string())) {
                vec![None, tset, exits, traps]
            } else if ((top == "trap") || (top == "unreachable")) {
                xa_air_r4jp_sub(tail(wl), mid, jid, blocks, bi, inst_tgts, tset, exits, map_put(traps, b, true), al_wrap((fuel - 1)))
            } else if ((top == "ret") ||
                (top == "tailcall") ||
                (top == "tailcall.ind") ||
                tm.is_none() ||
                al_truthy(&(xa_air_r4sp_has_swarm_p(xa_air_term_args(tm))))) {
                vec![None, tset, exits, traps]
            } else {
                let tgs = xa_air_r2eq_targs(xa_air_term_args(tm), bi, None);
                let hits_m = xa_air_r4jp_mem_i(tgs, mid);
                xa_air_r4jp_sub(xa_rev_prepend(tgs, tail(wl)), mid, jid, blocks, bi, inst_tgts, map_put(tset, b, true), (if al_truthy(&(hits_m)) { map_put(exits, b, true) } else { exits }), traps, al_wrap((fuel - 1)))
            }
        }
    }
}

// local
fn xa_air_r4jp_mem_i(xs: Val, v: i64) -> Val {
    if xs.is_none() {
        None
    } else if (head(xs) == v) {
        true
    } else {
        xa_air_r4jp_mem_i(tail(xs), v)
    }
}

// local
fn xa_air_r4jp_preds_ok(bids: Val, jid: i64, tset: Val, preds_m: Val) -> Val {
    if bids.is_none() {
        true
    } else if al_truthy(&(xa_air_r4jp_ps_in(preds_m.get(head(bids)), jid, tset))) {
        xa_air_r4jp_preds_ok(tail(bids), jid, tset, preds_m)
    } else {
        None
    }
}

// local
fn xa_air_r4jp_ps_in(ps: Val, jid: i64, tset: Val) -> Val {
    if ps.is_none() {
        true
    } else if ((head(ps) == jid) || tset.contains_key(head(ps))) {
        xa_air_r4jp_ps_in(tail(ps), jid, tset)
    } else {
        None
    }
}

// local
fn xa_air_r4jp_uses_in_p(bids: Val, blocks: Vec<Val>, v: Val) -> Val {
    if bids.is_none() {
        None
    } else {
        let blk = al_vec_ref(blocks, head(bids));
        let iv = xa_air_blk_insts(blk);
        let tm = xa_air_blk_term(blk);
        let u0 = xa_air_r4jp_iv_uses(iv, 0, iv.len(), v);
        let u1 = if al_truthy(&(u0)) {
            true
        } else {
            if tm.is_none() {
                None
            } else {
                (xa_air_r4_collect_vars_ops(xa_air_term_args(tm), HashMap::new())).contains_key(v)
            }
        };
        if al_truthy(&(u1)) {
            true
        } else {
            xa_air_r4jp_uses_in_p(tail(bids), blocks, v)
        }
    }
}

// local
fn xa_air_r4jp_iv_uses(iv: Vec<Val>, i: i64, n: i64, v: Val) -> Val {
    if (i >= n) {
        None
    } else if (xa_air_r4_inst_vars(al_vec_ref(iv, i), HashMap::new())).contains_key(v) {
        true
    } else {
        xa_air_r4jp_iv_uses(iv, al_wrap((i + 1)), n, v)
    }
}

// local
fn xa_air_r4jp_uses_dom_by_m(blocks: Vec<Val>, b: i64, nb: i64, jid: i64, mid: i64, tset: Val, idom: Val, v: Val) -> Val {
    if (b >= nb) {
        true
    } else if ((b == jid) ||
        tset.contains_key(b) ||
        (!(al_truthy(&(xa_air_r4jp_uses_in_p(vec![b], blocks, v)))))) {
        xa_air_r4jp_uses_dom_by_m(blocks, al_wrap((b + 1)), nb, jid, mid, tset, idom, v)
    } else if al_truthy(&(xa_air_r1_dom_p(mid, b, idom, nb))) {
        xa_air_r4jp_uses_dom_by_m(blocks, al_wrap((b + 1)), nb, jid, mid, tset, idom, v)
    } else {
        None
    }
}

// local
fn xa_air_r4jp_pick_param(fn_: Val, jps: Val, blocks: Vec<Val>, nb: i64, jid: i64, mid: i64, tset: Val, tbids: Val, trap_bids: Val, idom: Val, iv: Val) -> Val {
    if jps.is_none() {
        None
    } else {
        let p0 = head(jps);
        let p0nm = xa_air_v_param_name(p0);
        if (al_truthy(&(xa_air_r2u_facts_clean_p(fn_, blocks, map_put(HashMap::new(), p0nm, true)))) &&
            (!(al_truthy(&(xa_air_r4jp_iv_uses(iv, 0, 1, p0nm))))) &&
            (!(al_truthy(&(xa_air_r4jp_uses_in_p(tbids, blocks, p0nm))))) &&
            (!(al_truthy(&(xa_air_r4jp_uses_in_p(trap_bids, blocks, p0nm))))) &&
            al_truthy(&(xa_air_r4jp_uses_outside_p(blocks, 0, nb, jid, tset, p0nm))) &&
            al_truthy(&(xa_air_r4jp_uses_dom_by_m(blocks, 0, nb, jid, mid, tset, idom, p0nm)))) {
            p0
        } else {
            xa_air_r4jp_pick_param(fn_, tail(jps), blocks, nb, jid, mid, tset, tbids, trap_bids, idom, iv)
        }
    }
}

// local
fn xa_air_r4jp_no_param_in_tset(jps: Val, tbids: Val, blocks: Vec<Val>) -> Val {
    if jps.is_none() {
        true
    } else if al_truthy(&(xa_air_r4jp_uses_in_p(tbids, blocks, xa_air_v_param_name(head(jps))))) {
        None
    } else {
        xa_air_r4jp_no_param_in_tset(tail(jps), tbids, blocks)
    }
}

// local
fn xa_air_r4jp_find(fn_: Val, blocks: Vec<Val>, jid: i64, nb: i64, bi: Val, preds_m: Val, idom: Val, inst_tgts: Val) -> Val {
    if (jid >= nb) {
        None
    } else {
        let jblk = al_vec_ref(blocks, jid);
        let iv = xa_air_blk_insts(jblk);
        let tm = xa_air_blk_term(jblk);
        let jps = xa_air_blk_params(jblk);
        let jat = xa_air_blk_attrs(jblk);
        if ((!(iv.len() == 1)) ||
            tm.is_none() ||
            (!(xa_air_term_op(tm).to_string() == "br")) ||
            (!xa_air_term_attrs(tm).is_none()) ||
            jps.is_none() ||
            (xa_list_len(jps) > 6) ||
            al_truthy(&(xa_air_v_has_attr_p(jat, "handler"))) ||
            al_truthy(&(xa_air_v_has_attr_p(jat, "loop-header"))) ||
            inst_tgts.contains_key(xa_air_blk_name(jblk).to_string())) {
            xa_air_r4jp_find(fn_, blocks, al_wrap((jid + 1)), nb, bi, preds_m, idom, inst_tgts)
        } else {
            let ci = iv[0];
            let tas = xa_air_term_args(tm);
            if (!((xa_air_inst_op(ci).to_string() == "l.eq") &&
                (xa_list_len(tas) >= 3) &&
                al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) &&
                al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")))) {
                xa_air_r4jp_find(fn_, blocks, al_wrap((jid + 1)), nb, bi, preds_m, idom, inst_tgts)
            } else {
                let tid = bi.get((xa_air_v_op_arg1(nth(1, tas))).to_string());
                let mid = bi.get((xa_air_v_op_arg1(nth(2, tas))).to_string());
                if (tid.is_none() ||
                    mid.is_none() ||
                    (tid == 0) ||
                    (mid == 0) ||
                    (tid == jid) ||
                    (mid == jid) ||
                    (tid == mid) ||
                    al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, tid)), "loop-header"))) ||
                    al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, tid)), "handler"))) ||
                    inst_tgts.contains_key((xa_air_blk_name(al_vec_ref(blocks, tid))).to_string()) ||
                    al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, mid)), "loop-header"))) ||
                    al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, mid)), "handler"))) ||
                    inst_tgts.contains_key((xa_air_blk_name(al_vec_ref(blocks, mid))).to_string())) {
                    xa_air_r4jp_find(fn_, blocks, al_wrap((jid + 1)), nb, bi, preds_m, idom, inst_tgts)
                } else {
                    let sr = xa_air_r4jp_sub(vec![tid], mid, jid, blocks, bi, inst_tgts, HashMap::new(), HashMap::new(), HashMap::new(), 14);
                    let tset = nth(1, sr);
                    let tbids = map_keys(tset);
                    let trap_bids = map_keys(nth(3, sr));
                    let p0 = if (al_truthy(&(nth(0, sr))) &&
                            (xa_list_len(tbids) > 0) &&
                            (xa_list_len(tbids) <= 8) &&
                            (preds_m.get(tid) == vec![jid]) &&
                            al_truthy(&(xa_air_r4jp_preds_ok(tbids, jid, tset, preds_m))) &&
                            al_truthy(&(xa_air_r4jp_preds_ok(vec![mid], jid, tset, preds_m))) &&
                            al_truthy(&(xa_air_r4jp_no_param_in_tset(jps, tbids, blocks)))) {
                        xa_air_r4jp_pick_param(fn_, jps, blocks, nb, jid, mid, tset, tbids, trap_bids, idom, iv)
                    } else {
                        None
                    };
                    if (!p0.is_none()) {
                        vec![jid, tid, mid, p0, tset, nth(2, sr)]
                    } else {
                        xa_air_r4jp_find(fn_, blocks, al_wrap((jid + 1)), nb, bi, preds_m, idom, inst_tgts)
                    }
                }
            }
        }
    }
}

// local
fn xa_air_r4jp_uses_outside_p(blocks: Vec<Val>, b: i64, nb: i64, jid: i64, tset: Val, v: Val) -> Val {
    if (b >= nb) {
        None
    } else if ((b == jid) || tset.contains_key(b)) {
        xa_air_r4jp_uses_outside_p(blocks, al_wrap((b + 1)), nb, jid, tset, v)
    } else if al_truthy(&(xa_air_r4jp_uses_in_p(vec![b], blocks, v))) {
        true
    } else {
        xa_air_r4jp_uses_outside_p(blocks, al_wrap((b + 1)), nb, jid, tset, v)
    }
}

// local
fn xa_air_r4jp_append_edge_arg(ops: Val, tnm: Val, arg: Val, acc: Val) -> Val {
    if ops.is_none() {
        reverse(acc)
    } else {
        let a = head(ops);
        let tg = xa_air_v_op_tag(a);
        if (al_eq(tg, sym("blk-ref")) && (xa_air_v_op_arg1(a).to_string() == tnm)) {
            xa_air_r4jp_append_edge_arg(tail(ops), tnm, arg, cons(vec![sym("blk-ref"), tnm, xa_append_fast(xa_air_v_op_arg2(a), vec![arg])], acc))
        } else if (al_eq(tg, sym("sw-arm")) &&
            al_eq(xa_air_v_op_tag(nth(2, a)), sym("blk-ref")) &&
            ((xa_air_v_op_arg1(nth(2, a))).to_string() == tnm)) {
            xa_air_r4jp_append_edge_arg(tail(ops), tnm, arg, cons(
                vec![
                    sym("sw-arm"),
                    nth(1, a),
                    vec![sym("blk-ref"), tnm, xa_append_fast(xa_air_v_op_arg2(nth(2, a)), vec![arg])]
                ],
                acc
            ))
        } else {
            xa_air_r4jp_append_edge_arg(tail(ops), tnm, arg, cons(a, acc))
        }
    }
}

/// Push `p0` from `J` into BOTH `T` (`pt`) and `M` (`pm`), so `p0` has ZERO uses outside `J`!
// local
fn xa_air_r4jp_apply(fn_: Val, blocks: Vec<Val>, nb: i64, hit: Val, seq: i64) -> Val {
    let jid = nth(0, hit);
    let tid = nth(1, hit);
    let mid = nth(2, hit);
    let p0 = nth(3, hit);
    let tset = nth(4, hit);
    let exits = nth(5, hit);
    let p0nm = xa_air_v_param_name(p0);
    let p0ty = xa_air_v_param_type(p0);
    let tnm = (xa_air_blk_name(al_vec_ref(blocks, tid))).to_string();
    let mnm = (xa_air_blk_name(al_vec_ref(blocks, mid))).to_string();
    let vt = xa_air_fn_valtbl(fn_);
    let pm = xa_air_opt_loop_fresh_blk("_r4jpm_", "", seq, vt, HashMap::new());
    let pt = xa_air_opt_loop_fresh_blk("_r4jpt_", "", seq, vt, map_put(HashMap::new(), pm, true));
    let sub_m = map_put(HashMap::new(), p0nm, vec![sym("var"), pm]);
    xa_air_opt_rebuild_fn(
        fn_,
        xa_air_r4jp_rw_blks(blocks, 0, nb, jid, tid, mid, tnm, mnm, tset, exits, p0nm, pt, pm, p0ty, sub_m, None)
    )
}

// local
fn xa_air_r4jp_rw_blks(blocks: Vec<Val>, b: i64, nb: i64, jid: i64, tid: i64, mid: i64, tnm: Val, mnm: Val, tset: Val, exits: Val, p0nm: Val, pt: Val, pm: Val, p0ty: Val, sub_m: Val, acc: Val) -> Val {
    if (b >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let blk = al_vec_ref(blocks, b);
        let tm = xa_air_blk_term(blk);
        if (b == jid) {
            let as1 = xa_air_r4jp_append_edge_arg(xa_air_term_args(tm), tnm, vec![sym("var"), p0nm], None);
            let as2 = xa_air_r4jp_append_edge_arg(as1, mnm, vec![sym("var"), p0nm], None);
            let tm1 = xa_air_mk_term(xa_air_term_op(tm), as2, xa_air_term_src(tm), xa_air_term_attrs(tm));
            xa_air_r4jp_rw_blks(blocks, al_wrap((b + 1)), nb, jid, tid, mid, tnm, mnm, tset, exits, p0nm, pt, pm, p0ty, sub_m, cons(
                xa_air_mk_blk(
                    b,
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    xa_air_blk_insts(blk),
                    tm1,
                    xa_air_blk_attrs(blk)
                ),
                acc
            ))
        } else if ((b == tid) && exits.contains_key(b)) {
            let ps1 = xa_append_fast(xa_air_blk_params(blk), vec![vec![pt, p0ty]]);
            let tm1 = xa_air_mk_term(
                xa_air_term_op(tm),
                xa_air_r4jp_append_edge_arg(xa_air_term_args(tm), mnm, vec![sym("var"), pt], None),
                xa_air_term_src(tm),
                xa_air_term_attrs(tm)
            );
            xa_air_r4jp_rw_blks(blocks, al_wrap((b + 1)), nb, jid, tid, mid, tnm, mnm, tset, exits, p0nm, pt, pm, p0ty, sub_m, cons(
                xa_air_mk_blk(b, xa_air_blk_name(blk), ps1, xa_air_blk_insts(blk), tm1, xa_air_blk_attrs(blk)),
                acc
            ))
        } else if (b == tid) {
            let ps1 = xa_append_fast(xa_air_blk_params(blk), vec![vec![pt, p0ty]]);
            xa_air_r4jp_rw_blks(blocks, al_wrap((b + 1)), nb, jid, tid, mid, tnm, mnm, tset, exits, p0nm, pt, pm, p0ty, sub_m, cons(
                xa_air_mk_blk(b, xa_air_blk_name(blk), ps1, xa_air_blk_insts(blk), tm, xa_air_blk_attrs(blk)),
                acc
            ))
        } else if exits.contains_key(b) {
            let tm1 = xa_air_mk_term(
                xa_air_term_op(tm),
                xa_air_r4jp_append_edge_arg(xa_air_term_args(tm), mnm, vec![sym("var"), pt], None),
                xa_air_term_src(tm),
                xa_air_term_attrs(tm)
            );
            xa_air_r4jp_rw_blks(blocks, al_wrap((b + 1)), nb, jid, tid, mid, tnm, mnm, tset, exits, p0nm, pt, pm, p0ty, sub_m, cons(
                xa_air_mk_blk(
                    b,
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    xa_air_blk_insts(blk),
                    tm1,
                    xa_air_blk_attrs(blk)
                ),
                acc
            ))
        } else if tset.contains_key(b) {
            xa_air_r4jp_rw_blks(blocks, al_wrap((b + 1)), nb, jid, tid, mid, tnm, mnm, tset, exits, p0nm, pt, pm, p0ty, sub_m, cons(blk, acc))
        } else if (b == mid) {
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
            let ps1 = xa_append_fast(xa_air_blk_params(blk), vec![vec![pm, p0ty]]);
            xa_air_r4jp_rw_blks(blocks, al_wrap((b + 1)), nb, jid, tid, mid, tnm, mnm, tset, exits, p0nm, pt, pm, p0ty, sub_m, cons(xa_air_mk_blk(b, xa_air_blk_name(blk), ps1, iv1, tm1, xa_air_blk_attrs(blk)), acc))
        } else {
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
            xa_air_r4jp_rw_blks(blocks, al_wrap((b + 1)), nb, jid, tid, mid, tnm, mnm, tset, exits, p0nm, pt, pm, p0ty, sub_m, cons(
                xa_air_mk_blk(b, xa_air_blk_name(blk), xa_air_blk_params(blk), iv1, tm1, xa_air_blk_attrs(blk)),
                acc
            ))
        }
    }
}

/// Multi-param correlated `l.eq` jump-threading: supports 0..6 params on `J` (generalizing `xa-air-opt-r2-jthread-fn`).
// local
fn xa_air_r4jt_facts(b: i64, blocks: Vec<Val>, idom: Val, pred_cnt: Val, def_m: Val, inst_tgts: Val, eq_m: Val, ne_m: Val, fuel: i64) -> Val {
    if ((b <= 0) || (fuel <= 0)) {
        cons(eq_m, ne_m)
    } else {
        let p = (if vecp(idom) { al_vec_ref(idom, b) } else { idom.get(b) });
        if (p.is_none() || (p < 0) || (p == b)) {
            cons(eq_m, ne_m)
        } else {
            let pblk = al_vec_ref(blocks, p);
            let ptm = xa_air_blk_term(pblk);
            let bnm = (xa_air_blk_name(al_vec_ref(blocks, b))).to_string();
            let pc = pred_cnt.get(b);
            let single_p = (
                (!pc.is_none()) &&
                (
                    (pc == 1) &&
                    (
                        (!inst_tgts.contains_key(bnm)) &&
                        ((!ptm.is_none()) && (xa_air_term_op(ptm).to_string() == "br"))
                    )
                )
            );
            let tas = (if al_truthy(&(single_p)) { xa_air_term_args(ptm) } else { None });
            let t_nm = if (al_truthy(&(single_p)) &&
                    (xa_list_len(tas) >= 3) &&
                    al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref"))) {
                (xa_air_v_op_arg1(nth(1, tas))).to_string()
            } else {
                ""
            };
            let f_nm = if (al_truthy(&(single_p)) &&
                    (xa_list_len(tas) >= 3) &&
                    al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref"))) {
                (xa_air_v_op_arg1(nth(2, tas))).to_string()
            } else {
                ""
            };
            let is_t = (if al_truthy(&(single_p)) { ((t_nm == bnm) && (!(f_nm == bnm))) } else { None });
            let is_f = (if al_truthy(&(single_p)) { ((f_nm == bnm) && (!(t_nm == bnm))) } else { None });
            let ci = if ((al_truthy(&(is_t)) || al_truthy(&(is_f))) && al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var"))) {
                def_m.get(xa_air_v_op_arg1(nth(0, tas)))
            } else {
                None
            };
            let cop = (if ci.is_none() { "" } else { xa_air_inst_op(ci).to_string() });
            let cas = (if ci.is_none() { None } else { xa_air_inst_args(ci) });
            let ceq = if ((cop == "l.eq") || (cop == "l.ne")) {
                if (xa_list_len(cas) == 2) {
                    if al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var")) {
                        if al_eq(xa_air_v_op_tag(nth(1, cas)), sym("imm-i")) {
                            xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, cas)))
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
            let vn = (if al_truthy(&(ceq)) { xa_air_v_op_arg1(nth(0, cas)) } else { None });
            let kv = (if al_truthy(&(ceq)) { xa_air_v_op_arg1(nth(1, cas)) } else { 0 });
            let holds_eq = if al_truthy(&(ceq)) {
                al_or(
                    (if al_truthy(&(is_t)) { (cop == "l.eq") } else { None }),
                    || (if al_truthy(&(is_f)) { (cop == "l.ne") } else { None })
                )
            } else {
                None
            };
            let holds_ne = if al_truthy(&(ceq)) {
                al_or(
                    (if al_truthy(&(is_f)) { (cop == "l.eq") } else { None }),
                    || (if al_truthy(&(is_t)) { (cop == "l.ne") } else { None })
                )
            } else {
                None
            };
            let em1 = if (al_truthy(&(holds_eq)) && (!eq_m.contains_key(vn))) {
                map_put(eq_m, vn, kv)
            } else {
                eq_m
            };
            let nm1 = if al_truthy(&(holds_ne)) {
                map_put(ne_m, concat(vn, concat(":", number_to_string(kv))), true)
            } else {
                ne_m
            };
            xa_air_r4jt_facts(p, blocks, idom, pred_cnt, def_m, inst_tgts, em1, nm1, al_wrap((fuel - 1)))
        }
    }
}

// local
fn xa_air_r4jt_pnames(ps: Val, acc: Val) -> Val {
    if ps.is_none() {
        acc
    } else {
        xa_air_r4jt_pnames(tail(ps), map_put(acc, xa_air_v_param_name(head(ps)), true))
    }
}

// local
fn xa_air_r4jt_no_esc(blocks: Vec<Val>, b: i64, nb: i64, jid: i64, dset: Val) -> Val {
    if (b >= nb) {
        true
    } else if (b == jid) {
        xa_air_r4jt_no_esc(blocks, al_wrap((b + 1)), nb, jid, dset)
    } else {
        let blk = al_vec_ref(blocks, b);
        let iv = xa_air_blk_insts(blk);
        let tm = xa_air_blk_term(blk);
        let us = xa_air_r4jt_blk_vars(iv, 0, iv.len(), if tm.is_none() {
            HashMap::new()
        } else {
            xa_air_r4_collect_vars_ops(xa_air_term_args(tm), HashMap::new())
        });
        if al_truthy(&(xa_air_r4jt_overlap_p(map_keys(dset), us))) {
            None
        } else {
            xa_air_r4jt_no_esc(blocks, al_wrap((b + 1)), nb, jid, dset)
        }
    }
}

// local
fn xa_air_r4jt_blk_vars(iv: Vec<Val>, i: i64, n: i64, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        xa_air_r4jt_blk_vars(iv, al_wrap((i + 1)), n, xa_air_r4_inst_vars(al_vec_ref(iv, i), acc))
    }
}

// local
fn xa_air_r4jt_overlap_p(ks: Val, m: Val) -> Val {
    if ks.is_none() {
        None
    } else if m.contains_key(head(ks)) {
        true
    } else {
        xa_air_r4jt_overlap_p(tail(ks), m)
    }
}

// local
fn xa_air_r4jt_match_join(fn_: Val, jblk: Val, jid: i64, blocks: Vec<Val>, nb: i64, inst_tgts: Val) -> Val {
    let iv = xa_air_blk_insts(jblk);
    let tm = xa_air_blk_term(jblk);
    let jat = xa_air_blk_attrs(jblk);
    let jps = xa_air_blk_params(jblk);
    if ((!(iv.len() == 1)) ||
        tm.is_none() ||
        (!(xa_air_term_op(tm).to_string() == "br")) ||
        (!xa_air_term_attrs(tm).is_none()) ||
        inst_tgts.contains_key(xa_air_blk_name(jblk).to_string()) ||
        al_truthy(&(xa_air_v_has_attr_p(jat, "handler"))) ||
        al_truthy(&(xa_air_v_has_attr_p(jat, "loop-header"))) ||
        (xa_list_len(jps) > 6)) {
        None
    } else {
        let ci = iv[0];
        let cd = xa_air_r4_one_dst(ci);
        let cas = xa_air_inst_args(ci);
        let tas = xa_air_term_args(tm);
        let esc_d = if cd.is_none() {
            HashMap::new()
        } else {
            map_put(xa_air_r4jt_pnames(jps, HashMap::new()), cd, true)
        };
        if ((!cd.is_none()) &&
            xa_air_inst_facts(ci).is_none() &&
            (xa_air_inst_op(ci).to_string() == "l.eq") &&
            (xa_list_len(cas) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var")) &&
            (!(esc_d.contains_key(xa_air_v_op_arg1(nth(0, cas))))) &&
            al_eq(xa_air_v_op_tag(nth(1, cas)), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, cas))))) &&
            (xa_list_len(tas) >= 3) &&
            al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, tas)) == cd) &&
            al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) &&
            al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")) &&
            (!((xa_air_r4_collect_vars_ops(xa_air_v_op_arg2(nth(1, tas)), HashMap::new())).contains_key(cd))) &&
            (!((xa_air_r4_collect_vars_ops(xa_air_v_op_arg2(nth(2, tas)), HashMap::new())).contains_key(cd))) &&
            al_truthy(&(xa_air_r4jt_no_esc(blocks, 0, nb, jid, esc_d))) &&
            al_truthy(&(xa_air_r2u_facts_clean_p(fn_, blocks, esc_d)))) {
            vec![xa_air_v_op_arg1(nth(0, cas)), xa_air_v_op_arg1(nth(1, cas)), nth(1, tas), nth(2, tas), jps]
        } else {
            None
        }
    }
}

// local
fn xa_air_r4jt_scan(fn_: Val, blocks: Vec<Val>, b: i64, nb: i64, bi: Val, idom: Val, pred_cnt: Val, def_m: Val, inst_tgts: Val, acc: Val, chg: Val) -> Val {
    if (b >= nb) {
        cons((if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { blocks }), chg)
    } else {
        let blk = al_vec_ref(blocks, b);
        let tm = xa_air_blk_term(blk);
        if (tm.is_none() ||
            (!(xa_air_term_op(tm).to_string() == "jump")) ||
            (!xa_air_term_attrs(tm).is_none())) {
            xa_air_r4jt_scan(fn_, blocks, al_wrap((b + 1)), nb, bi, idom, pred_cnt, def_m, inst_tgts, cons(blk, acc), chg)
        } else {
            let bref = head(xa_air_term_args(tm));
            let jid = bi.get(xa_air_v_op_arg1(bref).to_string());
            let mj = if ((!jid.is_none()) && (!(jid == b))) {
                xa_air_r4jt_match_join(fn_, al_vec_ref(blocks, jid), jid, blocks, nb, inst_tgts)
            } else {
                None
            };
            if mj.is_none() {
                xa_air_r4jt_scan(fn_, blocks, al_wrap((b + 1)), nb, bi, idom, pred_cnt, def_m, inst_tgts, cons(blk, acc), chg)
            } else {
                let fs = xa_air_r4jt_facts(b, blocks, idom, pred_cnt, def_m, inst_tgts, HashMap::new(), HashMap::new(), 28);
                let eq_v = head(fs).get(nth(0, mj));
                let is_t = ((!eq_v.is_none()) && (eq_v == nth(1, mj)));
                let is_f = (
                    ((!eq_v.is_none()) && (!(eq_v == nth(1, mj)))) ||
                    tail(fs).contains_key(concat(nth(0, mj), concat(":", number_to_string(nth(1, mj)))))
                );
                let raw_ref = (if al_truthy(&(is_t)) { nth(2, mj) } else { nth(3, mj) });
                let tid = bi.get(xa_air_v_op_arg1(raw_ref).to_string());
                let t_ok = (
                    (!tid.is_none()) &&
                    (
                        (!inst_tgts.contains_key(xa_air_v_op_arg1(raw_ref).to_string())) &&
                        (
                            (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, tid)), "handler"))))) &&
                            (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, tid)), "loop-header")))))
                        )
                    )
                );
                if ((!(al_truthy(&(is_t)) || al_truthy(&(is_f)))) || (!al_truthy(&(t_ok)))) {
                    xa_air_r4jt_scan(fn_, blocks, al_wrap((b + 1)), nb, bi, idom, pred_cnt, def_m, inst_tgts, cons(blk, acc), chg)
                } else {
                    let pmap = xa_air_r2j_bind_params(nth(4, mj), xa_air_v_op_arg2(bref), HashMap::new());
                    let new_ref = head(xa_air_opt_subst_ops(vec![raw_ref], pmap, None));
                    let nbk = xa_air_mk_blk(
                        b,
                        xa_air_blk_name(blk),
                        xa_air_blk_params(blk),
                        xa_air_blk_insts(blk),
                        xa_air_mk_term("jump", vec![new_ref], xa_air_term_src(tm), None),
                        xa_air_blk_attrs(blk)
                    );
                    xa_air_r4jt_scan(fn_, blocks, al_wrap((b + 1)), nb, bi, idom, pred_cnt, def_m, inst_tgts, cons(nbk, acc), true)
                }
            }
        }
    }
}

// local
fn xa_air_r4jt_rounds(fn_: Val, rem: i64) -> Val {
    if (rem <= 0) {
        fn_
    } else {
        let blks = xa_air_fn_blocks(fn_);
        let nb = blks.len();
        if (nb < 4) {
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
                let def_m = nth(
                    0,
                    xa_air_r1_scan_blks(blks, 0, nb, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new())
                );
                let it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, HashMap::new());
                let r = xa_air_r4jt_scan(fn_, blks, 0, nb, bi, idom, pc, def_m, it, None, None);
                if (!al_truthy(&(tail(r)))) {
                    fn_
                } else {
                    xa_air_r4jt_rounds(xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn_, head(r))), al_wrap((rem - 1)))
                }
            }
        }
    }
}

// local
fn xa_air_r4jp_rounds(fn_: Val, seq: i64, rem: i64) -> Val {
    if (rem <= 0) {
        fn_
    } else {
        let blks = xa_air_fn_blocks(fn_);
        let nb = blks.len();
        if (nb < 4) {
            fn_
        } else {
            let bi = xa_air_fn_blkidx(fn_);
            let pri = xa_air_opt_blks_pri(blks, bi);
            let preds_m = nth(0, pri);
            let rpo = nth(1, pri);
            let idom = nth(2, pri);
            if (!(xa_list_len(rpo) == nb)) {
                fn_
            } else {
                let it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, HashMap::new());
                let hit = xa_air_r4jp_find(fn_, blks, 0, nb, bi, preds_m, idom, it);
                if hit.is_none() {
                    fn_
                } else {
                    let f1 = xa_air_r4jp_apply(fn_, blks, nb, hit, seq);
                    xa_air_r4jp_rounds(xa_air_r4jt_rounds(f1, 8), al_wrap((seq + 1)), al_wrap((rem - 1)))
                }
            }
        }
    }
}

/// Split a 1-inst `(l.eq x K)` + `br c T F` block `J(p0)` when EVERY predecessor `P` of `J` is `(jump (J arg))`
/// with dominating `r4jt-facts` resolving `x == K` or `x != K`, `T` & `F` each have sole pred `J` with 0 params, and
/// every use of `p0` lies in a block strictly dominated by `T` or `F` (eliminates duplicate `cons`/nil tag checks!).
// local
fn xa_air_r4sb_preds_resolved(ps: Val, v: Val, k: i64, jnm: Val, blocks: Vec<Val>, idom: Val, pc: Val, def_m: Val, it: Val, acc: Val) -> Val {
    if ps.is_none() {
        cons(true, acc)
    } else {
        let p = head(ps);
        let pblk = al_vec_ref(blocks, p);
        let ptm = xa_air_blk_term(pblk);
        if (ptm.is_none() ||
            (!(xa_air_term_op(ptm).to_string() == "jump")) ||
            (!xa_air_term_attrs(ptm).is_none())) {
            cons(None, acc)
        } else {
            let bref = head(xa_air_term_args(ptm));
            let fs = if (xa_air_v_op_arg1(bref).to_string() == jnm) {
                xa_air_r4jt_facts(p, blocks, idom, pc, def_m, it, HashMap::new(), HashMap::new(), 24)
            } else {
                None
            };
            let eq_v = (if fs.is_none() { None } else { head(fs).get(v) });
            let is_t = ((!eq_v.is_none()) && (eq_v == k));
            let is_f = (
                (!fs.is_none()) &&
                (
                    ((!eq_v.is_none()) && (!(eq_v == k))) ||
                    tail(fs).contains_key(concat(v, concat(":", number_to_string(k))))
                )
            );
            if (al_truthy(&(is_t)) || al_truthy(&(is_f))) {
                xa_air_r4sb_preds_resolved(tail(ps), v, k, jnm, blocks, idom, pc, def_m, it, map_put(acc, p, cons(is_t, xa_air_v_op_arg2(bref))))
            } else {
                cons(None, acc)
            }
        }
    }
}

// local
fn xa_air_r4sb_uses_split_ok(blocks: Vec<Val>, b: i64, nb: i64, jid: i64, tid: i64, fid: i64, idom: Val, p0nm: Val) -> Val {
    if (b >= nb) {
        true
    } else if ((b == jid) || (!(al_truthy(&(xa_air_r4jp_uses_in_p(vec![b], blocks, p0nm)))))) {
        xa_air_r4sb_uses_split_ok(blocks, al_wrap((b + 1)), nb, jid, tid, fid, idom, p0nm)
    } else if (al_truthy(&(xa_air_r1_dom_p(tid, b, idom, nb))) ||
        al_truthy(&(xa_air_r1_dom_p(fid, b, idom, nb)))) {
        xa_air_r4sb_uses_split_ok(blocks, al_wrap((b + 1)), nb, jid, tid, fid, idom, p0nm)
    } else {
        None
    }
}

// local
fn xa_air_r4sb_preds_ok(ps: Val, jid: i64, tid: i64, fid: i64, idom: Val, nb: i64) -> Val {
    if ps.is_none() {
        true
    } else if ((head(ps) == jid) ||
        al_truthy(&(xa_air_r1_dom_p(tid, head(ps), idom, nb))) ||
        al_truthy(&(xa_air_r1_dom_p(fid, head(ps), idom, nb)))) {
        None
    } else {
        xa_air_r4sb_preds_ok(tail(ps), jid, tid, fid, idom, nb)
    }
}

// local
fn xa_air_r4sb_find(fn_: Val, blocks: Vec<Val>, jid: i64, nb: i64, bi: Val, preds_m: Val, pc: Val, idom: Val, def_m: Val, it: Val) -> Val {
    if (jid >= nb) {
        None
    } else {
        let jblk = al_vec_ref(blocks, jid);
        let iv = xa_air_blk_insts(jblk);
        let tm = xa_air_blk_term(jblk);
        let jps = xa_air_blk_params(jblk);
        let jat = xa_air_blk_attrs(jblk);
        let jnm = xa_air_blk_name(jblk).to_string();
        let ps = preds_m.get(jid);
        if ((!(iv.len() == 1)) ||
            tm.is_none() ||
            (!(xa_air_term_op(tm).to_string() == "br")) ||
            (!xa_air_term_attrs(tm).is_none()) ||
            (!(xa_list_len(jps) == 1)) ||
            ps.is_none() ||
            al_truthy(&(xa_air_v_has_attr_p(jat, "handler"))) ||
            al_truthy(&(xa_air_v_has_attr_p(jat, "loop-header"))) ||
            it.contains_key(jnm)) {
            xa_air_r4sb_find(fn_, blocks, al_wrap((jid + 1)), nb, bi, preds_m, pc, idom, def_m, it)
        } else {
            let ci = iv[0];
            let cd = xa_air_r4_one_dst(ci);
            let cas = xa_air_inst_args(ci);
            let tas = xa_air_term_args(tm);
            let p0 = head(jps);
            let p0nm = xa_air_v_param_name(p0);
            if (!((!cd.is_none()) &&
                xa_air_inst_facts(ci).is_none() &&
                (xa_air_inst_op(ci).to_string() == "l.eq") &&
                (xa_list_len(cas) == 2) &&
                al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var")) &&
                (!(xa_air_v_op_arg1(nth(0, cas)) == p0nm)) &&
                al_eq(xa_air_v_op_tag(nth(1, cas)), sym("imm-i")) &&
                al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, cas))))) &&
                (xa_list_len(tas) >= 3) &&
                al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) &&
                (xa_air_v_op_arg1(nth(0, tas)) == cd) &&
                al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) &&
                (xa_air_v_op_arg2(nth(1, tas))).is_none() &&
                al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")) &&
                (xa_air_v_op_arg2(nth(2, tas))).is_none())) {
                xa_air_r4sb_find(fn_, blocks, al_wrap((jid + 1)), nb, bi, preds_m, pc, idom, def_m, it)
            } else {
                let tid = bi.get((xa_air_v_op_arg1(nth(1, tas))).to_string());
                let fid = bi.get((xa_air_v_op_arg1(nth(2, tas))).to_string());
                if (tid.is_none() ||
                    fid.is_none() ||
                    (tid == fid) ||
                    (tid == jid) ||
                    (fid == jid) ||
                    (!(pc.get(tid) == 1)) ||
                    (!(pc.get(fid) == 1)) ||
                    it.contains_key((xa_air_blk_name(al_vec_ref(blocks, tid))).to_string()) ||
                    it.contains_key((xa_air_blk_name(al_vec_ref(blocks, fid))).to_string()) ||
                    al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, tid)), "handler"))) ||
                    al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, fid)), "handler"))) ||
                    al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, tid)), "loop-header"))) ||
                    al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, fid)), "loop-header"))) ||
                    pairp(xa_air_blk_params(al_vec_ref(blocks, tid))) ||
                    pairp(xa_air_blk_params(al_vec_ref(blocks, fid))) ||
                    (!(al_truthy(&(xa_air_r4sb_preds_ok(ps, jid, tid, fid, idom, nb))))) ||
                    (!(al_truthy(&(xa_air_r4jt_no_esc(blocks, 0, nb, jid, map_put(HashMap::new(), cd, true)))))) ||
                    (!(al_truthy(&(xa_air_r2u_facts_clean_p(fn_, blocks, map_put(map_put(HashMap::new(), p0nm, true), cd, true)))))) ||
                    (!(al_truthy(&(xa_air_r4sb_uses_split_ok(blocks, 0, nb, jid, tid, fid, idom, p0nm)))))) {
                    xa_air_r4sb_find(fn_, blocks, al_wrap((jid + 1)), nb, bi, preds_m, pc, idom, def_m, it)
                } else {
                    let pr = xa_air_r4sb_preds_resolved(ps, xa_air_v_op_arg1(nth(0, cas)), xa_air_v_op_arg1(nth(1, cas)), jnm, blocks, idom, pc, def_m, it, HashMap::new());
                    if al_truthy(&(head(pr))) {
                        vec![jid, tid, fid, p0, tail(pr)]
                    } else {
                        xa_air_r4sb_find(fn_, blocks, al_wrap((jid + 1)), nb, bi, preds_m, pc, idom, def_m, it)
                    }
                }
            }
        }
    }
}

// local
fn xa_air_r4sb_rw_blks(blocks: Vec<Val>, b: i64, nb: i64, tid: i64, fid: i64, tnm: Val, fnm: Val, idom: Val, p0nm: Val, pt: Val, pf: Val, p0ty: Val, pmap: Val, acc: Val) -> Val {
    if (b >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let blk = al_vec_ref(blocks, b);
        let tm = xa_air_blk_term(blk);
        if pmap.contains_key(b) {
            let ent = pmap.get(b);
            let tn = (if al_truthy(&(head(ent))) { tnm } else { fnm });
            let tm1 = xa_air_mk_term("jump", vec![vec![sym("blk-ref"), tn, tail(ent)]], xa_air_term_src(tm), None);
            xa_air_r4sb_rw_blks(blocks, al_wrap((b + 1)), nb, tid, fid, tnm, fnm, idom, p0nm, pt, pf, p0ty, pmap, cons(
                xa_air_mk_blk(
                    b,
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    xa_air_blk_insts(blk),
                    tm1,
                    xa_air_blk_attrs(blk)
                ),
                acc
            ))
        } else if (al_truthy(&(xa_air_r1_dom_p(tid, b, idom, nb))) ||
            al_truthy(&(xa_air_r1_dom_p(fid, b, idom, nb)))) {
            let is_t = xa_air_r1_dom_p(tid, b, idom, nb);
            let sm = map_put(HashMap::new(), p0nm, vec![sym("var"), (if al_truthy(&(is_t)) { pt } else { pf })]);
            let ps1 = (if (b == tid) { vec![vec![pt, p0ty]] } else { (if (b == fid) { vec![vec![pf, p0ty]] } else { xa_air_blk_params(blk) }) });
            let iv1 = xa_air_r2rl_sub_insts(xa_air_blk_insts(blk), sm);
            let tm1 = if tm.is_none() {
                None
            } else {
                xa_air_mk_term(
                    xa_air_term_op(tm),
                    xa_air_opt_subst_ops(xa_air_term_args(tm), sm, None),
                    xa_air_term_src(tm),
                    xa_air_term_attrs(tm)
                )
            };
            xa_air_r4sb_rw_blks(blocks, al_wrap((b + 1)), nb, tid, fid, tnm, fnm, idom, p0nm, pt, pf, p0ty, pmap, cons(xa_air_mk_blk(b, xa_air_blk_name(blk), ps1, iv1, tm1, xa_air_blk_attrs(blk)), acc))
        } else {
            xa_air_r4sb_rw_blks(blocks, al_wrap((b + 1)), nb, tid, fid, tnm, fnm, idom, p0nm, pt, pf, p0ty, pmap, cons(blk, acc))
        }
    }
}

// local
fn xa_air_r4sb_rounds(fn_: Val, seq: i64, rem: i64) -> Val {
    if (rem <= 0) {
        fn_
    } else {
        let blks = xa_air_fn_blocks(fn_);
        let nb = blks.len();
        if (nb < 4) {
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
                let pc = xa_air_opt_l_dp_pred_counts(blks, 0, nb, bi, HashMap::new());
                let def_m = nth(
                    0,
                    xa_air_r1_scan_blks(blks, 0, nb, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new())
                );
                let it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, HashMap::new());
                let hit = xa_air_r4sb_find(fn_, blks, 0, nb, bi, preds_m, pc, idom, def_m, it);
                if hit.is_none() {
                    fn_
                } else {
                    let tid = nth(1, hit);
                    let fid = nth(2, hit);
                    let p0 = nth(3, hit);
                    let p0nm = xa_air_v_param_name(p0);
                    let p0ty = xa_air_v_param_type(p0);
                    let tnm = (xa_air_blk_name(al_vec_ref(blks, tid))).to_string();
                    let fnm = (xa_air_blk_name(al_vec_ref(blks, fid))).to_string();
                    let pt = xa_air_opt_loop_fresh_blk("_r4sbt_", "", seq, vt, HashMap::new());
                    let pf = xa_air_opt_loop_fresh_blk("_r4sbf_", "", seq, vt, map_put(HashMap::new(), pt, true));
                    let b1 = xa_air_r4sb_rw_blks(blks, 0, nb, tid, fid, tnm, fnm, idom, p0nm, pt, pf, p0ty, nth(4, hit), None);
                    xa_air_r4sb_rounds(xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn_, b1)), al_wrap((seq + 1)), al_wrap((rem - 1)))
                }
            }
        }
    }
}

pub fn xa_air_opt_r4_push_jparam_fn(fn_: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) {
        fn_
    } else {
        let f1 = xa_air_r4jp_rounds(fn_, 0, 32);
        let f1b = if al_eq(f1, fn_) {
            fn_
        } else {
            xa_air_opt_l_fn_core(xa_air_opt_l_cfg_dce(xa_air_r4jt_rounds(f1, 8)))
        };
        let f2 = (if al_eq(f1b, fn_) { fn_ } else { xa_air_r4sb_rounds(f1b, 0, 12) });
        if al_eq(f2, fn_) {
            fn_
        } else {
            xa_air_opt_l_fn_core(xa_air_opt_l_cfg_dce(f2))
        }
    }
}

/// Collect reachable subgraph from `base-id`, verifying <= 36 blocks, <= 110 insts, zero user calls,
/// no reach back to `0` or `rec-id`, no handlers, no `inst-tgts`, and matching `nrets` on every `ret`.
// local
fn xa_air_r4ml_scan_base(wl: Val, rec_id: i64, nrets: i64, blocks: Vec<Val>, bi: Val, inst_tgts: Val, bset: Val, icnt: i64) -> Val {
    if wl.is_none() {
        vec![true, bset]
    } else {
        let b = head(wl);
        if ((b == 0) || (b == rec_id)) {
            vec![None, bset]
        } else if bset.contains_key(b) {
            xa_air_r4ml_scan_base(tail(wl), rec_id, nrets, blocks, bi, inst_tgts, bset, icnt)
        } else if (bset.len() >= 36) {
            vec![None, bset]
        } else {
            let blk = al_vec_ref(blocks, b);
            let iv = xa_air_blk_insts(blk);
            let tm = xa_air_blk_term(blk);
            let ic1 = al_wrap((icnt + iv.len()));
            let top = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
            if ((ic1 > 110) ||
                al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))) ||
                inst_tgts.contains_key(xa_air_blk_name(blk).to_string()) ||
                (!(al_truthy(&(xa_air_r4ml_insts_ok(iv, 0, iv.len()))))) ||
                tm.is_none() ||
                (top == "tailcall") ||
                (top == "tailcall.ind") ||
                al_truthy(&(xa_air_r4sp_has_swarm_p(xa_air_term_args(tm)))) ||
                ((top == "ret") && (!(xa_list_len(xa_air_term_args(tm)) == nrets)))) {
                vec![None, bset]
            } else {
                let tgs = xa_air_r2eq_targs(xa_air_term_args(tm), bi, None);
                xa_air_r4ml_scan_base(xa_rev_prepend(tgs, tail(wl)), rec_id, nrets, blocks, bi, inst_tgts, map_put(bset, b, true), ic1)
            }
        }
    }
}

// local
fn xa_air_r4ml_insts_ok(iv: Vec<Val>, i: i64, n: i64) -> Val {
    if (i >= n) {
        true
    } else {
        let op = (xa_air_inst_op(al_vec_ref(iv, i))).to_string();
        if ((op == "call") || (op == "call.u") || (op == "call.ind")) {
            None
        } else {
            xa_air_r4ml_insts_ok(iv, al_wrap((i + 1)), n)
        }
    }
}

/// Match entry block `b0`: `(= (vb i64) (l.val.bits p_k))` + `(= (c b1) (l.eq vb (i K)))` + `(br c base rec)` (or vice versa).
// local
fn xa_air_r4ml_match_entry(fn_: Val, blocks: Vec<Val>, bi: Val, inst_tgts: Val) -> Val {
    let b0 = blocks[0];
    let iv = xa_air_blk_insts(b0);
    let tm = xa_air_blk_term(b0);
    let ps = xa_air_blk_params(b0);
    let nrets = xa_list_len(xa_air_fn_rets(fn_));
    if ((!(iv.len() == 2)) ||
        tm.is_none() ||
        (!(xa_air_term_op(tm).to_string() == "br")) ||
        (!xa_air_term_attrs(tm).is_none()) ||
        (nrets < 2)) {
        None
    } else {
        let i0 = iv[0];
        let i1 = iv[1];
        let tas = xa_air_term_args(tm);
        let d0 = xa_air_r4_one_dst(i0);
        let d1 = xa_air_r4_one_dst(i1);
        if ((!d0.is_none()) &&
            (!d1.is_none()) &&
            xa_air_inst_facts(i0).is_none() &&
            xa_air_inst_facts(i1).is_none() &&
            (xa_air_inst_op(i0).to_string() == "l.val.bits") &&
            (xa_air_inst_op(i1).to_string() == "l.eq") &&
            (xa_list_len(xa_air_inst_args(i0)) == 1) &&
            al_eq(xa_air_v_op_tag(head(xa_air_inst_args(i0))), sym("var")) &&
            (xa_list_len(xa_air_inst_args(i1)) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(i1))), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, xa_air_inst_args(i1))) == d0) &&
            al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(i1))), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, xa_air_inst_args(i1)))))) &&
            (xa_list_len(tas) >= 3) &&
            al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, tas)) == d1) &&
            al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) &&
            (xa_air_v_op_arg2(nth(1, tas))).is_none() &&
            al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")) &&
            (xa_air_v_op_arg2(nth(2, tas))).is_none()) {
            let pnm = xa_air_v_op_arg1(head(xa_air_inst_args(i0)));
            let pidx = xa_air_r4sp_find_iv_pos(ps, pnm, 0);
            let kval = xa_air_v_op_arg1(nth(1, xa_air_inst_args(i1)));
            let tid = bi.get((xa_air_v_op_arg1(nth(1, tas))).to_string());
            let fid = bi.get((xa_air_v_op_arg1(nth(2, tas))).to_string());
            if ((pidx < 0) || tid.is_none() || fid.is_none() || (tid == fid) || (tid == 0) || (fid == 0)) {
                None
            } else {
                let sb = xa_air_r4ml_scan_base(vec![tid], fid, nrets, blocks, bi, inst_tgts, HashMap::new(), 0);
                if (al_truthy(&(nth(0, sb))) &&
                    ((nth(1, sb)).len() > 0) &&
                    (!(al_truthy(&(xa_air_r4jp_uses_in_p(map_keys(nth(1, sb)), blocks, d1)))))) {
                    vec![pidx, kval, tid, fid, nth(1, sb), d0]
                } else {
                    None
                }
            }
        } else {
            None
        }
    }
}

/// Accept ONLY `nil`, `("abi" ...)`, or `("mv-exact" ...)` calling-convention attrs on self-recursive `call`
/// (fail-closed on any unwind/EH/handler/unknown call-site attribute!).
// local
fn xa_air_r4ml_call_attrs_ok(attrs: Val) -> Val {
    if attrs.is_none() {
        true
    } else if (pairp(head(attrs)) &&
        ((head(head(attrs)).to_string() == "abi") || (head(head(attrs)).to_string() == "mv-exact"))) {
        xa_air_r4ml_call_attrs_ok(tail(attrs))
    } else {
        None
    }
}

/// Find a self-recursive `call` instruction in `rec-id` matching `fname` with exact arity `np`, `nrets` dsts, and no EH attrs.
// local
fn xa_air_r4ml_find_call(iv: Vec<Val>, i: i64, n: i64, fname: Val, np: i64, nrets: i64) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        if ((op == "call") &&
            (xa_list_len(xa_air_inst_dsts(ins)) == nrets) &&
            pairp(as_) &&
            al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) &&
            (xa_air_v_op_arg1(head(as_)).to_string() == fname) &&
            (xa_list_len(tail(as_)) == np) &&
            xa_air_inst_facts(ins).is_none() &&
            al_truthy(&(xa_air_r4ml_call_attrs_ok(xa_air_inst_attrs(ins))))) {
            cons(i, ins)
        } else {
            xa_air_r4ml_find_call(iv, al_wrap((i + 1)), n, fname, np, nrets)
        }
    }
}

/// Clone all blocks in `bbids` with renamed defs/blocks, substituting entry params -> `cargs` and `d0 -> vb-nm`,
/// and rewriting every `(ret vs...)` to `(jump cont-nm vs...)`.
// local
fn xa_air_r4ml_clone_blks(bbids: Val, blocks: Vec<Val>, vren: Val, bset_n: Val, sfx: Val, pmap: Val, cont_nm: Val, acc: Val) -> Val {
    if bbids.is_none() {
        reverse(acc)
    } else {
        let b = head(bbids);
        let blk = al_vec_ref(blocks, b);
        let bnm = concat(xa_air_blk_name(blk).to_string(), sfx);
        let ps1 = xa_air_r4ml_ren_params(xa_air_blk_params(blk), vren, None);
        let iv0 = xa_air_r2u_ren_insts(
            xa_air_blk_insts(blk),
            0,
            xa_air_blk_insts(blk).len(),
            vren,
            bset_n,
            "",
            "",
            sfx,
            None
        );
        let iv1 = xa_air_r2rl_sub_insts(iv0, pmap);
        let tm = xa_air_blk_term(blk);
        let top = xa_air_term_op(tm).to_string();
        let targs1 = xa_air_opt_subst_ops(
            xa_air_r2u_ren_ops(xa_air_term_args(tm), vren, bset_n, "", "", sfx, None),
            pmap,
            None
        );
        let tm1 = if (top == "ret") {
            xa_air_mk_term("jump", vec![vec![sym("blk-ref"), cont_nm, targs1]], None, None)
        } else {
            xa_air_mk_term(top, targs1, xa_air_term_src(tm), xa_air_term_attrs(tm))
        };
        xa_air_r4ml_clone_blks(tail(bbids), blocks, vren, bset_n, sfx, pmap, cont_nm, cons(xa_air_mk_blk(-1, bnm, ps1, iv1, tm1, xa_air_r2u_strip_lh(xa_air_blk_attrs(blk), None)), acc))
    }
}

// local
fn xa_air_r4ml_ren_params(ps: Val, vren: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        let p = head(ps);
        let nm = xa_air_v_param_name(p);
        let nnm = (if vren.contains_key(nm) { vren.get(nm) } else { nm });
        xa_air_r4ml_ren_params(tail(ps), vren, cons(
            (if (xa_list_len(p) >= 3) { vec![nnm, nth(1, p), nth(2, p)] } else { vec![nnm, nth(1, p)] }),
            acc
        ))
    }
}

// local
fn xa_air_r4ml_mk_fresh_dsts(dsts: Val, vt: Val, taken: Val, k: i64, ds_acc: Val, vs_acc: Val) -> Val {
    if dsts.is_none() {
        vec![reverse(ds_acc), reverse(vs_acc), taken]
    } else {
        let d = head(dsts);
        let ty = xa_air_v_dst_type(d);
        let nm = xa_air_opt_loop_fresh_blk("_r4mr_", "", k, vt, taken);
        xa_air_r4ml_mk_fresh_dsts(tail(dsts), vt, map_put(taken, nm, true), al_wrap((k + 1)), cons(vec![nm, ty], ds_acc), cons(vec![sym("var"), nm], vs_acc))
    }
}

pub fn xa_air_opt_r4_rec_mv_leaf_fn(fn_: Val) -> Val {
    let at = xa_air_fn_attrs(fn_);
    if ((!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) ||
        al_truthy(&(xa_air_v_has_attr_p(at, "opt-size"))) ||
        al_truthy(&(xa_air_v_has_attr_p(at, "wproof-body"))) ||
        al_truthy(&(xa_air_v_has_attr_p(at, "ffi-export"))) ||
        (!(al_truthy(&(xa_air_v_has_attr_p(at, "closed-world"))) ||
            al_truthy(&(xa_air_v_has_attr_p(at, "mod-local")))))) {
        fn_
    } else {
        let blocks = xa_air_fn_blocks(fn_);
        let nb = blocks.len();
        let bi = xa_air_fn_blkidx(fn_);
        let vt = xa_air_fn_valtbl(fn_);
        if ((nb < 3) || (!(al_truthy(&(xa_air_r4_no_reg_p(blocks, 0, nb)))))) {
            fn_
        } else {
            let it = xa_air_dbp_inst_tgts_blks(blocks, 0, nb, HashMap::new());
            let spec = xa_air_r4ml_match_entry(fn_, blocks, bi, it);
            if spec.is_none() {
                fn_
            } else {
                let pidx = nth(0, spec);
                let kval = nth(1, spec);
                let base_id = nth(2, spec);
                let rec_id = nth(3, spec);
                let bset = nth(4, spec);
                let d0_nm = nth(5, spec);
                let bbids = map_keys(bset);
                let rblk = al_vec_ref(blocks, rec_id);
                let riv = xa_air_blk_insts(rblk);
                let hit = xa_air_r4ml_find_call(riv, 0, riv.len(), xa_air_fn_name(fn_).to_string(), xa_list_len(xa_air_fn_params(fn_)), xa_list_len(xa_air_fn_rets(fn_)));
                if hit.is_none() {
                    fn_
                } else {
                    let idx = head(hit);
                    let cins = tail(hit);
                    let cargs = tail(xa_air_inst_args(cins));
                    let ds = xa_air_r2eq_dset(bbids, blocks, HashMap::new(), HashMap::new());
                    let dset = head(ds);
                    let bset_n = tail(ds);
                    let pmap0 = xa_air_r2j_bind_params(xa_air_blk_params(blocks[0]), cargs, HashMap::new());
                    if ((!(al_truthy(&(xa_air_r2u_facts_clean_p(fn_, blocks, dset))))) ||
                        (!(al_truthy(&(xa_air_r2u_facts_clean_p(fn_, blocks, pmap0)))))) {
                        fn_
                    } else {
                        let sfx = xa_air_r2_pick_sfx("_r4ml", map_keys(dset), map_keys(bset_n), vt, bi, 0);
                        let vren = xa_air_r2u_build_vren(map_keys(dset), sfx, HashMap::new());
                        let vb_nm = xa_air_opt_loop_fresh_blk("_r4mb_", "", 0, vt, HashMap::new());
                        let cmp_nm = xa_air_opt_loop_fresh_blk("_r4mc_", "", 0, vt, map_put(HashMap::new(), vb_nm, true));
                        let slow_nm = xa_air_opt_loop_fresh_blk("r4ml_sl_", "", 0, bi, HashMap::new());
                        let cont_nm = xa_air_opt_loop_fresh_blk("r4ml_ct_", "", 0, bi, map_put(HashMap::new(), slow_nm, true));
                        let pmap = map_put(pmap0, d0_nm, vec![sym("var"), vb_nm]);
                        let pre_is = reverse(xa_air_opt_gvn_prefix(riv, 0, idx, None));
                        let chk_is = vec![
                            xa_air_mk_inst(vec![vec![vb_nm, "i64"]], "l.val.bits", vec![nth(pidx, cargs)], None, None, None),
                            xa_air_mk_inst(
                                vec![vec![cmp_nm, "b1"]],
                                "l.eq",
                                vec![vec![sym("var"), vb_nm], vec![sym("imm-i"), kval]],
                                None,
                                None,
                                None
                            )
                        ];
                        let nb_head = xa_air_mk_blk(
                            rec_id,
                            xa_air_blk_name(rblk),
                            xa_air_blk_params(rblk),
                            xa_air_list_to_vec(xa_append_fast(pre_is, chk_is)),
                            xa_air_mk_term(
                                "br",
                                vec![
                                    vec![sym("var"), cmp_nm],
                                    vec![sym("blk-ref"), concat((xa_air_blk_name(al_vec_ref(blocks, base_id))).to_string(), sfx), None],
                                    vec![sym("blk-ref"), slow_nm, None]
                                ],
                                None,
                                None
                            ),
                            xa_air_blk_attrs(rblk)
                        );
                        let post_is = xa_air_r1_vec_slice(riv, al_wrap((idx + 1)), riv.len(), None);
                        let nb_cont = xa_air_mk_blk(
                            -1,
                            cont_nm,
                            xa_air_inst_dsts(cins),
                            post_is,
                            xa_air_blk_term(rblk),
                            xa_air_r2u_strip_lh(xa_air_blk_attrs(rblk), None)
                        );
                        let fd = xa_air_r4ml_mk_fresh_dsts(xa_air_inst_dsts(cins), vt, map_put(map_put(HashMap::new(), vb_nm, true), cmp_nm, true), 0, None, None);
                        let cins2 = xa_air_mk_inst(
                            nth(0, fd),
                            xa_air_inst_op(cins),
                            xa_air_inst_args(cins),
                            None,
                            xa_air_inst_src(cins),
                            xa_air_inst_attrs(cins)
                        );
                        let nb_slow = xa_air_mk_blk(
                            -1,
                            slow_nm,
                            None,
                            xa_air_list_to_vec(vec![cins2]),
                            xa_air_mk_term("jump", vec![vec![sym("blk-ref"), cont_nm, nth(1, fd)]], None, None),
                            None
                        );
                        let clones = xa_air_r4ml_clone_blks(bbids, blocks, vren, bset_n, sfx, pmap, cont_nm, None);
                        let b1 = xa_air_r2_apply_edits(blocks, 0, nb, map_put(HashMap::new(), rec_id, nb_head), None);
                        let b2 = xa_air_opt_l_append_blks(b1, 0, nb, xa_append_fast(clones, vec![nb_slow, nb_cont]), None);
                        xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn_, b2))
                    }
                }
            }
        }
    }
}

/// Classify signed range width (in bits of magnitude) ONLY for `i64` values:
///   `sext` of `i32`/`i16`/`i8` -> 32; `add`/`sub` -> max+1; `sdiv` -> w0+1 (sound even for `INT_MIN / -1`!).
/// Any `i64` value with width `<= 58` guarantees `(x << 3) >> 3 == x` with ZERO overflow!
// local
fn xa_air_r4s3_scan_inst(vt: Val, iv: Vec<Val>, i: i64, n: i64, bw: Val, sh_m: Val, as_m: Val) -> Val {
    if (i >= n) {
        vec![bw, sh_m, as_m]
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let d = xa_air_r4_one_dst(ins);
        let is_i64 = ((!d.is_none()) && (xa_air_v_dst_type(head(xa_air_inst_dsts(ins))).to_string() == "i64"));
        if (!al_truthy(&(is_i64))) {
            xa_air_r4s3_scan_inst(vt, iv, al_wrap((i + 1)), n, bw, sh_m, as_m)
        } else {
            let w = (if ((op == "l.sext") &&
                (xa_list_len(as_) == 2) &&
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
                ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "i64") &&
                al_truthy(&({
                    let sty = (xa_air_v_op_type(nth(1, as_), vt)).to_string();
                    ((sty == "i32") || ((sty == "i16") || ((sty == "i8") || (sty == "b1"))))
                }))) { 32 } else { (if ((op == "l.sar") &&
                (xa_list_len(as_) == 2) &&
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
                al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))))) { {
                let k = xa_air_v_op_arg1(nth(1, as_));
                let w0 = xa_air_r4s3_op_w(nth(0, as_), bw);
                if ((k < 0) || (k >= 64)) {
                    0
                } else if (k >= 32) {
                    32
                } else if ((w0 > 0) && (k > 0)) {
                    if (w0 > k) {
                        al_wrap((w0 - k))
                    } else {
                        1
                    }
                } else if (k >= 6) {
                    al_wrap((64 - k))
                } else {
                    0
                }
            } } else { (if ((op == "l.shl") &&
                (xa_list_len(as_) == 2) &&
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
                al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))))) { {
                let k = xa_air_v_op_arg1(nth(1, as_));
                let w0 = xa_air_r4s3_op_w(nth(0, as_), bw);
                if ((w0 > 0) && (k >= 0) && (k < 64) && (al_wrap((w0 + k)) <= 58)) {
                    al_wrap((w0 + k))
                } else {
                    0
                }
            } } else { (if (((op == "l.add") || (op == "l.sub")) && (xa_list_len(as_) == 2)) { {
                let w0 = xa_air_r4s3_op_w(nth(0, as_), bw);
                let w1 = xa_air_r4s3_op_w(nth(1, as_), bw);
                let mx = (if (w0 > w1) { w0 } else { w1 });
                if ((w0 > 0) && (w1 > 0) && (mx < 56)) {
                    al_wrap((mx + 1))
                } else {
                    0
                }
            } } else { (if ((op == "l.sdiv") && (xa_list_len(as_) == 2)) { {
                let w0 = xa_air_r4s3_op_w(nth(0, as_), bw);
                if ((w0 > 0) && (w0 <= 55)) {
                    al_wrap((w0 + 1))
                } else {
                    0
                }
            } } else { 0 }) }) }) }) });
            let bw1 = (if (w > 0) { map_put(bw, d, w) } else { bw });
            let sh1 = if ((op == "l.shl") &&
                    (xa_list_len(as_) == 2) &&
                    al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                    al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
                    al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))))) {
                map_put(sh_m, d, cons(xa_air_v_op_arg1(nth(0, as_)), xa_air_v_op_arg1(nth(1, as_))))
            } else {
                sh_m
            };
            let as1 = if (((op == "l.add") || (op == "l.sub")) && (xa_list_len(as_) == 2)) {
                map_put(as_m, d, vec![op, nth(0, as_), nth(1, as_)])
            } else {
                as_m
            };
            xa_air_r4s3_scan_inst(vt, iv, al_wrap((i + 1)), n, bw1, sh1, as1)
        }
    }
}

// local
fn xa_air_r4s3_op_w(op: Val, bw: Val) -> Val {
    let tg = xa_air_v_op_tag(op);
    if al_eq(tg, sym("var")) {
        let w = bw.get(xa_air_v_op_arg1(op));
        if w.is_none() {
            0
        } else {
            w
        }
    } else if al_eq(tg, sym("imm-i")) {
        let v = xa_air_v_op_arg1(op);
        if (al_truthy(&(xa_air_s3_fixnum_p(v))) && (v >= -2147483648) && (v <= 2147483647)) {
            32
        } else {
            0
        }
    } else {
        0
    }
}

// local
fn xa_air_r4s3_prop_edge(ps: Val, args: Val, bw: Val, pm: Val) -> Val {
    if (ps.is_none() || args.is_none()) {
        pm
    } else {
        let nm = xa_air_v_param_name(head(ps));
        let w = xa_air_r4s3_op_w(head(args), bw);
        let old = pm.get(nm);
        let nw = (if (w <= 0) { -1 } else { (if old.is_none() { w } else { (if (old < 0) { -1 } else { (if (w > old) { w } else { old }) }) }) });
        xa_air_r4s3_prop_edge(tail(ps), tail(args), bw, map_put(pm, nm, nw))
    }
}

// local
fn xa_air_r4s3_prop_ops(ops: Val, blocks: Vec<Val>, bi: Val, bw: Val, pm: Val) -> Val {
    if ops.is_none() {
        pm
    } else {
        let a = head(ops);
        let tg = xa_air_v_op_tag(a);
        if al_eq(tg, sym("blk-ref")) {
            let tid = bi.get(xa_air_v_op_arg1(a).to_string());
            xa_air_r4s3_prop_ops(tail(ops), blocks, bi, bw, if tid.is_none() {
                pm
            } else {
                xa_air_r4s3_prop_edge(xa_air_blk_params(al_vec_ref(blocks, tid)), xa_air_v_op_arg2(a), bw, pm)
            })
        } else if al_eq(tg, sym("sw-arm")) {
            xa_air_r4s3_prop_ops(cons(nth(2, a), tail(ops)), blocks, bi, bw, pm)
        } else {
            xa_air_r4s3_prop_ops(tail(ops), blocks, bi, bw, pm)
        }
    }
}

// local
fn xa_air_r4s3_all_preds_seen(ps: Val, seen: Val) -> Val {
    if ps.is_none() {
        true
    } else if seen.contains_key(head(ps)) {
        xa_air_r4s3_all_preds_seen(tail(ps), seen)
    } else {
        None
    }
}

// local
fn xa_air_r4s3_merge_blk_ps(ps: Val, pm: Val, bw: Val) -> Val {
    if ps.is_none() {
        bw
    } else {
        let k = xa_air_v_param_name(head(ps));
        let ty = xa_air_v_param_type(head(ps)).to_string();
        let w = pm.get(k);
        xa_air_r4s3_merge_blk_ps(tail(ps), pm, (if ((ty == "i64") && (!w.is_none()) && (w > 0)) { map_put(bw, k, w) } else { bw }))
    }
}

// local
fn xa_air_r4s3_scan_rpo(rpo: Val, blocks: Vec<Val>, vt: Val, bi: Val, preds_m: Val, it: Val, seen: Val, bw: Val, sh_m: Val, as_m: Val, pm: Val) -> Val {
    if rpo.is_none() {
        vec![bw, sh_m, as_m]
    } else {
        let bid = head(rpo);
        let blk = al_vec_ref(blocks, bid);
        let iv = xa_air_blk_insts(blk);
        let tm = xa_air_blk_term(blk);
        let ps = xa_air_blk_params(blk);
        let bw0 = if (pairp(ps) &&
                (bid > 0) &&
                (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))))) &&
                (!it.contains_key(xa_air_blk_name(blk).to_string())) &&
                al_truthy(&(xa_air_r4s3_all_preds_seen(preds_m.get(bid), seen)))) {
            xa_air_r4s3_merge_blk_ps(ps, pm, bw)
        } else {
            bw
        };
        let r = xa_air_r4s3_scan_inst(vt, iv, 0, iv.len(), bw0, sh_m, as_m);
        let pm1 = if tm.is_none() {
            pm
        } else {
            xa_air_r4s3_prop_ops(xa_air_term_args(tm), blocks, bi, nth(0, r), pm)
        };
        xa_air_r4s3_scan_rpo(tail(rpo), blocks, vt, bi, preds_m, it, map_put(seen, bid, true), nth(0, r), nth(1, r), nth(2, r), pm1)
    }
}

/// Rewrite exact `i64` `(l.sar x (i 3))` in one block using proven range widths `bw`, `sh-m`, `as-m`.
// local
fn xa_air_r4s3_rw_insts(iv: Vec<Val>, i: i64, n: i64, bw: Val, sh_m: Val, as_m: Val, vt: Val, taken: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        vec![(if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { iv }), taken, chg]
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let d = xa_air_r4_one_dst(ins);
        if (!((op == "l.sar") &&
            (!d.is_none()) &&
            xa_air_inst_facts(ins).is_none() &&
            (xa_air_v_dst_type(head(xa_air_inst_dsts(ins))).to_string() == "i64") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == 3))) {
            xa_air_r4s3_rw_insts(iv, al_wrap((i + 1)), n, bw, sh_m, as_m, vt, taken, cons(ins, acc), chg)
        } else {
            let x = xa_air_v_op_arg1(nth(0, as_));
            let sh = sh_m.get(x);
            let a3 = as_m.get(x);
            if ((!sh.is_none()) &&
                (tail(sh) == 3) &&
                al_truthy(&({
                    let wy = bw.get(head(sh));
                    ((!wy.is_none()) && (wy <= 58))
                }))) {
                let ni = xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    "l.add",
                    vec![vec![sym("var"), head(sh)], vec![sym("imm-i"), 0]],
                    None,
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins)
                );
                xa_air_r4s3_rw_insts(iv, al_wrap((i + 1)), n, bw, sh_m, as_m, vt, taken, cons(ni, acc), true)
            } else if ((!a3.is_none()) &&
                al_eq(xa_air_v_op_tag(nth(1, a3)), sym("var")) &&
                al_eq(xa_air_v_op_tag(nth(2, a3)), sym("var")) &&
                al_truthy(&({
                    let s0 = sh_m.get(xa_air_v_op_arg1(nth(1, a3)));
                    let s1 = sh_m.get(xa_air_v_op_arg1(nth(2, a3)));
                    if (!s0.is_none()) {
                        if (!s1.is_none()) {
                            if (tail(s0) == 3) {
                                if (tail(s1) == 3) {
                                    {
                                        let w0 = bw.get(head(s0));
                                        let w1 = bw.get(head(s1));
                                        ((!w0.is_none()) && ((!w1.is_none()) && ((w0 <= 57) && (w1 <= 57))))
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
                let s0 = sh_m.get(xa_air_v_op_arg1(nth(1, a3)));
                let s1 = sh_m.get(xa_air_v_op_arg1(nth(2, a3)));
                let ni = xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    nth(0, a3),
                    vec![vec![sym("var"), head(s0)], vec![sym("var"), head(s1)]],
                    None,
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins)
                );
                xa_air_r4s3_rw_insts(iv, al_wrap((i + 1)), n, bw, sh_m, as_m, vt, taken, cons(ni, acc), true)
            } else if ((!a3.is_none()) &&
                (nth(0, a3) == "l.add") &&
                al_truthy(&({
                    let p0 = nth(1, a3);
                    let p1 = nth(2, a3);
                    let vop = (if (al_eq(xa_air_v_op_tag(p0), sym("var")) && al_eq(xa_air_v_op_tag(p1), sym("imm-i"))) { p0 } else { (if (al_eq(xa_air_v_op_tag(p1), sym("var")) && al_eq(xa_air_v_op_tag(p0), sym("imm-i"))) { p1 } else { None }) });
                    let iop = (if vop.is_none() { None } else { (if al_eq(vop, p0) { p1 } else { p0 }) });
                    let sv = (if vop.is_none() { None } else { sh_m.get(xa_air_v_op_arg1(vop)) });
                    let cv = (if iop.is_none() { 1 } else { xa_air_v_op_arg1(iop) });
                    if (!sv.is_none()) {
                        if (tail(sv) >= 4) {
                            if (tail(sv) <= 28) {
                                if al_truthy(&({
                                        let wy = bw.get(head(sv));
                                        ((!wy.is_none()) && (wy <= 32))
                                    })) {
                                    if al_truthy(&(xa_air_s3_fixnum_p(cv))) {
                                        ((cv >= -1073741824) && ((cv <= 1073741824) && ((cv & 7) == 0)))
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
                let p0 = nth(1, a3);
                let p1 = nth(2, a3);
                let vop = (if al_eq(xa_air_v_op_tag(p0), sym("var")) { p0 } else { p1 });
                let iop = (if al_eq(vop, p0) { p1 } else { p0 });
                let sv = sh_m.get(xa_air_v_op_arg1(vop));
                let cv = al_div(xa_air_v_op_arg1(iop), 8);
                let tnm = xa_air_opt_loop_fresh_blk("_r4s3_", "", i, vt, taken);
                let ish = xa_air_mk_inst(
                    vec![vec![tnm, "i64"]],
                    "l.shl",
                    vec![vec![sym("var"), head(sv)], vec![sym("imm-i"), al_wrap((tail(sv) - 3))]],
                    None,
                    None,
                    None
                );
                let iad = xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    "l.add",
                    vec![vec![sym("var"), tnm], vec![sym("imm-i"), cv]],
                    None,
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins)
                );
                xa_air_r4s3_rw_insts(iv, al_wrap((i + 1)), n, bw, sh_m, as_m, vt, map_put(taken, tnm, true), cons(iad, cons(ish, acc)), true)
            } else {
                xa_air_r4s3_rw_insts(iv, al_wrap((i + 1)), n, bw, sh_m, as_m, vt, taken, cons(ins, acc), chg)
            }
        }
    }
}

// local
fn xa_air_r4s3_rw_blks(blocks: Vec<Val>, b: i64, nb: i64, bw: Val, sh_m: Val, as_m: Val, vt: Val, taken: Val, acc: Val, chg: Val) -> Val {
    if (b >= nb) {
        cons((if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { blocks }), chg)
    } else {
        let blk = al_vec_ref(blocks, b);
        let iv = xa_air_blk_insts(blk);
        let r = xa_air_r4s3_rw_insts(iv, 0, iv.len(), bw, sh_m, as_m, vt, taken, None, None);
        if al_truthy(&(nth(2, r))) {
            xa_air_r4s3_rw_blks(blocks, al_wrap((b + 1)), nb, bw, sh_m, as_m, vt, nth(1, r), cons(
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
            xa_air_r4s3_rw_blks(blocks, al_wrap((b + 1)), nb, bw, sh_m, as_m, vt, nth(1, r), cons(blk, acc), chg)
        }
    }
}

pub fn xa_air_opt_r4_i32_sar3_fn(fn_: Val) -> Val {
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
            let preds_m = nth(0, pri);
            let rpo = nth(1, pri);
            if (!(xa_list_len(rpo) == nb)) {
                fn_
            } else {
                let it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, HashMap::new());
                let sc = xa_air_r4s3_scan_rpo(rpo, blks, vt, bi, preds_m, it, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new());
                let r = xa_air_r4s3_rw_blks(blks, 0, nb, nth(0, sc), nth(1, sc), nth(2, sc), vt, HashMap::new(), None, None);
                if al_truthy(&(tail(r))) {
                    xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn_, head(r)))
                } else {
                    fn_
                }
            }
        }
    }
}

/// Scan all blocks for `p=(l.alloc 24 6152)`, `(l.store val p 8 a)`, `(l.store val p 16 b)`, `v=(l.tag p 1)`
/// plus collect use counts (`uc-m`) and store-bases (`sb-m`) to verify `p` never escapes and `v` is never mutated.
// local
fn xa_air_r4sc_count_ops(ops: Val, m: Val) -> Val {
    xa_air_r4sc_count_wl(ops, None, m)
}

// local
fn xa_air_r4sc_count_wl(ops: Val, wl: Val, m: Val) -> Val {
    if ops.is_none() {
        if wl.is_none() {
            m
        } else {
            xa_air_r4sc_count_wl(head(wl), tail(wl), m)
        }
    } else {
        let a = head(ops);
        let tg = xa_air_v_op_tag(a);
        if al_eq(tg, sym("var")) {
            let v = xa_air_v_op_arg1(a);
            let c = m.get(v);
            xa_air_r4sc_count_wl(tail(ops), wl, map_put(m, v, (if c.is_none() { 1 } else { al_wrap((c + 1)) })))
        } else if al_eq(tg, sym("blk-ref")) {
            xa_air_r4sc_count_wl(xa_air_v_op_arg2(a), cons(tail(ops), wl), m)
        } else if al_eq(tg, sym("sw-arm")) {
            xa_air_r4sc_count_wl(vec![nth(2, a)], cons(tail(ops), wl), m)
        } else {
            xa_air_r4sc_count_wl(tail(ops), wl, m)
        }
    }
}

/// Collect `uc-m`, `cm`, `st-bases` (all store base vars), `has-impure` (any call/storex/atomic/wb/v.store),
/// `esc-v` (any var used outside `l.load val v 7/15`, `l.val.bits v`, or `ret`), and `vb-of` (`l.val.bits` dst -> src).
// local
fn xa_air_r4sc_mark_all_ops(ops: Val, wl: Val, m: Val) -> Val {
    if ops.is_none() {
        if wl.is_none() {
            m
        } else {
            xa_air_r4sc_mark_all_ops(head(wl), tail(wl), m)
        }
    } else {
        let a = head(ops);
        let tg = xa_air_v_op_tag(a);
        if al_eq(tg, sym("var")) {
            xa_air_r4sc_mark_all_ops(tail(ops), wl, map_put(m, xa_air_v_op_arg1(a), true))
        } else if al_eq(tg, sym("blk-ref")) {
            xa_air_r4sc_mark_all_ops(xa_air_v_op_arg2(a), cons(tail(ops), wl), m)
        } else if al_eq(tg, sym("sw-arm")) {
            xa_air_r4sc_mark_all_ops(vec![nth(2, a)], cons(tail(ops), wl), m)
        } else {
            xa_air_r4sc_mark_all_ops(tail(ops), wl, m)
        }
    }
}

// local
fn xa_air_r4sc_safe_v_use_p(ins: Val) -> Val {
    let op = xa_air_inst_op(ins).to_string();
    let as_ = xa_air_inst_args(ins);
    (
        (
            (op == "l.load") &&
            (
                xa_air_inst_attrs(ins).is_none() &&
                (
                    (xa_list_len(as_) == 3) &&
                    (
                        al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
                        (
                            ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "val") &&
                            (
                                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
                                (
                                    al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) &&
                                    ((xa_air_v_op_arg1(nth(2, as_)) == 7) || (xa_air_v_op_arg1(nth(2, as_)) == 15))
                                )
                            )
                        )
                    )
                )
            )
        ) ||
        (
            (op == "l.val.bits") &&
            (
                xa_air_inst_attrs(ins).is_none() &&
                ((xa_list_len(as_) == 1) && al_eq(xa_air_v_op_tag(head(as_)), sym("var")))
            )
        )
    )
}

// local
fn xa_air_r4sc_safe_vb_use_p(ins: Val) -> Val {
    let op = xa_air_inst_op(ins).to_string();
    let as_ = xa_air_inst_args(ins);
    (
        ((op == "l.and") || (op == "l.eq")) &&
        (
            (xa_list_len(as_) == 2) &&
            (
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                (al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) && (xa_air_v_op_arg1(nth(1, as_)) == 7))
            )
        )
    )
}

/// Strict fail-closed allowlist of pure non-writing AIR-L ops for R4-8 Rule 2 (`l.store` is separately constrained
/// by `all-init-stores-p` to fresh `uc[p]==3` cons initialization stores only!).
// local
fn xa_air_r4sc_pure_op_p(op: String) -> Val {
    (
        (op == "l.alloc") ||
        (
            (op == "l.load") ||
            (
                (op == "l.loadx") ||
                (
                    (op == "l.tag") ||
                    (
                        (op == "l.untag") ||
                        (
                            (op == "l.val.bits") ||
                            (
                                (op == "l.fix.word") ||
                                (
                                    (op == "h.const") ||
                                    (
                                        (op == "l.select") ||
                                        (
                                            (op == "l.add") ||
                                            (
                                                (op == "l.sub") ||
                                                (
                                                    (op == "l.mul") ||
                                                    (
                                                        (op == "l.and") ||
                                                        (
                                                            (op == "l.or") ||
                                                            (
                                                                (op == "l.xor") ||
                                                                (
                                                                    (op == "l.shl") ||
                                                                    (
                                                                        (op == "l.shr") ||
                                                                        (
                                                                            (op == "l.sar") ||
                                                                            (
                                                                                (op == "l.sext") ||
                                                                                (
                                                                                    (op == "l.zext") ||
                                                                                    (
                                                                                        (op == "l.trunc") ||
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
                                                                                                                ((op == "l.ult") || ((op == "l.ule") || ((op == "l.ugt") || (op == "l.uge"))))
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

// local
fn xa_air_r4sc_scan_iv(iv: Vec<Val>, i: i64, n: i64, b: i64, uc_m: Val, st_m: Val, impure: Val, cm: Val, esc_v: Val, vb_of: Val, esc_vb: Val) -> Val {
    if (i >= n) {
        vec![uc_m, st_m, impure, cm, esc_v, vb_of, esc_vb]
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let d = xa_air_r4_one_dst(ins);
        let uc1 = xa_air_r4sc_count_ops(as_, uc_m);
        let ok_init_st = (
            (op == "l.store") &&
            (
                xa_air_inst_attrs(ins).is_none() &&
                ((xa_list_len(as_) == 4) && al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")))
            )
        );
        let imp1 = if al_truthy(&(impure)) {
            impure
        } else {
            (!(al_truthy(&(ok_init_st)) || al_truthy(&(xa_air_r4sc_pure_op_p(op)))))
        };
        let st1 = if al_truthy(&(ok_init_st)) {
            map_put(st_m, xa_air_v_op_arg1(nth(1, as_)), true)
        } else {
            st_m
        };
        let esc1 = if al_truthy(&(xa_air_r4sc_safe_v_use_p(ins))) {
            esc_v
        } else {
            xa_air_r4sc_mark_all_ops(as_, None, esc_v)
        };
        let vb1 = if ((op == "l.val.bits") &&
                (!d.is_none()) &&
                xa_air_inst_attrs(ins).is_none() &&
                (xa_list_len(as_) == 1) &&
                al_eq(xa_air_v_op_tag(head(as_)), sym("var"))) {
            map_put(vb_of, d, xa_air_v_op_arg1(head(as_)))
        } else {
            vb_of
        };
        let evb1 = if al_truthy(&(xa_air_r4sc_safe_vb_use_p(ins))) {
            esc_vb
        } else {
            xa_air_r4sc_mark_all_ops(as_, None, esc_vb)
        };
        let cm1 = if ((al_wrap((i + 4)) <= n) &&
                (op == "l.alloc") &&
                xa_air_inst_attrs(ins).is_none() &&
                xa_air_inst_facts(ins).is_none() &&
                (xa_list_len(as_) == 2) &&
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-i")) &&
                (xa_air_v_op_arg1(nth(0, as_)) == 24) &&
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
                (xa_air_v_op_arg1(nth(1, as_)) == 6152)) {
            {
                let p = d;
                let s1 = al_vec_ref(iv, al_wrap((i + 1)));
                let s2 = al_vec_ref(iv, al_wrap((i + 2)));
                let tg = al_vec_ref(iv, al_wrap((i + 3)));
                let a1 = xa_air_inst_args(s1);
                let a2 = xa_air_inst_args(s2);
                let at = xa_air_inst_args(tg);
                let v = xa_air_r4_one_dst(tg);
                if ((!p.is_none()) &&
                    (!v.is_none()) &&
                    xa_air_inst_facts(tg).is_none() &&
                    xa_air_inst_attrs(s1).is_none() &&
                    xa_air_inst_attrs(s2).is_none() &&
                    xa_air_inst_attrs(tg).is_none() &&
                    (xa_air_inst_op(s1).to_string() == "l.store") &&
                    (xa_list_len(a1) == 4) &&
                    al_eq(xa_air_v_op_tag(nth(0, a1)), sym("imm-type")) &&
                    ((xa_air_v_op_arg1(nth(0, a1))).to_string() == "val") &&
                    al_eq(xa_air_v_op_tag(nth(1, a1)), sym("var")) &&
                    (xa_air_v_op_arg1(nth(1, a1)) == p) &&
                    al_eq(xa_air_v_op_tag(nth(2, a1)), sym("imm-i")) &&
                    (xa_air_v_op_arg1(nth(2, a1)) == 8) &&
                    (xa_air_inst_op(s2).to_string() == "l.store") &&
                    (xa_list_len(a2) == 4) &&
                    al_eq(xa_air_v_op_tag(nth(0, a2)), sym("imm-type")) &&
                    ((xa_air_v_op_arg1(nth(0, a2))).to_string() == "val") &&
                    al_eq(xa_air_v_op_tag(nth(1, a2)), sym("var")) &&
                    (xa_air_v_op_arg1(nth(1, a2)) == p) &&
                    al_eq(xa_air_v_op_tag(nth(2, a2)), sym("imm-i")) &&
                    (xa_air_v_op_arg1(nth(2, a2)) == 16) &&
                    (xa_air_inst_op(tg).to_string() == "l.tag") &&
                    (xa_list_len(at) == 2) &&
                    al_eq(xa_air_v_op_tag(nth(0, at)), sym("var")) &&
                    (xa_air_v_op_arg1(nth(0, at)) == p) &&
                    al_eq(xa_air_v_op_tag(nth(1, at)), sym("imm-i")) &&
                    (xa_air_v_op_arg1(nth(1, at)) == 1)) {
                    map_put(cm, v, vec![b, p, nth(3, a1), nth(3, a2)])
                } else {
                    cm
                }
            }
        } else {
            cm
        };
        xa_air_r4sc_scan_iv(iv, al_wrap((i + 1)), n, b, uc1, st1, imp1, cm1, esc1, vb1, evb1)
    }
}

// local
fn xa_air_r4sc_scan_blks(blocks: Vec<Val>, b: i64, nb: i64, uc_m: Val, st_m: Val, impure: Val, cm: Val, esc_v: Val, vb_of: Val, esc_vb: Val) -> Val {
    if (b >= nb) {
        vec![uc_m, st_m, impure, cm, esc_v, vb_of, esc_vb]
    } else {
        let blk = al_vec_ref(blocks, b);
        let iv = xa_air_blk_insts(blk);
        let tm = xa_air_blk_term(blk);
        let r = xa_air_r4sc_scan_iv(iv, 0, iv.len(), b, uc_m, st_m, impure, cm, esc_v, vb_of, esc_vb);
        let uc2 = (if tm.is_none() { nth(0, r) } else { xa_air_r4sc_count_ops(xa_air_term_args(tm), nth(0, r)) });
        let top = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
        let imp2 = al_or(nth(2, r), || ((top == "tailcall") || (top == "tailcall.ind")));
        let esc2 = if (tm.is_none() || (top == "ret")) {
            nth(4, r)
        } else {
            xa_air_r4sc_mark_all_ops(xa_air_term_args(tm), None, nth(4, r))
        };
        let evb2 = if tm.is_none() {
            nth(6, r)
        } else {
            xa_air_r4sc_mark_all_ops(xa_air_term_args(tm), None, nth(6, r))
        };
        xa_air_r4sc_scan_blks(blocks, al_wrap((b + 1)), nb, uc2, nth(1, r), imp2, nth(3, r), esc2, nth(5, r), evb2)
    }
}

/// Propagate any escaping `l.val.bits` dst back to its source var in `esc-v`.
// local
fn xa_air_r4sc_prop_vb(ks: Val, vb_of: Val, esc_vb: Val, esc_v: Val) -> Val {
    if ks.is_none() {
        esc_v
    } else {
        let d = head(ks);
        xa_air_r4sc_prop_vb(tail(ks), vb_of, esc_vb, (if esc_vb.contains_key(d) { map_put(esc_v, vb_of.get(d), true) } else { esc_v }))
    }
}

// local
fn xa_air_r4sc_cm_p_set(ks: Val, cm: Val, uc_m: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let e = cm.get(head(ks));
        let p = nth(1, e);
        xa_air_r4sc_cm_p_set(tail(ks), cm, uc_m, (if (uc_m.get(p) == 3) { map_put(acc, p, true) } else { acc }))
    }
}

// local
fn xa_air_r4sc_all_init_stores_p(ks: Val, cm_p_set: Val) -> Val {
    if ks.is_none() {
        true
    } else if cm_p_set.contains_key(head(ks)) {
        xa_air_r4sc_all_init_stores_p(tail(ks), cm_p_set)
    } else {
        None
    }
}

/// Keep only provably immutable `cons` entries: `uc[p] == 3` AND either:
///   (Rule 1) `v` never escapes (`not (has esc-v v)`), OR
///   (Rule 2) the entire function is call-free and EVERY store initializes a fresh `uc[p]==3` cons cell!
// local
fn xa_air_r4sc_filter(ks: Val, cm: Val, uc_m: Val, esc_v: Val, pure_cons_fn: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let v = head(ks);
        let e = cm.get(v);
        let p = nth(1, e);
        if ((uc_m.get(p) == 3) && (al_truthy(&(pure_cons_fn)) || (!esc_v.contains_key(v)))) {
            xa_air_r4sc_filter(tail(ks), cm, uc_m, esc_v, pure_cons_fn, map_put(acc, v, e))
        } else {
            xa_air_r4sc_filter(tail(ks), cm, uc_m, esc_v, pure_cons_fn, acc)
        }
    }
}

/// Forward `l.load val v 7 -> a`, `l.load val v 15 -> b`, `l.and (l.val.bits v) 7 -> 1`, `l.eq (l.val.bits v) 7 -> false`.
// local
fn xa_air_r4sc_fwd_iv(iv: Vec<Val>, i: i64, n: i64, b: i64, cm: Val, idom: Val, nb: i64, bm: Val, sub_m: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        vec![(if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { iv }), bm, sub_m, chg]
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let d = xa_air_r4_one_dst(ins);
        if ((op == "l.val.bits") &&
            (!d.is_none()) &&
            xa_air_inst_attrs(ins).is_none() &&
            (xa_list_len(as_) == 1) &&
            al_eq(xa_air_v_op_tag(head(as_)), sym("var")) &&
            cm.contains_key(xa_air_v_op_arg1(head(as_))) &&
            al_truthy(&(xa_air_r1_dom_p(nth(0, cm.get(xa_air_v_op_arg1(head(as_)))), b, idom, nb)))) {
            xa_air_r4sc_fwd_iv(iv, al_wrap((i + 1)), n, b, cm, idom, nb, map_put(bm, d, xa_air_v_op_arg1(head(as_))), sub_m, cons(ins, acc), chg)
        } else if ((op == "l.load") &&
            (!d.is_none()) &&
            xa_air_inst_facts(ins).is_none() &&
            xa_air_inst_attrs(ins).is_none() &&
            (xa_list_len(as_) == 3) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
            ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "val") &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            cm.contains_key(xa_air_v_op_arg1(nth(1, as_))) &&
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) &&
            ((xa_air_v_op_arg1(nth(2, as_)) == 7) || (xa_air_v_op_arg1(nth(2, as_)) == 15)) &&
            al_truthy(&(xa_air_r1_dom_p(nth(0, cm.get(xa_air_v_op_arg1(nth(1, as_)))), b, idom, nb)))) {
            let e = cm.get(xa_air_v_op_arg1(nth(1, as_)));
            let rep0 = (if (xa_air_v_op_arg1(nth(2, as_)) == 7) { nth(2, e) } else { nth(3, e) });
            let rep = xa_air_r4_resolve_sub(rep0, sub_m, 16);
            xa_air_r4sc_fwd_iv(iv, al_wrap((i + 1)), n, b, cm, idom, nb, bm, map_put(sub_m, d, rep), acc, true)
        } else if ((op == "l.and") &&
            (!d.is_none()) &&
            xa_air_inst_facts(ins).is_none() &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            bm.contains_key(xa_air_v_op_arg1(nth(0, as_))) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == 7)) {
            let ni = xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                "l.add",
                vec![vec![sym("imm-i"), 1], vec![sym("imm-i"), 0]],
                None,
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            );
            xa_air_r4sc_fwd_iv(iv, al_wrap((i + 1)), n, b, cm, idom, nb, bm, sub_m, cons(ni, acc), true)
        } else if ((op == "l.eq") &&
            (!d.is_none()) &&
            xa_air_inst_facts(ins).is_none() &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            bm.contains_key(xa_air_v_op_arg1(nth(0, as_))) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == 7)) {
            let ni = xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                "l.eq",
                vec![vec![sym("imm-i"), 1], vec![sym("imm-i"), 0]],
                None,
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            );
            xa_air_r4sc_fwd_iv(iv, al_wrap((i + 1)), n, b, cm, idom, nb, bm, sub_m, cons(ni, acc), true)
        } else {
            xa_air_r4sc_fwd_iv(iv, al_wrap((i + 1)), n, b, cm, idom, nb, bm, sub_m, cons(ins, acc), chg)
        }
    }
}

// local
fn xa_air_r4sc_fwd_rpo(rpo: Val, blocks: Vec<Val>, cm: Val, idom: Val, nb: i64, bm: Val, sub_m: Val, edits: Val, chg: Val) -> Val {
    if rpo.is_none() {
        vec![edits, sub_m, chg]
    } else {
        let b = head(rpo);
        let blk = al_vec_ref(blocks, b);
        let iv = xa_air_blk_insts(blk);
        let r = xa_air_r4sc_fwd_iv(iv, 0, iv.len(), b, cm, idom, nb, bm, sub_m, None, None);
        let ed1 = if al_truthy(&(nth(3, r))) {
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
        xa_air_r4sc_fwd_rpo(tail(rpo), blocks, cm, idom, nb, nth(1, r), nth(2, r), ed1, (if al_truthy(&(chg)) { chg } else { nth(3, r) }))
    }
}

/// Delete dead non-escaping `cons` allocation 4-tuples (`uc[v] == 0` and `uc[p] == 3`).
/// In Alien AIR-L (matching `xa_air_opt_licm.aln` & `xa_air_opt_ipa.aln`), `l.alloc` is a pure GC heap allocation whose
/// OOM aborts the process rather than raising a catchable exception, so dead non-escaping `l.alloc` tuples are pure DCE.
// local
fn xa_air_r4sc_dce_iv(iv: Vec<Val>, i: i64, n: i64, dead_p: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        cons((if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { iv }), chg)
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let d = xa_air_r4_one_dst(ins);
        if ((al_wrap((i + 4)) <= n) && (op == "l.alloc") && (!d.is_none()) && dead_p.contains_key(d)) {
            xa_air_r4sc_dce_iv(iv, al_wrap((i + 4)), n, dead_p, acc, true)
        } else {
            xa_air_r4sc_dce_iv(iv, al_wrap((i + 1)), n, dead_p, cons(ins, acc), chg)
        }
    }
}

// local
fn xa_air_r4sc_dce_blks(blocks: Vec<Val>, b: i64, nb: i64, dead_p: Val, acc: Val, chg: Val) -> Val {
    if (b >= nb) {
        cons((if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { blocks }), chg)
    } else {
        let blk = al_vec_ref(blocks, b);
        let iv = xa_air_blk_insts(blk);
        let r = xa_air_r4sc_dce_iv(iv, 0, iv.len(), dead_p, None, None);
        if al_truthy(&(tail(r))) {
            xa_air_r4sc_dce_blks(blocks, al_wrap((b + 1)), nb, dead_p, cons(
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
            xa_air_r4sc_dce_blks(blocks, al_wrap((b + 1)), nb, dead_p, cons(blk, acc), chg)
        }
    }
}

// local
fn xa_air_r4sc_dead_ps(ks: Val, cm: Val, uc_m: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let v = head(ks);
        let e = cm.get(v);
        let vc = uc_m.get(v);
        xa_air_r4sc_dead_ps(tail(ks), cm, uc_m, (if (vc.is_none() || (vc == 0)) { map_put(acc, nth(1, e), true) } else { acc }))
    }
}

// local
fn xa_air_r4sc_rounds(fn_: Val, rem: i64) -> Val {
    if (rem <= 0) {
        fn_
    } else {
        let blks = xa_air_fn_blocks(fn_);
        let nb = blks.len();
        if ((nb < 1) || (!(al_truthy(&(xa_air_r4_no_reg_p(blks, 0, nb)))))) {
            fn_
        } else {
            let bi = xa_air_fn_blkidx(fn_);
            let pri = xa_air_opt_blks_pri(blks, bi);
            let rpo = nth(1, pri);
            let idom = nth(2, pri);
            if (!(xa_list_len(rpo) == nb)) {
                fn_
            } else {
                let sc = xa_air_r4sc_scan_blks(blks, 0, nb, HashMap::new(), HashMap::new(), None, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new());
                let uc_m = nth(0, sc);
                let st_m = nth(1, sc);
                let impure = nth(2, sc);
                let raw_cm = nth(3, sc);
                let esc_v = xa_air_r4sc_prop_vb(map_keys(nth(5, sc)), nth(5, sc), nth(6, sc), nth(4, sc));
                let cm_ps = xa_air_r4sc_cm_p_set(map_keys(raw_cm), raw_cm, uc_m, HashMap::new());
                let pure_fn = if (!al_truthy(&(impure))) {
                    xa_air_r4sc_all_init_stores_p(map_keys(st_m), cm_ps)
                } else {
                    None
                };
                let cm = xa_air_r4sc_filter(map_keys(raw_cm), raw_cm, uc_m, esc_v, pure_fn, HashMap::new());
                if (cm.len() == 0) {
                    fn_
                } else {
                    let fw = xa_air_r4sc_fwd_rpo(rpo, blks, cm, idom, nb, HashMap::new(), HashMap::new(), HashMap::new(), None);
                    let sub_m = nth(1, fw);
                    let f1 = (if (!(al_truthy(&(nth(2, fw))))) { fn_ } else { (if ((sub_m.len() > 0) && (!(al_truthy(&(xa_air_r2u_facts_clean_p(fn_, blks, sub_m)))))) { fn_ } else { {
                        let b1 = xa_air_r2_apply_edits(blks, 0, nb, nth(0, fw), None);
                        let b2 = (if (sub_m.len() == 0) { b1 } else { xa_air_r4ss_sub_blks(b1, 0, nb, sub_m, None) });
                        xa_air_opt_l_fn_core(xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn_, b2)))
                    } }) });
                    let blks1 = xa_air_fn_blocks(f1);
                    let nb1 = blks1.len();
                    let sc1 = xa_air_r4sc_scan_blks(blks1, 0, nb1, HashMap::new(), HashMap::new(), None, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new());
                    let uc1 = nth(0, sc1);
                    let raw1 = nth(3, sc1);
                    let esc1 = xa_air_r4sc_prop_vb(map_keys(nth(5, sc1)), nth(5, sc1), nth(6, sc1), nth(4, sc1));
                    let cm1_ps = xa_air_r4sc_cm_p_set(map_keys(raw1), raw1, uc1, HashMap::new());
                    let pure1 = if (!(al_truthy(&(nth(2, sc1))))) {
                        xa_air_r4sc_all_init_stores_p(map_keys(nth(1, sc1)), cm1_ps)
                    } else {
                        None
                    };
                    let cm1 = xa_air_r4sc_filter(map_keys(raw1), raw1, uc1, esc1, pure1, HashMap::new());
                    let dead_p = xa_air_r4sc_dead_ps(map_keys(cm1), cm1, uc1, HashMap::new());
                    let dr = if (dead_p.len() == 0) {
                        cons(blks1, None)
                    } else {
                        xa_air_r4sc_dce_blks(blks1, 0, nb1, dead_p, None, None)
                    };
                    let f2 = if al_truthy(&(tail(dr))) {
                        xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(f1, head(dr)))
                    } else {
                        f1
                    };
                    if al_eq(f2, fn_) {
                        fn_
                    } else {
                        xa_air_r4sc_rounds(f2, al_wrap((rem - 1)))
                    }
                }
            }
        }
    }
}

pub fn xa_air_opt_r4_sroa_cons_fn(fn_: Val) -> Val {
    let at = xa_air_fn_attrs(fn_);
    if ((!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) ||
        al_truthy(&(xa_air_v_has_attr_p(at, "ffi-export"))) ||
        al_truthy(&(xa_air_v_has_attr_p(at, "wproof-body")))) {
        fn_
    } else {
        xa_air_r4sc_rounds(fn_, 4)
    }
}

/// Clone `fn` specialized to constant `(l1 = ka, l2 = kb)` and simplify with `fn-core + cfg-dce + sroa-cons`!
/// Returns the simplified specialized `air-fn` (with all blocks renamed by `sfx`), or nil if too large.
// local
fn xa_air_r4en_del_params(ps: Val, m: Val) -> Val {
    if ps.is_none() {
        m
    } else {
        xa_air_r4en_del_params(tail(ps), map_del(m, xa_air_v_param_name(head(ps))))
    }
}

// local
fn xa_air_r4en_spec_case(fn_: Val, l1_nm: Val, l2_nm: Val, ka: i64, kb: i64, base_sfx: Val, vt: Val, bi: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    let b0 = blocks[0];
    let iv0 = xa_air_blk_insts(b0);
    let iv0b = xa_air_r4en_sub_b0(iv0, 0, iv0.len(), l1_nm, l2_nm, ka, kb, None);
    let nb0 = xa_air_mk_blk(
        0,
        xa_air_blk_name(b0),
        xa_air_blk_params(b0),
        iv0b,
        xa_air_blk_term(b0),
        xa_air_blk_attrs(b0)
    );
    let b1 = xa_air_r2_apply_edits(blocks, 0, nb, map_put(HashMap::new(), 0, nb0), None);
    let f0 = xa_air_opt_l_fn_core(xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn_, b1)));
    let f1 = xa_air_opt_l_fn_core(xa_air_opt_r4_sroa_cons_fn(xa_air_r2j_loop(f0, 48)));
    let blks2 = xa_air_fn_blocks(f1);
    let nb2 = blks2.len();
    if (nb2 > 28) {
        None
    } else {
        let bids = xa_air_r4en_range(0, nb2, None);
        let ds = xa_air_r2eq_dset(bids, blks2, HashMap::new(), HashMap::new());
        let dset = xa_air_r4en_del_params(xa_air_blk_params(blks2[0]), head(ds));
        let bset_n = tail(ds);
        let sfx = xa_air_r2_pick_sfx(base_sfx, map_keys(dset), map_keys(bset_n), vt, bi, 0);
        let vren = xa_air_r2u_build_vren(map_keys(dset), sfx, HashMap::new());
        xa_air_r4en_ren_blks(blks2, 0, nb2, vren, bset_n, sfx, None)
    }
}

// local
fn xa_air_r4en_range(i: i64, n: i64, acc: Val) -> Val {
    if (i >= n) {
        reverse(acc)
    } else {
        xa_air_r4en_range(al_wrap((i + 1)), n, cons(i, acc))
    }
}

// local
fn xa_air_r4en_sub_b0(iv: Vec<Val>, i: i64, n: i64, l1: Val, l2: Val, ka: i64, kb: i64, acc: Val) -> Val {
    if (i >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let ins = al_vec_ref(iv, i);
        let d = xa_air_r4_one_dst(ins);
        if (d == l1) {
            xa_air_r4en_sub_b0(iv, al_wrap((i + 1)), n, l1, l2, ka, kb, cons(
                xa_air_mk_inst(
                    vec![vec![l1, "i64"]],
                    "l.add",
                    vec![vec![sym("imm-i"), ka], vec![sym("imm-i"), 0]],
                    None,
                    None,
                    None
                ),
                acc
            ))
        } else if (d == l2) {
            xa_air_r4en_sub_b0(iv, al_wrap((i + 1)), n, l1, l2, ka, kb, cons(
                xa_air_mk_inst(
                    vec![vec![l2, "i64"]],
                    "l.add",
                    vec![vec![sym("imm-i"), kb], vec![sym("imm-i"), 0]],
                    None,
                    None,
                    None
                ),
                acc
            ))
        } else {
            xa_air_r4en_sub_b0(iv, al_wrap((i + 1)), n, l1, l2, ka, kb, cons(ins, acc))
        }
    }
}

// local
fn xa_air_r4en_ren_blks(blks: Vec<Val>, b: i64, nb: i64, vren: Val, bset_n: Val, sfx: Val, acc: Val) -> Val {
    if (b >= nb) {
        reverse(acc)
    } else {
        let blk = al_vec_ref(blks, b);
        let bnm = concat(xa_air_blk_name(blk).to_string(), sfx);
        let ps1 = (if (b == 0) { None } else { xa_air_r4ml_ren_params(xa_air_blk_params(blk), vren, None) });
        let iv1 = xa_air_r2u_ren_insts(
            xa_air_blk_insts(blk),
            0,
            xa_air_blk_insts(blk).len(),
            vren,
            bset_n,
            "",
            "",
            sfx,
            None
        );
        let tm = xa_air_blk_term(blk);
        let tm1 = xa_air_mk_term(
            xa_air_term_op(tm),
            xa_air_r2u_ren_ops(xa_air_term_args(tm), vren, bset_n, "", "", sfx, None),
            xa_air_term_src(tm),
            xa_air_term_attrs(tm)
        );
        xa_air_r4en_ren_blks(blks, al_wrap((b + 1)), nb, vren, bset_n, sfx, cons(xa_air_mk_blk(-1, bnm, ps1, iv1, tm1, xa_air_blk_attrs(blk)), acc))
    }
}

// local
fn xa_air_r4en_call_free_p(blks: Vec<Val>, b: i64, nb: i64) -> Val {
    if (b >= nb) {
        true
    } else {
        let blk = al_vec_ref(blks, b);
        let at = xa_air_blk_attrs(blk);
        let iv = xa_air_blk_insts(blk);
        let tm = xa_air_blk_term(blk);
        let top = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
        if (al_truthy(&(xa_air_v_has_attr_p(at, "loop-header"))) ||
            al_truthy(&(xa_air_v_has_attr_p(at, "handler"))) ||
            (top == "tailcall") ||
            (top == "tailcall.ind") ||
            (!(al_truthy(&(xa_air_r4ml_insts_ok(iv, 0, iv.len())))))) {
            None
        } else {
            xa_air_r4en_call_free_p(blks, al_wrap((b + 1)), nb)
        }
    }
}

/// Specialize a call-free, loop-free function whose `b0` (with 0 preds) begins with `l1=(l.val.bits p0),
/// l2=(l.val.bits p1), l3=(l.add l1 l2), l5=(l.sub (i 24) l3)` onto the 6 permutation pairs with exact fallback.
pub fn xa_air_opt_r4_split_enum_fn(fn_: Val) -> Val {
    let blks = xa_air_fn_blocks(fn_);
    let nb = blks.len();
    let b0 = blks[0];
    let iv0 = xa_air_blk_insts(b0);
    let bi = xa_air_fn_blkidx(fn_);
    let vt = xa_air_fn_valtbl(fn_);
    let pri = xa_air_opt_blks_pri(blks, bi);
    let preds_m = nth(0, pri);
    let it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, HashMap::new());
    if ((!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) ||
        (nb < 12) ||
        (nb > 96) ||
        (iv0.len() < 4) ||
        pairp(preds_m.get(0)) ||
        it.contains_key(xa_air_blk_name(b0).to_string()) ||
        (!(al_truthy(&(xa_air_r4_no_reg_p(blks, 0, nb))))) ||
        (!(al_truthy(&(xa_air_r4en_call_free_p(blks, 0, nb)))))) {
        fn_
    } else {
        let i0 = iv0[0];
        let i1 = iv0[1];
        let i2 = iv0[2];
        let i3 = iv0[3];
        let l1 = xa_air_r4_one_dst(i0);
        let l2 = xa_air_r4_one_dst(i1);
        let l3 = xa_air_r4_one_dst(i2);
        let l5 = xa_air_r4_one_dst(i3);
        if (!((!l1.is_none()) &&
            (!l2.is_none()) &&
            (!l3.is_none()) &&
            (!l5.is_none()) &&
            xa_air_inst_facts(i0).is_none() &&
            xa_air_inst_facts(i1).is_none() &&
            (xa_air_inst_op(i0).to_string() == "l.val.bits") &&
            (xa_air_inst_op(i1).to_string() == "l.val.bits") &&
            (xa_air_inst_op(i2).to_string() == "l.add") &&
            (xa_air_inst_op(i3).to_string() == "l.sub") &&
            (xa_list_len(xa_air_inst_args(i2)) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(i2))), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, xa_air_inst_args(i2))) == l1) &&
            al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(i2))), sym("var")) &&
            (xa_air_v_op_arg1(nth(1, xa_air_inst_args(i2))) == l2) &&
            (xa_list_len(xa_air_inst_args(i3)) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(i3))), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(0, xa_air_inst_args(i3))) == 24) &&
            al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(i3))), sym("var")) &&
            (xa_air_v_op_arg1(nth(1, xa_air_inst_args(i3))) == l3))) {
            fn_
        } else {
            let c01 = xa_air_r4en_spec_case(fn_, l1, l2, 0, 8, "_e01_", vt, bi);
            let c02 = (if c01.is_none() { None } else { xa_air_r4en_spec_case(fn_, l1, l2, 0, 16, "_e02_", vt, bi) });
            let c10 = (if c02.is_none() { None } else { xa_air_r4en_spec_case(fn_, l1, l2, 8, 0, "_e10_", vt, bi) });
            let c12 = (if c10.is_none() { None } else { xa_air_r4en_spec_case(fn_, l1, l2, 8, 16, "_e12_", vt, bi) });
            let c20 = (if c12.is_none() { None } else { xa_air_r4en_spec_case(fn_, l1, l2, 16, 0, "_e20_", vt, bi) });
            let c21 = (if c20.is_none() { None } else { xa_air_r4en_spec_case(fn_, l1, l2, 16, 8, "_e21_", vt, bi) });
            if c21.is_none() {
                fn_
            } else {
                let fb_nm = xa_air_opt_loop_fresh_blk("_r4efb_", "", 0, bi, HashMap::new());
                let tk0 = map_put(HashMap::new(), fb_nm, true);
                let d0_nm = xa_air_opt_loop_fresh_blk("_r4ed0_", "", 0, bi, tk0);
                let tk1 = map_put(tk0, d0_nm, true);
                let d1_nm = xa_air_opt_loop_fresh_blk("_r4ed1_", "", 0, bi, tk1);
                let tk2 = map_put(tk1, d1_nm, true);
                let d2_nm = xa_air_opt_loop_fresh_blk("_r4ed2_", "", 0, bi, tk2);
                let tk3 = map_put(tk2, d2_nm, true);
                let d1b_nm = xa_air_opt_loop_fresh_blk("_r4ed1b_", "", 0, bi, tk3);
                let tk4 = map_put(tk3, d1b_nm, true);
                let d2b_nm = xa_air_opt_loop_fresh_blk("_r4ed2b_", "", 0, bi, tk4);
                let tk5 = map_put(tk4, d2b_nm, true);
                let d2c_nm = xa_air_opt_loop_fresh_blk("_r4ed2c_", "", 0, bi, tk5);
                let tk6 = map_put(tk5, d2c_nm, true);
                let d3c_nm = xa_air_opt_loop_fresh_blk("_r4ed3c_", "", 0, bi, tk6);
                let tk7 = map_put(tk6, d3c_nm, true);
                let d4c_nm = xa_air_opt_loop_fresh_blk("_r4ed4c_", "", 0, bi, tk7);
                let k0 = xa_air_opt_loop_fresh_blk("_r4ek_", "", 0, vt, HashMap::new());
                let vk0 = map_put(HashMap::new(), k0, true);
                let k1 = xa_air_opt_loop_fresh_blk("_r4ek_", "", 1, vt, vk0);
                let vk1 = map_put(vk0, k1, true);
                let k2 = xa_air_opt_loop_fresh_blk("_r4ek_", "", 2, vt, vk1);
                let vk2 = map_put(vk1, k2, true);
                let k3 = xa_air_opt_loop_fresh_blk("_r4ek_", "", 3, vt, vk2);
                let vk3 = map_put(vk2, k3, true);
                let k4 = xa_air_opt_loop_fresh_blk("_r4ek_", "", 4, vt, vk3);
                let vk4 = map_put(vk3, k4, true);
                let k5 = xa_air_opt_loop_fresh_blk("_r4ek_", "", 5, vt, vk4);
                let vk5 = map_put(vk4, k5, true);
                let k6 = xa_air_opt_loop_fresh_blk("_r4ek_", "", 6, vt, vk5);
                let vk6 = map_put(vk5, k6, true);
                let k7 = xa_air_opt_loop_fresh_blk("_r4ek_", "", 7, vt, vk6);
                let vk7 = map_put(vk6, k7, true);
                let k8 = xa_air_opt_loop_fresh_blk("_r4ek_", "", 8, vt, vk7);
                let fb_iv = xa_air_r1_vec_slice(iv0, 2, iv0.len(), None);
                let fb_blk = xa_air_mk_blk(-1, fb_nm, None, fb_iv, xa_air_blk_term(b0), vec!["cold"]);
                let b0_new = xa_air_mk_blk(
                    0,
                    xa_air_blk_name(b0),
                    xa_air_blk_params(b0),
                    xa_air_list_to_vec(
                        vec![
                            i0,
                            i1,
                            xa_air_mk_inst(
                                vec![vec![k0, "b1"]],
                                "l.eq",
                                vec![vec![sym("var"), l1], vec![sym("imm-i"), 0]],
                                None,
                                None,
                                None
                            )
                        ]
                    ),
                    xa_air_mk_term(
                        "br",
                        vec![vec![sym("var"), k0], vec![sym("blk-ref"), d0_nm, None], vec![sym("blk-ref"), d1_nm, None]],
                        None,
                        None
                    ),
                    xa_air_blk_attrs(b0)
                );
                let e01 = xa_air_blk_name(head(c01)).to_string();
                let e02 = xa_air_blk_name(head(c02)).to_string();
                let e10 = xa_air_blk_name(head(c10)).to_string();
                let e12 = xa_air_blk_name(head(c12)).to_string();
                let e20 = xa_air_blk_name(head(c20)).to_string();
                let e21 = xa_air_blk_name(head(c21)).to_string();
                let bd0 = xa_air_mk_blk(
                    -1,
                    d0_nm,
                    None,
                    xa_air_list_to_vec(
                        vec![
                            xa_air_mk_inst(
                                vec![vec![k1, "b1"]],
                                "l.eq",
                                vec![vec![sym("var"), l2], vec![sym("imm-i"), 8]],
                                None,
                                None,
                                None
                            )
                        ]
                    ),
                    xa_air_mk_term(
                        "br",
                        vec![vec![sym("var"), k1], vec![sym("blk-ref"), e01, None], vec![sym("blk-ref"), d1b_nm, None]],
                        None,
                        None
                    ),
                    None
                );
                let bd1b = xa_air_mk_blk(
                    -1,
                    d1b_nm,
                    None,
                    xa_air_list_to_vec(
                        vec![
                            xa_air_mk_inst(
                                vec![vec![k2, "b1"]],
                                "l.eq",
                                vec![vec![sym("var"), l2], vec![sym("imm-i"), 16]],
                                None,
                                None,
                                None
                            )
                        ]
                    ),
                    xa_air_mk_term(
                        "br",
                        vec![vec![sym("var"), k2], vec![sym("blk-ref"), e02, None], vec![sym("blk-ref"), fb_nm, None]],
                        None,
                        None
                    ),
                    None
                );
                let bd1 = xa_air_mk_blk(
                    -1,
                    d1_nm,
                    None,
                    xa_air_list_to_vec(
                        vec![
                            xa_air_mk_inst(
                                vec![vec![k3, "b1"]],
                                "l.eq",
                                vec![vec![sym("var"), l1], vec![sym("imm-i"), 8]],
                                None,
                                None,
                                None
                            )
                        ]
                    ),
                    xa_air_mk_term(
                        "br",
                        vec![vec![sym("var"), k3], vec![sym("blk-ref"), d2_nm, None], vec![sym("blk-ref"), d2b_nm, None]],
                        None,
                        None
                    ),
                    None
                );
                let bd2 = xa_air_mk_blk(
                    -1,
                    d2_nm,
                    None,
                    xa_air_list_to_vec(
                        vec![
                            xa_air_mk_inst(
                                vec![vec![k4, "b1"]],
                                "l.eq",
                                vec![vec![sym("var"), l2], vec![sym("imm-i"), 0]],
                                None,
                                None,
                                None
                            )
                        ]
                    ),
                    xa_air_mk_term(
                        "br",
                        vec![vec![sym("var"), k4], vec![sym("blk-ref"), e10, None], vec![sym("blk-ref"), d2c_nm, None]],
                        None,
                        None
                    ),
                    None
                );
                let bd2c = xa_air_mk_blk(
                    -1,
                    d2c_nm,
                    None,
                    xa_air_list_to_vec(
                        vec![
                            xa_air_mk_inst(
                                vec![vec![k5, "b1"]],
                                "l.eq",
                                vec![vec![sym("var"), l2], vec![sym("imm-i"), 16]],
                                None,
                                None,
                                None
                            )
                        ]
                    ),
                    xa_air_mk_term(
                        "br",
                        vec![vec![sym("var"), k5], vec![sym("blk-ref"), e12, None], vec![sym("blk-ref"), fb_nm, None]],
                        None,
                        None
                    ),
                    None
                );
                let bd2b = xa_air_mk_blk(
                    -1,
                    d2b_nm,
                    None,
                    xa_air_list_to_vec(
                        vec![
                            xa_air_mk_inst(
                                vec![vec![k6, "b1"]],
                                "l.eq",
                                vec![vec![sym("var"), l1], vec![sym("imm-i"), 16]],
                                None,
                                None,
                                None
                            )
                        ]
                    ),
                    xa_air_mk_term(
                        "br",
                        vec![vec![sym("var"), k6], vec![sym("blk-ref"), d3c_nm, None], vec![sym("blk-ref"), fb_nm, None]],
                        None,
                        None
                    ),
                    None
                );
                let bd3c = xa_air_mk_blk(
                    -1,
                    d3c_nm,
                    None,
                    xa_air_list_to_vec(
                        vec![
                            xa_air_mk_inst(
                                vec![vec![k7, "b1"]],
                                "l.eq",
                                vec![vec![sym("var"), l2], vec![sym("imm-i"), 0]],
                                None,
                                None,
                                None
                            )
                        ]
                    ),
                    xa_air_mk_term(
                        "br",
                        vec![vec![sym("var"), k7], vec![sym("blk-ref"), e20, None], vec![sym("blk-ref"), d4c_nm, None]],
                        None,
                        None
                    ),
                    None
                );
                let bd4c = xa_air_mk_blk(
                    -1,
                    d4c_nm,
                    None,
                    xa_air_list_to_vec(
                        vec![
                            xa_air_mk_inst(
                                vec![vec![k8, "b1"]],
                                "l.eq",
                                vec![vec![sym("var"), l2], vec![sym("imm-i"), 8]],
                                None,
                                None,
                                None
                            )
                        ]
                    ),
                    xa_air_mk_term(
                        "br",
                        vec![vec![sym("var"), k8], vec![sym("blk-ref"), e21, None], vec![sym("blk-ref"), fb_nm, None]],
                        None,
                        None
                    ),
                    None
                );
                let orig_tail = xa_air_r1_vec_slice(blks, 1, nb, None);
                let all_extra = xa_append_fast(
                    vec![bd0, bd1b, bd1, bd2, bd2c, bd2b, bd3c, bd4c],
                    xa_append_fast(
                        c01,
                        xa_append_fast(
                            c02,
                            xa_append_fast(c10, xa_append_fast(c12, xa_append_fast(c20, xa_append_fast(c21, vec![fb_blk]))))
                        )
                    )
                );
                let b_all = xa_air_list_to_vec(
                    cons(
                        b0_new,
                        xa_append_fast(all_extra, reverse(xa_air_opt_gvn_prefix(orig_tail, 0, orig_tail.len(), None)))
                    )
                );
                xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn_, b_all))
            }
        }
    }
}

// local
fn xa_air_r4dp_has_abi_p(attrs: Val) -> Val {
    if attrs.is_none() {
        None
    } else if (pairp(head(attrs)) && (head(head(attrs)).to_string() == "abi")) {
        true
    } else {
        xa_air_r4dp_has_abi_p(tail(attrs))
    }
}

// local
fn xa_air_r4dp_find_dead_param(fn_: Val, ps: Val, blks: Vec<Val>, nb: i64, idx: i64) -> Val {
    if ps.is_none() {
        -1
    } else {
        let p = head(ps);
        let pnm = xa_air_v_param_name(p);
        if ((idx > 0) &&
            (!(al_truthy(&(xa_air_r4jp_uses_in_p(xa_air_r4en_range(0, nb, None), blks, pnm))))) &&
            al_truthy(&(xa_air_r2u_facts_clean_p(fn_, blks, map_put(HashMap::new(), pnm, true))))) {
            idx
        } else {
            xa_air_r4dp_find_dead_param(fn_, tail(ps), blks, nb, al_wrap((idx + 1)))
        }
    }
}

/// Verify EVERY `call` and `tailcall` across `fns` to `nm` has exact arity `np` (and optionally var arg at `req-var-idx`).
// local
fn xa_air_r4dp_callers_arity_ok(fns: Val, nm: Val, np: i64, req_var_idx: i64, skip_nm: Val) -> Val {
    if fns.is_none() {
        true
    } else {
        let fn_ = head(fns);
        let blks = xa_air_fn_blocks(fn_);
        if ((!skip_nm.is_none()) && (xa_air_fn_name(fn_).to_string() == skip_nm)) {
            xa_air_r4dp_callers_arity_ok(tail(fns), nm, np, req_var_idx, skip_nm)
        } else if al_truthy(&(xa_air_r4dp_blks_arity_ok(blks, 0, blks.len(), nm, np, req_var_idx))) {
            xa_air_r4dp_callers_arity_ok(tail(fns), nm, np, req_var_idx, skip_nm)
        } else {
            None
        }
    }
}

// local
fn xa_air_r4dp_blks_arity_ok(blks: Vec<Val>, b: i64, nb: i64, nm: Val, np: i64, req_var_idx: i64) -> Val {
    if (b >= nb) {
        true
    } else {
        let blk = al_vec_ref(blks, b);
        let iv = xa_air_blk_insts(blk);
        let tm = xa_air_blk_term(blk);
        let tm_ok = if ((!tm.is_none()) &&
                (xa_air_term_op(tm).to_string() == "tailcall") &&
                pairp(xa_air_term_args(tm)) &&
                al_eq(xa_air_v_op_tag(head(xa_air_term_args(tm))), sym("imm-sym")) &&
                (xa_air_v_op_arg1(head(xa_air_term_args(tm))).to_string() == nm)) {
            {
                let as_ = tail(xa_air_term_args(tm));
                (
                    (xa_list_len(as_) == np) &&
                    ((req_var_idx < 0) || al_eq(xa_air_v_op_tag(nth(req_var_idx, as_)), sym("var")))
                )
            }
        } else {
            true
        };
        if (al_truthy(&(tm_ok)) &&
            al_truthy(&(xa_air_r4dp_iv_arity_ok(iv, 0, iv.len(), nm, np, req_var_idx)))) {
            xa_air_r4dp_blks_arity_ok(blks, al_wrap((b + 1)), nb, nm, np, req_var_idx)
        } else {
            None
        }
    }
}

// local
fn xa_air_r4dp_iv_arity_ok(iv: Vec<Val>, i: i64, n: i64, nm: Val, np: i64, req_var_idx: i64) -> Val {
    if (i >= n) {
        true
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        if ((op == "call") &&
            pairp(as_) &&
            al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) &&
            (xa_air_v_op_arg1(head(as_)).to_string() == nm)) {
            let cargs = tail(as_);
            if ((xa_list_len(cargs) == np) &&
                ((req_var_idx < 0) || al_eq(xa_air_v_op_tag(nth(req_var_idx, cargs)), sym("var")))) {
                xa_air_r4dp_iv_arity_ok(iv, al_wrap((i + 1)), n, nm, np, req_var_idx)
            } else {
                None
            }
        } else {
            xa_air_r4dp_iv_arity_ok(iv, al_wrap((i + 1)), n, nm, np, req_var_idx)
        }
    }
}

// local
fn xa_air_r4dp_collect(all_fns: Val, fns: Val, ptw_m: Val, bad_m: Val, dp_m: Val) -> Val {
    if fns.is_none() {
        dp_m
    } else {
        let fn_ = head(fns);
        let nm = xa_air_fn_name(fn_).to_string();
        let at = xa_air_fn_attrs(fn_);
        let ps = xa_air_fn_params(fn_);
        let blks = xa_air_fn_blocks(fn_);
        let nb = blks.len();
        if ((!ptw_m.contains_key(nm)) ||
            bad_m.contains_key(nm) ||
            (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) ||
            al_truthy(&(xa_air_v_has_attr_p(at, "raw-mv"))) ||
            al_truthy(&(xa_air_v_has_attr_p(at, "ffi-export"))) ||
            al_truthy(&(xa_air_r4dp_has_abi_p(at))) ||
            (!(xa_list_len(xa_air_fn_rets(fn_)) == 1)) ||
            (xa_list_len(ps) < 2)) {
            xa_air_r4dp_collect(all_fns, tail(fns), ptw_m, bad_m, dp_m)
        } else {
            let bi = xa_air_fn_blkidx(fn_);
            let preds_m = nth(0, xa_air_opt_blks_pri(blks, bi));
            let it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, HashMap::new());
            let b0_ok = (preds_m.get(0).is_none() && (!it.contains_key(xa_air_blk_name(blks[0]).to_string())));
            let di = (if al_truthy(&(b0_ok)) { xa_air_r4dp_find_dead_param(fn_, ps, blks, nb, 0) } else { -1 });
            let dp1 = if ((di > 0) && al_truthy(&(xa_air_r4dp_callers_arity_ok(all_fns, nm, xa_list_len(ps), -1, None)))) {
                map_put(dp_m, nm, cons(di, xa_list_len(ps)))
            } else {
                dp_m
            };
            xa_air_r4dp_collect(all_fns, tail(fns), ptw_m, bad_m, dp1)
        }
    }
}

// local
fn xa_air_r4dp_rw_iv(iv: Vec<Val>, i: i64, n: i64, dp_m: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        cons((if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { iv }), chg)
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        if ((op == "call") && pairp(as_) && al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym"))) {
            let cnm = xa_air_v_op_arg1(head(as_)).to_string();
            let dp = dp_m.get(cnm);
            let cargs = tail(as_);
            let hit_dp = ((!dp.is_none()) && (xa_list_len(cargs) == tail(dp)));
            let ins1 = if al_truthy(&(hit_dp)) {
                xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    op,
                    cons(head(as_), xa_air_r4d2_drop_nth(cargs, head(dp), 0, None)),
                    xa_air_inst_facts(ins),
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins)
                )
            } else {
                ins
            };
            xa_air_r4dp_rw_iv(iv, al_wrap((i + 1)), n, dp_m, cons(ins1, acc), (if al_truthy(&(chg)) { chg } else { hit_dp }))
        } else {
            xa_air_r4dp_rw_iv(iv, al_wrap((i + 1)), n, dp_m, cons(ins, acc), chg)
        }
    }
}

// local
fn xa_air_r4dp_rw_blks(blks: Vec<Val>, b: i64, nb: i64, dp_m: Val, acc: Val, chg: Val) -> Val {
    if (b >= nb) {
        cons((if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { blks }), chg)
    } else {
        let blk = al_vec_ref(blks, b);
        let tm = xa_air_blk_term(blk);
        let r = xa_air_r4dp_rw_iv(xa_air_blk_insts(blk), 0, xa_air_blk_insts(blk).len(), dp_m, None, None);
        let t_hit = if (!tm.is_none()) {
            if (xa_air_term_op(tm).to_string() == "tailcall") {
                if pairp(xa_air_term_args(tm)) {
                    if al_eq(xa_air_v_op_tag(head(xa_air_term_args(tm))), sym("imm-sym")) {
                        {
                            let cnm = xa_air_v_op_arg1(head(xa_air_term_args(tm))).to_string();
                            let dp = dp_m.get(cnm);
                            ((!dp.is_none()) && (xa_list_len(tail(xa_air_term_args(tm))) == tail(dp)))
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
        let tm1 = if al_truthy(&(t_hit)) {
            {
                let tas = xa_air_term_args(tm);
                let dp = dp_m.get(xa_air_v_op_arg1(head(tas)).to_string());
                xa_air_mk_term(
                    "tailcall",
                    cons(head(tas), xa_air_r4d2_drop_nth(tail(tas), head(dp), 0, None)),
                    xa_air_term_src(tm),
                    xa_air_term_attrs(tm)
                )
            }
        } else {
            tm
        };
        let bchg = al_or(tail(r), || t_hit);
        let nbk = if al_truthy(&(bchg)) {
            xa_air_mk_blk(b, xa_air_blk_name(blk), xa_air_blk_params(blk), head(r), tm1, xa_air_blk_attrs(blk))
        } else {
            blk
        };
        xa_air_r4dp_rw_blks(blks, al_wrap((b + 1)), nb, dp_m, cons(nbk, acc), (if al_truthy(&(chg)) { chg } else { bchg }))
    }
}

// local
fn xa_air_r4dp_rw_fn(fn_: Val, dp_m: Val) -> Val {
    let nm = xa_air_fn_name(fn_).to_string();
    let dp = dp_m.get(nm);
    let blks = xa_air_fn_blocks(fn_);
    let nb = blks.len();
    let r = xa_air_r4dp_rw_blks(blks, 0, nb, dp_m, None, None);
    let b1 = head(r);
    let ps1 = if (!dp.is_none()) {
        xa_air_r4d2_drop_nth(xa_air_fn_params(fn_), head(dp), 0, None)
    } else {
        xa_air_fn_params(fn_)
    };
    let b2 = if (!dp.is_none()) {
        {
            let e0 = b1[0];
            let ne0 = xa_air_mk_blk(
                0,
                xa_air_blk_name(e0),
                ps1,
                xa_air_blk_insts(e0),
                xa_air_blk_term(e0),
                xa_air_blk_attrs(e0)
            );
            xa_air_r2_apply_edits(b1, 0, nb, map_put(HashMap::new(), 0, ne0), None)
        }
    } else {
        b1
    };
    if (dp.is_none() && (!al_truthy(&(tail(r))))) {
        fn_
    } else {
        let f1 = xa_air_mk_fn(
            xa_air_fn_name(fn_),
            ps1,
            xa_air_fn_rets(fn_),
            xa_air_fn_effects(fn_),
            xa_air_fn_caps(fn_),
            b2,
            HashMap::new(),
            None,
            HashMap::new(),
            xa_air_fn_attrs(fn_)
        );
        xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(f1, b2))
    }
}

// local
fn xa_air_r4dp_map_fns(fns: Val, dp_m: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else {
        xa_air_r4dp_map_fns(tail(fns), dp_m, cons(xa_air_r4dp_rw_fn(head(fns), dp_m), acc))
    }
}

/// Collect every function symbol appearing anywhere other than as the direct callee of a `call`/`tailcall` (fail-closed!).
// local
fn xa_air_r4dp_bad_ops(ops: Val, wl: Val, m: Val) -> Val {
    if ops.is_none() {
        if wl.is_none() {
            m
        } else {
            xa_air_r4dp_bad_ops(head(wl), tail(wl), m)
        }
    } else {
        let a = head(ops);
        let tg = xa_air_v_op_tag(a);
        if al_eq(tg, sym("imm-sym")) {
            xa_air_r4dp_bad_ops(tail(ops), wl, map_put(m, xa_air_v_op_arg1(a).to_string(), true))
        } else if al_eq(tg, sym("blk-ref")) {
            xa_air_r4dp_bad_ops(xa_air_v_op_arg2(a), cons(tail(ops), wl), m)
        } else if al_eq(tg, sym("sw-arm")) {
            xa_air_r4dp_bad_ops(vec![nth(2, a)], cons(tail(ops), wl), m)
        } else {
            xa_air_r4dp_bad_ops(tail(ops), wl, m)
        }
    }
}

// local
fn xa_air_r4dp_bad_iv(iv: Vec<Val>, i: i64, n: i64, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let ops = if ((op == "call") && pairp(as_) && al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym"))) {
            tail(as_)
        } else {
            as_
        };
        xa_air_r4dp_bad_iv(iv, al_wrap((i + 1)), n, xa_air_r4dp_bad_ops(ops, None, m))
    }
}

// local
fn xa_air_r4dp_bad_blks(blks: Vec<Val>, b: i64, nb: i64, m: Val) -> Val {
    if (b >= nb) {
        m
    } else {
        let blk = al_vec_ref(blks, b);
        let tm = xa_air_blk_term(blk);
        let m1 = xa_air_r4dp_bad_iv(xa_air_blk_insts(blk), 0, xa_air_blk_insts(blk).len(), m);
        let tops = if tm.is_none() {
            None
        } else {
            {
                let as_ = xa_air_term_args(tm);
                if ((xa_air_term_op(tm).to_string() == "tailcall") &&
                    pairp(as_) &&
                    al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym"))) {
                    tail(as_)
                } else {
                    as_
                }
            }
        };
        xa_air_r4dp_bad_blks(blks, al_wrap((b + 1)), nb, xa_air_r4dp_bad_ops(tops, None, m1))
    }
}

// local
fn xa_air_r4dp_collect_bad(fns: Val, m: Val) -> Val {
    if fns.is_none() {
        m
    } else {
        let blks = xa_air_fn_blocks(head(fns));
        xa_air_r4dp_collect_bad(tail(fns), xa_air_r4dp_bad_blks(blks, 0, blks.len(), m))
    }
}

pub fn xa_air_opt_r4_ptw_dead_ret_fns(fns: Val) -> Val {
    let ptw_m = xa_air_r3_ptw_twins_map(fns);
    let bad_m = xa_air_r4dp_collect_bad(fns, HashMap::new());
    let dp_m = xa_air_r4dp_collect(fns, fns, ptw_m, bad_m, HashMap::new());
    if (dp_m.len() == 0) {
        fns
    } else {
        xa_air_r4dp_map_fns(fns, dp_m, None)
    }
}

pub fn xa_air_opt_r4_post_fn(fn_: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) {
        fn_
    } else {
        let f0 = xa_air_opt_r4_sink_b0_cmp_fn(fn_);
        let f1 = xa_air_opt_r4_push_jparam_fn(f0);
        let f2 = xa_air_opt_r4_rec_mv_leaf_fn(f1);
        let f3 = xa_air_opt_r4_simp_select_store_fn(f2);
        let f4 = xa_air_opt_r4_promote_loop_slot_fn(f3);
        let f5 = xa_air_opt_r4_i32_sar3_fn(f4);
        let f6 = xa_air_opt_r4_sroa_cons_fn(f5);
        xa_air_opt_r5_post_fn(f6)
    }
}

// local
fn xa_air_r4uf_param_safe_fix_p(p: Val) -> Val {
    if ((!(xa_air_v_param_type(p).to_string() == "val")) || (xa_list_len(p) < 3)) {
        None
    } else {
        xa_air_r4uf_facts_ok(nth(2, p), None, None)
    }
}

// local
fn xa_air_r4uf_facts_ok(fs: Val, has_fix: Val, has_rng: Val) -> Val {
    if fs.is_none() {
        (if al_truthy(&(has_fix)) { has_rng } else { None })
    } else if (head(fs).to_string() == "fix") {
        xa_air_r4uf_facts_ok(tail(fs), true, has_rng)
    } else if (pairp(head(fs)) &&
        (head(head(fs)).to_string() == "range") &&
        (xa_list_len(head(fs)) == 3) &&
        al_truthy(&(xa_air_s3_fixnum_p(nth(1, head(fs))))) &&
        al_truthy(&(xa_air_s3_fixnum_p(nth(2, head(fs))))) &&
        (nth(1, head(fs)) >= -1000000000000000) &&
        (nth(2, head(fs)) <= 1000000000000000)) {
        xa_air_r4uf_facts_ok(tail(fs), has_fix, true)
    } else {
        xa_air_r4uf_facts_ok(tail(fs), has_fix, has_rng)
    }
}

// local
fn xa_air_r4uf_cmp_op_p(op: String) -> Val {
    (
        (op == "l.ge") ||
        ((op == "l.lt") || ((op == "l.le") || ((op == "l.gt") || ((op == "l.eq") || (op == "l.ne")))))
    )
}

/// Check every instruction & terminator in `fn`: verify `vb` is used ONLY in `l.sar vb 3`, `cmp vb 8*m`, or `l.add vb 8*m`,
/// `add` result ONLY in `l.fix.word`, `fix.word` ONLY as arg `pidx` of self-call to `fname`, AND EVERY self-call in `fn`
/// has exact arity `np` with arg `pidx` in `fw-m` and ZERO self-`tailcall`s!
// local
fn xa_air_r4uf_all_self_calls_ok(blks: Vec<Val>, b: i64, nb: i64, fname: Val, pidx: i64, np: i64, fw_m: Val) -> Val {
    if (b >= nb) {
        true
    } else {
        let blk = al_vec_ref(blks, b);
        let tm = xa_air_blk_term(blk);
        let self_tc = (
            (!tm.is_none()) &&
            (
                (xa_air_term_op(tm).to_string() == "tailcall") &&
                (
                    pairp(xa_air_term_args(tm)) &&
                    (
                        al_eq(xa_air_v_op_tag(head(xa_air_term_args(tm))), sym("imm-sym")) &&
                        (xa_air_v_op_arg1(head(xa_air_term_args(tm))).to_string() == fname)
                    )
                )
            )
        );
        if (al_truthy(&(self_tc)) ||
            (!(al_truthy(&(xa_air_r4uf_iv_self_calls_ok(xa_air_blk_insts(blk), 0, xa_air_blk_insts(blk).len(), fname, pidx, np, fw_m)))))) {
            None
        } else {
            xa_air_r4uf_all_self_calls_ok(blks, al_wrap((b + 1)), nb, fname, pidx, np, fw_m)
        }
    }
}

// local
fn xa_air_r4uf_iv_self_calls_ok(iv: Vec<Val>, i: i64, n: i64, fname: Val, pidx: i64, np: i64, fw_m: Val) -> Val {
    if (i >= n) {
        true
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        if ((op == "call") &&
            pairp(as_) &&
            al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) &&
            (xa_air_v_op_arg1(head(as_)).to_string() == fname)) {
            let cargs = tail(as_);
            if ((xa_list_len(cargs) == np) &&
                al_eq(xa_air_v_op_tag(nth(pidx, cargs)), sym("var")) &&
                fw_m.contains_key(xa_air_v_op_arg1(nth(pidx, cargs)))) {
                xa_air_r4uf_iv_self_calls_ok(iv, al_wrap((i + 1)), n, fname, pidx, np, fw_m)
            } else {
                None
            }
        } else {
            xa_air_r4uf_iv_self_calls_ok(iv, al_wrap((i + 1)), n, fname, pidx, np, fw_m)
        }
    }
}

// local
fn xa_air_r4uf_check_vb(fn_: Val, blks: Vec<Val>, nb: i64, fname: Val, pidx: i64, np: i64, vb: Val) -> Val {
    let a_res = xa_air_r4uf_scan_vb(blks, 0, nb, vb, HashMap::new(), HashMap::new(), true);
    if ((!(al_truthy(&(nth(0, a_res))))) ||
        (!(al_truthy(&(xa_air_r2u_facts_clean_p(fn_, blks, nth(2, a_res))))))) {
        None
    } else {
        let add_m = nth(1, a_res);
        let f_res = xa_air_r4uf_scan_adds(blks, 0, nb, add_m, HashMap::new(), true);
        if (!al_truthy(&(head(f_res)))) {
            None
        } else {
            let fw_m = tail(f_res);
            if (al_truthy(&(xa_air_r4uf_scan_fws(blks, 0, nb, fname, pidx, fw_m))) &&
                al_truthy(&(xa_air_r4uf_all_self_calls_ok(blks, 0, nb, fname, pidx, np, fw_m))) &&
                al_truthy(&(xa_air_r2u_facts_clean_p(fn_, blks, fw_m)))) {
                vec![add_m, fw_m]
            } else {
                None
            }
        }
    }
}

// local
fn xa_air_r4uf_scan_vb(blks: Vec<Val>, b: i64, nb: i64, vb: Val, add_m: Val, sar_m: Val, ok: Val) -> Val {
    if ((!al_truthy(&(ok))) || (b >= nb)) {
        vec![ok, add_m, sar_m]
    } else {
        let blk = al_vec_ref(blks, b);
        let tm = xa_air_blk_term(blk);
        if ((!tm.is_none()) &&
            (xa_air_r4_collect_vars_ops(xa_air_term_args(tm), HashMap::new())).contains_key(vb)) {
            vec![None, add_m, sar_m]
        } else {
            let r = xa_air_r4uf_scan_vb_iv(xa_air_blk_insts(blk), 0, xa_air_blk_insts(blk).len(), vb, add_m, sar_m);
            xa_air_r4uf_scan_vb(blks, al_wrap((b + 1)), nb, vb, nth(1, r), nth(2, r), nth(0, r))
        }
    }
}

// local
fn xa_air_r4uf_scan_vb_iv(iv: Vec<Val>, i: i64, n: i64, vb: Val, add_m: Val, sar_m: Val) -> Val {
    if (i >= n) {
        vec![true, add_m, sar_m]
    } else {
        let ins = al_vec_ref(iv, i);
        let vs = xa_air_r4_inst_vars(ins, HashMap::new());
        if (!vs.contains_key(vb)) {
            xa_air_r4uf_scan_vb_iv(iv, al_wrap((i + 1)), n, vb, add_m, sar_m)
        } else {
            let op = xa_air_inst_op(ins).to_string();
            let as_ = xa_air_inst_args(ins);
            let d = xa_air_r4_one_dst(ins);
            if ((op == "l.sar") &&
                (!d.is_none()) &&
                xa_air_inst_facts(ins).is_none() &&
                (xa_list_len(as_) == 2) &&
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                (xa_air_v_op_arg1(nth(0, as_)) == vb) &&
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
                (xa_air_v_op_arg1(nth(1, as_)) == 3)) {
                xa_air_r4uf_scan_vb_iv(iv, al_wrap((i + 1)), n, vb, add_m, map_put(sar_m, d, true))
            } else if (al_truthy(&(xa_air_r4uf_cmp_op_p(op))) &&
                (!d.is_none()) &&
                xa_air_inst_facts(ins).is_none() &&
                (xa_list_len(as_) == 2) &&
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                (xa_air_v_op_arg1(nth(0, as_)) == vb) &&
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
                al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_))))) &&
                al_truthy(&({
                    let m = xa_air_v_op_arg1(nth(1, as_));
                    ((m >= -1000000000000000) && ((m <= 1000000000000000) && ((m & 7) == 0)))
                }))) {
                xa_air_r4uf_scan_vb_iv(iv, al_wrap((i + 1)), n, vb, add_m, sar_m)
            } else if ((op == "l.add") &&
                (!d.is_none()) &&
                xa_air_inst_facts(ins).is_none() &&
                (xa_list_len(as_) == 2) &&
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                (xa_air_v_op_arg1(nth(0, as_)) == vb) &&
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
                al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_))))) &&
                al_truthy(&({
                    let m = xa_air_v_op_arg1(nth(1, as_));
                    ((m >= -8192) && ((m <= 8192) && ((m & 7) == 0)))
                }))) {
                xa_air_r4uf_scan_vb_iv(iv, al_wrap((i + 1)), n, vb, map_put(add_m, d, al_div(xa_air_v_op_arg1(nth(1, as_)), 8)), sar_m)
            } else {
                vec![None, add_m, sar_m]
            }
        }
    }
}

// local
fn xa_air_r4uf_scan_adds(blks: Vec<Val>, b: i64, nb: i64, add_m: Val, fw_m: Val, ok: Val) -> Val {
    if ((!al_truthy(&(ok))) || (b >= nb)) {
        cons(ok, fw_m)
    } else {
        let blk = al_vec_ref(blks, b);
        let tm = xa_air_blk_term(blk);
        if ((!tm.is_none()) &&
            al_truthy(&(xa_air_r4jt_overlap_p(map_keys(add_m), xa_air_r4_collect_vars_ops(xa_air_term_args(tm), HashMap::new()))))) {
            cons(None, fw_m)
        } else {
            let r = xa_air_r4uf_scan_adds_iv(xa_air_blk_insts(blk), 0, xa_air_blk_insts(blk).len(), add_m, fw_m);
            xa_air_r4uf_scan_adds(blks, al_wrap((b + 1)), nb, add_m, tail(r), head(r))
        }
    }
}

// local
fn xa_air_r4uf_scan_adds_iv(iv: Vec<Val>, i: i64, n: i64, add_m: Val, fw_m: Val) -> Val {
    if (i >= n) {
        cons(true, fw_m)
    } else {
        let ins = al_vec_ref(iv, i);
        let vs = xa_air_r4_inst_vars(ins, HashMap::new());
        if (!(al_truthy(&(xa_air_r4jt_overlap_p(map_keys(add_m), vs))))) {
            xa_air_r4uf_scan_adds_iv(iv, al_wrap((i + 1)), n, add_m, fw_m)
        } else {
            let op = xa_air_inst_op(ins).to_string();
            let as_ = xa_air_inst_args(ins);
            let d = xa_air_r4_one_dst(ins);
            if ((op == "l.fix.word") &&
                (!d.is_none()) &&
                xa_air_inst_facts(ins).is_none() &&
                (xa_list_len(as_) == 1) &&
                al_eq(xa_air_v_op_tag(head(as_)), sym("var")) &&
                add_m.contains_key(xa_air_v_op_arg1(head(as_)))) {
                xa_air_r4uf_scan_adds_iv(iv, al_wrap((i + 1)), n, add_m, map_put(fw_m, d, xa_air_v_op_arg1(head(as_))))
            } else {
                cons(None, fw_m)
            }
        }
    }
}

// local
fn xa_air_r4uf_scan_fws(blks: Vec<Val>, b: i64, nb: i64, fname: Val, pidx: i64, fw_m: Val) -> Val {
    if (b >= nb) {
        true
    } else {
        let blk = al_vec_ref(blks, b);
        let tm = xa_air_blk_term(blk);
        if ((!tm.is_none()) &&
            al_truthy(&(xa_air_r4jt_overlap_p(map_keys(fw_m), xa_air_r4_collect_vars_ops(xa_air_term_args(tm), HashMap::new()))))) {
            None
        } else if al_truthy(&(xa_air_r4uf_scan_fws_iv(xa_air_blk_insts(blk), 0, xa_air_blk_insts(blk).len(), fname, pidx, fw_m))) {
            xa_air_r4uf_scan_fws(blks, al_wrap((b + 1)), nb, fname, pidx, fw_m)
        } else {
            None
        }
    }
}

// local
fn xa_air_r4uf_scan_fws_iv(iv: Vec<Val>, i: i64, n: i64, fname: Val, pidx: i64, fw_m: Val) -> Val {
    if (i >= n) {
        true
    } else {
        let ins = al_vec_ref(iv, i);
        let vs = xa_air_r4_inst_vars(ins, HashMap::new());
        if (!(al_truthy(&(xa_air_r4jt_overlap_p(map_keys(fw_m), vs))))) {
            xa_air_r4uf_scan_fws_iv(iv, al_wrap((i + 1)), n, fname, pidx, fw_m)
        } else {
            let op = xa_air_inst_op(ins).to_string();
            let as_ = xa_air_inst_args(ins);
            if ((op == "call") &&
                pairp(as_) &&
                al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) &&
                (xa_air_v_op_arg1(head(as_)).to_string() == fname) &&
                (xa_list_len(tail(as_)) > pidx) &&
                al_eq(xa_air_v_op_tag(nth(pidx, tail(as_))), sym("var")) &&
                fw_m.contains_key(xa_air_v_op_arg1(nth(pidx, tail(as_)))) &&
                (!(al_truthy(&(xa_air_r4jt_overlap_p(map_keys(fw_m), xa_air_r4_collect_vars_ops(xa_air_r4d2_drop_nth(tail(as_), pidx, 0, None), HashMap::new()))))))) {
                xa_air_r4uf_scan_fws_iv(iv, al_wrap((i + 1)), n, fname, pidx, fw_m)
            } else {
                None
            }
        }
    }
}

// local
fn xa_air_r4uf_match_fn(all_fns: Val, fn_: Val, ptw_m: Val, bad_m: Val) -> Val {
    let nm = xa_air_fn_name(fn_).to_string();
    let at = xa_air_fn_attrs(fn_);
    let ps = xa_air_fn_params(fn_);
    let np = xa_list_len(ps);
    let blks = xa_air_fn_blocks(fn_);
    let nb = blks.len();
    if ((!ptw_m.contains_key(nm)) ||
        bad_m.contains_key(nm) ||
        (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) ||
        al_truthy(&(xa_air_v_has_attr_p(at, "raw-mv"))) ||
        al_truthy(&(xa_air_v_has_attr_p(at, "ffi-export"))) ||
        al_truthy(&(xa_air_r4dp_has_abi_p(at))) ||
        (np < 2) ||
        (!(al_truthy(&(xa_air_r4_no_reg_p(blks, 0, nb)))))) {
        None
    } else {
        let b0 = blks[0];
        let iv0 = xa_air_blk_insts(b0);
        let tm0 = xa_air_blk_term(b0);
        let bi = xa_air_fn_blkidx(fn_);
        let preds_m = nth(0, xa_air_opt_blks_pri(blks, bi));
        let it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, HashMap::new());
        let i0 = (if (iv0.len() > 0) { iv0[0] } else { None });
        if (i0.is_none() ||
            pairp(preds_m.get(0)) ||
            it.contains_key(xa_air_blk_name(b0).to_string()) ||
            (!(xa_air_inst_op(i0).to_string() == "l.val.bits")) ||
            (!xa_air_inst_facts(i0).is_none()) ||
            (!(xa_list_len(xa_air_inst_args(i0)) == 1)) ||
            (!(al_eq(xa_air_v_op_tag(head(xa_air_inst_args(i0))), sym("var"))))) {
            None
        } else {
            let pnm = xa_air_v_op_arg1(head(xa_air_inst_args(i0)));
            let vb = xa_air_r4_one_dst(i0);
            let pidx = xa_air_r4sp_find_iv_pos(ps, pnm, 0);
            if ((pidx <= 0) ||
                vb.is_none() ||
                (!(al_truthy(&(xa_air_r4uf_param_safe_fix_p(nth(pidx, ps)))))) ||
                al_truthy(&(xa_air_r4jp_uses_outside_p(blks, 0, nb, 0, HashMap::new(), pnm))) ||
                al_truthy(&(xa_air_r4jp_iv_uses(iv0, 1, iv0.len(), pnm))) ||
                ((!tm0.is_none()) &&
                    (xa_air_r4_collect_vars_ops(xa_air_term_args(tm0), HashMap::new())).contains_key(pnm)) ||
                (!(al_truthy(&(xa_air_r2u_facts_clean_p(fn_, blks, map_put(map_put(HashMap::new(), pnm, true), vb, true)))))) ||
                (!(al_truthy(&(xa_air_r4dp_callers_arity_ok(all_fns, nm, np, pidx, nm)))))) {
                None
            } else {
                let chk = xa_air_r4uf_check_vb(fn_, blks, nb, nm, pidx, np, vb);
                if (chk.is_none() || ((nth(1, chk)).len() == 0)) {
                    None
                } else {
                    vec![pidx, pnm, vb, nth(0, chk), nth(1, chk), np]
                }
            }
        }
    }
}

/// Rewrite `F` itself: change param `pidx` to `(pnm i64)`, drop `l.val.bits pnm`, replace `l.sar vb 3 -> pnm`,
/// `cmp vb 8*m -> cmp pnm m`, `l.add vb 8*m -> l.add pnm m`, drop `l.fix.word`, pass `add` dst directly in self-call!
// local
fn xa_air_r4uf_rw_self_iv(iv: Vec<Val>, i: i64, n: i64, fname: Val, pidx: i64, pnm: Val, vb: Val, add_m: Val, fw_m: Val, sub_m: Val, acc: Val) -> Val {
    if (i >= n) {
        cons(xa_air_list_to_vec(reverse(acc)), sub_m)
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let d = xa_air_r4_one_dst(ins);
        if ((op == "l.val.bits") && (d == vb)) {
            xa_air_r4uf_rw_self_iv(iv, al_wrap((i + 1)), n, fname, pidx, pnm, vb, add_m, fw_m, sub_m, acc)
        } else if ((op == "l.sar") &&
            (!d.is_none()) &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, as_)) == vb)) {
            xa_air_r4uf_rw_self_iv(iv, al_wrap((i + 1)), n, fname, pidx, pnm, vb, add_m, fw_m, map_put(sub_m, d, vec![sym("var"), pnm]), acc)
        } else if (al_truthy(&(xa_air_r4uf_cmp_op_p(op))) &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, as_)) == vb)) {
            let ni = xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                op,
                vec![vec![sym("var"), pnm], vec![sym("imm-i"), al_div(xa_air_v_op_arg1(nth(1, as_)), 8)]],
                None,
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            );
            xa_air_r4uf_rw_self_iv(iv, al_wrap((i + 1)), n, fname, pidx, pnm, vb, add_m, fw_m, sub_m, cons(ni, acc))
        } else if ((op == "l.add") && (!d.is_none()) && add_m.contains_key(d)) {
            let ni = xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                "l.add",
                vec![vec![sym("var"), pnm], vec![sym("imm-i"), add_m.get(d)]],
                None,
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            );
            xa_air_r4uf_rw_self_iv(iv, al_wrap((i + 1)), n, fname, pidx, pnm, vb, add_m, fw_m, sub_m, cons(ni, acc))
        } else if ((op == "l.fix.word") && (!d.is_none()) && fw_m.contains_key(d)) {
            xa_air_r4uf_rw_self_iv(iv, al_wrap((i + 1)), n, fname, pidx, pnm, vb, add_m, fw_m, sub_m, acc)
        } else if ((op == "call") &&
            pairp(as_) &&
            al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) &&
            (xa_air_v_op_arg1(head(as_)).to_string() == fname) &&
            (xa_list_len(tail(as_)) > pidx) &&
            al_eq(xa_air_v_op_tag(nth(pidx, tail(as_))), sym("var")) &&
            fw_m.contains_key(xa_air_v_op_arg1(nth(pidx, tail(as_))))) {
            let a_nm = fw_m.get(xa_air_v_op_arg1(nth(pidx, tail(as_))));
            let cargs1 = xa_air_r4uf_set_nth(tail(as_), pidx, vec![sym("var"), a_nm], 0, None);
            let ni = xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                op,
                cons(head(as_), cargs1),
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            );
            xa_air_r4uf_rw_self_iv(iv, al_wrap((i + 1)), n, fname, pidx, pnm, vb, add_m, fw_m, sub_m, cons(ni, acc))
        } else {
            xa_air_r4uf_rw_self_iv(iv, al_wrap((i + 1)), n, fname, pidx, pnm, vb, add_m, fw_m, sub_m, cons(ins, acc))
        }
    }
}

// local
fn xa_air_r4uf_set_nth(xs: Val, k: i64, nv: Val, i: i64, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if (i == k) {
        xa_air_r4uf_set_nth(tail(xs), k, nv, al_wrap((i + 1)), cons(nv, acc))
    } else {
        xa_air_r4uf_set_nth(tail(xs), k, nv, al_wrap((i + 1)), cons(head(xs), acc))
    }
}

// local
fn xa_air_r4uf_rw_self_blks(blks: Vec<Val>, b: i64, nb: i64, fname: Val, pidx: i64, pnm: Val, vb: Val, add_m: Val, fw_m: Val, ps1: Val, sub_m: Val, acc: Val) -> Val {
    if (b >= nb) {
        cons(xa_air_list_to_vec(reverse(acc)), sub_m)
    } else {
        let blk = al_vec_ref(blks, b);
        let r = xa_air_r4uf_rw_self_iv(xa_air_blk_insts(blk), 0, xa_air_blk_insts(blk).len(), fname, pidx, pnm, vb, add_m, fw_m, sub_m, None);
        let ps = (if (b == 0) { ps1 } else { xa_air_blk_params(blk) });
        xa_air_r4uf_rw_self_blks(blks, al_wrap((b + 1)), nb, fname, pidx, pnm, vb, add_m, fw_m, ps1, tail(r), cons(
            xa_air_mk_blk(b, xa_air_blk_name(blk), ps, head(r), xa_air_blk_term(blk), xa_air_blk_attrs(blk)),
            acc
        ))
    }
}

/// Rewrite external callers of `uf-m`: unbox arg `pidx` via `l.val.bits + l.sar 3` right before `call`/`tailcall`!
// local
fn xa_air_r4uf_rw_caller_iv(iv: Vec<Val>, i: i64, n: i64, uf_m: Val, self_nm: Val, vt: Val, taken: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        vec![(if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { iv }), taken, chg]
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        if ((op == "call") &&
            pairp(as_) &&
            al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) &&
            al_truthy(&({
                let cnm = xa_air_v_op_arg1(head(as_)).to_string();
                let sp = uf_m.get(cnm);
                ((!sp.is_none()) && ((!(cnm == self_nm)) && (xa_list_len(tail(as_)) == nth(5, sp))))
            }))) {
            let sp = uf_m.get(xa_air_v_op_arg1(head(as_)).to_string());
            let pidx = nth(0, sp);
            let ak = nth(pidx, tail(as_));
            let vb = xa_air_opt_loop_fresh_blk("_r4ufb_", "", i, vt, taken);
            let us = xa_air_opt_loop_fresh_blk("_r4ufs_", "", i, vt, map_put(taken, vb, true));
            let i_vb = xa_air_mk_inst(vec![vec![vb, "i64"]], "l.val.bits", vec![ak], None, None, None);
            let i_us = xa_air_mk_inst(
                vec![vec![us, "i64"]],
                "l.sar",
                vec![vec![sym("var"), vb], vec![sym("imm-i"), 3]],
                None,
                None,
                None
            );
            let ni = xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                op,
                cons(head(as_), xa_air_r4uf_set_nth(tail(as_), pidx, vec![sym("var"), us], 0, None)),
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            );
            xa_air_r4uf_rw_caller_iv(iv, al_wrap((i + 1)), n, uf_m, self_nm, vt, map_put(map_put(taken, vb, true), us, true), cons(ni, cons(i_us, cons(i_vb, acc))), true)
        } else {
            xa_air_r4uf_rw_caller_iv(iv, al_wrap((i + 1)), n, uf_m, self_nm, vt, taken, cons(ins, acc), chg)
        }
    }
}

// local
fn xa_air_r4uf_rw_caller_blks(blks: Vec<Val>, b: i64, nb: i64, uf_m: Val, self_nm: Val, vt: Val, taken: Val, acc: Val, chg: Val) -> Val {
    if (b >= nb) {
        cons((if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { blks }), chg)
    } else {
        let blk = al_vec_ref(blks, b);
        let tm = xa_air_blk_term(blk);
        let r = xa_air_r4uf_rw_caller_iv(xa_air_blk_insts(blk), 0, xa_air_blk_insts(blk).len(), uf_m, self_nm, vt, taken, None, None);
        let t_hit = if (!tm.is_none()) {
            if (xa_air_term_op(tm).to_string() == "tailcall") {
                if pairp(xa_air_term_args(tm)) {
                    if al_eq(xa_air_v_op_tag(head(xa_air_term_args(tm))), sym("imm-sym")) {
                        {
                            let cnm = xa_air_v_op_arg1(head(xa_air_term_args(tm))).to_string();
                            let sp = uf_m.get(cnm);
                            (
                                (!sp.is_none()) &&
                                ((!(cnm == self_nm)) && (xa_list_len(tail(xa_air_term_args(tm))) == nth(5, sp)))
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
        };
        if (!al_truthy(&(t_hit))) {
            xa_air_r4uf_rw_caller_blks(blks, al_wrap((b + 1)), nb, uf_m, self_nm, vt, nth(1, r), cons(
                if al_truthy(&(nth(2, r))) {
                    xa_air_mk_blk(b, xa_air_blk_name(blk), xa_air_blk_params(blk), nth(0, r), tm, xa_air_blk_attrs(blk))
                } else {
                    blk
                },
                acc
            ), (if al_truthy(&(chg)) { chg } else { nth(2, r) }))
        } else {
            let tas = xa_air_term_args(tm);
            let sp = uf_m.get(xa_air_v_op_arg1(head(tas)).to_string());
            let pidx = nth(0, sp);
            let ak = nth(pidx, tail(tas));
            let tk1 = nth(1, r);
            let vb = xa_air_opt_loop_fresh_blk("_r4ufb_", "", al_wrap((b + 1000)), vt, tk1);
            let us = xa_air_opt_loop_fresh_blk("_r4ufs_", "", al_wrap((b + 1000)), vt, map_put(tk1, vb, true));
            let i_vb = xa_air_mk_inst(vec![vec![vb, "i64"]], "l.val.bits", vec![ak], None, None, None);
            let i_us = xa_air_mk_inst(
                vec![vec![us, "i64"]],
                "l.sar",
                vec![vec![sym("var"), vb], vec![sym("imm-i"), 3]],
                None,
                None,
                None
            );
            let iv1 = xa_air_list_to_vec(
                xa_append_fast(
                    reverse(xa_air_opt_gvn_prefix(nth(0, r), 0, (nth(0, r)).len(), None)),
                    vec![i_vb, i_us]
                )
            );
            let tm1 = xa_air_mk_term(
                "tailcall",
                cons(head(tas), xa_air_r4uf_set_nth(tail(tas), pidx, vec![sym("var"), us], 0, None)),
                xa_air_term_src(tm),
                xa_air_term_attrs(tm)
            );
            xa_air_r4uf_rw_caller_blks(blks, al_wrap((b + 1)), nb, uf_m, self_nm, vt, map_put(map_put(tk1, vb, true), us, true), cons(
                xa_air_mk_blk(b, xa_air_blk_name(blk), xa_air_blk_params(blk), iv1, tm1, xa_air_blk_attrs(blk)),
                acc
            ), true)
        }
    }
}

// local
fn xa_air_r4uf_collect(all_fns: Val, fns: Val, ptw_m: Val, bad_m: Val, m: Val) -> Val {
    if fns.is_none() {
        m
    } else {
        let fn_ = head(fns);
        let sp = xa_air_r4uf_match_fn(all_fns, fn_, ptw_m, bad_m);
        xa_air_r4uf_collect(all_fns, tail(fns), ptw_m, bad_m, (if sp.is_none() { m } else { map_put(m, xa_air_fn_name(fn_).to_string(), sp) }))
    }
}

// local
fn xa_air_r4uf_map_fns(fns: Val, uf_m: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else {
        let fn_ = head(fns);
        let nm = xa_air_fn_name(fn_).to_string();
        let sp = uf_m.get(nm);
        let f1 = if sp.is_none() {
            fn_
        } else {
            {
                let pidx = nth(0, sp);
                let pnm = nth(1, sp);
                let vb = nth(2, sp);
                let add_m = nth(3, sp);
                let fw_m = nth(4, sp);
                let ps1 = xa_air_r4uf_set_nth(xa_air_fn_params(fn_), pidx, vec![pnm, "i64"], 0, None);
                let blks = xa_air_fn_blocks(fn_);
                let nb = blks.len();
                let r = xa_air_r4uf_rw_self_blks(blks, 0, nb, nm, pidx, pnm, vb, add_m, fw_m, ps1, HashMap::new(), None);
                let b1 = head(r);
                let sub_m = tail(r);
                let b2 = (if (sub_m.len() == 0) { b1 } else { xa_air_r4ss_sub_blks(b1, 0, nb, sub_m, None) });
                let nf = xa_air_mk_fn(
                    xa_air_fn_name(fn_),
                    ps1,
                    xa_air_fn_rets(fn_),
                    xa_air_fn_effects(fn_),
                    xa_air_fn_caps(fn_),
                    b2,
                    HashMap::new(),
                    None,
                    HashMap::new(),
                    xa_air_fn_attrs(fn_)
                );
                xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(nf, b2))
            }
        };
        let blks2 = xa_air_fn_blocks(f1);
        let cr = xa_air_r4uf_rw_caller_blks(blks2, 0, blks2.len(), uf_m, nm, xa_air_fn_valtbl(f1), HashMap::new(), None, None);
        let f2 = if al_truthy(&(tail(cr))) {
            xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(f1, head(cr)))
        } else {
            f1
        };
        xa_air_r4uf_map_fns(tail(fns), uf_m, cons(f2, acc))
    }
}

pub fn xa_air_opt_r4_unbox_fix_param_fns(fns: Val) -> Val {
    let ptw_m = xa_air_r3_ptw_twins_map(fns);
    let bad_m = xa_air_r4dp_collect_bad(fns, HashMap::new());
    let uf_m = xa_air_r4uf_collect(fns, fns, ptw_m, bad_m, HashMap::new());
    if (uf_m.len() == 0) {
        fns
    } else {
        xa_air_r4uf_map_fns(fns, uf_m, None)
    }
}

pub fn xa_air_opt_r4_post_mod(fns: Val) -> Val {
    xa_air_opt_r5_post_mod(xa_air_opt_r4_unbox_fix_param_fns(xa_air_opt_r4_ptw_dead_ret_fns(xa_air_opt_r4_spec_rec_d2_fns(fns))))
}

/// True when block `b` is tagged `cold` or `pwf-cold`, or is dominated inside the loop (below `h`) by such a block.
pub fn xa_air_opt_loop_lsr_cold_dom_p(b: i64, h: i64, blocks: Val, idom: Val, fuel: i64) -> Val {
    let at = xa_air_blk_attrs(al_vec_ref(blocks, b));
    let p = idom.get(b);
    if (al_truthy(&(xa_air_opt_licm_tag_p(at, "cold"))) ||
        al_truthy(&(xa_air_opt_licm_tag_p(at, "pwf-cold")))) {
        true
    } else if ((b == h) || (fuel <= 0) || p.is_none() || (p == b)) {
        None
    } else {
        xa_air_opt_loop_lsr_cold_dom_p(p, h, blocks, idom, al_wrap((fuel - 1)))
    }
}

/// Block/inst scan rejecting `handler` blocks and `h.catch.enter`/`h.arena.{enter,exit}` ops (disables cold safepoints).
pub fn xa_air_opt_loop_lsr_csp_scan(blocks: Val, b: i64, nb: i64, i: i64, insts: Val, ni: i64) -> Val {
    if (i < ni) {
        let op = xa_air_opt_licm_opstr(xa_air_inst_op(al_vec_ref(insts, i)));
        if (!((op == "h.catch.enter") || (op == "h.arena.enter") || (op == "h.arena.exit"))) {
            xa_air_opt_loop_lsr_csp_scan(blocks, b, nb, al_wrap((i + 1)), insts, ni)
        } else {
            None
        }
    } else if (b >= nb) {
        true
    } else {
        let blk = al_vec_ref(blocks, b);
        let is = xa_air_blk_insts(blk);
        if (!(al_truthy(&(xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "handler"))))) {
            xa_air_opt_loop_lsr_csp_scan(blocks, al_wrap((b + 1)), nb, 0, is, is.len())
        } else {
            None
        }
    }
}

/// Bit position (bits 0..7) of one x86-64 caller-saved GPR in `rax/rcx/rdx/rsi/rdi/r8/r9/r10`, or 0 for non-GPR/reserved.
// local
fn xa_air_opt_loop_lsr_reg_bit(r: Val) -> i64 {
    if (r == "rax") {
        1
    } else if (r == "rcx") {
        2
    } else if (r == "rdx") {
        4
    } else if (r == "rsi") {
        8
    } else if (r == "rdi") {
        16
    } else if (r == "r8") {
        32
    } else if (r == "r9") {
        64
    } else if (r == "r10") {
        128
    } else {
        0
    }
}

/// Union bitmask (0..255) of caller-saved GPRs in register list `rs` (`'all` means all 8 caller-saved GPRs).
// local
fn xa_air_opt_loop_lsr_regs_mask(rs: Val, m: i64) -> i64 {
    if al_eq(rs, sym("all")) {
        255
    } else if (rs.is_none() || (m == 255)) {
        m
    } else {
        xa_air_opt_loop_lsr_regs_mask(tail(rs), (m | xa_air_opt_loop_lsr_reg_bit(head(rs))))
    }
}

/// Popcount of an 8-bit caller-saved GPR clobber bitmask (0..8).
// local
fn xa_air_opt_loop_lsr_pop8(m: i64, acc: i64) -> i64 {
    if (m == 0) {
        acc
    } else {
        xa_air_opt_loop_lsr_pop8((m & al_wrap((m - 1))), al_wrap((acc + 1)))
    }
}

/// Caller-saved GPR clobber bitmask (0..255) for `ins` derived from x86-64 backend constraints; `csp-here` applies
/// only in `cold` blocks of CSP-eligible functions.
pub fn xa_air_opt_loop_lsr_inst_clob_mask(ins: Val, csp_here: Val) -> i64 {
    let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    let ln = op.len();
    let c0 = (if (ln > 0) { al_at(op, 0) } else { 0 });
    if (c0 == 108) {
        let c2 = (if (ln > 2) { al_at(op, 2) } else { 0 });
        if ((c2 == 105) &&
            (op == "l.isa") &&
            al_truthy(&({
                let ka = xa_air_v_get_attr(xa_air_inst_attrs(ins), "isa");
                (pairp(ka) && ((tail(ka) == "a64-hvc0") || (tail(ka) == "a64-smc0")))
            }))) {
            255
        } else {
            xa_air_opt_loop_lsr_regs_mask(xa_be_x64_mir_l_clobbers(op, c2, xa_air_inst_args(ins), sym("all")), 0)
        }
    } else if (c0 == 118) {
        0
    } else if (c0 == 104) {
        let info = xa_air_op_info(op);
        if (info.is_none() || (!((nth(5, info) & 497) == 0))) {
            255
        } else {
            0
        }
    } else if (c0 == 99) {
        if ((op == "call.ext") || (op == "call.ext.raw") || (op == "call.clo")) {
            255
        } else if (op == "call.rt") {
            let as_ = xa_air_inst_args(ins);
            let nm = xa_air_v_callee_name(as_);
            let na = xa_list_len(as_);
            let nd = xa_list_len(xa_air_inst_dsts(ins));
            if ((nm == "rt_w1d_hash_seed") && (na == 1) && (nd == 1)) {
                0
            } else if (((nm == "rt_w1d_in_nursery") || (nm == "rt_w1d_vec_writable")) && (na == 2) && (nd == 1)) {
                128
            } else if (al_truthy(&(csp_here)) &&
                (!(stringp(nm) && al_truthy(&(xa_be_x64_rt_nogc_p(nm))))) &&
                (!(al_truthy(&(xa_air_opt_l_dp_nogc_call_p(op, xa_air_inst_attrs(ins))))))) {
                0
            } else {
                255
            }
        } else if (al_truthy(&(csp_here)) && ((op == "call") || (op == "call.u"))) {
            0
        } else {
            255
        }
    } else {
        255
    }
}

/// Distinct caller-saved GPR clobber count (0..8) from the union of clobbered registers across `bids`.
pub fn xa_air_opt_loop_lsr_clob(bids: Val, fn_: Val, blocks: Val, csp: Val, mask: i64, i: i64, insts: Val, ni: i64, csp_here: Val) -> i64 {
    if (mask == 255) {
        8
    } else if (i < ni) {
        xa_air_opt_loop_lsr_clob(bids, fn_, blocks, csp, (mask | xa_air_opt_loop_lsr_inst_clob_mask(al_vec_ref(insts, i), csp_here)), al_wrap((i + 1)), insts, ni, csp_here)
    } else if bids.is_none() {
        xa_air_opt_loop_lsr_pop8(mask, 0)
    } else {
        let blk = al_vec_ref(blocks, head(bids));
        let dc = xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "cold");
        let fa = xa_air_fn_attrs(fn_);
        let is = xa_air_blk_insts(blk);
        let csp1 = if (al_truthy(&(dc)) && al_eq(csp, sym("unk"))) {
            if (!(al_truthy(&(xa_air_opt_licm_tag_p(fa, "isr"))))) {
                if (!(al_truthy(&(xa_air_opt_licm_tag_p(fa, "acr-preempt"))))) {
                    xa_air_opt_loop_lsr_csp_scan(blocks, 0, blocks.len(), 0, None, 0)
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            csp
        };
        xa_air_opt_loop_lsr_clob(tail(bids), fn_, blocks, csp1, mask, 0, is, is.len(), (if al_truthy(&(dc)) { csp1 } else { None }))
    }
}

/// Number of `'gp`-class header parameters in `ps` (excludes FP, SIMD, and `b1`).
pub fn xa_air_opt_loop_lsr_hdr_gp(ps: Val, n: i64) -> i64 {
    if ps.is_none() {
        n
    } else {
        xa_air_opt_loop_lsr_hdr_gp(tail(ps), (if al_eq(xa_air_opt_licm_rclass(nth(1, head(ps))), sym("gp")) { al_wrap((n + 1)) } else { n }))
    }
}

/// Unwraps free copy/re-tag/refine aliases (`l.val.bits`, `l.fix.word`, `l.copy`, `h.refine`) up to 8 hops.
pub fn xa_air_opt_loop_lsr_canon_var(vn: Val, fx: Val, d: i64) -> Val {
    let ins = (if (d >= 8) { None } else { xa_air_opt_loop_def(vn, fx) });
    if ins.is_none() {
        vn
    } else {
        let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
        let as_ = xa_air_inst_args(ins);
        if (pairp(as_) &&
            al_truthy(&(xa_air_opt_licm_var_p(head(as_)))) &&
            ((op == "l.val.bits") || (op == "l.fix.word") || (op == "l.copy") || (op == "h.refine"))) {
            xa_air_opt_loop_lsr_canon_var(nth(1, head(as_)), fx, al_wrap((d + 1)))
        } else {
            vn
        }
    }
}

/// True when `ins` defines a cheap rematerializable constant that does not permanently pin an invariant GPR.
pub fn xa_air_opt_loop_lsr_remat_p(ins: Val) -> Val {
    if (!ins.is_none()) {
        {
            let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
            let as_ = xa_air_inst_args(ins);
            al_or(
                if (op == "h.const") {
                    if pairp(as_) {
                        if pairp(head(as_)) {
                            {
                                let tg = head(head(as_));
                                (
                                    al_eq(tg, sym("imm-nil")) ||
                                    (
                                        al_eq(tg, sym("imm-t")) ||
                                        (
                                            al_eq(tg, sym("imm-i")) &&
                                            (
                                                numberp(nth(1, head(as_))) &&
                                                ((nth(1, head(as_)) >= -268435456) && (nth(1, head(as_)) < 268435456))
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
                },
                || (if (op == "l.add") { xa_air_opt_licm_no_vars_p(as_) } else { None })
            )
        }
    } else {
        None
    }
}

/// Collects successor block IDs referenced by `ops` (`blk-ref` and `sw-arm` targets) into `(seen . acc)`.
// local
fn xa_air_opt_loop_lsr_succs_ops(ops: Val, blkidx: Val, seen: Val, acc: Val) -> Val {
    if ops.is_none() {
        cons(seen, acc)
    } else {
        let a = head(ops);
        let bn = (if (pairp(a) && al_eq(head(a), sym("blk-ref"))) { nth(1, a) } else { (if (pairp(a) &&
            al_eq(head(a), sym("sw-arm")) &&
            pairp(nth(2, a)) &&
            al_eq(head(nth(2, a)), sym("blk-ref"))) { nth(1, nth(2, a)) } else { None }) });
        let tid = (if bn.is_none() { None } else { blkidx.get(bn) });
        if (numberp(tid) && (!seen.contains_key(tid))) {
            xa_air_opt_loop_lsr_succs_ops(tail(ops), blkidx, map_put(seen, tid, true), cons(tid, acc))
        } else {
            xa_air_opt_loop_lsr_succs_ops(tail(ops), blkidx, seen, acc)
        }
    }
}

/// Collects all CFG successor IDs of block `blk` (both terminator targets and abnormal instruction `blk-ref` targets).
// local
fn xa_air_opt_loop_lsr_blk_succs(blk: Val, blkidx: Val, i: i64, insts: Vec<Val>, ni: i64, seen: Val, acc: Val) -> Val {
    if (i < ni) {
        let r = xa_air_opt_loop_lsr_succs_ops(xa_air_inst_args(al_vec_ref(insts, i)), blkidx, seen, acc);
        xa_air_opt_loop_lsr_blk_succs(blk, blkidx, al_wrap((i + 1)), insts, ni, head(r), tail(r))
    } else {
        let tm = xa_air_blk_term(blk);
        if tm.is_none() {
            acc
        } else {
            tail(xa_air_opt_loop_lsr_succs_ops(xa_air_term_args(tm), blkidx, seen, acc))
        }
    }
}

/// Prepends unvisited successors `ss` to `wl` and marks them in `reach`, returning `(wl . reach)`.
// local
fn xa_air_opt_loop_lsr_add_unseen(ss: Val, wl: Val, reach: Val) -> Val {
    if ss.is_none() {
        cons(wl, reach)
    } else if reach.contains_key(head(ss)) {
        xa_air_opt_loop_lsr_add_unseen(tail(ss), wl, reach)
    } else {
        xa_air_opt_loop_lsr_add_unseen(tail(ss), cons(head(ss), wl), map_put(reach, head(ss), true))
    }
}

/// Collects blocks reachable from header `h` up to `cap`, returning `(reach . succ-m)` or nil on cap overflow.
// local
fn xa_air_opt_loop_lsr_reach(wl: Val, blocks: Val, blkidx: Val, reach: Val, succ_m: Val, cap: i64) -> Val {
    if (reach.len() > cap) {
        None
    } else if wl.is_none() {
        cons(reach, succ_m)
    } else {
        let b = head(wl);
        let blk = al_vec_ref(blocks, b);
        let is = xa_air_blk_insts(blk);
        let ss = xa_air_opt_loop_lsr_blk_succs(blk, blkidx, 0, is, is.len(), HashMap::new(), None);
        let pr = xa_air_opt_loop_lsr_add_unseen(ss, tail(wl), reach);
        xa_air_opt_loop_lsr_reach(head(pr), blocks, blkidx, tail(pr), map_put(succ_m, b, ss), cap)
    }
}

/// Filters `rpo` to blocks in `reach`, reversing into reverse-RPO order.
// local
fn xa_air_opt_loop_lsr_rev_reach(rpo: Val, reach: Val, acc: Val) -> Val {
    if rpo.is_none() {
        acc
    } else if reach.contains_key(head(rpo)) {
        xa_air_opt_loop_lsr_rev_reach(tail(rpo), reach, cons(head(rpo), acc))
    } else {
        xa_air_opt_loop_lsr_rev_reach(tail(rpo), reach, acc)
    }
}

/// Records upward-exposed `'var` reads from `ops` (including `blk-ref`/`sw-arm` edge args) not in `defs`.
// local
fn xa_air_opt_loop_lsr_ops_uses(ops: Val, defs: Val, uses: Val) -> Val {
    if ops.is_none() {
        uses
    } else {
        let a = head(ops);
        if al_truthy(&(xa_air_opt_licm_var_p(a))) {
            let vn = nth(1, a);
            xa_air_opt_loop_lsr_ops_uses(tail(ops), defs, (if (defs.contains_key(vn) || uses.contains_key(vn)) { uses } else { map_put(uses, vn, true) }))
        } else if (pairp(a) && al_eq(head(a), sym("blk-ref"))) {
            xa_air_opt_loop_lsr_ops_uses(xa_append_fast(nth(2, a), tail(ops)), defs, uses)
        } else if (pairp(a) &&
            al_eq(head(a), sym("sw-arm")) &&
            pairp(nth(2, a)) &&
            al_eq(head(nth(2, a)), sym("blk-ref"))) {
            xa_air_opt_loop_lsr_ops_uses(xa_append_fast(nth(2, nth(2, a)), tail(ops)), defs, uses)
        } else {
            xa_air_opt_loop_lsr_ops_uses(tail(ops), defs, uses)
        }
    }
}

/// Scans `insts[i..ni)` forward, recording upward-exposed reads in `uses` and definitions in `defs`.
// local
fn xa_air_opt_loop_lsr_blk_ud(insts: Vec<Val>, i: i64, ni: i64, uses: Val, defs: Val) -> Val {
    if (i >= ni) {
        cons(uses, defs)
    } else {
        let ins = al_vec_ref(insts, i);
        let u1 = xa_air_opt_loop_lsr_ops_uses(xa_air_inst_args(ins), defs, uses);
        let d1 = xa_air_opt_licm_name_set(xa_air_opt_licm_dst_list(xa_air_inst_dsts(ins), None), defs);
        xa_air_opt_loop_lsr_blk_ud(insts, al_wrap((i + 1)), ni, u1, d1)
    }
}

/// Builds `(uses . defs)` map for every block in `rbids` (params in `defs`, terminator/exit edge args in `uses`).
// local
fn xa_air_opt_loop_lsr_ud_map(rbids: Val, blocks: Val, acc: Val) -> Val {
    if rbids.is_none() {
        acc
    } else {
        let b = head(rbids);
        let blk = al_vec_ref(blocks, b);
        let is = xa_air_blk_insts(blk);
        let tm = xa_air_blk_term(blk);
        let pd = xa_air_opt_licm_name_set(xa_air_opt_licm_dst_list(xa_air_blk_params(blk), None), HashMap::new());
        let ud = xa_air_opt_loop_lsr_blk_ud(is, 0, is.len(), HashMap::new(), pd);
        let u2 = if tm.is_none() {
            head(ud)
        } else {
            xa_air_opt_loop_lsr_ops_uses(xa_air_term_args(tm), tail(ud), head(ud))
        };
        xa_air_opt_loop_lsr_ud_map(tail(rbids), blocks, map_put(acc, b, cons(u2, tail(ud))))
    }
}

/// Unions `lin[s] \ defs` for every successor `s` in `ss` into `acc`.
// local
fn xa_air_opt_loop_lsr_succs_in(ss: Val, lin: Val, defs: Val, acc: Val) -> Val {
    if ss.is_none() {
        acc
    } else {
        let li = lin.get(head(ss));
        xa_air_opt_loop_lsr_succs_in(tail(ss), lin, defs, (if li.is_none() { acc } else { xa_air_opt_licm_lv_union(map_keys(li), li, defs, acc) }))
    }
}

/// One backward CFG liveness pass over `rbids`: `lin[b] = uses[b] U ((U_{s in succs[b]} lin[s]) \ defs[b])`.
// local
fn xa_air_opt_loop_lsr_live_pass(rbids: Val, ud_m: Val, succ_m: Val, lin: Val, chg: Val) -> Val {
    if rbids.is_none() {
        cons(lin, chg)
    } else {
        let b = head(rbids);
        let ud = ud_m.get(b);
        let old = lin.get(b);
        let in1 = xa_air_opt_loop_lsr_succs_in(succ_m.get(b), lin, tail(ud), head(ud));
        let grew = (old.is_none() || (!(in1.len() == old.len())));
        xa_air_opt_loop_lsr_live_pass(tail(rbids), ud_m, succ_m, map_put(lin, b, in1), (if al_truthy(&(chg)) { chg } else { grew }))
    }
}

/// Iterates backward CFG liveness to a fixpoint over `rbids` (returns nil if cap `lim` is exceeded).
// local
fn xa_air_opt_loop_lsr_live_fix(rbids: Val, ud_m: Val, succ_m: Val, lin: Val, k: i64, lim: i64) -> Val {
    let r = xa_air_opt_loop_lsr_live_pass(rbids, ud_m, succ_m, lin, None);
    if (!al_truthy(&(tail(r)))) {
        head(r)
    } else if (k >= lim) {
        None
    } else {
        xa_air_opt_loop_lsr_live_fix(rbids, ud_m, succ_m, head(r), al_wrap((k + 1)), lim)
    }
}

/// Counts distinct canonicalized non-rematerializable `'gp` values in `ks` defined outside loop `lp`.
// local
fn xa_air_opt_loop_lsr_count_gp(ks: Val, lp: Val, fx: Val, inv: Val) -> i64 {
    if ks.is_none() {
        inv.len()
    } else {
        let u = xa_air_opt_loop_lsr_canon_var(head(ks), fx, 0);
        let vt = fx[2];
        let st = if ((!inv.contains_key(u)) &&
                al_eq(xa_air_opt_licm_rclass(xa_air_opt_licm_type_of(u, vt)), sym("gp"))) {
            xa_air_opt_licm_site(u, vt, fx[0])
        } else {
            None
        };
        let add = (
            pairp(st) &&
            (
                (!(lp[1].contains_key(nth(0, st)))) &&
                (!(al_truthy(&(xa_air_opt_loop_lsr_remat_p(nth(1, st))))))
            )
        );
        xa_air_opt_loop_lsr_count_gp(tail(ks), lp, fx, (if al_truthy(&(add)) { map_put(inv, u, true) } else { inv }))
    }
}

/// Counts distinct meaningful `'gp` values live-through loop `lp` (live-in at header `h` via CFG liveness).
/// Fails closed to 8 if the reachable CFG exceeds the liveness budget.
pub fn xa_air_opt_loop_lsr_inv_gp(lp: Val, fx: Val) -> i64 {
    let h = lp[0];
    let blocks = fx[0];
    let blkidx = fx[1];
    let rr = xa_air_opt_loop_lsr_reach(vec![h], blocks, blkidx, map_put(HashMap::new(), h, true), HashMap::new(), 512);
    if rr.is_none() {
        8
    } else {
        let rb0 = xa_air_opt_loop_lsr_rev_reach(fx[4], head(rr), None);
        let rbids = (if (xa_list_len(rb0) == head(rr).len()) { rb0 } else { map_keys(head(rr)) });
        let ud_m = xa_air_opt_loop_lsr_ud_map(rbids, blocks, HashMap::new());
        let lin = xa_air_opt_loop_lsr_live_fix(rbids, ud_m, tail(rr), HashMap::new(), 0, 32);
        if lin.is_none() {
            8
        } else {
            let lh = lin.get(h);
            if lh.is_none() {
                0
            } else {
                xa_air_opt_loop_lsr_count_gp(map_keys(lh), lp, fx, HashMap::new())
            }
        }
    }
}

/// Applies `xa-air-m4b-opt-l-fn-pre` to each function in `fns` (used by `xa-air-opt-ptw-order-dump`).
// local
fn xa_air_opt_r4_m4b_pre_loop(fns: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else {
        xa_air_opt_r4_m4b_pre_loop(tail(fns), cons(xa_air_m4b_opt_l_fn_pre(head(fns)), acc))
    }
}

/// Applies `xa-air-m4b-opt-l-fn-post-ro` to each function in `fns` (used by `xa-air-opt-ptw-order-dump`).
// local
fn xa_air_opt_r4_m4b_post_loop(fns: Val, ro_fns: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else {
        xa_air_opt_r4_m4b_post_loop(tail(fns), ro_fns, cons(xa_air_m4b_opt_l_fn_post_ro(head(fns), ro_fns), acc))
    }
}

/// Debugging entry (`alien-compiler --call xa-air-opt-ptw-order-dump --file-arg f.air`): dumps `(std-pre m4b-pre std-post m4b-post)`
/// printed AIR-L strings to verify shift-factoring pass order and parity across both the standard and M4b pipelines.
pub fn xa_air_opt_ptw_order_dump(src: Val) -> Val {
    let pr = xa_air_parse_str(src);
    if al_truthy(&(xa_air_err_p(pr))) {
        tail(pr)
    } else {
        let m = tail(pr);
        let nm = xa_air_mod_name(m);
        let md = xa_air_mod_data(m);
        let at = xa_air_mod_attrs(m);
        let fns0 = xa_air_opt_kd_mod_pass(xa_air_mod_funcs(m), md);
        let sp = xa_air_opt_l_fns_pre_loop(fns0, None);
        let mp = xa_air_opt_r4_m4b_pre_loop(fns0, None);
        let so = xa_air_ptw_post_fns_data(xa_air_ptw_mod_pass_safe(sp, md), md);
        let m0 = xa_air_ipa_svnm_promote_x64(xa_air_opt_l_inline_ro_loop_fns(xa_air_ipa_len_range_l_mod(xa_air_ptw_mod_pass_safe(mp, md), md)));
        let mo = xa_air_opt_r2_post_mod(xa_air_opt_l_inline_straight_mod(xa_air_opt_r4_m4b_post_loop(m0, xa_air_pwf_ro_fns(m0, HashMap::new()), None)));
        vec![
            xa_air_print_mod(xa_air_mk_mod(nm, md, sp, at)),
            xa_air_print_mod(xa_air_mk_mod(nm, md, mp, at)),
            xa_air_print_mod(xa_air_mk_mod(nm, md, so, at)),
            xa_air_print_mod(xa_air_mk_mod(nm, md, mo, at))
        ]
    }
}

