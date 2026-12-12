// [Alien pure view (rust) | 158 fns, 0 structs | 4 effectful]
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

/// Check whether every tailcall dependency label in `ds` remains present in `sv-m`.
pub fn xa_be_x64_sv_deps_ok_p(ds: Val, sv_m: Val) -> Val {
    if ds.is_none() {
        true
    } else if (!sv_m.contains_key(head(ds))) {
        None
    } else {
        xa_be_x64_sv_deps_ok_p(tail(ds), sv_m)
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
        } else if al_truthy(&(xa_be_x64_sv_deps_ok_p(tail(ent), sv_m))) {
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
// local
fn xa_be_x64_nogc_call_deps(op: Val, args: Val, attrs: Val, deps: Val) -> Val {
    let callee = xa_air_v_callee_name(args);
    if (callee.is_none() || al_truthy(&(xa_air_v_has_attr_p(attrs, "safepoint")))) {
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

/// Classify a call for transitive no-heap-regs analysis (strictly stronger than `nogc`: rejects heap-reg RT helpers
/// and variadic staging calls so `r12`/`r13` can be unlocked as callee-saved GPRs in uncounted frames).
// local
fn xa_be_x64_nhr_call_deps(op: Val, args: Val, attrs: Val, deps: Val, leaf_m: Val) -> Val {
    let callee = xa_air_v_callee_name(args);
    if (callee.is_none() || al_truthy(&(xa_air_v_has_attr_p(attrs, "safepoint")))) {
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

/// True when every callee name in `deps` equals `self-nm` (for single-function self-only no-heap-regs checks).
// local
fn xa_be_x64_nhr_all_self_p(deps: Val, self_nm: Val) -> Val {
    if deps.is_none() {
        true
    } else if (head(deps) == self_nm) {
        xa_be_x64_nhr_all_self_p(tail(deps), self_nm)
    } else {
        None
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
        xa_be_x64_nhr_all_self_p(deps, xa_air_fn_name(air_fn))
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
    } else if al_truthy(&(xa_be_x64_ipra_int_ty_p(xa_air_v_dst_type(head(ds))))) {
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

/// Mask of the first `n` SysV integer argument registers (rdi rsi rdx rcx r8 r9), written by the call setup.
pub fn xa_be_x64_ipra_arg_mask(n: Val) -> Val {
    match n {
        0 => {
            0
        }
        1 => {
            128
        }
        2 => {
            192
        }
        3 => {
            196
        }
        4 => {
            198
        }
        5 => {
            454
        }
        _ => {
            966
        }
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
        (ipra_m.get(callee) | (1 | xa_be_x64_ipra_arg_mask(xa_list_len(tail(args)))))
    } else {
        -1
    }
}

/// Compile one AIR-L function with optional module-wide single-value, GC, and no-heap-regs facts.
pub fn xa_be_x64_compile_fn_with_facts_nhr(air_l_fn: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, fast_ra_p: Val, check_p: Val, target: Val, sv_m: Val, nogc_fns: Val, nhr_ctx: Val) -> Val {
    xa_be_x64_compile_fn_with_facts_ipra(air_l_fn, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target, sv_m, nogc_fns, nhr_ctx, None)
}

/// As xa-be-x64-compile-fn-with-facts-nhr, also narrowing the clobbers of raw leaf calls to the callee masks in `ipra-m`.
pub fn xa_be_x64_compile_fn_with_facts_ipra(air_l_fn: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, fast_ra_p: Val, check_p: Val, target: Val, sv_m: Val, nogc_fns: Val, nhr_ctx: Val, ipra_m: Val) -> Val {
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

/// MIR build (with the `nogc-fns` callee set) plus allocation `(air-fn mir-res ra-res)`: small constants live across a
/// safepoint are first cloned at their uses (xa-air-ra-remat-presplit); if the allocator still spills one, the function
/// is re-lowered once with the spilled constants rematerialized (xa-air-ra-remat-fn) when that keeps the frame no
/// larger. The O(N) fast allocator does neither.
pub fn xa_be_x64_ra_remat(air_fn0: Val, fast_ra_p: Val, check_p: Val, target: Val, nogc_fns: Val) -> Val {
    xa_be_x64_ra_remat_ipra(air_fn0, fast_ra_p, check_p, target, nogc_fns, None)
}

/// xa-be-x64-ra-remat with the raw leaf call clobbers narrowed by `ipra-m` (callee name -> clobbered GPR mask). A
/// function holding a dual-width AVX2 select (xa-air-opt-lv-avx2-p) whose allocation leaves a 256-bit instruction
/// without a register-resident lowering (the fast allocator, or xa-be-x64-wide-unlowered-p: a spilled vector, or a
/// load / store whose base and offset both spilled) is allocated again with every select sent to its 128-bit arm
/// (xa-air-opt-lv-avx2-strip-fn), so it never fails to compile.
pub fn xa_be_x64_ra_remat_ipra(air_fn00: Val, fast_ra_p: Val, check_p: Val, target: Val, nogc_fns: Val, ipra_m: Val) -> Val {
    let dual = xa_air_opt_lv_avx2_p(air_fn00);
    let r = if (al_truthy(&(dual)) && al_truthy(&(fast_ra_p))) {
        None
    } else {
        xa_be_x64_ra_remat_core(air_fn00, fast_ra_p, check_p, target, nogc_fns, ipra_m)
    };
    if (al_truthy(&(dual)) &&
        (r.is_none() ||
            al_truthy(&(xa_be_x64_wide_unlowered_p(nth(0, r), nth(1, nth(1, r)), xa_air_ra_res_loc_map(nth(2, r))))))) {
        xa_be_x64_ra_remat_core(xa_air_opt_lv_avx2_strip_fn(air_fn00), fast_ra_p, check_p, target, nogc_fns, ipra_m)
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

/// Remove every key in list `ks` from map `m`.
pub fn xa_be_x64_r1w_del_all(ks: Val, m: Val) -> Val {
    if ks.is_none() {
        m
    } else {
        xa_be_x64_r1w_del_all(tail(ks), map_del(m, head(ks)))
    }
}

/// Scan entry block `insts[i..n)` dropping param(s) `p` from `pm` only when `(l.val.bits p)` (optionally combined by
/// `l.or`) -> `(l.and b (i 7))` -> `(l.eq m (i 0))` completes with no intervening `l.select` or call (which would split
/// the MIR block and break single-block tag-guard witnesses in alien-ir-verify).
pub fn xa_be_x64_r1w_entry_chk(insts: Val, i: Val, n: Val, pm: Val, bits_m: Val, mask_m: Val) -> Val {
    if (i >= n) {
        pm
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let ds = xa_air_inst_dsts(ins);
        let as_ = xa_air_inst_args(ins);
        if ((op == "l.select") || al_truthy(&(xa_air_l_r1w_call_ins_p(ins)))) {
            xa_be_x64_r1w_entry_chk(insts, al_wrap((i + 1)), n, pm, bits_m, HashMap::new())
        } else if ((op == "l.val.bits") &&
            pairp(ds) &&
            pairp(as_) &&
            al_eq(xa_air_v_op_tag(head(as_)), sym("var")) &&
            pm.contains_key(xa_air_v_op_arg1(head(as_)))) {
            xa_be_x64_r1w_entry_chk(insts, al_wrap((i + 1)), n, pm, map_put(bits_m, xa_air_v_dst_name(head(ds)), vec![xa_air_v_op_arg1(head(as_))]), mask_m)
        } else if ((op == "l.or") && pairp(ds) && pairp(as_) && pairp(tail(as_))) {
            let a0 = head(as_);
            let a1 = head(tail(as_));
            let p0 = if (al_eq(xa_air_v_op_tag(a0), sym("var")) && bits_m.contains_key(xa_air_v_op_arg1(a0))) {
                bits_m.get(xa_air_v_op_arg1(a0))
            } else {
                None
            };
            let p1 = if (al_eq(xa_air_v_op_tag(a1), sym("var")) && bits_m.contains_key(xa_air_v_op_arg1(a1))) {
                bits_m.get(xa_air_v_op_arg1(a1))
            } else {
                None
            };
            let ps = (if p0.is_none() { p1 } else { (if p1.is_none() { p0 } else { xa_append_fast(p0, p1) }) });
            xa_be_x64_r1w_entry_chk(insts, al_wrap((i + 1)), n, pm, (if ps.is_none() { bits_m } else { map_put(bits_m, xa_air_v_dst_name(head(ds)), ps) }), mask_m)
        } else if ((op == "l.and") &&
            pairp(ds) &&
            pairp(as_) &&
            pairp(tail(as_)) &&
            al_eq(xa_air_v_op_tag(head(as_)), sym("var")) &&
            bits_m.contains_key(xa_air_v_op_arg1(head(as_))) &&
            al_eq(xa_air_v_op_tag(head(tail(as_))), sym("imm-i")) &&
            (xa_air_v_op_arg1(head(tail(as_))) == 7)) {
            xa_be_x64_r1w_entry_chk(insts, al_wrap((i + 1)), n, pm, bits_m, map_put(mask_m, xa_air_v_dst_name(head(ds)), bits_m.get(xa_air_v_op_arg1(head(as_)))))
        } else if ((op == "l.eq") &&
            pairp(as_) &&
            pairp(tail(as_)) &&
            al_eq(xa_air_v_op_tag(head(as_)), sym("var")) &&
            mask_m.contains_key(xa_air_v_op_arg1(head(as_))) &&
            al_eq(xa_air_v_op_tag(head(tail(as_))), sym("imm-i")) &&
            (xa_air_v_op_arg1(head(tail(as_))) == 0)) {
            xa_be_x64_r1w_entry_chk(insts, al_wrap((i + 1)), n, xa_be_x64_r1w_del_all(mask_m.get(xa_air_v_op_arg1(head(as_))), pm), bits_m, mask_m)
        } else {
            xa_be_x64_r1w_entry_chk(insts, al_wrap((i + 1)), n, pm, bits_m, mask_m)
        }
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

/// Propagate unguarded-fixnum-param taint through `l.val.bits` and `i64` ops in `insts[j..n)` into `tm`.
pub fn xa_be_x64_r1w_pt_insts(insts: Val, j: Val, n: Val, vtm: Val, tm: Val) -> Val {
    if (j >= n) {
        tm
    } else {
        let ins = al_vec_ref(insts, j);
        let ds = xa_air_inst_dsts(ins);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let taint_p = if pairp(ds) {
            if (xa_air_v_dst_type(head(ds)).to_string() == "i64") {
                (if (op == "l.val.bits") { (
                    pairp(as_) &&
                    (al_eq(xa_air_v_op_tag(head(as_)), sym("var")) && vtm.contains_key(xa_air_v_op_arg1(head(as_))))
                ) } else { (if al_truthy(&(xa_air_l_r1w_clears_p(ins))) { None } else { (if al_truthy(&(string_eq_at(op, 0, "l."))) { xa_air_l_r1w_any_tainted_p(as_, tm) } else { None }) }) })
            } else {
                None
            }
        } else {
            None
        };
        xa_be_x64_r1w_pt_insts(insts, al_wrap((j + 1)), n, vtm, (if al_truthy(&(taint_p)) { map_put(tm, xa_air_v_dst_name(head(ds)), true) } else { tm }))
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

/// One pass of unguarded-fixnum-param taint over `blocks[b..nb)`.
pub fn xa_be_x64_r1w_pt_blks(blocks: Val, b: Val, nb: Val, fn_: Val, vtm: Val, tm: Val) -> Val {
    if (b >= nb) {
        cons(vtm, tm)
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let tm1 = xa_be_x64_r1w_pt_insts(insts, 0, insts.len(), vtm, tm);
        let term = xa_air_blk_term(blk);
        if (!term.is_none()) {
            let r = xa_be_x64_r1w_pt_edges(xa_air_term_args(term), fn_, vtm, tm1);
            xa_be_x64_r1w_pt_blks(blocks, al_wrap((b + 1)), nb, fn_, head(r), tail(r))
        } else {
            xa_be_x64_r1w_pt_blks(blocks, al_wrap((b + 1)), nb, fn_, vtm, tm1)
        }
    }
}

/// Fixpoint of unguarded-fixnum-param taint returning the tainted `i64` map.
pub fn xa_be_x64_r1w_pt_fix(blocks: Val, nb: Val, fn_: Val, vtm: Val, tm: Val) -> Val {
    let r = xa_be_x64_r1w_pt_blks(blocks, 0, nb, fn_, vtm, tm);
    if ((head(r).len() == vtm.len()) && (tail(r).len() == tm.len())) {
        tail(r)
    } else {
        xa_be_x64_r1w_pt_fix(blocks, nb, fn_, head(r), tail(r))
    }
}

/// Legalize `l.fix.word (attr tag0 t)` derived via `i64` arithmetic from an unguarded closed-world `(fix)` function
/// parameter in a function with calls/allocs: strip `tag0` so x86-64 emits `and -8` as a local R1 fixnum witness.
pub fn xa_be_x64_r1w_param_fn(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = xa_air_v_nblks(blocks);
    if ((nb == 0) || (!(al_truthy(&(xa_be_x64_r1w_pneed_p(blocks, 0, nb, 0)))))) {
        fn_
    } else {
        let pm0 = xa_be_x64_r1w_fix_params(xa_air_fn_params(fn_), HashMap::new());
        if (pm0.len() == 0) {
            fn_
        } else {
            let einsts = xa_air_blk_insts(blocks[0]);
            let vtm0 = xa_be_x64_r1w_entry_chk(einsts, 0, einsts.len(), pm0, HashMap::new(), HashMap::new());
            if (vtm0.len() == 0) {
                fn_
            } else {
                let tm = xa_be_x64_r1w_pt_fix(blocks, nb, fn_, vtm0, HashMap::new());
                let nbs = (if (tm.len() == 0) { None } else { xa_air_l_r1w_blks(blocks, 0, nb, tm, None, None) });
                if nbs.is_none() {
                    fn_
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
}

/// xa-be-x64-ra-remat-ipra without the AVX2 retry: the function's product and unguarded-fix-param tags are legalized
/// for GC-root rule R1 first, then its vector offsets fold into SIB displacements (xa-be-x64-vsib-fold-fn).
pub fn xa_be_x64_ra_remat_core(air_fn00: Val, fast_ra_p: Val, check_p: Val, target: Val, nogc_fns: Val, ipra_m: Val) -> Val {
    let air_fn0 = xa_be_x64_vsib_fold_fn(xa_be_x64_r1w_param_fn(xa_air_l_r1w_fn(air_fn00)));
    let air_fn = (if al_truthy(&(fast_ra_p)) { air_fn0 } else { xa_air_ra_remat_presplit(air_fn0, target) });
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

/// Merge `nhr` function set keys into `nogc` map so every callee in a GFP `nhr` map is also known `nogc`.
// local
fn xa_be_x64_nhr_union_nogc(ks: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        xa_be_x64_nhr_union_nogc(tail(ks), map_put(acc, head(ks), true))
    }
}

/// Shared post-legalization backend. Runtime callers must apply their trusted whole-module context first.
pub fn xa_be_x64_compile_fn_legalized(air_l_fn0: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, fast_ra_p: Val, check_p: Val, target0: Val, sv_m: Val, td: Val, nogc_fns: Val, nhr_ctx: Val, ipra_m: Val) -> Val {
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
        let target = if al_truthy(&(is_nhr)) {
            (if nhr_tgt.is_none() { xa_air_ra_target_x64_for_nhr(target0) } else { nhr_tgt })
        } else {
            target0
        };
        let eff_nogc = (if (!al_truthy(&(is_nhr))) { nogc_fns } else { (if nogc_fns.is_none() { if al_truthy(&(xa_cmod_map_p(nhr_tag))) {
            nhr_tag
        } else {
            map_put(HashMap::new(), fn0_name, true)
        } } else { (if al_truthy(&(xa_cmod_map_p(nhr_tag))) { xa_be_x64_nhr_union_nogc(map_keys(nhr_tag), nogc_fns) } else { (if nogc_fns.contains_key(fn0_name) { nogc_fns } else { map_put(nogc_fns, fn0_name, true) }) }) }) });
        let rm = xa_be_x64_ra_remat_ipra(air_l_fn0, fast_ra_p, check_p, target, eff_nogc, ipra_m);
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
            let xcands = if ((!td.is_none()) &&
                    al_truthy(&(xa_tgt_win64_abi_p(td))) &&
                    (!xa_be_leaf_ctx_of(data_map).is_none())) {
                vec![5, 4, 3, 2, 1, 0]
            } else {
                None
            };
            let fr0 = xa_be_x64_fr_with_xmm_cands(
                xa_be_x64_fr_with_scratch(
                    xa_be_x64_build_frame_opts(air_l_fn, mfn, ra_res, vrep_m, sym("try-frameless")),
                    target
                ),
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
            let ir_list = head(res1);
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
            if head(chk).is_none() {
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

/// Compile every function in an AIR-L module sequentially using a hoisted target descriptor.
pub fn xa_be_x64_compile_mod_loop_tgt(funcs: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, fast_ra_p: Val, check_p: Val, target: Val, acc: Val) -> Val {
    xa_be_x64_compile_mod_loop_tgt_sv(funcs, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target, None, acc)
}

/// Compile every function in an AIR-L module sequentially while threading updated cmod intern tables.
pub fn xa_be_x64_compile_mod_loop_opts(funcs: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, fast_ra_p: Val, check_p: Val, acc: Val) -> Val {
    xa_be_x64_compile_mod_loop_tgt_sv(funcs, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, xa_air_ra_target_x64(), xa_be_x64_compute_sv_lbls(funcs, fn_lbl_map), acc)
}

/// Compile a module's function list with post-RA and post-emission checks enabled.
pub fn xa_be_x64_compile_mod_loop(funcs: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, fast_ra_p: Val, acc: Val) -> Val {
    xa_be_x64_compile_mod_loop_opts(funcs, fn_lbl_map, data_map, cmod, fast_ra_p, true, acc)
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

/// Public entry point to verify and compile a standard (non-privileged) AIR-L module to x86-64 IR.
pub fn xa_be_x64_compile_mod(air_l_mod: Val, fn_lbl_map: Val, cmod: Val, fast_ra_p: Val) -> Val {
    xa_be_x64_compile_mod_opts(air_l_mod, fn_lbl_map, cmod, fast_ra_p, None)
}

/// Emit a verified AIR-L fixture as ELF64 so tests can inspect the module
/// backend (exercising module-wide nogc propagation).
// !caps: (!io !fs-rw)
pub fn xa_be_x64_nogc_fixture_cli() -> Val {
    let args = xa_obj_cli_after_dd(sys_argv());
    let parsed = xa_air_parse_str(read_file(head(args)));
    let md = (if al_truthy(&(xa_air_err_p(parsed))) { panic!("{}", tail(parsed)) } else { tail(parsed) });
    let cm = xa_cmod_new();
    let r = xa_be_x64_compile_mod_opts(md, HashMap::new(), cm, None, true);
    let irs = (if al_truthy(&(xa_air_err_p(r))) { panic!("{}", tail(r)) } else { head(tail(r)) });
    let code = xa_norm_insts(xa_obj_flatten_irs_rev(irs, None));
    let defs = xa_obj_x64_collect_defs(code, HashMap::new());
    let exts = xa_obj_x64_collect_exts(code, defs, HashMap::new(), None);
    let obj = xa_emit_x64_obj_bundle(code, None, 0, None, exts, None);
    xa_obj_write_file(head(tail(args)), xa_obj_elf_emit(obj));
    0
}

/// Compile an AIR-L module form + raw x86-64 driver + data forms into a standalone Linux x86-64 ELF64 binary.
pub fn xa_be_x64_emit_air_raw_elf(forms: Val) -> Val {
    let pr = xa_air_parse_mod(head(forms));
    let unit = if (al_truthy(&(head(pr))) && al_truthy(&(nth(3, forms)))) {
        xa_air_rt_link_fixture(tail(pr))
    } else {
        cons(tail(pr), HashMap::new())
    };
    let cr = if al_truthy(&(head(pr))) {
        xa_be_x64_compile_mod_opts(head(unit), tail(unit), xa_cmod_new(), None, true)
    } else {
        xa_air_err(concat("parse: ", tail(pr).to_string()))
    };
    if al_truthy(&(xa_air_err_p(cr))) {
        panic!("{}", concat("xa-be-x64-emit-air-raw-elf: ", tail(cr).to_string()));
    } else {
        let drv = xa_norm_insts(head(tail(forms)));
        let dat = xa_append_fast(
            xa_norm_insts(nth(2, forms)),
            xa_norm_insts(reverse(xa_cmod_xcmdata(nth(1, tail(cr)))))
        );
        let code = xa_append_fast(drv, xa_norm_insts(xa_obj_flatten_irs_rev(nth(0, tail(cr)), None)));
        xa_emit_elf_packed(code, dat, 0)
    }
}

/// Build the external-symbol map (host runtime name -> absolute address) from the `rt_jit_symtab` alist.
pub fn xa_be_x64_jit_ext_tbl(symalist: Val, tbl: Val) -> Val {
    if symalist.is_none() {
        tbl
    } else {
        let ent = head(symalist);
        xa_be_x64_jit_ext_tbl(tail(symalist), map_put(tbl, head(ent), tail(ent)))
    }
}

/// Seed the assembler's global label table with host symbols not shadowed by a unit-local label, so a forward
/// reference to a local definition can never be pre-bound to a same-named runtime address.
pub fn xa_be_x64_jit_seed_tbl(symalist: Val, local_lbls: Val, tbl: Val) -> Val {
    if symalist.is_none() {
        tbl
    } else {
        let ent = head(symalist);
        xa_be_x64_jit_seed_tbl(tail(symalist), local_lbls, (if local_lbls.contains_key(head(ent)) { tbl } else { xa_lbl_put(head(ent), tail(ent), tbl) }))
    }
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

// local
fn xa_be_x64_r3_drop_id(ord: Val, mv: i64, acc: Val) -> Val {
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

