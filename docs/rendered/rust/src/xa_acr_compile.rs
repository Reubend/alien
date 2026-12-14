// [Alien pure view (rust) | 81 fns, 0 structs | 14 effectful]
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
fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Verify lowered SSA argument types match the exact expected native ABI parameter types.
// local
fn xa_acr_c_asm_args_match(args: Val, types: Val, table: Val) -> Val {
    if args.is_none() {
        types.is_none()
    } else if types.is_none() {
        None
    } else if (xa_air_v_op_type(head(args), table) == head(types)) {
        xa_acr_c_asm_args_match(tail(args), tail(types), table)
    } else {
        None
    }
}

/// Check a lowered call or tailcall against the indexed handwritten ASM root signature map.
// local
fn xa_acr_c_asm_sig_ok(args: Val, rets: Val, table: Val, roots_m: Val) -> Val {
    let root = xa_sb_get_val(xa_air_v_callee_name(args), roots_m);
    if root.is_none() {
        true
    } else {
        if (nth(2, root) == rets) {
            xa_acr_c_asm_args_match(tail(args), nth(1, root), table)
        } else {
            None
        }
    }
}

/// Walk all instructions in one AIR-L block and fail closed on any ASM root signature mismatch.
// local
fn xa_acr_c_check_asm_insts(is: Val, i: Val, n: Val, table: Val, roots_m: Val) -> Val {
    if (i >= n) {
        true
    } else {
        let ins = xa_air_v_inst_at(is, i);
        let op = xa_air_inst_op(ins);
        if (al_truthy(&(xa_air_v_any_call_op_p(op))) &&
            (!(al_truthy(&(xa_acr_c_asm_sig_ok(xa_air_inst_args(ins), xa_acr_param_types(xa_air_inst_dsts(ins), None), table, roots_m)))))) {
            panic!("{}", concat("acr-compile: ASM call signature mismatch: ", xa_air_v_callee_name(xa_air_inst_args(ins))));
        } else {
            xa_acr_c_check_asm_insts(is, al_wrap((i + 1)), n, table, roots_m)
        }
    }
}

/// Walk all blocks and tailcall terminators of one AIR-L function to verify ASM root signatures.
// local
fn xa_acr_c_check_asm_blocks(bs: Val, i: Val, n: Val, table: Val, rets: Val, roots_m: Val) -> Val {
    if (i >= n) {
        true
    } else {
        let b = xa_air_v_blk_at(bs, i);
        let is = xa_air_blk_insts(b);
        let term = xa_air_blk_term(b);
        let op = xa_air_term_op(term);
        xa_acr_c_check_asm_insts(is, 0, xa_air_v_ninsts(is), table, roots_m);
        if (((op == "tailcall.rt") || (op == "tailcall") || (op == "tailcall.u")) &&
            (!(al_truthy(&(xa_acr_c_asm_sig_ok(xa_air_term_args(term), rets, table, roots_m)))))) {
            panic!("{}", concat("acr-compile: ASM tailcall signature mismatch: ", xa_air_v_callee_name(xa_air_term_args(term))));
        } else {
            xa_acr_c_check_asm_blocks(bs, al_wrap((i + 1)), n, table, rets, roots_m)
        }
    }
}

/// Walk every lowered optional runtime routine against the indexed handwritten ASM root map.
// local
fn xa_acr_c_check_asm_calls_m(fs: Val, roots_m: Val) -> Val {
    if fs.is_none() {
        true
    } else {
        let f = head(fs);
        let bs = xa_air_fn_blocks(f);
        xa_acr_c_check_asm_blocks(bs, 0, xa_air_v_nblks(bs), xa_air_fn_valtbl(f), xa_air_fn_rets(f), roots_m);
        xa_acr_c_check_asm_calls_m(tail(fs), roots_m)
    }
}

/// Check every lowered optional runtime routine against declared handwritten ASM root signatures.
// local
fn xa_acr_c_check_asm_calls(fs: Val, roots: Val) -> Val {
    xa_acr_c_check_asm_calls_m(fs, xa_acr_index_asm_roots(roots, HashMap::new()))
}

/// Optimize one compiled x86-64 user function IR list, matching stock non-sandbox -O2 peephole quality.
// local
fn xa_acr_c_peephole(ir_list: Val, cmod: Val, o2_p: Val) -> Val {
    if (al_truthy(&(o2_p)) || xa_cmod_sandbox_p(cmod).is_none()) {
        xa_peephole_o2(ir_list)
    } else {
        xa_peephole_for_mod(ir_list, cmod)
    }
}

/// Verify post-RA CFG directly on the numeric peephole output with exact TC-addressing mode r15-p.
// local
fn xa_acr_c_verify_user_ir(fname: Val, ir_list: Val, jtbl_map: Val, preempt_p: Val, r15_p: Val) -> Val {
    if preempt_p.is_none() {
        true
    } else {
        let vr = xa_acr_verify_post_ra_cfg_norm(fname, ir_list, jtbl_map, r15_p);
        if (pairp(vr) && al_truthy(&(head(vr)))) {
            true
        } else {
            panic!("{}", concat("acr-compile: post-RA CFG verification failed in ", fname));
        }
    }
}

/// Conservative upper bound on the stack bytes one compiled x86-64 function claims below its entry rsp: the return
/// address plus every push / push-i, `sub rsp, +k`, `add rsp, -k`, `lea rsp, [rsp - k]`, and 16 bytes for `and rsp`.
/// Sizes the green-stack guard margin so no guarded entry can step a frame over the guard page (rt_acr_ensure_sched).
// local
fn xa_acr_c_frame_bytes(ir_list: Val, acc: Val) -> Val {
    if ir_list.is_none() {
        acc
    } else {
        let ins = head(ir_list);
        let op = (if pairp(ins) { head(ins) } else { -1 });
        let add = {
            match op {
                18 | 20 => {
                    8
                }
                12 => {
                    let k = nth(2, ins);
                    if ((nth(1, ins) == 4) && numberp(k) && (k > 0)) {
                        k
                    } else {
                        0
                    }
                }
                11 => {
                    let k = nth(2, ins);
                    if ((nth(1, ins) == 4) && numberp(k) && (k < 0)) {
                        (0 - k)
                    } else {
                        0
                    }
                }
                14 => {
                    let k = nth(3, ins);
                    if ((nth(1, ins) == 4) && (nth(2, ins) == 4) && numberp(k) && (k < 0)) {
                        (0 - k)
                    } else {
                        0
                    }
                }
                31 => {
                    if (nth(1, ins) == 4) {
                        16
                    } else {
                        0
                    }
                }
                _ => {
                    0
                }
            }
        };
        xa_acr_c_frame_bytes(tail(ir_list), (acc + add))
    }
}

/// Larger of the running maximum frame claim `mf` and the claim of one compiled function IR list.
// local
fn xa_acr_c_max_frame(mf: Val, ir_list: Val) -> Val {
    let fb = xa_acr_c_frame_bytes(ir_list, 8);
    if (fb > mf) {
        fb
    } else {
        mf
    }
}

/// Compile and check one function with a pre-allocated RA target before handing IR to either assembler path.
// local
fn xa_acr_c_compile_one(afn: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, o2_p: Val, preempt_p: Val, target: Val) -> Val {
    let old_data = xa_cmod_xcmdata(cmod);
    let res = xa_be_x64_compile_fn_with_tgt(
        afn,
        fn_lbl_map,
        data_map,
        cmod,
        None,
        (!xa_cmod_sandbox_p(cmod).is_none()),
        target
    );
    if al_truthy(&(xa_air_err_p(res))) {
        panic!("{}", tail(res));
    } else {
        let payload = tail(res);
        let new_cmod = nth(1, payload);
        let opt0 = xa_acr_c_peephole(head(payload), new_cmod, o2_p);
        let opt = if al_truthy(&(preempt_p)) {
            xa_acr_inline_poll_x64(opt0, xa_air_fn_name(afn), None)
        } else {
            opt0
        };
        let jtbl_map = if al_truthy(&(preempt_p)) {
            xa_acr_extract_jtbls(xa_cmod_xcmdata(new_cmod), old_data, None, HashMap::new())
        } else {
            None
        };
        xa_acr_c_verify_user_ir(xa_air_fn_name(afn), (if xa_cmod_xcmdbg(new_cmod).is_none() { opt } else { xa_acr_c_drop_dbg_lbls(opt, None) }), jtbl_map, preempt_p, None);
        cons(opt, xa_par_reset_code(new_cmod))
    }
}

/// `-g` IR without its zero-size `xdbg_*` statement labels, which encode no bytes and no instruction targets, so the
/// post-RA CFG verifier checks exactly the machine code of the ordinary build instead of treating each one as an entry.
// local
fn xa_acr_c_drop_dbg_lbls(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        xa_acr_c_drop_dbg_lbls(tail(xs), if (pairp(ins) &&
                (head(ins) == 0) &&
                stringp(nth(1, ins)) &&
                (string_find(nth(1, ins), "xdbg_", 0) == 0)) {
            acc
        } else {
            cons(ins, acc)
        })
    }
}

/// Stream checked non-top user definitions sequentially, retaining their maximum frame claim.
// local
fn xa_acr_c_compile_user_fns_seq(funcs: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, o2_p: Val, preempt_p: Val, target: Val, sst: Val, mf: Val) -> Val {
    if funcs.is_none() {
        vec![cmod, sst, mf]
    } else {
        let r = xa_acr_c_compile_one(head(funcs), fn_lbl_map, data_map, cmod, o2_p, preempt_p, target);
        let ir = head(r);
        xa_acr_c_compile_user_fns_seq(tail(funcs), fn_lbl_map, data_map, tail(r), o2_p, preempt_p, target, xa_stream_add_fn_ir(ir, 4194304, sst), xa_acr_c_max_frame(mf, ir))
    }
}

/// Compile, verify post-RA CFG, and stream one parallel worker's chunk of ACR user functions.
// local
fn xa_acr_c_par_compile_user_loop(funcs: Val, fn_lbl_map: Val, data_map: Val, mod_: Val, o2_p: Val, preempt_p: Val, target: Val, sst: Val, sdefs: Val, mf: Val) -> Val {
    if funcs.is_none() {
        vec![mod_, sst, sdefs, mf]
    } else {
        let r = xa_acr_c_compile_one(head(funcs), fn_lbl_map, data_map, mod_, o2_p, preempt_p, target);
        let opt = head(r);
        let nmod = tail(r);
        let streamed = xa_par_stream_fn(opt, sst, sdefs);
        xa_acr_c_par_compile_user_loop(tail(funcs), fn_lbl_map, data_map, nmod, o2_p, preempt_p, target, head(streamed), tail(streamed), xa_acr_c_max_frame(mf, opt))
    }
}

/// Push bytes s[0..i] in reverse order onto acc so reversing acc places the last byte first in reverse cacc order.
// local
fn xa_acr_c_push_str_pk_rev(s: Val, i: Val, acc: Val) -> Val {
    if (i < 0) {
        acc
    } else {
        xa_acr_c_push_str_pk_rev(s, al_wrap((i - 1)), cons(xa_pk1(al_at(s, i)), acc))
    }
}

/// Expand raw string chunks (opcode 48 ascii) in reverse code accumulator cacc into packed xa-pk1 fixnums
/// for xa-par-pack-cacc without modifying stock xa_comp_mod.
// local
fn xa_acr_c_norm_cacc_strs(cacc: Val, acc: Val) -> Val {
    if cacc.is_none() {
        reverse(acc)
    } else {
        let el = head(cacc);
        if stringp(el) {
            xa_acr_c_norm_cacc_strs(tail(cacc), xa_acr_c_push_str_pk_rev(el, al_wrap((el.len() - 1)), acc))
        } else {
            xa_acr_c_norm_cacc_strs(tail(cacc), cons(el, acc))
        }
    }
}

/// Parallel x86-64 ACR user codegen worker returning a 16-byte-aligned packed chunk plus its max frame claim.
pub fn xa_acr_c_par_compile_user_chunk(task: Val) -> Val {
    let base_id = nth(0, task);
    let chunk_funcs = nth(1, task);
    let mod1b = nth(2, task);
    let fn_lbl_map = nth(3, task);
    let data_map = nth(4, task);
    let o2_p = nth(5, task);
    let preempt_p = nth(6, task);
    let m0 = xa_cmod_upd(
        mod1b,
        _code,
        None,
        _cold,
        None,
        _id,
        base_id,
        _lams,
        None,
        _symord,
        None,
        _strord,
        None,
        _bigord,
        None,
        _quos,
        None,
        _data,
        None
    );
    let target = xa_air_ra_target_x64();
    let res = xa_acr_c_par_compile_user_loop(chunk_funcs, fn_lbl_map, data_map, m0, o2_p, preempt_p, target, xa_stream_new(0, None), None, 0);
    let mf_mod = nth(0, res);
    let csst = nth(1, res);
    let sdefs = nth(2, res);
    let chunk_mf = nth(3, res);
    let cpos0 = head(csst);
    let cpad = xa_align32_pad(cpos0);
    let cpos = al_wrap((cpos0 + cpad));
    let cacc = xa_acr_c_norm_cacc_strs(xa_push_nops(cpad, nth(2, csst)), None);
    let packed = xa_par_pack_cacc(cacc, 0, None, None);
    vec![
        cpos,
        nth(0, packed),
        nth(1, packed),
        nth(2, packed),
        sdefs,
        xa_cmod_xcmcold(mf_mod),
        xa_cmod_xcmsymord(mf_mod),
        xa_cmod_xcmstrord(mf_mod),
        xa_cmod_xcmbigord(mf_mod),
        xa_cmod_xcmquos(mf_mod),
        xa_cmod_xcmdata(mf_mod),
        chunk_mf
    ]
}

/// Fold the maximum frame byte claim across all parallel x86-64 worker chunk results.
// local
fn xa_acr_c_fold_chunk_mf(res_vec: Val, i: Val, n: Val, mf: Val) -> Val {
    if (i >= n) {
        mf
    } else {
        let cmf = nth(11, al_at(res_vec, i));
        xa_acr_c_fold_chunk_mf(res_vec, al_wrap((i + 1)), n, (if (cmf > mf) { cmf } else { mf }))
    }
}

/// Compile and post-RA verify non-top user functions using parallel pmap-vec workers when >= 16 functions exist.
// local
fn xa_acr_c_compile_user_fns(funcs: Val, mod_data: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, o2_p: Val, preempt_p: Val, sst: Val, mf: Val) -> Val {
    let n_fns = xa_list_len(funcs);
    if ((n_fns >= 16) && xa_cmod_sandbox_p(cmod).is_none()) {
        let cmodp = xa_air_preintern_data_loop(mod_data, cmod);
        let cmodw = xa_air_strip_cmod_worker(cmodp, xa_cmod_xcmprof(cmodp));
        let nworkers = (if (n_fns >= 32) { 8 } else { 4 });
        let id0 = xa_cmod_xcmid(cmodp);
        let tasks = xa_air_split_chunks_rr(funcs, nworkers, id0, 10000000, cmodw, fn_lbl_map, data_map, o2_p, preempt_p);
        let res_vec = pmap_vec(xa_acr_c_par_compile_user_chunk, tasks);
        let mf1 = xa_acr_c_fold_chunk_mf(res_vec, 0, res_vec.len(), mf);
        let pos0 = head(sst);
        let pad0 = xa_align32_pad(pos0);
        let pos0a = al_wrap((pos0 + pad0));
        let acc0a = xa_push_nops(pad0, nth(2, sst));
        let merged = xa_par_merge_chunks_opts(
            res_vec,
            0,
            cmodp,
            4194304,
            pos0a,
            nth(1, sst),
            acc0a,
            xa_cmod_xcmcold(cmodp),
            xa_cmod_xcmsyms(cmodp),
            xa_cmod_xcmsymord(cmodp),
            xa_cmod_xcmstrs(cmodp),
            xa_cmod_xcmstrord(cmodp),
            xa_cmod_xcmbigs(cmodp),
            xa_cmod_xcmbigord(cmodp),
            xa_cmod_xcmquos(cmodp),
            xa_cmod_xcmdata(cmodp),
            true
        );
        vec![head(merged), tail(merged), mf1]
    } else {
        xa_acr_c_compile_user_fns_seq(funcs, fn_lbl_map, data_map, cmod, o2_p, preempt_p, xa_air_ra_target_x64(), sst, mf)
    }
}

/// Compile shaken optional ACR runtime routines in parallel via pmap-vec when >= 16 routines survive.
// local
fn xa_acr_c_compile_opt_fns(opt_fns: Val, opt_data: Val, merged_lbls: Val, opt_dm: Val, cmod0d: Val, sst2: Val) -> Val {
    let n_opt = xa_list_len(opt_fns);
    if ((n_opt >= 16) && xa_cmod_sandbox_p(cmod0d).is_none()) {
        let cmodp = xa_air_preintern_data_loop(opt_data, cmod0d);
        let cmodw = xa_air_strip_cmod_worker(cmodp, xa_cmod_xcmprof(cmodp));
        let nworkers = (if (n_opt >= 32) { 8 } else { 4 });
        let id0 = xa_cmod_xcmid(cmodp);
        let tasks = xa_air_split_chunks_rr(opt_fns, nworkers, id0, 10000000, cmodw, merged_lbls, opt_dm, None, None);
        let res_vec = pmap_vec(xa_air_par_compile_chunk, tasks);
        let pos0 = head(sst2);
        let pad0 = xa_align32_pad(pos0);
        let pos0a = al_wrap((pos0 + pad0));
        let acc0a = xa_push_nops(pad0, nth(2, sst2));
        xa_par_merge_chunks_opts(
            res_vec,
            0,
            cmodp,
            4194304,
            pos0a,
            nth(1, sst2),
            acc0a,
            xa_cmod_xcmcold(cmodp),
            xa_cmod_xcmsyms(cmodp),
            xa_cmod_xcmsymord(cmodp),
            xa_cmod_xcmstrs(cmodp),
            xa_cmod_xcmstrord(cmodp),
            xa_cmod_xcmbigs(cmodp),
            xa_cmod_xcmbigord(cmodp),
            xa_cmod_xcmquos(cmodp),
            xa_cmod_xcmdata(cmodp),
            true
        )
    } else {
        xa_air_compile_fns_loop(opt_fns, merged_lbls, opt_dm, cmod0d, None, sst2)
    }
}

/// Collect sequential top-init IR while retaining its contribution to the frame guard.
// local
fn xa_acr_c_compile_top_fns(funcs: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, o2_p: Val, preempt_p: Val, target: Val, acc: Val, mf: Val) -> Val {
    if funcs.is_none() {
        vec![cmod, reverse(acc), mf]
    } else {
        let r = xa_acr_c_compile_one(head(funcs), fn_lbl_map, data_map, cmod, o2_p, preempt_p, target);
        let ir = head(r);
        xa_acr_c_compile_top_fns(tail(funcs), fn_lbl_map, data_map, tail(r), o2_p, preempt_p, target, cons(ir, acc), xa_acr_c_max_frame(mf, ir))
    }
}

/// Rewrite the normalized ACR .data so the quad after (label "acr_max_frame") holds `mf`; fails closed when the
/// label or its quad is missing (the runtime would otherwise size the guard margin for a zero-byte frame).
// local
fn xa_acr_c_patch_max_frame(xs: Val, mf: Val, acc: Val) -> Val {
    if xs.is_none() {
        panic!("{}", "acr-compile: acr_max_frame missing from the ACR runtime .data");
    } else if (pairp(head(xs)) && (head(head(xs)) == 0) && (nth(1, head(xs)) == "acr_max_frame")) {
        if (pairp(tail(xs)) && pairp(head(tail(xs))) && (head(head(tail(xs))) == 46)) {
            xa_append_fast(reverse(acc), cons(head(xs), cons(vec![46, mf], tail(tail(xs)))))
        } else {
            panic!("{}", "acr-compile: acr_max_frame is not followed by a quad");
        }
    } else {
        xa_acr_c_patch_max_frame(tail(xs), mf, cons(head(xs), acc))
    }
}

/// Return the 13-byte x86-64 prefetch sequence warming incoming stack frame and TC lines behind wrgsbase:
/// prefetcht0 (%rsi) [0F 18 0E], prefetcht0 (%rdx) [0F 18 0A], prefetcht0 0x1e000(%rdx) [0F 18 8A 00 E0 01 00].
// local
fn xa_acr_c_switch_prefetch_bytes() -> Val {
    bytes_concat(
        vec![
            bytes_byte(15),
            bytes_byte(24),
            bytes_byte(14),
            bytes_byte(15),
            bytes_byte(24),
            bytes_byte(10),
            bytes_byte(15),
            bytes_byte(24),
            bytes_byte(138),
            bytes_u32(122880)
        ]
    )
}

/// Inject prefetcht0 hints right before the first (push 5) inside rt_acr_ctx_switch (post-validation, pre-wrgsbase).
/// Matches both numeric (xa-op-id) and string opcodes; fails closed if rt_acr_ctx_switch or its prologue push is missing.
// local
fn xa_acr_c_patch_switch_loop(xs: Val, in_sw: Val, done: Val, acc: Val) -> Val {
    if xs.is_none() {
        if al_truthy(&(done)) {
            reverse(acc)
        } else {
            panic!("{}", "acr-compile: rt_acr_ctx_switch prologue missing for prefetch injection");
        }
    } else if ((!al_truthy(&(done))) &&
        ((head(xs) == vec![xa_op_id("label"), "rt_acr_ctx_switch"]) ||
            (head(xs) == vec!["label", "rt_acr_ctx_switch"]))) {
        xa_acr_c_patch_switch_loop(tail(xs), true, None, cons(head(xs), acc))
    } else if (al_truthy(&(in_sw)) &&
        (!al_truthy(&(done))) &&
        ((head(xs) == vec![xa_op_id("push"), 5]) || (head(xs) == vec!["push", 5]))) {
        xa_acr_c_patch_switch_loop(tail(xs), None, true, cons(head(xs), cons(vec![xa_op_id("ascii"), xa_acr_c_switch_prefetch_bytes()], acc)))
    } else {
        xa_acr_c_patch_switch_loop(tail(xs), in_sw, done, cons(head(xs), acc))
    }
}

/// Apply the x86-64 rt_acr_ctx_switch prefetch transform to an ACR handwritten ASM IR list.
// local
fn xa_acr_c_patch_switch_ir(asm_ir: Val) -> Val {
    xa_acr_c_patch_switch_loop(asm_ir, None, None, None)
}

/// Build an Alien-S statement storing worker w's approximate stealable Split Chase-Lev deque length into out-sym
/// (max(0, load-acq(stc+128000 [CL_SPLIT]) - load-acq(stc+127936 [CL_TOP])); 0 when stc is null).
pub fn xa_acr_cl_len_set_form(w_sym: Val, out_sym: Val) -> Val {
    vec![sym("let"), vec![vec![sym("cl_ls"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), w_sym], 48]]], vec![sym("if"), vec![sym("=="), sym("cl_ls"), 0], vec![sym("set!"), out_sym, 0], vec![sym("let"), vec![vec![sym("cl_ld"), sym("i64"), vec![sym("-"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cl_ls"), 128000]], 0], vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cl_ls"), 127936]], 0]]]], vec![sym("set!"), out_sym, vec![sym("if"), vec![sym(">"), sym("cl_ld"), 0], sym("cl_ld"), 0]]]]]
}

/// Build an Alien-S statement storing worker w's exact owner-side Split Chase-Lev depth (bottom - top) into out-sym.
/// Owner-only: reads CL_BOT (+128064) and refreshes CL_CTOP (+128072) only when non-empty.
pub fn xa_acr_cl_owner_depth_form(w_sym: Val, out_sym: Val) -> Val {
    vec![sym("let*"), vec![vec![sym("cl_ds"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), w_sym], 48]], vec![sym("cl_db"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cl_ds"), 128064]], 0]], vec![sym("cl_dc"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cl_ds"), 128072]], 0]]], vec![sym("if"), vec![sym("<="), sym("cl_db"), sym("cl_dc")], vec![sym("set!"), out_sym, 0], vec![sym("let"), vec![vec![sym("cl_dt"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cl_ds"), 127936]], 0]]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cl_ds"), 128072]], 0, sym("cl_dt")], vec![sym("set!"), out_sym, vec![sym("if"), vec![sym(">"), sym("cl_db"), sym("cl_dt")], vec![sym("-"), sym("cl_db"), sym("cl_dt")], 0]]]]]
}

/// Build an Alien-S form setting empty-sym to 1 iff owner worker w's Split Chase-Lev deque is empty.
/// Uses owner-private CL_BOT (+128064) and CL_CTOP (+128072) for a zero-atomic fast check.
pub fn xa_acr_cl_owner_empty_form(w_sym: Val, empty_sym: Val) -> Val {
    vec![sym("let*"), vec![vec![sym("cl_es"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), w_sym], 48]], vec![sym("cl_eb"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cl_es"), 128064]], 0]], vec![sym("cl_ec"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cl_es"), 128072]], 0]]], vec![sym("if"), vec![sym("<="), sym("cl_eb"), sym("cl_ec")], vec![sym("set!"), empty_sym, 1], vec![sym("if"), vec![sym(">"), sym("cl_eb"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cl_es"), 128000]], 0]], vec![sym("set!"), empty_sym, 0], vec![sym("let"), vec![vec![sym("cl_et"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cl_es"), 127936]], 0]]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cl_es"), 128072]], 0, sym("cl_et")], vec![sym("set!"), empty_sym, vec![sym("if"), vec![sym("<="), sym("cl_eb"), sym("cl_et")], 1, 0]]]]]]
}

/// Build an Alien-S owner push into worker w's 256-slot Split Chase-Lev deque (sched TC +127936 CL_TOP, +128000
/// CL_SPLIT, +128064 CL_BOT, +128072 CL_CTOP, +128128 CL_BUF[256]). When pub-all-p is set or any peer worker is
/// idle (acr_idle_sleepers/acr_idle_nappers != 0), publishes CL_SPLIT = CL_BOT immediately via store-rel; otherwise
/// keeps up to 8 items private for zero-fence pops. Spills to locked FIFO rt_acr_runq_push_locked when full (256).
pub fn xa_acr_cl_push_ex_form(w_sym: Val, act_sym: Val, held_lock_p: Val, pub_all_p: Val) -> Val {
    vec![sym("let*"), vec![vec![sym("cl_ps"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), w_sym], 48]], vec![sym("cl_pb"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cl_ps"), 128064]], 0]], vec![sym("cl_pt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cl_ps"), 128072]], 0]]], vec![sym("if"), vec![sym(">="), vec![sym("-"), sym("cl_pb"), sym("cl_pt")], 256], vec![sym("progn"), vec![sym("set!"), sym("cl_pt"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cl_ps"), 127936]], 0]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cl_ps"), 128072]], 0, sym("cl_pt")]]], vec![sym("if"), vec![sym("<"), vec![sym("-"), sym("cl_pb"), sym("cl_pt")], 256], vec![sym("let"), vec![vec![sym("cl_nb"), sym("i64"), vec![sym("+"), sym("cl_pb"), 1]], vec![sym("cl_sp"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cl_ps"), 128000]], 0]]], vec![sym("storex"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cl_ps"), 128128]], vec![sym("and"), sym("cl_pb"), 255], 8, 0, act_sym], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cl_ps"), 128064]], 0, sym("cl_nb")], if al_truthy(&(pub_all_p)) {
        vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cl_ps"), 128000]], 0, sym("cl_nb")]
    } else {
        vec![sym("if"), vec![sym("or"), vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_idle_sleepers"]], 0], 0], vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_idle_nappers"]], 0], 0]], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cl_ps"), 128000]], 0, sym("cl_nb")], vec![sym("if"), vec![sym(">="), vec![sym("-"), sym("cl_nb"), sym("cl_sp")], 16], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cl_ps"), 128000]], 0, vec![sym("-"), sym("cl_nb"), 8]]]]
    }], if al_truthy(&(held_lock_p)) {
        vec![sym("call-void"), "rt_acr_runq_push_locked", w_sym, act_sym]
    } else {
        vec![sym("progn"), vec![sym("if"), vec![sym("!="), vec![sym("xchg"), sym("i64"), vec![sym("i64->ptr"), w_sym], 0, 1], 0], vec![sym("call-void"), "rt_spin_lock", w_sym]], vec![sym("call-void"), "rt_acr_runq_push_locked", w_sym, act_sym], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), w_sym], 0, 0]]
    }]]
}

/// Build an Alien-S owner push into worker w's Split Chase-Lev deque (publishes immediately when any peer is idle).
pub fn xa_acr_cl_push_form(w_sym: Val, act_sym: Val, held_lock_p: Val) -> Val {
    xa_acr_cl_push_ex_form(w_sym, act_sym, held_lock_p, None)
}

/// Build an Alien-S owner push that unconditionally publishes CL_SPLIT = CL_BOT (delivery wakes & stolen remainders).
pub fn xa_acr_cl_push_pub_form(w_sym: Val, act_sym: Val, held_lock_p: Val) -> Val {
    xa_acr_cl_push_ex_form(w_sym, act_sym, held_lock_p, true)
}

/// Build an Alien-S Split Chase-Lev owner LIFO pop into out-sym (0 if empty).
/// Private fast path (CL_BOT > CL_SPLIT): zero fence, zero lock, zero CAS (~2 ns), publishing any remaining private
/// items immediately if an idle peer appeared. Split boundary (CL_BOT == CL_SPLIT): reclaims at most 1 item while
/// any peer is idle (leaving the rest public for thieves), or up to 8 items when all workers are busy.
pub fn xa_acr_cl_pop_bottom_form(w_sym: Val, out_sym: Val) -> Val {
    vec![sym("let*"), vec![vec![sym("cl_bs"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), w_sym], 48]], vec![sym("cl_b0"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cl_bs"), 128064]], 0]], vec![sym("cl_s0"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cl_bs"), 128000]], 0]]], vec![sym("if"), vec![sym(">"), sym("cl_b0"), sym("cl_s0")], vec![sym("let"), vec![vec![sym("cl_b"), sym("i64"), vec![sym("-"), sym("cl_b0"), 1]]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cl_bs"), 128064]], 0, sym("cl_b")], vec![sym("set!"), out_sym, vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cl_bs"), 128128]], vec![sym("and"), sym("cl_b"), 255], 8, 0]], vec![sym("if"), vec![sym("and"), vec![sym(">"), sym("cl_b"), sym("cl_s0")], vec![sym("or"), vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_idle_sleepers"]], 0], 0], vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_idle_nappers"]], 0], 0]]], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cl_bs"), 128000]], 0, sym("cl_b")]]], vec![sym("if"), vec![sym(">"), sym("cl_s0"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cl_bs"), 128072]], 0]], vec![sym("let*"), vec![vec![sym("cl_av"), sym("i64"), vec![sym("-"), sym("cl_s0"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cl_bs"), 128072]], 0]]], vec![sym("cl_idle"), sym("i64"), vec![sym("if"), vec![sym("or"), vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_idle_sleepers"]], 0], 0], vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_idle_nappers"]], 0], 0]], 1, 0]], vec![sym("cl_tk0"), sym("i64"), vec![sym("shr"), vec![sym("+"), sym("cl_av"), 1], 1]], vec![sym("cl_tk"), sym("i64"), vec![sym("if"), vec![sym("!="), sym("cl_idle"), 0], 1, vec![sym("if"), vec![sym("<"), sym("cl_tk0"), 1], 1, vec![sym("if"), vec![sym(">"), sym("cl_tk0"), 8], 8, sym("cl_tk0")]]]], vec![sym("cl_ns"), sym("i64"), vec![sym("-"), sym("cl_s0"), sym("cl_tk")]]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cl_bs"), 128000]], 0, sym("cl_ns")], vec![sym("fence")], vec![sym("let"), vec![vec![sym("cl_t"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cl_bs"), 127936]], 0]]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cl_bs"), 128072]], 0, sym("cl_t")], vec![sym("if"), vec![sym("<"), sym("cl_t"), sym("cl_ns")], vec![sym("let"), vec![vec![sym("cl_p"), sym("i64"), vec![sym("-"), sym("cl_s0"), 1]]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cl_bs"), 128064]], 0, sym("cl_p")], vec![sym("set!"), out_sym, vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cl_bs"), 128128]], vec![sym("and"), sym("cl_p"), 255], 8, 0]]], vec![sym("if"), vec![sym("<"), sym("cl_t"), vec![sym("-"), sym("cl_s0"), 1]], vec![sym("let"), vec![vec![sym("cl_p"), sym("i64"), vec![sym("-"), sym("cl_s0"), 1]]], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cl_bs"), 128000]], 0, vec![sym("+"), sym("cl_t"), 1]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cl_bs"), 128064]], 0, sym("cl_p")], vec![sym("set!"), out_sym, vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cl_bs"), 128128]], vec![sym("and"), sym("cl_p"), 255], 8, 0]]], vec![sym("if"), vec![sym("=="), sym("cl_t"), vec![sym("-"), sym("cl_s0"), 1]], vec![sym("let"), vec![vec![sym("cl_a"), sym("i64"), vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cl_bs"), 128128]], vec![sym("and"), sym("cl_t"), 255], 8, 0]]], vec![sym("let-mv"), vec![vec![sym("_cl_o"), sym("i64")], vec![sym("cl_ok"), sym("b1")]], vec![sym("cas"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cl_bs"), 127936]], 0, sym("cl_t"), vec![sym("+"), sym("cl_t"), 1]], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cl_bs"), 128000]], 0, vec![sym("+"), sym("cl_t"), 1]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cl_bs"), 128064]], 0, vec![sym("+"), sym("cl_t"), 1]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cl_bs"), 128072]], 0, vec![sym("+"), sym("cl_t"), 1]], vec![sym("if"), sym("cl_ok"), vec![sym("progn"), vec![sym("if"), vec![sym("and"), vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), w_sym], 152], 0], vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cl_bs"), 130304]], 0], 0]], vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), w_sym], 160, 1]], vec![sym("set!"), out_sym, sym("cl_a")]]]]], vec![sym("progn"), vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cl_bs"), 128000]], 0, sym("cl_t")], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cl_bs"), 128064]], 0, sym("cl_t")]]]]]]]]]]
}

/// Build an Alien-S Split Chase-Lev owner FIFO pop from CL_TOP into out-sym (0 if empty).
/// Publishes any private items when public is empty so FIFO fairness never stalls behind private slots.
pub fn xa_acr_cl_pop_top_form(w_sym: Val, out_sym: Val) -> Val {
    vec![sym("let*"), vec![vec![sym("cl_ts"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), w_sym], 48]], vec![sym("cl_tb"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cl_ts"), 128064]], 0]]], vec![sym("if"), vec![sym(">"), sym("cl_tb"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cl_ts"), 128072]], 0]], vec![sym("let"), vec![vec![sym("cl_sp"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cl_ts"), 128000]], 0]]], vec![sym("if"), vec![sym("and"), vec![sym("<"), sym("cl_sp"), sym("cl_tb")], vec![sym("<="), sym("cl_sp"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cl_ts"), 127936]], 0]]], vec![sym("progn"), vec![sym("set!"), sym("cl_sp"), sym("cl_tb")], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cl_ts"), 128000]], 0, sym("cl_sp")]]], vec![sym("while"), vec![sym("=="), 1, 1], vec![sym("let"), vec![vec![sym("cl_tt"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cl_ts"), 127936]], 0]]], vec![sym("if"), vec![sym(">="), sym("cl_tt"), sym("cl_sp")], vec![sym("progn"), vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cl_ts"), 128072]], 0, sym("cl_tt")], vec![sym("if"), vec![sym("<"), sym("cl_sp"), sym("cl_tb")], vec![sym("progn"), vec![sym("set!"), sym("cl_sp"), sym("cl_tb")], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cl_ts"), 128000]], 0, sym("cl_sp")], vec![sym("continue")]]], vec![sym("break")]]], vec![sym("let"), vec![vec![sym("cl_ta"), sym("i64"), vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cl_ts"), 128128]], vec![sym("and"), sym("cl_tt"), 255], 8, 0]]], vec![sym("let-mv"), vec![vec![sym("_cl_to"), sym("i64")], vec![sym("cl_tok"), sym("b1")]], vec![sym("cas"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cl_ts"), 127936]], 0, sym("cl_tt"), vec![sym("+"), sym("cl_tt"), 1]], vec![sym("if"), sym("cl_tok"), vec![sym("progn"), vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cl_ts"), 128072]], 0, vec![sym("+"), sym("cl_tt"), 1]], vec![sym("if"), vec![sym("and"), vec![sym("=="), vec![sym("+"), sym("cl_tt"), 1], sym("cl_tb")], vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), w_sym], 152], 0], vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cl_ts"), 130304]], 0], 0]], vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), w_sym], 160, 1]], vec![sym("set!"), out_sym, sym("cl_ta")], vec![sym("break")]]]]]]]]]]
}

/// Build an Alien-S form flushing worker w's batched load delta (tc+127576) and Chase-Lev stolen-out count
/// (tc+127944) into w+56 while holding w.lock.
pub fn xa_acr_cl_flush_load_locked_form(w_sym: Val, tc_sym: Val) -> Val {
    vec![sym("let"), vec![vec![sym("cl_ld"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), tc_sym, 127576]], 0]], vec![sym("cl_so"), sym("i64"), vec![sym("if"), vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), tc_sym, 127944]], 0], 0], vec![sym("xchg"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), tc_sym, 127944]], 0, 0], 0]]], vec![sym("if"), vec![sym("or"), vec![sym("!="), sym("cl_ld"), 0], vec![sym("!="), sym("cl_so"), 0]], vec![sym("progn"), vec![sym("if"), vec![sym("!="), sym("cl_ld"), 0], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), tc_sym, 127576]], 0, 0]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), w_sym], 56, vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), w_sym], 56], vec![sym("-"), sym("cl_ld"), sym("cl_so")]]]]]]
}

/// Build an Alien-S form (caller holds w.lock and MUST release w.lock via this form!) that pops 1 FIFO actor
/// when servicing an I/O-woken batch (streak > 0 or cl_hd+128 != 0, keeping subsequent I/O actors in w+8 for
/// 1-atomic strict-FIFO park_wait_io handoffs), else detaches w+8 in O(1) when w+152 <= available Split Chase-Lev
/// room (~5 ns locked, zero actor cache misses inside w.lock) or unlinks a bounded 16-actor prefix otherwise.
pub fn xa_acr_cl_drain_ovf_unlock_form(w_sym: Val, tc_sym: Val, act_sym: Val) -> Val {
    vec![sym("let"), vec![vec![sym("cl_hd"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), w_sym], 8]], vec![sym("cl_ovf"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), w_sym], 152]], vec![sym("cl_b"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), tc_sym, 128064]], 0]], vec![sym("cl_t"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), tc_sym, 127936]], 0]], vec![sym("cl_batch"), sym("i64"), 0]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), tc_sym, 128072]], 0, sym("cl_t")], vec![sym("if"), vec![sym("!="), sym("cl_hd"), 0], vec![sym("if"), vec![sym("or"), vec![sym(">"), sym("streak"), 0], vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cl_hd")], 128], 0]], vec![sym("let"), vec![vec![sym("cl_nx0"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cl_hd")], 56]]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cl_hd")], 56, 0], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), w_sym], 8, sym("cl_nx0")], vec![sym("if"), vec![sym("=="), sym("cl_nx0"), 0], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), w_sym], 16, 0]], vec![sym("call-void"), "rt_acr_runq_dec_locked", w_sym, 1], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), w_sym], 0, 0], vec![sym("set!"), act_sym, sym("cl_hd")], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cl_hd")], 16, 1]], vec![sym("let"), vec![vec![sym("cl_room"), sym("i64"), vec![sym("-"), 256, vec![sym("-"), sym("cl_b"), sym("cl_t")]]]], vec![sym("if"), vec![sym("and"), vec![sym(">"), sym("cl_ovf"), 0], vec![sym("<="), sym("cl_ovf"), sym("cl_room")]], vec![sym("progn"), vec![sym("set!"), sym("cl_batch"), sym("cl_hd")], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), w_sym], 8, 0], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), w_sym], 16, 0], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), w_sym], 152, 0], vec![sym("if"), vec![sym("and"), vec![sym("=="), sym("cl_ovf"), 1], vec![sym("<="), sym("cl_b"), sym("cl_t")], vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), tc_sym, 130304]], 0], 0]], vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), w_sym], 160, 1]], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), w_sym], 0, 0]], vec![sym("let"), vec![vec![sym("cl_lim"), sym("i64"), vec![sym("if"), vec![sym(">"), sym("cl_room"), 16], 16, sym("cl_room")]], vec![sym("cl_cur"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cl_hd")], 56]], vec![sym("cl_dr"), sym("i64"), 0]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cl_hd")], 56, 0], vec![sym("set!"), act_sym, sym("cl_hd")], vec![sym("while"), vec![sym("and"), vec![sym("!="), sym("cl_cur"), 0], vec![sym("<"), sym("cl_dr"), sym("cl_lim")]], vec![sym("let"), vec![vec![sym("cl_nx"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cl_cur")], 56]]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cl_cur")], 56, 0], vec![sym("storex"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), tc_sym, 128128]], vec![sym("and"), vec![sym("+"), sym("cl_b"), sym("cl_dr")], 255], 8, 0, sym("cl_cur")], vec![sym("set!"), sym("cl_dr"), vec![sym("+"), sym("cl_dr"), 1]], vec![sym("set!"), sym("cl_cur"), sym("cl_nx")]]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), w_sym], 8, sym("cl_cur")], vec![sym("if"), vec![sym("=="), sym("cl_cur"), 0], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), w_sym], 16, 0]], vec![sym("let"), vec![vec![sym("cl_rem"), sym("i64"), vec![sym("-"), sym("cl_ovf"), vec![sym("+"), sym("cl_dr"), 1]]]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), w_sym], 152, vec![sym("if"), vec![sym(">"), sym("cl_rem"), 0], sym("cl_rem"), 0]]], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), w_sym], 0, 0], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cl_hd")], 16, 1], vec![sym("if"), vec![sym(">"), sym("cl_dr"), 0], vec![sym("let"), vec![vec![sym("cl_nb"), sym("i64"), vec![sym("+"), sym("cl_b"), sym("cl_dr")]]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), tc_sym, 128064]], 0, sym("cl_nb")], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), tc_sym, 128000]], 0, sym("cl_nb")], vec![sym("fence")], vec![sym("if"), vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_idle_sleepers"]], 0], 0], vec![sym("call-void"), "rt_acr_wake_sleeping_peer", w_sym]]]]]]]], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), w_sym], 0, 0]], vec![sym("if"), vec![sym("!="), sym("cl_batch"), 0], vec![sym("let"), vec![vec![sym("cl_cur2"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cl_batch")], 56]], vec![sym("cl_dr2"), sym("i64"), 0]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cl_batch")], 56, 0], vec![sym("set!"), act_sym, sym("cl_batch")], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cl_batch")], 16, 1], vec![sym("while"), vec![sym("!="), sym("cl_cur2"), 0], vec![sym("let"), vec![vec![sym("cl_nx2"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cl_cur2")], 56]]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cl_cur2")], 56, 0], vec![sym("storex"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), tc_sym, 128128]], vec![sym("and"), vec![sym("+"), sym("cl_b"), sym("cl_dr2")], 255], 8, 0, sym("cl_cur2")], vec![sym("set!"), sym("cl_dr2"), vec![sym("+"), sym("cl_dr2"), 1]], vec![sym("set!"), sym("cl_cur2"), sym("cl_nx2")]]], vec![sym("if"), vec![sym(">"), sym("cl_dr2"), 0], vec![sym("let"), vec![vec![sym("cl_nb2"), sym("i64"), vec![sym("+"), sym("cl_b"), sym("cl_dr2")]]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), tc_sym, 128064]], 0, sym("cl_nb2")], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), tc_sym, 128000]], 0, sym("cl_nb2")], vec![sym("fence")], vec![sym("if"), vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_idle_sleepers"]], 0], 0], vec![sym("call-void"), "rt_acr_wake_sleeping_peer", w_sym]]]]]]]
}

/// Build an Alien-S lock-free Split Chase-Lev steal loop from victim's public [CL_TOP .. CL_SPLIT) into thief w
/// (zero victim.lock, zero w.lock). Steals up to clamp(v_cl / 2, 1, 16) actors via single-element cas(CL_TOP, t, t+1).
pub fn xa_acr_cl_steal_victim_form(w_sym: Val, wid_sym: Val, victim_sym: Val, v_stc_sym: Val, v_cl_sym: Val, snap_sym: Val) -> Val {
    vec![sym("let*"), vec![vec![sym("cl_want"), sym("i64"), vec![sym("shr"), v_cl_sym, 1]], vec![sym("cl_lim"), sym("i64"), vec![sym("if"), vec![sym("<"), sym("cl_want"), 1], 1, vec![sym("if"), vec![sym(">"), sym("cl_want"), 16], 16, sym("cl_want")]]], vec![sym("cl_got"), sym("i64"), 0], vec![sym("cl_fail"), sym("i64"), 0], vec![sym("cl_first"), sym("i64"), 0]], vec![sym("while"), vec![sym("and"), vec![sym("<"), sym("cl_got"), sym("cl_lim")], vec![sym("<"), sym("cl_fail"), 3]], vec![sym("let"), vec![vec![sym("cl_st"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), v_stc_sym, 127936]], 0]]], vec![sym("fence")], vec![sym("let"), vec![vec![sym("cl_ss"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), v_stc_sym, 128000]], 0]]], vec![sym("if"), vec![sym(">="), sym("cl_st"), sym("cl_ss")], vec![sym("break")]], vec![sym("let"), vec![vec![sym("cl_sa"), sym("i64"), vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), v_stc_sym, 128128]], vec![sym("and"), sym("cl_st"), 255], 8, 0]]], vec![sym("let-mv"), vec![vec![sym("_cl_so"), sym("i64")], vec![sym("cl_sok"), sym("b1")]], vec![sym("cas"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), v_stc_sym, 127936]], 0, sym("cl_st"), vec![sym("+"), sym("cl_st"), 1]], vec![sym("if"), sym("cl_sok"), vec![sym("progn"), vec![sym("set!"), sym("cl_fail"), 0], vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), v_stc_sym, 127944]], 0, 1], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("cl_sa")], 8, wid_sym], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cl_sa")], 56, 0], vec![sym("if"), vec![sym("=="), sym("cl_first"), 0], vec![sym("progn"), vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cl_sa")], 16, 1], vec![sym("set!"), sym("cl_first"), sym("cl_sa")]], vec![sym("progn"), vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cl_sa")], 16, 0], xa_acr_cl_push_pub_form(w_sym, sym("cl_sa"), None)]], vec![sym("set!"), sym("cl_got"), vec![sym("+"), sym("cl_got"), 1]]], vec![sym("set!"), sym("cl_fail"), vec![sym("+"), sym("cl_fail"), 1]]]]]]]], vec![sym("if"), vec![sym("!="), sym("cl_first"), 0], vec![sym("progn"), vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), snap_sym], 8, 0], vec![sym("let"), vec![vec![sym("cl_ldp"), sym("i64"), vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), w_sym], 48], 127576]]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cl_ldp")], 0, vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cl_ldp")], 0], sym("cl_got")]]], vec![sym("if"), vec![sym(">"), sym("cl_got"), 1], vec![sym("call-void"), "rt_acr_wake_sleeping_peer", w_sym], vec![sym("if"), vec![sym("and"), vec![sym(">"), v_cl_sym, sym("cl_got")], vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_idle_sleepers"]], 0], 0]], vec![sym("call-void"), "rt_acr_signal_sleeping_peer", w_sym]]], vec![sym("ret"), sym("cl_first")]]]]
}

/// Build the direct act -> next switch body inside rt_acr_park_wait_io (caller holds w.lock and verified
/// next != 0, next != act, next+24 != 0, next+32 != 0, act+216 == 0). Releases w.lock on resume via w+96 = w - 64.
pub fn xa_acr_cl_park_io_switch_form() -> Val {
    vec![
        sym("let"),
        vec![vec![sym("ntc"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("next")], 32]]],
        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 16, 5],
        vec![
            sym("store"),
            sym("i64"),
            vec![sym("i64->ptr"), sym("act")],
            120,
            vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 120], 1]
        ],
        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 128, 0],
        vec![
            sym("store"),
            sym("i64"),
            vec![sym("i64->ptr"), vec![sym("+"), sym("ntc"), 122896]],
            0,
            sym("w")
        ],
        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("next")], 16, 1],
        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("ntc"), 122912]], 0, 0],
        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("ntc"), 122928]], 0, 0],
        vec![
            sym("store"),
            sym("i64"),
            vec![sym("i64->ptr"), vec![sym("+"), sym("ntc"), 122880]],
            0,
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("next")], 192], 2],
                0,
                vec![
                    sym("load-acq"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_slice_budget"]],
                    0
                ]
            ]
        ],
        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 88, sym("next")],
        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 96, vec![sym("-"), sym("w"), 64]],
        vec![
            sym("store-rel"),
            sym("i64"),
            vec![sym("i64->ptr"), sym("w")],
            120,
            vec![sym("+"), sym("streak"), 1]
        ],
        vec![sym("set!"), sym("handed"), 1],
        vec![
            sym("call-void"),
            "rt_acr_ctx_switch",
            vec![sym("+"), sym("act"), 24],
            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("next")], 24],
            sym("ntc")
        ],
        vec![
            sym("let"),
            vec![
                vec![
                    sym("w2"),
                    sym("i64"),
                    vec![
                        sym("load"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 122896]],
                        0
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("!="), sym("w2"), 0],
                vec![
                    sym("let"),
                    vec![vec![sym("prev"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w2")], 96]]],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("prev"), 0],
                        vec![
                            sym("progn"),
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w2")], 96, 0],
                            vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("prev")], 64, 0]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Build the direct actor -> actor I/O handoff + empty-queue inline non-blocking epoll shard poll for rt_acr_park_wait_io.
/// Allows up to 63 consecutive direct handoffs when the worker has no active actor timers (15 when timers exist).
/// When local queues (w+8, w+80, Split Chase-Lev) are all empty, polls the own shard with take_first=1 so the first
/// woken actor switches directly without a push/pop round-trip on w+8 or a peer-wake fence on single-event batches.
pub fn xa_acr_cl_park_io_handoff_form() -> Val {
    vec![sym("let*"), vec![vec![sym("stc"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 48]], vec![sym("th0"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 24]], vec![sym("slim"), sym("i64"), vec![sym("if"), vec![sym("or"), vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 126472]], 0], 0], vec![sym("and"), vec![sym("!="), sym("th0"), 0], vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("th0")], 0], 0]]], 15, vec![sym("if"), vec![sym("and"), vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 80], 0], vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 130304]], 0], 0]], 127, 63]]]], vec![sym("if"), vec![sym("and"), vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 184], 0], vec![sym("<"), sym("streak"), sym("slim")], vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 144], 0]], vec![sym("progn"), vec![sym("impl"), vec![sym("acr-no-reactor"), vec![sym("progn")]], vec![sym("portable"), vec![sym("if"), vec![sym("and"), vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 8], 0], vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 80], 0], vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 130304]], 0], 0], vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 192], 0], vec![sym("<="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 128064]], 0], vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 128072]], 0]], vec![sym("!="), vec![sym("call"), "rt_acr_reactor_shard_has_waiters", sym("w")], 0]], vec![sym("progn"), vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("oa_p")], 0, 0], vec![sym("call-void"), "rt_acr_reactor_poll_shard", sym("w"), 0, 0, 1, sym("oa_p")], vec![sym("let"), vec![vec![sym("next"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("oa_p")], 0]]], vec![sym("if"), vec![sym("!="), sym("next"), 0], vec![sym("if"), vec![sym("and"), vec![sym("!="), sym("next"), sym("act")], vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 216], 0], vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("next")], 24], 0], vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("next")], 32], 0]], vec![sym("progn"), vec![sym("if"), vec![sym("!="), vec![sym("xchg"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 0, 1], 0], vec![sym("call-void"), "rt_spin_lock", sym("w")]], vec![sym("if"), vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 216], 0], vec![sym("progn"), vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("next")], 16, 0], vec![sym("call-void"), "rt_acr_runq_push_locked", sym("w"), sym("next")], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 0, 0], vec![sym("continue")]]], xa_acr_cl_park_io_switch_form()], vec![sym("progn"), vec![sym("if"), vec![sym("!="), vec![sym("xchg"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 0, 1], 0], vec![sym("call-void"), "rt_spin_lock", sym("w")]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("next")], 16, 0], vec![sym("call-void"), "rt_acr_runq_push_locked", sym("w"), sym("next")], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 0, 0], vec![sym("if"), vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 216], 0], vec![sym("continue")]]]], vec![sym("progn"), vec![sym("if"), vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 216], 0], vec![sym("continue")]], vec![sym("if"), vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 8], 0], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 128080]], 0, 1]]]]]]]]], vec![sym("if"), vec![sym("and"), vec![sym("=="), sym("handed"), 0], vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 8], 0]], vec![sym("progn"), vec![sym("if"), vec![sym("!="), vec![sym("xchg"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 0, 1], 0], vec![sym("call-void"), "rt_spin_lock", sym("w")]], vec![sym("if"), vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 216], 0], vec![sym("progn"), vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 0, 0], vec![sym("continue")]]], vec![sym("let"), vec![vec![sym("next"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 8]]], vec![sym("if"), vec![sym("and"), vec![sym("!="), sym("next"), 0], vec![sym("!="), sym("next"), sym("act")], vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("next")], 24], 0], vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("next")], 32], 0]], vec![sym("let"), vec![vec![sym("nxt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("next")], 56]], vec![sym("ql_d"), sym("i64"), vec![sym("-"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 152], 1]]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("next")], 56, 0], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 8, sym("nxt")], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 152, sym("ql_d")], vec![sym("if"), vec![sym("=="), sym("ql_d"), 0], vec![sym("if"), vec![sym("and"), vec![sym("<="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 128064]], 0], vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 127936]], 0]], vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 130304]], 0], 0]], vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 160, 1]]], vec![sym("if"), vec![sym("=="), sym("nxt"), 0], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 16, 0]], xa_acr_cl_park_io_switch_form()], vec![sym("call-void"), "rt_spin_unlock", sym("w")]]]]], vec![sym("if"), vec![sym("and"), vec![sym("=="), sym("handed"), 0], vec![sym(">"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 128064]], 0], vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 128072]], 0]]], vec![sym("let"), vec![vec![sym("next"), sym("i64"), 0]], xa_acr_cl_pop_top_form(sym("w"), sym("next")), vec![sym("if"), vec![sym("!="), sym("next"), 0], vec![sym("if"), vec![sym("and"), vec![sym("!="), sym("next"), sym("act")], vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("next")], 24], 0], vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("next")], 32], 0]], vec![sym("progn"), vec![sym("if"), vec![sym("!="), vec![sym("xchg"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 0, 1], 0], vec![sym("call-void"), "rt_spin_lock", sym("w")]], vec![sym("if"), vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 216], 0], vec![sym("progn"), xa_acr_cl_push_form(sym("w"), sym("next"), true), vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 0, 0], vec![sym("continue")]]], xa_acr_cl_park_io_switch_form()], xa_acr_cl_push_form(sym("w"), sym("next"), None)]]]]]]]
}

/// Construct the combined ACR runtime + dirty I/O + epoll reactor + par manifest for x86-64 compilation.
// local
fn xa_acr_c_full_manifest() -> Val {
    xa_acr_c_full_manifest_r15(None)
}

/// Build the x86-64 ACR manifest; r15-p selects the tc-r15 (x86-64 Android) context switch and poll, which never
/// touch %gs, FSGSBASE or arch_prctl, in place of the GS-based Linux ones, and the Android reactor stubs (io_uring and
/// epoll_pwait2 return -ENOSYS without a syscall).
// local
fn xa_acr_c_full_manifest_r15(r15_p: Val) -> Val {
    let all_forms = xa_append_fast(
        xa_acr_rt_forms(),
        xa_append_fast(
            xa_acr_dio_forms(),
            xa_append_fast(xa_acr_reactor_forms(), xa_append_fast(xa_acr_par_forms(), xa_acr_lib_forms()))
        )
    );
    let all_sigs = xa_append_fast(
        xa_acr_rt_expected_sigs(),
        xa_append_fast(
            xa_acr_dio_expected_sigs(),
            xa_append_fast(
                xa_acr_reactor_expected_sigs(),
                xa_append_fast(xa_acr_par_expected_sigs(), xa_acr_lib_expected_sigs())
            )
        )
    );
    let all_asm = xa_append_fast(
        xa_acr_c_patch_switch_ir((if al_truthy(&(r15_p)) { xa_acr_rt_asm_ir_r15() } else { xa_acr_rt_asm_ir() })),
        if al_truthy(&(r15_p)) {
            xa_acr_reactor_x64_asm_ir_android()
        } else {
            xa_acr_reactor_x64_asm_ir()
        }
    );
    let all_roots = xa_append_fast(xa_acr_rt_asm_roots(), xa_acr_reactor_asm_roots(true));
    let all_data = xa_append_fast(
        xa_acr_rt_data_ir(),
        xa_append_fast(
            xa_acr_dio_data_ir(),
            xa_append_fast(
                xa_acr_reactor_data_ir(),
                xa_append_fast(xa_acr_par_data_ir(), xa_acr_uring_data_ir())
            )
        )
    );
    let all_dlbls = xa_append_fast(
        xa_acr_rt_data_labels(),
        xa_append_fast(
            xa_acr_dio_data_labels(),
            xa_append_fast(
                xa_acr_reactor_data_labels(),
                xa_append_fast(xa_acr_par_data_labels(), xa_acr_uring_data_labels())
            )
        )
    );
    let all_relocs = xa_append_fast(
        xa_acr_rt_reloc_targets(),
        xa_append_fast(
            xa_acr_dio_reloc_targets(),
            xa_append_fast(xa_acr_reactor_reloc_targets(), xa_acr_par_reloc_targets())
        )
    );
    xa_acr_mk_manifest(
        "xa_acr_runtime_dio_reactor_par",
        all_forms,
        all_sigs,
        None,
        all_asm,
        all_roots,
        all_data,
        all_dlbls,
        all_relocs
    )
}

/// ACR front half honoring `--caps` (caps-str, "all" when unrestricted), `--check-contracts` and `-g` (dbg: the module's
/// `:dbg` value). Default options take `xa-acr-front` unchanged (byte-identical builds); otherwise the module is
/// prepared with the static capability check and contract flags, flagged `:dbg`, and runs the canonical front half.
// !caps: (!jit !io !try)
pub fn xa_acr_front_opts(forms: Val, o2_p: Val, preempt_p: Val, jit_msg: Val, caps_str: Val, contracts: Val, dbg: Val) -> Val {
    if ((caps_str == "all") && contracts.is_none() && dbg.is_none()) {
        xa_acr_front(forms, o2_p, preempt_p, jit_msg)
    } else {
        let cmod00 = xa_air_prep_cmod_opts(forms, caps_str, true, None, true, o2_p, contracts, None, true);
        let cmod01 = (if dbg.is_none() { cmod00 } else { xa_cmod_upd(cmod00, _dbg, dbg) });
        let cmod0 = (if al_truthy(&(preempt_p)) { xa_cmod_with_acr_preempt(cmod01) } else { cmod01 });
        let top_fn = xa_air_pick_top_fn(xa_cmod_xcmfuns(cmod0), 0);
        let n_f0 = al_wrap((xa_list_len(xa_cmod_xcmfunord(cmod0)) + xa_list_len(xa_cmod_xcmtops(cmod0))));
        let par_p = (
            xa_cmod_sandbox_p(cmod0).is_none() &&
            (
                xa_cmod_caps(cmod0).is_none() &&
                ((n_f0 >= 160) && xa_air_wproof_module_proposals_p(cmod0).is_none())
            )
        );
        let lw = xa_acr_c_front_lower(cmod0, top_fn, xa_air_build_fn_lbl_map(cmod0, top_fn), par_p);
        let cmod0b = nth(1, lw);
        let lmod = nth(3, lw);
        if al_truthy(&(xa_air_rt_mod_uses_jit_p(lmod))) {
            panic!("{}", jit_msg);
        } else {
            let pr = xa_acr_audit_and_rewrite_mod(lmod, cmod0b, xa_air_rt_collect_bclo_refs(lmod, cmod0b), preempt_p);
            vec![top_fn, nth(0, lw), cmod0b, nth(2, lw), nth(0, pr), nth(1, pr), nth(2, pr)]
        }
    }
}

/// Lowering step of the canonical ACR front half (`xa-acr-front`'s replay path): the 8-chunk parallel lowering for
/// parallel-size programs (par-p) or whole-module lowering plus AIR optimization; returns (fn-lbl-map cmod0b data-map
/// lmod).
// local
fn xa_acr_c_front_lower(cmod0: Val, top_fn: Val, fn_lbl_map0: Val, par_p: Val) -> Val {
    if al_truthy(&(par_p)) {
        let sr = xa_air_l_scan_cmod(cmod0, top_fn, None);
        if al_truthy(&(xa_air_err_p(sr))) {
            panic!("{}", tail(sr));
        } else {
            let defs = nth(1, tail(sr));
            let n_defs = xa_list_len(defs);
            let tasks = xa_air_split_chunks_loop(
                defs,
                0,
                8,
                al_div(n_defs, 8),
                al_mod(n_defs, 8),
                0,
                1000000,
                nth(0, tail(sr)),
                top_fn,
                xa_air_l_cmod_pure_clo_p(cmod0, true),
                None,
                None,
                None
            );
            let mpr = xa_air_merge_lower_chunks(pmap_vec(xa_air_m4b_par_vhl_chunk, tasks), 0, None, None);
            let lfuncs = head(mpr);
            let fn_lbl_map = xa_air_reg_lifted_lams_loop(lfuncs, fn_lbl_map0, 0);
            vec![
                fn_lbl_map,
                xa_air_emit_lam_clos(lfuncs, fn_lbl_map, top_fn, cmod0),
                xa_air_build_data_map_loop(tail(mpr), HashMap::new()),
                xa_air_mk_mod("module", tail(mpr), lfuncs, vec!["target-independent"])
            ]
        }
    } else {
        let lr = xa_air_l_lower_mod_cmod_opts(cmod0, top_fn, vec!["module", true, None]);
        let hmod = (if al_truthy(&(xa_air_err_p(lr))) { panic!("{}", tail(lr)) } else { tail(lr) });
        let lmod = xa_air_opt_compile_hmod(None, hmod);
        let lfuncs = xa_air_mod_funcs(lmod);
        let fn_lbl_map = xa_air_reg_lifted_lams_loop(lfuncs, fn_lbl_map0, 0);
        vec![
            fn_lbl_map,
            xa_air_emit_lam_clos(lfuncs, fn_lbl_map, top_fn, cmod0),
            xa_air_build_data_map_loop(xa_air_mod_data(hmod), HashMap::new()),
            lmod
        ]
    }
}

/// Route rt_gc_entry's call from stock rt_gc_run to ACR's pooled rt_acr_gc_run (fails closed if missing).
// local
fn xa_acr_c_gc_run_gate_x64(ir: Val, seen: Val, acc: Val) -> Val {
    if ir.is_none() {
        if al_truthy(&(seen)) {
            reverse(acc)
        } else {
            panic!("{}", "acr-compile: rt_gc_entry call to rt_gc_run missing");
        }
    } else if ((head(ir) == vec![9, "rt_gc_run"]) || (head(ir) == vec!["call", "rt_gc_run"])) {
        xa_acr_c_gc_run_gate_x64(tail(ir), true, cons(vec![head(head(ir)), "rt_acr_gc_run"], acc))
    } else {
        xa_acr_c_gc_run_gate_x64(tail(ir), seen, cons(head(ir), acc))
    }
}

/// Link the shaken stock runtime for an x86-64 ACR ELF, routing rt_gc_entry to ACR's pooled rt_acr_gc_run.
// local
fn xa_acr_c_stage2_rt(u_refs: Val, cmod0b: Val, bclo_refs0: Val) -> Val {
    let bclo_tbl = xa_air_rt_bclo_table();
    let index = xa_comp_tmpl_index(xa_air_m4b_tmpl_texts());
    let raw = xa_air_m4b_select_rt_raw_prep(u_refs, cmod0b, None, bclo_refs0, None, bclo_tbl, index, None, None);
    let rt_data = nth(0, raw);
    let rt_rforms = nth(1, raw);
    let rt_fn_lbl_map = nth(3, raw);
    let cli_main_p = xa_air_m4b_main_export_p(cmod0b);
    let tramp = xa_acr_c_gc_run_gate_x64(xa_air_m4b_trampoline_ir_opts(cli_main_p), None, None);
    let sst1a = xa_stream_add_ir(tramp, 4194304, xa_stream_new(xa_elf_code_off(), None));
    let stubs = xa_air_m4b_nonjit_stubs_ir(nth(4, raw));
    let sst1 = (if stubs.is_none() { sst1a } else { xa_stream_add_ir(stubs, 4194304, sst1a) });
    let rpr = xa_air_par_lower_compile_rt(
        rt_rforms,
        "x86-64",
        nth(2, raw),
        bclo_tbl,
        rt_data,
        rt_fn_lbl_map,
        None,
        cmod0b,
        sst1,
        index
    );
    let bclo_refs = xa_air_m4b_merge_bclos(
        bclo_refs0,
        xa_air_rt_bclo_refs_from_fn_lists(nth(2, rpr), rt_data, None, bclo_tbl)
    );
    vec![nth(0, rpr), nth(1, rpr), bclo_refs]
}

/// Compile user forms with the bundled ACR green-actor runtime into a packed static ELF64 binary.
/// Runs the shared ACR front half (stage 1, fail-closed JIT-host rejection, audit/rewrite + preemption poll pass),
/// live-lowers only the reachable routines of the validated ACR runtime manifest, tree-shakes stock runtime via
/// merged refs, verifies every user function post-RA CFG when preempt-p is truthy, and emits extended static .data.
/// caps-str/contracts/dbg are those of `xa-acr-front-opts`; a `:dbg` module returns the `xa-dwarf-finish-elf` capture.
// local
// !caps: (!jit !io !try)
fn xa_acr_compile_user_forms(forms: Val, o2_p: Val, preempt_p: Val, caps_str: Val, contracts: Val, dbg: Val) -> Val {
    let fr = xa_acr_front_opts(forms, o2_p, preempt_p, "acr-compile: JIT-host compilation is not supported by the ACR runtime", caps_str, contracts, dbg);
    let top_fn = nth(0, fr);
    let fn_lbl_map0 = nth(1, fr);
    let cmod0b = nth(2, fr);
    let data_map = nth(3, fr);
    let lmod1 = nth(4, fr);
    let bclo_refs1 = nth(5, fr);
    let fn_lbl_map = xa_acr_par_bclo_fn_lbls(xa_acr_reactor_bclo_fn_lbls(xa_acr_dio_bclo_fn_lbls(xa_acr_rt_bclo_fn_lbls(fn_lbl_map0))));
    let man = xa_acr_c_full_manifest();
    let manifest = xa_acr_prepare_manifest(man);
    let stock_raw = tail(manifest);
    let vr = head(manifest);
    if (!al_truthy(&(xa_acr_ok_p(vr)))) {
        panic!("{}", tail(vr));
    } else if (!xa_acr_man_bridge_map(man).is_none()) {
        panic!("{}", "acr-compile: unexpected bridge-map in bundled ACR runtime manifest");
    } else {
        let vv = tail(vr);
        let opt_data = nth(0, vv);
        let opt_rforms0 = nth(1, vv);
        let opt_sigs = nth(2, vv);
        let opt_lbls = nth(3, vv);
        let asm_norm = nth(4, vv);
        let data_norm0 = nth(5, vv);
        let user_lfuncs = xa_air_mod_funcs(lmod1);
        let u_refs0 = xa_air_rt_shake_scan_mod_fns(user_lfuncs, None);
        let has_st_put = xa_acr_refs_has_p("rt_b_recv_stash_put", u_refs0);
        let has_st_take = xa_acr_refs_has_p("rt_b_recv_stash_take", u_refs0);
        let opt_user_refs0 = xa_acr_add_stash_opt_refs(
            u_refs0,
            (if bclo_refs1.is_none() { u_refs0 } else { xa_rev_prepend(bclo_refs1, u_refs0) })
        );
        let opt_user_refs1 = cons("rt_acr_gc_run", opt_user_refs0);
        let opt_user_refs = if al_truthy(&(preempt_p)) {
            cons("rt_acr_poll_slow", opt_user_refs1)
        } else {
            opt_user_refs1
        };
        let asm_opt_refs = xa_acr_scan_x64_asm_refs(asm_norm, None);
        let shaken = xa_acr_shake_opt_bundle(opt_rforms0, data_norm0, asm_opt_refs, opt_user_refs, fn_lbl_map, "x86-64");
        let opt_rforms = nth(0, shaken);
        let data_norm = nth(1, shaken);
        let merged_sigs = xa_acr_merge_map(opt_sigs, nth(2, stock_raw));
        let merged_lbls = xa_acr_merge_map(opt_lbls, nth(3, stock_raw));
        let opt_fns0 = xa_air_rt_lower_routines(opt_rforms, nth(3, shaken), merged_sigs);
        let opt_fns = xa_air_l_fix_effects_opts(opt_fns0, true);
        let _asm_ok = xa_acr_c_check_asm_calls(opt_fns, xa_acr_man_asm_roots(man));
        let opt_lmod = xa_air_mk_mod(xa_acr_man_name(man), opt_data, opt_fns, vec!["privileged"]);
        let ver = xa_acr_verify_mod_par(opt_lmod, true);
        if (nth(0, ver)).is_none() {
            panic!("{}", concat("acr-compile: optional AIR verification failed: ", xa_be_x64_join_errs(nth(1, ver))));
        } else {
            let u_refs1 = xa_acr_drop_stash_refs(xa_air_rt_shake_scan_mod_fns(opt_fns, u_refs0), None);
            let asm_refs = xa_acr_rt_stock_asm_refs();
            let u_refs = (if asm_refs.is_none() { u_refs1 } else { xa_append_fast(asm_refs, u_refs1) });
            let s2 = xa_acr_c_stage2_rt(u_refs, cmod0b, bclo_refs1);
            let cmod0d = nth(0, s2);
            let sst2 = nth(1, s2);
            let bclo_refs = nth(2, s2);
            let opt_dm = xa_be_x64_build_data_map_loop(opt_data, HashMap::new());
            let opr = xa_acr_c_compile_opt_fns(opt_fns, opt_data, merged_lbls, opt_dm, cmod0d, sst2);
            let cmod_opt = xa_cmod_upd(head(opr), _code, None);
            let sst_opt0 = tail(opr);
            let st_ir0 = if al_truthy(&(has_st_put)) {
                xa_norm_insts(vec![vec!["label", "rt_b_recv_stash_put"], vec!["jmp", "rt_acr_recv_stash_put"]])
            } else {
                None
            };
            let st_ir = if al_truthy(&(has_st_take)) {
                xa_append_fast(
                    st_ir0,
                    xa_norm_insts(vec![vec!["label", "rt_b_recv_stash_take"], vec!["jmp", "rt_acr_recv_stash_take"]])
                )
            } else {
                st_ir0
            };
            let asm_live = xa_append_fast(st_ir, xa_acr_shake_asm(asm_norm, 0, shaken));
            let sst_opt = (if asm_live.is_none() { sst_opt0 } else { xa_stream_add_ir(asm_live, 4194304, sst_opt0) });
            let f_sp = xa_air_split_top_fn(user_lfuncs, top_fn, xa_cmod_xcmfuns(cmod_opt), None, None);
            let fpr = xa_acr_c_compile_user_fns(head(f_sp), xa_air_mod_data(lmod1), fn_lbl_map, data_map, cmod_opt, o2_p, preempt_p, sst_opt, 0);
            let cmod1 = xa_cmod_upd(nth(0, fpr), _code, None);
            let sst3 = nth(1, fpr);
            let tpr = xa_acr_c_compile_top_fns(tail(f_sp), fn_lbl_map, data_map, cmod1, o2_p, preempt_p, xa_air_ra_target_x64(), None, nth(2, fpr));
            let ipr = xa_air_m4b_compile_init_program(nth(0, tpr), top_fn, sst3);
            let modf = head(ipr);
            let sstf = xa_air_stream_irs(nth(1, tpr), tail(ipr));
            let bclo_refs_f = xa_air_m4b_merge_bclos(bclo_refs, xa_air_rt_collect_bclo_refs(None, modf));
            let rtdata0 = xa_air_m4b_rt_data_opts(bclo_refs_f, None);
            let mf = nth(2, tpr);
            let data_split = xa_acr_uring_split_data(data_norm);
            let rtdata = xa_append_fast(
                rtdata0,
                cons(vec![xa_op_id("align8")], xa_acr_c_patch_max_frame(head(data_split), mf, None))
            );
            let udata = xa_append_fast(xa_build_user_data(modf), tail(data_split));
            xa_dwarf_finish_elf(modf, sstf, rtdata, udata, None)
        }
    }
}

/// Return the --acr --lib joinable-thread start wrapper and never-unmapped chunk ledger routines.
// local
fn xa_acr_lib_thread_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_lib_spawn_tc",
            vec![
                vec![sym("entry"), sym("i64")],
                vec![sym("arg"), sym("i64")],
                vec![sym("tc"), sym("i64")],
                vec![sym("out_tid"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("acr-lib"),
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("lk"), sym("i64"), vec![sym("sym-addr"), "acr_lib_thr_lock"]],
                            vec![sym("tp"), sym("i64"), vec![sym("sym-addr"), "acr_lib_thr_tab"]],
                            vec![sym("np"), sym("i64"), vec![sym("sym-addr"), "acr_lib_thr_n"]]
                        ],
                        vec![sym("call-void"), "rt_spin_lock", sym("lk")],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("tab"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tp")], 0]],
                                vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("np")], 0]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("tab"), 0],
                                vec![
                                    sym("progn"),
                                    vec![sym("set!"), sym("tab"), vec![sym("call"), "rt_pal_mmap_anon_raw", 8192]],
                                    vec![
                                        sym("if"),
                                        vec![sym("or"), vec![sym("<="), sym("tab"), 0], vec![sym("u>"), sym("tab"), -4096]],
                                        vec![sym("progn"), vec![sym("call-void"), "rt_spin_unlock", sym("lk")], vec![sym("ret"), -12]]
                                    ],
                                    vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("tp")], 0, sym("tab")]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym(">="), sym("n"), 512],
                                vec![sym("progn"), vec![sym("call-void"), "rt_spin_unlock", sym("lk")], vec![sym("ret"), -11]]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("rc"),
                                        sym("i64"),
                                        vec![
                                            sym("call"),
                                            "rt_pal_thread_spawn_tc_opts",
                                            sym("entry"),
                                            sym("arg"),
                                            sym("tc"),
                                            sym("out_tid"),
                                            1,
                                            0
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("<"), sym("rc"), 0],
                                    vec![sym("progn"), vec![sym("call-void"), "rt_spin_unlock", sym("lk")], vec![sym("ret"), sym("rc")]]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("tab"), vec![sym("shl"), sym("n"), 4]]],
                                    0,
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("out_tid")], 0]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("tab"), vec![sym("shl"), sym("n"), 4]]],
                                    8,
                                    sym("tc")
                                ],
                                vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("np")], 0, vec![sym("+"), sym("n"), 1]],
                                vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                                vec![sym("ret"), 0]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![sym("tailcall"), "rt_pal_thread_spawn_tc", sym("entry"), sym("arg"), sym("tc"), sym("out_tid")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_lib_thr_forget",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("acr-lib"),
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                            vec![sym("lk"), sym("i64"), vec![sym("sym-addr"), "acr_lib_thr_lock"]],
                            vec![
                                sym("tab"),
                                sym("i64"),
                                vec![
                                    sym("load-acq"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_lib_thr_tab"]],
                                    0
                                ]
                            ],
                            vec![sym("np"), sym("i64"), vec![sym("sym-addr"), "acr_lib_thr_n"]],
                            vec![sym("i"), sym("i64"), 0]
                        ],
                        vec![sym("call-void"), "rt_spin_lock", sym("lk")],
                        vec![
                            sym("let"),
                            vec![vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("np")], 0]]],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("i"), sym("n")],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("=="),
                                        vec![
                                            sym("load"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), vec![sym("+"), sym("tab"), vec![sym("shl"), sym("i"), 4]]],
                                            8
                                        ],
                                        sym("tc")
                                    ],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("store"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), vec![sym("+"), sym("tab"), vec![sym("shl"), sym("i"), 4]]],
                                            0,
                                            vec![
                                                sym("load"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), vec![sym("+"), sym("tab"), vec![sym("shl"), vec![sym("-"), sym("n"), 1], 4]]],
                                                0
                                            ]
                                        ],
                                        vec![
                                            sym("store"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), vec![sym("+"), sym("tab"), vec![sym("shl"), sym("i"), 4]]],
                                            8,
                                            vec![
                                                sym("load"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), vec![sym("+"), sym("tab"), vec![sym("shl"), vec![sym("-"), sym("n"), 1], 4]]],
                                                8
                                            ]
                                        ],
                                        vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("np")], 0, vec![sym("-"), sym("n"), 1]],
                                        vec![sym("break")]
                                    ]
                                ],
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                            ]
                        ],
                        vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                        vec![sym("call-ext-raw-void"), "pthread_detach", 0, vec![sym("call-ext-raw"), "pthread_self", 0]],
                        vec![sym("ret")]
                    ]
                ],
                vec![sym("portable"), vec![sym("ret")]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_lib_track",
            vec![vec![sym("addr"), sym("i64")], vec![sym("len"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("acr-lib"),
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("lk"), sym("i64"), vec![sym("sym-addr"), "acr_lib_thr_lock"]],
                            vec![sym("hp"), sym("i64"), vec![sym("sym-addr"), "acr_lib_map_tab"]]
                        ],
                        vec![sym("call-void"), "rt_spin_lock", sym("lk")],
                        vec![
                            sym("let"),
                            vec![vec![sym("pg"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("hp")], 0]]],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("=="), sym("pg"), 0],
                                    vec![sym(">="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pg")], 8], 255]
                                ],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("nb"), sym("i64"), vec![sym("call"), "rt_pal_mmap_anon_raw", 4096]]],
                                    vec![
                                        sym("if"),
                                        vec![sym("or"), vec![sym("<="), sym("nb"), 0], vec![sym("u>"), sym("nb"), -4096]],
                                        vec![sym("progn"), vec![sym("call-void"), "rt_spin_unlock", sym("lk")], vec![sym("ret")]]
                                    ],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("nb")], 0, sym("pg")],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("hp")], 0, sym("nb")],
                                    vec![sym("set!"), sym("pg"), sym("nb")]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("c"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pg")], 8]]],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("pg"), vec![sym("shl"), sym("c"), 4]]],
                                    16,
                                    sym("addr")
                                ],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("pg"), vec![sym("shl"), sym("c"), 4]]],
                                    24,
                                    sym("len")
                                ],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("pg")], 8, vec![sym("+"), sym("c"), 1]]
                            ]
                        ],
                        vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                        vec![sym("ret")]
                    ]
                ],
                vec![sym("portable"), vec![sym("ret")]]
            ]
        ]
    ]
}

/// Return the --acr --lib wakeup and stop/join routines: kick every idle ACR thread, then stop, join and free them.
// local
fn xa_acr_lib_stop_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_lib_bump_wake",
            vec![vec![sym("addr"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), sym("addr")], 0, 1],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("b"),
                                sym("i64"),
                                vec![
                                    sym("+"),
                                    vec![sym("sym-addr"), "rt_pal_futex_table"],
                                    vec![sym("shl"), vec![sym("and"), vec![sym("shr"), sym("addr"), 3], 63], 7]
                                ]
                            ]
                        ],
                        vec![sym("call-ext-raw-void"), "pthread_mutex_lock", 0, sym("b")],
                        vec![sym("call-ext-raw-void"), "pthread_cond_broadcast", 0, vec![sym("+"), sym("b"), 64]],
                        vec![sym("call-ext-raw-void"), "pthread_mutex_unlock", 0, sym("b")]
                    ]
                ],
                vec![sym("portable"), vec![sym("sys-void"), sym("futex"), sym("addr"), 129, 2147483647, 0, 0, 0]]
            ],
            vec![sym("ret")]
        ],
        vec![
            sym("routine"),
            "rt_acr_lib_wake_all",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("warr"),
                        sym("i64"),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_workers_ptr"]],
                            0
                        ]
                    ],
                    vec![
                        sym("nw"),
                        sym("i64"),
                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_nworkers"]], 0]
                    ],
                    vec![
                        sym("shs"),
                        sym("i64"),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_wshards"]],
                            0
                        ]
                    ],
                    vec![
                        sym("nsh"),
                        sym("i64"),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_nwshards"]],
                            0
                        ]
                    ],
                    vec![
                        sym("sbase"),
                        sym("i64"),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_shard_base"]],
                            0
                        ]
                    ],
                    vec![
                        sym("ns"),
                        sym("i64"),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_nshards"]],
                            0
                        ]
                    ],
                    vec![sym("one"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 32]]],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("one")], 0, 1],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("warr"), 0],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("nw")],
                        vec![
                            sym("call-void"),
                            "rt_acr_lib_bump_wake",
                            vec![sym("+"), vec![sym("+"), sym("warr"), vec![sym("*"), sym("i"), 192]], 32]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ]
                ],
                vec![sym("set!"), sym("i"), 0],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("shs"), 0],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("nsh")],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("ev"),
                                    sym("i64"),
                                    vec![
                                        sym("load"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("shs"), vec![sym("shl"), sym("i"), 7]]],
                                        16
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym(">="), sym("ev"), 0],
                                vec![sym("sys-void"), sym("write"), sym("ev"), sym("one"), 8]
                            ]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ]
                ],
                vec![sym("set!"), sym("i"), 0],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("sbase"), 0],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("ns")],
                        vec![
                            sym("let"),
                            vec![vec![sym("sb"), sym("i64"), vec![sym("+"), sym("sbase"), vec![sym("shl"), sym("i"), 7]]]],
                            vec![
                                sym("impl"),
                                vec![
                                    sym("apple"),
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("kp"), sym("ptr"), vec![sym("i64->ptr"), sym("one")]]],
                                        vec![sym("store"), sym("i64"), sym("kp"), 0, 1],
                                        vec![sym("store"), sym("i16"), sym("kp"), 8, vec![sym("trunc"), sym("i16"), -10]],
                                        vec![sym("store"), sym("i16"), sym("kp"), 10, vec![sym("trunc"), sym("i16"), 0]],
                                        vec![sym("store"), sym("i32"), sym("kp"), 12, vec![sym("trunc"), sym("i32"), 16777216]],
                                        vec![sym("store"), sym("i64"), sym("kp"), 16, 0],
                                        vec![sym("store"), sym("i64"), sym("kp"), 24, 0],
                                        vec![
                                            sym("call-ext-raw-void"),
                                            "kevent",
                                            0,
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 8],
                                            sym("one"),
                                            1,
                                            0,
                                            0,
                                            0
                                        ],
                                        vec![sym("store"), sym("i64"), sym("kp"), 0, 1]
                                    ]
                                ],
                                vec![
                                    sym("portable"),
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("ev"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 16]]],
                                        vec![
                                            sym("if"),
                                            vec![sym(">="), sym("ev"), 0],
                                            vec![sym("sys-void"), sym("write"), sym("ev"), sym("one"), 8]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ]
                ],
                vec![sym("call-void"), "rt_acr_lib_bump_wake", vec![sym("sym-addr"), "acr_ctrl_q_futex"]],
                vec![sym("call-void"), "rt_acr_lib_bump_wake", vec![sym("sym-addr"), "acr_dio_q_futex"]],
                vec![sym("call-void"), "rt_acr_lib_bump_wake", vec![sym("sym-addr"), "acr_dio_fast_q_futex"]],
                vec![sym("ret")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_lib_stop_threads",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("impl"),
                vec![
                    sym("acr-lib"),
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("tab"),
                                sym("i64"),
                                vec![
                                    sym("load-acq"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_lib_thr_tab"]],
                                    0
                                ]
                            ],
                            vec![
                                sym("n"),
                                sym("i64"),
                                vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_lib_thr_n"]], 0]
                            ],
                            vec![sym("ts"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 16]]],
                            vec![sym("waited"), sym("i64"), 0],
                            vec![sym("i"), sym("i64"), 0]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("=="), sym("tab"), 0], vec![sym("=="), sym("n"), 0]],
                            vec![sym("ret"), 0]
                        ],
                        vec![
                            sym("store-rel"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_lib_stopping"]],
                            0,
                            1
                        ],
                        vec![sym("fence")],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ts")], 0, 0],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ts")], 8, 1000000],
                        vec![
                            sym("while"),
                            vec![sym("=="), 1, 1],
                            vec![
                                sym("let"),
                                vec![vec![sym("live"), sym("i64"), 0]],
                                vec![sym("set!"), sym("i"), 0],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("i"), sym("n")],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("=="),
                                            vec![
                                                sym("load-acq"),
                                                sym("i64"),
                                                vec![
                                                    sym("i64->ptr"),
                                                    vec![
                                                        sym("+"),
                                                        vec![
                                                            sym("load"),
                                                            sym("i64"),
                                                            vec![sym("i64->ptr"), vec![sym("+"), sym("tab"), vec![sym("shl"), sym("i"), 4]]],
                                                            8
                                                        ],
                                                        192
                                                    ]
                                                ],
                                                0
                                            ],
                                            0
                                        ],
                                        vec![sym("set!"), sym("live"), vec![sym("+"), sym("live"), 1]]
                                    ],
                                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                                ],
                                vec![sym("if"), vec![sym("=="), sym("live"), 0], vec![sym("break")]],
                                vec![sym("if"), vec![sym(">="), sym("waited"), 5000], vec![sym("ret"), -1]],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("and"), sym("waited"), 15], 0],
                                    vec![sym("call-void"), "rt_acr_lib_wake_all"]
                                ],
                                vec![sym("sys-void"), sym("nanosleep"), sym("ts"), 0],
                                vec![sym("set!"), sym("waited"), vec![sym("+"), sym("waited"), 1]]
                            ]
                        ],
                        vec![sym("set!"), sym("i"), 0],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("i"), sym("n")],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("ep"), sym("i64"), vec![sym("+"), sym("tab"), vec![sym("shl"), sym("i"), 4]]],
                                    vec![sym("tc"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 8]]
                                ],
                                vec![
                                    sym("call-ext-raw-void"),
                                    "pthread_join",
                                    0,
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 0],
                                    0
                                ],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("etc"),
                                            sym("i64"),
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 124104]], 0]
                                        ]
                                    ],
                                    vec![
                                        sym("call-void"),
                                        "rt_acr_lib_drain_cap_list",
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 127520]], 0]
                                    ],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 127520]], 0, 0],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 127520]], 8, 0],
                                    vec![
                                        sym("call-void"),
                                        "rt_acr_lib_drain_cap_list",
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 127600]], 0]
                                    ],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 127600]], 0, 0],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 127600]], 8, 0],
                                    vec![sym("call-void"), "rt_acr_lib_drain_old_mags", sym("tc")],
                                    vec![sym("call-void"), "rt_acr_lib_drain_nur_mags", sym("tc")],
                                    vec![sym("call-void"), "rt_acr_lib_zero_words", vec![sym("+"), sym("tc"), 127616], 22],
                                    vec![sym("call-void"), "rt_lib_tc_free", sym("tc")],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("etc"), 0],
                                        vec![sym("call-void"), "rt_pal_munmap_raw", sym("etc"), 131072]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                        ],
                        vec![
                            sym("store-rel"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_lib_thr_n"]],
                            0,
                            0
                        ],
                        vec![sym("ret"), 0]
                    ]
                ],
                vec![sym("portable"), vec![sym("ret"), -1]]
            ]
        ]
    ]
}

/// Return the --acr --lib reactor teardown routines: shards, fd tables, scratch regions, hazard pins and staging slabs.
// local
fn xa_acr_lib_free_reactor_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_lib_free_shards",
            vec![vec![sym("base"), sym("i64")], vec![sym("n"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let"),
                vec![vec![sym("i"), sym("i64"), 0]],
                vec![sym("if"), vec![sym("=="), sym("base"), 0], vec![sym("ret")]],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("n")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("sb"), sym("i64"), vec![sym("+"), sym("base"), vec![sym("shl"), sym("i"), 7]]],
                            vec![sym("ep"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 8]],
                            vec![sym("ev"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 16]],
                            vec![sym("hp"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 96]],
                            vec![sym("cap"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 112]]
                        ],
                        vec![sym("if"), vec![sym(">="), sym("ep"), 0], vec![sym("sys-void"), sym("close"), sym("ep")]],
                        vec![sym("if"), vec![sym(">="), sym("ev"), 0], vec![sym("sys-void"), sym("close"), sym("ev")]],
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym("!="), sym("hp"), 0], vec![sym(">"), sym("cap"), 0]],
                            vec![sym("call-void"), "rt_pal_munmap_raw", sym("hp"), vec![sym("shl"), sym("cap"), 4]]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ],
                vec![sym("ret")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_lib_free_reactor",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("sbase"),
                        sym("i64"),
                        vec![
                            sym("load"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_shard_base"]],
                            0
                        ]
                    ],
                    vec![
                        sym("shs"),
                        sym("i64"),
                        vec![
                            sym("load"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_wshards"]],
                            0
                        ]
                    ],
                    vec![
                        sym("nsh"),
                        sym("i64"),
                        vec![
                            sym("load"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_nwshards"]],
                            0
                        ]
                    ],
                    vec![
                        sym("fst"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_fdst"]], 0]
                    ],
                    vec![
                        sym("tbl"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tcp_fd_tbl"]], 0]
                    ],
                    vec![
                        sym("rbufs"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tcp_rbufs"]], 0]
                    ],
                    vec![
                        sym("pins"),
                        sym("i64"),
                        vec![
                            sym("load"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tcp_fd_pins_raw"]],
                            0
                        ]
                    ],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("call-void"),
                    "rt_acr_lib_free_shards",
                    sym("sbase"),
                    vec![
                        sym("load"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_nshards"]],
                        0
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("sbase"), 0],
                    vec![sym("call-void"), "rt_pal_munmap_raw", sym("sbase"), 4096]
                ],
                vec![sym("call-void"), "rt_acr_lib_free_shards", sym("shs"), sym("nsh")],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("shs"), 0],
                    vec![
                        sym("call-void"),
                        "rt_pal_munmap_raw",
                        sym("shs"),
                        vec![sym("and"), vec![sym("+"), vec![sym("shl"), sym("nsh"), 7], 4095], -4096]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("fst"), 0],
                    vec![sym("call-void"), "rt_pal_munmap_raw", sym("fst"), 67108864]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("rbufs"), 0],
                    vec![sym("call-void"), "rt_pal_munmap_raw", sym("rbufs"), 50200576]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("pins"), 0],
                    vec![sym("call-void"), "rt_pal_munmap_raw", sym("pins"), 16384]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("ub"), sym("i64"), vec![sym("sym-addr"), "acr_udp_batch_cache"]],
                        vec![sym("us"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("us"), 4],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("up"),
                                    sym("i64"),
                                    vec![
                                        sym("xchg"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("ub"), vec![sym("shl"), sym("us"), 3]]],
                                        0,
                                        0
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("up"), 0],
                                vec![sym("call-void"), "rt_pal_munmap_raw", sym("up"), 69632]
                            ]
                        ],
                        vec![sym("set!"), sym("us"), vec![sym("+"), sym("us"), 1]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("tbl"), 0],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("hi0"),
                                sym("i64"),
                                vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tcp_fd_hi"]], 0]
                            ],
                            vec![
                                sym("hi"),
                                sym("i64"),
                                vec![sym("if"), vec![sym("u>"), sym("hi0"), 1048576], 1048576, sym("hi0")]
                            ]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("i"), sym("hi")],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("slot"), sym("i64"), vec![sym("+"), sym("tbl"), vec![sym("shl"), sym("i"), 6]]],
                                    vec![
                                        sym("fd1"),
                                        sym("i64"),
                                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 8], 2097151]
                                    ]
                                ],
                                vec![sym("call-void"), "rt_acr_upb_spill_drop", sym("slot")],
                                vec![
                                    sym("if"),
                                    vec![sym(">"), sym("fd1"), 0],
                                    vec![sym("sys-void"), sym("close"), vec![sym("-"), sym("fd1"), 1]]
                                ]
                            ],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                        ],
                        vec![sym("call-void"), "rt_pal_munmap_raw", sym("tbl"), 67108864]
                    ]
                ],
                vec![sym("call-void"), "rt_acr_upb_stg_drain"],
                vec![
                    sym("store-rel"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_upb_stg_cap"]],
                    0,
                    0
                ],
                vec![
                    sym("store-rel"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_upb_stg_miss"]],
                    0,
                    0
                ],
                vec![
                    sym("store-rel"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_shard_base"]],
                    0,
                    0
                ],
                vec![
                    sym("store-rel"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_nshards"]],
                    0,
                    0
                ],
                vec![
                    sym("store-rel"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_wshards"]],
                    0,
                    0
                ],
                vec![
                    sym("store-rel"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_nwshards"]],
                    0,
                    0
                ],
                vec![
                    sym("store-rel"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_fdst"]],
                    0,
                    0
                ],
                vec![
                    sym("store-rel"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tcp_fd_tbl"]],
                    0,
                    0
                ],
                vec![
                    sym("store-rel"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tcp_fd_hi"]],
                    0,
                    0
                ],
                vec![
                    sym("store-rel"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tcp_rbufs"]],
                    0,
                    0
                ],
                vec![
                    sym("store-rel"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tcp_fd_pins"]],
                    0,
                    0
                ],
                vec![
                    sym("store-rel"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tcp_fd_pins_raw"]],
                    0,
                    0
                ],
                vec![
                    sym("store-rel"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_inited"]],
                    0,
                    0
                ],
                vec![
                    sym("store-rel"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_ctrl_inited"]],
                    0,
                    0
                ],
                vec![
                    sym("store-rel"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_dio_inited"]],
                    0,
                    0
                ],
                vec![
                    sym("store-rel"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_dio_nworkers"]],
                    0,
                    0
                ],
                vec![
                    sym("store-rel"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_dio_fast_inited"]],
                    0,
                    0
                ],
                vec![
                    sym("store-rel"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_dio_fast_nworkers"]],
                    0,
                    0
                ],
                vec![sym("ret")]
            ]
        ]
    ]
}

/// Return the --acr --lib scheduler and allocator teardown routines: word zeroer, magazine drains and sched free.
// local
fn xa_acr_lib_free_sched_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_lib_zero_words",
            vec![vec![sym("addr"), sym("i64")], vec![sym("n"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let"),
                vec![vec![sym("i"), sym("i64"), 0]],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("n")],
                    vec![
                        sym("store-rel"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("addr"), vec![sym("shl"), sym("i"), 3]]],
                        0,
                        0
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ],
                vec![sym("ret")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_lib_drain_cap_list",
            vec![vec![sym("hd"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let"),
                vec![vec![sym("pgz"), sym("i64"), vec![sym("if"), vec![sym("=="), vec![sym("arch-id")], 1], 16384, 4096]]],
                vec![
                    sym("while"),
                    vec![sym("!="), sym("hd"), 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("nx"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("hd")], 0]]],
                        vec![sym("call-void"), "rt_pal_munmap_raw", sym("hd"), sym("pgz")],
                        vec![sym("set!"), sym("hd"), sym("nx")]
                    ]
                ],
                vec![sym("ret")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_lib_drain_old_mags",
            vec![vec![sym("tc"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let"),
                vec![vec![sym("b"), sym("i64"), 0]],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("b"), 6],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("mslot"),
                                sym("i64"),
                                vec![sym("+"), sym("tc"), vec![sym("+"), 127792, vec![sym("shl"), sym("b"), 4]]]
                            ],
                            vec![sym("hd"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("mslot")], 0]],
                            vec![sym("sz"), sym("i64"), vec![sym("shl"), 65536, sym("b")]]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("mslot")], 0, 0],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("mslot")], 8, 0],
                        vec![
                            sym("while"),
                            vec![sym("!="), sym("hd"), 0],
                            vec![
                                sym("let"),
                                vec![vec![sym("nx"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("hd")], 0]]],
                                vec![sym("call-void"), "rt_pal_munmap_raw", sym("hd"), sym("sz")],
                                vec![sym("set!"), sym("hd"), sym("nx")]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("b"), vec![sym("+"), sym("b"), 1]]
                ],
                vec![sym("ret")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_lib_drain_nur_mags",
            vec![vec![sym("tc"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let"),
                vec![vec![sym("b"), sym("i64"), 0]],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("b"), 4],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("mslot"),
                                sym("i64"),
                                vec![sym("+"), sym("tc"), vec![sym("+"), 130176, vec![sym("shl"), sym("b"), 4]]]
                            ],
                            vec![sym("hd"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("mslot")], 0]],
                            vec![sym("sz"), sym("i64"), vec![sym("shl"), 32768, sym("b")]]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("mslot")], 0, 0],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("mslot")], 8, 0],
                        vec![
                            sym("while"),
                            vec![sym("!="), sym("hd"), 0],
                            vec![
                                sym("let"),
                                vec![vec![sym("nx"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("hd")], 0]]],
                                vec![sym("call-void"), "rt_pal_munmap_raw", sym("hd"), sym("sz")],
                                vec![sym("set!"), sym("hd"), sym("nx")]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("b"), vec![sym("+"), sym("b"), 1]]
                ],
                vec![sym("ret")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_lib_free_sched",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("warr"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_workers_ptr"]], 0]
                    ],
                    vec![
                        sym("nw"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_nworkers"]], 0]
                    ],
                    vec![
                        sym("tbl"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tbl_ptr"]], 0]
                    ],
                    vec![
                        sym("cold"),
                        sym("i64"),
                        vec![
                            sym("load"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_slab_cold_pages"]],
                            0
                        ]
                    ],
                    vec![
                        sym("pg"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_lib_map_tab"]], 0]
                    ],
                    vec![
                        sym("slab"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_slab_enabled"]], 0]
                    ],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("warr"), 0],
                    vec![
                        sym("progn"),
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("i"), sym("nw")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("h"),
                                        sym("i64"),
                                        vec![
                                            sym("load"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), vec![sym("+"), sym("warr"), vec![sym("*"), sym("i"), 192]]],
                                            24
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("h"), 0],
                                    vec![
                                        sym("call-void"),
                                        "rt_pal_munmap_raw",
                                        sym("h"),
                                        vec![
                                            sym("shl"),
                                            vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("h")], 8], 1],
                                            4
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                        ],
                        vec![
                            sym("call-void"),
                            "rt_pal_munmap_raw",
                            sym("warr"),
                            vec![sym("and"), vec![sym("+"), vec![sym("*"), sym("nw"), 192], 4095], -4096]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("tbl"), 0],
                    vec![sym("call-void"), "rt_pal_munmap_raw", sym("tbl"), 2113536]
                ],
                vec![
                    sym("while"),
                    vec![sym("!="), sym("cold"), 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("nx"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cold")], 0]]],
                        vec![sym("call-void"), "rt_pal_munmap_raw", sym("cold"), 4096],
                        vec![sym("set!"), sym("cold"), sym("nx")]
                    ]
                ],
                vec![
                    sym("while"),
                    vec![sym("!="), sym("pg"), 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("nx"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pg")], 0]],
                            vec![sym("c"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pg")], 8]]
                        ],
                        vec![sym("set!"), sym("i"), 0],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("i"), sym("c")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("len"),
                                        sym("i64"),
                                        vec![
                                            sym("load"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), vec![sym("+"), sym("pg"), vec![sym("shl"), sym("i"), 4]]],
                                            24
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![sym("=="), vec![sym("and"), sym("len"), vec![sym("shl"), 1, 62]], 0],
                                        vec![sym("!="), sym("slab"), 0]
                                    ],
                                    vec![
                                        sym("call-void"),
                                        "rt_pal_munmap_raw",
                                        vec![
                                            sym("load"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), vec![sym("+"), sym("pg"), vec![sym("shl"), sym("i"), 4]]],
                                            16
                                        ],
                                        vec![sym("and"), sym("len"), 4294967295]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                        ],
                        vec![sym("call-void"), "rt_pal_munmap_raw", sym("pg"), 4096],
                        vec![sym("set!"), sym("pg"), sym("nx")]
                    ]
                ],
                vec![
                    sym("call-void"),
                    "rt_acr_lib_drain_cap_list",
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_cap_free"]], 0]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("tab"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_lib_thr_tab"]], 0]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("tab"), 0],
                        vec![sym("call-void"), "rt_pal_munmap_raw", sym("tab"), 8192]
                    ]
                ],
                vec![sym("call-void"), "rt_acr_msg_pool_drain"],
                vec![sym("call-void"), "rt_acr_old_pool_drain"],
                vec![sym("call-void"), "rt_acr_nur_pool_drain"],
                vec![sym("tailcall"), "rt_acr_lib_reset_sched"]
            ]
        ]
    ]
}

/// Return the --acr --lib lifecycle routines: allocator reset and the shutdown preconditions.
// local
fn xa_acr_lib_gate_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_lib_reset_sched",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![sym("call-void"), "rt_acr_lib_zero_words", vec![sym("sym-addr"), "acr_cblk_free"], 32],
            vec![sym("call-void"), "rt_acr_lib_zero_words", vec![sym("sym-addr"), "acr_cblk_batches"], 32],
            vec![sym("call-void"), "rt_acr_lib_zero_words", vec![sym("sym-addr"), "acr_dimg_hints"], 64],
            vec![sym("call-void"), "rt_acr_lib_zero_words", vec![sym("sym-addr"), "acr_sleep_bits"], 32],
            vec![
                sym("store-rel"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_lib_thr_tab"]],
                0,
                0
            ],
            vec![
                sym("store-rel"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_lib_thr_n"]],
                0,
                0
            ],
            vec![
                sym("store-rel"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_lib_map_tab"]],
                0,
                0
            ],
            vec![
                sym("store-rel"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_workers_ptr"]],
                0,
                0
            ],
            vec![
                sym("store-rel"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_nworkers"]],
                0,
                0
            ],
            vec![
                sym("store-rel"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tbl_ptr"]],
                0,
                0
            ],
            vec![
                sym("store-rel"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_desc_ptr"]],
                0,
                0
            ],
            vec![
                sym("store-rel"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_desc_end"]],
                0,
                0
            ],
            vec![
                sym("store-rel"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_desc_free"]],
                0,
                0
            ],
            vec![
                sym("store-rel"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_desc_batches"]],
                0,
                0
            ],
            vec![
                sym("store-rel"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_main_act"]],
                0,
                0
            ],
            vec![
                sym("store-rel"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_slab_free"]],
                0,
                0
            ],
            vec![
                sym("store-rel"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_slab_cur"]],
                0,
                0
            ],
            vec![
                sym("store-rel"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_slab_end"]],
                0,
                0
            ],
            vec![
                sym("store-rel"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_slab_batches"]],
                0,
                0
            ],
            vec![
                sym("store-rel"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_slab_cold_pages"]],
                0,
                0
            ],
            vec![
                sym("store-rel"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_slab_warm_count"]],
                0,
                0
            ],
            vec![
                sym("store-rel"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_slab_growing"]],
                0,
                0
            ],
            vec![
                sym("store-rel"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tcp_growing"]],
                0,
                0
            ],
            vec![
                sym("store-rel"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_slab_act"]],
                0,
                0
            ],
            vec![
                sym("store-rel"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_slab_trim_seen"]],
                0,
                0
            ],
            vec![
                sym("store-rel"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_slab_trim_ns"]],
                0,
                0
            ],
            vec![
                sym("store-rel"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_cap_act"]],
                0,
                0
            ],
            vec![
                sym("store-rel"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_cap_trim_seen"]],
                0,
                0
            ],
            vec![
                sym("store-rel"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_cap_trim_ns"]],
                0,
                0
            ],
            vec![
                sym("store-rel"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_sarg_free"]],
                0,
                0
            ],
            vec![
                sym("store-rel"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_sarg_ptr"]],
                0,
                0
            ],
            vec![
                sym("store-rel"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_sarg_end"]],
                0,
                0
            ],
            vec![
                sym("store-rel"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_sarg_batches"]],
                0,
                0
            ],
            vec![
                sym("store-rel"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tcp_free"]],
                0,
                0
            ],
            vec![
                sym("store-rel"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tcp_cur"]],
                0,
                0
            ],
            vec![
                sym("store-rel"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tcp_batches"]],
                0,
                0
            ],
            vec![
                sym("store-rel"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tc_attached"]],
                0,
                0
            ],
            vec![
                sym("store-rel"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tc_eff_cap"]],
                0,
                1024
            ],
            vec![
                sym("store-rel"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_glane_any"]],
                0,
                0
            ],
            vec![
                sym("store-rel"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_nur_grown"]],
                0,
                0
            ],
            vec![
                sym("store-rel"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_cblk_ptr"]],
                0,
                0
            ],
            vec![
                sym("store-rel"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_cblk_end"]],
                0,
                0
            ],
            vec![
                sym("store-rel"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_stpl_ptr"]],
                0,
                0
            ],
            vec![
                sym("store-rel"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_stpl_end"]],
                0,
                0
            ],
            vec![
                sym("store-rel"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_stpl_bytes"]],
                0,
                0
            ],
            vec![
                sym("store-rel"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_msg_cap"]],
                0,
                0
            ],
            vec![
                sym("store-rel"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_idle_sleepers"]],
                0,
                0
            ],
            vec![
                sym("store-rel"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_idle_nappers"]],
                0,
                0
            ],
            vec![
                sym("store-rel"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_idle_spinner"]],
                0,
                0
            ],
            vec![
                sym("store-rel"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_cap_free"]],
                0,
                0
            ],
            vec![
                sym("store-rel"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_cap_cnt"]],
                0,
                0
            ],
            vec![
                sym("store-rel"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_lib_stopping"]],
                0,
                0
            ],
            vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_inited"]], 0, 0],
            vec![sym("ret")]
        ],
        vec![
            sym("routine"),
            "rt_acr_lib_precheck",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("if"),
                vec![
                    sym("!="),
                    vec![
                        sym("load-acq"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_node_listen_claimed"]],
                        0
                    ],
                    0
                ],
                vec![sym("ret"), -1]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("bk"), sym("i64"), vec![sym("sym-addr"), "rt_peer_buckets"]],
                    vec![sym("ts"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 16]]],
                    vec![sym("b"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("b"), 256],
                    vec![
                        sym("if"),
                        vec![
                            sym("!="),
                            vec![
                                sym("load-acq"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("bk"), vec![sym("shl"), sym("b"), 3]]],
                                0
                            ],
                            0
                        ],
                        vec![sym("ret"), -1]
                    ],
                    vec![sym("set!"), sym("b"), vec![sym("+"), sym("b"), 1]]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ts")], 0, 0],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ts")], 8, 1000000],
                vec![sym("set!"), sym("b"), 0],
                vec![
                    sym("while"),
                    vec![
                        sym("!="),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_live_actors"]],
                            0
                        ],
                        0
                    ],
                    vec![sym("if"), vec![sym(">="), sym("b"), 2000], vec![sym("ret"), -1]],
                    vec![sym("sys-void"), sym("nanosleep"), sym("ts"), 0],
                    vec![sym("set!"), sym("b"), vec![sym("+"), sym("b"), 1]]
                ],
                vec![sym("ret"), 0]
            ]
        ]
    ]
}

/// Return the --acr --lib teardown driver, liveness probe, failed-init rollback and the alien_lib_shutdown gate.
// local
fn xa_acr_lib_shutdown_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_lib_teardown",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![sym("if"), vec![sym("!="), vec![sym("call"), "rt_acr_lib_precheck"], 0], vec![sym("ret"), -1]],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("call"), "rt_acr_lib_stop_threads"], 0],
                vec![sym("ret"), -1]
            ],
            vec![sym("if"), vec![sym("!="), vec![sym("call"), "rt_lib_stop_threads"], 0], vec![sym("ret"), -1]],
            vec![sym("call-void"), "rt_acr_lib_free_reactor"],
            vec![sym("call-void"), "rt_acr_lib_free_sched"],
            vec![sym("ret"), 0]
        ],
        vec![
            sym("routine"),
            "rt_acr_lib_live_p",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let"),
                vec![
                    vec![sym("bk"), sym("i64"), vec![sym("sym-addr"), "rt_peer_buckets"]],
                    vec![sym("b"), sym("i64"), 0]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_lib_thr_n"]], 0],
                        0
                    ],
                    vec![sym("ret"), 1]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_inited"]], 0],
                        0
                    ],
                    vec![sym("ret"), 1]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_inited"]],
                            0
                        ],
                        0
                    ],
                    vec![sym("ret"), 1]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_ctrl_inited"]],
                            0
                        ],
                        0
                    ],
                    vec![sym("ret"), 1]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_dio_inited"]], 0],
                        0
                    ],
                    vec![sym("ret"), 1]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_dio_fast_inited"]],
                            0
                        ],
                        0
                    ],
                    vec![sym("ret"), 1]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_node_listen_claimed"]],
                            0
                        ],
                        0
                    ],
                    vec![sym("ret"), 1]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("b"), 256],
                    vec![
                        sym("if"),
                        vec![
                            sym("!="),
                            vec![
                                sym("load-acq"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("bk"), vec![sym("shl"), sym("b"), 3]]],
                                0
                            ],
                            0
                        ],
                        vec![sym("ret"), 1]
                    ],
                    vec![sym("set!"), sym("b"), vec![sym("+"), sym("b"), 1]]
                ],
                vec![sym("ret"), 0]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_lib_init_rollback",
            vec![vec![sym("itc"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("impl"),
                vec![
                    sym("acr-lib"),
                    vec![sym("if"), vec![sym("!="), vec![sym("call"), "rt_acr_lib_teardown"], 0], vec![sym("ret"), -3]],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("itc"), 0],
                        vec![sym("call-void"), "rt_lib_tc_free", sym("itc")]
                    ],
                    vec![sym("call-void"), "rt_lib_release_globals"],
                    vec![sym("ret"), -1]
                ],
                vec![sym("portable"), vec![sym("ret"), -1]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_lib_shutdown_poisoned",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("store-rel"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_init_state"]],
                0,
                4
            ],
            vec![sym("call-void"), "rt_lib_lock_release"],
            vec![
                sym("let"),
                vec![vec![sym("rc"), sym("i64"), vec![sym("call"), "rt_acr_lib_teardown"]]],
                vec![sym("call-void"), "rt_lib_lock_acquire"],
                vec![
                    sym("store-rel"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_init_state"]],
                    0,
                    -3
                ],
                vec![sym("call-void"), "rt_lib_lock_release"],
                vec![sym("if"), vec![sym("!="), sym("rc"), 0], vec![sym("ret"), -1]],
                vec![sym("tailcall"), "rt_lib_shutdown"]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_lib_shutdown",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("impl"),
                vec![
                    sym("acr-lib"),
                    vec![sym("call-void"), "rt_lib_lock_acquire"],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("st"),
                                sym("i64"),
                                vec![
                                    sym("load-acq"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_init_state"]],
                                    0
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("st"), -3],
                            vec![sym("tailcall"), "rt_acr_lib_shutdown_poisoned"]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("st"), 1],
                            vec![
                                sym("let"),
                                vec![vec![sym("live"), sym("i64"), vec![sym("call"), "rt_acr_lib_live_p"]]],
                                vec![sym("call-void"), "rt_lib_lock_release"],
                                vec![sym("if"), vec![sym("!="), sym("live"), 0], vec![sym("ret"), -1]],
                                vec![sym("tailcall"), "rt_lib_shutdown"]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("!="),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_tc_count"]], 0],
                                0
                            ],
                            vec![sym("progn"), vec![sym("call-void"), "rt_lib_lock_release"], vec![sym("ret"), -1]]
                        ],
                        vec![
                            sym("store-rel"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_init_state"]],
                            0,
                            3
                        ],
                        vec![sym("call-void"), "rt_lib_lock_release"]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("call"), "rt_acr_lib_precheck"], 0],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_lib_lock_acquire"],
                            vec![
                                sym("store-rel"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_init_state"]],
                                0,
                                1
                            ],
                            vec![sym("call-void"), "rt_lib_lock_release"],
                            vec![sym("ret"), -1]
                        ]
                    ],
                    vec![sym("if"), vec![sym("!="), vec![sym("call"), "rt_acr_lib_teardown"], 0], vec![sym("ret"), -1]],
                    vec![sym("call-void"), "rt_lib_lock_acquire"],
                    vec![
                        sym("if"),
                        vec![
                            sym("!="),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_tc_count"]], 0],
                            0
                        ],
                        vec![sym("progn"), vec![sym("call-void"), "rt_lib_lock_release"], vec![sym("ret"), -1]]
                    ],
                    vec![
                        sym("store-rel"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_init_state"]],
                        0,
                        -2
                    ],
                    vec![
                        sym("call-ext-raw-void"),
                        "pthread_key_delete",
                        0,
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_tc_key"]], 0]
                    ],
                    vec![sym("call-void"), "rt_lib_release_globals"],
                    vec![sym("call-void"), "rt_lib_lock_release"],
                    vec![sym("ret"), 0]
                ],
                vec![sym("portable"), vec![sym("tailcall"), "rt_lib_shutdown"]]
            ]
        ]
    ]
}

/// Return every --acr --lib teardown routine (shaken out of non-library builds, which never reference them).
pub fn xa_acr_lib_forms() -> Val {
    xa_append_fast(
        xa_acr_lib_thread_routines(),
        xa_append_fast(
            xa_acr_lib_stop_routines(),
            xa_append_fast(
                xa_acr_lib_free_reactor_routines(),
                xa_append_fast(
                    xa_acr_lib_free_sched_routines(),
                    xa_append_fast(xa_acr_lib_gate_routines(), xa_acr_lib_shutdown_routines())
                )
            )
        )
    )
}

/// Return the exact signature allowlist matching xa-acr-lib-forms.
pub fn xa_acr_lib_expected_sigs() -> Val {
    vec![
        vec!["rt_acr_lib_spawn_tc", vec!["i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_lib_thr_forget", None, None],
        vec!["rt_acr_lib_track", vec!["i64", "i64"], None],
        vec!["rt_acr_lib_bump_wake", vec!["i64"], None],
        vec!["rt_acr_lib_wake_all", None, None],
        vec!["rt_acr_lib_stop_threads", None, vec!["i64"]],
        vec!["rt_acr_lib_free_shards", vec!["i64", "i64"], None],
        vec!["rt_acr_lib_free_reactor", None, None],
        vec!["rt_acr_lib_zero_words", vec!["i64", "i64"], None],
        vec!["rt_acr_lib_drain_cap_list", vec!["i64"], None],
        vec!["rt_acr_lib_drain_old_mags", vec!["i64"], None],
        vec!["rt_acr_lib_drain_nur_mags", vec!["i64"], None],
        vec!["rt_acr_lib_free_sched", None, None],
        vec!["rt_acr_lib_reset_sched", None, None],
        vec!["rt_acr_lib_precheck", None, vec!["i64"]],
        vec!["rt_acr_lib_teardown", None, vec!["i64"]],
        vec!["rt_acr_lib_live_p", None, vec!["i64"]],
        vec!["rt_acr_lib_init_rollback", vec!["i64"], vec!["i64"]],
        vec!["rt_acr_lib_shutdown_poisoned", None, vec!["i64"]],
        vec!["rt_acr_lib_shutdown", None, vec!["i64"]]
    ]
}

/// Object td: x86-64-linux and aarch64-linux ACR objects use the tc-r15/pthread runtime; library objects lead with "acr-lib".
pub fn xa_acr_lib_td(td: Val, lib_p: Val) -> Val {
    let td0 = (if (al_truthy(&(xa_tgt_linux_p(td))) && al_truthy(&(xa_tgt_x64_p(td)))) { xa_tgt_lookup("x86-64-linux-android") } else { (if (al_truthy(&(lib_p)) && al_truthy(&(xa_tgt_linux_p(td)))) { xa_tgt_lookup("aarch64-linux-android") } else { td }) });
    if (!al_truthy(&(lib_p))) {
        td0
    } else {
        vec![
            nth(0, td0),
            nth(1, td0),
            nth(2, td0),
            nth(3, td0),
            nth(4, td0),
            nth(5, td0),
            nth(6, td0),
            cons("acr-lib", xa_tgt_impl_chain(td0))
        ]
    }
}

/// Optional-routine shake roots of a library: the shutdown gate, the failed-init rollback and the joinable spawn wrapper.
pub fn xa_acr_lib_user_refs(lib_p: Val, refs: Val) -> Val {
    if al_truthy(&(lib_p)) {
        cons("rt_acr_lib_shutdown", cons("rt_acr_lib_init_rollback", cons("rt_acr_lib_spawn_tc", refs)))
    } else {
        refs
    }
}

/// Library stock-runtime label map: adds the optional rt_acr_lib_init_rollback label from lbls so the acr-lib arm of the
/// stock rt_lib_init_rollback reaches it (an added key, so no stock routine is renamed).
pub fn xa_acr_lib_rt_lbls(lib_p: Val, lbls: Val, rt_lbls: Val) -> Val {
    let h = (if al_truthy(&(lib_p)) { lbls.get("rt_acr_lib_init_rollback") } else { None });
    if h.is_none() {
        rt_lbls
    } else {
        xa_sb_put("rt_acr_lib_init_rollback", h, rt_lbls)
    }
}

/// Add ACR GC and preemption slow-path roots to the optional runtime shake root list.
pub fn xa_acr_add_core_opt_roots(preempt_p: Val, refs: Val) -> Val {
    cons("rt_acr_gc_run", (if al_truthy(&(preempt_p)) { cons("rt_acr_poll_slow", refs) } else { refs }))
}

/// Library ACR label map: ACR calls of rt_pal_thread_spawn_tc start recorded joinable threads via rt_acr_lib_spawn_tc.
pub fn xa_acr_lib_lbls(lib_p: Val, lbls: Val) -> Val {
    if al_truthy(&(lib_p)) {
        xa_sb_put("rt_pal_thread_spawn_tc", vec!["rt_acr_lib_spawn_tc", None, 4], lbls)
    } else {
        lbls
    }
}

/// Every ACR builtin-closure label mapping (runtime, dirty I/O, reactor, par) over fn-lbl-map.
pub fn xa_acr_all_bclo_fn_lbls(fn_lbl_map: Val) -> Val {
    xa_acr_par_bclo_fn_lbls(xa_acr_reactor_bclo_fn_lbls(xa_acr_dio_bclo_fn_lbls(xa_acr_rt_bclo_fn_lbls(fn_lbl_map))))
}

/// Compile user AIR-L functions to peepholed x86-64 IR lists for target td (tc-r15 register target), verifying the
/// post-RA preemption CFG when preempt-p is set. Returns (list cmod irs-rev max-frame-bytes).
// local
fn xa_acr_x64_obj_compile_user(funcs: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, preempt_p: Val, ra_tgt: Val, td: Val, irs: Val, mf: Val) -> Val {
    if funcs.is_none() {
        vec![cmod, irs, mf]
    } else {
        let afn = head(funcs);
        let old_data = xa_cmod_xcmdata(cmod);
        let res = xa_be_x64_compile_fn_td(afn, fn_lbl_map, data_map, cmod, None, None, ra_tgt, td);
        if al_truthy(&(xa_air_err_p(res))) {
            panic!("{}", tail(res));
        } else {
            let payload = tail(res);
            let new_cmod = nth(1, payload);
            let ir0 = xa_peephole_for_mod(nth(0, payload), new_cmod);
            let ir = if al_truthy(&(preempt_p)) {
                xa_acr_inline_poll_x64(ir0, xa_air_fn_name(afn), true)
            } else {
                ir0
            };
            let jtbl_map = if al_truthy(&(preempt_p)) {
                xa_acr_extract_jtbls(xa_cmod_xcmdata(new_cmod), old_data, None, HashMap::new())
            } else {
                None
            };
            xa_acr_c_verify_user_ir(xa_air_fn_name(afn), ir, jtbl_map, preempt_p, true);
            xa_acr_x64_obj_compile_user(tail(funcs), fn_lbl_map, data_map, xa_cmod_upd(new_cmod, _code, None), preempt_p, ra_tgt, td, cons(ir, irs), xa_acr_c_max_frame(mf, ir))
        }
    }
}

/// Point the tc-r15 x86-64 `<pfx>alien_lib_shutdown` lifecycle wrapper (jmp, op 7) at rt_acr_lib_shutdown, which
/// stops and joins every ACR thread before the stock teardown (or fails closed with -1).
pub fn xa_acr_lib_shutdown_gate_x64(ir: Val, acc: Val) -> Val {
    if ir.is_none() {
        reverse(acc)
    } else if (head(ir) == vec![7, "rt_lib_shutdown"]) {
        xa_acr_lib_shutdown_gate_x64(tail(ir), cons(vec![7, "rt_acr_lib_shutdown"], acc))
    } else {
        xa_acr_lib_shutdown_gate_x64(tail(ir), cons(head(ir), acc))
    }
}

/// Emit x86-64 CRC32C, AVX2-detect, and SHA-NI trampolines only when referenced by rt-mod, opt-fns, or user-lfuncs.
// local
fn xa_acr_x64_shani_tramp_ir(t2: Val, rt_mod: Val, opt_fns: Val, user_lfuncs: Val) -> Val {
    let refs = xa_air_rt_shake_scan_mod_fns(
        xa_air_mod_funcs(rt_mod),
        xa_air_rt_shake_scan_mod_fns(opt_fns, xa_air_rt_shake_scan_mod_fns(user_lfuncs, None))
    );
    let t2b = if (!((xa_air_rt_in_list_p("rt_crc32c_hw", refs)).is_none())) {
        xa_rt_crc32c_hw_onto(t2)
    } else {
        t2
    };
    let t2c0 = if ((!((xa_air_rt_in_list_p("rt_x64_detect_avx2_fma", refs)).is_none())) ||
            (!((xa_air_rt_in_list_p("rt_x64_detect_avx512vl_dq", refs)).is_none()))) {
        xa_rt_x64_detect_avx2_onto(t2b)
    } else {
        t2b
    };
    let t2c = if ((!((xa_air_rt_in_list_p("rt_x64_detect_sse41", refs)).is_none())) ||
            (!((xa_air_rt_in_list_p("rt_x64_detect_sha_ni", refs)).is_none()))) {
        xa_rt_x64_detect_sse41_onto(t2c0)
    } else {
        t2c0
    };
    if ((!((xa_air_rt_in_list_p("rt_sha256_blocks_shani", refs)).is_none())) ||
        (!((xa_air_rt_in_list_p("rt_sha1_blocks_shani", refs)).is_none()))) {
        xa_air_m4b_tramp_shani_only_ir(t2c)
    } else {
        t2c
    }
}

/// Append needed x86-64 SysV crypto/BMI2 HW leaves onto ACR object trampoline IR based on `rt-mod` routine names.
// local
fn xa_acr_x64_append_hw_leaves(base: Val, rt_mod: Val) -> Val {
    let rt_names = xa_air_rt_fn_names_map(xa_air_mod_funcs(rt_mod), HashMap::new());
    let b1 = if al_truthy(&(xa_rt_aead_needed_p(rt_names))) {
        xa_append_fast(base, xa_rt_aead_x64_ir())
    } else {
        base
    };
    let b2 = if al_truthy(&(xa_rt_ecc_needed_p(rt_names))) {
        xa_append_fast(b1, xa_rt_ecc_x64_ir())
    } else {
        b1
    };
    let b3 = if al_truthy(&(xa_rt_modexp_needed_p(rt_names))) {
        xa_append_fast(b2, xa_rt_modexp_x64_ir())
    } else {
        b2
    };
    if al_truthy(&(xa_rt_ffi_bmi2_needed_p(rt_names))) {
        xa_append_fast(b3, xa_rt_ffi_bmi2_x64_ir())
    } else {
        b3
    }
}

/// Resolve an x86-64 ACR .o target: Linux and Android x86-64 both use the tc-r15 pthread runtime (zero %gs conflicts).
// local
fn xa_acr_x64_obj_td(td0: Val, lib_p: Val) -> Val {
    let base = if (al_truthy(&(xa_tgt_linux_p(td0))) && al_truthy(&(xa_tgt_x64_p(td0)))) {
        xa_tgt_lookup("x86-64-linux-android")
    } else {
        td0
    };
    xa_acr_lib_td(base, lib_p)
}

/// Compile user Alien forms with the x86-64 ACR runtime into a relocatable ELF64 .o for x86-64-linux-android: tc-r15
/// TC register (zero %gs / FSGSBASE / arch_prctl), the Linux epoll reactor over raw syscalls, every scheduler,
/// reactor, dirty-I/O and node thread started by Bionic pthread_create through the machine-level tc-r15 trampoline.
/// Mirrors xa-acr-compile-a64-obj-td (optional routine shaking, post-RA CFG checks, acr_max_frame patch) and
/// xa-obj-finish-x64 (object layout, .bss split); nursery-bytes sizes the main TC nursery of an executable.
// !caps: (!jit !io !try)
pub fn xa_acr_compile_x64_obj_td(forms: Val, td: Val, o2_p: Val, preempt_p: Val, lib_p: Val, lib_pfx: Val, nursery_bytes: Val) -> Val {
    xa_acr_compile_x64_obj_td_fpc(forms, td, o2_p, preempt_p, lib_p, lib_pfx, nursery_bytes, None)
}

/// `xa-acr-compile-x64-obj-td` threading explicit `--fp-contract` override (`"fast"`, `"off"`, or `nil` for CLI fallback).
// !caps: (!jit !io !try)
pub fn xa_acr_compile_x64_obj_td_fpc(forms: Val, td: Val, o2_p: Val, preempt_p: Val, lib_p: Val, lib_pfx: Val, nursery_bytes: Val, fp_contract: Val) -> Val {
    let td0 = (if stringp(td) { xa_tgt_lookup(td) } else { td });
    let _tchk = if td0.is_none() {
        panic!("{}", concat("acr-compile-x64-obj: unknown target: ", td.to_string()))
    } else {
        true
    };
    let td1 = xa_acr_x64_obj_td(td0, lib_p);
    let _achk = if (al_truthy(&(xa_tgt_x64_p(td1))) && al_truthy(&(xa_tgt_android_p(td1)))) {
        true
    } else {
        panic!("{}", concat("acr-compile-x64-obj: not an x86-64 Linux or Android target: ", td.to_string()))
    };
    let pfx = (if stringp(lib_pfx) { lib_pfx } else { "" });
    let s1 = xa_air_m4b_stage1_user_mt_fpc(
        forms,
        "all",
        true,
        true,
        o2_p,
        xa_mt_opts_mk_cli(td1, true, lib_p, pfx, None, None, None),
        preempt_p,
        fp_contract
    );
    let top_fn = nth(0, s1);
    let fn_lbl_map0 = nth(1, s1);
    let cmod0b = nth(2, s1);
    let data_map = nth(3, s1);
    let lmod0 = nth(4, s1);
    let uses_jit_p = nth(5, s1);
    let bclo_refs0 = nth(6, s1);
    if al_truthy(&(uses_jit_p)) {
        panic!("{}", "acr-compile-x64-obj: JIT-host compilation is not supported by the ACR runtime");
    } else {
        let pass_res = xa_acr_audit_and_rewrite_mod(lmod0, cmod0b, bclo_refs0, preempt_p);
        let lmod1 = nth(0, pass_res);
        let bclo_refs1 = nth(1, pass_res);
        let fn_lbl_map = xa_acr_all_bclo_fn_lbls(fn_lbl_map0);
        let man = xa_acr_c_full_manifest_r15(true);
        let manifest = xa_acr_prepare_manifest(man);
        let stock_raw = tail(manifest);
        let vr = head(manifest);
        if (!al_truthy(&(xa_acr_ok_p(vr)))) {
            panic!("{}", tail(vr));
        } else if (!xa_acr_man_bridge_map(man).is_none()) {
            panic!("{}", "acr-compile-x64-obj: unexpected bridge-map in bundled ACR runtime manifest");
        } else {
            let vv = tail(vr);
            let opt_data = nth(0, vv);
            let opt_rforms0 = nth(1, vv);
            let opt_sigs = nth(2, vv);
            let opt_lbls = nth(3, vv);
            let asm_norm = nth(4, vv);
            let data_norm0 = nth(5, vv);
            let user_lfuncs = xa_air_mod_funcs(lmod1);
            let u_refs0 = xa_air_rt_shake_scan_mod_fns(user_lfuncs, None);
            let opt_user_refs = xa_acr_lib_user_refs(lib_p, xa_acr_add_core_opt_roots(preempt_p, (if bclo_refs1.is_none() { u_refs0 } else { xa_rev_prepend(bclo_refs1, u_refs0) })));
            let asm_opt_refs = xa_acr_scan_x64_asm_refs(asm_norm, None);
            let shaken = xa_acr_shake_opt_bundle(opt_rforms0, data_norm0, asm_opt_refs, opt_user_refs, fn_lbl_map, td1);
            let opt_rforms = nth(0, shaken);
            let data_norm = nth(1, shaken);
            let merged_sigs = xa_acr_merge_map(opt_sigs, nth(2, stock_raw));
            let merged_lbls = xa_acr_lib_lbls(lib_p, xa_acr_merge_map(opt_lbls, nth(3, stock_raw)));
            let opt_fns0 = xa_air_rt_lower_routines(opt_rforms, td1, merged_sigs);
            let opt_fns = xa_air_l_fix_effects_opts(opt_fns0, true);
            let _asm_ok = xa_acr_c_check_asm_calls(opt_fns, xa_acr_man_asm_roots(man));
            let opt_lmod = xa_air_mk_mod(xa_acr_man_name(man), opt_data, opt_fns, vec!["privileged"]);
            let ver = xa_acr_verify_mod_par(opt_lmod, true);
            let _ver = if (nth(0, ver)).is_none() {
                panic!("{}", concat("acr-compile-x64-obj: optional AIR verification failed: ", xa_be_x64_join_errs(nth(1, ver))))
            } else {
                true
            };
            let ra_tgt = xa_air_ra_target_for_x64_td(td1);
            let cmod0p = xa_air_preintern_data_loop(xa_air_mod_data(lmod1), cmod0b);
            let ur = xa_acr_x64_obj_compile_user(user_lfuncs, fn_lbl_map, data_map, cmod0p, preempt_p, ra_tgt, td1, None, 0);
            let cmod0c = nth(0, ur);
            let u_irs = reverse(nth(1, ur));
            let mf = nth(2, ur);
            let bclo_tbl = xa_air_rt_bclo_table();
            let bclo_refs2 = xa_air_m4b_merge_bclos(bclo_refs1, xa_air_rt_collect_bclo_refs(opt_lmod, cmod0c));
            let bclo_flbls = xa_be_a64_collect_bclo_flbls(bclo_refs2, bclo_tbl, None);
            let u_refs1 = xa_air_rt_shake_scan_mod_fns(opt_fns, u_refs0);
            let asm_refs = xa_acr_rt_stock_asm_refs();
            let u_refs = (if asm_refs.is_none() { u_refs1 } else { xa_append_fast(asm_refs, u_refs1) });
            let ffi = xa_cmod_ffi(cmod0b);
            let exts = (if pairp(ffi) { head(ffi) } else { None });
            let exps = (if pairp(ffi) { tail(ffi) } else { None });
            let cbs = xa_ffi_collect_callbacks(cmod0b);
            let has_ffi = ((!exps.is_none()) || ((!exts.is_none()) || (!cbs.is_none())));
            let extra_roots = xa_append_fast(
                (if al_truthy(&(lib_p)) { xa_ffi_eb_rt_roots() } else { None }),
                xa_append_fast(u_refs, xa_obj_rt_roots_for(cmod0c, lib_p, has_ffi, bclo_flbls))
            );
            let rt_pr = xa_air_rt_shaken_mod_and_lbl_map_opts(td1, None, extra_roots, None);
            let rt_mod = head(rt_pr);
            let rt_lbl_map = xa_acr_lib_rt_lbls(lib_p, merged_lbls, tail(rt_pr));
            let bclo_refs3 = xa_air_m4b_merge_bclos(bclo_refs2, xa_air_rt_collect_bclo_refs(rt_mod, cmod0c));
            let rt_mod_data = xa_air_mod_data(rt_mod);
            let rt_dm = xa_air_build_data_map_loop(rt_mod_data, HashMap::new());
            let cmod0r = xa_air_preintern_data_loop(rt_mod_data, cmod0c);
            let pswap = xa_obj_x64_android_pthread_swap(true, xa_air_mod_funcs(rt_mod));
            let rr = xa_obj_x64_compile_rt_td(head(pswap), rt_lbl_map, rt_dm, cmod0r, ra_tgt, td1);
            let cmod1 = head(rr);
            let rt_irs = tail(rr);
            let opt_dm = xa_air_build_data_map_loop(opt_data, HashMap::new());
            let cmod1p = xa_air_preintern_data_loop(opt_data, cmod1);
            let or1 = xa_obj_x64_compile_fns_td(opt_fns, merged_lbls, opt_dm, cmod1p, ra_tgt, td1, None);
            let cmod2 = head(or1);
            let opt_irs = tail(or1);
            let ipr = xa_obj_x64_init_program_ir_opts(cmod2, top_fn, true);
            let modf = head(ipr);
            let init_ir = tail(ipr);
            let bclo_refs = xa_air_m4b_merge_bclos(bclo_refs3, xa_air_rt_collect_bclo_refs(None, modf));
            let t0 = xa_air_m4b_tramp_clo_ir_opts(None, true);
            let t1 = xa_air_m4b_tramp_try_unwind_ir_td(t0, true, (if al_truthy(&(lib_p)) { lib_p } else { has_ffi }));
            let t2 = xa_air_m4b_tramp_par_sb_ir_td(t1, true, true);
            let t3 = xa_acr_x64_shani_tramp_ir(t2, rt_mod, opt_fns, user_lfuncs);
            let tramp_ir = xa_acr_x64_append_hw_leaves(xa_append_fast(xa_acr_c_gc_run_gate_x64(reverse(t3), None, None), tail(pswap)), rt_mod);
            let exp_ir = xa_be_x64_emit_export_c_tramps_td(exps, pfx, td1, fn_lbl_map, lib_p, user_lfuncs, u_irs);
            let cb_ir = xa_be_x64_emit_callback_tramps(xa_obj_norm_cbs_for_x64_loop(cbs, None), td1, fn_lbl_map);
            let sa_p = xa_obj_sa_anchor_p(lib_p, exps, cbs);
            let cb_enter_ir = (if al_truthy(&(sa_p)) { xa_obj_x64_standalone_cb_enter_ir(true) } else { None });
            let main_ir0 = if al_truthy(&(lib_p)) {
                None
            } else {
                xa_be_x64_emit_x64_c_main_td(xa_obj_pick_entry_lbl(fn_lbl_map), td1, nursery_bytes)
            };
            let entry_ir = (if al_truthy(&(lib_p)) { xa_acr_lib_shutdown_gate_x64(xa_be_x64_emit_lib_lifecycle_wrappers_td(pfx, td1), None) } else { (if al_truthy(&(sa_p)) { xa_obj_x64_sa_anchor_main(main_ir0, true) } else { main_ir0 }) });
            let code_all = xa_obj_flatten_irs_rev(
                vec![
                    entry_ir,
                    cb_enter_ir,
                    exp_ir,
                    cb_ir,
                    tramp_ir,
                    asm_norm,
                    xa_obj_flatten_irs_rev(rt_irs, None),
                    xa_obj_flatten_irs_rev(opt_irs, None),
                    xa_obj_flatten_irs_rev(u_irs, None),
                    init_ir
                ],
                None
            );
            let rt_split = xa_rt_bss_split(
                xa_append_fast(xa_air_m4b_rt_data_opts(bclo_refs, None), xa_air_m4b_rt_data_pal_for(td1)),
                0,
                49
            );
            let rt_bss_labels = tail(tail(rt_split));
            let data_split = xa_acr_uring_split_data(data_norm);
            let acr_data = cons(
                vec![xa_op_id("align8")],
                xa_acr_c_patch_max_frame(head(data_split), (if (mf > 4096) { mf } else { 4096 }), None)
            );
            let udata0 = xa_build_user_data(modf);
            let udata = xa_append_fast(
                (if al_truthy(&(sa_p)) { xa_append_fast(udata0, xa_obj_x64_sa_anchor_data()) } else { udata0 }),
                tail(data_split)
            );
            let ncode = xa_norm_insts(code_all);
            let ndata = xa_norm_insts(xa_append_fast(head(rt_split), xa_append_fast(acr_data, udata)));
            let watch = xa_obj_str_set_loop(
                (if al_truthy(&(lib_p)) { xa_ffi_lifecycle_names_for_tgt(pfx, td1) } else { vec!["main"] }),
                xa_obj_str_set_loop(xa_obj_export_c_syms(exps, None), HashMap::new())
            );
            let _dup = xa_obj_x64_check_dup_labels(ndata, watch, xa_obj_x64_check_dup_labels(ncode, watch, HashMap::new()));
            let def_m = {
                let __th_1 = map_put(HashMap::new(), "xa_bss_base", true);
                let __th_2 = xa_rt_bss_bind_labels(rt_bss_labels, 0, __th_1);
                let __th_3 = xa_obj_x64_collect_defs(ncode, __th_2);
                xa_obj_x64_collect_defs(ndata, __th_3)
            };
            let _xcol = xa_obj_check_extern_collisions(exts, def_m);
            let ext_syms = xa_obj_x64_collect_exts(ncode, def_m, HashMap::new(), None);
            let acr_exts = xa_air_rt_pal_ext_names_loop(opt_rforms0, None);
            let _xchk = xa_obj_check_exts(ext_syms, xa_obj_str_set_loop(acr_exts, xa_obj_allowed_exts_td(exts, td1)));
            let exp_csyms = xa_obj_export_c_syms(exps, None);
            let gdefs = if al_truthy(&(lib_p)) {
                xa_append_fast(xa_ffi_lifecycle_names_for_tgt(pfx, td1), exp_csyms)
            } else {
                cons("main", exp_csyms)
            };
            cons(
                xa_obj_elf_emit(
                    xa_emit_x64_obj_bundle_opts(
                        ncode,
                        ndata,
                        head(tail(rt_split)),
                        gdefs,
                        ext_syms,
                        vec![
                            cons(sym("lib-p"), lib_p),
                            cons(sym("lib-pfx"), pfx),
                            cons(sym("rt-bss-labels"), rt_bss_labels),
                            cons(sym("tc-r15"), true),
                            cons(sym("win64"), None),
                            cons(sym("target"), td1)
                        ]
                    )
                ),
                ffi
            )
        }
    }
}

/// CLI entrypoint compiling an x86-64 Android ACR source file to a relocatable ELF64 .o (tc-r15, epoll reactor,
/// Bionic pthreads); --gc-size sets the executable's main nursery.
// !caps: (!io !fs !try !jit)
pub fn xa_acr_compile_x64_obj_cli() -> Val {
    let av = xa_obj_cli_after_dd(sys_argv());
    let defaults = map_put(map_put(HashMap::new(), "target", "x86-64-linux-android"), "lib-prefix", "");
    let opts = xa_obj_cli_parse(av, defaults);
    let tgt = opts.get("target");
    let out_obj = opts.get("out-obj");
    let file_path = opts.get("file");
    let lib_p = (!opts.get("lib").is_none());
    let lib_pfx = opts.get("lib-prefix");
    let o2 = opts.get("o2");
    let _chk1 = if (stringp(out_obj) && (out_obj.len() > 0)) {
        true
    } else {
        panic!("{}", "xa-acr-compile-x64-obj-cli: missing --out-obj <path.o>")
    };
    let _chk2 = if (stringp(file_path) && (file_path.len() > 0)) {
        true
    } else {
        panic!("{}", "xa-acr-compile-x64-obj-cli: missing --file <path.aln>")
    };
    let _chk3 = if (!opts.get("lib-tc").is_none()) {
        panic!("{}", concat("Target error: --acr cannot be combined with --lib-tc=", opts.get("lib-tc")))
    } else {
        true
    };
    let _chk3w = if al_truthy(&(opts.get("win64-leaf-tier2"))) {
        panic!("{}", "Target error: --acr cannot be combined with --win64-leaf-tier2")
    } else {
        true
    };
    let forms = xa_obj_read_forms_loop(vec![file_path], None);
    xa_acr_obj_write_outputs(opts, out_obj, xa_acr_compile_x64_obj_td_fpc(forms, tgt, o2, true, lib_p, lib_pfx, xa_obj_main_nursery_bytes_td(opts.get("gc-size"), xa_tgt_lookup(tgt)), opts.get("fp-contract")))
}

/// Write an ACR object result (bytes . ffi) plus the optional --emit-header / --emit-modulemap outputs; returns out-obj.
// !caps: (!io !fs !try)
pub fn xa_acr_obj_write_outputs(opts: Val, out_obj: Val, res: Val) -> Val {
    let hdr = opts.get("emit-header");
    let mm = opts.get("emit-modulemap");
    let has_hdr = (stringp(hdr) && (hdr.len() > 0));
    let has_mm = (stringp(mm) && (mm.len() > 0));
    let ffi = tail(res);
    let pfx = (if stringp(opts.get("lib-prefix")) { opts.get("lib-prefix") } else { "" });
    let _mchk = if (al_truthy(&(has_mm)) && (!al_truthy(&(has_hdr)))) {
        panic!("{}", "acr-compile-obj: --emit-modulemap requires --emit-header <path>")
    } else {
        true
    };
    let hdr_text = if al_truthy(&(has_hdr)) {
        xa_ffi_emit_header_ext(
            (if pairp(ffi) { tail(ffi) } else { None }),
            (if pairp(ffi) { head(ffi) } else { None }),
            pfx
        )
    } else {
        None
    };
    let mm_text = if al_truthy(&(has_mm)) {
        xa_ffi_emit_modulemap(
            xa_obj_modmap_name(pfx, hdr),
            xa_obj_modmap_hdr_ref(mm, hdr, xa_obj_safe_cwd())
        )
    } else {
        None
    };
    if al_truthy(&(has_hdr)) {
        xa_obj_check_out_path_safe(hdr, "--emit-header");
    } else {
        true;
    }
    if al_truthy(&(has_mm)) {
        xa_obj_check_out_path_safe(mm, "--emit-modulemap");
    } else {
        true;
    }
    xa_obj_check_out_path_safe(out_obj, "--out-obj");
    if al_truthy(&(has_hdr)) {
        write_file(hdr, hdr_text);
    }
    if al_truthy(&(has_mm)) {
        write_file(mm, mm_text);
    }
    xa_obj_write_file(out_obj, head(res));
    out_obj
}

/// Compile user Alien forms with the preemptive ACR green-actor runtime at -O1 into a packed ELF64.
// !caps: (!jit !io !try)
pub fn xa_acr_compile_elf_packed(forms: Val) -> Val {
    xa_acr_compile_user_forms(forms, None, true, "all", None, None)
}

/// Compile user Alien forms with the preemptive ACR green-actor runtime at -O2 into a packed ELF64.
// !caps: (!jit !io !try)
pub fn xa_acr_compile_elf_o2_packed(forms: Val) -> Val {
    xa_acr_compile_user_forms(forms, true, true, "all", None, None)
}

/// Compile user Alien forms with the cooperative (no-preempt ablation) ACR runtime at -O1 into a packed ELF64.
// !caps: (!jit !io !try)
pub fn xa_acr_compile_elf_coop_packed(forms: Val) -> Val {
    xa_acr_compile_user_forms(forms, None, None, "all", None, None)
}

/// Options entry of the x86-64 ACR ELF build (the CLI uses it for `--caps`, `--check-contracts` and `-g`): `-O2`
/// (o2-p), preemption (nil for `--acr-coop`), `--acr-rt-qos` stamping, the capability spec (nil means "all"),
/// contract checks, and the `-g` source description of `xa-dwarf-elf-from-capture` (nil: packed image, else ELF bytes).
// !caps: (!jit !io !fs-ro !try)
pub fn xa_acr_compile_elf_opts(forms: Val, o2_p: Val, preempt_p: Val, rt_qos_p: Val, caps_str: Val, contracts: Val, dbg: Val) -> Val {
    let r = xa_acr_compile_user_forms((if al_truthy(&(rt_qos_p)) { xa_acr_rt_qos_stamp_forms(forms) } else { forms }), o2_p, preempt_p, (if stringp(caps_str) { caps_str } else { "all" }), contracts, (if dbg.is_none() { None } else { xa_dws_ctx(nth(1, dbg)) }));
    if dbg.is_none() {
        r
    } else if (vecp(r) && al_eq(al_at(r, 0), sym("xa-dwarf-capture"))) {
        xa_dwarf_elf_from_capture(r, dbg, None)
    } else {
        panic!("{}", "-g: internal error: the ACR x86-64 pipeline dropped the debug-info request");
    }
}

/// Print one self-test result line cleanly regardless of whether the check returned a string or value.
// local
// !caps: !io
fn xa_acr_c_show_selftest(res: Val) -> Val {
    print((if stringp(res) { res } else { res.to_string() }))
}

/// True when the quad right after (label lbl) in normalized .data xs holds exactly v.
pub fn xa_acr_c_quad_after_p(xs: Val, lbl: Val, v: Val) -> Val {
    if (xs.is_none() || tail(xs).is_none()) {
        None
    } else if ((head(head(xs)) == 0) && (nth(1, head(xs)) == lbl)) {
        ((head(head(tail(xs))) == 46) && (nth(1, head(tail(xs))) == v))
    } else {
        xa_acr_c_quad_after_p(tail(xs), lbl, v)
    }
}

/// Self-test the green-stack frame accounting behind the guard margin: pushes, `sub rsp, +k`, `add rsp, -k`,
/// `lea rsp, [rsp - k]`, `and rsp`, ignoring positive stack restores, running max, and fail-closed .data patching.
// !caps: (!try)
pub fn xa_acr_selftest_frame_guard() -> Val {
    let ir = vec![
        vec![0, "xfn_fg"],
        vec![70, 11, 504],
        vec![22, 4, 11],
        vec![5, "be", "rt_sb_stack_err"],
        vec![18, 5],
        vec![1, 5, 4],
        vec![20, 3],
        vec![18, 3],
        vec![20, 7],
        vec![12, 4, 4096],
        vec![11, 4, -64],
        vec![11, 4, 64],
        vec![14, 4, 4, -128],
        vec![14, 4, 4, 128],
        vec![31, 4, -16],
        vec![9, "rt_acr_poll"],
        vec![1, 4, 5],
        vec![19, 5],
        vec![21]
    ];
    let fb = xa_acr_c_frame_bytes(ir, 8);
    let mf = xa_acr_c_max_frame(xa_acr_c_max_frame(0, ir), vec![vec![21]]);
    let dn = xa_norm_insts(xa_acr_rt_data_ir());
    let pd = xa_acr_c_patch_max_frame(dn, 12345, None);
    let miss = xa_try(
        (|| {
            xa_acr_c_patch_max_frame(vec![vec![0, "acr_other"], vec![46, 0]], 1, None)
        })
    );
    if (!(fb == 4344)) {
        panic!("{}", concat("acr-frame-guard-selftest: frame bytes ", fb.to_string(), " != 4344"));
    } else if (!(mf == 4344)) {
        panic!("{}", concat("acr-frame-guard-selftest: max frame ", mf.to_string(), " != 4344"));
    } else if (!(al_truthy(&(xa_acr_c_quad_after_p(pd, "acr_max_frame", 12345))))) {
        panic!("{}", "acr-frame-guard-selftest: acr_max_frame was not patched");
    } else if (!(xa_list_len(pd) == xa_list_len(dn))) {
        panic!("{}", "acr-frame-guard-selftest: patch changed the .data length");
    } else if (vecp(miss) && al_eq(al_at(miss, 0), sym("ok"))) {
        panic!("{}", "acr-frame-guard-selftest: missing acr_max_frame label accepted");
    } else {
        "acr-frame-guard-selftest ok (frame=4344, patch + fail-closed)"
    }
}

/// True when normalized x86-64 IR contains a raw byte run starting with the GS segment prefix (0x65, the GS poll) or
/// FSGSBASE, or a `syscall` right after `mov eax, n` for n in nums.
// local
fn xa_acr_x64_ir_bad_android_p(ir: Val, nums: Val, prev: Val) -> Val {
    if ir.is_none() {
        None
    } else if al_truthy(&({
        let ins = head(ir);
        (
            (head(ins) == xa_op_id("ascii")) &&
            (
                stringp(nth(1, ins)) &&
                (
                    ((nth(1, ins)).len() > 0) &&
                    (
                        (al_at(nth(1, ins), 0) == 101) ||
                        (
                            ((nth(1, ins)).len() > 3) &&
                            (
                                (al_at(nth(1, ins), 0) == 243) &&
                                ((al_at(nth(1, ins), 2) == 15) && (al_at(nth(1, ins), 3) == 174))
                            )
                        )
                    )
                )
            )
        )
    })) {
        true
    } else if ((head(head(ir)) == xa_op_id("syscall")) &&
        pairp(prev) &&
        (head(prev) == xa_op_id("mov-ri")) &&
        (nth(1, prev) == 0) &&
        (!((member(nth(2, prev), nums)).is_none()))) {
        true
    } else {
        xa_acr_x64_ir_bad_android_p(tail(ir), nums, head(ir))
    }
}

/// Self-test the x86-64 Android (tc-r15) ACR manifest: it validates, its handwritten IR has zero %gs / FSGSBASE bytes
/// and zero arch_prctl / clone / clone3 / io_uring / epoll_pwait2 syscalls, and the Linux manifest keeps the GS poll.
// !caps: (!jit !io !try)
pub fn xa_acr_selftest_x64_android() -> Val {
    let man = xa_acr_c_full_manifest_r15(true);
    let vr = xa_acr_validate_manifest(man);
    let asm_r15 = xa_norm_insts(xa_acr_man_extra_asm_ir(man));
    let asm_lnx = xa_norm_insts(xa_acr_man_extra_asm_ir(xa_acr_c_full_manifest()));
    if (!al_truthy(&(xa_acr_ok_p(vr)))) {
        panic!("{}", concat("acr-x64-android-selftest: manifest failed: ", tail(vr)));
    } else if al_truthy(&(xa_acr_x64_ir_bad_android_p(asm_r15, vec![158, 56, 435, 425, 426, 427, 441], None))) {
        panic!("{}", "acr-x64-android-selftest: tc-r15 ACR IR touches %gs/FSGSBASE or issues a seccomp-blocked syscall");
    } else if (!(al_truthy(&(xa_acr_x64_ir_bad_android_p(asm_lnx, vec![158], None))))) {
        panic!("{}", "acr-x64-android-selftest: Linux ACR IR lost its GS poll / ARCH_SET_GS fallback (detector broken)");
    } else {
        "acr-x64-android-selftest ok (tc-r15 switch + poll, zero %gs / arch_prctl / blocked syscalls)"
    }
}

/// True when nested S-expression `form` contains a sublist equal to `needle` (bounded worklist scan, Stage-0 safe).
// local
fn xa_acr_c_form_has_sub_p(wl: Val, needle: Val) -> Val {
    if wl.is_none() {
        None
    } else if (head(wl) == needle) {
        true
    } else if pairp(head(wl)) {
        xa_acr_c_form_has_sub_p(cons(head(head(wl)), cons(tail(head(wl)), tail(wl))), needle)
    } else {
        xa_acr_c_form_has_sub_p(tail(wl), needle)
    }
}

/// Find named `(routine name ...)` form in `forms`, or nil.
// local
fn xa_acr_c_find_routine(forms: Val, name: Val) -> Val {
    if forms.is_none() {
        None
    } else if (pairp(head(forms)) &&
        (head(head(forms)).to_string() == "routine") &&
        (nth(1, head(forms)) == name)) {
        head(forms)
    } else {
        xa_acr_c_find_routine(tail(forms), name)
    }
}

/// Verify rt_acr_spawn and rt_acr_deliver_msg preserve the ql <= 2 Dekker StoreLoad + napping-peer wake trigger.
// local
fn xa_acr_c_check_dekker_peer_wake() -> Val {
    let rforms = xa_acr_man_rt_forms(xa_acr_rt_manifest());
    let sp = xa_acr_c_find_routine(rforms, "rt_acr_spawn_enqueue");
    let dl = xa_acr_c_find_routine(rforms, "rt_acr_deliver_msg");
    let ql_pat = vec![sym("<="), sym("ql"), 2];
    if (!((!sp.is_none()) &&
        (!dl.is_none()) &&
        al_truthy(&(xa_acr_c_form_has_sub_p(vec![sp], ql_pat))) &&
        al_truthy(&(xa_acr_c_form_has_sub_p(vec![dl], ql_pat))))) {
        panic!("{}", "acr-selftest: rt_acr_spawn_enqueue or rt_acr_deliver_msg missing (<= ql 2) Dekker/napping-peer wake gate");
    } else {
        true
    }
}

/// Run all ACR compiler self-tests (manifest validation, ASM signatures, runtime, dirty-io, reactor, pass,
/// par, green-stack frame-guard accounting, opt-in soft-real-time QoS, and the x86-64 Android tc-r15 manifest).
// !caps: (!jit !io !try)
pub fn xa_acr_selftest_all() -> Val {
    let _dk = xa_acr_c_check_dekker_peer_wake();
    let r1 = xa_acr_selftest_manifest();
    let _1 = xa_acr_c_show_selftest(r1);
    let r2 = xa_acr_selftest_asm_signature();
    let _2 = xa_acr_c_show_selftest(r2);
    let r3 = xa_acr_selftest_runtime();
    let _3 = xa_acr_c_show_selftest(r3);
    let r4 = xa_acr_selftest_dirty_io();
    let _4 = xa_acr_c_show_selftest(r4);
    let r5 = xa_acr_selftest_reactor();
    let _5 = xa_acr_c_show_selftest(r5);
    let r6 = xa_acr_selftest_pass();
    let _6 = xa_acr_c_show_selftest(r6);
    let r7 = xa_acr_selftest_par();
    let _7 = xa_acr_c_show_selftest(r7);
    let r8 = xa_acr_selftest_frame_guard();
    let _8 = xa_acr_c_show_selftest(r8);
    let r9 = xa_acr_selftest_rt_qos();
    let _9 = xa_acr_c_show_selftest(r9);
    let r10 = xa_acr_selftest_x64_android();
    let _10 = xa_acr_c_show_selftest(r10);
    "acr-selftest-all ok (10/10)"
}

