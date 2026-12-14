// [Alien pure view (rust) | 100 fns, 0 structs | 0 effectful]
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

/// Write tagged nil into RA-scheduled dead GC slots before arena exit so stale arena pointers are not evacuated.
pub fn xa_be_x64_emit_scrub_list(locs: Val, fr: Val, st: Val) -> Val {
    if locs.is_none() {
        st
    } else {
        let xloc = xa_be_x64_resolve_loc(head(locs), fr);
        xa_be_x64_emit_scrub_list(tail(locs), fr, xa_be_x64_store_const_xloc(xloc, vec![sym("imm-nil")], None, None, st))
    }
}

/// Look up the list of GC locations to scrub at a given arena-exit instruction position.
pub fn xa_be_x64_find_scrub_locs(ae_pos: Val, plan: Val) -> Val {
    if plan.is_none() {
        None
    } else if (nth(0, head(plan)) == ae_pos) {
        nth(1, head(plan))
    } else {
        xa_be_x64_find_scrub_locs(ae_pos, tail(plan))
    }
}

/// Mark every GC slot index whose interval spans linear position `t-pos` into `live-m`.
// local
fn xa_be_x64_live_gc_at_ivs(ivs: Val, t_pos: Val, loc_map: Val, live_m: Val) -> Val {
    if ivs.is_none() {
        live_m
    } else {
        let iv = head(ivs);
        let s = iv[2];
        let e = iv[3];
        if ((s <= t_pos) && (e >= t_pos)) {
            let loc = loc_map.get(iv[0]);
            if al_truthy(&(xa_air_ra_gc_slot_p(loc))) {
                xa_be_x64_live_gc_at_ivs(tail(ivs), t_pos, loc_map, map_put(live_m, nth(1, loc), true))
            } else {
                xa_be_x64_live_gc_at_ivs(tail(ivs), t_pos, loc_map, live_m)
            }
        } else {
            xa_be_x64_live_gc_at_ivs(tail(ivs), t_pos, loc_map, live_m)
        }
    }
}

/// Mark every GC slot index assigned to a target block parameter of `dblk` into `live-m`.
// local
fn xa_be_x64_live_gc_bparams(bparams: Val, vmap: Val, loc_map: Val, live_m: Val) -> Val {
    if bparams.is_none() {
        live_m
    } else {
        let vid = xa_air_ra_vmap_get(vmap, xa_air_v_param_name(head(bparams)));
        let loc = (if vid.is_none() { None } else { loc_map.get(vid) });
        if al_truthy(&(xa_air_ra_gc_slot_p(loc))) {
            xa_be_x64_live_gc_bparams(tail(bparams), vmap, loc_map, map_put(live_m, nth(1, loc), true))
        } else {
            xa_be_x64_live_gc_bparams(tail(bparams), vmap, loc_map, live_m)
        }
    }
}

/// Collect dead `(gc-slot k)` locations for `k` in `[k-lo, k-hi)` that were written in the loop (`written-m`) and dead at entry (`live-m`).
// local
fn xa_be_x64_collect_dead_gc(k: Val, k_hi: Val, live_m: Val, written_m: Val, acc: Val) -> Val {
    if (k >= k_hi) {
        reverse(acc)
    } else {
        xa_be_x64_collect_dead_gc(al_wrap((k + 1)), k_hi, live_m, written_m, if (written_m.contains_key(k) && (!live_m.contains_key(k))) {
            cons(vec![sym("gc-slot"), k], acc)
        } else {
            acc
        })
    }
}

/// Return true when any block-reference operand (or switch case arm, resolved through `bjoin-m`) targets `tgt-name`.
// local
fn xa_be_x64_args_hit_blk_p(args: Val, tgt_name: Val, bjoin_m: Val) -> Val {
    if (!pairp(args)) {
        None
    } else {
        let a = head(args);
        let tg = (if (pairp(a) || vecp(a)) { xa_air_v_op_tag(a) } else { None });
        let br0 = (if al_eq(tg, sym("blk-ref")) { a } else { (if (al_eq(tg, sym("sw-arm")) &&
            (pairp(xa_air_v_op_arg2(a)) || vecp(xa_air_v_op_arg2(a))) &&
            al_eq(xa_air_v_op_tag(xa_air_v_op_arg2(a)), sym("blk-ref"))) { xa_air_v_op_arg2(a) } else { None }) });
        let br1 = if (br0.is_none() || bjoin_m.is_none()) {
            br0
        } else {
            xa_be_x64_resolve_bref(br0, bjoin_m, 6)
        };
        if ((!br1.is_none()) && (xa_air_v_op_arg1(br1) == tgt_name)) {
            true
        } else {
            xa_be_x64_args_hit_blk_p(tail(args), tgt_name, bjoin_m)
        }
    }
}

/// Find the maximum linear end position among backedge source blocks (`start >= t-pos`) branching to `tgt-name`.
// local
fn xa_be_x64_loop_max_end(blks: Val, idx: Val, nblks: Val, tgt_name: Val, t_pos: Val, blk_spans: Val, bjoin_m: Val, best: Val) -> Val {
    if (idx >= nblks) {
        best
    } else {
        let blk = xa_air_v_blk_at(blks, idx);
        let sp = blk_spans.get(idx);
        let tm = xa_air_blk_term(blk);
        let best1 = if (pairp(sp) &&
                (!tm.is_none()) &&
                (head(sp) >= t_pos) &&
                (tail(sp) > best) &&
                al_truthy(&(xa_be_x64_args_hit_blk_p(xa_air_term_args(tm), tgt_name, bjoin_m)))) {
            tail(sp)
        } else {
            best
        };
        xa_be_x64_loop_max_end(blks, al_wrap((idx + 1)), nblks, tgt_name, t_pos, blk_spans, bjoin_m, best1)
    }
}

/// Return true when any GC safepoint position in `sps` falls within `[lo, hi)`.
// local
fn xa_be_x64_has_sp_in_range_p(sps: Val, lo: Val, hi: Val) -> Val {
    if (!pairp(sps)) {
        None
    } else if (head(sps) >= hi) {
        None
    } else if (head(sps) >= lo) {
        true
    } else {
        xa_be_x64_has_sp_in_range_p(tail(sps), lo, hi)
    }
}

/// Return true when `valtbl` proves vreg `nm` can only hold a non-pointer immediate (`fix`, `bool`, or `nil`).
// local
fn xa_be_x64_val_imm_p(nm: Val, valtbl: Val) -> Val {
    let ent = xa_air_v_val_entry(nm, valtbl);
    if ent.is_none() {
        None
    } else {
        let fs = nth(2, ent);
        al_or(
            xa_air_v_has_fact_p(fs, "fix"),
            || al_or(xa_air_v_has_fact_p(fs, "bool"), || xa_air_v_has_fact_p(fs, "nil"))
        )
    }
}

/// Return true when runtime helper `rtn` always returns a boxed non-pointer immediate `val` (fixnum, bool, or nil).
// local
fn xa_be_x64_rt_imm_ret_p(rtn: Val) -> Val {
    (
        (rtn == "rt_b_bytes_scan_atom") ||
        (
            (rtn == "rt_b_bytes_skip_ws") ||
            (
                (rtn == "rt_b_bytes_find_byte") ||
                (
                    (rtn == "rt_b_bytes_find_byte_in") ||
                    ((rtn == "rt_b_bytes_find_html_special") || ((rtn == "rt_b_equal") || (rtn == "rt_b_len")))
                )
            )
        )
    )
}

/// Return true when AIR-L instruction `ins` unconditionally produces a boxed non-pointer immediate `val` (61-bit fixnum/bool/nil).
// local
fn xa_be_x64_inst_imm_val_p(ins: Val) -> Val {
    let op = xa_air_inst_op(ins).to_string();
    let args = xa_air_inst_args(ins);
    if (op == "l.fix.word") {
        true
    } else if (op == "h.const") {
        if pairp(args) {
            {
                let tg = xa_air_v_op_tag(head(args));
                if al_eq(tg, sym("imm-bool")) {
                    true
                } else {
                    if al_eq(tg, sym("imm-nil")) {
                        true
                    } else {
                        if al_eq(tg, sym("imm-i")) {
                            {
                                let k = xa_air_v_op_arg1(head(args));
                                (if numberp(k) { (if (!f64p(k)) { xa_be_x64_fixnum_fits(k) } else { None }) } else { None })
                            }
                        } else {
                            None
                        }
                    }
                }
            }
        } else {
            None
        }
    } else if (op == "call.rt") {
        if pairp(args) {
            if al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) {
                xa_be_x64_rt_imm_ret_p(xa_air_v_op_arg1(head(args)).to_string())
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

/// Seed `name -> t` for single-dst `val` instructions in `insts[i..n)` guaranteed to produce an immediate `val`.
// local
fn xa_be_x64_imm_seed_insts(insts: Val, i: i64, n: i64, nm_m: Val) -> Val {
    if (i >= n) {
        nm_m
    } else {
        let ins = al_vec_ref(insts, i);
        let ds = xa_air_inst_dsts(ins);
        let m1 = if (pairp(ds) &&
                tail(ds).is_none() &&
                (xa_air_v_param_type(head(ds)).to_string() == "val") &&
                al_truthy(&(xa_be_x64_inst_imm_val_p(ins)))) {
            map_put(nm_m, xa_air_v_dst_name(head(ds)), true)
        } else {
            nm_m
        };
        xa_be_x64_imm_seed_insts(insts, al_wrap((i + 1)), n, m1)
    }
}

/// Seed `name -> t` from instruction producers across `blks[b..nb)`.
// local
fn xa_be_x64_imm_seed_blks(blks: Val, b: i64, nb: i64, nm_m: Val) -> Val {
    if (b >= nb) {
        nm_m
    } else {
        let is = xa_air_blk_insts(xa_air_v_blk_at(blks, b));
        xa_be_x64_imm_seed_blks(blks, al_wrap((b + 1)), nb, xa_be_x64_imm_seed_insts(is, 0, is.len(), nm_m))
    }
}

/// Return true when operand `op` is a known non-pointer immediate `val` (61-bit fixnum, bool, nil, or in `nm-m`).
pub fn xa_be_x64_imm_op_p(op: Val, nm_m: Val) -> Val {
    let tg = xa_air_v_op_tag(op);
    if al_eq(tg, sym("var")) {
        nm_m.contains_key(xa_air_v_op_arg1(op))
    } else if (al_eq(tg, sym("imm-bool")) || al_eq(tg, sym("imm-nil"))) {
        true
    } else if al_eq(tg, sym("imm-i")) {
        let k = xa_air_v_op_arg1(op);
        (if numberp(k) { (if (!f64p(k)) { xa_be_x64_fixnum_fits(k) } else { None }) } else { None })
    } else {
        None
    }
}

/// Record incoming edge operands of `bref` against block `blk`'s params: mark `bad-m` for any non-immediate arg and `seen-m` for seen params.
// local
fn xa_be_x64_imm_edge_ps(ps: Val, ops: Val, nm_m: Val, seen_m: Val, bad_m: Val) -> Val {
    if (ps.is_none() || ops.is_none()) {
        cons(seen_m, bad_m)
    } else {
        let pnm = xa_air_v_param_name(head(ps));
        let ok = xa_be_x64_imm_op_p(head(ops), nm_m);
        xa_be_x64_imm_edge_ps(tail(ps), tail(ops), nm_m, map_put(seen_m, pnm, true), (if al_truthy(&(ok)) { bad_m } else { map_put(bad_m, pnm, true) }))
    }
}

/// Scan terminator args `targs` for block references and update `(seen-m . bad-m)`.
// local
fn xa_be_x64_imm_targs(targs: Val, blks: Val, blkidx: Val, nm_m: Val, seen_m: Val, bad_m: Val) -> Val {
    if (!pairp(targs)) {
        cons(seen_m, bad_m)
    } else {
        let a = head(targs);
        let tg = (if (pairp(a) || vecp(a)) { xa_air_v_op_tag(a) } else { None });
        let br = (if al_eq(tg, sym("blk-ref")) { a } else { (if ((al_eq(tg, sym("sw-arm")) || al_eq(tg, sym("case"))) &&
            (pairp(xa_air_v_op_arg2(a)) || vecp(xa_air_v_op_arg2(a))) &&
            al_eq(xa_air_v_op_tag(xa_air_v_op_arg2(a)), sym("blk-ref"))) { xa_air_v_op_arg2(a) } else { None }) });
        let sb = if br.is_none() {
            cons(seen_m, bad_m)
        } else {
            {
                let bid = blkidx.get(xa_air_v_op_arg1(br));
                if bid.is_none() {
                    cons(seen_m, bad_m)
                } else {
                    xa_be_x64_imm_edge_ps(xa_air_blk_params(xa_air_v_blk_at(blks, bid)), xa_air_v_op_arg2(br), nm_m, seen_m, bad_m)
                }
            }
        };
        xa_be_x64_imm_targs(tail(targs), blks, blkidx, nm_m, head(sb), tail(sb))
    }
}

/// Scan all terminators in `blks[b..nb)` to build `(seen-m . bad-m)` for block-param immediate propagation.
// local
fn xa_be_x64_imm_scan_edges(blks: Val, b: i64, nb: i64, blkidx: Val, nm_m: Val, seen_m: Val, bad_m: Val) -> Val {
    if (b >= nb) {
        cons(seen_m, bad_m)
    } else {
        let tm = xa_air_blk_term(xa_air_v_blk_at(blks, b));
        let sb = if tm.is_none() {
            cons(seen_m, bad_m)
        } else {
            xa_be_x64_imm_targs(xa_air_term_args(tm), blks, blkidx, nm_m, seen_m, bad_m)
        };
        xa_be_x64_imm_scan_edges(blks, al_wrap((b + 1)), nb, blkidx, nm_m, head(sb), tail(sb))
    }
}

/// Promote `val` block params in `ps` that have >=1 incoming edge (`seen-m`) and zero non-imm edges (`bad-m`) into `nm-m`.
// local
fn xa_be_x64_imm_prom_ps(ps: Val, seen_m: Val, bad_m: Val, nm_m: Val, chg: Val) -> Val {
    if ps.is_none() {
        cons(nm_m, chg)
    } else {
        let p = head(ps);
        let pnm = xa_air_v_param_name(p);
        let add = (
            (xa_air_v_param_type(p).to_string() == "val") &&
            ((!nm_m.contains_key(pnm)) && (seen_m.contains_key(pnm) && (!bad_m.contains_key(pnm))))
        );
        xa_be_x64_imm_prom_ps(tail(ps), seen_m, bad_m, (if al_truthy(&(add)) { map_put(nm_m, pnm, true) } else { nm_m }), (if al_truthy(&(chg)) { chg } else { add }))
    }
}

/// Promote eligible non-entry non-handler block params across `blks[b..nb)`.
// local
fn xa_be_x64_imm_prom_blks(blks: Val, b: i64, nb: i64, seen_m: Val, bad_m: Val, nm_m: Val, chg: Val) -> Val {
    if (b >= nb) {
        cons(nm_m, chg)
    } else {
        let blk = xa_air_v_blk_at(blks, b);
        let r = if ((b == 0) || al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")))) {
            cons(nm_m, chg)
        } else {
            xa_be_x64_imm_prom_ps(xa_air_blk_params(blk), seen_m, bad_m, nm_m, chg)
        };
        xa_be_x64_imm_prom_blks(blks, al_wrap((b + 1)), nb, seen_m, bad_m, head(r), tail(r))
    }
}

/// Bounded fixpoint propagating non-pointer immediate `val` proofs into merge block parameters.
// local
fn xa_be_x64_imm_prop_loop(blks: Val, nb: i64, blkidx: Val, nm_m: Val, fuel: i64) -> Val {
    if (fuel <= 0) {
        nm_m
    } else {
        let sb = xa_be_x64_imm_scan_edges(blks, 0, nb, blkidx, nm_m, HashMap::new(), HashMap::new());
        let pr = xa_be_x64_imm_prom_blks(blks, 1, nb, head(sb), tail(sb), nm_m, None);
        if al_truthy(&(tail(pr))) {
            xa_be_x64_imm_prop_loop(blks, nb, blkidx, head(pr), al_wrap((fuel - 1)))
        } else {
            head(pr)
        }
    }
}

/// Seed `name -> t` from `valtbl` facts across `ks`.
// local
fn xa_be_x64_imm_seed_vt(ks: Val, valtbl: Val, nm_m: Val) -> Val {
    if ks.is_none() {
        nm_m
    } else {
        let nm = head(ks);
        xa_be_x64_imm_seed_vt(tail(ks), valtbl, (if al_truthy(&(xa_be_x64_val_imm_p(nm, valtbl))) { map_put(nm_m, nm, true) } else { nm_m }))
    }
}

/// Mark any `vid` that has at least one coalesced SSA name in `ks` NOT proven immediate (`nm-m`) into `bad-v`.
// local
fn xa_be_x64_imm_bad_vids(ks: Val, nm_m: Val, vmap: Val, bad_v: Val) -> Val {
    if ks.is_none() {
        bad_v
    } else {
        let nm = head(ks);
        let b1 = if nm_m.contains_key(nm) {
            bad_v
        } else {
            {
                let vid = xa_air_ra_vmap_get(vmap, nm);
                if vid.is_none() {
                    bad_v
                } else {
                    map_put(bad_v, vid, true)
                }
            }
        };
        xa_be_x64_imm_bad_vids(tail(ks), nm_m, vmap, b1)
    }
}

/// Convert `name -> t` map `nm-m` into `vid -> t` via `vmap`, excluding any `vid` in `bad-v` (coalesced with a non-imm name).
// local
fn xa_be_x64_imm_to_vids(ks: Val, vmap: Val, bad_v: Val, m: Val) -> Val {
    if ks.is_none() {
        m
    } else {
        let vid = xa_air_ra_vmap_get(vmap, head(ks));
        xa_be_x64_imm_to_vids(tail(ks), vmap, bad_v, (if (vid.is_none() || bad_v.contains_key(vid)) { m } else { map_put(m, vid, true) }))
    }
}

/// Build `vid -> t` for all `val` vregs in `air-fn` where EVERY SSA name mapped to `vid` is a proven immediate (`fix`/`bool`/`nil`).
// local
fn xa_be_x64_imm_vid_map(air_fn: Val, vmap: Val) -> Val {
    let valtbl = xa_air_fn_valtbl(air_fn);
    let valord = xa_air_fn_valord(air_fn);
    let blks = xa_air_fn_blocks(air_fn);
    let nb = xa_air_v_nblks(blks);
    let m0 = xa_be_x64_imm_seed_vt(valord, valtbl, HashMap::new());
    let m1 = xa_be_x64_imm_seed_blks(blks, 0, nb, m0);
    let m2 = xa_be_x64_imm_prop_loop(blks, nb, xa_air_fn_blkidx(air_fn), m1, 4);
    let bad0 = xa_be_x64_imm_bad_vids(valord, m2, vmap, HashMap::new());
    let bad1 = xa_be_x64_imm_bad_vids(map_keys(valtbl), m2, vmap, bad0);
    let bad2 = xa_be_x64_imm_bad_vids(map_keys(vmap), m2, vmap, bad1);
    xa_be_x64_imm_to_vids(map_keys(m2), vmap, bad2, HashMap::new())
}

/// Mark every physical `(gc-slot k)` that is assigned ANY interval across the entire function not proven immediate in `imm-m`.
/// A slot absent from `nonimm-slot-m` is initialized to `nil` at entry and can only ever receive immediate values anywhere in the function.
// local
fn xa_be_x64_nonimm_gc_slots(ivs: Val, loc_map: Val, imm_m: Val, nonimm_m: Val) -> Val {
    if ivs.is_none() {
        nonimm_m
    } else {
        let vid = head(ivs)[0];
        let loc = loc_map.get(vid);
        let m1 = if (al_truthy(&(xa_air_ra_gc_slot_p(loc))) && (!imm_m.contains_key(vid))) {
            map_put(nonimm_m, nth(1, loc), true)
        } else {
            nonimm_m
        };
        xa_be_x64_nonimm_gc_slots(tail(ivs), loc_map, imm_m, m1)
    }
}

/// Mark every physical `(gc-slot k)` written inside `(lo, hi]` that may ever hold a heap pointer (`nonimm-slot-m`) into `wr-m`.
// local
fn xa_be_x64_written_gc_in_loop(ivs: Val, lo: Val, hi: Val, loc_map: Val, nonimm_slot_m: Val, wr_m: Val) -> Val {
    if ivs.is_none() {
        wr_m
    } else {
        let iv = head(ivs);
        let vid = iv[0];
        let s = iv[2];
        if ((s > lo) && (s <= hi)) {
            let loc = loc_map.get(vid);
            if (al_truthy(&(xa_air_ra_gc_slot_p(loc))) && nonimm_slot_m.contains_key(nth(1, loc))) {
                xa_be_x64_written_gc_in_loop(tail(ivs), lo, hi, loc_map, nonimm_slot_m, map_put(wr_m, nth(1, loc), true))
            } else {
                xa_be_x64_written_gc_in_loop(tail(ivs), lo, hi, loc_map, nonimm_slot_m, wr_m)
            }
        } else {
            xa_be_x64_written_gc_in_loop(tail(ivs), lo, hi, loc_map, nonimm_slot_m, wr_m)
        }
    }
}

/// Return dead `(gc-slot k)` locations (excluding callee-saved root slots) to scrub on an edge into a `"loop-header"` block,
/// ONLY when full RA ran (`mode != 'fast`) and `[t-pos, loop-end)` has a GC safepoint and writes to a GC slot that may hold a heap pointer.
pub fn xa_be_x64_backedge_scrub_locs(bref: Val, air_fn: Val, ctx: Val) -> Val {
    let fr = al_at(ctx, 4);
    let ra_res = al_at(ctx, 5);
    let n_gc = xa_be_x64_fr_n_gc_ra(fr);
    let k_roots = xa_list_len(xa_be_x64_fr_saved_roots(fr));
    if ((!al_truthy(&(xa_be_x64_fr_counted_p(fr)))) ||
        (n_gc <= k_roots) ||
        al_eq(xa_air_ra_res_mode(ra_res), sym("fast"))) {
        None
    } else {
        let tgt_name = xa_air_v_op_arg1(bref);
        let dst_bid = (al_at(ctx, 7)).get(tgt_name);
        let blks = xa_air_fn_blocks(air_fn);
        let dblk = xa_air_v_blk_at(blks, dst_bid);
        let battrs = xa_air_blk_attrs(dblk);
        if (!(pairp(battrs) && al_truthy(&(xa_air_v_has_attr_p(battrs, "loop-header"))))) {
            None
        } else {
            let ivinfo = xa_air_ra_res_ivinfo(ra_res);
            let blk_spans = (if ivinfo.is_none() { None } else { xa_air_ra_ivinfo_blk_spans(ivinfo) });
            let sp = (if blk_spans.is_none() { None } else { blk_spans.get(dst_bid) });
            if sp.is_none() {
                None
            } else {
                let t_pos = head(sp);
                let bjoin_m = (if (ctx.len() > 9) { al_at(ctx, 9) } else { None });
                let loop_end = xa_be_x64_loop_max_end(blks, 0, xa_air_v_nblks(blks), tgt_name, t_pos, blk_spans, bjoin_m, tail(sp));
                if (!(al_truthy(&(xa_be_x64_has_sp_in_range_p(xa_air_ra_ivinfo_safepoints(ivinfo), t_pos, loop_end))) ||
                    al_truthy(&(xa_be_x64_has_sp_in_range_p(xa_air_ra_ivinfo_csps(ivinfo), t_pos, loop_end))))) {
                    None
                } else {
                    let ivs = xa_air_ra_ivinfo_ivs(ivinfo);
                    let loc_map = al_at(ctx, 2);
                    let imm_m = xa_be_x64_imm_vid_map(air_fn, al_at(ctx, 3));
                    let nonimm_m = xa_be_x64_nonimm_gc_slots(ivs, loc_map, imm_m, HashMap::new());
                    let wr_m = xa_be_x64_written_gc_in_loop(ivs, t_pos, loop_end, loc_map, nonimm_m, HashMap::new());
                    if (wr_m.len() == 0) {
                        None
                    } else {
                        let live0 = xa_be_x64_live_gc_at_ivs(ivs, t_pos, loc_map, HashMap::new());
                        let live1 = xa_be_x64_live_gc_bparams(xa_air_blk_params(dblk), al_at(ctx, 3), loc_map, live0);
                        xa_be_x64_collect_dead_gc(k_roots, n_gc, live1, wr_m, None)
                    }
                }
            }
        }
    }
}

/// Copy evacuated multi-value results out of GC staging slots into h.arena.exit destinations.
pub fn xa_be_x64_move_stage_to_dsts(dsts: Val, idx: Val, argc: Val, fr: Val, loc_map: Val, vmap: Val, st: Val) -> Val {
    if dsts.is_none() {
        st
    } else {
        let d = head(dsts);
        let xloc = xa_be_x64_vreg_loc(xa_air_v_dst_name(d), loc_map, vmap, fr);
        let st1 = if (idx < argc) {
            xa_be_x64_mov_xloc(xloc, cons(sym("mem"), xa_be_x64_stage_slot_off(fr, idx)), fr, st)
        } else {
            xa_be_x64_store_const_xloc(xloc, vec![sym("imm-nil")], None, None, st)
        };
        xa_be_x64_move_stage_to_dsts(tail(dsts), al_wrap((idx + 1)), argc, fr, loc_map, vmap, st1)
    }
}

/// Lower h.arena.exit: scrub dead arena refs and call rt_arena_exit (single) or stage + rt_arena_exit_mv (multi).
pub fn xa_be_x64_emit_arena_exit(dsts: Val, args: Val, ipos: Val, ra_res: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let nd = xa_list_len(dsts);
    let slocs = xa_be_x64_find_scrub_locs(ipos, xa_air_ra_res_scrub_plan(ra_res));
    if (nd <= 1) {
        let st1 = if pairp(args) {
            xa_be_x64_load_op_gpr(head(args), 7, loc_map, vmap, fr, None, data_map, st)
        } else {
            xa_be_x64_emit(vec![4, 7, 7], st)
        };
        let st2 = xa_be_x64_emit_scrub_list(slocs, fr, st1);
        let st3 = {
            let __th_1 = st2;
            let __th_2 = xa_be_x64_emit(vec![4, 11, 0], __th_1);
            let __th_3 = xa_be_x64_emit(vec![71, 224, 11], __th_2);
            xa_be_x64_emit(vec![9, "rt_arena_exit"], __th_3)
        };
        if (nd == 1) {
            xa_be_x64_store_gpr(xa_be_x64_vreg_loc(xa_air_v_dst_name(head(dsts)), loc_map, vmap, fr), 0, st3)
        } else {
            st3
        }
    } else {
        let argc = xa_list_len(args);
        let __th_1 = st;
        let __th_2 = xa_be_x64_stage_args_loop(
            args,
            0,
            xa_be_x64_fr_stage_start(fr),
            loc_map,
            vmap,
            fr,
            data_map,
            __th_1
        );
        let __th_3 = xa_be_x64_emit_scrub_list(slocs, fr, __th_2);
        let __th_4 = xa_be_x64_emit(vec![9, "rt_arena_exit_mv"], __th_3);
        let __th_5 = xa_be_x64_move_stage_to_dsts(dsts, 0, argc, fr, loc_map, vmap, __th_4);
        xa_be_x64_scrub_stage_slots(argc, fr, __th_5)
    }
}

/// Lower h.catch.enter: push a 32-byte catch frame (prev, rbp, rsp, handler-rip) onto the
/// thread-context catch stack (gs:[208]) with overflow trap to rt_err_catch_depth.
pub fn xa_be_x64_emit_catch_enter(args: Val, blk_lbl_map: Val, bmap: Val, st: Val) -> Val {
    let bref = head(args);
    let hbid = bmap.get(xa_air_v_op_arg1(bref));
    let hlbl = xa_be_x64_block_label(blk_lbl_map, hbid);
    let lz_r = xa_be_x64_new_lbl(".Lctz_", st);
    let lzer = head(lz_r);
    let lp_r = xa_be_x64_new_lbl(".Lctp_", tail(lz_r));
    let lpush = head(lp_r);
    let le_r = xa_be_x64_new_lbl(".Lcte_", tail(lp_r));
    let lerr = head(le_r);
    let __th_1 = tail(le_r);
    let __th_2 = xa_be_x64_emit(vec![70, 10, 208], __th_1);
    let __th_3 = xa_be_x64_emit(vec![10, 10, 0], __th_2);
    let __th_4 = xa_be_x64_emit(vec![5, "e", lzer], __th_3);
    let __th_5 = xa_be_x64_emit(vec![14, 11, 10, 32], __th_4);
    let __th_6 = xa_be_x64_emit(vec![70, 0, 0], __th_5);
    let __th_7 = xa_be_x64_emit(vec![11, 0, 63392], __th_6);
    let __th_8 = xa_be_x64_emit(vec![22, 11, 0], __th_7);
    let __th_9 = xa_be_x64_emit(vec![5, "ae", lerr], __th_8);
    let __th_10 = xa_be_x64_emit_cold(vec![0, lerr], __th_9);
    let __th_11 = xa_be_x64_emit_cold(vec![9, "rt_err_catch_depth"], __th_10);
    let __th_12 = xa_be_x64_emit_cold(vec![75], __th_11);
    let __th_13 = xa_be_x64_emit(vec![7, lpush], __th_12);
    let __th_14 = xa_be_x64_emit(vec![0, lzer], __th_13);
    let __th_15 = xa_be_x64_emit(vec![70, 11, 0], __th_14);
    let __th_16 = xa_be_x64_emit(vec![11, 11, 8704], __th_15);
    let __th_17 = xa_be_x64_emit(vec![0, lpush], __th_16);
    let __th_18 = xa_be_x64_emit(vec![3, 11, 0, 10], __th_17);
    let __th_19 = xa_be_x64_emit(vec![3, 11, 8, 5], __th_18);
    let __th_20 = xa_be_x64_emit(vec![3, 11, 16, 4], __th_19);
    let __th_21 = xa_be_x64_emit(vec![15, 0, hlbl], __th_20);
    let __th_22 = xa_be_x64_emit(vec![3, 11, 24, 0], __th_21);
    let __th_23 = xa_be_x64_emit(vec![71, 208, 11], __th_22);
    let __th_24 = xa_be_x64_emit(vec![163, 0, 0], __th_23);
    let __th_25 = xa_be_x64_emit(vec![163, 10, 10], __th_24);
    xa_be_x64_emit(vec![163, 11, 11], __th_25)
}

/// Lower l.clz via `bsr` + `xor 63` with an explicit zero branch returning 64 (baseline x86-64, no LZCNT required).
pub fn xa_be_x64_emit_clz_clean(dst_xloc: Val, op_a: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let dg = xa_be_x64_op_gpr_id(dst_xloc);
    let r_d = (if (dg >= 0) { dg } else { 11 });
    let ag = if al_eq(xa_air_v_op_tag(op_a), sym("var")) {
        xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_a), loc_map, vmap, fr))
    } else {
        -1
    };
    let src_r = (if ((ag >= 0) && (!(ag == r_d))) { ag } else { 11 });
    let lzero_r = xa_be_x64_new_lbl(".Lclz0_", st);
    let lzero = head(lzero_r);
    let ldn_r = xa_be_x64_new_lbl(".Lclzd_", tail(lzero_r));
    let ldn = head(ldn_r);
    let st0 = if (src_r == ag) {
        tail(ldn_r)
    } else {
        xa_be_x64_load_op_gpr(op_a, 11, loc_map, vmap, fr, None, data_map, tail(ldn_r))
    };
    if ((!(r_d == 11)) && (!(src_r == 11))) {
        let __th_1 = st0;
        let __th_2 = xa_be_x64_emit(vec![4, 11, 127], __th_1);
        let __th_3 = xa_be_x64_emit(vec![139, r_d, src_r], __th_2);
        let __th_4 = xa_be_x64_emit(vec![76, "e", r_d, 11], __th_3);
        let __th_5 = xa_be_x64_emit(vec![33, r_d, 63], __th_4);
        xa_be_x64_store_gpr(dst_xloc, r_d, __th_5)
    } else if (!(r_d == 11)) {
        let __th_1 = st0;
        let __th_2 = xa_be_x64_emit(vec![4, r_d, 127], __th_1);
        let __th_3 = xa_be_x64_emit(vec![139, 11, 11], __th_2);
        let __th_4 = xa_be_x64_emit(vec![76, "ne", r_d, 11], __th_3);
        let __th_5 = xa_be_x64_emit(vec![33, r_d, 63], __th_4);
        xa_be_x64_store_gpr(dst_xloc, r_d, __th_5)
    } else {
        let __th_1 = st0;
        let __th_2 = xa_be_x64_emit(vec![28, src_r, src_r], __th_1);
        let __th_3 = xa_be_x64_emit(vec![5, "e", lzero], __th_2);
        let __th_4 = xa_be_x64_emit(vec![139, r_d, src_r], __th_3);
        let __th_5 = xa_be_x64_emit(vec![33, r_d, 63], __th_4);
        let __th_6 = xa_be_x64_emit(vec![7, ldn], __th_5);
        let __th_7 = xa_be_x64_emit(vec![0, lzero], __th_6);
        let __th_8 = xa_be_x64_emit(vec![4, r_d, 64], __th_7);
        let __th_9 = xa_be_x64_emit(vec![0, ldn], __th_8);
        xa_be_x64_store_gpr(dst_xloc, r_d, __th_9)
    }
}

/// Load an operand into an XMM register, pooling `imm-f` constants and narrowing to f32 via cvtsd2ss when ety is "f32".
pub fn xa_be_x64_load_op_xmm_typed(op: Val, ety: Val, xreg: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    xa_be_x64_load_op_xmm_pooled(op, ety, xreg, loc_map, vmap, fr, data_map, st)
}

/// Encode AVX2 `vpcmpgtb ymm_dst, ymm_src1, ymm_src2` (3-byte VEX `C4 b1 b2 64 ModRM`) padded with a 3-byte NOP
/// (`0F 1F 00`) as a positive 56-bit fixnum for opcode 46 (`quad-data`).
// local
fn xa_be_x64_vpcmpgtb_q64(dst: Val, src1: Val, src2: Val) -> Val {
    let rb = (if (dst >= 8) { 0 } else { 1 });
    let bb = (if (src2 >= 8) { 0 } else { 1 });
    let b1 = (al_wrap((rb << 7)) | (64 | (al_wrap((bb << 5)) | 1)));
    let b2 = (al_wrap((al_wrap((15 - src1)) << 3)) | 5);
    let modrm = (192 | (al_wrap(((dst & 7) << 3)) | (src2 & 7)));
    let lo = (196 | (al_wrap((b1 << 8)) | (al_wrap((b2 << 16)) | al_wrap((100 << 24)))));
    let hi = (modrm | 2035456);
    (lo | al_wrap((hi << 32)))
}

/// Encode AVX2 `vpcmpgtd ymm_dst, ymm_src1, ymm_src2` (3-byte VEX `C4 b1 b2 66 ModRM` + 3-byte NOP `0F 1F 00`).
// local
fn xa_be_x64_vpcmpgtd_q64(dst: Val, src1: Val, src2: Val) -> Val {
    let rb = (if (dst >= 8) { 0 } else { 1 });
    let bb = (if (src2 >= 8) { 0 } else { 1 });
    let b1 = (al_wrap((rb << 7)) | (64 | (al_wrap((bb << 5)) | 1)));
    let b2 = (al_wrap((al_wrap((15 - src1)) << 3)) | 5);
    let modrm = (192 | (al_wrap(((dst & 7) << 3)) | (src2 & 7)));
    let lo = (196 | (al_wrap((b1 << 8)) | (al_wrap((b2 << 16)) | al_wrap((102 << 24)))));
    let hi = (modrm | 2035456);
    (lo | al_wrap((hi << 32)))
}

/// Encode AVX `vmovmskps r32, ymm_src` (3-byte VEX `C4 b1 7C 50 ModRM` + 3-byte NOP `0F 1F 00`).
// local
fn xa_be_x64_vmovmskps_q64(dg: Val, sx: Val) -> Val {
    let rb = (if (dg >= 8) { 0 } else { 1 });
    let bb = (if (sx >= 8) { 0 } else { 1 });
    let b1 = (al_wrap((rb << 7)) | (64 | (al_wrap((bb << 5)) | 1)));
    let modrm = (192 | (al_wrap(((dg & 7) << 3)) | (sx & 7)));
    let lo = (196 | (al_wrap((b1 << 8)) | (al_wrap((124 << 16)) | al_wrap((80 << 24)))));
    let hi = (modrm | 2035456);
    (lo | al_wrap((hi << 32)))
}

/// Encode AVX `vmovmskpd r32, ymm_src` (3-byte VEX `C4 b1 7D 50 ModRM` + 3-byte NOP `0F 1F 00`).
// local
fn xa_be_x64_vmovmskpd_q64(dg: Val, sx: Val) -> Val {
    let rb = (if (dg >= 8) { 0 } else { 1 });
    let bb = (if (sx >= 8) { 0 } else { 1 });
    let b1 = (al_wrap((rb << 7)) | (64 | (al_wrap((bb << 5)) | 1)));
    let modrm = (192 | (al_wrap(((dg & 7) << 3)) | (sx & 7)));
    let lo = (196 | (al_wrap((b1 << 8)) | (al_wrap((125 << 16)) | al_wrap((80 << 24)))));
    let hi = (modrm | 2035456);
    (lo | al_wrap((hi << 32)))
}

/// Encode AVX `vcmppd ymm_dst, ymm_src1, ymm_src2, imm` prefixed with canonical 2-byte NOP `66 90`
/// with `imm` in `{0 (EQ_OQ), 1 (LT_OS)}` (< 8, so the 8-byte word fits strictly inside a positive 57-bit fixnum).
// local
fn xa_be_x64_vcmppd_q64(dst: Val, src1: Val, src2: Val, imm: Val) -> Val {
    let rb = (if (dst >= 8) { 0 } else { 1 });
    let bb = (if (src2 >= 8) { 0 } else { 1 });
    let b1 = (al_wrap((rb << 7)) | (64 | (al_wrap((bb << 5)) | 1)));
    let b2 = (al_wrap((al_wrap((15 - src1)) << 3)) | 5);
    let modrm = (192 | (al_wrap(((dst & 7) << 3)) | (src2 & 7)));
    let lo = (102 | (al_wrap((144 << 8)) | (al_wrap((196 << 16)) | al_wrap((b1 << 24)))));
    let hi = (b2 | (al_wrap((194 << 8)) | (al_wrap((modrm << 16)) | al_wrap((imm << 24)))));
    (lo | al_wrap((hi << 32)))
}

/// Float/SIMD binary op helper on XMM (dst = op-a op op-b; preserves operand order for NaN payload parity;
/// `f32-cvt-p` promotes f32->f64->op->f32; `simd16-p` uses 128b save/restore).
pub fn xa_be_x64_emit_xmm_binop_ex(xx_op: Val, dst_xloc: Val, op_a: Val, op_b: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val, ety: Val, f32_cvt_p: Val, simd16_p: Val) -> Val {
    let dx = xa_be_x64_op_xmm_id(dst_xloc);
    let b_var_p = al_eq(xa_air_v_op_tag(op_b), sym("var"));
    let b_xloc = if al_truthy(&(b_var_p)) {
        xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_b), loc_map, vmap, fr)
    } else {
        None
    };
    let a_xloc = if al_eq(xa_air_v_op_tag(op_a), sym("var")) {
        xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_a), loc_map, vmap, fr)
    } else {
        None
    };
    let bx = (if al_truthy(&(b_var_p)) { xa_be_x64_op_xmm_id(b_xloc) } else { -1 });
    let ax = (if a_xloc.is_none() { -1 } else { xa_be_x64_op_xmm_id(a_xloc) });
    let tmp0 = xa_be_x64_fr_tmp0(fr);
    let tmp1 = xa_be_x64_fr_tmp1(fr);
    let ld_op = (if (al_truthy(&(simd16_p)) || al_truthy(&(xa_be_x64_fr_has_simd(fr)))) { 97 } else { 95 });
    let st_op = (if (al_truthy(&(simd16_p)) || al_truthy(&(xa_be_x64_fr_has_simd(fr)))) { 98 } else { 96 });
    let imm_b_f32 = ((ety == "f32") && (!al_truthy(&(b_var_p))));
    let r_d = if (dx >= 0) {
        dx
    } else {
        xa_be_x64_pick_xmm_temp(fr, (if (bx >= 0) { vec![bx] } else { None }))
    };
    let st0 = (if (dx < 0) { xa_be_x64_emit_xmm_tmp_save_op(fr, st_op, tmp0, r_d, st) } else { st });
    if (al_truthy(&(f32_cvt_p)) ||
        al_truthy(&(imm_b_f32)) ||
        ((bx >= 0) && (bx == r_d) && (!(a_xloc == b_xloc)))) {
        let t1 = xa_be_x64_pick_xmm_temp(
            fr,
            vec![r_d, (if (ax >= 0) { ax } else { -1 }), (if (bx >= 0) { bx } else { -1 })]
        );
        let s1 = {
            let __th_1 = st0;
            let __th_2 = xa_be_x64_emit_xmm_tmp_save_op(fr, st_op, tmp1, t1, __th_1);
            let __th_3 = xa_be_x64_load_op_xmm_typed(op_b, ety, t1, loc_map, vmap, fr, data_map, __th_2);
            xa_be_x64_load_op_xmm_typed(op_a, ety, r_d, loc_map, vmap, fr, data_map, __th_3)
        };
        let s2 = if al_truthy(&(f32_cvt_p)) {
            {
                let __th_1 = s1;
                let __th_2 = xa_be_x64_emit(vec![116, r_d, r_d], __th_1);
                let __th_3 = xa_be_x64_emit(vec![116, t1, t1], __th_2);
                let __th_4 = xa_be_x64_emit(vec![xx_op, r_d, t1], __th_3);
                xa_be_x64_emit(vec![117, r_d, r_d], __th_4)
            }
        } else {
            xa_be_x64_emit(vec![xx_op, r_d, t1], s1)
        };
        let s3 = {
            let __th_1 = s2;
            let __th_2 = xa_be_x64_emit_xmm_tmp_rest_op(fr, ld_op, t1, tmp1, __th_1);
            xa_be_x64_store_xmm(dst_xloc, r_d, fr, __th_2)
        };
        if (dx < 0) {
            xa_be_x64_emit_xmm_tmp_rest_op(fr, ld_op, r_d, tmp0, s3)
        } else {
            s3
        }
    } else {
        let st1 = xa_be_x64_load_op_xmm_typed(op_a, ety, r_d, loc_map, vmap, fr, data_map, st0);
        let st2 = if (bx >= 0) {
            xa_be_x64_emit(vec![xx_op, r_d, bx], st1)
        } else {
            {
                let t1 = xa_be_x64_pick_xmm_temp(fr, vec![r_d]);
                let __th_1 = st1;
                let __th_2 = xa_be_x64_emit_xmm_tmp_save_op(fr, st_op, tmp1, t1, __th_1);
                let __th_3 = xa_be_x64_load_op_xmm_typed(op_b, ety, t1, loc_map, vmap, fr, data_map, __th_2);
                let __th_4 = xa_be_x64_emit(vec![xx_op, r_d, t1], __th_3);
                xa_be_x64_emit_xmm_tmp_rest_op(fr, ld_op, t1, tmp1, __th_4)
            }
        };
        let st3 = xa_be_x64_store_xmm(dst_xloc, r_d, fr, st2);
        if (dx < 0) {
            xa_be_x64_emit_xmm_tmp_rest_op(fr, ld_op, r_d, tmp0, st3)
        } else {
            st3
        }
    }
}

/// Emit `ucomisd` (promoting f32 operands via cvtss2sd and swapping operands for lt/le/ugt/uge)
/// without clobbering live XMM vregs, returning the normalized predicate.
pub fn xa_be_x64_emit_fcmp_flags(args: Val, valtbl: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let has_pred = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")));
    let pred0 = (if al_truthy(&(has_pred)) { string_downcase(xa_air_v_op_arg1(head(args))) } else { "eq" });
    let pred = (if (pred0 == "==") { "eq" } else { (if (pred0 == "!=") { "une" } else { (if (pred0 == "<") { "olt" } else { (if (pred0 == "<=") { "ole" } else { (if (pred0 == ">") { "ogt" } else { (if (pred0 == ">=") { "oge" } else { pred0 }) }) }) }) }) });
    let rem = (if al_truthy(&(has_pred)) { tail(args) } else { args });
    let op_a = nth(0, rem);
    let op_b = nth(1, rem);
    let f32_p = al_or(
        xa_air_v_type_is_p(xa_air_v_op_type(op_a, valtbl), "f32"),
        || xa_air_v_type_is_p(xa_air_v_op_type(op_b, valtbl), "f32")
    );
    let swap_p = (
        (pred == "olt") ||
        (
            (pred == "lt") ||
            ((pred == "ole") || ((pred == "le") || ((pred == "ugt") || (pred == "uge"))))
        )
    );
    let lhs = (if al_truthy(&(swap_p)) { op_b } else { op_a });
    let rhs = (if al_truthy(&(swap_p)) { op_a } else { op_b });
    let lx = if al_eq(xa_air_v_op_tag(lhs), sym("var")) {
        xa_be_x64_op_xmm_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(lhs), loc_map, vmap, fr))
    } else {
        -1
    };
    let rx = if al_eq(xa_air_v_op_tag(rhs), sym("var")) {
        xa_be_x64_op_xmm_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(rhs), loc_map, vmap, fr))
    } else {
        -1
    };
    let tmp0 = xa_be_x64_fr_tmp0(fr);
    let tmp1 = xa_be_x64_fr_tmp1(fr);
    let need_tl = (if al_truthy(&(f32_p)) { f32_p } else { (lx < 0) });
    let need_tr = (if al_truthy(&(f32_p)) { f32_p } else { (rx < 0) });
    let tl = if (!al_truthy(&(need_tl))) {
        lx
    } else {
        xa_be_x64_pick_xmm_temp(fr, (if (rx >= 0) { vec![rx] } else { None }))
    };
    let tr = if (!al_truthy(&(need_tr))) {
        rx
    } else {
        xa_be_x64_pick_xmm_temp(fr, vec![tl, (if (lx >= 0) { lx } else { -1 })])
    };
    let s0 = if al_truthy(&(need_tl)) {
        {
            let __th_1 = st;
            let __th_2 = xa_be_x64_emit_xmm_tmp_save(fr, 5, tmp0, tl, __th_1);
            xa_be_x64_load_op_xmm_typed(lhs, (if al_truthy(&(f32_p)) { "f32" } else { "f64" }), tl, loc_map, vmap, fr, data_map, __th_2)
        }
    } else {
        st
    };
    let s0b = (if al_truthy(&(f32_p)) { xa_be_x64_emit(vec![116, tl, tl], s0) } else { s0 });
    let s1 = if al_truthy(&(need_tr)) {
        {
            let __th_1 = s0b;
            let __th_2 = xa_be_x64_emit_xmm_tmp_save(fr, 5, tmp1, tr, __th_1);
            xa_be_x64_load_op_xmm_typed(rhs, (if al_truthy(&(f32_p)) { "f32" } else { "f64" }), tr, loc_map, vmap, fr, data_map, __th_2)
        }
    } else {
        s0b
    };
    let s1b = (if al_truthy(&(f32_p)) { xa_be_x64_emit(vec![116, tr, tr], s1) } else { s1 });
    let s2 = xa_be_x64_emit(vec![91, tl, tr], s1b);
    let s3 = (if al_truthy(&(need_tr)) { xa_be_x64_emit_xmm_tmp_rest(fr, tr, 5, tmp1, s2) } else { s2 });
    let s4 = (if al_truthy(&(need_tl)) { xa_be_x64_emit_xmm_tmp_rest(fr, tl, 5, tmp0, s3) } else { s3 });
    cons(pred, s4)
}

/// Materialize an IEEE-754 floating-point comparison (ordered/unordered NaN semantics) to 0/1 in a GPR.
pub fn xa_be_x64_emit_fcmp(dst_xloc: Val, args: Val, valtbl: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let res = xa_be_x64_emit_fcmp_flags(args, valtbl, loc_map, vmap, fr, data_map, st);
    let pred = head(res);
    let s4 = tail(res);
    let tmp0 = xa_be_x64_fr_tmp0(fr);
    let dg = xa_be_x64_op_gpr_id(dst_xloc);
    let t0 = (if (dg < 0) { xa_be_x64_pick_gpr_temp(None) } else { -1 });
    let rd2 = (if (dg >= 0) { dg } else { t0 });
    let s5 = (if (dg < 0) { xa_be_x64_emit(vec![3, 5, tmp0, rd2], s4) } else { s4 });
    let s6 = (if ((pred == "oeq") || (pred == "eq")) { {
        let __th_1 = s5;
        let __th_2 = xa_be_x64_emit(vec![140, "e", rd2], __th_1);
        let __th_3 = xa_be_x64_emit(vec![141, rd2], __th_2);
        let __th_4 = xa_be_x64_emit(vec![4, 11, 0], __th_3);
        xa_be_x64_emit(vec![76, "b", rd2, 11], __th_4)
    } } else { (if (pred == "ueq") { {
        let __th_1 = s5;
        let __th_2 = xa_be_x64_emit(vec![140, "e", rd2], __th_1);
        xa_be_x64_emit(vec![141, rd2], __th_2)
    } } else { (if (pred == "one") { {
        let __th_1 = s5;
        let __th_2 = xa_be_x64_emit(vec![140, "ne", rd2], __th_1);
        xa_be_x64_emit(vec![141, rd2], __th_2)
    } } else { (if ((pred == "une") || (pred == "ne")) { {
        let __th_1 = s5;
        let __th_2 = xa_be_x64_emit(vec![140, "ne", rd2], __th_1);
        let __th_3 = xa_be_x64_emit(vec![141, rd2], __th_2);
        let __th_4 = xa_be_x64_emit(vec![4, 11, 1], __th_3);
        xa_be_x64_emit(vec![76, "b", rd2, 11], __th_4)
    } } else { (if ((pred == "ult") || (pred == "ugt")) { {
        let __th_1 = s5;
        let __th_2 = xa_be_x64_emit(vec![140, "b", rd2], __th_1);
        xa_be_x64_emit(vec![141, rd2], __th_2)
    } } else { (if ((pred == "ule") || (pred == "uge")) { {
        let __th_1 = s5;
        let __th_2 = xa_be_x64_emit(vec![140, "be", rd2], __th_1);
        xa_be_x64_emit(vec![141, rd2], __th_2)
    } } else { (if (pred == "ord") { {
        let __th_1 = s5;
        let __th_2 = xa_be_x64_emit(vec![140, "ae", rd2], __th_1);
        let __th_3 = xa_be_x64_emit(vec![141, rd2], __th_2);
        let __th_4 = xa_be_x64_emit(vec![4, 11, 1], __th_3);
        xa_be_x64_emit(vec![76, "ne", rd2, 11], __th_4)
    } } else { (if (pred == "uno") { {
        let __th_1 = s5;
        let __th_2 = xa_be_x64_emit(vec![140, "b", rd2], __th_1);
        let __th_3 = xa_be_x64_emit(vec![141, rd2], __th_2);
        let __th_4 = xa_be_x64_emit(vec![4, 11, 0], __th_3);
        xa_be_x64_emit(vec![76, "ne", rd2, 11], __th_4)
    } } else { {
        let cc = if ((pred == "ole") || (pred == "le") || (pred == "oge") || (pred == "ge")) {
            "ae"
        } else {
            "a"
        };
        let __th_1 = s5;
        let __th_2 = xa_be_x64_emit(vec![140, cc, rd2], __th_1);
        xa_be_x64_emit(vec![141, rd2], __th_2)
    } }) }) }) }) }) }) }) });
    if (dg >= 0) {
        s6
    } else {
        let __th_1 = s6;
        let __th_2 = xa_be_x64_store_gpr(dst_xloc, rd2, __th_1);
        xa_be_x64_emit(vec![2, rd2, 5, tmp0], __th_2)
    }
}

/// Emit a runtime CPUID feature-bit probe (preserving rbx, checking max leaf and optional
/// OSXSAVE/XGETBV YMM state) returning 0/1.
pub fn xa_be_x64_emit_cpuid_bit(leaf: Val, subleaf: Val, reg_id: Val, mask: Val, need_xgetbv: Val, d0_xloc: Val, fr: Val, st: Val) -> Val {
    let tmp0 = xa_be_x64_fr_tmp0(fr);
    let lfail_r = xa_be_x64_new_lbl(".Lcpf_", st);
    let lfail = head(lfail_r);
    let ldone_r = xa_be_x64_new_lbl(".Lcpd_", tail(lfail_r));
    let ldone = head(ldone_r);
    let is_ext = (leaf >= 2147483648);
    let st1 = {
        let __th_1 = tail(ldone_r);
        let __th_2 = xa_be_x64_emit(vec![3, 5, tmp0, 3], __th_1);
        let __th_3 = xa_be_x64_emit(vec![4, 0, (if al_truthy(&(is_ext)) { 2147483648 } else { 0 })], __th_2);
        let __th_4 = xa_be_x64_emit(vec![103], __th_3);
        let __th_5 = xa_be_x64_emit(vec![4, 11, leaf], __th_4);
        let __th_6 = xa_be_x64_emit(vec![22, 0, 11], __th_5);
        xa_be_x64_emit(vec![5, "b", lfail], __th_6)
    };
    let st2 = if al_truthy(&(need_xgetbv)) {
        {
            let __th_1 = st1;
            let __th_2 = xa_be_x64_emit(vec![4, 0, 1], __th_1);
            let __th_3 = xa_be_x64_emit(vec![103], __th_2);
            let __th_4 = xa_be_x64_emit(vec![31, 1, 402653184], __th_3);
            let __th_5 = xa_be_x64_emit(vec![10, 1, 402653184], __th_4);
            let __th_6 = xa_be_x64_emit(vec![5, "ne", lfail], __th_5);
            let __th_7 = xa_be_x64_emit(vec![27, 1, 1], __th_6);
            let __th_8 = xa_be_x64_emit(vec![104], __th_7);
            let __th_9 = xa_be_x64_emit(vec![31, 0, 6], __th_8);
            let __th_10 = xa_be_x64_emit(vec![10, 0, 6], __th_9);
            xa_be_x64_emit(vec![5, "ne", lfail], __th_10)
        }
    } else {
        st1
    };
    let st3 = {
        let __th_1 = st2;
        let __th_2 = xa_be_x64_emit(vec![4, 0, leaf], __th_1);
        let __th_3 = xa_be_x64_emit(vec![4, 1, subleaf], __th_2);
        let __th_4 = xa_be_x64_emit(vec![103], __th_3);
        let __th_5 = xa_be_x64_emit(vec![4, 11, mask], __th_4);
        let __th_6 = xa_be_x64_emit(vec![28, reg_id, 11], __th_5);
        let __th_7 = xa_be_x64_emit(vec![5, "e", lfail], __th_6);
        let __th_8 = xa_be_x64_emit(vec![4, 11, 1], __th_7);
        let __th_9 = xa_be_x64_emit(vec![7, ldone], __th_8);
        let __th_10 = xa_be_x64_emit(vec![0, lfail], __th_9);
        let __th_11 = xa_be_x64_emit(vec![4, 11, 0], __th_10);
        let __th_12 = xa_be_x64_emit(vec![0, ldone], __th_11);
        xa_be_x64_emit(vec![2, 3, 5, tmp0], __th_12)
    };
    xa_be_x64_store_gpr(d0_xloc, 11, st3)
}

/// Lower l.cpu.has for named x86-64 ISA features (sse2, sse4.2, popcnt, fma, avx2, bmi1/tzcnt, bmi2, lzcnt) by CPUID,
/// and `avx2-fma` (the vectorizer's 256-bit arm select) as one load of the cached startup flag `rt_has_avx2_fma` (AVX2 +
/// FMA + OS-enabled YMM state, see m4b_detect_cpu_features), which clobbers no register beyond the destination.
pub fn xa_be_x64_emit_cpu_has(d0_xloc: Val, args: Val, fr: Val, st: Val) -> Val {
    let a0 = (if pairp(args) { head(args) } else { None });
    let raw = if ((!a0.is_none()) && stringp(xa_air_v_op_arg1(a0))) {
        string_downcase(xa_air_v_op_arg1(a0))
    } else {
        ""
    };
    let dg = xa_be_x64_op_gpr_id(d0_xloc);
    if ((raw == "avx2-fma") || (raw == "f16c") || (raw == "sse41") || (raw == "avx512vl-dq")) {
        let label = (if (raw == "f16c") { "rt_has_f16c" } else { (if (raw == "sse41") { "rt_has_sse41" } else { (if (raw == "avx512vl-dq") { "rt_has_avx512vl_dq" } else { "rt_has_avx2_fma" }) }) });
        if (dg >= 0) {
            xa_be_x64_emit(vec![16, dg, label], st)
        } else {
            let __th_1 = st;
            let __th_2 = xa_be_x64_emit(vec![16, 11, label], __th_1);
            xa_be_x64_store_gpr(d0_xloc, 11, __th_2)
        }
    } else if (raw == "sse2") {
        xa_be_x64_emit_cpuid_bit(1, 0, 2, 67108864, None, d0_xloc, fr, st)
    } else if (raw == "sse4.1") {
        xa_be_x64_emit_cpuid_bit(1, 0, 1, 524288, None, d0_xloc, fr, st)
    } else if (raw == "sse4.2") {
        xa_be_x64_emit_cpuid_bit(1, 0, 1, 1048576, None, d0_xloc, fr, st)
    } else if (raw == "popcnt") {
        xa_be_x64_emit_cpuid_bit(1, 0, 1, 8388608, None, d0_xloc, fr, st)
    } else if (raw == "fma") {
        xa_be_x64_emit_cpuid_bit(1, 0, 1, 4096, true, d0_xloc, fr, st)
    } else if (raw == "avx2") {
        xa_be_x64_emit_cpuid_bit(7, 0, 3, 32, true, d0_xloc, fr, st)
    } else if ((raw == "bmi1") || (raw == "tzcnt")) {
        xa_be_x64_emit_cpuid_bit(7, 0, 3, 8, None, d0_xloc, fr, st)
    } else if (raw == "bmi2") {
        xa_be_x64_emit_cpuid_bit(7, 0, 3, 256, None, d0_xloc, fr, st)
    } else if (raw == "lzcnt") {
        xa_be_x64_emit_cpuid_bit(2147483649, 0, 1, 32, None, d0_xloc, fr, st)
    } else {
        xa_be_x64_store_const_xloc(d0_xloc, vec![sym("imm-i"), 0], None, None, st)
    }
}

/// Lower l.tc.load from a named thread-context `gs:` slot (direct displacement or indexed off `gs:[0]`).
pub fn xa_be_x64_emit_tc_load(dst_xloc: Val, args: Val, d0_ty: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let has_ty = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")));
    let rem = (if al_truthy(&(has_ty)) { tail(args) } else { args });
    let sname = xa_air_v_tc_slot_name(head(rem));
    let sinfo = xa_air_tc_slot_info(sname);
    let off = nth(0, sinfo);
    let has_idx = (xa_list_len(rem) >= 2);
    let op_idx = (if al_truthy(&(has_idx)) { nth(1, rem) } else { None });
    let idx_imm = if al_truthy(&(has_idx)) {
        if al_eq(xa_air_v_op_tag(op_idx), sym("imm-i")) {
            xa_be_x64_i32_fits((off + (8 * xa_air_v_op_arg1(op_idx))))
        } else {
            None
        }
    } else {
        None
    };
    let eff_off = (if al_truthy(&(idx_imm)) { (off + (8 * xa_air_v_op_arg1(op_idx))) } else { off });
    if ((!al_truthy(&(has_idx))) || al_truthy(&(idx_imm))) {
        if al_truthy(&(xa_air_v_float_type_p(d0_ty))) {
            let dx = xa_be_x64_op_xmm_id(dst_xloc);
            if (dx >= 0) {
                let __th_1 = st;
                let __th_2 = xa_be_x64_emit(vec![70, 11, eff_off], __th_1);
                xa_be_x64_emit(vec![79, dx, 11], __th_2)
            } else {
                let __th_1 = st;
                let __th_2 = xa_be_x64_emit(vec![70, 11, eff_off], __th_1);
                xa_be_x64_store_gpr(dst_xloc, 11, __th_2)
            }
        } else {
            let dg = xa_be_x64_op_gpr_id(dst_xloc);
            if (dg >= 0) {
                xa_be_x64_emit(vec![70, dg, eff_off], st)
            } else {
                let __th_1 = st;
                let __th_2 = xa_be_x64_emit(vec![70, 11, eff_off], __th_1);
                xa_be_x64_store_gpr(dst_xloc, 11, __th_2)
            }
        }
    } else {
        let dg = xa_be_x64_op_gpr_id(dst_xloc);
        let areg = xa_be_x64_pick_gpr_temp((if (dg >= 0) { vec![dg] } else { None }));
        let t0 = xa_be_x64_pick_gpr_temp((if (dg >= 0) { vec![dg, areg] } else { vec![areg] }));
        let tmp0 = xa_be_x64_fr_tmp0(fr);
        let tmp1 = xa_be_x64_fr_tmp1(fr);
        let mty = (if al_truthy(&(xa_air_v_float_type_p(d0_ty))) { "f64" } else { "i64" });
        let __th_1 = st;
        let __th_2 = xa_be_x64_emit(vec![3, 5, tmp0, areg], __th_1);
        let __th_3 = xa_be_x64_emit(vec![3, 5, tmp1, t0], __th_2);
        let __th_4 = xa_be_x64_load_op_gpr(op_idx, areg, loc_map, vmap, fr, None, data_map, __th_3);
        let __th_5 = xa_be_x64_emit(vec![34, areg, 3], __th_4);
        let __th_6 = xa_be_x64_emit(vec![70, t0, 0], __th_5);
        let __th_7 = xa_be_x64_emit(vec![23, areg, t0], __th_6);
        let __th_8 = xa_be_x64_emit(vec![2, t0, 5, tmp1], __th_7);
        let __th_9 = xa_be_x64_load_from_mem(dst_xloc, mty, areg, off, fr, __th_8);
        xa_be_x64_emit(vec![2, areg, 5, tmp0], __th_9)
    }
}

/// Emit a direct store into thread-context slot `[gs:off]` from a GPR, XMM register, i32 immediate, or materialized operand.
pub fn xa_be_x64_emit_tc_store_direct(off: Val, op_v: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let v_var_p = al_eq(xa_air_v_op_tag(op_v), sym("var"));
    let vxloc = if al_truthy(&(v_var_p)) {
        xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_v), loc_map, vmap, fr)
    } else {
        None
    };
    let vg = (if al_truthy(&(v_var_p)) { xa_be_x64_op_gpr_id(vxloc) } else { -1 });
    let vx = (if al_truthy(&(v_var_p)) { xa_be_x64_op_xmm_id(vxloc) } else { -1 });
    if (vg >= 0) {
        xa_be_x64_emit(vec![71, off, vg], st)
    } else if (vx >= 0) {
        let __th_1 = st;
        let __th_2 = xa_be_x64_emit(vec![80, 11, vx], __th_1);
        xa_be_x64_emit(vec![71, off, 11], __th_2)
    } else {
        let imm32 = xa_be_x64_const_i32_if_ok(op_v, None, data_map);
        if (!imm32.is_none()) {
            xa_be_x64_emit(vec![150, off, imm32], st)
        } else {
            let __th_1 = st;
            let __th_2 = xa_be_x64_load_op_gpr(op_v, 11, loc_map, vmap, fr, None, data_map, __th_1);
            xa_be_x64_emit(vec![71, off, 11], __th_2)
        }
    }
}

/// Lower l.tc.store into a named thread-context `gs:` slot (2-arg direct or 3-arg indexed).
pub fn xa_be_x64_emit_tc_store(args: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let has_ty = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")));
    let rem = (if al_truthy(&(has_ty)) { tail(args) } else { args });
    let sname = xa_air_v_tc_slot_name(head(rem));
    let sinfo = xa_air_tc_slot_info(sname);
    let off = nth(0, sinfo);
    let nrem = xa_list_len(rem);
    if (nrem == 2) {
        xa_be_x64_emit_tc_store_direct(off, nth(1, rem), loc_map, vmap, fr, data_map, st)
    } else {
        let op_idx = nth(1, rem);
        let op_v = nth(2, rem);
        let idx_imm = if al_eq(xa_air_v_op_tag(op_idx), sym("imm-i")) {
            xa_be_x64_i32_fits((off + (8 * xa_air_v_op_arg1(op_idx))))
        } else {
            None
        };
        let vg = if al_eq(xa_air_v_op_tag(op_v), sym("var")) {
            xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_v), loc_map, vmap, fr))
        } else {
            -1
        };
        let mty = (if al_truthy(&(has_ty)) { xa_air_v_op_arg1(head(args)).to_string() } else { "i64" });
        if al_truthy(&(idx_imm)) {
            xa_be_x64_emit_tc_store_direct((off + (8 * xa_air_v_op_arg1(op_idx))), op_v, loc_map, vmap, fr, data_map, st)
        } else {
            let areg = xa_be_x64_pick_gpr_temp((if (vg >= 0) { vec![vg] } else { None }));
            let tmp0 = xa_be_x64_fr_tmp0(fr);
            let __th_1 = st;
            let __th_2 = xa_be_x64_emit(vec![3, 5, tmp0, areg], __th_1);
            let __th_3 = xa_be_x64_load_op_gpr(op_idx, areg, loc_map, vmap, fr, None, data_map, __th_2);
            let __th_4 = xa_be_x64_emit(vec![34, areg, 3], __th_3);
            let __th_5 = xa_be_x64_emit(vec![70, 11, 0], __th_4);
            let __th_6 = xa_be_x64_emit(vec![23, areg, 11], __th_5);
            let __th_7 = xa_be_x64_store_to_mem(mty, areg, off, op_v, None, loc_map, vmap, fr, data_map, __th_6);
            xa_be_x64_emit(vec![2, areg, 5, tmp0], __th_7)
        }
    }
}

/// Return the lane bitmask (0xff, 0xffff, or 0xffffffff) for sub-64-bit atomic emulation.
pub fn xa_be_x64_sub64_mask(mty: Val) -> Val {
    if ((mty == "b1") || (mty == "i8")) {
        255
    } else if (mty == "i16") {
        65535
    } else {
        4294967295
    }
}

/// Atomic CAS retry loop for <64b widths (i8, i16, i32, f32) mapped onto aligned 64-bit qword
pub fn xa_be_x64_emit_sub64_atomic(kind: Val, mty: Val, dsts: Val, args: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let op_base = nth(0, args);
    let op_off = nth(1, args);
    let is_cas = (kind == "cas");
    let is_xadd = (kind == "xadd");
    let is_store = (kind == "store");
    let op_old = (if al_truthy(&(is_cas)) { nth(2, args) } else { None });
    let op_val = (if al_truthy(&(is_cas)) { nth(3, args) } else { nth(2, args) });
    let mask = xa_be_x64_sub64_mask(mty);
    let d0_xloc = if pairp(dsts) {
        xa_be_x64_vreg_loc(xa_air_v_dst_name(nth(0, dsts)), loc_map, vmap, fr)
    } else {
        None
    };
    let d1_xloc = if (al_truthy(&(is_cas)) && (xa_list_len(dsts) >= 2)) {
        xa_be_x64_vreg_loc(xa_air_v_dst_name(nth(1, dsts)), loc_map, vmap, fr)
    } else {
        None
    };
    let d0g = (if d0_xloc.is_none() { -1 } else { xa_be_x64_op_gpr_id(d0_xloc) });
    let d1g = (if d1_xloc.is_none() { -1 } else { xa_be_x64_op_gpr_id(d1_xloc) });
    let save_rax = ((!(d0g == 0)) && (!(d1g == 0)));
    let t0 = xa_be_x64_pick_gpr_temp(vec![0, 1]);
    let t1 = xa_be_x64_pick_gpr_temp(vec![0, 1, t0]);
    let t2 = xa_be_x64_pick_gpr_temp(vec![0, 1, t0, t1]);
    let tmp0 = xa_be_x64_fr_tmp0(fr);
    let tmp1 = xa_be_x64_fr_tmp1(fr);
    let tmp2 = xa_be_x64_fr_tmp2(fr);
    let tmp3 = xa_be_x64_fr_tmp3(fr);
    let lloop_r = xa_be_x64_new_lbl(".Ls64lp_", st);
    let lloop = head(lloop_r);
    let lfail_r = xa_be_x64_new_lbl(".Ls64fl_", tail(lloop_r));
    let lfail = head(lfail_r);
    let ldone_r = xa_be_x64_new_lbl(".Ls64dn_", tail(lfail_r));
    let ldone = head(ldone_r);
    let s0 = {
        let __th_1 = tail(ldone_r);
        let __th_2 = xa_be_x64_emit(vec![18, 1], __th_1);
        let __th_3 = xa_be_x64_emit(vec![18, t0], __th_2);
        let __th_4 = xa_be_x64_emit(vec![18, t1], __th_3);
        xa_be_x64_emit(vec![18, t2], __th_4)
    };
    let s0b = (if al_truthy(&(save_rax)) { xa_be_x64_emit(vec![18, 0], s0) } else { s0 });
    let s1 = {
        let __th_1 = s0b;
        let __th_2 = xa_be_x64_load_op_gpr(op_val, 11, loc_map, vmap, fr, None, data_map, __th_1);
        xa_be_x64_emit(vec![3, 5, tmp1, 11], __th_2)
    };
    let s1b = if al_truthy(&(is_cas)) {
        {
            let __th_1 = s1;
            let __th_2 = xa_be_x64_load_op_gpr(op_old, 11, loc_map, vmap, fr, None, data_map, __th_1);
            xa_be_x64_emit(vec![3, 5, tmp3, 11], __th_2)
        }
    } else {
        s1
    };
    let s2 = {
        let __th_1 = s1b;
        let __th_2 = xa_be_x64_emit_addr_add(11, op_base, op_off, loc_map, vmap, fr, data_map, __th_1);
        let __th_3 = xa_be_x64_emit(vec![1, 1, 11], __th_2);
        let __th_4 = xa_be_x64_emit(vec![31, 1, 7], __th_3);
        let __th_5 = xa_be_x64_emit(vec![34, 1, 3], __th_4);
        let __th_6 = xa_be_x64_emit(vec![1, t0, 11], __th_5);
        let __th_7 = xa_be_x64_emit(vec![31, t0, -8], __th_6);
        let __th_8 = xa_be_x64_emit(vec![4, 11, mask], __th_7);
        let __th_9 = xa_be_x64_emit(vec![57, 11], __th_8);
        let __th_10 = xa_be_x64_emit(vec![62, 11], __th_9);
        let __th_11 = xa_be_x64_emit(vec![3, 5, tmp0, 11], __th_10);
        xa_be_x64_emit(vec![2, t1, 5, tmp1], __th_11)
    };
    let s2b = (if (mty == "b1") { {
        let __th_1 = s2;
        let __th_2 = xa_be_x64_emit(vec![28, t1, t1], __th_1);
        let __th_3 = xa_be_x64_emit(vec![140, "ne", t1], __th_2);
        xa_be_x64_emit(vec![141, t1], __th_3)
    } } else { (if (mty == "i8") { xa_be_x64_emit(vec![31, t1, 255], s2) } else { (if (mty == "i16") { xa_be_x64_emit(vec![31, t1, 65535], s2) } else { xa_be_x64_emit(vec![56, t1, t1], s2) }) }) });
    let s3 = if al_truthy(&(is_cas)) {
        {
            let st_o = xa_be_x64_emit(vec![2, t2, 5, tmp3], s2b);
            if (mty == "b1") {
                let __th_1 = st_o;
                let __th_2 = xa_be_x64_emit(vec![28, t2, t2], __th_1);
                let __th_3 = xa_be_x64_emit(vec![140, "ne", t2], __th_2);
                xa_be_x64_emit(vec![141, t2], __th_3)
            } else if (mty == "i8") {
                xa_be_x64_emit(vec![31, t2, 255], st_o)
            } else if (mty == "i16") {
                xa_be_x64_emit(vec![31, t2, 65535], st_o)
            } else {
                xa_be_x64_emit(vec![56, t2, t2], st_o)
            }
        }
    } else {
        s2b
    };
    let s4 = {
        let __th_1 = s3;
        let __th_2 = xa_be_x64_emit(vec![2, 0, t0, 0], __th_1);
        let __th_3 = xa_be_x64_emit(vec![0, lloop], __th_2);
        let __th_4 = xa_be_x64_emit(vec![3, 5, tmp1, 0], __th_3);
        xa_be_x64_emit(vec![58, 0], __th_4)
    };
    let s4b = (if (mty == "b1") { {
        let __th_1 = s4;
        let __th_2 = xa_be_x64_emit(vec![31, 0, 255], __th_1);
        let __th_3 = xa_be_x64_emit(vec![28, 0, 0], __th_2);
        let __th_4 = xa_be_x64_emit(vec![140, "ne", 0], __th_3);
        xa_be_x64_emit(vec![141, 0], __th_4)
    } } else { (if (mty == "i8") { xa_be_x64_emit(vec![31, 0, 255], s4) } else { (if (mty == "i16") { xa_be_x64_emit(vec![31, 0, 65535], s4) } else { xa_be_x64_emit(vec![56, 0, 0], s4) }) }) });
    let s4c = xa_be_x64_emit(vec![3, 5, tmp2, 0], s4b);
    let s5 = (if al_truthy(&(is_cas)) { {
        let __th_1 = s4c;
        let __th_2 = xa_be_x64_emit(vec![22, 0, t2], __th_1);
        let __th_3 = xa_be_x64_emit(vec![5, "ne", lfail], __th_2);
        xa_be_x64_emit(vec![1, 0, t1], __th_3)
    } } else { (if al_truthy(&(is_xadd)) { {
        let __th_1 = s4c;
        xa_be_x64_emit(vec![23, 0, t1], __th_1)
    } } else { {
        let __th_1 = s4c;
        xa_be_x64_emit(vec![1, 0, t1], __th_1)
    } }) });
    let s5b = (if (mty == "b1") { xa_be_x64_emit(vec![31, 0, 1], s5) } else { (if (mty == "i8") { xa_be_x64_emit(vec![31, 0, 255], s5) } else { (if (mty == "i16") { xa_be_x64_emit(vec![31, 0, 65535], s5) } else { xa_be_x64_emit(vec![56, 0, 0], s5) }) }) });
    let s6 = {
        let __th_1 = s5b;
        let __th_2 = xa_be_x64_emit(vec![57, 0], __th_1);
        let __th_3 = xa_be_x64_emit(vec![2, 11, 5, tmp1], __th_2);
        let __th_4 = xa_be_x64_emit(vec![18, 0], __th_3);
        let __th_5 = xa_be_x64_emit(vec![2, 0, 5, tmp0], __th_4);
        let __th_6 = xa_be_x64_emit(vec![26, 11, 0], __th_5);
        let __th_7 = xa_be_x64_emit(vec![19, 0], __th_6);
        let __th_8 = xa_be_x64_emit(vec![25, 11, 0], __th_7);
        let __th_9 = xa_be_x64_emit(vec![2, 0, 5, tmp1], __th_8);
        let __th_10 = xa_be_x64_emit(vec![74, t0, 0, 11], __th_9);
        let __th_11 = xa_be_x64_emit(vec![5, "ne", lloop], __th_10);
        let __th_12 = xa_be_x64_emit(vec![4, 11, 1], __th_11);
        let __th_13 = xa_be_x64_emit(vec![3, 5, tmp3, 11], __th_12);
        let __th_14 = xa_be_x64_emit(vec![7, ldone], __th_13);
        let __th_15 = xa_be_x64_emit(vec![0, lfail], __th_14);
        let __th_16 = xa_be_x64_emit(vec![4, 11, 0], __th_15);
        let __th_17 = xa_be_x64_emit(vec![3, 5, tmp3, 11], __th_16);
        xa_be_x64_emit(vec![0, ldone], __th_17)
    };
    let s9 = (if al_truthy(&(save_rax)) { xa_be_x64_emit(vec![19, 0], s6) } else { s6 });
    let s10 = {
        let __th_1 = s9;
        let __th_2 = xa_be_x64_emit(vec![19, t2], __th_1);
        let __th_3 = xa_be_x64_emit(vec![19, t1], __th_2);
        let __th_4 = xa_be_x64_emit(vec![19, t0], __th_3);
        xa_be_x64_emit(vec![19, 1], __th_4)
    };
    let s11 = if d0_xloc.is_none() {
        s10
    } else {
        {
            let __th_1 = s10;
            let __th_2 = xa_be_x64_emit(vec![2, 11, 5, tmp2], __th_1);
            let __th_3 = xa_be_x64_wrap_reg_width(11, mty, true, __th_2);
            xa_be_x64_store_gpr(d0_xloc, 11, __th_3)
        }
    };
    if (!d1_xloc.is_none()) {
        let __th_1 = s11;
        let __th_2 = xa_be_x64_emit(vec![2, 11, 5, tmp3], __th_1);
        xa_be_x64_store_gpr(d1_xloc, 11, __th_2)
    } else {
        s11
    }
}

/// SIMD type helper: (list ety lanes eb tot-bytes)
pub fn xa_be_x64_vec_info(vty: Val) -> Val {
    if (pairp(vty) && al_eq(head(vty), sym("vec"))) {
        let ety = (nth(1, vty)).to_string();
        let lanes = nth(2, vty);
        let eb = xa_air_scalar_type_bytes(ety);
        vec![ety, lanes, eb, al_wrap((lanes * eb))]
    } else {
        vec!["f64", 2, 8, 16]
    }
}

/// Lower 128-bit (or sub-128-bit 4B/8B) vector memory loads into an XMM register or SIMD spill slot (a folded
/// displacement, xa-be-x64-vsib-fold-fn, rides on the final load). Uses reserved scratch r11 so no live GPR is spilled.
pub fn xa_be_x64_emit_v_load(d0_xloc: Val, d0_ty: Val, rem: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let vi = xa_be_x64_vec_info(d0_ty);
    let tb = nth(3, vi);
    let dx = xa_be_x64_op_xmm_id(d0_xloc);
    let tx = (if (dx >= 0) { dx } else { xa_be_x64_pick_xmm_temp(fr, None) });
    let tmp0 = xa_be_x64_fr_tmp0(fr);
    let d = xa_be_x64_v_ext_disp(tail(tail(rem)));
    let s0 = (if (dx < 0) { xa_be_x64_emit_xmm_tmp_save_op(fr, 98, tmp0, tx, st) } else { st });
    let s1 = {
        let __th_1 = s0;
        let __th_2 = xa_be_x64_emit_addr_add(11, nth(0, rem), nth(1, rem), loc_map, vmap, fr, data_map, __th_1);
        let __th_3 = xa_be_x64_emit(
            (if (tb <= 4) { vec![114, tx, 11, d] } else { (if (tb <= 8) { vec![95, tx, 11, d] } else { vec![97, tx, 11, d] }) }),
            __th_2
        );
        xa_be_x64_store_xmm(d0_xloc, tx, fr, __th_3)
    };
    if (dx < 0) {
        xa_be_x64_emit_xmm_tmp_rest_op(fr, 97, tx, tmp0, s1)
    } else {
        s1
    }
}

/// Lower 128-bit (or sub-128-bit 4B/8B) vector memory stores from an XMM operand (with any folded displacement).
/// Loads the value into `tx` before computing the address into reserved scratch `r11` so no live GPR is spilled.
pub fn xa_be_x64_emit_v_store(vty: Val, rem: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let vi = xa_be_x64_vec_info(vty);
    let tb = nth(3, vi);
    let tx = xa_be_x64_pick_xmm_temp(fr, None);
    let tmp0 = xa_be_x64_fr_tmp0(fr);
    let d = xa_be_x64_v_ext_disp(tail(tail(tail(rem))));
    let __th_1 = st;
    let __th_2 = xa_be_x64_emit_xmm_tmp_save_op(fr, 98, tmp0, tx, __th_1);
    let __th_3 = xa_be_x64_load_op_xmm(nth(2, rem), tx, loc_map, vmap, fr, data_map, __th_2);
    let __th_4 = xa_be_x64_emit_addr_add(11, nth(0, rem), nth(1, rem), loc_map, vmap, fr, data_map, __th_3);
    let __th_5 = xa_be_x64_emit(
        (if (tb <= 4) { vec![115, 11, d, tx] } else { (if (tb <= 8) { vec![96, 11, d, tx] } else { vec![98, 11, d, tx] }) }),
        __th_4
    );
    xa_be_x64_emit_xmm_tmp_rest_op(fr, 97, tx, tmp0, __th_5)
}

/// Precompute the 64-bit replicated lane pattern for a compile-time integer v.broadcast constant (i8/i16/i32/i64).
/// Returns a signed two's-complement i64 suitable for opcode 4 (mov-ri / movabs), or nil for non-integer lanes.
pub fn xa_be_x64_const_bcast_rep64(ety: Val, imm: Val) -> Val {
    if (ety == "i8") {
        let c = al_mod(imm, 256);
        if (c == 0) {
            0
        } else {
            xa_be_x64_u64_to_i64((c * 72340172838076673))
        }
    } else if (ety == "i16") {
        let c = al_mod(imm, 65536);
        if (c == 0) {
            0
        } else {
            xa_be_x64_u64_to_i64((c * 281479271743489))
        }
    } else if (ety == "i32") {
        let c = al_mod(imm, 4294967296);
        if (c == 0) {
            0
        } else {
            xa_be_x64_u64_to_i64((c * 4294967297))
        }
    } else if (ety == "i64") {
        let c = al_mod(imm, 18446744073709551616i128);
        if (c == 0) {
            0
        } else {
            xa_be_x64_u64_to_i64(c)
        }
    } else {
        None
    }
}

/// Emit a deduplicated 16-byte static data constant and load it into `tx` via single-instruction RIP-relative `movdqu`,
/// avoiding `lea r11`, `r11` clobber, 10-byte `movabsq`, GPR->XMM crossing, and `punpcklqdq`.
// local
fn xa_be_x64_emit_const_v16_load(rep64: Val, tx: Val, st: Val) -> Val {
    xa_be_x64_emit_pool_v16_load(rep64, rep64, "xbx_vb16_", tx, st)
}

/// Lower v.broadcast by replicating a scalar across all 128-bit XMM lanes (movddup, shifts+punpcklqdq, or byte-splat multiply).
pub fn xa_be_x64_emit_v_broadcast(d0_xloc: Val, d0_ty: Val, src_op: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let vi = xa_be_x64_vec_info(d0_ty);
    let ety = nth(0, vi);
    let dx = xa_be_x64_op_xmm_id(d0_xloc);
    let tx = (if (dx >= 0) { dx } else { xa_be_x64_pick_xmm_temp(fr, None) });
    let tmp0 = xa_be_x64_fr_tmp0(fr);
    let tmp1 = xa_be_x64_fr_tmp1(fr);
    let const_rep = if al_eq(xa_air_v_op_tag(src_op), sym("imm-i")) {
        xa_be_x64_const_bcast_rep64(ety, xa_air_v_op_arg1(src_op))
    } else {
        None
    };
    let s0 = (if (dx < 0) { xa_be_x64_emit(vec![98, 5, tmp0, tx], st) } else { st });
    let s1 = (if (ety == "f64") { {
        let __th_1 = s0;
        let __th_2 = xa_be_x64_load_op_xmm(src_op, tx, loc_map, vmap, fr, data_map, __th_1);
        xa_be_x64_emit(vec![101, tx, tx], __th_2)
    } } else { (if (ety == "f32") { {
        let t0 = xa_be_x64_pick_gpr_temp(None);
        let __th_1 = s0;
        let __th_2 = xa_be_x64_emit(vec![3, 5, tmp1, t0], __th_1);
        let __th_3 = xa_be_x64_load_op_xmm_typed(src_op, "f32", tx, loc_map, vmap, fr, data_map, __th_2);
        let __th_4 = xa_be_x64_emit(vec![80, 11, tx], __th_3);
        let __th_5 = xa_be_x64_emit(vec![56, 11, 11], __th_4);
        let __th_6 = xa_be_x64_emit(vec![1, t0, 11], __th_5);
        let __th_7 = xa_be_x64_emit(vec![34, t0, 32], __th_6);
        let __th_8 = xa_be_x64_emit(vec![25, 11, t0], __th_7);
        let __th_9 = xa_be_x64_emit(vec![79, tx, 11], __th_8);
        let __th_10 = xa_be_x64_emit(vec![85, tx, tx], __th_9);
        xa_be_x64_emit(vec![2, t0, 5, tmp1], __th_10)
    } } else { (if (!const_rep.is_none()) { if (const_rep == 0) {
        xa_be_x64_emit(vec![168, tx, tx], s0)
    } else {
        xa_be_x64_emit_const_v16_load(const_rep, tx, s0)
    } } else { (if (ety == "i64") { {
        let __th_1 = s0;
        let __th_2 = xa_be_x64_load_op_gpr(src_op, 11, loc_map, vmap, fr, None, data_map, __th_1);
        let __th_3 = xa_be_x64_emit(vec![79, tx, 11], __th_2);
        xa_be_x64_emit(vec![85, tx, tx], __th_3)
    } } else { (if (ety == "i32") { {
        let t0 = xa_be_x64_pick_gpr_temp(None);
        let __th_1 = s0;
        let __th_2 = xa_be_x64_emit(vec![3, 5, tmp1, t0], __th_1);
        let __th_3 = xa_be_x64_load_op_gpr(src_op, 11, loc_map, vmap, fr, None, data_map, __th_2);
        let __th_4 = xa_be_x64_emit(vec![56, 11, 11], __th_3);
        let __th_5 = xa_be_x64_emit(vec![1, t0, 11], __th_4);
        let __th_6 = xa_be_x64_emit(vec![34, t0, 32], __th_5);
        let __th_7 = xa_be_x64_emit(vec![25, 11, t0], __th_6);
        let __th_8 = xa_be_x64_emit(vec![79, tx, 11], __th_7);
        let __th_9 = xa_be_x64_emit(vec![85, tx, tx], __th_8);
        xa_be_x64_emit(vec![2, t0, 5, tmp1], __th_9)
    } } else { {
        let t0 = xa_be_x64_pick_gpr_temp(None);
        let mask = (if (ety == "i16") { 65535 } else { 255 });
        let mul_k = (if (ety == "i16") { 281479271743489 } else { 72340172838076673 });
        let __th_1 = s0;
        let __th_2 = xa_be_x64_emit(vec![3, 5, tmp1, t0], __th_1);
        let __th_3 = xa_be_x64_load_op_gpr(src_op, 11, loc_map, vmap, fr, None, data_map, __th_2);
        let __th_4 = xa_be_x64_emit(vec![31, 11, mask], __th_3);
        let __th_5 = xa_be_x64_emit(vec![4, t0, mul_k], __th_4);
        let __th_6 = xa_be_x64_emit(vec![37, 11, t0], __th_5);
        let __th_7 = xa_be_x64_emit(vec![79, tx, 11], __th_6);
        let __th_8 = xa_be_x64_emit(vec![85, tx, tx], __th_7);
        xa_be_x64_emit(vec![2, t0, 5, tmp1], __th_8)
    } }) }) }) }) });
    let s2 = xa_be_x64_store_xmm(d0_xloc, tx, fr, s1);
    if (dx < 0) {
        xa_be_x64_emit(vec![97, tx, 5, tmp0], s2)
    } else {
        s2
    }
}

/// Sign-extend rax (0) and r11 (11) to lane width `ety` and compute signed `rax > r11` as -1 / 0 in rax.
// local
fn xa_be_x64_simd_int_cmpgt(ety: Val, st: Val) -> Val {
    let sh = (if (ety == "i8") { 56 } else { (if (ety == "i16") { 48 } else { (if (ety == "i32") { 32 } else { 0 }) }) });
    let s0 = if (sh > 0) {
        {
            let __th_1 = st;
            let __th_2 = xa_be_x64_emit(vec![34, 0, sh], __th_1);
            let __th_3 = xa_be_x64_emit(vec![36, 0, sh], __th_2);
            let __th_4 = xa_be_x64_emit(vec![34, 11, sh], __th_3);
            xa_be_x64_emit(vec![36, 11, sh], __th_4)
        }
    } else {
        st
    };
    let __th_1 = s0;
    let __th_2 = xa_be_x64_emit(vec![22, 0, 11], __th_1);
    let __th_3 = xa_be_x64_emit(vec![4, 0, 0], __th_2);
    let __th_4 = xa_be_x64_emit(vec![4, 11, -1], __th_3);
    xa_be_x64_emit(vec![76, "g", 0, 11], __th_4)
}

/// Emit scalar emulation for one SIMD lane (f32, f64 or integer i8/i16/i32/i64) operating in tmp0/tmp1/tmp2; an op
/// the lane type has no emulation for fails closed instead of falling into another op's sequence.
pub fn xa_be_x64_simd_lane_step(opstr: Val, ety: Val, off: Val, tmp0: Val, tmp1: Val, tmp2: Val, tx: Val, t2: Val, st: Val) -> Val {
    let d_a = al_wrap((tmp0 + off));
    let d_b = al_wrap((tmp1 + off));
    let d_c = al_wrap((tmp2 + off));
    let fopc = xa_be_x64_simd_flt_lane_opc(opstr, ety);
    if (!fopc.is_none()) {
        xa_be_x64_simd_flt_lane_binop(fopc, ety, d_a, d_b, tx, t2, st)
    } else if (ety == "f64") {
        panic!("{}", concat("x64 SIMD: no f64 lane emulation for ", opstr));
    } else if (ety == "f32") {
        if (opstr == "v.fma") {
            let __th_1 = st;
            let __th_2 = xa_be_x64_emit(vec![114, tx, 5, d_a], __th_1);
            let __th_3 = xa_be_x64_emit(vec![114, t2, 5, d_b], __th_2);
            let __th_4 = xa_be_x64_emit(vec![116, tx, tx], __th_3);
            let __th_5 = xa_be_x64_emit(vec![116, t2, t2], __th_4);
            let __th_6 = xa_be_x64_emit(vec![88, tx, t2], __th_5);
            let __th_7 = xa_be_x64_emit(vec![114, t2, 5, d_c], __th_6);
            let __th_8 = xa_be_x64_emit(vec![116, t2, t2], __th_7);
            let __th_9 = xa_be_x64_emit(vec![86, tx, t2], __th_8);
            let __th_10 = xa_be_x64_emit(vec![117, tx, tx], __th_9);
            xa_be_x64_emit(vec![115, 5, d_a, tx], __th_10)
        } else if ((opstr == "v.cmpeq") || (opstr == "v.cmpgt")) {
            let lf_r = xa_be_x64_new_lbl(".Lvf32cf_", st);
            let lf = head(lf_r);
            let ldn_r = xa_be_x64_new_lbl(".Lvf32cd_", tail(lf_r));
            let ldn = head(ldn_r);
            let s0 = {
                let __th_1 = tail(ldn_r);
                let __th_2 = xa_be_x64_emit(vec![114, tx, 5, d_a], __th_1);
                let __th_3 = xa_be_x64_emit(vec![114, t2, 5, d_b], __th_2);
                let __th_4 = xa_be_x64_emit(vec![116, tx, tx], __th_3);
                let __th_5 = xa_be_x64_emit(vec![116, t2, t2], __th_4);
                xa_be_x64_emit(vec![91, tx, t2], __th_5)
            };
            let s1 = if (opstr == "v.cmpgt") {
                xa_be_x64_emit(vec![5, "be", lf], s0)
            } else {
                {
                    let __th_1 = s0;
                    let __th_2 = xa_be_x64_emit(vec![5, "b", lf], __th_1);
                    xa_be_x64_emit(vec![5, "ne", lf], __th_2)
                }
            };
            let __th_1 = s1;
            let __th_2 = xa_be_x64_emit(vec![4, 11, -1], __th_1);
            let __th_3 = xa_be_x64_emit(vec![7, ldn], __th_2);
            let __th_4 = xa_be_x64_emit(vec![0, lf], __th_3);
            let __th_5 = xa_be_x64_emit(vec![4, 11, 0], __th_4);
            let __th_6 = xa_be_x64_emit(vec![0, ldn], __th_5);
            xa_be_x64_emit(vec![136, 5, d_a, 11], __th_6)
        } else {
            panic!("{}", concat("x64 SIMD: no f32 lane emulation for ", opstr));
        }
    } else {
        let ld_ins = (if (ety == "i8") { 38 } else { (if (ety == "i32") { 135 } else { 2 }) });
        let s1 = if (ety == "i16") {
            {
                let __th_1 = st;
                let __th_2 = xa_be_x64_emit(vec![38, 0, 5, d_a], __th_1);
                let __th_3 = xa_be_x64_emit(vec![38, 11, 5, al_wrap((d_a + 1))], __th_2);
                let __th_4 = xa_be_x64_emit(vec![34, 11, 8], __th_3);
                xa_be_x64_emit(vec![25, 0, 11], __th_4)
            }
        } else {
            xa_be_x64_emit(vec![ld_ins, 0, 5, d_a], st)
        };
        let s2 = if (ety == "i16") {
            {
                let __th_1 = s1;
                let __th_2 = xa_be_x64_emit(vec![38, 11, 5, d_b], __th_1);
                let __th_3 = xa_be_x64_emit(vec![18, 0], __th_2);
                let __th_4 = xa_be_x64_emit(vec![38, 0, 5, al_wrap((d_b + 1))], __th_3);
                let __th_5 = xa_be_x64_emit(vec![34, 0, 8], __th_4);
                let __th_6 = xa_be_x64_emit(vec![25, 11, 0], __th_5);
                xa_be_x64_emit(vec![19, 0], __th_6)
            }
        } else {
            xa_be_x64_emit(vec![ld_ins, 11, 5, d_b], s1)
        };
        let s3 = (if (opstr == "v.add") { xa_be_x64_emit(vec![23, 0, 11], s2) } else { (if (opstr == "v.sub") { xa_be_x64_emit(vec![24, 0, 11], s2) } else { (if (opstr == "v.mul") { xa_be_x64_emit(vec![37, 0, 11], s2) } else { (if (opstr == "v.fma") { {
            let s3a = xa_be_x64_emit(vec![37, 0, 11], s2);
            if (ety == "i16") {
                let __th_1 = s3a;
                let __th_2 = xa_be_x64_emit(vec![38, 11, 5, d_c], __th_1);
                let __th_3 = xa_be_x64_emit(vec![23, 0, 11], __th_2);
                let __th_4 = xa_be_x64_emit(vec![38, 11, 5, al_wrap((d_c + 1))], __th_3);
                let __th_5 = xa_be_x64_emit(vec![34, 11, 8], __th_4);
                xa_be_x64_emit(vec![23, 0, 11], __th_5)
            } else {
                let __th_1 = s3a;
                let __th_2 = xa_be_x64_emit(vec![ld_ins, 11, 5, d_c], __th_1);
                xa_be_x64_emit(vec![23, 0, 11], __th_2)
            }
        } } else { (if (opstr == "v.cmpgt") { xa_be_x64_simd_int_cmpgt(ety, s2) } else { (if ((opstr == "v.min") || (opstr == "v.max")) { xa_be_x64_simd_int_minmax(opstr, ety, s2) } else { (if (opstr == "v.cmpeq") { {
            let __th_1 = s2;
            let __th_2 = xa_be_x64_emit(vec![22, 0, 11], __th_1);
            let __th_3 = xa_be_x64_emit(vec![4, 0, 0], __th_2);
            let __th_4 = xa_be_x64_emit(vec![4, 11, -1], __th_3);
            xa_be_x64_emit(vec![76, "e", 0, 11], __th_4)
        } } else { panic!("{}", concat("x64 SIMD: no integer lane emulation for ", opstr)) }) }) }) }) }) }) });
        if (ety == "i8") {
            xa_be_x64_emit(vec![39, 5, d_a, 0], s3)
        } else if (ety == "i16") {
            let __th_1 = s3;
            let __th_2 = xa_be_x64_emit(vec![39, 5, d_a, 0], __th_1);
            let __th_3 = xa_be_x64_emit(vec![35, 0, 8], __th_2);
            xa_be_x64_emit(vec![39, 5, al_wrap((d_a + 1)), 0], __th_3)
        } else if (ety == "i32") {
            xa_be_x64_emit(vec![136, 5, d_a, 0], s3)
        } else {
            xa_be_x64_emit(vec![3, 5, d_a, 0], s3)
        }
    }
}

/// Unroll scalar lane-by-lane emulation for SIMD ops without a baseline SSE2 instruction (e.g. v.cmpeq f64, i32/f32 ops).
pub fn xa_be_x64_simd_lane_loop(opstr: Val, ety: Val, idx: Val, lanes: Val, eb: Val, tmp0: Val, tmp1: Val, tmp2: Val, tx: Val, t2: Val, st: Val) -> Val {
    if (idx >= lanes) {
        st
    } else {
        let off = al_wrap((idx * eb));
        let st1 = if ((ety == "f64") && ((opstr == "v.cmpeq") || (opstr == "v.cmpgt"))) {
            {
                let lf_r = xa_be_x64_new_lbl(".Lvf64cf_", st);
                let lf = head(lf_r);
                let ldn_r = xa_be_x64_new_lbl(".Lvf64cd_", tail(lf_r));
                let ldn = head(ldn_r);
                let s0 = {
                    let __th_1 = tail(ldn_r);
                    let __th_2 = xa_be_x64_emit(vec![95, tx, 5, al_wrap((tmp0 + off))], __th_1);
                    let __th_3 = xa_be_x64_emit(vec![95, t2, 5, al_wrap((tmp1 + off))], __th_2);
                    xa_be_x64_emit(vec![91, tx, t2], __th_3)
                };
                let s1 = if (opstr == "v.cmpgt") {
                    xa_be_x64_emit(vec![5, "be", lf], s0)
                } else {
                    {
                        let __th_1 = s0;
                        let __th_2 = xa_be_x64_emit(vec![5, "b", lf], __th_1);
                        xa_be_x64_emit(vec![5, "ne", lf], __th_2)
                    }
                };
                let __th_1 = s1;
                let __th_2 = xa_be_x64_emit(vec![4, 11, -1], __th_1);
                let __th_3 = xa_be_x64_emit(vec![7, ldn], __th_2);
                let __th_4 = xa_be_x64_emit(vec![0, lf], __th_3);
                let __th_5 = xa_be_x64_emit(vec![4, 11, 0], __th_4);
                let __th_6 = xa_be_x64_emit(vec![0, ldn], __th_5);
                xa_be_x64_emit(vec![3, 5, al_wrap((tmp0 + off)), 11], __th_6)
            }
        } else {
            xa_be_x64_simd_lane_step(opstr, ety, off, tmp0, tmp1, tmp2, tx, t2, st)
        };
        xa_be_x64_simd_lane_loop(opstr, ety, al_wrap((idx + 1)), lanes, eb, tmp0, tmp1, tmp2, tx, t2, st1)
    }
}

/// Spill vector inputs into tmp0..tmp2, run scalar lane-by-lane emulation, and reload the 128-bit result.
pub fn xa_be_x64_emit_v_lane_op(opstr: Val, d0_xloc: Val, vty: Val, op_a: Val, op_b: Val, op_c: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let vi = xa_be_x64_vec_info(vty);
    let ety = nth(0, vi);
    let lanes = nth(1, vi);
    let eb = nth(2, vi);
    let tmp0 = xa_be_x64_fr_tmp0(fr);
    let tmp1 = xa_be_x64_fr_tmp1(fr);
    let tmp2 = xa_be_x64_fr_tmp2(fr);
    let bx = if ((!op_b.is_none()) && al_eq(xa_air_v_op_tag(op_b), sym("var"))) {
        xa_be_x64_op_xmm_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_b), loc_map, vmap, fr))
    } else {
        -1
    };
    let cx = if ((!op_c.is_none()) && al_eq(xa_air_v_op_tag(op_c), sym("var"))) {
        xa_be_x64_op_xmm_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_c), loc_map, vmap, fr))
    } else {
        -1
    };
    let tx = xa_be_x64_pick_xmm_temp(fr, vec![bx, cx]);
    let t2 = xa_be_x64_pick_xmm_temp(fr, vec![tx, bx, cx]);
    let is_fl = ((ety == "f64") || (ety == "f32"));
    let s0 = {
        let __th_1 = st;
        let __th_2 = xa_be_x64_emit(vec![12, 4, 32], __th_1);
        let __th_3 = xa_be_x64_emit(vec![98, 4, 0, tx], __th_2);
        xa_be_x64_emit(vec![98, 4, 16, t2], __th_3)
    };
    let s1 = (if al_truthy(&(is_fl)) { s0 } else { xa_be_x64_emit(vec![18, 0], s0) });
    let s2 = {
        let __th_1 = s1;
        let __th_2 = xa_be_x64_load_op_xmm(op_a, tx, loc_map, vmap, fr, data_map, __th_1);
        let __th_3 = xa_be_x64_emit(vec![98, 5, tmp0, tx], __th_2);
        let __th_4 = xa_be_x64_load_op_xmm(op_b, tx, loc_map, vmap, fr, data_map, __th_3);
        xa_be_x64_emit(vec![98, 5, tmp1, tx], __th_4)
    };
    let s3 = if op_c.is_none() {
        s2
    } else {
        {
            let __th_1 = s2;
            let __th_2 = xa_be_x64_load_op_xmm(op_c, tx, loc_map, vmap, fr, data_map, __th_1);
            xa_be_x64_emit(vec![98, 5, tmp2, tx], __th_2)
        }
    };
    let s4 = xa_be_x64_simd_lane_loop(opstr, ety, 0, lanes, eb, tmp0, tmp1, tmp2, tx, t2, s3);
    let s5 = (if al_truthy(&(is_fl)) { s4 } else { xa_be_x64_emit(vec![19, 0], s4) });
    let s6 = {
        let __th_1 = s5;
        let __th_2 = xa_be_x64_emit(vec![97, t2, 4, 16], __th_1);
        let __th_3 = xa_be_x64_emit(vec![97, tx, 4, 0], __th_2);
        xa_be_x64_emit(vec![11, 4, 32], __th_3)
    };
    let dx = xa_be_x64_op_xmm_id(d0_xloc);
    if (dx >= 0) {
        xa_be_x64_emit(vec![97, dx, 5, tmp0], s6)
    } else {
        xa_be_x64_mov_xloc(d0_xloc, cons(sym("mem-simd"), tmp0), fr, s6)
    }
}

/// Lower v.add, v.sub, v.mul, v.min, v.max, v.cmpeq, v.cmpgt using native SSE2 when available, else lane emulation.
pub fn xa_be_x64_emit_v_binop(opstr: Val, d0_xloc: Val, args: Val, valtbl: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let op_a = nth(0, args);
    let op_b = nth(1, args);
    let vty = xa_air_v_op_type(op_a, valtbl);
    let vi = xa_be_x64_vec_info(vty);
    let ety = nth(0, vi);
    let tb = nth(3, vi);
    let opc = (if (tb == 16) { xa_be_x64_v_binop_opc_16(opstr, ety) } else { None });
    if (!opc.is_none()) {
        xa_be_x64_emit_xmm_binop_ex(opc, d0_xloc, op_a, op_b, loc_map, vmap, fr, data_map, st, (if al_truthy(&(xa_be_x64_v_float_p(ety))) { ety } else { "i64" }), None, true)
    } else {
        xa_be_x64_emit_v_lane_op(opstr, d0_xloc, vty, op_a, op_b, None, loc_map, vmap, fr, data_map, st)
    }
}

/// Find an allocated XMM operand, or report that it needs materialization.
pub fn xa_be_x64_op_xmm_reg(op: Val, loc_map: Val, vmap: Val, fr: Val) -> Val {
    if al_eq(xa_air_v_op_tag(op), sym("var")) {
        xa_be_x64_op_xmm_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op), loc_map, vmap, fr))
    } else {
        -1
    }
}

/// Preserve borrowed XMM/YMM temporaries around VEX ops, using 8-byte movsd when the function has no SIMD.
// local
fn xa_be_x64_fpx_save(xs: Val, off: Val, save: Val, fr: Val, st: Val) -> Val {
    if xs.is_none() {
        st
    } else {
        let simd = xa_be_x64_fr_has_simd(fr);
        let step = (if al_truthy(&(simd)) { 32 } else { 16 });
        let ins = (if al_truthy(&(simd)) { (if al_truthy(&(save)) { vec![128, 4, off, head(xs)] } else { vec![127, head(xs), 4, off] }) } else { (if al_truthy(&(save)) { vec![96, 4, off, head(xs)] } else { vec![95, head(xs), 4, off] }) });
        xa_be_x64_fpx_save(tail(xs), al_wrap((off + step)), save, fr, xa_be_x64_emit(ins, st))
    }
}

/// F16C widens the low four half lanes; a legacy shuffle selects lanes 4..7 without modifying the input.
// local
fn xa_be_x64_f16_widen(vec_p: Val, dst: Val, a: Val, hi: Val, lm: Val, vm: Val, fr: Val, dm: Val, st: Val) -> Val {
    let dx = xa_be_x64_op_xmm_id(dst);
    let r = (if (dx >= 0) { dx } else { xa_be_x64_pick_xmm_temp(fr, None) });
    let saved = (if ((dx < 0) && (!(al_truthy(&(xa_be_x64_xmm_free_p(fr, r)))))) { vec![r] } else { None });
    let nb = (if al_truthy(&(xa_be_x64_fr_has_simd(fr))) { 32 } else { 16 });
    let s = if al_truthy(&(saved)) {
        {
            let __th_1 = st;
            let __th_2 = xa_be_x64_emit(vec![12, 4, nb], __th_1);
            xa_be_x64_fpx_save(saved, 0, true, fr, __th_2)
        }
    } else {
        st
    };
    let v = if al_truthy(&(vec_p)) {
        xa_be_x64_load_op_xmm(a, r, lm, vm, fr, dm, s)
    } else {
        {
            let __th_1 = s;
            let __th_2 = xa_be_x64_load_op_gpr(a, 11, lm, vm, fr, None, dm, __th_1);
            let __th_3 = xa_be_x64_emit(vec![31, 11, 65535], __th_2);
            xa_be_x64_emit(vec![79, r, 11], __th_3)
        }
    };
    let o = {
        let __th_1 = (if al_truthy(&(hi)) { xa_be_x64_emit(vec![155, r, r, 238], v) } else { v });
        let __th_2 = xa_be_x64_emit(vec![225, r, r], __th_1);
        xa_be_x64_store_xmm(dst, r, fr, __th_2)
    };
    if al_truthy(&(saved)) {
        let __th_1 = o;
        let __th_2 = xa_be_x64_fpx_save(saved, 0, None, fr, __th_1);
        xa_be_x64_emit(vec![11, 4, nb], __th_2)
    } else {
        o
    }
}

/// Narrow one lane and canonicalize every half NaN in the integer domain, ignoring the converted NaN's sign/payload.
// local
fn xa_be_x64_f16_narrow_s(dst: Val, x: Val, lm: Val, vm: Val, fr: Val, dm: Val, st: Val) -> Val {
    let r = xa_be_x64_pick_xmm_temp(fr, None);
    let saved = (if al_truthy(&(xa_be_x64_xmm_free_p(fr, r))) { None } else { vec![r] });
    let nb = (if al_truthy(&(xa_be_x64_fr_has_simd(fr))) { 32 } else { 16 });
    let nan = xa_be_x64_new_lbl(".Lf16nan_", st);
    let done = xa_be_x64_new_lbl(".Lf16ok_", tail(nan));
    let s0 = if al_truthy(&(saved)) {
        {
            let __th_1 = tail(done);
            let __th_2 = xa_be_x64_emit(vec![12, 4, nb], __th_1);
            xa_be_x64_fpx_save(saved, 0, true, fr, __th_2)
        }
    } else {
        tail(done)
    };
    let s1 = {
        let __th_1 = s0;
        let __th_2 = xa_be_x64_load_op_xmm_typed(x, "f32", r, lm, vm, fr, dm, __th_1);
        let __th_3 = xa_be_x64_emit(vec![80, 11, r], __th_2);
        let __th_4 = xa_be_x64_emit(vec![56, 11, 11], __th_3);
        let __th_5 = xa_be_x64_emit(vec![79, r, 11], __th_4);
        let __th_6 = xa_be_x64_emit(vec![226, r, r, 0], __th_5);
        let __th_7 = xa_be_x64_emit(vec![80, 11, r], __th_6);
        let __th_8 = xa_be_x64_emit(vec![31, 11, 65535], __th_7);
        let __th_9 = xa_be_x64_emit(vec![10, 11, 64512], __th_8);
        let __th_10 = xa_be_x64_emit(vec![5, "a", head(nan)], __th_9);
        let __th_11 = xa_be_x64_emit(vec![10, 11, 32768], __th_10);
        let __th_12 = xa_be_x64_emit(vec![5, "ae", head(done)], __th_11);
        let __th_13 = xa_be_x64_emit(vec![10, 11, 31744], __th_12);
        let __th_14 = xa_be_x64_emit(vec![5, "be", head(done)], __th_13);
        let __th_15 = xa_be_x64_emit(vec![0, head(nan)], __th_14);
        let __th_16 = xa_be_x64_emit(vec![4, 11, 32256], __th_15);
        let __th_17 = xa_be_x64_emit(vec![0, head(done)], __th_16);
        xa_be_x64_store_gpr(dst, 11, __th_17)
    };
    if al_truthy(&(saved)) {
        let __th_1 = s1;
        let __th_2 = xa_be_x64_fpx_save(saved, 0, None, fr, __th_1);
        xa_be_x64_emit(vec![11, 4, nb], __th_2)
    } else {
        s1
    }
}

/// Convert the two halves with RNE and blend in the positive canonical NaN using packed unordered masks.
// local
fn xa_be_x64_f16_narrow_v(dst: Val, lo: Val, hi: Val, lm: Val, vm: Val, fr: Val, dm: Val, st: Val) -> Val {
    let avoid = vec![
        xa_be_x64_op_xmm_id(dst),
        xa_be_x64_v_op_xid(lo, lm, vm, fr),
        xa_be_x64_v_op_xid(hi, lm, vm, fr)
    ];
    let a = xa_be_x64_sdot_temp(avoid);
    let b = xa_be_x64_sdot_temp(cons(a, avoid));
    let m = xa_be_x64_sdot_temp(cons(b, cons(a, avoid)));
    let n = xa_be_x64_sdot_temp(cons(m, cons(b, cons(a, avoid))));
    let xs = vec![a, b, m, n];
    let __th_1 = st;
    let __th_2 = xa_be_x64_emit(vec![12, 4, 128], __th_1);
    let __th_3 = xa_be_x64_fpx_save(xs, 0, true, fr, __th_2);
    let __th_4 = xa_be_x64_load_op_xmm(lo, m, lm, vm, fr, dm, __th_3);
    let __th_5 = xa_be_x64_load_op_xmm(hi, n, lm, vm, fr, dm, __th_4);
    let __th_6 = xa_be_x64_emit(vec![226, a, m, 0], __th_5);
    let __th_7 = xa_be_x64_emit(vec![226, b, n, 0], __th_6);
    let __th_8 = xa_be_x64_emit(vec![85, a, b], __th_7);
    let __th_9 = xa_be_x64_emit(vec![223, m, m, 3], __th_8);
    let __th_10 = xa_be_x64_emit(vec![223, n, n, 3], __th_9);
    let __th_11 = xa_be_x64_emit(vec![222, m, n], __th_10);
    let __th_12 = xa_be_x64_emit(vec![4, 11, 9079395389357981184], __th_11);
    let __th_13 = xa_be_x64_emit(vec![79, b, 11], __th_12);
    let __th_14 = xa_be_x64_emit(vec![85, b, b], __th_13);
    let __th_15 = xa_be_x64_emit(vec![195, b, m], __th_14);
    let __th_16 = xa_be_x64_emit(vec![224, m, a], __th_15);
    let __th_17 = xa_be_x64_emit(vec![83, m, b], __th_16);
    let __th_18 = xa_be_x64_store_xmm(dst, m, fr, __th_17);
    let __th_19 = xa_be_x64_fpx_save(xs, 0, None, fr, __th_18);
    xa_be_x64_emit(vec![11, 4, 128], __th_19)
}

/// Select only the hot, feature-marked FP16 forms; the other arm has already become an ordinary runtime call.
pub fn xa_be_x64_emit_f16(ins: Val, dst: Val, lm: Val, vm: Val, fr: Val, dm: Val, st: Val) -> Val {
    let op = xa_air_inst_op(ins);
    let args = xa_air_inst_args(ins);
    xa_be_x64_fpx_require(ins, "f16c");
    if (op == "l.f16.widen") {
        xa_be_x64_f16_widen(None, dst, head(args), None, lm, vm, fr, dm, st)
    } else if (op == "l.f16.narrow") {
        xa_be_x64_f16_narrow_s(dst, head(args), lm, vm, fr, dm, st)
    } else if (op == "v.f16.widen") {
        xa_be_x64_f16_widen(true, dst, head(args), (nth(1, args) == vec![sym("imm-i"), 1]), lm, vm, fr, dm, st)
    } else {
        xa_be_x64_f16_narrow_v(dst, head(args), nth(1, args), lm, vm, fr, dm, st)
    }
}

/// Use a negated-product FMA for scalar subtraction so input NaN signs are not changed before propagation.
pub fn xa_be_x64_emit_hw_fma_ex(packed_p: Val, sub_p: Val, ety: Val, dst: Val, op_a: Val, op_b: Val, op_c: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let dx = xa_be_x64_op_xmm_id(dst);
    let ax = xa_be_x64_op_xmm_reg(op_a, loc_map, vmap, fr);
    let bx = xa_be_x64_op_xmm_reg(op_b, loc_map, vmap, fr);
    let cx = xa_be_x64_op_xmm_reg(op_c, loc_map, vmap, fr);
    let rd = (if (dx >= 0) { dx } else { xa_be_x64_pick_xmm_temp(fr, vec![ax, bx, cx]) });
    let forbid = vec![rd, ax, bx, cx];
    let save_a = ((ax < 0) || ((ax == rd) && (!(cx == rd))));
    let ra = (if al_truthy(&(save_a)) { xa_be_x64_pick_xmm_temp(fr, forbid) } else { ax });
    let same_ab = (if al_truthy(&(save_a)) { (op_a == op_b) } else { None });
    let save_b = ((!al_truthy(&(same_ab))) && ((bx < 0) || ((bx == rd) && (!(cx == rd)))));
    let rb = (if al_truthy(&(same_ab)) { ra } else { (if al_truthy(&(save_b)) { xa_be_x64_pick_xmm_temp(fr, cons(ra, forbid)) } else { bx }) });
    let saved = xa_append_fast(
        (if ((dx < 0) && (!(al_truthy(&(xa_be_x64_xmm_free_p(fr, rd)))))) { vec![rd] } else { None }),
        xa_append_fast(
            if (al_truthy(&(save_a)) && (!(al_truthy(&(xa_be_x64_xmm_free_p(fr, ra)))))) {
                vec![ra]
            } else {
                None
            },
            if (al_truthy(&(save_b)) && (!(al_truthy(&(xa_be_x64_xmm_free_p(fr, rb)))))) {
                vec![rb]
            } else {
                None
            }
        )
    );
    let nb = al_wrap((xa_list_len(saved) * (if al_truthy(&(xa_be_x64_fr_has_simd(fr))) { 32 } else { 16 })));
    let s0 = if al_truthy(&(saved)) {
        {
            let __th_1 = st;
            let __th_2 = xa_be_x64_emit(vec![12, 4, nb], __th_1);
            xa_be_x64_fpx_save(saved, 0, true, fr, __th_2)
        }
    } else {
        st
    };
    let s1 = if al_truthy(&(save_a)) {
        xa_be_x64_load_op_xmm_typed(op_a, ety, ra, loc_map, vmap, fr, data_map, s0)
    } else {
        s0
    };
    let s2 = if al_truthy(&(save_b)) {
        xa_be_x64_load_op_xmm_typed(op_b, ety, rb, loc_map, vmap, fr, data_map, s1)
    } else {
        s1
    };
    let opc = (if al_truthy(&(packed_p)) { (if (ety == "f32") { 125 } else { 110 }) } else { (if al_truthy(&(sub_p)) { (if (ety == "f32") { 216 } else { 215 }) } else { (if (ety == "f32") { 162 } else { 161 }) }) });
    let s3 = {
        let __th_1 = s2;
        let __th_2 = xa_be_x64_load_op_xmm_typed(op_c, ety, rd, loc_map, vmap, fr, data_map, __th_1);
        xa_be_x64_emit(
            (if al_truthy(&(packed_p)) { vec![opc, rd, ra, rb, 0] } else { vec![opc, rd, ra, rb] }),
            __th_2
        )
    };
    let s4 = xa_be_x64_store_xmm(dst, rd, fr, s3);
    if al_truthy(&(saved)) {
        let __th_1 = s4;
        let __th_2 = xa_be_x64_fpx_save(saved, 0, None, fr, __th_1);
        xa_be_x64_emit(vec![11, 4, nb], __th_2)
    } else {
        s4
    }
}

/// Select the feature-marked 128-bit FP FMA or the unchanged integer lane emulation.
pub fn xa_be_x64_emit_v_fma(ins: Val, d0_xloc: Val, args: Val, valtbl: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let op_a = nth(0, args);
    let op_b = nth(1, args);
    let op_c = nth(2, args);
    let vty = xa_air_v_op_type(op_a, valtbl);
    let vi = xa_be_x64_vec_info(vty);
    let ety = nth(0, vi);
    let lanes = nth(1, vi);
    if (((ety == "f64") && (lanes == 2)) || ((ety == "f32") && (lanes == 4))) {
        xa_be_x64_fpx_require(ins, "fma3");
        xa_be_x64_emit_hw_fma_ex(true, None, ety, d0_xloc, op_a, op_b, op_c, loc_map, vmap, fr, data_map, st)
    } else if al_truthy(&(xa_air_v_float_type_p(ety))) {
        panic!("{}", "x64 FP v.fma has no legal native lowering");
    } else {
        xa_be_x64_emit_v_lane_op("v.fma", d0_xloc, vty, op_a, op_b, op_c, loc_map, vmap, fr, data_map, st)
    }
}

/// Extract the high-byte sign bit of each multi-byte lane from a pmovmskb result into consecutive low bits.
pub fn xa_be_x64_pack_movemask_loop(idx: Val, lanes: Val, eb: Val, rd: Val, tmp0: Val, st: Val) -> Val {
    if (idx >= lanes) {
        st
    } else {
        let st1 = {
            let __th_1 = st;
            let __th_2 = xa_be_x64_emit(vec![2, 11, 5, tmp0], __th_1);
            let __th_3 = xa_be_x64_emit(vec![35, 11, al_wrap((al_wrap((idx * eb)) + al_wrap((eb - 1))))], __th_2);
            xa_be_x64_emit(vec![31, 11, 1], __th_3)
        };
        xa_be_x64_pack_movemask_loop(al_wrap((idx + 1)), lanes, eb, rd, tmp0, if (idx == 0) {
            xa_be_x64_emit(vec![25, rd, 11], st1)
        } else {
            {
                let __th_1 = st1;
                let __th_2 = xa_be_x64_emit(vec![34, 11, idx], __th_1);
                xa_be_x64_emit(vec![25, rd, 11], __th_2)
            }
        })
    }
}

/// Lower v.movemask via SSE2 `pmovmskb`, masking for sub-16-byte vectors or packing wider-lane sign bits.
pub fn xa_be_x64_emit_v_movemask(d0_xloc: Val, src_op: Val, valtbl: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let vty = xa_air_v_op_type(src_op, valtbl);
    let vi = xa_be_x64_vec_info(vty);
    let lanes = nth(1, vi);
    let eb = nth(2, vi);
    let dg = xa_be_x64_op_gpr_id(d0_xloc);
    let t0 = (if (dg >= 0) { dg } else { xa_be_x64_pick_gpr_temp(None) });
    let tx = xa_be_x64_pick_xmm_temp(fr, None);
    let tmp0 = xa_be_x64_fr_tmp0(fr);
    let tmp1 = xa_be_x64_fr_tmp1(fr);
    let s0 = (if (dg < 0) { xa_be_x64_emit(vec![3, 5, tmp1, t0], st) } else { st });
    let s1 = {
        let __th_1 = s0;
        let __th_2 = xa_be_x64_emit(vec![98, 5, tmp0, tx], __th_1);
        let __th_3 = xa_be_x64_load_op_xmm(src_op, tx, loc_map, vmap, fr, data_map, __th_2);
        let __th_4 = xa_be_x64_emit(vec![84, t0, tx], __th_3);
        xa_be_x64_emit(vec![97, tx, 5, tmp0], __th_4)
    };
    let s2 = if (eb == 1) {
        {
            let lmask = al_wrap((al_wrap((1 << (lanes & 63))) - 1));
            if (lanes < 16) {
                xa_be_x64_emit(vec![31, t0, lmask], s1)
            } else {
                s1
            }
        }
    } else {
        {
            let __th_1 = s1;
            let __th_2 = xa_be_x64_emit(vec![3, 5, tmp0, t0], __th_1);
            let __th_3 = xa_be_x64_emit(vec![4, t0, 0], __th_2);
            xa_be_x64_pack_movemask_loop(0, lanes, eb, t0, tmp0, __th_3)
        }
    };
    let s3 = xa_be_x64_store_gpr(d0_xloc, t0, s2);
    if (dg < 0) {
        xa_be_x64_emit(vec![2, t0, 5, tmp1], s3)
    } else {
        s3
    }
}

/// Emit one horizontal floating-point reduction step (add, mul, or NaN-propagating min/max) on XMM accumulators.
pub fn xa_be_x64_simd_red_float_step(rop: Val, ety: Val, d_x: Val, tx: Val, t2: Val, st: Val) -> Val {
    let s0 = if (ety == "f32") {
        {
            let __th_1 = st;
            let __th_2 = xa_be_x64_emit(vec![114, t2, 5, d_x], __th_1);
            xa_be_x64_emit(vec![116, t2, t2], __th_2)
        }
    } else {
        xa_be_x64_emit(vec![95, t2, 5, d_x], st)
    };
    if (rop == "mul") {
        xa_be_x64_emit(vec![88, tx, t2], s0)
    } else if ((rop == "min") || (rop == "max")) {
        let lsk_r = xa_be_x64_new_lbl(".Lvrfs_", s0);
        let lsk = head(lsk_r);
        let lcp_r = xa_be_x64_new_lbl(".Lvrfc_", tail(lsk_r));
        let lcp = head(lcp_r);
        let cc = (if (rop == "min") { "ae" } else { "be" });
        let __th_1 = tail(lcp_r);
        let __th_2 = xa_be_x64_emit(vec![91, tx, tx], __th_1);
        let __th_3 = xa_be_x64_emit(vec![5, "b", lsk], __th_2);
        let __th_4 = xa_be_x64_emit(vec![91, t2, t2], __th_3);
        let __th_5 = xa_be_x64_emit(vec![5, "b", lcp], __th_4);
        let __th_6 = xa_be_x64_emit(vec![91, t2, tx], __th_5);
        let __th_7 = xa_be_x64_emit(vec![5, cc, lsk], __th_6);
        let __th_8 = xa_be_x64_emit(vec![0, lcp], __th_7);
        let __th_9 = xa_be_x64_emit(vec![94, tx, t2], __th_8);
        xa_be_x64_emit(vec![0, lsk], __th_9)
    } else {
        xa_be_x64_emit(vec![86, tx, t2], s0)
    }
}

/// Unroll horizontal floating-point vector reduction across lanes 1..N-1.
pub fn xa_be_x64_simd_red_float_loop(rop: Val, ety: Val, idx: Val, lanes: Val, eb: Val, tmp0: Val, tx: Val, t2: Val, st: Val) -> Val {
    if (idx >= lanes) {
        st
    } else {
        xa_be_x64_simd_red_float_loop(rop, ety, al_wrap((idx + 1)), lanes, eb, tmp0, tx, t2, xa_be_x64_simd_red_float_step(rop, ety, al_wrap((tmp0 + al_wrap((idx * eb)))), tx, t2, st))
    }
}

/// Unroll horizontal integer vector reduction (add/mul/and/or/xor/signed min/max) across lanes 1..N-1.
pub fn xa_be_x64_simd_red_int_loop(rop: Val, ety: Val, idx: Val, lanes: Val, eb: Val, tmp0: Val, r_acc: Val, st: Val) -> Val {
    if (idx >= lanes) {
        st
    } else {
        let d_x = al_wrap((tmp0 + al_wrap((idx * eb))));
        let s1 = (if (ety == "i8") { xa_be_x64_emit(vec![38, 11, 5, d_x], st) } else { (if (ety == "i16") { {
            let __th_1 = st;
            let __th_2 = xa_be_x64_emit(vec![38, 11, 5, d_x], __th_1);
            let __th_3 = xa_be_x64_emit(vec![18, r_acc], __th_2);
            let __th_4 = xa_be_x64_emit(vec![38, r_acc, 5, al_wrap((d_x + 1))], __th_3);
            let __th_5 = xa_be_x64_emit(vec![34, r_acc, 8], __th_4);
            let __th_6 = xa_be_x64_emit(vec![25, 11, r_acc], __th_5);
            xa_be_x64_emit(vec![19, r_acc], __th_6)
        } } else { (if (ety == "i32") { xa_be_x64_emit(vec![135, 11, 5, d_x], st) } else { xa_be_x64_emit(vec![2, 11, 5, d_x], st) }) }) });
        let sh = (if (ety == "i8") { 56 } else { (if (ety == "i16") { 48 } else { (if (ety == "i32") { 32 } else { 0 }) }) });
        let s2 = if (((rop == "min") || (rop == "max")) && (sh > 0)) {
            {
                let __th_1 = s1;
                let __th_2 = xa_be_x64_emit(vec![34, 11, sh], __th_1);
                xa_be_x64_emit(vec![36, 11, sh], __th_2)
            }
        } else {
            s1
        };
        let s3 = (if (rop == "mul") { xa_be_x64_emit(vec![37, r_acc, 11], s2) } else { (if (rop == "and") { xa_be_x64_emit(vec![26, r_acc, 11], s2) } else { (if (rop == "or") { xa_be_x64_emit(vec![25, r_acc, 11], s2) } else { (if (rop == "xor") { xa_be_x64_emit(vec![27, r_acc, 11], s2) } else { (if (rop == "min") { {
            let __th_1 = s2;
            let __th_2 = xa_be_x64_emit(vec![22, 11, r_acc], __th_1);
            xa_be_x64_emit(vec![76, "l", r_acc, 11], __th_2)
        } } else { (if (rop == "max") { {
            let __th_1 = s2;
            let __th_2 = xa_be_x64_emit(vec![22, 11, r_acc], __th_1);
            xa_be_x64_emit(vec![76, "g", r_acc, 11], __th_2)
        } } else { xa_be_x64_emit(vec![23, r_acc, 11], s2) }) }) }) }) }) });
        xa_be_x64_simd_red_int_loop(rop, ety, al_wrap((idx + 1)), lanes, eb, tmp0, r_acc, s3)
    }
}

/// Lower v.reduce by spilling the vector to tmp0 and folding all lanes into a scalar GPR or XMM result.
pub fn xa_be_x64_emit_v_reduce(d0_xloc: Val, args: Val, valtbl: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let a0 = head(args);
    let has_rop = (pairp(args) && al_eq(xa_air_v_op_tag(a0), sym("imm-sym")));
    let rop = (if al_truthy(&(has_rop)) { string_downcase(xa_air_v_op_arg1(a0)) } else { "add" });
    let rem = (if al_truthy(&(has_rop)) { tail(args) } else { args });
    let has_ty = (pairp(rem) && al_eq(xa_air_v_op_tag(head(rem)), sym("imm-type")));
    let src_op = (if al_truthy(&(has_ty)) { nth(1, rem) } else { head(rem) });
    let vty = xa_air_v_op_type(src_op, valtbl);
    let vi = xa_be_x64_vec_info(vty);
    let ety = nth(0, vi);
    let lanes = nth(1, vi);
    let eb = nth(2, vi);
    let is_fl = ((ety == "f64") || (ety == "f32"));
    let tmp0 = xa_be_x64_fr_tmp0(fr);
    let tmp1 = xa_be_x64_fr_tmp1(fr);
    let tx = if (xa_be_x64_op_xmm_id(d0_xloc) >= 0) {
        xa_be_x64_op_xmm_id(d0_xloc)
    } else {
        xa_be_x64_pick_xmm_temp(fr, None)
    };
    if al_truthy(&(is_fl)) {
        let dx = xa_be_x64_op_xmm_id(d0_xloc);
        let t2 = xa_be_x64_pick_xmm_temp(fr, vec![tx]);
        let s0 = (if (dx < 0) { xa_be_x64_emit(vec![98, 5, tmp1, tx], st) } else { st });
        let s1 = {
            let __th_1 = s0;
            let __th_2 = xa_be_x64_emit(vec![12, 4, 16], __th_1);
            let __th_3 = xa_be_x64_emit(vec![98, 4, 0, t2], __th_2);
            let __th_4 = xa_be_x64_load_op_xmm(src_op, tx, loc_map, vmap, fr, data_map, __th_3);
            xa_be_x64_emit(vec![98, 5, tmp0, tx], __th_4)
        };
        let s2 = if (ety == "f32") {
            {
                let __th_1 = s1;
                xa_be_x64_emit(vec![116, tx, tx], __th_1)
            }
        } else {
            s1
        };
        let s3 = xa_be_x64_simd_red_float_loop(rop, ety, 1, lanes, eb, tmp0, tx, t2, s2);
        let s4 = (if (ety == "f32") { xa_be_x64_emit(vec![117, tx, tx], s3) } else { s3 });
        let s5 = {
            let __th_1 = s4;
            let __th_2 = xa_be_x64_emit(vec![97, t2, 4, 0], __th_1);
            let __th_3 = xa_be_x64_emit(vec![11, 4, 16], __th_2);
            xa_be_x64_store_xmm(d0_xloc, tx, fr, __th_3)
        };
        if (dx < 0) {
            xa_be_x64_emit(vec![97, tx, 5, tmp1], s5)
        } else {
            s5
        }
    } else {
        let dg = xa_be_x64_op_gpr_id(d0_xloc);
        let rd = (if (dg >= 0) { dg } else { xa_be_x64_pick_gpr_temp(None) });
        let s0 = (if (dg < 0) { xa_be_x64_emit(vec![3, 5, tmp1, rd], st) } else { st });
        let s1 = {
            let __th_1 = s0;
            let __th_2 = xa_be_x64_emit(vec![12, 4, 16], __th_1);
            let __th_3 = xa_be_x64_emit(vec![98, 4, 0, tx], __th_2);
            let __th_4 = xa_be_x64_load_op_xmm(src_op, tx, loc_map, vmap, fr, data_map, __th_3);
            let __th_5 = xa_be_x64_emit(vec![98, 5, tmp0, tx], __th_4);
            let __th_6 = xa_be_x64_emit(vec![97, tx, 4, 0], __th_5);
            xa_be_x64_emit(vec![11, 4, 16], __th_6)
        };
        let s2 = (if (ety == "i8") { xa_be_x64_emit(vec![38, rd, 5, tmp0], s1) } else { (if (ety == "i16") { {
            let __th_1 = s1;
            let __th_2 = xa_be_x64_emit(vec![38, rd, 5, tmp0], __th_1);
            let __th_3 = xa_be_x64_emit(vec![38, 11, 5, al_wrap((tmp0 + 1))], __th_2);
            let __th_4 = xa_be_x64_emit(vec![34, 11, 8], __th_3);
            xa_be_x64_emit(vec![25, rd, 11], __th_4)
        } } else { (if (ety == "i32") { xa_be_x64_emit(vec![135, rd, 5, tmp0], s1) } else { xa_be_x64_emit(vec![2, rd, 5, tmp0], s1) }) }) });
        let sh = (if (ety == "i8") { 56 } else { (if (ety == "i16") { 48 } else { (if (ety == "i32") { 32 } else { 0 }) }) });
        let s2b = if (((rop == "min") || (rop == "max")) && (sh > 0)) {
            {
                let __th_1 = s2;
                let __th_2 = xa_be_x64_emit(vec![34, rd, sh], __th_1);
                xa_be_x64_emit(vec![36, rd, sh], __th_2)
            }
        } else {
            s2
        };
        let s3 = xa_be_x64_simd_red_int_loop(rop, ety, 1, lanes, eb, tmp0, rd, s2b);
        let s4 = xa_be_x64_wrap_reg_width(rd, ety, true, s3);
        let s5 = xa_be_x64_store_gpr(d0_xloc, rd, s4);
        if (dg < 0) {
            xa_be_x64_emit(vec![2, rd, 5, tmp1], s5)
        } else {
            s5
        }
    }
}

/// Test whether an AIR opcode name is one of the 10 integer comparison ops (l.eq..l.uge).
pub fn xa_be_x64_cmp_op_p(opstr: Val) -> Val {
    let n = opstr.len();
    if ((n < 4) || (n > 5) || (!(al_at(opstr, 0) == 108))) {
        None
    } else {
        match al_at(opstr, 2) {
            101 => {
                (opstr == "l.eq")
            }
            110 => {
                (opstr == "l.ne")
            }
            108 => {
                ((opstr == "l.lt") || (opstr == "l.le"))
            }
            103 => {
                ((opstr == "l.gt") || (opstr == "l.ge"))
            }
            117 => {
                ((opstr == "l.ult") || ((opstr == "l.ule") || ((opstr == "l.ugt") || (opstr == "l.uge"))))
            }
            _ => {
                None
            }
        }
    }
}

/// Map an AIR integer comparison opcode to its x86-64 condition code string (e, ne, l, le, g, ge, b, be, a, ae).
pub fn xa_be_x64_cmp_op_cc(opstr: Val) -> Val {
    if (opstr == "l.eq") {
        "e"
    } else if (opstr == "l.ne") {
        "ne"
    } else if (opstr == "l.lt") {
        "l"
    } else if (opstr == "l.le") {
        "le"
    } else if (opstr == "l.gt") {
        "g"
    } else if (opstr == "l.ge") {
        "ge"
    } else if (opstr == "l.ult") {
        "b"
    } else if (opstr == "l.ule") {
        "be"
    } else if (opstr == "l.ugt") {
        "a"
    } else {
        "ae"
    }
}

/// Return an operand's allocated GPR id if it is a GPR-resident vreg, or -1.
pub fn xa_be_x64_sel_op_gpr(op: Val, loc_map: Val, vmap: Val, fr: Val) -> Val {
    if al_eq(xa_air_v_op_tag(op), sym("var")) {
        xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op), loc_map, vmap, fr))
    } else {
        -1
    }
}

/// Check whether a select arm can feed branchless cmovcc (either a constant or a GPR-resident vreg).
pub fn xa_be_x64_sel_arm_ok_p(op: Val, loc_map: Val, vmap: Val, fr: Val) -> Val {
    (
        (!(al_eq(xa_air_v_op_tag(op), sym("var")))) ||
        (xa_be_x64_sel_op_gpr(op, loc_map, vmap, fr) >= 0)
    )
}

/// Check whether materializing a constant operand leaves RFLAGS untouched (avoiding `add` on string tags).
pub fn xa_be_x64_const_flags_safe_p(op: Val) -> Val {
    let tag = xa_air_v_op_tag(op);
    (
        al_eq(tag, sym("imm-nil")) ||
        (
            al_eq(tag, sym("imm-t")) ||
            (
                al_eq(tag, sym("imm-i")) ||
                (
                    al_eq(tag, sym("imm-sym")) ||
                    (al_eq(tag, sym("imm-str")) && (xa_air_v_op_arg1(op).len() == 0))
                )
            )
        )
    )
}

/// Load a select arm (already in a GPR or constant) into a target GPR for branchless cmov setup.
pub fn xa_be_x64_emit_sel_load_gpr(op: Val, reg: Val, gpr_id: Val, data_map: Val, st: Val) -> Val {
    if (gpr_id >= 0) {
        if (reg == gpr_id) {
            st
        } else {
            xa_be_x64_emit(vec![1, reg, gpr_id], st)
        }
    } else {
        xa_be_x64_load_const_reg(op, reg, None, data_map, st)
    }
}

/// Emit the minimal branchless `cmovcc` sequence given RFLAGS set from the select condition and aliasing info.
pub fn xa_be_x64_emit_sel_cmov(dg: Val, op_t: Val, tg: Val, op_f: Val, fg: Val, data_map: Val, st: Val) -> Val {
    if ((dg == tg) && (dg == fg)) {
        st
    } else if (dg == tg) {
        let st1 = (if (fg >= 0) { st } else { xa_be_x64_load_const_reg(op_f, 11, None, data_map, st) });
        xa_be_x64_emit(vec![76, "e", dg, (if (fg >= 0) { fg } else { 11 })], st1)
    } else if (dg == fg) {
        let st1 = (if (tg >= 0) { st } else { xa_be_x64_load_const_reg(op_t, 11, None, data_map, st) });
        xa_be_x64_emit(vec![76, "ne", dg, (if (tg >= 0) { tg } else { 11 })], st1)
    } else {
        let st1 = xa_be_x64_emit_sel_load_gpr(op_f, dg, fg, data_map, st);
        let st2 = (if (tg >= 0) { st1 } else { xa_be_x64_load_const_reg(op_t, 11, None, data_map, st1) });
        xa_be_x64_emit(vec![76, "ne", dg, (if (tg >= 0) { tg } else { 11 })], st2)
    }
}

/// True when resolved location `xloc` is an 8-byte scalar GPR or stack slot (never an XMM/SIMD vector).
// local
fn xa_be_x64_sel_scalar_xloc_p(xloc: Val) -> Val {
    (pairp(xloc) && (al_eq(head(xloc), sym("gpr")) || al_eq(head(xloc), sym("mem"))))
}

/// True when select arm `op` is a scalar constant, GPR, or 8-byte stack slot eligible for branchless `cmovcc`.
// local
fn xa_be_x64_sel_scalar_op_p(op: Val, loc_map: Val, vmap: Val, fr: Val) -> Val {
    if (!(al_eq(xa_air_v_op_tag(op), sym("var")))) {
        true
    } else {
        xa_be_x64_sel_scalar_xloc_p(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op), loc_map, vmap, fr))
    }
}

/// Branchless `cmovcc` fallback for scalar `l.select` when arms or dst are spilled or constants clobber RFLAGS:
/// preserves constant-time `l.select` semantics under register pressure (matching AArch64 `csel`).
// local
fn xa_be_x64_emit_sel_cmov_spill(d0_xloc: Val, op_c: Val, op_t: Val, op_f: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let dg = xa_be_x64_op_gpr_id(d0_xloc);
    let cg = xa_be_x64_sel_op_gpr(op_c, loc_map, vmap, fr);
    let tg = xa_be_x64_sel_op_gpr(op_t, loc_map, vmap, fr);
    let tmp0 = xa_be_x64_fr_tmp0(fr);
    let tmp1 = xa_be_x64_fr_tmp1(fr);
    let tmp2 = xa_be_x64_fr_tmp2(fr);
    if ((dg >= 0) && (cg >= 0) && (!(cg == dg)) && (!(cg == 11))) {
        if (tg == dg) {
            let __th_1 = st;
            let __th_2 = xa_be_x64_load_op_gpr(op_f, 11, loc_map, vmap, fr, None, data_map, __th_1);
            let __th_3 = xa_be_x64_emit(vec![28, cg, cg], __th_2);
            xa_be_x64_emit(vec![76, "e", dg, 11], __th_3)
        } else {
            let __th_1 = st;
            let __th_2 = xa_be_x64_load_op_gpr(op_f, dg, loc_map, vmap, fr, None, data_map, __th_1);
            let __th_3 = xa_be_x64_load_op_gpr(op_t, 11, loc_map, vmap, fr, None, data_map, __th_2);
            let __th_4 = xa_be_x64_emit(vec![28, cg, cg], __th_3);
            xa_be_x64_emit(vec![76, "ne", dg, 11], __th_4)
        }
    } else if (dg >= 0) {
        let __th_1 = st;
        let __th_2 = xa_be_x64_load_op_gpr(op_c, 11, loc_map, vmap, fr, None, data_map, __th_1);
        let __th_3 = xa_be_x64_emit(vec![3, 5, tmp2, 11], __th_2);
        let __th_4 = xa_be_x64_load_op_gpr(op_t, 11, loc_map, vmap, fr, None, data_map, __th_3);
        let __th_5 = xa_be_x64_emit(vec![3, 5, tmp1, 11], __th_4);
        let __th_6 = xa_be_x64_load_op_gpr(op_f, dg, loc_map, vmap, fr, None, data_map, __th_5);
        let __th_7 = xa_be_x64_emit(vec![2, 11, 5, tmp2], __th_6);
        let __th_8 = xa_be_x64_emit(vec![28, 11, 11], __th_7);
        let __th_9 = xa_be_x64_emit(vec![2, 11, 5, tmp1], __th_8);
        xa_be_x64_emit(vec![76, "ne", dg, 11], __th_9)
    } else {
        let rd = xa_be_x64_pick_gpr_temp(None);
        let __th_1 = st;
        let __th_2 = xa_be_x64_load_op_gpr(op_c, 11, loc_map, vmap, fr, None, data_map, __th_1);
        let __th_3 = xa_be_x64_emit(vec![3, 5, tmp2, 11], __th_2);
        let __th_4 = xa_be_x64_load_op_gpr(op_t, 11, loc_map, vmap, fr, None, data_map, __th_3);
        let __th_5 = xa_be_x64_emit(vec![3, 5, tmp1, 11], __th_4);
        let __th_6 = xa_be_x64_load_op_gpr(op_f, 11, loc_map, vmap, fr, None, data_map, __th_5);
        let __th_7 = xa_be_x64_emit(vec![3, 5, tmp0, rd], __th_6);
        let __th_8 = xa_be_x64_emit(vec![1, rd, 11], __th_7);
        let __th_9 = xa_be_x64_emit(vec![2, 11, 5, tmp2], __th_8);
        let __th_10 = xa_be_x64_emit(vec![28, 11, 11], __th_9);
        let __th_11 = xa_be_x64_emit(vec![2, 11, 5, tmp1], __th_10);
        let __th_12 = xa_be_x64_emit(vec![76, "ne", rd, 11], __th_11);
        let __th_13 = xa_be_x64_emit(vec![1, 11, rd], __th_12);
        let __th_14 = xa_be_x64_emit(vec![2, rd, 5, tmp0], __th_13);
        xa_be_x64_store_gpr(d0_xloc, 11, __th_14)
    }
}

/// Fallback lowering for l.select (uses branchless cmovcc for all scalar selects; triggers framed retry when tmp0..2 needed).
pub fn xa_be_x64_emit_sel_branch(d0_xloc: Val, op_c: Val, op_t: Val, op_f: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    if (al_truthy(&(xa_be_x64_sel_scalar_xloc_p(d0_xloc))) &&
        al_truthy(&(xa_be_x64_sel_scalar_op_p(op_t, loc_map, vmap, fr))) &&
        al_truthy(&(xa_be_x64_sel_scalar_op_p(op_f, loc_map, vmap, fr)))) {
        xa_be_x64_emit_sel_cmov_spill(d0_xloc, op_c, op_t, op_f, loc_map, vmap, fr, data_map, st)
    } else {
        let lf_r = xa_be_x64_new_lbl(".Lself_", st);
        let lf = head(lf_r);
        let ldn_r = xa_be_x64_new_lbl(".Lseldn_", tail(lf_r));
        let ldn = head(ldn_r);
        let __th_1 = tail(ldn_r);
        let __th_2 = xa_be_x64_load_op_gpr(op_c, 11, loc_map, vmap, fr, None, data_map, __th_1);
        let __th_3 = xa_be_x64_emit(vec![28, 11, 11], __th_2);
        let __th_4 = xa_be_x64_emit(vec![5, "e", lf], __th_3);
        let __th_5 = xa_be_x64_move_op_to_xloc(d0_xloc, op_t, loc_map, vmap, fr, None, data_map, __th_4);
        let __th_6 = xa_be_x64_emit(vec![7, ldn], __th_5);
        let __th_7 = xa_be_x64_emit(vec![0, lf], __th_6);
        let __th_8 = xa_be_x64_move_op_to_xloc(d0_xloc, op_f, loc_map, vmap, fr, None, data_map, __th_7);
        xa_be_x64_emit(vec![0, ldn], __th_8)
    }
}

/// Lower l.select: use branchless `test` + `cmovcc` when safe (handling dst==cond/true/false aliases), else branch.
pub fn xa_be_x64_emit_select(d0_xloc: Val, op_c: Val, op_t: Val, op_f: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let dg = xa_be_x64_op_gpr_id(d0_xloc);
    if (!((dg >= 0) &&
        al_truthy(&(xa_be_x64_sel_arm_ok_p(op_t, loc_map, vmap, fr))) &&
        al_truthy(&(xa_be_x64_sel_arm_ok_p(op_f, loc_map, vmap, fr))))) {
        xa_be_x64_emit_sel_branch(d0_xloc, op_c, op_t, op_f, loc_map, vmap, fr, data_map, st)
    } else {
        let tg = xa_be_x64_sel_op_gpr(op_t, loc_map, vmap, fr);
        let fg = xa_be_x64_sel_op_gpr(op_f, loc_map, vmap, fr);
        let cg = xa_be_x64_sel_op_gpr(op_c, loc_map, vmap, fr);
        let safe_t = (if (tg >= 0) { true } else { xa_be_x64_const_flags_safe_p(op_t) });
        let safe_f = (if (fg >= 0) { true } else { xa_be_x64_const_flags_safe_p(op_f) });
        if (al_truthy(&(safe_t)) && al_truthy(&(safe_f))) {
            let st1 = if (cg >= 0) {
                xa_be_x64_emit(vec![28, cg, cg], st)
            } else {
                {
                    let __th_1 = st;
                    let __th_2 = xa_be_x64_load_op_gpr(op_c, 11, loc_map, vmap, fr, None, data_map, __th_1);
                    xa_be_x64_emit(vec![28, 11, 11], __th_2)
                }
            };
            xa_be_x64_emit_sel_cmov(dg, op_t, tg, op_f, fg, data_map, st1)
        } else if ((cg >= 0) && (!(cg == dg))) {
            if ((dg == tg) && (dg == fg)) {
                st
            } else if (dg == tg) {
                let st1 = (if (fg >= 0) { st } else { xa_be_x64_load_const_reg(op_f, 11, None, data_map, st) });
                let __th_1 = st1;
                let __th_2 = xa_be_x64_emit(vec![28, cg, cg], __th_1);
                xa_be_x64_emit(vec![76, "e", dg, (if (fg >= 0) { fg } else { 11 })], __th_2)
            } else if (dg == fg) {
                let st1 = (if (tg >= 0) { st } else { xa_be_x64_load_const_reg(op_t, 11, None, data_map, st) });
                let __th_1 = st1;
                let __th_2 = xa_be_x64_emit(vec![28, cg, cg], __th_1);
                xa_be_x64_emit(vec![76, "ne", dg, (if (tg >= 0) { tg } else { 11 })], __th_2)
            } else {
                let st1 = xa_be_x64_emit_sel_load_gpr(op_f, dg, fg, data_map, st);
                let st2 = (if (tg >= 0) { st1 } else { xa_be_x64_load_const_reg(op_t, 11, None, data_map, st1) });
                let __th_1 = st2;
                let __th_2 = xa_be_x64_emit(vec![28, cg, cg], __th_1);
                xa_be_x64_emit(vec![76, "ne", dg, (if (tg >= 0) { tg } else { 11 })], __th_2)
            }
        } else {
            xa_be_x64_emit_sel_branch(d0_xloc, op_c, op_t, op_f, loc_map, vmap, fr, data_map, st)
        }
    }
}

/// Emit unrolled 8-byte load/store pairs (rsi -> rdi via r11) for small constant-length l.memcpy.
pub fn xa_be_x64_emit_memcpy_imm_qwords(off: Val, rem: Val, st: Val) -> Val {
    if (rem < 8) {
        cons(off, st)
    } else {
        xa_be_x64_emit_memcpy_imm_qwords(al_wrap((off + 8)), al_wrap((rem - 8)), {
            let __th_1 = st;
            let __th_2 = xa_be_x64_emit(vec![2, 11, 6, off], __th_1);
            xa_be_x64_emit(vec![3, 7, off, 11], __th_2)
        })
    }
}

/// Emit unrolled 1-byte load/store pairs for trailing bytes (<4) of a constant-length l.memcpy.
pub fn xa_be_x64_emit_memcpy_imm_bytes(off: Val, rem: Val, st: Val) -> Val {
    if (rem <= 0) {
        st
    } else {
        xa_be_x64_emit_memcpy_imm_bytes(al_wrap((off + 1)), al_wrap((rem - 1)), {
            let __th_1 = st;
            let __th_2 = xa_be_x64_emit(vec![38, 11, 6, off], __th_1);
            xa_be_x64_emit(vec![39, 7, off, 11], __th_2)
        })
    }
}

/// Emit a load-all-before-store copy for constant l.memcpy <= 32B (using only rdi/rsi/rdx/rcx/r11 already
/// clobbered by l.memcpy for overlap consistency), and unrolled 8B/4B/1B chunks for 33..64B.
pub fn xa_be_x64_emit_memcpy_imm(off: Val, rem: Val, st: Val) -> Val {
    if (rem <= 0) {
        st
    } else if (rem == 1) {
        let __th_1 = st;
        let __th_2 = xa_be_x64_emit(vec![38, 11, 6, off], __th_1);
        xa_be_x64_emit(vec![39, 7, off, 11], __th_2)
    } else if (rem <= 3) {
        let s1 = {
            let __th_1 = st;
            let __th_2 = xa_be_x64_emit(vec![38, 11, 6, off], __th_1);
            xa_be_x64_emit(vec![38, 1, 6, al_wrap((off + 1))], __th_2)
        };
        if (rem == 2) {
            let __th_1 = s1;
            let __th_2 = xa_be_x64_emit(vec![39, 7, off, 11], __th_1);
            xa_be_x64_emit(vec![39, 7, al_wrap((off + 1)), 1], __th_2)
        } else {
            let __th_1 = s1;
            let __th_2 = xa_be_x64_emit(vec![38, 2, 6, al_wrap((off + 2))], __th_1);
            let __th_3 = xa_be_x64_emit(vec![39, 7, off, 11], __th_2);
            let __th_4 = xa_be_x64_emit(vec![39, 7, al_wrap((off + 1)), 1], __th_3);
            xa_be_x64_emit(vec![39, 7, al_wrap((off + 2)), 2], __th_4)
        }
    } else if (rem == 4) {
        let __th_1 = st;
        let __th_2 = xa_be_x64_emit(vec![135, 11, 6, off], __th_1);
        xa_be_x64_emit(vec![136, 7, off, 11], __th_2)
    } else if (rem <= 7) {
        let t4 = al_wrap((off + al_wrap((rem - 4))));
        let __th_1 = st;
        let __th_2 = xa_be_x64_emit(vec![135, 11, 6, off], __th_1);
        let __th_3 = xa_be_x64_emit(vec![135, 1, 6, t4], __th_2);
        let __th_4 = xa_be_x64_emit(vec![136, 7, off, 11], __th_3);
        xa_be_x64_emit(vec![136, 7, t4, 1], __th_4)
    } else if (rem == 8) {
        let __th_1 = st;
        let __th_2 = xa_be_x64_emit(vec![2, 11, 6, off], __th_1);
        xa_be_x64_emit(vec![3, 7, off, 11], __th_2)
    } else if (rem <= 16) {
        let t8 = al_wrap((off + al_wrap((rem - 8))));
        let __th_1 = st;
        let __th_2 = xa_be_x64_emit(vec![2, 11, 6, off], __th_1);
        let __th_3 = xa_be_x64_emit(vec![2, 1, 6, t8], __th_2);
        let __th_4 = xa_be_x64_emit(vec![3, 7, off, 11], __th_3);
        xa_be_x64_emit(vec![3, 7, t8, 1], __th_4)
    } else if (rem <= 24) {
        let t8 = al_wrap((off + al_wrap((rem - 8))));
        let __th_1 = st;
        let __th_2 = xa_be_x64_emit(vec![2, 11, 6, off], __th_1);
        let __th_3 = xa_be_x64_emit(vec![2, 1, 6, al_wrap((off + 8))], __th_2);
        let __th_4 = xa_be_x64_emit(vec![2, 2, 6, t8], __th_3);
        let __th_5 = xa_be_x64_emit(vec![3, 7, off, 11], __th_4);
        let __th_6 = xa_be_x64_emit(vec![3, 7, al_wrap((off + 8)), 1], __th_5);
        xa_be_x64_emit(vec![3, 7, t8, 2], __th_6)
    } else if (rem <= 32) {
        let t8 = al_wrap((off + al_wrap((rem - 8))));
        let __th_1 = st;
        let __th_2 = xa_be_x64_emit(vec![2, 11, 6, off], __th_1);
        let __th_3 = xa_be_x64_emit(vec![2, 1, 6, al_wrap((off + 8))], __th_2);
        let __th_4 = xa_be_x64_emit(vec![2, 2, 6, al_wrap((off + 16))], __th_3);
        let __th_5 = xa_be_x64_emit(vec![2, 6, 6, t8], __th_4);
        let __th_6 = xa_be_x64_emit(vec![3, 7, off, 11], __th_5);
        let __th_7 = xa_be_x64_emit(vec![3, 7, al_wrap((off + 8)), 1], __th_6);
        let __th_8 = xa_be_x64_emit(vec![3, 7, al_wrap((off + 16)), 2], __th_7);
        xa_be_x64_emit(vec![3, 7, t8, 6], __th_8)
    } else {
        let qr = xa_be_x64_emit_memcpy_imm_qwords(off, rem, st);
        let off1 = head(qr);
        let st1 = tail(qr);
        let rem1 = (rem & 7);
        let has4 = (rem1 >= 4);
        let st2 = if al_truthy(&(has4)) {
            {
                let __th_1 = st1;
                let __th_2 = xa_be_x64_emit(vec![135, 11, 6, off1], __th_1);
                xa_be_x64_emit(vec![136, 7, off1, 11], __th_2)
            }
        } else {
            st1
        };
        xa_be_x64_emit_memcpy_imm_bytes((if al_truthy(&(has4)) { al_wrap((off1 + 4)) } else { off1 }), (if al_truthy(&(has4)) { al_wrap((rem1 - 4)) } else { rem1 }), st2)
    }
}

/// XMM register id of a vector var operand, or -1 (a spilled vreg or a constant).
pub fn xa_be_x64_v_op_xid(op: Val, loc_map: Val, vmap: Val, fr: Val) -> Val {
    if (pairp(op) && al_eq(xa_air_v_op_tag(op), sym("var"))) {
        xa_be_x64_op_xmm_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op), loc_map, vmap, fr))
    } else {
        -1
    }
}

/// Byte width of an AIR vector type, or 0 for a non-vector type.
pub fn xa_be_x64_v_bytes(vty: Val) -> Val {
    if (pairp(vty) && al_eq(head(vty), sym("vec"))) {
        nth(3, xa_be_x64_vec_info(vty))
    } else {
        0
    }
}

/// Opcode of a register-resident vector binop: 3-operand VEX for 32-byte vectors (AVX/AVX2; the bitwise `v.or` /
/// integer-lane `v.xor` are vpor / vpxor for every lane width) and 2-address SSE2/SSE for 16-byte vectors; nil for a
/// lane type without a native form (the lane-emulation lowering handles it).
pub fn xa_be_x64_v_binop_opc(opstr: Val, ety: Val, tb: Val) -> Val {
    if (tb == 32) {
        if (opstr == "v.add") {
            if (ety == "f64") {
                108
            } else if (ety == "f32") {
                123
            } else if (ety == "i32") {
                129
            } else if (ety == "i64") {
                172
            } else {
                None
            }
        } else if (opstr == "v.sub") {
            if (ety == "f64") {
                212
            } else {
                None
            }
        } else if (opstr == "v.mul") {
            if (ety == "f64") {
                109
            } else if (ety == "f32") {
                124
            } else if (ety == "i32") {
                130
            } else {
                None
            }
        } else if (opstr == "v.div") {
            if (ety == "f64") {
                213
            } else {
                None
            }
        } else if (opstr == "v.cmpeq") {
            if (ety == "i8") {
                131
            } else if (ety == "f64") {
                sym("vcmpeqpd")
            } else {
                None
            }
        } else if (opstr == "v.cmpgt") {
            if (ety == "i8") {
                sym("vpcmpgtb")
            } else if (ety == "i32") {
                sym("vpcmpgtd")
            } else if (ety == "f64") {
                sym("vcmpgtpd")
            } else {
                None
            }
        } else if (opstr == "v.or") {
            174
        } else if (opstr == "v.xor") {
            if al_truthy(&(xa_be_x64_v_float_p(ety))) {
                None
            } else {
                113
            }
        } else {
            None
        }
    } else if (tb == 16) {
        xa_be_x64_v_binop_opc_16(opstr, ety)
    } else {
        None
    }
}

/// Register-resident vector binop: 32-byte forms are 3-operand VEX; 16-byte forms are 2-address SSE, computing
/// `a op b` in place when dst = a, after a register copy when dst is distinct, and commuted for integer lanes or the
/// bitwise `v.or` when dst = b (float arithmetic keeps the `a op b` operand order, so NaN-payload selection matches
/// the scalar path).
pub fn xa_be_x64_v_fast_binop(opstr: Val, args: Val, d0_xloc: Val, d0_ty: Val, valtbl: Val, loc_map: Val, vmap: Val, fr: Val, st: Val) -> Val {
    let op_a = nth(0, args);
    let op_b = nth(1, args);
    let vty = xa_air_v_op_type(op_a, valtbl);
    let vi = xa_be_x64_vec_info(vty);
    let ety = nth(0, vi);
    let tb = xa_be_x64_v_bytes(vty);
    let opc = xa_be_x64_v_binop_opc(opstr, ety, tb);
    let dx = xa_be_x64_op_xmm_id(d0_xloc);
    let ax = xa_be_x64_v_op_xid(op_a, loc_map, vmap, fr);
    let bx = xa_be_x64_v_op_xid(op_b, loc_map, vmap, fr);
    if ((dx < 0) || (ax < 0) || (bx < 0)) {
        None
    } else if ((tb == 16) && (ety == "i32") && (opstr == "v.mul")) {
        xa_be_x64_v_fast_i32_mul(dx, ax, bx, fr, st)
    } else if ((tb == 16) && (ety == "i32") && ((opstr == "v.min") || (opstr == "v.max"))) {
        xa_be_x64_v_fast_i32_minmax((opstr == "v.min"), dx, ax, bx, fr, st)
    } else if opc.is_none() {
        None
    } else if (tb == 32) {
        if al_eq(opc, sym("vpcmpgtb")) {
            xa_be_x64_emit(vec![46, xa_be_x64_vpcmpgtb_q64(dx, ax, bx)], st)
        } else if al_eq(opc, sym("vpcmpgtd")) {
            xa_be_x64_emit(vec![46, xa_be_x64_vpcmpgtd_q64(dx, ax, bx)], st)
        } else if al_eq(opc, sym("vcmpeqpd")) {
            xa_be_x64_emit(vec![46, xa_be_x64_vcmppd_q64(dx, ax, bx, 0)], st)
        } else if al_eq(opc, sym("vcmpgtpd")) {
            xa_be_x64_emit(vec![46, xa_be_x64_vcmppd_q64(dx, bx, ax, 1)], st)
        } else {
            xa_be_x64_emit(vec![opc, dx, ax, bx], st)
        }
    } else if (dx == ax) {
        xa_be_x64_emit(vec![opc, dx, bx], st)
    } else if (!(dx == bx)) {
        let __th_1 = st;
        let __th_2 = xa_be_x64_emit(vec![152, dx, ax], __th_1);
        xa_be_x64_emit(vec![opc, dx, bx], __th_2)
    } else if ((opstr == "v.cmpgt") ||
        (opstr == "v.sub") ||
        (opstr == "v.min") ||
        (opstr == "v.max") ||
        (al_truthy(&(xa_be_x64_v_float_p(ety))) &&
            (!((opstr == "v.or") || (opstr == "v.and") || (opstr == "v.xor"))))) {
        None
    } else {
        xa_be_x64_emit(vec![opc, dx, ax], st)
    }
}

/// Whether a vector lane element type is floating point.
pub fn xa_be_x64_v_float_p(ety: Val) -> Val {
    ((ety == "f64") || (ety == "f32"))
}

/// Register-resident 32-byte `v.fma` (dst = a*b + c) as `vfmadd231` accumulating into the addend's register: the RA
/// ties dst to c, otherwise c is first copied into a distinct dst. The 231 form keeps the operand order of the
/// reference kernels (and of their NaN-payload selection). When the RA gives dst a dying multiplicand's register
/// instead (c stays live), `vfmadd213` computes the same single-rounding a*b + c in place.
pub fn xa_be_x64_v_fast_fma(args: Val, d0_xloc: Val, d0_ty: Val, loc_map: Val, vmap: Val, fr: Val, st: Val) -> Val {
    let vi = xa_be_x64_vec_info(d0_ty);
    let ety = nth(0, vi);
    let tb = nth(3, vi);
    let opc = if (tb == 32) {
        (if (ety == "f64") { 110 } else { (if (ety == "f32") { 125 } else { None }) })
    } else {
        None
    };
    let opc213 = (if (ety == "f64") { 175 } else { 176 });
    let dx = xa_be_x64_op_xmm_id(d0_xloc);
    let ax = xa_be_x64_v_op_xid(nth(0, args), loc_map, vmap, fr);
    let bx = xa_be_x64_v_op_xid(nth(1, args), loc_map, vmap, fr);
    let cx = xa_be_x64_v_op_xid(nth(2, args), loc_map, vmap, fr);
    if (opc.is_none() || (dx < 0) || (ax < 0) || (bx < 0) || (cx < 0)) {
        None
    } else if (dx == cx) {
        xa_be_x64_emit(vec![opc, dx, ax, bx], st)
    } else if (dx == ax) {
        xa_be_x64_emit(vec![opc213, dx, bx, cx], st)
    } else if (dx == bx) {
        xa_be_x64_emit(vec![opc213, dx, ax, cx], st)
    } else {
        let __th_1 = st;
        let __th_2 = xa_be_x64_emit(vec![164, dx, cx], __th_1);
        xa_be_x64_emit(vec![opc, dx, ax, bx], __th_2)
    }
}

/// Register-resident `v.broadcast`: a zero splat is the xor idiom; 32-byte f64/f32/i8 splats are AVX2
/// vbroadcastsd/vbroadcastss/vpbroadcastb from a register (a spilled f64/f32 scalar is first loaded into the
/// destination register itself) and 32-byte i32/i64 splats `movq xmm, gpr` (a spilled scalar or literal through r11)
/// then vbroadcastss/vbroadcastsd, which copy the low lane bits unchanged; a 16-byte i8 splat multiplies the low byte by
/// 0x01010101 in r11 and pshufd-replicates the dword; a 16-byte f64 splat is unpcklpd. Other forms return nil
/// (xa-be-x64-wide-bcast-bad-p mirrors the 32-byte cases).
pub fn xa_be_x64_v_fast_broadcast(src_op: Val, d0_xloc: Val, d0_ty: Val, loc_map: Val, vmap: Val, fr: Val, st: Val) -> Val {
    let vi = xa_be_x64_vec_info(d0_ty);
    let ety = nth(0, vi);
    let tb = nth(3, vi);
    let dx = xa_be_x64_op_xmm_id(d0_xloc);
    let tag = xa_air_v_op_tag(src_op);
    let zero_p = (
        (al_eq(tag, sym("imm-i")) && (xa_air_v_op_arg1(src_op) == 0)) ||
        (al_eq(tag, sym("imm-f")) && (xa_air_v_op_arg1(src_op) == "0.0"))
    );
    if (dx < 0) {
        None
    } else if al_truthy(&(zero_p)) {
        if (tb == 32) {
            xa_be_x64_emit(vec![113, dx, dx, dx], st)
        } else if (tb == 16) {
            xa_be_x64_emit(vec![168, dx, dx], st)
        } else {
            None
        }
    } else if ((tb == 32) && ((ety == "f64") || (ety == "f32"))) {
        let sx = xa_be_x64_v_op_xid(src_op, loc_map, vmap, fr);
        let opc = (if (ety == "f64") { 165 } else { 166 });
        let sl = if al_eq(tag, sym("var")) {
            xa_be_x64_vreg_loc(xa_air_v_op_arg1(src_op), loc_map, vmap, fr)
        } else {
            None
        };
        if (sx >= 0) {
            xa_be_x64_emit(vec![opc, dx, sx], st)
        } else if ((ety == "f64") && pairp(sl) && al_eq(head(sl), sym("mem"))) {
            xa_be_x64_emit(vec![111, dx, 5, tail(sl)], st)
        } else if al_eq(tag, sym("var")) {
            let __th_1 = st;
            let __th_2 = xa_be_x64_load_op_xmm(src_op, dx, loc_map, vmap, fr, None, __th_1);
            xa_be_x64_emit(vec![opc, dx, dx], __th_2)
        } else if ((ety == "f64") && al_eq(tag, sym("imm-f"))) {
            let __th_1 = st;
            let __th_2 = xa_be_x64_load_op_xmm(src_op, dx, loc_map, vmap, fr, None, __th_1);
            xa_be_x64_emit(vec![opc, dx, dx], __th_2)
        } else {
            None
        }
    } else if ((tb == 32) && (ety == "i8")) {
        let sg = xa_be_x64_sel_op_gpr(src_op, loc_map, vmap, fr);
        if (sg < 0) {
            None
        } else {
            let __th_1 = st;
            let __th_2 = xa_be_x64_emit(vec![79, dx, sg], __th_1);
            xa_be_x64_emit(vec![133, dx, dx], __th_2)
        }
    } else if ((tb == 32) && ((ety == "i32") || (ety == "i64"))) {
        let sg = xa_be_x64_sel_op_gpr(src_op, loc_map, vmap, fr);
        let bop = (if (ety == "i32") { 166 } else { 165 });
        if (sg >= 0) {
            let __th_1 = st;
            let __th_2 = xa_be_x64_emit(vec![79, dx, sg], __th_1);
            xa_be_x64_emit(vec![bop, dx, dx], __th_2)
        } else if (al_eq(tag, sym("var")) || al_eq(tag, sym("imm-i"))) {
            let __th_1 = st;
            let __th_2 = xa_be_x64_load_op_gpr(src_op, 11, loc_map, vmap, fr, None, None, __th_1);
            let __th_3 = xa_be_x64_emit(vec![79, dx, 11], __th_2);
            xa_be_x64_emit(vec![bop, dx, dx], __th_3)
        } else {
            None
        }
    } else if (tb == 16) {
        xa_be_x64_v_fast_broadcast_16(ety, src_op, dx, loc_map, vmap, fr, st)
    } else {
        None
    }
}

/// Register-resident SIMD lowering (the hot path of the runtime vector kernels): vector operands in XMM/YMM
/// registers and addresses as a base GPR plus an i32 immediate or a GPR offset, so each v.* op is one or two
/// instructions with no stack staging. Returns nil when an operand is spilled or a form has no native encoding;
/// the caller then uses the memory-staged 128-bit lowering, and fails closed for 256-bit vectors.
pub fn xa_be_x64_emit_v_fast(opstr: Val, args: Val, d0_xloc: Val, d0_ty: Val, valtbl: Val, loc_map: Val, vmap: Val, fr: Val, st: Val) -> Val {
    let has_ty = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")));
    let rem = (if al_truthy(&(has_ty)) { tail(args) } else { args });
    if (opstr == "v.load") {
        let vi = xa_be_x64_vec_info(d0_ty);
        let fl = xa_be_x64_v_float_p(nth(0, vi));
        let tb = nth(3, vi);
        let dx = xa_be_x64_op_xmm_id(d0_xloc);
        let opc = (if (tb == 32) { (if al_truthy(&(fl)) { 106 } else { 127 }) } else { (if (tb == 16) { (if al_truthy(&(fl)) { 97 } else { 81 }) } else { None }) });
        if (opc.is_none() || (dx < 0)) {
            None
        } else {
            let ad = xa_be_x64_v_mem_addr(nth(0, rem), nth(1, rem), tail(tail(rem)), loc_map, vmap, fr, st);
            xa_be_x64_v_mem_emit(ad, opc, dx, xa_be_x64_v_kind(tb, fl), None)
        }
    } else if (opstr == "v.store") {
        let vty = if al_truthy(&(has_ty)) {
            xa_air_v_op_arg1(head(args))
        } else {
            xa_air_v_op_type(nth(2, rem), valtbl)
        };
        let vi = xa_be_x64_vec_info(vty);
        let fl = xa_be_x64_v_float_p(nth(0, vi));
        let tb = xa_be_x64_v_bytes(vty);
        let sx = xa_be_x64_v_op_xid(nth(2, rem), loc_map, vmap, fr);
        let opc = (if (tb == 32) { (if al_truthy(&(fl)) { 107 } else { 128 }) } else { (if (tb == 16) { (if al_truthy(&(fl)) { 98 } else { 151 }) } else { None }) });
        if (opc.is_none() || (sx < 0)) {
            None
        } else {
            let ad = xa_be_x64_v_mem_addr(nth(0, rem), nth(1, rem), tail(tail(tail(rem))), loc_map, vmap, fr, st);
            xa_be_x64_v_mem_emit(ad, opc, sx, xa_be_x64_v_kind(tb, fl), true)
        }
    } else if ((opstr == "v.add") ||
        (opstr == "v.sub") ||
        (opstr == "v.mul") ||
        (opstr == "v.min") ||
        (opstr == "v.max") ||
        (opstr == "v.cmpeq") ||
        (opstr == "v.cmpgt") ||
        (opstr == "v.or") ||
        (opstr == "v.and") ||
        (opstr == "v.xor") ||
        (opstr == "v.div")) {
        xa_be_x64_v_fast_binop(opstr, args, d0_xloc, d0_ty, valtbl, loc_map, vmap, fr, st)
    } else if (opstr == "v.sqrt") {
        xa_be_x64_v_fast_sqrt(head(rem), d0_xloc, d0_ty, loc_map, vmap, fr, st)
    } else if (opstr == "v.fma") {
        xa_be_x64_v_fast_fma(args, d0_xloc, d0_ty, loc_map, vmap, fr, st)
    } else if (opstr == "v.broadcast") {
        xa_be_x64_v_fast_broadcast(head(rem), d0_xloc, d0_ty, loc_map, vmap, fr, st)
    } else if (opstr == "v.movemask") {
        let src_op = head(rem);
        let sty = xa_air_v_op_type(src_op, valtbl);
        let ety = nth(0, xa_be_x64_vec_info(sty));
        let tb = xa_be_x64_v_bytes(sty);
        let sx = xa_be_x64_v_op_xid(src_op, loc_map, vmap, fr);
        let opc = (if ((ety == "i8") && (tb == 32)) { 132 } else { (if ((ety == "i8") && (tb == 16)) { 84 } else { (if ((ety == "i32") && (tb == 32)) { sym("vmovmskps") } else { (if ((ety == "f64") && (tb == 32)) { sym("vmovmskpd") } else { None }) }) }) });
        let dg = xa_be_x64_op_gpr_id(d0_xloc);
        if (opc.is_none() || (sx < 0)) {
            None
        } else if al_eq(opc, sym("vmovmskps")) {
            if (dg >= 0) {
                xa_be_x64_emit(vec![46, xa_be_x64_vmovmskps_q64(dg, sx)], st)
            } else {
                let __th_1 = st;
                let __th_2 = xa_be_x64_emit(vec![46, xa_be_x64_vmovmskps_q64(11, sx)], __th_1);
                xa_be_x64_store_gpr(d0_xloc, 11, __th_2)
            }
        } else if al_eq(opc, sym("vmovmskpd")) {
            if (dg >= 0) {
                xa_be_x64_emit(vec![46, xa_be_x64_vmovmskpd_q64(dg, sx)], st)
            } else {
                let __th_1 = st;
                let __th_2 = xa_be_x64_emit(vec![46, xa_be_x64_vmovmskpd_q64(11, sx)], __th_1);
                xa_be_x64_store_gpr(d0_xloc, 11, __th_2)
            }
        } else if (dg >= 0) {
            xa_be_x64_emit(vec![opc, dg, sx], st)
        } else {
            let __th_1 = st;
            let __th_2 = xa_be_x64_emit(vec![opc, 11, sx], __th_1);
            xa_be_x64_store_gpr(d0_xloc, 11, __th_2)
        }
    } else if (opstr == "v.widen") {
        let tb = xa_be_x64_v_bytes(d0_ty);
        let ety = nth(0, xa_be_x64_vec_info(d0_ty));
        let dx = xa_be_x64_op_xmm_id(d0_xloc);
        let sx = xa_be_x64_v_op_xid(head(rem), loc_map, vmap, fr);
        if ((tb == 32) && (dx >= 0) && (sx >= 0)) {
            xa_be_x64_emit(vec![(if (ety == "f64") { 167 } else { 173 }), dx, sx], st)
        } else {
            None
        }
    } else if (opstr == "v.zeroupper") {
        xa_be_x64_emit(vec![105], st)
    } else if (opstr == "v.extract") {
        xa_be_x64_v_fast_extract(head(rem), xa_air_v_op_arg1(nth(1, rem)), d0_xloc, d0_ty, valtbl, loc_map, vmap, fr, st)
    } else {
        None
    }
}

/// Register-resident `v.extract`: the high 16-byte half of a 32-byte vector is vextractf128 (the low half is the
/// register itself, copied with a VEX move); f64 lane k is half k/2 then unpckhpd for odd k; f32 lane k is half k/4
/// then pshufd. Copies of 16-byte sources stay legacy-SSE (valid on SSE2-only hosts). Other forms return nil.
pub fn xa_be_x64_v_fast_extract(src_op: Val, k: Val, d0_xloc: Val, d0_ty: Val, valtbl: Val, loc_map: Val, vmap: Val, fr: Val, st: Val) -> Val {
    let sty = xa_air_v_op_type(src_op, valtbl);
    let sb = xa_be_x64_v_bytes(sty);
    let ety = nth(0, xa_be_x64_vec_info(sty));
    let sx = xa_be_x64_v_op_xid(src_op, loc_map, vmap, fr);
    let dx = xa_be_x64_op_xmm_id(d0_xloc);
    let copy_op = (if (sb == 32) { 164 } else { 152 });
    if ((sx < 0) || (dx < 0) || (!numberp(k))) {
        None
    } else if (pairp(d0_ty) && al_eq(head(d0_ty), sym("vec"))) {
        if (!((xa_be_x64_v_bytes(d0_ty) == 16) && (sb == 32))) {
            None
        } else if (k == 0) {
            if (dx == sx) {
                st
            } else {
                xa_be_x64_emit(vec![164, dx, sx], st)
            }
        } else if (k == 1) {
            xa_be_x64_emit(vec![112, dx, sx, 1], st)
        } else {
            None
        }
    } else if (ety == "f64") {
        let hi_p = ((sb == 32) && (k >= 2));
        let s1 = (if al_truthy(&(hi_p)) { xa_be_x64_emit(vec![112, dx, sx, 1], st) } else { (if (dx == sx) { st } else { xa_be_x64_emit(vec![copy_op, dx, sx], st) }) });
        if ((k & 1) == 1) {
            xa_be_x64_emit(vec![102, dx, dx], s1)
        } else {
            s1
        }
    } else if (ety == "f32") {
        let hi_p = ((sb == 32) && (k >= 4));
        let s1 = (if al_truthy(&(hi_p)) { xa_be_x64_emit(vec![112, dx, sx, 1], st) } else { st });
        let src = (if al_truthy(&(hi_p)) { dx } else { sx });
        let kk = (k & 3);
        if (!(kk == 0)) {
            xa_be_x64_emit(vec![155, dx, src, kk], s1)
        } else if (dx == src) {
            s1
        } else {
            xa_be_x64_emit(vec![copy_op, dx, src], s1)
        }
    } else {
        None
    }
}

/// Whether a SIMD instruction touches a 32-byte vector (its result, stored value or movemask source), whose only
/// lowering is the register-resident fast path: the 16-byte memory-staged paths would silently truncate it.
pub fn xa_be_x64_v_wide_inst_p(opstr: Val, args: Val, d0_ty: Val, valtbl: Val) -> Val {
    al_or(xa_be_x64_wide_ty_p(d0_ty), || xa_be_x64_wide_ops_p(args, valtbl))
}

/// Memory-staged `v.extract` from a source of at most 16 bytes in any location (spilled vector, integer lane, 16-byte
/// sub-vector): the source is staged into tmp0 through a saved XMM temp; a float lane or a 4/8/16-byte sub-vector is
/// loaded from tmp0 into the destination through that temp, an integer lane loads 8 bytes into r11 and is
/// sign-extended from its width (the AArch64 lowering's convention). 256-bit sources never get here (fail closed).
pub fn xa_be_x64_emit_v_extract_mem(src_op: Val, k: Val, d0_xloc: Val, d0_ty: Val, valtbl: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let sty = xa_air_v_op_type(src_op, valtbl);
    let svi = xa_be_x64_vec_info(sty);
    let ety = nth(0, svi);
    let eb = nth(2, svi);
    let vec_p = (pairp(d0_ty) && al_eq(head(d0_ty), sym("vec")));
    let db = (if al_truthy(&(vec_p)) { xa_be_x64_v_bytes(d0_ty) } else { eb });
    let tmp0 = xa_be_x64_fr_tmp0(fr);
    let off = al_wrap((tmp0 + al_wrap((k * db))));
    let dx = xa_be_x64_op_xmm_id(d0_xloc);
    let tx = xa_be_x64_pick_xmm_temp(fr, (if (dx >= 0) { vec![dx] } else { None }));
    let s0 = {
        let __th_1 = st;
        let __th_2 = xa_be_x64_emit(vec![12, 4, 16], __th_1);
        let __th_3 = xa_be_x64_emit(vec![98, 4, 0, tx], __th_2);
        let __th_4 = xa_be_x64_load_op_xmm(src_op, tx, loc_map, vmap, fr, data_map, __th_3);
        xa_be_x64_emit(vec![98, 5, tmp0, tx], __th_4)
    };
    let s1 = if (al_truthy(&(vec_p)) || al_truthy(&(xa_be_x64_v_float_p(ety)))) {
        {
            let ld = (if (db == 16) { 97 } else { (if (db == 8) { 95 } else { (if (db == 4) { 114 } else { panic!("{}", concat("x64 SIMD: v.extract of a ", concat(db.to_string(), "-byte part is unsupported"))) }) }) });
            let __th_1 = s0;
            let __th_2 = xa_be_x64_emit(vec![ld, tx, 5, off], __th_1);
            xa_be_x64_store_xmm(d0_xloc, tx, fr, __th_2)
        }
    } else {
        {
            let sh = al_wrap((64 - al_wrap((8 * eb))));
            let s2 = xa_be_x64_emit(vec![2, 11, 5, off], s0);
            let s3 = if (sh > 0) {
                {
                    let __th_1 = s2;
                    let __th_2 = xa_be_x64_emit(vec![34, 11, sh], __th_1);
                    xa_be_x64_emit(vec![36, 11, sh], __th_2)
                }
            } else {
                s2
            };
            xa_be_x64_store_gpr(d0_xloc, 11, s3)
        }
    };
    let __th_1 = s1;
    let __th_2 = xa_be_x64_emit(vec![97, tx, 4, 0], __th_1);
    xa_be_x64_emit(vec![11, 4, 16], __th_2)
}

/// Memory-staged `v.widen` into a destination of at most 16 bytes (f32 lanes to f64, i32 lanes to i64, sign-extended)
/// for operands in any location: the source is staged into tmp0 through a saved XMM temp, each low lane is
/// converted into tmp1 (cvtss2sd, or an r11 shl/sar sign extension), and tmp1 is stored to the destination.
pub fn xa_be_x64_emit_v_widen_mem(src_op: Val, d0_xloc: Val, d0_ty: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let vi = xa_be_x64_vec_info(d0_ty);
    let lanes = nth(1, vi);
    let fl_p = (nth(0, vi) == "f64");
    let tmp0 = xa_be_x64_fr_tmp0(fr);
    let tmp1 = xa_be_x64_fr_tmp1(fr);
    let dx = xa_be_x64_op_xmm_id(d0_xloc);
    let tx = xa_be_x64_pick_xmm_temp(fr, (if (dx >= 0) { vec![dx] } else { None }));
    let __th_1 = {
        let __th_1 = st;
        let __th_2 = xa_be_x64_emit(vec![12, 4, 16], __th_1);
        let __th_3 = xa_be_x64_emit(vec![98, 4, 0, tx], __th_2);
        let __th_4 = xa_be_x64_load_op_xmm(src_op, tx, loc_map, vmap, fr, data_map, __th_3);
        xa_be_x64_emit(vec![98, 5, tmp0, tx], __th_4)
    };
    let __th_2 = xa_be_x64_emit_v_widen_lanes(0, lanes, fl_p, tmp0, tmp1, tx, __th_1);
    let __th_3 = xa_be_x64_emit(vec![97, tx, 5, tmp1], __th_2);
    let __th_4 = xa_be_x64_store_xmm(d0_xloc, tx, fr, __th_3);
    let __th_5 = xa_be_x64_emit(vec![97, tx, 4, 0], __th_4);
    xa_be_x64_emit(vec![11, 4, 16], __th_5)
}

/// Converts staged lanes k..lanes-1 of `xa-be-x64-emit-v-widen-mem` (4-byte sources in tmp0, 8-byte results in tmp1).
pub fn xa_be_x64_emit_v_widen_lanes(k: Val, lanes: Val, fl_p: Val, tmp0: Val, tmp1: Val, tx: Val, st: Val) -> Val {
    if (k >= lanes) {
        st
    } else {
        xa_be_x64_emit_v_widen_lanes(al_wrap((k + 1)), lanes, fl_p, tmp0, tmp1, tx, if al_truthy(&(fl_p)) {
            {
                let __th_1 = st;
                let __th_2 = xa_be_x64_emit(vec![114, tx, 5, al_wrap((tmp0 + al_wrap((4 * k))))], __th_1);
                let __th_3 = xa_be_x64_emit(vec![116, tx, tx], __th_2);
                xa_be_x64_emit(vec![96, 5, al_wrap((tmp1 + al_wrap((8 * k)))), tx], __th_3)
            }
        } else {
            {
                let __th_1 = st;
                let __th_2 = xa_be_x64_emit(vec![2, 11, 5, al_wrap((tmp0 + al_wrap((4 * k))))], __th_1);
                let __th_3 = xa_be_x64_emit(vec![34, 11, 32], __th_2);
                let __th_4 = xa_be_x64_emit(vec![36, 11, 32], __th_3);
                xa_be_x64_emit(vec![3, 5, al_wrap((tmp1 + al_wrap((8 * k)))), 11], __th_4)
            }
        })
    }
}

