// [Alien pure view (rust) | 26 fns, 0 structs | 0 effectful]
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

/// True when `k` is in integer list `ks`.
// local
fn xa_air_r22_mem_i(ks: Val, k: i64) -> bool {
    if ks.is_none() {
        None
    } else if (head(ks) == k) {
        true
    } else {
        xa_air_r22_mem_i(tail(ks), k)
    }
}

/// Seed `s61-m` with every `i64` param whose `(range lo hi)` fact lies inside signed 61-bit `[-2^60, 2^60-1]`.
// local
fn xa_air_r22_seed_s61_ps(ps: Val, m: Val) -> Val {
    if ps.is_none() {
        m
    } else {
        let p = head(ps);
        let nm = xa_air_v_param_name(p);
        let ty = xa_air_v_param_type(p).to_string();
        let rg = xa_air_r18rf_range_fact(xa_air_v_param_facts(p));
        xa_air_r22_seed_s61_ps(tail(ps), if ((ty == "i64") &&
                pairp(rg) &&
                (head(rg) >= -1152921504606846976) &&
                (tail(rg) <= 1152921504606846975)) {
            map_put(m, nm, true)
        } else {
            m
        })
    }
}

/// Scan instructions of one block to mark every `i64` value guaranteed in `[-2^60, 2^60-1]` (`l.sar >= 3`, `l.sext`/`l.zext i32`).
// local
fn xa_air_r22_s61_iv(iv: Vec<Val>, i: i64, n: i64, vt: Val, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let ds = xa_air_inst_dsts(ins);
        let ok = if pairp(ds) {
            if tail(ds).is_none() {
                if (xa_air_v_dst_type(head(ds)).to_string() == "i64") {
                    if (xa_list_len(as_) == 2) {
                        al_or(
                            if (op == "l.sar") {
                                if al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) {
                                    if al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_))))) {
                                        ((xa_air_v_op_arg1(nth(1, as_)) >= 3) && (xa_air_v_op_arg1(nth(1, as_)) <= 63))
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                }
                            } else {
                                None
                            },
                            || (
                                ((op == "l.sext") || (op == "l.zext")) &&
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
        xa_air_r22_s61_iv(iv, al_wrap((i + 1)), n, vt, (if al_truthy(&(ok)) { map_put(m, xa_air_v_dst_name(head(ds)), true) } else { m }))
    }
}

/// Scan all blocks to collect initial `s61-m` and all block names targeted by any instruction-level `blk-ref`.
// local
fn xa_air_r22_s61_blks(blks: Vec<Val>, b: i64, nb: i64, vt: Val, m: Val) -> Val {
    if (b >= nb) {
        m
    } else {
        let blk = al_vec_ref(blks, b);
        let iv = xa_air_blk_insts(blk);
        let m1 = xa_air_r22_seed_s61_ps(xa_air_blk_params(blk), m);
        xa_air_r22_s61_blks(blks, al_wrap((b + 1)), nb, vt, xa_air_r22_s61_iv(iv, 0, iv.len(), vt, m1))
    }
}

/// Collect instruction-level `blk-ref` targets across `ops`.
// local
fn xa_air_r22_iref_ops(ops: Val, m: Val) -> Val {
    if ops.is_none() {
        m
    } else if al_eq(xa_air_v_op_tag(head(ops)), sym("blk-ref")) {
        xa_air_r22_iref_ops(tail(ops), map_put(m, xa_air_v_op_arg1(head(ops)).to_string(), true))
    } else {
        xa_air_r22_iref_ops(tail(ops), m)
    }
}

/// Collect instruction-level `blk-ref` targets across one block's instructions.
// local
fn xa_air_r22_iref_iv(iv: Vec<Val>, i: i64, n: i64, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        xa_air_r22_iref_iv(iv, al_wrap((i + 1)), n, xa_air_r22_iref_ops(xa_air_inst_args(al_vec_ref(iv, i)), m))
    }
}

/// Collect instruction-level `blk-ref` targets across all blocks.
// local
fn xa_air_r22_iref_blks(blks: Vec<Val>, b: i64, nb: i64, m: Val) -> Val {
    if (b >= nb) {
        m
    } else {
        let iv = xa_air_blk_insts(al_vec_ref(blks, b));
        xa_air_r22_iref_blks(blks, al_wrap((b + 1)), nb, xa_air_r22_iref_iv(iv, 0, iv.len(), m))
    }
}

/// Check whether every incoming terminator edge to `(bnm, pidx)` passes a value in `s61-m` (or fixnum imm or self `pnm`).
/// Returns `(cons ok-p non-self-p)`.
// local
fn xa_air_r22_in_ops(ops: Val, bnm: String, pidx: i64, pnm: String, s61_m: Val, ok: Val, nself: Val) -> Val {
    if ((!al_truthy(&(ok))) || ops.is_none()) {
        cons(ok, nself)
    } else {
        let a = head(ops);
        if (al_eq(xa_air_v_op_tag(a), sym("blk-ref")) && (xa_air_v_op_arg1(a).to_string() == bnm)) {
            let ea = xa_air_v_op_arg2(a);
            if (xa_list_len(ea) <= pidx) {
                cons(None, None)
            } else {
                let v = nth(pidx, ea);
                let tg = xa_air_v_op_tag(v);
                if (al_eq(tg, sym("var")) && (xa_air_v_op_arg1(v) == pnm)) {
                    xa_air_r22_in_ops(tail(ops), bnm, pidx, pnm, s61_m, ok, nself)
                } else if (al_eq(tg, sym("var")) && s61_m.contains_key(xa_air_v_op_arg1(v))) {
                    xa_air_r22_in_ops(tail(ops), bnm, pidx, pnm, s61_m, ok, true)
                } else if (al_eq(tg, sym("imm-i")) && al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(v))))) {
                    xa_air_r22_in_ops(tail(ops), bnm, pidx, pnm, s61_m, ok, true)
                } else {
                    cons(None, None)
                }
            }
        } else if al_eq(xa_air_v_op_tag(a), sym("sw-arm")) {
            xa_air_r22_in_ops(cons(nth(2, a), tail(ops)), bnm, pidx, pnm, s61_m, ok, nself)
        } else {
            xa_air_r22_in_ops(tail(ops), bnm, pidx, pnm, s61_m, ok, nself)
        }
    }
}

/// Walk all blocks' terminators checking incoming args for param `(bnm, pidx, pnm)`.
// local
fn xa_air_r22_param_s61_p(blks: Vec<Val>, b: i64, nb: i64, bnm: String, pidx: i64, pnm: String, s61_m: Val, nself: Val) -> bool {
    if (b >= nb) {
        nself
    } else {
        let tm = xa_air_blk_term(al_vec_ref(blks, b));
        let r = if tm.is_none() {
            cons(true, nself)
        } else {
            xa_air_r22_in_ops(xa_air_term_args(tm), bnm, pidx, pnm, s61_m, true, nself)
        };
        if (!al_truthy(&(head(r)))) {
            None
        } else {
            xa_air_r22_param_s61_p(blks, al_wrap((b + 1)), nb, bnm, pidx, pnm, s61_m, tail(r))
        }
    }
}

/// Promote block params of `blk` whose every incoming edge is already in `s61-m`.
// local
fn xa_air_r22_s61_blk_ps(ps: Val, pidx: i64, bnm: String, blks: Vec<Val>, nb: i64, s61_m: Val) -> Val {
    if ps.is_none() {
        s61_m
    } else {
        let p = head(ps);
        let nm = xa_air_v_param_name(p);
        let ty = xa_air_v_param_type(p).to_string();
        xa_air_r22_s61_blk_ps(tail(ps), al_wrap((pidx + 1)), bnm, blks, nb, if ((ty == "i64") &&
                (!s61_m.contains_key(nm)) &&
                al_truthy(&(xa_air_r22_param_s61_p(blks, 0, nb, bnm, pidx, nm, s61_m, None)))) {
            map_put(s61_m, nm, true)
        } else {
            s61_m
        })
    }
}

/// Promote `s61-m` across all non-handler blocks without instruction-level `blk-ref`s.
// local
fn xa_air_r22_s61_params(blks: Vec<Val>, b: i64, nb: i64, iref_m: Val, s61_m: Val) -> Val {
    if (b >= nb) {
        s61_m
    } else {
        let blk = al_vec_ref(blks, b);
        let bnm = xa_air_blk_name(blk).to_string();
        let s1 = if ((b == 0) ||
                al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))) ||
                iref_m.contains_key(bnm)) {
            s61_m
        } else {
            xa_air_r22_s61_blk_ps(xa_air_blk_params(blk), 0, bnm, blks, nb, s61_m)
        };
        xa_air_r22_s61_params(blks, al_wrap((b + 1)), nb, iref_m, s1)
    }
}

/// True when `T` is a scalar memory type supported by alias-free `l.store -> l.load` forwarding / self-store DSE.
// local
fn xa_air_r22_mty_p(ty: String) -> bool {
    (
        (ty == "i8") ||
        ((ty == "i16") || ((ty == "i32") || ((ty == "i64") || ((ty == "f64") || (ty == "val")))))
    )
}

/// Derive sole-predecessor edge state `(list eq-m ne-m nn-m ld-m st-m)` for block `b` from `out-m`.
/// Inherits `eq-m`/`ne-m`/`nn-m` from `idom[b]`; inherits `ld-m`/`st-m` ONLY along a sole non-handler pred edge.
// local
fn xa_air_r22_edge_st(b: i64, blks: Vec<Val>, bi: Val, preds_m: Val, def_m: Val, vt: Val, iref_m: Val, out_m: Val, idom: Val) -> Val {
    let idb = idom.get(b);
    let id_st = (if ((b > 0) && (!idb.is_none()) && out_m.contains_key(idb)) { out_m.get(idb) } else { None });
    let eq0 = (if id_st.is_none() { HashMap::new() } else { nth(0, id_st) });
    let ne0 = (if id_st.is_none() { HashMap::new() } else { nth(1, id_st) });
    let nn0 = (if id_st.is_none() { HashMap::new() } else { nth(2, id_st) });
    let ps = preds_m.get(b);
    let bblk = (if (b > 0) { al_vec_ref(blks, b) } else { None });
    let bnm = (if bblk.is_none() { "" } else { xa_air_blk_name(bblk).to_string() });
    let sole_p = (
        (b > 0) &&
        (
            pairp(ps) &&
            (
                tail(ps).is_none() &&
                (
                    (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(bblk), "handler"))))) &&
                    (!iref_m.contains_key(bnm))
                )
            )
        )
    );
    let p_st = if (al_truthy(&(sole_p)) && out_m.contains_key(head(ps))) {
        out_m.get(head(ps))
    } else {
        None
    };
    let ld0 = (if p_st.is_none() { HashMap::new() } else { nth(3, p_st) });
    let st0 = (if p_st.is_none() { HashMap::new() } else { nth(4, p_st) });
    if (!al_truthy(&(sole_p))) {
        vec![eq0, ne0, nn0, ld0, st0]
    } else {
        let p = head(ps);
        let pblk = al_vec_ref(blks, p);
        let tm = xa_air_blk_term(pblk);
        let tas = (if tm.is_none() { None } else { xa_air_term_args(tm) });
        if (!((!tm.is_none()) &&
            (xa_air_term_op(tm).to_string() == "br") &&
            (xa_list_len(tas) == 3) &&
            al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) &&
            al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")))) {
            vec![eq0, ne0, nn0, ld0, st0]
        } else {
            let tb = bi.get((xa_air_v_op_arg1(nth(1, tas))).to_string());
            let fb = bi.get((xa_air_v_op_arg1(nth(2, tas))).to_string());
            if (tb.is_none() || fb.is_none() || (tb == fb) || ((!(b == tb)) && (!(b == fb)))) {
                vec![eq0, ne0, nn0, ld0, st0]
            } else {
                let is_t = (b == tb);
                let ci = def_m.get(xa_air_v_op_arg1(nth(0, tas)));
                let cop = (if ci.is_none() { "" } else { xa_air_inst_op(ci).to_string() });
                let cas = (if ci.is_none() { None } else { xa_air_inst_args(ci) });
                if (!((xa_list_len(cas) == 2) &&
                    al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var")) &&
                    ((xa_air_v_op_type(nth(0, cas), vt)).to_string() == "i64") &&
                    al_eq(xa_air_v_op_tag(nth(1, cas)), sym("imm-i")) &&
                    al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, cas))))))) {
                    vec![eq0, ne0, nn0, ld0, st0]
                } else {
                    let x = xa_air_v_op_arg1(nth(0, cas));
                    let k = xa_air_v_op_arg1(nth(1, cas));
                    let eq1 = if (((cop == "l.eq") && al_truthy(&(is_t))) || ((cop == "l.ne") && (!al_truthy(&(is_t))))) {
                        map_put(eq0, x, k)
                    } else {
                        eq0
                    };
                    let ne_old = ne0.get(x);
                    let ne1 = if ((((cop == "l.eq") && (!al_truthy(&(is_t)))) || ((cop == "l.ne") && al_truthy(&(is_t)))) &&
                            (!(al_truthy(&(xa_air_r22_mem_i(ne_old, k))))) &&
                            (xa_list_len(ne_old) < 8)) {
                        map_put(ne0, x, cons(k, ne_old))
                    } else {
                        ne0
                    };
                    let nn1 = if (((cop == "l.lt") && (!al_truthy(&(is_t))) && (k >= 0)) ||
                            ((cop == "l.ge") && al_truthy(&(is_t)) && (k >= 0)) ||
                            ((cop == "l.le") && (!al_truthy(&(is_t))) && (k >= -1)) ||
                            ((cop == "l.gt") && al_truthy(&(is_t)) && (k >= -1)) ||
                            ((cop == "l.ult") && al_truthy(&(is_t)) && (k > 0)) ||
                            ((cop == "l.ule") && al_truthy(&(is_t)) && (k >= 0))) {
                        map_put(nn0, x, true)
                    } else {
                        nn0
                    };
                    vec![eq1, ne1, nn1, ld0, st0]
                }
            }
        }
    }
}

/// Rewrite one block's instructions for R22-A (eq/ne folding, sub-zero fold, 61-bit sar-shl unbox, self-store DSE & fwd).
// local
fn xa_air_r22_fold_iv(iv: Vec<Val>, i: i64, n: i64, vt: Val, def_m: Val, href_m: Val, s61_m: Val, eq_m: Val, ne_m: Val, nn_m: Val, ld_m: Val, st_m: Val, sub_m: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        vec![
            (if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { iv }),
            def_m,
            ld_m,
            st_m,
            sub_m,
            chg
        ]
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let ds = xa_air_inst_dsts(ins);
        let plain = (xa_air_inst_attrs(ins).is_none() && xa_air_inst_facts(ins).is_none());
        let one_d = (if al_truthy(&(plain)) { (pairp(ds) && tail(ds).is_none()) } else { None });
        let dnm = (if al_truthy(&(one_d)) { xa_air_v_dst_name(head(ds)) } else { "" });
        let dty = (if al_truthy(&(one_d)) { xa_air_v_dst_type(head(ds)).to_string() } else { "" });
        if (al_truthy(&(plain)) &&
            (op == "l.store") &&
            (xa_list_len(as_) == 4) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
            al_truthy(&(xa_air_r22_mty_p((xa_air_v_op_arg1(nth(0, as_))).to_string()))) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(2, as_))))) &&
            (xa_air_v_op_arg1(nth(2, as_)) >= 0)) {
            let ty = (xa_air_v_op_arg1(nth(0, as_))).to_string();
            let b = xa_air_v_op_arg1(nth(1, as_));
            let off = xa_air_v_op_arg1(nth(2, as_));
            let vop = xa_air_opt_subst_resolve(nth(3, as_), sub_m, 0);
            let key = concat(ty, "|", b, "|", off.to_string());
            let vnm = (if al_eq(xa_air_v_op_tag(vop), sym("var")) { xa_air_v_op_arg1(vop) } else { "" });
            let v_ok = ((!(vnm == "")) && ((xa_air_v_op_type(vop, vt)).to_string() == ty));
            if (al_truthy(&(v_ok)) && (ld_m.get(vnm) == key)) {
                xa_air_r22_fold_iv(iv, al_wrap((i + 1)), n, vt, def_m, href_m, s61_m, eq_m, ne_m, nn_m, ld_m, st_m, sub_m, acc, true)
            } else {
                let st1 = (if al_truthy(&(v_ok)) { map_put(HashMap::new(), key, cons(vop, ty)) } else { HashMap::new() });
                xa_air_r22_fold_iv(iv, al_wrap((i + 1)), n, vt, def_m, href_m, s61_m, eq_m, ne_m, nn_m, HashMap::new(), st1, sub_m, cons(ins, acc), chg)
            }
        } else if (al_truthy(&(one_d)) &&
            (op == "l.load") &&
            (xa_list_len(as_) == 3) &&
            al_truthy(&(xa_air_r22_mty_p(dty))) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
            ((xa_air_v_op_arg1(nth(0, as_))).to_string() == dty) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(2, as_))))) &&
            (xa_air_v_op_arg1(nth(2, as_)) >= 0)) {
            let key = concat(dty, "|", xa_air_v_op_arg1(nth(1, as_)), "|", (xa_air_v_op_arg1(nth(2, as_))).to_string());
            let hit = st_m.get(key);
            if (pairp(hit) && (tail(hit) == dty) && (!href_m.contains_key(dnm))) {
                xa_air_r22_fold_iv(iv, al_wrap((i + 1)), n, vt, def_m, href_m, s61_m, eq_m, ne_m, nn_m, ld_m, st_m, map_put(sub_m, dnm, head(hit)), acc, true)
            } else {
                xa_air_r22_fold_iv(iv, al_wrap((i + 1)), n, vt, def_m, href_m, s61_m, eq_m, ne_m, nn_m, map_put(ld_m, dnm, key), map_put(st_m, key, cons(vec![sym("var"), dnm], dty)), sub_m, cons(ins, acc), chg)
            }
        } else if (al_truthy(&(one_d)) &&
            ((op == "l.eq") || (op == "l.ne")) &&
            (dty == "b1") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            ((xa_air_v_op_type(nth(0, as_), vt)).to_string() == "i64") &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))))) {
            let x0 = xa_air_v_op_arg1(nth(0, as_));
            let k0 = xa_air_v_op_arg1(nth(1, as_));
            let xi = (if (k0 == 0) { def_m.get(x0) } else { None });
            let xop = (if xi.is_none() { "" } else { xa_air_inst_op(xi).to_string() });
            let xas = (if xi.is_none() { None } else { xa_air_inst_args(xi) });
            let sub_ok = if (xop == "l.sub") {
                if xa_air_inst_attrs(xi).is_none() {
                    if xa_air_inst_facts(xi).is_none() {
                        if (xa_list_len(xas) == 2) {
                            if al_eq(xa_air_v_op_tag(nth(0, xas)), sym("var")) {
                                if ((xa_air_v_op_type(nth(0, xas), vt)).to_string() == "i64") {
                                    if al_eq(xa_air_v_op_tag(nth(1, xas)), sym("imm-i")) {
                                        xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, xas)))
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
            let x = (if al_truthy(&(sub_ok)) { xa_air_v_op_arg1(nth(0, xas)) } else { x0 });
            let k = (if al_truthy(&(sub_ok)) { xa_air_v_op_arg1(nth(1, xas)) } else { k0 });
            let is_eq = (op == "l.eq");
            let fold_v = (if ((eq_m.contains_key(x) && (eq_m.get(x) == k)) ||
                (al_truthy(&(sub_ok)) && eq_m.contains_key(x0) && (eq_m.get(x0) == 0))) { (if al_truthy(&(is_eq)) { sym("b1-t") } else { sym("b1-f") }) } else { (if (eq_m.contains_key(x) ||
                al_truthy(&(xa_air_r22_mem_i(ne_m.get(x), k))) ||
                (al_truthy(&(sub_ok)) &&
                    (eq_m.contains_key(x0) || al_truthy(&(xa_air_r22_mem_i(ne_m.get(x0), 0)))))) { (if al_truthy(&(is_eq)) { sym("b1-f") } else { sym("b1-t") }) } else { None }) });
            if (!fold_v.is_none()) {
                let ni = xa_air_mk_inst(
                    ds,
                    "l.eq",
                    if al_eq(fold_v, sym("b1-t")) {
                        vec![vec![sym("imm-i"), 0], vec![sym("imm-i"), 0]]
                    } else {
                        vec![vec![sym("imm-i"), 0], vec![sym("imm-i"), 1]]
                    },
                    None,
                    xa_air_inst_src(ins),
                    None
                );
                xa_air_r22_fold_iv(iv, al_wrap((i + 1)), n, vt, map_put(def_m, dnm, ni), href_m, s61_m, eq_m, ne_m, nn_m, ld_m, st_m, sub_m, cons(ni, acc), true)
            } else if al_truthy(&(sub_ok)) {
                let ni = xa_air_mk_inst(ds, op, vec![nth(0, xas), nth(1, xas)], None, xa_air_inst_src(ins), None);
                xa_air_r22_fold_iv(iv, al_wrap((i + 1)), n, vt, map_put(def_m, dnm, ni), href_m, s61_m, eq_m, ne_m, nn_m, ld_m, st_m, sub_m, cons(ni, acc), true)
            } else {
                xa_air_r22_fold_iv(iv, al_wrap((i + 1)), n, vt, def_m, href_m, s61_m, eq_m, ne_m, nn_m, ld_m, st_m, sub_m, cons(ins, acc), chg)
            }
        } else if (al_truthy(&(one_d)) &&
            (op == "l.sar") &&
            (dty == "i64") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == 3)) {
            let xi = def_m.get(xa_air_v_op_arg1(nth(0, as_)));
            let xop = (if xi.is_none() { "" } else { xa_air_inst_op(xi).to_string() });
            let xas = (if xi.is_none() { None } else { xa_air_inst_args(xi) });
            let ni = if (((xop == "l.sub") || (xop == "l.add")) &&
                    (xa_list_len(xas) == 2) &&
                    al_eq(xa_air_v_op_tag(nth(0, xas)), sym("var")) &&
                    al_eq(xa_air_v_op_tag(nth(1, xas)), sym("imm-i")) &&
                    al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, xas)))))) {
                {
                    let k2 = xa_air_v_op_arg1(nth(1, xas));
                    let shi = def_m.get(xa_air_v_op_arg1(nth(0, xas)));
                    if (((k2 & 7) == 0) &&
                        (k2 >= -8192) &&
                        (k2 <= 8192) &&
                        (!shi.is_none()) &&
                        (xa_air_inst_op(shi).to_string() == "l.shl") &&
                        (xa_list_len(xa_air_inst_args(shi)) == 2) &&
                        al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(shi))), sym("var")) &&
                        al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(shi))), sym("imm-i")) &&
                        (xa_air_v_op_arg1(nth(1, xa_air_inst_args(shi))) == 3)) {
                        let wnm = xa_air_v_op_arg1(nth(0, xa_air_inst_args(shi)));
                        let dk = (k2 >> 3);
                        let delta = (if (xop == "l.sub") { al_wrap((0 - dk)) } else { dk });
                        if (s61_m.contains_key(wnm) &&
                            ((delta == 0) || ((delta < 0) && (delta >= -1024) && nn_m.contains_key(wnm)))) {
                            xa_air_mk_inst(
                                ds,
                                xop,
                                vec![vec![sym("var"), wnm], vec![sym("imm-i"), dk]],
                                None,
                                xa_air_inst_src(ins),
                                None
                            )
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                }
            } else {
                None
            };
            if (!ni.is_none()) {
                xa_air_r22_fold_iv(iv, al_wrap((i + 1)), n, vt, map_put(def_m, dnm, ni), href_m, s61_m, eq_m, ne_m, nn_m, ld_m, st_m, sub_m, cons(ni, acc), true)
            } else {
                xa_air_r22_fold_iv(iv, al_wrap((i + 1)), n, vt, def_m, href_m, s61_m, eq_m, ne_m, nn_m, ld_m, st_m, sub_m, cons(ins, acc), chg)
            }
        } else if (al_truthy(&(xa_air_r17sp_pure_op_p(op))) || (op == "l.load") || (op == "l.loadx")) {
            xa_air_r22_fold_iv(iv, al_wrap((i + 1)), n, vt, def_m, href_m, s61_m, eq_m, ne_m, nn_m, ld_m, st_m, sub_m, cons(ins, acc), chg)
        } else {
            xa_air_r22_fold_iv(iv, al_wrap((i + 1)), n, vt, def_m, href_m, s61_m, eq_m, ne_m, nn_m, HashMap::new(), HashMap::new(), sub_m, cons(ins, acc), chg)
        }
    }
}

/// RPO walk for R22-A across all blocks of a function.
// local
fn xa_air_r22_rpo(rpo: Val, blks: Vec<Val>, bi: Val, preds_m: Val, idom: Val, vt: Val, def_m: Val, href_m: Val, iref_m: Val, s61_m: Val, nb: i64, out_m: Val, sub_m: Val, edits: Val, chg: Val) -> Val {
    if rpo.is_none() {
        vec![xa_air_r2_apply_edits(blks, 0, nb, edits, None), sub_m, chg]
    } else {
        let b = head(rpo);
        let blk = al_vec_ref(blks, b);
        let iv = xa_air_blk_insts(blk);
        let es = xa_air_r22_edge_st(b, blks, bi, preds_m, def_m, vt, iref_m, out_m, idom);
        let r = xa_air_r22_fold_iv(iv, 0, iv.len(), vt, def_m, href_m, s61_m, nth(0, es), nth(1, es), nth(2, es), nth(3, es), nth(4, es), sub_m, None, None);
        let bchg = nth(5, r);
        let edits1 = if al_truthy(&(bchg)) {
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
        let ost = vec![nth(0, es), nth(1, es), nth(2, es), nth(2, r), nth(3, r)];
        xa_air_r22_rpo(tail(rpo), blks, bi, preds_m, idom, vt, nth(1, r), href_m, iref_m, s61_m, nb, map_put(out_m, b, ost), nth(4, r), edits1, (if al_truthy(&(chg)) { chg } else { bchg }))
    }
}

/// Extract `(len-is N)` when facts list `fs` carries both `(kind i32-vec)` and `(len-is N)` (`N > 0`), else -1.
// local
fn xa_air_r22_facts_i32len(fs: Val, has_k: Val, n: i64) -> i64 {
    if fs.is_none() {
        if (al_truthy(&(has_k)) && (n > 0)) {
            n
        } else {
            -1
        }
    } else if (pairp(head(fs)) &&
        (head(head(fs)).to_string() == "kind") &&
        pairp(tail(head(fs))) &&
        (head(tail(head(fs))).to_string() == "i32-vec")) {
        xa_air_r22_facts_i32len(tail(fs), true, n)
    } else if (pairp(head(fs)) &&
        (head(head(fs)).to_string() == "len-is") &&
        pairp(tail(head(fs))) &&
        al_truthy(&(xa_air_s3_fixnum_p(head(tail(head(fs)))))) &&
        (head(tail(head(fs))) > 0)) {
        xa_air_r22_facts_i32len(tail(fs), has_k, head(tail(head(fs))))
    } else {
        xa_air_r22_facts_i32len(tail(fs), has_k, n)
    }
}

/// Find `(kind i32-vec) (len-is N)` in parameter list `ps` for `base`, else -1.
// local
fn xa_air_r22_param_i32len(ps: Val, base: String) -> i64 {
    if ps.is_none() {
        -1
    } else if (xa_air_v_param_name(head(ps)) == base) {
        xa_air_r22_facts_i32len(xa_air_v_param_facts(head(ps)), None, -1)
    } else {
        xa_air_r22_param_i32len(tail(ps), base)
    }
}

/// Proven `i32-vec` length of `base` dominating block `b1`, or -1.
// local
fn xa_air_r22_i32v_len(fn_: Val, blks: Vec<Val>, base: String, b1: i64, vt: Val, def_m: Val, idom: Val, nb: i64) -> i64 {
    let pl = xa_air_r22_param_i32len(xa_air_fn_params(fn_), base);
    if (pl > 0) {
        pl
    } else {
        let ve = vt.get(base);
        let db = (if ve.is_none() { -1 } else { nth(3, ve) });
        if ((!numberp(db)) ||
            (db < 0) ||
            (!((db == b1) || al_truthy(&(xa_air_r1_dom_p(db, b1, idom, nb)))))) {
            -1
        } else {
            let bpl = xa_air_r22_param_i32len(xa_air_blk_params(al_vec_ref(blks, db)), base);
            if (bpl > 0) {
                bpl
            } else {
                let ins = def_m.get(base);
                if ins.is_none() {
                    -1
                } else {
                    xa_air_r22_facts_i32len(xa_air_inst_facts(ins), None, -1)
                }
            }
        }
    }
}

/// True when instruction `ins` in `B2` is safe to speculate into `B1` (pure non-trapping ALU/cast or proven-in-bounds `i32-vec` load).
// local
fn xa_air_r22_za_inst_ok_p(ins: Val, fn_: Val, blks: Vec<Val>, b1: i64, vt: Val, def_m: Val, idom: Val, nb: i64, rm: Val) -> bool {
    let op = xa_air_inst_op(ins).to_string();
    let as_ = xa_air_inst_args(ins);
    if ((!xa_air_inst_attrs(ins).is_none()) || (!xa_air_inst_facts(ins).is_none())) {
        None
    } else if ((op == "l.sext") ||
        (op == "l.zext") ||
        (op == "l.trunc") ||
        (op == "l.add") ||
        (op == "l.sub") ||
        (op == "l.and") ||
        (op == "l.or") ||
        (op == "l.xor") ||
        (op == "l.shl") ||
        (op == "l.sar") ||
        (op == "l.shr") ||
        (op == "l.eq") ||
        (op == "l.ne")) {
        true
    } else if ((op == "l.load") &&
        (xa_list_len(as_) == 3) &&
        al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
        ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "i32") &&
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
        al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) &&
        al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(2, as_)))))) {
        let disp = xa_air_v_op_arg1(nth(2, as_));
        let blen = xa_air_r22_i32v_len(fn_, blks, xa_air_v_op_arg1(nth(1, as_)), b1, vt, def_m, idom, nb);
        (
            (blen > 0) &&
            (
                (blen <= 268435455) &&
                ((disp >= 11) && (((al_wrap((disp - 11)) & 3) == 0) && ((al_wrap((disp - 11)) >> 2) < blen)))
            )
        )
    } else if ((op == "l.loadx") &&
        (xa_list_len(as_) == 5) &&
        al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
        ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "i32") &&
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
        al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var")) &&
        al_eq(xa_air_v_op_tag(nth(3, as_)), sym("imm-i")) &&
        (xa_air_v_op_arg1(nth(3, as_)) == 4) &&
        al_eq(xa_air_v_op_tag(nth(4, as_)), sym("imm-i")) &&
        al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(4, as_)))))) {
        let disp = xa_air_v_op_arg1(nth(4, as_));
        let blen = xa_air_r22_i32v_len(fn_, blks, xa_air_v_op_arg1(nth(1, as_)), b1, vt, def_m, idom, nb);
        let irg = rm.get(xa_air_v_op_arg1(nth(2, as_)));
        (
            (blen > 0) &&
            (
                (blen <= 268435455) &&
                (
                    (disp >= 11) &&
                    (
                        ((al_wrap((disp - 11)) & 3) == 0) &&
                        (
                            pairp(irg) &&
                            (
                                (head(irg) >= 0) &&
                                ((tail(irg) <= 268435455) && (al_wrap(((al_wrap((disp - 11)) >> 2) + tail(irg))) < blen))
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

/// Check all instructions `i..lim-1` in `iv` are safe to speculate into `b1`.
// local
fn xa_air_r22_za_iv_ok_p(iv: Vec<Val>, i: i64, lim: i64, fn_: Val, blks: Vec<Val>, b1: i64, vt: Val, def_m: Val, idom: Val, nb: i64, rm: Val) -> bool {
    if (i >= lim) {
        true
    } else if (!(al_truthy(&(xa_air_r22_za_inst_ok_p(al_vec_ref(iv, i), fn_, blks, b1, vt, def_m, idom, nb, rm))))) {
        None
    } else {
        xa_air_r22_za_iv_ok_p(iv, al_wrap((i + 1)), lim, fn_, blks, b1, vt, def_m, idom, nb, rm)
    }
}

/// Extract `v` when `ins` is plain `(= (cnm b1) (l.eq v (i 0)))` with `v` an `i64` var, else `""`.
// local
fn xa_air_r22_za_eq0_var(ins: Val, cnm: String, vt: Val) -> String {
    let ds = xa_air_inst_dsts(ins);
    let as_ = xa_air_inst_args(ins);
    if (xa_air_inst_attrs(ins).is_none() &&
        xa_air_inst_facts(ins).is_none() &&
        (xa_air_inst_op(ins).to_string() == "l.eq") &&
        pairp(ds) &&
        tail(ds).is_none() &&
        (xa_air_v_dst_name(head(ds)) == cnm) &&
        (xa_air_v_dst_type(head(ds)).to_string() == "b1") &&
        (xa_list_len(as_) == 2) &&
        al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
        ((xa_air_v_op_type(nth(0, as_), vt)).to_string() == "i64") &&
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
        (xa_air_v_op_arg1(nth(1, as_)) == 0)) {
        xa_air_v_op_arg1(nth(0, as_))
    } else {
        ""
    }
}

/// Collect elements `i..lim-1` of `iv` onto `acc`, replacing `(l.sext (type i64) x_i32)` with `(l.zext (type i64) x_i32)`
/// in-place when its dest equals `ztarget` (and `ztarget` has single use, so x86-64 fuses directly into `op 42`/`135`!).
// local
fn xa_air_r22_za_take_z(iv: Vec<Val>, i: i64, lim: i64, ztarget: String, vt: Val, acc: Val) -> Val {
    if (i >= lim) {
        acc
    } else {
        let ins = al_vec_ref(iv, i);
        let ds = xa_air_inst_dsts(ins);
        let as_ = xa_air_inst_args(ins);
        let ni = if ((!(ztarget == "")) &&
                xa_air_inst_attrs(ins).is_none() &&
                xa_air_inst_facts(ins).is_none() &&
                (xa_air_inst_op(ins).to_string() == "l.sext") &&
                pairp(ds) &&
                tail(ds).is_none() &&
                (xa_air_v_dst_name(head(ds)) == ztarget) &&
                (xa_list_len(as_) == 2) &&
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
                ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "i64") &&
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
                ((xa_air_v_op_type(nth(1, as_), vt)).to_string() == "i32")) {
            xa_air_mk_inst(ds, "l.zext", as_, None, xa_air_inst_src(ins), None)
        } else {
            ins
        };
        xa_air_r22_za_take_z(iv, al_wrap((i + 1)), lim, ztarget, vt, cons(ni, acc))
    }
}

/// True when `b1` is itself a non-entry continuation of a short-circuit chain targeting `f-op`
/// (sole pred `p0` ends in `(br _ (blk b1) f-op)`), preserving the primary fast filter on `p0`.
// local
fn xa_air_r22_za_chained_p(b1: i64, blks: Vec<Val>, preds_m: Val, f_op: Val) -> bool {
    let ps1 = preds_m.get(b1);
    if (!(pairp(ps1) && tail(ps1).is_none())) {
        None
    } else {
        let p0 = head(ps1);
        let tm0 = xa_air_blk_term(al_vec_ref(blks, p0));
        let tas0 = (if tm0.is_none() { None } else { xa_air_term_args(tm0) });
        (
            (!tm0.is_none()) &&
            (
                (xa_air_term_op(tm0).to_string() == "br") &&
                ((xa_list_len(tas0) == 3) && (nth(2, tas0) == f_op))
            )
        )
    }
}

/// RPO pass collapsing `(v1 == 0) && (v2 == 0)` -> `((v1 | v2) == 0)` across sole-pred pure/in-bounds `B1 -> B2`
/// when `B1` is already a chained arm (`A && B && C` -> `A && ((B | C) == 0)`), rewriting single-use `l.sext(i32)`
/// in-place to zero-extending `l.zext(i32)` so x86-64 emits 1-cycle zero-STLF `op 42`/`op 135`.
// local
fn xa_air_r22_za_rpo(rpo: Val, fn_: Val, blks: Vec<Val>, bi: Val, preds_m: Val, idom: Val, vt: Val, def_m: Val, uc_m: Val, iref_m: Val, nb: i64, rm_entry: Val, out_rm_m: Val, edits: Val, merged: Val, fid: i64, chg: Val) -> Val {
    if rpo.is_none() {
        cons((if al_truthy(&(chg)) { xa_air_r2_apply_edits(blks, 0, nb, edits, None) } else { blks }), chg)
    } else {
        let b1 = head(rpo);
        let blk1 = al_vec_ref(blks, b1);
        let iv1 = xa_air_blk_insts(blk1);
        let n1 = iv1.len();
        let rm_in = if (b1 == 0) {
            rm_entry
        } else {
            xa_air_r20_rf_edge_rm(b1, blks, bi, preds_m, def_m, vt, out_rm_m, idom)
        };
        let rm0 = xa_air_r18rf_seed_params(xa_air_blk_params(blk1), rm_in);
        let tm1 = xa_air_blk_term(blk1);
        let tas1 = (if tm1.is_none() { None } else { xa_air_term_args(tm1) });
        let ok1 = if (!merged.contains_key(b1)) {
            if (n1 >= 1) {
                if (!tm1.is_none()) {
                    if (xa_air_term_op(tm1).to_string() == "br") {
                        if (xa_list_len(tas1) == 3) {
                            if al_eq(xa_air_v_op_tag(nth(0, tas1)), sym("var")) {
                                if al_eq(xa_air_v_op_tag(nth(1, tas1)), sym("blk-ref")) {
                                    if (xa_air_v_op_arg2(nth(1, tas1))).is_none() {
                                        if al_eq(xa_air_v_op_tag(nth(2, tas1)), sym("blk-ref")) {
                                            xa_air_r22_za_chained_p(b1, blks, preds_m, nth(2, tas1))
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
        let c1nm = (if al_truthy(&(ok1)) { xa_air_v_op_arg1(nth(0, tas1)) } else { "" });
        let v1nm = if (al_truthy(&(ok1)) && (uc_m.get(c1nm) == 1)) {
            xa_air_r22_za_eq0_var(al_vec_ref(iv1, al_wrap((n1 - 1))), c1nm, vt)
        } else {
            ""
        };
        let b2 = (if (!(v1nm == "")) { bi.get((xa_air_v_op_arg1(nth(1, tas1))).to_string()) } else { None });
        let ps2 = (if b2.is_none() { None } else { preds_m.get(b2) });
        let blk2 = if ((!b2.is_none()) &&
                (!(b2 == b1)) &&
                (!merged.contains_key(b2)) &&
                pairp(ps2) &&
                tail(ps2).is_none() &&
                (head(ps2) == b1)) {
            al_vec_ref(blks, b2)
        } else {
            None
        };
        let b2nm = (if blk2.is_none() { "" } else { xa_air_blk_name(blk2).to_string() });
        let iv2 = (if blk2.is_none() { None } else { xa_air_blk_insts(blk2) });
        let n2 = (if iv2.is_none() { 0 } else { iv2.len() });
        let tm2 = (if blk2.is_none() { None } else { xa_air_blk_term(blk2) });
        let tas2 = (if tm2.is_none() { None } else { xa_air_term_args(tm2) });
        let ok2 = (
            (!blk2.is_none()) &&
            (
                xa_air_blk_params(blk2).is_none() &&
                (
                    (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk2), "handler"))))) &&
                    (
                        (!iref_m.contains_key(b2nm)) &&
                        (
                            (n2 >= 1) &&
                            (
                                (n2 <= 4) &&
                                (
                                    (!tm2.is_none()) &&
                                    (
                                        (xa_air_term_op(tm2).to_string() == "br") &&
                                        (
                                            (xa_list_len(tas2) == 3) &&
                                            (
                                                al_eq(xa_air_v_op_tag(nth(0, tas2)), sym("var")) &&
                                                (
                                                    al_eq(xa_air_v_op_tag(nth(1, tas2)), sym("blk-ref")) &&
                                                    ((nth(2, tas2) == nth(2, tas1)) && (!((xa_air_v_op_arg1(nth(1, tas2))).to_string() == b2nm)))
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
        );
        let c2nm = (if al_truthy(&(ok2)) { xa_air_v_op_arg1(nth(0, tas2)) } else { "" });
        let v2nm = if (al_truthy(&(ok2)) && (uc_m.get(c2nm) == 1)) {
            xa_air_r22_za_eq0_var(al_vec_ref(iv2, al_wrap((n2 - 1))), c2nm, vt)
        } else {
            ""
        };
        let fire = if (!(v2nm == "")) {
            xa_air_r22_za_iv_ok_p(iv2, 0, al_wrap((n2 - 1)), fn_, blks, b1, vt, def_m, idom, nb, rm0)
        } else {
            None
        };
        if (!al_truthy(&(fire))) {
            xa_air_r22_za_rpo(tail(rpo), fn_, blks, bi, preds_m, idom, vt, def_m, uc_m, iref_m, nb, rm_entry, map_put(out_rm_m, b1, rm0), edits, merged, fid, chg)
        } else {
            let src2 = xa_air_inst_src(al_vec_ref(iv2, al_wrap((n2 - 1))));
            let z1 = (if (uc_m.get(v1nm) == 1) { v1nm } else { "" });
            let z2 = (if (uc_m.get(v2nm) == 1) { v2nm } else { "" });
            let p1 = xa_air_r22_za_take_z(iv1, 0, al_wrap((n1 - 1)), z1, vt, None);
            let p2 = xa_air_r22_za_take_z(iv2, 0, al_wrap((n2 - 1)), z2, vt, p1);
            let fr = xa_air_opt_fresh_var("_r22zo_", fid, vt);
            let ornm = head(fr);
            let fid1 = tail(fr);
            let i_or = xa_air_mk_inst(
                vec![vec![ornm, "i64"]],
                "l.or",
                vec![vec![sym("var"), v1nm], vec![sym("var"), v2nm]],
                None,
                src2,
                None
            );
            let i_eq = xa_air_mk_inst(
                vec![vec![c2nm, "b1"]],
                "l.eq",
                vec![vec![sym("var"), ornm], vec![sym("imm-i"), 0]],
                None,
                src2,
                None
            );
            let niv1 = xa_air_list_to_vec(reverse(cons(i_eq, cons(i_or, p2))));
            let nb1 = xa_air_mk_blk(b1, xa_air_blk_name(blk1), xa_air_blk_params(blk1), niv1, tm2, xa_air_blk_attrs(blk1));
            xa_air_r22_za_rpo(tail(rpo), fn_, blks, bi, preds_m, idom, vt, def_m, uc_m, iref_m, nb, rm_entry, map_put(out_rm_m, b1, rm0), map_put(edits, b1, nb1), map_put(map_put(merged, b1, true), b2, true), fid1, true)
        }
    }
}

/// General-purpose AIR-L branchless zero-and pass: collapses `(v1 == 0) && (v2 == 0)` -> `((v1 | v2) == 0)` when
/// `B2` contains only pure ALU/cast or proven-in-bounds `i32-vec` loads (up to `rem` rounds).
// local
fn xa_air_r22_za_rounds(fn_: Val, rem: i64) -> Val {
    if ((rem <= 0) || (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_))))) {
        fn_
    } else {
        let blks = xa_air_fn_blocks(fn_);
        let nb = blks.len();
        let vt = xa_air_fn_valtbl(fn_);
        let bi = xa_air_fn_blkidx(fn_);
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
            let uc_m = xa_air_opt_count_uses_blks(blks, 0, nb, HashMap::new());
            let iref_m = xa_air_r22_iref_blks(blks, 0, nb, HashMap::new());
            let rm0 = xa_air_r18rf_seed_params(xa_air_fn_params(fn_), HashMap::new());
            let r = xa_air_r22_za_rpo(rpo, fn_, blks, bi, preds_m, idom, vt, def_m, uc_m, iref_m, nb, rm0, HashMap::new(), HashMap::new(), HashMap::new(), 0, None);
            if (!al_truthy(&(tail(r)))) {
                fn_
            } else {
                xa_air_r22_za_rounds(xa_air_opt_l_cfg_dce(xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn_, head(r)))), al_wrap((rem - 1)))
            }
        }
    }
}

/// General-purpose AIR-L R22 pass: dominated `l.eq`/`l.ne` folding, `(l.sub x C) == 0 -> x == C`,
/// 61-bit all-`sar-3` loop-param unbox, alias-free self-store DSE / forwarding, and branchless zero-and collapse.
pub fn xa_air_opt_r22_fn(fn_: Val) -> Val {
    let f1 = if (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) {
        fn_
    } else {
        {
            let blks = xa_air_fn_blocks(fn_);
            let nb = blks.len();
            let vt = xa_air_fn_valtbl(fn_);
            let bi = xa_air_fn_blkidx(fn_);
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
                let href_m = xa_air_r18_href_blks(blks, 0, nb, HashMap::new());
                let iref_m = xa_air_r22_iref_blks(blks, 0, nb, HashMap::new());
                let s61_0 = xa_air_r22_s61_blks(blks, 0, nb, vt, xa_air_r22_seed_s61_ps(xa_air_fn_params(fn_), HashMap::new()));
                let s61_m = xa_air_r22_s61_params(blks, 0, nb, iref_m, s61_0);
                let r = xa_air_r22_rpo(rpo, blks, bi, preds_m, idom, vt, def_m, href_m, iref_m, s61_m, nb, HashMap::new(), HashMap::new(), HashMap::new(), None);
                if (!(al_truthy(&(nth(2, r))))) {
                    fn_
                } else {
                    let b1 = if ((nth(1, r)).len() == 0) {
                        nth(0, r)
                    } else {
                        xa_air_opt_apply_subst_blks(nth(0, r), 0, nb, nth(1, r), None)
                    };
                    let nf = xa_air_opt_rebuild_fn(fn_, b1);
                    xa_air_opt_l_cfg_dce(xa_air_opt_l_fn_core(nf))
                }
            }
        }
    };
    xa_air_r22_za_rounds(f1, 2)
}

