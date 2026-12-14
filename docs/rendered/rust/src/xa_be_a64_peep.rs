// [Alien pure view (rust) | 239 fns, 0 structs | 0 effectful]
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

/// Encode an f64 bit pattern as the 8-bit VFP immediate of `fmov Dd, #imm`, or return -1 when it is not representable
/// (the low 48 bits must be zero and the exponent must be `!b:bbbbbbbb:cd`).
pub fn xa_be_a64_fmov_imm8(bits: Val) -> Val {
    let cs = xa_be_a64_u64_chunks(bits);
    let w3 = nth(3, cs);
    if (!((nth(0, cs) == 0) && (nth(1, cs) == 0) && (nth(2, cs) == 0))) {
        -1
    } else {
        let b = ((w3 >> 13) & 1);
        let mid = ((w3 >> 6) & 255);
        let nb = ((w3 >> 14) & 1);
        if ((mid == (if (b == 1) { 255 } else { 0 })) && (nb == al_wrap((1 - b)))) {
            (al_wrap(((w3 >> 15) << 7)) | (al_wrap((b << 6)) | (al_wrap((((w3 >> 4) & 3) << 4)) | (w3 & 15))))
        } else {
            -1
        }
    }
}

/// Decode the raw IEEE-754 bit pattern of an `imm-f` AIR operand payload (special names, `#x` hex, or decimal).
pub fn xa_be_a64_imm_f_bits(a1: Val) -> Val {
    let spbits = xa_be_a64_float_special_bits(a1);
    if (!spbits.is_none()) {
        spbits
    } else if al_truthy(&(xa_air_hex_imm_p(a1))) {
        xa_be_a64_parse_hex_i64(a1)
    } else {
        xa_be_a64_f64_to_bits(f64(a1))
    }
}

/// Scan reversed cmod data list `xs` (up to `lim` items) for an immutable 8B `xba_dfk_` pool entry matching `bits`.
// local
fn xa_be_a64_find_f64_pool_lbl(xs: Val, bits: Val, lim: Val) -> Val {
    if (xs.is_none() || (lim <= 0)) {
        None
    } else {
        let d0 = head(xs);
        let r1 = tail(xs);
        if (pairp(d0) &&
            al_eq(head(d0), 46) &&
            (head(tail(d0)) == bits) &&
            pairp(r1) &&
            pairp(head(r1)) &&
            al_eq(head(head(r1)), 0) &&
            stringp(head(tail(head(r1)))) &&
            al_truthy(&({
                let p = string_find(head(tail(head(r1))), "xba_dfk_", 0);
                (numberp(p) && (p >= 0))
            })) &&
            pairp(tail(r1)) &&
            (head(tail(r1)) == vec![50])) {
            head(tail(head(r1)))
        } else {
            xa_be_a64_find_f64_pool_lbl(r1, bits, al_wrap((lim - 1)))
        }
    }
}

/// Materialize f64 bits into FPR `freg` with the shortest sequence: `movi` for +0.0, one `fmov #imm8`, a deduplicated
/// data-pool `adrp`+`add`+`ldr d` through GPR `tmp` when move-wide needs >= 3 insns, else move-wide + `fmov`.
pub fn xa_be_a64_emit_f64_bits_fpr(bits: Val, freg: Val, tmp: Val, st: Val) -> Val {
    let imm8 = xa_be_a64_fmov_imm8(bits);
    if (bits == 0) {
        xa_be_a64_emit(vec![sym("v-movi0"), freg], st)
    } else if (imm8 >= 0) {
        xa_be_a64_emit(vec![sym("fmov-di"), freg, imm8], st)
    } else if (xa_list_len(xa_be_a64_emit_imm64_onto(tmp, bits, None)) >= 3) {
        let hit = xa_be_a64_find_f64_pool_lbl(xa_cmod_xcmdata(nth(2, st)), bits, 512);
        if (!hit.is_none()) {
            let __th_1 = st;
            let __th_2 = xa_be_a64_emit(vec![sym("adr-lbl"), tmp, hit], __th_1);
            xa_be_a64_emit_load_off(sym("d"), freg, tmp, 0, 17, __th_2)
        } else {
            let lp = xa_be_a64_new_data_lbl("xba_dfk_", st);
            let lbl = head(lp);
            let st1 = tail(lp);
            let cm1 = {
                let __th_1 = nth(2, st1);
                let __th_2 = xa_cmod_emit_data(vec![50], __th_1);
                let __th_3 = xa_cmod_emit_data(vec![0, lbl], __th_2);
                xa_cmod_emit_data(vec![46, bits], __th_3)
            };
            let __th_1 = vec![nth(0, st1), nth(1, st1), cm1];
            let __th_2 = xa_be_a64_emit(vec![sym("adr-lbl"), tmp, lbl], __th_1);
            xa_be_a64_emit_load_off(sym("d"), freg, tmp, 0, 17, __th_2)
        }
    } else {
        let __th_1 = st;
        let __th_2 = xa_be_a64_emit_imm64(tmp, bits, __th_1);
        xa_be_a64_emit(vec![sym("fmov-dx"), freg, tmp], __th_2)
    }
}

/// Load a constant AIR operand into FPR `freg`: `imm-f` payloads use `xa-be-a64-emit-f64-bits-fpr`, every other constant
/// keeps the GPR staging through `tmp` + `fmov`.
pub fn xa_be_a64_load_const_fpr(op: Val, freg: Val, tmp: Val, data_map: Val, st: Val) -> Val {
    if al_eq(xa_air_v_op_tag(op), sym("imm-f")) {
        xa_be_a64_emit_f64_bits_fpr(xa_be_a64_imm_f_bits(xa_air_v_op_arg1(op)), freg, tmp, st)
    } else {
        let __th_1 = st;
        let __th_2 = xa_be_a64_load_const_reg(op, tmp, None, data_map, __th_1);
        xa_be_a64_emit(vec![sym("fmov-dx"), freg, tmp], __th_2)
    }
}

/// True when `l.bitcast` of constant `op` into f64 location `xloc` can use the FPR constant forms: the destination is an
/// FPR and the operand is raw integer bits (`imm-i`) or an `imm-f` literal.
pub fn xa_be_a64_f64_imm_to_fpr_p(xloc: Val, op: Val) -> Val {
    let tag = xa_air_v_op_tag(op);
    let a1 = xa_air_v_op_arg1(op);
    (
        (xa_be_a64_op_fpr_id(xloc) >= 0) &&
        ((al_eq(tag, sym("imm-i")) && (numberp(a1) && (!f64p(a1)))) || al_eq(tag, sym("imm-f")))
    )
}

/// Materialize the constant f64 operand `op` straight into the FPR named by `xloc` (staging through `x16` if needed).
pub fn xa_be_a64_emit_f64_imm_to_fpr(xloc: Val, op: Val, st: Val) -> Val {
    let a1 = xa_air_v_op_arg1(op);
    let bits = (if al_eq(xa_air_v_op_tag(op), sym("imm-f")) { xa_be_a64_imm_f_bits(a1) } else { a1 });
    xa_be_a64_emit_f64_bits_fpr(bits, xa_be_a64_op_fpr_id(xloc), 16, st)
}

/// Audited runtime leaves allowed inside NHR code: GC-free per `xa-be-a64-rt-nogc-p`, never arena entry/exit, never the
/// variadic argv-staging ABI, and none of the helpers that read `hp`/`hl` or touch GC metadata.
pub fn xa_be_a64_rt_nhr_p(callee: Val) -> Val {
    if stringp(callee) {
        if al_truthy(&(xa_be_a64_rt_nogc_p(callee))) {
            (
                (!(al_truthy(&(string_eq_at(callee, 0, "rt_arena_"))))) &&
                (
                    (!al_truthy(&(xa_be_a64_rt_variadic_p(callee)))) &&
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
        } else {
            None
        }
    } else {
        None
    }
}

/// True for AIR-L `l.*` opcodes that may appear in NHR code (rejects allocation, GC polls, write barriers, syscalls,
/// frame/heap/limit register access, thread-context slots and any `l.arena*` op).
pub fn xa_be_a64_nhr_l_op_ok_p(op: Val) -> Val {
    (!((op == "l.alloc") ||
        (op == "l.alloc.fill") ||
        (op == "l.gc.poll") ||
        (op == "l.sys") ||
        (op == "l.store.wb") ||
        (op == "l.fp.get") ||
        (op == "l.hp.get") ||
        (op == "l.hp.set") ||
        (op == "l.hl.get") ||
        (op == "l.hl.set") ||
        (op == "l.tc.load") ||
        (op == "l.tc.store") ||
        al_truthy(&(string_eq_at(op, 0, "l.arena")))))
}

/// Classify one call for NHR analysis: `deps` (t = none yet, list = module callees) or nil when the call is not provable.
pub fn xa_be_a64_nhr_call_deps(op: Val, args: Val, attrs: Val, deps: Val) -> Val {
    let callee = xa_air_v_callee_name(args);
    if (callee.is_none() || (pairp(attrs) && al_truthy(&(xa_air_v_has_attr_p(attrs, "safepoint"))))) {
        None
    } else if al_truthy(&(xa_air_v_call_op_p(op))) {
        cons(callee, (if al_eq(deps, true) { None } else { deps }))
    } else if al_truthy(&(xa_be_a64_rt_nhr_p(callee))) {
        deps
    } else {
        None
    }
}

/// Scan one block's instructions for NHR eligibility, threading the dependency state (nil stops the scan).
pub fn xa_be_a64_nhr_inst_deps(insts: Val, i: Val, n: Val, deps: Val) -> Val {
    if (deps.is_none() || (i >= n)) {
        deps
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let d1 = (if (al_truthy(&(xa_air_v_call_op_p(op))) || (op == "call.rt")) { xa_be_a64_nhr_call_deps(op, xa_air_inst_args(ins), xa_air_inst_attrs(ins), deps) } else { (if ((op == "h.const") || (op == "h.refine")) { deps } else { (if al_truthy(&(string_eq_at(op, 0, "v."))) { deps } else { (if (al_truthy(&(string_eq_at(op, 0, "l."))) && al_truthy(&(xa_be_a64_nhr_l_op_ok_p(op)))) { deps } else { None }) }) }) });
        xa_be_a64_nhr_inst_deps(insts, al_wrap((i + 1)), n, d1)
    }
}

/// Scan every block (handler blocks and user traps disqualify; tail calls count as call-graph edges).
pub fn xa_be_a64_nhr_blk_deps(blocks: Val, i: Val, n: Val, deps: Val) -> Val {
    if (deps.is_none() || (i >= n)) {
        deps
    } else {
        let blk = xa_air_v_blk_at(blocks, i);
        let tm = xa_air_blk_term(blk);
        let op = xa_air_term_op(tm).to_string();
        let args = xa_air_term_args(tm);
        let d1 = (if al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))) { None } else { (if (al_truthy(&(xa_air_v_call_op_p(op))) || (op == "tailcall.rt")) { xa_be_a64_nhr_call_deps(op, args, xa_air_term_attrs(tm), deps) } else { (if ((op == "ret") || (op == "jump") || (op == "br") || (op == "switch") || (op == "unreachable")) { deps } else { (if ((op == "trap") && pairp(args) && (!(xa_air_v_op_arg1(head(args)).to_string() == "user"))) { deps } else { None }) }) }) });
        xa_be_a64_nhr_blk_deps(blocks, al_wrap((i + 1)), n, xa_be_a64_nhr_inst_deps(xa_air_blk_insts(blk), 0, xa_air_v_ninsts(xa_air_blk_insts(blk)), d1))
    }
}

/// Dependency state of one AIR-L function: t (leaf-like), a callee name list, or nil (not NHR).
pub fn xa_be_a64_nhr_fn_deps(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    xa_be_a64_nhr_blk_deps(blocks, 0, xa_air_v_nblks(blocks), true)
}

/// Collect optimistic NHR candidates and their call-graph edges for greatest-fixpoint pruning.
pub fn xa_be_a64_nhr_init(funcs: Val, candidates: Val, edges: Val) -> Val {
    if funcs.is_none() {
        cons(candidates, edges)
    } else {
        let fn_ = head(funcs);
        let nm = xa_air_fn_name(fn_);
        let deps = xa_be_a64_nhr_fn_deps(fn_);
        xa_be_a64_nhr_init(tail(funcs), (if al_truthy(&(deps)) { map_put(candidates, nm, true) } else { candidates }), (if pairp(deps) { cons(cons(nm, deps), edges) } else { edges }))
    }
}

/// Prove transitive NHR over `funcs` (closed recursive cycles survive, calls leaving the set are pruned); returns the
/// name map or nil when no function qualifies.
pub fn xa_be_a64_compute_nhr_fns(funcs: Val) -> Val {
    let init = xa_be_a64_nhr_init(funcs, HashMap::new(), None);
    let m = xa_be_a64_sv_fixpoint(tail(init), head(init));
    if (m.len() == 0) {
        None
    } else {
        m
    }
}

/// True when every callee in `deps` is `self-nm` (self-recursion is the only call-graph edge a local check can close).
pub fn xa_be_a64_nhr_all_self_p(deps: Val, self_nm: Val) -> Val {
    if deps.is_none() {
        true
    } else if (head(deps) == self_nm) {
        xa_be_a64_nhr_all_self_p(tail(deps), self_nm)
    } else {
        None
    }
}

/// Single-function NHR check used without module facts: leaf, NHR-runtime-only, or purely self-recursive functions.
pub fn xa_be_a64_fn_local_nhr_p(air_fn: Val) -> Val {
    let deps = xa_be_a64_nhr_fn_deps(air_fn);
    if deps.is_none() {
        None
    } else if al_eq(deps, true) {
        true
    } else {
        xa_be_a64_nhr_all_self_p(deps, xa_air_fn_name(air_fn))
    }
}

/// Resolve the NHR callee map for compiling `air-fn`: nil when disabled (fast RA, sandbox), a module map as given, or for
/// `'local` the singleton self map when the function passes the local check.
pub fn xa_be_a64_nhr_resolve(nhr: Val, air_fn: Val, cmod: Val, fast_ra_p: Val) -> Val {
    if (nhr.is_none() || al_truthy(&(fast_ra_p)) || al_truthy(&(xa_cmod_sandbox_p(cmod)))) {
        None
    } else if al_eq(nhr, sym("local")) {
        if al_truthy(&(xa_be_a64_fn_local_nhr_p(air_fn))) {
            map_put(HashMap::new(), xa_air_fn_name(air_fn), true)
        } else {
            None
        }
    } else {
        nhr
    }
}

/// Module NHR map for user code compiled into `cmod` (nil for sandboxed modules, which keep every call a safepoint).
pub fn xa_be_a64_user_nhr_fns(funcs: Val, cmod: Val) -> Val {
    if al_truthy(&(xa_cmod_sandbox_p(cmod))) {
        None
    } else {
        xa_be_a64_compute_nhr_fns(funcs)
    }
}

/// Append no-heap-regs facts `nhr` as element 8 of each packed worker task list in vector `tasks` (unchanged when nil).
pub fn xa_be_a64_par_tasks_add_nhr(tasks: Val, i: Val, n: Val, nhr: Val) -> Val {
    if (nhr.is_none() || (i >= n)) {
        tasks
    } else {
        xa_be_a64_par_tasks_add_nhr(map_put(tasks, i, xa_append_fast(al_vec_ref(tasks, i), vec![nhr])), al_wrap((i + 1)), n, nhr)
    }
}

/// Clear the safepoint bit of a direct `call`/`call.u` MIR instruction whose callee is in `nhr-m` (no GC can run in the
/// callee, so live roots need no GC-visible home across it); every other instruction is returned unchanged.
pub fn xa_be_a64_nhr_demote_call(mi: Val, ins: Val, op: Val, c0: Val, nhr_m: Val) -> Val {
    if (nhr_m.is_none() ||
        (!(c0 == 99)) ||
        ((xa_air_ra_minst_flags(mi) & 1) == 0) ||
        (!((op == "call") || (op == "call.u")))) {
        mi
    } else {
        let attrs = xa_air_inst_attrs(ins);
        let callee = xa_air_v_callee_name(xa_air_inst_args(ins));
        if ((!callee.is_none()) &&
            nhr_m.contains_key(callee) &&
            (!(pairp(attrs) && al_truthy(&(xa_air_v_has_attr_p(attrs, "safepoint")))))) {
            map_put(mi, 4, al_wrap((xa_air_ra_minst_flags(mi) - 1)))
        } else {
            mi
        }
    }
}

/// True when `ins` neither reads nor writes NZCV nor touches GPR `r`, so a `cset r` may move across it.
pub fn xa_be_a64_peep_cset_neutral_p(ins: Val, r: Val) -> Val {
    let __xar_case_k = head(ins);
    if __xar_case_k == sym("movz") || __xar_case_k == sym("movn") || __xar_case_k == sym("movk") || __xar_case_k == sym("adr-ldr-x") || __xar_case_k == sym("adr-lbl") || __xar_case_k == sym("adr-lbl-add") {
        (!(nth(1, ins) == r))
    } else if __xar_case_k == sym("mov-rr") || __xar_case_k == sym("add-i") || __xar_case_k == sym("sub-i") || __xar_case_k == sym("neg-r") || __xar_case_k == sym("mvn-r") {
        ((!(nth(1, ins) == r)) && (!(nth(2, ins) == r)))
    } else {
        None
    }
}

/// Scan up to `fuel` neutral insns after `cset r`; returns `(mids-rev . rest)` when `rest` starts with `cmp-i r 0`.
pub fn xa_be_a64_peep_cset_sink_scan(xs: Val, r: Val, fuel: Val, mids_rev: Val) -> Val {
    if xs.is_none() {
        None
    } else if al_truthy(&({
        let ins = head(xs);
        (al_eq(head(ins), sym("cmp-i")) && ((nth(1, ins) == r) && (nth(2, ins) == 0)))
    })) {
        if mids_rev.is_none() {
            None
        } else {
            cons(mids_rev, xs)
        }
    } else if (fuel <= 0) {
        None
    } else if al_truthy(&(xa_be_a64_peep_cset_neutral_p(head(xs), r))) {
        xa_be_a64_peep_cset_sink_scan(tail(xs), r, al_wrap((fuel - 1)), cons(head(xs), mids_rev))
    } else {
        None
    }
}

/// Forward loop sinking each `cset r cc` past flag/`r`-neutral moves so it lands next to its `cmp-i r 0` test.
pub fn xa_be_a64_peep_pre_loop(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        if (al_eq(head(ins), sym("cset")) && pairp(tail(xs))) {
            let m = xa_be_a64_peep_cset_sink_scan(tail(xs), nth(1, ins), 4, None);
            if m.is_none() {
                xa_be_a64_peep_pre_loop(tail(xs), cons(ins, acc))
            } else {
                xa_be_a64_peep_pre_loop(tail(m), cons(ins, xa_append_fast(head(m), acc)))
            }
        } else {
            xa_be_a64_peep_pre_loop(tail(xs), cons(ins, acc))
        }
    }
}

/// True when `xs` contains an instruction with opcode `op` (zero-alloc prescan).
pub fn xa_be_a64_peep_has_op_p(xs: Val, op: Val) -> Val {
    if xs.is_none() {
        None
    } else if al_eq(head(head(xs)), op) {
        true
    } else {
        xa_be_a64_peep_has_op_p(tail(xs), op)
    }
}

/// Pre-peephole pass: sinks `cset` next to its `cmp-i #0` so the backward fusion folds `cset; cmp; csel/b.cc` (bool
/// boxing of `fcmp` results). Returns `ir` itself when it contains no `cset`.
pub fn xa_be_a64_peep_pre(ir: Val) -> Val {
    if al_truthy(&(xa_be_a64_peep_has_op_p(ir, sym("cset")))) {
        xa_be_a64_peep_pre_loop(ir, None)
    } else {
        ir
    }
}

/// True for the frame base registers whose slots are thread-private and never device memory (`x29`, `sp`).
pub fn xa_be_a64_peep_frame_base_p(b: Val) -> Val {
    ((b == 29) || (b == 31))
}

/// Rewrite for `str/stur xR, [fb, off]; ldr/ldur xR2, [fb, off]`: `'drop` (R2 = R), a `mov-rr R2 R`, or nil (no match).
pub fn xa_be_a64_peep_st_ld_rep(ins: Val, ins1: Val) -> Val {
    let op = head(ins);
    let op1 = head(ins1);
    if ((al_eq(op, sym("str-x")) || al_eq(op, sym("stur-x"))) &&
        (al_eq(op1, sym("ldr-x")) || al_eq(op1, sym("ldur-x"))) &&
        al_truthy(&(xa_be_a64_peep_frame_base_p(nth(2, ins)))) &&
        (nth(2, ins) == nth(2, ins1)) &&
        (nth(3, ins) == nth(3, ins1)) &&
        numberp(nth(1, ins)) &&
        numberp(nth(1, ins1)) &&
        (nth(1, ins) < 29) &&
        (nth(1, ins1) < 29)) {
        if (nth(1, ins) == nth(1, ins1)) {
            sym("drop")
        } else {
            vec![sym("mov-rr"), nth(1, ins1), nth(1, ins)]
        }
    } else {
        None
    }
}

/// True when `mov-rr d s` is dead because the very next instruction overwrites all of `d` without reading it.
pub fn xa_be_a64_peep_dead_mov_p(ins: Val, ins1: Val) -> Val {
    let d = nth(1, ins);
    let s = nth(2, ins);
    if numberp(d) {
        if numberp(s) {
            if (d < 29) {
                (if (s < 31) { xa_be_a64_peep_kills_gpr_p(ins1, d) } else { None })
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

/// Rewrite `cmp-i r 0; bcond cc L` (`eq`/`ne`/`lt`/`ge`/`ls`/`hi`) to `cbz`/`cbnz`/`tbnz #63`/`tbz #63` when flags are dead.
pub fn xa_be_a64_peep_cmp0_br(ins: Val, ins1: Val, rest: Val, flag_m: Val) -> Val {
    if (al_eq(head(ins), sym("cmp-i")) &&
        (nth(2, ins) == 0) &&
        numberp(nth(1, ins)) &&
        (nth(1, ins) < 31) &&
        al_eq(head(ins1), sym("bcond"))) {
        let r = nth(1, ins);
        let cc = nth(1, ins1);
        let tgt = nth(2, ins1);
        let br = (if ((cc == "eq") || (cc == "e") || (cc == "ls") || (cc == "be")) { vec![sym("cbz"), r, tgt] } else { (if ((cc == "ne") || (cc == "hi") || (cc == "a")) { vec![sym("cbnz"), r, tgt] } else { (if ((cc == "lt") || (cc == "l") || (cc == "mi")) { vec![sym("tbnz"), r, 63, tgt] } else { (if ((cc == "ge") || (cc == "pl")) { vec![sym("tbz"), r, 63, tgt] } else { None }) }) }) });
        if ((!br.is_none()) && al_truthy(&(xa_be_a64_peep_flags_dead_both_p(rest, tgt, flag_m)))) {
            br
        } else {
            None
        }
    } else {
        None
    }
}

/// Map a non-flag-setting add/sub opcode to its flag-setting `adds`/`subs` counterpart, or nil.
// local
fn xa_be_a64_peep_to_alus(op: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("add-i") {
        sym("adds-i")
    } else if __xar_case_k == sym("sub-i") {
        sym("subs-i")
    } else if __xar_case_k == sym("add-i12") {
        sym("adds-i12")
    } else if __xar_case_k == sym("sub-i12") {
        sym("subs-i12")
    } else if __xar_case_k == sym("add-r") {
        sym("adds-r")
    } else if __xar_case_k == sym("sub-r") {
        sym("subs-r")
    } else {
        None
    }
}

/// True when ARMv8 condition `cc` depends strictly on Z and/or N flags (never C or V), exact for `adds`/`subs` vs `cmp #0`.
// local
fn xa_be_a64_peep_zn_cc_p(cc: Val) -> Val {
    ((cc == "eq") || ((cc == "e") || ((cc == "ne") || ((cc == "mi") || (cc == "pl")))))
}

/// Try folding `(add/sub d rn x); (cmp-i d 0); <Z/N-only cset/csel/csinc/csinv/csneg or b.mi/b.pl>` into `adds`/`subs`.
// local
fn xa_be_a64_peep_fold_alus(ins: Val, ins1: Val, rest: Val, flag_m: Val) -> Val {
    let sop = xa_be_a64_peep_to_alus(head(ins));
    if (sop.is_none() ||
        (!pairp(rest)) ||
        (!(al_eq(head(ins1), sym("cmp-i")))) ||
        (!(nth(2, ins1) == 0))) {
        None
    } else {
        let d = nth(1, ins);
        let rn = nth(2, ins);
        let ins2 = head(rest);
        let op2 = head(ins2);
        if ((!numberp(d)) ||
            (d < 0) ||
            (d >= 31) ||
            (!numberp(rn)) ||
            (rn < 0) ||
            (rn >= 31) ||
            ((al_eq(head(ins), sym("add-r")) || al_eq(head(ins), sym("sub-r"))) &&
                ((!(numberp(nth(3, ins)))) || (nth(3, ins) >= 31))) ||
            (!(nth(1, ins1) == d))) {
            None
        } else if (al_eq(op2, sym("bcond")) &&
            ((nth(1, ins2) == "mi") || (nth(1, ins2) == "pl")) &&
            al_truthy(&(xa_be_a64_peep_flags_dead_both_p(tail(rest), nth(2, ins2), flag_m)))) {
            cons(cons(sop, tail(ins)), rest)
        } else if ((al_eq(op2, sym("cset")) ||
                al_eq(op2, sym("csel")) ||
                al_eq(op2, sym("csinc")) ||
                al_eq(op2, sym("csinv")) ||
                al_eq(op2, sym("csneg"))) &&
            al_truthy(&(xa_be_a64_peep_zn_cc_p((if al_eq(op2, sym("cset")) { nth(2, ins2) } else { nth(4, ins2) })))) &&
            al_truthy(&(xa_be_a64_peep_flags_dead_next_p(tail(rest), flag_m, 16)))) {
            cons(cons(sop, tail(ins)), rest)
        } else {
            None
        }
    }
}

/// Emit 1-insn single-bit extract `(and-bm dst rn 0 0)` (bit 0) or `(ubfm dst rn bit bit)` (bits 1..63).
// local
fn xa_be_a64_peep_bit_extract(dst: Val, rn: Val, bit: Val) -> Val {
    if (bit == 0) {
        vec![sym("and-bm"), dst, rn, 0, 0]
    } else {
        vec![sym("ubfm"), dst, rn, bit, bit]
    }
}

/// Fold single-bit `and-bm d rn immr 0; cmp-i d 0; (b.eq/ne | cset ne)` when `d` and flags are dead, or return nil.
/// On the `bcond` arm, require `d == 16` and `x16-ok-p` so `d` is proven dead across both fallthrough and branch target.
// local
fn xa_be_a64_peep_fold_and_bit(ins: Val, ins1: Val, rest: Val, flag_m: Val, x16_ok_p: Val) -> Val {
    if (!(al_eq(head(ins), sym("and-bm")) &&
        (nth(4, ins) == 0) &&
        (nth(1, ins) < 31) &&
        (nth(2, ins) < 31) &&
        al_eq(head(ins1), sym("cmp-i")) &&
        (nth(1, ins1) == nth(1, ins)) &&
        (nth(2, ins1) == 0) &&
        pairp(rest))) {
        None
    } else {
        let d = nth(1, ins);
        let rn = nth(2, ins);
        let bit = (al_wrap((64 - nth(3, ins))) & 63);
        let ins2 = head(rest);
        let op2 = head(ins2);
        let tail_2 = tail(rest);
        if (al_eq(op2, sym("bcond")) &&
            ((nth(1, ins2) == "eq") || (nth(1, ins2) == "e") || (nth(1, ins2) == "ne")) &&
            al_truthy(&(xa_be_a64_peep_flags_dead_both_p(tail_2, nth(2, ins2), flag_m))) &&
            (d == 16) &&
            al_truthy(&(x16_ok_p)) &&
            al_truthy(&(xa_be_a64_peep_gpr_dead_in_p(tail_2, 16, 8)))) {
            cons(
                vec![(if (nth(1, ins2) == "ne") { sym("tbnz") } else { sym("tbz") }), rn, bit, nth(2, ins2)],
                tail_2
            )
        } else if (al_eq(op2, sym("cset")) &&
            (nth(2, ins2) == "ne") &&
            (nth(1, ins2) < 31) &&
            ((nth(1, ins2) == d) || al_truthy(&(xa_be_a64_peep_gpr_dead_in_p(tail_2, d, 8)))) &&
            al_truthy(&(xa_be_a64_peep_flags_dead_next_p(tail_2, flag_m, 16)))) {
            cons(xa_be_a64_peep_bit_extract(nth(1, ins2), rn, bit), tail_2)
        } else {
            None
        }
    }
}

/// Advance intra-block GPR copy-equivalence alist `copy-m` across one emitted post-RA instruction.
// local
fn xa_be_a64_peep_post_cp_step(ins: Val, copy_m: Val) -> Val {
    let op = head(ins);
    if al_eq(op, sym("mov-rr")) {
        let d = nth(1, ins);
        let s = nth(2, ins);
        if ((d < 31) && (s < 31)) {
            cons(
                cons(d, s),
                (if copy_m.is_none() { None } else { xa_be_a64_peep_al_del_copy(d, copy_m, None) })
            )
        } else {
            None
        }
    } else if copy_m.is_none() {
        None
    } else if al_eq(op, sym("stp-pre")) {
        let rn = nth(3, ins);
        if (rn < 31) {
            xa_be_a64_peep_al_del_copy(rn, copy_m, None)
        } else {
            copy_m
        }
    } else if al_truthy(&({
        let __xar_case_k = op;
        if __xar_case_k == sym("cmp-i") || __xar_case_k == sym("cmn-i") || __xar_case_k == sym("cmp-i12") || __xar_case_k == sym("cmn-i12") || __xar_case_k == sym("cmp-r") || __xar_case_k == sym("cmp-sp") || __xar_case_k == sym("cmp-r-asr63") || __xar_case_k == sym("cmp-r-lsl") || __xar_case_k == sym("cmp-r-lsr") || __xar_case_k == sym("cmp-r-asr") || __xar_case_k == sym("ccmp-i") || __xar_case_k == sym("tst-bm") || __xar_case_k == sym("tst-bm0") || __xar_case_k == sym("tst-r") || __xar_case_k == sym("tst-r-lsl") || __xar_case_k == sym("tst-r-lsr") || __xar_case_k == sym("tst-r-asr") || __xar_case_k == sym("bcond") || __xar_case_k == sym("bcond-far") || __xar_case_k == sym("cbz") || __xar_case_k == sym("cbz-far") || __xar_case_k == sym("cbnz") || __xar_case_k == sym("cbnz-far") || __xar_case_k == sym("tbz") || __xar_case_k == sym("tbz-far") || __xar_case_k == sym("tbnz") || __xar_case_k == sym("tbnz-far") || __xar_case_k == sym("str-x") || __xar_case_k == sym("stur-x") || __xar_case_k == sym("str-w") || __xar_case_k == sym("stur-w") || __xar_case_k == sym("str-h") || __xar_case_k == sym("stur-h") || __xar_case_k == sym("str-b") || __xar_case_k == sym("stur-b") || __xar_case_k == sym("str-rx") || __xar_case_k == sym("str-rw") || __xar_case_k == sym("str-rh") || __xar_case_k == sym("str-rb") || __xar_case_k == sym("str-d") || __xar_case_k == sym("stur-d") || __xar_case_k == sym("str-s") || __xar_case_k == sym("stur-s") || __xar_case_k == sym("str-q") || __xar_case_k == sym("stur-q") || __xar_case_k == sym("str-rd") || __xar_case_k == sym("str-rs") || __xar_case_k == sym("str-rq") || __xar_case_k == sym("ldr-d") || __xar_case_k == sym("ldur-d") || __xar_case_k == sym("ldr-s") || __xar_case_k == sym("ldur-s") || __xar_case_k == sym("ldr-q") || __xar_case_k == sym("ldur-q") || __xar_case_k == sym("ldr-rd") || __xar_case_k == sym("ldr-rs") || __xar_case_k == sym("ldr-rq") || __xar_case_k == sym("stp-off") || __xar_case_k == sym("stp-d-off") || __xar_case_k == sym("ldp-d-off") || __xar_case_k == sym("stp-q-off") || __xar_case_k == sym("ldp-q-off") || __xar_case_k == sym("fcmp-d") || __xar_case_k == sym("fcmp-s") || __xar_case_k == sym("fadd-d") || __xar_case_k == sym("fsub-d") || __xar_case_k == sym("fmul-d") || __xar_case_k == sym("fdiv-d") || __xar_case_k == sym("fsqrt-d") || __xar_case_k == sym("frintm-d") || __xar_case_k == sym("frintp-d") || __xar_case_k == sym("frintz-d") || __xar_case_k == sym("fmadd-d") || __xar_case_k == sym("fmsub-d") || __xar_case_k == sym("fcsel-d") || __xar_case_k == sym("fmov-dd") || __xar_case_k == sym("fmov-di") || __xar_case_k == sym("fmov-dx") || __xar_case_k == sym("scvtf-dx") || __xar_case_k == sym("fadd-s") || __xar_case_k == sym("fsub-s") || __xar_case_k == sym("fmul-s") || __xar_case_k == sym("fdiv-s") || __xar_case_k == sym("fsqrt-s") || __xar_case_k == sym("fmadd-s") || __xar_case_k == sym("fmsub-s") || __xar_case_k == sym("fmov-ss") || __xar_case_k == sym("fmov-sx") || __xar_case_k == sym("fcvt-ds") || __xar_case_k == sym("fcvt-sd") || __xar_case_k == sym("fcvt-sh") || __xar_case_k == sym("fcvt-hs") || __xar_case_k == sym("v-mov") || __xar_case_k == sym("v-movi0") || __xar_case_k == sym("v-add") || __xar_case_k == sym("v-sub") || __xar_case_k == sym("v-mul") || __xar_case_k == sym("v-mla") || __xar_case_k == sym("v-smin") || __xar_case_k == sym("v-smax") || __xar_case_k == sym("v-cmeq") || __xar_case_k == sym("v-cmgt") || __xar_case_k == sym("v-fadd") || __xar_case_k == sym("v-fsub") || __xar_case_k == sym("v-fmul") || __xar_case_k == sym("v-fdiv") || __xar_case_k == sym("v-fsqrt") || __xar_case_k == sym("v-fmla") || __xar_case_k == sym("v-fmls") || __xar_case_k == sym("v-fcmeq") || __xar_case_k == sym("v-fcmgt") || __xar_case_k == sym("v-orr") || __xar_case_k == sym("v-and") || __xar_case_k == sym("v-eor") || __xar_case_k == sym("v-bsl") || __xar_case_k == sym("v-ushr") || __xar_case_k == sym("v-usra") || __xar_case_k == sym("v-addv") || __xar_case_k == sym("v-sminv") || __xar_case_k == sym("v-smaxv") || __xar_case_k == sym("v-dup-gpr") || __xar_case_k == sym("v-dup-elt") || __xar_case_k == sym("nop") || __xar_case_k == sym("yield") || __xar_case_k == sym("clrex") || __xar_case_k == sym("dmb-ish") || __xar_case_k == sym("dmb-osh") || __xar_case_k == sym("dmb-ishld") || __xar_case_k == sym("dmb-oshld") || __xar_case_k == sym("dsb-ish") || __xar_case_k == sym("dsb-ishst") || __xar_case_k == sym("dsb-sy") || __xar_case_k == sym("isb") {
            true
        } else {
            None
        }
    })) {
        copy_m
    } else if al_eq(op, sym("ldp-off")) {
        let cm1 = xa_be_a64_peep_al_del_copy(nth(1, ins), copy_m, None);
        if cm1.is_none() {
            None
        } else {
            xa_be_a64_peep_al_del_copy(nth(2, ins), cm1, None)
        }
    } else if al_eq(op, sym("adr-str-x")) {
        xa_be_a64_peep_al_del_copy(nth(2, ins), copy_m, None)
    } else if al_truthy(&(xa_be_a64_peep_single_gpr_def_p(op))) {
        let d = nth(1, ins);
        if (d < 31) {
            xa_be_a64_peep_al_del_copy(d, copy_m, None)
        } else {
            None
        }
    } else {
        None
    }
}

/// Unscale narrow-load tagged-shift roundtrip `(load32/16/8 d ...); (ubfm d d 61 60); (add-i/sub-i d d 8*K); (sbfm d d 3 63)`
/// into `(load d ...); (add-i/sub-i d d K)` (exact: 32-bit/narrow values cannot overflow bit 63 under `lsl #3 + imm12`).
// local
fn xa_be_a64_peep_unscale_narrow(ins: Val, rest: Val) -> Val {
    let op = head(ins);
    if (!(al_truthy(&({
            let __xar_case_k = op;
            if __xar_case_k == sym("ldrsw-x") || __xar_case_k == sym("ldursw-x") || __xar_case_k == sym("ldrsw-rx") || __xar_case_k == sym("ldr-w") || __xar_case_k == sym("ldur-w") || __xar_case_k == sym("ldr-rw") || __xar_case_k == sym("ldr-h") || __xar_case_k == sym("ldur-h") || __xar_case_k == sym("ldr-rh") || __xar_case_k == sym("ldrsh-x") || __xar_case_k == sym("ldursh-x") || __xar_case_k == sym("ldrsh-rx") || __xar_case_k == sym("ldr-b") || __xar_case_k == sym("ldur-b") || __xar_case_k == sym("ldr-rb") || __xar_case_k == sym("ldrsb-x") || __xar_case_k == sym("ldursb-x") || __xar_case_k == sym("ldrsb-rx") {
                true
            } else {
                None
            }
        })) &&
        pairp(rest) &&
        pairp(tail(rest)) &&
        pairp(tail(tail(rest))))) {
        None
    } else {
        let d = nth(1, ins);
        let i1 = nth(0, rest);
        let i2 = nth(1, rest);
        let i3 = nth(2, rest);
        if (numberp(d) &&
            (d < 29) &&
            (i1 == vec![sym("ubfm"), d, d, 61, 60]) &&
            (al_eq(head(i2), sym("add-i")) || al_eq(head(i2), sym("sub-i"))) &&
            (nth(1, i2) == d) &&
            (nth(2, i2) == d) &&
            numberp(nth(3, i2)) &&
            ((nth(3, i2) & 7) == 0) &&
            (i3 == vec![sym("sbfm"), d, d, 3, 63])) {
            let k = (nth(3, i2) >> 3);
            let tail_2 = tail(tail(tail(rest)));
            if (k == 0) {
                cons(ins, tail_2)
            } else {
                cons(ins, cons(vec![head(i2), d, d, k], tail_2))
            }
        } else {
            None
        }
    }
}

/// Forward post-RA rewrite loop over final IR: unref-label drop, copy-redundant/self/dead/folded moves, 1-step retarget,
/// frame reload forwarding, branch inversion, `cbz`/`cbnz`/`tbz`/`tbnz`, range/swidth/select/adds/mul-add/shift-ALU.
// local
fn xa_be_a64_peep_post_loop_ex(xs: Val, ref_m: Val, flag_m: Val, back_m: Val, x16_ok_p: Val, copy_m: Val, acc: Val, chg: Val) -> Val {
    if xs.is_none() {
        cons(chg, reverse(acc))
    } else {
        let ins = head(xs);
        let op = head(ins);
        let rest = tail(xs);
        let ins1 = (if pairp(rest) { head(rest) } else { None });
        if (al_eq(op, sym("lbl")) &&
            (!ref_m.is_none()) &&
            al_truthy(&(xa_be_a64_peep_local_lbl_p(head(tail(ins))))) &&
            (!ref_m.contains_key(head(tail(ins))))) {
            xa_be_a64_peep_post_loop_ex(rest, ref_m, flag_m, back_m, x16_ok_p, copy_m, acc, true)
        } else if (al_eq(op, sym("mov-rr")) && (nth(1, ins) == nth(2, ins))) {
            xa_be_a64_peep_post_loop_ex(rest, ref_m, flag_m, back_m, x16_ok_p, copy_m, acc, true)
        } else if (al_eq(op, sym("mov-rr")) &&
            (nth(1, ins) < 31) &&
            (nth(2, ins) < 31) &&
            (!copy_m.is_none()) &&
            al_truthy(&({
                let c1 = xa_be_a64_peep_al_get(nth(1, ins), copy_m);
                let c2 = xa_be_a64_peep_al_get(nth(2, ins), copy_m);
                (((!c1.is_none()) && (c1 == nth(2, ins))) || ((!c2.is_none()) && (c2 == nth(1, ins))))
            }))) {
            xa_be_a64_peep_post_loop_ex(rest, ref_m, flag_m, back_m, x16_ok_p, copy_m, acc, true)
        } else if (al_eq(op, sym("mov-rr")) && pairp(ins1) && al_truthy(&(xa_be_a64_peep_dead_mov_p(ins, ins1)))) {
            xa_be_a64_peep_post_loop_ex(rest, ref_m, flag_m, back_m, x16_ok_p, copy_m, acc, true)
        } else if (al_eq(op, sym("mov-rr")) &&
            pairp(ins1) &&
            (nth(1, ins) < 31) &&
            (nth(2, ins) < 31) &&
            (!(nth(1, ins) == 29)) &&
            (!(nth(1, ins) == 9)) &&
            (!(nth(1, ins) == nth(2, ins))) &&
            al_truthy(&({
                let fmo = al_or(
                    xa_be_a64_peep_fold_mov_op(nth(1, ins), nth(2, ins), ins1),
                    || xa_be_a64_peep_fold_mov_mem(nth(1, ins), nth(2, ins), ins1, tail(rest))
                );
                (!fmo.is_none())
            }))) {
            let fmo = al_or(
                xa_be_a64_peep_fold_mov_op(nth(1, ins), nth(2, ins), ins1),
                || xa_be_a64_peep_fold_mov_mem(nth(1, ins), nth(2, ins), ins1, tail(rest))
            );
            xa_be_a64_peep_post_loop_ex(cons(fmo, tail(rest)), ref_m, flag_m, back_m, x16_ok_p, copy_m, acc, true)
        } else if ins1.is_none() {
            xa_be_a64_peep_post_loop_ex(rest, ref_m, flag_m, back_m, x16_ok_p, xa_be_a64_peep_post_cp_step(ins, copy_m), cons(ins, acc), chg)
        } else if (al_eq(op, sym("movz")) &&
            (nth(1, ins) == 16) &&
            (nth(2, ins) == 0) &&
            (nth(3, ins) == 0) &&
            (al_eq(head(ins1), sym("str-x")) || al_eq(head(ins1), sym("stur-x"))) &&
            (nth(1, ins1) == 16) &&
            (!(nth(2, ins1) == 16)) &&
            al_truthy(&(xa_be_a64_peep_gpr_dead_in_p(tail(rest), 16, 8)))) {
            xa_be_a64_peep_post_loop_ex(cons(vec![head(ins1), 31, nth(2, ins1), nth(3, ins1)], tail(rest)), ref_m, flag_m, back_m, x16_ok_p, copy_m, acc, true)
        } else if ((al_eq(op, sym("orr-bm")) || al_eq(op, sym("movn"))) &&
            (!flag_m.is_none()) &&
            (!((xa_be_a64_peep_fold_swidth_range(ins, rest, flag_m, x16_ok_p, None)).is_none()))) {
            xa_be_a64_peep_post_loop_ex(xa_be_a64_peep_fold_swidth_range(ins, rest, flag_m, x16_ok_p, None), ref_m, flag_m, back_m, x16_ok_p, copy_m, acc, true)
        } else if (al_eq(op, sym("b")) && al_truthy(&(xa_be_a64_peep_leading_lbl_p(rest, head(tail(ins)))))) {
            xa_be_a64_peep_post_loop_ex(rest, ref_m, flag_m, back_m, x16_ok_p, copy_m, acc, true)
        } else if (al_eq(op, sym("bcond")) ||
            al_eq(op, sym("cbz")) ||
            al_eq(op, sym("cbnz")) ||
            al_eq(op, sym("tbz")) ||
            al_eq(op, sym("tbnz"))) {
            let tgt = xa_be_a64_peep_br_tgt(ins);
            let sel = if ref_m.is_none() {
                None
            } else {
                xa_be_a64_peep_fold_select_ex(ins, rest, tgt, ref_m, back_m, flag_m, x16_ok_p)
            };
            let tbr = if ((!sel.is_none()) || flag_m.is_none()) {
                None
            } else {
                xa_be_a64_peep_fold_tbnz63_range(ins, rest, ref_m, flag_m, None)
            };
            let ccmp = if (sel.is_none() && tbr.is_none() && al_eq(op, sym("bcond")) && (!flag_m.is_none())) {
                xa_be_a64_peep_fold_ccmp(ins, rest, flag_m, None)
            } else {
                None
            };
            let td = if (sel.is_none() && tbr.is_none() && ccmp.is_none() && (!ref_m.is_none())) {
                xa_be_a64_peep_fold_tail_diamond(ins, rest, tgt, ref_m, back_m)
            } else {
                None
            };
            if (!sel.is_none()) {
                xa_be_a64_peep_post_loop_ex(xa_append_fast(head(sel), tail(sel)), ref_m, flag_m, back_m, x16_ok_p, copy_m, acc, true)
            } else if (!tbr.is_none()) {
                xa_be_a64_peep_post_loop_ex(tbr, ref_m, flag_m, back_m, x16_ok_p, copy_m, acc, true)
            } else if (!ccmp.is_none()) {
                xa_be_a64_peep_post_loop_ex(ccmp, ref_m, flag_m, back_m, x16_ok_p, copy_m, acc, true)
            } else if (!td.is_none()) {
                xa_be_a64_peep_post_loop_ex(td, ref_m, flag_m, back_m, x16_ok_p, copy_m, acc, true)
            } else if al_truthy(&(xa_be_a64_peep_leading_lbl_p(rest, tgt))) {
                xa_be_a64_peep_post_loop_ex(rest, ref_m, flag_m, back_m, x16_ok_p, copy_m, acc, true)
            } else if (al_eq(head(ins1), sym("b")) &&
                al_truthy(&(xa_be_a64_peep_leading_lbl_p(tail(rest), tgt))) &&
                (!((xa_be_a64_peep_invert_br(ins, head(tail(ins1)))).is_none()))) {
                let inv = xa_be_a64_peep_invert_br(ins, head(tail(ins1)));
                xa_be_a64_peep_post_loop_ex(cons(inv, tail(rest)), ref_m, flag_m, back_m, x16_ok_p, copy_m, acc, true)
            } else {
                xa_be_a64_peep_post_loop_ex(rest, ref_m, flag_m, back_m, x16_ok_p, copy_m, cons(ins, acc), chg)
            }
        } else if (al_eq(op, sym("str-x")) || al_eq(op, sym("stur-x"))) {
            let rep = xa_be_a64_peep_st_ld_rep(ins, ins1);
            if rep.is_none() {
                xa_be_a64_peep_post_loop_ex(rest, ref_m, flag_m, back_m, x16_ok_p, copy_m, cons(ins, acc), chg)
            } else if al_eq(rep, sym("drop")) {
                xa_be_a64_peep_post_loop_ex(tail(rest), ref_m, flag_m, back_m, x16_ok_p, copy_m, cons(ins, acc), true)
            } else {
                xa_be_a64_peep_post_loop_ex(cons(rep, tail(rest)), ref_m, flag_m, back_m, x16_ok_p, copy_m, cons(ins, acc), true)
            }
        } else if (al_eq(op, sym("cmp-i")) && (!flag_m.is_none())) {
            let fz = xa_be_a64_peep_cmp0_br(ins, ins1, tail(rest), flag_m);
            let rng = if fz.is_none() {
                xa_be_a64_peep_fold_range_cm(nth(1, ins), nth(2, ins), rest, ref_m, flag_m, x16_ok_p, None)
            } else {
                None
            };
            let c1b = if (fz.is_none() && rng.is_none()) {
                xa_be_a64_peep_fold_cmp_1bit(nth(1, ins), nth(2, ins), rest, flag_m, x16_ok_p, None)
            } else {
                None
            };
            if (!fz.is_none()) {
                xa_be_a64_peep_post_loop_ex(cons(fz, tail(rest)), ref_m, flag_m, back_m, x16_ok_p, copy_m, acc, true)
            } else if (!rng.is_none()) {
                xa_be_a64_peep_post_loop_ex(rng, ref_m, flag_m, back_m, x16_ok_p, copy_m, acc, true)
            } else if (!c1b.is_none()) {
                xa_be_a64_peep_post_loop_ex(c1b, ref_m, flag_m, back_m, x16_ok_p, copy_m, acc, true)
            } else if ((nth(2, ins) == 0) &&
                (nth(1, ins) < 31) &&
                al_eq(head(ins1), sym("cset")) &&
                (nth(1, ins1) < 31) &&
                ((nth(2, ins1) == "lt") || (nth(2, ins1) == "l") || (nth(2, ins1) == "mi")) &&
                al_truthy(&(xa_be_a64_peep_flags_dead_next_p(tail(rest), flag_m, 16)))) {
                xa_be_a64_peep_post_loop_ex(tail(rest), ref_m, flag_m, back_m, x16_ok_p, xa_be_a64_peep_post_cp_step(vec![sym("ubfm"), nth(1, ins1), nth(1, ins), 63, 63], copy_m), cons(vec![sym("ubfm"), nth(1, ins1), nth(1, ins), 63, 63], acc), true)
            } else {
                xa_be_a64_peep_post_loop_ex(rest, ref_m, flag_m, back_m, x16_ok_p, copy_m, cons(ins, acc), chg)
            }
        } else if (al_eq(op, sym("csel")) && (nth(2, ins) == nth(3, ins)) && (nth(1, ins) < 29)) {
            let d = nth(1, ins);
            let s = nth(2, ins);
            xa_be_a64_peep_post_loop_ex((if (s == 31) { cons(vec![sym("movz"), d, 0, 0], rest) } else { (if (d == s) { rest } else { cons(vec![sym("mov-rr"), d, s], rest) }) }), ref_m, flag_m, back_m, x16_ok_p, copy_m, acc, true)
        } else if ((al_eq(op, sym("orr-r")) ||
                al_eq(op, sym("and-r")) ||
                al_eq(op, sym("eor-r")) ||
                al_eq(op, sym("sub-r"))) &&
            (nth(2, ins) == nth(3, ins)) &&
            (nth(1, ins) < 29) &&
            (nth(2, ins) < 31)) {
            let d = nth(1, ins);
            let s = nth(2, ins);
            xa_be_a64_peep_post_loop_ex((if (al_eq(op, sym("eor-r")) || al_eq(op, sym("sub-r"))) { cons(vec![sym("movz"), d, 0, 0], rest) } else { (if (d == s) { rest } else { cons(vec![sym("mov-rr"), d, s], rest) }) }), ref_m, flag_m, back_m, x16_ok_p, copy_m, acc, true)
        } else if (al_eq(op, sym("tst-bm")) && (nth(3, ins) == 0) && (nth(1, ins) < 31) && (!flag_m.is_none())) {
            let bit = (al_wrap((64 - nth(2, ins))) & 63);
            if (al_eq(head(ins1), sym("bcond")) &&
                ((nth(1, ins1) == "eq") || (nth(1, ins1) == "e") || (nth(1, ins1) == "ne")) &&
                al_truthy(&(xa_be_a64_peep_flags_dead_both_p(tail(rest), nth(2, ins1), flag_m)))) {
                xa_be_a64_peep_post_loop_ex(cons(
                    vec![
                        (if (nth(1, ins1) == "ne") { sym("tbnz") } else { sym("tbz") }),
                        nth(1, ins),
                        bit,
                        nth(2, ins1)
                    ],
                    tail(rest)
                ), ref_m, flag_m, back_m, x16_ok_p, copy_m, acc, true)
            } else if (al_eq(head(ins1), sym("cset")) &&
                (nth(2, ins1) == "ne") &&
                (nth(1, ins1) < 31) &&
                al_truthy(&(xa_be_a64_peep_flags_dead_next_p(tail(rest), flag_m, 16)))) {
                let be = xa_be_a64_peep_bit_extract(nth(1, ins1), nth(1, ins), bit);
                xa_be_a64_peep_post_loop_ex(tail(rest), ref_m, flag_m, back_m, x16_ok_p, xa_be_a64_peep_post_cp_step(be, copy_m), cons(be, acc), true)
            } else {
                xa_be_a64_peep_post_loop_ex(rest, ref_m, flag_m, back_m, x16_ok_p, copy_m, cons(ins, acc), chg)
            }
        } else if (al_eq(op, sym("and-bm")) &&
            (!flag_m.is_none()) &&
            (!((xa_be_a64_peep_fold_and_bit(ins, ins1, tail(rest), flag_m, x16_ok_p)).is_none()))) {
            xa_be_a64_peep_post_loop_ex(xa_be_a64_peep_fold_and_bit(ins, ins1, tail(rest), flag_m, x16_ok_p), ref_m, flag_m, back_m, x16_ok_p, copy_m, acc, true)
        } else if ((!flag_m.is_none()) &&
            (!xa_be_a64_peep_to_alus(op).is_none()) &&
            (!((xa_be_a64_peep_fold_alus(ins, ins1, tail(rest), flag_m)).is_none()))) {
            xa_be_a64_peep_post_loop_ex(xa_be_a64_peep_fold_alus(ins, ins1, tail(rest), flag_m), ref_m, flag_m, back_m, x16_ok_p, copy_m, acc, true)
        } else if (al_eq(op, sym("mul")) &&
            (!((xa_be_a64_peep_fold_mul_add_ex(ins, ins1, tail(rest))).is_none()))) {
            xa_be_a64_peep_post_loop_ex(cons(xa_be_a64_peep_fold_mul_add_ex(ins, ins1, tail(rest)), tail(rest)), ref_m, flag_m, back_m, x16_ok_p, copy_m, acc, true)
        } else if ((al_eq(op, sym("ubfm")) || al_eq(op, sym("sbfm"))) &&
            (!((xa_be_a64_peep_fold_shift_alu_ex(ins, ins1, tail(rest))).is_none()))) {
            xa_be_a64_peep_post_loop_ex(cons(xa_be_a64_peep_fold_shift_alu_ex(ins, ins1, tail(rest)), tail(rest)), ref_m, flag_m, back_m, x16_ok_p, copy_m, acc, true)
        } else if (!((xa_be_a64_peep_unscale_narrow(ins, rest)).is_none())) {
            xa_be_a64_peep_post_loop_ex(xa_be_a64_peep_unscale_narrow(ins, rest), ref_m, flag_m, back_m, x16_ok_p, copy_m, acc, true)
        } else if ((!(al_eq(op, sym("movk")))) &&
            al_truthy(&(xa_be_a64_peep_single_gpr_def_p(op))) &&
            (!((xa_be_a64_peep_try_retarget(ins, rest)).is_none()))) {
            xa_be_a64_peep_post_loop_ex(cons(xa_be_a64_peep_try_retarget(ins, rest), tail(rest)), ref_m, flag_m, back_m, x16_ok_p, copy_m, acc, true)
        } else {
            xa_be_a64_peep_post_loop_ex(rest, ref_m, flag_m, back_m, x16_ok_p, xa_be_a64_peep_post_cp_step(ins, copy_m), cons(ins, acc), chg)
        }
    }
}

/// Backward-compatible wrapper around `xa-be-a64-peep-post-loop-ex`.
pub fn xa_be_a64_peep_post_loop(xs: Val, flag_m: Val, acc: Val) -> Val {
    tail(xa_be_a64_peep_post_loop_ex(xs, None, flag_m, HashMap::new(), None, None, acc, None))
}

/// True when `xs` holds any late branch, compare, bit-test, `adds`/`subs`, `mul-add`, or shift-ALU opportunity.
pub fn xa_be_a64_peep_has_cmp0_br_p(xs: Val) -> Val {
    if (xs.is_none() || tail(xs).is_none()) {
        None
    } else if al_truthy(&({
        let ins = head(xs);
        let ins1 = head(tail(xs));
        let op = head(ins);
        let op1 = head(ins1);
        (
            (al_eq(op, sym("cmp-i")) && (al_eq(op1, sym("bcond")) || al_eq(op1, sym("cset")))) ||
            (
                (
                    al_eq(op, sym("tst-bm")) &&
                    ((nth(3, ins) == 0) && (al_eq(op1, sym("bcond")) || al_eq(op1, sym("cset"))))
                ) ||
                (
                    (al_eq(op, sym("and-bm")) && ((nth(4, ins) == 0) && al_eq(op1, sym("cmp-i")))) ||
                    (
                        (
                            (al_eq(op, sym("orr-bm")) || al_eq(op, sym("movn"))) &&
                            ((nth(1, ins) == 16) && al_eq(op1, sym("cmp-r")))
                        ) ||
                        (
                            ((!xa_be_a64_peep_to_alus(op).is_none()) && (al_eq(op1, sym("cmp-i")) && (nth(2, ins1) == 0))) ||
                            (
                                (al_eq(op, sym("b")) && (al_eq(op1, sym("lbl")) && (head(tail(ins)) == head(tail(ins1))))) ||
                                (
                                    al_eq(op, sym("bcond")) ||
                                    (
                                        al_eq(op, sym("cbz")) ||
                                        (al_eq(op, sym("cbnz")) || (al_eq(op, sym("tbz")) || al_eq(op, sym("tbnz"))))
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    })) {
        true
    } else {
        xa_be_a64_peep_has_cmp0_br_p(tail(xs))
    }
}

/// True when `xs` holds a self/dead/foldable move, zero-store, retargetable op, `mul-add`, shift-ALU, or frame reload pair.
pub fn xa_be_a64_peep_has_mov_st_p(xs: Val) -> Val {
    if (xs.is_none() || tail(xs).is_none()) {
        None
    } else if al_truthy(&({
        let ins = head(xs);
        let ins1 = head(tail(xs));
        let op = head(ins);
        if al_eq(op, sym("mov-rr")) {
            true
        } else if (al_eq(op, sym("movz")) &&
            (nth(1, ins) == 16) &&
            (nth(2, ins) == 0) &&
            (nth(3, ins) == 0) &&
            (al_eq(head(ins1), sym("str-x")) || al_eq(head(ins1), sym("stur-x")))) {
            true
        } else if (al_eq(op, sym("str-x")) || al_eq(op, sym("stur-x"))) {
            (!((xa_be_a64_peep_st_ld_rep(ins, ins1)).is_none()))
        } else if al_eq(op, sym("mul")) {
            (al_eq(head(ins1), sym("add-r")) || al_eq(head(ins1), sym("sub-r")))
        } else if (al_eq(op, sym("csel")) && (nth(2, ins) == nth(3, ins))) {
            true
        } else if ((al_eq(op, sym("orr-r")) ||
                al_eq(op, sym("and-r")) ||
                al_eq(op, sym("eor-r")) ||
                al_eq(op, sym("sub-r"))) &&
            (nth(2, ins) == nth(3, ins))) {
            true
        } else if (al_eq(op, sym("ubfm")) || al_eq(op, sym("sbfm"))) {
            (!((xa_be_a64_peep_fold_shift_alu_ex(ins, ins1, tail(tail(xs)))).is_none()))
        } else {
            (if al_eq(head(ins1), sym("mov-rr")) { xa_be_a64_peep_single_gpr_def_p(op) } else { None })
        }
    })) {
        true
    } else {
        xa_be_a64_peep_has_mov_st_p(tail(xs))
    }
}

/// Run bounded fixpoint (`<= rem` passes, exiting immediately when unchanged) of `xa-be-a64-peep-post-loop-ex`.
// local
fn xa_be_a64_peep_post_fix(ir: Val, info: Val, rem: Val) -> Val {
    if (rem <= 0) {
        ir
    } else {
        let x16_ok = (if info.is_none() { None } else { (!(al_truthy(&(xa_be_a64_peep_x16_ue_p(ir, None))))) });
        let r = xa_be_a64_peep_post_loop_ex(ir, (if al_truthy(&(info)) { nth(0, info) } else { None }), (if al_truthy(&(info)) { nth(1, info) } else { None }), (if al_truthy(&(info)) { nth(3, info) } else { HashMap::new() }), x16_ok, None, None, None);
        if (!al_truthy(&(head(r)))) {
            ir
        } else {
            let ir2 = tail(r);
            let info2 = if ((rem > 1) && al_truthy(&(xa_be_a64_peep_has_cmp0_br_p(ir2)))) {
                xa_be_a64_peep_label_info_ex(
                    ir2,
                    HashMap::new(),
                    HashMap::new(),
                    HashMap::new(),
                    HashMap::new(),
                    HashMap::new()
                )
            } else {
                None
            };
            xa_be_a64_peep_post_fix(ir2, info2, al_wrap((rem - 1)))
        }
    }
}

/// Post-RA AArch64 peephole on a finished function IR list, run before LDP/STP pairing so new adjacencies pair:
/// deduplicates identical cold `(brk ...)` stubs, runs exact-liveness `cset`/`and-bit` + narrow-load `lsl #3` unscaling,
/// then runs a bounded fixpoint (`<= 4` passes) of late peepholes (copy-prop, retargets, reload forwarding, branch
/// inversion, `cbz`/`tbz`, `ccmp-i`, `adds`/`subs`, range/swidth/select/mul/shift).
pub fn xa_be_a64_peep_post(ir: Val) -> Val {
    let ir0 = xa_be_a64_peep_dedup_traps(ir);
    let live_p = xa_be_a64_peep_has_post_live_p(ir0);
    let br_p = (if al_truthy(&(live_p)) { live_p } else { xa_be_a64_peep_has_cmp0_br_p(ir0) });
    if ((!al_truthy(&(br_p))) && (!al_truthy(&(xa_be_a64_peep_has_mov_st_p(ir0))))) {
        ir0
    } else {
        let info0 = if al_truthy(&(br_p)) {
            xa_be_a64_peep_label_info_ex(
                ir0,
                HashMap::new(),
                HashMap::new(),
                HashMap::new(),
                HashMap::new(),
                HashMap::new()
            )
        } else {
            None
        };
        let ir1 = if al_truthy(&(live_p)) {
            xa_be_a64_peep_post_live_ex(ir0, nth(0, info0), nth(1, info0))
        } else {
            ir0
        };
        let info1 = if al_eq(ir1, ir0) {
            info0
        } else {
            xa_be_a64_peep_label_info_ex(
                ir1,
                HashMap::new(),
                HashMap::new(),
                HashMap::new(),
                HashMap::new(),
                HashMap::new()
            )
        };
        xa_be_a64_peep_post_fix(ir1, info1, 4)
    }
}

/// True when any integer operand in `args` equals `29` (x29) or `30` (x30), conservatively guarding leaf frame elision.
// local
fn xa_be_a64_peep_args_has_fp_lr_p(args: Val) -> Val {
    if args.is_none() {
        None
    } else if ((head(args) == 29) || (head(args) == 30)) {
        true
    } else {
        xa_be_a64_peep_args_has_fp_lr_p(tail(args))
    }
}

/// True when `ins` reads or writes `x29`, `x30`, or `sp` (register `31` in SP-bearing operand positions), or is a call/indirect jump.
// local
fn xa_be_a64_peep_leaf_unsafe_p(ins: Val) -> Val {
    let op = head(ins);
    if al_truthy(&({
        let __xar_case_k = op;
        if __xar_case_k == sym("lbl") || __xar_case_k == sym("b") || __xar_case_k == sym("bcond") || __xar_case_k == sym("bcond-far") || __xar_case_k == sym("ret") || __xar_case_k == sym("brk") || __xar_case_k == sym("nop") || __xar_case_k == sym("dmb-ish") {
            true
        } else {
            None
        }
    })) {
        None
    } else if al_truthy(&({
        let __xar_case_k = op;
        if __xar_case_k == sym("bl") || __xar_case_k == sym("blr") || __xar_case_k == sym("svc") || __xar_case_k == sym("br") {
            true
        } else {
            None
        }
    })) {
        true
    } else if al_truthy(&(xa_be_a64_chk_neg_fp_p(ins))) {
        true
    } else if al_truthy(&({
        let __xar_case_k = op;
        if __xar_case_k == sym("sub-i") || __xar_case_k == sym("add-i") || __xar_case_k == sym("sub-i12") || __xar_case_k == sym("add-i12") {
            ((nth(1, ins) == 31) || (nth(2, ins) == 31))
        } else if __xar_case_k == sym("ldr-x") || __xar_case_k == sym("ldur-x") || __xar_case_k == sym("str-x") || __xar_case_k == sym("stur-x") || __xar_case_k == sym("ldr-w") || __xar_case_k == sym("ldur-w") || __xar_case_k == sym("str-w") || __xar_case_k == sym("stur-w") || __xar_case_k == sym("ldr-h") || __xar_case_k == sym("ldur-h") || __xar_case_k == sym("str-h") || __xar_case_k == sym("stur-h") || __xar_case_k == sym("ldr-b") || __xar_case_k == sym("ldur-b") || __xar_case_k == sym("str-b") || __xar_case_k == sym("stur-b") || __xar_case_k == sym("ldr-d") || __xar_case_k == sym("ldur-d") || __xar_case_k == sym("str-d") || __xar_case_k == sym("stur-d") || __xar_case_k == sym("ldr-s") || __xar_case_k == sym("ldur-s") || __xar_case_k == sym("str-s") || __xar_case_k == sym("stur-s") || __xar_case_k == sym("ldr-q") || __xar_case_k == sym("ldur-q") || __xar_case_k == sym("str-q") || __xar_case_k == sym("stur-q") {
            (nth(2, ins) == 31)
        } else if __xar_case_k == sym("stp-off") || __xar_case_k == sym("ldp-off") || __xar_case_k == sym("stp-pre") || __xar_case_k == sym("ldp-post") || __xar_case_k == sym("stp-d-off") || __xar_case_k == sym("ldp-d-off") || __xar_case_k == sym("stp-q-off") || __xar_case_k == sym("ldp-q-off") {
            (nth(3, ins) == 31)
        } else if __xar_case_k == sym("mov-rr") {
            ((nth(1, ins) == 31) || (nth(2, ins) == 31))
        } else {
            None
        }
    })) {
        true
    } else {
        let __xar_case_k = op;
        if __xar_case_k == sym("movz") || __xar_case_k == sym("movn") || __xar_case_k == sym("movk") || __xar_case_k == sym("add-i") || __xar_case_k == sym("sub-i") || __xar_case_k == sym("add-i12") || __xar_case_k == sym("sub-i12") || __xar_case_k == sym("adds-i") || __xar_case_k == sym("subs-i") || __xar_case_k == sym("adds-i12") || __xar_case_k == sym("subs-i12") || __xar_case_k == sym("cmp-i") || __xar_case_k == sym("cmn-i") || __xar_case_k == sym("cmp-i12") || __xar_case_k == sym("cmn-i12") || __xar_case_k == sym("ubfm") || __xar_case_k == sym("sbfm") || __xar_case_k == sym("and-bm") || __xar_case_k == sym("and-bm0") || __xar_case_k == sym("orr-bm") || __xar_case_k == sym("orr-bm0") || __xar_case_k == sym("eor-bm") || __xar_case_k == sym("eor-bm0") || __xar_case_k == sym("tst-bm") || __xar_case_k == sym("tst-bm0") || __xar_case_k == sym("ror-i32") || __xar_case_k == sym("ror-i64") || __xar_case_k == sym("add-r-lsl") || __xar_case_k == sym("add-r-lsr") || __xar_case_k == sym("add-r-asr") || __xar_case_k == sym("sub-r-lsl") || __xar_case_k == sym("sub-r-lsr") || __xar_case_k == sym("sub-r-asr") || __xar_case_k == sym("and-r-lsl") || __xar_case_k == sym("and-r-lsr") || __xar_case_k == sym("and-r-asr") || __xar_case_k == sym("orr-r-lsl") || __xar_case_k == sym("orr-r-lsr") || __xar_case_k == sym("orr-r-asr") || __xar_case_k == sym("eor-r-lsl") || __xar_case_k == sym("eor-r-lsr") || __xar_case_k == sym("eor-r-asr") || __xar_case_k == sym("cmp-r-lsl") || __xar_case_k == sym("cmp-r-lsr") || __xar_case_k == sym("cmp-r-asr") || __xar_case_k == sym("tst-r-lsl") || __xar_case_k == sym("tst-r-lsr") || __xar_case_k == sym("tst-r-asr") || __xar_case_k == sym("tbz") || __xar_case_k == sym("tbnz") || __xar_case_k == sym("ldr-x") || __xar_case_k == sym("ldur-x") || __xar_case_k == sym("str-x") || __xar_case_k == sym("stur-x") || __xar_case_k == sym("ldr-w") || __xar_case_k == sym("ldur-w") || __xar_case_k == sym("str-w") || __xar_case_k == sym("stur-w") || __xar_case_k == sym("ldr-h") || __xar_case_k == sym("ldur-h") || __xar_case_k == sym("str-h") || __xar_case_k == sym("stur-h") || __xar_case_k == sym("ldr-b") || __xar_case_k == sym("ldur-b") || __xar_case_k == sym("str-b") || __xar_case_k == sym("stur-b") || __xar_case_k == sym("ldrsw-x") || __xar_case_k == sym("ldursw-x") || __xar_case_k == sym("ldrsh-x") || __xar_case_k == sym("ldursh-x") || __xar_case_k == sym("ldrsb-x") || __xar_case_k == sym("ldursb-x") || __xar_case_k == sym("ldr-rx") || __xar_case_k == sym("ldr-rw") || __xar_case_k == sym("ldrsw-rx") || __xar_case_k == sym("ldr-rh") || __xar_case_k == sym("ldrsh-rx") || __xar_case_k == sym("ldr-rb") || __xar_case_k == sym("ldrsb-rx") || __xar_case_k == sym("str-rx") || __xar_case_k == sym("str-rw") || __xar_case_k == sym("str-rh") || __xar_case_k == sym("str-rb") || __xar_case_k == sym("ldr-rd") || __xar_case_k == sym("ldr-rs") || __xar_case_k == sym("ldr-rq") || __xar_case_k == sym("str-rd") || __xar_case_k == sym("str-rs") || __xar_case_k == sym("str-rq") {
            let r1 = nth(1, ins);
            let r2 = (if pairp(tail(tail(ins))) { nth(2, ins) } else { None });
            let r3 = (if pairp(tail(tail(tail(ins)))) { nth(3, ins) } else { None });
            if ((!(al_truthy(&({
                        let __xar_case_k_2 = op;
                        if __xar_case_k_2 == sym("ldr-rd") || __xar_case_k_2 == sym("ldr-rs") || __xar_case_k_2 == sym("ldr-rq") || __xar_case_k_2 == sym("str-rd") || __xar_case_k_2 == sym("str-rs") || __xar_case_k_2 == sym("str-rq") {
                            true
                        } else {
                            None
                        }
                    })))) &&
                    ((r1 == 29) || (r1 == 30))) {
                true
            } else {
                if ((!(al_truthy(&({
                            let __xar_case_k_2 = op;
                            if __xar_case_k_2 == sym("movz") || __xar_case_k_2 == sym("movn") || __xar_case_k_2 == sym("movk") || __xar_case_k_2 == sym("tbz") || __xar_case_k_2 == sym("tbnz") || __xar_case_k_2 == sym("cmp-i") || __xar_case_k_2 == sym("cmn-i") || __xar_case_k_2 == sym("cmp-i12") || __xar_case_k_2 == sym("cmn-i12") {
                                true
                            } else {
                                None
                            }
                        })))) &&
                        ((r2 == 29) || (r2 == 30))) {
                    true
                } else {
                    if al_truthy(&({
                            let __xar_case_k_2 = op;
                            if __xar_case_k_2 == sym("add-r-lsl") || __xar_case_k_2 == sym("add-r-lsr") || __xar_case_k_2 == sym("add-r-asr") || __xar_case_k_2 == sym("sub-r-lsl") || __xar_case_k_2 == sym("sub-r-lsr") || __xar_case_k_2 == sym("sub-r-asr") || __xar_case_k_2 == sym("and-r-lsl") || __xar_case_k_2 == sym("and-r-lsr") || __xar_case_k_2 == sym("and-r-asr") || __xar_case_k_2 == sym("orr-r-lsl") || __xar_case_k_2 == sym("orr-r-lsr") || __xar_case_k_2 == sym("orr-r-asr") || __xar_case_k_2 == sym("eor-r-lsl") || __xar_case_k_2 == sym("eor-r-lsr") || __xar_case_k_2 == sym("eor-r-asr") || __xar_case_k_2 == sym("ldr-rx") || __xar_case_k_2 == sym("ldr-rw") || __xar_case_k_2 == sym("ldrsw-rx") || __xar_case_k_2 == sym("ldr-rh") || __xar_case_k_2 == sym("ldrsh-rx") || __xar_case_k_2 == sym("ldr-rb") || __xar_case_k_2 == sym("ldrsb-rx") || __xar_case_k_2 == sym("str-rx") || __xar_case_k_2 == sym("str-rw") || __xar_case_k_2 == sym("str-rh") || __xar_case_k_2 == sym("str-rb") || __xar_case_k_2 == sym("ldr-rd") || __xar_case_k_2 == sym("ldr-rs") || __xar_case_k_2 == sym("ldr-rq") || __xar_case_k_2 == sym("str-rd") || __xar_case_k_2 == sym("str-rs") || __xar_case_k_2 == sym("str-rq") {
                                true
                            } else {
                                None
                            }
                        })) {
                        ((r3 == 29) || (r3 == 30))
                    } else {
                        None
                    }
                }
            }
        } else if __xar_case_k == sym("fmov-di") || __xar_case_k == sym("v-movi0") || __xar_case_k == sym("fadd-d") || __xar_case_k == sym("fsub-d") || __xar_case_k == sym("fmul-d") || __xar_case_k == sym("fdiv-d") || __xar_case_k == sym("fsqrt-d") || __xar_case_k == sym("frintm-d") || __xar_case_k == sym("frintp-d") || __xar_case_k == sym("frintz-d") || __xar_case_k == sym("fmadd-d") || __xar_case_k == sym("fmsub-d") || __xar_case_k == sym("fcmp-d") || __xar_case_k == sym("fcsel-d") || __xar_case_k == sym("fmov-dd") || __xar_case_k == sym("fadd-s") || __xar_case_k == sym("fsub-s") || __xar_case_k == sym("fmul-s") || __xar_case_k == sym("fdiv-s") || __xar_case_k == sym("fsqrt-s") || __xar_case_k == sym("fmadd-s") || __xar_case_k == sym("fmsub-s") || __xar_case_k == sym("fcmp-s") || __xar_case_k == sym("fmov-ss") || __xar_case_k == sym("fcvt-ds") || __xar_case_k == sym("fcvt-sd") || __xar_case_k == sym("fcvt-sh") || __xar_case_k == sym("fcvt-hs") {
            None
        } else if __xar_case_k == sym("ldr-d") || __xar_case_k == sym("ldur-d") || __xar_case_k == sym("str-d") || __xar_case_k == sym("stur-d") || __xar_case_k == sym("ldr-s") || __xar_case_k == sym("ldur-s") || __xar_case_k == sym("str-s") || __xar_case_k == sym("stur-s") || __xar_case_k == sym("ldr-q") || __xar_case_k == sym("ldur-q") || __xar_case_k == sym("str-q") || __xar_case_k == sym("stur-q") {
            ((nth(2, ins) == 29) || (nth(2, ins) == 30))
        } else if __xar_case_k == sym("fmov-dx") || __xar_case_k == sym("fmov-sx") || __xar_case_k == sym("scvtf-dx") {
            ((nth(2, ins) == 29) || (nth(2, ins) == 30))
        } else if __xar_case_k == sym("fmov-xd") || __xar_case_k == sym("fmov-xs") || __xar_case_k == sym("fcvtzs-xd") {
            ((nth(1, ins) == 29) || (nth(1, ins) == 30))
        } else {
            xa_be_a64_peep_args_has_fp_lr_p(tail(ins))
        }
    }
}

/// Scan `xs` for pure zero-call leaf frame elision: exactly one `stp x29,x30; mov x29,sp` prologue (with optional
/// empty 16B `sub sp,#16; stur xzr,[x29,#-8]`), matching `ldp x29,x30` epilogue(s), and zero calls or fp/lr/sp uses.
// local
fn xa_be_a64_pure_leaf_scan(xs: Val, pro_cnt: Val) -> Val {
    if xs.is_none() {
        (pro_cnt == 1)
    } else {
        let ins = head(xs);
        let r1 = tail(xs);
        if ((ins == vec![sym("stp-pre"), 29, 30, 31, -2]) &&
            pairp(r1) &&
            (head(r1) == vec![sym("mov-rr"), 29, 31])) {
            if (pro_cnt == 0) {
                let r2 = tail(r1);
                if (pairp(r2) &&
                    (head(r2) == vec![sym("sub-i"), 31, 31, 16]) &&
                    pairp(tail(r2)) &&
                    (head(tail(r2)) == vec![sym("stur-x"), 31, 29, -8])) {
                    xa_be_a64_pure_leaf_scan(tail(tail(r2)), 1)
                } else {
                    xa_be_a64_pure_leaf_scan(r2, 1)
                }
            } else {
                None
            }
        } else if ((ins == vec![sym("mov-rr"), 31, 29]) &&
            pairp(r1) &&
            (head(r1) == vec![sym("ldp-post"), 29, 30, 31, 2])) {
            if (pro_cnt == 1) {
                xa_be_a64_pure_leaf_scan(tail(r1), pro_cnt)
            } else {
                None
            }
        } else if (ins == vec![sym("ldp-post"), 29, 30, 31, 2]) {
            if (pro_cnt == 1) {
                xa_be_a64_pure_leaf_scan(r1, pro_cnt)
            } else {
                None
            }
        } else if al_truthy(&(xa_be_a64_peep_leaf_unsafe_p(ins))) {
            None
        } else {
            xa_be_a64_pure_leaf_scan(r1, pro_cnt)
        }
    }
}

/// Strip the validated pure zero-call leaf frame (`stp-pre`/`mov-rr 29 31`/optional empty 16B slot and `ldp-post`).
// local
fn xa_be_a64_pure_leaf_strip(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        let r1 = tail(xs);
        if ((ins == vec![sym("stp-pre"), 29, 30, 31, -2]) &&
            pairp(r1) &&
            (head(r1) == vec![sym("mov-rr"), 29, 31])) {
            let r2 = tail(r1);
            if (pairp(r2) &&
                (head(r2) == vec![sym("sub-i"), 31, 31, 16]) &&
                pairp(tail(r2)) &&
                (head(tail(r2)) == vec![sym("stur-x"), 31, 29, -8])) {
                xa_be_a64_pure_leaf_strip(tail(tail(r2)), acc)
            } else {
                xa_be_a64_pure_leaf_strip(r2, acc)
            }
        } else if ((ins == vec![sym("mov-rr"), 31, 29]) &&
            pairp(r1) &&
            (head(r1) == vec![sym("ldp-post"), 29, 30, 31, 2])) {
            xa_be_a64_pure_leaf_strip(tail(r1), acc)
        } else if (ins == vec![sym("ldp-post"), 29, 30, 31, 2]) {
            xa_be_a64_pure_leaf_strip(r1, acc)
        } else {
            xa_be_a64_pure_leaf_strip(r1, cons(ins, acc))
        }
    }
}

/// Fold `(add-i d s 1)` / `(neg-r d s)` / `(mvn-r d s)` + `(csel dst a b cc)` into one `csinc`/`csneg`/`csinv`
/// (caller verifies `d == dst` or `d` is dead after `csel`). Returns the fused instruction or nil.
pub fn xa_be_a64_peep_fold_csel_op(ins: Val, ins1: Val) -> Val {
    let op = head(ins);
    if (!(al_eq(head(ins1), sym("csel")) && (xa_be_a64_cc_code(nth(4, ins1)) < 14))) {
        None
    } else {
        let cop = (if (al_eq(op, sym("add-i")) && (nth(3, ins) == 1)) { sym("csinc") } else { (if al_eq(op, sym("neg-r")) { sym("csneg") } else { (if al_eq(op, sym("mvn-r")) { sym("csinv") } else { None }) }) });
        if (cop.is_none() || (!(nth(1, ins) < 31)) || (!(nth(2, ins) < 31))) {
            None
        } else {
            let d = nth(1, ins);
            let s = nth(2, ins);
            let dst = nth(1, ins1);
            let a = nth(2, ins1);
            let b = nth(3, ins1);
            let cc = nth(4, ins1);
            if ((a == d) && (!(b == d)) && (b < 31)) {
                vec![cop, dst, b, s, xa_be_a64_invert_cc(cc)]
            } else if ((b == d) && (!(a == d)) && (a < 31)) {
                vec![cop, dst, a, s, cc]
            } else {
                None
            }
        }
    }
}

/// Elide unused `x29`/`x30` prologue/epilogue in pure zero-call `no-tc`+`noguard`+non-counted+non-fp-get leaves;
/// returns `ir` unchanged whenever any call, trap, or `x29`/`x30`/`sp` use exists (preserving all user backtraces).
pub fn xa_be_a64_elide_pure_leaf_frame(ir: Val, no_tc_p: Val, noguard_p: Val, counted_p: Val, has_fp: Val) -> Val {
    if (al_truthy(&(no_tc_p)) &&
        al_truthy(&(noguard_p)) &&
        (!al_truthy(&(counted_p))) &&
        (!al_truthy(&(has_fp))) &&
        (!al_truthy(&(xa_be_a64_tier2_in_p(ir)))) &&
        al_truthy(&(xa_be_a64_pure_leaf_scan(ir, 0)))) {
        xa_be_a64_pure_leaf_strip(ir, None)
    } else {
        ir
    }
}

/// AIR-L fixture for the NHR analysis: a leaf, a self-recursive fn, a caller of the leaf, an `hp` reader and its caller.
pub fn xa_be_a64_nhr_st_src() -> Val {
    "(air-module nhr_st (attrs privileged)\n    (func leaf ((a i64)) -> (i64) (attrs (effects) (caps))\n      (block entry ((a i64)) (= (r i64) (l.add a (i 1))) (ret r)))\n    (func rec ((a i64)) -> (i64) (attrs (effects trap) (caps))\n      (block entry ((a i64)) (= (r i64) (call (sym rec) a)) (ret r)))\n    (func mid ((a i64)) -> (i64) (attrs (effects trap) (caps))\n      (block entry ((a i64)) (= (r i64) (call (sym leaf) a)) (ret r)))\n    (func hpr ((a i64)) -> (i64) (attrs (effects hp) (caps) noguard)\n      (block entry ((a i64)) (= (h i64) (l.hp.get)) (ret h)))\n    (func up ((a i64)) -> (i64) (attrs (effects trap hp) (caps))\n      (block entry ((a i64)) (= (r i64) (call (sym hpr) a)) (ret r))))"
}

/// NHR analysis checks: transitive membership, pruning through an `hp` reader, and the local self-recursion check.
pub fn xa_be_a64_nhr_selftest() -> Val {
    let pr = xa_air_parse_str(xa_be_a64_nhr_st_src());
    let funcs = (if al_truthy(&(head(pr))) { xa_air_mod_funcs(tail(pr)) } else { None });
    let m = xa_be_a64_compute_nhr_fns(funcs);
    let by_name = xa_be_a64_nhr_st_find(funcs, "rec");
    let mid_fn = xa_be_a64_nhr_st_find(funcs, "mid");
    if (!m.is_none()) {
        if m.contains_key("leaf") {
            if m.contains_key("rec") {
                if m.contains_key("mid") {
                    if (!m.contains_key("hpr")) {
                        if (!m.contains_key("up")) {
                            if al_truthy(&(xa_be_a64_fn_local_nhr_p(by_name))) {
                                if (!al_truthy(&(xa_be_a64_fn_local_nhr_p(mid_fn)))) {
                                    if al_truthy(&(xa_be_a64_rt_nhr_p("rt_b_len"))) {
                                        (
                                            (!al_truthy(&(xa_be_a64_rt_nhr_p("rt_arena_enter")))) &&
                                            (
                                                (!al_truthy(&(xa_be_a64_rt_nhr_p("rt_w1d_in_nursery")))) &&
                                                (!al_truthy(&(xa_be_a64_rt_nhr_p("rt_alloc"))))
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
}

/// Find the AIR function named `nm` in `funcs` (nil when absent).
pub fn xa_be_a64_nhr_st_find(funcs: Val, nm: Val) -> Val {
    if funcs.is_none() {
        None
    } else if (xa_air_fn_name(head(funcs)).to_string() == nm) {
        head(funcs)
    } else {
        xa_be_a64_nhr_st_find(tail(funcs), nm)
    }
}

/// f64 constant checks: VFP imm8 encodability (incl. the 2^-3..31 range edges) and the exact `fmov-di` encoding.
pub fn xa_be_a64_fconst_selftest() -> Val {
    (
        (xa_be_a64_fmov_imm8(xa_be_a64_f64_to_bits(f64(1))) == 112) &&
        (
            (xa_be_a64_fmov_imm8(xa_be_a64_f64_to_bits(f64(3))) == 8) &&
            (
                (xa_be_a64_fmov_imm8(xa_be_a64_f64_to_bits(f64(-2.5))) == 132) &&
                (
                    (xa_be_a64_fmov_imm8(xa_be_a64_f64_to_bits(f64(0.125))) == 64) &&
                    (
                        (xa_be_a64_fmov_imm8(xa_be_a64_f64_to_bits(f64(31))) == 63) &&
                        (
                            (xa_be_a64_fmov_imm8(xa_be_a64_f64_to_bits(f64(32))) == -1) &&
                            (
                                (xa_be_a64_fmov_imm8(xa_be_a64_f64_to_bits(f64(0.0625))) == -1) &&
                                (
                                    (xa_be_a64_fmov_imm8(0) == -1) &&
                                    (
                                        (xa_be_a64_fmov_imm8(xa_be_a64_f64_to_bits(f64(0.1))) == -1) &&
                                        (
                                            (xa_be_a64_fmov_imm8(xa_be_a64_f64_to_bits(f64("inf"))) == -1) &&
                                            (
                                                (xa_be_a64_fmov_imm8(xa_be_a64_u64_to_i64(9223372036854775808i128)) == -1) &&
                                                (
                                                    (xa_be_a64_inst_word(vec![sym("fmov-di"), 1, 112], 0, None) == 510529537) &&
                                                    (xa_be_a64_inst_word(vec![sym("fmov-di"), 31, 132], 0, None) == 510693407)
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

/// Post-RA peephole checks: self/dead moves, frame reload forwarding (and non-frame refusal), cbz/cbnz fusion only with
/// dead flags on both paths, and `cset` sinking that stops at labels and `r` writers.
pub fn xa_be_a64_post_peep_selftest() -> Val {
    (
        (xa_be_a64_peep_post(vec![vec![sym("mov-rr"), 3, 3], vec![sym("ret")]]) == vec![vec![sym("ret")]]) &&
        (
            (xa_be_a64_peep_post(vec![vec![sym("mov-rr"), 4, 5], vec![sym("movz"), 4, 1, 0], vec![sym("ret")]]) == vec![vec![sym("movz"), 4, 1, 0], vec![sym("ret")]]) &&
            (
                (xa_be_a64_peep_post(vec![vec![sym("mov-rr"), 4, 5], vec![sym("add-i"), 4, 4, 1], vec![sym("ret")]]) == vec![vec![sym("add-i"), 4, 5, 1], vec![sym("ret")]]) &&
                (
                    (xa_be_a64_peep_post(vec![vec![sym("mov-rr"), 4, 5], vec![sym("add-i"), 6, 4, 1], vec![sym("ret")]]) == vec![vec![sym("mov-rr"), 4, 5], vec![sym("add-i"), 6, 4, 1], vec![sym("ret")]]) &&
                    (
                        (xa_be_a64_peep_post(vec![vec![sym("stur-x"), 5, 29, -24], vec![sym("ldur-x"), 5, 29, -24], vec![sym("ret")]]) == vec![vec![sym("stur-x"), 5, 29, -24], vec![sym("ret")]]) &&
                        (
                            (xa_be_a64_peep_post(vec![vec![sym("str-x"), 5, 31, 16], vec![sym("ldr-x"), 6, 31, 16], vec![sym("ret")]]) == vec![vec![sym("str-x"), 5, 31, 16], vec![sym("mov-rr"), 6, 5], vec![sym("ret")]]) &&
                            (
                                (xa_be_a64_peep_post(vec![vec![sym("stur-x"), 5, 0, 8], vec![sym("ldur-x"), 6, 0, 8], vec![sym("ret")]]) == vec![vec![sym("stur-x"), 5, 0, 8], vec![sym("ldur-x"), 6, 0, 8], vec![sym("ret")]]) &&
                                (
                                    (xa_be_a64_peep_post(vec![vec![sym("stur-x"), 5, 29, -8], vec![sym("ldur-x"), 6, 29, -16], vec![sym("ret")]]) == vec![vec![sym("stur-x"), 5, 29, -8], vec![sym("ldur-x"), 6, 29, -16], vec![sym("ret")]]) &&
                                    (
                                        (xa_be_a64_peep_post(vec![
                                            vec![sym("cmp-i"), 3, 0],
                                            vec![sym("bcond"), "eq", 7],
                                            vec![sym("movz"), 0, 1, 0],
                                            vec![sym("ret")],
                                            vec![sym("lbl"), 7],
                                            vec![sym("movz"), 0, 2, 0],
                                            vec![sym("ret")]
                                        ]) == vec![
                                            vec![sym("cbz"), 3, 7],
                                            vec![sym("movz"), 0, 1, 0],
                                            vec![sym("ret")],
                                            vec![sym("lbl"), 7],
                                            vec![sym("movz"), 0, 2, 0],
                                            vec![sym("ret")]
                                        ]) &&
                                        (
                                            (xa_be_a64_peep_post(vec![
                                                vec![sym("cmp-i"), 3, 0],
                                                vec![sym("bcond"), "ne", 7],
                                                vec![sym("ret")],
                                                vec![sym("lbl"), 7],
                                                vec![sym("movz"), 0, 2, 0],
                                                vec![sym("ret")]
                                            ]) == vec![
                                                vec![sym("cbnz"), 3, 7],
                                                vec![sym("ret")],
                                                vec![sym("lbl"), 7],
                                                vec![sym("movz"), 0, 2, 0],
                                                vec![sym("ret")]
                                            ]) &&
                                            (
                                                (xa_be_a64_peep_post(vec![
                                                    vec![sym("cmp-i"), 3, 0],
                                                    vec![sym("bcond"), "eq", 7],
                                                    vec![sym("ret")],
                                                    vec![sym("lbl"), 7],
                                                    vec![sym("cset"), 0, "eq"],
                                                    vec![sym("ret")]
                                                ]) == vec![
                                                    vec![sym("cmp-i"), 3, 0],
                                                    vec![sym("bcond"), "eq", 7],
                                                    vec![sym("ret")],
                                                    vec![sym("lbl"), 7],
                                                    vec![sym("cset"), 0, "eq"],
                                                    vec![sym("ret")]
                                                ]) &&
                                                (
                                                    (xa_be_a64_peep_post(vec![
                                                        vec![sym("cmp-i"), 3, 0],
                                                        vec![sym("bcond"), "ne", 7],
                                                        vec![sym("cset"), 0, "eq"],
                                                        vec![sym("ret")],
                                                        vec![sym("lbl"), 7],
                                                        vec![sym("ret")]
                                                    ]) == vec![
                                                        vec![sym("cmp-i"), 3, 0],
                                                        vec![sym("bcond"), "ne", 7],
                                                        vec![sym("cset"), 0, "eq"],
                                                        vec![sym("ret")],
                                                        vec![sym("lbl"), 7],
                                                        vec![sym("ret")]
                                                    ]) &&
                                                    (
                                                        (xa_be_a64_peep_post(vec![
                                                            vec![sym("cmp-i"), 3, 0],
                                                            vec![sym("bcond"), "lt", 7],
                                                            vec![sym("ret")],
                                                            vec![sym("lbl"), 7],
                                                            vec![sym("ret")]
                                                        ]) == vec![vec![sym("tbnz"), 3, 63, 7], vec![sym("ret")], vec![sym("lbl"), 7], vec![sym("ret")]]) &&
                                                        (
                                                            (xa_be_a64_peep_post(vec![
                                                                vec![sym("cmp-i"), 3, 0],
                                                                vec![sym("bcond"), "gt", 7],
                                                                vec![sym("ret")],
                                                                vec![sym("lbl"), 7],
                                                                vec![sym("ret")]
                                                            ]) == vec![
                                                                vec![sym("cmp-i"), 3, 0],
                                                                vec![sym("bcond"), "gt", 7],
                                                                vec![sym("ret")],
                                                                vec![sym("lbl"), 7],
                                                                vec![sym("ret")]
                                                            ]) &&
                                                            (
                                                                (xa_be_a64_peep_post(vec![
                                                                    vec![sym("sub-i"), 1, 2, 8],
                                                                    vec![sym("cmp-i"), 1, 0],
                                                                    vec![sym("cset"), 0, "eq"],
                                                                    vec![sym("ret")]
                                                                ]) == vec![vec![sym("subs-i"), 1, 2, 8], vec![sym("cset"), 0, "eq"], vec![sym("ret")]]) &&
                                                                (
                                                                    (xa_be_a64_peep_post(vec![
                                                                        vec![sym("sub-i"), 1, 2, 8],
                                                                        vec![sym("cmp-i"), 1, 0],
                                                                        vec![sym("cset"), 0, "lt"],
                                                                        vec![sym("ret")]
                                                                    ]) == vec![vec![sym("sub-i"), 1, 2, 8], vec![sym("ubfm"), 0, 1, 63, 63], vec![sym("ret")]]) &&
                                                                    (
                                                                        (xa_be_a64_peep_post(vec![
                                                                            vec![sym("sub-i"), 1, 2, 8],
                                                                            vec![sym("cmp-i"), 1, 0],
                                                                            vec![sym("csel"), 0, 1, 2, "gt"],
                                                                            vec![sym("ret")]
                                                                        ]) == vec![
                                                                            vec![sym("sub-i"), 1, 2, 8],
                                                                            vec![sym("cmp-i"), 1, 0],
                                                                            vec![sym("csel"), 0, 1, 2, "gt"],
                                                                            vec![sym("ret")]
                                                                        ]) &&
                                                                        (
                                                                            (xa_be_a64_peep_pre(vec![
                                                                                vec![sym("fcmp-d"), 0, 1],
                                                                                vec![sym("cset"), 0, "mi"],
                                                                                vec![sym("adr-ldr-x"), 1, "rt_val_t"],
                                                                                vec![sym("movz"), 2, 7, 0],
                                                                                vec![sym("cmp-i"), 0, 0],
                                                                                vec![sym("csel"), 0, 1, 2, "ne"]
                                                                            ]) == vec![
                                                                                vec![sym("fcmp-d"), 0, 1],
                                                                                vec![sym("adr-ldr-x"), 1, "rt_val_t"],
                                                                                vec![sym("movz"), 2, 7, 0],
                                                                                vec![sym("cset"), 0, "mi"],
                                                                                vec![sym("cmp-i"), 0, 0],
                                                                                vec![sym("csel"), 0, 1, 2, "ne"]
                                                                            ]) &&
                                                                            (
                                                                                (xa_be_a64_peep_pre(vec![
                                                                                    vec![sym("cset"), 0, "mi"],
                                                                                    vec![sym("lbl"), 9],
                                                                                    vec![sym("movz"), 2, 7, 0],
                                                                                    vec![sym("cmp-i"), 0, 0]
                                                                                ]) == vec![
                                                                                    vec![sym("cset"), 0, "mi"],
                                                                                    vec![sym("lbl"), 9],
                                                                                    vec![sym("movz"), 2, 7, 0],
                                                                                    vec![sym("cmp-i"), 0, 0]
                                                                                ]) &&
                                                                                (
                                                                                    (xa_be_a64_peep_pre(vec![vec![sym("cset"), 0, "mi"], vec![sym("movz"), 0, 7, 0], vec![sym("cmp-i"), 0, 0]]) == vec![vec![sym("cset"), 0, "mi"], vec![sym("movz"), 0, 7, 0], vec![sym("cmp-i"), 0, 0]]) &&
                                                                                    (
                                                                                        (xa_be_a64_peep_pre(vec![
                                                                                            vec![sym("cset"), 0, "eq"],
                                                                                            vec![sym("add-i"), 2, 1, 1],
                                                                                            vec![sym("cmp-i"), 0, 0],
                                                                                            vec![sym("csel"), 0, 2, 1, "ne"]
                                                                                        ]) == vec![
                                                                                            vec![sym("add-i"), 2, 1, 1],
                                                                                            vec![sym("cset"), 0, "eq"],
                                                                                            vec![sym("cmp-i"), 0, 0],
                                                                                            vec![sym("csel"), 0, 2, 1, "ne"]
                                                                                        ]) &&
                                                                                        (
                                                                                            (xa_be_a64_peep_pre(vec![
                                                                                                vec![sym("cset"), 0, "eq"],
                                                                                                vec![sym("neg-r"), 2, 1],
                                                                                                vec![sym("cmp-i"), 0, 0],
                                                                                                vec![sym("csel"), 0, 2, 1, "ne"]
                                                                                            ]) == vec![
                                                                                                vec![sym("neg-r"), 2, 1],
                                                                                                vec![sym("cset"), 0, "eq"],
                                                                                                vec![sym("cmp-i"), 0, 0],
                                                                                                vec![sym("csel"), 0, 2, 1, "ne"]
                                                                                            ]) &&
                                                                                            (
                                                                                                (xa_be_a64_elide_pure_leaf_frame(vec![
                                                                                                    vec![sym("lbl"), "f"],
                                                                                                    vec![sym("stp-pre"), 29, 30, 31, -2],
                                                                                                    vec![sym("mov-rr"), 29, 31],
                                                                                                    vec![sym("sub-i"), 31, 31, 16],
                                                                                                    vec![sym("stur-x"), 31, 29, -8],
                                                                                                    vec![sym("add-i"), 0, 0, 1],
                                                                                                    vec![sym("mov-rr"), 31, 29],
                                                                                                    vec![sym("ldp-post"), 29, 30, 31, 2],
                                                                                                    vec![sym("ret")]
                                                                                                ], true, true, None, None) == vec![vec![sym("lbl"), "f"], vec![sym("add-i"), 0, 0, 1], vec![sym("ret")]]) &&
                                                                                                (
                                                                                                    (xa_be_a64_elide_pure_leaf_frame(vec![
                                                                                                        vec![sym("lbl"), "f"],
                                                                                                        vec![sym("stp-pre"), 29, 30, 31, -2],
                                                                                                        vec![sym("mov-rr"), 29, 31],
                                                                                                        vec![sym("bl"), "g"],
                                                                                                        vec![sym("ldp-post"), 29, 30, 31, 2],
                                                                                                        vec![sym("ret")]
                                                                                                    ], true, true, None, None) == vec![
                                                                                                        vec![sym("lbl"), "f"],
                                                                                                        vec![sym("stp-pre"), 29, 30, 31, -2],
                                                                                                        vec![sym("mov-rr"), 29, 31],
                                                                                                        vec![sym("bl"), "g"],
                                                                                                        vec![sym("ldp-post"), 29, 30, 31, 2],
                                                                                                        vec![sym("ret")]
                                                                                                    ]) &&
                                                                                                    (
                                                                                                        (xa_be_a64_elide_pure_leaf_frame(vec![
                                                                                                            vec![sym("lbl"), "f"],
                                                                                                            vec![sym("stp-pre"), 29, 30, 31, -2],
                                                                                                            vec![sym("mov-rr"), 29, 31],
                                                                                                            vec![sym("add-i"), 0, 0, 1],
                                                                                                            vec![sym("ldp-post"), 29, 30, 31, 2],
                                                                                                            vec![sym("ret")]
                                                                                                        ], None, true, None, None) == vec![
                                                                                                            vec![sym("lbl"), "f"],
                                                                                                            vec![sym("stp-pre"), 29, 30, 31, -2],
                                                                                                            vec![sym("mov-rr"), 29, 31],
                                                                                                            vec![sym("add-i"), 0, 0, 1],
                                                                                                            vec![sym("ldp-post"), 29, 30, 31, 2],
                                                                                                            vec![sym("ret")]
                                                                                                        ]) &&
                                                                                                        (
                                                                                                            (xa_be_a64_peep_pair_ldst(
                                                                                                                vec![vec![sym("ldur-x"), 1, 29, -16], vec![sym("ldur-x"), 2, 29, -8], vec![sym("ret")]],
                                                                                                                None
                                                                                                            ) == vec![vec![sym("ldp-off"), 1, 2, 29, -2], vec![sym("ret")]]) &&
                                                                                                            (
                                                                                                                (xa_be_a64_peep_pair_ldst(
                                                                                                                    vec![vec![sym("str-d"), 0, 31, 16], vec![sym("str-d"), 1, 31, 24], vec![sym("ret")]],
                                                                                                                    None
                                                                                                                ) == vec![vec![sym("stp-d-off"), 0, 1, 31, 2], vec![sym("ret")]]) &&
                                                                                                                (
                                                                                                                    (xa_be_a64_peep_pair_ldst(
                                                                                                                        vec![vec![sym("ldr-x"), 0, 0, 0], vec![sym("ldr-x"), 1, 0, 8], vec![sym("ret")]],
                                                                                                                        None
                                                                                                                    ) == vec![vec![sym("ldr-x"), 0, 0, 0], vec![sym("ldr-x"), 1, 0, 8], vec![sym("ret")]]) &&
                                                                                                                    (
                                                                                                                        (xa_be_a64_peep_pair_ldst(
                                                                                                                            vec![vec![sym("ldr-x"), 1, 0, 0], vec![sym("ldr-x"), 1, 0, 8], vec![sym("ret")]],
                                                                                                                            None
                                                                                                                        ) == vec![vec![sym("ldr-x"), 1, 0, 0], vec![sym("ldr-x"), 1, 0, 8], vec![sym("ret")]]) &&
                                                                                                                        (xa_be_a64_peep_pair_ldst(
                                                                                                                            vec![vec![sym("ldr-x"), 1, 0, 512], vec![sym("ldr-x"), 2, 0, 520], vec![sym("ret")]],
                                                                                                                            None
                                                                                                                        ) == vec![vec![sym("ldr-x"), 1, 0, 512], vec![sym("ldr-x"), 2, 0, 520], vec![sym("ret")]])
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

/// Parse one S-expression IR list on demand so selftest fixtures add zero static-quote cells to compiler startup.
// local
fn xa_be_a64_parse_ir(s: Val) -> Val {
    head(xa_std_parse_lisp(s))
}

/// Scalar codegen peephole checks: signed-width sbfm range fusion, ccmp-i short-circuit fusion (with live-NZCV refusal),
/// cold trap deduplication, framed epilogue merging, dead prologue nil-init folding, narrow-load unscaling, copy-prop,
/// orr-r tag-0 propagation, and user-fn-only `adr-ldr-x` CSE + `rt_*` startup safety.
pub fn xa_be_a64_scalar_peep_selftest() -> Val {
    if (xa_be_a64_peep_post(xa_be_a64_parse_ir("((lbl \"xfn_sw\") (orr-bm 16 31 33 32) (cmp-r 0 16) (bcond \"lt\" 9) (orr-bm 16 31 0 30) (cmp-r 0 16) (bcond \"gt\" 9) (ret) (lbl 9) (brk 0))")) == xa_be_a64_parse_ir("((lbl \"xfn_sw\") (sbfm 16 0 0 31) (cmp-r 0 16) (bcond \"ne\" 9) (ret) (lbl 9) (brk 0))")) {
        if (xa_be_a64_peep_post(xa_be_a64_parse_ir("((cmp-i 0 32) (bcond \"eq\" 7) (cmp-i 0 9) (bcond \"eq\" 7) (movz 0 0 0) (ret) (lbl 7) (movz 0 1 0) (ret))")) == xa_be_a64_parse_ir("((cmp-i 0 32) (ccmp-i 0 9 4 \"ne\") (bcond \"eq\" 7) (movz 0 0 0) (ret) (lbl 7) (movz 0 1 0) (ret))")) {
            if (xa_be_a64_peep_post(xa_be_a64_parse_ir("((tst-bm 0 0 2) (bcond \"ne\" 7) (cbz 1 7) (movz 0 1 0) (ret) (lbl 7) (movz 0 0 0) (ret))")) == xa_be_a64_parse_ir("((tst-bm 0 0 2) (ccmp-i 1 0 4 \"eq\") (bcond \"eq\" 7) (movz 0 1 0) (ret) (lbl 7) (movz 0 0 0) (ret))")) {
                if (xa_be_a64_peep_post(xa_be_a64_parse_ir("((cmp-i 0 32) (bcond \"eq\" 7) (cmp-i 0 9) (bcond \"eq\" 7) (cset 0 \"eq\") (ret) (lbl 7) (ret))")) == xa_be_a64_parse_ir("((cmp-i 0 32) (bcond \"eq\" 7) (cmp-i 0 9) (bcond \"eq\" 7) (cset 0 \"eq\") (ret) (lbl 7) (ret))")) {
                    if (xa_be_a64_peep_post(xa_be_a64_parse_ir("((cbz 0 10) (cbz 1 11) (ret) (lbl 10) (bl \"rt_prim_oob\") (brk 0) (lbl 11) (bl \"rt_prim_oob\") (brk 0))")) == xa_be_a64_parse_ir("((cbz 0 10) (cbz 1 10) (ret) (lbl 10) (bl \"rt_prim_oob\") (brk 0))")) {
                        if (xa_be_a64_peep_pair_ldst(
                                xa_be_a64_parse_ir("((lbl \"xfn_ep\") (stp-off 16 22 29 -6) (mov-rr 19 0) (stur-x 1 29 -48) (cbz 0 20) (str-x 31 28 224) (ldp-off 20 19 29 -3) (mov-rr 31 29) (ldp-post 29 30 31 2) (ret) (lbl 20) (movz 0 7 0) (str-x 31 28 224) (ldp-off 20 19 29 -3) (mov-rr 31 29) (ldp-post 29 30 31 2) (ret))"),
                                None
                            ) == xa_be_a64_parse_ir("((lbl \"xfn_ep\") (stp-off 1 22 29 -6) (mov-rr 19 0) (cbz 0 20) (lbl \".Ltm_xfn_ep_0\") (str-x 31 28 224) (ldp-off 20 19 29 -3) (mov-rr 31 29) (ldp-post 29 30 31 2) (ret) (lbl 20) (movz 0 7 0) (b \".Ltm_xfn_ep_0\"))")) {
                            if (xa_be_a64_peep_post(xa_be_a64_parse_ir("((ldursw-x 8 0 131) (ubfm 8 8 61 60) (cmn-i 8 56) (bcond \"eq\" 8) (movz 0 0 0) (str-x 31 28 224) (ret) (lbl 8) (movz 0 8 0) (str-x 31 28 224) (ret))")) == xa_be_a64_parse_ir("((ldursw-x 8 0 131) (cmn-i 8 7) (bcond \"eq\" 8) (movz 0 0 0) (str-x 31 28 224) (ret) (lbl 8) (movz 0 8 0) (str-x 31 28 224) (ret))")) {
                                if (xa_be_a64_peep_post(xa_be_a64_parse_ir("((mov-rr 19 2) (mov-rr 20 0) (mov-rr 0 20) (mov-rr 2 19) (bl \"g\") (ret))")) == xa_be_a64_parse_ir("((mov-rr 19 2) (mov-rr 20 0) (bl \"g\") (ret))")) {
                                    if al_truthy(&({
                                            let ir_mul = xa_be_a64_peephole(xa_be_a64_parse_ir("((lbl \"xfn_m\") (orr-r 3 0 1) (tst-bm 3 0 2) (bcond \"ne\" 9) (sbfm 3 0 3 63) (mul 2 3 1) (and-bm 2 2 61 60) (mov-rr 0 2) (ret) (lbl 9) (brk 0))"));
                                            let ir_cse = xa_be_a64_peephole(xa_be_a64_parse_ir("((lbl \"xfn_c\") (adr-ldr-x 0 \"rt_val_t\") (adr-ldr-x 1 \"rt_val_t\") (add-r 0 0 1) (ret))"));
                                            let ir_rt = xa_be_a64_peephole(xa_be_a64_parse_ir("((lbl \"rt_w2p_intern_t\") (adr-ldr-x 3 \"rt_val_t\") (cbz 3 9) (cmp-i 3 7) (bcond \"ne\" 8) (lbl 9) (movz 0 0 0) (ret) (lbl 8) (mov-rr 0 3) (ret))"));
                                            if (!(al_truthy(&(xa_be_a64_ir_has_op_p(ir_mul, sym("and-bm")))))) {
                                                if al_truthy(&(xa_be_a64_ir_has_exact_op_p(ir_cse, vec![sym("mov-rr"), 1, 0]))) {
                                                    if al_truthy(&(xa_be_a64_ir_has_op_p(ir_rt, sym("cbz")))) {
                                                        xa_be_a64_ir_has_op_p(ir_rt, sym("cmp-i"))
                                                    } else {
                                                        None
                                                    }
                                                } else {
                                                    None
                                                }
                                            } else {
                                                None
                                            }
                                        })) {
                                        xa_be_a64_scalar_peep_adv_selftest()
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

/// Adversarial regression checks covering jump-table/br CFG refusal, per-site live-x16 hoist safety, raw-mv x1 preservation,
/// target-live and-bit refusal, address-taken trap label preservation, stale copy-m swidth refusal, MV stp-off seen-clr, and reload copy-m.
// local
fn xa_be_a64_scalar_peep_adv_selftest() -> Val {
    let ir_jtb = xa_be_a64_peep_post(xa_be_a64_parse_ir("((lbl \"xfn_j\") (cbz 2 20) (movz 1 0 0) (lbl 5) (lbl \"xjtb_3\") (add-i 16 0 16) (ldr-rx 6 16 1 3) (add-i 1 1 1) (cmp-i 1 10) (bcond \"lt\" 5) (ret) (lbl 20) (adr-lbl 16 \"xjtbl_9\") (ldr-rx 16 16 3 1) (br 16))"));
    let ir_x16 = xa_be_a64_peep_post(xa_be_a64_parse_ir("((lbl \"xfn_x16\") (movz 1 0 0) (lbl 5) (add-i 16 0 16) (ldr-rx 2 16 1 3) (ldr-rx 3 16 4 3) (add-i 16 0 16) (ldr-rx 6 16 7 3) (add-i 1 1 1) (cmp-i 1 10) (bcond \"lt\" 5) (add-r 0 2 3) (add-r 0 0 6) (ret))"));
    let ir_rmv = xa_be_a64_peep_post(xa_be_a64_parse_ir("((lbl \"xfn_rmv\") (cmp-r 0 2) (cset 1 \"eq\") (cbz 1 7) (movz 0 1 0) (str-x 31 28 224) (ret) (lbl 7) (movz 0 2 0) (str-x 31 28 224) (ret))"));
    let ir_ab = xa_be_a64_peep_post(xa_be_a64_parse_ir("((lbl \"xfn_ab\") (and-bm 16 3 63 0) (cmp-i 16 0) (bcond \"ne\" 7) (movz 16 5 0) (str-x 16 0 8) (ret) (lbl 7) (str-x 16 0 16) (ret))"));
    let ir_dt = xa_be_a64_peep_post(xa_be_a64_parse_ir("((lbl \"xfn_dt\") (adr-lbl 5 8) (cbz 0 10) (cbz 1 11) (ret) (lbl 10) (bl \"rt_prim_oob\") (brk 0) (lbl 8) (lbl 11) (bl \"rt_prim_oob\") (brk 0) (lbl 12) (movz 0 9 0) (ret))"));
    let ir_sw = xa_be_a64_peephole(xa_be_a64_parse_ir("((lbl \"xfn_swm\") (ldr-x 16 0 8) (mov-rr 17 16) (add-i 6 16 1) (movn 16 65535 0) (cmp-r 17 16) (bcond \"lt\" 9) (movz 16 65535 0) (cmp-r 17 16) (bcond \"gt\" 9) (add-r 0 17 6) (ret) (lbl 9) (brk 0))"));
    let ir_rl = xa_be_a64_peep_post(xa_be_a64_parse_ir("((mov-rr 5 1) (stur-x 2 29 -24) (ldur-x 5 29 -24) (add-r 0 5 2) (mov-rr 5 1) (ret))"));
    let ir_mv = xa_be_a64_peep_dce_retarget(
        xa_be_a64_parse_ir("((lbl \"xfn_mv\") (bl \"xfn_h\") (str-x 31 28 224) (movz 1 336 0) (movz 16 2 0) (ldr-x 17 29 0) (stp-off 16 17 28 27) (ret))"),
        HashMap::new(),
        None
    );
    let ir_fp_ldp = xa_be_a64_peep_pair_ldst(
        xa_be_a64_parse_ir("((ldr-x 30 29 8) (str-x 30 29 16) (ldr-x 29 29 0) (ret))"),
        None
    );
    let ir_fp_init1 = xa_be_a64_peep_pair_ldst(
        xa_be_a64_parse_ir("((stp-off 16 16 29 -4) (ldr-x 29 29 0) (stur-x 0 29 -32) (ret))"),
        None
    );
    let ir_fp_init2 = xa_be_a64_peep_pair_ldst(
        xa_be_a64_parse_ir("((stp-off 16 16 29 -4) (str-x 5 29 -28) (stur-x 0 29 -32) (ret))"),
        None
    );
    let ir_fp_init3 = xa_be_a64_peep_pair_ldst(
        xa_be_a64_parse_ir("((stp-off 16 16 29 -4) (ldur-x 5 29 -28) (stur-x 0 29 -32) (ret))"),
        None
    );
    let ir_fp_init4 = xa_be_a64_peep_pair_ldst(
        xa_be_a64_parse_ir("((stp-off 16 16 29 -4) (ldp-off 29 5 29 -2) (stur-x 0 29 -32) (ret))"),
        None
    );
    let ir_nil_ref1 = xa_be_a64_peep_post_loop(xa_be_a64_parse_ir("((tbz 0 63 10) (b 20) (lbl 10) (cmp-i 0 100) (bcond \"gt\" 20) (ret) (lbl 20) (ret))"), HashMap::new(), None);
    let ir_nil_ref2 = xa_be_a64_peep_post_loop(xa_be_a64_parse_ir("((cmp-i 0 5) (bcond \"ge\" 10) (b 20) (lbl 10) (cmp-i 0 100) (bcond \"gt\" 20) (ret) (lbl 20) (ret))"), HashMap::new(), None);
    let ir_c16 = xa_be_a64_peep_pair_ldst(
        xa_be_a64_parse_ir("((lbl \"xfn_c16\") (ldur-x 16 29 -24) (str-x 16 28 216) (ldur-x 16 29 -16) (str-x 16 28 224) (ret))"),
        None
    );
    let ir_ov = xa_be_a64_peep_pair_ldst(
        xa_be_a64_parse_ir("((lbl \"xfn_ov\") (movz 16 7 0) (stp-off 16 16 29 -4) (ldur-x 1 29 -28) (stur-x 0 29 -32) (ret))"),
        None
    );
    let ir_blr = xa_be_a64_peep_dedup_traps(xa_be_a64_parse_ir("((cbz 0 10) (cbz 1 11) (ret) (lbl 10) (blr 2) (brk 0) (lbl 11) (blr 2) (brk 0))"));
    let ir_blx = xa_be_a64_peep_dedup_traps(xa_be_a64_parse_ir("((cbz 0 10) (cbz 1 11) (ret) (lbl 10) (bl \"xfn_foo\") (brk 0) (lbl 11) (bl \"xfn_foo\") (brk 0))"));
    let ir_ctu = xa_be_a64_peep_dedup_traps(xa_be_a64_parse_ir("((stur-x 2 28 208) (cbz 0 10) (cbz 1 11) (ret) (lbl 10) (bl \"rt_prim_oob\") (brk 0) (lbl 11) (bl \"rt_prim_oob\") (brk 0))"));
    if al_truthy(&(xa_be_a64_ir_has_exact_op_p(ir_jtb, vec![sym("add-i"), 16, 0, 16]))) {
        if al_truthy(&(xa_be_a64_ir_has_exact_op_p(ir_x16, vec![sym("add-i"), 16, 0, 16]))) {
            if al_truthy(&(xa_be_a64_ir_has_exact_op_p(ir_x16, vec![sym("ldr-rx"), 3, 16, 4, 3]))) {
                if al_truthy(&(xa_be_a64_ir_has_exact_op_p(ir_rmv, vec![sym("cset"), 1, "eq"]))) {
                    if al_truthy(&(xa_be_a64_ir_has_exact_op_p(ir_ab, vec![sym("and-bm"), 16, 3, 63, 0]))) {
                        if al_truthy(&(xa_be_a64_ir_has_exact_op_p(ir_dt, vec![sym("lbl"), 11]))) {
                            if (!(al_truthy(&(xa_be_a64_ir_has_exact_op_p(ir_sw, vec![sym("cmp-r"), 16, 16]))))) {
                                if al_truthy(&(xa_be_a64_ir_has_exact_op_p(ir_sw, vec![sym("cmp-r"), 17, 16]))) {
                                    if al_truthy(&(xa_be_a64_ir_has_exact_op_p(ir_rl, vec![sym("mov-rr"), 5, 2]))) {
                                        if al_truthy(&(xa_be_a64_ir_has_exact_op_p(ir_rl, vec![sym("mov-rr"), 5, 1]))) {
                                            if al_truthy(&(xa_be_a64_ir_has_exact_op_p(ir_mv, vec![sym("movz"), 1, 336, 0]))) {
                                                if (!(al_truthy(&(xa_be_a64_ir_has_op_p(ir_fp_ldp, sym("ldp-off")))))) {
                                                    if al_truthy(&(xa_be_a64_ir_has_exact_op_p(ir_fp_init1, vec![sym("stp-off"), 16, 16, 29, -4]))) {
                                                        if al_truthy(&(xa_be_a64_ir_has_exact_op_p(ir_fp_init2, vec![sym("stp-off"), 16, 16, 29, -4]))) {
                                                            if al_truthy(&(xa_be_a64_ir_has_exact_op_p(ir_fp_init3, vec![sym("stp-off"), 16, 16, 29, -4]))) {
                                                                if al_truthy(&(xa_be_a64_ir_has_exact_op_p(ir_fp_init4, vec![sym("stp-off"), 16, 16, 29, -4]))) {
                                                                    if al_truthy(&(xa_be_a64_ir_has_op_p(ir_nil_ref1, sym("tbnz")))) {
                                                                        if al_truthy(&(xa_be_a64_ir_has_op_p(ir_nil_ref2, sym("cmp-i")))) {
                                                                            if (!(al_truthy(&(xa_be_a64_ir_has_op_p(ir_c16, sym("stp-off")))))) {
                                                                                if al_truthy(&(xa_be_a64_ir_has_exact_op_p(ir_ov, vec![sym("stp-off"), 16, 16, 29, -4]))) {
                                                                                    if al_truthy(&(xa_be_a64_ir_has_exact_op_p(ir_blr, vec![sym("lbl"), 11]))) {
                                                                                        if al_truthy(&(xa_be_a64_ir_has_exact_op_p(ir_blx, vec![sym("lbl"), 11]))) {
                                                                                            if al_truthy(&(xa_be_a64_ir_has_exact_op_p(ir_ctu, vec![sym("lbl"), 11]))) {
                                                                                                (
                                                                                                    (xa_be_a64_peep_fold_csel_op(vec![sym("add-i"), 31, 0, 1], vec![sym("csel"), 1, 31, 2, "eq"])).is_none() &&
                                                                                                    (
                                                                                                        (xa_be_a64_peep_fold_csel_op(vec![sym("neg-r"), 31, 0], vec![sym("csel"), 1, 31, 2, "eq"])).is_none() &&
                                                                                                        (xa_be_a64_peep_fold_csel_op(vec![sym("mvn-r"), 31, 0], vec![sym("csel"), 1, 2, 31, "eq"])).is_none()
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
}

/// Combined P9 AArch64 peephole/NHR/f64-constant selftest returning t, or raising with the failing group's name.
pub fn xa_be_a64_p9_peep_selftest() -> Val {
    if (!al_truthy(&(xa_be_a64_fconst_selftest()))) {
        panic!("{}", "a64 P9 f64 constant selftest failed");
    } else if (!al_truthy(&(xa_be_a64_post_peep_selftest()))) {
        panic!("{}", "a64 P9 post-RA peephole selftest failed");
    } else if (!al_truthy(&(xa_be_a64_scalar_peep_selftest()))) {
        panic!("{}", "a64 scalar codegen peephole selftest failed");
    } else if (!al_truthy(&(xa_be_a64_nhr_selftest()))) {
        panic!("{}", "a64 P9 NHR selftest failed");
    } else {
        true
    }
}

/// True when 64-bit integer multiply constant `c` lowers to a single ARMv8 ALU/shift instruction (`0`, `±1`, `2^k`, `2^k+1`, `1-2^k`).
// local
fn xa_be_a64_mul_1insn_imm_p(c: Val) -> Val {
    if ((c == 0) || (c == 1) || (c == -1)) {
        true
    } else if ((c >= 2) && (c <= 576460752303423489)) {
        (
            ((c <= 576460752303423488) && ((c & al_wrap((c - 1))) == 0)) ||
            ((c > 2) && ((al_wrap((c - 1)) & al_wrap((c - 2))) == 0))
        )
    } else if ((c <= -3) && (c >= -576460752303423487)) {
        let m = al_wrap((1 - c));
        ((m & al_wrap((m - 1))) == 0)
    } else {
        None
    }
}

// local
fn xa_be_a64_hc_imm_weight(op: Val, idx: Val, c: Val) -> i64 {
    if ((!numberp(c)) || f64p(c)) {
        0
    } else if ((op == "l.mul") || (op == "l.umulh") || (op == "l.mulh")) {
        if ((op == "l.mul") && al_truthy(&(xa_be_a64_mul_1insn_imm_p(c)))) {
            0
        } else if ((!(op == "l.mul")) && (!(idx == 1))) {
            0
        } else if ((c < 0) || (c > 65535)) {
            8
        } else if (c > 1) {
            4
        } else {
            0
        }
    } else if (((op == "l.udiv") || (op == "l.sdiv")) && (idx == 0)) {
        if ((c < 0) || (c > 65535)) {
            6
        } else {
            0
        }
    } else if ((op == "l.add") ||
        (op == "l.sub") ||
        (op == "l.lt") ||
        (op == "l.le") ||
        (op == "l.gt") ||
        (op == "l.ge") ||
        (op == "l.eq") ||
        (op == "l.ne")) {
        if ((c >= 0) && (c <= 4095)) {
            0
        } else if ((c >= -4095) && (c < 0) && (!((op == "l.sub") && (idx == 0)))) {
            0
        } else if ((c < 0) || (c > 65535)) {
            6
        } else {
            2
        }
    } else if ((op == "l.and") || (op == "l.or") || (op == "l.xor")) {
        if ((c == 0) || (c == -1) || (!xa_be_a64_encode_bitmask(c).is_none())) {
            0
        } else if ((c < 0) || (c > 65535)) {
            6
        } else {
            2
        }
    } else {
        0
    }
}

// local
fn xa_be_a64_hc_add_cnt(c: Val, w: i64, cnt_m: Val, ks: Val) -> Val {
    if (w <= 0) {
        cons(cnt_m, ks)
    } else {
        let prev = (if cnt_m.contains_key(c) { cnt_m.get(c) } else { 0 });
        let nks = (if (prev == 0) { cons(c, ks) } else { ks });
        cons(map_put(cnt_m, c, al_wrap((prev + w))), nks)
    }
}

// local
fn xa_be_a64_hc_count_insts(insts: Vec<Val>, i: i64, n: i64, valtbl: Val, cnt_m: Val, ks: Val) -> Val {
    if (i >= n) {
        cons(cnt_m, ks)
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let args = xa_air_inst_args(ins);
        let dsts = xa_air_inst_dsts(ins);
        let i64_ok = (
            pairp(dsts) &&
            (
                (xa_air_v_dst_type(head(dsts)).to_string() == "i64") ||
                (
                    (xa_air_v_dst_type(head(dsts)).to_string() == "b1") &&
                    (
                        pairp(args) &&
                        (
                            pairp(tail(args)) &&
                            (
                                ((xa_air_v_op_type(nth(0, args), valtbl)).to_string() == "i64") &&
                                ((xa_air_v_op_type(nth(1, args), valtbl)).to_string() == "i64")
                            )
                        )
                    )
                )
            )
        );
        if ((!al_truthy(&(i64_ok))) ||
            (!pairp(args)) ||
            (!pairp(tail(args))) ||
            ((op == "l.add") && (nth(1, args) == vec![sym("imm-i"), 0]))) {
            xa_be_a64_hc_count_insts(insts, al_wrap((i + 1)), n, valtbl, cnt_m, ks)
        } else {
            let a0 = nth(0, args);
            let a1 = nth(1, args);
            let r0 = if al_eq(xa_air_v_op_tag(a0), sym("imm-i")) {
                xa_be_a64_hc_add_cnt(xa_air_v_op_arg1(a0), xa_be_a64_hc_imm_weight(op, 0, xa_air_v_op_arg1(a0)), cnt_m, ks)
            } else {
                cons(cnt_m, ks)
            };
            let r1 = if al_eq(xa_air_v_op_tag(a1), sym("imm-i")) {
                xa_be_a64_hc_add_cnt(xa_air_v_op_arg1(a1), xa_be_a64_hc_imm_weight(op, 1, xa_air_v_op_arg1(a1)), head(r0), tail(r0))
            } else {
                r0
            };
            xa_be_a64_hc_count_insts(insts, al_wrap((i + 1)), n, valtbl, head(r1), tail(r1))
        }
    }
}

// local
fn xa_be_a64_hc_count_blks(bids: Val, bm: Val, valtbl: Val, cnt_m: Val, ks: Val) -> Val {
    if bids.is_none() {
        cons(cnt_m, ks)
    } else {
        let iv = bm.get(head(bids));
        let r = xa_be_a64_hc_count_insts(iv, 0, iv.len(), valtbl, cnt_m, ks);
        xa_be_a64_hc_count_blks(tail(bids), bm, valtbl, head(r), tail(r))
    }
}

// local
fn xa_be_a64_hc_pick_best(ks: Val, cnt_m: Val, taken: Val, best_k: Val, best_w: i64) -> Val {
    if ks.is_none() {
        best_k
    } else {
        let k = head(ks);
        let w = cnt_m.get(k);
        if ((!taken.contains_key(k)) && (w > best_w)) {
            xa_be_a64_hc_pick_best(tail(ks), cnt_m, taken, k, w)
        } else {
            xa_be_a64_hc_pick_best(tail(ks), cnt_m, taken, best_k, best_w)
        }
    }
}

// local
fn xa_be_a64_hc_pick_n(ks: Val, cnt_m: Val, valtbl: Val, rem: i64, id: i64, km: Val, ins_acc: Val) -> Val {
    if (rem <= 0) {
        vec![km, reverse(ins_acc), id]
    } else {
        let bk = xa_be_a64_hc_pick_best(ks, cnt_m, km, None, 3);
        if bk.is_none() {
            vec![km, reverse(ins_acc), id]
        } else {
            let fr = xa_air_opt_fresh_var("_a64k_", id, valtbl);
            let vn = head(fr);
            let mi = xa_air_mk_inst(
                vec![vec![vn, "i64"]],
                "l.add",
                vec![vec![sym("imm-i"), bk], vec![sym("imm-i"), 0]],
                None,
                None,
                None
            );
            xa_be_a64_hc_pick_n(ks, cnt_m, valtbl, al_wrap((rem - 1)), tail(fr), map_put(km, bk, vn), cons(mi, ins_acc))
        }
    }
}

// local
fn xa_be_a64_hc_rw_insts(insts: Vec<Val>, i: i64, n: i64, valtbl: Val, km: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        if al_truthy(&(chg)) {
            xa_air_list_to_vec(reverse(acc))
        } else {
            None
        }
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let args = xa_air_inst_args(ins);
        let dsts = xa_air_inst_dsts(ins);
        let i64_ok = (
            pairp(dsts) &&
            (
                (xa_air_v_dst_type(head(dsts)).to_string() == "i64") ||
                (
                    (xa_air_v_dst_type(head(dsts)).to_string() == "b1") &&
                    (
                        pairp(args) &&
                        (
                            pairp(tail(args)) &&
                            (
                                ((xa_air_v_op_type(nth(0, args), valtbl)).to_string() == "i64") &&
                                ((xa_air_v_op_type(nth(1, args), valtbl)).to_string() == "i64")
                            )
                        )
                    )
                )
            )
        );
        if ((!al_truthy(&(i64_ok))) ||
            (!pairp(args)) ||
            (!pairp(tail(args))) ||
            ((op == "l.add") && (nth(1, args) == vec![sym("imm-i"), 0]))) {
            xa_be_a64_hc_rw_insts(insts, al_wrap((i + 1)), n, valtbl, km, cons(ins, acc), chg)
        } else {
            let a0 = nth(0, args);
            let a1 = nth(1, args);
            let h0 = (
                al_eq(xa_air_v_op_tag(a0), sym("imm-i")) &&
                (
                    (xa_be_a64_hc_imm_weight(op, 0, xa_air_v_op_arg1(a0)) > 0) &&
                    km.contains_key(xa_air_v_op_arg1(a0))
                )
            );
            let h1 = (
                al_eq(xa_air_v_op_tag(a1), sym("imm-i")) &&
                (
                    (xa_be_a64_hc_imm_weight(op, 1, xa_air_v_op_arg1(a1)) > 0) &&
                    km.contains_key(xa_air_v_op_arg1(a1))
                )
            );
            if (al_truthy(&(h0)) || al_truthy(&(h1))) {
                let na0 = (if al_truthy(&(h0)) { vec![sym("var"), km.get(xa_air_v_op_arg1(a0))] } else { a0 });
                let na1 = (if al_truthy(&(h1)) { vec![sym("var"), km.get(xa_air_v_op_arg1(a1))] } else { a1 });
                let nins = xa_air_mk_inst(
                    dsts,
                    xa_air_inst_op(ins),
                    cons(na0, cons(na1, tail(tail(args)))),
                    xa_air_inst_facts(ins),
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins)
                );
                xa_be_a64_hc_rw_insts(insts, al_wrap((i + 1)), n, valtbl, km, cons(nins, acc), true)
            } else {
                xa_be_a64_hc_rw_insts(insts, al_wrap((i + 1)), n, valtbl, km, cons(ins, acc), chg)
            }
        }
    }
}

// local
fn xa_be_a64_hc_rw_blks(bids: Val, bm: Val, valtbl: Val, km: Val) -> Val {
    if bids.is_none() {
        bm
    } else {
        let b = head(bids);
        let iv = bm.get(b);
        let nv = xa_be_a64_hc_rw_insts(iv, 0, iv.len(), valtbl, km, None, None);
        xa_be_a64_hc_rw_blks(tail(bids), (if nv.is_none() { bm } else { map_put(bm, b, nv) }), valtbl, km)
    }
}

/// Append hoisted preheader instructions `pins` to `pv`, placing them before a trailing `b1` compare feeding `blk`'s `br`.
// local
fn xa_be_a64_hc_append_pre(pv: Val, blk: Val, pins: Val) -> Val {
    let n = pv.len();
    let tm = xa_air_blk_term(blk);
    let br_var = if ((n > 0) &&
            (!tm.is_none()) &&
            (xa_air_term_op(tm).to_string() == "br") &&
            pairp(xa_air_term_args(tm)) &&
            al_eq(xa_air_v_op_tag(head(xa_air_term_args(tm))), sym("var"))) {
        xa_air_v_op_arg1(head(xa_air_term_args(tm)))
    } else {
        None
    };
    let last = (if br_var.is_none() { None } else { al_vec_ref(pv, al_wrap((n - 1))) });
    let ldsts = (if last.is_none() { None } else { xa_air_inst_dsts(last) });
    let keep_last = (
        (!br_var.is_none()) &&
        (
            pairp(ldsts) &&
            (
                tail(ldsts).is_none() &&
                ((nth(0, head(ldsts)) == br_var) && ((nth(1, head(ldsts))).to_string() == "b1"))
            )
        )
    );
    if al_truthy(&(keep_last)) {
        xa_air_opt_licm_vec_append(pv, 0, al_wrap((n - 1)), xa_append_fast(pins, vec![last]), None)
    } else {
        xa_air_opt_licm_vec_append(pv, 0, n, pins, None)
    }
}

// local
fn xa_be_a64_hc_loops(hdrs: Val, hm: Val, preds_m: Val, rn: Val, rpo: Val, blocks: Val, blkidx: Val, valtbl: Val, bm: Val, entry_ins: Val, id: i64, chg: Val) -> Val {
    if hdrs.is_none() {
        vec![bm, entry_ins, id, chg]
    } else {
        let h = head(hdrs);
        let li = xa_air_opt_licm_loop_info(h, hm, preds_m, rn, rpo, bm, blocks, blkidx, valtbl);
        let bids = nth(1, li);
        let pre = nth(2, li);
        if (pre.is_none() || (!(al_truthy(&(xa_air_opt_lh_loop_safe_p(bids, bm)))))) {
            xa_be_a64_hc_loops(tail(hdrs), hm, preds_m, rn, rpo, blocks, blkidx, valtbl, bm, entry_ins, id, chg)
        } else {
            let cr = xa_be_a64_hc_count_blks(bids, bm, valtbl, HashMap::new(), None);
            let pr = xa_be_a64_hc_pick_n(tail(cr), head(cr), valtbl, 6, id, HashMap::new(), None);
            let km = nth(0, pr);
            let pins = nth(1, pr);
            let id1 = nth(2, pr);
            if pins.is_none() {
                xa_be_a64_hc_loops(tail(hdrs), hm, preds_m, rn, rpo, blocks, blkidx, valtbl, bm, entry_ins, id1, chg)
            } else {
                let bm1 = xa_be_a64_hc_rw_blks(bids, bm, valtbl, km);
                if al_eq(pre, sym("entry")) {
                    xa_be_a64_hc_loops(tail(hdrs), hm, preds_m, rn, rpo, blocks, blkidx, valtbl, bm1, xa_append_fast(entry_ins, pins), id1, true)
                } else {
                    let pv = bm1.get(pre);
                    let npv = xa_be_a64_hc_append_pre(pv, al_vec_ref(blocks, pre), pins);
                    xa_be_a64_hc_loops(tail(hdrs), hm, preds_m, rn, rpo, blocks, blkidx, valtbl, map_put(bm1, pre, npv), entry_ins, id1, true)
                }
            }
        }
    }
}

/// Hoist up to 6 multi-instruction / >12-bit immediates out of call-free natural loops on AArch64.
pub fn xa_be_a64_hoist_loop_consts(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = (if vecp(blocks) { blocks.len() } else { 0 });
    let blkidx = xa_air_fn_blkidx(fn_);
    if ((nb <= 1) ||
        blkidx.is_none() ||
        al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(fn_), "isr"))) ||
        (!(al_truthy(&(xa_air_opt_licm_has_retreat_p(blocks, 0, nb, blkidx))))) ||
        al_truthy(&(xa_air_opt_has_handler_p(blocks, 0, nb))) ||
        al_truthy(&(xa_air_opt_rpo_has_hcase_p(xa_air_opt_licm_iota(0, nb, None), blocks)))) {
        fn_
    } else {
        let valtbl = xa_air_fn_valtbl(fn_);
        let pri = xa_air_opt_blks_pri(blocks, blkidx);
        let preds_m = nth(0, pri);
        let rpo = nth(1, pri);
        let idom = nth(2, pri);
        let hm = xa_air_opt_licm_backedges(rpo, blocks, blkidx, idom, HashMap::new());
        if (hm.len() == 0) {
            fn_
        } else {
            let rn = xa_air_opt_build_rpo_num(rpo, 0, HashMap::new());
            let bm0 = xa_air_opt_licm_bm_init(blocks, 0, nb, HashMap::new());
            let hdrs = xa_air_opt_licm_headers(rpo, hm, None);
            let res = xa_be_a64_hc_loops(hdrs, hm, preds_m, rn, rpo, blocks, blkidx, valtbl, bm0, None, 0, None);
            if (!(al_truthy(&(nth(3, res))))) {
                fn_
            } else {
                let blks = xa_air_opt_licm_blks_from_bm(blocks, 0, nb, nth(0, res), None);
                let blks2 = if (nth(1, res)).is_none() {
                    blks
                } else {
                    xa_air_opt_licm_entry_pre(blks, nth(1, res), blkidx, valtbl)
                };
                xa_air_opt_rebuild_fn(fn_, xa_air_list_to_vec(blks2))
            }
        }
    }
}

/// Owners of the final IR of a dump compile (`ev-p`): `o0` are the owners of the first list of `irs` (the stripped
/// emitted IR), carried through each consecutive pair of `irs` (one post-emission pass's input and output) by
/// xa-be-a64-own-step; nil when not `ev-p`.
pub fn xa_be_a64_own_chain(ev_p: Val, o0: Val, irs: Val) -> Val {
    if (!al_truthy(&(ev_p))) {
        None
    } else if (irs.is_none() || tail(irs).is_none()) {
        o0
    } else {
        xa_be_a64_own_chain(ev_p, xa_be_a64_own_step(head(irs), o0, head(tail(irs))), tail(irs))
    }
}

/// Owners of the output `out` of one pass from its input `in` (owners `oin`, all lists): the same list keeps them, else
/// each output instruction is matched to the input object it is (xa-be-a64-own-match) and the unmatched runs are
/// assigned by xa-be-a64-own-runs.
pub fn xa_be_a64_own_step(in_: Val, oin: Val, out: Val) -> Val {
    if al_eq(in_, out) {
        oin
    } else {
        let iv = xa_air_list_to_vec(in_);
        let ov = xa_air_list_to_vec(oin);
        let xv = xa_air_list_to_vec(out);
        let m = xa_air_list_to_vec(xa_be_a64_own_match(xv, 0, xv.len(), iv, 0, iv.len(), None));
        xa_be_a64_own_runs(m, 0, m.len(), xv, iv, ov, -1, xa_be_a64_own_used(m, 0, m.len(), HashMap::new()), None)
    }
}

/// Input index of each output instruction xv[j, n) (input cursor `p`, `ni` input instructions), on `acc` reversed: the
/// object `eq` to it ahead of the cursor (128 ahead first, then the rest; the cursor moves past it), else behind the
/// cursor (code a pass moved up; the cursor stays), else -1 (a new object).
pub fn xa_be_a64_own_match(xv: Val, j: Val, n: Val, iv: Val, p: Val, ni: Val, acc: Val) -> Val {
    if (j >= n) {
        reverse(acc)
    } else {
        let ins = al_at(xv, j);
        let w = (if (al_wrap((p + 128)) < ni) { al_wrap((p + 128)) } else { ni });
        let q0 = xa_be_a64_ev_find(ins, iv, p, w);
        let q1 = (if (q0 >= 0) { q0 } else { xa_be_a64_ev_find(ins, iv, w, ni) });
        let q = (if (q1 >= 0) { q1 } else { xa_be_a64_ev_find(ins, iv, 0, p) });
        xa_be_a64_own_match(xv, al_wrap((j + 1)), n, iv, (if (q1 >= 0) { al_wrap((q1 + 1)) } else { p }), ni, cons(q, acc))
    }
}

/// Set (map) of the input indices m[j, n) matched by some output instruction (kept or moved code).
pub fn xa_be_a64_own_used(m: Val, j: Val, n: Val, acc: Val) -> Val {
    if (j >= n) {
        acc
    } else if (al_at(m, j) >= 0) {
        xa_be_a64_own_used(m, al_wrap((j + 1)), n, map_put(acc, al_at(m, j), true))
    } else {
        xa_be_a64_own_used(m, al_wrap((j + 1)), n, acc)
    }
}

/// Owners of the output instructions m[j, n) (`m[j]`: input index or -1; `xv` / `iv` the output / input instructions,
/// `ov` the input owners; `pa` the input index of the last forward match; `used` the matched input indices), on `acc`
/// reversed. A run of new objects between forward matches `pa` and `qb` replaced the input instructions D of (pa, qb)
/// that no output instruction is (code the pass moved elsewhere is not replaced); xa-be-a64-own-new-run assigns them.
pub fn xa_be_a64_own_runs(m: Val, j: Val, n: Val, xv: Val, iv: Val, ov: Val, pa: Val, used: Val, acc: Val) -> Val {
    if (j >= n) {
        reverse(acc)
    } else if (al_at(m, j) >= 0) {
        xa_be_a64_own_runs(m, al_wrap((j + 1)), n, xv, iv, ov, (if (al_at(m, j) > pa) { al_at(m, j) } else { pa }), used, cons(al_at(ov, al_at(m, j)), acc))
    } else {
        let e = xa_be_a64_own_run_end(m, j, n);
        let qb = (if (e < n) { xa_be_a64_own_next_fwd(m, e, n, pa, ov.len()) } else { ov.len() });
        let dv = xa_air_list_to_vec(xa_be_a64_own_unused(al_wrap((qb - 1)), pa, used, None));
        let nd = dv.len();
        let one = (if (nd > 0) { xa_be_a64_own_uniq(ov, dv, 0, al_at(ov, al_at(dv, 0))) } else { None });
        xa_be_a64_own_runs(m, e, n, xv, iv, ov, pa, used, xa_be_a64_own_new_run(xv, j, j, e, iv, ov, dv, (if (nd == al_wrap((e - j))) { 0 } else { -1 }), if (one.is_none() || (al_wrap((e - j)) > al_wrap((al_wrap((2 * nd)) + 2)))) {
            None
        } else {
            head(one)
        }, acc, (al_wrap((e - j)) > al_wrap((al_wrap((2 * nd)) + 2)))))
    }
}

/// Owners of the new instructions xv[j, e) replacing the input instructions `dv`, on `acc`: a label is unowned (fill
/// gives it the code after it); a multi-instruction fused branch keeps the hot AIR owner of the branch it replaced in
/// `dv` (leaving 1-for-1 shrink-wrap retargets and inserted branches nil); a diamond `csel`/`csinc`/`csinv`/`csneg`
/// appended after a kept arm instruction (`dv` empty or deleted join labels only) inherits that arm's hot AIR owner so
/// it is not attributed to the join block; else position `i` of a one-for-one rewrite (`i >= 0`) of the same opcode
/// takes its input's owner, else D's single owner `one`, else xa-be-a64-own-source (`j0`: the run's first new
/// instruction; for a run far longer than the code it replaced, `long-p`, only an instruction of an opcode D holds takes
/// an owner).
pub fn xa_be_a64_own_new_run(xv: Val, j0: Val, j: Val, e: Val, iv: Val, ov: Val, dv: Val, i: Val, one: Val, acc: Val, long_p: Val) -> Val {
    if (j >= e) {
        acc
    } else {
        let ins = al_at(xv, j);
        let po = (if pairp(acc) { head(acc) } else { None });
        xa_be_a64_own_new_run(xv, j0, al_wrap((j + 1)), e, iv, ov, dv, (if (i >= 0) { al_wrap((i + 1)) } else { i }), one, cons(
            (if al_eq(head(ins), sym("lbl")) { None } else { (if al_truthy(&(xa_be_a64_ev_br_p(ins))) { if ((!al_truthy(&(long_p))) && (al_wrap((e - j0)) == 1) && (dv.len() > 1)) {
                xa_be_a64_own_br_owner(iv, ov, dv, po)
            } else {
                None
            } } else { (if ((al_wrap((j + 1)) < e) &&
                al_truthy(&(member(
                    head(al_at(xv, al_wrap((j + 1)))),
                    vec![sym("cmp-i"), sym("cmp-r"), sym("cmn-i"), sym("tst-bm")]
                ))) &&
                pairp(xa_be_a64_ev_dst_regs(ins)) &&
                al_truthy(&(xa_be_a64_ev_scratch_only_p(xa_be_a64_ev_dst_regs(ins))))) { None } else { (if (al_truthy(&(member(head(ins), vec![sym("csel"), sym("csinc"), sym("csinv"), sym("csneg")]))) &&
                al_truthy(&(xa_be_a64_own_all_lbls_p(iv, dv, 0))) &&
                vecp(po) &&
                (!(al_truthy(&(al_at(po, 2))))) &&
                (al_at(po, 0) >= 0)) { po } else { (if ((i >= 0) && al_eq(head(al_at(iv, al_at(dv, i))), head(ins))) { al_at(ov, al_at(dv, i)) } else { (if (!one.is_none()) { one } else { (if (dv.len() == 0) { None } else { (if (al_truthy(&(long_p)) && (xa_be_a64_own_nth_op(head(ins), iv, dv, 0, 0) < 0)) { None } else { al_at(ov, xa_be_a64_own_source(ins, iv, dv, xa_be_a64_own_op_count(xv, j0, j, head(ins), 0))) }) }) }) }) }) }) }) }),
            acc
        ), long_p)
    }
}

/// True when every input instruction in dv[i, ..) is a label (no real instruction was replaced in `(pa, qb)`).
pub fn xa_be_a64_own_all_lbls_p(iv: Val, dv: Val, i: Val) -> Val {
    if (i >= dv.len()) {
        true
    } else if (!(al_eq(head(al_at(iv, al_at(dv, i))), sym("lbl")))) {
        None
    } else {
        xa_be_a64_own_all_lbls_p(iv, dv, al_wrap((i + 1)))
    }
}

/// Hot AIR owner of the branch in `dv` that a fused or retargeted branch replaced: prefer the last hot branch in `dv`
/// sharing the preceding owner `po`'s block, else the unique block's last hot branch in `dv`, else nil.
pub fn xa_be_a64_own_br_owner(iv: Val, ov: Val, dv: Val, po: Val) -> Val {
    let pblk = if (vecp(po) && (!(al_truthy(&(al_at(po, 2))))) && (al_at(po, 0) >= 0)) {
        al_at(po, 0)
    } else {
        -1
    };
    let same = (if (pblk >= 0) { xa_be_a64_own_last_br_blk(iv, ov, dv, dv.len(), pblk) } else { None });
    if (!same.is_none()) {
        same
    } else {
        xa_be_a64_own_uniq_br(iv, ov, dv, 0, dv.len(), None)
    }
}

/// Last hot AIR-owned branch in dv[0, e) whose block id equals `blk`, or nil.
pub fn xa_be_a64_own_last_br_blk(iv: Val, ov: Val, dv: Val, e: Val, blk: Val) -> Val {
    if (e <= 0) {
        None
    } else {
        let k = al_at(dv, al_wrap((e - 1)));
        let o = al_at(ov, k);
        if (al_truthy(&(xa_be_a64_ev_br_p(al_at(iv, k)))) &&
            vecp(o) &&
            (!(al_truthy(&(al_at(o, 2))))) &&
            (al_at(o, 0) == blk)) {
            o
        } else {
            xa_be_a64_own_last_br_blk(iv, ov, dv, al_wrap((e - 1)), blk)
        }
    }
}

/// Last hot AIR-owned branch in dv[i, n) when every hot AIR-owned branch in `dv` shares one block (`best`), else nil.
pub fn xa_be_a64_own_uniq_br(iv: Val, ov: Val, dv: Val, i: Val, n: Val, best: Val) -> Val {
    if (i >= n) {
        best
    } else {
        let k = al_at(dv, i);
        let o = al_at(ov, k);
        if (al_truthy(&(xa_be_a64_ev_br_p(al_at(iv, k)))) &&
            vecp(o) &&
            (!(al_truthy(&(al_at(o, 2))))) &&
            (al_at(o, 0) >= 0)) {
            if (best.is_none() || (al_at(o, 0) == al_at(best, 0))) {
                xa_be_a64_own_uniq_br(iv, ov, dv, al_wrap((i + 1)), n, o)
            } else {
                None
            }
        } else {
            xa_be_a64_own_uniq_br(iv, ov, dv, al_wrap((i + 1)), n, best)
        }
    }
}

/// True when every register name of `rs` is the scratch `x16` or `x17`.
pub fn xa_be_a64_ev_scratch_only_p(rs: Val) -> Val {
    if rs.is_none() {
        true
    } else if al_truthy(&(member(head(rs), vec!["x16", "x17"]))) {
        xa_be_a64_ev_scratch_only_p(tail(rs))
    } else {
        None
    }
}

/// Number of the instructions of xv[j, e) with opcode `op`, plus `k`.
pub fn xa_be_a64_own_op_count(xv: Val, j: Val, e: Val, op: Val, k: Val) -> Val {
    if (j >= e) {
        k
    } else if al_eq(head(al_at(xv, j)), op) {
        xa_be_a64_own_op_count(xv, al_wrap((j + 1)), e, op, al_wrap((k + 1)))
    } else {
        xa_be_a64_own_op_count(xv, al_wrap((j + 1)), e, op, k)
    }
}

/// Input indices of (lo, i] that no output instruction matched (`used`), ascending, on `acc`.
pub fn xa_be_a64_own_unused(i: Val, lo: Val, used: Val, acc: Val) -> Val {
    if (i <= lo) {
        acc
    } else if used.contains_key(i) {
        xa_be_a64_own_unused(al_wrap((i - 1)), lo, used, acc)
    } else {
        xa_be_a64_own_unused(al_wrap((i - 1)), lo, used, cons(i, acc))
    }
}

/// Input index among the non-empty `dv` of the instruction a new instruction `ins` was rewritten from: for a register
/// move, the last writing its destination (a move a pass adds restores a register whose value the replaced code
/// computed, such as a shrink-wrap restore of a renamed prefix temporary); else the last of the same opcode writing the
/// same register (a forwarded reload); else the `nth`
/// instruction of the same opcode (`nth`: the earlier new instructions of that opcode in the run; several fused
/// computations keep their order), else the last of the same opcode (a fused computation keeps the opcode of the
/// instruction computing its value; the moves around it are glue), else the last writing `ins`'s first destination
/// register (a pair load of two loads, a fused move), else the first.
pub fn xa_be_a64_own_source(ins: Val, iv: Val, dv: Val, nth: Val) -> Val {
    let ds = xa_be_a64_ev_dst_regs(ins);
    let kw = (if ds.is_none() { -1 } else { xa_be_a64_own_last_writes(head(ds), iv, dv, dv.len()) });
    let km0 = (if pairp(tail(tail(ins))) { xa_be_a64_own_same_tail(ins, iv, dv, dv.len()) } else { -1 });
    let km = (if (km0 >= 0) { km0 } else { (if (pairp(tail(tail(tail(ins)))) &&
        al_truthy(&(member(
            head(ins),
            vec![
                sym("add-i"),
                sym("sub-i"),
                sym("adds-i"),
                sym("subs-i"),
                sym("add-i12"),
                sym("sub-i12"),
                sym("ldur-x"),
                sym("ldr-x"),
                sym("ldur-w"),
                sym("ldr-w"),
                sym("ldur-d"),
                sym("ldr-d"),
                sym("ubfm"),
                sym("sbfm"),
                sym("and-bm"),
                sym("orr-bm"),
                sym("eor-bm"),
                sym("tst-bm")
            ]
        )))) { xa_be_a64_own_same_imm(ins, iv, dv, dv.len()) } else { -1 }) });
    let k0 = xa_be_a64_own_nth_op(head(ins), iv, dv, 0, nth);
    let k = (if (k0 >= 0) { k0 } else { xa_be_a64_own_last_op(head(ins), iv, dv, dv.len()) });
    if (al_truthy(&(member(head(ins), vec![sym("mov-rr"), sym("fmov-dd")]))) && (kw >= 0)) {
        kw
    } else if ((kw >= 0) && (al_at(iv, kw) == ins)) {
        kw
    } else if (km0 >= 0) {
        km0
    } else if ((kw >= 0) && al_eq(head(al_at(iv, kw)), head(ins))) {
        kw
    } else if (km >= 0) {
        km
    } else if (k >= 0) {
        k
    } else if (kw >= 0) {
        kw
    } else {
        al_at(dv, 0)
    }
}

/// Input index of the last of dv[0, e) with the same opcode and identical operands after operand 0 as `ins`, or -1.
pub fn xa_be_a64_own_same_tail(ins: Val, iv: Val, dv: Val, e: Val) -> Val {
    if (e <= 0) {
        -1
    } else {
        let prev = al_at(iv, al_at(dv, al_wrap((e - 1))));
        if (al_eq(head(prev), head(ins)) && (tail(tail(prev)) == tail(tail(ins)))) {
            al_at(dv, al_wrap((e - 1)))
        } else {
            xa_be_a64_own_same_tail(ins, iv, dv, al_wrap((e - 1)))
        }
    }
}

/// Input index of the last of dv[0, e) with the same opcode and identical immediate tail after dst/src as `ins`, or -1.
pub fn xa_be_a64_own_same_imm(ins: Val, iv: Val, dv: Val, e: Val) -> Val {
    if (e <= 0) {
        -1
    } else {
        let prev = al_at(iv, al_at(dv, al_wrap((e - 1))));
        if (al_eq(head(prev), head(ins)) &&
            pairp(tail(tail(tail(prev)))) &&
            (tail(tail(tail(prev))) == tail(tail(tail(ins))))) {
            al_at(dv, al_wrap((e - 1)))
        } else {
            xa_be_a64_own_same_imm(ins, iv, dv, al_wrap((e - 1)))
        }
    }
}

/// Input index of the `k`-th (from 0) of dv[i, ..) with opcode `op`, or -1.
pub fn xa_be_a64_own_nth_op(op: Val, iv: Val, dv: Val, i: Val, k: Val) -> Val {
    if (i >= dv.len()) {
        -1
    } else if (!(al_eq(head(al_at(iv, al_at(dv, i))), op))) {
        xa_be_a64_own_nth_op(op, iv, dv, al_wrap((i + 1)), k)
    } else if (k == 0) {
        al_at(dv, i)
    } else {
        xa_be_a64_own_nth_op(op, iv, dv, al_wrap((i + 1)), al_wrap((k - 1)))
    }
}

/// Input index of the last of dv[0, e) with opcode `op`, or -1.
pub fn xa_be_a64_own_last_op(op: Val, iv: Val, dv: Val, e: Val) -> Val {
    if (e <= 0) {
        -1
    } else if al_eq(head(al_at(iv, al_at(dv, al_wrap((e - 1))))), op) {
        al_at(dv, al_wrap((e - 1)))
    } else {
        xa_be_a64_own_last_op(op, iv, dv, al_wrap((e - 1)))
    }
}

/// Input index of the last of dv[0, e) writing register `r`, or -1.
pub fn xa_be_a64_own_last_writes(r: Val, iv: Val, dv: Val, e: Val) -> Val {
    if (e <= 0) {
        -1
    } else if al_truthy(&(xa_be_a64_ev_writes_p(al_at(iv, al_at(dv, al_wrap((e - 1)))), r))) {
        al_at(dv, al_wrap((e - 1)))
    } else {
        xa_be_a64_own_last_writes(r, iv, dv, al_wrap((e - 1)))
    }
}

/// End of the run of -1 entries of m starting at j (below n).
pub fn xa_be_a64_own_run_end(m: Val, j: Val, n: Val) -> Val {
    if ((j >= n) || (al_at(m, j) >= 0)) {
        j
    } else {
        xa_be_a64_own_run_end(m, al_wrap((j + 1)), n)
    }
}

/// Input index of the first forward match (greater than `pa`) of m[j, n), else `ni`.
pub fn xa_be_a64_own_next_fwd(m: Val, j: Val, n: Val, pa: Val, ni: Val) -> Val {
    if (j >= n) {
        ni
    } else if (al_at(m, j) > pa) {
        al_at(m, j)
    } else {
        xa_be_a64_own_next_fwd(m, al_wrap((j + 1)), n, pa, ni)
    }
}

/// `(list o)` when the owner of every input index dv[i, ..) is `equal` to `o`, else nil.
pub fn xa_be_a64_own_uniq(ov: Val, dv: Val, i: Val, o: Val) -> Val {
    if (i >= dv.len()) {
        vec![o]
    } else if (al_at(ov, al_at(dv, i)) == o) {
        xa_be_a64_own_uniq(ov, dv, al_wrap((i + 1)), o)
    } else {
        None
    }
}

/// `(clean . owners)` of a marked emitted IR list: the instructions without markers and, in parallel, the owner of each:
/// `pro` before the first marker, else `(vec blk idx cold-p)` (`blk = -1`: the prologue's cold tail code).
pub fn xa_be_a64_ev_split(ir: Val, blk: Val, idx: Val, cold_p: Val, seen: Val, clean: Val, owners: Val) -> Val {
    if ir.is_none() {
        cons(reverse(clean), reverse(owners))
    } else {
        let ins = head(ir);
        if (!(al_eq(head(ins), sym("air-mark")))) {
            xa_be_a64_ev_split(tail(ir), blk, idx, cold_p, seen, cons(ins, clean), cons((if al_truthy(&(seen)) { vec![blk, idx, cold_p] } else { sym("pro") }), owners))
        } else if al_eq(nth(1, ins), sym("cold")) {
            xa_be_a64_ev_split(tail(ir), -1, -1, true, true, clean, owners)
        } else if (nth(1, ins) < 0) {
            xa_be_a64_ev_split(tail(ir), al_wrap((-1 - nth(1, ins))), 0, cold_p, true, clean, owners)
        } else {
            xa_be_a64_ev_split(tail(ir), blk, nth(1, ins), cold_p, true, clean, owners)
        }
    }
}

/// The emit result `em` (`(ir . cmod)`) with its evidence markers stripped when `ev-p`.
pub fn xa_be_a64_ev_strip_em(ev_p: Val, em: Val) -> Val {
    if al_truthy(&(ev_p)) {
        cons(head(xa_be_a64_ev_split(head(em), -1, -1, None, None, None, None)), tail(em))
    } else {
        em
    }
}

/// Compile payload `(ir cmod meta)`, extended for a dump compile (`ev-p`) with the bound evidence text of
/// xa-be-a64-csp-bind-ev and the compiled AIR-L function (`(at bind 0)`).
pub fn xa_be_a64_ev_payload(ev_p: Val, ir_list: Val, cmod: Val, meta: Val, bind: Val) -> Val {
    if al_truthy(&(ev_p)) {
        vec![
            ir_list,
            cmod,
            meta,
            xa_be_a64_csp_bind_ev(ir_list, bind, xa_cmod_xcmdata(cmod)),
            al_at(bind, 0)
        ]
    } else {
        vec![ir_list, cmod, meta]
    }
}

/// Index in ev[lo, hi) of the object `eq` to `ins`, or -1.
pub fn xa_be_a64_ev_find(ins: Val, ev: Val, lo: Val, hi: Val) -> Val {
    if (lo >= hi) {
        -1
    } else if al_eq(al_at(ev, lo), ins) {
        lo
    } else {
        xa_be_a64_ev_find(ins, ev, al_wrap((lo + 1)), hi)
    }
}

/// True for an AArch64 MIR op whose operands are all registers and should not be matched by shrink-wrap prefix alignment.
pub fn xa_be_a64_ev_reg_op_p(op: Val) -> Val {
    member(
        op,
        vec![
            sym("mov-rr"),
            sym("cmp-r"),
            sym("cmn-r"),
            sym("tst-r"),
            sym("smulh"),
            sym("umulh"),
            sym("sdiv"),
            sym("udiv"),
            sym("madd"),
            sym("msub"),
            sym("lslv"),
            sym("lsrv"),
            sym("asrv"),
            sym("rorv"),
            sym("fmov-dd"),
            sym("fmov-xd"),
            sym("fmov-dx"),
            sym("fadd-d"),
            sym("fsub-d"),
            sym("fmul-d"),
            sym("fdiv-d"),
            sym("fcmp-d")
        ]
    )
}

/// Owners `os` (a list over the final instructions `v`) with a shrink-wrapped prefix re-aligned: the code a pass moved
/// ahead of the frame push (between the stack check and the first `stp x29, x30, [sp, #-16]!`) is a register-renamed copy
/// of the start of the body, so each of its instructions takes the owner of the next emitted body instruction like it
/// (xa-be-a64-ev-same-op, from the first AIR-owned emitted instruction, 8 ahead at most; register moves, branches and
/// labels, which a pass may create or retarget, are left to the fill), unmatched ones nil.
pub fn xa_be_a64_ev_sw_prefix(v: Val, os: Val, ev: Val, evo: Val) -> Val {
    let pp = xa_be_a64_ev_push_at(v, 0, v.len());
    let b0 = xa_be_a64_ev_first_owned(evo, 0, evo.len());
    if ((pp <= 4) || (b0 < 0) || al_truthy(&(xa_be_a64_ev_exit_in_p(v, 4, pp)))) {
        os
    } else {
        xa_be_a64_ev_sw_loop(v, os, ev, evo, 0, pp, b0, None)
    }
}

/// True when v[i, e) holds a return, trap or call (then the first frame push is no shrink-wrapped prologue but a cold
/// bridge after a frameless body).
pub fn xa_be_a64_ev_exit_in_p(v: Val, i: Val, e: Val) -> Val {
    if (i >= e) {
        None
    } else if al_truthy(&(member(head(al_at(v, i)), vec![sym("ret"), sym("brk"), sym("bl"), sym("blr")]))) {
        true
    } else {
        xa_be_a64_ev_exit_in_p(v, al_wrap((i + 1)), e)
    }
}

/// Index of the first frame push `(stp-pre 29 30 31 -2)` of v[i, n), or -1.
pub fn xa_be_a64_ev_push_at(v: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        -1
    } else if (al_at(v, i) == vec![sym("stp-pre"), 29, 30, 31, -2]) {
        i
    } else {
        xa_be_a64_ev_push_at(v, al_wrap((i + 1)), n)
    }
}

/// Index of the first AIR-owned entry of evo[i, n), or -1.
pub fn xa_be_a64_ev_first_owned(evo: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        -1
    } else if vecp(al_at(evo, i)) {
        i
    } else {
        xa_be_a64_ev_first_owned(evo, al_wrap((i + 1)), n)
    }
}

/// Loop of xa-be-a64-ev-sw-prefix over the owners `os` from final index `j` (prefix end `pp`, emitted cursor `c`).
pub fn xa_be_a64_ev_sw_loop(v: Val, os: Val, ev: Val, evo: Val, j: Val, pp: Val, c: Val, acc: Val) -> Val {
    if os.is_none() {
        reverse(acc)
    } else if ((j < 4) ||
        (j >= pp) ||
        vecp(head(os)) ||
        al_truthy(&(xa_be_a64_ev_br_p(al_at(v, j)))) ||
        al_eq(head(al_at(v, j)), sym("lbl"))) {
        xa_be_a64_ev_sw_loop(v, tail(os), ev, evo, al_wrap((j + 1)), pp, c, cons(head(os), acc))
    } else {
        let hi = (if (al_wrap((c + 12)) < ev.len()) { al_wrap((c + 12)) } else { ev.len() });
        let k = if al_truthy(&(xa_be_a64_ev_reg_op_p(head(al_at(v, j))))) {
            -1
        } else {
            xa_be_a64_ev_same_op(al_at(v, j), ev, evo, c, hi)
        };
        if (k < 0) {
            xa_be_a64_ev_sw_loop(v, tail(os), ev, evo, al_wrap((j + 1)), pp, c, cons(head(os), acc))
        } else {
            xa_be_a64_ev_sw_loop(v, tail(os), ev, evo, al_wrap((j + 1)), pp, al_wrap((k + 1)), cons(al_at(evo, k), acc))
        }
    }
}

/// Index of the first AIR-owned emitted instruction of ev[lo, hi) matching `ins` (exact operands after the first, or
/// for immediate-bearing ops, identical immediate tail after dst/src so shrink-wrap register renames match in order), or -1.
pub fn xa_be_a64_ev_same_op(ins: Val, ev: Val, evo: Val, lo: Val, hi: Val) -> Val {
    if (lo >= hi) {
        -1
    } else if (vecp(al_at(evo, lo)) &&
        al_eq(head(al_at(ev, lo)), head(ins)) &&
        (xa_list_len(al_at(ev, lo)) == xa_list_len(ins)) &&
        ((xa_list_len(ins) < 3) ||
            (tail(tail(al_at(ev, lo))) == tail(tail(ins))) ||
            ((xa_list_len(ins) == 4) &&
                al_truthy(&(member(
                    head(ins),
                    vec![
                        sym("add-r"),
                        sym("sub-r"),
                        sym("adds-r"),
                        sym("subs-r"),
                        sym("mul"),
                        sym("and-r"),
                        sym("orr-r"),
                        sym("eor-r")
                    ]
                )))) ||
            ((xa_list_len(ins) >= 4) &&
                al_truthy(&(member(
                    head(ins),
                    vec![
                        sym("add-i"),
                        sym("sub-i"),
                        sym("adds-i"),
                        sym("subs-i"),
                        sym("ldur-x"),
                        sym("ldr-x"),
                        sym("ldur-w"),
                        sym("ldr-w"),
                        sym("ldur-d"),
                        sym("ldr-d"),
                        sym("ubfm"),
                        sym("sbfm"),
                        sym("and-bm"),
                        sym("orr-bm"),
                        sym("eor-bm"),
                        sym("tst-bm")
                    ]
                ))) &&
                (tail(tail(tail(al_at(ev, lo)))) == tail(tail(tail(ins))))))) {
        lo
    } else {
        xa_be_a64_ev_same_op(ins, ev, evo, al_wrap((lo + 1)), hi)
    }
}

/// Order key of an owner (`pos` maps a block id to its emitted position): 0 for the prologue, hot owners by (block
/// position, index), every cold owner after every hot one and a duplicate copy `K` keyed apart from them.
pub fn xa_be_a64_ev_key(o: Val, pos: Val) -> Val {
    if (!vecp(o)) {
        0
    } else if (al_truthy(&(xa_be_a64_ev_dup_p(o))) && (al_at(o, 3) == 0)) {
        3
    } else if al_truthy(&(xa_be_a64_ev_dup_p(o))) {
        al_wrap((al_wrap((al_at(o, 3) * 2199023255552)) + xa_be_a64_ev_hot_key(o, pos)))
    } else if (al_at(o, 0) < 0) {
        1099511627776
    } else {
        al_wrap(((if al_truthy(&(al_at(o, 2))) { 1099511627776 } else { 0 }) + al_wrap((al_wrap((al_wrap((xa_be_a64_ev_pos_of(pos, al_at(o, 0)) + 1)) * 65536)) + al_wrap((al_at(o, 1) + 1))))))
    }
}

/// Hot order key of the position of owner `o` (xa-be-a64-ev-key of its main owner).
pub fn xa_be_a64_ev_hot_key(o: Val, pos: Val) -> Val {
    al_wrap((al_wrap((al_wrap((xa_be_a64_ev_pos_of(pos, al_at(o, 0)) + 1)) * 65536)) + al_wrap((al_at(o, 1) + 1))))
}

/// Emitted position of block `bid` in the position map `pos` (0 when absent).
pub fn xa_be_a64_ev_pos_of(pos: Val, bid: Val) -> Val {
    let p = pos.get(bid);
    if p.is_none() {
        0
    } else {
        p
    }
}

/// Backward fill of unmatched owners over the reversed owners `rv` and instructions `ri`: each nil takes the owner of
/// the next matched instruction (`nx`), unless a label or unconditional terminator sits between them or the unmatched
/// instruction is a branch (pass glue ending a block, or a branch a pass retargeted, belongs to the code before it), in
/// which case it is left nil for xa-be-a64-ev-fill-fwd. `nl`: a label or terminator boundary was passed.
pub fn xa_be_a64_ev_fill(rv: Val, ri: Val, nx: Val, nl: Val, acc: Val) -> Val {
    if rv.is_none() {
        acc
    } else {
        let m = head(rv);
        let op = head(head(ri));
        let term_p = member(op, vec![sym("ret"), sym("brk"), sym("b"), sym("b-far"), sym("br")]);
        let o = (if (!m.is_none()) { m } else { (if (al_truthy(&(nl)) || al_truthy(&(term_p)) || al_truthy(&(xa_be_a64_ev_br_p(head(ri))))) { None } else { nx }) });
        let nl1 = if m.is_none() {
            (if al_truthy(&(nl)) { nl } else { (if al_eq(op, sym("lbl")) { true } else { term_p }) })
        } else {
            al_eq(op, sym("lbl"))
        };
        xa_be_a64_ev_fill(tail(rv), tail(ri), (if m.is_none() { nx } else { m }), nl1, cons(o, acc))
    }
}

/// True for a branch or return instruction (it ends the code of its owner).
pub fn xa_be_a64_ev_br_p(ins: Val) -> Val {
    member(
        head(ins),
        vec![
            sym("b"),
            sym("b-far"),
            sym("bcond"),
            sym("bcond-far"),
            sym("cbz"),
            sym("cbz-far"),
            sym("cbnz"),
            sym("cbnz-far"),
            sym("tbz"),
            sym("tbz-far"),
            sym("tbnz"),
            sym("tbnz-far"),
            sym("ret"),
            sym("br")
        ]
    )
}

/// Owners `os` of the final instructions `ir` where a cold run that does not begin with a label continues the previous
/// owner (`pv`): out-of-line code a pass placed right after its hot block belongs to that block's range, on `acc`.
pub fn xa_be_a64_ev_cold_lbl(ir: Val, os: Val, pv: Val, acc: Val) -> Val {
    if (ir.is_none() || os.is_none()) {
        reverse(acc)
    } else {
        let o = head(os);
        let cont = if vecp(o) {
            if al_truthy(&(al_at(o, 2))) {
                ((!(o == pv)) && ((!(al_eq(head(head(ir)), sym("lbl")))) && vecp(pv)))
            } else {
                None
            }
        } else {
            None
        };
        let o1 = (if al_truthy(&(cont)) { pv } else { o });
        xa_be_a64_ev_cold_lbl(tail(ir), tail(os), o1, cons(o1, acc))
    }
}

/// True when an unmatched stub body starting at `ir`/`os` ends in a call-free `ret` (a shrink-wrap early exit stub).
// local
fn xa_be_a64_ev_stub_ret_p(ir: Val, os: Val) -> Val {
    if (ir.is_none() || os.is_none() || (!head(os).is_none())) {
        None
    } else if al_eq(head(head(ir)), sym("lbl")) {
        None
    } else if al_truthy(&(member(head(head(ir)), vec![sym("bl"), sym("blr")]))) {
        None
    } else if al_eq(head(head(ir)), sym("ret")) {
        true
    } else if al_truthy(&(member(head(head(ir)), vec![sym("brk"), sym("b"), sym("b-far"), sym("br")]))) {
        None
    } else {
        xa_be_a64_ev_stub_ret_p(tail(ir), tail(os))
    }
}

/// Owners `os` of the final instructions `ir` where code a pass rebuilt in the cold tail (an unmatched label after the
/// cold tail began, up to the next matched instruction) is the cold range of the hot owner of the branch targeting its
/// label (`bo`, xa-be-a64-ev-br-owners), else a stub of the prologue's cold owner `(vec -1 -1 t)` (such as the
/// shrink-wrap exit stubs); `cold-p`: the cold tail began, `stub`: the current stub owner, on `acc`.
pub fn xa_be_a64_ev_stubs(ir: Val, os: Val, cold_p: Val, stub: Val, acc: Val, bo: Val) -> Val {
    if (ir.is_none() || os.is_none()) {
        reverse(acc)
    } else {
        let o = head(os);
        let lbl_p = al_eq(head(head(ir)), sym("lbl"));
        let c1 = (if al_truthy(&(cold_p)) { cold_p } else { (if vecp(o) { al_at(o, 2) } else { None }) });
        let bw = (if al_truthy(&(lbl_p)) { bo.get(nth(1, head(ir))) } else { None });
        let s1 = (if (!o.is_none()) { None } else { (if (al_truthy(&(c1)) && al_truthy(&(lbl_p))) { if (vecp(bw) &&
                (!(al_truthy(&(al_at(bw, 2))))) &&
                (al_at(bw, 0) >= 0) &&
                (!(al_truthy(&(xa_be_a64_ev_stub_ret_p(tail(ir), tail(os))))))) {
            vec![al_at(bw, 0), al_at(bw, 1), true]
        } else {
            vec![-1, -1, true]
        } } else { stub }) });
        xa_be_a64_ev_stubs(tail(ir), tail(os), c1, s1, cons((if (vecp(s1) && o.is_none()) { s1 } else { o }), acc), bo)
    }
}

/// Map `label -> owner` of the first branch with an AIR owner targeting each label of the final instructions `ir`.
pub fn xa_be_a64_ev_br_owners(ir: Val, os: Val, m: Val) -> Val {
    if (ir.is_none() || os.is_none()) {
        m
    } else {
        let ins = head(ir);
        let op = head(ins);
        let tg = (if (al_eq(op, sym("b")) || al_eq(op, sym("b-far"))) { nth(1, ins) } else { (if (al_eq(op, sym("bcond")) ||
            al_eq(op, sym("bcond-far")) ||
            al_eq(op, sym("cbz")) ||
            al_eq(op, sym("cbnz")) ||
            al_eq(op, sym("cbz-far")) ||
            al_eq(op, sym("cbnz-far"))) { nth(2, ins) } else { (if (al_eq(op, sym("tbz")) ||
            al_eq(op, sym("tbnz")) ||
            al_eq(op, sym("tbz-far")) ||
            al_eq(op, sym("tbnz-far"))) { nth(3, ins) } else { None }) }) });
        xa_be_a64_ev_br_owners(tail(ir), tail(os), if ((!tg.is_none()) && vecp(head(os)) && m.get(tg).is_none()) {
            map_put(m, tg, head(os))
        } else {
            m
        })
    }
}

/// Owner vector `ov` with every machine call that no AIR call of its owner matches moved to the nearest earlier AIR call
/// of the same block it matches, or (when a stray block stole the run after a previous block's label) to the nearest
/// matching AIR call at or after the immediately preceding run's owner, from index `j`.
pub fn xa_be_a64_ev_call_own(v: Val, ov: Val, afn: Val, fn_lbl_map: Val, j: Val, n: Val) -> Val {
    if (j >= n) {
        ov
    } else {
        let m = al_at(v, j);
        let o = al_at(ov, j);
        let ok = if (!(al_eq(head(m), sym("bl")) || al_eq(head(m), sym("blr")))) {
            true
        } else {
            if (!vecp(o)) {
                true
            } else {
                al_or(
                    al_at(o, 2),
                    || if (al_at(o, 0) < 0) {
                        true
                    } else {
                        xa_be_a64_ev_call_match_p(xa_be_a64_ev_air_ins(afn, al_at(o, 0), al_at(o, 1)), m, None, fn_lbl_map)
                    }
                )
            }
        };
        let i2 = if al_truthy(&(ok)) {
            -1
        } else {
            xa_be_a64_ev_prev_call(afn, al_at(o, 0), al_wrap((al_at(o, 1) - 1)), m, fn_lbl_map)
        };
        let rs = (if (i2 >= 0) { xa_be_a64_ev_run_start(ov, j, o) } else { -1 });
        let i2_ok = if (i2 >= 0) {
            if (rs <= 0) {
                true
            } else {
                {
                    let po = al_at(ov, al_wrap((rs - 1)));
                    (!(vecp(po) &&
                        (!(al_truthy(&(al_at(po, 2))))) &&
                        (al_at(po, 0) == al_at(o, 0)) &&
                        (al_at(po, 1) > i2)))
                }
            }
        } else {
            None
        };
        let pb = if (al_truthy(&(ok)) || al_truthy(&(i2_ok))) {
            None
        } else {
            xa_be_a64_ev_prev_blk_call(ov, j, o, afn, m, fn_lbl_map)
        };
        let ov1 = (if al_truthy(&(ok)) { ov } else { (if al_truthy(&(i2_ok)) { xa_be_a64_ev_reown(ov, j, o, vec![al_at(o, 0), i2, None]) } else { (if pairp(pb) { xa_be_a64_ev_reown_stubs(v, xa_be_a64_ev_reown_range(ov, head(pb), j, tail(pb)), head(pb), j, tail(pb), n) } else { ov }) }) });
        xa_be_a64_ev_call_own(v, ov1, afn, fn_lbl_map, al_wrap((j + 1)), n)
    }
}

/// If the run of `o` containing user or `rt_b_*` call `m` at `j` follows (within up to 2 preceding hot runs) a hot owner
/// `po` whose block has a matching AIR call at or after `(at po 1)`, return `(rs2 . (vec bid idx nil))` so re-owning
/// `[rs2 .. j]` keeps the block contiguous; else nil.
pub fn xa_be_a64_ev_prev_blk_call(ov: Val, j: Val, o: Val, afn: Val, m: Val, fn_lbl_map: Val) -> Val {
    if (al_eq(head(m), sym("bl")) &&
        stringp(nth(1, m)) &&
        ((!(al_truthy(&(string_eq_at(nth(1, m), 0, "rt_"))))) ||
            al_truthy(&(string_eq_at(nth(1, m), 0, "rt_b_"))))) {
        xa_be_a64_ev_prev_blk_call_k(ov, xa_be_a64_ev_run_start(ov, j, o), afn, m, fn_lbl_map, 3)
    } else {
        None
    }
}

/// Walk back up to `k` preceding runs from `rs` looking for a hot owner whose block has a matching AIR call.
pub fn xa_be_a64_ev_prev_blk_call_k(ov: Val, rs: Val, afn: Val, m: Val, fn_lbl_map: Val, k: Val) -> Val {
    if ((rs <= 0) || (k <= 0)) {
        None
    } else {
        let po = al_at(ov, al_wrap((rs - 1)));
        if (vecp(po) &&
            (!(al_truthy(&(al_at(po, 2))))) &&
            (!al_truthy(&(xa_be_a64_ev_dup_p(po)))) &&
            (al_at(po, 0) >= 0)) {
            let i3 = xa_be_a64_ev_next_call(afn, al_at(po, 0), al_at(po, 1), m, fn_lbl_map);
            if (i3 >= 0) {
                cons(rs, vec![al_at(po, 0), i3, None])
            } else {
                xa_be_a64_ev_prev_blk_call_k(ov, xa_be_a64_ev_run_start(ov, al_wrap((rs - 1)), po), afn, m, fn_lbl_map, al_wrap((k - 1)))
            }
        } else {
            None
        }
    }
}

/// `ov` with owner `nw` on every index in `[lo, hi]`.
pub fn xa_be_a64_ev_reown_range(ov: Val, lo: Val, hi: Val, nw: Val) -> Val {
    if (lo > hi) {
        ov
    } else {
        xa_be_a64_ev_reown_range(map_put(ov, lo, nw), al_wrap((lo + 1)), hi, nw)
    }
}

/// After re-owning v[lo, hi] to hot owner `nw`, re-own any cold trap stub whose entry label is targeted by a branch in
/// v[lo, hi] to `(vec (at nw 0) (at nw 1) t)` so the stub remains owned by its entering hot range.
pub fn xa_be_a64_ev_reown_stubs(v: Val, ov: Val, lo: Val, hi: Val, nw: Val, n: Val) -> Val {
    if (lo > hi) {
        ov
    } else {
        let tg = xa_be_a64_ev_br_tgt(al_at(v, lo));
        xa_be_a64_ev_reown_stubs(v, if tg.is_none() {
            ov
        } else {
            xa_be_a64_ev_reown_stub_lbl(v, ov, tg, vec![al_at(nw, 0), al_at(nw, 1), true], 0, n)
        }, al_wrap((lo + 1)), hi, nw, n)
    }
}

/// If `(lbl tg)` at index `i` starts a cold run in `ov`, re-own that cold run to `cnw`.
pub fn xa_be_a64_ev_reown_stub_lbl(v: Val, ov: Val, tg: Val, cnw: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        ov
    } else if (al_eq(head(al_at(v, i)), sym("lbl")) && (nth(1, al_at(v, i)) == tg)) {
        let o = al_at(ov, i);
        if (vecp(o) && al_truthy(&(al_at(o, 2)))) {
            xa_be_a64_ev_reown_range(ov, i, al_wrap((xa_be_a64_ev_same_run(ov, i, n, o) - 1)), cnw)
        } else {
            ov
        }
    } else {
        xa_be_a64_ev_reown_stub_lbl(v, ov, tg, cnw, al_wrap((i + 1)), n)
    }
}

/// First index of the contiguous run of owner `o` ending at or after `j`.
pub fn xa_be_a64_ev_run_start(ov: Val, j: Val, o: Val) -> Val {
    if ((j <= 0) || (!(al_at(ov, al_wrap((j - 1))) == o))) {
        j
    } else {
        xa_be_a64_ev_run_start(ov, al_wrap((j - 1)), o)
    }
}

/// Index of the first AIR call at or after `i` in block `bid` matching machine call `m`, or -1.
pub fn xa_be_a64_ev_next_call(afn: Val, bid: Val, i: Val, m: Val, fn_lbl_map: Val) -> Val {
    let ni = xa_air_v_ninsts(xa_air_blk_insts(xa_air_v_blk_at(xa_air_fn_blocks(afn), bid)));
    if (i >= ni) {
        -1
    } else if al_truthy(&(xa_be_a64_ev_call_match_p(xa_be_a64_ev_air_ins(afn, bid, i), m, None, fn_lbl_map))) {
        i
    } else {
        xa_be_a64_ev_next_call(afn, bid, al_wrap((i + 1)), m, fn_lbl_map)
    }
}

/// Index of the nearest AIR call at or before `i` in block `bid` matching machine call `m`, or -1.
pub fn xa_be_a64_ev_prev_call(afn: Val, bid: Val, i: Val, m: Val, fn_lbl_map: Val) -> Val {
    if (i < 0) {
        -1
    } else if al_truthy(&(xa_be_a64_ev_call_match_p(xa_be_a64_ev_air_ins(afn, bid, i), m, None, fn_lbl_map))) {
        i
    } else {
        xa_be_a64_ev_prev_call(afn, bid, al_wrap((i - 1)), m, fn_lbl_map)
    }
}

/// `ov` with owner `nw` on index `j` and on every earlier index of the same run (owner `o`).
pub fn xa_be_a64_ev_reown(ov: Val, j: Val, o: Val, nw: Val) -> Val {
    if ((j < 0) || (!(al_at(ov, j) == o))) {
        ov
    } else {
        xa_be_a64_ev_reown(map_put(ov, j, nw), al_wrap((j - 1)), o, nw)
    }
}

/// Map `block label -> bid` of the blocks of the emitted order `ord` (labels `lm`, xa-be-a64-block-label).
pub fn xa_be_a64_ev_blk_lbls(lm: Val, ord: Val, m: Val) -> Val {
    if ord.is_none() {
        m
    } else {
        xa_be_a64_ev_blk_lbls(lm, tail(ord), map_put(m, xa_be_a64_block_label(lm, head(ord)), head(ord)))
    }
}

/// Owners `os` of the final instructions `ir` with every block label forced to the first instruction of its AIR block
/// (a pass may rebuild a label object, but its name keeps the block), on `acc`.
pub fn xa_be_a64_ev_force_lbls(ir: Val, os: Val, bl_m: Val, acc: Val) -> Val {
    if (ir.is_none() || os.is_none()) {
        reverse(acc)
    } else {
        let ins = head(ir);
        let bid = (if al_eq(head(ins), sym("lbl")) { bl_m.get(nth(1, ins)) } else { None });
        xa_be_a64_ev_force_lbls(tail(ir), tail(os), bl_m, cons((if bid.is_none() { head(os) } else { vec![bid, 0, None] }), acc))
    }
}

/// Owners `os` with every prologue owner after the first AIR owner cleared (prologue code a pass moved into a block, such
/// as a cold-call bridge frame, belongs to the code it now precedes), on `acc` (`seen`: an AIR owner was passed).
pub fn xa_be_a64_ev_late_pro(os: Val, seen: Val, acc: Val) -> Val {
    if os.is_none() {
        reverse(acc)
    } else {
        let o = head(os);
        xa_be_a64_ev_late_pro(tail(os), (if al_truthy(&(seen)) { seen } else { vecp(o) }), cons((if (al_truthy(&(seen)) && al_eq(o, sym("pro"))) { None } else { o }), acc))
    }
}

/// Forward fill of the owners xa-be-a64-ev-fill left nil with the previous owner (`pv`), on `acc`.
pub fn xa_be_a64_ev_fill_fwd(os: Val, pv: Val, acc: Val) -> Val {
    if os.is_none() {
        reverse(acc)
    } else {
        let o = (if head(os).is_none() { pv } else { head(os) });
        xa_be_a64_ev_fill_fwd(tail(os), o, cons(o, acc))
    }
}

/// Forward repair of the owners `os` so each block's hot ranges come in instruction order and form one group (cold
/// ranges may sit between them or between blocks, one per owner): a prologue owner after the body began, an earlier
/// instruction of the current hot block (`hc`), an owner of a closed block or cold owner takes the current owner `cur`
/// (`closed`: closed block ids and cold owner keys), on `acc`.
pub fn xa_be_a64_ev_mono(os: Val, pos: Val, cur: Val, hc: Val, closed: Val, acc: Val) -> Val {
    if os.is_none() {
        reverse(acc)
    } else if al_truthy(&(xa_be_a64_ev_dup_p(head(os)))) {
        xa_be_a64_ev_mono(tail(os), pos, (if vecp(cur) { vec![-1, -1, None, 0] } else { cur }), hc, if (vecp(cur) && al_truthy(&(al_at(cur, 2)))) {
            map_put(closed, xa_be_a64_ev_key(cur, pos), true)
        } else {
            closed
        }, cons(head(os), acc))
    } else {
        let o = head(os);
        let ok = (if (!vecp(o)) { (!vecp(cur)) } else { (if al_truthy(&(al_at(o, 2))) { ((al_at(o, 0) < 0) || ((o == cur) || (!(closed.contains_key(xa_be_a64_ev_key(o, pos)))))) } else { (if (vecp(cur) && al_truthy(&(al_at(cur, 2)))) { None } else { (if (!vecp(hc)) { (!(closed.contains_key(al_at(o, 0)))) } else { (if (al_at(o, 0) == al_at(hc, 0)) { (if (cur == hc) { (al_at(o, 1) >= al_at(hc, 1)) } else { (al_at(o, 1) > al_at(hc, 1)) }) } else { (!(closed.contains_key(al_at(o, 0)))) }) }) }) }) });
        let o1 = (if al_truthy(&(ok)) { o } else { cur });
        let c1 = if (al_truthy(&(ok)) && vecp(cur) && al_truthy(&(al_at(cur, 2))) && (!(o == cur))) {
            map_put(closed, xa_be_a64_ev_key(cur, pos), true)
        } else {
            closed
        };
        let c2 = if (al_truthy(&(ok)) &&
                vecp(o) &&
                (!(al_truthy(&(al_at(o, 2))))) &&
                vecp(hc) &&
                (!(al_at(o, 0) == al_at(hc, 0)))) {
            map_put(c1, al_at(hc, 0), true)
        } else {
            c1
        };
        xa_be_a64_ev_mono(tail(os), pos, o1, (if (al_truthy(&(ok)) && vecp(o) && (!(al_truthy(&(al_at(o, 2)))))) { o } else { hc }), c2, cons(o1, acc))
    }
}

/// True for a duplicate owner `(vec bid idx nil K)` (copy `K` of a hot instruction's code, xa-be-a64-ev-mark-dups).
pub fn xa_be_a64_ev_dup_p(o: Val) -> Val {
    (vecp(o) && (o.len() == 4))
}

/// Owners `os` of the final instructions `ir` with the code a pass copied marked as duplicates: the runs of each hot AIR
/// position (maximal stretches of its instructions with no other position's code between, labels aside) are found
/// (xa-be-a64-ev-pos-runs); the main run is the one holding a call, else the one best placed among its block's
/// neighbours (xa-be-a64-ev-run-score), else the first; every other run without a call becomes copy `K` (`(vec bid
/// idx nil K)`, K counting from 1 in machine order).
pub fn xa_be_a64_ev_mark_dups(ir: Val, os: Val) -> Val {
    let ov = xa_air_list_to_vec(os);
    let iv = xa_air_list_to_vec(ir);
    let pp = xa_be_a64_ev_sw_push(iv);
    let rs = xa_be_a64_ev_pos_runs(iv, ov, 0, ov.len(), None, -1, HashMap::new());
    let mains = al_map_fold((|m, k, runs| {
        map_put(m, k, xa_be_a64_ev_main_run(iv, ov, xa_be_a64_ev_after_runs(runs, pp, runs)))
    }), HashMap::new(), rs);
    xa_be_a64_ev_dup_apply(iv, ov, 0, ov.len(), rs, mains, HashMap::new(), None, pp)
}

/// Index of the frame push of a shrink-wrapped prefix (the first `stp x29, x30, [sp, #-16]!` past the entry stack check
/// that no label precedes: the prefix falls into it), or -1 (a push at the entry, or only trap-stub pushes).
pub fn xa_be_a64_ev_sw_push(iv: Val) -> Val {
    let p = xa_be_a64_ev_push_at(iv, 0, iv.len());
    if al_truthy(&(xa_be_a64_ev_sw_join_p(iv, p, iv.len()))) {
        p
    } else {
        -1
    }
}

/// True when a call, trap or return comes in v[j, n) before any label or branch (the push opens a trap stub or an
/// out-of-line call frame, no shrink-wrapped body).
pub fn xa_be_a64_ev_stub_after_p(iv: Val, j: Val, n: Val) -> Val {
    if (j >= n) {
        true
    } else if al_truthy(&(member(head(al_at(iv, j)), vec![sym("bl"), sym("blr"), sym("brk"), sym("ret")]))) {
        true
    } else if (al_eq(head(al_at(iv, j)), sym("lbl")) || al_truthy(&(xa_be_a64_ev_br_p(al_at(iv, j))))) {
        None
    } else {
        xa_be_a64_ev_stub_after_p(iv, al_wrap((j + 1)), n)
    }
}

/// The runs of `runs` starting after the shrink-wrap push `pp` (the loop or body copy is the main one), else `dflt`.
pub fn xa_be_a64_ev_after_runs(runs: Val, pp: Val, dflt: Val) -> Val {
    let a = xa_be_a64_ev_runs_after(runs, pp, None);
    if ((pp < 0) || a.is_none()) {
        dflt
    } else {
        a
    }
}

/// The runs of `runs` starting after `pp`, on `acc` (in order).
pub fn xa_be_a64_ev_runs_after(runs: Val, pp: Val, acc: Val) -> Val {
    if runs.is_none() {
        reverse(acc)
    } else if (head(head(runs)) > pp) {
        xa_be_a64_ev_runs_after(tail(runs), pp, cons(head(runs), acc))
    } else {
        xa_be_a64_ev_runs_after(tail(runs), pp, acc)
    }
}

/// Hot AIR position key `(bid . idx)` of owner `o`, or nil.
pub fn xa_be_a64_ev_pos_key(o: Val) -> Val {
    if (vecp(o) && (o.len() == 3) && (!(al_truthy(&(al_at(o, 2))))) && (al_at(o, 0) >= 0)) {
        cons(al_at(o, 0), al_at(o, 1))
    } else {
        None
    }
}

/// Map `key -> ((start . end) ...)` (machine order) of the runs of every hot position over ov[j, n) (`cur` the open
/// run's key, `s` its start).
pub fn xa_be_a64_ev_pos_runs(iv: Val, ov: Val, j: Val, n: Val, cur: Val, s: Val, m: Val) -> Val {
    if (j >= n) {
        xa_be_a64_ev_run_close(m, cur, s, n)
    } else {
        let k = if al_eq(head(al_at(iv, j)), sym("lbl")) {
            sym("skip")
        } else {
            xa_be_a64_ev_pos_key(al_at(ov, j))
        };
        if al_eq(k, sym("skip")) {
            xa_be_a64_ev_pos_runs(iv, ov, al_wrap((j + 1)), n, cur, s, m)
        } else if (k == cur) {
            xa_be_a64_ev_pos_runs(iv, ov, al_wrap((j + 1)), n, cur, s, m)
        } else {
            xa_be_a64_ev_pos_runs(iv, ov, al_wrap((j + 1)), n, k, j, xa_be_a64_ev_run_close(m, cur, s, j))
        }
    }
}

/// `m` with the run `(s . e)` of key `k` appended (no run when `k` is nil).
pub fn xa_be_a64_ev_run_close(m: Val, k: Val, s: Val, e: Val) -> Val {
    if (k.is_none() || (s < 0)) {
        m
    } else {
        map_put(m, k, append((if m.contains_key(k) { m.get(k) } else { None }), vec![cons(s, e)]))
    }
}

/// Main run of a position among its runs `runs`: the first holding a call, else the first of the highest
/// xa-be-a64-ev-run-score.
pub fn xa_be_a64_ev_main_run(iv: Val, ov: Val, runs: Val) -> Val {
    let c = xa_be_a64_ev_call_run(iv, runs);
    if pairp(c) {
        c
    } else {
        xa_be_a64_ev_best_run(iv, ov, runs, None, -1)
    }
}

/// First run of `runs` holding a call, or nil.
pub fn xa_be_a64_ev_call_run(iv: Val, runs: Val) -> Val {
    if runs.is_none() {
        None
    } else if al_truthy(&(xa_be_a64_ev_has_call_p(iv, head(head(runs)), tail(head(runs))))) {
        head(runs)
    } else {
        xa_be_a64_ev_call_run(iv, tail(runs))
    }
}

/// First run of the highest score in `runs` (best `b` of score `bs` so far).
pub fn xa_be_a64_ev_best_run(iv: Val, ov: Val, runs: Val, b: Val, bs: Val) -> Val {
    if runs.is_none() {
        b
    } else {
        let sc = xa_be_a64_ev_run_score(iv, ov, head(runs));
        if (sc > bs) {
            xa_be_a64_ev_best_run(iv, ov, tail(runs), head(runs), sc)
        } else {
            xa_be_a64_ev_best_run(iv, ov, tail(runs), b, bs)
        }
    }
}

/// Placement score of the run `r` = `(s . e)` of position `(bid, idx)`: one for the owned instruction before it (labels
/// aside) of the same block at a position not after it, one for the one after it of the same block at a position not
/// before it.
pub fn xa_be_a64_ev_run_score(iv: Val, ov: Val, r: Val) -> Val {
    let o = al_at(ov, head(r));
    let p = xa_be_a64_ev_prev_owned(iv, ov, al_wrap((head(r) - 1)));
    let x = xa_be_a64_ev_next_owned(iv, ov, tail(r), ov.len());
    al_wrap(((if (vecp(p) && (al_at(p, 0) == al_at(o, 0)) && (al_at(p, 1) <= al_at(o, 1))) { 1 } else { 0 }) + (if (vecp(x) && (al_at(x, 0) == al_at(o, 0)) && (al_at(x, 1) >= al_at(o, 1))) { 1 } else { 0 })))
}

/// Owner of the last hot-owned non-label instruction of ov[0, j], or nil.
pub fn xa_be_a64_ev_prev_owned(iv: Val, ov: Val, j: Val) -> Val {
    if (j < 0) {
        None
    } else if ((!(al_eq(head(al_at(iv, j)), sym("lbl")))) && pairp(xa_be_a64_ev_pos_key(al_at(ov, j)))) {
        al_at(ov, j)
    } else {
        xa_be_a64_ev_prev_owned(iv, ov, al_wrap((j - 1)))
    }
}

/// Owner of the first hot-owned non-label instruction of ov[j, n), or nil.
pub fn xa_be_a64_ev_next_owned(iv: Val, ov: Val, j: Val, n: Val) -> Val {
    if (j >= n) {
        None
    } else if ((!(al_eq(head(al_at(iv, j)), sym("lbl")))) && pairp(xa_be_a64_ev_pos_key(al_at(ov, j)))) {
        al_at(ov, j)
    } else {
        xa_be_a64_ev_next_owned(iv, ov, al_wrap((j + 1)), n)
    }
}

/// Owners ov[j, n) on `acc` reversed with every run of a position other than its main one (`mains`) and without a call
/// marked as copy `K` (`kd`: copies so far per position; a label inside a run keeps its owner); the copy of body code a
/// shrink-wrapped prefix runs before the frame push at `pp` is a duplicate whatever precedes it.
pub fn xa_be_a64_ev_dup_apply(iv: Val, ov: Val, j: Val, n: Val, rs: Val, mains: Val, kd: Val, acc: Val, pp: Val) -> Val {
    if (j >= n) {
        reverse(acc)
    } else {
        let o = al_at(ov, j);
        let k = xa_be_a64_ev_pos_key(o);
        let r = (if k.is_none() { None } else { xa_be_a64_ev_run_of_idx(rs.get(k), j) });
        let pre = ((pp >= 0) && (pairp(r) && (head(r) < pp)));
        let cand = if pairp(r) {
            if (!(r == mains.get(k))) {
                if (!(al_eq(head(al_at(iv, j)), sym("lbl")))) {
                    if al_truthy(&(if al_truthy(&(pre)) {
                            pre
                        } else {
                            (!(al_truthy(&(xa_be_a64_ev_pro_before_p(iv, ov, al_wrap((head(r) - 1)))))))
                        })) {
                        if (!(al_truthy(&(xa_be_a64_ev_has_call_p(iv, head(r), tail(r)))))) {
                            xa_be_a64_ev_copy_like_p(iv, head(r), tail(r), mains.get(k))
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
        let pz = if al_truthy(&(cand)) {
            xa_be_a64_ev_prev_owned(iv, ov, al_wrap((head(r) - 1)))
        } else {
            None
        };
        let nz = (if al_truthy(&(cand)) { xa_be_a64_ev_next_owned(iv, ov, tail(r), n) } else { None });
        let lo = if (al_truthy(&(cand)) &&
                (head(r) > 0) &&
                al_eq(head(al_at(iv, al_wrap((head(r) - 1)))), sym("lbl"))) {
            al_at(ov, al_wrap((head(r) - 1)))
        } else {
            None
        };
        let lb = if al_truthy(&(cand)) {
            (
                vecp(lo) &&
                (vecp(nz) && ((al_at(lo, 0) == al_at(nz, 0)) && (!al_truthy(&(xa_be_a64_ev_dup_p(nz))))))
            )
        } else {
            None
        };
        let stray = if (!al_truthy(&(pre))) {
            if al_truthy(&(lb)) {
                lb
            } else {
                (if al_truthy(&(cand)) { (vecp(pz) && (pz == nz)) } else { None })
            }
        } else {
            None
        };
        let dup = (if al_truthy(&(cand)) { (!al_truthy(&(stray))) } else { None });
        let first_p = (if al_truthy(&(dup)) { (j == xa_be_a64_ev_run_first(iv, head(r))) } else { None });
        let kk = if al_truthy(&(dup)) {
            if al_truthy(&(first_p)) {
                al_wrap(((if kd.contains_key(k) { kd.get(k) } else { 0 }) + 1))
            } else {
                kd.get(k)
            }
        } else {
            0
        };
        xa_be_a64_ev_dup_apply(iv, ov, al_wrap((j + 1)), n, rs, mains, (if al_truthy(&(first_p)) { map_put(kd, k, kk) } else { kd }), cons(
            (if al_truthy(&(dup)) { vec![al_at(o, 0), al_at(o, 1), None, kk] } else { (if al_truthy(&(stray)) { (if al_truthy(&(lb)) { lo } else { pz }) } else { o }) }),
            acc
        ), pp)
    }
}

/// True when the opcodes of v[s, e) but labels, branches and register moves are, in order, those the main run `m` =
/// `(ms . me)` starts with, and some computation is copied when the run branches (the shape alien-ir-verify demands of a
/// duplicate range: a copy of the start of its position's code; frame pushes or glue a pass attached are no copy).
pub fn xa_be_a64_ev_copy_like_p(iv: Val, s: Val, e: Val, m: Val) -> Val {
    let d = xa_be_a64_ev_ops_of(iv, s, e, None);
    if pairp(m) {
        if al_truthy(&(xa_be_a64_ev_ops_prefix_p(reverse(d), reverse(xa_be_a64_ev_ops_of(iv, head(m), tail(m), None))))) {
            (pairp(d) || (!(al_truthy(&(xa_be_a64_ev_br_in_p(iv, s, e))))))
        } else {
            None
        }
    } else {
        None
    }
}

/// Opcodes of v[s, e) but labels, branches and register moves, reversed on `acc`.
pub fn xa_be_a64_ev_ops_of(iv: Val, s: Val, e: Val, acc: Val) -> Val {
    if (s >= e) {
        acc
    } else if (al_truthy(&(member(head(al_at(iv, s)), vec![sym("lbl"), sym("mov-rr"), sym("fmov-dd")]))) ||
        al_truthy(&(xa_be_a64_ev_br_p(al_at(iv, s))))) {
        xa_be_a64_ev_ops_of(iv, al_wrap((s + 1)), e, acc)
    } else {
        xa_be_a64_ev_ops_of(iv, al_wrap((s + 1)), e, cons(head(al_at(iv, s)), acc))
    }
}

/// True when list `a` is a prefix of list `b`.
pub fn xa_be_a64_ev_ops_prefix_p(a: Val, b: Val) -> Val {
    if a.is_none() {
        true
    } else if b.is_none() {
        None
    } else if al_eq(head(a), head(b)) {
        xa_be_a64_ev_ops_prefix_p(tail(a), tail(b))
    } else {
        None
    }
}

/// True when v[s, e) holds a branch.
pub fn xa_be_a64_ev_br_in_p(iv: Val, s: Val, e: Val) -> Val {
    if (s >= e) {
        None
    } else if al_truthy(&(xa_be_a64_ev_br_p(al_at(iv, s)))) {
        true
    } else {
        xa_be_a64_ev_br_in_p(iv, al_wrap((s + 1)), e)
    }
}

/// First index of iv[s, e) with opcode `op`, or -1.
pub fn xa_be_a64_own_op_in(iv: Val, op: Val, s: Val, e: Val) -> Val {
    if (s >= e) {
        -1
    } else if al_eq(head(al_at(iv, s)), op) {
        s
    } else {
        xa_be_a64_own_op_in(iv, op, al_wrap((s + 1)), e)
    }
}

/// Owners `ds` (marked by xa-be-a64-ev-mark-dups) with each duplicate extended over the unowned branches right after
/// it (`ms`: the owners before marking; no label between: the branches a pass appended to its copy), on `acc` (`pd`: the
/// duplicate the open copy continues).
pub fn xa_be_a64_ev_dup_ext(ir: Val, ds: Val, ms: Val, pd: Val, acc: Val) -> Val {
    if (ir.is_none() || ds.is_none()) {
        reverse(acc)
    } else {
        let d = head(ds);
        let ext = if d.is_none() {
            if head(ms).is_none() {
                (if vecp(pd) { xa_be_a64_ev_br_p(head(ir)) } else { None })
            } else {
                None
            }
        } else {
            None
        };
        let o = (if al_truthy(&(ext)) { pd } else { d });
        xa_be_a64_ev_dup_ext(tail(ir), tail(ds), tail(ms), (if al_truthy(&(xa_be_a64_ev_dup_p(d))) { d } else { (if al_truthy(&(ext)) { pd } else { None }) }), cons(o, acc))
    }
}

/// The final owners (a list): the baseline tiling `bv` (filled and made monotone without duplicates) with each
/// duplicate run of `dv` laid over it where it does not split one position's range of `bv` (the owner of `bv` right
/// before it and the next owner after it, labels aside, differ: the copy sits between two positions' code, not inside
/// one), from index `j`.
pub fn xa_be_a64_ev_dup_overlay(iv: Val, bv: Val, dv: Val, j: Val, n: Val, acc: Val, pp: Val) -> Val {
    if (j >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else if (!(al_truthy(&(xa_be_a64_ev_dup_p(al_at(dv, j)))))) {
        xa_be_a64_ev_dup_overlay(iv, bv, dv, al_wrap((j + 1)), n, cons(al_at(bv, j), acc), pp)
    } else {
        let e = xa_be_a64_ev_same_run(dv, j, n, al_at(dv, j));
        let b0 = (if (j > 0) { al_at(bv, al_wrap((j - 1))) } else { None });
        let b1 = (if (e < n) { al_at(bv, e) } else { None });
        let d = al_at(dv, j);
        let mf = xa_be_a64_ev_owner_at(bv, vec![al_at(d, 0), al_at(d, 1), None], 0, n);
        let ok = if (!(b0 == b1)) {
            if (mf >= 0) {
                xa_be_a64_ev_copy_like_p(iv, j, e, cons(mf, xa_be_a64_ev_same_run(bv, mf, n, al_at(bv, mf))))
            } else {
                None
            }
        } else {
            None
        };
        xa_be_a64_ev_dup_overlay(iv, bv, dv, e, n, xa_be_a64_ev_push_range((if al_truthy(&(ok)) { dv } else { bv }), j, e, acc), pp)
    }
}

/// Final owners `ov` from index `j` with every duplicate run whose code is no copy of the start of its position's main
/// range (xa-be-a64-ev-copy-like-p against the final tiling) given to the code before it (`pv`: the last owner that is no
/// duplicate), as a vector.
pub fn xa_be_a64_ev_dup_check(iv: Val, ov: Val, j: Val, n: Val, acc: Val) -> Val {
    if (j >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else if (!(al_truthy(&(xa_be_a64_ev_dup_p(al_at(ov, j)))))) {
        xa_be_a64_ev_dup_check(iv, ov, al_wrap((j + 1)), n, cons(al_at(ov, j), acc))
    } else if (al_at(al_at(ov, j), 3) == 0) {
        xa_be_a64_ev_dup_check(iv, ov, al_wrap((j + 1)), n, cons(al_at(ov, j), acc))
    } else {
        let d = al_at(ov, j);
        let e = xa_be_a64_ev_same_run(ov, j, n, d);
        let mf = xa_be_a64_ev_owner_at(ov, vec![al_at(d, 0), al_at(d, 1), None], 0, n);
        let ok = if (mf >= 0) {
            xa_be_a64_ev_copy_like_p(iv, j, e, cons(mf, xa_be_a64_ev_same_run(ov, mf, n, al_at(ov, mf))))
        } else {
            None
        };
        let pv = (if acc.is_none() { sym("pro") } else { (if al_truthy(&(xa_be_a64_ev_dup_p(head(acc)))) { vec![-1, -1, None, 0] } else { head(acc) }) });
        xa_be_a64_ev_dup_check(iv, ov, e, n, if al_truthy(&(ok)) {
            xa_be_a64_ev_push_range(ov, j, e, acc)
        } else {
            xa_be_a64_ev_reps(al_wrap((e - j)), pv, acc)
        })
    }
}

/// First index of ov[j, n) owned by `o` (`equal`), or -1.
pub fn xa_be_a64_ev_owner_at(ov: Val, o: Val, j: Val, n: Val) -> Val {
    if (j >= n) {
        -1
    } else if (al_at(ov, j) == o) {
        j
    } else {
        xa_be_a64_ev_owner_at(ov, o, al_wrap((j + 1)), n)
    }
}

/// Final owner vector of the instructions `v` (list `ir`) from the pre-fill owners `os` (`pos`: emitted block
/// positions): unowned glue filled, the hot tiling made monotone, copied code marked as duplicates
/// (xa-be-a64-ev-mark-dups, laid over the tiling by xa-be-a64-ev-dup-overlay). With a shrink-wrapped prefix (frame push
/// at `pp`, prologue region to `re`) the prefix, whose code of a position also met in the body is a duplicate, the
/// prologue region `(pro)` and the body are bound apart, the prefix and the body each made monotone on its own.
pub fn xa_be_a64_ev_final_owners(v: Val, ir: Val, os: Val, pos: Val) -> Val {
    let n = v.len();
    let mv = xa_air_list_to_vec(os);
    let pp = xa_be_a64_ev_sw_push(v);
    let re = (if (pp < 0) { 0 } else { xa_be_a64_ev_region_end(v, mv, pp, n) });
    let os1 = (if (pp < 0) { os } else { xa_be_a64_ev_prefix_twins(v, mv, 0, pp, re, n, None) });
    let f1l = xa_be_a64_ev_fill_fwd(xa_be_a64_ev_fill(reverse(os1), reverse(ir), None, None, None), sym("pro"), None);
    let f1 = xa_air_list_to_vec(f1l);
    let dv = xa_air_list_to_vec(xa_be_a64_ev_dup_ext(ir, xa_be_a64_ev_mark_dups(ir, os), os, None, None));
    let bv = xa_air_list_to_vec(
        xa_append_fast(
            xa_be_a64_ev_nils(re, None),
            xa_be_a64_ev_cold_lbl(xa_be_a64_ev_drop(ir, re), xa_be_a64_ev_mono(xa_be_a64_ev_drop(f1l, re), pos, sym("pro"), None, HashMap::new(), None), sym("pro"), None)
        )
    );
    let body = xa_be_a64_ev_dup_overlay(v, bv, dv, re, n, None, -1);
    let ov0 = xa_be_a64_ev_dup_check(v, if (pp < 0) {
        body
    } else {
        xa_air_list_to_vec(
            xa_append_fast(
                xa_be_a64_ev_mono(xa_be_a64_ev_prefix_dups(v, f1, xa_air_list_to_vec(os1), 0, pp, xa_be_a64_ev_hot_keys(v, f1, re, n, HashMap::new()), xa_be_a64_ev_hot_blks(body, 0, body.len(), HashMap::new()), HashMap::new(), None), pos, sym("pro"), None, HashMap::new(), None),
                xa_append_fast(
                    xa_be_a64_ev_reps(al_wrap((re - pp)), vec![-1, -1, None, 0], None),
                    reverse(xa_be_a64_ev_push_range(body, 0, body.len(), None))
                )
            )
        )
    }, 0, n, None);
    xa_be_a64_ev_fix_cold_owners(v, ov0, 0, n, xa_be_a64_ev_cold_set(ov0, 0, n, HashMap::new()), xa_be_a64_ev_hot_br_map(v, ov0, 0, n, HashMap::new()), None)
}

/// Set of `(bid . idx)` keys that currently own a cold range in `ov`.
pub fn xa_be_a64_ev_cold_set(ov: Val, j: Val, n: Val, m: Val) -> Val {
    if (j >= n) {
        m
    } else {
        let o = al_at(ov, j);
        xa_be_a64_ev_cold_set(ov, al_wrap((j + 1)), n, if (vecp(o) && al_truthy(&(al_at(o, 2))) && (al_at(o, 0) >= 0)) {
            map_put(m, cons(al_at(o, 0), al_at(o, 1)), true)
        } else {
            m
        })
    }
}

/// Branch target label of instruction `ins`, or nil.
pub fn xa_be_a64_ev_br_tgt(ins: Val) -> Val {
    let op = head(ins);
    if (al_eq(op, sym("b")) || al_eq(op, sym("b-far"))) {
        nth(1, ins)
    } else if (al_eq(op, sym("bcond")) ||
        al_eq(op, sym("bcond-far")) ||
        al_eq(op, sym("cbz")) ||
        al_eq(op, sym("cbnz")) ||
        al_eq(op, sym("cbz-far")) ||
        al_eq(op, sym("cbnz-far"))) {
        nth(2, ins)
    } else if (al_eq(op, sym("tbz")) ||
        al_eq(op, sym("tbnz")) ||
        al_eq(op, sym("tbz-far")) ||
        al_eq(op, sym("tbnz-far"))) {
        nth(3, ins)
    } else {
        None
    }
}

/// Map `lbl -> list of owners` in `ov` that branch to `lbl` (hot, cold, duplicate, or `pro`), built in one O(N) pass.
pub fn xa_be_a64_ev_hot_br_map(v: Val, ov: Val, j: Val, n: Val, m: Val) -> Val {
    if (j >= n) {
        m
    } else {
        let tg = xa_be_a64_ev_br_tgt(al_at(v, j));
        xa_be_a64_ev_hot_br_map(v, ov, al_wrap((j + 1)), n, (if tg.is_none() { m } else { map_put(m, tg, cons(al_at(ov, j), m.get(tg))) }))
    }
}

/// True when owner list `os` contains hot AIR owner `(bid, idx)`.
pub fn xa_be_a64_ev_owners_has_p(os: Val, bid: Val, idx: Val) -> Val {
    if os.is_none() {
        None
    } else if al_truthy(&({
        let o = head(os);
        (
            vecp(o) &&
            (
                (!(al_truthy(&(al_at(o, 2))))) &&
                ((!al_truthy(&(xa_be_a64_ev_dup_p(o)))) && ((al_at(o, 0) == bid) && (al_at(o, 1) == idx)))
            )
        )
    })) {
        true
    } else {
        xa_be_a64_ev_owners_has_p(tail(os), bid, idx)
    }
}

/// True when every entrant in `os` belongs to hot or cold `(bid, idx)` (never `pro`, a duplicate, or another AIR owner).
// local
fn xa_be_a64_ev_owners_only_p(os: Val, bid: Val, idx: Val) -> Val {
    if os.is_none() {
        true
    } else if al_truthy(&({
        let o = head(os);
        (
            vecp(o) &&
            ((!al_truthy(&(xa_be_a64_ev_dup_p(o)))) && ((al_at(o, 0) == bid) && (al_at(o, 1) == idx)))
        )
    })) {
        xa_be_a64_ev_owners_only_p(tail(os), bid, idx)
    } else {
        None
    }
}

/// First hot AIR owner `(vec bid idx nil)` (`bid >= 0`, not duplicate) in `os`, or nil.
// local
fn xa_be_a64_ev_first_hot_owner(os: Val) -> Val {
    if os.is_none() {
        None
    } else if al_truthy(&({
        let o = head(os);
        (
            vecp(o) &&
            (
                (!(al_truthy(&(al_at(o, 2))))) &&
                ((!al_truthy(&(xa_be_a64_ev_dup_p(o)))) && (al_at(o, 0) >= 0))
            )
        )
    })) {
        head(os)
    } else {
        xa_be_a64_ev_first_hot_owner(tail(os))
    }
}

/// True when cold range v[j, e) holds no call other than a noreturn trap `bl` immediately followed by `brk`.
// local
fn xa_be_a64_ev_stub_safe_p(v: Val, j: Val, e: Val) -> Val {
    if (j >= e) {
        true
    } else if al_eq(head(al_at(v, j)), sym("blr")) {
        None
    } else if al_eq(head(al_at(v, j)), sym("bl")) {
        if al_truthy(&(xa_be_a64_csp_ev_noreturn_p(nth(1, al_at(v, j))))) {
            if (al_wrap((j + 1)) < e) {
                if al_eq(head(al_at(v, al_wrap((j + 1)))), sym("brk")) {
                    xa_be_a64_ev_stub_safe_p(v, al_wrap((j + 1)), e)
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
        xa_be_a64_ev_stub_safe_p(v, al_wrap((j + 1)), e)
    }
}

/// True when v[j, e) is straight-line (no internal labels, branches, returns, or indirect calls).
// local
fn xa_be_a64_ev_straight_p(v: Val, j: Val, e: Val) -> Val {
    if (j >= e) {
        true
    } else if (al_eq(head(al_at(v, j)), sym("lbl")) ||
        al_eq(head(al_at(v, j)), sym("blr")) ||
        al_truthy(&(xa_be_a64_ev_br_p(al_at(v, j))))) {
        None
    } else {
        xa_be_a64_ev_straight_p(v, al_wrap((j + 1)), e)
    }
}

/// End of a cold sub-run in `ov` starting at `j` with owner `o`, splitting at any `(lbl _)` after `ret`/`brk`/`b`.
// local
fn xa_be_a64_ev_cold_run_end(v: Val, ov: Val, k: Val, lim: Val, o: Val) -> Val {
    if ((k >= lim) || (!(al_at(ov, k) == o))) {
        k
    } else if (al_eq(head(al_at(v, k)), sym("lbl")) &&
        al_truthy(&(member(head(al_at(v, al_wrap((k - 1)))), vec![sym("ret"), sym("brk"), sym("b"), sym("b-far")])))) {
        k
    } else {
        xa_be_a64_ev_cold_run_end(v, ov, al_wrap((k + 1)), lim, o)
    }
}

/// Re-attribute any cold range `[j, e)` in `ov` that fails A-CSP cold-range ownership (its owner no longer branches to
/// its entry label, a non-small-trap range is entered from outside its owner, or a call-free `ret` stub was attributed
/// to an AIR owner) to the actual entering hot owner or prologue stub `(-1 -1 t)` when stub-safe.
pub fn xa_be_a64_ev_fix_cold_owners(v: Val, ov: Val, j: Val, n: Val, cset: Val, bmap: Val, acc: Val) -> Val {
    if (j >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let o = al_at(ov, j);
        if (!(vecp(o) && al_truthy(&(al_at(o, 2))) && (al_at(o, 0) >= 0))) {
            xa_be_a64_ev_fix_cold_owners(v, ov, al_wrap((j + 1)), n, cset, bmap, cons(o, acc))
        } else {
            let e = xa_be_a64_ev_cold_run_end(v, ov, al_wrap((j + 1)), n, o);
            let l0 = al_at(v, j);
            let lbl = (if al_eq(head(l0), sym("lbl")) { nth(1, l0) } else { None });
            let hos = (if lbl.is_none() { None } else { bmap.get(lbl) });
            let stub_ok = xa_be_a64_ev_stub_safe_p(v, j, e);
            let trap_p = if al_truthy(&(stub_ok)) {
                ((e > j) && al_eq(head(al_at(v, al_wrap((e - 1)))), sym("brk")))
            } else {
                None
            };
            let small_trap_p = if al_truthy(&(trap_p)) {
                if (al_wrap((e - j)) <= 7) {
                    xa_be_a64_ev_straight_p(v, al_wrap((j + 1)), al_wrap((e - 1)))
                } else {
                    None
                }
            } else {
                None
            };
            let ret_stub_p = if al_truthy(&(stub_ok)) {
                ((e > j) && al_eq(head(al_at(v, al_wrap((e - 1)))), sym("ret")))
            } else {
                None
            };
            let ok = if (!al_truthy(&(ret_stub_p))) {
                if lbl.is_none() {
                    true
                } else {
                    if al_truthy(&(xa_be_a64_ev_owners_has_p(hos, al_at(o, 0), al_at(o, 1)))) {
                        if al_truthy(&(small_trap_p)) {
                            small_trap_p
                        } else {
                            xa_be_a64_ev_owners_only_p(hos, al_at(o, 0), al_at(o, 1))
                        }
                    } else {
                        None
                    }
                }
            } else {
                None
            };
            let ho = if (al_truthy(&(ok)) || hos.is_none() || al_truthy(&(ret_stub_p))) {
                None
            } else {
                xa_be_a64_ev_first_hot_owner(hos)
            };
            let ho_ok = if vecp(ho) {
                if (!(cset.contains_key(cons(al_at(ho, 0), al_at(ho, 1))))) {
                    if al_truthy(&(small_trap_p)) {
                        small_trap_p
                    } else {
                        xa_be_a64_ev_owners_only_p(hos, al_at(ho, 0), al_at(ho, 1))
                    }
                } else {
                    None
                }
            } else {
                None
            };
            let no = (if al_truthy(&(ok)) { o } else { (if al_truthy(&(ho_ok)) { vec![al_at(ho, 0), al_at(ho, 1), true] } else { (if (al_truthy(&(trap_p)) || al_truthy(&(ret_stub_p))) { vec![-1, -1, true] } else { o }) }) });
            let cset1 = if ((!al_truthy(&(ok))) && vecp(no) && (al_at(no, 0) >= 0)) {
                map_put(cset, cons(al_at(no, 0), al_at(no, 1)), true)
            } else {
                cset
            };
            xa_be_a64_ev_fix_cold_owners(v, ov, e, n, cset1, bmap, xa_be_a64_ev_reps(al_wrap((e - j)), no, acc))
        }
    }
}

/// Pre-fill owners `mv` (a vector, as a list) with every unowned instruction of the shrink-wrapped prefix v[0, pp) but
/// labels, register moves and branches owned like its structural twin in the body v[re, n)
/// (xa-be-a64-ev-twin-p; the first one from the cursor `c` on, else from the body start): the renamed copy of the body
/// code a pass hoisted before the frame push.
pub fn xa_be_a64_ev_prefix_twins(v: Val, mv: Val, j: Val, pp: Val, re: Val, n: Val, acc: Val) -> Val {
    xa_be_a64_ev_twins_loop(v, mv, j, pp, re, n, re, acc)
}

/// Loop of xa-be-a64-ev-prefix-twins from index `j` (body cursor `c`).
pub fn xa_be_a64_ev_twins_loop(v: Val, mv: Val, j: Val, pp: Val, re: Val, n: Val, c: Val, acc: Val) -> Val {
    if (j >= mv.len()) {
        reverse(acc)
    } else if ((j >= pp) ||
        (!((al_at(mv, j)).is_none())) ||
        al_truthy(&(member(head(al_at(v, j)), vec![sym("lbl"), sym("mov-rr"), sym("fmov-dd")]))) ||
        al_truthy(&(xa_be_a64_ev_br_p(al_at(v, j))))) {
        xa_be_a64_ev_twins_loop(v, mv, al_wrap((j + 1)), pp, re, n, c, cons(al_at(mv, j), acc))
    } else {
        let q0 = xa_be_a64_ev_twin_at(v, mv, al_at(v, j), c, n);
        let q = (if (q0 >= 0) { q0 } else { xa_be_a64_ev_twin_at(v, mv, al_at(v, j), re, c) });
        if (q < 0) {
            xa_be_a64_ev_twins_loop(v, mv, al_wrap((j + 1)), pp, re, n, c, cons(None, acc))
        } else {
            xa_be_a64_ev_twins_loop(v, mv, al_wrap((j + 1)), pp, re, n, al_wrap((q + 1)), cons(al_at(mv, q), acc))
        }
    }
}

/// Index of the first hot-owned instruction of v[c, e) twin to `ins` (xa-be-a64-ev-twin-p), or -1.
pub fn xa_be_a64_ev_twin_at(v: Val, mv: Val, ins: Val, c: Val, e: Val) -> Val {
    if (c >= e) {
        -1
    } else if (pairp(xa_be_a64_ev_pos_key(al_at(mv, c))) &&
        al_truthy(&(xa_be_a64_ev_twin_p(al_at(v, c), ins)))) {
        c
    } else {
        xa_be_a64_ev_twin_at(v, mv, ins, al_wrap((c + 1)), e)
    }
}

/// True when instructions `a` and `b` have the same opcode and operand count and agree at every operand up to register
/// numbers (fixnums 0..30, a renamed copy); a conditional branch's target is not compared (the copy branches to the
/// copy's labels).
pub fn xa_be_a64_ev_twin_p(a: Val, b: Val) -> Val {
    if al_eq(head(a), head(b)) {
        if (xa_list_len(a) == xa_list_len(b)) {
            if al_truthy(&(xa_be_a64_ev_br_p(a))) {
                xa_be_a64_ev_twin_ops_p(reverse(tail(reverse(tail(a)))), reverse(tail(reverse(tail(b)))), true)
            } else {
                xa_be_a64_ev_twin_ops_p(tail(a), tail(b), true)
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Operand loop of xa-be-a64-ev-twin-p (`eq-p`: an operand agreed exactly so far).
pub fn xa_be_a64_ev_twin_ops_p(a: Val, b: Val, eq_p: Val) -> Val {
    if (a.is_none() || b.is_none()) {
        (if a.is_none() { (if b.is_none() { eq_p } else { None }) } else { None })
    } else if (head(a) == head(b)) {
        xa_be_a64_ev_twin_ops_p(tail(a), tail(b), true)
    } else if (numberp(head(a)) &&
        numberp(head(b)) &&
        (head(a) >= 0) &&
        (head(a) < 31) &&
        (head(b) >= 0) &&
        (head(b) < 31)) {
        xa_be_a64_ev_twin_ops_p(tail(a), tail(b), eq_p)
    } else {
        None
    }
}

/// `xs` without its first `k` elements.
pub fn xa_be_a64_ev_drop(xs: Val, k: Val) -> Val {
    if ((k <= 0) || xs.is_none()) {
        xs
    } else {
        xa_be_a64_ev_drop(tail(xs), al_wrap((k - 1)))
    }
}

/// `k` nils on `acc`.
pub fn xa_be_a64_ev_nils(k: Val, acc: Val) -> Val {
    if (k <= 0) {
        acc
    } else {
        xa_be_a64_ev_nils(al_wrap((k - 1)), cons(None, acc))
    }
}

/// `k` copies of `x` on `acc`.
pub fn xa_be_a64_ev_reps(k: Val, x: Val, acc: Val) -> Val {
    if (k <= 0) {
        acc
    } else {
        xa_be_a64_ev_reps(al_wrap((k - 1)), x, cons(x, acc))
    }
}

/// Set of the hot position keys of the owners ov[j, n) of computing instructions (no label, branch or register move:
/// the glue a pass attaches to a position is no copy of its code).
pub fn xa_be_a64_ev_hot_keys(iv: Val, ov: Val, j: Val, n: Val, m: Val) -> Val {
    if (j >= n) {
        m
    } else {
        let k = if (al_truthy(&(member(head(al_at(iv, j)), vec![sym("lbl"), sym("mov-rr"), sym("fmov-dd")]))) ||
                al_truthy(&(xa_be_a64_ev_br_p(al_at(iv, j))))) {
            None
        } else {
            xa_be_a64_ev_pos_key(al_at(ov, j))
        };
        xa_be_a64_ev_hot_keys(iv, ov, al_wrap((j + 1)), n, (if k.is_none() { m } else { map_put(m, k, true) }))
    }
}

/// Owners ov[j, e) (filled; `tv` before the fill, the body twins found) of a shrink-wrapped prefix, in order: the code
/// of a position the body also holds (`ks`) is a duplicate of it when it is that position's twin (or a branch or label
/// continuing such a copy), else code of no AIR owner (`(vec -1 -1 nil 0)`, glue a pass made); a position only the prefix
/// runs keeps its owner unless it comes back after other code (`kd`: the ones met), then glue of the code before it.
pub fn xa_be_a64_ev_prefix_dups(iv: Val, ov: Val, tv: Val, j: Val, e: Val, ks: Val, bks: Val, kd: Val, acc: Val) -> Val {
    if (j >= e) {
        reverse(acc)
    } else {
        let o = al_at(ov, j);
        let k = xa_be_a64_ev_pos_key(o);
        let pv = (if pairp(acc) { head(acc) } else { None });
        let glue_p = if al_eq(head(al_at(iv, j)), sym("lbl")) {
            true
        } else {
            al_or(
                xa_be_a64_ev_br_p(al_at(iv, j)),
                || member(head(al_at(iv, j)), vec![sym("mov-rr"), sym("fmov-dd")])
            )
        };
        let pv_ok = if al_truthy(&(glue_p)) {
            (vecp(pv) && (!(al_truthy(&(xa_be_a64_ev_dup_p(pv))) && (al_at(pv, 3) == 0))))
        } else {
            None
        };
        let o1 = (if (pairp(k) && ks.contains_key(k)) { (if (al_at(tv, j) == o) { vec![al_at(o, 0), al_at(o, 1), None, 1] } else { (if al_truthy(&(pv_ok)) { pv } else { vec![-1, -1, None, 0] }) }) } else { (if (pairp(k) && bks.contains_key(head(k))) { (if al_truthy(&(pv_ok)) { pv } else { vec![-1, -1, None, 0] }) } else { (if (vecp(pv) && ((!vecp(o)) || (pairp(k) && kd.contains_key(k) && (!(o == pv))))) { pv } else { o }) }) });
        xa_be_a64_ev_prefix_dups(iv, ov, tv, al_wrap((j + 1)), e, ks, bks, (if (pairp(k) && (o1 == o)) { map_put(kd, k, true) } else { kd }), cons(o1, acc))
    }
}

/// End of the prologue region of the shrink-wrapped frame push at `pp` (the push, the stores and register moves after it
/// and the jump into the body; a label, call, conditional branch or other AIR-owned instruction of the pre-fill owners
/// `mv` ends it).
pub fn xa_be_a64_ev_region_end(iv: Val, mv: Val, j: Val, n: Val) -> Val {
    let ins = (if (j < n) { al_at(iv, j) } else { None });
    if (ins.is_none() ||
        ((!(ins == vec![sym("stp-pre"), 29, 30, 31, -2])) &&
            (!(al_eq(head(ins), sym("mov-rr")))) &&
            (al_truthy(&(member(head(ins), vec![sym("lbl"), sym("bl"), sym("blr")]))) ||
                pairp(xa_be_a64_ev_pos_key(al_at(mv, j))) ||
                (al_truthy(&(xa_be_a64_ev_br_p(ins))) && (!(al_eq(head(ins), sym("b")))))))) {
        j
    } else if al_eq(head(ins), sym("b")) {
        al_wrap((j + 1))
    } else {
        xa_be_a64_ev_region_end(iv, mv, al_wrap((j + 1)), n)
    }
}

/// End of the run of owners equal to `o` in dv[j, n).
pub fn xa_be_a64_ev_same_run(dv: Val, j: Val, n: Val, o: Val) -> Val {
    if ((j >= n) || (!(al_at(dv, j) == o))) {
        j
    } else {
        xa_be_a64_ev_same_run(dv, al_wrap((j + 1)), n, o)
    }
}

/// Owner in `bv` of the nearest non-label instruction from `j` stepping by `d` (-1 or 1), or nil past either end.
pub fn xa_be_a64_ev_nonlbl_owner(iv: Val, bv: Val, j: Val, d: Val) -> Val {
    if ((j < 0) || (j >= bv.len())) {
        None
    } else if al_eq(head(al_at(iv, j)), sym("lbl")) {
        xa_be_a64_ev_nonlbl_owner(iv, bv, al_wrap((j + d)), d)
    } else {
        al_at(bv, j)
    }
}

/// `acc` with v[s, e) pushed in order.
pub fn xa_be_a64_ev_push_range(v: Val, s: Val, e: Val, acc: Val) -> Val {
    if (s >= e) {
        acc
    } else {
        xa_be_a64_ev_push_range(v, al_wrap((s + 1)), e, cons(al_at(v, s), acc))
    }
}

/// True when the last instruction of ov[0, j] with an owner (an unowned label skipped) is owned by the prologue (`pro`,
/// nil, or its cold code `(-1 ...)`): code a shrink-wrapped prefix reaches stays in the prologue's code.
pub fn xa_be_a64_ev_pro_before_p(iv: Val, ov: Val, j: Val) -> Val {
    if (j < 0) {
        true
    } else if (al_eq(head(al_at(iv, j)), sym("lbl")) &&
        (!(vecp(al_at(ov, j)))) &&
        (!(al_eq(al_at(ov, j), sym("pro"))))) {
        xa_be_a64_ev_pro_before_p(iv, ov, al_wrap((j - 1)))
    } else {
        let o = al_at(ov, j);
        ((!vecp(o)) || (al_at(o, 0) < 0))
    }
}

/// The run `(s . e)` of `runs` holding index `j`, or nil.
pub fn xa_be_a64_ev_run_of_idx(runs: Val, j: Val) -> Val {
    if runs.is_none() {
        None
    } else if ((j >= head(head(runs))) && (j < tail(head(runs)))) {
        head(runs)
    } else {
        xa_be_a64_ev_run_of_idx(tail(runs), j)
    }
}

/// First non-label index from `s` (the first instruction a run's copy number is counted at).
pub fn xa_be_a64_ev_run_first(iv: Val, s: Val) -> Val {
    if ((s >= iv.len()) || (!(al_eq(head(al_at(iv, s)), sym("lbl"))))) {
        s
    } else {
        xa_be_a64_ev_run_first(iv, al_wrap((s + 1)))
    }
}

/// Maximal runs `(owner start end)` of equal owner keys `kv` over the owner vector ov[j, n) from the run opened at `s`.
pub fn xa_be_a64_ev_runs(ov: Val, kv: Val, j: Val, n: Val, s: Val, acc: Val) -> Val {
    if (j >= n) {
        reverse((if (s < n) { cons(vec![al_at(ov, s), s, n], acc) } else { acc }))
    } else if (al_at(kv, j) == al_at(kv, s)) {
        xa_be_a64_ev_runs(ov, kv, al_wrap((j + 1)), n, s, acc)
    } else {
        xa_be_a64_ev_runs(ov, kv, al_wrap((j + 1)), n, j, cons(vec![al_at(ov, s), s, j], acc))
    }
}

/// Map `bid -> emitted position` of the block order `ord` from position `i`.
pub fn xa_be_a64_ev_pos_map(ord: Val, i: Val, m: Val) -> Val {
    if ord.is_none() {
        m
    } else {
        xa_be_a64_ev_pos_map(tail(ord), al_wrap((i + 1)), map_put(m, head(ord), i))
    }
}

/// AIR instruction `idx` of block `bid` of `air-fn` (its terminator when `idx` is the instruction count), or nil.
pub fn xa_be_a64_ev_air_ins(air_fn: Val, bid: Val, idx: Val) -> Val {
    let blks = xa_air_fn_blocks(air_fn);
    if ((bid < 0) || (bid >= xa_air_v_nblks(blks))) {
        None
    } else {
        let blk = xa_air_v_blk_at(blks, bid);
        let insts = xa_air_blk_insts(blk);
        let ni = xa_air_v_ninsts(insts);
        if (idx < 0) {
            None
        } else if (idx < ni) {
            xa_air_v_inst_at(insts, idx)
        } else if (idx == ni) {
            xa_air_blk_term(blk)
        } else {
            None
        }
    }
}

/// True when the machine call `m` (in a cold range when `cold-p`) is the call of AIR call instruction `ins`: the callee
/// label for `call` / `call.u`, the runtime label for `call.rt`, `blr` (hot) or `bl rt_call_clo` for `call.clo`, and
/// any `bl` / `blr` for `call.ext*`.
pub fn xa_be_a64_ev_call_match_p(ins: Val, m: Val, cold_p: Val, fn_lbl_map: Val) -> Val {
    let op = (if ins.is_none() { "" } else { xa_be_a64_op_str(xa_air_inst_op(ins)) });
    if ((op == "call") || (op == "call.u")) {
        (
            al_eq(head(m), sym("bl")) &&
            (
                (!al_truthy(&(cold_p))) &&
                (nth(1, m) == xa_be_a64_fn_lbl(xa_air_v_callee_name(xa_air_inst_args(ins)), fn_lbl_map))
            )
        )
    } else if (op == "call.rt") {
        (
            al_eq(head(m), sym("bl")) &&
            ((!al_truthy(&(cold_p))) && (nth(1, m) == xa_air_v_callee_name(xa_air_inst_args(ins))))
        )
    } else if ((op == "call.clo") || (op == "h.mv.call")) {
        if al_eq(head(m), sym("blr")) {
            (!al_truthy(&(cold_p)))
        } else {
            (nth(1, m) == "rt_call_clo")
        }
    } else if ((op == "call.ext") || (op == "call.ext.raw")) {
        (!al_truthy(&(cold_p)))
    } else {
        None
    }
}

/// MIR flags of AIR instruction `idx` of block `bid` in the MIR function `mfn`, or 0.
pub fn xa_be_a64_ev_mflags(mfn: Val, bid: Val, idx: Val) -> Val {
    let blks = xa_air_ra_mfn_blks(mfn);
    if ((bid < 0) || (bid >= blks.len())) {
        0
    } else {
        let mis = (al_vec_ref(blks, bid))[4];
        if ((idx < 0) || (idx >= mis.len())) {
            0
        } else {
            xa_air_ra_minst_flags(al_vec_ref(mis, idx))
        }
    }
}

/// Path name of owner `o` for AIR instruction `ins` (`two-p`: a `call.clo` with a cold slow path).
pub fn xa_be_a64_ev_path(o: Val, two_p: Val) -> Val {
    if (al_truthy(&(xa_be_a64_ev_dup_p(o))) && (al_at(o, 3) == 0)) {
        "(pro)"
    } else if al_truthy(&(xa_be_a64_ev_dup_p(o))) {
        concat("(dup ", concat((al_at(o, 3)).to_string(), ")"))
    } else if al_truthy(&(al_at(o, 2))) {
        if al_truthy(&(two_p)) {
            "slow"
        } else {
            "(rt-cold 0)"
        }
    } else if al_truthy(&(two_p)) {
        "fast"
    } else {
        "main"
    }
}

/// Owner keys (xa-be-a64-ev-key) of the owner vector ov[j, n), on `acc`, as a vector.
pub fn xa_be_a64_ev_keys(ov: Val, pos: Val, j: Val, n: Val, acc: Val) -> Val {
    if (j >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        xa_be_a64_ev_keys(ov, pos, al_wrap((j + 1)), n, cons(xa_be_a64_ev_key(al_at(ov, j), pos), acc))
    }
}

/// True when some cold run of `runs` is owned by AIR instruction `(bid, idx)`.
pub fn xa_be_a64_ev_has_cold_p(runs: Val, bid: Val, idx: Val) -> Val {
    if runs.is_none() {
        None
    } else if al_truthy(&({
        let o = head(head(runs));
        if vecp(o) {
            (if al_truthy(&(al_at(o, 2))) { ((al_at(o, 0) == bid) && (al_at(o, 1) == idx)) } else { None })
        } else {
            None
        }
    })) {
        true
    } else {
        xa_be_a64_ev_has_cold_p(tail(runs), bid, idx)
    }
}

/// True when AIR instruction `(bid, idx)` of `afn` is a `call.clo` lowered with a cold slow path (`runs`).
pub fn xa_be_a64_ev_two_p(afn: Val, runs: Val, bid: Val, idx: Val) -> Val {
    let ins = xa_be_a64_ev_air_ins(afn, bid, idx);
    if (!ins.is_none()) {
        if (xa_be_a64_op_str(xa_air_inst_op(ins)) == "call.clo") {
            xa_be_a64_ev_has_cold_p(runs, bid, idx)
        } else {
            None
        }
    } else {
        None
    }
}

/// `(blk idx path start end)` text of one range of owner `o`.
pub fn xa_be_a64_ev_rng_text(bid: Val, idx: Val, path: Val, s: Val, e: Val) -> Val {
    xa_cat5(
        xa_cat4(" (", bid.to_string(), " ", idx.to_string()),
        " ",
        path,
        " ",
        xa_cat4(s.to_string(), " ", e.to_string(), ")")
    )
}

/// The imap entries `(owner start end)` in final order: every run, with an empty hot range (owner `(vec bid idx nil)`) at
/// its block's next code position for each AIR position without code (`cb`/`ni`: the open hot block and its next
/// position; `seen`: blocks opened), every block without code at the end `n`. The prologue region's runs are dropped.
pub fn xa_be_a64_ev_seq(runs: Val, afn: Val, n: Val, cb: Val, ni: Val, seen: Val, acc: Val) -> Val {
    if runs.is_none() {
        xa_be_a64_ev_seq_rest(afn, 0, n, seen, xa_be_a64_ev_close(afn, cb, ni, n, acc))
    } else {
        let r = head(runs);
        let o = nth(0, r);
        if (!vecp(o)) {
            xa_be_a64_ev_seq(tail(runs), afn, n, cb, ni, seen, acc)
        } else if (al_truthy(&(al_at(o, 2))) || al_truthy(&(xa_be_a64_ev_dup_p(o)))) {
            xa_be_a64_ev_seq(tail(runs), afn, n, cb, ni, seen, cons(r, acc))
        } else if (al_at(o, 0) == cb) {
            xa_be_a64_ev_seq(tail(runs), afn, n, cb, al_wrap((al_at(o, 1) + 1)), seen, cons(r, xa_be_a64_ev_empties(cb, ni, al_at(o, 1), nth(1, r), acc)))
        } else {
            let a1 = xa_be_a64_ev_close(afn, cb, ni, nth(1, r), acc);
            xa_be_a64_ev_seq(tail(runs), afn, n, al_at(o, 0), al_wrap((al_at(o, 1) + 1)), map_put(seen, al_at(o, 0), true), cons(r, xa_be_a64_ev_empties(al_at(o, 0), 0, al_at(o, 1), nth(1, r), a1)))
        }
    }
}

/// Empty hot ranges of block `bid` positions [i, k) at `pos`, consed on `acc`.
pub fn xa_be_a64_ev_empties(bid: Val, i: Val, k: Val, pos: Val, acc: Val) -> Val {
    if (i >= k) {
        acc
    } else {
        xa_be_a64_ev_empties(bid, al_wrap((i + 1)), k, pos, cons(vec![vec![bid, i, None], pos, pos], acc))
    }
}

/// `acc` with the open block `cb`'s remaining positions from `ni` through its terminator as empty ranges at `pos`.
pub fn xa_be_a64_ev_close(afn: Val, cb: Val, ni: Val, pos: Val, acc: Val) -> Val {
    if (cb.is_none() || (cb < 0)) {
        acc
    } else {
        xa_be_a64_ev_empties(cb, ni, al_wrap((xa_air_v_ninsts(xa_air_blk_insts(xa_air_v_blk_at(xa_air_fn_blocks(afn), cb))) + 1)), pos, acc)
    }
}

/// `acc` (reversed entries) completed with empty ranges at `n` for every block from `b` not `seen`, in order.
pub fn xa_be_a64_ev_seq_rest(afn: Val, b: Val, n: Val, seen: Val, acc: Val) -> Val {
    if (b >= xa_air_v_nblks(xa_air_fn_blocks(afn))) {
        reverse(acc)
    } else {
        xa_be_a64_ev_seq_rest(afn, al_wrap((b + 1)), n, seen, (if seen.contains_key(b) { acc } else { xa_be_a64_ev_close(afn, b, 0, n, acc) }))
    }
}

/// imap range texts of the sequence entries `es`, on `acc`.
pub fn xa_be_a64_ev_seq_text(es: Val, afn: Val, runs: Val, acc: Val) -> Val {
    if es.is_none() {
        acc
    } else {
        let o = nth(0, head(es));
        xa_be_a64_ev_seq_text(tail(es), afn, runs, cons(
            xa_be_a64_ev_rng_text(al_at(o, 0), al_at(o, 1), xa_be_a64_ev_path(o, xa_be_a64_ev_two_p(afn, runs, al_at(o, 0), al_at(o, 1))), nth(1, head(es)), nth(2, head(es))),
            acc
        ))
    }
}

/// Hot runs (`cold-p` nil) or cold runs (`cold-p` t) of `runs` with an AIR owner (prologue runs excluded from hot).
pub fn xa_be_a64_ev_sel_runs(runs: Val, cold_p: Val, acc: Val) -> Val {
    if runs.is_none() {
        reverse(acc)
    } else {
        let o = head(head(runs));
        xa_be_a64_ev_sel_runs(tail(runs), cold_p, if (vecp(o) &&
                (!al_truthy(&(xa_be_a64_ev_dup_p(o)))) &&
                al_eq((!((al_at(o, 2)).is_none())), cold_p) &&
                (al_truthy(&(cold_p)) || (al_at(o, 0) >= 0))) {
            cons(head(runs), acc)
        } else {
            acc
        })
    }
}

/// `(calls ...)` records of v[j, n) on `acc` (text) with the bound AIR calls `(j bid idx path flags)` on `bound`:
/// a call matching its owner's AIR call (xa-be-a64-ev-call-match-p, first match per range) gets `(air BLK IDX PATH)`
/// and the instruction's MIR safepoint bit, any other call its machine-shape origin (xa-be-a64-csp-ev-origin).
pub fn xa_be_a64_ev_calls(v: Val, j: Val, n: Val, own: Val, kv: Val, afn: Val, mfn: Val, runs: Val, fn_lbl_map: Val, used: Val, acc: Val, bound: Val) -> Val {
    if (j >= n) {
        cons(reverse(acc), reverse(bound))
    } else {
        let m = al_at(v, j);
        let o = al_at(own, j);
        if (!(al_eq(head(m), sym("bl")) || al_eq(head(m), sym("blr")))) {
            xa_be_a64_ev_calls(v, al_wrap((j + 1)), n, own, kv, afn, mfn, runs, fn_lbl_map, used, acc, bound)
        } else {
            let hit = if vecp(o) {
                if (al_at(o, 0) >= 0) {
                    if (!(used.contains_key(al_at(kv, j)))) {
                        xa_be_a64_ev_call_match_p(xa_be_a64_ev_air_ins(afn, al_at(o, 0), al_at(o, 1)), m, al_at(o, 2), fn_lbl_map)
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            };
            if al_truthy(&(hit)) {
                let fl = xa_be_a64_ev_mflags(mfn, al_at(o, 0), al_at(o, 1));
                let path = xa_be_a64_ev_path(o, xa_be_a64_ev_two_p(afn, runs, al_at(o, 0), al_at(o, 1)));
                xa_be_a64_ev_calls(v, al_wrap((j + 1)), n, own, kv, afn, mfn, runs, fn_lbl_map, map_put(used, al_at(kv, j), true), cons(
                    xa_cat5(
                        xa_cat3(" (", j.to_string(), " (air "),
                        (al_at(o, 0)).to_string(),
                        " ",
                        (al_at(o, 1)).to_string(),
                        xa_cat5(" ", path, ") ", (fl & 1).to_string(), ")")
                    ),
                    acc
                ), cons(vec![j, al_at(o, 0), al_at(o, 1), path, fl], bound))
            } else {
                let og = xa_be_a64_csp_ev_origin(v, j, n);
                xa_be_a64_ev_calls(v, al_wrap((j + 1)), n, own, kv, afn, mfn, runs, fn_lbl_map, used, cons(
                    concat(" (", concat(j.to_string(), concat(" ", concat(og, (if al_truthy(&(string_eq_at(og, 0, "(rt trap"))) { " 0)" } else { " 1)" }))))),
                    acc
                ), bound)
            }
        }
    }
}

/// `(site ...)` texts on `acc`: every recognized cold-safepoint save plan of xa-be-a64-csp-ev-plan (`(rt alloc)` slow
/// paths and bridge saves included), and an empty `(site J (plan))` for each bound AIR call converted to a cold
/// safepoint (MIR flag 256, `bound`) whose call saves nothing.
pub fn xa_be_a64_ev_sites(v: Val, sp: Val, n: Val, nn: Val, bound: Val, acc: Val) -> Val {
    if bound.is_none() {
        acc
    } else {
        let b = head(bound);
        let j = nth(0, b);
        xa_be_a64_ev_sites(v, sp, n, nn, tail(bound), if ((!((nth(4, b) & 256) == 0)) &&
                (xa_be_a64_csp_ev_plan(
                    xa_be_a64_csp_ev_saves(v, sp, xa_be_a64_csp_ev_run_start(v, al_wrap((j - 1))), j, None),
                    v,
                    sp,
                    j,
                    xa_be_a64_csp_ev_run_start(v, al_wrap((j - 1))),
                    n,
                    nn,
                    None
                )).is_none()) {
            cons(concat(" (site ", concat(j.to_string(), " (plan))")), acc)
        } else {
            acc
        })
    }
}

/// Set of the machine call indices of the bound AIR calls `bound` (`(j bid idx path flags)`) that are no cold safepoint
/// (MIR flag 256 clear): their frame stores and loads are spills, never a save plan.
pub fn xa_be_a64_ev_ordinary(bound: Val, m: Val) -> Val {
    if bound.is_none() {
        m
    } else {
        xa_be_a64_ev_ordinary(tail(bound), (if ((nth(4, head(bound)) & 256) == 0) { map_put(m, nth(0, head(bound)), true) } else { m }))
    }
}

/// Index of the first instruction of v[s, e) writing register `loc` (as xa-be-a64-ev-last-def), or -1.
pub fn xa_be_a64_ev_first_def(v: Val, s: Val, e: Val, loc: Val) -> Val {
    if (s >= e) {
        -1
    } else if al_truthy(&(xa_be_a64_ev_writes_p(al_at(v, s), loc))) {
        s
    } else {
        xa_be_a64_ev_first_def(v, al_wrap((s + 1)), e, loc)
    }
}

/// Index of the last instruction of v[s, e) writing register `loc` ("xN" / "dN"; "" for any GPR other than x29, x30
/// or sp, or any FP register), or -1.
pub fn xa_be_a64_ev_last_def(v: Val, s: Val, e: Val, loc: Val) -> Val {
    if (e <= s) {
        -1
    } else if al_truthy(&(xa_be_a64_ev_writes_p(al_at(v, al_wrap((e - 1))), loc))) {
        al_wrap((e - 1))
    } else {
        xa_be_a64_ev_last_def(v, s, al_wrap((e - 1)), loc)
    }
}

/// xa-be-a64-ev-last-def over an instruction's own range, where a backend call (a `bl` / `blr` in the range of an AIR
/// instruction that is no call, such as the `rt_alloc_clo` of an `h.clo.new`) also writes its result `x0`.
pub fn xa_be_a64_ev_last_def_bl(v: Val, s: Val, e: Val, loc: Val) -> Val {
    if (e <= s) {
        -1
    } else if al_truthy(&(xa_be_a64_ev_writes_p(al_at(v, al_wrap((e - 1))), loc))) {
        al_wrap((e - 1))
    } else if (al_truthy(&(member(head(al_at(v, al_wrap((e - 1)))), vec![sym("bl"), sym("blr")]))) &&
        ((loc == "x0") || (loc == ""))) {
        al_wrap((e - 1))
    } else {
        xa_be_a64_ev_last_def_bl(v, s, al_wrap((e - 1)), loc)
    }
}

/// Register name of the RA location of AIR value `nm` (`bind` slots 7 and 8: vmap and locations), or "".
pub fn xa_be_a64_ev_ra_reg(bind: Val, nm: Val) -> Val {
    let vid = xa_air_ra_vmap_get(al_at(bind, 7), nm);
    let loc = (if vid.is_none() { None } else { xa_be_a64_ra_loc(al_at(bind, 8), vid) });
    if (stringp(loc) &&
        (loc.len() >= 2) &&
        (al_truthy(&(string_eq_at(loc, 0, "x"))) || al_truthy(&(string_eq_at(loc, 0, "d")))) &&
        (xa_be_a64_gpr_id(loc) < 29)) {
        loc
    } else {
        ""
    }
}

/// True when the register allocator gave AIR value `nm` a location (a register or a frame slot; a value fused into its
/// user, such as a compare feeding a branch, has none and gets no def anchor).
pub fn xa_be_a64_ev_loc_p(bind: Val, nm: Val) -> Val {
    let vid = xa_air_ra_vmap_get(al_at(bind, 7), nm);
    ((!vid.is_none()) && (!((xa_be_a64_ra_loc(al_at(bind, 8), vid)).is_none())))
}

/// Def anchor index of result 0 (RA register `loc`) of hot run `h` in `hs`: own range write, else fused `pv` before
/// forwarding into `nx` (skipping `nx` when `nx` or its fused successor owns `loc`), else -1.
pub fn xa_be_a64_ev_anchor(v: Val, h: Val, hs: Val, loc: Val, afn: Val, bind: Val) -> Val {
    let s = nth(1, h);
    let e = nth(2, h);
    let code_p = ((s < e) && (!(al_truthy(&(xa_be_a64_ev_lbls_only_p(v, s, e))))));
    let j0 = (if (loc == "") { -1 } else { xa_be_a64_ev_last_def_bl(v, s, e, loc) });
    let j0a = if ((j0 >= 0) && (al_wrap((j0 + 1)) < e)) {
        {
            let jn2 = xa_be_a64_ev_last_nonaddr(v, al_wrap((j0 + 1)), e);
            if ((jn2 >= 0) &&
                al_truthy(&(member(
                    head(al_at(v, jn2)),
                    vec![
                        sym("add-r"),
                        sym("sub-r"),
                        sym("add-i"),
                        sym("sub-i"),
                        sym("mul"),
                        sym("madd"),
                        sym("msub"),
                        sym("and-r"),
                        sym("orr-r"),
                        sym("eor-r")
                    ]
                )))) {
                jn2
            } else {
                j0
            }
        }
    } else {
        j0
    };
    let nx = (if al_truthy(&(code_p)) { None } else { xa_be_a64_ev_next_run(hs, al_at(nth(0, h), 0), e) });
    let pv0 = if al_truthy(&(code_p)) {
        None
    } else {
        xa_be_a64_ev_prev_run(hs, al_at(nth(0, h), 0), s, None)
    };
    let pv = if ((!pv0.is_none()) && (al_at(nth(0, pv0), 1) == al_wrap((al_at(nth(0, h), 1) - 1)))) {
        pv0
    } else {
        None
    };
    let nrl = (if nx.is_none() { "" } else { xa_be_a64_ev_owner_reg(afn, bind, nth(0, nx)) });
    let jn = if (nx.is_none() ||
            (loc == "") ||
            (nrl == loc) ||
            al_truthy(&(xa_be_a64_ev_has_call_p(v, nth(1, nx), nth(2, nx)))) ||
            (al_truthy(&(xa_be_a64_ev_fused_next_p(afn, hs, bind, nth(0, nx), nrl, v, nx))) &&
                (xa_be_a64_ev_owner_reg(afn, bind, vec![al_at(nth(0, nx), 0), al_wrap((al_at(nth(0, nx), 1) + 1)), al_at(nth(0, nx), 2)]) == loc))) {
        -1
    } else {
        xa_be_a64_ev_first_def(v, nth(1, nx), nth(2, nx), loc)
    };
    let jp = if (pv.is_none() ||
            (loc == "") ||
            al_truthy(&(xa_be_a64_ev_has_call_p(v, nth(1, pv), nth(2, pv))))) {
        -1
    } else {
        xa_be_a64_ev_last_def(v, nth(1, pv), nth(2, pv), loc)
    };
    if (j0a >= 0) {
        j0a
    } else if al_truthy(&(code_p)) {
        let pp = xa_be_a64_ev_push_at(v, s, e);
        if (pp > s) {
            xa_be_a64_ev_spill_def(v, s, pp)
        } else {
            xa_be_a64_ev_spill_def(v, s, e)
        }
    } else if ((jp >= 0) &&
        al_truthy(&(xa_be_a64_ev_fused_next_p(afn, hs, bind, nth(0, pv), xa_be_a64_ev_owner_reg(afn, bind, nth(0, pv)), v, pv)))) {
        jp
    } else if (jn >= 0) {
        jn
    } else {
        jp
    }
}

/// True when v[s, e) holds labels only (a range with no code: the block label of an instruction lowered elsewhere).
pub fn xa_be_a64_ev_lbls_only_p(v: Val, s: Val, e: Val) -> Val {
    if (s >= e) {
        true
    } else if (!(al_eq(head(al_at(v, s)), sym("lbl")))) {
        None
    } else {
        xa_be_a64_ev_lbls_only_p(v, al_wrap((s + 1)), e)
    }
}

/// Anchor of a value without an RA register (a frame slot) in the non-empty range v[s, e): the last write of the
/// register the range's last frame store stores (the value's bits on their way to its slot), else the last register
/// write that is no frame address computation (`add`/`sub` of x29 into a scratch address register), or -1.
pub fn xa_be_a64_ev_spill_def(v: Val, s: Val, e: Val) -> Val {
    let k = xa_be_a64_ev_last_store(v, s, e);
    let r = (if (k < 0) { "" } else { (if al_truthy(&(member(head(al_at(v, k)), vec![sym("stur-d"), sym("str-d")]))) { concat("d", (nth(1, al_at(v, k))).to_string()) } else { xa_be_a64_ev_anchor_reg(vec![sym("ldur-x"), nth(1, al_at(v, k))], "") }) });
    let j = (if (r == "") { -1 } else { xa_be_a64_ev_last_def_bl(v, s, k, r) });
    if (j >= 0) {
        j
    } else {
        xa_be_a64_ev_last_dup_loop(v, s, e, -1)
    }
}

/// Index of the last non-nil-scrub 8-byte X or D store of v[s, e), or -1.
pub fn xa_be_a64_ev_last_store(v: Val, s: Val, e: Val) -> Val {
    if (e <= s) {
        -1
    } else if (al_truthy(&(member(
            head(al_at(v, al_wrap((e - 1)))),
            vec![sym("stur-x"), sym("str-x"), sym("stur-d"), sym("str-d")]
        ))) &&
        (!(al_truthy(&(member(head(al_at(v, al_wrap((e - 1)))), vec![sym("stur-x"), sym("str-x")]))) &&
            (nth(1, al_at(v, al_wrap((e - 1)))) == 16) &&
            al_truthy(&({
                let d16 = xa_be_a64_ev_last_def_bl(v, s, al_wrap((e - 1)), "x16");
                ((d16 >= 0) && (al_at(v, d16) == vec![sym("movz"), 16, 7, 0]))
            }))))) {
        al_wrap((e - 1))
    } else {
        xa_be_a64_ev_last_store(v, s, al_wrap((e - 1)))
    }
}

/// Index of the last register write of v[s, e) that is no x29-relative address computation or far-offset scratch
/// register restore (`(sub-i/sub-i12 R 29 OFF); (ldr-x R R 0)`), or -1.
pub fn xa_be_a64_ev_last_nonaddr(v: Val, s: Val, e: Val) -> Val {
    let j = xa_be_a64_ev_last_def(v, s, e, "");
    if (j < 0) {
        -1
    } else if (al_truthy(&(member(head(al_at(v, j)), vec![sym("add-i"), sym("sub-i"), sym("add-i12"), sym("sub-i12")]))) &&
        (nth(2, al_at(v, j)) == 29)) {
        xa_be_a64_ev_last_nonaddr(v, s, j)
    } else if (al_eq(head(al_at(v, j)), sym("ldr-x")) &&
        (nth(1, al_at(v, j)) == nth(2, al_at(v, j))) &&
        (nth(3, al_at(v, j)) == 0) &&
        (j > s) &&
        al_truthy(&(member(head(al_at(v, al_wrap((j - 1)))), vec![sym("sub-i"), sym("sub-i12")]))) &&
        (nth(1, al_at(v, al_wrap((j - 1)))) == nth(1, al_at(v, j))) &&
        (nth(2, al_at(v, al_wrap((j - 1)))) == 29)) {
        xa_be_a64_ev_last_nonaddr(v, s, al_wrap((j - 1)))
    } else if ((al_at(v, j) == vec![sym("movz"), 16, 7, 0]) && (xa_be_a64_ev_last_def(v, s, j, "") >= 0)) {
        xa_be_a64_ev_last_nonaddr(v, s, j)
    } else {
        j
    }
}

/// RA register of the first result of the AIR instruction of owner `o` ("" for none, a terminator or a frame slot).
pub fn xa_be_a64_ev_owner_reg(afn: Val, bind: Val, o: Val) -> Val {
    let ins = xa_be_a64_ev_air_ins(afn, al_at(o, 0), al_at(o, 1));
    let ds = if (ins.is_none() || al_truthy(&(xa_be_a64_ev_term_p(afn, al_at(o, 0), al_at(o, 1))))) {
        None
    } else {
        xa_air_inst_dsts(ins)
    };
    if pairp(ds) {
        xa_be_a64_ev_ra_reg(bind, xa_air_v_dst_name(head(ds)))
    } else {
        ""
    }
}

/// The non-empty run of `hs` holding index `j`, or nil.
pub fn xa_be_a64_ev_run_of(hs: Val, j: Val) -> Val {
    if hs.is_none() {
        None
    } else if ((j >= nth(1, head(hs))) && (j < nth(2, head(hs)))) {
        head(hs)
    } else {
        xa_be_a64_ev_run_of(tail(hs), j)
    }
}

/// Key of the `claimed` map of an anchor `j` binding RA location `rloc`: the index and the register it writes for it (a
/// pair load anchors two values, one per register).
pub fn xa_be_a64_ev_claim_key(v: Val, j: Val, rloc: Val) -> Val {
    concat(j.to_string(), concat(":", xa_be_a64_ev_anchor_reg(al_at(v, j), rloc)))
}

/// Index of the last register write of v[s, e) not `claimed` by another value's anchor, or -1.
pub fn xa_be_a64_ev_last_free(v: Val, s: Val, e: Val, claimed: Val) -> Val {
    let j = xa_be_a64_ev_last_def(v, s, e, "");
    if (j < 0) {
        -1
    } else if claimed.contains_key(xa_be_a64_ev_claim_key(v, j, "")) {
        xa_be_a64_ev_last_free(v, s, j, claimed)
    } else {
        j
    }
}

/// Last non-empty hot run of block `bid` ending at `s` in `hs` (the code an empty range's lowering merged into), or nil.
pub fn xa_be_a64_ev_prev_run(hs: Val, bid: Val, s: Val, acc: Val) -> Val {
    if hs.is_none() {
        acc
    } else if ((al_at(nth(0, head(hs)), 0) == bid) &&
        (nth(2, head(hs)) == s) &&
        (nth(1, head(hs)) < nth(2, head(hs)))) {
        xa_be_a64_ev_prev_run(tail(hs), bid, s, head(hs))
    } else {
        xa_be_a64_ev_prev_run(tail(hs), bid, s, acc)
    }
}

/// First non-empty hot run of block `bid` starting at `s` in `hs`, or nil.
pub fn xa_be_a64_ev_next_run(hs: Val, bid: Val, s: Val) -> Val {
    if hs.is_none() {
        None
    } else if ((al_at(nth(0, head(hs)), 0) == bid) &&
        (nth(1, head(hs)) == s) &&
        (nth(1, head(hs)) < nth(2, head(hs)))) {
        head(hs)
    } else {
        xa_be_a64_ev_next_run(tail(hs), bid, s)
    }
}

/// True when `ins` writes register `loc` ("" for any register of xa-be-a64-ev-dst-regs).
pub fn xa_be_a64_ev_writes_p(ins: Val, loc: Val) -> Val {
    let ds = xa_be_a64_ev_dst_regs(ins);
    (pairp(ds) && ((loc == "") || (!((member(loc, ds)).is_none()))))
}

/// Destination register names ("xN" below x29 / "dN") of `ins`: both registers of a pair load, else its single
/// destination (xa-be-a64-ev-dst-reg), else nil.
pub fn xa_be_a64_ev_dst_regs(ins: Val) -> Val {
    let __xar_case_k = head(ins);
    if __xar_case_k == sym("ldp-off") || __xar_case_k == sym("ldp-pre") || __xar_case_k == sym("ldp-post") {
        xa_be_a64_ev_gprs_below_29(vec![nth(1, ins), nth(2, ins)], None)
    } else if __xar_case_k == sym("ldp-d-off") || __xar_case_k == sym("ldp-q-off") {
        vec![concat("d", (nth(1, ins)).to_string()), concat("d", (nth(2, ins)).to_string())]
    } else {
        let d = xa_be_a64_ev_dst_reg(ins);
        if (d == "") {
            None
        } else {
            vec![d]
        }
    }
}

/// Names "xN" of the register numbers `rs` below 29, in order, appended to `acc` reversed.
pub fn xa_be_a64_ev_gprs_below_29(rs: Val, acc: Val) -> Val {
    if rs.is_none() {
        reverse(acc)
    } else if (numberp(head(rs)) && (head(rs) < 29)) {
        xa_be_a64_ev_gprs_below_29(tail(rs), cons(concat("x", head(rs).to_string()), acc))
    } else {
        xa_be_a64_ev_gprs_below_29(tail(rs), acc)
    }
}

/// Name of the register an anchor `ins` writes for RA location `rloc`: `rloc` itself when `ins` writes it, else its
/// first destination (xa-be-a64-ev-dst-regs; x0 for a call), else "".
pub fn xa_be_a64_ev_anchor_reg(ins: Val, rloc: Val) -> Val {
    let ds = if al_truthy(&(member(head(ins), vec![sym("bl"), sym("blr")]))) {
        vec!["x0"]
    } else {
        xa_be_a64_ev_dst_regs(ins)
    };
    if ds.is_none() {
        ""
    } else if ((!(rloc == "")) && al_truthy(&(member(rloc, ds)))) {
        rloc
    } else {
        head(ds)
    }
}

/// Destination register name ("xN" / "dN") of a single-destination instruction, or "".
pub fn xa_be_a64_ev_dst_reg(ins: Val) -> Val {
    let op = head(ins);
    if (al_truthy(&(xa_be_a64_peep_single_gpr_def_p(op))) &&
        numberp(nth(1, ins)) &&
        (nth(1, ins) < 29)) {
        concat("x", (nth(1, ins)).to_string())
    } else if al_truthy(&(member(
        op,
        vec![
            sym("fadd-d"),
            sym("fsub-d"),
            sym("fmul-d"),
            sym("fdiv-d"),
            sym("fsqrt-d"),
            sym("frintm-d"),
            sym("frintp-d"),
            sym("frintz-d"),
            sym("fmadd-d"),
            sym("fmsub-d"),
            sym("fmov-dd"),
            sym("fmov-dx"),
            sym("scvtf-dx"),
            sym("fcsel-d"),
            sym("ldr-d"),
            sym("ldur-d"),
            sym("fmov-di"),
            sym("fadd-s"),
            sym("fsub-s"),
            sym("fmul-s"),
            sym("fdiv-s"),
            sym("fsqrt-s"),
            sym("fmadd-s"),
            sym("fmsub-s"),
            sym("fmov-ss"),
            sym("fmov-sx"),
            sym("fcvt-ds"),
            sym("fcvt-sd"),
            sym("ldr-s"),
            sym("ldur-s"),
            sym("ldr-q"),
            sym("ldur-q"),
            sym("ldr-rd"),
            sym("ldr-rs"),
            sym("ldr-rq"),
            sym("cnt-8b"),
            sym("addv-8b"),
            sym("v-mov"),
            sym("v-fcvtl"),
            sym("v-fcvtl2"),
            sym("v-sxtl"),
            sym("v-addp-d"),
            sym("v-faddp-d"),
            sym("v-dup-s"),
            sym("v-dup-d"),
            sym("v-movi0")
        ]
    ))) {
        concat("d", (nth(1, ins)).to_string())
    } else if al_truthy(&(member(
        op,
        vec![
            sym("v-add"),
            sym("v-sub"),
            sym("v-mul"),
            sym("v-mla"),
            sym("v-smin"),
            sym("v-smax"),
            sym("v-cmeq"),
            sym("v-cmgt"),
            sym("v-fadd"),
            sym("v-fsub"),
            sym("v-fmul"),
            sym("v-fmla"),
            sym("v-fcmeq"),
            sym("v-fcmgt"),
            sym("v-orr"),
            sym("v-and"),
            sym("v-bsl"),
            sym("v-addv"),
            sym("v-sminv"),
            sym("v-smaxv"),
            sym("v-dup-gpr"),
            sym("v-ushr"),
            sym("v-usra"),
            sym("v-dup-elt"),
            sym("v-fdiv"),
            sym("v-fsqrt")
        ]
    ))) {
        concat("d", (nth(2, ins)).to_string())
    } else {
        ""
    }
}

/// True for an AIR call opcode whose result 0 is written by the call instruction itself.
pub fn xa_be_a64_ev_call_op_p(op: Val) -> Val {
    (
        (op == "call") ||
        (
            (op == "call.u") ||
            (
                (op == "call.rt") ||
                ((op == "call.clo") || ((op == "h.mv.call") || ((op == "call.ext") || (op == "call.ext.raw"))))
            )
        )
    )
}

/// `((PATH J 0) ...)` anchor texts of the bound calls of AIR instruction `(bid, idx)` in `bound`, on `acc`.
pub fn xa_be_a64_ev_call_anchors(bound: Val, bid: Val, idx: Val, acc: Val) -> Val {
    if bound.is_none() {
        acc
    } else if ((nth(1, head(bound)) == bid) && (nth(2, head(bound)) == idx)) {
        xa_be_a64_ev_call_anchors(tail(bound), bid, idx, cons(
            concat(" (", concat(nth(3, head(bound)), concat(" ", concat((nth(0, head(bound))).to_string(), " 0)")))),
            acc
        ))
    } else {
        xa_be_a64_ev_call_anchors(tail(bound), bid, idx, acc)
    }
}

/// `(def ...)` record texts of the hot runs `hs` on `acc`: result 0 of every AIR instruction with destinations, bound
/// for a call to its machine calls (`x0`, or `d0` for an `f64` / `f32` result) and otherwise to the last register
/// write of its hot range.
pub fn xa_be_a64_ev_defs(hs: Val, v: Val, afn: Val, bound: Val, acc: Val, bind: Val) -> Val {
    let r0 = xa_be_a64_ev_defs_loop(hs, hs, v, afn, bound, acc, bind, HashMap::new(), 0);
    head(xa_be_a64_ev_defs_loop(hs, hs, v, afn, bound, head(r0), bind, tail(r0), 1))
}

/// Loop of xa-be-a64-ev-defs over the hot runs `hr` (`hs` all of them): pass 0 binds the instructions with code of their
/// own, pass 1 the empty ranges (to a neighbour's unclaimed write), so an own-range write is never taken by a merged
/// neighbour; an anchor register already `claimed` (xa-be-a64-ev-claim-key) binds no other value. Returns `(acc . claimed)`.
pub fn xa_be_a64_ev_defs_loop(hr: Val, hs: Val, v: Val, afn: Val, bound: Val, acc: Val, bind: Val, claimed: Val, pass: Val) -> Val {
    if hr.is_none() {
        cons(acc, claimed)
    } else if (!(al_eq((nth(1, head(hr)) < nth(2, head(hr))), (pass == 0)))) {
        xa_be_a64_ev_defs_loop(tail(hr), hs, v, afn, bound, acc, bind, claimed, pass)
    } else {
        let o = nth(0, head(hr));
        let ins = xa_be_a64_ev_air_ins(afn, al_at(o, 0), al_at(o, 1));
        let dsts = if (ins.is_none() || al_truthy(&(xa_be_a64_ev_term_p(afn, al_at(o, 0), al_at(o, 1))))) {
            None
        } else {
            xa_air_inst_dsts(ins)
        };
        let op = (if ins.is_none() { "" } else { xa_be_a64_op_str(xa_air_inst_op(ins)) });
        let d0 = (if pairp(dsts) { head(dsts) } else { None });
        let fp_p = if (!d0.is_none()) {
            member(xa_air_v_dst_type(d0).to_string(), vec!["f64", "f32"])
        } else {
            None
        };
        let rloc = (if d0.is_none() { "" } else { xa_be_a64_ev_ra_reg(bind, xa_air_v_dst_name(d0)) });
        let fpv = if ((pass == 1) &&
                (!d0.is_none()) &&
                (!al_truthy(&(xa_be_a64_ev_call_op_p(op)))) &&
                xa_be_a64_ev_copy_src(ins).is_none()) {
            xa_be_a64_ev_fused_prev(afn, hs, bind, o, v)
        } else {
            -1
        };
        let j0 = (if (d0.is_none() || al_truthy(&(xa_be_a64_ev_call_op_p(op)))) { -1 } else { (if ((!(al_truthy(&(xa_be_a64_ev_loc_p(bind, xa_air_v_dst_name(d0)))))) &&
            ((pass == 1) || (xa_air_v_dst_type(d0).to_string() == "b1"))) { fpv } else { (if ((xa_air_v_dst_type(d0).to_string() == "b1") && (nth(1, head(hr)) >= nth(2, head(hr)))) { -1 } else { (if ((pass == 0) && al_truthy(&(xa_be_a64_ev_fused_next_p(afn, hs, bind, o, rloc, v, head(hr))))) { -1 } else { {
            let ja = xa_be_a64_ev_anchor(v, head(hr), hs, rloc, afn, bind);
            if (ja >= 0) {
                ja
            } else {
                fpv
            }
        } }) }) }) });
        let alias_p = (
            (!d0.is_none()) &&
            (
                (!xa_be_a64_ev_copy_src(ins).is_none()) &&
                (xa_be_a64_ev_last_def(v, nth(1, head(hr)), nth(2, head(hr)), "") < 0)
            )
        );
        let c0 = ((j0 >= 0) && claimed.contains_key(xa_be_a64_ev_claim_key(v, j0, rloc)));
        let jr = (if al_truthy(&(c0)) { xa_be_a64_ev_run_of(hs, j0) } else { None });
        let j = (if al_truthy(&(alias_p)) { -1 } else { (if (!al_truthy(&(c0))) { j0 } else { (if jr.is_none() { -1 } else { xa_be_a64_ev_last_free(v, nth(1, jr), nth(2, jr), claimed) }) }) });
        let src = (if al_truthy(&(alias_p)) { xa_be_a64_ev_copy_src(ins) } else { None });
        let dsa = if (d0.is_none() ||
                al_truthy(&(xa_be_a64_ev_call_op_p(op))) ||
                (!xa_be_a64_ev_copy_src(ins).is_none()) ||
                (pass == 1)) {
            None
        } else {
            {
                let x = (al_at(bind, 11)).get(cons(al_at(o, 0), al_at(o, 1)));
                if x.is_none() {
                    None
                } else {
                    x
                }
            }
        };
        let anch0 = (if d0.is_none() { None } else { (if al_truthy(&(xa_be_a64_ev_call_op_p(op))) { xa_be_a64_ev_call_anchors(bound, al_at(o, 0), al_at(o, 1), None) } else { (if (j >= 0) { vec![concat(" (main ", concat(j.to_string(), " 0)"))] } else { (if (!src.is_none()) { vec![" (main -1 0)"] } else { None }) }) }) });
        let anch = xa_append_fast(xa_be_a64_ev_dup_texts(dsa, None), anch0);
        let loc = (if al_truthy(&(xa_be_a64_ev_call_op_p(op))) { (if al_truthy(&(fp_p)) { "d0" } else { "x0" }) } else { (if (j >= 0) { xa_be_a64_ev_anchor_reg(al_at(v, j), rloc) } else { (if (!src.is_none()) { concat("=", src.to_string()) } else { (if pairp(dsa) { tail(head(dsa)) } else { "" }) }) }) });
        let a1 = if anch.is_none() {
            acc
        } else {
            cons(
                concat(" (", concat(xa_ir_sexp_esc(xa_air_v_dst_name(d0).to_string()), concat(" (", concat(xa_join_rev(anch), concat(") ", concat(xa_ir_sexp_esc(loc), ")")))))),
                acc
            )
        };
        let c1 = (if (j >= 0) { map_put(claimed, xa_be_a64_ev_claim_key(v, j, rloc), true) } else { claimed });
        let mv = if (al_truthy(&(xa_be_a64_ev_call_op_p(op))) && pairp(dsts)) {
            xa_be_a64_ev_mv_defs(head(hr), v, tail(dsts), xa_be_a64_ev_hot_call(bound, al_at(o, 0), al_at(o, 1)), bind, 1, (if al_truthy(&(fp_p)) { 0 } else { 1 }), (if al_truthy(&(fp_p)) { 1 } else { 0 }), a1, c1)
        } else {
            cons(a1, c1)
        };
        xa_be_a64_ev_defs_loop(tail(hr), hs, v, afn, bound, head(mv), bind, tail(mv), pass)
    }
}

/// Anchor texts ` (dup J 0 "REG")` of the duplicate anchors `ds` (`((J . REG) ...)`), on `acc`.
pub fn xa_be_a64_ev_dup_texts(ds: Val, acc: Val) -> Val {
    if ds.is_none() {
        acc
    } else {
        xa_be_a64_ev_dup_texts(tail(ds), cons(
            xa_cat4(" (dup ", head(head(ds)).to_string(), " 0 ", concat(xa_ir_sexp_esc(tail(head(ds))), ")")),
            acc
        ))
    }
}

/// Map `(bid . idx) -> ((J . REG) ...)` of the duplicate runs of the final owners own[j, n) (`(vec bid idx nil K)`,
/// K > 0): the last register write of each run that is no x29 address computation (the copy's computed value), REG
/// the register it writes; runs of no instruction with a result get none.
pub fn xa_be_a64_ev_dup_anchors(v: Val, own: Val, afn: Val, j: Val, n: Val, m: Val) -> Val {
    if (j >= n) {
        m
    } else {
        let o = al_at(own, j);
        if (al_truthy(&(xa_be_a64_ev_dup_p(o))) && (al_at(o, 3) > 0)) {
            let e = xa_be_a64_ev_same_run(own, j, n, o);
            let ins = xa_be_a64_ev_air_ins(afn, al_at(o, 0), al_at(o, 1));
            let ds = if (ins.is_none() ||
                    al_truthy(&(xa_be_a64_ev_term_p(afn, al_at(o, 0), al_at(o, 1)))) ||
                    (!xa_be_a64_ev_copy_src(ins).is_none())) {
                None
            } else {
                xa_air_inst_dsts(ins)
            };
            let ja = (if pairp(ds) { xa_be_a64_ev_last_dup_loop(v, j, e, -1) } else { -1 });
            let r = (if (ja >= 0) { xa_be_a64_ev_anchor_reg(al_at(v, ja), "") } else { "" });
            let k = cons(al_at(o, 0), al_at(o, 1));
            xa_be_a64_ev_dup_anchors(v, own, afn, e, n, if ((ja < 0) || (r == "") || al_truthy(&(member(r, vec!["x16", "x17"])))) {
                m
            } else {
                map_put(m, k, cons(cons(ja, r), (if m.contains_key(k) { m.get(k) } else { None })))
            })
        } else {
            xa_be_a64_ev_dup_anchors(v, own, afn, al_wrap((j + 1)), n, m)
        }
    }
}

/// `(j . path)` of the hot-path machine call bound to AIR call `(bid, idx)` in `bound` (`(j bid idx path flags)`), or
/// `(-1 . "main")`.
pub fn xa_be_a64_ev_hot_call(bound: Val, bid: Val, idx: Val) -> Val {
    if bound.is_none() {
        cons(-1, "main")
    } else if al_truthy(&({
        let b = head(bound);
        ((nth(1, b) == bid) && ((nth(2, b) == idx) && (!(nth(3, b) == "slow"))))
    })) {
        cons(nth(0, head(bound)), nth(3, head(bound)))
    } else {
        xa_be_a64_ev_hot_call(tail(bound), bid, idx)
    }
}

/// Index of the first `csel` of v[s, e) selecting register `xk` (the multi-value receive of result `k`), or -1.
pub fn xa_be_a64_ev_recv_csel(v: Val, s: Val, e: Val, k: Val) -> Val {
    if (s >= e) {
        -1
    } else if (al_eq(head(al_at(v, s)), sym("csel")) && (nth(2, al_at(v, s)) == k)) {
        s
    } else {
        xa_be_a64_ev_recv_csel(v, al_wrap((s + 1)), e, k)
    }
}

/// True when `ins` is a multi-value receive `csel` selecting a different ABI result register (`rn != k`).
// local
fn xa_be_a64_ev_other_mv_csel_p(ins: Val, k: Val) -> Val {
    (
        pairp(ins) &&
        (
            al_eq(head(ins), sym("csel")) &&
            ((nth(3, ins) == 16) && ((nth(4, ins) == "gt") && (!(nth(2, ins) == k))))
        )
    )
}

/// Emit `(def ...)` anchors for multi-result AIR call `dsts` from hot machine call `hc`: prefers the result's own
/// receive `csel`, then its last/first write (excluding another result's receive `csel`), else the call itself.
pub fn xa_be_a64_ev_mv_defs(h: Val, v: Val, dsts: Val, hc: Val, bind: Val, i: Val, g: Val, f: Val, acc: Val, claimed: Val) -> Val {
    if (dsts.is_none() || (head(hc) < 0)) {
        cons(acc, claimed)
    } else {
        let cj = head(hc);
        let d = head(dsts);
        let fp_p = member(xa_air_v_dst_type(d).to_string(), vec!["f64", "f32"]);
        let k = (if al_truthy(&(fp_p)) { f } else { g });
        let abi = concat((if al_truthy(&(fp_p)) { "d" } else { "x" }), k.to_string());
        let rloc = xa_be_a64_ev_ra_reg(bind, xa_air_v_dst_name(d));
        let rl = (if (rloc == "") { (if (k < 8) { abi } else { "" }) } else { rloc });
        let jc = if (al_truthy(&(fp_p)) || (k >= 8)) {
            -1
        } else {
            xa_be_a64_ev_recv_csel(v, al_wrap((cj + 1)), nth(2, h), k)
        };
        let j1a = (if (jc >= 0) { jc } else { (if (rl == "") { -1 } else { xa_be_a64_ev_last_def(v, al_wrap((cj + 1)), nth(2, h), rl) }) });
        let j1 = if ((jc < 0) && (j1a >= 0) && al_truthy(&(xa_be_a64_ev_other_mv_csel_p(al_at(v, j1a), k)))) {
            -1
        } else {
            j1a
        };
        let ja = if ((j1 >= 0) || (k >= 8)) {
            j1
        } else {
            xa_be_a64_ev_first_def(v, al_wrap((cj + 1)), nth(2, h), abi)
        };
        let j = if ((jc < 0) && (ja >= 0) && al_truthy(&(xa_be_a64_ev_other_mv_csel_p(al_at(v, ja), k)))) {
            -1
        } else {
            ja
        };
        let rl_2 = (if (jc >= 0) { concat("x", (nth(1, al_at(v, jc))).to_string()) } else { (if (j == j1) { rl } else { abi }) });
        let txt = (if (j >= 0) { xa_cat4(j.to_string(), concat(" ", i.to_string()), ")) ", xa_ir_sexp_esc(rl_2)) } else { (if (k < 8) { xa_cat4(cj.to_string(), concat(" ", i.to_string()), ")) ", xa_ir_sexp_esc(abi)) } else { None }) });
        let c1 = (if (j >= 0) { map_put(claimed, xa_be_a64_ev_claim_key(v, j, rl_2), true) } else { claimed });
        xa_be_a64_ev_mv_defs(h, v, tail(dsts), hc, bind, al_wrap((i + 1)), (if al_truthy(&(fp_p)) { g } else { al_wrap((g + 1)) }), (if al_truthy(&(fp_p)) { al_wrap((f + 1)) } else { f }), if txt.is_none() {
            acc
        } else {
            cons(
                xa_cat4(
                    " (",
                    xa_ir_sexp_esc(xa_air_v_dst_name(d).to_string()),
                    concat(" ( (", concat(tail(hc), " ")),
                    concat(txt, ")")
                ),
                acc
            )
        }, c1)
    }
}

/// `(def ...)` texts on `acc` of the block parameters of `afn` from block `b` with a register RA location: `(main -2 0)`
/// records the register a parameter takes at its block's entry (where the verifier renames each edge argument).
pub fn xa_be_a64_ev_param_defs(afn: Val, b: Val, bind: Val, acc: Val) -> Val {
    let blks = xa_air_fn_blocks(afn);
    if (b >= xa_air_v_nblks(blks)) {
        acc
    } else {
        xa_be_a64_ev_param_defs(afn, al_wrap((b + 1)), bind, xa_be_a64_ev_param_defs_loop(xa_air_blk_params(xa_air_v_blk_at(blks, b)), bind, acc))
    }
}

/// xa-be-a64-ev-param-defs over one block's parameter list `ps` (records register or GC-slot RA location).
pub fn xa_be_a64_ev_param_defs_loop(ps: Val, bind: Val, acc: Val) -> Val {
    if ps.is_none() {
        acc
    } else {
        let nm = xa_air_v_param_name(head(ps));
        let r0 = xa_be_a64_ev_ra_reg(bind, nm);
        let r = if (!(r0 == "")) {
            r0
        } else {
            {
                let vid = xa_air_ra_vmap_get(al_at(bind, 7), nm);
                let loc = (if vid.is_none() { None } else { xa_be_a64_ra_loc(al_at(bind, 8), vid) });
                if (pairp(loc) && al_eq(head(loc), sym("gc-slot")) && numberp(nth(1, loc)) && (nth(1, loc) >= 0)) {
                    concat("g", (al_wrap((-16 - al_wrap((8 * nth(1, loc)))))).to_string())
                } else if (pairp(loc) && al_eq(head(loc), sym("raw-slot")) && numberp(nth(1, loc)) && (nth(1, loc) >= 0)) {
                    let off = (xa_be_a64_fr_raw_map(al_at(bind, 12))).get(nth(1, loc));
                    if (numberp(off) && (off <= -16) && ((al_wrap((0 - off)) & 7) == 0)) {
                        concat("g", off.to_string())
                    } else {
                        ""
                    }
                } else {
                    ""
                }
            }
        };
        xa_be_a64_ev_param_defs_loop(tail(ps), bind, if (r == "") {
            acc
        } else {
            cons(
                xa_cat4(" (", xa_ir_sexp_esc(nm.to_string()), " ( (main -2 0)) ", concat(xa_ir_sexp_esc(r), ")")),
                acc
            )
        })
    }
}

/// True when the AIR instruction after owner `o` in its block has an empty hot range among the runs `hs`, is no identity
/// copy or call, and its first destination's RA register `rn` is the one `o`'s range `h` computes: `rn` is `o`'s own
/// register `rloc`, or the range writes `rn` after its last write of `rloc` (the lowering of `o` emitted the fused
/// instruction of its user, such as a shift folded into a shifted-operand `orr` or a multiply into a `madd`, whose
/// value is the user's).
pub fn xa_be_a64_ev_fused_next_p(afn: Val, hs: Val, bind: Val, o: Val, rloc: Val, v: Val, h: Val) -> Val {
    let nx = xa_be_a64_ev_air_ins(afn, al_at(o, 0), al_wrap((al_at(o, 1) + 1)));
    let r = xa_be_a64_ev_run_at(hs, al_at(o, 0), al_wrap((al_at(o, 1) + 1)));
    let ds = if (nx.is_none() ||
            al_truthy(&(xa_be_a64_ev_term_p(afn, al_at(o, 0), al_wrap((al_at(o, 1) + 1)))))) {
        None
    } else {
        xa_air_inst_dsts(nx)
    };
    let rn = (if pairp(ds) { xa_be_a64_ev_ra_reg(bind, xa_air_v_dst_name(head(ds))) } else { "" });
    if pairp(r) {
        if (nth(1, r) >= nth(2, r)) {
            if pairp(ds) {
                if xa_be_a64_ev_copy_src(nx).is_none() {
                    if (!(xa_air_v_dst_type(head(ds)).to_string() == "b1")) {
                        if (!al_truthy(&(xa_be_a64_ev_call_op_p(xa_be_a64_op_str(xa_air_inst_op(nx)))))) {
                            if ((!(rn == "")) && (rn == rloc)) {
                                true
                            } else {
                                if ((!(rn == "")) &&
                                        (xa_be_a64_ev_last_def(v, nth(1, h), nth(2, h), rn) > (if (rloc == "") { -1 } else { xa_be_a64_ev_last_def(v, nth(1, h), nth(2, h), rloc) }))) {
                                    true
                                } else {
                                    {
                                        let jw = xa_be_a64_ev_last_def(v, nth(1, h), nth(2, h), "");
                                        (
                                            (!(rloc == "")) &&
                                            (
                                                (xa_be_a64_ev_last_def(v, nth(1, h), nth(2, h), rloc) < 0) &&
                                                (
                                                    (jw >= 0) &&
                                                    (
                                                        (jw == al_wrap((nth(2, h) - 1))) &&
                                                        (
                                                            (!(al_truthy(&(member(xa_be_a64_ev_anchor_reg(al_at(v, jw), ""), vec!["x16", "x17"]))))) &&
                                                            (
                                                                (!(al_truthy(&(xa_be_a64_ev_has_call_p(v, nth(1, h), nth(2, h)))))) &&
                                                                (!(al_truthy(&(xa_be_a64_ev_call_op_p(xa_be_a64_op_str(xa_air_inst_op(xa_be_a64_ev_air_ins(afn, al_at(o, 0), al_at(o, 1)))))))))
                                                            )
                                                        )
                                                    )
                                                )
                                            )
                                        )
                                    }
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
}

/// True when v[s, e) holds a call.
pub fn xa_be_a64_ev_has_call_p(v: Val, s: Val, e: Val) -> Val {
    if (s >= e) {
        None
    } else if al_truthy(&(member(head(al_at(v, s)), vec![sym("bl"), sym("blr")]))) {
        true
    } else {
        xa_be_a64_ev_has_call_p(v, al_wrap((s + 1)), e)
    }
}

/// Anchor index in the range of the AIR instruction just before owner `o` when `o` (an empty range) is the user that
/// instruction's lowering computed (xa-be-a64-ev-fused-next-p): the range's last register write (into `o`'s register,
/// or the register its edge argument goes to); else -1.
pub fn xa_be_a64_ev_fused_prev(afn: Val, hs: Val, bind: Val, o: Val, v: Val) -> Val {
    let po = if (al_at(o, 1) > 0) {
        vec![al_at(o, 0), al_wrap((al_at(o, 1) - 1)), al_at(o, 2)]
    } else {
        None
    };
    let ph = (if po.is_none() { None } else { xa_be_a64_ev_run_at(hs, al_at(po, 0), al_at(po, 1)) });
    let pi = (if po.is_none() { None } else { xa_be_a64_ev_air_ins(afn, al_at(po, 0), al_at(po, 1)) });
    let pd = (if pi.is_none() { None } else { xa_air_inst_dsts(pi) });
    let prl = (if pairp(pd) { xa_be_a64_ev_ra_reg(bind, xa_air_v_dst_name(head(pd))) } else { "" });
    if (pairp(ph) &&
        (nth(1, ph) < nth(2, ph)) &&
        (!(prl == "")) &&
        al_truthy(&(xa_be_a64_ev_fused_next_p(afn, hs, bind, po, prl, v, ph)))) {
        xa_be_a64_ev_last_def(v, nth(1, ph), nth(2, ph), "")
    } else {
        -1
    }
}

/// The hot run of AIR position `(bid, idx)` in `hs`, or nil.
pub fn xa_be_a64_ev_run_at(hs: Val, bid: Val, idx: Val) -> Val {
    if hs.is_none() {
        None
    } else if al_truthy(&({
        let o = nth(0, head(hs));
        (vecp(o) && ((al_at(o, 0) == bid) && (al_at(o, 1) == idx)))
    })) {
        head(hs)
    } else {
        xa_be_a64_ev_run_at(tail(hs), bid, idx)
    }
}

/// Operand name of a one-operand identity AIR instruction (a bit reinterpretation, move, refinement, or `l.fix.word` of
/// a tag-0 word) lowered to no code, whose result therefore shares its operand's register; else nil.
pub fn xa_be_a64_ev_copy_src(ins: Val) -> Val {
    let op = xa_be_a64_op_str(xa_air_inst_op(ins));
    let args = xa_air_inst_args(ins);
    let a0 = (if pairp(args) { head(args) } else { None });
    if (pairp(args) &&
        tail(args).is_none() &&
        al_eq(xa_air_v_op_tag(a0), sym("var")) &&
        ((op == "l.val.bits") ||
            (op == "l.bits.val") ||
            (op == "l.bitcast") ||
            (op == "l.mov") ||
            (op == "h.refine") ||
            ((op == "l.fix.word") &&
                al_truthy(&(xa_air_opt_kd_attr_true_p(xa_air_inst_attrs(ins), "tag0")))))) {
        xa_air_v_op_arg1(a0)
    } else {
        None
    }
}

/// True when `(bid, idx)` names the terminator of its block.
pub fn xa_be_a64_ev_term_p(afn: Val, bid: Val, idx: Val) -> Val {
    (idx == xa_air_v_ninsts(xa_air_blk_insts(xa_air_v_blk_at(xa_air_fn_blocks(afn), bid))))
}

/// The ` (ev 1 (csp-v1 N PEND (imap (fn NAME) ...) (def ...) (use) (calls ...) (site ...) ...) [(tier2-v1 ...)])`
/// element of one dump entry, bound to its compiled AIR-L function (ranges and defs for every function, with or without
/// a site: alien-ir-verify checks every AIR-bearing entry against its full binding): `bind` is
/// `(vec air-fn mfn ra-res emit-ord fn-lbl-map marked-emitted-ir clean-ir vmap locations block-labels owners dup-anchors)`,
/// `owners` the per-pass owners of the final instructions (xa-be-a64-own-chain), `dup-anchors` the slot
/// xa-be-a64-ev-defs reads the duplicate anchors from (filled here, xa-be-a64-ev-dup-anchors).
pub fn xa_be_a64_csp_bind_ev(ir_list: Val, bind: Val, xcmdata: Val) -> Val {
    let afn = al_at(bind, 0);
    let v = xa_air_list_to_vec(ir_list);
    let n = v.len();
    let sp = xa_be_a64_ev_split(al_at(bind, 5), -1, -1, None, None, None, None);
    let ev = xa_air_list_to_vec(head(sp));
    let pos = xa_be_a64_ev_pos_map(al_at(bind, 3), 0, HashMap::new());
    let evo = xa_air_list_to_vec(tail(sp));
    let own0 = xa_be_a64_ev_sw_prefix(v, al_at(bind, 10), ev, evo);
    let bl_m = xa_be_a64_ev_blk_lbls(al_at(bind, 9), al_at(bind, 3), HashMap::new());
    let own0a = xa_be_a64_ev_force_lbls(ir_list, xa_be_a64_ev_late_pro(own0, None, None), bl_m, None);
    let own0b = xa_be_a64_ev_stubs(ir_list, own0a, None, None, None, xa_be_a64_ev_br_owners(ir_list, own0a, HashMap::new()));
    let own2 = xa_be_a64_ev_final_owners(v, ir_list, own0b, pos);
    let own = xa_be_a64_ev_dup_check(v, xa_be_a64_ev_call_own(v, own2, afn, al_at(bind, 4), 0, n), 0, n, None);
    let kv = xa_be_a64_ev_keys(own, pos, 0, n, None);
    let runs = xa_be_a64_ev_runs(own, kv, 0, n, 0, None);
    let fp = xa_be_a64_csp_ev_frame(v);
    let cr = xa_be_a64_ev_calls(v, 0, n, own, kv, afn, al_at(bind, 1), runs, al_at(bind, 4), HashMap::new(), None, None);
    let seq = xa_be_a64_ev_seq(runs, afn, n, None, 0, HashMap::new(), None);
    let imap = xa_be_a64_ev_seq_text(seq, afn, runs, None);
    let sp_2 = xa_be_a64_csp_ev_spans(v, 0, n, None, None, None);
    let sites = xa_be_a64_ev_sites(v, sp_2, n, head(fp), tail(cr), xa_be_a64_csp_ev_sites(
        v,
        sp_2,
        0,
        n,
        head(fp),
        None,
        xa_be_a64_ev_ordinary(tail(cr), HashMap::new())
    ));
    let csp = xa_cat5(
        xa_cat4("(csp-v1 ", head(fp).to_string(), " ", tail(fp).to_string()),
        xa_cat4(" (imap (fn ", xa_ir_sexp_esc(xa_air_fn_name(afn).to_string()), ")", xa_join_rev(imap)),
        xa_cat3(
            ") (def",
            xa_join_rev(xa_be_a64_ev_param_defs(afn, 0, bind, xa_be_a64_ev_defs(xa_be_a64_ev_sel_runs(seq, None, None), v, afn, tail(cr), None, map_put(bind, 11, xa_be_a64_ev_dup_anchors(v, own, afn, 0, n, HashMap::new()))))),
            ") (use) (calls"
        ),
        xa_join_chunks(head(cr)),
        xa_cat3(")", xa_join_rev(sites), ")")
    );
    let t2 = xa_be_a64_tier2_dump_ev(afn, ir_list);
    let ro = if ((!(t2 == "")) && (xa_be_a64_tier2_out_bytes(afn) > 0)) {
        xa_be_a64_t2_fmt_rodata(ir_list, xcmdata)
    } else {
        ""
    };
    concat(" (ev 1 ", concat(csp, (if (t2 == "") { ")" } else { concat(" ", concat(t2, concat(ro, ")"))) })))
}

