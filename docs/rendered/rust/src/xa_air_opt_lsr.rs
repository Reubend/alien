// [Alien pure view (rust) | 260 fns, 0 structs | 0 effectful]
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

/// True when AIR type `ty` occupies a GPR (`'gp` class or materialized `b1`; excludes FP and SIMD).
// local
fn xa_air_opt_loop_lsr_gp_ty_p(ty: Val) -> Val {
    (al_eq(xa_air_opt_licm_rclass(ty), sym("gp")) || (ty == "b1"))
}

/// Number of GPR-occupying header parameters in `ps` (includes materialized `b1`; excludes FP and SIMD).
pub fn xa_air_opt_loop_lsr_hdr_gp(ps: Val, n: i64) -> i64 {
    if ps.is_none() {
        n
    } else {
        xa_air_opt_loop_lsr_hdr_gp(tail(ps), (if al_truthy(&(xa_air_opt_loop_lsr_gp_ty_p(nth(1, head(ps))))) { al_wrap((n + 1)) } else { n }))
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

/// Counts distinct canonicalized non-rematerializable GPR values in `ks` defined outside loop `lp`.
/// Materialized `b1` values occupy `raw-int` GPRs across the loop (only intra-block flag-resident compares stay in
/// RFLAGS, and those are defined inside `lp` rather than crossing from outside `lp` into header `h`).
// local
fn xa_air_opt_loop_lsr_count_gp(ks: Val, lp: Val, fx: Val, inv: Val) -> i64 {
    if ks.is_none() {
        inv.len()
    } else {
        let u = xa_air_opt_loop_lsr_canon_var(head(ks), fx, 0);
        let vt = fx[2];
        let st = if ((!inv.contains_key(u)) &&
                al_truthy(&(xa_air_opt_loop_lsr_gp_ty_p(xa_air_opt_licm_type_of(u, vt))))) {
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
        let mo = xa_air_opt_r2_post_mod_data(
            xa_air_opt_l_inline_straight_mod(xa_air_opt_r4_m4b_post_loop(m0, xa_air_pwf_ro_fns(m0, HashMap::new()), None)),
            md
        );
        vec![
            xa_air_print_mod(xa_air_mk_mod(nm, md, sp, at)),
            xa_air_print_mod(xa_air_mk_mod(nm, md, mp, at)),
            xa_air_print_mod(xa_air_mk_mod(nm, md, so, at)),
            xa_air_print_mod(xa_air_mk_mod(nm, md, mo, at))
        ]
    }
}

/// Collect `sb-m` (`var -> t` for `(l.tc.load (type i64) (sym sandbox))`) and `cmp-m` (`var -> 'f|'t` for `==2` / `!=2`).
// local
fn xa_air_nosb2_scan_insts(insts: Val, i: i64, n: i64, sb_m: Val, cmp_m: Val) -> Val {
    if (i >= n) {
        cons(sb_m, cmp_m)
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let ds = xa_air_inst_dsts(ins);
        let as_ = xa_air_inst_args(ins);
        if (pairp(ds) && tail(ds).is_none() && al_truthy(&(xa_air_opt_licm_sandbox_tc_p(op, as_)))) {
            xa_air_nosb2_scan_insts(insts, al_wrap((i + 1)), n, map_put(sb_m, xa_air_v_dst_name(head(ds)), true), cmp_m)
        } else if (pairp(ds) &&
            tail(ds).is_none() &&
            ((op == "l.eq") || (op == "l.ne")) &&
            pairp(as_) &&
            pairp(tail(as_)) &&
            tail(tail(as_)).is_none() &&
            al_truthy(&({
                let a0 = nth(0, as_);
                let a1 = nth(1, as_);
                (
                    (
                        al_eq(xa_air_v_op_tag(a0), sym("var")) &&
                        (
                            sb_m.contains_key(xa_air_v_op_arg1(a0)) &&
                            (al_eq(xa_air_v_op_tag(a1), sym("imm-i")) && (xa_air_v_op_arg1(a1) == 2))
                        )
                    ) ||
                    (
                        al_eq(xa_air_v_op_tag(a1), sym("var")) &&
                        (
                            sb_m.contains_key(xa_air_v_op_arg1(a1)) &&
                            (al_eq(xa_air_v_op_tag(a0), sym("imm-i")) && (xa_air_v_op_arg1(a0) == 2))
                        )
                    )
                )
            }))) {
            xa_air_nosb2_scan_insts(insts, al_wrap((i + 1)), n, sb_m, map_put(cmp_m, xa_air_v_dst_name(head(ds)), (if (op == "l.eq") { sym("f") } else { true })))
        } else {
            xa_air_nosb2_scan_insts(insts, al_wrap((i + 1)), n, sb_m, cmp_m)
        }
    }
}

/// Scan all blocks of a function for `sandbox == 2` / `sandbox != 2` comparisons (two passes handle reverse block order).
// local
fn xa_air_nosb2_scan_blks(blks: Val, b: i64, nb: i64, sb_m: Val, cmp_m: Val) -> Val {
    if (b >= nb) {
        cons(sb_m, cmp_m)
    } else {
        let is = xa_air_blk_insts(al_vec_ref(blks, b));
        let r = xa_air_nosb2_scan_insts(is, 0, is.len(), sb_m, cmp_m);
        xa_air_nosb2_scan_blks(blks, al_wrap((b + 1)), nb, head(r), tail(r))
    }
}

/// Rewrite `l.eq/l.ne sb 2` instructions to constant comparisons (`0 == 1` / `0 == 0`) for any non-branch uses (e.g. `l.select`).
// local
fn xa_air_nosb2_rw_insts(insts: Val, i: i64, n: i64, cmp_m: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        cons(xa_air_list_to_vec(reverse(acc)), chg)
    } else {
        let ins = al_vec_ref(insts, i);
        let ds = xa_air_inst_dsts(ins);
        let k = (if (pairp(ds) && tail(ds).is_none()) { cmp_m.get(xa_air_v_dst_name(head(ds))) } else { None });
        if k.is_none() {
            xa_air_nosb2_rw_insts(insts, al_wrap((i + 1)), n, cmp_m, cons(ins, acc), chg)
        } else {
            let nins = xa_air_mk_inst(
                ds,
                "l.eq",
                vec![vec![sym("imm-i"), 0], vec![sym("imm-i"), (if al_eq(k, true) { 0 } else { 1 })]],
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            );
            xa_air_nosb2_rw_insts(insts, al_wrap((i + 1)), n, cmp_m, cons(nins, acc), true)
        }
    }
}

/// Rewrite `(br c t-tgt f-tgt)` to `(jump f-tgt)` / `(jump t-tgt)` when `c` is in `cmp-m` (strict 3-arg `br` arity check).
// local
fn xa_air_nosb2_rw_term(tm: Val, cmp_m: Val) -> Val {
    if (tm.is_none() || (!(xa_air_term_op(tm).to_string() == "br"))) {
        cons(tm, None)
    } else {
        let as_ = xa_air_term_args(tm);
        let ok3 = (
            pairp(as_) &&
            (pairp(tail(as_)) && (pairp(tail(tail(as_))) && tail(tail(tail(as_))).is_none()))
        );
        let c = (if al_truthy(&(ok3)) { head(as_) } else { None });
        let k = if ((!c.is_none()) && al_eq(xa_air_v_op_tag(c), sym("var"))) {
            cmp_m.get(xa_air_v_op_arg1(c))
        } else {
            None
        };
        if k.is_none() {
            cons(tm, None)
        } else {
            cons(
                xa_air_mk_term(
                    "jump",
                    vec![(if al_eq(k, true) { nth(1, as_) } else { nth(2, as_) })],
                    xa_air_term_src(tm),
                    xa_air_term_attrs(tm)
                ),
                true
            )
        }
    }
}

/// Rewrite all blocks of `fn` using `cmp-m`.
// local
fn xa_air_nosb2_rw_blks(blks: Val, b: i64, nb: i64, cmp_m: Val, acc: Val, chg: Val) -> Val {
    if (b >= nb) {
        cons(xa_air_list_to_vec(reverse(acc)), chg)
    } else {
        let blk = al_vec_ref(blks, b);
        let is = xa_air_blk_insts(blk);
        let ri = xa_air_nosb2_rw_insts(is, 0, is.len(), cmp_m, None, None);
        let rt = xa_air_nosb2_rw_term(xa_air_blk_term(blk), cmp_m);
        let c1 = al_or(tail(ri), || tail(rt));
        let nb1 = if al_truthy(&(c1)) {
            xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                head(ri),
                head(rt),
                xa_air_blk_attrs(blk)
            )
        } else {
            blk
        };
        xa_air_nosb2_rw_blks(blks, al_wrap((b + 1)), nb, cmp_m, cons(nb1, acc), (if al_truthy(&(chg)) { chg } else { c1 }))
    }
}

/// Fold `(l.tc.load sandbox) == 2` -> false in one AIR-L function, then clean up CFG & dead code.
pub fn xa_air_opt_no_sb2_fn(fn_: Val) -> Val {
    let blks = xa_air_fn_blocks(fn_);
    let nb = blks.len();
    let s0 = xa_air_nosb2_scan_blks(blks, 0, nb, HashMap::new(), HashMap::new());
    let s1 = if (head(s0).len() == 0) {
        s0
    } else {
        xa_air_nosb2_scan_blks(blks, 0, nb, head(s0), tail(s0))
    };
    let cmp_m = tail(s1);
    if (cmp_m.len() == 0) {
        fn_
    } else {
        let rw = xa_air_nosb2_rw_blks(blks, 0, nb, cmp_m, None, None);
        if (!al_truthy(&(tail(rw)))) {
            fn_
        } else {
            xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn_, head(rw)))
        }
    }
}

/// Fold `(l.tc.load sandbox) == 2` -> false across a list of AIR-L functions.
pub fn xa_air_opt_no_sb2_fns(fns: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else {
        xa_air_opt_no_sb2_fns(tail(fns), cons(xa_air_opt_no_sb2_fn(head(fns)), acc))
    }
}

/// Public entry: fold unreachable `sandbox == 2` checks across a non-JIT, non-sandbox AIR-L module.
pub fn xa_air_opt_no_sb2_mod(lmod: Val) -> Val {
    xa_air_mk_mod(
        xa_air_mod_name(lmod),
        xa_air_mod_data(lmod),
        xa_air_opt_no_sb2_fns(xa_air_mod_funcs(lmod), None),
        xa_air_mod_attrs(lmod)
    )
}

/// O(nb) incoming-edge argument collector (`blk-name -> (arg-list ...)`), replacing O(nb^2) all-block scans in `m8` & `r11ss`.
// local
fn xa_air_r5_inc_ops(ops: Val, m: Val) -> Val {
    if ops.is_none() {
        m
    } else {
        let o = head(ops);
        let tg = xa_air_v_op_tag(o);
        if al_eq(tg, sym("blk-ref")) {
            let tnm = xa_air_v_op_arg1(o).to_string();
            xa_air_r5_inc_ops(tail(ops), map_put(m, tnm, cons(xa_air_v_op_arg2(o), m.get(tnm))))
        } else if al_eq(tg, sym("sw-arm")) {
            xa_air_r5_inc_ops(cons(nth(2, o), tail(ops)), m)
        } else {
            xa_air_r5_inc_ops(tail(ops), m)
        }
    }
}

pub fn xa_air_r5_collect_inc_args(blks: Vec<Val>, b: i64, nb: i64, m: Val) -> Val {
    if (b >= nb) {
        m
    } else {
        let tm = xa_air_blk_term(al_vec_ref(blks, b));
        xa_air_r5_collect_inc_args(blks, al_wrap((b + 1)), nb, (if tm.is_none() { m } else { xa_air_r5_inc_ops(xa_air_term_args(tm), m) }))
    }
}

/// Build `idom[b] -> ascending list of direct dom-tree children` in O(nb) for fast dominated-subtree walks.
pub fn xa_air_r5_dom_children(b: i64, idom: Val, m: Val) -> Val {
    if (b <= 0) {
        m
    } else {
        let p = idom.get(b);
        xa_air_r5_dom_children(al_wrap((b - 1)), idom, (if p.is_none() { m } else { map_put(m, p, cons(b, m.get(p))) }))
    }
}

/// O(deg_in) check whether any predecessor of `b` in `preds-m` is non-cold (`not cold` and `not pwf-cold`).
pub fn xa_air_r5_has_hot_pred_m(blks: Vec<Val>, ps: Val) -> bool {
    if ps.is_none() {
        None
    } else {
        let at = xa_air_blk_attrs(al_vec_ref(blks, head(ps)));
        if ((!(al_truthy(&(xa_air_v_has_attr_p(at, "cold"))))) &&
            (!(al_truthy(&(xa_air_v_has_attr_p(at, "pwf-cold")))))) {
            true
        } else {
            xa_air_r5_has_hot_pred_m(blks, tail(ps))
        }
    }
}

/// O(|m|) unordered `map-fold` collecting already-used `"ll<N>#"` prefixes from `blkidx` or `valtbl`.
pub fn xa_air_r5_ll_used_pfx(m: Val, acc: Val) -> Val {
    al_map_fold((|u, k, _v| {
        let s = (if stringp(k) { k } else { k.to_string() });
        if ((s.len() >= 4) && al_truthy(&(string_eq_at(s, 0, "ll")))) {
            let p = string_find(s, "#", 2);
            if (p >= 2) {
                map_put(u, (&s[0..al_wrap((p + 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */), true)
            } else {
                u
            }
        } else {
            u
        }
    }), acc, m)
}

/// O(nb) `jump`/`br`-only incoming edge collector: maps `bname -> 'bad` on self-edge or non-jump/br ref, else list of edge arg-lists.
// local
fn xa_air_r5_jb_mark_bad(ops: Val, m: Val) -> Val {
    if ops.is_none() {
        m
    } else {
        let o = head(ops);
        let tg = xa_air_v_op_tag(o);
        if al_eq(tg, sym("blk-ref")) {
            xa_air_r5_jb_mark_bad(tail(ops), map_put(m, xa_air_v_op_arg1(o).to_string(), sym("bad")))
        } else if al_eq(tg, sym("sw-arm")) {
            xa_air_r5_jb_mark_bad(cons(nth(2, o), tail(ops)), m)
        } else {
            xa_air_r5_jb_mark_bad(tail(ops), m)
        }
    }
}

// local
fn xa_air_r5_jb_add_ref(ref_: Val, bnm: String, m: Val) -> Val {
    if (!(al_eq(xa_air_v_op_tag(ref_), sym("blk-ref")))) {
        m
    } else {
        let tnm = xa_air_v_op_arg1(ref_).to_string();
        if (tnm == bnm) {
            map_put(m, tnm, sym("bad"))
        } else if al_eq(m.get(tnm), sym("bad")) {
            m
        } else {
            map_put(m, tnm, cons(xa_air_v_op_arg2(ref_), m.get(tnm)))
        }
    }
}

pub fn xa_air_r5_collect_jb_inc(blks: Vec<Val>, b: i64, nb: i64, m: Val) -> Val {
    if (b >= nb) {
        m
    } else {
        let blk = al_vec_ref(blks, b);
        let tm = xa_air_blk_term(blk);
        if tm.is_none() {
            xa_air_r5_collect_jb_inc(blks, al_wrap((b + 1)), nb, m)
        } else {
            let bnm = xa_air_blk_name(blk).to_string();
            let top = xa_air_term_op(tm).to_string();
            let tas = xa_air_term_args(tm);
            xa_air_r5_collect_jb_inc(blks, al_wrap((b + 1)), nb, (if ((top == "jump") && (xa_list_len(tas) == 1)) { xa_air_r5_jb_add_ref(nth(0, tas), bnm, m) } else { (if ((top == "br") && (xa_list_len(tas) == 3)) { xa_air_r5_jb_add_ref(nth(2, tas), bnm, xa_air_r5_jb_add_ref(nth(1, tas), bnm, m)) } else { xa_air_r5_jb_mark_bad(tas, m) }) }))
        }
    }
}

/// True when any block in `blks[b..nb)` carries the `"loop-header"` attribute (shared R3/R5 fast guard).
pub fn xa_air_r5_has_lh_p(blks: Vec<Val>, b: i64, nb: i64) -> bool {
    if (b >= nb) {
        None
    } else if al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blks, b)), "loop-header"))) {
        true
    } else {
        xa_air_r5_has_lh_p(blks, al_wrap((b + 1)), nb)
    }
}

/// Allocation-free tail-recursive check whether operand list `ops` references SSA variable `pnm`.
pub fn xa_air_r5ub_ops_has_var(ops: Val, pnm: Val) -> bool {
    if ops.is_none() {
        None
    } else {
        let a = head(ops);
        let tg = xa_air_v_op_tag(a);
        if (al_eq(tg, sym("var")) && (xa_air_v_op_arg1(a) == pnm)) {
            true
        } else if al_eq(tg, sym("blk-ref")) {
            xa_air_r5ub_ops_has_var(xa_append_fast(xa_air_v_op_arg2(a), tail(ops)), pnm)
        } else if al_eq(tg, sym("sw-arm")) {
            xa_air_r5ub_ops_has_var(cons(nth(2, a), tail(ops)), pnm)
        } else {
            xa_air_r5ub_ops_has_var(tail(ops), pnm)
        }
    }
}

/// True when `iv[i..n)` contains an `(l.load (type i64) _ (i 3))` vector-length load.
// local
fn xa_air_r5_iv_has_lenload_p(iv: Vec<Val>, i: i64, n: i64) -> bool {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(iv, i);
        let as_ = xa_air_inst_args(ins);
        if ((xa_air_inst_op(ins).to_string() == "l.load") &&
            (xa_list_len(as_) == 3) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
            ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "i64") &&
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(2, as_)) == 3)) {
            true
        } else {
            xa_air_r5_iv_has_lenload_p(iv, al_wrap((i + 1)), n)
        }
    }
}

/// True when any block in `blks[b..nb)` contains an `(l.load (type i64) _ (i 3))` vector-length load.
pub fn xa_air_r5_has_lenload_p(blks: Vec<Val>, b: i64, nb: i64) -> bool {
    if (b >= nb) {
        None
    } else {
        let iv = xa_air_blk_insts(al_vec_ref(blks, b));
        if al_truthy(&(xa_air_r5_iv_has_lenload_p(iv, 0, iv.len()))) {
            true
        } else {
            xa_air_r5_has_lenload_p(blks, al_wrap((b + 1)), nb)
        }
    }
}

/// Single-pass opcode bitmask scan for `xa-air-opt-r5-post-fn` fast-path guards (zero map allocations).
/// Bits: 1=loop-header, 2=l.load i64 3, 4=l.sar, 8=l.shl, 16=l.ult, 32=l.ge -2^31, 64=trunc/sext/loadx/storex, 128=cold.
// local
fn xa_air_r5_scan_iv(iv: Vec<Val>, i: i64, n: i64, fl: i64) -> i64 {
    if ((i >= n) || ((fl & 126) == 126)) {
        fl
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let f1 = (if (op == "l.sar") { (fl | 4) } else { (if (op == "l.shl") { (fl | 8) } else { (if (op == "l.ult") { (fl | 16) } else { (if ((op == "l.trunc") || (op == "l.sext") || (op == "l.loadx") || (op == "l.storex")) { (fl | 64) } else { (if ((op == "l.load") &&
            (xa_list_len(as_) == 3) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
            ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "i64") &&
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(2, as_)) == 3)) { (fl | 2) } else { (if ((op == "l.ge") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == -2147483648)) { (fl | 32) } else { fl }) }) }) }) }) });
        xa_air_r5_scan_iv(iv, al_wrap((i + 1)), n, f1)
    }
}

/// Accumulate `xa-air-r5-scan-iv` bits plus `"loop-header"` (1) and `"cold"` (128) across `blks[b..nb)`.
pub fn xa_air_r5_scan_flags(blks: Vec<Val>, b: i64, nb: i64, fl: i64) -> i64 {
    if ((b >= nb) || (fl == 255)) {
        fl
    } else {
        let blk = al_vec_ref(blks, b);
        let at = xa_air_blk_attrs(blk);
        let iv = xa_air_blk_insts(blk);
        let f1 = (if al_truthy(&(xa_air_v_has_attr_p(at, "loop-header"))) { (fl | 1) } else { fl });
        let f2 = (if al_truthy(&(xa_air_v_has_attr_p(at, "cold"))) { (f1 | 128) } else { f1 });
        xa_air_r5_scan_flags(blks, al_wrap((b + 1)), nb, xa_air_r5_scan_iv(iv, 0, iv.len(), f2))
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

/// Propagate `nn-m` exclusive upper bounds `0 <= v < C` into non-entry, non-handler, non-inst-target `i64` block
/// parameters `p` when EVERY incoming edge `pred -> b` passes either `p` itself (inductive self-copy), an immediate
/// in `[0, 67108863]`, or a var `v` proven `< C_e` on `pred -> b` (via `xa-air-r17sf-edge-ult-lim`), with >= 1 non-self edge.
/// Return `-1` on unproven or unrecognized edge, `-2` if all refs to `tbnm` in `ops` were self-copies, or `hi > 0`.
/// Starts with `best = -3` ("not yet seen") so any listed predecessor with no recognized ref to `tbnm` fails closed (`-1`).
// local
fn xa_air_r19nn_edge_lim(p: i64, tb: i64, tbnm: String, j: i64, pnm: String, blks: Vec<Val>, bi: Val, def_m: Val, m: Val, idom: Val, nb: i64) -> i64 {
    let tm = xa_air_blk_term(al_vec_ref(blks, p));
    let tas = (if tm.is_none() { None } else { xa_air_term_args(tm) });
    xa_air_r19nn_ops_lim(tas, p, tb, tbnm, j, pnm, blks, bi, def_m, m, idom, nb, -3)
}

// local
fn xa_air_r19nn_ops_lim(ops: Val, p: i64, tb: i64, tbnm: String, j: i64, pnm: String, blks: Vec<Val>, bi: Val, def_m: Val, m: Val, idom: Val, nb: i64, best: i64) -> i64 {
    if ops.is_none() {
        if (best == -3) {
            -1
        } else {
            best
        }
    } else {
        let a = head(ops);
        let tg = xa_air_v_op_tag(a);
        if (al_eq(tg, sym("blk-ref")) && (xa_air_v_op_arg1(a).to_string() == tbnm)) {
            let as_ = xa_air_v_op_arg2(a);
            if (!(j < xa_list_len(as_))) {
                -1
            } else {
                let op = nth(j, as_);
                let ot = xa_air_v_op_tag(op);
                let el = (if (al_eq(ot, sym("var")) && (xa_air_v_op_arg1(op) == pnm)) { -2 } else { (if (al_eq(ot, sym("imm-i")) &&
                    al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(op)))) &&
                    (xa_air_v_op_arg1(op) >= 0) &&
                    (xa_air_v_op_arg1(op) < 67108864)) { al_wrap((xa_air_v_op_arg1(op) + 1)) } else { (if al_eq(ot, sym("var")) { xa_air_r17sf_edge_ult_lim(p, tb, xa_air_v_op_arg1(op), blks, bi, def_m, m, idom, nb) } else { -1 }) }) });
                if (el == -1) {
                    -1
                } else if (el == -2) {
                    xa_air_r19nn_ops_lim(tail(ops), p, tb, tbnm, j, pnm, blks, bi, def_m, m, idom, nb, (if (best == -3) { -2 } else { best }))
                } else {
                    xa_air_r19nn_ops_lim(tail(ops), p, tb, tbnm, j, pnm, blks, bi, def_m, m, idom, nb, (if (el > best) { el } else { best }))
                }
            }
        } else if al_eq(tg, sym("sw-arm")) {
            xa_air_r19nn_ops_lim(cons(nth(2, a), tail(ops)), p, tb, tbnm, j, pnm, blks, bi, def_m, m, idom, nb, best)
        } else {
            xa_air_r19nn_ops_lim(tail(ops), p, tb, tbnm, j, pnm, blks, bi, def_m, m, idom, nb, best)
        }
    }
}

// local
fn xa_air_r19nn_preds_lim(ps: Val, tb: i64, tbnm: String, j: i64, pnm: String, blks: Vec<Val>, bi: Val, def_m: Val, m: Val, idom: Val, nb: i64, hi: i64) -> i64 {
    if ps.is_none() {
        hi
    } else {
        let el = xa_air_r19nn_edge_lim(head(ps), tb, tbnm, j, pnm, blks, bi, def_m, m, idom, nb);
        if (el == -1) {
            -1
        } else if (el == -2) {
            xa_air_r19nn_preds_lim(tail(ps), tb, tbnm, j, pnm, blks, bi, def_m, m, idom, nb, hi)
        } else {
            xa_air_r19nn_preds_lim(tail(ps), tb, tbnm, j, pnm, blks, bi, def_m, m, idom, nb, (if (el > hi) { el } else { hi }))
        }
    }
}

// local
fn xa_air_r19nn_ps(ps: Val, j: i64, b: i64, bnm: String, preds: Val, blks: Vec<Val>, bi: Val, def_m: Val, idom: Val, nb: i64, m: Val, chg: Val) -> Val {
    if ps.is_none() {
        cons(m, chg)
    } else {
        let p = head(ps);
        let pnm = xa_air_v_param_name(p);
        let pty = xa_air_v_param_type(p).to_string();
        if ((!(pty == "i64")) || m.contains_key(pnm)) {
            xa_air_r19nn_ps(tail(ps), al_wrap((j + 1)), b, bnm, preds, blks, bi, def_m, idom, nb, m, chg)
        } else {
            let hl = xa_air_r19nn_preds_lim(preds, b, bnm, j, pnm, blks, bi, def_m, m, idom, nb, -2);
            if (hl > 0) {
                xa_air_r19nn_ps(tail(ps), al_wrap((j + 1)), b, bnm, preds, blks, bi, def_m, idom, nb, map_put(m, pnm, cons(cons(b, hl), m.get(pnm))), true)
            } else {
                xa_air_r19nn_ps(tail(ps), al_wrap((j + 1)), b, bnm, preds, blks, bi, def_m, idom, nb, m, chg)
            }
        }
    }
}

// local
fn xa_air_r19nn_blks(blks: Vec<Val>, b: i64, nb: i64, bi: Val, preds_m: Val, def_m: Val, idom: Val, it: Val, m: Val, chg: Val) -> Val {
    if (b >= nb) {
        cons(m, chg)
    } else {
        let blk = al_vec_ref(blks, b);
        let bnm = xa_air_blk_name(blk).to_string();
        let ps = xa_air_blk_params(blk);
        let pr = preds_m.get(b);
        if ((b == 0) ||
            ps.is_none() ||
            pr.is_none() ||
            it.contains_key(bnm) ||
            al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")))) {
            xa_air_r19nn_blks(blks, al_wrap((b + 1)), nb, bi, preds_m, def_m, idom, it, m, chg)
        } else {
            let r = xa_air_r19nn_ps(ps, 0, b, bnm, pr, blks, bi, def_m, idom, nb, m, chg);
            xa_air_r19nn_blks(blks, al_wrap((b + 1)), nb, bi, preds_m, def_m, idom, it, head(r), tail(r))
        }
    }
}

pub fn xa_air_r19_nn_bparams(blks: Vec<Val>, nb: i64, bi: Val, preds_m: Val, def_m: Val, idom: Val, m: Val, rem: i64) -> Val {
    if (rem <= 0) {
        m
    } else {
        let it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, HashMap::new());
        let r = xa_air_r19nn_blks(blks, 1, nb, bi, preds_m, def_m, idom, it, m, None);
        if al_truthy(&(tail(r))) {
            xa_air_r19_nn_bparams(blks, nb, bi, preds_m, def_m, idom, head(r), al_wrap((rem - 1)))
        } else {
            head(r)
        }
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

// local
fn xa_air_r19sb_u64_ge_p(s: i64, n: i64) -> bool {
    ((n > 0) && ((s < 0) || (s >= n)))
}

/// Match `(l.eq v (i S))` or `(l.ne v (i S))` (either arg order) -> `(is-ne v-nm S)` or nil.
// local
fn xa_air_r19sb_match_cmp(ins: Val) -> Val {
    if (ins.is_none() || (!xa_air_inst_facts(ins).is_none())) {
        None
    } else {
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        if (((op == "l.eq") || (op == "l.ne")) && (xa_list_len(as_) == 2)) {
            let a0 = nth(0, as_);
            let a1 = nth(1, as_);
            let ne = (op == "l.ne");
            if (al_eq(xa_air_v_op_tag(a0), sym("var")) &&
                al_eq(xa_air_v_op_tag(a1), sym("imm-i")) &&
                al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a1))))) {
                vec![ne, xa_air_v_op_arg1(a0), xa_air_v_op_arg1(a1)]
            } else if (al_eq(xa_air_v_op_tag(a1), sym("var")) &&
                al_eq(xa_air_v_op_tag(a0), sym("imm-i")) &&
                al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a0))))) {
                vec![ne, xa_air_v_op_arg1(a1), xa_air_v_op_arg1(a0)]
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Check whether all var args in `ops` are strictly defined in blocks dominating `hbid` (`db != hbid`).
// local
fn xa_air_r19sb_ops_sdom_p(ops: Val, hbid: i64, vt: Val, idom: Val, nb: i64) -> bool {
    if ops.is_none() {
        true
    } else {
        let op = head(ops);
        let tg = xa_air_v_op_tag(op);
        if (!(al_eq(tg, sym("var")))) {
            xa_air_r19sb_ops_sdom_p(tail(ops), hbid, vt, idom, nb)
        } else {
            let ve = vt.get(xa_air_v_op_arg1(op));
            let db = (if ve.is_none() { -1 } else { nth(3, ve) });
            if (numberp(db) &&
                (db >= 0) &&
                (!(db == hbid)) &&
                al_truthy(&(xa_air_r1_dom_p(db, hbid, idom, nb)))) {
                xa_air_r19sb_ops_sdom_p(tail(ops), hbid, vt, idom, nb)
            } else {
                None
            }
        }
    }
}

/// Find param index of `xnm` in `ps` (directly if `i64`, or via `l.val.bits p` if `val`!) -> `(pidx . is-val)` or nil.
// local
fn xa_air_r19sb_find_xp(ps: Val, xnm: String, def_m: Val, j: i64) -> Val {
    let ins = def_m.get(xnm);
    let vb_p = (
        (!ins.is_none()) &&
        (
            (xa_air_inst_op(ins).to_string() == "l.val.bits") &&
            (
                pairp(xa_air_inst_args(ins)) &&
                al_eq(xa_air_v_op_tag(head(xa_air_inst_args(ins))), sym("var"))
            )
        )
    );
    let tgt = (if al_truthy(&(vb_p)) { xa_air_v_op_arg1(head(xa_air_inst_args(ins))) } else { xnm });
    xa_air_r19sb_pidx_l(ps, tgt, vb_p, j)
}

// local
fn xa_air_r19sb_pidx_l(ps: Val, tgt: String, vb_p: Val, j: i64) -> Val {
    if ps.is_none() {
        None
    } else {
        let p = head(ps);
        if ((xa_air_v_param_name(p) == tgt) &&
            (xa_air_v_param_type(p).to_string() == (if al_truthy(&(vb_p)) { "val" } else { "i64" }))) {
            cons(j, vb_p)
        } else {
            xa_air_r19sb_pidx_l(tail(ps), tgt, vb_p, al_wrap((j + 1)))
        }
    }
}

/// Extract `i64` var compared against `S` corresponding to edge argument `a-op` (either `a-op` itself if `i64`,
/// or `w` if `a-op = (l.fix.word w)` with explicit `(attr tag0 t)` when `vb-p`!).
// local
fn xa_air_r19sb_edge_vnm(a_op: Val, vb_p: Val, def_m: Val) -> Val {
    if (!(al_eq(xa_air_v_op_tag(a_op), sym("var")))) {
        None
    } else {
        let vn = xa_air_v_op_arg1(a_op);
        if (!al_truthy(&(vb_p))) {
            vn
        } else {
            let ins = def_m.get(vn);
            if ((!ins.is_none()) &&
                al_truthy(&(xa_air_opt_r16_fixword_tag0_p(ins))) &&
                pairp(xa_air_inst_args(ins)) &&
                al_eq(xa_air_v_op_tag(head(xa_air_inst_args(ins))), sym("var"))) {
                xa_air_v_op_arg1(head(xa_air_inst_args(ins)))
            } else {
                None
            }
        }
    }
}

/// Inspect predecessor `pb` of `hnm` (multi-param header, checked arg at `pidx`):
/// return `('guard pb s e-ref h-ref)` or `('maybe pb a-op vnm)` or nil.
// local
fn xa_air_r19sb_chk_pred(pb: i64, blks: Vec<Val>, hnm: String, pidx: i64, vb_p: Val, n: i64, def_m: Val) -> Val {
    let blk = al_vec_ref(blks, pb);
    let tm = xa_air_blk_term(blk);
    let top = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
    let tas = (if tm.is_none() { None } else { xa_air_term_args(tm) });
    if ((top == "br") &&
        (xa_list_len(tas) == 3) &&
        xa_air_term_attrs(tm).is_none() &&
        al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var"))) {
        let r1 = nth(1, tas);
        let r2 = nth(2, tas);
        let t1 = (if al_eq(xa_air_v_op_tag(r1), sym("blk-ref")) { xa_air_v_op_arg1(r1).to_string() } else { "" });
        let t2 = (if al_eq(xa_air_v_op_tag(r2), sym("blk-ref")) { xa_air_v_op_arg1(r2).to_string() } else { "" });
        let in1 = (t1 == hnm);
        let in2 = (t2 == hnm);
        if ((al_truthy(&(in1)) && al_truthy(&(in2))) || ((!al_truthy(&(in1))) && (!al_truthy(&(in2))))) {
            None
        } else {
            let href = (if al_truthy(&(in1)) { r1 } else { r2 });
            let eref = (if al_truthy(&(in1)) { r2 } else { r1 });
            let has = xa_air_v_op_arg2(href);
            let a0 = (if (pidx < xa_list_len(has)) { nth(pidx, has) } else { None });
            let vnm = (if a0.is_none() { None } else { xa_air_r19sb_edge_vnm(a0, vb_p, def_m) });
            let cm = xa_air_r19sb_match_cmp(def_m.get(xa_air_v_op_arg1(nth(0, tas))));
            if ((!vnm.is_none()) &&
                (!cm.is_none()) &&
                (nth(1, cm) == vnm) &&
                al_eq(nth(0, cm), in1) &&
                al_truthy(&(xa_air_r19sb_u64_ge_p(nth(2, cm), n)))) {
                vec![sym("guard"), pb, nth(2, cm), eref, href]
            } else if (!a0.is_none()) {
                vec![sym("maybe"), pb, a0, vnm]
            } else {
                None
            }
        }
    } else if ((top == "jump") &&
        (xa_list_len(tas) == 1) &&
        xa_air_term_attrs(tm).is_none() &&
        al_eq(xa_air_v_op_tag(head(tas)), sym("blk-ref")) &&
        (xa_air_v_op_arg1(head(tas)).to_string() == hnm)) {
        let has = xa_air_v_op_arg2(head(tas));
        if (pidx < xa_list_len(has)) {
            let a0 = nth(pidx, has);
            vec![sym("maybe"), pb, a0, xa_air_r19sb_edge_vnm(a0, vb_p, def_m)]
        } else {
            None
        }
    } else {
        None
    }
}

// local
fn xa_air_r19sb_all_preds(ps: Val, blks: Vec<Val>, hnm: String, pidx: i64, vb_p: Val, n: i64, def_m: Val, s_cur: Val, e_cur: Val, gs: Val, ms: Val) -> Val {
    if ps.is_none() {
        if (gs.is_none() || e_cur.is_none()) {
            None
        } else {
            vec![s_cur, e_cur, gs, ms]
        }
    } else {
        let r = xa_air_r19sb_chk_pred(head(ps), blks, hnm, pidx, vb_p, n, def_m);
        if r.is_none() {
            None
        } else if al_eq(head(r), sym("guard")) {
            let sv = nth(2, r);
            let er = nth(3, r);
            if (e_cur.is_none() || ((sv == s_cur) && (er == e_cur))) {
                xa_air_r19sb_all_preds(tail(ps), blks, hnm, pidx, vb_p, n, def_m, sv, er, cons(r, gs), ms)
            } else {
                None
            }
        } else {
            xa_air_r19sb_all_preds(tail(ps), blks, hnm, pidx, vb_p, n, def_m, s_cur, e_cur, gs, cons(r, ms))
        }
    }
}

/// Verify every non-sentinel-guarded predecessor's argument `a0` / `vnm` provably satisfies `!= s`.
// local
fn xa_air_r19sb_maybes_ok_p(ms: Val, s: i64, nn_m: Val, idom: Val, nb: i64) -> bool {
    if ms.is_none() {
        true
    } else {
        let m = head(ms);
        let pb = nth(1, m);
        let a0 = nth(2, m);
        let vnm = nth(3, m);
        let tg = xa_air_v_op_tag(a0);
        if (al_eq(tg, sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a0)))) &&
            (!(xa_air_v_op_arg1(a0) == s))) {
            xa_air_r19sb_maybes_ok_p(tail(ms), s, nn_m, idom, nb)
        } else if (!vnm.is_none()) {
            let du = xa_air_r17sf_dom_ub(nn_m.get(vnm), pb, idom, nb, -1);
            if ((du >= 0) && ((s < 0) || (s > du))) {
                xa_air_r19sb_maybes_ok_p(tail(ms), s, nn_m, idom, nb)
            } else {
                None
            }
        } else {
            None
        }
    }
}

// local
fn xa_air_r19sb_apply_guards(gs: Val, blks: Vec<Val>, edits: Val) -> Val {
    if gs.is_none() {
        edits
    } else {
        let g = head(gs);
        let pb = nth(1, g);
        let href = nth(4, g);
        let blk = al_vec_ref(blks, pb);
        let tm = xa_air_blk_term(blk);
        xa_air_r19sb_apply_guards(tail(gs), blks, map_put(edits, pb, xa_air_mk_blk(
            pb,
            xa_air_blk_name(blk),
            xa_air_blk_params(blk),
            xa_air_blk_insts(blk),
            xa_air_mk_term("jump", vec![href], xa_air_term_src(tm), None),
            xa_air_blk_attrs(blk)
        )))
    }
}

/// True when NO sentinel-guarded predecessor `pb` in `gs` loses dominance over exit block `ebid` when edges
/// move to `b -> CheckSent -> ebid` (if `pb` already dominates `b`, it still dominates `ebid` through `b`!).
// local
fn xa_air_r19sb_no_gdom_p(gs: Val, b: i64, ebid: i64, idom: Val, nb: i64) -> bool {
    if gs.is_none() {
        true
    } else {
        let pb = nth(1, head(gs));
        if (al_truthy(&(xa_air_r1_dom_p(pb, ebid, idom, nb))) &&
            (!(al_truthy(&(xa_air_r1_dom_p(pb, b, idom, nb)))))) {
            None
        } else {
            xa_air_r19sb_no_gdom_p(tail(gs), b, ebid, idom, nb)
        }
    }
}

/// True when `H`'s parameter facts remain sound once sentinel `v == S` enters `H` (forbids facts on `ps[pidx]`
/// other than `fix` for `vb-p`, and forbids `(range ...)` facts on any other parameter of `H`).
// local
fn xa_air_r19sb_ps_safe_p(ps: Val, j: i64, pidx: i64, vb_p: Val) -> bool {
    if ps.is_none() {
        true
    } else {
        let fs = xa_air_v_param_facts(head(ps));
        if al_truthy(&(if (j == pidx) {
            if fs.is_none() {
                true
            } else {
                if al_truthy(&(vb_p)) {
                    (tail(fs).is_none() && (head(fs).to_string() == "fix"))
                } else {
                    None
                }
            }
        } else {
            (!(al_truthy(&(xa_air_v_has_fact_p(fs, "range")))))
        })) {
            xa_air_r19sb_ps_safe_p(tail(ps), al_wrap((j + 1)), pidx, vb_p)
        } else {
            None
        }
    }
}

/// Try sentinel-fused BCE on non-entry multi-pred block `b > 0` (`block 0` receives external caller args!).
// local
fn xa_air_r19sb_try_hdr(b: i64, blks: Vec<Val>, nb: i64, preds_m: Val, vt: Val, bi: Val, def_m: Val, nn_m: Val, idom: Val, it: Val, seq: i64) -> Val {
    let blk = al_vec_ref(blks, b);
    let at = xa_air_blk_attrs(blk);
    let ps = xa_air_blk_params(blk);
    let iv = xa_air_blk_insts(blk);
    let k = iv.len();
    let tm = xa_air_blk_term(blk);
    let hnm = xa_air_blk_name(blk).to_string();
    let pr = preds_m.get(b);
    if (!((b > 0) &&
        (!(al_truthy(&(xa_air_v_has_attr_p(at, "handler"))))) &&
        (!it.contains_key(hnm)) &&
        pairp(ps) &&
        pairp(pr) &&
        pairp(tail(pr)) &&
        (k >= 1) &&
        (k <= 8) &&
        al_truthy(&(xa_air_r19sb_pure_pre_p(iv, 0, al_wrap((k - 1))))) &&
        (!tm.is_none()) &&
        (xa_air_term_op(tm).to_string() == "br") &&
        xa_air_term_attrs(tm).is_none() &&
        (xa_list_len(xa_air_term_args(tm)) == 3))) {
        None
    } else {
        let ins = al_vec_ref(iv, al_wrap((k - 1)));
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let ds = xa_air_inst_dsts(ins);
        let tas = xa_air_term_args(tm);
        let c_op = nth(0, tas);
        let t_ref = nth(1, tas);
        let f_ref = nth(2, tas);
        if (!((op == "l.ult") &&
            (xa_list_len(as_) == 2) &&
            pairp(ds) &&
            tail(ds).is_none() &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_))))) &&
            (xa_air_v_op_arg1(nth(1, as_)) > 0) &&
            al_eq(xa_air_v_op_tag(c_op), sym("var")) &&
            (xa_air_v_op_arg1(c_op) == xa_air_v_dst_name(head(ds))) &&
            al_eq(xa_air_v_op_tag(f_ref), sym("blk-ref")))) {
            None
        } else {
            let xnm = xa_air_v_op_arg1(nth(0, as_));
            let xp = xa_air_r19sb_find_xp(ps, xnm, def_m, 0);
            if xp.is_none() {
                None
            } else {
                let pidx = head(xp);
                let vb_p = tail(xp);
                let n = xa_air_v_op_arg1(nth(1, as_));
                let ar = xa_air_r19sb_all_preds(pr, blks, hnm, pidx, vb_p, n, def_m, 0, None, None, None);
                let ebid = if ((!ar.is_none()) && al_eq(xa_air_v_op_tag(nth(1, ar)), sym("blk-ref"))) {
                    bi.get((xa_air_v_op_arg1(nth(1, ar))).to_string())
                } else {
                    None
                };
                if (ar.is_none() ||
                    ebid.is_none() ||
                    (!(al_truthy(&(xa_air_r19sb_ps_safe_p(ps, 0, pidx, vb_p))))) ||
                    (!(al_truthy(&(xa_air_r19sb_no_gdom_p(nth(2, ar), b, ebid, idom, nb))))) ||
                    (!(al_truthy(&(xa_air_r19sb_maybes_ok_p(nth(3, ar), nth(0, ar), nn_m, idom, nb))))) ||
                    (!(al_truthy(&(xa_air_r19sb_ops_sdom_p(xa_air_v_op_arg2(nth(1, ar)), b, vt, idom, nb)))))) {
                    None
                } else {
                    let sv = nth(0, ar);
                    let eref = nth(1, ar);
                    let gs = nth(2, ar);
                    let cs_bnm = concat("_r19sb_chk_", seq.to_string());
                    let cs_vnm = concat("_r19sb_eq_", seq.to_string());
                    if (vt.contains_key(cs_vnm) || bi.contains_key(cs_bnm)) {
                        None
                    } else {
                        let cs_blk = xa_air_mk_blk(
                            -1,
                            cs_bnm,
                            None,
                            vec![
                                xa_air_mk_inst(
                                    vec![vec![cs_vnm, "b1"]],
                                    "l.eq",
                                    vec![vec![sym("var"), xnm], vec![sym("imm-i"), sv]],
                                    None,
                                    xa_air_inst_src(ins),
                                    None
                                )
                            ],
                            xa_air_mk_term("br", vec![vec![sym("var"), cs_vnm], eref, f_ref], xa_air_term_src(tm), None),
                            vec!["cold"]
                        );
                        let nh_blk = xa_air_mk_blk(
                            b,
                            hnm,
                            ps,
                            iv,
                            xa_air_mk_term(
                                "br",
                                vec![c_op, t_ref, vec![sym("blk-ref"), cs_bnm, None]],
                                xa_air_term_src(tm),
                                None
                            ),
                            at
                        );
                        let ed0 = xa_air_r19sb_apply_guards(gs, blks, map_put(HashMap::new(), b, nh_blk));
                        cons(ed0, cs_blk)
                    }
                }
            }
        }
    }
}

// local
fn xa_air_r19sb_pure_pre_p(iv: Vec<Val>, i: i64, n: i64) -> bool {
    if (i >= n) {
        true
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let ds = xa_air_inst_dsts(ins);
        if (pairp(ds) &&
            tail(ds).is_none() &&
            xa_air_inst_facts(ins).is_none() &&
            ((op == "l.add") ||
                (op == "l.sub") ||
                (op == "l.shl") ||
                (op == "l.sar") ||
                (op == "l.shr") ||
                (op == "l.and") ||
                (op == "l.or") ||
                (op == "l.xor") ||
                (op == "l.val.bits") ||
                (op == "l.fix.word") ||
                (op == "h.const"))) {
            xa_air_r19sb_pure_pre_p(iv, al_wrap((i + 1)), n)
        } else {
            None
        }
    }
}

/// Sound return-fact coverage for leaf-loop inlining: if `cfn` is proven header-safe / non-resizing (`allow-fbip-p = t`)
/// and a `ret` returns param 0 (`p0nm`), its inlined result IS caller's `arg0` with unmodified `(kind K)` & `(len-is N)`!
// local
fn xa_air_r19ll_lk_facts(fs: Val, acc: Val) -> Val {
    if fs.is_none() {
        acc
    } else {
        let f = head(fs);
        xa_air_r19ll_lk_facts(tail(fs), if (pairp(f) && ((head(f).to_string() == "kind") || (head(f).to_string() == "len-is"))) {
            cons(f, acc)
        } else {
            acc
        })
    }
}

// local
fn xa_air_r19ll_rets_loop(cblks: Vec<Val>, b: i64, nb: i64, cvaltbl: Val, p0nm: String, a0_lk: Val, need_facts: Val) -> bool {
    if (b >= nb) {
        true
    } else {
        let tm = xa_air_blk_term(al_vec_ref(cblks, b));
        if ((!tm.is_none()) && (xa_air_opt_licm_opstr(xa_air_term_op(tm)) == "ret")) {
            let rv = head(xa_air_term_args(tm));
            let hf0 = xa_air_opt_ll_arg_facts(rv, cvaltbl, cblks);
            let hf = if (pairp(a0_lk) && al_eq(xa_air_v_op_tag(rv), sym("var")) && (xa_air_v_op_arg1(rv) == p0nm)) {
                xa_append_fast(a0_lk, hf0)
            } else {
                hf0
            };
            if al_truthy(&(xa_air_opt_ll_facts_cover_p(need_facts, hf))) {
                xa_air_r19ll_rets_loop(cblks, al_wrap((b + 1)), nb, cvaltbl, p0nm, a0_lk, need_facts)
            } else {
                None
            }
        } else {
            xa_air_r19ll_rets_loop(cblks, al_wrap((b + 1)), nb, cvaltbl, p0nm, a0_lk, need_facts)
        }
    }
}

/// True when every incoming edge to callee block 0 passes param 0 (`p0nm`) unchanged.
// local
fn xa_air_r19ll_p0_edges_self_p(eds: Val, p0nm: String) -> bool {
    if eds.is_none() {
        true
    } else {
        let op = tail(head(eds));
        if (al_eq(xa_air_v_op_tag(op), sym("var")) && (xa_air_v_op_arg1(op) == p0nm)) {
            xa_air_r19ll_p0_edges_self_p(tail(eds), p0nm)
        } else {
            None
        }
    }
}

pub fn xa_air_r19ll_rets_cover_p(cfn: Val, cblks: Vec<Val>, cargs: Val, caller_vt: Val, caller_blks: Val, need_facts: Val) -> bool {
    if need_facts.is_none() {
        true
    } else {
        let cnb = cblks.len();
        let cps = xa_air_fn_params(cfn);
        let p0nm = (if pairp(cps) { xa_air_v_param_name(head(cps)) } else { "" });
        let a0_lk = if (pairp(cargs) &&
                (p0nm.len() > 0) &&
                al_truthy(&(xa_air_r19ll_p0_edges_self_p(xa_air_uiv_in_edges(cblks, 0, cnb, xa_air_blk_name(cblks[0]).to_string(), 0, None), p0nm))) &&
                al_truthy(&(xa_air_r18lp_hdr_safe_p_ex(cfn, cblks, cnb, HashMap::new(), true)))) {
            xa_air_r19ll_lk_facts(xa_air_opt_ll_arg_facts(head(cargs), caller_vt, caller_blks), None)
        } else {
            None
        };
        xa_air_r19ll_rets_loop(cblks, 0, cnb, xa_air_fn_valtbl(cfn), p0nm, a0_lk, need_facts)
    }
}

/// True when no block reachable from `tbid` (without passing through `bid`) references any param name in `bp-m`.
// local
fn xa_air_r19sb_tbid_no_bps_p(tbid: i64, bid: i64, blks: Vec<Val>, bi: Val, bp_m: Val) -> bool {
    xa_air_r19sb_bfs_nobp(vec![tbid], bid, blks, bi, bp_m, HashMap::new())
}

// local
fn xa_air_r19sb_bfs_nobp(wl: Val, bid: i64, blks: Vec<Val>, bi: Val, bp_m: Val, seen: Val) -> bool {
    if wl.is_none() {
        true
    } else {
        let cur = head(wl);
        if ((cur == bid) || seen.contains_key(cur)) {
            xa_air_r19sb_bfs_nobp(tail(wl), bid, blks, bi, bp_m, seen)
        } else {
            let blk = al_vec_ref(blks, cur);
            let iv = xa_air_blk_insts(blk);
            let tm = xa_air_blk_term(blk);
            if (al_truthy(&(xa_air_r19ve_iv_no_forb_p(iv, 0, iv.len(), bp_m))) &&
                (tm.is_none() || al_truthy(&(xa_air_r19ve_ops_no_forb_p(xa_air_term_args(tm), bp_m))))) {
                xa_air_r19sb_bfs_nobp((if tm.is_none() { tail(wl) } else { xa_air_r3db_targs(xa_air_term_args(tm), bi, tail(wl)) }), bid, blks, bi, bp_m, map_put(seen, cur, true))
            } else {
                None
            }
        }
    }
}

/// Build `bps[i] -> bargs[i]` substitution map when lengths match, else nil.
// local
fn xa_air_r19sb_bp_sm(bps: Val, bargs: Val, sm: Val) -> Val {
    if (bps.is_none() && bargs.is_none()) {
        sm
    } else if (bps.is_none() || bargs.is_none()) {
        None
    } else {
        xa_air_r19sb_bp_sm(tail(bps), tail(bargs), map_put(sm, xa_air_v_param_name(head(bps)), head(bargs)))
    }
}

/// Header-first sentinel-fused BCE: `H` checks `(l.eq x (i S)) -> br c E (B bargs...)` (or `l.ne -> B E`),
/// and `B` (0 or more params, pure ALU prefix + last inst `(l.ult x (i N))`) checks `(l.ult x (i N)) -> br u Body Slow`
/// with `N > 0 && (S < 0 || S >= N)`.
/// - If `B` has 0 params and 1 pred (`H`): moves `B`'s prefix + `l.ult` into `H`, moves `l.eq` into cold `B`.
/// - Otherwise (`bk == 1`, `B` does NOT dominate `Body` when `B` has params so `Body` cannot directly reference
///   `B`'s params!): clones `l.ult` into `H` -> `br cu Body[bps->bargs] CheckSent`, where cold `CheckSent` does
///   `(l.eq x (i S)) -> br c E (B bargs...)` (preserving `B` & `Slow` dominance 100%!).
// local
fn xa_air_r19sb_try_hfirst(b: i64, blks: Vec<Val>, nb: i64, preds_m: Val, vt: Val, bi: Val, uc_m: Val, idom: Val, it: Val, seq: i64) -> Val {
    let blk = al_vec_ref(blks, b);
    let at = xa_air_blk_attrs(blk);
    let iv = xa_air_blk_insts(blk);
    let k = iv.len();
    let tm = xa_air_blk_term(blk);
    let hnm = xa_air_blk_name(blk).to_string();
    if (!(al_truthy(&(xa_air_v_has_attr_p(at, "loop-header"))) &&
        (!(al_truthy(&(xa_air_v_has_attr_p(at, "handler"))))) &&
        (!it.contains_key(hnm)) &&
        (k >= 1) &&
        (!tm.is_none()) &&
        (xa_air_term_op(tm).to_string() == "br") &&
        xa_air_term_attrs(tm).is_none() &&
        (xa_list_len(xa_air_term_args(tm)) == 3))) {
        None
    } else {
        let ci = al_vec_ref(iv, al_wrap((k - 1)));
        let cds = xa_air_inst_dsts(ci);
        let cm = xa_air_r19sb_match_cmp(ci);
        let tas = xa_air_term_args(tm);
        let cdnm = (if (pairp(cds) && tail(cds).is_none()) { xa_air_v_dst_name(head(cds)) } else { "" });
        if (!((!cm.is_none()) &&
            (cdnm.len() > 0) &&
            (uc_m.get(cdnm) == 1) &&
            al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, tas)) == cdnm))) {
            None
        } else {
            let is_ne = nth(0, cm);
            let xnm = nth(1, cm);
            let sv = nth(2, cm);
            let eref = (if al_truthy(&(is_ne)) { nth(2, tas) } else { nth(1, tas) });
            let bref = (if al_truthy(&(is_ne)) { nth(1, tas) } else { nth(2, tas) });
            let bnm = if al_eq(xa_air_v_op_tag(bref), sym("blk-ref")) {
                xa_air_v_op_arg1(bref).to_string()
            } else {
                ""
            };
            let bargs = (if al_eq(xa_air_v_op_tag(bref), sym("blk-ref")) { xa_air_v_op_arg2(bref) } else { None });
            let bid = (if (bnm.len() > 0) { bi.get(bnm) } else { None });
            if (bid.is_none() ||
                (bid == b) ||
                it.contains_key(bnm) ||
                (al_eq(xa_air_v_op_tag(eref), sym("blk-ref")) && (xa_air_v_op_arg1(eref).to_string() == bnm))) {
                None
            } else {
                let bblk = al_vec_ref(blks, bid);
                let bat = xa_air_blk_attrs(bblk);
                let bps = xa_air_blk_params(bblk);
                let biv = xa_air_blk_insts(bblk);
                let bk = biv.len();
                let btm = xa_air_blk_term(bblk);
                let one_pred = (
                    bps.is_none() &&
                    (
                        (xa_list_len(preds_m.get(bid)) == 1) &&
                        (!(al_truthy(&(xa_air_v_has_attr_p(bat, "loop-header")))))
                    )
                );
                let bp_sm = (if bps.is_none() { HashMap::new() } else { xa_air_r19sb_bp_sm(bps, bargs, HashMap::new()) });
                if (!((!bp_sm.is_none()) &&
                    (!(al_truthy(&(xa_air_v_has_attr_p(bat, "handler"))))) &&
                    (bk >= 1) &&
                    (bk <= 8) &&
                    (al_truthy(&(one_pred)) || (bk == 1)) &&
                    al_truthy(&(xa_air_r19sb_pure_pre_p(biv, 0, al_wrap((bk - 1))))) &&
                    (!btm.is_none()) &&
                    (xa_air_term_op(btm).to_string() == "br") &&
                    xa_air_term_attrs(btm).is_none() &&
                    (xa_list_len(xa_air_term_args(btm)) == 3))) {
                    None
                } else {
                    let ui = al_vec_ref(biv, al_wrap((bk - 1)));
                    let uas = xa_air_inst_args(ui);
                    let uds = xa_air_inst_dsts(ui);
                    let btas = xa_air_term_args(btm);
                    let tref0 = nth(1, btas);
                    let tbid = if al_eq(xa_air_v_op_tag(tref0), sym("blk-ref")) {
                        bi.get(xa_air_v_op_arg1(tref0).to_string())
                    } else {
                        None
                    };
                    let udnm = (if (pairp(uds) && tail(uds).is_none()) { xa_air_v_dst_name(head(uds)) } else { "" });
                    if (!((xa_air_inst_op(ui).to_string() == "l.ult") &&
                        (xa_list_len(uas) == 2) &&
                        (udnm.len() > 0) &&
                        (uc_m.get(udnm) == 1) &&
                        al_eq(xa_air_v_op_tag(nth(0, uas)), sym("var")) &&
                        (xa_air_v_op_arg1(nth(0, uas)) == xnm) &&
                        al_eq(xa_air_v_op_tag(nth(1, uas)), sym("imm-i")) &&
                        al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, uas))))) &&
                        al_truthy(&(xa_air_r19sb_u64_ge_p(sv, xa_air_v_op_arg1(nth(1, uas))))) &&
                        al_eq(xa_air_v_op_tag(nth(0, btas)), sym("var")) &&
                        (xa_air_v_op_arg1(nth(0, btas)) == udnm) &&
                        (!tbid.is_none()) &&
                        (!(tbid == bid)) &&
                        (bps.is_none() ||
                            ((!((xa_air_r18al_pnames(bps, HashMap::new())).contains_key(xnm))) &&
                                ((!(al_truthy(&(xa_air_r1_dom_p(bid, tbid, idom, nb))))) ||
                                    al_truthy(&(xa_air_r19sb_tbid_no_bps_p(tbid, bid, blks, bi, xa_air_r18al_pnames(bps, HashMap::new()))))))))) {
                        None
                    } else if al_truthy(&(one_pred)) {
                        let hiv_pre = xa_air_opt_ll_vec_slice(iv, 0, al_wrap((k - 1)), None);
                        let nh_iv = xa_air_opt_licm_vec_append(hiv_pre, 0, hiv_pre.len(), xa_air_vec_to_list(biv, 0, bk, None), None);
                        let nh_blk = xa_air_mk_blk(
                            b,
                            hnm,
                            xa_air_blk_params(blk),
                            nh_iv,
                            xa_air_mk_term(
                                "br",
                                vec![nth(0, btas), tref0, vec![sym("blk-ref"), bnm, None]],
                                xa_air_term_src(tm),
                                None
                            ),
                            at
                        );
                        let nb_at = (if al_truthy(&(xa_air_v_has_attr_p(bat, "cold"))) { bat } else { cons("cold", bat) });
                        let nb_blk = xa_air_mk_blk(
                            bid,
                            bnm,
                            None,
                            vec![ci],
                            xa_air_mk_term(
                                "br",
                                vec![
                                    nth(0, tas),
                                    (if al_truthy(&(is_ne)) { nth(2, btas) } else { eref }),
                                    (if al_truthy(&(is_ne)) { eref } else { nth(2, btas) })
                                ],
                                xa_air_term_src(btm),
                                None
                            ),
                            nb_at
                        );
                        cons(map_put(map_put(HashMap::new(), b, nh_blk), bid, nb_blk), None)
                    } else {
                        let cs_bnm = concat("_r19sb_hf_", seq.to_string());
                        let cu_vnm = concat("_r19sb_hu_", seq.to_string());
                        let tref1 = if bps.is_none() {
                            tref0
                        } else {
                            vec![
                                sym("blk-ref"),
                                xa_air_v_op_arg1(tref0),
                                xa_air_opt_subst_ops(xa_air_v_op_arg2(tref0), bp_sm, None)
                            ]
                        };
                        let f_tgt = (if bps.is_none() { nth(2, btas) } else { bref });
                        if (vt.contains_key(cu_vnm) || bi.contains_key(cs_bnm)) {
                            None
                        } else {
                            let nui = xa_air_mk_inst(vec![vec![cu_vnm, "b1"]], "l.ult", uas, None, xa_air_inst_src(ui), None);
                            let hiv_pre = xa_air_opt_ll_vec_slice(iv, 0, al_wrap((k - 1)), None);
                            let nh_iv = xa_air_opt_licm_vec_append(hiv_pre, 0, hiv_pre.len(), vec![nui], None);
                            let nh_blk = xa_air_mk_blk(
                                b,
                                hnm,
                                xa_air_blk_params(blk),
                                nh_iv,
                                xa_air_mk_term(
                                    "br",
                                    vec![vec![sym("var"), cu_vnm], tref1, vec![sym("blk-ref"), cs_bnm, None]],
                                    xa_air_term_src(tm),
                                    None
                                ),
                                at
                            );
                            let cs_blk = xa_air_mk_blk(
                                -1,
                                cs_bnm,
                                None,
                                vec![ci],
                                xa_air_mk_term(
                                    "br",
                                    vec![
                                        nth(0, tas),
                                        (if al_truthy(&(is_ne)) { f_tgt } else { eref }),
                                        (if al_truthy(&(is_ne)) { eref } else { f_tgt })
                                    ],
                                    xa_air_term_src(btm),
                                    None
                                ),
                                vec!["cold"]
                            );
                            cons(map_put(HashMap::new(), b, nh_blk), cs_blk)
                        }
                    }
                }
            }
        }
    }
}

// local
fn xa_air_vec_to_list(v: Vec<Val>, i: i64, n: i64, acc: Val) -> Val {
    if (i >= n) {
        reverse(acc)
    } else {
        xa_air_vec_to_list(v, al_wrap((i + 1)), n, cons(al_vec_ref(v, i), acc))
    }
}

// local
fn xa_air_r19sb_scan(blks: Vec<Val>, b: i64, nb: i64, preds_m: Val, vt: Val, bi: Val, uc_m: Val, def_m: Val, nn_m: Val, idom: Val, it: Val, seq: i64) -> Val {
    if (b >= nb) {
        None
    } else {
        let h0 = xa_air_r19sb_try_hfirst(b, blks, nb, preds_m, vt, bi, uc_m, idom, it, seq);
        let hit = if (!h0.is_none()) {
            h0
        } else {
            xa_air_r19sb_try_hdr(b, blks, nb, preds_m, vt, bi, def_m, nn_m, idom, it, seq)
        };
        if (!hit.is_none()) {
            hit
        } else {
            xa_air_r19sb_scan(blks, al_wrap((b + 1)), nb, preds_m, vt, bi, uc_m, def_m, nn_m, idom, it, al_wrap((seq + 1)))
        }
    }
}

// local
fn xa_air_r19sb_rounds(fn_: Val, rem: i64) -> Val {
    if (rem <= 0) {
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
            let nn0 = xa_air_r17sf_scan_nn(
                blks,
                0,
                nb,
                bi,
                preds_m,
                def_m,
                xa_air_r17sf_param_nn(xa_air_fn_params(fn_), HashMap::new())
            );
            let nn_m = xa_air_r17sf_scan_nn_joins(blks, 0, nb, bi, preds_m, def_m, idom, nn0);
            let it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, HashMap::new());
            let hit = xa_air_r19sb_scan(blks, 0, nb, preds_m, vt, bi, uc_m, def_m, nn_m, idom, it, 0);
            if hit.is_none() {
                fn_
            } else {
                let bv1 = xa_air_r2_apply_edits(blks, 0, nb, head(hit), None);
                let bv2 = if tail(hit).is_none() {
                    bv1
                } else {
                    xa_air_opt_licm_vec_append(bv1, 0, bv1.len(), vec![tail(hit)], None)
                };
                let nf = xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn_, bv2));
                if al_truthy(&(xa_air_opt_loop_fn_ok_p(nf))) {
                    xa_air_r19sb_rounds(nf, al_wrap((rem - 1)))
                } else {
                    fn_
                }
            }
        }
    }
}

pub fn xa_air_opt_r19_sentinel_bce_fn(fn_: Val) -> Val {
    if ((!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) ||
        al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(fn_), "opt-size"))) ||
        al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(fn_), "wproof-body")))) {
        fn_
    } else {
        xa_air_r19sb_rounds(fn_, 4)
    }
}

// local
fn xa_air_r19ve_seed_op_p(op: String) -> bool {
    (
        (op == "l.sar") ||
        (
            (op == "l.shl") ||
            (
                (op == "l.add") ||
                (
                    (op == "l.sub") ||
                    (
                        (op == "l.mul") ||
                        (
                            (op == "l.cvt.f64.i64") ||
                            (
                                (op == "l.fadd") ||
                                (
                                    (op == "l.fsub") ||
                                    (
                                        (op == "l.fmul") ||
                                        ((op == "l.fdiv") || ((op == "l.bitcast") || ((op == "h.const") || (op == "l.val.bits"))))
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
fn xa_air_r19ve_in_op_p(op: String) -> bool {
    ((op == "l.fadd") || ((op == "l.fsub") || ((op == "l.fmul") || (op == "l.bitcast"))))
}

// local
fn xa_air_r19ve_post_op_p(op: String) -> bool {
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
                            (op == "l.shl") ||
                            (
                                (op == "l.sar") ||
                                (
                                    (op == "l.shr") ||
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
                                                                ((op == "l.gt") || ((op == "l.ge") || ((op == "l.select") || (op == "h.const"))))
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
fn xa_air_r19ve_iv_ok_p(iv: Vec<Val>, i: i64, n: i64, kind: Val) -> bool {
    if (i >= n) {
        true
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let ds = xa_air_inst_dsts(ins);
        if (pairp(ds) &&
            tail(ds).is_none() &&
            al_truthy(&((if al_eq(kind, sym("seed")) { xa_air_r19ve_seed_op_p(op) } else { (if al_eq(kind, sym("in")) { if al_truthy(&(xa_air_r19ve_in_op_p(op))) {
                (xa_air_v_dst_type(head(ds)).to_string() == "f64")
            } else {
                None
            } } else { xa_air_r19ve_post_op_p(op) }) })))) {
            xa_air_r19ve_iv_ok_p(iv, al_wrap((i + 1)), n, kind)
        } else {
            None
        }
    }
}

// local
fn xa_air_r19ve_blk_defset(blk: Val, m: Val) -> Val {
    let m1 = xa_air_r18al_pnames(xa_air_blk_params(blk), m);
    let iv = xa_air_blk_insts(blk);
    xa_air_r19ve_iv_defset(iv, 0, iv.len(), m1)
}

// local
fn xa_air_r19ve_iv_defset(iv: Vec<Val>, i: i64, n: i64, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        let ds = xa_air_inst_dsts(al_vec_ref(iv, i));
        xa_air_r19ve_iv_defset(iv, al_wrap((i + 1)), n, (if pairp(ds) { map_put(m, xa_air_v_dst_name(head(ds)), true) } else { m }))
    }
}

/// Match constant-exit block (`lim_exit` or `esc_exit`): returns `(const-inst . arg-op)` or nil.
// local
fn xa_air_r19ve_const_exit(blk: Val, post_nm: String) -> Val {
    let iv = xa_air_blk_insts(blk);
    let k = iv.len();
    let tm = xa_air_blk_term(blk);
    let tas = (if tm.is_none() { None } else { xa_air_term_args(tm) });
    if (!(xa_air_blk_params(blk).is_none() &&
        (!tm.is_none()) &&
        (xa_air_term_op(tm).to_string() == "jump") &&
        xa_air_term_attrs(tm).is_none() &&
        (xa_list_len(tas) == 1) &&
        al_eq(xa_air_v_op_tag(head(tas)), sym("blk-ref")) &&
        (xa_air_v_op_arg1(head(tas)).to_string() == post_nm) &&
        (xa_list_len(xa_air_v_op_arg2(head(tas))) == 1))) {
        None
    } else {
        let rv = head(xa_air_v_op_arg2(head(tas)));
        if ((k == 0) && al_eq(xa_air_v_op_tag(rv), sym("imm-i"))) {
            cons(None, rv)
        } else if ((k == 1) &&
            (xa_air_inst_op(iv[0]).to_string() == "h.const") &&
            al_eq(xa_air_v_op_tag(rv), sym("var")) &&
            (xa_air_v_dst_name(head(xa_air_inst_dsts(iv[0]))) == xa_air_v_op_arg1(rv))) {
            cons(iv[0], rv)
        } else {
            None
        }
    }
}

/// Find `iv_idx` (the single `i64` param in `h_in`, with all other params `f64`) -> `iv_idx` or `-1`.
// local
fn xa_air_r19ve_hin_iv_idx(ps: Val, j: i64, iv_i: i64) -> i64 {
    if ps.is_none() {
        iv_i
    } else {
        let ty = xa_air_v_param_type(head(ps)).to_string();
        if (ty == "f64") {
            xa_air_r19ve_hin_iv_idx(tail(ps), al_wrap((j + 1)), iv_i)
        } else if ((ty == "i64") && (iv_i < 0)) {
            xa_air_r19ve_hin_iv_idx(tail(ps), al_wrap((j + 1)), j)
        } else {
            -1
        }
    }
}

/// Collect post-body DAG block indices starting from `wl` (stopping at `h_out`), verifying acyclicity and purity.
// local
fn xa_air_r19ve_post_dag(wl: Val, blks: Vec<Val>, bi: Val, h_out: i64, forb_m: Val, seen: Val, ord: Val) -> Val {
    if wl.is_none() {
        reverse(ord)
    } else {
        let b = head(wl);
        if (b == h_out) {
            xa_air_r19ve_post_dag(tail(wl), blks, bi, h_out, forb_m, seen, ord)
        } else if forb_m.contains_key(b) {
            None
        } else if seen.contains_key(b) {
            xa_air_r19ve_post_dag(tail(wl), blks, bi, h_out, forb_m, seen, ord)
        } else if (xa_list_len(ord) >= 16) {
            None
        } else {
            let blk = al_vec_ref(blks, b);
            let at = xa_air_blk_attrs(blk);
            let iv = xa_air_blk_insts(blk);
            let tm = xa_air_blk_term(blk);
            let top = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
            if (al_truthy(&(xa_air_v_has_attr_p(at, "loop-header"))) ||
                al_truthy(&(xa_air_v_has_attr_p(at, "handler"))) ||
                (!(al_truthy(&(xa_air_r19ve_iv_ok_p(iv, 0, iv.len(), sym("post")))))) ||
                (!((top == "jump") || (top == "br"))) ||
                (!xa_air_term_attrs(tm).is_none())) {
                None
            } else {
                let nxt = xa_air_r3db_targs(xa_air_term_args(tm), bi, tail(wl));
                xa_air_r19ve_post_dag(nxt, blks, bi, h_out, forb_m, map_put(seen, b, true), cons(b, ord))
            }
        }
    }
}

/// Verify post-body DAG has no internal cycles (3-color DFS on small <=16-node DAG) and no extra block params.
// local
fn xa_air_r19ve_post_acyc_p(p_blks: Val, blks: Vec<Val>, bi: Val, h_out: i64, post_b: i64) -> bool {
    xa_air_r19ve_post_acyc_l(p_blks, blks, bi, h_out, post_b, HashMap::new())
}

// local
fn xa_air_r19ve_post_acyc_l(rem: Val, blks: Vec<Val>, bi: Val, h_out: i64, post_b: i64, st: Val) -> bool {
    if rem.is_none() {
        true
    } else {
        let b = head(rem);
        if ((!(b == post_b)) && pairp(xa_air_blk_params(al_vec_ref(blks, b)))) {
            None
        } else {
            let s1 = xa_air_r19ve_dfs(b, blks, bi, h_out, st);
            if s1.is_none() {
                None
            } else {
                xa_air_r19ve_post_acyc_l(tail(rem), blks, bi, h_out, post_b, s1)
            }
        }
    }
}

// local
fn xa_air_r19ve_dfs(b: i64, blks: Vec<Val>, bi: Val, h_out: i64, st: Val) -> Val {
    if (b == h_out) {
        st
    } else if al_eq(st.get(b), sym("done")) {
        st
    } else if al_eq(st.get(b), sym("gray")) {
        None
    } else {
        let tm = xa_air_blk_term(al_vec_ref(blks, b));
        let ts = xa_air_r3db_targs(xa_air_term_args(tm), bi, None);
        let s1 = xa_air_r19ve_dfs_list(ts, blks, bi, h_out, map_put(st, b, sym("gray")));
        if s1.is_none() {
            None
        } else {
            map_put(s1, b, sym("done"))
        }
    }
}

// local
fn xa_air_r19ve_dfs_list(ts: Val, blks: Vec<Val>, bi: Val, h_out: i64, st: Val) -> Val {
    if ts.is_none() {
        st
    } else {
        let s1 = xa_air_r19ve_dfs(head(ts), blks, bi, h_out, st);
        if s1.is_none() {
            None
        } else {
            xa_air_r19ve_dfs_list(tail(ts), blks, bi, h_out, s1)
        }
    }
}

/// Check whether operand `op` in post-body equals `x_var + step` (or `l.fix.word(x_var + step)` if `x-val-p`).
/// Returns `step > 0`, `0` if outer-invariant, or `-1` if unknown.
// local
fn xa_air_r19ve_next_x_step(op: Val, xnm: String, x_val_p: Val, def_m: Val, inv_m: Val) -> i64 {
    if (!(al_eq(xa_air_v_op_tag(op), sym("var")))) {
        -1
    } else {
        let vn = xa_air_v_op_arg1(op);
        if inv_m.contains_key(vn) {
            0
        } else {
            let ins0 = def_m.get(vn);
            let ins = if (al_truthy(&(x_val_p)) &&
                    (!ins0.is_none()) &&
                    (xa_air_inst_op(ins0).to_string() == "l.fix.word") &&
                    pairp(xa_air_inst_args(ins0)) &&
                    al_eq(xa_air_v_op_tag(head(xa_air_inst_args(ins0))), sym("var"))) {
                def_m.get(xa_air_v_op_arg1(head(xa_air_inst_args(ins0))))
            } else {
                ins0
            };
            if ((!ins.is_none()) &&
                (xa_air_inst_op(ins).to_string() == "l.add") &&
                (xa_list_len(xa_air_inst_args(ins)) == 2)) {
                let a0 = nth(0, xa_air_inst_args(ins));
                let a1 = nth(1, xa_air_inst_args(ins));
                if (al_eq(xa_air_v_op_tag(a0), sym("var")) &&
                    (xa_air_v_op_arg1(a0) == xnm) &&
                    al_eq(xa_air_v_op_tag(a1), sym("imm-i")) &&
                    al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a1)))) &&
                    (xa_air_v_op_arg1(a1) > 0)) {
                    xa_air_v_op_arg1(a1)
                } else if (al_eq(xa_air_v_op_tag(a1), sym("var")) &&
                    (xa_air_v_op_arg1(a1) == xnm) &&
                    al_eq(xa_air_v_op_tag(a0), sym("imm-i")) &&
                    al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a0)))) &&
                    (xa_air_v_op_arg1(a0) > 0)) {
                    xa_air_v_op_arg1(a0)
                } else {
                    -1
                }
            } else {
                -1
            }
        }
    }
}

/// Check all `H_out` jump edges from `p-blks`: return uniform `step > 0` or `-1`.
// local
fn xa_air_r19ve_post_step(p_blks: Val, blks: Vec<Val>, hnm: String, xnm: String, x_val_p: Val, def_m: Val, inv_m: Val, st: i64) -> i64 {
    if p_blks.is_none() {
        st
    } else {
        let blk = al_vec_ref(blks, head(p_blks));
        let tm = xa_air_blk_term(blk);
        let top = xa_air_term_op(tm).to_string();
        let tas = xa_air_term_args(tm);
        if (!(top == "jump")) {
            if al_truthy(&(xa_air_r19ve_br_no_hout_p(tas, hnm))) {
                xa_air_r19ve_post_step(tail(p_blks), blks, hnm, xnm, x_val_p, def_m, inv_m, st)
            } else {
                -1
            }
        } else {
            let ref_ = head(tas);
            if (!(xa_air_v_op_arg1(ref_).to_string() == hnm)) {
                xa_air_r19ve_post_step(tail(p_blks), blks, hnm, xnm, x_val_p, def_m, inv_m, st)
            } else {
                let as_ = xa_air_v_op_arg2(ref_);
                let k = (if pairp(as_) { xa_air_r19ve_next_x_step(head(as_), xnm, x_val_p, def_m, inv_m) } else { -1 });
                if (k < 0) {
                    -1
                } else if (k == 0) {
                    xa_air_r19ve_post_step(tail(p_blks), blks, hnm, xnm, x_val_p, def_m, inv_m, st)
                } else if ((st <= 0) || (st == k)) {
                    xa_air_r19ve_post_step(tail(p_blks), blks, hnm, xnm, x_val_p, def_m, inv_m, k)
                } else {
                    -1
                }
            }
        }
    }
}

// local
fn xa_air_r19ve_br_no_hout_p(tas: Val, hnm: String) -> bool {
    (
        (!((xa_air_v_op_arg1(nth(1, tas))).to_string() == hnm)) &&
        (!((xa_air_v_op_arg1(nth(2, tas))).to_string() == hnm))
    )
}

/// Verify no block in `p-blks` references any variable in `forb-vars` (inner-loop/seed defs).
// local
fn xa_air_r19ve_ops_no_forb_p(ops: Val, forb_vars: Val) -> bool {
    if ops.is_none() {
        true
    } else {
        let a = head(ops);
        let tg = xa_air_v_op_tag(a);
        if al_eq(tg, sym("var")) {
            if forb_vars.contains_key(xa_air_v_op_arg1(a)) {
                None
            } else {
                xa_air_r19ve_ops_no_forb_p(tail(ops), forb_vars)
            }
        } else if al_eq(tg, sym("blk-ref")) {
            xa_air_r19ve_ops_no_forb_p(xa_append_fast(xa_air_v_op_arg2(a), tail(ops)), forb_vars)
        } else if al_eq(tg, sym("sw-arm")) {
            xa_air_r19ve_ops_no_forb_p(cons(nth(2, a), tail(ops)), forb_vars)
        } else {
            xa_air_r19ve_ops_no_forb_p(tail(ops), forb_vars)
        }
    }
}

// local
fn xa_air_r19ve_post_vars_ok_p(p_blks: Val, blks: Vec<Val>, forb_vars: Val) -> bool {
    if p_blks.is_none() {
        true
    } else {
        let blk = al_vec_ref(blks, head(p_blks));
        let iv = xa_air_blk_insts(blk);
        let tm = xa_air_blk_term(blk);
        if (al_truthy(&(xa_air_r19ve_iv_no_forb_p(iv, 0, iv.len(), forb_vars))) &&
            al_truthy(&(xa_air_r19ve_ops_no_forb_p(xa_air_term_args(tm), forb_vars)))) {
            xa_air_r19ve_post_vars_ok_p(tail(p_blks), blks, forb_vars)
        } else {
            None
        }
    }
}

// local
fn xa_air_r19ve_iv_no_forb_p(iv: Vec<Val>, i: i64, n: i64, forb_vars: Val) -> bool {
    if (i >= n) {
        true
    } else if al_truthy(&(xa_air_r19ve_ops_no_forb_p(xa_air_inst_args(al_vec_ref(iv, i)), forb_vars))) {
        xa_air_r19ve_iv_no_forb_p(iv, al_wrap((i + 1)), n, forb_vars)
    } else {
        None
    }
}

/// Verify `seed-b` insts depend only on `inv-m` + `xnm` + `seed-b`-local defs; collect x-tainted set.
// local
fn xa_air_r19ve_seed_taint(iv: Vec<Val>, i: i64, n: i64, xnm: String, inv_m: Val, loc_m: Val, tnt_m: Val) -> Val {
    if (i >= n) {
        tnt_m
    } else {
        let ins = al_vec_ref(iv, i);
        let as_ = xa_air_inst_args(ins);
        let dnm = xa_air_v_dst_name(head(xa_air_inst_dsts(ins)));
        if (!(al_truthy(&(xa_air_r19ve_ops_in_p(as_, inv_m, loc_m, xnm))))) {
            None
        } else {
            let tnt = xa_air_r19ve_ops_tnt_p(as_, xnm, tnt_m);
            xa_air_r19ve_seed_taint(iv, al_wrap((i + 1)), n, xnm, inv_m, map_put(loc_m, dnm, true), (if al_truthy(&(tnt)) { map_put(tnt_m, dnm, true) } else { tnt_m }))
        }
    }
}

// local
fn xa_air_r19ve_ops_in_p(ops: Val, inv_m: Val, loc_m: Val, xnm: String) -> bool {
    if ops.is_none() {
        true
    } else {
        let a = head(ops);
        if ((!(al_eq(xa_air_v_op_tag(a), sym("var")))) ||
            al_truthy(&({
                let vn = xa_air_v_op_arg1(a);
                ((vn == xnm) || (inv_m.contains_key(vn) || loc_m.contains_key(vn)))
            }))) {
            xa_air_r19ve_ops_in_p(tail(ops), inv_m, loc_m, xnm)
        } else {
            None
        }
    }
}

// local
fn xa_air_r19ve_ops_tnt_p(ops: Val, xnm: String, tnt_m: Val) -> bool {
    if ops.is_none() {
        None
    } else {
        let a = head(ops);
        if (al_eq(xa_air_v_op_tag(a), sym("var")) &&
            al_truthy(&({
                let vn = xa_air_v_op_arg1(a);
                ((vn == xnm) || tnt_m.contains_key(vn))
            }))) {
            true
        } else {
            xa_air_r19ve_ops_tnt_p(tail(ops), xnm, tnt_m)
        }
    }
}

/// Collect ALL external `f64` vars referenced by `in-body` & `h-in` init args: `(seed-var . inv-f64-list)` or nil.
// local
fn xa_air_r19ve_in_ext_ops(ops: Val, loc_m: Val, tnt_m: Val, vt: Val, sd_v: Val, inv_acc: Val) -> Val {
    if ops.is_none() {
        cons(sd_v, inv_acc)
    } else {
        let a = head(ops);
        if (!(al_eq(xa_air_v_op_tag(a), sym("var")))) {
            xa_air_r19ve_in_ext_ops(tail(ops), loc_m, tnt_m, vt, sd_v, inv_acc)
        } else {
            let vn = xa_air_v_op_arg1(a);
            if loc_m.contains_key(vn) {
                xa_air_r19ve_in_ext_ops(tail(ops), loc_m, tnt_m, vt, sd_v, inv_acc)
            } else if (!((xa_air_v_op_type(a, vt)).to_string() == "f64")) {
                None
            } else if tnt_m.contains_key(vn) {
                if (sd_v.is_none() || (sd_v == vn)) {
                    xa_air_r19ve_in_ext_ops(tail(ops), loc_m, tnt_m, vt, vn, inv_acc)
                } else {
                    None
                }
            } else {
                xa_air_r19ve_in_ext_ops(tail(ops), loc_m, tnt_m, vt, sd_v, (if al_truthy(&(xa_air_r19ve_mem_str_p(vn, inv_acc))) { inv_acc } else { cons(vn, inv_acc) }))
            }
        }
    }
}

// local
fn xa_air_r19ve_mem_str_p(s: String, xs: Val) -> bool {
    if xs.is_none() {
        None
    } else if (head(xs) == s) {
        true
    } else {
        xa_air_r19ve_mem_str_p(s, tail(xs))
    }
}

// local
fn xa_air_r19ve_in_ext_iv(iv: Vec<Val>, i: i64, n: i64, loc_m: Val, tnt_m: Val, vt: Val, sd_v: Val, inv_acc: Val) -> Val {
    if (i >= n) {
        cons(sd_v, inv_acc)
    } else {
        let ins = al_vec_ref(iv, i);
        let dnm = xa_air_v_dst_name(head(xa_air_inst_dsts(ins)));
        let r = xa_air_r19ve_in_ext_ops(xa_air_inst_args(ins), loc_m, tnt_m, vt, sd_v, inv_acc);
        if r.is_none() {
            None
        } else {
            xa_air_r19ve_in_ext_iv(iv, al_wrap((i + 1)), n, map_put(loc_m, dnm, true), tnt_m, vt, head(r), tail(r))
        }
    }
}

/// Rename & clone `seed-b` x-tainted insts for lane `j`.
// local
fn xa_air_r19ve_clone_seed(iv: Vec<Val>, i: i64, n: i64, sfx: String, tnt_m: Val, sm: Val, acc: Val) -> Val {
    if (i >= n) {
        cons(reverse(acc), sm)
    } else {
        let ins = al_vec_ref(iv, i);
        let d0 = head(xa_air_inst_dsts(ins));
        let dnm = xa_air_v_dst_name(d0);
        if (!tnt_m.contains_key(dnm)) {
            xa_air_r19ve_clone_seed(iv, al_wrap((i + 1)), n, sfx, tnt_m, sm, acc)
        } else {
            let nnm = concat("_r19s", sfx, "_", dnm);
            let nas = xa_air_opt_subst_ops(xa_air_inst_args(ins), sm, None);
            let ni = xa_air_mk_inst(
                vec![vec![nnm, xa_air_v_dst_type(d0)]],
                xa_air_inst_op(ins),
                nas,
                None,
                xa_air_inst_src(ins),
                None
            );
            xa_air_r19ve_clone_seed(iv, al_wrap((i + 1)), n, sfx, tnt_m, map_put(sm, dnm, vec![sym("var"), nnm]), cons(ni, acc))
        }
    }
}

/// Collect pure constant/bitcast `f64` insts from `seed-b` and optional `in-pre` into `v_pre`.
// local
fn xa_air_r19ve_collect_consts(iv: Vec<Val>, i: i64, n: i64, tnt_m: Val, need_m: Val, sm: Val, acc: Val) -> Val {
    if (i >= n) {
        cons(acc, sm)
    } else {
        let ins = al_vec_ref(iv, i);
        let d0 = head(xa_air_inst_dsts(ins));
        let dnm = xa_air_v_dst_name(d0);
        if (tnt_m.contains_key(dnm) || (!need_m.contains_key(dnm))) {
            xa_air_r19ve_collect_consts(iv, al_wrap((i + 1)), n, tnt_m, need_m, sm, acc)
        } else {
            let nnm = concat("_r19c_", dnm);
            let ni = xa_air_mk_inst(
                vec![vec![nnm, xa_air_v_dst_type(d0)]],
                xa_air_inst_op(ins),
                xa_air_opt_subst_ops(xa_air_inst_args(ins), sm, None),
                None,
                xa_air_inst_src(ins),
                None
            );
            xa_air_r19ve_collect_consts(iv, al_wrap((i + 1)), n, tnt_m, need_m, map_put(sm, dnm, vec![sym("var"), nnm]), cons(ni, acc))
        }
    }
}

/// Reverse-pass complete transitive backward dependency closure over straight-line block `iv[k..0]`:
/// any untainted inst whose dst is in `m` pulls ALL its var operands into `m`, preserving exact SSA dominance!
// local
fn xa_air_r19ve_need_closure(iv: Vec<Val>, k: i64, tnt_m: Val, m: Val) -> Val {
    if (k < 0) {
        m
    } else {
        let ins = al_vec_ref(iv, k);
        let dnm = xa_air_v_dst_name(head(xa_air_inst_dsts(ins)));
        xa_air_r19ve_need_closure(iv, al_wrap((k - 1)), tnt_m, if (tnt_m.contains_key(dnm) || m.contains_key(dnm)) {
            xa_air_r19ve_ops_varset(xa_air_inst_args(ins), m)
        } else {
            m
        })
    }
}

// local
fn xa_air_r19ve_ops_varset(ops: Val, m: Val) -> Val {
    if ops.is_none() {
        m
    } else {
        let a = head(ops);
        xa_air_r19ve_ops_varset(tail(ops), (if al_eq(xa_air_v_op_tag(a), sym("var")) { map_put(m, xa_air_v_op_arg1(a), true) } else { m }))
    }
}

/// Emit `(v.broadcast (type (vec f64 4)) v)` for every var in `inv-f64s` -> `(insts-rev . vmap)`.
// local
fn xa_air_r19ve_bcast_invs(invs: Val, csm: Val, vmap: Val, acc: Val) -> Val {
    if invs.is_none() {
        cons(acc, vmap)
    } else {
        let vn = head(invs);
        let src_op = {
            let m = csm.get(vn);
            if m.is_none() {
                vec![sym("var"), vn]
            } else {
                m
            }
        };
        let bnm = concat("_r19b_", vn);
        let v4 = vec![sym("vec"), "f64", 4];
        let bi = xa_air_mk_inst(
            vec![vec![bnm, v4]],
            "v.broadcast",
            vec![vec![sym("imm-type"), v4], src_op],
            None,
            None,
            None
        );
        xa_air_r19ve_bcast_invs(tail(invs), csm, map_put(vmap, vn, vec![sym("var"), bnm]), cons(bi, acc))
    }
}

/// Vectorize `in-body` insts `0..n-2` (`l.fadd->v.add`, `l.fsub->v.sub`, `l.fmul->v.mul`, `l.bitcast->v.broadcast`).
// local
fn xa_air_r19ve_vec_body(iv: Vec<Val>, i: i64, n: i64, vmap: Val, acc: Val) -> Val {
    if (i >= n) {
        cons(reverse(acc), vmap)
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let dnm = xa_air_v_dst_name(head(xa_air_inst_dsts(ins)));
        let v4 = vec![sym("vec"), "f64", 4];
        let vnm = concat("_r19v_", dnm);
        if (op == "l.bitcast") {
            let snm = concat("_r19vs_", dnm);
            let i0 = xa_air_mk_inst(
                vec![vec![snm, "f64"]],
                "l.bitcast",
                xa_air_inst_args(ins),
                None,
                xa_air_inst_src(ins),
                None
            );
            let i1 = xa_air_mk_inst(
                vec![vec![vnm, v4]],
                "v.broadcast",
                vec![vec![sym("imm-type"), v4], vec![sym("var"), snm]],
                None,
                xa_air_inst_src(ins),
                None
            );
            xa_air_r19ve_vec_body(iv, al_wrap((i + 1)), n, map_put(vmap, dnm, vec![sym("var"), vnm]), cons(i1, cons(i0, acc)))
        } else {
            let vop = (if (op == "l.fadd") { "v.add" } else { (if (op == "l.fsub") { "v.sub" } else { "v.mul" }) });
            let nas = xa_air_opt_subst_ops(xa_air_inst_args(ins), vmap, None);
            let vi = xa_air_mk_inst(vec![vec![vnm, v4]], vop, nas, None, xa_air_inst_src(ins), None);
            xa_air_r19ve_vec_body(iv, al_wrap((i + 1)), n, map_put(vmap, dnm, vec![sym("var"), vnm]), cons(vi, acc))
        }
    }
}

// local
fn xa_air_r19ve_hin_vparams(ps: Val, in_args: Val, j: i64, iv_i: i64, vmap: Val, p_acc: Val, a_acc: Val) -> Val {
    if ps.is_none() {
        vec![reverse(p_acc), vmap, reverse(a_acc)]
    } else if (j == iv_i) {
        xa_air_r19ve_hin_vparams(tail(ps), tail(in_args), al_wrap((j + 1)), iv_i, vmap, p_acc, a_acc)
    } else {
        let pnm = xa_air_v_param_name(head(ps));
        let vnm = concat("_r19vp_", pnm);
        let ia = head(in_args);
        let iva = vmap.get(xa_air_v_op_arg1(ia));
        xa_air_r19ve_hin_vparams(tail(ps), tail(in_args), al_wrap((j + 1)), iv_i, map_put(vmap, pnm, vec![sym("var"), vnm]), cons(vec![vnm, vec![sym("vec"), "f64", 4]], p_acc), cons(iva, a_acc))
    }
}

// local
fn xa_air_r19ve_latch_vargs(orig_args: Val, j: i64, iv_i: i64, vmap: Val, acc: Val) -> Val {
    if orig_args.is_none() {
        reverse(acc)
    } else if (j == iv_i) {
        xa_air_r19ve_latch_vargs(tail(orig_args), al_wrap((j + 1)), iv_i, vmap, acc)
    } else {
        xa_air_r19ve_latch_vargs(tail(orig_args), al_wrap((j + 1)), iv_i, vmap, cons(head(xa_air_opt_subst_ops(vec![head(orig_args)], vmap, None)), acc))
    }
}

// local
fn xa_air_r19ve_clone_p_ps(ps: Val, sfx: String, sm: Val, acc: Val) -> Val {
    if ps.is_none() {
        cons(reverse(acc), sm)
    } else {
        let p = head(ps);
        let nm = xa_air_v_param_name(p);
        let nnm = concat(sfx, nm);
        let ty = xa_air_v_param_type(p);
        let fs = xa_air_v_param_facts(p);
        let np = (if fs.is_none() { vec![nnm, ty] } else { vec![nnm, ty, fs] });
        xa_air_r19ve_clone_p_ps(tail(ps), sfx, map_put(sm, nm, vec![sym("var"), nnm]), cons(np, acc))
    }
}

// local
fn xa_air_r19ve_clone_p_maps(p_blks: Val, blks: Vec<Val>, sfx: String, vren: Val, bren: Val) -> Val {
    if p_blks.is_none() {
        cons(vren, bren)
    } else {
        let blk = al_vec_ref(blks, head(p_blks));
        let bnm = xa_air_blk_name(blk).to_string();
        let iv = xa_air_blk_insts(blk);
        let v1 = xa_air_r19ve_clone_p_iv_m(iv, 0, iv.len(), sfx, vren);
        xa_air_r19ve_clone_p_maps(tail(p_blks), blks, sfx, v1, map_put(bren, bnm, concat(sfx, bnm)))
    }
}

// local
fn xa_air_r19ve_clone_p_iv_m(iv: Vec<Val>, i: i64, n: i64, sfx: String, vren: Val) -> Val {
    if (i >= n) {
        vren
    } else {
        let dnm = xa_air_v_dst_name(head(xa_air_inst_dsts(al_vec_ref(iv, i))));
        xa_air_r19ve_clone_p_iv_m(iv, al_wrap((i + 1)), n, sfx, map_put(vren, dnm, vec![sym("var"), concat(sfx, dnm)]))
    }
}

// local
fn xa_air_r19ve_clone_p_blk(pb: i64, post_b: i64, blks: Vec<Val>, hnm: String, xnm: String, x_val_p: Val, def_m: Val, inv_m: Val, j: i64, p_entry_ps: Val, vren: Val, bren: Val, next_tgt: String, vtos_nm: String) -> Val {
    let blk = al_vec_ref(blks, pb);
    let bnm = xa_air_blk_name(blk).to_string();
    let iv = xa_air_blk_insts(blk);
    let tm = xa_air_blk_term(blk);
    let top = xa_air_term_op(tm).to_string();
    let tas = xa_air_term_args(tm);
    let niv = xa_air_opt_bw_ren_insts(iv, 0, vren, bren, None);
    let ntm = if ((top == "jump") && (xa_air_v_op_arg1(head(tas)).to_string() == hnm)) {
        {
            let oas = xa_air_v_op_arg2(head(tas));
            let is_step = (xa_air_r19ve_next_x_step(head(oas), xnm, x_val_p, def_m, inv_m) > 0);
            let ras = xa_air_opt_subst_ops(oas, vren, None);
            if al_truthy(&(is_step)) {
                xa_air_mk_term(
                    "jump",
                    vec![vec![sym("blk-ref"), next_tgt, (if (j < 3) { tail(ras) } else { ras })]],
                    xa_air_term_src(tm),
                    None
                )
            } else {
                xa_air_mk_term("jump", vec![vec![sym("blk-ref"), vtos_nm, ras]], xa_air_term_src(tm), None)
            }
        }
    } else {
        xa_air_opt_bw_ren_term(tm, vren, bren, "", None)
    };
    xa_air_mk_blk(-1, bren.get(bnm), (if (pb == post_b) { p_entry_ps } else { None }), niv, ntm, None)
}

// local
fn xa_air_r19ve_clone_p_lane(p_blks: Val, post_b: i64, blks: Vec<Val>, hnm: String, xnm: String, x_val_p: Val, def_m: Val, inv_m: Val, j: i64, p_entry_ps: Val, vren: Val, bren: Val, next_tgt: String, vtos_nm: String, acc: Val) -> Val {
    if p_blks.is_none() {
        reverse(acc)
    } else {
        xa_air_r19ve_clone_p_lane(tail(p_blks), post_b, blks, hnm, xnm, x_val_p, def_m, inv_m, j, p_entry_ps, vren, bren, next_tgt, vtos_nm, cons(
            xa_air_r19ve_clone_p_blk(head(p_blks), post_b, blks, hnm, xnm, x_val_p, def_m, inv_m, j, p_entry_ps, vren, bren, next_tgt, vtos_nm),
            acc
        ))
    }
}

// local
fn xa_air_r19ve_emit_lane_res(j: i64, mfin: String, r_ty: String, c_esc: Val, c_lim: Val, acc: Val) -> Val {
    let sn = concat("_r19m_s", j.to_string());
    let an = concat("_r19m_a", j.to_string());
    let cn = concat("_r19m_c", j.to_string());
    let rn = concat("_r19m_r", j.to_string());
    let i0 = if (j == 0) {
        None
    } else {
        xa_air_mk_inst(
            vec![vec![sn, "i64"]],
            "l.shr",
            vec![vec![sym("var"), mfin], vec![sym("imm-i"), j]],
            None,
            None,
            None
        )
    };
    let a0 = (if (j == 0) { vec![sym("var"), mfin] } else { vec![sym("var"), sn] });
    let i1 = xa_air_mk_inst(vec![vec![an, "i64"]], "l.and", vec![a0, vec![sym("imm-i"), 1]], None, None, None);
    let i2 = xa_air_mk_inst(
        vec![vec![cn, "b1"]],
        "l.ne",
        vec![vec![sym("var"), an], vec![sym("imm-i"), 0]],
        None,
        None,
        None
    );
    let i3 = xa_air_mk_inst(
        vec![vec![rn, r_ty]],
        "l.select",
        vec![vec![sym("var"), cn], c_esc, c_lim],
        None,
        None,
        None
    );
    let a1 = (if i0.is_none() { acc } else { cons(i0, acc) });
    cons(rn, cons(i3, cons(i2, cons(i1, a1))))
}

// local
fn xa_air_r19ve_strset(xs: Val, m: Val) -> Val {
    if xs.is_none() {
        m
    } else {
        xa_air_r19ve_strset(tail(xs), map_put(m, head(xs), true))
    }
}

// local
fn xa_air_r19ve_build_pl(j: i64, p_blks: Val, post_b: i64, blks: Vec<Val>, hnm: String, xnm: String, p0_nm: String, p_rnm: String, st_ps: Val, x_val_p: Val, def_m: Val, inv_m: Val, xj_nm: String, xj_vnm: String, rj_nm: String, next_tgt: String, vtos_nm: String) -> Val {
    let sfx = concat("_r19p", j.to_string(), "_");
    let pr = xa_air_r19ve_clone_p_ps(st_ps, sfx, HashMap::new(), None);
    let v0 = map_put(map_put(map_put(tail(pr), xnm, vec![sym("var"), xj_nm]), p0_nm, vec![sym("var"), xj_vnm]), p_rnm, vec![sym("var"), rj_nm]);
    let ms = xa_air_r19ve_clone_p_maps(p_blks, blks, sfx, v0, HashMap::new());
    xa_air_r19ve_clone_p_lane(p_blks, post_b, blks, hnm, xnm, x_val_p, def_m, inv_m, j, head(pr), head(ms), tail(ms), next_tgt, vtos_nm, None)
}

// local
fn xa_air_r19ve_emit_pre(blks: Vec<Val>, m: Val) -> Val {
    let pre_b = nth(0, m);
    let h_out = nth(1, m);
    let seed_b = nth(2, m);
    let in_pre = nth(3, m);
    let lim_v = nth(13, m);
    let step = nth(14, m);
    let inv_f64s = nth(23, m);
    let tnt_m = nth(24, m);
    let b_pre = al_vec_ref(blks, pre_b);
    let b_hout = al_vec_ref(blks, h_out);
    let b_seed = al_vec_ref(blks, seed_b);
    let siv = xa_air_blk_insts(b_seed);
    let sn = siv.len();
    let pre_ref = head(xa_air_term_args(xa_air_blk_term(b_pre)));
    let init_args = xa_air_v_op_arg2(pre_ref);
    let ip_iv = (if (in_pre >= 0) { xa_air_blk_insts(al_vec_ref(blks, in_pre)) } else { None });
    let need1 = if ip_iv.is_none() {
        xa_air_r19ve_strset(inv_f64s, HashMap::new())
    } else {
        xa_air_r19ve_need_closure(ip_iv, al_wrap((ip_iv.len() - 1)), HashMap::new(), xa_air_r19ve_strset(inv_f64s, HashMap::new()))
    };
    let need0 = xa_air_r19ve_need_closure(siv, al_wrap((sn - 1)), tnt_m, need1);
    let c0 = xa_air_r19ve_collect_consts(siv, 0, sn, tnt_m, need0, HashMap::new(), None);
    let c1 = if ip_iv.is_none() {
        c0
    } else {
        xa_air_r19ve_collect_consts(ip_iv, 0, ip_iv.len(), HashMap::new(), need0, tail(c0), head(c0))
    };
    let bc = xa_air_r19ve_bcast_invs(inv_f64s, tail(c1), HashMap::new(), head(c1));
    let step4 = al_wrap((4 * step));
    let vpre_iv = xa_air_list_to_vec(
        reverse(
            cons(
                xa_air_mk_inst(
                    vec![vec!["_r19v_lim", "i64"]],
                    "l.sub",
                    vec![vec![sym("var"), lim_v], vec![sym("imm-i"), step4]],
                    None,
                    None,
                    None
                ),
                head(bc)
            )
        )
    );
    let b_vpre = xa_air_mk_blk(
        -1,
        "_r19v_pre",
        None,
        vpre_iv,
        xa_air_mk_term("jump", vec![vec![sym("blk-ref"), "_r19v_hdr", init_args]], None, None),
        None
    );
    let b_sel = xa_air_mk_blk(
        -1,
        "_r19v_sel",
        None,
        vec![
            xa_air_mk_inst(
                vec![vec!["_r19v_hx", "b1"]],
                "l.cpu.has",
                vec![vec![sym("imm-sym"), "avx2-fma"]],
                None,
                None,
                None
            )
        ],
        xa_air_mk_term(
            "br",
            vec![vec![sym("var"), "_r19v_hx"], vec![sym("blk-ref"), "_r19v_grd", None], pre_ref],
            None,
            None
        ),
        vec!["lv-avx2"]
    );
    let b_vgrd = xa_air_mk_blk(
        -1,
        "_r19v_grd",
        None,
        vec![
            xa_air_mk_inst(
                vec![vec!["_r19v_gv", "b1"]],
                "l.ge",
                vec![vec![sym("var"), lim_v], vec![sym("imm-i"), step4]],
                None,
                None,
                None
            )
        ],
        xa_air_mk_term(
            "br",
            vec![vec![sym("var"), "_r19v_gv"], vec![sym("blk-ref"), "_r19v_pre", None], pre_ref],
            None,
            None
        ),
        None
    );
    let b_pre1 = xa_air_mk_blk(
        pre_b,
        xa_air_blk_name(b_pre),
        xa_air_blk_params(b_pre),
        xa_air_blk_insts(b_pre),
        xa_air_mk_term(
            "jump",
            vec![vec![sym("blk-ref"), "_r19v_sel", None]],
            xa_air_term_src(xa_air_blk_term(b_pre)),
            None
        ),
        xa_air_blk_attrs(b_pre)
    );
    vec![b_pre1, b_sel, b_vgrd, b_vpre, tail(c1), tail(bc), b_hout]
}

/// Emit the complete `lv-avx2` 4-wide lockstep vectorized function from verified match record `m`.
// local
fn xa_air_r19ve_emit(fn_: Val, blks: Vec<Val>, nb: i64, m: Val) -> Val {
    let ep = xa_air_r19ve_emit_pre(blks, m);
    let b_pre1 = nth(0, ep);
    let b_sel = nth(1, ep);
    let b_vgrd = nth(2, ep);
    let b_vpre = nth(3, ep);
    let csm = nth(4, ep);
    let bmap = nth(5, ep);
    let b_hout = nth(6, ep);
    let pre_b = nth(0, m);
    let seed_b = nth(2, m);
    let in_pre = nth(3, m);
    let h_in = nth(4, m);
    let in_body = nth(5, m);
    let in_latch = nth(6, m);
    let lim_ex = nth(7, m);
    let esc_ex = nth(8, m);
    let post_b = nth(9, m);
    let p_blks = nth(10, m);
    let xnm = nth(11, m);
    let x_val_p = nth(12, m);
    let step = nth(14, m);
    let iv_i = nth(15, m);
    let iv0 = nth(16, m);
    let iv_lim = nth(17, m);
    let iv_step = nth(18, m);
    let cmp_op = nth(19, m);
    let cmp_l = nth(20, m);
    let cmp_r = nth(21, m);
    let sd_v = nth(22, m);
    let tnt_m = nth(24, m);
    let def_m = nth(25, m);
    let inv_m = nth(26, m);
    let b_seed = al_vec_ref(blks, seed_b);
    let b_hin = al_vec_ref(blks, h_in);
    let b_ib = al_vec_ref(blks, in_body);
    let b_il = al_vec_ref(blks, in_latch);
    let b_post = al_vec_ref(blks, post_b);
    let hnm = xa_air_blk_name(b_hout).to_string();
    let ps_out = xa_air_blk_params(b_hout);
    let p0_nm = xa_air_v_param_name(head(ps_out));
    let vh_pr = xa_air_r19ve_clone_p_ps(ps_out, "_r19vh_", HashMap::new(), None);
    let vh_ps = head(vh_pr);
    let vh_p0 = xa_air_v_param_name(head(vh_ps));
    let vh_pvars = xa_air_r16a4_pvars(vh_ps, None);
    let vl0_nm = (if al_truthy(&(x_val_p)) { "_r19vh_l0" } else { vh_p0 });
    let vh_iv = if al_truthy(&(x_val_p)) {
        vec![
            xa_air_mk_inst(
                vec![vec![vl0_nm, "i64"]],
                "l.val.bits",
                vec![vec![sym("var"), vh_p0]],
                None,
                None,
                None
            ),
            xa_air_mk_inst(
                vec![vec!["_r19vh_ok", "b1"]],
                "l.le",
                vec![vec![sym("var"), vl0_nm], vec![sym("var"), "_r19v_lim"]],
                None,
                None,
                None
            )
        ]
    } else {
        vec![
            xa_air_mk_inst(
                vec![vec!["_r19vh_ok", "b1"]],
                "l.le",
                vec![vec![sym("var"), vl0_nm], vec![sym("var"), "_r19v_lim"]],
                None,
                None,
                None
            )
        ]
    };
    let b_vh = xa_air_mk_blk(
        -1,
        "_r19v_hdr",
        vh_ps,
        vh_iv,
        xa_air_mk_term(
            "br",
            vec![
                vec![sym("var"), "_r19vh_ok"],
                vec![sym("blk-ref"), "_r19v_bdy", None],
                vec![sym("blk-ref"), "_r19v_tos", vh_pvars]
            ],
            None,
            None
        ),
        vec!["loop-header"]
    );
    let vt_pr = xa_air_r19ve_clone_p_ps(ps_out, "_r19vt_", HashMap::new(), None);
    let b_vtos = xa_air_mk_blk(
        -1,
        "_r19v_tos",
        head(vt_pr),
        vec![xa_air_mk_inst(None, "v.zeroupper", None, None, None, None)],
        xa_air_mk_term(
            "jump",
            vec![vec![sym("blk-ref"), hnm, xa_air_r16a4_pvars(head(vt_pr), None)]],
            None,
            None
        ),
        None
    );
    let xi1 = xa_air_mk_inst(
        vec![vec!["_r19v_x1", "i64"]],
        "l.add",
        vec![vec![sym("var"), vl0_nm], vec![sym("imm-i"), step]],
        None,
        None,
        None
    );
    let xi2 = xa_air_mk_inst(
        vec![vec!["_r19v_x2", "i64"]],
        "l.add",
        vec![vec![sym("var"), vl0_nm], vec![sym("imm-i"), al_wrap((2 * step))]],
        None,
        None,
        None
    );
    let xi3 = xa_air_mk_inst(
        vec![vec!["_r19v_x3", "i64"]],
        "l.add",
        vec![vec![sym("var"), vl0_nm], vec![sym("imm-i"), al_wrap((3 * step))]],
        None,
        None,
        None
    );
    let siv = xa_air_blk_insts(b_seed);
    let sn = siv.len();
    let sd0 = xa_air_r19ve_clone_seed(siv, 0, sn, "0", tnt_m, map_put(csm, xnm, vec![sym("var"), vl0_nm]), None);
    let sd1 = xa_air_r19ve_clone_seed(siv, 0, sn, "1", tnt_m, map_put(csm, xnm, vec![sym("var"), "_r19v_x1"]), None);
    let sd2 = xa_air_r19ve_clone_seed(siv, 0, sn, "2", tnt_m, map_put(csm, xnm, vec![sym("var"), "_r19v_x2"]), None);
    let sd3 = xa_air_r19ve_clone_seed(siv, 0, sn, "3", tnt_m, map_put(csm, xnm, vec![sym("var"), "_r19v_x3"]), None);
    let v2 = vec![sym("vec"), "f64", 2];
    let v4 = vec![sym("vec"), "f64", 4];
    let pk_is = vec![
        xa_air_mk_inst(
            vec![vec!["_r19v_plo", v2]],
            "v.pack",
            vec![vec![sym("imm-type"), v2], tail(sd0).get(sd_v), tail(sd1).get(sd_v)],
            None,
            None,
            None
        ),
        xa_air_mk_inst(
            vec![vec!["_r19v_phi", v2]],
            "v.pack",
            vec![vec![sym("imm-type"), v2], tail(sd2).get(sd_v), tail(sd3).get(sd_v)],
            None,
            None,
            None
        ),
        xa_air_mk_inst(
            vec![vec!["_r19v_sd", v4]],
            "v.pack",
            vec![vec![sym("imm-type"), v4], vec![sym("var"), "_r19v_plo"], vec![sym("var"), "_r19v_phi"]],
            None,
            None,
            None
        )
    ];
    let in_pre_blk = (if (in_pre >= 0) { al_vec_ref(blks, in_pre) } else { b_seed });
    let hin_init_args = xa_air_v_op_arg2(head(xa_air_term_args(xa_air_blk_term(in_pre_blk))));
    let vp_r = xa_air_r19ve_hin_vparams(xa_air_blk_params(b_hin), hin_init_args, 0, iv_i, map_put(bmap, sd_v, vec![sym("var"), "_r19v_sd"]), None, None);
    let vb_is = xa_append_fast(
        vec![xi1, xi2, xi3],
        xa_append_fast(
            head(sd0),
            xa_append_fast(head(sd1), xa_append_fast(head(sd2), xa_append_fast(head(sd3), pk_is)))
        )
    );
    let b_vb = xa_air_mk_blk(
        -1,
        "_r19v_bdy",
        None,
        xa_air_list_to_vec(vb_is),
        xa_air_mk_term(
            "jump",
            vec![
                vec![
                    sym("blk-ref"),
                    "_r19v_inh",
                    xa_append_fast(nth(2, vp_r), vec![vec![sym("imm-i"), iv0], vec![sym("imm-i"), 0]])
                ]
            ],
            None,
            None
        ),
        None
    );
    let vinh_ps = xa_append_fast(nth(0, vp_r), vec![vec!["_r19v_iv", "i64"], vec!["_r19v_mk", "i64"]]);
    let b_vinh = xa_air_mk_blk(
        -1,
        "_r19v_inh",
        vinh_ps,
        vec![
            xa_air_mk_inst(
                vec![vec!["_r19v_ic", "b1"]],
                "l.ge",
                vec![vec![sym("var"), "_r19v_iv"], vec![sym("imm-i"), iv_lim]],
                None,
                None,
                None
            )
        ],
        xa_air_mk_term(
            "br",
            vec![
                vec![sym("var"), "_r19v_ic"],
                vec![sym("blk-ref"), "_r19v_ind", vec![vec![sym("var"), "_r19v_mk"]]],
                vec![sym("blk-ref"), "_r19v_inb", None]
            ],
            None,
            None
        ),
        vec!["loop-header"]
    );
    let ib_iv = xa_air_blk_insts(b_ib);
    let ib_n = al_wrap((ib_iv.len() - 1));
    let vbr = xa_air_r19ve_vec_body(ib_iv, 0, ib_n, nth(1, vp_r), None);
    let vm2 = tail(vbr);
    let vl_op = head(xa_air_opt_subst_ops(vec![cmp_l], vm2, None));
    let vr_op = head(xa_air_opt_subst_ops(vec![cmp_r], vm2, None));
    let cmp_as = (if (cmp_op == "ogt") { vec![vl_op, vr_op] } else { vec![vr_op, vl_op] });
    let tail_is = vec![
        xa_air_mk_inst(vec![vec!["_r19v_gt", v4]], "v.cmpgt", cmp_as, None, None, None),
        xa_air_mk_inst(
            vec![vec!["_r19v_cm", "i64"]],
            "v.movemask",
            vec![vec![sym("imm-type"), v4], vec![sym("var"), "_r19v_gt"]],
            None,
            None,
            None
        ),
        xa_air_mk_inst(
            vec![vec!["_r19v_am", "i64"]],
            "l.or",
            vec![vec![sym("var"), "_r19v_mk"], vec![sym("var"), "_r19v_cm"]],
            None,
            None,
            None
        ),
        xa_air_mk_inst(
            vec![vec!["_r19v_a15", "b1"]],
            "l.eq",
            vec![vec![sym("var"), "_r19v_am"], vec![sym("imm-i"), 15]],
            None,
            None,
            None
        )
    ];
    let b_vinb = xa_air_mk_blk(
        -1,
        "_r19v_inb",
        None,
        xa_air_list_to_vec(xa_append_fast(head(vbr), tail_is)),
        xa_air_mk_term(
            "br",
            vec![
                vec![sym("var"), "_r19v_a15"],
                vec![sym("blk-ref"), "_r19v_ind", vec![vec![sym("var"), "_r19v_am"]]],
                vec![sym("blk-ref"), "_r19v_inl", None]
            ],
            None,
            None
        ),
        None
    );
    let il_args = xa_air_v_op_arg2(head(xa_air_term_args(xa_air_blk_term(b_il))));
    let b_vinl = xa_air_mk_blk(
        -1,
        "_r19v_inl",
        None,
        vec![
            xa_air_mk_inst(
                vec![vec!["_r19v_iv1", "i64"]],
                "l.add",
                vec![vec![sym("var"), "_r19v_iv"], vec![sym("imm-i"), iv_step]],
                None,
                None,
                None
            )
        ],
        xa_air_mk_term(
            "jump",
            vec![
                vec![
                    sym("blk-ref"),
                    "_r19v_inh",
                    xa_append_fast(
                        xa_air_r19ve_latch_vargs(il_args, 0, iv_i, vm2, None),
                        vec![vec![sym("var"), "_r19v_iv1"], vec![sym("var"), "_r19v_am"]]
                    )
                ]
            ],
            None,
            None
        ),
        None
    );
    let p_param = head(xa_air_blk_params(b_post));
    let p_rnm = xa_air_v_param_name(p_param);
    let p_rty = xa_air_v_param_type(p_param).to_string();
    let ce_i = head(esc_ex);
    let cl_i = head(lim_ex);
    let ce_op = (if ce_i.is_none() { tail(esc_ex) } else { vec![sym("var"), "_r19v_ce"] });
    let cl_op = (if cl_i.is_none() { tail(lim_ex) } else { vec![sym("var"), "_r19v_cl"] });
    let di0 = {
        let a0 = if ce_i.is_none() {
            None
        } else {
            vec![
                xa_air_mk_inst(
                    vec![vec!["_r19v_ce", p_rty]],
                    "h.const",
                    xa_air_inst_args(ce_i),
                    xa_air_inst_facts(ce_i),
                    None,
                    None
                )
            ]
        };
        let a1 = if cl_i.is_none() {
            a0
        } else {
            cons(
                xa_air_mk_inst(
                    vec![vec!["_r19v_cl", p_rty]],
                    "h.const",
                    xa_air_inst_args(cl_i),
                    xa_air_inst_facts(cl_i),
                    None,
                    None
                ),
                a0
            )
        };
        if al_truthy(&(x_val_p)) {
            cons(
                xa_air_mk_inst(
                    vec![vec!["_r19v_x3v", "val"]],
                    "l.fix.word",
                    vec![vec![sym("var"), "_r19v_x3"]],
                    None,
                    None,
                    vec![vec!["tag0", true]]
                ),
                cons(
                    xa_air_mk_inst(
                        vec![vec!["_r19v_x2v", "val"]],
                        "l.fix.word",
                        vec![vec![sym("var"), "_r19v_x2"]],
                        None,
                        None,
                        vec![vec!["tag0", true]]
                    ),
                    cons(
                        xa_air_mk_inst(
                            vec![vec!["_r19v_x1v", "val"]],
                            "l.fix.word",
                            vec![vec![sym("var"), "_r19v_x1"]],
                            None,
                            None,
                            vec![vec!["tag0", true]]
                        ),
                        a1
                    )
                )
            )
        } else {
            a1
        }
    };
    let lr0 = xa_air_r19ve_emit_lane_res(0, "_r19v_mf", p_rty, ce_op, cl_op, di0);
    let lr1 = xa_air_r19ve_emit_lane_res(1, "_r19v_mf", p_rty, ce_op, cl_op, tail(lr0));
    let lr2 = xa_air_r19ve_emit_lane_res(2, "_r19v_mf", p_rty, ce_op, cl_op, tail(lr1));
    let lr3 = xa_air_r19ve_emit_lane_res(3, "_r19v_mf", p_rty, ce_op, cl_op, tail(lr2));
    let post_nm = xa_air_blk_name(b_post).to_string();
    let b_vind = xa_air_mk_blk(
        -1,
        "_r19v_ind",
        vec![vec!["_r19v_mf", "i64"]],
        xa_air_list_to_vec(reverse(tail(lr3))),
        xa_air_mk_term(
            "jump",
            vec![vec![sym("blk-ref"), concat("_r19p0_", post_nm), tail(vh_pvars)]],
            None,
            None
        ),
        None
    );
    let p0_blks = xa_air_r19ve_build_pl(0, p_blks, post_b, blks, hnm, xnm, p0_nm, p_rnm, tail(ps_out), x_val_p, def_m, inv_m, vl0_nm, vh_p0, head(lr0), concat("_r19p1_", post_nm), "_r19v_tos");
    let p1_blks = xa_air_r19ve_build_pl(1, p_blks, post_b, blks, hnm, xnm, p0_nm, p_rnm, tail(ps_out), x_val_p, def_m, inv_m, "_r19v_x1", (if al_truthy(&(x_val_p)) { "_r19v_x1v" } else { "_r19v_x1" }), head(lr1), concat("_r19p2_", post_nm), "_r19v_tos");
    let p2_blks = xa_air_r19ve_build_pl(2, p_blks, post_b, blks, hnm, xnm, p0_nm, p_rnm, tail(ps_out), x_val_p, def_m, inv_m, "_r19v_x2", (if al_truthy(&(x_val_p)) { "_r19v_x2v" } else { "_r19v_x2" }), head(lr2), concat("_r19p3_", post_nm), "_r19v_tos");
    let p3_blks = xa_air_r19ve_build_pl(3, p_blks, post_b, blks, hnm, xnm, p0_nm, p_rnm, tail(ps_out), x_val_p, def_m, inv_m, "_r19v_x3", (if al_truthy(&(x_val_p)) { "_r19v_x3v" } else { "_r19v_x3" }), head(lr3), "_r19v_hdr", "_r19v_tos");
    let bv0 = xa_air_r2_apply_edits(blks, 0, nb, map_put(HashMap::new(), pre_b, b_pre1), None);
    let extra = xa_append_fast(
        vec![b_sel, b_vgrd, b_vpre, b_vh, b_vtos, b_vb, b_vinh, b_vinb, b_vinl, b_vind],
        xa_append_fast(p0_blks, xa_append_fast(p1_blks, xa_append_fast(p2_blks, p3_blks)))
    );
    let bv1 = xa_air_opt_licm_vec_append(bv0, 0, bv0.len(), extra, None);
    xa_air_opt_lv_avx2_eff(xa_air_opt_rebuild_fn(fn_, bv1))
}

/// Structural matcher for R19-1 -> match list (27 elems) or nil.
// local
fn xa_air_r19ve_match(fn_: Val, blks: Vec<Val>, nb: i64) -> Val {
    let vt = xa_air_fn_valtbl(fn_);
    let bi = xa_air_fn_blkidx(fn_);
    let pri = xa_air_opt_blks_pri(blks, bi);
    let preds_m = nth(0, pri);
    let def_m = nth(
        0,
        xa_air_r1_scan_blks(blks, 0, nb, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new())
    );
    let b0 = blks[0];
    let t0 = xa_air_blk_term(b0);
    if (!((nb >= 8) &&
        (xa_list_len(nth(1, pri)) == nb) &&
        (!t0.is_none()) &&
        (xa_air_term_op(t0).to_string() == "jump") &&
        xa_air_term_attrs(t0).is_none() &&
        (xa_list_len(xa_air_term_args(t0)) == 1) &&
        al_eq(xa_air_v_op_tag(head(xa_air_term_args(t0))), sym("blk-ref")))) {
        None
    } else {
        let h_out = bi.get(xa_air_v_op_arg1(head(xa_air_term_args(t0))).to_string());
        if (h_out.is_none() || (h_out == 0)) {
            None
        } else {
            let b_hout = al_vec_ref(blks, h_out);
            let ps_out = xa_air_blk_params(b_hout);
            let iv_h = xa_air_blk_insts(b_hout);
            let th = xa_air_blk_term(b_hout);
            let kh = iv_h.len();
            let inv_m = xa_air_r19ve_blk_defset(b0, xa_air_r18al_pnames(xa_air_fn_params(fn_), HashMap::new()));
            if (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(b_hout), "loop-header"))) &&
                pairp(ps_out) &&
                pairp(tail(ps_out)) &&
                (!th.is_none()) &&
                (xa_air_term_op(th).to_string() == "br") &&
                xa_air_term_attrs(th).is_none() &&
                (xa_list_len(xa_air_term_args(th)) == 3) &&
                ((kh == 1) || (kh == 2)))) {
                None
            } else {
                let p0_nm = xa_air_v_param_name(head(ps_out));
                let p0_ty = xa_air_v_param_type(head(ps_out)).to_string();
                let x_val_p = (
                    (kh == 2) &&
                    (
                        (p0_ty == "val") &&
                        (
                            (xa_air_inst_op(iv_h[0]).to_string() == "l.val.bits") &&
                            (
                                al_eq(xa_air_v_op_tag(head(xa_air_inst_args(iv_h[0]))), sym("var")) &&
                                (xa_air_v_op_arg1(head(xa_air_inst_args(iv_h[0]))) == p0_nm)
                            )
                        )
                    )
                );
                let xnm = (if al_truthy(&(x_val_p)) { xa_air_v_dst_name(head(xa_air_inst_dsts(iv_h[0]))) } else { (if ((kh == 1) && (p0_ty == "i64")) { p0_nm } else { "" }) });
                let ci = al_vec_ref(iv_h, al_wrap((kh - 1)));
                let cas = xa_air_inst_args(ci);
                let thas = xa_air_term_args(th);
                let seed_ref = nth(2, thas);
                let exit_ref = nth(1, thas);
                if (!((xnm.len() > 0) &&
                    (xa_air_inst_op(ci).to_string() == "l.ge") &&
                    (xa_list_len(cas) == 2) &&
                    al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var")) &&
                    (xa_air_v_op_arg1(nth(0, cas)) == xnm) &&
                    al_eq(xa_air_v_op_tag(nth(1, cas)), sym("var")) &&
                    inv_m.contains_key(xa_air_v_op_arg1(nth(1, cas))) &&
                    al_eq(xa_air_v_op_tag(nth(0, thas)), sym("var")) &&
                    (xa_air_v_op_arg1(nth(0, thas)) == xa_air_v_dst_name(head(xa_air_inst_dsts(ci)))) &&
                    xa_air_v_op_arg2(exit_ref).is_none() &&
                    xa_air_v_op_arg2(seed_ref).is_none())) {
                    None
                } else {
                    xa_air_r19ve_match_inner(fn_, blks, nb, vt, bi, preds_m, def_m, inv_m, h_out, bi.get(xa_air_v_op_arg1(seed_ref).to_string()), xnm, x_val_p, xa_air_v_op_arg1(nth(1, cas)))
                }
            }
        }
    }
}

// local
fn xa_air_r19ve_match_inner(fn_: Val, blks: Vec<Val>, nb: i64, vt: Val, bi: Val, preds_m: Val, def_m: Val, inv_m: Val, h_out: i64, seed_b: Val, xnm: String, x_val_p: Val, lim_v: String) -> Val {
    if (seed_b.is_none() || (!(xa_list_len(preds_m.get(seed_b)) == 1))) {
        None
    } else {
        let b_seed = al_vec_ref(blks, seed_b);
        let siv = xa_air_blk_insts(b_seed);
        let ts = xa_air_blk_term(b_seed);
        if (!(xa_air_blk_params(b_seed).is_none() &&
            al_truthy(&(xa_air_r19ve_iv_ok_p(siv, 0, siv.len(), sym("seed")))) &&
            (!ts.is_none()) &&
            (xa_air_term_op(ts).to_string() == "jump") &&
            xa_air_term_attrs(ts).is_none())) {
            None
        } else {
            let tnt_m = xa_air_r19ve_seed_taint(siv, 0, siv.len(), xnm, inv_m, HashMap::new(), HashMap::new());
            let nxt0 = bi.get(xa_air_v_op_arg1(head(xa_air_term_args(ts))).to_string());
            let is_hin0 = if (!nxt0.is_none()) {
                xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blks, nxt0)), "loop-header")
            } else {
                None
            };
            let in_pre = if al_truthy(&(is_hin0)) {
                -1
            } else {
                (if ((!nxt0.is_none()) && (xa_list_len(preds_m.get(nxt0)) == 1)) { nxt0 } else { -1 })
            };
            let h_in = (if al_truthy(&(is_hin0)) { nxt0 } else { (if (in_pre >= 0) { {
                let tp = xa_air_blk_term(al_vec_ref(blks, in_pre));
                if ((!tp.is_none()) &&
                    (xa_air_term_op(tp).to_string() == "jump") &&
                    xa_air_term_attrs(tp).is_none() &&
                    al_truthy(&(xa_air_r19ve_iv_ok_p(xa_air_blk_insts(al_vec_ref(blks, in_pre)), 0, (xa_air_blk_insts(al_vec_ref(blks, in_pre))).len(), sym("seed"))))) {
                    bi.get(xa_air_v_op_arg1(head(xa_air_term_args(tp))).to_string())
                } else {
                    None
                }
            } } else { None }) });
            if (tnt_m.is_none() || h_in.is_none() || (!(xa_list_len(preds_m.get(h_in)) == 2))) {
                None
            } else {
                let b_hin = al_vec_ref(blks, h_in);
                let hps = xa_air_blk_params(b_hin);
                let hiv = xa_air_blk_insts(b_hin);
                let th = xa_air_blk_term(b_hin);
                let iv_i = xa_air_r19ve_hin_iv_idx(hps, 0, -1);
                let in_pre_blk = (if (in_pre >= 0) { al_vec_ref(blks, in_pre) } else { b_seed });
                let h_inits = xa_air_v_op_arg2(head(xa_air_term_args(xa_air_blk_term(in_pre_blk))));
                let iv0_op = if ((iv_i >= 0) && (xa_list_len(h_inits) == xa_list_len(hps))) {
                    nth(iv_i, h_inits)
                } else {
                    None
                };
                if (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(b_hin), "loop-header"))) &&
                    (iv_i >= 0) &&
                    (xa_list_len(hps) >= 2) &&
                    (xa_list_len(hps) <= 7) &&
                    (!iv0_op.is_none()) &&
                    al_eq(xa_air_v_op_tag(iv0_op), sym("imm-i")) &&
                    al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(iv0_op)))) &&
                    (hiv.len() == 1) &&
                    (xa_air_inst_op(hiv[0]).to_string() == "l.ge") &&
                    (!th.is_none()) &&
                    (xa_air_term_op(th).to_string() == "br") &&
                    xa_air_term_attrs(th).is_none())) {
                    None
                } else {
                    let iv_nm = xa_air_v_param_name(nth(iv_i, hps));
                    let iv0 = xa_air_v_op_arg1(iv0_op);
                    let hcas = xa_air_inst_args(hiv[0]);
                    let htas = xa_air_term_args(th);
                    let lim_ex_b = bi.get((xa_air_v_op_arg1(nth(1, htas))).to_string());
                    let in_body = bi.get((xa_air_v_op_arg1(nth(2, htas))).to_string());
                    if (!(al_eq(xa_air_v_op_tag(nth(0, hcas)), sym("var")) &&
                        (xa_air_v_op_arg1(nth(0, hcas)) == iv_nm) &&
                        al_eq(xa_air_v_op_tag(nth(1, hcas)), sym("imm-i")) &&
                        al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, hcas))))) &&
                        (xa_air_v_op_arg1(nth(1, hcas)) > iv0) &&
                        al_eq(xa_air_v_op_tag(nth(0, htas)), sym("var")) &&
                        (xa_air_v_op_arg1(nth(0, htas)) == xa_air_v_dst_name(head(xa_air_inst_dsts(hiv[0])))) &&
                        (!lim_ex_b.is_none()) &&
                        (!in_body.is_none()) &&
                        (xa_list_len(preds_m.get(lim_ex_b)) == 1) &&
                        (xa_list_len(preds_m.get(in_body)) == 1))) {
                        None
                    } else {
                        xa_air_r19ve_match_body(fn_, blks, nb, vt, bi, preds_m, def_m, inv_m, h_out, seed_b, in_pre, h_in, lim_ex_b, in_body, xnm, x_val_p, lim_v, iv_i, iv_nm, iv0, xa_air_v_op_arg1(nth(1, hcas)), h_inits, tnt_m)
                    }
                }
            }
        }
    }
}

/// Verify every non-`iv` `h-in` init arg is a `'var` and every `in-pre` inst/init-arg avoids `in-pre`'s own params.
// local
fn xa_air_r19ve_all_vars_p(ops: Val) -> bool {
    if ops.is_none() {
        true
    } else if al_eq(xa_air_v_op_tag(head(ops)), sym("var")) {
        xa_air_r19ve_all_vars_p(tail(ops))
    } else {
        None
    }
}

/// Require every `l.bitcast` inside `in-body` to be strictly a constant `(l.bitcast (type f64) (i K))`
/// with ZERO variable operands (never lane-varying or referencing non-dominating scalar `H_in` params!).
// local
fn xa_air_r19ve_bitcast_imm_ok_p(iv: Vec<Val>, i: i64, n: i64) -> bool {
    if (i >= n) {
        true
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        if ((op == "l.bitcast") &&
            (!((xa_list_len(as_) == 2) &&
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
                ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "f64") &&
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i"))))) {
            None
        } else {
            xa_air_r19ve_bitcast_imm_ok_p(iv, al_wrap((i + 1)), n)
        }
    }
}

// local
fn xa_air_r19ve_inpre_clean_p(blks: Vec<Val>, in_pre: i64, h_inits: Val, inv_m: Val, seed_unt_m: Val) -> bool {
    let ip_blk = (if (in_pre >= 0) { al_vec_ref(blks, in_pre) } else { None });
    let ip_ps = if ip_blk.is_none() {
        HashMap::new()
    } else {
        xa_air_r18al_pnames(xa_air_blk_params(ip_blk), HashMap::new())
    };
    let iv = (if ip_blk.is_none() { None } else { xa_air_blk_insts(ip_blk) });
    if al_truthy(&((if ip_blk.is_none() { true } else { xa_air_r19ve_iv_no_forb_p(iv, 0, iv.len(), ip_ps) }))) {
        if al_truthy(&(xa_air_r19ve_ops_no_forb_p(h_inits, ip_ps))) {
            if ip_blk.is_none() {
                true
            } else {
                xa_air_r19ve_unt_ops_ok_p(iv, 0, iv.len(), inv_m, seed_unt_m)
            }
        } else {
            None
        }
    } else {
        None
    }
}

// local
fn xa_air_r19ve_unt_ops_ok_p(iv: Vec<Val>, i: i64, n: i64, inv_m: Val, loc_m: Val) -> bool {
    if (i >= n) {
        true
    } else {
        let ins = al_vec_ref(iv, i);
        let dnm = xa_air_v_dst_name(head(xa_air_inst_dsts(ins)));
        if al_truthy(&(xa_air_r19ve_ops_in_p(xa_air_inst_args(ins), inv_m, loc_m, ""))) {
            xa_air_r19ve_unt_ops_ok_p(iv, al_wrap((i + 1)), n, inv_m, map_put(loc_m, dnm, true))
        } else {
            None
        }
    }
}

// local
fn xa_air_r19ve_unt_set(iv: Vec<Val>, i: i64, n: i64, tnt_m: Val, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        let dnm = xa_air_v_dst_name(head(xa_air_inst_dsts(al_vec_ref(iv, i))));
        xa_air_r19ve_unt_set(iv, al_wrap((i + 1)), n, tnt_m, (if tnt_m.contains_key(dnm) { m } else { map_put(m, dnm, true) }))
    }
}

// local
fn xa_air_r19ve_match_body(fn_: Val, blks: Vec<Val>, nb: i64, vt: Val, bi: Val, preds_m: Val, def_m: Val, inv_m: Val, h_out: i64, seed_b: i64, in_pre: i64, h_in: i64, lim_ex_b: i64, in_body: i64, xnm: String, x_val_p: Val, lim_v: String, iv_i: i64, iv_nm: String, iv0: i64, iv_lim: i64, h_inits: Val, tnt_m: Val) -> Val {
    let b_ib = al_vec_ref(blks, in_body);
    let ibv = xa_air_blk_insts(b_ib);
    let ibk = ibv.len();
    let tib = xa_air_blk_term(b_ib);
    if (!(xa_air_blk_params(b_ib).is_none() &&
        (ibk >= 2) &&
        (ibk <= 24) &&
        al_truthy(&(xa_air_r19ve_iv_ok_p(ibv, 0, al_wrap((ibk - 1)), sym("in")))) &&
        al_truthy(&(xa_air_r19ve_bitcast_imm_ok_p(ibv, 0, al_wrap((ibk - 1))))) &&
        (!tib.is_none()) &&
        (xa_air_term_op(tib).to_string() == "br") &&
        xa_air_term_attrs(tib).is_none())) {
        None
    } else {
        let fci = al_vec_ref(ibv, al_wrap((ibk - 1)));
        let fcas = xa_air_inst_args(fci);
        let fc_ok = (
            (xa_air_inst_op(fci).to_string() == "l.fcmp") &&
            (
                (xa_list_len(fcas) == 3) &&
                (
                    al_eq(xa_air_v_op_tag(nth(0, fcas)), sym("imm-sym")) &&
                    (
                        (
                            ((xa_air_v_op_arg1(nth(0, fcas))).to_string() == "ogt") ||
                            ((xa_air_v_op_arg1(nth(0, fcas))).to_string() == "olt")
                        ) &&
                        (
                            al_eq(xa_air_v_op_tag(nth(1, fcas)), sym("var")) &&
                            (
                                al_eq(xa_air_v_op_tag(nth(2, fcas)), sym("var")) &&
                                (
                                    ((xa_air_v_op_type(nth(1, fcas), vt)).to_string() == "f64") &&
                                    (
                                        ((xa_air_v_op_type(nth(2, fcas), vt)).to_string() == "f64") &&
                                        (
                                            al_eq(xa_air_v_op_tag(nth(0, xa_air_term_args(tib))), sym("var")) &&
                                            (xa_air_v_op_arg1(nth(0, xa_air_term_args(tib))) == xa_air_v_dst_name(head(xa_air_inst_dsts(fci))))
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        );
        let esc_ex_b = if al_truthy(&(fc_ok)) {
            bi.get((xa_air_v_op_arg1(nth(1, xa_air_term_args(tib)))).to_string())
        } else {
            None
        };
        let in_latch = if al_truthy(&(fc_ok)) {
            bi.get((xa_air_v_op_arg1(nth(2, xa_air_term_args(tib)))).to_string())
        } else {
            None
        };
        if (esc_ex_b.is_none() ||
            in_latch.is_none() ||
            (!(xa_list_len(preds_m.get(esc_ex_b)) == 1)) ||
            (!(xa_list_len(preds_m.get(in_latch)) == 1))) {
            None
        } else {
            let b_il = al_vec_ref(blks, in_latch);
            let ilv = xa_air_blk_insts(b_il);
            let til = xa_air_blk_term(b_il);
            let il_as = if (xa_air_blk_params(b_il).is_none() &&
                    (ilv.len() == 1) &&
                    (!til.is_none()) &&
                    (xa_air_term_op(til).to_string() == "jump") &&
                    xa_air_term_attrs(til).is_none() &&
                    (xa_air_v_op_arg1(head(xa_air_term_args(til))).to_string() == (xa_air_blk_name(al_vec_ref(blks, h_in))).to_string())) {
                xa_air_v_op_arg2(head(xa_air_term_args(til)))
            } else {
                None
            };
            let iv_step = if pairp(il_as) {
                xa_air_r19ve_next_x_step(nth(iv_i, il_as), iv_nm, None, def_m, HashMap::new())
            } else {
                -1
            };
            let t_lex = xa_air_blk_term(al_vec_ref(blks, lim_ex_b));
            let post_b = if ((!t_lex.is_none()) && (xa_air_term_op(t_lex).to_string() == "jump")) {
                bi.get(xa_air_v_op_arg1(head(xa_air_term_args(t_lex))).to_string())
            } else {
                None
            };
            let post_nm = (if post_b.is_none() { "" } else { (xa_air_blk_name(al_vec_ref(blks, post_b))).to_string() });
            let lim_ex = if post_b.is_none() {
                None
            } else {
                xa_air_r19ve_const_exit(al_vec_ref(blks, lim_ex_b), post_nm)
            };
            let esc_ex = if post_b.is_none() {
                None
            } else {
                xa_air_r19ve_const_exit(al_vec_ref(blks, esc_ex_b), post_nm)
            };
            if ((iv_step <= 0) ||
                (iv_step > 65536) ||
                (iv0 < -1048576) ||
                (iv_lim > 1048576) ||
                lim_ex.is_none() ||
                esc_ex.is_none() ||
                (!(xa_list_len(xa_air_blk_params(al_vec_ref(blks, post_b))) == 1)) ||
                (!(xa_list_len(preds_m.get(post_b)) == 2))) {
                None
            } else {
                let hin_loc = xa_air_r18al_pnames(xa_air_blk_params(al_vec_ref(blks, h_in)), HashMap::new());
                let ib_loc = xa_air_r19ve_iv_defset(ibv, 0, al_wrap((ibk - 1)), hin_loc);
                let s_inits = xa_air_r19ve_drop_nth(h_inits, 0, iv_i, None);
                let s_latch = xa_air_r19ve_drop_nth(il_as, 0, iv_i, None);
                let seed_unt = xa_air_r19ve_unt_set(xa_air_blk_insts(al_vec_ref(blks, seed_b)), 0, (xa_air_blk_insts(al_vec_ref(blks, seed_b))).len(), tnt_m, HashMap::new());
                let e0 = if (al_truthy(&(xa_air_r19ve_all_vars_p(s_inits))) &&
                        al_truthy(&(xa_air_r19ve_all_vars_p(s_latch))) &&
                        al_truthy(&(xa_air_r19ve_inpre_clean_p(blks, in_pre, s_inits, inv_m, seed_unt)))) {
                    xa_air_r19ve_in_ext_iv(ibv, 0, al_wrap((ibk - 1)), hin_loc, tnt_m, vt, None, None)
                } else {
                    None
                };
                let e1 = if e0.is_none() {
                    None
                } else {
                    xa_air_r19ve_in_ext_ops(vec![nth(1, fcas), nth(2, fcas)], ib_loc, tnt_m, vt, head(e0), tail(e0))
                };
                let e1b = if e1.is_none() {
                    None
                } else {
                    xa_air_r19ve_in_ext_ops(s_latch, ib_loc, tnt_m, vt, head(e1), tail(e1))
                };
                let e2 = if e1b.is_none() {
                    None
                } else {
                    xa_air_r19ve_in_ext_ops(s_inits, HashMap::new(), tnt_m, vt, head(e1b), tail(e1b))
                };
                let forb_b = map_put(map_put(map_put(map_put(map_put(map_put(map_put(map_put(HashMap::new(), 0, true), seed_b, true), in_pre, true), h_in, true), in_body, true), in_latch, true), lim_ex_b, true), esc_ex_b, true);
                let p_blks = if (e2.is_none() || head(e2).is_none()) {
                    None
                } else {
                    xa_air_r19ve_post_dag(vec![post_b], blks, bi, h_out, forb_b, HashMap::new(), None)
                };
                let forb_v = xa_air_r19ve_forb_vars(blks, vec![seed_b, h_in, in_body, in_latch, lim_ex_b, esc_ex_b], if (in_pre >= 0) {
                    xa_air_r19ve_blk_defset(al_vec_ref(blks, in_pre), HashMap::new())
                } else {
                    HashMap::new()
                });
                let p0_fix = if (!al_truthy(&(x_val_p))) {
                    true
                } else {
                    xa_air_v_has_fact_p(xa_air_v_param_facts(head(xa_air_blk_params(al_vec_ref(blks, h_out)))), "fix")
                };
                let step = if (al_truthy(&(p0_fix)) &&
                        pairp(p_blks) &&
                        al_truthy(&(xa_air_r19ve_post_acyc_p(p_blks, blks, bi, h_out, post_b))) &&
                        al_truthy(&(xa_air_r19ve_post_vars_ok_p(p_blks, blks, forb_v)))) {
                    xa_air_r19ve_post_step(p_blks, blks, (xa_air_blk_name(al_vec_ref(blks, h_out))).to_string(), xnm, x_val_p, def_m, inv_m, 0)
                } else {
                    -1
                };
                if ((step <= 0) || (step > 65536) || (al_truthy(&(x_val_p)) && (!((step & 7) == 0)))) {
                    None
                } else {
                    vec![
                        0,
                        h_out,
                        seed_b,
                        in_pre,
                        h_in,
                        in_body,
                        in_latch,
                        lim_ex,
                        esc_ex,
                        post_b,
                        p_blks,
                        xnm,
                        x_val_p,
                        lim_v,
                        step,
                        iv_i,
                        iv0,
                        iv_lim,
                        iv_step,
                        (xa_air_v_op_arg1(nth(0, fcas))).to_string(),
                        nth(1, fcas),
                        nth(2, fcas),
                        head(e2),
                        tail(e2),
                        tnt_m,
                        def_m,
                        inv_m
                    ]
                }
            }
        }
    }
}

// local
fn xa_air_r19ve_drop_nth(xs: Val, j: i64, skip: i64, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        xa_air_r19ve_drop_nth(tail(xs), al_wrap((j + 1)), skip, (if (j == skip) { acc } else { cons(head(xs), acc) }))
    }
}

// local
fn xa_air_r19ve_forb_vars(blks: Vec<Val>, bs: Val, m: Val) -> Val {
    if bs.is_none() {
        m
    } else {
        xa_air_r19ve_forb_vars(blks, tail(bs), xa_air_r19ve_blk_defset(al_vec_ref(blks, head(bs)), m))
    }
}

pub fn xa_air_opt_r19_simd_early_exit_fn(fn_: Val) -> Val {
    let at = xa_air_fn_attrs(fn_);
    let blks = xa_air_fn_blocks(fn_);
    let nb = blks.len();
    let bi = xa_air_fn_blkidx(fn_);
    let vt = xa_air_fn_valtbl(fn_);
    if ((!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) ||
        (nb < 8) ||
        (nb > 48) ||
        al_truthy(&(xa_air_v_has_attr_p(at, "opt-size"))) ||
        al_truthy(&(xa_air_v_has_attr_p(at, "wproof-body"))) ||
        al_truthy(&(xa_air_v_has_attr_p(at, "ffi-export"))) ||
        al_truthy(&(xa_air_opt_lv_avx2_p(fn_))) ||
        al_truthy(&(xa_air_opt_has_handler_p(blks, 0, nb))) ||
        (!(al_truthy(&(xa_air_opt_bw_pfx_free_m(bi, "_r19"))))) ||
        (!(al_truthy(&(xa_air_opt_bw_pfx_free_m(vt, "_r19")))))) {
        fn_
    } else {
        let m = xa_air_r19ve_match(fn_, blks, nb);
        if m.is_none() {
            fn_
        } else {
            let out = xa_air_opt_l_cfg_dce(xa_air_r19ve_emit(fn_, blks, nb, m));
            if al_truthy(&(xa_air_opt_loop_fn_ok_p(out))) {
                out
            } else {
                fn_
            }
        }
    }
}

// local
fn xa_air_r20_add_nn_build(ks: Val, def_m: Val, m: Val) -> Val {
    if ks.is_none() {
        m
    } else {
        let r = head(ks);
        let ins = def_m.get(r);
        let op = (if ins.is_none() { "" } else { xa_air_inst_op(ins).to_string() });
        let as_ = (if ins.is_none() { None } else { xa_air_inst_args(ins) });
        if ((op == "l.add") && (xa_list_len(as_) == 2)) {
            let a0 = nth(0, as_);
            let a1 = nth(1, as_);
            let pr = (if (al_eq(xa_air_v_op_tag(a0), sym("var")) &&
                al_eq(xa_air_v_op_tag(a1), sym("imm-i")) &&
                al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a1)))) &&
                (xa_air_v_op_arg1(a1) > 0) &&
                (xa_air_v_op_arg1(a1) <= 65536)) { cons(xa_air_v_op_arg1(a0), xa_air_v_op_arg1(a1)) } else { (if (al_eq(xa_air_v_op_tag(a1), sym("var")) &&
                al_eq(xa_air_v_op_tag(a0), sym("imm-i")) &&
                al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a0)))) &&
                (xa_air_v_op_arg1(a0) > 0) &&
                (xa_air_v_op_arg1(a0) <= 65536)) { cons(xa_air_v_op_arg1(a1), xa_air_v_op_arg1(a0)) } else { None }) });
            if pr.is_none() {
                xa_air_r20_add_nn_build(tail(ks), def_m, m)
            } else {
                let k = concat(head(pr), concat(":", tail(pr).to_string()));
                let prev = m.get(k);
                xa_air_r20_add_nn_build(tail(ks), def_m, map_put(m, k, cons(r, prev)))
            }
        } else {
            xa_air_r20_add_nn_build(tail(ks), def_m, m)
        }
    }
}

pub fn xa_air_r20_add_nn_map(nn_m: Val, def_m: Val) -> Val {
    xa_air_r20_add_nn_build(map_keys(nn_m), def_m, HashMap::new())
}

// local
fn xa_air_r20_add_nn_check(rs: Val, b: i64, nn_m: Val, idom: Val, nb: i64, end_b: i64) -> bool {
    if rs.is_none() {
        None
    } else {
        let r = head(rs);
        let ub = xa_air_r17sf_dom_ub(nn_m.get(r), b, idom, nb, -1);
        if ((ub >= 0) && (ub <= 268435456) && (al_wrap((11 + al_wrap((al_wrap((4 * ub)) + 4)))) <= end_b)) {
            true
        } else {
            xa_air_r20_add_nn_check(tail(rs), b, nn_m, idom, nb, end_b)
        }
    }
}

pub fn xa_air_r20_add_nn_inbounds_p(idx: String, xo: i64, b: i64, end_b: i64, nn_m: Val, add_nn_m: Val, idom: Val, nb: i64) -> bool {
    if ((xo <= 11) || (!((al_wrap((xo - 11)) & 3) == 0))) {
        None
    } else {
        let c = (al_wrap((xo - 11)) >> 2);
        let rs = add_nn_m.get(concat(idx, concat(":", c.to_string())));
        if rs.is_none() {
            None
        } else {
            xa_air_r20_add_nn_check(rs, b, nn_m, idom, nb, end_b)
        }
    }
}

// local
fn xa_air_r20dd_pure_ld_p(op: String) -> bool {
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
                                            (op == "l.shr") ||
                                            (
                                                (op == "l.lshr") ||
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
                )
            )
        )
    )
}

// local
fn xa_air_r20dd_iv_info(iv: Vec<Val>, i: i64, n: i64, has_ld: Val, has_st: Val) -> Val {
    if (i >= n) {
        cons(has_ld, has_st)
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        if (!al_truthy(&(xa_air_r20dd_pure_ld_p(op)))) {
            None
        } else {
            xa_air_r20dd_iv_info(iv, al_wrap((i + 1)), n, (if al_truthy(&(has_ld)) { has_ld } else { ((op == "l.load") || (op == "l.loadx")) }), (if al_truthy(&(has_st)) { has_st } else { None }))
        }
    }
}

// local
fn xa_air_r20dd_has_st_p(iv: Vec<Val>, i: i64, n: i64) -> bool {
    if (i >= n) {
        None
    } else {
        let op = (xa_air_inst_op(al_vec_ref(iv, i))).to_string();
        if ((op == "l.store") || (op == "l.storex")) {
            true
        } else {
            xa_air_r20dd_has_st_p(iv, al_wrap((i + 1)), n)
        }
    }
}

// local
fn xa_air_r20dd_collect_defs(ps: Val, iv: Vec<Val>, i: i64, n: i64, m: Val) -> Val {
    if pairp(ps) {
        xa_air_r20dd_collect_defs(tail(ps), iv, i, n, map_put(m, xa_air_v_param_name(head(ps)), true))
    } else if (i >= n) {
        m
    } else {
        let ds = xa_air_inst_dsts(al_vec_ref(iv, i));
        xa_air_r20dd_collect_defs(None, iv, al_wrap((i + 1)), n, (if pairp(ds) { map_put(m, xa_air_v_dst_name(head(ds)), true) } else { m }))
    }
}

// local
fn xa_air_r20dd_ops_no_def_p(ops: Val, dm: Val) -> bool {
    if ops.is_none() {
        true
    } else {
        let a = head(ops);
        let tg = xa_air_v_op_tag(a);
        if (al_eq(tg, sym("var")) && dm.contains_key(xa_air_v_op_arg1(a))) {
            None
        } else if al_eq(tg, sym("blk-ref")) {
            xa_air_r20dd_ops_no_def_p(xa_append_fast(xa_air_v_op_arg2(a), tail(ops)), dm)
        } else if al_eq(tg, sym("sw-arm")) {
            xa_air_r20dd_ops_no_def_p(cons(nth(2, a), tail(ops)), dm)
        } else {
            xa_air_r20dd_ops_no_def_p(tail(ops), dm)
        }
    }
}

/// True when no `("len-of" v)` fact in `fs` references a variable in `dm`.
// local
fn xa_air_r20dd_facts_no_def_p(fs: Val, dm: Val) -> bool {
    if fs.is_none() {
        true
    } else if (pairp(head(fs)) &&
        (head(head(fs)) == "len-of") &&
        pairp(tail(head(fs))) &&
        dm.contains_key(nth(1, head(fs)))) {
        None
    } else {
        xa_air_r20dd_facts_no_def_p(tail(fs), dm)
    }
}

/// True when no block parameter in `ps` carries a `("len-of" v)` fact referencing `dm`.
// local
fn xa_air_r20dd_params_no_def_p(ps: Val, dm: Val) -> bool {
    if ps.is_none() {
        true
    } else if al_truthy(&(xa_air_r20dd_facts_no_def_p(xa_air_v_param_facts(head(ps)), dm))) {
        xa_air_r20dd_params_no_def_p(tail(ps), dm)
    } else {
        None
    }
}

// local
fn xa_air_r20dd_iv_no_def_p(iv: Vec<Val>, i: i64, n: i64, dm: Val) -> bool {
    if (i >= n) {
        true
    } else {
        let ins = al_vec_ref(iv, i);
        if (al_truthy(&(xa_air_r20dd_ops_no_def_p(xa_air_inst_args(ins), dm))) &&
            al_truthy(&(xa_air_r20dd_facts_no_def_p(xa_air_inst_facts(ins), dm)))) {
            xa_air_r20dd_iv_no_def_p(iv, al_wrap((i + 1)), n, dm)
        } else {
            None
        }
    }
}

// local
fn xa_air_r20dd_defs_local_p(blks: Vec<Val>, b: i64, nb: i64, d1: i64, d2: i64, dm: Val) -> bool {
    if (b >= nb) {
        true
    } else if ((b == d1) || (b == d2)) {
        xa_air_r20dd_defs_local_p(blks, al_wrap((b + 1)), nb, d1, d2, dm)
    } else {
        let blk = al_vec_ref(blks, b);
        let iv = xa_air_blk_insts(blk);
        let tm = xa_air_blk_term(blk);
        if (al_truthy(&(xa_air_r20dd_params_no_def_p(xa_air_blk_params(blk), dm))) &&
            al_truthy(&(xa_air_r20dd_iv_no_def_p(iv, 0, iv.len(), dm))) &&
            (tm.is_none() || al_truthy(&(xa_air_r20dd_ops_no_def_p(xa_air_term_args(tm), dm))))) {
            xa_air_r20dd_defs_local_p(blks, al_wrap((b + 1)), nb, d1, d2, dm)
        } else {
            None
        }
    }
}

/// Find the unique SSA def of `D` used outside `D` (returning `'none` if 0, var-name str if 1 used ONLY inside
/// sole-pred successor `d2` and NOT in `D`'s other branch args, or `'many` if >= 2 or used outside `d2`).
// local
fn xa_air_r20dd_ops_ext_def(ops: Val, dm: Val, found: Val) -> Val {
    if ops.is_none() {
        found
    } else {
        let a = head(ops);
        let tg = xa_air_v_op_tag(a);
        if (al_eq(tg, sym("var")) && dm.contains_key(xa_air_v_op_arg1(a))) {
            let v = xa_air_v_op_arg1(a);
            if al_eq(found, sym("none")) {
                xa_air_r20dd_ops_ext_def(tail(ops), dm, v)
            } else if (stringp(found) && (found == v)) {
                xa_air_r20dd_ops_ext_def(tail(ops), dm, found)
            } else {
                sym("many")
            }
        } else if al_eq(tg, sym("blk-ref")) {
            xa_air_r20dd_ops_ext_def(xa_append_fast(xa_air_v_op_arg2(a), tail(ops)), dm, found)
        } else if al_eq(tg, sym("sw-arm")) {
            xa_air_r20dd_ops_ext_def(cons(nth(2, a), tail(ops)), dm, found)
        } else {
            xa_air_r20dd_ops_ext_def(tail(ops), dm, found)
        }
    }
}

/// Track any `("len-of" v)` fact referent in `dm` into the unique-external-def lattice (`'none`, var-str, `'many`).
// local
fn xa_air_r20dd_facts_ext_def(fs: Val, dm: Val, found: Val) -> Val {
    if fs.is_none() {
        found
    } else {
        let f = head(fs);
        if (pairp(f) && (head(f) == "len-of") && pairp(tail(f)) && dm.contains_key(nth(1, f))) {
            let v = nth(1, f);
            if al_eq(found, sym("none")) {
                xa_air_r20dd_facts_ext_def(tail(fs), dm, v)
            } else if (stringp(found) && (found == v)) {
                xa_air_r20dd_facts_ext_def(tail(fs), dm, found)
            } else {
                sym("many")
            }
        } else {
            xa_air_r20dd_facts_ext_def(tail(fs), dm, found)
        }
    }
}

// local
fn xa_air_r20dd_iv_ext_def(iv: Vec<Val>, i: i64, n: i64, dm: Val, found: Val) -> Val {
    if (i >= n) {
        found
    } else {
        let ins = al_vec_ref(iv, i);
        let f1 = xa_air_r20dd_ops_ext_def(xa_air_inst_args(ins), dm, found);
        let f2 = if al_eq(f1, sym("many")) {
            sym("many")
        } else {
            xa_air_r20dd_facts_ext_def(xa_air_inst_facts(ins), dm, f1)
        };
        if al_eq(f2, sym("many")) {
            sym("many")
        } else {
            xa_air_r20dd_iv_ext_def(iv, al_wrap((i + 1)), n, dm, f2)
        }
    }
}

// local
fn xa_air_r20dd_blk_ext_def(blk: Val, dm: Val, found: Val) -> Val {
    let iv = xa_air_blk_insts(blk);
    let tm = xa_air_blk_term(blk);
    let f1 = xa_air_r20dd_iv_ext_def(iv, 0, iv.len(), dm, found);
    if (al_eq(f1, sym("many")) || tm.is_none()) {
        f1
    } else {
        xa_air_r20dd_ops_ext_def(xa_air_term_args(tm), dm, f1)
    }
}

// local
fn xa_air_r20dd_try_d2_param(cand: i64, d1: i64, blks: Vec<Val>, nb: i64, preds_m: Val, it: Val, dm1: Val, other_ref: Val) -> Val {
    if (cand.is_none() || (cand <= 0) || (cand == d1)) {
        None
    } else {
        let blk = al_vec_ref(blks, cand);
        let at = xa_air_blk_attrs(blk);
        let ps = preds_m.get(cand);
        if (pairp(ps) &&
            tail(ps).is_none() &&
            (head(ps) == d1) &&
            xa_air_blk_params(blk).is_none() &&
            (!(al_truthy(&(xa_air_v_has_attr_p(at, "handler"))))) &&
            (!(al_truthy(&(xa_air_v_has_attr_p(at, "cold"))))) &&
            (!it.contains_key(xa_air_blk_name(blk).to_string())) &&
            al_truthy(&(xa_air_r20dd_defs_local_p(blks, 0, nb, d1, cand, dm1))) &&
            al_truthy(&(xa_air_r20dd_ops_no_def_p(xa_air_v_op_arg2(other_ref), dm1)))) {
            let v = xa_air_r20dd_blk_ext_def(blk, dm1, sym("none"));
            if stringp(v) {
                cons(cand, v)
            } else {
                None
            }
        } else {
            None
        }
    }
}

// local
fn xa_air_r20dd_find_st_preds(ps: Val, d1: i64, d2: i64, d1nm: String, blks: Vec<Val>, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        let p = head(ps);
        let blk = al_vec_ref(blks, p);
        let at = xa_air_blk_attrs(blk);
        let tm = xa_air_blk_term(blk);
        let tas = (if tm.is_none() { None } else { xa_air_term_args(tm) });
        let ok = if (!(p == d1)) {
            if (!(p == d2)) {
                if (!(al_truthy(&(xa_air_v_has_attr_p(at, "cold"))))) {
                    if (!(al_truthy(&(xa_air_v_has_attr_p(at, "handler"))))) {
                        if (!tm.is_none()) {
                            if (xa_air_term_op(tm).to_string() == "jump") {
                                if xa_air_term_attrs(tm).is_none() {
                                    if (xa_list_len(tas) == 1) {
                                        if al_eq(xa_air_v_op_tag(head(tas)), sym("blk-ref")) {
                                            if (xa_air_v_op_arg1(head(tas)).to_string() == d1nm) {
                                                xa_air_r20dd_has_st_p(xa_air_blk_insts(blk), 0, xa_air_blk_insts(blk).len())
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
        xa_air_r20dd_find_st_preds(tail(ps), d1, d2, d1nm, blks, (if al_truthy(&(ok)) { cons(p, acc) } else { acc }))
    }
}

// local
fn xa_air_r20dd_find_cand(blks: Vec<Val>, b: i64, nb: i64, bi: Val, preds_m: Val, it: Val) -> Val {
    if (b >= nb) {
        None
    } else {
        let blk = al_vec_ref(blks, b);
        let at = xa_air_blk_attrs(blk);
        let iv = xa_air_blk_insts(blk);
        let tm = xa_air_blk_term(blk);
        let tas = (if tm.is_none() { None } else { xa_air_term_args(tm) });
        let bnm = xa_air_blk_name(blk).to_string();
        let ps = preds_m.get(b);
        if (!((b > 0) &&
            pairp(ps) &&
            pairp(tail(ps)) &&
            (xa_list_len(ps) <= 64) &&
            (iv.len() >= 1) &&
            (iv.len() <= 8) &&
            (!(al_truthy(&(xa_air_v_has_attr_p(at, "handler"))))) &&
            (!(al_truthy(&(xa_air_v_has_attr_p(at, "cold"))))) &&
            (!it.contains_key(bnm)) &&
            (!tm.is_none()) &&
            (xa_air_term_op(tm).to_string() == "br") &&
            xa_air_term_attrs(tm).is_none() &&
            (xa_list_len(tas) == 3) &&
            al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) &&
            al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")))) {
            xa_air_r20dd_find_cand(blks, al_wrap((b + 1)), nb, bi, preds_m, it)
        } else {
            let ii = xa_air_r20dd_iv_info(iv, 0, iv.len(), None, None);
            if (ii.is_none() || (!al_truthy(&(head(ii))))) {
                xa_air_r20dd_find_cand(blks, al_wrap((b + 1)), nb, bi, preds_m, it)
            } else {
                let dm1 = xa_air_r20dd_collect_defs(xa_air_blk_params(blk), iv, 0, iv.len(), HashMap::new());
                let loc0 = xa_air_r20dd_defs_local_p(blks, 0, nb, b, -1, dm1);
                let d2p = if al_truthy(&(loc0)) {
                    None
                } else {
                    {
                        let t1 = bi.get((xa_air_v_op_arg1(nth(1, tas))).to_string());
                        let t2 = bi.get((xa_air_v_op_arg1(nth(2, tas))).to_string());
                        let diff_p = ((!t1.is_none()) && ((!t2.is_none()) && (!(t1 == t2))));
                        let r1 = if al_truthy(&(diff_p)) {
                            xa_air_r20dd_try_d2_param(t1, b, blks, nb, preds_m, it, dm1, nth(2, tas))
                        } else {
                            None
                        };
                        if (!r1.is_none()) {
                            r1
                        } else if al_truthy(&(diff_p)) {
                            xa_air_r20dd_try_d2_param(t2, b, blks, nb, preds_m, it, dm1, nth(1, tas))
                        } else {
                            None
                        }
                    }
                };
                let d2 = (if d2p.is_none() { -1 } else { head(d2p) });
                let vout = (if d2p.is_none() { "" } else { tail(d2p) });
                let loc_ok = (if al_truthy(&(loc0)) { loc0 } else { (!d2p.is_none()) });
                let sps = if al_truthy(&(loc_ok)) {
                    xa_air_r20dd_find_st_preds(ps, b, d2, bnm, blks, None)
                } else {
                    None
                };
                if (al_truthy(&(loc_ok)) && pairp(sps) && (xa_list_len(sps) <= 48)) {
                    vec![b, d2, vout, sps]
                } else {
                    xa_air_r20dd_find_cand(blks, al_wrap((b + 1)), nb, bi, preds_m, it)
                }
            }
        }
    }
}

// local
fn xa_air_r20dd_bind_ps(ps: Val, args: Val, sm: Val) -> Val {
    if (ps.is_none() || args.is_none()) {
        sm
    } else {
        xa_air_r20dd_bind_ps(tail(ps), tail(args), map_put(sm, xa_air_v_param_name(head(ps)), head(args)))
    }
}

// local
fn xa_air_r20dd_clone_iv(iv: Vec<Val>, i: i64, n: i64, sm: Val, pfx: String, acc: Val) -> Val {
    if (i >= n) {
        cons(reverse(acc), sm)
    } else {
        let ins = al_vec_ref(iv, i);
        let ds = xa_air_inst_dsts(ins);
        let nargs = xa_air_opt_subst_ops(xa_air_inst_args(ins), sm, None);
        let fs = xa_air_inst_facts(ins);
        let nfacts = if (pairp(fs) && al_truthy(&(xa_air_opt_subst_facts_need_p(fs, sm)))) {
            xa_air_opt_subst_facts(fs, sm, None)
        } else {
            fs
        };
        let dr = if pairp(ds) {
            {
                let onm = xa_air_v_dst_name(head(ds));
                let nnm = concat(pfx, onm);
                cons(vec![vec![nnm, xa_air_v_dst_type(head(ds))]], map_put(sm, onm, vec![sym("var"), nnm]))
            }
        } else {
            cons(ds, sm)
        };
        let nins = xa_air_mk_inst(
            head(dr),
            xa_air_inst_op(ins),
            nargs,
            nfacts,
            xa_air_inst_src(ins),
            xa_air_inst_attrs(ins)
        );
        xa_air_r20dd_clone_iv(iv, al_wrap((i + 1)), n, tail(dr), pfx, cons(nins, acc))
    }
}

// local
fn xa_air_r20dd_rw_br_ref(ref_: Val, d2nm: String, vout: String, sm: Val) -> Val {
    let tnm = xa_air_v_op_arg1(ref_).to_string();
    let nargs0 = xa_air_opt_subst_ops(xa_air_v_op_arg2(ref_), sm, None);
    let nargs = if ((!(d2nm == "")) && (tnm == d2nm) && (!(vout == ""))) {
        {
            let vop = head(xa_air_opt_subst_ops(vec![vec![sym("var"), vout]], sm, None));
            xa_append_fast(nargs0, vec![vop])
        }
    } else {
        nargs0
    };
    vec![sym("blk-ref"), tnm, nargs]
}

// local
fn xa_air_r20dd_apply_preds(sps: Val, d1: i64, d2nm: String, vout: String, blks: Vec<Val>, rd: i64, k: i64, edits: Val) -> Val {
    if sps.is_none() {
        edits
    } else {
        let p = head(sps);
        let pblk = al_vec_ref(blks, p);
        let piv = xa_air_blk_insts(pblk);
        let d1blk = al_vec_ref(blks, d1);
        let d1iv = xa_air_blk_insts(d1blk);
        let d1tm = xa_air_blk_term(d1blk);
        let jargs = xa_air_v_op_arg2(head(xa_air_term_args(xa_air_blk_term(pblk))));
        let sm0 = xa_air_r20dd_bind_ps(xa_air_blk_params(d1blk), jargs, HashMap::new());
        let pfx = concat("_r20d", concat(rd.to_string(), concat("x", concat(k.to_string(), "_"))));
        let c1 = xa_air_r20dd_clone_iv(d1iv, 0, d1iv.len(), sm0, pfx, None);
        let sm1 = tail(c1);
        let d1tas = xa_air_term_args(d1tm);
        let nc1 = head(xa_air_opt_subst_ops(vec![nth(0, d1tas)], sm1, None));
        let ntm1 = xa_air_mk_term(
            "br",
            vec![
                nc1,
                xa_air_r20dd_rw_br_ref(nth(1, d1tas), d2nm, vout, sm1),
                xa_air_r20dd_rw_br_ref(nth(2, d1tas), d2nm, vout, sm1)
            ],
            xa_air_term_src(d1tm),
            None
        );
        let niv1 = xa_air_list_to_vec(xa_append_fast(reverse(xa_air_opt_gvn_prefix(piv, 0, piv.len(), None)), head(c1)));
        let npblk = xa_air_mk_blk(p, xa_air_blk_name(pblk), xa_air_blk_params(pblk), niv1, ntm1, xa_air_blk_attrs(pblk));
        xa_air_r20dd_apply_preds(tail(sps), d1, d2nm, vout, blks, rd, al_wrap((k + 1)), map_put(edits, p, npblk))
    }
}

// local
fn xa_air_r20dd_one(fn_: Val, rd: i64) -> Val {
    let at = xa_air_fn_attrs(fn_);
    let blks = xa_air_fn_blocks(fn_);
    let nb = blks.len();
    let bi = xa_air_fn_blkidx(fn_);
    let vt = xa_air_fn_valtbl(fn_);
    let p0 = concat("_r20d", concat(rd.to_string(), "x"));
    if ((!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) ||
        (nb < 6) ||
        al_truthy(&(xa_air_v_has_attr_p(at, "opt-size")))) {
        fn_
    } else {
        let preds_m = nth(0, xa_air_opt_blks_pri(blks, bi));
        let it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, HashMap::new());
        let hit = xa_air_r20dd_find_cand(blks, 1, nb, bi, preds_m, it);
        if (hit.is_none() ||
            (!(al_truthy(&(xa_air_opt_bw_pfx_free_m(bi, p0))))) ||
            (!(al_truthy(&(xa_air_opt_bw_pfx_free_m(vt, p0)))))) {
            fn_
        } else {
            let d1 = nth(0, hit);
            let d2 = nth(1, hit);
            let vout = nth(2, hit);
            let sps = nth(3, hit);
            let d2nm = (if (d2 >= 0) { (xa_air_blk_name(al_vec_ref(blks, d2))).to_string() } else { "" });
            let ed0 = xa_air_r20dd_apply_preds(sps, d1, d2nm, vout, blks, rd, 0, HashMap::new());
            let ed1 = if (d2 < 0) {
                ed0
            } else {
                {
                    let d1blk = al_vec_ref(blks, d1);
                    let d1tm = xa_air_blk_term(d1blk);
                    let d1tas = xa_air_term_args(d1tm);
                    let ntm1 = xa_air_mk_term(
                        "br",
                        vec![
                            nth(0, d1tas),
                            xa_air_r20dd_rw_br_ref(nth(1, d1tas), d2nm, vout, HashMap::new()),
                            xa_air_r20dd_rw_br_ref(nth(2, d1tas), d2nm, vout, HashMap::new())
                        ],
                        xa_air_term_src(d1tm),
                        xa_air_term_attrs(d1tm)
                    );
                    let nd1 = xa_air_mk_blk(
                        d1,
                        xa_air_blk_name(d1blk),
                        xa_air_blk_params(d1blk),
                        xa_air_blk_insts(d1blk),
                        ntm1,
                        xa_air_blk_attrs(d1blk)
                    );
                    let d2blk = al_vec_ref(blks, d2);
                    let vpnm = concat(p0, "_p");
                    let vty = xa_air_v_op_type(vec![sym("var"), vout], vt);
                    let d2ps = xa_append_fast(xa_air_blk_params(d2blk), vec![vec![vpnm, vty]]);
                    let d2sm = map_put(HashMap::new(), vout, vec![sym("var"), vpnm]);
                    let nd2 = (xa_air_opt_apply_subst_blks(
                        xa_air_list_to_vec(
                            vec![
                                xa_air_mk_blk(
                                    d2,
                                    d2nm,
                                    d2ps,
                                    xa_air_blk_insts(d2blk),
                                    xa_air_blk_term(d2blk),
                                    xa_air_blk_attrs(d2blk)
                                )
                            ]
                        ),
                        0,
                        1,
                        d2sm,
                        None
                    ))[0];
                    map_put(map_put(ed0, d1, nd1), d2, nd2)
                }
            };
            let b1 = xa_air_r2_apply_edits(blks, 0, nb, ed1, None);
            let out = xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn_, b1));
            if al_truthy(&(xa_air_opt_loop_fn_ok_p(out))) {
                out
            } else {
                fn_
            }
        }
    }
}

// local
fn xa_air_r20dd_rounds(fn_: Val, rd: i64, rem: i64) -> Val {
    if (rem <= 0) {
        fn_
    } else {
        let nfn = xa_air_r20dd_one(fn_, rd);
        if al_eq(nfn, fn_) {
            fn_
        } else {
            xa_air_r20dd_rounds(nfn, al_wrap((rd + 1)), al_wrap((rem - 1)))
        }
    }
}

pub fn xa_air_opt_r20_dup_disp_fn(fn_: Val) -> Val {
    xa_air_r20dd_rounds(fn_, 0, 3)
}

// local
fn xa_air_r20rf_isect(old: Val, lo: i64, hi: i64) -> Val {
    let l1 = (if pairp(old) { (if (head(old) > lo) { head(old) } else { lo }) } else { lo });
    let h1 = (if pairp(old) { (if (tail(old) < hi) { tail(old) } else { hi }) } else { hi });
    if (l1 <= h1) {
        cons(l1, h1)
    } else {
        old
    }
}

/// True when any operand in `ops` is a `blk-ref` targeting `bnm` (e.g. `h.catch.enter (blk h)`).
// local
fn xa_air_r20rf_ops_has_blk_p(ops: Val, bnm: String) -> bool {
    if ops.is_none() {
        None
    } else if (al_eq(xa_air_v_op_tag(head(ops)), sym("blk-ref")) &&
        (xa_air_v_op_arg1(head(ops)).to_string() == bnm)) {
        true
    } else {
        xa_air_r20rf_ops_has_blk_p(tail(ops), bnm)
    }
}

/// True when any instruction in `iv` carries an instruction-level branch/unwind edge to `bnm`.
// local
fn xa_air_r20rf_inst_has_blk_p(iv: Vec<Val>, i: i64, n: i64, bnm: String) -> bool {
    if (i >= n) {
        None
    } else if al_truthy(&(xa_air_r20rf_ops_has_blk_p(xa_air_inst_args(al_vec_ref(iv, i)), bnm))) {
        true
    } else {
        xa_air_r20rf_inst_has_blk_p(iv, al_wrap((i + 1)), n, bnm)
    }
}

pub fn xa_air_r20_rf_edge_rm(b: i64, blks: Vec<Val>, bi: Val, preds_m: Val, def_m: Val, vt: Val, out_rm_m: Val, idom: Val) -> Val {
    let idb = idom.get(b);
    let rm0 = if ((b > 0) && (!idb.is_none()) && out_rm_m.contains_key(idb)) {
        out_rm_m.get(idb)
    } else {
        HashMap::new()
    };
    let ps = preds_m.get(b);
    let bblk = (if (b > 0) { al_vec_ref(blks, b) } else { None });
    if (!((b > 0) &&
        pairp(ps) &&
        tail(ps).is_none() &&
        (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(bblk), "handler"))))))) {
        rm0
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
            rm0
        } else {
            let tb = bi.get((xa_air_v_op_arg1(nth(1, tas))).to_string());
            let fb = bi.get((xa_air_v_op_arg1(nth(2, tas))).to_string());
            let piv = xa_air_blk_insts(pblk);
            if (tb.is_none() ||
                fb.is_none() ||
                (tb == fb) ||
                ((!(b == tb)) && (!(b == fb))) ||
                al_truthy(&(xa_air_r20rf_inst_has_blk_p(piv, 0, piv.len(), xa_air_blk_name(bblk).to_string())))) {
                rm0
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
                    rm0
                } else {
                    let x = xa_air_v_op_arg1(nth(0, cas));
                    let k = xa_air_v_op_arg1(nth(1, cas));
                    let old = rm0.get(x);
                    let nr = (if ((cop == "l.ult") && al_truthy(&(is_t)) && (k > 0)) { cons(0, al_wrap((k - 1))) } else { (if ((cop == "l.ule") && al_truthy(&(is_t)) && (k >= 0)) { cons(0, k) } else { (if ((cop == "l.eq") && al_truthy(&(is_t))) { cons(k, k) } else { (if (!pairp(old)) { None } else { (if ((cop == "l.lt") && al_truthy(&(is_t)) && (k > head(old))) { cons(head(old), al_wrap((k - 1))) } else { (if ((cop == "l.lt") && (!al_truthy(&(is_t)))) { cons(k, tail(old)) } else { (if ((cop == "l.le") && al_truthy(&(is_t))) { cons(head(old), k) } else { (if ((cop == "l.le") && (!al_truthy(&(is_t))) && (k < tail(old))) { cons(al_wrap((k + 1)), tail(old)) } else { (if ((cop == "l.ge") && al_truthy(&(is_t))) { cons(k, tail(old)) } else { (if ((cop == "l.ge") && (!al_truthy(&(is_t))) && (k > head(old))) { cons(head(old), al_wrap((k - 1))) } else { (if ((cop == "l.gt") && al_truthy(&(is_t)) && (k < tail(old))) { cons(al_wrap((k + 1)), tail(old)) } else { (if ((cop == "l.gt") && (!al_truthy(&(is_t)))) { cons(head(old), k) } else { None }) }) }) }) }) }) }) }) }) }) }) });
                    if nr.is_none() {
                        rm0
                    } else {
                        map_put(rm0, x, xa_air_r20rf_isect(old, head(nr), tail(nr)))
                    }
                }
            }
        }
    }
}

/// Direct AIR-L text wrapper for `xa-air-opt-r16-inl-leaf-pwf-fns` (tags functions `mod-local` and runs full AIR verifier).
pub fn xa_air_r19_inl_pwf_text(txt: String) -> String {
    let pr = xa_air_parse_str(txt);
    if head(pr).is_none() {
        panic!("{}", tail(pr));
    } else {
        let m = tail(pr);
        let fns = xa_air_r7m_tag_ml(xa_air_mod_funcs(m), None);
        let out = xa_air_opt_r16_inl_leaf_pwf_fns(fns, xa_air_r3_ptw_twins_map(fns));
        let nm = xa_air_mk_mod(xa_air_mod_name(m), xa_air_mod_data(m), out, xa_air_mod_attrs(m));
        let vr = xa_air_verify_mod(nm);
        if al_truthy(&(head(vr))) {
            xa_air_print_mod(nm)
        } else {
            panic!("{}", xa_air_drv_join_errs(nth(1, vr), ""));
        }
    }
}

/// Fail-closed AIR-L module verifier wrapper for unit tests: returns `"OK"` iff `txt` parses and passes `xa-air-verify-mod`.
pub fn xa_air_r19_verify_text(txt: String) -> String {
    let pr = xa_air_parse_str(txt);
    if head(pr).is_none() {
        concat("PARSE-ERR:", tail(pr).to_string())
    } else {
        let vr = xa_air_verify_mod(tail(pr));
        if al_truthy(&(head(vr))) {
            "OK"
        } else {
            concat("VERIFY-ERR:", xa_air_drv_join_errs(nth(1, vr), ""))
        }
    }
}

/// Division rewrite record `(op t u32-p a_hi d-or-nil names-ok)` for `xa-air-opt-kd-div-rw`: d is the constant
/// divisor when interval `rb` is a point, and names-ok is true when none of the multiply-high temporaries
/// `_kdu_q_<dn>`, `_kdu_h_<dn>`, `_kdu_p_<dn>` already names a value in `valtbl` (distinct prefixes and the unique
/// destination `dn` keep the temporaries of different rewrites apart).
pub fn xa_air_opt_kd_drw(opstr: Val, u32_p: Val, ra: Val, rb: Val, dn: Val, valtbl: Val) -> Val {
    let sdn = dn.to_string();
    vec![
        opstr,
        true,
        u32_p,
        tail(ra),
        (if (head(rb) == tail(rb)) { head(rb) } else { None }),
        (
            (!valtbl.is_none()) &&
            (!(valtbl.contains_key(concat("_kdu_q_", sdn)) ||
                valtbl.contains_key(concat("_kdu_h_", sdn)) ||
                valtbl.contains_key(concat("_kdu_p_", sdn))))
        )
    ]
}

/// Range-aware remainder step for `xa-air-opt-kd-step-inst` (state vec: rng loc fold cmp vbits div mul div-rw): a
/// truncating `l.srem`/`l.urem` of a dividend in [0, a_hi] by a divisor in [b_lo >= 1, b_hi] equals the unsigned
/// remainder and lies in [0, min(a_hi, b_hi - 1)], so record that interval (folding the floor sign fix) and mark the
/// instruction for `xa-air-opt-kd-div-rw` (`xa-air-opt-kd-drw`).
pub fn xa_air_opt_kd_rem_st(st: Val, dn: Val, opstr: Val, ra: Val, rb: Val, valtbl: Val) -> Val {
    if (pairp(ra) && pairp(rb) && (head(ra) >= 0) && (head(rb) >= 1)) {
        let bm1 = (tail(rb) - 1);
        let rr = cons(0, (if (tail(ra) < bm1) { tail(ra) } else { bm1 }));
        vec![
            map_put(st[0], dn, rr),
            map_put(st[1], dn, rr),
            st[2],
            st[3],
            st[4],
            st[5],
            st[6],
            map_put(st[7], dn, xa_air_opt_kd_drw(opstr, None, ra, rb, dn, valtbl))
        ]
    } else {
        st
    }
}

/// Smallest shift s in [s, 63] whose magic m = ceil(2^(64+s)/d) fits 64 bits and satisfies x' * (m*d - 2^(64+s)) <
/// 2^(64+s) (`p` = 2^(64+s)) for x' = (floor(xmax/d) + 1)*d - 1 >= xmax, as `(s . m)`, else nil. Then floor(x*m / 2^(64+s))
/// = floor(x/d) for every x in [0, x']: with x = q*d + r and e = m*d - 2^(64+s), x*m / 2^(64+s) = q + (r + x*e / 2^(64+s)) / d
/// and r + x*e / 2^(64+s) < d. Using x' (not xmax) matches the leaf C-ABI check `xa-be-leaf-iv-gm-ineq` exactly.
pub fn xa_air_opt_kd_umagic(d: Val, xmax: Val, s: i64, p: Val) -> Val {
    if (s > 63) {
        None
    } else {
        let m = (al_div(p, d) + (if (al_mod(p, d) == 0) { 0 } else { 1 }));
        let e = ((m * d) - p);
        let xr = (((al_div(xmax, d) + 1) * d) - 1);
        if (m >= 18446744073709551616i128) {
            None
        } else if ((xr * e) < p) {
            cons(s, m)
        } else {
            xa_air_opt_kd_umagic(d, xmax, al_wrap((s + 1)), (p * 2))
        }
    }
}

/// Rewrite one range-proven division `ins` for `xa-air-opt-kd-rw-insts` from `drw` (`xa-air-opt-kd-drw`). A constant
/// non-power-of-two divisor d >= 3 with a bounded magic and free temporary names becomes q = umulh(a, m) [>> s]
/// (rem: a - q*d), returned as a reversed instruction list (no add/shift fixup and no sign fix: the dividend is proven
/// in [0, a_hi]). Otherwise `l.udiv`/`l.urem` with `nz` (plus `u32` for 32-bit quotient operands), or nil if unchanged.
pub fn xa_air_opt_kd_div_rw(ins: Val, opstr: Val, drw: Val) -> Val {
    let dsts = xa_air_inst_dsts(ins);
    let args = xa_air_inst_args(ins);
    let src = xa_air_inst_src(ins);
    let attrs0 = xa_air_inst_attrs(ins);
    let rem_p = ((opstr == "l.srem") || (opstr == "l.urem"));
    let xmax = nth(3, drw);
    let d = nth(4, drw);
    let mg = if (al_truthy(&(nth(5, drw))) &&
            numberp(d) &&
            (!f64p(d)) &&
            (d >= 3) &&
            (xa_air_opt_u64_pow2_exp(d) < 1) &&
            numberp(xmax) &&
            (!f64p(xmax)) &&
            (xmax >= d)) {
        xa_air_opt_kd_umagic(d, xmax, 0, 18446744073709551616i128)
    } else {
        None
    };
    if (numberp(d) &&
        (!f64p(d)) &&
        (d >= 1) &&
        numberp(xmax) &&
        (!f64p(xmax)) &&
        (xmax >= 0) &&
        (xmax < d)) {
        xa_air_mk_inst(
            dsts,
            "l.add",
            vec![
                (if al_truthy(&(rem_p)) { nth(0, args) } else { vec![sym("imm-i"), 0] }),
                vec![sym("imm-i"), 0]
            ],
            xa_air_inst_facts(ins),
            src,
            None
        )
    } else if (!mg.is_none()) {
        let dn = xa_air_v_dst_name(head(dsts)).to_string();
        let a0 = nth(0, args);
        let s = head(mg);
        let fa = xa_air_opt_attrs_del(xa_air_opt_attrs_del(attrs0, "nz"), "u32");
        let qn = (if al_truthy(&(rem_p)) { concat("_kdu_q_", dn) } else { None });
        let q_dsts = (if al_truthy(&(rem_p)) { vec![vec![qn, "i64"]] } else { dsts });
        let hn = concat("_kdu_h_", dn);
        let qi = if (s == 0) {
            vec![
                xa_air_mk_inst(
                    q_dsts,
                    "l.umulh",
                    vec![a0, vec![sym("imm-i"), xa_air_opt_i64_wrap(tail(mg))]],
                    (if al_truthy(&(rem_p)) { None } else { xa_air_inst_facts(ins) }),
                    src,
                    (if al_truthy(&(rem_p)) { None } else { fa })
                )
            ]
        } else {
            vec![
                xa_air_mk_inst(
                    q_dsts,
                    "l.shr",
                    vec![vec![sym("var"), hn], vec![sym("imm-i"), s]],
                    (if al_truthy(&(rem_p)) { None } else { xa_air_inst_facts(ins) }),
                    src,
                    (if al_truthy(&(rem_p)) { None } else { fa })
                ),
                xa_air_mk_inst(
                    vec![vec![hn, "i64"]],
                    "l.umulh",
                    vec![a0, vec![sym("imm-i"), xa_air_opt_i64_wrap(tail(mg))]],
                    None,
                    src,
                    None
                )
            ]
        };
        if (!al_truthy(&(rem_p))) {
            qi
        } else {
            let pn = concat("_kdu_p_", dn);
            cons(
                xa_air_mk_inst(dsts, "l.sub", vec![a0, vec![sym("var"), pn]], xa_air_inst_facts(ins), src, fa),
                cons(
                    xa_air_mk_inst(
                        vec![vec![pn, "i64"]],
                        "l.mul",
                        vec![vec![sym("var"), qn], vec![sym("imm-i"), d]],
                        None,
                        src,
                        None
                    ),
                    qi
                )
            )
        }
    } else {
        let u32_p = nth(2, drw);
        let has_nz = xa_air_opt_tags_has_p(attrs0, "nz");
        let has_u32 = xa_air_opt_tags_has_p(attrs0, "u32");
        if ((opstr == "l.sdiv") ||
            (opstr == "l.srem") ||
            (!al_truthy(&(has_nz))) ||
            (al_truthy(&(u32_p)) && (!al_truthy(&(has_u32))))) {
            let a1 = (if al_truthy(&(has_nz)) { attrs0 } else { xa_air_opt_attrs_set(attrs0, "nz", true) });
            let a2 = if (al_truthy(&(u32_p)) && (!al_truthy(&(has_u32)))) {
                xa_air_opt_attrs_set(a1, "u32", true)
            } else {
                a1
            };
            xa_air_mk_inst(
                dsts,
                (if al_truthy(&(rem_p)) { "l.urem" } else { "l.udiv" }),
                args,
                xa_air_inst_facts(ins),
                src,
                a2
            )
        } else {
            None
        }
    }
}

/// Count of `op` instructions in function `f` of optimized module `m`, or -1 when optimization failed.
// local
fn xa_air_opt_kd_rem_st_n(m: Val, f: Val, op: Val) -> Val {
    if m.is_none() {
        -1
    } else {
        xa_air_opt_loop_st_n(m, f, op)
    }
}

/// True when `xa-air-opt-kd-umagic` finds a magic for (d, xmax) and floor(x*m / 2^(64+s)) = floor(x/d) at each x in xs.
// local
fn xa_air_opt_kd_umagic_ok(d: Val, xmax: Val, xs: Val) -> Val {
    let mg = xa_air_opt_kd_umagic(d, xmax, 0, 18446744073709551616i128);
    if (!mg.is_none()) {
        xa_air_opt_kd_umagic_pts(d, tail(mg), xa_air_opt_kb_pow2(al_wrap((64 + head(mg)))), xs)
    } else {
        None
    }
}

/// True when floor(x*m / p) = floor(x/d) for every x in xs.
// local
fn xa_air_opt_kd_umagic_pts(d: Val, m: Val, p: Val, xs: Val) -> Val {
    if xs.is_none() {
        true
    } else {
        if (al_div((head(xs) * m), p) == al_div(head(xs), d)) {
            xa_air_opt_kd_umagic_pts(d, m, p, tail(xs))
        } else {
            None
        }
    }
}

/// AIR-L self-test for range-proven remainder narrowing and bounded-dividend magic (`xa-air-opt-kd-rem-st`,
/// `xa-air-opt-kd-div-rw`): non-negative `l.srem` by a positive variable divisor becomes `l.urem` with its floor sign
/// fix folded; constant divisors become a fixup-free `l.umulh` sequence; unbounded or negative-divisor forms stay signed.
pub fn xa_air_opt_kd_rem_selftest() -> Val {
    let src = concat("(air-module kr_st\n", "  (func kr_rem_var ((x i64) (y i64)) -> (i64) (attrs (effects div trap) loop-opt)\n", "    (block e ((x i64) (y i64)) (= (m i64) (l.and x (i 4095))) (= (b i64) (l.and y (i 255)))\n", "      (= (d i64) (l.add b (i 1))) (= (r i64) (l.srem m d)) (= (a i64) (l.sar r (i 63)))\n", "      (= (o i64) (l.add r a)) (ret o)))\n", "  (func kr_rem_const ((x i64)) -> (i64) (attrs (effects div trap) loop-opt)\n", "    (block e ((x i64)) (= (m i64) (l.and x (i 4095))) (= (r i64) (l.srem m (i 100)))\n", "      (= (a i64) (l.sar r (i 63))) (= (k i64) (l.and a (i 100))) (= (o i64) (l.add r k)) (ret o)))\n", "  (func kr_div_wide ((x i64)) -> (i64) (attrs (effects div trap) loop-opt)\n", "    (block e ((x i64)) (= (m i64) (l.and x (i 1152921504606846975))) (= (q i64) (l.sdiv m (i 7))) (ret q)))\n", "  (func kr_rem_signed ((x i64)) -> (i64) (attrs (effects div trap) loop-opt)\n", "    (block e ((x i64)) (= (r i64) (l.srem x (i 100))) (ret r)))\n", "  (func kr_rem_negd ((x i64)) -> (i64) (attrs (effects div trap) loop-opt)\n", "    (block e ((x i64)) (= (m i64) (l.and x (i 4095))) (= (r i64) (l.srem m (i -7))) (ret r)))\n", "  (func kr_small ((x i64)) -> (i64) (attrs (effects div trap) loop-opt)\n", "    (block e ((x i64)) (= (m i64) (l.and x (i 63))) (= (r i64) (l.srem m (i 100))) (= (q i64) (l.sdiv m (i 100)))\n", "      (= (o i64) (l.add r q)) (ret o)))\n", "  (func kr_name_clash ((x i64) (_kdu_q_r i64)) -> (i64) (attrs (effects div trap) loop-opt)\n", "    (block e ((x i64) (_kdu_q_r i64)) (= (m i64) (l.and x (i 4095))) (= (r i64) (l.srem m (i 100)))\n", "      (= (o i64) (l.add r _kdu_q_r)) (ret o))))\n");
    let pr = xa_air_parse_str(src);
    if al_truthy(&(xa_air_err_p(pr))) {
        vec![concat("kr-parse: ", tail(pr).to_string())]
    } else {
        let m0 = tail(pr);
        let lo = xa_air_opt_l_mod(m0);
        let m = (if al_truthy(&(xa_air_err_p(lo))) { None } else { tail(lo) });
        let v1 = (if m.is_none() { vec![None, None] } else { xa_air_verify_mod_opts(m, true) });
        xa_air_opt_licm_st_fails(
            vec![
                xa_air_opt_licm_st_check((!head(v1).is_none()), "kr-out-verify"),
                xa_air_opt_licm_st_check(
                    (
                        (xa_air_opt_kd_rem_st_n(m, "kr_rem_var", "l.urem") == 1) &&
                        (
                            (xa_air_opt_kd_rem_st_n(m, "kr_rem_var", "l.srem") == 0) &&
                            (xa_air_opt_kd_rem_st_n(m, "kr_rem_var", "l.sar") == 0)
                        )
                    ),
                    "kr-rem-var-urem-floor-fix-folded"
                ),
                xa_air_opt_licm_st_check(
                    (
                        (xa_air_opt_kd_rem_st_n(m, "kr_rem_const", "l.umulh") == 1) &&
                        (
                            (xa_air_opt_kd_rem_st_n(m, "kr_rem_const", "l.srem") == 0) &&
                            (
                                (xa_air_opt_kd_rem_st_n(m, "kr_rem_const", "l.urem") == 0) &&
                                (
                                    (xa_air_opt_kd_rem_st_n(m, "kr_rem_const", "l.mulh") == 0) &&
                                    (
                                        (xa_air_opt_kd_rem_st_n(m, "kr_rem_const", "l.sar") == 0) &&
                                        (xa_air_opt_kd_rem_st_n(m, "kr_rem_const", "l.shr") == 0)
                                    )
                                )
                            )
                        )
                    ),
                    "kr-rem-const-bounded-magic"
                ),
                xa_air_opt_licm_st_check(
                    (
                        (xa_air_opt_kd_rem_st_n(m, "kr_div_wide", "l.umulh") == 1) &&
                        (
                            (xa_air_opt_kd_rem_st_n(m, "kr_div_wide", "l.sdiv") == 0) &&
                            (
                                (xa_air_opt_kd_rem_st_n(m, "kr_div_wide", "l.udiv") == 0) &&
                                (
                                    (xa_air_opt_kd_rem_st_n(m, "kr_div_wide", "l.sub") == 0) &&
                                    (xa_air_opt_kd_rem_st_n(m, "kr_div_wide", "l.add") == 0)
                                )
                            )
                        )
                    ),
                    "kr-div-wide-fixup-free-magic"
                ),
                xa_air_opt_licm_st_check(
                    (
                        (xa_air_opt_kd_rem_st_n(m, "kr_rem_signed", "l.umulh") == 0) &&
                        (xa_air_opt_kd_rem_st_n(m, "kr_rem_signed", "l.urem") == 0)
                    ),
                    "kr-rem-unbounded-stays-signed"
                ),
                xa_air_opt_licm_st_check(
                    if (xa_air_opt_kd_rem_st_n(m, "kr_name_clash", "l.srem") == 0) {
                        if (xa_air_opt_kd_rem_st_n(m, "kr_name_clash", "l.shr") >= 1) {
                            if (!((xa_air_opt_kd_drw("l.srem", None, cons(0, 9), cons(100, 100), "r", map_put(HashMap::new(), "_kdu_q_r", true))).is_none())) {
                                if (nth(
                                        5,
                                        xa_air_opt_kd_drw("l.srem", None, cons(0, 9), cons(100, 100), "r", map_put(HashMap::new(), "_kdu_q_r", true))
                                    )).is_none() {
                                    nth(
                                        5,
                                        xa_air_opt_kd_drw("l.srem", None, cons(0, 9), cons(100, 100), "r", map_put(HashMap::new(), "x", true))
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
                    },
                    "kr-temp-name-clash-falls-back"
                ),
                xa_air_opt_licm_st_check(
                    (
                        (xa_air_opt_kd_rem_st_n(m, "kr_small", "l.umulh") == 0) &&
                        (
                            (xa_air_opt_kd_rem_st_n(m, "kr_small", "l.mulh") == 0) &&
                            (
                                (xa_air_opt_kd_rem_st_n(m, "kr_small", "l.srem") == 0) &&
                                (
                                    (xa_air_opt_kd_rem_st_n(m, "kr_small", "l.sdiv") == 0) &&
                                    (
                                        (xa_air_opt_kd_rem_st_n(m, "kr_small", "l.urem") == 0) &&
                                        (xa_air_opt_kd_rem_st_n(m, "kr_small", "l.udiv") == 0)
                                    )
                                )
                            )
                        )
                    ),
                    "kr-dividend-below-divisor-folds"
                ),
                xa_air_opt_licm_st_check(
                    {
                        let w63 = 9223372036854775807;
                        if (head(xa_air_opt_kd_umagic(100, 1023, 0, 18446744073709551616i128)) == 0) {
                            if al_truthy(&(xa_air_opt_kd_umagic_ok(100, 1023, vec![0, 99, 100, 101, 1023]))) {
                                if al_truthy(&(xa_air_opt_kd_umagic_ok(7, 1152921504606846975, vec![0, 6, 7, 8, 1152921504606846975]))) {
                                    if al_truthy(&(xa_air_opt_kd_umagic_ok(100, w63, vec![0, 99, 100, (w63 - 1), w63]))) {
                                        if (xa_air_opt_kd_umagic((w63 - 1), w63, 0, 18446744073709551616i128)).is_none() {
                                            if al_truthy(&(xa_air_opt_kd_umagic_ok(3, w63, vec![0, 2, 3, (w63 - 1), w63]))) {
                                                (tail(xa_air_opt_kd_umagic(100, w63, 0, 18446744073709551616i128)) >= 9223372036854775808i128)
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
                    },
                    "kr-umagic-exact-at-bounds"
                ),
                xa_air_opt_licm_st_check(
                    (
                        (xa_air_opt_kd_rem_st_n(m, "kr_rem_negd", "l.umulh") == 0) &&
                        (xa_air_opt_kd_rem_st_n(m, "kr_rem_negd", "l.urem") == 0)
                    ),
                    "kr-rem-neg-divisor-stays-signed"
                )
            ],
            None
        )
    }
}

/// Phi-translation helpers for R17-2 `xa-air-r17sf-blks-rpo` (drops stale entries naming rebound target params).
// local
fn xa_air_r17sf_edge_args(ops: Val, bnm: String) -> Val {
    if ops.is_none() {
        None
    } else if (al_eq(xa_air_v_op_tag(head(ops)), sym("blk-ref")) &&
        (xa_air_v_op_arg1(head(ops)).to_string() == bnm)) {
        xa_air_v_op_arg2(head(ops))
    } else if al_eq(xa_air_v_op_tag(head(ops)), sym("sw-arm")) {
        xa_air_r17sf_edge_args(cons(nth(2, head(ops)), tail(ops)), bnm)
    } else {
        xa_air_r17sf_edge_args(tail(ops), bnm)
    }
}

// local
fn xa_air_r17sf_edge_map(ps: Val, args: Val, m: Val) -> Val {
    if (ps.is_none() || args.is_none()) {
        m
    } else {
        xa_air_r17sf_edge_map(tail(ps), tail(args), if al_eq(xa_air_v_op_tag(head(args)), sym("var")) {
            map_put(m, xa_air_v_op_arg1(head(args)), xa_air_v_param_name(head(ps)))
        } else {
            m
        })
    }
}

// local
fn xa_air_r17sf_xlat_nm(x: Val, em: Val, bps: Val) -> Val {
    if (!stringp(x)) {
        x
    } else if em.contains_key(x) {
        em.get(x)
    } else if (xa_air_r17sp_find_pidx(bps, x, 0) >= 0) {
        sym("stale")
    } else {
        x
    }
}

// local
fn xa_air_r17sf_bp_p(x: Val, bps: Val) -> bool {
    (stringp(x) && (xa_air_r17sp_find_pidx(bps, x, 0) >= 0))
}

// local
fn xa_air_r17sf_xlat_ents(ents: Val, em: Val, bps: Val, acc: Val) -> Val {
    if ents.is_none() {
        reverse(acc)
    } else {
        let e = head(ents);
        let ev = nth(3, e);
        let vv = al_eq(xa_air_v_op_tag(ev), sym("var"));
        let vn = (if al_truthy(&(vv)) { xa_air_v_op_arg1(ev) } else { None });
        let eb1 = xa_air_r17sf_xlat_nm(nth(0, e), em, bps);
        let ei1 = xa_air_r17sf_xlat_nm(nth(1, e), em, bps);
        let ev1 = (if al_truthy(&(vv)) { xa_air_r17sf_xlat_nm(vn, em, bps) } else { None });
        let ne = vec![eb1, ei1, nth(2, e), (if al_truthy(&(vv)) { vec![sym("var"), ev1] } else { ev })];
        let a1 = if (al_eq(eb1, sym("stale")) || al_eq(ei1, sym("stale")) || al_eq(ev1, sym("stale"))) {
            acc
        } else {
            cons(ne, acc)
        };
        let o_ok = (!((ne == e) ||
            al_truthy(&(xa_air_r17sf_bp_p(nth(0, e), bps))) ||
            al_truthy(&(xa_air_r17sf_bp_p(nth(1, e), bps))) ||
            al_truthy(&(xa_air_r17sf_bp_p(vn, bps)))));
        xa_air_r17sf_xlat_ents(tail(ents), em, bps, (if al_truthy(&(o_ok)) { cons(e, a1) } else { a1 }))
    }
}

// local
fn xa_air_r17sf_edge_cnt(ops: Val, bnm: String, k: i64) -> i64 {
    if ops.is_none() {
        k
    } else if (al_eq(xa_air_v_op_tag(head(ops)), sym("blk-ref")) &&
        (xa_air_v_op_arg1(head(ops)).to_string() == bnm)) {
        xa_air_r17sf_edge_cnt(tail(ops), bnm, al_wrap((k + 1)))
    } else if al_eq(xa_air_v_op_tag(head(ops)), sym("sw-arm")) {
        xa_air_r17sf_edge_cnt(cons(nth(2, head(ops)), tail(ops)), bnm, k)
    } else {
        xa_air_r17sf_edge_cnt(tail(ops), bnm, k)
    }
}

pub fn xa_air_r17sf_pred_ents(p: i64, blks: Vec<Val>, bnm: String, bps: Val, out_m: Val) -> Val {
    let pe = out_m.get(p);
    if (pe.is_none() || bps.is_none()) {
        pe
    } else {
        let tm = xa_air_blk_term(al_vec_ref(blks, p));
        let tas = (if tm.is_none() { None } else { xa_air_term_args(tm) });
        if (!(xa_air_r17sf_edge_cnt(tas, bnm, 0) == 1)) {
            None
        } else {
            xa_air_r17sf_xlat_ents(pe, xa_air_r17sf_edge_map(bps, xa_air_r17sf_edge_args(tas, bnm), HashMap::new()), bps, None)
        }
    }
}

/// R17-6: Small Constant-Trip-Count (2..4) Counted-Loop Full Unroller (`xa-air-opt-r17-unroll-const-fn`).
// local
fn xa_air_r17cu_insts_ok_p(iv: Vec<Val>, i: i64, n: i64) -> bool {
    if (i >= n) {
        true
    } else {
        let op = (xa_air_inst_op(al_vec_ref(iv, i))).to_string();
        if ((op == "call") ||
            (op == "call.u") ||
            (op == "call.clo") ||
            (op == "call.ext") ||
            (op == "call.ext.raw") ||
            (op == "tailcall")) {
            None
        } else {
            xa_air_r17cu_insts_ok_p(iv, al_wrap((i + 1)), n)
        }
    }
}

/// BFS interior loop body `B` from `body-b`, stopping at `hbid` (<= 24 blocks, <= 80 insts, call-free).
// local
fn xa_air_r17cu_bfs(wl: Val, blks: Vec<Val>, bi: Val, hbid: i64, exit_b: i64, bset: Val, nb_in: i64, ni: i64) -> Val {
    if wl.is_none() {
        vec![bset, ni]
    } else {
        let b = head(wl);
        if ((b == hbid) || bset.contains_key(b)) {
            xa_air_r17cu_bfs(tail(wl), blks, bi, hbid, exit_b, bset, nb_in, ni)
        } else if ((b == 0) || (b == exit_b) || (nb_in >= 24)) {
            None
        } else {
            let blk = al_vec_ref(blks, b);
            let at = xa_air_blk_attrs(blk);
            let iv = xa_air_blk_insts(blk);
            let n1 = al_wrap((ni + iv.len()));
            let tm = xa_air_blk_term(blk);
            let top = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
            if ((n1 > 80) ||
                al_truthy(&(xa_air_v_has_attr_p(at, "handler"))) ||
                al_truthy(&(xa_air_v_has_attr_p(at, "loop-header"))) ||
                (!(al_truthy(&(xa_air_r17cu_insts_ok_p(iv, 0, iv.len()))))) ||
                (!((top == "jump") ||
                    (top == "br") ||
                    (top == "switch") ||
                    (top == "trap") ||
                    (top == "unreachable")))) {
                None
            } else {
                xa_air_r17cu_bfs(xa_rev_prepend(xa_air_r3db_targs(xa_air_term_args(tm), bi, None), tail(wl)), blks, bi, hbid, exit_b, map_put(bset, b, true), al_wrap((nb_in + 1)), n1)
            }
        }
    }
}

/// Inspect terminator edges of block `b` targeting `hnm`, `body-b`, or `bset`; returns `(list lo lbid largs)` or nil.
// local
fn xa_air_r17cu_scan_ops(ops: Val, b: i64, in_b: Val, hnm: String, body_b: i64, bset: Val, bi: Val, lo: Val, lbid: Val, largs: Val) -> Val {
    if ops.is_none() {
        vec![lo, lbid, largs]
    } else {
        let a = head(ops);
        if al_eq(xa_air_v_op_tag(a), sym("sw-arm")) {
            xa_air_r17cu_scan_ops(cons(nth(2, a), tail(ops)), b, in_b, hnm, body_b, bset, bi, lo, lbid, largs)
        } else if al_eq(xa_air_v_op_tag(a), sym("blk-ref")) {
            let tnm = xa_air_v_op_arg1(a).to_string();
            let tid = bi.get(tnm);
            let ea = xa_air_v_op_arg2(a);
            if (((!al_truthy(&(in_b))) && (!tid.is_none()) && bset.contains_key(tid)) ||
                (al_truthy(&(in_b)) && (!tid.is_none()) && (tid == body_b))) {
                None
            } else if (!(tnm == hnm)) {
                xa_air_r17cu_scan_ops(tail(ops), b, in_b, hnm, body_b, bset, bi, lo, lbid, largs)
            } else if al_truthy(&(in_b)) {
                if ((lbid >= 0) || ea.is_none()) {
                    None
                } else {
                    xa_air_r17cu_scan_ops(tail(ops), b, in_b, hnm, body_b, bset, bi, lo, b, ea)
                }
            } else if (pairp(ea) &&
                al_eq(xa_air_v_op_tag(head(ea)), sym("imm-i")) &&
                al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(head(ea))))) &&
                (xa_air_v_op_arg1(head(ea)) >= -1048576) &&
                (xa_air_v_op_arg1(head(ea)) <= 1048576) &&
                (lo.is_none() || (lo == xa_air_v_op_arg1(head(ea))))) {
                xa_air_r17cu_scan_ops(tail(ops), b, in_b, hnm, body_b, bset, bi, xa_air_v_op_arg1(head(ea)), lbid, largs)
            } else {
                None
            }
        } else {
            xa_air_r17cu_scan_ops(tail(ops), b, in_b, hnm, body_b, bset, bi, lo, lbid, largs)
        }
    }
}

// local
fn xa_air_r17cu_scan_edges(blks: Vec<Val>, b: i64, nb: i64, hbid: i64, hnm: String, body_b: i64, bset: Val, bi: Val, lo: Val, lbid: Val, largs: Val) -> Val {
    if (b >= nb) {
        vec![lo, lbid, largs]
    } else if (b == hbid) {
        xa_air_r17cu_scan_edges(blks, al_wrap((b + 1)), nb, hbid, hnm, body_b, bset, bi, lo, lbid, largs)
    } else {
        let tm = xa_air_blk_term(al_vec_ref(blks, b));
        let in_b = bset.contains_key(b);
        let r = if tm.is_none() {
            vec![lo, lbid, largs]
        } else {
            xa_air_r17cu_scan_ops(xa_air_term_args(tm), b, in_b, hnm, body_b, bset, bi, lo, lbid, largs)
        };
        if r.is_none() {
            None
        } else {
            xa_air_r17cu_scan_edges(blks, al_wrap((b + 1)), nb, hbid, hnm, body_b, bset, bi, nth(0, r), nth(1, r), nth(2, r))
        }
    }
}

// local
fn xa_air_r17cu_add_ps(ps: Val, m: Val) -> Val {
    if ps.is_none() {
        m
    } else {
        xa_air_r17cu_add_ps(tail(ps), map_put(m, xa_air_v_param_name(head(ps)), true))
    }
}

// local
fn xa_air_r17cu_add_ds(ds: Val, m: Val) -> Val {
    if ds.is_none() {
        m
    } else {
        xa_air_r17cu_add_ds(tail(ds), map_put(m, xa_air_v_dst_name(head(ds)), true))
    }
}

// local
fn xa_air_r17cu_add_iv(iv: Vec<Val>, i: i64, n: i64, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        xa_air_r17cu_add_iv(iv, al_wrap((i + 1)), n, xa_air_r17cu_add_ds(xa_air_inst_dsts(al_vec_ref(iv, i)), m))
    }
}

// local
fn xa_air_r17cu_body_defs(blks: Vec<Val>, ks: Val, m: Val) -> Val {
    if ks.is_none() {
        m
    } else {
        let blk = al_vec_ref(blks, head(ks));
        let m1 = xa_air_r17cu_add_ps(xa_air_blk_params(blk), m);
        xa_air_r17cu_body_defs(blks, tail(ks), xa_air_r17cu_add_iv(xa_air_blk_insts(blk), 0, xa_air_blk_insts(blk).len(), m1))
    }
}

// local
fn xa_air_r17cu_ops_free_p(ops: Val, bad_m: Val) -> bool {
    if ops.is_none() {
        true
    } else {
        let a = head(ops);
        let tg = xa_air_v_op_tag(a);
        if al_eq(tg, sym("var")) {
            if bad_m.contains_key(xa_air_v_op_arg1(a)) {
                None
            } else {
                xa_air_r17cu_ops_free_p(tail(ops), bad_m)
            }
        } else if al_eq(tg, sym("blk-ref")) {
            xa_air_r17cu_ops_free_p(xa_append_fast(xa_air_v_op_arg2(a), tail(ops)), bad_m)
        } else if al_eq(tg, sym("sw-arm")) {
            xa_air_r17cu_ops_free_p(cons(nth(2, a), tail(ops)), bad_m)
        } else {
            xa_air_r17cu_ops_free_p(tail(ops), bad_m)
        }
    }
}

// local
fn xa_air_r17cu_iv_free_p(iv: Vec<Val>, i: i64, n: i64, bad_m: Val) -> bool {
    if (i >= n) {
        true
    } else if al_truthy(&(xa_air_r17cu_ops_free_p(xa_air_inst_args(al_vec_ref(iv, i)), bad_m))) {
        xa_air_r17cu_iv_free_p(iv, al_wrap((i + 1)), n, bad_m)
    } else {
        None
    }
}

// local
fn xa_air_r17cu_ext_clean_p(blks: Vec<Val>, b: i64, nb: i64, hbid: i64, bset: Val, bad_m: Val) -> bool {
    if (b >= nb) {
        true
    } else if ((b == hbid) || bset.contains_key(b)) {
        xa_air_r17cu_ext_clean_p(blks, al_wrap((b + 1)), nb, hbid, bset, bad_m)
    } else {
        let blk = al_vec_ref(blks, b);
        let iv = xa_air_blk_insts(blk);
        let tm = xa_air_blk_term(blk);
        if (al_truthy(&(xa_air_r17cu_iv_free_p(iv, 0, iv.len(), bad_m))) &&
            (tm.is_none() || al_truthy(&(xa_air_r17cu_ops_free_p(xa_air_term_args(tm), bad_m))))) {
            xa_air_r17cu_ext_clean_p(blks, al_wrap((b + 1)), nb, hbid, bset, bad_m)
        } else {
            None
        }
    }
}

// local
fn xa_air_r17cu_map_hps(ps: Val, pfx: String, vm: Val) -> Val {
    if ps.is_none() {
        vm
    } else {
        let nm = xa_air_v_param_name(head(ps));
        xa_air_r17cu_map_hps(tail(ps), pfx, map_put(vm, nm, vec![sym("var"), concat(pfx, nm)]))
    }
}

// local
fn xa_air_r17cu_map_ds(ds: Val, pfx: String, vm: Val) -> Val {
    if ds.is_none() {
        vm
    } else {
        let nm = xa_air_v_dst_name(head(ds));
        xa_air_r17cu_map_ds(tail(ds), pfx, map_put(vm, nm, vec![sym("var"), concat(pfx, nm)]))
    }
}

// local
fn xa_air_r17cu_map_iv(iv: Vec<Val>, i: i64, n: i64, pfx: String, vm: Val) -> Val {
    if (i >= n) {
        vm
    } else {
        xa_air_r17cu_map_iv(iv, al_wrap((i + 1)), n, pfx, xa_air_r17cu_map_ds(xa_air_inst_dsts(al_vec_ref(iv, i)), pfx, vm))
    }
}

// local
fn xa_air_r17cu_map_blks(blks: Vec<Val>, ks: Val, pfx: String, vm: Val, bm: Val) -> Val {
    if ks.is_none() {
        cons(vm, bm)
    } else {
        let blk = al_vec_ref(blks, head(ks));
        let bnm = xa_air_blk_name(blk).to_string();
        let vm2 = xa_air_r17cu_map_iv(xa_air_blk_insts(blk), 0, xa_air_blk_insts(blk).len(), pfx, xa_air_r17cu_map_hps(xa_air_blk_params(blk), pfx, vm));
        xa_air_r17cu_map_blks(blks, tail(ks), pfx, vm2, map_put(bm, bnm, concat(pfx, bnm)))
    }
}

// local
fn xa_air_r17cu_iter_maps(blks: Vec<Val>, ks: Val, pfx: String, p0: String, iv_val: i64, hps_rest: Val, vmap: Val, bmap: Val) -> Val {
    xa_air_r17cu_map_blks(blks, ks, pfx, xa_air_r17cu_map_hps(hps_rest, pfx, map_put(vmap, p0, vec![sym("imm-i"), iv_val])), bmap)
}

// local
fn xa_air_r17cu_ren_ps(ps: Val, pfx: String, vm: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        let p = head(ps);
        let nm = concat(pfx, xa_air_v_param_name(p));
        let ty = nth(1, p);
        let np = if (xa_list_len(p) >= 3) {
            vec![nm, ty, xa_air_opt_subst_facts(nth(2, p), vm, None)]
        } else {
            vec![nm, ty]
        };
        xa_air_r17cu_ren_ps(tail(ps), pfx, vm, cons(np, acc))
    }
}

// local
fn xa_air_r17cu_ren_ds(ds: Val, pfx: String, acc: Val) -> Val {
    if ds.is_none() {
        reverse(acc)
    } else {
        let d = head(ds);
        xa_air_r17cu_ren_ds(tail(ds), pfx, cons(vec![concat(pfx, xa_air_v_dst_name(d)), nth(1, d)], acc))
    }
}

// local
fn xa_air_r17cu_ren_iv(iv: Vec<Val>, i: i64, n: i64, pfx: String, vm: Val, acc: Val) -> Val {
    if (i >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let s = xa_air_opt_subst_inst(al_vec_ref(iv, i), vm);
        xa_air_r17cu_ren_iv(iv, al_wrap((i + 1)), n, pfx, vm, cons(
            xa_air_mk_inst(
                xa_air_r17cu_ren_ds(xa_air_inst_dsts(s), pfx, None),
                xa_air_inst_op(s),
                xa_air_inst_args(s),
                xa_air_inst_facts(s),
                xa_air_inst_src(s),
                xa_air_inst_attrs(s)
            ),
            acc
        ))
    }
}

// local
fn xa_air_r17cu_ren_ref(a: Val, bm: Val, hnm: String, next_tgt: String, final_iv: Val) -> Val {
    let tnm = xa_air_v_op_arg1(a).to_string();
    let ea = xa_air_v_op_arg2(a);
    if (tnm == hnm) {
        vec![
            sym("blk-ref"),
            next_tgt,
            (if final_iv.is_none() { tail(ea) } else { cons(vec![sym("imm-i"), final_iv], tail(ea)) })
        ]
    } else if bm.contains_key(tnm) {
        vec![sym("blk-ref"), bm.get(tnm), ea]
    } else {
        a
    }
}

// local
fn xa_air_r17cu_ren_ops(ops: Val, bm: Val, hnm: String, next_tgt: String, final_iv: Val, acc: Val) -> Val {
    if ops.is_none() {
        reverse(acc)
    } else {
        let a = head(ops);
        if al_eq(xa_air_v_op_tag(a), sym("sw-arm")) {
            xa_air_r17cu_ren_ops(tail(ops), bm, hnm, next_tgt, final_iv, cons(
                vec![sym("sw-arm"), nth(1, a), xa_air_r17cu_ren_ref(nth(2, a), bm, hnm, next_tgt, final_iv)],
                acc
            ))
        } else if al_eq(xa_air_v_op_tag(a), sym("blk-ref")) {
            xa_air_r17cu_ren_ops(tail(ops), bm, hnm, next_tgt, final_iv, cons(xa_air_r17cu_ren_ref(a, bm, hnm, next_tgt, final_iv), acc))
        } else {
            xa_air_r17cu_ren_ops(tail(ops), bm, hnm, next_tgt, final_iv, cons(a, acc))
        }
    }
}

// local
fn xa_air_r17cu_clone_iter(blks: Vec<Val>, ks: Val, body_b: i64, hps_rest: Val, pfx: String, vm: Val, bm: Val, hnm: String, next_tgt: String, final_iv: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let b = head(ks);
        let blk = al_vec_ref(blks, b);
        let bnm = bm.get(xa_air_blk_name(blk).to_string());
        let ps = xa_air_r17cu_ren_ps((if (b == body_b) { hps_rest } else { xa_air_blk_params(blk) }), pfx, vm, None);
        let niv = xa_air_r17cu_ren_iv(xa_air_blk_insts(blk), 0, xa_air_blk_insts(blk).len(), pfx, vm, None);
        let tm0 = xa_air_opt_subst_term(xa_air_blk_term(blk), vm);
        let ntm = xa_air_mk_term(
            xa_air_term_op(tm0),
            xa_air_r17cu_ren_ops(xa_air_term_args(tm0), bm, hnm, next_tgt, final_iv, None),
            xa_air_term_src(tm0),
            xa_air_term_attrs(tm0)
        );
        xa_air_r17cu_clone_iter(blks, tail(ks), body_b, hps_rest, pfx, vm, bm, hnm, next_tgt, final_iv, cons(xa_air_mk_blk(0, bnm, ps, niv, ntm, xa_air_blk_attrs(blk)), acc))
    }
}

// local
fn xa_air_r17cu_clone_all(blks: Vec<Val>, ks: Val, body_b: i64, body_nm: String, p0: String, hps_rest: Val, lo: i64, step: i64, k: i64, trip: i64, hnm: String, base_pfx: String, acc: Val) -> Val {
    if (k >= trip) {
        reverse(acc)
    } else {
        let pfx = concat(base_pfx, concat(k.to_string(), "_"));
        let mps = xa_air_r17cu_iter_maps(blks, ks, pfx, p0, al_wrap((lo + al_wrap((k * step)))), hps_rest, HashMap::new(), HashMap::new());
        let last_p = (al_wrap((k + 1)) == trip);
        let next_tgt = if al_truthy(&(last_p)) {
            hnm
        } else {
            concat(base_pfx, concat((al_wrap((k + 1))).to_string(), concat("_", body_nm)))
        };
        let final_iv = (if al_truthy(&(last_p)) { al_wrap((lo + al_wrap((trip * step)))) } else { None });
        xa_air_r17cu_clone_all(blks, ks, body_b, body_nm, p0, hps_rest, lo, step, al_wrap((k + 1)), trip, hnm, base_pfx, xa_air_r17cu_clone_iter(blks, ks, body_b, hps_rest, pfx, head(mps), tail(mps), hnm, next_tgt, final_iv, acc))
    }
}

// local
fn xa_air_r17cu_drop_lh(at: Val, acc: Val) -> Val {
    if at.is_none() {
        reverse(acc)
    } else if (head(at).to_string() == "loop-header") {
        xa_air_r17cu_drop_lh(tail(at), acc)
    } else {
        xa_air_r17cu_drop_lh(tail(at), cons(head(at), acc))
    }
}

// local
fn xa_air_r17cu_rw_outer(blks: Vec<Val>, b: i64, nb: i64, hbid: i64, hnm: String, bset: Val, exit_ref: Val, b0_nm: String, acc: Val) -> Val {
    if (b >= nb) {
        reverse(acc)
    } else {
        if bset.contains_key(b) {
            xa_air_r17cu_rw_outer(blks, al_wrap((b + 1)), nb, hbid, hnm, bset, exit_ref, b0_nm, acc)
        } else if (b == hbid) {
            let blk = al_vec_ref(blks, b);
            xa_air_r17cu_rw_outer(blks, al_wrap((b + 1)), nb, hbid, hnm, bset, exit_ref, b0_nm, cons(
                xa_air_mk_blk(
                    0,
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    vec![],
                    xa_air_mk_term("jump", vec![exit_ref], None, None),
                    xa_air_r17cu_drop_lh(xa_air_blk_attrs(blk), None)
                ),
                acc
            ))
        } else {
            let blk = al_vec_ref(blks, b);
            let tm = xa_air_blk_term(blk);
            let ntm = if tm.is_none() {
                None
            } else {
                xa_air_mk_term(
                    xa_air_term_op(tm),
                    xa_air_r17cu_ren_ops(xa_air_term_args(tm), HashMap::new(), hnm, b0_nm, None, None),
                    xa_air_term_src(tm),
                    xa_air_term_attrs(tm)
                )
            };
            xa_air_r17cu_rw_outer(blks, al_wrap((b + 1)), nb, hbid, hnm, bset, exit_ref, b0_nm, cons(
                xa_air_mk_blk(
                    0,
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
}

/// Find first unrollable small constant-trip-count (2..4) loop header in `b..nb-1` and unroll it, or return `fn`.
// local
fn xa_air_r17cu_try_blks(fn_: Val, blks: Vec<Val>, b: i64, nb: i64, bi: Val, def_m: Val, uid: i64) -> Val {
    if (b >= nb) {
        fn_
    } else {
        let blk = al_vec_ref(blks, b);
        let at = xa_air_blk_attrs(blk);
        let hps = xa_air_blk_params(blk);
        let hiv = xa_air_blk_insts(blk);
        let tm = xa_air_blk_term(blk);
        let tas = (if tm.is_none() { None } else { xa_air_term_args(tm) });
        if ((b == 0) ||
            (!(al_truthy(&(xa_air_v_has_attr_p(at, "loop-header"))))) ||
            al_truthy(&(xa_air_v_has_attr_p(at, "handler"))) ||
            al_truthy(&(xa_air_v_has_attr_p(at, "cold"))) ||
            hps.is_none() ||
            (!(hiv.len() == 1)) ||
            tm.is_none() ||
            (!(xa_air_term_op(tm).to_string() == "br")) ||
            (!(xa_list_len(tas) == 3)) ||
            (!(al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")))) ||
            (!(al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")))) ||
            (!(al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref"))))) {
            xa_air_r17cu_try_blks(fn_, blks, al_wrap((b + 1)), nb, bi, def_m, uid)
        } else {
            let p0 = xa_air_v_param_name(head(hps));
            let p0_ty = (nth(1, head(hps))).to_string();
            let cins = hiv[0];
            let cop = xa_air_inst_op(cins).to_string();
            let cas = xa_air_inst_args(cins);
            let cds = xa_air_inst_dsts(cins);
            let cnm = (if pairp(cds) { xa_air_v_dst_name(head(cds)) } else { "" });
            let is_ge = (cop == "l.ge");
            let is_lt = (cop == "l.lt");
            let cmp_ok = if (p0_ty == "i64") {
                if al_truthy(&((if al_truthy(&(is_ge)) { is_ge } else { is_lt }))) {
                    if (cnm == xa_air_v_op_arg1(nth(0, tas))) {
                        if (xa_list_len(cas) == 2) {
                            if al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var")) {
                                if (xa_air_v_op_arg1(nth(0, cas)) == p0) {
                                    if al_eq(xa_air_v_op_tag(nth(1, cas)), sym("imm-i")) {
                                        if al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, cas))))) {
                                            (xa_air_v_op_arg1(nth(1, cas)) <= 1048576)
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
            if (!al_truthy(&(cmp_ok))) {
                xa_air_r17cu_try_blks(fn_, blks, al_wrap((b + 1)), nb, bi, def_m, uid)
            } else {
                let hi = xa_air_v_op_arg1(nth(1, cas));
                let hnm = xa_air_blk_name(blk).to_string();
                let exit_ref = (if al_truthy(&(is_ge)) { nth(1, tas) } else { nth(2, tas) });
                let body_ref = (if al_truthy(&(is_ge)) { nth(2, tas) } else { nth(1, tas) });
                let exit_b = bi.get(xa_air_v_op_arg1(exit_ref).to_string());
                let body_b = bi.get(xa_air_v_op_arg1(body_ref).to_string());
                let ok_t = if (!exit_b.is_none()) {
                    if (!body_b.is_none()) {
                        if (!(exit_b == b)) {
                            if (!(body_b == b)) {
                                if (!(exit_b == body_b)) {
                                    if xa_air_v_op_arg2(body_ref).is_none() {
                                        if (xa_air_blk_params(al_vec_ref(blks, body_b))).is_none() {
                                            xa_air_r17cu_ops_free_p(vec![exit_ref], map_put(HashMap::new(), cnm, true))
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
                let bf = if al_truthy(&(ok_t)) {
                    xa_air_r17cu_bfs(vec![body_b], blks, bi, b, exit_b, HashMap::new(), 0, 0)
                } else {
                    None
                };
                if bf.is_none() {
                    xa_air_r17cu_try_blks(fn_, blks, al_wrap((b + 1)), nb, bi, def_m, uid)
                } else {
                    let bset = nth(0, bf);
                    let er = xa_air_r17cu_scan_edges(blks, 0, nb, b, hnm, body_b, bset, bi, None, -1, None);
                    let lo = (if er.is_none() { None } else { nth(0, er) });
                    let lbid = (if er.is_none() { -1 } else { nth(1, er) });
                    let largs = (if er.is_none() { None } else { nth(2, er) });
                    let step = if ((!lo.is_none()) &&
                            (lbid >= 0) &&
                            ((xa_air_term_op(xa_air_blk_term(al_vec_ref(blks, lbid)))).to_string() == "jump") &&
                            (xa_list_len(largs) == xa_list_len(hps)) &&
                            al_eq(xa_air_v_op_tag(head(largs)), sym("var"))) {
                        {
                            let sins = def_m.get(xa_air_v_op_arg1(head(largs)));
                            let sop = (if sins.is_none() { "" } else { xa_air_inst_op(sins).to_string() });
                            let sas = (if sins.is_none() { None } else { xa_air_inst_args(sins) });
                            if ((sop == "l.add") &&
                                (xa_list_len(sas) == 2) &&
                                al_eq(xa_air_v_op_tag(nth(0, sas)), sym("var")) &&
                                (xa_air_v_op_arg1(nth(0, sas)) == p0) &&
                                al_eq(xa_air_v_op_tag(nth(1, sas)), sym("imm-i")) &&
                                al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, sas)))))) {
                                xa_air_v_op_arg1(nth(1, sas))
                            } else if ((sop == "l.add") &&
                                (xa_list_len(sas) == 2) &&
                                al_eq(xa_air_v_op_tag(nth(1, sas)), sym("var")) &&
                                (xa_air_v_op_arg1(nth(1, sas)) == p0) &&
                                al_eq(xa_air_v_op_tag(nth(0, sas)), sym("imm-i")) &&
                                al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(0, sas)))))) {
                                xa_air_v_op_arg1(nth(0, sas))
                            } else {
                                0
                            }
                        }
                    } else {
                        0
                    };
                    let trip = if ((step > 0) && (step <= 64) && (lo < hi)) {
                        al_wrap((al_div(al_wrap((al_wrap((hi - lo)) - 1)), step) + 1))
                    } else {
                        0
                    };
                    let ks = map_keys(bset);
                    let bdefs = if ((trip >= 2) && (trip <= 4)) {
                        xa_air_r17cu_body_defs(blks, ks, map_put(HashMap::new(), cnm, true))
                    } else {
                        None
                    };
                    if (bdefs.is_none() ||
                        (!(al_truthy(&(xa_air_r17cu_ext_clean_p(blks, 0, nb, b, bset, bdefs))))) ||
                        (!(al_truthy(&(xa_air_r17cu_ext_clean_p(blks, 0, nb, b, HashMap::new(), map_put(HashMap::new(), cnm, true)))))) ||
                        (!(al_truthy(&(xa_air_r2u_facts_clean_p(fn_, blks, map_put(HashMap::new(), p0, vec![sym("imm-i"), lo]))))))) {
                        xa_air_r17cu_try_blks(fn_, blks, al_wrap((b + 1)), nb, bi, def_m, uid)
                    } else {
                        let body_nm = (xa_air_blk_name(al_vec_ref(blks, body_b))).to_string();
                        let base_pfx = xa_air_r17cu_fresh_pfx(concat("_cu", uid.to_string(), "_"), body_nm, bi, xa_air_fn_valtbl(fn_), 0);
                        let clones = xa_air_r17cu_clone_all(blks, ks, body_b, body_nm, p0, tail(hps), lo, step, 0, trip, hnm, base_pfx, None);
                        let outer = xa_air_r17cu_rw_outer(blks, 0, nb, b, hnm, bset, exit_ref, concat(base_pfx, concat("0_", body_nm)), None);
                        xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn_, xa_air_list_to_vec(xa_append_fast(outer, clones))))
                    }
                }
            }
        }
    }
}

// local
fn xa_air_r17cu_fresh_pfx(stem: String, body_nm: String, bi: Val, vt: Val, k: i64) -> String {
    let pfx = concat(stem, concat(k.to_string(), "_"));
    let probe = concat(pfx, concat("0_", body_nm));
    if (bi.contains_key(probe) || vt.contains_key(probe)) {
        xa_air_r17cu_fresh_pfx(stem, body_nm, bi, vt, al_wrap((k + 1)))
    } else {
        pfx
    }
}

// local
fn xa_air_r17cu_rounds(fn_: Val, rem: i64, uid: i64) -> Val {
    if (rem <= 0) {
        fn_
    } else {
        let blks = xa_air_fn_blocks(fn_);
        let nb = blks.len();
        let f1 = xa_air_r17cu_try_blks(fn_, blks, 1, nb, xa_air_fn_blkidx(fn_), nth(
            0,
            xa_air_r1_scan_blks(blks, 0, nb, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new())
        ), uid);
        if al_eq(f1, fn_) {
            fn_
        } else {
            xa_air_r17cu_rounds(f1, al_wrap((rem - 1)), al_wrap((uid + 1)))
        }
    }
}

/// Unroll up to 8 small constant-trip-count (`2..4`) counted loops in `fn` (skipped on `opt-size`).
pub fn xa_air_opt_r17_unroll_const_fn(fn_: Val) -> Val {
    if ((!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) ||
        al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(fn_), "opt-size")))) {
        fn_
    } else {
        xa_air_r17cu_rounds(fn_, 8, 0)
    }
}

/// Extract the known tagged-fixnum `i64` bit word of `val` operand `op` via `def-m`, or nil.
// local
fn xa_air_r17us_fix_word(op: Val, def_m: Val) -> Val {
    if (!(al_eq(xa_air_v_op_tag(op), sym("var")))) {
        None
    } else {
        let ins = def_m.get(xa_air_v_op_arg1(op));
        let iop = (if ins.is_none() { "" } else { xa_air_inst_op(ins).to_string() });
        let ias = (if ins.is_none() { None } else { xa_air_inst_args(ins) });
        if ((iop == "l.fix.word") && (xa_list_len(ias) == 1)) {
            nth(0, ias)
        } else if ((iop == "h.const") &&
            (xa_list_len(ias) == 1) &&
            al_eq(xa_air_v_op_tag(nth(0, ias)), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(0, ias))))) &&
            (xa_air_v_op_arg1(nth(0, ias)) >= -1048576) &&
            (xa_air_v_op_arg1(nth(0, ias)) <= 1048576)) {
            vec![sym("imm-i"), al_wrap((xa_air_v_op_arg1(nth(0, ias)) << 3))]
        } else {
            None
        }
    }
}

/// Step 1: hoist untagged `i64` select alongside `val` `(l.select c a b)` and map `(l.val.bits v_sel) -> _r17us_`.
// local
fn xa_air_r17us_hoist_iv(iv: Vec<Val>, i: i64, n: i64, def_m: Val, vt: Val, sel_w: Val, sub_m: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        vec![(if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { iv }), sel_w, sub_m, chg]
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let ds = xa_air_inst_dsts(ins);
        if ((op == "l.select") &&
            (xa_list_len(as_) == 3) &&
            pairp(ds) &&
            tail(ds).is_none() &&
            ((nth(1, head(ds))).to_string() == "val") &&
            xa_air_inst_attrs(ins).is_none()) {
            let wa = xa_air_r17us_fix_word(nth(1, as_), def_m);
            let wb = (if wa.is_none() { None } else { xa_air_r17us_fix_word(nth(2, as_), def_m) });
            let dnm = xa_air_v_dst_name(head(ds));
            if (wb.is_none() || sel_w.contains_key(dnm)) {
                xa_air_r17us_hoist_iv(iv, al_wrap((i + 1)), n, def_m, vt, sel_w, sub_m, cons(ins, acc), chg)
            } else {
                let wnm = xa_air_opt_loop_fresh_blk("_r17us_", dnm, 0, vt, HashMap::new());
                let wins = xa_air_mk_inst(vec![vec![wnm, "i64"]], "l.select", vec![nth(0, as_), wa, wb], None, None, None);
                xa_air_r17us_hoist_iv(iv, al_wrap((i + 1)), n, def_m, vt, map_put(sel_w, dnm, wnm), sub_m, cons(wins, cons(ins, acc)), true)
            }
        } else if ((op == "l.val.bits") &&
            (xa_list_len(as_) == 1) &&
            pairp(ds) &&
            tail(ds).is_none() &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            xa_air_inst_facts(ins).is_none() &&
            xa_air_inst_attrs(ins).is_none()) {
            let v = xa_air_v_op_arg1(nth(0, as_));
            let fw = if sel_w.contains_key(v) {
                vec![sym("var"), sel_w.get(v)]
            } else {
                xa_air_r17us_fix_word(nth(0, as_), def_m)
            };
            if fw.is_none() {
                xa_air_r17us_hoist_iv(iv, al_wrap((i + 1)), n, def_m, vt, sel_w, sub_m, cons(ins, acc), chg)
            } else {
                xa_air_r17us_hoist_iv(iv, al_wrap((i + 1)), n, def_m, vt, sel_w, map_put(sub_m, xa_air_v_dst_name(head(ds)), fw), acc, true)
            }
        } else {
            xa_air_r17us_hoist_iv(iv, al_wrap((i + 1)), n, def_m, vt, sel_w, sub_m, cons(ins, acc), chg)
        }
    }
}

// local
fn xa_air_r17us_hoist_blks(rpo: Val, blks: Vec<Val>, def_m: Val, vt: Val, sel_w: Val, sub_m: Val, edits: Val, chg: Val) -> Val {
    if rpo.is_none() {
        vec![xa_air_r2_apply_edits(blks, 0, blks.len(), edits, None), sub_m, chg]
    } else {
        let b = head(rpo);
        let blk = al_vec_ref(blks, b);
        let iv = xa_air_blk_insts(blk);
        let r = xa_air_r17us_hoist_iv(iv, 0, iv.len(), def_m, vt, sel_w, HashMap::new(), None, None);
        let bchg = nth(3, r);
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
        let sm1 = if ((nth(2, r)).len() == 0) {
            sub_m
        } else {
            xa_air_r2m_merge_map(map_keys(nth(2, r)), nth(2, r), sub_m)
        };
        xa_air_r17us_hoist_blks(tail(rpo), blks, def_m, vt, nth(1, r), sm1, edits1, (if al_truthy(&(chg)) { chg } else { bchg }))
    }
}

/// Helper: match `(var v)` mapped in `unsc-m` (`v -> (unscaled-var . (lo . hi))`) OR `(imm-i 8*K)`.
// local
fn xa_air_r17us_unsc_op(op: Val, unsc_m: Val) -> Val {
    if (al_eq(xa_air_v_op_tag(op), sym("imm-i")) &&
        al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(op)))) &&
        ((xa_air_v_op_arg1(op) & 7) == 0) &&
        (xa_air_v_op_arg1(op) >= -8388608) &&
        (xa_air_v_op_arg1(op) <= 8388608)) {
        let k = (xa_air_v_op_arg1(op) >> 3);
        vec![vec![sym("imm-i"), k], k, k]
    } else if (al_eq(xa_air_v_op_tag(op), sym("var")) && unsc_m.contains_key(xa_air_v_op_arg1(op))) {
        unsc_m.get(xa_air_v_op_arg1(op))
    } else {
        None
    }
}

/// Step 2: unscale `shl 3` chains (`l.add 8*D`, `l.gt 8*C`, `l.select 8*K`, `l.sar 3`), CSE duplicate `l.select`,
/// and track exact `[lo, hi]` intervals to fold provably-true `l.ge _ -2^31` & `sext(trunc(v)) == v` branches.
// local
fn xa_air_r17us_unsc_iv(iv: Vec<Val>, i: i64, n: i64, vt: Val, unsc_m: Val, rng_m: Val, gt_m: Val, tru_m: Val, sel_m: Val, sub_m: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        vec![
            (if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { iv }),
            unsc_m,
            rng_m,
            gt_m,
            tru_m,
            sel_m,
            sub_m,
            chg
        ]
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let ds = xa_air_inst_dsts(ins);
        let dnm = (if (pairp(ds) && tail(ds).is_none()) { xa_air_v_dst_name(head(ds)) } else { "" });
        let d64 = ((!(dnm == "")) && ((nth(1, head(ds))).to_string() == "i64"));
        if ((op == "l.sext") &&
            (xa_list_len(as_) == 2) &&
            al_truthy(&(d64)) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
            ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "i64") &&
            ((xa_air_v_op_type(nth(1, as_), vt)).to_string() == "i32")) {
            let rm1 = map_put(rng_m, dnm, cons(-2147483648, 2147483647));
            let rm2 = if (al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
                    rng_m.contains_key(concat("tr:", xa_air_v_op_arg1(nth(1, as_))))) {
                map_put(rm1, concat("sx:", dnm), rng_m.get(concat("tr:", xa_air_v_op_arg1(nth(1, as_)))))
            } else {
                rm1
            };
            xa_air_r17us_unsc_iv(iv, al_wrap((i + 1)), n, vt, unsc_m, rm2, gt_m, tru_m, sel_m, sub_m, cons(ins, acc), chg)
        } else if ((op == "l.shl") &&
            (xa_list_len(as_) == 2) &&
            al_truthy(&(d64)) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == 3) &&
            rng_m.contains_key(xa_air_v_op_arg1(nth(0, as_))) &&
            al_truthy(&({
                let rg = rng_m.get(xa_air_v_op_arg1(nth(0, as_)));
                ((head(rg) >= -1152921504606846976) && (tail(rg) <= 1152921504606846975))
            }))) {
            let rg = rng_m.get(xa_air_v_op_arg1(nth(0, as_)));
            let lo = head(rg);
            let hi = tail(rg);
            let rm1 = if ((lo >= 0) && (hi <= 67108864)) {
                map_put(rng_m, dnm, cons(al_wrap((lo << 3)), al_wrap((hi << 3))))
            } else {
                rng_m
            };
            xa_air_r17us_unsc_iv(iv, al_wrap((i + 1)), n, vt, map_put(unsc_m, dnm, vec![nth(0, as_), lo, hi]), rm1, gt_m, tru_m, sel_m, sub_m, cons(ins, acc), chg)
        } else if ((op == "l.shl") &&
            (xa_list_len(as_) == 2) &&
            al_truthy(&(d64)) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == 6) &&
            xa_air_inst_facts(ins).is_none() &&
            rng_m.contains_key(xa_air_v_op_arg1(nth(0, as_))) &&
            (head(rng_m.get(xa_air_v_op_arg1(nth(0, as_)))) >= -2147483648) &&
            (tail(rng_m.get(xa_air_v_op_arg1(nth(0, as_)))) <= 2147483647)) {
            let s3 = xa_air_opt_loop_fresh_blk("_r17s3_", dnm, 0, vt, HashMap::new());
            let i3 = xa_air_mk_inst(
                vec![vec![s3, "i64"]],
                "l.shl",
                vec![nth(0, as_), vec![sym("imm-i"), 3]],
                None,
                None,
                None
            );
            let v0 = xa_air_v_op_arg1(nth(0, as_));
            let rg = rng_m.get(v0);
            let lo3 = al_wrap((head(rg) << 3));
            let hi3 = al_wrap((tail(rg) << 3));
            xa_air_r17us_unsc_iv(iv, al_wrap((i + 1)), n, vt, map_put(unsc_m, dnm, vec![vec![sym("var"), s3], lo3, hi3]), map_put(rng_m, s3, cons(lo3, hi3)), gt_m, tru_m, sel_m, sub_m, cons(ins, cons(i3, acc)), true)
        } else if ((op == "l.add") &&
            (xa_list_len(as_) == 2) &&
            al_truthy(&(d64)) &&
            xa_air_inst_facts(ins).is_none() &&
            ((al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                    unsc_m.contains_key(xa_air_v_op_arg1(nth(0, as_))) &&
                    al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i"))) ||
                (al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
                    unsc_m.contains_key(xa_air_v_op_arg1(nth(1, as_))) &&
                    al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-i"))))) {
            let v0p = al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var"));
            let vnm = xa_air_v_op_arg1((if al_truthy(&(v0p)) { nth(0, as_) } else { nth(1, as_) }));
            let k8 = xa_air_v_op_arg1((if al_truthy(&(v0p)) { nth(1, as_) } else { nth(0, as_) }));
            let ui = unsc_m.get(vnm);
            if (al_truthy(&(xa_air_s3_fixnum_p(k8))) &&
                ((k8 & 7) == 0) &&
                (k8 >= -8192) &&
                (k8 <= 8192) &&
                (nth(1, ui) >= -1099511627776) &&
                (nth(2, ui) <= 1099511627776)) {
                let d = (k8 >> 3);
                let lo1 = (nth(1, ui) + d);
                let hi1 = (nth(2, ui) + d);
                let unm = xa_air_opt_loop_fresh_blk("_r17ua_", dnm, 0, vt, HashMap::new());
                let uins = xa_air_mk_inst(
                    vec![vec![unm, "i64"]],
                    "l.add",
                    vec![nth(0, ui), vec![sym("imm-i"), d]],
                    None,
                    None,
                    None
                );
                xa_air_r17us_unsc_iv(iv, al_wrap((i + 1)), n, vt, map_put(unsc_m, dnm, vec![vec![sym("var"), unm], lo1, hi1]), map_put(rng_m, unm, cons(lo1, hi1)), gt_m, tru_m, sel_m, sub_m, cons(ins, cons(uins, acc)), true)
            } else {
                xa_air_r17us_unsc_iv(iv, al_wrap((i + 1)), n, vt, unsc_m, rng_m, gt_m, tru_m, sel_m, sub_m, cons(ins, acc), chg)
            }
        } else if ((op == "l.add") &&
            (xa_list_len(as_) == 2) &&
            al_truthy(&(d64)) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            rng_m.contains_key(xa_air_v_op_arg1(nth(0, as_))) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_))))) &&
            (xa_air_v_op_arg1(nth(1, as_)) >= -1024) &&
            (xa_air_v_op_arg1(nth(1, as_)) <= 1024) &&
            al_truthy(&({
                let rg = rng_m.get(xa_air_v_op_arg1(nth(0, as_)));
                ((head(rg) >= -4611686018427387904) && (tail(rg) <= 4611686018427387903))
            }))) {
            let rg = rng_m.get(xa_air_v_op_arg1(nth(0, as_)));
            let d = xa_air_v_op_arg1(nth(1, as_));
            xa_air_r17us_unsc_iv(iv, al_wrap((i + 1)), n, vt, unsc_m, map_put(rng_m, dnm, cons((head(rg) + d), (tail(rg) + d))), gt_m, tru_m, sel_m, sub_m, cons(ins, acc), chg)
        } else if ((op == "l.gt") &&
            (xa_list_len(as_) == 2) &&
            (!(dnm == "")) &&
            xa_air_inst_facts(ins).is_none() &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            ((xa_air_v_op_type(nth(0, as_), vt)).to_string() == "i64") &&
            unsc_m.contains_key(xa_air_v_op_arg1(nth(0, as_))) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_))))) &&
            ((xa_air_v_op_arg1(nth(1, as_)) & 7) == 0) &&
            (xa_air_v_op_arg1(nth(1, as_)) >= -8388608) &&
            (xa_air_v_op_arg1(nth(1, as_)) <= 8388608)) {
            let vnm = xa_air_v_op_arg1(nth(0, as_));
            let ui = unsc_m.get(vnm);
            let c = (xa_air_v_op_arg1(nth(1, as_)) >> 3);
            let nins = xa_air_mk_inst(
                ds,
                "l.gt",
                vec![nth(0, ui), vec![sym("imm-i"), c]],
                None,
                xa_air_inst_src(ins),
                None
            );
            let unm = if al_eq(xa_air_v_op_tag(nth(0, ui)), sym("var")) {
                xa_air_v_op_arg1(nth(0, ui))
            } else {
                vnm
            };
            xa_air_r17us_unsc_iv(iv, al_wrap((i + 1)), n, vt, unsc_m, rng_m, map_put(map_put(gt_m, dnm, cons(vnm, c)), concat("u:", dnm), cons(unm, c)), tru_m, sel_m, sub_m, cons(nins, acc), true)
        } else if ((op == "l.select") &&
            (xa_list_len(as_) == 3) &&
            al_truthy(&(d64)) &&
            xa_air_inst_facts(ins).is_none()) {
            let ua = xa_air_r17us_unsc_op(nth(1, as_), unsc_m);
            let ub = xa_air_r17us_unsc_op(nth(2, as_), unsc_m);
            let a_op = if (al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
                    sub_m.contains_key(xa_air_v_op_arg1(nth(1, as_)))) {
                sub_m.get(xa_air_v_op_arg1(nth(1, as_)))
            } else {
                nth(1, as_)
            };
            let b_op = if (al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var")) &&
                    sub_m.contains_key(xa_air_v_op_arg1(nth(2, as_)))) {
                sub_m.get(xa_air_v_op_arg1(nth(2, as_)))
            } else {
                nth(2, as_)
            };
            let ckey = vec![nth(0, as_), a_op, b_op];
            if sel_m.contains_key(ckey) {
                let hit = sel_m.get(ckey);
                let hn = head(hit);
                let hr = tail(hit);
                xa_air_r17us_unsc_iv(iv, al_wrap((i + 1)), n, vt, unsc_m, (if hr.is_none() { rng_m } else { map_put(rng_m, dnm, hr) }), gt_m, tru_m, sel_m, map_put(sub_m, dnm, vec![sym("var"), hn]), acc, true)
            } else if ((!ua.is_none()) && (!ub.is_none())) {
                let gi = if al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) {
                    gt_m.get(xa_air_v_op_arg1(nth(0, as_)))
                } else {
                    None
                };
                let b_hi = if ((!gi.is_none()) &&
                        al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var")) &&
                        (head(gi) == xa_air_v_op_arg1(nth(2, as_))) &&
                        (tail(gi) < nth(2, ub))) {
                    tail(gi)
                } else {
                    nth(2, ub)
                };
                let lo = (if (nth(1, ua) < nth(1, ub)) { nth(1, ua) } else { nth(1, ub) });
                let hi = (if (nth(2, ua) > b_hi) { nth(2, ua) } else { b_hi });
                let unm = xa_air_opt_loop_fresh_blk("_r17ue_", dnm, 0, vt, HashMap::new());
                let ukey = vec![nth(0, as_), nth(0, ua), nth(0, ub)];
                let uins = xa_air_mk_inst(
                    vec![vec![unm, "i64"]],
                    "l.select",
                    vec![nth(0, as_), nth(0, ua), nth(0, ub)],
                    None,
                    None,
                    None
                );
                xa_air_r17us_unsc_iv(iv, al_wrap((i + 1)), n, vt, map_put(unsc_m, dnm, vec![vec![sym("var"), unm], lo, hi]), map_put(rng_m, unm, cons(lo, hi)), gt_m, tru_m, map_put(sel_m, ukey, cons(unm, cons(lo, hi))), sub_m, cons(ins, cons(uins, acc)), true)
            } else if (al_eq(xa_air_v_op_tag(a_op), sym("imm-i")) &&
                al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a_op)))) &&
                al_eq(xa_air_v_op_tag(b_op), sym("var")) &&
                rng_m.contains_key(xa_air_v_op_arg1(b_op))) {
                let ka = xa_air_v_op_arg1(a_op);
                let bn = xa_air_v_op_arg1(b_op);
                let br = rng_m.get(bn);
                let gi = if al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) {
                    gt_m.get(concat("u:", xa_air_v_op_arg1(nth(0, as_))))
                } else {
                    None
                };
                let b_hi = if ((!gi.is_none()) && (head(gi) == bn) && (tail(gi) < tail(br))) {
                    tail(gi)
                } else {
                    tail(br)
                };
                let lo = (if (ka < head(br)) { ka } else { head(br) });
                let hi = (if (ka > b_hi) { ka } else { b_hi });
                xa_air_r17us_unsc_iv(iv, al_wrap((i + 1)), n, vt, unsc_m, map_put(rng_m, dnm, cons(lo, hi)), gt_m, tru_m, map_put(sel_m, ckey, cons(dnm, cons(lo, hi))), sub_m, cons(ins, acc), chg)
            } else {
                xa_air_r17us_unsc_iv(iv, al_wrap((i + 1)), n, vt, unsc_m, rng_m, gt_m, tru_m, sel_m, sub_m, cons(ins, acc), chg)
            }
        } else if ((op == "l.sar") &&
            (xa_list_len(as_) == 2) &&
            al_truthy(&(d64)) &&
            xa_air_inst_facts(ins).is_none() &&
            xa_air_inst_attrs(ins).is_none() &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            unsc_m.contains_key(xa_air_v_op_arg1(nth(0, as_))) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == 3)) {
            let ui = unsc_m.get(xa_air_v_op_arg1(nth(0, as_)));
            xa_air_r17us_unsc_iv(iv, al_wrap((i + 1)), n, vt, unsc_m, map_put(rng_m, dnm, cons(nth(1, ui), nth(2, ui))), gt_m, tru_m, sel_m, map_put(sub_m, dnm, nth(0, ui)), acc, true)
        } else if ((op == "l.ult") &&
            (xa_list_len(as_) == 2) &&
            (!(dnm == "")) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            ((xa_air_v_op_type(nth(0, as_), vt)).to_string() == "i64") &&
            rng_m.contains_key(xa_air_v_op_arg1(nth(0, as_))) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_))))) &&
            (xa_air_v_op_arg1(nth(1, as_)) > 0) &&
            al_truthy(&({
                let rg = rng_m.get(xa_air_v_op_arg1(nth(0, as_)));
                ((head(rg) >= 0) && (tail(rg) < xa_air_v_op_arg1(nth(1, as_))))
            }))) {
            xa_air_r17us_unsc_iv(iv, al_wrap((i + 1)), n, vt, unsc_m, rng_m, gt_m, map_put(tru_m, dnm, true), sel_m, sub_m, cons(ins, acc), chg)
        } else if ((op == "l.ge") &&
            (xa_list_len(as_) == 2) &&
            (!(dnm == "")) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            ((xa_air_v_op_type(nth(0, as_), vt)).to_string() == "i64") &&
            rng_m.contains_key(xa_air_v_op_arg1(nth(0, as_))) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == -2147483648) &&
            (head(rng_m.get(xa_air_v_op_arg1(nth(0, as_)))) >= -2147483648)) {
            xa_air_r17us_unsc_iv(iv, al_wrap((i + 1)), n, vt, unsc_m, rng_m, gt_m, map_put(tru_m, dnm, true), sel_m, sub_m, cons(ins, acc), chg)
        } else if ((op == "l.trunc") &&
            (xa_list_len(as_) == 2) &&
            (!(dnm == "")) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
            ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "i32") &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            ((xa_air_v_op_type(nth(1, as_), vt)).to_string() == "i64") &&
            rng_m.contains_key(xa_air_v_op_arg1(nth(1, as_))) &&
            (head(rng_m.get(xa_air_v_op_arg1(nth(1, as_)))) >= -2147483648) &&
            (tail(rng_m.get(xa_air_v_op_arg1(nth(1, as_)))) <= 2147483647)) {
            xa_air_r17us_unsc_iv(iv, al_wrap((i + 1)), n, vt, unsc_m, map_put(rng_m, concat("tr:", dnm), xa_air_v_op_arg1(nth(1, as_))), gt_m, tru_m, sel_m, sub_m, cons(ins, acc), chg)
        } else if ((op == "l.eq") &&
            (xa_list_len(as_) == 2) &&
            (!(dnm == "")) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            al_truthy(&({
                let s0 = rng_m.get(concat("sx:", xa_air_v_op_arg1(nth(0, as_))));
                let s1 = rng_m.get(concat("sx:", xa_air_v_op_arg1(nth(1, as_))));
                (
                    ((!s0.is_none()) && (s0 == xa_air_v_op_arg1(nth(1, as_)))) ||
                    ((!s1.is_none()) && (s1 == xa_air_v_op_arg1(nth(0, as_))))
                )
            }))) {
            xa_air_r17us_unsc_iv(iv, al_wrap((i + 1)), n, vt, unsc_m, rng_m, gt_m, map_put(tru_m, dnm, true), sel_m, sub_m, cons(ins, acc), chg)
        } else {
            xa_air_r17us_unsc_iv(iv, al_wrap((i + 1)), n, vt, unsc_m, rng_m, gt_m, tru_m, sel_m, sub_m, cons(ins, acc), chg)
        }
    }
}

/// Seed `rng-m` at block `b` from its immediate-dominator's `br (l.ult x:i64 C) b _` edge (`0 <= x <= C - 1`) when `b` has sole pred `sp`.
// local
fn xa_air_r17us_seed_br_rng(b: i64, sp: i64, blks: Vec<Val>, bi: Val, preds_m: Val, def_m: Val, vt: Val, ir: Val) -> Val {
    let ps = preds_m.get(b);
    if (!((sp >= 0) && pairp(ps) && tail(ps).is_none() && (head(ps) == sp))) {
        ir
    } else {
        let tm = xa_air_blk_term(al_vec_ref(blks, sp));
        let tas = (if tm.is_none() { None } else { xa_air_term_args(tm) });
        if (tm.is_none() ||
            (!(xa_air_term_op(tm).to_string() == "br")) ||
            (!(xa_list_len(tas) == 3)) ||
            (!(al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")))) ||
            (!(al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")))) ||
            (!(al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref"))))) {
            ir
        } else {
            let tb = bi.get((xa_air_v_op_arg1(nth(1, tas))).to_string());
            let fb = bi.get((xa_air_v_op_arg1(nth(2, tas))).to_string());
            let cins = def_m.get(xa_air_v_op_arg1(nth(0, tas)));
            let cop = (if cins.is_none() { "" } else { xa_air_inst_op(cins).to_string() });
            let cas = (if cins.is_none() { None } else { xa_air_inst_args(cins) });
            if ((cop == "l.ult") &&
                (xa_list_len(cas) == 2) &&
                (!tb.is_none()) &&
                (tb == b) &&
                (!(tb == fb)) &&
                al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var")) &&
                ((xa_air_v_op_type(nth(0, cas), vt)).to_string() == "i64") &&
                al_eq(xa_air_v_op_tag(nth(1, cas)), sym("imm-i")) &&
                al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, cas))))) &&
                (xa_air_v_op_arg1(nth(1, cas)) > 0) &&
                (xa_air_v_op_arg1(nth(1, cas)) <= 67108864)) {
                map_put(ir, xa_air_v_op_arg1(nth(0, cas)), cons(0, al_wrap((xa_air_v_op_arg1(nth(1, cas)) - 1))))
            } else {
                ir
            }
        }
    }
}

// local
fn xa_air_r17us_unsc_blks(rpo: Val, blks: Vec<Val>, bi: Val, preds_m: Val, idom: Val, def_m: Val, vt: Val, out_u: Val, out_r: Val, out_g: Val, out_t: Val, out_s: Val, sub_m: Val, edits: Val, chg: Val) -> Val {
    if rpo.is_none() {
        vec![xa_air_r2_apply_edits(blks, 0, blks.len(), edits, None), sub_m, chg]
    } else {
        let b = head(rpo);
        let blk = al_vec_ref(blks, b);
        let iv = xa_air_blk_insts(blk);
        let tm = xa_air_blk_term(blk);
        let sp = (if ((b > 0) && idom.contains_key(b)) { idom.get(b) } else { -1 });
        let iu = (if ((sp >= 0) && out_u.contains_key(sp)) { out_u.get(sp) } else { HashMap::new() });
        let ir0 = (if ((sp >= 0) && out_r.contains_key(sp)) { out_r.get(sp) } else { HashMap::new() });
        let ir = xa_air_r17us_seed_br_rng(b, sp, blks, bi, preds_m, def_m, vt, ir0);
        let ig = (if ((sp >= 0) && out_g.contains_key(sp)) { out_g.get(sp) } else { HashMap::new() });
        let it = (if ((sp >= 0) && out_t.contains_key(sp)) { out_t.get(sp) } else { HashMap::new() });
        let is = (if ((sp >= 0) && out_s.contains_key(sp)) { out_s.get(sp) } else { HashMap::new() });
        let r = xa_air_r17us_unsc_iv(iv, 0, iv.len(), vt, iu, ir, ig, it, is, HashMap::new(), None, None);
        let t_m = nth(4, r);
        let tas = (if tm.is_none() { None } else { xa_air_term_args(tm) });
        let fold_br = (
            (!tm.is_none()) &&
            (
                (xa_air_term_op(tm).to_string() == "br") &&
                (
                    (xa_list_len(tas) == 3) &&
                    (
                        al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) &&
                        t_m.contains_key(xa_air_v_op_arg1(nth(0, tas)))
                    )
                )
            )
        );
        let ntm = if al_truthy(&(fold_br)) {
            xa_air_mk_term("jump", vec![nth(1, tas)], xa_air_term_src(tm), xa_air_term_attrs(tm))
        } else {
            tm
        };
        let bchg = al_or(nth(7, r), || fold_br);
        let edits1 = if al_truthy(&(bchg)) {
            map_put(edits, b, xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                nth(0, r),
                ntm,
                xa_air_blk_attrs(blk)
            ))
        } else {
            edits
        };
        let sm1 = if ((nth(6, r)).len() == 0) {
            sub_m
        } else {
            xa_air_r2m_merge_map(map_keys(nth(6, r)), nth(6, r), sub_m)
        };
        xa_air_r17us_unsc_blks(tail(rpo), blks, bi, preds_m, idom, def_m, vt, map_put(out_u, b, nth(1, r)), map_put(out_r, b, nth(2, r)), map_put(out_g, b, nth(3, r)), map_put(out_t, b, t_m), map_put(out_s, b, nth(5, r)), sm1, edits1, (if al_truthy(&(chg)) { chg } else { bchg }))
    }
}

/// Apply R17-7 tagged-fixnum `l.select` unboxing + unscaled `i32` range-check elision to `fn`.
pub fn xa_air_opt_r17_untag_select_fn(fn_: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) {
        fn_
    } else {
        let blks = xa_air_fn_blocks(fn_);
        let nb = blks.len();
        let vt = xa_air_fn_valtbl(fn_);
        let bi = xa_air_fn_blkidx(fn_);
        let pri = xa_air_opt_blks_pri(blks, bi);
        let rpo = nth(1, pri);
        let def_m = nth(
            0,
            xa_air_r1_scan_blks(blks, 0, nb, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new())
        );
        let r1 = if (xa_list_len(rpo) == nb) {
            xa_air_r17us_hoist_blks(rpo, blks, def_m, vt, HashMap::new(), HashMap::new(), HashMap::new(), None)
        } else {
            None
        };
        let f1 = if (r1.is_none() || (!(al_truthy(&(nth(2, r1)))))) {
            fn_
        } else {
            {
                let sm0 = nth(1, r1);
                let n0 = sm0.len();
                let sm = if (n0 == 0) {
                    sm0
                } else {
                    xa_air_r2m_flatten(map_keys(sm0), sm0, al_wrap((n0 + 2)), HashMap::new())
                };
                if (sm.is_none() || ((sm.len() > 0) && (!(al_truthy(&(xa_air_r2u_facts_clean_p(fn_, blks, sm))))))) {
                    fn_
                } else {
                    let b2 = if (sm.len() == 0) {
                        nth(0, r1)
                    } else {
                        xa_air_opt_apply_subst_blks(nth(0, r1), 0, nb, sm, None)
                    };
                    xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn_, b2))
                }
            }
        };
        let blks2 = xa_air_fn_blocks(f1);
        let nb2 = blks2.len();
        let vt2 = xa_air_fn_valtbl(f1);
        let bi2 = xa_air_fn_blkidx(f1);
        let pri2 = xa_air_opt_blks_pri(blks2, bi2);
        let rpo2 = nth(1, pri2);
        let def_m2 = nth(
            0,
            xa_air_r1_scan_blks(blks2, 0, nb2, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new())
        );
        let r2 = if (xa_list_len(rpo2) == nb2) {
            xa_air_r17us_unsc_blks(rpo2, blks2, bi2, nth(0, pri2), nth(2, pri2), def_m2, vt2, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), None)
        } else {
            None
        };
        if (r2.is_none() || (!(al_truthy(&(nth(2, r2)))))) {
            f1
        } else {
            let sm0 = nth(1, r2);
            let n0 = sm0.len();
            let sm = if (n0 == 0) {
                sm0
            } else {
                xa_air_r2m_flatten(map_keys(sm0), sm0, al_wrap((n0 + 2)), HashMap::new())
            };
            if (sm.is_none() || ((sm.len() > 0) && (!(al_truthy(&(xa_air_r2u_facts_clean_p(f1, blks2, sm))))))) {
                f1
            } else {
                let b2 = if (sm.len() == 0) {
                    nth(0, r2)
                } else {
                    xa_air_opt_apply_subst_blks(nth(0, r2), 0, nb2, sm, None)
                };
                xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(f1, b2))
            }
        }
    }
}

/// R17-8: Disjoint-Store Reordering for Cross-Edge STLF (`xa-air-opt-r17-stlf-sink-fn`).
// local
fn xa_air_r17ss_hdr_load(iv: Vec<Val>, i: i64, n: i64) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        if ((op == "l.loadx") &&
            (xa_list_len(as_) == 5) &&
            xa_air_inst_attrs(ins).is_none() &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
            ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "i32") &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(3, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(3, as_)) == 4) &&
            al_eq(xa_air_v_op_tag(nth(4, as_)), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(4, as_)))))) {
            vec![xa_air_v_op_arg1(nth(1, as_)), xa_air_v_op_arg1(nth(2, as_)), xa_air_v_op_arg1(nth(4, as_))]
        } else if al_truthy(&(xa_air_r17sp_pure_op_p(op))) {
            xa_air_r17ss_hdr_load(iv, al_wrap((i + 1)), n)
        } else {
            None
        }
    }
}

// local
fn xa_air_r17ss_find_stx(iv: Vec<Val>, i: i64, n: i64, base: String, idx: String, off: i64, best: i64) -> i64 {
    if (i >= n) {
        best
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let hit = (
            (op == "l.storex") &&
            (
                (xa_list_len(as_) == 6) &&
                (
                    xa_air_inst_attrs(ins).is_none() &&
                    (
                        al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
                        (
                            ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "i32") &&
                            (
                                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
                                (
                                    (xa_air_v_op_arg1(nth(1, as_)) == base) &&
                                    (
                                        al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var")) &&
                                        (
                                            (xa_air_v_op_arg1(nth(2, as_)) == idx) &&
                                            (
                                                al_eq(xa_air_v_op_tag(nth(3, as_)), sym("imm-i")) &&
                                                (
                                                    (xa_air_v_op_arg1(nth(3, as_)) == 4) &&
                                                    (al_eq(xa_air_v_op_tag(nth(4, as_)), sym("imm-i")) && (xa_air_v_op_arg1(nth(4, as_)) == off))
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
        xa_air_r17ss_find_stx(iv, al_wrap((i + 1)), n, base, idx, off, (if al_truthy(&(hit)) { i } else { best }))
    }
}

// local
fn xa_air_r17ss_tail_ok_p(iv: Vec<Val>, i: i64, n: i64, base: String, idx: String, off: i64, def_m: Val, blks: Vec<Val>, nb: i64) -> bool {
    if (i >= n) {
        true
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        if al_truthy(&(xa_air_r17sp_pure_op_p(op))) {
            xa_air_r17ss_tail_ok_p(iv, al_wrap((i + 1)), n, base, idx, off, def_m, blks, nb)
        } else if ((op == "l.store") &&
            (xa_list_len(as_) == 4) &&
            xa_air_inst_attrs(ins).is_none() &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
            ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "i32") &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == base) &&
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(2, as_))))) &&
            al_truthy(&(xa_air_r17sp_stride_disj_p(idx, off, xa_air_v_op_arg1(nth(2, as_)), def_m, blks, nb)))) {
            xa_air_r17ss_tail_ok_p(iv, al_wrap((i + 1)), n, base, idx, off, def_m, blks, nb)
        } else {
            None
        }
    }
}

// local
fn xa_air_r17ss_move_end(iv: Vec<Val>, i: i64, n: i64, k: i64, acc: Val) -> Val {
    if (i >= n) {
        xa_air_list_to_vec(reverse(cons(al_vec_ref(iv, k), acc)))
    } else {
        xa_air_r17ss_move_end(iv, al_wrap((i + 1)), n, k, (if (i == k) { acc } else { cons(al_vec_ref(iv, i), acc) }))
    }
}

// local
fn xa_air_r17ss_scan_blks(blks: Vec<Val>, b: i64, nb: i64, bi: Val, def_m: Val, acc: Val, chg: Val) -> Val {
    if (b >= nb) {
        cons((if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { blks }), chg)
    } else {
        let blk = al_vec_ref(blks, b);
        let at = xa_air_blk_attrs(blk);
        let tm = xa_air_blk_term(blk);
        let tas = (if tm.is_none() { None } else { xa_air_term_args(tm) });
        let nblk = if (al_truthy(&(xa_air_v_has_attr_p(at, "cold"))) ||
                tm.is_none() ||
                (!(xa_air_term_op(tm).to_string() == "jump")) ||
                (!(xa_list_len(tas) == 1)) ||
                (!(al_eq(xa_air_v_op_tag(head(tas)), sym("blk-ref"))))) {
            blk
        } else {
            {
                let ti = bi.get(xa_air_v_op_arg1(head(tas)).to_string());
                let targs = xa_air_v_op_arg2(head(tas));
                let hblk = (if ti.is_none() { None } else { al_vec_ref(blks, ti) });
                let hl = if hblk.is_none() {
                    None
                } else {
                    xa_air_r17ss_hdr_load(xa_air_blk_insts(hblk), 0, xa_air_blk_insts(hblk).len())
                };
                let pk = (if hl.is_none() { -1 } else { xa_air_r17sp_find_pidx(xa_air_blk_params(hblk), nth(1, hl), 0) });
                let aop = (if ((pk >= 0) && (pk < xa_list_len(targs))) { nth(pk, targs) } else { None });
                if (aop.is_none() || (!(al_eq(xa_air_v_op_tag(aop), sym("var"))))) {
                    blk
                } else {
                    let iv = xa_air_blk_insts(blk);
                    let ni = iv.len();
                    let base = nth(0, hl);
                    let idx = xa_air_v_op_arg1(aop);
                    let off = nth(2, hl);
                    let k = xa_air_r17ss_find_stx(iv, 0, ni, base, idx, off, -1);
                    if ((k >= 0) &&
                        (k < al_wrap((ni - 1))) &&
                        al_truthy(&(xa_air_r17ss_tail_ok_p(iv, al_wrap((k + 1)), ni, base, idx, off, def_m, blks, nb)))) {
                        xa_air_mk_blk(
                            b,
                            xa_air_blk_name(blk),
                            xa_air_blk_params(blk),
                            xa_air_r17ss_move_end(iv, 0, ni, k, None),
                            tm,
                            at
                        )
                    } else {
                        blk
                    }
                }
            }
        };
        xa_air_r17ss_scan_blks(blks, al_wrap((b + 1)), nb, bi, def_m, cons(nblk, acc), (if al_truthy(&(chg)) { chg } else { (!(al_eq(nblk, blk))) }))
    }
}

/// Sink proven-disjoint `l.storex` to block end before `jump H` when `H` leads with matching `l.loadx`.
pub fn xa_air_opt_r17_stlf_sink_fn(fn_: Val) -> Val {
    if ((!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) || (xa_air_fn_blocks(fn_).len() < 3)) {
        fn_
    } else {
        let blks = xa_air_fn_blocks(fn_);
        let nb = blks.len();
        let r = xa_air_r17ss_scan_blks(blks, 0, nb, xa_air_fn_blkidx(fn_), nth(
            0,
            xa_air_r1_scan_blks(blks, 0, nb, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new())
        ), None, None);
        if al_truthy(&(tail(r))) {
            xa_air_opt_rebuild_fn(fn_, head(r))
        } else {
            fn_
        }
    }
}

/// True when `b -> (tb, fb)` is an `r3-win-guard` fast/slow split so `r13-scale-guard` may route `false` straight to `fb`.
pub fn xa_air_r13sg_wg_direct_p(blks: Vec<Val>, b: i64, tb: i64, fb: i64, pc: Val) -> bool {
    if (pc.get(fb) == 1) {
        if al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blks, b)), "r3wg-done"))) {
            if (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blks, tb)), "cold"))))) {
                if al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blks, fb)), "r3wg-done"))) {
                    xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blks, fb)), "cold")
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

/// Prepend `ains` onto sole-pred slow block `fb` in `ed` when `direct-f` drops `_r13sg_c` and `fb` still uses `anm`.
pub fn xa_air_r13sg_sink_a_fb(ed: Val, blks: Vec<Val>, fb: i64, ains: Val) -> Val {
    let fblk = al_vec_ref(blks, fb);
    let fiv = xa_air_blk_insts(fblk);
    map_put(ed, fb, xa_air_mk_blk(
        fb,
        xa_air_blk_name(fblk),
        xa_air_blk_params(fblk),
        xa_air_list_to_vec(cons(ains, reverse(xa_air_opt_gvn_prefix(fiv, 0, fiv.len(), None)))),
        xa_air_blk_term(fblk),
        xa_air_blk_attrs(fblk)
    ))
}

/// R17-9: Greatest-Fixed-Point Loop-Invariant Block-Parameter Elimination (`xa-air-opt-r17-inv-bparam-fn`).
// local
fn xa_air_r17ip_fact_in_p(f: Val, fs: Val) -> bool {
    if fs.is_none() {
        None
    } else if (head(fs) == f) {
        true
    } else {
        xa_air_r17ip_fact_in_p(f, tail(fs))
    }
}

// local
fn xa_air_r17ip_facts_cover_p(pfs: Val, rfs: Val) -> bool {
    if pfs.is_none() {
        true
    } else if al_truthy(&(xa_air_r17ip_fact_in_p(head(pfs), rfs))) {
        xa_air_r17ip_facts_cover_p(tail(pfs), rfs)
    } else {
        None
    }
}

// local
fn xa_air_r17ip_seed_ps(ps: Val, rty: String, rfs: Val, vt: Val, eq_m: Val) -> Val {
    if ps.is_none() {
        eq_m
    } else {
        let p = head(ps);
        let pnm = xa_air_v_param_name(p);
        let pfs = xa_air_v_val_facts(pnm, vt);
        let ok = if ((nth(1, p)).to_string() == rty) {
            if (!(al_truthy(&(xa_air_v_has_fact_p(pfs, "unique"))))) {
                xa_air_r17ip_facts_cover_p(pfs, rfs)
            } else {
                None
            }
        } else {
            None
        };
        xa_air_r17ip_seed_ps(tail(ps), rty, rfs, vt, (if al_truthy(&(ok)) { map_put(eq_m, pnm, true) } else { eq_m }))
    }
}

// local
fn xa_air_r17ip_seed_blks(blks: Vec<Val>, b: i64, nb: i64, rty: String, rfs: Val, vt: Val, it: Val, eq_m: Val) -> Val {
    if (b >= nb) {
        eq_m
    } else {
        let blk = al_vec_ref(blks, b);
        let eq1 = if (al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))) ||
                it.contains_key(xa_air_blk_name(blk).to_string())) {
            eq_m
        } else {
            xa_air_r17ip_seed_ps(xa_air_blk_params(blk), rty, rfs, vt, eq_m)
        };
        xa_air_r17ip_seed_blks(blks, al_wrap((b + 1)), nb, rty, rfs, vt, it, eq1)
    }
}

// local
fn xa_air_r17ip_drop_args(ps: Val, args: Val, eq_m: Val, chg: Val) -> Val {
    if (ps.is_none() || args.is_none()) {
        cons(eq_m, chg)
    } else {
        let pnm = xa_air_v_param_name(head(ps));
        let a = head(args);
        if (eq_m.contains_key(pnm) &&
            (!(al_eq(xa_air_v_op_tag(a), sym("var")) && eq_m.contains_key(xa_air_v_op_arg1(a))))) {
            xa_air_r17ip_drop_args(tail(ps), tail(args), map_del(eq_m, pnm), true)
        } else {
            xa_air_r17ip_drop_args(tail(ps), tail(args), eq_m, chg)
        }
    }
}

// local
fn xa_air_r17ip_drop_ops(ops: Val, blks: Vec<Val>, bi: Val, eq_m: Val, chg: Val) -> Val {
    if ops.is_none() {
        cons(eq_m, chg)
    } else {
        let a = head(ops);
        if al_eq(xa_air_v_op_tag(a), sym("blk-ref")) {
            let tid = bi.get(xa_air_v_op_arg1(a).to_string());
            let r = if tid.is_none() {
                cons(eq_m, chg)
            } else {
                xa_air_r17ip_drop_args(xa_air_blk_params(al_vec_ref(blks, tid)), xa_air_v_op_arg2(a), eq_m, chg)
            };
            xa_air_r17ip_drop_ops(tail(ops), blks, bi, head(r), tail(r))
        } else if al_eq(xa_air_v_op_tag(a), sym("sw-arm")) {
            xa_air_r17ip_drop_ops(cons(nth(2, a), tail(ops)), blks, bi, eq_m, chg)
        } else {
            xa_air_r17ip_drop_ops(tail(ops), blks, bi, eq_m, chg)
        }
    }
}

// local
fn xa_air_r17ip_fp_round(blks: Vec<Val>, b: i64, nb: i64, bi: Val, eq_m: Val, chg: Val) -> Val {
    if (b >= nb) {
        cons(eq_m, chg)
    } else {
        let tm = xa_air_blk_term(al_vec_ref(blks, b));
        let r = if tm.is_none() {
            cons(eq_m, chg)
        } else {
            xa_air_r17ip_drop_ops(xa_air_term_args(tm), blks, bi, eq_m, chg)
        };
        xa_air_r17ip_fp_round(blks, al_wrap((b + 1)), nb, bi, head(r), tail(r))
    }
}

// local
fn xa_air_r17ip_fp(blks: Vec<Val>, nb: i64, bi: Val, eq_m: Val, rem: i64) -> Val {
    if (rem <= 0) {
        HashMap::new()
    } else {
        let r = xa_air_r17ip_fp_round(blks, 0, nb, bi, eq_m, None);
        if (!al_truthy(&(tail(r)))) {
            head(r)
        } else {
            xa_air_r17ip_fp(blks, nb, bi, head(r), al_wrap((rem - 1)))
        }
    }
}

// local
fn xa_air_r17ip_filter_ps(ps: Val, eq_m: Val, root: String, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        let pnm = xa_air_v_param_name(head(ps));
        xa_air_r17ip_filter_ps(tail(ps), eq_m, root, (if (eq_m.contains_key(pnm) && (!(pnm == root))) { acc } else { cons(head(ps), acc) }))
    }
}

// local
fn xa_air_r17ip_filter_args(ps: Val, args: Val, eq_m: Val, root: String, acc: Val) -> Val {
    if (ps.is_none() || args.is_none()) {
        reverse(acc)
    } else {
        let pnm = xa_air_v_param_name(head(ps));
        xa_air_r17ip_filter_args(tail(ps), tail(args), eq_m, root, (if (eq_m.contains_key(pnm) && (!(pnm == root))) { acc } else { cons(head(args), acc) }))
    }
}

// local
fn xa_air_r17ip_rw_ops(ops: Val, blks: Vec<Val>, bi: Val, eq_m: Val, root: String, acc: Val) -> Val {
    if ops.is_none() {
        reverse(acc)
    } else {
        let a = head(ops);
        if al_eq(xa_air_v_op_tag(a), sym("blk-ref")) {
            let tid = bi.get(xa_air_v_op_arg1(a).to_string());
            let na = if (tid.is_none() || (tid == 0)) {
                a
            } else {
                vec![
                    sym("blk-ref"),
                    xa_air_v_op_arg1(a),
                    xa_air_r17ip_filter_args(xa_air_blk_params(al_vec_ref(blks, tid)), xa_air_v_op_arg2(a), eq_m, root, None)
                ]
            };
            xa_air_r17ip_rw_ops(tail(ops), blks, bi, eq_m, root, cons(na, acc))
        } else if (al_eq(xa_air_v_op_tag(a), sym("sw-arm")) && al_eq(xa_air_v_op_tag(nth(2, a)), sym("blk-ref"))) {
            let r = nth(2, a);
            let tid = bi.get(xa_air_v_op_arg1(r).to_string());
            let nr = if (tid.is_none() || (tid == 0)) {
                r
            } else {
                vec![
                    sym("blk-ref"),
                    xa_air_v_op_arg1(r),
                    xa_air_r17ip_filter_args(xa_air_blk_params(al_vec_ref(blks, tid)), xa_air_v_op_arg2(r), eq_m, root, None)
                ]
            };
            xa_air_r17ip_rw_ops(tail(ops), blks, bi, eq_m, root, cons(vec![sym("sw-arm"), nth(1, a), nr], acc))
        } else {
            xa_air_r17ip_rw_ops(tail(ops), blks, bi, eq_m, root, cons(a, acc))
        }
    }
}

// local
fn xa_air_r17ip_rw_blks(blks: Vec<Val>, b: i64, nb: i64, bi: Val, eq_m: Val, root: String, acc: Val) -> Val {
    if (b >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let blk = al_vec_ref(blks, b);
        let tm = xa_air_blk_term(blk);
        let nps = if (b == 0) {
            xa_air_blk_params(blk)
        } else {
            xa_air_r17ip_filter_ps(xa_air_blk_params(blk), eq_m, root, None)
        };
        let ntm = if tm.is_none() {
            None
        } else {
            xa_air_mk_term(
                xa_air_term_op(tm),
                xa_air_r17ip_rw_ops(xa_air_term_args(tm), blks, bi, eq_m, root, None),
                xa_air_term_src(tm),
                xa_air_term_attrs(tm)
            )
        };
        xa_air_r17ip_rw_blks(blks, al_wrap((b + 1)), nb, bi, eq_m, root, cons(
            xa_air_mk_blk(b, xa_air_blk_name(blk), nps, xa_air_blk_insts(blk), ntm, xa_air_blk_attrs(blk)),
            acc
        ))
    }
}

// local
fn xa_air_r17ip_mk_sub(ks: Val, root: String, m: Val) -> Val {
    if ks.is_none() {
        m
    } else {
        xa_air_r17ip_mk_sub(tail(ks), root, (if (head(ks) == root) { m } else { map_put(m, head(ks), vec![sym("var"), root]) }))
    }
}

// local
fn xa_air_r17ip_try_roots(fn_: Val, roots: Val, pidx: i64) -> Val {
    if roots.is_none() {
        fn_
    } else {
        let blks = xa_air_fn_blocks(fn_);
        let nb = blks.len();
        let bi = xa_air_fn_blkidx(fn_);
        let vt = xa_air_fn_valtbl(fn_);
        let b0nm = xa_air_blk_name(blks[0]).to_string();
        let p = head(roots);
        let root = xa_air_v_param_name(p);
        let rty = (nth(1, p)).to_string();
        let rfs = xa_air_v_val_facts(root, vt);
        let it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, HashMap::new());
        let eq0 = if ((rty == "val") &&
                (!(al_truthy(&(xa_air_v_has_fact_p(rfs, "fix"))))) &&
                (!rfs.is_none()) &&
                al_truthy(&(xa_air_r17rp_b0_inv_p(blks, 0, nb, b0nm, pidx, root)))) {
            xa_air_r17ip_seed_blks(blks, 1, nb, rty, rfs, vt, it, map_put(HashMap::new(), root, true))
        } else {
            HashMap::new()
        };
        let eq1 = (if (eq0.len() <= 1) { eq0 } else { xa_air_r17ip_fp(blks, nb, bi, eq0, 16) });
        let sm = if (eq1.len() <= 1) {
            HashMap::new()
        } else {
            xa_air_r17ip_mk_sub(map_keys(eq1), root, HashMap::new())
        };
        if (sm.len() == 0) {
            xa_air_r17ip_try_roots(fn_, tail(roots), al_wrap((pidx + 1)))
        } else {
            xa_air_r17ip_try_roots(xa_air_opt_rebuild_fn(
                fn_,
                xa_air_opt_apply_subst_blks(xa_air_r17ip_rw_blks(blks, 0, nb, bi, eq1, root, None), 0, nb, sm, None)
            ), tail(roots), al_wrap((pidx + 1)))
        }
    }
}

/// True when `blks` contains at least one backedge (`tid <= b`) (acyclic DAGs use `l-dead-bparam`).
// local
fn xa_air_r17ip_ops_back_p(ops: Val, b: i64, bi: Val) -> bool {
    if ops.is_none() {
        None
    } else {
        let a = head(ops);
        if al_eq(xa_air_v_op_tag(a), sym("blk-ref")) {
            let tid = bi.get(xa_air_v_op_arg1(a).to_string());
            if ((!tid.is_none()) && (tid <= b)) {
                true
            } else {
                xa_air_r17ip_ops_back_p(tail(ops), b, bi)
            }
        } else if al_eq(xa_air_v_op_tag(a), sym("sw-arm")) {
            xa_air_r17ip_ops_back_p(cons(nth(2, a), tail(ops)), b, bi)
        } else {
            xa_air_r17ip_ops_back_p(tail(ops), b, bi)
        }
    }
}

// local
fn xa_air_r17ip_has_loop_p(blks: Vec<Val>, b: i64, nb: i64, bi: Val) -> bool {
    if (b >= nb) {
        None
    } else {
        let tm = xa_air_blk_term(al_vec_ref(blks, b));
        if ((!tm.is_none()) && al_truthy(&(xa_air_r17ip_ops_back_p(xa_air_term_args(tm), b, bi)))) {
            true
        } else {
            xa_air_r17ip_has_loop_p(blks, al_wrap((b + 1)), nb, bi)
        }
    }
}

/// Collapse loop-invariant non-fix typed `val` container block-parameter cycles back to entry params.
pub fn xa_air_opt_r17_inv_bparam_fn(fn_: Val) -> Val {
    let blks = xa_air_fn_blocks(fn_);
    let nb = blks.len();
    if ((!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) ||
        (nb < 3) ||
        (!(al_truthy(&(xa_air_r17ip_has_loop_p(blks, 0, nb, xa_air_fn_blkidx(fn_))))))) {
        fn_
    } else {
        xa_air_r17ip_try_roots(fn_, xa_air_blk_params(blks[0]), 0)
    }
}

/// R17-10: No-Alloc Leaf Return-Parameter Propagation (`xa-air-opt-r17-ret-param-fns`).
// local
fn xa_air_r17rp_noalloc_iv(iv: Vec<Val>, i: i64, n: i64) -> bool {
    if (i >= n) {
        true
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        if (op == "call.rt") {
            if ((xa_list_len(as_) == 1) &&
                al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) &&
                al_truthy(&({
                    let sn = xa_air_v_op_arg1(head(as_)).to_string();
                    (
                        (sn == "rt_err_i32_rng") ||
                        ((sn == "rt_err_u8_rng") || ((sn == "rt_prim_oob") || (sn == "rt_div_zero")))
                    )
                }))) {
                xa_air_r17rp_noalloc_iv(iv, al_wrap((i + 1)), n)
            } else {
                None
            }
        } else if (al_truthy(&(string_eq_at(op, 0, "call"))) ||
            al_truthy(&(string_eq_at(op, 0, "l.alloc"))) ||
            (al_truthy(&(string_eq_at(op, 0, "h."))) && (!(op == "h.const")))) {
            None
        } else {
            xa_air_r17rp_noalloc_iv(iv, al_wrap((i + 1)), n)
        }
    }
}

// local
fn xa_air_r17rp_fn_k(blks: Vec<Val>, b: i64, nb: i64, pmap: Val, cur: i64) -> i64 {
    if (b >= nb) {
        cur
    } else {
        let blk = al_vec_ref(blks, b);
        let iv = xa_air_blk_insts(blk);
        let tm = xa_air_blk_term(blk);
        let top = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
        let tas = (if tm.is_none() { None } else { xa_air_term_args(tm) });
        if ((!(al_truthy(&(xa_air_r17rp_noalloc_iv(iv, 0, iv.len()))))) ||
            al_truthy(&(xa_air_v_tailcall_op_p(top)))) {
            -1
        } else if (top == "ret") {
            if ((xa_list_len(tas) == 1) &&
                al_eq(xa_air_v_op_tag(head(tas)), sym("var")) &&
                pmap.contains_key(xa_air_v_op_arg1(head(tas)))) {
                let k = pmap.get(xa_air_v_op_arg1(head(tas)));
                if ((cur < 0) || (cur == k)) {
                    xa_air_r17rp_fn_k(blks, al_wrap((b + 1)), nb, pmap, k)
                } else {
                    -1
                }
            } else {
                -1
            }
        } else {
            xa_air_r17rp_fn_k(blks, al_wrap((b + 1)), nb, pmap, cur)
        }
    }
}

// local
fn xa_air_r17rp_pmap(ps: Val, k: i64, m: Val) -> Val {
    if ps.is_none() {
        m
    } else {
        xa_air_r17rp_pmap(tail(ps), al_wrap((k + 1)), map_put(m, xa_air_v_param_name(head(ps)), k))
    }
}

// local
fn xa_air_r17rp_b0_ops_inv_p(ops: Val, b0nm: String, k: i64, pnm: String) -> bool {
    if ops.is_none() {
        true
    } else {
        let a = head(ops);
        if (al_eq(xa_air_v_op_tag(a), sym("blk-ref")) && (xa_air_v_op_arg1(a).to_string() == b0nm)) {
            let ea = xa_air_v_op_arg2(a);
            if ((k < xa_list_len(ea)) && (nth(k, ea) == vec![sym("var"), pnm])) {
                xa_air_r17rp_b0_ops_inv_p(tail(ops), b0nm, k, pnm)
            } else {
                None
            }
        } else if al_eq(xa_air_v_op_tag(a), sym("sw-arm")) {
            xa_air_r17rp_b0_ops_inv_p(cons(nth(2, a), tail(ops)), b0nm, k, pnm)
        } else {
            xa_air_r17rp_b0_ops_inv_p(tail(ops), b0nm, k, pnm)
        }
    }
}

// local
fn xa_air_r17rp_b0_inv_p(blks: Vec<Val>, b: i64, nb: i64, b0nm: String, k: i64, pnm: String) -> bool {
    if (b >= nb) {
        true
    } else {
        let tm = xa_air_blk_term(al_vec_ref(blks, b));
        if (tm.is_none() || al_truthy(&(xa_air_r17rp_b0_ops_inv_p(xa_air_term_args(tm), b0nm, k, pnm)))) {
            xa_air_r17rp_b0_inv_p(blks, al_wrap((b + 1)), nb, b0nm, k, pnm)
        } else {
            None
        }
    }
}

// local
fn xa_air_r17rp_scan_fns(fns: Val, m: Val) -> Val {
    if fns.is_none() {
        m
    } else {
        let fn_ = head(fns);
        let at = xa_air_fn_attrs(fn_);
        let blks = xa_air_fn_blocks(fn_);
        let nb = blks.len();
        let ps = xa_air_fn_params(fn_);
        let ok = if al_truthy(&(xa_air_v_has_attr_p(at, "sv-nomv"))) {
            (
                (!(al_truthy(&(xa_air_v_has_attr_p(at, "ffi-export"))))) &&
                (
                    (!(al_truthy(&(xa_air_v_has_attr_p(at, "wproof-body"))))) &&
                    ((xa_list_len(xa_air_fn_rets(fn_)) == 1) && (nb >= 1))
                )
            )
        } else {
            None
        };
        let k0 = if al_truthy(&(ok)) {
            xa_air_r17rp_fn_k(blks, 0, nb, xa_air_r17rp_pmap(ps, 0, HashMap::new()), -1)
        } else {
            -1
        };
        let k = if ((k0 >= 0) &&
                (k0 < xa_list_len(ps)) &&
                al_truthy(&(xa_air_r17rp_b0_inv_p(blks, 0, nb, xa_air_blk_name(blks[0]).to_string(), k0, xa_air_v_param_name(nth(k0, ps)))))) {
            k0
        } else {
            -1
        };
        xa_air_r17rp_scan_fns(tail(fns), (if (k >= 0) { map_put(m, xa_air_fn_name(fn_).to_string(), k) } else { m }))
    }
}

// local
fn xa_air_r17rp_sub_iv(iv: Vec<Val>, i: i64, n: i64, rp_m: Val, vt: Val, sm: Val) -> Val {
    if (i >= n) {
        sm
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let ds = xa_air_inst_dsts(ins);
        if (((op == "call") || (op == "call.u")) &&
            pairp(ds) &&
            tail(ds).is_none() &&
            pairp(as_) &&
            al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) &&
            rp_m.contains_key(xa_air_v_op_arg1(head(as_)).to_string())) {
            let k = rp_m.get(xa_air_v_op_arg1(head(as_)).to_string());
            let cargs = tail(as_);
            let a = (if (k < xa_list_len(cargs)) { nth(k, cargs) } else { None });
            let dnm = xa_air_v_dst_name(head(ds));
            let dty = (nth(1, head(ds))).to_string();
            if ((!a.is_none()) &&
                al_eq(xa_air_v_op_tag(a), sym("var")) &&
                al_truthy(&({
                    let v = xa_air_v_op_arg1(a);
                    let dfs = xa_air_v_val_facts(dnm, vt);
                    let vfs = xa_air_v_val_facts(v, vt);
                    if (!(v == dnm)) {
                        if ((xa_air_v_op_type(a, vt)).to_string() == dty) {
                            if (!(al_truthy(&(xa_air_v_has_fact_p(vfs, "unique"))))) {
                                if (!(al_truthy(&(xa_air_v_has_fact_p(dfs, "unique"))))) {
                                    xa_air_r17ip_facts_cover_p(dfs, vfs)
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
                xa_air_r17rp_sub_iv(iv, al_wrap((i + 1)), n, rp_m, vt, map_put(sm, dnm, a))
            } else {
                xa_air_r17rp_sub_iv(iv, al_wrap((i + 1)), n, rp_m, vt, sm)
            }
        } else {
            xa_air_r17rp_sub_iv(iv, al_wrap((i + 1)), n, rp_m, vt, sm)
        }
    }
}

// local
fn xa_air_r17rp_sub_blks(blks: Vec<Val>, b: i64, nb: i64, rp_m: Val, vt: Val, sm: Val) -> Val {
    if (b >= nb) {
        sm
    } else {
        let iv = xa_air_blk_insts(al_vec_ref(blks, b));
        xa_air_r17rp_sub_blks(blks, al_wrap((b + 1)), nb, rp_m, vt, xa_air_r17rp_sub_iv(iv, 0, iv.len(), rp_m, vt, sm))
    }
}

// local
fn xa_air_r17rp_apply_fns(fns: Val, rp_m: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else {
        let fn_ = head(fns);
        let blks = xa_air_fn_blocks(fn_);
        let nb = blks.len();
        let sm0 = if al_truthy(&(xa_air_opt_loop_enabled_p(fn_))) {
            xa_air_r17rp_sub_blks(blks, 0, nb, rp_m, xa_air_fn_valtbl(fn_), HashMap::new())
        } else {
            HashMap::new()
        };
        let n0 = sm0.len();
        let sm = if (n0 == 0) {
            sm0
        } else {
            xa_air_r2m_flatten(map_keys(sm0), sm0, al_wrap((n0 + 2)), HashMap::new())
        };
        let fn1 = if (sm.is_none() || (sm.len() == 0)) {
            fn_
        } else {
            xa_air_opt_r17_inv_bparam_fn(xa_air_opt_rebuild_fn(fn_, xa_air_opt_apply_subst_blks(blks, 0, nb, sm, None)))
        };
        xa_air_r17rp_apply_fns(tail(fns), rp_m, cons(fn1, acc))
    }
}

/// Substitute uses of `d = (call g a0..ak..)` with `a_k` for no-alloc `sv-nomv` leaves always returning invariant param `k`.
pub fn xa_air_opt_r17_ret_param_fns(fns: Val) -> Val {
    let rp_m = xa_air_r17rp_scan_fns(fns, HashMap::new());
    if (rp_m.len() == 0) {
        fns
    } else {
        xa_air_r17rp_apply_fns(fns, rp_m, None)
    }
}

