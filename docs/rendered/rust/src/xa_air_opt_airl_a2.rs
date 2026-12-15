// [Alien pure view (rust) | 206 fns, 0 structs | 0 effectful]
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
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// src/xa_air_opt_airl_a2.aln -- AIR-L Allocation Coalescing and Jump Threading (companion shard of src/xa_air_opt_airl_a.aln)
/// Allocation Coalescing (straight-line barrier-free runs, total <= YOUNG_MAX=32768)
/// Extracts the constant 8-byte-aligned size (8..YOUNG_MAX) of an l.alloc eligible for coalescing, or -1.
pub fn xa_air_opt_l_const_alloc_size(ins: Val) -> Val {
    let op = xa_air_inst_op(ins);
    if ((if stringp(op) { op } else { op.to_string() }) == "l.alloc") {
        let args = xa_air_inst_args(ins);
        if (pairp(args) &&
            pairp(tail(args)) &&
            al_eq(xa_air_v_op_tag(nth(0, args)), sym("imm-i")) &&
            al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i"))) {
            let sz = xa_air_v_op_arg1(nth(0, args));
            if ((sz >= 8) && (sz <= xa_air_young_max()) && (al_mod(sz, 8) == 0)) {
                sz
            } else {
                -1
            }
        } else {
            -1
        }
    } else {
        -1
    }
}

/// Identifies instructions that may GC, trap, call, or write-barrier, terminating an allocation-coalescing run.
pub fn xa_air_opt_l_coalesce_barrier_p(ins: Val) -> Val {
    let op = xa_air_inst_op(ins);
    let opstr = op.to_string();
    let info = xa_air_op_info(op);
    if info.is_none() {
        true
    } else {
        let flags = xa_air_v_op_flags(info);
        let eff = xa_air_opt_inst_eff_with_info(ins, info);
        if (!((eff & 508) == 0)) {
            true
        } else {
            if (!((flags & 1001) == 0)) {
                true
            } else {
                al_or(
                    xa_air_v_any_call_op_p(opstr),
                    || (
                        (opstr == "h.mv.call") ||
                        (
                            (opstr == "l.alloc") ||
                            (
                                (opstr == "l.alloc.fill") ||
                                (
                                    (opstr == "l.store.wb") ||
                                    (
                                        (opstr == "l.memcpy") ||
                                        (
                                            (opstr == "l.memset") ||
                                            (
                                                (opstr == "l.tc.store") ||
                                                (
                                                    (opstr == "l.sys") ||
                                                    (
                                                        (opstr == "h.arena.enter") ||
                                                        (
                                                            (opstr == "h.arena.exit") ||
                                                            ((opstr == "h.catch.enter") || ((opstr == "h.catch.exit") || (opstr == "h.fuel")))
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
        }
    }
}

/// Strips prior alloc-batch-total and alloc-batch-member attributes so coalescing annotation stays idempotent.
pub fn xa_air_opt_l_strip_batch_attrs(attrs: Val) -> Val {
    xa_air_opt_attrs_del(xa_air_opt_attrs_del(attrs, "alloc-batch-total"), "alloc-batch-member")
}

/// Clears stale allocation-coalescing attributes from an l.alloc instruction before re-marking.
pub fn xa_air_opt_l_clear_batch_inst(ins: Val) -> Val {
    if (xa_air_inst_op(ins).to_string() == "l.alloc") {
        xa_air_mk_inst(
            xa_air_inst_dsts(ins),
            xa_air_inst_op(ins),
            xa_air_inst_args(ins),
            xa_air_inst_facts(ins),
            xa_air_inst_src(ins),
            xa_air_opt_l_strip_batch_attrs(xa_air_inst_attrs(ins))
        )
    } else {
        ins
    }
}

/// Rewrites a block's instructions to stamp coalesced l.alloc leaders with alloc-batch-total and followers with alloc-batch-member.
pub fn xa_air_opt_l_mark_batch_insts(insts: Val, i: Val, n: Val, batch_map: Val, acc: Val) -> Val {
    if (i >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let ins = xa_air_opt_l_clear_batch_inst(al_vec_ref(insts, i));
        let bval = (if batch_map.is_none() { None } else { batch_map.get(i) });
        let nins = if bval.is_none() {
            ins
        } else {
            {
                let nattrs = if al_eq(bval, sym("member")) {
                    xa_air_opt_attrs_set(xa_air_inst_attrs(ins), "alloc-batch-member", true)
                } else {
                    xa_air_opt_attrs_set(xa_air_inst_attrs(ins), "alloc-batch-total", bval)
                };
                xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    xa_air_inst_op(ins),
                    xa_air_inst_args(ins),
                    xa_air_inst_facts(ins),
                    xa_air_inst_src(ins),
                    nattrs
                )
            }
        };
        xa_air_opt_l_mark_batch_insts(insts, al_wrap((i + 1)), n, batch_map, cons(nins, acc))
    }
}

/// Records a completed run of 2+ barrier-free l.alloc instructions into the batch-annotation map.
pub fn xa_air_opt_l_flush_batch(leader_idx: Val, members: Val, total: Val, batch_map: Val) -> Val {
    if ((leader_idx < 0) || members.is_none()) {
        batch_map
    } else {
        xa_air_opt_l_flush_members(members, map_put((if batch_map.is_none() { HashMap::new() } else { batch_map }), leader_idx, total))
    }
}

/// Marks every follower instruction index of a coalesced allocation batch as 'member.
pub fn xa_air_opt_l_flush_members(members: Val, batch_map: Val) -> Val {
    if members.is_none() {
        batch_map
    } else {
        xa_air_opt_l_flush_members(tail(members), map_put(batch_map, head(members), sym("member")))
    }
}

/// Scans a block linearly to partition barrier-free constant l.alloc runs whose total size fits in YOUNG_MAX.
pub fn xa_air_opt_l_scan_coalesce(insts: Val, i: Val, n: Val, leader_idx: Val, members: Val, total: Val, batch_map: Val) -> Val {
    if (i >= n) {
        xa_air_opt_l_flush_batch(leader_idx, members, total, batch_map)
    } else {
        let ins = al_vec_ref(insts, i);
        let sz = xa_air_opt_l_const_alloc_size(ins);
        if (sz > 0) {
            if ((leader_idx >= 0) && ((total + sz) <= xa_air_young_max())) {
                xa_air_opt_l_scan_coalesce(insts, al_wrap((i + 1)), n, leader_idx, cons(i, members), (total + sz), batch_map)
            } else {
                let bm1 = xa_air_opt_l_flush_batch(leader_idx, members, total, batch_map);
                xa_air_opt_l_scan_coalesce(insts, al_wrap((i + 1)), n, i, None, sz, bm1)
            }
        } else if ((leader_idx >= 0) && al_truthy(&(xa_air_opt_l_coalesce_barrier_p(ins)))) {
            let bm1 = xa_air_opt_l_flush_batch(leader_idx, members, total, batch_map);
            xa_air_opt_l_scan_coalesce(insts, al_wrap((i + 1)), n, -1, None, 0, bm1)
        } else {
            xa_air_opt_l_scan_coalesce(insts, al_wrap((i + 1)), n, leader_idx, members, total, batch_map)
        }
    }
}

/// True when any l.alloc in insts[i..n) carries a prior alloc-batch-total or alloc-batch-member attribute.
pub fn xa_air_opt_l_has_batch_attr_p(insts: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(insts, i);
        if ((xa_air_inst_op(ins).to_string() == "l.alloc") &&
            al_truthy(&({
                let at = xa_air_inst_attrs(ins);
                if pairp(at) {
                    al_or(
                        xa_air_v_has_attr_p(at, "alloc-batch-total"),
                        || xa_air_v_has_attr_p(at, "alloc-batch-member")
                    )
                } else {
                    None
                }
            }))) {
            true
        } else {
            xa_air_opt_l_has_batch_attr_p(insts, al_wrap((i + 1)), n)
        }
    }
}

/// Annotates coalesced allocation batches within a single basic block, stripping any stale batch attributes.
pub fn xa_air_opt_l_coalesce_blk(blk: Val) -> Val {
    let insts = xa_air_blk_insts(blk);
    let n = insts.len();
    let bm = (if (n < 2) { None } else { xa_air_opt_l_scan_coalesce(insts, 0, n, -1, None, 0, None) });
    if (bm.is_none() && (!(al_truthy(&(xa_air_opt_l_has_batch_attr_p(insts, 0, n)))))) {
        cons(blk, None)
    } else {
        let ninsts = xa_air_opt_l_mark_batch_insts(insts, 0, n, bm, None);
        cons(
            xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                ninsts,
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            ),
            true
        )
    }
}

/// Runs allocation-coalescing batch annotation across every block in a block vector.
pub fn xa_air_opt_l_coalesce_blks(blocks: Val, b: Val, nb: Val, acc: Val, changed: Val) -> Val {
    if (b >= nb) {
        if changed.is_none() {
            cons(blocks, None)
        } else {
            cons(xa_air_list_to_vec(reverse(acc)), true)
        }
    } else {
        let br = xa_air_opt_l_coalesce_blk(al_vec_ref(blocks, b));
        xa_air_opt_l_coalesce_blks(blocks, al_wrap((b + 1)), nb, cons(head(br), acc), (if al_truthy(&(changed)) { changed } else { tail(br) }))
    }
}

/// L-level Jump Threading, Unreachable Block Pruning & Effect-Safe DCE
/// Detects an empty, parameterless, non-entry/non-handler/non-loop-header jump-only block and returns its target 'blk-ref.
pub fn xa_air_opt_l_passthru_target(blk: Val) -> Val {
    let bparams = xa_air_blk_params(blk);
    let binsts = xa_air_blk_insts(blk);
    if ((xa_air_blk_id(blk) == 0) || pairp(bparams) || (!(binsts.len() == 0))) {
        None
    } else {
        let term = xa_air_blk_term(blk);
        let battrs = xa_air_blk_attrs(blk);
        let targs = (if term.is_none() { None } else { xa_air_term_args(term) });
        if ((!term.is_none()) &&
            al_truthy(&({
                let top = xa_air_term_op(term);
                ((if stringp(top) { top } else { top.to_string() }) == "jump")
            })) &&
            pairp(targs) &&
            (!(al_truthy(&(xa_air_opt_tags_has_p(battrs, "handler"))))) &&
            (!(al_truthy(&(xa_air_opt_tags_has_p(battrs, "loop-header")))))) {
            let tgt = head(targs);
            if (al_eq(xa_air_v_op_tag(tgt), sym("blk-ref")) &&
                (!(xa_air_v_op_arg1(tgt) == xa_air_blk_name(blk)))) {
                tgt
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Shares a whole-function use count lazily across the structurally eligible branch joins and identity forwarders.
pub fn xa_air_opt_l_build_pt_cbr_maps(blocks: Val, b: Val, nb: Val, uses_m: Val, pt_m: Val, cbr_m: Val) -> Val {
    if (b >= nb) {
        cons(pt_m, cbr_m)
    } else {
        let blk = al_vec_ref(blocks, b);
        let bname = xa_air_blk_name(blk);
        let pt = xa_air_opt_l_passthru_target(blk);
        let fwd = (if pt.is_none() { xa_air_opt_l_fwd_id_cand(blk) } else { None });
        let cand = (if (pt.is_none() && fwd.is_none()) { xa_air_opt_l_cbr_candidate(blk) } else { None });
        let nu = if (((!fwd.is_none()) || (!cand.is_none())) && uses_m.is_none()) {
            xa_air_opt_count_uses_blks(blocks, 0, nb, HashMap::new())
        } else {
            uses_m
        };
        let npt = (if (!pt.is_none()) { map_put(pt_m, bname, pt) } else { (if ((!fwd.is_none()) && al_truthy(&(xa_air_opt_l_cbr_single_uses_p(tail(fwd), nu)))) { map_put(pt_m, bname, head(fwd)) } else { pt_m }) });
        let ncbr = if ((!cand.is_none()) && al_truthy(&(xa_air_opt_l_cbr_single_uses_p(tail(cand), nu)))) {
            map_put(cbr_m, bname, head(cand))
        } else {
            cbr_m
        };
        xa_air_opt_l_build_pt_cbr_maps(blocks, al_wrap((b + 1)), nb, nu, npt, ncbr)
    }
}

/// First pass of xa-air-opt-l-pt-cbr-maps: the passthrough map plus the threading/forwarder candidates in block order.
/// Returns `(pt-m cands-rev want nw)`.
pub fn xa_air_opt_l_pt_cbr_scan(blocks: Val, b: Val, nb: Val, pt_m: Val, cands: Val, want: Val, nw: i64) -> Val {
    if (b >= nb) {
        vec![pt_m, cands, want, nw]
    } else {
        let blk = al_vec_ref(blocks, b);
        let bname = xa_air_blk_name(blk);
        let pt = xa_air_opt_l_passthru_target(blk);
        let fwd = (if pt.is_none() { xa_air_opt_l_fwd_id_cand(blk) } else { None });
        let cand = (if (pt.is_none() && fwd.is_none()) { xa_air_opt_l_cbr_candidate(blk) } else { None });
        if (!pt.is_none()) {
            xa_air_opt_l_pt_cbr_scan(blocks, al_wrap((b + 1)), nb, map_put(pt_m, bname, pt), cands, want, nw)
        } else if (!fwd.is_none()) {
            let wr = xa_air_opt_l_cbr_want_names(tail(fwd), want, nw);
            xa_air_opt_l_pt_cbr_scan(blocks, al_wrap((b + 1)), nb, pt_m, cons(cons(bname, cons(sym("fwd-cand"), fwd)), cands), head(wr), tail(wr))
        } else if cand.is_none() {
            xa_air_opt_l_pt_cbr_scan(blocks, al_wrap((b + 1)), nb, pt_m, cands, want, nw)
        } else {
            let wr = xa_air_opt_l_cbr_want_names(tail(cand), want, nw);
            xa_air_opt_l_pt_cbr_scan(blocks, al_wrap((b + 1)), nb, pt_m, cons(cons(bname, cand), cands), head(wr), tail(wr))
        }
    }
}

/// Gives each not yet wanted name a fresh counter slot; returns `(want . nw)`.
pub fn xa_air_opt_l_cbr_want_names(names: Val, want: Val, nw: i64) -> Val {
    if names.is_none() {
        cons(want, nw)
    } else if want.contains_key(head(names)) {
        xa_air_opt_l_cbr_want_names(tail(names), want, nw)
    } else {
        xa_air_opt_l_cbr_want_names(tail(names), map_put(want, head(names), nw), al_wrap((nw + 1)))
    }
}

/// Counts the uses of wanted names into their slots of `cnt` in place, walking operands exactly like
/// xa-air-opt-count-uses-ops (edge arguments of `blk-ref` and `sw-arm` operands included).
// local
// !unique: cnt: !i64-vec, -> !i64-vec
fn xa_air_opt_l_cbr_count_ops(wl: Val, want: Val, cnt: Vec<i64>) -> Vec<i64> {
    if wl.is_none() {
        cnt
    } else {
        let op = head(wl);
        let rem = tail(wl);
        if (!pairp(op)) {
            xa_air_opt_l_cbr_count_ops(rem, want, cnt)
        } else {
            let tag = head(op);
            if al_eq(tag, sym("var")) {
                let k = want.get(head(tail(op)));
                if k.is_none() {
                    xa_air_opt_l_cbr_count_ops(rem, want, cnt)
                } else {
                    xa_air_opt_l_cbr_count_ops(rem, want, i64_vec_set(cnt, k, al_wrap((al_vec_ref(cnt, k) + 1))))
                }
            } else if al_eq(tag, sym("blk-ref")) {
                let args = nth(2, op);
                xa_air_opt_l_cbr_count_ops((if rem.is_none() { args } else { xa_rev_prepend(args, rem) }), want, cnt)
            } else if al_eq(tag, sym("sw-arm")) {
                let bref = nth(2, op);
                if (pairp(bref) && al_eq(head(bref), sym("blk-ref"))) {
                    let args = nth(2, bref);
                    xa_air_opt_l_cbr_count_ops((if rem.is_none() { args } else { xa_rev_prepend(args, rem) }), want, cnt)
                } else {
                    xa_air_opt_l_cbr_count_ops(rem, want, cnt)
                }
            } else {
                xa_air_opt_l_cbr_count_ops(rem, want, cnt)
            }
        }
    }
}

/// Counts wanted-name uses over one block's instruction arguments.
// local
// !unique: cnt: !i64-vec, -> !i64-vec
fn xa_air_opt_l_cbr_count_insts(insts: Val, i: i64, n: i64, want: Val, cnt: Vec<i64>) -> Vec<i64> {
    if (i >= n) {
        cnt
    } else {
        xa_air_opt_l_cbr_count_insts(insts, al_wrap((i + 1)), n, want, xa_air_opt_l_cbr_count_ops(xa_air_inst_args(al_vec_ref(insts, i)), want, cnt))
    }
}

/// Counts wanted-name uses over every block's instructions and terminator, like xa-air-opt-count-uses-blks.
// local
// !unique: cnt: !i64-vec, -> !i64-vec
fn xa_air_opt_l_cbr_count_blks(blocks: Val, b: i64, nb: i64, want: Val, cnt: Vec<i64>) -> Vec<i64> {
    if (b >= nb) {
        cnt
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let term = xa_air_blk_term(blk);
        xa_air_opt_l_cbr_count_blks(blocks, al_wrap((b + 1)), nb, want, xa_air_opt_l_cbr_count_ops((if term.is_none() { None } else { xa_air_term_args(term) }), want, xa_air_opt_l_cbr_count_insts(insts, 0, insts.len(), want, cnt)))
    }
}

/// True when every name of a candidate has exactly one use in the counter slots.
pub fn xa_air_opt_l_cbr_single_slots_p(names: Val, want: Val, cnt: Val) -> Val {
    if names.is_none() {
        true
    } else {
        if (al_vec_ref(cnt, want.get(head(names))) == 1) {
            xa_air_opt_l_cbr_single_slots_p(tail(names), want, cnt)
        } else {
            None
        }
    }
}

/// Records each candidate whose names are all single-use into `(pt-m . cbr-m)`.
pub fn xa_air_opt_l_cbr_collect_ex(cands_rev: Val, want: Val, cnt: Val, pt_m: Val, cbr_m: Val) -> Val {
    if cands_rev.is_none() {
        cons(pt_m, cbr_m)
    } else {
        let c = head(cands_rev);
        if al_eq(head(tail(c)), sym("fwd-cand")) {
            let fc = tail(tail(c));
            xa_air_opt_l_cbr_collect_ex(tail(cands_rev), want, cnt, if al_truthy(&(xa_air_opt_l_cbr_single_slots_p(tail(fc), want, cnt))) {
                map_put(pt_m, head(c), head(fc))
            } else {
                pt_m
            }, cbr_m)
        } else {
            xa_air_opt_l_cbr_collect_ex(tail(cands_rev), want, cnt, pt_m, if al_truthy(&(xa_air_opt_l_cbr_single_slots_p(tail(tail(c)), want, cnt))) {
                map_put(cbr_m, head(c), head(tail(c)))
            } else {
                cbr_m
            })
        }
    }
}

/// Passthrough and boolean-select threading maps `(pt-m . cbr-m)`, equal to xa-air-opt-l-build-pt-cbr-maps' but counting
/// only the uses of the candidates' single-use names (in a dense counter vector) instead of every SSA name.
pub fn xa_air_opt_l_pt_cbr_maps(blocks: Val, nb: i64) -> Val {
    let sc = xa_air_opt_l_pt_cbr_scan(blocks, 0, nb, HashMap::new(), None, HashMap::new(), 0);
    let cands = nth(1, sc);
    let nw = nth(3, sc);
    if cands.is_none() {
        cons(nth(0, sc), HashMap::new())
    } else if (nw > xa_air_opt_dense_cap()) {
        xa_air_opt_l_build_pt_cbr_maps(blocks, 0, nb, None, HashMap::new(), HashMap::new())
    } else {
        let cnt = xa_air_opt_l_cbr_count_blks(blocks, 0, nb, nth(2, sc), vec![0; ((if (nw == 0) { 1 } else { nw })) as usize]);
        xa_air_opt_l_cbr_collect_ex(cands, nth(2, sc), cnt, nth(0, sc), HashMap::new())
    }
}

/// Scans a predecessor for selected booleans and local constants; resolves the truth of the given edge argument.
pub fn xa_air_opt_l_scan_pred_selects(insts: Val, i: Val, n: Val, def_m: Val, sel_m: Val, arg_op: Val) -> Val {
    if (i >= n) {
        let kind = xa_air_opt_val_kind(arg_op, def_m);
        if al_eq(kind, sym("k-nil")) {
            sym("nil-val")
        } else if al_eq(kind, sym("k-non-nil")) {
            sym("non-nil-val")
        } else {
            sel_m.get(xa_air_v_op_arg1(arg_op))
        }
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins);
        let opstr = (if stringp(op) { op } else { op.to_string() });
        let dsts = xa_air_inst_dsts(ins);
        let args = xa_air_inst_args(ins);
        let d0 = (if pairp(dsts) { xa_air_v_dst_name(head(dsts)) } else { None });
        if (!stringp(d0)) {
            xa_air_opt_l_scan_pred_selects(insts, al_wrap((i + 1)), n, def_m, sel_m, arg_op)
        } else if ((opstr == "h.const") && pairp(args)) {
            let atag = xa_air_v_op_tag(nth(0, args));
            if al_eq(atag, sym("imm-nil")) {
                xa_air_opt_l_scan_pred_selects(insts, al_wrap((i + 1)), n, map_put(def_m, d0, vec![sym("const-nil")]), sel_m, arg_op)
            } else if (al_eq(atag, sym("imm-t")) ||
                al_eq(atag, sym("imm-sym")) ||
                al_eq(atag, sym("imm-i")) ||
                al_eq(atag, sym("imm-f")) ||
                al_eq(atag, sym("imm-str")) ||
                al_eq(atag, sym("imm-data"))) {
                xa_air_opt_l_scan_pred_selects(insts, al_wrap((i + 1)), n, map_put(def_m, d0, vec![sym("const-non-nil")]), sel_m, arg_op)
            } else {
                xa_air_opt_l_scan_pred_selects(insts, al_wrap((i + 1)), n, def_m, sel_m, arg_op)
            }
        } else if (opstr == "l.tag") {
            xa_air_opt_l_scan_pred_selects(insts, al_wrap((i + 1)), n, map_put(def_m, d0, vec![sym("const-non-nil")]), sel_m, arg_op)
        } else if ((opstr == "l.select") && pairp(args) && pairp(tail(args)) && pairp(tail(tail(args)))) {
            let c_op = nth(0, args);
            let tk = xa_air_opt_val_kind(nth(1, args), def_m);
            let fk = xa_air_opt_val_kind(nth(2, args), def_m);
            let nsel = if (al_eq(xa_air_v_op_tag(c_op), sym("var")) &&
                    (!tk.is_none()) &&
                    (!fk.is_none()) &&
                    (!(al_eq(tk, fk)))) {
                map_put(sel_m, d0, vec![c_op, al_eq(tk, sym("k-non-nil"))])
            } else {
                sel_m
            };
            xa_air_opt_l_scan_pred_selects(insts, al_wrap((i + 1)), n, def_m, nsel, arg_op)
        } else {
            xa_air_opt_l_scan_pred_selects(insts, al_wrap((i + 1)), n, def_m, sel_m, arg_op)
        }
    }
}

/// Follows chains of parameterless and identity-forwarding passthrough-jump blocks (up to 32 hops, cycle-guarded).
pub fn xa_air_opt_l_resolve_blkref(bref: Val, pt_m: Val, visited: Val, steps: Val) -> Val {
    if ((steps >= 32) || (!(pairp(bref) && al_eq(head(bref), sym("blk-ref"))))) {
        bref
    } else {
        let bname = nth(1, bref);
        let bargs = nth(2, bref);
        if visited.contains_key(bname) {
            bref
        } else {
            let tgt = pt_m.get(bname);
            if tgt.is_none() {
                bref
            } else if (bargs.is_none() && pairp(tgt) && al_eq(head(tgt), sym("blk-ref"))) {
                xa_air_opt_l_resolve_blkref(tgt, pt_m, map_put(visited, bname, true), al_wrap((steps + 1)))
            } else if (pairp(bargs) &&
                pairp(tgt) &&
                al_eq(head(tgt), sym("fwd-id")) &&
                (xa_list_len(bargs) == head(tail(tgt)))) {
                xa_air_opt_l_resolve_blkref(vec![sym("blk-ref"), tail(tail(tgt)), bargs], pt_m, map_put(visited, bname, true), al_wrap((steps + 1)))
            } else {
                bref
            }
        }
    }
}

/// Threads passthrough targets inside a single 'blk-ref or 'sw-arm operand.
pub fn xa_air_opt_l_thread_op(opnd: Val, pt_m: Val) -> Val {
    if (!pairp(opnd)) {
        cons(opnd, None)
    } else {
        let tag = head(opnd);
        if al_eq(tag, sym("blk-ref")) {
            let res = xa_air_opt_l_resolve_blkref(opnd, pt_m, HashMap::new(), 0);
            cons(res, (!(al_eq(res, opnd))))
        } else if al_eq(tag, sym("sw-arm")) {
            let bref = nth(2, opnd);
            let res = xa_air_opt_l_resolve_blkref(bref, pt_m, HashMap::new(), 0);
            if al_eq(res, bref) {
                cons(opnd, None)
            } else {
                cons(vec![sym("sw-arm"), nth(1, opnd), res], true)
            }
        } else {
            cons(opnd, None)
        }
    }
}

/// Threads passthrough targets across an operand list for terminators or h.case instructions.
pub fn xa_air_opt_l_thread_ops(ops: Val, pt_m: Val, acc: Val, chg: Val) -> Val {
    if ops.is_none() {
        cons(reverse(acc), chg)
    } else {
        let r = xa_air_opt_l_thread_op(head(ops), pt_m);
        xa_air_opt_l_thread_ops(tail(ops), pt_m, cons(head(r), acc), (if al_truthy(&(chg)) { chg } else { tail(r) }))
    }
}

/// Threads one `br` arm passing branch condition `cname` (known `truth-p` on this arm) into a `b1-direct` cbr block.
pub fn xa_air_opt_l_thread_br_arm(bref: Val, cname: Val, truth_p: Val, pt_m: Val, cbr_m: Val) -> Val {
    if (!(al_eq(xa_air_v_op_tag(bref), sym("blk-ref")))) {
        cons(bref, None)
    } else {
        let bname = xa_air_v_op_arg1(bref);
        let bargs = xa_air_v_op_arg2(bref);
        if (pairp(bargs) &&
            tail(bargs).is_none() &&
            al_eq(xa_air_v_op_tag(head(bargs)), sym("var")) &&
            (xa_air_v_op_arg1(head(bargs)) == cname)) {
            let cbr = cbr_m.get(bname);
            if ((!cbr.is_none()) && al_eq(nth(0, cbr), sym("b1-direct"))) {
                let raw = (if al_truthy(&(truth_p)) { nth(1, cbr) } else { nth(2, cbr) });
                let res = if (pt_m.len() == 0) {
                    raw
                } else {
                    xa_air_opt_l_resolve_blkref(raw, pt_m, HashMap::new(), 0)
                };
                cons(res, true)
            } else {
                cons(bref, None)
            }
        } else {
            cons(bref, None)
        }
    }
}

/// Rewrites a jump passing a b1 or boolean-selected val, or a br arm passing its own condition, into a cbr-m join block.
pub fn xa_air_opt_l_thread_cbr_term(term: Val, insts: Val, pt_m: Val, cbr_m: Val) -> Val {
    if (term.is_none() || (cbr_m.len() == 0)) {
        cons(term, None)
    } else {
        let top = xa_air_term_op(term).to_string();
        let targs = xa_air_term_args(term);
        if ((top == "br") &&
            pairp(targs) &&
            pairp(tail(targs)) &&
            pairp(tail(tail(targs))) &&
            al_eq(xa_air_v_op_tag(nth(0, targs)), sym("var"))) {
            let cname = xa_air_v_op_arg1(nth(0, targs));
            let tr = xa_air_opt_l_thread_br_arm(nth(1, targs), cname, true, pt_m, cbr_m);
            let fr = xa_air_opt_l_thread_br_arm(nth(2, targs), cname, None, pt_m, cbr_m);
            if (al_truthy(&(tail(tr))) || al_truthy(&(tail(fr)))) {
                cons(
                    xa_air_mk_term(
                        "br",
                        vec![nth(0, targs), head(tr), head(fr)],
                        xa_air_term_src(term),
                        xa_air_term_attrs(term)
                    ),
                    true
                )
            } else {
                cons(term, None)
            }
        } else if (!((top == "jump") &&
            pairp(targs) &&
            tail(targs).is_none() &&
            al_eq(xa_air_v_op_tag(head(targs)), sym("blk-ref")))) {
            cons(term, None)
        } else {
            let bref0 = head(targs);
            let bref = if (pt_m.len() == 0) {
                bref0
            } else {
                xa_air_opt_l_resolve_blkref(bref0, pt_m, HashMap::new(), 0)
            };
            let bname = xa_air_v_op_arg1(bref);
            let bargs = xa_air_v_op_arg2(bref);
            let cbr = (if (pairp(bargs) && tail(bargs).is_none()) { cbr_m.get(bname) } else { None });
            if cbr.is_none() {
                cons(term, None)
            } else {
                let arg_op = head(bargs);
                let ckind = nth(0, cbr);
                let t_ref0 = nth(1, cbr);
                let f_ref0 = nth(2, cbr);
                let t_ref = if (pt_m.len() == 0) {
                    t_ref0
                } else {
                    xa_air_opt_l_resolve_blkref(t_ref0, pt_m, HashMap::new(), 0)
                };
                let f_ref = if (pt_m.len() == 0) {
                    f_ref0
                } else {
                    xa_air_opt_l_resolve_blkref(f_ref0, pt_m, HashMap::new(), 0)
                };
                if (!(al_eq(xa_air_v_op_tag(arg_op), sym("var")))) {
                    cons(term, None)
                } else if al_eq(ckind, sym("b1-direct")) {
                    cons(
                        xa_air_mk_term("br", vec![arg_op, t_ref, f_ref], xa_air_term_src(term), xa_air_term_attrs(term)),
                        true
                    )
                } else {
                    let si = xa_air_opt_l_scan_pred_selects(insts, 0, insts.len(), HashMap::new(), HashMap::new(), arg_op);
                    let want_non_nil_for_t = al_eq(ckind, sym("val-not-nil"));
                    if si.is_none() {
                        cons(term, None)
                    } else if (al_eq(si, sym("nil-val")) || al_eq(si, sym("non-nil-val"))) {
                        let target = (if al_eq(al_eq(si, sym("non-nil-val")), want_non_nil_for_t) { t_ref } else { f_ref });
                        cons(xa_air_mk_term("jump", vec![target], xa_air_term_src(term), xa_air_term_attrs(term)), true)
                    } else {
                        let flag_op = nth(0, si);
                        let flag_to_t = al_eq(nth(1, si), want_non_nil_for_t);
                        cons(
                            xa_air_mk_term(
                                "br",
                                vec![
                                    flag_op,
                                    (if al_truthy(&(flag_to_t)) { t_ref } else { f_ref }),
                                    (if al_truthy(&(flag_to_t)) { f_ref } else { t_ref })
                                ],
                                xa_air_term_src(term),
                                xa_air_term_attrs(term)
                            ),
                            true
                        )
                    }
                }
            }
        }
    }
}

/// Applies conditional-branch threading first and falls back to passthrough threading on jump/br/switch terminators.
pub fn xa_air_opt_l_thread_term(term: Val, insts: Val, pt_m: Val, cbr_m: Val) -> Val {
    if term.is_none() {
        cons(None, None)
    } else {
        let cr = xa_air_opt_l_thread_cbr_term(term, insts, pt_m, cbr_m);
        let t1 = head(cr);
        let cchg = tail(cr);
        if (!cchg.is_none()) {
            cons(xa_air_opt_collapse_same_br(t1), true)
        } else {
            let opstr = xa_air_term_op(t1).to_string();
            if ((pt_m.len() > 0) && ((opstr == "jump") || (opstr == "br") || (opstr == "switch"))) {
                let r = xa_air_opt_l_thread_ops(xa_air_term_args(t1), pt_m, None, None);
                if tail(r).is_none() {
                    cons(t1, None)
                } else {
                    let nt = xa_air_mk_term(xa_air_term_op(t1), head(r), xa_air_term_src(t1), xa_air_term_attrs(t1));
                    cons((if (opstr == "br") { xa_air_opt_collapse_same_br(nt) } else { nt }), true)
                }
            } else {
                cons(t1, None)
            }
        }
    }
}

/// Threads passthrough block references embedded inside h.case instructions within a block.
pub fn xa_air_opt_l_thread_insts(insts: Val, i: Val, n: Val, pt_m: Val, acc: Val, chg: Val) -> Val {
    if ((i >= n) || (pt_m.len() == 0)) {
        if (chg.is_none() || (pt_m.len() == 0)) {
            cons(insts, None)
        } else {
            cons(xa_air_list_to_vec(reverse(acc)), chg)
        }
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins);
        let ir = if ((op == "h.case") || al_eq(op, sym("h.case"))) {
            {
                let r = xa_air_opt_l_thread_ops(xa_air_inst_args(ins), pt_m, None, None);
                if tail(r).is_none() {
                    cons(ins, None)
                } else {
                    cons(
                        xa_air_mk_inst(
                            xa_air_inst_dsts(ins),
                            op,
                            head(r),
                            xa_air_inst_facts(ins),
                            xa_air_inst_src(ins),
                            xa_air_inst_attrs(ins)
                        ),
                        true
                    )
                }
            }
        } else {
            cons(ins, None)
        };
        xa_air_opt_l_thread_insts(insts, al_wrap((i + 1)), n, pt_m, cons(head(ir), acc), (if al_truthy(&(chg)) { chg } else { tail(ir) }))
    }
}

/// Applies instruction (optional h.case scan) and terminator jump threading across every block in a function.
pub fn xa_air_opt_l_thread_blks_opt(blocks: Val, b: Val, nb: Val, pt_m: Val, cbr_m: Val, scan_insts_p: Val, acc: Val, chg: Val) -> Val {
    if (b >= nb) {
        cons(xa_air_list_to_vec(reverse(acc)), chg)
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let ir = if al_truthy(&(scan_insts_p)) {
            xa_air_opt_l_thread_insts(insts, 0, insts.len(), pt_m, None, None)
        } else {
            cons(insts, None)
        };
        let tr = xa_air_opt_l_thread_term(xa_air_blk_term(blk), insts, pt_m, cbr_m);
        let bchg = al_or(tail(ir), || tail(tr));
        let nblk = if bchg.is_none() {
            blk
        } else {
            xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                head(ir),
                head(tr),
                xa_air_blk_attrs(blk)
            )
        };
        xa_air_opt_l_thread_blks_opt(blocks, al_wrap((b + 1)), nb, pt_m, cbr_m, scan_insts_p, cons(nblk, acc), (if al_truthy(&(chg)) { chg } else { bchg }))
    }
}

/// Orchestrates AIR-L passthrough and boolean-select conditional jump threading, optionally skipping h.case scans.
pub fn xa_air_opt_l_jump_thread_core_opt(blocks: Val, scan_insts_p: Val) -> Val {
    let nb = blocks.len();
    let maps = xa_air_opt_l_pt_cbr_maps(blocks, nb);
    let pt_m = head(maps);
    let cbr_m = tail(maps);
    if ((pt_m.len() == 0) && (cbr_m.len() == 0)) {
        cons(blocks, None)
    } else {
        xa_air_opt_l_thread_blks_opt(blocks, 0, nb, pt_m, cbr_m, scan_insts_p, None, None)
    }
}

/// Orchestrates AIR-L passthrough and boolean-select conditional jump threading over a block vector.
pub fn xa_air_opt_l_jump_thread_core(blocks: Val) -> Val {
    xa_air_opt_l_jump_thread_core_opt(blocks, true)
}

/// Combined AIR-L CFG cleanup pass: jump threading -> unreachable block pruning -> `!map` reverse-RPO DCE (reusing RPO & `blkidx`,
/// falling back to use-count DCE whenever handler blocks or `h.case` instructions exist).
pub fn xa_air_opt_l_cfg_dce(fn_: Val) -> Val {
    let blocks0 = xa_air_fn_blocks(fn_);
    let blkidx0 = xa_air_fn_blkidx(fn_);
    let tr = xa_air_opt_l_jump_thread_core(blocks0);
    let pr = xa_air_opt_prune_unreachable_with_rpo(head(tr), blkidx0, None);
    let pblks = nth(0, pr);
    let exc = al_or(
        xa_air_opt_has_handler_p(pblks, 0, pblks.len()),
        || xa_air_opt_rpo_has_hcase_p(nth(3, pr), pblks)
    );
    let dr = xa_air_opt_dce_after_prune(pr, exc);
    if (al_truthy(&(tail(tr))) || al_truthy(&(nth(2, pr))) || al_truthy(&(tail(dr)))) {
        xa_air_opt_rebuild_fn_bi(fn_, head(dr), nth(1, pr))
    } else {
        fn_
    }
}

/// Zero-live-range boolean constant folding for dominated `sandbox != 2` and `wp > 0` guards in AIR-L.
/// Every folded predicate becomes a compile-time b1 constant without extending any SSA live range (MIR Rule R1).
/// True for FFI runtime calls that enforce the Tier-1 `sandbox == 2` trap on entry and never mutate TC[sandbox].
pub fn xa_air_opt_l_sbpos_rt_gated_p(rtn: Val) -> Val {
    (
        (rtn == "rt_ffi_find_json_special") ||
        (
            (rtn == "rt_ffi_skip_json_ws") ||
            (
                (rtn == "rt_ffi_span_eq") ||
                (
                    (rtn == "rt_ffi_memeq") ||
                    (
                        (rtn == "rt_ffi_copy_at") ||
                        (
                            (rtn == "rt_ffi_memcpy") ||
                            (
                                (rtn == "rt_ffi_memset") ||
                                (
                                    (rtn == "rt_ffi_read_u8") ||
                                    (
                                        (rtn == "rt_ffi_write_u8") ||
                                        (
                                            (rtn == "rt_ffi_read_i64") ||
                                            (
                                                (rtn == "rt_ffi_read_i64_fx") ||
                                                (
                                                    (rtn == "rt_ffi_write_i64") ||
                                                    (
                                                        (rtn == "rt_ffi_read_i32") ||
                                                        (
                                                            (rtn == "rt_ffi_read_u32") ||
                                                            (
                                                                (rtn == "rt_ffi_write_i32") ||
                                                                (
                                                                    (rtn == "rt_ffi_read_u32_be") ||
                                                                    (
                                                                        (rtn == "rt_ffi_write_u32_be") ||
                                                                        (
                                                                            (rtn == "rt_ffi_read_u64_be") ||
                                                                            (
                                                                                (rtn == "rt_ffi_write_u64_be") ||
                                                                                (
                                                                                    (rtn == "rt_ffi_read_f64") ||
                                                                                    (
                                                                                        (rtn == "rt_ffi_write_f64") ||
                                                                                        (
                                                                                            (rtn == "rt_ffi_read_f32") ||
                                                                                            (
                                                                                                (rtn == "rt_ffi_write_f32") ||
                                                                                                (
                                                                                                    (rtn == "rt_ffi_f64_dot_ptr_u") ||
                                                                                                    (
                                                                                                        (rtn == "rt_ffi_parse_f64_to") ||
                                                                                                        (
                                                                                                            (rtn == "rt_ffi_scan_copy_json_str") ||
                                                                                                            (
                                                                                                                (rtn == "rt_ffi_parse_i64_to") ||
                                                                                                                (
                                                                                                                    (rtn == "rt_ffi_read_leb128_to") ||
                                                                                                                    (
                                                                                                                        (rtn == "rt_ffi_read_zigzag_to") ||
                                                                                                                        (
                                                                                                                            (rtn == "rt_ffi_read_zigzag_array") ||
                                                                                                                            (
                                                                                                                                (rtn == "rt_ffi_write_leb128") ||
                                                                                                                                (
                                                                                                                                    (rtn == "rt_ffi_write_zigzag") ||
                                                                                                                                    (
                                                                                                                                        (rtn == "rt_ffi_write_zigzag_from") ||
                                                                                                                                        (
                                                                                                                                            (rtn == "rt_ffi_write_zigzag_array") ||
                                                                                                                                            ((rtn == "rt_ffi_write_bytes") || (rtn == "rt_ffi_write_i64_dec"))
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
                        )
                    )
                )
            )
        )
    )
}

/// True for verified call.rt targets that cannot mutate TC[sandbox] (Tier-1 FFI, read-only scan/string, pure numeric).
pub fn xa_air_opt_l_sbpos_rt_pure_p(rtn: Val) -> Val {
    al_or(
        xa_air_opt_l_sbpos_rt_gated_p(rtn),
        || (
            (rtn == "rt_b_bytes_find_json_special") ||
            (
                (rtn == "rt_b_bytes_skip_json_ws") ||
                (
                    (rtn == "rt_b_bytes_find_byte") ||
                    (
                        (rtn == "rt_b_bytes_find_byte_in") ||
                        (
                            (rtn == "rt_b_bytes_find_html_special") ||
                            (
                                (rtn == "rt_b_bytes_u32_at") ||
                                (
                                    (rtn == "rt_b_string_eq_at") ||
                                    (
                                        (rtn == "rt_b_char_code_at") ||
                                        (
                                            (rtn == "rt_add2") ||
                                            (
                                                (rtn == "rt_sub2") ||
                                                (
                                                    (rtn == "rt_mul2") ||
                                                    (
                                                        (rtn == "rt_add2_fold") ||
                                                        (
                                                            (rtn == "rt_sub2_fold") ||
                                                            (
                                                                (rtn == "rt_mul2_fold") ||
                                                                (
                                                                    (rtn == "rt_b_lt") ||
                                                                    (
                                                                        (rtn == "rt_b_le") ||
                                                                        ((rtn == "rt_b_gt") || ((rtn == "rt_b_ge") || ((rtn == "rt_b_eq") || (rtn == "rt_f64_unbox"))))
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

/// Allowlist of non-call AIR-L/AIR-H instructions that cannot mutate TC[sandbox] (all stores/calls clear by default).
pub fn xa_air_opt_l_sbpos_safe_op_p(op: Val) -> Val {
    if (op.len() < 3) {
        None
    } else {
        let c0 = al_at(op, 0);
        let c2 = al_at(op, 2);
        if (c0 == 104) {
            (
                (op == "h.const") ||
                ((op == "h.refine") || ((op == "h.check") || ((op == "h.is") || (op == "h.copy"))))
            )
        } else if (!(c0 == 108)) {
            None
        } else if (c2 == 97) {
            ((op == "l.add") || ((op == "l.add.ovf") || (op == "l.and")))
        } else if (c2 == 98) {
            ((op == "l.bits.f64") || ((op == "l.bitcast") || (op == "l.bswap")))
        } else if (c2 == 99) {
            (
                (op == "l.copy") ||
                (
                    (op == "l.clz") ||
                    (
                        (op == "l.ctz") ||
                        (
                            (op == "l.cvt.f64.f32") ||
                            ((op == "l.cvt.f32.f64") || ((op == "l.cvt.f64.i64") || (op == "l.cvt.i64.f64")))
                        )
                    )
                )
            )
        } else if (c2 == 101) {
            (op == "l.eq")
        } else if (c2 == 102) {
            (
                (op == "l.fix.word") ||
                (
                    (op == "l.fadd") ||
                    (
                        (op == "l.fsub") ||
                        (
                            (op == "l.fmul") ||
                            (
                                (op == "l.fdiv") ||
                                (
                                    (op == "l.feq") ||
                                    (
                                        (op == "l.flt") ||
                                        (
                                            (op == "l.fle") ||
                                            (
                                                (op == "l.fgt") ||
                                                (
                                                    (op == "l.fge") ||
                                                    (
                                                        (op == "l.fne") ||
                                                        (
                                                            (op == "l.f64.to.i64") ||
                                                            (
                                                                (op == "l.f64.bits") ||
                                                                (
                                                                    (op == "l.fmin") ||
                                                                    (
                                                                        (op == "l.fmax") ||
                                                                        (
                                                                            (op == "l.fcmp") ||
                                                                            (
                                                                                (op == "l.fsqrt") ||
                                                                                (
                                                                                    (op == "l.ffloor") ||
                                                                                    ((op == "l.fceil") || ((op == "l.ftrunc") || ((op == "l.fma") || (op == "l.fmsub"))))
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
        } else if (c2 == 103) {
            ((op == "l.gt") || (op == "l.ge"))
        } else if (c2 == 105) {
            ((op == "l.i64.to.ptr") || (op == "l.i64.to.f64"))
        } else if (c2 == 108) {
            (
                (op == "l.load") ||
                ((op == "l.loadx") || ((op == "l.load.imm") || ((op == "l.lt") || (op == "l.le"))))
            )
        } else if (c2 == 109) {
            ((op == "l.mul") || ((op == "l.mul.ovf") || (op == "l.memcpy")))
        } else if (c2 == 110) {
            ((op == "l.ne") || ((op == "l.neg") || ((op == "l.not") || (op == "l.nop"))))
        } else if (c2 == 111) {
            (op == "l.or")
        } else if (c2 == 112) {
            ((op == "l.ptr.to.i64") || (op == "l.popcnt"))
        } else if (c2 == 115) {
            (
                (op == "l.sub") ||
                (
                    (op == "l.sub.ovf") ||
                    (
                        (op == "l.shl") ||
                        (
                            (op == "l.shr") ||
                            (
                                (op == "l.sar") ||
                                ((op == "l.select") || ((op == "l.sext") || ((op == "l.store") || (op == "l.storex"))))
                            )
                        )
                    )
                )
            )
        } else if (c2 == 116) {
            ((op == "l.tag") || ((op == "l.tc.load") || (op == "l.trunc")))
        } else if (c2 == 117) {
            (
                (op == "l.untag") ||
                ((op == "l.ult") || ((op == "l.ule") || ((op == "l.ugt") || (op == "l.uge"))))
            )
        } else if (c2 == 118) {
            (op == "l.val.bits")
        } else if (c2 == 120) {
            (op == "l.xor")
        } else if (c2 == 122) {
            (op == "l.zext")
        } else {
            None
        }
    }
}

/// True when an instruction is a canonical unindexed `(l.tc.load (type i64) (sym sandbox))` with no special attrs.
pub fn xa_air_opt_l_sbpos_tc_sb_p(op: Val, args: Val, attrs: Val) -> Val {
    (
        (op == "l.tc.load") &&
        (
            attrs.is_none() &&
            (
                pairp(args) &&
                (
                    pairp(tail(args)) &&
                    (
                        tail(tail(args)).is_none() &&
                        (
                            al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")) &&
                            (
                                (xa_air_v_op_arg1(head(args)).to_string() == "i64") &&
                                (
                                    al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-sym")) &&
                                    ((xa_air_v_op_arg1(nth(1, args))).to_string() == "sandbox")
                                )
                            )
                        )
                    )
                )
            )
        )
    )
}

/// Returns the SSA var name when `args` holds one `'var` and one `(imm-i want)` in either order, else nil.
pub fn xa_air_opt_l_sbpos_var_imm(args: Val, want: Val) -> Val {
    if (pairp(args) && pairp(tail(args)) && tail(tail(args)).is_none()) {
        let a = head(args);
        let b = nth(1, args);
        if (al_eq(xa_air_v_op_tag(a), sym("var")) &&
            al_eq(xa_air_v_op_tag(b), sym("imm-i")) &&
            (xa_air_v_op_arg1(b) == want)) {
            xa_air_v_op_arg1(a)
        } else if (al_eq(xa_air_v_op_tag(b), sym("var")) &&
            al_eq(xa_air_v_op_tag(a), sym("imm-i")) &&
            (xa_air_v_op_arg1(a) == want)) {
            xa_air_v_op_arg1(b)
        } else {
            None
        }
    } else {
        None
    }
}

/// Returns the SSA var name `v` for `(l.gt v (i 0))` or `(l.lt (i 0) v)`, else nil.
pub fn xa_air_opt_l_sbpos_gt0_var(op: Val, args: Val) -> Val {
    if (pairp(args) && pairp(tail(args)) && tail(tail(args)).is_none()) {
        let a = head(args);
        let b = nth(1, args);
        if ((op == "l.gt") &&
            al_eq(xa_air_v_op_tag(a), sym("var")) &&
            al_eq(xa_air_v_op_tag(b), sym("imm-i")) &&
            (xa_air_v_op_arg1(b) == 0)) {
            xa_air_v_op_arg1(a)
        } else if ((op == "l.lt") &&
            al_eq(xa_air_v_op_tag(a), sym("imm-i")) &&
            (xa_air_v_op_arg1(a) == 0) &&
            al_eq(xa_air_v_op_tag(b), sym("var"))) {
            xa_air_v_op_arg1(b)
        } else {
            None
        }
    } else {
        None
    }
}

/// Extracts an SSA var name from `(nth k args)` when the operand is `'var`, else nil. Used to record proven
/// non-null pointer slots on return from verified FFI runtime calls.
pub fn xa_air_opt_l_sbpos_nth_var_name(args: Val, k: Val) -> Val {
    let n = xa_list_len(args);
    if (k < n) {
        let a = nth(k, args);
        if ((!a.is_none()) && al_eq(xa_air_v_op_tag(a), sym("var"))) {
            xa_air_v_op_arg1(a)
        } else {
            None
        }
    } else {
        None
    }
}

/// Puts `v` into `m` when `v` is non-nil; returns `m` unchanged otherwise.
pub fn xa_air_opt_l_sbpos_maybe_put(m: Val, v: Val) -> Val {
    if v.is_none() {
        m
    } else {
        map_put(m, v, true)
    }
}

/// Records proven (val.bits p) > 0 on canonical user-space platforms (< 2^63); never populate with weaker !=0 facts pointer arguments guaranteed on normal return from verified FFI runtime calls.
pub fn xa_air_opt_l_sbpos_rt_nz_args(rtn: Val, args: Val, zero_m: Val, nz_m: Val) -> Val {
    let a1 = (if pairp(tail(args)) { nth(1, args) } else { None });
    let p1 = if ((!a1.is_none()) && al_eq(xa_air_v_op_tag(a1), sym("var"))) {
        xa_air_v_op_arg1(a1)
    } else {
        None
    };
    if p1.is_none() {
        nz_m
    } else if ((rtn == "rt_ffi_find_json_special") ||
        (rtn == "rt_ffi_skip_json_ws") ||
        (rtn == "rt_ffi_span_eq") ||
        (rtn == "rt_ffi_memset")) {
        map_put(nz_m, p1, true)
    } else if (rtn == "rt_ffi_memcpy") {
        let m1 = map_put(nz_m, p1, true);
        let a2 = (if pairp(tail(tail(args))) { nth(2, args) } else { None });
        if ((!a2.is_none()) && al_eq(xa_air_v_op_tag(a2), sym("var"))) {
            map_put(m1, xa_air_v_op_arg1(a2), true)
        } else {
            m1
        }
    } else if ((rtn == "rt_ffi_copy_at") ||
        (rtn == "rt_ffi_memeq") ||
        (rtn == "rt_ffi_write_zigzag_from") ||
        (rtn == "rt_ffi_write_zigzag_array")) {
        let m1 = map_put(nz_m, p1, true);
        let a3 = (if (pairp(tail(tail(args))) && pairp(tail(tail(tail(args))))) { nth(3, args) } else { None });
        if ((!a3.is_none()) && al_eq(xa_air_v_op_tag(a3), sym("var"))) {
            map_put(m1, xa_air_v_op_arg1(a3), true)
        } else {
            m1
        }
    } else if ((rtn == "rt_ffi_scan_copy_json_str") ||
        (rtn == "rt_ffi_parse_i64_to") ||
        (rtn == "rt_ffi_parse_f64_to") ||
        (rtn == "rt_ffi_read_leb128_to") ||
        (rtn == "rt_ffi_read_zigzag_to") ||
        (rtn == "rt_ffi_read_zigzag_array")) {
        let m1 = map_put(nz_m, p1, true);
        xa_air_opt_l_sbpos_maybe_put(m1, xa_air_opt_l_sbpos_nth_var_name(args, 4))
    } else if ((rtn == "rt_ffi_read_u8") ||
        (rtn == "rt_ffi_write_u8") ||
        (rtn == "rt_ffi_read_i64") ||
        (rtn == "rt_ffi_read_i64_fx") ||
        (rtn == "rt_ffi_write_i64") ||
        (rtn == "rt_ffi_read_i32") ||
        (rtn == "rt_ffi_read_u32") ||
        (rtn == "rt_ffi_write_i32") ||
        (rtn == "rt_ffi_read_u32_be") ||
        (rtn == "rt_ffi_write_u32_be") ||
        (rtn == "rt_ffi_read_u64_be") ||
        (rtn == "rt_ffi_write_u64_be") ||
        (rtn == "rt_ffi_read_f64") ||
        (rtn == "rt_ffi_write_f64") ||
        (rtn == "rt_ffi_read_f32") ||
        (rtn == "rt_ffi_write_f32") ||
        (rtn == "rt_ffi_write_leb128") ||
        (rtn == "rt_ffi_write_zigzag") ||
        (rtn == "rt_ffi_write_bytes") ||
        (rtn == "rt_ffi_write_i64_dec") ||
        (rtn == "rt_ffi_ptr_add")) {
        map_put(nz_m, p1, true)
    } else {
        nz_m
    }
}

/// True when a `call.rt` target is verified to return a tagged fixnum on every normal-return path.
pub fn xa_air_opt_l_sbpos_rt_fix_ret_p(rtn: Val) -> Val {
    (
        (rtn == "rt_ffi_read_u8") ||
        (
            (rtn == "rt_ffi_read_i64_fx") ||
            (
                (rtn == "rt_ffi_read_i32") ||
                (
                    (rtn == "rt_ffi_read_u32") ||
                    (
                        (rtn == "rt_ffi_read_u32_be") ||
                        (
                            (rtn == "rt_ffi_scan_copy_json_str") ||
                            (
                                (rtn == "rt_ffi_parse_i64_to") ||
                                (
                                    (rtn == "rt_ffi_parse_f64_to") ||
                                    (
                                        (rtn == "rt_ffi_read_leb128_to") ||
                                        (
                                            (rtn == "rt_ffi_read_zigzag_to") ||
                                            (
                                                (rtn == "rt_ffi_read_zigzag_array") ||
                                                (
                                                    (rtn == "rt_ffi_write_leb128") ||
                                                    (
                                                        (rtn == "rt_ffi_write_zigzag") ||
                                                        (
                                                            (rtn == "rt_ffi_write_zigzag_from") ||
                                                            (
                                                                (rtn == "rt_ffi_write_zigzag_array") ||
                                                                (
                                                                    (rtn == "rt_ffi_write_bytes") ||
                                                                    (
                                                                        (rtn == "rt_ffi_write_i64_dec") ||
                                                                        ((rtn == "rt_ffi_find_json_special") || (rtn == "rt_ffi_skip_json_ws"))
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

/// True when operand `opnd` is a proven fixnum SSA variable under `fix-v` (raw `'imm-i` immediates are never
/// treated as tagged `val` fixnums, preventing any unboxed-immediate confusion on `l.select` or block edges).
pub fn xa_air_opt_l_sbpos_op_is_fix_p(opnd: Val, ptype: Val, fix_v: Val) -> Val {
    (al_eq(xa_air_v_op_tag(opnd), sym("var")) && fix_v.contains_key(xa_air_v_op_arg1(opnd)))
}

/// True for instruction forms that introduce a fresh provably-fix-tagged value: `l.fix.word`, any
/// instruction whose refinement facts already carry the "fix" bit, fixnum `h.const` / copy / refine / select,
/// or single-dst `call.rt` to a runtime routine proven to always return a tagged fixnum on normal return.
pub fn xa_air_opt_l_sbpos_def_adds_fix_p(op: Val, ins: Val, fix_v: Val) -> Val {
    if (op == "l.fix.word") {
        true
    } else if al_truthy(&(xa_air_v_has_fact_p(xa_air_inst_facts(ins), "fix"))) {
        true
    } else if (op == "h.const") {
        let dsts = xa_air_inst_dsts(ins);
        let args = xa_air_inst_args(ins);
        if pairp(dsts) {
            if tail(dsts).is_none() {
                if pairp(args) {
                    if tail(args).is_none() {
                        if (xa_air_v_param_type(head(dsts)).to_string() == "val") {
                            if al_eq(xa_air_v_op_tag(head(args)), sym("imm-i")) {
                                xa_air_l_fixnum_fits(xa_air_v_op_arg1(head(args)))
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    } else if ((op == "h.refine") || (op == "h.copy") || (op == "l.copy")) {
        let args = xa_air_inst_args(ins);
        (
            pairp(args) &&
            (
                al_eq(xa_air_v_op_tag(head(args)), sym("var")) &&
                fix_v.contains_key(xa_air_v_op_arg1(head(args)))
            )
        )
    } else if (op == "l.select") {
        let dsts = xa_air_inst_dsts(ins);
        let args = xa_air_inst_args(ins);
        if pairp(dsts) {
            if tail(dsts).is_none() {
                if pairp(args) {
                    if pairp(tail(args)) {
                        if pairp(tail(tail(args))) {
                            {
                                let dty = xa_air_v_param_type(head(dsts));
                                if (dty.to_string() == "val") {
                                    if al_truthy(&(xa_air_opt_l_sbpos_op_is_fix_p(nth(1, args), dty, fix_v))) {
                                        xa_air_opt_l_sbpos_op_is_fix_p(nth(2, args), dty, fix_v)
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
    } else if (op == "call.rt") {
        let args = xa_air_inst_args(ins);
        let a0 = (if pairp(args) { head(args) } else { None });
        if (!a0.is_none()) {
            if al_eq(xa_air_v_op_tag(a0), sym("imm-sym")) {
                xa_air_opt_l_sbpos_rt_fix_ret_p(xa_air_v_op_arg1(a0).to_string())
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

/// Seeds the entry fix-v set from function parameters (block 0's params) that carry the "fix" refinement fact,
/// so closed-world guard-elided `i64`/fixnum params participate in the `(l.gt (l.val.bits p) 0)` fold.
pub fn xa_air_opt_l_sbpos_init_fix_v_params(params: Val, acc: Val) -> Val {
    if params.is_none() {
        acc
    } else {
        let p = head(params);
        xa_air_opt_l_sbpos_init_fix_v_params(tail(params), if al_truthy(&(xa_air_v_has_fact_p(xa_air_v_param_facts(p), "fix"))) {
            map_put(acc, xa_air_v_param_name(p), true)
        } else {
            acc
        })
    }
}

/// Unified in-place `!map` prescan over reachable blocks in RPO order, tracking `has-cand` and `has-sb` (`l.tc.load sandbox`).
// local
// !unique: zero_m: !map, vb_m: !map, a7_m: !map, fix_m: !map, nfix_m: !map, gt0_m: !map
fn xa_air_opt_l_sbpos_prescan_u(rpo: Val, blocks: Vec<Val>, insts: Val, i: i64, ni: i64, has_cand: Val, has_sb: Val, zero_m: HashMap<Val, Val>, vb_m: HashMap<Val, Val>, a7_m: HashMap<Val, Val>, fix_m: HashMap<Val, Val>, nfix_m: HashMap<Val, Val>, gt0_m: HashMap<Val, Val>) -> Val {
    if (i < ni) {
        let ins = al_vec_ref(insts, i);
        let op0 = xa_air_inst_op(ins);
        let op = (if stringp(op0) { op0 } else { op0.to_string() });
        let c0 = (if (op.len() > 2) { al_at(op, 0) } else { 0 });
        let c2 = (if (op.len() > 2) { al_at(op, 2) } else { 0 });
        if (!(((c0 == 104) && (c2 == 99)) ||
            ((c0 == 108) &&
                ((c2 == 118) ||
                    (c2 == 97) ||
                    (c2 == 101) ||
                    (c2 == 110) ||
                    (c2 == 103) ||
                    (c2 == 108) ||
                    (c2 == 116))))) {
            xa_air_opt_l_sbpos_prescan_u(rpo, blocks, insts, al_wrap((i + 1)), ni, has_cand, has_sb, zero_m, vb_m, a7_m, fix_m, nfix_m, gt0_m)
        } else {
            let dsts = xa_air_inst_dsts(ins);
            let d0 = (if (pairp(dsts) && tail(dsts).is_none()) { xa_air_v_dst_name(head(dsts)) } else { None });
            let args = xa_air_inst_args(ins);
            let z_hit = (
                (!d0.is_none()) &&
                (
                    (c0 == 104) &&
                    (
                        (op == "h.const") &&
                        (
                            pairp(args) &&
                            (
                                tail(args).is_none() &&
                                (al_eq(xa_air_v_op_tag(head(args)), sym("imm-i")) && (xa_air_v_op_arg1(head(args)) == 0))
                            )
                        )
                    )
                )
            );
            let vb_hit = (
                (!d0.is_none()) &&
                (
                    (c2 == 118) &&
                    (
                        (op == "l.val.bits") &&
                        (pairp(args) && (tail(args).is_none() && al_eq(xa_air_v_op_tag(head(args)), sym("var"))))
                    )
                )
            );
            let vb1: HashMap<Val, Val> = (if al_truthy(&(vb_hit)) { map_put(vb_m, d0, xa_air_v_op_arg1(head(args))) } else { vb_m }); // !unique
            let a7v = if ((!d0.is_none()) && (c2 == 97) && (op == "l.and")) {
                xa_air_opt_l_sbpos_var_imm(args, 7)
            } else {
                None
            };
            let a71: HashMap<Val, Val> = if ((!a7v.is_none()) && vb1.contains_key(a7v)) {
                map_put(a7_m, d0, vb1.get(a7v))
            } else {
                a7_m
            }; // !unique
            let eq0v = if ((!d0.is_none()) && (c2 == 101) && (op == "l.eq")) {
                xa_air_opt_l_sbpos_var_imm(args, 0)
            } else {
                None
            };
            let fix_val = (if (!eq0v.is_none()) { a71.get(eq0v) } else { None });
            let fix_hit = (!fix_val.is_none());
            let ne0v = if ((!d0.is_none()) && (c2 == 110) && (op == "l.ne")) {
                xa_air_opt_l_sbpos_var_imm(args, 0)
            } else {
                None
            };
            let nfix_val = (if (!ne0v.is_none()) { a71.get(ne0v) } else { None });
            let nfix_hit = (!nfix_val.is_none());
            let gtv = if (((c2 == 103) || (c2 == 108)) && (!d0.is_none())) {
                xa_air_opt_l_sbpos_gt0_var(op, args)
            } else {
                None
            };
            let sb_hit = (if (c2 == 116) { xa_air_opt_l_sbpos_tc_sb_p(op, args, xa_air_inst_attrs(ins)) } else { None });
            xa_air_opt_l_sbpos_prescan_u(rpo, blocks, insts, al_wrap((i + 1)), ni, if al_truthy(&(has_cand)) {
                has_cand
            } else {
                if al_truthy(&(sb_hit)) {
                    sb_hit
                } else {
                    (if (!gtv.is_none()) { true } else { (if al_truthy(&(fix_hit)) { fix_hit } else { nfix_hit }) })
                }
            }, (if al_truthy(&(has_sb)) { has_sb } else { sb_hit }), (if al_truthy(&(z_hit)) { map_put(zero_m, d0, true) } else { zero_m }), vb1, a71, (if al_truthy(&(fix_hit)) { map_put(fix_m, d0, fix_val) } else { fix_m }), (if al_truthy(&(nfix_hit)) { map_put(nfix_m, d0, nfix_val) } else { nfix_m }), (if (!gtv.is_none()) { map_put(gt0_m, d0, gtv) } else { gt0_m }))
        }
    } else if rpo.is_none() {
        vec![has_cand, zero_m, vb_m, fix_m, nfix_m, gt0_m, has_sb]
    } else {
        let nis = xa_air_blk_insts(al_vec_ref(blocks, head(rpo)));
        xa_air_opt_l_sbpos_prescan_u(tail(rpo), blocks, nis, 0, nis.len(), has_cand, has_sb, zero_m, vb_m, a7_m, fix_m, nfix_m, gt0_m)
    }
}

/// Prescans all reachable blocks in RPO order using in-place `!map`s so every SSA def is seen before its uses.
pub fn xa_air_opt_l_sbpos_prescan_rpo(rpo: Val, blocks: Val, has_cand: Val, zero_m: Val, vb_m: Val, a7_m: Val, fix_m: Val, nfix_m: Val, gt0_m: Val) -> Val {
    xa_air_opt_l_sbpos_prescan_u(rpo, blocks, None, 0, 0, has_cand, None, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new())
}

/// Intersects keys of `ks` against `other`, accumulating matching entries into `acc`.
/// Unordered `map-fold` intersection of two boolean fact maps (order-independent, zero `map-keys` sort).
// local
fn xa_air_opt_l_sbpos_map_inter_fold(m1: Val, other: Val) -> Val {
    al_map_fold((|acc, k, _v| {
        if other.contains_key(k) {
            map_put(acc, k, true)
        } else {
            acc
        }
    }), HashMap::new(), m1)
}

/// Computes the key intersection of two boolean fact maps (every value is `t`): an operand contained in the other is
/// the result as is; otherwise the smaller map's keys are folded.
pub fn xa_air_opt_l_sbpos_map_inter(m1: Val, m2: Val) -> Val {
    let n1 = m1.len();
    let n2 = m2.len();
    if al_eq(m1, m2) {
        m1
    } else if ((n1 == 0) || (n2 == 0)) {
        HashMap::new()
    } else if (n1 <= n2) {
        if al_truthy(&(xa_air_v_set_keys_sub_p(m1, m2))) {
            m1
        } else {
            xa_air_opt_l_sbpos_map_inter_fold(m1, m2)
        }
    } else if al_truthy(&(xa_air_v_set_keys_sub_p(m2, m1))) {
        m2
    } else {
        xa_air_opt_l_sbpos_map_inter_fold(m2, m1)
    }
}

/// True when two boolean fact maps contain the exact same key set.
pub fn xa_air_opt_l_sbpos_map_eq_p(m1: Val, m2: Val) -> Val {
    (if (m1.len() == m2.len()) { xa_air_v_set_keys_sub_p(m1, m2) } else { None })
}

/// Lattice meet of two dataflow states (`'top` is the identity element).
pub fn xa_air_opt_l_sbpos_meet(s1: Val, s2: Val) -> Val {
    if (al_eq(s1, sym("top")) || al_eq(s1, s2)) {
        s2
    } else if al_eq(s2, sym("top")) {
        s1
    } else {
        vec![
            (if al_truthy(&(nth(0, s1))) { nth(0, s2) } else { None }),
            xa_air_opt_l_sbpos_map_inter(nth(1, s1), nth(1, s2)),
            xa_air_opt_l_sbpos_map_inter(nth(2, s1), nth(2, s2)),
            xa_air_opt_l_sbpos_map_inter(nth(3, s1), nth(3, s2)),
            xa_air_opt_l_sbpos_map_inter(nth(4, s1), nth(4, s2))
        ]
    }
}

/// Exact structural equality on two concrete dataflow states (for fixpoint convergence).
pub fn xa_air_opt_l_sbpos_state_eq_p(s1: Val, s2: Val) -> Val {
    if al_eq(s1, s2) {
        true
    } else if (al_eq(s1, sym("top")) || al_eq(s2, sym("top"))) {
        None
    } else {
        if al_eq(nth(0, s1), nth(0, s2)) {
            if al_truthy(&(xa_air_opt_l_sbpos_map_eq_p(nth(1, s1), nth(1, s2)))) {
                if al_truthy(&(xa_air_opt_l_sbpos_map_eq_p(nth(2, s1), nth(2, s2)))) {
                    if al_truthy(&(xa_air_opt_l_sbpos_map_eq_p(nth(3, s1), nth(3, s2)))) {
                        xa_air_opt_l_sbpos_map_eq_p(nth(4, s1), nth(4, s2))
                    } else {
                        None
                    }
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

/// Transfers `(sb-not2 pos-m pos-v nz-v fix-v)` plus intra-block `sb-loads`/`sb-eq2s` across one block's instructions.
pub fn xa_air_opt_l_sbpos_xfer_insts(insts: Val, i: Val, n: Val, sb: Val, pos_m: Val, pos_v: Val, nz_v: Val, fix_v: Val, sb_loads: Val, sb_eq2s: Val, zero_m: Val) -> Val {
    if (i >= n) {
        cons(vec![sb, pos_m, pos_v, nz_v, fix_v], sb_eq2s)
    } else {
        let ins = al_vec_ref(insts, i);
        let op0 = xa_air_inst_op(ins);
        let op = (if stringp(op0) { op0 } else { op0.to_string() });
        let dsts = xa_air_inst_dsts(ins);
        let d0 = (if (pairp(dsts) && tail(dsts).is_none()) { xa_air_v_dst_name(head(dsts)) } else { None });
        let args = xa_air_inst_args(ins);
        let attrs = xa_air_inst_attrs(ins);
        let fix_v_2 = if ((!d0.is_none()) && al_truthy(&(xa_air_opt_l_sbpos_def_adds_fix_p(op, ins, fix_v)))) {
            map_put(fix_v, d0, true)
        } else {
            fix_v
        };
        if ((!d0.is_none()) &&
            (op == "call.rt") &&
            pairp(args) &&
            al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))) {
            let rtn = xa_air_v_op_arg1(head(args)).to_string();
            let nz1 = xa_air_opt_l_sbpos_rt_nz_args(rtn, args, zero_m, nz_v);
            if al_truthy(&(xa_air_opt_l_sbpos_rt_gated_p(rtn))) {
                xa_air_opt_l_sbpos_xfer_insts(insts, al_wrap((i + 1)), n, true, pos_m, pos_v, nz1, fix_v_2, sb_loads, sb_eq2s, zero_m)
            } else if al_truthy(&(xa_air_opt_l_sbpos_rt_pure_p(rtn))) {
                xa_air_opt_l_sbpos_xfer_insts(insts, al_wrap((i + 1)), n, sb, pos_m, pos_v, nz1, fix_v_2, sb_loads, sb_eq2s, zero_m)
            } else {
                xa_air_opt_l_sbpos_xfer_insts(insts, al_wrap((i + 1)), n, None, pos_m, pos_v, nz1, fix_v_2, HashMap::new(), HashMap::new(), zero_m)
            }
        } else if ((!d0.is_none()) && al_truthy(&(xa_air_opt_l_sbpos_tc_sb_p(op, args, attrs)))) {
            xa_air_opt_l_sbpos_xfer_insts(insts, al_wrap((i + 1)), n, sb, pos_m, pos_v, nz_v, fix_v_2, map_put(sb_loads, d0, true), sb_eq2s, zero_m)
        } else if ((!d0.is_none()) && (op == "l.eq")) {
            let sbm = xa_air_opt_l_sbpos_var_imm(args, 2);
            let eq1 = if ((!sbm.is_none()) && sb_loads.contains_key(sbm)) {
                map_put(sb_eq2s, d0, true)
            } else {
                sb_eq2s
            };
            xa_air_opt_l_sbpos_xfer_insts(insts, al_wrap((i + 1)), n, sb, pos_m, pos_v, nz_v, fix_v_2, sb_loads, eq1, zero_m)
        } else if al_truthy(&(xa_air_opt_l_sbpos_safe_op_p(op))) {
            xa_air_opt_l_sbpos_xfer_insts(insts, al_wrap((i + 1)), n, sb, pos_m, pos_v, nz_v, fix_v_2, sb_loads, sb_eq2s, zero_m)
        } else {
            xa_air_opt_l_sbpos_xfer_insts(insts, al_wrap((i + 1)), n, None, pos_m, pos_v, nz_v, fix_v_2, HashMap::new(), HashMap::new(), zero_m)
        }
    }
}

/// Removes all block-parameter names in `params` from `fix-v` (conservative fallback for unmatched/mismatched edges).
pub fn xa_air_opt_l_sbpos_del_params(params: Val, fix_v: Val) -> Val {
    if params.is_none() {
        fix_v
    } else {
        let pn = xa_air_v_param_name(head(params));
        xa_air_opt_l_sbpos_del_params(tail(params), (if fix_v.contains_key(pn) { map_del(fix_v, pn) } else { fix_v }))
    }
}

/// Simultaneously binds `params` from incoming `eargs` against snapshot `old-fix`, setting proven-fix params and
/// clearing non-fix params so backedges cannot retain stale loop-header facts from prior fixpoint iterations.
pub fn xa_air_opt_l_sbpos_bind_params_loop(params: Val, eargs: Val, old_fix: Val, cur_fix: Val) -> Val {
    if params.is_none() {
        cur_fix
    } else {
        let p = head(params);
        let pn = xa_air_v_param_name(p);
        let pt = xa_air_v_param_type(p);
        let ok = al_or(
            xa_air_v_has_fact_p(xa_air_v_param_facts(p), "fix"),
            || xa_air_opt_l_sbpos_op_is_fix_p(head(eargs), pt, old_fix)
        );
        let nf = (if al_truthy(&(ok)) { map_put(cur_fix, pn, true) } else { (if cur_fix.contains_key(pn) { map_del(cur_fix, pn) } else { cur_fix }) });
        xa_air_opt_l_sbpos_bind_params_loop(tail(params), tail(eargs), old_fix, nf)
    }
}

/// Applies incoming edge argument list `eargs` to target block parameters `bparams` on state `st`.
pub fn xa_air_opt_l_sbpos_with_edge_params(st: Val, bparams: Val, eargs: Val) -> Val {
    if bparams.is_none() {
        st
    } else {
        let old_fx = nth(4, st);
        let new_fx = if (xa_list_len(bparams) == xa_list_len(eargs)) {
            xa_air_opt_l_sbpos_bind_params_loop(bparams, eargs, old_fx, old_fx)
        } else {
            xa_air_opt_l_sbpos_del_params(bparams, old_fx)
        };
        vec![nth(0, st), nth(1, st), nth(2, st), nth(3, st), new_fx]
    }
}

/// Conservatively clears all `bparams` from `st`'s `fix-v` when no matching edge-argument list is available.
pub fn xa_air_opt_l_sbpos_clear_edge_params(st: Val, bparams: Val) -> Val {
    if bparams.is_none() {
        st
    } else {
        vec![
            nth(0, st),
            nth(1, st),
            nth(2, st),
            nth(3, st),
            xa_air_opt_l_sbpos_del_params(bparams, nth(4, st))
        ]
    }
}

/// Refines a `br` predecessor's exit state for its true (`is-true-p=t`) or false arm when `bt != bf`.
pub fn xa_air_opt_l_sbpos_br_arm_state(out_pair: Val, c_op: Val, is_true_p: Val, bt: Val, bf: Val, info: Val) -> Val {
    let st = head(out_pair);
    let sb_eq2s = tail(out_pair);
    if ((!(al_eq(xa_air_v_op_tag(c_op), sym("var")))) || bt.is_none() || bf.is_none() || (bt == bf)) {
        st
    } else {
        let cn = xa_air_v_op_arg1(c_op);
        let sb = nth(0, st);
        let pos_m = nth(1, st);
        let pos_v = nth(2, st);
        let nz_v = nth(3, st);
        let fix_v = nth(4, st);
        let vb_m = nth(2, info);
        let fix_m = nth(3, info);
        let gt0_m = nth(5, info);
        if (!al_truthy(&(is_true_p))) {
            if sb_eq2s.contains_key(cn) {
                vec![true, pos_m, pos_v, nz_v, fix_v]
            } else {
                st
            }
        } else {
            let gv = gt0_m.get(cn);
            let gp = (if gv.is_none() { None } else { vb_m.get(gv) });
            let pos1 = (if gv.is_none() { pos_m } else { map_put(pos_m, gv, true) });
            let pv1 = (if gp.is_none() { pos_v } else { map_put(pos_v, gp, true) });
            let nz1 = (if gp.is_none() { nz_v } else { map_put(nz_v, gp, true) });
            let fp = fix_m.get(cn);
            let fx1 = (if fp.is_none() { fix_v } else { map_put(fix_v, fp, true) });
            vec![sb, pos1, pv1, nz1, fx1]
        }
    }
}

/// Meets all `switch` outgoing arms targeting `dst-b` (with their edge argument lists) into `acc`, returning `(cons acc hit-p)`.
pub fn xa_air_opt_l_sbpos_meet_sw_edges(sargs: Val, st: Val, blkidx: Val, dst_b: Val, bparams: Val, acc: Val, hit_p: Val) -> Val {
    if sargs.is_none() {
        cons(acc, hit_p)
    } else {
        let a = head(sargs);
        let tag = xa_air_v_op_tag(a);
        let bref = (if al_eq(tag, sym("blk-ref")) { a } else { (if al_eq(tag, sym("sw-arm")) { xa_air_v_op_arg2(a) } else { None }) });
        if ((!bref.is_none()) &&
            al_eq(xa_air_v_op_tag(bref), sym("blk-ref")) &&
            (blkidx.get(xa_air_v_op_arg1(bref)) == dst_b)) {
            xa_air_opt_l_sbpos_meet_sw_edges(tail(sargs), st, blkidx, dst_b, bparams, xa_air_opt_l_sbpos_meet(acc, xa_air_opt_l_sbpos_with_edge_params(st, bparams, xa_air_v_op_arg2(bref))), true)
        } else {
            xa_air_opt_l_sbpos_meet_sw_edges(tail(sargs), st, blkidx, dst_b, bparams, acc, hit_p)
        }
    }
}

/// Meets every outgoing CFG edge from one predecessor `term` targeting `dst-b`, refining branch guards before
/// binding `bparams` from each edge's argument list (handling multi-edge `br`/`switch` joins soundly).
pub fn xa_air_opt_l_sbpos_meet_pred_edges(out_pair: Val, term: Val, blkidx: Val, info: Val, dst_b: Val, bparams: Val, acc: Val) -> Val {
    let st = head(out_pair);
    let top = (if term.is_none() { "" } else { xa_air_term_op(term).to_string() });
    let targs = (if term.is_none() { None } else { xa_air_term_args(term) });
    if ((top == "jump") &&
        pairp(targs) &&
        al_eq(xa_air_v_op_tag(head(targs)), sym("blk-ref")) &&
        (blkidx.get(xa_air_v_op_arg1(head(targs))) == dst_b)) {
        xa_air_opt_l_sbpos_meet(acc, xa_air_opt_l_sbpos_with_edge_params(st, bparams, xa_air_v_op_arg2(head(targs))))
    } else if ((top == "br") && pairp(targs) && pairp(tail(targs)) && pairp(tail(tail(targs)))) {
        let c_op = nth(0, targs);
        let bt_op = nth(1, targs);
        let bf_op = nth(2, targs);
        let bt = if al_eq(xa_air_v_op_tag(bt_op), sym("blk-ref")) {
            blkidx.get(xa_air_v_op_arg1(bt_op))
        } else {
            None
        };
        let bf = if al_eq(xa_air_v_op_tag(bf_op), sym("blk-ref")) {
            blkidx.get(xa_air_v_op_arg1(bf_op))
        } else {
            None
        };
        let hit_t = (bt == dst_b);
        let hit_f = (bf == dst_b);
        let acc1 = if al_truthy(&(hit_t)) {
            xa_air_opt_l_sbpos_meet(acc, xa_air_opt_l_sbpos_with_edge_params(xa_air_opt_l_sbpos_br_arm_state(out_pair, c_op, true, bt, bf, info), bparams, xa_air_v_op_arg2(bt_op)))
        } else {
            acc
        };
        let acc2 = if al_truthy(&(hit_f)) {
            xa_air_opt_l_sbpos_meet(acc1, xa_air_opt_l_sbpos_with_edge_params(xa_air_opt_l_sbpos_br_arm_state(out_pair, c_op, None, bt, bf, info), bparams, xa_air_v_op_arg2(bf_op)))
        } else {
            acc1
        };
        if (al_truthy(&(hit_t)) || al_truthy(&(hit_f))) {
            acc2
        } else {
            xa_air_opt_l_sbpos_meet(acc, xa_air_opt_l_sbpos_clear_edge_params(st, bparams))
        }
    } else if ((top == "switch") && pairp(targs)) {
        let r = xa_air_opt_l_sbpos_meet_sw_edges(tail(targs), st, blkidx, dst_b, bparams, acc, None);
        if al_truthy(&(tail(r))) {
            head(r)
        } else {
            xa_air_opt_l_sbpos_meet(acc, xa_air_opt_l_sbpos_clear_edge_params(st, bparams))
        }
    } else {
        xa_air_opt_l_sbpos_meet(acc, xa_air_opt_l_sbpos_clear_edge_params(st, bparams))
    }
}

/// Meets incoming edge states from predecessor list `ps` into accumulator `acc` (`'top` until a visited pred is seen).
pub fn xa_air_opt_l_sbpos_meet_preds(ps: Val, dst_b: Val, bparams: Val, blocks: Val, out_m: Val, blkidx: Val, info: Val, acc: Val) -> Val {
    if ps.is_none() {
        acc
    } else {
        let p = head(ps);
        let op = out_m.get(p);
        if op.is_none() {
            xa_air_opt_l_sbpos_meet_preds(tail(ps), dst_b, bparams, blocks, out_m, blkidx, info, acc)
        } else {
            xa_air_opt_l_sbpos_meet_preds(tail(ps), dst_b, bparams, blocks, out_m, blkidx, info, xa_air_opt_l_sbpos_meet_pred_edges(op, xa_air_blk_term(al_vec_ref(blocks, p)), blkidx, info, dst_b, bparams, acc))
        }
    }
}

/// Entry/handler/unreachable fallback: carries the per-fn `init-fix-v` seeded from (facts fix) params so
/// immutable parameter facts hold on every reachable block including handlers.
pub fn xa_air_opt_l_sbpos_bot_init(init_fix_v: Val) -> Val {
    vec![None, HashMap::new(), HashMap::new(), HashMap::new(), init_fix_v]
}

/// Fast transfer over one block when `has-sb == nil` and `gt0-m` is empty: only tracks `fix-v` additions (zero map allocs).
// local
fn xa_air_opt_l_sbpos_xfer_fix_only(insts: Val, i: i64, n: i64, fix_v: Val) -> Val {
    if (i >= n) {
        fix_v
    } else {
        let ins = al_vec_ref(insts, i);
        let dsts = xa_air_inst_dsts(ins);
        let d0 = (if (pairp(dsts) && tail(dsts).is_none()) { xa_air_v_dst_name(head(dsts)) } else { None });
        if d0.is_none() {
            xa_air_opt_l_sbpos_xfer_fix_only(insts, al_wrap((i + 1)), n, fix_v)
        } else {
            let op0 = xa_air_inst_op(ins);
            let op = (if stringp(op0) { op0 } else { op0.to_string() });
            xa_air_opt_l_sbpos_xfer_fix_only(insts, al_wrap((i + 1)), n, if al_truthy(&(xa_air_opt_l_sbpos_def_adds_fix_p(op, ins, fix_v))) {
                map_put(fix_v, d0, true)
            } else {
                fix_v
            })
        }
    }
}

/// Fused `!map` (`in-m`) bounded optimistic fixpoint solver (up to `max-iter` RPO sweeps).
// local
// !unique: in_m: !map
fn xa_air_opt_l_sbpos_fix_u(iter: Val, max_iter: Val, full_rpo: Val, rpo: Val, blocks: Val, preds: Val, blkidx: Val, info: Val, init_bot: Val, in_m: HashMap<Val, Val>, out_m: Val, chg: Val) -> Val {
    if rpo.is_none() {
        if (!al_truthy(&(chg))) {
            cons(in_m, out_m)
        } else if (al_wrap((iter + 1)) >= max_iter) {
            None
        } else {
            xa_air_opt_l_sbpos_fix_u(al_wrap((iter + 1)), max_iter, full_rpo, full_rpo, blocks, preds, blkidx, info, init_bot, in_m, out_m, None)
        }
    } else {
        let b = head(rpo);
        let ps = preds.get(b);
        let bparams = (if (b == 0) { None } else { xa_air_blk_params(al_vec_ref(blocks, b)) });
        let st_in0 = (if ((b == 0) || al_eq(ps, sym("handler")) || ps.is_none()) { init_bot } else { {
            let m = xa_air_opt_l_sbpos_meet_preds(ps, b, bparams, blocks, out_m, blkidx, info, sym("top"));
            if al_eq(m, sym("top")) {
                init_bot
            } else {
                m
            }
        } });
        let st_in = if bparams.is_none() {
            st_in0
        } else {
            vec![
                nth(0, st_in0),
                nth(1, st_in0),
                nth(2, st_in0),
                nth(3, st_in0),
                xa_air_opt_l_sbpos_init_fix_v_params(bparams, nth(4, st_in0))
            ]
        };
        let prev_in = in_m.get(b);
        let bchg = (prev_in.is_none() || (!(al_truthy(&(xa_air_opt_l_sbpos_state_eq_p(prev_in, st_in))))));
        let insts = xa_air_blk_insts(al_vec_ref(blocks, b));
        let fix_only = ((!(al_truthy(&(nth(6, info))))) && ((nth(5, info)).len() == 0));
        let out_pair = if (al_truthy(&(bchg)) || out_m.get(b).is_none()) {
            if al_truthy(&(fix_only)) {
                {
                    let fx1 = xa_air_opt_l_sbpos_xfer_fix_only(insts, 0, insts.len(), nth(4, st_in));
                    cons(
                        if al_eq(fx1, nth(4, st_in)) {
                            st_in
                        } else {
                            vec![None, nth(1, st_in), nth(2, st_in), nth(3, st_in), fx1]
                        },
                        HashMap::new()
                    )
                }
            } else {
                xa_air_opt_l_sbpos_xfer_insts(insts, 0, insts.len(), nth(0, st_in), nth(1, st_in), nth(2, st_in), nth(3, st_in), nth(4, st_in), HashMap::new(), HashMap::new(), nth(1, info))
            }
        } else {
            out_m.get(b)
        };
        xa_air_opt_l_sbpos_fix_u(iter, max_iter, full_rpo, tail(rpo), blocks, preds, blkidx, info, init_bot, (if al_truthy(&(bchg)) { map_put(in_m, b, st_in) } else { in_m }), (if al_truthy(&(bchg)) { map_put(out_m, b, out_pair) } else { out_m }), (if al_truthy(&(chg)) { chg } else { bchg }))
    }
}

/// Bounded optimistic fixpoint solver (up to `max-iter` RPO sweeps); returns `(cons in-m out-m)` or nil.
pub fn xa_air_opt_l_sbpos_fixpoint(iter: Val, max_iter: Val, rpo: Val, blocks: Val, preds: Val, blkidx: Val, info: Val, init_bot: Val, in_m: Val, out_m: Val) -> Val {
    if (iter >= max_iter) {
        None
    } else {
        xa_air_opt_l_sbpos_fix_u(iter, max_iter, rpo, rpo, blocks, preds, blkidx, info, init_bot, if (in_m.len() == 0) {
            HashMap::new()
        } else {
            xa_air_copy_to_umap(map_keys(in_m), in_m, HashMap::new())
        }, out_m, None)
    }
}

/// True when `(signed-i64 v) > 0` is guaranteed by `pos-m`, `pos-v`, or `nz-v` + `fix-v`.
pub fn xa_air_opt_l_sbpos_pos_proven_p(v: Val, pos_m: Val, pos_v: Val, nz_v: Val, fix_v: Val, vb_m: Val) -> Val {
    if pos_m.contains_key(v) {
        true
    } else {
        let p = vb_m.get(v);
        if p.is_none() {
            None
        } else {
            (pos_v.contains_key(p) || (nz_v.contains_key(p) && fix_v.contains_key(p)))
        }
    }
}

/// Rewrites one block's instructions using the converged entry state, folding proven `sandbox == 2` and `v > 0` tests.
pub fn xa_air_opt_l_sbpos_rw_insts(insts: Val, i: Val, n: Val, sb: Val, pos_m: Val, pos_v: Val, nz_v: Val, fix_v: Val, sb_loads: Val, info: Val, folded_b1: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        vec![(if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { insts }), folded_b1, chg]
    } else {
        let ins = al_vec_ref(insts, i);
        let op0 = xa_air_inst_op(ins);
        let op = (if stringp(op0) { op0 } else { op0.to_string() });
        let dsts = xa_air_inst_dsts(ins);
        let d0 = (if (pairp(dsts) && tail(dsts).is_none()) { xa_air_v_dst_name(head(dsts)) } else { None });
        let args = xa_air_inst_args(ins);
        let attrs = xa_air_inst_attrs(ins);
        let zero_m = nth(1, info);
        let vb_m = nth(2, info);
        let fix_v_2 = if ((!d0.is_none()) && al_truthy(&(xa_air_opt_l_sbpos_def_adds_fix_p(op, ins, fix_v)))) {
            map_put(fix_v, d0, true)
        } else {
            fix_v
        };
        if ((!d0.is_none()) &&
            al_truthy(&(sb)) &&
            (op == "l.eq") &&
            al_truthy(&({
                let sbm = xa_air_opt_l_sbpos_var_imm(args, 2);
                ((!sbm.is_none()) && sb_loads.contains_key(sbm))
            }))) {
            let acc0 = (if al_truthy(&(chg)) { acc } else { xa_air_opt_gvn_prefix(insts, 0, i, None) });
            let nins = xa_air_opt_l_b1_fold_inst(dsts, xa_air_inst_src(ins), attrs, None);
            xa_air_opt_l_sbpos_rw_insts(insts, al_wrap((i + 1)), n, sb, pos_m, pos_v, nz_v, fix_v_2, sb_loads, info, map_put(folded_b1, d0, sym("false")), cons(nins, acc0), true)
        } else if ((!d0.is_none()) &&
            al_truthy(&({
                let gv = xa_air_opt_l_sbpos_gt0_var(op, args);
                if (!gv.is_none()) {
                    xa_air_opt_l_sbpos_pos_proven_p(gv, pos_m, pos_v, nz_v, fix_v_2, vb_m)
                } else {
                    None
                }
            }))) {
            let acc0 = (if al_truthy(&(chg)) { acc } else { xa_air_opt_gvn_prefix(insts, 0, i, None) });
            let nins = xa_air_opt_l_b1_fold_inst(dsts, xa_air_inst_src(ins), attrs, true);
            xa_air_opt_l_sbpos_rw_insts(insts, al_wrap((i + 1)), n, sb, pos_m, pos_v, nz_v, fix_v_2, sb_loads, info, map_put(folded_b1, d0, sym("true")), cons(nins, acc0), true)
        } else if ((!d0.is_none()) &&
            al_truthy(&({
                let fix_m = nth(3, info);
                let fv = fix_m.get(d0);
                ((!fv.is_none()) && fix_v_2.contains_key(fv))
            }))) {
            let acc0 = (if al_truthy(&(chg)) { acc } else { xa_air_opt_gvn_prefix(insts, 0, i, None) });
            let nins = xa_air_opt_l_b1_fold_inst(dsts, xa_air_inst_src(ins), attrs, true);
            xa_air_opt_l_sbpos_rw_insts(insts, al_wrap((i + 1)), n, sb, pos_m, pos_v, nz_v, fix_v_2, sb_loads, info, map_put(folded_b1, d0, sym("true")), cons(nins, acc0), true)
        } else if ((!d0.is_none()) &&
            al_truthy(&({
                let nfix_m = nth(4, info);
                let nfv = nfix_m.get(d0);
                ((!nfv.is_none()) && fix_v_2.contains_key(nfv))
            }))) {
            let acc0 = (if al_truthy(&(chg)) { acc } else { xa_air_opt_gvn_prefix(insts, 0, i, None) });
            let nins = xa_air_opt_l_b1_fold_inst(dsts, xa_air_inst_src(ins), attrs, None);
            xa_air_opt_l_sbpos_rw_insts(insts, al_wrap((i + 1)), n, sb, pos_m, pos_v, nz_v, fix_v_2, sb_loads, info, map_put(folded_b1, d0, sym("false")), cons(nins, acc0), true)
        } else if ((!d0.is_none()) &&
            (op == "call.rt") &&
            pairp(args) &&
            al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))) {
            let rtn = xa_air_v_op_arg1(head(args)).to_string();
            let nz1 = xa_air_opt_l_sbpos_rt_nz_args(rtn, args, zero_m, nz_v);
            let sb1 = (if al_truthy(&(xa_air_opt_l_sbpos_rt_gated_p(rtn))) { true } else { (if al_truthy(&(xa_air_opt_l_sbpos_rt_pure_p(rtn))) { sb } else { None }) });
            let sl1 = (if al_truthy(&(xa_air_opt_l_sbpos_rt_pure_p(rtn))) { sb_loads } else { HashMap::new() });
            xa_air_opt_l_sbpos_rw_insts(insts, al_wrap((i + 1)), n, sb1, pos_m, pos_v, nz1, fix_v_2, sl1, info, folded_b1, (if al_truthy(&(chg)) { cons(ins, acc) } else { acc }), chg)
        } else if ((!d0.is_none()) && al_truthy(&(xa_air_opt_l_sbpos_tc_sb_p(op, args, attrs)))) {
            xa_air_opt_l_sbpos_rw_insts(insts, al_wrap((i + 1)), n, sb, pos_m, pos_v, nz_v, fix_v_2, map_put(sb_loads, d0, true), info, folded_b1, (if al_truthy(&(chg)) { cons(ins, acc) } else { acc }), chg)
        } else if al_truthy(&(xa_air_opt_l_sbpos_safe_op_p(op))) {
            xa_air_opt_l_sbpos_rw_insts(insts, al_wrap((i + 1)), n, sb, pos_m, pos_v, nz_v, fix_v_2, sb_loads, info, folded_b1, (if al_truthy(&(chg)) { cons(ins, acc) } else { acc }), chg)
        } else {
            xa_air_opt_l_sbpos_rw_insts(insts, al_wrap((i + 1)), n, None, pos_m, pos_v, nz_v, fix_v_2, HashMap::new(), info, folded_b1, (if al_truthy(&(chg)) { cons(ins, acc) } else { acc }), chg)
        }
    }
}

/// Rewrites all reachable blocks in RPO order using the converged dataflow states and folds `br` on folded b1s.
pub fn xa_air_opt_l_sbpos_rw_rpo(rpo: Val, blocks: Val, in_m: Val, info: Val, folded_b1: Val, blks_m: Val) -> Val {
    if rpo.is_none() {
        blks_m
    } else {
        let b = head(rpo);
        let blk = al_vec_ref(blocks, b);
        let st = in_m.get(b);
        let insts = xa_air_blk_insts(blk);
        let rr = xa_air_opt_l_sbpos_rw_insts(insts, 0, insts.len(), nth(0, st), nth(1, st), nth(2, st), nth(3, st), nth(4, st), HashMap::new(), info, folded_b1, None, None);
        let ninsts = nth(0, rr);
        let fb1 = nth(1, rr);
        let ichg = nth(2, rr);
        let term = xa_air_blk_term(blk);
        let nterm = (if (fb1.len() == 0) { term } else { xa_air_opt_cfold_term(term, fb1) });
        let tchg = (!(al_eq(nterm, term)));
        let bm1 = if (al_truthy(&(ichg)) || al_truthy(&(tchg))) {
            map_put(blks_m, b, xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                ninsts,
                nterm,
                xa_air_blk_attrs(blk)
            ))
        } else {
            blks_m
        };
        xa_air_opt_l_sbpos_rw_rpo(tail(rpo), blocks, in_m, info, fb1, bm1)
    }
}

/// Copies `blocks[0..nb)` into a list with `extra` appended.
pub fn xa_air_opt_l_append_blks(blocks: Val, i: Val, nb: Val, extra: Val, acc: Val) -> Val {
    if (i >= nb) {
        xa_air_list_to_vec(xa_append_fast(reverse(acc), extra))
    } else {
        xa_air_opt_l_append_blks(blocks, al_wrap((i + 1)), nb, extra, cons(al_vec_ref(blocks, i), acc))
    }
}

/// True when operand list `ops` references SSA name `v1` or `v2` (strictly tail-recursive worklist).
pub fn xa_air_opt_l_sbpos_ops_use2_p(ops: Val, v1: Val, v2: Val) -> Val {
    if ops.is_none() {
        None
    } else {
        let o = head(ops);
        let tg = xa_air_v_op_tag(o);
        if (al_eq(tg, sym("var")) &&
            al_truthy(&({
                let nm = xa_air_v_op_arg1(o);
                ((nm == v1) || (nm == v2))
            }))) {
            true
        } else if al_eq(tg, sym("blk-ref")) {
            xa_air_opt_l_sbpos_ops_use2_p(xa_append_fast(xa_air_v_op_arg2(o), tail(ops)), v1, v2)
        } else if al_eq(tg, sym("sw-arm")) {
            xa_air_opt_l_sbpos_ops_use2_p(cons(xa_air_v_op_arg2(o), tail(ops)), v1, v2)
        } else {
            xa_air_opt_l_sbpos_ops_use2_p(tail(ops), v1, v2)
        }
    }
}

/// True when any instruction in `insts[i..n)` references SSA name `v1` or `v2`.
// local
fn xa_air_opt_l_sbpos_insts_use2_p(insts: Val, i: Val, n: Val, v1: Val, v2: Val) -> Val {
    if (i >= n) {
        None
    } else if al_truthy(&(xa_air_opt_l_sbpos_ops_use2_p(xa_air_inst_args(al_vec_ref(insts, i)), v1, v2))) {
        true
    } else {
        xa_air_opt_l_sbpos_insts_use2_p(insts, al_wrap((i + 1)), n, v1, v2)
    }
}

/// True when any name in `(name ...)` entry list `es` starts with `pfx` or equals `v1` or `v2` (allocation-free prefix
/// test: this scan runs over every SSA definition once per sandbox-peeling candidate header).
// local
fn xa_air_opt_l_sbpos_entries_hit_p(es: Val, pfx: Val, pn: Val, v1: Val, v2: Val) -> Val {
    if es.is_none() {
        None
    } else {
        let nm = head(head(es));
        if ((nm == v1) ||
            (nm == v2) ||
            (stringp(nm) && (nm.len() >= pn) && al_truthy(&(string_eq_at(nm, 0, pfx))))) {
            true
        } else {
            xa_air_opt_l_sbpos_entries_hit_p(tail(es), pfx, pn, v1, v2)
        }
    }
}

/// True when any instruction in `insts[i..n)` defines a name hitting `pfx`/`v1`/`v2`.
// local
fn xa_air_opt_l_sbpos_insts_def_hit_p(insts: Val, i: Val, n: Val, pfx: Val, pn: Val, v1: Val, v2: Val) -> Val {
    if (i >= n) {
        None
    } else if al_truthy(&(xa_air_opt_l_sbpos_entries_hit_p(xa_air_inst_dsts(al_vec_ref(insts, i)), pfx, pn, v1, v2))) {
        true
    } else {
        xa_air_opt_l_sbpos_insts_def_hit_p(insts, al_wrap((i + 1)), n, pfx, pn, v1, v2)
    }
}

/// True when any block in `blocks[i..nb)` defines an SSA param/dst colliding with `pfx`/`v1`/`v2`.
pub fn xa_air_opt_l_sbpos_ssa_clash_p(blocks: Val, i: Val, nb: Val, pfx: Val, pn: Val, v1: Val, v2: Val) -> Val {
    if (i >= nb) {
        None
    } else {
        let blk = al_vec_ref(blocks, i);
        let insts = xa_air_blk_insts(blk);
        if (al_truthy(&(xa_air_opt_l_sbpos_entries_hit_p(xa_air_blk_params(blk), pfx, pn, v1, v2))) ||
            al_truthy(&(xa_air_opt_l_sbpos_insts_def_hit_p(insts, 0, insts.len(), pfx, pn, v1, v2)))) {
            true
        } else {
            xa_air_opt_l_sbpos_ssa_clash_p(blocks, al_wrap((i + 1)), nb, pfx, pn, v1, v2)
        }
    }
}

/// True when any block other than `skip-b` references `v1` or `v2`.
pub fn xa_air_opt_l_sbpos_used_other_p(blocks: Val, i: Val, nb: Val, skip_b: Val, v1: Val, v2: Val) -> Val {
    if (i >= nb) {
        None
    } else if (i == skip_b) {
        xa_air_opt_l_sbpos_used_other_p(blocks, al_wrap((i + 1)), nb, skip_b, v1, v2)
    } else {
        let blk = al_vec_ref(blocks, i);
        let insts = xa_air_blk_insts(blk);
        let term = xa_air_blk_term(blk);
        if (al_truthy(&(xa_air_opt_l_sbpos_insts_use2_p(insts, 0, insts.len(), v1, v2))) ||
            ((!term.is_none()) &&
                al_truthy(&(xa_air_opt_l_sbpos_ops_use2_p(xa_air_term_args(term), v1, v2))))) {
            true
        } else {
            xa_air_opt_l_sbpos_used_other_p(blocks, al_wrap((i + 1)), nb, skip_b, v1, v2)
        }
    }
}

/// Scans `insts[i..n)` skipping pure ops (`xa-air-opt-l-sbpos-safe-op-p`) for a leading sandbox-gated `call.rt`.
// local
fn xa_air_opt_l_sbpos_lead_gated_call_p(insts: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let args = xa_air_inst_args(ins);
        if (((op == "call.rt") || (op == "tailcall.rt")) &&
            pairp(args) &&
            al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))) {
            xa_air_opt_l_sbpos_rt_gated_p(xa_air_v_op_arg1(head(args)).to_string())
        } else if al_truthy(&(xa_air_opt_l_sbpos_safe_op_p(op))) {
            xa_air_opt_l_sbpos_lead_gated_call_p(insts, al_wrap((i + 1)), n)
        } else {
            None
        }
    }
}

/// True when block `lt-idx` unconditionally raises a Tier-1 sandbox capability trap when `sandbox == 2`.
pub fn xa_air_opt_l_sbpos_is_sbtrap_blk_p(blocks: Val, lt_idx: Val) -> Val {
    if lt_idx.is_none() {
        None
    } else {
        let blk = al_vec_ref(blocks, lt_idx);
        let insts = xa_air_blk_insts(blk);
        let n = insts.len();
        let term = xa_air_blk_term(blk);
        if ((n == 0) &&
            (!term.is_none()) &&
            (xa_air_term_op(term).to_string() == "trap") &&
            pairp(xa_air_term_args(term)) &&
            al_eq(xa_air_v_op_tag(head(xa_air_term_args(term))), sym("imm-sym")) &&
            (xa_air_v_op_arg1(head(xa_air_term_args(term))).to_string() == "cap")) {
            true
        } else if (n >= 1) {
            xa_air_opt_l_sbpos_lead_gated_call_p(insts, 0, n)
        } else {
            None
        }
    }
}

/// Inspects all incoming edges from `ps` into `dst-b`: returns `(cons has-t has-nil)` if every edge is `jump`/`br`
/// with computed exit state, else `nil`.
pub fn xa_air_opt_l_sbpos_pred_sb_mix(ps: Val, dst_b: Val, blocks: Val, out_m: Val, blkidx: Val, info: Val, has_t: Val, has_nil: Val) -> Val {
    if ps.is_none() {
        if (al_truthy(&(has_t)) && al_truthy(&(has_nil))) {
            cons(has_t, has_nil)
        } else {
            None
        }
    } else {
        let p = head(ps);
        let op = out_m.get(p);
        let term = xa_air_blk_term(al_vec_ref(blocks, p));
        let top = (if term.is_none() { "" } else { xa_air_term_op(term).to_string() });
        let targs = (if term.is_none() { None } else { xa_air_term_args(term) });
        if op.is_none() {
            None
        } else if ((top == "jump") &&
            pairp(targs) &&
            al_eq(xa_air_v_op_tag(head(targs)), sym("blk-ref")) &&
            (blkidx.get(xa_air_v_op_arg1(head(targs))) == dst_b)) {
            let sb = nth(0, head(op));
            xa_air_opt_l_sbpos_pred_sb_mix(tail(ps), dst_b, blocks, out_m, blkidx, info, (if al_truthy(&(has_t)) { has_t } else { sb }), (if al_truthy(&(has_nil)) { has_nil } else { (!al_truthy(&(sb))) }))
        } else if ((top == "br") && pairp(targs) && pairp(tail(targs)) && pairp(tail(tail(targs)))) {
            let c_op = nth(0, targs);
            let bt = if al_eq(xa_air_v_op_tag(nth(1, targs)), sym("blk-ref")) {
                blkidx.get(xa_air_v_op_arg1(nth(1, targs)))
            } else {
                None
            };
            let bf = if al_eq(xa_air_v_op_tag(nth(2, targs)), sym("blk-ref")) {
                blkidx.get(xa_air_v_op_arg1(nth(2, targs)))
            } else {
                None
            };
            let ht = (bt == dst_b);
            let hf = (bf == dst_b);
            let sbt = if al_truthy(&(ht)) {
                nth(0, xa_air_opt_l_sbpos_br_arm_state(op, c_op, true, bt, bf, info))
            } else {
                None
            };
            let sbf = if al_truthy(&(hf)) {
                nth(0, xa_air_opt_l_sbpos_br_arm_state(op, c_op, None, bt, bf, info))
            } else {
                None
            };
            if (!(al_truthy(&(ht)) || al_truthy(&(hf)))) {
                None
            } else {
                xa_air_opt_l_sbpos_pred_sb_mix(tail(ps), dst_b, blocks, out_m, blkidx, info, if al_truthy(&(has_t)) {
                    has_t
                } else {
                    al_or(
                        (if al_truthy(&(ht)) { sbt } else { None }),
                        || (if al_truthy(&(hf)) { sbf } else { None })
                    )
                }, if al_truthy(&(has_nil)) {
                    has_nil
                } else {
                    al_or(
                        (if al_truthy(&(ht)) { (!al_truthy(&(sbt))) } else { None }),
                        || (if al_truthy(&(hf)) { (!al_truthy(&(sbf))) } else { None })
                    )
                })
            }
        } else {
            None
        }
    }
}

/// Builds fresh pre-check block params and forwarding var args mirroring `bparams`.
pub fn xa_air_opt_l_sbpos_mk_pre_params(bparams: Val, pfx: Val, k: Val, pacc: Val, aacc: Val) -> Val {
    if bparams.is_none() {
        cons(reverse(pacc), reverse(aacc))
    } else {
        let p = head(bparams);
        let qnm = concat(pfx, k.to_string());
        let pt = xa_air_v_param_type(p);
        let pf = xa_air_v_param_facts(p);
        let qp = (if pf.is_none() { vec![qnm, pt] } else { vec![qnm, pt, pf] });
        xa_air_opt_l_sbpos_mk_pre_params(tail(bparams), pfx, al_wrap((k + 1)), cons(qp, pacc), cons(vec![sym("var"), qnm], aacc))
    }
}

/// Redirects `sb == nil` edges targeting `dst-b` inside predecessor `p` to `pre-name`.
pub fn xa_air_opt_l_sbpos_redir_preds(ps: Val, dst_b: Val, pre_name: Val, blocks: Val, out_m: Val, blkidx: Val, info: Val, blks_m: Val) -> Val {
    if ps.is_none() {
        blks_m
    } else {
        let p = head(ps);
        let blk = {
            let m = blks_m.get(p);
            if m.is_none() {
                al_vec_ref(blocks, p)
            } else {
                m
            }
        };
        let op = out_m.get(p);
        let term = xa_air_blk_term(blk);
        let top = xa_air_term_op(term).to_string();
        let targs = xa_air_term_args(term);
        let nterm = (if (top == "jump") { if (al_truthy(&(nth(0, head(op)))) ||
                (!(pairp(targs) &&
                    al_eq(xa_air_v_op_tag(head(targs)), sym("blk-ref")) &&
                    (blkidx.get(xa_air_v_op_arg1(head(targs))) == dst_b)))) {
            term
        } else {
            xa_air_mk_term(
                "jump",
                vec![vec![sym("blk-ref"), pre_name, xa_air_v_op_arg2(head(targs))]],
                xa_air_term_src(term),
                xa_air_term_attrs(term)
            )
        } } else { (if (top == "br") { {
            let c_op = nth(0, targs);
            let bt_op = nth(1, targs);
            let bf_op = nth(2, targs);
            let bt = blkidx.get(xa_air_v_op_arg1(bt_op));
            let bf = blkidx.get(xa_air_v_op_arg1(bf_op));
            let rt = (
                (bt == dst_b) &&
                (!(al_truthy(&(nth(0, xa_air_opt_l_sbpos_br_arm_state(op, c_op, true, bt, bf, info))))))
            );
            let rf = (
                (bf == dst_b) &&
                (!(al_truthy(&(nth(0, xa_air_opt_l_sbpos_br_arm_state(op, c_op, None, bt, bf, info))))))
            );
            if (al_truthy(&(rt)) || al_truthy(&(rf))) {
                xa_air_mk_term(
                    "br",
                    vec![
                        c_op,
                        (if al_truthy(&(rt)) { vec![sym("blk-ref"), pre_name, xa_air_v_op_arg2(bt_op)] } else { bt_op }),
                        (if al_truthy(&(rf)) { vec![sym("blk-ref"), pre_name, xa_air_v_op_arg2(bf_op)] } else { bf_op })
                    ],
                    xa_air_term_src(term),
                    xa_air_term_attrs(term)
                )
            } else {
                term
            }
        } } else { term }) });
        xa_air_opt_l_sbpos_redir_preds(tail(ps), dst_b, pre_name, blocks, out_m, blkidx, info, if al_eq(nterm, term) {
            blks_m
        } else {
            map_put(blks_m, p, xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                xa_air_blk_insts(blk),
                nterm,
                xa_air_blk_attrs(blk)
            ))
        })
    }
}

/// Finds the first loop-header sandbox-check block with mixed `sb == nil` (entry) and `sb == t` (back-edge)
/// predecessors and peels a pre-check block on entry edges so back-edges skip `tc.load sandbox` (W12C).
// local
fn xa_air_opt_l_sbpos_try_split_loop(rpo: Val, blocks: Val, preds: Val, in_m: Val, out_m: Val, blkidx: Val, info: Val, nb: Val) -> Val {
    if rpo.is_none() {
        None
    } else {
        let b = head(rpo);
        let st = in_m.get(b);
        let ps = preds.get(b);
        if ((b == 0) ||
            st.is_none() ||
            al_truthy(&(nth(0, st))) ||
            al_eq(ps, sym("handler")) ||
            (!pairp(ps)) ||
            (!pairp(tail(ps)))) {
            xa_air_opt_l_sbpos_try_split_loop(tail(rpo), blocks, preds, in_m, out_m, blkidx, info, nb)
        } else {
            let blk = al_vec_ref(blocks, b);
            let bn = xa_air_blk_name(blk);
            let insts = xa_air_blk_insts(blk);
            let term = xa_air_blk_term(blk);
            let pre_name = concat("__sbpre_", nb.to_string());
            let trp_name = concat("__sbtrp_", nb.to_string());
            let ppfx = concat("__sbp_", nb.to_string(), "_");
            let v_sb2 = concat("__sbv_", nb.to_string());
            let v_eq2 = concat("__sbe_", nb.to_string());
            if ((!(insts.len() == 2)) ||
                term.is_none() ||
                (!(xa_air_term_op(term).to_string() == "br")) ||
                blkidx.contains_key(pre_name) ||
                blkidx.contains_key(trp_name)) {
                xa_air_opt_l_sbpos_try_split_loop(tail(rpo), blocks, preds, in_m, out_m, blkidx, info, nb)
            } else {
                let i0 = insts[0];
                let i1 = insts[1];
                let d0s = xa_air_inst_dsts(i0);
                let d1s = xa_air_inst_dsts(i1);
                let vsb = (if (pairp(d0s) && tail(d0s).is_none()) { xa_air_v_dst_name(head(d0s)) } else { None });
                let veq = (if (pairp(d1s) && tail(d1s).is_none()) { xa_air_v_dst_name(head(d1s)) } else { None });
                let targs = xa_air_term_args(term);
                let c_op = nth(0, targs);
                let bt_op = nth(1, targs);
                let bf_op = nth(2, targs);
                if ((!vsb.is_none()) &&
                    (!veq.is_none()) &&
                    al_truthy(&(xa_air_opt_l_sbpos_tc_sb_p(xa_air_inst_op(i0).to_string(), xa_air_inst_args(i0), xa_air_inst_attrs(i0)))) &&
                    (xa_air_inst_op(i1).to_string() == "l.eq") &&
                    (xa_air_opt_l_sbpos_var_imm(xa_air_inst_args(i1), 2) == vsb) &&
                    al_eq(xa_air_v_op_tag(c_op), sym("var")) &&
                    (xa_air_v_op_arg1(c_op) == veq) &&
                    al_eq(xa_air_v_op_tag(bt_op), sym("blk-ref")) &&
                    al_eq(xa_air_v_op_tag(bf_op), sym("blk-ref")) &&
                    (!(xa_air_v_op_arg1(bt_op) == bn)) &&
                    (!(xa_air_v_op_arg1(bf_op) == bn)) &&
                    (!(xa_air_v_op_arg1(bt_op) == xa_air_v_op_arg1(bf_op))) &&
                    al_truthy(&(xa_air_opt_l_sbpos_is_sbtrap_blk_p(blocks, blkidx.get(xa_air_v_op_arg1(bt_op))))) &&
                    (!(al_truthy(&(xa_air_opt_l_sbpos_ops_use2_p(xa_air_v_op_arg2(bt_op), vsb, veq))))) &&
                    (!(al_truthy(&(xa_air_opt_l_sbpos_ops_use2_p(xa_air_v_op_arg2(bf_op), vsb, veq))))) &&
                    (!(al_truthy(&(xa_air_opt_l_sbpos_used_other_p(blocks, 0, nb, b, vsb, veq))))) &&
                    (!((xa_air_opt_l_sbpos_pred_sb_mix(ps, b, blocks, out_m, blkidx, info, None, None)).is_none())) &&
                    (!(al_truthy(&(xa_air_opt_l_sbpos_ssa_clash_p(blocks, 0, nb, ppfx, ppfx.len(), v_sb2, v_eq2)))))) {
                    let pp = xa_air_opt_l_sbpos_mk_pre_params(xa_air_blk_params(blk), ppfx, 0, None, None);
                    let pi0 = xa_air_mk_inst(
                        vec![vec![v_sb2, "i64"]],
                        "l.tc.load",
                        vec![vec![sym("imm-type"), "i64"], vec![sym("imm-sym"), "sandbox"]],
                        None,
                        None,
                        None
                    );
                    let pi1 = xa_air_mk_inst(
                        vec![vec![v_eq2, "b1"]],
                        "l.eq",
                        vec![vec![sym("var"), v_sb2], vec![sym("imm-i"), 2]],
                        None,
                        None,
                        None
                    );
                    let pterm = xa_air_mk_term(
                        "br",
                        vec![
                            vec![sym("var"), v_eq2],
                            vec![sym("blk-ref"), trp_name, None],
                            vec![sym("blk-ref"), bn, tail(pp)]
                        ],
                        None,
                        None
                    );
                    let b_pre = xa_air_mk_blk(nb, pre_name, head(pp), xa_air_list_to_vec(vec![pi0, pi1]), pterm, None);
                    let b_trp = xa_air_mk_blk(
                        al_wrap((nb + 1)),
                        trp_name,
                        None,
                        xa_air_list_to_vec(None),
                        xa_air_mk_term("trap", vec![vec![sym("imm-sym"), "cap"]], None, None),
                        vec!["cold"]
                    );
                    let b_new = xa_air_mk_blk(
                        xa_air_blk_id(blk),
                        bn,
                        xa_air_blk_params(blk),
                        xa_air_list_to_vec(None),
                        xa_air_mk_term("jump", vec![bf_op], xa_air_term_src(term), xa_air_term_attrs(term)),
                        xa_air_blk_attrs(blk)
                    );
                    let bm0 = xa_air_opt_l_sbpos_redir_preds(ps, b, pre_name, blocks, out_m, blkidx, info, map_put(HashMap::new(), b, b_new));
                    let merged = xa_air_opt_h_merge_blks(blocks, 0, nb, bm0, None);
                    xa_air_opt_l_append_blks(merged, 0, nb, vec![b_pre, b_trp], None)
                } else {
                    xa_air_opt_l_sbpos_try_split_loop(tail(rpo), blocks, preds, in_m, out_m, blkidx, info, nb)
                }
            }
        }
    }
}

/// Forward dataflow pass folding dominated `sandbox == 2` and `wp > 0` guards to compile-time b1 constants,
/// plus W12C loop-header sandbox pre-check peeling when entry has `sb=nil` and back-edges prove `sb=t`.
pub fn xa_air_opt_l_sb_pos_core(blocks: Val, blkidx: Val, rr_opt: Val, has_hnd: Val, has_hcase: Val) -> Val {
    let nb = blocks.len();
    if ((nb <= 1) || al_truthy(&(has_hcase))) {
        cons(blocks, None)
    } else {
        let rr = (if rr_opt.is_none() { xa_air_opt_blks_rpo_opt(blocks, blkidx, has_hnd) } else { rr_opt });
        let rpo = head(rr);
        let info = xa_air_opt_l_sbpos_prescan_rpo(rpo, blocks, None, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new());
        if (!(al_truthy(&(nth(0, info))))) {
            cons(blocks, None)
        } else {
            let preds = xa_air_opt_gvn_preds_opt(
                rpo,
                blocks,
                blkidx,
                HashMap::new(),
                (if al_truthy(&(has_hnd)) { has_hnd } else { has_hcase })
            );
            if preds.is_none() {
                cons(blocks, None)
            } else {
                let init_fix_v = xa_air_opt_l_sbpos_init_fix_v_params(xa_air_blk_params(blocks[0]), HashMap::new());
                let init_bot = xa_air_opt_l_sbpos_bot_init(init_fix_v);
                let fxp = xa_air_opt_l_sbpos_fixpoint(0, 12, rpo, blocks, preds, blkidx, info, init_bot, HashMap::new(), HashMap::new());
                if fxp.is_none() {
                    cons(blocks, None)
                } else {
                    let in_m = head(fxp);
                    let out_m = tail(fxp);
                    let blks_m = xa_air_opt_l_sbpos_rw_rpo(rpo, blocks, in_m, info, HashMap::new(), HashMap::new());
                    if (blks_m.len() > 0) {
                        cons(xa_air_opt_h_merge_blks(blocks, 0, nb, blks_m, None), true)
                    } else if (!(al_truthy(&(nth(6, info))))) {
                        cons(blocks, None)
                    } else {
                        let cands = xa_air_opt_l_sbpos_split_cands(rpo, blocks, preds, in_m, out_m, blkidx, info, None);
                        let s1 = if cands.is_none() {
                            None
                        } else {
                            xa_air_opt_l_sbpos_try_split_loop(cands, blocks, preds, in_m, out_m, blkidx, info, nb)
                        };
                        let sblks = if (al_truthy(&(s1)) || cands.is_none()) {
                            s1
                        } else {
                            xa_air_opt_l_sbpos_try_split_hdr(cands, blocks, preds, in_m, out_m, blkidx, info, nb)
                        };
                        if sblks.is_none() {
                            cons(blocks, None)
                        } else {
                            cons(sblks, true)
                        }
                    }
                }
            }
        }
    }
}

/// Push every incoming `'var` argument at slot `j` across `edges` onto `(wl . m)` when not yet visited.
// local
fn xa_air_opt_l_sc_push_edges(edges: Val, j: Val, wl: Val, m: Val) -> Val {
    if edges.is_none() {
        cons(wl, m)
    } else {
        let ea = head(edges);
        let arg = (if (j < xa_list_len(ea)) { nth(j, ea) } else { None });
        if ((!arg.is_none()) && al_eq(xa_air_v_op_tag(arg), sym("var"))) {
            let an = xa_air_v_op_arg1(arg);
            if m.contains_key(an) {
                xa_air_opt_l_sc_push_edges(tail(edges), j, wl, m)
            } else {
                xa_air_opt_l_sc_push_edges(tail(edges), j, cons(an, wl), map_put(m, an, true))
            }
        } else {
            xa_air_opt_l_sc_push_edges(tail(edges), j, wl, m)
        }
    }
}

/// Full O(V+E) backward worklist closure from mutating base vars across both `h.refine` origins and CFG block-param
/// edges (`in-edges-m`), guaranteeing no single or composed substitution can feed an immutable value to `l.store.wb`,
/// `l.memcpy`, or `l.memset`.
// local
fn xa_air_opt_l_sc_mut_wl(wl: Val, m: Val, valtbl: Val, orig_blocks: Val, in_edges_m: Val) -> Val {
    if wl.is_none() {
        m
    } else {
        let vn = head(wl);
        let rest = tail(wl);
        let ri = xa_air_v_refine_info(vn, valtbl, orig_blocks);
        let p1 = if ((!ri.is_none()) && (!head(ri).is_none()) && (!m.contains_key(head(ri)))) {
            cons(cons(head(ri), rest), map_put(m, head(ri), true))
        } else {
            cons(rest, m)
        };
        let ve = valtbl.get(vn);
        if ((!ve.is_none()) && ((nth(5, ve)).to_string() == "param")) {
            let b = nth(3, ve);
            let edges = in_edges_m.get(b);
            let j = if edges.is_none() {
                -1
            } else {
                xa_air_h2l_bparam_pos(xa_air_blk_params(al_vec_ref(orig_blocks, b)), vn, 0)
            };
            let p2 = (if (j >= 0) { xa_air_opt_l_sc_push_edges(edges, j, head(p1), tail(p1)) } else { p1 });
            xa_air_opt_l_sc_mut_wl(head(p2), tail(p2), valtbl, orig_blocks, in_edges_m)
        } else {
            xa_air_opt_l_sc_mut_wl(head(p1), tail(p1), valtbl, orig_blocks, in_edges_m)
        }
    }
}

/// Collect direct `'var` base operands of `l.store.wb`/`l.memcpy`/`l.memset` in instructions `[i, ni)` onto `(wl . m)`.
// local
fn xa_air_opt_l_sc_seed_insts(insts: Val, i: Val, ni: Val, wl: Val, m: Val) -> Val {
    if (i >= ni) {
        cons(wl, m)
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let args = xa_air_inst_args(ins);
        let base = (if (op == "l.store.wb") { nth(1, xa_air_v_mem_operands(args)) } else { (if ((op == "l.memcpy") || (op == "l.memset")) { (if pairp(args) { head(args) } else { None }) } else { None }) });
        if ((!base.is_none()) && al_eq(xa_air_v_op_tag(base), sym("var"))) {
            let bn = xa_air_v_op_arg1(base);
            if m.contains_key(bn) {
                xa_air_opt_l_sc_seed_insts(insts, al_wrap((i + 1)), ni, wl, m)
            } else {
                xa_air_opt_l_sc_seed_insts(insts, al_wrap((i + 1)), ni, cons(bn, wl), map_put(m, bn, true))
            }
        } else {
            xa_air_opt_l_sc_seed_insts(insts, al_wrap((i + 1)), ni, wl, m)
        }
    }
}

/// Scan all blocks `[b, nb)` once to collect initial mutating base seeds.
// local
fn xa_air_opt_l_sc_seed_blks(blocks: Val, b: Val, nb: Val, wl: Val, m: Val) -> Val {
    if (b >= nb) {
        cons(wl, m)
    } else {
        let is = xa_air_blk_insts(al_vec_ref(blocks, b));
        let p = xa_air_opt_l_sc_seed_insts(is, 0, is.len(), wl, m);
        xa_air_opt_l_sc_seed_blks(blocks, al_wrap((b + 1)), nb, head(p), tail(p))
    }
}

/// Compute once per function the backward closure of all SSA vars that can reach `l.store.wb`/`l.memcpy`/`l.memset`.
pub fn xa_air_opt_l_sc_build_mut_set(orig_blocks: Val, in_edges_m: Val, valtbl: Val) -> Val {
    let seeds = xa_air_opt_l_sc_seed_blks(orig_blocks, 0, orig_blocks.len(), None, HashMap::new());
    if head(seeds).is_none() {
        tail(seeds)
    } else {
        xa_air_opt_l_sc_mut_wl(head(seeds), tail(seeds), valtbl, orig_blocks, in_edges_m)
    }
}

/// True when substituting `pname` with `root-nm` preserves AIR verifier immutability rules: always true for non-immutable
/// values, and also true for immediate scalar constants (`fix`, `nil` tag 7, or `symbol` such as `t`) provided `pname`
/// is not in `mut-m`.
pub fn xa_air_opt_l_sc_imm_ok_p(pname: Val, root_nm: Val, ve: Val, valtbl: Val, orig_blocks: Val, mut_m: Val) -> Val {
    if (!(al_truthy(&(xa_air_v_val_immutable_p(root_nm, valtbl, orig_blocks))))) {
        true
    } else {
        if (!mut_m.contains_key(pname)) {
            {
                let vf = nth(2, ve);
                al_or(
                    xa_air_opt_tags_has_p(vf, "fix"),
                    || al_or(
                        {
                            let tf = xa_air_v_get_fact(vf, "tag");
                            (pairp(tf) && (tail(tf) == 7))
                        },
                        || {
                            let kf = xa_air_v_get_fact(vf, "kind");
                            (pairp(kf) && (tail(kf).to_string() == "symbol"))
                        }
                    )
                )
            }
        } else {
            None
        }
    }
}

/// Fold `(l.storex (type T) base (l.add idx (i k)) (i sc) [(i d)] val)` to `(l.storex (type T) base idx (i sc) (i k*sc+d) val)`.
/// Requires null `facts`/`attrs` so no index-dependent attribute can become stale.
pub fn xa_word_l_fold_storex_add(args: Val, facts: Val, isrc: Val, attrs: Val, def_m: Val) -> Val {
    let n = xa_list_len(args);
    if ((!facts.is_none()) ||
        (!attrs.is_none()) ||
        (n < 5) ||
        (n > 6) ||
        (!(al_eq(xa_air_v_op_tag(nth(0, args)), sym("imm-type")))) ||
        (!(al_eq(xa_air_v_op_tag(nth(2, args)), sym("var")))) ||
        (!(al_eq(xa_air_v_op_tag(nth(3, args)), sym("imm-i"))))) {
        None
    } else {
        let di = def_m.get(xa_air_v_op_arg1(nth(2, args)));
        if (di.is_none() ||
            (!(al_eq(head(di), sym("add-imm")))) ||
            (!(al_eq(xa_air_v_op_tag(nth(1, di)), sym("var"))))) {
            None
        } else {
            let k = nth(2, di);
            let sc = xa_air_v_op_arg1(nth(3, args));
            let d = if (n == 6) {
                if al_eq(xa_air_v_op_tag(nth(4, args)), sym("imm-i")) {
                    xa_air_v_op_arg1(nth(4, args))
                } else {
                    None
                }
            } else {
                0
            };
            let val_op = (if (n == 6) { nth(5, args) } else { nth(4, args) });
            if (d.is_none() ||
                (!numberp(k)) ||
                f64p(k) ||
                (!al_truthy(&(xa_air_s3_fixnum_p(sc)))) ||
                (sc < 1) ||
                (sc > 8) ||
                (k < -268435456) ||
                (k > 268435456)) {
                None
            } else {
                let comb = ((k * sc) + d);
                if ((comb >= 0) && (comb <= 2147483647)) {
                    xa_air_mk_inst(
                        None,
                        "l.storex",
                        vec![nth(0, args), nth(1, args), nth(1, di), nth(3, args), vec![sym("imm-i"), comb], val_op],
                        facts,
                        isrc,
                        attrs
                    )
                } else {
                    None
                }
            }
        }
    }
}

/// Extract exact non-negative `(len-is K)` constant from a fact list, or nil.
// local
fn xa_air_dp_len_is_fact(fs: Val) -> Val {
    if fs.is_none() {
        None
    } else if (pairp(head(fs)) &&
        (head(head(fs)).to_string() == "len-is") &&
        pairp(tail(head(fs))) &&
        numberp(nth(1, head(fs))) &&
        (!(f64p(nth(1, head(fs))))) &&
        (nth(1, head(fs)) >= 0) &&
        (nth(1, head(fs)) <= 1125899906842623)) {
        nth(1, head(fs))
    } else {
        xa_air_dp_len_is_fact(tail(fs))
    }
}

/// True when `fs` proves a vector kind whose element count lives at tagged offset `+3`.
// local
fn xa_air_dp_vec_kind_p(fs: Val) -> Val {
    if fs.is_none() {
        None
    } else if (pairp(head(fs)) &&
        (head(head(fs)).to_string() == "kind") &&
        pairp(tail(head(fs))) &&
        al_truthy(&({
            let k = (nth(1, head(fs))).to_string();
            (
                (k == "vec") ||
                (
                    (k == "i64-vec") ||
                    ((k == "i32-vec") || ((k == "f64-vec") || ((k == "f32-vec") || (k == "u8-vec"))))
                )
            )
        }))) {
        true
    } else {
        xa_air_dp_vec_kind_p(tail(fs))
    }
}

/// True when `fs` proves a packed vector kind (excluding plain `vec` which admits raw structs 120/152) whose element count always lives at `+3`.
// local
fn xa_air_dp_packed_vec_kind_p(fs: Val) -> Val {
    if fs.is_none() {
        None
    } else if (pairp(head(fs)) &&
        (head(head(fs)).to_string() == "kind") &&
        pairp(tail(head(fs))) &&
        al_truthy(&({
            let k = (nth(1, head(fs))).to_string();
            (
                (k == "i64-vec") ||
                ((k == "i32-vec") || ((k == "f64-vec") || ((k == "f32-vec") || (k == "u8-vec"))))
            )
        }))) {
        true
    } else {
        xa_air_dp_packed_vec_kind_p(tail(fs))
    }
}

/// Largest power-of-two factor <= 2^16 dividing nonzero mask `m` (so every value matching `m` is a multiple of it).
pub fn xa_air_opt_kb_low_step(m: Val, step: i64) -> Val {
    if ((step >= 65536) || (!(al_mod(m, al_wrap((step * 2))) == 0))) {
        step
    } else {
        xa_air_opt_kb_low_step(m, al_wrap((step * 2)))
    }
}

/// Align non-negative `lo` up to the next multiple of `step` (`2^k >= 2`, dividing mask `m`).
pub fn xa_air_opt_kb_align_lo(lo: Val, step: Val) -> Val {
    if (lo.is_none() || (lo < 0) || (step <= 1)) {
        lo
    } else {
        let r = al_mod(lo, step);
        if (r == 0) {
            lo
        } else {
            (lo + (step - r))
        }
    }
}

/// Align non-negative `hi` down to the previous multiple of `step` (`2^k >= 2`, dividing mask `m`).
pub fn xa_air_opt_kb_align_hi(hi: Val, step: Val) -> Val {
    if (hi.is_none() || (hi < 0) || (step <= 1)) {
        hi
    } else {
        (hi - al_mod(hi, step))
    }
}

/// Fast-path dom-prop hook: folds fact-free `(l.load (type i64) vec 3)` -> `(imm . K)` for `(len-is K)` vectors,
/// CSEs immutable fixed-length vector length loads via `"vl:"`, scaled length shifts `(l.shl lv 3)` via `"s3:"`, and
/// pure `(l.val.bits fix_v)` within call-free regions via `"vb:"` (`(hit . prev)` / `(rec . key)`).
pub fn xa_air_opt_dp_fast_sub(one: Val, op: Val, dty: Val, args: Val, facts: Val, attrs: Val, valtbl: Val, ptr_m: Val, add_m0: Val) -> Val {
    if (!(al_truthy(&(one)) && (dty == "i64") && facts.is_none() && attrs.is_none())) {
        None
    } else if ((op == "l.load") &&
        pairp(args) &&
        pairp(tail(args)) &&
        pairp(tail(tail(args))) &&
        al_eq(xa_air_v_op_tag(nth(0, args)), sym("imm-type")) &&
        ((xa_air_v_op_arg1(nth(0, args))).to_string() == "i64") &&
        al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) &&
        al_eq(xa_air_v_op_tag(nth(2, args)), sym("imm-i")) &&
        (xa_air_v_op_arg1(nth(2, args)) == 3)) {
        let vn = xa_air_v_op_arg1(nth(1, args));
        let rv = {
            let r = (if (ptr_m.len() > 0) { ptr_m.get(concat("ref:", vn)) } else { None });
            if r.is_none() {
                vn
            } else {
                r
            }
        };
        let fs = xa_air_v_val_facts(vn, valtbl);
        let rfs = (if (rv == vn) { fs } else { xa_air_v_val_facts(rv, valtbl) });
        let k0 = (if al_truthy(&(xa_air_dp_vec_kind_p(fs))) { xa_air_dp_len_is_fact(fs) } else { None });
        let k = (if (!k0.is_none()) { k0 } else { (if al_truthy(&(xa_air_dp_vec_kind_p(rfs))) { xa_air_dp_len_is_fact(rfs) } else { None }) });
        if (!k.is_none()) {
            cons(sym("imm"), k)
        } else if (al_truthy(&(xa_air_dp_packed_vec_kind_p(fs))) ||
            al_truthy(&(xa_air_dp_packed_vec_kind_p(rfs))) ||
            ((ptr_m.len() > 0) &&
                (ptr_m.contains_key(concat("pv:", vn)) ||
                    ptr_m.contains_key(concat("pv:", rv)) ||
                    ptr_m.contains_key(concat("s104:", vn)) ||
                    ptr_m.contains_key(concat("s104:", rv))))) {
            let ck = concat("vl:", rv);
            let hit = add_m0.get(ck);
            if hit.is_none() {
                cons(sym("rec"), ck)
            } else {
                cons(sym("hit"), hit)
            }
        } else {
            None
        }
    } else if ((op == "l.shl") &&
        pairp(args) &&
        pairp(tail(args)) &&
        al_eq(xa_air_v_op_tag(head(args)), sym("var")) &&
        (nth(1, args) == vec![sym("imm-i"), 3]) &&
        (ptr_m.len() > 0) &&
        ptr_m.contains_key(concat("lv:", xa_air_v_op_arg1(head(args))))) {
        let k = concat("s3:", xa_air_v_op_arg1(head(args)));
        let hit = add_m0.get(k);
        if hit.is_none() {
            cons(sym("rec"), k)
        } else {
            cons(sym("hit"), hit)
        }
    } else if ((op == "l.val.bits") && pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("var"))) {
        let vn = xa_air_v_op_arg1(head(args));
        let fs = xa_air_v_val_facts(vn, valtbl);
        if (!(al_truthy(&(xa_air_v_has_fact_p(fs, "fix"))))) {
            None
        } else {
            let k = concat("vb:", vn);
            let hit = add_m0.get(k);
            if hit.is_none() {
                cons(sym("rec"), k)
            } else {
                cons(sym("hit"), hit)
            }
        }
    } else {
        xa_air_opt_r2_dp_bw_mul_sub(op, args, valtbl, add_m0)
    }
}

/// ---- Shared Closed-World Candidate & Escape Scanner (AIR-H and AIR-L) ----
/// Mark any `(sym name)` / `(imm-sym name)` / `(sym-addr name)` or closure/raw data payload name in `stk` as escaped.
pub fn xa_air_ipa2_scan_data(stk: Val, esc_m: Val) -> Val {
    if stk.is_none() {
        esc_m
    } else {
        let x = head(stk);
        let r = tail(stk);
        if (!pairp(x)) {
            xa_air_ipa2_scan_data(r, esc_m)
        } else if ((al_eq(head(x), sym("sym")) ||
                al_eq(head(x), sym("imm-sym")) ||
                al_eq(head(x), sym("sym-addr"))) &&
            pairp(tail(x))) {
            xa_air_ipa2_scan_data(r, map_put(esc_m, head(tail(x)).to_string(), true))
        } else if (pairp(tail(x)) &&
            pairp(tail(tail(x))) &&
            al_truthy(&({
                let k = (nth(1, x)).to_string();
                ((k == "closure") || (k == "raw"))
            }))) {
            xa_air_ipa2_scan_data(r, xa_air_dbp_mark_facts(vec![nth(2, x)], esc_m))
        } else {
            xa_air_ipa2_scan_data(cons(head(x), cons(tail(x), r)), esc_m)
        }
    }
}

/// Mark any `imm-sym` (and its checked wproof partner, if a worker symbol) inside operand list `ops` as escaped.
// local
fn xa_air_ipa2_esc_ops(ops: Val, esc_m: Val) -> Val {
    if ops.is_none() {
        esc_m
    } else {
        let op = head(ops);
        let tg = (if pairp(op) { head(op) } else { None });
        if al_eq(tg, sym("imm-sym")) {
            let s = (nth(1, op)).to_string();
            let pt = xa_air_wproof_partner(s);
            let e1 = map_put(esc_m, s, true);
            xa_air_ipa2_esc_ops(tail(ops), (if pt.is_none() { e1 } else { map_put(e1, pt, true) }))
        } else if al_eq(tg, sym("blk-ref")) {
            xa_air_ipa2_esc_ops(xa_append_fast(nth(2, op), tail(ops)), esc_m)
        } else if al_eq(tg, sym("sw-arm")) {
            xa_air_ipa2_esc_ops(cons(nth(2, op), tail(ops)), esc_m)
        } else {
            xa_air_ipa2_esc_ops(tail(ops), esc_m)
        }
    }
}

/// Scan instructions of one block for symbol escapes and direct call targets.
// local
fn xa_air_ipa2_scan_insts(insts: Val, i: i64, n: i64, esc_m: Val, called_m: Val) -> Val {
    if (i >= n) {
        cons(esc_m, called_m)
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let args = xa_air_inst_args(ins);
        if (((op == "call") || (op == "call.u")) &&
            pairp(args) &&
            al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))) {
            let tgt = xa_air_v_op_arg1(head(args)).to_string();
            xa_air_ipa2_scan_insts(insts, al_wrap((i + 1)), n, xa_air_ipa2_esc_ops(tail(args), esc_m), map_put(called_m, tgt, true))
        } else {
            xa_air_ipa2_scan_insts(insts, al_wrap((i + 1)), n, xa_air_ipa2_esc_ops(args, esc_m), called_m)
        }
    }
}

/// Scan all blocks of one function for symbol escapes and direct call/tailcall targets.
// local
fn xa_air_ipa2_scan_blks(blks: Val, b: i64, nb: i64, esc_m: Val, called_m: Val) -> Val {
    if (b >= nb) {
        cons(esc_m, called_m)
    } else {
        let blk = al_vec_ref(blks, b);
        let insts = xa_air_blk_insts(blk);
        let ir = xa_air_ipa2_scan_insts(insts, 0, insts.len(), esc_m, called_m);
        let tm = xa_air_blk_term(blk);
        let top = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
        let targs = (if tm.is_none() { None } else { xa_air_term_args(tm) });
        if (((top == "tailcall") || (top == "tailcall.u")) &&
            pairp(targs) &&
            al_eq(xa_air_v_op_tag(head(targs)), sym("imm-sym"))) {
            let tgt = xa_air_v_op_arg1(head(targs)).to_string();
            xa_air_ipa2_scan_blks(blks, al_wrap((b + 1)), nb, xa_air_ipa2_esc_ops(tail(targs), head(ir)), map_put(tail(ir), tgt, true))
        } else {
            xa_air_ipa2_scan_blks(blks, al_wrap((b + 1)), nb, xa_air_ipa2_esc_ops(targs, head(ir)), tail(ir))
        }
    }
}

/// Scan all functions for escapes and direct call targets.
// local
fn xa_air_ipa2_scan_fns(fns: Val, esc_m: Val, called_m: Val) -> Val {
    if fns.is_none() {
        cons(esc_m, called_m)
    } else {
        let blks = xa_air_fn_blocks(head(fns));
        let r = xa_air_ipa2_scan_blks(blks, 0, blks.len(), esc_m, called_m);
        xa_air_ipa2_scan_fns(tail(fns), head(r), tail(r))
    }
}

/// True when `fn` is a non-escaping `mod-local` (or `ipa-owner` / PTW twin) candidate called directly.
// local
fn xa_air_ipa2_cand_p(fn_: Val, esc_m: Val, called_m: Val) -> Val {
    let nm = xa_air_fn_name(fn_).to_string();
    let attrs = xa_air_fn_attrs(fn_);
    let blks = xa_air_fn_blocks(fn_);
    if (blks.len() > 0) {
        if al_truthy(&(al_or(
                xa_air_v_has_attr_p(attrs, "mod-local"),
                || (!((xa_air_v_get_attr(attrs, "ipa-owner")).is_none()))
            ))) {
            (
                (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "entry"))))) &&
                (
                    (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "ffi-export"))))) &&
                    (
                        (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "isr"))))) &&
                        (
                            (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "no-tc"))))) &&
                            (
                                (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "noguard"))))) &&
                                ((!esc_m.contains_key(nm)) && called_m.contains_key(nm))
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
}

/// Build map of eligible candidate function names -> fn.
// local
fn xa_air_ipa2_build_cands(fns: Val, esc_m: Val, called_m: Val, cands: Val) -> Val {
    if fns.is_none() {
        cands
    } else {
        let fn_ = head(fns);
        xa_air_ipa2_build_cands(tail(fns), esc_m, called_m, if al_truthy(&(xa_air_ipa2_cand_p(fn_, esc_m, called_m))) {
            map_put(cands, xa_air_fn_name(fn_).to_string(), fn_)
        } else {
            cands
        })
    }
}

/// ---- 1. Closed-World AIR-H Proper-List (`plist`) GFP ----
/// Seed optimistic `t` for candidate val params, candidate returns, and non-handler val block params.
// local
fn xa_air_ipa_pl_seed_params(ps: Val, key_pfx: Val, idx: i64, pm: Val) -> Val {
    if ps.is_none() {
        pm
    } else {
        let p = head(ps);
        xa_air_ipa_pl_seed_params(tail(ps), key_pfx, al_wrap((idx + 1)), if (xa_air_v_param_type(p).to_string() == "val") {
            map_put(pm, concat(key_pfx, idx.to_string()), true)
        } else {
            pm
        })
    }
}

/// Seed optimistic `bpl` entries for blocks `b..nb-1` of function `nm` (never handler or `h.case`/`inst-tgts` blocks).
// local
fn xa_air_ipa_pl_seed_blks(nm: Val, blks: Val, b: i64, nb: i64, inst_tgts: Val, bpl: Val) -> Val {
    if (b >= nb) {
        bpl
    } else {
        let blk = al_vec_ref(blks, b);
        let bn = xa_air_blk_name(blk).to_string();
        let nbpl = if ((b == 0) ||
                al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))) ||
                inst_tgts.contains_key(bn)) {
            bpl
        } else {
            xa_air_ipa_pl_seed_params(xa_air_blk_params(blk), concat(nm, ":", concat(bn, ":")), 0, bpl)
        };
        xa_air_ipa_pl_seed_blks(nm, blks, al_wrap((b + 1)), nb, inst_tgts, nbpl)
    }
}

/// Seed initial optimistic `(param-pl ret-pl bpl)` across all functions, honoring `rpos` `(rpo . inst-tgts)` maps.
// local
fn xa_air_ipa_pl_seed_fns(fns: Val, rpos: Val, cands: Val, ppl: Val, rpl: Val, bpl: Val) -> Val {
    if fns.is_none() {
        vec![ppl, rpl, bpl]
    } else {
        let fn_ = head(fns);
        let nm = xa_air_fn_name(fn_).to_string();
        let blks = xa_air_fn_blocks(fn_);
        let nb = blks.len();
        let ri = rpos.get(nm);
        let it = (if pairp(ri) { tail(ri) } else { HashMap::new() });
        let b0_it = ((nb > 0) && it.contains_key(xa_air_blk_name(blks[0]).to_string()));
        let is_c = (cands.contains_key(nm) && (!al_truthy(&(b0_it))));
        let ppl1 = if al_truthy(&(is_c)) {
            xa_air_ipa_pl_seed_params(xa_air_fn_params(fn_), concat(nm, ":"), 0, ppl)
        } else {
            ppl
        };
        let rpl1 = if (al_truthy(&(is_c)) &&
                (xa_list_len(xa_air_fn_rets(fn_)) == 1) &&
                (head(xa_air_fn_rets(fn_)).to_string() == "val")) {
            map_put(rpl, nm, true)
        } else {
            rpl
        };
        let bpl1 = xa_air_ipa_pl_seed_blks(nm, blks, 0, nb, it, bpl);
        xa_air_ipa_pl_seed_fns(tail(fns), rpos, cands, ppl1, rpl1, bpl1)
    }
}

/// True when operand `op` is proven proper-list under local `lm`.
// local
fn xa_air_ipa_pl_op_p(op: Val, lm: Val) -> Val {
    let tg = xa_air_v_op_tag(op);
    if al_eq(tg, sym("imm-nil")) {
        true
    } else if al_eq(tg, sym("var")) {
        (!lm.get(xa_air_v_op_arg1(op)).is_none())
    } else {
        None
    }
}

/// Load block `b`'s entry params into local `lm` from frozen `ppl`/`bpl`.
// local
fn xa_air_ipa_pl_load_bp(ps: Val, key_pfx: Val, idx: i64, src_m: Val, lm: Val) -> Val {
    if ps.is_none() {
        lm
    } else {
        let p = head(ps);
        xa_air_ipa_pl_load_bp(tail(ps), key_pfx, al_wrap((idx + 1)), src_m, if (!((src_m.get(concat(key_pfx, idx.to_string()))).is_none())) {
            map_put(lm, xa_air_v_param_name(p), true)
        } else {
            lm
        })
    }
}

/// Prune target key-prefix entries for any arg in `args` not proven `plist` in `lm`.
// local
fn xa_air_ipa_pl_check_args(args: Val, key_pfx: Val, idx: i64, arity: i64, lm: Val, m: Val, chg: Val) -> Val {
    if (idx >= arity) {
        cons(m, chg)
    } else {
        let k = concat(key_pfx, idx.to_string());
        let ok = (if pairp(args) { xa_air_ipa_pl_op_p(head(args), lm) } else { None });
        let was = (!m.get(k).is_none());
        xa_air_ipa_pl_check_args((if pairp(args) { tail(args) } else { None }), key_pfx, al_wrap((idx + 1)), arity, lm, (if (al_truthy(&(was)) && (!al_truthy(&(ok)))) { map_del(m, k) } else { m }), if al_truthy(&(chg)) {
            chg
        } else {
            (if al_truthy(&(was)) { (!al_truthy(&(ok))) } else { None })
        })
    }
}

/// Prune `plist` param facts on candidate `tgt` and, for a W13-C worker symbol, its checked fallback partner.
// local
fn xa_air_ipa_pl_check_site(tgt: Val, args: Val, cands: Val, lm: Val, nppl: Val, chg: Val) -> Val {
    let cfn = cands.get(tgt);
    let pr1 = if cfn.is_none() {
        cons(nppl, chg)
    } else {
        xa_air_ipa_pl_check_args(args, concat(tgt, ":"), 0, xa_list_len(xa_air_fn_params(cfn)), lm, nppl, chg)
    };
    let pt = xa_air_wproof_partner(tgt);
    let pfn = (if pt.is_none() { None } else { cands.get(pt) });
    if pfn.is_none() {
        pr1
    } else {
        xa_air_ipa_pl_check_args(args, concat(pt, ":"), 0, xa_list_len(xa_air_fn_params(pfn)), lm, head(pr1), tail(pr1))
    }
}

/// Transfer one block's instructions for `plist` GFP, pruning callee params in `nppl`.
// local
fn xa_air_ipa_pl_insts(insts: Val, i: i64, n: i64, cands: Val, rpl: Val, lm: Val, nppl: Val, chg: Val) -> Val {
    if (i >= n) {
        vec![lm, nppl, chg]
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let args = xa_air_inst_args(ins);
        let dsts = xa_air_inst_dsts(ins);
        let one = (pairp(dsts) && tail(dsts).is_none());
        let d0 = (if al_truthy(&(one)) { xa_air_v_dst_name(head(dsts)) } else { None });
        let is_call = (
            ((op == "call") || (op == "call.u")) &&
            (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")))
        );
        let tgt = (if al_truthy(&(is_call)) { xa_air_v_op_arg1(head(args)).to_string() } else { None });
        let cfn = (if tgt.is_none() { None } else { cands.get(tgt) });
        let pr = if tgt.is_none() {
            cons(nppl, chg)
        } else {
            xa_air_ipa_pl_check_site(tgt, tail(args), cands, lm, nppl, chg)
        };
        let is_pl = (if (!al_truthy(&(one))) { None } else { (if ((op == "h.const") && pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-nil"))) { true } else { (if ((op == "h.cons") && pairp(args) && pairp(tail(args))) { xa_air_ipa_pl_op_p(nth(1, args), lm) } else { (if (((op == "h.cdr") || (op == "h.refine")) && pairp(args)) { xa_air_ipa_pl_op_p(head(args), lm) } else { (if (!cfn.is_none()) { (!rpl.get(tgt).is_none()) } else { None }) }) }) }) });
        xa_air_ipa_pl_insts(insts, al_wrap((i + 1)), n, cands, rpl, (if al_truthy(&(is_pl)) { map_put(lm, d0, true) } else { lm }), head(pr), tail(pr))
    }
}

/// Prune `nppl` (for block-0 back-edges!) and `nbpl` across all `blk-ref`/`sw-arm` outgoing edges in `ops`.
// local
fn xa_air_ipa_pl_term_edges(nm: Val, ops: Val, blkidx: Val, blks: Val, lm: Val, nppl: Val, nbpl: Val, chg: Val) -> Val {
    if ops.is_none() {
        vec![nppl, nbpl, chg]
    } else {
        let op = head(ops);
        let tg = xa_air_v_op_tag(op);
        if al_eq(tg, sym("blk-ref")) {
            let tbn = xa_air_v_op_arg1(op).to_string();
            let tbi = blkidx.get(tbn);
            let targs = nth(2, op);
            if tbi.is_none() {
                xa_air_ipa_pl_term_edges(nm, tail(ops), blkidx, blks, lm, nppl, nbpl, chg)
            } else if (tbi == 0) {
                let pr = xa_air_ipa_pl_check_args(targs, concat(nm, ":"), 0, xa_list_len(xa_air_blk_params(blks[0])), lm, nppl, chg);
                xa_air_ipa_pl_term_edges(nm, tail(ops), blkidx, blks, lm, head(pr), nbpl, tail(pr))
            } else {
                let pr = xa_air_ipa_pl_check_args(targs, concat(nm, ":", concat(tbn, ":")), 0, xa_list_len(xa_air_blk_params(al_vec_ref(blks, tbi))), lm, nbpl, chg);
                xa_air_ipa_pl_term_edges(nm, tail(ops), blkidx, blks, lm, nppl, head(pr), tail(pr))
            }
        } else if al_eq(tg, sym("sw-arm")) {
            xa_air_ipa_pl_term_edges(nm, cons(nth(2, op), tail(ops)), blkidx, blks, lm, nppl, nbpl, chg)
        } else {
            xa_air_ipa_pl_term_edges(nm, tail(ops), blkidx, blks, lm, nppl, nbpl, chg)
        }
    }
}

/// Transfer one block (and its terminator) during one `plist` GFP round.
// local
fn xa_air_ipa_pl_blk(fn_: Val, b: Val, cands: Val, ppl: Val, rpl: Val, bpl: Val, nppl: Val, nrpl: Val, nbpl: Val, chg: Val, lm: Val) -> Val {
    let nm = xa_air_fn_name(fn_).to_string();
    let blks = xa_air_fn_blocks(fn_);
    let blk = al_vec_ref(blks, b);
    let bp = xa_air_blk_params(blk);
    let pfx = if (b == 0) {
        concat(nm, ":")
    } else {
        concat(nm, ":", concat(xa_air_blk_name(blk).to_string(), ":"))
    };
    let lm0 = xa_air_ipa_pl_load_bp(bp, pfx, 0, (if (b == 0) { ppl } else { bpl }), lm);
    let insts = xa_air_blk_insts(blk);
    let ir = xa_air_ipa_pl_insts(insts, 0, insts.len(), cands, rpl, lm0, nppl, chg);
    let lm1 = nth(0, ir);
    let np1 = nth(1, ir);
    let ch1 = nth(2, ir);
    let tm = xa_air_blk_term(blk);
    let top = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
    let targs = (if tm.is_none() { None } else { xa_air_term_args(tm) });
    let er = xa_air_ipa_pl_term_edges(nm, targs, xa_air_fn_blkidx(fn_), blks, lm1, np1, nbpl, ch1);
    let np2 = nth(0, er);
    let nb1 = nth(1, er);
    let ch2 = nth(2, er);
    let is_tc = (
        ((top == "tailcall") || (top == "tailcall.u")) &&
        (pairp(targs) && al_eq(xa_air_v_op_tag(head(targs)), sym("imm-sym")))
    );
    let tgt = (if al_truthy(&(is_tc)) { xa_air_v_op_arg1(head(targs)).to_string() } else { None });
    let cfn = (if tgt.is_none() { None } else { cands.get(tgt) });
    let tc_pr = if tgt.is_none() {
        cons(np2, ch2)
    } else {
        xa_air_ipa_pl_check_site(tgt, tail(targs), cands, lm1, np2, ch2)
    };
    let was_r = (!nrpl.get(nm).is_none());
    let bad_r = if al_truthy(&(was_r)) {
        (if (top == "ret") { (!(pairp(targs) && tail(targs).is_none() && al_truthy(&(xa_air_ipa_pl_op_p(head(targs), lm1))))) } else { (if al_truthy(&(is_tc)) { (cfn.is_none() || rpl.get(tgt).is_none()) } else { (if ((top == "jump") ||
            (top == "br") ||
            (top == "switch") ||
            (top == "trap") ||
            (top == "unreachable") ||
            (top == "")) { None } else { true }) }) })
    } else {
        None
    };
    vec![
        lm1,
        head(tc_pr),
        (if al_truthy(&(bad_r)) { map_del(nrpl, nm) } else { nrpl }),
        nb1,
        al_or(tail(tc_pr), || bad_r)
    ]
}

/// Transfer all blocks of one function in RPO order for one `plist` GFP round.
// local
fn xa_air_ipa_pl_fn_rpo(fn_: Val, rpo: Val, cands: Val, ppl: Val, rpl: Val, bpl: Val, nppl: Val, nrpl: Val, nbpl: Val, chg: Val, lm: Val) -> Val {
    if rpo.is_none() {
        vec![nppl, nrpl, nbpl, chg]
    } else {
        let r = xa_air_ipa_pl_blk(fn_, head(rpo), cands, ppl, rpl, bpl, nppl, nrpl, nbpl, chg, lm);
        xa_air_ipa_pl_fn_rpo(fn_, tail(rpo), cands, ppl, rpl, bpl, nth(1, r), nth(2, r), nth(3, r), nth(4, r), nth(0, r))
    }
}

/// One synchronous GFP round over all module functions.
// local
fn xa_air_ipa_pl_round(fns: Val, rpos: Val, cands: Val, ppl: Val, rpl: Val, bpl: Val, nppl: Val, nrpl: Val, nbpl: Val, chg: Val) -> Val {
    if fns.is_none() {
        vec![nppl, nrpl, nbpl, chg]
    } else {
        let fn_ = head(fns);
        let nm = xa_air_fn_name(fn_).to_string();
        let ri = rpos.get(nm);
        let rpo = (if pairp(ri) { head(ri) } else { None });
        let r = if rpo.is_none() {
            vec![nppl, nrpl, nbpl, chg]
        } else {
            xa_air_ipa_pl_fn_rpo(fn_, rpo, cands, ppl, rpl, bpl, nppl, nrpl, nbpl, chg, HashMap::new())
        };
        xa_air_ipa_pl_round(tail(fns), rpos, cands, ppl, rpl, bpl, nth(0, r), nth(1, r), nth(2, r), nth(3, r))
    }
}

/// Build map `fn-name -> (rpo . inst-tgts)` (including handler AND `h.case`-reachable blocks!) once before the GFP loop.
// local
fn xa_air_ipa_pl_rpos(fns: Val, acc: Val) -> Val {
    if fns.is_none() {
        acc
    } else {
        let fn_ = head(fns);
        let blks = xa_air_fn_blocks(fn_);
        let nb = blks.len();
        xa_air_ipa_pl_rpos(tail(fns), if (nb == 0) {
            acc
        } else {
            {
                let it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, HashMap::new());
                let scan_i = al_or(xa_air_opt_has_handler_p(blks, 0, nb), || (it.len() > 0));
                map_put(acc, xa_air_fn_name(fn_).to_string(), cons(head(xa_air_opt_blks_rpo_opt(blks, xa_air_fn_blkidx(fn_), scan_i)), it))
            }
        })
    }
}

/// Run synchronous `plist` GFP up to 12 rounds; fail-closed returning nil if unconverged.
// local
fn xa_air_ipa_pl_gfp(fns: Val, rpos: Val, cands: Val, ppl: Val, rpl: Val, bpl: Val, rem: i64) -> Val {
    if (rem <= 0) {
        None
    } else {
        let r = xa_air_ipa_pl_round(fns, rpos, cands, ppl, rpl, bpl, ppl, rpl, bpl, None);
        if al_truthy(&(nth(3, r))) {
            xa_air_ipa_pl_gfp(fns, rpos, cands, nth(0, r), nth(1, r), nth(2, r), al_wrap((rem - 1)))
        } else {
            vec![nth(0, r), nth(1, r), nth(2, r)]
        }
    }
}

/// Add `(kind list)` fact to param list `ps` for indices marked in `src-m` under `key-pfx`.
// local
fn xa_air_ipa_pl_stamp_ps(ps: Val, key_pfx: Val, idx: i64, src_m: Val, acc: Val, chg: Val) -> Val {
    if ps.is_none() {
        cons(reverse(acc), chg)
    } else {
        let p = head(ps);
        let k = concat(key_pfx, idx.to_string());
        let fs = xa_air_v_param_facts(p);
        let add_p = (
            (!src_m.get(k).is_none()) &&
            (
                (!(al_truthy(&(xa_air_sbb_has_kind_p(fs, "list"))))) &&
                (!(al_truthy(&(xa_air_sbb_has_kind_p(fs, "pair")))))
            )
        );
        xa_air_ipa_pl_stamp_ps(tail(ps), key_pfx, al_wrap((idx + 1)), src_m, cons(
            if al_truthy(&(add_p)) {
                vec![xa_air_v_param_name(p), xa_air_v_param_type(p), cons(vec!["kind", "list"], fs)]
            } else {
                p
            },
            acc
        ), (if al_truthy(&(chg)) { chg } else { add_p }))
    }
}

/// Stamp `(kind list)` on proven-`plist` `h.cdr` instructions in one block.
// local
fn xa_air_ipa_pl_rw_insts(insts: Val, i: i64, n: i64, cands: Val, rpl: Val, lm: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        vec![lm, (if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { insts }), chg]
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let args = xa_air_inst_args(ins);
        let dsts = xa_air_inst_dsts(ins);
        let one = (pairp(dsts) && tail(dsts).is_none());
        let d0 = (if al_truthy(&(one)) { xa_air_v_dst_name(head(dsts)) } else { None });
        let is_call = (
            ((op == "call") || (op == "call.u")) &&
            (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")))
        );
        let tgt = (if al_truthy(&(is_call)) { xa_air_v_op_arg1(head(args)).to_string() } else { None });
        let is_pl = (if (!al_truthy(&(one))) { None } else { (if ((op == "h.const") && pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-nil"))) { true } else { (if ((op == "h.cons") && pairp(args) && pairp(tail(args))) { xa_air_ipa_pl_op_p(nth(1, args), lm) } else { (if (((op == "h.cdr") || (op == "h.refine")) && pairp(args)) { xa_air_ipa_pl_op_p(head(args), lm) } else { (if ((!tgt.is_none()) && cands.contains_key(tgt)) { (!rpl.get(tgt).is_none()) } else { None }) }) }) }) });
        let fs = xa_air_inst_facts(ins);
        let stamp_p = if al_truthy(&(is_pl)) {
            (
                (op == "h.cdr") &&
                (
                    (!(al_truthy(&(xa_air_sbb_has_kind_p(fs, "list"))))) &&
                    (!(al_truthy(&(xa_air_sbb_has_kind_p(fs, "pair")))))
                )
            )
        } else {
            None
        };
        let nins = if al_truthy(&(stamp_p)) {
            xa_air_mk_inst(
                dsts,
                xa_air_inst_op(ins),
                args,
                cons(vec!["kind", "list"], fs),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            )
        } else {
            ins
        };
        let nacc = (if al_truthy(&(chg)) { cons(nins, acc) } else { (if al_truthy(&(stamp_p)) { cons(nins, xa_air_opt_gvn_prefix(insts, 0, i, None)) } else { None }) });
        xa_air_ipa_pl_rw_insts(insts, al_wrap((i + 1)), n, cands, rpl, (if al_truthy(&(is_pl)) { map_put(lm, d0, true) } else { lm }), nacc, (if al_truthy(&(chg)) { chg } else { stamp_p }))
    }
}

/// Rewrite all blocks of one function with converged `plist` facts.
// local
fn xa_air_ipa_pl_rw_fn(fn_: Val, rpo: Val, cands: Val, ppl: Val, rpl: Val, bpl: Val) -> Val {
    let nm = xa_air_fn_name(fn_).to_string();
    let blks = xa_air_fn_blocks(fn_);
    let nb = blks.len();
    let fp_r = if cands.contains_key(nm) {
        xa_air_ipa_pl_stamp_ps(xa_air_fn_params(fn_), concat(nm, ":"), 0, ppl, None, None)
    } else {
        cons(xa_air_fn_params(fn_), None)
    };
    let edits = xa_air_ipa_pl_rw_blks(nm, blks, rpo, cands, ppl, rpl, bpl, HashMap::new(), HashMap::new(), None);
    if ((!al_truthy(&(tail(fp_r)))) && (head(edits).len() == 0)) {
        fn_
    } else {
        let nblks = if (head(edits).len() == 0) {
            blks
        } else {
            xa_air_opt_h_merge_blks(blks, 0, nb, head(edits), None)
        };
        let fn1 = xa_air_mk_fn(
            xa_air_fn_name(fn_),
            head(fp_r),
            xa_air_fn_rets(fn_),
            xa_air_fn_effects(fn_),
            xa_air_fn_caps(fn_),
            nblks,
            HashMap::new(),
            None,
            HashMap::new(),
            xa_air_fn_attrs(fn_)
        );
        xa_air_opt_rebuild_fn(fn1, nblks)
    }
}

/// RPO rewrite loop over blocks of `nm`.
// local
fn xa_air_ipa_pl_rw_blks(nm: Val, blks: Val, rpo: Val, cands: Val, ppl: Val, rpl: Val, bpl: Val, lm: Val, edits: Val, chg: Val) -> Val {
    if rpo.is_none() {
        cons(edits, chg)
    } else {
        let b = head(rpo);
        let blk = al_vec_ref(blks, b);
        let pfx = if (b == 0) {
            concat(nm, ":")
        } else {
            concat(nm, ":", concat(xa_air_blk_name(blk).to_string(), ":"))
        };
        let src_m = (if (b == 0) { ppl } else { bpl });
        let bp_r = xa_air_ipa_pl_stamp_ps(xa_air_blk_params(blk), pfx, 0, src_m, None, None);
        let lm0 = xa_air_ipa_pl_load_bp(xa_air_blk_params(blk), pfx, 0, src_m, lm);
        let insts = xa_air_blk_insts(blk);
        let ir = xa_air_ipa_pl_rw_insts(insts, 0, insts.len(), cands, rpl, lm0, None, None);
        let bchg = al_or(tail(bp_r), || nth(2, ir));
        let ned = if al_truthy(&(bchg)) {
            map_put(edits, b, xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                head(bp_r),
                nth(1, ir),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            ))
        } else {
            edits
        };
        xa_air_ipa_pl_rw_blks(nm, blks, tail(rpo), cands, ppl, rpl, bpl, nth(0, ir), ned, (if al_truthy(&(chg)) { chg } else { bchg }))
    }
}

/// Apply `xa-air-ipa-pl-rw-fn` over all module functions.
// local
fn xa_air_ipa_pl_apply_fns(fns: Val, rpos: Val, cands: Val, ppl: Val, rpl: Val, bpl: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else {
        let fn_ = head(fns);
        let ri = rpos.get(xa_air_fn_name(fn_).to_string());
        let rpo = (if pairp(ri) { head(ri) } else { None });
        xa_air_ipa_pl_apply_fns(tail(fns), rpos, cands, ppl, rpl, bpl, cons((if rpo.is_none() { fn_ } else { xa_air_ipa_pl_rw_fn(fn_, rpo, cands, ppl, rpl, bpl) }), acc))
    }
}

/// Whole-module AIR-H proper-list GFP pass: stamps `(kind list)` onto proven proper-list params and `h.cdr` results,
/// honoring module-data symbol escapes from `data-kinds` and abnormal `h.case`/handler control flow.
pub fn xa_air_ipa_plist_mod(funcs: Val, data_kinds: Val) -> Val {
    if funcs.is_none() {
        funcs
    } else {
        let esc0 = if data_kinds.is_none() {
            HashMap::new()
        } else {
            {
                let de = data_kinds.get(sym("data-esc"));
                if de.is_none() {
                    HashMap::new()
                } else {
                    de
                }
            }
        };
        let sc = xa_air_ipa2_scan_fns(funcs, esc0, HashMap::new());
        let cands = xa_air_ipa2_build_cands(funcs, head(sc), tail(sc), HashMap::new());
        if (cands.len() == 0) {
            funcs
        } else {
            let rpos = xa_air_ipa_pl_rpos(funcs, HashMap::new());
            let sd = xa_air_ipa_pl_seed_fns(funcs, rpos, cands, HashMap::new(), HashMap::new(), HashMap::new());
            let fxp = xa_air_ipa_pl_gfp(funcs, rpos, cands, nth(0, sd), nth(1, sd), nth(2, sd), 12);
            if fxp.is_none() {
                funcs
            } else {
                xa_air_ipa_pl_apply_fns(funcs, rpos, cands, nth(0, fxp), nth(1, fxp), nth(2, fxp), None)
            }
        }
    }
}

/// ---- 2. Closed-World AIR-L Exact Vector Length `(len-is K)` + Interval `(range lo hi)` IPA ----
/// True when `rtn` is a runtime vector constructor taking length `n` as arg1.
// local
fn xa_air_ipa_lr_make_rt_p(rtn: Val) -> Val {
    (
        (rtn == "rt_b_vec_make") ||
        (
            (rtn == "rt_b_i64_vec_make") ||
            (
                (rtn == "rt_b_i32_vec_make") ||
                ((rtn == "rt_b_f64_vec_make") || ((rtn == "rt_b_f32_vec_make") || (rtn == "rt_b_u8_vec_make")))
            )
        )
    )
}

/// True when `rtn` is a runtime vector element setter/mutator preserving arg0's exact length.
// local
fn xa_air_ipa_lr_set_rt_p(rtn: Val) -> Val {
    if (rtn == "rt_b_vec_set") {
        true
    } else {
        (if (rtn == "rt_fbip_vec_set") { true } else { xa_air_opt_dp_len_pres_rt_p(rtn) })
    }
}

/// Meet two exact-length lattice values (`'top`, `(len . K)`, `'bot`).
// local
fn xa_air_ipa_lr_len_meet(a: Val, b: Val) -> Val {
    if (a.is_none() || al_eq(a, sym("top"))) {
        b
    } else if (b.is_none() || al_eq(b, sym("top"))) {
        a
    } else if (al_eq(a, sym("bot")) || al_eq(b, sym("bot"))) {
        sym("bot")
    } else if (pairp(a) && pairp(b) && (tail(a) == tail(b))) {
        a
    } else {
        sym("bot")
    }
}

/// Join two half-bounded signed intervals (`'bot` = unseen, `(lo . hi)` where `nil` = `±∞`, `'top` = `(-∞, +∞)`).
/// Sound directional widening sends any moving bound directly to `nil` (`±∞`), never a fake finite cap.
pub fn xa_air_ipa_lr_rng_join(a: Val, b: Val, widen_p: bool) -> Val {
    if (a.is_none() || al_eq(a, sym("bot"))) {
        b
    } else if (b.is_none() || al_eq(b, sym("bot"))) {
        a
    } else if (al_eq(a, sym("top")) || al_eq(b, sym("top"))) {
        sym("top")
    } else {
        let lo1 = head(a);
        let hi1 = tail(a);
        let lo2 = head(b);
        let hi2 = tail(b);
        let lo_moved = (if lo1.is_none() { None } else { (if lo2.is_none() { true } else { (lo2 < lo1) }) });
        let hi_moved = (if hi1.is_none() { None } else { (if hi2.is_none() { true } else { (hi2 > hi1) }) });
        if ((!al_truthy(&(lo_moved))) && (!al_truthy(&(hi_moved)))) {
            a
        } else {
            let nlo = (if (lo1.is_none() || lo2.is_none()) { None } else { (if al_truthy(&(lo_moved)) { if al_truthy(&(widen_p)) {
                (if (lo2 >= -1048576) { -1048576 } else { (if (lo2 >= -2147483648) { -2147483648 } else { (if (lo2 >= -1152921504606846976) { -1152921504606846976 } else { None }) }) })
            } else {
                lo2
            } } else { lo1 }) });
            let nhi = (if (hi1.is_none() || hi2.is_none()) { None } else { (if al_truthy(&(hi_moved)) { if al_truthy(&(widen_p)) {
                (if (hi2 <= 1048576) { 1048576 } else { (if (hi2 <= 2147483647) { 2147483647 } else { (if (hi2 <= 1152921504606846975) { 1152921504606846975 } else { None }) }) })
            } else {
                hi2
            } } else { hi1 }) });
            if (nlo.is_none() && nhi.is_none()) {
                sym("top")
            } else {
                cons(nlo, nhi)
            }
        }
    }
}

/// True when half-bounded interval `v` has finite `lo <= hi` (or at least one side unbounded).
pub fn xa_air_ipa_lr_rng_ok_p(lo: Val, hi: Val) -> Val {
    ((!(lo.is_none() && hi.is_none())) && (lo.is_none() || (hi.is_none() || (lo <= hi))))
}

/// Shift a bounded interval `(lo . hi)` by constant `k`; returns nil (`'top`) if either input bound is `nil`
/// (unbounded) or either shifted bound leaves `±2^62`, preventing 64-bit wraparound from leaving a false half-bound.
// local
fn xa_air_ipa_lr_shift_rng(r: Val, k: Val) -> Val {
    if (head(r).is_none() || tail(r).is_none()) {
        None
    } else {
        let lo0 = (head(r) + k);
        let hi0 = (tail(r) + k);
        if ((lo0 >= -4611686018427387904) && (hi0 <= 4611686018427387903)) {
            cons(lo0, hi0)
        } else {
            None
        }
    }
}

/// Intersect two half-bounded intervals `(lo0 . hi0)` and `(lo1 . hi1)`.
// local
fn xa_air_ipa_lr_inter_rng(v0: Val, v1: Val) -> Val {
    let lo = (if head(v0).is_none() { head(v1) } else { (if head(v1).is_none() { head(v0) } else { (if (head(v0) > head(v1)) { head(v0) } else { head(v1) }) }) });
    let hi = (if tail(v0).is_none() { tail(v1) } else { (if tail(v1).is_none() { tail(v0) } else { (if (tail(v0) < tail(v1)) { tail(v0) } else { tail(v1) }) }) });
    if al_truthy(&(xa_air_ipa_lr_rng_ok_p(lo, hi))) {
        cons(lo, hi)
    } else {
        v0
    }
}

/// Evaluate an `i64` operand's half-bounded signed interval under `rm` and `addk-m` (`'bot`, `(lo . hi)`, or `'top`).
// local
fn xa_air_ipa_lr_i64_rng(op: Val, rm: Val, addk_m: Val) -> Val {
    let tg = xa_air_v_op_tag(op);
    if al_eq(tg, sym("imm-i")) {
        let k = xa_air_v_op_arg1(op);
        if (numberp(k) && (!f64p(k))) {
            cons(k, k)
        } else {
            sym("top")
        }
    } else if al_eq(tg, sym("var")) {
        let vn = xa_air_v_op_arg1(op);
        let v0 = rm.get(vn);
        let ak = (if addk_m.is_none() { None } else { addk_m.get(vn) });
        let v1 = if ak.is_none() {
            None
        } else {
            {
                let br = rm.get(head(ak));
                if al_eq(br, sym("bot")) {
                    sym("bot")
                } else if pairp(br) {
                    xa_air_ipa_lr_shift_rng(br, tail(ak))
                } else {
                    None
                }
            }
        };
        if (al_eq(v0, sym("bot")) || al_eq(v1, sym("bot"))) {
            sym("bot")
        } else if (pairp(v0) && pairp(v1)) {
            xa_air_ipa_lr_inter_rng(v0, v1)
        } else if pairp(v1) {
            v1
        } else if pairp(v0) {
            v0
        } else {
            sym("top")
        }
    } else {
        sym("top")
    }
}

/// Evaluate a `val` fixnum operand's half-bounded untagged integer interval (`'bot`, `(lo . hi)`, or `'top`) under `vrm`.
pub fn xa_air_ipa_lr_val_rng(op: Val, vrm: Val) -> Val {
    if al_eq(xa_air_v_op_tag(op), sym("var")) {
        let v = vrm.get(xa_air_v_op_arg1(op));
        if al_eq(v, sym("bot")) {
            sym("bot")
        } else if pairp(v) {
            v
        } else {
            sym("top")
        }
    } else {
        sym("top")
    }
}

/// Evaluate a `val` vector operand's exact length lattice value under `lm`.
// local
fn xa_air_ipa_lr_val_len(op: Val, lm: Val) -> Val {
    if al_eq(xa_air_v_op_tag(op), sym("var")) {
        let v = lm.get(xa_air_v_op_arg1(op));
        if v.is_none() {
            sym("bot")
        } else {
            v
        }
    } else {
        sym("bot")
    }
}

/// Refine half-bounded interval `rm` along true (`pol=t`) or false (`pol=nil`) branch edge of `(op a b)`.
/// Never fabricates a finite bound on an unbounded (`nil`) side except from an explicit comparison bound.
pub fn xa_air_ipa_lr_edge_rm(ci: Val, pol: Val, rm: Val, addk_m: Val) -> Val {
    if (!pairp(ci)) {
        rm
    } else {
        let op0 = nth(0, ci);
        let op = (if al_truthy(&(pol)) { op0 } else { (if (op0 == "l.lt") { "l.ge" } else { (if (op0 == "l.ge") { "l.lt" } else { (if (op0 == "l.le") { "l.gt" } else { (if (op0 == "l.gt") { "l.le" } else { (if (op0 == "l.eq") { "l.ne" } else { (if (op0 == "l.ne") { "l.eq" } else { "" }) }) }) }) }) }) });
        let a = nth(1, ci);
        let b = nth(2, ci);
        let ra = xa_air_ipa_lr_i64_rng(a, rm, addk_m);
        let rb = xa_air_ipa_lr_i64_rng(b, rm, addk_m);
        let av = (if al_eq(xa_air_v_op_tag(a), sym("var")) { xa_air_v_op_arg1(a) } else { None });
        let bv = (if al_eq(xa_air_v_op_tag(b), sym("var")) { xa_air_v_op_arg1(b) } else { None });
        if ((op == "") || al_eq(ra, sym("bot")) || al_eq(rb, sym("bot")) || (av.is_none() && bv.is_none())) {
            rm
        } else if ((!av.is_none()) && pairp(rb)) {
            let lo0 = (if pairp(ra) { head(ra) } else { None });
            let hi0 = (if pairp(ra) { tail(ra) } else { None });
            let blo = head(rb);
            let bhi = tail(rb);
            let nlo = (if (((op == "l.ge") || (op == "l.eq")) && (!blo.is_none())) { (if (lo0.is_none() || (blo > lo0)) { blo } else { lo0 }) } else { (if ((op == "l.gt") && (!blo.is_none()) && (blo < 4611686018427387903)) { {
                let tlo = (blo + 1);
                if (lo0.is_none() || (tlo > lo0)) {
                    tlo
                } else {
                    lo0
                }
            } } else { (if ((op == "l.ne") &&
                (!blo.is_none()) &&
                (!bhi.is_none()) &&
                (blo == bhi) &&
                (!lo0.is_none()) &&
                (lo0 == blo)) { (lo0 + 1) } else { lo0 }) }) });
            let nhi = (if (((op == "l.le") || (op == "l.eq")) && (!bhi.is_none())) { (if (hi0.is_none() || (bhi < hi0)) { bhi } else { hi0 }) } else { (if ((op == "l.lt") && (!bhi.is_none()) && (bhi > -4611686018427387904)) { {
                let thi = (bhi - 1);
                if (hi0.is_none() || (thi < hi0)) {
                    thi
                } else {
                    hi0
                }
            } } else { (if ((op == "l.ne") &&
                (!blo.is_none()) &&
                (!bhi.is_none()) &&
                (blo == bhi) &&
                (!hi0.is_none()) &&
                (hi0 == bhi)) { (hi0 - 1) } else { hi0 }) }) });
            if al_truthy(&(xa_air_ipa_lr_rng_ok_p(nlo, nhi))) {
                map_put(rm, av, cons(nlo, nhi))
            } else {
                rm
            }
        } else if ((!bv.is_none()) && pairp(ra)) {
            xa_air_ipa_lr_edge_rm(vec![
                (if (op == "l.lt") { "l.gt" } else { (if (op == "l.le") { "l.ge" } else { (if (op == "l.gt") { "l.lt" } else { (if (op == "l.ge") { "l.le" } else { op }) }) }) }),
                b,
                a
            ], true, rm, addk_m)
        } else {
            rm
        }
    }
}

/// Align finite endpoints of `l.val.bits(fix)` bounds in `rm` to multiples of 8 and propagate back to `vrm`.
// local
fn xa_air_ipa_lr_sync_one(an: Val, rm: Val, vbits_m: Val, vrm: Val) -> Val {
    let v1 = (if an.is_none() { None } else { vbits_m.get(an) });
    let r1 = (if v1.is_none() { None } else { rm.get(an) });
    if (!((!v1.is_none()) && pairp(r1))) {
        cons(rm, vrm)
    } else {
        let lo = (if head(r1).is_none() { None } else { xa_air_dp_sar_exact((head(r1) + 7), 3) });
        let hi = (if tail(r1).is_none() { None } else { xa_air_dp_sar_exact(tail(r1), 3) });
        if al_truthy(&(xa_air_ipa_lr_rng_ok_p(lo, hi))) {
            cons(
                map_put(rm, an, cons((if lo.is_none() { None } else { (lo * 8) }), (if hi.is_none() { None } else { (hi * 8) }))),
                map_put(vrm, v1, cons(lo, hi))
            )
        } else {
            cons(rm, vrm)
        }
    }
}

/// Sync both operands of comparison `ci` between `rm` and `vrm`, returning `(rm . vrm)`.
// local
fn xa_air_ipa_lr_sync_vrm(ci: Val, rm: Val, vbits_m: Val, vrm: Val) -> Val {
    if (!pairp(ci)) {
        cons(rm, vrm)
    } else {
        let a = nth(1, ci);
        let b = nth(2, ci);
        let an = (if al_eq(xa_air_v_op_tag(a), sym("var")) { xa_air_v_op_arg1(a) } else { None });
        let bn = (if al_eq(xa_air_v_op_tag(b), sym("var")) { xa_air_v_op_arg1(b) } else { None });
        let p1 = xa_air_ipa_lr_sync_one(an, rm, vbits_m, vrm);
        xa_air_ipa_lr_sync_one(bn, head(p1), vbits_m, tail(p1))
    }
}

/// Load block 0 entry params from frozen `(plen-m prng-m)` into `(lm vrm)`; unseen candidate params stay `'top`/`'bot`.
pub fn xa_air_ipa_lr_load_entry(nm: Val, is_cand: Val, ps: Val, idx: i64, plen_m: Val, prng_m: Val, lm: Val, vrm: Val) -> Val {
    if ps.is_none() {
        cons(lm, vrm)
    } else {
        let p = head(ps);
        let pn = xa_air_v_param_name(p);
        let pfs = xa_air_v_param_facts(p);
        let k = concat(nm, ":", idx.to_string());
        let lv = (if al_truthy(&(is_cand)) { plen_m.get(k) } else { None });
        let rv = (if al_truthy(&(is_cand)) { prng_m.get(k) } else { None });
        let lm1 = (if (pairp(lv) && al_eq(head(lv), sym("len"))) { map_put(lm, pn, lv) } else { (if (al_truthy(&(is_cand)) &&
            (lv.is_none() || al_eq(lv, sym("top"))) &&
            al_truthy(&(xa_air_dp_vec_kind_p(pfs)))) { map_put(lm, pn, sym("top")) } else { (if (!xa_air_dp_len_is_fact(pfs).is_none()) { map_put(lm, pn, cons(sym("len"), xa_air_dp_len_is_fact(pfs))) } else { lm }) }) });
        let vrm1 = (if pairp(rv) { map_put(vrm, pn, rv) } else { (if (al_truthy(&(is_cand)) &&
            (rv.is_none() || al_eq(rv, sym("bot"))) &&
            al_truthy(&(xa_air_v_has_fact_p(pfs, "fix")))) { map_put(vrm, pn, sym("bot")) } else { (if ((!al_truthy(&(is_cand))) &&
            al_truthy(&(xa_air_v_has_fact_p(pfs, "fix"))) &&
            pairp(xa_air_opt_kb_param_rng(pfs))) { map_put(vrm, pn, xa_air_opt_kb_param_rng(pfs)) } else { vrm }) }) });
        xa_air_ipa_lr_load_entry(nm, is_cand, tail(ps), al_wrap((idx + 1)), plen_m, prng_m, lm1, vrm1)
    }
}

/// Load non-entry block params from `(blen-m brng-m)`; handler blocks ALWAYS load conservative `'bot`-len / `'top`-range!
pub fn xa_air_ipa_lr_load_bp(pfx: Val, is_handler: Val, ps: Val, idx: i64, blen_m: Val, brng_m: Val, lm: Val, vrm: Val) -> Val {
    if (al_truthy(&(is_handler)) || ps.is_none()) {
        cons(lm, vrm)
    } else {
        let p = head(ps);
        let pn = xa_air_v_param_name(p);
        let pty = xa_air_v_param_type(p).to_string();
        let pfs = xa_air_v_param_facts(p);
        let k = concat(pfx, idx.to_string());
        let lv = blen_m.get(k);
        let rv = brng_m.get(k);
        let lm1 = (if (pairp(lv) && al_eq(head(lv), sym("len"))) { map_put(lm, pn, lv) } else { (if ((lv.is_none() || al_eq(lv, sym("top"))) && (pty == "val")) { map_put(lm, pn, sym("top")) } else { lm }) });
        let vrm1 = (if pairp(rv) { map_put(vrm, pn, rv) } else { (if ((rv.is_none() || al_eq(rv, sym("bot"))) && (pty == "val")) { map_put(vrm, pn, sym("bot")) } else { vrm }) });
        xa_air_ipa_lr_load_bp(pfx, None, tail(ps), al_wrap((idx + 1)), blen_m, brng_m, lm1, vrm1)
    }
}

/// Merge one call (`blk-edge-p = nil`) or intra-function block edge (`blk-edge-p = t`) into `(nplen nprng chg)`.
/// `self-id` (`x := x`) is ONLY permitted on intra-function block edges (never across distinct functions!).
pub fn xa_air_ipa_lr_merge_call(tgt: Val, blk_edge_p: Val, args: Val, ps: Val, idx: i64, lm: Val, vrm: Val, nplen: Val, nprng: Val, widen_p: Val, chg: Val) -> Val {
    if ps.is_none() {
        vec![nplen, nprng, chg]
    } else {
        let p = head(ps);
        let pn = xa_air_v_param_name(p);
        let pty = xa_air_v_param_type(p).to_string();
        let pfs = xa_air_v_param_facts(p);
        let k = concat(tgt, ":", idx.to_string());
        let has_a = pairp(args);
        let a = (if al_truthy(&(has_a)) { head(args) } else { None });
        let self_id = if al_truthy(&(blk_edge_p)) {
            if al_truthy(&(has_a)) {
                (al_eq(xa_air_v_op_tag(a), sym("var")) && (xa_air_v_op_arg1(a) == pn))
            } else {
                None
            }
        } else {
            None
        };
        let old_l = nplen.get(k);
        let new_l = (if al_truthy(&(self_id)) { old_l } else { (if (pty == "val") { xa_air_ipa_lr_len_meet(old_l, (if al_truthy(&(has_a)) { xa_air_ipa_lr_val_len(a, lm) } else { sym("bot") })) } else { sym("bot") }) });
        let l_chg = (!(old_l == new_l));
        let old_r = nprng.get(k);
        let new_r = (if al_truthy(&(self_id)) { old_r } else { (if ((pty == "val") && (al_truthy(&(blk_edge_p)) || al_truthy(&(xa_air_v_has_fact_p(pfs, "fix"))))) { xa_air_ipa_lr_rng_join(old_r, (if al_truthy(&(has_a)) { xa_air_ipa_lr_val_rng(a, vrm) } else { sym("top") }), widen_p) } else { sym("top") }) });
        let r_chg = (!(old_r == new_r));
        xa_air_ipa_lr_merge_call(tgt, blk_edge_p, (if al_truthy(&(has_a)) { tail(args) } else { None }), tail(ps), al_wrap((idx + 1)), lm, vrm, (if al_truthy(&(l_chg)) { map_put(nplen, k, new_l) } else { nplen }), (if al_truthy(&(r_chg)) { map_put(nprng, k, new_r) } else { nprng }), widen_p, (if al_truthy(&(chg)) { chg } else { (if al_truthy(&(l_chg)) { l_chg } else { r_chg }) }))
    }
}

/// Merge call arguments into candidate `tgt` and, for a W13-C worker symbol, its checked fallback partner so any
/// later `xa-air-wproof-l-check` demotion cannot invalidate inferred `(len-is K)` or `(range lo hi)` facts.
pub fn xa_air_ipa_lr_merge_site(tgt: Val, args: Val, cands: Val, lm: Val, vrm: Val, nplen: Val, nprng: Val, widen_p: Val, chg: Val) -> Val {
    let cfn = cands.get(tgt);
    let mr1 = if cfn.is_none() {
        vec![nplen, nprng, chg]
    } else {
        xa_air_ipa_lr_merge_call(tgt, None, args, xa_air_fn_params(cfn), 0, lm, vrm, nplen, nprng, widen_p, chg)
    };
    let pt = xa_air_wproof_partner(tgt);
    let pfn = (if pt.is_none() { None } else { cands.get(pt) });
    if pfn.is_none() {
        mr1
    } else {
        xa_air_ipa_lr_merge_call(pt, None, args, xa_air_fn_params(pfn), 0, lm, vrm, nth(0, mr1), nth(1, mr1), widen_p, nth(2, mr1))
    }
}

/// Transfer instructions in one AIR-L block for `(len-is K)` + `(range lo hi)` IPA.
// local
fn xa_air_ipa_lr_insts(insts: Val, i: i64, n: i64, valtbl: Val, cands: Val, lpres: Val, rlen_m: Val, rrng_m: Val, lm: Val, rm: Val, vrm: Val, vbits_m: Val, addk_m: Val, cmp_m: Val, nplen: Val, nprng: Val, widen_p: Val, chg: Val) -> Val {
    if (i >= n) {
        vec![lm, rm, vrm, vbits_m, addk_m, cmp_m, nplen, nprng, chg]
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let args = xa_air_inst_args(ins);
        let dsts = xa_air_inst_dsts(ins);
        let one = (pairp(dsts) && tail(dsts).is_none());
        let d0 = (if al_truthy(&(one)) { xa_air_v_dst_name(head(dsts)) } else { None });
        let is_call = (
            ((op == "call") || (op == "call.u")) &&
            (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")))
        );
        let tgt = (if al_truthy(&(is_call)) { xa_air_v_op_arg1(head(args)).to_string() } else { None });
        let cfn = (if tgt.is_none() { None } else { cands.get(tgt) });
        let mr = if tgt.is_none() {
            vec![nplen, nprng, chg]
        } else {
            xa_air_ipa_lr_merge_site(tgt, tail(args), cands, lm, vrm, nplen, nprng, widen_p, chg)
        };
        let lm1 = (if (!al_truthy(&(one))) { lm } else { (if ((op == "call.rt") && pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))) { {
            let rtn = xa_air_v_op_arg1(head(args)).to_string();
            if (al_truthy(&(xa_air_ipa_lr_make_rt_p(rtn))) && pairp(tail(args))) {
                let nr = xa_air_ipa_lr_val_rng(nth(1, args), vrm);
                if (pairp(nr) &&
                    (!head(nr).is_none()) &&
                    (!tail(nr).is_none()) &&
                    (head(nr) == tail(nr)) &&
                    (head(nr) >= 0) &&
                    (head(nr) <= 1048576)) {
                    map_put(lm, d0, cons(sym("len"), head(nr)))
                } else {
                    lm
                }
            } else if (al_truthy(&(xa_air_ipa_lr_set_rt_p(rtn))) && pairp(tail(args))) {
                let lv = xa_air_ipa_lr_val_len(nth(1, args), lm);
                if (al_eq(lv, sym("top")) || (pairp(lv) && al_eq(head(lv), sym("len")))) {
                    map_put(lm, d0, lv)
                } else {
                    lm
                }
            } else {
                lm
            }
        } } else { (if ((op == "h.refine") && pairp(args)) { {
            let lv = xa_air_ipa_lr_val_len(head(args), lm);
            if (al_eq(lv, sym("top")) || (pairp(lv) && al_eq(head(lv), sym("len")))) {
                map_put(lm, d0, lv)
            } else {
                lm
            }
        } } else { (if ((!tgt.is_none()) && lpres.contains_key(tgt) && pairp(tail(args))) { {
            let lv = xa_air_ipa_lr_val_len(nth(1, args), lm);
            if (al_eq(lv, sym("top")) || (pairp(lv) && al_eq(head(lv), sym("len")))) {
                map_put(lm, d0, lv)
            } else {
                lm
            }
        } } else { (if (!cfn.is_none()) { {
            let rl = rlen_m.get(tgt);
            if (rl.is_none() || al_eq(rl, sym("top"))) {
                map_put(lm, d0, sym("top"))
            } else if (pairp(rl) && al_eq(head(rl), sym("len"))) {
                map_put(lm, d0, rl)
            } else {
                lm
            }
        } } else { lm }) }) }) }) });
        let vrm1 = (if (!al_truthy(&(one))) { vrm } else { (if ((op == "h.const") && pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-i"))) { {
            let k = xa_air_v_op_arg1(head(args));
            if (numberp(k) && (!f64p(k)) && (k >= -1152921504606846976) && (k <= 1152921504606846975)) {
                map_put(vrm, d0, cons(k, k))
            } else {
                vrm
            }
        } } else { (if ((op == "l.fix.word") && pairp(args)) { {
            let ir = xa_air_ipa_lr_i64_rng(head(args), rm, addk_m);
            if al_eq(ir, sym("bot")) {
                map_put(vrm, d0, sym("bot"))
            } else if pairp(ir) {
                let lo = (if head(ir).is_none() { None } else { xa_air_dp_sar_exact(head(ir), 3) });
                let hi = (if tail(ir).is_none() { None } else { xa_air_dp_sar_exact(tail(ir), 3) });
                let lo1 = if ((!lo.is_none()) && (lo >= -1152921504606846976) && (lo <= 1152921504606846975)) {
                    lo
                } else {
                    None
                };
                let hi1 = if ((!hi.is_none()) && (hi >= -1152921504606846976) && (hi <= 1152921504606846975)) {
                    hi
                } else {
                    None
                };
                if al_truthy(&(xa_air_ipa_lr_rng_ok_p(lo1, hi1))) {
                    map_put(vrm, d0, cons(lo1, hi1))
                } else {
                    vrm
                }
            } else {
                vrm
            }
        } } else { (if ((op == "h.refine") && pairp(args)) { {
            let vr = xa_air_ipa_lr_val_rng(head(args), vrm);
            if (al_eq(vr, sym("bot")) || pairp(vr)) {
                map_put(vrm, d0, vr)
            } else {
                vrm
            }
        } } else { (if ((op == "l.select") && pairp(args) && pairp(tail(args)) && pairp(tail(tail(args)))) { {
            let vr = xa_air_ipa_lr_rng_join(xa_air_ipa_lr_val_rng(nth(1, args), vrm), xa_air_ipa_lr_val_rng(nth(2, args), vrm), None);
            if (al_eq(vr, sym("bot")) || pairp(vr)) {
                map_put(vrm, d0, vr)
            } else {
                vrm
            }
        } } else { (if (!cfn.is_none()) { {
            let rr = rrng_m.get(tgt);
            if (rr.is_none() || al_eq(rr, sym("bot"))) {
                map_put(vrm, d0, sym("bot"))
            } else if pairp(rr) {
                map_put(vrm, d0, rr)
            } else {
                vrm
            }
        } } else { vrm }) }) }) }) }) });
        let vbits1 = if (al_truthy(&(one)) &&
                (op == "l.val.bits") &&
                pairp(args) &&
                al_eq(xa_air_v_op_tag(head(args)), sym("var")) &&
                al_truthy(&(xa_air_v_has_fact_p(xa_air_v_val_facts(xa_air_v_op_arg1(head(args)), valtbl), "fix")))) {
            map_put(vbits_m, d0, xa_air_v_op_arg1(head(args)))
        } else {
            vbits_m
        };
        let addk1 = if (al_truthy(&(one)) && ((op == "l.add") || (op == "l.sub")) && pairp(args) && pairp(tail(args))) {
            {
                let a0 = nth(0, args);
                let a1 = nth(1, args);
                if (al_eq(xa_air_v_op_tag(a0), sym("var")) &&
                    al_eq(xa_air_v_op_tag(a1), sym("imm-i")) &&
                    numberp(xa_air_v_op_arg1(a1)) &&
                    (!f64p(xa_air_v_op_arg1(a1)))) {
                    let k = xa_air_v_op_arg1(a1);
                    map_put(addk_m, d0, cons(xa_air_v_op_arg1(a0), (if (op == "l.add") { k } else { (0 - k) })))
                } else if ((op == "l.add") &&
                    al_eq(xa_air_v_op_tag(a1), sym("var")) &&
                    al_eq(xa_air_v_op_tag(a0), sym("imm-i")) &&
                    numberp(xa_air_v_op_arg1(a0)) &&
                    (!f64p(xa_air_v_op_arg1(a0)))) {
                    map_put(addk_m, d0, cons(xa_air_v_op_arg1(a1), xa_air_v_op_arg1(a0)))
                } else {
                    addk_m
                }
            }
        } else {
            addk_m
        };
        let rm1 = (if (!al_truthy(&(one))) { rm } else { (if ((op == "l.val.bits") && pairp(args)) { {
            let vr = xa_air_ipa_lr_val_rng(head(args), vrm1);
            if al_eq(vr, sym("bot")) {
                map_put(rm, d0, sym("bot"))
            } else if pairp(vr) {
                let lo = (if head(vr).is_none() { None } else { (head(vr) * 8) });
                let hi = (if tail(vr).is_none() { None } else { (tail(vr) * 8) });
                if al_truthy(&(xa_air_ipa_lr_rng_ok_p(lo, hi))) {
                    map_put(rm, d0, cons(lo, hi))
                } else {
                    rm
                }
            } else {
                rm
            }
        } } else { xa_air_ipa_lr_i64_op(d0, op, args, valtbl, lm1, rm, addk_m) }) });
        let cmp1 = if (al_truthy(&(one)) &&
                pairp(args) &&
                pairp(tail(args)) &&
                ((op == "l.lt") ||
                    (op == "l.le") ||
                    (op == "l.gt") ||
                    (op == "l.ge") ||
                    (op == "l.eq") ||
                    (op == "l.ne"))) {
            map_put(cmp_m, d0, vec![op, nth(0, args), nth(1, args)])
        } else {
            cmp_m
        };
        xa_air_ipa_lr_insts(insts, al_wrap((i + 1)), n, valtbl, cands, lpres, rlen_m, rrng_m, lm1, rm1, vrm1, vbits1, addk1, cmp1, nth(0, mr), nth(1, mr), widen_p, nth(2, mr))
    }
}

/// Interval transfer for one `i64`-producing AIR-L instruction (load len, bitops, shifts, add/sub, sext/zext, select).
// local
fn xa_air_ipa_lr_i64_op(d0: Val, op: Val, args: Val, valtbl: Val, lm1: Val, rm: Val, addk_m: Val) -> Val {
    if ((op == "l.load") &&
        (xa_list_len(args) == 3) &&
        al_eq(xa_air_v_op_tag(nth(0, args)), sym("imm-type")) &&
        ((xa_air_v_op_arg1(nth(0, args))).to_string() == "i64") &&
        al_eq(xa_air_v_op_tag(nth(2, args)), sym("imm-i"))) {
        let off = xa_air_v_op_arg1(nth(2, args));
        if (off == 3) {
            let lv = xa_air_ipa_lr_val_len(nth(1, args), lm1);
            if al_eq(lv, sym("top")) {
                map_put(rm, d0, sym("bot"))
            } else if (pairp(lv) && al_eq(head(lv), sym("len"))) {
                map_put(rm, d0, cons(tail(lv), tail(lv)))
            } else if al_truthy(&(xa_air_opt_licm_vec_len_args_p(args, valtbl))) {
                map_put(rm, d0, cons(0, 1152921504606846975))
            } else {
                rm
            }
        } else if ((off == 6) && al_truthy(&(xa_air_opt_licm_vec_len_args_p(args, valtbl)))) {
            map_put(rm, d0, cons(0, 1152921504606846975))
        } else {
            rm
        }
    } else if ((op == "l.ctz") || (op == "l.clz") || (op == "l.popcnt")) {
        map_put(rm, d0, cons(0, 64))
    } else if ((op == "l.sext") || (op == "l.zext")) {
        let s = if (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type"))) {
            nth(1, args)
        } else {
            head(args)
        };
        let sty = (if s.is_none() { "" } else { (xa_air_v_op_type(s, valtbl)).to_string() });
        let sp = (op == "l.sext");
        if ((!al_truthy(&(sp))) && (sty == "b1")) {
            map_put(rm, d0, cons(0, 1))
        } else if (sty == "i8") {
            map_put(rm, d0, (if al_truthy(&(sp)) { cons(-128, 127) } else { cons(0, 255) }))
        } else if (sty == "i16") {
            map_put(rm, d0, (if al_truthy(&(sp)) { cons(-32768, 32767) } else { cons(0, 65535) }))
        } else if (sty == "i32") {
            map_put(rm, d0, (if al_truthy(&(sp)) { cons(-2147483648, 2147483647) } else { cons(0, 4294967295) }))
        } else {
            rm
        }
    } else if ((op == "l.and") && pairp(args) && pairp(tail(args))) {
        let a0 = nth(0, args);
        let a1 = nth(1, args);
        let r0 = xa_air_ipa_lr_i64_rng(a0, rm, addk_m);
        let r1 = xa_air_ipa_lr_i64_rng(a1, rm, addk_m);
        let k = (if (al_eq(xa_air_v_op_tag(a1), sym("imm-i")) &&
            al_truthy(&(xa_air_opt_kb_word_p(xa_air_v_op_arg1(a1)))) &&
            (xa_air_v_op_arg1(a1) >= 0)) { xa_air_v_op_arg1(a1) } else { (if (al_eq(xa_air_v_op_tag(a0), sym("imm-i")) &&
            al_truthy(&(xa_air_opt_kb_word_p(xa_air_v_op_arg1(a0)))) &&
            (xa_air_v_op_arg1(a0) >= 0)) { xa_air_v_op_arg1(a0) } else { None }) });
        let nn0 = (pairp(r0) && ((!head(r0).is_none()) && (head(r0) >= 0)));
        let nn1 = (pairp(r1) && ((!head(r1).is_none()) && (head(r1) >= 0)));
        let nhi = (if ((!k.is_none()) && al_truthy(&(nn0)) && (!tail(r0).is_none())) { (if (tail(r0) < k) { tail(r0) } else { k }) } else { (if ((!k.is_none()) && al_truthy(&(nn1)) && (!tail(r1).is_none())) { (if (tail(r1) < k) { tail(r1) } else { k }) } else { (if (!k.is_none()) { k } else { (if (al_truthy(&(nn0)) && (!tail(r0).is_none())) { tail(r0) } else { (if (al_truthy(&(nn1)) && (!tail(r1).is_none())) { tail(r1) } else { None }) }) }) }) });
        if ((!nhi.is_none()) || al_truthy(&(nn0)) || al_truthy(&(nn1))) {
            map_put(rm, d0, cons(0, nhi))
        } else {
            rm
        }
    } else if ((op == "l.sar") &&
        pairp(args) &&
        pairp(tail(args)) &&
        al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")) &&
        al_truthy(&(xa_air_opt_kb_word_p(xa_air_v_op_arg1(nth(1, args)))))) {
        let ra = xa_air_ipa_lr_i64_rng(nth(0, args), rm, addk_m);
        let k = xa_air_opt_kb_shcount(xa_air_v_op_arg1(nth(1, args)));
        if al_eq(ra, sym("bot")) {
            map_put(rm, d0, sym("bot"))
        } else if pairp(ra) {
            let lo0 = (if head(ra).is_none() { None } else { xa_air_dp_sar_exact(head(ra), k) });
            let hi0 = (if tail(ra).is_none() { None } else { xa_air_dp_sar_exact(tail(ra), k) });
            if al_truthy(&(xa_air_ipa_lr_rng_ok_p(lo0, hi0))) {
                map_put(rm, d0, cons(lo0, hi0))
            } else {
                rm
            }
        } else {
            rm
        }
    } else if ((op == "l.shl") &&
        pairp(args) &&
        pairp(tail(args)) &&
        al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")) &&
        (xa_air_v_op_arg1(nth(1, args)) == 3)) {
        let ra = xa_air_ipa_lr_i64_rng(nth(0, args), rm, addk_m);
        if al_eq(ra, sym("bot")) {
            map_put(rm, d0, sym("bot"))
        } else if (pairp(ra) && (!head(ra).is_none()) && (!tail(ra).is_none())) {
            let lo0 = (head(ra) * 8);
            let hi0 = (tail(ra) * 8);
            if ((lo0 >= -9223372036854775808) && (hi0 <= 9223372036854775807)) {
                map_put(rm, d0, cons(lo0, hi0))
            } else {
                rm
            }
        } else {
            rm
        }
    } else if (((op == "l.add") || (op == "l.sub")) && pairp(args) && pairp(tail(args))) {
        let ra = xa_air_ipa_lr_i64_rng(nth(0, args), rm, addk_m);
        let rb = xa_air_ipa_lr_i64_rng(nth(1, args), rm, addk_m);
        if (al_eq(ra, sym("bot")) || al_eq(rb, sym("bot"))) {
            map_put(rm, d0, sym("bot"))
        } else if (pairp(ra) &&
            pairp(rb) &&
            (!head(ra).is_none()) &&
            (!tail(ra).is_none()) &&
            (!head(rb).is_none()) &&
            (!tail(rb).is_none())) {
            let sub_p = (op == "l.sub");
            let lo0 = (if al_truthy(&(sub_p)) { (head(ra) - tail(rb)) } else { (head(ra) + head(rb)) });
            let hi0 = (if al_truthy(&(sub_p)) { (tail(ra) - head(rb)) } else { (tail(ra) + tail(rb)) });
            if ((lo0 >= -9223372036854775808) && (hi0 <= 9223372036854775807)) {
                map_put(rm, d0, cons(lo0, hi0))
            } else {
                rm
            }
        } else {
            rm
        }
    } else if ((op == "l.select") && pairp(args) && pairp(tail(args)) && pairp(tail(tail(args)))) {
        let r = xa_air_ipa_lr_rng_join(xa_air_ipa_lr_i64_rng(nth(1, args), rm, addk_m), xa_air_ipa_lr_i64_rng(nth(2, args), rm, addk_m), None);
        if (al_eq(r, sym("bot")) || pairp(r)) {
            map_put(rm, d0, r)
        } else {
            rm
        }
    } else {
        rm
    }
}

/// Merge outgoing edge args into block-entry maps `(nplen nprng blen brng)` and per-block predecessor state `pred-st`.
/// Back-edges to block 0 (entry-block loop headers!) merge into `nplen`/`nprng` so entry params soundly include loop values.
// local
fn xa_air_ipa_lr_push_edge(nm: Val, tref: Val, blkidx: Val, blks: Val, lm: Val, rm: Val, vrm: Val, vbits_m: Val, addk_m: Val, nplen: Val, nprng: Val, blen: Val, brng: Val, pred_st: Val, widen_p: Val, chg: Val) -> Val {
    let tbn = xa_air_v_op_arg1(tref).to_string();
    let tbi = blkidx.get(tbn);
    let targs = nth(2, tref);
    if tbi.is_none() {
        vec![nplen, nprng, blen, brng, pred_st, chg]
    } else if (tbi == 0) {
        let bps = xa_air_blk_params(blks[0]);
        let mr = xa_air_ipa_lr_merge_call(nm, true, targs, bps, 0, lm, vrm, nplen, nprng, widen_p, chg);
        vec![nth(0, mr), nth(1, mr), blen, brng, map_put(pred_st, 0, sym("multi")), nth(2, mr)]
    } else {
        let tblk = al_vec_ref(blks, tbi);
        let bps = xa_air_blk_params(tblk);
        let mr = if al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(tblk), "handler"))) {
            vec![blen, brng, chg]
        } else {
            xa_air_ipa_lr_merge_call(concat(nm, ":", tbn), true, targs, bps, 0, lm, vrm, blen, brng, widen_p, chg)
        };
        let ps1 = {
            let old = pred_st.get(tbi);
            if old.is_none() {
                map_put(pred_st, tbi, vec![lm, rm, vrm, vbits_m, addk_m])
            } else {
                map_put(pred_st, tbi, sym("multi"))
            }
        };
        vec![nplen, nprng, nth(0, mr), nth(1, mr), ps1, nth(2, mr)]
    }
}

/// Push all switch target edges in `ops` into `(nplen nprng blen brng pred-st chg)`.
// local
fn xa_air_ipa_lr_push_sw(nm: Val, ops: Val, blkidx: Val, blks: Val, lm: Val, rm: Val, vrm: Val, vbits_m: Val, addk_m: Val, nplen: Val, nprng: Val, blen: Val, brng: Val, pred_st: Val, widen_p: Val, chg: Val) -> Val {
    if ops.is_none() {
        vec![nplen, nprng, blen, brng, pred_st, chg]
    } else {
        let op = head(ops);
        let tg = xa_air_v_op_tag(op);
        if al_eq(tg, sym("blk-ref")) {
            let e = xa_air_ipa_lr_push_edge(nm, op, blkidx, blks, lm, rm, vrm, vbits_m, addk_m, nplen, nprng, blen, brng, pred_st, widen_p, chg);
            xa_air_ipa_lr_push_sw(nm, tail(ops), blkidx, blks, lm, rm, vrm, vbits_m, addk_m, nth(0, e), nth(1, e), nth(2, e), nth(3, e), nth(4, e), widen_p, nth(5, e))
        } else if al_eq(tg, sym("sw-arm")) {
            xa_air_ipa_lr_push_sw(nm, cons(nth(2, op), tail(ops)), blkidx, blks, lm, rm, vrm, vbits_m, addk_m, nplen, nprng, blen, brng, pred_st, widen_p, chg)
        } else {
            xa_air_ipa_lr_push_sw(nm, tail(ops), blkidx, blks, lm, rm, vrm, vbits_m, addk_m, nplen, nprng, blen, brng, pred_st, widen_p, chg)
        }
    }
}

/// Mark any target block `tbi` with `rpo-pos(b) >= rpo-pos(tbi)` as a back-edge target in `be-m`.
// local
fn xa_air_ipa_lr_be_ops(ops: Val, b_pos: i64, blkidx: Val, rpo_pos: Val, be_m: Val) -> Val {
    if ops.is_none() {
        be_m
    } else {
        let op = head(ops);
        let tg = xa_air_v_op_tag(op);
        if al_eq(tg, sym("blk-ref")) {
            let tbi = blkidx.get(xa_air_v_op_arg1(op).to_string());
            let tpos = (if tbi.is_none() { None } else { rpo_pos.get(tbi) });
            xa_air_ipa_lr_be_ops(tail(ops), b_pos, blkidx, rpo_pos, (if ((!tpos.is_none()) && (b_pos >= tpos)) { map_put(be_m, tbi, true) } else { be_m }))
        } else if al_eq(tg, sym("sw-arm")) {
            xa_air_ipa_lr_be_ops(cons(nth(2, op), tail(ops)), b_pos, blkidx, rpo_pos, be_m)
        } else {
            xa_air_ipa_lr_be_ops(tail(ops), b_pos, blkidx, rpo_pos, be_m)
        }
    }
}

/// Collect exact set of back-edge target block IDs in `blks` from RPO numbering (never trusting `loop-header` attrs).
// local
fn xa_air_ipa_lr_be_scan(rpo: Val, blks: Val, blkidx: Val, rpo_pos: Val, be_m: Val) -> Val {
    if rpo.is_none() {
        be_m
    } else {
        let b = head(rpo);
        let tm = xa_air_blk_term(al_vec_ref(blks, b));
        let bpos = rpo_pos.get(b);
        xa_air_ipa_lr_be_scan(tail(rpo), blks, blkidx, rpo_pos, if (tm.is_none() || bpos.is_none()) {
            be_m
        } else {
            xa_air_ipa_lr_be_ops(xa_air_term_args(tm), bpos, blkidx, rpo_pos, be_m)
        })
    }
}

/// Transfer one AIR-L function in RPO during one IPA round (inheriting strict-dominator exit state at joins).
/// `pi = (rpo idom be-m inst-tgts)`; back-edge targets load frozen `blen`/`brng`, and handler/`inst-tgts` blocks stay top/bot.
// local
fn xa_air_ipa_lr_fn_rpo(fn_: Val, rpo: Val, pi: Val, cands: Val, lpres: Val, plen: Val, rlen: Val, blen: Val, prng: Val, brng: Val, rrng: Val, pred_st: Val, exit_st: Val, nplen: Val, nrlen: Val, nblen: Val, nprng: Val, nbrng: Val, nrrng: Val, widen_p: Val, chg: Val) -> Val {
    if rpo.is_none() {
        vec![nplen, nrlen, nblen, nprng, nbrng, nrrng, chg]
    } else {
        let b = head(rpo);
        let nm = xa_air_fn_name(fn_).to_string();
        let blks = xa_air_fn_blocks(fn_);
        let blk = al_vec_ref(blks, b);
        let blkidx = xa_air_fn_blkidx(fn_);
        let idom = nth(1, pi);
        let be_m = nth(2, pi);
        let inst_tgts = nth(3, pi);
        let bn = xa_air_blk_name(blk).to_string();
        let pst0 = pred_st.get(b);
        let is_be = be_m.contains_key(b);
        let is_hnd = al_or(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"), || inst_tgts.contains_key(bn));
        let pst = (if al_truthy(&(is_hnd)) { None } else { (if ((!al_truthy(&(is_be))) && pairp(pst0)) { pst0 } else { (if (b > 0) { {
            let d = idom.get(b);
            if d.is_none() {
                None
            } else {
                exit_st.get(d)
            }
        } } else { None }) }) });
        let lm0 = (if pairp(pst) { nth(0, pst) } else { HashMap::new() });
        let rm0 = (if pairp(pst) { nth(1, pst) } else { HashMap::new() });
        let vrm0 = (if pairp(pst) { nth(2, pst) } else { HashMap::new() });
        let vb0 = (if pairp(pst) { nth(3, pst) } else { HashMap::new() });
        let ak0 = (if pairp(pst) { nth(4, pst) } else { HashMap::new() });
        let bpr = (if (b == 0) { xa_air_ipa_lr_load_entry(nm, (cands.contains_key(nm) && (!al_truthy(&(is_hnd)))), xa_air_blk_params(blk), 0, plen, prng, lm0, vrm0) } else { (if al_truthy(&(is_be)) { xa_air_ipa_lr_load_bp(concat(nm, ":", concat(bn, ":")), is_hnd, xa_air_blk_params(blk), 0, blen, brng, lm0, vrm0) } else { xa_air_ipa_lr_load_bp(concat(nm, ":", concat(bn, ":")), is_hnd, xa_air_blk_params(blk), 0, nblen, nbrng, lm0, vrm0) }) });
        let insts = xa_air_blk_insts(blk);
        let ir = xa_air_ipa_lr_insts(insts, 0, insts.len(), xa_air_fn_valtbl(fn_), cands, lpres, rlen, rrng, head(bpr), rm0, tail(bpr), vb0, ak0, HashMap::new(), nplen, nprng, widen_p, chg);
        let lm1 = nth(0, ir);
        let rm1 = nth(1, ir);
        let vrm1 = nth(2, ir);
        let vb1 = nth(3, ir);
        let ak1 = nth(4, ir);
        let cm1 = nth(5, ir);
        let np1 = nth(6, ir);
        let npr1 = nth(7, ir);
        let ch1 = nth(8, ir);
        let ex1 = map_put(exit_st, b, vec![lm1, rm1, vrm1, vb1, ak1]);
        let tm = xa_air_blk_term(blk);
        let top = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
        let targs = (if tm.is_none() { None } else { xa_air_term_args(tm) });
        if ((top == "br") && pairp(targs) && pairp(tail(targs)) && pairp(tail(tail(targs)))) {
            let cop = nth(0, targs);
            let ci = (if al_eq(xa_air_v_op_tag(cop), sym("var")) { cm1.get(xa_air_v_op_arg1(cop)) } else { None });
            let pt = xa_air_ipa_lr_sync_vrm(ci, xa_air_ipa_lr_edge_rm(ci, true, rm1, ak1), vb1, vrm1);
            let pf = xa_air_ipa_lr_sync_vrm(ci, xa_air_ipa_lr_edge_rm(ci, None, rm1, ak1), vb1, vrm1);
            let e1 = xa_air_ipa_lr_push_edge(nm, nth(1, targs), blkidx, blks, lm1, head(pt), tail(pt), vb1, ak1, np1, npr1, nblen, nbrng, pred_st, widen_p, ch1);
            let e2 = xa_air_ipa_lr_push_edge(nm, nth(2, targs), blkidx, blks, lm1, head(pf), tail(pf), vb1, ak1, nth(0, e1), nth(1, e1), nth(2, e1), nth(3, e1), nth(4, e1), widen_p, nth(5, e1));
            xa_air_ipa_lr_fn_rpo(fn_, tail(rpo), pi, cands, lpres, plen, rlen, blen, prng, brng, rrng, nth(4, e2), ex1, nth(0, e2), nrlen, nth(2, e2), nth(1, e2), nth(3, e2), nrrng, widen_p, nth(5, e2))
        } else if ((top == "jump") && pairp(targs)) {
            let e1 = xa_air_ipa_lr_push_edge(nm, head(targs), blkidx, blks, lm1, rm1, vrm1, vb1, ak1, np1, npr1, nblen, nbrng, pred_st, widen_p, ch1);
            xa_air_ipa_lr_fn_rpo(fn_, tail(rpo), pi, cands, lpres, plen, rlen, blen, prng, brng, rrng, nth(4, e1), ex1, nth(0, e1), nrlen, nth(2, e1), nth(1, e1), nth(3, e1), nrrng, widen_p, nth(5, e1))
        } else if (top == "switch") {
            let e1 = xa_air_ipa_lr_push_sw(nm, targs, blkidx, blks, lm1, rm1, vrm1, vb1, ak1, np1, npr1, nblen, nbrng, pred_st, widen_p, ch1);
            xa_air_ipa_lr_fn_rpo(fn_, tail(rpo), pi, cands, lpres, plen, rlen, blen, prng, brng, rrng, nth(4, e1), ex1, nth(0, e1), nrlen, nth(2, e1), nth(1, e1), nth(3, e1), nrrng, widen_p, nth(5, e1))
        } else if (((top == "tailcall") || (top == "tailcall.u")) &&
            pairp(targs) &&
            al_eq(xa_air_v_op_tag(head(targs)), sym("imm-sym"))) {
            let tgt = xa_air_v_op_arg1(head(targs)).to_string();
            let cfn = cands.get(tgt);
            let mr = xa_air_ipa_lr_merge_site(tgt, tail(targs), cands, lm1, vrm1, np1, npr1, widen_p, ch1);
            let old_rl = nrlen.get(nm);
            let new_rl = if cands.contains_key(nm) {
                xa_air_ipa_lr_len_meet(old_rl, (if cfn.is_none() { sym("bot") } else { rlen.get(tgt) }))
            } else {
                sym("bot")
            };
            let rl_chg = (cands.contains_key(nm) && (!(old_rl == new_rl)));
            let old_rr = nrrng.get(nm);
            let trr = if cfn.is_none() {
                sym("top")
            } else {
                {
                    let v = rrng.get(tgt);
                    if v.is_none() {
                        sym("bot")
                    } else {
                        v
                    }
                }
            };
            let new_rr = (if cands.contains_key(nm) { xa_air_ipa_lr_rng_join(old_rr, trr, widen_p) } else { sym("top") });
            let rr_chg = (cands.contains_key(nm) && (!(old_rr == new_rr)));
            xa_air_ipa_lr_fn_rpo(fn_, tail(rpo), pi, cands, lpres, plen, rlen, blen, prng, brng, rrng, pred_st, ex1, nth(0, mr), (if al_truthy(&(rl_chg)) { map_put(nrlen, nm, new_rl) } else { nrlen }), nblen, nth(1, mr), nbrng, (if al_truthy(&(rr_chg)) { map_put(nrrng, nm, new_rr) } else { nrrng }), widen_p, al_or(nth(2, mr), || (if al_truthy(&(rl_chg)) { rl_chg } else { rr_chg })))
        } else if (top == "ret") {
            let old_rl = nrlen.get(nm);
            let ret_l = if (pairp(targs) && tail(targs).is_none()) {
                xa_air_ipa_lr_val_len(head(targs), lm1)
            } else {
                sym("bot")
            };
            let new_rl = (if cands.contains_key(nm) { xa_air_ipa_lr_len_meet(old_rl, ret_l) } else { sym("bot") });
            let rl_chg = (cands.contains_key(nm) && (!(old_rl == new_rl)));
            let old_rr = nrrng.get(nm);
            let ret_r = if (pairp(targs) && tail(targs).is_none()) {
                xa_air_ipa_lr_val_rng(head(targs), vrm1)
            } else {
                sym("top")
            };
            let new_rr = if cands.contains_key(nm) {
                xa_air_ipa_lr_rng_join(old_rr, ret_r, widen_p)
            } else {
                sym("top")
            };
            let rr_chg = (cands.contains_key(nm) && (!(old_rr == new_rr)));
            xa_air_ipa_lr_fn_rpo(fn_, tail(rpo), pi, cands, lpres, plen, rlen, blen, prng, brng, rrng, pred_st, ex1, np1, (if al_truthy(&(rl_chg)) { map_put(nrlen, nm, new_rl) } else { nrlen }), nblen, npr1, nbrng, (if al_truthy(&(rr_chg)) { map_put(nrrng, nm, new_rr) } else { nrrng }), widen_p, (if al_truthy(&(ch1)) { ch1 } else { (if al_truthy(&(rl_chg)) { rl_chg } else { rr_chg }) }))
        } else {
            let old_rl = nrlen.get(nm);
            let bad_r = (cands.contains_key(nm) && (!((top == "trap") || (top == "unreachable") || (top == ""))));
            let rl_chg = (if al_truthy(&(bad_r)) { (!(al_eq(old_rl, sym("bot")))) } else { None });
            let old_rr = nrrng.get(nm);
            let rr_chg = (if al_truthy(&(bad_r)) { (!(al_eq(old_rr, sym("top")))) } else { None });
            xa_air_ipa_lr_fn_rpo(fn_, tail(rpo), pi, cands, lpres, plen, rlen, blen, prng, brng, rrng, pred_st, ex1, np1, (if al_truthy(&(rl_chg)) { map_put(nrlen, nm, sym("bot")) } else { nrlen }), nblen, npr1, nbrng, (if al_truthy(&(rr_chg)) { map_put(nrrng, nm, sym("top")) } else { nrrng }), widen_p, (if al_truthy(&(ch1)) { ch1 } else { (if al_truthy(&(rl_chg)) { rl_chg } else { rr_chg }) }))
        }
    }
}

/// Build map `fn-name -> (list rpo idom be-m inst-tgts)` once before the AIR-L IPA fixpoint loop.
/// Functions with non-handler `h.case` targets include all body-referenced blocks in `rpo` with empty conservative `idom`.
/// Compute `(fn-name . (list rpo idom be-m inst-tgts))` for one function (pure, order-independent).
// local
fn xa_air_ipa_lr_pri_one(fn_: Val) -> Val {
    let blks = xa_air_fn_blocks(fn_);
    let nb = blks.len();
    let blkidx = xa_air_fn_blkidx(fn_);
    if (nb == 0) {
        None
    } else {
        let it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, HashMap::new());
        let has_it = (it.len() > 0);
        let nm = xa_air_fn_name(fn_).to_string();
        if (nb == 1) {
            let rpo = vec![0];
            let rpos = map_put(HashMap::new(), 0, 0);
            cons(
                nm,
                vec![
                    rpo,
                    map_put(HashMap::new(), 0, 0),
                    xa_air_ipa_lr_be_scan(rpo, blks, blkidx, rpos, HashMap::new()),
                    it
                ]
            )
        } else if (al_truthy(&(has_it)) && (!(al_truthy(&(xa_air_opt_has_handler_p(blks, 0, nb)))))) {
            let rpo = head(xa_air_opt_blks_rpo_opt(blks, blkidx, true));
            let rpos = xa_air_opt_build_rpo_num(rpo, 0, HashMap::new());
            cons(
                nm,
                vec![rpo, HashMap::new(), xa_air_ipa_lr_be_scan(rpo, blks, blkidx, rpos, HashMap::new()), it]
            )
        } else {
            let pri = xa_air_opt_blks_pri(blks, blkidx);
            let rpo = nth(1, pri);
            let rpos = xa_air_opt_build_rpo_num(rpo, 0, HashMap::new());
            cons(nm, vec![rpo, nth(2, pri), xa_air_ipa_lr_be_scan(rpo, blks, blkidx, rpos, HashMap::new()), it])
        }
    }
}

// local
fn xa_air_ipa_lr_pris_put(v: Vec<Val>, i: i64, n: i64, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        let p = al_vec_ref(v, i);
        xa_air_ipa_lr_pris_put(v, al_wrap((i + 1)), n, (if p.is_none() { acc } else { map_put(acc, head(p), tail(p)) }))
    }
}

pub fn xa_air_ipa_lr_pris(fns: Val, acc: Val) -> Val {
    if ((acc.len() == 0) && (xa_list_len(fns) >= 8)) {
        let rv = pmap_vec(xa_air_ipa_lr_pri_one, xa_air_list_to_vec(fns));
        xa_air_ipa_lr_pris_put(rv, 0, rv.len(), HashMap::new())
    } else if fns.is_none() {
        acc
    } else {
        let p = xa_air_ipa_lr_pri_one(head(fns));
        xa_air_ipa_lr_pris(tail(fns), (if p.is_none() { acc } else { map_put(acc, head(p), tail(p)) }))
    }
}

/// True when no function name in `fns` contains `:` (guarantees first-`:` prefix slicing in `xa-air-ipa-lr-slice-by-fn` is injective).
// local
fn xa_air_ipa_lr_no_colon_fns_p(fns: Val) -> bool {
    if fns.is_none() {
        true
    } else if (string_find(xa_air_fn_name(head(fns)).to_string(), ":", 0) >= 0) {
        None
    } else {
        xa_air_ipa_lr_no_colon_fns_p(tail(fns))
    }
}

/// Group `nm:bn:idx -> v` entries of `bm` by function-name prefix `nm` (before first `:`) in O(|bm|) once per round,
/// so each parallel `xa-air-ipa-lr-round-one` worker receives its exact seeded `nblen`/`nbrng` slice (100% sequential parity).
// local
fn xa_air_ipa_lr_slice_by_fn(bm: Val) -> Val {
    if (bm.len() == 0) {
        HashMap::new()
    } else {
        al_map_fold((|acc, k, v| {
            let s = (if stringp(k) { k } else { k.to_string() });
            let p = string_find(s, ":", 0);
            if (p < 0) {
                acc
            } else {
                let fnm = (&s[0..p] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                let old = acc.get(fnm);
                map_put(acc, fnm, map_put((if old.is_none() { HashMap::new() } else { old }), k, v))
            }
        }), HashMap::new(), bm)
    }
}

/// Merge one worker's delta length/range maps into `(nplen nrlen nblen nprng nbrng nrrng chg)` deterministically.
// local
fn xa_air_ipa_lr_merge_len_m(dm: Val, acc: Val, chg: Val) -> Val {
    al_map_fold((|st, k, v| {
        let m = head(st);
        let old = m.get(k);
        let nv = xa_air_ipa_lr_len_meet(old, v);
        if (old == nv) {
            st
        } else {
            cons(map_put(m, k, nv), true)
        }
    }), cons(acc, chg), dm)
}

// local
fn xa_air_ipa_lr_merge_rng_m(dm: Val, acc: Val, widen_p: Val, chg: Val) -> Val {
    al_map_fold((|st, k, v| {
        let m = head(st);
        let old = m.get(k);
        let nv = xa_air_ipa_lr_rng_join(old, v, widen_p);
        if (old == nv) {
            st
        } else {
            cons(map_put(m, k, nv), true)
        }
    }), cons(acc, chg), dm)
}

// local
fn xa_air_ipa_lr_round_one(t0: Val) -> Val {
    let fn_ = nth(0, t0);
    let sh = nth(1, t0);
    let nm = xa_air_fn_name(fn_).to_string();
    let pi = (nth(0, sh)).get(nm);
    if pi.is_none() {
        None
    } else {
        let bl0 = {
            let m = (nth(10, sh)).get(nm);
            if m.is_none() {
                HashMap::new()
            } else {
                m
            }
        };
        let br0 = {
            let m = (nth(11, sh)).get(nm);
            if m.is_none() {
                HashMap::new()
            } else {
                m
            }
        };
        xa_air_ipa_lr_fn_rpo(fn_, nth(0, pi), pi, nth(1, sh), nth(2, sh), nth(3, sh), nth(4, sh), nth(5, sh), nth(6, sh), nth(7, sh), nth(8, sh), HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), bl0, HashMap::new(), br0, HashMap::new(), nth(9, sh), None)
    }
}

// local
fn xa_air_ipa_lr_round_mk(fns: Val, sh: Val, acc: Val) -> Val {
    if fns.is_none() {
        xa_air_list_to_vec(reverse(acc))
    } else {
        xa_air_ipa_lr_round_mk(tail(fns), sh, cons(vec![head(fns), sh], acc))
    }
}

// local
fn xa_air_ipa_lr_round_merge(rv: Vec<Val>, i: i64, n: i64, nplen: Val, nrlen: Val, nblen: Val, nprng: Val, nbrng: Val, nrrng: Val, widen_p: Val, chg: Val) -> Val {
    if (i >= n) {
        vec![nplen, nrlen, nblen, nprng, nbrng, nrrng, chg]
    } else {
        let r = al_vec_ref(rv, i);
        if r.is_none() {
            xa_air_ipa_lr_round_merge(rv, al_wrap((i + 1)), n, nplen, nrlen, nblen, nprng, nbrng, nrrng, widen_p, chg)
        } else {
            let p1 = xa_air_ipa_lr_merge_len_m(nth(0, r), nplen, chg);
            let p2 = xa_air_ipa_lr_merge_len_m(nth(1, r), nrlen, tail(p1));
            let p3 = xa_air_ipa_lr_merge_len_m(nth(2, r), nblen, tail(p2));
            let p4 = xa_air_ipa_lr_merge_rng_m(nth(3, r), nprng, widen_p, tail(p3));
            let p5 = xa_air_ipa_lr_merge_rng_m(nth(4, r), nbrng, widen_p, tail(p4));
            let p6 = xa_air_ipa_lr_merge_rng_m(nth(5, r), nrrng, widen_p, tail(p5));
            xa_air_ipa_lr_round_merge(rv, al_wrap((i + 1)), n, head(p1), head(p2), head(p3), head(p4), head(p5), head(p6), widen_p, tail(p6))
        }
    }
}

/// Sequential fallback loop for `xa-air-ipa-lr-round` (used on widening rounds, < 8 fns, or colon-bearing fn names).
// local
fn xa_air_ipa_lr_round_seq(fns: Val, pris: Val, cands: Val, lpres: Val, plen: Val, rlen: Val, blen: Val, prng: Val, brng: Val, rrng: Val, nplen: Val, nrlen: Val, nblen: Val, nprng: Val, nbrng: Val, nrrng: Val, widen_p: Val, chg: Val) -> Val {
    if fns.is_none() {
        vec![nplen, nrlen, nblen, nprng, nbrng, nrrng, chg]
    } else {
        let fn_ = head(fns);
        let nm = xa_air_fn_name(fn_).to_string();
        let pi = pris.get(nm);
        let r = if pi.is_none() {
            vec![nplen, nrlen, nblen, nprng, nbrng, nrrng, chg]
        } else {
            xa_air_ipa_lr_fn_rpo(fn_, nth(0, pi), pi, cands, lpres, plen, rlen, blen, prng, brng, rrng, HashMap::new(), HashMap::new(), nplen, nrlen, nblen, nprng, nbrng, nrrng, widen_p, chg)
        };
        xa_air_ipa_lr_round_seq(tail(fns), pris, cands, lpres, plen, rlen, blen, prng, brng, rrng, nth(0, r), nth(1, r), nth(2, r), nth(3, r), nth(4, r), nth(5, r), widen_p, nth(6, r))
    }
}

/// One synchronous IPA round over all module functions (exact parallel `pmap-vec` for `not widen-p` rounds >= 8 fns
/// with colon-free function names, pre-slicing `nblen`/`nbrng` per function for 100% sequential parity).
pub fn xa_air_ipa_lr_round(fns: Val, pris: Val, cands: Val, lpres: Val, plen: Val, rlen: Val, blen: Val, prng: Val, brng: Val, rrng: Val, nplen: Val, nrlen: Val, nblen: Val, nprng: Val, nbrng: Val, nrrng: Val, widen_p: Val, chg: Val) -> Val {
    if ((!al_truthy(&(widen_p))) &&
        (xa_list_len(fns) >= 8) &&
        al_truthy(&(xa_air_ipa_lr_no_colon_fns_p(fns)))) {
        let bl_by = xa_air_ipa_lr_slice_by_fn(nblen);
        let br_by = xa_air_ipa_lr_slice_by_fn(nbrng);
        let sh = vec![pris, cands, lpres, plen, rlen, blen, prng, brng, rrng, None, bl_by, br_by];
        let rv = pmap_vec(xa_air_ipa_lr_round_one, xa_air_ipa_lr_round_mk(fns, sh, None));
        xa_air_ipa_lr_round_merge(rv, 0, rv.len(), nplen, nrlen, nblen, nprng, nbrng, nrrng, None, chg)
    } else {
        xa_air_ipa_lr_round_seq(fns, pris, cands, lpres, plen, rlen, blen, prng, brng, rrng, nplen, nrlen, nblen, nprng, nbrng, nrrng, widen_p, chg)
    }
}

/// Unordered `map-fold` Cousot narrowing intersection (exact equivalent of `xa-air-ipa-lr-narrow-inter`, zero `map-keys`).
// local
fn xa_air_ipa_lr_narrow_inter_fold(m_old: Val, m_new: Val) -> Val {
    al_map_fold((|out, k, ov| {
        if out.is_none() {
            None
        } else {
            let nv = m_new.get(k);
            if (ov.is_none() || al_eq(ov, sym("bot"))) {
                out
            } else if (nv.is_none() || al_eq(nv, sym("bot")) || al_eq(nv, sym("top"))) {
                map_put(out, k, ov)
            } else if al_eq(ov, sym("top")) {
                map_put(out, k, nv)
            } else if (pairp(ov) && pairp(nv)) {
                let lo = (if head(ov).is_none() { head(nv) } else { (if head(nv).is_none() { head(ov) } else { (if (head(nv) > head(ov)) { head(nv) } else { head(ov) }) }) });
                let hi = (if tail(ov).is_none() { tail(nv) } else { (if tail(nv).is_none() { tail(ov) } else { (if (tail(nv) < tail(ov)) { tail(nv) } else { tail(ov) }) }) });
                if al_truthy(&(xa_air_ipa_lr_rng_ok_p(lo, hi))) {
                    map_put(out, k, cons(lo, hi))
                } else {
                    None
                }
            } else {
                None
            }
        }
    }), HashMap::new(), m_old)
}

/// Sound Cousot narrowing loop (`rem` steps) `X_{k+1} = X_k ∩ F(X_k)` from verified post-fixpoint `X_0`.
pub fn xa_air_ipa_lr_narrow(fns: Val, pris: Val, cands: Val, lpres: Val, plen: Val, rlen: Val, blen: Val, prng: Val, brng: Val, rrng: Val, rem: i64) -> Val {
    if (rem <= 0) {
        vec![plen, rlen, blen, prng, brng, rrng]
    } else {
        let nr = xa_air_ipa_lr_round(fns, pris, cands, lpres, plen, rlen, blen, prng, brng, rrng, plen, rlen, blen, HashMap::new(), HashMap::new(), HashMap::new(), None, None);
        let pr1 = xa_air_ipa_lr_narrow_inter_fold(prng, nth(3, nr));
        let br1 = (if pr1.is_none() { None } else { xa_air_ipa_lr_narrow_inter_fold(brng, nth(4, nr)) });
        let rr1 = (if br1.is_none() { None } else { xa_air_ipa_lr_narrow_inter_fold(rrng, nth(5, nr)) });
        if (pr1.is_none() || br1.is_none() || rr1.is_none()) {
            vec![plen, rlen, blen, HashMap::new(), HashMap::new(), HashMap::new()]
        } else if ((pr1 == prng) && (br1 == brng) && (rr1 == rrng)) {
            vec![plen, rlen, blen, pr1, br1, rr1]
        } else {
            xa_air_ipa_lr_narrow(fns, pris, cands, lpres, plen, rlen, blen, pr1, br1, rr1, al_wrap((rem - 1)))
        }
    }
}

/// Iterate AIR-L IPA fixpoint (exact rounds 0..11, directional widening 12..35, then 8 Cousot narrowing steps).
// local
fn xa_air_ipa_lr_fixpoint(fns: Val, pris: Val, cands: Val, lpres: Val, plen: Val, rlen: Val, blen: Val, prng: Val, brng: Val, rrng: Val, rnd: i64) -> Val {
    if (rnd >= 36) {
        None
    } else {
        let widen_p = (rnd >= 12);
        let r = xa_air_ipa_lr_round(fns, pris, cands, lpres, plen, rlen, blen, prng, brng, rrng, plen, rlen, blen, prng, brng, rrng, widen_p, None);
        if al_truthy(&(nth(6, r))) {
            xa_air_ipa_lr_fixpoint(fns, pris, cands, lpres, nth(0, r), nth(1, r), nth(2, r), nth(3, r), nth(4, r), nth(5, r), al_wrap((rnd + 1)))
        } else {
            xa_air_ipa_lr_narrow(fns, pris, cands, lpres, nth(0, r), nth(1, r), nth(2, r), nth(3, r), nth(4, r), nth(5, r), 8)
        }
    }
}

/// Check whether length maps `(plen rlen blen)` stabilized between two rounds.
// local
fn xa_air_ipa_lr_len_only_fp(fns: Val, pris: Val, cands: Val, lpres: Val, plen: Val, rlen: Val, blen: Val, rnd: i64) -> Val {
    if (rnd >= 18) {
        None
    } else {
        let r = xa_air_ipa_lr_round(fns, pris, cands, lpres, plen, rlen, blen, HashMap::new(), HashMap::new(), HashMap::new(), plen, rlen, blen, HashMap::new(), HashMap::new(), HashMap::new(), true, None);
        if ((plen == nth(0, r)) && (rlen == nth(1, r)) && (blen == nth(2, r))) {
            vec![nth(0, r), nth(1, r), nth(2, r), HashMap::new(), HashMap::new(), HashMap::new()]
        } else {
            xa_air_ipa_lr_len_only_fp(fns, pris, cands, lpres, nth(0, r), nth(1, r), nth(2, r), al_wrap((rnd + 1)))
        }
    }
}

/// Replace or insert `(range lo hi)` in fact list `fs`, returning `(fs1 . chg)` only if strictly tighter.
// local
fn xa_air_ipa_lr_add_rng(fs: Val, lo: Val, hi: Val) -> Val {
    let old = xa_air_opt_kb_param_rng(fs);
    if (pairp(old) && (head(old) >= lo) && (tail(old) <= hi)) {
        cons(fs, None)
    } else {
        let nlo = (if pairp(old) { (if (lo > head(old)) { lo } else { head(old) }) } else { lo });
        let nhi = (if pairp(old) { (if (hi < tail(old)) { hi } else { tail(old) }) } else { hi });
        if (nlo > nhi) {
            cons(fs, None)
        } else {
            cons(cons(vec!["range", nlo, nhi], xa_air_ipa_lr_drop_rng(fs, None)), true)
        }
    }
}

/// Remove existing `(range ...)` facts from `fs`.
pub fn xa_air_ipa_lr_drop_rng(fs: Val, acc: Val) -> Val {
    if fs.is_none() {
        reverse(acc)
    } else if (pairp(head(fs)) && (head(head(fs)).to_string() == "range")) {
        xa_air_ipa_lr_drop_rng(tail(fs), acc)
    } else {
        xa_air_ipa_lr_drop_rng(tail(fs), cons(head(fs), acc))
    }
}

/// Stamp converged `(len-is K)` and `(range lo hi)` onto param list `ps` under `key-pfx`.
pub fn xa_air_ipa_lr_stamp_ps(ps: Val, key_pfx: Val, idx: i64, len_m: Val, rng_m: Val, acc: Val, chg: Val) -> Val {
    if ps.is_none() {
        cons(reverse(acc), chg)
    } else {
        let p = head(ps);
        let k = concat(key_pfx, ":", idx.to_string());
        let fs0 = xa_air_v_param_facts(p);
        let lv = len_m.get(k);
        let add_l = if pairp(lv) {
            if al_eq(head(lv), sym("len")) {
                if al_truthy(&(xa_air_dp_vec_kind_p(fs0))) {
                    xa_air_dp_len_is_fact(fs0).is_none()
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        };
        let fs1 = (if al_truthy(&(add_l)) { cons(vec!["len-is", tail(lv)], fs0) } else { fs0 });
        let rv = rng_m.get(k);
        let rr = if (pairp(rv) && al_truthy(&(xa_air_v_has_fact_p(fs1, "fix")))) {
            {
                let rlo = (if head(rv).is_none() { -1152921504606846976 } else { head(rv) });
                let rhi = (if tail(rv).is_none() { 1152921504606846975 } else { tail(rv) });
                if ((rlo <= rhi) && ((rlo > -1152921504606846976) || (rhi < 1152921504606846975))) {
                    xa_air_ipa_lr_add_rng(fs1, rlo, rhi)
                } else {
                    cons(fs1, None)
                }
            }
        } else {
            cons(fs1, None)
        };
        let pchg = (if al_truthy(&(add_l)) { add_l } else { tail(rr) });
        xa_air_ipa_lr_stamp_ps(tail(ps), key_pfx, al_wrap((idx + 1)), len_m, rng_m, cons(
            if al_truthy(&(pchg)) {
                vec![xa_air_v_param_name(p), xa_air_v_param_type(p), head(rr)]
            } else {
                p
            },
            acc
        ), (if al_truthy(&(chg)) { chg } else { pchg }))
    }
}

/// Stamp converged facts onto non-entry, non-handler, non-`inst-tgts` blocks (params + call-result lengths/ranges) of `fn`.
pub fn xa_air_ipa_lr_stamp_blks(nm: Val, blks: Val, b: i64, nb: i64, is_cand: Val, inst_tgts: Val, rlen: Val, rrng: Val, blen: Val, brng: Val, edits: Val) -> Val {
    if (b >= nb) {
        edits
    } else {
        let blk = al_vec_ref(blks, b);
        let bn = xa_air_blk_name(blk).to_string();
        let bps = xa_air_blk_params(blk);
        let bp_r = if ((!al_truthy(&(is_cand))) ||
                bps.is_none() ||
                al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))) ||
                inst_tgts.contains_key(bn)) {
            cons(bps, None)
        } else {
            xa_air_ipa_lr_stamp_ps(bps, concat(nm, ":", bn), 0, blen, brng, None, None)
        };
        let insts = xa_air_blk_insts(blk);
        let ir = xa_air_ipa_lr_stamp_insts(insts, 0, insts.len(), rlen, rrng, None, None);
        xa_air_ipa_lr_stamp_blks(nm, blks, al_wrap((b + 1)), nb, is_cand, inst_tgts, rlen, rrng, blen, brng, if (al_truthy(&(tail(bp_r))) || al_truthy(&(tail(ir)))) {
            map_put(edits, b, xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                head(bp_r),
                head(ir),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            ))
        } else {
            edits
        })
    }
}

/// Stamp converged facts onto entry/loop params and call-result lengths/ranges, applying `rel-m` `len-sub` seeds via `dom-prop`.
/// Apply inferred IPA facts to one function (pure, order-preserving `pmap-vec` worker for >= 8 fns).
// local
fn xa_air_ipa_lr_apply_one(t0: Val) -> Val {
    let fn_ = head(t0);
    let sh = tail(t0);
    let pris = nth(0, sh);
    let cands = nth(1, sh);
    let plen = nth(2, sh);
    let rlen = nth(3, sh);
    let blen = nth(4, sh);
    let prng = nth(5, sh);
    let brng = nth(6, sh);
    let rrng = nth(7, sh);
    let rel_m = nth(8, sh);
    let nm = xa_air_fn_name(fn_).to_string();
    let is_cand = cands.contains_key(nm);
    let pi = pris.get(nm);
    let inst_tgts = (if pairp(pi) { nth(3, pi) } else { HashMap::new() });
    let blks = xa_air_fn_blocks(fn_);
    let nb = blks.len();
    if (nb == 0) {
        fn_
    } else {
        let b0 = blks[0];
        let b0_ok = if al_truthy(&(is_cand)) {
            (!inst_tgts.contains_key(xa_air_blk_name(b0).to_string()))
        } else {
            None
        };
        let rseed = if al_truthy(&(b0_ok)) {
            xa_air_ipa_lsub_seed_ps(
                nm,
                xa_air_blk_params(b0),
                0,
                xa_air_blk_params(b0),
                rel_m,
                None,
                HashMap::new()
            )
        } else {
            HashMap::new()
        };
        let has_rel = (rseed.len() > 0);
        let fp_r = if al_truthy(&(b0_ok)) {
            xa_air_ipa_lr_stamp_ps(xa_air_fn_params(fn_), nm, 0, plen, prng, None, None)
        } else {
            cons(xa_air_fn_params(fn_), None)
        };
        let bp_r = if al_truthy(&(b0_ok)) {
            xa_air_ipa_lr_stamp_ps(xa_air_blk_params(b0), nm, 0, plen, prng, None, None)
        } else {
            cons(xa_air_blk_params(b0), None)
        };
        let i0 = xa_air_blk_insts(b0);
        let ir0 = xa_air_ipa_lr_stamp_insts(i0, 0, i0.len(), rlen, rrng, None, None);
        let ed0 = if (al_truthy(&(tail(bp_r))) || al_truthy(&(tail(ir0)))) {
            map_put(HashMap::new(), 0, xa_air_mk_blk(
                0,
                xa_air_blk_name(b0),
                head(bp_r),
                head(ir0),
                xa_air_blk_term(b0),
                xa_air_blk_attrs(b0)
            ))
        } else {
            HashMap::new()
        };
        let edits = xa_air_ipa_lr_stamp_blks(nm, blks, 1, nb, is_cand, inst_tgts, rlen, rrng, blen, brng, ed0);
        if ((!al_truthy(&(tail(fp_r)))) && (edits.len() == 0) && (!al_truthy(&(has_rel)))) {
            fn_
        } else {
            let nblks = (if (edits.len() == 0) { blks } else { xa_air_opt_h_merge_blks(blks, 0, nb, edits, None) });
            let fn1 = if ((!al_truthy(&(tail(fp_r)))) && (edits.len() == 0)) {
                fn_
            } else {
                xa_air_opt_rebuild_fn(
                    xa_air_mk_fn(
                        xa_air_fn_name(fn_),
                        head(fp_r),
                        xa_air_fn_rets(fn_),
                        xa_air_fn_effects(fn_),
                        xa_air_fn_caps(fn_),
                        nblks,
                        HashMap::new(),
                        None,
                        HashMap::new(),
                        xa_air_fn_attrs(fn_)
                    ),
                    nblks
                )
            };
            let fn1r = (if al_truthy(&(has_rel)) { xa_air_opt_l_dom_prop_core_rel(fn1, rseed) } else { fn1 });
            if (al_eq(fn1r, fn_) && (!al_truthy(&(tail(fp_r)))) && (edits.len() == 0)) {
                fn_
            } else {
                xa_air_opt_unbox_tag_iv_fn(xa_air_opt_drop_dead_bp_fn(xa_air_opt_licm_fn(xa_air_opt_l_fn_pre(fn1r))))
            }
        }
    }
}

// local
fn xa_air_ipa_lr_apply_fns(fns: Val, pris: Val, cands: Val, plen: Val, rlen: Val, blen: Val, prng: Val, brng: Val, rrng: Val, rel_m: Val, acc: Val) -> Val {
    let sh = vec![pris, cands, plen, rlen, blen, prng, brng, rrng, rel_m];
    if (acc.is_none() && (xa_list_len(fns) >= 8)) {
        xa_be_x64_vec_to_list(pmap_vec(xa_air_ipa_lr_apply_one, xa_air_opt_par_mk_tasks(fns, sh, None)))
    } else if fns.is_none() {
        reverse(acc)
    } else {
        xa_air_ipa_lr_apply_fns(tail(fns), pris, cands, plen, rlen, blen, prng, brng, rrng, rel_m, cons(xa_air_ipa_lr_apply_one(cons(head(fns), sh)), acc))
    }
}

/// Whole-module AIR-L IPA pass inferring exact `(len-is K)`, `(range lo hi)`, and relational `len(s) - K` bounds.
pub fn xa_air_ipa_len_range_l_mod(fns: Val, mod_data: Val) -> Val {
    if fns.is_none() {
        fns
    } else {
        let sc = xa_air_ipa2_scan_fns(fns, xa_air_ipa2_scan_data(mod_data, HashMap::new()), HashMap::new());
        let cands = xa_air_ipa2_build_cands(fns, head(sc), tail(sc), HashMap::new());
        if (cands.len() == 0) {
            fns
        } else {
            let pris = xa_air_ipa_lr_pris(fns, HashMap::new());
            let lpres = xa_air_ipa_lr_lpres(fns, pris, HashMap::new());
            let fxp0 = xa_air_ipa_lr_fixpoint(fns, pris, cands, lpres, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), 0);
            let fxp = if fxp0.is_none() {
                xa_air_ipa_lr_len_only_fp(fns, pris, cands, lpres, HashMap::new(), HashMap::new(), HashMap::new(), 0)
            } else {
                fxp0
            };
            let rel_m = xa_air_ipa_lsub_mod(fns, pris, cands);
            if (fxp.is_none() && (rel_m.len() == 0)) {
                fns
            } else {
                xa_air_ipa_lr_apply_fns(fns, pris, cands, (if fxp.is_none() { HashMap::new() } else { nth(0, fxp) }), (if fxp.is_none() { HashMap::new() } else { nth(1, fxp) }), (if fxp.is_none() { HashMap::new() } else { nth(2, fxp) }), (if fxp.is_none() { HashMap::new() } else { nth(3, fxp) }), (if fxp.is_none() { HashMap::new() } else { nth(4, fxp) }), (if fxp.is_none() { HashMap::new() } else { nth(5, fxp) }), rel_m, None)
            }
        }
    }
}

/// ---- 5. Callee-Clean x86-64 `"sv-nomv"` Promotion ----
/// Audited single-value, non-closure runtime entries guaranteed never to write a non-zero `gs:[224]` MV marker.
/// Excludes all closure/HOF/JIT/try/parallel/unwind/MV entries (`rt_call_clo*`, `rt_apply*`, `rt_b_apply`,
/// `rt_b_funcall`, `rt_b_xa_*`, `rt_b_map_fold`, `rt_b_pvec_fold`, `rt_b_pmap*`, `rt_b_pfold*`, `rt_ffi_f64_dot_norm_ptr`,
/// `rt_unwind_return`, `rt_tail_guard`, `rt_w2s_*`, `rt_w2p_*`, `rt_pool_*`, `rt_acr_*`).
// local
fn xa_air_ipa_svnm_rt_set(xs: Val, m: Val) -> Val {
    if xs.is_none() {
        m
    } else {
        xa_air_ipa_svnm_rt_set(tail(xs), map_put(m, head(xs), true))
    }
}

/// O(1) membership map of audited single-value non-closure runtime entries (built once per module pass).
pub fn xa_air_ipa_svnm_x64_rt_map() -> Val {
    xa_air_ipa_svnm_rt_set(vec![
        "rt_prim_oob",
        "rt_prim_oob_val",
        "rt_err_i32_rng",
        "rt_err_u8_rng",
        "rt_err_type",
        "rt_err_type_val",
        "rt_err_pair",
        "rt_err_pair_val",
        "rt_err_not_num",
        "rt_err_not_num_val",
        "rt_err_not_str",
        "rt_err_not_str_val",
        "rt_err_not_vec",
        "rt_err_arity",
        "rt_err_notfn",
        "rt_err_i64_val",
        "rt_err_len_type",
        "rt_err_str_big",
        "rt_div_zero",
        "rt_sb_stack_err",
        "rt_sb_cap_err",
        "rt_b_error",
        "rt_fatal_str",
        "rt_rem_slot",
        "rt_alloc",
        "rt_alloc_slow",
        "rt_alloc_clo",
        "rt_cons_slow",
        "rt_str_alloc",
        "rt_str_alloc_slow",
        "rt_vec_slow",
        "rt_f64_box",
        "rt_i64_to_val",
        "rt_val_to_i64",
        "rt_val_to_raw_i64",
        "rt_try_unbox_i64",
        "rt_w1d_vec_writable",
        "rt_w1d_in_nursery",
        "rt_arena_enter",
        "rt_arena_exit",
        "rt_b_car",
        "rt_b_cdr",
        "rt_b_list",
        "rt_b_length",
        "rt_b_len",
        "rt_b_nth",
        "rt_b_elt",
        "rt_b_append",
        "rt_b_member",
        "rt_b_assoc",
        "rt_b_vec",
        "rt_b_vec_len",
        "rt_b_vec_set",
        "rt_fbip_vec_set",
        "rt_b_list_to_vec",
        "rt_b_put",
        "rt_b_make_map",
        "rt_b_map_has",
        "rt_b_map_del",
        "rt_b_map_keys",
        "rt_b_map_len",
        "rt_fbip_map_put",
        "rt_b_string_length",
        "rt_b_string_append",
        "rt_b_string_join",
        "rt_b_string_ref",
        "rt_b_char_code",
        "rt_b_char_code_at",
        "rt_b_string_downcase",
        "rt_b_string_eq_at",
        "rt_b_string_find",
        "rt_b_symbol_to_string",
        "rt_b_string_to_symbol",
        "rt_b_number_to_string",
        "rt_b_string_to_number",
        "rt_b_int",
        "rt_b_str",
        "rt_b_sym",
        "rt_b_f64",
        "rt_b_format_sexp",
        "rt_b_format_program",
        "rt_b_parse_lisp",
        "rt_b_print",
        "rt_b_print_str",
        "rt_b_print_err",
        "rt_b_print_err_str",
        "rt_b_write_stdout",
        "rt_b_read_file",
        "rt_b_write_file",
        "rt_b_read_line",
        "rt_b_bytes_write_file",
        "rt_b_write_elf_raw",
        "rt_b_sys_time_ns",
        "rt_b_sys_wall_seconds",
        "rt_b_sys_argv",
        "rt_b_cli_args",
        "rt_b_sys_stat",
        "rt_b_sys_exec",
        "rt_b_add",
        "rt_b_sub",
        "rt_b_mul",
        "rt_b_lt",
        "rt_b_gt",
        "rt_b_le",
        "rt_b_ge",
        "rt_b_num_eq",
        "rt_b_numberp",
        "rt_b_null",
        "rt_b_not",
        "rt_b_pairp",
        "rt_b_symbolp",
        "rt_b_stringp",
        "rt_b_functionp",
        "rt_b_vecp",
        "rt_b_eq",
        "rt_b_fx_add",
        "rt_b_fx_sub",
        "rt_b_fx_mul",
        "rt_b_fx_div",
        "rt_b_fx_mod",
        "rt_b_fx_lt",
        "rt_b_fx_gt",
        "rt_b_fx_le",
        "rt_b_fx_ge",
        "rt_b_fx_eq",
        "rt_b_fxand",
        "rt_b_fxor",
        "rt_b_fxxor",
        "rt_b_fxshl",
        "rt_b_fxshr",
        "rt_b_fxmulhi",
        "rt_b_i64_vec_make",
        "rt_b_i64_vec_len",
        "rt_b_i64_vec_ref",
        "rt_b_i64_vec_set",
        "rt_fbip_i64_vec_set",
        "rt_b_i32_vec_make",
        "rt_b_i32_vec_len",
        "rt_b_i32_vec_ref",
        "rt_b_i32_vec_set",
        "rt_fbip_i32_vec_set",
        "rt_b_u8_vec_make",
        "rt_b_u8_vec_len",
        "rt_b_u8_vec_ref",
        "rt_b_u8_vec_set",
        "rt_fbip_u8_vec_set",
        "rt_b_u8_vec_copy",
        "rt_fbip_u8_vec_copy",
        "rt_b_f64_vec_make",
        "rt_b_f64_vec_len",
        "rt_b_f64_vec_ref",
        "rt_b_f64_vec_set",
        "rt_fbip_f64_vec_set",
        "rt_b_f32_vec_make",
        "rt_b_f32_vec_len",
        "rt_b_f32_vec_ref",
        "rt_b_f32_vec_set",
        "rt_fbip_f32_vec_set",
        "rt_b_strbuf_make",
        "rt_b_strbuf_push",
        "rt_b_strbuf_push_byte",
        "rt_b_strbuf_finish",
        "rt_fbip_strbuf_push",
        "rt_fbip_strbuf_push_byte",
        "rt_b_bytes_len",
        "rt_b_bytes_byte",
        "rt_b_bytes_concat",
        "rt_b_bytes_u32",
        "rt_b_bytes_u64",
        "rt_b_bytes_from_str",
        "rt_b_bytes_to_str",
        "rt_b_bytes_sub",
        "rt_b_pvec_make",
        "rt_b_pvec_len",
        "rt_b_pvec_get",
        "rt_b_pvec_set",
        "rt_b_pvec_push",
        "rt_b_slice_len",
        "rt_b_slice_ref",
        "rt_b_slice_to_string"
    ], HashMap::new())
}

/// Strict O(1) allowlist check for runtime entries proven single-value and `gs:[224]`-neutral.
// local
fn xa_air_ipa_svnm_x64_rt_ok_p(rtn: Val, rt_m: Val) -> Val {
    al_or(xa_be_x64_peep_rt_sv_p(rtn), || rt_m.contains_key(rtn))
}

/// Record callee `tgt` and, for a W13-C worker symbol, its checked fallback partner in `deps`.
// local
fn xa_air_ipa_svnm_add_dep(tgt: Val, deps: Val) -> Val {
    let pt = xa_air_wproof_partner(tgt);
    if pt.is_none() {
        cons(tgt, deps)
    } else {
        cons(pt, cons(tgt, deps))
    }
}

/// Strict positive allowlist for instructions guaranteed never to dirty `gs:[224]`:
/// non-TLS/non-syscall `l.*`, SIMD `v.*`, `h.const`, `h.refine`, direct `call`/`call.u`, and audited `call.rt`.
// local
fn xa_air_ipa_svnm_x64_insts(insts: Val, i: i64, n: i64, rt_m: Val, deps: Val) -> Val {
    if (al_eq(deps, sym("bad")) || (i >= n)) {
        deps
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let args = xa_air_inst_args(ins);
        if ((op == "call") || (op == "call.u")) {
            if (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))) {
                xa_air_ipa_svnm_x64_insts(insts, al_wrap((i + 1)), n, rt_m, xa_air_ipa_svnm_add_dep(xa_air_v_op_arg1(head(args)).to_string(), deps))
            } else {
                sym("bad")
            }
        } else if (op == "call.rt") {
            let rtn = if (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))) {
                xa_air_v_op_arg1(head(args)).to_string()
            } else {
                None
            };
            if ((!rtn.is_none()) && al_truthy(&(xa_air_ipa_svnm_x64_rt_ok_p(rtn, rt_m)))) {
                xa_air_ipa_svnm_x64_insts(insts, al_wrap((i + 1)), n, rt_m, deps)
            } else {
                sym("bad")
            }
        } else if ((op == "h.const") ||
            (op == "h.refine") ||
            al_truthy(&(string_eq_at(op, 0, "v."))) ||
            al_truthy(&({
                let info = xa_air_op_info(op);
                (
                    (!info.is_none()) &&
                    (
                        (nth(0, info) == "l") &&
                        ((!(op == "l.tc.store")) && ((!(op == "l.sys")) && (!(op == "l.arena.exit"))))
                    )
                )
            }))) {
            xa_air_ipa_svnm_x64_insts(insts, al_wrap((i + 1)), n, rt_m, deps)
        } else {
            sym("bad")
        }
    }
}

/// Strict positive allowlist for blocks/terminators guaranteed never to dirty `gs:[224]`.
// local
fn xa_air_ipa_svnm_x64_blks(blks: Val, b: i64, nb: i64, raw_mv_p: Val, rt_m: Val, deps: Val) -> Val {
    if (al_eq(deps, sym("bad")) || (b >= nb)) {
        deps
    } else {
        let blk = al_vec_ref(blks, b);
        let insts = xa_air_blk_insts(blk);
        let d1 = if al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))) {
            sym("bad")
        } else {
            xa_air_ipa_svnm_x64_insts(insts, 0, insts.len(), rt_m, deps)
        };
        let tm = xa_air_blk_term(blk);
        let top = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
        let targs = (if tm.is_none() { None } else { xa_air_term_args(tm) });
        let d2 = (if al_eq(d1, sym("bad")) { sym("bad") } else { (if ((top == "tailcall") || (top == "tailcall.u")) { if (pairp(targs) && al_eq(xa_air_v_op_tag(head(targs)), sym("imm-sym"))) {
            xa_air_ipa_svnm_add_dep(xa_air_v_op_arg1(head(targs)).to_string(), d1)
        } else {
            sym("bad")
        } } else { (if ((top == "ret") && (xa_list_len(targs) <= (if al_truthy(&(raw_mv_p)) { 4 } else { 1 }))) { d1 } else { (if ((top == "jump") ||
            (top == "br") ||
            (top == "switch") ||
            (top == "trap") ||
            (top == "unreachable")) { d1 } else { sym("bad") }) }) }) });
        xa_air_ipa_svnm_x64_blks(blks, al_wrap((b + 1)), nb, raw_mv_p, rt_m, d2)
    }
}

/// Seed `(clean-m deps-al)` for all non-empty single-value (or `raw-mv` `<= 4` ret) functions whose direct body cannot dirty `gs:[224]`.
// local
fn xa_air_ipa_svnm_x64_seed(fns: Val, rt_m: Val, clean_m: Val, deps_al: Val) -> Val {
    if fns.is_none() {
        cons(clean_m, deps_al)
    } else {
        let fn_ = head(fns);
        let nm = xa_air_fn_name(fn_).to_string();
        let attrs = xa_air_fn_attrs(fn_);
        let blks = xa_air_fn_blocks(fn_);
        let nb = blks.len();
        let raw_mv_p = xa_air_v_has_attr_p(attrs, "raw-mv");
        let sv_p = if (nb > 0) {
            if (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "var-results"))))) {
                if al_truthy(&(raw_mv_p)) {
                    (xa_list_len(xa_air_fn_rets(fn_)) <= 4)
                } else {
                    (xa_list_len(xa_air_fn_rets(fn_)) <= 1)
                }
            } else {
                None
            }
        } else {
            None
        };
        let ds = if al_truthy(&(sv_p)) {
            xa_air_ipa_svnm_x64_blks(blks, 0, nb, raw_mv_p, rt_m, None)
        } else {
            sym("bad")
        };
        if al_eq(ds, sym("bad")) {
            xa_air_ipa_svnm_x64_seed(tail(fns), rt_m, clean_m, deps_al)
        } else {
            xa_air_ipa_svnm_x64_seed(tail(fns), rt_m, map_put(clean_m, nm, true), (if ds.is_none() { deps_al } else { cons(cons(nm, ds), deps_al) }))
        }
    }
}

/// GFP prune of callee-clean functions that cannot leave a non-zero `gs:[224]` MV marker.
// local
fn xa_air_ipa_svnm_x64_prune(al: Val, clean_m: Val, keep: Val, chg: Val) -> Val {
    if al.is_none() {
        if al_truthy(&(chg)) {
            xa_air_ipa_svnm_x64_prune(keep, clean_m, None, None)
        } else {
            clean_m
        }
    } else {
        let nm = head(head(al));
        let ds = tail(head(al));
        if (!clean_m.contains_key(nm)) {
            xa_air_ipa_svnm_x64_prune(tail(al), clean_m, keep, chg)
        } else if al_truthy(&(xa_air_pwf_ro_cs_in_p(ds, clean_m))) {
            xa_air_ipa_svnm_x64_prune(tail(al), clean_m, cons(head(al), keep), chg)
        } else {
            xa_air_ipa_svnm_x64_prune(tail(al), map_del(clean_m, nm), keep, true)
        }
    }
}

/// Promote `"sv-nomv-a64"` functions into x86-64 `"sv-nomv"` `ok-m` when every transitive callee is single-value
/// clean (so the function can never leave a non-zero `gs:[224]` marker and has zero MV callers).
pub fn xa_air_ipa_svnm_x64_clean(fns: Val, a64_m: Val, ok_m: Val) -> Val {
    xa_air_ipa_svnm_x64_merge(map_keys(a64_m), xa_air_ipa_svnm_x64_clean_map(fns), ok_m)
}

/// Add every key of `a64-m` present in `clean-m` into `ok-m`.
// local
fn xa_air_ipa_svnm_x64_merge(ks: Val, clean_m: Val, ok_m: Val) -> Val {
    if ks.is_none() {
        ok_m
    } else {
        let k = head(ks);
        xa_air_ipa_svnm_x64_merge(tail(ks), clean_m, (if clean_m.contains_key(k) { map_put(ok_m, k, true) } else { ok_m }))
    }
}

/// Replace `"sv-nomv-a64"` with `"sv-nomv"` in `attrs`.
// local
fn xa_air_ipa_svnm_upgrade_attrs(attrs: Val, acc: Val) -> Val {
    if attrs.is_none() {
        cons("sv-nomv", reverse(acc))
    } else if (head(attrs) == "sv-nomv-a64") {
        xa_air_ipa_svnm_upgrade_attrs(tail(attrs), acc)
    } else {
        xa_air_ipa_svnm_upgrade_attrs(tail(attrs), cons(head(attrs), acc))
    }
}

/// Compute the greatest-fixpoint map of functions whose transitive call graph never writes a non-zero `gs:[224]`.
pub fn xa_air_ipa_svnm_x64_clean_map(fns: Val) -> Val {
    let sd = xa_air_ipa_svnm_x64_seed(fns, xa_air_ipa_svnm_x64_rt_map(), HashMap::new(), None);
    xa_air_ipa_svnm_x64_prune(tail(sd), head(sd), None, None)
}

/// Post-PTW pass upgrading `"sv-nomv-a64"` functions (incl. freshly expanded `nogc` `__pwf` twins) to `"sv-nomv"`
/// once their transitive call graph is proven single-value clean.
pub fn xa_air_ipa_svnm_promote_x64(fns: Val) -> Val {
    xa_air_ipa_svnm_promote_loop(fns, xa_air_ipa_svnm_x64_clean_map(fns), None)
}

/// Upgrade each `"sv-nomv-a64"` function proven single-value clean in `clean-m` to `"sv-nomv"`.
// local
fn xa_air_ipa_svnm_promote_loop(fns: Val, clean_m: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else {
        let fn_ = head(fns);
        let nm = xa_air_fn_name(fn_).to_string();
        let attrs = xa_air_fn_attrs(fn_);
        let up_p = if clean_m.contains_key(nm) {
            if al_truthy(&(xa_air_v_has_attr_p(attrs, "sv-nomv-a64"))) {
                (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "sv-nomv")))))
            } else {
                None
            }
        } else {
            None
        };
        xa_air_ipa_svnm_promote_loop(tail(fns), clean_m, cons(
            if al_truthy(&(up_p)) {
                xa_air_mk_fn(
                    xa_air_fn_name(fn_),
                    xa_air_fn_params(fn_),
                    xa_air_fn_rets(fn_),
                    xa_air_fn_effects(fn_),
                    xa_air_fn_caps(fn_),
                    xa_air_fn_blocks(fn_),
                    xa_air_fn_valtbl(fn_),
                    xa_air_fn_valord(fn_),
                    xa_air_fn_blkidx(fn_),
                    xa_air_ipa_svnm_upgrade_attrs(attrs, None)
                )
            } else {
                fn_
            },
            acc
        ))
    }
}

/// Re-runs strength reduction, jump threading, and CFG/param simplification up to `rem` rounds on `-O2` functions
/// after `sc` merges single-pred blocks and exposes new local constant folds (such as `l.val.bits (h.const ...)`).
pub fn xa_air_opt_l_sc_sr_cascade(blks: Val, blkidx: Val, valtbl: Val, rr: Val, has_hnd: Val, has_hcase: Val, chg: Val, rem: Val) -> Val {
    if ((rem <= 0) || (blks.len() <= 1)) {
        vec![blks, blkidx, chg, rr]
    } else {
        let vr0 = xa_air_opt_rebuild_vt_loop(blks, 0, blks.len(), HashMap::new(), None, 0);
        let vt0 = (if vr0.is_none() { valtbl } else { nth(0, vr0) });
        let sr = xa_air_opt_l_sr_with_rpo_opt(blks, vt0, blkidx, has_hnd);
        let sr_blks = nth(0, sr);
        let sr_chg = nth(1, sr);
        if (!al_truthy(&(sr_chg))) {
            vec![blks, blkidx, chg, rr]
        } else {
            let tr = xa_air_opt_l_jump_thread_core_opt(sr_blks, has_hcase);
            let sc = xa_air_opt_l_simp_cfg_core(
                head(tr),
                blks,
                blkidx,
                vt0,
                None,
                (if al_truthy(&(has_hnd)) { has_hnd } else { has_hcase }),
                has_hcase
            );
            let sc_blks = nth(0, sc);
            let sc_bi = nth(1, sc);
            let sc_chg = nth(2, sc);
            let sc_rr = nth(3, sc);
            if (al_truthy(&(tail(tr))) || al_truthy(&(sc_chg))) {
                xa_air_opt_l_sc_sr_cascade(sc_blks, sc_bi, vt0, sc_rr, has_hnd, has_hcase, true, al_wrap((rem - 1)))
            } else {
                vec![sc_blks, sc_bi, true, sc_rr]
            }
        }
    }
}

/// Collects vars consumed outside `(l.eq|l.ne X 0)` (car) and outside `(l.and X 7)` (cdr) across all blocks.
pub fn xa_air_r2u64_tq_blks(blocks: Vec<Val>, b: i64, nb: i64, zq: Val, aq: Val) -> Val {
    if (b >= nb) {
        cons(zq, aq)
    } else {
        let blk = al_vec_ref(blocks, b);
        let iv = xa_air_blk_insts(blk);
        let tm = xa_air_blk_term(blk);
        let r = xa_air_r2u64_tq_is(iv, 0, iv.len(), zq, aq);
        let ta = (if tm.is_none() { None } else { xa_air_term_args(tm) });
        xa_air_r2u64_tq_blks(blocks, al_wrap((b + 1)), nb, xa_air_dbp_mark_ops(ta, head(r)), xa_air_dbp_mark_ops(ta, tail(r)))
    }
}

/// Instruction loop for `xa-air-r2u64-tq-blks`.
// local
fn xa_air_r2u64_tq_is(iv: Vec<Val>, i: i64, n: i64, zq: Val, aq: Val) -> Val {
    if (i >= n) {
        cons(zq, aq)
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
        let as_ = xa_air_inst_args(ins);
        let two = (xa_list_len(as_) == 2);
        let zt = if al_truthy(&(two)) {
            (
                ((op == "l.eq") || (op == "l.ne")) &&
                ((nth(0, as_) == vec![sym("imm-i"), 0]) || (nth(1, as_) == vec![sym("imm-i"), 0]))
            )
        } else {
            None
        };
        let at = if al_truthy(&(two)) {
            (
                (op == "l.and") &&
                ((nth(0, as_) == vec![sym("imm-i"), 7]) || (nth(1, as_) == vec![sym("imm-i"), 7]))
            )
        } else {
            None
        };
        xa_air_r2u64_tq_is(iv, al_wrap((i + 1)), n, (if al_truthy(&(zt)) { zq } else { xa_air_dbp_mark_ops(as_, zq) }), (if al_truthy(&(at)) { aq } else { xa_air_dbp_mark_ops(as_, aq) }))
    }
}

/// Marks web operands bad when a guard's tag word (or two-var `l.or`) feeds anything but a fixnum test.
pub fn xa_air_r2u64_gd_bad(ks: Val, m: Val, def_m: Val, vb_m: Val, w_m: Val, tq: Val, two: i64, bad_m: Val) -> Val {
    if ks.is_none() {
        bad_m
    } else {
        let g = m.get(head(ks));
        let andv = xa_air_r2u64_def_bin(def_m, nth(0, g), "l.eq", vec![sym("imm-i"), 0]);
        let orv = (if (two == 1) { nth(1, g) } else { None });
        let ok = (
            (!andv.is_none()) &&
            ((!head(tq).contains_key(andv)) && (orv.is_none() || (!tail(tq).contains_key(orv))))
        );
        let vs = (if (two == 1) { vec![nth(4, g), nth(5, g)] } else { vec![vb_m.get(nth(5, g))] });
        xa_air_r2u64_gd_bad(tail(ks), m, def_m, vb_m, w_m, tq, two, (if al_truthy(&(ok)) { bad_m } else { xa_air_r2u64_gd_mark(vs, w_m, bad_m) }))
    }
}

/// Puts every web member name of `vs` into `bad-m`.
// local
fn xa_air_r2u64_gd_mark(vs: Val, w_m: Val, bad_m: Val) -> Val {
    if vs.is_none() {
        bad_m
    } else if ((!pairp(head(vs))) && (!head(vs).is_none()) && w_m.contains_key(head(vs))) {
        xa_air_r2u64_gd_mark(tail(vs), w_m, map_put(bad_m, head(vs), true))
    } else {
        xa_air_r2u64_gd_mark(tail(vs), w_m, bad_m)
    }
}

/// Canonical operand for arm equivalence: an `h.const` fixnum var becomes its immediate.
// local
fn xa_air_r2u64_cq(op: Val, hc_m: Val) -> Val {
    if (al_eq(xa_air_v_op_tag(op), sym("var")) && hc_m.contains_key(xa_air_v_op_arg1(op))) {
        vec![sym("imm-i"), hc_m.get(xa_air_v_op_arg1(op))]
    } else {
        op
    }
}

/// True when operand `op` is `(var vn)`.
// local
fn xa_air_r2u64_isv(op: Val, vn: Val) -> Val {
    ((!vn.is_none()) && (al_eq(xa_air_v_op_tag(op), sym("var")) && (xa_air_v_op_arg1(op) == vn)))
}

/// Reversed `(dst a b)` selects of arm `iv` on condition `cv`, or 'bad when the arm holds unexpected ops or >1 store/call
/// (`mode`: 0=fast cmp, 1=slow cmp, 2=fast vec-set, 3=slow vec-set).
// local
fn xa_air_r2u64_arm_sels(iv: Vec<Val>, i: i64, n: i64, cv: Val, stv: Val, mode: i64, seen: Val, hc_m: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
        let as_ = xa_air_inst_args(ins);
        let ds = xa_air_inst_dsts(ins);
        let d0 = (if (pairp(ds) && tail(ds).is_none()) { xa_air_v_dst_name(head(ds)) } else { None });
        let na = xa_list_len(as_);
        let rn = if (pairp(as_) && al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym"))) {
            xa_air_v_op_arg1(head(as_)).to_string()
        } else {
            ""
        };
        if ((mode < 2) &&
            (!d0.is_none()) &&
            (op == "l.select") &&
            (na == 3) &&
            al_truthy(&(xa_air_r2u64_isv(nth(0, as_), cv)))) {
            xa_air_r2u64_arm_sels(iv, al_wrap((i + 1)), n, cv, stv, mode, seen, hc_m, cons(vec![d0, xa_air_r2u64_cq(nth(1, as_), hc_m), xa_air_r2u64_cq(nth(2, as_), hc_m)], acc))
        } else if ((!d0.is_none()) && al_truthy(&(xa_air_r2u64_pure_op_p(op)))) {
            xa_air_r2u64_arm_sels(iv, al_wrap((i + 1)), n, cv, stv, mode, seen, hc_m, acc)
        } else if ((mode == 2) &&
            (!al_truthy(&(seen))) &&
            ((op == "l.storex") || (op == "l.store")) &&
            (na > 0) &&
            al_truthy(&(xa_air_r2u64_isv(nth(al_wrap((na - 1)), as_), stv)))) {
            xa_air_r2u64_arm_sels(iv, al_wrap((i + 1)), n, cv, stv, mode, true, hc_m, acc)
        } else if ((!al_truthy(&(seen))) &&
            (!d0.is_none()) &&
            (op == "call.rt") &&
            (((mode == 1) && (!xa_air_r2u64_gen_cmp_op(rn).is_none())) ||
                ((mode == 3) && ((rn == "rt_fbip_i64_vec_set") || (rn == "rt_b_i64_vec_set"))))) {
            xa_air_r2u64_arm_sels(iv, al_wrap((i + 1)), n, cv, stv, mode, true, hc_m, acc)
        } else {
            sym("bad")
        }
    }
}

/// Slow-arm boolean: dst of `(l.ne (l.val.bits r) (i 7))` over a generic-compare result `r`, else nil.
// local
fn xa_air_r2u64_slow_bool(iv: Vec<Val>, i: i64, n: i64, r: Val, b: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
        let as_ = xa_air_inst_args(ins);
        let ds = xa_air_inst_dsts(ins);
        let d0 = (if (pairp(ds) && tail(ds).is_none()) { xa_air_v_dst_name(head(ds)) } else { None });
        if ((!d0.is_none()) &&
            r.is_none() &&
            (op == "call.rt") &&
            pairp(as_) &&
            al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) &&
            (!xa_air_r2u64_gen_cmp_op(xa_air_v_op_arg1(head(as_)).to_string()).is_none())) {
            xa_air_r2u64_slow_bool(iv, al_wrap((i + 1)), n, d0, b)
        } else if ((!d0.is_none()) &&
            b.is_none() &&
            (op == "l.val.bits") &&
            pairp(as_) &&
            al_truthy(&(xa_air_r2u64_isv(head(as_), r)))) {
            xa_air_r2u64_slow_bool(iv, al_wrap((i + 1)), n, r, d0)
        } else if ((!d0.is_none()) &&
            (op == "l.ne") &&
            (xa_list_len(as_) == 2) &&
            al_truthy(&(xa_air_r2u64_isv(nth(0, as_), b))) &&
            (nth(1, as_) == vec![sym("imm-i"), 7])) {
            d0
        } else {
            xa_air_r2u64_slow_bool(iv, al_wrap((i + 1)), n, r, b)
        }
    }
}

/// `(list dst vec idx)` of the first `rt_fbip_i64_vec_set` / `rt_b_i64_vec_set` call in `iv`, else nil.
// local
fn xa_air_r2u64_vset_call(iv: Vec<Val>, i: i64, n: i64) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(iv, i);
        let as_ = xa_air_inst_args(ins);
        let ds = xa_air_inst_dsts(ins);
        if ((xa_air_opt_licm_opstr(xa_air_inst_op(ins)) == "call.rt") &&
            pairp(ds) &&
            tail(ds).is_none() &&
            (xa_list_len(as_) == 4) &&
            al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var")) &&
            al_truthy(&({
                let rn = xa_air_v_op_arg1(head(as_)).to_string();
                ((rn == "rt_fbip_i64_vec_set") || (rn == "rt_b_i64_vec_set"))
            }))) {
            vec![xa_air_v_dst_name(head(ds)), xa_air_v_op_arg1(nth(1, as_)), xa_air_v_op_arg1(nth(2, as_))]
        } else {
            xa_air_r2u64_vset_call(iv, al_wrap((i + 1)), n)
        }
    }
}

/// Pairs fast/slow selects position-wise (equal canonical arms) into `sp` (fast dst -> slow dst), or nil.
// local
fn xa_air_r2u64_pair_sels(fs: Val, ss: Val, sp: Val) -> Val {
    if (fs.is_none() && ss.is_none()) {
        sp
    } else if (fs.is_none() || ss.is_none()) {
        None
    } else if ((nth(1, head(fs)) == nth(1, head(ss))) && (nth(2, head(fs)) == nth(2, head(ss)))) {
        xa_air_r2u64_pair_sels(tail(fs), tail(ss), map_put(sp, nth(0, head(fs)), nth(0, head(ss))))
    } else {
        None
    }
}

/// Operand equality across arms: canonical equality, the arm conditions, paired selects, or vec-set result vs vector.
// local
fn xa_air_r2u64_op_eq(f: Val, s: Val, fc: Val, sc: Val, sp: Val, vs: Val) -> Val {
    let fv = (if al_eq(xa_air_v_op_tag(f), sym("var")) { xa_air_v_op_arg1(f) } else { None });
    let sv = (if al_eq(xa_air_v_op_tag(s), sym("var")) { xa_air_v_op_arg1(s) } else { None });
    (
        (f == s) ||
        (
            (!fv.is_none()) &&
            (
                (!sv.is_none()) &&
                (
                    ((!fc.is_none()) && ((fv == fc) && (sv == sc))) ||
                    (
                        (sp.contains_key(fv) && (sp.get(fv) == sv)) ||
                        ((!vs.is_none()) && ((sv == head(vs)) && (fv == nth(1, vs))))
                    )
                )
            )
        )
    )
}

/// Edge args equal across arms; a slow `(i 0)` may feed a `pwf_` writable-flag param (a conservative flag).
// local
fn xa_air_r2u64_eargs_eq(fa: Val, sa: Val, ps: Val, fc: Val, sc: Val, sp: Val, vs: Val, hc_m: Val) -> Val {
    if (fa.is_none() && sa.is_none()) {
        true
    } else if (fa.is_none() || sa.is_none()) {
        None
    } else if (al_truthy(&(xa_air_r2u64_op_eq(xa_air_r2u64_cq(head(fa), hc_m), xa_air_r2u64_cq(head(sa), hc_m), fc, sc, sp, vs))) ||
        ((head(sa) == vec![sym("imm-i"), 0]) &&
            pairp(ps) &&
            al_truthy(&({
                let pn = xa_air_v_param_name(head(ps)).to_string();
                (
                    (pn.len() > 4) &&
                    ((&pn[0..4] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "pwf_")
                )
            })))) {
        xa_air_r2u64_eargs_eq(tail(fa), tail(sa), (if pairp(ps) { tail(ps) } else { None }), fc, sc, sp, vs, hc_m)
    } else {
        None
    }
}

/// Terminator operands equal across arms (same targets; see `xa-air-r2u64-eargs-eq` / `xa-air-r2u64-op-eq`).
// local
fn xa_air_r2u64_tm_eq(fo: Val, so: Val, fc: Val, sc: Val, sp: Val, vs: Val, hc_m: Val, blkidx: Val, blocks: Vec<Val>) -> Val {
    if (fo.is_none() && so.is_none()) {
        true
    } else if (fo.is_none() || so.is_none()) {
        None
    } else if al_eq(xa_air_v_op_tag(head(fo)), sym("blk-ref")) {
        let tb = blkidx.get(xa_air_v_op_arg1(head(fo)).to_string());
        if (!tb.is_none()) {
            if al_eq(xa_air_v_op_tag(head(so)), sym("blk-ref")) {
                if (xa_air_v_op_arg1(head(fo)).to_string() == xa_air_v_op_arg1(head(so)).to_string()) {
                    if al_truthy(&(xa_air_r2u64_eargs_eq(xa_air_v_op_arg2(head(fo)), xa_air_v_op_arg2(head(so)), xa_air_blk_params(al_vec_ref(blocks, tb)), fc, sc, sp, vs, hc_m))) {
                        xa_air_r2u64_tm_eq(tail(fo), tail(so), fc, sc, sp, vs, hc_m, blkidx, blocks)
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    } else if al_truthy(&(xa_air_r2u64_op_eq(xa_air_r2u64_cq(head(fo), hc_m), xa_air_r2u64_cq(head(so), hc_m), fc, sc, sp, vs))) {
        xa_air_r2u64_tm_eq(tail(fo), tail(so), fc, sc, sp, vs, hc_m, blkidx, blocks)
    } else {
        None
    }
}

/// True when guard arms `fb` (fast compare `fc` / store of `stv`) and `sb` (runtime slow path) reach the same
/// continuation once the compare/store is exact, so the guard may fold to `jump fb` (path-specialized arms keep guard).
// local
fn xa_air_r2u64_arms_eq_p(blocks: Vec<Val>, blkidx: Val, fb: i64, sb: i64, fc: Val, stv: Val, def_m: Val, vb_m: Val, hc_m: Val) -> Val {
    let fbk = al_vec_ref(blocks, fb);
    let sbk = al_vec_ref(blocks, sb);
    let fiv = xa_air_blk_insts(fbk);
    let siv = xa_air_blk_insts(sbk);
    let sc = xa_air_r2u64_slow_bool(siv, 0, siv.len(), None, None);
    let vs = (if stv.is_none() { None } else { xa_air_r2u64_vset_call(siv, 0, siv.len()) });
    let fm = (if stv.is_none() { 0 } else { 2 });
    let sm = (if stv.is_none() { 1 } else { 3 });
    let fs = xa_air_r2u64_arm_sels(fiv, 0, fiv.len(), fc, stv, fm, None, hc_m, None);
    let ss = xa_air_r2u64_arm_sels(siv, 0, siv.len(), sc, None, sm, None, hc_m, None);
    let ft = xa_air_blk_term(fbk);
    let st = xa_air_blk_term(sbk);
    let sp = if (al_eq(fs, sym("bad")) || al_eq(ss, sym("bad"))) {
        None
    } else {
        xa_air_r2u64_pair_sels(fs, ss, HashMap::new())
    };
    if (!sp.is_none()) {
        if (!ft.is_none()) {
            if (!st.is_none()) {
                if (xa_air_term_op(ft).to_string() == xa_air_term_op(st).to_string()) {
                    if (fc.is_none() || (!sc.is_none())) {
                        if al_truthy(&(if stv.is_none() {
                                true
                            } else {
                                if (!vs.is_none()) {
                                    xa_air_r2u64_store_match_p(fiv, 0, fiv.len(), stv, nth(1, vs), nth(2, vs), def_m, vb_m, hc_m)
                                } else {
                                    None
                                }
                            })) {
                            xa_air_r2u64_tm_eq(xa_air_term_args(ft), xa_air_term_args(st), fc, sc, sp, vs, hc_m, blkidx, blocks)
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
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

/// Guard blocks whose arms are equivalent: `b -> fb name` over `m` entries (`iset` 1 = vec-set entries).
pub fn xa_air_r2u64_eqb(ks: Val, m: Val, iset: i64, blocks: Vec<Val>, blkidx: Val, def_m: Val, vb_m: Val, hc_m: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let e = m.get(head(ks));
        let bo = (if (iset == 1) { 2 } else { 9 });
        let b = nth(bo, e);
        let fb = nth(al_wrap((bo + 1)), e);
        let sb = nth(al_wrap((bo + 2)), e);
        let ok = xa_air_r2u64_arms_eq_p(blocks, blkidx, fb, sb, (if (iset == 1) { None } else { nth(6, e) }), (if (iset == 1) { nth(1, e) } else { None }), def_m, vb_m, hc_m);
        xa_air_r2u64_eqb(tail(ks), m, iset, blocks, blkidx, def_m, vb_m, hc_m, if al_truthy(&(ok)) {
            map_put(acc, b, (xa_air_blk_name(al_vec_ref(blocks, fb))).to_string())
        } else {
            acc
        })
    }
}

/// True when generic-compare operand `v` is a raw web member or a proven fixnum.
// local
fn xa_air_r2u64_fxop_p(v: Val, rmap: Val, valtbl: Val, hc_m: Val) -> Val {
    if (!v.is_none()) {
        if (!pairp(v)) {
            if rmap.contains_key(v) {
                true
            } else {
                xa_air_r2u64_val_fix_p(vec![sym("var"), v], valtbl, hc_m)
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Counts `(var x)` operand uses in `ops` (edge args and switch arms included) into `m`.
pub fn xa_air_r2u64_ucnt_ops(ops: Val, m: Val) -> Val {
    if ops.is_none() {
        m
    } else {
        let op = head(ops);
        let tg = xa_air_v_op_tag(op);
        if al_eq(tg, sym("var")) {
            let vn = xa_air_v_op_arg1(op);
            let c = m.get(vn);
            xa_air_r2u64_ucnt_ops(tail(ops), map_put(m, vn, (if c.is_none() { 1 } else { al_wrap((c + 1)) })))
        } else if al_eq(tg, sym("blk-ref")) {
            xa_air_r2u64_ucnt_ops(xa_append_fast(nth(2, op), tail(ops)), m)
        } else if al_eq(tg, sym("sw-arm")) {
            xa_air_r2u64_ucnt_ops(cons(nth(2, op), tail(ops)), m)
        } else {
            xa_air_r2u64_ucnt_ops(tail(ops), m)
        }
    }
}

/// Operand use counts over all instructions and terminators of `blocks[b..nb)`.
pub fn xa_air_r2u64_ucnt_blks(blocks: Vec<Val>, b: i64, nb: i64, i: i64, m: Val) -> Val {
    if (b >= nb) {
        m
    } else if (i >= (xa_air_blk_insts(al_vec_ref(blocks, b))).len()) {
        let tm = xa_air_blk_term(al_vec_ref(blocks, b));
        xa_air_r2u64_ucnt_blks(blocks, al_wrap((b + 1)), nb, 0, (if tm.is_none() { m } else { xa_air_r2u64_ucnt_ops(xa_air_term_args(tm), m) }))
    } else {
        xa_air_r2u64_ucnt_blks(blocks, b, nb, al_wrap((i + 1)), xa_air_r2u64_ucnt_ops(xa_air_inst_args(al_vec_ref(xa_air_blk_insts(al_vec_ref(blocks, b)), i)), m))
    }
}

/// Equivalent-arm generic-compare sites per guard `eqv`.
pub fn xa_air_r2u64_gvc(ks: Val, gc_m: Val, eqb: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let e = nth(0, gc_m.get(head(ks)));
        let c = acc.get(e);
        xa_air_r2u64_gvc(tail(ks), gc_m, eqb, if eqb.contains_key(head(ks)) {
            map_put(acc, e, (if c.is_none() { 1 } else { al_wrap((c + 1)) }))
        } else {
            acc
        })
    }
}

/// Guard plan over equivalent-arm compare guards: fold (`jf`: `b -> fb name`) when both operands are exact; else drop
/// the exact operand's tag from a two-var guard (`go`: orv -> kept bits var) when its chain feeds only such branches.
pub fn xa_air_r2u64_gplan(ks: Val, gc_m: Val, eqb: Val, rmap: Val, valtbl: Val, hc_m: Val, def_m: Val, ucnt: Val, vc: Val, jf: Val, go: Val) -> Val {
    if ks.is_none() {
        cons(jf, go)
    } else {
        let b = head(ks);
        let e = gc_m.get(b);
        let eqv = nth(0, e);
        let orv = nth(1, e);
        let f0 = xa_air_r2u64_fxop_p(nth(4, e), rmap, valtbl, hc_m);
        let f1 = (if (nth(3, e)).is_none() { true } else { xa_air_r2u64_fxop_p(nth(5, e), rmap, valtbl, hc_m) });
        let andv = xa_air_r2u64_def_bin(def_m, eqv, "l.eq", vec![sym("imm-i"), 0]);
        let solo = (
            (!andv.is_none()) &&
            (
                (!orv.is_none()) &&
                ((ucnt.get(eqv) == vc.get(eqv)) && ((ucnt.get(andv) == 1) && (ucnt.get(orv) == 1)))
            )
        );
        xa_air_r2u64_gplan(tail(ks), gc_m, eqb, rmap, valtbl, hc_m, def_m, ucnt, vc, if (eqb.contains_key(b) && al_truthy(&(f0)) && al_truthy(&(f1))) {
            map_put(jf, b, eqb.get(b))
        } else {
            jf
        }, (if ((!eqb.contains_key(b)) || (al_truthy(&(f0)) && al_truthy(&(f1))) || (!al_truthy(&(solo)))) { go } else { (if rmap.contains_key(nth(4, e)) { map_put(go, orv, nth(3, e)) } else { (if rmap.contains_key(nth(5, e)) { map_put(go, orv, nth(2, e)) } else { go }) }) }))
    }
}

