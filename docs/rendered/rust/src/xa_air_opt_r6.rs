// [Alien pure view (rust) | 217 fns, 0 structs | 0 effectful]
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
fn xa_air_r9bm_chk(r: i64, m: i64, lut: i64, c: i64, th: i64, is_uge: Val) -> Val {
    if (r > m) {
        true
    } else {
        let want = (!(((lut >> (r & 63)) & 1) == 0));
        let u = (r ^ c);
        let got = (if al_truthy(&(is_uge)) { (u >= th) } else { (u < th) });
        if al_eq(want, got) {
            xa_air_r9bm_chk(al_wrap((r + 1)), m, lut, c, th, is_uge)
        } else {
            None
        }
    }
}

// local
fn xa_air_r9bm_pop(r: i64, m: i64, lut: i64, acc: i64) -> i64 {
    if (r > m) {
        acc
    } else {
        xa_air_r9bm_pop(al_wrap((r + 1)), m, lut, (if (!(((lut >> (r & 63)) & 1) == 0)) { al_wrap((acc + 1)) } else { acc }))
    }
}

// local
fn xa_air_r9bm_find_c(c: i64, m: i64, lut: i64, pop: i64) -> Val {
    if (c > m) {
        None
    } else {
        let th_ge = al_wrap((al_wrap((m + 1)) - pop));
        if ((th_ge >= 1) && (th_ge <= m) && al_truthy(&(xa_air_r9bm_chk(0, m, lut, c, th_ge, true)))) {
            vec![c, th_ge, true]
        } else if ((pop >= 1) && (pop <= m) && al_truthy(&(xa_air_r9bm_chk(0, m, lut, c, pop, None)))) {
            vec![c, pop, None]
        } else {
            xa_air_r9bm_find_c(al_wrap((c + 1)), m, lut, pop)
        }
    }
}

/// Returns `(cons nc add-is)` emitting either XOR-threshold (2-3 insts) or general shift-LUT (4 insts).
pub fn xa_air_r9bm_emit(x: Val, m_all: i64, lut: i64, vt: Val) -> Val {
    let pow2m1 = ((m_all >= 1) && ((m_all <= 30) && ((m_all & al_wrap((m_all + 1))) == 0)));
    let pop = (if al_truthy(&(pow2m1)) { xa_air_r9bm_pop(0, m_all, lut, 0) } else { 0 });
    let hit = if (al_truthy(&(pow2m1)) && (pop >= 1) && (pop <= m_all)) {
        xa_air_r9bm_find_c(0, m_all, lut, pop)
    } else {
        None
    };
    let n1 = xa_air_opt_loop_fresh_blk("_r7bm_i_", "", 0, vt, HashMap::new());
    let tk1 = map_put(HashMap::new(), n1, true);
    if (!hit.is_none()) {
        let c = nth(0, hit);
        let th = nth(1, hit);
        let is_uge = nth(2, hit);
        let cop = (if al_truthy(&(is_uge)) { "l.uge" } else { "l.ult" });
        if (c == 0) {
            let nc = xa_air_opt_loop_fresh_blk("_r7bm_c_", "", 0, vt, tk1);
            cons(
                nc,
                vec![
                    xa_air_mk_inst(
                        vec![vec![n1, "i64"]],
                        "l.and",
                        vec![vec![sym("var"), x], vec![sym("imm-i"), m_all]],
                        None,
                        None,
                        None
                    ),
                    xa_air_mk_inst(
                        vec![vec![nc, "b1"]],
                        cop,
                        vec![vec![sym("var"), n1], vec![sym("imm-i"), th]],
                        None,
                        None,
                        None
                    )
                ]
            )
        } else {
            let nx = xa_air_opt_loop_fresh_blk("_r7bm_x_", "", 0, vt, tk1);
            let nc = xa_air_opt_loop_fresh_blk("_r7bm_c_", "", 0, vt, map_put(tk1, nx, true));
            cons(
                nc,
                vec![
                    xa_air_mk_inst(
                        vec![vec![n1, "i64"]],
                        "l.and",
                        vec![vec![sym("var"), x], vec![sym("imm-i"), m_all]],
                        None,
                        None,
                        None
                    ),
                    xa_air_mk_inst(
                        vec![vec![nx, "i64"]],
                        "l.xor",
                        vec![vec![sym("var"), n1], vec![sym("imm-i"), c]],
                        None,
                        None,
                        None
                    ),
                    xa_air_mk_inst(
                        vec![vec![nc, "b1"]],
                        cop,
                        vec![vec![sym("var"), nx], vec![sym("imm-i"), th]],
                        None,
                        None,
                        None
                    )
                ]
            )
        }
    } else {
        let n2 = xa_air_opt_loop_fresh_blk("_r7bm_s_", "", 0, vt, tk1);
        let tk2 = map_put(tk1, n2, true);
        let n3 = xa_air_opt_loop_fresh_blk("_r7bm_b_", "", 0, vt, tk2);
        let tk3 = map_put(tk2, n3, true);
        let nc = xa_air_opt_loop_fresh_blk("_r7bm_c_", "", 0, vt, tk3);
        cons(
            nc,
            vec![
                xa_air_mk_inst(
                    vec![vec![n1, "i64"]],
                    "l.and",
                    vec![vec![sym("var"), x], vec![sym("imm-i"), m_all]],
                    None,
                    None,
                    None
                ),
                xa_air_mk_inst(
                    vec![vec![n2, "i64"]],
                    "l.shr",
                    vec![vec![sym("imm-i"), lut], vec![sym("var"), n1]],
                    None,
                    None,
                    None
                ),
                xa_air_mk_inst(
                    vec![vec![n3, "i64"]],
                    "l.and",
                    vec![vec![sym("var"), n2], vec![sym("imm-i"), 1]],
                    None,
                    None,
                    None
                ),
                xa_air_mk_inst(
                    vec![vec![nc, "b1"]],
                    "l.ne",
                    vec![vec![sym("var"), n3], vec![sym("imm-i"), 0]],
                    None,
                    None,
                    None
                )
            ]
        )
    }
}

// local
fn xa_air_r9td_pure_op_p(op: Val) -> Val {
    (
        (op == "l.add") ||
        (
            (op == "l.sub") ||
            (
                (op == "l.shl") ||
                (
                    (op == "l.shr") ||
                    (
                        (op == "l.sar") ||
                        (
                            (op == "l.and") ||
                            (
                                (op == "l.or") ||
                                (
                                    (op == "l.xor") ||
                                    (
                                        (op == "l.sext") ||
                                        (
                                            (op == "l.zext") ||
                                            (
                                                (op == "l.trunc") ||
                                                (
                                                    (op == "l.val.bits") ||
                                                    (
                                                        (op == "l.fix.word") ||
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
                                                                                    ((op == "l.ule") || ((op == "l.ugt") || ((op == "l.uge") || (op == "l.select"))))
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
fn xa_air_r9td_insts_ok_p(iv: Vec<Val>, i: i64, n: i64) -> Val {
    if (i >= n) {
        true
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let ds = xa_air_inst_dsts(ins);
        if (al_truthy(&(xa_air_r9td_pure_op_p(op))) && pairp(ds) && tail(ds).is_none()) {
            xa_air_r9td_insts_ok_p(iv, al_wrap((i + 1)), n)
        } else {
            None
        }
    }
}

// local
fn xa_air_r9td_mark_ext_args(as_: Val, b: i64, db_m: Val, ext_m: Val) -> Val {
    if as_.is_none() {
        ext_m
    } else {
        let a = head(as_);
        let tg = xa_air_v_op_tag(a);
        if al_eq(tg, sym("var")) {
            let db = db_m.get(xa_air_v_op_arg1(a));
            xa_air_r9td_mark_ext_args(tail(as_), b, db_m, (if ((!db.is_none()) && (!(db == b))) { map_put(ext_m, db, true) } else { ext_m }))
        } else if al_eq(tg, sym("blk-ref")) {
            xa_air_r9td_mark_ext_args(xa_append_fast(xa_air_v_op_arg2(a), tail(as_)), b, db_m, ext_m)
        } else if al_eq(tg, sym("sw-arm")) {
            xa_air_r9td_mark_ext_args(cons(nth(2, a), tail(as_)), b, db_m, ext_m)
        } else {
            xa_air_r9td_mark_ext_args(tail(as_), b, db_m, ext_m)
        }
    }
}

/// Mark defining blocks of any SSA names referenced inside fact S-exprs (`len-of`, `len-lin`, etc.) when `db != b`.
// local
fn xa_air_r9td_mark_ext_facts(stk: Val, b: i64, db_m: Val, ext_m: Val) -> Val {
    if stk.is_none() {
        ext_m
    } else {
        let x = head(stk);
        let r = tail(stk);
        if (stringp(x) || (symbolp(x) && (!x.is_none()))) {
            let db = db_m.get((if stringp(x) { x } else { x.to_string() }));
            xa_air_r9td_mark_ext_facts(r, b, db_m, (if ((!db.is_none()) && (!(db == b))) { map_put(ext_m, db, true) } else { ext_m }))
        } else if pairp(x) {
            xa_air_r9td_mark_ext_facts(cons(head(x), cons(tail(x), r)), b, db_m, ext_m)
        } else {
            xa_air_r9td_mark_ext_facts(r, b, db_m, ext_m)
        }
    }
}

/// Mark defining blocks of any SSA names referenced inside block-parameter facts of block `b`.
// local
fn xa_air_r9td_mark_ext_pfacts(ps: Val, b: i64, db_m: Val, ext_m: Val) -> Val {
    if ps.is_none() {
        ext_m
    } else {
        xa_air_r9td_mark_ext_pfacts(tail(ps), b, db_m, xa_air_r9td_mark_ext_facts(xa_air_v_param_facts(head(ps)), b, db_m, ext_m))
    }
}

// local
fn xa_air_r9td_mark_ext_iv(iv: Vec<Val>, i: i64, n: i64, b: i64, db_m: Val, ext_m: Val) -> Val {
    if (i >= n) {
        ext_m
    } else {
        let ins = al_vec_ref(iv, i);
        let e1 = xa_air_r9td_mark_ext_args(xa_air_inst_args(ins), b, db_m, ext_m);
        let e2 = xa_air_r9td_mark_ext_facts(xa_air_inst_facts(ins), b, db_m, e1);
        xa_air_r9td_mark_ext_iv(iv, al_wrap((i + 1)), n, b, db_m, e2)
    }
}

// local
fn xa_air_r9td_ext_blks(blks: Vec<Val>, b: i64, nb: i64, db_m: Val, ext_m: Val) -> Val {
    if (b >= nb) {
        ext_m
    } else {
        let blk = al_vec_ref(blks, b);
        let iv = xa_air_blk_insts(blk);
        let e0 = xa_air_r9td_mark_ext_pfacts(xa_air_blk_params(blk), b, db_m, ext_m);
        let e1 = xa_air_r9td_mark_ext_iv(iv, 0, iv.len(), b, db_m, e0);
        let tm = xa_air_blk_term(blk);
        let e2 = (if tm.is_none() { e1 } else { xa_air_r9td_mark_ext_args(xa_air_term_args(tm), b, db_m, e1) });
        xa_air_r9td_ext_blks(blks, al_wrap((b + 1)), nb, db_m, e2)
    }
}

// local
fn xa_air_r9td_rpo_pos(rpo: Val, k: i64, m: Val) -> Val {
    if rpo.is_none() {
        m
    } else {
        xa_air_r9td_rpo_pos(tail(rpo), al_wrap((k + 1)), map_put(m, head(rpo), k))
    }
}

// local
fn xa_air_r9td_lh_ref_p(ref_: Val, m: i64, bi: Val, blks: Vec<Val>, rp_m: Val) -> Val {
    if (!(al_eq(xa_air_v_op_tag(ref_), sym("blk-ref")))) {
        None
    } else {
        let ti = bi.get(xa_air_v_op_arg1(ref_).to_string());
        if (!ti.is_none()) {
            if (!(ti == m)) {
                al_or(
                    xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blks, ti)), "loop-header"),
                    || (rp_m.contains_key(ti) && (rp_m.contains_key(m) && (rp_m.get(ti) <= rp_m.get(m))))
                )
            } else {
                None
            }
        } else {
            None
        }
    }
}

// local
fn xa_air_r9td_term_ok_p(tm: Val, m: i64, bi: Val, blks: Vec<Val>, rp_m: Val) -> Val {
    if tm.is_none() {
        None
    } else {
        let top = xa_air_term_op(tm).to_string();
        let tas = xa_air_term_args(tm);
        if ((top == "jump") && (xa_list_len(tas) == 1)) {
            xa_air_r9td_lh_ref_p(nth(0, tas), m, bi, blks, rp_m)
        } else if ((top == "br") &&
            (xa_list_len(tas) == 3) &&
            al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) &&
            al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref"))) {
            let t1 = bi.get((xa_air_v_op_arg1(nth(1, tas))).to_string());
            let t2 = bi.get((xa_air_v_op_arg1(nth(2, tas))).to_string());
            if (!t1.is_none()) {
                if (!t2.is_none()) {
                    if (!(t1 == m)) {
                        if (!(t2 == m)) {
                            al_or(
                                xa_air_r9td_lh_ref_p(nth(1, tas), m, bi, blks, rp_m),
                                || xa_air_r9td_lh_ref_p(nth(2, tas), m, bi, blks, rp_m)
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
        } else if (top == "ret") {
            true
        } else {
            None
        }
    }
}

/// True when no block parameter name in `ps` is referenced by any relational fact in `frefs`.
// local
fn xa_air_r9td_ps_clean_p(ps: Val, frefs: Val) -> Val {
    if ps.is_none() {
        true
    } else if frefs.contains_key(xa_air_v_param_name(head(ps))) {
        None
    } else {
        xa_air_r9td_ps_clean_p(tail(ps), frefs)
    }
}

/// True when no single-dst instruction in `iv[i..n-1]` is referenced by any relational fact in `frefs`.
// local
fn xa_air_r9td_iv_clean_p(iv: Vec<Val>, i: i64, n: i64, frefs: Val) -> Val {
    if (i >= n) {
        true
    } else {
        let d = xa_air_r4_one_dst(al_vec_ref(iv, i));
        if ((!d.is_none()) && frefs.contains_key(d)) {
            None
        } else {
            xa_air_r9td_iv_clean_p(iv, al_wrap((i + 1)), n, frefs)
        }
    }
}

// local
fn xa_air_r9td_blk_ok_p(blks: Vec<Val>, b: i64, bi: Val, pc: Val, it: Val, ext_m: Val, rp_m: Val, frefs: Val) -> Val {
    let blk = al_vec_ref(blks, b);
    let ats = xa_air_blk_attrs(blk);
    let iv = xa_air_blk_insts(blk);
    let ni = iv.len();
    let bnm = xa_air_blk_name(blk).to_string();
    let pv = pc.get(b);
    if (b > 0) {
        if (!pv.is_none()) {
            if (pv >= 2) {
                if (!it.contains_key(bnm)) {
                    if (!ext_m.contains_key(b)) {
                        if (!(al_truthy(&(xa_air_v_has_attr_p(ats, "cold"))))) {
                            if (!(al_truthy(&(xa_air_v_has_attr_p(ats, "pwf-cold"))))) {
                                if (!(al_truthy(&(xa_air_v_has_attr_p(ats, "handler"))))) {
                                    if (!(al_truthy(&(xa_air_v_has_attr_p(ats, "loop-header"))))) {
                                        if (!(al_truthy(&(xa_air_v_has_attr_p(ats, "lv-avx2"))))) {
                                            if (!(al_truthy(&(xa_air_v_has_attr_p(ats, "lv-wdisp"))))) {
                                                if (!(al_truthy(&(xa_air_v_has_attr_p(ats, "lv-wfh"))))) {
                                                    if (ni <= 3) {
                                                        if al_truthy(&(xa_air_r9td_ps_clean_p(xa_air_blk_params(blk), frefs))) {
                                                            if al_truthy(&(xa_air_r9td_iv_clean_p(iv, 0, ni, frefs))) {
                                                                if al_truthy(&(xa_air_r9td_insts_ok_p(iv, 0, ni))) {
                                                                    xa_air_r9td_term_ok_p(xa_air_blk_term(blk), b, bi, blks, rp_m)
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
}

// local
fn xa_air_r9td_collect_preds(blks: Vec<Val>, p: i64, nb: i64, m: i64, mnm: String, np: i64, bi: Val, acc: Val) -> Val {
    if (p >= nb) {
        reverse(acc)
    } else {
        let blk = al_vec_ref(blks, p);
        let ats = xa_air_blk_attrs(blk);
        let tm = xa_air_blk_term(blk);
        if ((!(p == m)) &&
            (!tm.is_none()) &&
            (!(al_truthy(&(xa_air_v_has_attr_p(ats, "cold"))))) &&
            (!(al_truthy(&(xa_air_v_has_attr_p(ats, "pwf-cold"))))) &&
            (!(al_truthy(&(xa_air_v_has_attr_p(ats, "handler"))))) &&
            (xa_air_term_op(tm).to_string() == "jump") &&
            (xa_list_len(xa_air_term_args(tm)) == 1) &&
            al_truthy(&({
                let ref_ = head(xa_air_term_args(tm));
                (
                    al_eq(xa_air_v_op_tag(ref_), sym("blk-ref")) &&
                    ((xa_air_v_op_arg1(ref_).to_string() == mnm) && (xa_list_len(xa_air_v_op_arg2(ref_)) == np))
                )
            }))) {
            xa_air_r9td_collect_preds(blks, al_wrap((p + 1)), nb, m, mnm, np, bi, cons(p, acc))
        } else {
            xa_air_r9td_collect_preds(blks, al_wrap((p + 1)), nb, m, mnm, np, bi, acc)
        }
    }
}

// local
fn xa_air_r9td_bind_ps(ps: Val, args: Val, sub: Val) -> Val {
    if (ps.is_none() || args.is_none()) {
        sub
    } else {
        xa_air_r9td_bind_ps(tail(ps), tail(args), map_put(sub, xa_air_v_param_name(head(ps)), head(args)))
    }
}

// local
fn xa_air_r9td_clone_iv(iv: Vec<Val>, i: i64, n: i64, pfx: String, sub: Val, vt: Val, tk: Val, acc: Val) -> Val {
    if (i >= n) {
        vec![reverse(acc), sub, tk]
    } else {
        let ins = al_vec_ref(iv, i);
        let d0 = head(xa_air_inst_dsts(ins));
        let dnm = xa_air_v_param_name(d0);
        let op = xa_air_inst_op(ins).to_string();
        let nnm = xa_air_opt_loop_fresh_blk(pfx, dnm, 0, vt, tk);
        let tk1 = map_put(tk, nnm, true);
        let nas = xa_air_opt_subst_ops(xa_air_inst_args(ins), sub, None);
        let nats = (if (op == "l.fix.word") { xa_air_inst_attrs(ins) } else { None });
        let ni = xa_air_mk_inst(vec![vec![nnm, xa_air_v_dst_type(d0)]], op, nas, None, xa_air_inst_src(ins), nats);
        xa_air_r9td_clone_iv(iv, al_wrap((i + 1)), n, pfx, map_put(sub, dnm, vec![sym("var"), nnm]), vt, tk1, cons(ni, acc))
    }
}

// local
fn xa_air_r9td_dup_preds(preds: Val, blks: Vec<Val>, mblk: Val, vt: Val, tk: Val, edits: Val) -> Val {
    if preds.is_none() {
        cons(edits, tk)
    } else {
        let p = head(preds);
        let pblk = al_vec_ref(blks, p);
        let ptm = xa_air_blk_term(pblk);
        let jargs = xa_air_v_op_arg2(head(xa_air_term_args(ptm)));
        let sub0 = xa_air_r9td_bind_ps(xa_air_blk_params(mblk), jargs, HashMap::new());
        let miv = xa_air_blk_insts(mblk);
        let pfx = concat("_r9td", p.to_string(), "_");
        let cl = xa_air_r9td_clone_iv(miv, 0, miv.len(), pfx, sub0, vt, tk, None);
        let cis = nth(0, cl);
        let sub1 = nth(1, cl);
        let tk1 = nth(2, cl);
        let mtm = xa_air_blk_term(mblk);
        let ntm = xa_air_mk_term(
            xa_air_term_op(mtm),
            xa_air_opt_subst_ops(xa_air_term_args(mtm), sub1, None),
            xa_air_term_src(mtm),
            xa_air_term_attrs(mtm)
        );
        let piv = xa_air_blk_insts(pblk);
        let niv = xa_air_list_to_vec(xa_append_fast(reverse(xa_air_opt_gvn_prefix(piv, 0, piv.len(), None)), cis));
        let npblk = xa_air_mk_blk(p, xa_air_blk_name(pblk), xa_air_blk_params(pblk), niv, ntm, xa_air_blk_attrs(pblk));
        xa_air_r9td_dup_preds(tail(preds), blks, mblk, vt, tk1, map_put(edits, p, npblk))
    }
}

// local
fn xa_air_r9td_find(blks: Vec<Val>, b: i64, nb: i64, bi: Val, pc: Val, it: Val, ext_m: Val, rp_m: Val, frefs: Val) -> Val {
    if (b >= nb) {
        None
    } else if (!(al_truthy(&(xa_air_r9td_blk_ok_p(blks, b, bi, pc, it, ext_m, rp_m, frefs))))) {
        xa_air_r9td_find(blks, al_wrap((b + 1)), nb, bi, pc, it, ext_m, rp_m, frefs)
    } else {
        let mblk = al_vec_ref(blks, b);
        let mnm = xa_air_blk_name(mblk).to_string();
        let np = xa_list_len(xa_air_blk_params(mblk));
        let preds = xa_air_r9td_collect_preds(blks, 0, nb, b, mnm, np, bi, None);
        let k = xa_list_len(preds);
        if ((k >= 2) && (k <= 36)) {
            vec![b, preds]
        } else {
            xa_air_r9td_find(blks, al_wrap((b + 1)), nb, bi, pc, it, ext_m, rp_m, frefs)
        }
    }
}

// local
fn xa_air_r9td_rounds(fn_: Val, rem: i64) -> Val {
    if (rem <= 0) {
        fn_
    } else {
        let blks = xa_air_fn_blocks(fn_);
        let nb = blks.len();
        if ((nb < 4) || (!(al_truthy(&(xa_air_r4_no_reg_p(blks, 0, nb)))))) {
            fn_
        } else {
            let bi = xa_air_fn_blkidx(fn_);
            let vt = xa_air_fn_valtbl(fn_);
            let pri = xa_air_opt_blks_pri(blks, bi);
            let rpo = nth(1, pri);
            let rp_m = xa_air_r9td_rpo_pos(rpo, 0, HashMap::new());
            let pc = xa_air_opt_l_dp_pred_counts(blks, 0, nb, bi, HashMap::new());
            let it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, HashMap::new());
            let db_m = xa_air_r5ca_def_blks(blks, 0, nb, HashMap::new());
            let ext_m = xa_air_r9td_ext_blks(blks, 0, nb, db_m, HashMap::new());
            let frefs = xa_air_uiv_fact_refs(
                fn_,
                blks,
                0,
                nb,
                xa_air_dbp_mark_pfacts(xa_air_fn_params(fn_), HashMap::new())
            );
            let hit = xa_air_r9td_find(blks, 1, nb, bi, pc, it, ext_m, rp_m, frefs);
            if hit.is_none() {
                fn_
            } else {
                let m = nth(0, hit);
                let preds = nth(1, hit);
                let mblk = al_vec_ref(blks, m);
                let dr = xa_air_r9td_dup_preds(preds, blks, mblk, vt, HashMap::new(), HashMap::new());
                let nblks = xa_air_r2_apply_edits(blks, 0, nb, head(dr), None);
                let f1 = xa_air_opt_l_cfg_dce(xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn_, nblks)));
                xa_air_r9td_rounds(f1, al_wrap((rem - 1)))
            }
        }
    }
}

pub fn xa_air_opt_r9_tail_dup_fn(fn_: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) {
        fn_
    } else {
        let f1 = xa_air_r9td_rounds(fn_, 4);
        if al_eq(f1, fn_) {
            fn_
        } else {
            let __th_1 = f1;
            let __th_2 = xa_air_opt_r5_untag_affine_fn(__th_1);
            let __th_3 = xa_air_opt_r4_i32_sar3_fn(__th_2);
            let __th_4 = xa_air_opt_r5_cast_addr_fn(__th_3);
            xa_air_opt_l_cfg_dce(__th_4)
        }
    }
}

// local
fn xa_air_r9um_simple_leaf_p(node: Val) -> Val {
    (al_eq(head(node), sym("imm")) || al_eq(head(node), sym("shl")))
}

// local
fn xa_air_r9um_simple_node_p(node: Val) -> Val {
    if al_eq(head(node), sym("imm")) {
        true
    } else if al_eq(head(node), sym("shl")) {
        true
    } else if al_eq(head(node), sym("bin")) {
        if al_truthy(&(xa_air_r9um_simple_leaf_p(nth(2, node)))) {
            xa_air_r9um_simple_leaf_p(nth(3, node))
        } else {
            None
        }
    } else {
        None
    }
}

// local
fn xa_air_r9um_arg_ok_p(a: Val, sw_m: Val, ut_m: Val) -> Val {
    let tg = xa_air_v_op_tag(a);
    if al_eq(tg, sym("imm-i")) {
        let k = xa_air_v_op_arg1(a);
        (if al_truthy(&(xa_air_s3_fixnum_p(k))) { ((k & 7) == 0) } else { None })
    } else if al_eq(tg, sym("var")) {
        let v = xa_air_v_op_arg1(a);
        let w = sw_m.get(v);
        let nd = ut_m.get(v);
        if (!w.is_none()) {
            if (w <= 56) {
                (if (!nd.is_none()) { xa_air_r9um_simple_node_p(nd) } else { None })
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
fn xa_air_r9um_emit_leaf(node: Val, vt: Val, tk: Val) -> Val {
    if al_eq(head(node), sym("imm")) {
        vec![vec![sym("imm-i"), nth(1, node)], None, tk]
    } else {
        let x = nth(1, node);
        let k = nth(2, node);
        if (k == 3) {
            vec![vec![sym("var"), x], None, tk]
        } else {
            let nv = xa_air_opt_loop_fresh_blk("_r9um_s_", "", 0, vt, tk);
            let ins = xa_air_mk_inst(
                vec![vec![nv, "i64"]],
                "l.shl",
                vec![vec![sym("var"), x], vec![sym("imm-i"), al_wrap((k - 3))]],
                None,
                None,
                None
            );
            vec![vec![sym("var"), nv], vec![ins], map_put(tk, nv, true)]
        }
    }
}

// local
fn xa_air_r9um_emit_arg(a: Val, ut_m: Val, vt: Val, tk: Val) -> Val {
    if al_eq(xa_air_v_op_tag(a), sym("imm-i")) {
        vec![vec![sym("imm-i"), al_div(xa_air_v_op_arg1(a), 8)], None, tk]
    } else {
        let nd = ut_m.get(xa_air_v_op_arg1(a));
        if (!(al_eq(head(nd), sym("bin")))) {
            xa_air_r9um_emit_leaf(nd, vt, tk)
        } else {
            let e0 = xa_air_r9um_emit_leaf(nth(2, nd), vt, tk);
            let e1 = xa_air_r9um_emit_leaf(nth(3, nd), vt, nth(2, e0));
            let nv = xa_air_opt_loop_fresh_blk("_r9um_b_", "", 0, vt, nth(2, e1));
            let ins = xa_air_mk_inst(vec![vec![nv, "i64"]], nth(1, nd), vec![nth(0, e0), nth(0, e1)], None, None, None);
            vec![
                vec![sym("var"), nv],
                xa_append_fast(nth(1, e0), xa_append_fast(nth(1, e1), vec![ins])),
                map_put(nth(2, e1), nv, true)
            ]
        }
    }
}

// local
fn xa_air_r9um_arg_uses_p(as_: Val, pnm: String) -> Val {
    if as_.is_none() {
        None
    } else {
        let a = head(as_);
        let tg = xa_air_v_op_tag(a);
        if (al_eq(tg, sym("var")) && (xa_air_v_op_arg1(a) == pnm)) {
            true
        } else if al_eq(tg, sym("blk-ref")) {
            xa_air_r9um_arg_uses_p(xa_append_fast(xa_air_v_op_arg2(a), tail(as_)), pnm)
        } else if al_eq(tg, sym("sw-arm")) {
            xa_air_r9um_arg_uses_p(cons(nth(2, a), tail(as_)), pnm)
        } else {
            xa_air_r9um_arg_uses_p(tail(as_), pnm)
        }
    }
}

/// Scan all uses of `pnm`: returns `(list ok sar-cnt cold-blks-map)`.
// local
fn xa_air_r9um_scan_uses_iv(iv: Vec<Val>, i: i64, n: i64, b: i64, cold_p: Val, pnm: String, sc: i64, cb_m: Val, frefs: Val) -> Val {
    if (i >= n) {
        vec![true, sc, cb_m]
    } else {
        let ins = al_vec_ref(iv, i);
        let as_ = xa_air_inst_args(ins);
        if (!(al_truthy(&(xa_air_r9um_arg_uses_p(as_, pnm))))) {
            xa_air_r9um_scan_uses_iv(iv, al_wrap((i + 1)), n, b, cold_p, pnm, sc, cb_m, frefs)
        } else {
            let op = xa_air_inst_op(ins).to_string();
            let d = xa_air_r4_one_dst(ins);
            if ((op == "l.sar") &&
                (xa_list_len(as_) == 2) &&
                (!d.is_none()) &&
                xa_air_inst_facts(ins).is_none() &&
                (!frefs.contains_key(d)) &&
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                (xa_air_v_op_arg1(nth(0, as_)) == pnm) &&
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
                (xa_air_v_op_arg1(nth(1, as_)) == 3)) {
                xa_air_r9um_scan_uses_iv(iv, al_wrap((i + 1)), n, b, cold_p, pnm, al_wrap((sc + 1)), cb_m, frefs)
            } else if (al_truthy(&(cold_p)) &&
                (!((op == "l.sar") &&
                    (xa_list_len(as_) == 2) &&
                    (!d.is_none()) &&
                    xa_air_inst_facts(ins).is_none() &&
                    al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                    (xa_air_v_op_arg1(nth(0, as_)) == pnm) &&
                    al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
                    (xa_air_v_op_arg1(nth(1, as_)) == 3)))) {
                xa_air_r9um_scan_uses_iv(iv, al_wrap((i + 1)), n, b, cold_p, pnm, sc, map_put(cb_m, b, true), frefs)
            } else {
                vec![None, 0, cb_m]
            }
        }
    }
}

// local
fn xa_air_r9um_scan_uses_blks(blks: Vec<Val>, b: i64, nb: i64, pnm: String, sc: i64, cb_m: Val, frefs: Val) -> Val {
    if (b >= nb) {
        vec![true, sc, cb_m]
    } else {
        let blk = al_vec_ref(blks, b);
        let ats = xa_air_blk_attrs(blk);
        let cold_p = al_or(xa_air_v_has_attr_p(ats, "cold"), || xa_air_v_has_attr_p(ats, "pwf-cold"));
        let iv = xa_air_blk_insts(blk);
        let r = xa_air_r9um_scan_uses_iv(iv, 0, iv.len(), b, cold_p, pnm, sc, cb_m, frefs);
        if (!(al_truthy(&(nth(0, r))))) {
            r
        } else {
            let tm = xa_air_blk_term(blk);
            let t_hit = (if (!tm.is_none()) { xa_air_r9um_arg_uses_p(xa_air_term_args(tm), pnm) } else { None });
            if (al_truthy(&(t_hit)) && (!al_truthy(&(cold_p)))) {
                vec![None, 0, cb_m]
            } else {
                xa_air_r9um_scan_uses_blks(blks, al_wrap((b + 1)), nb, pnm, nth(1, r), (if al_truthy(&(t_hit)) { map_put(nth(2, r), b, true) } else { nth(2, r) }), frefs)
            }
        }
    }
}

// local
fn xa_air_r9um_check_ref(ref_: Val, mnm: String, pidx: i64, sw_m: Val, ut_m: Val, ec: i64) -> i64 {
    if (al_eq(xa_air_v_op_tag(ref_), sym("blk-ref")) && (xa_air_v_op_arg1(ref_).to_string() == mnm)) {
        let jargs = xa_air_v_op_arg2(ref_);
        if ((pidx < xa_list_len(jargs)) &&
            al_truthy(&(xa_air_r9um_arg_ok_p(nth(pidx, jargs), sw_m, ut_m)))) {
            al_wrap((ec + 1))
        } else {
            -1
        }
    } else {
        ec
    }
}

// local
fn xa_air_r9um_refs_blk_p(as_: Val, mnm: String) -> Val {
    if as_.is_none() {
        None
    } else {
        let a = head(as_);
        let tg = xa_air_v_op_tag(a);
        if (al_eq(tg, sym("blk-ref")) && (xa_air_v_op_arg1(a).to_string() == mnm)) {
            true
        } else if al_eq(tg, sym("sw-arm")) {
            xa_air_r9um_refs_blk_p(cons(nth(2, a), tail(as_)), mnm)
        } else {
            xa_air_r9um_refs_blk_p(tail(as_), mnm)
        }
    }
}

/// Check ALL incoming edges to `mnm` across `blks`: returns edge count (> 0) if all OK, else -1.
/// Rejects self-edges (`b == mb`) and any non-jump/br terminator that mentions `mnm`.
// local
fn xa_air_r9um_check_edges(blks: Vec<Val>, b: i64, nb: i64, mb: i64, mnm: String, pidx: i64, sw_m: Val, ut_m: Val, ec: i64) -> i64 {
    if (b >= nb) {
        ec
    } else {
        let tm = xa_air_blk_term(al_vec_ref(blks, b));
        if tm.is_none() {
            xa_air_r9um_check_edges(blks, al_wrap((b + 1)), nb, mb, mnm, pidx, sw_m, ut_m, ec)
        } else {
            let top = xa_air_term_op(tm).to_string();
            let tas = xa_air_term_args(tm);
            if ((b == mb) && al_truthy(&(xa_air_r9um_refs_blk_p(tas, mnm)))) {
                -1
            } else if ((top == "jump") && (xa_list_len(tas) == 1)) {
                let e1 = xa_air_r9um_check_ref(nth(0, tas), mnm, pidx, sw_m, ut_m, ec);
                if (e1 < 0) {
                    -1
                } else {
                    xa_air_r9um_check_edges(blks, al_wrap((b + 1)), nb, mb, mnm, pidx, sw_m, ut_m, e1)
                }
            } else if ((top == "br") && (xa_list_len(tas) == 3)) {
                let e1 = xa_air_r9um_check_ref(nth(1, tas), mnm, pidx, sw_m, ut_m, ec);
                let e2 = (if (e1 < 0) { -1 } else { xa_air_r9um_check_ref(nth(2, tas), mnm, pidx, sw_m, ut_m, e1) });
                if (e2 < 0) {
                    -1
                } else {
                    xa_air_r9um_check_edges(blks, al_wrap((b + 1)), nb, mb, mnm, pidx, sw_m, ut_m, e2)
                }
            } else if al_truthy(&(xa_air_r9um_refs_blk_p(tas, mnm))) {
                -1
            } else {
                xa_air_r9um_check_edges(blks, al_wrap((b + 1)), nb, mb, mnm, pidx, sw_m, ut_m, ec)
            }
        }
    }
}

// local
fn xa_air_r9um_find_param(ps: Val, idx: i64, b: i64, mnm: String, blks: Vec<Val>, nb: i64, sw_m: Val, ut_m: Val, frefs: Val) -> Val {
    if ps.is_none() {
        None
    } else {
        let p = head(ps);
        let pnm = xa_air_v_param_name(p);
        let pty = xa_air_v_param_type(p).to_string();
        let pfs = xa_air_v_param_facts(p);
        if ((pty == "i64") && pfs.is_none() && (!frefs.contains_key(pnm))) {
            let ec = xa_air_r9um_check_edges(blks, 0, nb, b, mnm, idx, sw_m, ut_m, 0);
            if (ec >= 2) {
                let ur = xa_air_r9um_scan_uses_blks(blks, 0, nb, pnm, 0, HashMap::new(), frefs);
                if (al_truthy(&(nth(0, ur))) && (nth(1, ur) >= 1)) {
                    vec![b, mnm, idx, pnm, nth(2, ur)]
                } else {
                    xa_air_r9um_find_param(tail(ps), al_wrap((idx + 1)), b, mnm, blks, nb, sw_m, ut_m, frefs)
                }
            } else {
                xa_air_r9um_find_param(tail(ps), al_wrap((idx + 1)), b, mnm, blks, nb, sw_m, ut_m, frefs)
            }
        } else {
            xa_air_r9um_find_param(tail(ps), al_wrap((idx + 1)), b, mnm, blks, nb, sw_m, ut_m, frefs)
        }
    }
}

// local
fn xa_air_r9um_find(blks: Vec<Val>, b: i64, nb: i64, pc: Val, it: Val, sw_m: Val, ut_m: Val, frefs: Val) -> Val {
    if (b >= nb) {
        None
    } else {
        let blk = al_vec_ref(blks, b);
        let ats = xa_air_blk_attrs(blk);
        let bnm = xa_air_blk_name(blk).to_string();
        let pv = pc.get(b);
        if ((b > 0) &&
            (!pv.is_none()) &&
            (pv >= 2) &&
            (!it.contains_key(bnm)) &&
            (!(al_truthy(&(xa_air_v_has_attr_p(ats, "handler"))))) &&
            (!(al_truthy(&(xa_air_v_has_attr_p(ats, "loop-header"))))) &&
            pairp(xa_air_blk_params(blk))) {
            let hit = xa_air_r9um_find_param(xa_air_blk_params(blk), 0, b, bnm, blks, nb, sw_m, ut_m, frefs);
            if (!hit.is_none()) {
                hit
            } else {
                xa_air_r9um_find(blks, al_wrap((b + 1)), nb, pc, it, sw_m, ut_m, frefs)
            }
        } else {
            xa_air_r9um_find(blks, al_wrap((b + 1)), nb, pc, it, sw_m, ut_m, frefs)
        }
    }
}

// local
fn xa_air_r9um_set_nth(xs: Val, i: i64, nv: Val, k: i64, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        xa_air_r9um_set_nth(tail(xs), i, nv, al_wrap((k + 1)), cons((if (k == i) { nv } else { head(xs) }), acc))
    }
}

// local
fn xa_air_r9um_rw_ref(ref_: Val, mnm: String, pidx: i64, ut_m: Val, vt: Val, tk: Val) -> Val {
    if (al_eq(xa_air_v_op_tag(ref_), sym("blk-ref")) && (xa_air_v_op_arg1(ref_).to_string() == mnm)) {
        let jargs = xa_air_v_op_arg2(ref_);
        let em = xa_air_r9um_emit_arg(nth(pidx, jargs), ut_m, vt, tk);
        let nj = xa_air_r9um_set_nth(jargs, pidx, nth(0, em), 0, None);
        vec![vec![sym("blk-ref"), xa_air_v_op_arg1(ref_), nj], nth(1, em), nth(2, em)]
    } else {
        vec![ref_, None, tk]
    }
}

// local
fn xa_air_r9um_rw_sar_iv(iv: Vec<Val>, i: i64, n: i64, pnm: String, sub_m: Val, acc: Val) -> Val {
    if (i >= n) {
        cons(xa_air_list_to_vec(reverse(acc)), sub_m)
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let d = xa_air_r4_one_dst(ins);
        if ((!d.is_none()) &&
            xa_air_inst_facts(ins).is_none() &&
            (op == "l.sar") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, as_)) == pnm) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == 3)) {
            xa_air_r9um_rw_sar_iv(iv, al_wrap((i + 1)), n, pnm, map_put(sub_m, d, vec![sym("var"), pnm]), acc)
        } else {
            xa_air_r9um_rw_sar_iv(iv, al_wrap((i + 1)), n, pnm, sub_m, cons(ins, acc))
        }
    }
}

// local
fn xa_air_r9um_rw_blks(blks: Vec<Val>, b: i64, nb: i64, mnm: String, pidx: i64, pnm: String, cb_m: Val, ut_m: Val, vt: Val, tk: Val, sub_m: Val, acc: Val) -> Val {
    if (b >= nb) {
        cons(xa_air_list_to_vec(reverse(acc)), sub_m)
    } else {
        let blk = al_vec_ref(blks, b);
        let iv0 = xa_air_blk_insts(blk);
        let sr = xa_air_r9um_rw_sar_iv(iv0, 0, iv0.len(), pnm, sub_m, None);
        let iv1 = head(sr);
        let sub1 = tail(sr);
        let tm0 = xa_air_blk_term(blk);
        let er = if tm0.is_none() {
            vec![tm0, None, tk]
        } else {
            {
                let top = xa_air_term_op(tm0).to_string();
                let tas = xa_air_term_args(tm0);
                if ((top == "jump") && (xa_list_len(tas) == 1)) {
                    let r0 = xa_air_r9um_rw_ref(nth(0, tas), mnm, pidx, ut_m, vt, tk);
                    vec![
                        xa_air_mk_term(top, vec![nth(0, r0)], xa_air_term_src(tm0), xa_air_term_attrs(tm0)),
                        nth(1, r0),
                        nth(2, r0)
                    ]
                } else if ((top == "br") && (xa_list_len(tas) == 3)) {
                    let r1 = xa_air_r9um_rw_ref(nth(1, tas), mnm, pidx, ut_m, vt, tk);
                    let r2 = xa_air_r9um_rw_ref(nth(2, tas), mnm, pidx, ut_m, vt, nth(2, r1));
                    vec![
                        xa_air_mk_term(
                            top,
                            vec![nth(0, tas), nth(0, r1), nth(0, r2)],
                            xa_air_term_src(tm0),
                            xa_air_term_attrs(tm0)
                        ),
                        xa_append_fast(nth(1, r1), nth(1, r2)),
                        nth(2, r2)
                    ]
                } else {
                    vec![tm0, None, tk]
                }
            }
        };
        let tm1 = nth(0, er);
        let add_end = nth(1, er);
        let tk1 = nth(2, er);
        let iv2 = if add_end.is_none() {
            iv1
        } else {
            xa_air_list_to_vec(xa_append_fast(reverse(xa_air_opt_gvn_prefix(iv1, 0, iv1.len(), None)), add_end))
        };
        if (!cb_m.contains_key(b)) {
            xa_air_r9um_rw_blks(blks, al_wrap((b + 1)), nb, mnm, pidx, pnm, cb_m, ut_m, vt, tk1, sub1, cons(
                xa_air_mk_blk(b, xa_air_blk_name(blk), xa_air_blk_params(blk), iv2, tm1, xa_air_blk_attrs(blk)),
                acc
            ))
        } else {
            let rt = xa_air_opt_loop_fresh_blk("_r9um_rt_", "", 0, vt, tk1);
            let tk2 = map_put(tk1, rt, true);
            let csub = map_put(HashMap::new(), pnm, vec![sym("var"), rt]);
            let rti = xa_air_mk_inst(
                vec![vec![rt, "i64"]],
                "l.shl",
                vec![vec![sym("var"), pnm], vec![sym("imm-i"), 3]],
                None,
                None,
                None
            );
            let iv3 = xa_air_r2rl_sub_insts(iv2, csub);
            let iv4 = xa_air_list_to_vec(cons(rti, reverse(xa_air_opt_gvn_prefix(iv3, 0, iv3.len(), None))));
            let tm2 = if tm1.is_none() {
                None
            } else {
                xa_air_mk_term(
                    xa_air_term_op(tm1),
                    xa_air_opt_subst_ops(xa_air_term_args(tm1), csub, None),
                    xa_air_term_src(tm1),
                    xa_air_term_attrs(tm1)
                )
            };
            xa_air_r9um_rw_blks(blks, al_wrap((b + 1)), nb, mnm, pidx, pnm, cb_m, ut_m, vt, tk2, sub1, cons(
                xa_air_mk_blk(b, xa_air_blk_name(blk), xa_air_blk_params(blk), iv4, tm2, xa_air_blk_attrs(blk)),
                acc
            ))
        }
    }
}

// local
fn xa_air_r9um_rounds(fn_: Val, rem: i64) -> Val {
    if (rem <= 0) {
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
            let rpo = nth(1, pri);
            if (!(xa_list_len(rpo) == nb)) {
                fn_
            } else {
                let pc = xa_air_opt_l_dp_pred_counts(blks, 0, nb, bi, HashMap::new());
                let it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, HashMap::new());
                let sc = xa_air_r5ua_scan_rpo(rpo, blks, vt, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new());
                let sw_m = nth(0, sc);
                let ut_m = nth(1, sc);
                let frefs = xa_air_uiv_fact_refs(
                    fn_,
                    blks,
                    0,
                    nb,
                    xa_air_dbp_mark_pfacts(xa_air_fn_params(fn_), HashMap::new())
                );
                let hit = xa_air_r9um_find(blks, 1, nb, pc, it, sw_m, ut_m, frefs);
                if hit.is_none() {
                    fn_
                } else {
                    let mnm = nth(1, hit);
                    let pidx = nth(2, hit);
                    let pnm = nth(3, hit);
                    let cb_m = nth(4, hit);
                    let rr = xa_air_r9um_rw_blks(blks, 0, nb, mnm, pidx, pnm, cb_m, ut_m, vt, HashMap::new(), HashMap::new(), None);
                    let b1 = head(rr);
                    let sub_m = tail(rr);
                    let b2 = (if (sub_m.len() == 0) { b1 } else { xa_air_r5_sub_blks(b1, 0, nb, sub_m, None) });
                    let f1 = xa_air_opt_l_cfg_dce(xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn_, b2)));
                    xa_air_r9um_rounds(f1, al_wrap((rem - 1)))
                }
            }
        }
    }
}

pub fn xa_air_opt_r9_untag_mparam_fn(fn_: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) {
        fn_
    } else {
        xa_air_r9um_rounds(fn_, 6)
    }
}

// local
fn xa_air_r9lf_scan_add_iv(iv: Vec<Val>, i: i64, n: i64, am: Val) -> Val {
    if (i >= n) {
        am
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let d = xa_air_r4_one_dst(ins);
        if ((!d.is_none()) && (op == "l.add") && (xa_list_len(as_) == 2)) {
            let a0 = nth(0, as_);
            let a1 = nth(1, as_);
            let k = (if (al_eq(xa_air_v_op_tag(a0), sym("var")) &&
                al_eq(xa_air_v_op_tag(a1), sym("imm-i")) &&
                al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a1))))) { xa_air_v_op_arg1(a1) } else { (if (al_eq(xa_air_v_op_tag(a1), sym("var")) &&
                al_eq(xa_air_v_op_tag(a0), sym("imm-i")) &&
                al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a0))))) { xa_air_v_op_arg1(a0) } else { 0 }) });
            xa_air_r9lf_scan_add_iv(iv, al_wrap((i + 1)), n, (if ((!(k == 0)) && (k >= -268435456) && (k <= 268435455)) { map_put(am, d, k) } else { am }))
        } else {
            xa_air_r9lf_scan_add_iv(iv, al_wrap((i + 1)), n, am)
        }
    }
}

// local
fn xa_air_r9lf_scan_add_blks(blks: Vec<Val>, b: i64, nb: i64, am: Val) -> Val {
    if (b >= nb) {
        am
    } else {
        let iv = xa_air_blk_insts(al_vec_ref(blks, b));
        xa_air_r9lf_scan_add_blks(blks, al_wrap((b + 1)), nb, xa_air_r9lf_scan_add_iv(iv, 0, iv.len(), am))
    }
}

// local
fn xa_air_r9lf_find(blks: Vec<Val>, b: i64, nb: i64, bi: Val, pc: Val, it: Val, uc_m: Val, am: Val, frefs: Val) -> Val {
    if (b >= nb) {
        None
    } else {
        let blk = al_vec_ref(blks, b);
        let bats = xa_air_blk_attrs(blk);
        let tm = xa_air_blk_term(blk);
        if (tm.is_none() ||
            al_truthy(&(xa_air_v_has_attr_p(bats, "cold"))) ||
            al_truthy(&(xa_air_v_has_attr_p(bats, "pwf-cold"))) ||
            (!(xa_air_term_op(tm).to_string() == "br")) ||
            (!(xa_list_len(xa_air_term_args(tm)) == 3))) {
            xa_air_r9lf_find(blks, al_wrap((b + 1)), nb, bi, pc, it, uc_m, am, frefs)
        } else {
            let tas = xa_air_term_args(tm);
            let tr = nth(1, tas);
            let fr = nth(2, tas);
            if (!(al_eq(xa_air_v_op_tag(tr), sym("blk-ref")) &&
                al_eq(xa_air_v_op_tag(fr), sym("blk-ref")) &&
                (xa_list_len(xa_air_v_op_arg2(tr)) == 1) &&
                xa_air_v_op_arg2(fr).is_none())) {
                xa_air_r9lf_find(blks, al_wrap((b + 1)), nb, bi, pc, it, uc_m, am, frefs)
            } else {
                let idx_op = head(xa_air_v_op_arg2(tr));
                let fnm = xa_air_v_op_arg1(tr).to_string();
                let snm = xa_air_v_op_arg1(fr).to_string();
                let fi = bi.get(fnm);
                let si = bi.get(snm);
                if ((!(al_eq(xa_air_v_op_tag(idx_op), sym("var")))) ||
                    (!am.contains_key(xa_air_v_op_arg1(idx_op))) ||
                    fi.is_none() ||
                    si.is_none() ||
                    (!(si == al_wrap((b + 1)))) ||
                    (!(fi == al_wrap((b + 2)))) ||
                    (!(pc.get(fi) == 2)) ||
                    (!(pc.get(si) == 1)) ||
                    it.contains_key(fnm) ||
                    it.contains_key(snm)) {
                    xa_air_r9lf_find(blks, al_wrap((b + 1)), nb, bi, pc, it, uc_m, am, frefs)
                } else {
                    let fblk = al_vec_ref(blks, fi);
                    let sblk = al_vec_ref(blks, si);
                    let fats = xa_air_blk_attrs(fblk);
                    let sats = xa_air_blk_attrs(sblk);
                    let fps = xa_air_blk_params(fblk);
                    let fiv = xa_air_blk_insts(fblk);
                    let stm = xa_air_blk_term(sblk);
                    if (al_truthy(&(xa_air_v_has_attr_p(sats, "cold"))) &&
                        (!(al_truthy(&(xa_air_v_has_attr_p(fats, "cold"))))) &&
                        (!(al_truthy(&(xa_air_v_has_attr_p(fats, "pwf-cold"))))) &&
                        (!(al_truthy(&(xa_air_v_has_attr_p(fats, "loop-header"))))) &&
                        (!(al_truthy(&(xa_air_v_has_attr_p(fats, "handler"))))) &&
                        (!(al_truthy(&(xa_air_v_has_attr_p(fats, "lv-avx2"))))) &&
                        (!(al_truthy(&(xa_air_v_has_attr_p(fats, "lv-wdisp"))))) &&
                        (!(al_truthy(&(xa_air_v_has_attr_p(fats, "lv-wfh"))))) &&
                        (!(al_truthy(&(xa_air_v_has_attr_p(sats, "handler"))))) &&
                        (xa_list_len(fps) == 1) &&
                        (xa_air_v_param_type(head(fps)).to_string() == "i64") &&
                        xa_air_v_param_facts(head(fps)).is_none() &&
                        (!frefs.contains_key(xa_air_v_param_name(head(fps)))) &&
                        (fiv.len() >= 1) &&
                        (!stm.is_none()) &&
                        (xa_air_term_op(stm).to_string() == "br") &&
                        (xa_list_len(xa_air_term_args(stm)) == 3) &&
                        al_truthy(&({
                            let str1 = nth(1, xa_air_term_args(stm));
                            let str2 = nth(2, xa_air_term_args(stm));
                            (
                                al_eq(xa_air_v_op_tag(str1), sym("blk-ref")) &&
                                (
                                    (xa_air_v_op_arg1(str1).to_string() == fnm) &&
                                    (
                                        (xa_list_len(xa_air_v_op_arg2(str1)) == 1) &&
                                        (!(al_eq(xa_air_v_op_tag(str2), sym("blk-ref")) && (xa_air_v_op_arg1(str2).to_string() == fnm)))
                                    )
                                )
                            )
                        })) &&
                        al_truthy(&({
                            let pnm = xa_air_v_param_name(head(fps));
                            let ld = fiv[0];
                            let las = xa_air_inst_args(ld);
                            let ldst = xa_air_r4_one_dst(ld);
                            if (!ldst.is_none()) {
                                if xa_air_inst_facts(ld).is_none() {
                                    if (xa_air_inst_op(ld).to_string() == "l.loadx") {
                                        if (xa_list_len(las) == 5) {
                                            if (uc_m.get(pnm) == 1) {
                                                if al_eq(xa_air_v_op_tag(nth(2, las)), sym("var")) {
                                                    if (xa_air_v_op_arg1(nth(2, las)) == pnm) {
                                                        if (!(al_eq(xa_air_v_op_tag(nth(1, las)), sym("var")) && (xa_air_v_op_arg1(nth(1, las)) == pnm))) {
                                                            if al_eq(xa_air_v_op_tag(nth(3, las)), sym("imm-i")) {
                                                                if al_eq(xa_air_v_op_tag(nth(4, las)), sym("imm-i")) {
                                                                    {
                                                                        let sc = xa_air_v_op_arg1(nth(3, las));
                                                                        let d0 = xa_air_v_op_arg1(nth(4, las));
                                                                        let k = am.get(xa_air_v_op_arg1(idx_op));
                                                                        let d2 = al_wrap((d0 + al_wrap((k * sc))));
                                                                        (
                                                                            ((sc == 1) || ((sc == 2) || ((sc == 4) || (sc == 8)))) &&
                                                                            ((d2 >= -2147483648) && (d2 <= 2147483647))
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
                            }
                        }))) {
                        let ld = fiv[0];
                        let ldst = xa_air_r4_one_dst(ld);
                        let has_sx = if (fiv.len() >= 2) {
                            if (uc_m.get(ldst) == 1) {
                                if (!frefs.contains_key(ldst)) {
                                    {
                                        let s1 = fiv[1];
                                        let sas = xa_air_inst_args(s1);
                                        (
                                            (!xa_air_r4_one_dst(s1).is_none()) &&
                                            (
                                                xa_air_inst_facts(s1).is_none() &&
                                                (
                                                    ((xa_air_inst_op(s1).to_string() == "l.sext") || (xa_air_inst_op(s1).to_string() == "l.zext")) &&
                                                    (
                                                        (xa_list_len(sas) == 2) &&
                                                        (al_eq(xa_air_v_op_tag(nth(1, sas)), sym("var")) && (xa_air_v_op_arg1(nth(1, sas)) == ldst))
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
                        };
                        vec![b, fi, si, idx_op, has_sx]
                    } else {
                        xa_air_r9lf_find(blks, al_wrap((b + 1)), nb, bi, pc, it, uc_m, am, frefs)
                    }
                }
            }
        }
    }
}

// local
fn xa_air_r9lf_rounds(fn_: Val, rem: i64) -> Val {
    if (rem <= 0) {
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
            let uc_m = xa_air_r5_uc_blks(blks, 0, nb, HashMap::new());
            let am = xa_air_r9lf_scan_add_blks(blks, 0, nb, HashMap::new());
            let frefs = xa_air_uiv_fact_refs(
                fn_,
                blks,
                0,
                nb,
                xa_air_dbp_mark_pfacts(xa_air_fn_params(fn_), HashMap::new())
            );
            let hit = xa_air_r9lf_find(blks, 0, nb, bi, pc, it, uc_m, am, frefs);
            if hit.is_none() {
                fn_
            } else {
                let b = nth(0, hit);
                let fi = nth(1, hit);
                let si = nth(2, hit);
                let idx_op = nth(3, hit);
                let has_sx = nth(4, hit);
                let bblk = al_vec_ref(blks, b);
                let fblk = al_vec_ref(blks, fi);
                let sblk = al_vec_ref(blks, si);
                let fnm = xa_air_blk_name(fblk).to_string();
                let fiv = xa_air_blk_insts(fblk);
                let ld = fiv[0];
                let ld0 = head(xa_air_inst_dsts(ld));
                let vty0 = xa_air_v_dst_type(ld0);
                let las = xa_air_inst_args(ld);
                let sx = (if al_truthy(&(has_sx)) { fiv[1] } else { None });
                let out_d0 = (if al_truthy(&(has_sx)) { head(xa_air_inst_dsts(sx)) } else { ld0 });
                let out_nm = xa_air_v_param_name(out_d0);
                let out_ty = xa_air_v_dst_type(out_d0);
                let stm = xa_air_blk_term(sblk);
                let stas = xa_air_term_args(stm);
                let idx2_op = head(xa_air_v_op_arg2(nth(1, stas)));
                let btm = xa_air_blk_term(bblk);
                let btas = xa_air_term_args(btm);
                let ffnm = xa_air_opt_loop_fresh_blk("_r9lf_f_", fnm, 0, bi, HashMap::new());
                let sonm = xa_air_opt_loop_fresh_blk("_r9lf_s_", fnm, 0, bi, map_put(HashMap::new(), ffnm, true));
                let vf = xa_air_opt_loop_fresh_blk("_r9lv_f_", "", 0, vt, HashMap::new());
                let tk1 = map_put(HashMap::new(), vf, true);
                let vs = xa_air_opt_loop_fresh_blk("_r9lv_s_", "", 0, vt, tk1);
                let tk2 = map_put(tk1, vs, true);
                let xf = (if al_truthy(&(has_sx)) { xa_air_opt_loop_fresh_blk("_r9lx_f_", "", 0, vt, tk2) } else { vf });
                let tk3 = (if al_truthy(&(has_sx)) { map_put(tk2, xf, true) } else { tk2 });
                let xs = (if al_truthy(&(has_sx)) { xa_air_opt_loop_fresh_blk("_r9lx_s_", "", 0, vt, tk3) } else { vs });
                let ldf = xa_air_mk_inst(
                    vec![vec![vf, vty0]],
                    "l.loadx",
                    vec![nth(0, las), nth(1, las), idx_op, nth(3, las), nth(4, las)],
                    None,
                    xa_air_inst_src(ld),
                    xa_air_inst_attrs(ld)
                );
                let lds = xa_air_mk_inst(
                    vec![vec![vs, vty0]],
                    "l.loadx",
                    vec![nth(0, las), nth(1, las), idx2_op, nth(3, las), nth(4, las)],
                    None,
                    xa_air_inst_src(ld),
                    xa_air_inst_attrs(ld)
                );
                let ff_is = if al_truthy(&(has_sx)) {
                    vec![
                        ldf,
                        xa_air_mk_inst(
                            vec![vec![xf, out_ty]],
                            xa_air_inst_op(sx),
                            vec![nth(0, xa_air_inst_args(sx)), vec![sym("var"), vf]],
                            None,
                            xa_air_inst_src(sx),
                            xa_air_inst_attrs(sx)
                        )
                    ]
                } else {
                    vec![ldf]
                };
                let so_is = if al_truthy(&(has_sx)) {
                    vec![
                        lds,
                        xa_air_mk_inst(
                            vec![vec![xs, out_ty]],
                            xa_air_inst_op(sx),
                            vec![nth(0, xa_air_inst_args(sx)), vec![sym("var"), vs]],
                            None,
                            xa_air_inst_src(sx),
                            xa_air_inst_attrs(sx)
                        )
                    ]
                } else {
                    vec![lds]
                };
                let nbtm = xa_air_mk_term(
                    "br",
                    vec![nth(0, btas), vec![sym("blk-ref"), ffnm, None], nth(2, btas)],
                    xa_air_term_src(btm),
                    xa_air_term_attrs(btm)
                );
                let nstm = xa_air_mk_term(
                    "br",
                    vec![nth(0, stas), vec![sym("blk-ref"), sonm, None], nth(2, stas)],
                    xa_air_term_src(stm),
                    xa_air_term_attrs(stm)
                );
                let nbblk = xa_air_mk_blk(
                    b,
                    xa_air_blk_name(bblk),
                    xa_air_blk_params(bblk),
                    xa_air_blk_insts(bblk),
                    nbtm,
                    xa_air_blk_attrs(bblk)
                );
                let nsblk = xa_air_mk_blk(
                    nb,
                    xa_air_blk_name(sblk),
                    xa_air_blk_params(sblk),
                    xa_air_blk_insts(sblk),
                    nstm,
                    xa_air_blk_attrs(sblk)
                );
                let drop_k = (if al_truthy(&(has_sx)) { 2 } else { 1 });
                let nfiv = xa_air_list_to_vec(reverse(xa_air_opt_gvn_prefix(fiv, drop_k, fiv.len(), None)));
                let nfblk = xa_air_mk_blk(
                    fi,
                    xa_air_blk_name(fblk),
                    vec![vec![out_nm, out_ty, None]],
                    nfiv,
                    xa_air_blk_term(fblk),
                    xa_air_blk_attrs(fblk)
                );
                let ffblk = xa_air_mk_blk(
                    si,
                    ffnm,
                    None,
                    xa_air_list_to_vec(ff_is),
                    xa_air_mk_term(
                        "jump",
                        vec![vec![sym("blk-ref"), fnm, vec![vec![sym("var"), xf]]]],
                        xa_air_inst_src(ld),
                        None
                    ),
                    None
                );
                let soblk = xa_air_mk_blk(
                    al_wrap((nb + 1)),
                    sonm,
                    None,
                    xa_air_list_to_vec(so_is),
                    xa_air_mk_term(
                        "jump",
                        vec![vec![sym("blk-ref"), fnm, vec![vec![sym("var"), xs]]]],
                        xa_air_inst_src(ld),
                        None
                    ),
                    xa_air_blk_attrs(sblk)
                );
                let eds = map_put(map_put(map_put(HashMap::new(), b, nbblk), fi, nfblk), si, ffblk);
                let b1 = xa_air_r2_apply_edits(blks, 0, nb, eds, None);
                let b2 = xa_air_list_to_vec(xa_append_fast(reverse(xa_air_opt_gvn_prefix(b1, 0, nb, None)), vec![nsblk, soblk]));
                xa_air_r9lf_rounds(xa_air_opt_rebuild_fn(fn_, b2), al_wrap((rem - 1)))
            }
        }
    }
}

pub fn xa_air_opt_r9_loadx_fast_fn(fn_: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) {
        fn_
    } else {
        xa_air_r9lf_rounds(fn_, 64)
    }
}

// local
fn xa_air_r9al_esc_ops(ops: Val, skip0: Val, m: Val) -> Val {
    if ops.is_none() {
        m
    } else {
        let a = head(ops);
        let tg = xa_air_v_op_tag(a);
        if al_truthy(&(skip0)) {
            xa_air_r9al_esc_ops(tail(ops), None, m)
        } else if al_eq(tg, sym("imm-sym")) {
            let s = xa_air_v_op_arg1(a).to_string();
            let pt = xa_air_wproof_partner(s);
            let m1 = map_put(m, s, true);
            xa_air_r9al_esc_ops(tail(ops), None, (if pt.is_none() { m1 } else { map_put(m1, pt, true) }))
        } else if al_eq(tg, sym("blk-ref")) {
            xa_air_r9al_esc_ops(xa_append_fast(xa_air_v_op_arg2(a), tail(ops)), None, m)
        } else if al_eq(tg, sym("sw-arm")) {
            xa_air_r9al_esc_ops(cons(nth(2, a), tail(ops)), None, m)
        } else {
            xa_air_r9al_esc_ops(tail(ops), None, m)
        }
    }
}

// local
fn xa_air_r9al_esc_iv(iv: Vec<Val>, i: i64, n: i64, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let is_dc = ((op == "call") && (pairp(as_) && al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym"))));
        xa_air_r9al_esc_iv(iv, al_wrap((i + 1)), n, xa_air_r9al_esc_ops(as_, is_dc, m))
    }
}

// local
fn xa_air_r9al_esc_blks(blks: Vec<Val>, b: i64, nb: i64, m: Val) -> Val {
    if (b >= nb) {
        m
    } else {
        let blk = al_vec_ref(blks, b);
        let iv = xa_air_blk_insts(blk);
        let tm = xa_air_blk_term(blk);
        let m1 = xa_air_r9al_esc_iv(iv, 0, iv.len(), m);
        let m2 = if tm.is_none() {
            m1
        } else {
            {
                let top = xa_air_term_op(tm).to_string();
                let tas = xa_air_term_args(tm);
                let is_dt = ((top == "tailcall") && (pairp(tas) && al_eq(xa_air_v_op_tag(head(tas)), sym("imm-sym"))));
                xa_air_r9al_esc_ops(tas, is_dt, m1)
            }
        };
        xa_air_r9al_esc_blks(blks, al_wrap((b + 1)), nb, m2)
    }
}

// local
fn xa_air_r9al_esc_fns(fns: Val, m: Val) -> Val {
    if fns.is_none() {
        m
    } else {
        let fn_ = head(fns);
        let blks = xa_air_fn_blocks(fn_);
        xa_air_r9al_esc_fns(tail(fns), xa_air_r9al_esc_blks(blks, 0, blks.len(), m))
    }
}

/// Extract integer `N` (`0 <= N <= 1048576`) from `(len-is N)` in fact list `fs`, else `-1`.
// local
fn xa_air_r9al_len_val(fs: Val) -> i64 {
    if fs.is_none() {
        -1
    } else if (pairp(head(fs)) &&
        (head(head(fs)).to_string() == "len-is") &&
        pairp(tail(head(fs))) &&
        al_truthy(&(xa_air_s3_fixnum_p(nth(1, head(fs))))) &&
        (nth(1, head(fs)) >= 0) &&
        (nth(1, head(fs)) <= 1048576)) {
        nth(1, head(fs))
    } else {
        xa_air_r9al_len_val(tail(fs))
    }
}

// local
fn xa_air_r9al_merge(acc_m: Val, cnm: String, lv: i64) -> Val {
    let old = acc_m.get(cnm);
    if old.is_none() {
        map_put(acc_m, cnm, (if (lv >= 0) { lv } else { -2 }))
    } else if (old < 0) {
        acc_m
    } else if (old == lv) {
        acc_m
    } else {
        map_put(acc_m, cnm, -2)
    }
}

// local
fn xa_air_r9al_scan_call(caller: String, p0nm: String, as_: Val, vt: Val, acc_m: Val) -> Val {
    if (as_.is_none() || (!(al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")))) || tail(as_).is_none()) {
        acc_m
    } else {
        let cnm = xa_air_v_op_arg1(head(as_)).to_string();
        let a0 = nth(1, as_);
        if ((cnm == caller) && al_eq(xa_air_v_op_tag(a0), sym("var")) && (xa_air_v_op_arg1(a0) == p0nm)) {
            acc_m
        } else {
            let lv = if al_eq(xa_air_v_op_tag(a0), sym("var")) {
                xa_air_r9al_len_val(xa_air_v_val_facts(xa_air_v_op_arg1(a0), vt))
            } else {
                -1
            };
            xa_air_r9al_merge(acc_m, cnm, lv)
        }
    }
}

// local
fn xa_air_r9al_scan_iv(iv: Vec<Val>, i: i64, n: i64, caller: String, p0nm: String, vt: Val, acc_m: Val) -> Val {
    if (i >= n) {
        acc_m
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        xa_air_r9al_scan_iv(iv, al_wrap((i + 1)), n, caller, p0nm, vt, if (op == "call") {
            xa_air_r9al_scan_call(caller, p0nm, xa_air_inst_args(ins), vt, acc_m)
        } else {
            acc_m
        })
    }
}

// local
fn xa_air_r9al_scan_blks(blks: Vec<Val>, b: i64, nb: i64, caller: String, p0nm: String, vt: Val, acc_m: Val) -> Val {
    if (b >= nb) {
        acc_m
    } else {
        let blk = al_vec_ref(blks, b);
        let iv = xa_air_blk_insts(blk);
        let tm = xa_air_blk_term(blk);
        let m1 = xa_air_r9al_scan_iv(iv, 0, iv.len(), caller, p0nm, vt, acc_m);
        let m2 = if ((!tm.is_none()) && (xa_air_term_op(tm).to_string() == "tailcall")) {
            xa_air_r9al_scan_call(caller, p0nm, xa_air_term_args(tm), vt, m1)
        } else {
            m1
        };
        xa_air_r9al_scan_blks(blks, al_wrap((b + 1)), nb, caller, p0nm, vt, m2)
    }
}

// local
fn xa_air_r9al_scan_fns(fns: Val, dead_m: Val, acc_m: Val) -> Val {
    if fns.is_none() {
        acc_m
    } else {
        let fn_ = head(fns);
        let nm = xa_air_fn_name(fn_).to_string();
        if dead_m.contains_key(nm) {
            xa_air_r9al_scan_fns(tail(fns), dead_m, acc_m)
        } else {
            let ps = xa_air_fn_params(fn_);
            let p0nm = (if pairp(ps) { xa_air_v_param_name(head(ps)) } else { "" });
            let blks = xa_air_fn_blocks(fn_);
            xa_air_r9al_scan_fns(tail(fns), dead_m, xa_air_r9al_scan_blks(blks, 0, blks.len(), nm, p0nm, xa_air_fn_valtbl(fn_), acc_m))
        }
    }
}

/// Eligible callee: `__pwf` twin in `ptw-m` (`xa-air-r3-ptw-twins-map` maps `<base>__pwf -> t` ONLY for
/// verifier-backed `mod-local`/`closed-world` non-`entry` non-`ffi-export` twins) OR `private`/`mod-local`/`closed-world`
/// non-`entry` non-`ffi-export`, NOT escaped, param 0 has typed-vec `kind` fact and no existing `len-is` fact, and `b0`
/// has 0 incoming CFG edges (`pc[0] <= 2`) or param 0 is unchanged across every backedge to `b0`.
// local
fn xa_air_r9al_apply_fn(fn_: Val, lv: i64) -> Val {
    let blks = xa_air_fn_blocks(fn_);
    let nb = blks.len();
    let ps = xa_air_fn_params(fn_);
    if ((nb < 1) || ps.is_none()) {
        fn_
    } else {
        let p0 = head(ps);
        let p0fs = xa_air_v_param_facts(p0);
        let b0 = blks[0];
        let b0ps = xa_air_blk_params(b0);
        if (b0ps.is_none() || (!(xa_air_v_param_name(head(b0ps)) == xa_air_v_param_name(p0)))) {
            fn_
        } else {
            let pc = xa_air_opt_l_dp_pred_counts(blks, 0, nb, xa_air_fn_blkidx(fn_), HashMap::new());
            let it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, HashMap::new());
            let b0nm = xa_air_blk_name(b0).to_string();
            let p0nm = xa_air_v_param_name(p0);
            if (it.contains_key(b0nm) ||
                (({
                        let c = pc.get(0);
                        if c.is_none() {
                            0
                        } else {
                            c
                        }
                    } > 2) &&
                    (!(al_truthy(&(xa_air_r5ua_param_alias_of(blks, 0, nb, b0nm, 0, p0nm, p0nm))))))) {
                fn_
            } else {
                let lf = vec!["len-is", lv];
                let np0 = vec![p0nm, xa_air_v_param_type(p0), cons(lf, p0fs)];
                let nps = cons(np0, tail(ps));
                let nb0p0 = vec![p0nm, xa_air_v_param_type(head(b0ps)), cons(lf, xa_air_v_param_facts(head(b0ps)))];
                let nb0 = xa_air_mk_blk(
                    0,
                    b0nm,
                    cons(nb0p0, tail(b0ps)),
                    xa_air_blk_insts(b0),
                    xa_air_blk_term(b0),
                    xa_air_blk_attrs(b0)
                );
                let nblks = xa_air_r2_apply_edits(blks, 0, nb, map_put(HashMap::new(), 0, nb0), None);
                let nf0 = xa_air_mk_fn(
                    xa_air_fn_name(fn_),
                    nps,
                    xa_air_fn_rets(fn_),
                    xa_air_fn_effects(fn_),
                    xa_air_fn_caps(fn_),
                    nblks,
                    HashMap::new(),
                    None,
                    HashMap::new(),
                    xa_air_fn_attrs(fn_)
                );
                let nf1 = xa_air_opt_rebuild_fn(nf0, nblks);
                xa_air_opt_l_cfg_dce(xa_air_opt_r5_stride_bce_fn(xa_air_opt_r6_vec_len_opt_fn(nf1)))
            }
        }
    }
}

// local
fn xa_air_r9al_vis_ok_p(at: Val, pwf_m: Val, nm: String) -> Val {
    if (!(al_truthy(&(xa_air_v_has_attr_p(at, "entry"))))) {
        if (!(al_truthy(&(xa_air_v_has_attr_p(at, "ffi-export"))))) {
            if (!(al_truthy(&(xa_air_v_has_attr_p(at, "wproof-body"))))) {
                if (!(al_truthy(&(xa_air_v_has_attr_p(at, "isr"))))) {
                    if (!(al_truthy(&(xa_air_v_has_attr_p(at, "no-tc"))))) {
                        if (!(al_truthy(&(xa_air_v_has_attr_p(at, "noguard"))))) {
                            if pwf_m.contains_key(nm) {
                                true
                            } else {
                                al_or(
                                    xa_air_v_has_attr_p(at, "private"),
                                    || al_or(xa_air_v_has_attr_p(at, "mod-local"), || xa_air_v_has_attr_p(at, "closed-world"))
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
}

// local
fn xa_air_r9al_map_fns(fns: Val, pwf_m: Val, esc_m: Val, len_m: Val, acc: Val, chg: Val) -> Val {
    if fns.is_none() {
        cons((if al_truthy(&(chg)) { reverse(acc) } else { fns }), chg)
    } else {
        let fn_ = head(fns);
        let nm = xa_air_fn_name(fn_).to_string();
        let lv = len_m.get(nm);
        let ps = xa_air_fn_params(fn_);
        let ok = if (!lv.is_none()) {
            if (lv >= 0) {
                if (!esc_m.contains_key(nm)) {
                    if (!(nm == "main")) {
                        if al_truthy(&(xa_air_opt_loop_enabled_p(fn_))) {
                            if al_truthy(&(xa_air_r9al_vis_ok_p(xa_air_fn_attrs(fn_), pwf_m, nm))) {
                                if pairp(ps) {
                                    if (xa_air_v_param_type(head(ps)).to_string() == "val") {
                                        {
                                            let pfs = xa_air_v_param_facts(head(ps));
                                            ((xa_air_r9al_len_val(pfs) < 0) && (!xa_air_r6m_kind_fact(pfs).is_none()))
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
        let nfn = (if al_truthy(&(ok)) { xa_air_r9al_apply_fn(fn_, lv) } else { fn_ });
        xa_air_r9al_map_fns(tail(fns), pwf_m, esc_m, len_m, cons(nfn, acc), (if al_truthy(&(chg)) { chg } else { (!(al_eq(nfn, fn_))) }))
    }
}

// local
fn xa_air_r9al_rounds(fns: Val, pwf_m: Val, esc_m: Val, dead_m: Val, rem: i64) -> Val {
    if (rem <= 0) {
        fns
    } else {
        let len_m = xa_air_r9al_scan_fns(fns, dead_m, HashMap::new());
        if (len_m.len() == 0) {
            fns
        } else {
            let r = xa_air_r9al_map_fns(fns, pwf_m, esc_m, len_m, None, None);
            if (!al_truthy(&(tail(r)))) {
                fns
            } else {
                xa_air_r9al_rounds(head(r), pwf_m, esc_m, dead_m, al_wrap((rem - 1)))
            }
        }
    }
}

// local
fn xa_air_r9al_dead_priv(fns: Val, pwf_m: Val, ref_m: Val, dead_m: Val) -> Val {
    if fns.is_none() {
        dead_m
    } else {
        let fn_ = head(fns);
        let nm = xa_air_fn_name(fn_).to_string();
        let d1 = if ((!dead_m.contains_key(nm)) &&
                (!ref_m.contains_key(nm)) &&
                (!(nm == "main")) &&
                al_truthy(&(xa_air_r9al_vis_ok_p(xa_air_fn_attrs(fn_), pwf_m, nm)))) {
            map_put(dead_m, nm, true)
        } else {
            dead_m
        };
        xa_air_r9al_dead_priv(tail(fns), pwf_m, ref_m, d1)
    }
}

/// Propagate uniform `(len-is N)` to non-escaped module-local callees, seeding escapes/refs from `mod-data`.
pub fn xa_air_opt_r9_prop_arg_len_fns_data(fns: Val, ptw_m: Val, dead_m: Val, mod_data: Val) -> Val {
    let dref = if mod_data.is_none() {
        HashMap::new()
    } else {
        xa_air_ipa2_scan_data(mod_data, HashMap::new())
    };
    let esc_m = xa_air_r9al_esc_fns(fns, dref);
    let dead2 = xa_air_r9al_dead_priv(fns, ptw_m, xa_air_r7m_ref_fns(fns, dref), dead_m);
    xa_air_r9al_rounds(fns, ptw_m, esc_m, dead2, 4)
}

/// Legacy 3-arg wrapper forwarding `nil` `mod-data` for callers without module data payloads.
pub fn xa_air_opt_r9_prop_arg_len_fns(fns: Val, ptw_m: Val, dead_m: Val) -> Val {
    xa_air_opt_r9_prop_arg_len_fns_data(fns, ptw_m, dead_m, None)
}

/// Collect dead uncalled PTW wrapper names, seeding live references from `mod-data`.
pub fn xa_air_r7m_dead_ptw_map_data(fns: Val, ptw_m: Val, mod_data: Val) -> Val {
    if (ptw_m.len() == 0) {
        HashMap::new()
    } else {
        let wr_m = xa_air_r7m_ptw_wrappers(map_keys(ptw_m), ptw_m, HashMap::new());
        let dref = if mod_data.is_none() {
            HashMap::new()
        } else {
            xa_air_ipa2_scan_data(mod_data, HashMap::new())
        };
        let ref_m = xa_air_r7m_ref_fns(fns, dref);
        xa_air_r7m_dead_wrappers(fns, wr_m, ref_m, HashMap::new())
    }
}

/// Legacy 2-arg wrapper forwarding `nil` `mod-data`.
pub fn xa_air_r7m_dead_ptw_map(fns: Val, ptw_m: Val) -> Val {
    xa_air_r7m_dead_ptw_map_data(fns, ptw_m, None)
}

/// Module-wide R5/R9/R10 post-pass pipeline honoring `mod-data` symbol escapes and references.
pub fn xa_air_opt_r5_post_mod_data(fns: Val, mod_data: Val) -> Val {
    let dref = if mod_data.is_none() {
        HashMap::new()
    } else {
        xa_air_ipa2_scan_data(mod_data, HashMap::new())
    };
    let ptw_m0 = xa_air_r3_ptw_twins_map(fns);
    let fns0 = xa_air_opt_r16_inl_leaf_pwf_fns(fns, ptw_m0);
    let ptw_m = (if al_eq(fns0, fns) { ptw_m0 } else { xa_air_r3_ptw_twins_map(fns0) });
    let bad0 = tail(xa_air_r3lp_scan_c_fns(fns0, HashMap::new(), dref));
    let lp_m = xa_air_r18lp_collect(fns0, ptw_m, bad0, HashMap::new(), 8);
    let dead_m = xa_air_r7m_dead_ptw_map_data(fns0, ptw_m, mod_data);
    let f1a = if (lp_m.len() == 0) {
        fns0
    } else {
        xa_air_r6m_rounds_data(fns0, ptw_m, lp_m, dead_m, dref, 4)
    };
    let ptw_1 = (if al_eq(f1a, fns0) { ptw_m } else { xa_air_r3_ptw_twins_map(f1a) });
    let f1 = xa_air_opt_r16_inl_leaf_pwf_fns(f1a, ptw_1);
    let f2 = xa_air_opt_r18_prop_arg_len_fns_data(
        f1,
        (if al_eq(f1, f1a) { ptw_1 } else { xa_air_r3_ptw_twins_map(f1) }),
        lp_m,
        dead_m,
        mod_data
    );
    xa_air_opt_r18_post_r10_len_data(
        xa_air_opt_r10_post_mod_fns(xa_air_opt_r17_ret_param_fns(f2), None),
        mod_data
    )
}

/// Legacy 1-arg wrapper forwarding `nil` `mod-data`.
pub fn xa_air_opt_r5_post_mod(fns: Val) -> Val {
    xa_air_opt_r5_post_mod_data(fns, None)
}

/// Map `v -> u` for every `v = (l.fix.word x)` (`tag0`) where `x = (l.shl u 3)` and `u` has `sw-m[u] <= 36`.
// local
fn xa_air_r10fm_scan_shl_iv(iv: Vec<Val>, i: i64, n: i64, sw_m: Val, sm: Val) -> Val {
    if (i >= n) {
        sm
    } else {
        let ins = al_vec_ref(iv, i);
        let d = xa_air_r4_one_dst(ins);
        let as_ = xa_air_inst_args(ins);
        if ((!d.is_none()) &&
            (xa_air_inst_op(ins).to_string() == "l.shl") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == 3)) {
            let u = xa_air_v_op_arg1(nth(0, as_));
            let wu = sw_m.get(u);
            xa_air_r10fm_scan_shl_iv(iv, al_wrap((i + 1)), n, sw_m, (if ((!wu.is_none()) && (wu > 0) && (wu <= 36)) { map_put(sm, d, u) } else { sm }))
        } else {
            xa_air_r10fm_scan_shl_iv(iv, al_wrap((i + 1)), n, sw_m, sm)
        }
    }
}

// local
fn xa_air_r10fm_scan_shl_blks(blks: Vec<Val>, b: i64, nb: i64, sw_m: Val, sm: Val) -> Val {
    if (b >= nb) {
        sm
    } else {
        let iv = xa_air_blk_insts(al_vec_ref(blks, b));
        xa_air_r10fm_scan_shl_blks(blks, al_wrap((b + 1)), nb, sw_m, xa_air_r10fm_scan_shl_iv(iv, 0, iv.len(), sw_m, sm))
    }
}

/// Map `v -> u` for every `v = (l.fix.word x)` (`tag0`) where `x = (l.shl u 3)` and `u` has `sw-m[u] <= 36`,
/// AND also map `v -> (imm K)` for every `v = (h.const (i K))` with `K` in signed `i32` (`[-2^31, 2^31-1]`).
// local
fn xa_air_r10fm_scan_fw_iv(iv: Vec<Val>, i: i64, n: i64, shl_m: Val, fm: Val) -> Val {
    if (i >= n) {
        fm
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let d = xa_air_r4_one_dst(ins);
        let as_ = xa_air_inst_args(ins);
        if ((!d.is_none()) &&
            (op == "l.fix.word") &&
            (xa_list_len(as_) == 1) &&
            al_eq(xa_air_v_op_tag(head(as_)), sym("var")) &&
            al_truthy(&(xa_air_opt_kd_attr_true_p(xa_air_inst_attrs(ins), "tag0"))) &&
            shl_m.contains_key(xa_air_v_op_arg1(head(as_)))) {
            xa_air_r10fm_scan_fw_iv(iv, al_wrap((i + 1)), n, shl_m, map_put(fm, d, vec![sym("var"), shl_m.get(xa_air_v_op_arg1(head(as_)))]))
        } else if ((!d.is_none()) &&
            (op == "h.const") &&
            (xa_list_len(as_) == 1) &&
            al_eq(xa_air_v_op_tag(head(as_)), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(head(as_))))) &&
            (xa_air_v_op_arg1(head(as_)) >= -2147483648) &&
            (xa_air_v_op_arg1(head(as_)) <= 2147483647)) {
            xa_air_r10fm_scan_fw_iv(iv, al_wrap((i + 1)), n, shl_m, map_put(fm, d, vec![sym("imm-i"), xa_air_v_op_arg1(head(as_))]))
        } else {
            xa_air_r10fm_scan_fw_iv(iv, al_wrap((i + 1)), n, shl_m, fm)
        }
    }
}

// local
fn xa_air_r10fm_scan_fw_blks(blks: Vec<Val>, b: i64, nb: i64, shl_m: Val, fm: Val) -> Val {
    if (b >= nb) {
        fm
    } else {
        let iv = xa_air_blk_insts(al_vec_ref(blks, b));
        xa_air_r10fm_scan_fw_blks(blks, al_wrap((b + 1)), nb, shl_m, xa_air_r10fm_scan_fw_iv(iv, 0, iv.len(), shl_m, fm))
    }
}

// local
fn xa_air_r10fm_check_ref(ref_: Val, mnm: String, pidx: i64, fw_m: Val, cnt: i64) -> Val {
    if (!(al_eq(xa_air_v_op_tag(ref_), sym("blk-ref")) && (xa_air_v_op_arg1(ref_).to_string() == mnm))) {
        cnt
    } else {
        let as_ = xa_air_v_op_arg2(ref_);
        if (pidx >= xa_list_len(as_)) {
            -1
        } else {
            let a = nth(pidx, as_);
            if (al_eq(xa_air_v_op_tag(a), sym("var")) && fw_m.contains_key(xa_air_v_op_arg1(a))) {
                al_wrap((cnt + 1))
            } else {
                -1
            }
        }
    }
}

// local
fn xa_air_r10fm_check_edges(blks: Vec<Val>, b: i64, nb: i64, mb: i64, mnm: String, pidx: i64, fw_m: Val, cnt: i64) -> Val {
    if (cnt < 0) {
        -1
    } else if (b >= nb) {
        cnt
    } else {
        let tm = xa_air_blk_term(al_vec_ref(blks, b));
        if tm.is_none() {
            xa_air_r10fm_check_edges(blks, al_wrap((b + 1)), nb, mb, mnm, pidx, fw_m, cnt)
        } else {
            let top = xa_air_term_op(tm).to_string();
            let tas = xa_air_term_args(tm);
            if ((top == "jump") && (xa_list_len(tas) == 1)) {
                let r0 = nth(0, tas);
                let hits = (al_eq(xa_air_v_op_tag(r0), sym("blk-ref")) && (xa_air_v_op_arg1(r0).to_string() == mnm));
                if (al_truthy(&(hits)) && (b == mb)) {
                    -1
                } else {
                    xa_air_r10fm_check_edges(blks, al_wrap((b + 1)), nb, mb, mnm, pidx, fw_m, xa_air_r10fm_check_ref(r0, mnm, pidx, fw_m, cnt))
                }
            } else if ((top == "br") && (xa_list_len(tas) == 3)) {
                let r1 = nth(1, tas);
                let r2 = nth(2, tas);
                let h1 = (al_eq(xa_air_v_op_tag(r1), sym("blk-ref")) && (xa_air_v_op_arg1(r1).to_string() == mnm));
                let h2 = (al_eq(xa_air_v_op_tag(r2), sym("blk-ref")) && (xa_air_v_op_arg1(r2).to_string() == mnm));
                if ((al_truthy(&(h1)) || al_truthy(&(h2))) && (b == mb)) {
                    -1
                } else {
                    let c1 = xa_air_r10fm_check_ref(r1, mnm, pidx, fw_m, cnt);
                    let c2 = (if (c1 < 0) { -1 } else { xa_air_r10fm_check_ref(r2, mnm, pidx, fw_m, c1) });
                    xa_air_r10fm_check_edges(blks, al_wrap((b + 1)), nb, mb, mnm, pidx, fw_m, c2)
                }
            } else {
                if al_truthy(&(xa_air_r9um_refs_blk_p(tas, mnm))) {
                    -1
                } else {
                    xa_air_r10fm_check_edges(blks, al_wrap((b + 1)), nb, mb, mnm, pidx, fw_m, cnt)
                }
            }
        }
    }
}

/// Check whether `pnm` has at least one facts-clean `(l.val.bits pnm)` use, and whether any OTHER use exists!
/// Returns `(cons has-vb has-other)`.
// local
fn xa_air_r10fm_uses_iv(fn_: Val, blks: Vec<Val>, iv: Vec<Val>, i: i64, n: i64, pnm: String, hvb: Val, hot: Val) -> Val {
    if (i >= n) {
        cons(hvb, hot)
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let d = xa_air_r4_one_dst(ins);
        if ((!d.is_none()) &&
            (op == "l.val.bits") &&
            (xa_list_len(as_) == 1) &&
            al_eq(xa_air_v_op_tag(head(as_)), sym("var")) &&
            (xa_air_v_op_arg1(head(as_)) == pnm) &&
            xa_air_inst_facts(ins).is_none() &&
            al_truthy(&(xa_air_r2u_facts_clean_p(fn_, blks, map_put(HashMap::new(), d, true))))) {
            xa_air_r10fm_uses_iv(fn_, blks, iv, al_wrap((i + 1)), n, pnm, true, hot)
        } else {
            let u = (xa_air_r4_collect_vars_ops(as_, HashMap::new())).contains_key(pnm);
            xa_air_r10fm_uses_iv(fn_, blks, iv, al_wrap((i + 1)), n, pnm, hvb, (if al_truthy(&(hot)) { hot } else { u }))
        }
    }
}

// local
fn xa_air_r10fm_uses_blks(fn_: Val, blks: Vec<Val>, b: i64, nb: i64, pnm: String, hvb: Val, hot: Val) -> Val {
    if (b >= nb) {
        cons(hvb, hot)
    } else {
        let blk = al_vec_ref(blks, b);
        let iv = xa_air_blk_insts(blk);
        let tm = xa_air_blk_term(blk);
        let r = xa_air_r10fm_uses_iv(fn_, blks, iv, 0, iv.len(), pnm, hvb, hot);
        let tu = if tm.is_none() {
            None
        } else {
            (xa_air_r4_collect_vars_ops(xa_air_term_args(tm), HashMap::new())).contains_key(pnm)
        };
        xa_air_r10fm_uses_blks(fn_, blks, al_wrap((b + 1)), nb, pnm, head(r), al_or(tail(r), || tu))
    }
}

// local
fn xa_air_r10fm_find_ps(fn_: Val, blks: Vec<Val>, nb: i64, mb: i64, mnm: String, ps: Val, pidx: i64, fw_m: Val) -> Val {
    if ps.is_none() {
        None
    } else {
        let p = head(ps);
        let pnm = xa_air_v_param_name(p);
        if ((xa_air_v_param_type(p).to_string() == "val") &&
            xa_air_v_param_facts(p).is_none() &&
            al_truthy(&(xa_air_r2u_facts_clean_p(fn_, blks, map_put(HashMap::new(), pnm, true)))) &&
            (xa_air_r10fm_check_edges(blks, 0, nb, mb, mnm, pidx, fw_m, 0) >= 2)) {
            let ur = xa_air_r10fm_uses_blks(fn_, blks, 0, nb, pnm, None, None);
            if al_truthy(&(head(ur))) {
                vec![mb, mnm, pidx, pnm, tail(ur)]
            } else {
                xa_air_r10fm_find_ps(fn_, blks, nb, mb, mnm, tail(ps), al_wrap((pidx + 1)), fw_m)
            }
        } else {
            xa_air_r10fm_find_ps(fn_, blks, nb, mb, mnm, tail(ps), al_wrap((pidx + 1)), fw_m)
        }
    }
}

// local
fn xa_air_r10fm_find(fn_: Val, blks: Vec<Val>, b: i64, nb: i64, pc: Val, it: Val, fw_m: Val) -> Val {
    if (b >= nb) {
        None
    } else {
        let blk = al_vec_ref(blks, b);
        let bnm = xa_air_blk_name(blk).to_string();
        let at = xa_air_blk_attrs(blk);
        let ps = xa_air_blk_params(blk);
        let k = {
            let c = pc.get(b);
            if c.is_none() {
                0
            } else {
                c
            }
        };
        if (ps.is_none() ||
            (k < 2) ||
            al_truthy(&(xa_air_v_has_attr_p(at, "loop-header"))) ||
            al_truthy(&(xa_air_v_has_attr_p(at, "handler"))) ||
            it.contains_key(bnm)) {
            xa_air_r10fm_find(fn_, blks, al_wrap((b + 1)), nb, pc, it, fw_m)
        } else {
            let hit = xa_air_r10fm_find_ps(fn_, blks, nb, b, bnm, ps, 0, fw_m);
            if (!hit.is_none()) {
                hit
            } else {
                xa_air_r10fm_find(fn_, blks, al_wrap((b + 1)), nb, pc, it, fw_m)
            }
        }
    }
}

// local
fn xa_air_r10fm_rw_ref(ref_: Val, mnm: String, pidx: i64, fw_m: Val) -> Val {
    if (!(al_eq(xa_air_v_op_tag(ref_), sym("blk-ref")) && (xa_air_v_op_arg1(ref_).to_string() == mnm))) {
        ref_
    } else {
        let as_ = xa_air_v_op_arg2(ref_);
        let v = xa_air_v_op_arg1(nth(pidx, as_));
        vec![sym("blk-ref"), xa_air_v_op_arg1(ref_), xa_air_r9um_set_nth(as_, pidx, fw_m.get(v), 0, None)]
    }
}

// local
fn xa_air_r10fm_rw_vb_iv(fn_: Val, blks: Vec<Val>, iv: Vec<Val>, i: i64, n: i64, pnm: String, psh: String, sub_m: Val, acc: Val) -> Val {
    if (i >= n) {
        cons(xa_air_list_to_vec(reverse(acc)), sub_m)
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let d = xa_air_r4_one_dst(ins);
        if ((!d.is_none()) &&
            (op == "l.val.bits") &&
            (xa_list_len(as_) == 1) &&
            al_eq(xa_air_v_op_tag(head(as_)), sym("var")) &&
            (xa_air_v_op_arg1(head(as_)) == pnm) &&
            xa_air_inst_facts(ins).is_none() &&
            al_truthy(&(xa_air_r2u_facts_clean_p(fn_, blks, map_put(HashMap::new(), d, true))))) {
            xa_air_r10fm_rw_vb_iv(fn_, blks, iv, al_wrap((i + 1)), n, pnm, psh, map_put(sub_m, d, vec![sym("var"), psh]), acc)
        } else {
            xa_air_r10fm_rw_vb_iv(fn_, blks, iv, al_wrap((i + 1)), n, pnm, psh, sub_m, cons(ins, acc))
        }
    }
}

// local
fn xa_air_r10fm_rw_blks(fn_: Val, blks: Vec<Val>, b: i64, nb: i64, mb: i64, mnm: String, pidx: i64, pnm: String, pu: String, psh: String, need_fw: Val, fw_m: Val, sub_m: Val, acc: Val) -> Val {
    if (b >= nb) {
        cons(xa_air_list_to_vec(reverse(acc)), sub_m)
    } else {
        let blk = al_vec_ref(blks, b);
        let iv0 = xa_air_blk_insts(blk);
        let vr = xa_air_r10fm_rw_vb_iv(fn_, blks, iv0, 0, iv0.len(), pnm, psh, sub_m, None);
        let iv1 = head(vr);
        let sub1 = tail(vr);
        let nps = if (b == mb) {
            xa_air_r9um_set_nth(xa_air_blk_params(blk), pidx, vec![pu, "i64"], 0, None)
        } else {
            xa_air_blk_params(blk)
        };
        let iv2 = if (!(b == mb)) {
            iv1
        } else {
            {
                let sh_i = xa_air_mk_inst(
                    vec![vec![psh, "i64"]],
                    "l.shl",
                    vec![vec![sym("var"), pu], vec![sym("imm-i"), 3]],
                    None,
                    None,
                    None
                );
                let hdr = if al_truthy(&(need_fw)) {
                    vec![
                        sh_i,
                        xa_air_mk_inst(
                            vec![vec![pnm, "val"]],
                            "l.fix.word",
                            vec![vec![sym("var"), psh]],
                            None,
                            None,
                            vec![vec!["tag0", true]]
                        )
                    ]
                } else {
                    vec![sh_i]
                };
                xa_air_list_to_vec(xa_append_fast(hdr, reverse(xa_air_opt_gvn_prefix(iv1, 0, iv1.len(), None))))
            }
        };
        let tm0 = xa_air_blk_term(blk);
        let tm1 = if tm0.is_none() {
            None
        } else {
            {
                let top = xa_air_term_op(tm0).to_string();
                let tas = xa_air_term_args(tm0);
                if ((top == "jump") && (xa_list_len(tas) == 1)) {
                    xa_air_mk_term(
                        top,
                        vec![xa_air_r10fm_rw_ref(nth(0, tas), mnm, pidx, fw_m)],
                        xa_air_term_src(tm0),
                        xa_air_term_attrs(tm0)
                    )
                } else if ((top == "br") && (xa_list_len(tas) == 3)) {
                    xa_air_mk_term(
                        top,
                        vec![
                            nth(0, tas),
                            xa_air_r10fm_rw_ref(nth(1, tas), mnm, pidx, fw_m),
                            xa_air_r10fm_rw_ref(nth(2, tas), mnm, pidx, fw_m)
                        ],
                        xa_air_term_src(tm0),
                        xa_air_term_attrs(tm0)
                    )
                } else {
                    tm0
                }
            }
        };
        xa_air_r10fm_rw_blks(fn_, blks, al_wrap((b + 1)), nb, mb, mnm, pidx, pnm, pu, psh, need_fw, fw_m, sub1, cons(xa_air_mk_blk(b, xa_air_blk_name(blk), nps, iv2, tm1, xa_air_blk_attrs(blk)), acc))
    }
}

// local
fn xa_air_r10fm_rounds(fn_: Val, rem: i64, chg: Val) -> Val {
    if (rem <= 0) {
        cons(fn_, chg)
    } else {
        let blks = xa_air_fn_blocks(fn_);
        let nb = blks.len();
        if ((nb < 3) || (!(al_truthy(&(xa_air_r4_no_reg_p(blks, 0, nb)))))) {
            cons(fn_, chg)
        } else {
            let bi = xa_air_fn_blkidx(fn_);
            let vt = xa_air_fn_valtbl(fn_);
            let pri = xa_air_opt_blks_pri(blks, bi);
            let rpo = nth(1, pri);
            if (!(xa_list_len(rpo) == nb)) {
                cons(fn_, chg)
            } else {
                let pc = xa_air_opt_l_dp_pred_counts(blks, 0, nb, bi, HashMap::new());
                let it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, HashMap::new());
                let sw_m = nth(
                    0,
                    xa_air_r5ua_scan_rpo(rpo, blks, vt, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new())
                );
                let i32f_m = xa_air_r11ss_collect_i32f(blks, 0, nb, HashMap::new());
                let i32_m = head(xa_air_r11ss_fix(blks, nb, it, vt, i32f_m, HashMap::new(), HashMap::new(), 4));
                let sw2 = xa_air_r12fs_i32_to_sw(map_keys(i32_m), sw_m);
                let shl_m = xa_air_r10fm_scan_shl_blks(blks, 0, nb, sw2, HashMap::new());
                let fw_m = if (shl_m.len() == 0) {
                    HashMap::new()
                } else {
                    xa_air_r10fm_scan_fw_blks(blks, 0, nb, shl_m, HashMap::new())
                };
                let hit = (if (fw_m.len() == 0) { None } else { xa_air_r10fm_find(fn_, blks, 1, nb, pc, it, fw_m) });
                if hit.is_none() {
                    cons(fn_, chg)
                } else {
                    let pu = xa_air_opt_loop_fresh_blk("_r10fm_u_", "", 0, vt, HashMap::new());
                    let psh = xa_air_opt_loop_fresh_blk("_r10fm_s_", "", 0, vt, map_put(HashMap::new(), pu, true));
                    let rr = xa_air_r10fm_rw_blks(fn_, blks, 0, nb, nth(0, hit), nth(1, hit), nth(2, hit), nth(3, hit), pu, psh, nth(4, hit), fw_m, HashMap::new(), None);
                    let b1 = head(rr);
                    let sub_m = tail(rr);
                    let b2 = (if (sub_m.len() == 0) { b1 } else { xa_air_r5_sub_blks(b1, 0, nb, sub_m, None) });
                    let f1 = xa_air_opt_l_cfg_dce(xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn_, b2)));
                    xa_air_r10fm_rounds(f1, al_wrap((rem - 1)), true)
                }
            }
        }
    }
}

pub fn xa_air_opt_r10_unbox_fix_mparam_fn(fn_: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) {
        fn_
    } else {
        let r = xa_air_r10fm_rounds(fn_, 8, None);
        if (!al_truthy(&(tail(r)))) {
            fn_
        } else {
            xa_air_opt_l_cfg_dce(xa_air_opt_r5_cast_addr_fn(xa_air_opt_r4_i32_sar3_fn(xa_air_opt_r5_untag_affine_fn(head(r)))))
        }
    }
}

// local
fn xa_air_r10tu_ult_iv(iv: Vec<Val>, i: i64, n: i64, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        let ins = al_vec_ref(iv, i);
        let d = xa_air_r4_one_dst(ins);
        let as_ = xa_air_inst_args(ins);
        xa_air_r10tu_ult_iv(iv, al_wrap((i + 1)), n, if ((!d.is_none()) && (xa_air_inst_op(ins).to_string() == "l.ult") && (xa_list_len(as_) == 2)) {
            map_put(m, d, as_)
        } else {
            m
        })
    }
}

// local
fn xa_air_r10tu_ult_blks(blks: Vec<Val>, b: i64, nb: i64, m: Val) -> Val {
    if (b >= nb) {
        m
    } else {
        let iv = xa_air_blk_insts(al_vec_ref(blks, b));
        xa_air_r10tu_ult_blks(blks, al_wrap((b + 1)), nb, xa_air_r10tu_ult_iv(iv, 0, iv.len(), m))
    }
}

/// True when none of `ps` parameter names appear in `frefs`.
// local
fn xa_air_r10tu_ps_fclean_p(ps: Val, frefs: Val) -> Val {
    if ps.is_none() {
        true
    } else if frefs.contains_key(xa_air_v_param_name(head(ps))) {
        None
    } else {
        xa_air_r10tu_ps_fclean_p(tail(ps), frefs)
    }
}

/// True when none of instruction destinations in `iv[i..n)` appear in `frefs`.
// local
fn xa_air_r10tu_iv_fclean_p(iv: Vec<Val>, i: i64, n: i64, frefs: Val) -> Val {
    if (i >= n) {
        true
    } else {
        let d = xa_air_r4_one_dst(al_vec_ref(iv, i));
        if ((!d.is_none()) && frefs.contains_key(d)) {
            None
        } else {
            xa_air_r10tu_iv_fclean_p(iv, al_wrap((i + 1)), n, frefs)
        }
    }
}

/// If block `ti` has `0` params, `pc[ti] == 1`, not handler/inst-tgt, and contains ONLY `c2 = (l.ult a0 a1)`
/// (`uc[c2] == 1`, facts-clean, exact same `(a0, a1)` as `ult-as`) followed by `(br c2 refT refF)`, return `refT` else `nil`.
// local
fn xa_air_r10tu_match_recheck(blks: Vec<Val>, ti: i64, pc: Val, it: Val, uc_m: Val, frefs: Val, ult_as: Val) -> Val {
    if ((ti <= 0) || (!(pc.get(ti) == 1))) {
        None
    } else {
        let blk = al_vec_ref(blks, ti);
        let bnm = xa_air_blk_name(blk).to_string();
        let at = xa_air_blk_attrs(blk);
        let iv = xa_air_blk_insts(blk);
        let tm = xa_air_blk_term(blk);
        if (pairp(xa_air_blk_params(blk)) ||
            (!(iv.len() == 1)) ||
            tm.is_none() ||
            al_truthy(&(xa_air_v_has_attr_p(at, "handler"))) ||
            it.contains_key(bnm) ||
            (!(xa_air_term_op(tm).to_string() == "br")) ||
            (!(xa_list_len(xa_air_term_args(tm)) == 3))) {
            None
        } else {
            let ins = iv[0];
            let d = xa_air_r4_one_dst(ins);
            let tas = xa_air_term_args(tm);
            if ((!d.is_none()) &&
                (uc_m.get(d) == 1) &&
                (!frefs.contains_key(d)) &&
                (xa_air_inst_op(ins).to_string() == "l.ult") &&
                (xa_air_inst_args(ins) == ult_as) &&
                al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) &&
                (xa_air_v_op_arg1(nth(0, tas)) == d) &&
                al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) &&
                (xa_air_v_op_arg2(nth(1, tas))).is_none()) {
                nth(1, tas)
            } else {
                None
            }
        }
    }
}

// local
fn xa_air_r10tu_find(blks: Vec<Val>, b: i64, nb: i64, bi: Val, pc: Val, it: Val, ext_m: Val, def_m: Val, uc_m: Val, frefs: Val) -> Val {
    if (b >= nb) {
        None
    } else {
        let blk = al_vec_ref(blks, b);
        let at = xa_air_blk_attrs(blk);
        let tm = xa_air_blk_term(blk);
        if (tm.is_none() ||
            al_truthy(&(xa_air_v_has_attr_p(at, "cold"))) ||
            al_truthy(&(xa_air_v_has_attr_p(at, "pwf-cold"))) ||
            (!(xa_air_term_op(tm).to_string() == "br")) ||
            (!(xa_list_len(xa_air_term_args(tm)) == 3))) {
            xa_air_r10tu_find(blks, al_wrap((b + 1)), nb, bi, pc, it, ext_m, def_m, uc_m, frefs)
        } else {
            let tas = xa_air_term_args(tm);
            let c0 = nth(0, tas);
            let rh = nth(1, tas);
            let rs = nth(2, tas);
            let uas = (if al_eq(xa_air_v_op_tag(c0), sym("var")) { def_m.get(xa_air_v_op_arg1(c0)) } else { None });
            let hi = if ((!uas.is_none()) &&
                    al_eq(xa_air_v_op_tag(rh), sym("blk-ref")) &&
                    xa_air_v_op_arg2(rh).is_none() &&
                    ((!(al_eq(xa_air_v_op_tag(rs), sym("blk-ref")))) ||
                        (!(xa_air_v_op_arg1(rh).to_string() == xa_air_v_op_arg1(rs).to_string())))) {
                bi.get(xa_air_v_op_arg1(rh).to_string())
            } else {
                None
            };
            if (hi.is_none() || (hi <= 0) || (hi == b) || (!(pc.get(hi) == 1))) {
                xa_air_r10tu_find(blks, al_wrap((b + 1)), nb, bi, pc, it, ext_m, def_m, uc_m, frefs)
            } else {
                let hblk = al_vec_ref(blks, hi);
                let hat = xa_air_blk_attrs(hblk);
                let htm = xa_air_blk_term(hblk);
                let hnm = xa_air_blk_name(hblk).to_string();
                let mref = if ((!htm.is_none()) &&
                        (!(al_truthy(&(xa_air_v_has_attr_p(hat, "cold"))))) &&
                        (!(al_truthy(&(xa_air_v_has_attr_p(hat, "handler"))))) &&
                        (!it.contains_key(hnm)) &&
                        (xa_air_term_op(htm).to_string() == "jump") &&
                        (xa_list_len(xa_air_term_args(htm)) == 1) &&
                        al_eq(xa_air_v_op_tag(head(xa_air_term_args(htm))), sym("blk-ref"))) {
                    head(xa_air_term_args(htm))
                } else {
                    None
                };
                let mi = (if mref.is_none() { None } else { bi.get(xa_air_v_op_arg1(mref).to_string()) });
                if (mi.is_none() || (mi <= 0) || (mi == hi) || (mi == b) || ext_m.contains_key(mi)) {
                    xa_air_r10tu_find(blks, al_wrap((b + 1)), nb, bi, pc, it, ext_m, def_m, uc_m, frefs)
                } else {
                    let mblk = al_vec_ref(blks, mi);
                    let mat = xa_air_blk_attrs(mblk);
                    let miv = xa_air_blk_insts(mblk);
                    let mni = miv.len();
                    let mtm = xa_air_blk_term(mblk);
                    let mnm = xa_air_blk_name(mblk).to_string();
                    let mpv = {
                        let c = pc.get(mi);
                        if c.is_none() {
                            0
                        } else {
                            c
                        }
                    };
                    if ((mpv < 2) ||
                        (mni > 3) ||
                        mtm.is_none() ||
                        it.contains_key(mnm) ||
                        al_truthy(&(xa_air_v_has_attr_p(mat, "cold"))) ||
                        al_truthy(&(xa_air_v_has_attr_p(mat, "handler"))) ||
                        al_truthy(&(xa_air_v_has_attr_p(mat, "loop-header"))) ||
                        al_truthy(&(xa_air_v_has_attr_p(mat, "lv-avx2"))) ||
                        al_truthy(&(xa_air_v_has_attr_p(mat, "lv-wdisp"))) ||
                        al_truthy(&(xa_air_v_has_attr_p(mat, "lv-wfh"))) ||
                        (!(xa_list_len(xa_air_blk_params(mblk)) == xa_list_len(xa_air_v_op_arg2(mref)))) ||
                        (!(al_truthy(&(xa_air_r10tu_ps_fclean_p(xa_air_blk_params(mblk), frefs))))) ||
                        (!(al_truthy(&(xa_air_r10tu_iv_fclean_p(miv, 0, mni, frefs))))) ||
                        (!(al_truthy(&(xa_air_r9td_insts_ok_p(miv, 0, mni))))) ||
                        (!(xa_air_term_op(mtm).to_string() == "br")) ||
                        (!(xa_list_len(xa_air_term_args(mtm)) == 3))) {
                        xa_air_r10tu_find(blks, al_wrap((b + 1)), nb, bi, pc, it, ext_m, def_m, uc_m, frefs)
                    } else {
                        let mtas = xa_air_term_args(mtm);
                        let rt = nth(1, mtas);
                        let rf = nth(2, mtas);
                        let ti = if (al_eq(xa_air_v_op_tag(rt), sym("blk-ref")) && xa_air_v_op_arg2(rt).is_none()) {
                            bi.get(xa_air_v_op_arg1(rt).to_string())
                        } else {
                            -1
                        };
                        let fi = if (al_eq(xa_air_v_op_tag(rf), sym("blk-ref")) && xa_air_v_op_arg2(rf).is_none()) {
                            bi.get(xa_air_v_op_arg1(rf).to_string())
                        } else {
                            -1
                        };
                        let t2 = (if (ti > 0) { xa_air_r10tu_match_recheck(blks, ti, pc, it, uc_m, frefs, uas) } else { None });
                        let f2 = if (t2.is_none() && (fi > 0)) {
                            xa_air_r10tu_match_recheck(blks, fi, pc, it, uc_m, frefs, uas)
                        } else {
                            None
                        };
                        if (!t2.is_none()) {
                            vec![hi, mi, xa_air_v_op_arg2(mref), true, t2]
                        } else if (!f2.is_none()) {
                            vec![hi, mi, xa_air_v_op_arg2(mref), None, f2]
                        } else {
                            xa_air_r10tu_find(blks, al_wrap((b + 1)), nb, bi, pc, it, ext_m, def_m, uc_m, frefs)
                        }
                    }
                }
            }
        }
    }
}

// local
fn xa_air_r10tu_rounds(fn_: Val, rem: i64) -> Val {
    if (rem <= 0) {
        fn_
    } else {
        let blks = xa_air_fn_blocks(fn_);
        let nb = blks.len();
        if ((nb < 4) || (!(al_truthy(&(xa_air_r4_no_reg_p(blks, 0, nb)))))) {
            fn_
        } else {
            let bi = xa_air_fn_blkidx(fn_);
            let vt = xa_air_fn_valtbl(fn_);
            let pc = xa_air_opt_l_dp_pred_counts(blks, 0, nb, bi, HashMap::new());
            let it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, HashMap::new());
            let db_m = xa_air_r5ca_def_blks(blks, 0, nb, HashMap::new());
            let ext_m = xa_air_r9td_ext_blks(blks, 0, nb, db_m, HashMap::new());
            let def_m = xa_air_r10tu_ult_blks(blks, 0, nb, HashMap::new());
            let uc_m = xa_air_r5_uc_blks(blks, 0, nb, HashMap::new());
            let frefs = xa_air_uiv_fact_refs(
                fn_,
                blks,
                0,
                nb,
                xa_air_dbp_mark_pfacts(xa_air_fn_params(fn_), HashMap::new())
            );
            let hit = xa_air_r10tu_find(blks, 0, nb, bi, pc, it, ext_m, def_m, uc_m, frefs);
            if hit.is_none() {
                fn_
            } else {
                let hi = nth(0, hit);
                let mi = nth(1, hit);
                let margs = nth(2, hit);
                let is_t = nth(3, hit);
                let nref = nth(4, hit);
                let hblk = al_vec_ref(blks, hi);
                let mblk = al_vec_ref(blks, mi);
                let hiv = xa_air_blk_insts(hblk);
                let miv = xa_air_blk_insts(mblk);
                let mtm = xa_air_blk_term(mblk);
                let sub0 = xa_air_r9td_bind_ps(xa_air_blk_params(mblk), margs, HashMap::new());
                let cl = xa_air_r9td_clone_iv(miv, 0, miv.len(), concat("_r10tu_", hi.to_string(), "_"), sub0, vt, HashMap::new(), None);
                let sub1 = nth(1, cl);
                let mtas = xa_air_opt_subst_ops(xa_air_term_args(mtm), sub1, None);
                let nref1 = head(xa_air_opt_subst_ops(vec![nref], sub1, None));
                let ntas = if al_truthy(&(is_t)) {
                    vec![nth(0, mtas), nref1, nth(2, mtas)]
                } else {
                    vec![nth(0, mtas), nth(1, mtas), nref1]
                };
                let ntm = xa_air_mk_term("br", ntas, xa_air_term_src(mtm), xa_air_term_attrs(mtm));
                let niv = xa_air_list_to_vec(xa_append_fast(reverse(xa_air_opt_gvn_prefix(hiv, 0, hiv.len(), None)), nth(0, cl)));
                let nhblk = xa_air_mk_blk(hi, xa_air_blk_name(hblk), xa_air_blk_params(hblk), niv, ntm, xa_air_blk_attrs(hblk));
                let b1 = xa_air_r2_apply_edits(blks, 0, nb, map_put(HashMap::new(), hi, nhblk), None);
                let f1 = xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn_, b1));
                xa_air_r10tu_rounds(f1, al_wrap((rem - 1)))
            }
        }
    }
}

pub fn xa_air_opt_r10_thread_hot_ult_fn(fn_: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) {
        fn_
    } else {
        xa_air_r10tu_rounds(fn_, 6)
    }
}

// local
fn xa_air_r10se_find_inst(iv: Vec<Val>, i: i64, n: i64, uc_m: Val, frefs: Val, cond_nm: Val, t_vs: Val, f_vs: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let d = xa_air_r4_one_dst(ins);
        if ((!d.is_none()) &&
            xa_air_inst_facts(ins).is_none() &&
            (uc_m.get(d) == 1) &&
            (!frefs.contains_key(d)) &&
            ((op == "l.shl") || (op == "l.add") || (op == "l.sub")) &&
            (xa_air_v_dst_type(head(xa_air_inst_dsts(ins))).to_string() == "i64") &&
            (!(d == cond_nm))) {
            let in_t = t_vs.contains_key(d);
            let in_f = f_vs.contains_key(d);
            if (al_truthy(&(in_t)) && (!al_truthy(&(in_f)))) {
                vec![i, d, true]
            } else if (al_truthy(&(in_f)) && (!al_truthy(&(in_t)))) {
                vec![i, d, None]
            } else {
                xa_air_r10se_find_inst(iv, al_wrap((i + 1)), n, uc_m, frefs, cond_nm, t_vs, f_vs)
            }
        } else {
            xa_air_r10se_find_inst(iv, al_wrap((i + 1)), n, uc_m, frefs, cond_nm, t_vs, f_vs)
        }
    }
}

/// True when block `b` has at least one non-cold predecessor (so we never split cold-only blocks into hot code!).
// local
fn xa_air_r10se_has_hot_pred_p(blks: Vec<Val>, p: i64, nb: i64, bnm: String) -> Val {
    if (p >= nb) {
        None
    } else {
        let blk = al_vec_ref(blks, p);
        let at = xa_air_blk_attrs(blk);
        let tm = xa_air_blk_term(blk);
        if ((!tm.is_none()) &&
            (!(al_truthy(&(xa_air_v_has_attr_p(at, "cold"))))) &&
            (!(al_truthy(&(xa_air_v_has_attr_p(at, "pwf-cold"))))) &&
            al_truthy(&(xa_air_r9um_refs_blk_p(xa_air_term_args(tm), bnm)))) {
            true
        } else {
            xa_air_r10se_has_hot_pred_p(blks, al_wrap((p + 1)), nb, bnm)
        }
    }
}

// local
fn xa_air_r10se_find(blks: Vec<Val>, b: i64, nb: i64, bi: Val, uc_m: Val, frefs: Val) -> Val {
    if (b >= nb) {
        None
    } else {
        let blk = al_vec_ref(blks, b);
        let at = xa_air_blk_attrs(blk);
        let tm = xa_air_blk_term(blk);
        let bnm = xa_air_blk_name(blk).to_string();
        if (tm.is_none() ||
            al_truthy(&(xa_air_v_has_attr_p(at, "cold"))) ||
            al_truthy(&(xa_air_v_has_attr_p(at, "pwf-cold"))) ||
            ((b > 0) && (!(al_truthy(&(xa_air_r10se_has_hot_pred_p(blks, 0, nb, bnm)))))) ||
            (!(xa_air_term_op(tm).to_string() == "br")) ||
            (!(xa_list_len(xa_air_term_args(tm)) == 3))) {
            xa_air_r10se_find(blks, al_wrap((b + 1)), nb, bi, uc_m, frefs)
        } else {
            let tas = xa_air_term_args(tm);
            let c0 = nth(0, tas);
            let rt = nth(1, tas);
            let rf = nth(2, tas);
            if ((!(al_eq(xa_air_v_op_tag(rt), sym("blk-ref")))) ||
                (!(al_eq(xa_air_v_op_tag(rf), sym("blk-ref")))) ||
                (xa_air_v_op_arg1(rt).to_string() == xa_air_v_op_arg1(rf).to_string())) {
                xa_air_r10se_find(blks, al_wrap((b + 1)), nb, bi, uc_m, frefs)
            } else {
                let cnm = (if al_eq(xa_air_v_op_tag(c0), sym("var")) { xa_air_v_op_arg1(c0) } else { "" });
                let tvs = xa_air_r4_collect_vars_ops(xa_air_v_op_arg2(rt), HashMap::new());
                let fvs = xa_air_r4_collect_vars_ops(xa_air_v_op_arg2(rf), HashMap::new());
                let iv = xa_air_blk_insts(blk);
                let ih = xa_air_r10se_find_inst(iv, 0, iv.len(), uc_m, frefs, cnm, tvs, fvs);
                if ih.is_none() {
                    xa_air_r10se_find(blks, al_wrap((b + 1)), nb, bi, uc_m, frefs)
                } else {
                    let is_t = nth(2, ih);
                    let tgt_nm = (xa_air_v_op_arg1((if al_truthy(&(is_t)) { rt } else { rf }))).to_string();
                    let ti = bi.get(tgt_nm);
                    if ((!ti.is_none()) &&
                        al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blks, ti)), "loop-header")))) {
                        vec![b, nth(0, ih), is_t]
                    } else {
                        xa_air_r10se_find(blks, al_wrap((b + 1)), nb, bi, uc_m, frefs)
                    }
                }
            }
        }
    }
}

// local
fn xa_air_r10se_ins_after(blks: Vec<Val>, i: i64, nb: i64, at: i64, nb1: Val, nb2: Val, acc: Val) -> Val {
    if (i >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else if (i == at) {
        xa_air_r10se_ins_after(blks, al_wrap((i + 1)), nb, at, nb1, nb2, cons(nb2, cons(nb1, acc)))
    } else {
        xa_air_r10se_ins_after(blks, al_wrap((i + 1)), nb, at, nb1, nb2, cons(al_vec_ref(blks, i), acc))
    }
}

// local
fn xa_air_r10se_drop_i(iv: Vec<Val>, i: i64, n: i64, di: i64, acc: Val) -> Val {
    if (i >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        xa_air_r10se_drop_i(iv, al_wrap((i + 1)), n, di, (if (i == di) { acc } else { cons(al_vec_ref(iv, i), acc) }))
    }
}

// local
fn xa_air_r10se_rounds(fn_: Val, rem: i64) -> Val {
    if (rem <= 0) {
        fn_
    } else {
        let blks = xa_air_fn_blocks(fn_);
        let nb = blks.len();
        if ((nb < 2) || (!(al_truthy(&(xa_air_r4_no_reg_p(blks, 0, nb)))))) {
            fn_
        } else {
            let bi = xa_air_fn_blkidx(fn_);
            let uc_m = xa_air_r5_uc_blks(blks, 0, nb, HashMap::new());
            let frefs = xa_air_uiv_fact_refs(
                fn_,
                blks,
                0,
                nb,
                xa_air_dbp_mark_pfacts(xa_air_fn_params(fn_), HashMap::new())
            );
            let hit = xa_air_r10se_find(blks, 0, nb, bi, uc_m, frefs);
            if hit.is_none() {
                fn_
            } else {
                let b = nth(0, hit);
                let di = nth(1, hit);
                let is_t = nth(2, hit);
                let blk = al_vec_ref(blks, b);
                let iv = xa_air_blk_insts(blk);
                let tm = xa_air_blk_term(blk);
                let tas = xa_air_term_args(tm);
                let sins = al_vec_ref(iv, di);
                let enm = xa_air_opt_loop_fresh_blk("_r10se_", b.to_string(), 0, bi, HashMap::new());
                let eref = vec![sym("blk-ref"), enm, None];
                let tref = (if al_truthy(&(is_t)) { nth(1, tas) } else { nth(2, tas) });
                let ntas = if al_truthy(&(is_t)) {
                    vec![nth(0, tas), eref, nth(2, tas)]
                } else {
                    vec![nth(0, tas), nth(1, tas), eref]
                };
                let nb1 = xa_air_mk_blk(
                    b,
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    xa_air_r10se_drop_i(iv, 0, iv.len(), di, None),
                    xa_air_mk_term("br", ntas, xa_air_term_src(tm), xa_air_term_attrs(tm)),
                    xa_air_blk_attrs(blk)
                );
                let nb2 = xa_air_mk_blk(
                    -1,
                    enm,
                    None,
                    xa_air_list_to_vec(vec![sins]),
                    xa_air_mk_term("jump", vec![tref], xa_air_term_src(tm), None),
                    None
                );
                let b1 = xa_air_r10se_ins_after(blks, 0, nb, b, nb1, nb2, None);
                xa_air_r10se_rounds(xa_air_opt_rebuild_fn(fn_, b1), al_wrap((rem - 1)))
            }
        }
    }
}

pub fn xa_air_opt_r10_sink_edge_alu_fn(fn_: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) {
        fn_
    } else {
        xa_air_r10se_rounds(fn_, 4)
    }
}

// local
fn xa_air_r11uc_cmp_op_p(op: String) -> Val {
    (
        (op == "l.eq") ||
        ((op == "l.ne") || ((op == "l.lt") || ((op == "l.le") || ((op == "l.gt") || (op == "l.ge")))))
    )
}

/// Collect entry-block `b0` params carrying `(fix)` that are unchanged across every backedge to `b0` (or `pc[0] <= 2`).
// local
fn xa_air_r11uc_inv_fix_ps(ps: Val, idx: i64, blks: Vec<Val>, nb: i64, b0nm: String, b0_np: Val, m: Val) -> Val {
    if ps.is_none() {
        m
    } else {
        let p = head(ps);
        let pnm = xa_air_v_param_name(p);
        let ok = if (xa_air_v_param_type(p).to_string() == "val") {
            if (xa_list_len(p) >= 3) {
                if al_truthy(&(xa_air_r5sb_has_fix_p(nth(2, p)))) {
                    if al_truthy(&(b0_np)) {
                        b0_np
                    } else {
                        xa_air_r5ua_param_alias_of(blks, 0, nb, b0nm, idx, pnm, pnm)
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
        xa_air_r11uc_inv_fix_ps(tail(ps), al_wrap((idx + 1)), blks, nb, b0nm, b0_np, (if al_truthy(&(ok)) { map_put(m, pnm, true) } else { m }))
    }
}

/// Scan `iv` for `i64` `d = (l.shl x 3)` (`x` also `i64` with `sw[x] <= 56`) -> `sh3-m[d] = x`,
/// and `d = (l.val.bits p)` (`p` in `inv-m`) -> `vb-m[d] = p`.
// local
fn xa_air_r11uc_scan_iv(iv: Vec<Val>, i: i64, n: i64, vt: Val, sw_m: Val, inv_m: Val, sh3_m: Val, vb_m: Val) -> Val {
    if (i >= n) {
        cons(sh3_m, vb_m)
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let d = xa_air_r4_one_dst(ins);
        if ((!d.is_none()) &&
            (op == "l.shl") &&
            (xa_list_len(as_) == 2) &&
            (xa_air_v_dst_type(head(xa_air_inst_dsts(ins))).to_string() == "i64") &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            ((xa_air_v_op_type(nth(0, as_), vt)).to_string() == "i64") &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == 3)) {
            let x = xa_air_v_op_arg1(nth(0, as_));
            let wx = sw_m.get(x);
            xa_air_r11uc_scan_iv(iv, al_wrap((i + 1)), n, vt, sw_m, inv_m, (if ((!wx.is_none()) && (wx > 0) && (wx <= 56)) { map_put(sh3_m, d, x) } else { sh3_m }), vb_m)
        } else if ((!d.is_none()) &&
            (op == "l.val.bits") &&
            (xa_list_len(as_) == 1) &&
            (xa_air_v_dst_type(head(xa_air_inst_dsts(ins))).to_string() == "i64") &&
            al_eq(xa_air_v_op_tag(head(as_)), sym("var")) &&
            inv_m.contains_key(xa_air_v_op_arg1(head(as_)))) {
            xa_air_r11uc_scan_iv(iv, al_wrap((i + 1)), n, vt, sw_m, inv_m, sh3_m, map_put(vb_m, d, xa_air_v_op_arg1(head(as_))))
        } else {
            xa_air_r11uc_scan_iv(iv, al_wrap((i + 1)), n, vt, sw_m, inv_m, sh3_m, vb_m)
        }
    }
}

// local
fn xa_air_r11uc_scan_blks(blks: Vec<Val>, b: i64, nb: i64, vt: Val, sw_m: Val, inv_m: Val, sh3_m: Val, vb_m: Val) -> Val {
    if (b >= nb) {
        cons(sh3_m, vb_m)
    } else {
        let iv = xa_air_blk_insts(al_vec_ref(blks, b));
        let r = xa_air_r11uc_scan_iv(iv, 0, iv.len(), vt, sw_m, inv_m, sh3_m, vb_m);
        xa_air_r11uc_scan_blks(blks, al_wrap((b + 1)), nb, vt, sw_m, inv_m, head(r), tail(r))
    }
}

/// Reuse any existing `(l.sar (l.val.bits p) 3)` already in `b0`, storing `(cons s3-var def-idx)` so uses in `b0`
/// only reuse it strictly after `def-idx` (guaranteeing SSA dominance in `b0` and across all `b >= 1`!).
// local
fn xa_air_r11uc_b0_exist(iv: Vec<Val>, i: i64, n: i64, inv_m: Val, vb0_m: Val, ex_m: Val) -> Val {
    if (i >= n) {
        ex_m
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let d = xa_air_r4_one_dst(ins);
        if ((!d.is_none()) &&
            (op == "l.val.bits") &&
            (xa_list_len(as_) == 1) &&
            al_eq(xa_air_v_op_tag(head(as_)), sym("var")) &&
            inv_m.contains_key(xa_air_v_op_arg1(head(as_)))) {
            xa_air_r11uc_b0_exist(iv, al_wrap((i + 1)), n, inv_m, map_put(vb0_m, d, xa_air_v_op_arg1(head(as_))), ex_m)
        } else if ((!d.is_none()) &&
            (op == "l.sar") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            vb0_m.contains_key(xa_air_v_op_arg1(nth(0, as_))) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == 3)) {
            let p = vb0_m.get(xa_air_v_op_arg1(nth(0, as_)));
            xa_air_r11uc_b0_exist(iv, al_wrap((i + 1)), n, inv_m, vb0_m, (if ex_m.contains_key(p) { ex_m } else { map_put(ex_m, p, cons(d, i)) }))
        } else {
            xa_air_r11uc_b0_exist(iv, al_wrap((i + 1)), n, inv_m, vb0_m, ex_m)
        }
    }
}

// local
fn xa_air_r11uc_get_s3(p: String, b: i64, cur_i: i64, ex_m: Val, hoist_m: Val, vt: Val, tk: Val) -> Val {
    let ex = ex_m.get(p);
    if ((!ex.is_none()) && ((b > 0) || (tail(ex) < cur_i))) {
        vec![head(ex), hoist_m, tk]
    } else if hoist_m.contains_key(p) {
        vec![nth(1, hoist_m.get(p)), hoist_m, tk]
    } else {
        let hv = xa_air_opt_loop_fresh_blk("_r11cb_", "", tk.len(), vt, tk);
        let tk1 = map_put(tk, hv, true);
        let hs = xa_air_opt_loop_fresh_blk("_r11cs_", "", tk1.len(), vt, tk1);
        let tk2 = map_put(tk1, hs, true);
        vec![hs, map_put(hoist_m, p, vec![hv, hs]), tk2]
    }
}

// local
fn xa_air_r11uc_rw_iv(iv: Vec<Val>, i: i64, n: i64, b: i64, pe0: i64, sh3_m: Val, vb_m: Val, ex_m: Val, hoist_m: Val, vt: Val, tk: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        vec![(if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { iv }), hoist_m, tk, chg]
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let d = xa_air_r4_one_dst(ins);
        if (!((!d.is_none()) &&
            xa_air_inst_facts(ins).is_none() &&
            al_truthy(&(xa_air_r11uc_cmp_op_p(op))) &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")))) {
            xa_air_r11uc_rw_iv(iv, al_wrap((i + 1)), n, b, pe0, sh3_m, vb_m, ex_m, hoist_m, vt, tk, cons(ins, acc), chg)
        } else {
            let v0 = xa_air_v_op_arg1(nth(0, as_));
            let v1 = xa_air_v_op_arg1(nth(1, as_));
            let hoist_ok = ((b > 0) || (i >= pe0));
            if (sh3_m.contains_key(v0) && sh3_m.contains_key(v1)) {
                let ni = xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    op,
                    vec![vec![sym("var"), sh3_m.get(v0)], vec![sym("var"), sh3_m.get(v1)]],
                    None,
                    xa_air_inst_src(ins),
                    None
                );
                xa_air_r11uc_rw_iv(iv, al_wrap((i + 1)), n, b, pe0, sh3_m, vb_m, ex_m, hoist_m, vt, tk, cons(ni, acc), true)
            } else if (al_truthy(&(hoist_ok)) && sh3_m.contains_key(v0) && vb_m.contains_key(v1)) {
                let sr = xa_air_r11uc_get_s3(vb_m.get(v1), b, i, ex_m, hoist_m, vt, tk);
                let ni = xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    op,
                    vec![vec![sym("var"), sh3_m.get(v0)], vec![sym("var"), nth(0, sr)]],
                    None,
                    xa_air_inst_src(ins),
                    None
                );
                xa_air_r11uc_rw_iv(iv, al_wrap((i + 1)), n, b, pe0, sh3_m, vb_m, ex_m, nth(1, sr), vt, nth(2, sr), cons(ni, acc), true)
            } else if (al_truthy(&(hoist_ok)) && vb_m.contains_key(v0) && sh3_m.contains_key(v1)) {
                let sr = xa_air_r11uc_get_s3(vb_m.get(v0), b, i, ex_m, hoist_m, vt, tk);
                let ni = xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    op,
                    vec![vec![sym("var"), nth(0, sr)], vec![sym("var"), sh3_m.get(v1)]],
                    None,
                    xa_air_inst_src(ins),
                    None
                );
                xa_air_r11uc_rw_iv(iv, al_wrap((i + 1)), n, b, pe0, sh3_m, vb_m, ex_m, nth(1, sr), vt, nth(2, sr), cons(ni, acc), true)
            } else {
                xa_air_r11uc_rw_iv(iv, al_wrap((i + 1)), n, b, pe0, sh3_m, vb_m, ex_m, hoist_m, vt, tk, cons(ins, acc), chg)
            }
        }
    }
}

// local
fn xa_air_r11uc_rw_blks(blks: Vec<Val>, b: i64, nb: i64, pe0: i64, sh3_m: Val, vb_m: Val, ex_m: Val, hoist_m: Val, vt: Val, tk: Val, acc: Val, chg: Val) -> Val {
    if (b >= nb) {
        vec![(if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { blks }), hoist_m, chg]
    } else {
        let blk = al_vec_ref(blks, b);
        let iv = xa_air_blk_insts(blk);
        let r = xa_air_r11uc_rw_iv(iv, 0, iv.len(), b, pe0, sh3_m, vb_m, ex_m, hoist_m, vt, tk, None, None);
        if al_truthy(&(nth(3, r))) {
            xa_air_r11uc_rw_blks(blks, al_wrap((b + 1)), nb, pe0, sh3_m, vb_m, ex_m, nth(1, r), vt, nth(2, r), cons(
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
            xa_air_r11uc_rw_blks(blks, al_wrap((b + 1)), nb, pe0, sh3_m, vb_m, ex_m, nth(1, r), vt, nth(2, r), cons(blk, acc), chg)
        }
    }
}

// local
fn xa_air_r11uc_hoist_is(ks: Val, hoist_m: Val, acc: Val) -> Val {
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
        xa_air_r11uc_hoist_is(tail(ks), hoist_m, cons(i2, cons(i1, acc)))
    }
}

// local
fn xa_air_r11uc_prefix_end(iv: Vec<Val>, i: i64, n: i64) -> Val {
    if (i >= n) {
        i
    } else {
        let op = (xa_air_inst_op(al_vec_ref(iv, i))).to_string();
        if ((op == "h.refine") || (op == "h.arena.enter") || (op == "h.arena.exit")) {
            xa_air_r11uc_prefix_end(iv, al_wrap((i + 1)), n)
        } else {
            i
        }
    }
}

pub fn xa_air_opt_r11_untag_cmp_fn(fn_: Val) -> Val {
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
            if (!(xa_list_len(rpo) == nb)) {
                fn_
            } else {
                let pc = xa_air_opt_l_dp_pred_counts(blks, 0, nb, bi, HashMap::new());
                let b0 = blks[0];
                let b0nm = xa_air_blk_name(b0).to_string();
                let b0_np = ({
                    let c = pc.get(0);
                    if c.is_none() {
                        0
                    } else {
                        c
                    }
                } <= 2);
                let inv_m = if al_truthy(&(b0_np)) {
                    xa_air_r11uc_inv_fix_ps(xa_air_blk_params(b0), 0, blks, nb, b0nm, true, HashMap::new())
                } else {
                    HashMap::new()
                };
                let sw_m = nth(
                    0,
                    xa_air_r5ua_scan_rpo(rpo, blks, vt, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new())
                );
                let sr = xa_air_r11uc_scan_blks(blks, 0, nb, vt, sw_m, inv_m, HashMap::new(), HashMap::new());
                let sh3_m = head(sr);
                let vb_m = tail(sr);
                if (sh3_m.len() == 0) {
                    fn_
                } else {
                    let iv0 = xa_air_blk_insts(b0);
                    let pe0 = xa_air_r11uc_prefix_end(iv0, 0, iv0.len());
                    let ex_m = xa_air_r11uc_b0_exist(iv0, 0, iv0.len(), inv_m, HashMap::new(), HashMap::new());
                    let rr = xa_air_r11uc_rw_blks(blks, 0, nb, pe0, sh3_m, vb_m, ex_m, HashMap::new(), vt, HashMap::new(), None, None);
                    if (!(al_truthy(&(nth(2, rr))))) {
                        fn_
                    } else {
                        let b1 = nth(0, rr);
                        let hm = nth(1, rr);
                        let b2 = if (hm.len() == 0) {
                            b1
                        } else {
                            {
                                let nb0 = b1[0];
                                let niv0 = xa_air_blk_insts(nb0);
                                let pe = xa_air_r11uc_prefix_end(niv0, 0, niv0.len());
                                let his = xa_air_r11uc_hoist_is(map_keys(hm), hm, None);
                                let fiv = xa_air_list_to_vec(
                                    xa_append_fast(
                                        reverse(xa_air_opt_gvn_prefix(niv0, 0, pe, None)),
                                        xa_append_fast(his, reverse(xa_air_opt_gvn_prefix(niv0, pe, niv0.len(), None)))
                                    )
                                );
                                xa_air_r2_apply_edits(
                                    b1,
                                    0,
                                    nb,
                                    map_put(HashMap::new(), 0, xa_air_mk_blk(0, b0nm, xa_air_blk_params(nb0), fiv, xa_air_blk_term(nb0), xa_air_blk_attrs(nb0))),
                                    None
                                )
                            }
                        };
                        xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn_, b2))
                    }
                }
            }
        }
    }
}

// local
fn xa_air_r11ss_i32_op_p(op: Val, i32_m: Val) -> Val {
    let tg = xa_air_v_op_tag(op);
    if al_eq(tg, sym("var")) {
        i32_m.contains_key(xa_air_v_op_arg1(op))
    } else if al_eq(tg, sym("imm-i")) {
        let v = xa_air_v_op_arg1(op);
        if al_truthy(&(xa_air_s3_fixnum_p(v))) {
            ((v >= -2147483648) && (v <= 2147483647))
        } else {
            None
        }
    } else {
        None
    }
}

// local
fn xa_air_r11ss_x8_op_p(op: Val, x8_m: Val) -> Val {
    let tg = xa_air_v_op_tag(op);
    if al_eq(tg, sym("var")) {
        x8_m.contains_key(xa_air_v_op_arg1(op))
    } else if al_eq(tg, sym("imm-i")) {
        let v = xa_air_v_op_arg1(op);
        if al_truthy(&(xa_air_s3_fixnum_p(v))) {
            (((v & 7) == 0) && ((v >= -17179869184) && (v <= 17179869176)))
        } else {
            None
        }
    } else {
        None
    }
}

// local
fn xa_air_r11ss_i32f_param_p(p: Val) -> Val {
    if (xa_air_v_param_type(p).to_string() == "val") {
        (if (xa_list_len(p) >= 3) { xa_air_r11ss_i32f_fs(nth(2, p), None, None) } else { None })
    } else {
        None
    }
}

// local
fn xa_air_r11ss_i32f_fs(fs: Val, hf: Val, hr: Val) -> Val {
    if fs.is_none() {
        (if al_truthy(&(hf)) { hr } else { None })
    } else if (head(fs).to_string() == "fix") {
        xa_air_r11ss_i32f_fs(tail(fs), true, hr)
    } else if (pairp(head(fs)) &&
        (head(head(fs)).to_string() == "range") &&
        (xa_list_len(head(fs)) == 3) &&
        al_truthy(&(xa_air_s3_fixnum_p(nth(1, head(fs))))) &&
        al_truthy(&(xa_air_s3_fixnum_p(nth(2, head(fs))))) &&
        (nth(1, head(fs)) >= -2147483648) &&
        (nth(2, head(fs)) <= 2147483647)) {
        xa_air_r11ss_i32f_fs(tail(fs), hf, true)
    } else {
        xa_air_r11ss_i32f_fs(tail(fs), hf, hr)
    }
}

// local
fn xa_air_r11ss_collect_i32f(blks: Vec<Val>, b: i64, nb: i64, m: Val) -> Val {
    if (b >= nb) {
        m
    } else {
        xa_air_r11ss_collect_i32f(blks, al_wrap((b + 1)), nb, xa_air_r11ss_ci32f_ps(xa_air_blk_params(al_vec_ref(blks, b)), m))
    }
}

// local
fn xa_air_r11ss_ci32f_ps(ps: Val, m: Val) -> Val {
    if ps.is_none() {
        m
    } else {
        let p = head(ps);
        xa_air_r11ss_ci32f_ps(tail(ps), if al_truthy(&(xa_air_r11ss_i32f_param_p(p))) {
            map_put(m, xa_air_v_param_name(p), true)
        } else {
            m
        })
    }
}

// local
fn xa_air_r11ss_scan_iv(iv: Vec<Val>, i: i64, n: i64, vt: Val, i32f_m: Val, i32_m: Val, x8_m: Val, chg: Val) -> Val {
    if (i >= n) {
        vec![i32_m, x8_m, chg]
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let d = xa_air_r4_one_dst(ins);
        if (d.is_none() || (!(xa_air_v_dst_type(head(xa_air_inst_dsts(ins))).to_string() == "i64"))) {
            xa_air_r11ss_scan_iv(iv, al_wrap((i + 1)), n, vt, i32f_m, i32_m, x8_m, chg)
        } else if ((!i32_m.contains_key(d)) &&
            (op == "l.sext") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
            ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "i64") &&
            al_truthy(&({
                let sty = (xa_air_v_op_type(nth(1, as_), vt)).to_string();
                ((sty == "i32") || ((sty == "i16") || ((sty == "i8") || (sty == "b1"))))
            }))) {
            xa_air_r11ss_scan_iv(iv, al_wrap((i + 1)), n, vt, i32f_m, map_put(i32_m, d, true), x8_m, true)
        } else if ((!i32_m.contains_key(d)) &&
            (op == "l.zext") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
            ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "i64") &&
            al_truthy(&({
                let sty = (xa_air_v_op_type(nth(1, as_), vt)).to_string();
                ((sty == "i16") || ((sty == "i8") || (sty == "b1")))
            }))) {
            xa_air_r11ss_scan_iv(iv, al_wrap((i + 1)), n, vt, i32f_m, map_put(i32_m, d, true), x8_m, true)
        } else if ((!i32_m.contains_key(d)) &&
            (op == "l.select") &&
            (xa_list_len(as_) == 3) &&
            al_truthy(&(xa_air_r11ss_i32_op_p(nth(1, as_), i32_m))) &&
            al_truthy(&(xa_air_r11ss_i32_op_p(nth(2, as_), i32_m)))) {
            xa_air_r11ss_scan_iv(iv, al_wrap((i + 1)), n, vt, i32f_m, map_put(i32_m, d, true), x8_m, true)
        } else if ((!i32_m.contains_key(d)) &&
            (op == "l.sar") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            x8_m.contains_key(xa_air_v_op_arg1(nth(0, as_))) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == 3)) {
            xa_air_r11ss_scan_iv(iv, al_wrap((i + 1)), n, vt, i32f_m, map_put(i32_m, d, true), x8_m, true)
        } else if ((!x8_m.contains_key(d)) &&
            (op == "l.val.bits") &&
            (xa_list_len(as_) == 1) &&
            al_eq(xa_air_v_op_tag(head(as_)), sym("var")) &&
            i32f_m.contains_key(xa_air_v_op_arg1(head(as_)))) {
            xa_air_r11ss_scan_iv(iv, al_wrap((i + 1)), n, vt, i32f_m, i32_m, map_put(x8_m, d, true), true)
        } else if ((!x8_m.contains_key(d)) &&
            (op == "l.shl") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            i32_m.contains_key(xa_air_v_op_arg1(nth(0, as_))) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == 3)) {
            xa_air_r11ss_scan_iv(iv, al_wrap((i + 1)), n, vt, i32f_m, i32_m, map_put(x8_m, d, true), true)
        } else {
            xa_air_r11ss_scan_iv(iv, al_wrap((i + 1)), n, vt, i32f_m, i32_m, x8_m, chg)
        }
    }
}

// local
fn xa_air_r11ss_scan_blks(blks: Vec<Val>, b: i64, nb: i64, vt: Val, i32f_m: Val, i32_m: Val, x8_m: Val, chg: Val) -> Val {
    if (b >= nb) {
        vec![i32_m, x8_m, chg]
    } else {
        let iv = xa_air_blk_insts(al_vec_ref(blks, b));
        let r = xa_air_r11ss_scan_iv(iv, 0, iv.len(), vt, i32f_m, i32_m, x8_m, chg);
        xa_air_r11ss_scan_blks(blks, al_wrap((b + 1)), nb, vt, i32f_m, nth(0, r), nth(1, r), nth(2, r))
    }
}

// local
fn xa_air_r11ss_edges_ok(blks: Vec<Val>, b: i64, nb: i64, tnm: String, pi: i64, pn: String, m: Val, is_x8: Val, seen: Val) -> Val {
    if al_eq(seen, sym("bad")) {
        sym("bad")
    } else if (b >= nb) {
        seen
    } else {
        let tm = xa_air_blk_term(al_vec_ref(blks, b));
        if tm.is_none() {
            xa_air_r11ss_edges_ok(blks, al_wrap((b + 1)), nb, tnm, pi, pn, m, is_x8, seen)
        } else {
            let r = xa_air_r11ss_ops_ok(xa_air_term_args(tm), tnm, pi, pn, m, is_x8, seen);
            xa_air_r11ss_edges_ok(blks, al_wrap((b + 1)), nb, tnm, pi, pn, m, is_x8, r)
        }
    }
}

// local
fn xa_air_r11ss_ops_ok(ops: Val, tnm: String, pi: i64, pn: String, m: Val, is_x8: Val, seen: Val) -> Val {
    if (al_eq(seen, sym("bad")) || ops.is_none()) {
        seen
    } else {
        let o = head(ops);
        let tg = xa_air_v_op_tag(o);
        if (al_eq(tg, sym("blk-ref")) && (xa_air_v_op_arg1(o).to_string() == tnm)) {
            let as_ = xa_air_v_op_arg2(o);
            if (pi >= xa_list_len(as_)) {
                sym("bad")
            } else {
                let a = nth(pi, as_);
                if (al_eq(xa_air_v_op_tag(a), sym("var")) && (xa_air_v_op_arg1(a) == pn)) {
                    xa_air_r11ss_ops_ok(tail(ops), tnm, pi, pn, m, is_x8, seen)
                } else if al_truthy(&((if al_truthy(&(is_x8)) { xa_air_r11ss_x8_op_p(a, m) } else { xa_air_r11ss_i32_op_p(a, m) }))) {
                    xa_air_r11ss_ops_ok(tail(ops), tnm, pi, pn, m, is_x8, true)
                } else {
                    sym("bad")
                }
            }
        } else if al_eq(tg, sym("sw-arm")) {
            xa_air_r11ss_ops_ok(cons(nth(2, o), tail(ops)), tnm, pi, pn, m, is_x8, seen)
        } else {
            xa_air_r11ss_ops_ok(tail(ops), tnm, pi, pn, m, is_x8, seen)
        }
    }
}

// local
fn xa_air_r11ss_scan_ps(ps: Val, pi: i64, blks: Vec<Val>, nb: i64, tnm: String, i32_m: Val, x8_m: Val, chg: Val) -> Val {
    if ps.is_none() {
        vec![i32_m, x8_m, chg]
    } else {
        let p = head(ps);
        let pn = xa_air_v_param_name(p);
        if (!(xa_air_v_param_type(p).to_string() == "i64")) {
            xa_air_r11ss_scan_ps(tail(ps), al_wrap((pi + 1)), blks, nb, tnm, i32_m, x8_m, chg)
        } else {
            let ok32 = (
                (!i32_m.contains_key(pn)) &&
                al_eq(xa_air_r11ss_edges_ok(blks, 0, nb, tnm, pi, pn, i32_m, None, None), true)
            );
            let okx8 = (
                (!x8_m.contains_key(pn)) &&
                al_eq(xa_air_r11ss_edges_ok(blks, 0, nb, tnm, pi, pn, x8_m, true, None), true)
            );
            xa_air_r11ss_scan_ps(tail(ps), al_wrap((pi + 1)), blks, nb, tnm, (if al_truthy(&(ok32)) { map_put(i32_m, pn, true) } else { i32_m }), (if al_truthy(&(okx8)) { map_put(x8_m, pn, true) } else { x8_m }), (if al_truthy(&(chg)) { chg } else { (if al_truthy(&(ok32)) { ok32 } else { okx8 }) }))
        }
    }
}

// local
fn xa_air_r11ss_scan_pblks(blks: Vec<Val>, b: i64, nb: i64, it: Val, i32_m: Val, x8_m: Val, chg: Val) -> Val {
    if (b >= nb) {
        vec![i32_m, x8_m, chg]
    } else {
        let blk = al_vec_ref(blks, b);
        let bnm = xa_air_blk_name(blk).to_string();
        if (al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))) || it.contains_key(bnm)) {
            xa_air_r11ss_scan_pblks(blks, al_wrap((b + 1)), nb, it, i32_m, x8_m, chg)
        } else {
            let r = xa_air_r11ss_scan_ps(xa_air_blk_params(blk), 0, blks, nb, bnm, i32_m, x8_m, chg);
            xa_air_r11ss_scan_pblks(blks, al_wrap((b + 1)), nb, it, nth(0, r), nth(1, r), nth(2, r))
        }
    }
}

// local
fn xa_air_r11ss_fix(blks: Vec<Val>, nb: i64, it: Val, vt: Val, i32f_m: Val, i32_m: Val, x8_m: Val, rem: i64) -> Val {
    if (rem <= 0) {
        cons(i32_m, x8_m)
    } else {
        let r1 = xa_air_r11ss_scan_blks(blks, 0, nb, vt, i32f_m, i32_m, x8_m, None);
        let r2 = xa_air_r11ss_scan_pblks(blks, 1, nb, it, nth(0, r1), nth(1, r1), nth(2, r1));
        if al_truthy(&(nth(2, r2))) {
            xa_air_r11ss_fix(blks, nb, it, vt, i32f_m, nth(0, r2), nth(1, r2), al_wrap((rem - 1)))
        } else {
            cons(nth(0, r2), nth(1, r2))
        }
    }
}

// local
fn xa_air_r11ss_collect_maps(blks: Vec<Val>, b: i64, nb: i64, i32_m: Val, m8: Val, tr_m: Val, sr_m: Val) -> Val {
    if (b >= nb) {
        cons(tr_m, sr_m)
    } else {
        let iv = xa_air_blk_insts(al_vec_ref(blks, b));
        let r = xa_air_r11ss_cm_iv(iv, 0, iv.len(), i32_m, m8, tr_m, sr_m);
        xa_air_r11ss_collect_maps(blks, al_wrap((b + 1)), nb, i32_m, m8, head(r), tail(r))
    }
}

// local
fn xa_air_r11ss_cm_iv(iv: Vec<Val>, i: i64, n: i64, i32_m: Val, m8: Val, tr_m: Val, sr_m: Val) -> Val {
    if (i >= n) {
        cons(tr_m, sr_m)
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let d = xa_air_r4_one_dst(ins);
        if ((!d.is_none()) &&
            (op == "l.trunc") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
            ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "i32") &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            i32_m.contains_key(xa_air_v_op_arg1(nth(1, as_)))) {
            xa_air_r11ss_cm_iv(iv, al_wrap((i + 1)), n, i32_m, m8, map_put(tr_m, d, xa_air_v_op_arg1(nth(1, as_))), sr_m)
        } else if ((!d.is_none()) &&
            (op == "l.sar") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            m8.contains_key(xa_air_v_op_arg1(nth(0, as_))) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == 3)) {
            xa_air_r11ss_cm_iv(iv, al_wrap((i + 1)), n, i32_m, m8, tr_m, map_put(sr_m, d, xa_air_v_op_arg1(nth(0, as_))))
        } else {
            xa_air_r11ss_cm_iv(iv, al_wrap((i + 1)), n, i32_m, m8, tr_m, sr_m)
        }
    }
}

/// Collect all rewrite candidates `d -> rep` without deleting yet, transitively resolve chains (`d2 -> d1 -> x`)
/// so NO surviving reference can ever name a deleted instruction, then drop only resolved keys and substitute!
// local
fn xa_air_r11ss_find_iv(fn_: Val, blks: Vec<Val>, iv: Vec<Val>, i: i64, n: i64, tr_m: Val, sr_m: Val, sub_m: Val) -> Val {
    if (i >= n) {
        sub_m
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let d = xa_air_r4_one_dst(ins);
        let rep = (if ((!d.is_none()) &&
            xa_air_inst_facts(ins).is_none() &&
            (op == "l.sext") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
            ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "i64") &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            tr_m.contains_key(xa_air_v_op_arg1(nth(1, as_))) &&
            al_truthy(&(xa_air_r2u_facts_clean_p(fn_, blks, map_put(HashMap::new(), d, true))))) { tr_m.get(xa_air_v_op_arg1(nth(1, as_))) } else { (if ((!d.is_none()) &&
            xa_air_inst_facts(ins).is_none() &&
            (op == "l.shl") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            sr_m.contains_key(xa_air_v_op_arg1(nth(0, as_))) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == 3) &&
            al_truthy(&(xa_air_r2u_facts_clean_p(fn_, blks, map_put(HashMap::new(), d, true))))) { sr_m.get(xa_air_v_op_arg1(nth(0, as_))) } else { None }) });
        xa_air_r11ss_find_iv(fn_, blks, iv, al_wrap((i + 1)), n, tr_m, sr_m, (if ((!rep.is_none()) && (!(rep == d))) { map_put(sub_m, d, rep) } else { sub_m }))
    }
}

// local
fn xa_air_r11ss_find_blks(fn_: Val, blks: Vec<Val>, b: i64, nb: i64, tr_m: Val, sr_m: Val, sub_m: Val) -> Val {
    if (b >= nb) {
        sub_m
    } else {
        let iv = xa_air_blk_insts(al_vec_ref(blks, b));
        xa_air_r11ss_find_blks(fn_, blks, al_wrap((b + 1)), nb, tr_m, sr_m, xa_air_r11ss_find_iv(fn_, blks, iv, 0, iv.len(), tr_m, sr_m, sub_m))
    }
}

// local
fn xa_air_r11ss_chase(v: Val, raw_m: Val, fuel: i64) -> Val {
    if (fuel <= 0) {
        None
    } else if raw_m.contains_key(v) {
        xa_air_r11ss_chase(raw_m.get(v), raw_m, al_wrap((fuel - 1)))
    } else {
        v
    }
}

// local
fn xa_air_r11ss_resolve(ks: Val, raw_m: Val, out_m: Val) -> Val {
    if ks.is_none() {
        out_m
    } else {
        let d = head(ks);
        let fin = xa_air_r11ss_chase(raw_m.get(d), raw_m, 32);
        xa_air_r11ss_resolve(tail(ks), raw_m, if ((!fin.is_none()) && (!(fin == d))) {
            map_put(out_m, d, vec![sym("var"), fin])
        } else {
            out_m
        })
    }
}

// local
fn xa_air_r11ss_drop_iv(iv: Vec<Val>, i: i64, n: i64, drop_m: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        cons((if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { iv }), chg)
    } else {
        let ins = al_vec_ref(iv, i);
        let d = xa_air_r4_one_dst(ins);
        if ((!d.is_none()) && drop_m.contains_key(d)) {
            xa_air_r11ss_drop_iv(iv, al_wrap((i + 1)), n, drop_m, acc, true)
        } else {
            xa_air_r11ss_drop_iv(iv, al_wrap((i + 1)), n, drop_m, cons(ins, acc), chg)
        }
    }
}

// local
fn xa_air_r11ss_drop_blks(blks: Vec<Val>, b: i64, nb: i64, drop_m: Val, acc: Val) -> Val {
    if (b >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let blk = al_vec_ref(blks, b);
        let iv = xa_air_blk_insts(blk);
        let r = xa_air_r11ss_drop_iv(iv, 0, iv.len(), drop_m, None, None);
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
        xa_air_r11ss_drop_blks(blks, al_wrap((b + 1)), nb, drop_m, cons(nbk, acc))
    }
}

// local
fn xa_air_r11ss_rounds(fn_: Val, rem: i64) -> Val {
    if (rem <= 0) {
        fn_
    } else {
        let blks = xa_air_fn_blocks(fn_);
        let nb = blks.len();
        if ((nb < 1) || (!(al_truthy(&(xa_air_r4_no_reg_p(blks, 0, nb)))))) {
            fn_
        } else {
            let vt = xa_air_fn_valtbl(fn_);
            let it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, HashMap::new());
            let i32f_m = xa_air_r11ss_collect_i32f(blks, 0, nb, HashMap::new());
            let fx = xa_air_r11ss_fix(blks, nb, it, vt, i32f_m, HashMap::new(), HashMap::new(), 4);
            let m8 = xa_air_r6_r3lp_collect_m8(blks, nb, None, vt);
            let cm = xa_air_r11ss_collect_maps(blks, 0, nb, head(fx), m8, HashMap::new(), HashMap::new());
            if ((head(cm).len() == 0) && (tail(cm).len() == 0)) {
                fn_
            } else {
                let raw_m = xa_air_r11ss_find_blks(fn_, blks, 0, nb, head(cm), tail(cm), HashMap::new());
                let sub_m = if (raw_m.len() == 0) {
                    HashMap::new()
                } else {
                    xa_air_r11ss_resolve(map_keys(raw_m), raw_m, HashMap::new())
                };
                if (sub_m.len() == 0) {
                    fn_
                } else {
                    let b0 = xa_air_r11ss_drop_blks(blks, 0, nb, sub_m, None);
                    let b1 = xa_air_r5_sub_blks(b0, 0, nb, sub_m, None);
                    let f1 = xa_air_opt_l_cfg_dce(xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn_, b1)));
                    xa_air_r11ss_rounds(f1, al_wrap((rem - 1)))
                }
            }
        }
    }
}

pub fn xa_air_opt_r11_i32_sext_shl_fn(fn_: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) {
        fn_
    } else {
        xa_air_r11ss_rounds(fn_, 3)
    }
}

/// Map `v -> (untagged-i64-op)` for `(h.const (i K))` (`K` in `i32`) and `(l.fix.word (l.shl u 3)) (tag0)`.
// local
fn xa_air_r12fs_scan_iv(iv: Vec<Val>, i: i64, n: i64, shl_m: Val, vm: Val) -> Val {
    if (i >= n) {
        vm
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let d = xa_air_r4_one_dst(ins);
        let as_ = xa_air_inst_args(ins);
        if ((!d.is_none()) &&
            (op == "h.const") &&
            (xa_list_len(as_) == 1) &&
            al_eq(xa_air_v_op_tag(head(as_)), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(head(as_))))) &&
            (xa_air_v_op_arg1(head(as_)) >= -2147483648) &&
            (xa_air_v_op_arg1(head(as_)) <= 2147483647)) {
            xa_air_r12fs_scan_iv(iv, al_wrap((i + 1)), n, shl_m, map_put(vm, d, vec![sym("imm-i"), xa_air_v_op_arg1(head(as_))]))
        } else if ((!d.is_none()) &&
            (op == "l.fix.word") &&
            (xa_list_len(as_) == 1) &&
            al_eq(xa_air_v_op_tag(head(as_)), sym("var")) &&
            al_truthy(&(xa_air_opt_kd_attr_true_p(xa_air_inst_attrs(ins), "tag0"))) &&
            shl_m.contains_key(xa_air_v_op_arg1(head(as_)))) {
            xa_air_r12fs_scan_iv(iv, al_wrap((i + 1)), n, shl_m, map_put(vm, d, vec![sym("var"), shl_m.get(xa_air_v_op_arg1(head(as_)))]))
        } else {
            xa_air_r12fs_scan_iv(iv, al_wrap((i + 1)), n, shl_m, vm)
        }
    }
}

// local
fn xa_air_r12fs_scan_blks(blks: Vec<Val>, b: i64, nb: i64, shl_m: Val, vm: Val) -> Val {
    if (b >= nb) {
        vm
    } else {
        let iv = xa_air_blk_insts(al_vec_ref(blks, b));
        xa_air_r12fs_scan_blks(blks, al_wrap((b + 1)), nb, shl_m, xa_air_r12fs_scan_iv(iv, 0, iv.len(), shl_m, vm))
    }
}

// local
fn xa_air_r12fs_facts_ok_p(fs: Val) -> Val {
    (fs.is_none() || (pairp(fs) && (tail(fs).is_none() && (head(fs).to_string() == "fix"))))
}

// local
fn xa_air_r12fs_rw_iv(iv: Vec<Val>, i: i64, n: i64, vm: Val, vt: Val, tk: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        vec![(if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { iv }), tk, chg]
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let d = xa_air_r4_one_dst(ins);
        if ((!d.is_none()) &&
            (op == "l.select") &&
            (xa_list_len(as_) == 3) &&
            (xa_air_v_dst_type(head(xa_air_inst_dsts(ins))).to_string() == "val") &&
            al_truthy(&(xa_air_r12fs_facts_ok_p(xa_air_inst_facts(ins)))) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            vm.contains_key(xa_air_v_op_arg1(nth(1, as_))) &&
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var")) &&
            vm.contains_key(xa_air_v_op_arg1(nth(2, as_)))) {
            let u0 = vm.get(xa_air_v_op_arg1(nth(1, as_)));
            let u1 = vm.get(xa_air_v_op_arg1(nth(2, as_)));
            let du = xa_air_opt_loop_fresh_blk("_r12fs_u_", "", tk.len(), vt, tk);
            let tk1 = map_put(tk, du, true);
            let ds = xa_air_opt_loop_fresh_blk("_r12fs_s_", "", tk1.len(), vt, tk1);
            let tk2 = map_put(tk1, ds, true);
            let i_sel = xa_air_mk_inst(
                vec![vec![du, "i64"]],
                "l.select",
                vec![nth(0, as_), u0, u1],
                None,
                xa_air_inst_src(ins),
                None
            );
            let i_shl = xa_air_mk_inst(
                vec![vec![ds, "i64"]],
                "l.shl",
                vec![vec![sym("var"), du], vec![sym("imm-i"), 3]],
                None,
                xa_air_inst_src(ins),
                None
            );
            let i_fw = xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                "l.fix.word",
                vec![vec![sym("var"), ds]],
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                vec![vec!["tag0", true]]
            );
            xa_air_r12fs_rw_iv(iv, al_wrap((i + 1)), n, vm, vt, tk2, cons(i_fw, cons(i_shl, cons(i_sel, acc))), true)
        } else {
            xa_air_r12fs_rw_iv(iv, al_wrap((i + 1)), n, vm, vt, tk, cons(ins, acc), chg)
        }
    }
}

// local
fn xa_air_r12fs_rw_blks(blks: Vec<Val>, b: i64, nb: i64, vm: Val, vt: Val, tk: Val, acc: Val, chg: Val) -> Val {
    if (b >= nb) {
        cons((if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { blks }), chg)
    } else {
        let blk = al_vec_ref(blks, b);
        let iv = xa_air_blk_insts(blk);
        let r = xa_air_r12fs_rw_iv(iv, 0, iv.len(), vm, vt, tk, None, None);
        if al_truthy(&(nth(2, r))) {
            xa_air_r12fs_rw_blks(blks, al_wrap((b + 1)), nb, vm, vt, nth(1, r), cons(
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
            xa_air_r12fs_rw_blks(blks, al_wrap((b + 1)), nb, vm, vt, nth(1, r), cons(blk, acc), chg)
        }
    }
}

// local
fn xa_air_r12fs_rounds(fn_: Val, rem: i64, chg: Val) -> Val {
    if (rem <= 0) {
        cons(fn_, chg)
    } else {
        let blks = xa_air_fn_blocks(fn_);
        let nb = blks.len();
        if ((nb < 1) || (!(al_truthy(&(xa_air_r4_no_reg_p(blks, 0, nb)))))) {
            cons(fn_, chg)
        } else {
            let vt = xa_air_fn_valtbl(fn_);
            let it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, HashMap::new());
            let i32f_m = xa_air_r11ss_collect_i32f(blks, 0, nb, HashMap::new());
            let i32_m = head(xa_air_r11ss_fix(blks, nb, it, vt, i32f_m, HashMap::new(), HashMap::new(), 4));
            let shl_m = xa_air_r10fm_scan_shl_blks(blks, 0, nb, xa_air_r12fs_i32_to_sw(map_keys(i32_m), HashMap::new()), HashMap::new());
            let vm = xa_air_r12fs_scan_blks(blks, 0, nb, shl_m, HashMap::new());
            if (vm.len() == 0) {
                cons(fn_, chg)
            } else {
                let rr = xa_air_r12fs_rw_blks(blks, 0, nb, vm, vt, HashMap::new(), None, None);
                if (!al_truthy(&(tail(rr)))) {
                    cons(fn_, chg)
                } else {
                    let f1 = xa_air_opt_l_cfg_dce(xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn_, head(rr))));
                    xa_air_r12fs_rounds(f1, al_wrap((rem - 1)), true)
                }
            }
        }
    }
}

// local
fn xa_air_r12fs_i32_to_sw(ks: Val, m: Val) -> Val {
    if ks.is_none() {
        m
    } else {
        xa_air_r12fs_i32_to_sw(tail(ks), map_put(m, head(ks), 32))
    }
}

pub fn xa_air_opt_r12_unbox_fix_sel_fn(fn_: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) {
        fn_
    } else {
        head(xa_air_r12fs_rounds(fn_, 4, None))
    }
}

/// Classify `h.const` vars by truthiness: `nil -> 0`, `t` or `(i K)` -> `1`!
// local
fn xa_air_r12nm_scan_c_iv(iv: Vec<Val>, i: i64, n: i64, cm: Val) -> Val {
    if (i >= n) {
        cm
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let d = xa_air_r4_one_dst(ins);
        let as_ = xa_air_inst_args(ins);
        if ((!d.is_none()) && (op == "h.const") && (xa_list_len(as_) == 1)) {
            let a = head(as_);
            let tg = xa_air_v_op_tag(a);
            if al_eq(tg, sym("imm-nil")) {
                xa_air_r12nm_scan_c_iv(iv, al_wrap((i + 1)), n, map_put(cm, d, 0))
            } else if (al_eq(tg, sym("imm-t")) || al_eq(tg, sym("imm-i"))) {
                xa_air_r12nm_scan_c_iv(iv, al_wrap((i + 1)), n, map_put(cm, d, 1))
            } else {
                xa_air_r12nm_scan_c_iv(iv, al_wrap((i + 1)), n, cm)
            }
        } else {
            xa_air_r12nm_scan_c_iv(iv, al_wrap((i + 1)), n, cm)
        }
    }
}

// local
fn xa_air_r12nm_scan_c_blks(blks: Vec<Val>, b: i64, nb: i64, cm: Val) -> Val {
    if (b >= nb) {
        cm
    } else {
        let iv = xa_air_blk_insts(al_vec_ref(blks, b));
        xa_air_r12nm_scan_c_blks(blks, al_wrap((b + 1)), nb, xa_air_r12nm_scan_c_iv(iv, 0, iv.len(), cm))
    }
}

/// Also classify `(l.select cond a b)` where `a, b` are in `cm` with opposite nilness -> `(list cond a-nil b-nil)`!
// local
fn xa_air_r12nm_scan_s_iv(iv: Vec<Val>, i: i64, n: i64, cm: Val, sm: Val) -> Val {
    if (i >= n) {
        sm
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let d = xa_air_r4_one_dst(ins);
        let as_ = xa_air_inst_args(ins);
        if ((!d.is_none()) &&
            (op == "l.select") &&
            (xa_list_len(as_) == 3) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            cm.contains_key(xa_air_v_op_arg1(nth(1, as_))) &&
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var")) &&
            cm.contains_key(xa_air_v_op_arg1(nth(2, as_)))) {
            xa_air_r12nm_scan_s_iv(iv, al_wrap((i + 1)), n, cm, map_put(sm, d, vec![nth(0, as_), cm.get(xa_air_v_op_arg1(nth(1, as_))), cm.get(xa_air_v_op_arg1(nth(2, as_)))]))
        } else {
            xa_air_r12nm_scan_s_iv(iv, al_wrap((i + 1)), n, cm, sm)
        }
    }
}

// local
fn xa_air_r12nm_scan_s_blks(blks: Vec<Val>, b: i64, nb: i64, cm: Val, sm: Val) -> Val {
    if (b >= nb) {
        sm
    } else {
        let iv = xa_air_blk_insts(al_vec_ref(blks, b));
        xa_air_r12nm_scan_s_blks(blks, al_wrap((b + 1)), nb, cm, xa_air_r12nm_scan_s_iv(iv, 0, iv.len(), cm, sm))
    }
}

/// Verify `pnm` has `uc == 1` used ONLY in `vb = (l.val.bits pnm)` (`uc[vb] == 1`) used ONLY in `(l.eq|l.ne vb (i 7))`.
// local
fn xa_air_r12nm_find_vb(blks: Vec<Val>, b: i64, nb: i64, pnm: String) -> Val {
    if (b >= nb) {
        None
    } else {
        let iv = xa_air_blk_insts(al_vec_ref(blks, b));
        let r = xa_air_r12nm_fvb_iv(iv, 0, iv.len(), pnm);
        if (!r.is_none()) {
            r
        } else {
            xa_air_r12nm_find_vb(blks, al_wrap((b + 1)), nb, pnm)
        }
    }
}

// local
fn xa_air_r12nm_fvb_iv(iv: Vec<Val>, i: i64, n: i64, pnm: String) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(iv, i);
        let d = xa_air_r4_one_dst(ins);
        let as_ = xa_air_inst_args(ins);
        if ((!d.is_none()) &&
            xa_air_inst_facts(ins).is_none() &&
            (xa_air_inst_op(ins).to_string() == "l.val.bits") &&
            (xa_list_len(as_) == 1) &&
            al_eq(xa_air_v_op_tag(head(as_)), sym("var")) &&
            (xa_air_v_op_arg1(head(as_)) == pnm)) {
            d
        } else {
            xa_air_r12nm_fvb_iv(iv, al_wrap((i + 1)), n, pnm)
        }
    }
}

// local
fn xa_air_r12nm_has_eq7_blks(blks: Vec<Val>, b: i64, nb: i64, vb: String) -> Val {
    if (b >= nb) {
        None
    } else {
        let iv = xa_air_blk_insts(al_vec_ref(blks, b));
        if al_truthy(&(xa_air_r12nm_heq7_iv(iv, 0, iv.len(), vb))) {
            true
        } else {
            xa_air_r12nm_has_eq7_blks(blks, al_wrap((b + 1)), nb, vb)
        }
    }
}

// local
fn xa_air_r12nm_heq7_iv(iv: Vec<Val>, i: i64, n: i64, vb: String) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        if (((op == "l.eq") || (op == "l.ne")) &&
            (xa_list_len(as_) == 2) &&
            ((al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                    (xa_air_v_op_arg1(nth(0, as_)) == vb) &&
                    al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
                    (xa_air_v_op_arg1(nth(1, as_)) == 7)) ||
                (al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
                    (xa_air_v_op_arg1(nth(1, as_)) == vb) &&
                    al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-i")) &&
                    (xa_air_v_op_arg1(nth(0, as_)) == 7)))) {
            true
        } else {
            xa_air_r12nm_heq7_iv(iv, al_wrap((i + 1)), n, vb)
        }
    }
}

// local
fn xa_air_r12nm_check_ref(ref_: Val, mnm: String, pidx: i64, cm: Val, sm: Val, cnt: i64) -> Val {
    if (!(al_eq(xa_air_v_op_tag(ref_), sym("blk-ref")) && (xa_air_v_op_arg1(ref_).to_string() == mnm))) {
        cnt
    } else {
        let as_ = xa_air_v_op_arg2(ref_);
        if (pidx >= xa_list_len(as_)) {
            -1
        } else {
            let a = nth(pidx, as_);
            if (al_eq(xa_air_v_op_tag(a), sym("var")) &&
                (cm.contains_key(xa_air_v_op_arg1(a)) || sm.contains_key(xa_air_v_op_arg1(a)))) {
                al_wrap((cnt + 1))
            } else {
                -1
            }
        }
    }
}

// local
fn xa_air_r12nm_check_edges(blks: Vec<Val>, b: i64, nb: i64, mb: i64, mnm: String, pidx: i64, cm: Val, sm: Val, cnt: i64) -> Val {
    if (cnt < 0) {
        -1
    } else if (b >= nb) {
        cnt
    } else {
        let tm = xa_air_blk_term(al_vec_ref(blks, b));
        if tm.is_none() {
            xa_air_r12nm_check_edges(blks, al_wrap((b + 1)), nb, mb, mnm, pidx, cm, sm, cnt)
        } else {
            let top = xa_air_term_op(tm).to_string();
            let tas = xa_air_term_args(tm);
            if ((top == "jump") && (xa_list_len(tas) == 1)) {
                let r0 = nth(0, tas);
                let h = (al_eq(xa_air_v_op_tag(r0), sym("blk-ref")) && (xa_air_v_op_arg1(r0).to_string() == mnm));
                if (al_truthy(&(h)) && (b == mb)) {
                    -1
                } else {
                    xa_air_r12nm_check_edges(blks, al_wrap((b + 1)), nb, mb, mnm, pidx, cm, sm, xa_air_r12nm_check_ref(r0, mnm, pidx, cm, sm, cnt))
                }
            } else if ((top == "br") && (xa_list_len(tas) == 3)) {
                let r1 = nth(1, tas);
                let r2 = nth(2, tas);
                let h1 = (al_eq(xa_air_v_op_tag(r1), sym("blk-ref")) && (xa_air_v_op_arg1(r1).to_string() == mnm));
                let h2 = (al_eq(xa_air_v_op_tag(r2), sym("blk-ref")) && (xa_air_v_op_arg1(r2).to_string() == mnm));
                if ((al_truthy(&(h1)) || al_truthy(&(h2))) && (b == mb)) {
                    -1
                } else {
                    let c1 = xa_air_r12nm_check_ref(r1, mnm, pidx, cm, sm, cnt);
                    let c2 = (if (c1 < 0) { -1 } else { xa_air_r12nm_check_ref(r2, mnm, pidx, cm, sm, c1) });
                    xa_air_r12nm_check_edges(blks, al_wrap((b + 1)), nb, mb, mnm, pidx, cm, sm, c2)
                }
            } else {
                if al_truthy(&(xa_air_r9um_refs_blk_p(tas, mnm))) {
                    -1
                } else {
                    xa_air_r12nm_check_edges(blks, al_wrap((b + 1)), nb, mb, mnm, pidx, cm, sm, cnt)
                }
            }
        }
    }
}

// local
fn xa_air_r12nm_find_ps(fn_: Val, blks: Vec<Val>, nb: i64, mb: i64, mnm: String, ps: Val, pidx: i64, uc_m: Val, cm: Val, sm: Val) -> Val {
    if ps.is_none() {
        None
    } else {
        let p = head(ps);
        let pnm = xa_air_v_param_name(p);
        if ((xa_air_v_param_type(p).to_string() == "val") &&
            xa_air_v_param_facts(p).is_none() &&
            (uc_m.get(pnm) == 1) &&
            al_truthy(&(xa_air_r2u_facts_clean_p(fn_, blks, map_put(HashMap::new(), pnm, true)))) &&
            (xa_air_r12nm_check_edges(blks, 0, nb, mb, mnm, pidx, cm, sm, 0) >= 2)) {
            let vb = xa_air_r12nm_find_vb(blks, 0, nb, pnm);
            if ((!vb.is_none()) &&
                (uc_m.get(vb) == 1) &&
                al_truthy(&(xa_air_r2u_facts_clean_p(fn_, blks, map_put(HashMap::new(), vb, true)))) &&
                al_truthy(&(xa_air_r12nm_has_eq7_blks(blks, 0, nb, vb)))) {
                vec![mb, mnm, pidx, pnm, vb]
            } else {
                xa_air_r12nm_find_ps(fn_, blks, nb, mb, mnm, tail(ps), al_wrap((pidx + 1)), uc_m, cm, sm)
            }
        } else {
            xa_air_r12nm_find_ps(fn_, blks, nb, mb, mnm, tail(ps), al_wrap((pidx + 1)), uc_m, cm, sm)
        }
    }
}

// local
fn xa_air_r12nm_find(fn_: Val, blks: Vec<Val>, b: i64, nb: i64, pc: Val, it: Val, uc_m: Val, cm: Val, sm: Val) -> Val {
    if (b >= nb) {
        None
    } else {
        let blk = al_vec_ref(blks, b);
        let bnm = xa_air_blk_name(blk).to_string();
        let at = xa_air_blk_attrs(blk);
        let ps = xa_air_blk_params(blk);
        let k = {
            let c = pc.get(b);
            if c.is_none() {
                0
            } else {
                c
            }
        };
        if (ps.is_none() ||
            (k < 2) ||
            al_truthy(&(xa_air_v_has_attr_p(at, "loop-header"))) ||
            al_truthy(&(xa_air_v_has_attr_p(at, "handler"))) ||
            it.contains_key(bnm)) {
            xa_air_r12nm_find(fn_, blks, al_wrap((b + 1)), nb, pc, it, uc_m, cm, sm)
        } else {
            let hit = xa_air_r12nm_find_ps(fn_, blks, nb, b, bnm, ps, 0, uc_m, cm, sm);
            if (!hit.is_none()) {
                hit
            } else {
                xa_air_r12nm_find(fn_, blks, al_wrap((b + 1)), nb, pc, it, uc_m, cm, sm)
            }
        }
    }
}

// local
fn xa_air_r12nm_rw_ref(ref_: Val, mnm: String, pidx: i64, cm: Val, sm: Val, vt: Val, tk: Val) -> Val {
    if (!(al_eq(xa_air_v_op_tag(ref_), sym("blk-ref")) && (xa_air_v_op_arg1(ref_).to_string() == mnm))) {
        vec![ref_, None, tk]
    } else {
        let as_ = xa_air_v_op_arg2(ref_);
        let v = xa_air_v_op_arg1(nth(pidx, as_));
        if cm.contains_key(v) {
            vec![
                vec![
                    sym("blk-ref"),
                    xa_air_v_op_arg1(ref_),
                    xa_air_r9um_set_nth(as_, pidx, vec![sym("imm-i"), cm.get(v)], 0, None)
                ],
                None,
                tk
            ]
        } else {
            let sp = sm.get(v);
            let dn = xa_air_opt_loop_fresh_blk("_r12nm_s_", "", tk.len(), vt, tk);
            let si = xa_air_mk_inst(
                vec![vec![dn, "i64"]],
                "l.select",
                vec![nth(0, sp), vec![sym("imm-i"), nth(1, sp)], vec![sym("imm-i"), nth(2, sp)]],
                None,
                None,
                None
            );
            vec![
                vec![
                    sym("blk-ref"),
                    xa_air_v_op_arg1(ref_),
                    xa_air_r9um_set_nth(as_, pidx, vec![sym("var"), dn], 0, None)
                ],
                vec![si],
                map_put(tk, dn, true)
            ]
        }
    }
}

// local
fn xa_air_r12nm_rw_iv(iv: Vec<Val>, i: i64, n: i64, vb: String, pn: String, acc: Val) -> Val {
    if (i >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let d = xa_air_r4_one_dst(ins);
        if ((!d.is_none()) && (d == vb)) {
            xa_air_r12nm_rw_iv(iv, al_wrap((i + 1)), n, vb, pn, acc)
        } else if (((op == "l.eq") || (op == "l.ne")) &&
            (xa_list_len(as_) == 2) &&
            ((al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                    (xa_air_v_op_arg1(nth(0, as_)) == vb) &&
                    al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
                    (xa_air_v_op_arg1(nth(1, as_)) == 7)) ||
                (al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
                    (xa_air_v_op_arg1(nth(1, as_)) == vb) &&
                    al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-i")) &&
                    (xa_air_v_op_arg1(nth(0, as_)) == 7)))) {
            let ni = xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                op,
                vec![vec![sym("var"), pn], vec![sym("imm-i"), 0]],
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                None
            );
            xa_air_r12nm_rw_iv(iv, al_wrap((i + 1)), n, vb, pn, cons(ni, acc))
        } else {
            xa_air_r12nm_rw_iv(iv, al_wrap((i + 1)), n, vb, pn, cons(ins, acc))
        }
    }
}

// local
fn xa_air_r12nm_rw_blks(blks: Vec<Val>, b: i64, nb: i64, mb: i64, mnm: String, pidx: i64, vb: String, pn: String, cm: Val, sm: Val, vt: Val, tk: Val, acc: Val) -> Val {
    if (b >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let blk = al_vec_ref(blks, b);
        let iv1 = xa_air_r12nm_rw_iv(xa_air_blk_insts(blk), 0, xa_air_blk_insts(blk).len(), vb, pn, None);
        let nps = if (b == mb) {
            xa_air_r9um_set_nth(xa_air_blk_params(blk), pidx, vec![pn, "i64"], 0, None)
        } else {
            xa_air_blk_params(blk)
        };
        let tm0 = xa_air_blk_term(blk);
        let er = if tm0.is_none() {
            vec![tm0, None, tk]
        } else {
            {
                let top = xa_air_term_op(tm0).to_string();
                let tas = xa_air_term_args(tm0);
                if ((top == "jump") && (xa_list_len(tas) == 1)) {
                    let r0 = xa_air_r12nm_rw_ref(nth(0, tas), mnm, pidx, cm, sm, vt, tk);
                    vec![
                        xa_air_mk_term(top, vec![nth(0, r0)], xa_air_term_src(tm0), xa_air_term_attrs(tm0)),
                        nth(1, r0),
                        nth(2, r0)
                    ]
                } else if ((top == "br") && (xa_list_len(tas) == 3)) {
                    let r1 = xa_air_r12nm_rw_ref(nth(1, tas), mnm, pidx, cm, sm, vt, tk);
                    let r2 = xa_air_r12nm_rw_ref(nth(2, tas), mnm, pidx, cm, sm, vt, nth(2, r1));
                    vec![
                        xa_air_mk_term(
                            top,
                            vec![nth(0, tas), nth(0, r1), nth(0, r2)],
                            xa_air_term_src(tm0),
                            xa_air_term_attrs(tm0)
                        ),
                        xa_append_fast(nth(1, r1), nth(1, r2)),
                        nth(2, r2)
                    ]
                } else {
                    vec![tm0, None, tk]
                }
            }
        };
        let iv2 = if (nth(1, er)).is_none() {
            iv1
        } else {
            xa_air_list_to_vec(xa_append_fast(reverse(xa_air_opt_gvn_prefix(iv1, 0, iv1.len(), None)), nth(1, er)))
        };
        xa_air_r12nm_rw_blks(blks, al_wrap((b + 1)), nb, mb, mnm, pidx, vb, pn, cm, sm, vt, nth(2, er), cons(xa_air_mk_blk(b, xa_air_blk_name(blk), nps, iv2, nth(0, er), xa_air_blk_attrs(blk)), acc))
    }
}

/// Simplify `(l.select (l.eq pn 0) 0 1)` -> `pn` (and `(l.select (l.ne pn 0) 1 0)` -> `pn`) when `pn` is known in `{0, 1}`!
// local
fn xa_air_r12nm_fold_sel_iv(fn_: Val, blks: Vec<Val>, iv: Vec<Val>, i: i64, n: i64, pn: String, eq0_m: Val, ne0_m: Val, sub_m: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        vec![
            (if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { iv }),
            eq0_m,
            ne0_m,
            sub_m,
            chg
        ]
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let d = xa_air_r4_one_dst(ins);
        if ((!d.is_none()) &&
            (op == "l.eq") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, as_)) == pn) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == 0)) {
            xa_air_r12nm_fold_sel_iv(fn_, blks, iv, al_wrap((i + 1)), n, pn, map_put(eq0_m, d, true), ne0_m, sub_m, cons(ins, acc), chg)
        } else if ((!d.is_none()) &&
            (op == "l.ne") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, as_)) == pn) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == 0)) {
            xa_air_r12nm_fold_sel_iv(fn_, blks, iv, al_wrap((i + 1)), n, pn, eq0_m, map_put(ne0_m, d, true), sub_m, cons(ins, acc), chg)
        } else if ((!d.is_none()) &&
            xa_air_inst_facts(ins).is_none() &&
            (op == "l.select") &&
            (xa_list_len(as_) == 3) &&
            (xa_air_v_dst_type(head(xa_air_inst_dsts(ins))).to_string() == "i64") &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            ((eq0_m.contains_key(xa_air_v_op_arg1(nth(0, as_))) &&
                    al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
                    (xa_air_v_op_arg1(nth(1, as_)) == 0) &&
                    al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) &&
                    (xa_air_v_op_arg1(nth(2, as_)) == 1)) ||
                (ne0_m.contains_key(xa_air_v_op_arg1(nth(0, as_))) &&
                    al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
                    (xa_air_v_op_arg1(nth(1, as_)) == 1) &&
                    al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) &&
                    (xa_air_v_op_arg1(nth(2, as_)) == 0))) &&
            al_truthy(&(xa_air_r2u_facts_clean_p(fn_, blks, map_put(HashMap::new(), d, true))))) {
            xa_air_r12nm_fold_sel_iv(fn_, blks, iv, al_wrap((i + 1)), n, pn, eq0_m, ne0_m, map_put(sub_m, d, vec![sym("var"), pn]), acc, true)
        } else {
            xa_air_r12nm_fold_sel_iv(fn_, blks, iv, al_wrap((i + 1)), n, pn, eq0_m, ne0_m, sub_m, cons(ins, acc), chg)
        }
    }
}

// local
fn xa_air_r12nm_fold_sel_blks(fn_: Val, blks: Vec<Val>, b: i64, nb: i64, pn: String, eq0_m: Val, ne0_m: Val, sub_m: Val, acc: Val, chg: Val) -> Val {
    if (b >= nb) {
        vec![(if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { blks }), sub_m, chg]
    } else {
        let blk = al_vec_ref(blks, b);
        let iv = xa_air_blk_insts(blk);
        let r = xa_air_r12nm_fold_sel_iv(fn_, blks, iv, 0, iv.len(), pn, eq0_m, ne0_m, sub_m, None, None);
        let nbk = if al_truthy(&(nth(4, r))) {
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
        xa_air_r12nm_fold_sel_blks(fn_, blks, al_wrap((b + 1)), nb, pn, nth(1, r), nth(2, r), nth(3, r), cons(nbk, acc), (if al_truthy(&(chg)) { chg } else { nth(4, r) }))
    }
}

// local
fn xa_air_r12nm_rounds(fn_: Val, rem: i64) -> Val {
    if (rem <= 0) {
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
            let uc_m = xa_air_r5_uc_blks(blks, 0, nb, HashMap::new());
            let cm = xa_air_r12nm_scan_c_blks(blks, 0, nb, HashMap::new());
            let sm = if (cm.len() == 0) {
                HashMap::new()
            } else {
                xa_air_r12nm_scan_s_blks(blks, 0, nb, cm, HashMap::new())
            };
            let hit = (if (cm.len() == 0) { None } else { xa_air_r12nm_find(fn_, blks, 1, nb, pc, it, uc_m, cm, sm) });
            if hit.is_none() {
                fn_
            } else {
                let pn = xa_air_opt_loop_fresh_blk("_r12nm_p_", "", 0, vt, HashMap::new());
                let b1 = xa_air_r12nm_rw_blks(blks, 0, nb, nth(0, hit), nth(1, hit), nth(2, hit), nth(4, hit), pn, cm, sm, vt, map_put(HashMap::new(), pn, true), None);
                let f1 = xa_air_opt_rebuild_fn(fn_, b1);
                let b1v = xa_air_fn_blocks(f1);
                let fr = xa_air_r12nm_fold_sel_blks(f1, b1v, 0, b1v.len(), pn, HashMap::new(), HashMap::new(), HashMap::new(), None, None);
                let b2 = if al_truthy(&(nth(2, fr))) {
                    xa_air_r5_sub_blks(nth(0, fr), 0, b1v.len(), nth(1, fr), None)
                } else {
                    b1v
                };
                let f2 = xa_air_opt_l_cfg_dce(xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(f1, b2)));
                xa_air_r12nm_rounds(f2, al_wrap((rem - 1)))
            }
        }
    }
}

pub fn xa_air_opt_r12_unbox_nil_mparam_fn(fn_: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) {
        fn_
    } else {
        xa_air_r12nm_rounds(fn_, 4)
    }
}

// local
fn xa_air_r13_idom_get(idom: Val, b: i64) -> Val {
    if vecp(idom) {
        al_vec_ref(idom, b)
    } else {
        idom.get(b)
    }
}

// local
fn xa_air_r13_dom_p(idom: Val, a: i64, b: i64, fuel: i64) -> Val {
    if (a == b) {
        true
    } else if ((b <= 0) || (fuel <= 0)) {
        None
    } else {
        let p = xa_air_r13_idom_get(idom, b);
        if (p.is_none() || (p < 0) || (p == b)) {
            None
        } else {
            xa_air_r13_dom_p(idom, a, p, al_wrap((fuel - 1)))
        }
    }
}

/// Collect natural-loop body blocks by backward DFS from each backedge `p -> h` (`dom(h, p)`).
// local
fn xa_air_r13_loop_walk(wl: Val, h: i64, preds_m: Val, seen: Val) -> Val {
    if wl.is_none() {
        seen
    } else {
        let u = head(wl);
        if ((u == h) || seen.contains_key(u)) {
            xa_air_r13_loop_walk(tail(wl), h, preds_m, map_put(seen, u, true))
        } else {
            xa_air_r13_loop_walk(xa_append_fast(preds_m.get(u), tail(wl)), h, preds_m, map_put(seen, u, true))
        }
    }
}

// local
fn xa_air_r13_loop_succs(tas: Val, b: i64, bi: Val, idom: Val, nb: i64, preds_m: Val, lm: Val) -> Val {
    if tas.is_none() {
        lm
    } else {
        let op = head(tas);
        let tg = xa_air_v_op_tag(op);
        if al_eq(tg, sym("sw-arm")) {
            xa_air_r13_loop_succs(cons(nth(2, op), tail(tas)), b, bi, idom, nb, preds_m, lm)
        } else if al_eq(tg, sym("blk-ref")) {
            let h = bi.get(xa_air_v_op_arg1(op).to_string());
            xa_air_r13_loop_succs(tail(tas), b, bi, idom, nb, preds_m, if ((!h.is_none()) && al_truthy(&(xa_air_r13_dom_p(idom, h, b, nb)))) {
                xa_air_r13_loop_walk(vec![b], h, preds_m, map_put(lm, h, true))
            } else {
                lm
            })
        } else {
            xa_air_r13_loop_succs(tail(tas), b, bi, idom, nb, preds_m, lm)
        }
    }
}

// local
fn xa_air_r13_in_loop_m(blks: Vec<Val>, b: i64, nb: i64, bi: Val, idom: Val, preds_m: Val, lm: Val) -> Val {
    if (b >= nb) {
        lm
    } else {
        let tm = xa_air_blk_term(al_vec_ref(blks, b));
        xa_air_r13_in_loop_m(blks, al_wrap((b + 1)), nb, bi, idom, preds_m, if tm.is_none() {
            lm
        } else {
            xa_air_r13_loop_succs(xa_air_term_args(tm), b, bi, idom, nb, preds_m, lm)
        })
    }
}

// local
fn xa_air_r13_ops_cnt(ops: Val, nm: String, acc: i64) -> Val {
    if ops.is_none() {
        acc
    } else {
        let op = head(ops);
        let tg = xa_air_v_op_tag(op);
        if (al_eq(tg, sym("var")) && (xa_air_v_op_arg1(op) == nm)) {
            xa_air_r13_ops_cnt(tail(ops), nm, al_wrap((acc + 1)))
        } else if al_eq(tg, sym("blk-ref")) {
            xa_air_r13_ops_cnt(xa_append_fast(xa_air_v_op_arg2(op), tail(ops)), nm, acc)
        } else if al_eq(tg, sym("sw-arm")) {
            xa_air_r13_ops_cnt(cons(nth(2, op), tail(ops)), nm, acc)
        } else {
            xa_air_r13_ops_cnt(tail(ops), nm, acc)
        }
    }
}

// local
fn xa_air_r13_blk_uc(iv: Vec<Val>, i: i64, n: i64, nm: String, acc: i64) -> Val {
    if (i >= n) {
        acc
    } else {
        xa_air_r13_blk_uc(iv, al_wrap((i + 1)), n, nm, xa_air_r13_ops_cnt(xa_air_inst_args(al_vec_ref(iv, i)), nm, acc))
    }
}

// local
fn xa_air_r13_blk_uses_var_p(blk: Val, nm: String) -> Val {
    let iv = xa_air_blk_insts(blk);
    let tm = xa_air_blk_term(blk);
    let c1 = xa_air_r13_blk_uc(iv, 0, iv.len(), nm, 0);
    let c2 = (if tm.is_none() { c1 } else { xa_air_r13_ops_cnt(xa_air_term_args(tm), nm, c1) });
    (c2 > 0)
}

// local
fn xa_air_r13_uses_dom_p(blks: Vec<Val>, k: i64, nb: i64, skip_b: i64, dom_b: i64, nm: String, idom: Val) -> Val {
    if (k >= nb) {
        true
    } else if (k == skip_b) {
        xa_air_r13_uses_dom_p(blks, al_wrap((k + 1)), nb, skip_b, dom_b, nm, idom)
    } else if (al_truthy(&(xa_air_r13_blk_uses_var_p(al_vec_ref(blks, k), nm))) &&
        (!(al_truthy(&(xa_air_r13_dom_p(idom, dom_b, k, nb)))))) {
        None
    } else {
        xa_air_r13_uses_dom_p(blks, al_wrap((k + 1)), nb, skip_b, dom_b, nm, idom)
    }
}

// local
fn xa_air_r13sg_find_def(iv: Vec<Val>, i: i64, n: i64, nm: String) -> Val {
    if (i >= n) {
        -1
    } else if (xa_air_r4_one_dst(al_vec_ref(iv, i)) == nm) {
        i
    } else {
        xa_air_r13sg_find_def(iv, al_wrap((i + 1)), n, nm)
    }
}

// local
fn xa_air_r13sg_match_chain(iv: Vec<Val>, n: i64, cnm: String, vt: Val) -> Val {
    let ci = xa_air_r13sg_find_def(iv, 0, n, cnm);
    if (ci < 0) {
        None
    } else {
        let cins = al_vec_ref(iv, ci);
        let cas = xa_air_inst_args(cins);
        if (!((xa_air_inst_op(cins).to_string() == "l.ult") &&
            xa_air_inst_facts(cins).is_none() &&
            xa_air_inst_attrs(cins).is_none() &&
            (xa_list_len(cas) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var")))) {
            None
        } else {
            let anm = xa_air_v_op_arg1(nth(0, cas));
            let nop = nth(1, cas);
            let ai = xa_air_r13sg_find_def(iv, 0, ci, anm);
            if (ai < 0) {
                None
            } else {
                let ains = al_vec_ref(iv, ai);
                let aas = xa_air_inst_args(ains);
                if (!((xa_air_inst_op(ains).to_string() == "l.add") &&
                    xa_air_inst_facts(ains).is_none() &&
                    xa_air_inst_attrs(ains).is_none() &&
                    (xa_list_len(aas) == 2))) {
                    None
                } else {
                    let a0 = nth(0, aas);
                    let a1 = nth(1, aas);
                    let kp = (if (al_eq(xa_air_v_op_tag(a0), sym("imm-i")) && al_eq(xa_air_v_op_tag(a1), sym("var"))) { cons(a0, a1) } else { (if (al_eq(xa_air_v_op_tag(a1), sym("imm-i")) && al_eq(xa_air_v_op_tag(a0), sym("var"))) { cons(a1, a0) } else { None }) });
                    if kp.is_none() {
                        None
                    } else {
                        let kv = xa_air_v_op_arg1(head(kp));
                        let snm = xa_air_v_op_arg1(tail(kp));
                        let si = if (al_truthy(&(xa_air_s3_fixnum_p(kv))) && (kv >= 1) && (kv <= 1048576)) {
                            xa_air_r13sg_find_def(iv, 0, ai, snm)
                        } else {
                            -1
                        };
                        if (si < 0) {
                            None
                        } else {
                            let sins = al_vec_ref(iv, si);
                            let sas = xa_air_inst_args(sins);
                            if ((xa_air_inst_op(sins).to_string() == "l.shl") &&
                                xa_air_inst_facts(sins).is_none() &&
                                xa_air_inst_attrs(sins).is_none() &&
                                (xa_list_len(sas) == 2) &&
                                al_eq(xa_air_v_op_tag(nth(0, sas)), sym("var")) &&
                                ((xa_air_v_op_type(nth(0, sas), vt)).to_string() == "i64") &&
                                al_eq(xa_air_v_op_tag(nth(1, sas)), sym("imm-i")) &&
                                al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, sas))))) &&
                                (xa_air_v_op_arg1(nth(1, sas)) >= 1) &&
                                (xa_air_v_op_arg1(nth(1, sas)) <= 16)) {
                                vec![ci, ai, si, anm, snm, xa_air_v_op_arg1(nth(0, sas)), xa_air_v_op_arg1(nth(1, sas)), kv, nop]
                            } else {
                                None
                            }
                        }
                    }
                }
            }
        }
    }
}

// local
fn xa_air_r13sg_match_blk(fn_: Val, blks: Vec<Val>, b: i64, nb: i64, bi: Val, vt: Val, pc: Val, it: Val, uc_m: Val, db_m: Val, idom: Val, in_loop_m: Val, hoist_m: Val) -> Val {
    let blk = al_vec_ref(blks, b);
    let at = xa_air_blk_attrs(blk);
    let tm = xa_air_blk_term(blk);
    let bnm = xa_air_blk_name(blk).to_string();
    if (tm.is_none() ||
        it.contains_key(bnm) ||
        al_truthy(&(xa_air_v_has_attr_p(at, "cold"))) ||
        al_truthy(&(xa_air_v_has_attr_p(at, "pwf-cold"))) ||
        ((b > 0) && (!(al_truthy(&(xa_air_r10se_has_hot_pred_p(blks, 0, nb, bnm)))))) ||
        (!(xa_air_term_op(tm).to_string() == "br")) ||
        (!(xa_list_len(xa_air_term_args(tm)) == 3))) {
        None
    } else {
        let tas = xa_air_term_args(tm);
        let c0 = nth(0, tas);
        let rt = nth(1, tas);
        let rf = nth(2, tas);
        if ((!(al_eq(xa_air_v_op_tag(c0), sym("var")))) ||
            (!(al_eq(xa_air_v_op_tag(rt), sym("blk-ref")))) ||
            (!(al_eq(xa_air_v_op_tag(rf), sym("blk-ref")))) ||
            (!xa_air_v_op_arg2(rt).is_none()) ||
            (!xa_air_v_op_arg2(rf).is_none())) {
            None
        } else {
            let tnm = xa_air_v_op_arg1(rt).to_string();
            let fnm = xa_air_v_op_arg1(rf).to_string();
            let tb = bi.get(tnm);
            let fb = bi.get(fnm);
            let cnm = xa_air_v_op_arg1(c0);
            let iv = xa_air_blk_insts(blk);
            let n = iv.len();
            if (tb.is_none() ||
                fb.is_none() ||
                (tb <= 0) ||
                (fb <= 0) ||
                (tb == fb) ||
                (tb == b) ||
                (fb == b) ||
                it.contains_key(tnm) ||
                it.contains_key(fnm) ||
                (!((xa_air_blk_params(al_vec_ref(blks, tb))).is_none())) ||
                (!((xa_air_blk_params(al_vec_ref(blks, fb))).is_none())) ||
                (!(uc_m.get(cnm) == 1))) {
                None
            } else {
                let ch = xa_air_r13sg_match_chain(iv, n, cnm, vt);
                if ch.is_none() {
                    None
                } else {
                    let ci = nth(0, ch);
                    let ai = nth(1, ch);
                    let si = nth(2, ch);
                    let anm = nth(3, ch);
                    let snm = nth(4, ch);
                    let vnm = nth(5, ch);
                    let sk = nth(6, ch);
                    let kv = nth(7, ch);
                    let nop = nth(8, ch);
                    let auc_b = xa_air_r13_blk_uc(iv, 0, n, anm, 0);
                    let a_ok = if (auc_b == 1) {
                        if al_truthy(&(xa_air_r2u_facts_clean_p(fn_, blks, map_put(HashMap::new(), anm, true)))) {
                            if (uc_m.get(anm) == 1) {
                                true
                            } else {
                                (if (pc.get(fb) == 1) { xa_air_r13_uses_dom_p(blks, 0, nb, b, fb, anm, idom) } else { None })
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    };
                    let suc_b = xa_air_r13_blk_uc(iv, 0, n, snm, 0);
                    let sink_s = if (suc_b == 1) {
                        if (pc.get(tb) == 1) {
                            if al_truthy(&(xa_air_r2u_facts_clean_p(fn_, blks, map_put(HashMap::new(), snm, true)))) {
                                xa_air_r13_uses_dom_p(blks, 0, nb, b, tb, snm, idom)
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    };
                    let ntag = xa_air_v_op_tag(nop);
                    if (!al_truthy(&(a_ok))) {
                        None
                    } else if (al_eq(ntag, sym("imm-i")) &&
                        al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nop)))) &&
                        (xa_air_v_op_arg1(nop) > kv)) {
                        let lm = al_wrap(((al_wrap((al_wrap((xa_air_v_op_arg1(nop) - kv)) - 1)) >> (sk & 63)) + 1));
                        vec![b, tb, fb, ci, ai, si, vnm, sk, kv, nop, vec![sym("imm-i"), lm], -1, sink_s]
                    } else if al_eq(ntag, sym("var")) {
                        let nv = xa_air_v_op_arg1(nop);
                        let db = db_m.get(nv);
                        let hkey = concat(nv, "#", kv.to_string(), "#", sk.to_string());
                        let ex_lm = hoist_m.get(hkey);
                        if ((!ex_lm.is_none()) &&
                            (!db.is_none()) &&
                            (!(db == b)) &&
                            al_truthy(&(xa_air_r13_dom_p(idom, db, b, nb)))) {
                            vec![b, tb, fb, ci, ai, si, vnm, sk, kv, nop, vec![sym("var"), ex_lm], -1, sink_s]
                        } else if ((!db.is_none()) &&
                            (!(db == b)) &&
                            (!(it.contains_key((xa_air_blk_name(al_vec_ref(blks, db))).to_string()))) &&
                            (!in_loop_m.contains_key(db)) &&
                            in_loop_m.contains_key(b) &&
                            al_truthy(&(xa_air_r13_dom_p(idom, db, b, nb)))) {
                            vec![b, tb, fb, ci, ai, si, vnm, sk, kv, nop, None, db, sink_s]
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
}

// local
fn xa_air_r13sg_find(fn_: Val, blks: Vec<Val>, b: i64, nb: i64, bi: Val, vt: Val, pc: Val, it: Val, uc_m: Val, db_m: Val, idom: Val, in_loop_m: Val, hoist_m: Val) -> Val {
    if (b >= nb) {
        None
    } else {
        let hit = xa_air_r13sg_match_blk(fn_, blks, b, nb, bi, vt, pc, it, uc_m, db_m, idom, in_loop_m, hoist_m);
        if (!hit.is_none()) {
            hit
        } else {
            xa_air_r13sg_find(fn_, blks, al_wrap((b + 1)), nb, bi, vt, pc, it, uc_m, db_m, idom, in_loop_m, hoist_m)
        }
    }
}

// local
fn xa_air_r13sg_rw_iv(iv: Vec<Val>, i: i64, n: i64, ci: i64, ai: i64, si: i64, sink_s: Val, nc: Val, acc: Val) -> Val {
    if (i >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else if (i == ai) {
        xa_air_r13sg_rw_iv(iv, al_wrap((i + 1)), n, ci, ai, si, sink_s, nc, acc)
    } else if (al_truthy(&(sink_s)) && (i == si)) {
        xa_air_r13sg_rw_iv(iv, al_wrap((i + 1)), n, ci, ai, si, sink_s, nc, acc)
    } else if (i == ci) {
        xa_air_r13sg_rw_iv(iv, al_wrap((i + 1)), n, ci, ai, si, sink_s, nc, cons(nc, acc))
    } else {
        xa_air_r13sg_rw_iv(iv, al_wrap((i + 1)), n, ci, ai, si, sink_s, nc, cons(al_vec_ref(iv, i), acc))
    }
}

/// Collect `d -> t` for every `(= (d i64) (l.sext (type i64) x:i32))` (`-2^31 <= d <= 2^31 - 1`).
// local
fn xa_air_r13sg_sx32_iv(iv: Vec<Val>, i: i64, n: i64, vt: Val, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        let ins = al_vec_ref(iv, i);
        let d = xa_air_r4_one_dst(ins);
        let as_ = xa_air_inst_args(ins);
        let ok = (
            (!d.is_none()) &&
            (
                (xa_air_inst_op(ins).to_string() == "l.sext") &&
                (
                    (xa_list_len(as_) == 2) &&
                    (
                        (xa_air_v_dst_type(head(xa_air_inst_dsts(ins))).to_string() == "i64") &&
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
            )
        );
        xa_air_r13sg_sx32_iv(iv, al_wrap((i + 1)), n, vt, (if al_truthy(&(ok)) { map_put(m, d, true) } else { m }))
    }
}

// local
fn xa_air_r13sg_sx32_blks(blks: Vec<Val>, b: i64, nb: i64, vt: Val, m: Val) -> Val {
    if (b >= nb) {
        m
    } else {
        let iv = xa_air_blk_insts(al_vec_ref(blks, b));
        xa_air_r13sg_sx32_blks(blks, al_wrap((b + 1)), nb, vt, xa_air_r13sg_sx32_iv(iv, 0, iv.len(), vt, m))
    }
}

// local
fn xa_air_r13sg_rounds(fn_: Val, rem: i64, hoist_m: Val) -> Val {
    if (rem <= 0) {
        fn_
    } else {
        let blks = xa_air_fn_blocks(fn_);
        let nb = blks.len();
        if ((nb < 4) || (!(al_truthy(&(xa_air_r4_no_reg_p(blks, 0, nb)))))) {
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
                if (it.len() > 0) {
                    fn_
                } else {
                    let pc = xa_air_opt_l_dp_pred_counts(blks, 0, nb, bi, HashMap::new());
                    let uc_m = xa_air_r5_uc_blks(blks, 0, nb, HashMap::new());
                    let db_m = xa_air_r5ca_def_blks(blks, 0, nb, HashMap::new());
                    let in_loop_m = xa_air_r13_in_loop_m(blks, 0, nb, bi, idom, preds_m, HashMap::new());
                    let hit = xa_air_r13sg_find(fn_, blks, 0, nb, bi, vt, pc, it, uc_m, db_m, idom, in_loop_m, hoist_m);
                    if hit.is_none() {
                        fn_
                    } else {
                        let b = nth(0, hit);
                        let tb = nth(1, hit);
                        let fb = nth(2, hit);
                        let ci = nth(3, hit);
                        let ai = nth(4, hit);
                        let si = nth(5, hit);
                        let vnm = nth(6, hit);
                        let sk = nth(7, hit);
                        let kv = nth(8, hit);
                        let nop = nth(9, hit);
                        let lim_op0 = nth(10, hit);
                        let hdb = nth(11, hit);
                        let sink_s = nth(12, hit);
                        let blk = al_vec_ref(blks, b);
                        let iv = xa_air_blk_insts(blk);
                        let tm = xa_air_blk_term(blk);
                        let cins = al_vec_ref(iv, ci);
                        let ains = al_vec_ref(iv, ai);
                        let sins = al_vec_ref(iv, si);
                        let anm = xa_air_r4_one_dst(ains);
                        let sx32_m = xa_air_r13sg_sx32_blks(blks, 0, nb, vt, HashMap::new());
                        let wg_df = xa_air_r13sg_wg_direct_p(blks, b, tb, fb, pc);
                        let sink_s_2 = (if (al_truthy(&(wg_df)) && (!(uc_m.get(anm) == 1))) { None } else { nth(12, hit) });
                        let direct_f = if al_truthy(&(wg_df)) {
                            wg_df
                        } else {
                            if sx32_m.contains_key(vnm) {
                                if (uc_m.get(anm) == 1) {
                                    if (kv >= 1) {
                                        if (kv <= 1048576) {
                                            if (sk >= 1) {
                                                if (sk <= 16) {
                                                    {
                                                        let vlm = xa_air_r13nn_vlen_blks(blks, 0, nb, vt, HashMap::new());
                                                        let cmpm = xa_air_r13nn_cmp_blks(blks, 0, nb, HashMap::new());
                                                        let nno = nth(
                                                            2,
                                                            xa_air_r13nn_rpo(rpo, blks, vt, idom, pc, it, cmpm, vlm, HashMap::new(), HashMap::new(), HashMap::new(), None)
                                                        );
                                                        let nnb = nno.get(b);
                                                        ((!nnb.is_none()) && nnb.contains_key(vnm))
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
                        };
                        let src0 = xa_air_inst_src(cins);
                        let tk0 = HashMap::new();
                        let hr = if (!lim_op0.is_none()) {
                            vec![lim_op0, None, hoist_m, tk0]
                        } else {
                            {
                                let nv = xa_air_v_op_arg1(nop);
                                let gn = xa_air_opt_loop_fresh_blk("_r13sg_g_", "", 0, vt, tk0);
                                let t1 = map_put(tk0, gn, true);
                                let dn = xa_air_opt_loop_fresh_blk("_r13sg_d_", "", 0, vt, t1);
                                let t2 = map_put(t1, dn, true);
                                let qn = xa_air_opt_loop_fresh_blk("_r13sg_q_", "", 0, vt, t2);
                                let t3 = map_put(t2, qn, true);
                                let pn = xa_air_opt_loop_fresh_blk("_r13sg_p_", "", 0, vt, t3);
                                let t4 = map_put(t3, pn, true);
                                let ln = xa_air_opt_loop_fresh_blk("_r13sg_l_", "", 0, vt, t4);
                                let t5 = map_put(t4, ln, true);
                                let his = vec![
                                    xa_air_mk_inst(vec![vec![gn, "b1"]], "l.ult", vec![vec![sym("imm-i"), kv], nop], None, src0, None),
                                    xa_air_mk_inst(
                                        vec![vec![dn, "i64"]],
                                        "l.sub",
                                        vec![nop, vec![sym("imm-i"), al_wrap((kv + 1))]],
                                        None,
                                        src0,
                                        None
                                    ),
                                    xa_air_mk_inst(
                                        vec![vec![qn, "i64"]],
                                        "l.shr",
                                        vec![vec![sym("var"), dn], vec![sym("imm-i"), sk]],
                                        None,
                                        src0,
                                        None
                                    ),
                                    xa_air_mk_inst(
                                        vec![vec![pn, "i64"]],
                                        "l.add",
                                        vec![vec![sym("var"), qn], vec![sym("imm-i"), 1]],
                                        None,
                                        src0,
                                        None
                                    ),
                                    xa_air_mk_inst(
                                        vec![vec![ln, "i64"]],
                                        "l.select",
                                        vec![vec![sym("var"), gn], vec![sym("var"), pn], vec![sym("imm-i"), 0]],
                                        None,
                                        src0,
                                        None
                                    )
                                ];
                                let hkey = concat(nv, "#", kv.to_string(), "#", sk.to_string());
                                vec![vec![sym("var"), ln], his, map_put(hoist_m, hkey, ln), t5]
                            }
                        };
                        let lim_op = nth(0, hr);
                        let his = nth(1, hr);
                        let hm1 = nth(2, hr);
                        let tk1 = nth(3, hr);
                        let cnm = xa_air_opt_loop_fresh_blk("_r13sg_c_", "", 0, bi, tk1);
                        let tk2 = map_put(tk1, cnm, true);
                        let ccn = xa_air_opt_loop_fresh_blk("_r13sg_cc_", "", 0, vt, tk2);
                        let tk3 = map_put(tk2, ccn, true);
                        let scn = if al_truthy(&(sink_s_2)) {
                            xa_air_opt_loop_fresh_blk("_r13sg_sc_", "", 0, vt, tk3)
                        } else {
                            None
                        };
                        let tas = xa_air_term_args(tm);
                        let rt = nth(1, tas);
                        let rf = nth(2, tas);
                        let nc = xa_air_mk_inst(
                            xa_air_inst_dsts(cins),
                            "l.ult",
                            vec![vec![sym("var"), vnm], lim_op],
                            None,
                            src0,
                            None
                        );
                        let niv = xa_air_r13sg_rw_iv(iv, 0, iv.len(), ci, ai, si, sink_s_2, nc, None);
                        let ntm = if al_truthy(&(direct_f)) {
                            tm
                        } else {
                            xa_air_mk_term(
                                "br",
                                vec![nth(0, tas), rt, vec![sym("blk-ref"), cnm, None]],
                                xa_air_term_src(tm),
                                xa_air_term_attrs(tm)
                            )
                        };
                        let nblk = xa_air_mk_blk(b, xa_air_blk_name(blk), xa_air_blk_params(blk), niv, ntm, xa_air_blk_attrs(blk));
                        let cb_is = if al_truthy(&(direct_f)) {
                            None
                        } else {
                            if al_truthy(&(sink_s_2)) {
                                vec![
                                    xa_air_mk_inst(
                                        vec![vec![scn, "i64"]],
                                        "l.shl",
                                        vec![vec![sym("var"), vnm], vec![sym("imm-i"), sk]],
                                        None,
                                        xa_air_inst_src(sins),
                                        None
                                    ),
                                    xa_air_mk_inst(
                                        xa_air_inst_dsts(ains),
                                        "l.add",
                                        vec![vec![sym("imm-i"), kv], vec![sym("var"), scn]],
                                        None,
                                        xa_air_inst_src(ains),
                                        None
                                    ),
                                    xa_air_mk_inst(
                                        vec![vec![ccn, "b1"]],
                                        "l.ult",
                                        vec![vec![sym("var"), xa_air_r4_one_dst(ains)], nop],
                                        None,
                                        src0,
                                        None
                                    )
                                ]
                            } else {
                                vec![
                                    ains,
                                    xa_air_mk_inst(
                                        vec![vec![ccn, "b1"]],
                                        "l.ult",
                                        vec![vec![sym("var"), xa_air_r4_one_dst(ains)], nop],
                                        None,
                                        src0,
                                        None
                                    )
                                ]
                            }
                        };
                        let cblk = if al_truthy(&(direct_f)) {
                            None
                        } else {
                            xa_air_mk_blk(
                                nb,
                                cnm,
                                None,
                                xa_air_list_to_vec(cb_is),
                                xa_air_mk_term("br", vec![vec![sym("var"), ccn], rt, rf], src0, None),
                                vec!["cold"]
                            )
                        };
                        let ed0 = if (al_truthy(&(direct_f)) && (!(uc_m.get(anm) == 1))) {
                            xa_air_r13sg_sink_a_fb(map_put(HashMap::new(), b, nblk), blks, fb, ains)
                        } else {
                            map_put(HashMap::new(), b, nblk)
                        };
                        let ed1 = if (!al_truthy(&(sink_s_2))) {
                            ed0
                        } else {
                            {
                                let tblk = al_vec_ref(blks, tb);
                                let tiv = xa_air_blk_insts(tblk);
                                let ntiv = xa_air_list_to_vec(cons(sins, reverse(xa_air_opt_gvn_prefix(tiv, 0, tiv.len(), None))));
                                map_put(ed0, tb, xa_air_mk_blk(
                                    tb,
                                    xa_air_blk_name(tblk),
                                    xa_air_blk_params(tblk),
                                    ntiv,
                                    xa_air_blk_term(tblk),
                                    xa_air_blk_attrs(tblk)
                                ))
                            }
                        };
                        let ed2 = if ((hdb < 0) || his.is_none()) {
                            ed1
                        } else {
                            {
                                let dblk = al_vec_ref(blks, hdb);
                                let div = xa_air_blk_insts(dblk);
                                let ndiv = xa_air_list_to_vec(xa_append_fast(reverse(xa_air_opt_gvn_prefix(div, 0, div.len(), None)), his));
                                map_put(ed1, hdb, xa_air_mk_blk(
                                    hdb,
                                    xa_air_blk_name(dblk),
                                    xa_air_blk_params(dblk),
                                    ndiv,
                                    xa_air_blk_term(dblk),
                                    xa_air_blk_attrs(dblk)
                                ))
                            }
                        };
                        let b1 = xa_air_r2_apply_edits(blks, 0, nb, ed2, None);
                        let b2 = if al_truthy(&(direct_f)) {
                            b1
                        } else {
                            xa_air_list_to_vec(xa_append_fast(reverse(xa_air_opt_gvn_prefix(b1, 0, nb, None)), vec![cblk]))
                        };
                        xa_air_r13sg_rounds(xa_air_opt_rebuild_fn(fn_, b2), al_wrap((rem - 1)), hm1)
                    }
                }
            }
        }
    }
}

pub fn xa_air_opt_r13_scale_guard_fn(fn_: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) {
        fn_
    } else {
        xa_air_r13sg_rounds(fn_, 24, HashMap::new())
    }
}

/// Record `d` in `vlen-m` ONLY when `d = (l.load (type i64) base (i 3))` and `base` is a tagged `val` carrying an explicit
/// typed-vector `(kind i32-vec|i64-vec|f32-vec|f64-vec)` fact in `vt` (so offset 3 is the non-negative length < 2^50).
// local
fn xa_air_r13nn_scan_vlen(iv: Vec<Val>, i: i64, n: i64, vt: Val, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        let ins = al_vec_ref(iv, i);
        let d = xa_air_r4_one_dst(ins);
        let as_ = xa_air_inst_args(ins);
        if ((!d.is_none()) &&
            (xa_air_inst_op(ins).to_string() == "l.load") &&
            (xa_list_len(as_) == 3) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
            ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "i64") &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            ((xa_air_v_op_type(nth(1, as_), vt)).to_string() == "val") &&
            al_truthy(&({
                let kf = xa_air_r6m_kind_fact(xa_air_v_val_facts(xa_air_v_op_arg1(nth(1, as_)), vt));
                if (!kf.is_none()) {
                    {
                        let ks = (nth(1, kf)).to_string();
                        ((ks == "i32-vec") || ((ks == "i64-vec") || ((ks == "f32-vec") || (ks == "f64-vec"))))
                    }
                } else {
                    None
                }
            })) &&
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(2, as_)) == 3)) {
            xa_air_r13nn_scan_vlen(iv, al_wrap((i + 1)), n, vt, map_put(m, d, true))
        } else {
            xa_air_r13nn_scan_vlen(iv, al_wrap((i + 1)), n, vt, m)
        }
    }
}

// local
fn xa_air_r13nn_vlen_blks(blks: Vec<Val>, b: i64, nb: i64, vt: Val, m: Val) -> Val {
    if (b >= nb) {
        m
    } else {
        let iv = xa_air_blk_insts(al_vec_ref(blks, b));
        xa_air_r13nn_vlen_blks(blks, al_wrap((b + 1)), nb, vt, xa_air_r13nn_scan_vlen(iv, 0, iv.len(), vt, m))
    }
}

// local
fn xa_air_r13nn_scan_cmps(iv: Vec<Val>, i: i64, n: i64, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        let ins = al_vec_ref(iv, i);
        let d = xa_air_r4_one_dst(ins);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        if ((!d.is_none()) &&
            (xa_list_len(as_) == 2) &&
            ((op == "l.ult") ||
                (op == "l.ule") ||
                (op == "l.uge") ||
                (op == "l.ge") ||
                (op == "l.lt") ||
                (op == "l.gt"))) {
            xa_air_r13nn_scan_cmps(iv, al_wrap((i + 1)), n, map_put(m, d, vec![op, nth(0, as_), nth(1, as_)]))
        } else {
            xa_air_r13nn_scan_cmps(iv, al_wrap((i + 1)), n, m)
        }
    }
}

// local
fn xa_air_r13nn_cmp_blks(blks: Vec<Val>, b: i64, nb: i64, m: Val) -> Val {
    if (b >= nb) {
        m
    } else {
        let iv = xa_air_blk_insts(al_vec_ref(blks, b));
        xa_air_r13nn_cmp_blks(blks, al_wrap((b + 1)), nb, xa_air_r13nn_scan_cmps(iv, 0, iv.len(), m))
    }
}

// local
fn xa_air_r13nn_edge_add(p: i64, bnm: String, blks: Vec<Val>, vt: Val, cmp_m: Val, vlen_m: Val, nn: Val) -> Val {
    let tm = xa_air_blk_term(al_vec_ref(blks, p));
    if (tm.is_none() ||
        (!(xa_air_term_op(tm).to_string() == "br")) ||
        (!(xa_list_len(xa_air_term_args(tm)) == 3))) {
        nn
    } else {
        let tas = xa_air_term_args(tm);
        let c0 = nth(0, tas);
        let rt = nth(1, tas);
        let rf = nth(2, tas);
        if ((!(al_eq(xa_air_v_op_tag(c0), sym("var")))) ||
            (!(al_eq(xa_air_v_op_tag(rt), sym("blk-ref")))) ||
            (!(al_eq(xa_air_v_op_tag(rf), sym("blk-ref")))) ||
            (xa_air_v_op_arg1(rt).to_string() == xa_air_v_op_arg1(rf).to_string())) {
            nn
        } else {
            let ci = cmp_m.get(xa_air_v_op_arg1(c0));
            let is_t = (xa_air_v_op_arg1(rt).to_string() == bnm);
            let is_f = (xa_air_v_op_arg1(rf).to_string() == bnm);
            if ci.is_none() {
                nn
            } else {
                let cop = nth(0, ci);
                let a0 = nth(1, ci);
                let a1 = nth(2, ci);
                let a0_i64 = (al_eq(xa_air_v_op_tag(a0), sym("var")) && ((xa_air_v_op_type(a0, vt)).to_string() == "i64"));
                if (!al_truthy(&(a0_i64))) {
                    nn
                } else if ((al_truthy(&(is_t)) && (cop == "l.ult")) || (al_truthy(&(is_f)) && (cop == "l.uge"))) {
                    if (al_eq(xa_air_v_op_tag(a1), sym("imm-i")) &&
                        al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a1)))) &&
                        (xa_air_v_op_arg1(a1) > 0) &&
                        (xa_air_v_op_arg1(a1) <= 576460752303423488)) {
                        map_put(nn, xa_air_v_op_arg1(a0), xa_air_v_op_arg1(a1))
                    } else if (al_eq(xa_air_v_op_tag(a1), sym("var")) && vlen_m.contains_key(xa_air_v_op_arg1(a1))) {
                        map_put(nn, xa_air_v_op_arg1(a0), 1125899906842624)
                    } else {
                        nn
                    }
                } else if (al_truthy(&(is_t)) &&
                    (cop == "l.ule") &&
                    al_eq(xa_air_v_op_tag(a1), sym("imm-i")) &&
                    al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a1)))) &&
                    (xa_air_v_op_arg1(a1) >= 0) &&
                    (xa_air_v_op_arg1(a1) < 576460752303423488)) {
                    map_put(nn, xa_air_v_op_arg1(a0), al_wrap((xa_air_v_op_arg1(a1) + 1)))
                } else if (al_truthy(&(is_t)) &&
                    (cop == "l.ge") &&
                    al_eq(xa_air_v_op_tag(a1), sym("imm-i")) &&
                    (xa_air_v_op_arg1(a1) == 0)) {
                    if nn.contains_key(xa_air_v_op_arg1(a0)) {
                        nn
                    } else {
                        map_put(nn, xa_air_v_op_arg1(a0), 0)
                    }
                } else if (al_truthy(&(is_f)) &&
                    (cop == "l.lt") &&
                    al_eq(xa_air_v_op_tag(a1), sym("imm-i")) &&
                    (xa_air_v_op_arg1(a1) == 0)) {
                    if nn.contains_key(xa_air_v_op_arg1(a0)) {
                        nn
                    } else {
                        map_put(nn, xa_air_v_op_arg1(a0), 0)
                    }
                } else {
                    nn
                }
            }
        }
    }
}

// local
fn xa_air_r13nn_op_ub(op: Val, nn: Val) -> Val {
    let tg = xa_air_v_op_tag(op);
    if al_eq(tg, sym("var")) {
        nn.get(xa_air_v_op_arg1(op))
    } else if (al_eq(tg, sym("imm-i")) &&
        al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(op)))) &&
        (xa_air_v_op_arg1(op) >= 0)) {
        if (xa_air_v_op_arg1(op) < 576460752303423488) {
            al_wrap((xa_air_v_op_arg1(op) + 1))
        } else {
            0
        }
    } else {
        None
    }
}

// local
fn xa_air_r13nn_step_iv(iv: Vec<Val>, i: i64, n: i64, vt: Val, nn: Val, tr_m: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        vec![(if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { iv }), nn, tr_m, chg]
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let d = xa_air_r4_one_dst(ins);
        let dty = (if d.is_none() { "" } else { xa_air_v_dst_type(head(xa_air_inst_dsts(ins))).to_string() });
        if ((!d.is_none()) &&
            xa_air_inst_facts(ins).is_none() &&
            ((op == "l.ne") || (op == "l.eq")) &&
            (xa_list_len(as_) == 2) &&
            ((al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                    ((xa_air_v_op_type(nth(0, as_), vt)).to_string() == "i64") &&
                    nn.contains_key(xa_air_v_op_arg1(nth(0, as_))) &&
                    al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
                    al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_))))) &&
                    (xa_air_v_op_arg1(nth(1, as_)) < 0)) ||
                (al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
                    ((xa_air_v_op_type(nth(1, as_), vt)).to_string() == "i64") &&
                    nn.contains_key(xa_air_v_op_arg1(nth(1, as_))) &&
                    al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-i")) &&
                    al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(0, as_))))) &&
                    (xa_air_v_op_arg1(nth(0, as_)) < 0)))) {
            let ni = xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                (if (op == "l.ne") { "l.eq" } else { "l.ne" }),
                vec![vec![sym("imm-i"), 0], vec![sym("imm-i"), 0]],
                None,
                xa_air_inst_src(ins),
                None
            );
            xa_air_r13nn_step_iv(iv, al_wrap((i + 1)), n, vt, nn, tr_m, cons(ni, acc), true)
        } else if ((!d.is_none()) &&
            ((op == "l.fix.word") || (op == "l.val.bits") || (op == "h.refine")) &&
            ((dty == "i64") || (dty == "val")) &&
            (xa_list_len(as_) == 1) &&
            al_eq(xa_air_v_op_tag(head(as_)), sym("var")) &&
            al_truthy(&({
                let sty = (xa_air_v_op_type(head(as_), vt)).to_string();
                ((sty == "i64") || (sty == "val"))
            })) &&
            nn.contains_key(xa_air_v_op_arg1(head(as_)))) {
            xa_air_r13nn_step_iv(iv, al_wrap((i + 1)), n, vt, map_put(nn, d, nn.get(xa_air_v_op_arg1(head(as_)))), tr_m, cons(ins, acc), chg)
        } else if ((!d.is_none()) &&
            (op == "l.trunc") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
            ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "i32") &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            ((xa_air_v_op_type(nth(1, as_), vt)).to_string() == "i64")) {
            let ux = nn.get(xa_air_v_op_arg1(nth(1, as_)));
            xa_air_r13nn_step_iv(iv, al_wrap((i + 1)), n, vt, nn, (if ((!ux.is_none()) && (ux > 0) && (ux <= 2147483648)) { map_put(tr_m, d, ux) } else { tr_m }), cons(ins, acc), chg)
        } else if ((!d.is_none()) &&
            (op == "l.sext") &&
            (dty == "i64") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
            ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "i64") &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            tr_m.contains_key(xa_air_v_op_arg1(nth(1, as_)))) {
            xa_air_r13nn_step_iv(iv, al_wrap((i + 1)), n, vt, map_put(nn, d, tr_m.get(xa_air_v_op_arg1(nth(1, as_)))), tr_m, cons(ins, acc), chg)
        } else if ((!d.is_none()) &&
            (op == "l.sar") &&
            (dty == "i64") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            ((xa_air_v_op_type(nth(0, as_), vt)).to_string() == "i64") &&
            nn.contains_key(xa_air_v_op_arg1(nth(0, as_))) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_))))) &&
            (xa_air_v_op_arg1(nth(1, as_)) >= 0) &&
            (xa_air_v_op_arg1(nth(1, as_)) <= 62)) {
            let ux = nn.get(xa_air_v_op_arg1(nth(0, as_)));
            let k = xa_air_v_op_arg1(nth(1, as_));
            let u1 = (if (ux > 0) { al_wrap(((al_wrap((ux - 1)) >> (k & 63)) + 1)) } else { 0 });
            xa_air_r13nn_step_iv(iv, al_wrap((i + 1)), n, vt, map_put(nn, d, u1), tr_m, cons(ins, acc), chg)
        } else if ((!d.is_none()) &&
            (op == "l.shr") &&
            (dty == "i64") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_))))) &&
            (xa_air_v_op_arg1(nth(1, as_)) >= 1) &&
            (xa_air_v_op_arg1(nth(1, as_)) <= 63)) {
            let k = xa_air_v_op_arg1(nth(1, as_));
            let u1 = (if (k >= 5) { al_wrap((1 << (al_wrap((64 - k)) & 63))) } else { 0 });
            xa_air_r13nn_step_iv(iv, al_wrap((i + 1)), n, vt, map_put(nn, d, u1), tr_m, cons(ins, acc), chg)
        } else if ((!d.is_none()) &&
            (op == "l.shl") &&
            (dty == "i64") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            ((xa_air_v_op_type(nth(0, as_), vt)).to_string() == "i64") &&
            nn.contains_key(xa_air_v_op_arg1(nth(0, as_))) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_))))) &&
            (xa_air_v_op_arg1(nth(1, as_)) >= 0) &&
            (xa_air_v_op_arg1(nth(1, as_)) <= 16)) {
            let ux = nn.get(xa_air_v_op_arg1(nth(0, as_)));
            let k = xa_air_v_op_arg1(nth(1, as_));
            xa_air_r13nn_step_iv(iv, al_wrap((i + 1)), n, vt, if ((ux > 0) && (ux <= (576460752303423488 >> (k & 63)))) {
                map_put(nn, d, al_wrap((al_wrap((al_wrap((ux - 1)) << (k & 63))) + 1)))
            } else {
                nn
            }, tr_m, cons(ins, acc), chg)
        } else if ((!d.is_none()) && (op == "l.and") && (dty == "i64") && (xa_list_len(as_) == 2)) {
            let m0 = (if (al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
                al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_))))) &&
                (xa_air_v_op_arg1(nth(1, as_)) >= 0) &&
                (xa_air_v_op_arg1(nth(1, as_)) <= 1073741824)) { xa_air_v_op_arg1(nth(1, as_)) } else { (if (al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-i")) &&
                al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(0, as_))))) &&
                (xa_air_v_op_arg1(nth(0, as_)) >= 0) &&
                (xa_air_v_op_arg1(nth(0, as_)) <= 1073741824)) { xa_air_v_op_arg1(nth(0, as_)) } else { -1 }) });
            xa_air_r13nn_step_iv(iv, al_wrap((i + 1)), n, vt, (if (m0 >= 0) { map_put(nn, d, al_wrap((m0 + 1))) } else { nn }), tr_m, cons(ins, acc), chg)
        } else if ((!d.is_none()) && (op == "l.select") && (dty == "i64") && (xa_list_len(as_) == 3)) {
            let ua = xa_air_r13nn_op_ub(nth(1, as_), nn);
            let ub = xa_air_r13nn_op_ub(nth(2, as_), nn);
            if ((!ua.is_none()) && (!ub.is_none())) {
                let u1 = (if ((ua > 0) && (ub > 0)) { (if (ua > ub) { ua } else { ub }) } else { 0 });
                xa_air_r13nn_step_iv(iv, al_wrap((i + 1)), n, vt, map_put(nn, d, u1), tr_m, cons(ins, acc), chg)
            } else {
                xa_air_r13nn_step_iv(iv, al_wrap((i + 1)), n, vt, nn, tr_m, cons(ins, acc), chg)
            }
        } else {
            xa_air_r13nn_step_iv(iv, al_wrap((i + 1)), n, vt, nn, tr_m, cons(ins, acc), chg)
        }
    }
}

// local
fn xa_air_r13nn_rpo(rpo: Val, blks: Vec<Val>, vt: Val, idom: Val, pc: Val, it: Val, cmp_m: Val, vlen_m: Val, nn_out: Val, tr_out: Val, ed: Val, chg: Val) -> Val {
    if rpo.is_none() {
        vec![ed, chg, nn_out]
    } else {
        let b = head(rpo);
        let blk = al_vec_ref(blks, b);
        let bnm = xa_air_blk_name(blk).to_string();
        let p = (if (b == 0) { -1 } else { xa_air_r13_idom_get(idom, b) });
        let it_p = it.contains_key(bnm);
        let nn0 = if (al_truthy(&(it_p)) || (b <= 0) || p.is_none() || (p < 0)) {
            HashMap::new()
        } else {
            al_or(nn_out.get(p), || HashMap::new())
        };
        let tr0 = if (al_truthy(&(it_p)) || (b <= 0) || p.is_none() || (p < 0)) {
            HashMap::new()
        } else {
            al_or(tr_out.get(p), || HashMap::new())
        };
        let nn1 = if ((!al_truthy(&(it_p))) && (b > 0) && (!p.is_none()) && (p >= 0) && (pc.get(b) == 1)) {
            xa_air_r13nn_edge_add(p, bnm, blks, vt, cmp_m, vlen_m, nn0)
        } else {
            nn0
        };
        let iv = xa_air_blk_insts(blk);
        let st = xa_air_r13nn_step_iv(iv, 0, iv.len(), vt, nn1, tr0, None, None);
        let bchg = nth(3, st);
        let ed1 = if al_truthy(&(bchg)) {
            map_put(ed, b, xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                nth(0, st),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            ))
        } else {
            ed
        };
        xa_air_r13nn_rpo(tail(rpo), blks, vt, idom, pc, it, cmp_m, vlen_m, map_put(nn_out, b, nth(1, st)), map_put(tr_out, b, nth(2, st)), ed1, (if al_truthy(&(chg)) { chg } else { bchg }))
    }
}

// local
fn xa_air_r13bp_param_idx(ps: Val, nm: String, idx: i64) -> Val {
    if ps.is_none() {
        -1
    } else if (xa_air_v_param_name(head(ps)) == nm) {
        idx
    } else {
        xa_air_r13bp_param_idx(tail(ps), nm, al_wrap((idx + 1)))
    }
}

// local
fn xa_air_r13bp_match_hdr(blks: Vec<Val>, h: i64, nb: i64, bi: Val, pc: Val, uc_m: Val, it: Val) -> Val {
    let blk = al_vec_ref(blks, h);
    let hnm = xa_air_blk_name(blk).to_string();
    let ats = xa_air_blk_attrs(blk);
    let ps = xa_air_blk_params(blk);
    let iv = xa_air_blk_insts(blk);
    let tm = xa_air_blk_term(blk);
    if ((h <= 0) ||
        ps.is_none() ||
        (!(iv.len() == 1)) ||
        tm.is_none() ||
        it.contains_key(hnm) ||
        al_truthy(&(xa_air_v_has_attr_p(ats, "cold"))) ||
        al_truthy(&(xa_air_v_has_attr_p(ats, "pwf-cold"))) ||
        al_truthy(&(xa_air_v_has_attr_p(ats, "handler"))) ||
        (!(xa_air_term_op(tm).to_string() == "br")) ||
        (!(xa_list_len(xa_air_term_args(tm)) == 3))) {
        None
    } else {
        let ins = iv[0];
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let cd = xa_air_r4_one_dst(ins);
        let tas = xa_air_term_args(tm);
        let c0 = nth(0, tas);
        let rt = nth(1, tas);
        let rf = nth(2, tas);
        if (cd.is_none() ||
            (!xa_air_inst_facts(ins).is_none()) ||
            (!(uc_m.get(cd) == 1)) ||
            (!(al_eq(xa_air_v_op_tag(c0), sym("var")))) ||
            (!(xa_air_v_op_arg1(c0) == cd)) ||
            (!(al_eq(xa_air_v_op_tag(rt), sym("blk-ref")))) ||
            (!(al_eq(xa_air_v_op_tag(rf), sym("blk-ref")))) ||
            (!xa_air_v_op_arg2(rt).is_none()) ||
            (!xa_air_v_op_arg2(rf).is_none()) ||
            (!(xa_list_len(as_) == 2)) ||
            (!(al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")))) ||
            (!(al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")))) ||
            (!(al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))))))) {
            None
        } else {
            let pidx = xa_air_r13bp_param_idx(ps, xa_air_v_op_arg1(nth(0, as_)), 0);
            let kv = xa_air_v_op_arg1(nth(1, as_));
            let tb = bi.get(xa_air_v_op_arg1(rt).to_string());
            let fb = bi.get(xa_air_v_op_arg1(rf).to_string());
            if ((pidx < 0) ||
                (!((xa_air_v_param_type(nth(pidx, ps))).to_string() == "i64")) ||
                tb.is_none() ||
                fb.is_none() ||
                (tb <= 0) ||
                (fb <= 0) ||
                (tb == fb) ||
                (tb == h) ||
                (fb == h)) {
                None
            } else {
                let spec = (if ((op == "l.eq") && (kv < 0)) { vec![sym("nn"), fb, None, 0] } else { (if ((op == "l.ne") && (kv < 0)) { vec![sym("nn"), tb, true, 0] } else { (if ((op == "l.ult") && (kv > 0) && (kv <= 576460752303423488)) { vec![sym("ult"), tb, true, kv] } else { None }) }) });
                if spec.is_none() {
                    None
                } else {
                    let bb = nth(1, spec);
                    let ob = (if al_truthy(&(nth(2, spec))) { fb } else { tb });
                    let bblk = al_vec_ref(blks, bb);
                    let bbnm = xa_air_blk_name(bblk).to_string();
                    let bats = xa_air_blk_attrs(bblk);
                    if ((pc.get(bb) == 1) &&
                        (!it.contains_key(bbnm)) &&
                        xa_air_blk_params(bblk).is_none() &&
                        (!(al_truthy(&(xa_air_v_has_attr_p(bats, "handler"))))) &&
                        (!(al_truthy(&(xa_air_v_has_attr_p(bats, "cold"))))) &&
                        (!(al_truthy(&(xa_air_v_has_attr_p(bats, "pwf-cold")))))) {
                        vec![h, bb, nth(0, spec), nth(2, spec), nth(3, spec), pidx, ob]
                    } else {
                        None
                    }
                }
            }
        }
    }
}

// local
fn xa_air_r13bp_edge_ok_p(arg: Val, kind: Val, lim: i64, nn: Val) -> Val {
    let ub = xa_air_r13nn_op_ub(arg, nn);
    if ub.is_none() {
        None
    } else if al_eq(kind, sym("nn")) {
        true
    } else {
        ((ub > 0) && (ub <= lim))
    }
}

/// Only collect loop-backedge predecessors `p` strictly dominated by `h` so `h` stays reachable and dominating.
// local
fn xa_air_r13bp_collect_preds(blks: Vec<Val>, p: i64, nb: i64, h: i64, hnm: String, np: i64, pidx: i64, kind: Val, lim: i64, idom: Val, nn_out: Val, acc: Val) -> Val {
    if (p >= nb) {
        reverse(acc)
    } else {
        let blk = al_vec_ref(blks, p);
        let tm = xa_air_blk_term(blk);
        if ((!(p == h)) &&
            al_truthy(&(xa_air_r13_dom_p(idom, h, p, nb))) &&
            (!tm.is_none()) &&
            (xa_air_term_op(tm).to_string() == "jump") &&
            (xa_list_len(xa_air_term_args(tm)) == 1) &&
            al_truthy(&({
                let ref_ = head(xa_air_term_args(tm));
                if al_eq(xa_air_v_op_tag(ref_), sym("blk-ref")) {
                    if (xa_air_v_op_arg1(ref_).to_string() == hnm) {
                        if (xa_list_len(xa_air_v_op_arg2(ref_)) == np) {
                            xa_air_r13bp_edge_ok_p(nth(pidx, xa_air_v_op_arg2(ref_)), kind, lim, al_or(nn_out.get(p), || HashMap::new()))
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
            xa_air_r13bp_collect_preds(blks, al_wrap((p + 1)), nb, h, hnm, np, pidx, kind, lim, idom, nn_out, cons(p, acc))
        } else {
            xa_air_r13bp_collect_preds(blks, al_wrap((p + 1)), nb, h, hnm, np, pidx, kind, lim, idom, nn_out, acc)
        }
    }
}

/// Verify every use of `pnm` outside `h` is either dominated by `bb` (so renamed to `bb`'s fresh param) or dominated
/// by `ob` when `pc[ob] == 1` (sole pred `h`): since `ob` dominates `k` in the original CFG, no path from `bb` can
/// reach `k` without visiting `ob`, and `pc[ob] == 1` forces every visit to `ob` through `h` (binding fresh `h` params).
// local
fn xa_air_r13bp_var_uses_ok_p(blks: Vec<Val>, k: i64, nb: i64, h: i64, bb: i64, ob: i64, ob_sp_p: Val, pnm: String, idom: Val) -> Val {
    if (k >= nb) {
        true
    } else if (k == h) {
        xa_air_r13bp_var_uses_ok_p(blks, al_wrap((k + 1)), nb, h, bb, ob, ob_sp_p, pnm, idom)
    } else if (!(al_truthy(&(xa_air_r13_blk_uses_var_p(al_vec_ref(blks, k), pnm))))) {
        xa_air_r13bp_var_uses_ok_p(blks, al_wrap((k + 1)), nb, h, bb, ob, ob_sp_p, pnm, idom)
    } else if (al_truthy(&(xa_air_r13_dom_p(idom, bb, k, nb))) ||
        (al_truthy(&(ob_sp_p)) && al_truthy(&(xa_air_r13_dom_p(idom, ob, k, nb))))) {
        xa_air_r13bp_var_uses_ok_p(blks, al_wrap((k + 1)), nb, h, bb, ob, ob_sp_p, pnm, idom)
    } else {
        None
    }
}

// local
fn xa_air_r13bp_ps_uses_ok_p(ps: Val, blks: Vec<Val>, nb: i64, h: i64, bb: i64, ob: i64, ob_sp_p: Val, idom: Val) -> Val {
    if ps.is_none() {
        true
    } else if al_truthy(&(xa_air_r13bp_var_uses_ok_p(blks, 0, nb, h, bb, ob, ob_sp_p, xa_air_v_param_name(head(ps)), idom))) {
        xa_air_r13bp_ps_uses_ok_p(tail(ps), blks, nb, h, bb, ob, ob_sp_p, idom)
    } else {
        None
    }
}

// local
fn xa_air_r13bp_mk_ps(ps: Val, idx: i64, vt: Val, tk: Val, nps: Val, sub_m: Val, vops: Val) -> Val {
    if ps.is_none() {
        vec![reverse(nps), sub_m, reverse(vops)]
    } else {
        let p = head(ps);
        let pnm = xa_air_v_param_name(p);
        let nnm = xa_air_opt_loop_fresh_blk("_r13bp_", concat(idx.to_string(), "_"), 0, vt, tk);
        let np = if (xa_list_len(p) >= 3) {
            vec![nnm, xa_air_v_param_type(p), nth(2, p)]
        } else {
            vec![nnm, xa_air_v_param_type(p)]
        };
        xa_air_r13bp_mk_ps(tail(ps), al_wrap((idx + 1)), vt, map_put(tk, nnm, true), cons(np, nps), map_put(sub_m, pnm, vec![sym("var"), nnm]), cons(vec![sym("var"), pnm], vops))
    }
}

// local
fn xa_air_r13bp_dom_sub_blks(blks: Vec<Val>, b: i64, nb: i64, bb: i64, idom: Val, sub_m: Val, ed: Val) -> Val {
    if (b >= nb) {
        ed
    } else if (!(al_truthy(&(xa_air_r13_dom_p(idom, bb, b, nb))))) {
        xa_air_r13bp_dom_sub_blks(blks, al_wrap((b + 1)), nb, bb, idom, sub_m, ed)
    } else {
        let blk = (if ed.contains_key(b) { ed.get(b) } else { al_vec_ref(blks, b) });
        let iv = xa_air_blk_insts(blk);
        let tm = xa_air_blk_term(blk);
        let niv = xa_air_r2rl_sub_insts(iv, sub_m);
        let ntm = if tm.is_none() {
            None
        } else {
            xa_air_mk_term(
                xa_air_term_op(tm),
                xa_air_opt_subst_ops(xa_air_term_args(tm), sub_m, None),
                xa_air_term_src(tm),
                xa_air_term_attrs(tm)
            )
        };
        xa_air_r13bp_dom_sub_blks(blks, al_wrap((b + 1)), nb, bb, idom, sub_m, map_put(ed, b, xa_air_mk_blk(b, xa_air_blk_name(blk), xa_air_blk_params(blk), niv, ntm, xa_air_blk_attrs(blk))))
    }
}

// local
fn xa_air_r13bp_rw_preds(preds: Val, blks: Vec<Val>, bbnm: String, ed: Val) -> Val {
    if preds.is_none() {
        ed
    } else {
        let p = head(preds);
        let blk = (if ed.contains_key(p) { ed.get(p) } else { al_vec_ref(blks, p) });
        let tm = xa_air_blk_term(blk);
        let args = xa_air_v_op_arg2(head(xa_air_term_args(tm)));
        let ntm = xa_air_mk_term(
            "jump",
            vec![vec![sym("blk-ref"), bbnm, args]],
            xa_air_term_src(tm),
            xa_air_term_attrs(tm)
        );
        xa_air_r13bp_rw_preds(tail(preds), blks, bbnm, map_put(ed, p, xa_air_mk_blk(
            p,
            xa_air_blk_name(blk),
            xa_air_blk_params(blk),
            xa_air_blk_insts(blk),
            ntm,
            xa_air_blk_attrs(blk)
        )))
    }
}

// local
fn xa_air_r13bp_find(blks: Vec<Val>, h: i64, nb: i64, bi: Val, pc: Val, uc_m: Val, it: Val, idom: Val, nn_out: Val) -> Val {
    if (h >= nb) {
        None
    } else {
        let hm = xa_air_r13bp_match_hdr(blks, h, nb, bi, pc, uc_m, it);
        if hm.is_none() {
            xa_air_r13bp_find(blks, al_wrap((h + 1)), nb, bi, pc, uc_m, it, idom, nn_out)
        } else {
            let hblk = al_vec_ref(blks, h);
            let hnm = xa_air_blk_name(hblk).to_string();
            let hps = xa_air_blk_params(hblk);
            let np = xa_list_len(hps);
            let bb = nth(1, hm);
            let ob = nth(6, hm);
            let ob_sp_p = (pc.get(ob) == 1);
            let preds = if al_truthy(&(xa_air_r13bp_ps_uses_ok_p(hps, blks, nb, h, bb, ob, ob_sp_p, idom))) {
                xa_air_r13bp_collect_preds(blks, 0, nb, h, hnm, np, nth(5, hm), nth(2, hm), nth(4, hm), idom, nn_out, None)
            } else {
                None
            };
            if preds.is_none() {
                xa_air_r13bp_find(blks, al_wrap((h + 1)), nb, bi, pc, uc_m, it, idom, nn_out)
            } else {
                cons(hm, preds)
            }
        }
    }
}

// local
fn xa_air_r13bp_rounds(fn_: Val, rem: i64) -> Val {
    if (rem <= 0) {
        fn_
    } else {
        let f0 = xa_air_opt_l_cfg_dce(fn_);
        let blks = xa_air_fn_blocks(f0);
        let nb = blks.len();
        if ((nb < 3) || (!(al_truthy(&(xa_air_r4_no_reg_p(blks, 0, nb)))))) {
            fn_
        } else {
            let bi = xa_air_fn_blkidx(f0);
            let vt = xa_air_fn_valtbl(f0);
            let pri = xa_air_opt_blks_pri(blks, bi);
            let rpo = nth(1, pri);
            let idom = nth(2, pri);
            if (!(xa_list_len(rpo) == nb)) {
                fn_
            } else {
                let it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, HashMap::new());
                if (it.len() > 0) {
                    fn_
                } else {
                    let pc = xa_air_opt_l_dp_pred_counts(blks, 0, nb, bi, HashMap::new());
                    let uc_m = xa_air_r5_uc_blks(blks, 0, nb, HashMap::new());
                    let vlen_m = xa_air_r13nn_vlen_blks(blks, 0, nb, vt, HashMap::new());
                    let cmp_m = xa_air_r13nn_cmp_blks(blks, 0, nb, HashMap::new());
                    let r0 = xa_air_r13nn_rpo(rpo, blks, vt, idom, pc, it, cmp_m, vlen_m, HashMap::new(), HashMap::new(), HashMap::new(), None);
                    let nn_out = nth(2, r0);
                    if al_truthy(&(nth(1, r0))) {
                        xa_air_r13bp_rounds(xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(f0, xa_air_r2_apply_edits(blks, 0, nb, nth(0, r0), None))), al_wrap((rem - 1)))
                    } else {
                        let hit = xa_air_r13bp_find(blks, 1, nb, bi, pc, uc_m, it, idom, nn_out);
                        if hit.is_none() {
                            fn_
                        } else {
                            let hm = head(hit);
                            let preds = tail(hit);
                            let h = nth(0, hm);
                            let bb = nth(1, hm);
                            let is_t = nth(3, hm);
                            let hblk = al_vec_ref(blks, h);
                            let bblk = al_vec_ref(blks, bb);
                            let bbnm = xa_air_blk_name(bblk).to_string();
                            let hps = xa_air_blk_params(hblk);
                            let pr = xa_air_r13bp_mk_ps(hps, 0, vt, HashMap::new(), None, HashMap::new(), None);
                            let nps = nth(0, pr);
                            let sub_m = nth(1, pr);
                            let vops = nth(2, pr);
                            if (!(al_truthy(&(xa_air_r2u_facts_clean_p(f0, blks, sub_m))))) {
                                fn_
                            } else {
                                let htm = xa_air_blk_term(hblk);
                                let htas = xa_air_term_args(htm);
                                let bref = vec![sym("blk-ref"), bbnm, vops];
                                let nhtas = if al_truthy(&(is_t)) {
                                    vec![nth(0, htas), bref, nth(2, htas)]
                                } else {
                                    vec![nth(0, htas), nth(1, htas), bref]
                                };
                                let nhtm = xa_air_mk_term("br", nhtas, xa_air_term_src(htm), xa_air_term_attrs(htm));
                                let nhblk = xa_air_mk_blk(h, xa_air_blk_name(hblk), hps, xa_air_blk_insts(hblk), nhtm, xa_air_blk_attrs(hblk));
                                let bats0 = xa_air_blk_attrs(bblk);
                                let bats1 = if (al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(hblk), "loop-header"))) &&
                                        (!(al_truthy(&(xa_air_v_has_attr_p(bats0, "loop-header")))))) {
                                    cons("loop-header", bats0)
                                } else {
                                    bats0
                                };
                                let nbblk0 = xa_air_mk_blk(bb, xa_air_blk_name(bblk), nps, xa_air_blk_insts(bblk), xa_air_blk_term(bblk), bats1);
                                let ed0 = map_put(map_put(HashMap::new(), h, nhblk), bb, nbblk0);
                                let ed1 = xa_air_r13bp_rw_preds(preds, blks, bbnm, ed0);
                                let ed2 = xa_air_r13bp_dom_sub_blks(blks, 0, nb, bb, idom, sub_m, ed1);
                                let b1 = xa_air_r2_apply_edits(blks, 0, nb, ed2, None);
                                xa_air_r13bp_rounds(xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(f0, b1)), al_wrap((rem - 1)))
                            }
                        }
                    }
                }
            }
        }
    }
}

pub fn xa_air_opt_r13_nonneg_ne_neg_fn(fn_: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) {
        fn_
    } else {
        xa_air_r13bp_rounds(fn_, 4)
    }
}

pub fn xa_air_opt_r13_nonneg_ne_neg_text(src: String) -> Val {
    let pr = xa_air_parse_str(src);
    if head(pr).is_none() {
        panic!("{}", tail(pr));
    } else {
        let m = tail(pr);
        let f = head(xa_air_mod_funcs(m));
        let f1 = xa_air_opt_r13_nonneg_ne_neg_fn(f);
        xa_air_print_mod(xa_air_mk_mod(xa_air_mod_name(m), xa_air_mod_data(m), vec![f1], xa_air_mod_attrs(m)))
    }
}

// local
fn xa_air_r14du_has_fix_p(fs: Val) -> Val {
    if fs.is_none() {
        None
    } else if ((!pairp(head(fs))) && (head(fs).to_string() == "fix")) {
        true
    } else {
        xa_air_r14du_has_fix_p(tail(fs))
    }
}

// local
fn xa_air_r14du_m8_op_p(op: Val, m8_m: Val) -> Val {
    let tg = xa_air_v_op_tag(op);
    if (al_eq(tg, sym("var")) && m8_m.contains_key(xa_air_v_op_arg1(op))) {
        true
    } else {
        if al_eq(tg, sym("imm-i")) {
            if al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(op)))) {
                ((xa_air_v_op_arg1(op) & 7) == 0)
            } else {
                None
            }
        } else {
            None
        }
    }
}

// local
fn xa_air_r14du_lim_ok_p(op: Val, vlen_m: Val) -> Val {
    let tg = xa_air_v_op_tag(op);
    if (al_eq(tg, sym("var")) && vlen_m.contains_key(xa_air_v_op_arg1(op))) {
        true
    } else {
        if al_eq(tg, sym("imm-i")) {
            if al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(op)))) {
                ((xa_air_v_op_arg1(op) >= 0) && (xa_air_v_op_arg1(op) <= 72057594037927936))
            } else {
                None
            }
        } else {
            None
        }
    }
}

// local
fn xa_air_r14du_scan_iv(iv: Vec<Val>, i: i64, n: i64, vt: Val, m8_m: Val, vlen_m: Val, uge_m: Val, sub_m: Val, sar3_m: Val, ult_m: Val, add8_m: Val, addl_m: Val, ult2_m: Val) -> Val {
    if (i >= n) {
        vec![m8_m, vlen_m, uge_m, sub_m, sar3_m, ult_m, add8_m, addl_m, ult2_m]
    } else {
        let ins = al_vec_ref(iv, i);
        let d = xa_air_r4_one_dst(ins);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let dty = (if d.is_none() { "" } else { xa_air_v_dst_type(head(xa_air_inst_dsts(ins))).to_string() });
        if d.is_none() {
            xa_air_r14du_scan_iv(iv, al_wrap((i + 1)), n, vt, m8_m, vlen_m, uge_m, sub_m, sar3_m, ult_m, add8_m, addl_m, ult2_m)
        } else if ((op == "l.val.bits") &&
            (dty == "i64") &&
            (xa_list_len(as_) == 1) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            al_truthy(&(xa_air_r14du_has_fix_p(xa_air_v_val_facts(xa_air_v_op_arg1(nth(0, as_)), vt))))) {
            xa_air_r14du_scan_iv(iv, al_wrap((i + 1)), n, vt, map_put(m8_m, d, true), vlen_m, uge_m, sub_m, sar3_m, ult_m, add8_m, addl_m, ult2_m)
        } else if ((op == "l.shl") &&
            (dty == "i64") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_))))) &&
            (xa_air_v_op_arg1(nth(1, as_)) >= 3) &&
            (xa_air_v_op_arg1(nth(1, as_)) <= 63)) {
            xa_air_r14du_scan_iv(iv, al_wrap((i + 1)), n, vt, map_put(m8_m, d, true), vlen_m, uge_m, sub_m, sar3_m, ult_m, add8_m, addl_m, ult2_m)
        } else if (((op == "l.add") || (op == "l.sub")) && (dty == "i64") && (xa_list_len(as_) == 2)) {
            let a0 = nth(0, as_);
            let a1 = nth(1, as_);
            let m81 = if (al_truthy(&(xa_air_r14du_m8_op_p(a0, m8_m))) && al_truthy(&(xa_air_r14du_m8_op_p(a1, m8_m)))) {
                map_put(m8_m, d, true)
            } else {
                m8_m
            };
            let sub1 = if ((op == "l.sub") &&
                    al_eq(xa_air_v_op_tag(a0), sym("var")) &&
                    vlen_m.contains_key(xa_air_v_op_arg1(a0)) &&
                    al_eq(xa_air_v_op_tag(a1), sym("imm-i")) &&
                    al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a1)))) &&
                    (xa_air_v_op_arg1(a1) >= 0) &&
                    (xa_air_v_op_arg1(a1) <= 1048576)) {
                map_put(sub_m, d, cons(xa_air_v_op_arg1(a0), xa_air_v_op_arg1(a1)))
            } else {
                sub_m
            };
            let a81 = if (op == "l.add") {
                (if (al_eq(xa_air_v_op_tag(a0), sym("var")) &&
                    m8_m.contains_key(xa_air_v_op_arg1(a0)) &&
                    al_eq(xa_air_v_op_tag(a1), sym("imm-i")) &&
                    al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a1)))) &&
                    (xa_air_v_op_arg1(a1) >= 0) &&
                    (xa_air_v_op_arg1(a1) <= 8388608) &&
                    ((xa_air_v_op_arg1(a1) & 7) == 0)) { map_put(add8_m, d, vec![xa_air_v_op_arg1(a0), (xa_air_v_op_arg1(a1) >> 3)]) } else { (if (al_eq(xa_air_v_op_tag(a1), sym("var")) &&
                    m8_m.contains_key(xa_air_v_op_arg1(a1)) &&
                    al_eq(xa_air_v_op_tag(a0), sym("imm-i")) &&
                    al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a0)))) &&
                    (xa_air_v_op_arg1(a0) >= 0) &&
                    (xa_air_v_op_arg1(a0) <= 8388608) &&
                    ((xa_air_v_op_arg1(a0) & 7) == 0)) { map_put(add8_m, d, vec![xa_air_v_op_arg1(a1), (xa_air_v_op_arg1(a0) >> 3)]) } else { add8_m }) })
            } else {
                add8_m
            };
            let al1 = if (op == "l.add") {
                (if (al_eq(xa_air_v_op_tag(a0), sym("var")) &&
                    sar3_m.contains_key(xa_air_v_op_arg1(a0)) &&
                    al_truthy(&(xa_air_r14du_lim_ok_p(a1, vlen_m)))) { map_put(addl_m, d, vec![xa_air_v_op_arg1(a0), a1]) } else { (if (al_eq(xa_air_v_op_tag(a1), sym("var")) &&
                    sar3_m.contains_key(xa_air_v_op_arg1(a1)) &&
                    al_truthy(&(xa_air_r14du_lim_ok_p(a0, vlen_m)))) { map_put(addl_m, d, vec![xa_air_v_op_arg1(a1), a0]) } else { addl_m }) })
            } else {
                addl_m
            };
            xa_air_r14du_scan_iv(iv, al_wrap((i + 1)), n, vt, m81, vlen_m, uge_m, sub1, sar3_m, ult_m, a81, al1, ult2_m)
        } else if ((op == "l.uge") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            vlen_m.contains_key(xa_air_v_op_arg1(nth(0, as_))) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_))))) &&
            (xa_air_v_op_arg1(nth(1, as_)) >= 0) &&
            (xa_air_v_op_arg1(nth(1, as_)) <= 1048576)) {
            xa_air_r14du_scan_iv(iv, al_wrap((i + 1)), n, vt, m8_m, vlen_m, map_put(uge_m, d, cons(xa_air_v_op_arg1(nth(0, as_)), xa_air_v_op_arg1(nth(1, as_)))), sub_m, sar3_m, ult_m, add8_m, addl_m, ult2_m)
        } else if ((op == "l.select") &&
            (dty == "i64") &&
            (xa_list_len(as_) == 3) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            uge_m.contains_key(xa_air_v_op_arg1(nth(0, as_))) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            sub_m.contains_key(xa_air_v_op_arg1(nth(1, as_))) &&
            (uge_m.get(xa_air_v_op_arg1(nth(0, as_))) == sub_m.get(xa_air_v_op_arg1(nth(1, as_)))) &&
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(2, as_)) == 0)) {
            xa_air_r14du_scan_iv(iv, al_wrap((i + 1)), n, vt, m8_m, map_put(vlen_m, d, true), uge_m, sub_m, sar3_m, ult_m, add8_m, addl_m, ult2_m)
        } else if ((op == "l.sar") &&
            (dty == "i64") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            m8_m.contains_key(xa_air_v_op_arg1(nth(0, as_))) &&
            ((xa_air_v_op_type(nth(0, as_), vt)).to_string() == "i64") &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == 3)) {
            xa_air_r14du_scan_iv(iv, al_wrap((i + 1)), n, vt, m8_m, vlen_m, uge_m, sub_m, map_put(sar3_m, d, xa_air_v_op_arg1(nth(0, as_))), ult_m, add8_m, addl_m, ult2_m)
        } else if ((op == "l.ult") && (xa_list_len(as_) == 2) && al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var"))) {
            let a0nm = xa_air_v_op_arg1(nth(0, as_));
            let o1 = nth(1, as_);
            let u1 = if (sar3_m.contains_key(a0nm) && al_truthy(&(xa_air_r14du_lim_ok_p(o1, vlen_m)))) {
                map_put(ult_m, d, vec![sar3_m.get(a0nm), a0nm, o1])
            } else {
                ult_m
            };
            let al = addl_m.get(a0nm);
            let u2 = (if ((!al.is_none()) && (nth(1, al) == o1)) { map_put(ult2_m, d, al) } else { ult2_m });
            xa_air_r14du_scan_iv(iv, al_wrap((i + 1)), n, vt, m8_m, vlen_m, uge_m, sub_m, sar3_m, u1, add8_m, addl_m, u2)
        } else {
            xa_air_r14du_scan_iv(iv, al_wrap((i + 1)), n, vt, m8_m, vlen_m, uge_m, sub_m, sar3_m, ult_m, add8_m, addl_m, ult2_m)
        }
    }
}

// local
fn xa_air_r14du_scan_rpo(rpo: Val, blks: Vec<Val>, vt: Val, m8_m: Val, vlen_m: Val, uge_m: Val, sub_m: Val, sar3_m: Val, ult_m: Val, add8_m: Val, addl_m: Val, ult2_m: Val) -> Val {
    if rpo.is_none() {
        vec![ult_m, add8_m, ult2_m]
    } else {
        let iv = xa_air_blk_insts(al_vec_ref(blks, head(rpo)));
        let r = xa_air_r14du_scan_iv(iv, 0, iv.len(), vt, m8_m, vlen_m, uge_m, sub_m, sar3_m, ult_m, add8_m, addl_m, ult2_m);
        xa_air_r14du_scan_rpo(tail(rpo), blks, vt, nth(0, r), nth(1, r), nth(2, r), nth(3, r), nth(4, r), nth(5, r), nth(6, r), nth(7, r), nth(8, r))
    }
}

/// Verify 2-pred negative-wrap diamond `p -> b` + `p -> neg -> b` proving `-L <= s < L <= 2^56` at `b`!
// local
fn xa_air_r14du_neg_diamond_p(p: i64, b: i64, bnm: String, rf: Val, blks: Vec<Val>, bi: Val, pc: Val, ult2_m: Val, snm: String, nop: Val) -> Val {
    let nnm = xa_air_v_op_arg1(rf).to_string();
    let neg = bi.get(nnm);
    if (neg.is_none() ||
        (neg == b) ||
        (neg == p) ||
        (b == p) ||
        (!(pc.get(neg) == 1)) ||
        al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blks, b)), "handler"))) ||
        al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blks, neg)), "handler")))) {
        None
    } else {
        let ntm = xa_air_blk_term(al_vec_ref(blks, neg));
        if (ntm.is_none() ||
            (!(xa_air_term_op(ntm).to_string() == "br")) ||
            (!(xa_list_len(xa_air_term_args(ntm)) == 3))) {
            None
        } else {
            let nas = xa_air_term_args(ntm);
            let c2 = nth(0, nas);
            let t2 = nth(1, nas);
            let f2 = nth(2, nas);
            (
                al_eq(xa_air_v_op_tag(c2), sym("var")) &&
                (
                    al_eq(xa_air_v_op_tag(t2), sym("blk-ref")) &&
                    (
                        al_eq(xa_air_v_op_tag(f2), sym("blk-ref")) &&
                        (
                            (xa_air_v_op_arg1(t2).to_string() == bnm) &&
                            (
                                (!(xa_air_v_op_arg1(f2).to_string() == bnm)) &&
                                (ult2_m.get(xa_air_v_op_arg1(c2)) == vec![snm, nop])
                            )
                        )
                    )
                )
            )
        }
    }
}

// local
fn xa_air_r14du_add_dom(dm: Val, xnm: String, snm: String, add8_m: Val) -> Val {
    let d1 = map_put(dm, xnm, cons(snm, 0));
    let ent = add8_m.get(xnm);
    if (ent.is_none() || d1.contains_key(nth(0, ent))) {
        d1
    } else {
        map_put(d1, nth(0, ent), cons(snm, nth(1, ent)))
    }
}

// local
fn xa_air_r14du_rw_iv(iv: Vec<Val>, i: i64, n: i64, vt: Val, nn_m: Val, bd_m: Val, add8_m: Val, frefs: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        cons((if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { iv }), chg)
    } else {
        let ins = al_vec_ref(iv, i);
        let d = xa_air_r4_one_dst(ins);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let dty = (if d.is_none() { "" } else { xa_air_v_dst_type(head(xa_air_inst_dsts(ins))).to_string() });
        let clean = (
            (!d.is_none()) &&
            (
                xa_air_inst_facts(ins).is_none() &&
                (xa_air_inst_attrs(ins).is_none() && (!frefs.contains_key(d)))
            )
        );
        if (al_truthy(&(clean)) &&
            (op == "l.sar") &&
            (dty == "i64") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == 3) &&
            al_truthy(&({
                let ent = add8_m.get(xa_air_v_op_arg1(nth(0, as_)));
                ((!ent.is_none()) && bd_m.contains_key(nth(0, ent)))
            }))) {
            let ent = add8_m.get(xa_air_v_op_arg1(nth(0, as_)));
            let pr = bd_m.get(nth(0, ent));
            let s = head(pr);
            let dk = al_wrap((nth(1, ent) - tail(pr)));
            let ni = xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                "l.add",
                vec![vec![sym("var"), s], vec![sym("imm-i"), dk]],
                None,
                xa_air_inst_src(ins),
                None
            );
            xa_air_r14du_rw_iv(iv, al_wrap((i + 1)), n, vt, nn_m, bd_m, add8_m, frefs, cons(ni, acc), true)
        } else if (al_truthy(&(clean)) &&
            (op == "l.ge") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            ((xa_air_v_op_type(nth(0, as_), vt)).to_string() == "i64") &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == 0) &&
            al_truthy(&({
                let a = xa_air_v_op_arg1(nth(0, as_));
                let p0 = nn_m.get(a);
                let ent = add8_m.get(a);
                if ((!p0.is_none()) && (tail(p0) == 0)) {
                    true
                } else {
                    if (!ent.is_none()) {
                        {
                            let px = nn_m.get(nth(0, ent));
                            ((!px.is_none()) && (nth(1, ent) >= tail(px)))
                        }
                    } else {
                        None
                    }
                }
            }))) {
            let ni = xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                "l.eq",
                vec![vec![sym("imm-i"), 0], vec![sym("imm-i"), 0]],
                None,
                xa_air_inst_src(ins),
                None
            );
            xa_air_r14du_rw_iv(iv, al_wrap((i + 1)), n, vt, nn_m, bd_m, add8_m, frefs, cons(ni, acc), true)
        } else {
            xa_air_r14du_rw_iv(iv, al_wrap((i + 1)), n, vt, nn_m, bd_m, add8_m, frefs, cons(ins, acc), chg)
        }
    }
}

// local
fn xa_air_r14du_walk_rpo(rpo: Val, blks: Vec<Val>, bi: Val, idom: Val, pc: Val, vt: Val, ult_m: Val, ult2_m: Val, add8_m: Val, frefs: Val, nn_ms: Val, bd_ms: Val, edits: Val, chg: Val) -> Val {
    if rpo.is_none() {
        cons(edits, chg)
    } else {
        let b = head(rpo);
        let blk = al_vec_ref(blks, b);
        let bnm = xa_air_blk_name(blk).to_string();
        let p = (if (b == 0) { -1 } else { xa_air_r13_idom_get(idom, b) });
        let nn0 = if ((b == 0) || p.is_none() || (p < 0)) {
            HashMap::new()
        } else {
            {
                let m = nn_ms.get(p);
                if m.is_none() {
                    HashMap::new()
                } else {
                    m
                }
            }
        };
        let bd0 = if ((b == 0) || p.is_none() || (p < 0)) {
            HashMap::new()
        } else {
            {
                let m = bd_ms.get(p);
                if m.is_none() {
                    HashMap::new()
                } else {
                    m
                }
            }
        };
        let pbv = pc.get(b);
        let ptm = if ((b > 0) && (!p.is_none()) && (p >= 0) && ((pbv == 1) || (pbv == 2))) {
            xa_air_blk_term(al_vec_ref(blks, p))
        } else {
            None
        };
        let hit = if ((!ptm.is_none()) &&
                (xa_air_term_op(ptm).to_string() == "br") &&
                (xa_list_len(xa_air_term_args(ptm)) == 3) &&
                al_eq(xa_air_v_op_tag(nth(0, xa_air_term_args(ptm))), sym("var")) &&
                al_eq(xa_air_v_op_tag(nth(1, xa_air_term_args(ptm))), sym("blk-ref")) &&
                al_eq(xa_air_v_op_tag(nth(2, xa_air_term_args(ptm))), sym("blk-ref")) &&
                ((xa_air_v_op_arg1(nth(1, xa_air_term_args(ptm)))).to_string() == bnm) &&
                (!((xa_air_v_op_arg1(nth(2, xa_air_term_args(ptm)))).to_string() == bnm))) {
            ult_m.get(xa_air_v_op_arg1(nth(0, xa_air_term_args(ptm))))
        } else {
            None
        };
        let nn1 = if ((!hit.is_none()) &&
                (pbv == 1) &&
                (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")))))) {
            xa_air_r14du_add_dom(nn0, nth(0, hit), nth(1, hit), add8_m)
        } else {
            nn0
        };
        let bd1 = (if ((!hit.is_none()) &&
            (pbv == 1) &&
            (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")))))) { xa_air_r14du_add_dom(bd0, nth(0, hit), nth(1, hit), add8_m) } else { (if ((!hit.is_none()) &&
            (pbv == 2) &&
            al_truthy(&(xa_air_r14du_neg_diamond_p(p, b, bnm, nth(2, xa_air_term_args(ptm)), blks, bi, pc, ult2_m, nth(1, hit), nth(2, hit))))) { xa_air_r14du_add_dom(bd0, nth(0, hit), nth(1, hit), add8_m) } else { bd0 }) });
        let iv = xa_air_blk_insts(blk);
        let rr = if ((nn1.len() == 0) && (bd1.len() == 0)) {
            cons(iv, None)
        } else {
            xa_air_r14du_rw_iv(iv, 0, iv.len(), vt, nn1, bd1, add8_m, frefs, None, None)
        };
        let ed1 = if al_truthy(&(tail(rr))) {
            map_put(edits, b, xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                head(rr),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            ))
        } else {
            edits
        };
        xa_air_r14du_walk_rpo(tail(rpo), blks, bi, idom, pc, vt, ult_m, ult2_m, add8_m, frefs, map_put(nn_ms, b, nn1), map_put(bd_ms, b, bd1), ed1, (if al_truthy(&(chg)) { chg } else { tail(rr) }))
    }
}

pub fn xa_air_opt_r14_dom_untag_fn(fn_: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) {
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
                let it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, HashMap::new());
                if (it.len() > 0) {
                    fn_
                } else {
                    let vl0 = xa_air_r13nn_vlen_blks(blks, 0, nb, vt, HashMap::new());
                    let sc = xa_air_r14du_scan_rpo(rpo, blks, vt, HashMap::new(), vl0, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new());
                    let ult_m = nth(0, sc);
                    let add8_m = nth(1, sc);
                    let ult2_m = nth(2, sc);
                    if (ult_m.len() == 0) {
                        fn_
                    } else {
                        let pc = xa_air_opt_l_dp_pred_counts(blks, 0, nb, bi, HashMap::new());
                        let frefs = xa_air_uiv_fact_refs(
                            fn_,
                            blks,
                            0,
                            nb,
                            xa_air_dbp_mark_pfacts(xa_air_fn_params(fn_), HashMap::new())
                        );
                        let wr = xa_air_r14du_walk_rpo(rpo, blks, bi, idom, pc, vt, ult_m, ult2_m, add8_m, frefs, HashMap::new(), HashMap::new(), HashMap::new(), None);
                        if (!al_truthy(&(tail(wr)))) {
                            fn_
                        } else {
                            xa_air_opt_l_cfg_dce(xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn_, xa_air_r2_apply_edits(blks, 0, nb, head(wr), None))))
                        }
                    }
                }
            }
        }
    }
}

/// Direct AIR-L text harness for R14-2 soundness unit tests.
pub fn xa_air_opt_r14_dom_untag_text(src: String) -> Val {
    let pr = xa_air_parse_str(src);
    if head(pr).is_none() {
        panic!("{}", tail(pr));
    } else {
        let m = tail(pr);
        let f = head(xa_air_mod_funcs(m));
        let f1 = xa_air_opt_r14_dom_untag_fn(f);
        xa_air_print_mod(xa_air_mk_mod(xa_air_mod_name(m), xa_air_mod_data(m), vec![f1], xa_air_mod_attrs(m)))
    }
}

/// Direct AIR-L text harness for R13-1/R15-A scale-guard soundness unit tests.
pub fn xa_air_opt_r13_scale_guard_text(src: String) -> Val {
    let pr = xa_air_parse_str(src);
    if head(pr).is_none() {
        panic!("{}", tail(pr));
    } else {
        let m = tail(pr);
        let f = head(xa_air_mod_funcs(m));
        let f1 = xa_air_opt_r13_scale_guard_fn(f);
        xa_air_print_mod(xa_air_mk_mod(xa_air_mod_name(m), xa_air_mod_data(m), vec![f1], xa_air_mod_attrs(m)))
    }
}

pub fn xa_air_opt_r6_post_fn(fn_: Val) -> Val {
    let fdu0 = xa_air_opt_r14_dom_untag_fn(fn_);
    let fdu = if al_eq(fdu0, fn_) {
        fn_
    } else {
        {
            let u = xa_air_opt_r5_untag_affine_fn(fdu0);
            xa_air_opt_l_cfg_dce(xa_air_opt_r3_win_guard_fn(xa_air_opt_r4_i32_sar3_fn(xa_air_r2j_loop(u, 16))))
        }
    };
    let f0a = xa_air_opt_r12_unbox_fix_sel_fn(fdu);
    let f0b = xa_air_opt_r12_unbox_nil_mparam_fn(f0a);
    let f0 = xa_air_opt_r11_untag_cmp_fn(f0b);
    let f1 = xa_air_opt_r10_unbox_fix_mparam_fn(f0);
    let f2 = xa_air_opt_r9_untag_mparam_fn(f1);
    let f3 = xa_air_opt_r9_tail_dup_fn(f2);
    let f3b = xa_air_opt_r11_i32_sext_shl_fn(f3);
    let f4 = xa_air_opt_r9_loadx_fast_fn(f3b);
    f4
}

/// Post-module-IPA final CFG cleanup (`R10-B2` hot `l.ult` threading + `R10-B1` ALU sinking ->
/// `R11-1` untag-cmp -> `R13-1` scale-guard -> `R13-2` nonneg-ne-neg + loop-header guard bypass):
/// runs strictly AFTER `xa-air-r6m-rounds` so length-preservation proofs on single-pred store guards stay intact!
pub fn xa_air_opt_r10_post_mod_fns(fns: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else {
        let fn_ = head(fns);
        let f1 = xa_air_opt_r10_sink_edge_alu_fn(xa_air_opt_r10_thread_hot_ult_fn(fn_));
        let f1b = xa_air_opt_r11_untag_cmp_fn(f1);
        let f2 = xa_air_opt_r13_scale_guard_fn(f1b);
        let f3 = xa_air_opt_r17_post_mod_fn(xa_air_opt_r13_nonneg_ne_neg_fn(f2));
        xa_air_opt_r10_post_mod_fns(tail(fns), cons(f3, acc))
    }
}

/// Post-`r4-unbox-fix-param` cleanup: re-run `untag-affine` + `i32-sar3` + `win-guard` on unboxed functions!
pub fn xa_air_opt_r6_post_r4uf_fn(fn_: Val) -> Val {
    let u = xa_air_opt_r5_untag_affine_fn(fn_);
    if al_eq(u, fn_) {
        fn_
    } else {
        xa_air_opt_l_cfg_dce(xa_air_opt_r3_win_guard_fn(xa_air_opt_r4_i32_sar3_fn(xa_air_r2j_loop(u, 16))))
    }
}

/// Apply `xa-air-opt-r6-post-fn` to each function in `fns` (used by `xa-air-opt-r6-post-air-str`).
// local
fn xa_air_opt_r6_post_fns(fns: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else {
        xa_air_opt_r6_post_fns(tail(fns), cons(xa_air_opt_r6_post_fn(head(fns)), acc))
    }
}

/// Parse an AIR-L module string, run `xa-air-opt-r6-post-fn` on every function, and return the printed AIR-L text.
pub fn xa_air_opt_r6_post_air_str(src: Val) -> Val {
    let pr = xa_air_parse_str(src);
    if al_truthy(&(xa_air_err_p(pr))) {
        concat("ERR:", tail(pr).to_string())
    } else {
        let m = tail(pr);
        let fns1 = xa_air_opt_r6_post_fns(xa_air_mod_funcs(m), None);
        xa_air_print_mod(xa_air_mk_mod(xa_air_mod_name(m), xa_air_mod_data(m), fns1, xa_air_mod_attrs(m)))
    }
}

/// Parse an AIR-L module string, run `xa-air-opt-r10-post-mod-fns` on its functions, and return the printed AIR-L text.
pub fn xa_air_opt_r10_post_air_str(src: Val) -> Val {
    let pr = xa_air_parse_str(src);
    if al_truthy(&(xa_air_err_p(pr))) {
        concat("ERR:", tail(pr).to_string())
    } else {
        let m = tail(pr);
        let fns1 = xa_air_opt_r10_post_mod_fns(xa_air_mod_funcs(m), None);
        xa_air_print_mod(xa_air_mk_mod(xa_air_mod_name(m), xa_air_mod_data(m), fns1, xa_air_mod_attrs(m)))
    }
}

