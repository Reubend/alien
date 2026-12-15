// [Alien pure view (rust) | 224 fns, 0 structs | 3 effectful]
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

/// Scan one AIR-L function's block terminators for single-value return eligibility, returning `(cons ok-p tail-dep-lbls)`.
pub fn xa_be_x64_sv_scan_blks(blks: Val, i: Val, n: Val, fn_lbl_map: Val, deps: Val) -> Val {
    if (i >= n) {
        cons(true, deps)
    } else {
        let blk = xa_air_v_blk_at(blks, i);
        let tm = xa_air_blk_term(blk);
        if tm.is_none() {
            xa_be_x64_sv_scan_blks(blks, al_wrap((i + 1)), n, fn_lbl_map, deps)
        } else {
            let top0 = xa_air_term_op(tm);
            let top = (if stringp(top0) { top0 } else { (if symbolp(top0) { symbol_to_string(top0) } else { top0.to_string() }) });
            let targs = xa_air_term_args(tm);
            if (top == "ret") {
                if (xa_list_len(targs) > 1) {
                    cons(None, None)
                } else {
                    xa_be_x64_sv_scan_blks(blks, al_wrap((i + 1)), n, fn_lbl_map, deps)
                }
            } else if ((top == "tailcall") || (top == "tailcall.u")) {
                let flbl = xa_be_x64_fn_lbl(xa_air_v_callee_name(targs), fn_lbl_map);
                xa_be_x64_sv_scan_blks(blks, al_wrap((i + 1)), n, fn_lbl_map, cons(flbl, deps))
            } else if (top == "tailcall.rt") {
                let rnm = xa_air_v_callee_name(targs);
                if al_truthy(&(xa_be_x64_peep_rt_sv_p(rnm))) {
                    xa_be_x64_sv_scan_blks(blks, al_wrap((i + 1)), n, fn_lbl_map, deps)
                } else {
                    cons(None, None)
                }
            } else if ((top == "tailcall.clo") || (top == "h.catch-ret")) {
                cons(None, None)
            } else {
                xa_be_x64_sv_scan_blks(blks, al_wrap((i + 1)), n, fn_lbl_map, deps)
            }
        }
    }
}

/// Initial optimistic scan over `funcs`, returning `(cons sv-map dep-alist)` for greatest-fixpoint single-value pruning.
pub fn xa_be_x64_sv_init_loop(funcs: Val, fn_lbl_map: Val, sv_m: Val, deps: Val) -> Val {
    if funcs.is_none() {
        cons(sv_m, deps)
    } else {
        let fn_ = head(funcs);
        let blks = xa_air_fn_blocks(fn_);
        let flbl = xa_be_x64_fn_lbl(xa_air_fn_name(fn_), fn_lbl_map);
        let sr = if al_truthy(&(xa_air_fn_no_sv_clear_p(fn_))) {
            cons(None, None)
        } else {
            xa_be_x64_sv_scan_blks(blks, 0, xa_air_v_nblks(blks), fn_lbl_map, None)
        };
        if al_truthy(&(head(sr))) {
            xa_be_x64_sv_init_loop(tail(funcs), fn_lbl_map, map_put(sv_m, flbl, true), (if tail(sr).is_none() { deps } else { cons(cons(flbl, tail(sr)), deps) }))
        } else {
            xa_be_x64_sv_init_loop(tail(funcs), fn_lbl_map, sv_m, deps)
        }
    }
}

/// One pruning pass of greatest-fixpoint single-value analysis over `deps`, returning `(list sv-m1 next-deps changed-p)`.
pub fn xa_be_x64_sv_prune_pass(deps: Val, sv_m: Val, keep: Val, chg: Val) -> Val {
    if deps.is_none() {
        vec![sv_m, keep, chg]
    } else {
        let ent = head(deps);
        let flbl = head(ent);
        if (!sv_m.contains_key(flbl)) {
            xa_be_x64_sv_prune_pass(tail(deps), sv_m, keep, chg)
        } else if al_truthy(&(xa_air_pwf_ro_cs_in_p(tail(ent), sv_m))) {
            xa_be_x64_sv_prune_pass(tail(deps), sv_m, cons(ent, keep), chg)
        } else {
            xa_be_x64_sv_prune_pass(tail(deps), map_del(sv_m, flbl), keep, true)
        }
    }
}

/// Iterate single-value tailcall pruning to a fixed point.
pub fn xa_be_x64_sv_fixpoint(deps: Val, sv_m: Val) -> Val {
    let pr = xa_be_x64_sv_prune_pass(deps, sv_m, None, None);
    if al_truthy(&(nth(2, pr))) {
        xa_be_x64_sv_fixpoint(nth(1, pr), nth(0, pr))
    } else {
        nth(0, pr)
    }
}

/// Compute the exact set of module function labels guaranteed to return with `gs:[224] == 0`.
pub fn xa_be_x64_compute_sv_lbls(funcs: Val, fn_lbl_map: Val) -> Val {
    let ir = xa_be_x64_sv_init_loop(funcs, fn_lbl_map, HashMap::new(), None);
    if tail(ir).is_none() {
        head(ir)
    } else {
        xa_be_x64_sv_fixpoint(tail(ir), head(ir))
    }
}

/// Classify a call for transitive GC analysis. Only explicit, audited runtime
/// entries qualify; an instruction-level `nogc` hint is not a transitive proof.
/// Tail calls carrying `(attr ret-guard ...)` lower through `rt_tail_guard`, so
/// they are excluded to stay aligned with MIR verification.
// local
fn xa_be_x64_nogc_call_deps(op: Val, args: Val, attrs: Val, deps: Val) -> Val {
    let callee = xa_air_v_callee_name(args);
    if (callee.is_none() ||
        al_truthy(&(xa_air_v_has_attr_p(attrs, "safepoint"))) ||
        al_truthy(&(xa_air_v_has_attr_p(attrs, "ret-guard")))) {
        None
    } else if al_truthy(&(xa_air_v_call_op_p(op))) {
        cons(callee, (if al_eq(deps, true) { None } else { deps }))
    } else if (al_truthy(&(xa_be_x64_rt_nogc_p(callee))) &&
        (!(al_truthy(&(string_eq_at(callee, 0, "rt_arena_"))))) &&
        (!((op == "tailcall.rt") && al_truthy(&(xa_be_x64_rt_variadic_p(callee)))))) {
        deps
    } else {
        None
    }
}

/// Scan one block's instructions. Dependencies are t (none yet), a nonempty
/// list of callees, or nil for a locally unproved function.
// local
fn xa_be_x64_nogc_inst_deps(insts: Val, i: Val, n: Val, deps: Val) -> Val {
    if (deps.is_none() || (i >= n)) {
        deps
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let d1 = (if (al_truthy(&(xa_air_v_call_op_p(op))) || (op == "call.rt")) { xa_be_x64_nogc_call_deps(op, xa_air_inst_args(ins), xa_air_inst_attrs(ins), deps) } else { (if ((op == "h.const") || (op == "h.refine")) { deps } else { (if al_truthy(&(string_eq_at(op, 0, "v."))) { deps } else { (if (al_truthy(&(string_eq_at(op, 0, "l."))) &&
            (!((op == "l.alloc") ||
                (op == "l.alloc.fill") ||
                (op == "l.gc.poll") ||
                (op == "l.sys") ||
                (op == "l.store.wb")))) { deps } else { None }) }) }) });
        xa_be_x64_nogc_inst_deps(insts, al_wrap((i + 1)), n, d1)
    }
}

/// Scan every block, including cold overflow paths and tail jumps that leave
/// no MIR safepoint in this frame but can still allocate in the destination.
// local
fn xa_be_x64_nogc_blk_deps(blocks: Val, i: Val, n: Val, deps: Val) -> Val {
    if (deps.is_none() || (i >= n)) {
        deps
    } else {
        let blk = xa_air_v_blk_at(blocks, i);
        let ins = xa_air_blk_insts(blk);
        let tm = xa_air_blk_term(blk);
        let op = xa_air_term_op(tm).to_string();
        let args = xa_air_term_args(tm);
        let d1 = (if al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))) { None } else { (if (al_truthy(&(xa_air_v_call_op_p(op))) || (op == "tailcall.rt")) { xa_be_x64_nogc_call_deps(op, args, xa_air_term_attrs(tm), deps) } else { (if ((op == "ret") || (op == "jump") || (op == "br") || (op == "switch") || (op == "unreachable")) { deps } else { (if ((op == "trap") && (!(xa_air_v_op_arg1(head(args)).to_string() == "user"))) { deps } else { None }) }) }) });
        xa_be_x64_nogc_blk_deps(blocks, al_wrap((i + 1)), n, xa_be_x64_nogc_inst_deps(ins, 0, xa_air_v_ninsts(ins), d1))
    }
}

/// Collect optimistic candidates and edges. Calls to missing or GC-capable
/// functions are rejected by pruning, while closed recursive cycles survive.
// local
fn xa_be_x64_nogc_init(funcs: Val, candidates: Val, edges: Val) -> Val {
    if funcs.is_none() {
        cons(candidates, edges)
    } else {
        let fn_ = head(funcs);
        let nm = xa_air_fn_name(fn_);
        let blocks = xa_air_fn_blocks(fn_);
        let deps = xa_be_x64_nogc_blk_deps(blocks, 0, xa_air_v_nblks(blocks), true);
        xa_be_x64_nogc_init(tail(funcs), (if al_truthy(&(deps)) { map_put(candidates, nm, true) } else { candidates }), (if pairp(deps) { cons(cons(nm, deps), edges) } else { edges }))
    }
}

/// Prove transitive no-GC over the functions actually supplied to this backend
/// invocation. External callees (including other XAO shards) remain unknown.
pub fn xa_be_x64_compute_nogc_fns(funcs: Val) -> Val {
    let init = xa_be_x64_nogc_init(funcs, HashMap::new(), None);
    xa_be_x64_map_or_nil(xa_be_x64_sv_fixpoint(tail(init), head(init)))
}

/// Whitelist non-allocating runtime entries that never read/write `r12`/`r13` (neither inline nor out-of-line)
/// and never require GC-rooted argv staging.
pub fn xa_be_x64_rt_nhr_p(callee: Val) -> Val {
    if al_truthy(&(xa_be_x64_rt_nogc_p(callee))) {
        (
            (!(al_truthy(&(string_eq_at(callee, 0, "rt_arena_"))))) &&
            (
                (!al_truthy(&(xa_be_x64_rt_variadic_p(callee)))) &&
                (
                    (!(callee == "rt_rem_slot")) &&
                    (
                        (!(callee == "rt_b_recv_stash_put")) &&
                        (
                            (!(callee == "rt_ffi_memset")) &&
                            (
                                (!(callee == "rt_fatal_str")) &&
                                (
                                    (!(callee == "rt_w1d_in_nursery")) &&
                                    (
                                        (!(callee == "rt_w1d_vec_writable")) &&
                                        (
                                            (!(callee == "rt_w1d_hash_seed")) &&
                                            (
                                                (!(callee == "rt_w1d_strbuf_writable")) &&
                                                (
                                                    (!(callee == "rt_b_equal")) &&
                                                    (
                                                        (!(callee == "rt_equal_bool")) &&
                                                        (
                                                            (!(callee == "rt_b_map_get")) &&
                                                            (
                                                                (!(callee == "rt_b_map_has")) &&
                                                                (
                                                                    (!(callee == "rt_b_map_get_raw")) &&
                                                                    (
                                                                        (!(callee == "rt_b_map_get_id_sub")) &&
                                                                        (
                                                                            (!(callee == "rt_b_map_has_raw")) &&
                                                                            (
                                                                                (!(callee == "rt_b_map_get_str_sub")) &&
                                                                                (
                                                                                    (!(callee == "rt_b_map_get_sym_raw")) &&
                                                                                    (
                                                                                        (!(callee == "rt_b_map_has_sym_raw")) &&
                                                                                        (
                                                                                            (!(callee == "rt_map_get_str_range")) &&
                                                                                            (
                                                                                                (!(callee == "rt_b_fx_add")) &&
                                                                                                (
                                                                                                    (!(callee == "rt_b_fx_sub")) &&
                                                                                                    ((!(callee == "rt_b_fx_mul")) && ((!(callee == "rt_b_fx_div")) && (!(callee == "rt_b_fx_mod"))))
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
    } else {
        None
    }
}

/// Names of the raw-ABI module leaves (`no-tc`, such as Alien-S `call-leaf` targets) among the functions being compiled.
pub fn xa_be_x64_leaf_fns(funcs: Val, m: Val) -> Val {
    if funcs.is_none() {
        m
    } else if al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(head(funcs)), "no-tc"))) {
        xa_be_x64_leaf_fns(tail(funcs), map_put(m, xa_air_fn_name(head(funcs)), true))
    } else {
        xa_be_x64_leaf_fns(tail(funcs), m)
    }
}

/// A non-safepoint `call.rt` (site `nogc` hint, no GC/alloc/io effects) to a `no-tc` leaf compiled in the same module:
/// the callee runs without an Alien thread context, so it cannot reach the collector, and the caller's analysis may
/// treat the site as an ordinary call-graph edge whose callee body is then checked transitively.
pub fn xa_be_x64_leaf_call_p(op: Val, callee: Val, attrs: Val, leaf_m: Val) -> Val {
    if (!leaf_m.is_none()) {
        if (op == "call.rt") {
            if leaf_m.contains_key(callee) {
                if pairp(attrs) {
                    {
                        let ng = xa_air_v_get_attr(attrs, "nogc");
                        (
                            (!ng.is_none()) &&
                            ((!tail(ng).is_none()) && ((tail(xa_air_v_attr_eff_mask(attrs, 0, None)) & 28) == 0))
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

/// Classify a call for transitive no-heap-regs analysis (strictly stronger than `nogc`: rejects heap-reg RT helpers,
/// variadic staging calls, and `ret-guard` tail calls lowered through `rt_tail_guard`, so `r12`/`r13` can be
/// unlocked as callee-saved GPRs in uncounted frames).
// local
fn xa_be_x64_nhr_call_deps(op: Val, args: Val, attrs: Val, deps: Val, leaf_m: Val) -> Val {
    let callee = xa_air_v_callee_name(args);
    if (callee.is_none() ||
        al_truthy(&(xa_air_v_has_attr_p(attrs, "safepoint"))) ||
        al_truthy(&(xa_air_v_has_attr_p(attrs, "ret-guard")))) {
        None
    } else if al_truthy(&(xa_air_v_call_op_p(op))) {
        cons(callee, (if al_eq(deps, true) { None } else { deps }))
    } else if al_truthy(&(xa_be_x64_rt_nhr_p(callee))) {
        deps
    } else if al_truthy(&(xa_be_x64_leaf_call_p(op, callee, attrs, leaf_m))) {
        cons(callee, (if al_eq(deps, true) { None } else { deps }))
    } else {
        None
    }
}

/// Scan one block's instructions for no-heap-regs eligibility (excluding alloc, GC, WB, syscall, hp/hl, and fp.get).
// local
fn xa_be_x64_nhr_inst_deps(insts: Val, i: Val, n: Val, deps: Val, leaf_m: Val) -> Val {
    if (deps.is_none() || (i >= n)) {
        deps
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let d1 = (if (al_truthy(&(xa_air_v_call_op_p(op))) || (op == "call.rt")) { xa_be_x64_nhr_call_deps(op, xa_air_inst_args(ins), xa_air_inst_attrs(ins), deps, leaf_m) } else { (if ((op == "h.const") || (op == "h.refine")) { deps } else { (if al_truthy(&(string_eq_at(op, 0, "v."))) { deps } else { (if (al_truthy(&(string_eq_at(op, 0, "l."))) &&
            (!((op == "l.alloc") ||
                (op == "l.alloc.fill") ||
                (op == "l.gc.poll") ||
                (op == "l.sys") ||
                (op == "l.store.wb") ||
                (op == "l.fp.get") ||
                (op == "l.arena.enter") ||
                (op == "l.arena.exit") ||
                (op == "l.hp.get") ||
                (op == "l.hp.set") ||
                (op == "l.hl.get") ||
                (op == "l.hl.set")))) { deps } else { None }) }) }) });
        xa_be_x64_nhr_inst_deps(insts, al_wrap((i + 1)), n, d1, leaf_m)
    }
}

/// Scan all blocks of one function for no-heap-regs eligibility (rejecting handlers, user traps, and non-nhr calls).
// local
fn xa_be_x64_nhr_blk_deps(blocks: Val, i: Val, n: Val, deps: Val, leaf_m: Val) -> Val {
    if (deps.is_none() || (i >= n)) {
        deps
    } else {
        let blk = xa_air_v_blk_at(blocks, i);
        let ins = xa_air_blk_insts(blk);
        let tm = xa_air_blk_term(blk);
        let op = xa_air_term_op(tm).to_string();
        let args = xa_air_term_args(tm);
        let d1 = (if al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))) { None } else { (if (al_truthy(&(xa_air_v_call_op_p(op))) || (op == "tailcall.rt")) { xa_be_x64_nhr_call_deps(op, args, xa_air_term_attrs(tm), deps, leaf_m) } else { (if ((op == "ret") || (op == "jump") || (op == "br") || (op == "switch") || (op == "unreachable")) { deps } else { (if ((op == "trap") && (!(xa_air_v_op_arg1(head(args)).to_string() == "user"))) { deps } else { None }) }) }) });
        xa_be_x64_nhr_blk_deps(blocks, al_wrap((i + 1)), n, xa_be_x64_nhr_inst_deps(ins, 0, xa_air_v_ninsts(ins), d1, leaf_m), leaf_m)
    }
}

/// Collect optimistic no-heap-regs candidates and call-graph edges across `funcs` for GFP pruning.
// local
fn xa_be_x64_nhr_init(funcs: Val, candidates: Val, edges: Val, leaf_m: Val) -> Val {
    if funcs.is_none() {
        cons(candidates, edges)
    } else {
        let fn_ = head(funcs);
        let nm = xa_air_fn_name(fn_);
        let blocks = xa_air_fn_blocks(fn_);
        let deps = xa_be_x64_nhr_blk_deps(blocks, 0, xa_air_v_nblks(blocks), true, leaf_m);
        xa_be_x64_nhr_init(tail(funcs), (if al_truthy(&(deps)) { map_put(candidates, nm, true) } else { candidates }), (if pairp(deps) { cons(cons(nm, deps), edges) } else { edges }), leaf_m)
    }
}

/// Prove transitive no-heap-regs over `funcs`: functions in the returned map never read/write `r12`/`r13`
/// directly or transitively (even across mutual recursion) and can unlock `r12`/`r13` as callee-saved GPRs.
pub fn xa_be_x64_compute_nhr_fns(funcs: Val) -> Val {
    let init = xa_be_x64_nhr_init(funcs, HashMap::new(), None, xa_be_x64_leaf_fns(funcs, HashMap::new()));
    xa_be_x64_map_or_nil(xa_be_x64_sv_fixpoint(tail(init), head(init)))
}

/// Build a hoisted `(nhr-fns . nhr-target)` context once per module/chunk (or nil when no function qualifies).
pub fn xa_be_x64_mk_nhr_ctx(funcs: Val, target: Val) -> Val {
    if (target.is_none() || (!(xa_air_ra_tgt_name(target) == "x86-64"))) {
        None
    } else {
        let nhr = xa_be_x64_compute_nhr_fns(funcs);
        if nhr.is_none() {
            None
        } else {
            cons(nhr, xa_air_ra_target_x64_for_nhr(target))
        }
    }
}

/// Single-function no-heap-regs check for callers without module-wide facts: succeeds on leaf, RT-nhr-only,
/// or purely self-recursive functions.
pub fn xa_be_x64_fn_local_nhr_p(air_fn: Val) -> Val {
    let blocks = xa_air_fn_blocks(air_fn);
    let deps = xa_be_x64_nhr_blk_deps(blocks, 0, xa_air_v_nblks(blocks), true, None);
    if deps.is_none() {
        None
    } else if al_eq(deps, true) {
        true
    } else {
        xa_be_x64_jrf_all_p(deps, xa_air_fn_name(air_fn))
    }
}

/// Initial IPRA state `(vec leaf-m name-m lbl-m callee-m)` (no-tc no-heap-regs leaves; callee name and label -> mask;
/// leaves called from inside the module), or nil.
pub fn xa_be_x64_ipra_init(funcs: Val, nhr_ctx: Val) -> Val {
    let nhr = (if pairp(nhr_ctx) { head(nhr_ctx) } else { None });
    if (!al_truthy(&(xa_cmod_map_p(nhr)))) {
        None
    } else {
        let leaf_m = xa_be_x64_ipra_leaf_set(funcs, nhr, HashMap::new());
        if (leaf_m.len() == 0) {
            None
        } else {
            vec![leaf_m, HashMap::new(), HashMap::new(), xa_be_x64_ipra_callees(funcs, leaf_m, HashMap::new())]
        }
    }
}

/// Leaves in `leaf-m` that some function in `funcs` reaches through a raw leaf call (xa-be-x64-leaf-call-p).
pub fn xa_be_x64_ipra_callees(funcs: Val, leaf_m: Val, m: Val) -> Val {
    if funcs.is_none() {
        m
    } else {
        let blocks = xa_air_fn_blocks(head(funcs));
        xa_be_x64_ipra_callees(tail(funcs), leaf_m, xa_be_x64_ipra_callees_blks(blocks, 0, xa_air_v_nblks(blocks), leaf_m, m))
    }
}

/// Block walk of xa-be-x64-ipra-callees.
pub fn xa_be_x64_ipra_callees_blks(blocks: Val, i: Val, n: Val, leaf_m: Val, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        let insts = xa_air_blk_insts(xa_air_v_blk_at(blocks, i));
        xa_be_x64_ipra_callees_blks(blocks, al_wrap((i + 1)), n, leaf_m, xa_be_x64_ipra_callees_insts(insts, 0, xa_air_v_ninsts(insts), leaf_m, m))
    }
}

/// Instruction walk of xa-be-x64-ipra-callees.
pub fn xa_be_x64_ipra_callees_insts(insts: Val, j: Val, n: Val, leaf_m: Val, m: Val) -> Val {
    if (j >= n) {
        m
    } else {
        let ins = xa_air_v_inst_at(insts, j);
        let args = xa_air_inst_args(ins);
        let callee = (if pairp(args) { xa_air_v_callee_name(args) } else { None });
        xa_be_x64_ipra_callees_insts(insts, al_wrap((j + 1)), n, leaf_m, if (stringp(callee) &&
                al_truthy(&(xa_be_x64_leaf_call_p(xa_air_inst_op(ins).to_string(), callee, xa_air_inst_attrs(ins), leaf_m)))) {
            map_put(m, callee, true)
        } else {
            m
        })
    }
}

/// True when `m` is a non-empty map (a module-wide fact set rather than a tag like 'local).
pub fn xa_cmod_map_p(m: Val) -> Val {
    ((!m.is_none()) && ((!symbolp(m)) && ((!pairp(m)) && (m.len() > 0))))
}

/// Names of the `no-tc` functions in `funcs` that the no-heap-regs analysis proved (their r12/r13 are saved) and
/// whose parameters and results are all integers or raw pointers (an FP/SIMD value crosses the call in XMM registers,
/// which the narrowed clobbers never list).
pub fn xa_be_x64_ipra_leaf_set(funcs: Val, nhr: Val, m: Val) -> Val {
    if funcs.is_none() {
        m
    } else if (al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(head(funcs)), "no-tc"))) &&
        nhr.contains_key(xa_air_fn_name(head(funcs))) &&
        al_truthy(&(xa_be_x64_ipra_int_params_p(xa_air_fn_params(head(funcs))))) &&
        al_truthy(&(xa_be_x64_ipra_int_tys_p(xa_air_fn_rets(head(funcs)))))) {
        xa_be_x64_ipra_leaf_set(tail(funcs), nhr, map_put(m, xa_air_fn_name(head(funcs)), true))
    } else {
        xa_be_x64_ipra_leaf_set(tail(funcs), nhr, m)
    }
}

/// True for the integer and raw-pointer AIR types that travel in GPRs only.
pub fn xa_be_x64_ipra_int_ty_p(ty: Val) -> Val {
    let t0 = (if stringp(ty) { ty } else { ty.to_string() });
    (
        (t0 == "i64") ||
        ((t0 == "i32") || ((t0 == "i16") || ((t0 == "i8") || ((t0 == "b1") || (t0 == "ptr")))))
    )
}

/// True when every type in the list is an integer or raw pointer type.
pub fn xa_be_x64_ipra_int_tys_p(tys: Val) -> Val {
    if tys.is_none() {
        true
    } else if al_truthy(&(xa_be_x64_ipra_int_ty_p(head(tys)))) {
        xa_be_x64_ipra_int_tys_p(tail(tys))
    } else {
        None
    }
}

/// True when every `(name type)` parameter has an integer or raw pointer type.
pub fn xa_be_x64_ipra_int_params_p(ps: Val) -> Val {
    if ps.is_none() {
        true
    } else if (pairp(head(ps)) &&
        pairp(tail(head(ps))) &&
        al_truthy(&(xa_be_x64_ipra_int_ty_p(nth(1, head(ps)))))) {
        xa_be_x64_ipra_int_params_p(tail(ps))
    } else {
        None
    }
}

/// True when every call argument is an integer literal or an integer/pointer variable.
pub fn xa_be_x64_ipra_int_args_p(args: Val, valtbl: Val) -> Val {
    if args.is_none() {
        true
    } else if al_eq(xa_air_v_op_tag(head(args)), sym("imm-i")) {
        xa_be_x64_ipra_int_args_p(tail(args), valtbl)
    } else if (al_eq(xa_air_v_op_tag(head(args)), sym("var")) &&
        al_truthy(&(xa_be_x64_ipra_int_ty_p(xa_air_v_op_type(head(args), valtbl))))) {
        xa_be_x64_ipra_int_args_p(tail(args), valtbl)
    } else {
        None
    }
}

/// True when every `(name type)` destination has an integer or raw pointer type.
pub fn xa_be_x64_ipra_int_dsts_p(ds: Val) -> Val {
    if ds.is_none() {
        true
    } else if al_truthy(&(xa_be_x64_ipra_int_ty_p(xa_air_v_param_type(head(ds))))) {
        xa_be_x64_ipra_int_dsts_p(tail(ds))
    } else {
        None
    }
}

/// Records the clobber mask of a just-compiled leaf under its name and every entry label of its IR.
pub fn xa_be_x64_ipra_record(ipra: Val, fn_: Val, ir: Val) -> Val {
    if (ipra.is_none() || (!ipra[0].contains_key(xa_air_fn_name(fn_)))) {
        ipra
    } else {
        let mask = xa_be_x64_ipra_ir_mask(ir, xa_be_x64_ipra_own_lbls(ir, HashMap::new()), ipra[2], 0);
        if (mask < 0) {
            ipra
        } else {
            vec![
                ipra[0],
                map_put(ipra[1], xa_air_fn_name(fn_), mask),
                xa_be_x64_ipra_put_lbls(ir, mask, ipra[2]),
                ipra[3]
            ]
        }
    }
}

/// String labels defined in a function's IR (its entry label and aliases).
pub fn xa_be_x64_ipra_own_lbls(ir: Val, m: Val) -> Val {
    if ir.is_none() {
        m
    } else if ((head(head(ir)) == 0) && stringp(nth(1, head(ir)))) {
        xa_be_x64_ipra_own_lbls(tail(ir), map_put(m, nth(1, head(ir)), true))
    } else {
        xa_be_x64_ipra_own_lbls(tail(ir), m)
    }
}

/// Maps every string label defined in `ir` to `mask`.
pub fn xa_be_x64_ipra_put_lbls(ir: Val, mask: Val, m: Val) -> Val {
    if ir.is_none() {
        m
    } else if ((head(head(ir)) == 0) && stringp(nth(1, head(ir)))) {
        xa_be_x64_ipra_put_lbls(tail(ir), mask, map_put(m, nth(1, head(ir)), mask))
    } else {
        xa_be_x64_ipra_put_lbls(tail(ir), mask, m)
    }
}

/// Mask contribution of a call or jump target: local numeric labels and the function's own labels add nothing, a
/// no-return runtime error entry never comes back, a recorded leaf adds its mask, anything else is unknown (-1).
pub fn xa_be_x64_ipra_tgt_mask(tgt: Val, own: Val, lbl_m: Val) -> Val {
    if numberp(tgt) {
        0
    } else if (!stringp(tgt)) {
        -1
    } else if own.contains_key(tgt) {
        0
    } else if al_truthy(&(xa_be_x64_noreturn_rt_p(tgt))) {
        0
    } else if lbl_m.contains_key(tgt) {
        lbl_m.get(tgt)
    } else {
        -1
    }
}

/// GPRs (read or) written by one final IR instruction for IPRA, or -1 when it is outside the audited set or writes
/// an FP/SIMD register.
pub fn xa_be_x64_ipra_ins_mask(ins: Val, own: Val, lbl_m: Val) -> Val {
    let op = head(ins);
    match op {
        9 => {
            xa_be_x64_ipra_tgt_mask(nth(1, ins), own, lbl_m)
        }
        5 | 6 => {
            xa_be_x64_ipra_tgt_mask(nth(2, ins), own, lbl_m)
        }
        7 | 8 => {
            xa_be_x64_ipra_tgt_mask(nth(1, ins), own, lbl_m)
        }
        20 | 21 | 75 => {
            0
        }
        18 | 19 | 57 => {
            al_wrap((1 << (nth(1, ins) & 63)))
        }
        79 | 92 => {
            -1
        }
        _ => {
            xa_be_x64_ccw_ins_gpr_mask(ins)
        }
    }
}

/// Union of the instruction masks of `ir` restricted to the caller-saved GPRs (callee-saved ones are restored by
/// every function's own frame), or -1 as soon as one instruction is unknown.
pub fn xa_be_x64_ipra_ir_mask(ir: Val, own: Val, lbl_m: Val, acc: Val) -> Val {
    if ir.is_none() {
        (acc & 4039)
    } else {
        let m = xa_be_x64_ipra_ins_mask(head(ir), own, lbl_m);
        if (m < 0) {
            -1
        } else {
            xa_be_x64_ipra_ir_mask(tail(ir), own, lbl_m, (acc | m))
        }
    }
}

/// Caller-saved allocatable GPR names by register number (r11 is the reserved scratch and never allocated).
pub fn xa_be_x64_ipra_gpr_name(r: Val) -> Val {
    match r {
        0 => {
            "rax"
        }
        1 => {
            "rcx"
        }
        2 => {
            "rdx"
        }
        6 => {
            "rsi"
        }
        7 => {
            "rdi"
        }
        8 => {
            "r8"
        }
        9 => {
            "r9"
        }
        10 => {
            "r10"
        }
        _ => {
            None
        }
    }
}

/// Register names for the bits of `mask` among `regs`.
pub fn xa_be_x64_ipra_mask_names(regs: Val, mask: Val, acc: Val) -> Val {
    if regs.is_none() {
        reverse(acc)
    } else if ((mask & al_wrap((1 << (head(regs) & 63)))) == 0) {
        xa_be_x64_ipra_mask_names(tail(regs), mask, acc)
    } else {
        xa_be_x64_ipra_mask_names(tail(regs), mask, cons(xa_be_x64_ipra_gpr_name(head(regs)), acc))
    }
}

/// Narrow the MIR clobbers of every eligible raw leaf call (see xa-be-x64-ipra-site-mask) in `mir` (the
/// xa-be-x64-build-mir-nogc result). MIR block i and instruction j mirror AIR block i, instruction j.
pub fn xa_be_x64_ipra_apply(mir: Val, air_fn: Val, ipra_m: Val) -> Val {
    let blocks = xa_air_fn_blocks(air_fn);
    if (ipra_m.is_none() ||
        (ipra_m.len() == 0) ||
        al_truthy(&(xa_air_ra_blocks_have_handler_p(blocks, 0, xa_air_v_nblks(blocks))))) {
        mir
    } else {
        let mfn = nth(0, mir);
        cons(
            vec_set(
                mfn,
                3,
                xa_be_x64_ipra_apply_blks(blocks, 0, xa_air_v_nblks(blocks), xa_air_ra_mfn_blks(mfn), ipra_m, xa_air_fn_valtbl(air_fn))
            ),
            tail(mir)
        )
    }
}

/// Rewrites the MIR blocks for xa-be-x64-ipra-apply, returning the updated block vector.
pub fn xa_be_x64_ipra_apply_blks(blocks: Val, i: Val, n: Val, mblks: Val, ipra_m: Val, valtbl: Val) -> Val {
    if (i >= n) {
        mblks
    } else {
        let insts = xa_air_blk_insts(xa_air_v_blk_at(blocks, i));
        let mb = al_vec_ref(mblks, i);
        let ms = xa_air_ra_mblk_minsts(mb);
        let ms1 = xa_be_x64_ipra_apply_insts(insts, 0, xa_air_v_ninsts(insts), ms, ipra_m, valtbl);
        xa_be_x64_ipra_apply_blks(blocks, al_wrap((i + 1)), n, (if al_eq(ms1, ms) { mblks } else { vec_set(mblks, i, vec_set(mb, 4, ms1)) }), ipra_m, valtbl)
    }
}

/// Replaces each eligible call minst by a plain (non-call) instruction with the narrowed explicit clobbers, returning
/// the updated instruction vector.
pub fn xa_be_x64_ipra_apply_insts(insts: Val, j: Val, n: Val, minsts: Val, ipra_m: Val, valtbl: Val) -> Val {
    if (j >= n) {
        minsts
    } else {
        let mi = al_vec_ref(minsts, j);
        let mask = xa_be_x64_ipra_site_mask(xa_air_v_inst_at(insts, j), mi, ipra_m, valtbl);
        xa_be_x64_ipra_apply_insts(insts, al_wrap((j + 1)), n, if (mask >= 0) {
            vec_set(
                minsts,
                j,
                xa_air_ra_mk_minst(
                    mi[0],
                    mi[1],
                    mi[2],
                    cons("flags", xa_be_x64_ipra_mask_names(vec![0, 1, 2, 6, 7, 8, 9, 10], mask, None)),
                    0
                )
            )
        } else {
            minsts
        }, ipra_m, valtbl)
    }
}

/// Clobbered GPR mask of an eligible site, or -1: a `nogc` call.rt (no GC/alloc/io effects) with at most six
/// integer/pointer arguments and results to a recorded leaf, whose MIR is a plain call (flag 2 only: no safepoint,
/// cold-call or other bits). Clearing that flag only changes the allocator's crossing and clobber sets: frame layout,
/// stack alignment and frameless decisions come from the AIR scan (xa-be-x64-scan-fn-frame), which still sees the call.
pub fn xa_be_x64_ipra_site_mask(ins: Val, mi: Val, ipra_m: Val, valtbl: Val) -> Val {
    let args = xa_air_inst_args(ins);
    let callee = (if pairp(args) { xa_air_v_callee_name(args) } else { None });
    if (stringp(callee) &&
        ipra_m.contains_key(callee) &&
        (mi[4] == 2) &&
        (xa_list_len(tail(args)) <= 6) &&
        al_truthy(&(xa_be_x64_ipra_int_args_p(tail(args), valtbl))) &&
        al_truthy(&(xa_be_x64_ipra_int_dsts_p(xa_air_inst_dsts(ins)))) &&
        al_truthy(&(xa_be_x64_leaf_call_p(xa_air_inst_op(ins).to_string(), callee, xa_air_inst_attrs(ins), ipra_m)))) {
        (ipra_m.get(callee) | (1 | xa_be_x64_ccw_entry_mask(xa_list_len(tail(args)))))
    } else {
        -1
    }
}

/// True when `insts[i..n)` uses ONLY strictly audited single-value ops, direct calls outside `mv-m`, and
/// positive-allowlisted runtime entries in `rt-m` (rejects all closure/HOF/JIT/try/parallel/unwind/MV entries).
// local
fn xa_air_ipa_svnm_local_insts_ok_p(insts: Val, i: i64, n: i64, mv_m: Val, rt_m: Val) -> bool {
    if (i >= n) {
        true
    } else {
        let ins = al_vec_ref(insts, i);
        let ds = xa_air_inst_dsts(ins);
        let op = xa_air_inst_op(ins).to_string();
        let args = xa_air_inst_args(ins);
        if (pairp(ds) && pairp(tail(ds))) {
            None
        } else if ((op == "call") || (op == "call.u")) {
            let cnm = if (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))) {
                xa_air_v_op_arg1(head(args)).to_string()
            } else {
                ""
            };
            if ((cnm == "") || mv_m.contains_key(cnm)) {
                None
            } else {
                xa_air_ipa_svnm_local_insts_ok_p(insts, al_wrap((i + 1)), n, mv_m, rt_m)
            }
        } else if (op == "call.rt") {
            let rtn = if (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))) {
                xa_air_v_op_arg1(head(args)).to_string()
            } else {
                ""
            };
            if ((!(rtn == "")) && (al_truthy(&(xa_be_x64_peep_rt_sv_p(rtn))) || rt_m.contains_key(rtn))) {
                xa_air_ipa_svnm_local_insts_ok_p(insts, al_wrap((i + 1)), n, mv_m, rt_m)
            } else {
                None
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
            xa_air_ipa_svnm_local_insts_ok_p(insts, al_wrap((i + 1)), n, mv_m, rt_m)
        } else {
            None
        }
    }
}

/// True when every block in `blks[b..nb)` has only single-value returns/calls, no `mv-m` calls/tailcalls, and no `handler`.
// local
fn xa_air_ipa_svnm_local_blks_ok_p(blks: Val, b: i64, nb: i64, mv_m: Val, rt_m: Val) -> bool {
    if (b >= nb) {
        true
    } else {
        let blk = al_vec_ref(blks, b);
        let ins = xa_air_blk_insts(blk);
        let tm = xa_air_blk_term(blk);
        let top = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
        let targs = (if tm.is_none() { None } else { xa_air_term_args(tm) });
        if al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))) {
            None
        } else if ((top == "tailcall") || (top == "tailcall.u")) {
            if (pairp(targs) &&
                al_eq(xa_air_v_op_tag(head(targs)), sym("imm-sym")) &&
                (!mv_m.contains_key(xa_air_v_op_arg1(head(targs)).to_string())) &&
                al_truthy(&(xa_air_ipa_svnm_local_insts_ok_p(ins, 0, ins.len(), mv_m, rt_m)))) {
                xa_air_ipa_svnm_local_blks_ok_p(blks, al_wrap((b + 1)), nb, mv_m, rt_m)
            } else {
                None
            }
        } else if (((top == "ret") && (xa_list_len(targs) <= 1)) ||
            (top == "jump") ||
            (top == "br") ||
            (top == "switch") ||
            (top == "trap") ||
            (top == "unreachable")) {
            if al_truthy(&(xa_air_ipa_svnm_local_insts_ok_p(ins, 0, ins.len(), mv_m, rt_m))) {
                xa_air_ipa_svnm_local_blks_ok_p(blks, al_wrap((b + 1)), nb, mv_m, rt_m)
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// True when any `".lambda"` prefix of `nm` starting at `pos` appears in `mv-m`.
// local
fn xa_air_m4b_in_mvm_dot(nm: String, pos: i64, mv_m: Val) -> bool {
    let p = string_find(nm, ".lambda", pos);
    if (p < 0) {
        None
    } else if ((p > 0) &&
        mv_m.contains_key((&nm[0..p] /* approximate: byte-string sub, panics off a UTF-8 boundary */))) {
        true
    } else {
        xa_air_m4b_in_mvm_dot(nm, al_wrap((p + 1)), mv_m)
    }
}

/// True when any `"_"`-delimited owner prefix of `"__air_lam_<owner>_..."` starting at `pos` appears in `mv-m`.
// local
fn xa_air_m4b_in_mvm_airlam(nm: String, pos: i64, mv_m: Val) -> bool {
    let p = string_find(nm, "_", pos);
    if (p < 0) {
        None
    } else if ((p > 10) &&
        mv_m.contains_key((&nm[10..p] /* approximate: byte-string sub, panics off a UTF-8 boundary */))) {
        true
    } else {
        xa_air_m4b_in_mvm_airlam(nm, al_wrap((p + 1)), mv_m)
    }
}

/// True when `nm` or any lifted-lambda owner prefix (`<owner>.lambda*` or `__air_lam_<owner>_*`) appears in `mv-m`.
// local
fn xa_air_m4b_in_mvm_p(nm: String, mv_m: Val) -> bool {
    if mv_m.contains_key(nm) {
        true
    } else {
        al_or(
            xa_air_m4b_in_mvm_dot(nm, 0, mv_m),
            || if (nm.len() > 10) {
                if al_truthy(&(string_eq_at(nm, 0, "__air_lam_"))) {
                    xa_air_m4b_in_mvm_airlam(nm, 10, mv_m)
                } else {
                    None
                }
            } else {
                None
            }
        )
    }
}

/// Tag one AIR-L function with `"sv-clean-x64"` inside a closed-world standalone ELF when outside `mv-m` (which holds
/// every MV producer, every MV caller, every transitive tail-callee of any MV caller, and every non-clean callee when
/// closures could be called by an MV caller) and locally proven single-value clean under positive allowlist `rt-m`.
pub fn xa_air_ipa_svnm_tag_one_x64(fn_: Val, mv_ctx: Val) -> Val {
    let mv_m = head(mv_ctx);
    let rt_m = tail(mv_ctx);
    let nm = xa_air_fn_name(fn_).to_string();
    let at = xa_air_fn_attrs(fn_);
    let blks = xa_air_fn_blocks(fn_);
    let nb = blks.len();
    if ((nb > 0) &&
        (!(al_truthy(&(xa_air_m4b_in_mvm_p(nm, mv_m))))) &&
        (xa_list_len(xa_air_fn_rets(fn_)) <= 1) &&
        (!(al_truthy(&(xa_air_v_has_attr_p(at, "sv-nomv"))))) &&
        (!(al_truthy(&(xa_air_v_has_attr_p(at, "sv-clean-x64"))))) &&
        (!(al_truthy(&(xa_air_v_has_attr_p(at, "entry"))))) &&
        (!(al_truthy(&(xa_air_v_has_attr_p(at, "ffi-export"))))) &&
        (!(al_truthy(&(xa_air_v_has_attr_p(at, "no-tc"))))) &&
        (!(al_truthy(&(xa_air_v_has_attr_p(at, "raw-mv"))))) &&
        (!(al_truthy(&(xa_air_v_has_attr_p(at, "var-results"))))) &&
        (!(al_truthy(&(xa_air_v_has_attr_p(at, "isr"))))) &&
        (!(al_truthy(&(xa_air_v_has_attr_p(at, "noguard"))))) &&
        al_truthy(&(xa_air_ipa_svnm_local_blks_ok_p(blks, 0, nb, mv_m, rt_m)))) {
        xa_air_mk_fn(
            xa_air_fn_name(fn_),
            xa_air_fn_params(fn_),
            xa_air_fn_rets(fn_),
            xa_air_fn_effects(fn_),
            xa_air_fn_caps(fn_),
            blks,
            xa_air_fn_valtbl(fn_),
            xa_air_fn_valord(fn_),
            xa_air_fn_blkidx(fn_),
            cons("sv-clean-x64", at)
        )
    } else {
        fn_
    }
}

/// True when any instruction in `insts[i..n)` invokes `rt_ffi_f64_dot_norm_ptr` or has >1 destinations.
// local
fn xa_air_ipa_svnm_insts_mv_p(insts: Val, i: i64, n: i64) -> bool {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(insts, i);
        let ds = xa_air_inst_dsts(ins);
        if (pairp(ds) && pairp(tail(ds))) {
            true
        } else {
            let op = xa_air_inst_op(ins).to_string();
            let args = xa_air_inst_args(ins);
            if ((op == "call.rt") &&
                pairp(args) &&
                al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) &&
                (xa_air_v_op_arg1(head(args)).to_string() == "rt_ffi_f64_dot_norm_ptr")) {
                true
            } else {
                xa_air_ipa_svnm_insts_mv_p(insts, al_wrap((i + 1)), n)
            }
        }
    }
}

/// True when any block of `blks[b..nb)` returns >1 values or executes a multi-value call.
// local
fn xa_air_ipa_svnm_blks_mv_p(blks: Val, b: i64, nb: i64) -> bool {
    if (b >= nb) {
        None
    } else {
        let blk = al_vec_ref(blks, b);
        let tm = xa_air_blk_term(blk);
        let top = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
        if ((top == "ret") && (xa_list_len(xa_air_term_args(tm)) > 1)) {
            true
        } else {
            let ins = xa_air_blk_insts(blk);
            if al_truthy(&(xa_air_ipa_svnm_insts_mv_p(ins, 0, ins.len()))) {
                true
            } else {
                xa_air_ipa_svnm_blks_mv_p(blks, al_wrap((b + 1)), nb)
            }
        }
    }
}

/// True when any function in `fns` declares or emits multi-value returns or multi-result calls.
// local
fn xa_air_ipa_svnm_any_mv_p(fns: Val) -> bool {
    if fns.is_none() {
        None
    } else {
        let fn_ = head(fns);
        let at = xa_air_fn_attrs(fn_);
        let blks = xa_air_fn_blocks(fn_);
        if ((xa_list_len(xa_air_fn_rets(fn_)) > 1) ||
            al_truthy(&(xa_air_v_has_attr_p(at, "raw-mv"))) ||
            al_truthy(&(xa_air_v_has_attr_p(at, "var-results"))) ||
            al_truthy(&(xa_air_ipa_svnm_blks_mv_p(blks, 0, blks.len())))) {
            true
        } else {
            xa_air_ipa_svnm_any_mv_p(tail(fns))
        }
    }
}

/// Record direct tailcall targets of one non-clean function's blocks into `bad-tc`.
// local
fn xa_air_ipa_svnm_dirty_tc_blks(blks: Val, b: i64, nb: i64, bad_tc: Val) -> Val {
    if (b >= nb) {
        bad_tc
    } else {
        let tm = xa_air_blk_term(al_vec_ref(blks, b));
        let top = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
        let targs = (if tm.is_none() { None } else { xa_air_term_args(tm) });
        let m1 = if (((top == "tailcall") || (top == "tailcall.u")) &&
                pairp(targs) &&
                al_eq(xa_air_v_op_tag(head(targs)), sym("imm-sym"))) {
            map_put(bad_tc, xa_air_v_op_arg1(head(targs)).to_string(), true)
        } else {
            bad_tc
        };
        xa_air_ipa_svnm_dirty_tc_blks(blks, al_wrap((b + 1)), nb, m1)
    }
}

/// Collect direct tailcall targets of every function in `fns` outside `clean-m`.
// local
fn xa_air_ipa_svnm_dirty_tc(fns: Val, clean_m: Val, bad_tc: Val) -> Val {
    if fns.is_none() {
        bad_tc
    } else {
        let fn_ = head(fns);
        let nm = xa_air_fn_name(fn_).to_string();
        xa_air_ipa_svnm_dirty_tc(tail(fns), clean_m, if clean_m.contains_key(nm) {
            bad_tc
        } else {
            {
                let blks = xa_air_fn_blocks(fn_);
                xa_air_ipa_svnm_dirty_tc_blks(blks, 0, blks.len(), bad_tc)
            }
        })
    }
}

/// Attach `"sv-clean-x64"` to eligible callee-clean functions not tailcalled from non-clean callers.
// local
fn xa_air_ipa_svnm_tag_clean_loop(fns: Val, clean_m: Val, bad_tc: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else {
        let fn_ = head(fns);
        let nm = xa_air_fn_name(fn_).to_string();
        let at = xa_air_fn_attrs(fn_);
        let ok = (
            clean_m.contains_key(nm) &&
            (
                (!bad_tc.contains_key(nm)) &&
                (
                    (!(al_truthy(&(xa_air_v_has_attr_p(at, "sv-nomv"))))) &&
                    (
                        (!(al_truthy(&(xa_air_v_has_attr_p(at, "sv-clean-x64"))))) &&
                        (
                            (!(al_truthy(&(xa_air_v_has_attr_p(at, "entry"))))) &&
                            (
                                (!(al_truthy(&(xa_air_v_has_attr_p(at, "ffi-export"))))) &&
                                (
                                    (!(al_truthy(&(xa_air_v_has_attr_p(at, "no-tc"))))) &&
                                    (
                                        (!(al_truthy(&(xa_air_v_has_attr_p(at, "raw-mv"))))) &&
                                        (
                                            (!(al_truthy(&(xa_air_v_has_attr_p(at, "var-results"))))) &&
                                            (
                                                (!(al_truthy(&(xa_air_v_has_attr_p(at, "isr"))))) &&
                                                (!(al_truthy(&(xa_air_v_has_attr_p(at, "noguard")))))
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
        xa_air_ipa_svnm_tag_clean_loop(tail(fns), clean_m, bad_tc, cons(
            if al_truthy(&(ok)) {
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
                    cons("sv-clean-x64", at)
                )
            } else {
                fn_
            },
            acc
        ))
    }
}

/// Whole-module `-O1`/`-O2` x86-64 `"sv-clean-x64"` tagger: in single-value modules with zero multi-value returns or
/// multi-result calls, tags every callee-clean function (not tailcalled from a non-clean caller) so `xa-be-x64` elides
/// dead 13-byte `mov qword gs:[224], 0` epilogue clears without changing optimizer attributes.
pub fn xa_air_ipa_svnm_tag_clean_x64(fns: Val) -> Val {
    if (fns.is_none() || al_truthy(&(xa_air_ipa_svnm_any_mv_p(fns)))) {
        fns
    } else {
        let clean_m = xa_air_ipa_svnm_x64_clean_map(fns);
        if (clean_m.len() == 0) {
            fns
        } else {
            xa_air_ipa_svnm_tag_clean_loop(fns, clean_m, xa_air_ipa_svnm_dirty_tc(fns, clean_m, HashMap::new()), None)
        }
    }
}

/// Compile one AIR-L function with optional module-wide single-value, GC, and no-heap-regs facts.
pub fn xa_be_x64_compile_fn_with_facts_nhr(air_l_fn: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, fast_ra_p: Val, check_p: Val, target: Val, sv_m: Val, nogc_fns: Val, nhr_ctx: Val) -> Val {
    xa_be_x64_compile_fn_with_facts_ipra(air_l_fn, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target, sv_m, nogc_fns, nhr_ctx, None)
}

/// As xa-be-x64-compile-fn-with-facts-nhr, also narrowing the clobbers of raw leaf calls to the callee masks in `ipra-m`.
pub fn xa_be_x64_compile_fn_with_facts_ipra(air_l_fn0: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, fast_ra_p: Val, check_p: Val, target: Val, sv_m: Val, nogc_fns: Val, nhr_ctx: Val, ipra_m: Val) -> Val {
    let mv_m = if ((!fn_lbl_map.is_none()) && fn_lbl_map.contains_key(sym("xa-mv-excl-map"))) {
        fn_lbl_map.get(sym("xa-mv-excl-map"))
    } else {
        None
    };
    let air_l_fn = (if (!mv_m.is_none()) { xa_air_ipa_svnm_tag_one_x64(air_l_fn0, mv_m) } else { air_l_fn0 });
    let wide_site = xa_be_x64_wide_abi_site(air_l_fn);
    if wide_site.is_none() {
        xa_be_x64_compile_fn_ra_sv_td_ipra(air_l_fn, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target, sv_m, None, nogc_fns, nhr_ctx, ipra_m)
    } else {
        xa_air_err(concat("x64 SIMD: 256-bit vector crosses a function boundary as ", concat(wide_site, concat(" in ", xa_air_fn_name(air_l_fn).to_string()))))
    }
}

/// Compile one AIR-L function with optional module-wide single-value and GC facts (using local no-heap-regs check).
// local
fn xa_be_x64_compile_fn_with_facts(air_l_fn: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, fast_ra_p: Val, check_p: Val, target: Val, sv_m: Val, nogc_fns: Val) -> Val {
    xa_be_x64_compile_fn_with_facts_nhr(air_l_fn, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target, sv_m, nogc_fns, sym("local"))
}

/// Compile one AIR-L function to x86-64 IR, returning an error value (fail closed) when a 256-bit vector would cross
/// a function boundary, which the SysV lowering cannot carry; otherwise `xa-be-x64-compile-fn-ra` does the work.
pub fn xa_be_x64_compile_fn_with_tgt(air_l_fn: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, fast_ra_p: Val, check_p: Val, target: Val) -> Val {
    xa_be_x64_compile_fn_with_facts(air_l_fn, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target, None, None)
}

/// An empty map as nil, so the boolean-join consumers (all nil-guarded) skip their per-branch lookups.
pub fn xa_be_x64_map_or_nil(m: Val) -> Val {
    if (m.len() == 0) {
        None
    } else {
        m
    }
}

/// xa-be-x64-ra-remat with the raw leaf call clobbers narrowed by `ipra-m` (callee name -> clobbered GPR mask) and
/// optional `fn-lbl-map` for exact self-tailcall label resolution. A function holding a dual-width AVX2 select
/// (xa-air-opt-lv-avx2-p) whose allocation leaves a 256-bit instruction without a register-resident lowering (the fast
/// allocator, or xa-be-x64-wide-unlowered-p: a spilled vector, or a load / store whose base and offset both spilled) is
/// allocated again with every select sent to its 128-bit arm (xa-air-opt-lv-avx2-strip-fn), so it never fails to
/// compile.
pub fn xa_be_x64_ra_remat_ipra(air_fn00: Val, fast_ra_p: Val, check_p: Val, target: Val, nogc_fns: Val, ipra_m: Val, fn_lbl_map: Val) -> Val {
    let dual = xa_air_opt_lv_avx2_p(air_fn00);
    let r = if (al_truthy(&(dual)) && al_truthy(&(fast_ra_p))) {
        None
    } else {
        xa_be_x64_ra_remat_core(air_fn00, fast_ra_p, check_p, target, nogc_fns, ipra_m, fn_lbl_map)
    };
    if (al_truthy(&(dual)) &&
        (r.is_none() ||
            al_truthy(&(xa_be_x64_wide_unlowered_p(nth(0, r), nth(1, nth(1, r)), xa_air_ra_res_loc_map(nth(2, r))))))) {
        xa_be_x64_ra_remat_core(xa_air_opt_lv_avx2_strip_fn(air_fn00), fast_ra_p, check_p, target, nogc_fns, ipra_m, fn_lbl_map)
    } else {
        r
    }
}

/// Collect all `val` function parameter names of `params` (candidates whose tag witness may be elided or split).
pub fn xa_be_x64_r1w_fix_params(params: Val, acc: Val) -> Val {
    if params.is_none() {
        acc
    } else {
        let p = head(params);
        let nm = xa_air_v_param_name(p);
        let ty = xa_air_v_param_type(p).to_string();
        xa_be_x64_r1w_fix_params(tail(params), (if (ty == "val") { map_put(acc, nm, true) } else { acc }))
    }
}

/// Scan `blocks[b..nb)` for bit 1 = any call/alloc/wb (`xa-air-l-r1w-calls-p`), bit 2 = any `tag0` `l.fix.word`.
pub fn xa_be_x64_r1w_pneed_insts(insts: Val, i: Val, n: Val, mask: Val) -> Val {
    if ((i >= n) || (mask == 3)) {
        mask
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let m1 = (if al_truthy(&(xa_air_l_r1w_call_ins_p(ins))) { (mask | 1) } else { mask });
        let m2 = if ((op == "l.fix.word") && al_truthy(&(xa_air_v_has_attr_p(xa_air_inst_attrs(ins), "tag0")))) {
            (m1 | 2)
        } else {
            m1
        };
        xa_be_x64_r1w_pneed_insts(insts, al_wrap((i + 1)), n, m2)
    }
}

/// True when `blocks[b..nb)` contains both a call/alloc safepoint and a `tag0` `l.fix.word`.
pub fn xa_be_x64_r1w_pneed_p(blocks: Val, b: Val, nb: Val, mask: Val) -> Val {
    if (mask == 3) {
        true
    } else if (b >= nb) {
        None
    } else {
        let insts = xa_air_blk_insts(al_vec_ref(blocks, b));
        xa_be_x64_r1w_pneed_p(blocks, al_wrap((b + 1)), nb, xa_be_x64_r1w_pneed_insts(insts, 0, insts.len(), mask))
    }
}

/// True when `op` is a pure non-branching op that cannot split a MIR basic block between `l.val.bits` and `l.and`.
// local
fn xa_be_x64_r1w_guard_safe_op_p(op: Val) -> Val {
    (
        (op == "l.val.bits") ||
        (
            (op == "l.or") ||
            (
                (op == "l.and") ||
                (
                    (op == "l.xor") ||
                    (
                        (op == "l.add") ||
                        (
                            (op == "l.sub") ||
                            (
                                (op == "l.shl") ||
                                (
                                    (op == "l.sar") ||
                                    (
                                        (op == "l.shr") ||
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
                                                                                    (op == "l.load") ||
                                                                                    ((op == "l.loadx") || ((op == "l.store") || ((op == "l.storex") || (op == "h.const"))))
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

/// Extract variable name `v` from 2-arg commutative `(op (var v) (imm-i k))` or `(op (imm-i k) (var v))`, else nil.
// local
fn xa_be_x64_r1w_var_imm_eq(as_: Val, k: Val) -> Val {
    if (!(pairp(as_) && pairp(tail(as_)) && tail(tail(as_)).is_none())) {
        None
    } else {
        let a0 = nth(0, as_);
        let a1 = nth(1, as_);
        if (al_eq(xa_air_v_op_tag(a0), sym("var")) &&
            al_eq(xa_air_v_op_tag(a1), sym("imm-i")) &&
            (xa_air_v_op_arg1(a1) == k)) {
            xa_air_v_op_arg1(a0)
        } else if (al_eq(xa_air_v_op_tag(a1), sym("var")) &&
            al_eq(xa_air_v_op_tag(a0), sym("imm-i")) &&
            (xa_air_v_op_arg1(a0) == k)) {
            xa_air_v_op_arg1(a1)
        } else {
            None
        }
    }
}

/// Scan `insts[i..end)` collecting in-block `(l.val.bits v)` definitions for any `val` variable `v`,
/// resetting whenever a MIR-block-splitting or unsafe op intervenes.
// local
fn xa_be_x64_r1w_blk_bits(insts: Val, i: Val, end: Val, bits_m: Val) -> Val {
    if (i >= end) {
        bits_m
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let ds = xa_air_inst_dsts(ins);
        let as_ = xa_air_inst_args(ins);
        if (!al_truthy(&(xa_be_x64_r1w_guard_safe_op_p(op)))) {
            xa_be_x64_r1w_blk_bits(insts, al_wrap((i + 1)), end, HashMap::new())
        } else if ((op == "l.val.bits") &&
            pairp(ds) &&
            tail(ds).is_none() &&
            pairp(as_) &&
            tail(as_).is_none() &&
            al_eq(xa_air_v_op_tag(head(as_)), sym("var"))) {
            xa_be_x64_r1w_blk_bits(insts, al_wrap((i + 1)), end, map_put(bits_m, xa_air_v_dst_name(head(ds)), xa_air_v_op_arg1(head(as_))))
        } else {
            xa_be_x64_r1w_blk_bits(insts, al_wrap((i + 1)), end, bits_m)
        }
    }
}

/// Record `pos` under every GPR register saved to a non-GC raw slot in one CSP save pair list.
// local
fn xa_be_x64_r1w_csp_raw_pairs(pos: Val, pairs: Val, m: Val) -> Val {
    if pairs.is_none() {
        m
    } else {
        let sv = head(pairs);
        let rl = nth(0, sv);
        let sl = nth(1, sv);
        xa_be_x64_r1w_csp_raw_pairs(pos, tail(pairs), if (al_truthy(&(xa_air_ra_raw_slot_p(sl))) && stringp(rl)) {
            map_put(m, rl, cons(pos, m.get(rl)))
        } else {
            m
        })
    }
}

/// Build `reg -> descending raw-CSP pos list` across RA `save-plan` (which is in ascending pos order).
// local
fn xa_be_x64_r1w_csp_raw_pos(plan: Val, m: Val) -> Val {
    if plan.is_none() {
        m
    } else {
        let ent = head(plan);
        xa_be_x64_r1w_csp_raw_pos(tail(plan), xa_be_x64_r1w_csp_raw_pairs(head(ent), tail(ent), m))
    }
}

/// Reverse every position list in `reg -> pos-list` map `m` so each list is ascending for `xa-air-ra-ranges-keep-across`.
// local
fn xa_be_x64_r1w_rev_pos_m(ks: Val, m: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        xa_be_x64_r1w_rev_pos_m(tail(ks), m, map_put(acc, head(ks), reverse(m.get(head(ks)))))
    }
}

/// Collect exact vreg IDs whose live ranges actually cross a CSP position where their assigned GPR is raw-saved.
// local
fn xa_be_x64_r1w_csp_raw_vids_loop(ivs: Val, loc_map: Val, rpos_m: Val, acc: Val) -> Val {
    if ivs.is_none() {
        acc
    } else {
        let iv = head(ivs);
        let vid = iv[0];
        let loc = loc_map.get(vid);
        let ps = (if stringp(loc) { rpos_m.get(loc) } else { None });
        let hit = (pairp(ps) && pairp(xa_air_ra_ranges_keep_across(ps, xa_air_ra_iv_ranges(iv), None)));
        xa_be_x64_r1w_csp_raw_vids_loop(tail(ivs), loc_map, rpos_m, (if al_truthy(&(hit)) { map_put(acc, vid, true) } else { acc }))
    }
}

/// Compute the set of vreg IDs live across at least one CSP raw-slot save of their assigned GPR.
// local
fn xa_be_x64_r1w_csp_raw_vids(ra: Val, loc_map: Val) -> Val {
    let plan = xa_air_ra_res_save_plan(ra);
    if plan.is_none() {
        HashMap::new()
    } else {
        let rpm0 = xa_be_x64_r1w_csp_raw_pos(plan, HashMap::new());
        if (rpm0.len() == 0) {
            HashMap::new()
        } else {
            let rpm = xa_be_x64_r1w_rev_pos_m(map_keys(rpm0), rpm0, HashMap::new());
            let ivi = xa_air_ra_res_ivinfo(ra);
            if ivi.is_none() {
                HashMap::new()
            } else {
                xa_be_x64_r1w_csp_raw_vids_loop(xa_air_ra_ivinfo_ivs(ivi), loc_map, rpm, HashMap::new())
            }
        }
    }
}

/// True when SSA name `vn` is spilled to a non-GC raw stack slot (which can become raw `vkind = 2` via slot sharing/merges).
/// Note: paired straight-line CSP raw save/restore of a non-raw `vkind in {1, 3}, nfx = 0` GPR clears `rslots[off]` before
/// the cold call and reloads `vkind = 3, nfx = 0` (still R1-safe), losing only `aux.dec` (blocked via `raw-vids` below).
// local
fn xa_be_x64_r1w_raw_spilled_p(vn: Val, vmap: Val, loc_map: Val) -> Val {
    let vid = xa_air_ra_vmap_get(vmap, vn);
    let loc = (if vid.is_none() { None } else { loc_map.get(vid) });
    (if (!loc.is_none()) { xa_air_ra_raw_slot_p(loc) } else { None })
}

/// True when SSA name `vn` is assigned a GPR (not a stack slot).
// local
fn xa_be_x64_r1w_gpr_clean_p(vn: Val, vmap: Val, loc_map: Val) -> Val {
    let vid = xa_air_ra_vmap_get(vmap, vn);
    let loc = (if vid.is_none() { None } else { loc_map.get(vid) });
    stringp(loc)
}

/// True when SSA name `vn` is assigned a GPR in `rax..r11` (tracked by MIR `aux.dec`, bits 48..59) and not live across
/// any CSP raw-slot save (which clobbers `aux.dec` across the cold call).
// local
fn xa_be_x64_r1w_dec_reg_p(vn: Val, vmap: Val, loc_map: Val, raw_vids: Val) -> Val {
    let vid = xa_air_ra_vmap_get(vmap, vn);
    let loc = (if vid.is_none() { None } else { loc_map.get(vid) });
    (
        stringp(loc) &&
        (
            (!raw_vids.contains_key(vid)) &&
            (
                (!(loc == "r12")) &&
                (
                    (!(loc == "r13")) &&
                    ((!(loc == "r14")) && ((!(loc == "r15")) && ((!(loc == "rsp")) && (!(loc == "rbp")))))
                )
            )
        )
    )
}

/// Match a block's fused MIR fixnum tag-guard exit (`[(l.or b0 b1)] (l.and x 7) (l.eq/l.ne m 0) (br c T F)`),
/// returning `(cons checked-succ-bid guarded-ssa-names)` bound strictly to the checked branch polarity, else nil.
/// Credits `xname` (in GPR, always refined to `vkind=1, aux.fx=1, nfx=0` by `xav-fx-guard-mask`), and credits its
/// `val` source `p` only when `p` is an immutable entry param (block 0 has no back-edge, so `nfx=0` even in a
/// `gc-slot`) or GPR-resident (`vid(r_x)==vid(r_p)`).
// local
fn xa_be_x64_r1w_blk_guard(blk: Val, blocks: Val, blkidx: Val, pm0: Val, ucm: Val, vmap: Val, loc_map: Val) -> Val {
    let tm = xa_air_blk_term(blk);
    let ta = (if tm.is_none() { None } else { xa_air_term_args(tm) });
    let insts = xa_air_blk_insts(blk);
    let ni = insts.len();
    if (!((ni >= 2) &&
        (!tm.is_none()) &&
        (xa_air_term_op(tm).to_string() == "br") &&
        xa_air_term_attrs(tm).is_none() &&
        (xa_list_len(ta) == 3) &&
        al_eq(xa_air_v_op_tag(nth(0, ta)), sym("var")) &&
        al_eq(xa_air_v_op_tag(nth(1, ta)), sym("blk-ref")) &&
        al_eq(xa_air_v_op_tag(nth(2, ta)), sym("blk-ref")))) {
        None
    } else {
        let cname = xa_air_v_op_arg1(nth(0, ta));
        let tref = nth(1, ta);
        let fref = nth(2, ta);
        let tnm = xa_air_v_op_arg1(tref);
        let fnm = xa_air_v_op_arg1(fref);
        let tid = blkidx.get(tnm);
        let fid = blkidx.get(fnm);
        let last_ins = al_vec_ref(insts, al_wrap((ni - 1)));
        let lop = xa_air_inst_op(last_ins).to_string();
        let lds = xa_air_inst_dsts(last_ins);
        let mname = if (((lop == "l.eq") || (lop == "l.ne")) &&
                pairp(lds) &&
                tail(lds).is_none() &&
                (xa_air_v_dst_name(head(lds)) == cname) &&
                (xa_be_x64_use_cnt(ucm, cname) == 1)) {
            xa_be_x64_r1w_var_imm_eq(xa_air_inst_args(last_ins), 0)
        } else {
            None
        };
        let succ_id = (if mname.is_none() { -1 } else { (if (lop == "l.eq") { tid } else { fid }) });
        let succ_ref = (if (lop == "l.eq") { tref } else { fref });
        if (mname.is_none() ||
            (!numberp(tid)) ||
            (!numberp(fid)) ||
            (tid == fid) ||
            (!numberp(succ_id)) ||
            (succ_id <= 0) ||
            (!((nth(2, succ_ref)).is_none())) ||
            al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, succ_id)), "handler"))) ||
            (!(xa_be_x64_use_cnt(ucm, mname) == 1))) {
            None
        } else {
            let prev_ins = al_vec_ref(insts, al_wrap((ni - 2)));
            let pop = xa_air_inst_op(prev_ins).to_string();
            let pds = xa_air_inst_dsts(prev_ins);
            let xname = if ((pop == "l.and") &&
                    pairp(pds) &&
                    tail(pds).is_none() &&
                    (xa_air_v_dst_name(head(pds)) == mname) &&
                    (xa_air_v_param_type(head(pds)).to_string() == "i64")) {
                xa_be_x64_r1w_var_imm_eq(xa_air_inst_args(prev_ins), 7)
            } else {
                None
            };
            if xname.is_none() {
                None
            } else {
                let bm2 = xa_be_x64_r1w_blk_bits(insts, 0, al_wrap((ni - 2)), HashMap::new());
                if bm2.contains_key(xname) {
                    let p = bm2.get(xname);
                    if al_truthy(&(xa_be_x64_r1w_gpr_clean_p(xname, vmap, loc_map))) {
                        let p_ok = if (!(al_truthy(&(xa_be_x64_r1w_raw_spilled_p(p, vmap, loc_map))))) {
                            (if pm0.contains_key(p) { true } else { xa_be_x64_r1w_gpr_clean_p(p, vmap, loc_map) })
                        } else {
                            None
                        };
                        cons(succ_id, (if al_truthy(&(p_ok)) { vec![p, xname] } else { vec![xname] }))
                    } else {
                        None
                    }
                } else if (ni < 3) {
                    None
                } else {
                    let ins3 = al_vec_ref(insts, al_wrap((ni - 3)));
                    let op3 = xa_air_inst_op(ins3).to_string();
                    let ds3 = xa_air_inst_dsts(ins3);
                    let as3 = xa_air_inst_args(ins3);
                    if (!((op3 == "l.or") &&
                        pairp(ds3) &&
                        tail(ds3).is_none() &&
                        (xa_air_v_dst_name(head(ds3)) == xname) &&
                        (xa_be_x64_use_cnt(ucm, xname) == 1) &&
                        pairp(as3) &&
                        pairp(tail(as3)) &&
                        tail(tail(as3)).is_none() &&
                        al_eq(xa_air_v_op_tag(nth(0, as3)), sym("var")) &&
                        al_eq(xa_air_v_op_tag(nth(1, as3)), sym("var")))) {
                        None
                    } else {
                        let b0 = xa_air_v_op_arg1(nth(0, as3));
                        let b1 = xa_air_v_op_arg1(nth(1, as3));
                        let bm3 = xa_be_x64_r1w_blk_bits(insts, 0, al_wrap((ni - 3)), HashMap::new());
                        if (bm3.contains_key(b0) &&
                            bm3.contains_key(b1) &&
                            al_truthy(&(xa_be_x64_r1w_gpr_clean_p(xname, vmap, loc_map))) &&
                            al_truthy(&(xa_be_x64_r1w_gpr_clean_p(b0, vmap, loc_map))) &&
                            al_truthy(&(xa_be_x64_r1w_gpr_clean_p(b1, vmap, loc_map)))) {
                            let p0 = bm3.get(b0);
                            let p1 = bm3.get(b1);
                            let g0 = vec![b0, b1];
                            let g1 = if ((!(al_truthy(&(xa_be_x64_r1w_raw_spilled_p(p0, vmap, loc_map))))) &&
                                    (pm0.contains_key(p0) || al_truthy(&(xa_be_x64_r1w_gpr_clean_p(p0, vmap, loc_map))))) {
                                cons(p0, g0)
                            } else {
                                g0
                            };
                            let g2 = if ((!(al_truthy(&(xa_be_x64_r1w_raw_spilled_p(p1, vmap, loc_map))))) &&
                                    (pm0.contains_key(p1) || al_truthy(&(xa_be_x64_r1w_gpr_clean_p(p1, vmap, loc_map))))) {
                                cons(p1, g1)
                            } else {
                                g1
                            };
                            cons(succ_id, g2)
                        } else {
                            None
                        }
                    }
                }
            }
        }
    }
}

/// Precompute `xa-be-x64-r1w-blk-guard` for every block `0..nb-1` into a vector.
// local
fn xa_be_x64_r1w_all_guards(blocks: Val, b: Val, nb: Val, blkidx: Val, pm0: Val, ucm: Val, vmap: Val, loc_map: Val, acc: Val) -> Val {
    if (b >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        xa_be_x64_r1w_all_guards(blocks, al_wrap((b + 1)), nb, blkidx, pm0, ucm, vmap, loc_map, cons(xa_be_x64_r1w_blk_guard(al_vec_ref(blocks, b), blocks, blkidx, pm0, ucm, vmap, loc_map), acc))
    }
}

/// Intersect map `m1` (whose keys are `ks`) with map `m2`.
// local
fn xa_be_x64_r1w_map_inter(ks: Val, m1: Val, m2: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else if m2.contains_key(head(ks)) {
        xa_be_x64_r1w_map_inter(tail(ks), m1, m2, map_put(acc, head(ks), true))
    } else {
        xa_be_x64_r1w_map_inter(tail(ks), m1, m2, acc)
    }
}

/// Guard fact map holding along edge `src -> dst` given `g-in` (`bid -> guard-map`) and `guards`.
// local
fn xa_be_x64_r1w_edge_guards(src: Val, dst: Val, g_in: Val, guards: Val) -> Val {
    let gb0 = g_in.get(src);
    let gb = (if gb0.is_none() { HashMap::new() } else { gb0 });
    let gd = al_vec_ref(guards, src);
    if ((!gd.is_none()) && (dst == head(gd))) {
        xa_obj_x64_str_set(tail(gd), gb)
    } else {
        gb
    }
}

/// Propagate guard facts from block `b` across its terminator target operands `ops` into `g-in`, returning `(g-in . chg)`.
// local
fn xa_be_x64_r1w_gf_edges(b: Val, ops: Val, blocks: Val, blkidx: Val, guards: Val, g_in: Val, chg: Val) -> Val {
    if ops.is_none() {
        cons(g_in, chg)
    } else {
        let a = head(ops);
        let br = (if al_eq(xa_air_v_op_tag(a), sym("blk-ref")) { a } else { (if al_eq(xa_air_v_op_tag(a), sym("sw-arm")) { nth(2, a) } else { None }) });
        let sid = (if br.is_none() { None } else { blkidx.get(xa_air_v_op_arg1(br)) });
        if ((!numberp(sid)) ||
            (sid <= 0) ||
            al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, sid)), "handler")))) {
            xa_be_x64_r1w_gf_edges(b, tail(ops), blocks, blkidx, guards, g_in, chg)
        } else {
            let eg = xa_be_x64_r1w_edge_guards(b, sid, g_in, guards);
            let cur = g_in.get(sid);
            if cur.is_none() {
                xa_be_x64_r1w_gf_edges(b, tail(ops), blocks, blkidx, guards, map_put(g_in, sid, eg), true)
            } else {
                let inter = xa_be_x64_r1w_map_inter(map_keys(cur), cur, eg, HashMap::new());
                if (inter.len() < cur.len()) {
                    xa_be_x64_r1w_gf_edges(b, tail(ops), blocks, blkidx, guards, map_put(g_in, sid, inter), true)
                } else {
                    xa_be_x64_r1w_gf_edges(b, tail(ops), blocks, blkidx, guards, g_in, chg)
                }
            }
        }
    }
}

/// One forward intersection sweep of guard facts across `blocks[b..nb)`.
// local
fn xa_be_x64_r1w_gf_sweep(blocks: Val, b: Val, nb: Val, blkidx: Val, guards: Val, g_in: Val, chg: Val) -> Val {
    if (b >= nb) {
        cons(g_in, chg)
    } else if (!g_in.contains_key(b)) {
        xa_be_x64_r1w_gf_sweep(blocks, al_wrap((b + 1)), nb, blkidx, guards, g_in, chg)
    } else {
        let tm = xa_air_blk_term(al_vec_ref(blocks, b));
        if tm.is_none() {
            xa_be_x64_r1w_gf_sweep(blocks, al_wrap((b + 1)), nb, blkidx, guards, g_in, chg)
        } else {
            let r = xa_be_x64_r1w_gf_edges(b, xa_air_term_args(tm), blocks, blkidx, guards, g_in, chg);
            xa_be_x64_r1w_gf_sweep(blocks, al_wrap((b + 1)), nb, blkidx, guards, head(r), tail(r))
        }
    }
}

/// Compute greatest-fixpoint forward intersection guard facts `g-in` (`bid -> guard-map`; empty on block 0, handlers,
/// and unreachable/unguarded paths).
// local
fn xa_be_x64_r1w_guard_flow_loop(blocks: Val, nb: Val, blkidx: Val, guards: Val, g_in: Val) -> Val {
    let r = xa_be_x64_r1w_gf_sweep(blocks, 0, nb, blkidx, guards, g_in, None);
    if al_truthy(&(tail(r))) {
        xa_be_x64_r1w_guard_flow_loop(blocks, nb, blkidx, guards, head(r))
    } else {
        head(r)
    }
}

/// Seed empty guard facts for every `handler` block in `blocks[b..nb)` (entered by implicit `h.catch.enter` edges).
// local
fn xa_be_x64_r1w_gf_seed_handlers(blocks: Val, b: Val, nb: Val, m: Val) -> Val {
    if (b >= nb) {
        m
    } else if al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, b)), "handler"))) {
        xa_be_x64_r1w_gf_seed_handlers(blocks, al_wrap((b + 1)), nb, map_put(m, b, HashMap::new()))
    } else {
        xa_be_x64_r1w_gf_seed_handlers(blocks, al_wrap((b + 1)), nb, m)
    }
}

/// Initialize `g-in` (block 0 and every handler -> `(map)`) and solve forward intersection guard flow.
// local
fn xa_be_x64_r1w_guard_flow(blocks: Val, nb: Val, blkidx: Val, guards: Val) -> Val {
    xa_be_x64_r1w_guard_flow_loop(blocks, nb, blkidx, guards, xa_be_x64_r1w_gf_seed_handlers(blocks, 0, nb, map_put(HashMap::new(), 0, HashMap::new())))
}

/// True when `op` is `l.mul`/`l.mul.ovf` with an immediate multiple of 8 (proves `aux.fx = 1` in MIR `imul-rri`/`imul-rr`).
// local
fn xa_be_x64_r1w_mul8_p(op: Val, args: Val) -> Val {
    (
        ((op == "l.mul") || (op == "l.mul.ovf")) &&
        (
            pairp(args) &&
            (
                pairp(tail(args)) &&
                (
                    (
                        al_eq(xa_air_v_op_tag(nth(0, args)), sym("imm-i")) &&
                        (
                            numberp(xa_air_v_op_arg1(nth(0, args))) &&
                            ((!(f64p(xa_air_v_op_arg1(nth(0, args))))) && (al_mod(xa_air_v_op_arg1(nth(0, args)), 8) == 0))
                        )
                    ) ||
                    (
                        al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")) &&
                        (
                            numberp(xa_air_v_op_arg1(nth(1, args))) &&
                            ((!(f64p(xa_air_v_op_arg1(nth(1, args))))) && (al_mod(xa_air_v_op_arg1(nth(1, args)), 8) == 0))
                        )
                    )
                )
            )
        )
    )
}

/// True when `ins` proves low-3-bits-zero `aux.fx = 1` unconditionally in x86-64 MIR (`l.and %8==0`, `l.shl >=3`,
/// or `l.mul`/`l.mul.ovf` by an immediate multiple of 8).
// local
fn xa_be_x64_r1w_clears_x64_p(ins: Val) -> Val {
    al_or(
        xa_air_l_r1w_clears_p(ins),
        || xa_be_x64_r1w_mul8_p(xa_air_inst_op(ins).to_string(), xa_air_inst_args(ins))
    )
}

/// True when operand `a` is an immediate multiple of 8 or a var proven `vkind = 1, nfx = 0` in `ok-i64` or block guard `gb`.
// local
fn xa_be_x64_r1w_vk1_arg_p(a: Val, ok_i64: Val, gb: Val) -> Val {
    let tg = xa_air_v_op_tag(a);
    if al_eq(tg, sym("imm-i")) {
        let k = xa_air_v_op_arg1(a);
        (numberp(k) && ((!f64p(k)) && (al_mod(k, 8) == 0)))
    } else if al_eq(tg, sym("var")) {
        let v = xa_air_v_op_arg1(a);
        (ok_i64.contains_key(v) || gb.contains_key(v))
    } else {
        None
    }
}

/// Collect `val` function parameter names whose ABI entry `vkind` is `1` (strictly the first 6 GPR ABI slots, excluding
/// `f64`/`f32` XMM params; params 7+ load from `gs:[512..]` with `vkind = 3` and require a bound dominated fixnum guard).
// local
fn xa_be_x64_r1w_entry_vk1_vals(params: Val, gpr_i: Val, acc: Val) -> Val {
    if params.is_none() {
        acc
    } else {
        let p = head(params);
        let nm = xa_air_v_param_name(p);
        let ty = xa_air_v_param_type(p).to_string();
        let is_fp = ((ty == "f64") || (ty == "f32"));
        let next_g = (if al_truthy(&(is_fp)) { gpr_i } else { al_wrap((gpr_i + 1)) });
        let ok = ((ty == "val") && (gpr_i < 6));
        xa_be_x64_r1w_entry_vk1_vals(tail(params), next_g, (if al_truthy(&(ok)) { map_put(acc, nm, true) } else { acc }))
    }
}

/// True when `a` is an `'imm-i` operand fitting in a signed 32-bit x86-64 `imm32` (for `imul-rri` op 77).
// local
fn xa_be_x64_r1w_imm32_p(a: Val) -> Val {
    if al_eq(xa_air_v_op_tag(a), sym("imm-i")) {
        {
            let k = xa_air_v_op_arg1(a);
            (numberp(k) && ((!f64p(k)) && ((k >= -2147483648) && (k <= 2147483647))))
        }
    } else {
        None
    }
}

/// True when `i64` instruction `ins` preserves `vkind = 1, nfx = 0` in x86-64 MIR (`xav-amir-update-vkind`) given
/// `ok-val`, `ok-i64`, block guard map `gb`, and in-block decoded-fixnum (`sar 3` in `rax..r11`) map `dec-m`.
// local
fn xa_be_x64_r1w_preserves_vk1_p(ins: Val, ok_val: Val, ok_i64: Val, gb: Val, dec_m: Val) -> Val {
    let op = xa_air_inst_op(ins).to_string();
    let as_ = xa_air_inst_args(ins);
    if al_truthy(&(xa_be_x64_r1w_clears_x64_p(ins))) {
        true
    } else if (op == "l.val.bits") {
        if pairp(as_) {
            if al_eq(xa_air_v_op_tag(head(as_)), sym("var")) {
                {
                    let v = xa_air_v_op_arg1(head(as_));
                    (ok_val.contains_key(v) || gb.contains_key(v))
                }
            } else {
                None
            }
        } else {
            None
        }
    } else if ((op == "l.add") ||
        (op == "l.sub") ||
        (op == "l.or") ||
        (op == "l.xor") ||
        (op == "l.and") ||
        (op == "l.add.ovf") ||
        (op == "l.sub.ovf")) {
        if pairp(as_) {
            if pairp(tail(as_)) {
                if al_truthy(&(xa_be_x64_r1w_vk1_arg_p(nth(0, as_), ok_i64, gb))) {
                    xa_be_x64_r1w_vk1_arg_p(nth(1, as_), ok_i64, gb)
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    } else if ((op == "l.shl") &&
        pairp(as_) &&
        pairp(tail(as_)) &&
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
        al_truthy(&(xa_be_x64_r1w_vk1_arg_p(nth(0, as_), ok_i64, gb)))) {
        true
    } else if (((op == "l.mul") || (op == "l.mul.ovf")) && pairp(as_) && pairp(tail(as_))) {
        let a0 = nth(0, as_);
        let a1 = nth(1, as_);
        al_or(
            if al_truthy(&(xa_be_x64_r1w_vk1_arg_p(a0, ok_i64, gb))) {
                xa_be_x64_r1w_vk1_arg_p(a1, ok_i64, gb)
            } else {
                None
            },
            || al_or(
                if al_truthy(&(xa_be_x64_r1w_vk1_arg_p(a0, ok_i64, gb))) {
                    xa_be_x64_r1w_imm32_p(a1)
                } else {
                    None
                },
                || al_or(
                    if (op == "l.mul") {
                        if al_truthy(&(xa_be_x64_r1w_vk1_arg_p(a1, ok_i64, gb))) {
                            xa_be_x64_r1w_imm32_p(a0)
                        } else {
                            None
                        }
                    } else {
                        None
                    },
                    || al_or(
                        if al_truthy(&(xa_be_x64_r1w_vk1_arg_p(a0, ok_i64, gb))) {
                            (al_eq(xa_air_v_op_tag(a1), sym("var")) && dec_m.contains_key(xa_air_v_op_arg1(a1)))
                        } else {
                            None
                        },
                        || if al_truthy(&(xa_be_x64_r1w_vk1_arg_p(a1, ok_i64, gb))) {
                            (al_eq(xa_air_v_op_tag(a0), sym("var")) && dec_m.contains_key(xa_air_v_op_arg1(a0)))
                        } else {
                            None
                        }
                    )
                )
            )
        )
    } else if ((op == "l.select") && (xa_list_len(as_) >= 3)) {
        if al_truthy(&(xa_be_x64_r1w_vk1_arg_p(nth(1, as_), ok_i64, gb))) {
            xa_be_x64_r1w_vk1_arg_p(nth(2, as_), ok_i64, gb)
        } else {
            None
        }
    } else {
        None
    }
}

/// Strict positive allowlist of runtime helpers proven disjoint from both `xav-rt-i64-unbox-p` and `xav-rt-nonfx-ret-p`
/// AND never inline-expanded by `xa-be-x64-emit-call-rt` (`src/xa_be_x64_isel_a2.aln`, which only inlines
/// `rt_w1d_{in_nursery,vec_writable,hash_seed}`), so every allowlisted site emits `(9 rt-name)` and `xav-amir-call-post-st`
/// unconditionally assigns `vkind = 1, nfx = 0` to its `"val"` return in `rax`.
// local
fn xa_be_x64_r1w_rt_vk1_p(tgt: Val) -> Val {
    if stringp(tgt) {
        {
            match tgt {
                "rt_b_bytes_skip_ws" | "rt_b_bytes_scan_atom" | "rt_b_bytes_find_byte" | "rt_b_bytes_find_byte_in" | "rt_b_bytes_find_html_special" | "rt_b_len" | "rt_b_vec_len" | "rt_b_str_len" | "rt_b_map_len" | "rt_b_at" | "rt_b_vec_ref" | "rt_b_car" | "rt_b_cdr" | "rt_b_nth" | "rt_b_map_get" | "rt_b_map_get_id_sub" | "rt_b_map_get_sym_raw" | "rt_b_map_has_sym_raw" | "rt_b_map_get_str_sub" | "rt_add2" | "rt_sub2" | "rt_mul2" | "rt_div2" | "rt_mod2" | "rt_neg" | "rt_add2_fold" | "rt_sub2_fold" | "rt_mul2_fold" | "rt_i64_to_val" | "rt_u64_to_val" | "rt_str_range_to_sym" | "rt_str_range_to_str" => {
                    true
                }
                _ => {
                    None
                }
            }
        }
    } else {
        None
    }
}

/// True when string `s` ends with `"$f64"` (f64-ABI callee whose `ret-vk` is raw `2` in `xav-amir-call-post-st`).
// local
fn xa_be_x64_r1w_f64abi_p(s: Val) -> Val {
    if stringp(s) {
        (if (s.len() >= 4) { string_eq_at(s, al_wrap((s.len() - 4)), "$f64") } else { None })
    } else {
        None
    }
}

/// True when `tgt` is in the caller's `ipra-m` map (IPRA call where `rdx/rcx/r8` do not receive `vkind = 1` in IRV).
// local
fn xa_be_x64_r1w_ipra_tgt_p(tgt: Val, ipra_m: Val) -> Val {
    (stringp(tgt) && ((!ipra_m.is_none()) && ipra_m.contains_key(tgt)))
}

/// Seed all leading `"val"` destinations `0..3` of a non-IPRA, non-`$f64` `mv-exact` direct user call into `ok-val`
/// (`rax/rdx/rcx/r8` all receive `vkind = 1, nfx = 0` in `xav-amir-call-post-st` without `mov $7` / `cmovge`).
// local
fn xa_be_x64_r1w_seed_mv_vals(ds: Val, idx: Val, ok_val: Val) -> Val {
    if (ds.is_none() || (idx >= 4)) {
        ok_val
    } else {
        let d = head(ds);
        if (xa_air_v_param_type(d).to_string() == "val") {
            xa_be_x64_r1w_seed_mv_vals(tail(ds), al_wrap((idx + 1)), map_put(ok_val, xa_air_v_dst_name(d), true))
        } else {
            ok_val
        }
    }
}

/// True when `ins` is a `call`/`call.u`/`call.clo`/`call.rt` whose `"val"` dst in `rax` unconditionally gets `vkind = 1, nfx = 0`.
// local
fn xa_be_x64_r1w_call_vk1_p(op: Val, as_: Val, ipra_m: Val) -> Val {
    if (op == "call.clo") {
        true
    } else if ((op == "call") || (op == "call.u")) {
        let tgt = (if pairp(as_) { xa_air_v_callee_name(as_) } else { None });
        (
            stringp(tgt) &&
            (
                (!al_truthy(&(xa_be_x64_r1w_f64abi_p(tgt)))) &&
                ((!(al_truthy(&(xa_be_x64_r1w_ipra_tgt_p(tgt, ipra_m))))) || (!((ipra_m.get(tgt) & 1) == 0)))
            )
        )
    } else if (op == "call.rt") {
        let tgt = (if pairp(as_) { xa_air_v_callee_name(as_) } else { None });
        if al_truthy(&(xa_be_x64_r1w_rt_vk1_p(tgt))) {
            ((!(al_truthy(&(xa_be_x64_r1w_ipra_tgt_p(tgt, ipra_m))))) || (!((ipra_m.get(tgt) & 1) == 0)))
        } else {
            None
        }
    } else {
        None
    }
}

/// True when a multi-dst `mv-exact` direct call guarantees `vkind = 1, nfx = 0` on `rax/rdx/rcx/r8` in `xav-amir-call-post-st`.
// local
fn xa_be_x64_r1w_mv_call_vk1_p(op: Val, as_: Val, attrs: Val, ipra_m: Val) -> Val {
    if ((op == "call") || (op == "call.u")) {
        if (!((xa_air_v_get_attr(attrs, "mv-exact")).is_none())) {
            if pairp(as_) {
                {
                    let tgt = xa_air_v_callee_name(as_);
                    (
                        stringp(tgt) &&
                        (
                            (!(tgt == "rt_b_funcall")) &&
                            (
                                (!al_truthy(&(xa_be_x64_r1w_f64abi_p(tgt)))) &&
                                (!(al_truthy(&(xa_be_x64_r1w_ipra_tgt_p(tgt, ipra_m)))))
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
}

/// Initialize optimistic greatest-fixpoint sets `(ok-val . ok-i64)` across `blocks[b..nb)` (excluding raw-spilled `i64`s
/// and BigInt `h.const` immediates outside 61-bit fixnum range, which lower to static `xbig_*` loads with `nfx = 1`).
// local
fn xa_be_x64_r1w_vk1_seed_insts(insts: Val, j: Val, n: Val, vmap: Val, loc_map: Val, ipra_m: Val, ok_val: Val, ok_i64: Val) -> Val {
    if (j >= n) {
        cons(ok_val, ok_i64)
    } else {
        let ins = al_vec_ref(insts, j);
        let ds = xa_air_inst_dsts(ins);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let d0 = (if pairp(ds) { xa_air_v_dst_name(head(ds)) } else { None });
        let dt = (if pairp(ds) { xa_air_v_param_type(head(ds)).to_string() } else { "" });
        let ov1 = (if (pairp(ds) &&
            pairp(tail(ds)) &&
            al_truthy(&(xa_be_x64_r1w_mv_call_vk1_p(op, as_, xa_air_inst_attrs(ins), ipra_m)))) { xa_be_x64_r1w_seed_mv_vals(ds, 0, ok_val) } else { (if ((!d0.is_none()) &&
            (dt == "val") &&
            (((op == "h.const") &&
                    pairp(as_) &&
                    al_eq(xa_air_v_op_tag(head(as_)), sym("imm-i")) &&
                    al_truthy(&({
                        let k = xa_air_v_op_arg1(head(as_));
                        (if numberp(k) { (if (!f64p(k)) { xa_be_x64_fixnum_fits(k) } else { None }) } else { None })
                    }))) ||
                (op == "l.fix.word") ||
                (op == "l.select") ||
                (op == "h.refine") ||
                (op == "l.copy") ||
                al_truthy(&(xa_be_x64_r1w_call_vk1_p(op, as_, ipra_m))))) { map_put(ok_val, d0, true) } else { ok_val }) });
        let oi1 = if ((!d0.is_none()) &&
                (dt == "i64") &&
                (!(al_truthy(&(xa_be_x64_r1w_raw_spilled_p(d0, vmap, loc_map)))))) {
            map_put(ok_i64, d0, true)
        } else {
            ok_i64
        };
        xa_be_x64_r1w_vk1_seed_insts(insts, al_wrap((j + 1)), n, vmap, loc_map, ipra_m, ov1, oi1)
    }
}

/// Seed non-entry block parameters into optimistic `(ok-val . ok-i64)` (excluding raw-spilled `i64` params).
// local
fn xa_be_x64_r1w_vk1_seed_ps(ps: Val, vmap: Val, loc_map: Val, ok_val: Val, ok_i64: Val) -> Val {
    if ps.is_none() {
        cons(ok_val, ok_i64)
    } else {
        let p = head(ps);
        let nm = xa_air_v_param_name(p);
        let ty = xa_air_v_param_type(p).to_string();
        let ov1 = (if (ty == "val") { map_put(ok_val, nm, true) } else { ok_val });
        let oi1 = if ((ty == "i64") && (!(al_truthy(&(xa_be_x64_r1w_raw_spilled_p(nm, vmap, loc_map)))))) {
            map_put(ok_i64, nm, true)
        } else {
            ok_i64
        };
        xa_be_x64_r1w_vk1_seed_ps(tail(ps), vmap, loc_map, ov1, oi1)
    }
}

/// Seed optimistic `(ok-val . ok-i64)` across all `blocks[b..nb)` (never seeding entry or `handler` block params).
// local
fn xa_be_x64_r1w_vk1_seed_blks(blocks: Val, b: Val, nb: Val, vmap: Val, loc_map: Val, ipra_m: Val, ok_val: Val, ok_i64: Val) -> Val {
    if (b >= nb) {
        cons(ok_val, ok_i64)
    } else {
        let blk = al_vec_ref(blocks, b);
        let r0 = if ((b > 0) && (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")))))) {
            xa_be_x64_r1w_vk1_seed_ps(xa_air_blk_params(blk), vmap, loc_map, ok_val, ok_i64)
        } else {
            cons(ok_val, ok_i64)
        };
        let insts = xa_air_blk_insts(blk);
        let r1 = xa_be_x64_r1w_vk1_seed_insts(insts, 0, insts.len(), vmap, loc_map, ipra_m, head(r0), tail(r0));
        xa_be_x64_r1w_vk1_seed_blks(blocks, al_wrap((b + 1)), nb, vmap, loc_map, ipra_m, head(r1), tail(r1))
    }
}

/// Prune any `ok-val` / `ok-i64` destination in `insts[j..n)` whose op no longer proves `vkind = 1, nfx = 0`.
/// Any `tag0` `l.fix.word` whose operand is in `tm0` always produces `vkind = 1, nfx = 0` in the emitted MIR: if its
/// operand stays in `ok-i64`/`gb` it inherits `vkind = 1, nfx = 0`, otherwise `strip-blks` strips `tag0` so it emits
/// `and -8` (which unconditionally produces `vkind = 1, nfx = 0`), preventing one cold raw spill from poisoning a loop.
// local
fn xa_be_x64_r1w_vk1_insts(insts: Val, j: Val, n: Val, gb: Val, vmap: Val, loc_map: Val, raw_regs: Val, tm0: Val, dec_m: Val, ok_val: Val, ok_i64: Val) -> Val {
    if (j >= n) {
        cons(ok_val, ok_i64)
    } else {
        let ins = al_vec_ref(insts, j);
        let ds = xa_air_inst_dsts(ins);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let d0 = (if pairp(ds) { xa_air_v_dst_name(head(ds)) } else { None });
        let dt = (if pairp(ds) { xa_air_v_param_type(head(ds)).to_string() } else { "" });
        let ov1 = (if (d0.is_none() || (!(dt == "val")) || (!ok_val.contains_key(d0))) { ok_val } else { (if ((op == "h.const") ||
            (op == "call") ||
            (op == "call.u") ||
            (op == "call.clo") ||
            (op == "call.rt")) { ok_val } else { (if (op == "l.fix.word") { if ((!(al_truthy(&(xa_air_v_has_attr_p(xa_air_inst_attrs(ins), "tag0"))))) ||
                (pairp(as_) &&
                    (al_truthy(&(xa_be_x64_r1w_vk1_arg_p(head(as_), ok_i64, gb))) ||
                        (al_eq(xa_air_v_op_tag(head(as_)), sym("var")) && tm0.contains_key(xa_air_v_op_arg1(head(as_))))))) {
            ok_val
        } else {
            map_del(ok_val, d0)
        } } else { (if ((op == "l.select") && (xa_list_len(as_) >= 3)) { {
            let a1 = nth(1, as_);
            let a2 = nth(2, as_);
            if (al_eq(xa_air_v_op_tag(a1), sym("var")) &&
                al_truthy(&({
                    let v1 = xa_air_v_op_arg1(a1);
                    (ok_val.contains_key(v1) || gb.contains_key(v1))
                })) &&
                al_eq(xa_air_v_op_tag(a2), sym("var")) &&
                al_truthy(&({
                    let v2 = xa_air_v_op_arg1(a2);
                    (ok_val.contains_key(v2) || gb.contains_key(v2))
                }))) {
                ok_val
            } else {
                map_del(ok_val, d0)
            }
        } } else { (if ((op == "h.refine") || (op == "l.copy")) { if (pairp(as_) &&
                al_eq(xa_air_v_op_tag(head(as_)), sym("var")) &&
                al_truthy(&({
                    let v0 = xa_air_v_op_arg1(head(as_));
                    (ok_val.contains_key(v0) || gb.contains_key(v0))
                }))) {
            ok_val
        } else {
            map_del(ok_val, d0)
        } } else { map_del(ok_val, d0) }) }) }) }) });
        let oi1 = if ((!d0.is_none()) &&
                (dt == "i64") &&
                ok_i64.contains_key(d0) &&
                (!(al_truthy(&(xa_be_x64_r1w_preserves_vk1_p(ins, ov1, ok_i64, gb, dec_m)))))) {
            map_del(ok_i64, d0)
        } else {
            ok_i64
        };
        let dec1 = (if ((op == "l.select") || al_truthy(&(xa_air_l_r1w_call_ins_p(ins)))) { HashMap::new() } else { (if ((op == "l.sar") &&
            (!d0.is_none()) &&
            (dt == "i64") &&
            pairp(as_) &&
            pairp(tail(as_)) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == 3) &&
            al_truthy(&(xa_be_x64_r1w_vk1_arg_p(nth(0, as_), oi1, gb))) &&
            al_truthy(&(xa_be_x64_r1w_dec_reg_p(d0, vmap, loc_map, raw_regs)))) { map_put(dec_m, d0, true) } else { dec_m }) });
        xa_be_x64_r1w_vk1_insts(insts, al_wrap((j + 1)), n, gb, vmap, loc_map, raw_regs, tm0, dec1, ov1, oi1)
    }
}

/// Collect incoming edge `(src-bid . arg-list)` pairs per block name into `inc-m`.
// local
fn xa_be_x64_r1w_inc_edges_ops(src: Val, ops: Val, inc_m: Val) -> Val {
    if ops.is_none() {
        inc_m
    } else {
        let a = head(ops);
        let br = (if al_eq(xa_air_v_op_tag(a), sym("blk-ref")) { a } else { (if al_eq(xa_air_v_op_tag(a), sym("sw-arm")) { nth(2, a) } else { None }) });
        xa_be_x64_r1w_inc_edges_ops(src, tail(ops), if br.is_none() {
            inc_m
        } else {
            {
                let nm = xa_air_v_op_arg1(br);
                map_put(inc_m, nm, cons(cons(src, nth(2, br)), inc_m.get(nm)))
            }
        })
    }
}

/// Collect all incoming edge `(src-bid . arg-list)` lists across `blocks[b..nb)`.
// local
fn xa_be_x64_r1w_inc_edges(blocks: Val, b: Val, nb: Val, inc_m: Val) -> Val {
    if (b >= nb) {
        inc_m
    } else {
        let tm = xa_air_blk_term(al_vec_ref(blocks, b));
        xa_be_x64_r1w_inc_edges(blocks, al_wrap((b + 1)), nb, (if tm.is_none() { inc_m } else { xa_be_x64_r1w_inc_edges_ops(b, xa_air_term_args(tm), inc_m) }))
    }
}

/// True when terminator `(op . ta)` is a direct self-tailcall (`tailcall`/`tailcall.u` resolved via `xa-be-x64-fn-lbl`,
/// or non-variadic `tailcall.rt` targeting its raw symbol) whose emitted jump label matches `fn-lbl` or an `(entry ...)`
/// alias in `aliases`.
// local
fn xa_be_x64_r1w_self_tc_p(op: Val, ta: Val, fn_lbl: Val, aliases: Val, fn_lbl_map: Val) -> Val {
    if pairp(ta) {
        {
            let cn = xa_air_v_callee_name(ta);
            if stringp(cn) {
                {
                    let tgt = (if ((op == "tailcall") || (op == "tailcall.u")) { xa_be_x64_fn_lbl(cn, fn_lbl_map) } else { (if ((op == "tailcall.rt") && (!al_truthy(&(xa_be_x64_rt_variadic_p(cn))))) { cn } else { None }) });
                    (
                        (!tgt.is_none()) &&
                        ((tgt == fn_lbl) || (pairp(aliases) && (!((member(tgt, aliases)).is_none()))))
                    )
                }
            } else {
                None
            }
        }
    } else {
        None
    }
}

/// Add every direct self-tailcall in `blocks[b..nb)` to `inc-m` as an incoming edge `(src-bid . arg-list)` of block 0
/// (`b0nm`): a self tail call re-enters the entry, so alien-ir-verify joins its arguments into the entry parameter state.
// local
fn xa_be_x64_r1w_self_tc_edges(blocks: Val, b: Val, nb: Val, fn_lbl: Val, aliases: Val, fn_lbl_map: Val, b0nm: Val, inc_m: Val) -> Val {
    if (b >= nb) {
        inc_m
    } else {
        let tm = xa_air_blk_term(al_vec_ref(blocks, b));
        let op = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
        let ta = (if tm.is_none() { None } else { xa_air_term_args(tm) });
        xa_be_x64_r1w_self_tc_edges(blocks, al_wrap((b + 1)), nb, fn_lbl, aliases, fn_lbl_map, b0nm, if al_truthy(&(xa_be_x64_r1w_self_tc_p(op, ta, fn_lbl, aliases, fn_lbl_map))) {
            map_put(inc_m, b0nm, cons(cons(b, tail(ta)), inc_m.get(b0nm)))
        } else {
            inc_m
        })
    }
}

/// True when every incoming edge `(src-bid . arg-list)` in `edges` passes an `ok` operand (or self `pnm`) at index `idx`.
// local
fn xa_be_x64_r1w_phi_all_ok_p(edges: Val, dst: Val, idx: Val, pnm: Val, is_val: Val, g_in: Val, guards: Val, ok_val: Val, ok_i64: Val) -> Val {
    if edges.is_none() {
        true
    } else {
        let ed = head(edges);
        let src = head(ed);
        let args = tail(ed);
        let eg = xa_be_x64_r1w_edge_guards(src, dst, g_in, guards);
        let a = (if (idx < xa_list_len(args)) { nth(idx, args) } else { None });
        if ((!a.is_none()) &&
            ((al_eq(xa_air_v_op_tag(a), sym("var")) && (xa_air_v_op_arg1(a) == pnm)) ||
                al_truthy(&(if al_truthy(&(is_val)) {
                    if al_eq(xa_air_v_op_tag(a), sym("var")) {
                        {
                            let v = xa_air_v_op_arg1(a);
                            (ok_val.contains_key(v) || eg.contains_key(v))
                        }
                    } else {
                        None
                    }
                } else {
                    xa_be_x64_r1w_vk1_arg_p(a, ok_i64, eg)
                })))) {
            xa_be_x64_r1w_phi_all_ok_p(tail(edges), dst, idx, pnm, is_val, g_in, guards, ok_val, ok_i64)
        } else {
            None
        }
    }
}

/// Prune any block param in `ok-val`/`ok-i64` that has a non-`ok` incoming edge.
// local
fn xa_be_x64_r1w_vk1_phis(ps: Val, idx: Val, dst: Val, edges: Val, g_in: Val, guards: Val, ok_val: Val, ok_i64: Val) -> Val {
    if ps.is_none() {
        cons(ok_val, ok_i64)
    } else {
        let p = head(ps);
        let nm = xa_air_v_param_name(p);
        let ty = xa_air_v_param_type(p).to_string();
        let ov1 = if ((ty == "val") &&
                ok_val.contains_key(nm) &&
                (edges.is_none() ||
                    (!(al_truthy(&(xa_be_x64_r1w_phi_all_ok_p(edges, dst, idx, nm, true, g_in, guards, ok_val, ok_i64))))))) {
            map_del(ok_val, nm)
        } else {
            ok_val
        };
        let oi1 = if ((ty == "i64") &&
                ok_i64.contains_key(nm) &&
                (edges.is_none() ||
                    (!(al_truthy(&(xa_be_x64_r1w_phi_all_ok_p(edges, dst, idx, nm, None, g_in, guards, ov1, ok_i64))))))) {
            map_del(ok_i64, nm)
        } else {
            ok_i64
        };
        xa_be_x64_r1w_vk1_phis(tail(ps), al_wrap((idx + 1)), dst, edges, g_in, guards, ov1, oi1)
    }
}

/// One greatest-fixpoint prune sweep over `blocks[b..nb)` (enforcing back-edge soundness on loop-header block 0 too).
// local
fn xa_be_x64_r1w_vk1_blks(blocks: Val, b: Val, nb: Val, inc_m: Val, g_in: Val, guards: Val, vmap: Val, loc_map: Val, raw_vids: Val, tm0: Val, ok_val: Val, ok_i64: Val) -> Val {
    if (b >= nb) {
        cons(ok_val, ok_i64)
    } else {
        let blk = al_vec_ref(blocks, b);
        let ps = xa_air_blk_params(blk);
        let edges = inc_m.get(xa_air_blk_name(blk));
        let r0 = (if ps.is_none() { cons(ok_val, ok_i64) } else { (if ((b == 0) && edges.is_none()) { cons(ok_val, ok_i64) } else { xa_be_x64_r1w_vk1_phis(ps, 0, b, edges, g_in, guards, ok_val, ok_i64) }) });
        let gb0 = g_in.get(b);
        let gb = (if gb0.is_none() { HashMap::new() } else { gb0 });
        let insts = xa_air_blk_insts(blk);
        let r1 = xa_be_x64_r1w_vk1_insts(insts, 0, insts.len(), gb, vmap, loc_map, raw_vids, tm0, HashMap::new(), head(r0), tail(r0));
        xa_be_x64_r1w_vk1_blks(blocks, al_wrap((b + 1)), nb, inc_m, g_in, guards, vmap, loc_map, raw_vids, tm0, head(r1), tail(r1))
    }
}

/// Greatest fixpoint computing `ok-i64` (values proven `vkind = 1, nfx = 0` without raw spill loss or unproven ops).
// local
fn xa_be_x64_r1w_vk1_fix(blocks: Val, nb: Val, inc_m: Val, g_in: Val, guards: Val, vmap: Val, loc_map: Val, raw_vids: Val, tm0: Val, ok_val: Val, ok_i64: Val) -> Val {
    let r = xa_be_x64_r1w_vk1_blks(blocks, 0, nb, inc_m, g_in, guards, vmap, loc_map, raw_vids, tm0, ok_val, ok_i64);
    if ((head(r).len() == ok_val.len()) && (tail(r).len() == ok_i64.len())) {
        tail(r)
    } else {
        xa_be_x64_r1w_vk1_fix(blocks, nb, inc_m, g_in, guards, vmap, loc_map, raw_vids, tm0, head(r), tail(r))
    }
}

/// True when `ins` is a `tag0` `l.fix.word` whose input is in `tm0` and unproven by both `ok-i64` and block guard `gb`.
// local
fn xa_be_x64_r1w_strip_one_p(ins: Val, tm0: Val, ok_i64: Val, gb: Val) -> Val {
    if (xa_air_inst_op(ins).to_string() == "l.fix.word") {
        if al_truthy(&(xa_air_v_has_attr_p(xa_air_inst_attrs(ins), "tag0"))) {
            if pairp(xa_air_inst_args(ins)) {
                {
                    let a0 = head(xa_air_inst_args(ins));
                    if al_eq(xa_air_v_op_tag(a0), sym("var")) {
                        {
                            let v = xa_air_v_op_arg1(a0);
                            (tm0.contains_key(v) && ((!ok_i64.contains_key(v)) && (gb.is_none() || (!gb.contains_key(v)))))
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
}

/// Strip `tag0` from unproven `l.fix.word` sites in `insts[i..n)` of one block, or return nil if unchanged.
// local
fn xa_be_x64_r1w_strip_insts(insts: Val, i: Val, n: Val, tm0: Val, ok_i64: Val, gb: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        if al_truthy(&(chg)) {
            xa_air_list_to_vec(reverse(acc))
        } else {
            None
        }
    } else {
        let ins = al_vec_ref(insts, i);
        if al_truthy(&(xa_be_x64_r1w_strip_one_p(ins, tm0, ok_i64, gb))) {
            xa_be_x64_r1w_strip_insts(insts, al_wrap((i + 1)), n, tm0, ok_i64, gb, cons(
                xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    xa_air_inst_op(ins),
                    xa_air_inst_args(ins),
                    xa_air_inst_facts(ins),
                    xa_air_inst_src(ins),
                    xa_air_l_r1w_drop_tag0(xa_air_inst_attrs(ins), None)
                ),
                acc
            ), true)
        } else {
            xa_be_x64_r1w_strip_insts(insts, al_wrap((i + 1)), n, tm0, ok_i64, gb, cons(ins, acc), chg)
        }
    }
}

/// Strip `tag0` per block across `blocks[b..nb)` using `g-in` (or unconditionally for `tm0` when `g-in` is nil).
// local
fn xa_be_x64_r1w_strip_blks(blocks: Val, b: Val, nb: Val, tm0: Val, ok_i64: Val, g_in: Val, acc: Val, chg: Val) -> Val {
    if (b >= nb) {
        if al_truthy(&(chg)) {
            xa_air_list_to_vec(reverse(acc))
        } else {
            None
        }
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let gb = (if g_in.is_none() { None } else { g_in.get(b) });
        let ni = xa_be_x64_r1w_strip_insts(insts, 0, insts.len(), tm0, ok_i64, gb, None, None);
        xa_be_x64_r1w_strip_blks(blocks, al_wrap((b + 1)), nb, tm0, ok_i64, g_in, cons(
            if ni.is_none() {
                blk
            } else {
                xa_air_mk_blk(
                    xa_air_blk_id(blk),
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    ni,
                    xa_air_blk_term(blk),
                    xa_air_blk_attrs(blk)
                )
            },
            acc
        ), (if al_truthy(&(chg)) { chg } else { (!ni.is_none()) }))
    }
}

/// Propagate `val`-param taint through `val` select/refine/copy/tag0-fixword and `i64` ops in `insts[j..n)` into
/// `(vtm . tm)`. Skips memory loads (`l.load`/`l.loadx`, which never propagate index low-bits) and `aux.fx`-proving ops.
pub fn xa_be_x64_r1w_pt_insts(insts: Val, j: Val, n: Val, vtm: Val, tm: Val) -> Val {
    if (j >= n) {
        cons(vtm, tm)
    } else {
        let ins = al_vec_ref(insts, j);
        let ds = xa_air_inst_dsts(ins);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let d0 = (if pairp(ds) { xa_air_v_dst_name(head(ds)) } else { None });
        let dty = (if pairp(ds) { xa_air_v_param_type(head(ds)).to_string() } else { "" });
        let vtaint_p = if (!d0.is_none()) {
            if (dty == "val") {
                (if ((op == "l.select") && (xa_list_len(as_) >= 3)) { al_or(
                    xa_air_l_r1w_tainted_op_p(nth(1, as_), vtm),
                    || xa_air_l_r1w_tainted_op_p(nth(2, as_), vtm)
                ) } else { (if ((op == "h.refine") || (op == "l.copy")) { (if pairp(as_) { xa_air_l_r1w_tainted_op_p(head(as_), vtm) } else { None }) } else { (if ((op == "l.fix.word") && al_truthy(&(xa_air_v_has_attr_p(xa_air_inst_attrs(ins), "tag0")))) { (if pairp(as_) { xa_air_l_r1w_tainted_op_p(head(as_), tm) } else { None }) } else { None }) }) })
            } else {
                None
            }
        } else {
            None
        };
        let vtm1 = (if al_truthy(&(vtaint_p)) { map_put(vtm, d0, true) } else { vtm });
        let taint_p = if (!d0.is_none()) {
            if (dty == "i64") {
                (if (op == "l.val.bits") { (
                    pairp(as_) &&
                    (
                        al_eq(xa_air_v_op_tag(head(as_)), sym("var")) &&
                        vtm1.contains_key(xa_air_v_op_arg1(head(as_)))
                    )
                ) } else { (if al_truthy(&(xa_be_x64_r1w_clears_x64_p(ins))) { None } else { (if ((op == "l.load") || (op == "l.loadx")) { None } else { (if al_truthy(&(string_eq_at(op, 0, "l."))) { xa_air_l_r1w_any_tainted_p(as_, tm) } else { None }) }) }) })
            } else {
                None
            }
        } else {
            None
        };
        xa_be_x64_r1w_pt_insts(insts, al_wrap((j + 1)), n, vtm1, (if al_truthy(&(taint_p)) { map_put(tm, d0, true) } else { tm }))
    }
}

/// Propagate `val` and `i64` param taint along one edge `(params, vals)`.
pub fn xa_be_x64_r1w_pt_params(params: Val, vals: Val, vtm: Val, tm: Val) -> Val {
    if (params.is_none() || vals.is_none()) {
        cons(vtm, tm)
    } else {
        let p = head(params);
        let ty = xa_air_v_param_type(p).to_string();
        let nm = xa_air_v_param_name(p);
        let v = head(vals);
        xa_be_x64_r1w_pt_params(tail(params), tail(vals), if ((ty == "val") && al_truthy(&(xa_air_l_r1w_tainted_op_p(v, vtm)))) {
            map_put(vtm, nm, true)
        } else {
            vtm
        }, if ((ty == "i64") && al_truthy(&(xa_air_l_r1w_tainted_op_p(v, tm)))) {
            map_put(tm, nm, true)
        } else {
            tm
        })
    }
}

/// Propagate `(vtm . tm)` across all outgoing terminator edges `args` of a block.
pub fn xa_be_x64_r1w_pt_edges(args: Val, fn_: Val, vtm: Val, tm: Val) -> Val {
    if args.is_none() {
        cons(vtm, tm)
    } else {
        let a = head(args);
        let br = (if al_eq(xa_air_v_op_tag(a), sym("blk-ref")) { a } else { (if al_eq(xa_air_v_op_tag(a), sym("sw-arm")) { nth(2, a) } else { None }) });
        let bi = (if br.is_none() { None } else { xa_air_fn_blkidx(fn_).get(xa_air_v_op_arg1(br)) });
        if numberp(bi) {
            let r = xa_be_x64_r1w_pt_params(xa_air_blk_params(al_vec_ref(xa_air_fn_blocks(fn_), bi)), nth(2, br), vtm, tm);
            xa_be_x64_r1w_pt_edges(tail(args), fn_, head(r), tail(r))
        } else {
            xa_be_x64_r1w_pt_edges(tail(args), fn_, vtm, tm)
        }
    }
}

/// One pass of `val`-param taint over `blocks[b..nb)`.
pub fn xa_be_x64_r1w_pt_blks(blocks: Val, b: Val, nb: Val, fn_: Val, vtm: Val, tm: Val) -> Val {
    if (b >= nb) {
        cons(vtm, tm)
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let ri = xa_be_x64_r1w_pt_insts(insts, 0, insts.len(), vtm, tm);
        let vtm1 = head(ri);
        let tm1 = tail(ri);
        let term = xa_air_blk_term(blk);
        if (!term.is_none()) {
            let r = xa_be_x64_r1w_pt_edges(xa_air_term_args(term), fn_, vtm1, tm1);
            xa_be_x64_r1w_pt_blks(blocks, al_wrap((b + 1)), nb, fn_, head(r), tail(r))
        } else {
            xa_be_x64_r1w_pt_blks(blocks, al_wrap((b + 1)), nb, fn_, vtm1, tm1)
        }
    }
}

/// Fixpoint of `val`-param taint returning the candidate tainted `i64` map.
pub fn xa_be_x64_r1w_pt_fix(blocks: Val, nb: Val, fn_: Val, vtm: Val, tm: Val) -> Val {
    let r = xa_be_x64_r1w_pt_blks(blocks, 0, nb, fn_, vtm, tm);
    if ((head(r).len() == vtm.len()) && (tail(r).len() == tm.len())) {
        tail(r)
    } else {
        xa_be_x64_r1w_pt_fix(blocks, nb, fn_, head(r), tail(r))
    }
}

/// Post-RA R1 legalization for `val`-param-derived `l.fix.word (attr tag0 t)` sites: collects ALL `val`-param
/// candidates (never globally exempting guarded params), solves path-sensitive forward-intersection guard facts bound
/// strictly to fused `l.and 7 + l.eq/ne 0 + br` edges, and runs a greatest-fixpoint `vkind = 1, nfx = 0` proof over
/// RA's `loc-map`, CSP `save-plan`, instructions, and phi/back-edge joins (including loop-header block 0).
pub fn xa_be_x64_r1w_param_ra_fn(fn_: Val, mfn: Val, vmap: Val, ra: Val, fn_lbl_map: Val, ipra_m: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = xa_air_v_nblks(blocks);
    if ((nb == 0) || (!(al_truthy(&(xa_be_x64_r1w_pneed_p(blocks, 0, nb, 0)))))) {
        None
    } else {
        let pm0 = xa_be_x64_r1w_fix_params(xa_air_fn_params(fn_), HashMap::new());
        if (pm0.len() == 0) {
            None
        } else {
            let tm0 = xa_be_x64_r1w_pt_fix(blocks, nb, fn_, pm0, HashMap::new());
            if (tm0.len() == 0) {
                None
            } else {
                let blkidx = xa_air_fn_blkidx(fn_);
                let loc_map = xa_air_ra_res_loc_map(ra);
                let raw_vids = xa_be_x64_r1w_csp_raw_vids(ra, loc_map);
                let ucm = xa_be_x64_count_fn_uses(blocks, nb, vmap, xa_air_ra_mfn_vregs(mfn).len());
                let fn_lbl = xa_be_x64_fn_lbl(xa_air_fn_name(fn_).to_string(), fn_lbl_map);
                let inc_m = xa_be_x64_r1w_self_tc_edges(blocks, 0, nb, fn_lbl, xa_be_x64_fn_entry_aliases(xa_air_fn_attrs(fn_), None), fn_lbl_map, xa_air_blk_name(blocks[0]), xa_be_x64_r1w_inc_edges(blocks, 0, nb, HashMap::new()));
                let imm_pm0 = (if inc_m.get(xa_air_blk_name(blocks[0])).is_none() { pm0 } else { HashMap::new() });
                let guards = xa_be_x64_r1w_all_guards(blocks, 0, nb, blkidx, imm_pm0, ucm, vmap, loc_map, None);
                let g_in = xa_be_x64_r1w_guard_flow(blocks, nb, blkidx, guards);
                let ok_v0 = xa_be_x64_r1w_entry_vk1_vals(xa_air_fn_params(fn_), 0, HashMap::new());
                let seed = xa_be_x64_r1w_vk1_seed_blks(blocks, 0, nb, vmap, loc_map, ipra_m, ok_v0, HashMap::new());
                let ok_i64 = xa_be_x64_r1w_vk1_fix(blocks, nb, inc_m, g_in, guards, vmap, loc_map, raw_vids, tm0, head(seed), tail(seed));
                let nbs = xa_be_x64_r1w_strip_blks(blocks, 0, nb, tm0, ok_i64, g_in, None, None);
                if nbs.is_none() {
                    None
                } else {
                    xa_air_mk_fn(
                        xa_air_fn_name(fn_),
                        xa_air_fn_params(fn_),
                        xa_air_fn_rets(fn_),
                        xa_air_fn_effects(fn_),
                        xa_air_fn_caps(fn_),
                        nbs,
                        xa_air_fn_valtbl(fn_),
                        xa_air_fn_valord(fn_),
                        blkidx,
                        xa_air_fn_attrs(fn_)
                    )
                }
            }
        }
    }
}

/// Fail-closed conservative strip: drop `tag0` from every `val`-param-derived `l.fix.word` in `fn`, or nil if none.
// local
fn xa_be_x64_r1w_strip_all_fn(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = xa_air_v_nblks(blocks);
    if ((nb == 0) || (!(al_truthy(&(xa_be_x64_r1w_pneed_p(blocks, 0, nb, 0)))))) {
        None
    } else {
        let pm0 = xa_be_x64_r1w_fix_params(xa_air_fn_params(fn_), HashMap::new());
        if (pm0.len() == 0) {
            None
        } else {
            let tm0 = xa_be_x64_r1w_pt_fix(blocks, nb, fn_, pm0, HashMap::new());
            let nbs = if (tm0.len() == 0) {
                None
            } else {
                xa_be_x64_r1w_strip_blks(blocks, 0, nb, tm0, HashMap::new(), None, None, None)
            };
            if nbs.is_none() {
                None
            } else {
                xa_air_mk_fn(
                    xa_air_fn_name(fn_),
                    xa_air_fn_params(fn_),
                    xa_air_fn_rets(fn_),
                    xa_air_fn_effects(fn_),
                    xa_air_fn_caps(fn_),
                    nbs,
                    xa_air_fn_valtbl(fn_),
                    xa_air_fn_valord(fn_),
                    xa_air_fn_blkidx(fn_),
                    xa_air_fn_attrs(fn_)
                )
            }
        }
    }
}

/// Single RA (+ optional remat) pass returning `(list air-fn mir ra)`.
// local
fn xa_be_x64_ra_remat_once(air_fn: Val, fast_ra_p: Val, check_p: Val, target: Val, nogc_fns: Val, ipra_m: Val) -> Val {
    let mir0 = xa_be_x64_ipra_apply(xa_be_x64_build_mir_nogc(air_fn, target, nogc_fns), air_fn, ipra_m);
    let ra0 = if al_truthy(&(fast_ra_p)) {
        xa_air_ra_allocate_fast_opts(nth(0, mir0), target, check_p)
    } else {
        xa_air_ra_allocate_opts(nth(0, mir0), target, check_p)
    };
    let fn1 = if al_truthy(&(fast_ra_p)) {
        None
    } else {
        xa_air_ra_remat_fn(air_fn, nth(0, mir0), ra0, target)
    };
    if fn1.is_none() {
        vec![air_fn, mir0, ra0]
    } else {
        let mir1 = xa_be_x64_ipra_apply(xa_be_x64_build_mir_nogc(fn1, target, nogc_fns), fn1, ipra_m);
        let ra1 = xa_air_ra_allocate_opts(nth(0, mir1), target, check_p);
        if al_truthy(&(xa_air_ra_remat_better_p(ra0, ra1))) {
            vec![fn1, mir1, ra1]
        } else {
            vec![air_fn, mir0, ra0]
        }
    }
}

/// Bounded post-RA fixpoint applying `xa-be-x64-r1w-param-ra-fn` until verified clean; fails closed by stripping all
/// remaining `val`-param-derived `tag0` sites and re-allocating once if the iteration bound `rem` is exhausted.
// local
fn xa_be_x64_r1w_post_ra_fix(air_fn: Val, mir: Val, ra: Val, fast_ra_p: Val, check_p: Val, target: Val, nogc_fns: Val, ipra_m: Val, fn_lbl_map: Val, rem: Val) -> Val {
    let nfn = xa_be_x64_r1w_param_ra_fn(air_fn, nth(0, mir), nth(1, mir), ra, fn_lbl_map, ipra_m);
    if nfn.is_none() {
        vec![air_fn, mir, ra]
    } else if (rem <= 0) {
        let ffn = xa_be_x64_r1w_strip_all_fn(air_fn);
        if ffn.is_none() {
            vec![air_fn, mir, ra]
        } else {
            xa_be_x64_ra_remat_once(ffn, fast_ra_p, check_p, target, nogc_fns, ipra_m)
        }
    } else {
        let r = xa_be_x64_ra_remat_once(nfn, fast_ra_p, check_p, target, nogc_fns, ipra_m);
        xa_be_x64_r1w_post_ra_fix(nth(0, r), nth(1, r), nth(2, r), fast_ra_p, check_p, target, nogc_fns, ipra_m, fn_lbl_map, al_wrap((rem - 1)))
    }
}

/// xa-be-x64-ra-remat-ipra without the AVX2 retry: product tags are legalized for GC-root rule R1 first
/// (xa-air-l-r1w-fn), vector offsets fold into SIB displacements (xa-be-x64-vsib-fold-fn), RA runs, and post-RA
/// unguarded-param R1 legalization fires only if an unguarded-param `i64` actually lost `vkind = 1` via raw spill.
pub fn xa_be_x64_ra_remat_core(air_fn00: Val, fast_ra_p: Val, check_p: Val, target: Val, nogc_fns: Val, ipra_m: Val, fn_lbl_map: Val) -> Val {
    let air_fn0 = xa_be_x64_vsib_fold_fn(xa_air_l_r1w_fn(air_fn00));
    let air_fn = (if al_truthy(&(fast_ra_p)) { air_fn0 } else { xa_air_ra_remat_presplit(air_fn0, target) });
    let r0 = xa_be_x64_ra_remat_once(air_fn, fast_ra_p, check_p, target, nogc_fns, ipra_m);
    xa_be_x64_r1w_post_ra_fix(nth(0, r0), nth(1, r0), nth(2, r0), fast_ra_p, check_p, target, nogc_fns, ipra_m, fn_lbl_map, 3)
}

/// Lower one ABI-checked AIR-L function with optional module-wide `sv-m`, target descriptor `td`, `nogc-fns`, and
/// `nhr-ctx` (`(nhr-fns . nhr-target)`, `('local . nhr-target)` / `'local` for self-only check, or `nil`).
pub fn xa_be_x64_compile_fn_ra_sv_td_nhr(air_l_fn0: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, fast_ra_p: Val, check_p: Val, target0: Val, sv_m: Val, td: Val, nogc_fns: Val, nhr_ctx: Val) -> Val {
    xa_be_x64_compile_fn_ra_sv_td_ipra(air_l_fn0, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target0, sv_m, td, nogc_fns, nhr_ctx, None)
}

/// Attach internal proof metadata once per module compilation, never under a user function's string key.
pub fn xa_be_x64_fpx_label_map(labels: Val) -> Val {
    let m = (if labels.is_none() { HashMap::new() } else { labels });
    if m.contains_key(sym("xa-fpx-preconditions")) {
        m
    } else {
        map_put(m, sym("xa-fpx-preconditions"), xa_be_x64_fpx_user_table())
    }
}

/// Legalize before RA. Only the private full-runtime XAO label map carries the trusted proof key.
pub fn xa_be_x64_compile_fn_ra_sv_td_ipra(air_l_fn0: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, fast_ra_p: Val, check_p: Val, target0: Val, sv_m: Val, td: Val, nogc_fns: Val, nhr_ctx: Val, ipra_m: Val) -> Val {
    let rt = if al_truthy(&(fn_lbl_map)) {
        fn_lbl_map.get(sym("xa-fpx-runtime-preconditions"))
    } else {
        None
    };
    let p = if al_truthy(&(rt)) {
        rt
    } else {
        (if al_truthy(&(fn_lbl_map)) { fn_lbl_map.get(sym("xa-fpx-preconditions")) } else { None })
    };
    xa_be_x64_compile_fn_legalized(xa_be_x64_legalize_fpx(air_l_fn0, p, (!rt.is_none())), fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target0, sv_m, td, nogc_fns, nhr_ctx, ipra_m)
}

/// True when x86-64 MIR op `op` reads or writes the thread context (`gs:` / pinned-`r15` TC slot, `rd/wrgsbase`).
// local
fn xa_be_x64_r15b_tc_op_p(op: i64) -> bool {
    ((op == 70) || ((op == 71) || ((op == 150) || ((op == 177) || (op == 178)))))
}

/// True when MIR `ins` may sit in a borrowing function's entry prefix (`r15` still the caller's TC): a label, `align32`,
/// the stack guard's own `r11` forms and jumps, or the multi-value marker reset; none of them writes `r15`.
// local
fn xa_be_x64_r15b_pfx_ins_p(ins: Val) -> Val {
    let op = head(ins);
    (
        (op == 0) ||
        (
            (op == 191) ||
            (
                (op == 267) ||
                (
                    (op == 5) ||
                    (
                        (op == 7) ||
                        (
                            (ins == vec![150, 224, 0]) ||
                            (
                                ((op == 70) && (nth(1, ins) == 11)) ||
                                (
                                    ((op == 22) && ((nth(1, ins) == 4) && (nth(2, ins) == 11))) ||
                                    (
                                        ((op == 28) && ((nth(1, ins) == 11) && (nth(2, ins) == 11))) ||
                                        ((op == 11) && (nth(1, ins) == 11))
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

/// Jump target label of a `jcc`/`jmp` MIR instruction (ops 5 to 8), or nil for any other op.
// local
fn xa_be_x64_r15b_jmp_lbl(ins: Val) -> Val {
    let op = head(ins);
    if ((op == 5) || (op == 6)) {
        nth(2, ins)
    } else if ((op == 7) || (op == 8)) {
        nth(1, ins)
    } else {
        None
    }
}

/// True when `ir` saves `r15` (a raw `(3 5 off 15)` store or a `(18 15)` push), so the function borrows it.
// local
fn xa_be_x64_r15b_uses_r15_p(ir: Val) -> Val {
    if ir.is_none() {
        None
    } else if ((head(ir) == vec![18, 15]) ||
        ((head(head(ir)) == 3) && (nth(1, head(ir)) == 5) && (nth(3, head(ir)) == 15))) {
        true
    } else {
        xa_be_x64_r15b_uses_r15_p(tail(ir))
    }
}

/// Set of the labels `ir` defines (`(0 lbl)`), added to map `m`.
// local
fn xa_be_x64_r15b_lbls(ir: Val, m: Val) -> Val {
    if ir.is_none() {
        m
    } else if (head(head(ir)) == 0) {
        xa_be_x64_r15b_lbls(tail(ir), map_put(m, nth(1, head(ir)), true))
    } else {
        xa_be_x64_r15b_lbls(tail(ir), m)
    }
}

/// Safety net for an `r15` borrower: no call, `syscall` or indirect jump; TC ops only in the entry prefix (whose jumps
/// reach `rt_sb_stack_err` or `defs`); later jumps only to `defs` labels no prefix TC op or guard jump follows.
// local
fn xa_be_x64_r15b_ir_ok_p(ir: Val, pfx: Val, defs: Val, bad: Val, pend: Val) -> Val {
    if ir.is_none() {
        true
    } else {
        let ins = head(ir);
        let op = head(ins);
        let l = xa_be_x64_r15b_jmp_lbl(ins);
        if ((op == 9) || (op == 59) || (op == 53) || (op == 60)) {
            None
        } else if (al_truthy(&(pfx)) &&
            al_truthy(&(xa_be_x64_r15b_pfx_ins_p(ins))) &&
            (l.is_none() ||
                (l == "rt_sb_stack_err") ||
                (defs.contains_key(l) &&
                    (!(al_truthy(&(member(l, bad))))) &&
                    (!(al_truthy(&(member(l, pend)))))))) {
            if (op == 0) {
                xa_be_x64_r15b_ir_ok_p(tail(ir), true, defs, bad, cons(nth(1, ins), pend))
            } else if (al_truthy(&(xa_be_x64_r15b_tc_op_p(op))) || (l == "rt_sb_stack_err")) {
                xa_be_x64_r15b_ir_ok_p(tail(ir), true, defs, append(pend, bad), None)
            } else {
                xa_be_x64_r15b_ir_ok_p(tail(ir), true, defs, bad, pend)
            }
        } else if al_truthy(&(xa_be_x64_r15b_tc_op_p(op))) {
            None
        } else if ((!l.is_none()) && ((!defs.contains_key(l)) || al_truthy(&(member(l, bad))))) {
            None
        } else {
            xa_be_x64_r15b_ir_ok_p(tail(ir), None, defs, bad, pend)
        }
    }
}

/// True when `ir`, past its entry prefix, opens exactly the raw `rbp` frame the `-g` CFI walker describes (`push rbp;
/// mov rbp, rsp; [push hdr]; sub rsp, k`) and saves `r15` in the run of distinct aligned stores that follows it.
// local
fn xa_be_x64_r15b_frame_ok_p(ir: Val) -> Val {
    if ir.is_none() {
        None
    } else if al_truthy(&(xa_be_x64_r15b_pfx_ins_p(head(ir)))) {
        xa_be_x64_r15b_frame_ok_p(tail(ir))
    } else if ((head(ir) == vec![18, 5]) && pairp(tail(ir)) && (head(tail(ir)) == vec![1, 5, 4])) {
        let r = tail(tail(ir));
        let hdr = (pairp(r) && (head(head(r)) == 20));
        let r2 = (if al_truthy(&(hdr)) { tail(r) } else { r });
        if pairp(r2) {
            if (head(head(r2)) == 12) {
                if (nth(1, head(r2)) == 4) {
                    if numberp(nth(2, head(r2))) {
                        xa_be_x64_r15b_saves_r15_p(tail(r2), al_wrap((nth(2, head(r2)) + (if al_truthy(&(hdr)) { 8 } else { 0 }))), (if al_truthy(&(hdr)) { -16 } else { -8 }), None)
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

/// True when the leading `(3 5 off reg)` stores of `ir` (callee-saved `reg`, distinct, 8-aligned `off` in
/// `[-lim, top]`, `lim` the frame bytes below `rbp`) include `r15`; `seen` holds the registers and offsets so far.
// local
fn xa_be_x64_r15b_saves_r15_p(ir: Val, lim: Val, top: Val, seen: Val) -> Val {
    let ins = (if pairp(ir) { head(ir) } else { None });
    if pairp(ins) {
        if (head(ins) == 3) {
            if (nth(1, ins) == 5) {
                if numberp(nth(2, ins)) {
                    if (nth(2, ins) <= top) {
                        if (nth(2, ins) >= al_wrap((0 - lim))) {
                            if ((nth(2, ins) & 7) == 0) {
                                if al_truthy(&(xa_dwc_cs_reg_p(nth(3, ins)))) {
                                    if (!(al_truthy(&(member(nth(3, ins), seen))))) {
                                        if (!(al_truthy(&(member(nth(2, ins), seen))))) {
                                            if (nth(3, ins) == 15) {
                                                true
                                            } else {
                                                xa_be_x64_r15b_saves_r15_p(tail(ir), lim, top, cons(nth(3, ins), cons(nth(2, ins), seen)))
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

/// True when `ir` contains a `(150 224 0)` multi-value marker reset; a `no-tc` routine has none and may run before
/// its thread has a TC, so it must never gain one.
// local
fn xa_be_x64_r15b_has_mv_reset_p(ir: Val) -> Val {
    if ir.is_none() {
        None
    } else if (head(ir) == vec![150, 224, 0]) {
        true
    } else {
        xa_be_x64_r15b_has_mv_reset_p(tail(ir))
    }
}

/// True when `ir` starts with a string entry label `(0 "name")`, or an `align16`/`align32` (`51`/`191`) before one.
// local
fn xa_be_x64_r15b_entry_lead_p(ir: Val) -> Val {
    let op = head(head(ir));
    if (op == 0) {
        stringp(nth(1, head(ir)))
    } else if ((op == 51) || (op == 191) || (op == 267)) {
        (if pairp(tail(ir)) { xa_be_x64_r15b_entry_lead_p(tail(ir)) } else { None })
    } else {
        None
    }
}

/// Moves every `(150 224 0)` reset of `ir` to one right after the leading entry labels: a call-free function never sets
/// the marker, so clearing it on entry (while `r15` is still the TC) equals clearing it on every return.
// local
fn xa_be_x64_r15b_move_mv_reset(ir: Val, lead: Val, acc: Val) -> Val {
    if ir.is_none() {
        reverse(acc)
    } else if (head(ir) == vec![150, 224, 0]) {
        xa_be_x64_r15b_move_mv_reset(tail(ir), lead, acc)
    } else if (al_truthy(&(lead)) && al_truthy(&(xa_be_x64_r15b_entry_lead_p(ir)))) {
        xa_be_x64_r15b_move_mv_reset(tail(ir), true, cons(head(ir), acc))
    } else if al_truthy(&(lead)) {
        xa_be_x64_r15b_move_mv_reset(ir, None, cons(vec![150, 224, 0], acc))
    } else {
        xa_be_x64_r15b_move_mv_reset(tail(ir), None, cons(head(ir), acc))
    }
}

/// True when no instruction of `insts[i..n)` may reach a call, safepoint, heap allocation, barrier or the TC; the
/// code-free `h.const`, `h.refine` and stack `l.alloca` pass (a lazily built quote is caught after emission).
// local
fn xa_be_x64_r15b_insts_ok_p(insts: Val, i: i64, n: i64) -> bool {
    if (i >= n) {
        true
    } else if al_truthy(&({
        let ins = xa_air_v_inst_at(insts, i);
        let o = xa_air_inst_op(ins).to_string();
        if al_truthy(&(xa_air_l_r1w_call_ins_p(ins))) {
            ((!(o == "h.const")) && ((!(o == "h.refine")) && (!(o == "l.alloca"))))
        } else {
            None
        }
    })) {
        None
    } else if al_truthy(&({
        let o = (xa_air_inst_op(xa_air_v_inst_at(insts, i))).to_string();
        al_or(string_eq_at(o, 0, "l.tc."), || (o == "l.sys"))
    })) {
        None
    } else {
        xa_be_x64_r15b_insts_ok_p(insts, al_wrap((i + 1)), n)
    }
}

/// True when every block of `blocks[b..nb)` is call- and TC-free and ends in `jump`, `br` or a single-value `ret`
/// (no trap, tail call, jump-table `switch` or multi-value return).
// local
fn xa_be_x64_r15b_blks_ok_p(blocks: Val, b: i64, nb: i64) -> bool {
    if (b >= nb) {
        true
    } else {
        let blk = xa_air_v_blk_at(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let tm = xa_air_blk_term(blk);
        let op = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
        if al_truthy(&(xa_be_x64_r15b_insts_ok_p(insts, 0, xa_air_v_ninsts(insts)))) {
            if ((op == "jump") || (op == "br") || ((op == "ret") && (xa_list_len(xa_air_term_args(tm)) <= 1))) {
                xa_be_x64_r15b_blks_ok_p(blocks, al_wrap((b + 1)), nb)
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// True when root-register `target` pins `r15` for a Linux/Android `tc-r15` TC and AIR-L `fn` may borrow it: not a
/// leaf C-ABI clone or sandbox, at most 6 params (no TC staging); `-g` changes nothing, keeping images byte-identical.
// local
fn xa_be_x64_r15b_cand_p(fn_: Val, target: Val, td: Val, cmod: Val, data_map: Val) -> Val {
    if (!td.is_none()) {
        if al_truthy(&(xa_tgt_tc_r15_p(td))) {
            if (!al_truthy(&(xa_tgt_win64_abi_p(td)))) {
                if (!al_truthy(&(xa_cmod_sandbox_p(cmod)))) {
                    if xa_be_leaf_ctx_of(data_map).is_none() {
                        if (xa_air_ra_tgt_name(target) == "x86-64") {
                            if al_truthy(&(xa_air_ra_tgt_is_pinned_p(target, "r15"))) {
                                if (!(al_truthy(&(xa_air_ra_tgt_is_pinned_p(target, "rbx"))))) {
                                    if (xa_list_len(xa_air_fn_rets(fn_)) <= 1) {
                                        if (xa_list_len(xa_air_fn_params(fn_)) <= 6) {
                                            {
                                                let blocks = xa_air_fn_blocks(fn_);
                                                xa_be_x64_r15b_blks_ok_p(blocks, 0, xa_air_v_nblks(blocks))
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

/// The `r15`-unpinned twin of a pinned-TC x86-64 RA target: the no-heap-regs one when `r12`/`r13` are free.
// local
fn xa_be_x64_r15b_target(target: Val) -> Val {
    if al_truthy(&(xa_air_ra_tgt_is_pinned_p(target, "r12"))) {
        xa_air_ra_target_x64()
    } else {
        xa_air_ra_target_x64_nhr()
    }
}

/// Shared post-legalization backend; runtime callers apply their trusted whole-module context first. A call-free
/// `tc-r15` function may borrow `r15` (xa-be-x64-r15b-cand-p), recompiled with it pinned if its IR fails the check.
pub fn xa_be_x64_compile_fn_legalized(air_l_fn0: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, fast_ra_p: Val, check_p: Val, target0: Val, sv_m: Val, td: Val, nogc_fns: Val, nhr_ctx: Val, ipra_m: Val) -> Val {
    xa_be_x64_compile_fn_legalized_b(air_l_fn0, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target0, sv_m, td, nogc_fns, nhr_ctx, ipra_m, (!al_truthy(&(fast_ra_p))))
}

/// xa-be-x64-compile-fn-legalized with `r15` borrowing allowed only when `r15b-ok`.
// local
fn xa_be_x64_compile_fn_legalized_b(air_l_fn0: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, fast_ra_p: Val, check_p: Val, target0: Val, sv_m: Val, td: Val, nogc_fns: Val, nhr_ctx: Val, ipra_m: Val, r15b_ok: Val) -> Val {
    if (al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(air_l_fn0), "x64-hw-leaf"))) &&
        (td.is_none() || (!al_truthy(&(xa_tgt_windows_p(td)))))) {
        xa_x64_compile_media_leaf(xa_air_fn_name(air_l_fn0), cmod)
    } else if ((xa_air_fn_name(air_l_fn0) == "rt_sha1_blocks_shani") &&
        al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(air_l_fn0), "hw-sha1"))) &&
        al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(air_l_fn0), "noguard"))) &&
        (td.is_none() || (!al_truthy(&(xa_tgt_windows_p(td)))))) {
        let bl = xa_be_x64_reserve_blk_lbls(2, cmod);
        xa_air_ok(
            vec![
                xa_be_x64_sha1_hw_ir(
                    xa_be_x64_fn_lbl("rt_sha1_blocks_shani", fn_lbl_map),
                    head(bl),
                    al_wrap((head(bl) + 1))
                ),
                tail(bl),
                vec![0, 0, 0, sym("fast"), (if al_truthy(&(check_p)) { vec![None, 0, true, 0] } else { None })]
            ]
        )
    } else {
        let fn0_name = xa_air_fn_name(air_l_fn0);
        let nhr_tag = (if pairp(nhr_ctx) { head(nhr_ctx) } else { nhr_ctx });
        let nhr_tgt = (if pairp(nhr_ctx) { tail(nhr_ctx) } else { None });
        let is_nhr = if (!al_truthy(&(fast_ra_p))) {
            if (!al_truthy(&(xa_cmod_sandbox_p(cmod)))) {
                if (xa_air_ra_tgt_name(target0) == "x86-64") {
                    (if al_eq(nhr_tag, sym("local")) { xa_be_x64_fn_local_nhr_p(air_l_fn0) } else { (if nhr_tag.is_none() { None } else { nhr_tag.contains_key(fn0_name) }) })
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        };
        let target1 = if al_truthy(&(is_nhr)) {
            (if nhr_tgt.is_none() { xa_air_ra_target_x64_for_nhr(target0) } else { nhr_tgt })
        } else {
            target0
        };
        let r15b_p = if al_truthy(&(r15b_ok)) {
            xa_be_x64_r15b_cand_p(air_l_fn0, target1, td, cmod, data_map)
        } else {
            None
        };
        let target = (if al_truthy(&(r15b_p)) { xa_be_x64_r15b_target(target1) } else { target1 });
        let eff_nogc = (if (!al_truthy(&(is_nhr))) { nogc_fns } else { (if nogc_fns.is_none() { if al_truthy(&(xa_cmod_map_p(nhr_tag))) {
            nhr_tag
        } else {
            map_put(HashMap::new(), fn0_name, true)
        } } else { (if al_truthy(&(xa_cmod_map_p(nhr_tag))) { xa_obj_x64_str_set(map_keys(nhr_tag), nogc_fns) } else { (if nogc_fns.contains_key(fn0_name) { nogc_fns } else { map_put(nogc_fns, fn0_name, true) }) }) }) });
        let rm = xa_be_x64_ra_remat_ipra(air_l_fn0, fast_ra_p, check_p, target, eff_nogc, ipra_m, fn_lbl_map);
        let air_l_fn = nth(0, rm);
        let mir_res = nth(1, rm);
        let mfn = nth(0, mir_res);
        let vmap = nth(1, mir_res);
        let vrep_m = nth(2, mir_res);
        let bmap = nth(3, mir_res);
        let clo_self_vids = nth(4, mir_res);
        let ra_res = nth(2, rm);
        let ra_chk = if al_truthy(&(check_p)) {
            xa_air_ra_check_result(mfn, target, ra_res)
        } else {
            vec![true, None]
        };
        if (nth(0, ra_chk)).is_none() {
            xa_air_err(concat("Post-RA check failed in ", concat(xa_air_fn_name(air_l_fn), concat(": ", xa_be_x64_join_errs(nth(1, ra_chk))))))
        } else {
            let fname = xa_air_fn_name(air_l_fn);
            let fn_lbl = xa_be_x64_fn_lbl(fname, fn_lbl_map);
            let fattrs = xa_air_fn_attrs(air_l_fn);
            let noguard_p = xa_air_v_has_attr_p(fattrs, "noguard");
            let entry_aliases = xa_be_x64_fn_entry_aliases(fattrs, None);
            let blks = xa_air_fn_blocks(air_l_fn);
            let nblks = xa_air_v_nblks(blks);
            let bl_res = xa_be_x64_reserve_blk_lbls(nblks, cmod);
            let blk_lbl_map = head(bl_res);
            let cmod1 = tail(bl_res);
            let loc_map = xa_air_ra_res_loc_map(ra_res);
            let use_cnt_m = xa_be_x64_count_fn_uses(blks, nblks, vmap, xa_air_ra_mfn_vregs(mfn).len());
            let bjoin_m = xa_be_x64_map_or_nil(xa_be_x64_build_bool_joins(blks, 0, nblks, use_cnt_m, HashMap::new()));
            let emit_ord0 = xa_be_x64_partition_cold_order_ex(xa_air_ra_res_order(ra_res), blks, bjoin_m, None, None);
            let emit_ord = xa_be_x64_r3_latch_fallthrough(emit_ord0, blks, air_l_fn);
            let leaf_plan = xa_be_leaf_c_abi_plan(data_map);
            let xcands = if ((!td.is_none()) &&
                    al_truthy(&(xa_tgt_win64_abi_p(td))) &&
                    (!xa_be_leaf_ctx_of(data_map).is_none())) {
                vec![5, 4, 3, 2, 1, 0]
            } else {
                None
            };
            let fmode0 = (if (!leaf_plan.is_none()) { sym("force-frame") } else { sym("try-frameless") });
            let fr0 = xa_be_x64_fr_with_xmm_cands(
                xa_be_x64_fr_with_scratch(xa_be_x64_build_frame_opts(air_l_fn, mfn, ra_res, vrep_m, fmode0), target),
                xcands
            );
            let res0 = xa_be_x64_emit_fn_body_sv_td(
                air_l_fn,
                ra_res,
                loc_map,
                vmap,
                fr0,
                fn_lbl_map,
                data_map,
                fn_lbl,
                entry_aliases,
                noguard_p,
                blk_lbl_map,
                bmap,
                use_cnt_m,
                bjoin_m,
                emit_ord,
                target,
                clo_self_vids,
                cmod1,
                sv_m,
                td
            );
            let need_retry = if al_truthy(&(xa_be_x64_fr_frameless_p(fr0))) {
                xa_be_x64_ir_uses_neg_rbp_p(head(res0))
            } else {
                None
            };
            let fr = if al_truthy(&(need_retry)) {
                xa_be_x64_fr_with_xmm_cands(
                    xa_be_x64_fr_with_scratch(
                        xa_be_x64_build_frame_opts(air_l_fn, mfn, ra_res, vrep_m, sym("force-frame")),
                        target
                    ),
                    xcands
                )
            } else {
                fr0
            };
            let res1 = if al_truthy(&(need_retry)) {
                xa_be_x64_emit_fn_body_sv_td(
                    air_l_fn,
                    ra_res,
                    loc_map,
                    vmap,
                    fr,
                    fn_lbl_map,
                    data_map,
                    fn_lbl,
                    entry_aliases,
                    noguard_p,
                    blk_lbl_map,
                    bmap,
                    use_cnt_m,
                    bjoin_m,
                    emit_ord,
                    target,
                    clo_self_vids,
                    cmod1,
                    sv_m,
                    td
                )
            } else {
                res0
            };
            let ir_list = if (al_truthy(&(r15b_p)) && al_truthy(&(xa_be_x64_r15b_has_mv_reset_p(head(res1))))) {
                xa_be_x64_r15b_move_mv_reset(head(res1), true, None)
            } else {
                head(res1)
            };
            let new_cmod = tail(res1);
            let n_vregs = xa_air_ra_mfn_vregs(mfn).len();
            let n_gc_slots = xa_be_x64_fr_n_tot(fr);
            let tot_bytes = xa_be_x64_fr_tot_bytes(fr);
            let pushi0 = xa_be_x64_ir_first_pushi(ir_list);
            let n_gc_min = if (numberp(pushi0) && (pushi0 < n_gc_slots) && al_truthy(&(xa_cmod_o2_p(cmod1)))) {
                xa_list_len(xa_be_x64_fr_saved_roots(fr))
            } else {
                n_gc_slots
            };
            let min_guard = (if al_truthy(&(xa_be_x64_fr_frameless_p(fr))) { 0 } else { al_wrap((tot_bytes + 16)) });
            let chk = if al_truthy(&(check_p)) {
                xa_be_x64_check_ir_full(ir_list, xa_be_x64_fr_counted_p(fr), n_gc_min, noguard_p, min_guard)
            } else {
                cons(true, None)
            };
            if (al_truthy(&(r15b_p)) &&
                ((!(al_truthy(&(xa_be_x64_r15b_ir_ok_p(ir_list, true, xa_be_x64_r15b_lbls(ir_list, HashMap::new()), None, None))))) ||
                    (al_truthy(&(xa_be_x64_r15b_uses_r15_p(ir_list))) &&
                        (!al_truthy(&(xa_be_x64_r15b_frame_ok_p(ir_list))))) ||
                    (!(al_eq(xa_cmod_xcmquos(new_cmod), xa_cmod_xcmquos(cmod)))))) {
                xa_be_x64_compile_fn_legalized_b(air_l_fn0, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target0, sv_m, td, nogc_fns, nhr_ctx, ipra_m, None)
            } else if head(chk).is_none() {
                xa_air_err(concat("Post-emission IR check failed in ", concat(fname, concat(": ", xa_be_x64_join_errs(tail(chk))))))
            } else {
                xa_air_ok(
                    vec![
                        ir_list,
                        new_cmod,
                        vec![
                            n_vregs,
                            n_gc_slots,
                            tot_bytes,
                            xa_air_ra_res_mode(ra_res),
                            if al_truthy(&(check_p)) {
                                vec![xa_be_x64_fr_counted_p(fr), n_gc_min, noguard_p, min_guard]
                            } else {
                                None
                            },
                            if (!leaf_plan.is_none()) {
                                xa_be_x64_leaf_param_homes(air_l_fn, leaf_plan, loc_map, vmap, fr)
                            } else {
                                None
                            }
                        ]
                    ]
                )
            }
        }
    }
}

/// Re-run the post-emission check on a checked function's peepholed IR, the instructions the assembler encodes, with
/// the frame facts its compile meta carries; nil when it passes, else the diagnostic (also when the facts are absent).
pub fn xa_be_x64_final_ir_err(fname: Val, ir: Val, meta: Val) -> Val {
    let ca = xa_nth_safe(4, meta);
    let chk = if pairp(ca) {
        xa_be_x64_check_ir_full(ir, nth(0, ca), nth(1, ca), nth(2, ca), nth(3, ca))
    } else {
        cons(None, vec!["no post-emission frame facts"])
    };
    if al_truthy(&(head(chk))) {
        None
    } else {
        concat("Post-peephole IR check failed in ", concat(fname, concat(": ", xa_be_x64_join_errs(tail(chk)))))
    }
}

/// Lower one ABI-checked AIR-L function with optional module-wide single-value map `sv-m` and target descriptor `td`.
pub fn xa_be_x64_compile_fn_ra_sv_td(air_l_fn0: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, fast_ra_p: Val, check_p: Val, target: Val, sv_m: Val, td: Val, nogc_fns: Val) -> Val {
    xa_be_x64_compile_fn_ra_sv_td_nhr(air_l_fn0, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target, sv_m, td, nogc_fns, sym("local"))
}

/// Lower one ABI-checked AIR-L function with optional module-wide single-value map `sv-m`.
pub fn xa_be_x64_compile_fn_ra_sv(air_l_fn: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, fast_ra_p: Val, check_p: Val, target: Val, sv_m: Val) -> Val {
    xa_be_x64_compile_fn_ra_sv_td(air_l_fn, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target, sv_m, None, None)
}

/// Lower one ABI-checked AIR-L function: MIR build, full or fast RA, optional post-RA check, optimistic frameless
/// emission with automatic framed retry on negative-rbp access, and IR check.
pub fn xa_be_x64_compile_fn_ra(air_l_fn: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, fast_ra_p: Val, check_p: Val, target: Val) -> Val {
    xa_be_x64_compile_fn_ra_sv(air_l_fn, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target, None)
}

/// Compile one AIR-L function to x86-64 IR using the default x86-64 RA target descriptor and caller-chosen check flags.
pub fn xa_be_x64_compile_fn_opts(air_l_fn: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, fast_ra_p: Val, check_p: Val) -> Val {
    xa_be_x64_compile_fn_with_tgt(air_l_fn, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, xa_air_ra_target_x64())
}

/// Compile one AIR-L function to x86-64 IR with post-RA and post-emission checks enabled.
pub fn xa_be_x64_compile_fn(air_l_fn: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, fast_ra_p: Val) -> Val {
    xa_be_x64_compile_fn_opts(air_l_fn, fn_lbl_map, data_map, cmod, fast_ra_p, true)
}

/// Build a lookup map from AIR module `(data name kind payload)` entries for constant lowering.
pub fn xa_be_x64_build_data_map_loop(entries: Val, dm: Val) -> Val {
    if entries.is_none() {
        dm
    } else {
        let d = head(entries);
        xa_be_x64_build_data_map_loop(tail(entries), map_put(dm, (nth(0, d)).to_string(), vec![(nth(1, d)).to_string(), nth(2, d)]))
    }
}

/// `(qid . cm)` for the quote of data label `lbl`: one shared quote per `vec` or finite `f64` label so out-of-line
/// and every inlined `h.const` load the same `eq`-identical object; `pair`/`map` data get one per reference.
pub fn xa_be_x64_data_quote(kind: Val, lbl: Val, payload: Val, cm: Val) -> Val {
    if ((kind == "vec") ||
        ((kind == "f64") &&
            f64p(payload) &&
            xa_be_x64_float_special_bits(f64_to_str(payload)).is_none())) {
        let hit = xa_cmod_quote_lbl_get(lbl, payload, cm);
        if hit.is_none() {
            xa_cmod_add_quote_lbl(lbl, payload, xa_be_x64_norm_qval(payload), cm)
        } else {
            cons(hit, cm)
        }
    } else {
        xa_cmod_add_quote(xa_be_x64_norm_qval(payload), cm)
    }
}

/// Compile each function with the same module facts, while threading updated intern tables and, for raw-ABI leaves,
/// the interprocedural clobber facts (`ipra`, see xa-be-x64-ipra-init) that later call sites in the module reuse. The
/// caller peepholes the returned IR, so checked builds also check that peepholed form (xa-be-x64-final-ir-err).
/// Optional `keep-call-trap-p` (default `nil`) enforces direct call-trap preservation for `"rt_prim_oob"`.
// local
fn xa_be_x64_compile_mod_loop_facts_ex(funcs: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, fast_ra_p: Val, check_p: Val, target: Val, sv_m: Val, nogc_fns: Val, nhr_ctx: Val, ipra: Val, keep_call_trap_p: Val, acc: Val) -> Val {
    if funcs.is_none() {
        xa_air_ok(vec![reverse(acc), cmod])
    } else {
        let res = xa_be_x64_compile_fn_with_facts_ipra(head(funcs), fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target, sv_m, nogc_fns, nhr_ctx, (if ipra.is_none() { None } else { ipra[1] }));
        if al_truthy(&(xa_air_err_p(res))) {
            res
        } else {
            let payload = tail(res);
            let fn_ir = xa_be_x64_peep_keep_call_trap(nth(0, payload), keep_call_trap_p);
            let cmod1 = nth(1, payload);
            let e = if al_truthy(&(check_p)) {
                xa_be_x64_final_ir_err(xa_air_fn_name(head(funcs)), xa_be_x64_peep_keep_call_trap(xa_peephole_for_mod(fn_ir, cmod1), keep_call_trap_p), nth(2, payload))
            } else {
                None
            };
            if al_truthy(&(e)) {
                xa_air_err(e)
            } else {
                xa_be_x64_compile_mod_loop_facts_ex(tail(funcs), fn_lbl_map, data_map, cmod1, fast_ra_p, check_p, target, sv_m, nogc_fns, nhr_ctx, xa_be_x64_ipra_record(ipra, head(funcs), fn_ir), keep_call_trap_p, cons(xa_be_x64_ipra_align(ipra, head(funcs), fn_ir), acc))
            }
        }
    }
}

/// Default module-compilation loop with `keep-call-trap-p = nil` for hosted builds and preassembled templates.
// local
fn xa_be_x64_compile_mod_loop_facts(funcs: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, fast_ra_p: Val, check_p: Val, target: Val, sv_m: Val, nogc_fns: Val, nhr_ctx: Val, ipra: Val, acc: Val) -> Val {
    xa_be_x64_compile_mod_loop_facts_ex(funcs, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target, sv_m, nogc_fns, nhr_ctx, ipra, None, acc)
}

/// Starts each raw module leaf that other module functions call on a 32-byte boundary (`align32`, op 191): small hot
/// leaves at a 48 mod 64 start measurably starve the front end; entry points called only from outside stay packed.
pub fn xa_be_x64_ipra_align(ipra: Val, fn_: Val, ir: Val) -> Val {
    if (ipra.is_none() || (!ipra[3].contains_key(xa_air_fn_name(fn_)))) {
        ir
    } else {
        cons(vec![191], ir)
    }
}

/// Compute the GC and no-heap-regs facts once for all functions supplied to the module backend.
pub fn xa_be_x64_compile_mod_loop_tgt_sv(funcs: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, fast_ra_p: Val, check_p: Val, target: Val, sv_m: Val, acc: Val) -> Val {
    let nhr_ctx = xa_be_x64_mk_nhr_ctx(funcs, target);
    xa_be_x64_compile_mod_loop_facts(funcs, xa_be_x64_fpx_label_map(fn_lbl_map), data_map, cmod, fast_ra_p, check_p, target, sv_m, xa_be_x64_compute_nogc_fns(funcs), nhr_ctx, (if al_truthy(&(fast_ra_p)) { None } else { xa_be_x64_ipra_init(funcs, nhr_ctx) }), acc)
}

/// Compile every function in an AIR-L module sequentially while threading updated cmod intern tables.
pub fn xa_be_x64_compile_mod_loop_opts(funcs: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, fast_ra_p: Val, check_p: Val, acc: Val) -> Val {
    xa_be_x64_compile_mod_loop_tgt_sv(funcs, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, xa_air_ra_target_x64(), xa_be_x64_compute_sv_lbls(funcs, fn_lbl_map), acc)
}

/// Verify and compile an entire AIR-L module to x86-64 IR lists with explicit privilege, check, and `keep-call-trap-p` flags.
pub fn xa_be_x64_compile_mod_full_opts_ex(air_l_mod: Val, fn_lbl_map: Val, cmod: Val, fast_ra_p: Val, allow_priv_p: Val, verify_p: Val, check_p: Val, keep_call_trap_p: Val) -> Val {
    let vres = if al_truthy(&(verify_p)) {
        xa_air_verify_mod_opts(air_l_mod, allow_priv_p)
    } else {
        vec![true, None]
    };
    if (nth(0, vres)).is_none() {
        xa_air_err(concat("AIR module verification failed: ", xa_be_x64_join_errs(nth(1, vres))))
    } else {
        let dm = xa_be_x64_build_data_map_loop(xa_air_mod_data(air_l_mod), HashMap::new());
        let funcs = xa_air_mod_funcs(air_l_mod);
        let target = xa_air_ra_target_x64();
        let sv_m = xa_be_x64_compute_sv_lbls(funcs, fn_lbl_map);
        let nhr_ctx = xa_be_x64_mk_nhr_ctx(funcs, target);
        xa_be_x64_compile_mod_loop_facts_ex(funcs, xa_be_x64_fpx_label_map(fn_lbl_map), dm, cmod, fast_ra_p, check_p, target, sv_m, xa_be_x64_compute_nogc_fns(funcs), nhr_ctx, (if al_truthy(&(fast_ra_p)) { None } else { xa_be_x64_ipra_init(funcs, nhr_ctx) }), keep_call_trap_p, None)
    }
}

/// Verify and compile an entire AIR-L module to x86-64 IR lists with explicit privilege and check flags.
pub fn xa_be_x64_compile_mod_full_opts(air_l_mod: Val, fn_lbl_map: Val, cmod: Val, fast_ra_p: Val, allow_priv_p: Val, verify_p: Val, check_p: Val) -> Val {
    xa_be_x64_compile_mod_full_opts_ex(air_l_mod, fn_lbl_map, cmod, fast_ra_p, allow_priv_p, verify_p, check_p, None)
}

/// Verify and compile an AIR-L module with checks enabled and configurable privileged-op permission.
pub fn xa_be_x64_compile_mod_opts(air_l_mod: Val, fn_lbl_map: Val, cmod: Val, fast_ra_p: Val, allow_priv_p: Val) -> Val {
    xa_be_x64_compile_mod_full_opts(air_l_mod, fn_lbl_map, cmod, fast_ra_p, allow_priv_p, true, true)
}

/// Look up an external host symbol address, failing closed on names missing from `rt_jit_symtab`.
pub fn xa_be_x64_jit_lookup_ext(sym_2: Val, ext_tbl: Val) -> Val {
    let hit = ext_tbl.get(sym_2);
    if hit.is_none() {
        panic!("{}", concat("Unknown x86-64 JIT symbol: ", sym_2.to_string()));
    } else {
        hit
    }
}

/// True iff a rel32/RIP-relative reference from anywhere inside the 32 MiB (+64 KiB) JIT buffer at `jitvbase`
/// reaches `addr` without signed 32-bit displacement overflow.
pub fn xa_be_x64_jit_rel32_safe_p(addr: Val, jitvbase: Val) -> Val {
    (((addr - (jitvbase + 33619968)) >= -2147483648) && ((addr - jitvbase) <= 2147483647))
}

/// Record every string label defined in a normalized IR/data list (numeric labels stay function-local).
pub fn xa_be_x64_jit_collect_lbls(insts: Val, tbl: Val) -> Val {
    if insts.is_none() {
        tbl
    } else {
        let ins = head(insts);
        if (pairp(ins) && (head(ins) == 0) && stringp(nth(1, ins))) {
            xa_be_x64_jit_collect_lbls(tail(insts), map_put(tbl, nth(1, ins), true))
        } else {
            xa_be_x64_jit_collect_lbls(tail(insts), tbl)
        }
    }
}

/// Record the string labels of every normalized function IR in `irs`.
pub fn xa_be_x64_jit_collect_irs_lbls(irs: Val, tbl: Val) -> Val {
    if irs.is_none() {
        tbl
    } else {
        xa_be_x64_jit_collect_irs_lbls(tail(irs), xa_be_x64_jit_collect_lbls(head(irs), tbl))
    }
}

/// Add to `need` every string label that a label-referencing opcode in the normalized list `insts` names and the unit
/// does not define: `jmp`/`jmps`/`call`/`mov-ripr`/`quad-label` keep it in slot 1, `jcc`/`jccs`/`lea-rip`/`mov-rrip`
/// in slot 2 (exactly the forms `xa-be-x64-jit-rw-ins` and `xa-be-x64-jit-rewrite-data` resolve against the host).
pub fn xa_be_x64_jit_need_lbls(insts: Val, local_lbls: Val, need: Val) -> Val {
    if insts.is_none() {
        need
    } else {
        let ins = head(insts);
        let lbl = {
            match head(ins) {
                7 | 8 | 9 | 17 | 47 => {
                    nth(1, ins)
                }
                5 | 6 | 15 | 16 | 180 => {
                    nth(2, ins)
                }
                _ => {
                    None
                }
            }
        };
        xa_be_x64_jit_need_lbls(tail(insts), local_lbls, if (stringp(lbl) && (!local_lbls.contains_key(lbl)) && (!need.contains_key(lbl))) {
            map_put(need, lbl, true)
        } else {
            need
        })
    }
}

/// Collect the external labels referenced by every normalized function IR in `irs`.
pub fn xa_be_x64_jit_need_irs(irs: Val, local_lbls: Val, need: Val) -> Val {
    if irs.is_none() {
        need
    } else {
        xa_be_x64_jit_need_irs(tail(irs), local_lbls, xa_be_x64_jit_need_lbls(head(irs), local_lbls, need))
    }
}

/// Bind the host symbols a unit references to their `rt_jit_symtab` addresses in one pass over the alist. Only names in
/// `need` are inserted (a later duplicate wins, as in a full-table build), so a unit pays one hash probe per host
/// symbol instead of two full 1,100+ entry map builds; the result is both the external table and the assembler seed.
pub fn xa_be_x64_jit_ext_need(symalist: Val, need: Val, tbl: Val) -> Val {
    if symalist.is_none() {
        tbl
    } else {
        let ent = head(symalist);
        xa_be_x64_jit_ext_need(tail(symalist), need, (if need.contains_key(head(ent)) { map_put(tbl, head(ent), tail(ent)) } else { tbl }))
    }
}

/// Normalize every function IR in `irs` to numeric opcodes, preserving order.
pub fn xa_be_x64_jit_norm_irs(irs: Val, acc: Val) -> Val {
    if irs.is_none() {
        reverse(acc)
    } else {
        xa_be_x64_jit_norm_irs(tail(irs), cons(xa_norm_insts(head(irs)), acc))
    }
}

/// External target of a label operand: a string label not defined by the unit itself, else nil.
pub fn xa_be_x64_jit_ext_target(lbl: Val, local_lbls: Val) -> Val {
    if (stringp(lbl) && (!local_lbls.contains_key(lbl))) {
        lbl
    } else {
        None
    }
}

/// Clear the hot and cold code accumulators of an xa-cmod. Plain functions stand in for `xa-cmod-upd` here: that
/// macro is defined in a later module, which the single-pass Stage-0 VM cannot expand inside this file.
pub fn xa_be_x64_cmod_reset_code(mod_: Val) -> Val {
    cons(None, cons(None, tail(tail(mod_))))
}

/// Clear only the hot code accumulator of an xa-cmod, keeping its cold code, id counter, and metadata.
pub fn xa_be_x64_cmod_reset_hot(mod_: Val) -> Val {
    cons(None, tail(mod_))
}

/// Set the pure flag (metadata slot 20) and `xcmo2` (slot 21) of an xa-cmod, as for sandboxed JIT modules.
pub fn xa_be_x64_cmod_set_pure_o2(mod_: Val, o2val: Val) -> Val {
    xa_cmod_with_v(mod_, map_put(map_put(tail(tail(tail(mod_))), 20, true), 21, o2val))
}

/// First veneer id at or after `id` whose `.Ljit_ven_<id>` label collides with no unit-local or external label.
pub fn xa_be_x64_jit_free_ven_id(id: Val, local_lbls: Val, ext_tbl: Val) -> Val {
    let vlbl = concat(".Ljit_ven_", id.to_string());
    if (local_lbls.contains_key(vlbl) || ext_tbl.contains_key(vlbl)) {
        xa_be_x64_jit_free_ven_id(al_wrap((id + 1)), local_lbls, ext_tbl)
    } else {
        id
    }
}

/// Return (label next-id ven-map ven-rev) for the deduplicated register-free far veneer
/// `jmp qword ptr [rip + 2]; ud2; .quad addr` (`FF 25 02 00 00 00 0F 0B` = 796855659068007935 LE + 8-byte addr).
/// Preserves every GPR (including r11 live into rt_tail_guard / rt_tail_guard_chk), flags, and stack.
pub fn xa_be_x64_jit_add_veneer(sym_2: Val, jc: Val, next_id: Val, ven_map: Val, ven_rev: Val) -> Val {
    let hit = ven_map.get(sym_2);
    if (!hit.is_none()) {
        vec![hit, next_id, ven_map, ven_rev]
    } else {
        let addr = xa_be_x64_jit_lookup_ext(sym_2, nth(1, jc));
        let vid = xa_be_x64_jit_free_ven_id(next_id, nth(0, jc), nth(1, jc));
        let vlbl = concat(".Ljit_ven_", vid.to_string());
        let ven_rev2 = cons(vec![46, addr], cons(vec![46, 796855659068007935], cons(vec![0, vlbl], ven_rev)));
        vec![vlbl, al_wrap((vid + 1)), map_put(ven_map, sym_2, vlbl), ven_rev2]
    }
}

/// Rewrite one branch (`op`/`cc` prefix + external `ext`) as a rel32 form when near, else through a far veneer;
/// short rel8 forms are widened since external targets are never within rel8 range.
pub fn xa_be_x64_jit_rw_branch(wop: Val, cc: Val, ext: Val, jc: Val, next_id: Val, ven_map: Val, ven_rev: Val, acc: Val) -> Val {
    let addr = xa_be_x64_jit_lookup_ext(ext, nth(1, jc));
    if al_truthy(&(xa_be_x64_jit_rel32_safe_p(addr, nth(2, jc)))) {
        vec![
            cons((if cc.is_none() { vec![wop, ext] } else { vec![wop, cc, ext] }), acc),
            next_id,
            ven_map,
            ven_rev
        ]
    } else {
        let vr = xa_be_x64_jit_add_veneer(ext, jc, next_id, ven_map, ven_rev);
        let vlbl = nth(0, vr);
        vec![
            cons((if cc.is_none() { vec![wop, vlbl] } else { vec![wop, cc, vlbl] }), acc),
            nth(1, vr),
            nth(2, vr),
            nth(3, vr)
        ]
    }
}

/// Rewrite one normalized instruction against the JIT link context `jc` = (local-lbls ext-tbl jitvbase), returning
/// (acc next-id ven-map ven-rev): far `lea-rip`/`mov-rrip` become `movabs` (+ load), far `mov-ripr` stores go
/// through r11, and external `quad-label` words become absolute quads.
pub fn xa_be_x64_jit_rw_ins(ins: Val, jc: Val, next_id: Val, ven_map: Val, ven_rev: Val, acc: Val) -> Val {
    let op = head(ins);
    let local_lbls = nth(0, jc);
    let ext_tbl = nth(1, jc);
    let jitvbase = nth(2, jc);
    if ((op == 7) || (op == 8) || (op == 9)) {
        let ext = xa_be_x64_jit_ext_target(nth(1, ins), local_lbls);
        if ext.is_none() {
            vec![cons(ins, acc), next_id, ven_map, ven_rev]
        } else {
            xa_be_x64_jit_rw_branch((if (op == 9) { 9 } else { 7 }), None, ext, jc, next_id, ven_map, ven_rev, acc)
        }
    } else if ((op == 5) || (op == 6)) {
        let ext = xa_be_x64_jit_ext_target(nth(2, ins), local_lbls);
        if ext.is_none() {
            vec![cons(ins, acc), next_id, ven_map, ven_rev]
        } else {
            xa_be_x64_jit_rw_branch(5, nth(1, ins), ext, jc, next_id, ven_map, ven_rev, acc)
        }
    } else if ((op == 15) || (op == 16)) {
        let ext = xa_be_x64_jit_ext_target(nth(2, ins), local_lbls);
        if ext.is_none() {
            vec![cons(ins, acc), next_id, ven_map, ven_rev]
        } else {
            let addr = xa_be_x64_jit_lookup_ext(ext, ext_tbl);
            let reg = nth(1, ins);
            if al_truthy(&(xa_be_x64_jit_rel32_safe_p(addr, jitvbase))) {
                vec![cons(ins, acc), next_id, ven_map, ven_rev]
            } else if (op == 15) {
                vec![cons(vec![4, reg, addr], acc), next_id, ven_map, ven_rev]
            } else {
                vec![cons(vec![2, reg, reg, 0], cons(vec![4, reg, addr], acc)), next_id, ven_map, ven_rev]
            }
        }
    } else if (op == 17) {
        let ext = xa_be_x64_jit_ext_target(nth(1, ins), local_lbls);
        if ext.is_none() {
            vec![cons(ins, acc), next_id, ven_map, ven_rev]
        } else {
            let addr = xa_be_x64_jit_lookup_ext(ext, ext_tbl);
            let reg = nth(2, ins);
            if al_truthy(&(xa_be_x64_jit_rel32_safe_p(addr, jitvbase))) {
                vec![cons(ins, acc), next_id, ven_map, ven_rev]
            } else if (reg == 11) {
                panic!("{}", "x86-64 JIT far mov-ripr from r11 unsupported");
            } else {
                vec![cons(vec![3, 11, 0, reg], cons(vec![4, 11, addr], acc)), next_id, ven_map, ven_rev]
            }
        }
    } else if (op == 180) {
        let ext = xa_be_x64_jit_ext_target(nth(2, ins), local_lbls);
        if ext.is_none() {
            vec![cons(ins, acc), next_id, ven_map, ven_rev]
        } else {
            let addr = xa_be_x64_jit_lookup_ext(ext, ext_tbl);
            let reg = nth(1, ins);
            if al_truthy(&(xa_be_x64_jit_rel32_safe_p(addr, jitvbase))) {
                vec![cons(ins, acc), next_id, ven_map, ven_rev]
            } else {
                vec![cons(vec![81, reg, 11, 0], cons(vec![4, 11, addr], acc)), next_id, ven_map, ven_rev]
            }
        }
    } else if (op == 47) {
        let ext = xa_be_x64_jit_ext_target(nth(1, ins), local_lbls);
        if ext.is_none() {
            vec![cons(ins, acc), next_id, ven_map, ven_rev]
        } else {
            vec![cons(vec![46, xa_be_x64_jit_lookup_ext(ext, ext_tbl)], acc), next_id, ven_map, ven_rev]
        }
    } else {
        vec![cons(ins, acc), next_id, ven_map, ven_rev]
    }
}

/// Rewrite normalized function IR, threading veneer state only for opcodes with possible external references.
pub fn xa_be_x64_jit_rw_loop(insts: Val, jc: Val, next_id: Val, ven_map: Val, ven_rev: Val, acc: Val) -> Val {
    if insts.is_none() {
        vec![reverse(acc), next_id, ven_map, ven_rev]
    } else {
        let ins = head(insts);
        match head(ins) {
            5 | 6 | 7 | 8 | 9 | 15 | 16 | 17 | 47 | 180 => {
                let r = xa_be_x64_jit_rw_ins(ins, jc, next_id, ven_map, ven_rev, acc);
                xa_be_x64_jit_rw_loop(tail(insts), jc, nth(1, r), nth(2, r), nth(3, r), nth(0, r))
            }
            _ => {
                xa_be_x64_jit_rw_loop(tail(insts), jc, next_id, ven_map, ven_rev, cons(ins, acc))
            }
        }
    }
}

/// Resolve external `quad-label` words in JIT data to absolute host addresses (all data references are absolute).
pub fn xa_be_x64_jit_rewrite_data(dforms: Val, local_lbls: Val, ext_tbl: Val, acc: Val) -> Val {
    if dforms.is_none() {
        reverse(acc)
    } else {
        let ins = head(dforms);
        let ext = (if (head(ins) == 47) { xa_be_x64_jit_ext_target(nth(1, ins), local_lbls) } else { None });
        xa_be_x64_jit_rewrite_data(tail(dforms), local_lbls, ext_tbl, cons((if ext.is_none() { ins } else { vec![46, xa_be_x64_jit_lookup_ext(ext, ext_tbl)] }), acc))
    }
}

/// Rewrite and stream each function IR into `sst` (per-function numeric label scopes), threading veneer state;
/// returns (sst next-id ven-map ven-rev).
pub fn xa_be_x64_jit_stream_irs(irs: Val, jc: Val, next_id: Val, ven_map: Val, ven_rev: Val, sst: Val) -> Val {
    if irs.is_none() {
        vec![sst, next_id, ven_map, ven_rev]
    } else {
        let rw = xa_be_x64_jit_rw_loop(head(irs), jc, next_id, ven_map, ven_rev, None);
        xa_be_x64_jit_stream_irs(tail(irs), jc, nth(1, rw), nth(2, rw), nth(3, rw), xa_stream_add_fn_ir(nth(0, rw), nth(2, jc), sst))
    }
}

/// Link user, init, and top-level IR plus data into a W^X JIT package at `jitvbase`: user functions precede
/// `xa_init_program` (the backtrace symbolization bound), top-level code and far veneers follow it. The host-symbol
/// table holds only the externals the unit references (per call, so nothing is shared or stale across threads or
/// units); it doubles as the assembler seed since no referenced external is a unit-local label.
pub fn xa_be_x64_emit_jit(u_irs: Val, init_ir: Val, top_irs: Val, udata: Val, symalist: Val, jitvbase: Val) -> Val {
    let u_n = xa_be_x64_jit_norm_irs(u_irs, None);
    let init_n = xa_norm_insts(init_ir);
    let top_n = xa_be_x64_jit_norm_irs(top_irs, None);
    let udata_n = xa_norm_insts(udata);
    let local_lbls = {
        let __th_1 = HashMap::new();
        let __th_2 = xa_be_x64_jit_collect_irs_lbls(u_n, __th_1);
        let __th_3 = xa_be_x64_jit_collect_lbls(init_n, __th_2);
        let __th_4 = xa_be_x64_jit_collect_irs_lbls(top_n, __th_3);
        xa_be_x64_jit_collect_lbls(udata_n, __th_4)
    };
    let need = {
        let __th_1 = HashMap::new();
        let __th_2 = xa_be_x64_jit_need_irs(u_n, local_lbls, __th_1);
        let __th_3 = xa_be_x64_jit_need_lbls(init_n, local_lbls, __th_2);
        let __th_4 = xa_be_x64_jit_need_irs(top_n, local_lbls, __th_3);
        xa_be_x64_jit_need_lbls(udata_n, local_lbls, __th_4)
    };
    let ext_tbl = if (need.len() == 0) {
        HashMap::new()
    } else {
        xa_be_x64_jit_ext_need(symalist, need, HashMap::new())
    };
    let jc = vec![local_lbls, ext_tbl, jitvbase];
    let sst0 = xa_stream_new(0, ext_tbl);
    let r1 = xa_be_x64_jit_stream_irs(u_n, jc, 0, HashMap::new(), None, sst0);
    let r2 = xa_be_x64_jit_stream_irs(vec![init_n], jc, nth(1, r1), nth(2, r1), nth(3, r1), nth(0, r1));
    let r3 = xa_be_x64_jit_stream_irs(top_n, jc, nth(1, r2), nth(2, r2), nth(3, r2), nth(0, r2));
    let ven_rev = nth(3, r3);
    let sst4 = if ven_rev.is_none() {
        nth(0, r3)
    } else {
        xa_stream_add_ir(reverse(ven_rev), jitvbase, nth(0, r3))
    };
    xa_stream_finish_jit(sst4, xa_be_x64_jit_rewrite_data(udata_n, local_lbls, ext_tbl, None), jitvbase)
}

/// Synthesize the JIT unit's `xa_init_program`: frame-sized gs:[504] stack check, sandbox fuel tick, counted frame,
/// symbol/bigint/quote init, the rt_w2s_jit_init_freeze hook (non-sandbox units: a multicore CLI unit's constants go
/// to the perm heap before any top-level form runs), then a call to the post-init top-level function (no standalone
/// const freeze or sandbox-worker skip: those belong to the host binary); returns (cmod . peepholed-ir).
pub fn xa_be_x64_jit_init_program_ir(cmod: Val, top_fn: Val, fn_lbl_map: Val) -> Val {
    let initregs = vec![3, 14, 15];
    let ctx0 = make_xa_fnctx("", "", None, None, 0, 0, None, None, None, None, None, initregs, 0, None);
    let qmod0 = xa_be_x64_cmod_reset_code(cmod);
    let rq = xa_init_quotes_loop(reverse(xa_cmod_xcmquos(qmod0)), ctx0, qmod0);
    let qmod1 = tail(rq);
    let quocode = reverse(xa_cmod_xcmcode(qmod1));
    let smod2 = xa_be_x64_cmod_reset_hot(qmod1);
    let objpfx = xa_cmod_xcmobjpfx(smod2);
    let nslots0 = al_wrap((3 + xa_fnctx_xfcmaxslot(head(rq))));
    let nslots = (if ((nslots0 & 1) == 0) { al_wrap((nslots0 + 1)) } else { nslots0 });
    let sb_p = xa_cmod_sandbox_p(smod2);
    let _sb_fchk = if (al_truthy(&(sb_p)) && (nslots > 4096)) {
        panic!("{}", "Sandbox frame size limit exceeded")
    } else {
        true
    };
    let sg_st = xa_be_x64_emit_stack_guard(
        al_wrap((8 * al_wrap((nslots + 4)))),
        vec![vec![vec![0, "xa_init_program"]], None, smod2]
    );
    let b0 = nth(0, sg_st);
    let smod3 = nth(2, sg_st);
    let b1 = if al_truthy(&(sb_p)) {
        xa_asm(b0, mov_rgs(11, 328), sub_ri(11, 1), mov_gsr(328, 11), jcc("l", "rt_sandbox_fuel_err"))
    } else {
        b0
    };
    let b2 = xa_rt_pro_with(nslots, 0, b1);
    let b3 = xa_init_syms_buf(reverse(xa_cmod_xcmsymord(smod3)), objpfx, b2);
    let b4 = xa_init_bigs_buf(reverse(xa_cmod_xcmbigord(smod3)), objpfx, b3);
    let b5 = xa_rev_prepend(quocode, b4);
    let b5f = (if al_truthy(&(sb_p)) { b5 } else { xa_asm(b5, call("rt_w2s_jit_init_freeze")) });
    let b6 = if xa_cmod_xcmtops(smod3).is_none() {
        b5f
    } else {
        xa_asm(b5f, call(xa_be_x64_fn_lbl(top_fn, fn_lbl_map)))
    };
    let b7 = xa_rt_epi_onto(b6);
    cons(smod3, xa_peephole_for_mod(reverse(b7), smod3))
}

/// Compile AIR-L functions to peepholed x86-64 IR lists one after another (`o2-peep-p`: the AOT O2 peephole used for
/// non-sandbox user code, else the module peephole), threading cmod intern tables; returns (irs . cmod).
pub fn xa_be_x64_jit_compile_irs_seq(funcs: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, fast_ra_p: Val, check_p: Val, o2_peep_p: Val, target: Val, nogc_fns: Val, nhr_ctx: Val, acc: Val) -> Val {
    if funcs.is_none() {
        cons(reverse(acc), cmod)
    } else {
        let res = xa_be_x64_compile_fn_with_facts_nhr(head(funcs), fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target, None, nogc_fns, nhr_ctx);
        if al_truthy(&(xa_air_err_p(res))) {
            panic!("{}", tail(res));
        } else {
            let payload = tail(res);
            let cmod1 = xa_be_x64_cmod_reset_hot(nth(1, payload));
            let ir = nth(0, payload);
            let opt = (if al_truthy(&(o2_peep_p)) { xa_peephole_o2(ir) } else { xa_peephole_for_mod(ir, cmod1) });
            xa_be_x64_jit_compile_irs_seq(tail(funcs), fn_lbl_map, data_map, cmod1, fast_ra_p, check_p, o2_peep_p, target, nogc_fns, nhr_ctx, cons(opt, acc))
        }
    }
}

/// Label-id span reserved for each parallel JIT codegen chunk (chunk k counts up from `id0 + (k+1) * span`), so worker
/// labels never collide; a chunk that would outgrow it fails closed in `xa-be-x64-jit-par-merge`.
pub fn xa_be_x64_jit_par_span() -> Val {
    10000000
}

/// Worker cmod for one chunk: the fork-time module (its intern maps resolve what earlier code interned) with empty code,
/// cold code, intern order lists, quotes and data, and the chunk's private label-id base.
pub fn xa_be_x64_jit_par_cmod(mod_: Val, base_id: Val) -> Val {
    let v = tail(tail(tail(mod_)));
    cons(
        None,
        cons(
            None,
            cons(
                base_id,
                map_put(map_put(map_put(map_put(map_put(v, 7, None), 9, None), 11, None), 12, None), 13, None)
            )
        )
    )
}

/// `pmap-vec` worker: compile one contiguous chunk of functions in order, exactly as the sequential loop would from the
/// fork-time module; returns #(irs symord strord bigord quos data cold base-id final-id), the lists holding only
/// what the chunk added (newest first).
pub fn xa_be_x64_jit_par_chunk(task: Val) -> Val {
    let r = xa_be_x64_jit_compile_irs_seq(al_at(task, 1), al_at(task, 3), al_at(task, 4), al_at(task, 2), al_at(task, 5), al_at(task, 6), al_at(task, 7), xa_air_ra_target_x64(), al_at(task, 8), al_at(task, 9), None);
    let cm = tail(r);
    vec![
        head(r),
        xa_cmod_xcmsymord(cm),
        xa_cmod_xcmstrord(cm),
        xa_cmod_xcmbigord(cm),
        xa_cmod_xcmquos(cm),
        xa_cmod_xcmdata(cm),
        xa_cmod_xcmcold(cm),
        al_at(task, 0),
        xa_cmod_xcmid(cm)
    ]
}

/// Build the contiguous, order-preserving chunk tasks from the chunk lists of `xa-be-x64-jit-par-split`.
pub fn xa_be_x64_jit_par_tasks(chunks: Val, k: Val, id0: Val, cmod: Val, fn_lbl_map: Val, data_map: Val, fast_ra_p: Val, check_p: Val, o2_peep_p: Val, nogc_fns: Val, nhr_ctx: Val, acc: Val) -> Val {
    if chunks.is_none() {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let base = al_wrap((id0 + al_wrap((al_wrap((k + 1)) * xa_be_x64_jit_par_span()))));
        xa_be_x64_jit_par_tasks(tail(chunks), al_wrap((k + 1)), id0, cmod, fn_lbl_map, data_map, fast_ra_p, check_p, o2_peep_p, nogc_fns, nhr_ctx, cons(
            vec![
                base,
                head(chunks),
                xa_be_x64_jit_par_cmod(cmod, base),
                fn_lbl_map,
                data_map,
                fast_ra_p,
                check_p,
                o2_peep_p,
                nogc_fns,
                nhr_ctx
            ],
            acc
        ))
    }
}

/// Codegen cost proxy of one AIR-L function: its instruction count plus one per block.
pub fn xa_be_x64_jit_fn_weight_loop(blks: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        xa_be_x64_jit_fn_weight_loop(blks, al_wrap((i + 1)), n, al_wrap((acc + al_wrap((1 + xa_air_v_ninsts(xa_air_blk_insts(xa_air_v_blk_at(blks, i))))))))
    }
}

/// Weights of `funcs` in order.
pub fn xa_be_x64_jit_fn_weights(funcs: Val, acc: Val) -> Val {
    if funcs.is_none() {
        reverse(acc)
    } else {
        let blks = xa_air_fn_blocks(head(funcs));
        xa_be_x64_jit_fn_weights(tail(funcs), cons(xa_be_x64_jit_fn_weight_loop(blks, 0, xa_air_v_nblks(blks), 0), acc))
    }
}

/// Index of the first chunk boundary `j*wt/k` (j <= k) that cumulative weight `c` has not reached.
pub fn xa_be_x64_jit_par_next_j(c: Val, k: Val, wt: Val, j: Val) -> Val {
    if ((j < k) && (al_wrap((c * k)) >= al_wrap((j * wt)))) {
        xa_be_x64_jit_par_next_j(c, k, wt, al_wrap((j + 1)))
    } else {
        j
    }
}

/// Cut `funcs` (weights `ws`, total `wt`) into at most `k` contiguous non-empty chunks of about `wt/k` weight each,
/// closing a chunk once the running weight `c` passes the next boundary; deterministic in the input alone.
pub fn xa_be_x64_jit_par_split(funcs: Val, ws: Val, k: Val, wt: Val, c: Val, j: Val, cur: Val, acc: Val) -> Val {
    if funcs.is_none() {
        reverse((if cur.is_none() { acc } else { cons(reverse(cur), acc) }))
    } else {
        let c1 = al_wrap((c + head(ws)));
        let cur1 = cons(head(funcs), cur);
        if ((j < k) && (al_wrap((c1 * k)) >= al_wrap((j * wt)))) {
            xa_be_x64_jit_par_split(tail(funcs), tail(ws), k, wt, c1, xa_be_x64_jit_par_next_j(c1, k, wt, j), None, cons(reverse(cur1), acc))
        } else {
            xa_be_x64_jit_par_split(tail(funcs), tail(ws), k, wt, c1, j, cur1, acc)
        }
    }
}

/// Sum of a weight list.
pub fn xa_be_x64_jit_sum(ws: Val, acc: Val) -> Val {
    if ws.is_none() {
        acc
    } else {
        xa_be_x64_jit_sum(tail(ws), al_wrap((acc + head(ws))))
    }
}

/// Fold one chunk's new intern entries (`fwd`, oldest first) into the module table `tbl` and order list `mord`: a key
/// that an earlier chunk already interned keeps the module's id, and the chunk's label (`pfx` + id) for it is mapped to
/// the module label in `ren`, exactly the dedup a sequential compile performs; returns (tbl mord ren).
pub fn xa_be_x64_jit_par_merge_ord(fwd: Val, pfx: Val, mod_: Val, tbl: Val, mord: Val, ren: Val) -> Val {
    if fwd.is_none() {
        vec![tbl, mord, ren]
    } else {
        let it = head(fwd);
        let hit = xa_sb_get_val(tail(it), tbl);
        if hit.is_none() {
            xa_be_x64_jit_par_merge_ord(tail(fwd), pfx, mod_, xa_sb_put(tail(it), head(it), tbl), cons(it, mord), ren)
        } else {
            xa_be_x64_jit_par_merge_ord(tail(fwd), pfx, mod_, tbl, mord, map_put(ren, xa_obj_sym(pfx, head(it), mod_), xa_obj_sym(pfx, hit, mod_)))
        }
    }
}

/// The renamed label operand of one IR instruction (label-bearing opcodes as in `xa-be-x64-jit-need-lbls`, symbolic or
/// numeric), or nil when it carries no label from `ren`.
pub fn xa_be_x64_jit_par_ren_lbl(ins: Val, ren: Val) -> Val {
    let op = (if numberp(head(ins)) { head(ins) } else { xa_op_id(head(ins)) });
    match op {
        7 | 8 | 9 | 17 | 47 => {
            ren.get(nth(1, ins))
        }
        5 | 6 | 15 | 16 => {
            ren.get(nth(2, ins))
        }
        _ => {
            None
        }
    }
}

/// True when some instruction of `insts` references a label renamed in `ren`.
pub fn xa_be_x64_jit_par_ren_hit_p(insts: Val, ren: Val) -> Val {
    if insts.is_none() {
        None
    } else if (xa_be_x64_jit_par_ren_lbl(head(insts), ren)).is_none() {
        xa_be_x64_jit_par_ren_hit_p(tail(insts), ren)
    } else {
        true
    }
}

/// Rewrite the label operands of `insts` through `ren` (renamed instructions come out in numeric-opcode form).
pub fn xa_be_x64_jit_par_ren_insts(insts: Val, ren: Val, acc: Val) -> Val {
    if insts.is_none() {
        reverse(acc)
    } else {
        let ins = head(insts);
        let nl = xa_be_x64_jit_par_ren_lbl(ins, ren);
        let op = (if numberp(head(ins)) { head(ins) } else { xa_op_id(head(ins)) });
        xa_be_x64_jit_par_ren_insts(tail(insts), ren, cons(
            (if nl.is_none() { ins } else { (if al_truthy(&({
                match op {
                    7 | 8 | 9 | 17 | 47 => {
                        true
                    }
                    _ => {
                        None
                    }
                }
            })) { cons(op, cons(nl, tail(tail(ins)))) } else { cons(op, cons(nth(1, ins), cons(nl, tail(tail(tail(ins)))))) }) }),
            acc
        ))
    }
}

/// Apply `ren` to each function IR of a chunk, copying only the IRs that reference a renamed label.
pub fn xa_be_x64_jit_par_ren_irs(irs: Val, ren: Val, acc: Val) -> Val {
    if irs.is_none() {
        reverse(acc)
    } else {
        xa_be_x64_jit_par_ren_irs(tail(irs), ren, cons(
            if al_truthy(&(xa_be_x64_jit_par_ren_hit_p(head(irs), ren))) {
                xa_be_x64_jit_par_ren_insts(head(irs), ren, None)
            } else {
                head(irs)
            },
            acc
        ))
    }
}

/// Merge chunk results in chunk order into the fork-time module `mod`: intern entries are deduplicated and renamed as
/// above, quotes, data and cold code are prepended chunk by chunk, so the module and every IR match what the
/// sequential loop produces up to label names; returns (irs . cmod) with the id counter past every chunk's span.
pub fn xa_be_x64_jit_par_merge(res_vec: Val, idx: Val, mod_: Val, syms: Val, symord: Val, strs: Val, strord: Val, bigs: Val, bigord: Val, quos: Val, data: Val, cold: Val, irs_rev: Val) -> Val {
    if (idx >= res_vec.len()) {
        let v = tail(tail(tail(mod_)));
        cons(
            reverse(irs_rev),
            cons(
                None,
                cons(
                    cold,
                    cons(
                        al_wrap((xa_cmod_xcmid(mod_) + al_wrap((al_wrap((idx + 1)) * xa_be_x64_jit_par_span())))),
                        map_put(map_put(map_put(map_put(map_put(map_put(map_put(map_put(v, 6, syms), 7, symord), 8, strs), 9, strord), 10, bigs), 11, bigord), 12, quos), 13, data)
                    )
                )
            )
        )
    } else {
        let res = al_at(res_vec, idx);
        if (al_at(res, 8) >= al_wrap((al_at(res, 7) + xa_be_x64_jit_par_span()))) {
            panic!("{}", "x86-64 JIT parallel codegen: chunk label-id span exhausted");
        } else {
            let ms = xa_be_x64_jit_par_merge_ord(reverse(al_at(res, 1)), "xsym_", mod_, syms, symord, HashMap::new());
            let mt = xa_be_x64_jit_par_merge_ord(reverse(al_at(res, 2)), "xstr_", mod_, strs, strord, nth(2, ms));
            let mb = xa_be_x64_jit_par_merge_ord(reverse(al_at(res, 3)), "xbig_", mod_, bigs, bigord, nth(2, mt));
            let ren = nth(2, mb);
            let dup_p = (ren.len() > 0);
            let cirs = if al_truthy(&(dup_p)) {
                xa_be_x64_jit_par_ren_irs(al_at(res, 0), ren, None)
            } else {
                al_at(res, 0)
            };
            let cdata = if al_truthy(&(dup_p)) {
                xa_be_x64_jit_par_ren_insts(al_at(res, 5), ren, None)
            } else {
                al_at(res, 5)
            };
            xa_be_x64_jit_par_merge(res_vec, al_wrap((idx + 1)), mod_, nth(0, ms), nth(1, ms), nth(0, mt), nth(1, mt), nth(0, mb), nth(1, mb), xa_append_fast(al_at(res, 4), quos), xa_append_fast(cdata, data), xa_append_fast(al_at(res, 6), cold), xa_rev_prepend(cirs, irs_rev))
        }
    }
}

/// Compile `n` (>= the parallel threshold) non-sandbox functions as up to `k` weight-balanced contiguous chunks over
/// `pmap-vec` (the pool claims chunks dynamically; the runtime runs them inline inside an `xa-jit-call`, a sandbox or a
/// non-main thread), then merge them deterministically. Quoted data labels are registered on the parent module first,
/// so chunks never build a second quote object for a label another chunk also references.
pub fn xa_be_x64_jit_par_compile_irs(funcs: Val, n: Val, fn_lbl_map: Val, data_map: Val, cmod0: Val, fast_ra_p: Val, check_p: Val, o2_peep_p: Val) -> Val {
    let cmod = xa_cmod_prereg_quote_dm(data_map, cmod0);
    let ws = xa_be_x64_jit_fn_weights(funcs, None);
    let k = xa_be_x64_jit_par_nchunks(n);
    let chunks = xa_be_x64_jit_par_split(funcs, ws, k, xa_be_x64_jit_sum(ws, 0), 0, 1, None, None);
    let tasks = xa_be_x64_jit_par_tasks(chunks, 0, xa_cmod_xcmid(cmod), cmod, fn_lbl_map, data_map, fast_ra_p, check_p, o2_peep_p, xa_be_x64_compute_nogc_fns(funcs), xa_be_x64_mk_nhr_ctx(funcs, xa_air_ra_target_x64()), None);
    let res_vec = pmap_vec(xa_be_x64_jit_par_chunk, tasks);
    xa_be_x64_jit_par_merge(res_vec, 0, cmod, xa_cmod_xcmsyms(cmod), xa_cmod_xcmsymord(cmod), xa_cmod_xcmstrs(cmod), xa_cmod_xcmstrord(cmod), xa_cmod_xcmbigs(cmod), xa_cmod_xcmbigord(cmod), xa_cmod_xcmquos(cmod), xa_cmod_xcmdata(cmod), xa_cmod_xcmcold(cmod), None)
}

/// Chunk count for `n` functions: about three functions per chunk, between 8 and 24, so the 8-thread pool can balance.
pub fn xa_be_x64_jit_par_nchunks(n: Val) -> Val {
    let k = al_wrap(al_div(n, 3));
    if (k < 8) {
        8
    } else if (k > 24) {
        24
    } else {
        k
    }
}

/// Compile AIR-L functions to peepholed x86-64 IR lists, returning (irs . cmod). From 24 functions, non-sandbox units
/// fan out over parallel chunk workers whose deterministic merge yields the sequential loop's IRs and module tables up
/// to label names (so the linked package bytes are identical); sandbox units and smaller lists stay sequential.
pub fn xa_be_x64_jit_compile_irs(funcs: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, fast_ra_p: Val, check_p: Val, o2_peep_p: Val, target: Val, acc: Val) -> Val {
    let n = (if (acc.is_none() && xa_cmod_sandbox_p(cmod).is_none()) { xa_list_len(funcs) } else { 0 });
    if (n >= 24) {
        xa_be_x64_jit_par_compile_irs(funcs, n, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, o2_peep_p)
    } else {
        xa_be_x64_jit_compile_irs_seq(funcs, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, o2_peep_p, target, xa_be_x64_compute_nogc_fns(funcs), xa_be_x64_mk_nhr_ctx(funcs, target), acc)
    }
}

/// Lower a prepared cmod through AIR (full H/L optimization, or verify-only with fast RA and post-RA checks for
/// sandboxes) to x86-64 and link a W^X JIT package; the top-level function and its lifted lambdas are split past
/// `xa_init_program` exactly like the AOT layout so top-level quotes and backtraces behave identically.
pub fn xa_be_x64_compile_jit_from_cmod(cmod0: Val, symalist: Val, jitvbase: Val) -> Val {
    let top_fn = xa_air_pick_top_fn(xa_cmod_xcmfuns(cmod0), 0);
    let fn_lbl_map0 = xa_air_build_fn_lbl_map(cmod0, top_fn);
    let lr = xa_air_l_lower_mod_cmod_opts(cmod0, top_fn, vec!["jit", true, None]);
    let hmod = (if al_truthy(&(xa_air_err_p(lr))) { panic!("{}", tail(lr)) } else { tail(lr) });
    let data_map = xa_air_build_data_map_loop(xa_air_mod_data(hmod), HashMap::new());
    let sb = (!xa_cmod_sandbox_p(cmod0).is_none());
    let lmod = if al_truthy(&(sb)) {
        xa_air_opt_verify_hmod(true, hmod)
    } else {
        xa_air_opt_compile_hmod(None, hmod)
    };
    let lfuncs = xa_air_mod_funcs(lmod);
    let fn_lbl_map = xa_air_reg_lifted_lams_loop(lfuncs, fn_lbl_map0, 0);
    let cmod0b = xa_air_emit_lam_clos(lfuncs, fn_lbl_map, top_fn, cmod0);
    let target = xa_air_ra_target_x64();
    let f_sp = xa_air_split_top_fn(lfuncs, top_fn, xa_cmod_xcmfuns(cmod0b), None, None);
    let upr = xa_be_x64_jit_compile_irs(head(f_sp), fn_lbl_map, data_map, cmod0b, sb, sb, (!al_truthy(&(sb))), target, None);
    let tpr = xa_be_x64_jit_compile_irs(tail(f_sp), fn_lbl_map, data_map, tail(upr), sb, sb, None, target, None);
    let ipr = xa_be_x64_jit_init_program_ir(tail(tpr), top_fn, fn_lbl_map);
    xa_be_x64_emit_jit(head(upr), tail(ipr), head(tpr), xa_build_user_data(head(ipr)), symalist, jitvbase)
}

/// Run the x86-64 JIT front end over raw Alien forms on the whole program (user macros, std prelude, scan, &rest
/// lowering, export uniqueness, function caps, uniqueness, shake, fixparams and type inference), so every checked
/// error is raised before any codegen; returns `(cmod . uforms)` with the user-macro-expanded forms.
// !caps: (!jit !io !try)
pub fn xa_be_x64_jit_frontend(forms: Val) -> Val {
    let upm = xa_expand_user_macros_pm(forms, None, None);
    let uforms = head(upm);
    let mforms = xa_mod_localize_gen_privs(
        xa_prep_forms_with(
            uforms,
            al_or(xa_forms_use_std_p(vec![uforms]), || xa_air_rest_apply_plp_p(uforms))
        ),
        tail(upm)
    );
    let no_tc = xa_cli_no_typecheck_p();
    let strict_tc = xa_cli_strict_types_p();
    let mod0a = xa_cmod_new();
    let mod0 = if (al_truthy(&(no_tc)) || al_truthy(&(strict_tc))) {
        xa_cmod_set_o2(mod0a, vec![None, None, None, xa_cflags_with_tc(None, no_tc, strict_tc)])
    } else {
        mod0a
    };
    let mod1r = xa_scan_top_loop_pre(mforms, mod0);
    let _ffi = xa_ffi_validate_mod(mod1r);
    let mod1 = xa_rstl_lower_cmod(mod1r);
    let mod1s = xa_shake_mod(xa_check_unique_mod(xa_check_fn_caps_mod(xa_check_jit_export_uniq(mod1), None)), None);
    let mod1f = xa_infer_fixparams(mod1s);
    let mod1ty = xa_infer_types_mod(mod1f);
    cons(mod1ty, uforms)
}

/// Compile raw Alien forms (user macros, std prelude, scan, shake, fixparam and type inference) into an x86-64
/// AIR W^X JIT package linked against the host runtime symbols in `symalist`.
// !caps: (!jit !io !try)
pub fn xa_be_x64_compile_jit(forms: Val, symalist: Val, jitvbase: Val) -> Val {
    xa_be_x64_compile_jit_from_cmod(head(xa_be_x64_jit_frontend(forms)), symalist, jitvbase)
}

/// Hardened sandbox front end (AST shape/cost budget, purity, no defmacro, no std redefinition, static caps) that
/// compiles untrusted forms into a fuel-ticked x86-64 AIR W^X JIT package. Macros expand once, under the node
/// budget, and the scan takes that output as is: a second expansion would rerun trait Pass A over its own
/// `__xat_` helpers and reject them. The defmacro expander's scratch unit compiles only the functions its walker and
/// user macros reach (`xa-umac-scratch-shake`), and when its helpers shadow builtins its generated code calls them by
/// their `__xa_b_` aliases (`xa-umac-shield-forms`).
// !caps: !io
pub fn xa_be_x64_compile_jit_sandbox(forms0: Val, symalist: Val, jitvbase: Val, caps: Val) -> Val {
    let forms = xa_norm_vec_lits(forms0);
    let mscratch = xa_macro_scratch_caps_p(caps);
    let _dchk = (if al_truthy(&(mscratch)) { true } else { xa_sbx_check_depth(forms) });
    let _chk = xa_check_no_internal_ops(forms);
    let _pchk = xa_check_pure_syntax(forms);
    let _sbok = (if al_truthy(&(mscratch)) { true } else { xa_sb_validate_ast(forms) });
    let _nchk = xa_mod_chk_nested_modimp(forms);
    let mforms = (if al_truthy(&(xa_mod_has_forms_p(forms))) { xa_expand_modules(forms) } else { forms });
    let _nomac = if al_truthy(&(xa_umac_has_defmacro_p(mforms))) {
        panic!("{}", "defmacro is not supported inside xa-jit-sandbox; pre-expand macros first")
    } else {
        true
    };
    let expanded = xa_expand_macros_lim(mforms, (if al_truthy(&(mscratch)) { 0 } else { 20000 }));
    let _dchk2 = (if al_truthy(&(mscratch)) { true } else { xa_sbx_check_depth(expanded) });
    let _nstd = xa_sb_check_no_std_redef(expanded);
    let snames = xa_prep_shadow_names(expanded, None);
    let uforms = if (al_truthy(&(mscratch)) && (!snames.is_none())) {
        xa_umac_shield_forms(expanded, snames)
    } else {
        expanded
    };
    let stdforms = xa_prep_std_forms_sn(snames);
    let pforms = xa_append_fast(stdforms, uforms);
    let cspec = xa_sandbox_caps_spec(caps);
    let cf = xa_cflags_with_tc(
        vec![None, cspec, true],
        xa_cli_no_typecheck_direct_p(),
        xa_cli_strict_types_direct_p()
    );
    let mod0a = xa_cmod_new();
    let mod0 = xa_be_x64_cmod_set_pure_o2(mod0a, vec![None, None, None, cf]);
    let mod1 = xa_rstl_lower_cmod(xa_scan_top_loop_pre(pforms, mod0));
    let mod1u = xa_check_unique_mod(xa_check_fn_caps_mod(xa_check_jit_export_uniq(mod1), true));
    let mod1s = if al_truthy(&(mscratch)) {
        xa_umac_scratch_shake(mod1u, uforms, stdforms)
    } else {
        xa_shake_mod(mod1u, None)
    };
    let mod1c = xa_check_caps_mod(xa_check_fn_caps_mod(mod1s, true));
    let mod1f = xa_infer_fixparams(mod1c);
    let mod1ty = xa_infer_types_mod(mod1f);
    xa_be_x64_compile_jit_from_cmod(mod1ty, symalist, jitvbase)
}

/// Strictly audited x86-64 pure XMM-to-memory store opcodes (`movsd`/`movupd`/`movss [base+disp], xmm`)
/// proven against `xa-enc-pfx-xmem-raw` to never write any GPR (`r11`, `b`, `i`) or alter control flow.
// local
fn xa_be_x64_lea11_safe_op_p(op: Val) -> Val {
    match op {
        96 | 98 | 115 => {
            true
        }
        _ => {
            None
        }
    }
}

/// Eliminate back-to-back identical `(148 11 b i sc d)` (`lea r11, [b + i*2^sc + d]`) across non-GPR stores/FP ops.
// local
fn xa_be_x64_dedup_lea11_loop(xs: Val, cur: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        let op = head(ins);
        if ((op == 148) &&
            (xa_list_len(ins) >= 4) &&
            (nth(1, ins) == 11) &&
            (!(nth(2, ins) == 11)) &&
            (!(nth(3, ins) == 11))) {
            if (ins == cur) {
                xa_be_x64_dedup_lea11_loop(tail(xs), cur, acc)
            } else {
                xa_be_x64_dedup_lea11_loop(tail(xs), ins, cons(ins, acc))
            }
        } else if ((!cur.is_none()) && al_truthy(&(xa_be_x64_lea11_safe_op_p(op)))) {
            xa_be_x64_dedup_lea11_loop(tail(xs), cur, cons(ins, acc))
        } else {
            xa_be_x64_dedup_lea11_loop(tail(xs), None, cons(ins, acc))
        }
    }
}

/// Drop redundant duplicate `lea r11, [base + idx*sc + disp]` instructions emitted across consecutive scalar FP stores.
pub fn xa_be_x64_dedup_lea_r11(ir: Val) -> Val {
    if pairp(ir) {
        xa_be_x64_dedup_lea11_loop(ir, None, None)
    } else {
        ir
    }
}

/// Build a map from each local label `(0 lbl)` to its instruction-list tail in `xs`.
// local
fn xa_be_x64_lbl_tail_map(xs: Val, m: Val) -> Val {
    if xs.is_none() {
        m
    } else {
        let ins = head(xs);
        xa_be_x64_lbl_tail_map(tail(xs), (if (head(ins) == 0) { map_put(m, nth(1, ins), tail(xs)) } else { m }))
    }
}

/// Walk worklist `wl` of acyclic instruction tails confirming `r11` (bit 11 = 2048) is killed before any read on every path.
/// Uses `'done` for cleanly terminated paths; falling off end-of-IR (`(null cur)`) fails closed (`nil`).
// local
fn xa_be_x64_r11_dead_wl(cur: Val, wl: Val, lbl_m: Val, defs: Val, seen: Val, budget: i64) -> Val {
    if (budget <= 0) {
        None
    } else if al_eq(cur, sym("done")) {
        if wl.is_none() {
            true
        } else {
            xa_be_x64_r11_dead_wl(head(wl), tail(wl), lbl_m, defs, seen, al_wrap((budget - 1)))
        }
    } else if cur.is_none() {
        None
    } else {
        let ins = head(cur);
        let op = head(ins);
        let b1 = al_wrap((budget - 1));
        if (op == 0) {
            let lbl = nth(1, ins);
            if seen.contains_key(lbl) {
                xa_be_x64_r11_dead_wl(sym("done"), wl, lbl_m, defs, seen, b1)
            } else {
                xa_be_x64_r11_dead_wl(tail(cur), wl, lbl_m, defs, map_put(seen, lbl, true), b1)
            }
        } else if (op == 21) {
            xa_be_x64_r11_dead_wl(sym("done"), wl, lbl_m, defs, seen, b1)
        } else if ((op == 7) || (op == 8)) {
            let tgt = nth(1, ins);
            if lbl_m.contains_key(tgt) {
                if seen.contains_key(tgt) {
                    xa_be_x64_r11_dead_wl(sym("done"), wl, lbl_m, defs, seen, b1)
                } else {
                    xa_be_x64_r11_dead_wl(lbl_m.get(tgt), wl, lbl_m, defs, map_put(seen, tgt, true), b1)
                }
            } else if al_truthy(&(xa_be_x64_r11_ext_clobber_p(tgt, defs))) {
                xa_be_x64_r11_dead_wl(sym("done"), wl, lbl_m, defs, seen, b1)
            } else {
                None
            }
        } else if ((op == 5) || (op == 6)) {
            let tgt = nth(2, ins);
            if lbl_m.contains_key(tgt) {
                let wl1 = (if seen.contains_key(tgt) { wl } else { cons(lbl_m.get(tgt), wl) });
                let s1 = (if seen.contains_key(tgt) { seen } else { map_put(seen, tgt, true) });
                xa_be_x64_r11_dead_wl(tail(cur), wl1, lbl_m, defs, s1, b1)
            } else if al_truthy(&(xa_be_x64_r11_ext_clobber_p(tgt, defs))) {
                xa_be_x64_r11_dead_wl(tail(cur), wl, lbl_m, defs, seen, b1)
            } else {
                None
            }
        } else if (op == 9) {
            if al_truthy(&(xa_be_x64_r11_ext_clobber_p(nth(1, ins), defs))) {
                xa_be_x64_r11_dead_wl(sym("done"), wl, lbl_m, defs, seen, b1)
            } else {
                None
            }
        } else if ((op == 78) || (op == 139)) {
            if (nth(2, ins) == 11) {
                None
            } else {
                xa_be_x64_r11_dead_wl(tail(cur), wl, lbl_m, defs, seen, b1)
            }
        } else {
            let u = xa_be_x64_lv_step(ins, 0, None, None, None, 61759);
            let a = xa_be_x64_lv_step(ins, 131071, None, None, None, 61759);
            if (!((u & 2048) == 0)) {
                None
            } else if ((a & 2048) == 0) {
                xa_be_x64_r11_dead_wl(sym("done"), wl, lbl_m, defs, seen, b1)
            } else {
                xa_be_x64_r11_dead_wl(tail(cur), wl, lbl_m, defs, seen, b1)
            }
        }
    }
}

/// True when `r11` is provably dead on every path forward from `xs` in acyclic function IR `ir` (fails closed).
pub fn xa_be_x64_r11_dead_cfg_p(xs: Val, lbl_m: Val, defs: Val) -> Val {
    xa_be_x64_r11_dead_wl(xs, None, lbl_m, defs, HashMap::new(), 96)
}

/// Build local label-to-tail lookup map for `xa-be-x64-r11-dead-cfg-p`.
pub fn xa_be_x64_tc_ovf_lbl_tails(ir: Val) -> Val {
    xa_be_x64_lbl_tail_map(ir, HashMap::new())
}

/// Reorder `emit-ord` so any hot tiny (<= 5 insts, 0-param, pred-cnt <= 2, non-cold) loop-latch target `F` of a
/// hot `br` block `b` (or a 2-hop chain `b -> g -> F` where `g` is a 1-inst pure guard) falls straight through after `b`.
// local
fn xa_be_x64_r3_latch_insts_ok(iv: Vec<Val>, i: i64, n: i64) -> Val {
    if (i >= n) {
        true
    } else {
        let op = (xa_air_inst_op(al_vec_ref(iv, i))).to_string();
        if ((op == "l.add") ||
            (op == "l.sub") ||
            (op == "l.loadx") ||
            (op == "l.storex") ||
            (op == "l.trunc") ||
            (op == "l.sext") ||
            (op == "l.zext") ||
            (op == "l.shl") ||
            (op == "l.fix.word")) {
            xa_be_x64_r3_latch_insts_ok(iv, al_wrap((i + 1)), n)
        } else {
            None
        }
    }
}

// local
fn xa_be_x64_r3_tiny_latch_p(blk: Val, blks: Val, blkidx: Val) -> Val {
    let tm = xa_air_blk_term(blk);
    let at = xa_air_blk_attrs(blk);
    let iv = xa_air_blk_insts(blk);
    if xa_air_blk_params(blk).is_none() {
        if (iv.len() <= 5) {
            if al_truthy(&(xa_be_x64_r3_latch_insts_ok(iv, 0, iv.len()))) {
                if (!(al_truthy(&(xa_air_v_has_attr_p(at, "cold"))))) {
                    if (!(al_truthy(&(xa_air_v_has_attr_p(at, "handler"))))) {
                        if (!(al_truthy(&(xa_air_v_has_attr_p(at, "loop-header"))))) {
                            if (!tm.is_none()) {
                                if (xa_air_term_op(tm).to_string() == "jump") {
                                    {
                                        let as_ = xa_air_term_args(tm);
                                        let tid = if (pairp(as_) && al_eq(xa_air_v_op_tag(head(as_)), sym("blk-ref"))) {
                                            blkidx.get(xa_air_v_op_arg1(head(as_)).to_string())
                                        } else {
                                            None
                                        };
                                        if (!tid.is_none()) {
                                            xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blks, tid)), "loop-header")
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
fn xa_be_x64_r4_guard_cmp_p(op: String) -> Val {
    (
        (op == "l.ule") ||
        (
            (op == "l.ult") ||
            (
                (op == "l.uge") ||
                (
                    (op == "l.ugt") ||
                    (
                        (op == "l.le") ||
                        ((op == "l.lt") || ((op == "l.ge") || ((op == "l.gt") || ((op == "l.eq") || (op == "l.ne")))))
                    )
                )
            )
        )
    )
}

/// If non-cold 0-param single-pred block `gid` holds <= 1 pure cmp inst ending in `br` to a tiny latch `L`, return `L` else nil.
// local
fn xa_be_x64_r4_fast_guard_latch(gid: i64, b: i64, blks: Val, blkidx: Val, pred_cnt: Val) -> Val {
    if ((gid <= 0) || (gid == b) || (!(pred_cnt.get(gid) == 1))) {
        None
    } else {
        let gblk = al_vec_ref(blks, gid);
        let gt = xa_air_blk_term(gblk);
        let gat = xa_air_blk_attrs(gblk);
        let giv = xa_air_blk_insts(gblk);
        if (pairp(xa_air_blk_params(gblk)) ||
            (giv.len() > 1) ||
            ((giv.len() == 1) &&
                (!al_truthy(&(xa_be_x64_r4_guard_cmp_p(xa_air_inst_op(giv[0]).to_string()))))) ||
            al_truthy(&(xa_air_v_has_attr_p(gat, "cold"))) ||
            al_truthy(&(xa_air_v_has_attr_p(gat, "handler"))) ||
            al_truthy(&(xa_air_v_has_attr_p(gat, "loop-header"))) ||
            gt.is_none() ||
            (!(xa_air_term_op(gt).to_string() == "br"))) {
            None
        } else {
            let tas = xa_air_term_args(gt);
            let t2 = if ((xa_list_len(tas) >= 3) && al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref"))) {
                blkidx.get((xa_air_v_op_arg1(nth(1, tas))).to_string())
            } else {
                None
            };
            let f2 = if ((xa_list_len(tas) >= 3) && al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref"))) {
                blkidx.get((xa_air_v_op_arg1(nth(2, tas))).to_string())
            } else {
                None
            };
            let t2_ok = if (!t2.is_none()) {
                if (t2 > 0) {
                    if (!(t2 == b)) {
                        if (!(t2 == gid)) {
                            if al_truthy(&({
                                    let pc = pred_cnt.get(t2);
                                    ((!pc.is_none()) && (pc <= 2))
                                })) {
                                xa_be_x64_r3_tiny_latch_p(al_vec_ref(blks, t2), blks, blkidx)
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
            let f2_ok = if (!f2.is_none()) {
                if (f2 > 0) {
                    if (!(f2 == b)) {
                        if (!(f2 == gid)) {
                            if al_truthy(&({
                                    let pc = pred_cnt.get(f2);
                                    ((!pc.is_none()) && (pc <= 2))
                                })) {
                                xa_be_x64_r3_tiny_latch_p(al_vec_ref(blks, f2), blks, blkidx)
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
            if (al_truthy(&(t2_ok)) && (!al_truthy(&(f2_ok)))) {
                t2
            } else if (al_truthy(&(f2_ok)) && (!al_truthy(&(t2_ok)))) {
                f2
            } else {
                None
            }
        }
    }
}

pub fn xa_be_x64_r3_drop_id(ord: Val, mv: i64, acc: Val) -> Val {
    if ord.is_none() {
        reverse(acc)
    } else if (head(ord) == mv) {
        xa_be_x64_r3_drop_id(tail(ord), mv, acc)
    } else {
        xa_be_x64_r3_drop_id(tail(ord), mv, cons(head(ord), acc))
    }
}

// local
fn xa_be_x64_r3_ins_after(ord: Val, aft: i64, mv: i64, acc: Val) -> Val {
    if ord.is_none() {
        reverse(acc)
    } else if (head(ord) == aft) {
        xa_be_x64_r3_ins_after(tail(ord), aft, mv, cons(mv, cons(head(ord), acc)))
    } else {
        xa_be_x64_r3_ins_after(tail(ord), aft, mv, cons(head(ord), acc))
    }
}

// local
fn xa_be_x64_r3_latch_find(ord: Val, blks: Val, blkidx: Val, pred_cnt: Val) -> Val {
    if (ord.is_none() || tail(ord).is_none()) {
        None
    } else {
        let b = head(ord);
        let nx = head(tail(ord));
        let blk = al_vec_ref(blks, b);
        let tm = xa_air_blk_term(blk);
        if (tm.is_none() ||
            (!(xa_air_term_op(tm).to_string() == "br")) ||
            al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold")))) {
            xa_be_x64_r3_latch_find(tail(ord), blks, blkidx, pred_cnt)
        } else {
            let tas = xa_air_term_args(tm);
            let tid = if ((xa_list_len(tas) >= 3) && al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref"))) {
                blkidx.get((xa_air_v_op_arg1(nth(1, tas))).to_string())
            } else {
                None
            };
            let fid = if ((xa_list_len(tas) >= 3) && al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref"))) {
                blkidx.get((xa_air_v_op_arg1(nth(2, tas))).to_string())
            } else {
                None
            };
            let ft = if (!fid.is_none()) {
                if (fid > 0) {
                    if (!(fid == nx)) {
                        if al_truthy(&({
                                let pc = pred_cnt.get(fid);
                                ((!pc.is_none()) && (pc <= 2))
                            })) {
                            xa_be_x64_r3_tiny_latch_p(al_vec_ref(blks, fid), blks, blkidx)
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
            let tt = if (!tid.is_none()) {
                if (tid > 0) {
                    if (!(tid == nx)) {
                        if al_truthy(&({
                                let pc = pred_cnt.get(tid);
                                ((!pc.is_none()) && (pc <= 2))
                            })) {
                            xa_be_x64_r3_tiny_latch_p(al_vec_ref(blks, tid), blks, blkidx)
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
            let tg = if (al_truthy(&(ft)) || al_truthy(&(tt)) || tid.is_none()) {
                None
            } else {
                xa_be_x64_r4_fast_guard_latch(tid, b, blks, blkidx, pred_cnt)
            };
            let fg = if (al_truthy(&(ft)) || al_truthy(&(tt)) || (!tg.is_none()) || fid.is_none()) {
                None
            } else {
                xa_be_x64_r4_fast_guard_latch(fid, b, blks, blkidx, pred_cnt)
            };
            if (al_truthy(&(ft)) && (!al_truthy(&(tt)))) {
                vec![b, fid]
            } else if (al_truthy(&(tt)) && (!al_truthy(&(ft)))) {
                vec![b, tid]
            } else if (!tg.is_none()) {
                vec![b, tid, tg]
            } else if (!fg.is_none()) {
                vec![b, fid, fg]
            } else {
                xa_be_x64_r3_latch_find(tail(ord), blks, blkidx, pred_cnt)
            }
        }
    }
}

/// Returns `'yes` if reachable subgraph calls `fname`, `'no` if exhausted without calling `fname`, `'unk` on fuel limit.
// local
fn xa_be_x64_r4_has_self_call_p(wl: Val, blks: Val, bi: Val, fname: Val, seen: Val, fuel: i64) -> Val {
    if wl.is_none() {
        sym("no")
    } else if (fuel <= 0) {
        sym("unk")
    } else if seen.contains_key(head(wl)) {
        xa_be_x64_r4_has_self_call_p(tail(wl), blks, bi, fname, seen, fuel)
    } else {
        let b = head(wl);
        let blk = al_vec_ref(blks, b);
        let iv = xa_air_blk_insts(blk);
        let tm = xa_air_blk_term(blk);
        if al_truthy(&(xa_be_x64_r4_iv_calls_fn(iv, 0, iv.len(), fname))) {
            sym("yes")
        } else {
            let tgs = (if tm.is_none() { None } else { xa_air_r2eq_targs(xa_air_term_args(tm), bi, None) });
            xa_be_x64_r4_has_self_call_p(xa_rev_prepend(tgs, tail(wl)), blks, bi, fname, map_put(seen, b, true), al_wrap((fuel - 1)))
        }
    }
}

// local
fn xa_be_x64_r4_iv_calls_fn(iv: Vec<Val>, i: i64, n: i64, fname: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(iv, i);
        let as_ = xa_air_inst_args(ins);
        if ((xa_air_inst_op(ins).to_string() == "call") &&
            pairp(as_) &&
            al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) &&
            (xa_air_v_op_arg1(head(as_)).to_string() == fname)) {
            true
        } else {
            xa_be_x64_r4_iv_calls_fn(iv, al_wrap((i + 1)), n, fname)
        }
    }
}

// local
fn xa_be_x64_r4_reach_blks(wl: Val, blks: Val, bi: Val, seen: Val, fuel: i64) -> Val {
    if (wl.is_none() || (fuel <= 0)) {
        seen
    } else if seen.contains_key(head(wl)) {
        xa_be_x64_r4_reach_blks(tail(wl), blks, bi, seen, fuel)
    } else {
        let b = head(wl);
        let tm = xa_air_blk_term(al_vec_ref(blks, b));
        let tgs = (if tm.is_none() { None } else { xa_air_r2eq_targs(xa_air_term_args(tm), bi, None) });
        xa_be_x64_r4_reach_blks(xa_rev_prepend(tgs, tail(wl)), blks, bi, map_put(seen, b, true), al_wrap((fuel - 1)))
    }
}

// local
fn xa_be_x64_r4_part_ord(ord: Val, lset: Val, keep_a: Val, tail_a: Val) -> Val {
    if ord.is_none() {
        xa_append_fast(reverse(keep_a), reverse(tail_a))
    } else {
        let b = head(ord);
        if lset.contains_key(b) {
            xa_be_x64_r4_part_ord(tail(ord), lset, keep_a, cons(b, tail_a))
        } else {
            xa_be_x64_r4_part_ord(tail(ord), lset, cons(b, keep_a), tail_a)
        }
    }
}

// local
fn xa_be_x64_r4_set_diff(ks: Val, rset: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        xa_be_x64_r4_set_diff(tail(ks), rset, (if rset.contains_key(head(ks)) { acc } else { map_put(acc, head(ks), true) }))
    }
}

// local
fn xa_be_x64_r4_entry_rec_fallthrough(ord: Val, blks: Val, air_fn: Val, bi: Val) -> Val {
    if (ord.is_none() || tail(ord).is_none() || (!(head(ord) == 0))) {
        ord
    } else {
        let b0 = blks[0];
        let tm = xa_air_blk_term(b0);
        let nx = head(tail(ord));
        if (tm.is_none() || (!(xa_air_term_op(tm).to_string() == "br"))) {
            ord
        } else {
            let tas = xa_air_term_args(tm);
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
            let fnm = xa_air_fn_name(air_fn).to_string();
            if ((!tid.is_none()) &&
                (!fid.is_none()) &&
                (tid == nx) &&
                (!(fid == nx)) &&
                (fid > 0) &&
                al_eq(xa_be_x64_r4_has_self_call_p(vec![tid], blks, bi, fnm, HashMap::new(), 128), sym("no")) &&
                al_eq(xa_be_x64_r4_has_self_call_p(vec![fid], blks, bi, fnm, HashMap::new(), 128), sym("yes"))) {
                let l0 = xa_be_x64_r4_reach_blks(vec![tid], blks, bi, HashMap::new(), 256);
                let r0 = xa_be_x64_r4_reach_blks(vec![fid], blks, bi, HashMap::new(), 256);
                let lonly = map_del(xa_be_x64_r4_set_diff(map_keys(l0), r0, HashMap::new()), 0);
                if lonly.contains_key(fid) {
                    ord
                } else {
                    xa_be_x64_r4_part_ord(ord, lonly, None, None)
                }
            } else {
                ord
            }
        }
    }
}

// local
fn xa_be_x64_r3_latch_fallthrough(ord: Val, blks: Val, air_fn: Val) -> Val {
    let bi = xa_air_fn_blkidx(air_fn);
    let nb = blks.len();
    let ord0 = xa_be_x64_r4_entry_rec_fallthrough(ord, blks, air_fn, bi);
    let pc = (if (nb < 4) { None } else { xa_air_opt_l_dp_pred_counts(blks, 0, nb, bi, HashMap::new()) });
    let hit = (if pc.is_none() { None } else { xa_be_x64_r3_latch_find(ord0, blks, bi, pc) });
    if hit.is_none() {
        ord0
    } else if (xa_list_len(hit) == 2) {
        xa_be_x64_r3_ins_after(xa_be_x64_r3_drop_id(ord0, nth(1, hit), None), nth(0, hit), nth(1, hit), None)
    } else {
        let b = nth(0, hit);
        let g = nth(1, hit);
        let l = nth(2, hit);
        let o1 = xa_be_x64_r3_ins_after(xa_be_x64_r3_drop_id(ord0, g, None), b, g, None);
        xa_be_x64_r3_ins_after(xa_be_x64_r3_drop_id(o1, l, None), g, l, None)
    }
}

/// Selftest helper: check whether an IR list contains any instruction with the given opcode number.
pub fn xa_be_x64_ir_has_op_p(ir: Val, op: Val) -> Val {
    if ir.is_none() {
        None
    } else if (pairp(head(ir)) && (head(head(ir)) == op)) {
        true
    } else {
        xa_be_x64_ir_has_op_p(tail(ir), op)
    }
}

