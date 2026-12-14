// [Alien pure view (rust) | 190 fns, 0 structs | 0 effectful]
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
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Extract a 1..4-instruction straight-line stub body followed by `(7 tgt)`, returning `(cons body tgt)` or nil.
pub fn xa_be_x64_stub_body(xs: Val, k: Val, acc: Val) -> Val {
    if xs.is_none() {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        if ((op == 7) && (k > 0)) {
            cons(reverse(acc), nth(1, ins))
        } else if ((k >= 4) ||
            (op == 0) ||
            (op == 5) ||
            (op == 6) ||
            (op == 7) ||
            (op == 8) ||
            (op == 9) ||
            (op == 21) ||
            (op == 51) ||
            (op == 191) ||
            (op == 59) ||
            (op == 60) ||
            (op == 75) ||
            (op == 186)) {
            None
        } else {
            xa_be_x64_stub_body(tail(xs), al_wrap((k + 1)), cons(ins, acc))
        }
    }
}

/// Find possible hoistable stubs before allocating the full reference and fallthrough tables.
/// A stub must follow a terminator, cannot alias the next label, and ends in a local direct jump.
// local
fn xa_be_x64_stub_candidates(xs: Val, prev_term: Val, keep_lbl: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        let rest = tail(xs);
        let op = head(ins);
        match op {
            0 => {
                let l = head(tail(ins));
                let sb = if (al_truthy(&(prev_term)) && al_truthy(&(xa_be_x64_peep_local_lbl_p(l))) && (!(l == keep_lbl))) {
                    xa_be_x64_stub_body(rest, 0, None)
                } else {
                    None
                };
                let dst = (if al_truthy(&(sb)) { tail(sb) } else { None });
                xa_be_x64_stub_candidates(rest, None, keep_lbl, if (al_truthy(&(sb)) &&
                        al_truthy(&(xa_be_x64_peep_local_lbl_p(dst))) &&
                        (!(l == dst)) &&
                        (!(dst == keep_lbl))) {
                    cons(cons(l, sb), acc)
                } else {
                    acc
                })
            }
            7 | 8 | 21 | 60 => {
                xa_be_x64_stub_candidates(rest, true, keep_lbl, acc)
            }
            _ => {
                xa_be_x64_stub_candidates(rest, None, keep_lbl, acc)
            }
        }
    }
}

/// Select stubs with one destination predecessor and neither fallthrough nor address-taken aliases.
/// Process them in source order so conflicting candidates keep the original winner.
// local
fn xa_be_x64_stub_collect(cands: Val, ref_cnt: Val, fall_m: Val, bad_m: Val, drop_m: Val, redir_m: Val, splice_m: Val, used_m: Val) -> Val {
    if cands.is_none() {
        vec![drop_m, redir_m, splice_m]
    } else {
        let entry = head(cands);
        let ls = head(entry);
        let sb = tail(entry);
        let lt = tail(sb);
        let sc = ref_cnt.get(ls);
        if ((!sc.is_none()) &&
            (sc >= 1) &&
            (ref_cnt.get(lt) == 1) &&
            (!fall_m.contains_key(ls)) &&
            (!bad_m.contains_key(ls)) &&
            (!used_m.contains_key(ls)) &&
            (!fall_m.contains_key(lt)) &&
            (!bad_m.contains_key(lt)) &&
            (!used_m.contains_key(lt))) {
            xa_be_x64_stub_collect(tail(cands), ref_cnt, fall_m, bad_m, map_put(drop_m, ls, true), map_put(redir_m, ls, lt), map_put(splice_m, lt, head(sb)), map_put(map_put(used_m, ls, true), lt, true))
        } else {
            xa_be_x64_stub_collect(tail(cands), ref_cnt, fall_m, bad_m, drop_m, redir_m, splice_m, used_m)
        }
    }
}

/// Skip a dropped stub's instructions up through its terminating `(7 tgt)`.
pub fn xa_be_x64_stub_skip(xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if (head(head(xs)) == 7) {
        tail(xs)
    } else {
        xa_be_x64_stub_skip(tail(xs))
    }
}

/// Apply single-predecessor stub hoisting: drop hoisted stubs, redirect branches to `L_tgt`, and splice body at `L_tgt`.
pub fn xa_be_x64_stub_rewrite(xs: Val, drop_m: Val, redir_m: Val, splice_m: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        let op = head(ins);
        if ((op == 0) && drop_m.contains_key(nth(1, ins))) {
            xa_be_x64_stub_rewrite(xa_be_x64_stub_skip(tail(xs)), drop_m, redir_m, splice_m, acc)
        } else if ((op == 0) && splice_m.contains_key(nth(1, ins))) {
            xa_be_x64_stub_rewrite(tail(xs), drop_m, redir_m, splice_m, xa_rev_prepend(splice_m.get(nth(1, ins)), cons(ins, acc)))
        } else if (((op == 5) || (op == 6)) && redir_m.contains_key(nth(2, ins))) {
            xa_be_x64_stub_rewrite(tail(xs), drop_m, redir_m, splice_m, cons(vec![op, nth(1, ins), redir_m.get(nth(2, ins))], acc))
        } else if (((op == 7) || (op == 8)) && redir_m.contains_key(nth(1, ins))) {
            xa_be_x64_stub_rewrite(tail(xs), drop_m, redir_m, splice_m, cons(vec![op, redir_m.get(nth(1, ins))], acc))
        } else {
            xa_be_x64_stub_rewrite(tail(xs), drop_m, redir_m, splice_m, cons(ins, acc))
        }
    }
}

/// Collect branch/address references and the only label shapes that may need CFG cleanup.
/// Keep candidate trampolines until all RIP-relative references are known, including forward ones.
// local
fn xa_be_x64_ddb_index(xs: Val, after_term: Val, all_m: Val, addr_m: Val, dead: Val, tramps: Val) -> Val {
    if xs.is_none() {
        vec![all_m, addr_m, dead, tramps]
    } else {
        let ins = head(xs);
        let rest = tail(xs);
        let op = head(ins);
        match op {
            0 => {
                let l = nth(1, ins);
                if al_truthy(&(xa_be_x64_peep_local_lbl_p(l))) {
                    let next = (if rest.is_none() { None } else { head(rest) });
                    let dst = (if (pairp(next) && (head(next) == 7)) { nth(1, next) } else { None });
                    xa_be_x64_ddb_index(rest, after_term, all_m, addr_m, (if (al_truthy(&(after_term)) && (!all_m.contains_key(l))) { cons(l, dead) } else { dead }), if ((!dst.is_none()) && al_truthy(&(xa_be_x64_peep_local_lbl_p(dst))) && (!(l == dst))) {
                        map_put(tramps, l, dst)
                    } else {
                        tramps
                    })
                } else {
                    xa_be_x64_ddb_index(rest, None, all_m, addr_m, dead, tramps)
                }
            }
            5 | 6 | 7 | 8 | 15 | 16 | 17 | 47 => {
                let l = (if ((op == 5) || (op == 6) || (op == 15) || (op == 16)) { nth(2, ins) } else { nth(1, ins) });
                let loc_p = xa_be_x64_peep_local_lbl_p(l);
                let all1 = if (al_truthy(&(loc_p)) && (!all_m.contains_key(l))) {
                    map_put(all_m, l, true)
                } else {
                    all_m
                };
                let addr1 = if (al_truthy(&(loc_p)) &&
                        ((op == 15) || (op == 16) || (op == 17) || (op == 47)) &&
                        (!addr_m.contains_key(l))) {
                    map_put(addr_m, l, true)
                } else {
                    addr_m
                };
                let dead1 = if (al_truthy(&(after_term)) && (dead.is_none() || (!(al_eq(head(dead), sym("unlabeled-dead")))))) {
                    cons(sym("unlabeled-dead"), dead)
                } else {
                    dead
                };
                xa_be_x64_ddb_index(rest, ((op == 7) || (op == 8)), all1, addr1, dead1, tramps)
            }
            21 | 60 | 75 => {
                xa_be_x64_ddb_index(rest, true, all_m, addr_m, if (al_truthy(&(after_term)) && (dead.is_none() || (!(al_eq(head(dead), sym("unlabeled-dead")))))) {
                    cons(sym("unlabeled-dead"), dead)
                } else {
                    dead
                }, tramps)
            }
            51 | 191 => {
                xa_be_x64_ddb_index(rest, after_term, all_m, addr_m, dead, tramps)
            }
            _ => {
                xa_be_x64_ddb_index(rest, None, all_m, addr_m, if (al_truthy(&(after_term)) && (dead.is_none() || (!(al_eq(head(dead), sym("unlabeled-dead")))))) {
                    cons(sym("unlabeled-dead"), dead)
                } else {
                    dead
                }, tramps)
            }
        }
    }
}

/// xa-be-x64-ddb-index with each referenced fixnum label of `lo..hi` marked in slot `l - lo` of `sb` (filled in place)
/// instead of `all-m`, which keeps every other referenced label; returns `(list all-m addr-m dead tramps sb)`.
// local
// !unique: sb: !i64-vec
fn xa_be_x64_ddb_index_bs(xs: Val, after_term: Val, all_m: Val, sb: Vec<i64>, lo: i64, hi: i64, addr_m: Val, dead: Val, tramps: Val) -> Val {
    if xs.is_none() {
        vec![all_m, addr_m, dead, tramps, sb]
    } else {
        let ins = head(xs);
        let rest = tail(xs);
        let op = head(ins);
        match op {
            0 => {
                let l = nth(1, ins);
                if al_truthy(&(xa_be_x64_peep_local_lbl_p(l))) {
                    let next = (if rest.is_none() { None } else { head(rest) });
                    let dst = (if (pairp(next) && (head(next) == 7)) { nth(1, next) } else { None });
                    let dead1 = if (al_truthy(&(after_term)) &&
                            (!(al_truthy(&(if (numberp(l) && (l >= lo) && (l <= hi)) {
                                (al_vec_ref(sb, al_wrap((l - lo))) == 1)
                            } else {
                                all_m.contains_key(l)
                            }))))) {
                        cons(l, dead)
                    } else {
                        dead
                    };
                    xa_be_x64_ddb_index_bs(rest, after_term, all_m, sb, lo, hi, addr_m, dead1, if ((!dst.is_none()) && al_truthy(&(xa_be_x64_peep_local_lbl_p(dst))) && (!(l == dst))) {
                        map_put(tramps, l, dst)
                    } else {
                        tramps
                    })
                } else {
                    xa_be_x64_ddb_index_bs(rest, None, all_m, sb, lo, hi, addr_m, dead, tramps)
                }
            }
            5 | 6 | 7 | 8 | 15 | 16 | 17 | 47 => {
                let l = (if ((op == 5) || (op == 6) || (op == 15) || (op == 16)) { nth(2, ins) } else { nth(1, ins) });
                let term_p = ((op == 7) || (op == 8));
                let dead1 = if (al_truthy(&(after_term)) && (dead.is_none() || (!(al_eq(head(dead), sym("unlabeled-dead")))))) {
                    cons(sym("unlabeled-dead"), dead)
                } else {
                    dead
                };
                let addr_m1 = if ((op == 15) || (op == 16) || (op == 17) || (op == 47)) {
                    if (al_truthy(&(xa_be_x64_peep_local_lbl_p(l))) && (!addr_m.contains_key(l))) {
                        map_put(addr_m, l, true)
                    } else {
                        addr_m
                    }
                } else {
                    addr_m
                };
                if (numberp(l) && (l >= lo) && (l <= hi)) {
                    xa_be_x64_ddb_index_bs(rest, term_p, all_m, i64_vec_set(sb, al_wrap((l - lo)), 1), lo, hi, addr_m1, dead1, tramps)
                } else {
                    xa_be_x64_ddb_index_bs(rest, term_p, if (al_truthy(&(xa_be_x64_peep_local_lbl_p(l))) && (!all_m.contains_key(l))) {
                        map_put(all_m, l, true)
                    } else {
                        all_m
                    }, sb, lo, hi, addr_m1, dead1, tramps)
                }
            }
            21 | 60 | 75 => {
                xa_be_x64_ddb_index_bs(rest, true, all_m, sb, lo, hi, addr_m, if (al_truthy(&(after_term)) && (dead.is_none() || (!(al_eq(head(dead), sym("unlabeled-dead")))))) {
                    cons(sym("unlabeled-dead"), dead)
                } else {
                    dead
                }, tramps)
            }
            51 | 191 => {
                xa_be_x64_ddb_index_bs(rest, after_term, all_m, sb, lo, hi, addr_m, dead, tramps)
            }
            _ => {
                xa_be_x64_ddb_index_bs(rest, None, all_m, sb, lo, hi, addr_m, if (al_truthy(&(after_term)) && (dead.is_none() || (!(al_eq(head(dead), sym("unlabeled-dead")))))) {
                    cons(sym("unlabeled-dead"), dead)
                } else {
                    dead
                }, tramps)
            }
        }
    }
}

/// Marks the fixnum labels of `ks` within `lo..hi` in `sb` (the jump-table seed labels of xa-be-x64-ddb-index-bs).
// local
// !unique: sb: !i64-vec, -> !i64-vec
fn xa_be_x64_ddb_seed_bits(ks: Val, sb: Vec<i64>, lo: i64, hi: i64) -> Vec<i64> {
    if ks.is_none() {
        sb
    } else if al_truthy(&({
        let k = head(ks);
        (numberp(k) && ((k >= lo) && (k <= hi)))
    })) {
        xa_be_x64_ddb_seed_bits(tail(ks), i64_vec_set(sb, al_wrap((head(ks) - lo)), 1), lo, hi)
    } else {
        xa_be_x64_ddb_seed_bits(tail(ks), sb, lo, hi)
    }
}

/// xa-be-x64-ddb-unreferenced-p over the referenced set of xa-be-x64-ddb-index-bs (`sb` for `lo..hi`, else `refs`).
pub fn xa_be_x64_ddb_unreferenced_bs_p(candidates: Val, refs: Val, sb: Val, lo: Val, hi: Val) -> Val {
    if candidates.is_none() {
        None
    } else if al_truthy(&({
        let c = head(candidates);
        (!(al_truthy(&(if (numberp(c) && (c >= lo) && (c <= hi)) {
            (al_vec_ref(sb, al_wrap((c - lo))) == 1)
        } else {
            refs.contains_key(c)
        }))))
    })) {
        true
    } else {
        xa_be_x64_ddb_unreferenced_bs_p(tail(candidates), refs, sb, lo, hi)
    }
}

/// If every candidate is referenced, no local block can trigger dead-block reachability.
// local
fn xa_be_x64_ddb_unreferenced_p(candidates: Val, refs: Val) -> Val {
    if candidates.is_none() {
        None
    } else if (!refs.contains_key(head(candidates))) {
        true
    } else {
        xa_be_x64_ddb_unreferenced_p(tail(candidates), refs)
    }
}

/// True if any label in `lbls` is non-local or present in `root-m` (jump-table target or address-taken handler).
pub fn xa_be_x64_ddb_root_lbls_p(lbls: Val, root_m: Val) -> Val {
    if lbls.is_none() {
        None
    } else if al_truthy(&({
        let l = nth(1, head(lbls));
        ((!al_truthy(&(xa_be_x64_peep_local_lbl_p(l)))) || root_m.contains_key(l))
    })) {
        true
    } else {
        xa_be_x64_ddb_root_lbls_p(tail(lbls), root_m)
    }
}

/// Seed BFS worklist and reachable `!map` with entry block 0 plus all non-local/data-ref/address-taken root blocks,
/// then run `xa-be-x64-ddb-bfs` directly to keep `reach` uniquely owned (`!map`).
// !unique: reach: !map
pub fn xa_be_x64_ddb_seed(blks: Val, i: Val, nb: Val, root_m: Val, l2b: Val, work: Val, reach: HashMap<Val, Val>) -> Val {
    if (i >= nb) {
        xa_be_x64_ddb_bfs(blks, nb, l2b, work, reach)
    } else if ((i == 0) || al_truthy(&(xa_be_x64_ddb_root_lbls_p(al_at(al_vec_ref(blks, i), 1), root_m)))) {
        xa_be_x64_ddb_seed(blks, al_wrap((i + 1)), nb, root_m, l2b, cons(i, work), map_put(reach, i, true))
    } else {
        xa_be_x64_ddb_seed(blks, al_wrap((i + 1)), nb, root_m, l2b, work, reach)
    }
}

/// Iterative BFS over local CFG edges computing the exact `!map` of reachable block ids.
// !unique: reach: !map
pub fn xa_be_x64_ddb_bfs(blks: Val, nb: Val, l2b: Val, work: Val, reach: HashMap<Val, Val>) -> Val {
    if work.is_none() {
        reach
    } else {
        let bid = head(work);
        let b = al_vec_ref(blks, bid);
        xa_be_x64_ddb_bfs_ins(al_at(b, 2), al_at(b, 3), al_wrap((bid + 1)), blks, nb, l2b, tail(work), reach)
    }
}

/// Walks one block's reversed instructions pushing unseen local branch/jump targets onto BFS `work` and `!map` `reach`.
// local
// !unique: reach: !map
fn xa_be_x64_ddb_bfs_ins(rev_ins: Val, ft_p: Val, ft_id: Val, blks: Val, nb: Val, l2b: Val, work: Val, reach: HashMap<Val, Val>) -> Val {
    if rev_ins.is_none() {
        if (al_truthy(&(ft_p)) && (ft_id < nb) && (!reach.contains_key(ft_id))) {
            xa_be_x64_ddb_bfs(blks, nb, l2b, cons(ft_id, work), map_put(reach, ft_id, true))
        } else {
            xa_be_x64_ddb_bfs(blks, nb, l2b, work, reach)
        }
    } else {
        let ins = head(rev_ins);
        let op = head(ins);
        let tgt = (if ((op == 5) || (op == 6)) { nth(2, ins) } else { (if ((op == 7) || (op == 8)) { nth(1, ins) } else { None }) });
        let tbid = (if tgt.is_none() { None } else { l2b.get(tgt) });
        if ((!tbid.is_none()) && (!reach.contains_key(tbid))) {
            xa_be_x64_ddb_bfs_ins(tail(rev_ins), ft_p, ft_id, blks, nb, l2b, cons(tbid, work), map_put(reach, tbid, true))
        } else {
            xa_be_x64_ddb_bfs_ins(tail(rev_ins), ft_p, ft_id, blks, nb, l2b, work, reach)
        }
    }
}

/// Emit reachable blocks back into a flat x86-64 IR list, keeping any bare `(51)` alignment directive
/// that `lv-split` separated immediately before a reachable block header.
pub fn xa_be_x64_ddb_emit(blks: Val, i: Val, nb: Val, reach: Val, acc: Val) -> Val {
    if (i >= nb) {
        reverse(acc)
    } else if reach.contains_key(i) {
        let b = al_vec_ref(blks, i);
        let __th_1 = acc;
        let __th_2 = xa_rev_prepend(al_at(b, 1), __th_1);
        let __th_3 = xa_rev_prepend(reverse(al_at(b, 2)), __th_2);
        xa_be_x64_ddb_emit(blks, al_wrap((i + 1)), nb, reach, __th_3)
    } else if ((al_wrap((i + 1)) < nb) &&
        reach.contains_key(al_wrap((i + 1))) &&
        al_truthy(&({
            let b = al_vec_ref(blks, i);
            (
                (al_at(b, 1)).is_none() &&
                ((al_at(b, 2) == vec![vec![51]]) || (al_at(b, 2) == vec![vec![191]]))
            )
        }))) {
        xa_be_x64_ddb_emit(blks, al_wrap((i + 1)), nb, reach, cons(head(al_at(al_vec_ref(blks, i), 2)), acc))
    } else {
        xa_be_x64_ddb_emit(blks, al_wrap((i + 1)), nb, reach, acc)
    }
}

/// Exclude address-taken trampoline labels and caller-supplied roots from threading.
// local
fn xa_be_x64_ddb_prune_tramps(labels: Val, root_m: Val, tramps: Val) -> Val {
    if labels.is_none() {
        tramps
    } else {
        let l = head(labels);
        xa_be_x64_ddb_prune_tramps(tail(labels), root_m, (if root_m.contains_key(l) { map_del(tramps, l) } else { tramps }))
    }
}

/// Resolve local trampoline chain `L -> tramp-m[L] -> ...` with bounded fuel (safe on cycles).
pub fn xa_be_x64_ddb_resolve(lbl: Val, tramp_m: Val, fuel: Val) -> Val {
    if ((fuel <= 0) || (!tramp_m.contains_key(lbl))) {
        lbl
    } else {
        let nxt = tramp_m.get(lbl);
        if (nxt == lbl) {
            lbl
        } else {
            xa_be_x64_ddb_resolve(nxt, tramp_m, al_wrap((fuel - 1)))
        }
    }
}

/// Rewrite `(5/6 cc L)` and `(7/8 L)` through `tramp-m`, returning `(cons rewritten-ir changed-p)`.
pub fn xa_be_x64_ddb_apply_tramps(xs: Val, tramp_m: Val, chg: Val, acc: Val) -> Val {
    if xs.is_none() {
        cons(reverse(acc), chg)
    } else {
        let ins = head(xs);
        let op = head(ins);
        if (((op == 5) || (op == 6)) && tramp_m.contains_key(nth(2, ins))) {
            let nt = xa_be_x64_ddb_resolve(nth(2, ins), tramp_m, 8);
            if (nt == nth(2, ins)) {
                xa_be_x64_ddb_apply_tramps(tail(xs), tramp_m, chg, cons(ins, acc))
            } else {
                xa_be_x64_ddb_apply_tramps(tail(xs), tramp_m, true, cons(vec![op, nth(1, ins), nt], acc))
            }
        } else if (((op == 7) || (op == 8)) && tramp_m.contains_key(nth(1, ins))) {
            let nt = xa_be_x64_ddb_resolve(nth(1, ins), tramp_m, 8);
            if (nt == nth(1, ins)) {
                xa_be_x64_ddb_apply_tramps(tail(xs), tramp_m, chg, cons(ins, acc))
            } else {
                xa_be_x64_ddb_apply_tramps(tail(xs), tramp_m, true, cons(vec![op, nt], acc))
            }
        } else {
            xa_be_x64_ddb_apply_tramps(tail(xs), tramp_m, chg, cons(ins, acc))
        }
    }
}

/// Thread empty local trampolines and remove unreachable local basic blocks (such as 0-indegree trampolines or dead
/// exits left after branch folding, jump threading, shrink-wrapping, or external-tailcall rewrites) so ACR CFG
/// verification sees no orphan roots and `xa-peephole-o2` leaves no dead trampoline blocks behind.
pub fn xa_be_x64_drop_dead_blks(ir: Val, ref0: Val) -> Val {
    if ir.is_none() {
        ir
    } else {
        let r0 = (if ref0.is_none() { HashMap::new() } else { ref0 });
        let rg = xa_be_x64_peep_def_lbl_span(ir, 0, 0, None);
        let bs_p = ((!rg.is_none()) && (al_wrap((tail(rg) - head(rg))) <= 65535));
        let lo = (if al_truthy(&(bs_p)) { head(rg) } else { 0 });
        let hi = (if al_truthy(&(bs_p)) { tail(rg) } else { -1 });
        let idx = if al_truthy(&(bs_p)) {
            xa_be_x64_ddb_index_bs(ir, None, r0, xa_be_x64_ddb_seed_bits((if (r0.len() == 0) { None } else { map_keys(r0) }), vec![0; (al_wrap((al_wrap((hi - lo)) + 1))) as usize], lo, hi), lo, hi, r0, None, HashMap::new())
        } else {
            xa_be_x64_ddb_index(ir, None, r0, r0, None, HashMap::new())
        };
        let tm0 = nth(3, idx);
        let tm = if (tm0.len() == 0) {
            tm0
        } else {
            xa_be_x64_ddb_prune_tramps(map_keys(tm0), nth(1, idx), tm0)
        };
        let tr = (if (tm.len() == 0) { cons(ir, None) } else { xa_be_x64_ddb_apply_tramps(ir, tm, None, None) });
        let ir1 = head(tr);
        if (!(al_truthy(&(tail(tr))) ||
            al_truthy(&(if al_truthy(&(bs_p)) {
                xa_be_x64_ddb_unreferenced_bs_p(nth(2, idx), nth(0, idx), nth(4, idx), lo, hi)
            } else {
                xa_be_x64_ddb_unreferenced_p(nth(2, idx), nth(0, idx))
            })))) {
            ir1
        } else {
            let sp = xa_be_x64_lv_split(ir1, None, None, 0, None, None, None, None, None, HashMap::new());
            let blks_raw = nth(0, sp);
            let l2b = nth(1, sp);
            if blks_raw.is_none() {
                ir1
            } else {
                let blks = xa_air_list_to_vec(blks_raw);
                let nb = blks.len();
                let reach = xa_be_x64_ddb_seed(blks, 0, nb, nth(1, idx), l2b, None, HashMap::new());
                if (reach.len() == nb) {
                    ir1
                } else {
                    xa_be_x64_ddb_emit(blks, 0, nb, reach, None)
                }
            }
        }
    }
}

/// Hoist single-predecessor cold edge stubs into their unique target blocks and collapse exposed fallthrough branches.
pub fn xa_be_x64_post_lv_br_clean(ir: Val, ref0: Val, cold_first: Val, counted_p: Val) -> Val {
    let keep_lbl = (if (pairp(cold_first) && (head(cold_first) == 0)) { nth(1, cold_first) } else { None });
    let bc1 = xa_be_x64_br_clean(ir);
    let ir1 = head(bc1);
    let cands = if al_truthy(&(tail(bc1))) {
        xa_be_x64_stub_candidates(ir1, None, keep_lbl, None)
    } else {
        None
    };
    let ir2 = if cands.is_none() {
        ir1
    } else {
        {
            let sc = xa_be_x64_stub_scan(ir1, None, HashMap::new(), HashMap::new(), ref0);
            let col = xa_be_x64_stub_collect(cands, nth(0, sc), nth(1, sc), nth(2, sc), HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new());
            if ((nth(0, col)).len() == 0) {
                ir1
            } else {
                head(xa_be_x64_br_clean(xa_be_x64_stub_rewrite(ir1, nth(0, col), nth(1, col), nth(2, col), None)))
            }
        }
    };
    xa_be_x64_drop_dead_blks(ir2, if keep_lbl.is_none() {
        ref0
    } else {
        map_put((if ref0.is_none() { HashMap::new() } else { ref0 }), keep_lbl, true)
    })
}

/// Mark an 8-byte aligned range `[off .. off + n - 8]` in `used-m` for dead stack-slot store analysis.
pub fn xa_be_x64_dss_mark_span(off: Val, n: Val, used_m: Val) -> Val {
    if (n <= 0) {
        used_m
    } else {
        xa_be_x64_dss_mark_span(al_wrap((off + 8)), al_wrap((n - 8)), (if used_m.contains_key(off) { used_m } else { map_put(used_m, off, true) }))
    }
}

/// Mark the `[rbp - 8q]` save slot of one no-heap-regs header field `q` (`2..6`, `0` = none) in `used-m`.
// local
fn xa_be_x64_dss_nhr_q(q: Val, used_m: Val) -> Val {
    if ((q >= 2) && (q <= 6)) {
        map_put(used_m, al_wrap((0 - al_wrap((q << 3)))), true)
    } else {
        used_m
    }
}

/// Mark the `r12`/`r13` save slots a `push-i` no-heap-regs header `0x5A5A5A00 | (q12 << 4) | q13` declares: on an error
/// trap rt_restore_heap_regs reloads `r12`/`r13` from them, so their saves stay live after the epilogue reload is folded.
// local
fn xa_be_x64_dss_nhr_mark(h: Val, used_m: Val) -> Val {
    if (numberp(h) && ((h & -256) == 1515870720)) {
        xa_be_x64_dss_nhr_q((h & 15), xa_be_x64_dss_nhr_q(((h >> 4) & 15), used_m))
    } else {
        used_m
    }
}

/// Scan IR for all read/address-taken `[rbp + off]` slots (including the no-heap-regs header save slots, see
/// xa-be-x64-dss-nhr-mark); returns `'bail` if an unaligned negative-rbp access or an `lea` targeting the raw/tmp region
/// `[safe-slot-min, gc-floor)` escapes.
pub fn xa_be_x64_dss_scan_ex(xs: Val, gc_floor: Val, safe_slot_min: Val, used_m: Val) -> Val {
    if xs.is_none() {
        used_m
    } else {
        let ins = head(xs);
        let op = head(ins);
        match op {
            20 => {
                xa_be_x64_dss_scan_ex(tail(xs), gc_floor, safe_slot_min, xa_be_x64_dss_nhr_mark(nth(1, ins), used_m))
            }
            2 | 38 | 135 | 143 | 245 | 261 => {
                if (nth(2, ins) == 5) {
                    let off = nth(3, ins);
                    if (off < 0) {
                        if (!((off & 7) == 0)) {
                            sym("bail")
                        } else {
                            xa_be_x64_dss_scan_ex(tail(xs), gc_floor, safe_slot_min, (if used_m.contains_key(off) { used_m } else { map_put(used_m, off, true) }))
                        }
                    } else {
                        xa_be_x64_dss_scan_ex(tail(xs), gc_floor, safe_slot_min, used_m)
                    }
                } else {
                    xa_be_x64_dss_scan_ex(tail(xs), gc_floor, safe_slot_min, used_m)
                }
            }
            95 | 114 => {
                if ((nth(2, ins) == 5) && (nth(3, ins) < 0)) {
                    if (!((nth(3, ins) & 7) == 0)) {
                        sym("bail")
                    } else {
                        xa_be_x64_dss_scan_ex(tail(xs), gc_floor, safe_slot_min, map_put(used_m, nth(3, ins), true))
                    }
                } else {
                    xa_be_x64_dss_scan_ex(tail(xs), gc_floor, safe_slot_min, used_m)
                }
            }
            81 | 97 | 111 | 126 | 134 | 171 => {
                if ((nth(2, ins) == 5) && (nth(3, ins) < 0)) {
                    if (!((nth(3, ins) & 7) == 0)) {
                        sym("bail")
                    } else {
                        xa_be_x64_dss_scan_ex(tail(xs), gc_floor, safe_slot_min, xa_be_x64_dss_mark_span(nth(3, ins), 16, used_m))
                    }
                } else {
                    xa_be_x64_dss_scan_ex(tail(xs), gc_floor, safe_slot_min, used_m)
                }
            }
            106 | 121 | 127 => {
                if ((nth(2, ins) == 5) && (nth(3, ins) < 0)) {
                    if (!((nth(3, ins) & 7) == 0)) {
                        sym("bail")
                    } else {
                        xa_be_x64_dss_scan_ex(tail(xs), gc_floor, safe_slot_min, xa_be_x64_dss_mark_span(nth(3, ins), 32, used_m))
                    }
                } else {
                    xa_be_x64_dss_scan_ex(tail(xs), gc_floor, safe_slot_min, used_m)
                }
            }
            98 | 151 => {
                if ((nth(1, ins) == 5) && (nth(2, ins) < 0)) {
                    if (!((nth(2, ins) & 7) == 0)) {
                        sym("bail")
                    } else {
                        xa_be_x64_dss_scan_ex(tail(xs), gc_floor, safe_slot_min, xa_be_x64_dss_mark_span(nth(2, ins), 16, used_m))
                    }
                } else {
                    xa_be_x64_dss_scan_ex(tail(xs), gc_floor, safe_slot_min, used_m)
                }
            }
            107 | 122 | 128 => {
                if ((nth(1, ins) == 5) && (nth(2, ins) < 0)) {
                    if (!((nth(2, ins) & 7) == 0)) {
                        sym("bail")
                    } else {
                        xa_be_x64_dss_scan_ex(tail(xs), gc_floor, safe_slot_min, xa_be_x64_dss_mark_span(nth(2, ins), 32, used_m))
                    }
                } else {
                    xa_be_x64_dss_scan_ex(tail(xs), gc_floor, safe_slot_min, used_m)
                }
            }
            39 | 136 | 144 | 96 | 115 => {
                if ((nth(1, ins) == 5) && (nth(2, ins) < 0)) {
                    if (!((nth(2, ins) & 7) == 0)) {
                        sym("bail")
                    } else {
                        xa_be_x64_dss_scan_ex(tail(xs), gc_floor, safe_slot_min, map_put(used_m, nth(2, ins), true))
                    }
                } else {
                    xa_be_x64_dss_scan_ex(tail(xs), gc_floor, safe_slot_min, used_m)
                }
            }
            14 => {
                if ((nth(2, ins) == 5) && (nth(3, ins) < gc_floor) && (nth(3, ins) >= safe_slot_min)) {
                    sym("bail")
                } else {
                    xa_be_x64_dss_scan_ex(tail(xs), gc_floor, safe_slot_min, used_m)
                }
            }
            148 => {
                if ((nth(2, ins) == 5) || (nth(3, ins) == 5)) {
                    sym("bail")
                } else {
                    xa_be_x64_dss_scan_ex(tail(xs), gc_floor, safe_slot_min, used_m)
                }
            }
            40 | 42 | 44 | 187 | 196 | 197 | 120 | 246 | 247 => {
                if (nth(2, ins) == 5) {
                    sym("bail")
                } else {
                    xa_be_x64_dss_scan_ex(tail(xs), gc_floor, safe_slot_min, used_m)
                }
            }
            41 | 43 | 45 | 188 | 190 | 248 | 72 | 73 | 74 => {
                if (nth(1, ins) == 5) {
                    sym("bail")
                } else {
                    xa_be_x64_dss_scan_ex(tail(xs), gc_floor, safe_slot_min, used_m)
                }
            }
            210 => {
                if ((nth(2, ins) == 5) || (nth(3, ins) == 5)) {
                    sym("bail")
                } else {
                    xa_be_x64_dss_scan_ex(tail(xs), gc_floor, safe_slot_min, used_m)
                }
            }
            211 => {
                if ((nth(1, ins) == 5) || (nth(2, ins) == 5)) {
                    sym("bail")
                } else {
                    xa_be_x64_dss_scan_ex(tail(xs), gc_floor, safe_slot_min, used_m)
                }
            }
            _ => {
                xa_be_x64_dss_scan_ex(tail(xs), gc_floor, safe_slot_min, used_m)
            }
        }
    }
}

/// Backwards-compatible 2-argument dead-slot-store scanner (bails on any negative `lea [rbp+off]`).
pub fn xa_be_x64_dss_scan(xs: Val, used_m: Val) -> Val {
    xa_be_x64_dss_scan_ex(xs, 0, -1000000000, used_m)
}

/// Drop stores `(3 5 off r)` / `(142 5 off imm)` to raw/tmp slots strictly below `gc-floor` that are never read.
pub fn xa_be_x64_dss_filter(xs: Val, gc_floor: Val, safe_slot_min: Val, used_m: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        let op = head(ins);
        if (((op == 3) || (op == 142)) &&
            (nth(1, ins) == 5) &&
            al_truthy(&({
                let off = nth(2, ins);
                ((off < gc_floor) && ((off >= safe_slot_min) && (!used_m.contains_key(off))))
            }))) {
            xa_be_x64_dss_filter(tail(xs), gc_floor, safe_slot_min, used_m, acc)
        } else {
            xa_be_x64_dss_filter(tail(xs), gc_floor, safe_slot_min, used_m, cons(ins, acc))
        }
    }
}

/// Collect `nhr` `r12`/`r13` pinned save slots from op `20` (`push-i 0x5A5A5A..`) so intra-block DSE never drops them.
// local
fn xa_be_x64_dss_pin_scan(xs: Val, pin_m: Val) -> Val {
    if xs.is_none() {
        pin_m
    } else {
        let ins = head(xs);
        xa_be_x64_dss_pin_scan(tail(xs), (if (head(ins) == 20) { xa_be_x64_dss_nhr_mark(nth(1, ins), pin_m) } else { pin_m }))
    }
}

/// Remove slots in `[off .. off + n - 8]` from `dead-m` (an intervening load of any slot in the span keeps earlier stores live).
// local
fn xa_be_x64_dss_del_span(off: Val, n: Val, dead_m: Val) -> Val {
    if (n <= 0) {
        dead_m
    } else {
        xa_be_x64_dss_del_span(al_wrap((off + 8)), al_wrap((n - 8)), (if dead_m.contains_key(off) { map_del(dead_m, off) } else { dead_m }))
    }
}

/// Backward straight-line intra-block DSE over safe non-GC spill slots `[safe-slot-min, gc-floor)` (caller already
/// verified via `xa-be-x64-dss-scan-ex` != `'bail` that no `rbp` address escapes or unaligned negative-rbp access exists).
/// Resets `dead-m` at every control-flow/call/trap/div boundary and excludes `pin-m` (`nhr` trap-reload slots).
// local
fn xa_be_x64_dss_intra_rev(rxs: Val, gc_floor: Val, safe_slot_min: Val, pin_m: Val, dead_m: Val, acc: Val, chg: Val) -> Val {
    if rxs.is_none() {
        cons(acc, chg)
    } else {
        let ins = head(rxs);
        let op = head(ins);
        let rest = tail(rxs);
        match op {
            3 | 142 => {
                if (nth(1, ins) == 5) {
                    let off = nth(2, ins);
                    if ((off < gc_floor) && (off >= safe_slot_min) && (!pin_m.contains_key(off))) {
                        if dead_m.contains_key(off) {
                            xa_be_x64_dss_intra_rev(rest, gc_floor, safe_slot_min, pin_m, dead_m, acc, true)
                        } else {
                            xa_be_x64_dss_intra_rev(rest, gc_floor, safe_slot_min, pin_m, map_put(dead_m, off, true), cons(ins, acc), chg)
                        }
                    } else {
                        xa_be_x64_dss_intra_rev(rest, gc_floor, safe_slot_min, pin_m, dead_m, cons(ins, acc), chg)
                    }
                } else {
                    xa_be_x64_dss_intra_rev(rest, gc_floor, safe_slot_min, pin_m, dead_m, cons(ins, acc), chg)
                }
            }
            2 | 38 | 135 | 143 | 245 | 261 | 95 | 114 => {
                let d1 = if ((nth(2, ins) == 5) && dead_m.contains_key(nth(3, ins))) {
                    map_del(dead_m, nth(3, ins))
                } else {
                    dead_m
                };
                xa_be_x64_dss_intra_rev(rest, gc_floor, safe_slot_min, pin_m, d1, cons(ins, acc), chg)
            }
            81 | 97 | 111 | 126 | 134 | 171 => {
                let d1 = (if (nth(2, ins) == 5) { xa_be_x64_dss_del_span(nth(3, ins), 16, dead_m) } else { dead_m });
                xa_be_x64_dss_intra_rev(rest, gc_floor, safe_slot_min, pin_m, d1, cons(ins, acc), chg)
            }
            106 | 121 | 127 => {
                let d1 = (if (nth(2, ins) == 5) { xa_be_x64_dss_del_span(nth(3, ins), 32, dead_m) } else { dead_m });
                xa_be_x64_dss_intra_rev(rest, gc_floor, safe_slot_min, pin_m, d1, cons(ins, acc), chg)
            }
            98 | 151 => {
                let d1 = (if (nth(1, ins) == 5) { xa_be_x64_dss_del_span(nth(2, ins), 16, dead_m) } else { dead_m });
                xa_be_x64_dss_intra_rev(rest, gc_floor, safe_slot_min, pin_m, d1, cons(ins, acc), chg)
            }
            107 | 122 | 128 => {
                let d1 = (if (nth(1, ins) == 5) { xa_be_x64_dss_del_span(nth(2, ins), 32, dead_m) } else { dead_m });
                xa_be_x64_dss_intra_rev(rest, gc_floor, safe_slot_min, pin_m, d1, cons(ins, acc), chg)
            }
            39 | 136 | 144 | 96 | 115 => {
                let d1 = if ((nth(1, ins) == 5) && dead_m.contains_key(nth(2, ins))) {
                    map_del(dead_m, nth(2, ins))
                } else {
                    dead_m
                };
                xa_be_x64_dss_intra_rev(rest, gc_floor, safe_slot_min, pin_m, d1, cons(ins, acc), chg)
            }
            0 | 5 | 6 | 7 | 8 | 9 | 15 | 20 | 21 | 51 | 53 | 54 | 55 | 59 | 60 | 63 | 64 | 65 | 66 | 67 | 68 | 71 | 72 | 73 | 74 | 75 | 186 | 191 | 238 | 243 | 244 => {
                xa_be_x64_dss_intra_rev(rest, gc_floor, safe_slot_min, pin_m, (if (dead_m.len() == 0) { dead_m } else { HashMap::new() }), cons(ins, acc), chg)
            }
            _ => {
                xa_be_x64_dss_intra_rev(rest, gc_floor, safe_slot_min, pin_m, dead_m, cons(ins, acc), chg)
            }
        }
    }
}

/// Assigns bit indices `0..k-1` (`k <= 58`, strictly within signed 61-bit fixnum) to all safe, non-pinned, read spill slots.
// local
fn xa_be_x64_dss_slot_bits(ks: Val, gc_floor: Val, safe_slot_min: Val, pin_m: Val, idx: Val, m: Val) -> Val {
    if ks.is_none() {
        cons(idx, m)
    } else if (idx >= 58) {
        cons(-1, m)
    } else {
        let off = head(ks);
        if ((off < gc_floor) && (off >= safe_slot_min) && (!pin_m.contains_key(off))) {
            xa_be_x64_dss_slot_bits(tail(ks), gc_floor, safe_slot_min, pin_m, al_wrap((idx + 1)), map_put(m, off, idx))
        } else {
            xa_be_x64_dss_slot_bits(tail(ks), gc_floor, safe_slot_min, pin_m, idx, m)
        }
    }
}

/// Bitmask of tracked slots in `sm` overlapping `[off .. off + n - 8]`.
// local
fn xa_be_x64_dss_span_mask(off: Val, n: Val, sm: Val, acc: i64) -> i64 {
    if (n <= 0) {
        acc
    } else {
        let b = sm.get(off);
        xa_be_x64_dss_span_mask(al_wrap((off + 8)), al_wrap((n - 8)), sm, (if b.is_none() { acc } else { (acc | al_wrap((1 << (b & 63)))) }))
    }
}

/// Bitmask of tracked spill slots READ by instruction `ins` (0 for non-rbp/non-read ops, -1 for `op 60` indirect jmp).
// local
fn xa_be_x64_dss_ins_read_mask(ins: Val, sm: Val) -> i64 {
    let op = head(ins);
    match op {
        2 | 38 | 135 | 143 | 245 | 261 | 95 | 114 => {
            if (nth(2, ins) == 5) {
                let b = sm.get(nth(3, ins));
                if b.is_none() {
                    0
                } else {
                    al_wrap((1 << (b & 63)))
                }
            } else {
                0
            }
        }
        81 | 97 | 111 | 126 | 134 | 171 => {
            if (nth(2, ins) == 5) {
                xa_be_x64_dss_span_mask(nth(3, ins), 16, sm, 0)
            } else {
                0
            }
        }
        106 | 121 | 127 => {
            if (nth(2, ins) == 5) {
                xa_be_x64_dss_span_mask(nth(3, ins), 32, sm, 0)
            } else {
                0
            }
        }
        98 | 151 => {
            if (nth(1, ins) == 5) {
                xa_be_x64_dss_span_mask(nth(2, ins), 16, sm, 0)
            } else {
                0
            }
        }
        107 | 122 | 128 => {
            if (nth(1, ins) == 5) {
                xa_be_x64_dss_span_mask(nth(2, ins), 32, sm, 0)
            } else {
                0
            }
        }
        39 | 136 | 144 | 96 | 115 => {
            if (nth(1, ins) == 5) {
                let b = sm.get(nth(2, ins));
                if b.is_none() {
                    0
                } else {
                    al_wrap((1 << (b & 63)))
                }
            } else {
                0
            }
        }
        60 => {
            -1
        }
        _ => {
            0
        }
    }
}

/// Tracked spill-slot bit WRITTEN (killed) by `(3|142 5 off ...)`, or -1.
// local
fn xa_be_x64_dss_ins_kill_bit(ins: Val, sm: Val) -> i64 {
    let op = head(ins);
    if (((op == 3) || (op == 142)) && (nth(1, ins) == 5)) {
        let b = sm.get(nth(2, ins));
        if b.is_none() {
            -1
        } else {
            b
        }
    } else {
        -1
    }
}

/// Split flat MIR `xs` into basic blocks `(vec rev-insts succ-lbls fall-p)` and map `lbl -> bid`.
// local
fn xa_be_x64_dss_split(xs: Val, bid: i64, cur_rev: Val, lbl_m: Val, blks: Val) -> Val {
    if xs.is_none() {
        let blks1 = (if cur_rev.is_none() { blks } else { cons(vec![cur_rev, None, None], blks) });
        cons(xa_air_list_to_vec(reverse(blks1)), lbl_m)
    } else {
        let ins = head(xs);
        let op = head(ins);
        let r1 = tail(xs);
        if (op == 0) {
            let blks1 = (if cur_rev.is_none() { blks } else { cons(vec![cur_rev, None, true], blks) });
            let nbid = (if cur_rev.is_none() { bid } else { al_wrap((bid + 1)) });
            xa_be_x64_dss_split(r1, nbid, vec![ins], map_put(lbl_m, nth(1, ins), nbid), blks1)
        } else if ((op == 5) || (op == 6)) {
            xa_be_x64_dss_split(r1, al_wrap((bid + 1)), None, lbl_m, cons(vec![cons(ins, cur_rev), vec![nth(2, ins)], true], blks))
        } else if ((op == 7) || (op == 8)) {
            xa_be_x64_dss_split(r1, al_wrap((bid + 1)), None, lbl_m, cons(vec![cons(ins, cur_rev), vec![nth(1, ins)], None], blks))
        } else if ((op == 21) || (op == 60)) {
            xa_be_x64_dss_split(r1, al_wrap((bid + 1)), None, lbl_m, cons(vec![cons(ins, cur_rev), None, None], blks))
        } else {
            xa_be_x64_dss_split(r1, bid, cons(ins, cur_rev), lbl_m, blks)
        }
    }
}

/// Summarize reversed block instructions into `(cons use-mask kill-mask)` (`all-m` on indirect jmp `op 60`).
// local
fn xa_be_x64_dss_blk_uk(rins: Val, sm: Val, all_m: i64, u: i64, k: i64) -> Val {
    if rins.is_none() {
        cons(u, k)
    } else {
        let ins = head(rins);
        let rm = xa_be_x64_dss_ins_read_mask(ins, sm);
        let kb = xa_be_x64_dss_ins_kill_bit(ins, sm);
        if (rm < 0) {
            xa_be_x64_dss_blk_uk(tail(rins), sm, all_m, all_m, 0)
        } else if (kb >= 0) {
            let bm = al_wrap((1 << (kb & 63)));
            xa_be_x64_dss_blk_uk(tail(rins), sm, all_m, (u & (all_m ^ bm)), (k | bm))
        } else if (!(rm == 0)) {
            xa_be_x64_dss_blk_uk(tail(rins), sm, all_m, (u | rm), (k & (all_m ^ rm)))
        } else {
            xa_be_x64_dss_blk_uk(tail(rins), sm, all_m, u, k)
        }
    }
}

/// Compute block summary vector `#(use kill succ-bids)` for every block `0..nb-1`.
// local
fn xa_be_x64_dss_prep(blks: Vec<Val>, b: i64, nb: i64, lbl_m: Val, sm: Val, all_m: i64, acc: Val) -> Val {
    if (b >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let bk = al_vec_ref(blks, b);
        let uk = xa_be_x64_dss_blk_uk(bk[0], sm, all_m, 0, 0);
        let sb0 = (if (al_truthy(&(bk[2])) && (al_wrap((b + 1)) < nb)) { vec![al_wrap((b + 1))] } else { None });
        let sbs = xa_be_x64_dss_map_succs(bk[1], lbl_m, sb0);
        xa_be_x64_dss_prep(blks, al_wrap((b + 1)), nb, lbl_m, sm, all_m, cons(vec![head(uk), tail(uk), sbs], acc))
    }
}

// local
fn xa_be_x64_dss_map_succs(lbls: Val, lbl_m: Val, acc: Val) -> Val {
    if lbls.is_none() {
        acc
    } else {
        let id = lbl_m.get(head(lbls));
        xa_be_x64_dss_map_succs(tail(lbls), lbl_m, (if id.is_none() { acc } else { cons(id, acc) }))
    }
}

/// Union live-in masks of successor block ids `sbs`.
// local
fn xa_be_x64_dss_succ_live(sbs: Val, lin: Val, acc: i64) -> i64 {
    if sbs.is_none() {
        acc
    } else {
        xa_be_x64_dss_succ_live(tail(sbs), lin, (acc | al_vec_ref(lin, head(sbs))))
    }
}

/// One backward liveness sweep over `nb-1..0`; returns `(cons lin chg)`.
// local
fn xa_be_x64_dss_fp_sweep(sum_2: Vec<Val>, b: i64, all_m: i64, lin: Val, chg: Val) -> Val {
    if (b < 0) {
        cons(lin, chg)
    } else {
        let sb = al_vec_ref(sum_2, b);
        let lo = xa_be_x64_dss_succ_live(sb[2], lin, 0);
        let nv = (sb[0] | (lo & (all_m ^ sb[1])));
        let ov = al_vec_ref(lin, b);
        if (nv == ov) {
            xa_be_x64_dss_fp_sweep(sum_2, al_wrap((b - 1)), all_m, lin, chg)
        } else {
            xa_be_x64_dss_fp_sweep(sum_2, al_wrap((b - 1)), all_m, i64_vec_set(lin, b, nv), true)
        }
    }
}

/// Fail closed (`nil`) if backward liveness has not converged within `rounds` iterations.
// local
fn xa_be_x64_dss_fp(sum_2: Vec<Val>, nb: i64, all_m: i64, rounds: i64, lin: Val) -> Val {
    if (rounds <= 0) {
        None
    } else {
        let r = xa_be_x64_dss_fp_sweep(sum_2, al_wrap((nb - 1)), all_m, lin, None);
        if al_truthy(&(tail(r))) {
            xa_be_x64_dss_fp(sum_2, nb, all_m, al_wrap((rounds - 1)), head(r))
        } else {
            head(r)
        }
    }
}

/// Filter one block backward using exact `live` bitmask; returns `(cons fwd-insts chg)`.
// local
fn xa_be_x64_dss_filt_blk(rins: Val, sm: Val, all_m: i64, live: i64, acc: Val, chg: Val) -> Val {
    if rins.is_none() {
        cons(acc, chg)
    } else {
        let ins = head(rins);
        let rm = xa_be_x64_dss_ins_read_mask(ins, sm);
        let kb = xa_be_x64_dss_ins_kill_bit(ins, sm);
        if (rm < 0) {
            xa_be_x64_dss_filt_blk(tail(rins), sm, all_m, all_m, cons(ins, acc), chg)
        } else if (kb >= 0) {
            let bm = al_wrap((1 << (kb & 63)));
            if ((live & bm) == 0) {
                xa_be_x64_dss_filt_blk(tail(rins), sm, all_m, live, acc, true)
            } else {
                xa_be_x64_dss_filt_blk(tail(rins), sm, all_m, (live & (all_m ^ bm)), cons(ins, acc), chg)
            }
        } else if (!(rm == 0)) {
            xa_be_x64_dss_filt_blk(tail(rins), sm, all_m, (live | rm), cons(ins, acc), chg)
        } else {
            xa_be_x64_dss_filt_blk(tail(rins), sm, all_m, live, cons(ins, acc), chg)
        }
    }
}

// local
fn xa_be_x64_dss_rebuild(blks: Vec<Val>, sum_2: Vec<Val>, b: i64, sm: Val, all_m: i64, lin: Val, acc: Val, chg: Val) -> Val {
    if (b < 0) {
        cons(acc, chg)
    } else {
        let lo = xa_be_x64_dss_succ_live((al_vec_ref(sum_2, b))[2], lin, 0);
        let r = xa_be_x64_dss_filt_blk((al_vec_ref(blks, b))[0], sm, all_m, lo, acc, chg);
        xa_be_x64_dss_rebuild(blks, sum_2, al_wrap((b - 1)), sm, all_m, lin, head(r), tail(r))
    }
}

/// True when any string operand of `args` is a local label defined in `lbl-m`.
// local
fn xa_be_x64_dss_args_ref_lbl_p(args: Val, lbl_m: Val) -> Val {
    if args.is_none() {
        None
    } else if (stringp(head(args)) && lbl_m.contains_key(head(args))) {
        true
    } else {
        xa_be_x64_dss_args_ref_lbl_p(tail(args), lbl_m)
    }
}

/// True when any non-label/non-branch instruction in `xs` references a local label in `lbl-m`
/// (e.g. `h.catch.enter` taking a handler label via `op 15` or local continuations; indirect jump tables use `op 60`)
/// or updates the catch stack (`op 71` `mov gs:[208], r`).
// local
fn xa_be_x64_dss_has_addr_lbl_p(xs: Val, lbl_m: Val) -> Val {
    if xs.is_none() {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        if ((op == 0) || (op == 5) || (op == 6) || (op == 7) || (op == 8)) {
            xa_be_x64_dss_has_addr_lbl_p(tail(xs), lbl_m)
        } else if (((op == 71) && (nth(1, ins) == 208)) ||
            (((op == 15) || (op == 16)) && lbl_m.contains_key(nth(2, ins))) ||
            (((op == 17) || (op == 47)) &&
                (lbl_m.contains_key(nth(1, ins)) || lbl_m.contains_key(nth(2, ins)))) ||
            al_truthy(&(xa_be_x64_dss_args_ref_lbl_p(tail(ins), lbl_m)))) {
            true
        } else {
            xa_be_x64_dss_has_addr_lbl_p(tail(xs), lbl_m)
        }
    }
}

/// Run cross-block backward spill-slot DSE when <= 58 tracked slots exist and no local label has its address taken
/// (failing closed to intra-block DSE on catch handlers / jump tables / non-convergent CFGs).
// local
fn xa_be_x64_dss_cfg(ir: Val, gc_floor: Val, safe_slot_min: Val, used_m: Val, pin_m: Val) -> Val {
    let sb = xa_be_x64_dss_slot_bits(map_keys(used_m), gc_floor, safe_slot_min, pin_m, 0, HashMap::new());
    let k = head(sb);
    let sm = tail(sb);
    if (k <= 0) {
        let r = xa_be_x64_dss_intra_rev(reverse(ir), gc_floor, safe_slot_min, pin_m, HashMap::new(), None, None);
        if al_truthy(&(tail(r))) {
            head(r)
        } else {
            ir
        }
    } else {
        let all_m = al_wrap((al_wrap((1 << (k & 63))) - 1));
        let sp = xa_be_x64_dss_split(ir, 0, None, HashMap::new(), None);
        let blks = head(sp);
        let lbl_m = tail(sp);
        let nb = blks.len();
        if al_truthy(&(xa_be_x64_dss_has_addr_lbl_p(ir, lbl_m))) {
            let r = xa_be_x64_dss_intra_rev(reverse(ir), gc_floor, safe_slot_min, pin_m, HashMap::new(), None, None);
            if al_truthy(&(tail(r))) {
                head(r)
            } else {
                ir
            }
        } else {
            let sum_2 = xa_be_x64_dss_prep(blks, 0, nb, lbl_m, sm, all_m, None);
            let lin = xa_be_x64_dss_fp(sum_2, nb, all_m, 32, vec![0; (nb) as usize]);
            if lin.is_none() {
                let r = xa_be_x64_dss_intra_rev(reverse(ir), gc_floor, safe_slot_min, pin_m, HashMap::new(), None, None);
                if al_truthy(&(tail(r))) {
                    head(r)
                } else {
                    ir
                }
            } else {
                let res = xa_be_x64_dss_rebuild(blks, sum_2, al_wrap((nb - 1)), sm, all_m, lin, None, None);
                if al_truthy(&(tail(res))) {
                    head(res)
                } else {
                    ir
                }
            }
        }
    }
}

/// Eliminate dead stores to non-GC raw/scratch stack slots (`off < gc-floor`, `off >= safe-slot-min`):
/// globally unread slots + cross-block backward liveness DSE (fallback: intra-block when > 58 spill slots or catch/addr label).
pub fn xa_be_x64_dead_slot_stores(ir: Val, fr: Val, safe_slot_min: Val, has_fp_get_p: Val) -> Val {
    let gc_floor = if al_truthy(&(xa_be_x64_fr_counted_p(fr))) {
        al_wrap((-8 - al_wrap((8 * xa_be_x64_fr_n_tot(fr)))))
    } else {
        al_wrap((-8 - al_wrap((8 * xa_list_len(xa_be_x64_fr_saved_raw_offs(fr))))))
    };
    if (al_truthy(&(has_fp_get_p)) ||
        al_truthy(&(xa_be_x64_fr_frameless_p(fr))) ||
        (safe_slot_min >= gc_floor) ||
        (al_wrap((0 - xa_be_x64_fr_tot_bytes(fr))) >= gc_floor)) {
        ir
    } else {
        let used_m = xa_be_x64_dss_scan_ex(ir, gc_floor, safe_slot_min, HashMap::new());
        if al_eq(used_m, sym("bail")) {
            ir
        } else {
            let ir1 = if al_truthy(&(xa_be_x64_dss_any_dead_p(ir, gc_floor, safe_slot_min, used_m))) {
                xa_be_x64_dss_filter(ir, gc_floor, safe_slot_min, used_m, None)
            } else {
                ir
            };
            let pin_m = xa_be_x64_dss_pin_scan(ir1, HashMap::new());
            xa_be_x64_dss_cfg(ir1, gc_floor, safe_slot_min, used_m, pin_m)
        }
    }
}

/// True when some store of `xs` is one `xa-be-x64-dss-filter` drops (so a function without any keeps its list).
pub fn xa_be_x64_dss_any_dead_p(xs: Val, gc_floor: Val, safe_slot_min: Val, used_m: Val) -> Val {
    if xs.is_none() {
        None
    } else if al_truthy(&({
        let ins = head(xs);
        let op = head(ins);
        if ((op == 3) || (op == 142)) {
            if (nth(1, ins) == 5) {
                {
                    let off = nth(2, ins);
                    ((off < gc_floor) && ((off >= safe_slot_min) && (!used_m.contains_key(off))))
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
        xa_be_x64_dss_any_dead_p(tail(xs), gc_floor, safe_slot_min, used_m)
    }
}

/// Drop every key `off` of `sm` whose 8-byte slot `[off, off+8)` overlaps `[d, d+w)`.
// local
fn xa_be_x64_nts_kill_ov(ks: Val, d: Val, w: Val, sm: Val) -> Val {
    if ks.is_none() {
        sm
    } else {
        let off = head(ks);
        xa_be_x64_nts_kill_ov(tail(ks), d, w, (if ((d < al_wrap((off + 8))) && (off < al_wrap((d + w)))) { map_del(sm, off) } else { sm }))
    }
}

/// Prove which dedicated scratch slots in `safe-m` are never upward-exposed in any block, never aliased by an `rbp`
/// escape `< gc-floor`, and never touched by narrow/FP/vector `rbp` ops. Returns the surviving slot map.
// local
fn xa_be_x64_nts_scan(xs: Val, gc_floor: Val, safe_m: Val, wr_m: Val) -> Val {
    if (xs.is_none() || (safe_m.len() == 0)) {
        safe_m
    } else {
        let ins = head(xs);
        let op = head(ins);
        let r1 = tail(xs);
        match op {
            0 | 7 | 8 | 21 | 60 | 75 => {
                xa_be_x64_nts_scan(r1, gc_floor, safe_m, HashMap::new())
            }
            1 => {
                if (((nth(2, ins) == 5) && (!(nth(1, ins) == 4))) || ((nth(2, ins) == 4) && (!(nth(1, ins) == 5)))) {
                    HashMap::new()
                } else {
                    xa_be_x64_nts_scan(r1, gc_floor, safe_m, wr_m)
                }
            }
            3 | 142 => {
                if (nth(1, ins) == 5) {
                    let d = nth(2, ins);
                    if (((d & 7) == 0) && safe_m.contains_key(d)) {
                        xa_be_x64_nts_scan(r1, gc_floor, safe_m, map_put(wr_m, d, true))
                    } else {
                        xa_be_x64_nts_scan(r1, gc_floor, xa_be_x64_nts_kill_ov(map_keys(safe_m), d, 8, safe_m), wr_m)
                    }
                } else {
                    xa_be_x64_nts_scan(r1, gc_floor, safe_m, wr_m)
                }
            }
            2 => {
                if (nth(2, ins) == 5) {
                    let d = nth(3, ins);
                    if (!((d & 7) == 0)) {
                        xa_be_x64_nts_scan(r1, gc_floor, xa_be_x64_nts_kill_ov(map_keys(safe_m), d, 8, safe_m), wr_m)
                    } else if (safe_m.contains_key(d) && (!wr_m.contains_key(d))) {
                        xa_be_x64_nts_scan(r1, gc_floor, map_del(safe_m, d), wr_m)
                    } else {
                        xa_be_x64_nts_scan(r1, gc_floor, safe_m, wr_m)
                    }
                } else {
                    xa_be_x64_nts_scan(r1, gc_floor, safe_m, wr_m)
                }
            }
            38 | 95 | 114 | 135 | 143 | 245 | 261 => {
                if (nth(2, ins) == 5) {
                    xa_be_x64_nts_scan(r1, gc_floor, xa_be_x64_nts_kill_ov(map_keys(safe_m), nth(3, ins), 8, safe_m), wr_m)
                } else {
                    xa_be_x64_nts_scan(r1, gc_floor, safe_m, wr_m)
                }
            }
            39 | 96 | 115 | 136 | 144 => {
                if (nth(1, ins) == 5) {
                    xa_be_x64_nts_scan(r1, gc_floor, xa_be_x64_nts_kill_ov(map_keys(safe_m), nth(2, ins), 8, safe_m), wr_m)
                } else {
                    xa_be_x64_nts_scan(r1, gc_floor, safe_m, wr_m)
                }
            }
            81 | 97 | 111 | 126 | 134 | 171 => {
                if (nth(2, ins) == 5) {
                    xa_be_x64_nts_scan(r1, gc_floor, xa_be_x64_nts_kill_ov(map_keys(safe_m), nth(3, ins), 16, safe_m), wr_m)
                } else {
                    xa_be_x64_nts_scan(r1, gc_floor, safe_m, wr_m)
                }
            }
            98 | 151 => {
                if (nth(1, ins) == 5) {
                    xa_be_x64_nts_scan(r1, gc_floor, xa_be_x64_nts_kill_ov(map_keys(safe_m), nth(2, ins), 16, safe_m), wr_m)
                } else {
                    xa_be_x64_nts_scan(r1, gc_floor, safe_m, wr_m)
                }
            }
            106 | 121 | 127 => {
                if (nth(2, ins) == 5) {
                    xa_be_x64_nts_scan(r1, gc_floor, xa_be_x64_nts_kill_ov(map_keys(safe_m), nth(3, ins), 32, safe_m), wr_m)
                } else {
                    xa_be_x64_nts_scan(r1, gc_floor, safe_m, wr_m)
                }
            }
            107 | 122 | 128 => {
                if (nth(1, ins) == 5) {
                    xa_be_x64_nts_scan(r1, gc_floor, xa_be_x64_nts_kill_ov(map_keys(safe_m), nth(2, ins), 32, safe_m), wr_m)
                } else {
                    xa_be_x64_nts_scan(r1, gc_floor, safe_m, wr_m)
                }
            }
            14 => {
                if ((nth(2, ins) == 4) ||
                    ((nth(2, ins) == 5) && ((!(numberp(nth(3, ins)))) || (nth(3, ins) < gc_floor)))) {
                    HashMap::new()
                } else {
                    xa_be_x64_nts_scan(r1, gc_floor, safe_m, wr_m)
                }
            }
            148 => {
                if ((nth(2, ins) == 5) || (nth(3, ins) == 5) || (nth(2, ins) == 4)) {
                    HashMap::new()
                } else {
                    xa_be_x64_nts_scan(r1, gc_floor, safe_m, wr_m)
                }
            }
            40 | 42 | 44 | 120 | 187 | 196 | 197 | 210 | 246 | 247 => {
                if ((nth(2, ins) == 5) || (nth(3, ins) == 5)) {
                    HashMap::new()
                } else {
                    xa_be_x64_nts_scan(r1, gc_floor, safe_m, wr_m)
                }
            }
            41 | 43 | 45 | 72 | 73 | 74 | 188 | 190 | 211 | 248 => {
                if ((nth(1, ins) == 5) || (nth(2, ins) == 5)) {
                    HashMap::new()
                } else {
                    xa_be_x64_nts_scan(r1, gc_floor, safe_m, wr_m)
                }
            }
            _ => {
                xa_be_x64_nts_scan(r1, gc_floor, safe_m, wr_m)
            }
        }
    }
}

/// True when `ins` is a straight-line op inside a no-op `(3 5 off r) ... (2 r 5 off)` bracket that neither writes `r`
/// nor reads/writes `[rbp+off]` nor transfers control.
// local
fn xa_be_x64_nts_mid_ok_p(ins: Val, off: Val, r: Val) -> Val {
    let op = head(ins);
    match op {
        10 | 13 | 22 | 28 | 263 | 50 | 51 | 79 | 94 | 95 | 114 | 152 | 168 | 191 => {
            true
        }
        96 | 115 => {
            (!(nth(1, ins) == 5))
        }
        1 | 4 | 11 | 12 | 14 | 15 | 16 | 23 | 24 | 25 | 26 | 27 | 31 | 32 | 33 | 34 | 35 | 36 | 37 | 38 | 40 | 42 | 44 | 56 | 61 | 62 | 69 | 70 | 77 | 78 | 120 | 135 | 137 | 138 | 139 | 141 | 143 | 148 | 163 | 183 | 187 | 189 | 207 | 245 | 246 | 247 | 261 => {
            let d = nth(1, ins);
            ((!(d == r)) && (!(d == 5)))
        }
        2 => {
            let d = nth(1, ins);
            ((!(d == r)) && ((!(d == 5)) && ((!(nth(2, ins) == 5)) || (!(nth(3, ins) == off)))))
        }
        76 | 140 | 145 => {
            let d = nth(2, ins);
            ((!(d == r)) && (!(d == 5)))
        }
        _ => {
            None
        }
    }
}

/// True when `[rbp+off]` (already proven non-live-in to every block) has no read before overwrite/block-end in `xs`.
// local
fn xa_be_x64_nts_after_dead_p(off: Val, xs: Val, fuel: Val) -> Val {
    if xs.is_none() {
        true
    } else if (fuel <= 0) {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        if ((op == 0) || (op == 7) || (op == 8) || (op == 21) || (op == 60) || (op == 75)) {
            true
        } else if (((op == 3) || (op == 142)) && (nth(1, ins) == 5) && (nth(2, ins) == off)) {
            true
        } else if ((op == 2) && (nth(2, ins) == 5) && (nth(3, ins) == off)) {
            None
        } else {
            xa_be_x64_nts_after_dead_p(off, tail(xs), al_wrap((fuel - 1)))
        }
    }
}

/// Match `(3 5 off r); M[0..16]; (2 r 5 off)` where `M` never writes `r` and `off` is dead after the reload.
// local
fn xa_be_x64_nts_match(xs: Val, off: Val, r: Val, rem: Val, rev_mid: Val) -> Val {
    if xs.is_none() {
        None
    } else if al_truthy(&({
        let ins = head(xs);
        ((head(ins) == 2) && ((nth(1, ins) == r) && ((nth(2, ins) == 5) && (nth(3, ins) == off))))
    })) {
        if al_truthy(&(xa_be_x64_nts_after_dead_p(off, tail(xs), 64))) {
            cons(reverse(rev_mid), tail(xs))
        } else {
            None
        }
    } else if ((rem <= 0) || (!(al_truthy(&(xa_be_x64_nts_mid_ok_p(head(xs), off, r)))))) {
        None
    } else {
        xa_be_x64_nts_match(tail(xs), off, r, al_wrap((rem - 1)), cons(head(xs), rev_mid))
    }
}

/// Bitmask of GPRs written by `ins` (used to detect whether `r` was already defined earlier in the function).
// local
fn xa_be_x64_nts_def_bit(ins: Val) -> Val {
    let op = head(ins);
    match op {
        1 | 2 | 4 | 11 | 12 | 14 | 15 | 16 | 19 | 23 | 24 | 25 | 26 | 27 | 29 | 30 | 31 | 32 | 33 | 34 | 35 | 36 | 37 | 38 | 40 | 42 | 44 | 56 | 57 | 58 | 61 | 62 | 67 | 69 | 70 | 77 | 78 | 80 | 84 | 93 | 120 | 132 | 135 | 137 | 138 | 139 | 141 | 143 | 148 | 163 | 183 | 187 | 189 | 207 | 245 | 246 | 247 | 261 => {
            let d = nth(1, ins);
            if (numberp(d) && (d >= 0) && (d <= 15)) {
                al_wrap((1 << (d & 63)))
            } else {
                0
            }
        }
        76 | 140 | 145 => {
            let d = nth(2, ins);
            if (numberp(d) && (d >= 0) && (d <= 15)) {
                al_wrap((1 << (d & 63)))
            } else {
                0
            }
        }
        9 | 59 => {
            1
        }
        _ => {
            0
        }
    }
}

/// Rewrite `xs`, dropping every matched no-op temp-save/restore bracket over `safe-m` for a register `r` not yet
/// defined earlier in the function (preventing fake live-on-entry reads of uninitialized caller-saved GPRs).
// local
fn xa_be_x64_nts_rw(xs: Val, safe_m: Val, def_m: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        if ((head(ins) == 3) &&
            (nth(1, ins) == 5) &&
            safe_m.contains_key(nth(2, ins)) &&
            (!(nth(3, ins) == 4)) &&
            (!(nth(3, ins) == 5)) &&
            ((def_m & al_wrap((1 << (nth(3, ins) & 63)))) == 0)) {
            let hit = xa_be_x64_nts_match(tail(xs), nth(2, ins), nth(3, ins), 16, None);
            if hit.is_none() {
                xa_be_x64_nts_rw(tail(xs), safe_m, def_m, cons(ins, acc))
            } else {
                xa_be_x64_nts_rw(tail(hit), safe_m, def_m, xa_rev_prepend(head(hit), acc))
            }
        } else {
            xa_be_x64_nts_rw(tail(xs), safe_m, (def_m | xa_be_x64_nts_def_bit(ins)), cons(ins, acc))
        }
    }
}

/// Record aligned scratch slot `off` in `m` when it lies strictly below `gc-floor` and at or above `safe-slot-min`.
// local
fn xa_be_x64_nts_add_slot(m: Val, off: Val, gc_floor: Val, safe_slot_min: Val) -> Val {
    if (numberp(off) && (off < gc_floor) && (off >= safe_slot_min) && ((off & 7) == 0)) {
        map_put(m, off, true)
    } else {
        m
    }
}

/// Eliminate post-liveness no-op scratch-slot save/restore brackets `(3 5 tmp r); M; (2 r 5 tmp)` whose body `M`
/// never modifies `r` (e.g. after peephole forwarding + liveness DCE deleted all scratch writes to `r`), so dead
/// uninitialized caller-saved GPRs are never falsely kept live-on-entry.
pub fn xa_be_x64_drop_noop_tmpsave(ir: Val, fr: Val, safe_slot_min: Val, has_fp_get_p: Val) -> Val {
    let gc_floor = if al_truthy(&(xa_be_x64_fr_counted_p(fr))) {
        al_wrap((-8 - al_wrap((8 * xa_be_x64_fr_n_tot(fr)))))
    } else {
        -8
    };
    if (ir.is_none() ||
        al_truthy(&(has_fp_get_p)) ||
        al_truthy(&(xa_be_x64_fr_frameless_p(fr))) ||
        (safe_slot_min >= gc_floor) ||
        (al_wrap((0 - xa_be_x64_fr_tot_bytes(fr))) >= gc_floor)) {
        ir
    } else {
        let m0 = xa_be_x64_nts_add_slot(HashMap::new(), xa_be_x64_fr_tmp0(fr), gc_floor, safe_slot_min);
        let m1 = xa_be_x64_nts_add_slot(m0, xa_be_x64_fr_tmp1(fr), gc_floor, safe_slot_min);
        let m2 = xa_be_x64_nts_add_slot(m1, xa_be_x64_fr_tmp2(fr), gc_floor, safe_slot_min);
        let m3 = xa_be_x64_nts_add_slot(m2, xa_be_x64_fr_tmp3(fr), gc_floor, safe_slot_min);
        if (m3.len() == 0) {
            ir
        } else {
            let safe_m = xa_be_x64_nts_scan(ir, gc_floor, m3, HashMap::new());
            if (safe_m.len() == 0) {
                ir
            } else {
                xa_be_x64_nts_rw(ir, safe_m, 0, None)
            }
        }
    }
}

/// Drop every lea fact `(d . (s . disp))` of alist `lm` that defines or reads register `r`.
pub fn xa_be_x64_lcse_kill(lm: Val, r: Val, acc: Val) -> Val {
    if lm.is_none() {
        acc
    } else if ((head(head(lm)) == r) || (head(tail(head(lm))) == r)) {
        xa_be_x64_lcse_kill(tail(lm), r, acc)
    } else {
        xa_be_x64_lcse_kill(tail(lm), r, cons(head(lm), acc))
    }
}

/// One pre-scan for the post-forward passes: returns `(list has-align16 lea-cse-worth jmp-targets)`, where
/// lea-cse-worth is true once `n` register-based `lea d, [s + disp]` (d != s, the only shape `xa-be-x64-lea-cse`
/// drops) have been seen and jmp-targets maps every label an unconditional `(7 L)` targets.
pub fn xa_be_x64_ll_prescan(xs: Val, n: Val, a16: Val, jm: Val) -> Val {
    if xs.is_none() {
        vec![a16, (n <= 0), jm]
    } else {
        let ins = head(xs);
        let op = head(ins);
        if (op == 7) {
            xa_be_x64_ll_prescan(tail(xs), n, a16, map_put(jm, nth(1, ins), true))
        } else if ((op == 51) || (op == 191)) {
            xa_be_x64_ll_prescan(tail(xs), n, true, jm)
        } else if ((op == 14) &&
            (!(nth(1, ins) == nth(2, ins))) &&
            (!(nth(2, ins) == 4)) &&
            (!(nth(2, ins) == 5))) {
            xa_be_x64_ll_prescan(tail(xs), al_wrap((n - 1)), a16, jm)
        } else {
            xa_be_x64_ll_prescan(tail(xs), n, a16, jm)
        }
    }
}

/// Forward redundant-`lea` elimination over the peepholed IR: `lea d, [s + disp]` is dropped when d already holds
/// exactly s + disp (the same lea executed earlier on every path, with neither d nor s written since). Facts survive
/// fallthrough-only labels and the fallthrough of a jcc, and are dropped at referenced labels, unconditional
/// transfers, calls and any instruction whose GPR writes are not known exactly.
pub fn xa_be_x64_lea_cse(xs: Val, ref_: Val, lm: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        let op = head(ins);
        let r1 = tail(xs);
        if ((op == 1) || (op == 2) || (op == 4)) {
            xa_be_x64_lea_cse(r1, ref_, (if lm.is_none() { lm } else { xa_be_x64_lcse_kill(lm, nth(1, ins), None) }), cons(ins, acc))
        } else if (op == 3) {
            xa_be_x64_lea_cse(r1, ref_, lm, cons(ins, acc))
        } else if (op == 0) {
            xa_be_x64_lea_cse(r1, ref_, if (ref_.contains_key(nth(1, ins)) || (!(al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(1, ins))))))) {
                None
            } else {
                lm
            }, cons(ins, acc))
        } else if al_truthy(&({
            match op {
                5 | 6 | 10 | 13 | 22 | 28 | 263 | 51 | 191 | 91 => {
                    true
                }
                _ => {
                    None
                }
            }
        })) {
            xa_be_x64_lea_cse(r1, ref_, lm, cons(ins, acc))
        } else if (op == 14) {
            let d = nth(1, ins);
            let b = nth(2, ins);
            let disp = nth(3, ins);
            if ((!(d == b)) &&
                (!(b == 4)) &&
                (!(b == 5)) &&
                al_truthy(&({
                    let h = xa_be_x64_peep_al_get(d, lm);
                    (pairp(h) && ((head(h) == b) && (tail(h) == disp)))
                }))) {
                xa_be_x64_lea_cse(r1, ref_, lm, acc)
            } else if ((d == b) || (b == 4) || (b == 5) || (d == 4) || (d == 5)) {
                xa_be_x64_lea_cse(r1, ref_, xa_be_x64_lcse_kill(lm, d, None), cons(ins, acc))
            } else {
                xa_be_x64_lea_cse(r1, ref_, cons(cons(d, cons(b, disp)), xa_be_x64_lcse_kill(lm, d, None)), cons(ins, acc))
            }
        } else if al_truthy(&({
            match op {
                39 | 41 | 43 | 45 | 188 | 190 | 248 | 71 | 96 | 98 | 107 | 115 | 122 | 128 | 136 | 142 | 144 | 150 | 151 => {
                    true
                }
                _ => {
                    None
                }
            }
        })) {
            xa_be_x64_lea_cse(r1, ref_, lm, cons(ins, acc))
        } else if (al_truthy(&(xa_be_x64_peep_single_gpr_def_p(op))) || (op == 163)) {
            xa_be_x64_lea_cse(r1, ref_, (if lm.is_none() { lm } else { xa_be_x64_lcse_kill(lm, nth(1, ins), None) }), cons(ins, acc))
        } else if ((op == 76) || (op == 140) || (op == 145)) {
            xa_be_x64_lea_cse(r1, ref_, (if lm.is_none() { lm } else { xa_be_x64_lcse_kill(lm, nth(2, ins), None) }), cons(ins, acc))
        } else if al_truthy(&({
            match op {
                79 | 81 | 82 | 83 | 85 | 86 | 87 | 88 | 89 | 90 | 92 | 94 | 95 | 97 | 99 | 100 | 101 | 102 | 105 | 106 | 108 | 109 | 110 | 111 | 112 | 113 | 114 | 116 | 117 | 118 | 119 | 121 | 123 | 124 | 125 | 126 | 127 | 129 | 130 | 131 | 133 | 134 | 152 | 153 | 154 | 155 | 156 | 157 | 158 | 159 | 160 | 161 | 162 | 164 | 165 | 166 | 167 | 168 | 169 | 170 | 171 | 172 | 173 | 174 | 175 | 176 | 179 | 180 | 181 | 184 | 185 | 192 | 193 | 194 | 195 | 196 | 197 | 198 | 199 | 200 | 201 | 202 | 203 | 204 | 205 | 206 | 208 | 209 | 210 | 211 | 212 | 213 | 214 | 215 | 216 | 217 | 218 | 219 | 220 | 221 | 222 | 223 | 224 | 225 | 226 | 262 | 264 | 265 => {
                    true
                }
                _ => {
                    None
                }
            }
        })) {
            xa_be_x64_lea_cse(r1, ref_, lm, cons(ins, acc))
        } else {
            xa_be_x64_lea_cse(r1, ref_, None, cons(ins, acc))
        }
    }
}

/// True for the condition codes `xa-be-x64-invert-cc` accepts (integer and overflow/sign flags; never parity).
pub fn xa_be_x64_invertible_cc_p(cc: Val) -> Val {
    (
        stringp(cc) &&
        (
            (cc == "e") ||
            (
                (cc == "ne") ||
                (
                    (cc == "l") ||
                    (
                        (cc == "ge") ||
                        (
                            (cc == "le") ||
                            (
                                (cc == "g") ||
                                (
                                    (cc == "b") ||
                                    (
                                        (cc == "ae") ||
                                        (
                                            (cc == "be") ||
                                            ((cc == "a") || ((cc == "o") || ((cc == "no") || ((cc == "s") || (cc == "ns")))))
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

/// True for straight-line ops a moved or duplicated loop test or return block may contain: anything but a label,
/// branch, call, return, pause, syscall, data or alignment directive.
pub fn xa_be_x64_rot_plain_op_p(op: Val) -> Val {
    match op {
        0 | 5 | 6 | 7 | 8 | 9 | 21 | 46 | 47 | 48 | 49 | 50 | 51 | 191 | 53 | 59 | 60 | 75 | 186 => {
            None
        }
        _ => {
            true
        }
    }
}

/// Parse a loop-header test right after its label: 1..12 straight-line instructions, one `(5 cc E)` exit with an
/// invertible integer cc to a local label, then the body's local label `(0 B1)`. Returns
/// `(list rev-code cc E B1 rest)` (rest follows the `(0 B1)`), or nil.
pub fn xa_be_x64_rot_hdr(xs: Val, k: Val, acc: Val) -> Val {
    if (xs.is_none() || (k > 12)) {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        if ((op == 5) &&
            (k > 0) &&
            al_truthy(&(xa_be_x64_invertible_cc_p(nth(1, ins)))) &&
            al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(2, ins)))) &&
            pairp(tail(xs)) &&
            (head(head(tail(xs))) == 0) &&
            al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(1, head(tail(xs)))))) &&
            (!(nth(1, head(tail(xs))) == nth(2, ins)))) {
            vec![acc, nth(1, ins), nth(2, ins), nth(1, head(tail(xs))), tail(tail(xs))]
        } else if al_truthy(&(xa_be_x64_rot_plain_op_p(op))) {
            xa_be_x64_rot_hdr(tail(xs), al_wrap((k + 1)), cons(ins, acc))
        } else {
            None
        }
    }
}

/// Scan the hot remainder `xs` (stopping at `cold-first`) for the LAST unconditional back edge `(7 h)`, counting
/// calls before it. Returns `(list idx calls-before)` for that jump, or nil when there is none.
pub fn xa_be_x64_rot_last_back(xs: Val, h: Val, cold_first: Val, i: Val, calls: Val, best: Val) -> Val {
    if (xs.is_none() ||
        (pairp(cold_first) && al_eq(head(head(xs)), head(cold_first)) && (head(xs) == cold_first))) {
        best
    } else {
        let ins = head(xs);
        let op = head(ins);
        if ((op == 7) && (nth(1, ins) == h)) {
            xa_be_x64_rot_last_back(tail(xs), h, cold_first, al_wrap((i + 1)), calls, vec![i, calls])
        } else if ((op == 9) || (op == 59)) {
            xa_be_x64_rot_last_back(tail(xs), h, cold_first, al_wrap((i + 1)), al_wrap((calls + 1)), best)
        } else {
            xa_be_x64_rot_last_back(tail(xs), h, cold_first, al_wrap((i + 1)), calls, best)
        }
    }
}

/// Split `xs` after `n` elements, returning `(cons reversed-prefix suffix)`.
pub fn xa_be_x64_rot_split(xs: Val, n: Val, acc: Val) -> Val {
    if ((n <= 0) || xs.is_none()) {
        cons(acc, xs)
    } else {
        xa_be_x64_rot_split(tail(xs), al_wrap((n - 1)), cons(head(xs), acc))
    }
}

/// True when the last emitted instruction `(car acc)` can fall through into what follows it.
pub fn xa_be_x64_rot_falls_p(acc: Val) -> Val {
    if acc.is_none() {
        true
    } else {
        let op = head(head(acc));
        (!((op == 7) || (op == 8) || (op == 21) || (op == 60)))
    }
}

/// Turn the reversed loop body `rev` into forward order, replacing every other latch `(7 h)` by the inverted test copy
/// `test; j!cc B1; jmp E` (`rtest` is the reversed test code), so no iteration pays a jump to the bottom test plus the
/// jump back.
pub fn xa_be_x64_rot_latches(rev: Val, h: Val, rtest: Val, inv_cc: Val, b1: Val, e_lbl: Val, acc: Val) -> Val {
    if rev.is_none() {
        acc
    } else if ((head(head(rev)) == 7) && (nth(1, head(rev)) == h)) {
        xa_be_x64_rot_latches(tail(rev), h, rtest, inv_cc, b1, e_lbl, xa_rev_prepend(rtest, cons(vec![5, inv_cc, b1], cons(vec![7, e_lbl], acc))))
    } else {
        xa_be_x64_rot_latches(tail(rev), h, rtest, inv_cc, b1, e_lbl, cons(head(rev), acc))
    }
}

/// Rotate aligned loops of the forward-peepholed IR (before liveness) so their exit test sits at the bottom:
///   [P] (51) H: test; jcc E; B1: body; jmp H          ->  [P] [jmp H] (51) B1: body; H: test; j!cc B1; jmp E
/// Every CFG edge is kept (H's exit and fallthrough edges become the inverted jcc and the explicit jmp E; the old
/// fallthrough into H becomes jmp H), so the back-edge jmp disappears from every iteration and the 16-byte padding
/// now follows an unconditional jump instead of executing on loop entry. Other latches `jmp H` inside the body get
/// their own copy of a test of at most 6 instructions (`test; j!cc B1; jmp E`). Loops whose body (up to the last back
/// edge) contains a call are not rotated and lose their alignment padding, which only costs NOPs there. Only the hot
/// region (before `cold-first`) is searched for back edges. Returns `(cons ir referenced-label-map)`.
pub fn xa_be_x64_rotate_loops(xs: Val, ref_: Val, cold_first: Val, acc: Val) -> Val {
    if xs.is_none() {
        cons(reverse(acc), ref_)
    } else if ((head(head(xs)) == 51) &&
        pairp(tail(xs)) &&
        (head(head(tail(xs))) == 0) &&
        al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(1, head(tail(xs))))))) {
        let h = nth(1, head(tail(xs)));
        let hdr = xa_be_x64_rot_hdr(tail(tail(xs)), 0, None);
        let scan_from = (if hdr.is_none() { tail(tail(xs)) } else { nth(4, hdr) });
        let lb = xa_be_x64_rot_last_back(scan_from, h, cold_first, 0, 0, None);
        if ((!lb.is_none()) && (nth(1, lb) > 0)) {
            xa_be_x64_rotate_loops(tail(xs), ref_, cold_first, acc)
        } else if (hdr.is_none() || lb.is_none()) {
            xa_be_x64_rotate_loops(tail(xs), ref_, cold_first, cons(head(xs), acc))
        } else {
            let cc = nth(1, hdr);
            let e_lbl = nth(2, hdr);
            let b1 = nth(3, hdr);
            let sp = xa_be_x64_rot_split(nth(4, hdr), nth(0, lb), None);
            let tail_2 = tail(tail(sp));
            let acc1 = (if al_truthy(&(xa_be_x64_rot_falls_p(acc))) { cons(vec![7, h], acc) } else { acc });
            let acc2 = cons(vec![0, b1], cons(vec![51], acc1));
            let inv = xa_be_x64_invert_cc(cc);
            let body = if al_truthy(&(xa_be_x64_list_longer_p(nth(0, hdr), 6))) {
                reverse(head(sp))
            } else {
                xa_be_x64_rot_latches(head(sp), h, nth(0, hdr), inv, b1, e_lbl, None)
            };
            let moved = cons(vec![0, h], xa_rev_prepend(nth(0, hdr), cons(vec![5, inv, b1], cons(vec![7, e_lbl], tail_2))));
            xa_be_x64_rotate_loops(xa_append_fast(body, moved), map_put(ref_, b1, true), cold_first, acc2)
        }
    } else {
        xa_be_x64_rotate_loops(tail(xs), ref_, cold_first, cons(head(xs), acc))
    }
}

/// True when list `xs` has more than `n` elements (stops after n + 1).
pub fn xa_be_x64_list_longer_p(xs: Val, n: Val) -> Val {
    if xs.is_none() {
        None
    } else if (n <= 0) {
        true
    } else {
        xa_be_x64_list_longer_p(tail(xs), al_wrap((n - 1)))
    }
}

/// True when inverted loop body starting at `xs` reaches back-edge `(7 h)` within `k` ops without calls or indirect jumps.
// local
fn xa_be_x64_tight_b1_p(xs: Val, h: Val, k: Val) -> Val {
    if (xs.is_none() || (k <= 0)) {
        None
    } else if ((head(head(xs)) == 7) && (nth(1, head(xs)) == h)) {
        true
    } else if al_truthy(&({
        let op = head(head(xs));
        ((op == 9) || ((op == 59) || (op == 60)))
    })) {
        None
    } else {
        xa_be_x64_tight_b1_p(tail(xs), h, al_wrap((k - 1)))
    }
}

/// Replace each hot back-edge `jmp H` to a collected unaligned loop header by a copy of H's test that branches back
/// into the body: `H-test; j!cc B1; jmp E` (loop inversion by duplication), aligning tight `B1` bodies to 16 bytes.
pub fn xa_be_x64_dup_back_edges(xs: Val, hdrs: Val, seen: Val, cold_first: Val, in_cold: Val, acc: Val, ref_: Val) -> Val {
    if xs.is_none() {
        cons(reverse(acc), ref_)
    } else {
        let ins = head(xs);
        let op = head(ins);
        let cold1 = if al_truthy(&(in_cold)) {
            in_cold
        } else {
            (pairp(cold_first) && (al_eq(head(ins), head(cold_first)) && (ins == cold_first)))
        };
        if al_truthy(&(cold1)) {
            cons(xa_rev_prepend(acc, xs), ref_)
        } else if ((op == 0) && hdrs.contains_key(nth(1, ins))) {
            let lbl = nth(1, ins);
            let b1 = nth(3, hdrs.get(lbl));
            let a32 = (pairp(acc) && (head(head(acc)) == 191));
            let s0 = map_put(seen, lbl, true);
            let s1 = if (s0.contains_key(sym("no-align")) || al_eq(s0.get(b1), true)) {
                s0
            } else {
                map_put(s0, b1, cons((if al_truthy(&(a32)) { sym("b1-32") } else { sym("b1") }), lbl))
            };
            xa_be_x64_dup_back_edges(tail(xs), hdrs, s1, cold_first, cold1, cons(ins, (if al_truthy(&(a32)) { tail(acc) } else { acc })), ref_)
        } else if ((op == 0) &&
            pairp(seen.get(nth(1, ins))) &&
            (al_eq(head(seen.get(nth(1, ins))), sym("b1")) ||
                al_eq(head(seen.get(nth(1, ins))), sym("b1-32"))) &&
            (!(pairp(acc) && ((head(head(acc)) == 51) || (head(head(acc)) == 191)))) &&
            al_truthy(&(xa_be_x64_tight_b1_p(tail(xs), tail(seen.get(nth(1, ins))), 64)))) {
            xa_be_x64_dup_back_edges(tail(xs), hdrs, seen, cold_first, cold1, cons(
                ins,
                cons((if al_eq(head(seen.get(nth(1, ins))), sym("b1-32")) { vec![191] } else { vec![51] }), acc)
            ), ref_)
        } else if ((op == 7) && (!al_truthy(&(cold1))) && al_eq(seen.get(nth(1, ins)), true)) {
            let h = hdrs.get(nth(1, ins));
            let b1 = nth(3, h);
            let acc1 = cons(
                vec![7, nth(2, h)],
                cons(vec![5, xa_be_x64_invert_cc(nth(1, h)), b1], xa_append_fast(nth(0, h), acc))
            );
            xa_be_x64_dup_back_edges(tail(xs), hdrs, seen, cold_first, cold1, acc1, map_put(ref_, b1, true))
        } else {
            xa_be_x64_dup_back_edges(tail(xs), hdrs, seen, cold_first, cold1, cons(ins, acc), ref_)
        }
    }
}

/// One walk collecting both halves of the layout pass's label survey: `label -> (list rev-code cc E B1)` for unaligned
/// loop-header candidates (a local label some `jmp` targets, per `jm`, whose block is a 1..6 instruction straight-line
/// test, one invertible `jcc E`, then the body label B1) and `label -> code` for every local label whose block is a
/// small return block (a local label followed by at most 4 straight-line instructions and `ret`, the `ret`
/// included). Headers stop at `cold-first` (rotation never moves cold code); return
/// blocks span the whole list and are collected for all local labels, not only the jmp-targeted ones, because header
/// duplication grows the jump-target set with the header exits and must not pay a second traversal to see them.
/// Back-edge duplication only rewrites `jmp H` edges, which `xa-be-x64-ret-body` already refuses, so no return block
/// it collected here changes and none appears. Returns `(hdrs . rets)`.
// local
fn xa_be_x64_hdr_ret_scan(xs: Val, cold_first: Val, prev_op: i64, in_cold: Val, jm: Val, hdrs: Val, rets: Val) -> Val {
    if xs.is_none() {
        cons(hdrs, rets)
    } else {
        let ins = head(xs);
        let cold1 = if al_truthy(&(in_cold)) {
            in_cold
        } else {
            (pairp(cold_first) && (al_eq(head(ins), head(cold_first)) && (ins == cold_first)))
        };
        if ((head(ins) == 0) && al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(1, ins))))) {
            let lbl = nth(1, ins);
            let tgt_p = jm.contains_key(lbl);
            let hdr = if (al_truthy(&(cold1)) || (prev_op == 51) || (!al_truthy(&(tgt_p)))) {
                None
            } else {
                xa_be_x64_rot_hdr(tail(xs), 0, None)
            };
            let body = xa_be_x64_ret_body(tail(xs), 0, None);
            xa_be_x64_hdr_ret_scan(tail(xs), cold_first, 0, cold1, jm, if ((!hdr.is_none()) && (!(al_truthy(&(xa_be_x64_list_longer_p(nth(0, hdr), 6)))))) {
                map_put(hdrs, lbl, vec![nth(0, hdr), nth(1, hdr), nth(2, hdr), nth(3, hdr)])
            } else {
                hdrs
            }, (if body.is_none() { rets } else { map_put(rets, lbl, body) }))
        } else {
            xa_be_x64_hdr_ret_scan(tail(xs), cold_first, head(ins), cold1, jm, hdrs, rets)
        }
    }
}

/// Keep only the surveyed return blocks whose label some `jmp` targets (per `jm`): the set xa-be-x64-dup-ret-jumps
/// may copy, so no edge is lost by duplicating a block that only ends a function path.
// local
fn xa_be_x64_rets_for_tgts(ks: Val, rets: Val, jm: Val, m: Val) -> Val {
    if ks.is_none() {
        m
    } else {
        let k = head(ks);
        xa_be_x64_rets_for_tgts(tail(ks), rets, jm, (if jm.contains_key(k) { map_put(m, k, rets.get(k)) } else { m }))
    }
}

/// Return the forward code of a return block body (up to and including `ret`, at most 4 plain instructions), or nil.
pub fn xa_be_x64_ret_body(xs: Val, k: Val, acc: Val) -> Val {
    if (xs.is_none() || (k > 4)) {
        None
    } else if (head(head(xs)) == 21) {
        reverse(cons(head(xs), acc))
    } else if al_truthy(&(xa_be_x64_rot_plain_op_p(head(head(xs))))) {
        xa_be_x64_ret_body(tail(xs), al_wrap((k + 1)), cons(head(xs), acc))
    } else {
        None
    }
}

/// Replace hot `jmp L` to a small return block by a copy of that block (saving the jump on every such exit).
pub fn xa_be_x64_dup_ret_jumps(xs: Val, rets: Val, cold_first: Val, in_cold: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        let cold1 = if al_truthy(&(in_cold)) {
            in_cold
        } else {
            (pairp(cold_first) && (al_eq(head(ins), head(cold_first)) && (ins == cold_first)))
        };
        if al_truthy(&(cold1)) {
            xa_rev_prepend(acc, xs)
        } else if ((head(ins) == 7) && rets.contains_key(nth(1, ins))) {
            xa_be_x64_dup_ret_jumps(tail(xs), rets, cold_first, cold1, xa_rev_prepend(rets.get(nth(1, ins)), acc))
        } else {
            xa_be_x64_dup_ret_jumps(tail(xs), rets, cold_first, cold1, cons(ins, acc))
        }
    }
}

/// Collect local jump/address references for liveness label stripping. Global labels are never stripped.
pub fn xa_be_x64_collect_ref_lbls(xs: Val, m: Val) -> Val {
    if xs.is_none() {
        m
    } else {
        let ins = head(xs);
        let op = head(ins);
        match op {
            5 | 6 | 15 | 16 | 180 => {
                let lbl = nth(2, ins);
                xa_be_x64_collect_ref_lbls(tail(xs), (if al_truthy(&(xa_be_x64_peep_local_lbl_p(lbl))) { map_put(m, lbl, true) } else { m }))
            }
            7 | 8 | 17 | 47 => {
                let lbl = head(tail(ins));
                xa_be_x64_collect_ref_lbls(tail(xs), (if al_truthy(&(xa_be_x64_peep_local_lbl_p(lbl))) { map_put(m, lbl, true) } else { m }))
            }
            _ => {
                xa_be_x64_collect_ref_lbls(tail(xs), m)
            }
        }
    }
}

/// Collect the labels targeted by an unconditional `(7 L)` into map `m`.
pub fn xa_be_x64_jmp_tgts(xs: Val, m: Val) -> Val {
    if xs.is_none() {
        m
    } else if (head(head(xs)) == 7) {
        xa_be_x64_jmp_tgts(tail(xs), map_put(m, nth(1, head(xs)), true))
    } else {
        xa_be_x64_jmp_tgts(tail(xs), m)
    }
}

/// Add the exit label E of every collected header (`label -> (list rev-code cc E B1)`) to map `m`.
pub fn xa_be_x64_hdr_exits(ks: Val, hdrs: Val, m: Val) -> Val {
    if ks.is_none() {
        m
    } else {
        xa_be_x64_hdr_exits(tail(ks), hdrs, map_put(m, nth(2, hdrs.get(head(ks))), true))
    }
}

/// Loop layout and exit cleanup between the forward passes and liveness: rotate aligned loops, invert small unaligned
/// loops by duplicating their test at each back edge, then copy small return blocks over the jumps that reach them.
/// `jm0` maps the `jmp` targets of `xs`. Returns `(cons ir referenced-label-map)`; the IR is the input list itself
/// (`eq`) when nothing applied.
pub fn xa_be_x64_loop_layout(xs: Val, ref_: Val, cold_first: Val, has51_p: Val, jm0: Val) -> Val {
    let rot = if al_truthy(&(has51_p)) {
        xa_be_x64_rotate_loops(xs, ref_, cold_first, None)
    } else {
        cons(xs, ref_)
    };
    let jm = (if al_truthy(&(has51_p)) { xa_be_x64_jmp_tgts(head(rot), HashMap::new()) } else { jm0 });
    let hr = if (jm.len() == 0) {
        cons(jm, jm)
    } else {
        xa_be_x64_hdr_ret_scan(head(rot), cold_first, 0, None, jm, HashMap::new(), HashMap::new())
    };
    let hdrs = head(hr);
    let rets0 = tail(hr);
    let no_hdr = (hdrs.len() == 0);
    let dup = if al_truthy(&(no_hdr)) {
        rot
    } else {
        xa_be_x64_dup_back_edges(head(rot), hdrs, if ((!al_truthy(&(has51_p))) ||
                (pairp(xs) &&
                    (head(head(xs)) == 0) &&
                    stringp(nth(1, head(xs))) &&
                    al_truthy(&(string_eq_at(nth(1, head(xs)), 0, "rt_"))))) {
            map_put(HashMap::new(), sym("no-align"), true)
        } else {
            HashMap::new()
        }, cold_first, None, None, tail(rot))
    };
    let jm2 = (if al_truthy(&(no_hdr)) { jm } else { xa_be_x64_hdr_exits(map_keys(hdrs), hdrs, jm) });
    let rets = if (jm2.len() == 0) {
        jm2
    } else {
        xa_be_x64_rets_for_tgts(map_keys(rets0), rets0, jm2, HashMap::new())
    };
    if (rets.len() == 0) {
        dup
    } else {
        cons(xa_be_x64_dup_ret_jumps(head(dup), rets, cold_first, None, None), tail(dup))
    }
}

/// Bitmask of callee-saved GPRs (`rbx=3, r12..r15`) written by `ins`, or `61448` (all five) for unlisted ops.
/// Returning direct calls (op 9) preserve `saved-cs` in uncounted frames (`r12`/`r13` only enter `saved-cs` in NHR).
// local
fn xa_be_x64_fcs_write_cs_mask(ins: Val) -> Val {
    let op = head(ins);
    match op {
        0 | 3 | 5 | 6 | 7 | 8 | 9 | 10 | 13 | 17 | 18 | 20 | 21 | 22 | 28 | 263 | 39 | 41 | 43 | 45 | 50 | 51 | 52 | 63 | 64 | 65 | 66 | 238 | 71 | 75 | 79 | 81 | 82 | 83 | 85 | 86 | 87 | 88 | 89 | 90 | 91 | 92 | 94 | 95 | 96 | 97 | 98 | 99 | 100 | 101 | 102 | 105 | 106 | 107 | 108 | 109 | 110 | 111 | 112 | 113 | 114 | 115 | 116 | 117 | 118 | 119 | 121 | 122 | 123 | 124 | 125 | 126 | 127 | 128 | 129 | 130 | 131 | 133 | 134 | 136 | 142 | 144 | 150 | 151 | 152 | 153 | 154 | 155 | 156 | 157 | 158 | 159 | 160 | 161 | 162 | 164 | 165 | 166 | 167 | 168 | 169 | 170 | 171 | 172 | 173 | 174 | 175 | 176 | 178 | 179 | 180 | 181 | 184 | 185 | 186 | 188 | 190 | 191 | 192 | 248 | 193 | 194 | 195 | 196 | 197 | 198 | 199 | 200 | 201 | 202 | 203 | 204 | 205 | 206 | 208 | 209 | 210 | 211 | 212 | 213 | 214 | 215 | 216 | 217 | 218 | 219 | 220 | 221 | 222 | 223 | 224 | 225 | 226 | 262 | 264 | 265 => {
            0
        }
        1 | 2 | 4 | 11 | 12 | 14 | 15 | 16 | 19 | 23 | 24 | 25 | 26 | 27 | 29 | 30 | 31 | 32 | 33 | 34 | 35 | 36 | 37 | 38 | 40 | 42 | 44 | 56 | 57 | 58 | 61 | 62 | 67 | 69 | 70 | 77 | 78 | 80 | 84 | 93 | 120 | 132 | 135 | 137 | 138 | 207 | 139 | 141 | 143 | 148 | 163 | 177 | 183 | 187 | 189 | 245 | 246 | 247 | 261 => {
            let r = nth(1, ins);
            if ((r == 3) || (r == 12) || (r == 13) || (r == 14) || (r == 15)) {
                al_wrap((1 << (r & 63)))
            } else {
                0
            }
        }
        76 | 140 | 145 => {
            let r = nth(2, ins);
            if ((r == 3) || (r == 12) || (r == 13) || (r == 14) || (r == 15)) {
                al_wrap((1 << (r & 63)))
            } else {
                0
            }
        }
        72 | 73 | 74 => {
            let r = nth(3, ins);
            if ((r == 3) || (r == 12) || (r == 13) || (r == 14) || (r == 15)) {
                al_wrap((1 << (r & 63)))
            } else {
                0
            }
        }
        _ => {
            61448
        }
    }
}

/// Skip leading entry labels and match canonical uncounted prologue; returns `(list rev-prefix saves tail)` or nil.
pub fn xa_be_x64_fcs_split_pro(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        None
    } else if (head(head(xs)) == 0) {
        xa_be_x64_fcs_split_pro(tail(xs), cons(head(xs), acc))
    } else if ((head(xs) == vec![18, 5]) &&
        pairp(tail(xs)) &&
        (head(tail(xs)) == vec![1, 5, 4]) &&
        pairp(tail(tail(xs))) &&
        pairp(head(tail(tail(xs)))) &&
        (head(head(tail(tail(xs)))) == 20)) {
        let a1 = cons(head(tail(tail(xs))), cons(head(tail(xs)), cons(head(xs), acc)));
        let r0 = tail(tail(tail(xs)));
        let has_sub = (pairp(r0) && (pairp(head(r0)) && ((head(head(r0)) == 12) && (nth(1, head(r0)) == 4))));
        let a2 = (if al_truthy(&(has_sub)) { cons(head(r0), a1) } else { a1 });
        let r1 = (if al_truthy(&(has_sub)) { tail(r0) } else { r0 });
        xa_be_x64_fcs_match_saves(r1, HashMap::new(), None, a2)
    } else {
        None
    }
}

/// Match consecutive callee-saved prologue stores `(3 5 off cs)` into `(list rev-prefix saves tail)`.
// local
fn xa_be_x64_fcs_match_saves(xs: Val, seen: Val, saves: Val, acc: Val) -> Val {
    if (pairp(xs) &&
        pairp(head(xs)) &&
        (head(head(xs)) == 3) &&
        (nth(1, head(xs)) == 5) &&
        (nth(2, head(xs)) < -8) &&
        al_truthy(&({
            let r = nth(3, head(xs));
            (
                ((r == 3) || ((r == 12) || ((r == 13) || ((r == 14) || (r == 15))))) &&
                (!seen.contains_key(r))
            )
        }))) {
        let off = nth(2, head(xs));
        let r = nth(3, head(xs));
        xa_be_x64_fcs_match_saves(tail(xs), map_put(seen, r, true), cons(cons(off, r), saves), cons(head(xs), acc))
    } else if saves.is_none() {
        None
    } else {
        vec![acc, reverse(saves), xs]
    }
}

/// Walk consecutive entry `(3 5 off src)` spills, `(1 dst src)` moves, and unreferenced entry labels recording origins
/// and chronological `cs-ord` (so duplicate coalescing always keeps the earliest-defined callee-saved register).
// local
fn xa_be_x64_fcs_scan_entry(xs: Val, ref_lbls: Val, saved_cs: Val, saved_offs: Val, safe_min: Val, val_m: Val, slot_m: Val, cs_m: Val, cs_ord: Val, acc: Val) -> Val {
    if xs.is_none() {
        vec![acc, slot_m, cs_m, xs, reverse(cs_ord)]
    } else {
        let ins = head(xs);
        let op = head(ins);
        if ((op == 0) && (!(ref_lbls.contains_key(nth(1, ins))))) {
            xa_be_x64_fcs_scan_entry(tail(xs), ref_lbls, saved_cs, saved_offs, safe_min, val_m, slot_m, cs_m, cs_ord, cons(ins, acc))
        } else if ((op == 3) &&
            (nth(1, ins) == 5) &&
            (nth(2, ins) < -8) &&
            (nth(2, ins) >= safe_min) &&
            (!(saved_offs.contains_key(nth(2, ins)))) &&
            (!(nth(3, ins) == 4)) &&
            (!(nth(3, ins) == 5))) {
            let off = nth(2, ins);
            let src = nth(3, ins);
            let orig = (if val_m.contains_key(src) { val_m.get(src) } else { src });
            let sm1 = map_put(slot_m, off, (if slot_m.contains_key(off) { -1 } else { orig }));
            xa_be_x64_fcs_scan_entry(tail(xs), ref_lbls, saved_cs, saved_offs, safe_min, val_m, sm1, cs_m, cs_ord, cons(ins, acc))
        } else if ((op == 1) &&
            (!(nth(1, ins) == 4)) &&
            (!(nth(1, ins) == 5)) &&
            (!(nth(2, ins) == 4)) &&
            (!(nth(2, ins) == 5))) {
            let dst = nth(1, ins);
            let src = nth(2, ins);
            let orig = (if val_m.contains_key(src) { val_m.get(src) } else { src });
            let vm1 = map_put(val_m, dst, orig);
            let is_cs = saved_cs.contains_key(dst);
            let cm1 = if al_truthy(&(is_cs)) {
                map_put(cs_m, dst, (if cs_m.contains_key(dst) { -1 } else { orig }))
            } else {
                cs_m
            };
            let co1 = (if (al_truthy(&(is_cs)) && (!cs_m.contains_key(dst))) { cons(dst, cs_ord) } else { cs_ord });
            xa_be_x64_fcs_scan_entry(tail(xs), ref_lbls, saved_cs, saved_offs, safe_min, vm1, slot_m, cm1, co1, cons(ins, acc))
        } else {
            vec![acc, slot_m, cs_m, xs, reverse(cs_ord)]
        }
    }
}

/// Build initial `off -> cs` candidate map from entry spills and callee-saved moves sharing an entry origin.
// local
fn xa_be_x64_fcs_build_cands(offs: Val, slot_m: Val, cs_ks: Val, cs_m: Val, acc: Val) -> Val {
    if offs.is_none() {
        acc
    } else {
        let off = head(offs);
        let orig = slot_m.get(off);
        let hit = (if (orig < 0) { -1 } else { xa_be_x64_fcs_find_cs(cs_ks, cs_m, orig) });
        xa_be_x64_fcs_build_cands(tail(offs), slot_m, cs_ks, cs_m, (if (hit >= 0) { map_put(acc, off, hit) } else { acc }))
    }
}

/// Find a callee-saved register in `cs-ks` whose entry origin equals `orig`, or -1.
// local
fn xa_be_x64_fcs_find_cs(ks: Val, cs_m: Val, orig: Val) -> Val {
    if ks.is_none() {
        -1
    } else if (cs_m.get(head(ks)) == orig) {
        head(ks)
    } else {
        xa_be_x64_fcs_find_cs(tail(ks), cs_m, orig)
    }
}

/// Match an epilogue restore suffix (0..6 restores matching `save-m` followed by `mov rsp,rbp; pop rbp; ret`).
// local
fn xa_be_x64_fcs_epi_tail(xs: Val, save_m: Val, n: Val) -> Val {
    if (n > 6) {
        None
    } else if (pairp(xs) &&
        (head(xs) == vec![1, 4, 5]) &&
        pairp(tail(xs)) &&
        (head(tail(xs)) == vec![19, 5]) &&
        pairp(tail(tail(xs))) &&
        (head(tail(tail(xs))) == vec![21])) {
        tail(tail(tail(xs)))
    } else if (pairp(xs) &&
        (head(head(xs)) == 2) &&
        (nth(2, head(xs)) == 5) &&
        al_truthy(&({
            let r = nth(1, head(xs));
            let off = nth(3, head(xs));
            (save_m.contains_key(r) && (save_m.get(r) == off))
        }))) {
        xa_be_x64_fcs_epi_tail(tail(xs), save_m, al_wrap((n + 1)))
    } else {
        None
    }
}

/// Drop every `off -> cs` entry in `cands` whose slot overlaps `[d, d+sz)` or whose register bit is in `wmask`.
// local
fn xa_be_x64_fcs_prune(ks: Val, cands: Val, d: Val, sz: Val, wmask: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let off = head(ks);
        let cs = cands.get(off);
        let slot_hit = ((!d.is_none()) && ((al_wrap((d + sz)) > off) && (d < al_wrap((off + 8)))));
        let reg_hit = (!((wmask & al_wrap((1 << (cs & 63)))) == 0));
        xa_be_x64_fcs_prune(tail(ks), cands, d, sz, wmask, (if (al_truthy(&(slot_hit)) || al_truthy(&(reg_hit))) { acc } else { map_put(acc, off, cs) }))
    }
}

/// Validate `cands` over the entire post-entry body, dropping any candidate whose slot or callee-saved reg is written.
// local
fn xa_be_x64_fcs_validate(xs: Val, cands: Val, save_m: Val) -> Val {
    if (xs.is_none() || (cands.len() == 0)) {
        cands
    } else if (!((xa_be_x64_fcs_epi_tail(xs, save_m, 0)).is_none())) {
        xa_be_x64_fcs_validate(xa_be_x64_fcs_epi_tail(xs, save_m, 0), cands, save_m)
    } else {
        let ins = head(xs);
        let op = head(ins);
        if ((op == 14) && (nth(2, ins) == 5)) {
            HashMap::new()
        } else if ((op == 148) && ((nth(2, ins) == 5) || (nth(3, ins) == 5))) {
            HashMap::new()
        } else if (((op == 41) ||
                (op == 43) ||
                (op == 45) ||
                (op == 188) ||
                (op == 190) ||
                (op == 211) ||
                (op == 248)) &&
            ((nth(1, ins) == 5) || (nth(2, ins) == 5))) {
            HashMap::new()
        } else {
            let st_bp = if al_truthy(&({
                    match op {
                        3 | 39 | 136 | 144 | 142 | 72 | 73 | 74 | 96 | 98 | 115 | 151 | 107 | 122 | 128 => {
                            true
                        }
                        _ => {
                            None
                        }
                    }
                })) {
                (nth(1, ins) == 5)
            } else {
                None
            };
            let d = (if al_truthy(&(st_bp)) { nth(2, ins) } else { None });
            let sz = (if (!al_truthy(&(st_bp))) { 0 } else { (if ((op == 107) || (op == 122) || (op == 128)) { 32 } else { (if ((op == 98) || (op == 151)) { 16 } else { 8 }) }) });
            let wm = xa_be_x64_fcs_write_cs_mask(ins);
            let c1 = if (al_truthy(&(st_bp)) || (!(wm == 0))) {
                xa_be_x64_fcs_prune(map_keys(cands), cands, d, sz, wm, HashMap::new())
            } else {
                cands
            };
            xa_be_x64_fcs_validate(tail(xs), c1, save_m)
        }
    }
}

/// Rewrite `(2 dst 5 off)` reloads in `xs` to `(1 dst cs)` for each proven invariant `off -> cs` in `cands`.
// local
fn xa_be_x64_fcs_rewrite(xs: Val, cands: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        if ((head(ins) == 2) && (nth(2, ins) == 5) && cands.contains_key(nth(3, ins))) {
            xa_be_x64_fcs_rewrite(tail(xs), cands, cons(vec![1, nth(1, ins), cands.get(nth(3, ins))], acc))
        } else {
            xa_be_x64_fcs_rewrite(tail(xs), cands, cons(ins, acc))
        }
    }
}

/// Build maps `saved-cs` (`cs -> off`) and `saved-offs` (`off -> t`) from prologue `saves`.
pub fn xa_be_x64_fcs_save_maps(saves: Val, csm: Val, offm: Val) -> Val {
    if saves.is_none() {
        cons(csm, offm)
    } else {
        xa_be_x64_fcs_save_maps(tail(saves), map_put(csm, tail(head(saves)), head(head(saves))), map_put(offm, head(head(saves)), true))
    }
}

/// Build `cs1 -> cs2` duplicate map for pairs of invariant entry callee-saved registers sharing the same origin.
// local
fn xa_be_x64_fcs_build_dup_cs(ks: Val, cs_m: Val, seen: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let cs = head(ks);
        let orig = cs_m.get(cs);
        if (orig < 0) {
            xa_be_x64_fcs_build_dup_cs(tail(ks), cs_m, seen, acc)
        } else if seen.contains_key(orig) {
            xa_be_x64_fcs_build_dup_cs(tail(ks), cs_m, seen, map_put(acc, cs, seen.get(orig)))
        } else {
            xa_be_x64_fcs_build_dup_cs(tail(ks), cs_m, map_put(seen, orig, cs), acc)
        }
    }
}

/// Substitute every register occurrence of key `cs1` -> `cs2` in `dup-m` across straight-line/body instruction `ins`.
// local
fn xa_be_x64_fcs_subst_reg(r: Val, dup_m: Val) -> Val {
    if (numberp(r) && dup_m.contains_key(r)) {
        dup_m.get(r)
    } else {
        r
    }
}

/// Substitute register operands of `ins` using `dup-m` (returns `(cons ok new-ins)`; `ok=nil` on unmodeled op).
/// Passthrough ops (`0 5 6 7 8 9 20 21 50 51 52 75 150 186 191`) have zero callee-saved GPR operands per xa_ir_asm_enc;
/// `18` (`push r`) and `19` (`pop r`) intentionally bail out via `else`.
// local
fn xa_be_x64_fcs_subst_ins(ins: Val, dup_m: Val) -> Val {
    let op = head(ins);
    match op {
        0 | 5 | 6 | 7 | 8 | 9 | 20 | 21 | 50 | 51 | 52 | 75 | 150 | 186 | 191 => {
            cons(true, ins)
        }
        1 | 22 | 23 | 24 | 25 | 26 | 27 | 28 | 263 | 29 | 30 | 37 | 56 | 69 | 78 | 139 | 189 | 163 => {
            cons(
                true,
                vec![op, xa_be_x64_fcs_subst_reg(nth(1, ins), dup_m), xa_be_x64_fcs_subst_reg(nth(2, ins), dup_m)]
            )
        }
        2 | 14 | 38 | 135 | 143 | 245 | 261 => {
            cons(
                true,
                vec![
                    op,
                    xa_be_x64_fcs_subst_reg(nth(1, ins), dup_m),
                    xa_be_x64_fcs_subst_reg(nth(2, ins), dup_m),
                    nth(3, ins)
                ]
            )
        }
        3 | 39 | 136 | 144 | 72 | 73 | 74 => {
            cons(
                true,
                vec![
                    op,
                    xa_be_x64_fcs_subst_reg(nth(1, ins), dup_m),
                    nth(2, ins),
                    xa_be_x64_fcs_subst_reg(nth(3, ins), dup_m)
                ]
            )
        }
        4 | 10 | 11 | 12 | 13 | 31 | 32 | 33 | 34 | 35 | 36 | 137 | 183 => {
            cons(true, vec![op, xa_be_x64_fcs_subst_reg(nth(1, ins), dup_m), nth(2, ins)])
        }
        57 | 58 | 61 | 62 | 63 | 64 | 65 | 66 | 238 | 67 | 138 | 207 | 141 => {
            cons(true, vec![op, xa_be_x64_fcs_subst_reg(nth(1, ins), dup_m)])
        }
        142 => {
            cons(true, vec![op, xa_be_x64_fcs_subst_reg(nth(1, ins), dup_m), nth(2, ins), nth(3, ins)])
        }
        15 | 16 | 70 => {
            cons(true, vec![op, xa_be_x64_fcs_subst_reg(nth(1, ins), dup_m), nth(2, ins)])
        }
        17 | 71 => {
            cons(true, vec![op, nth(1, ins), xa_be_x64_fcs_subst_reg(nth(2, ins), dup_m)])
        }
        40 | 42 | 44 | 120 | 187 | 41 | 43 | 45 | 188 | 246 | 247 | 248 => {
            let a1 = xa_be_x64_fcs_subst_reg(nth(1, ins), dup_m);
            let a2 = xa_be_x64_fcs_subst_reg(nth(2, ins), dup_m);
            let a3 = xa_be_x64_fcs_subst_reg(nth(3, ins), dup_m);
            cons(
                true,
                if pairp(tail(tail(tail(tail(ins))))) {
                    vec![op, a1, a2, a3, nth(4, ins)]
                } else {
                    vec![op, a1, a2, a3]
                }
            )
        }
        148 | 190 => {
            cons(
                true,
                vec![
                    op,
                    xa_be_x64_fcs_subst_reg(nth(1, ins), dup_m),
                    xa_be_x64_fcs_subst_reg(nth(2, ins), dup_m),
                    xa_be_x64_fcs_subst_reg(nth(3, ins), dup_m),
                    nth(4, ins),
                    nth(5, ins)
                ]
            )
        }
        76 | 145 => {
            cons(
                true,
                vec![
                    op,
                    nth(1, ins),
                    xa_be_x64_fcs_subst_reg(nth(2, ins), dup_m),
                    xa_be_x64_fcs_subst_reg(nth(3, ins), dup_m)
                ]
            )
        }
        77 => {
            cons(
                true,
                vec![
                    op,
                    xa_be_x64_fcs_subst_reg(nth(1, ins), dup_m),
                    xa_be_x64_fcs_subst_reg(nth(2, ins), dup_m),
                    nth(3, ins)
                ]
            )
        }
        140 => {
            cons(true, vec![op, nth(1, ins), xa_be_x64_fcs_subst_reg(nth(2, ins), dup_m)])
        }
        _ => {
            cons(None, ins)
        }
    }
}

/// Prune any `cs1 -> cs2` pair from `dup-m` where either `cs1` or `cs2` is written in `xs` (outside epilogues).
// local
fn xa_be_x64_fcs_val_dup(xs: Val, dup_m: Val, save_m: Val) -> Val {
    if (xs.is_none() || (dup_m.len() == 0)) {
        dup_m
    } else if (!((xa_be_x64_fcs_epi_tail(xs, save_m, 0)).is_none())) {
        xa_be_x64_fcs_val_dup(xa_be_x64_fcs_epi_tail(xs, save_m, 0), dup_m, save_m)
    } else {
        let ins = head(xs);
        let wm = xa_be_x64_fcs_write_cs_mask(ins);
        let d1 = if (wm == 0) {
            dup_m
        } else {
            xa_be_x64_fcs_prune_dup(map_keys(dup_m), dup_m, wm, HashMap::new())
        };
        xa_be_x64_fcs_val_dup(tail(xs), d1, save_m)
    }
}

/// Filter `dup-m` dropping any `cs1 -> cs2` where either `cs1` or `cs2` appears in `wmask`.
// local
fn xa_be_x64_fcs_prune_dup(ks: Val, dup_m: Val, wmask: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let c1 = head(ks);
        let c2 = dup_m.get(c1);
        xa_be_x64_fcs_prune_dup(tail(ks), dup_m, wmask, if (((wmask & al_wrap((1 << (c1 & 63)))) == 0) && ((wmask & al_wrap((1 << (c2 & 63)))) == 0)) {
            map_put(acc, c1, c2)
        } else {
            acc
        })
    }
}

/// Rewrite body `xs` substituting `dup-m` (leaving epilogues intact); returns rewritten list or nil on unmodeled op.
// local
fn xa_be_x64_fcs_rewrite_dup(xs: Val, dup_m: Val, save_m: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if (!((xa_be_x64_fcs_epi_tail(xs, save_m, 0)).is_none())) {
        let et = xa_be_x64_fcs_epi_tail(xs, save_m, 0);
        xa_be_x64_fcs_rewrite_dup(et, dup_m, save_m, xa_be_x64_fcs_push_until(xs, et, acc))
    } else {
        let sr = xa_be_x64_fcs_subst_ins(head(xs), dup_m);
        if head(sr).is_none() {
            None
        } else {
            xa_be_x64_fcs_rewrite_dup(tail(xs), dup_m, save_m, cons(tail(sr), acc))
        }
    }
}

/// Push elements of `xs` onto `acc` until `eq` to `stop`.
// local
fn xa_be_x64_fcs_push_until(xs: Val, stop: Val, acc: Val) -> Val {
    if (xs.is_none() || al_eq(xs, stop)) {
        acc
    } else {
        xa_be_x64_fcs_push_until(tail(xs), stop, cons(head(xs), acc))
    }
}

/// Drop entry `(1 cs1 src)` moves in reversed post-prologue `rev-ent` for eliminated duplicate regs in `dup-m`,
/// and substitute `cs1 -> cs2` in any remaining entry move/spill reading `cs1`.
// local
fn xa_be_x64_fcs_drop_dup_entry(rev_ent: Val, dup_m: Val, acc: Val) -> Val {
    if rev_ent.is_none() {
        acc
    } else {
        let ins = head(rev_ent);
        let op = head(ins);
        if ((op == 1) && dup_m.contains_key(nth(1, ins))) {
            xa_be_x64_fcs_drop_dup_entry(tail(rev_ent), dup_m, acc)
        } else if (op == 1) {
            xa_be_x64_fcs_drop_dup_entry(tail(rev_ent), dup_m, cons(vec![1, nth(1, ins), xa_be_x64_fcs_subst_reg(nth(2, ins), dup_m)], acc))
        } else if (op == 3) {
            xa_be_x64_fcs_drop_dup_entry(tail(rev_ent), dup_m, cons(vec![3, nth(1, ins), nth(2, ins), xa_be_x64_fcs_subst_reg(nth(3, ins), dup_m)], acc))
        } else {
            xa_be_x64_fcs_drop_dup_entry(tail(rev_ent), dup_m, cons(ins, acc))
        }
    }
}

/// Forward function-invariant entry spill slots `[rbp+off]` to callee-saved registers holding the same entry value,
/// and coalesce duplicate invariant entry callee-saved registers (`cs1 -> cs2`) so `trim-framed-cs` can drop `cs1`.
/// Runs only on uncounted framed functions (`counted-p == nil` strictly implies `n-tot == 0`, zero GC-rooted slots per
/// `xa-be-x64-build-frame-opts`) without `l.fp.get`, before forward peephole copy propagation.
pub fn xa_be_x64_fwd_const_slots(ir_list: Val, ref_lbls: Val, fr: Val, safe_slot_min: Val, has_fp_get_p: Val) -> Val {
    if (ir_list.is_none() ||
        al_truthy(&(has_fp_get_p)) ||
        al_truthy(&(xa_be_x64_fr_counted_p(fr))) ||
        (!(xa_be_x64_fr_n_tot(fr) == 0)) ||
        al_truthy(&(xa_be_x64_fr_frameless_p(fr)))) {
        ir_list
    } else {
        let sp = xa_be_x64_fcs_split_pro(ir_list, None);
        if sp.is_none() {
            ir_list
        } else {
            let sms = xa_be_x64_fcs_save_maps(nth(1, sp), HashMap::new(), HashMap::new());
            let er = xa_be_x64_fcs_scan_entry(nth(2, sp), ref_lbls, head(sms), tail(sms), safe_slot_min, HashMap::new(), HashMap::new(), HashMap::new(), None, None);
            let cs_ord = nth(4, er);
            let c0 = xa_be_x64_fcs_build_cands(map_keys(nth(1, er)), nth(1, er), cs_ord, nth(2, er), HashMap::new());
            let c1 = (if (c0.len() == 0) { c0 } else { xa_be_x64_fcs_validate(nth(3, er), c0, head(sms)) });
            let b1 = (if (c1.len() == 0) { nth(3, er) } else { xa_be_x64_fcs_rewrite(nth(3, er), c1, None) });
            let d0 = xa_be_x64_fcs_build_dup_cs(cs_ord, nth(2, er), HashMap::new(), HashMap::new());
            let d1 = (if (d0.len() == 0) { d0 } else { xa_be_x64_fcs_val_dup(b1, d0, head(sms)) });
            let b2 = (if (d1.len() == 0) { None } else { xa_be_x64_fcs_rewrite_dup(b1, d1, head(sms), None) });
            if (!b2.is_none()) {
                xa_rev_prepend(nth(0, sp), xa_append_fast(xa_be_x64_fcs_drop_dup_entry(nth(0, er), d1, None), b2))
            } else if (c1.len() > 0) {
                xa_rev_prepend(nth(0, sp), xa_rev_prepend(nth(0, er), b1))
            } else {
                ir_list
            }
        }
    }
}

/// True when `(0 lbl)` is followed within `fuel` call-free instructions by a backward branch to `lbl` (tight inner loop).
pub fn xa_be_x64_pp_tight_loop_p(lbl: Val, xs: Val, fuel: i64) -> Val {
    if (xs.is_none() || (fuel <= 0)) {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        if (((op == 5) || (op == 6)) && (nth(2, ins) == lbl)) {
            true
        } else if (((op == 7) || (op == 8)) && (nth(1, ins) == lbl)) {
            true
        } else if ((op == 9) || (op == 21) || (op == 59) || (op == 60)) {
            None
        } else {
            xa_be_x64_pp_tight_loop_p(lbl, tail(xs), al_wrap((fuel - 1)))
        }
    }
}

/// Bit contribution of a GPR read of `r` for CRF `cs -> r11` analysis: bit 0 = reads `cs`, bit 3 = reads `r11`.
// local
fn xa_be_x64_crf_rd(r: Val, cs: Val) -> Val {
    if (r == cs) {
        1
    } else if (r == 11) {
        8
    } else {
        0
    }
}

/// Bit contribution of an unconditional 64-bit write of `r` (write + kill): bits 1..2 for `cs`, bits 4..5 for `r11`.
// local
fn xa_be_x64_crf_wk(r: Val, cs: Val) -> Val {
    if (r == cs) {
        6
    } else if (r == 11) {
        48
    } else {
        0
    }
}

/// Bit contribution of a partial or conditional write of `r` (write, no kill): bit 1 for `cs`, bit 4 for `r11`.
// local
fn xa_be_x64_crf_wr(r: Val, cs: Val) -> Val {
    if (r == cs) {
        2
    } else if (r == 11) {
        16
    } else {
        0
    }
}

/// Classify `ins` with respect to `(cs, r11)` for CRF demotion: bits 0..2 = read/write/kill `cs`,
/// bits 3..5 = read/write/kill `r11`, bit 6 = returning call, or `-1` on any unmodeled or disallowed op.
// local
fn xa_be_x64_crf_rw11(ins: Val, cs: Val, save_off: Val) -> Val {
    let op = head(ins);
    if ((op == 3) && (nth(1, ins) == 5) && (nth(2, ins) == save_off) && (nth(3, ins) == cs)) {
        0
    } else if ((op == 2) && (nth(1, ins) == cs) && (nth(2, ins) == 5) && (nth(3, ins) == save_off)) {
        0
    } else if ((ins == vec![18, 5]) || (ins == vec![19, 5]) || (op == 20)) {
        0
    } else {
        match op {
            0 | 5 | 6 | 7 | 8 | 21 | 50 | 51 | 52 | 75 | 186 | 191 => {
                0
            }
            9 => {
                let tgt = nth(1, ins);
                if al_truthy(&(xa_be_x64_noreturn_rt_p(tgt))) {
                    0
                } else if ((tgt == "rt_tail_guard") || (tgt == "rt_tail_guard_chk")) {
                    -1
                } else {
                    112
                }
            }
            27 | 163 => {
                let d = nth(1, ins);
                let s = nth(2, ins);
                if (d == s) {
                    xa_be_x64_crf_wk(d, cs)
                } else {
                    (xa_be_x64_crf_wk(d, cs) | (xa_be_x64_crf_rd(d, cs) | xa_be_x64_crf_rd(s, cs)))
                }
            }
            4 | 15 | 16 => {
                xa_be_x64_crf_wk(nth(1, ins), cs)
            }
            1 | 2 | 14 | 38 | 56 | 69 | 77 | 135 | 143 | 245 | 261 | 189 => {
                (xa_be_x64_crf_wk(nth(1, ins), cs) | xa_be_x64_crf_rd(nth(2, ins), cs))
            }
            78 | 139 => {
                (xa_be_x64_crf_wr(nth(1, ins), cs) | (xa_be_x64_crf_rd(nth(1, ins), cs) | xa_be_x64_crf_rd(nth(2, ins), cs)))
            }
            40 | 42 | 44 | 120 | 148 | 187 | 246 | 247 => {
                (xa_be_x64_crf_wk(nth(1, ins), cs) | (xa_be_x64_crf_rd(nth(2, ins), cs) | xa_be_x64_crf_rd(nth(3, ins), cs)))
            }
            23 | 24 | 25 | 26 | 29 | 30 | 37 => {
                (xa_be_x64_crf_wk(nth(1, ins), cs) | (xa_be_x64_crf_rd(nth(1, ins), cs) | xa_be_x64_crf_rd(nth(2, ins), cs)))
            }
            11 | 12 | 31 | 32 | 33 | 34 | 35 | 36 | 57 | 58 | 61 | 62 | 67 | 137 | 138 | 207 | 141 | 183 => {
                (xa_be_x64_crf_wk(nth(1, ins), cs) | xa_be_x64_crf_rd(nth(1, ins), cs))
            }
            10 | 13 | 63 | 64 | 65 | 66 | 238 | 142 => {
                xa_be_x64_crf_rd(nth(1, ins), cs)
            }
            22 | 28 | 263 => {
                (xa_be_x64_crf_rd(nth(1, ins), cs) | xa_be_x64_crf_rd(nth(2, ins), cs))
            }
            3 | 39 | 136 | 144 | 74 => {
                (xa_be_x64_crf_rd(nth(1, ins), cs) | xa_be_x64_crf_rd(nth(3, ins), cs))
            }
            41 | 43 | 45 | 188 | 190 | 248 => {
                (xa_be_x64_crf_rd(nth(1, ins), cs) | (xa_be_x64_crf_rd(nth(2, ins), cs) | xa_be_x64_crf_rd(nth(3, ins), cs)))
            }
            17 => {
                if (nth(2, ins) == cs) {
                    -1
                } else {
                    xa_be_x64_crf_rd(nth(2, ins), cs)
                }
            }
            72 | 73 => {
                (xa_be_x64_crf_rd(nth(1, ins), cs) | (xa_be_x64_crf_rd(nth(3, ins), cs) | xa_be_x64_crf_wk(nth(3, ins), cs)))
            }
            76 => {
                (xa_be_x64_crf_wr(nth(2, ins), cs) | (xa_be_x64_crf_rd(nth(2, ins), cs) | xa_be_x64_crf_rd(nth(3, ins), cs)))
            }
            140 => {
                (xa_be_x64_crf_wr(nth(2, ins), cs) | xa_be_x64_crf_rd(nth(2, ins), cs))
            }
            145 => {
                (xa_be_x64_crf_wk(nth(2, ins), cs) | xa_be_x64_crf_rd(nth(3, ins), cs))
            }
            _ => {
                -1
            }
        }
    }
}

/// Build `lbl -> index` map for instruction vector `v`; returns nil if any label is duplicated.
// local
fn xa_be_x64_crf_lbl_idx(v: Val, i: Val, n: Val, lbl_m: Val) -> Val {
    if (i >= n) {
        lbl_m
    } else {
        let ins = al_vec_ref(v, i);
        if (head(ins) == 0) {
            let lbl = nth(1, ins);
            if lbl_m.contains_key(lbl) {
                None
            } else {
                xa_be_x64_crf_lbl_idx(v, al_wrap((i + 1)), n, map_put(lbl_m, lbl, i))
            }
        } else {
            xa_be_x64_crf_lbl_idx(v, al_wrap((i + 1)), n, lbl_m)
        }
    }
}

/// Populate per-instruction `(cs, r11)` rw masks in `rw`; returns nil on any unmodeled op or same-ins `cs`+`r11` touch.
// local
// !unique: rw: !i64-vec
fn xa_be_x64_crf_fill_rw(v: Val, i: Val, n: Val, cs: Val, save_off: Val, rw: Vec<i64>) -> Val {
    if (i >= n) {
        rw
    } else {
        let m = xa_be_x64_crf_rw11(al_vec_ref(v, i), cs, save_off);
        if ((m < 0) || ((!((m & 7) == 0)) && (!((m & 56) == 0)))) {
            None
        } else {
            xa_be_x64_crf_fill_rw(v, al_wrap((i + 1)), n, cs, save_off, i64_vec_set(rw, i, m))
        }
    }
}

/// Compute 2-bit live-out mask `(bit0=cs, bit1=r11)` after instruction `i` in `v`, or `-1` on invalid control flow.
// local
fn xa_be_x64_crf_live_out(v: Val, i: Val, n: Val, lbl_m: Val, live_in: Val) -> Val {
    let ins = al_vec_ref(v, i);
    let op = head(ins);
    let next = al_wrap((i + 1));
    if (op == 21) {
        0
    } else if ((op == 9) && al_truthy(&(xa_be_x64_noreturn_rt_p(nth(1, ins))))) {
        0
    } else if ((op == 7) || (op == 8)) {
        let tgt = nth(1, ins);
        if lbl_m.contains_key(tgt) {
            al_vec_ref(live_in, lbl_m.get(tgt))
        } else if al_truthy(&(xa_be_x64_noreturn_rt_p(tgt))) {
            0
        } else {
            -1
        }
    } else if ((op == 5) || (op == 6)) {
        let tgt = nth(2, ins);
        let t_in = (if lbl_m.contains_key(tgt) { al_vec_ref(live_in, lbl_m.get(tgt)) } else { (if al_truthy(&(xa_be_x64_noreturn_rt_p(tgt))) { 0 } else { -1 }) });
        if ((t_in < 0) || (next >= n)) {
            -1
        } else {
            (al_vec_ref(live_in, next) | t_in)
        }
    } else if (next < n) {
        al_vec_ref(live_in, next)
    } else if (op == 75) {
        0
    } else {
        -1
    }
}

/// Backward fixed-point liveness sweep for `(cs, r11)` across `v[n-1..0]`; returns converged `live-in` or nil.
// local
// !unique: live_in: !i64-vec
fn xa_be_x64_crf_lv_sweep(v: Val, i: Val, n: Val, lbl_m: Val, rw: Val, live_in: Vec<i64>, iter: Val, chg: Val) -> Val {
    if (i < 0) {
        if (!al_truthy(&(chg))) {
            live_in
        } else if (iter >= al_wrap((n + 4))) {
            None
        } else {
            xa_be_x64_crf_lv_sweep(v, al_wrap((n - 1)), n, lbl_m, rw, live_in, al_wrap((iter + 1)), None)
        }
    } else {
        let ins = al_vec_ref(v, i);
        let op = head(ins);
        let next = al_wrap((i + 1));
        let out = (if (op == 21) { 0 } else { (if ((op == 9) && al_truthy(&(xa_be_x64_noreturn_rt_p(nth(1, ins))))) { 0 } else { (if ((op == 7) || (op == 8)) { {
            let tgt = nth(1, ins);
            if lbl_m.contains_key(tgt) {
                al_vec_ref(live_in, lbl_m.get(tgt))
            } else if al_truthy(&(xa_be_x64_noreturn_rt_p(tgt))) {
                0
            } else {
                -1
            }
        } } else { (if ((op == 5) || (op == 6)) { {
            let tgt = nth(2, ins);
            let t_in = (if lbl_m.contains_key(tgt) { al_vec_ref(live_in, lbl_m.get(tgt)) } else { (if al_truthy(&(xa_be_x64_noreturn_rt_p(tgt))) { 0 } else { -1 }) });
            if ((t_in < 0) || (next >= n)) {
                -1
            } else {
                (al_vec_ref(live_in, next) | t_in)
            }
        } } else { (if (next < n) { al_vec_ref(live_in, next) } else { (if (op == 75) { 0 } else { -1 }) }) }) }) }) });
        if (out < 0) {
            None
        } else {
            let m = al_vec_ref(rw, i);
            let rd = ((if (!((m & 1) == 0)) { 1 } else { 0 }) | (if (!((m & 8) == 0)) { 2 } else { 0 }));
            let kl = ((if (!((m & 4) == 0)) { 1 } else { 0 }) | (if (!((m & 32) == 0)) { 2 } else { 0 }));
            let nin = ((out & (kl ^ 3)) | rd);
            let old = al_vec_ref(live_in, i);
            if (nin == old) {
                xa_be_x64_crf_lv_sweep(v, al_wrap((i - 1)), n, lbl_m, rw, live_in, iter, chg)
            } else {
                xa_be_x64_crf_lv_sweep(v, al_wrap((i - 1)), n, lbl_m, rw, i64_vec_set(live_in, i, nin), iter, true)
            }
        }
    }
}

/// Verify zero interference between `cs` and `r11` (and zero returning calls with `cs` live-out) across `v[i..n)`.
// local
fn xa_be_x64_crf_no_conflict_p(v: Val, i: Val, n: Val, lbl_m: Val, rw: Val, live_in: Val) -> Val {
    if (i >= n) {
        true
    } else {
        let in_ = al_vec_ref(live_in, i);
        let out = xa_be_x64_crf_live_out(v, i, n, lbl_m, live_in);
        let m = al_vec_ref(rw, i);
        if ((out < 0) ||
            (in_ == 3) ||
            (out == 3) ||
            ((!((m & 2) == 0)) && (!((out & 2) == 0))) ||
            ((!((m & 16) == 0)) && (!((out & 1) == 0))) ||
            ((!((m & 64) == 0)) && (!((out & 1) == 0)))) {
            None
        } else {
            xa_be_x64_crf_no_conflict_p(v, al_wrap((i + 1)), n, lbl_m, rw, live_in)
        }
    }
}

/// Rewrite every body occurrence of `cs` to `r11` (11), keeping prologue save `(3 5 save-off cs)`, epilogue restore
/// `(2 cs 5 save-off)`, and frame push/pop `(18 5)` / `(19 5)` intact for `xa-be-x64-crf-rewrite`.
// local
fn xa_be_x64_crf_subst_all(xs: Val, cs: Val, save_off: Val, dup_m: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        let op = head(ins);
        if (((op == 3) && (nth(1, ins) == 5) && (nth(2, ins) == save_off) && (nth(3, ins) == cs)) ||
            ((op == 2) && (nth(1, ins) == cs) && (nth(2, ins) == 5) && (nth(3, ins) == save_off)) ||
            (ins == vec![18, 5]) ||
            (ins == vec![19, 5])) {
            xa_be_x64_crf_subst_all(tail(xs), cs, save_off, dup_m, cons(ins, acc))
        } else {
            let sr = xa_be_x64_fcs_subst_ins(ins, dup_m);
            if al_truthy(&(head(sr))) {
                xa_be_x64_crf_subst_all(tail(xs), cs, save_off, dup_m, cons(tail(sr), acc))
            } else {
                None
            }
        }
    }
}

/// True when RFLAGS is dead (overwritten before any flag-reading op) in straight-line `xs` (up to `fuel` ops).
pub fn xa_be_x64_pp_flags_dead_p(xs: Val, fuel: i64) -> Val {
    if (xs.is_none() || (fuel <= 0)) {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        if ((op == 9) ||
            (op == 21) ||
            (op == 10) ||
            (op == 11) ||
            (op == 12) ||
            (op == 13) ||
            (op == 22) ||
            (op == 23) ||
            (op == 24) ||
            (op == 25) ||
            (op == 26) ||
            (op == 27) ||
            (op == 28) ||
            (op == 31) ||
            (op == 32) ||
            (op == 33) ||
            (op == 163)) {
            true
        } else if ((op == 5) ||
            (op == 6) ||
            (op == 7) ||
            (op == 8) ||
            (op == 76) ||
            (op == 140) ||
            (op == 29) ||
            (op == 30) ||
            (op == 263)) {
            None
        } else if ((op == 0) ||
            (op == 1) ||
            (op == 2) ||
            (op == 3) ||
            (op == 4) ||
            (op == 14) ||
            (op == 38) ||
            (op == 39) ||
            (op == 40) ||
            (op == 41) ||
            (op == 42) ||
            (op == 43) ||
            (op == 44) ||
            (op == 45) ||
            (op == 51) ||
            (op == 186) ||
            (op == 191) ||
            (op == 135) ||
            (op == 136) ||
            (op == 137) ||
            (op == 142) ||
            (op == 143) ||
            (op == 144) ||
            (op == 148) ||
            (op == 183) ||
            (op == 187) ||
            (op == 188) ||
            (op == 245) ||
            (op == 246) ||
            (op == 247) ||
            (op == 248) ||
            (op == 261)) {
            xa_be_x64_pp_flags_dead_p(tail(xs), al_wrap((fuel - 1)))
        } else {
            None
        }
    }
}

/// Scan a framed `no-tc`+`noguard` body collecting callee-saved regs referenced outside exact save/restore slots.
// local
fn xa_be_x64_framed_used_cs(xs: Val, save_m: Val, used: Val) -> Val {
    if xs.is_none() {
        used
    } else {
        let ins = head(xs);
        let op = head(ins);
        if ((op == 2) &&
            (nth(2, ins) == 5) &&
            save_m.contains_key(nth(1, ins)) &&
            (save_m.get(nth(1, ins)) == nth(3, ins))) {
            xa_be_x64_framed_used_cs(tail(xs), save_m, used)
        } else if ((ins == vec![1, 4, 5]) || (ins == vec![19, 5]) || (ins == vec![18, 5])) {
            xa_be_x64_framed_used_cs(tail(xs), save_m, used)
        } else {
            xa_be_x64_framed_used_cs(tail(xs), save_m, (used | xa_be_x64_crf_ins_cs_mask(ins)))
        }
    }
}

/// Rewrite a callee-saved reg `cs` to `r11` (11) across `xs` when exact CFG liveness proves `cs` is never live on
/// entry, never live across a returning call, and never interferes with `r11`. Returns rewritten `xs` or nil.
// local
fn xa_be_x64_crf_demote_one(xs: Val, cs: Val, save_off: Val, _lt_m: Val, _acc: Val) -> Val {
    let v = xa_air_list_to_vec(xs);
    let n = v.len();
    let lbl_m = (if (n <= 0) { None } else { xa_be_x64_crf_lbl_idx(v, 0, n, HashMap::new()) });
    let rw = if lbl_m.is_none() {
        None
    } else {
        xa_be_x64_crf_fill_rw(v, 0, n, cs, save_off, vec![0; (n) as usize])
    };
    let live_in = if rw.is_none() {
        None
    } else {
        xa_be_x64_crf_lv_sweep(v, al_wrap((n - 1)), n, lbl_m, rw, vec![0; (n) as usize], 0, None)
    };
    if ((!live_in.is_none()) &&
        (live_in[0] == 0) &&
        al_truthy(&(xa_be_x64_crf_no_conflict_p(v, 0, n, lbl_m, rw, live_in)))) {
        xa_be_x64_crf_subst_all(xs, cs, save_off, map_put(HashMap::new(), cs, 11), None)
    } else {
        None
    }
}

/// Try to demote each callee-saved reg in `kept` to `r11` (eliminating `push`/`pop`); returns `(cons new-ir new-kept)`.
pub fn xa_be_x64_crf_demote_loop(ir: Val, kept: Val, lt_m: Val, acc_kept: Val) -> Val {
    if kept.is_none() {
        cons(ir, reverse(acc_kept))
    } else {
        let sv = head(kept);
        let dem = xa_be_x64_crf_demote_one(ir, tail(sv), head(sv), lt_m, None);
        if dem.is_none() {
            xa_be_x64_crf_demote_loop(ir, tail(kept), lt_m, cons(sv, acc_kept))
        } else {
            xa_be_x64_crf_demote_loop(dem, tail(kept), lt_m, acc_kept)
        }
    }
}

/// Drop unused callee-saved saves/restores from a framed `no-tc`+`noguard` function and update its `(20 hdr)` tag.
// local
fn xa_be_x64_framed_strip_cs(xs: Val, drop_m: Val, new_hdr: Val, done_pro: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        let op = head(ins);
        if ((!al_truthy(&(done_pro))) && (op == 20)) {
            xa_be_x64_framed_strip_cs(tail(xs), drop_m, new_hdr, true, cons(vec![20, new_hdr], acc))
        } else if ((op == 3) &&
            (nth(1, ins) == 5) &&
            drop_m.contains_key(nth(3, ins)) &&
            (drop_m.get(nth(3, ins)) == nth(2, ins))) {
            xa_be_x64_framed_strip_cs(tail(xs), drop_m, new_hdr, done_pro, acc)
        } else if ((op == 2) &&
            (nth(2, ins) == 5) &&
            drop_m.contains_key(nth(1, ins)) &&
            (drop_m.get(nth(1, ins)) == nth(3, ins))) {
            xa_be_x64_framed_strip_cs(tail(xs), drop_m, new_hdr, done_pro, acc)
        } else {
            xa_be_x64_framed_strip_cs(tail(xs), drop_m, new_hdr, done_pro, cons(ins, acc))
        }
    }
}

/// Build `cs -> off` map for unused saves (absent from `used-cs`) and `kept` `(reg-name . off)` pairs for hdr tag.
/// Names all 5 callee-saved GPRs (`rbx`, `r12`..`r15`) and returns nil if any kept register or `r12`/`r13` slot is unsupported.
// local
fn xa_be_x64_framed_split_cs(saves: Val, used_cs: Val, drop_m: Val, kept: Val) -> Val {
    if saves.is_none() {
        cons(drop_m, reverse(kept))
    } else {
        let sv = head(saves);
        let off = head(sv);
        let r = tail(sv);
        if ((used_cs & al_wrap((1 << (r & 63)))) == 0) {
            xa_be_x64_framed_split_cs(tail(saves), used_cs, map_put(drop_m, r, off), kept)
        } else {
            let rn = (if (r == 3) { "rbx" } else { (if (r == 12) { "r12" } else { (if (r == 13) { "r13" } else { (if (r == 14) { "r14" } else { (if (r == 15) { "r15" } else { None }) }) }) }) });
            let q = (al_wrap((0 - off)) >> 3);
            if (rn.is_none() || (((r == 12) || (r == 13)) && ((!((off & 7) == 0)) || (q < 2) || (q > 6)))) {
                None
            } else {
                xa_be_x64_framed_split_cs(tail(saves), used_cs, drop_m, cons(cons(rn, off), kept))
            }
        }
    }
}

/// Trim unused callee-saved saves/restores in a framed `no-tc`+`noguard` function (when `crf` could not fire).
pub fn xa_be_x64_trim_framed_cs(ir: Val) -> Val {
    let sp = xa_be_x64_fcs_split_pro(ir, None);
    if sp.is_none() {
        ir
    } else {
        let saves = nth(1, sp);
        let sm = head(xa_be_x64_fcs_save_maps(saves, HashMap::new(), HashMap::new()));
        let used = xa_be_x64_framed_used_cs(nth(2, sp), sm, 0);
        let sd = xa_be_x64_framed_split_cs(saves, used, HashMap::new(), None);
        if (sd.is_none() || (head(sd).len() == 0)) {
            ir
        } else {
            xa_be_x64_framed_strip_cs(ir, head(sd), xa_be_x64_nhr_hdr_tag(tail(sd)), None, None)
        }
    }
}

/// True when GPR `r` (non-callee-saved caller reg) is dead at label `lbl`: the target returns a constant
/// (`mov r0, imm` / `xor r0, r0`) after optional callee-saved pops (`19`), `add rsp` (`11 4`), or rbp epilogue.
pub fn xa_be_x64_pp_dead_at_lbl_p(r: Val, lbl: Val, lt_m: Val, single_ret_p: Val) -> Val {
    let tail_2 = lt_m.get(lbl);
    if (tail_2.is_none() ||
        (r == 3) ||
        (r == 4) ||
        (r == 5) ||
        (r == 12) ||
        (r == 13) ||
        (r == 14) ||
        (r == 15)) {
        None
    } else {
        xa_be_x64_pp_const_ret_p(r, tail_2, 12, single_ret_p)
    }
}

/// True when GPR `r` is a caller-saved scratch register never used as a SysV argument (only rax=0, r10=10, r11=11).
// local
fn xa_be_x64_pp_non_arg_p(r: Val) -> Val {
    ((r == 0) || ((r == 10) || (r == 11)))
}

/// Walk up to `fuel` instructions at a target checking that `r` is never read before `ret` or an overwrite of `r`.
pub fn xa_be_x64_pp_const_ret_p(r: Val, xs: Val, fuel: i64, single_ret_p: Val) -> Val {
    if (xs.is_none() || (fuel <= 0)) {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        if (op == 21) {
            if al_truthy(&(single_ret_p)) {
                (!(r == 0))
            } else {
                ((r == 10) || (r == 11))
            }
        } else if (((op == 7) || (op == 9)) && al_truthy(&(xa_be_x64_noreturn_rt_p(nth(1, ins))))) {
            xa_be_x64_pp_non_arg_p(r)
        } else if ((op == 4) && (head(tail(ins)) == r)) {
            true
        } else if (((op == 27) || (op == 163)) && (head(tail(ins)) == r) && (nth(2, ins) == r)) {
            true
        } else if ((op == 4) || (((op == 27) || (op == 163)) && (head(tail(ins)) == nth(2, ins)))) {
            xa_be_x64_pp_const_ret_p(r, tail(xs), al_wrap((fuel - 1)), single_ret_p)
        } else if ((op == 2) && (nth(2, ins) == 5) && (!(head(tail(ins)) == r))) {
            xa_be_x64_pp_const_ret_p(r, tail(xs), al_wrap((fuel - 1)), single_ret_p)
        } else if ((op == 33) && (!(head(tail(ins)) == r))) {
            xa_be_x64_pp_const_ret_p(r, tail(xs), al_wrap((fuel - 1)), single_ret_p)
        } else if ((op == 190) && (!(nth(1, ins) == r)) && (!(nth(2, ins) == r)) && (!(nth(3, ins) == r))) {
            xa_be_x64_pp_const_ret_p(r, tail(xs), al_wrap((fuel - 1)), single_ret_p)
        } else if ((ins == vec![1, 4, 5]) || (op == 19) || ((op == 11) && (head(tail(ins)) == 4))) {
            xa_be_x64_pp_const_ret_p(r, tail(xs), al_wrap((fuel - 1)), single_ret_p)
        } else {
            None
        }
    }
}

/// True when the first non-label instruction at label `lbl` in `lt-m` immediately overwrites GPR `a` without reading it.
pub fn xa_be_x64_pp_lbl_overwrites_p(a: Val, lbl: Val, lt_m: Val) -> Val {
    xa_be_x64_pp_first_ow_p(a, lt_m.get(lbl), 4)
}

/// Walk up to `fuel` leading labels/NOPs checking if the first real instruction overwrites `a` without reading `a`.
/// Single-base `[base+disp]` ops (`2, 14, 135`) check `base=(nth 2)`; indexed ops (`40, 42, 44, 120, 148, 187`) check both `base` and `idx`.
// local
fn xa_be_x64_pp_first_ow_p(a: Val, xs: Val, fuel: i64) -> Val {
    if (xs.is_none() || (fuel <= 0)) {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        if ((op == 0) || (op == 51) || (op == 191)) {
            xa_be_x64_pp_first_ow_p(a, tail(xs), al_wrap((fuel - 1)))
        } else if ((op == 4) && (head(tail(ins)) == a)) {
            true
        } else if (((op == 27) || (op == 163)) && (head(tail(ins)) == a) && (nth(2, ins) == a)) {
            true
        } else if (((op == 1) ||
                (op == 2) ||
                (op == 14) ||
                (op == 38) ||
                (op == 135) ||
                (op == 143) ||
                (op == 245) ||
                (op == 261)) &&
            (head(tail(ins)) == a) &&
            (!(nth(2, ins) == a))) {
            true
        } else if (((op == 40) ||
                (op == 42) ||
                (op == 44) ||
                (op == 120) ||
                (op == 148) ||
                (op == 187) ||
                (op == 246) ||
                (op == 247)) &&
            (head(tail(ins)) == a) &&
            (!(nth(2, ins) == a)) &&
            (!(nth(3, ins) == a))) {
            true
        } else {
            None
        }
    }
}

/// Tail-recursive worklist proving GPR `a` is overwritten before any read along every `(xs . fuel)` branch path.
/// At `ret` (21) `r10`/`r11` are always dead; volatile non-return GPRs (`rcx,rdx,r8,r9`) are dead only when `single-ret-p` is true.
// local
fn xa_be_x64_pp_ow_work(a: Val, work: Val, lt_m: Val, single_ret_p: Val) -> Val {
    if work.is_none() {
        true
    } else {
        let item = head(work);
        let xs = head(item);
        let fuel = tail(item);
        let rest_w = tail(work);
        if (xs.is_none() || (fuel <= 0)) {
            None
        } else {
            let ins = head(xs);
            let op = head(ins);
            if ((op == 0) || (op == 51) || (op == 191) || (op == 186)) {
                xa_be_x64_pp_ow_work(a, cons(cons(tail(xs), al_wrap((fuel - 1))), rest_w), lt_m, single_ret_p)
            } else if (op == 21) {
                if ((a == 10) ||
                    (a == 11) ||
                    (al_truthy(&(single_ret_p)) && ((a == 1) || (a == 2) || (a == 8) || (a == 9)))) {
                    xa_be_x64_pp_ow_work(a, rest_w, lt_m, single_ret_p)
                } else {
                    None
                }
            } else if (((op == 7) || (op == 9)) && al_truthy(&(xa_be_x64_noreturn_rt_p(nth(1, ins))))) {
                if al_truthy(&(xa_be_x64_pp_non_arg_p(a))) {
                    xa_be_x64_pp_ow_work(a, rest_w, lt_m, single_ret_p)
                } else {
                    None
                }
            } else if (((op == 7) || (op == 8)) && lt_m.contains_key(nth(1, ins))) {
                xa_be_x64_pp_ow_work(a, cons(cons(lt_m.get(nth(1, ins)), al_wrap((fuel - 1))), rest_w), lt_m, single_ret_p)
            } else if ((((op == 1) ||
                        (op == 2) ||
                        (op == 14) ||
                        (op == 38) ||
                        (op == 135) ||
                        (op == 143) ||
                        (op == 245) ||
                        (op == 261)) &&
                    (head(tail(ins)) == a) &&
                    (!(nth(2, ins) == a))) ||
                (((op == 40) ||
                        (op == 42) ||
                        (op == 44) ||
                        (op == 120) ||
                        (op == 148) ||
                        (op == 187) ||
                        (op == 246) ||
                        (op == 247)) &&
                    (head(tail(ins)) == a) &&
                    (!(nth(2, ins) == a)) &&
                    (!(nth(3, ins) == a))) ||
                ((op == 4) && (head(tail(ins)) == a)) ||
                (((op == 27) || (op == 163)) && (head(tail(ins)) == a) && (nth(2, ins) == a))) {
                xa_be_x64_pp_ow_work(a, rest_w, lt_m, single_ret_p)
            } else if ((((op == 1) ||
                        (op == 2) ||
                        (op == 14) ||
                        (op == 38) ||
                        (op == 135) ||
                        (op == 143) ||
                        (op == 245) ||
                        (op == 261)) &&
                    (!(head(tail(ins)) == a)) &&
                    (!(nth(2, ins) == a))) ||
                (((op == 40) ||
                        (op == 42) ||
                        (op == 44) ||
                        (op == 120) ||
                        (op == 148) ||
                        (op == 187) ||
                        (op == 246) ||
                        (op == 247)) &&
                    (!(head(tail(ins)) == a)) &&
                    (!(nth(2, ins) == a)) &&
                    (!(nth(3, ins) == a))) ||
                (((op == 4) ||
                        (op == 10) ||
                        (op == 11) ||
                        (op == 12) ||
                        (op == 13) ||
                        (op == 31) ||
                        (op == 32) ||
                        (op == 33) ||
                        (op == 34) ||
                        (op == 35) ||
                        (op == 36) ||
                        (op == 61) ||
                        (op == 62) ||
                        (op == 137) ||
                        (op == 138) ||
                        (op == 207) ||
                        (op == 141) ||
                        (op == 142) ||
                        (op == 183)) &&
                    (!(head(tail(ins)) == a))) ||
                ((op == 140) && (!(nth(2, ins) == a))) ||
                (((op == 22) ||
                        (op == 25) ||
                        (op == 26) ||
                        (op == 27) ||
                        (op == 23) ||
                        (op == 24) ||
                        (op == 28) ||
                        (op == 163) ||
                        (op == 263)) &&
                    (!(head(tail(ins)) == a)) &&
                    (!(nth(2, ins) == a))) ||
                (((op == 3) || (op == 39) || (op == 136) || (op == 144)) &&
                    (!(head(tail(ins)) == a)) &&
                    (!(nth(3, ins) == a))) ||
                (((op == 188) || (op == 190) || (op == 248)) &&
                    (!(nth(1, ins) == a)) &&
                    (!(nth(2, ins) == a)) &&
                    (!(nth(3, ins) == a))) ||
                ((op == 77) && (!(head(tail(ins)) == a)) && (!(nth(2, ins) == a)))) {
                xa_be_x64_pp_ow_work(a, cons(cons(tail(xs), al_wrap((fuel - 1))), rest_w), lt_m, single_ret_p)
            } else if ((op == 5) || (op == 6)) {
                let tgt = nth(2, ins);
                if (al_truthy(&(xa_be_x64_pp_dead_at_lbl_p(a, tgt, lt_m, single_ret_p))) ||
                    al_truthy(&(xa_be_x64_pp_lbl_overwrites_p(a, tgt, lt_m)))) {
                    xa_be_x64_pp_ow_work(a, cons(cons(tail(xs), al_wrap((fuel - 1))), rest_w), lt_m, single_ret_p)
                } else if ((fuel > 12) && lt_m.contains_key(tgt)) {
                    xa_be_x64_pp_ow_work(a, cons(cons(tail(xs), al_wrap((fuel - 1))), cons(cons(lt_m.get(tgt), al_wrap((fuel - 12))), rest_w)), lt_m, single_ret_p)
                } else {
                    None
                }
            } else {
                None
            }
        }
    }
}

/// True when `xs` overwrites GPR `a` without reading it (conservative: only `r10`/`r11` dead at `ret`).
pub fn xa_be_x64_pp_overwrites_soon_p(a: Val, xs: Val, lt_m: Val, fuel: i64) -> Val {
    xa_be_x64_pp_ow_work(a, vec![cons(xs, fuel)], lt_m, None)
}

/// Single-return-aware variant: treats volatile non-return GPRs (`rcx,rdx,r8,r9`) as dead at `ret` only when `single-ret-p` is true.
pub fn xa_be_x64_pp_overwrites_soon_sr_p(a: Val, xs: Val, lt_m: Val, fuel: i64, single_ret_p: Val) -> Val {
    xa_be_x64_pp_ow_work(a, vec![cons(xs, fuel)], lt_m, single_ret_p)
}

/// True when `r` is dead at branch target `lbl` (either returning a constant or overwritten before any read).
pub fn xa_be_x64_pp_dead_at_tgt_p(r: Val, lbl: Val, lt_m: Val, single_ret_p: Val) -> Val {
    al_or(
        xa_be_x64_pp_dead_at_lbl_p(r, lbl, lt_m, single_ret_p),
        || al_or(
            xa_be_x64_pp_lbl_overwrites_p(r, lbl, lt_m),
            || xa_be_x64_pp_overwrites_soon_sr_p(r, lt_m.get(lbl), lt_m, 36, single_ret_p)
        )
    )
}

/// Scan reversed cmod data list `xs` (up to `lim` items) for an immutable 16B constant pool entry matching `(lo, hi)`
/// whose label carries prefix `pfx` (`"xbx_dfk_"` or `"xbx_vb16_"`), returning the existing label or nil.
// local
fn xa_be_x64_find_fp_pool_lbl(xs: Val, lo: Val, hi: Val, pfx: Val, lim: Val) -> Val {
    if (xs.is_none() || (lim <= 0)) {
        None
    } else {
        let d0 = head(xs);
        let r1 = tail(xs);
        if (pairp(d0) &&
            al_eq(head(d0), 46) &&
            (head(tail(d0)) == hi) &&
            pairp(r1) &&
            pairp(head(r1)) &&
            al_eq(head(head(r1)), 46) &&
            (head(tail(head(r1))) == lo)) {
            let r2 = tail(r1);
            if (pairp(r2) &&
                pairp(head(r2)) &&
                al_eq(head(head(r2)), 0) &&
                stringp(head(tail(head(r2)))) &&
                al_truthy(&({
                    let p = string_find(head(tail(head(r2))), pfx, 0);
                    (numberp(p) && (p >= 0))
                })) &&
                pairp(tail(r2)) &&
                (head(tail(r2)) == vec![50])) {
                head(tail(head(r2)))
            } else {
                xa_be_x64_find_fp_pool_lbl(r1, lo, hi, pfx, al_wrap((lim - 1)))
            }
        } else {
            xa_be_x64_find_fp_pool_lbl(r1, lo, hi, pfx, al_wrap((lim - 1)))
        }
    }
}

/// Load a deduplicated 16-byte static data constant `(lo, hi)` into `xreg` via RIP-relative `movdqu` (op 180),
/// reusing any matching `pfx` pool slot already emitted in `cmod`.
pub fn xa_be_x64_emit_pool_v16_load(lo: Val, hi: Val, pfx: Val, xreg: Val, st: Val) -> Val {
    let hit = xa_be_x64_find_fp_pool_lbl(xa_cmod_xcmdata(nth(2, st)), lo, hi, pfx, 512);
    if (!hit.is_none()) {
        xa_be_x64_emit(vec![180, xreg, hit], st)
    } else {
        let lp = xa_be_x64_new_data_lbl(pfx, st);
        let lbl = head(lp);
        let st1 = tail(lp);
        let cm1 = {
            let __th_1 = nth(2, st1);
            let __th_2 = xa_cmod_emit_data(vec![50], __th_1);
            let __th_3 = xa_cmod_emit_data(vec![0, lbl], __th_2);
            let __th_4 = xa_cmod_emit_data(vec![46, lo], __th_3);
            xa_cmod_emit_data(vec![46, hi], __th_4)
        };
        xa_be_x64_emit(vec![180, xreg, lbl], vec![nth(0, st1), nth(1, st1), cm1])
    }
}

/// Materialize 64-bit IEEE-754 bits into `xreg`: `pxor` for +0.0 (never -0.0), else deduplicated RIP-relative `movdqu`.
pub fn xa_be_x64_emit_f64_bits_xmm(bits: Val, xreg: Val, st: Val) -> Val {
    if (bits == 0) {
        xa_be_x64_emit(vec![168, xreg, xreg], st)
    } else {
        xa_be_x64_emit_pool_v16_load(bits, 0, "xbx_dfk_", xreg, st)
    }
}

/// Load an AIR operand into `xreg`, pooling `imm-f` constants via `xa-be-x64-emit-f64-bits-xmm` and narrowing to f32
/// via `cvtsd2ss` when `ety` is `"f32"` (skipping `cvtsd2ss` for +0.0).
pub fn xa_be_x64_load_op_xmm_pooled(op: Val, ety: Val, xreg: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    if al_eq(xa_air_v_op_tag(op), sym("imm-f")) {
        let bits = xa_be_a64_imm_f_bits(xa_air_v_op_arg1(op));
        if (bits == 0) {
            xa_be_x64_emit(vec![168, xreg, xreg], st)
        } else {
            let st1 = xa_be_x64_emit_pool_v16_load(bits, 0, "xbx_dfk_", xreg, st);
            if (ety == "f32") {
                xa_be_x64_emit(vec![117, xreg, xreg], st1)
            } else {
                st1
            }
        }
    } else {
        let st1 = xa_be_x64_load_op_xmm(op, xreg, loc_map, vmap, fr, data_map, st);
        if ((ety == "f32") && (!(al_eq(xa_air_v_op_tag(op), sym("var"))))) {
            xa_be_x64_emit(vec![117, xreg, xreg], st1)
        } else {
            st1
        }
    }
}

/// True when `ins` is a non-rbp SIB indexed load whose base or index register equals `r`.
// local
fn xa_be_x64_dcl_sib_load_p(ins: Val, r: Val) -> Val {
    if pairp(ins) {
        if al_truthy(&({
                match head(ins) {
                    40 | 42 | 44 | 120 | 187 | 246 | 247 => {
                        true
                    }
                    _ => {
                        None
                    }
                }
            })) {
            {
                let b = nth(2, ins);
                let ix = nth(3, ins);
                ((!(b == 5)) && ((!(ix == 5)) && ((b == r) || (ix == r))))
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// True when `tgt` is safe as the inverted `(5 !cc tgt)` target from a cold stub's `(5/6 cc L); (7 tgt)`:
/// either a local label or a non-tail-guard `rt_*` runtime trap (never an external `xfn_*` function or `rt_tail_guard*`).
// local
fn xa_be_x64_dcl_err_tgt_ok_p(tgt: Val) -> Val {
    al_or(
        xa_be_x64_peep_local_lbl_p(tgt),
        || if stringp(tgt) {
            if (tgt.len() >= 4) {
                if al_truthy(&(string_eq_at(tgt, 0, "rt_"))) {
                    ((!(tgt == "rt_tail_guard")) && (!(tgt == "rt_tail_guard_chk")))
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

/// Scan IR to collect `(1 r s); (0 L); <sib-load(r)>` candidates where every jump to `L` is a backward `(7 L)` or
/// invertible `(5/6 cc L); (7 L_err)` (from an out-of-line cold stub placed after `L`, preserving `cold-first`).
// local
fn xa_be_x64_dcl_scan(xs: Val, cold_first: Val, seen_m: Val, bad_m: Val, cjmp_m: Val, cand_m: Val) -> Val {
    if xs.is_none() {
        vec![bad_m, cjmp_m, cand_m]
    } else {
        let ins = head(xs);
        let op = head(ins);
        let r1 = tail(xs);
        if ((op == 60) || (op == 46)) {
            None
        } else if (op == 0) {
            xa_be_x64_dcl_scan(r1, cold_first, map_put(seen_m, head(tail(ins)), true), bad_m, cjmp_m, cand_m)
        } else if (op == 7) {
            let tgt = head(tail(ins));
            if (al_truthy(&(xa_be_x64_peep_local_lbl_p(tgt))) && seen_m.contains_key(tgt)) {
                xa_be_x64_dcl_scan(r1, cold_first, seen_m, bad_m, map_put(cjmp_m, tgt, al_wrap(((if cjmp_m.contains_key(tgt) { cjmp_m.get(tgt) } else { 0 }) + 1))), cand_m)
            } else {
                xa_be_x64_dcl_scan(r1, cold_first, seen_m, map_put(bad_m, tgt, true), cjmp_m, cand_m)
            }
        } else if ((op == 5) || (op == 6)) {
            let tgt = nth(2, ins);
            if (al_truthy(&(xa_be_x64_peep_local_lbl_p(tgt))) &&
                seen_m.contains_key(tgt) &&
                al_truthy(&(xa_be_x64_invertible_cc_p(nth(1, ins)))) &&
                pairp(r1) &&
                (head(head(r1)) == 7) &&
                al_truthy(&(xa_be_x64_dcl_err_tgt_ok_p(head(tail(head(r1))))))) {
                xa_be_x64_dcl_scan(tail(r1), cold_first, seen_m, map_put(bad_m, head(tail(head(r1))), true), map_put(cjmp_m, tgt, al_wrap(((if cjmp_m.contains_key(tgt) { cjmp_m.get(tgt) } else { 0 }) + 1))), cand_m)
            } else {
                xa_be_x64_dcl_scan(r1, cold_first, seen_m, map_put(bad_m, tgt, true), cjmp_m, cand_m)
            }
        } else if ((op == 15) || (op == 16)) {
            xa_be_x64_dcl_scan(r1, cold_first, seen_m, map_put(bad_m, nth(2, ins), true), cjmp_m, cand_m)
        } else if ((op == 8) || (op == 9) || (op == 17) || (op == 47)) {
            xa_be_x64_dcl_scan(r1, cold_first, seen_m, map_put(bad_m, head(tail(ins)), true), cjmp_m, cand_m)
        } else if ((op == 1) && pairp(r1) && (head(head(r1)) == 0) && pairp(tail(r1))) {
            let r = nth(1, ins);
            let s = nth(2, ins);
            let lbl = head(tail(head(r1)));
            let ld = head(tail(r1));
            if ((!(r == s)) &&
                (!(r == 4)) &&
                (!(r == 5)) &&
                (!(s == 4)) &&
                (!(s == 5)) &&
                al_truthy(&(xa_be_x64_peep_local_lbl_p(lbl))) &&
                (!(head(r1) == cold_first)) &&
                (!(lbl == cold_first)) &&
                al_truthy(&(xa_be_x64_dcl_sib_load_p(ld, r)))) {
                xa_be_x64_dcl_scan(r1, cold_first, seen_m, (if cand_m.contains_key(lbl) { map_put(bad_m, lbl, true) } else { bad_m }), cjmp_m, map_put(cand_m, lbl, ld))
            } else {
                xa_be_x64_dcl_scan(r1, cold_first, seen_m, bad_m, cjmp_m, cand_m)
            }
        } else {
            xa_be_x64_dcl_scan(r1, cold_first, seen_m, bad_m, cjmp_m, cand_m)
        }
    }
}

/// Build `lbl -> (ld . fresh-lbl)` map using module-unique `.Ldcl_<lbl>` names for 1..2 backward stub returns.
// local
fn xa_be_x64_dcl_keep(ks: Val, bad_m: Val, cjmp_m: Val, cand_m: Val, keep_m: Val) -> Val {
    if ks.is_none() {
        keep_m
    } else {
        let lbl = head(ks);
        let cnt = (if cjmp_m.contains_key(lbl) { cjmp_m.get(lbl) } else { 0 });
        if ((!bad_m.contains_key(lbl)) && (cnt >= 1) && (cnt <= 2)) {
            xa_be_x64_dcl_keep(tail(ks), bad_m, cjmp_m, cand_m, map_put(keep_m, lbl, cons(cand_m.get(lbl), concat(".Ldcl_", lbl.to_string()))))
        } else {
            xa_be_x64_dcl_keep(tail(ks), bad_m, cjmp_m, cand_m, keep_m)
        }
    }
}

/// Rewrite `(0 L); ld` to `ld; (0 L_new)`, `(7 L)` to `ld; (7 L_new)`, and `(5/6 cc L); (7 L_err)` to
/// `(5 !cc L_err); ld; (7 L_new)`, widening short branches (6 -> 5, 8 -> 7) so added bytes stay within rel32 range.
// local
fn xa_be_x64_dcl_rw(xs: Val, keep_m: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        let op = head(ins);
        let r1 = tail(xs);
        if ((op == 0) &&
            keep_m.contains_key(head(tail(ins))) &&
            pairp(r1) &&
            (head(r1) == head(keep_m.get(head(tail(ins)))))) {
            let ent = keep_m.get(head(tail(ins)));
            xa_be_x64_dcl_rw(tail(r1), keep_m, cons(vec![0, tail(ent)], cons(head(ent), acc)))
        } else if ((op == 7) && keep_m.contains_key(head(tail(ins)))) {
            let ent = keep_m.get(head(tail(ins)));
            xa_be_x64_dcl_rw(r1, keep_m, cons(vec![7, tail(ent)], cons(head(ent), acc)))
        } else if (((op == 5) || (op == 6)) &&
            keep_m.contains_key(nth(2, ins)) &&
            pairp(r1) &&
            (head(head(r1)) == 7)) {
            let ent = keep_m.get(nth(2, ins));
            let inv = vec![5, xa_be_x64_invert_cc(nth(1, ins)), head(tail(head(r1)))];
            xa_be_x64_dcl_rw(tail(r1), keep_m, cons(vec![7, tail(ent)], cons(head(ent), cons(inv, acc))))
        } else if (op == 6) {
            xa_be_x64_dcl_rw(r1, keep_m, cons(vec![5, nth(1, ins), nth(2, ins)], acc))
        } else if (op == 8) {
            xa_be_x64_dcl_rw(r1, keep_m, cons(vec![7, head(tail(ins))], acc))
        } else {
            xa_be_x64_dcl_rw(r1, keep_m, cons(ins, acc))
        }
    }
}

/// Update `ref-m` by replacing each duplicated cold-join label with its fresh post-load label.
// local
fn xa_be_x64_dcl_refs(ks: Val, keep_m: Val, ref_m: Val) -> Val {
    if (ks.is_none() || (!mapp(ref_m))) {
        ref_m
    } else {
        let lbl = head(ks);
        xa_be_x64_dcl_refs(tail(ks), keep_m, map_put(map_del(ref_m, lbl), tail(keep_m.get(lbl)), true))
    }
}

/// Duplicate a single hot-path SIB load into 1..2 cold stub return edges so hot `(1 r s); (0 L); ld(r)` fuses to `ld(s)`.
/// Returns `(new-ir . new-ref-m)`.
pub fn xa_be_x64_lv_dup_cold_load(ir_list: Val, ref_m: Val, cold_first: Val) -> Val {
    if (ir_list.is_none() || ref_m.is_none()) {
        cons(ir_list, ref_m)
    } else {
        let sc = xa_be_x64_dcl_scan(ir_list, cold_first, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new());
        if (sc.is_none() || (sc[2].len() == 0)) {
            cons(ir_list, ref_m)
        } else {
            let km = xa_be_x64_dcl_keep(map_keys(sc[2]), sc[0], sc[1], sc[2], HashMap::new());
            if (km.len() == 0) {
                cons(ir_list, ref_m)
            } else {
                cons(xa_be_x64_dcl_rw(ir_list, km, None), xa_be_x64_dcl_refs(map_keys(km), km, ref_m))
            }
        }
    }
}

/// Return `(gc-lo . init-bad-m)` from the function prologue (`push rbp; mov rbp, rsp; push N`), seeding `init-bad-m`
/// with NHR `r12`/`r13` save slots for `0x5A5A5A__` headers, or nil (fail-closed) when no canonical prologue is found.
// local
fn xa_be_x64_lv_pro_gc_lo(xs: Val, lim: Val) -> Val {
    if (xs.is_none() || (lim <= 0)) {
        None
    } else if ((head(xs) == vec![18, 5]) &&
        pairp(tail(xs)) &&
        (head(tail(xs)) == vec![1, 5, 4]) &&
        pairp(tail(tail(xs))) &&
        (head(nth(2, xs)) == 20) &&
        numberp(head(tail(nth(2, xs))))) {
        let n = head(tail(nth(2, xs)));
        if ((n >= 1515870720) && (n <= 1515870975)) {
            cons(-8, xa_be_x64_dss_nhr_mark(n, HashMap::new()))
        } else if ((n >= 0) && (n <= 100000)) {
            cons(al_wrap((-8 - al_wrap((8 * n)))), HashMap::new())
        } else {
            None
        }
    } else {
        xa_be_x64_lv_pro_gc_lo(tail(xs), al_wrap((lim - 1)))
    }
}

/// Mark every 8-byte aligned offset overlapping `[off, off + w - 1]` in `bad-m`.
// local
fn xa_be_x64_lv_mark_bad_span(off: Val, w: Val, bad_m: Val) -> Val {
    let lo = (off & -8);
    let hi = (al_wrap((off + al_wrap((w - 1)))) & -8);
    xa_be_x64_lv_mark_bad_loop(lo, hi, bad_m)
}

/// Tail-recursive range-fill helper for `xa-be-x64-lv-mark-bad-span`.
// local
fn xa_be_x64_lv_mark_bad_loop(cur: Val, hi: Val, bad_m: Val) -> Val {
    if (cur > hi) {
        bad_m
    } else {
        xa_be_x64_lv_mark_bad_loop(al_wrap((cur + 8)), hi, map_put(bad_m, cur, true))
    }
}

/// Prescan `xs` for strictly block-local 1-to-1 store->single-load raw stack slots (`off < gc-lo`, `off >= safe-min`).
/// Fails closed (returns nil) if `rbp` escapes into `[safe-min, gc-lo)` via `lea`, the frame header is written, or an
/// unknown op touches `rbp`. Same-block aligned 8-byte `movsd` (`96`/`95`) scratch uses on `tmp0..tmp3` stay block-local
/// without poisoning GPR emergency-scratch elimination on that slot.
// local
fn xa_be_x64_lv_ls_scan(xs: Val, gc_lo: Val, safe_min: Val, defd_m: Val, read_m: Val, bad_m: Val) -> Val {
    if xs.is_none() {
        xa_be_x64_lv_ls_filter(map_keys(read_m), bad_m, HashMap::new())
    } else {
        let ins = head(xs);
        let op = head(ins);
        let r1 = tail(xs);
        if ((op == 0) ||
            (op == 5) ||
            (op == 6) ||
            (op == 7) ||
            (op == 8) ||
            (op == 9) ||
            (op == 21) ||
            (op == 59) ||
            (op == 60)) {
            xa_be_x64_lv_ls_scan(r1, gc_lo, safe_min, HashMap::new(), read_m, bad_m)
        } else if ((op == 3) && (nth(1, ins) == 5)) {
            let off = nth(2, ins);
            if ((off <= -1) && (off >= -15)) {
                None
            } else if ((off < gc_lo) && (off >= safe_min) && ((off & 7) == 0) && (!bad_m.contains_key(off))) {
                xa_be_x64_lv_ls_scan(r1, gc_lo, safe_min, map_put(defd_m, off, sym("gpr")), read_m, bad_m)
            } else {
                xa_be_x64_lv_ls_scan(r1, gc_lo, safe_min, defd_m, read_m, xa_be_x64_lv_mark_bad_span(off, 8, bad_m))
            }
        } else if ((op == 2) && (nth(2, ins) == 5)) {
            let off = nth(3, ins);
            if ((off < gc_lo) &&
                (off >= safe_min) &&
                ((off & 7) == 0) &&
                al_eq(defd_m.get(off), sym("gpr")) &&
                (!bad_m.contains_key(off))) {
                xa_be_x64_lv_ls_scan(r1, gc_lo, safe_min, map_del(defd_m, off), map_put(read_m, off, true), bad_m)
            } else {
                xa_be_x64_lv_ls_scan(r1, gc_lo, safe_min, map_del(defd_m, off), read_m, xa_be_x64_lv_mark_bad_span(off, 8, bad_m))
            }
        } else if ((op == 96) && (nth(1, ins) == 5)) {
            let off = nth(2, ins);
            if ((off <= -1) && (off >= -15)) {
                None
            } else if ((off < gc_lo) && (off >= safe_min) && ((off & 7) == 0) && (!bad_m.contains_key(off))) {
                xa_be_x64_lv_ls_scan(r1, gc_lo, safe_min, map_put(defd_m, off, sym("xmm")), read_m, bad_m)
            } else {
                xa_be_x64_lv_ls_scan(r1, gc_lo, safe_min, defd_m, read_m, xa_be_x64_lv_mark_bad_span(off, 8, bad_m))
            }
        } else if ((op == 95) && (nth(2, ins) == 5)) {
            let off = nth(3, ins);
            if ((off < gc_lo) &&
                (off >= safe_min) &&
                ((off & 7) == 0) &&
                al_eq(defd_m.get(off), sym("xmm")) &&
                (!bad_m.contains_key(off))) {
                xa_be_x64_lv_ls_scan(r1, gc_lo, safe_min, map_del(defd_m, off), read_m, bad_m)
            } else {
                xa_be_x64_lv_ls_scan(r1, gc_lo, safe_min, map_del(defd_m, off), read_m, xa_be_x64_lv_mark_bad_span(off, 8, bad_m))
            }
        } else if ((op == 14) && (nth(2, ins) == 5)) {
            let off = nth(3, ins);
            if ((off >= gc_lo) || (off < safe_min)) {
                xa_be_x64_lv_ls_scan(r1, gc_lo, safe_min, defd_m, read_m, bad_m)
            } else {
                None
            }
        } else if ((op == 148) && ((nth(2, ins) == 5) || (nth(3, ins) == 5))) {
            None
        } else if ((ins == vec![18, 5]) ||
            (ins == vec![19, 5]) ||
            (ins == vec![1, 5, 4]) ||
            (ins == vec![1, 4, 5])) {
            xa_be_x64_lv_ls_scan(r1, gc_lo, safe_min, defd_m, read_m, bad_m)
        } else if (((op == 38) || (op == 135) || (op == 143) || (op == 245) || (op == 261)) && (nth(2, ins) == 5)) {
            xa_be_x64_lv_ls_scan(r1, gc_lo, safe_min, defd_m, read_m, xa_be_x64_lv_mark_bad_span(nth(3, ins), 8, bad_m))
        } else if (((op == 39) || (op == 136) || (op == 142) || (op == 144)) && (nth(1, ins) == 5)) {
            let off = nth(2, ins);
            if ((off <= -1) && (off >= -15)) {
                None
            } else {
                xa_be_x64_lv_ls_scan(r1, gc_lo, safe_min, defd_m, read_m, xa_be_x64_lv_mark_bad_span(off, 8, bad_m))
            }
        } else if (((op == 81) ||
                (op == 97) ||
                (op == 106) ||
                (op == 111) ||
                (op == 114) ||
                (op == 121) ||
                (op == 126) ||
                (op == 127) ||
                (op == 134) ||
                (op == 171)) &&
            (nth(2, ins) == 5)) {
            xa_be_x64_lv_ls_scan(r1, gc_lo, safe_min, defd_m, read_m, xa_be_x64_lv_mark_bad_span(nth(3, ins), 32, bad_m))
        } else if (((op == 98) || (op == 107) || (op == 115) || (op == 122) || (op == 128) || (op == 151)) &&
            (nth(1, ins) == 5)) {
            let off = nth(2, ins);
            if ((off <= -1) && (off >= -39)) {
                None
            } else {
                xa_be_x64_lv_ls_scan(r1, gc_lo, safe_min, defd_m, read_m, xa_be_x64_lv_mark_bad_span(off, 32, bad_m))
            }
        } else if (((op == 40) ||
                (op == 42) ||
                (op == 44) ||
                (op == 120) ||
                (op == 187) ||
                (op == 246) ||
                (op == 247) ||
                (op == 196) ||
                (op == 197) ||
                (op == 210)) &&
            ((nth(2, ins) == 5) || (nth(3, ins) == 5))) {
            None
        } else if (((op == 41) ||
                (op == 43) ||
                (op == 45) ||
                (op == 188) ||
                (op == 190) ||
                (op == 211) ||
                (op == 248)) &&
            ((nth(1, ins) == 5) || (nth(2, ins) == 5))) {
            None
        } else if ((!((xa_be_x64_lv_step(ins, 0, None, None, None, 0) & 32) == 0)) ||
            ((xa_be_x64_lv_step(ins, 131071, None, None, None, 65535) & 32) == 0)) {
            None
        } else {
            xa_be_x64_lv_ls_scan(r1, gc_lo, safe_min, defd_m, read_m, bad_m)
        }
    }
}

/// True when block-local raw slot `off` is never read in the remaining block suffix `xs` before overwrite or segment end.
pub fn xa_be_x64_lv_local_slot_dead_p(xs: Val, off: Val) -> Val {
    if xs.is_none() {
        true
    } else {
        let x = head(xs);
        let op = head(x);
        if (((op == 2) || (op == 95)) && (nth(2, x) == 5) && (nth(3, x) == off)) {
            None
        } else if (((op == 3) || (op == 96)) && (nth(1, x) == 5) && (nth(2, x) == off)) {
            true
        } else if ((op == 0) ||
            (op == 5) ||
            (op == 6) ||
            (op == 7) ||
            (op == 8) ||
            (op == 9) ||
            (op == 21) ||
            (op == 59) ||
            (op == 60)) {
            true
        } else {
            xa_be_x64_lv_local_slot_dead_p(tail(xs), off)
        }
    }
}

/// Keep only offsets in `ks` absent from `bad-m` (returning nil when none qualify).
// local
fn xa_be_x64_lv_ls_filter(ks: Val, bad_m: Val, acc: Val) -> Val {
    if ks.is_none() {
        if (acc.len() == 0) {
            None
        } else {
            acc
        }
    } else {
        xa_be_x64_lv_ls_filter(tail(ks), bad_m, (if bad_m.contains_key(head(ks)) { acc } else { map_put(acc, head(ks), true) }))
    }
}

/// Compute the map of strictly block-local 1-to-1 raw scratch slots for `ir-list`, or nil when none exist.
pub fn xa_be_x64_lv_local_slots(ir_list: Val, safe_slot_min: Val) -> Val {
    if (safe_slot_min.is_none() || (safe_slot_min >= 0) || ir_list.is_none()) {
        None
    } else {
        let pro = xa_be_x64_lv_pro_gc_lo(ir_list, 16);
        if (pro.is_none() || (head(pro) >= 0)) {
            None
        } else {
            xa_be_x64_lv_ls_scan(ir_list, head(pro), safe_slot_min, HashMap::new(), HashMap::new(), tail(pro))
        }
    }
}

/// True when `r` is one of the 8 SysV caller-saved scratch GPRs (`rax, rcx, rdx, rsi, rdi, r8, r9, r10`).
// local
fn xa_be_x64_lv_caller_gpr_p(r: Val) -> Val {
    (
        (r == 0) ||
        ((r == 1) || ((r == 2) || ((r == 6) || ((r == 7) || ((r == 8) || ((r == 9) || (r == 10)))))))
    )
}

/// True when `ins` unconditionally overwrites `r` without reading `r`'s prior value.
// local
fn xa_be_x64_lv_ovw_no_read_p(ins: Val, r: Val) -> Val {
    match head(ins) {
        4 | 16 => {
            (nth(1, ins) == r)
        }
        1 | 2 | 14 | 38 | 56 | 135 | 143 | 189 | 245 | 261 => {
            ((nth(1, ins) == r) && (!(nth(2, ins) == r)))
        }
        40 | 42 | 44 | 120 | 148 | 187 | 246 | 247 => {
            ((nth(1, ins) == r) && ((!(nth(2, ins) == r)) && (!(nth(3, ins) == r))))
        }
        77 => {
            ((nth(1, ins) == r) && (!(nth(2, ins) == r)))
        }
        145 => {
            ((nth(2, ins) == r) && (!(nth(3, ins) == r)))
        }
        163 => {
            ((nth(1, ins) == r) && (nth(2, ins) == r))
        }
        _ => {
            None
        }
    }
}

/// Return the GPR read/write bitmask of an explicit-operand instruction safe for emergency-scratch register renaming
/// away from `[rbp+off]`, or -1 if disallowed. Excludes `op 15` (`lea rip`) to preserve MIR label-escape invariants.
// local
fn xa_be_x64_lv_emg_rw_mask(ins: Val, off: Val) -> Val {
    let op = head(ins);
    match op {
        1 | 22 | 23 | 24 | 25 | 26 | 27 | 28 | 263 | 37 | 56 | 77 | 163 | 189 => {
            (al_wrap((1 << (nth(1, ins) & 63))) | al_wrap((1 << (nth(2, ins) & 63))))
        }
        4 | 10 | 11 | 12 | 16 | 31 | 32 | 33 | 34 | 35 | 36 | 61 | 62 | 141 => {
            al_wrap((1 << (nth(1, ins) & 63)))
        }
        140 => {
            al_wrap((1 << (nth(2, ins) & 63)))
        }
        145 => {
            (al_wrap((1 << (nth(2, ins) & 63))) | al_wrap((1 << (nth(3, ins) & 63))))
        }
        2 | 38 | 135 | 143 | 245 | 261 => {
            if ((nth(2, ins) == 5) &&
                (nth(3, ins) <= al_wrap((off + 7))) &&
                (nth(3, ins) >= al_wrap((off - 7)))) {
                -1
            } else {
                (al_wrap((1 << (nth(1, ins) & 63))) | al_wrap((1 << (nth(2, ins) & 63))))
            }
        }
        14 => {
            if (nth(2, ins) == 5) {
                -1
            } else {
                (al_wrap((1 << (nth(1, ins) & 63))) | al_wrap((1 << (nth(2, ins) & 63))))
            }
        }
        3 | 39 | 136 | 144 => {
            if ((nth(1, ins) == 5) &&
                (nth(2, ins) <= al_wrap((off + 7))) &&
                (nth(2, ins) >= al_wrap((off - 7)))) {
                -1
            } else {
                (al_wrap((1 << (nth(1, ins) & 63))) | al_wrap((1 << (nth(3, ins) & 63))))
            }
        }
        142 => {
            if ((nth(1, ins) == 5) &&
                (nth(2, ins) <= al_wrap((off + 7))) &&
                (nth(2, ins) >= al_wrap((off - 7)))) {
                -1
            } else {
                al_wrap((1 << (nth(1, ins) & 63)))
            }
        }
        40 | 42 | 44 | 120 | 148 | 187 | 246 | 247 => {
            if ((nth(2, ins) == 5) || (nth(3, ins) == 5)) {
                -1
            } else {
                (al_wrap((1 << (nth(1, ins) & 63))) | (al_wrap((1 << (nth(2, ins) & 63))) | al_wrap((1 << (nth(3, ins) & 63)))))
            }
        }
        41 | 43 | 45 | 188 | 248 => {
            if ((nth(1, ins) == 5) || (nth(2, ins) == 5)) {
                -1
            } else {
                (al_wrap((1 << (nth(1, ins) & 63))) | (al_wrap((1 << (nth(2, ins) & 63))) | al_wrap((1 << (nth(3, ins) & 63)))))
            }
        }
        _ => {
            -1
        }
    }
}

/// Substitute GPR `r` with caller-saved GPR `f` in an instruction approved by `xa-be-x64-lv-emg-rw-mask`.
// local
fn xa_be_x64_lv_emg_sub_ins(ins: Val, r: Val, f: Val) -> Val {
    let op = head(ins);
    match op {
        4 | 10 | 11 | 12 | 15 | 16 | 31 | 32 | 33 | 34 | 35 | 36 | 61 | 62 | 141 => {
            if (nth(1, ins) == r) {
                cons(op, cons(f, tail(tail(ins))))
            } else {
                ins
            }
        }
        140 => {
            if (nth(2, ins) == r) {
                vec![140, nth(1, ins), f]
            } else {
                ins
            }
        }
        1 | 22 | 23 | 24 | 25 | 26 | 27 | 28 | 263 | 37 | 56 | 163 | 189 => {
            let a = nth(1, ins);
            let b = nth(2, ins);
            if ((a == r) || (b == r)) {
                vec![op, (if (a == r) { f } else { a }), (if (b == r) { f } else { b })]
            } else {
                ins
            }
        }
        2 | 14 | 38 | 77 | 135 | 143 | 245 | 261 => {
            let a = nth(1, ins);
            let b = nth(2, ins);
            if ((a == r) || (b == r)) {
                vec![op, (if (a == r) { f } else { a }), (if (b == r) { f } else { b }), nth(3, ins)]
            } else {
                ins
            }
        }
        3 | 39 | 136 | 144 => {
            let a = nth(1, ins);
            let c = nth(3, ins);
            if ((a == r) || (c == r)) {
                vec![op, (if (a == r) { f } else { a }), nth(2, ins), (if (c == r) { f } else { c })]
            } else {
                ins
            }
        }
        142 => {
            if (nth(1, ins) == r) {
                vec![142, f, nth(2, ins), nth(3, ins)]
            } else {
                ins
            }
        }
        145 => {
            let a = nth(2, ins);
            let b = nth(3, ins);
            if ((a == r) || (b == r)) {
                vec![145, nth(1, ins), (if (a == r) { f } else { a }), (if (b == r) { f } else { b })]
            } else {
                ins
            }
        }
        40 | 41 | 42 | 43 | 44 | 45 | 120 | 187 | 188 | 246 | 247 | 248 => {
            let a = nth(1, ins);
            let b = nth(2, ins);
            let c = nth(3, ins);
            if ((a == r) || (b == r) || (c == r)) {
                let na = (if (a == r) { f } else { a });
                let nb = (if (b == r) { f } else { b });
                let nc = (if (c == r) { f } else { c });
                let t4 = tail(tail(tail(tail(ins))));
                if pairp(t4) {
                    vec![op, na, nb, nc, head(t4)]
                } else {
                    vec![op, na, nb, nc]
                }
            } else {
                ins
            }
        }
        148 => {
            let a = nth(1, ins);
            let b = nth(2, ins);
            let c = nth(3, ins);
            if ((a == r) || (b == r) || (c == r)) {
                vec![
                    148,
                    (if (a == r) { f } else { a }),
                    (if (b == r) { f } else { b }),
                    (if (c == r) { f } else { c }),
                    nth(4, ins),
                    nth(5, ins)
                ]
            } else {
                ins
            }
        }
        _ => {
            ins
        }
    }
}

/// Map `xa-be-x64-lv-emg-sub-ins` across forward list `xs`, building reversed `acc`.
// local
fn xa_be_x64_lv_emg_sub_list(xs: Val, r: Val, f: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xa_be_x64_lv_emg_sub_list(tail(xs), r, f, cons(xa_be_x64_lv_emg_sub_ins(head(xs), r, f), acc))
    }
}

/// Union of `xa-be-x64-lv-emg-rw-mask` over `xs`.
// local
fn xa_be_x64_lv_emg_rw_all(xs: Val, off: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xa_be_x64_lv_emg_rw_all(tail(xs), off, (acc | xa_be_x64_lv_emg_rw_mask(head(xs), off)))
    }
}

/// Scan up to `steps` straight-line instructions after `(3 5 off r)` for its matching reload `(2 r 5 off)`.
/// Returns `(list mid-fwd l-reload tail-o tail-l rw-all)` or nil.
// local
fn xa_be_x64_lv_emg_find(xs: Val, ls: Val, off: Val, r: Val, steps: Val, rw_acc: Val, mid_rev: Val) -> Val {
    if (xs.is_none() || (steps <= 0)) {
        None
    } else {
        let x = head(xs);
        let lx = head(ls);
        if ((head(x) == 2) && (nth(1, x) == r) && (nth(2, x) == 5) && (nth(3, x) == off)) {
            if mid_rev.is_none() {
                None
            } else {
                vec![reverse(mid_rev), lx, tail(xs), tail(ls), rw_acc]
            }
        } else {
            let rw = xa_be_x64_lv_emg_rw_mask(x, off);
            if (rw < 0) {
                None
            } else {
                xa_be_x64_lv_emg_find(tail(xs), tail(ls), off, r, al_wrap((steps - 1)), (rw_acc | rw), cons(x, mid_rev))
            }
        }
    }
}

/// Eliminate a block-local emergency scratch save/restore `(3 5 off r) <mid> (2 r 5 off)` using a dead caller-saved GPR.
/// Returns `(list nlive new-out new-lives)` or nil.
pub fn xa_be_x64_lv_elim_emg_sc(ins: Val, out: Val, out_lives: Val, local_slot_m: Val, lbl_to_bid: Val, live_in_m: Val, call_arity_m: Val, ret_mask: Val) -> Val {
    let off = nth(2, ins);
    let r = nth(3, ins);
    if (local_slot_m.is_none() ||
        (!(nth(1, ins) == 5)) ||
        (!al_truthy(&(xa_be_x64_lv_caller_gpr_p(r)))) ||
        (!local_slot_m.contains_key(off))) {
        None
    } else {
        let hit = xa_be_x64_lv_emg_find(out, out_lives, off, r, 8, 0, None);
        if hit.is_none() {
            None
        } else {
            let mid = nth(0, hit);
            let l_rel = nth(1, hit);
            let tail_o = nth(2, hit);
            let tail_l = nth(3, hit);
            let rw_all = nth(4, hit);
            let m0 = head(mid);
            let m_tail = tail(mid);
            let busy_gen = ((l_rel | rw_all) | al_wrap((1 << (r & 63))));
            let rew_rev = (if ((head(m0) == 1) &&
                (nth(1, m0) == r) &&
                (!(nth(2, m0) == r)) &&
                al_truthy(&(xa_be_x64_lv_caller_gpr_p(nth(2, m0)))) &&
                (((l_rel | xa_be_x64_lv_emg_rw_all(m_tail, off, 0)) & al_wrap((1 << (nth(2, m0) & 63)))) == 0)) { xa_be_x64_lv_emg_sub_list(m_tail, r, nth(2, m0), None) } else { (if ((head(m0) == 1) &&
                (nth(1, m0) == r) &&
                (nth(2, m0) == 11) &&
                pairp(m_tail) &&
                al_truthy(&({
                    let m1 = head(m_tail);
                    if al_truthy(&({
                            match head(m1) {
                                23 | 25 | 26 | 27 | 37 => {
                                    true
                                }
                                _ => {
                                    None
                                }
                            }
                        })) {
                        if (nth(1, m1) == r) {
                            if (!(nth(2, m1) == r)) {
                                if (!(nth(2, m1) == 11)) {
                                    if al_truthy(&(xa_be_x64_lv_caller_gpr_p(nth(2, m1)))) {
                                        (((l_rel | xa_be_x64_lv_emg_rw_all(tail(m_tail), off, 0)) & al_wrap((1 << (nth(2, m1) & 63)))) == 0)
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                }))) { {
                let m1 = head(m_tail);
                let s = nth(2, m1);
                xa_be_x64_lv_emg_sub_list(tail(m_tail), r, s, vec![vec![head(m1), s, 11]])
            } } else { (if al_truthy(&(xa_be_x64_lv_ovw_no_read_p(m0, r))) { {
                let f = xa_be_x64_lv_pick_free_sc(-1, busy_gen, vec![10, 1, 2, 6, 7, 8, 9, 0]);
                if (f < 0) {
                    None
                } else {
                    xa_be_x64_lv_emg_sub_list(mid, r, f, None)
                }
            } } else { None }) }) });
            if rew_rev.is_none() {
                None
            } else {
                xa_be_x64_lv_prepend_rewritten(
                    rew_rev,
                    l_rel,
                    tail_o,
                    tail_l,
                    lbl_to_bid,
                    live_in_m,
                    call_arity_m,
                    ret_mask
                )
            }
        }
    }
}

/// Fold `(4 s imm32)` + `(22/23/24/25/26/27 dst s)` into immediate ALU/cmp, or `(4 s imm32)` + `(3 5 off s)`
/// into `(142 5 off imm32)` (`movq $imm32, off(%rbp)`) when `s` is dead in `l0`.
pub fn xa_be_x64_lv_fold_imm_alu(ins: Val, rem: Val, o0: Val, l0: Val, out: Val, out_lives: Val, lbl_to_bid: Val, live_in_m: Val, call_arity_m: Val, ret_mask: Val) -> Val {
    let s = nth(1, ins);
    let imm = nth(2, ins);
    let o0_op = head(o0);
    let nop = {
        match o0_op {
            22 => {
                10
            }
            23 => {
                11
            }
            24 => {
                12
            }
            25 => {
                32
            }
            26 => {
                31
            }
            27 => {
                33
            }
            _ => {
                0
            }
        }
    };
    if ((nop > 0) &&
        numberp(imm) &&
        al_truthy(&(xa_be_x64_i32_fits(imm))) &&
        (!(s == 4)) &&
        (!(s == 5)) &&
        (nth(2, o0) == s) &&
        (!(nth(1, o0) == s)) &&
        (!(nth(1, o0) == 4)) &&
        (!(nth(1, o0) == 5)) &&
        ((l0 & al_wrap((1 << (s & 63)))) == 0)) {
        let nins = vec![nop, nth(1, o0), imm];
        let nlive = xa_be_x64_lv_step(nins, l0, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
        vec![rem, nlive, cons(nins, tail(out)), cons(l0, tail(out_lives))]
    } else if ((o0_op == 3) &&
        (nth(1, o0) == 5) &&
        (nth(3, o0) == s) &&
        numberp(imm) &&
        al_truthy(&(xa_be_x64_i32_fits(imm))) &&
        (!(s == 4)) &&
        (!(s == 5)) &&
        ((l0 & al_wrap((1 << (s & 63)))) == 0)) {
        let nins = vec![142, 5, nth(2, o0), imm];
        let nlive = xa_be_x64_lv_step(nins, l0, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
        vec![rem, nlive, cons(nins, tail(out)), cons(l0, tail(out_lives))]
    } else {
        None
    }
}

/// True when `o0` is a narrow store whose value register is `dst` (not base/idx) and width `<= w`.
// local
fn xa_be_x64_lv_sext_store_sub(w: Val, dst: Val, src: Val, o0: Val) -> Val {
    let xop = head(o0);
    if (((xop == 39) || ((xop == 144) && (w >= 16)) || ((xop == 136) && (w >= 32))) &&
        (nth(3, o0) == dst) &&
        (!(nth(1, o0) == dst))) {
        vec![xop, nth(1, o0), nth(2, o0), src]
    } else if (((xop == 41) || (((xop == 43) || (xop == 248)) && (w >= 32))) &&
        (nth(3, o0) == dst) &&
        (!(nth(1, o0) == dst)) &&
        (!(nth(2, o0) == dst))) {
        let t4 = tail(tail(tail(tail(o0))));
        if pairp(t4) {
            vec![xop, nth(1, o0), nth(2, o0), src, head(t4)]
        } else {
            vec![xop, nth(1, o0), nth(2, o0), src]
        }
    } else {
        None
    }
}

/// Drop `(145 w dst src)` (`movsx`, including `dst == src`) right before a narrow store consuming `dst` when `dst` dies.
pub fn xa_be_x64_lv_fold_sext_store(ins: Val, rem: Val, o0: Val, l0: Val, out: Val, out_lives: Val, lbl_to_bid: Val, live_in_m: Val, call_arity_m: Val, ret_mask: Val) -> Val {
    let w = nth(1, ins);
    let dst = nth(2, ins);
    let src = nth(3, ins);
    if (((w == 8) || (w == 16) || (w == 32)) &&
        (!(dst == 4)) &&
        (!(dst == 5)) &&
        (!(src == 4)) &&
        (!(src == 5)) &&
        ((l0 & al_wrap((1 << (dst & 63)))) == 0)) {
        let nins = xa_be_x64_lv_sext_store_sub(w, dst, src, o0);
        if nins.is_none() {
            None
        } else {
            let nlive = xa_be_x64_lv_step(nins, l0, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
            vec![rem, nlive, cons(nins, tail(out)), cons(l0, tail(out_lives))]
        }
    } else {
        None
    }
}

/// Unscale tagged-shift roundtrips right after a 32-bit or narrower load (`movslq`/`movl`/`movzbl`/`movzwl`):
/// `(shl r 3; add/sub r 8*K; sar r 3)` -> `(add/sub r K)`, `(shl r 3; lea d [r+8*K]; sar d 3)` -> `(lea d [r+K])`,
/// and `(mov s r; shl s 3; lea d [s+8*K]; sar d 3)` -> `(mov s r; shl s 3; lea d [r+K])`.
pub fn xa_be_x64_lv_unscale_narrow(ins: Val, rem: Val, out: Val, out_lives: Val, lbl_to_bid: Val, live_in_m: Val, call_arity_m: Val, ret_mask: Val) -> Val {
    let r = nth(1, ins);
    if ((r == 4) || (r == 5) || tail(out).is_none() || tail(tail(out)).is_none()) {
        None
    } else {
        let o0 = nth(0, out);
        let o1 = nth(1, out);
        let o2 = nth(2, out);
        let l1 = nth(1, out_lives);
        let l2 = nth(2, out_lives);
        if ((head(o0) == 34) &&
            (nth(1, o0) == r) &&
            (nth(2, o0) == 3) &&
            ((head(o1) == 11) || (head(o1) == 12)) &&
            (nth(1, o1) == r) &&
            numberp(nth(2, o1)) &&
            ((nth(2, o1) & 7) == 0) &&
            (head(o2) == 36) &&
            (nth(1, o2) == r) &&
            (nth(2, o2) == 3) &&
            ((l2 & 65536) == 0)) {
            let k = (nth(2, o1) >> 3);
            let rev = (if (k == 0) { vec![ins] } else { vec![vec![head(o1), r, k], ins] });
            let res = xa_be_x64_lv_prepend_rewritten(
                rev,
                l2,
                tail(tail(tail(out))),
                tail(tail(tail(out_lives))),
                lbl_to_bid,
                live_in_m,
                call_arity_m,
                ret_mask
            );
            vec![rem, nth(0, res), nth(1, res), nth(2, res)]
        } else if ((head(o0) == 34) &&
            (nth(1, o0) == r) &&
            (nth(2, o0) == 3) &&
            (head(o1) == 14) &&
            (nth(2, o1) == r) &&
            (!(nth(1, o1) == 4)) &&
            (!(nth(1, o1) == 5)) &&
            numberp(nth(3, o1)) &&
            ((nth(3, o1) & 7) == 0) &&
            ((nth(1, o1) == r) || ((l1 & al_wrap((1 << (r & 63)))) == 0)) &&
            (head(o2) == 36) &&
            (nth(1, o2) == nth(1, o1)) &&
            (nth(2, o2) == 3) &&
            ((l2 & 65536) == 0)) {
            let d = nth(1, o1);
            let k = (nth(3, o1) >> 3);
            let nlea = (if (k == 0) { (if (d == r) { None } else { vec![1, d, r] }) } else { vec![14, d, r, k] });
            let rev = (if nlea.is_none() { vec![ins] } else { vec![nlea, ins] });
            let res = xa_be_x64_lv_prepend_rewritten(
                rev,
                l2,
                tail(tail(tail(out))),
                tail(tail(tail(out_lives))),
                lbl_to_bid,
                live_in_m,
                call_arity_m,
                ret_mask
            );
            vec![rem, nth(0, res), nth(1, res), nth(2, res)]
        } else if (pairp(tail(tail(tail(out)))) &&
            (head(o0) == 1) &&
            (nth(2, o0) == r) &&
            (!(nth(1, o0) == r)) &&
            al_truthy(&({
                let s = nth(1, o0);
                let o3 = nth(3, out);
                let l3 = nth(3, out_lives);
                (
                    (head(o1) == 34) &&
                    (
                        (nth(1, o1) == s) &&
                        (
                            (nth(2, o1) == 3) &&
                            (
                                (head(o2) == 14) &&
                                (
                                    (nth(2, o2) == s) &&
                                    (
                                        (!(nth(1, o2) == s)) &&
                                        (
                                            (!(nth(1, o2) == r)) &&
                                            (
                                                (!(nth(1, o2) == 4)) &&
                                                (
                                                    (!(nth(1, o2) == 5)) &&
                                                    (
                                                        numberp(nth(3, o2)) &&
                                                        (
                                                            ((nth(3, o2) & 7) == 0) &&
                                                            ((head(o3) == 36) && ((nth(1, o3) == nth(1, o2)) && ((nth(2, o3) == 3) && ((l3 & 65536) == 0))))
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
            }))) {
            let d = nth(1, o2);
            let k = (nth(3, o2) >> 3);
            let l3 = nth(3, out_lives);
            let nlea = (if (k == 0) { vec![1, d, r] } else { vec![14, d, r, k] });
            let rev = vec![nlea, o1, o0, ins];
            let res = xa_be_x64_lv_prepend_rewritten(
                rev,
                l3,
                tail(tail(tail(tail(out)))),
                tail(tail(tail(tail(out_lives)))),
                lbl_to_bid,
                live_in_m,
                call_arity_m,
                ret_mask
            );
            vec![rem, nth(0, res), nth(1, res), nth(2, res)]
        } else {
            None
        }
    }
}

/// True when straight-line op `x` reads no hardware flags and touches no register in `r1-bit` (safe between `shl` pair).
// local
fn xa_be_x64_lv_shl_mid_ok_p(x: Val, r1_bit: Val) -> Val {
    let op = head(x);
    if al_truthy(&({
            match op {
                1 | 2 | 4 | 11 | 12 | 14 | 15 | 16 | 23 | 24 | 25 | 26 | 27 | 31 | 32 | 33 | 34 | 35 | 36 | 37 | 38 | 40 | 42 | 44 | 56 | 120 | 135 | 143 | 145 | 148 | 163 | 187 | 189 | 245 | 246 | 247 | 261 => {
                    true
                }
                _ => {
                    None
                }
            }
        })) {
        {
            let rw = xa_be_x64_lv_emg_rw_mask(x, 1);
            ((rw >= 0) && ((rw & r1_bit) == 0))
        }
    } else {
        None
    }
}

/// Scan up to `steps` non-flag-reading ops past `(34 r1 k)` for `(34 r2 k); (25/26/27 d s)` combining `r1` and `r2`.
// local
fn xa_be_x64_lv_shl_dist_scan(r1: Val, k: Val, r1_bit: Val, xs: Val, ls: Val, steps: Val, mid_rev: Val) -> Val {
    if (xs.is_none() || tail(xs).is_none()) {
        None
    } else {
        let x = head(xs);
        let x1 = head(tail(xs));
        let l1 = head(tail(ls));
        if ((head(x) == 34) &&
            (nth(2, x) == k) &&
            (!(nth(1, x) == r1)) &&
            (!(nth(1, x) == 4)) &&
            (!(nth(1, x) == 5)) &&
            al_truthy(&({
                match head(x1) {
                    25 | 26 | 27 => {
                        true
                    }
                    _ => {
                        None
                    }
                }
            })) &&
            al_truthy(&({
                let r2 = nth(1, x);
                let d = nth(1, x1);
                let s = nth(2, x1);
                (
                    (((d == r1) && (s == r2)) || ((d == r2) && (s == r1))) &&
                    (((l1 & 65536) == 0) && ((l1 & al_wrap((1 << (s & 63)))) == 0))
                )
            }))) {
            vec![cons(vec![34, nth(1, x1), k], cons(x1, mid_rev)), l1, tail(tail(xs)), tail(tail(ls))]
        } else if (steps <= 0) {
            None
        } else if al_truthy(&(xa_be_x64_lv_shl_mid_ok_p(x, r1_bit))) {
            xa_be_x64_lv_shl_dist_scan(r1, k, r1_bit, tail(xs), tail(ls), al_wrap((steps - 1)), cons(x, mid_rev))
        } else {
            None
        }
    }
}

/// Distribute `(shl r1 k) ... (shl r2 k); (or/and/xor d s)` into `... (or/and/xor d s); (shl d k)` when `s` and flags die,
/// cascading once on the newly produced `(shl d k)` so 4-way bit-packed trees collapse to a single trailing shift.
pub fn xa_be_x64_lv_fold_shl_dist(ins: Val, rem: Val, out: Val, out_lives: Val, lbl_to_bid: Val, live_in_m: Val, call_arity_m: Val, ret_mask: Val) -> Val {
    let r1 = nth(1, ins);
    let k = nth(2, ins);
    if ((!numberp(k)) || (k < 1) || (k > 63) || (r1 == 4) || (r1 == 5)) {
        None
    } else {
        let hit = xa_be_x64_lv_shl_dist_scan(r1, k, al_wrap((1 << (r1 & 63))), out, out_lives, 12, None);
        if hit.is_none() {
            None
        } else {
            let rev0 = nth(0, hit);
            let d1 = nth(1, head(rev0));
            let hit2 = xa_be_x64_lv_shl_dist_scan(d1, k, al_wrap((1 << (d1 & 63))), nth(2, hit), nth(3, hit), 12, None);
            let res = if hit2.is_none() {
                xa_be_x64_lv_prepend_rewritten(
                    rev0,
                    nth(1, hit),
                    nth(2, hit),
                    nth(3, hit),
                    lbl_to_bid,
                    live_in_m,
                    call_arity_m,
                    ret_mask
                )
            } else {
                xa_be_x64_lv_prepend_rewritten(
                    xa_append_fast(nth(0, hit2), tail(rev0)),
                    nth(1, hit2),
                    nth(2, hit2),
                    nth(3, hit2),
                    lbl_to_bid,
                    live_in_m,
                    call_arity_m,
                    ret_mask
                )
            };
            vec![rem, nth(0, res), nth(1, res), nth(2, res)]
        }
    }
}

/// Rewrite `mov r, s; <rmw r, ...>; <store(r)>` to operate in-place on dead `s`, eliminating the scratch copy.
pub fn xa_be_x64_lv_fold_mov_rmw_st(r: Val, s: Val, rem: Val, o0: Val, out: Val, out_lives: Val, lbl_to_bid: Val, live_in_m: Val, call_arity_m: Val, ret_mask: Val) -> Val {
    if (tail(out).is_none() || (r == s) || (r == 4) || (r == 5) || (s == 4) || (s == 5)) {
        None
    } else {
        let o0_op = head(o0);
        let o1 = nth(1, out);
        let l1 = nth(1, out_lives);
        let rmw_ok = if al_truthy(&({
                match o0_op {
                    11 | 12 | 23 | 24 | 25 | 26 | 27 | 31 | 32 | 33 | 34 | 35 | 36 | 37 => {
                        true
                    }
                    _ => {
                        None
                    }
                }
            })) {
            (
                (nth(1, o0) == r) &&
                (
                    (!(al_truthy(&({
                        match o0_op {
                            23 | 24 | 25 | 26 | 27 | 37 => {
                                true
                            }
                            _ => {
                                None
                            }
                        }
                    })))) ||
                    ((!(nth(2, o0) == s)) && (!(nth(2, o0) == r)))
                )
            )
        } else {
            None
        };
        let st_rw = if al_truthy(&(rmw_ok)) {
            {
                let op1 = head(o1);
                if (al_truthy(&({
                        match op1 {
                            3 | 39 | 136 | 144 => {
                                true
                            }
                            _ => {
                                None
                            }
                        }
                    })) &&
                    (nth(3, o1) == r) &&
                    (!(nth(1, o1) == r)) &&
                    (!(nth(1, o1) == s))) {
                    vec![op1, nth(1, o1), nth(2, o1), s]
                } else if (al_truthy(&({
                        match op1 {
                            41 | 43 | 45 | 188 | 248 => {
                                true
                            }
                            _ => {
                                None
                            }
                        }
                    })) &&
                    (nth(3, o1) == r) &&
                    (!(nth(1, o1) == r)) &&
                    (!(nth(2, o1) == r)) &&
                    (!(nth(1, o1) == s)) &&
                    (!(nth(2, o1) == s))) {
                    let t4 = tail(tail(tail(tail(o1))));
                    if pairp(t4) {
                        vec![op1, nth(1, o1), nth(2, o1), s, head(t4)]
                    } else {
                        vec![op1, nth(1, o1), nth(2, o1), s]
                    }
                } else {
                    None
                }
            }
        } else {
            None
        };
        if ((!st_rw.is_none()) &&
            ((l1 & al_wrap((1 << (r & 63)))) == 0) &&
            ((l1 & al_wrap((1 << (s & 63)))) == 0)) {
            let no0 = cons(o0_op, cons(s, tail(tail(o0))));
            let res = xa_be_x64_lv_prepend_rewritten(
                vec![st_rw, no0],
                l1,
                tail(tail(out)),
                tail(tail(out_lives)),
                lbl_to_bid,
                live_in_m,
                call_arity_m,
                ret_mask
            );
            vec![rem, nth(0, res), nth(1, res), nth(2, res)]
        } else {
            None
        }
    }
}

/// Extra `setcc; movzx` folds: drop redundant `and r, 1` / `mov d, r; and d, 1`, and fuse spilled `mov [rbp+off], r; test r, r; jcc`.
pub fn xa_be_x64_lv_rw_setcc_extra(ins: Val, rem: Val, o0: Val, out: Val, out_lives: Val, lbl_to_bid: Val, live_in_m: Val, call_arity_m: Val, ret_mask: Val) -> Val {
    let r = nth(2, ins);
    if (pairp(tail(out)) &&
        al_truthy(&({
            let o1 = nth(1, out);
            let l1 = nth(1, out_lives);
            ((head(o1) == 31) && ((nth(1, o1) == r) && ((nth(2, o1) == 1) && ((l1 & 65536) == 0))))
        }))) {
        let l1 = nth(1, out_lives);
        let lzx = xa_be_x64_lv_step(o0, l1, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
        let nlive = ((l1 & (131071 ^ al_wrap((1 << (r & 63))))) | 65536);
        vec![rem, nlive, cons(ins, cons(o0, tail(tail(out)))), cons(lzx, cons(l1, tail(tail(out_lives))))]
    } else if (pairp(tail(out)) &&
        pairp(tail(tail(out))) &&
        al_truthy(&({
            let o1 = nth(1, out);
            let o2 = nth(2, out);
            let l2 = nth(2, out_lives);
            (
                (head(o1) == 1) &&
                (
                    (nth(2, o1) == r) &&
                    ((head(o2) == 31) && ((nth(1, o2) == nth(1, o1)) && ((nth(2, o2) == 1) && ((l2 & 65536) == 0))))
                )
            )
        }))) {
        let o1 = nth(1, out);
        let l2 = nth(2, out_lives);
        let lmv = xa_be_x64_lv_step(o1, l2, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
        let lzx = xa_be_x64_lv_step(o0, lmv, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
        let nlive = ((lmv & (131071 ^ al_wrap((1 << (r & 63))))) | 65536);
        vec![
            rem,
            nlive,
            cons(ins, cons(o0, cons(o1, tail(tail(tail(out)))))),
            cons(lzx, cons(lmv, cons(l2, tail(tail(tail(out_lives))))))
        ]
    } else if (pairp(tail(out)) &&
        pairp(tail(tail(out))) &&
        pairp(tail(tail(tail(out)))) &&
        al_truthy(&({
            let o1 = nth(1, out);
            let o2 = nth(2, out);
            let o3 = nth(3, out);
            let l3 = nth(3, out_lives);
            if (head(o1) == 3) {
                if (nth(1, o1) == 5) {
                    if (nth(3, o1) == r) {
                        if (((head(o2) == 28) && (nth(1, o2) == r) && (nth(2, o2) == r)) ||
                                ((head(o2) == 10) && (nth(1, o2) == r) && (nth(2, o2) == 0))) {
                            if ((head(o3) == 5) || (head(o3) == 6)) {
                                if ((nth(1, o3) == "e") || (nth(1, o3) == "ne")) {
                                    if al_truthy(&((if (nth(1, o3) == "ne") { true } else { xa_be_x64_invertible_cc_p(nth(1, ins)) }))) {
                                        if ((l3 & 65536) == 0) {
                                            xa_be_x64_lv_tgt_fl_dead_p(nth(2, o3), lbl_to_bid, live_in_m)
                                        } else {
                                            None
                                        }
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        }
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
        let o1 = nth(1, out);
        let o3 = nth(3, out);
        let l3 = nth(3, out_lives);
        let eff_cc = (if (nth(1, o3) == "e") { xa_be_x64_invert_cc(nth(1, ins)) } else { nth(1, ins) });
        let njcc = vec![head(o3), eff_cc, nth(2, o3)];
        let lj = xa_be_x64_lv_step(njcc, l3, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
        let lst = xa_be_x64_lv_step(o1, lj, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
        let lzx = xa_be_x64_lv_step(o0, lst, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
        let nlive = ((lst & (131071 ^ al_wrap((1 << (r & 63))))) | 65536);
        vec![
            rem,
            nlive,
            cons(ins, cons(o0, cons(o1, cons(njcc, tail(tail(tail(tail(out)))))))),
            cons(lzx, cons(lst, cons(lj, cons(l3, tail(tail(tail(tail(out_lives))))))))
        ]
    } else {
        None
    }
}

/// Scan up to `steps` straight-line ops after `(3 5 off src)` for its matching block-local load `(2 dst 5 off)`.
// local
fn xa_be_x64_lv_pls_find(xs: Val, ls: Val, off: Val, steps: Val, rw_acc: Val, mid_rev: Val) -> Val {
    if (xs.is_none() || (steps <= 0)) {
        None
    } else {
        let x = head(xs);
        let lx = head(ls);
        if ((head(x) == 2) &&
            (nth(2, x) == 5) &&
            (nth(3, x) == off) &&
            (!(nth(1, x) == 4)) &&
            (!(nth(1, x) == 5))) {
            vec![nth(1, x), mid_rev, lx, tail(xs), tail(ls), rw_acc]
        } else {
            let rw = xa_be_x64_lv_emg_rw_mask(x, off);
            if (rw < 0) {
                None
            } else {
                xa_be_x64_lv_pls_find(tail(xs), tail(ls), off, al_wrap((steps - 1)), (rw_acc | rw), cons(x, mid_rev))
            }
        }
    }
}

/// Promote a strictly block-local 1-to-1 raw stack slot `(3 5 off src) <0..16 ops> (2 dst 5 off)` into a free
/// caller-saved GPR (or directly reuse untouched `src`/`dst`), deleting both stack store and stack load.
// local
fn xa_be_x64_lv_prom_local_slot(ins: Val, out: Val, out_lives: Val, local_slot_m: Val, lbl_to_bid: Val, live_in_m: Val, call_arity_m: Val, ret_mask: Val) -> Val {
    let off = nth(2, ins);
    let src = nth(3, ins);
    if (local_slot_m.is_none() ||
        (!(nth(1, ins) == 5)) ||
        (src == 4) ||
        (src == 5) ||
        (!local_slot_m.contains_key(off))) {
        None
    } else {
        let hit = xa_be_x64_lv_pls_find(out, out_lives, off, 16, 0, None);
        if hit.is_none() {
            None
        } else {
            let dst = nth(0, hit);
            let mid_rev = nth(1, hit);
            let l_ld = nth(2, hit);
            let tail_o = nth(3, hit);
            let tail_l = nth(4, hit);
            let rw_all = nth(5, hit);
            let f = (if ((!(src == 11)) && ((rw_all & al_wrap((1 << (src & 63)))) == 0)) { src } else { (if (al_truthy(&(xa_be_x64_lv_caller_gpr_p(dst))) && ((rw_all & al_wrap((1 << (dst & 63)))) == 0)) { dst } else { xa_be_x64_lv_pick_free_sc(-1, (l_ld | rw_all), vec![10, 8, 9, 7, 6, 2, 1, 0]) }) });
            if (f < 0) {
                None
            } else {
                let w0 = (if (dst == f) { mid_rev } else { cons(vec![1, dst, f], mid_rev) });
                let w1 = (if (f == src) { w0 } else { xa_append_fast(w0, vec![vec![1, f, src]]) });
                xa_be_x64_lv_prepend_rewritten(
                    w1,
                    l_ld,
                    tail_o,
                    tail_l,
                    lbl_to_bid,
                    live_in_m,
                    call_arity_m,
                    ret_mask
                )
            }
        }
    }
}

/// Scan IR for forward `(140 cc r); (141 r); [(3 5 off r);] (5/6 jcc L_tgt)` where `L_tgt` is a forward no-fallthrough
/// single-predecessor block (`pos[L_tgt] > pos[jcc]`, `jcnt == 1`), regardless of `cold-first`.
// local
fn xa_be_x64_ssc_scan(xs: Val, idx: Val, prev_nf: Val, pos_m: Val, nf_m: Val, jcnt_m: Val, bad_m: Val, cand_m: Val) -> Val {
    if xs.is_none() {
        vec![pos_m, nf_m, jcnt_m, bad_m, cand_m]
    } else {
        let ins = head(xs);
        let op = head(ins);
        let r1 = tail(xs);
        if ((op == 60) || (op == 46)) {
            None
        } else if (op == 0) {
            let lbl = head(tail(ins));
            xa_be_x64_ssc_scan(r1, al_wrap((idx + 1)), None, map_put(pos_m, lbl, idx), (if al_truthy(&(prev_nf)) { map_put(nf_m, lbl, true) } else { nf_m }), jcnt_m, bad_m, cand_m)
        } else if ((op == 5) || (op == 6)) {
            let tgt = nth(2, ins);
            xa_be_x64_ssc_scan(r1, al_wrap((idx + 1)), None, pos_m, nf_m, map_put(jcnt_m, tgt, al_wrap(((if jcnt_m.contains_key(tgt) { jcnt_m.get(tgt) } else { 0 }) + 1))), bad_m, cand_m)
        } else if (op == 7) {
            let tgt = head(tail(ins));
            xa_be_x64_ssc_scan(r1, al_wrap((idx + 1)), true, pos_m, nf_m, map_put(jcnt_m, tgt, al_wrap(((if jcnt_m.contains_key(tgt) { jcnt_m.get(tgt) } else { 0 }) + 1))), bad_m, cand_m)
        } else if ((op == 8) || (op == 9) || (op == 17) || (op == 47)) {
            xa_be_x64_ssc_scan(r1, al_wrap((idx + 1)), (op == 8), pos_m, nf_m, jcnt_m, map_put(bad_m, head(tail(ins)), true), cand_m)
        } else if ((op == 15) || (op == 16)) {
            xa_be_x64_ssc_scan(r1, al_wrap((idx + 1)), None, pos_m, nf_m, jcnt_m, map_put(bad_m, nth(2, ins), true), cand_m)
        } else if ((op == 140) &&
            pairp(r1) &&
            (head(head(r1)) == 141) &&
            (nth(1, head(r1)) == nth(2, ins)) &&
            (!(nth(2, ins) == 4)) &&
            (!(nth(2, ins) == 5)) &&
            pairp(tail(r1))) {
            let cc = nth(1, ins);
            let r = nth(2, ins);
            let r2 = tail(r1);
            let x2 = head(r2);
            let sp_p = ((head(x2) == 3) && ((nth(1, x2) == 5) && ((nth(3, x2) == r) && pairp(tail(r2)))));
            let jins = (if al_truthy(&(sp_p)) { head(tail(r2)) } else { x2 });
            let jop = head(jins);
            if (((jop == 5) || (jop == 6)) &&
                al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(2, jins)))) &&
                ((nth(1, jins) == cc) ||
                    (al_truthy(&(xa_be_x64_invertible_cc_p(cc))) && (nth(1, jins) == xa_be_x64_invert_cc(cc))))) {
                let tgt = nth(2, jins);
                let tk = (if (nth(1, jins) == cc) { 1 } else { 0 });
                let ft = al_wrap((1 - tk));
                let ent = vec![r, ft, tk, (if al_truthy(&(sp_p)) { nth(2, x2) } else { None }), None, idx];
                xa_be_x64_ssc_scan(r1, al_wrap((idx + 1)), None, pos_m, nf_m, jcnt_m, bad_m, map_put(cand_m, tgt, ent))
            } else {
                xa_be_x64_ssc_scan(r1, al_wrap((idx + 1)), None, pos_m, nf_m, jcnt_m, bad_m, cand_m)
            }
        } else {
            xa_be_x64_ssc_scan(r1, al_wrap((idx + 1)), (op == 21), pos_m, nf_m, jcnt_m, bad_m, cand_m)
        }
    }
}

/// Keep only forward targets (`pos[lbl] > jcc-idx`) with `jcnt == 1`, no fallthrough, and not in `bad-m`.
// local
fn xa_be_x64_ssc_keep(ks: Val, pos_m: Val, nf_m: Val, jcnt_m: Val, bad_m: Val, cand_m: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let lbl = head(ks);
        let ent = cand_m.get(lbl);
        xa_be_x64_ssc_keep(tail(ks), pos_m, nf_m, jcnt_m, bad_m, cand_m, if (nf_m.contains_key(lbl) &&
                pos_m.contains_key(lbl) &&
                (pos_m.get(lbl) > nth(5, ent)) &&
                (jcnt_m.get(lbl) == 1) &&
                (!bad_m.contains_key(lbl))) {
            map_put(acc, lbl, ent)
        } else {
            acc
        })
    }
}

/// Fail-closed forward check proving GPR `r` is dead along `xs` (using precomputed `live-in-m` at branch/label boundaries).
// local
fn xa_be_x64_ssc_dead_after(xs: Val, r: Val, rbit: Val, lbl_to_bid: Val, live_in_m: Val, lim: Val) -> Val {
    if (xs.is_none() || (lim <= 0)) {
        None
    } else {
        let x = head(xs);
        let op = head(x);
        if (op == 0) {
            let tin = xa_be_x64_lv_tgt_in(head(tail(x)), lbl_to_bid, live_in_m);
            if (tin >= 0) {
                ((tin & rbit) == 0)
            } else {
                xa_be_x64_ssc_dead_after(tail(xs), r, rbit, lbl_to_bid, live_in_m, al_wrap((lim - 1)))
            }
        } else if ((op == 5) || (op == 6)) {
            let tin = xa_be_x64_lv_tgt_in(nth(2, x), lbl_to_bid, live_in_m);
            if ((tin >= 0) && ((tin & rbit) == 0)) {
                xa_be_x64_ssc_dead_after(tail(xs), r, rbit, lbl_to_bid, live_in_m, al_wrap((lim - 1)))
            } else {
                None
            }
        } else if (op == 7) {
            let tin = xa_be_x64_lv_tgt_in(head(tail(x)), lbl_to_bid, live_in_m);
            ((tin >= 0) && ((tin & rbit) == 0))
        } else if al_truthy(&(xa_be_x64_lv_ovw_no_read_p(x, r))) {
            true
        } else if ((op == 9) &&
            (r == 11) &&
            (!(nth(1, x) == "rt_tail_guard")) &&
            (!(nth(1, x) == "rt_tail_guard_chk"))) {
            true
        } else {
            let rw = xa_be_x64_lv_emg_rw_mask(x, 1);
            if ((rw >= 0) && ((rw & rbit) == 0)) {
                xa_be_x64_ssc_dead_after(tail(xs), r, rbit, lbl_to_bid, live_in_m, al_wrap((lim - 1)))
            } else {
                None
            }
        }
    }
}

/// Rewrite `setcc; movzx; [store;] jcc L_tgt` -> `jcc L_tgt; mov r, ft; [store]` (or `movq $ft, [rbp+off]` when
/// `r` is proved dead) and prepend `mov r, tk; [store]` (or `movq $tk, [rbp+off]`) at `L_tgt`, widening short
/// branches (6 -> 5, 8 -> 7) across the rewritten function so added bytes stay within rel32 range.
// local
fn xa_be_x64_ssc_rw(xs: Val, keep_m: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        let op = head(ins);
        let r1 = tail(xs);
        if (op == 6) {
            xa_be_x64_ssc_rw(r1, keep_m, cons(vec![5, nth(1, ins), nth(2, ins)], acc))
        } else if (op == 8) {
            xa_be_x64_ssc_rw(r1, keep_m, cons(vec![7, head(tail(ins))], acc))
        } else if ((op == 0) && keep_m.contains_key(head(tail(ins)))) {
            let ent = keep_m.get(head(tail(ins)));
            let r = nth(0, ent);
            let tk = nth(2, ent);
            let off = nth(3, ent);
            let dead_r = nth(4, ent);
            if ((!off.is_none()) && al_truthy(&(dead_r))) {
                xa_be_x64_ssc_rw(r1, keep_m, cons(vec![142, 5, off, tk], cons(ins, acc)))
            } else if (!off.is_none()) {
                xa_be_x64_ssc_rw(r1, keep_m, cons(vec![3, 5, off, r], cons(vec![4, r, tk], cons(ins, acc))))
            } else {
                xa_be_x64_ssc_rw(r1, keep_m, cons(vec![4, r, tk], cons(ins, acc)))
            }
        } else if ((op == 140) &&
            pairp(r1) &&
            (head(head(r1)) == 141) &&
            (nth(1, head(r1)) == nth(2, ins)) &&
            pairp(tail(r1))) {
            let r = nth(2, ins);
            let r2 = tail(r1);
            let x2 = head(r2);
            let sp_p = ((head(x2) == 3) && ((nth(1, x2) == 5) && ((nth(3, x2) == r) && pairp(tail(r2)))));
            let jins0 = (if al_truthy(&(sp_p)) { head(tail(r2)) } else { x2 });
            let jins = (if (head(jins0) == 6) { vec![5, nth(1, jins0), nth(2, jins0)] } else { jins0 });
            let after = (if al_truthy(&(sp_p)) { tail(tail(r2)) } else { tail(r2) });
            let ent = (if ((head(jins0) == 5) || (head(jins0) == 6)) { keep_m.get(nth(2, jins0)) } else { None });
            if ((!ent.is_none()) &&
                (nth(0, ent) == r) &&
                (nth(3, ent) == (if al_truthy(&(sp_p)) { nth(2, x2) } else { None }))) {
                let ft = nth(1, ent);
                let off = nth(3, ent);
                let dead_r = nth(4, ent);
                if ((!off.is_none()) && al_truthy(&(dead_r))) {
                    xa_be_x64_ssc_rw(after, keep_m, cons(vec![142, 5, off, ft], cons(jins, acc)))
                } else if (!off.is_none()) {
                    xa_be_x64_ssc_rw(after, keep_m, cons(vec![3, 5, off, r], cons(vec![4, r, ft], cons(jins, acc))))
                } else {
                    xa_be_x64_ssc_rw(after, keep_m, cons(vec![4, r, ft], cons(jins, acc)))
                }
            } else {
                xa_be_x64_ssc_rw(r1, keep_m, cons(ins, acc))
            }
        } else {
            xa_be_x64_ssc_rw(r1, keep_m, cons(ins, acc))
        }
    }
}

/// Annotate each spilled `keep-m` entry with whether `r` is proved dead after `jcc` on both fallthrough and `L_tgt`.
// local
fn xa_be_x64_ssc_annotate(xs: Val, km: Val, lbl_to_bid: Val, live_in_m: Val) -> Val {
    if xs.is_none() {
        km
    } else {
        let ins = head(xs);
        let op = head(ins);
        let r1 = tail(xs);
        if ((op == 140) &&
            pairp(r1) &&
            (head(head(r1)) == 141) &&
            (nth(1, head(r1)) == nth(2, ins)) &&
            pairp(tail(r1))) {
            let r = nth(2, ins);
            let r2 = tail(r1);
            let x2 = head(r2);
            let sp_p = ((head(x2) == 3) && ((nth(1, x2) == 5) && ((nth(3, x2) == r) && pairp(tail(r2)))));
            let jins = (if al_truthy(&(sp_p)) { head(tail(r2)) } else { x2 });
            let after = (if al_truthy(&(sp_p)) { tail(tail(r2)) } else { tail(r2) });
            let tgt = (if ((head(jins) == 5) || (head(jins) == 6)) { nth(2, jins) } else { None });
            let ent = (if tgt.is_none() { None } else { km.get(tgt) });
            if (al_truthy(&(sp_p)) && (!ent.is_none()) && (nth(0, ent) == r) && (nth(3, ent) == nth(2, x2))) {
                let rbit = al_wrap((1 << (r & 63)));
                let tin = xa_be_x64_lv_tgt_in(tgt, lbl_to_bid, live_in_m);
                let dr = if (tin >= 0) {
                    if ((tin & rbit) == 0) {
                        xa_be_x64_ssc_dead_after(after, r, rbit, lbl_to_bid, live_in_m, 24)
                    } else {
                        None
                    }
                } else {
                    None
                };
                xa_be_x64_ssc_annotate(after, map_put(km, tgt, vec![nth(0, ent), nth(1, ent), nth(2, ent), nth(3, ent), dr, nth(5, ent)]), lbl_to_bid, live_in_m)
            } else {
                xa_be_x64_ssc_annotate(r1, km, lbl_to_bid, live_in_m)
            }
        } else {
            xa_be_x64_ssc_annotate(r1, km, lbl_to_bid, live_in_m)
        }
    }
}

/// Sink `setcc; movzx; [mov [rbp+off], r;] jcc L_tgt` into `jcc L_tgt; mov r, 0/1` (or `movq $0/1, [rbp+off]`
/// when `r` is proved dead) + target counterpart, enabling `cmp + jcc` macro-fusion on the hot path.
pub fn xa_be_x64_lv_sink_setcc_cold(ir_list: Val, cold_first: Val, lbl_to_bid: Val, live_in_m: Val) -> Val {
    if ir_list.is_none() {
        ir_list
    } else {
        let sc = xa_be_x64_ssc_scan(ir_list, 0, None, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new());
        if (sc.is_none() || (sc[4].len() == 0)) {
            ir_list
        } else {
            let km0 = xa_be_x64_ssc_keep(map_keys(sc[4]), sc[0], sc[1], sc[2], sc[3], sc[4], HashMap::new());
            if (km0.len() == 0) {
                ir_list
            } else {
                xa_be_x64_ssc_rw(ir_list, if (lbl_to_bid.is_none() || live_in_m.is_none()) {
                    km0
                } else {
                    xa_be_x64_ssc_annotate(ir_list, km0, lbl_to_bid, live_in_m)
                }, None)
            }
        }
    }
}

/// Scan up to `steps` non-flag-reading ops past a zeroed reg `r` (`mov r, 0` / `xor r, r`) for `(28 r r); (5 "e"/"ne" L)`
/// when `r` is unmodified in between and flags die after the branch. Returns `(list rev-mid post-live tail-out tail-lives)`.
// local
fn xa_be_x64_lv_ztest_ok_p(x: Val, r_bit: Val) -> Val {
    if al_truthy(&({
            match head(x) {
                1 | 2 | 3 | 4 | 11 | 12 | 14 | 27 | 34 | 35 | 36 => {
                    true
                }
                _ => {
                    None
                }
            }
        })) {
        {
            let rw = xa_be_x64_lv_emg_rw_mask(x, 1);
            ((rw >= 0) && ((rw & r_bit) == 0))
        }
    } else {
        None
    }
}

// local
fn xa_be_x64_lv_ztest_scan(r: Val, r_bit: Val, xs: Val, ls: Val, steps: i64, mid_rev: Val, lbl_to_bid: Val, live_in_m: Val) -> Val {
    if (xs.is_none() || tail(xs).is_none()) {
        None
    } else {
        let x = head(xs);
        let x1 = head(tail(xs));
        let l1 = head(tail(ls));
        if ((head(x) == 28) &&
            (nth(1, x) == r) &&
            (nth(2, x) == r) &&
            ((head(x1) == 5) || (head(x1) == 6)) &&
            ((nth(1, x1) == "ne") ||
                ((nth(1, x1) == "e") &&
                    al_truthy(&(xa_be_x64_lv_tgt_fl_dead_p(nth(2, x1), lbl_to_bid, live_in_m))))) &&
            ((l1 & 65536) == 0)) {
            vec![
                (if (nth(1, x1) == "ne") { mid_rev } else { cons(vec![7, nth(2, x1)], mid_rev) }),
                l1,
                tail(tail(xs)),
                tail(tail(ls))
            ]
        } else if (steps <= 0) {
            None
        } else if al_truthy(&(xa_be_x64_lv_ztest_ok_p(x, r_bit))) {
            xa_be_x64_lv_ztest_scan(r, r_bit, tail(xs), tail(ls), al_wrap((steps - 1)), cons(x, mid_rev), lbl_to_bid, live_in_m)
        } else {
            None
        }
    }
}

// local
fn xa_be_x64_lv_fold_zero_test(ins: Val, rem: Val, out: Val, out_lives: Val, lbl_to_bid: Val, live_in_m: Val, call_arity_m: Val, ret_mask: Val) -> Val {
    let r = nth(1, ins);
    if ((r == 4) || (r == 5)) {
        None
    } else {
        let hit = xa_be_x64_lv_ztest_scan(r, al_wrap((1 << (r & 63))), out, out_lives, 6, None, lbl_to_bid, live_in_m);
        if hit.is_none() {
            None
        } else {
            let res = xa_be_x64_lv_prepend_rewritten(
                nth(0, hit),
                nth(1, hit),
                nth(2, hit),
                nth(3, hit),
                lbl_to_bid,
                live_in_m,
                call_arity_m,
                ret_mask
            );
            let nlive = nth(0, res);
            let nout = nth(1, res);
            let nlives = nth(2, res);
            let r_live = (!((nlive & al_wrap((1 << (r & 63)))) == 0));
            let drop_ok = ((!al_truthy(&(r_live))) && ((head(ins) == 4) || ((nlive & 65536) == 0)));
            if (!al_truthy(&(drop_ok))) {
                let nl2 = xa_be_x64_lv_step(ins, nlive, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
                vec![rem, nl2, cons(ins, nout), cons(nlive, nlives)]
            } else {
                vec![rem, nlive, nout, nlives]
            }
        }
    }
}

/// Dispatch extra per-opcode backward liveness folds (emergency-scratch elimination, block-local raw slot promotion,
/// imm ALU/store, zero-reg test-branch fold, narrow unscaling, distributive `shl`, and dead `movsx` before narrow store).
pub fn xa_be_x64_lv_rw_extra(ins: Val, op: Val, rem: Val, o0: Val, o0_op: Val, l0: Val, out: Val, out_lives: Val, lbl_to_bid: Val, live_in_m: Val, call_arity_m: Val, ret_mask: Val, local_slot_m: Val) -> Val {
    match op {
        3 => {
            let e = xa_be_x64_lv_elim_emg_sc(ins, out, out_lives, local_slot_m, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
            if (!e.is_none()) {
                vec![rem, nth(0, e), nth(1, e), nth(2, e)]
            } else {
                let p = xa_be_x64_lv_prom_local_slot(ins, out, out_lives, local_slot_m, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
                if p.is_none() {
                    None
                } else {
                    vec![rem, nth(0, p), nth(1, p), nth(2, p)]
                }
            }
        }
        1 => {
            xa_be_x64_lv_fold_bt_mask(ins, rem, out, out_lives, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
        }
        4 => {
            let zt = if (nth(2, ins) == 0) {
                xa_be_x64_lv_fold_zero_test(ins, rem, out, out_lives, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
            } else {
                None
            };
            if (!zt.is_none()) {
                zt
            } else {
                let cb = xa_be_x64_lv_fold_cmov_bool(ins, rem, out, out_lives, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
                if (!cb.is_none()) {
                    cb
                } else {
                    xa_be_x64_lv_fold_imm_alu(ins, rem, o0, l0, out, out_lives, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
                }
            }
        }
        27 | 163 => {
            if (nth(1, ins) == nth(2, ins)) {
                xa_be_x64_lv_fold_zero_test(ins, rem, out, out_lives, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
            } else {
                None
            }
        }
        38 | 40 | 42 | 120 | 135 | 245 | 246 | 247 | 261 => {
            xa_be_x64_lv_unscale_narrow(ins, rem, out, out_lives, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
        }
        34 => {
            xa_be_x64_lv_fold_shl_dist(ins, rem, out, out_lives, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
        }
        145 => {
            xa_be_x64_lv_fold_sext_store(ins, rem, o0, l0, out, out_lives, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
        }
        _ => {
            None
        }
    }
}

/// Scan function `xs` once: returns nil if indirect `jmp-r` (60) exists, else `(cons t slot-ok-p)` where `slot-ok-p`
/// proves every frame access is an aligned 8-byte `(2/3/142)` slot access with zero `rbp`/`rsp` escapes.
pub fn xa_be_x64_lr_fn_ok(xs: Val, gc_lo: Val, safe_min: Val, slot_ok: Val) -> Val {
    if xs.is_none() {
        cons(true, slot_ok)
    } else {
        let ins = head(xs);
        let op = head(ins);
        let r1 = tail(xs);
        if (op == 60) {
            None
        } else if (!al_truthy(&(slot_ok))) {
            xa_be_x64_lr_fn_ok(r1, gc_lo, safe_min, None)
        } else if (((op == 2) || (op == 3) || (op == 142)) &&
            ((if (op == 2) { nth(2, ins) } else { nth(1, ins) }) == 5) &&
            ((op == 142) ||
                al_truthy(&(xa_be_x64_lr_gpr_p((if (op == 2) { nth(1, ins) } else { nth(3, ins) })))))) {
            let off = (if (op == 2) { nth(3, ins) } else { nth(2, ins) });
            xa_be_x64_lr_fn_ok(r1, gc_lo, safe_min, (((off & 7) == 0) && ((off >= gc_lo) || (off >= safe_min))))
        } else if al_truthy(&({
            match op {
                0 | 5 | 6 | 7 | 8 | 9 | 20 | 21 | 46 | 47 | 48 | 49 | 50 | 51 | 52 | 53 | 68 | 75 | 82 | 83 | 85 | 86 | 87 | 88 | 89 | 90 | 91 | 94 | 99 | 100 | 101 | 102 | 103 | 104 | 105 | 108 | 109 | 110 | 112 | 113 | 116 | 117 | 118 | 119 | 123 | 124 | 125 | 129 | 130 | 131 | 133 | 150 | 152 | 153 | 154 | 155 | 156 | 157 | 158 | 159 | 160 | 161 | 162 | 164 | 165 | 166 | 167 | 168 | 169 | 170 | 172 | 173 | 174 | 175 | 176 | 179 | 180 | 181 | 184 | 185 | 186 | 191 | 192 | 193 | 194 | 195 | 198 | 199 | 200 | 201 | 202 | 203 | 204 | 205 | 206 | 208 | 209 | 212 | 213 | 214 | 215 | 216 | 217 | 218 | 219 | 220 | 221 | 222 | 223 | 224 | 225 | 226 | 227 | 228 | 229 | 230 | 231 | 232 | 233 | 234 | 237 | 239 | 240 | 241 | 242 | 249 | 250 | 251 | 252 | 253 | 254 | 255 | 256 | 257 | 258 | 262 | 264 | 265 => {
                    None
                }
                54 | 55 | 243 | 244 => {
                    true
                }
                1 => {
                    (
                        (!(ins == vec![1, 5, 4])) &&
                        (
                            (!(ins == vec![1, 4, 5])) &&
                            (!(al_truthy(&(xa_be_x64_lr_gpr_p(nth(1, ins)))) && al_truthy(&(xa_be_x64_lr_gpr_p(nth(2, ins))))))
                        )
                    )
                }
                14 => {
                    (!((al_truthy(&(xa_be_x64_lr_gpr_p(nth(1, ins)))) && al_truthy(&(xa_be_x64_lr_gpr_p(nth(2, ins))))) ||
                        (((ins == vec![14, 11, 4, 8]) || (ins == vec![14, 11, 5, 16])) &&
                            pairp(r1) &&
                            (head(r1) == vec![71, 224, 11])) ||
                        ((ins == vec![14, 9, 5, 16]) && pairp(r1) && (head(r1) == vec![71, 224, 9])) ||
                        (al_truthy(&(xa_be_x64_lr_gpr_p(nth(1, ins)))) &&
                            (nth(2, ins) == 5) &&
                            (nth(3, ins) >= gc_lo) &&
                            pairp(r1) &&
                            ((head(head(r1)) == 9) ||
                                ((head(r1) == vec![163, 11, 11]) &&
                                    pairp(tail(r1)) &&
                                    (head(tail(r1)) == vec![71, 224, 11]) &&
                                    pairp(tail(tail(r1))) &&
                                    (head(nth(2, r1)) == 9))))))
                }
                18 => {
                    ((nth(1, ins) == 4) || ((nth(1, ins) == 5) && (!(pairp(r1) && (head(r1) == vec![1, 5, 4])))))
                }
                11 | 12 => {
                    (nth(1, ins) == 5)
                }
                19 => {
                    (nth(1, ins) == 4)
                }
                22 => {
                    (
                        (!(ins == vec![22, 4, 11])) &&
                        (
                            (!(ins == vec![22, 9, 4])) &&
                            (!(al_truthy(&(xa_be_x64_lr_gpr_p(nth(1, ins)))) && al_truthy(&(xa_be_x64_lr_gpr_p(nth(2, ins))))))
                        )
                    )
                }
                4 | 10 | 13 | 15 | 16 | 31 | 32 | 33 | 34 | 35 | 36 | 57 | 58 | 59 | 61 | 62 | 63 | 64 | 65 | 66 | 67 | 70 | 80 | 84 | 93 | 96 | 98 | 107 | 115 | 122 | 128 | 132 | 137 | 138 | 141 | 142 | 151 | 177 | 178 | 183 | 207 | 235 | 236 | 238 | 260 => {
                    (!(al_truthy(&(xa_be_x64_lr_gpr_p(nth(1, ins))))))
                }
                17 | 71 | 79 | 81 | 92 | 95 | 97 | 106 | 111 | 114 | 121 | 126 | 127 | 134 | 140 | 171 | 259 => {
                    (!(al_truthy(&(xa_be_x64_lr_gpr_p(nth(2, ins))))))
                }
                2 | 23 | 24 | 25 | 26 | 27 | 28 | 29 | 30 | 37 | 38 | 56 | 69 | 77 | 78 | 135 | 139 | 143 | 163 | 189 | 211 | 245 | 261 => {
                    (!(al_truthy(&(xa_be_x64_lr_gpr_p(nth(1, ins)))) && al_truthy(&(xa_be_x64_lr_gpr_p(nth(2, ins))))))
                }
                3 | 39 | 72 | 73 | 74 | 136 | 144 => {
                    (!(al_truthy(&(xa_be_x64_lr_gpr_p(nth(1, ins)))) && al_truthy(&(xa_be_x64_lr_gpr_p(nth(3, ins))))))
                }
                76 | 145 | 196 | 197 | 210 => {
                    (!(al_truthy(&(xa_be_x64_lr_gpr_p(nth(2, ins)))) && al_truthy(&(xa_be_x64_lr_gpr_p(nth(3, ins))))))
                }
                40 | 41 | 42 | 43 | 44 | 45 | 120 | 148 | 187 | 188 | 190 | 246 | 247 | 248 => {
                    (!(al_truthy(&(xa_be_x64_lr_gpr_p(nth(1, ins)))) &&
                        al_truthy(&(xa_be_x64_lr_gpr_p(nth(2, ins)))) &&
                        al_truthy(&(xa_be_x64_lr_gpr_p(nth(3, ins))))))
                }
                _ => {
                    true
                }
            }
        })) {
            xa_be_x64_lr_fn_ok(r1, gc_lo, safe_min, None)
        } else {
            xa_be_x64_lr_fn_ok(r1, gc_lo, safe_min, slot_ok)
        }
    }
}

/// True when raw frame slot `[rbp+off]` is never loaded (`op 2`) outside single-block loop `(0 lh)..(5/6 "l" lh)`.
pub fn xa_be_x64_st_slot_out_ok(xs: Val, lh: Val, off: Val, st: i64) -> Val {
    if xs.is_none() {
        (st == 2)
    } else {
        let ins = head(xs);
        let op = head(ins);
        if ((op == 0) && (nth(1, ins) == lh)) {
            if (st == 0) {
                xa_be_x64_st_slot_out_ok(tail(xs), lh, off, 1)
            } else {
                None
            }
        } else if ((st == 1) && ((op == 5) || (op == 6)) && (nth(1, ins) == "l") && (nth(2, ins) == lh)) {
            xa_be_x64_st_slot_out_ok(tail(xs), lh, off, 2)
        } else if ((!(st == 1)) && (op == 2) && (nth(2, ins) == 5) && (nth(3, ins) == off)) {
            None
        } else {
            xa_be_x64_st_slot_out_ok(tail(xs), lh, off, st)
        }
    }
}

/// True when GPR `r` is neither `rsp` (4) nor `rbp` (5).
// local
fn xa_be_x64_lr_gpr_p(r: Val) -> Val {
    ((!(r == 4)) && (!(r == 5)))
}

/// Classify one straight-line loop-header prefix instruction into `(list rmask wmask wflags rslot wslot sink-ok)`, or nil.
// local
fn xa_be_x64_lr_ins_info(ins: Val, gc_lo: Val, safe_min: Val, init_bad: Val, slot_ok: Val) -> Val {
    let op = head(ins);
    match op {
        1 | 14 => {
            let d = nth(1, ins);
            let s = nth(2, ins);
            if (al_truthy(&(xa_be_x64_lr_gpr_p(d))) && al_truthy(&(xa_be_x64_lr_gpr_p(s)))) {
                vec![al_wrap((1 << (s & 63))), al_wrap((1 << (d & 63))), None, None, None, true]
            } else {
                None
            }
        }
        4 => {
            let d = nth(1, ins);
            if al_truthy(&(xa_be_x64_lr_gpr_p(d))) {
                vec![0, al_wrap((1 << (d & 63))), None, None, None, true]
            } else {
                None
            }
        }
        163 => {
            let d = nth(1, ins);
            if ((d == nth(2, ins)) && al_truthy(&(xa_be_x64_lr_gpr_p(d)))) {
                vec![0, al_wrap((1 << (d & 63))), true, None, None, true]
            } else {
                None
            }
        }
        10 | 13 => {
            let r = nth(1, ins);
            if al_truthy(&(xa_be_x64_lr_gpr_p(r))) {
                vec![al_wrap((1 << (r & 63))), 0, true, None, None, None]
            } else {
                None
            }
        }
        22 | 28 | 263 => {
            let a = nth(1, ins);
            let b = nth(2, ins);
            if (al_truthy(&(xa_be_x64_lr_gpr_p(a))) && al_truthy(&(xa_be_x64_lr_gpr_p(b)))) {
                vec![(al_wrap((1 << (a & 63))) | al_wrap((1 << (b & 63)))), 0, true, None, None, None]
            } else {
                None
            }
        }
        11 | 12 | 31 | 32 | 33 | 61 | 62 => {
            let d = nth(1, ins);
            if al_truthy(&(xa_be_x64_lr_gpr_p(d))) {
                vec![al_wrap((1 << (d & 63))), al_wrap((1 << (d & 63))), (!(op == 62)), None, None, true]
            } else {
                None
            }
        }
        34 | 35 | 36 | 183 => {
            let d = nth(1, ins);
            let k = nth(2, ins);
            if (al_truthy(&(xa_be_x64_lr_gpr_p(d))) && numberp(k)) {
                vec![al_wrap((1 << (d & 63))), al_wrap((1 << (d & 63))), (!((k & 63) == 0)), None, None, true]
            } else {
                None
            }
        }
        23 | 24 | 25 | 26 | 27 | 37 => {
            let d = nth(1, ins);
            let s = nth(2, ins);
            if (al_truthy(&(xa_be_x64_lr_gpr_p(d))) && al_truthy(&(xa_be_x64_lr_gpr_p(s)))) {
                vec![
                    if ((op == 27) && (d == s)) {
                        0
                    } else {
                        (al_wrap((1 << (d & 63))) | al_wrap((1 << (s & 63))))
                    },
                    al_wrap((1 << (d & 63))),
                    true,
                    None,
                    None,
                    true
                ]
            } else {
                None
            }
        }
        77 => {
            let d = nth(1, ins);
            let s = nth(2, ins);
            if (al_truthy(&(xa_be_x64_lr_gpr_p(d))) && al_truthy(&(xa_be_x64_lr_gpr_p(s)))) {
                vec![al_wrap((1 << (s & 63))), al_wrap((1 << (d & 63))), true, None, None, true]
            } else {
                None
            }
        }
        148 => {
            let d = nth(1, ins);
            let b = nth(2, ins);
            let x = nth(3, ins);
            if (al_truthy(&(xa_be_x64_lr_gpr_p(d))) &&
                al_truthy(&(xa_be_x64_lr_gpr_p(b))) &&
                al_truthy(&(xa_be_x64_lr_gpr_p(x)))) {
                vec![
                    (al_wrap((1 << (b & 63))) | al_wrap((1 << (x & 63)))),
                    al_wrap((1 << (d & 63))),
                    None,
                    None,
                    None,
                    true
                ]
            } else {
                None
            }
        }
        2 => {
            let d = nth(1, ins);
            let off = nth(3, ins);
            if (al_truthy(&(slot_ok)) &&
                (nth(2, ins) == 5) &&
                al_truthy(&(xa_be_x64_lr_gpr_p(d))) &&
                (off < -8) &&
                (off >= safe_min) &&
                ((off & 7) == 0)) {
                vec![0, al_wrap((1 << (d & 63))), None, off, None, true]
            } else {
                None
            }
        }
        3 => {
            let off = nth(2, ins);
            let s = nth(3, ins);
            if (al_truthy(&(slot_ok)) &&
                (nth(1, ins) == 5) &&
                al_truthy(&(xa_be_x64_lr_gpr_p(s))) &&
                (off < gc_lo) &&
                (off >= safe_min) &&
                ((off & 7) == 0) &&
                (!init_bad.contains_key(off))) {
                vec![al_wrap((1 << (s & 63))), 0, None, None, off, true]
            } else {
                None
            }
        }
        _ => {
            None
        }
    }
}

/// Parse top-tested loop prefix up to `(5/6 cc L_exit)` (1..16 allowed prefix ops); returns `(list p-rev jcc rest)` or nil.
// local
fn xa_be_x64_lr_parse_hdr(xs: Val, lh: Val, k: Val, gc_lo: Val, safe_min: Val, init_bad: Val, slot_ok: Val, p_rev: Val) -> Val {
    if (xs.is_none() || (k > 16)) {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        if (((op == 5) || (op == 6)) &&
            (k > 0) &&
            al_truthy(&(xa_be_x64_invertible_cc_p(nth(1, ins)))) &&
            al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(2, ins)))) &&
            (!(nth(2, ins) == lh))) {
            vec![p_rev, ins, tail(xs)]
        } else if (!((xa_be_x64_lr_ins_info(ins, gc_lo, safe_min, init_bad, slot_ok)).is_none())) {
            xa_be_x64_lr_parse_hdr(tail(xs), lh, al_wrap((k + 1)), gc_lo, safe_min, init_bad, slot_ok, cons(ins, p_rev))
        } else {
            None
        }
    }
}

/// Collect a call-free single-block loop body up to `(7/8 lh)` (1..160 ops), tracking frame slots read-before-write.
// local
fn xa_be_x64_lr_scan_body(xs: Val, lh: Val, n: Val, cold_first: Val, wslots: Val, rslots: Val, acc: Val) -> Val {
    if (xs.is_none() || (n > 160)) {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        if (pairp(cold_first) && (ins == cold_first)) {
            None
        } else if (((op == 7) || (op == 8)) && (nth(1, ins) == lh) && (n > 0)) {
            vec![acc, rslots, tail(xs)]
        } else if al_truthy(&({
            match op {
                0 | 5 | 6 | 7 | 8 | 9 | 21 | 53 | 59 | 60 | 75 => {
                    true
                }
                _ => {
                    None
                }
            }
        })) {
            None
        } else if (((op == 3) || (op == 142)) && (nth(1, ins) == 5)) {
            xa_be_x64_lr_scan_body(tail(xs), lh, al_wrap((n + 1)), cold_first, map_put(wslots, nth(2, ins), true), rslots, cons(ins, acc))
        } else if ((op == 2) && (nth(2, ins) == 5)) {
            let off = nth(3, ins);
            xa_be_x64_lr_scan_body(tail(xs), lh, al_wrap((n + 1)), cold_first, wslots, (if wslots.contains_key(off) { rslots } else { map_put(rslots, off, true) }), cons(ins, acc))
        } else {
            xa_be_x64_lr_scan_body(tail(xs), lh, al_wrap((n + 1)), cold_first, wslots, rslots, cons(ins, acc))
        }
    }
}

/// Compute exact 17-bit liveness at entry of reversed body `b-rev` starting from `live-out`.
// local
fn xa_be_x64_lr_body_live(b_rev: Val, live: Val, lbl_to_bid: Val, live_in_m: Val, call_arity_m: Val, ret_mask: Val) -> Val {
    if b_rev.is_none() {
        live
    } else {
        xa_be_x64_lr_body_live(tail(b_rev), xa_be_x64_lv_step(head(b_rev), live, lbl_to_bid, live_in_m, call_arity_m, ret_mask), lbl_to_bid, live_in_m, call_arity_m, ret_mask)
    }
}

/// Backward slice of reversed header prefix `p-rev` into `(cons p-loop-fwd p-exit-fwd)` given `(need-m, need-sl)`.
// local
fn xa_be_x64_lr_slice(p_rev: Val, gc_lo: Val, safe_min: Val, init_bad: Val, slot_ok: Val, need_m: Val, need_sl: Val, k_acc: Val, e_acc: Val) -> Val {
    if p_rev.is_none() {
        cons(k_acc, e_acc)
    } else {
        let ins = head(p_rev);
        let inf = xa_be_x64_lr_ins_info(ins, gc_lo, safe_min, init_bad, slot_ok);
        let rm = nth(0, inf);
        let wm = nth(1, inf);
        let wf = nth(2, inf);
        let rs = nth(3, inf);
        let ws = nth(4, inf);
        if ((!(al_truthy(&(nth(5, inf))))) ||
            (!((wm & need_m) == 0)) ||
            (al_truthy(&(wf)) && (!((need_m & 65536) == 0))) ||
            ((!ws.is_none()) && need_sl.contains_key(ws))) {
            xa_be_x64_lr_slice(tail(p_rev), gc_lo, safe_min, init_bad, slot_ok, ((need_m & (131071 ^ (wm | (if al_truthy(&(wf)) { 65536 } else { 0 })))) | rm), {
                let ns0 = (if ws.is_none() { need_sl } else { map_del(need_sl, ws) });
                if rs.is_none() {
                    ns0
                } else {
                    map_put(ns0, rs, true)
                }
            }, cons(ins, k_acc), e_acc)
        } else {
            xa_be_x64_lr_slice(tail(p_rev), gc_lo, safe_min, init_bad, slot_ok, need_m, need_sl, k_acc, cons(ins, e_acc))
        }
    }
}

/// Fetch symbolic GPR value `r` from `reg-m` (defaulting to `(r <id>)`).
// local
fn xa_be_x64_lr_rg(reg_m: Val, r: Val) -> Val {
    if reg_m.contains_key(r) {
        reg_m.get(r)
    } else {
        vec![sym("r"), r]
    }
}

/// Fetch symbolic frame-slot value `off` from `slot-m` (defaulting to `(s <off>)`).
// local
fn xa_be_x64_lr_sg(slot_m: Val, off: Val) -> Val {
    if slot_m.contains_key(off) {
        slot_m.get(off)
    } else {
        vec![sym("s"), off]
    }
}

/// Symbolically execute allowed prefix ops `xs` into `(list reg-m slot-m fl wslots)` for translation validation.
// local
fn xa_be_x64_lr_sym_run(xs: Val, reg_m: Val, slot_m: Val, fl: Val, wsl: Val) -> Val {
    if xs.is_none() {
        vec![reg_m, slot_m, fl, wsl]
    } else {
        let ins = head(xs);
        let op = head(ins);
        match op {
            1 => {
                xa_be_x64_lr_sym_run(tail(xs), map_put(reg_m, nth(1, ins), xa_be_x64_lr_rg(reg_m, nth(2, ins))), slot_m, fl, wsl)
            }
            4 => {
                xa_be_x64_lr_sym_run(tail(xs), map_put(reg_m, nth(1, ins), vec![sym("k"), nth(2, ins)]), slot_m, fl, wsl)
            }
            163 => {
                xa_be_x64_lr_sym_run(tail(xs), map_put(reg_m, nth(1, ins), vec![sym("k"), 0]), slot_m, vec![sym("z")], wsl)
            }
            14 => {
                xa_be_x64_lr_sym_run(tail(xs), map_put(reg_m, nth(1, ins), vec![14, xa_be_x64_lr_rg(reg_m, nth(2, ins)), nth(3, ins)]), slot_m, fl, wsl)
            }
            10 | 13 => {
                xa_be_x64_lr_sym_run(tail(xs), reg_m, slot_m, vec![op, xa_be_x64_lr_rg(reg_m, nth(1, ins)), nth(2, ins)], wsl)
            }
            22 | 28 | 263 => {
                xa_be_x64_lr_sym_run(tail(xs), reg_m, slot_m, vec![op, xa_be_x64_lr_rg(reg_m, nth(1, ins)), xa_be_x64_lr_rg(reg_m, nth(2, ins))], wsl)
            }
            11 | 12 | 31 | 32 | 33 | 34 | 35 | 36 | 183 => {
                let v = vec![op, xa_be_x64_lr_rg(reg_m, nth(1, ins)), nth(2, ins)];
                xa_be_x64_lr_sym_run(tail(xs), map_put(reg_m, nth(1, ins), v), slot_m, (if ((op >= 34) && ((nth(2, ins) & 63) == 0)) { fl } else { (if (op == 183) { vec![sym("f"), fl, v] } else { v }) }), wsl)
            }
            61 | 62 => {
                let v = vec![op, xa_be_x64_lr_rg(reg_m, nth(1, ins))];
                xa_be_x64_lr_sym_run(tail(xs), map_put(reg_m, nth(1, ins), v), slot_m, (if (op == 61) { v } else { fl }), wsl)
            }
            23 | 24 | 25 | 26 | 27 | 37 => {
                let d = nth(1, ins);
                let s = nth(2, ins);
                let v = if ((op == 27) && (d == s)) {
                    vec![sym("k"), 0]
                } else {
                    vec![op, xa_be_x64_lr_rg(reg_m, d), xa_be_x64_lr_rg(reg_m, s)]
                };
                xa_be_x64_lr_sym_run(tail(xs), map_put(reg_m, d, v), slot_m, v, wsl)
            }
            77 => {
                let v = vec![77, xa_be_x64_lr_rg(reg_m, nth(2, ins)), nth(3, ins)];
                xa_be_x64_lr_sym_run(tail(xs), map_put(reg_m, nth(1, ins), v), slot_m, v, wsl)
            }
            148 => {
                xa_be_x64_lr_sym_run(tail(xs), map_put(reg_m, nth(1, ins), vec![
                    148,
                    xa_be_x64_lr_rg(reg_m, nth(2, ins)),
                    xa_be_x64_lr_rg(reg_m, nth(3, ins)),
                    nth(4, ins),
                    nth(5, ins)
                ]), slot_m, fl, wsl)
            }
            2 => {
                xa_be_x64_lr_sym_run(tail(xs), map_put(reg_m, nth(1, ins), xa_be_x64_lr_sg(slot_m, nth(3, ins))), slot_m, fl, wsl)
            }
            3 => {
                let off = nth(2, ins);
                xa_be_x64_lr_sym_run(tail(xs), reg_m, map_put(slot_m, off, xa_be_x64_lr_rg(reg_m, nth(3, ins))), fl, map_put(wsl, off, true))
            }
            _ => {
                None
            }
        }
    }
}

/// Verify every GPR bit set in `mask` agrees between symbolic register maps `m1` and `m2`.
// local
fn xa_be_x64_lr_regs_eq_p(r: Val, mask: Val, m1: Val, m2: Val) -> Val {
    if (r >= 16) {
        true
    } else if (((mask & al_wrap((1 << (r & 63)))) == 0) || (xa_be_x64_lr_rg(m1, r) == xa_be_x64_lr_rg(m2, r))) {
        xa_be_x64_lr_regs_eq_p(al_wrap((r + 1)), mask, m1, m2)
    } else {
        None
    }
}

/// Verify every frame offset in `offs` agrees between symbolic slot maps `s1` and `s2`.
// local
fn xa_be_x64_lr_slots_eq_p(offs: Val, s1: Val, s2: Val) -> Val {
    if offs.is_none() {
        true
    } else if (xa_be_x64_lr_sg(s1, head(offs)) == xa_be_x64_lr_sg(s2, head(offs))) {
        xa_be_x64_lr_slots_eq_p(tail(offs), s1, s2)
    } else {
        None
    }
}

/// Translation-validate both body path (`P == P_loop`) and exit path (`P == P_loop ++ P_exit`).
// local
fn xa_be_x64_lr_valid_p(p_fwd: Val, p_loop: Val, p_exit: Val, live_b: Val, rslots_b: Val, live_exit: Val) -> Val {
    let s_orig = xa_be_x64_lr_sym_run(p_fwd, HashMap::new(), HashMap::new(), sym("init-fl"), HashMap::new());
    let s_loop = if s_orig.is_none() {
        None
    } else {
        xa_be_x64_lr_sym_run(p_loop, HashMap::new(), HashMap::new(), sym("init-fl"), HashMap::new())
    };
    let s_exit = if s_loop.is_none() {
        None
    } else {
        xa_be_x64_lr_sym_run(p_exit, nth(0, s_loop), nth(1, s_loop), nth(2, s_loop), nth(3, s_loop))
    };
    if (!s_exit.is_none()) {
        if (!(al_eq(nth(2, s_orig), sym("init-fl")))) {
            if (nth(2, s_orig) == nth(2, s_loop)) {
                if al_truthy(&(xa_be_x64_lr_regs_eq_p(0, (live_b & 65535), nth(0, s_orig), nth(0, s_loop)))) {
                    if al_truthy(&(xa_be_x64_lr_slots_eq_p(map_keys(rslots_b), nth(1, s_orig), nth(1, s_loop)))) {
                        if al_truthy(&(xa_be_x64_lr_regs_eq_p(0, (live_exit & 65535), nth(0, s_orig), nth(0, s_exit)))) {
                            xa_be_x64_lr_slots_eq_p(map_keys(nth(3, s_orig)), nth(1, s_orig), nth(1, s_exit))
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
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

/// Widen short branches `(6 -> 5, 8 -> 7)` across `xs` when loop inversion adds instructions.
// local
fn xa_be_x64_lr_widen(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        let op = head(ins);
        xa_be_x64_lr_widen(tail(xs), cons(
            (if (op == 6) { vec![5, nth(1, ins), nth(2, ins)] } else { (if (op == 8) { vec![7, nth(1, ins)] } else { ins }) }),
            acc
        ))
    }
}

/// Add every frame slot the header prefix loads to the body-path slot demand (the next iteration reads it again).
// local
fn xa_be_x64_lr_hdr_rsl(p: Val, m: Val) -> Val {
    if p.is_none() {
        m
    } else if (head(head(p)) == 2) {
        xa_be_x64_lr_hdr_rsl(tail(p), map_put(m, nth(3, head(p)), true))
    } else {
        xa_be_x64_lr_hdr_rsl(tail(p), m)
    }
}

/// Walk hot IR before `cold-first` inverting top-tested single-block loops with exit-only prefix sinking.
// local
fn xa_be_x64_lr_walk(xs: Val, cold_first: Val, gc_lo: Val, safe_min: Val, init_bad: Val, slot_ok: Val, lbl_to_bid: Val, live_in_m: Val, call_arity_m: Val, ret_mask: Val, chg: Val, acc: Val) -> Val {
    if xs.is_none() {
        if al_truthy(&(chg)) {
            xa_be_x64_lr_widen(reverse(acc), None)
        } else {
            None
        }
    } else {
        let ins = head(xs);
        let op = head(ins);
        if (pairp(cold_first) && (ins == cold_first)) {
            if al_truthy(&(chg)) {
                xa_be_x64_lr_widen(xa_rev_prepend(acc, xs), None)
            } else {
                None
            }
        } else if ((op == 0) && numberp(nth(1, ins))) {
            let lh = nth(1, ins);
            let hdr = xa_be_x64_lr_parse_hdr(tail(xs), lh, 0, gc_lo, safe_min, init_bad, slot_ok, None);
            let bscan = if hdr.is_none() {
                None
            } else {
                xa_be_x64_lr_scan_body(nth(2, hdr), lh, 0, cold_first, HashMap::new(), HashMap::new(), None)
            };
            let h_in = (if bscan.is_none() { -1 } else { xa_be_x64_lv_tgt_in(lh, lbl_to_bid, live_in_m) });
            let e_lbl = (if bscan.is_none() { None } else { nth(2, nth(1, hdr)) });
            let e_in = (if bscan.is_none() { -1 } else { xa_be_x64_lv_tgt_in(e_lbl, lbl_to_bid, live_in_m) });
            if (bscan.is_none() || (h_in < 0) || (e_in < 0) || (!((e_in & 65536) == 0))) {
                xa_be_x64_lr_walk(tail(xs), cold_first, gc_lo, safe_min, init_bad, slot_ok, lbl_to_bid, live_in_m, call_arity_m, ret_mask, chg, cons(ins, acc))
            } else {
                let b_rev = nth(0, bscan);
                let rslots_b = xa_be_x64_lr_hdr_rsl(nth(0, hdr), nth(1, bscan));
                let after = nth(2, bscan);
                let live_b = xa_be_x64_lr_body_live(b_rev, h_in, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
                let sl = if (!((live_b & 65536) == 0)) {
                    None
                } else {
                    xa_be_x64_lr_slice(nth(0, hdr), gc_lo, safe_min, init_bad, slot_ok, ((live_b & 65535) | 65536), rslots_b, None, None)
                };
                let p_loop = (if sl.is_none() { None } else { head(sl) });
                let p_exit = (if sl.is_none() { None } else { tail(sl) });
                let blbl = concat(".Llrb_", lh.to_string());
                let xlbl = concat(".Llrx_", lh.to_string());
                if (!((!p_loop.is_none()) &&
                    (!(al_truthy(&(xa_be_x64_list_longer_p(p_loop, 6))))) &&
                    (!lbl_to_bid.contains_key(blbl)) &&
                    (!lbl_to_bid.contains_key(xlbl)) &&
                    al_truthy(&(xa_be_x64_lr_valid_p(reverse(nth(0, hdr)), p_loop, p_exit, live_b, rslots_b, e_in))))) {
                    xa_be_x64_lr_walk(tail(xs), cold_first, gc_lo, safe_min, init_bad, slot_ok, lbl_to_bid, live_in_m, call_arity_m, ret_mask, chg, cons(ins, acc))
                } else {
                    let cc = nth(1, nth(1, hdr));
                    let inv = xa_be_x64_invert_cc(cc);
                    let has_ex = pairp(p_exit);
                    let a1 = cons(
                        vec![5, cc, (if al_truthy(&(has_ex)) { xlbl } else { e_lbl })],
                        xa_rev_prepend(p_loop, cons(ins, acc))
                    );
                    let a2 = (if al_truthy(&(xa_be_x64_list_longer_p(b_rev, 64))) { a1 } else { cons(vec![51], a1) });
                    let a3 = cons(vec![5, inv, blbl], xa_rev_prepend(p_loop, xa_append_fast(b_rev, cons(vec![0, blbl], a2))));
                    let a4 = cons(
                        vec![7, e_lbl],
                        (if al_truthy(&(has_ex)) { xa_rev_prepend(p_exit, cons(vec![0, xlbl], a3)) } else { a3 })
                    );
                    xa_be_x64_lr_walk(after, cold_first, gc_lo, safe_min, init_bad, slot_ok, lbl_to_bid, live_in_m, call_arity_m, ret_mask, true, a4)
                }
            }
        } else {
            xa_be_x64_lr_walk(tail(xs), cold_first, gc_lo, safe_min, init_bad, slot_ok, lbl_to_bid, live_in_m, call_arity_m, ret_mask, chg, cons(ins, acc))
        }
    }
}

/// Sink exit-only instructions out of top-tested single-block loop headers and invert into bottom-tested loops
/// with exact symbolic translation validation over both loop-body and exit paths.
pub fn xa_be_x64_lv_sink_rot_loops(ir_list: Val, cold_first: Val, safe_slot_min: Val, lbl_to_bid: Val, live_in_m: Val, call_arity_m: Val, ret_mask: Val) -> Val {
    if (ir_list.is_none() || lbl_to_bid.is_none() || live_in_m.is_none()) {
        ir_list
    } else {
        let pro = if ((!safe_slot_min.is_none()) && (safe_slot_min < 0)) {
            xa_be_x64_lv_pro_gc_lo(ir_list, 16)
        } else {
            None
        };
        let gc_lo = (if (pairp(pro) && (head(pro) < 0)) { head(pro) } else { None });
        let fn_ok = xa_be_x64_lr_fn_ok(ir_list, gc_lo, (if safe_slot_min.is_none() { 0 } else { safe_slot_min }), (!gc_lo.is_none()));
        if fn_ok.is_none() {
            ir_list
        } else {
            let rw = xa_be_x64_lr_walk(ir_list, cold_first, (if gc_lo.is_none() { 0 } else { gc_lo }), (if safe_slot_min.is_none() { 0 } else { safe_slot_min }), (if gc_lo.is_none() { HashMap::new() } else { tail(pro) }), tail(fn_ok), lbl_to_bid, live_in_m, call_arity_m, ret_mask, None, None);
            if rw.is_none() {
                ir_list
            } else {
                rw
            }
        }
    }
}

