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

