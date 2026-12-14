// [Alien pure view (rust) | 106 fns, 0 structs | 0 effectful]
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

/// Counts the number of active arena frames currently nested on a LIFO region stack.
pub fn xa_air_v_stack_arena_depth(rstk: Val, acc: Val) -> Val {
    if rstk.is_none() {
        acc
    } else if al_eq(head(rstk), sym("arena")) {
        xa_air_v_stack_arena_depth(tail(rstk), al_wrap((acc + 1)))
    } else {
        xa_air_v_stack_arena_depth(tail(rstk), acc)
    }
}

/// Returns the innermost active (catch hid blk idx) frame on a LIFO region stack, or nil.
pub fn xa_air_v_stack_catch_frame(rstk: Val) -> Val {
    if rstk.is_none() {
        None
    } else if (pairp(head(rstk)) && al_eq(head(head(rstk)), sym("catch"))) {
        head(rstk)
    } else {
        xa_air_v_stack_catch_frame(tail(rstk))
    }
}

/// Returns the arena nesting depth strictly below the innermost active catch frame on `rstk`.
pub fn xa_air_v_stack_catch_arena_depth(rstk: Val) -> Val {
    if rstk.is_none() {
        0
    } else if (pairp(head(rstk)) && al_eq(head(head(rstk)), sym("catch"))) {
        xa_air_v_stack_arena_depth(tail(rstk), 0)
    } else {
        xa_air_v_stack_catch_arena_depth(tail(rstk))
    }
}

/// Rejects handler uses of SSA values defined in the same block at or after the h.catch.enter site.
pub fn xa_air_v_check_late_catch_vars(vars: Val, ce_blk: Val, ce_idx: Val, valtbl: Val, fn_name: Val, blk_name: Val, src: Val, errs: Val) -> Val {
    if vars.is_none() {
        errs
    } else {
        let vn = head(vars);
        let ve = xa_air_v_val_entry(vn, valtbl);
        if ve.is_none() {
            xa_air_v_check_late_catch_vars(tail(vars), ce_blk, ce_idx, valtbl, fn_name, blk_name, src, errs)
        } else {
            let def_blk = nth(3, ve);
            let def_idx = nth(4, ve);
            if ((def_blk == ce_blk) && (def_idx >= ce_idx)) {
                xa_air_v_check_late_catch_vars(tail(vars), ce_blk, ce_idx, valtbl, fn_name, blk_name, src, xa_air_v_push_err(
                    errs,
                    fn_name,
                    blk_name,
                    src,
                    concat("Catch handler uses value ", concat(vn.to_string(), " defined after h.catch.enter"))
                ))
            } else {
                xa_air_v_check_late_catch_vars(tail(vars), ce_blk, ce_idx, valtbl, fn_name, blk_name, src, errs)
            }
        }
    }
}

/// Audits all instruction and terminator uses in a handler block for post-h.catch.enter definitions.
pub fn xa_air_v_check_late_handler_blk(hblk: Val, ce_blk: Val, ce_idx: Val, valtbl: Val, fn_name: Val, errs: Val) -> Val {
    let bname = xa_air_blk_name(hblk);
    let insts = xa_air_blk_insts(hblk);
    let n = xa_air_v_ninsts(insts);
    let e1 = xa_air_v_check_late_handler_insts(insts, 0, n, ce_blk, ce_idx, valtbl, fn_name, bname, errs);
    let term = xa_air_blk_term(hblk);
    if term.is_none() {
        e1
    } else {
        xa_air_v_check_late_catch_vars(xa_air_v_term_vars(term), ce_blk, ce_idx, valtbl, fn_name, bname, xa_air_term_src(term), e1)
    }
}

/// Checks all instructions in a handler-reachable block for illegal late-catch variable uses.
pub fn xa_air_v_check_late_handler_insts(insts: Val, i: Val, n: Val, ce_blk: Val, ce_idx: Val, valtbl: Val, fn_name: Val, blk_name: Val, errs: Val) -> Val {
    if (i >= n) {
        errs
    } else {
        let inst = xa_air_v_inst_at(insts, i);
        xa_air_v_check_late_handler_insts(insts, al_wrap((i + 1)), n, ce_blk, ce_idx, valtbl, fn_name, blk_name, xa_air_v_check_late_catch_vars(xa_air_v_inst_vars(inst), ce_blk, ce_idx, valtbl, fn_name, blk_name, xa_air_inst_src(inst), errs))
    }
}

/// Enqueues unvisited successor blocks onto a traversal worklist while updating the visited set.
pub fn xa_air_v_push_unvisited(succs: Val, wl: Val, visited: Val) -> Val {
    if succs.is_none() {
        cons(wl, visited)
    } else {
        let s = head(succs);
        if al_truthy(&(xa_sb_has_p(s, visited))) {
            xa_air_v_push_unvisited(tail(succs), wl, visited)
        } else {
            xa_air_v_push_unvisited(tail(succs), cons(s, wl), xa_sb_put(s, true, visited))
        }
    }
}

/// Worklist traversal checking all blocks reachable from a catch handler for post-h.catch.enter uses.
pub fn xa_air_v_check_late_handler_wl(wl: Val, visited: Val, ce_blk: Val, ce_idx: Val, blocks: Val, succs_m: Val, valtbl: Val, fn_name: Val, errs: Val) -> Val {
    if wl.is_none() {
        errs
    } else {
        let bid = head(wl);
        let rem = tail(wl);
        let blk = xa_air_v_blk_at(blocks, bid);
        let e1 = xa_air_v_check_late_handler_blk(blk, ce_blk, ce_idx, valtbl, fn_name, errs);
        let succs = xa_sb_get_val(bid, succs_m);
        let pr = xa_air_v_push_unvisited(succs, rem, visited);
        xa_air_v_check_late_handler_wl(head(pr), tail(pr), ce_blk, ce_idx, blocks, succs_m, valtbl, fn_name, e1)
    }
}

/// Initiates handler reachability checking (excluding re-entry to the catch block) for late variable uses.
pub fn xa_air_v_check_late_handler_reach(hid: Val, ce_blk: Val, ce_idx: Val, blocks: Val, succs_m: Val, valtbl: Val, fn_name: Val, errs: Val) -> Val {
    if (hid == ce_blk) {
        errs
    } else {
        let vis = xa_sb_put(hid, true, xa_sb_put(ce_blk, true, HashMap::new()));
        xa_air_v_check_late_handler_wl(vec![hid], vis, ce_blk, ce_idx, blocks, succs_m, valtbl, fn_name, errs)
    }
}

/// Abstractly executes catch/arena enter and exit ops on the LIFO region stack, flagging non-LIFO mismatches.
pub fn xa_air_v_step_region_insts(insts: Val, i: Val, n: Val, b: Val, rstk: Val, blocks: Val, blkidx: Val, succs_m: Val, valtbl: Val, fn_name: Val, blk_name: Val, errs: Val, handler_targets: Val) -> Val {
    if (i >= n) {
        vec![rstk, errs, reverse(handler_targets)]
    } else {
        let inst = xa_air_v_inst_at(insts, i);
        let op = xa_air_inst_op(inst);
        let opstr = op.to_string();
        let flags = xa_air_v_op_flags(xa_air_op_info(op));
        let src = xa_air_inst_src(inst);
        if ((!((flags & 128) == 0)) || (opstr == "h.catch.enter")) {
            let hes = xa_air_v_inst_handler_edges_args(xa_air_inst_args(inst), blkidx, None);
            let hid = (if pairp(hes) { head(head(hes)) } else { None });
            let e1 = (if hid.is_none() { errs } else { (if succs_m.is_none() { xa_air_v_check_late_handler_blk(xa_air_v_blk_at(blocks, hid), b, i, valtbl, fn_name, errs) } else { xa_air_v_check_late_handler_reach(hid, b, i, blocks, succs_m, valtbl, fn_name, errs) }) });
            let nht = (if hid.is_none() { handler_targets } else { cons(vec![hid, rstk], handler_targets) });
            let nr = cons(vec![sym("catch"), hid, b, i], rstk);
            xa_air_v_step_region_insts(insts, al_wrap((i + 1)), n, b, nr, blocks, blkidx, succs_m, valtbl, fn_name, blk_name, e1, nht)
        } else if ((!((flags & 256) == 0)) || (opstr == "h.catch.exit")) {
            if (rstk.is_none() || (!(pairp(head(rstk)) && al_eq(head(head(rstk)), sym("catch"))))) {
                xa_air_v_step_region_insts(insts, al_wrap((i + 1)), n, b, rstk, blocks, blkidx, succs_m, valtbl, fn_name, blk_name, xa_air_v_push_err(
                    errs,
                    fn_name,
                    blk_name,
                    src,
                    "h.catch.exit without matching active catch frame (non-LIFO)"
                ), handler_targets)
            } else {
                xa_air_v_step_region_insts(insts, al_wrap((i + 1)), n, b, tail(rstk), blocks, blkidx, succs_m, valtbl, fn_name, blk_name, errs, handler_targets)
            }
        } else if ((!((flags & 32) == 0)) || (opstr == "h.arena.enter")) {
            xa_air_v_step_region_insts(insts, al_wrap((i + 1)), n, b, cons(sym("arena"), rstk), blocks, blkidx, succs_m, valtbl, fn_name, blk_name, errs, handler_targets)
        } else if ((!((flags & 64) == 0)) || (opstr == "h.arena.exit")) {
            if (rstk.is_none() || (!(al_eq(head(rstk), sym("arena"))))) {
                xa_air_v_step_region_insts(insts, al_wrap((i + 1)), n, b, rstk, blocks, blkidx, succs_m, valtbl, fn_name, blk_name, xa_air_v_push_err(
                    errs,
                    fn_name,
                    blk_name,
                    src,
                    "h.arena.exit without matching active arena frame (non-LIFO)"
                ), handler_targets)
            } else {
                xa_air_v_step_region_insts(insts, al_wrap((i + 1)), n, b, tail(rstk), blocks, blkidx, succs_m, valtbl, fn_name, blk_name, errs, handler_targets)
            }
        } else {
            xa_air_v_step_region_insts(insts, al_wrap((i + 1)), n, b, rstk, blocks, blkidx, succs_m, valtbl, fn_name, blk_name, errs, handler_targets)
        }
    }
}

/// Propagates an exit region stack to successor blocks and flags stack mismatches at CFG merge points.
pub fn xa_air_v_prop_rstack_targets(targets: Val, rstk: Val, blocks: Val, rstack_m: Val, wl: Val, in_wl: Val, fn_name: Val, src: Val, errs: Val) -> Val {
    if targets.is_none() {
        vec![rstack_m, wl, in_wl, errs]
    } else {
        let tb = head(targets);
        let rh = xa_sb_get(tb, rstack_m);
        if rh.is_none() {
            let wp = xa_air_v_wl_push(tb, wl, in_wl);
            xa_air_v_prop_rstack_targets(tail(targets), rstk, blocks, xa_sb_put(tb, rstk, rstack_m), head(wp), tail(wp), fn_name, src, errs)
        } else if (tail(rh) == rstk) {
            xa_air_v_prop_rstack_targets(tail(targets), rstk, blocks, rstack_m, wl, in_wl, fn_name, src, errs)
        } else {
            let tbname = xa_air_blk_name(xa_air_v_blk_at(blocks, tb));
            xa_air_v_prop_rstack_targets(tail(targets), rstk, blocks, rstack_m, wl, in_wl, fn_name, src, xa_air_v_push_err(
                errs,
                fn_name,
                tbname,
                src,
                concat("Region stack mismatch at merge block ", tbname.to_string())
            ))
        }
    }
}

/// Propagates the pre-catch region stack to each h.catch.enter handler target.
pub fn xa_air_v_prop_rstack_handlers(hlist: Val, blocks: Val, rstack_m: Val, wl: Val, in_wl: Val, fn_name: Val, errs: Val) -> Val {
    if hlist.is_none() {
        vec![rstack_m, wl, in_wl, errs]
    } else {
        let h = head(hlist);
        let res = xa_air_v_prop_rstack_targets(vec![head(h)], nth(1, h), blocks, rstack_m, wl, in_wl, fn_name, None, errs);
        xa_air_v_prop_rstack_handlers(tail(hlist), blocks, head(res), nth(1, res), nth(2, res), fn_name, nth(3, res))
    }
}

/// Worklist pass verifying consistent LIFO catch/arena stacks across reachable blocks and empty stacks on exit.
pub fn xa_air_v_region_depth_loop(wl: Val, in_wl: Val, blocks: Val, blkidx: Val, succs_m: Val, valtbl: Val, rstack_m: Val, fn_name: Val, errs: Val) -> Val {
    if wl.is_none() {
        cons(rstack_m, errs)
    } else {
        let b = head(wl);
        let rem_wl = tail(wl);
        let rem_iwl = xa_air_v_set_del(b, in_wl);
        let rh = xa_sb_get(b, rstack_m);
        let rstk = tail(rh);
        let blk = xa_air_v_blk_at(blocks, b);
        let bname = xa_air_blk_name(blk);
        let insts = xa_air_blk_insts(blk);
        let sres = xa_air_v_step_region_insts(insts, 0, xa_air_v_ninsts(insts), b, rstk, blocks, blkidx, succs_m, valtbl, fn_name, bname, errs, None);
        let orstk = head(sres);
        let e1 = nth(1, sres);
        let htargets = nth(2, sres);
        let term = xa_air_blk_term(blk);
        let e2 = if term.is_none() {
            e1
        } else {
            {
                let top = xa_air_term_op(term).to_string();
                let tsrc = xa_air_term_src(term);
                if (top == "ret") {
                    if orstk.is_none() {
                        e1
                    } else {
                        xa_air_v_push_err(e1, fn_name, bname, tsrc, "ret with non-empty catch/arena region stack")
                    }
                } else if al_truthy(&(xa_air_v_tailcall_op_p(top))) {
                    if orstk.is_none() {
                        e1
                    } else {
                        xa_air_v_push_err(e1, fn_name, bname, tsrc, concat(top, " illegal inside catch/arena region"))
                    }
                } else {
                    e1
                }
            }
        };
        let tedges = if term.is_none() {
            None
        } else {
            xa_air_v_term_edges_loop(xa_air_term_args(term), blkidx, None)
        };
        let tsuccs = xa_air_v_edges_to_succs(tedges, None);
        let pres1 = xa_air_v_prop_rstack_targets(tsuccs, orstk, blocks, rstack_m, rem_wl, rem_iwl, fn_name, (if term.is_none() { None } else { xa_air_term_src(term) }), e2);
        let pres2 = xa_air_v_prop_rstack_handlers(htargets, blocks, head(pres1), nth(1, pres1), nth(2, pres1), fn_name, nth(3, pres1));
        xa_air_v_region_depth_loop(nth(1, pres2), nth(2, pres2), blocks, blkidx, succs_m, valtbl, head(pres2), fn_name, nth(3, pres2))
    }
}

/// Moves arena-allocated SSA values deeper than the new arena depth from live avals into the killed set.
pub fn xa_air_v_kill_arena_above(vnames: Val, avals: Val, killed: Val, new_ad: Val) -> Val {
    if vnames.is_none() {
        cons(avals, killed)
    } else {
        let vn = head(vnames);
        let ad = xa_sb_get_val(vn, avals);
        if ((!ad.is_none()) && (ad > new_ad)) {
            xa_air_v_kill_arena_above(tail(vnames), xa_air_v_set_del(vn, avals), xa_sb_put(vn, true, killed), new_ad)
        } else {
            xa_air_v_kill_arena_above(tail(vnames), avals, killed, new_ad)
        }
    }
}

/// Records newly defined val destinations at the current arena depth and clears them from the killed set.
pub fn xa_air_v_add_arena_dsts(dsts: Val, ad: Val, avals: Val, killed: Val) -> Val {
    if dsts.is_none() {
        cons(avals, killed)
    } else {
        let d = head(dsts);
        let nm = xa_air_v_dst_name(d);
        let ty = xa_air_v_dst_type(d);
        let k2 = xa_air_v_set_del(nm, killed);
        let a2 = if ((ad > 0) && al_truthy(&(xa_air_v_type_is_p(ty, "val")))) {
            xa_sb_put(nm, ad, avals)
        } else {
            avals
        };
        xa_air_v_add_arena_dsts(tail(dsts), ad, a2, k2)
    }
}

/// Reports verifier errors whenever an instruction or terminator references an arena val killed by h.arena.exit.
pub fn xa_air_v_check_killed_vars(vars: Val, killed: Val, emit_p: Val, fn_name: Val, blk_name: Val, src: Val, errs: Val) -> Val {
    if (emit_p.is_none() || vars.is_none()) {
        errs
    } else {
        let vn = head(vars);
        if (!(al_truthy(&(xa_sb_has_p(vn, killed))))) {
            xa_air_v_check_killed_vars(tail(vars), killed, emit_p, fn_name, blk_name, src, errs)
        } else {
            xa_air_v_check_killed_vars(tail(vars), killed, emit_p, fn_name, blk_name, src, xa_air_v_push_err(
                errs,
                fn_name,
                blk_name,
                src,
                concat("Use of killed arena val ", concat(vn.to_string(), " after h.arena.exit"))
            ))
        }
    }
}

/// Steps arena-lifetime tracking across a block, killing values on h.arena.exit and collecting handler snapshots.
pub fn xa_air_v_step_arena_insts(insts: Val, i: Val, n: Val, rstk: Val, avals: Val, killed: Val, ordered_vars: Val, blkidx: Val, emit_p: Val, fn_name: Val, blk_name: Val, errs: Val, handler_outs: Val) -> Val {
    if (i >= n) {
        vec![rstk, avals, killed, errs, handler_outs]
    } else {
        let inst = xa_air_v_inst_at(insts, i);
        let op = xa_air_inst_op(inst);
        let opstr = op.to_string();
        let flags = xa_air_v_op_flags(xa_air_op_info(op));
        let dsts = xa_air_inst_dsts(inst);
        let src = xa_air_inst_src(inst);
        let ad = xa_air_v_stack_arena_depth(rstk, 0);
        let e1 = xa_air_v_check_killed_vars(xa_air_v_inst_vars(inst), killed, emit_p, fn_name, blk_name, src, errs);
        let cf = xa_air_v_stack_catch_frame(rstk);
        let nh1 = if ((!cf.is_none()) && (!((nth(1, cf)).is_none())) && al_truthy(&(xa_air_v_any_call_op_p(opstr)))) {
            {
                let hid = nth(1, cf);
                let h_ad = xa_air_v_stack_catch_arena_depth(rstk);
                let akeys = (if (avals.is_none() || (avals.len() == 0)) { None } else { map_keys(avals) });
                let kres = xa_air_v_kill_arena_above(akeys, avals, killed, h_ad);
                cons(vec![vec![vec![hid, None, true]], head(kres), tail(kres)], handler_outs)
            }
        } else {
            handler_outs
        };
        if ((!((flags & 128) == 0)) || (opstr == "h.catch.enter")) {
            let hedges = xa_air_v_inst_handler_edges_args(xa_air_inst_args(inst), blkidx, None);
            let akeys = (if (avals.is_none() || (avals.len() == 0)) { None } else { map_keys(avals) });
            let res = xa_air_v_kill_arena_above(akeys, avals, killed, ad);
            let hout = vec![hedges, head(res), tail(res)];
            let dk = xa_air_v_add_arena_dsts(dsts, ad, avals, killed);
            let hid = (if pairp(hedges) { head(head(hedges)) } else { None });
            let nr = cons(vec![sym("catch"), hid, 0, 0], rstk);
            xa_air_v_step_arena_insts(insts, al_wrap((i + 1)), n, nr, head(dk), tail(dk), ordered_vars, blkidx, emit_p, fn_name, blk_name, e1, cons(hout, nh1))
        } else if ((!((flags & 256) == 0)) || (opstr == "h.catch.exit")) {
            let nr = if (pairp(rstk) && pairp(head(rstk)) && al_eq(head(head(rstk)), sym("catch"))) {
                tail(rstk)
            } else {
                rstk
            };
            let nad = xa_air_v_stack_arena_depth(nr, 0);
            let dk = xa_air_v_add_arena_dsts(dsts, nad, avals, killed);
            xa_air_v_step_arena_insts(insts, al_wrap((i + 1)), n, nr, head(dk), tail(dk), ordered_vars, blkidx, emit_p, fn_name, blk_name, e1, nh1)
        } else if ((!((flags & 32) == 0)) || (opstr == "h.arena.enter")) {
            let nr = cons(sym("arena"), rstk);
            let nad = al_wrap((ad + 1));
            let dk = xa_air_v_add_arena_dsts(dsts, nad, avals, killed);
            xa_air_v_step_arena_insts(insts, al_wrap((i + 1)), n, nr, head(dk), tail(dk), ordered_vars, blkidx, emit_p, fn_name, blk_name, e1, nh1)
        } else if ((!((flags & 64) == 0)) || (opstr == "h.arena.exit")) {
            let nr = (if (pairp(rstk) && al_eq(head(rstk), sym("arena"))) { tail(rstk) } else { rstk });
            let nad = xa_air_v_stack_arena_depth(nr, 0);
            let akeys = (if (avals.is_none() || (avals.len() == 0)) { None } else { map_keys(avals) });
            let kres = xa_air_v_kill_arena_above(akeys, avals, killed, nad);
            let dk = xa_air_v_add_arena_dsts(dsts, nad, head(kres), tail(kres));
            xa_air_v_step_arena_insts(insts, al_wrap((i + 1)), n, nr, head(dk), tail(dk), ordered_vars, blkidx, emit_p, fn_name, blk_name, e1, nh1)
        } else {
            let dk = xa_air_v_add_arena_dsts(dsts, ad, avals, killed);
            xa_air_v_step_arena_insts(insts, al_wrap((i + 1)), n, rstk, head(dk), tail(dk), ordered_vars, blkidx, emit_p, fn_name, blk_name, e1, nh1)
        }
    }
}

/// Joins two arena-depth maps at a merge point by taking the maximum (deepest) arena depth per value.
pub fn xa_air_v_merge_arena_vals_loop(keys: Val, m1: Val, m2: Val, acc: Val) -> Val {
    if keys.is_none() {
        acc
    } else {
        let k = head(keys);
        let v1 = xa_sb_get_val(k, m1);
        let v2 = xa_sb_get_val(k, m2);
        if (v1.is_none() && v2.is_none()) {
            xa_air_v_merge_arena_vals_loop(tail(keys), m1, m2, acc)
        } else if v1.is_none() {
            xa_air_v_merge_arena_vals_loop(tail(keys), m1, m2, xa_sb_put(k, v2, acc))
        } else if v2.is_none() {
            xa_air_v_merge_arena_vals_loop(tail(keys), m1, m2, xa_sb_put(k, v1, acc))
        } else {
            let v = (if (v1 >= v2) { v1 } else { v2 });
            xa_air_v_merge_arena_vals_loop(tail(keys), m1, m2, xa_sb_put(k, v, acc))
        }
    }
}

/// Checks key-by-key depth equality between two arena-value depth maps of equal size.
pub fn xa_air_v_arena_vals_eq_loop(keys: Val, m1: Val, m2: Val) -> Val {
    if keys.is_none() {
        true
    } else {
        let k = head(keys);
        let v1 = xa_sb_get_val(k, m1);
        let v2 = xa_sb_get_val(k, m2);
        if (v1.is_none() && v2.is_none()) {
            xa_air_v_arena_vals_eq_loop(tail(keys), m1, m2)
        } else if (v1.is_none() || v2.is_none()) {
            None
        } else if (v1 == v2) {
            xa_air_v_arena_vals_eq_loop(tail(keys), m1, m2)
        } else {
            None
        }
    }
}

/// Tests whether two arena-value depth maps are identical for dataflow fixpoint convergence.
pub fn xa_air_v_arena_vals_eq_p(m1: Val, m2: Val, ordered_vars: Val) -> Val {
    let n1 = (if m1.is_none() { 0 } else { m1.len() });
    let n2 = (if m2.is_none() { 0 } else { m2.len() });
    if (!(n1 == n2)) {
        None
    } else if (n1 == 0) {
        true
    } else {
        xa_air_v_arena_vals_eq_loop(map_keys(m1), m1, m2)
    }
}

/// Transfers arena-depth and killed status from edge arguments to a successor block's parameters.
pub fn xa_air_v_arena_edge_params(arg_ops: Val, params: Val, tb_ad: Val, aout: Val, kout: Val, aacc: Val, kacc: Val) -> Val {
    if (arg_ops.is_none() || params.is_none()) {
        cons(aacc, kacc)
    } else {
        let aop = head(arg_ops);
        let bp = head(params);
        let bnm = xa_air_v_param_name(bp);
        let bty = xa_air_v_param_type(bp);
        if al_eq(xa_air_v_op_tag(aop), sym("var")) {
            let anm = xa_air_v_op_arg1(aop);
            let k2 = (if (!(al_truthy(&(xa_sb_has_p(anm, kout))))) { kacc } else { xa_sb_put(bnm, true, kacc) });
            let ad = xa_sb_get_val(anm, aout);
            let a2 = if (al_truthy(&(xa_air_v_type_is_p(bty, "val"))) && (!ad.is_none())) {
                xa_sb_put(bnm, ad, aacc)
            } else {
                aacc
            };
            xa_air_v_arena_edge_params(tail(arg_ops), tail(params), tb_ad, aout, kout, a2, k2)
        } else {
            xa_air_v_arena_edge_params(tail(arg_ops), tail(params), tb_ad, aout, kout, aacc, kacc)
        }
    }
}

/// Propagates arena-value and killed sets across outgoing CFG edges, enqueuing successors on changes.
pub fn xa_air_v_prop_arena_edges(edges: Val, aout: Val, kout: Val, blocks: Val, rstack_m: Val, ain_m: Val, kin_m: Val, wl: Val, in_wl: Val, ordered_vars: Val) -> Val {
    if edges.is_none() {
        vec![ain_m, kin_m, wl, in_wl]
    } else {
        let ed = head(edges);
        let tb = head(ed);
        let arg_ops = nth(1, ed);
        let tblk = xa_air_v_blk_at(blocks, tb);
        let tparams = xa_air_blk_params(tblk);
        let rh = xa_sb_get(tb, rstack_m);
        let tb_ad = (if rh.is_none() { 0 } else { xa_air_v_stack_arena_depth(tail(rh), 0) });
        let aclean = xa_air_v_set_del_params(tparams, aout);
        let kclean = xa_air_v_set_del_params(tparams, kout);
        let ep = xa_air_v_arena_edge_params(arg_ops, tparams, tb_ad, aout, kout, aclean, kclean);
        let edge_a = head(ep);
        let edge_k = tail(ep);
        let old_ah = xa_sb_get(tb, ain_m);
        let old_kh = xa_sb_get(tb, kin_m);
        let seen_p = (!old_ah.is_none());
        let new_a = (if seen_p.is_none() { edge_a } else { (if (tail(old_ah).is_none() || (tail(old_ah).len() == 0)) { edge_a } else { (if (edge_a.is_none() || (edge_a.len() == 0)) { tail(old_ah) } else { xa_air_v_merge_arena_vals_loop(map_keys(edge_a), tail(old_ah), edge_a, tail(old_ah)) }) }) });
        let new_k = (if seen_p.is_none() { edge_k } else { xa_air_v_set_union(tail(old_kh), edge_k, ordered_vars) });
        let changed = if seen_p.is_none() {
            true
        } else {
            if (!(al_truthy(&(xa_air_v_arena_vals_eq_p(tail(old_ah), new_a, ordered_vars))))) {
                true
            } else {
                xa_air_v_set_grew_p(tail(old_kh), new_k)
            }
        };
        let wp = (if al_truthy(&(changed)) { xa_air_v_wl_push(tb, wl, in_wl) } else { cons(wl, in_wl) });
        xa_air_v_prop_arena_edges(tail(edges), aout, kout, blocks, rstack_m, xa_sb_put(tb, new_a, ain_m), xa_sb_put(tb, new_k, kin_m), head(wp), tail(wp), ordered_vars)
    }
}

/// Propagates mid-block catch/call arena snapshots to handler targets during arena dataflow.
pub fn xa_air_v_prop_arena_handlers(houts: Val, blocks: Val, rstack_m: Val, ain_m: Val, kin_m: Val, wl: Val, in_wl: Val, ordered_vars: Val) -> Val {
    if houts.is_none() {
        vec![ain_m, kin_m, wl, in_wl]
    } else {
        let ho = head(houts);
        let res = xa_air_v_prop_arena_edges(head(ho), nth(1, ho), nth(2, ho), blocks, rstack_m, ain_m, kin_m, wl, in_wl, ordered_vars);
        xa_air_v_prop_arena_handlers(tail(houts), blocks, rstack_m, head(res), nth(1, res), nth(2, res), nth(3, res), ordered_vars)
    }
}

/// Forward fixpoint dataflow computing may-be-arena-allocated and may-be-killed value sets across blocks.
pub fn xa_air_v_arena_df_loop(wl: Val, in_wl: Val, blocks: Val, blkidx: Val, rstack_m: Val, ain_m: Val, kin_m: Val, ordered_vars: Val) -> Val {
    if wl.is_none() {
        cons(ain_m, kin_m)
    } else {
        let b = head(wl);
        let rem_wl = tail(wl);
        let rem_iwl = xa_air_v_set_del(b, in_wl);
        let rh = xa_sb_get(b, rstack_m);
        if rh.is_none() {
            xa_air_v_arena_df_loop(rem_wl, rem_iwl, blocks, blkidx, rstack_m, ain_m, kin_m, ordered_vars)
        } else {
            let rstk = tail(rh);
            let blk = xa_air_v_blk_at(blocks, b);
            let insts = xa_air_blk_insts(blk);
            let ai = {
                let h = xa_sb_get(b, ain_m);
                if h.is_none() {
                    HashMap::new()
                } else {
                    tail(h)
                }
            };
            let ki = {
                let h = xa_sb_get(b, kin_m);
                if h.is_none() {
                    HashMap::new()
                } else {
                    tail(h)
                }
            };
            let sres = xa_air_v_step_arena_insts(insts, 0, xa_air_v_ninsts(insts), rstk, ai, ki, ordered_vars, blkidx, None, None, None, None, None);
            let orstk = head(sres);
            let aout = nth(1, sres);
            let kout = nth(2, sres);
            let houts0 = nth(4, sres);
            let term = xa_air_blk_term(blk);
            let cf = xa_air_v_stack_catch_frame(orstk);
            let houts = if ((!term.is_none()) &&
                    (!cf.is_none()) &&
                    (!((nth(1, cf)).is_none())) &&
                    (xa_air_term_op(term).to_string() == "h.catch-ret")) {
                {
                    let hid = nth(1, cf);
                    let h_ad = xa_air_v_stack_catch_arena_depth(orstk);
                    let akeys = (if (aout.is_none() || (aout.len() == 0)) { None } else { map_keys(aout) });
                    let kres = xa_air_v_kill_arena_above(akeys, aout, kout, h_ad);
                    cons(vec![vec![vec![hid, None, true]], head(kres), tail(kres)], houts0)
                }
            } else {
                houts0
            };
            let tedges = if term.is_none() {
                None
            } else {
                xa_air_v_term_edges_loop(xa_air_term_args(term), blkidx, None)
            };
            let p1 = xa_air_v_prop_arena_edges(tedges, aout, kout, blocks, rstack_m, ain_m, kin_m, rem_wl, rem_iwl, ordered_vars);
            let p2 = xa_air_v_prop_arena_handlers(houts, blocks, rstack_m, head(p1), nth(1, p1), nth(2, p1), nth(3, p1), ordered_vars);
            xa_air_v_arena_df_loop(nth(2, p2), nth(3, p2), blocks, blkidx, rstack_m, head(p2), nth(1, p2), ordered_vars)
        }
    }
}

/// Emits final use-after-h.arena.exit diagnostics across all blocks using the converged arena dataflow result.
pub fn xa_air_v_arena_emit_blks(blocks: Val, b: Val, nb: Val, rstack_m: Val, ain_m: Val, kin_m: Val, ordered_vars: Val, blkidx: Val, fn_name: Val, errs: Val) -> Val {
    if (b >= nb) {
        errs
    } else {
        let rh = xa_sb_get(b, rstack_m);
        let rstk = (if rh.is_none() { None } else { tail(rh) });
        let blk = xa_air_v_blk_at(blocks, b);
        let bname = xa_air_blk_name(blk);
        let insts = xa_air_blk_insts(blk);
        let ai = {
            let h = xa_sb_get(b, ain_m);
            if h.is_none() {
                HashMap::new()
            } else {
                tail(h)
            }
        };
        let ki = {
            let h = xa_sb_get(b, kin_m);
            if h.is_none() {
                HashMap::new()
            } else {
                tail(h)
            }
        };
        let sres = xa_air_v_step_arena_insts(insts, 0, xa_air_v_ninsts(insts), rstk, ai, ki, ordered_vars, blkidx, true, fn_name, bname, errs, None);
        let kout = nth(2, sres);
        let e1 = nth(3, sres);
        let term = xa_air_blk_term(blk);
        let e2 = if term.is_none() {
            e1
        } else {
            xa_air_v_check_killed_vars(xa_air_v_term_vars(term), kout, true, fn_name, bname, xa_air_term_src(term), e1)
        };
        xa_air_v_arena_emit_blks(blocks, al_wrap((b + 1)), nb, rstack_m, ain_m, kin_m, ordered_vars, blkidx, fn_name, e2)
    }
}

/// Checks unreachable blocks in isolation for non-LIFO region ops and ret/tailcall with open regions.
pub fn xa_air_v_check_unreach_regions(blocks: Val, b: Val, nb: Val, rstack_m: Val, blkidx: Val, succs_m: Val, valtbl: Val, fn_name: Val, errs: Val) -> Val {
    if (b >= nb) {
        errs
    } else if al_truthy(&(xa_sb_has_p(b, rstack_m))) {
        xa_air_v_check_unreach_regions(blocks, al_wrap((b + 1)), nb, rstack_m, blkidx, succs_m, valtbl, fn_name, errs)
    } else {
        let blk = xa_air_v_blk_at(blocks, b);
        let bname = xa_air_blk_name(blk);
        let insts = xa_air_blk_insts(blk);
        let sres = xa_air_v_step_region_insts(insts, 0, xa_air_v_ninsts(insts), b, None, blocks, blkidx, succs_m, valtbl, fn_name, bname, errs, None);
        let orstk = head(sres);
        let e1 = nth(1, sres);
        let term = xa_air_blk_term(blk);
        let e2 = if term.is_none() {
            e1
        } else {
            {
                let top = xa_air_term_op(term).to_string();
                let tsrc = xa_air_term_src(term);
                if ((top == "ret") && (!orstk.is_none())) {
                    xa_air_v_push_err(e1, fn_name, bname, tsrc, "ret with non-empty catch/arena region stack")
                } else if (al_truthy(&(xa_air_v_tailcall_op_p(top))) && (!orstk.is_none())) {
                    xa_air_v_push_err(e1, fn_name, bname, tsrc, concat(top, " illegal inside catch/arena region"))
                } else {
                    e1
                }
            }
        };
        xa_air_v_check_unreach_regions(blocks, al_wrap((b + 1)), nb, rstack_m, blkidx, succs_m, valtbl, fn_name, e2)
    }
}

/// Orchestrates LIFO catch/arena stack verification and (when arena ops exist) arena lifetime kill checking.
pub fn xa_air_v_check_regions_cfg(fn_: Val, ordered_vars: Val, check_arena_p: Val, succs_m: Val, errs: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = xa_air_v_nblks(blocks);
    let blkidx = xa_air_fn_blkidx(fn_);
    let valtbl = xa_air_fn_valtbl(fn_);
    let fn_name = xa_air_fn_name(fn_);
    let dres = xa_air_v_region_depth_loop(vec![0], xa_sb_put(0, true, HashMap::new()), blocks, blkidx, succs_m, valtbl, xa_sb_put(0, None, HashMap::new()), fn_name, errs);
    let rstack_m = head(dres);
    let e1 = tail(dres);
    let e2 = xa_air_v_check_unreach_regions(blocks, 0, nb, rstack_m, blkidx, succs_m, valtbl, fn_name, e1);
    if check_arena_p.is_none() {
        cons(rstack_m, e2)
    } else {
        let ares = xa_air_v_arena_df_loop(vec![0], xa_sb_put(0, true, HashMap::new()), blocks, blkidx, rstack_m, xa_sb_put(0, HashMap::new(), HashMap::new()), xa_sb_put(0, HashMap::new(), HashMap::new()), ordered_vars);
        cons(
            rstack_m,
            xa_air_v_arena_emit_blks(blocks, 0, nb, rstack_m, head(ares), tail(ares), ordered_vars, blkidx, fn_name, e2)
        )
    }
}

/// Builds the CFG and runs region verification with optional arena-kill checking.
pub fn xa_air_v_check_regions_ext(fn_: Val, ordered_vars: Val, check_arena_p: Val, errs: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = xa_air_v_nblks(blocks);
    let blkidx = xa_air_fn_blkidx(fn_);
    let cfg = xa_air_v_build_cfg_loop(
        blocks,
        0,
        nb,
        blkidx,
        HashMap::new(),
        HashMap::new(),
        HashMap::new(),
        HashMap::new(),
        HashMap::new()
    );
    xa_air_v_check_regions_cfg(fn_, ordered_vars, check_arena_p, nth(1, cfg), errs)
}

/// Runs full catch/arena region and arena-kill verification on a function.
pub fn xa_air_v_check_regions(fn_: Val, ordered_vars: Val, errs: Val) -> Val {
    xa_air_v_check_regions_ext(fn_, ordered_vars, true, errs)
}

/// Tests whether any var operand in an argument list is present in a taint or tracking map.
pub fn xa_air_v_args_any_in_map_p(args: Val, m: Val) -> Val {
    if args.is_none() {
        None
    } else {
        let a = head(args);
        if (al_eq(xa_air_v_op_tag(a), sym("var")) && al_truthy(&(xa_sb_has_p(xa_air_v_op_arg1(a), m)))) {
            true
        } else {
            xa_air_v_args_any_in_map_p(tail(args), m)
        }
    }
}

/// Tests whether an instruction introduces or propagates a raw heap ptr (l.addr/l.alloc or tainted ptr input).
pub fn xa_air_v_inst_defines_heap_ptr_p(inst: Val, hptrs: Val) -> Val {
    let dsts = xa_air_inst_dsts(inst);
    let opstr = xa_air_inst_op(inst).to_string();
    if dsts.is_none() {
        None
    } else if ((opstr == "l.addr") || (opstr == "l.alloc") || (opstr == "l.alloc.fill")) {
        true
    } else if al_truthy(&(xa_air_v_type_is_p(xa_air_v_dst_type(head(dsts)), "ptr"))) {
        xa_air_v_args_any_in_map_p(xa_air_inst_args(inst), hptrs)
    } else {
        None
    }
}

/// Scans a block's instructions to taint newly defined heap-derived ptr SSA values.
pub fn xa_air_v_heap_ptr_insts(insts: Val, i: Val, n: Val, m: Val, changed: Val) -> Val {
    if (i >= n) {
        cons(m, changed)
    } else {
        let inst = xa_air_v_inst_at(insts, i);
        let dsts = xa_air_inst_dsts(inst);
        if (pairp(dsts) && al_truthy(&(xa_air_v_inst_defines_heap_ptr_p(inst, m)))) {
            let dnm = xa_air_v_dst_name(head(dsts));
            if (!(al_truthy(&(xa_sb_has_p(dnm, m))))) {
                xa_air_v_heap_ptr_insts(insts, al_wrap((i + 1)), n, xa_sb_put(dnm, true, m), true)
            } else {
                xa_air_v_heap_ptr_insts(insts, al_wrap((i + 1)), n, m, changed)
            }
        } else {
            xa_air_v_heap_ptr_insts(insts, al_wrap((i + 1)), n, m, changed)
        }
    }
}

/// Propagates heap-pointer taint from CFG edge arguments into successor block parameters.
pub fn xa_air_v_heap_ptr_edge_params(arg_ops: Val, params: Val, hptrs: Val, changed: Val) -> Val {
    if (arg_ops.is_none() || params.is_none()) {
        cons(hptrs, changed)
    } else {
        let aop = head(arg_ops);
        let pname = xa_air_v_param_name(head(params));
        if (al_eq(xa_air_v_op_tag(aop), sym("var")) &&
            al_truthy(&(xa_sb_has_p(xa_air_v_op_arg1(aop), hptrs))) &&
            (!(al_truthy(&(xa_sb_has_p(pname, hptrs)))))) {
            xa_air_v_heap_ptr_edge_params(tail(arg_ops), tail(params), xa_sb_put(pname, true, hptrs), true)
        } else {
            xa_air_v_heap_ptr_edge_params(tail(arg_ops), tail(params), hptrs, changed)
        }
    }
}

/// Propagates heap-pointer taint along all outgoing CFG edges of a block.
pub fn xa_air_v_heap_ptr_prop_edges(edges: Val, blocks: Val, hptrs: Val, changed: Val) -> Val {
    if edges.is_none() {
        cons(hptrs, changed)
    } else {
        let ed = head(edges);
        let tb = head(ed);
        let tparams = xa_air_blk_params(xa_air_v_blk_at(blocks, tb));
        let res = xa_air_v_heap_ptr_edge_params(nth(1, ed), tparams, hptrs, changed);
        xa_air_v_heap_ptr_prop_edges(tail(edges), blocks, head(res), tail(res))
    }
}

/// Iterates heap-pointer taint propagation over all blocks and edges until fixpoint.
pub fn xa_air_v_heap_ptr_fixpoint(blocks: Val, b: Val, nb: Val, edges_m: Val, hptrs: Val, changed: Val) -> Val {
    if (b >= nb) {
        if changed.is_none() {
            hptrs
        } else {
            xa_air_v_heap_ptr_fixpoint(blocks, 0, nb, edges_m, hptrs, None)
        }
    } else {
        let blk = xa_air_v_blk_at(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let r1 = xa_air_v_heap_ptr_insts(insts, 0, xa_air_v_ninsts(insts), hptrs, changed);
        let edges = xa_sb_get_val(b, edges_m);
        let r2 = xa_air_v_heap_ptr_prop_edges(edges, blocks, head(r1), tail(r1));
        xa_air_v_heap_ptr_fixpoint(blocks, al_wrap((b + 1)), nb, edges_m, head(r2), tail(r2))
    }
}

/// Computes the set of all SSA ptr values that may point into the GC-managed heap.
pub fn xa_air_v_compute_heap_ptrs(blocks: Val, edges_m: Val) -> Val {
    xa_air_v_heap_ptr_fixpoint(blocks, 0, xa_air_v_nblks(blocks), edges_m, HashMap::new(), None)
}

/// Lists low-level store/atomic opcodes that bypass the GC write barrier and require a young base for val stores.
pub fn xa_air_v_wb_op_p(opstr: Val) -> Val {
    (
        (opstr == "l.store") ||
        (
            (opstr == "l.store.vol") ||
            (
                (opstr == "l.storex") ||
                (
                    (opstr == "l.store.rel") ||
                    (
                        (opstr == "l.store.sc") ||
                        ((opstr == "l.cas") || ((opstr == "l.xchg") || (opstr == "v.store")))
                    )
                )
            )
        )
    )
}

/// Extracts the stored value operand(s) from a barrier-less store, l.xchg, or l.cas instruction.
pub fn xa_air_v_wb_val_ops(opstr: Val, args: Val) -> Val {
    let has_ty = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")));
    let rem = (if al_truthy(&(has_ty)) { tail(args) } else { args });
    if ((opstr == "l.store") ||
        (opstr == "l.store.vol") ||
        (opstr == "l.store.rel") ||
        (opstr == "l.store.sc") ||
        (opstr == "l.xchg")) {
        if (pairp(rem) && pairp(tail(tail(rem)))) {
            vec![nth(2, rem)]
        } else {
            None
        }
    } else if (opstr == "l.cas") {
        if (pairp(rem) && pairp(tail(tail(tail(rem))))) {
            vec![nth(2, rem), nth(3, rem)]
        } else {
            None
        }
    } else if ((opstr == "l.storex") || (opstr == "v.store")) {
        if pairp(rem) {
            vec![head(reverse(rem))]
        } else {
            None
        }
    } else {
        None
    }
}

/// Tests whether any operand in a list has GC-managed val type.
pub fn xa_air_v_any_op_is_val_p(ops: Val, valtbl: Val) -> Val {
    if ops.is_none() {
        None
    } else if al_truthy(&(xa_air_v_type_is_p(xa_air_v_op_type(head(ops), valtbl), "val"))) {
        true
    } else {
        xa_air_v_any_op_is_val_p(tail(ops), valtbl)
    }
}

/// Rejects barrier-less val stores into a val or heap-ptr base not provably young (requiring l.store.wb).
pub fn xa_air_v_check_wb_inst(inst: Val, valtbl: Val, hptrs: Val, yset: Val, emit_p: Val, fn_name: Val, blk_name: Val, errs: Val) -> Val {
    if emit_p.is_none() {
        errs
    } else {
        let opstr = xa_air_inst_op(inst).to_string();
        if xa_air_v_wb_op_p(opstr).is_none() {
            errs
        } else {
            let args = xa_air_inst_args(inst);
            let has_ty = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")));
            let mty = (if al_truthy(&(has_ty)) { xa_air_v_op_arg1(head(args)) } else { None });
            let rem = (if al_truthy(&(has_ty)) { tail(args) } else { args });
            let base_op = (if pairp(rem) { head(rem) } else { None });
            let val_ops = xa_air_v_wb_val_ops(opstr, args);
            let is_val_store = al_or(xa_air_v_type_is_p(mty, "val"), || xa_air_v_any_op_is_val_p(val_ops, valtbl));
            if (is_val_store.is_none() || (!(al_eq(xa_air_v_op_tag(base_op), sym("var"))))) {
                errs
            } else {
                let bname = xa_air_v_op_arg1(base_op);
                let bty = xa_air_v_val_type(bname, valtbl);
                let needs_young = al_or(xa_air_v_type_is_p(bty, "val"), || xa_sb_has_p(bname, hptrs));
                if (al_truthy(&(needs_young)) && (!(al_truthy(&(xa_sb_has_p(bname, yset)))))) {
                    xa_air_v_push_err(
                        errs,
                        fn_name,
                        blk_name,
                        xa_air_inst_src(inst),
                        xa_cat4(
                            "Plain ",
                            opstr,
                            " of val into non-young base ",
                            concat(bname.to_string(), " (requires l.store.wb)")
                        )
                    )
                } else {
                    errs
                }
            }
        }
    }
}

/// Tests whether an h.refine operand list attempts to assert the young fact.
pub fn xa_air_v_args_have_young_fact_p(args: Val) -> Val {
    if args.is_none() {
        None
    } else {
        let a = head(args);
        if (al_eq(xa_air_v_op_tag(a), sym("imm-fact")) && (xa_air_v_op_arg1(a).to_string() == "young")) {
            true
        } else {
            xa_air_v_args_have_young_fact_p(tail(args))
        }
    }
}

/// Rejects destinations carrying a young fact not backed by the verifier's recomputed young set.
pub fn xa_air_v_check_young_dsts(dsts: Val, opstr: Val, args: Val, valtbl: Val, inst_facts: Val, yset: Val, emit_p: Val, fn_name: Val, blk_name: Val, src: Val, errs: Val) -> Val {
    if (emit_p.is_none() || dsts.is_none()) {
        errs
    } else {
        let dname = xa_air_v_dst_name(head(dsts));
        let vfacts = xa_air_v_val_facts(dname, valtbl);
        let has_y = al_or(
            xa_air_v_has_fact_p(vfacts, "young"),
            || al_or(
                xa_air_v_has_fact_p(inst_facts, "young"),
                || (if (opstr == "h.refine") { xa_air_v_args_have_young_fact_p(args) } else { None })
            )
        );
        if (al_truthy(&(has_y)) && (!(al_truthy(&(xa_sb_has_p(dname, yset)))))) {
            xa_air_v_check_young_dsts(tail(dsts), opstr, args, valtbl, inst_facts, yset, emit_p, fn_name, blk_name, src, xa_air_v_push_err(
                errs,
                fn_name,
                blk_name,
                src,
                concat("Value ", concat(dname.to_string(), " carries young fact but is not provably young"))
            ))
        } else {
            xa_air_v_check_young_dsts(tail(dsts), opstr, args, valtbl, inst_facts, yset, emit_p, fn_name, blk_name, src, errs)
        }
    }
}

/// Recomputes provably young values through a block, killing at safepoints/arenas and birthing on small l.alloc.
pub fn xa_air_v_step_young_insts(insts: Val, i: Val, n: Val, yset: Val, valtbl: Val, hptrs: Val, fn_map: Val, priv_p: Val, emit_p: Val, fn_name: Val, blk_name: Val, errs: Val) -> Val {
    if (i >= n) {
        cons(yset, errs)
    } else {
        let inst = xa_air_v_inst_at(insts, i);
        let op = xa_air_inst_op(inst);
        let opstr = op.to_string();
        let args = xa_air_inst_args(inst);
        let dsts = xa_air_inst_dsts(inst);
        let ifacts = xa_air_inst_facts(inst);
        let src = xa_air_inst_src(inst);
        let flags = xa_air_v_op_flags(xa_air_op_info(op));
        let e1 = if al_truthy(&(priv_p)) {
            errs
        } else {
            xa_air_v_check_wb_inst(inst, valtbl, hptrs, yset, emit_p, fn_name, blk_name, errs)
        };
        let kills_y = al_or(
            xa_air_v_safepoint_op_p(inst, opstr, flags, fn_map, priv_p),
            || ((!((flags & 96) == 0)) || ((opstr == "h.arena.enter") || (opstr == "h.arena.exit")))
        );
        let y1 = (if al_truthy(&(kills_y)) { HashMap::new() } else { yset });
        let y2 = (if ((opstr == "l.alloc") || (opstr == "l.alloc.fill")) { if (pairp(dsts) && pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-i"))) {
            {
                let sz = xa_air_v_op_arg1(head(args));
                if ((sz > 0) && (sz <= xa_air_young_max()) && (al_mod(sz, 8) == 0)) {
                    xa_sb_put(xa_air_v_dst_name(head(dsts)), true, y1)
                } else {
                    y1
                }
            }
        } else {
            y1
        } } else { (if (opstr == "l.tag") { if (pairp(dsts) &&
                pairp(args) &&
                al_eq(xa_air_v_op_tag(head(args)), sym("var")) &&
                al_truthy(&(xa_sb_has_p(xa_air_v_op_arg1(head(args)), y1)))) {
            xa_sb_put(xa_air_v_dst_name(head(dsts)), true, y1)
        } else {
            y1
        } } else { xa_air_v_set_del_dsts(dsts, y1) }) });
        let e2 = xa_air_v_check_young_dsts(dsts, opstr, args, valtbl, ifacts, y2, emit_p, fn_name, blk_name, src, e1);
        xa_air_v_step_young_insts(insts, al_wrap((i + 1)), n, y2, valtbl, hptrs, fn_map, priv_p, emit_p, fn_name, blk_name, e2)
    }
}

/// Propagates provably young membership from CFG edge arguments to successor block parameters.
pub fn xa_air_v_young_edge_params(arg_ops: Val, params: Val, yout: Val, m: Val) -> Val {
    if (arg_ops.is_none() || params.is_none()) {
        m
    } else {
        let aop = head(arg_ops);
        let pname = xa_air_v_param_name(head(params));
        if (al_eq(xa_air_v_op_tag(aop), sym("var")) &&
            al_truthy(&(xa_sb_has_p(xa_air_v_op_arg1(aop), yout)))) {
            xa_air_v_young_edge_params(tail(arg_ops), tail(params), yout, xa_sb_put(pname, true, m))
        } else {
            xa_air_v_young_edge_params(tail(arg_ops), tail(params), yout, m)
        }
    }
}

/// Computes the must-be-young set at block entry by intersecting incoming edges (emptying on handler edges).
pub fn xa_air_v_young_meet_in(in_edges: Val, bparams: Val, yout_m: Val, ordered_vars: Val, acc: Val, has_any: Val) -> Val {
    if in_edges.is_none() {
        if al_truthy(&(has_any)) {
            acc
        } else {
            HashMap::new()
        }
    } else {
        let ed = head(in_edges);
        let pred = head(ed);
        let arg_ops = nth(1, ed);
        let handler_p = nth(2, ed);
        let ph = xa_sb_get(pred, yout_m);
        if ph.is_none() {
            xa_air_v_young_meet_in(tail(in_edges), bparams, yout_m, ordered_vars, acc, has_any)
        } else if al_truthy(&(handler_p)) {
            HashMap::new()
        } else {
            let py = tail(ph);
            let clean_py = xa_air_v_set_del_params(bparams, py);
            let edge_y = xa_air_v_young_edge_params(arg_ops, bparams, py, clean_py);
            if has_any.is_none() {
                xa_air_v_young_meet_in(tail(in_edges), bparams, yout_m, ordered_vars, edge_y, true)
            } else {
                xa_air_v_young_meet_in(tail(in_edges), bparams, yout_m, ordered_vars, xa_air_v_set_inter(acc, edge_y, ordered_vars), true)
            }
        }
    }
}

/// Tests whether a block's instruction sequence contains any non-tail call instruction.
pub fn xa_air_v_blk_has_catch_call_p(insts: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let opstr = (xa_air_inst_op(xa_air_v_inst_at(insts, i))).to_string();
        if al_truthy(&(xa_air_v_any_call_op_p(opstr))) {
            true
        } else {
            xa_air_v_blk_has_catch_call_p(insts, al_wrap((i + 1)), n)
        }
    }
}

/// Forward must-analysis worklist computing provably young entry and exit sets across reachable blocks.
pub fn xa_air_v_young_df_loop(wl: Val, in_wl: Val, blocks: Val, succs_m: Val, in_edges_m: Val, yin_m: Val, yout_m: Val, valtbl: Val, hptrs: Val, fn_map: Val, priv_p: Val, ordered_vars: Val) -> Val {
    if wl.is_none() {
        cons(yin_m, yout_m)
    } else {
        let b = head(wl);
        let rem_wl = tail(wl);
        let rem_iwl = xa_air_v_set_del(b, in_wl);
        let blk = xa_air_v_blk_at(blocks, b);
        let bparams = xa_air_blk_params(blk);
        let new_yin = if (b == 0) {
            HashMap::new()
        } else {
            {
                let ies = xa_sb_get_val(b, in_edges_m);
                xa_air_v_young_meet_in(ies, bparams, yout_m, ordered_vars, None, None)
            }
        };
        let old_yin_h = xa_sb_get(b, yin_m);
        let old_yout_h = xa_sb_get(b, yout_m);
        let need_run = (
            old_yout_h.is_none() ||
            (
                old_yin_h.is_none() ||
                (!(al_truthy(&(xa_air_v_set_eq_p(tail(old_yin_h), new_yin, ordered_vars)))))
            )
        );
        if need_run.is_none() {
            xa_air_v_young_df_loop(rem_wl, rem_iwl, blocks, succs_m, in_edges_m, yin_m, yout_m, valtbl, hptrs, fn_map, priv_p, ordered_vars)
        } else {
            let insts = xa_air_blk_insts(blk);
            let sres = xa_air_v_step_young_insts(insts, 0, xa_air_v_ninsts(insts), new_yin, valtbl, hptrs, fn_map, priv_p, None, None, None, None);
            let new_yout = head(sres);
            let succs = xa_sb_get_val(b, succs_m);
            let wp = if (old_yout_h.is_none() ||
                    (!(al_truthy(&(xa_air_v_set_eq_p(tail(old_yout_h), new_yout, ordered_vars)))))) {
                xa_air_v_wl_push_list(succs, rem_wl, rem_iwl)
            } else {
                cons(rem_wl, rem_iwl)
            };
            xa_air_v_young_df_loop(head(wp), tail(wp), blocks, succs_m, in_edges_m, xa_sb_put(b, new_yin, yin_m), xa_sb_put(b, new_yout, yout_m), valtbl, hptrs, fn_map, priv_p, ordered_vars)
        }
    }
}

/// Rejects block parameters carrying a young fact that does not hold on all incoming paths.
pub fn xa_air_v_check_young_blk_params(params: Val, yin: Val, valtbl: Val, fn_name: Val, blk_name: Val, errs: Val) -> Val {
    if params.is_none() {
        errs
    } else {
        let p = head(params);
        let nm = xa_air_v_param_name(p);
        let pfacts = xa_air_v_param_facts(p);
        let vfacts = xa_air_v_val_facts(nm, valtbl);
        let has_y = al_or(xa_air_v_has_fact_p(pfacts, "young"), || xa_air_v_has_fact_p(vfacts, "young"));
        if (al_truthy(&(has_y)) && (!(al_truthy(&(xa_sb_has_p(nm, yin)))))) {
            xa_air_v_check_young_blk_params(tail(params), yin, valtbl, fn_name, blk_name, xa_air_v_push_err(
                errs,
                fn_name,
                blk_name,
                None,
                concat("Parameter ", concat(nm.to_string(), " carries young fact but is not provably young on all paths"))
            ))
        } else {
            xa_air_v_check_young_blk_params(tail(params), yin, valtbl, fn_name, blk_name, errs)
        }
    }
}

/// Emits young-fact and write-barrier violations across all blocks using converged young entry sets.
pub fn xa_air_v_young_emit_blks(blocks: Val, b: Val, nb: Val, rpo_num: Val, yin_m: Val, valtbl: Val, hptrs: Val, fn_map: Val, priv_p: Val, fn_name: Val, errs: Val) -> Val {
    if (b >= nb) {
        errs
    } else {
        let blk = xa_air_v_blk_at(blocks, b);
        let bname = xa_air_blk_name(blk);
        let yin = if (!(al_truthy(&(xa_sb_has_p(b, rpo_num))))) {
            HashMap::new()
        } else {
            {
                let h = xa_sb_get(b, yin_m);
                if h.is_none() {
                    HashMap::new()
                } else {
                    tail(h)
                }
            }
        };
        let e1 = xa_air_v_check_young_blk_params(xa_air_blk_params(blk), yin, valtbl, fn_name, bname, errs);
        let insts = xa_air_blk_insts(blk);
        let sres = xa_air_v_step_young_insts(insts, 0, xa_air_v_ninsts(insts), yin, valtbl, hptrs, fn_map, priv_p, true, fn_name, bname, e1);
        xa_air_v_young_emit_blks(blocks, al_wrap((b + 1)), nb, rpo_num, yin_m, valtbl, hptrs, fn_map, priv_p, fn_name, tail(sres))
    }
}

/// Runs the young recomputation dataflow pass and checks young facts and write-barrier invariants.
pub fn xa_air_v_check_young_and_wb(fn_: Val, rpo: Val, rpo_num: Val, succs_m: Val, in_edges_m: Val, hptrs: Val, fn_map: Val, priv_p: Val, ordered_vars: Val, errs: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = xa_air_v_nblks(blocks);
    let valtbl = xa_air_fn_valtbl(fn_);
    let fn_name = xa_air_fn_name(fn_);
    let winit = xa_air_v_wl_init_loop(rpo, None, HashMap::new());
    let dfres = xa_air_v_young_df_loop(head(winit), tail(winit), blocks, succs_m, in_edges_m, HashMap::new(), HashMap::new(), valtbl, hptrs, fn_map, priv_p, ordered_vars);
    xa_air_v_young_emit_blks(blocks, 0, nb, rpo_num, head(dfres), valtbl, hptrs, fn_map, priv_p, fn_name, errs)
}

/// Reports Rule P1 violations when an instruction or terminator reads a raw ptr poisoned by a safepoint.
pub fn xa_air_v_check_p1_vars(vars: Val, poisoned: Val, emit_p: Val, fn_name: Val, blk_name: Val, src: Val, errs: Val) -> Val {
    if (emit_p.is_none() || vars.is_none()) {
        errs
    } else {
        let vn = head(vars);
        if (!(al_truthy(&(xa_sb_has_p(vn, poisoned))))) {
            xa_air_v_check_p1_vars(tail(vars), poisoned, emit_p, fn_name, blk_name, src, errs)
        } else {
            xa_air_v_check_p1_vars(tail(vars), poisoned, emit_p, fn_name, blk_name, src, xa_air_v_push_err(
                errs,
                fn_name,
                blk_name,
                src,
                concat("Rule P1 violation: ptr ", concat(vn.to_string(), " used after a safepoint"))
            ))
        }
    }
}

/// Reports Rule P1 violations when a live heap ptr is passed to a safepointing external or closure call.
pub fn xa_air_v_check_p1_call_ptrs(vars: Val, defd: Val, emit_p: Val, opstr: Val, fn_name: Val, blk_name: Val, src: Val, errs: Val) -> Val {
    if (emit_p.is_none() || vars.is_none()) {
        errs
    } else {
        let vn = head(vars);
        if (!(al_truthy(&(xa_sb_has_p(vn, defd))))) {
            xa_air_v_check_p1_call_ptrs(tail(vars), defd, emit_p, opstr, fn_name, blk_name, src, errs)
        } else {
            xa_air_v_check_p1_call_ptrs(tail(vars), defd, emit_p, opstr, fn_name, blk_name, src, xa_air_v_push_err(
                errs,
                fn_name,
                blk_name,
                src,
                xa_cat4("Rule P1 violation: live heap ptr ", vn.to_string(), " passed to safepointing ", opstr)
            ))
        }
    }
}

/// Marks all currently live ptr variables in defd as poisoned upon crossing a GC safepoint.
pub fn xa_air_v_poison_all(keys: Val, defd: Val, poisoned: Val) -> Val {
    if keys.is_none() {
        poisoned
    } else {
        let k = head(keys);
        if (!(al_truthy(&(xa_sb_has_p(k, defd))))) {
            xa_air_v_poison_all(tail(keys), defd, poisoned)
        } else {
            xa_air_v_poison_all(tail(keys), defd, xa_sb_put(k, true, poisoned))
        }
    }
}

/// Records newly defined ptr-typed instruction destinations into the live defd set.
pub fn xa_air_v_add_ptr_dsts(dsts: Val, defd: Val) -> Val {
    if dsts.is_none() {
        defd
    } else {
        let d = head(dsts);
        let nd = if al_truthy(&(xa_air_v_type_is_p(xa_air_v_dst_type(d), "ptr"))) {
            xa_sb_put(xa_air_v_dst_name(d), true, defd)
        } else {
            defd
        };
        xa_air_v_add_ptr_dsts(tail(dsts), nd)
    }
}

/// Propagates safepoint poisoning to ptr destinations derived from already-poisoned operands.
pub fn xa_air_v_poison_ptr_dsts(dsts: Val, poisoned: Val) -> Val {
    if dsts.is_none() {
        poisoned
    } else {
        let d = head(dsts);
        let np = if al_truthy(&(xa_air_v_type_is_p(xa_air_v_dst_type(d), "ptr"))) {
            xa_sb_put(xa_air_v_dst_name(d), true, poisoned)
        } else {
            poisoned
        };
        xa_air_v_poison_ptr_dsts(tail(dsts), np)
    }
}

/// Rule P1 pseudo-root standing for every memory word that may hold a stored raw ptr: a safepoint poisons it like a
/// live SSA ptr, and a ptr reloaded from memory afterwards inherits that poison ("(mem)" is never an AIR SSA name).
pub fn xa_air_v_p1_mem_key() -> Val {
    "(mem)"
}

/// True when a store or atomic writes a live SSA ptr (a member of `defd`) into memory.
pub fn xa_air_v_p1_stores_ptr_p(opstr: Val, args: Val, defd: Val) -> Val {
    if al_truthy(&(xa_air_v_ptr_mem_store_op_p(opstr))) {
        {
            let v = xa_air_v_last_arg(args);
            if al_eq(xa_air_v_op_tag(v), sym("var")) {
                xa_sb_has_p(xa_air_v_op_arg1(v), defd)
            } else {
                None
            }
        }
    } else {
        None
    }
}

/// True iff every block in vector `blks[i..n)` already holds vector-form instructions.
// local
fn xa_air_v_p1_blks_vec_p(blks: Val, i: i64, n: i64) -> bool {
    if (i >= n) {
        true
    } else if (!(vecp(xa_air_blk_insts(al_vec_ref(blks, i))))) {
        None
    } else {
        xa_air_v_p1_blks_vec_p(blks, al_wrap((i + 1)), n)
    }
}

/// Normalizes list-form blocks and per-block instruction lists into flat vectors for dense P1 checking.
// local
fn xa_air_v_p1_norm(src: Val, i: i64, n: i64, acc: Val) -> Vec<Val> {
    if al_truthy(&((if vecp(src) { (i >= n) } else { src.is_none() }))) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let blk = (if vecp(src) { al_vec_ref(src, i) } else { head(src) });
        let is = xa_air_blk_insts(blk);
        let nb = if vecp(is) {
            blk
        } else {
            xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                xa_air_list_to_vec(is),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            )
        };
        xa_air_v_p1_norm((if vecp(src) { src } else { tail(src) }), al_wrap((i + 1)), n, cons(nb, acc))
    }
}

/// Runs Rule P1 verification on `fn` using dense bitsets (normalizing list-form AIR fixtures once if needed).
pub fn xa_air_v_p1_run(fn_: Val, rpo_num: Val, rstack_m: Val, fn_map: Val, priv_p: Val, errs: Val) -> Val {
    let raw = xa_air_fn_blocks(fn_);
    let blocks = (if vecp(raw) { if al_truthy(&(xa_air_v_p1_blks_vec_p(raw, 0, raw.len()))) {
        raw
    } else {
        xa_air_v_p1_norm(raw, 0, raw.len(), None)
    } } else { (if raw.is_none() { vec![] } else { xa_air_v_p1_norm(raw, 0, 0, None) }) });
    let nb = blocks.len();
    let valtbl = xa_air_fn_valtbl(fn_);
    if (nb <= 0) {
        errs
    } else {
        let c1 = xa_air_v_p1_col_all(
            xa_air_fn_params(fn_),
            blocks,
            0,
            nb,
            None,
            None,
            0,
            None,
            0,
            None,
            valtbl,
            HashMap::new(),
            1,
            None
        );
        if (!(al_truthy(&(nth(2, c1))))) {
            errs
        } else {
            let pmap = nth(0, c1);
            let nbits = nth(1, c1);
            let nw = al_wrap((al_wrap(al_div(al_wrap((nbits - 1)), 58)) + 1));
            let zbs = (if (nw == 1) { 0 } else { vec![0; (nw) as usize] });
            let b0d0 = xa_air_v_p1_bs_seed(xa_air_fn_params(fn_), valtbl, pmap, zbs, nw);
            let b0d = xa_air_v_p1_bs_seed(xa_air_blk_params(blocks[0]), valtbl, pmap, b0d0, nw);
            let ctx = vec![pmap, nw, zbs, blocks, xa_air_fn_blkidx(fn_), fn_map, priv_p, rstack_m, xa_air_fn_name(fn_)];
            let df = xa_air_v_p1_bs_df(
                vec![0],
                ctx,
                vec_set(xa_air_mk_vec_fill(nb, zbs), 0, b0d),
                xa_air_mk_vec_fill(nb, zbs),
                i64_vec_set(vec![0; (nb) as usize], 0, 1),
                i64_vec_set(vec![0; (nb) as usize], 0, 1)
            );
            xa_air_v_p1_bs_emit(blocks, 0, nb, rpo_num, nth(0, df), nth(1, df), nth(2, df), ctx, errs)
        }
    }
}

/// Transfers live and poisoned ptr status from CFG edge arguments to successor block parameters.
pub fn xa_air_v_p1_edge_params(arg_ops: Val, params: Val, dout: Val, pout: Val, dacc: Val, pacc: Val) -> Val {
    if (arg_ops.is_none() || params.is_none()) {
        cons(dacc, pacc)
    } else {
        let aop = head(arg_ops);
        let pname = xa_air_v_param_name(head(params));
        if al_eq(xa_air_v_op_tag(aop), sym("var")) {
            let anm = xa_air_v_op_arg1(aop);
            let d2 = (if (!(al_truthy(&(xa_sb_has_p(anm, dout))))) { dacc } else { xa_sb_put(pname, true, dacc) });
            let p2 = (if (!(al_truthy(&(xa_sb_has_p(anm, pout))))) { pacc } else { xa_sb_put(pname, true, pacc) });
            xa_air_v_p1_edge_params(tail(arg_ops), tail(params), dout, pout, d2, p2)
        } else {
            xa_air_v_p1_edge_params(tail(arg_ops), tail(params), dout, pout, dacc, pacc)
        }
    }
}

/// Propagates Rule P1 defd and poisoned sets along outgoing CFG edges, enqueuing successors on growth.
pub fn xa_air_v_p1_prop_edges(edges: Val, dout: Val, pout: Val, blocks: Val, din_m: Val, pin_m: Val, wl: Val, in_wl: Val, ordered_vars: Val) -> Val {
    if edges.is_none() {
        vec![din_m, pin_m, wl, in_wl]
    } else {
        let ed = head(edges);
        let tb = head(ed);
        let arg_ops = nth(1, ed);
        let tblk = xa_air_v_blk_at(blocks, tb);
        let tparams = xa_air_blk_params(tblk);
        let dclean = xa_air_v_set_del_params(tparams, dout);
        let pclean = xa_air_v_set_del_params(tparams, pout);
        let ep = xa_air_v_p1_edge_params(arg_ops, tparams, dout, pout, dclean, pclean);
        let edge_d = head(ep);
        let edge_p = tail(ep);
        let old_dh = xa_sb_get(tb, din_m);
        let old_ph = xa_sb_get(tb, pin_m);
        let seen_p = (!old_dh.is_none());
        let new_d = (if seen_p.is_none() { edge_d } else { xa_air_v_set_union(tail(old_dh), edge_d, ordered_vars) });
        let new_p = (if seen_p.is_none() { edge_p } else { xa_air_v_set_union(tail(old_ph), edge_p, ordered_vars) });
        let changed = if seen_p.is_none() {
            true
        } else {
            al_or(xa_air_v_set_grew_p(tail(old_dh), new_d), || xa_air_v_set_grew_p(tail(old_ph), new_p))
        };
        let wp = (if al_truthy(&(changed)) { xa_air_v_wl_push(tb, wl, in_wl) } else { cons(wl, in_wl) });
        xa_air_v_p1_prop_edges(tail(edges), dout, pout, blocks, xa_sb_put(tb, new_d, din_m), xa_sb_put(tb, new_p, pin_m), head(wp), tail(wp), ordered_vars)
    }
}

/// Propagates mid-block catch/call Rule P1 states (with live ptrs poisoned) to handler targets.
pub fn xa_air_v_p1_prop_handlers(hstates: Val, blkidx: Val, blocks: Val, din_m: Val, pin_m: Val, wl: Val, in_wl: Val, ordered_vars: Val) -> Val {
    if hstates.is_none() {
        vec![din_m, pin_m, wl, in_wl]
    } else {
        let hs = head(hstates);
        let raw = head(hs);
        let hedges = if (pairp(raw) && pairp(head(raw)) && numberp(head(head(raw)))) {
            raw
        } else {
            xa_air_v_inst_handler_edges_args(raw, blkidx, None)
        };
        let res = xa_air_v_p1_prop_edges(hedges, nth(1, hs), nth(2, hs), blocks, din_m, pin_m, wl, in_wl, ordered_vars);
        xa_air_v_p1_prop_handlers(tail(hstates), blkidx, blocks, head(res), nth(1, res), nth(2, res), nth(3, res), ordered_vars)
    }
}

/// Determines whether a tailcall terminator may trigger GC, honoring callee effects and privileged nogc.
pub fn xa_air_v_tailcall_safepoint_p(term: Val, fn_map: Val, priv_p: Val) -> Val {
    let opstr = xa_air_term_op(term).to_string();
    let args = xa_air_term_args(term);
    let attrs = xa_air_term_attrs(term);
    if ((opstr == "tailcall") || (opstr == "tailcall.u")) {
        let cname = xa_air_v_callee_name(args);
        if cname.is_none() {
            true
        } else {
            let callee = xa_sb_get_val(cname, fn_map);
            if callee.is_none() {
                true
            } else {
                let ceff = xa_air_fn_effects(callee);
                if ceff.is_none() {
                    None
                } else {
                    (!((ceff & 28) == 0))
                }
            }
        }
    } else if (opstr == "tailcall.clo") {
        true
    } else if (opstr == "tailcall.rt") {
        let ng = xa_air_v_get_attr(attrs, "nogc");
        let aeres = xa_air_v_attr_eff_mask(attrs, 0, None);
        if (al_truthy(&(priv_p)) && (!ng.is_none()) && (!tail(ng).is_none()) && ((tail(aeres) & 28) == 0)) {
            None
        } else {
            true
        }
    } else {
        None
    }
}

/// Maps a numeric heap header kind byte (8, 16, 24, 32, 48, or default) to its 3-bit runtime pointer tag.
pub fn xa_air_v_hdr_kind_tag(kind: Val) -> Val {
    if (kind == 8) {
        1
    } else if (kind == 16) {
        2
    } else if (kind == 24) {
        3
    } else if (kind == 32) {
        4
    } else if (kind == 48) {
        6
    } else {
        5
    }
}

/// Validates that an allocation header's low kind byte matches a defined heap object kind.
pub fn xa_air_v_hdr_kind_valid_p(kind: Val) -> Val {
    (
        (kind == 8) ||
        (
            (kind == 16) ||
            (
                (kind == 24) ||
                (
                    (kind == 32) ||
                    (
                        (kind == 40) ||
                        (
                            (kind == 48) ||
                            (
                                (kind == 56) ||
                                (
                                    (kind == 72) ||
                                    (
                                        (kind == 88) ||
                                        (
                                            (kind == 104) ||
                                            (
                                                (kind == 120) ||
                                                (
                                                    (kind == 136) ||
                                                    (
                                                        (kind == 152) ||
                                                        (
                                                            (kind == 168) ||
                                                            (
                                                                (kind == 176) ||
                                                                (
                                                                    (kind == 184) ||
                                                                    ((kind == 200) || ((kind == 216) || ((kind == 208) || ((kind == 232) || (kind == 248)))))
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

/// Identifies heap object header kinds that contain at least one GC-traced `val` field.
pub fn xa_air_v_hdr_kind_has_val_p(kind: Val) -> Val {
    (
        (kind == 8) ||
        (
            (kind == 24) ||
            (
                (kind == 32) ||
                (
                    (kind == 40) ||
                    (
                        (kind == 104) ||
                        (
                            (kind == 120) ||
                            ((kind == 152) || ((kind == 168) || ((kind == 176) || ((kind == 200) || (kind == 232)))))
                        )
                    )
                )
            )
        )
    )
}

/// Validates that an allocation byte size satisfies the exact or minimum size rule for a heap header kind.
pub fn xa_air_v_hdr_kind_size_ok_p(kind: Val, sz: Val) -> Val {
    if (kind == 8) {
        (sz == 24)
    } else if ((kind == 40) || (kind == 72) || (kind == 216)) {
        (sz == 16)
    } else if ((kind == 168) || (kind == 176)) {
        (sz == 24)
    } else if ((kind == 24) || (kind == 200)) {
        (sz == 32)
    } else if (kind == 48) {
        (sz >= 24)
    } else if (kind == 32) {
        (sz >= 40)
    } else if (kind == 208) {
        (sz >= 56)
    } else if ((kind == 16) ||
        (kind == 56) ||
        (kind == 88) ||
        (kind == 104) ||
        (kind == 120) ||
        (kind == 136) ||
        (kind == 152) ||
        (kind == 184) ||
        (kind == 232) ||
        (kind == 248)) {
        (sz >= 16)
    } else {
        None
    }
}

/// Identifies internal runtime header kinds whose allocation is restricted to privileged modules.
pub fn xa_air_v_hdr_kind_priv_alloc_p(kind: Val) -> Val {
    (
        (kind == 24) ||
        (
            (kind == 32) ||
            ((kind == 168) || ((kind == 176) || ((kind == 200) || ((kind == 208) || (kind == 232)))))
        )
    )
}

/// Identifies header kinds with non-`val` payload fields that cannot be initialized solely via `l.alloc.fill`.
pub fn xa_air_v_hdr_kind_no_fill_p(kind: Val) -> Val {
    al_or(xa_air_v_hdr_kind_priv_alloc_p(kind), || ((kind == 120) || (kind == 152)))
}

/// Checks whether a byte range `[off, off + width)` overlaps any GC-traced `val` field for a header kind and size.
pub fn xa_air_v_hdr_range_hits_val_p(kind: Val, hsz: Val, off: Val, width: Val) -> Val {
    let end = (off + width);
    if (kind == 8) {
        ((off < 24) && (end > 8))
    } else if ((kind == 24) ||
        (kind == 40) ||
        (kind == 120) ||
        (kind == 152) ||
        (kind == 176) ||
        (kind == 200)) {
        ((off < 16) && (end > 8))
    } else if (kind == 168) {
        ((off < 24) && (end > 16))
    } else if (kind == 32) {
        ((off < hsz) && (end > 32))
    } else if ((kind == 104) || (kind == 232)) {
        ((off < hsz) && (end > 16))
    } else {
        None
    }
}

/// Extracts the destination base-pointer operand from bulk, indexed, vector, or atomic write ops, or nil.
pub fn xa_air_v_write_base_op(opstr: Val, args: Val) -> Val {
    if ((opstr == "l.memset") || (opstr == "l.memcpy")) {
        if pairp(args) {
            head(args)
        } else {
            None
        }
    } else if ((opstr == "l.storex") ||
        (opstr == "v.store") ||
        (opstr == "l.cas") ||
        (opstr == "l.xadd") ||
        (opstr == "l.xchg")) {
        let rem = if (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type"))) {
            tail(args)
        } else {
            args
        };
        if pairp(rem) {
            head(rem)
        } else {
            None
        }
    } else {
        None
    }
}

/// Generates an 8-byte-stepped list of field byte offsets up to a size limit for init checking.
pub fn xa_air_v_seq_offs(off: Val, lim: Val, acc: Val) -> Val {
    if (off >= lim) {
        reverse(acc)
    } else {
        xa_air_v_seq_offs(al_wrap((off + 8)), lim, cons(off, acc))
    }
}

/// Computes required val field offsets to initialize before l.tag (or fill-only for large variable objects).
pub fn xa_air_v_req_init_offsets(hdr: Val) -> Val {
    if (hdr.is_none() || (!numberp(hdr)) || (hdr < 0) || (!(al_mod(hdr, 8) == 0))) {
        None
    } else {
        let kind = al_mod(hdr, 256);
        let sz = al_div((hdr - al_mod(hdr, 256)), 256);
        if (kind == 8) {
            vec![8, 16]
        } else if (kind == 24) {
            vec![8]
        } else if (kind == 40) {
            vec![8]
        } else if (kind == 120) {
            vec![8]
        } else if (kind == 152) {
            vec![8]
        } else if (kind == 168) {
            vec![16]
        } else if (kind == 176) {
            vec![8]
        } else if (kind == 200) {
            vec![8]
        } else if (kind == 32) {
            if (sz > 4096) {
                vec![sym("fill-only")]
            } else if (sz >= 40) {
                xa_air_v_seq_offs(32, sz, None)
            } else {
                None
            }
        } else if ((kind == 104) || (kind == 232)) {
            if (sz > 4096) {
                vec![sym("fill-only")]
            } else if (sz >= 24) {
                xa_air_v_seq_offs(16, sz, None)
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Verifies that every required val field offset of an l.alloc pointer was initialized before l.tag.
pub fn xa_air_v_check_req_offs(req: Val, wmap: Val, any_p: Val, pname: Val, fn_name: Val, blk_name: Val, src: Val, errs: Val) -> Val {
    if (al_truthy(&(any_p)) || req.is_none()) {
        errs
    } else if al_eq(head(req), sym("fill-only")) {
        xa_air_v_push_err(
            errs,
            fn_name,
            blk_name,
            src,
            concat("Large variable-size val allocation ", concat(pname.to_string(), " requires l.alloc.fill before l.tag"))
        )
    } else {
        let off = head(req);
        if (!(al_truthy(&(xa_sb_has_p(off, wmap))))) {
            xa_air_v_check_req_offs(tail(req), wmap, any_p, pname, fn_name, blk_name, src, xa_air_v_push_err(
                errs,
                fn_name,
                blk_name,
                src,
                xa_cat4(
                    "l.alloc ptr ",
                    pname.to_string(),
                    " missing val l.store init at offset ",
                    xa_cat3(off.to_string(), " before l.tag", "")
                )
            ))
        } else {
            xa_air_v_check_req_offs(tail(req), wmap, any_p, pname, fn_name, blk_name, src, errs)
        }
    }
}

/// Emits diagnostics for any l.alloc pointers left untagged at a safepoint, catch edge, or exit.
pub fn xa_air_v_emit_untagged_errs(keys: Val, untagged: Val, msg_sfx: Val, fn_name: Val, blk_name: Val, src: Val, errs: Val) -> Val {
    if keys.is_none() {
        errs
    } else {
        let k = head(keys);
        if (!(al_truthy(&(xa_sb_has_p(k, untagged))))) {
            xa_air_v_emit_untagged_errs(tail(keys), untagged, msg_sfx, fn_name, blk_name, src, errs)
        } else {
            xa_air_v_emit_untagged_errs(tail(keys), untagged, msg_sfx, fn_name, blk_name, src, xa_air_v_push_err(errs, fn_name, blk_name, src, xa_cat3("l.alloc result ", k.to_string(), msg_sfx)))
        }
    }
}

/// Validates constant l.alloc/l.alloc.fill size alignment, header kind validity, and header/size agreement.
pub fn xa_air_v_check_alloc_imm_args(opstr: Val, args: Val, valtbl: Val, data_map: Val, priv_p: Val, fn_name: Val, blk_name: Val, src: Val, errs: Val) -> Val {
    let a0 = (if pairp(args) { nth(0, args) } else { None });
    let a1 = (if (pairp(args) && pairp(tail(args))) { nth(1, args) } else { None });
    let a2 = if (pairp(args) && pairp(tail(args)) && pairp(tail(tail(args)))) {
        nth(2, args)
    } else {
        None
    };
    let is_fill = (opstr == "l.alloc.fill");
    let fill_val_p = (if al_truthy(&(is_fill)) { xa_air_v_op_is_val_p(a2, valtbl, data_map) } else { None });
    let has_sz = al_eq(xa_air_v_op_tag(a0), sym("imm-i"));
    let sz = (if al_truthy(&(has_sz)) { xa_air_v_op_arg1(a0) } else { None });
    let e1 = if (al_truthy(&(has_sz)) && ((sz < 8) || (!(al_mod(sz, 8) == 0)))) {
        xa_air_v_push_err(
            errs,
            fn_name,
            blk_name,
            src,
            concat(opstr, " constant size must be >= 8 and 8-byte aligned")
        )
    } else {
        errs
    };
    let has_hdr = al_eq(xa_air_v_op_tag(a1), sym("imm-i"));
    let hdr = (if al_truthy(&(has_hdr)) { xa_air_v_op_arg1(a1) } else { None });
    if has_hdr.is_none() {
        if priv_p.is_none() {
            xa_air_v_push_err(
                e1,
                fn_name,
                blk_name,
                src,
                concat(opstr, " requires constant header in unprivileged mode")
            )
        } else {
            e1
        }
    } else if ((hdr < 0) || (!(al_mod(hdr, 8) == 0))) {
        xa_air_v_push_err(
            e1,
            fn_name,
            blk_name,
            src,
            concat(opstr, " constant header must be >= 0 and multiple of 8")
        )
    } else {
        let kind = al_mod(hdr, 256);
        let hsz = al_div((hdr - kind), 256);
        let ea = if al_truthy(&(xa_air_v_hdr_kind_valid_p(kind))) {
            e1
        } else {
            xa_air_v_push_err(
                e1,
                fn_name,
                blk_name,
                src,
                concat(opstr, concat(" unknown header kind ", kind.to_string()))
            )
        };
        let ea2 = if (al_truthy(&(xa_air_v_hdr_kind_valid_p(kind))) &&
                (!(al_truthy(&(xa_air_v_hdr_kind_size_ok_p(kind, hsz)))))) {
            xa_air_v_push_err(
                ea,
                fn_name,
                blk_name,
                src,
                xa_cat4(opstr, " header kind ", kind.to_string(), concat(" invalid size ", hsz.to_string()))
            )
        } else {
            ea
        };
        let eb = (if (al_truthy(&(has_sz)) && (!(hsz == sz))) { xa_air_v_push_err(
            ea2,
            fn_name,
            blk_name,
            src,
            xa_cat4(
                opstr,
                " header size ",
                hsz.to_string(),
                concat(" does not match alloc size ", sz.to_string())
            )
        ) } else { (if (has_sz.is_none() && priv_p.is_none()) { xa_air_v_push_err(
            ea2,
            fn_name,
            blk_name,
            src,
            concat(opstr, " with constant header requires matching constant size")
        ) } else { ea2 }) });
        let ec = (if (priv_p.is_none() && al_truthy(&(xa_air_v_hdr_kind_priv_alloc_p(kind)))) { xa_air_v_push_err(
            eb,
            fn_name,
            blk_name,
            src,
            xa_cat4(opstr, " on header kind ", kind.to_string(), " requires privileged module")
        ) } else { (if (priv_p.is_none() && al_truthy(&(is_fill)) && al_truthy(&(xa_air_v_hdr_kind_no_fill_p(kind)))) { xa_air_v_push_err(
            eb,
            fn_name,
            blk_name,
            src,
            concat("l.alloc.fill not allowed on mixed-layout header kind ", kind.to_string())
        ) } else { eb }) });
        if (al_truthy(&(is_fill)) &&
            (!al_truthy(&(fill_val_p))) &&
            (al_truthy(&(xa_air_v_hdr_kind_has_val_p(kind))) || (!xa_air_v_req_init_offsets(hdr).is_none()))) {
            xa_air_v_push_err(
                ec,
                fn_name,
                blk_name,
                src,
                concat("l.alloc.fill on GC-scanned header kind ", concat(kind.to_string(), " requires tagged val fill operand"))
            )
        } else if (priv_p.is_none() &&
            al_truthy(&(is_fill)) &&
            al_truthy(&(fill_val_p)) &&
            (!al_truthy(&(xa_air_v_hdr_kind_has_val_p(kind))))) {
            xa_air_v_push_err(
                ec,
                fn_name,
                blk_name,
                src,
                concat("l.alloc.fill with tagged val fill not allowed on raw header kind ", kind.to_string())
            )
        } else {
            ec
        }
    }
}

/// Validates writes to an untagged unprivileged allocation before `l.tag`, blocking header/OOB/raw-into-val stores.
pub fn xa_air_v_check_untagged_store(opstr: Val, args: Val, st: Val, valtbl: Val, data_map: Val, priv_p: Val, fn_name: Val, blk_name: Val, src: Val, emit_p: Val, errs: Val) -> Val {
    let mops = xa_air_v_mem_operands(args);
    let mty = nth(0, mops);
    let off_op = nth(2, mops);
    let val_op = nth(3, mops);
    let vty = xa_air_v_op_type(val_op, valtbl);
    let val_store_ok = if al_truthy(&(if (opstr == "l.store.wb") {
            true
        } else {
            (if mty.is_none() { true } else { xa_air_v_type_is_p(mty, "val") })
        })) {
        xa_air_v_op_is_val_p(val_op, valtbl, data_map)
    } else {
        None
    };
    let hdr = head(st);
    let wmap = nth(1, st);
    let pref = nth(2, st);
    let has_hdr = (numberp(hdr) && ((hdr >= 0) && (al_mod(hdr, 8) == 0)));
    let kind = (if al_truthy(&(has_hdr)) { al_mod(hdr, 256) } else { -1 });
    let hsz = (if al_truthy(&(has_hdr)) { al_div((hdr - kind), 256) } else { 0 });
    let tb = (if (!mty.is_none()) { xa_air_type_bytes(mty) } else { (if (!vty.is_none()) { xa_air_type_bytes(vty) } else { 8 }) });
    let sw = (if (tb > 0) { tb } else { 8 });
    if (!(al_eq(xa_air_v_op_tag(off_op), sym("imm-i")))) {
        let e1 = if (al_truthy(&(emit_p)) && priv_p.is_none()) {
            xa_air_v_push_err(
                errs,
                fn_name,
                blk_name,
                src,
                concat(opstr, " to untagged l.alloc ptr requires constant offset")
            )
        } else {
            errs
        };
        cons(st, e1)
    } else {
        let off = xa_air_v_op_arg1(off_op);
        if (priv_p.is_none() && al_truthy(&(has_hdr)) && ((off < 8) || ((off + sw) > hsz))) {
            let e1 = if al_truthy(&(emit_p)) {
                xa_air_v_push_err(
                    errs,
                    fn_name,
                    blk_name,
                    src,
                    xa_cat4(opstr, " to untagged l.alloc ptr offset ", off.to_string(), " out of payload bounds")
                )
            } else {
                errs
            };
            cons(st, e1)
        } else if (al_truthy(&(has_hdr)) && al_truthy(&(xa_air_v_hdr_range_hits_val_p(kind, hsz, off, sw)))) {
            if (al_truthy(&(val_store_ok)) && (sw == 8) && (al_mod(off, 8) == 0)) {
                cons(vec![hdr, xa_sb_put(off, true, wmap), pref], errs)
            } else {
                let e1 = if (al_truthy(&(emit_p)) && priv_p.is_none()) {
                    xa_air_v_push_err(
                        errs,
                        fn_name,
                        blk_name,
                        src,
                        xa_cat4(
                            opstr,
                            " non-val or unaligned write to GC-scanned offset ",
                            off.to_string(),
                            " of untagged l.alloc ptr"
                        )
                    )
                } else {
                    errs
                };
                cons(vec![hdr, xa_air_v_set_del(off, wmap), pref], e1)
            }
        } else if (priv_p.is_none() && al_truthy(&(has_hdr)) && (kind == 104) && (off < 16)) {
            if ((off == 8) &&
                (sw == 8) &&
                al_truthy(&(xa_air_v_type_is_p(vty, "i64"))) &&
                al_eq(xa_air_v_op_tag(val_op), sym("imm-i")) &&
                (xa_air_v_op_arg1(val_op) >= 0) &&
                (xa_air_v_op_arg1(val_op) <= al_div((hsz - 16), 8))) {
                cons(vec![hdr, xa_sb_put(sym("vec-len-ok"), true, wmap), pref], errs)
            } else {
                let e1 = if al_truthy(&(emit_p)) {
                    xa_air_v_push_err(
                        errs,
                        fn_name,
                        blk_name,
                        src,
                        concat(opstr, " to untagged vec length at offset 8 must be constant i64 in 0..(sz-16)/8")
                    )
                } else {
                    errs
                };
                cons(vec![hdr, xa_air_v_set_del(sym("vec-len-ok"), wmap), pref], e1)
            }
        } else if al_truthy(&(val_store_ok)) {
            cons(vec![hdr, xa_sb_put(off, true, wmap), pref], errs)
        } else {
            cons(st, errs)
        }
    }
}

/// Steps through one block tracking untagged `l.alloc` pointers and checking pre-`l.tag` init and safepoint safety.
pub fn xa_air_v_step_alloc_insts(insts: Val, i: Val, n: Val, rstk: Val, untagged: Val, valtbl: Val, data_map: Val, fn_map: Val, priv_p: Val, ordered_vars: Val, emit_p: Val, fn_name: Val, blk_name: Val, errs: Val) -> Val {
    if (i >= n) {
        vec![rstk, untagged, errs]
    } else {
        let inst = xa_air_v_inst_at(insts, i);
        let op = xa_air_inst_op(inst);
        let opstr = op.to_string();
        let args = xa_air_inst_args(inst);
        let dsts = xa_air_inst_dsts(inst);
        let src = xa_air_inst_src(inst);
        let flags = xa_air_v_op_flags(xa_air_op_info(op));
        let sp_p = xa_air_v_is_safepoint_p(inst, fn_map, priv_p);
        if ((opstr == "l.alloc") || (opstr == "l.alloc.fill")) {
            let e0 = if al_truthy(&(emit_p)) {
                xa_air_v_check_alloc_imm_args(opstr, args, valtbl, data_map, priv_p, fn_name, blk_name, src, errs)
            } else {
                errs
            };
            let e1 = if (al_truthy(&(emit_p)) && (untagged.len() > 0)) {
                xa_air_v_emit_untagged_errs(ordered_vars, untagged, " not tagged with l.tag before safepoint", fn_name, blk_name, src, e0)
            } else {
                e0
            };
            let u1 = (if al_truthy(&(sp_p)) { HashMap::new() } else { untagged });
            let hdr = if (pairp(args) && pairp(tail(args)) && al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i"))) {
                xa_air_v_op_arg1(nth(1, args))
            } else {
                None
            };
            let prefilled = if (opstr == "l.alloc.fill") {
                if pairp(args) {
                    if pairp(tail(args)) {
                        if pairp(tail(tail(args))) {
                            xa_air_v_op_is_val_p(nth(2, args), valtbl, data_map)
                        } else {
                            None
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
            let u2 = if pairp(dsts) {
                xa_sb_put(xa_air_v_dst_name(head(dsts)), vec![hdr, HashMap::new(), prefilled], u1)
            } else {
                u1
            };
            xa_air_v_step_alloc_insts(insts, al_wrap((i + 1)), n, rstk, u2, valtbl, data_map, fn_map, priv_p, ordered_vars, emit_p, fn_name, blk_name, e1)
        } else if ((opstr == "l.store") ||
            (opstr == "l.store.vol") ||
            (opstr == "l.store.rel") ||
            (opstr == "l.store.sc") ||
            (opstr == "l.store.wb")) {
            let mops = xa_air_v_mem_operands(args);
            let base_op = nth(1, mops);
            let bnm = (if al_eq(xa_air_v_op_tag(base_op), sym("var")) { xa_air_v_op_arg1(base_op) } else { None });
            let st = (if bnm.is_none() { None } else { xa_sb_get_val(bnm, untagged) });
            if st.is_none() {
                xa_air_v_step_alloc_insts(insts, al_wrap((i + 1)), n, rstk, untagged, valtbl, data_map, fn_map, priv_p, ordered_vars, emit_p, fn_name, blk_name, errs)
            } else {
                let sr = xa_air_v_check_untagged_store(opstr, args, st, valtbl, data_map, priv_p, fn_name, blk_name, src, emit_p, errs);
                let u1 = xa_sb_put(bnm, head(sr), untagged);
                xa_air_v_step_alloc_insts(insts, al_wrap((i + 1)), n, rstk, u1, valtbl, data_map, fn_map, priv_p, ordered_vars, emit_p, fn_name, blk_name, tail(sr))
            }
        } else if (opstr == "l.tag") {
            let p_op = (if pairp(args) { head(args) } else { None });
            let t_op = (if (pairp(args) && pairp(tail(args))) { nth(1, args) } else { None });
            let pname = (if al_eq(xa_air_v_op_tag(p_op), sym("var")) { xa_air_v_op_arg1(p_op) } else { None });
            let st = (if pname.is_none() { None } else { xa_sb_get_val(pname, untagged) });
            let e1 = if (emit_p.is_none() || st.is_none()) {
                errs
            } else {
                {
                    let hdr = head(st);
                    let e_tag = if (numberp(hdr) &&
                            (hdr >= 0) &&
                            (al_mod(hdr, 8) == 0) &&
                            al_eq(xa_air_v_op_tag(t_op), sym("imm-i"))) {
                        {
                            let kind = al_mod(hdr, 256);
                            let exp_tg = xa_air_v_hdr_kind_tag(kind);
                            let got_tg = xa_air_v_op_arg1(t_op);
                            if (got_tg == exp_tg) {
                                errs
                            } else {
                                xa_air_v_push_err(
                                    errs,
                                    fn_name,
                                    blk_name,
                                    src,
                                    xa_cat5(
                                        "l.tag tag ",
                                        got_tg.to_string(),
                                        " does not match header kind ",
                                        kind.to_string(),
                                        concat(" (expected ", concat(exp_tg.to_string(), ")"))
                                    )
                                )
                            }
                        }
                    } else {
                        errs
                    };
                    let e_vlen = if (priv_p.is_none() &&
                            numberp(hdr) &&
                            (hdr >= 0) &&
                            (al_mod(hdr, 8) == 0) &&
                            (al_mod(hdr, 256) == 104) &&
                            (!(al_truthy(&(xa_sb_has_p(sym("vec-len-ok"), nth(1, st))))))) {
                        xa_air_v_push_err(
                            e_tag,
                            fn_name,
                            blk_name,
                            src,
                            concat("vec allocation ", concat(pname.to_string(), " missing valid i64 length store at offset 8 before l.tag"))
                        )
                    } else {
                        e_tag
                    };
                    let req = (if al_truthy(&(nth(2, st))) { None } else { xa_air_v_req_init_offsets(hdr) });
                    xa_air_v_check_req_offs(req, nth(1, st), nth(2, st), pname, fn_name, blk_name, src, e_vlen)
                }
            };
            let u1 = (if pname.is_none() { untagged } else { xa_air_v_set_del(pname, untagged) });
            xa_air_v_step_alloc_insts(insts, al_wrap((i + 1)), n, rstk, u1, valtbl, data_map, fn_map, priv_p, ordered_vars, emit_p, fn_name, blk_name, e1)
        } else {
            let wbase = if (al_truthy(&(emit_p)) && priv_p.is_none()) {
                xa_air_v_write_base_op(opstr, args)
            } else {
                None
            };
            let e0 = if ((!wbase.is_none()) &&
                    al_eq(xa_air_v_op_tag(wbase), sym("var")) &&
                    al_truthy(&(xa_sb_has_p(xa_air_v_op_arg1(wbase), untagged)))) {
                xa_air_v_push_err(
                    errs,
                    fn_name,
                    blk_name,
                    src,
                    xa_cat3("Illegal ", opstr, " on untagged l.alloc ptr before l.tag")
                )
            } else {
                errs
            };
            let is_ce = ((!((flags & 128) == 0)) || (opstr == "h.catch.enter"));
            let in_catch = (!xa_air_v_stack_catch_frame(rstk).is_none());
            let is_catch_call = (if al_truthy(&(in_catch)) { xa_air_v_any_call_op_p(opstr) } else { None });
            let e1 = if (al_truthy(&(emit_p)) &&
                    (al_truthy(&(sp_p)) || al_truthy(&(is_ce)) || al_truthy(&(is_catch_call))) &&
                    (untagged.len() > 0)) {
                xa_air_v_emit_untagged_errs(ordered_vars, untagged, if (al_truthy(&(is_ce)) || al_truthy(&(is_catch_call))) {
                    " not tagged with l.tag before catch handler edge"
                } else {
                    " not tagged with l.tag before safepoint"
                }, fn_name, blk_name, src, e0)
            } else {
                e0
            };
            let nr = (if al_truthy(&(is_ce)) { cons(vec![sym("catch"), None, 0, 0], rstk) } else { (if ((!((flags & 256) == 0)) || (opstr == "h.catch.exit")) { if (pairp(rstk) && pairp(head(rstk)) && al_eq(head(head(rstk)), sym("catch"))) {
                tail(rstk)
            } else {
                rstk
            } } else { (if ((!((flags & 32) == 0)) || (opstr == "h.arena.enter")) { cons(sym("arena"), rstk) } else { (if ((!((flags & 64) == 0)) || (opstr == "h.arena.exit")) { (if (pairp(rstk) && al_eq(head(rstk), sym("arena"))) { tail(rstk) } else { rstk }) } else { rstk }) }) }) });
            let u1 = (if al_truthy(&(sp_p)) { HashMap::new() } else { xa_air_v_set_del_dsts(dsts, untagged) });
            xa_air_v_step_alloc_insts(insts, al_wrap((i + 1)), n, nr, u1, valtbl, data_map, fn_map, priv_p, ordered_vars, emit_p, fn_name, blk_name, e1)
        }
    }
}

/// Intersects two initialized-offset maps so only offsets written on all incoming paths stay proven.
pub fn xa_air_v_alloc_merge_wmap_loop(offs: Val, w1: Val, w2: Val, acc: Val) -> Val {
    if offs.is_none() {
        acc
    } else {
        let off = head(offs);
        if (al_truthy(&(xa_sb_has_p(off, w1))) && al_truthy(&(xa_sb_has_p(off, w2)))) {
            xa_air_v_alloc_merge_wmap_loop(tail(offs), w1, w2, xa_sb_put(off, true, acc))
        } else {
            xa_air_v_alloc_merge_wmap_loop(tail(offs), w1, w2, acc)
        }
    }
}

/// Tests equality between two initialized-offset sets for allocation dataflow convergence.
pub fn xa_air_v_alloc_wmap_eq_p(w1: Val, w2: Val) -> Val {
    let n1 = w1.len();
    let n2 = w2.len();
    if (!(n1 == n2)) {
        None
    } else if (n1 == 0) {
        true
    } else {
        ((xa_air_v_alloc_merge_wmap_loop(map_keys(w1), w1, w2, HashMap::new())).len() == n1)
    }
}

/// Merges two (hdr wmap prefilled) tracking records for the same untagged allocation at a CFG join.
pub fn xa_air_v_alloc_merge_one(st1: Val, st2: Val) -> Val {
    let hdr = (if (head(st1) == head(st2)) { head(st1) } else { None });
    let w1 = nth(1, st1);
    let w2 = nth(1, st2);
    let w = xa_air_v_alloc_merge_wmap_loop(map_keys(w1), w1, w2, HashMap::new());
    let anyp = (if al_truthy(&(nth(2, st1))) { nth(2, st2) } else { None });
    vec![hdr, w, anyp]
}

/// Joins two untagged-allocation maps at a merge point, combining records for shared pointers.
pub fn xa_air_v_alloc_merge_loop(keys: Val, u1: Val, u2: Val, acc: Val) -> Val {
    if keys.is_none() {
        acc
    } else {
        let k = head(keys);
        let s1 = xa_sb_get_val(k, u1);
        let s2 = xa_sb_get_val(k, u2);
        if (s1.is_none() && s2.is_none()) {
            xa_air_v_alloc_merge_loop(tail(keys), u1, u2, acc)
        } else if s1.is_none() {
            xa_air_v_alloc_merge_loop(tail(keys), u1, u2, xa_sb_put(k, s2, acc))
        } else if s2.is_none() {
            xa_air_v_alloc_merge_loop(tail(keys), u1, u2, xa_sb_put(k, s1, acc))
        } else {
            xa_air_v_alloc_merge_loop(tail(keys), u1, u2, xa_sb_put(k, xa_air_v_alloc_merge_one(s1, s2), acc))
        }
    }
}

/// Checks key-by-key equality between two untagged-allocation tracking maps of equal size.
pub fn xa_air_v_alloc_eq_loop(keys: Val, u1: Val, u2: Val) -> Val {
    if keys.is_none() {
        true
    } else {
        let k = head(keys);
        let s1 = xa_sb_get_val(k, u1);
        let s2 = xa_sb_get_val(k, u2);
        if (s1.is_none() && s2.is_none()) {
            xa_air_v_alloc_eq_loop(tail(keys), u1, u2)
        } else if (s1.is_none() || s2.is_none()) {
            None
        } else {
            if ((head(s1) == head(s2)) &&
                (nth(2, s1) == nth(2, s2)) &&
                al_truthy(&(xa_air_v_alloc_wmap_eq_p(nth(1, s1), nth(1, s2))))) {
                xa_air_v_alloc_eq_loop(tail(keys), u1, u2)
            } else {
                None
            }
        }
    }
}

/// Tests whether two untagged-allocation maps are identical for fixpoint termination.
pub fn xa_air_v_alloc_eq_p(u1: Val, u2: Val, ordered_vars: Val) -> Val {
    let n1 = (if u1.is_none() { 0 } else { u1.len() });
    let n2 = (if u2.is_none() { 0 } else { u2.len() });
    if (!(n1 == n2)) {
        None
    } else if (n1 == 0) {
        true
    } else {
        xa_air_v_alloc_eq_loop(map_keys(u1), u1, u2)
    }
}

/// Transfers untagged-allocation tracking state from CFG edge arguments into successor block parameters.
pub fn xa_air_v_alloc_edge_params(arg_ops: Val, params: Val, uout: Val, acc: Val) -> Val {
    if (arg_ops.is_none() || params.is_none()) {
        acc
    } else {
        let aop = head(arg_ops);
        let pname = xa_air_v_param_name(head(params));
        if al_eq(xa_air_v_op_tag(aop), sym("var")) {
            let st = xa_sb_get_val(xa_air_v_op_arg1(aop), uout);
            if st.is_none() {
                xa_air_v_alloc_edge_params(tail(arg_ops), tail(params), uout, acc)
            } else {
                xa_air_v_alloc_edge_params(tail(arg_ops), tail(params), uout, xa_sb_put(pname, st, acc))
            }
        } else {
            xa_air_v_alloc_edge_params(tail(arg_ops), tail(params), uout, acc)
        }
    }
}

/// Propagates untagged-allocation tracking across outgoing CFG edges, enqueuing successors on changes.
pub fn xa_air_v_alloc_prop_edges(edges: Val, uout: Val, blocks: Val, uin_m: Val, wl: Val, in_wl: Val, ordered_vars: Val) -> Val {
    if edges.is_none() {
        vec![uin_m, wl, in_wl]
    } else {
        let ed = head(edges);
        let tb = head(ed);
        let arg_ops = nth(1, ed);
        let tparams = xa_air_blk_params(xa_air_v_blk_at(blocks, tb));
        let uclean = xa_air_v_set_del_params(tparams, uout);
        let edge_u = xa_air_v_alloc_edge_params(arg_ops, tparams, uout, uclean);
        let old_h = xa_sb_get(tb, uin_m);
        let new_u = (if old_h.is_none() { edge_u } else { (if (tail(old_h).is_none() || (tail(old_h).len() == 0)) { edge_u } else { (if (edge_u.is_none() || (edge_u.len() == 0)) { tail(old_h) } else { xa_air_v_alloc_merge_loop(map_keys(edge_u), tail(old_h), edge_u, tail(old_h)) }) }) });
        let changed = (old_h.is_none() || (!(al_truthy(&(xa_air_v_alloc_eq_p(tail(old_h), new_u, ordered_vars))))));
        let wp = (if al_truthy(&(changed)) { xa_air_v_wl_push(tb, wl, in_wl) } else { cons(wl, in_wl) });
        xa_air_v_alloc_prop_edges(tail(edges), uout, blocks, xa_sb_put(tb, new_u, uin_m), head(wp), tail(wp), ordered_vars)
    }
}

/// Forward fixpoint dataflow tracking untagged l.alloc pointers and initialized offsets across blocks.
pub fn xa_air_v_alloc_df_loop(wl: Val, in_wl: Val, blocks: Val, blkidx: Val, rstack_m: Val, uin_m: Val, valtbl: Val, data_map: Val, fn_map: Val, priv_p: Val, ordered_vars: Val) -> Val {
    if wl.is_none() {
        uin_m
    } else {
        let b = head(wl);
        let rem_wl = tail(wl);
        let rem_iwl = xa_air_v_set_del(b, in_wl);
        let rh = xa_sb_get(b, rstack_m);
        let rstk = (if rh.is_none() { None } else { tail(rh) });
        let blk = xa_air_v_blk_at(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let ui = {
            let h = xa_sb_get(b, uin_m);
            if h.is_none() {
                HashMap::new()
            } else {
                tail(h)
            }
        };
        let sres = xa_air_v_step_alloc_insts(insts, 0, xa_air_v_ninsts(insts), rstk, ui, valtbl, data_map, fn_map, priv_p, ordered_vars, None, None, None, None);
        let uout = nth(1, sres);
        let term = xa_air_blk_term(blk);
        let tedges = if term.is_none() {
            None
        } else {
            xa_air_v_term_edges_loop(xa_air_term_args(term), blkidx, None)
        };
        let r1 = xa_air_v_alloc_prop_edges(tedges, uout, blocks, uin_m, rem_wl, rem_iwl, ordered_vars);
        xa_air_v_alloc_df_loop(nth(1, r1), nth(2, r1), blocks, blkidx, rstack_m, head(r1), valtbl, data_map, fn_map, priv_p, ordered_vars)
    }
}

/// Identifies function-exiting terminators (ret, trap, h.catch-ret, tailcalls) where untagged allocs are forbidden.
pub fn xa_air_v_alloc_exit_term_p(top: Val) -> Val {
    if (top == "ret") {
        true
    } else {
        if (top == "trap") {
            true
        } else {
            (if (top == "h.catch-ret") { true } else { xa_air_v_tailcall_op_p(top) })
        }
    }
}

/// Emits final allocation-initialization and untagged-pointer diagnostics across all blocks.
pub fn xa_air_v_alloc_emit_blks(blocks: Val, b: Val, nb: Val, rpo_num: Val, rstack_m: Val, uin_m: Val, valtbl: Val, data_map: Val, fn_map: Val, priv_p: Val, ordered_vars: Val, fn_name: Val, errs: Val) -> Val {
    if (b >= nb) {
        errs
    } else {
        let blk = xa_air_v_blk_at(blocks, b);
        let bname = xa_air_blk_name(blk);
        let insts = xa_air_blk_insts(blk);
        let rh = xa_sb_get(b, rstack_m);
        let rstk = (if rh.is_none() { None } else { tail(rh) });
        let ui = if (!(al_truthy(&(xa_sb_has_p(b, rpo_num))))) {
            HashMap::new()
        } else {
            {
                let h = xa_sb_get(b, uin_m);
                if h.is_none() {
                    HashMap::new()
                } else {
                    tail(h)
                }
            }
        };
        let sres = xa_air_v_step_alloc_insts(insts, 0, xa_air_v_ninsts(insts), rstk, ui, valtbl, data_map, fn_map, priv_p, ordered_vars, true, fn_name, bname, errs);
        let uout = nth(1, sres);
        let e1 = nth(2, sres);
        let term = xa_air_blk_term(blk);
        if ((!term.is_none()) &&
            al_truthy(&(xa_air_v_alloc_exit_term_p(xa_air_term_op(term).to_string()))) &&
            (uout.len() > 0)) {
            xa_air_v_alloc_emit_blks(blocks, al_wrap((b + 1)), nb, rpo_num, rstack_m, uin_m, valtbl, data_map, fn_map, priv_p, ordered_vars, fn_name, xa_air_v_emit_untagged_errs(ordered_vars, uout, concat(" not tagged with l.tag before ", xa_air_term_op(term).to_string()), fn_name, bname, xa_air_term_src(term), e1))
        } else {
            xa_air_v_alloc_emit_blks(blocks, al_wrap((b + 1)), nb, rpo_num, rstack_m, uin_m, valtbl, data_map, fn_map, priv_p, ordered_vars, fn_name, e1)
        }
    }
}

/// Seeds the entry block's Rule P1 live-pointer set with any ptr-typed function or entry-block parameters.
pub fn xa_air_v_seed_ptr_params(params: Val, valtbl: Val, acc: Val) -> Val {
    if params.is_none() {
        acc
    } else {
        let p = head(params);
        let nm = xa_air_v_param_name(p);
        let ty = xa_air_v_param_type(p);
        let vty = xa_air_v_val_type(nm, valtbl);
        let nacc = if (al_truthy(&(xa_air_v_type_is_p(ty, "ptr"))) || al_truthy(&(xa_air_v_type_is_p(vty, "ptr")))) {
            xa_sb_put(nm, true, acc)
        } else {
            acc
        };
        xa_air_v_seed_ptr_params(tail(params), valtbl, nacc)
    }
}

/// Runs Rule P1 safepoint checking and/or l.alloc -> init -> l.tag verification as gated by flags.
pub fn xa_air_v_check_p1_and_alloc_ext(fn_: Val, rpo_num: Val, rstack_m: Val, data_map: Val, fn_map: Val, priv_p: Val, ordered_vars: Val, do_p1: Val, do_alloc: Val, errs: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = xa_air_v_nblks(blocks);
    let blkidx = xa_air_fn_blkidx(fn_);
    let valtbl = xa_air_fn_valtbl(fn_);
    let fn_name = xa_air_fn_name(fn_);
    let e1 = if do_p1.is_none() {
        errs
    } else {
        xa_air_v_p1_run(fn_, rpo_num, rstack_m, fn_map, priv_p, errs)
    };
    if do_alloc.is_none() {
        e1
    } else {
        let uin_m = xa_air_v_alloc_df_loop(vec![0], xa_sb_put(0, true, HashMap::new()), blocks, blkidx, rstack_m, xa_sb_put(0, HashMap::new(), HashMap::new()), valtbl, data_map, fn_map, priv_p, ordered_vars);
        xa_air_v_alloc_emit_blks(blocks, 0, nb, rpo_num, rstack_m, uin_m, valtbl, data_map, fn_map, priv_p, ordered_vars, fn_name, e1)
    }
}

/// Runs both Rule P1 and allocation-lifecycle verification unconditionally on a function.
pub fn xa_air_v_check_p1_and_alloc(fn_: Val, rpo_num: Val, rstack_m: Val, fn_map: Val, priv_p: Val, ordered_vars: Val, errs: Val) -> Val {
    xa_air_v_check_p1_and_alloc_ext(fn_, rpo_num, rstack_m, HashMap::new(), fn_map, priv_p, ordered_vars, true, true, errs)
}

/// Tests whether an SSA variable or its h.refine root has been consumed by an in-place reuse op.
pub fn xa_air_v_var_consumed_p(vn: Val, consumed: Val, valtbl: Val, blocks: Val) -> Val {
    let root = xa_air_v_refine_root(vn, valtbl, blocks, HashMap::new(), 0);
    al_or(xa_sb_has_p(vn, consumed), || xa_sb_has_p(root, consumed))
}

/// Emits diagnostics when an instruction or terminator reads a value already consumed by a reuse op.
pub fn xa_air_v_check_consumed_vars(vars: Val, consumed: Val, valtbl: Val, blocks: Val, emit_p: Val, fn_name: Val, blk_name: Val, src: Val, errs: Val) -> Val {
    if (emit_p.is_none() || vars.is_none()) {
        errs
    } else {
        let vn = head(vars);
        if (xa_air_v_var_consumed_p(vn, consumed, valtbl, blocks)).is_none() {
            xa_air_v_check_consumed_vars(tail(vars), consumed, valtbl, blocks, emit_p, fn_name, blk_name, src, errs)
        } else {
            xa_air_v_check_consumed_vars(tail(vars), consumed, valtbl, blocks, emit_p, fn_name, blk_name, src, xa_air_v_push_err(
                errs,
                fn_name,
                blk_name,
                src,
                concat("Use of consumed value ", concat(vn.to_string(), " after reuse op"))
            ))
        }
    }
}

/// Increments root SSA use counts for each variable operand after resolving through h.refine chains.
pub fn xa_air_v_inc_use_vars(vars: Val, valtbl: Val, blocks: Val, uses_m: Val) -> Val {
    if vars.is_none() {
        uses_m
    } else {
        let root = xa_air_v_refine_root(head(vars), valtbl, blocks, HashMap::new(), 0);
        let cur = xa_sb_get_val(root, uses_m);
        let nuses = xa_sb_put(root, (if cur.is_none() { 1 } else { al_wrap((cur + 1)) }), uses_m);
        xa_air_v_inc_use_vars(tail(vars), valtbl, blocks, nuses)
    }
}

/// Tallies non-h.refine root SSA uses across all instructions in a block for single-use uniqueness checks.
pub fn xa_air_v_count_uses_insts(insts: Val, i: Val, n: Val, valtbl: Val, blocks: Val, uses_m: Val) -> Val {
    if (i >= n) {
        uses_m
    } else {
        let inst = xa_air_v_inst_at(insts, i);
        let opstr = xa_air_inst_op(inst).to_string();
        let nuses = if (opstr == "h.refine") {
            uses_m
        } else {
            xa_air_v_inc_use_vars(xa_air_v_inst_vars(inst), valtbl, blocks, uses_m)
        };
        xa_air_v_count_uses_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, nuses)
    }
}

/// Computes total root SSA use counts across all blocks' instructions and terminators in a function.
pub fn xa_air_v_count_fn_uses(blocks: Val, b: Val, nb: Val, valtbl: Val, uses_m: Val) -> Val {
    if (b >= nb) {
        uses_m
    } else {
        let blk = xa_air_v_blk_at(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let u1 = xa_air_v_count_uses_insts(insts, 0, xa_air_v_ninsts(insts), valtbl, blocks, uses_m);
        let term = xa_air_blk_term(blk);
        let u2 = if term.is_none() {
            u1
        } else {
            xa_air_v_inc_use_vars(xa_air_v_term_vars(term), valtbl, blocks, u1)
        };
        xa_air_v_count_fn_uses(blocks, al_wrap((b + 1)), nb, valtbl, u2)
    }
}

/// Verifies consuming reuse ops (unique non-constant single-use operand, no same-inst reuse) and tracks consumed roots.
pub fn xa_air_v_step_consume_insts(insts: Val, i: Val, n: Val, rstk: Val, consumed: Val, valtbl: Val, blocks: Val, blkidx: Val, uses_m: Val, emit_p: Val, fn_name: Val, blk_name: Val, errs: Val, houts: Val) -> Val {
    if (i >= n) {
        vec![rstk, consumed, errs, houts]
    } else {
        let inst = xa_air_v_inst_at(insts, i);
        let op = xa_air_inst_op(inst);
        let opstr = op.to_string();
        let flags = xa_air_v_op_flags(xa_air_op_info(op));
        let args = xa_air_inst_args(inst);
        let dsts = xa_air_inst_dsts(inst);
        let src = xa_air_inst_src(inst);
        let e1 = xa_air_v_check_consumed_vars(xa_air_v_inst_vars(inst), consumed, valtbl, blocks, emit_p, fn_name, blk_name, src, errs);
        let is_cons = xa_air_v_is_consuming_p(inst);
        let cargs = if (((opstr == "call.rt") ||
                    (opstr == "tailcall.rt") ||
                    (opstr == "call") ||
                    (opstr == "call.u") ||
                    (opstr == "tailcall")) &&
                pairp(args) &&
                al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))) {
            tail(args)
        } else {
            args
        };
        let e2 = if (al_truthy(&(emit_p)) && al_truthy(&(is_cons))) {
            if (pairp(cargs) && al_eq(xa_air_v_op_tag(head(cargs)), sym("var"))) {
                {
                    let xnm = xa_air_v_op_arg1(head(cargs));
                    let ea = if (al_truthy(&(xa_air_v_chain_has_fact_loop(xnm, "unique", valtbl, blocks, HashMap::new(), 0))) &&
                            (xa_air_v_val_const_origin_loop(xnm, valtbl, blocks, HashMap::new(), 0)).is_none()) {
                        e1
                    } else {
                        xa_air_v_push_err(
                            e1,
                            fn_name,
                            blk_name,
                            src,
                            concat("Consuming reuse op requires unique non-constant operand on ", xnm.to_string())
                        )
                    };
                    let rest_vars = xa_air_v_collect_vars_wl(tail(cargs), None);
                    let eb = if al_truthy(&(xa_air_v_in_list_p(xnm, rest_vars))) {
                        xa_air_v_push_err(
                            ea,
                            fn_name,
                            blk_name,
                            src,
                            concat("Consumed value ", concat(xnm.to_string(), " reused in same instruction args"))
                        )
                    } else {
                        ea
                    };
                    let root = xa_air_v_refine_root(xnm, valtbl, blocks, HashMap::new(), 0);
                    let uc = {
                        let u = xa_sb_get_val(root, uses_m);
                        if u.is_none() {
                            0
                        } else {
                            u
                        }
                    };
                    if (uc > 1) {
                        xa_air_v_push_err(
                            eb,
                            fn_name,
                            blk_name,
                            src,
                            concat("Consuming reuse op requires single-use unique operand on ", concat(xnm.to_string(), concat(" (uses=", concat(uc.to_string(), ")"))))
                        )
                    } else {
                        eb
                    }
                }
            } else {
                xa_air_v_push_err(e1, fn_name, blk_name, src, "Consuming reuse op requires var as first operand")
            }
        } else {
            e1
        };
        let c1 = xa_air_v_set_del_dsts(dsts, consumed);
        let c2 = if (al_truthy(&(is_cons)) && pairp(cargs) && al_eq(xa_air_v_op_tag(head(cargs)), sym("var"))) {
            {
                let xnm = xa_air_v_op_arg1(head(cargs));
                let root = xa_air_v_refine_root(xnm, valtbl, blocks, HashMap::new(), 0);
                xa_sb_put(root, true, xa_sb_put(xnm, true, c1))
            }
        } else {
            c1
        };
        let cf = xa_air_v_stack_catch_frame(rstk);
        let nh1 = if ((!cf.is_none()) && (!((nth(1, cf)).is_none())) && al_truthy(&(xa_air_v_any_call_op_p(opstr)))) {
            cons(vec![vec![vec![nth(1, cf), None, true]], c2], houts)
        } else {
            houts
        };
        if ((!((flags & 128) == 0)) || (opstr == "h.catch.enter")) {
            let hes = xa_air_v_inst_handler_edges_args(args, blkidx, None);
            let hid = (if pairp(hes) { head(head(hes)) } else { None });
            xa_air_v_step_consume_insts(insts, al_wrap((i + 1)), n, cons(vec![sym("catch"), hid, 0, 0], rstk), c2, valtbl, blocks, blkidx, uses_m, emit_p, fn_name, blk_name, e2, cons(vec![hes, c2], nh1))
        } else if ((!((flags & 256) == 0)) || (opstr == "h.catch.exit")) {
            let nr = if (pairp(rstk) && pairp(head(rstk)) && al_eq(head(head(rstk)), sym("catch"))) {
                tail(rstk)
            } else {
                rstk
            };
            xa_air_v_step_consume_insts(insts, al_wrap((i + 1)), n, nr, c2, valtbl, blocks, blkidx, uses_m, emit_p, fn_name, blk_name, e2, nh1)
        } else if ((!((flags & 32) == 0)) || (opstr == "h.arena.enter")) {
            xa_air_v_step_consume_insts(insts, al_wrap((i + 1)), n, cons(sym("arena"), rstk), c2, valtbl, blocks, blkidx, uses_m, emit_p, fn_name, blk_name, e2, nh1)
        } else if ((!((flags & 64) == 0)) || (opstr == "h.arena.exit")) {
            let nr = (if (pairp(rstk) && al_eq(head(rstk), sym("arena"))) { tail(rstk) } else { rstk });
            xa_air_v_step_consume_insts(insts, al_wrap((i + 1)), n, nr, c2, valtbl, blocks, blkidx, uses_m, emit_p, fn_name, blk_name, e2, nh1)
        } else {
            xa_air_v_step_consume_insts(insts, al_wrap((i + 1)), n, rstk, c2, valtbl, blocks, blkidx, uses_m, emit_p, fn_name, blk_name, e2, nh1)
        }
    }
}

/// Propagates consumed-value status from CFG edge arguments to successor block parameters.
pub fn xa_air_v_consume_edge_params(arg_ops: Val, params: Val, cout: Val, valtbl: Val, blocks: Val, acc: Val) -> Val {
    if (arg_ops.is_none() || params.is_none()) {
        acc
    } else {
        let aop = head(arg_ops);
        let pname = xa_air_v_param_name(head(params));
        if (al_eq(xa_air_v_op_tag(aop), sym("var")) &&
            al_truthy(&(xa_air_v_var_consumed_p(xa_air_v_op_arg1(aop), cout, valtbl, blocks)))) {
            xa_air_v_consume_edge_params(tail(arg_ops), tail(params), cout, valtbl, blocks, xa_sb_put(pname, true, acc))
        } else {
            xa_air_v_consume_edge_params(tail(arg_ops), tail(params), cout, valtbl, blocks, acc)
        }
    }
}

/// Propagates the may-be-consumed value set along outgoing CFG edges, enqueuing successors on growth.
pub fn xa_air_v_consume_prop(edges: Val, cout: Val, blocks: Val, cin_m: Val, wl: Val, in_wl: Val, valtbl: Val, ordered_vars: Val) -> Val {
    if edges.is_none() {
        vec![cin_m, wl, in_wl]
    } else {
        let ed = head(edges);
        let tb = head(ed);
        let arg_ops = nth(1, ed);
        let tparams = xa_air_blk_params(xa_air_v_blk_at(blocks, tb));
        let cclean = xa_air_v_set_del_params(tparams, cout);
        let edge_c = xa_air_v_consume_edge_params(arg_ops, tparams, cout, valtbl, blocks, cclean);
        let old_h = xa_sb_get(tb, cin_m);
        let new_c = (if old_h.is_none() { edge_c } else { xa_air_v_set_union(tail(old_h), edge_c, ordered_vars) });
        let changed = (if old_h.is_none() { true } else { xa_air_v_set_grew_p(tail(old_h), new_c) });
        let wp = (if al_truthy(&(changed)) { xa_air_v_wl_push(tb, wl, in_wl) } else { cons(wl, in_wl) });
        xa_air_v_consume_prop(tail(edges), cout, blocks, xa_sb_put(tb, new_c, cin_m), head(wp), tail(wp), valtbl, ordered_vars)
    }
}

/// Propagates mid-block consumed sets to catch handler targets along exception edges.
pub fn xa_air_v_consume_prop_handlers(houts: Val, blocks: Val, cin_m: Val, wl: Val, in_wl: Val, valtbl: Val, ordered_vars: Val) -> Val {
    if houts.is_none() {
        vec![cin_m, wl, in_wl]
    } else {
        let ho = head(houts);
        let res = xa_air_v_consume_prop(head(ho), nth(1, ho), blocks, cin_m, wl, in_wl, valtbl, ordered_vars);
        xa_air_v_consume_prop_handlers(tail(houts), blocks, head(res), nth(1, res), nth(2, res), valtbl, ordered_vars)
    }
}

/// Forward fixpoint dataflow computing may-be-consumed SSA values across all reachable blocks.
pub fn xa_air_v_consume_df_loop(wl: Val, in_wl: Val, blocks: Val, blkidx: Val, rstack_m: Val, cin_m: Val, valtbl: Val, ordered_vars: Val) -> Val {
    if wl.is_none() {
        cin_m
    } else {
        let b = head(wl);
        let rem_wl = tail(wl);
        let rem_iwl = xa_air_v_set_del(b, in_wl);
        let rh = xa_sb_get(b, rstack_m);
        let rstk = (if rh.is_none() { None } else { tail(rh) });
        let blk = xa_air_v_blk_at(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let ci = {
            let h = xa_sb_get(b, cin_m);
            if h.is_none() {
                HashMap::new()
            } else {
                tail(h)
            }
        };
        let sres = xa_air_v_step_consume_insts(insts, 0, xa_air_v_ninsts(insts), rstk, ci, valtbl, blocks, blkidx, None, None, None, None, None, None);
        let orstk = head(sres);
        let cout = nth(1, sres);
        let houts0 = nth(3, sres);
        let term = xa_air_blk_term(blk);
        let cf = xa_air_v_stack_catch_frame(orstk);
        let houts = if ((!term.is_none()) &&
                (!cf.is_none()) &&
                (!((nth(1, cf)).is_none())) &&
                (xa_air_term_op(term).to_string() == "h.catch-ret")) {
            cons(vec![vec![vec![nth(1, cf), None, true]], cout], houts0)
        } else {
            houts0
        };
        let tedges = if term.is_none() {
            None
        } else {
            xa_air_v_term_edges_loop(xa_air_term_args(term), blkidx, None)
        };
        let p1 = xa_air_v_consume_prop(tedges, cout, blocks, cin_m, rem_wl, rem_iwl, valtbl, ordered_vars);
        let p2 = xa_air_v_consume_prop_handlers(houts, blocks, head(p1), nth(1, p1), nth(2, p1), valtbl, ordered_vars);
        xa_air_v_consume_df_loop(nth(1, p2), nth(2, p2), blocks, blkidx, rstack_m, head(p2), valtbl, ordered_vars)
    }
}

/// Emits final use-after-consume and reuse-precondition diagnostics across all blocks.
pub fn xa_air_v_consume_emit_blks(blocks: Val, b: Val, nb: Val, rpo_num: Val, rstack_m: Val, cin_m: Val, valtbl: Val, blkidx: Val, uses_m: Val, fn_name: Val, errs: Val) -> Val {
    if (b >= nb) {
        errs
    } else {
        let blk = xa_air_v_blk_at(blocks, b);
        let bname = xa_air_blk_name(blk);
        let insts = xa_air_blk_insts(blk);
        let rh = xa_sb_get(b, rstack_m);
        let rstk = (if rh.is_none() { None } else { tail(rh) });
        let ci = if (!(al_truthy(&(xa_sb_has_p(b, rpo_num))))) {
            HashMap::new()
        } else {
            {
                let h = xa_sb_get(b, cin_m);
                if h.is_none() {
                    HashMap::new()
                } else {
                    tail(h)
                }
            }
        };
        let sres = xa_air_v_step_consume_insts(insts, 0, xa_air_v_ninsts(insts), rstk, ci, valtbl, blocks, blkidx, uses_m, true, fn_name, bname, errs, None);
        let cout = nth(1, sres);
        let e1 = nth(2, sres);
        let term = xa_air_blk_term(blk);
        let e2 = if term.is_none() {
            e1
        } else {
            xa_air_v_check_consumed_vars(xa_air_v_term_vars(term), cout, valtbl, blocks, true, fn_name, bname, xa_air_term_src(term), e1)
        };
        xa_air_v_consume_emit_blks(blocks, al_wrap((b + 1)), nb, rpo_num, rstack_m, cin_m, valtbl, blkidx, uses_m, fn_name, e2)
    }
}

/// Runs consume-on-reuse dataflow and error emission using a precomputed root use-count map.
pub fn xa_air_v_check_consume_uses(fn_: Val, rpo_num: Val, rstack_m: Val, ordered_vars: Val, uses_m: Val, errs: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = xa_air_v_nblks(blocks);
    let blkidx = xa_air_fn_blkidx(fn_);
    let valtbl = xa_air_fn_valtbl(fn_);
    let fn_name = xa_air_fn_name(fn_);
    let cin_m = xa_air_v_consume_df_loop(vec![0], xa_sb_put(0, true, HashMap::new()), blocks, blkidx, rstack_m, xa_sb_put(0, HashMap::new(), HashMap::new()), valtbl, ordered_vars);
    xa_air_v_consume_emit_blks(blocks, 0, nb, rpo_num, rstack_m, cin_m, valtbl, blkidx, uses_m, fn_name, errs)
}

/// Counts root SSA uses and runs full consume-on-reuse verification on a function.
pub fn xa_air_v_check_consume(fn_: Val, rpo_num: Val, rstack_m: Val, ordered_vars: Val, errs: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = xa_air_v_nblks(blocks);
    let valtbl = xa_air_fn_valtbl(fn_);
    let uses_m = xa_air_v_count_fn_uses(blocks, 0, nb, valtbl, HashMap::new());
    xa_air_v_check_consume_uses(fn_, rpo_num, rstack_m, ordered_vars, uses_m, errs)
}

