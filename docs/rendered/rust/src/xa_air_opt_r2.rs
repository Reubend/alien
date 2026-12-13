// [Alien pure view (rust) | 203 fns, 0 structs | 0 effectful]
// effects: pmap=1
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

/// Same-block `l.select` CSE and pure `i64`/`b1` def-near-use sinking.
// local
fn xa_air_r2ss_cmp_p(op: Val) -> Val {
    (
        (op == "l.lt") ||
        (
            (op == "l.le") ||
            (
                (op == "l.gt") ||
                ((op == "l.ge") || ((op == "l.eq") || ((op == "l.ne") || ((op == "l.ult") || (op == "l.ule")))))
            )
        )
    )
}

// local
fn xa_air_r2ss_count_sels(insts: Vec<Val>, i: i64, n: i64, ns: i64) -> i64 {
    if (i >= n) {
        ns
    } else {
        let ins = al_vec_ref(insts, i);
        let ds = xa_air_inst_dsts(ins);
        let hit = (
            (xa_air_inst_op(ins).to_string() == "l.select") &&
            (pairp(ds) && (tail(ds).is_none() && (xa_air_v_dst_type(head(ds)).to_string() == "i64")))
        );
        xa_air_r2ss_count_sels(insts, al_wrap((i + 1)), n, (if al_truthy(&(hit)) { al_wrap((ns + 1)) } else { ns }))
    }
}

// local
fn xa_air_r2ss_op_key(o: Val) -> Val {
    let tg = xa_air_v_op_tag(o);
    if al_eq(tg, sym("var")) {
        concat("v:", xa_air_v_op_arg1(o))
    } else if al_eq(tg, sym("imm-i")) {
        concat("i:", number_to_string(xa_air_v_op_arg1(o)))
    } else {
        None
    }
}

// local
fn xa_air_r2ss_cse_sel(insts: Vec<Val>, i: i64, n: i64, seen: Val, sub_m: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        vec![(if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { insts }), sub_m, chg]
    } else {
        let ins0 = al_vec_ref(insts, i);
        let ins = if (sub_m.len() == 0) {
            ins0
        } else {
            xa_air_mk_inst(
                xa_air_inst_dsts(ins0),
                xa_air_inst_op(ins0),
                xa_air_opt_subst_ops(xa_air_inst_args(ins0), sub_m, None),
                xa_air_inst_facts(ins0),
                xa_air_inst_src(ins0),
                xa_air_inst_attrs(ins0)
            )
        };
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let ds = xa_air_inst_dsts(ins);
        if ((op == "l.select") &&
            pairp(ds) &&
            tail(ds).is_none() &&
            (xa_list_len(as_) == 3) &&
            xa_air_inst_facts(ins).is_none() &&
            xa_air_inst_attrs(ins).is_none()) {
            let k0 = xa_air_r2ss_op_key(nth(0, as_));
            let k1 = xa_air_r2ss_op_key(nth(1, as_));
            let k2 = xa_air_r2ss_op_key(nth(2, as_));
            if (k0.is_none() || k1.is_none() || k2.is_none()) {
                xa_air_r2ss_cse_sel(insts, al_wrap((i + 1)), n, seen, sub_m, cons(ins, acc), chg)
            } else {
                let sk = concat(xa_air_v_dst_type(head(ds)).to_string(), concat("|", concat(k0, concat("|", concat(k1, concat("|", k2))))));
                let hit = seen.get(sk);
                if (!hit.is_none()) {
                    xa_air_r2ss_cse_sel(insts, al_wrap((i + 1)), n, seen, map_put(sub_m, xa_air_v_dst_name(head(ds)), vec![sym("var"), hit]), acc, true)
                } else {
                    xa_air_r2ss_cse_sel(insts, al_wrap((i + 1)), n, map_put(seen, sk, xa_air_v_dst_name(head(ds))), sub_m, cons(ins, acc), chg)
                }
            }
        } else {
            xa_air_r2ss_cse_sel(insts, al_wrap((i + 1)), n, seen, sub_m, cons(ins, acc), chg)
        }
    }
}

/// Pure non-pointer scalar ops eligible for same-block & NCA def-near-use sinking.
pub fn xa_air_r2ss_pure_sink_p(op: Val, dty: Val) -> Val {
    if ((dty == "i64") || (dty == "b1")) {
        al_or(
            xa_air_r2ss_cmp_p(op),
            || (
                (op == "l.sub") ||
                ((op == "l.add") || ((op == "l.sar") || ((op == "l.shl") || (op == "l.select"))))
            )
        )
    } else {
        None
    }
}

/// Non-safepoint non-call ops that only need their own operand deps flushed (everything else flushes all pending defs).
// local
fn xa_air_r2ss_no_barrier_p(op: Val) -> Val {
    (
        (op == "l.storex") ||
        (
            (op == "l.store") ||
            (
                (op == "l.loadx") ||
                (
                    (op == "l.load") ||
                    (
                        (op == "l.trunc") ||
                        (
                            (op == "l.sext") ||
                            (
                                (op == "l.zext") ||
                                (
                                    (op == "l.mul") ||
                                    (
                                        (op == "l.and") ||
                                        ((op == "l.or") || ((op == "l.xor") || ((op == "l.shl") || (op == "l.sar"))))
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

/// Sink pure `i64`/`b1` defs right before their first use in the same block; flush all pending defs at any call/safepoint.
/// Fail-closed: if the worklist fuel ever runs out (unreachable on acyclic SSA), return original `insts` unchanged.
// local
fn xa_air_r2ss_sink_scan(insts: Vec<Val>, i: i64, n: i64, pend_m: Val, order: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        let tail_2 = xa_air_r2ss_flush_ord(reverse(order), pend_m, acc);
        if tail_2.is_none() {
            cons(insts, None)
        } else {
            cons((if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(tail_2)) } else { insts }), chg)
        }
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let ds = xa_air_inst_dsts(ins);
        let as_ = xa_air_inst_args(ins);
        let one = (pairp(ds) && tail(ds).is_none());
        let dn = (if al_truthy(&(one)) { xa_air_v_dst_name(head(ds)) } else { None });
        let dty = (if al_truthy(&(one)) { xa_air_v_dst_type(head(ds)).to_string() } else { "" });
        if (al_truthy(&(one)) &&
            al_truthy(&(xa_air_r2ss_pure_sink_p(op, dty))) &&
            xa_air_inst_facts(ins).is_none() &&
            xa_air_inst_attrs(ins).is_none()) {
            xa_air_r2ss_sink_scan(insts, al_wrap((i + 1)), n, map_put(pend_m, dn, ins), cons(dn, order), acc, chg)
        } else if ((!al_truthy(&(xa_air_r2ss_no_barrier_p(op)))) ||
            (!xa_air_inst_facts(ins).is_none()) ||
            (!xa_air_inst_attrs(ins).is_none())) {
            let acc1 = xa_air_r2ss_flush_ord(reverse(order), pend_m, acc);
            if acc1.is_none() {
                cons(insts, None)
            } else {
                xa_air_r2ss_sink_scan(insts, al_wrap((i + 1)), n, HashMap::new(), None, cons(ins, acc1), chg)
            }
        } else {
            let fl = xa_air_r2ss_emit_deps(as_, pend_m, acc, None, al_wrap((al_wrap((4 * pend_m.len())) + 64)));
            if fl.is_none() {
                cons(insts, None)
            } else {
                xa_air_r2ss_sink_scan(insts, al_wrap((i + 1)), n, nth(1, fl), order, cons(ins, nth(0, fl)), (if al_truthy(&(chg)) { chg } else { nth(2, fl) }))
            }
        }
    }
}

/// Emit all pending defs needed by `wl` in dependency order; returns `nil` if fuel is exhausted (fail-closed).
// local
fn xa_air_r2ss_emit_deps(wl: Val, pm: Val, acc: Val, did: Val, fuel: i64) -> Val {
    if wl.is_none() {
        vec![acc, pm, did]
    } else if (fuel <= 0) {
        None
    } else {
        let item = head(wl);
        let rest = tail(wl);
        if (pairp(item) && al_eq(head(item), sym("emit"))) {
            let vn = tail(item);
            if pm.contains_key(vn) {
                xa_air_r2ss_emit_deps(rest, map_del(pm, vn), cons(pm.get(vn), acc), true, al_wrap((fuel - 1)))
            } else {
                xa_air_r2ss_emit_deps(rest, pm, acc, did, fuel)
            }
        } else if (pairp(item) && al_eq(xa_air_v_op_tag(item), sym("var"))) {
            let vn = xa_air_v_op_arg1(item);
            if pm.contains_key(vn) {
                let pi = pm.get(vn);
                xa_air_r2ss_emit_deps(xa_append_fast(xa_air_inst_args(pi), cons(cons(sym("emit"), vn), rest)), pm, acc, did, al_wrap((fuel - 1)))
            } else {
                xa_air_r2ss_emit_deps(rest, pm, acc, did, fuel)
            }
        } else {
            xa_air_r2ss_emit_deps(rest, pm, acc, did, fuel)
        }
    }
}

// local
fn xa_air_r2ss_flush_ord(ks: Val, pm: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let vn = head(ks);
        if pm.contains_key(vn) {
            let r = xa_air_r2ss_emit_deps(vec![vec![sym("var"), vn]], pm, acc, None, al_wrap((al_wrap((4 * pm.len())) + 64)));
            if r.is_none() {
                None
            } else {
                xa_air_r2ss_flush_ord(tail(ks), nth(1, r), nth(0, r))
            }
        } else {
            xa_air_r2ss_flush_ord(tail(ks), pm, acc)
        }
    }
}

// local
fn xa_air_r2ss_blks(blocks: Vec<Val>, b: i64, nb: i64, sub_m: Val, acc: Val, chg: Val) -> Val {
    if (b >= nb) {
        vec![xa_air_list_to_vec(reverse(acc)), sub_m, chg]
    } else {
        let blk = al_vec_ref(blocks, b);
        let iv = xa_air_blk_insts(blk);
        let ni = iv.len();
        if (xa_air_r2ss_count_sels(iv, 0, ni, 0) < 3) {
            xa_air_r2ss_blks(blocks, al_wrap((b + 1)), nb, sub_m, cons(blk, acc), chg)
        } else {
            let cr = xa_air_r2ss_cse_sel(iv, 0, ni, HashMap::new(), HashMap::new(), None, None);
            let sr = xa_air_r2ss_sink_scan(nth(0, cr), 0, (nth(0, cr)).len(), HashMap::new(), None, None, None);
            let bchg = al_or(nth(2, cr), || tail(sr));
            let nblk = if al_truthy(&(bchg)) {
                xa_air_mk_blk(
                    b,
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    head(sr),
                    xa_air_blk_term(blk),
                    xa_air_blk_attrs(blk)
                )
            } else {
                blk
            };
            let sm1 = if ((nth(1, cr)).len() == 0) {
                sub_m
            } else {
                xa_air_r2m_merge_map(map_keys(nth(1, cr)), nth(1, cr), sub_m)
            };
            xa_air_r2ss_blks(blocks, al_wrap((b + 1)), nb, sm1, cons(nblk, acc), (if al_truthy(&(chg)) { chg } else { bchg }))
        }
    }
}

/// Runs typed-vector/counted-loop cleanups, R2 raw-i64 vector unboxing, GC-safe GVN, and `l.select` CSE + sinking.
pub fn xa_air_opt_r2_sched_sel_fn(fn_: Val) -> Val {
    let fnu = xa_air_opt_r2_unbox_i64_fn(xa_air_opt_r2_tvec_clean_fn(fn_));
    let fn0 = xa_air_opt_r2_gvn_fn(fnu);
    if ((!al_truthy(&(xa_air_opt_loop_enabled_p(fn0)))) ||
        al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(fn0), "ffi-export")))) {
        fn0
    } else {
        let blocks = xa_air_fn_blocks(fn0);
        let nb = blocks.len();
        let r = xa_air_r2ss_blks(blocks, 0, nb, HashMap::new(), None, None);
        if (!(al_truthy(&(nth(2, r))))) {
            fn0
        } else {
            let blks1 = nth(0, r);
            let sm = nth(1, r);
            if ((sm.len() > 0) && (!(al_truthy(&(xa_air_r2u_facts_clean_p(fn0, blocks, sm)))))) {
                fn0
            } else {
                let blks2 = (if (sm.len() == 0) { blks1 } else { xa_air_opt_apply_subst_blks(blks1, 0, nb, sm, None) });
                xa_air_opt_rebuild_fn(fn0, blks2)
            }
        }
    }
}

/// Entry-invariant branch unswitching for compact (`nb <= 24`) self-recursive functions.
// local
fn xa_air_r2us_find_pred(blocks: Vec<Val>, b: i64, nb: i64, b0_defs: Val, cnt_m: Val, best: Val) -> Val {
    if (b >= nb) {
        best
    } else {
        let iv = xa_air_blk_insts(al_vec_ref(blocks, b));
        let r = xa_air_r2us_scan_insts(iv, 0, iv.len(), b0_defs, cnt_m, best);
        xa_air_r2us_find_pred(blocks, al_wrap((b + 1)), nb, b0_defs, head(r), tail(r))
    }
}

// local
fn xa_air_r2us_scan_insts(insts: Vec<Val>, i: i64, n: i64, b0_defs: Val, cnt_m: Val, best: Val) -> Val {
    if (i >= n) {
        cons(cnt_m, best)
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let ok = if ((op == "l.ge") || (op == "l.eq")) {
            if (xa_list_len(as_) == 2) {
                if al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) {
                    if b0_defs.contains_key(xa_air_v_op_arg1(nth(0, as_))) {
                        if al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) {
                            xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))
                        } else {
                            None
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
            xa_air_r2us_scan_insts(insts, al_wrap((i + 1)), n, b0_defs, cnt_m, best)
        } else {
            let k = concat(op, concat(":", concat(xa_air_v_op_arg1(nth(0, as_)), concat(":", number_to_string(xa_air_v_op_arg1(nth(1, as_)))))));
            let nc = {
                let o = cnt_m.get(k);
                if o.is_none() {
                    1
                } else {
                    al_wrap((o + 1))
                }
            };
            let nbest = if ((nc >= 2) && (best.is_none() || (nc > nth(0, best)))) {
                vec![nc, op, xa_air_v_op_arg1(nth(0, as_)), xa_air_v_op_arg1(nth(1, as_))]
            } else {
                best
            };
            xa_air_r2us_scan_insts(insts, al_wrap((i + 1)), n, b0_defs, map_put(cnt_m, k, nc), nbest)
        }
    }
}

// local
fn xa_air_r2us_has_selfcall(blocks: Vec<Val>, b: i64, nb: i64, fname: Val) -> Val {
    if (b >= nb) {
        None
    } else {
        let iv = xa_air_blk_insts(al_vec_ref(blocks, b));
        let n = iv.len();
        if al_truthy(&(xa_air_r2us_sc_insts(iv, 0, n, fname))) {
            true
        } else {
            xa_air_r2us_has_selfcall(blocks, al_wrap((b + 1)), nb, fname)
        }
    }
}

// local
fn xa_air_r2us_sc_insts(insts: Vec<Val>, i: i64, n: i64, fname: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        if (((op == "call") || (op == "call.u")) &&
            pairp(as_) &&
            al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) &&
            (xa_air_v_op_arg1(head(as_)).to_string() == fname)) {
            true
        } else {
            xa_air_r2us_sc_insts(insts, al_wrap((i + 1)), n, fname)
        }
    }
}

// local
fn xa_air_r2us_fold_insts(insts: Vec<Val>, i: i64, n: i64, pop: Val, pvar: Val, pval: i64, truth: i64, acc: Val) -> Val {
    if (i >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let ds = xa_air_inst_dsts(ins);
        let hit = (
            (op == pop) &&
            (
                pairp(ds) &&
                (
                    tail(ds).is_none() &&
                    (
                        (xa_list_len(as_) == 2) &&
                        (
                            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                            (
                                (xa_air_v_op_arg1(nth(0, as_)) == pvar) &&
                                (al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) && (xa_air_v_op_arg1(nth(1, as_)) == pval))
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
                if (truth == 1) {
                    vec![vec![sym("imm-i"), 0], vec![sym("imm-i"), 0]]
                } else {
                    vec![vec![sym("imm-i"), 0], vec![sym("imm-i"), 1]]
                },
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            )
        } else {
            ins
        };
        xa_air_r2us_fold_insts(insts, al_wrap((i + 1)), n, pop, pvar, pval, truth, cons(nins, acc))
    }
}

// local
fn xa_air_r2us_clone_rest(blocks: Vec<Val>, b: i64, nb: i64, vren: Val, bset_n: Val, sfx: Val, pop: Val, pvar: Val, pval: i64, acc: Val) -> Val {
    if (b >= nb) {
        reverse(acc)
    } else {
        let blk = al_vec_ref(blocks, b);
        let bn = concat(xa_air_blk_name(blk).to_string(), sfx);
        let nps = xa_air_r2u_ren_dsts(xa_air_blk_params(blk), vren, None);
        let is0 = xa_air_r2us_fold_insts(xa_air_blk_insts(blk), 0, xa_air_blk_insts(blk).len(), pop, pvar, pval, 1, None);
        let nis = xa_air_r2u_ren_insts(is0, 0, is0.len(), vren, bset_n, "", "", sfx, None);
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
        xa_air_r2us_clone_rest(blocks, al_wrap((b + 1)), nb, vren, bset_n, sfx, pop, pvar, pval, cons(xa_air_mk_blk(-1, bn, nps, nis, ntm, xa_air_blk_attrs(blk)), acc))
    }
}

// local
fn xa_air_r2us_fold_false(blocks: Vec<Val>, b: i64, nb: i64, pop: Val, pvar: Val, pval: i64, acc: Val) -> Val {
    if (b >= nb) {
        reverse(acc)
    } else {
        let blk = al_vec_ref(blocks, b);
        let nis = xa_air_r2us_fold_insts(xa_air_blk_insts(blk), 0, xa_air_blk_insts(blk).len(), pop, pvar, pval, 0, None);
        xa_air_r2us_fold_false(blocks, al_wrap((b + 1)), nb, pop, pvar, pval, cons(
            xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                nis,
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            ),
            acc
        ))
    }
}

// local
fn xa_air_r2us_dset(blocks: Vec<Val>, b: i64, nb: i64, dset: Val, bset_n: Val) -> Val {
    if (b >= nb) {
        cons(dset, bset_n)
    } else {
        let blk = al_vec_ref(blocks, b);
        let iv = xa_air_blk_insts(blk);
        let d1 = xa_air_opt_loop_dset(xa_air_blk_params(blk), xa_air_opt_loop_dset_insts(iv, 0, iv.len(), dset));
        xa_air_r2us_dset(blocks, al_wrap((b + 1)), nb, d1, map_put(bset_n, xa_air_blk_name(blk).to_string(), true))
    }
}

/// Check whether `pvar` is `i64` and (`pop == "l.eq"` or `pop == "l.ge"` with `(range _ hi)` where `pval == hi * 8`),
/// proving `pvar == pval` identically on the true arm!
// local
fn xa_air_r2us_exact_const_p(pop: Val, pvar: Val, pval: i64, b0: Val, vt: Val) -> Val {
    if ((xa_air_v_val_type(pvar, vt)).to_string() == "i64") {
        (if (pop == "l.eq") { true } else { (if (pop == "l.ge") { {
            let iv = xa_air_blk_insts(b0);
            let n = iv.len();
            xa_air_r2us_hi_match_p(iv, 0, n, pvar, pval, vt)
        } } else { None }) })
    } else {
        None
    }
}

// local
fn xa_air_r2us_hi_match_p(insts: Vec<Val>, i: i64, n: i64, pvar: Val, pval: i64, vt: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(insts, i);
        let ds = xa_air_inst_dsts(ins);
        let as_ = xa_air_inst_args(ins);
        if (pairp(ds) &&
            tail(ds).is_none() &&
            (xa_air_v_dst_name(head(ds)) == pvar) &&
            (xa_air_inst_op(ins).to_string() == "l.val.bits") &&
            pairp(as_) &&
            al_eq(xa_air_v_op_tag(head(as_)), sym("var"))) {
            let fs = xa_air_v_val_facts(xa_air_v_op_arg1(head(as_)), vt);
            let rg = if al_truthy(&(xa_air_opt_tags_has_p(fs, "fix"))) {
                xa_air_opt_bw_range_fact(fs)
            } else {
                None
            };
            if (!rg.is_none()) {
                (if al_truthy(&(xa_air_s3_fixnum_p(tail(rg)))) { ((tail(rg) * 8) == pval) } else { None })
            } else {
                None
            }
        } else {
            xa_air_r2us_hi_match_p(insts, al_wrap((i + 1)), n, pvar, pval, vt)
        }
    }
}

/// Also propagate `pvar == pval` through pure `b0` derived defs (`l.sar pvar 3`, `l.add pvar k`, `l.sub pvar k`) on the true arm!
// local
fn xa_air_r2us_b0_const_map(insts: Vec<Val>, i: i64, n: i64, sm: Val) -> Val {
    if (i >= n) {
        sm
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let ds = xa_air_inst_dsts(ins);
        let as_ = xa_air_inst_args(ins);
        let one = (
            pairp(ds) &&
            (
                tail(ds).is_none() &&
                (
                    (xa_list_len(as_) == 2) &&
                    (xa_air_inst_facts(ins).is_none() && xa_air_inst_attrs(ins).is_none())
                )
            )
        );
        let dn = (if al_truthy(&(one)) { xa_air_v_dst_name(head(ds)) } else { "" });
        let a0 = if al_truthy(&(one)) {
            {
                let o = nth(0, as_);
                if al_eq(xa_air_v_op_tag(o), sym("imm-i")) {
                    xa_air_v_op_arg1(o)
                } else if (al_eq(xa_air_v_op_tag(o), sym("var")) && sm.contains_key(xa_air_v_op_arg1(o))) {
                    xa_air_v_op_arg1(sm.get(xa_air_v_op_arg1(o)))
                } else {
                    None
                }
            }
        } else {
            None
        };
        let a1 = if al_truthy(&(one)) {
            {
                let o = nth(1, as_);
                if al_eq(xa_air_v_op_tag(o), sym("imm-i")) {
                    xa_air_v_op_arg1(o)
                } else if (al_eq(xa_air_v_op_tag(o), sym("var")) && sm.contains_key(xa_air_v_op_arg1(o))) {
                    xa_air_v_op_arg1(sm.get(xa_air_v_op_arg1(o)))
                } else {
                    None
                }
            }
        } else {
            None
        };
        let kv = (if (a0.is_none() ||
            a1.is_none() ||
            (!al_truthy(&(xa_air_s3_fixnum_p(a0)))) ||
            (!al_truthy(&(xa_air_s3_fixnum_p(a1))))) { None } else { (if ((op == "l.sar") && (a1 >= 0) && (a1 <= 30)) { xa_air_dp_sar_exact(a0, a1) } else { (if ((op == "l.add") &&
            (a0 >= -1000000000) &&
            (a0 <= 1000000000) &&
            (a1 >= -1000000000) &&
            (a1 <= 1000000000)) { (a0 + a1) } else { (if ((op == "l.sub") &&
            (a0 >= -1000000000) &&
            (a0 <= 1000000000) &&
            (a1 >= -1000000000) &&
            (a1 <= 1000000000)) { (a0 - a1) } else { None }) }) }) });
        xa_air_r2us_b0_const_map(insts, al_wrap((i + 1)), n, (if kv.is_none() { sm } else { map_put(sm, dn, vec![sym("imm-i"), kv]) }))
    }
}

// local
fn xa_air_r2us_sub_blks(blks: Val, sm: Val, acc: Val) -> Val {
    if blks.is_none() {
        reverse(acc)
    } else {
        let blk = head(blks);
        let iv = xa_air_blk_insts(blk);
        let tm = xa_air_blk_term(blk);
        let ni = xa_air_r2rl_sub_insts(iv, sm);
        let nt = if tm.is_none() {
            None
        } else {
            xa_air_mk_term(
                xa_air_term_op(tm),
                xa_air_opt_subst_ops(xa_air_term_args(tm), sm, None),
                xa_air_term_src(tm),
                xa_air_term_attrs(tm)
            )
        };
        xa_air_r2us_sub_blks(tail(blks), sm, cons(
            xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                ni,
                nt,
                xa_air_blk_attrs(blk)
            ),
            acc
        ))
    }
}

/// Allow `nb <= 96` when the folded true arm eliminates self-calls and stays compact (`nb1 <= nb + 32`, e.g. `c == 7` frameless leaf!).
pub fn xa_air_opt_r2_unswitch_leaf_fn(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    let at = xa_air_fn_attrs(fn_);
    if ((!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) ||
        al_truthy(&(xa_air_v_has_attr_p(at, "opt-size"))) ||
        al_truthy(&(xa_air_v_has_attr_p(at, "wproof-body"))) ||
        (nb < 4) ||
        (nb > 96) ||
        al_truthy(&(xa_air_opt_has_handler_p(blocks, 0, nb))) ||
        (!(al_truthy(&(xa_air_r2us_has_selfcall(blocks, 1, nb, xa_air_fn_name(fn_).to_string())))))) {
        fn_
    } else {
        let b0 = blocks[0];
        let tm0 = xa_air_blk_term(b0);
        let top0 = (if tm0.is_none() { "" } else { xa_air_term_op(tm0).to_string() });
        if ((!((top0 == "jump") || (top0 == "br"))) ||
            (!xa_air_term_attrs(tm0).is_none()) ||
            al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(b0), "loop-header")))) {
            fn_
        } else {
            let b0_defs = xa_air_opt_loop_dset(
                xa_air_blk_params(b0),
                xa_air_opt_loop_dset_insts(xa_air_blk_insts(b0), 0, xa_air_blk_insts(b0).len(), HashMap::new())
            );
            let best = xa_air_r2us_find_pred(blocks, 1, nb, b0_defs, HashMap::new(), None);
            if best.is_none() {
                fn_
            } else {
                let pop = nth(1, best);
                let pvar = nth(2, best);
                let pval = nth(3, best);
                let vt = xa_air_fn_valtbl(fn_);
                let bi = xa_air_fn_blkidx(fn_);
                let cnm = xa_air_opt_loop_fresh_blk("_r2us_c", "", 0, vt, HashMap::new());
                let b0f_nm = xa_air_opt_loop_fresh_blk("us_f0_", "", 0, bi, HashMap::new());
                let b0t_nm = xa_air_opt_loop_fresh_blk("us_t0_", "", 0, bi, map_put(HashMap::new(), b0f_nm, true));
                let db = xa_air_r2us_dset(blocks, 1, nb, HashMap::new(), HashMap::new());
                let bset_n = tail(db);
                let tsm = if al_truthy(&(xa_air_r2us_exact_const_p(pop, pvar, pval, b0, vt))) {
                    xa_air_r2us_b0_const_map(xa_air_blk_insts(b0), 0, xa_air_blk_insts(b0).len(), map_put(HashMap::new(), pvar, vec![sym("imm-i"), pval]))
                } else {
                    HashMap::new()
                };
                if (!(al_truthy(&(xa_air_r2u_facts_clean_p(fn_, blocks, xa_air_r2m_merge_map(map_keys(tsm), tsm, head(db))))))) {
                    fn_
                } else {
                    let vt1 = map_put(vt, cnm, true);
                    let bi1 = map_put(map_put(bi, b0f_nm, true), b0t_nm, true);
                    let sfx = xa_air_r2_pick_sfx("_ust", map_keys(head(db)), map_keys(bset_n), vt1, bi1, 0);
                    let vren = xa_air_r2u_build_vren(map_keys(head(db)), sfx, HashMap::new());
                    let b0_is = xa_air_list_to_vec(
                        xa_append_fast(
                            reverse(xa_air_opt_gvn_prefix(xa_air_blk_insts(b0), 0, xa_air_blk_insts(b0).len(), None)),
                            vec![
                                xa_air_mk_inst(
                                    vec![vec![cnm, "b1"]],
                                    pop,
                                    vec![vec![sym("var"), pvar], vec![sym("imm-i"), pval]],
                                    None,
                                    None,
                                    None
                                )
                            ]
                        )
                    );
                    let f_blks = xa_air_r2us_fold_false(blocks, 1, nb, pop, pvar, pval, None);
                    let t_blks0 = xa_air_r2us_clone_rest(blocks, 1, nb, vren, bset_n, sfx, pop, pvar, pval, None);
                    let t_blks = (if (tsm.len() > 0) { xa_air_r2us_sub_blks(t_blks0, tsm, None) } else { t_blks0 });
                    let all_blks = if (top0 == "jump") {
                        {
                            let t_ref = head(xa_air_term_args(tm0));
                            let t_ref_cl = vec![sym("blk-ref"), concat(xa_air_v_op_arg1(t_ref).to_string(), sfx), nth(2, t_ref)];
                            let nb0 = xa_air_mk_blk(
                                0,
                                xa_air_blk_name(b0),
                                xa_air_blk_params(b0),
                                b0_is,
                                xa_air_mk_term("br", vec![vec![sym("var"), cnm], t_ref_cl, t_ref], xa_air_term_src(tm0), None),
                                xa_air_blk_attrs(b0)
                            );
                            cons(nb0, xa_append_fast(f_blks, t_blks))
                        }
                    } else {
                        {
                            let nb0 = xa_air_mk_blk(
                                0,
                                xa_air_blk_name(b0),
                                xa_air_blk_params(b0),
                                b0_is,
                                xa_air_mk_term(
                                    "br",
                                    vec![vec![sym("var"), cnm], vec![sym("blk-ref"), b0t_nm, None], vec![sym("blk-ref"), b0f_nm, None]],
                                    xa_air_term_src(tm0),
                                    None
                                ),
                                xa_air_blk_attrs(b0)
                            );
                            let b0f = xa_air_mk_blk(-1, b0f_nm, None, xa_air_list_to_vec(None), tm0, None);
                            let b0t = xa_air_mk_blk(
                                -1,
                                b0t_nm,
                                None,
                                xa_air_list_to_vec(None),
                                xa_air_mk_term(
                                    "br",
                                    xa_air_r2u_ren_ops(xa_air_term_args(tm0), vren, bset_n, "", "", sfx, None),
                                    xa_air_term_src(tm0),
                                    None
                                ),
                                None
                            );
                            cons(nb0, cons(b0f, cons(b0t, xa_append_fast(f_blks, t_blks))))
                        }
                    };
                    let f1 = xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn_, xa_air_list_to_vec(all_blks)));
                    if ((xa_air_fn_blocks(f1).len() <= al_wrap((nb + 32))) &&
                        (xa_air_r2us_count_calls(xa_air_fn_blocks(f1), 0, xa_air_fn_blocks(f1).len(), xa_air_fn_name(fn_).to_string(), 0) <= xa_air_r2us_count_calls(blocks, 0, nb, xa_air_fn_name(fn_).to_string(), 0))) {
                        f1
                    } else {
                        fn_
                    }
                }
            }
        }
    }
}

/// Correlated-branch jump threading across 0/1-param `(l.eq x K)` join blocks (stops at handlers & `inst-tgts`).
// local
fn xa_air_r2jt_facts(b: i64, blocks: Val, idom: Val, pred_cnt: Val, def_m: Val, inst_tgts: Val, eq_m: Val, ne_m: Val, fuel: i64) -> Val {
    if ((b <= 0) ||
        (fuel <= 0) ||
        al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, b)), "handler"))) ||
        inst_tgts.contains_key((xa_air_blk_name(al_vec_ref(blocks, b))).to_string())) {
        cons(eq_m, ne_m)
    } else {
        let p = idom.get(b);
        if (p.is_none() || (p == b)) {
            cons(eq_m, ne_m)
        } else {
            let pblk = al_vec_ref(blocks, p);
            let bnm = (xa_air_blk_name(al_vec_ref(blocks, b))).to_string();
            let tm = xa_air_blk_term(pblk);
            let tas = if ((pred_cnt.get(b) == 1) && (!tm.is_none()) && (xa_air_term_op(tm).to_string() == "br")) {
                xa_air_term_args(tm)
            } else {
                None
            };
            let ok = (
                (xa_list_len(tas) >= 3) &&
                (
                    al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) &&
                    (
                        al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) &&
                        (
                            al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")) &&
                            (!((xa_air_v_op_arg1(nth(1, tas))).to_string() == (xa_air_v_op_arg1(nth(2, tas))).to_string()))
                        )
                    )
                )
            );
            let is_t = (if al_truthy(&(ok)) { ((xa_air_v_op_arg1(nth(1, tas))).to_string() == bnm) } else { None });
            let is_f = (if al_truthy(&(ok)) { ((xa_air_v_op_arg1(nth(2, tas))).to_string() == bnm) } else { None });
            let ci = if (al_truthy(&(is_t)) || al_truthy(&(is_f))) {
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
            xa_air_r2jt_facts(p, blocks, idom, pred_cnt, def_m, inst_tgts, em1, nm1, al_wrap((fuel - 1)))
        }
    }
}

/// Match a 1-instruction `(l.eq x (i K))` + `br` join block `J` (0/1 param; no `inst-tgts`, no `term-attrs`, no facts/escape).
// local
fn xa_air_r2jt_match_join(fn_: Val, jblk: Val, jid: i64, blocks: Val, nb: i64, inst_tgts: Val) -> Val {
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
        (pairp(jps) && pairp(tail(jps)))) {
        None
    } else {
        let ci = iv[0];
        let ds = xa_air_inst_dsts(ci);
        let cas = xa_air_inst_args(ci);
        let tas = xa_air_term_args(tm);
        let p0 = (if pairp(jps) { xa_air_v_param_name(head(jps)) } else { None });
        let cd = (if (pairp(ds) && tail(ds).is_none()) { xa_air_v_dst_name(head(ds)) } else { None });
        let esc_d = (if cd.is_none() { HashMap::new() } else { (if p0.is_none() { map_put(HashMap::new(), cd, true) } else { map_put(map_put(HashMap::new(), p0, true), cd, true) }) });
        let p0_ok = if (!cd.is_none()) {
            if xa_air_inst_facts(ci).is_none() {
                if al_truthy(&(xa_air_r2jt_attrs_ok_p(xa_air_inst_attrs(ci)))) {
                    if (p0.is_none() ||
                            (!(p0 == if (pairp(cas) && al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var"))) {
                                xa_air_v_op_arg1(nth(0, cas))
                            } else {
                                ""
                            }))) {
                        if al_truthy(&(xa_air_r2u_no_esc(blocks, 0, nb, map_put(HashMap::new(), jid, true), esc_d))) {
                            xa_air_r2u_facts_clean_p(fn_, blocks, esc_d)
                        } else {
                            None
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
        if (al_truthy(&(p0_ok)) &&
            (xa_air_inst_op(ci).to_string() == "l.eq") &&
            (xa_list_len(cas) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, cas)), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, cas))))) &&
            (xa_list_len(tas) >= 3) &&
            al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, tas)) == cd) &&
            al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) &&
            al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")) &&
            al_truthy(&(xa_air_r2u_no_esc_ops(nth(2, nth(1, tas)), map_put(HashMap::new(), cd, true)))) &&
            al_truthy(&(xa_air_r2u_no_esc_ops(nth(2, nth(2, tas)), map_put(HashMap::new(), cd, true))))) {
            vec![xa_air_v_op_arg1(nth(0, cas)), xa_air_v_op_arg1(nth(1, cas)), nth(1, tas), nth(2, tas), p0]
        } else {
            None
        }
    }
}

// local
fn xa_air_r2jt_tgt_ok_p(bref: Val, blkidx: Val, blocks: Val, inst_tgts: Val) -> Val {
    let nm = xa_air_v_op_arg1(bref).to_string();
    let sid = blkidx.get(nm);
    if (!sid.is_none()) {
        if (!inst_tgts.contains_key(nm)) {
            {
                let sat = xa_air_blk_attrs(al_vec_ref(blocks, sid));
                (
                    (!(al_truthy(&(xa_air_v_has_attr_p(sat, "handler"))))) &&
                    (!(al_truthy(&(xa_air_v_has_attr_p(sat, "loop-header")))))
                )
            }
        } else {
            None
        }
    } else {
        None
    }
}

// local
fn xa_air_r2jt_scan(fn_: Val, blocks: Vec<Val>, b: i64, nb: i64, blkidx: Val, idom: Val, pred_cnt: Val, def_m: Val, inst_tgts: Val, acc: Val, chg: Val) -> Val {
    if (b >= nb) {
        cons((if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { blocks }), chg)
    } else {
        let blk = al_vec_ref(blocks, b);
        let tm = xa_air_blk_term(blk);
        if (tm.is_none() ||
            (!(xa_air_term_op(tm).to_string() == "jump")) ||
            (!xa_air_term_attrs(tm).is_none())) {
            xa_air_r2jt_scan(fn_, blocks, al_wrap((b + 1)), nb, blkidx, idom, pred_cnt, def_m, inst_tgts, cons(blk, acc), chg)
        } else {
            let bref = head(xa_air_term_args(tm));
            let jid = blkidx.get(xa_air_v_op_arg1(bref).to_string());
            let mj = if ((!jid.is_none()) && (!(jid == b))) {
                xa_air_r2jt_match_join(fn_, al_vec_ref(blocks, jid), jid, blocks, nb, inst_tgts)
            } else {
                None
            };
            if mj.is_none() {
                xa_air_r2jt_scan(fn_, blocks, al_wrap((b + 1)), nb, blkidx, idom, pred_cnt, def_m, inst_tgts, cons(blk, acc), chg)
            } else {
                let fs = xa_air_r2jt_facts(b, blocks, idom, pred_cnt, def_m, inst_tgts, HashMap::new(), HashMap::new(), 24);
                let eq_v = head(fs).get(nth(0, mj));
                let is_t = ((!eq_v.is_none()) && (eq_v == nth(1, mj)));
                let is_f = (
                    ((!eq_v.is_none()) && (!(eq_v == nth(1, mj)))) ||
                    tail(fs).contains_key(concat(nth(0, mj), concat(":", number_to_string(nth(1, mj)))))
                );
                let raw_ref = (if al_truthy(&(is_t)) { nth(2, mj) } else { nth(3, mj) });
                if ((!(al_truthy(&(is_t)) || al_truthy(&(is_f)))) ||
                    (!(al_truthy(&(xa_air_r2jt_tgt_ok_p(raw_ref, blkidx, blocks, inst_tgts)))))) {
                    xa_air_r2jt_scan(fn_, blocks, al_wrap((b + 1)), nb, blkidx, idom, pred_cnt, def_m, inst_tgts, cons(blk, acc), chg)
                } else {
                    let p0 = nth(4, mj);
                    let jargs = nth(2, bref);
                    let new_ref = if ((!p0.is_none()) && pairp(jargs)) {
                        head(xa_air_opt_subst_ops(vec![raw_ref], map_put(HashMap::new(), p0, head(jargs)), None))
                    } else {
                        raw_ref
                    };
                    let nbk = xa_air_mk_blk(
                        b,
                        xa_air_blk_name(blk),
                        xa_air_blk_params(blk),
                        xa_air_blk_insts(blk),
                        xa_air_mk_term("jump", vec![new_ref], xa_air_term_src(tm), None),
                        xa_air_blk_attrs(blk)
                    );
                    xa_air_r2jt_scan(fn_, blocks, al_wrap((b + 1)), nb, blkidx, idom, pred_cnt, def_m, inst_tgts, cons(nbk, acc), true)
                }
            }
        }
    }
}

// local
fn xa_air_r2jt_rounds(fn_: Val, rem: i64) -> Val {
    if (rem <= 0) {
        fn_
    } else {
        let blocks = xa_air_fn_blocks(fn_);
        let nb = blocks.len();
        if (nb < 4) {
            fn_
        } else {
            let bi = xa_air_fn_blkidx(fn_);
            let idom = nth(2, xa_air_opt_blks_pri(blocks, bi));
            let pred_cnt = xa_air_opt_l_dp_pred_counts(blocks, 0, nb, bi, HashMap::new());
            let def_m = nth(
                0,
                xa_air_r1_scan_blks(blocks, 0, nb, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new())
            );
            let inst_tgts = xa_air_dbp_inst_tgts_blks(blocks, 0, nb, HashMap::new());
            let r = xa_air_r2jt_scan(fn_, blocks, 0, nb, bi, idom, pred_cnt, def_m, inst_tgts, None, None);
            if (!al_truthy(&(tail(r)))) {
                fn_
            } else {
                xa_air_r2jt_rounds(xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn_, head(r))), al_wrap((rem - 1)))
            }
        }
    }
}

pub fn xa_air_opt_r2_jthread_fn(fn_: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) {
        fn_
    } else {
        xa_air_r2jt_rounds(fn_, 4)
    }
}

// local
fn xa_air_r2us_count_calls(blocks: Vec<Val>, b: i64, nb: i64, fname: Val, acc: i64) -> i64 {
    if (b >= nb) {
        acc
    } else {
        xa_air_r2us_count_calls(blocks, al_wrap((b + 1)), nb, fname, xa_air_r2us_cc_insts(xa_air_blk_insts(al_vec_ref(blocks, b)), 0, (xa_air_blk_insts(al_vec_ref(blocks, b))).len(), fname, acc))
    }
}

// local
fn xa_air_r2us_cc_insts(insts: Vec<Val>, i: i64, n: i64, fname: Val, acc: i64) -> i64 {
    if (i >= n) {
        acc
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let hit = (
            ((op == "call") || (op == "call.u")) &&
            (
                pairp(as_) &&
                (
                    al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) &&
                    (xa_air_v_op_arg1(head(as_)).to_string() == fname)
                )
            )
        );
        xa_air_r2us_cc_insts(insts, al_wrap((i + 1)), n, fname, (if al_truthy(&(hit)) { al_wrap((acc + 1)) } else { acc }))
    }
}

/// W2B-2: Preheader-guarded 4x unrolling of tight strided single-store `nogc` inner loops
/// (`for (k = k0; k <= lim; k += step) buf[k] = val;`) -> 4 stores per branch + 0..3 cleanup tail.
// local
fn xa_air_r2s2_find(fn_: Val, blocks: Vec<Val>, b: i64, nb: i64, blkidx: Val, preds_m: Val, idom: Val, inst_tgts: Val) -> Val {
    if (b >= nb) {
        None
    } else {
        let hblk = al_vec_ref(blocks, b);
        let hnm = xa_air_blk_name(hblk).to_string();
        let hat = xa_air_blk_attrs(hblk);
        let ps = preds_m.get(b);
        let hps = xa_air_blk_params(hblk);
        if ((!(al_truthy(&(xa_air_v_has_attr_p(hat, "loop-header"))))) ||
            al_truthy(&(xa_air_v_has_attr_p(hat, "handler"))) ||
            inst_tgts.contains_key(hnm) ||
            (!(xa_list_len(ps) == 2))) {
            xa_air_r2s2_find(fn_, blocks, al_wrap((b + 1)), nb, blkidx, preds_m, idom, inst_tgts)
        } else {
            let p0 = nth(0, ps);
            let p1 = nth(1, ps);
            let pre = (if (al_truthy(&(xa_air_r1_dom_p(b, p0, idom, nb))) &&
                (!(al_truthy(&(xa_air_r1_dom_p(b, p1, idom, nb)))))) { p1 } else { (if (al_truthy(&(xa_air_r1_dom_p(b, p1, idom, nb))) &&
                (!(al_truthy(&(xa_air_r1_dom_p(b, p0, idom, nb)))))) { p0 } else { -1 }) });
            let lat = (if (pre == p0) { p1 } else { p0 });
            let pblk = (if (pre >= 0) { al_vec_ref(blocks, pre) } else { None });
            let lblk = (if (pre >= 0) { al_vec_ref(blocks, lat) } else { None });
            let ptm = (if pblk.is_none() { None } else { xa_air_blk_term(pblk) });
            let htm = xa_air_blk_term(hblk);
            let his = xa_air_blk_insts(hblk);
            let ltm = (if lblk.is_none() { None } else { xa_air_blk_term(lblk) });
            let lis = (if lblk.is_none() { None } else { xa_air_blk_insts(lblk) });
            if ((pre < 0) ||
                ptm.is_none() ||
                (!(xa_air_term_op(ptm).to_string() == "jump")) ||
                (!xa_air_term_attrs(ptm).is_none()) ||
                al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(pblk), "handler"))) ||
                inst_tgts.contains_key(xa_air_blk_name(pblk).to_string()) ||
                htm.is_none() ||
                (!(xa_air_term_op(htm).to_string() == "br")) ||
                (!xa_air_term_attrs(htm).is_none()) ||
                (!(his.len() == 1)) ||
                ltm.is_none() ||
                (!(xa_air_term_op(ltm).to_string() == "jump")) ||
                (!xa_air_term_attrs(ltm).is_none()) ||
                (!(lis.len() == 2)) ||
                al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(lblk), "handler"))) ||
                inst_tgts.contains_key(xa_air_blk_name(lblk).to_string()) ||
                (!(xa_list_len(hps) == 2)) ||
                (!((xa_air_v_param_type(nth(1, hps))).to_string() == "i64")) ||
                (!xa_air_blk_params(lblk).is_none())) {
                xa_air_r2s2_find(fn_, blocks, al_wrap((b + 1)), nb, blkidx, preds_m, idom, inst_tgts)
            } else {
                let ci = his[0];
                let cas = xa_air_inst_args(ci);
                let htas = xa_air_term_args(htm);
                let st_ins = lis[0];
                let add_ins = lis[1];
                let st_as = xa_air_inst_args(st_ins);
                let add_as = xa_air_inst_args(add_ins);
                let p0nm = xa_air_v_param_name(nth(0, hps));
                let ivnm = xa_air_v_param_name(nth(1, hps));
                let cds = xa_air_inst_dsts(ci);
                let cdnm = (if (pairp(cds) && tail(cds).is_none()) { xa_air_v_dst_name(head(cds)) } else { None });
                let ltas = nth(2, head(xa_air_term_args(ltm)));
                let ex_as = if ((xa_list_len(htas) >= 3) && al_eq(xa_air_v_op_tag(nth(1, htas)), sym("blk-ref"))) {
                    nth(2, nth(1, htas))
                } else {
                    None
                };
                let st_ty = if (pairp(st_as) && al_eq(xa_air_v_op_tag(nth(0, st_as)), sym("imm-type"))) {
                    (xa_air_v_op_arg1(nth(0, st_as))).to_string()
                } else {
                    ""
                };
                let raw_st = (
                    (st_ty == "i8") ||
                    (
                        (st_ty == "i16") ||
                        ((st_ty == "i32") || ((st_ty == "i64") || ((st_ty == "f32") || (st_ty == "f64"))))
                    )
                );
                let ok = if (!cdnm.is_none()) {
                    if al_truthy(&(raw_st)) {
                        if (xa_air_inst_op(ci).to_string() == "l.gt") {
                            if (xa_list_len(cas) == 2) {
                                if xa_air_inst_facts(ci).is_none() {
                                    if al_truthy(&(xa_air_r2jt_attrs_ok_p(xa_air_inst_attrs(ci)))) {
                                        if xa_air_inst_facts(add_ins).is_none() {
                                            if al_truthy(&(xa_air_r2jt_attrs_ok_p(xa_air_inst_attrs(add_ins)))) {
                                                if al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var")) {
                                                    if (xa_air_v_op_arg1(nth(0, cas)) == ivnm) {
                                                        if al_eq(xa_air_v_op_tag(nth(1, cas)), sym("imm-i")) {
                                                            if al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, cas))))) {
                                                                if (xa_air_v_op_arg1(nth(1, cas)) > 8) {
                                                                    if (xa_air_v_op_arg1(nth(1, cas)) <= 1000000000) {
                                                                        if al_eq(xa_air_v_op_tag(nth(0, htas)), sym("var")) {
                                                                            if (xa_air_v_op_arg1(nth(0, htas)) == cdnm) {
                                                                                if pairp(ex_as) {
                                                                                    if tail(ex_as).is_none() {
                                                                                        if al_eq(xa_air_v_op_tag(head(ex_as)), sym("var")) {
                                                                                            if (xa_air_v_op_arg1(head(ex_as)) == p0nm) {
                                                                                                if al_eq(xa_air_v_op_tag(nth(2, htas)), sym("blk-ref")) {
                                                                                                    if (blkidx.get(xa_air_v_op_arg1(nth(2, htas))) == lat) {
                                                                                                        if al_truthy(&(xa_air_r2u_no_esc(
                                                                                                                blocks,
                                                                                                                0,
                                                                                                                nb,
                                                                                                                map_put(map_put(HashMap::new(), b, true), lat, true),
                                                                                                                map_put(map_put(map_put(HashMap::new(), p0nm, true), ivnm, true), cdnm, true)
                                                                                                            ))) {
                                                                                                            if (xa_air_inst_op(st_ins).to_string() == "l.storex") {
                                                                                                                if (xa_list_len(st_as) == 6) {
                                                                                                                    if xa_air_inst_attrs(st_ins).is_none() {
                                                                                                                        if xa_air_inst_facts(st_ins).is_none() {
                                                                                                                            if al_eq(xa_air_v_op_tag(nth(1, st_as)), sym("var")) {
                                                                                                                                if (xa_air_v_op_arg1(nth(1, st_as)) == p0nm) {
                                                                                                                                    if al_eq(xa_air_v_op_tag(nth(2, st_as)), sym("var")) {
                                                                                                                                        if (xa_air_v_op_arg1(nth(2, st_as)) == ivnm) {
                                                                                                                                            if (xa_air_inst_op(add_ins).to_string() == "l.add") {
                                                                                                                                                if (xa_list_len(add_as) == 2) {
                                                                                                                                                    if al_eq(xa_air_v_op_tag(nth(0, add_as)), sym("var")) {
                                                                                                                                                        if (xa_air_v_op_arg1(nth(0, add_as)) == ivnm) {
                                                                                                                                                            if al_eq(xa_air_v_op_tag(nth(1, add_as)), sym("var")) {
                                                                                                                                                                if al_truthy(&({
                                                                                                                                                                        let anm = xa_air_v_dst_name(head(xa_air_inst_dsts(add_ins)));
                                                                                                                                                                        let loc_d = map_put(map_put(map_put(map_put(HashMap::new(), p0nm, true), ivnm, true), cdnm, true), anm, true);
                                                                                                                                                                        if al_truthy(&(xa_air_r2u_no_esc_ops(vec![nth(3, st_as), nth(4, st_as), nth(5, st_as), nth(1, add_as)], loc_d))) {
                                                                                                                                                                            xa_air_r2u_facts_clean_p(fn_, blocks, loc_d)
                                                                                                                                                                        } else {
                                                                                                                                                                            None
                                                                                                                                                                        }
                                                                                                                                                                    })) {
                                                                                                                                                                    (
                                                                                                                                                                        (xa_list_len(ltas) == 2) &&
                                                                                                                                                                        (
                                                                                                                                                                            al_eq(xa_air_v_op_tag(nth(0, ltas)), sym("var")) &&
                                                                                                                                                                            (
                                                                                                                                                                                (xa_air_v_op_arg1(nth(0, ltas)) == p0nm) &&
                                                                                                                                                                                (
                                                                                                                                                                                    al_eq(xa_air_v_op_tag(nth(1, ltas)), sym("var")) &&
                                                                                                                                                                                    (xa_air_v_op_arg1(nth(1, ltas)) == xa_air_v_dst_name(head(xa_air_inst_dsts(add_ins))))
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
                    vec![b, pre, lat, xa_air_v_op_arg1(nth(1, cas)), xa_air_v_op_arg1(nth(1, add_as))]
                } else {
                    xa_air_r2s2_find(fn_, blocks, al_wrap((b + 1)), nb, blkidx, preds_m, idom, inst_tgts)
                }
            }
        }
    }
}

pub fn xa_air_opt_r2_unroll2_strided_fn(fn_: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) {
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
            let preds_m = xa_air_r2u_preds(blocks, 0, nb, bi, HashMap::new());
            let hit = xa_air_r2s2_find(fn_, blocks, 1, nb, bi, preds_m, idom, xa_air_dbp_inst_tgts_blks(blocks, 0, nb, HashMap::new()));
            if hit.is_none() {
                fn_
            } else {
                let hbid = nth(0, hit);
                let pre = nth(1, hit);
                let lat = nth(2, hit);
                let lim = nth(3, hit);
                let sv = nth(4, hit);
                let hblk = al_vec_ref(blocks, hbid);
                let hnm = xa_air_blk_name(hblk).to_string();
                let pblk = al_vec_ref(blocks, pre);
                let ptm = xa_air_blk_term(pblk);
                let st_as = xa_air_inst_args((xa_air_blk_insts(al_vec_ref(blocks, lat)))[0]);
                let p0 = nth(0, xa_air_blk_params(hblk));
                let p_args = nth(2, head(xa_air_term_args(ptm)));
                let h4p_nm = xa_air_opt_loop_fresh_blk(concat(hnm, "_s4p"), "", 0, bi, HashMap::new());
                let h4_nm = xa_air_opt_loop_fresh_blk(concat(hnm, "_s4h"), "", 0, bi, map_put(HashMap::new(), h4p_nm, true));
                let b4_nm = xa_air_opt_loop_fresh_blk(
                    concat(hnm, "_s4b"),
                    "",
                    0,
                    bi,
                    map_put(map_put(HashMap::new(), h4p_nm, true), h4_nm, true)
                );
                let sm1 = xa_air_opt_loop_fresh_blk("_s4_m1", "", hbid, vt, HashMap::new());
                let sg = xa_air_opt_loop_fresh_blk("_s4_g", "", hbid, vt, map_put(HashMap::new(), sm1, true));
                let s2 = xa_air_opt_loop_fresh_blk(
                    "_s4_s2",
                    "",
                    hbid,
                    vt,
                    map_put(map_put(HashMap::new(), sm1, true), sg, true)
                );
                let s3 = xa_air_opt_loop_fresh_blk(
                    "_s4_s3",
                    "",
                    hbid,
                    vt,
                    map_put(map_put(map_put(HashMap::new(), sm1, true), sg, true), s2, true)
                );
                let s4 = xa_air_opt_loop_fresh_blk(
                    "_s4_s4",
                    "",
                    hbid,
                    vt,
                    map_put(map_put(map_put(map_put(HashMap::new(), sm1, true), sg, true), s2, true), s3, true)
                );
                let lm3 = xa_air_opt_loop_fresh_blk(
                    "_s4_lm",
                    "",
                    hbid,
                    vt,
                    map_put(map_put(map_put(map_put(map_put(HashMap::new(), sm1, true), sg, true), s2, true), s3, true), s4, true)
                );
                let tk0 = map_put(map_put(map_put(map_put(map_put(map_put(HashMap::new(), sm1, true), sg, true), s2, true), s3, true), s4, true), lm3, true);
                let p0_4 = xa_air_opt_loop_fresh_blk("_s4_v", "", hbid, vt, tk0);
                let k0 = xa_air_opt_loop_fresh_blk("_s4_k0", "", hbid, vt, map_put(tk0, p0_4, true));
                let c4 = xa_air_opt_loop_fresh_blk("_s4_c", "", hbid, vt, map_put(map_put(tk0, p0_4, true), k0, true));
                let k1 = xa_air_opt_loop_fresh_blk(
                    "_s4_k1",
                    "",
                    hbid,
                    vt,
                    map_put(map_put(map_put(tk0, p0_4, true), k0, true), c4, true)
                );
                let k2 = xa_air_opt_loop_fresh_blk(
                    "_s4_k2",
                    "",
                    hbid,
                    vt,
                    map_put(map_put(map_put(map_put(tk0, p0_4, true), k0, true), c4, true), k1, true)
                );
                let k3 = xa_air_opt_loop_fresh_blk(
                    "_s4_k3",
                    "",
                    hbid,
                    vt,
                    map_put(map_put(map_put(map_put(map_put(tk0, p0_4, true), k0, true), c4, true), k1, true), k2, true)
                );
                let k4 = xa_air_opt_loop_fresh_blk(
                    "_s4_k4",
                    "",
                    hbid,
                    vt,
                    map_put(map_put(map_put(map_put(map_put(map_put(tk0, p0_4, true), k0, true), c4, true), k1, true), k2, true), k3, true)
                );
                let maxs = (lim >> 2);
                let h_ex = nth(1, xa_air_term_args(xa_air_blk_term(hblk)));
                let ck0 = xa_air_opt_loop_fresh_blk(
                    "_s4_ck",
                    "",
                    hbid,
                    vt,
                    map_put(map_put(map_put(map_put(map_put(map_put(map_put(tk0, p0_4, true), k0, true), c4, true), k1, true), k2, true), k3, true), k4, true)
                );
                let chk_nm = xa_air_opt_loop_fresh_blk(
                    concat(hnm, "_s4c"),
                    "",
                    0,
                    bi,
                    map_put(map_put(map_put(HashMap::new(), h4p_nm, true), h4_nm, true), b4_nm, true)
                );
                let pis = xa_air_list_to_vec(
                    xa_append_fast(
                        reverse(xa_air_opt_gvn_prefix(xa_air_blk_insts(pblk), 0, xa_air_blk_insts(pblk).len(), None)),
                        vec![
                            xa_air_mk_inst(
                                vec![vec![ck0, "b1"]],
                                "l.gt",
                                vec![nth(1, p_args), vec![sym("imm-i"), lim]],
                                None,
                                None,
                                None
                            )
                        ]
                    )
                );
                let npblk = xa_air_mk_blk(
                    pre,
                    xa_air_blk_name(pblk),
                    xa_air_blk_params(pblk),
                    pis,
                    xa_air_mk_term(
                        "br",
                        vec![
                            vec![sym("var"), ck0],
                            vec![sym("blk-ref"), xa_air_v_op_arg1(h_ex), vec![nth(0, p_args)]],
                            vec![sym("blk-ref"), chk_nm, None]
                        ],
                        xa_air_term_src(ptm),
                        None
                    ),
                    xa_air_blk_attrs(pblk)
                );
                let chk_blk = xa_air_mk_blk(
                    -1,
                    chk_nm,
                    None,
                    xa_air_list_to_vec(
                        vec![
                            xa_air_mk_inst(
                                vec![vec![sm1, "i64"]],
                                "l.sub",
                                vec![vec![sym("var"), sv], vec![sym("imm-i"), 1]],
                                None,
                                None,
                                None
                            ),
                            xa_air_mk_inst(
                                vec![vec![sg, "b1"]],
                                "l.ult",
                                vec![vec![sym("var"), sm1], vec![sym("imm-i"), maxs]],
                                None,
                                None,
                                None
                            )
                        ]
                    ),
                    xa_air_mk_term(
                        "br",
                        vec![vec![sym("var"), sg], vec![sym("blk-ref"), h4p_nm, None], vec![sym("blk-ref"), hnm, p_args]],
                        None,
                        None
                    ),
                    None
                );
                let h4p_blk = xa_air_mk_blk(
                    -1,
                    h4p_nm,
                    None,
                    xa_air_list_to_vec(
                        vec![
                            xa_air_mk_inst(
                                vec![vec![s2, "i64"]],
                                "l.shl",
                                vec![vec![sym("var"), sv], vec![sym("imm-i"), 1]],
                                None,
                                None,
                                None
                            ),
                            xa_air_mk_inst(
                                vec![vec![s3, "i64"]],
                                "l.add",
                                vec![vec![sym("var"), s2], vec![sym("var"), sv]],
                                None,
                                None,
                                None
                            ),
                            xa_air_mk_inst(
                                vec![vec![s4, "i64"]],
                                "l.shl",
                                vec![vec![sym("var"), sv], vec![sym("imm-i"), 2]],
                                None,
                                None,
                                None
                            ),
                            xa_air_mk_inst(
                                vec![vec![lm3, "i64"]],
                                "l.sub",
                                vec![vec![sym("imm-i"), lim], vec![sym("var"), s3]],
                                None,
                                None,
                                None
                            )
                        ]
                    ),
                    xa_air_mk_term("jump", vec![vec![sym("blk-ref"), h4_nm, p_args]], None, None),
                    None
                );
                let h4_blk = xa_air_mk_blk(
                    -1,
                    h4_nm,
                    vec![cons(p0_4, tail(p0)), vec![k0, "i64", None]],
                    xa_air_list_to_vec(
                        vec![
                            xa_air_mk_inst(
                                vec![vec![c4, "b1"]],
                                "l.gt",
                                vec![vec![sym("var"), k0], vec![sym("var"), lm3]],
                                None,
                                None,
                                None
                            )
                        ]
                    ),
                    xa_air_mk_term(
                        "br",
                        vec![
                            vec![sym("var"), c4],
                            vec![sym("blk-ref"), hnm, vec![vec![sym("var"), p0_4], vec![sym("var"), k0]]],
                            vec![sym("blk-ref"), b4_nm, None]
                        ],
                        None,
                        None
                    ),
                    vec!["loop-header"]
                );
                let b4_blk = xa_air_mk_blk(
                    -1,
                    b4_nm,
                    None,
                    xa_air_list_to_vec(
                        vec![
                            xa_air_mk_inst(
                                None,
                                "l.storex",
                                vec![
                                    nth(0, st_as),
                                    vec![sym("var"), p0_4],
                                    vec![sym("var"), k0],
                                    nth(3, st_as),
                                    nth(4, st_as),
                                    nth(5, st_as)
                                ],
                                None,
                                None,
                                None
                            ),
                            xa_air_mk_inst(
                                vec![vec![k1, "i64"]],
                                "l.add",
                                vec![vec![sym("var"), k0], vec![sym("var"), sv]],
                                None,
                                None,
                                None
                            ),
                            xa_air_mk_inst(
                                None,
                                "l.storex",
                                vec![
                                    nth(0, st_as),
                                    vec![sym("var"), p0_4],
                                    vec![sym("var"), k1],
                                    nth(3, st_as),
                                    nth(4, st_as),
                                    nth(5, st_as)
                                ],
                                None,
                                None,
                                None
                            ),
                            xa_air_mk_inst(
                                vec![vec![k2, "i64"]],
                                "l.add",
                                vec![vec![sym("var"), k0], vec![sym("var"), s2]],
                                None,
                                None,
                                None
                            ),
                            xa_air_mk_inst(
                                None,
                                "l.storex",
                                vec![
                                    nth(0, st_as),
                                    vec![sym("var"), p0_4],
                                    vec![sym("var"), k2],
                                    nth(3, st_as),
                                    nth(4, st_as),
                                    nth(5, st_as)
                                ],
                                None,
                                None,
                                None
                            ),
                            xa_air_mk_inst(
                                vec![vec![k3, "i64"]],
                                "l.add",
                                vec![vec![sym("var"), k0], vec![sym("var"), s3]],
                                None,
                                None,
                                None
                            ),
                            xa_air_mk_inst(
                                None,
                                "l.storex",
                                vec![
                                    nth(0, st_as),
                                    vec![sym("var"), p0_4],
                                    vec![sym("var"), k3],
                                    nth(3, st_as),
                                    nth(4, st_as),
                                    nth(5, st_as)
                                ],
                                None,
                                None,
                                None
                            ),
                            xa_air_mk_inst(
                                vec![vec![k4, "i64"]],
                                "l.add",
                                vec![vec![sym("var"), k0], vec![sym("var"), s4]],
                                None,
                                None,
                                None
                            )
                        ]
                    ),
                    xa_air_mk_term(
                        "jump",
                        vec![vec![sym("blk-ref"), h4_nm, vec![vec![sym("var"), p0_4], vec![sym("var"), k4]]]],
                        None,
                        None
                    ),
                    None
                );
                let blks1 = xa_air_r2_apply_edits(blocks, 0, nb, map_put(HashMap::new(), pre, npblk), None);
                xa_air_opt_rebuild_fn(
                    fn_,
                    xa_air_opt_l_append_blks(blks1, 0, nb, vec![chk_blk, h4p_blk, h4_blk, b4_blk], None)
                )
            }
        }
    }
}

/// W2B-1: Store-Seeded Bottom-Up 2-Lane `(vec f64 2)` SLP Vectorizer (zero false cross-field pairings).
/// Step 1: Collect adjacent `f64` store seeds `(base, d) + (base, d+8)` and walk backwards through isomorphic
/// `l.fadd`/`l.fsub`/`l.fmul` trees to exact `(base, o) + (base, o+8)` load pairs (`want-ld`: `p0|p1 -> t`).
/// Step 2: Run the O(N) forward emitter ONLY on load pairs in `want-ld` (guaranteeing exact `(x,y)` & `(vx,vy)` pairing!).
// local
fn xa_air_r2v_store_seeds(insts: Vec<Val>, i: i64, n: i64, acc: Val) -> Val {
    if (al_wrap((i + 1)) >= n) {
        acc
    } else {
        let i0 = al_vec_ref(insts, i);
        let i1 = al_vec_ref(insts, al_wrap((i + 1)));
        let a0 = xa_air_inst_args(i0);
        let a1 = xa_air_inst_args(i1);
        let ok = if (xa_air_inst_op(i0).to_string() == "l.store") {
            if (xa_air_inst_op(i1).to_string() == "l.store") {
                if (xa_list_len(a0) == 4) {
                    if (xa_list_len(a1) == 4) {
                        if al_eq(xa_air_v_op_tag(nth(0, a0)), sym("imm-type")) {
                            if ((xa_air_v_op_arg1(nth(0, a0))).to_string() == "f64") {
                                if al_eq(xa_air_v_op_tag(nth(0, a1)), sym("imm-type")) {
                                    if ((xa_air_v_op_arg1(nth(0, a1))).to_string() == "f64") {
                                        if al_eq(xa_air_v_op_tag(nth(1, a0)), sym("var")) {
                                            if al_eq(xa_air_v_op_tag(nth(1, a1)), sym("var")) {
                                                if (xa_air_v_op_arg1(nth(1, a0)) == xa_air_v_op_arg1(nth(1, a1))) {
                                                    if al_eq(xa_air_v_op_tag(nth(2, a0)), sym("imm-i")) {
                                                        if al_eq(xa_air_v_op_tag(nth(2, a1)), sym("imm-i")) {
                                                            if al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(2, a0))))) {
                                                                if al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(2, a1))))) {
                                                                    (
                                                                        (al_wrap((xa_air_v_op_arg1(nth(2, a0)) + 8)) == xa_air_v_op_arg1(nth(2, a1))) &&
                                                                        (
                                                                            xa_air_inst_attrs(i0).is_none() &&
                                                                            (
                                                                                xa_air_inst_attrs(i1).is_none() &&
                                                                                (
                                                                                    xa_air_inst_facts(i0).is_none() &&
                                                                                    (
                                                                                        xa_air_inst_facts(i1).is_none() &&
                                                                                        (
                                                                                            al_eq(xa_air_v_op_tag(nth(3, a0)), sym("var")) &&
                                                                                            al_eq(xa_air_v_op_tag(nth(3, a1)), sym("var"))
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
            xa_air_r2v_store_seeds(insts, al_wrap((i + 2)), n, cons(cons(xa_air_v_op_arg1(nth(3, a0)), xa_air_v_op_arg1(nth(3, a1))), acc))
        } else {
            xa_air_r2v_store_seeds(insts, al_wrap((i + 1)), n, acc)
        }
    }
}

// local
fn xa_air_r2v_want_walk(wl: Val, def_m: Val, pos_m: Val, seen: Val, want_ld: Val, want_bin: Val, fuel: i64) -> Val {
    if (wl.is_none() || (fuel <= 0)) {
        cons(want_ld, want_bin)
    } else {
        let pr = head(wl);
        let a = head(pr);
        let b = tail(pr);
        let pk = concat(a, concat("|", b));
        if ((a == b) || seen.contains_key(pk)) {
            xa_air_r2v_want_walk(tail(wl), def_m, pos_m, seen, want_ld, want_bin, fuel)
        } else {
            let seen1 = map_put(seen, pk, true);
            let ia = def_m.get(a);
            let ib = def_m.get(b);
            if (ia.is_none() || ib.is_none()) {
                xa_air_r2v_want_walk(tail(wl), def_m, pos_m, seen1, want_ld, want_bin, al_wrap((fuel - 1)))
            } else {
                let oa = xa_air_inst_op(ia).to_string();
                let ob = xa_air_inst_op(ib).to_string();
                let aa = xa_air_inst_args(ia);
                let ab = xa_air_inst_args(ib);
                let pa = pos_m.get(a);
                let pb = pos_m.get(b);
                if ((oa == "l.load") &&
                    (ob == "l.load") &&
                    (xa_list_len(aa) == 3) &&
                    (xa_list_len(ab) == 3) &&
                    xa_air_inst_attrs(ia).is_none() &&
                    xa_air_inst_attrs(ib).is_none() &&
                    xa_air_inst_facts(ia).is_none() &&
                    xa_air_inst_facts(ib).is_none() &&
                    al_eq(xa_air_v_op_tag(nth(0, aa)), sym("imm-type")) &&
                    ((xa_air_v_op_arg1(nth(0, aa))).to_string() == "f64") &&
                    al_eq(xa_air_v_op_tag(nth(0, ab)), sym("imm-type")) &&
                    ((xa_air_v_op_arg1(nth(0, ab))).to_string() == "f64") &&
                    al_eq(xa_air_v_op_tag(nth(1, aa)), sym("var")) &&
                    al_eq(xa_air_v_op_tag(nth(1, ab)), sym("var")) &&
                    (xa_air_v_op_arg1(nth(1, aa)) == xa_air_v_op_arg1(nth(1, ab))) &&
                    al_eq(xa_air_v_op_tag(nth(2, aa)), sym("imm-i")) &&
                    al_eq(xa_air_v_op_tag(nth(2, ab)), sym("imm-i")) &&
                    al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(2, aa))))) &&
                    al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(2, ab))))) &&
                    (al_wrap((xa_air_v_op_arg1(nth(2, aa)) + 8)) == xa_air_v_op_arg1(nth(2, ab)))) {
                    xa_air_r2v_want_walk(tail(wl), def_m, pos_m, seen1, map_put(want_ld, pk, cons(a, b)), want_bin, al_wrap((fuel - 1)))
                } else if ((!pa.is_none()) &&
                    (!pb.is_none()) &&
                    (pa < pb) &&
                    xa_air_inst_attrs(ia).is_none() &&
                    xa_air_inst_attrs(ib).is_none() &&
                    xa_air_inst_facts(ia).is_none() &&
                    xa_air_inst_facts(ib).is_none() &&
                    (oa == ob) &&
                    (!xa_air_r2v_fop(oa).is_none()) &&
                    (xa_list_len(aa) == 2) &&
                    (xa_list_len(ab) == 2) &&
                    al_eq(xa_air_v_op_tag(nth(0, aa)), sym("var")) &&
                    al_eq(xa_air_v_op_tag(nth(0, ab)), sym("var")) &&
                    al_eq(xa_air_v_op_tag(nth(1, aa)), sym("var")) &&
                    al_eq(xa_air_v_op_tag(nth(1, ab)), sym("var"))) {
                    let wb1 = map_put(want_bin, a, vec![
                        b,
                        oa,
                        xa_air_v_op_arg1(nth(0, aa)),
                        xa_air_v_op_arg1(nth(1, aa)),
                        xa_air_v_op_arg1(nth(0, ab)),
                        xa_air_v_op_arg1(nth(1, ab))
                    ]);
                    xa_air_r2v_want_walk(cons(
                        cons(xa_air_v_op_arg1(nth(0, aa)), xa_air_v_op_arg1(nth(0, ab))),
                        cons(cons(xa_air_v_op_arg1(nth(1, aa)), xa_air_v_op_arg1(nth(1, ab))), tail(wl))
                    ), def_m, pos_m, seen1, want_ld, wb1, al_wrap((fuel - 1)))
                } else {
                    xa_air_r2v_want_walk(tail(wl), def_m, pos_m, seen1, want_ld, want_bin, al_wrap((fuel - 1)))
                }
            }
        }
    }
}

/// Resolve paired operand `(a, b)` into `'vec` or `'sca` (broadcast) when BOTH are already ready in `lane-m` / `def-before`.
// local
fn xa_air_r2v_pair_ready(a: Val, b: Val, lane_m: Val, pair_m: Val) -> Val {
    if (a == b) {
        cons(sym("sca"), a)
    } else if (!((pair_m.get(concat(a, concat("|", b)))).is_none())) {
        cons(sym("vec"), pair_m.get(concat(a, concat("|", b))))
    } else {
        let la = lane_m.get(a);
        let lb = lane_m.get(b);
        if ((!la.is_none()) &&
            (!lb.is_none()) &&
            (nth(0, la) == nth(0, lb)) &&
            (nth(1, la) == 0) &&
            (nth(1, lb) == 1)) {
            cons(sym("vec"), nth(0, la))
        } else {
            None
        }
    }
}

// local
fn xa_air_r2v_v2ty() -> Val {
    vec![sym("vec"), "f64", 2]
}

// local
fn xa_air_r2v_fop(op: Val) -> Val {
    if (op == "l.fadd") {
        "v.add"
    } else if (op == "l.fsub") {
        "v.sub"
    } else if (op == "l.fmul") {
        "v.mul"
    } else {
        None
    }
}

// local
fn xa_air_r2v_lkey(opnd: Val, lane_m: Val, want_lane: i64) -> Val {
    if (!(al_eq(xa_air_v_op_tag(opnd), sym("var")))) {
        None
    } else {
        let vn = xa_air_v_op_arg1(opnd);
        let le = lane_m.get(vn);
        if ((!le.is_none()) && (nth(1, le) == want_lane)) {
            cons(sym("vec"), nth(0, le))
        } else {
            cons(sym("sca"), vn)
        }
    }
}

// local
fn xa_air_r2v_emit_vec_op(opnd_k: Val, v2ty: Val, pfx: Val, vt: Val, taken: Val, acc: Val) -> Val {
    if al_eq(head(opnd_k), sym("vec")) {
        vec![vec![sym("var"), tail(opnd_k)], acc, taken]
    } else {
        let bnm = xa_air_opt_loop_fresh_blk(pfx, "_bc", 0, vt, taken);
        let bins = xa_air_mk_inst(
            vec![vec![bnm, v2ty]],
            "v.broadcast",
            vec![vec![sym("imm-type"), v2ty], vec![sym("var"), tail(opnd_k)]],
            None,
            None,
            None
        );
        vec![vec![sym("var"), bnm], cons(bins, acc), map_put(taken, bnm, true)]
    }
}

// local
fn xa_air_r2v_blk_loop(insts: Vec<Val>, i: i64, n: i64, p0_m: Val, p1_m: Val, want_bin: Val, vt: Val, taken: Val, lane_m: Val, pair_m: Val, skip_b: Val, bin_m: Val, pend_st: Val, fwd_m: Val, sub_m: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        vec![
            if al_truthy(&(chg)) {
                xa_air_list_to_vec(reverse((if pend_st.is_none() { acc } else { cons(nth(3, pend_st), acc) })))
            } else {
                insts
            },
            taken,
            sub_m,
            chg
        ]
    } else {
        let ins_raw = al_vec_ref(insts, i);
        let ins0 = if (fwd_m.len() == 0) {
            ins_raw
        } else {
            xa_air_mk_inst(
                xa_air_inst_dsts(ins_raw),
                xa_air_inst_op(ins_raw),
                xa_air_opt_subst_ops(xa_air_inst_args(ins_raw), fwd_m, None),
                xa_air_inst_facts(ins_raw),
                xa_air_inst_src(ins_raw),
                xa_air_inst_attrs(ins_raw)
            )
        };
        let op = xa_air_inst_op(ins0).to_string();
        let as_ = xa_air_inst_args(ins0);
        let ds = xa_air_inst_dsts(ins0);
        let one = (pairp(ds) && tail(ds).is_none());
        let dnm = (if al_truthy(&(one)) { xa_air_v_dst_name(head(ds)) } else { None });
        let v2ty = xa_air_r2v_v2ty();
        if ((!pend_st.is_none()) &&
            (op == "l.store") &&
            (xa_list_len(as_) == 4) &&
            xa_air_inst_attrs(ins0).is_none() &&
            xa_air_inst_facts(ins0).is_none() &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
            ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "f64") &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == nth(0, pend_st)) &&
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(2, as_)) == al_wrap((nth(1, pend_st) + 8))) &&
            al_eq(xa_air_v_op_tag(nth(3, as_)), sym("var")) &&
            al_truthy(&({
                let blim = xa_air_r2v_f64_lim_scan(xa_air_v_val_facts(nth(0, pend_st), vt), -1, None);
                ((blim > 0) && ((nth(1, pend_st) >= 11) && (al_wrap((nth(1, pend_st) + 16)) <= blim)))
            })) &&
            (!((pair_m.get(concat(nth(2, pend_st), concat("|", xa_air_v_op_arg1(nth(3, as_)))))).is_none()))) {
            let vv = pair_m.get(concat(nth(2, pend_st), concat("|", xa_air_v_op_arg1(nth(3, as_)))));
            let vst = xa_air_mk_inst(
                None,
                "v.store",
                vec![
                    vec![sym("imm-type"), v2ty],
                    nth(1, as_),
                    vec![sym("imm-i"), nth(1, pend_st)],
                    vec![sym("var"), vv]
                ],
                None,
                None,
                None
            );
            xa_air_r2v_blk_loop(insts, al_wrap((i + 1)), n, p0_m, p1_m, want_bin, vt, taken, lane_m, pair_m, skip_b, bin_m, None, fwd_m, sub_m, cons(vst, acc), true)
        } else if ((op == "l.store") &&
            (xa_list_len(as_) == 4) &&
            xa_air_inst_attrs(ins0).is_none() &&
            xa_air_inst_facts(ins0).is_none() &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
            ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "f64") &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(2, as_))))) &&
            (xa_air_v_op_arg1(nth(2, as_)) >= 0) &&
            al_eq(xa_air_v_op_tag(nth(3, as_)), sym("var"))) {
            let acc1 = (if pend_st.is_none() { acc } else { cons(nth(3, pend_st), acc) });
            xa_air_r2v_blk_loop(insts, al_wrap((i + 1)), n, p0_m, p1_m, want_bin, vt, taken, lane_m, pair_m, skip_b, bin_m, vec![
                xa_air_v_op_arg1(nth(1, as_)),
                xa_air_v_op_arg1(nth(2, as_)),
                xa_air_v_op_arg1(nth(3, as_)),
                ins0
            ], fwd_m, sub_m, acc1, chg)
        } else if (!pend_st.is_none()) {
            xa_air_r2v_blk_loop(insts, i, n, p0_m, p1_m, want_bin, vt, taken, lane_m, pair_m, skip_b, bin_m, None, fwd_m, sub_m, cons(nth(3, pend_st), acc), chg)
        } else if (al_truthy(&(one)) && (op == "l.load") && p0_m.contains_key(dnm)) {
            let p1 = p0_m.get(dnm);
            let vnm = xa_air_opt_loop_fresh_blk("_slp_ld", "", i, vt, taken);
            let vld = xa_air_mk_inst(
                vec![vec![vnm, v2ty]],
                "v.load",
                vec![vec![sym("imm-type"), v2ty], nth(1, as_), nth(2, as_)],
                None,
                None,
                None
            );
            let e0 = xa_air_opt_loop_fresh_blk("_slp_e0_", "", i, vt, map_put(taken, vnm, true));
            let e1 = xa_air_opt_loop_fresh_blk("_slp_e1_", "", i, vt, map_put(map_put(taken, vnm, true), e0, true));
            let ex0 = xa_air_mk_inst(
                vec![vec![e0, "f64"]],
                "v.extract",
                vec![vec![sym("imm-type"), "f64"], vec![sym("var"), vnm], vec![sym("imm-i"), 0]],
                None,
                None,
                None
            );
            let ex1 = xa_air_mk_inst(
                vec![vec![e1, "f64"]],
                "v.extract",
                vec![vec![sym("imm-type"), "f64"], vec![sym("var"), vnm], vec![sym("imm-i"), 1]],
                None,
                None,
                None
            );
            let lm1 = map_put(map_put(map_put(map_put(lane_m, dnm, vec![vnm, 0]), p1, vec![vnm, 1]), e0, vec![vnm, 0]), e1, vec![vnm, 1]);
            let pm1 = map_put(map_put(pair_m, concat(dnm, concat("|", p1)), vnm), concat(e0, concat("|", e1)), vnm);
            let tk1 = map_put(map_put(map_put(taken, vnm, true), e0, true), e1, true);
            let fm1 = map_put(map_put(fwd_m, dnm, vec![sym("var"), e0]), p1, vec![sym("var"), e1]);
            let sm1 = map_put(map_put(sub_m, dnm, vec![sym("var"), e0]), p1, vec![sym("var"), e1]);
            xa_air_r2v_blk_loop(insts, al_wrap((i + 1)), n, p0_m, p1_m, want_bin, vt, tk1, lm1, pm1, skip_b, bin_m, None, fm1, sm1, cons(ex1, cons(ex0, cons(vld, acc))), true)
        } else if (al_truthy(&(one)) &&
            (((op == "l.load") && p1_m.contains_key(dnm)) || skip_b.contains_key(dnm))) {
            xa_air_r2v_blk_loop(insts, al_wrap((i + 1)), n, p0_m, p1_m, want_bin, vt, taken, lane_m, pair_m, skip_b, bin_m, None, fwd_m, sub_m, acc, true)
        } else if (al_truthy(&(one)) &&
            want_bin.contains_key(dnm) &&
            al_truthy(&({
                let wb = want_bin.get(dnm);
                let ra = xa_air_r2v_pair_ready(nth(2, wb), nth(4, wb), lane_m, pair_m);
                let rb = xa_air_r2v_pair_ready(nth(3, wb), nth(5, wb), lane_m, pair_m);
                (
                    (!ra.is_none()) &&
                    ((!rb.is_none()) && (al_eq(head(ra), sym("vec")) || al_eq(head(rb), sym("vec"))))
                )
            }))) {
            let wb = want_bin.get(dnm);
            let bnm = nth(0, wb);
            let bop = nth(1, wb);
            let ra = xa_air_r2v_pair_ready(nth(2, wb), nth(4, wb), lane_m, pair_m);
            let rb = xa_air_r2v_pair_ready(nth(3, wb), nth(5, wb), lane_m, pair_m);
            let ea = xa_air_r2v_emit_vec_op(ra, v2ty, concat("_slp_a", number_to_string(i)), vt, taken, acc);
            let eb = xa_air_r2v_emit_vec_op(rb, v2ty, concat("_slp_b", number_to_string(i)), vt, nth(2, ea), nth(1, ea));
            let vnm = xa_air_opt_loop_fresh_blk("_slp_v", "", i, vt, nth(2, eb));
            let vins = xa_air_mk_inst(
                vec![vec![vnm, v2ty]],
                xa_air_r2v_fop(bop),
                vec![nth(0, ea), nth(0, eb)],
                None,
                None,
                None
            );
            let e0 = xa_air_opt_loop_fresh_blk("_slp_x0_", "", i, vt, map_put(nth(2, eb), vnm, true));
            let e1 = xa_air_opt_loop_fresh_blk("_slp_x1_", "", i, vt, map_put(map_put(nth(2, eb), vnm, true), e0, true));
            let ex0 = xa_air_mk_inst(
                vec![vec![e0, "f64"]],
                "v.extract",
                vec![vec![sym("imm-type"), "f64"], vec![sym("var"), vnm], vec![sym("imm-i"), 0]],
                None,
                None,
                None
            );
            let ex1 = xa_air_mk_inst(
                vec![vec![e1, "f64"]],
                "v.extract",
                vec![vec![sym("imm-type"), "f64"], vec![sym("var"), vnm], vec![sym("imm-i"), 1]],
                None,
                None,
                None
            );
            let tk1 = map_put(map_put(map_put(nth(2, eb), vnm, true), e0, true), e1, true);
            let lm1 = map_put(map_put(map_put(map_put(lane_m, dnm, vec![vnm, 0]), bnm, vec![vnm, 1]), e0, vec![vnm, 0]), e1, vec![vnm, 1]);
            let pm1 = map_put(map_put(pair_m, concat(dnm, concat("|", bnm)), vnm), concat(e0, concat("|", e1)), vnm);
            let fm1 = map_put(map_put(fwd_m, dnm, vec![sym("var"), e0]), bnm, vec![sym("var"), e1]);
            let sm1 = map_put(map_put(sub_m, dnm, vec![sym("var"), e0]), bnm, vec![sym("var"), e1]);
            xa_air_r2v_blk_loop(insts, al_wrap((i + 1)), n, p0_m, p1_m, want_bin, vt, tk1, lm1, pm1, map_put(skip_b, bnm, true), bin_m, None, fm1, sm1, cons(ex1, cons(ex0, cons(vins, nth(1, eb)))), true)
        } else if (al_truthy(&(one)) &&
            (!xa_air_r2v_fop(op).is_none()) &&
            (xa_list_len(as_) == 2) &&
            xa_air_inst_attrs(ins0).is_none() &&
            xa_air_inst_facts(ins0).is_none()) {
            let a0 = nth(0, as_);
            let a1 = nth(1, as_);
            let k0a = xa_air_r2v_lkey(a0, lane_m, 0);
            let k0b = xa_air_r2v_lkey(a1, lane_m, 0);
            let k1a = xa_air_r2v_lkey(a0, lane_m, 1);
            let k1b = xa_air_r2v_lkey(a1, lane_m, 1);
            let has_v0 = (
                (!k0a.is_none()) &&
                ((!k0b.is_none()) && (al_eq(head(k0a), sym("vec")) || al_eq(head(k0b), sym("vec"))))
            );
            let has_v1 = (
                (!k1a.is_none()) &&
                ((!k1b.is_none()) && (al_eq(head(k1a), sym("vec")) || al_eq(head(k1b), sym("vec"))))
            );
            let bkey1 = if al_truthy(&(has_v1)) {
                concat(op, concat(":", concat(head(k1a).to_string(), concat(":", concat(tail(k1a), concat("|", concat(head(k1b).to_string(), concat(":", tail(k1b)))))))))
            } else {
                None
            };
            let hit0 = (if bkey1.is_none() { None } else { bin_m.get(bkey1) });
            if (!hit0.is_none()) {
                let ea = xa_air_r2v_emit_vec_op(k1a, v2ty, concat("_slp_a", number_to_string(i)), vt, taken, acc);
                let eb = xa_air_r2v_emit_vec_op(k1b, v2ty, concat("_slp_b", number_to_string(i)), vt, nth(2, ea), nth(1, ea));
                let vnm = xa_air_opt_loop_fresh_blk("_slp_v", "", i, vt, nth(2, eb));
                let vins = xa_air_mk_inst(
                    vec![vec![vnm, v2ty]],
                    xa_air_r2v_fop(op),
                    vec![nth(0, ea), nth(0, eb)],
                    None,
                    None,
                    None
                );
                let e0 = xa_air_opt_loop_fresh_blk("_slp_x0_", "", i, vt, map_put(nth(2, eb), vnm, true));
                let e1 = xa_air_opt_loop_fresh_blk("_slp_x1_", "", i, vt, map_put(map_put(nth(2, eb), vnm, true), e0, true));
                let ex0 = xa_air_mk_inst(
                    vec![vec![e0, "f64"]],
                    "v.extract",
                    vec![vec![sym("imm-type"), "f64"], vec![sym("var"), vnm], vec![sym("imm-i"), 0]],
                    None,
                    None,
                    None
                );
                let ex1 = xa_air_mk_inst(
                    vec![vec![e1, "f64"]],
                    "v.extract",
                    vec![vec![sym("imm-type"), "f64"], vec![sym("var"), vnm], vec![sym("imm-i"), 1]],
                    None,
                    None,
                    None
                );
                let tk1 = map_put(map_put(map_put(nth(2, eb), vnm, true), e0, true), e1, true);
                let lm1 = map_put(map_put(map_put(map_put(lane_m, hit0, vec![vnm, 0]), dnm, vec![vnm, 1]), e0, vec![vnm, 0]), e1, vec![vnm, 1]);
                let pm1 = map_put(map_put(pair_m, concat(hit0, concat("|", dnm)), vnm), concat(e0, concat("|", e1)), vnm);
                let fm1 = map_put(map_put(fwd_m, hit0, vec![sym("var"), e0]), dnm, vec![sym("var"), e1]);
                let sm1 = map_put(sub_m, dnm, vec![sym("var"), e1]);
                xa_air_r2v_blk_loop(insts, al_wrap((i + 1)), n, p0_m, p1_m, want_bin, vt, tk1, lm1, pm1, skip_b, map_del(bin_m, bkey1), None, fm1, sm1, cons(ex1, cons(ex0, cons(vins, nth(1, eb)))), true)
            } else if al_truthy(&(has_v0)) {
                let bkey0 = concat(op, concat(":", concat(head(k0a).to_string(), concat(":", concat(tail(k0a), concat("|", concat(head(k0b).to_string(), concat(":", tail(k0b)))))))));
                xa_air_r2v_blk_loop(insts, al_wrap((i + 1)), n, p0_m, p1_m, want_bin, vt, taken, lane_m, pair_m, skip_b, map_put(bin_m, bkey0, dnm), None, fwd_m, sub_m, cons(ins0, acc), chg)
            } else {
                xa_air_r2v_blk_loop(insts, al_wrap((i + 1)), n, p0_m, p1_m, want_bin, vt, taken, lane_m, pair_m, skip_b, bin_m, None, fwd_m, sub_m, cons(ins0, acc), chg)
            }
        } else {
            xa_air_r2v_blk_loop(insts, al_wrap((i + 1)), n, p0_m, p1_m, want_bin, vt, taken, lane_m, pair_m, skip_b, bin_m, None, fwd_m, sub_m, cons(ins0, acc), chg)
        }
    }
}

// local
fn xa_air_r2v_blks(blocks: Vec<Val>, b: i64, nb: i64, vt: Val, taken: Val, sub_m: Val, acc: Val, chg: Val) -> Val {
    if (b >= nb) {
        vec![xa_air_list_to_vec(reverse(acc)), sub_m, chg]
    } else {
        let blk = al_vec_ref(blocks, b);
        let iv = xa_air_blk_insts(blk);
        let ni = iv.len();
        let seeds = (if (ni >= 8) { xa_air_r2v_store_seeds(iv, 0, ni, None) } else { None });
        let dp = if seeds.is_none() {
            None
        } else {
            xa_air_r2v_def_pos(iv, 0, ni, HashMap::new(), HashMap::new())
        };
        let wr = if dp.is_none() {
            None
        } else {
            xa_air_r2v_want_walk(seeds, head(dp), tail(dp), HashMap::new(), HashMap::new(), HashMap::new(), 256)
        };
        let want_ld = (if wr.is_none() { None } else { head(wr) });
        let want_bin = (if wr.is_none() { None } else { tail(wr) });
        let ldms = if ((!want_ld.is_none()) && (want_ld.len() > 0)) {
            xa_air_r2v_build_ld_maps(
                map_keys(want_ld),
                want_ld,
                tail(dp),
                iv,
                vt,
                HashMap::new(),
                HashMap::new()
            )
        } else {
            None
        };
        let r = if ((!ldms.is_none()) && (head(ldms).len() > 0)) {
            xa_air_r2v_blk_loop(iv, 0, ni, head(ldms), tail(ldms), want_bin, vt, taken, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), None, HashMap::new(), HashMap::new(), None, None)
        } else {
            vec![iv, taken, HashMap::new(), None]
        };
        let nblk = if al_truthy(&(nth(3, r))) {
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
        let sm1 = if ((nth(2, r)).len() == 0) {
            sub_m
        } else {
            xa_air_r2m_merge_map(map_keys(nth(2, r)), nth(2, r), sub_m)
        };
        xa_air_r2v_blks(blocks, al_wrap((b + 1)), nb, vt, nth(1, r), sm1, cons(nblk, acc), (if al_truthy(&(chg)) { chg } else { nth(3, r) }))
    }
}

pub fn xa_air_opt_r2_slp2_fn(fn_: Val) -> Val {
    let as_ = xa_air_fn_attrs(fn_);
    if ((!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) ||
        al_truthy(&(xa_air_v_has_attr_p(as_, "opt-size"))) ||
        al_truthy(&(xa_air_v_has_attr_p(as_, "no-loop-vec")))) {
        fn_
    } else {
        let blocks = xa_air_fn_blocks(fn_);
        let nb = blocks.len();
        let r = xa_air_r2v_blks(blocks, 0, nb, xa_air_fn_valtbl(fn_), HashMap::new(), HashMap::new(), None, None);
        if (!(al_truthy(&(nth(2, r))))) {
            fn_
        } else {
            let blks1 = nth(0, r);
            let sm = nth(1, r);
            if ((sm.len() > 0) && (!(al_truthy(&(xa_air_r2u_facts_clean_p(fn_, blocks, sm)))))) {
                fn_
            } else {
                let blks2 = (if (sm.len() == 0) { blks1 } else { xa_air_opt_apply_subst_blks(blks1, 0, nb, sm, None) });
                xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn_, blks2))
            }
        }
    }
}

/// Record derived-bound (`ubv:`/`ub8v:`) and dominating `ult` (`ul:`/`um:`) facts along one branch edge in dom-prop `ptr-m`.
pub fn xa_air_opt_dp_rel_edge(cinfo: Val, pol: Val, ptr_m: Val, srng: Val) -> Val {
    if (!pairp(cinfo)) {
        ptr_m
    } else {
        let op0 = head(cinfo);
        let op = (if al_truthy(&(pol)) { op0 } else { xa_air_opt_l_dp_neg_cmp(op0) });
        let a = nth(1, cinfo);
        let b = nth(2, cinfo);
        if ((op == "l.ult") &&
            al_eq(xa_air_v_op_tag(a), sym("var")) &&
            al_eq(xa_air_v_op_tag(b), sym("var"))) {
            let ia = xa_air_v_op_arg1(a);
            let lb = xa_air_v_op_arg1(b);
            let p1 = map_put(ptr_m, concat("ul:", concat(ia, concat(":", lb))), true);
            let ak = ptr_m.get(concat("ak:", ia));
            let br = (if ak.is_none() { None } else { srng.get(head(ak)) });
            if ((!ak.is_none()) &&
                pairp(br) &&
                (!head(br).is_none()) &&
                (head(br) >= 0) &&
                (!tail(br).is_none()) &&
                (tail(br) <= 4611686018427387903)) {
                let mk = concat("um:", concat(head(ak), concat(":", lb)));
                let old = p1.get(mk);
                let p2 = map_put(p1, concat("ul:", concat(head(ak), concat(":", lb))), true);
                if (numberp(old) && (old >= tail(ak))) {
                    p2
                } else {
                    map_put(p2, mk, tail(ak))
                }
            } else {
                p1
            }
        } else if ((op == "l.le") || (op == "l.lt") || (op == "l.ge") || (op == "l.gt")) {
            let sw = ((op == "l.ge") || (op == "l.gt"));
            let lo_op = (if al_truthy(&(sw)) { b } else { a });
            let hi_op = (if al_truthy(&(sw)) { a } else { b });
            let st_p = ((op == "l.lt") || (op == "l.gt"));
            if (!(al_eq(xa_air_v_op_tag(lo_op), sym("var")) && al_eq(xa_air_v_op_tag(hi_op), sym("var")))) {
                ptr_m
            } else {
                let an = xa_air_v_op_arg1(lo_op);
                let bn = xa_air_v_op_arg1(hi_op);
                let ra = srng.get(an);
                if (!(pairp(ra) && (!head(ra).is_none()) && (head(ra) >= 0))) {
                    ptr_m
                } else {
                    let b8 = ptr_m.get(concat("lb8:", bn));
                    let bu = ptr_m.get(concat("lb:", bn));
                    if (pairp(b8) && (al_wrap((tail(b8) + (if al_truthy(&(st_p)) { 1 } else { 0 }))) >= 1)) {
                        map_put(ptr_m, concat("ub8v:", an), cons(head(b8), al_wrap((tail(b8) + (if al_truthy(&(st_p)) { 1 } else { 0 })))))
                    } else if (pairp(bu) && (al_wrap((tail(bu) + (if al_truthy(&(st_p)) { 1 } else { 0 }))) >= 1)) {
                        map_put(ptr_m, concat("ubv:", an), cons(head(bu), al_wrap((tail(bu) + (if al_truthy(&(st_p)) { 1 } else { 0 })))))
                    } else {
                        ptr_m
                    }
                }
            }
        } else {
            ptr_m
        }
    }
}

/// True when `iv[i..end-1]` consists exclusively of strictly pure, non-trapping scalar instructions.
// local
fn xa_air_r2tc_pure_prefix_p(iv: Vec<Val>, i: i64, end: i64) -> Val {
    if (i >= end) {
        true
    } else {
        let op = (xa_air_inst_op(al_vec_ref(iv, i))).to_string();
        if ((op == "l.val.bits") ||
            (op == "l.eq") ||
            (op == "l.ne") ||
            (op == "l.lt") ||
            (op == "l.le") ||
            (op == "l.gt") ||
            (op == "l.ge") ||
            (op == "l.add") ||
            (op == "l.sub") ||
            (op == "l.bitcast") ||
            (op == "h.const")) {
            xa_air_r2tc_pure_prefix_p(iv, al_wrap((i + 1)), end)
        } else {
            None
        }
    }
}

/// True when every operand in `ops` is an immediate or a direct `(var p)` belonging to entry parameter set `pset`.
// local
fn xa_air_r2tc_args_in_params_p(ops: Val, pset: Val) -> Val {
    if ops.is_none() {
        true
    } else {
        let tg = xa_air_v_op_tag(head(ops));
        if (al_eq(tg, sym("imm-i")) ||
            al_eq(tg, sym("imm-f")) ||
            al_eq(tg, sym("imm-nil")) ||
            al_eq(tg, sym("imm-t")) ||
            al_eq(tg, sym("imm-sym")) ||
            (al_eq(tg, sym("var")) && pset.contains_key(xa_air_v_op_arg1(head(ops))))) {
            xa_air_r2tc_args_in_params_p(tail(ops), pset)
        } else {
            None
        }
    }
}

/// Match a self-recursive function whose entry block has a strictly pure prefix ending in `br (l.eq (l.val.bits p_k) K) base rec`
/// where `base` is empty and ends in `tailcall`/`tailcall.u` using ONLY entry parameters or immediates.
// local
fn xa_air_r2tc_match(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    let bi = xa_air_fn_blkidx(fn_);
    if ((nb < 3) ||
        al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(fn_), "opt-size"))) ||
        al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(fn_), "wproof-body")))) {
        None
    } else {
        let b0 = blocks[0];
        let iv0 = xa_air_blk_insts(b0);
        let n0 = iv0.len();
        let tm0 = xa_air_blk_term(b0);
        if (tm0.is_none() ||
            (!(xa_air_term_op(tm0).to_string() == "br")) ||
            (!xa_air_term_attrs(tm0).is_none()) ||
            (n0 < 2) ||
            (n0 > 4) ||
            (!(al_truthy(&(xa_air_r2tc_pure_prefix_p(iv0, 0, al_wrap((n0 - 1)))))))) {
            None
        } else {
            let ci = al_vec_ref(iv0, al_wrap((n0 - 1)));
            let cop = xa_air_inst_op(ci).to_string();
            let cas = xa_air_inst_args(ci);
            let tas = xa_air_term_args(tm0);
            let ok = if (cop == "l.eq") {
                if (xa_list_len(cas) == 2) {
                    if al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var")) {
                        if al_eq(xa_air_v_op_tag(nth(1, cas)), sym("imm-i")) {
                            if al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, cas))))) {
                                (
                                    (xa_list_len(tas) >= 3) &&
                                    (
                                        al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) &&
                                        (
                                            (xa_air_v_op_arg1(nth(0, tas)) == xa_air_v_dst_name(head(xa_air_inst_dsts(ci)))) &&
                                            (al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) && (nth(2, nth(1, tas))).is_none())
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
            };
            let bid = (if al_truthy(&(ok)) { bi.get((xa_air_v_op_arg1(nth(1, tas))).to_string()) } else { None });
            let bb = (if bid.is_none() { None } else { al_vec_ref(blocks, bid) });
            let tmb = (if bb.is_none() { None } else { xa_air_blk_term(bb) });
            let tcop = (if tmb.is_none() { "" } else { xa_air_term_op(tmb).to_string() });
            let pset = xa_air_opt_loop_dset(xa_air_blk_params(b0), HashMap::new());
            let tc_ok = if (!bb.is_none()) {
                if (xa_air_blk_insts(bb).len() == 0) {
                    if (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(bb), "handler"))))) {
                        if (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(bb), "loop-header"))))) {
                            if ((tcop == "tailcall") || (tcop == "tailcall.u")) {
                                if pairp(xa_air_term_args(tmb)) {
                                    if al_eq(xa_air_v_op_tag(head(xa_air_term_args(tmb))), sym("imm-sym")) {
                                        if (!(xa_air_v_op_arg1(head(xa_air_term_args(tmb))).to_string() == xa_air_fn_name(fn_).to_string())) {
                                            xa_air_r2tc_args_in_params_p(tail(xa_air_term_args(tmb)), pset)
                                        } else {
                                            None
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
            let pidx = if al_truthy(&(tc_ok)) {
                xa_air_r2rl_param_of(xa_air_v_op_arg1(nth(0, cas)), xa_air_blk_params(b0), iv0, iv0, 0)
            } else {
                -1
            };
            if (pidx < 0) {
                None
            } else {
                vec![
                    pidx,
                    xa_air_v_op_arg1(nth(1, cas)),
                    xa_air_term_args(tmb),
                    xa_air_term_attrs(tmb),
                    bid,
                    (if (tcop == "tailcall.u") { "call.u" } else { "call" })
                ]
            }
        }
    }
}

// local
fn xa_air_r2tc_find_call(blocks: Vec<Val>, b: i64, nb: i64, fname: Val, np: i64, nret: i64, skip_b: i64, inst_tgts: Val) -> Val {
    if (b >= nb) {
        None
    } else {
        let blk = al_vec_ref(blocks, b);
        if ((b == skip_b) ||
            al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))) ||
            inst_tgts.contains_key(xa_air_blk_name(blk).to_string()) ||
            (!(al_truthy(&(xa_air_r2rl_no_reg_p(xa_air_blk_insts(blk), 0, xa_air_blk_insts(blk).len())))))) {
            xa_air_r2tc_find_call(blocks, al_wrap((b + 1)), nb, fname, np, nret, skip_b, inst_tgts)
        } else {
            let iv = xa_air_blk_insts(blk);
            let hit = xa_air_r2tc_find_inst(iv, 0, iv.len(), fname, np, nret);
            if hit.is_none() {
                xa_air_r2tc_find_call(blocks, al_wrap((b + 1)), nb, fname, np, nret, skip_b, inst_tgts)
            } else {
                cons(b, hit)
            }
        }
    }
}

// local
fn xa_air_r2tc_find_inst(insts: Vec<Val>, i: i64, n: i64, fname: Val, np: i64, nret: i64) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let ds = xa_air_inst_dsts(ins);
        let as_ = xa_air_inst_args(ins);
        if (((op == "call") || (op == "call.u")) &&
            (xa_list_len(ds) == nret) &&
            xa_air_inst_facts(ins).is_none() &&
            pairp(as_) &&
            al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) &&
            (xa_air_v_op_arg1(head(as_)).to_string() == fname) &&
            (xa_list_len(tail(as_)) == np)) {
            vec![i, ins]
        } else {
            xa_air_r2tc_find_inst(insts, al_wrap((i + 1)), n, fname, np, nret)
        }
    }
}

// local
fn xa_air_r2tc_fresh_dsts(ds: Val, pfx: Val, k: i64, vt: Val, taken: Val, dacc: Val, vacc: Val) -> Val {
    if ds.is_none() {
        vec![reverse(dacc), reverse(vacc), taken]
    } else {
        let d = head(ds);
        let nm = xa_air_opt_loop_fresh_blk(pfx, "", k, vt, taken);
        xa_air_r2tc_fresh_dsts(tail(ds), pfx, al_wrap((k + 1)), vt, map_put(taken, nm, true), cons(vec![nm, xa_air_v_dst_type(d)], dacc), cons(vec![sym("var"), nm], vacc))
    }
}

pub fn xa_air_opt_r2_rec_tc_peel_fn(fn_: Val) -> Val {
    let sp = xa_air_r2tc_match(fn_);
    if sp.is_none() {
        fn_
    } else {
        let blocks = xa_air_fn_blocks(fn_);
        let nb = blocks.len();
        let vt = xa_air_fn_valtbl(fn_);
        let bi = xa_air_fn_blkidx(fn_);
        let inst_tgts = xa_air_dbp_inst_tgts_blks(blocks, 0, nb, HashMap::new());
        let site = xa_air_r2tc_find_call(blocks, 1, nb, xa_air_fn_name(fn_).to_string(), xa_list_len(xa_air_fn_params(fn_)), xa_list_len(xa_air_fn_rets(fn_)), nth(4, sp), inst_tgts);
        if (site.is_none() ||
            inst_tgts.contains_key((xa_air_blk_name(al_vec_ref(blocks, nth(4, sp)))).to_string())) {
            fn_
        } else {
            let pidx = nth(0, sp);
            let kval = nth(1, sp);
            let tc_args = nth(2, sp);
            let tc_attrs = nth(3, sp);
            let bid = nth(0, site);
            let idx = nth(1, site);
            let cins = nth(2, site);
            let cds = xa_air_inst_dsts(cins);
            let cargs = tail(xa_air_inst_args(cins));
            let blk = al_vec_ref(blocks, bid);
            let iv = xa_air_blk_insts(blk);
            let ni = iv.len();
            let ps0 = xa_air_blk_params(blocks[0]);
            let pmap = xa_air_r2j_bind_params(ps0, cargs, HashMap::new());
            if (!(al_truthy(&(xa_air_r2u_facts_clean_p(fn_, blocks, pmap))))) {
                fn_
            } else {
                let argk = nth(pidx, cargs);
                let is_val = ((xa_air_v_param_type(nth(pidx, ps0))).to_string() == "val");
                let vb = xa_air_opt_loop_fresh_blk("_tcb_", "", 0, vt, HashMap::new());
                let cm = xa_air_opt_loop_fresh_blk("_tcc_", "", 0, vt, map_put(HashMap::new(), vb, true));
                let tk0 = map_put(map_put(HashMap::new(), vb, true), cm, true);
                let df = xa_air_r2tc_fresh_dsts(cds, "_tcf_", 0, vt, tk0, None, None);
                let ds = xa_air_r2tc_fresh_dsts(cds, "_tcs_", 0, vt, nth(2, df), None, None);
                let fnm = xa_air_opt_loop_fresh_blk("tc_fast_", "", 0, bi, HashMap::new());
                let snm = xa_air_opt_loop_fresh_blk("tc_slow_", "", 0, bi, map_put(HashMap::new(), fnm, true));
                let cnm = xa_air_opt_loop_fresh_blk(
                    "tc_cont_",
                    "",
                    0,
                    bi,
                    map_put(map_put(HashMap::new(), fnm, true), snm, true)
                );
                let pre_is = reverse(xa_air_opt_gvn_prefix(iv, 0, idx, None));
                let chk_is = if al_truthy(&(is_val)) {
                    vec![
                        xa_air_mk_inst(vec![vec![vb, "i64"]], "l.val.bits", vec![argk], None, None, None),
                        xa_air_mk_inst(
                            vec![vec![cm, "b1"]],
                            "l.eq",
                            vec![vec![sym("var"), vb], vec![sym("imm-i"), kval]],
                            None,
                            None,
                            None
                        )
                    ]
                } else {
                    vec![xa_air_mk_inst(vec![vec![cm, "b1"]], "l.eq", vec![argk, vec![sym("imm-i"), kval]], None, None, None)]
                };
                let nb_hd = xa_air_mk_blk(
                    bid,
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    xa_air_list_to_vec(xa_append_fast(pre_is, chk_is)),
                    xa_air_mk_term(
                        "br",
                        vec![vec![sym("var"), cm], vec![sym("blk-ref"), fnm, None], vec![sym("blk-ref"), snm, None]],
                        None,
                        None
                    ),
                    xa_air_blk_attrs(blk)
                );
                let f_args = cons(head(tc_args), xa_air_opt_subst_ops(tail(tc_args), pmap, None));
                let f_attrs = {
                    let mva = xa_air_v_get_attr(xa_air_inst_attrs(cins), "mv-exact");
                    if (mva.is_none() || (!((xa_air_v_get_attr(tc_attrs, "mv-exact")).is_none()))) {
                        tc_attrs
                    } else {
                        cons(vec!["mv-exact", mva], tc_attrs)
                    }
                };
                let nb_f = xa_air_mk_blk(
                    -1,
                    fnm,
                    None,
                    xa_air_list_to_vec(vec![xa_air_mk_inst(nth(0, df), nth(5, sp), f_args, None, xa_air_inst_src(cins), f_attrs)]),
                    xa_air_mk_term("jump", vec![vec![sym("blk-ref"), cnm, nth(1, df)]], None, None),
                    None
                );
                let nb_s = xa_air_mk_blk(
                    -1,
                    snm,
                    None,
                    xa_air_list_to_vec(
                        vec![
                            xa_air_mk_inst(
                                nth(0, ds),
                                xa_air_inst_op(cins),
                                xa_air_inst_args(cins),
                                xa_air_inst_facts(cins),
                                xa_air_inst_src(cins),
                                xa_air_inst_attrs(cins)
                            )
                        ]
                    ),
                    xa_air_mk_term("jump", vec![vec![sym("blk-ref"), cnm, nth(1, ds)]], None, None),
                    None
                );
                let nb_c = xa_air_mk_blk(
                    -1,
                    cnm,
                    cds,
                    xa_air_r1_vec_slice(iv, al_wrap((idx + 1)), ni, None),
                    xa_air_blk_term(blk),
                    xa_air_r2u_strip_lh(xa_air_blk_attrs(blk), None)
                );
                let blks1 = xa_air_r2_apply_edits(blocks, 0, nb, map_put(HashMap::new(), bid, nb_hd), None);
                xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn_, xa_air_opt_l_append_blks(blks1, 0, nb, vec![nb_f, nb_s, nb_c], None)))
            }
        }
    }
}

pub fn xa_air_r2u_ren_he_insts(iv: Vec<Val>, i: i64, n: i64, vren: Val, acc: Val) -> Val {
    if (i >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let ins = al_vec_ref(iv, i);
        xa_air_r2u_ren_he_insts(iv, al_wrap((i + 1)), n, vren, cons(
            xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                xa_air_inst_op(ins),
                xa_air_r2u_ren_ops(xa_air_inst_args(ins), vren, HashMap::new(), "", "", "", None),
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            ),
            acc
        ))
    }
}

/// True when any target in `he-blk`'s terminator jumps back into `lset` (must reject in-place `he-clone-p`).
// local
fn xa_air_r2u_he_reenters_ops(ops: Val, lset: Val, bi: Val) -> Val {
    if ops.is_none() {
        None
    } else if al_eq(xa_air_v_op_tag(head(ops)), sym("blk-ref")) {
        let bid = bi.get(xa_air_v_op_arg1(head(ops)).to_string());
        if ((!bid.is_none()) && lset.contains_key(bid)) {
            true
        } else {
            xa_air_r2u_he_reenters_ops(tail(ops), lset, bi)
        }
    } else if al_eq(xa_air_v_op_tag(head(ops)), sym("sw-arm")) {
        xa_air_r2u_he_reenters_ops(cons(nth(2, head(ops)), tail(ops)), lset, bi)
    } else {
        xa_air_r2u_he_reenters_ops(tail(ops), lset, bi)
    }
}

pub fn xa_air_r2u_he_reenters_p(he_blk: Val, lset: Val, bi: Val) -> Val {
    let tm = xa_air_blk_term(he_blk);
    if tm.is_none() {
        None
    } else {
        xa_air_r2u_he_reenters_ops(xa_air_term_args(tm), lset, bi)
    }
}

/// True when SSA name is a hoisted or CSE'd 64-bit constant (`_lhk_*` or `_c64_*`) that must never be folded back inline.
pub fn xa_air_opt_r2_hoisted_var_p(name: Val) -> Val {
    if stringp(name) {
        if (name.len() >= 5) {
            al_or(string_eq_at(name, 0, "_lhk_"), || string_eq_at(name, 0, "_c64_"))
        } else {
            None
        }
    } else {
        None
    }
}

/// True when AIR operand references a hoisted 64-bit constant variable (`_lhk_*` or `_c64_*`).
pub fn xa_air_opt_r2_hoisted_op_p(opnd: Val) -> Val {
    if al_eq(xa_air_v_op_tag(opnd), sym("var")) {
        xa_air_opt_r2_hoisted_var_p(xa_air_v_op_arg1(opnd))
    } else {
        None
    }
}

/// Base-2 exponent in 1..63 for exact wrapping 64-bit powers of two (including -2^63 === 2^63 mod 2^64), else -1.
pub fn xa_air_opt_r2_pow2_exp64(n: Val) -> i64 {
    if ((!numberp(n)) || f64p(n)) {
        -1
    } else if (n == -9223372036854775808) {
        63
    } else if (n < 2) {
        -1
    } else {
        xa_air_opt_u64_pow2_exp(n)
    }
}

/// Wrapping signed 64-bit constant evaluation for l.add, l.sub, and l.mul using exact arbitrary-precision arithmetic.
pub fn xa_air_opt_r2_eval_bin64_arith(opstr: Val, a: Val, b: Val) -> Val {
    if (!(al_truthy(&(xa_air_opt_kb_word_p(a))) && al_truthy(&(xa_air_opt_kb_word_p(b))))) {
        None
    } else if (opstr == "l.mul") {
        cons(true, xa_air_opt_kb_wrap((a * b)))
    } else if (opstr == "l.add") {
        cons(true, xa_air_opt_kb_wrap((a + b)))
    } else if (opstr == "l.sub") {
        cons(true, xa_air_opt_kb_wrap((a - b)))
    } else {
        None
    }
}

/// Records non-hoisted wrapping `l.mul x C` shapes into `def-m` for downstream constant-multiply reassociation.
pub fn xa_air_opt_r2_rec_mul_def(def_m: Val, d0: Val, opstr: Val, a0: Val, a1: Val, ca: Val, cb: Val, valtbl: Val) -> Val {
    if (!(opstr == "l.mul")) {
        def_m
    } else if (al_eq(xa_air_v_op_tag(a0), sym("var")) &&
        (!cb.is_none()) &&
        al_truthy(&(xa_air_opt_kb_word_p(tail(cb)))) &&
        (!al_truthy(&(xa_air_opt_r2_hoisted_op_p(a1)))) &&
        ((xa_air_v_op_type(a0, valtbl)).to_string() == "i64")) {
        map_put(def_m, d0, vec![sym("mul-imm"), a0, tail(cb)])
    } else if (al_eq(xa_air_v_op_tag(a1), sym("var")) &&
        (!ca.is_none()) &&
        al_truthy(&(xa_air_opt_kb_word_p(tail(ca)))) &&
        (!al_truthy(&(xa_air_opt_r2_hoisted_op_p(a0)))) &&
        ((xa_air_v_op_type(a1, valtbl)).to_string() == "i64")) {
        map_put(def_m, d0, vec![sym("mul-imm"), a1, tail(ca)])
    } else {
        def_m
    }
}

/// Classifies combined wrapping 64-bit multiplier `c` on `x-op` into `'const`, `'copy`, `'neg`, `'shl`, or `'mul`.
// local
fn xa_air_opt_r2_mul_combine(x_op: Val, c: Val) -> Val {
    if (c == 0) {
        vec![sym("const"), None, 0]
    } else if (c == 1) {
        vec![sym("copy"), x_op, 0]
    } else if (c == -1) {
        vec![sym("neg"), x_op, 0]
    } else {
        let k = xa_air_opt_r2_pow2_exp64(c);
        if (k >= 1) {
            vec![sym("shl"), x_op, k]
        } else {
            vec![sym("mul"), x_op, c]
        }
    }
}

/// Matches wrapping 64-bit `(l.mul (l.mul x C1) C2)`, `(l.mul (l.shl x k) C2)`, and `(l.mul x -1)`.
/// Never touches hoisted `_lhk_*`/`_c64_*` constants or attributed instructions.
pub fn xa_air_opt_r2_match_mul_reassoc(opstr: Val, a0: Val, a1: Val, ca: Val, cb: Val, def_m: Val, attrs: Val) -> Val {
    if ((!(opstr == "l.mul")) ||
        (!attrs.is_none()) ||
        al_truthy(&(xa_air_opt_r2_hoisted_op_p(a0))) ||
        al_truthy(&(xa_air_opt_r2_hoisted_op_p(a1)))) {
        None
    } else {
        let vf = if al_eq(xa_air_v_op_tag(a0), sym("var")) {
            (if (!cb.is_none()) { xa_air_opt_kb_word_p(tail(cb)) } else { None })
        } else {
            None
        };
        let vs = if (!al_truthy(&(vf))) {
            if al_eq(xa_air_v_op_tag(a1), sym("var")) {
                (if (!ca.is_none()) { xa_air_opt_kb_word_p(tail(ca)) } else { None })
            } else {
                None
            }
        } else {
            None
        };
        let vop = (if al_truthy(&(vf)) { a0 } else { (if al_truthy(&(vs)) { a1 } else { None }) });
        let k2 = (if al_truthy(&(vf)) { tail(cb) } else { (if al_truthy(&(vs)) { tail(ca) } else { None }) });
        let dv = (if vop.is_none() { None } else { def_m.get(xa_air_v_op_arg1(vop)) });
        if vop.is_none() {
            None
        } else if (pairp(dv) && al_eq(head(dv), sym("mul-imm"))) {
            xa_air_opt_r2_mul_combine(nth(1, dv), xa_air_opt_kb_wrap((nth(2, dv) * k2)))
        } else if (pairp(dv) && al_eq(head(dv), sym("shl")) && (nth(2, dv) >= 1) && (nth(2, dv) <= 63)) {
            let c = xa_air_opt_kb_wrap((xa_air_opt_kb_pow2(nth(2, dv)) * k2));
            let pk = xa_air_opt_r2_pow2_exp64(c);
            if (c == 0) {
                vec![sym("const"), None, 0]
            } else if (pk >= 1) {
                vec![sym("shl"), nth(1, dv), pk]
            } else if ((nth(2, dv) < 3) && al_truthy(&(xa_air_opt_kb_imm32_p(c)))) {
                vec![sym("mul"), nth(1, dv), c]
            } else {
                None
            }
        } else if (k2 == -1) {
            vec![sym("neg"), vop, 0]
        } else {
            None
        }
    }
}

/// Emits a matched wrapping constant-mul rewrite (`const`/`copy`/`neg`/`shl`/`mul`) and resumes `xa-air-opt-l-sr-insts`.
pub fn xa_air_opt_r2_emit_mul_reassoc(insts: Vec<Val>, i: i64, n: i64, valtbl: Val, blocks: Val, tag0_m: Val, ci64_m: Val, cb1_m: Val, not_b1_m: Val, def_m: Val, subst: Val, ext1: Val, tmp_id: Val, acc: Val, chg: Val, d0: Val, dsts: Val, facts: Val, isrc: Val, attrs: Val, ins: Val, fit61_m: Val, alloc_m: Val, fstore1: Val, mr: Val) -> Val {
    let mk = head(mr);
    let mx = nth(1, mr);
    let mv = nth(2, mr);
    if al_eq(mk, sym("const")) {
        let nins = xa_air_mk_inst(
            dsts,
            "l.add",
            vec![vec![sym("imm-i"), mv], vec![sym("imm-i"), 0]],
            facts,
            isrc,
            attrs
        );
        xa_air_opt_l_sr_insts(
            insts,
            al_wrap((i + 1)),
            n,
            valtbl,
            blocks,
            (if (al_mod(mv, 8) == 0) { map_put(tag0_m, d0, true) } else { tag0_m }),
            map_put(ci64_m, d0, mv),
            cb1_m,
            not_b1_m,
            def_m,
            map_put(subst, d0, vec![sym("imm-i"), mv]),
            vec![
                (if al_truthy(&(xa_air_l_fixnum_fits(mv))) { map_put(fit61_m, d0, true) } else { fit61_m }),
                alloc_m,
                fstore1
            ],
            tmp_id,
            xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, true),
            true
        )
    } else if al_eq(mk, sym("copy")) {
        let cr = xa_air_opt_l_copy_to_op(d0, mx, "i64", valtbl, tag0_m, ci64_m, def_m, fit61_m, subst);
        xa_air_opt_l_sr_insts(
            insts,
            al_wrap((i + 1)),
            n,
            valtbl,
            blocks,
            nth(1, cr),
            nth(2, cr),
            cb1_m,
            not_b1_m,
            nth(3, cr),
            nth(0, cr),
            vec![nth(4, cr), alloc_m, fstore1],
            tmp_id,
            xa_air_opt_l_sr_acc(insts, i, ins, acc, chg, true),
            true
        )
    } else if al_eq(mk, sym("neg")) {
        let nins = xa_air_mk_inst(dsts, "l.sub", vec![vec![sym("imm-i"), 0], mx], facts, isrc, attrs);
        let ndef = if (al_eq(xa_air_v_op_tag(mx), sym("var")) &&
                ((xa_air_v_op_type(mx, valtbl)).to_string() == "i64")) {
            map_put(def_m, d0, vec![sym("mul-imm"), mx, -1])
        } else {
            def_m
        };
        xa_air_opt_l_sr_insts(
            insts,
            al_wrap((i + 1)),
            n,
            valtbl,
            blocks,
            tag0_m,
            ci64_m,
            cb1_m,
            not_b1_m,
            ndef,
            subst,
            ext1,
            tmp_id,
            xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, true),
            true
        )
    } else if al_eq(mk, sym("shl")) {
        let nins = xa_air_mk_inst(dsts, "l.shl", vec![mx, vec![sym("imm-i"), mv]], facts, isrc, attrs);
        let nt0 = if ((mv >= 3) || al_truthy(&(xa_air_opt_l_op_tag0_p(mx, tag0_m)))) {
            map_put(tag0_m, d0, true)
        } else {
            tag0_m
        };
        let d1 = map_put(def_m, d0, vec![sym("shl"), mx, mv]);
        let ndef = (if (mv == 3) { map_put(d1, "!s3!", true) } else { d1 });
        xa_air_opt_l_sr_insts(
            insts,
            al_wrap((i + 1)),
            n,
            valtbl,
            blocks,
            nt0,
            ci64_m,
            cb1_m,
            not_b1_m,
            ndef,
            subst,
            ext1,
            tmp_id,
            xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, true),
            true
        )
    } else {
        let nins = xa_air_mk_inst(dsts, "l.mul", vec![mx, vec![sym("imm-i"), mv]], facts, isrc, attrs);
        let nt0 = if ((al_mod(mv, 8) == 0) || al_truthy(&(xa_air_opt_l_op_tag0_p(mx, tag0_m)))) {
            map_put(tag0_m, d0, true)
        } else {
            tag0_m
        };
        let ndef = map_put(def_m, d0, vec![sym("mul-imm"), mx, mv]);
        xa_air_opt_l_sr_insts(
            insts,
            al_wrap((i + 1)),
            n,
            valtbl,
            blocks,
            nt0,
            ci64_m,
            cb1_m,
            not_b1_m,
            ndef,
            subst,
            ext1,
            tmp_id,
            xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, true),
            true
        )
    }
}

/// True when operand `op` has a cheap local witness of trailing zero bits for triggering KB analysis on `l.mul`.
// local
fn xa_air_opt_r2_kb_tz_arg_p(op: Val, valtbl: Val, blocks: Val) -> Val {
    let tg = xa_air_v_op_tag(op);
    if al_eq(tg, sym("imm-i")) {
        let k = xa_air_v_op_arg1(op);
        (numberp(k) && ((!f64p(k)) && (al_mod(k, 2) == 0)))
    } else if al_eq(tg, sym("var")) {
        let vn = xa_air_v_op_arg1(op);
        if al_truthy(&(xa_air_opt_r2_hoisted_var_p(vn))) {
            None
        } else {
            let d = xa_air_opt_kb_def_of(op, valtbl, blocks);
            if pairp(d) {
                {
                    let dop = head(d);
                    ((dop == "l.shl") || ((dop == "l.mul") || ((dop == "l.and") || (dop == "l.val.bits"))))
                }
            } else {
                None
            }
        }
    } else {
        None
    }
}

/// Cheap KB scan trigger: returns t when `l.mul` has BOTH operands with trailing zeros so KB can fold `tz(a)+tz(b) >= 64` to 0.
pub fn xa_air_opt_r2_kb_mul_trig_p(opstr: Val, c2: i64, ins: Val, valtbl: Val, blocks: Val) -> Val {
    if (!((c2 == 109) && (opstr == "l.mul"))) {
        None
    } else {
        let args = xa_air_inst_args(ins);
        if pairp(args) {
            if pairp(tail(args)) {
                if al_truthy(&(xa_air_opt_r2_kb_tz_arg_p(head(args), valtbl, blocks))) {
                    xa_air_opt_r2_kb_tz_arg_p(nth(1, args), valtbl, blocks)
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

/// Lexicographic `a < b` comparison on strings in pure Stage-0 Lisp for deterministic commutative operand ordering.
// local
fn xa_air_r2g_str_lt(a: String, b: String, i: i64, na: i64, nb: i64) -> bool {
    if (i >= na) {
        (na < nb)
    } else if (i >= nb) {
        None
    } else {
        let ca = al_at(a, i);
        let cb = al_at(b, i);
        if (ca < cb) {
            true
        } else if (ca > cb) {
            None
        } else {
            xa_air_r2g_str_lt(a, b, al_wrap((i + 1)), na, nb)
        }
    }
}

/// Self-delimiting key fragment for one scalar AIR-L operand (`var` or `imm-i`), else nil.
// local
fn xa_air_r2g_opnd_key(o: Val) -> Val {
    let tg = xa_air_v_op_tag(o);
    if al_eq(tg, sym("var")) {
        let vn = xa_air_v_op_arg1(o);
        if stringp(vn) {
            concat("v", vn.len().to_string(), ":", vn)
        } else {
            None
        }
    } else if al_eq(tg, sym("imm-i")) {
        let v = xa_air_v_op_arg1(o);
        if (numberp(v) && (!f64p(v))) {
            concat("i", v.to_string(), ";")
        } else {
            None
        }
    } else {
        None
    }
}

/// True when binary scalar op is commutative (`l.mul`, `l.xor`, `l.or`, `l.and`, `l.add`, `l.eq`, `l.ne`).
// local
fn xa_air_r2g_comm_p(op: Val) -> Val {
    (
        (op == "l.mul") ||
        (
            (op == "l.xor") ||
            ((op == "l.or") || ((op == "l.and") || ((op == "l.add") || ((op == "l.eq") || (op == "l.ne")))))
        )
    )
}

/// Canonical GVN key for same-block `b1` comparisons (`l.eq`/`l.ne`/`l.lt`..`l.uge`) feeding `l.select` CSE.
// local
fn xa_air_r2g_cmp_key(op: Val, args: Val) -> Val {
    if (!((xa_list_len(args) == 2) &&
        ((op == "l.eq") ||
            (op == "l.ne") ||
            (op == "l.lt") ||
            (op == "l.le") ||
            (op == "l.gt") ||
            (op == "l.ge") ||
            (op == "l.ult") ||
            (op == "l.ule") ||
            (op == "l.ugt") ||
            (op == "l.uge")))) {
        None
    } else {
        let k0 = xa_air_r2g_opnd_key(nth(0, args));
        let k1 = xa_air_r2g_opnd_key(nth(1, args));
        if (k0.is_none() || k1.is_none()) {
            None
        } else if (al_truthy(&(xa_air_r2g_comm_p(op))) &&
            al_truthy(&(xa_air_r2g_str_lt(k1, k0, 0, k1.len(), k0.len())))) {
            concat("#cmp|", op, "|", k1, "|", k0)
        } else {
            concat("#cmp|", op, "|", k0, "|", k1)
        }
    }
}

/// Canonical GVN key for `l.mul`, `l.xor`, `l.or`, `l.and`, `l.shl`, `l.shr`, `l.sar`, `l.add`, `l.sub`, or `l.select`.
pub fn xa_air_r2g_expr_key(op: Val, args: Val, allow_add_sel: Val) -> Val {
    if (al_truthy(&(allow_add_sel)) && (op == "l.select") && (xa_list_len(args) == 3)) {
        let k0 = xa_air_r2g_opnd_key(nth(0, args));
        let k1 = xa_air_r2g_opnd_key(nth(1, args));
        let k2 = xa_air_r2g_opnd_key(nth(2, args));
        if (k0.is_none() || k1.is_none() || k2.is_none()) {
            None
        } else {
            concat("#sel|", k0, "|", k1, "|", k2)
        }
    } else if (!(xa_list_len(args) == 2)) {
        None
    } else if (!((op == "l.mul") ||
        (op == "l.xor") ||
        (op == "l.or") ||
        (op == "l.and") ||
        (op == "l.shl") ||
        (op == "l.shr") ||
        (op == "l.sar") ||
        (al_truthy(&(allow_add_sel)) && ((op == "l.add") || (op == "l.sub"))))) {
        None
    } else if ((op == "l.add") &&
        al_eq(xa_air_v_op_tag(nth(0, args)), sym("imm-i")) &&
        (nth(1, args) == vec![sym("imm-i"), 0])) {
        None
    } else {
        let k0 = xa_air_r2g_opnd_key(nth(0, args));
        let k1 = xa_air_r2g_opnd_key(nth(1, args));
        if (k0.is_none() || k1.is_none()) {
            None
        } else if (al_truthy(&(xa_air_r2g_comm_p(op))) &&
            al_truthy(&(xa_air_r2g_str_lt(k1, k0, 0, k1.len(), k0.len())))) {
            concat("#bw|", op, "|", k1, "|", k0)
        } else {
            concat("#bw|", op, "|", k0, "|", k1)
        }
    }
}

/// Dom-prop fast-sub hook extending AIR-L GVN to `l.mul`, `l.xor`, `l.or`, `l.shr` (commutative canonicalized).
/// Leaves `l.shl`/`l.sar`/`l.and` intact for pre-R2 `uiv2`/`r1-bce-win`/`r2-post-dom` pattern matchers; all 7 ops
/// (`l.mul`, `l.xor`, `l.shr`, `l.shl`, `l.or`, `l.and`, `l.sar`) are GVN'd post-`uiv2` by `xa-air-opt-r2-gvn-fn`.
pub fn xa_air_opt_r2_dp_bw_mul_sub(op: Val, args: Val, valtbl: Val, add_m0: Val) -> Val {
    if (!((op == "l.mul") || (op == "l.xor") || (op == "l.or") || (op == "l.shr"))) {
        None
    } else {
        let k = xa_air_r2g_expr_key(op, args, None);
        if k.is_none() {
            None
        } else {
            let hit = add_m0.get(k);
            if hit.is_none() {
                cons(sym("rec"), k)
            } else {
                cons(sym("hit"), hit)
            }
        }
    }
}

/// Intersects two availability maps, retaining `k -> v` only when both maps bind `k` to the exact same SSA name `v`.
// local
fn xa_air_r2g_inter_ks(ks: Val, m1: Val, m2: Val, out: Val) -> Val {
    if ks.is_none() {
        out
    } else {
        let k = head(ks);
        let v1 = m1.get(k);
        let v2 = m2.get(k);
        xa_air_r2g_inter_ks(tail(ks), m1, m2, (if ((!v2.is_none()) && (v1 == v2)) { map_put(out, k, v1) } else { out }))
    }
}

/// Joins predecessor exit availability maps for a non-loop-header block; returns `(map)` if any predecessor is unvisited.
// local
fn xa_air_r2g_join_preds(ps: Val, exit_m: Val, acc: Val) -> Val {
    if ps.is_none() {
        if acc.is_none() {
            HashMap::new()
        } else {
            acc
        }
    } else {
        let em = exit_m.get(head(ps));
        if (em.is_none() || (em.len() == 0)) {
            HashMap::new()
        } else if acc.is_none() {
            xa_air_r2g_join_preds(tail(ps), exit_m, em)
        } else {
            let n1 = acc.len();
            let n2 = em.len();
            let nx = if (n1 <= n2) {
                xa_air_r2g_inter_ks(map_keys(acc), acc, em, HashMap::new())
            } else {
                xa_air_r2g_inter_ks(map_keys(em), em, acc, HashMap::new())
            };
            if (nx.len() == 0) {
                HashMap::new()
            } else {
                xa_air_r2g_join_preds(tail(ps), exit_m, nx)
            }
        }
    }
}

/// Scans one block for GC-call-free commutative bitwise/mul/shift/select GVN; wipes `av` and `b1-av` at every call/alloc/safepoint.
// local
fn xa_air_r2g_insts(insts: Vec<Val>, i: i64, n: i64, av: Val, b1_av: Val, subst: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        vec![(if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { insts }), av, subst, chg]
    } else {
        let ins0 = al_vec_ref(insts, i);
        let ins = (if (subst.len() == 0) { ins0 } else { xa_air_opt_subst_inst(ins0, subst) });
        let sub_chg = (!(al_eq(ins, ins0)));
        let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
        let attrs = xa_air_inst_attrs(ins);
        let facts = xa_air_inst_facts(ins);
        let dsts = xa_air_inst_dsts(ins);
        let one = (pairp(dsts) && tail(dsts).is_none());
        let d0 = (if al_truthy(&(one)) { xa_air_v_dst_name(head(dsts)) } else { None });
        let dty = (if al_truthy(&(one)) { xa_air_v_dst_type(head(dsts)).to_string() } else { "" });
        let keep_acc = (if al_truthy(&(chg)) { cons(ins, acc) } else { (if al_truthy(&(sub_chg)) { cons(ins, xa_air_opt_gvn_prefix(insts, 0, i, None)) } else { None }) });
        if (!(al_truthy(&(xa_air_opt_l_dp_noncall_nogc_p(op, attrs))))) {
            xa_air_r2g_insts(insts, al_wrap((i + 1)), n, HashMap::new(), HashMap::new(), subst, keep_acc, (if al_truthy(&(chg)) { chg } else { sub_chg }))
        } else if (al_truthy(&(one)) &&
            (dty == "i64") &&
            facts.is_none() &&
            attrs.is_none() &&
            (!al_truthy(&(xa_air_opt_r2_hoisted_var_p(d0))))) {
            let k = xa_air_r2g_expr_key(op, xa_air_inst_args(ins), true);
            let hit = (if k.is_none() { None } else { av.get(k) });
            if (!hit.is_none()) {
                xa_air_r2g_insts(insts, al_wrap((i + 1)), n, av, b1_av, map_put(subst, d0, vec![sym("var"), hit]), (if al_truthy(&(chg)) { acc } else { xa_air_opt_gvn_prefix(insts, 0, i, None) }), true)
            } else if (!k.is_none()) {
                xa_air_r2g_insts(insts, al_wrap((i + 1)), n, map_put(av, k, d0), b1_av, subst, keep_acc, (if al_truthy(&(chg)) { chg } else { sub_chg }))
            } else {
                xa_air_r2g_insts(insts, al_wrap((i + 1)), n, av, b1_av, subst, keep_acc, (if al_truthy(&(chg)) { chg } else { sub_chg }))
            }
        } else if (al_truthy(&(one)) && (dty == "b1") && facts.is_none() && attrs.is_none()) {
            let k = xa_air_r2g_cmp_key(op, xa_air_inst_args(ins));
            let hit = (if k.is_none() { None } else { b1_av.get(k) });
            if (!hit.is_none()) {
                xa_air_r2g_insts(insts, al_wrap((i + 1)), n, av, b1_av, map_put(subst, d0, vec![sym("var"), hit]), (if al_truthy(&(chg)) { acc } else { xa_air_opt_gvn_prefix(insts, 0, i, None) }), true)
            } else if (!k.is_none()) {
                xa_air_r2g_insts(insts, al_wrap((i + 1)), n, av, map_put(b1_av, k, d0), subst, keep_acc, (if al_truthy(&(chg)) { chg } else { sub_chg }))
            } else {
                xa_air_r2g_insts(insts, al_wrap((i + 1)), n, av, b1_av, subst, keep_acc, (if al_truthy(&(chg)) { chg } else { sub_chg }))
            }
        } else {
            xa_air_r2g_insts(insts, al_wrap((i + 1)), n, av, b1_av, subst, keep_acc, (if al_truthy(&(chg)) { chg } else { sub_chg }))
        }
    }
}

/// Walks RPO blocks running `xa-air-r2g-insts` on non-cold blocks without ever stretching raw `i64` across calls/GC.
// local
fn xa_air_r2g_rpo(rpo: Val, blocks: Vec<Val>, preds_m: Val, inst_tgts: Val, exit_m: Val, subst: Val, edits: Val, chg: Val) -> Val {
    if rpo.is_none() {
        vec![edits, subst, chg]
    } else {
        let b = head(rpo);
        let blk = al_vec_ref(blocks, b);
        let bat = xa_air_blk_attrs(blk);
        let bnm = xa_air_blk_name(blk).to_string();
        let cold_p = al_or(xa_air_v_has_attr_p(bat, "cold"), || xa_air_v_has_attr_p(bat, "pwf-cold"));
        let reset_p = if (b == 0) {
            true
        } else {
            if al_truthy(&(cold_p)) {
                cold_p
            } else {
                al_or(
                    xa_air_v_has_attr_p(bat, "handler"),
                    || al_or(xa_air_v_has_attr_p(bat, "loop-header"), || inst_tgts.contains_key(bnm))
                )
            }
        };
        let av0 = if al_truthy(&(reset_p)) {
            HashMap::new()
        } else {
            xa_air_r2g_join_preds(preds_m.get(b), exit_m, None)
        };
        let iv = xa_air_blk_insts(blk);
        if al_truthy(&(cold_p)) {
            xa_air_r2g_rpo(tail(rpo), blocks, preds_m, inst_tgts, map_put(exit_m, b, HashMap::new()), subst, edits, chg)
        } else {
            let r = xa_air_r2g_insts(iv, 0, iv.len(), av0, HashMap::new(), subst, None, None);
            let tm0 = xa_air_blk_term(blk);
            let tm1 = if (tm0.is_none() || ((nth(2, r)).len() == 0)) {
                tm0
            } else {
                xa_air_opt_subst_term(tm0, nth(2, r))
            };
            let bchg = al_or(nth(3, r), || (!(al_eq(tm1, tm0))));
            let ed1 = if al_truthy(&(bchg)) {
                map_put(edits, b, xa_air_mk_blk(b, xa_air_blk_name(blk), xa_air_blk_params(blk), nth(0, r), tm1, bat))
            } else {
                edits
            };
            xa_air_r2g_rpo(tail(rpo), blocks, preds_m, inst_tgts, map_put(exit_m, b, nth(1, r)), nth(2, r), ed1, (if al_truthy(&(chg)) { chg } else { bchg }))
        }
    }
}

/// Post-`uiv2`/post-`r2u` R2 AIR-L GVN for commutative `l.mul`/`l.xor`/`l.or`/`l.and`/`l.add` + shifts/sub/select.
/// Strictly restricts cross-block reuse to GC-call-free dominating paths (R1-safe on x86-64 and AArch64).
pub fn xa_air_opt_r2_gvn_fn(fn_: Val) -> Val {
    if ((!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) ||
        al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(fn_), "ffi-export")))) {
        fn_
    } else {
        let blocks = xa_air_fn_blocks(fn_);
        let nb = blocks.len();
        if (nb == 0) {
            fn_
        } else {
            let blkidx = xa_air_fn_blkidx(fn_);
            let pri = if (nb == 1) {
                vec![HashMap::new(), vec![0], map_put(HashMap::new(), 0, 0)]
            } else {
                xa_air_opt_blks_pri(blocks, blkidx)
            };
            let inst_tgts = xa_air_dbp_inst_tgts_blks(blocks, 0, nb, HashMap::new());
            let r = xa_air_r2g_rpo(nth(1, pri), blocks, nth(0, pri), inst_tgts, HashMap::new(), HashMap::new(), HashMap::new(), None);
            if (!(al_truthy(&(nth(2, r))))) {
                fn_
            } else {
                let sm = nth(1, r);
                if ((sm.len() > 0) && (!(al_truthy(&(xa_air_r2u_facts_clean_p(fn_, blocks, sm)))))) {
                    fn_
                } else {
                    let b0 = xa_air_opt_h_merge_blks(blocks, 0, nb, nth(0, r), None);
                    let b1 = (if (sm.len() == 0) { b0 } else { xa_air_opt_apply_subst_blks(b0, 0, nb, sm, None) });
                    xa_air_opt_dce_fn(xa_air_opt_rebuild_fn_bi(fn_, b1, blkidx))
                }
            }
        }
    }
}

/// Collects single-dst instruction defs (`def-m`) and packed-vector length loads (`plen-m`) across all blocks.
// local
fn xa_air_r2t_prescan_is(insts: Vec<Val>, i: i64, n: i64, valtbl: Val, def_m: Val, plen_m: Val) -> Val {
    if (i >= n) {
        cons(def_m, plen_m)
    } else {
        let ins = al_vec_ref(insts, i);
        let ds = xa_air_inst_dsts(ins);
        let one = (pairp(ds) && tail(ds).is_none());
        let d0 = (if al_truthy(&(one)) { xa_air_v_dst_name(head(ds)) } else { None });
        let op = (if al_truthy(&(one)) { xa_air_opt_licm_opstr(xa_air_inst_op(ins)) } else { "" });
        let args = (if al_truthy(&(one)) { xa_air_inst_args(ins) } else { None });
        let dm1 = (if al_truthy(&(one)) { map_put(def_m, d0, ins) } else { def_m });
        let is_plen = if al_truthy(&(one)) {
            if (op == "l.load") {
                if (xa_list_len(args) == 3) {
                    if al_eq(xa_air_v_op_tag(nth(0, args)), sym("imm-type")) {
                        if ((xa_air_v_op_arg1(nth(0, args))).to_string() == "i64") {
                            if al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) {
                                if (nth(2, args) == vec![sym("imm-i"), 3]) {
                                    xa_air_opt_licm_pvec_kind_p(xa_air_v_val_facts(xa_air_v_op_arg1(nth(1, args)), valtbl))
                                } else {
                                    None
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
        xa_air_r2t_prescan_is(insts, al_wrap((i + 1)), n, valtbl, dm1, (if al_truthy(&(is_plen)) { map_put(plen_m, d0, true) } else { plen_m }))
    }
}

/// Block loop for `xa-air-r2t-prescan-is`.
// local
fn xa_air_r2t_prescan(blocks: Vec<Val>, b: i64, nb: i64, valtbl: Val, def_m: Val, plen_m: Val) -> Val {
    if (b >= nb) {
        cons(def_m, plen_m)
    } else {
        let iv = xa_air_blk_insts(al_vec_ref(blocks, b));
        let r = xa_air_r2t_prescan_is(iv, 0, iv.len(), valtbl, def_m, plen_m);
        xa_air_r2t_prescan(blocks, al_wrap((b + 1)), nb, valtbl, head(r), tail(r))
    }
}

/// True when `vn` is provably bounded `|vn| <= lim` (used for overflow-free `(x + 8*k) >> 3` and narrowing folds).
// local
fn xa_air_r2t_bounded_p(vn: Val, def_m: Val, valtbl: Val, bnd_m: Val, lim: Val) -> Val {
    if bnd_m.contains_key(vn) {
        (lim >= 1125899906842624)
    } else {
        let ins = def_m.get(vn);
        if ins.is_none() {
            None
        } else {
            let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
            let as_ = xa_air_inst_args(ins);
            if (((op == "l.zext") || (op == "l.sext")) && (xa_list_len(as_) == 2)) {
                let w = xa_air_opt_kb_width(xa_air_v_op_type(nth(1, as_), valtbl));
                ((w > 0) && (lim >= 4294967295))
            } else if ((op == "l.and") && (xa_list_len(as_) == 2)) {
                let k = (if al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) { xa_air_v_op_arg1(nth(1, as_)) } else { (if al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-i")) { xa_air_v_op_arg1(nth(0, as_)) } else { None }) });
                (numberp(k) && ((!f64p(k)) && ((k >= 0) && (k <= lim))))
            } else if ((op == "l.val.bits") && pairp(as_) && al_eq(xa_air_v_op_tag(head(as_)), sym("var"))) {
                let fs = xa_air_v_val_facts(xa_air_v_op_arg1(head(as_)), valtbl);
                let rg = (if al_truthy(&(xa_air_v_has_fact_p(fs, "fix"))) { xa_air_opt_kb_param_rng(fs) } else { None });
                (pairp(rg) && (((head(rg) * 8) >= (0 - lim)) && ((tail(rg) * 8) <= lim)))
            } else if ((op == "l.shl") &&
                (xa_list_len(as_) == 2) &&
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                (nth(1, as_) == vec![sym("imm-i"), 3])) {
                xa_air_r2t_bounded_p(xa_air_v_op_arg1(nth(0, as_)), def_m, valtbl, bnd_m, al_div(lim, 8))
            } else {
                None
            }
        }
    }
}

/// True when `vn` is provably in signed `i32` (`[-2^31, 2^31-1]`) or unsigned `[0, hi]` range.
// local
fn xa_air_r2t_in_range_p(vn: Val, def_m: Val, valtbl: Val, signed_i32: Val, hi: Val) -> Val {
    let ins = def_m.get(vn);
    if ins.is_none() {
        None
    } else {
        let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
        let as_ = xa_air_inst_args(ins);
        if ((op == "l.zext") && (xa_list_len(as_) == 2)) {
            let w = xa_air_opt_kb_width(xa_air_v_op_type(nth(1, as_), valtbl));
            ((w > 0) && ((xa_air_opt_kb_pow2(w) - 1) <= hi))
        } else if (al_truthy(&(signed_i32)) && (op == "l.sext") && (xa_list_len(as_) == 2)) {
            let w = xa_air_opt_kb_width(xa_air_v_op_type(nth(1, as_), valtbl));
            ((w > 0) && (w <= 32))
        } else if ((op == "l.and") && (xa_list_len(as_) == 2)) {
            let k = (if al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) { xa_air_v_op_arg1(nth(1, as_)) } else { (if al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-i")) { xa_air_v_op_arg1(nth(0, as_)) } else { None }) });
            (numberp(k) && ((!f64p(k)) && ((k >= 0) && (k <= hi))))
        } else {
            None
        }
    }
}

/// True when `vn` has low 3 bits provably zero (`l.and _ (8*m)` or `l.val.bits` of `fix`).
// local
fn xa_air_r2t_tag0_p(vn: Val, def_m: Val, valtbl: Val) -> Val {
    let ins = def_m.get(vn);
    if ins.is_none() {
        None
    } else {
        let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
        let as_ = xa_air_inst_args(ins);
        if ((op == "l.val.bits") && pairp(as_) && al_eq(xa_air_v_op_tag(head(as_)), sym("var"))) {
            xa_air_v_has_fact_p(xa_air_v_val_facts(xa_air_v_op_arg1(head(as_)), valtbl), "fix")
        } else if ((op == "l.and") && (xa_list_len(as_) == 2)) {
            let k = (if al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) { xa_air_v_op_arg1(nth(1, as_)) } else { (if al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-i")) { xa_air_v_op_arg1(nth(0, as_)) } else { None }) });
            (numberp(k) && ((!f64p(k)) && (al_mod(k, 8) == 0)))
        } else {
            None
        }
    }
}

/// Matches `(l.add (var x) (i c))` / `(l.add (i c) (var x))` / `(l.sub (var x) (i c))` with `c = 8*k`, `|c| <= 2^56`.
/// Returns `(cons xn k)` or nil.
// local
fn xa_air_r2t_match_add8k(ins: Val) -> Val {
    if ins.is_none() {
        None
    } else {
        let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
        let as_ = xa_air_inst_args(ins);
        if (!(((op == "l.add") || (op == "l.sub")) && (xa_list_len(as_) == 2))) {
            None
        } else {
            let a0 = nth(0, as_);
            let a1 = nth(1, as_);
            let p = (if (al_eq(xa_air_v_op_tag(a0), sym("var")) && al_eq(xa_air_v_op_tag(a1), sym("imm-i"))) { cons(
                xa_air_v_op_arg1(a0),
                (if (op == "l.sub") { (0 - xa_air_v_op_arg1(a1)) } else { xa_air_v_op_arg1(a1) })
            ) } else { (if ((op == "l.add") &&
                al_eq(xa_air_v_op_tag(a1), sym("var")) &&
                al_eq(xa_air_v_op_tag(a0), sym("imm-i"))) { cons(xa_air_v_op_arg1(a1), xa_air_v_op_arg1(a0)) } else { None }) });
            if (pairp(p) &&
                numberp(tail(p)) &&
                (!f64p(tail(p))) &&
                (al_mod(tail(p), 8) == 0) &&
                (tail(p) >= -72057594037927936) &&
                (tail(p) <= 72057594037927936)) {
                cons(head(p), al_div(tail(p), 8))
            } else {
                None
            }
        }
    }
}

/// Counts all uses of SSA variable `vn` across instructions and terminators of `blocks[b..nb)`.
// local
fn xa_air_r2t_total_uses(blocks: Vec<Val>, b: i64, nb: i64, vn: Val, acc: i64) -> i64 {
    if (b >= nb) {
        acc
    } else {
        let blk = al_vec_ref(blocks, b);
        let iv = xa_air_blk_insts(blk);
        let a1 = xa_air_r2t_uses_is(iv, 0, iv.len(), vn, acc);
        let tm = xa_air_blk_term(blk);
        let a2 = (if tm.is_none() { a1 } else { xa_air_uiv_count_ops(xa_air_term_args(tm), vn, a1) });
        xa_air_r2t_total_uses(blocks, al_wrap((b + 1)), nb, vn, a2)
    }
}

/// Counts uses of `vn` across `insts[i..n)`.
// local
fn xa_air_r2t_uses_is(insts: Vec<Val>, i: i64, n: i64, vn: Val, acc: i64) -> i64 {
    if (i >= n) {
        acc
    } else {
        xa_air_r2t_uses_is(insts, al_wrap((i + 1)), n, vn, xa_air_uiv_count_ops(xa_air_inst_args(al_vec_ref(insts, i)), vn, acc))
    }
}

/// True when instruction `ins` is a single-occurrence foldable `l.loadx`/`l.storex` index use of `vn` with `0 <= d + k*sc <= 4095`.
// local
fn xa_air_r2t_foldable_memx_p(ins: Val, vn: Val, k: Val) -> bool {
    let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    let args = xa_air_inst_args(ins);
    let al = xa_list_len(args);
    let is_ld = (op == "l.loadx");
    let is_st = (op == "l.storex");
    if al_truthy(&((if al_truthy(&(is_ld)) { is_ld } else { is_st }))) {
        if xa_air_inst_facts(ins).is_none() {
            if xa_air_inst_attrs(ins).is_none() {
                if al_truthy(&((if al_truthy(&(is_ld)) { ((al == 4) || (al == 5)) } else { ((al == 5) || (al == 6)) }))) {
                    if al_eq(xa_air_v_op_tag(nth(0, args)), sym("imm-type")) {
                        if al_eq(xa_air_v_op_tag(nth(2, args)), sym("var")) {
                            if (xa_air_v_op_arg1(nth(2, args)) == vn) {
                                if al_eq(xa_air_v_op_tag(nth(3, args)), sym("imm-i")) {
                                    if (!(al_truthy(&(xa_air_uiv_ops_mention_p(vec![nth(1, args)], vn, "__none__"))))) {
                                        if al_truthy(&(if al_truthy(&(is_ld)) {
                                                is_ld
                                            } else {
                                                (!(al_truthy(&(xa_air_uiv_ops_mention_p(
                                                    vec![(if (al == 6) { nth(5, args) } else { nth(4, args) })],
                                                    vn,
                                                    "__none__"
                                                )))))
                                            })) {
                                            {
                                                let sc = xa_air_v_op_arg1(nth(3, args));
                                                let has_d = (if al_truthy(&(is_ld)) { (al == 5) } else { (al == 6) });
                                                let d = (if (!al_truthy(&(has_d))) { 0 } else { (if al_eq(xa_air_v_op_tag(nth(4, args)), sym("imm-i")) { xa_air_v_op_arg1(nth(4, args)) } else { -1 }) });
                                                (
                                                    numberp(sc) &&
                                                    (
                                                        (!f64p(sc)) &&
                                                        (
                                                            ((sc == 1) || ((sc == 2) || ((sc == 4) || (sc == 8)))) &&
                                                            (numberp(d) && ((!f64p(d)) && (((d + (k * sc)) >= 0) && ((d + (k * sc)) <= 4095))))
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
    }
}

/// Scans `insts[i..n)` stopping at the first call/GC barrier; returns `(cons count hit-barrier-p)` (`-1` on non-foldable use).
// local
fn xa_air_r2t_gcfree_is(insts: Vec<Val>, i: i64, n: i64, vn: Val, k: Val, acc: i64) -> Val {
    if (i >= n) {
        cons(acc, None)
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
        if (!(al_truthy(&(xa_air_opt_l_dp_noncall_nogc_p(op, xa_air_inst_attrs(ins)))))) {
            cons(acc, true)
        } else if (!(al_truthy(&(xa_air_uiv_ops_mention_p(xa_air_inst_args(ins), vn, "__none__"))))) {
            xa_air_r2t_gcfree_is(insts, al_wrap((i + 1)), n, vn, k, acc)
        } else if al_truthy(&(xa_air_r2t_foldable_memx_p(ins, vn, k))) {
            xa_air_r2t_gcfree_is(insts, al_wrap((i + 1)), n, vn, k, al_wrap((acc + 1)))
        } else {
            cons(-1, true)
        }
    }
}

/// Walks single-pred GC-free successor blocks from `(cur-b, cur-i)` counting foldable `l.loadx`/`l.storex` uses of `vn`.
// local
fn xa_air_r2t_gcfree_wl(wl: Val, blocks: Vec<Val>, blkidx: Val, preds_m: Val, vn: Val, k: Val, acc: i64, fuel: i64) -> i64 {
    if (wl.is_none() || (fuel <= 0)) {
        acc
    } else {
        let it = head(wl);
        let b = head(it);
        let i0 = tail(it);
        let blk = al_vec_ref(blocks, b);
        let iv = xa_air_blk_insts(blk);
        let sr = xa_air_r2t_gcfree_is(iv, i0, iv.len(), vn, k, acc);
        if (head(sr) < 0) {
            -1
        } else if al_truthy(&(tail(sr))) {
            xa_air_r2t_gcfree_wl(tail(wl), blocks, blkidx, preds_m, vn, k, head(sr), al_wrap((fuel - 1)))
        } else {
            let tm = xa_air_blk_term(blk);
            let top = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
            let tas = (if tm.is_none() { None } else { xa_air_term_args(tm) });
            let nwl = xa_air_r2t_push_sp_succs(top, tas, blocks, blkidx, preds_m, tail(wl));
            xa_air_r2t_gcfree_wl(nwl, blocks, blkidx, preds_m, vn, k, head(sr), al_wrap((fuel - 1)))
        }
    }
}

/// Pushes single-pred non-loop non-cold `jump`/`br` target blocks onto worklist `wl`.
// local
fn xa_air_r2t_push_sp_succs(top: Val, tas: Val, blocks: Vec<Val>, blkidx: Val, preds_m: Val, wl: Val) -> Val {
    let refs = (if ((top == "jump") && pairp(tas)) { vec![head(tas)] } else { (if ((top == "br") && (xa_list_len(tas) >= 3)) { vec![nth(1, tas), nth(2, tas)] } else { None }) });
    xa_air_r2t_push_refs(refs, blocks, blkidx, preds_m, wl)
}

/// Appends eligible single-pred target blocks from `refs` onto `wl`.
// local
fn xa_air_r2t_push_refs(refs: Val, blocks: Vec<Val>, blkidx: Val, preds_m: Val, wl: Val) -> Val {
    if refs.is_none() {
        wl
    } else {
        let r = head(refs);
        let tid = if al_eq(xa_air_v_op_tag(r), sym("blk-ref")) {
            blkidx.get(xa_air_v_op_arg1(r).to_string())
        } else {
            None
        };
        let ps = (if tid.is_none() { None } else { preds_m.get(tid) });
        let ok = if (!tid.is_none()) {
            if pairp(ps) {
                if tail(ps).is_none() {
                    {
                        let at = xa_air_blk_attrs(al_vec_ref(blocks, tid));
                        (
                            (!(al_truthy(&(xa_air_v_has_attr_p(at, "cold"))))) &&
                            (
                                (!(al_truthy(&(xa_air_v_has_attr_p(at, "pwf-cold"))))) &&
                                (
                                    (!(al_truthy(&(xa_air_v_has_attr_p(at, "handler"))))) &&
                                    (!(al_truthy(&(xa_air_v_has_attr_p(at, "loop-header")))))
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
        xa_air_r2t_push_refs(tail(refs), blocks, blkidx, preds_m, (if al_truthy(&(ok)) { cons(cons(tid, 0), wl) } else { wl }))
    }
}

/// True iff every use of `vn` in the whole function is a foldable `l.loadx`/`l.storex` index reachable without crossing a call/GC.
// local
fn xa_air_r2t_all_memx_uses_p(blocks: Vec<Val>, nb: i64, cur_b: i64, cur_i: i64, blkidx: Val, preds_m: Val, vn: Val, k: Val) -> bool {
    let tot = xa_air_r2t_total_uses(blocks, 0, nb, vn, 0);
    if (tot <= 0) {
        None
    } else {
        (xa_air_r2t_gcfree_wl(vec![cons(cur_b, al_wrap((cur_i + 1)))], blocks, blkidx, preds_m, vn, k, 0, 12) == tot)
    }
}

/// Matches `(= (d0 i64) (l.sar (var a) (i 3)))` where `a = x + 8*k` (defined in GC-free `ng-def`) and `x` cannot wrap 64-bit signed.
/// Returns `(list new-insts-rev tmp-id sar3-av1 addk-m1)` or nil.
// local
fn xa_air_r2t_try_sar3_add(d0: Val, dsts: Val, isrc: Val, args: Val, blocks: Vec<Val>, nb: i64, cur_b: i64, cur_i: i64, blkidx: Val, preds_m: Val, def_m: Val, ng_def: Val, valtbl: Val, bnd_m: Val, sar3_av: Val, addk_m: Val, tmp: i64) -> Val {
    if (!((xa_list_len(args) == 2) &&
        al_eq(xa_air_v_op_tag(nth(0, args)), sym("var")) &&
        (nth(1, args) == vec![sym("imm-i"), 3]))) {
        None
    } else {
        let ak = xa_air_r2t_match_add8k(ng_def.get(xa_air_v_op_arg1(nth(0, args))));
        if (ak.is_none() ||
            (!(al_truthy(&(xa_air_r2t_bounded_p(head(ak), def_m, valtbl, bnd_m, 1152921504606846975)))))) {
            None
        } else {
            let xn = head(ak);
            let k = tail(ak);
            let dx_ng = ng_def.get(xn);
            let dx = def_m.get(xn);
            let dxop_ng = (if dx_ng.is_none() { "" } else { xa_air_opt_licm_opstr(xa_air_inst_op(dx_ng)) });
            let dxas_ng = (if dx_ng.is_none() { None } else { xa_air_inst_args(dx_ng) });
            let dxop = (if dx.is_none() { "" } else { xa_air_opt_licm_opstr(xa_air_inst_op(dx)) });
            let hit = sar3_av.get(xn);
            if ((dxop_ng == "l.shl") &&
                (xa_list_len(dxas_ng) == 2) &&
                al_eq(xa_air_v_op_tag(nth(0, dxas_ng)), sym("var")) &&
                (nth(1, dxas_ng) == vec![sym("imm-i"), 3]) &&
                al_truthy(&(xa_air_r2t_bounded_p(xa_air_v_op_arg1(nth(0, dxas_ng)), def_m, valtbl, bnd_m, 144115188075855871)))) {
                let yn = xa_air_v_op_arg1(nth(0, dxas_ng));
                let ni = xa_air_mk_inst(dsts, "l.add", vec![vec![sym("var"), yn], vec![sym("imm-i"), k]], None, isrc, None);
                vec![vec![ni], tmp, sar3_av, map_put(addk_m, d0, cons(yn, k))]
            } else if (!hit.is_none()) {
                let ni = xa_air_mk_inst(dsts, "l.add", vec![vec![sym("var"), hit], vec![sym("imm-i"), k]], None, isrc, None);
                vec![vec![ni], tmp, sar3_av, map_put(addk_m, d0, cons(hit, k))]
            } else if ((dxop_ng == "l.and") &&
                (xa_list_len(dxas_ng) == 2) &&
                al_eq(xa_air_v_op_tag(nth(0, dxas_ng)), sym("var")) &&
                al_eq(xa_air_v_op_tag(nth(1, dxas_ng)), sym("imm-i")) &&
                al_truthy(&({
                    let m = xa_air_v_op_arg1(nth(1, dxas_ng));
                    (
                        numberp(m) &&
                        ((!f64p(m)) && ((m >= 0) && ((m <= 1152921504606846975) && (al_mod(m, 8) == 0))))
                    )
                })) &&
                al_truthy(&(xa_air_r2t_all_memx_uses_p(blocks, nb, cur_b, cur_i, blkidx, preds_m, d0, k)))) {
                let zn = xa_air_v_op_arg1(nth(0, dxas_ng));
                let m = xa_air_v_op_arg1(nth(1, dxas_ng));
                let dz = ng_def.get(zn);
                let dzop = (if dz.is_none() { "" } else { xa_air_opt_licm_opstr(xa_air_inst_op(dz)) });
                let dzas = (if dz.is_none() { None } else { xa_air_inst_args(dz) });
                if ((dzop == "l.sar") &&
                    (xa_list_len(dzas) == 2) &&
                    al_eq(xa_air_v_op_tag(nth(0, dzas)), sym("var")) &&
                    al_eq(xa_air_v_op_tag(nth(1, dzas)), sym("imm-i")) &&
                    al_truthy(&({
                        let s = xa_air_v_op_arg1(nth(1, dzas));
                        (numberp(s) && ((!f64p(s)) && ((s >= 1) && (s <= 60))))
                    }))) {
                    let s = xa_air_v_op_arg1(nth(1, dzas));
                    let fr1 = xa_air_opt_fresh_var("_r2ts_", tmp, valtbl);
                    let fr2 = xa_air_opt_fresh_var("_r2tm_", tail(fr1), valtbl);
                    let i1 = xa_air_mk_inst(
                        vec![vec![head(fr1), "i64"]],
                        "l.sar",
                        vec![nth(0, dzas), vec![sym("imm-i"), al_wrap((s + 3))]],
                        None,
                        isrc,
                        None
                    );
                    let i2 = xa_air_mk_inst(
                        vec![vec![head(fr2), "i64"]],
                        "l.and",
                        vec![vec![sym("var"), head(fr1)], vec![sym("imm-i"), al_div(m, 8)]],
                        None,
                        isrc,
                        None
                    );
                    let i3 = xa_air_mk_inst(
                        dsts,
                        "l.add",
                        vec![vec![sym("var"), head(fr2)], vec![sym("imm-i"), k]],
                        None,
                        isrc,
                        None
                    );
                    vec![
                        vec![i3, i2, i1],
                        tail(fr2),
                        map_put(sar3_av, xn, head(fr2)),
                        map_put(addk_m, d0, cons(head(fr2), k))
                    ]
                } else {
                    None
                }
            } else if ((dxop == "l.val.bits") &&
                al_truthy(&(xa_air_r2t_all_memx_uses_p(blocks, nb, cur_b, cur_i, blkidx, preds_m, d0, k)))) {
                let fr = xa_air_opt_fresh_var("_r2tu_", tmp, valtbl);
                let i1 = xa_air_mk_inst(
                    vec![vec![head(fr), "i64"]],
                    "l.sar",
                    vec![vec![sym("var"), xn], vec![sym("imm-i"), 3]],
                    None,
                    isrc,
                    None
                );
                let i2 = xa_air_mk_inst(
                    dsts,
                    "l.add",
                    vec![vec![sym("var"), head(fr)], vec![sym("imm-i"), k]],
                    None,
                    isrc,
                    None
                );
                vec![vec![i2, i1], tail(fr), map_put(sar3_av, xn, head(fr)), map_put(addk_m, d0, cons(head(fr), k))]
            } else {
                None
            }
        }
    }
}

/// Folds `(l.loadx/l.storex T base (var idx) sc [d] [val])` when `idx -> (base_idx . k)` in `addk-m` and `0 <= d+k*sc <= 4095`.
// local
fn xa_air_r2t_fold_memx(ins: Val, op: Val, args: Val, addk_m: Val) -> Val {
    let is_ld = (op == "l.loadx");
    let n = xa_list_len(args);
    let ok_n = (if al_truthy(&(is_ld)) { ((n == 4) || (n == 5)) } else { ((n == 5) || (n == 6)) });
    if (!(al_truthy(&(ok_n)) &&
        xa_air_inst_facts(ins).is_none() &&
        xa_air_inst_attrs(ins).is_none() &&
        al_eq(xa_air_v_op_tag(nth(0, args)), sym("imm-type")) &&
        al_eq(xa_air_v_op_tag(nth(2, args)), sym("var")) &&
        al_eq(xa_air_v_op_tag(nth(3, args)), sym("imm-i")))) {
        None
    } else {
        let hit = addk_m.get(xa_air_v_op_arg1(nth(2, args)));
        let sc = xa_air_v_op_arg1(nth(3, args));
        let has_d = (if al_truthy(&(is_ld)) { (n == 5) } else { (n == 6) });
        let d = (if (!al_truthy(&(has_d))) { 0 } else { (if al_eq(xa_air_v_op_tag(nth(4, args)), sym("imm-i")) { xa_air_v_op_arg1(nth(4, args)) } else { None }) });
        if (hit.is_none() ||
            d.is_none() ||
            (!numberp(sc)) ||
            f64p(sc) ||
            (!((sc == 1) || (sc == 2) || (sc == 4) || (sc == 8)))) {
            None
        } else {
            let nd = (d + (tail(hit) * sc));
            if ((nd >= 0) && (nd <= 4095)) {
                xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    op,
                    if al_truthy(&(is_ld)) {
                        vec![nth(0, args), nth(1, args), vec![sym("var"), head(hit)], nth(3, args), vec![sym("imm-i"), nd]]
                    } else {
                        vec![
                            nth(0, args),
                            nth(1, args),
                            vec![sym("var"), head(hit)],
                            nth(3, args),
                            vec![sym("imm-i"), nd],
                            (if al_truthy(&(has_d)) { nth(5, args) } else { nth(4, args) })
                        ]
                    },
                    None,
                    xa_air_inst_src(ins),
                    None
                )
            } else {
                None
            }
        }
    }
}

/// Rewrites signed compare `(cmp (l.shl narrow 3) tag0_var)` -> `(cmp narrow tag0_sar3)` when `tag0_sar3` already exists.
// local
fn xa_air_r2t_try_cmp_shl3(ins: Val, op: Val, args: Val, def_m: Val, valtbl: Val, bnd_m: Val, sar3_av: Val) -> Val {
    if (!(((op == "l.eq") ||
            (op == "l.ne") ||
            (op == "l.lt") ||
            (op == "l.le") ||
            (op == "l.gt") ||
            (op == "l.ge")) &&
        (xa_list_len(args) == 2) &&
        xa_air_inst_facts(ins).is_none() &&
        al_truthy(&(xa_air_opt_l_sr_cmp_attrs_ok_p(xa_air_inst_attrs(ins)))) &&
        al_eq(xa_air_v_op_tag(nth(0, args)), sym("var")) &&
        al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")))) {
        None
    } else {
        let v0 = xa_air_v_op_arg1(nth(0, args));
        let v1 = xa_air_v_op_arg1(nth(1, args));
        let d0 = def_m.get(v0);
        let d1 = def_m.get(v1);
        let s0 = (
            (!d0.is_none()) &&
            (
                (xa_air_opt_licm_opstr(xa_air_inst_op(d0)) == "l.shl") &&
                (
                    (xa_list_len(xa_air_inst_args(d0)) == 2) &&
                    (
                        al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(d0))), sym("var")) &&
                        (nth(1, xa_air_inst_args(d0)) == vec![sym("imm-i"), 3])
                    )
                )
            )
        );
        let s1 = (
            (!al_truthy(&(s0))) &&
            (
                (!d1.is_none()) &&
                (
                    (xa_air_opt_licm_opstr(xa_air_inst_op(d1)) == "l.shl") &&
                    (
                        (xa_list_len(xa_air_inst_args(d1)) == 2) &&
                        (
                            al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(d1))), sym("var")) &&
                            (nth(1, xa_air_inst_args(d1)) == vec![sym("imm-i"), 3])
                        )
                    )
                )
            )
        );
        if (al_truthy(&(s0)) &&
            al_truthy(&(xa_air_r2t_tag0_p(v1, def_m, valtbl))) &&
            sar3_av.contains_key(v1)) {
            let n0 = xa_air_v_op_arg1(nth(0, xa_air_inst_args(d0)));
            if al_truthy(&(xa_air_r2t_bounded_p(n0, def_m, valtbl, bnd_m, 1152921504606846975))) {
                xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    op,
                    vec![vec![sym("var"), n0], vec![sym("var"), sar3_av.get(v1)]],
                    None,
                    xa_air_inst_src(ins),
                    None
                )
            } else {
                None
            }
        } else if (al_truthy(&(s1)) &&
            al_truthy(&(xa_air_r2t_tag0_p(v0, def_m, valtbl))) &&
            sar3_av.contains_key(v0)) {
            let n1 = xa_air_v_op_arg1(nth(0, xa_air_inst_args(d1)));
            if al_truthy(&(xa_air_r2t_bounded_p(n1, def_m, valtbl, bnd_m, 1152921504606846975))) {
                xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    op,
                    vec![vec![sym("var"), sar3_av.get(v0)], vec![sym("var"), n1]],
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
}

/// Redundant width-mask / ext-of-trunc elimination (`l.and (l.zext narrow) full_mask`, `l.trunc (l.and x full_mask)`,
/// `l.sext/l.zext (l.trunc x)` when `x` already fits). Returns `('sub . var)`, `('inst . nins)`, or nil.
// local
fn xa_air_r2t_try_narrow(ins: Val, op: Val, args: Val, dty: Val, def_m: Val, valtbl: Val, and_m: Val, tr_m: Val) -> Val {
    if ((!xa_air_inst_facts(ins).is_none()) || (!xa_air_inst_attrs(ins).is_none())) {
        None
    } else if ((op == "l.and") && (dty == "i64") && (xa_list_len(args) == 2)) {
        let a0 = nth(0, args);
        let a1 = nth(1, args);
        let pr = (if (al_eq(xa_air_v_op_tag(a0), sym("var")) && al_eq(xa_air_v_op_tag(a1), sym("imm-i"))) { cons(xa_air_v_op_arg1(a0), xa_air_v_op_arg1(a1)) } else { (if (al_eq(xa_air_v_op_tag(a1), sym("var")) && al_eq(xa_air_v_op_tag(a0), sym("imm-i"))) { cons(xa_air_v_op_arg1(a1), xa_air_v_op_arg1(a0)) } else { None }) });
        let di = (if pr.is_none() { None } else { def_m.get(head(pr)) });
        if ((!di.is_none()) &&
            (xa_air_opt_licm_opstr(xa_air_inst_op(di)) == "l.zext") &&
            (xa_list_len(xa_air_inst_args(di)) == 2)) {
            let w = xa_air_opt_kb_width(xa_air_v_op_type(nth(1, xa_air_inst_args(di)), valtbl));
            let full = (if (w > 0) { (xa_air_opt_kb_pow2(w) - 1) } else { 0 });
            if ((w > 0) &&
                al_truthy(&(xa_air_opt_kb_word_p(tail(pr)))) &&
                (xa_air_opt_kb_and(tail(pr), full) == full)) {
                cons(sym("sub"), head(pr))
            } else {
                None
            }
        } else {
            None
        }
    } else if ((op == "l.trunc") &&
        (xa_list_len(args) == 2) &&
        al_eq(xa_air_v_op_tag(nth(1, args)), sym("var"))) {
        let w = xa_air_opt_kb_width(dty);
        let hit = (if (w > 0) { and_m.get(xa_air_v_op_arg1(nth(1, args))) } else { None });
        let full = (if (w > 0) { (xa_air_opt_kb_pow2(w) - 1) } else { 0 });
        if (pairp(hit) && (xa_air_opt_kb_and(tail(hit), full) == full)) {
            cons(
                sym("inst"),
                xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    "l.trunc",
                    vec![nth(0, args), vec![sym("var"), head(hit)]],
                    None,
                    xa_air_inst_src(ins),
                    None
                )
            )
        } else {
            None
        }
    } else if (((op == "l.sext") || (op == "l.zext")) &&
        (dty == "i64") &&
        (xa_list_len(args) == 2) &&
        al_eq(xa_air_v_op_tag(nth(1, args)), sym("var"))) {
        let hit = tr_m.get(xa_air_v_op_arg1(nth(1, args)));
        if hit.is_none() {
            None
        } else {
            let tw = head(hit);
            let xv = tail(hit);
            if ((op == "l.sext") &&
                (tw == 32) &&
                al_truthy(&(xa_air_r2t_in_range_p(xv, def_m, valtbl, true, 2147483647)))) {
                cons(sym("sub"), xv)
            } else if ((op == "l.zext") &&
                (tw == 8) &&
                al_truthy(&(xa_air_r2t_in_range_p(xv, def_m, valtbl, None, 255)))) {
                cons(sym("sub"), xv)
            } else if ((op == "l.zext") &&
                (tw == 32) &&
                al_truthy(&(xa_air_r2t_in_range_p(xv, def_m, valtbl, None, 4294967295)))) {
                cons(sym("sub"), xv)
            } else {
                None
            }
        }
    } else {
        None
    }
}

/// Single-block instruction pass for `xa-air-opt-r2-tvec-clean-fn` (wipes GC-sensitive state on any call/safepoint).
// local
fn xa_air_r2t_insts(insts: Vec<Val>, i: i64, n: i64, blocks: Vec<Val>, nb: i64, cur_b: i64, blkidx: Val, preds_m: Val, def_m: Val, ng_def: Val, valtbl: Val, bnd_m: Val, sar3_av: Val, addk_m: Val, and_m: Val, tr_m: Val, subst: Val, tmp: i64, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        vec![
            (if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { insts }),
            ng_def,
            sar3_av,
            addk_m,
            and_m,
            tr_m,
            subst,
            tmp,
            chg
        ]
    } else {
        let ins0 = al_vec_ref(insts, i);
        let ins = (if (subst.len() == 0) { ins0 } else { xa_air_opt_subst_inst(ins0, subst) });
        let sub_chg = (!(al_eq(ins, ins0)));
        let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
        let args = xa_air_inst_args(ins);
        let attrs = xa_air_inst_attrs(ins);
        let facts = xa_air_inst_facts(ins);
        let dsts = xa_air_inst_dsts(ins);
        let one = (pairp(dsts) && tail(dsts).is_none());
        let d0 = (if al_truthy(&(one)) { xa_air_v_dst_name(head(dsts)) } else { None });
        let dty = (if al_truthy(&(one)) { xa_air_v_dst_type(head(dsts)).to_string() } else { "" });
        let ng1 = (if al_truthy(&(one)) { map_put(ng_def, d0, ins) } else { ng_def });
        let keep_acc = (if al_truthy(&(chg)) { cons(ins, acc) } else { (if al_truthy(&(sub_chg)) { cons(ins, xa_air_opt_gvn_prefix(insts, 0, i, None)) } else { None }) });
        if (!(al_truthy(&(xa_air_opt_l_dp_noncall_nogc_p(op, attrs))))) {
            xa_air_r2t_insts(insts, al_wrap((i + 1)), n, blocks, nb, cur_b, blkidx, preds_m, def_m, HashMap::new(), valtbl, bnd_m, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), subst, tmp, keep_acc, (if al_truthy(&(chg)) { chg } else { sub_chg }))
        } else if (al_truthy(&(one)) && (op == "l.sar") && (dty == "i64") && facts.is_none() && attrs.is_none()) {
            let sr = xa_air_r2t_try_sar3_add(d0, dsts, xa_air_inst_src(ins), args, blocks, nb, cur_b, i, blkidx, preds_m, def_m, ng_def, valtbl, bnd_m, sar3_av, addk_m, tmp);
            if (!sr.is_none()) {
                let pfx = (if al_truthy(&(chg)) { acc } else { xa_air_opt_gvn_prefix(insts, 0, i, None) });
                xa_air_r2t_insts(insts, al_wrap((i + 1)), n, blocks, nb, cur_b, blkidx, preds_m, def_m, ng_def, valtbl, bnd_m, nth(2, sr), nth(3, sr), and_m, tr_m, subst, nth(1, sr), xa_append_fast(nth(0, sr), pfx), true)
            } else {
                let s1 = if ((xa_list_len(args) == 2) &&
                        al_eq(xa_air_v_op_tag(nth(0, args)), sym("var")) &&
                        (nth(1, args) == vec![sym("imm-i"), 3])) {
                    map_put(sar3_av, xa_air_v_op_arg1(nth(0, args)), d0)
                } else {
                    sar3_av
                };
                xa_air_r2t_insts(insts, al_wrap((i + 1)), n, blocks, nb, cur_b, blkidx, preds_m, def_m, ng1, valtbl, bnd_m, s1, addk_m, and_m, tr_m, subst, tmp, keep_acc, (if al_truthy(&(chg)) { chg } else { sub_chg }))
            }
        } else if (((op == "l.loadx") || (op == "l.storex")) && (addk_m.len() > 0)) {
            let mf = xa_air_r2t_fold_memx(ins, op, args, addk_m);
            if (!mf.is_none()) {
                xa_air_r2t_insts(insts, al_wrap((i + 1)), n, blocks, nb, cur_b, blkidx, preds_m, def_m, ng1, valtbl, bnd_m, sar3_av, addk_m, and_m, tr_m, subst, tmp, cons(mf, (if al_truthy(&(chg)) { acc } else { xa_air_opt_gvn_prefix(insts, 0, i, None) })), true)
            } else {
                xa_air_r2t_insts(insts, al_wrap((i + 1)), n, blocks, nb, cur_b, blkidx, preds_m, def_m, ng1, valtbl, bnd_m, sar3_av, addk_m, and_m, tr_m, subst, tmp, keep_acc, (if al_truthy(&(chg)) { chg } else { sub_chg }))
            }
        } else if (al_truthy(&(one)) && (dty == "b1") && (sar3_av.len() > 0)) {
            let cf = xa_air_r2t_try_cmp_shl3(ins, op, args, ng_def, valtbl, bnd_m, sar3_av);
            if (!cf.is_none()) {
                xa_air_r2t_insts(insts, al_wrap((i + 1)), n, blocks, nb, cur_b, blkidx, preds_m, def_m, ng1, valtbl, bnd_m, sar3_av, addk_m, and_m, tr_m, subst, tmp, cons(cf, (if al_truthy(&(chg)) { acc } else { xa_air_opt_gvn_prefix(insts, 0, i, None) })), true)
            } else {
                xa_air_r2t_insts(insts, al_wrap((i + 1)), n, blocks, nb, cur_b, blkidx, preds_m, def_m, ng1, valtbl, bnd_m, sar3_av, addk_m, and_m, tr_m, subst, tmp, keep_acc, (if al_truthy(&(chg)) { chg } else { sub_chg }))
            }
        } else if (al_truthy(&(one)) &&
            ((op == "l.and") || (op == "l.trunc") || (op == "l.sext") || (op == "l.zext"))) {
            let nr = xa_air_r2t_try_narrow(ins, op, args, dty, ng_def, valtbl, and_m, tr_m);
            if (pairp(nr) && al_eq(head(nr), sym("sub"))) {
                xa_air_r2t_insts(insts, al_wrap((i + 1)), n, blocks, nb, cur_b, blkidx, preds_m, def_m, ng_def, valtbl, bnd_m, sar3_av, addk_m, and_m, tr_m, map_put(subst, d0, vec![sym("var"), tail(nr)]), tmp, (if al_truthy(&(chg)) { acc } else { xa_air_opt_gvn_prefix(insts, 0, i, None) }), true)
            } else if (pairp(nr) && al_eq(head(nr), sym("inst"))) {
                xa_air_r2t_insts(insts, al_wrap((i + 1)), n, blocks, nb, cur_b, blkidx, preds_m, def_m, ng1, valtbl, bnd_m, sar3_av, addk_m, and_m, tr_m, subst, tmp, cons(tail(nr), (if al_truthy(&(chg)) { acc } else { xa_air_opt_gvn_prefix(insts, 0, i, None) })), true)
            } else {
                let and1 = if ((op == "l.and") &&
                        (dty == "i64") &&
                        (xa_list_len(args) == 2) &&
                        al_eq(xa_air_v_op_tag(nth(0, args)), sym("var")) &&
                        al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")) &&
                        al_truthy(&(xa_air_opt_kb_word_p(xa_air_v_op_arg1(nth(1, args)))))) {
                    map_put(and_m, d0, cons(xa_air_v_op_arg1(nth(0, args)), xa_air_v_op_arg1(nth(1, args))))
                } else {
                    and_m
                };
                let tr1 = if ((op == "l.trunc") &&
                        (xa_list_len(args) == 2) &&
                        al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) &&
                        ((xa_air_v_op_type(nth(1, args), valtbl)).to_string() == "i64") &&
                        (xa_air_opt_kb_width(dty) > 0)) {
                    map_put(tr_m, d0, cons(xa_air_opt_kb_width(dty), xa_air_v_op_arg1(nth(1, args))))
                } else {
                    tr_m
                };
                xa_air_r2t_insts(insts, al_wrap((i + 1)), n, blocks, nb, cur_b, blkidx, preds_m, def_m, ng1, valtbl, bnd_m, sar3_av, addk_m, and1, tr1, subst, tmp, keep_acc, (if al_truthy(&(chg)) { chg } else { sub_chg }))
            }
        } else {
            let ak1 = if (al_truthy(&(one)) &&
                    (dty == "i64") &&
                    facts.is_none() &&
                    attrs.is_none() &&
                    ((op == "l.add") || (op == "l.sub")) &&
                    (xa_list_len(args) == 2)) {
                {
                    let a0 = nth(0, args);
                    let a1 = nth(1, args);
                    if (al_eq(xa_air_v_op_tag(a0), sym("var")) &&
                        al_eq(xa_air_v_op_tag(a1), sym("imm-i")) &&
                        al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a1))))) {
                        map_put(addk_m, d0, cons(
                            xa_air_v_op_arg1(a0),
                            (if (op == "l.sub") { (0 - xa_air_v_op_arg1(a1)) } else { xa_air_v_op_arg1(a1) })
                        ))
                    } else if ((op == "l.add") &&
                        al_eq(xa_air_v_op_tag(a1), sym("var")) &&
                        al_eq(xa_air_v_op_tag(a0), sym("imm-i")) &&
                        al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a0))))) {
                        map_put(addk_m, d0, cons(xa_air_v_op_arg1(a1), xa_air_v_op_arg1(a0)))
                    } else {
                        addk_m
                    }
                }
            } else {
                addk_m
            };
            xa_air_r2t_insts(insts, al_wrap((i + 1)), n, blocks, nb, cur_b, blkidx, preds_m, def_m, ng1, valtbl, bnd_m, sar3_av, ak1, and_m, tr_m, subst, tmp, keep_acc, (if al_truthy(&(chg)) { chg } else { sub_chg }))
        }
    }
}

/// Propagates `l.ult x pvec_len` bounds along a single-predecessor `br` true edge into `bnd-m`.
// local
fn xa_air_r2t_edge_bnd(pblk: Val, bnm: Val, def_m: Val, plen_m: Val, bnd_m: Val) -> Val {
    let tm = xa_air_blk_term(pblk);
    if (!((!tm.is_none()) &&
        (xa_air_term_op(tm).to_string() == "br") &&
        (xa_list_len(xa_air_term_args(tm)) >= 3) &&
        al_eq(xa_air_v_op_tag(nth(0, xa_air_term_args(tm))), sym("var")) &&
        al_eq(xa_air_v_op_tag(nth(1, xa_air_term_args(tm))), sym("blk-ref")) &&
        ((xa_air_v_op_arg1(nth(1, xa_air_term_args(tm)))).to_string() == bnm) &&
        (!((xa_air_v_op_arg1(nth(2, xa_air_term_args(tm)))).to_string() == bnm)))) {
        bnd_m
    } else {
        let ci = def_m.get(xa_air_v_op_arg1(nth(0, xa_air_term_args(tm))));
        if ((!ci.is_none()) &&
            (xa_air_opt_licm_opstr(xa_air_inst_op(ci)) == "l.ult") &&
            (xa_list_len(xa_air_inst_args(ci)) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(ci))), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(ci))), sym("var")) &&
            plen_m.contains_key(xa_air_v_op_arg1(nth(1, xa_air_inst_args(ci))))) {
            map_put(bnd_m, xa_air_v_op_arg1(nth(0, xa_air_inst_args(ci))), true)
        } else {
            bnd_m
        }
    }
}

/// RPO walk for `xa-air-opt-r2-tvec-clean-fn` inheriting GC-free state only across single-pred non-loop non-cold edges.
// local
fn xa_air_r2t_rpo(rpo: Val, blocks: Vec<Val>, blkidx: Val, preds_m: Val, inst_tgts: Val, def_m: Val, plen_m: Val, valtbl: Val, ex_m: Val, subst: Val, tmp: i64, edits: Val, chg: Val) -> Val {
    if rpo.is_none() {
        vec![edits, subst, chg]
    } else {
        let b = head(rpo);
        let blk = al_vec_ref(blocks, b);
        let bat = xa_air_blk_attrs(blk);
        let bnm = xa_air_blk_name(blk).to_string();
        let cold_p = al_or(xa_air_v_has_attr_p(bat, "cold"), || xa_air_v_has_attr_p(bat, "pwf-cold"));
        let ps = preds_m.get(b);
        let sp = if ((b > 0) &&
                (!al_truthy(&(cold_p))) &&
                (!(al_truthy(&(xa_air_v_has_attr_p(bat, "handler"))))) &&
                (!(al_truthy(&(xa_air_v_has_attr_p(bat, "loop-header"))))) &&
                (!inst_tgts.contains_key(bnm)) &&
                pairp(ps) &&
                tail(ps).is_none()) {
            head(ps)
        } else {
            -1
        };
        let pst = (if (sp >= 0) { ex_m.get(sp) } else { None });
        let bnd0 = if pst.is_none() {
            HashMap::new()
        } else {
            xa_air_r2t_edge_bnd(al_vec_ref(blocks, sp), bnm, def_m, plen_m, nth(0, pst))
        };
        let ng0 = (if pst.is_none() { HashMap::new() } else { nth(1, pst) });
        let sar0 = (if pst.is_none() { HashMap::new() } else { nth(2, pst) });
        let ak0 = (if pst.is_none() { HashMap::new() } else { nth(3, pst) });
        let and0 = (if pst.is_none() { HashMap::new() } else { nth(4, pst) });
        let tr0 = (if pst.is_none() { HashMap::new() } else { nth(5, pst) });
        if al_truthy(&(cold_p)) {
            xa_air_r2t_rpo(tail(rpo), blocks, blkidx, preds_m, inst_tgts, def_m, plen_m, valtbl, ex_m, subst, tmp, edits, chg)
        } else {
            let iv = xa_air_blk_insts(blk);
            let r = xa_air_r2t_insts(iv, 0, iv.len(), blocks, blocks.len(), b, blkidx, preds_m, def_m, ng0, valtbl, bnd0, sar0, ak0, and0, tr0, subst, tmp, None, None);
            let tm0 = xa_air_blk_term(blk);
            let tm1 = if (tm0.is_none() || ((nth(6, r)).len() == 0)) {
                tm0
            } else {
                xa_air_opt_subst_term(tm0, nth(6, r))
            };
            let bchg = al_or(nth(8, r), || (!(al_eq(tm1, tm0))));
            let ed1 = if al_truthy(&(bchg)) {
                map_put(edits, b, xa_air_mk_blk(b, xa_air_blk_name(blk), xa_air_blk_params(blk), nth(0, r), tm1, bat))
            } else {
                edits
            };
            let ex1 = map_put(ex_m, b, vec![bnd0, nth(1, r), nth(2, r), nth(3, r), nth(4, r), nth(5, r)]);
            xa_air_r2t_rpo(tail(rpo), blocks, blkidx, preds_m, inst_tgts, def_m, plen_m, valtbl, ex1, nth(6, r), nth(7, r), ed1, (if al_truthy(&(chg)) { chg } else { bchg }))
        }
    }
}

/// General-purpose typed-vector / counted-loop AIR-L cleanup: `(x + 8*k) >> 3` folding into `l.loadx`/`l.storex`
/// displacements, `(l.shl narrow 3)` vs `tag0` compare untagging, and redundant width-mask/ext-of-trunc elimination.
pub fn xa_air_opt_r2_tvec_clean_fn(fn_: Val) -> Val {
    if ((!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) ||
        al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(fn_), "ffi-export")))) {
        fn_
    } else {
        let blocks = xa_air_fn_blocks(fn_);
        let nb = blocks.len();
        if (nb == 0) {
            fn_
        } else {
            let blkidx = xa_air_fn_blkidx(fn_);
            let valtbl = xa_air_fn_valtbl(fn_);
            let pri = if (nb == 1) {
                vec![HashMap::new(), vec![0], map_put(HashMap::new(), 0, 0)]
            } else {
                xa_air_opt_blks_pri(blocks, blkidx)
            };
            let ps = xa_air_r2t_prescan(blocks, 0, nb, valtbl, HashMap::new(), HashMap::new());
            let inst_tgts = xa_air_dbp_inst_tgts_blks(blocks, 0, nb, HashMap::new());
            let r = xa_air_r2t_rpo(nth(1, pri), blocks, blkidx, nth(0, pri), inst_tgts, head(ps), tail(ps), valtbl, HashMap::new(), HashMap::new(), 0, HashMap::new(), None);
            if (!(al_truthy(&(nth(2, r))))) {
                fn_
            } else {
                let sm = nth(1, r);
                if ((sm.len() > 0) && (!(al_truthy(&(xa_air_r2u_facts_clean_p(fn_, blocks, sm)))))) {
                    fn_
                } else {
                    let b0 = xa_air_opt_h_merge_blks(blocks, 0, nb, nth(0, r), None);
                    let b1 = (if (sm.len() == 0) { b0 } else { xa_air_opt_apply_subst_blks(b0, 0, nb, sm, None) });
                    xa_air_opt_dce_fn(xa_air_opt_rebuild_fn_bi(fn_, b1, blkidx))
                }
            }
        }
    }
}

/// Build a valid verified AIR-L 2-load window fixture whose `b3` has a backedge from `b4` (`lh-attr` toggles `loop-header`).
// local
fn xa_air_opt_r2_st_l2_src(lh_attr: String) -> Val {
    concat("(air-module r2_l2_back\n", "  (func l2_back ((m val ((kind u8-vec))) (x i64) (lim i64)) -> (i64) (attrs (effects read trap div noreturn) loop-opt)\n", "    (block entry ((m val ((kind u8-vec))) (x i64) (lim i64))\n", "      (= (ln i64) (l.load (type i64) m (i 3)))\n", "      (= (c1 b1) (l.ult x ln)) (br c1 (b2 x) (trapb)))\n", "    (block b2 ((p1 i64))\n", "      (= (ld1 i8) (l.loadx (type i8) m p1 (i 1) (i 11)))\n", "      (= (ex1 i64) (l.zext (type i64) ld1))\n", "      (= (x2 i64) (l.add x (i 1))) (= (c2 b1) (l.ult x2 ln)) (br c2 (b3 x2) (trapb)))\n", "    (block b3 ((p2 i64)) ", lh_attr, "\n", "      (= (ld2 i8) (l.loadx (type i8) m p2 (i 1) (i 11)))\n", "      (= (ex2 i64) (l.zext (type i64) ld2))\n", "      (= (sum i64) (l.add ex1 ex2)) (= (done b1) (l.ge sum lim)) (br done (exit sum) (b4)))\n", "    (block b4 () (= (nx i64) (l.and ex2 (i 7))) (jump (b3 nx)))\n", "    (block exit ((res i64)) (ret res))\n", "    (block trapb () (attrs cold) (trap (sym bounds)))))\n")
}

/// Check that `xa-air-opt-r1-load2-win-fn` rejects a `b3` with a backedge and keeps `xa-air-verify-mod` clean.
// local
fn xa_air_opt_r2_st_l2_ok_p(lh_attr: String) -> Val {
    let p = xa_air_parse_str(xa_air_opt_r2_st_l2_src(lh_attr));
    let m0 = (if al_truthy(&(xa_air_err_p(p))) { None } else { tail(p) });
    let v0 = (if m0.is_none() { None } else { xa_air_verify_mod(m0) });
    let f0 = (if m0.is_none() { None } else { head(xa_air_mod_funcs(m0)) });
    let f1 = (if f0.is_none() { None } else { xa_air_opt_r1_load2_win_fn(f0) });
    let v1 = if f1.is_none() {
        None
    } else {
        xa_air_verify_mod(xa_air_mk_mod("r2_l2_back", None, vec![f1], None))
    };
    (
        (!v0.is_none()) &&
        (
            (!head(v0).is_none()) &&
            (
                (!v1.is_none()) &&
                ((!head(v1).is_none()) && (xa_air_fn_blocks(f1).len() == xa_air_fn_blocks(f0).len()))
            )
        )
    )
}

/// Check that `xa-air-opt-r3-sink-dom-fn` preserves leading `h.refine` pinned-op prefix when sinking into a block.
// local
fn xa_air_opt_r2_st_r3sd_ok_p() -> Val {
    let s = concat("(air-module r2_r3sd_pin\n", "  (func sink_pin ((v val) (x i64) (c b1)) -> (i64) (attrs (effects read) loop-opt)\n", "    (block entry ((v val) (x i64) (c b1))\n", "      (= (k i64) (l.add x (i 7))) (br c (hot) (cold)))\n", "    (block hot ()\n", "      (= (vr val) (h.refine v (fact (kind vec))))\n", "      (= (ln i64) (l.load (type i64) vr (i 3)))\n", "      (= (res i64) (l.add ln k)) (ret res))\n", "    (block cold () (ret (i 0)))))\n");
    let p = xa_air_parse_str(s);
    let m0 = (if al_truthy(&(xa_air_err_p(p))) { None } else { tail(p) });
    let v0 = (if m0.is_none() { None } else { xa_air_verify_mod(m0) });
    let f0 = (if m0.is_none() { None } else { head(xa_air_mod_funcs(m0)) });
    let f1 = (if f0.is_none() { None } else { xa_air_opt_r3_sink_dom_fn(f0) });
    let v1 = if f1.is_none() {
        None
    } else {
        xa_air_verify_mod(xa_air_mk_mod("r2_r3sd_pin", None, vec![f1], None))
    };
    ((!v0.is_none()) && ((!head(v0).is_none()) && ((!v1.is_none()) && (!head(v1).is_none()))))
}

/// Soundness regressions: SROA `l.shr` 60/61/63, R1-H `load2-win` backedge guard, R3 `sink-dom`,
/// cold-sink, `uiv2`, and PWF store-chain pinned `h.refine` leading-prefix preservation.
pub fn xa_air_opt_r2_selftest() -> Val {
    let sroa_u_ok = (
        (xa_air_sroa_pow2(59, 1) == 576460752303423488) &&
        (
            (xa_air_sroa_pow2(60, 1) == 1152921504606846976) &&
            (
                (xa_air_sroa_pow2(61, 1) == 2305843009213693952) &&
                (
                    (xa_air_sroa_fold_i64(
                        "l.shr",
                        vec![vec![sym("imm-i"), 1152921504606846975], vec![sym("imm-i"), 59]],
                        HashMap::new()
                    ) == 1) &&
                    (
                        (xa_air_sroa_fold_i64("l.shr", vec![vec![sym("imm-i"), 104], vec![sym("imm-i"), 60]], HashMap::new()) == 0) &&
                        (
                            (xa_air_sroa_fold_i64(
                                "l.shr",
                                vec![vec![sym("imm-i"), 1152921504606846975], vec![sym("imm-i"), 60]],
                                HashMap::new()
                            ) == 0) &&
                            (
                                (xa_air_sroa_fold_i64(
                                    "l.shr",
                                    vec![vec![sym("imm-i"), 1152921504606846975], vec![sym("imm-i"), 61]],
                                    HashMap::new()
                                ) == 0) &&
                                (xa_air_sroa_fold_i64(
                                    "l.shr",
                                    vec![vec![sym("imm-i"), 1152921504606846975], vec![sym("imm-i"), 63]],
                                    HashMap::new()
                                ) == 0)
                            )
                        )
                    )
                )
            )
        )
    );
    let s_sr = concat("(air-module r2_sroa_shr\n", "  (func sroa_shr61 ((x val)) -> (i64) (attrs (effects read alloc) loop-opt)\n", "    (block entry ((x val))\n", "      (= (v val) (h.vec.new x))\n", "      (= (hdr i64) (l.load (type i64) v (i -5)))\n", "      (= (q60 i64) (l.shr hdr (i 60))) (= (q61 i64) (l.shr hdr (i 61)))\n", "      (= (c0 b1) (l.eq q60 (i 0))) (br c0 (ok) (bad)))\n", "    (block ok () (ret q61))\n", "    (block bad () (ret (i 99)))))\n");
    let p_sr = xa_air_parse_str(s_sr);
    let m_sr = (if al_truthy(&(xa_air_err_p(p_sr))) { None } else { tail(p_sr) });
    let f_sr = (if m_sr.is_none() { None } else { xa_air_opt_sroa_fn(head(xa_air_mod_funcs(m_sr))) });
    let v_sr = if f_sr.is_none() {
        None
    } else {
        xa_air_verify_mod(xa_air_mk_mod("r2_sroa_shr", None, vec![f_sr], None))
    };
    let sroa_ok = (if al_truthy(&(sroa_u_ok)) { ((!v_sr.is_none()) && (!head(v_sr).is_none())) } else { None });
    let l2_lh_ok = xa_air_opt_r2_st_l2_ok_p("(attrs loop-header)");
    let l2_be_ok = xa_air_opt_r2_st_l2_ok_p("");
    let sd_pin_ok = xa_air_opt_r2_st_r3sd_ok_p();
    let cs_pin_ok = xa_air_r1_st_cs_pin_ok_p();
    let u2_pin_ok = xa_air_r1_st_uiv2_pin_ok_p();
    let pwf_pin_ok = xa_air_r1_st_pwf_pin_ok_p();
    xa_air_opt_licm_st_fails(
        vec![
            xa_air_opt_licm_st_check(sroa_ok, "sroa-shr60-shr61-no-wrap-div0"),
            xa_air_opt_licm_st_check(l2_lh_ok, "r1-l2-reject-loop-header-b3"),
            xa_air_opt_licm_st_check(l2_be_ok, "r1-l2-reject-unmarked-backedge-b3"),
            xa_air_opt_licm_st_check(sd_pin_ok, "r3-sink-dom-after-pinned-refine"),
            xa_air_opt_licm_st_check(cs_pin_ok, "cold-sink-after-pinned-refine"),
            xa_air_opt_licm_st_check(u2_pin_ok, "uiv2-after-pinned-refine"),
            xa_air_opt_licm_st_check(pwf_pin_ok, "pwf-chain-reject-pinned-refine")
        ],
        None
    )
}

/// Self-test guards for R2 typed-vec trunc width check and R3 dom-NCA sinking past pinned `h.refine` prefixes.
pub fn xa_air_opt_r2_st_guards_p() -> Val {
    let s1 = "(air-module r2_trm (func f ((x i8)) -> (i64) (attrs loop-opt) (block entry ((x i8)) (= (a i32) (l.zext (type i32) x)) (= (b i8) (l.trunc (type i8) a)) (= (c i64) (l.zext (type i64) b)) (ret c))))";
    let p1 = xa_air_parse_str(s1);
    let f1 = if al_truthy(&(xa_air_err_p(p1))) {
        None
    } else {
        xa_air_opt_r2_tvec_clean_fn(head(xa_air_mod_funcs(tail(p1))))
    };
    let v1 = if f1.is_none() {
        None
    } else {
        xa_air_verify_mod(xa_air_mk_mod("r2_trm", None, vec![f1], None))
    };
    let s2 = concat("(air-module r3_ref (func f ((c b1) (p val) (k i64)) -> (i64) (attrs loop-opt) ", "(block entry ((c b1) (p val) (k i64)) (= (s i64) (l.select c (i 8) (i 0))) (= (g b1) (l.eq k (i 0))) (br g t_blk f_blk)) ", "(block t_blk () (= (pr val) (h.refine p (fact fix))) (= (pb i64) (l.val.bits pr)) (= (r i64) (l.add pb s)) (ret r)) ", "(block f_blk () (ret (i 0)))))");
    let p2 = xa_air_parse_str(s2);
    let f2 = if al_truthy(&(xa_air_err_p(p2))) {
        None
    } else {
        xa_air_opt_r3_sink_dom_fn(head(xa_air_mod_funcs(tail(p2))))
    };
    let v2 = if f2.is_none() {
        None
    } else {
        xa_air_verify_mod(xa_air_mk_mod("r3_ref", None, vec![f2], None))
    };
    ((!v1.is_none()) && ((!head(v1).is_none()) && ((!v2.is_none()) && (!head(v2).is_none()))))
}

/// If `av` is defined by `(l.fix.word (var w))` in a block dominating `b`, return `w`, else nil.
pub fn xa_air_uiv2_fixword_src(av: Val, b: i64, valtbl: Val, blocks: Val, idom: Val) -> Val {
    let st = xa_air_opt_licm_site(av, valtbl, blocks);
    if (st.is_none() ||
        (nth(1, st)).is_none() ||
        (!(al_truthy(&(xa_air_v_dom_p(nth(0, st), b, idom)))))) {
        None
    } else {
        let ins = nth(1, st);
        let as_ = xa_air_inst_args(ins);
        if ((xa_air_opt_licm_opstr(xa_air_inst_op(ins)) == "l.fix.word") &&
            pairp(as_) &&
            tail(as_).is_none() &&
            al_eq(xa_air_v_op_tag(head(as_)), sym("var"))) {
            xa_air_v_op_arg1(head(as_))
        } else {
            None
        }
    }
}

/// Find an existing `(= (dn i64) (l.sar (var bn) (i 3)))` in instruction vector `iv[i..n)`, else nil.
pub fn xa_air_uiv2_find_sar3(iv: Vec<Val>, i: i64, n: i64, bn: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(iv, i);
        let as_ = xa_air_inst_args(ins);
        let ds = xa_air_inst_dsts(ins);
        if ((xa_air_opt_licm_opstr(xa_air_inst_op(ins)) == "l.sar") &&
            pairp(ds) &&
            pairp(as_) &&
            pairp(tail(as_)) &&
            al_eq(xa_air_v_op_tag(head(as_)), sym("var")) &&
            (xa_air_v_op_arg1(head(as_)) == bn) &&
            al_eq(xa_air_v_op_tag(head(tail(as_))), sym("imm-i")) &&
            (xa_air_v_op_arg1(head(tail(as_))) == 3)) {
            xa_air_v_dst_name(head(ds))
        } else {
            xa_air_uiv2_find_sar3(iv, al_wrap((i + 1)), n, bn)
        }
    }
}

/// True when `blk` is a bare `(trap (sym int))` block with zero params and zero instructions.
// local
fn xa_air_r2u64_trap_int_blk_p(blk: Val) -> Val {
    let tm = xa_air_blk_term(blk);
    if xa_air_blk_params(blk).is_none() {
        if (xa_air_blk_insts(blk).len() == 0) {
            if (!tm.is_none()) {
                if (xa_air_term_op(tm).to_string() == "trap") {
                    {
                        let as_ = xa_air_term_args(tm);
                        (
                            pairp(as_) &&
                            (
                                tail(as_).is_none() &&
                                (
                                    al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) &&
                                    (xa_air_v_op_arg1(head(as_)).to_string() == "int")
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
}

/// Matches `((v_tag i64) (v_ov b1)) = (l.mul.ovf (var x) (i 8))` (either arg order, clean attrs/facts).
// local
fn xa_air_r2u64_match_mul8(ins: Val) -> Val {
    let ds = xa_air_inst_dsts(ins);
    let as_ = xa_air_inst_args(ins);
    if (!((xa_air_opt_licm_opstr(xa_air_inst_op(ins)) == "l.mul.ovf") &&
        xa_air_inst_attrs(ins).is_none() &&
        xa_air_inst_facts(ins).is_none() &&
        pairp(ds) &&
        pairp(tail(ds)) &&
        tail(tail(ds)).is_none() &&
        ((xa_air_v_dst_type(nth(0, ds))).to_string() == "i64") &&
        ((xa_air_v_dst_type(nth(1, ds))).to_string() == "b1") &&
        (xa_list_len(as_) == 2))) {
        None
    } else if (al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) && (nth(1, as_) == vec![sym("imm-i"), 8])) {
        vec![xa_air_v_dst_name(nth(0, ds)), xa_air_v_dst_name(nth(1, ds)), xa_air_v_op_arg1(nth(0, as_))]
    } else if (al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) && (nth(0, as_) == vec![sym("imm-i"), 8])) {
        vec![xa_air_v_dst_name(nth(0, ds)), xa_air_v_dst_name(nth(1, ds)), xa_air_v_op_arg1(nth(1, as_))]
    } else {
        None
    }
}

/// Matches `(d i64) = (l.loadx/l.load (type i64) (var vec) ...)` with clean attrs, returning `(d . vec)`.
// local
fn xa_air_r2u64_match_i64ld(ins: Val) -> Val {
    let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    let ds = xa_air_inst_dsts(ins);
    let as_ = xa_air_inst_args(ins);
    if (((op == "l.loadx") || (op == "l.load")) &&
        xa_air_inst_attrs(ins).is_none() &&
        pairp(ds) &&
        tail(ds).is_none() &&
        (xa_air_v_dst_type(head(ds)).to_string() == "i64") &&
        pairp(as_) &&
        pairp(tail(as_)) &&
        al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
        ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "i64") &&
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))) {
        cons(xa_air_v_dst_name(head(ds)), xa_air_v_op_arg1(nth(1, as_)))
    } else {
        None
    }
}

/// Counts `(var vn)` occurrences in operand list `args`.
// local
fn xa_air_r2u64_occ(args: Val, vn: Val, n: i64) -> i64 {
    if args.is_none() {
        n
    } else if (al_eq(xa_air_v_op_tag(head(args)), sym("var")) && (xa_air_v_op_arg1(head(args)) == vn)) {
        xa_air_r2u64_occ(tail(args), vn, al_wrap((n + 1)))
    } else {
        xa_air_r2u64_occ(tail(args), vn, n)
    }
}

/// Returns the 0-based index of `(var vn)` in operand list `args`, or -1 if absent.
// local
fn xa_air_r2u64_find_slot(args: Val, vn: Val, idx: i64) -> i64 {
    if args.is_none() {
        -1
    } else if (al_eq(xa_air_v_op_tag(head(args)), sym("var")) && (xa_air_v_op_arg1(head(args)) == vn)) {
        idx
    } else {
        xa_air_r2u64_find_slot(tail(args), vn, al_wrap((idx + 1)))
    }
}

/// True for strictly non-trapping, non-writing, non-calling AIR-L ops allowed along trap-int paths.
pub fn xa_air_r2u64_pure_op_p(op: Val) -> Val {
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
                                            (op == "l.neg") ||
                                            (
                                                (op == "l.not") ||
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
                                                                                        (
                                                                                            (op == "l.select") ||
                                                                                            (
                                                                                                (op == "l.copy") ||
                                                                                                (
                                                                                                    (op == "l.val.bits") ||
                                                                                                    (
                                                                                                        (op == "l.fix.word") ||
                                                                                                        (
                                                                                                            (op == "l.sext") ||
                                                                                                            (
                                                                                                                (op == "l.zext") ||
                                                                                                                (
                                                                                                                    (op == "l.trunc") ||
                                                                                                                    ((op == "h.const") || ((op == "l.load") || ((op == "l.loadx") || (op == "l.mul.ovf"))))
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
    )
}

/// True for pure non-load ops allowed inside a cold `rt_b_i64_vec_ref` block before/after the call.
// local
fn xa_air_r2u64_cold_aux_p(op: Val) -> Val {
    (
        (op == "l.add") ||
        (
            (op == "l.sub") ||
            (
                (op == "l.shl") ||
                (
                    (op == "l.sar") ||
                    (
                        (op == "l.and") ||
                        (
                            (op == "l.or") ||
                            ((op == "l.val.bits") || ((op == "l.fix.word") || ((op == "l.copy") || (op == "h.const"))))
                        )
                    )
                )
            )
        )
    )
}

/// Matches fast block `((v_fix val) = (l.fix.word v_tag))` + `(jump (join_blk args...))`.
// local
fn xa_air_r2u64_fast_fixw(blk: Val, v_tag: Val) -> Val {
    let iv = xa_air_blk_insts(blk);
    let tm = xa_air_blk_term(blk);
    if (!(xa_air_blk_params(blk).is_none() &&
        (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))))) &&
        (iv.len() == 1) &&
        (!tm.is_none()) &&
        (xa_air_term_op(tm).to_string() == "jump") &&
        pairp(xa_air_term_args(tm)) &&
        al_eq(xa_air_v_op_tag(head(xa_air_term_args(tm))), sym("blk-ref")))) {
        None
    } else {
        let ins = iv[0];
        let ds = xa_air_inst_dsts(ins);
        let as_ = xa_air_inst_args(ins);
        let bref = head(xa_air_term_args(tm));
        if ((xa_air_opt_licm_opstr(xa_air_inst_op(ins)) == "l.fix.word") &&
            pairp(ds) &&
            tail(ds).is_none() &&
            (xa_air_v_dst_type(head(ds)).to_string() == "val") &&
            pairp(as_) &&
            tail(as_).is_none() &&
            al_eq(xa_air_v_op_tag(head(as_)), sym("var")) &&
            (xa_air_v_op_arg1(head(as_)) == v_tag)) {
            vec![xa_air_v_dst_name(head(ds)), xa_air_v_op_arg1(bref).to_string(), xa_air_v_op_arg2(bref)]
        } else {
            None
        }
    }
}

/// Scans cold block instructions verifying only aux ops + one `(call.rt rt_b_i64_vec_ref vec-v idx)`.
// local
fn xa_air_r2u64_cold_scan(iv: Vec<Val>, i: i64, n: i64, vec_v: Val, found: Val) -> Val {
    if (i >= n) {
        found
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
        let ds = xa_air_inst_dsts(ins);
        let as_ = xa_air_inst_args(ins);
        if (found.is_none() &&
            (op == "call.rt") &&
            pairp(ds) &&
            tail(ds).is_none() &&
            (xa_air_v_dst_type(head(ds)).to_string() == "val") &&
            (xa_list_len(as_) == 3) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-sym")) &&
            ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "rt_b_i64_vec_ref") &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == vec_v)) {
            xa_air_r2u64_cold_scan(iv, al_wrap((i + 1)), n, vec_v, cons(xa_air_v_dst_name(head(ds)), i))
        } else if al_truthy(&(xa_air_r2u64_cold_aux_p(op))) {
            xa_air_r2u64_cold_scan(iv, al_wrap((i + 1)), n, vec_v, found)
        } else {
            None
        }
    }
}

/// Matches cold block calling `rt_b_i64_vec_ref` on `vec-v` and jumping to `join-nm`.
// local
fn xa_air_r2u64_cold_ref(blk: Val, vec_v: Val, join_nm: Val) -> Val {
    let bat = xa_air_blk_attrs(blk);
    let tm = xa_air_blk_term(blk);
    if (!(xa_air_blk_params(blk).is_none() &&
        al_truthy(&(xa_air_v_has_attr_p(bat, "cold"))) &&
        (!(al_truthy(&(xa_air_v_has_attr_p(bat, "handler"))))) &&
        (!tm.is_none()) &&
        (xa_air_term_op(tm).to_string() == "jump") &&
        pairp(xa_air_term_args(tm)) &&
        al_eq(xa_air_v_op_tag(head(xa_air_term_args(tm))), sym("blk-ref")) &&
        (xa_air_v_op_arg1(head(xa_air_term_args(tm))).to_string() == join_nm))) {
        None
    } else {
        let iv = xa_air_blk_insts(blk);
        let sc = xa_air_r2u64_cold_scan(iv, 0, iv.len(), vec_v, None);
        if sc.is_none() {
            None
        } else {
            vec![head(sc), tail(sc), xa_air_v_op_arg2(head(xa_air_term_args(tm)))]
        }
    }
}

/// Collects all `i64` loads `(d . vec)` in `iv[i..n)` into `ld-m`.
// local
fn xa_air_r2u64_blk_lds(iv: Vec<Val>, i: i64, n: i64, ld_m: Val) -> Val {
    if (i >= n) {
        ld_m
    } else {
        let m = xa_air_r2u64_match_i64ld(al_vec_ref(iv, i));
        xa_air_r2u64_blk_lds(iv, al_wrap((i + 1)), n, (if m.is_none() { ld_m } else { map_put(ld_m, head(m), tail(m)) }))
    }
}

/// Finds `(v_tag v_ov v_raw)` for `ov-v` in `iv[i..n)`.
// local
fn xa_air_r2u64_find_mul8(iv: Vec<Val>, i: i64, n: i64, ov_v: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let m = xa_air_r2u64_match_mul8(al_vec_ref(iv, i));
        if ((!m.is_none()) && (nth(1, m) == ov_v)) {
            m
        } else {
            xa_air_r2u64_find_mul8(iv, al_wrap((i + 1)), n, ov_v)
        }
    }
}

/// Matches an `i64-vec-ref` overflow join diamond rooted at block `b`.
// local
fn xa_air_r2u64_match_diamond(blocks: Vec<Val>, b: i64, blkidx: Val, inst_tgts: Val, fact_m: Val) -> Val {
    let blk = al_vec_ref(blocks, b);
    let tm = xa_air_blk_term(blk);
    let tas = (if tm.is_none() { None } else { xa_air_term_args(tm) });
    if (!((!tm.is_none()) &&
        (xa_air_term_op(tm).to_string() == "br") &&
        (xa_list_len(tas) == 3) &&
        al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) &&
        al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) &&
        (xa_air_v_op_arg2(nth(1, tas))).is_none() &&
        al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")) &&
        (xa_air_v_op_arg2(nth(2, tas))).is_none())) {
        None
    } else {
        let iv = xa_air_blk_insts(blk);
        let ni = iv.len();
        let m8 = xa_air_r2u64_find_mul8(iv, 0, ni, xa_air_v_op_arg1(nth(0, tas)));
        let vec_v = if m8.is_none() {
            None
        } else {
            (xa_air_r2u64_blk_lds(iv, 0, ni, HashMap::new())).get(nth(2, m8))
        };
        let cb = (if vec_v.is_none() { None } else { blkidx.get((xa_air_v_op_arg1(nth(1, tas))).to_string()) });
        let fb = (if vec_v.is_none() { None } else { blkidx.get((xa_air_v_op_arg1(nth(2, tas))).to_string()) });
        let fw = if (al_truthy(&(vec_v)) &&
                al_truthy(&(cb)) &&
                al_truthy(&(fb)) &&
                (!(cb == fb)) &&
                (!(cb == b)) &&
                (!(fb == b))) {
            xa_air_r2u64_fast_fixw(al_vec_ref(blocks, fb), nth(0, m8))
        } else {
            None
        };
        let jnm = (if fw.is_none() { None } else { nth(1, fw) });
        let cr = if (jnm.is_none() || inst_tgts.contains_key(jnm)) {
            None
        } else {
            xa_air_r2u64_cold_ref(al_vec_ref(blocks, cb), vec_v, jnm)
        };
        let jb = (if cr.is_none() { None } else { blkidx.get(jnm) });
        if jb.is_none() {
            None
        } else {
            let jblk = al_vec_ref(blocks, jb);
            let jps = xa_air_blk_params(jblk);
            let slot = xa_air_r2u64_find_slot(nth(2, fw), nth(0, fw), 0);
            let cslot = xa_air_r2u64_find_slot(nth(2, cr), nth(0, cr), 0);
            if ((slot < 0) ||
                (!(slot == cslot)) ||
                al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(jblk), "handler"))) ||
                (xa_air_r2u64_occ(nth(2, fw), nth(0, fw), 0) > 1) ||
                (xa_air_r2u64_occ(nth(2, cr), nth(0, cr), 0) > 1) ||
                (xa_air_r2u64_occ(nth(2, fw), nth(0, m8), 0) > 0) ||
                (slot >= xa_list_len(jps)) ||
                (!((xa_air_v_param_type(nth(slot, jps))).to_string() == "val")) ||
                fact_m.contains_key(xa_air_v_param_name(nth(slot, jps)))) {
                None
            } else {
                vec![
                    b,
                    fb,
                    cb,
                    jb,
                    slot,
                    nth(2, m8),
                    nth(0, m8),
                    nth(1, m8),
                    nth(0, fw),
                    nth(0, cr),
                    nth(2, fw),
                    nth(2, cr),
                    nth(1, cr)
                ]
            }
        }
    }
}

/// Propagates non-fixnum (`tag != 0`) taint across one block `iv[i..n)` for `xa-air-r2u64-must-trap-int`.
// local
fn xa_air_r2u64_mti_insts(iv: Vec<Val>, i: i64, n: i64, nfv: Val, nfi: Val, nzt: Val, fb1: Val, tb1: Val) -> Val {
    if (i >= n) {
        vec![nfv, nfi, nzt, fb1, tb1]
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
        let ds = xa_air_inst_dsts(ins);
        let as_ = xa_air_inst_args(ins);
        let one = (pairp(ds) && tail(ds).is_none());
        let d0 = (if al_truthy(&(one)) { xa_air_v_dst_name(head(ds)) } else { None });
        if (!al_truthy(&(xa_air_r2u64_pure_op_p(op)))) {
            None
        } else if (al_truthy(&(one)) &&
            (op == "l.val.bits") &&
            pairp(as_) &&
            al_eq(xa_air_v_op_tag(head(as_)), sym("var")) &&
            nfv.contains_key(xa_air_v_op_arg1(head(as_)))) {
            xa_air_r2u64_mti_insts(iv, al_wrap((i + 1)), n, nfv, map_put(nfi, d0, true), nzt, fb1, tb1)
        } else if (al_truthy(&(one)) &&
            (op == "l.or") &&
            (xa_list_len(as_) == 2) &&
            ((al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                    nfi.contains_key(xa_air_v_op_arg1(nth(0, as_)))) ||
                (al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
                    nfi.contains_key(xa_air_v_op_arg1(nth(1, as_)))))) {
            xa_air_r2u64_mti_insts(iv, al_wrap((i + 1)), n, nfv, map_put(nfi, d0, true), nzt, fb1, tb1)
        } else if (al_truthy(&(one)) &&
            (op == "l.and") &&
            (xa_list_len(as_) == 2) &&
            ((al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                    nfi.contains_key(xa_air_v_op_arg1(nth(0, as_))) &&
                    (nth(1, as_) == vec![sym("imm-i"), 7])) ||
                (al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
                    nfi.contains_key(xa_air_v_op_arg1(nth(1, as_))) &&
                    (nth(0, as_) == vec![sym("imm-i"), 7])))) {
            xa_air_r2u64_mti_insts(iv, al_wrap((i + 1)), n, nfv, nfi, map_put(nzt, d0, true), fb1, tb1)
        } else if (al_truthy(&(one)) &&
            ((op == "l.eq") || (op == "l.ne")) &&
            (xa_list_len(as_) == 2) &&
            ((al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                    nzt.contains_key(xa_air_v_op_arg1(nth(0, as_))) &&
                    (nth(1, as_) == vec![sym("imm-i"), 0])) ||
                (al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
                    nzt.contains_key(xa_air_v_op_arg1(nth(1, as_))) &&
                    (nth(0, as_) == vec![sym("imm-i"), 0])))) {
            xa_air_r2u64_mti_insts(iv, al_wrap((i + 1)), n, nfv, nfi, nzt, (if (op == "l.eq") { map_put(fb1, d0, true) } else { fb1 }), (if (op == "l.ne") { map_put(tb1, d0, true) } else { tb1 }))
        } else if (al_truthy(&(one)) &&
            (op == "l.select") &&
            (xa_list_len(as_) == 3) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            nfv.contains_key(xa_air_v_op_arg1(nth(1, as_))) &&
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var")) &&
            nfv.contains_key(xa_air_v_op_arg1(nth(2, as_)))) {
            xa_air_r2u64_mti_insts(iv, al_wrap((i + 1)), n, map_put(nfv, d0, true), nfi, nzt, fb1, tb1)
        } else if (al_truthy(&(one)) &&
            (op == "l.copy") &&
            pairp(as_) &&
            al_eq(xa_air_v_op_tag(head(as_)), sym("var"))) {
            let s = xa_air_v_op_arg1(head(as_));
            xa_air_r2u64_mti_insts(iv, al_wrap((i + 1)), n, (if nfv.contains_key(s) { map_put(nfv, d0, true) } else { nfv }), (if nfi.contains_key(s) { map_put(nfi, d0, true) } else { nfi }), nzt, fb1, tb1)
        } else {
            xa_air_r2u64_mti_insts(iv, al_wrap((i + 1)), n, nfv, nfi, nzt, fb1, tb1)
        }
    }
}

/// Propagates `nf-val` across a `blk-ref` edge into target block parameters.
// local
fn xa_air_r2u64_mti_edge_nf(targs: Val, bps: Val, nfv: Val) -> Val {
    if (targs.is_none() || bps.is_none()) {
        nfv
    } else {
        let add = (
            al_eq(xa_air_v_op_tag(head(targs)), sym("var")) &&
            nfv.contains_key(xa_air_v_op_arg1(head(targs)))
        );
        xa_air_r2u64_mti_edge_nf(tail(targs), tail(bps), (if al_truthy(&(add)) { map_put(nfv, xa_air_v_param_name(head(bps)), true) } else { nfv }))
    }
}

/// Tail-recursive worklist verifier proving every path from `wl` inevitably reaches `(trap (sym int))`.
// local
fn xa_air_r2u64_must_trap_int(wl: Val, blocks: Vec<Val>, blkidx: Val, trap_nm: Val, fuel: i64) -> Val {
    if wl.is_none() {
        trap_nm
    } else if (fuel <= 0) {
        None
    } else {
        let it = head(wl);
        let rest = tail(wl);
        let bid = nth(0, it);
        let path = nth(4, it);
        let blk = al_vec_ref(blocks, bid);
        if path.contains_key(bid) {
            None
        } else if al_truthy(&(xa_air_r2u64_trap_int_blk_p(blk))) {
            xa_air_r2u64_must_trap_int(rest, blocks, blkidx, xa_air_blk_name(blk).to_string(), al_wrap((fuel - 1)))
        } else {
            let st = xa_air_r2u64_mti_insts(xa_air_blk_insts(blk), 0, xa_air_blk_insts(blk).len(), nth(1, it), nth(2, it), nth(3, it), HashMap::new(), HashMap::new());
            if st.is_none() {
                None
            } else {
                let nfv1 = nth(0, st);
                let nfi1 = nth(1, st);
                let nzt1 = nth(2, st);
                let fb1 = nth(3, st);
                let tb1 = nth(4, st);
                let path1 = map_put(path, bid, true);
                let tm = xa_air_blk_term(blk);
                let top = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
                let tas = (if tm.is_none() { None } else { xa_air_term_args(tm) });
                if ((top == "jump") && pairp(tas) && al_eq(xa_air_v_op_tag(head(tas)), sym("blk-ref"))) {
                    let tid = blkidx.get(xa_air_v_op_arg1(head(tas)).to_string());
                    if tid.is_none() {
                        None
                    } else {
                        xa_air_r2u64_must_trap_int(cons(
                            vec![
                                tid,
                                xa_air_r2u64_mti_edge_nf(xa_air_v_op_arg2(head(tas)), xa_air_blk_params(al_vec_ref(blocks, tid)), nfv1),
                                nfi1,
                                nzt1,
                                path1
                            ],
                            rest
                        ), blocks, blkidx, trap_nm, al_wrap((fuel - 1)))
                    }
                } else if ((top == "br") &&
                    (xa_list_len(tas) == 3) &&
                    al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) &&
                    al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref"))) {
                    let cv = if al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) {
                        xa_air_v_op_arg1(nth(0, tas))
                    } else {
                        ""
                    };
                    let tid = blkidx.get((xa_air_v_op_arg1(nth(1, tas))).to_string());
                    let fid = blkidx.get((xa_air_v_op_arg1(nth(2, tas))).to_string());
                    if (tid.is_none() || fid.is_none()) {
                        None
                    } else {
                        let wl1 = if tb1.contains_key(cv) {
                            rest
                        } else {
                            cons(
                                vec![
                                    fid,
                                    xa_air_r2u64_mti_edge_nf(xa_air_v_op_arg2(nth(2, tas)), xa_air_blk_params(al_vec_ref(blocks, fid)), nfv1),
                                    nfi1,
                                    nzt1,
                                    path1
                                ],
                                rest
                            )
                        };
                        let wl2 = if fb1.contains_key(cv) {
                            wl1
                        } else {
                            cons(
                                vec![
                                    tid,
                                    xa_air_r2u64_mti_edge_nf(xa_air_v_op_arg2(nth(1, tas)), xa_air_blk_params(al_vec_ref(blocks, tid)), nfv1),
                                    nfi1,
                                    nzt1,
                                    path1
                                ],
                                wl1
                            )
                        };
                        xa_air_r2u64_must_trap_int(wl2, blocks, blkidx, trap_nm, al_wrap((fuel - 1)))
                    }
                } else {
                    None
                }
            }
        }
    }
}

/// Sub-pass 1 reverse-RPO loop redirecting proven-trapping `i64-vec-ref` overflow edges to `(trap int)`.
// local
fn xa_air_r2u64_tf_loop(rev_rpo: Val, blocks: Vec<Val>, blkidx: Val, inst_tgts: Val, fact_m: Val, chg: Val) -> Val {
    if rev_rpo.is_none() {
        cons(blocks, chg)
    } else {
        let b = head(rev_rpo);
        let dm = xa_air_r2u64_match_diamond(blocks, b, blkidx, inst_tgts, fact_m);
        let tnm = if dm.is_none() {
            None
        } else {
            {
                let pnm = xa_air_v_param_name(nth(nth(4, dm), xa_air_blk_params(al_vec_ref(blocks, nth(3, dm)))));
                xa_air_r2u64_must_trap_int(vec![vec![nth(3, dm), map_put(HashMap::new(), pnm, true), HashMap::new(), HashMap::new(), HashMap::new()]], blocks, blkidx, None, 48)
            }
        };
        if tnm.is_none() {
            xa_air_r2u64_tf_loop(tail(rev_rpo), blocks, blkidx, inst_tgts, fact_m, chg)
        } else {
            let blk = al_vec_ref(blocks, b);
            let tm = xa_air_blk_term(blk);
            let tas = xa_air_term_args(tm);
            let nblk = xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                xa_air_blk_insts(blk),
                xa_air_mk_term(
                    "br",
                    vec![nth(0, tas), vec![sym("blk-ref"), tnm, None], nth(2, tas)],
                    xa_air_term_src(tm),
                    xa_air_term_attrs(tm)
                ),
                xa_air_blk_attrs(blk)
            );
            xa_air_r2u64_tf_loop(tail(rev_rpo), xa_air_opt_h_merge_blks(blocks, 0, blocks.len(), map_put(HashMap::new(), b, nblk), None), blkidx, inst_tgts, fact_m, true)
        }
    }
}

/// Sub-pass 1: redirects `i64-vec-ref` 61-bit overflow edges directly to `(trap (sym int))` when every path inevitably traps `int`.
// local
fn xa_air_r2u64_trap_fold_fn(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    if (nb < 4) {
        fn_
    } else {
        let blkidx = xa_air_fn_blkidx(fn_);
        let pri = xa_air_opt_blks_pri(blocks, blkidx);
        let r = xa_air_r2u64_tf_loop(reverse(nth(1, pri)), blocks, blkidx, xa_air_dbp_inst_tgts_blks(blocks, 0, nb, HashMap::new()), xa_air_uiv_fact_refs(
            fn_,
            blocks,
            0,
            nb,
            xa_air_dbp_mark_pfacts(xa_air_fn_params(fn_), HashMap::new())
        ), None);
        if (!al_truthy(&(tail(r)))) {
            fn_
        } else {
            xa_air_opt_drop_dead_bp_fn(xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn_, head(r))))
        }
    }
}

/// Collects syntactic incoming edges `(from-bid . blk-ref-args)` per target block id from terminator ops.
// local
fn xa_air_r2u64_in_ops(ops: Val, b: i64, blkidx: Val, acc: Val) -> Val {
    if ops.is_none() {
        acc
    } else {
        let op = head(ops);
        let tg = xa_air_v_op_tag(op);
        if al_eq(tg, sym("blk-ref")) {
            let tid = blkidx.get(xa_air_v_op_arg1(op).to_string());
            xa_air_r2u64_in_ops(tail(ops), b, blkidx, if tid.is_none() {
                acc
            } else {
                map_put(acc, tid, cons(cons(b, xa_air_v_op_arg2(op)), acc.get(tid)))
            })
        } else if al_eq(tg, sym("sw-arm")) {
            xa_air_r2u64_in_ops(cons(nth(2, op), tail(ops)), b, blkidx, acc)
        } else {
            xa_air_r2u64_in_ops(tail(ops), b, blkidx, acc)
        }
    }
}

/// Builds syntactic incoming-edge map `bid -> ((pred-bid . edge-args) ...)` across `blocks[b..nb)`.
// local
fn xa_air_r2u64_in_edges(blocks: Vec<Val>, b: i64, nb: i64, blkidx: Val, acc: Val) -> Val {
    if (b >= nb) {
        acc
    } else {
        let tm = xa_air_blk_term(al_vec_ref(blocks, b));
        xa_air_r2u64_in_edges(blocks, al_wrap((b + 1)), nb, blkidx, (if tm.is_none() { acc } else { xa_air_r2u64_in_ops(xa_air_term_args(tm), b, blkidx, acc) }))
    }
}

/// True when `fn` already has read/write/alloc/move/hp/trap effects and no nogc/no-tc/wproof-body/ffi-export attrs.
// local
fn xa_air_r2u64_can_rt_call_p(fn_: Val) -> Val {
    let at = xa_air_fn_attrs(fn_);
    let ef = xa_air_fn_effects(fn_);
    (
        numberp(ef) &&
        (
            ((ef & 63) == 63) &&
            (
                (!(al_truthy(&(xa_air_v_has_attr_p(at, "nogc"))))) &&
                (
                    (!(al_truthy(&(xa_air_v_has_attr_p(at, "no-tc"))))) &&
                    (
                        (!(al_truthy(&(xa_air_v_has_attr_p(at, "wproof-body"))))) &&
                        (!(al_truthy(&(xa_air_v_has_attr_p(at, "ffi-export")))))
                    )
                )
            )
        )
    )
}

/// Maps generic compare runtime name to AIR-L signed/eq opcode, or nil.
pub fn xa_air_r2u64_gen_cmp_op(rtn: Val) -> Val {
    if (rtn == "rt_b_lt") {
        "l.lt"
    } else if (rtn == "rt_b_le") {
        "l.le"
    } else if (rtn == "rt_b_gt") {
        "l.gt"
    } else if (rtn == "rt_b_ge") {
        "l.ge"
    } else if (rtn == "rt_b_num_eq") {
        "l.eq"
    } else {
        None
    }
}

/// Replaces slot `slot` of operand list `args` with `new-op`.
// local
fn xa_air_r2u64_set_slot(args: Val, slot: i64, new_op: Val, i: i64, acc: Val) -> Val {
    if args.is_none() {
        reverse(acc)
    } else {
        xa_air_r2u64_set_slot(tail(args), slot, new_op, al_wrap((i + 1)), cons((if (i == slot) { new_op } else { head(args) }), acc))
    }
}

/// True when `opnd` is a proven `val (fix)` var or `h.const` fixnum.
pub fn xa_air_r2u64_val_fix_p(opnd: Val, valtbl: Val, hc_m: Val) -> Val {
    if al_eq(xa_air_v_op_tag(opnd), sym("var")) {
        {
            let vn = xa_air_v_op_arg1(opnd);
            if hc_m.contains_key(vn) {
                true
            } else {
                xa_air_v_has_fact_p(xa_air_v_val_facts(vn, valtbl), "fix")
            }
        }
    } else {
        None
    }
}

/// Scans all blocks collecting single-dst defs (`def-m`), fixnum `h.const`s (`hc-m`), and `l.val.bits` (`vb-m`).
// local
fn xa_air_r2u64_scan_is(iv: Vec<Val>, i: i64, n: i64, b: i64, def_m: Val, hc_m: Val, vb_m: Val) -> Val {
    if (i >= n) {
        vec![def_m, hc_m, vb_m]
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
        let ds = xa_air_inst_dsts(ins);
        let as_ = xa_air_inst_args(ins);
        let one = (pairp(ds) && tail(ds).is_none());
        let d0 = (if al_truthy(&(one)) { xa_air_v_dst_name(head(ds)) } else { None });
        let dm1 = (if al_truthy(&(one)) { map_put(def_m, d0, cons(b, ins)) } else { def_m });
        let hc1 = if (al_truthy(&(one)) &&
                (op == "h.const") &&
                pairp(as_) &&
                al_eq(xa_air_v_op_tag(head(as_)), sym("imm-i")) &&
                al_truthy(&(xa_air_l_fixnum_fits(xa_air_v_op_arg1(head(as_)))))) {
            map_put(hc_m, d0, xa_air_v_op_arg1(head(as_)))
        } else {
            hc_m
        };
        let vb1 = if (al_truthy(&(one)) &&
                (op == "l.val.bits") &&
                pairp(as_) &&
                al_eq(xa_air_v_op_tag(head(as_)), sym("var"))) {
            map_put(vb_m, d0, xa_air_v_op_arg1(head(as_)))
        } else {
            vb_m
        };
        xa_air_r2u64_scan_is(iv, al_wrap((i + 1)), n, b, dm1, hc1, vb1)
    }
}

/// Block loop for `xa-air-r2u64-scan-is` (also records block-param defining blocks in `def-m`).
// local
fn xa_air_r2u64_scan_blks(blocks: Vec<Val>, b: i64, nb: i64, def_m: Val, hc_m: Val, vb_m: Val) -> Val {
    if (b >= nb) {
        vec![def_m, hc_m, vb_m]
    } else {
        let blk = al_vec_ref(blocks, b);
        let dm0 = xa_air_r2u64_bp_defs(xa_air_blk_params(blk), b, def_m);
        let iv = xa_air_blk_insts(blk);
        let r = xa_air_r2u64_scan_is(iv, 0, iv.len(), b, dm0, hc_m, vb_m);
        xa_air_r2u64_scan_blks(blocks, al_wrap((b + 1)), nb, nth(0, r), nth(1, r), nth(2, r))
    }
}

/// Records block-param defining blocks in `def-m`.
// local
fn xa_air_r2u64_bp_defs(ps: Val, b: i64, def_m: Val) -> Val {
    if ps.is_none() {
        def_m
    } else {
        xa_air_r2u64_bp_defs(tail(ps), b, map_put(def_m, xa_air_v_param_name(head(ps)), cons(b, None)))
    }
}

/// Matches binary instruction `ins` with `want-op` and `imm-want` (or two vars when `imm-want` is nil).
// local
fn xa_air_r2u64_ins_bin(ins: Val, want_op: Val, imm_want: Val) -> Val {
    let as_ = xa_air_inst_args(ins);
    if (!((xa_air_opt_licm_opstr(xa_air_inst_op(ins)) == want_op) && (xa_list_len(as_) == 2))) {
        None
    } else if imm_want.is_none() {
        if (al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))) {
            cons(xa_air_v_op_arg1(nth(0, as_)), xa_air_v_op_arg1(nth(1, as_)))
        } else {
            None
        }
    } else if (al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) && (nth(1, as_) == imm_want)) {
        xa_air_v_op_arg1(nth(0, as_))
    } else if (al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) && (nth(0, as_) == imm_want)) {
        xa_air_v_op_arg1(nth(1, as_))
    } else {
        None
    }
}

/// Looks up `vn` in `(bid . ins)` map `def-m` and delegates to `xa-air-r2u64-ins-bin`.
pub fn xa_air_r2u64_def_bin(def_m: Val, vn: Val, want_op: Val, imm_want: Val) -> Val {
    let e = def_m.get(vn);
    if (e.is_none() || tail(e).is_none()) {
        None
    } else {
        xa_air_r2u64_ins_bin(tail(e), want_op, imm_want)
    }
}

/// Collects exact-64-bit `i64-vec-ref` join diamonds across `blocks[b..nb)` into `dm-m` (keyed by join `p_val`).
// local
fn xa_air_r2u64_find_dms(blocks: Vec<Val>, b: i64, nb: i64, blkidx: Val, inst_tgts: Val, fact_m: Val, in_m: Val, dm_m: Val) -> Val {
    if (b >= nb) {
        dm_m
    } else {
        let dm = xa_air_r2u64_match_diamond(blocks, b, blkidx, inst_tgts, fact_m);
        if dm.is_none() {
            xa_air_r2u64_find_dms(blocks, al_wrap((b + 1)), nb, blkidx, inst_tgts, fact_m, in_m, dm_m)
        } else {
            let fb = nth(1, dm);
            let cb = nth(2, dm);
            let jb = nth(3, dm);
            let slot = nth(4, dm);
            let pnm = xa_air_v_param_name(nth(slot, xa_air_blk_params(al_vec_ref(blocks, jb))));
            let fes = in_m.get(fb);
            let ces = in_m.get(cb);
            let ok = (
                pairp(fes) &&
                (tail(fes).is_none() && ((head(head(fes)) == b) && (pairp(ces) && (!dm_m.contains_key(pnm)))))
            );
            xa_air_r2u64_find_dms(blocks, al_wrap((b + 1)), nb, blkidx, inst_tgts, fact_m, in_m, (if al_truthy(&(ok)) { map_put(dm_m, pnm, dm) } else { dm_m }))
        }
    }
}

/// Finds single-pred cold `rt_b_i64_vec_ref` join params `(pnm -> (list cb v-slow slot eargs b))` for Sub-Pass 2.
// local
fn xa_air_r2u64_ex_cold_refs(blocks: Vec<Val>, b: i64, nb: i64, in_m: Val, inst_tgts: Val, fact_m: Val, dm0: Val, cr_m: Val) -> Val {
    if (b >= nb) {
        cr_m
    } else {
        let blk = al_vec_ref(blocks, b);
        let es = in_m.get(b);
        let ps = xa_air_blk_params(blk);
        let ok = if (b > 0) {
            if pairp(ps) {
                if pairp(es) {
                    if tail(es).is_none() {
                        if (!inst_tgts.contains_key(xa_air_blk_name(blk).to_string())) {
                            if (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))))) {
                                if al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, head(head(es)))), "cold"))) {
                                    {
                                        let ctm = xa_air_blk_term(al_vec_ref(blocks, head(head(es))));
                                        ((!ctm.is_none()) && (xa_air_term_op(ctm).to_string() == "jump"))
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
        let cr0 = if (!al_truthy(&(ok))) {
            cr_m
        } else {
            xa_air_r2u64_ex_cr_ps(ps, 0, head(head(es)), tail(head(es)), b, blocks, fact_m, dm0, cr_m)
        };
        let cr1 = (if (cr0.len() > al_wrap((cr_m.len() + 1))) { cr_m } else { cr0 });
        xa_air_r2u64_ex_cold_refs(blocks, al_wrap((b + 1)), nb, in_m, inst_tgts, fact_m, dm0, cr1)
    }
}

/// Helper checking params of single-cold-pred block `b` against `call.rt rt_b_i64_vec_ref` in `cb`.
// local
fn xa_air_r2u64_ex_cr_ps(ps: Val, slot: i64, cb: i64, eargs: Val, b: i64, blocks: Vec<Val>, fact_m: Val, dm0: Val, cr_m: Val) -> Val {
    if ps.is_none() {
        cr_m
    } else {
        let p = head(ps);
        let pn = xa_air_v_param_name(p);
        let a = nth(slot, eargs);
        let hit = if (xa_air_v_param_type(p).to_string() == "val") {
            if (!fact_m.contains_key(pn)) {
                if (!dm0.contains_key(pn)) {
                    if al_eq(xa_air_v_op_tag(a), sym("var")) {
                        xa_air_r2u64_is_i64ref_def(xa_air_blk_insts(al_vec_ref(blocks, cb)), 0, (xa_air_blk_insts(al_vec_ref(blocks, cb))).len(), xa_air_v_op_arg1(a))
                    } else {
                        None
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
        xa_air_r2u64_ex_cr_ps(tail(ps), al_wrap((slot + 1)), cb, eargs, b, blocks, fact_m, dm0, if al_truthy(&(hit)) {
            map_put(cr_m, pn, vec![cb, xa_air_v_op_arg1(a), slot, eargs, b])
        } else {
            cr_m
        })
    }
}

/// True when `vn` is defined in `iv[i..n)` by `(call.rt (sym rt_b_i64_vec_ref) ...)`.
// local
fn xa_air_r2u64_is_i64ref_def(iv: Vec<Val>, i: i64, n: i64, vn: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(iv, i);
        let ds = xa_air_inst_dsts(ins);
        let as_ = xa_air_inst_args(ins);
        if (pairp(ds) &&
            tail(ds).is_none() &&
            (xa_air_v_dst_name(head(ds)) == vn) &&
            (xa_air_opt_licm_opstr(xa_air_inst_op(ins)) == "call.rt") &&
            pairp(as_) &&
            al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) &&
            (xa_air_v_op_arg1(head(as_)).to_string() == "rt_b_i64_vec_ref")) {
            true
        } else {
            xa_air_r2u64_is_i64ref_def(iv, al_wrap((i + 1)), n, vn)
        }
    }
}

/// True when every incoming edge at `slot` of `jb` is `v-fix`/`v-slow` (for diamond), in `w-m`, or `val (fix)`.
// local
fn xa_air_r2u64_ex_edges_ok(edges: Val, slot: i64, dm: Val, w_m: Val, valtbl: Val, hc_m: Val) -> Val {
    if edges.is_none() {
        true
    } else {
        let e = head(edges);
        let pb = head(e);
        let a = nth(slot, tail(e));
        let ok = if ((!dm.is_none()) &&
                (((pb == nth(1, dm)) &&
                        al_eq(xa_air_v_op_tag(a), sym("var")) &&
                        (xa_air_v_op_arg1(a) == nth(8, dm))) ||
                    ((pb == nth(2, dm)) &&
                        al_eq(xa_air_v_op_tag(a), sym("var")) &&
                        (xa_air_v_op_arg1(a) == nth(9, dm))))) {
            true
        } else {
            if (al_eq(xa_air_v_op_tag(a), sym("var")) && w_m.contains_key(xa_air_v_op_arg1(a))) {
                true
            } else {
                xa_air_r2u64_val_fix_p(a, valtbl, hc_m)
            }
        };
        if al_truthy(&(ok)) {
            xa_air_r2u64_ex_edges_ok(tail(edges), slot, dm, w_m, valtbl, hc_m)
        } else {
            None
        }
    }
}

/// Grows candidate Exact-64-bit web `w-m` through `l.select` and `val` block-params (fixed point).
// local
fn xa_air_r2u64_ex_grow_is(iv: Vec<Val>, i: i64, n: i64, w_m: Val, fact_m: Val, valtbl: Val, hc_m: Val, chg: Val) -> Val {
    if (i >= n) {
        cons(w_m, chg)
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
        let ds = xa_air_inst_dsts(ins);
        let as_ = xa_air_inst_args(ins);
        let one = (pairp(ds) && tail(ds).is_none());
        let d0 = (if al_truthy(&(one)) { xa_air_v_dst_name(head(ds)) } else { None });
        if (al_truthy(&(one)) &&
            (op == "l.select") &&
            (xa_air_v_dst_type(head(ds)).to_string() == "val") &&
            xa_air_inst_facts(ins).is_none() &&
            xa_air_inst_attrs(ins).is_none() &&
            (!w_m.contains_key(d0)) &&
            (!fact_m.contains_key(d0)) &&
            (xa_list_len(as_) == 3) &&
            al_truthy(&({
                let a = nth(1, as_);
                let b = nth(2, as_);
                if al_truthy(&(if (al_eq(xa_air_v_op_tag(a), sym("var")) && w_m.contains_key(xa_air_v_op_arg1(a))) {
                        true
                    } else {
                        xa_air_r2u64_val_fix_p(a, valtbl, hc_m)
                    })) {
                    if (al_eq(xa_air_v_op_tag(b), sym("var")) && w_m.contains_key(xa_air_v_op_arg1(b))) {
                        true
                    } else {
                        xa_air_r2u64_val_fix_p(b, valtbl, hc_m)
                    }
                } else {
                    None
                }
            }))) {
            xa_air_r2u64_ex_grow_is(iv, al_wrap((i + 1)), n, map_put(w_m, d0, sym("sel")), fact_m, valtbl, hc_m, true)
        } else {
            xa_air_r2u64_ex_grow_is(iv, al_wrap((i + 1)), n, w_m, fact_m, valtbl, hc_m, chg)
        }
    }
}

/// One pass of `w-m` growth over all blocks (selects + `val` join block params).
// local
fn xa_air_r2u64_ex_grow_blks(blocks: Vec<Val>, b: i64, nb: i64, in_m: Val, inst_tgts: Val, fact_m: Val, valtbl: Val, hc_m: Val, w_m: Val, chg: Val) -> Val {
    if (b >= nb) {
        cons(w_m, chg)
    } else {
        let blk = al_vec_ref(blocks, b);
        let bn = xa_air_blk_name(blk).to_string();
        let es = in_m.get(b);
        let w1 = if ((b == 0) ||
                es.is_none() ||
                al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))) ||
                inst_tgts.contains_key(bn)) {
            cons(w_m, chg)
        } else {
            xa_air_r2u64_ex_grow_ps(xa_air_blk_params(blk), 0, es, fact_m, valtbl, hc_m, w_m, chg)
        };
        let iv = xa_air_blk_insts(blk);
        let w2 = xa_air_r2u64_ex_grow_is(iv, 0, iv.len(), head(w1), fact_m, valtbl, hc_m, tail(w1));
        xa_air_r2u64_ex_grow_blks(blocks, al_wrap((b + 1)), nb, in_m, inst_tgts, fact_m, valtbl, hc_m, head(w2), tail(w2))
    }
}

/// Helper adding eligible `val` block-params into `w-m`.
// local
fn xa_air_r2u64_ex_grow_ps(ps: Val, slot: i64, es: Val, fact_m: Val, valtbl: Val, hc_m: Val, w_m: Val, chg: Val) -> Val {
    if ps.is_none() {
        cons(w_m, chg)
    } else {
        let p = head(ps);
        let pn = xa_air_v_param_name(p);
        let ok = if (xa_air_v_param_type(p).to_string() == "val") {
            if (!w_m.contains_key(pn)) {
                if (!fact_m.contains_key(pn)) {
                    xa_air_r2u64_ex_edges_ok(es, slot, None, w_m, valtbl, hc_m)
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        };
        xa_air_r2u64_ex_grow_ps(tail(ps), al_wrap((slot + 1)), es, fact_m, valtbl, hc_m, (if al_truthy(&(ok)) { map_put(w_m, pn, cons(sym("phi"), slot)) } else { w_m }), (if al_truthy(&(chg)) { chg } else { ok }))
    }
}

/// Scans block `iv[i..n)` for `(d i64) = (l.sar (var w) 3)` fed to an `i64` `l.storex`/`l.store`, returning `d`.
// local
fn xa_air_r2u64_find_st_sar(iv: Vec<Val>, i: i64, n: i64, w: Val, sarv: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
        let ds = xa_air_inst_dsts(ins);
        let as_ = xa_air_inst_args(ins);
        let na = xa_list_len(as_);
        if (sarv.is_none() &&
            (op == "l.sar") &&
            pairp(ds) &&
            tail(ds).is_none() &&
            (na == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, as_)) == w) &&
            (nth(1, as_) == vec![sym("imm-i"), 3])) {
            xa_air_r2u64_find_st_sar(iv, al_wrap((i + 1)), n, w, xa_air_v_dst_name(head(ds)))
        } else if ((!sarv.is_none()) &&
            (((op == "l.storex") && (na >= 5)) || ((op == "l.store") && (na == 4))) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
            ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "i64") &&
            al_truthy(&({
                let vo = nth(al_wrap((na - 1)), as_);
                (al_eq(xa_air_v_op_tag(vo), sym("var")) && (xa_air_v_op_arg1(vo) == sarv))
            }))) {
            sarv
        } else {
            xa_air_r2u64_find_st_sar(iv, al_wrap((i + 1)), n, w, sarv)
        }
    }
}

/// Scans block `iv[i..n)` for a matching `call.rt` (`iset` or generic compare) consuming `va` (and `vb` if non-nil).
// local
fn xa_air_r2u64_has_rt_call(iv: Vec<Val>, i: i64, n: i64, cmp_op: Val, va: Val, vb: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
        let as_ = xa_air_inst_args(ins);
        if ((op == "call.rt") &&
            pairp(as_) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-sym")) &&
            al_truthy(&({
                let rn = (xa_air_v_op_arg1(nth(0, as_))).to_string();
                if cmp_op.is_none() {
                    (
                        (xa_list_len(as_) == 4) &&
                        (
                            ((rn == "rt_fbip_i64_vec_set") || (rn == "rt_b_i64_vec_set")) &&
                            (al_eq(xa_air_v_op_tag(nth(3, as_)), sym("var")) && (xa_air_v_op_arg1(nth(3, as_)) == va))
                        )
                    )
                } else {
                    (
                        (xa_list_len(as_) == 3) &&
                        (
                            (xa_air_r2u64_gen_cmp_op(rn) == cmp_op) &&
                            (
                                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
                                (
                                    (xa_air_v_op_arg1(nth(1, as_)) == va) &&
                                    (al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var")) && (xa_air_v_op_arg1(nth(2, as_)) == vb))
                                )
                            )
                        )
                    )
                }
            }))) {
            true
        } else {
            xa_air_r2u64_has_rt_call(iv, al_wrap((i + 1)), n, cmp_op, va, vb)
        }
    }
}

/// Finds `(cmp-dst cmp-op swapped-p)` matching `(l.lt/le/gt/ge/eq w0 w1)` in `iv[i..n)`.
// local
fn xa_air_r2u64_find_fcmp(iv: Vec<Val>, i: i64, n: i64, w0: Val, w1: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
        let ds = xa_air_inst_dsts(ins);
        let as_ = xa_air_inst_args(ins);
        if (pairp(ds) &&
            tail(ds).is_none() &&
            (xa_list_len(as_) == 2) &&
            ((op == "l.lt") || (op == "l.le") || (op == "l.gt") || (op == "l.ge") || (op == "l.eq")) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))) {
            let a0 = xa_air_v_op_arg1(nth(0, as_));
            let a1 = xa_air_v_op_arg1(nth(1, as_));
            if ((a0 == w0) && (a1 == w1)) {
                vec![xa_air_v_dst_name(head(ds)), op, None]
            } else if ((a0 == w1) && (a1 == w0)) {
                vec![xa_air_v_dst_name(head(ds)), op, true]
            } else {
                xa_air_r2u64_find_fcmp(iv, al_wrap((i + 1)), n, w0, w1)
            }
        } else {
            xa_air_r2u64_find_fcmp(iv, al_wrap((i + 1)), n, w0, w1)
        }
    }
}

/// Finds `(cmp-dst cmp-op q swapped-p)` matching `(l.lt/le/gt/ge/eq w (i 8*q))` or `((i 8*q) w)` with `fit61(q)`.
// local
fn xa_air_r2u64_find_fcmp_c(iv: Vec<Val>, i: i64, n: i64, w: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
        let ds = xa_air_inst_dsts(ins);
        let as_ = xa_air_inst_args(ins);
        if (pairp(ds) &&
            tail(ds).is_none() &&
            (xa_list_len(as_) == 2) &&
            ((op == "l.lt") || (op == "l.le") || (op == "l.gt") || (op == "l.ge") || (op == "l.eq"))) {
            let a0 = nth(0, as_);
            let a1 = nth(1, as_);
            if (al_eq(xa_air_v_op_tag(a0), sym("var")) &&
                (xa_air_v_op_arg1(a0) == w) &&
                al_eq(xa_air_v_op_tag(a1), sym("imm-i")) &&
                al_truthy(&({
                    let c = xa_air_v_op_arg1(a1);
                    if numberp(c) {
                        if (!f64p(c)) {
                            (if (al_mod(c, 8) == 0) { xa_air_l_fixnum_fits(al_div(c, 8)) } else { None })
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                }))) {
                vec![xa_air_v_dst_name(head(ds)), op, al_div(xa_air_v_op_arg1(a1), 8), None]
            } else if (al_eq(xa_air_v_op_tag(a1), sym("var")) &&
                (xa_air_v_op_arg1(a1) == w) &&
                al_eq(xa_air_v_op_tag(a0), sym("imm-i")) &&
                al_truthy(&({
                    let c = xa_air_v_op_arg1(a0);
                    if numberp(c) {
                        if (!f64p(c)) {
                            (if (al_mod(c, 8) == 0) { xa_air_l_fixnum_fits(al_div(c, 8)) } else { None })
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                }))) {
                vec![xa_air_v_dst_name(head(ds)), op, al_div(xa_air_v_op_arg1(a0), 8), true]
            } else {
                xa_air_r2u64_find_fcmp_c(iv, al_wrap((i + 1)), n, w)
            }
        } else {
            xa_air_r2u64_find_fcmp_c(iv, al_wrap((i + 1)), n, w)
        }
    }
}

/// Scans block `iv[i..n)` for single-var generic compare `call.rt` (`va` in slot 1 if not swapped, slot 2 if swapped)
/// whose other operand is an `h.const` fixnum equal to `q`.
// local
fn xa_air_r2u64_has_rt_cmp1(iv: Vec<Val>, i: i64, n: i64, cmp_op: Val, va: Val, q: Val, hc_m: Val, swapped: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(iv, i);
        let as_ = xa_air_inst_args(ins);
        let s = (if al_truthy(&(swapped)) { 2 } else { 1 });
        let o = (if al_truthy(&(swapped)) { 1 } else { 2 });
        if ((xa_air_opt_licm_opstr(xa_air_inst_op(ins)) == "call.rt") &&
            (xa_list_len(as_) == 3) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-sym")) &&
            (xa_air_r2u64_gen_cmp_op((xa_air_v_op_arg1(nth(0, as_))).to_string()) == cmp_op) &&
            al_eq(xa_air_v_op_tag(nth(s, as_)), sym("var")) &&
            (xa_air_v_op_arg1(nth(s, as_)) == va) &&
            al_eq(xa_air_v_op_tag(nth(o, as_)), sym("var")) &&
            hc_m.contains_key(xa_air_v_op_arg1(nth(o, as_))) &&
            (hc_m.get(xa_air_v_op_arg1(nth(o, as_))) == q)) {
            true
        } else {
            xa_air_r2u64_has_rt_cmp1(iv, al_wrap((i + 1)), n, cmp_op, va, q, hc_m, swapped)
        }
    }
}

/// Collects verified `i64-vec-set` and generic-compare uses of `w-m` across `blocks[b..nb)`.
// local
fn xa_air_r2u64_ex_uses(blocks: Vec<Val>, b: i64, nb: i64, blkidx: Val, in_m: Val, def_m: Val, vb_m: Val, hc_m: Val, w_m: Val, gc_m: Val, is_m: Val, wok: Val, gs: Val) -> Val {
    if (b >= nb) {
        vec![gc_m, is_m, wok, gs]
    } else {
        let blk = al_vec_ref(blocks, b);
        let tm = xa_air_blk_term(blk);
        let tas = (if tm.is_none() { None } else { xa_air_term_args(tm) });
        let br_ok = (
            (!tm.is_none()) &&
            (
                (xa_air_term_op(tm).to_string() == "br") &&
                (
                    (xa_list_len(tas) == 3) &&
                    (
                        al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) &&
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
        );
        let eqv = (if al_truthy(&(br_ok)) { xa_air_v_op_arg1(nth(0, tas)) } else { None });
        let fb = if al_truthy(&(br_ok)) {
            blkidx.get((xa_air_v_op_arg1(nth(1, tas))).to_string())
        } else {
            None
        };
        let sb = if al_truthy(&(br_ok)) {
            blkidx.get((xa_air_v_op_arg1(nth(2, tas))).to_string())
        } else {
            None
        };
        let andv = if eqv.is_none() {
            None
        } else {
            xa_air_r2u64_def_bin(def_m, eqv, "l.eq", vec![sym("imm-i"), 0])
        };
        let srcv = if andv.is_none() {
            None
        } else {
            xa_air_r2u64_def_bin(def_m, andv, "l.and", vec![sym("imm-i"), 7])
        };
        let f1 = if (!fb.is_none()) {
            if (!sb.is_none()) {
                if (!(fb == sb)) {
                    {
                        let fe = in_m.get(fb);
                        (pairp(fe) && (tail(fe).is_none() && (head(head(fe)) == b)))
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
        if (srcv.is_none() || (!al_truthy(&(f1)))) {
            xa_air_r2u64_ex_uses(blocks, al_wrap((b + 1)), nb, blkidx, in_m, def_m, vb_m, hc_m, w_m, gc_m, is_m, wok, gs)
        } else {
            let vn = vb_m.get(srcv);
            let opair = (if vn.is_none() { xa_air_r2u64_def_bin(def_m, srcv, "l.or", None) } else { None });
            if ((!vn.is_none()) && w_m.contains_key(vn)) {
                let siv = xa_air_blk_insts(al_vec_ref(blocks, fb));
                let civ = xa_air_blk_insts(al_vec_ref(blocks, sb));
                let sarv = if al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, sb)), "cold"))) {
                    xa_air_r2u64_find_st_sar(siv, 0, siv.len(), srcv, None)
                } else {
                    None
                };
                let s1 = {
                    let se = in_m.get(sb);
                    (pairp(se) && (tail(se).is_none() && (head(head(se)) == b)))
                };
                let cmc = if (sarv.is_none() && al_truthy(&(s1))) {
                    xa_air_r2u64_find_fcmp_c(siv, 0, siv.len(), srcv)
                } else {
                    None
                };
                if ((!sarv.is_none()) && al_truthy(&(xa_air_r2u64_has_rt_call(civ, 0, civ.len(), None, vn, None)))) {
                    xa_air_r2u64_ex_uses(blocks, al_wrap((b + 1)), nb, blkidx, in_m, def_m, vb_m, hc_m, w_m, gc_m, map_put(is_m, b, vec![eqv, sarv, b, fb, sb, srcv]), map_put(map_put(map_put(wok, srcv, sym("is")), sarv, true), andv, true), gs)
                } else if ((!cmc.is_none()) &&
                    al_truthy(&(xa_air_r2u64_has_rt_cmp1(civ, 0, civ.len(), nth(1, cmc), vn, nth(2, cmc), hc_m, nth(3, cmc))))) {
                    xa_air_r2u64_ex_uses(blocks, al_wrap((b + 1)), nb, blkidx, in_m, def_m, vb_m, hc_m, w_m, map_put(gc_m, b, vec![
                        eqv,
                        None,
                        srcv,
                        None,
                        vn,
                        vec![sym("imm-i"), nth(2, cmc)],
                        nth(0, cmc),
                        nth(1, cmc),
                        nth(3, cmc),
                        b,
                        fb,
                        sb
                    ]), is_m, map_put(map_put(map_put(wok, srcv, sym("gc")), andv, true), nth(0, cmc), true), map_put(gs, sb, true))
                } else {
                    xa_air_r2u64_ex_uses(blocks, al_wrap((b + 1)), nb, blkidx, in_m, def_m, vb_m, hc_m, w_m, gc_m, is_m, wok, gs)
                }
            } else if (pairp(opair) &&
                al_truthy(&({
                    let se = in_m.get(sb);
                    (pairp(se) && (tail(se).is_none() && (head(head(se)) == b)))
                }))) {
                let w0 = head(opair);
                let w1 = tail(opair);
                let v0 = vb_m.get(w0);
                let v1 = vb_m.get(w1);
                let fiv = xa_air_blk_insts(al_vec_ref(blocks, fb));
                let cm = if (al_truthy(&(v0)) && al_truthy(&(v1)) && (w_m.contains_key(v0) || w_m.contains_key(v1))) {
                    xa_air_r2u64_find_fcmp(fiv, 0, fiv.len(), w0, w1)
                } else {
                    None
                };
                let va = (if (al_truthy(&(cm)) && al_truthy(&(nth(2, cm)))) { v1 } else { v0 });
                let vb = (if (al_truthy(&(cm)) && al_truthy(&(nth(2, cm)))) { v0 } else { v1 });
                let wa = (if (al_truthy(&(cm)) && al_truthy(&(nth(2, cm)))) { w1 } else { w0 });
                let wb = (if (al_truthy(&(cm)) && al_truthy(&(nth(2, cm)))) { w0 } else { w1 });
                let siv = xa_air_blk_insts(al_vec_ref(blocks, sb));
                if (al_truthy(&(cm)) &&
                    al_truthy(&(xa_air_r2u64_has_rt_call(siv, 0, siv.len(), nth(1, cm), va, vb)))) {
                    let wo1 = map_put(map_put(map_put(wok, srcv, true), andv, true), nth(0, cm), true);
                    let wo2 = (if w_m.contains_key(va) { map_put(wo1, wa, sym("gc")) } else { wo1 });
                    let wo3 = (if w_m.contains_key(vb) { map_put(wo2, wb, sym("gc")) } else { wo2 });
                    xa_air_r2u64_ex_uses(blocks, al_wrap((b + 1)), nb, blkidx, in_m, def_m, vb_m, hc_m, w_m, map_put(gc_m, b, vec![eqv, srcv, wa, wb, va, vb, nth(0, cm), nth(1, cm), None, b, fb, sb]), is_m, wo3, map_put(gs, sb, true))
                } else {
                    xa_air_r2u64_ex_uses(blocks, al_wrap((b + 1)), nb, blkidx, in_m, def_m, vb_m, hc_m, w_m, gc_m, is_m, wok, gs)
                }
            } else {
                xa_air_r2u64_ex_uses(blocks, al_wrap((b + 1)), nb, blkidx, in_m, def_m, vb_m, hc_m, w_m, gc_m, is_m, wok, gs)
            }
        }
    }
}

/// Collects all `w-m` vars whose uses (or `l.val.bits` temps) appear in unverified operands.
// local
fn xa_air_r2u64_ex_bad_ops(ops: Val, w_m: Val, vb_m: Val, bad_m: Val) -> Val {
    if ops.is_none() {
        bad_m
    } else {
        let op = head(ops);
        let tg = xa_air_v_op_tag(op);
        if al_eq(tg, sym("var")) {
            let vn = xa_air_v_op_arg1(op);
            let ov = vb_m.get(vn);
            if w_m.contains_key(vn) {
                xa_air_r2u64_ex_bad_ops(tail(ops), w_m, vb_m, map_put(bad_m, vn, true))
            } else if ((!ov.is_none()) && w_m.contains_key(ov)) {
                xa_air_r2u64_ex_bad_ops(tail(ops), w_m, vb_m, map_put(bad_m, ov, true))
            } else {
                xa_air_r2u64_ex_bad_ops(tail(ops), w_m, vb_m, bad_m)
            }
        } else if al_eq(tg, sym("blk-ref")) {
            xa_air_r2u64_ex_bad_ops(xa_append_fast(nth(2, op), tail(ops)), w_m, vb_m, bad_m)
        } else if al_eq(tg, sym("sw-arm")) {
            xa_air_r2u64_ex_bad_ops(cons(nth(2, op), tail(ops)), w_m, vb_m, bad_m)
        } else {
            xa_air_r2u64_ex_bad_ops(tail(ops), w_m, vb_m, bad_m)
        }
    }
}

/// Validates instruction and terminator uses across all blocks for Sub-Pass 2.
// local
fn xa_air_r2u64_ex_chk_is(iv: Vec<Val>, i: i64, n: i64, cold_p: Val, scmp_p: Val, w_m: Val, vb_m: Val, wok: Val, bad_m: Val) -> Val {
    if (i >= n) {
        bad_m
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
        let ds = xa_air_inst_dsts(ins);
        let as_ = xa_air_inst_args(ins);
        let one = (pairp(ds) && tail(ds).is_none());
        let d0 = (if al_truthy(&(one)) { xa_air_v_dst_name(head(ds)) } else { None });
        let ok = al_or(
            (if al_truthy(&(one)) { ((op == "l.select") && w_m.contains_key(d0)) } else { None }),
            || al_or(
                if al_truthy(&(one)) {
                    (
                        wok.contains_key(d0) &&
                        (
                            (op == "l.val.bits") ||
                            (
                                (op == "l.or") ||
                                (
                                    (op == "l.and") ||
                                    (
                                        (op == "l.sar") ||
                                        ((op == "l.lt") || ((op == "l.le") || ((op == "l.gt") || ((op == "l.ge") || (op == "l.eq")))))
                                    )
                                )
                            )
                        )
                    )
                } else {
                    None
                },
                || if (op == "call.rt") {
                    if pairp(as_) {
                        if al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) {
                            {
                                let rn = xa_air_v_op_arg1(head(as_)).to_string();
                                al_or(
                                    if al_truthy(&(cold_p)) {
                                        ((rn == "rt_fbip_i64_vec_set") || (rn == "rt_b_i64_vec_set"))
                                    } else {
                                        None
                                    },
                                    || if al_truthy(&((if al_truthy(&(cold_p)) { cold_p } else { scmp_p }))) {
                                        (!xa_air_r2u64_gen_cmp_op(rn).is_none())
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
                } else {
                    None
                }
            )
        );
        xa_air_r2u64_ex_chk_is(iv, al_wrap((i + 1)), n, cold_p, scmp_p, w_m, vb_m, wok, (if al_truthy(&(ok)) { bad_m } else { xa_air_r2u64_ex_bad_ops(as_, w_m, vb_m, bad_m) }))
    }
}

/// Validates terminator `blk-ref` args against `w-m` block params.
// local
fn xa_air_r2u64_ex_chk_bref(targs: Val, bps: Val, w_m: Val, vb_m: Val, bad_m: Val) -> Val {
    if targs.is_none() {
        bad_m
    } else {
        let a = head(targs);
        let pn = (if pairp(bps) { xa_air_v_param_name(head(bps)) } else { None });
        let ok = (
            (!pn.is_none()) &&
            (
                w_m.contains_key(pn) &&
                (al_eq(xa_air_v_op_tag(a), sym("var")) && w_m.contains_key(xa_air_v_op_arg1(a)))
            )
        );
        xa_air_r2u64_ex_chk_bref(tail(targs), (if pairp(bps) { tail(bps) } else { None }), w_m, vb_m, (if al_truthy(&(ok)) { bad_m } else { xa_air_r2u64_ex_bad_ops(vec![a], w_m, vb_m, bad_m) }))
    }
}

/// Validates all terminator operands of one block for Sub-Pass 2.
// local
fn xa_air_r2u64_ex_chk_term(ops: Val, blkidx: Val, blocks: Vec<Val>, w_m: Val, vb_m: Val, bad_m: Val) -> Val {
    if ops.is_none() {
        bad_m
    } else {
        let op = head(ops);
        let tg = xa_air_v_op_tag(op);
        if al_eq(tg, sym("blk-ref")) {
            let tid = blkidx.get(xa_air_v_op_arg1(op).to_string());
            let bps = (if tid.is_none() { None } else { xa_air_blk_params(al_vec_ref(blocks, tid)) });
            xa_air_r2u64_ex_chk_term(tail(ops), blkidx, blocks, w_m, vb_m, xa_air_r2u64_ex_chk_bref(xa_air_v_op_arg2(op), bps, w_m, vb_m, bad_m))
        } else if al_eq(tg, sym("sw-arm")) {
            xa_air_r2u64_ex_chk_term(cons(nth(2, op), tail(ops)), blkidx, blocks, w_m, vb_m, bad_m)
        } else {
            xa_air_r2u64_ex_chk_term(tail(ops), blkidx, blocks, w_m, vb_m, xa_air_r2u64_ex_bad_ops(vec![op], w_m, vb_m, bad_m))
        }
    }
}

/// Scans all blocks checking every use of `w-m` vars and their `l.val.bits` temps.
// local
fn xa_air_r2u64_ex_chk_blks(blocks: Vec<Val>, b: i64, nb: i64, blkidx: Val, w_m: Val, vb_m: Val, wok: Val, gs: Val, bad_m: Val) -> Val {
    if (b >= nb) {
        bad_m
    } else {
        let blk = al_vec_ref(blocks, b);
        let iv = xa_air_blk_insts(blk);
        let b1 = xa_air_r2u64_ex_chk_is(iv, 0, iv.len(), xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold"), gs.contains_key(b), w_m, vb_m, wok, bad_m);
        let tm = xa_air_blk_term(blk);
        xa_air_r2u64_ex_chk_blks(blocks, al_wrap((b + 1)), nb, blkidx, w_m, vb_m, wok, gs, if tm.is_none() {
            b1
        } else {
            xa_air_r2u64_ex_chk_term(xa_air_term_args(tm), blkidx, blocks, w_m, vb_m, b1)
        })
    }
}

/// Prunes `bad-m` and producer-invalidated members from `w-m`.
// local
fn xa_air_r2u64_ex_prune_ks(ks: Val, bad_m: Val, dm_m: Val, def_m: Val, in_m: Val, valtbl: Val, hc_m: Val, w_m: Val, acc: Val, chg: Val) -> Val {
    if ks.is_none() {
        cons(acc, chg)
    } else {
        let k = head(ks);
        let kind = w_m.get(k);
        let drop = (if bad_m.contains_key(k) { true } else { (if al_eq(kind, sym("sel")) { {
            let as_ = xa_air_inst_args(tail(def_m.get(k)));
            let a = nth(1, as_);
            let b = nth(2, as_);
            (!(((al_eq(xa_air_v_op_tag(a), sym("var")) &&
                        w_m.contains_key(xa_air_v_op_arg1(a)) &&
                        (!bad_m.contains_key(xa_air_v_op_arg1(a)))) ||
                    al_truthy(&(xa_air_r2u64_val_fix_p(a, valtbl, hc_m)))) &&
                ((al_eq(xa_air_v_op_tag(b), sym("var")) &&
                        w_m.contains_key(xa_air_v_op_arg1(b)) &&
                        (!bad_m.contains_key(xa_air_v_op_arg1(b)))) ||
                    al_truthy(&(xa_air_r2u64_val_fix_p(b, valtbl, hc_m))))))
        } } else { (if al_eq(kind, sym("dm")) { {
            let dm = dm_m.get(k);
            (!(al_truthy(&(xa_air_r2u64_ex_edges_ok(in_m.get(nth(3, dm)), nth(4, dm), dm, w_m, valtbl, hc_m)))))
        } } else { (if al_eq(kind, sym("cr")) { None } else { (!(al_truthy(&(xa_air_r2u64_ex_edges_ok(in_m.get(head(def_m.get(k))), tail(kind), None, w_m, valtbl, hc_m))))) }) }) }) });
        xa_air_r2u64_ex_prune_ks(tail(ks), bad_m, dm_m, def_m, in_m, valtbl, hc_m, w_m, (if al_truthy(&(drop)) { acc } else { map_put(acc, k, kind) }), (if al_truthy(&(chg)) { chg } else { drop }))
    }
}

/// Prunes candidate Exact-64-bit web `w-m` to a verified closed fixpoint.
// local
fn xa_air_r2u64_ex_fixpoint(blocks: Vec<Val>, nb: i64, blkidx: Val, in_m: Val, dm_m: Val, def_m: Val, vb_m: Val, valtbl: Val, hc_m: Val, tq: Val, w_m: Val, rem: i64) -> Val {
    if ((w_m.len() == 0) || (rem <= 0)) {
        vec![HashMap::new(), HashMap::new(), HashMap::new()]
    } else {
        let ur = xa_air_r2u64_ex_uses(blocks, 0, nb, blkidx, in_m, def_m, vb_m, hc_m, w_m, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new());
        let bad0 = xa_air_r2u64_ex_chk_blks(blocks, 0, nb, blkidx, w_m, vb_m, nth(2, ur), nth(3, ur), HashMap::new());
        let bad = xa_air_r2u64_gd_bad(
            map_keys(nth(1, ur)),
            nth(1, ur),
            def_m,
            vb_m,
            w_m,
            tq,
            0,
            xa_air_r2u64_gd_bad(map_keys(nth(0, ur)), nth(0, ur), def_m, vb_m, w_m, tq, 1, bad0)
        );
        let pr = xa_air_r2u64_ex_prune_ks(map_keys(w_m), bad, dm_m, def_m, in_m, valtbl, hc_m, w_m, HashMap::new(), None);
        if (!al_truthy(&(tail(pr)))) {
            vec![w_m, nth(0, ur), nth(1, ur)]
        } else {
            xa_air_r2u64_ex_fixpoint(blocks, nb, blkidx, in_m, dm_m, def_m, vb_m, valtbl, hc_m, tq, head(pr), al_wrap((rem - 1)))
        }
    }
}

/// Allocates fresh raw `i64` twin names for every `v` in `ks`.
// local
fn xa_air_r2u64_ex_alloc_raw(ks: Val, valtbl: Val, tid: i64, rmap: Val) -> Val {
    if ks.is_none() {
        cons(rmap, tid)
    } else {
        let fr = xa_air_opt_fresh_var("_ex64_", tid, valtbl);
        xa_air_r2u64_ex_alloc_raw(tail(ks), valtbl, tail(fr), map_put(rmap, head(ks), head(fr)))
    }
}

/// Resolves a `val` operand `opnd` to an exact raw `i64` operand via `rmap`/`hc-m` or `val.bits + sar 3`.
// local
fn xa_air_r2u64_ex_raw_op(opnd: Val, rmap: Val, hc_m: Val, valtbl: Val, tid: i64, prep: Val) -> Val {
    let vn = (if al_eq(xa_air_v_op_tag(opnd), sym("var")) { xa_air_v_op_arg1(opnd) } else { None });
    if ((!vn.is_none()) && rmap.contains_key(vn)) {
        vec![vec![sym("var"), rmap.get(vn)], prep, tid]
    } else if ((!vn.is_none()) && hc_m.contains_key(vn)) {
        vec![vec![sym("imm-i"), hc_m.get(vn)], prep, tid]
    } else {
        let f1 = xa_air_opt_fresh_var("_exb_", tid, valtbl);
        let f2 = xa_air_opt_fresh_var("_exr_", tail(f1), valtbl);
        let i1 = xa_air_mk_inst(vec![vec![head(f1), "i64"]], "l.val.bits", vec![opnd], None, None, None);
        let i2 = xa_air_mk_inst(
            vec![vec![head(f2), "i64"]],
            "l.sar",
            vec![vec![sym("var"), head(f1)], vec![sym("imm-i"), 3]],
            None,
            None,
            None
        );
        vec![vec![sym("var"), head(f2)], cons(i2, cons(i1, prep)), tail(f2)]
    }
}

/// Rewrites block params and terminator edge args for Sub-Pass 2.
// local
fn xa_air_r2u64_ex_rw_ps(ps: Val, rmap: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        let p = head(ps);
        let pn = xa_air_v_param_name(p);
        xa_air_r2u64_ex_rw_ps(tail(ps), rmap, cons((if rmap.contains_key(pn) { vec![rmap.get(pn), "i64", None] } else { p }), acc))
    }
}

/// Rewrites edge arg list `targs` targeting `rmap` block params.
// local
fn xa_air_r2u64_ex_rw_eargs(targs: Val, bps: Val, rmap: Val, hc_m: Val, valtbl: Val, tid: i64, prep: Val, acc: Val) -> Val {
    if targs.is_none() {
        vec![reverse(acc), prep, tid]
    } else {
        let a = head(targs);
        let pn = (if pairp(bps) { xa_air_v_param_name(head(bps)) } else { None });
        if ((!pn.is_none()) && rmap.contains_key(pn)) {
            let rr = xa_air_r2u64_ex_raw_op(a, rmap, hc_m, valtbl, tid, prep);
            xa_air_r2u64_ex_rw_eargs(tail(targs), tail(bps), rmap, hc_m, valtbl, nth(2, rr), nth(1, rr), cons(nth(0, rr), acc))
        } else {
            xa_air_r2u64_ex_rw_eargs(tail(targs), (if pairp(bps) { tail(bps) } else { None }), rmap, hc_m, valtbl, tid, prep, cons(a, acc))
        }
    }
}

/// Rewrites one `blk-ref` operand targeting `rmap` block params.
// local
fn xa_air_r2u64_ex_rw_bref(op: Val, blkidx: Val, blocks: Vec<Val>, rmap: Val, hc_m: Val, valtbl: Val, tid: i64, prep: Val) -> Val {
    let tb = blkidx.get(xa_air_v_op_arg1(op).to_string());
    let bps = (if tb.is_none() { None } else { xa_air_blk_params(al_vec_ref(blocks, tb)) });
    let er = xa_air_r2u64_ex_rw_eargs(xa_air_v_op_arg2(op), bps, rmap, hc_m, valtbl, tid, prep, None);
    vec![vec![sym("blk-ref"), xa_air_v_op_arg1(op), nth(0, er)], nth(1, er), nth(2, er)]
}

/// Rewrites terminator operands targeting `rmap` block params.
// local
fn xa_air_r2u64_ex_rw_tops(ops: Val, blkidx: Val, blocks: Vec<Val>, rmap: Val, hc_m: Val, valtbl: Val, tid: i64, prep: Val, acc: Val) -> Val {
    if ops.is_none() {
        vec![reverse(acc), prep, tid]
    } else {
        let op = head(ops);
        let tg = xa_air_v_op_tag(op);
        if al_eq(tg, sym("blk-ref")) {
            let er = xa_air_r2u64_ex_rw_bref(op, blkidx, blocks, rmap, hc_m, valtbl, tid, prep);
            xa_air_r2u64_ex_rw_tops(tail(ops), blkidx, blocks, rmap, hc_m, valtbl, nth(2, er), nth(1, er), cons(nth(0, er), acc))
        } else if (al_eq(tg, sym("sw-arm")) && al_eq(xa_air_v_op_tag(nth(2, op)), sym("blk-ref"))) {
            let er = xa_air_r2u64_ex_rw_bref(nth(2, op), blkidx, blocks, rmap, hc_m, valtbl, tid, prep);
            xa_air_r2u64_ex_rw_tops(tail(ops), blkidx, blocks, rmap, hc_m, valtbl, nth(2, er), nth(1, er), cons(vec![sym("sw-arm"), nth(1, op), nth(0, er)], acc))
        } else {
            xa_air_r2u64_ex_rw_tops(tail(ops), blkidx, blocks, rmap, hc_m, valtbl, tid, prep, cons(op, acc))
        }
    }
}

/// Boxes any `rmap` arg in a cold `call.rt` arg list via `(call.rt rt_i64_to_val raw)`.
// local
fn xa_air_r2u64_ex_box_args(as_: Val, rmap: Val, valtbl: Val, tid: i64, prep: Val, acc: Val) -> Val {
    if as_.is_none() {
        vec![reverse(acc), prep, tid]
    } else {
        let a = head(as_);
        if (al_eq(xa_air_v_op_tag(a), sym("var")) && rmap.contains_key(xa_air_v_op_arg1(a))) {
            let fr = xa_air_opt_fresh_var("_exbx_", tid, valtbl);
            let bi = xa_air_mk_inst(
                vec![vec![head(fr), "val"]],
                "call.rt",
                vec![vec![sym("imm-sym"), "rt_i64_to_val"], vec![sym("var"), rmap.get(xa_air_v_op_arg1(a))]],
                None,
                None,
                None
            );
            xa_air_r2u64_ex_box_args(tail(as_), rmap, valtbl, tail(fr), cons(bi, prep), cons(vec![sym("var"), head(fr)], acc))
        } else {
            xa_air_r2u64_ex_box_args(tail(as_), rmap, valtbl, tid, prep, cons(a, acc))
        }
    }
}

/// Rewrites one block's instructions for Sub-Pass 2.
// local
fn xa_air_r2u64_ex_rw_is(iv: Vec<Val>, i: i64, n: i64, rmap: Val, hc_m: Val, valtbl: Val, fold_eq: Val, sar_sub: Val, gc_or: Val, gc_cmp: Val, cold_v: Val, tid: i64, acc: Val) -> Val {
    if (i >= n) {
        cons(xa_air_list_to_vec(reverse(acc)), tid)
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
        let ds = xa_air_inst_dsts(ins);
        let as_ = xa_air_inst_args(ins);
        let one = (pairp(ds) && tail(ds).is_none());
        let d0 = (if al_truthy(&(one)) { xa_air_v_dst_name(head(ds)) } else { None });
        if (al_truthy(&(one)) && (op == "l.select") && rmap.contains_key(d0)) {
            let r1 = xa_air_r2u64_ex_raw_op(nth(1, as_), rmap, hc_m, valtbl, tid, acc);
            let r2 = xa_air_r2u64_ex_raw_op(nth(2, as_), rmap, hc_m, valtbl, nth(2, r1), nth(1, r1));
            let ni = xa_air_mk_inst(
                vec![vec![rmap.get(d0), "i64"]],
                "l.select",
                vec![nth(0, as_), nth(0, r1), nth(0, r2)],
                None,
                xa_air_inst_src(ins),
                None
            );
            xa_air_r2u64_ex_rw_is(iv, al_wrap((i + 1)), n, rmap, hc_m, valtbl, fold_eq, sar_sub, gc_or, gc_cmp, cold_v, nth(2, r2), cons(ni, nth(1, r2)))
        } else if (al_truthy(&(one)) && fold_eq.contains_key(d0)) {
            xa_air_r2u64_ex_rw_is(iv, al_wrap((i + 1)), n, rmap, hc_m, valtbl, fold_eq, sar_sub, gc_or, gc_cmp, cold_v, tid, cons(
                xa_air_mk_inst(
                    ds,
                    "l.eq",
                    vec![vec![sym("imm-i"), 0], vec![sym("imm-i"), 0]],
                    None,
                    xa_air_inst_src(ins),
                    None
                ),
                acc
            ))
        } else if (al_truthy(&(one)) && (sar_sub.contains_key(d0) || gc_or.contains_key(d0))) {
            let tvar = (if sar_sub.contains_key(d0) { sar_sub.get(d0) } else { gc_or.get(d0) });
            xa_air_r2u64_ex_rw_is(iv, al_wrap((i + 1)), n, rmap, hc_m, valtbl, fold_eq, sar_sub, gc_or, gc_cmp, cold_v, tid, cons(
                xa_air_mk_inst(
                    ds,
                    "l.add",
                    vec![vec![sym("var"), tvar], vec![sym("imm-i"), 0]],
                    None,
                    xa_air_inst_src(ins),
                    None
                ),
                acc
            ))
        } else if (al_truthy(&(one)) && gc_cmp.contains_key(d0)) {
            let ci = gc_cmp.get(d0);
            let a0 = nth(1, ci);
            let a1 = nth(2, ci);
            let r1 = if al_eq(head(a0), sym("raw")) {
                vec![tail(a0), acc, tid]
            } else {
                {
                    let fr = xa_air_opt_fresh_var("_excr_", tid, valtbl);
                    vec![
                        vec![sym("var"), head(fr)],
                        cons(
                            xa_air_mk_inst(
                                vec![vec![head(fr), "i64"]],
                                "l.sar",
                                vec![tail(a0), vec![sym("imm-i"), 3]],
                                None,
                                None,
                                None
                            ),
                            acc
                        ),
                        tail(fr)
                    ]
                }
            };
            let r2 = if al_eq(head(a1), sym("raw")) {
                vec![tail(a1), nth(1, r1), nth(2, r1)]
            } else {
                {
                    let fr = xa_air_opt_fresh_var("_excr_", nth(2, r1), valtbl);
                    vec![
                        vec![sym("var"), head(fr)],
                        cons(
                            xa_air_mk_inst(
                                vec![vec![head(fr), "i64"]],
                                "l.sar",
                                vec![tail(a1), vec![sym("imm-i"), 3]],
                                None,
                                None,
                                None
                            ),
                            nth(1, r1)
                        ),
                        tail(fr)
                    ]
                }
            };
            xa_air_r2u64_ex_rw_is(iv, al_wrap((i + 1)), n, rmap, hc_m, valtbl, fold_eq, sar_sub, gc_or, gc_cmp, cold_v, nth(2, r2), cons(
                xa_air_mk_inst(ds, nth(0, ci), vec![nth(0, r1), nth(0, r2)], None, xa_air_inst_src(ins), None),
                nth(1, r2)
            ))
        } else if (al_truthy(&(one)) && (!cold_v.is_none()) && (d0 == head(cold_v))) {
            xa_air_r2u64_ex_rw_is(iv, al_wrap((i + 1)), n, rmap, hc_m, valtbl, fold_eq, sar_sub, gc_or, gc_cmp, cold_v, tid, cons(
                xa_air_mk_inst(
                    vec![vec![tail(cold_v), "i64"]],
                    "call.rt",
                    vec![vec![sym("imm-sym"), "rt_val_to_raw_i64"], vec![sym("var"), d0]],
                    None,
                    xa_air_inst_src(ins),
                    None
                ),
                cons(ins, acc)
            ))
        } else if (op == "call.rt") {
            let br = xa_air_r2u64_ex_box_args(as_, rmap, valtbl, tid, acc, None);
            let ni = if al_eq(nth(1, br), acc) {
                ins
            } else {
                xa_air_mk_inst(
                    ds,
                    op,
                    nth(0, br),
                    xa_air_inst_facts(ins),
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins)
                )
            };
            xa_air_r2u64_ex_rw_is(iv, al_wrap((i + 1)), n, rmap, hc_m, valtbl, fold_eq, sar_sub, gc_or, gc_cmp, cold_v, nth(2, br), cons(ni, nth(1, br)))
        } else if (al_truthy(&(one)) &&
            (op == "l.val.bits") &&
            pairp(as_) &&
            al_eq(xa_air_v_op_tag(head(as_)), sym("var")) &&
            rmap.contains_key(xa_air_v_op_arg1(head(as_)))) {
            let f1 = xa_air_opt_fresh_var("_exnf_", tid, valtbl);
            let f2 = xa_air_opt_fresh_var("_exnc_", tail(f1), valtbl);
            let rv = vec![sym("var"), rmap.get(xa_air_v_op_arg1(head(as_)))];
            let i1 = xa_air_mk_inst(
                vec![vec![head(f1), "i64"]],
                "l.add",
                vec![rv, vec![sym("imm-i"), 1152921504606846976]],
                None,
                None,
                None
            );
            let i2 = xa_air_mk_inst(
                vec![vec![head(f2), "b1"]],
                "l.ugt",
                vec![vec![sym("var"), head(f1)], vec![sym("imm-i"), 2305843009213693951]],
                None,
                None,
                None
            );
            let i3 = xa_air_mk_inst(
                ds,
                "l.zext",
                vec![vec![sym("imm-type"), "i64"], vec![sym("var"), head(f2)]],
                None,
                None,
                None
            );
            xa_air_r2u64_ex_rw_is(iv, al_wrap((i + 1)), n, rmap, hc_m, valtbl, fold_eq, sar_sub, gc_or, gc_cmp, cold_v, tail(f2), cons(i3, cons(i2, cons(i1, acc))))
        } else {
            xa_air_r2u64_ex_rw_is(iv, al_wrap((i + 1)), n, rmap, hc_m, valtbl, fold_eq, sar_sub, gc_or, gc_cmp, cold_v, tid, cons(ins, acc))
        }
    }
}

/// Prepares generic-compare, `iset`, and diamond rewrite maps for Sub-Pass 2.
// local
fn xa_air_r2u64_ex_prep_gc(ks: Val, gc_m: Val, rmap: Val, valtbl: Val, hc_m: Val, fold_eq: Val, gc_or: Val, gc_cmp: Val) -> Val {
    if ks.is_none() {
        vec![fold_eq, gc_or, gc_cmp]
    } else {
        let gc = gc_m.get(head(ks));
        let eqv = nth(0, gc);
        let orv = nth(1, gc);
        let wa = nth(2, gc);
        let wb = nth(3, gc);
        let va = nth(4, gc);
        let vb = nth(5, gc);
        let cdst = nth(6, gc);
        let cop = nth(7, gc);
        let sw = nth(8, gc);
        if wb.is_none() {
            let ra = cons(sym("raw"), vec![sym("var"), rmap.get(va)]);
            let rc = cons(sym("raw"), vb);
            xa_air_r2u64_ex_prep_gc(tail(ks), gc_m, rmap, valtbl, hc_m, map_put(fold_eq, eqv, true), gc_or, map_put(gc_cmp, cdst, (if al_truthy(&(sw)) { vec![cop, rc, ra] } else { vec![cop, ra, rc] })))
        } else {
            let in0 = rmap.contains_key(va);
            let in1 = rmap.contains_key(vb);
            let f0 = if al_truthy(&(in0)) {
                in0
            } else {
                xa_air_r2u64_val_fix_p(vec![sym("var"), va], valtbl, hc_m)
            };
            let f1 = if al_truthy(&(in1)) {
                in1
            } else {
                xa_air_r2u64_val_fix_p(vec![sym("var"), vb], valtbl, hc_m)
            };
            let op0 = (if al_truthy(&(in0)) { cons(sym("raw"), vec![sym("var"), rmap.get(va)]) } else { (if hc_m.contains_key(va) { cons(sym("raw"), vec![sym("imm-i"), hc_m.get(va)]) } else { cons(sym("sar"), vec![sym("var"), wa]) }) });
            let op1 = (if al_truthy(&(in1)) { cons(sym("raw"), vec![sym("var"), rmap.get(vb)]) } else { (if hc_m.contains_key(vb) { cons(sym("raw"), vec![sym("imm-i"), hc_m.get(vb)]) } else { cons(sym("sar"), vec![sym("var"), wb]) }) });
            xa_air_r2u64_ex_prep_gc(tail(ks), gc_m, rmap, valtbl, hc_m, (if (al_truthy(&(f0)) && al_truthy(&(f1))) { map_put(fold_eq, eqv, true) } else { fold_eq }), (if (al_truthy(&(f0)) && al_truthy(&(f1))) { gc_or } else { (if al_truthy(&(in0)) { map_put(gc_or, orv, wb) } else { (if al_truthy(&(in1)) { map_put(gc_or, orv, wa) } else { gc_or }) }) }), map_put(gc_cmp, cdst, vec![cop, op0, op1]))
        }
    }
}

/// Populates `fold-eq` and `sar-sub` from verified `iset` entries.
// local
fn xa_air_r2u64_ex_prep_iset(ks: Val, is_m: Val, vb_m: Val, rmap: Val, fold_eq: Val, sar_sub: Val) -> Val {
    if ks.is_none() {
        cons(fold_eq, sar_sub)
    } else {
        let im = is_m.get(head(ks));
        let w = nth(5, im);
        xa_air_r2u64_ex_prep_iset(tail(ks), is_m, vb_m, rmap, map_put(fold_eq, nth(0, im), true), map_put(sar_sub, nth(1, im), rmap.get(vb_m.get(w))))
    }
}

/// Populates `ld-jmp` and `cold-unbox` maps for diamonds in `rmap`.
// local
fn xa_air_r2u64_ex_prep_dms(ks: Val, dm_m: Val, blocks: Vec<Val>, rmap: Val, in_m: Val, valtbl: Val, tid: i64, ld_jmp: Val, cold_un: Val) -> Val {
    if ks.is_none() {
        vec![ld_jmp, cold_un, tid]
    } else {
        let pnm = head(ks);
        if (!rmap.contains_key(pnm)) {
            xa_air_r2u64_ex_prep_dms(tail(ks), dm_m, blocks, rmap, in_m, valtbl, tid, ld_jmp, cold_un)
        } else {
            let dm = dm_m.get(pnm);
            let b = nth(0, dm);
            let cb = nth(2, dm);
            let jb = nth(3, dm);
            let slot = nth(4, dm);
            let jnm = (xa_air_blk_name(al_vec_ref(blocks, jb))).to_string();
            let lj1 = map_put(ld_jmp, b, vec![
                jnm,
                xa_air_r2u64_set_slot(nth(10, dm), slot, vec![sym("var"), nth(5, dm)], 0, None),
                nth(5, dm)
            ]);
            let ces = in_m.get(cb);
            if (pairp(ces) && pairp(tail(ces))) {
                let fr = xa_air_opt_fresh_var("_exu_", tid, valtbl);
                xa_air_r2u64_ex_prep_dms(tail(ks), dm_m, blocks, rmap, in_m, valtbl, tail(fr), lj1, map_put(cold_un, cb, vec![
                    nth(9, dm),
                    head(fr),
                    jnm,
                    xa_air_r2u64_set_slot(nth(11, dm), slot, vec![sym("var"), head(fr)], 0, None)
                ]))
            } else {
                xa_air_r2u64_ex_prep_dms(tail(ks), dm_m, blocks, rmap, in_m, valtbl, tid, lj1, cold_un)
            }
        }
    }
}

/// Populates `cold-un` entries for surviving single-cold-pred `rt_b_i64_vec_ref` join params in `cr-m`.
// local
fn xa_air_r2u64_ex_prep_crs(ks: Val, cr_m: Val, blocks: Vec<Val>, rmap: Val, valtbl: Val, tid: i64, cold_un: Val) -> Val {
    if ks.is_none() {
        cons(cold_un, tid)
    } else {
        let pnm = head(ks);
        if (!rmap.contains_key(pnm)) {
            xa_air_r2u64_ex_prep_crs(tail(ks), cr_m, blocks, rmap, valtbl, tid, cold_un)
        } else {
            let cr = cr_m.get(pnm);
            let fr = xa_air_opt_fresh_var("_exu_", tid, valtbl);
            let jnm = (xa_air_blk_name(al_vec_ref(blocks, nth(4, cr)))).to_string();
            xa_air_r2u64_ex_prep_crs(tail(ks), cr_m, blocks, rmap, valtbl, tail(fr), map_put(cold_un, nth(0, cr), vec![
                nth(1, cr),
                head(fr),
                jnm,
                xa_air_r2u64_set_slot(nth(3, cr), nth(2, cr), vec![sym("var"), head(fr)], 0, None)
            ]))
        }
    }
}

/// Rewrites all blocks for Sub-Pass 2 (`xa-air-r2u64-exact-unbox-fn`).
// local
fn xa_air_r2u64_ex_rw_blks(blocks: Vec<Val>, b: i64, nb: i64, blkidx: Val, rmap: Val, rmx: Val, hc_m: Val, valtbl: Val, jf: Val, sar_sub: Val, gc_or: Val, gc_cmp: Val, ld_jmp: Val, cold_un: Val, tid: i64, acc: Val) -> Val {
    if (b >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let blk = al_vec_ref(blocks, b);
        let nps = xa_air_r2u64_ex_rw_ps(xa_air_blk_params(blk), rmap, None);
        let cu = cold_un.get(b);
        let lj = ld_jmp.get(b);
        let tm = xa_air_blk_term(blk);
        let ir = xa_air_r2u64_ex_rw_is(xa_air_blk_insts(blk), 0, xa_air_blk_insts(blk).len(), rmap, hc_m, valtbl, HashMap::new(), sar_sub, gc_or, gc_cmp, (if cu.is_none() { None } else { cons(nth(0, cu), nth(1, cu)) }), tid, None);
        let tm0 = (if (!lj.is_none()) { xa_air_mk_term(
            "jump",
            vec![vec![sym("blk-ref"), nth(0, lj), nth(1, lj)]],
            xa_air_term_src(tm),
            xa_air_term_attrs(tm)
        ) } else { (if (!cu.is_none()) { xa_air_mk_term(
            "jump",
            vec![vec![sym("blk-ref"), nth(2, cu), nth(3, cu)]],
            xa_air_term_src(tm),
            xa_air_term_attrs(tm)
        ) } else { (if jf.contains_key(b) { xa_air_mk_term(
            "jump",
            vec![vec![sym("blk-ref"), jf.get(b), None]],
            xa_air_term_src(tm),
            xa_air_term_attrs(tm)
        ) } else { tm }) }) });
        let tr = if tm0.is_none() {
            None
        } else {
            xa_air_r2u64_ex_rw_tops(xa_air_term_args(tm0), blkidx, blocks, rmx, hc_m, valtbl, tail(ir), None, None)
        };
        let iv1 = if (tr.is_none() || (nth(1, tr)).is_none()) {
            head(ir)
        } else {
            xa_air_list_to_vec(
                xa_append_fast(
                    reverse(xa_air_opt_gvn_prefix(head(ir), 0, head(ir).len(), None)),
                    reverse(nth(1, tr))
                )
            )
        };
        let ntm = if tm0.is_none() {
            None
        } else {
            xa_air_mk_term(xa_air_term_op(tm0), nth(0, tr), xa_air_term_src(tm0), xa_air_term_attrs(tm0))
        };
        xa_air_r2u64_ex_rw_blks(blocks, al_wrap((b + 1)), nb, blkidx, rmap, rmx, hc_m, valtbl, jf, sar_sub, gc_or, gc_cmp, ld_jmp, cold_un, (if tr.is_none() { tail(ir) } else { nth(2, tr) }), cons(xa_air_mk_blk(b, xa_air_blk_name(blk), nps, iv1, ntm, xa_air_blk_attrs(blk)), acc))
    }
}

/// Adds identity `rmap` entries for the already-raw slot args of `ld-jmp` (field 2) / `cold-un` (field 1) rewrites.
// local
fn xa_air_r2u64_ex_raw_ids(ks: Val, m: Val, fi: i64, rmap: Val) -> Val {
    if ks.is_none() {
        rmap
    } else {
        let rn = nth(fi, m.get(head(ks)));
        xa_air_r2u64_ex_raw_ids(tail(ks), m, fi, map_put(rmap, rn, rn))
    }
}

/// Seeds `w-m` with keys `ks` mapped to tag `tg`.
// local
fn xa_air_r2u64_ex_seed_dms(ks: Val, tg: Val, w_m: Val) -> Val {
    if ks.is_none() {
        w_m
    } else {
        xa_air_r2u64_ex_seed_dms(tail(ks), tg, map_put(w_m, head(ks), tg))
    }
}

/// Fixed-point growth loop for Exact-64-bit web `w-m`.
// local
fn xa_air_r2u64_ex_grow_fp(blocks: Vec<Val>, nb: i64, in_m: Val, inst_tgts: Val, fact_m: Val, valtbl: Val, hc_m: Val, w_m: Val, rem: i64) -> Val {
    if (rem <= 0) {
        w_m
    } else {
        let r = xa_air_r2u64_ex_grow_blks(blocks, 0, nb, in_m, inst_tgts, fact_m, valtbl, hc_m, w_m, None);
        if (!al_truthy(&(tail(r)))) {
            head(r)
        } else {
            xa_air_r2u64_ex_grow_fp(blocks, nb, in_m, inst_tgts, fact_m, valtbl, hc_m, head(r), al_wrap((rem - 1)))
        }
    }
}

/// Sub-pass 2: full-64-bit exact raw-i64 unboxing of `i64-vec-ref` -> `l.select`/phi -> `i64-vec-set` & generic `<`/`=`.
// local
fn xa_air_r2u64_exact_unbox_fn(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    if ((nb < 4) || (!al_truthy(&(xa_air_r2u64_can_rt_call_p(fn_))))) {
        fn_
    } else {
        let blkidx = xa_air_fn_blkidx(fn_);
        let valtbl = xa_air_fn_valtbl(fn_);
        let inst_tgts = xa_air_dbp_inst_tgts_blks(blocks, 0, nb, HashMap::new());
        let fact_m = xa_air_uiv_fact_refs(
            fn_,
            blocks,
            0,
            nb,
            xa_air_dbp_mark_pfacts(xa_air_fn_params(fn_), HashMap::new())
        );
        let in_m = xa_air_r2u64_in_edges(blocks, 0, nb, blkidx, HashMap::new());
        let dm0 = xa_air_r2u64_find_dms(blocks, 0, nb, blkidx, inst_tgts, fact_m, in_m, HashMap::new());
        if (dm0.len() == 0) {
            fn_
        } else {
            let cr0 = xa_air_r2u64_ex_cold_refs(blocks, 0, nb, in_m, inst_tgts, fact_m, dm0, HashMap::new());
            let sc = xa_air_r2u64_scan_blks(blocks, 0, nb, HashMap::new(), HashMap::new(), HashMap::new());
            let def0 = nth(0, sc);
            let hc_m = nth(1, sc);
            let vb_m = nth(2, sc);
            let w0 = xa_air_r2u64_ex_seed_dms(map_keys(cr0), sym("cr"), xa_air_r2u64_ex_seed_dms(map_keys(dm0), sym("dm"), HashMap::new()));
            let wg = xa_air_r2u64_ex_grow_fp(blocks, nb, in_m, inst_tgts, fact_m, valtbl, hc_m, w0, 8);
            let fp = xa_air_r2u64_ex_fixpoint(blocks, nb, blkidx, in_m, dm0, def0, vb_m, valtbl, hc_m, xa_air_r2u64_tq_blks(blocks, 0, nb, HashMap::new(), HashMap::new()), wg, 8);
            let wf = nth(0, fp);
            if (wf.len() == 0) {
                fn_
            } else {
                let rm_r = xa_air_r2u64_ex_alloc_raw(map_keys(wf), valtbl, 0, HashMap::new());
                let rmap = head(rm_r);
                let tid0 = tail(rm_r);
                let ir = xa_air_r2u64_ex_prep_iset(map_keys(nth(2, fp)), nth(2, fp), vb_m, rmap, HashMap::new(), HashMap::new());
                let gr = xa_air_r2u64_ex_prep_gc(map_keys(nth(1, fp)), nth(1, fp), rmap, valtbl, hc_m, head(ir), HashMap::new(), HashMap::new());
                let dr = xa_air_r2u64_ex_prep_dms(map_keys(dm0), dm0, blocks, rmap, in_m, valtbl, tid0, HashMap::new(), HashMap::new());
                let cu = xa_air_r2u64_ex_prep_crs(map_keys(cr0), cr0, blocks, rmap, valtbl, nth(2, dr), nth(1, dr));
                let rmx = xa_air_r2u64_ex_raw_ids(map_keys(head(cu)), head(cu), 1, xa_air_r2u64_ex_raw_ids(map_keys(nth(0, dr)), nth(0, dr), 2, rmap));
                let eqb = xa_air_r2u64_eqb(
                    map_keys(nth(1, fp)),
                    nth(1, fp),
                    0,
                    blocks,
                    blkidx,
                    def0,
                    vb_m,
                    hc_m,
                    HashMap::new()
                );
                let gp = xa_air_r2u64_gplan(
                    map_keys(nth(1, fp)),
                    nth(1, fp),
                    eqb,
                    rmap,
                    valtbl,
                    hc_m,
                    def0,
                    xa_air_r2u64_ucnt_blks(blocks, 0, nb, 0, HashMap::new()),
                    xa_air_r2u64_gvc(map_keys(nth(1, fp)), nth(1, fp), eqb, HashMap::new()),
                    xa_air_r2u64_eqb(
                        map_keys(nth(2, fp)),
                        nth(2, fp),
                        1,
                        blocks,
                        blkidx,
                        def0,
                        vb_m,
                        hc_m,
                        HashMap::new()
                    ),
                    HashMap::new()
                );
                let nblks = xa_air_r2u64_ex_rw_blks(blocks, 0, nb, blkidx, rmap, rmx, hc_m, valtbl, head(gp), tail(ir), tail(gp), nth(2, gr), nth(0, dr), head(cu), tail(cu), None);
                xa_air_opt_drop_dead_bp_fn(xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn_, nblks)))
            }
        }
    }
}

/// True when edge `p -> b` dominates `b` (`idom[b] == p`, single arm of `p` enters `b`, all other preds are back-edges).
// local
fn xa_air_r2u64_edge_dom_p(p: i64, b: i64, blocks: Vec<Val>, blkidx: Val, in_m: Val, idom: Val, nb: i64) -> Val {
    if (!(idom.get(b) == p)) {
        None
    } else {
        let tm = xa_air_blk_term(al_vec_ref(blocks, p));
        let tas = (if tm.is_none() { None } else { xa_air_term_args(tm) });
        let b1 = (
            (!tm.is_none()) &&
            (
                (xa_air_term_op(tm).to_string() == "br") &&
                (
                    (xa_list_len(tas) == 3) &&
                    (
                        al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) &&
                        (
                            al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")) &&
                            (!((xa_air_v_op_arg1(nth(1, tas))).to_string() == (xa_air_v_op_arg1(nth(2, tas))).to_string()))
                        )
                    )
                )
            )
        );
        if al_truthy(&(b1)) {
            xa_air_r2u64_other_preds_dom(in_m.get(b), p, b, idom, nb)
        } else {
            None
        }
    }
}

/// True when every incoming edge `(q . _)` with `q != p` is dominated by `b`.
// local
fn xa_air_r2u64_other_preds_dom(es: Val, p: i64, b: i64, idom: Val, nb: i64) -> Val {
    if es.is_none() {
        true
    } else if (head(head(es)) == p) {
        xa_air_r2u64_other_preds_dom(tail(es), p, b, idom, nb)
    } else if al_truthy(&(xa_air_r1_dom_p(b, head(head(es)), idom, nb))) {
        xa_air_r2u64_other_preds_dom(tail(es), p, b, idom, nb)
    } else {
        None
    }
}

/// True when `op` is one of the six signed/equality AIR-L integer comparisons.
// local
fn xa_air_r2u64_scmp_p(op: Val) -> Val {
    (
        (op == "l.lt") ||
        ((op == "l.le") || ((op == "l.gt") || ((op == "l.ge") || ((op == "l.eq") || (op == "l.ne")))))
    )
}

/// Resolves an operand `opnd` to its proven `fit61` raw `i64` form via `raw-m` or multiple-of-8 `imm-i`.
// local
fn xa_air_r2u64_res_raw(opnd: Val, raw_m: Val) -> Val {
    let tg = xa_air_v_op_tag(opnd);
    if al_eq(tg, sym("var")) {
        raw_m.get(xa_air_v_op_arg1(opnd))
    } else if al_eq(tg, sym("imm-i")) {
        let c = xa_air_v_op_arg1(opnd);
        if (numberp(c) &&
            (!f64p(c)) &&
            (al_mod(c, 8) == 0) &&
            al_truthy(&(xa_air_l_fixnum_fits(al_div(c, 8))))) {
            vec![sym("imm-i"), al_div(c, 8)]
        } else {
            None
        }
    } else {
        None
    }
}

/// Builds a canonical key for `(l.select c ra rb)` GVN in `sel-m`.
// local
fn xa_air_r2u64_sel_key(co: Val, ra: Val, rb: Val) -> Val {
    let k0 = xa_air_r2ss_op_key(co);
    let k1 = xa_air_r2ss_op_key(ra);
    let k2 = xa_air_r2ss_op_key(rb);
    if (k0.is_none() || k1.is_none() || k2.is_none()) {
        None
    } else {
        concat(k0, concat("|", concat(k1, concat("|", k2))))
    }
}

/// Prescans one block's instructions for `fit61-m`, `has-cand`, `vb-u`, `def-m`, and hot non-eliminable uses `kt-m`.
// local
fn xa_air_r2u64_f61_pre_is(iv: Vec<Val>, i: i64, n: i64, valtbl: Val, hot_p: Val, fit61_m: Val, vb_m: Val, s3_m: Val, vb_u: Val, def_m: Val, kt_m: Val, cand: Val) -> Val {
    if (i >= n) {
        vec![fit61_m, vb_m, s3_m, vb_u, def_m, kt_m, cand]
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
        let ds = xa_air_inst_dsts(ins);
        let as_ = xa_air_inst_args(ins);
        let na = xa_list_len(as_);
        let one = (pairp(ds) && tail(ds).is_none());
        let d0 = (if al_truthy(&(one)) { xa_air_v_dst_name(head(ds)) } else { None });
        let dm1 = (if al_truthy(&(one)) { map_put(def_m, d0, ins) } else { def_m });
        let kt1 = if ((!al_truthy(&(hot_p))) ||
                (op == "l.fix.word") ||
                (op == "l.select") ||
                al_truthy(&(xa_air_r2u64_scmp_p(op))) ||
                ((op == "l.sar") && (na == 2) && (nth(1, as_) == vec![sym("imm-i"), 3])) ||
                ((op == "l.and") &&
                    (na == 2) &&
                    ((nth(0, as_) == vec![sym("imm-i"), 7]) || (nth(1, as_) == vec![sym("imm-i"), 7])))) {
            kt_m
        } else {
            xa_air_r2u64_mark_ops(as_, kt_m)
        };
        let vm1 = if (al_truthy(&(one)) &&
                (op == "l.val.bits") &&
                pairp(as_) &&
                al_eq(xa_air_v_op_tag(head(as_)), sym("var"))) {
            map_put(vb_m, d0, xa_air_v_op_arg1(head(as_)))
        } else {
            vb_m
        };
        let s31 = if (al_truthy(&(one)) &&
                (op == "l.sar") &&
                (na == 2) &&
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                (nth(1, as_) == vec![sym("imm-i"), 3]) &&
                vm1.contains_key(xa_air_v_op_arg1(nth(0, as_)))) {
            map_put(s3_m, d0, vm1.get(xa_air_v_op_arg1(nth(0, as_))))
        } else {
            s3_m
        };
        let vu1 = if ((((op == "l.storex") && (na >= 5)) || ((op == "l.store") && (na == 4))) &&
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
                ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "i64") &&
                al_truthy(&({
                    let vo = nth(al_wrap((na - 1)), as_);
                    (al_eq(xa_air_v_op_tag(vo), sym("var")) && s31.contains_key(xa_air_v_op_arg1(vo)))
                }))) {
            map_put(vb_u, s31.get(xa_air_v_op_arg1(nth(al_wrap((na - 1)), as_))), true)
        } else {
            vb_u
        };
        let is_ext = if al_truthy(&(one)) {
            if (xa_air_v_dst_type(head(ds)).to_string() == "i64") {
                if ((op == "l.sext") || (op == "l.zext")) {
                    if (na == 2) {
                        {
                            let w = xa_air_opt_kb_width(xa_air_v_op_type(nth(1, as_), valtbl));
                            ((w >= 8) && (w <= 32))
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
        let is_f61 = if al_truthy(&(is_ext)) {
            is_ext
        } else {
            if al_truthy(&(one)) {
                if (xa_air_v_dst_type(head(ds)).to_string() == "i64") {
                    (if ((op == "l.sar") && (na == 2) && al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i"))) { {
                        let k = xa_air_v_op_arg1(nth(1, as_));
                        (numberp(k) && ((!f64p(k)) && ((k >= 3) && (k <= 63))))
                    } } else { (if ((op == "l.shr") && (na == 2) && al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i"))) { {
                        let k = xa_air_v_op_arg1(nth(1, as_));
                        (numberp(k) && ((!f64p(k)) && ((k >= 4) && (k <= 63))))
                    } } else { (if ((op == "l.and") && (na == 2)) { {
                        let k = (if al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) { xa_air_v_op_arg1(nth(1, as_)) } else { (if al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-i")) { xa_air_v_op_arg1(nth(0, as_)) } else { None }) });
                        (numberp(k) && ((!f64p(k)) && ((k >= 0) && (k <= 1152921504606846975))))
                    } } else { None }) }) })
                } else {
                    None
                }
            } else {
                None
            }
        };
        let f1 = if al_truthy(&(is_f61)) {
            map_put(fit61_m, d0, (if al_truthy(&(is_ext)) { sym("ext") } else { true }))
        } else {
            fit61_m
        };
        let c1 = if al_truthy(&(cand)) {
            cand
        } else {
            if (!xa_air_r2u64_match_mul8(ins).is_none()) {
                true
            } else {
                if al_truthy(&(one)) {
                    (
                        (op == "l.shl") &&
                        (
                            (na == 2) &&
                            (
                                (nth(1, as_) == vec![sym("imm-i"), 3]) &&
                                (
                                    al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                                    al_eq(f1.get(xa_air_v_op_arg1(nth(0, as_))), sym("ext"))
                                )
                            )
                        )
                    )
                } else {
                    None
                }
            }
        };
        xa_air_r2u64_f61_pre_is(iv, al_wrap((i + 1)), n, valtbl, hot_p, f1, vm1, s31, vu1, dm1, kt1, c1)
    }
}

/// Prescans all blocks for Sub-Pass 3 (`fit61-m`, `vb-u`, `def-m`, `mul8-e`, `fix-e`, `cand`, `has-lh`, `kt-m`).
// local
fn xa_air_r2u64_f61_prescan(blocks: Vec<Val>, b: i64, nb: i64, blkidx: Val, valtbl: Val, fit61_m: Val, vb_m: Val, s3_m: Val, vb_u: Val, def_m: Val, kt_m: Val, m8_e: Val, fx_e: Val, cand: Val, has_lh: Val) -> Val {
    if (b >= nb) {
        vec![fit61_m, vb_u, def_m, m8_e, fx_e, cand, has_lh, kt_m]
    } else {
        let blk = al_vec_ref(blocks, b);
        let iv = xa_air_blk_insts(blk);
        let ni = iv.len();
        let bat = xa_air_blk_attrs(blk);
        let hot_p = (!(al_truthy(&(xa_air_v_has_attr_p(bat, "cold"))) ||
            al_truthy(&(xa_air_v_has_attr_p(bat, "pwf-cold")))));
        let r = xa_air_r2u64_f61_pre_is(iv, 0, ni, valtbl, hot_p, fit61_m, vb_m, s3_m, vb_u, def_m, kt_m, cand);
        let tm = xa_air_blk_term(blk);
        let tas = (if tm.is_none() { None } else { xa_air_term_args(tm) });
        let br_ok = (
            (!tm.is_none()) &&
            (
                (xa_air_term_op(tm).to_string() == "br") &&
                (
                    (xa_list_len(tas) == 3) &&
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
        let cv = (if al_truthy(&(br_ok)) { xa_air_v_op_arg1(nth(0, tas)) } else { None });
        let tb = if al_truthy(&(br_ok)) {
            blkidx.get((xa_air_v_op_arg1(nth(1, tas))).to_string())
        } else {
            None
        };
        let fb = if al_truthy(&(br_ok)) {
            blkidx.get((xa_air_v_op_arg1(nth(2, tas))).to_string())
        } else {
            None
        };
        let m8 = if (al_truthy(&(br_ok)) && (!fb.is_none()) && (xa_air_v_op_arg2(nth(2, tas))).is_none()) {
            xa_air_r2u64_find_mul8(iv, 0, ni, cv)
        } else {
            None
        };
        let m8e1 = (if (!m8.is_none()) { map_put(m8_e, b, vec![nth(0, m8), nth(2, m8), fb]) } else { m8_e });
        let fxe1 = if (al_truthy(&(br_ok)) && (!tb.is_none())) {
            {
                let vs = xa_air_r2u64_match_fixchk(cv, nth(4, r));
                if vs.is_none() {
                    fx_e
                } else {
                    map_put(fx_e, b, cons(tb, vs))
                }
            }
        } else {
            fx_e
        };
        let hl1 = (if al_truthy(&(has_lh)) { has_lh } else { xa_air_v_has_attr_p(bat, "loop-header") });
        xa_air_r2u64_f61_prescan(blocks, al_wrap((b + 1)), nb, blkidx, valtbl, nth(0, r), nth(1, r), nth(2, r), nth(3, r), nth(4, r), nth(5, r), m8e1, fxe1, nth(6, r), hl1)
    }
}

/// Matches `cv = (l.eq (l.and x 7) 0)` where `x` is `(l.val.bits v)` or `(l.or (l.val.bits v0) (l.val.bits v1))`.
/// Returns list of `(v . bits-var)` pairs proven fixnum when `cv` is true, else nil.
// local
fn xa_air_r2u64_match_fixchk(cv: Val, def_m: Val) -> Val {
    let di = def_m.get(cv);
    let andv = (if di.is_none() { None } else { xa_air_r2u64_ins_bin(di, "l.eq", vec![sym("imm-i"), 0]) });
    let ai = (if andv.is_none() { None } else { def_m.get(andv) });
    let src = (if ai.is_none() { None } else { xa_air_r2u64_ins_bin(ai, "l.and", vec![sym("imm-i"), 7]) });
    let si = (if src.is_none() { None } else { def_m.get(src) });
    if si.is_none() {
        None
    } else {
        let op = xa_air_opt_licm_opstr(xa_air_inst_op(si));
        let as_ = xa_air_inst_args(si);
        if ((op == "l.val.bits") && pairp(as_) && al_eq(xa_air_v_op_tag(head(as_)), sym("var"))) {
            vec![cons(xa_air_v_op_arg1(head(as_)), src)]
        } else if ((op == "l.or") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))) {
            let b0 = xa_air_v_op_arg1(nth(0, as_));
            let b1 = xa_air_v_op_arg1(nth(1, as_));
            let i0 = def_m.get(b0);
            let i1 = def_m.get(b1);
            let v0 = if (al_truthy(&(i0)) &&
                    (xa_air_opt_licm_opstr(xa_air_inst_op(i0)) == "l.val.bits") &&
                    pairp(xa_air_inst_args(i0)) &&
                    al_eq(xa_air_v_op_tag(head(xa_air_inst_args(i0))), sym("var"))) {
                xa_air_v_op_arg1(head(xa_air_inst_args(i0)))
            } else {
                None
            };
            let v1 = if (al_truthy(&(i1)) &&
                    (xa_air_opt_licm_opstr(xa_air_inst_op(i1)) == "l.val.bits") &&
                    pairp(xa_air_inst_args(i1)) &&
                    al_eq(xa_air_v_op_tag(head(xa_air_inst_args(i1))), sym("var"))) {
                xa_air_v_op_arg1(head(xa_air_inst_args(i1)))
            } else {
                None
            };
            if (al_truthy(&(v0)) && al_truthy(&(v1))) {
                vec![cons(v0, b0), cons(v1, b1)]
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Seeds entry `fix-m`, entry `kv_raw` pre-untagging (prepended at blk 0 start), and entry `fix-edge` `kv_raw` (appended at blk 0 end).
// local
fn xa_air_r2u64_f61_entry_seeds(ps: Val, vb_u: Val, fx0: Val, blocks: Vec<Val>, blkidx: Val, in_m: Val, idom: Val, nb: i64, valtbl: Val, tid: i64, raw0: Val, fix0: Val, kve: Val, head0: Val) -> Val {
    if pairp(ps) {
        let p = head(ps);
        let pn = xa_air_v_param_name(p);
        let pty = xa_air_v_param_type(p).to_string();
        let isfix = (if (pty == "val") { xa_air_v_has_fact_p(xa_air_v_param_facts(p), "fix") } else { None });
        if (al_truthy(&(isfix)) && vb_u.contains_key(pn)) {
            let f1 = xa_air_opt_fresh_var("_f61b_", tid, valtbl);
            let f2 = xa_air_opt_fresh_var("_f61r_", tail(f1), valtbl);
            let i1 = xa_air_mk_inst(
                vec![vec![head(f1), "i64"]],
                "l.val.bits",
                vec![vec![sym("var"), pn]],
                None,
                None,
                None
            );
            let i2 = xa_air_mk_inst(
                vec![vec![head(f2), "i64"]],
                "l.sar",
                vec![vec![sym("var"), head(f1)], vec![sym("imm-i"), 3]],
                None,
                None,
                None
            );
            xa_air_r2u64_f61_entry_seeds(tail(ps), vb_u, fx0, blocks, blkidx, in_m, idom, nb, valtbl, tail(f2), map_put(map_put(raw0, pn, vec![sym("var"), head(f2)]), head(f1), vec![sym("var"), head(f2)]), map_put(fix0, pn, true), kve, cons(i2, cons(i1, head0)))
        } else {
            xa_air_r2u64_f61_entry_seeds(tail(ps), vb_u, fx0, blocks, blkidx, in_m, idom, nb, valtbl, tid, raw0, (if al_truthy(&(isfix)) { map_put(fix0, pn, true) } else { fix0 }), kve, head0)
        }
    } else if ((!fx0.is_none()) &&
        al_truthy(&(xa_air_r2u64_edge_dom_p(0, head(fx0), blocks, blkidx, in_m, idom, nb)))) {
        xa_air_r2u64_f61_entry_fxe(tail(fx0), head(fx0), vb_u, valtbl, tid, raw0, fix0, kve, head0, None)
    } else {
        vec![raw0, fix0, kve, head0, None, tid]
    }
}

/// Emits `l.sar b 3` at end of entry block for each `(v . b)` checked fixnum on dominating edge `0 -> ok-b` with a `sar 3` use.
// local
fn xa_air_r2u64_f61_entry_fxe(vps: Val, ok_b: i64, vb_u: Val, valtbl: Val, tid: i64, raw0: Val, fix0: Val, kve: Val, head0: Val, tail0: Val) -> Val {
    if vps.is_none() {
        vec![raw0, fix0, kve, head0, tail0, tid]
    } else {
        let vp = head(vps);
        let v = head(vp);
        let b = tail(vp);
        if (raw0.contains_key(v) || (!vb_u.contains_key(v))) {
            xa_air_r2u64_f61_entry_fxe(tail(vps), ok_b, vb_u, valtbl, tid, raw0, fix0, kve, head0, tail0)
        } else {
            let fr = xa_air_opt_fresh_var("_f61k_", tid, valtbl);
            let ins = xa_air_mk_inst(
                vec![vec![head(fr), "i64"]],
                "l.sar",
                vec![vec![sym("var"), b], vec![sym("imm-i"), 3]],
                None,
                None,
                None
            );
            xa_air_r2u64_f61_entry_fxe(tail(vps), ok_b, vb_u, valtbl, tail(fr), raw0, fix0, map_put(kve, ok_b, cons(vec![v, b, head(fr)], kve.get(ok_b))), head0, cons(ins, tail0))
        }
    }
}

/// Applies `kv-edge` seeds for block `b` into `(raw0 . fix0)`.
// local
fn xa_air_r2u64_f61_apply_kve(ks: Val, raw0: Val, fix0: Val) -> Val {
    if ks.is_none() {
        cons(raw0, fix0)
    } else {
        let it = head(ks);
        xa_air_r2u64_f61_apply_kve(tail(ks), map_put(map_put(raw0, nth(0, it), vec![sym("var"), nth(2, it)]), nth(1, it), vec![sym("var"), nth(2, it)]), map_put(fix0, nth(0, it), true))
    }
}

/// Adds `(v . b)` fix-edge pairs into `fix0`.
// local
fn xa_air_r2u64_f61_add_fix(vps: Val, fix0: Val) -> Val {
    if vps.is_none() {
        fix0
    } else {
        xa_air_r2u64_f61_add_fix(tail(vps), map_put(fix0, head(head(vps)), true))
    }
}

/// True when every syntactic predecessor in `es` is already in `ex-fix` (all preds visited before join `b`).
// local
fn xa_air_r2u64_all_preds_vis(es: Val, ex_fix: Val) -> Val {
    if es.is_none() {
        true
    } else if (!ex_fix.contains_key(head(head(es)))) {
        None
    } else {
        xa_air_r2u64_all_preds_vis(tail(es), ex_fix)
    }
}

/// Checks whether join-block param `p` at `slot` can be unboxed across all incoming edges `es`.
/// Returns `(list edge-plan any-hot-raw)` where `edge-plan` is list of `(pred-bid . ('raw op) | ('cold-unbox val-op))`, or nil.
// local
fn xa_air_r2u64_f61_join_plan(es: Val, slot: i64, pty: Val, blocks: Vec<Val>, ex_raw: Val, ex_fix: Val, plan: Val, hot_raw: Val) -> Val {
    if es.is_none() {
        if al_truthy(&(hot_raw)) {
            reverse(plan)
        } else {
            None
        }
    } else {
        let e = head(es);
        let pb = head(e);
        let a = nth(slot, tail(e));
        let cold_p = al_or(
            xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, pb)), "cold"),
            || xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, pb)), "pwf-cold")
        );
        let ra = xa_air_r2u64_res_raw(a, ex_raw.get(pb));
        if (!ra.is_none()) {
            xa_air_r2u64_f61_join_plan(tail(es), slot, pty, blocks, ex_raw, ex_fix, cons(cons(pb, cons(sym("raw"), ra)), plan), (if al_truthy(&(hot_raw)) { hot_raw } else { (!al_truthy(&(cold_p))) }))
        } else if (al_truthy(&(cold_p)) &&
            (pty == "val") &&
            al_eq(xa_air_v_op_tag(a), sym("var")) &&
            ex_fix.get(pb).contains_key(xa_air_v_op_arg1(a))) {
            xa_air_r2u64_f61_join_plan(tail(es), slot, pty, blocks, ex_raw, ex_fix, cons(cons(pb, cons(sym("unbox"), a)), plan), hot_raw)
        } else {
            None
        }
    }
}

/// Commits a join-block unbox plan: appends `p_raw` to `add-ps`, edge args to `edge-app`, and cold unbox ops to `prep-m`.
// local
fn xa_air_r2u64_f61_commit_plan(plan: Val, b: i64, valtbl: Val, tid: i64, eapp: Val, prep_m: Val) -> Val {
    if plan.is_none() {
        vec![eapp, prep_m, tid]
    } else {
        let it = head(plan);
        let pb = head(it);
        let ek = concat(number_to_string(pb), concat(">", number_to_string(b)));
        let spec = tail(it);
        if al_eq(head(spec), sym("raw")) {
            xa_air_r2u64_f61_commit_plan(tail(plan), b, valtbl, tid, map_put(eapp, ek, cons(tail(spec), eapp.get(ek))), prep_m)
        } else {
            let f1 = xa_air_opt_fresh_var("_f61cb_", tid, valtbl);
            let f2 = xa_air_opt_fresh_var("_f61cr_", tail(f1), valtbl);
            let i1 = xa_air_mk_inst(vec![vec![head(f1), "i64"]], "l.val.bits", vec![tail(spec)], None, None, None);
            let i2 = xa_air_mk_inst(
                vec![vec![head(f2), "i64"]],
                "l.sar",
                vec![vec![sym("var"), head(f1)], vec![sym("imm-i"), 3]],
                None,
                None,
                None
            );
            xa_air_r2u64_f61_commit_plan(tail(plan), b, valtbl, tail(f2), map_put(eapp, ek, cons(vec![sym("var"), head(f2)], eapp.get(ek))), map_put(prep_m, pb, cons(i2, cons(i1, prep_m.get(pb)))))
        }
    }
}

/// Unboxes eligible join-block params of block `b`, updating `raw0`, `fix0`, `add-ps`, `eapp`, `prep-m`, `tid`.
// local
fn xa_air_r2u64_f61_join_ps(ps: Val, slot: i64, b: i64, es: Val, blocks: Vec<Val>, fact_m: Val, ex_raw: Val, ex_fix: Val, valtbl: Val, raw0: Val, fix0: Val, aps: Val, eapp: Val, prep_m: Val, tid: i64, chg: Val) -> Val {
    if ps.is_none() {
        vec![raw0, fix0, aps, eapp, prep_m, tid, chg]
    } else {
        let p = head(ps);
        let pn = xa_air_v_param_name(p);
        let pty = xa_air_v_param_type(p).to_string();
        let ok0 = (((pty == "val") || (pty == "i64")) && ((!fact_m.contains_key(pn)) && (!raw0.contains_key(pn))));
        let plan = if al_truthy(&(ok0)) {
            xa_air_r2u64_f61_join_plan(es, slot, pty, blocks, ex_raw, ex_fix, None, None)
        } else {
            None
        };
        if plan.is_none() {
            xa_air_r2u64_f61_join_ps(tail(ps), al_wrap((slot + 1)), b, es, blocks, fact_m, ex_raw, ex_fix, valtbl, raw0, fix0, aps, eapp, prep_m, tid, chg)
        } else {
            let fr = xa_air_opt_fresh_var("_f61p_", tid, valtbl);
            let pr = head(fr);
            let cr = xa_air_r2u64_f61_commit_plan(plan, b, valtbl, tail(fr), eapp, prep_m);
            xa_air_r2u64_f61_join_ps(tail(ps), al_wrap((slot + 1)), b, es, blocks, fact_m, ex_raw, ex_fix, valtbl, map_put(raw0, pn, vec![sym("var"), pr]), (if (pty == "val") { map_put(fix0, pn, true) } else { fix0 }), map_put(aps, b, cons(vec![pr, "i64", None], aps.get(b))), nth(0, cr), nth(1, cr), nth(2, cr), true)
        }
    }
}

/// Checks whether join param `psel` equals `(l.select pc pa pb)` on every incoming edge `es` (seeds `sel0` for `lb_21`).
// local
fn xa_air_r2u64_f61_edge_sel_eq(es: Val, ssel: i64, sc: i64, sa: i64, sb: i64, def_m: Val) -> Val {
    if es.is_none() {
        true
    } else {
        let ea = tail(head(es));
        let os = nth(ssel, ea);
        let oc = nth(sc, ea);
        let oa = nth(sa, ea);
        let ob = nth(sb, ea);
        let di = (if al_eq(xa_air_v_op_tag(os), sym("var")) { def_m.get(xa_air_v_op_arg1(os)) } else { None });
        if ((!di.is_none()) &&
            (xa_air_opt_licm_opstr(xa_air_inst_op(di)) == "l.select") &&
            (xa_list_len(xa_air_inst_args(di)) == 3) &&
            (nth(0, xa_air_inst_args(di)) == oc) &&
            (nth(1, xa_air_inst_args(di)) == oa) &&
            (nth(2, xa_air_inst_args(di)) == ob)) {
            xa_air_r2u64_f61_edge_sel_eq(tail(es), ssel, sc, sa, sb, def_m)
        } else {
            None
        }
    }
}

/// Seeds `sel0` at join block `b` when a param `p_sel` is `(l.select p_c p_a p_b)` across every incoming edge.
// local
fn xa_air_r2u64_f61_seed_jsel(ps: Val, i: i64, all_ps: Val, es: Val, def_m: Val, raw0: Val, sel0: Val) -> Val {
    if ps.is_none() {
        sel0
    } else {
        let p = head(ps);
        let pn = xa_air_v_param_name(p);
        let rs = raw0.get(pn);
        if (pairp(rs) && al_eq(xa_air_v_op_tag(rs), sym("var"))) {
            let ea0 = tail(head(es));
            let os = nth(i, ea0);
            let di = (if al_eq(xa_air_v_op_tag(os), sym("var")) { def_m.get(xa_air_v_op_arg1(os)) } else { None });
            if ((!di.is_none()) &&
                (xa_air_opt_licm_opstr(xa_air_inst_op(di)) == "l.select") &&
                (xa_list_len(xa_air_inst_args(di)) == 3) &&
                al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(di))), sym("var")) &&
                al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(di))), sym("var")) &&
                al_eq(xa_air_v_op_tag(nth(2, xa_air_inst_args(di))), sym("var"))) {
                let as_ = xa_air_inst_args(di);
                let sc = xa_air_r2u64_find_slot(ea0, xa_air_v_op_arg1(nth(0, as_)), 0);
                let sa = xa_air_r2u64_find_slot(ea0, xa_air_v_op_arg1(nth(1, as_)), 0);
                let sb = xa_air_r2u64_find_slot(ea0, xa_air_v_op_arg1(nth(2, as_)), 0);
                if ((sc >= 0) &&
                    (sa >= 0) &&
                    (sb >= 0) &&
                    al_truthy(&(xa_air_r2u64_f61_edge_sel_eq(tail(es), i, sc, sa, sb, def_m)))) {
                    let pc = xa_air_v_param_name(nth(sc, all_ps));
                    let ra = raw0.get(xa_air_v_param_name(nth(sa, all_ps)));
                    let rb = raw0.get(xa_air_v_param_name(nth(sb, all_ps)));
                    let sk = if (al_truthy(&(ra)) && al_truthy(&(rb))) {
                        xa_air_r2u64_sel_key(vec![sym("var"), pc], ra, rb)
                    } else {
                        None
                    };
                    xa_air_r2u64_f61_seed_jsel(tail(ps), al_wrap((i + 1)), all_ps, es, def_m, raw0, (if sk.is_none() { sel0 } else { map_put(sel0, sk, xa_air_v_op_arg1(rs)) }))
                } else {
                    xa_air_r2u64_f61_seed_jsel(tail(ps), al_wrap((i + 1)), all_ps, es, def_m, raw0, sel0)
                }
            } else {
                xa_air_r2u64_f61_seed_jsel(tail(ps), al_wrap((i + 1)), all_ps, es, def_m, raw0, sel0)
            }
        } else {
            xa_air_r2u64_f61_seed_jsel(tail(ps), al_wrap((i + 1)), all_ps, es, def_m, raw0, sel0)
        }
    }
}

/// Rematerializes `val` operands in cold block `b` from their dominating `fit61` `raw-m` twins.
// local
fn xa_air_r2u64_f61_cold_ops(ops: Val, raw_m: Val, loc_def: Val, fact_m: Val, valtbl: Val, remat: Val, tid: i64, prep: Val, acc: Val, chg: Val) -> Val {
    if ops.is_none() {
        vec![reverse(acc), remat, tid, prep, chg]
    } else {
        let op = head(ops);
        let tg = xa_air_v_op_tag(op);
        if (al_eq(tg, sym("var")) &&
            al_truthy(&({
                let vn = xa_air_v_op_arg1(op);
                (
                    raw_m.contains_key(vn) &&
                    (
                        (!loc_def.contains_key(vn)) &&
                        ((!fact_m.contains_key(vn)) && ((xa_air_v_op_type(op, valtbl)).to_string() == "val"))
                    )
                )
            }))) {
            let vn = xa_air_v_op_arg1(op);
            let hit = remat.get(vn);
            if (!hit.is_none()) {
                xa_air_r2u64_f61_cold_ops(tail(ops), raw_m, loc_def, fact_m, valtbl, remat, tid, prep, cons(vec![sym("var"), hit], acc), true)
            } else {
                let r = raw_m.get(vn);
                if al_eq(xa_air_v_op_tag(r), sym("imm-i")) {
                    let f1 = xa_air_opt_fresh_var("_f61c_", tid, valtbl);
                    let i1 = xa_air_mk_inst(vec![vec![head(f1), "val"]], "h.const", vec![r], vec!["fix"], None, None);
                    xa_air_r2u64_f61_cold_ops(tail(ops), raw_m, loc_def, fact_m, valtbl, map_put(remat, vn, head(f1)), tail(f1), cons(i1, prep), cons(vec![sym("var"), head(f1)], acc), true)
                } else {
                    let f1 = xa_air_opt_fresh_var("_f61s_", tid, valtbl);
                    let f2 = xa_air_opt_fresh_var("_f61v_", tail(f1), valtbl);
                    let i1 = xa_air_mk_inst(
                        vec![vec![head(f1), "i64"]],
                        "l.shl",
                        vec![r, vec![sym("imm-i"), 3]],
                        None,
                        None,
                        None
                    );
                    let i2 = xa_air_mk_inst(
                        vec![vec![head(f2), "val"]],
                        "l.fix.word",
                        vec![vec![sym("var"), head(f1)]],
                        None,
                        None,
                        vec![vec!["tag0", true]]
                    );
                    xa_air_r2u64_f61_cold_ops(tail(ops), raw_m, loc_def, fact_m, valtbl, map_put(remat, vn, head(f2)), tail(f2), cons(i2, cons(i1, prep)), cons(vec![sym("var"), head(f2)], acc), true)
                }
            }
        } else {
            xa_air_r2u64_f61_cold_ops(tail(ops), raw_m, loc_def, fact_m, valtbl, remat, tid, prep, cons(op, acc), chg)
        }
    }
}

/// Scans a cold block: updates `fix-m`/`raw-m` for downstream joins and rematerializes `val` call args from `raw-m`.
// local
fn xa_air_r2u64_f61_cold_is(iv: Vec<Val>, i: i64, n: i64, raw_m: Val, fix_m: Val, fit61_m: Val, loc_def: Val, fact_m: Val, valtbl: Val, remat: Val, tid: i64, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        vec![
            (if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { iv }),
            raw_m,
            fix_m,
            remat,
            tid,
            chg
        ]
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
        let ds = xa_air_inst_dsts(ins);
        let as_ = xa_air_inst_args(ins);
        let one = (pairp(ds) && tail(ds).is_none());
        let d0 = (if al_truthy(&(one)) { xa_air_v_dst_name(head(ds)) } else { None });
        let ld1 = (if al_truthy(&(one)) { map_put(loc_def, d0, true) } else { loc_def });
        let is_fix = if al_truthy(&(one)) {
            if (op == "l.fix.word") {
                true
            } else {
                al_or(
                    if (op == "h.const") {
                        if pairp(as_) {
                            if al_eq(xa_air_v_op_tag(head(as_)), sym("imm-i")) {
                                xa_air_l_fixnum_fits(xa_air_v_op_arg1(head(as_)))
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
                        (op == "l.select") &&
                        (
                            (xa_list_len(as_) == 3) &&
                            (
                                (xa_air_v_dst_type(head(ds)).to_string() == "val") &&
                                (
                                    al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
                                    (
                                        fix_m.contains_key(xa_air_v_op_arg1(nth(1, as_))) &&
                                        (
                                            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var")) &&
                                            fix_m.contains_key(xa_air_v_op_arg1(nth(2, as_)))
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
        };
        let fx1 = (if al_truthy(&(is_fix)) { map_put(fix_m, d0, true) } else { fix_m });
        let rm1 = (if (al_truthy(&(one)) &&
            (op == "l.fix.word") &&
            pairp(as_) &&
            al_eq(xa_air_v_op_tag(head(as_)), sym("var")) &&
            raw_m.contains_key(xa_air_v_op_arg1(head(as_)))) { map_put(raw_m, d0, raw_m.get(xa_air_v_op_arg1(head(as_)))) } else { (if (al_truthy(&(one)) &&
            (op == "l.shl") &&
            (xa_list_len(as_) == 2) &&
            (nth(1, as_) == vec![sym("imm-i"), 3]) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            fit61_m.contains_key(xa_air_v_op_arg1(nth(0, as_)))) { map_put(raw_m, d0, nth(0, as_)) } else { raw_m }) });
        let do_remat = ((op == "call.rt") || ((op == "call") || (op == "call.u")));
        if (!al_truthy(&(do_remat))) {
            xa_air_r2u64_f61_cold_is(iv, al_wrap((i + 1)), n, rm1, fx1, fit61_m, ld1, fact_m, valtbl, remat, tid, (if al_truthy(&(chg)) { cons(ins, acc) } else { acc }), chg)
        } else {
            let cr = xa_air_r2u64_f61_cold_ops(as_, raw_m, ld1, fact_m, valtbl, remat, tid, None, None, None);
            if (!(al_truthy(&(nth(4, cr))))) {
                xa_air_r2u64_f61_cold_is(iv, al_wrap((i + 1)), n, rm1, fx1, fit61_m, ld1, fact_m, valtbl, remat, tid, (if al_truthy(&(chg)) { cons(ins, acc) } else { acc }), chg)
            } else {
                let pfx = (if al_truthy(&(chg)) { acc } else { xa_air_opt_gvn_prefix(iv, 0, i, None) });
                let ni = xa_air_mk_inst(
                    ds,
                    xa_air_inst_op(ins),
                    nth(0, cr),
                    xa_air_inst_facts(ins),
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins)
                );
                xa_air_r2u64_f61_cold_is(iv, al_wrap((i + 1)), n, rm1, fx1, fit61_m, ld1, fact_m, valtbl, nth(1, cr), nth(2, cr), cons(ni, xa_append_fast(nth(3, cr), pfx)), true)
            }
        }
    }
}

/// Rewrites one non-cold block's instructions for Sub-Pass 3 (`raw-m`, `fix-m`, `sel-m`, `subst`, `tid`).
// local
fn xa_air_r2u64_f61_hot_is(iv: Vec<Val>, i: i64, n: i64, raw_m: Val, fix_m: Val, fit61_m: Val, sel_m: Val, subst: Val, fact_m: Val, valtbl: Val, tid: i64, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        vec![
            (if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { iv }),
            raw_m,
            fix_m,
            sel_m,
            subst,
            tid,
            chg
        ]
    } else {
        let ins0 = al_vec_ref(iv, i);
        let ins = (if (subst.len() == 0) { ins0 } else { xa_air_opt_subst_inst(ins0, subst) });
        let schg = (!(al_eq(ins, ins0)));
        let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
        let ds = xa_air_inst_dsts(ins);
        let as_ = xa_air_inst_args(ins);
        let at = xa_air_inst_attrs(ins);
        let fs = xa_air_inst_facts(ins);
        let one = (pairp(ds) && tail(ds).is_none());
        let d0 = (if al_truthy(&(one)) { xa_air_v_dst_name(head(ds)) } else { None });
        let dty = (if al_truthy(&(one)) { xa_air_v_dst_type(head(ds)).to_string() } else { "" });
        let sm0 = sel_m;
        let fx1 = if (al_truthy(&(one)) &&
                ((op == "l.fix.word") ||
                    ((op == "h.const") &&
                        pairp(as_) &&
                        al_eq(xa_air_v_op_tag(head(as_)), sym("imm-i")) &&
                        al_truthy(&(xa_air_l_fixnum_fits(xa_air_v_op_arg1(head(as_)))))) ||
                    ((op == "l.select") &&
                        (dty == "val") &&
                        (xa_list_len(as_) == 3) &&
                        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
                        fix_m.contains_key(xa_air_v_op_arg1(nth(1, as_))) &&
                        al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var")) &&
                        fix_m.contains_key(xa_air_v_op_arg1(nth(2, as_)))))) {
            map_put(fix_m, d0, true)
        } else {
            fix_m
        };
        let pfx = (if al_truthy(&(chg)) { acc } else { xa_air_opt_gvn_prefix(iv, 0, i, None) });
        let keep = (if al_truthy(&(chg)) { cons(ins, acc) } else { (if al_truthy(&(schg)) { cons(ins, pfx) } else { None }) });
        if (al_truthy(&(one)) &&
            (op == "h.const") &&
            pairp(as_) &&
            al_eq(xa_air_v_op_tag(head(as_)), sym("imm-i")) &&
            al_truthy(&(xa_air_l_fixnum_fits(xa_air_v_op_arg1(head(as_)))))) {
            xa_air_r2u64_f61_hot_is(iv, al_wrap((i + 1)), n, map_put(raw_m, d0, head(as_)), fx1, fit61_m, sm0, subst, fact_m, valtbl, tid, keep, (if al_truthy(&(chg)) { chg } else { schg }))
        } else if (al_truthy(&(one)) &&
            (op == "l.shl") &&
            (xa_list_len(as_) == 2) &&
            (nth(1, as_) == vec![sym("imm-i"), 3]) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            fit61_m.contains_key(xa_air_v_op_arg1(nth(0, as_)))) {
            xa_air_r2u64_f61_hot_is(iv, al_wrap((i + 1)), n, map_put(raw_m, d0, nth(0, as_)), fx1, fit61_m, sm0, subst, fact_m, valtbl, tid, keep, (if al_truthy(&(chg)) { chg } else { schg }))
        } else if (al_truthy(&(one)) &&
            ((op == "l.fix.word") || (op == "l.val.bits") || (op == "l.copy")) &&
            pairp(as_) &&
            al_eq(xa_air_v_op_tag(head(as_)), sym("var"))) {
            let sn = xa_air_v_op_arg1(head(as_));
            let sr = raw_m.get(sn);
            let rm1 = (if sr.is_none() { raw_m } else { map_put(raw_m, d0, sr) });
            let fx2 = (if ((op == "l.val.bits") && fx1.contains_key(sn)) { map_put(fx1, d0, true) } else { fx1 });
            xa_air_r2u64_f61_hot_is(iv, al_wrap((i + 1)), n, rm1, fx2, fit61_m, sm0, subst, fact_m, valtbl, tid, keep, (if al_truthy(&(chg)) { chg } else { schg }))
        } else if (al_truthy(&(one)) &&
            (op == "l.sar") &&
            (dty == "i64") &&
            fs.is_none() &&
            at.is_none() &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            (!fact_m.contains_key(d0)) &&
            raw_m.contains_key(xa_air_v_op_arg1(nth(0, as_)))) {
            let r = raw_m.get(xa_air_v_op_arg1(nth(0, as_)));
            let k = xa_air_v_op_arg1(nth(1, as_));
            if (numberp(k) && (!f64p(k)) && (k == 3)) {
                xa_air_r2u64_f61_hot_is(iv, al_wrap((i + 1)), n, raw_m, fx1, fit61_m, sm0, map_put(subst, d0, r), fact_m, valtbl, tid, pfx, true)
            } else if (numberp(k) && (!f64p(k)) && (k > 3) && (k <= 63) && al_eq(xa_air_v_op_tag(r), sym("var"))) {
                let ni = xa_air_mk_inst(
                    ds,
                    "l.sar",
                    vec![r, vec![sym("imm-i"), al_wrap((k - 3))]],
                    None,
                    xa_air_inst_src(ins),
                    None
                );
                xa_air_r2u64_f61_hot_is(iv, al_wrap((i + 1)), n, raw_m, fx1, fit61_m, sm0, subst, fact_m, valtbl, tid, cons(ni, pfx), true)
            } else {
                xa_air_r2u64_f61_hot_is(iv, al_wrap((i + 1)), n, raw_m, fx1, fit61_m, sm0, subst, fact_m, valtbl, tid, keep, (if al_truthy(&(chg)) { chg } else { schg }))
            }
        } else if (al_truthy(&(one)) &&
            (op == "l.and") &&
            (dty == "i64") &&
            fs.is_none() &&
            at.is_none() &&
            (xa_list_len(as_) == 2) &&
            (!fact_m.contains_key(d0)) &&
            ((al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                    (nth(1, as_) == vec![sym("imm-i"), 7]) &&
                    (raw_m.contains_key(xa_air_v_op_arg1(nth(0, as_))) ||
                        fx1.contains_key(xa_air_v_op_arg1(nth(0, as_))))) ||
                (al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
                    (nth(0, as_) == vec![sym("imm-i"), 7]) &&
                    (raw_m.contains_key(xa_air_v_op_arg1(nth(1, as_))) ||
                        fx1.contains_key(xa_air_v_op_arg1(nth(1, as_))))))) {
            xa_air_r2u64_f61_hot_is(iv, al_wrap((i + 1)), n, raw_m, fx1, fit61_m, sm0, map_put(subst, d0, vec![sym("imm-i"), 0]), fact_m, valtbl, tid, pfx, true)
        } else if (al_truthy(&(one)) &&
            (dty == "b1") &&
            fs.is_none() &&
            al_truthy(&(xa_air_r2u64_scmp_p(op))) &&
            (xa_list_len(as_) == 2) &&
            (at.is_none() || al_truthy(&(xa_air_opt_l_sr_cmp_attrs_ok_p(at)))) &&
            (!((xa_air_r2u64_res_raw(nth(0, as_), raw_m)).is_none())) &&
            (!((xa_air_r2u64_res_raw(nth(1, as_), raw_m)).is_none()))) {
            let ra = xa_air_r2u64_res_raw(nth(0, as_), raw_m);
            let rb = xa_air_r2u64_res_raw(nth(1, as_), raw_m);
            let ni = xa_air_mk_inst(ds, op, vec![ra, rb], None, xa_air_inst_src(ins), None);
            xa_air_r2u64_f61_hot_is(iv, al_wrap((i + 1)), n, raw_m, fx1, fit61_m, sm0, subst, fact_m, valtbl, tid, cons(ni, pfx), true)
        } else if (al_truthy(&(one)) &&
            (op == "l.select") &&
            (dty == "i64") &&
            fs.is_none() &&
            at.is_none() &&
            (xa_list_len(as_) == 3) &&
            (!fact_m.contains_key(d0)) &&
            al_truthy(&({
                let sk = xa_air_r2u64_sel_key(nth(0, as_), nth(1, as_), nth(2, as_));
                ((!sk.is_none()) && sm0.contains_key(sk))
            }))) {
            let ex = sm0.get(xa_air_r2u64_sel_key(nth(0, as_), nth(1, as_), nth(2, as_)));
            xa_air_r2u64_f61_hot_is(iv, al_wrap((i + 1)), n, raw_m, fx1, fit61_m, sm0, map_put(subst, d0, vec![sym("var"), ex]), fact_m, valtbl, tid, pfx, true)
        } else if (al_truthy(&(one)) &&
            (op == "l.select") &&
            ((dty == "val") || (dty == "i64")) &&
            fs.is_none() &&
            at.is_none() &&
            (xa_list_len(as_) == 3) &&
            (!((xa_air_r2u64_res_raw(nth(1, as_), raw_m)).is_none())) &&
            (!((xa_air_r2u64_res_raw(nth(2, as_), raw_m)).is_none()))) {
            let co = nth(0, as_);
            let ra = xa_air_r2u64_res_raw(nth(1, as_), raw_m);
            let rb = xa_air_r2u64_res_raw(nth(2, as_), raw_m);
            let sk = xa_air_r2u64_sel_key(co, ra, rb);
            let hit = (if sk.is_none() { None } else { sm0.get(sk) });
            if (!hit.is_none()) {
                xa_air_r2u64_f61_hot_is(iv, al_wrap((i + 1)), n, map_put(raw_m, d0, vec![sym("var"), hit]), fx1, fit61_m, sm0, subst, fact_m, valtbl, tid, keep, (if al_truthy(&(chg)) { chg } else { schg }))
            } else {
                let fr = xa_air_opt_fresh_var("_f61s_", tid, valtbl);
                let sr = head(fr);
                let ni = xa_air_mk_inst(
                    vec![vec![sr, "i64"]],
                    "l.select",
                    vec![co, ra, rb],
                    None,
                    xa_air_inst_src(ins),
                    None
                );
                xa_air_r2u64_f61_hot_is(iv, al_wrap((i + 1)), n, map_put(raw_m, d0, vec![sym("var"), sr]), fx1, map_put(fit61_m, sr, true), (if sk.is_none() { sm0 } else { map_put(sm0, sk, sr) }), subst, fact_m, valtbl, tail(fr), cons(ins, cons(ni, pfx)), true)
            }
        } else {
            xa_air_r2u64_f61_hot_is(iv, al_wrap((i + 1)), n, raw_m, fx1, fit61_m, sm0, subst, fact_m, valtbl, tid, keep, (if al_truthy(&(chg)) { chg } else { schg }))
        }
    }
}

/// True when every incoming edge in `es` comes from a distinct predecessor block id.
// local
fn xa_air_r2u64_uniq_preds_p(es: Val, seen: Val) -> Val {
    if es.is_none() {
        true
    } else if seen.contains_key(head(head(es))) {
        None
    } else {
        xa_air_r2u64_uniq_preds_p(tail(es), map_put(seen, head(head(es)), true))
    }
}

/// RPO walk for Sub-Pass 3 (`fit61` raw-`i64` unboxing across dominator tree, joins, selects, and cold remat).
// local
fn xa_air_r2u64_f61_rpo(rpo: Val, blocks: Vec<Val>, blkidx: Val, in_m: Val, idom: Val, inst_tgts: Val, fact_m: Val, def_m: Val, fit61_m: Val, kt_m: Val, m8_e: Val, fx_e: Val, kve: Val, raw_e0: Val, fix_e0: Val, valtbl: Val, ex_raw: Val, ex_fix: Val, ex_sel: Val, aps: Val, eapp: Val, prep_m: Val, edits: Val, subst: Val, tid: i64, chg: Val) -> Val {
    if rpo.is_none() {
        vec![edits, aps, eapp, prep_m, subst, chg]
    } else {
        let b = head(rpo);
        let blk = al_vec_ref(blocks, b);
        let bn = xa_air_blk_name(blk).to_string();
        let bat = xa_air_blk_attrs(blk);
        let nb = blocks.len();
        let cold_p = al_or(xa_air_v_has_attr_p(bat, "cold"), || xa_air_v_has_attr_p(bat, "pwf-cold"));
        let p = if (b == 0) {
            -1
        } else {
            {
                let ip = idom.get(b);
                if ip.is_none() {
                    -1
                } else {
                    ip
                }
            }
        };
        let es = in_m.get(b);
        let r0 = (if (b == 0) { raw_e0 } else { (if ((p >= 0) && ex_raw.contains_key(p)) { ex_raw.get(p) } else { HashMap::new() }) });
        let f0 = (if (b == 0) { fix_e0 } else { (if ((p >= 0) && ex_fix.contains_key(p)) { ex_fix.get(p) } else { HashMap::new() }) });
        let s0 = if ((b > 0) &&
                (!al_truthy(&(cold_p))) &&
                (!(al_truthy(&(xa_air_v_has_attr_p(bat, "handler"))))) &&
                (!(al_truthy(&(xa_air_v_has_attr_p(bat, "loop-header"))))) &&
                (p >= 0) &&
                ex_sel.contains_key(p)) {
            ex_sel.get(p)
        } else {
            HashMap::new()
        };
        let ed = (if (p >= 0) { xa_air_r2u64_edge_dom_p(p, b, blocks, blkidx, in_m, idom, nb) } else { None });
        let m8p = (if al_truthy(&(ed)) { m8_e.get(p) } else { None });
        let r1 = if ((!m8p.is_none()) && (nth(2, m8p) == b) && (!(kt_m.contains_key(nth(0, m8p))))) {
            map_put(r0, nth(0, m8p), vec![sym("var"), nth(1, m8p)])
        } else {
            r0
        };
        let fxp = (if al_truthy(&(ed)) { fx_e.get(p) } else { None });
        let f1 = if ((!fxp.is_none()) && (head(fxp) == b)) {
            xa_air_r2u64_f61_add_fix(tail(fxp), f0)
        } else {
            f0
        };
        let kvp = (if (al_truthy(&(ed)) && (p == 0)) { kve.get(b) } else { None });
        let rk = (if kvp.is_none() { cons(r1, f1) } else { xa_air_r2u64_f61_apply_kve(kvp, r1, f1) });
        let r2 = head(rk);
        let f2 = tail(rk);
        let do_join = if (b > 0) {
            if (!al_truthy(&(cold_p))) {
                if (!(al_truthy(&(xa_air_v_has_attr_p(bat, "handler"))))) {
                    if (!(al_truthy(&(xa_air_v_has_attr_p(bat, "loop-header"))))) {
                        if (!inst_tgts.contains_key(bn)) {
                            if pairp(es) {
                                if pairp(tail(es)) {
                                    if pairp(xa_air_blk_params(blk)) {
                                        if al_truthy(&(xa_air_r2u64_uniq_preds_p(es, HashMap::new()))) {
                                            xa_air_r2u64_all_preds_vis(es, ex_fix)
                                        } else {
                                            None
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
        let jr = if al_truthy(&(do_join)) {
            xa_air_r2u64_f61_join_ps(xa_air_blk_params(blk), 0, b, es, blocks, fact_m, ex_raw, ex_fix, valtbl, r2, f2, aps, eapp, prep_m, tid, None)
        } else {
            vec![r2, f2, aps, eapp, prep_m, tid, None]
        };
        let r3 = nth(0, jr);
        let f3 = nth(1, jr);
        let aps1 = nth(2, jr);
        let eapp1 = nth(3, jr);
        let prep1 = nth(4, jr);
        let tid1 = nth(5, jr);
        let jchg = nth(6, jr);
        let s1 = if (al_truthy(&(do_join)) && al_truthy(&(jchg))) {
            xa_air_r2u64_f61_seed_jsel(xa_air_blk_params(blk), 0, xa_air_blk_params(blk), es, def_m, r3, s0)
        } else {
            s0
        };
        let iv = xa_air_blk_insts(blk);
        if al_truthy(&(cold_p)) {
            let cr = xa_air_r2u64_f61_cold_is(iv, 0, iv.len(), r3, f3, fit61_m, xa_air_r2u64_bp_defs(xa_air_blk_params(blocks[0]), 0, HashMap::new()), fact_m, valtbl, HashMap::new(), tid1, None, None);
            let ed1 = if al_truthy(&(nth(5, cr))) {
                map_put(edits, b, xa_air_mk_blk(
                    b,
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    nth(0, cr),
                    xa_air_blk_term(blk),
                    bat
                ))
            } else {
                edits
            };
            xa_air_r2u64_f61_rpo(tail(rpo), blocks, blkidx, in_m, idom, inst_tgts, fact_m, def_m, fit61_m, kt_m, m8_e, fx_e, kve, raw_e0, fix_e0, valtbl, map_put(ex_raw, b, nth(1, cr)), map_put(ex_fix, b, nth(2, cr)), map_put(ex_sel, b, HashMap::new()), aps1, eapp1, prep1, ed1, subst, nth(4, cr), (if al_truthy(&(chg)) { chg } else { nth(5, cr) }))
        } else {
            let hr = xa_air_r2u64_f61_hot_is(iv, 0, iv.len(), r3, f3, fit61_m, s1, subst, fact_m, valtbl, tid1, None, None);
            let tm0 = xa_air_blk_term(blk);
            let tm1 = if (tm0.is_none() || ((nth(4, hr)).len() == 0)) {
                tm0
            } else {
                xa_air_opt_subst_term(tm0, nth(4, hr))
            };
            let bchg = al_or(nth(6, hr), || (!(al_eq(tm1, tm0))));
            let ed1 = if al_truthy(&(bchg)) {
                map_put(edits, b, xa_air_mk_blk(b, xa_air_blk_name(blk), xa_air_blk_params(blk), nth(0, hr), tm1, bat))
            } else {
                edits
            };
            xa_air_r2u64_f61_rpo(tail(rpo), blocks, blkidx, in_m, idom, inst_tgts, fact_m, def_m, fit61_m, kt_m, m8_e, fx_e, kve, raw_e0, fix_e0, valtbl, map_put(ex_raw, b, nth(1, hr)), map_put(ex_fix, b, nth(2, hr)), map_put(ex_sel, b, nth(3, hr)), aps1, eapp1, prep1, ed1, nth(4, hr), nth(5, hr), (if al_truthy(&(chg)) { chg } else { (if al_truthy(&(jchg)) { jchg } else { bchg }) }))
        }
    }
}

/// Appends extra edge args from `eapp` onto one `blk-ref` operand from block `b`.
// local
fn xa_air_r2u64_app_bref(op: Val, b: i64, blkidx: Val, eapp: Val) -> Val {
    let tb = blkidx.get(xa_air_v_op_arg1(op).to_string());
    let ex = if tb.is_none() {
        None
    } else {
        eapp.get(concat(number_to_string(b), concat(">", number_to_string(tb))))
    };
    if ex.is_none() {
        op
    } else {
        vec![sym("blk-ref"), xa_air_v_op_arg1(op), xa_append_fast(xa_air_v_op_arg2(op), reverse(ex))]
    }
}

/// Appends extra edge args from `eapp` onto `blk-ref`/`sw-arm` terminator operands of block `b`.
// local
fn xa_air_r2u64_app_tops(ops: Val, b: i64, blkidx: Val, eapp: Val, acc: Val) -> Val {
    if ops.is_none() {
        reverse(acc)
    } else {
        let op = head(ops);
        let tg = xa_air_v_op_tag(op);
        if al_eq(tg, sym("blk-ref")) {
            xa_air_r2u64_app_tops(tail(ops), b, blkidx, eapp, cons(xa_air_r2u64_app_bref(op, b, blkidx, eapp), acc))
        } else if (al_eq(tg, sym("sw-arm")) && al_eq(xa_air_v_op_tag(nth(2, op)), sym("blk-ref"))) {
            xa_air_r2u64_app_tops(tail(ops), b, blkidx, eapp, cons(vec![sym("sw-arm"), nth(1, op), xa_air_r2u64_app_bref(nth(2, op), b, blkidx, eapp)], acc))
        } else {
            xa_air_r2u64_app_tops(tail(ops), b, blkidx, eapp, cons(op, acc))
        }
    }
}

/// Inserts reversed `h0` immediately after any leading pinned ops (`h.refine`, etc.) of `l0`.
// local
fn xa_air_r2u64_ins_after_pin(l0: Val, h0: Val, pin_acc: Val) -> Val {
    if (pairp(l0) && al_truthy(&(xa_air_r1_pinned_inst_p(head(l0))))) {
        xa_air_r2u64_ins_after_pin(tail(l0), h0, cons(head(l0), pin_acc))
    } else {
        xa_append_fast(reverse(pin_acc), xa_append_fast(reverse(h0), l0))
    }
}

/// Applies `edits`, `aps`, `head0` (blk 0 prepend after pinned prefix), `prep-m` (pre-term insts), and `eapp` to `blocks`.
// local
fn xa_air_r2u64_f61_apply(blocks: Vec<Val>, b: i64, nb: i64, blkidx: Val, edits: Val, aps: Val, head0: Val, prep_m: Val, eapp: Val, acc: Val) -> Val {
    if (b >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let b0 = (if edits.contains_key(b) { edits.get(b) } else { al_vec_ref(blocks, b) });
        let ap = aps.get(b);
        let nps = if ap.is_none() {
            xa_air_blk_params(b0)
        } else {
            xa_append_fast(xa_air_blk_params(b0), reverse(ap))
        };
        let h0 = (if (b == 0) { head0 } else { None });
        let pr = prep_m.get(b);
        let iv0 = xa_air_blk_insts(b0);
        let iv1 = if (h0.is_none() && pr.is_none()) {
            iv0
        } else {
            {
                let l0 = reverse(xa_air_opt_gvn_prefix(iv0, 0, iv0.len(), None));
                let l1 = (if h0.is_none() { l0 } else { xa_air_r2u64_ins_after_pin(l0, h0, None) });
                xa_air_list_to_vec((if pr.is_none() { l1 } else { xa_append_fast(l1, reverse(pr)) }))
            }
        };
        let tm0 = xa_air_blk_term(b0);
        let tm1 = if (tm0.is_none() || (eapp.len() == 0)) {
            tm0
        } else {
            xa_air_mk_term(
                xa_air_term_op(tm0),
                xa_air_r2u64_app_tops(xa_air_term_args(tm0), b, blkidx, eapp, None),
                xa_air_term_src(tm0),
                xa_air_term_attrs(tm0)
            )
        };
        xa_air_r2u64_f61_apply(blocks, al_wrap((b + 1)), nb, blkidx, edits, aps, head0, prep_m, eapp, cons(xa_air_mk_blk(b, xa_air_blk_name(b0), nps, iv1, tm1, xa_air_blk_attrs(b0)), acc))
    }
}

/// Sub-pass 3: dominator-scoped `fit61` raw-i64 unboxing of `l.mul.ovf x 8` & `i32`/`u8` compare, select, phi & store loops.
// local
fn xa_air_r2u64_fit61_unbox_fn(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    if (nb == 0) {
        fn_
    } else {
        let blkidx = xa_air_fn_blkidx(fn_);
        let valtbl = xa_air_fn_valtbl(fn_);
        let pre = xa_air_r2u64_f61_prescan(blocks, 0, nb, blkidx, valtbl, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), None, None);
        if (!(al_truthy(&(nth(5, pre))))) {
            fn_
        } else {
            let pri = if (nb == 1) {
                vec![HashMap::new(), vec![0], map_put(HashMap::new(), 0, 0)]
            } else {
                xa_air_opt_blks_pri(blocks, blkidx)
            };
            let rpo = nth(1, pri);
            let idom = nth(2, pri);
            let in_m = xa_air_r2u64_in_edges(blocks, 0, nb, blkidx, HashMap::new());
            let inst_tgts = xa_air_dbp_inst_tgts_blks(blocks, 0, nb, HashMap::new());
            let fact_m = xa_air_uiv_fact_refs(
                fn_,
                blocks,
                0,
                nb,
                xa_air_dbp_mark_pfacts(xa_air_fn_params(fn_), HashMap::new())
            );
            let has_m8 = ((nth(3, pre)).len() > 0);
            let es = if (al_truthy(&(nth(6, pre))) && al_truthy(&(has_m8))) {
                xa_air_r2u64_f61_entry_seeds(xa_air_blk_params(blocks[0]), nth(1, pre), (nth(4, pre)).get(0), blocks, blkidx, in_m, idom, nb, valtbl, 0, HashMap::new(), HashMap::new(), HashMap::new(), None)
            } else {
                vec![HashMap::new(), HashMap::new(), HashMap::new(), None, None, 0]
            };
            let prep0 = (if (nth(4, es)).is_none() { HashMap::new() } else { map_put(HashMap::new(), 0, nth(4, es)) });
            let rr = xa_air_r2u64_f61_rpo(rpo, blocks, blkidx, in_m, idom, inst_tgts, fact_m, nth(2, pre), nth(0, pre), nth(7, pre), nth(3, pre), nth(4, pre), nth(2, es), nth(0, es), nth(1, es), valtbl, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), prep0, HashMap::new(), HashMap::new(), nth(5, es), None);
            if (!(al_truthy(&(nth(5, rr))))) {
                fn_
            } else {
                let sm = nth(4, rr);
                if ((sm.len() > 0) && (!(al_truthy(&(xa_air_r2u_facts_clean_p(fn_, blocks, sm)))))) {
                    fn_
                } else {
                    let b0 = xa_air_r2u64_f61_apply(blocks, 0, nb, blkidx, nth(0, rr), nth(1, rr), nth(3, es), nth(3, rr), nth(2, rr), None);
                    let f0 = xa_air_opt_l_cfg_dce(
                        xa_air_opt_rebuild_fn(
                            fn_,
                            (if (sm.len() == 0) { b0 } else { xa_air_opt_apply_subst_blks(b0, 0, nb, sm, None) })
                        )
                    );
                    let f1 = (if al_truthy(&(has_m8)) { xa_air_opt_l_cfg_dce(xa_air_opt_l_sr(f0)) } else { f0 });
                    xa_air_opt_l_cfg_dce(xa_air_opt_drop_dead_bp_fn(f1))
                }
            }
        }
    }
}

/// Returns source `i64` var when `vn` is defined by `(l.fix.word (var w))`, else nil.
// local
fn xa_air_r2u64_fixw_src(def_m: Val, vn: Val) -> Val {
    let e = def_m.get(vn);
    if (pairp(e) &&
        (!tail(e).is_none()) &&
        (xa_air_opt_licm_opstr(xa_air_inst_op(tail(e))) == "l.fix.word") &&
        pairp(xa_air_inst_args(tail(e))) &&
        al_eq(xa_air_v_op_tag(head(xa_air_inst_args(tail(e)))), sym("var"))) {
        xa_air_v_op_arg1(head(xa_air_inst_args(tail(e))))
    } else {
        None
    }
}

/// True when `iv[i..n)` holds a store of `stv` targeting the exact same `(vec, idx)` as the slow `i64_vec_set` call.
pub fn xa_air_r2u64_store_match_p(iv: Vec<Val>, i: i64, n: i64, stv: Val, vec_2: Val, idx: Val, def_m: Val, vb_m: Val, hc_m: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
        let as_ = xa_air_inst_args(ins);
        let na = xa_list_len(as_);
        if ((op == "l.store") &&
            (na == 4) &&
            al_eq(xa_air_v_op_tag(nth(3, as_)), sym("var")) &&
            (xa_air_v_op_arg1(nth(3, as_)) == stv) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == vec_2) &&
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i"))) {
            let d = xa_air_v_op_arg1(nth(2, as_));
            (
                (d >= 11) &&
                (
                    (al_mod(al_wrap((d - 11)), 8) == 0) &&
                    (hc_m.contains_key(idx) && (hc_m.get(idx) == al_div(al_wrap((d - 11)), 8)))
                )
            )
        } else if ((op == "l.storex") &&
            (na == 6) &&
            al_eq(xa_air_v_op_tag(nth(5, as_)), sym("var")) &&
            (xa_air_v_op_arg1(nth(5, as_)) == stv) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == vec_2) &&
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(3, as_)), sym("imm-i")) &&
            al_eq(xa_air_v_op_tag(nth(4, as_)), sym("imm-i"))) {
            let ixv = xa_air_v_op_arg1(nth(2, as_));
            let sc = xa_air_v_op_arg1(nth(3, as_));
            let d = xa_air_v_op_arg1(nth(4, as_));
            let w2 = xa_air_r2u64_fixw_src(def_m, idx);
            if ((sc == 1) && (d == 11)) {
                ((vb_m.get(ixv) == idx) || (w2 == ixv))
            } else if ((sc == 1) && (al_mod(al_wrap((d - 11)), 8) == 0) && (!w2.is_none())) {
                let off = al_wrap((d - 11));
                let e = def_m.get(w2);
                let b2 = al_or(
                    xa_air_r2u64_def_bin(def_m, w2, "l.add", vec![sym("imm-i"), off]),
                    || if (pairp(e) &&
                            (!tail(e).is_none()) &&
                            (xa_air_opt_licm_opstr(xa_air_inst_op(tail(e))) == "l.sub") &&
                            (xa_list_len(xa_air_inst_args(tail(e))) == 2) &&
                            al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(tail(e)))), sym("var")) &&
                            (nth(1, xa_air_inst_args(tail(e))) == vec![sym("imm-i"), al_wrap((0 - off))])) {
                        xa_air_v_op_arg1(nth(0, xa_air_inst_args(tail(e))))
                    } else {
                        None
                    }
                );
                (
                    (!b2.is_none()) &&
                    (
                        (b2 == ixv) ||
                        (vb_m.contains_key(b2) && (vb_m.contains_key(ixv) && (vb_m.get(b2) == vb_m.get(ixv))))
                    )
                )
            } else if ((sc == 8) && (d == 11)) {
                if ((!w2.is_none()) && (xa_air_r2u64_def_bin(def_m, w2, "l.shl", vec![sym("imm-i"), 3]) == ixv)) {
                    true
                } else {
                    {
                        let s1 = xa_air_r2u64_def_bin(def_m, ixv, "l.sar", vec![sym("imm-i"), 3]);
                        ((!s1.is_none()) && (vb_m.get(s1) == idx))
                    }
                }
            } else {
                None
            }
        } else {
            xa_air_r2u64_store_match_p(iv, al_wrap((i + 1)), n, stv, vec_2, idx, def_m, vb_m, hc_m)
        }
    }
}

/// Public entry: general-purpose raw-i64 unboxing of `i64-vec-ref`/`i32-vec-ref`/`u8-vec-ref` compare, select, phi & store loops.
pub fn xa_air_opt_r2_unbox_i64_fn(fn_: Val) -> Val {
    if ((!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) ||
        al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(fn_), "ffi-export")))) {
        fn_
    } else {
        let __th_1 = fn_;
        let __th_2 = xa_air_r2u64_trap_fold_fn(__th_1);
        let __th_3 = xa_air_r2u64_exact_unbox_fn(__th_2);
        xa_air_r2u64_fit61_unbox_fn(__th_3)
    }
}

