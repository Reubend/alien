// [Alien pure view (rust) | 180 fns, 0 structs | 10 effectful]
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

/// Compile each AIR-L function through the x86-64 backend as the shipped build does (peephole, normalize), returning
/// the reversed list of per-function instruction chunks.
pub fn xa_air_lean_code_loop(funcs: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, acc: Val) -> Val {
    if funcs.is_none() {
        acc
    } else {
        let afn = head(funcs);
        let res = xa_be_x64_compile_fn_opts(afn, fn_lbl_map, data_map, cmod, None, true);
        if al_truthy(&(xa_air_err_p(res))) {
            panic!("{}", tail(res));
        } else {
            let payload = tail(res);
            let new_cmod = nth(1, payload);
            let opt = xa_peephole_for_mod(nth(0, payload), new_cmod);
            xa_air_lean_code_loop(tail(funcs), fn_lbl_map, data_map, new_cmod, cons(xa_norm_insts(opt), acc))
        }
    }
}

/// Concatenate reversed per-function chunks into one forward instruction stream.
pub fn xa_air_lean_concat_rev(chunks: Val, acc: Val) -> Val {
    if chunks.is_none() {
        acc
    } else {
        xa_air_lean_concat_rev(tail(chunks), xa_append_fast(head(chunks), acc))
    }
}

/// Record every string operand of insts as a referenced name and every `(0 lbl)` as a defined label, returning
/// `(refs . defs)` sets (non-label strings such as condition codes are harmless extra references).
pub fn xa_air_lean_label_sets(insts: Val, refs: Val, defs: Val) -> Val {
    if insts.is_none() {
        cons(refs, defs)
    } else {
        let ins = head(insts);
        if ((head(ins) == 0) && stringp(nth(1, ins))) {
            xa_air_lean_label_sets(tail(insts), refs, xa_sb_put(nth(1, ins), true, defs))
        } else {
            xa_air_lean_label_sets(tail(insts), xa_air_lean_str_ops(tail(ins), refs), defs)
        }
    }
}

/// Add the string operands of one instruction to the reference set.
pub fn xa_air_lean_str_ops(ops: Val, refs: Val) -> Val {
    if ops.is_none() {
        refs
    } else if stringp(head(ops)) {
        xa_air_lean_str_ops(tail(ops), xa_sb_put(head(ops), true, refs))
    } else {
        xa_air_lean_str_ops(tail(ops), refs)
    }
}

/// Seed the label table with a distinct 16-byte-spaced address past the code region for every referenced name the
/// stream does not define (runtime routines, data and runtime-template labels), so external branches stay rel32.
pub fn xa_air_lean_seed_ext(names: Val, defs: Val, va: Val, tbl: Val) -> Val {
    if names.is_none() {
        tbl
    } else if al_truthy(&(xa_sb_has_p(head(names), defs))) {
        xa_air_lean_seed_ext(tail(names), defs, va, tbl)
    } else {
        xa_air_lean_seed_ext(tail(names), defs, al_wrap((va + 16)), xa_lbl_put(head(names), va, tbl))
    }
}

/// Lower forms through the shaken `air-m4b` x86-64 pipeline (`-O1` or `-O2`), relax the user code exactly like the
/// ELF writer, and render every MIR instruction as a Lean 4 `RawEncCheck` obligation (`.invalidOp` fails closed for
/// any opcode the model does not cover).
// !caps: (!jit !io !try)
pub fn xa_dump_air_lean_core(forms: Val, o2: Val) -> Val {
    let cmod0 = xa_air_prep_cmod_opts(forms, "all", true, None, true, o2, None, None, true);
    let top_fn = xa_air_pick_top_fn(xa_cmod_xcmfuns(cmod0), 0);
    let fn_lbl_map0 = xa_air_build_fn_lbl_map(cmod0, top_fn);
    let lr = xa_air_l_lower_mod_cmod_opts(cmod0, top_fn, vec!["module", true, None]);
    let hmod = (if al_truthy(&(xa_air_err_p(lr))) { panic!("{}", tail(lr)) } else { tail(lr) });
    let data_map = xa_air_build_data_map_loop(xa_air_mod_data(hmod), HashMap::new());
    let lmod = xa_air_opt_compile_hmod(None, hmod);
    let lfuncs = xa_air_mod_funcs(lmod);
    let fn_lbl_map = xa_air_reg_lifted_lams_loop(lfuncs, fn_lbl_map0, 0);
    let cmod0b = xa_air_emit_lam_clos(lfuncs, fn_lbl_map, top_fn, cmod0);
    let code = xa_air_lean_concat_rev(xa_air_lean_code_loop(lfuncs, fn_lbl_map, data_map, cmod0b, None), None);
    let sets = xa_air_lean_label_sets(code, HashMap::new(), HashMap::new());
    let seed = xa_air_lean_seed_ext(map_keys(head(sets)), tail(sets), 71303168, None);
    let rel = xa_relax_code_chunk(code, xa_elf_code_off(), 4194304, seed);
    let tbl = nth(1, rel);
    let __th_1 = None;
    let __th_2 = xa_lean_collect_ir_raw(nth(2, rel), xa_elf_code_off(), 4194304, tbl, __th_1);
    let __th_3 = reverse(__th_2);
    xa_lean_format_live_ir(__th_3)
}

/// Compile forms through AIR at `-O1` and write the generated Lean 4 live-IR verification module to `out-path`.
// !caps: (!fs-rw !jit !io !try)
pub fn xa_dump_air_lean_to(forms: Val, out_path: Val) -> Val {
    let src = xa_dump_air_lean_core(forms, None);
    let _ = write_file(out_path, src);
    "OK"
}

/// Compile forms through AIR at `-O2` and write the generated Lean 4 live-IR verification module to `out-path`.
// !caps: (!fs-rw !jit !io !try)
pub fn xa_dump_air_lean_o2_to(forms: Val, out_path: Val) -> Val {
    let src = xa_dump_air_lean_core(forms, true);
    let _ = write_file(out_path, src);
    "OK"
}

/// Sequentially compile AIR-L functions with hoisted GC and no-heap-regs facts, peephole-optimize, and stream into `sst`.
// local
fn xa_air_compile_fns_tgt_facts_loop(funcs: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, fast_ra_p: Val, sst: Val, target: Val, nogc_fns: Val, nhr_ctx: Val) -> Val {
    if funcs.is_none() {
        cons(cmod, sst)
    } else {
        let afn = head(funcs);
        let res = xa_be_x64_compile_fn_with_facts_nhr(
            afn,
            fn_lbl_map,
            data_map,
            cmod,
            fast_ra_p,
            (!xa_cmod_sandbox_p(cmod).is_none()),
            target,
            None,
            nogc_fns,
            nhr_ctx
        );
        if al_truthy(&(xa_air_err_p(res))) {
            panic!("{}", tail(res));
        } else {
            let payload = tail(res);
            let ir_list = nth(0, payload);
            let new_cmod = nth(1, payload);
            let opt = xa_peephole_for_mod(ir_list, new_cmod);
            let nsst = xa_stream_add_fn_ir(opt, 4194304, sst);
            xa_air_compile_fns_tgt_facts_loop(tail(funcs), fn_lbl_map, data_map, new_cmod, fast_ra_p, nsst, target, nogc_fns, nhr_ctx)
        }
    }
}

/// Sequentially compile AIR-L functions through the x86-64 AIR backend, peephole-optimize, and stream into `sst`.
pub fn xa_air_compile_fns_tgt_loop(funcs: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, fast_ra_p: Val, sst: Val, target: Val) -> Val {
    xa_air_compile_fns_tgt_facts_loop(funcs, fn_lbl_map, data_map, cmod, fast_ra_p, sst, target, xa_be_x64_compute_nogc_fns(funcs), xa_be_x64_mk_nhr_ctx(funcs, target))
}

/// Sequentially compile AIR-L functions using the default x86-64 RA target.
pub fn xa_air_compile_fns_loop(funcs: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, fast_ra_p: Val, sst: Val) -> Val {
    xa_air_compile_fns_tgt_loop(funcs, fn_lbl_map, data_map, cmod, fast_ra_p, sst, xa_air_ra_target_x64())
}

/// Worker inner loop compiling one slice of AIR-L functions into a chunk-relative x86-64 byte stream and label list.
pub fn xa_air_par_compile_chunk_loop(funcs: Val, fn_lbl_map: Val, data_map: Val, mod_: Val, fast_ra_p: Val, sst: Val, sdefs: Val, target: Val, nogc_fns: Val, nhr_ctx: Val) -> Val {
    if funcs.is_none() {
        vec![mod_, sst, sdefs]
    } else {
        let afn = head(funcs);
        let res = xa_be_x64_compile_fn_with_facts_nhr(
            afn,
            fn_lbl_map,
            data_map,
            mod_,
            fast_ra_p,
            (!xa_cmod_sandbox_p(mod_).is_none()),
            target,
            None,
            nogc_fns,
            nhr_ctx
        );
        if al_truthy(&(xa_air_err_p(res))) {
            panic!("{}", tail(res));
        } else {
            let payload = tail(res);
            let ir_list = nth(0, payload);
            let new_mod = nth(1, payload);
            let opt = if al_truthy(&(xa_cmod_sandbox_p(new_mod))) {
                xa_peephole_for_mod(ir_list, new_mod)
            } else {
                xa_peephole_o2(ir_list)
            };
            let streamed = xa_par_stream_fn(opt, sst, sdefs);
            let nsst = head(streamed);
            let nsdefs = tail(streamed);
            xa_air_par_compile_chunk_loop(tail(funcs), fn_lbl_map, data_map, xa_par_reset_code(new_mod), fast_ra_p, nsst, nsdefs, target, nogc_fns, nhr_ctx)
        }
    }
}

/// Parallel x86-64 AIR codegen worker producing a 16-byte-aligned packed `i64-vec` chunk, relocations, and interned literals.
pub fn xa_air_par_compile_chunk(task: Val) -> Val {
    let base_id = nth(0, task);
    let chunk_funcs = nth(1, task);
    let mod1b = nth(2, task);
    let fn_lbl_map = nth(3, task);
    let data_map = nth(4, task);
    let fast_ra_p = nth(5, task);
    let facts = nth(6, task);
    let nogc_fns = (if pairp(facts) { head(facts) } else { None });
    let nhr_ctx = (if pairp(facts) { tail(facts) } else { sym("local") });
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
        None,
        _dbg,
        xa_dws_dbg_worker(xa_cmod_xcmdbg(mod1b), base_id)
    );
    let target = xa_air_ra_target_x64();
    let res = xa_air_par_compile_chunk_loop(chunk_funcs, fn_lbl_map, data_map, m0, fast_ra_p, xa_stream_new(0, None), None, target, nogc_fns, nhr_ctx);
    let mf = head(res);
    let csst = nth(1, res);
    let sdefs = nth(2, res);
    let cpos0 = head(csst);
    let cpad = (if al_truthy(&(xa_cmod_o2_p(mf))) { xa_align32_pad(cpos0) } else { 0 });
    let cpos = al_wrap((cpos0 + cpad));
    let cacc = xa_push_nops(cpad, nth(2, csst));
    let packed = xa_par_pack_cacc(cacc, 0, None, None);
    vec![
        cpos,
        nth(0, packed),
        nth(1, packed),
        nth(2, packed),
        sdefs,
        xa_cmod_xcmcold(mf),
        xa_cmod_xcmsymord(mf),
        xa_cmod_xcmstrord(mf),
        xa_cmod_xcmbigord(mf),
        xa_cmod_xcmquos(mf),
        xa_cmod_xcmdata(mf),
        xa_cmod_xcmdbg(mf)
    ]
}

/// Deterministic round-robin bucket distributor for balanced parallel compilation chunks
pub fn xa_air_rr_deal_loop(items: Val, k: Val, nworkers: Val, bmap: Val) -> Val {
    if items.is_none() {
        bmap
    } else {
        let cur = xa_sb_get_val(k, bmap);
        let nbmap = xa_sb_put(k, cons(head(items), cur), bmap);
        let nk = al_wrap((k + 1));
        let nk2 = (if (nk >= nworkers) { 0 } else { nk });
        xa_air_rr_deal_loop(tail(items), nk2, nworkers, nbmap)
    }
}

/// Pack round-robin dealt worker buckets into a vector of parallel compile tasks with disjoint label-ID ranges.
pub fn xa_air_rr_build_chunks_loop(bmap: Val, k: Val, nworkers: Val, id0: Val, id_step: Val, a1: Val, a2: Val, a3: Val, a4: Val, a5: Val, acc: Val) -> Val {
    if (k >= nworkers) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let task = vec![(id0 + ((k + 1) * id_step)), reverse(xa_sb_get_val(k, bmap)), a1, a2, a3, a4, a5];
        xa_air_rr_build_chunks_loop(bmap, al_wrap((k + 1)), nworkers, id0, id_step, a1, a2, a3, a4, a5, cons(task, acc))
    }
}

/// Split a worklist round-robin across `nworkers` parallel compile tasks with non-overlapping label-ID blocks.
pub fn xa_air_split_chunks_rr(items: Val, nworkers: Val, id0: Val, id_step: Val, a1: Val, a2: Val, a3: Val, a4: Val, a5: Val) -> Val {
    let bmap = xa_air_rr_deal_loop(items, 0, nworkers, HashMap::new());
    xa_air_rr_build_chunks_loop(bmap, 0, nworkers, id0, id_step, a1, a2, a3, a4, a5, None)
}

/// Drop bulky `funs`, `tops`, and `typtbl` payloads from `cmod` before cloning it to parallel workers (when profiling is off).
pub fn xa_air_strip_cmod_worker(cmodp: Val, prof: Val) -> Val {
    if prof.is_none() {
        let m1 = xa_cmod_upd(cmodp, _funs, None, _tops, None);
        if xa_cmod_typtbl(m1).is_none() {
            m1
        } else {
            xa_cmod_set_typtbl(m1, None)
        }
    } else {
        cmodp
    }
}

/// Compile AIR-L functions via 8-way `pmap-vec` parallelism when `>= 48` non-sandbox functions exist, else sequentially.
pub fn xa_air_par_compile_fns(funcs: Val, mod_data: Val, labels: Val, data_map: Val, cmod: Val, fast_ra_p: Val, sst0: Val) -> Val {
    let n_air_fns = xa_list_len(funcs);
    let fn_lbl_map = xa_be_x64_fpx_label_map(labels);
    if ((n_air_fns >= 48) && xa_cmod_sandbox_p(cmod).is_none()) {
        let cmodp = xa_cmod_prereg_quote_dm(data_map, xa_air_preintern_data_loop(mod_data, cmod));
        let cmodw = xa_air_strip_cmod_worker(cmodp, xa_cmod_xcmprof(cmodp));
        let nworkers = 8;
        let id0 = xa_cmod_xcmid(cmodp);
        let tgt0 = xa_air_ra_target_x64();
        let facts = cons(xa_be_x64_compute_nogc_fns(funcs), xa_be_x64_mk_nhr_ctx(funcs, tgt0));
        let tasks = xa_air_split_chunks_rr(funcs, nworkers, id0, 10000000, cmodw, fn_lbl_map, data_map, fast_ra_p, facts);
        let res_vec = pmap_vec(xa_air_par_compile_chunk, tasks);
        let pos0 = head(sst0);
        let pad0 = xa_align32_pad(pos0);
        let pos0a = al_wrap((pos0 + pad0));
        let acc0a = xa_push_nops(pad0, nth(2, sst0));
        xa_par_merge_chunks_opts(
            res_vec,
            0,
            cmodp,
            4194304,
            pos0a,
            nth(1, sst0),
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
        xa_air_compile_fns_loop(funcs, fn_lbl_map, data_map, cmod, fast_ra_p, sst0)
    }
}

/// Compile one native runtime routine on the live path, keeping the module data it emits. It compiles against an empty
/// data list, then stacks its items on `mod`'s, so FP pool reuse stays routine-local and matches its runtime template.
pub fn xa_air_par_rt_compile_one(form: Val, target_s: Val, sigs: Val, fn_lbl_map: Val, data_map: Val, mod_: Val, target: Val, fpre: Val) -> Val {
    let afn = xa_be_x64_legalize_fpx(xa_air_rt_lower_routine_sigs(form, target_s, sigs), fpre, true);
    let old_data = xa_cmod_xcmdata(mod_);
    let wide = xa_be_x64_wide_abi_site(afn);
    let res = if al_truthy(&(wide)) {
        xa_air_err(concat("x64 runtime 256-bit vector crosses a function boundary: ", wide))
    } else {
        xa_be_x64_compile_fn_legalized(
            afn,
            fn_lbl_map,
            data_map,
            xa_cmod_upd(mod_, _data, None),
            None,
            (!xa_cmod_sandbox_p(mod_).is_none()),
            target,
            None,
            None,
            None,
            sym("local"),
            None
        )
    };
    if al_truthy(&(xa_air_err_p(res))) {
        panic!("{}", tail(res));
    } else {
        let payload = tail(res);
        let fn_mod = nth(1, payload);
        let new_mod = xa_cmod_upd(fn_mod, _data, xa_append_fast(xa_cmod_xcmdata(fn_mod), old_data));
        let ir = head(payload);
        let opt = if al_truthy(&(xa_cmod_sandbox_p(new_mod))) {
            xa_peephole_for_mod(ir, new_mod)
        } else {
            xa_peephole_o2(ir)
        };
        vec![opt, xa_par_reset_code(new_mod), afn]
    }
}

/// Emit one runtime chunk in the original round-robin order, linking the preassembled template of each routine that
/// has one (index from `xa-air-m4b-tmpl-index`). Both paths start routines with alignment directives on a 16-byte
/// boundary, so a single template layout reproduces the live bytes at any chunk position.
pub fn xa_air_par_rt_lower_compile_loop(rforms: Val, target_s: Val, sigs: Val, bclo_tbl: Val, fn_lbl_map: Val, data_map: Val, mod_: Val, sst: Val, sdefs: Val, target: Val, bacc: Val, tmpl: Val) -> Val {
    xa_air_par_rt_lower_compile_loop_fpre(rforms, target_s, sigs, bclo_tbl, fn_lbl_map, data_map, mod_, sst, sdefs, target, bacc, tmpl, xa_air_rt_fpre_table())
}

/// Share one precondition table across all routines in the worker rather than deriving it from a shard.
// local
fn xa_air_par_rt_lower_compile_loop_fpre(rforms: Val, target_s: Val, sigs: Val, bclo_tbl: Val, fn_lbl_map: Val, data_map: Val, mod_: Val, sst: Val, sdefs: Val, target: Val, bacc: Val, tmpl: Val, fpre: Val) -> Val {
    if rforms.is_none() {
        vec![mod_, sst, sdefs, reverse(bacc)]
    } else {
        let form = head(rforms);
        let start = if al_truthy(&(tmpl)) {
            xa_air_m4b_tmpl_find(tmpl, xa_air_rt_routine_name(form), mod_)
        } else {
            None
        };
        if start.is_none() {
            let res = xa_air_par_rt_compile_one(form, target_s, sigs, fn_lbl_map, data_map, mod_, target, fpre);
            let opt = head(res);
            let sst1 = xa_air_m4b_tmpl_align_ak(sst, xa_air_m4b_tmpl_align_kind(opt), mod_);
            let nsst = xa_stream_add_fn_ir(opt, 0, sst1);
            let nsdefs = xa_par_collect_str_defs(opt, nth(1, nsst), sdefs);
            let nbacc = if bclo_tbl.is_none() {
                bacc
            } else {
                cons(xa_air_rt_fn_bclo_list(nth(2, res), bclo_tbl), bacc)
            };
            xa_air_par_rt_lower_compile_loop_fpre(tail(rforms), target_s, sigs, bclo_tbl, fn_lbl_map, data_map, nth(1, res), nsst, nsdefs, target, nbacc, tmpl, fpre)
        } else {
            let res = xa_air_m4b_tmpl_link(tmpl, start, mod_, sst, sdefs);
            xa_air_par_rt_lower_compile_loop_fpre(tail(rforms), target_s, sigs, bclo_tbl, fn_lbl_map, data_map, head(res), nth(1, res), nth(2, res), target, (if bclo_tbl.is_none() { bacc } else { cons(nth(3, res), bacc) }), tmpl, fpre)
        }
    }
}

/// Parallel worker fusing runtime routine lowering with x86-64 codegen; returns the `xa-air-par-compile-chunk`
/// record plus a 12th element: the chunk's per-routine builtin-closure label lists (nil when not collected).
pub fn xa_air_par_rt_lower_compile_chunk(task: Val) -> Val {
    let base_id = nth(0, task);
    let chunk_rforms = nth(1, task);
    let mod1b = nth(2, task);
    let fn_lbl_map = nth(3, task);
    let data_map = nth(4, task);
    let sigs = nth(5, task);
    let opts = nth(6, task);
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
    let res = xa_air_par_rt_lower_compile_loop_fpre(chunk_rforms, nth(0, opts), sigs, nth(1, opts), fn_lbl_map, data_map, m0, xa_stream_new(0, None), None, target, None, nth(2, opts), nth(3, opts));
    let mf = nth(0, res);
    let csst = nth(1, res);
    let cpos0 = head(csst);
    let cpad = xa_align32_pad(cpos0);
    let cpos = al_wrap((cpos0 + cpad));
    let cacc = xa_push_nops(cpad, nth(2, csst));
    let packed = xa_par_pack_cacc(cacc, 0, None, None);
    vec![
        cpos,
        nth(0, packed),
        nth(1, packed),
        nth(2, packed),
        nth(2, res),
        xa_cmod_xcmcold(mf),
        xa_cmod_xcmsymord(mf),
        xa_cmod_xcmstrord(mf),
        xa_cmod_xcmbigord(mf),
        xa_cmod_xcmquos(mf),
        xa_cmod_xcmdata(mf),
        nth(3, res)
    ]
}

/// Re-interleaves the per-chunk lists (element 11 of each round-robin worker result) back into module order.
pub fn xa_air_rr_unchunk_loop(cvecs: Val, j: Val, n: Val, nworkers: Val, acc: Val) -> Val {
    if (j >= n) {
        reverse(acc)
    } else {
        xa_air_rr_unchunk_loop(cvecs, al_wrap((j + 1)), n, nworkers, cons(al_at(al_at(cvecs, al_mod(j, nworkers)), al_div(j, nworkers)), acc))
    }
}

/// Collects element 11 of every worker result as a vector per chunk (index = round-robin position).
pub fn xa_air_rr_chunk_vecs_loop(res_vec: Val, idx: Val, acc: Val) -> Val {
    if (idx >= res_vec.len()) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        xa_air_rr_chunk_vecs_loop(res_vec, al_wrap((idx + 1)), cons(xa_air_list_to_vec(nth(11, al_at(res_vec, idx))), acc))
    }
}

/// Scan forward to the next space delimiter (byte 32) or `end` without calling `string-find`.
pub fn xa_comp_tmpl_skip_to_sp(s: Val, i: Val, end: Val) -> Val {
    if ((i >= end) || (al_at(s, i) == 32)) {
        i
    } else {
        xa_comp_tmpl_skip_to_sp(s, al_wrap((i + 1)), end)
    }
}

/// Split line 0 of the template table into a label dictionary vector using inline byte scanning.
pub fn xa_comp_tmpl_words(s: Val, i: Val, end: Val, acc: Val) -> Val {
    if (i >= end) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let j = xa_comp_tmpl_skip_to_sp(s, i, end);
        xa_comp_tmpl_words(s, al_wrap((j + 1)), end, cons((&s[i..j] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc))
    }
}

/// Decode the final 0..7 bytes `[i, j)` of a template base64 code run, enforcing identical corruption checks.
pub fn xa_comp_tmpl_run_tail(lut: Val, s: Val, i: Val, j: Val, acc: Val) -> Val {
    let nc = al_wrap((j - i));
    if (nc == 0) {
        cons(0, acc)
    } else {
        let nb = (al_wrap((nc * 3)) >> 2);
        let w = xa_air_m4b_tmpl_wpart(lut, s, i, j, 0, 0);
        if ((nb == (al_wrap((al_wrap((nc - 1)) * 3)) >> 2)) ||
            (w >= al_wrap((1 << (al_wrap((nb * 8)) & 63))))) {
            xa_air_m4b_tmpl_corrupt()
        } else {
            cons(nb, cons((al_wrap((nb << 56)) | w), acc))
        }
    }
}

/// Single-pass base64 code-run decoder consuming 8 chars per step directly from `s` without pre-scanning for space.
pub fn xa_comp_tmpl_run_direct(lut: Val, s: Val, i: Val, end: Val, pos: Val, acc: Val) -> Val {
    if (al_wrap((i + 8)) <= end) {
        let v0 = al_at(lut, al_at(s, i));
        let v1 = al_at(lut, al_at(s, al_wrap((i + 1))));
        let v2 = al_at(lut, al_at(s, al_wrap((i + 2))));
        let v3 = al_at(lut, al_at(s, al_wrap((i + 3))));
        let v4 = al_at(lut, al_at(s, al_wrap((i + 4))));
        let v5 = al_at(lut, al_at(s, al_wrap((i + 5))));
        let v6 = al_at(lut, al_at(s, al_wrap((i + 6))));
        let v7 = al_at(lut, al_at(s, al_wrap((i + 7))));
        if ((v0 | (v1 | (v2 | (v3 | (v4 | (v5 | (v6 | v7))))))) <= 63) {
            let w = (432345564227567616 | (v0 | (al_wrap((v1 << 6)) | (al_wrap((v2 << 12)) | (al_wrap((v3 << 18)) | (al_wrap((v4 << 24)) | (al_wrap((v5 << 30)) | (al_wrap((v6 << 36)) | al_wrap((v7 << 42))))))))));
            xa_comp_tmpl_run_direct(lut, s, al_wrap((i + 8)), end, al_wrap((pos + 6)), cons(w, acc))
        } else {
            let j = xa_comp_tmpl_skip_to_sp(s, i, al_wrap((i + 8)));
            let rt = xa_comp_tmpl_run_tail(lut, s, i, j, acc);
            vec![al_wrap((j + 1)), al_wrap((pos + head(rt))), tail(rt)]
        }
    } else {
        let j = xa_comp_tmpl_skip_to_sp(s, i, end);
        let rt = xa_comp_tmpl_run_tail(lut, s, i, j, acc);
        vec![al_wrap((j + 1)), al_wrap((pos + head(rt))), tail(rt)]
    }
}

/// Decode line 1 reusable pool pieces in a single pass per piece into `(byte-len . fwd-words-list)` entries.
pub fn xa_comp_tmpl_pieces(lut: Val, s: Val, i: Val, end: Val, acc: Val) -> Val {
    if (i >= end) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let r = xa_comp_tmpl_run_direct(lut, s, i, end, 0, None);
        xa_comp_tmpl_pieces(lut, s, nth(0, r), end, cons(cons(nth(1, r), reverse(nth(2, r))), acc))
    }
}

/// Fast two-character base64 dictionary/pool index decoder with inline LUT checks.
// local
fn xa_comp_tmpl_idx2(lut: Val, s: Val, i: Val) -> Val {
    let a = al_at(lut, al_at(s, i));
    let b = al_at(lut, al_at(s, al_wrap((i + 1))));
    if ((a | b) > 63) {
        xa_air_m4b_tmpl_corrupt()
    } else {
        (a | al_wrap((b << 6)))
    }
}

/// Map each routine name in shard `shard` to its packed start, skipping `*` -O2 variant lines when `o2-p` is nil.
// local
fn xa_comp_tmpl_records(lut: Val, s: Val, i: Val, n: Val, dict_2: Val, shard: Val, o2_p: Val, acc: Val, acc2: Val) -> Val {
    if (i >= n) {
        cons(acc, acc2)
    } else {
        let eol = string_find(s, "\n", i);
        let o2 = (al_at(s, i) == 42);
        if (al_truthy(&(o2)) && (!al_truthy(&(o2_p)))) {
            if (eol < al_wrap((i + 4))) {
                xa_air_m4b_tmpl_corrupt()
            } else {
                xa_comp_tmpl_records(lut, s, al_wrap((eol + 1)), n, dict_2, shard, o2_p, acc, acc2)
            }
        } else {
            let st = (if al_truthy(&(o2)) { al_wrap((i + 1)) } else { i });
            if (eol < al_wrap((st + 3))) {
                xa_air_m4b_tmpl_corrupt()
            } else {
                let name = al_at(dict_2, xa_comp_tmpl_idx2(lut, s, st));
                let start = al_wrap((al_wrap((st << 4)) + shard));
                if al_truthy(&(o2)) {
                    xa_comp_tmpl_records(lut, s, al_wrap((eol + 1)), n, dict_2, shard, o2_p, acc, map_put(acc2, name, start))
                } else {
                    xa_comp_tmpl_records(lut, s, al_wrap((eol + 1)), n, dict_2, shard, o2_p, map_put(acc, name, start), acc2)
                }
            }
        }
    }
}

/// Fast template shard decoder supporting optional -O2 skipping (`o2-p`) and deferred pool decoding (`lazy-p`).
// local
fn xa_comp_tmpl_shard_opts(lut: Val, text: Val, shard: Val, o1: Val, o2: Val, fpre: Val, o2_p: Val, lazy_p: Val) -> Val {
    let n = text.len();
    if (n == 0) {
        vec![vec![text, vec![], vec![], -1], o1, o2, fpre]
    } else {
        let e1 = string_find(text, "\n", 0);
        let e2 = (if (e1 < 0) { -1 } else { string_find(text, "\n", al_wrap((e1 + 1))) });
        if ((e2 < 0) || (!(al_at(text, al_wrap((n - 1))) == 10))) {
            xa_air_m4b_tmpl_corrupt()
        } else {
            let lk = xa_air_m4b_tmpl_link_at(text, al_wrap((e2 + 1)), n);
            let r0 = (if (lk < 0) { al_wrap((e2 + 1)) } else { al_wrap((string_find(text, "\n", lk) + 1)) });
            let dict_2 = xa_comp_tmpl_words(text, 0, e1, None);
            let features = xa_air_m4b_tmpl_read_fpre(text, r0, n, fpre);
            let recs = xa_comp_tmpl_records(lut, text, head(features), n, dict_2, shard, o2_p, o1, o2);
            let pcs = if al_truthy(&(lazy_p)) {
                cons(al_wrap((e1 + 1)), e2)
            } else {
                xa_comp_tmpl_pieces(lut, text, al_wrap((e1 + 1)), e2, None)
            };
            vec![vec![text, dict_2, pcs, lk], head(recs), tail(recs), tail(features)]
        }
    }
}

/// Fast template shard decoder with the same record and feature metadata as the reference decoder.
pub fn xa_comp_tmpl_shard(lut: Val, text: Val, shard: Val, o1: Val, o2: Val, fpre: Val) -> Val {
    xa_comp_tmpl_shard_opts(lut, text, shard, o1, o2, fpre, true, None)
}

/// Parse shard tables in order using `o2-p` and `lazy-p` flags.
// local
fn xa_comp_tmpl_index_opts(lut: Val, texts: Val, shard: Val, subs: Val, o1: Val, o2: Val, fpre: Val, o2_p: Val, lazy_p: Val) -> Val {
    if texts.is_none() {
        vec![xa_air_list_to_vec(reverse(subs)), None, None, o1, lut, o2, fpre]
    } else if (shard >= xa_air_m4b_tmpl_max_shards()) {
        xa_air_m4b_tmpl_corrupt()
    } else {
        let r = xa_comp_tmpl_shard_opts(lut, head(texts), shard, o1, o2, fpre, o2_p, lazy_p);
        xa_comp_tmpl_index_opts(lut, tail(texts), al_wrap((shard + 1)), cons(head(r), subs), nth(1, r), nth(2, r), nth(3, r), o2_p, lazy_p)
    }
}

/// Parse the shard tables in order with the single-pass decoders, numbering them as the record starts encode them.
pub fn xa_comp_tmpl_index_loop(lut: Val, texts: Val, shard: Val, subs: Val, o1: Val, o2: Val, fpre: Val) -> Val {
    xa_comp_tmpl_index_opts(lut, texts, shard, subs, o1, o2, fpre, true, None)
}

/// Fast drop-in replacement for `xa-air-m4b-tmpl-index`, including the computed feature precondition set.
pub fn xa_comp_tmpl_index(texts: Val) -> Val {
    xa_comp_tmpl_index_opts(xa_air_m4b_tmpl_lut(255, None), texts, 0, None, HashMap::new(), HashMap::new(), HashMap::new(), true, None)
}

/// Lazy template index skipping -O2 variant indexing when `o2-p` is nil and deferring pool decoding until link time.
pub fn xa_comp_tmpl_index_fast(texts: Val, o2_p: Val) -> Val {
    xa_comp_tmpl_index_opts(xa_air_m4b_tmpl_lut(255, None), texts, 0, None, HashMap::new(), HashMap::new(), HashMap::new(), o2_p, true)
}

/// Collect `#XX` pool piece indices referenced in one template record `[i, end)` into `need` (or `'all` on malformed token).
// local
fn xa_comp_tmpl_scan_rec_pieces(lut: Val, s: Val, i: Val, end: Val, need: Val) -> Val {
    if (al_eq(need, sym("all")) || (i >= end)) {
        need
    } else {
        let p = string_find(s, " #", i);
        if ((p < 0) || (p >= end)) {
            need
        } else {
            let j = al_wrap((p + 4));
            if ((j <= end) && ((j == end) || (al_at(s, j) == 32))) {
                let a = al_at(lut, al_at(s, al_wrap((p + 2))));
                let b = al_at(lut, al_at(s, al_wrap((p + 3))));
                if ((a | b) > 63) {
                    sym("all")
                } else {
                    xa_comp_tmpl_scan_rec_pieces(lut, s, j, end, map_put(need, (a | al_wrap((b << 6))), true))
                }
            } else {
                sym("all")
            }
        }
    }
}

/// Scan all selected routine starts to build `shard -> piece-idx-set` of pool pieces actually referenced by this link.
// local
fn xa_comp_tmpl_scan_starts_pieces(starts: Val, subs: Val, lut: Val, need_m: Val) -> Val {
    if starts.is_none() {
        need_m
    } else {
        let st = head(starts);
        let sh = (st & 15);
        let sub = al_at(subs, sh);
        let pcs = al_at(sub, 2);
        if vecp(pcs) {
            xa_comp_tmpl_scan_starts_pieces(tail(starts), subs, lut, need_m)
        } else {
            let s = al_at(sub, 0);
            let off = (st >> 4);
            let end = string_find(s, "\n", off);
            let cur0 = need_m.get(sh);
            let cur = (if cur0.is_none() { HashMap::new() } else { cur0 });
            let nxt = xa_comp_tmpl_scan_rec_pieces(lut, s, off, end, cur);
            xa_comp_tmpl_scan_starts_pieces(tail(starts), subs, lut, map_put(need_m, sh, nxt))
        }
    }
}

/// Decode only pool pieces whose indices appear in `need` (or all when `need` is `'all`), skipping unused tokens in place.
// local
fn xa_comp_tmpl_pieces_sel(lut: Val, s: Val, i: Val, end: Val, need: Val, idx: Val, acc: Val) -> Val {
    if (i >= end) {
        xa_air_list_to_vec(reverse(acc))
    } else if (al_eq(need, sym("all")) || need.contains_key(idx)) {
        let r = xa_comp_tmpl_run_direct(lut, s, i, end, 0, None);
        xa_comp_tmpl_pieces_sel(lut, s, nth(0, r), end, need, al_wrap((idx + 1)), cons(cons(nth(1, r), reverse(nth(2, r))), acc))
    } else {
        let j = xa_comp_tmpl_skip_to_sp(s, i, end);
        xa_comp_tmpl_pieces_sel(lut, s, al_wrap((j + 1)), end, need, al_wrap((idx + 1)), cons(None, acc))
    }
}

/// Materialize deferred pool vectors across shards `k..n-1`, decoding only pieces needed by `need-m` (or all pieces when `need-m` is `'all`).
// local
fn xa_comp_tmpl_mat_subs(subs: Val, k: Val, n: Val, lut: Val, need_m: Val, acc: Val) -> Val {
    if (k >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let sub = al_at(subs, k);
        let pcs = al_at(sub, 2);
        if vecp(pcs) {
            xa_comp_tmpl_mat_subs(subs, al_wrap((k + 1)), n, lut, need_m, cons(sub, acc))
        } else {
            let need = (if al_eq(need_m, sym("all")) { sym("all") } else { need_m.get(k) });
            let pv = if (need.is_none() || ((!(al_eq(need, sym("all")))) && (need.len() == 0))) {
                vec![]
            } else {
                xa_comp_tmpl_pieces_sel(lut, al_at(sub, 0), head(pcs), tail(pcs), need, 0, None)
            };
            xa_comp_tmpl_mat_subs(subs, al_wrap((k + 1)), n, lut, need_m, cons(vec![al_at(sub, 0), al_at(sub, 1), pv, al_at(sub, 3)], acc))
        }
    }
}

/// Materialize every deferred pool shard eagerly so fallback paths calling `xa-air-m4b-tmpl-code` always see pool vectors.
// local
fn xa_comp_tmpl_materialize_all(index: Val) -> Val {
    let subs = al_at(index, 0);
    let n = subs.len();
    let lut = al_at(index, 4);
    if ((n > 0) && vecp(al_at(al_at(subs, 0), 2))) {
        index
    } else {
        vec![
            xa_comp_tmpl_mat_subs(subs, 0, n, lut, sym("all"), None),
            al_at(index, 1),
            al_at(index, 2),
            al_at(index, 3),
            lut,
            al_at(index, 5),
            al_at(index, 6)
        ]
    }
}

/// Materialize only the pool pieces referenced by `starts` into `index`, returning `index` unchanged when already eager.
pub fn xa_comp_tmpl_materialize_pieces(index: Val, starts: Val) -> Val {
    let subs = al_at(index, 0);
    let n = subs.len();
    let lut = al_at(index, 4);
    let need_m = xa_comp_tmpl_scan_starts_pieces(starts, subs, lut, HashMap::new());
    if (need_m.len() == 0) {
        if ((n > 0) && vecp(al_at(al_at(subs, 0), 2))) {
            index
        } else {
            vec![
                xa_comp_tmpl_mat_subs(subs, 0, n, lut, need_m, None),
                al_at(index, 1),
                al_at(index, 2),
                al_at(index, 3),
                lut,
                al_at(index, 5),
                al_at(index, 6)
            ]
        }
    } else {
        vec![
            xa_comp_tmpl_mat_subs(subs, 0, n, lut, need_m, None),
            al_at(index, 1),
            al_at(index, 2),
            al_at(index, 3),
            lut,
            al_at(index, 5),
            al_at(index, 6)
        ]
    }
}

/// Direct-streaming template label decoder inserting `(label -> vbase + pos + off)` straight into `gtbl`
/// (preserving first-definition precedence identically to `xa-par-shift-defs`).
// local
fn xa_comp_tmpl_defs_direct(lut: Val, s: Val, i: Val, end: Val, dict_2: Val, labels: Val, vbase: Val, pos: Val, gtbl: Val) -> Val {
    if ((i >= end) || (!(al_at(s, i) == 33))) {
        cons(i, gtbl)
    } else if (al_wrap((i + 3)) > end) {
        xa_air_m4b_tmpl_corrupt()
    } else {
        let j = xa_comp_tmpl_skip_to_sp(s, al_wrap((i + 3)), end);
        let g = al_at(dict_2, xa_comp_tmpl_idx2(lut, s, al_wrap((i + 1))));
        let label = if labels.is_none() {
            g
        } else {
            {
                let h = xa_sb_get_val(g, labels);
                if h.is_none() {
                    g
                } else {
                    h
                }
            }
        };
        let addr = al_wrap((vbase + al_wrap((pos + xa_air_m4b_tmpl_num(s, al_wrap((i + 3)), j)))));
        let gtbl1 = (if (xa_lbl_get_val(label, gtbl)).is_none() { xa_lbl_put(label, addr, gtbl) } else { gtbl });
        xa_comp_tmpl_defs_direct(lut, s, al_wrap((j + 1)), end, dict_2, labels, vbase, pos, gtbl1)
    }
}

/// Direct-streaming template code decoder emitting relocations `(label . vbase + next)` and packed bytes straight onto `acc`.
// local
fn xa_comp_tmpl_code_direct(lut: Val, s: Val, i: Val, end: Val, sdict: Val, pieces: Val, vbase: Val, pos: Val, labels: Val, acc: Val) -> Val {
    if (i >= end) {
        cons(pos, acc)
    } else {
        let c = al_at(s, i);
        if (c == 64) {
            let j = al_wrap((i + 3));
            if ((j <= end) && ((j == end) || (al_at(s, j) == 32))) {
                let g = al_at(sdict, xa_comp_tmpl_idx2(lut, s, al_wrap((i + 1))));
                let label = if labels.is_none() {
                    g
                } else {
                    {
                        let h = xa_sb_get_val(g, labels);
                        if h.is_none() {
                            g
                        } else {
                            h
                        }
                    }
                };
                let next = al_wrap((pos + 4));
                xa_comp_tmpl_code_direct(lut, s, al_wrap((j + 1)), end, sdict, pieces, vbase, next, labels, cons(cons(label, al_wrap((vbase + next))), acc))
            } else {
                xa_air_m4b_tmpl_corrupt()
            }
        } else if (c == 35) {
            let j = al_wrap((i + 3));
            if ((j <= end) && ((j == end) || (al_at(s, j) == 32))) {
                let piece = al_at(pieces, xa_comp_tmpl_idx2(lut, s, al_wrap((i + 1))));
                xa_comp_tmpl_code_direct(lut, s, al_wrap((j + 1)), end, sdict, pieces, vbase, al_wrap((pos + head(piece))), labels, xa_rev_prepend(tail(piece), acc))
            } else {
                xa_air_m4b_tmpl_corrupt()
            }
        } else {
            let r = xa_comp_tmpl_run_direct(lut, s, i, end, pos, acc);
            xa_comp_tmpl_code_direct(lut, s, nth(0, r), end, sdict, pieces, vbase, nth(1, r), labels, nth(2, r))
        }
    }
}

/// Direct-streaming template linker writing labels into `gtbl` and code directly onto `acc` (zero `xa-par-pack-cacc`).
// local
fn xa_comp_tmpl_link_direct(index: Val, start: Val, cur_id: Val, mod_: Val, vbase: Val, pos: Val, acc: Val, gtbl: Val) -> Val {
    let sub = al_at(al_at(index, 0), (start & 15));
    let s = al_at(sub, 0);
    let dict_2 = al_at(sub, 1);
    let pieces = al_at(sub, 2);
    let lut = al_at(index, 4);
    let off = (start >> 4);
    let end = string_find(s, "\n", off);
    let h = al_wrap((off + 3));
    let hend = xa_comp_tmpl_skip_to_sp(s, h, end);
    let kind = al_at(s, h);
    let i0 = xa_air_m4b_tmpl_skip_deps(s, al_wrap((hend + 1)), end);
    let c0 = (if (i0 < end) { al_at(s, i0) } else { 0 });
    let has_ev = ((c0 == 36) || ((c0 == 39) || (c0 == 38)));
    let ev = if al_truthy(&(has_ev)) {
        xa_air_m4b_tmpl_events(lut, s, i0, end, dict_2, 1, xa_air_m4b_cmod_set_id(mod_, cur_id), None)
    } else {
        None
    };
    let i1 = (if al_truthy(&(has_ev)) { head(ev) } else { i0 });
    let m0 = (if al_truthy(&(has_ev)) { nth(1, ev) } else { mod_ });
    let id1 = (if al_truthy(&(has_ev)) { xa_cmod_xcmid(m0) } else { cur_id });
    let labels = (if al_truthy(&(has_ev)) { nth(2, ev) } else { None });
    let next_id = (if al_truthy(&(has_ev)) { nth(3, ev) } else { 1 });
    let has_bc = ((i1 < end) && (al_at(s, i1) == 37));
    let bc = (if al_truthy(&(has_bc)) { xa_air_m4b_tmpl_bclos(lut, s, i1, end, dict_2, None) } else { None });
    let i2 = (if al_truthy(&(has_bc)) { head(bc) } else { i1 });
    let bclos = (if al_truthy(&(has_bc)) { tail(bc) } else { None });
    let pad = xa_air_m4b_rt_align_pad(kind, mod_, pos);
    let pos1 = al_wrap((pos + pad));
    let acc1 = (if (pad == 0) { acc } else { xa_push_nops_raw(pad, acc) });
    let df = xa_comp_tmpl_defs_direct(lut, s, i2, end, dict_2, labels, vbase, pos1, gtbl);
    let i3 = head(df);
    let has_dt = ((i3 < end) && (al_at(s, i3) == 46));
    let dt = if al_truthy(&(has_dt)) {
        xa_air_m4b_tmpl_data(lut, s, i3, end, dict_2, labels, m0)
    } else {
        None
    };
    let i4 = (if al_truthy(&(has_dt)) { head(dt) } else { i3 });
    let m1 = (if al_truthy(&(has_dt)) { tail(dt) } else { m0 });
    let code = xa_comp_tmpl_code_direct(lut, s, i4, end, dict_2, pieces, vbase, pos1, labels, acc1);
    let gap = al_wrap((xa_air_m4b_tmpl_num(s, al_wrap((h + 1)), hend) - next_id));
    if (gap < 0) {
        xa_air_m4b_tmpl_corrupt()
    } else {
        vec![al_wrap((id1 + gap)), m1, head(code), tail(code), tail(df), bclos]
    }
}

/// Link one bucket of template start offsets straight into `(pos acc gtbl)` without intermediate packing.
// local
fn xa_comp_rt_stream_chunk_loop(starts: Val, cur_id: Val, mod_: Val, vbase: Val, pos: Val, acc: Val, gtbl: Val, collect_bc_p: Val, bacc: Val, tmpl: Val) -> Val {
    if starts.is_none() {
        vec![
            mod_,
            pos,
            acc,
            gtbl,
            (if al_truthy(&(collect_bc_p)) { xa_air_list_to_vec(reverse(bacc)) } else { None })
        ]
    } else {
        let res = xa_comp_tmpl_link_direct(tmpl, head(starts), cur_id, mod_, vbase, pos, acc, gtbl);
        xa_comp_rt_stream_chunk_loop(tail(starts), nth(0, res), nth(1, res), vbase, nth(2, res), nth(3, res), nth(4, res), collect_bc_p, (if al_truthy(&(collect_bc_p)) { cons(nth(5, res), bacc) } else { bacc }), tmpl)
    }
}

/// Stream all `nworkers` round-robin template buckets directly into `(cmodp sst0)` in exact chunk order `0..nworkers-1`,
/// preserving bit-identical 16-byte chunk padding, label IDs, and module metadata with zero `xa-par-pack-cacc` copies.
// local
fn xa_comp_rt_stream_buckets(bmap: Val, k: Val, nworkers: Val, id0: Val, cmodp: Val, cmod_empty: Val, tmpl: Val, vbase: Val, pos: Val, gtbl: Val, acc: Val, cold: Val, syms: Val, symord: Val, strs: Val, strord: Val, bigs: Val, bigord: Val, quos: Val, data: Val, collect_bc_p: Val, bvecs: Val) -> Val {
    if (k >= nworkers) {
        let mod2 = xa_cmod_upd(
            cmodp,
            _code,
            None,
            _cold,
            cold,
            _id,
            (id0 + ((nworkers + 1) * 10000000)),
            _lams,
            None,
            _syms,
            syms,
            _symord,
            symord,
            _strs,
            strs,
            _strord,
            strord,
            _bigs,
            bigs,
            _bigord,
            bigord,
            _quos,
            quos,
            _data,
            data
        );
        vec![
            mod2,
            vec![pos, gtbl, acc],
            (if al_truthy(&(collect_bc_p)) { xa_air_list_to_vec(reverse(bvecs)) } else { None })
        ]
    } else {
        let base_id = (id0 + ((k + 1) * 10000000));
        let st = reverse(xa_sb_get_val(k, bmap));
        let r = xa_comp_rt_stream_chunk_loop(st, base_id, xa_air_m4b_cmod_set_id(cmod_empty, base_id), vbase, pos, acc, gtbl, collect_bc_p, None, tmpl);
        let mf = nth(0, r);
        let pos1 = nth(1, r);
        let cpad = xa_align32_pad(pos1);
        let pos2 = al_wrap((pos1 + cpad));
        let acc2 = xa_push_nops(cpad, nth(2, r));
        let csyms = xa_cmod_xcmsymord(mf);
        let cstrs = xa_cmod_xcmstrord(mf);
        let cbigs = xa_cmod_xcmbigord(mf);
        xa_comp_rt_stream_buckets(bmap, al_wrap((k + 1)), nworkers, id0, cmodp, cmod_empty, tmpl, vbase, pos2, nth(3, r), acc2, xa_append_fast(xa_cmod_xcmcold(mf), cold), (if csyms.is_none() { syms } else { xa_par_merge_intern_map(csyms, syms) }), xa_append_fast(csyms, symord), (if cstrs.is_none() { strs } else { xa_par_merge_intern_map(cstrs, strs) }), xa_append_fast(cstrs, strord), (if cbigs.is_none() { bigs } else { xa_par_merge_intern_map(cbigs, bigs) }), xa_append_fast(cbigs, bigord), xa_append_fast(xa_cmod_xcmquos(mf), quos), xa_append_fast(xa_cmod_xcmdata(mf), data), collect_bc_p, (if al_truthy(&(collect_bc_p)) { cons(nth(4, r), bvecs) } else { bvecs }))
    }
}

/// Fast template string-label definition decoder appending `(label . addr)` directly to `sdefs` (workers do not use `gtbl`).
pub fn xa_comp_tmpl_defs(lut: Val, s: Val, i: Val, end: Val, dict_2: Val, labels: Val, pos: Val, sdefs: Val) -> Val {
    if ((i >= end) || (!(al_at(s, i) == 33))) {
        cons(i, sdefs)
    } else if (al_wrap((i + 3)) > end) {
        xa_air_m4b_tmpl_corrupt()
    } else {
        let j = xa_comp_tmpl_skip_to_sp(s, al_wrap((i + 3)), end);
        let g = al_at(dict_2, xa_comp_tmpl_idx2(lut, s, al_wrap((i + 1))));
        let label = if labels.is_none() {
            g
        } else {
            {
                let h = xa_sb_get_val(g, labels);
                if h.is_none() {
                    g
                } else {
                    h
                }
            }
        };
        let addr = al_wrap((pos + xa_air_m4b_tmpl_num(s, al_wrap((i + 3)), j)));
        xa_comp_tmpl_defs(lut, s, al_wrap((j + 1)), end, dict_2, labels, pos, cons(cons(label, addr), sdefs))
    }
}

/// Fast template code decoder handling fixed-width `@XX`/`#XX` tokens and single-pass base64 runs with zero `string-find` calls.
pub fn xa_comp_tmpl_code(lut: Val, s: Val, i: Val, end: Val, sdict: Val, pieces: Val, pos: Val, labels: Val, acc: Val) -> Val {
    if (i >= end) {
        cons(pos, acc)
    } else {
        let c = al_at(s, i);
        if (c == 64) {
            let j = al_wrap((i + 3));
            if ((j <= end) && ((j == end) || (al_at(s, j) == 32))) {
                let g = al_at(sdict, xa_comp_tmpl_idx2(lut, s, al_wrap((i + 1))));
                let label = if labels.is_none() {
                    g
                } else {
                    {
                        let h = xa_sb_get_val(g, labels);
                        if h.is_none() {
                            g
                        } else {
                            h
                        }
                    }
                };
                let next = al_wrap((pos + 4));
                xa_comp_tmpl_code(lut, s, al_wrap((j + 1)), end, sdict, pieces, next, labels, cons(cons(label, next), acc))
            } else {
                xa_air_m4b_tmpl_corrupt()
            }
        } else if (c == 35) {
            let j = al_wrap((i + 3));
            if ((j <= end) && ((j == end) || (al_at(s, j) == 32))) {
                let piece = al_at(pieces, xa_comp_tmpl_idx2(lut, s, al_wrap((i + 1))));
                xa_comp_tmpl_code(lut, s, al_wrap((j + 1)), end, sdict, pieces, al_wrap((pos + head(piece))), labels, xa_rev_prepend(tail(piece), acc))
            } else {
                xa_air_m4b_tmpl_corrupt()
            }
        } else {
            let r = xa_comp_tmpl_run_direct(lut, s, i, end, pos, acc);
            xa_comp_tmpl_code(lut, s, nth(0, r), end, sdict, pieces, nth(1, r), labels, nth(2, r))
        }
    }
}

/// Fast bit-identical template linker for RT chunks, threading `cur-id`, `pos`, and `acc` directly without dead `gtbl` updates.
pub fn xa_comp_tmpl_link_fast(index: Val, start: Val, cur_id: Val, mod_: Val, pos: Val, acc: Val, sdefs: Val) -> Val {
    let sub = al_at(al_at(index, 0), (start & 15));
    let s = al_at(sub, 0);
    let dict_2 = al_at(sub, 1);
    let pieces = al_at(sub, 2);
    let lut = al_at(index, 4);
    let off = (start >> 4);
    let end = string_find(s, "\n", off);
    let h = al_wrap((off + 3));
    let hend = xa_comp_tmpl_skip_to_sp(s, h, end);
    let kind = al_at(s, h);
    let i0 = xa_air_m4b_tmpl_skip_deps(s, al_wrap((hend + 1)), end);
    let c0 = (if (i0 < end) { al_at(s, i0) } else { 0 });
    let has_ev = ((c0 == 36) || ((c0 == 39) || (c0 == 38)));
    let ev = if al_truthy(&(has_ev)) {
        xa_air_m4b_tmpl_events(lut, s, i0, end, dict_2, 1, xa_air_m4b_cmod_set_id(mod_, cur_id), None)
    } else {
        None
    };
    let i1 = (if al_truthy(&(has_ev)) { head(ev) } else { i0 });
    let m0 = (if al_truthy(&(has_ev)) { nth(1, ev) } else { mod_ });
    let id1 = (if al_truthy(&(has_ev)) { xa_cmod_xcmid(m0) } else { cur_id });
    let labels = (if al_truthy(&(has_ev)) { nth(2, ev) } else { None });
    let next_id = (if al_truthy(&(has_ev)) { nth(3, ev) } else { 1 });
    let has_bc = ((i1 < end) && (al_at(s, i1) == 37));
    let bc = (if al_truthy(&(has_bc)) { xa_air_m4b_tmpl_bclos(lut, s, i1, end, dict_2, None) } else { None });
    let i2 = (if al_truthy(&(has_bc)) { head(bc) } else { i1 });
    let bclos = (if al_truthy(&(has_bc)) { tail(bc) } else { None });
    let pad = xa_air_m4b_rt_align_pad(kind, mod_, pos);
    let pos1 = al_wrap((pos + pad));
    let acc1 = (if (pad == 0) { acc } else { xa_push_nops_raw(pad, acc) });
    let df = xa_comp_tmpl_defs(lut, s, i2, end, dict_2, labels, pos1, sdefs);
    let i3 = head(df);
    let has_dt = ((i3 < end) && (al_at(s, i3) == 46));
    let dt = if al_truthy(&(has_dt)) {
        xa_air_m4b_tmpl_data(lut, s, i3, end, dict_2, labels, m0)
    } else {
        None
    };
    let i4 = (if al_truthy(&(has_dt)) { head(dt) } else { i3 });
    let m1 = (if al_truthy(&(has_dt)) { tail(dt) } else { m0 });
    let code = xa_comp_tmpl_code(lut, s, i4, end, dict_2, pieces, pos1, labels, acc1);
    let gap = al_wrap((xa_air_m4b_tmpl_num(s, al_wrap((h + 1)), hend) - next_id));
    if (gap < 0) {
        xa_air_m4b_tmpl_corrupt()
    } else {
        vec![al_wrap((id1 + gap)), m1, head(code), tail(code), tail(df), bclos]
    }
}

/// Insert every alternate entry-point symbol from an `(entry name ...)` attribute into `acc`.
pub fn xa_comp_rt_reg_entry_key_names(names: Val, acc: Val) -> Val {
    if names.is_none() {
        acc
    } else {
        xa_comp_rt_reg_entry_key_names(tail(names), xa_sb_put(head(names).to_string(), true, acc))
    }
}

/// Record alternate `(entry name ...)` labels from routine attributes as `name -> t` keys without allocating descriptor tuples.
pub fn xa_comp_rt_reg_alias_keys(attrs: Val, acc: Val) -> Val {
    if attrs.is_none() {
        acc
    } else {
        let it = head(attrs);
        if (pairp(it) && (head(it).to_string() == "entry")) {
            xa_comp_rt_reg_alias_keys(tail(attrs), xa_comp_rt_reg_entry_key_names(tail(it), acc))
        } else {
            xa_comp_rt_reg_alias_keys(tail(attrs), acc)
        }
    }
}

/// Single-pass walk over `xa-air-rt-full-merged-forms` extracting `(data rforms key-map)` without scanning `sigs` or arities.
pub fn xa_comp_rt_full_fast_loop(forms: Val, data_rev: Val, rforms_rev: Val, key_m: Val) -> Val {
    if forms.is_none() {
        vec![reverse(data_rev), reverse(rforms_rev), xa_air_rt_add_tramp_lbls(key_m)]
    } else {
        let f = head(forms);
        if (pairp(f) && (xa_air_rt_kw_str(head(f)) == "data")) {
            let dr = xa_air_parse_data(f);
            if al_truthy(&(xa_air_err_p(dr))) {
                panic!("{}", tail(dr));
            } else {
                xa_comp_rt_full_fast_loop(tail(forms), cons(tail(dr), data_rev), rforms_rev, key_m)
            }
        } else if (pairp(f) && (xa_air_rt_kw_str(head(f)) == "routine")) {
            let hdr = xa_air_rt_parse_routine_hdr(f);
            let nm = nth(0, hdr);
            let km1 = xa_comp_rt_reg_alias_keys(nth(3, hdr), xa_sb_put(nm, true, key_m));
            xa_comp_rt_full_fast_loop(tail(forms), data_rev, cons(f, rforms_rev), km1)
        } else {
            panic!("{}", "xa-air-rt: unknown module form");
        }
    }
}

/// Fast replacement for `xa-air-rt-full-raw-and-lbl-map` returning `(data rforms nil key-map)` in one pass (sigs lazy).
pub fn xa_comp_rt_full_fast() -> Val {
    let r = xa_comp_rt_full_fast_loop(xa_air_rt_full_merged_forms(), None, None, HashMap::new());
    vec![nth(0, r), nth(1, r), None, nth(2, r)]
}

/// Resolve every routine (a raw form, or the name a template-selected runtime carries) to its template byte offset;
/// returns nil if any routine lacks a template.
pub fn xa_comp_rt_tmpl_starts(rforms: Val, tmpl: Val, mod_: Val, acc: Val) -> Val {
    if rforms.is_none() {
        reverse(acc)
    } else {
        let f = head(rforms);
        let st = xa_air_m4b_tmpl_find(tmpl, (if stringp(f) { f } else { xa_air_rt_routine_name(f) }), mod_);
        if st.is_none() {
            None
        } else {
            xa_comp_rt_tmpl_starts(tail(rforms), tmpl, mod_, cons(st, acc))
        }
    }
}

/// Link one slice of pre-resolved template start offsets into `(mod (pos nil acc) sdefs bclos)` without dead `gtbl` work.
pub fn xa_comp_rt_tmpl_chunk_loop(starts: Val, cur_id: Val, mod_: Val, pos: Val, acc: Val, sdefs: Val, collect_bc_p: Val, bacc: Val, tmpl: Val) -> Val {
    if starts.is_none() {
        vec![
            xa_air_m4b_cmod_set_id(mod_, cur_id),
            vec![pos, None, acc],
            sdefs,
            (if al_truthy(&(collect_bc_p)) { reverse(bacc) } else { None })
        ]
    } else {
        let res = xa_comp_tmpl_link_fast(tmpl, head(starts), cur_id, mod_, pos, acc, sdefs);
        xa_comp_rt_tmpl_chunk_loop(tail(starts), nth(0, res), nth(1, res), nth(2, res), nth(3, res), nth(4, res), collect_bc_p, (if al_truthy(&(collect_bc_p)) { cons(nth(5, res), bacc) } else { bacc }), tmpl)
    }
}

/// Lean parallel worker linking a chunk of pre-resolved runtime template offsets into a packed 12-element chunk record.
pub fn xa_comp_rt_par_tmpl_chunk(task: Val) -> Val {
    let base_id = nth(0, task);
    let chunk_starts = nth(1, task);
    let mod1b = nth(2, task);
    let tmpl = nth(3, task);
    let collect_bc_p = nth(4, task);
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
    let res = xa_comp_rt_tmpl_chunk_loop(chunk_starts, base_id, m0, 0, None, None, collect_bc_p, None, tmpl);
    let mf = nth(0, res);
    let csst = nth(1, res);
    let cpos0 = head(csst);
    let cpad = xa_align32_pad(cpos0);
    let cpos = al_wrap((cpos0 + cpad));
    let cacc = xa_push_nops(cpad, nth(2, csst));
    let packed = xa_par_pack_cacc(cacc, 0, None, None);
    vec![
        cpos,
        nth(0, packed),
        nth(1, packed),
        nth(2, packed),
        nth(2, res),
        xa_cmod_xcmcold(mf),
        xa_cmod_xcmsymord(mf),
        xa_cmod_xcmstrord(mf),
        xa_cmod_xcmbigord(mf),
        xa_cmod_xcmquos(mf),
        xa_cmod_xcmdata(mf),
        nth(3, res)
    ]
}

/// Filter raw `(data lbl kind payload)` forms against `visited` (and optional `pal-m`), parsing only live records.
// local
fn xa_comp_rt_live_from_forms(forms: Val, pal_m: Val, visited: Val, check_ffi_p: Val, acc: Val, em: Val) -> Val {
    if forms.is_none() {
        cons(acc, em)
    } else {
        let f = head(forms);
        let lbl = (if (pairp(f) && pairp(tail(f))) { head(tail(f)) } else { None });
        if (stringp(lbl) &&
            visited.contains_key(lbl) &&
            (pal_m.is_none() || (!pal_m.contains_key(lbl))) &&
            ((!al_truthy(&(check_ffi_p))) ||
                (!al_truthy(&(xa_air_rt_pal_ffi_str_p(lbl)))) ||
                visited.contains_key("rt_ffi_trap_msg"))) {
            let dr = xa_air_parse_data(f);
            if al_truthy(&(xa_air_err_p(dr))) {
                panic!("{}", tail(dr));
            } else {
                xa_comp_rt_live_from_forms(tail(forms), pal_m, visited, check_ffi_p, cons(tail(dr), acc), map_put(em, lbl, true))
            }
        } else {
            xa_comp_rt_live_from_forms(tail(forms), pal_m, visited, check_ffi_p, acc, em)
        }
    }
}

/// Append a parsed `(lbl kind payload)` record onto `(acc . em)` when `lbl` is live in `visited`.
// local
fn xa_comp_rt_add_raw(lbl: Val, payload: Val, visited: Val, acc: Val, em: Val) -> Val {
    if visited.contains_key(lbl) {
        let dr = xa_air_parse_data(vec![sym("data"), lbl, "raw", payload]);
        if al_truthy(&(xa_air_err_p(dr))) {
            panic!("{}", tail(dr));
        } else {
            cons(cons(tail(dr), acc), map_put(em, lbl, true))
        }
    } else {
        cons(acc, em)
    }
}

/// Scan `visited` keys once to collect `rt_d_*` labels and compute a bitmask of active optional runtime data groups.
// local
fn xa_comp_rt_scan_visited(ks: Val, gmask: Val, rtds: Val) -> Val {
    if ks.is_none() {
        cons(gmask, rtds)
    } else {
        let k = head(ks);
        if (!stringp(k)) {
            xa_comp_rt_scan_visited(tail(ks), gmask, rtds)
        } else if (k == "rt_ffi_trap_msg") {
            xa_comp_rt_scan_visited(tail(ks), (gmask | 32), rtds)
        } else if al_truthy(&(string_eq_at(k, 0, "rt_d_"))) {
            let m1 = (if (al_truthy(&(string_eq_at(k, 5, "w1n_"))) ||
                al_truthy(&(string_eq_at(k, 5, "ryu_"))) ||
                (k == "rt_d_digits100") ||
                (k == "rt_d_f64_pow10") ||
                (k == "rt_d_zero_str") ||
                (k == "rt_d_nan") ||
                (k == "rt_d_inf") ||
                (k == "rt_d_neg_inf") ||
                (k == "rt_d_pos_zero") ||
                (k == "rt_d_neg_zero") ||
                (k == "rt_d_msg_f64_int") ||
                (k == "rt_d_msg_bits_f64")) { (gmask | 1) } else { (if al_truthy(&(string_eq_at(k, 5, "w1s_"))) { (gmask | 2) } else { (if al_truthy(&(string_eq_at(k, 5, "w1f_"))) { (gmask | 4) } else { (if al_truthy(&(string_eq_at(k, 5, "w1u_"))) { (gmask | 8) } else { (if al_truthy(&(string_eq_at(k, 5, "w2p_"))) { (gmask | 16) } else { gmask }) }) }) }) });
            xa_comp_rt_scan_visited(tail(ks), m1, cons(k, rtds))
        } else {
            xa_comp_rt_scan_visited(tail(ks), gmask, rtds)
        }
    }
}

/// Materialize only the live `w1n` numeric runtime data records in exact `xa-air-rt-w1n-data` order.
// local
fn xa_comp_rt_live_w1n(visited: Val, acc: Val, em: Val) -> Val {
    let s0 = xa_comp_rt_live_from_forms(vec![
        vec![
            sym("data"),
            "rt_d_msg_f64_int",
            "string",
            "f64->int: value is NaN, infinite, or outside the 64-bit integer range\n"
        ],
        vec![
            sym("data"),
            "rt_d_msg_bits_f64",
            "string",
            "bits->f64 expects an integer from 0 to 18446744073709551615\n"
        ],
        vec![sym("data"), "rt_d_nan", "string", "nan"],
        vec![sym("data"), "rt_d_inf", "string", "inf"],
        vec![sym("data"), "rt_d_neg_inf", "string", "-inf"],
        vec![sym("data"), "rt_d_pos_zero", "string", "0.0"],
        vec![sym("data"), "rt_d_neg_zero", "string", "-0.0"],
        vec![sym("data"), "rt_d_zero_str", "string", "0"],
        vec![sym("data"), "rt_d_w1n_sb_mem", "string", "Sandbox memory limit exceeded"],
        vec![
            sym("data"),
            "rt_d_digits100",
            "string",
            "00010203040506070809101112131415161718192021222324252627282930313233343536373839404142434445464748495051525354555657585960616263646566676869707172737475767778798081828384858687888990919293949596979899"
        ]
    ], None, visited, None, acc, em);
    let s1 = if visited.contains_key("rt_d_w1n_i100_strs") {
        xa_comp_rt_add_raw("rt_d_w1n_i100_strs", xa_air_rt_w1n_i100_strs_rev(99, None), visited, head(s0), tail(s0))
    } else {
        s0
    };
    let s2 = if visited.contains_key("rt_d_f64_pow10") {
        xa_comp_rt_add_raw("rt_d_f64_pow10", xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_f64_pow10_list(), None), visited, head(s1), tail(s1))
    } else {
        s1
    };
    let s3 = if visited.contains_key("rt_d_w1n_ryu_hot_pos") {
        xa_comp_rt_add_raw("rt_d_w1n_ryu_hot_pos", xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_ryu_hot(0, 1, 1, None, None), None), visited, head(s2), tail(s2))
    } else {
        s2
    };
    let s4 = if visited.contains_key("rt_d_w1n_ryu_hot_inv") {
        xa_comp_rt_add_raw("rt_d_w1n_ryu_hot_inv", xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_ryu_hot(0, 1, 1, true, None), None), visited, head(s3), tail(s3))
    } else {
        s3
    };
    let s5 = if visited.contains_key("rt_d_ryu_pow10_u64") {
        xa_comp_rt_add_raw("rt_d_ryu_pow10_u64", xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_pow10_u64_list(), None), visited, head(s4), tail(s4))
    } else {
        s4
    };
    let s6 = if visited.contains_key("rt_d_w1n_p5div") {
        xa_comp_rt_add_raw("rt_d_w1n_p5div", xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_p5div_list(0, 1, 1, None), None), visited, head(s5), tail(s5))
    } else {
        s5
    };
    let s7 = if visited.contains_key("rt_d_ryu_p5") {
        xa_comp_rt_add_raw("rt_d_ryu_p5", xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_p5_list_loop(26, 1, None), None), visited, head(s6), tail(s6))
    } else {
        s6
    };
    let s8 = if visited.contains_key("rt_d_ryu_bsp") {
        xa_comp_rt_add_raw("rt_d_ryu_bsp", xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_ryu_bsp_list(), None), visited, head(s7), tail(s7))
    } else {
        s7
    };
    let s9 = if visited.contains_key("rt_d_ryu_binv") {
        xa_comp_rt_add_raw("rt_d_ryu_binv", xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_ryu_binv_list(), None), visited, head(s8), tail(s8))
    } else {
        s8
    };
    let s10 = if visited.contains_key("rt_d_ryu_csp") {
        xa_comp_rt_add_raw("rt_d_ryu_csp", xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_ryu_csp_list(), None), visited, head(s9), tail(s9))
    } else {
        s9
    };
    if visited.contains_key("rt_d_ryu_cinv") {
        xa_comp_rt_add_raw("rt_d_ryu_cinv", xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_ryu_cinv_list(), None), visited, head(s10), tail(s10))
    } else {
        s10
    }
}

/// Materialize only the live `w1d` primary raw tables in exact `xa-air-rt-w1d-data` order.
// local
fn xa_comp_rt_live_w1d_raws(visited: Val, acc: Val, em: Val) -> Val {
    let s0 = if visited.contains_key("rt_d_empty_map_raw") {
        xa_comp_rt_add_raw("rt_d_empty_map_raw", vec![168, 24, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0], visited, acc, em)
    } else {
        cons(acc, em)
    };
    let s1 = if visited.contains_key("rt_d_byte_strs") {
        xa_comp_rt_add_raw("rt_d_byte_strs", xa_air_rt_w1d_byte_strs_rev(255, None), visited, head(s0), tail(s0))
    } else {
        s0
    };
    let s2 = if visited.contains_key("rt_d_sha_h0") {
        xa_comp_rt_add_raw("rt_d_sha_h0", xa_air_rt_w1d_u32s_to_le(vec![1779033703, 3144134277, 1013904242, 2773480762, 1359893119, 2600822924, 528734635, 1541459225]), visited, head(s1), tail(s1))
    } else {
        s1
    };
    let s3 = if visited.contains_key("rt_d_sha_k") {
        xa_comp_rt_add_raw("rt_d_sha_k", xa_air_rt_w1d_u32s_to_le(xa_rt_act_sha_k_list()), visited, head(s2), tail(s2))
    } else {
        s2
    };
    let s4 = if visited.contains_key("rt_d_sha_k64") {
        xa_comp_rt_add_raw("rt_d_sha_k64", xa_air_rt_w1d_u32s_to_u64_le(xa_rt_act_sha_k_list()), visited, head(s3), tail(s3))
    } else {
        s3
    };
    let s5 = if visited.contains_key("rt_d_lut_ws") {
        xa_comp_rt_add_raw("rt_d_lut_ws", xa_air_rt_w1d_lut256_rev(255, vec![9, 10, 13, 32], None), visited, head(s4), tail(s4))
    } else {
        s4
    };
    let s6 = if visited.contains_key("rt_d_lut_delim") {
        xa_comp_rt_add_raw("rt_d_lut_delim", xa_air_rt_w1d_lut256_rev(255, vec![9, 10, 13, 32, 34, 39, 40, 41, 44, 59, 96], None), visited, head(s5), tail(s5))
    } else {
        s5
    };
    let s7 = if visited.contains_key("rt_d_simd_ws") {
        xa_comp_rt_add_raw("rt_d_simd_ws", xa_air_rt_w1d_splats32_rev(vec![32, 13, 10, 9], None), visited, head(s6), tail(s6))
    } else {
        s6
    };
    let s8 = if visited.contains_key("rt_d_simd_hmask") {
        xa_comp_rt_add_raw("rt_d_simd_hmask", xa_air_rt_w1d_hmask_rev(32, None), visited, head(s7), tail(s7))
    } else {
        s7
    };
    let s9 = if visited.contains_key("rt_d_simd_delim") {
        xa_comp_rt_add_raw("rt_d_simd_delim", xa_air_rt_w1d_splats32_rev(vec![96, 59, 44, 41, 40, 39, 34, 32, 13, 10, 9], None), visited, head(s8), tail(s8))
    } else {
        s8
    };
    let s10 = if visited.contains_key("rt_d_simd_atom_k") {
        xa_comp_rt_add_raw("rt_d_simd_atom_k", xa_air_rt_w1d_splats32_rev(vec![96, 59, 211], None), visited, head(s9), tail(s9))
    } else {
        s9
    };
    let s11 = if visited.contains_key("rt_d_bit32") {
        xa_comp_rt_add_raw("rt_d_bit32", xa_air_rt_w1d_u32s_to_le(
            vec![
                1,
                2,
                4,
                8,
                16,
                32,
                64,
                128,
                256,
                512,
                1024,
                2048,
                4096,
                8192,
                16384,
                32768,
                65536,
                131072,
                262144,
                524288,
                1048576,
                2097152,
                4194304,
                8388608,
                16777216,
                33554432,
                67108864,
                134217728,
                268435456,
                536870912,
                1073741824,
                2147483648
            ]
        ), visited, head(s10), tail(s10))
    } else {
        s10
    };
    let s12 = if visited.contains_key("rt_d_hmac_consts") {
        xa_comp_rt_add_raw("rt_d_hmac_consts", vec![
            54,
            54,
            54,
            54,
            54,
            54,
            54,
            54,
            54,
            54,
            54,
            54,
            54,
            54,
            54,
            54,
            92,
            92,
            92,
            92,
            92,
            92,
            92,
            92,
            92,
            92,
            92,
            92,
            92,
            92,
            92,
            92,
            128,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            3,
            0
        ], visited, head(s11), tail(s11))
    } else {
        s11
    };
    let s13 = if visited.contains_key("rt_d_crc32c_s8") {
        xa_comp_rt_add_raw("rt_d_crc32c_s8", xa_air_rt_w1d_crc32c_s8_bytes(), visited, head(s12), tail(s12))
    } else {
        s12
    };
    if visited.contains_key("rt_d_mask8_idx") {
        xa_comp_rt_add_raw("rt_d_mask8_idx", xa_air_rt_w1d_mask8_bytes(), visited, head(s13), tail(s13))
    } else {
        s13
    }
}

/// Materialize only the live `w1d` crypto/html sub-group data records in exact `xa-air-rt-w1d-data` order.
// local
fn xa_comp_rt_live_w1d_subs(visited: Val, acc: Val, em: Val) -> Val {
    let s0 = if visited.contains_key("rt_d_simd_html") {
        xa_comp_rt_live_from_forms(xa_air_rt_w1d_html_data(), None, visited, None, acc, em)
    } else {
        cons(acc, em)
    };
    let s1 = xa_comp_rt_live_from_forms(vec![
        vec![sym("data"), "rt_d_aead_hw_flags", "raw", vec![0, 0, 0, 0, 0, 0, 0, 0]],
        vec![sym("data"), "rt_d_aead_bad_key", "string", "AEAD: invalid key length\n"],
        vec![sym("data"), "rt_d_aead_bad_nonce", "string", "AEAD: invalid nonce length\n"],
        vec![sym("data"), "rt_d_aead_bad_blk", "string", "AES-128-ECB: block must be 16 bytes\n"],
        vec![sym("data"), "rt_d_aes256_ecb_bad_key", "string", "AES-256-ECB: key must be 32 bytes\n"],
        vec![sym("data"), "rt_d_aes256_ecb_bad_blk", "string", "AES-256-ECB: block must be 16 bytes\n"],
        vec![
            sym("data"),
            "rt_d_aes128_dec_bad_key",
            "string",
            "AES-128-ECB-decrypt: key must be 16 bytes\n"
        ],
        vec![
            sym("data"),
            "rt_d_aes128_dec_bad_blk",
            "string",
            "AES-128-ECB-decrypt: block must be 16 bytes\n"
        ],
        vec![
            sym("data"),
            "rt_d_aes256_dec_bad_key",
            "string",
            "AES-256-ECB-decrypt: key must be 32 bytes\n"
        ],
        vec![
            sym("data"),
            "rt_d_aes256_dec_bad_blk",
            "string",
            "AES-256-ECB-decrypt: block must be 16 bytes\n"
        ],
        vec![sym("data"), "rt_d_aes128_cbc_bad_key", "string", "AES-128-CBC-MAC: key must be 16 bytes\n"],
        vec![sym("data"), "rt_d_aes128_cbc_bad_iv", "string", "AES-128-CBC-MAC: iv must be 16 bytes\n"],
        vec![
            sym("data"),
            "rt_d_aes128_cbc_bad_blks",
            "string",
            "AES-128-CBC-MAC: blocks length must be a multiple of 16 bytes\n"
        ],
        vec![sym("data"), "rt_d_aes128_ctr_bad_key", "string", "AES-128-CTR32BE: key must be 16 bytes\n"],
        vec![sym("data"), "rt_d_aes128_ctr_bad_iv", "string", "AES-128-CTR32BE: iv must be 16 bytes\n"],
        vec![
            sym("data"),
            "rt_d_aead_too_long",
            "string",
            "AEAD: plaintext exceeds the per-nonce length limit\n"
        ],
        vec![
            sym("data"),
            "rt_d_aes_rcon",
            "raw",
            vec![1, 2, 4, 8, 16, 32, 64, 128, 27, 54, 0, 0, 0, 0, 0, 0]
        ]
    ], None, visited, None, head(s0), tail(s0));
    let s2 = if (visited.contains_key("rt_d_keccak_rc") ||
            visited.contains_key("rt_d_keccak_bad") ||
            visited.contains_key("rt_d_pqc_hw_flags")) {
        xa_comp_rt_live_from_forms(xa_air_rt_w1d_keccak_data(), None, visited, None, head(s1), tail(s1))
    } else {
        s1
    };
    let s3 = if (visited.contains_key("rt_d_mldsa_zeta") ||
            visited.contains_key("rt_d_mlkem_zeta") ||
            visited.contains_key("rt_d_pq_ntt_aux") ||
            visited.contains_key("rt_d_pq_mul_zeta") ||
            visited.contains_key("rt_d_pq_ntt_bad") ||
            visited.contains_key("rt_d_pq_mul_bad")) {
        xa_comp_rt_live_from_forms(xa_air_rt_w1d_pq_data(), None, visited, None, head(s2), tail(s2))
    } else {
        s2
    };
    let s4 = if (visited.contains_key("rt_d_sha512_k") ||
            visited.contains_key("rt_d_sha512_iv") ||
            visited.contains_key("rt_d_sha384_iv") ||
            visited.contains_key("rt_d_sha512_hw_flags")) {
        xa_comp_rt_live_from_forms(xa_air_rt_w1d_sha512_data(), None, visited, None, head(s3), tail(s3))
    } else {
        s3
    };
    let s5 = if (visited.contains_key("rt_d_ecc_hw_flags") || visited.contains_key("rt_d_ecc_bad")) {
        xa_comp_rt_live_from_forms(xa_air_rt_w1d_ecc_data(), None, visited, None, head(s4), tail(s4))
    } else {
        s4
    };
    let s6 = if (visited.contains_key("rt_d_blake2b_iv") || visited.contains_key("rt_d_blake2b_bad")) {
        xa_comp_rt_live_from_forms(xa_air_rt_w1d_blake2b_data(), None, visited, None, head(s5), tail(s5))
    } else {
        s5
    };
    let s7 = if visited.contains_key("rt_d_sha1_iv") {
        xa_comp_rt_live_from_forms(xa_air_rt_w1d_sha1_data(), None, visited, None, head(s6), tail(s6))
    } else {
        s6
    };
    let s8 = if visited.contains_key("rt_d_hmac_sha256_bad_st") {
        xa_comp_rt_live_from_forms(xa_air_rt_w1d_hmac_data(), None, visited, None, head(s7), tail(s7))
    } else {
        s7
    };
    let s9 = if (visited.contains_key("rt_d_modexp_hw_flags") || visited.contains_key("rt_d_modexp_bad")) {
        xa_comp_rt_live_from_forms(xa_air_rt_w1d_modexp_data(), None, visited, None, head(s8), tail(s8))
    } else {
        s8
    };
    if (visited.contains_key("rt_d_sslot_hdr") || visited.contains_key("rt_d_sslot_bad")) {
        xa_comp_rt_live_from_forms(xa_air_rt_w1d_siv_data(), None, visited, None, head(s9), tail(s9))
    } else {
        s9
    }
}

/// Materialize only the live `w1d` data records in exact `xa-air-rt-w1d-data` order.
// local
fn xa_comp_rt_live_w1d(visited: Val, acc: Val, em: Val) -> Val {
    let s0 = xa_comp_rt_live_w1d_raws(visited, acc, em);
    let s1 = xa_comp_rt_live_from_forms(vec![
        vec![sym("data"), "rt_d_msg_not_map", "string", "Expected map\n"],
        vec![sym("data"), "rt_d_msg_not_slice", "string", "Expected slice\n"],
        vec![sym("data"), "rt_d_msg_depth", "string", "Maximum recursion depth exceeded\n"],
        vec![
            sym("data"),
            "rt_d_msg_i32_rng",
            "string",
            "i32 element out of range (expected -2147483648..2147483647)\n"
        ],
        vec![sym("data"), "rt_d_msg_u8_rng", "string", "u8 element out of range (expected 0..255)\n"],
        vec![sym("data"), "rt_d_msg_f32add_len", "string", "f32-vec-add length mismatch\n"],
        vec![sym("data"), "rt_d_msg_i32add_len", "string", "i32-vec-add length mismatch\n"],
        vec![sym("data"), "rt_d_msg_nul", "string", "Path contains interior NUL byte\n"],
        vec![sym("data"), "rt_d_msg_map_odd", "string", "map expects even number of key/value arguments\n"],
        vec![sym("data"), "rt_d_fmt_map_pfx", "string", "#<map:"],
        vec![sym("data"), "rt_d_fmt_pid_pfx", "string", "#<pid:"],
        vec![sym("data"), "rt_d_fmt_fut", "string", "#<future>"],
        vec![sym("data"), "rt_d_fmt_f64v_pfx", "string", "#<f64-vec:"],
        vec![sym("data"), "rt_d_fmt_i64v_pfx", "string", "#<i64-vec:"],
        vec![sym("data"), "rt_d_fmt_f32v_pfx", "string", "#<f32-vec:"],
        vec![sym("data"), "rt_d_fmt_i32v_pfx", "string", "#<i32-vec:"],
        vec![sym("data"), "rt_d_fmt_u8v_pfx", "string", "#<u8-vec:"],
        vec![sym("data"), "rt_d_ef_strbuf", "string", "strbuf: expected builder, got "],
        vec![sym("data"), "rt_d_fmt_gt", "string", ">"],
        vec![sym("data"), "rt_d_fmt_squote", "string", "'"],
        vec![sym("data"), "rt_d_fmt_dotch", "string", "."],
        vec![sym("data"), "rt_d_fmt_bar", "string", "|"],
        vec![sym("data"), "rt_d_fmt_esc_nl", "string", "\\n"],
        vec![sym("data"), "rt_d_fmt_esc_tab", "string", "\\t"],
        vec![sym("data"), "rt_d_fmt_esc_cr", "string", "\\r"],
        vec![sym("data"), "rt_d_w1d_io", "string", "File I/O error\n"]
    ], None, visited, None, head(s0), tail(s0));
    xa_comp_rt_live_w1d_subs(visited, head(s1), tail(s1))
}

/// Verify every visited `rt_d_*` label (excluding static-dropped PAL labels) was accounted for by the lazy selector.
// local
fn xa_comp_rt_rtds_complete_p(rtds: Val, em: Val, has_ffi_p: Val) -> Val {
    if rtds.is_none() {
        true
    } else {
        let lbl = head(rtds);
        if (em.contains_key(lbl) ||
            (lbl == "rt_d_sym_t") ||
            al_truthy(&(string_eq_at(lbl, 0, "rt_d_lib_"))) ||
            ((!al_truthy(&(has_ffi_p))) && al_truthy(&(xa_air_rt_pal_ffi_str_p(lbl))))) {
            xa_comp_rt_rtds_complete_p(tail(rtds), em, has_ffi_p)
        } else {
            None
        }
    }
}

/// Lazily materialize live static x86-64 portable data records in exact merged order, skipping dead Ryu/PQ/AEAD/CRC/PAL
/// table generators and falling back automatically to the full walk if any unrecognized `rt_d_*` label appears.
pub fn xa_comp_rt_live_data_select(visited: Val) -> Val {
    let sc = xa_comp_rt_scan_visited(map_keys(visited), 0, None);
    let gm = head(sc);
    let rtds = tail(sc);
    let s0 = xa_comp_rt_live_from_forms(xa_air_rt_core_data(), None, visited, None, None, HashMap::new());
    let s1 = (if ((gm & 1) == 0) { s0 } else { xa_comp_rt_live_w1n(visited, head(s0), tail(s0)) });
    let s2 = xa_comp_rt_live_w1d(visited, head(s1), tail(s1));
    let s3 = if ((gm & 2) == 0) {
        s2
    } else {
        xa_comp_rt_live_from_forms(xa_air_rt_w1s_data(), None, visited, None, head(s2), tail(s2))
    };
    let s4 = if ((gm & 4) == 0) {
        s3
    } else {
        xa_comp_rt_live_from_forms(xa_air_rt_w1f_data(), None, visited, None, head(s3), tail(s3))
    };
    let s5 = if ((gm & 8) == 0) {
        s4
    } else {
        xa_comp_rt_live_from_forms(xa_air_rt_w1u_data(), None, visited, None, head(s4), tail(s4))
    };
    let s6 = xa_comp_rt_live_from_forms(xa_air_rt_w2s_data(), None, visited, None, head(s5), tail(s5));
    let s7 = if ((gm & 16) == 0) {
        s6
    } else {
        xa_comp_rt_live_from_forms(xa_air_rt_w2p_data(), None, visited, None, head(s6), tail(s6))
    };
    let has_ffi_p = (!((gm & 32) == 0));
    let s8 = if al_truthy(&(has_ffi_p)) {
        {
            let pal = xa_air_rt_pal_data();
            let pal_m = xa_air_m4b_static_pal_labels(pal);
            xa_comp_rt_live_from_forms(pal, pal_m, visited, true, head(s7), tail(s7))
        }
    } else {
        s7
    };
    if al_truthy(&(xa_comp_rt_rtds_complete_p(rtds, tail(s8), has_ffi_p))) {
        reverse(head(s8))
    } else {
        let pal = xa_air_rt_pal_data();
        xa_air_rt_live_data_forms(
            xa_air_rt_full_data_forms_pal(pal),
            xa_air_m4b_static_pal_labels(pal),
            visited,
            None
        )
    }
}

/// Build a vector of lean template-only RT worker tasks from round-robin buckets of start offsets.
pub fn xa_comp_rt_build_tmpl_tasks(bmap: Val, k: Val, nworkers: Val, id0: Val, id_step: Val, cmodw: Val, tmpl: Val, collect_bc_p: Val, acc: Val) -> Val {
    if (k >= nworkers) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let task = vec![(id0 + ((k + 1) * id_step)), reverse(xa_sb_get_val(k, bmap)), cmodw, tmpl, collect_bc_p];
        xa_comp_rt_build_tmpl_tasks(bmap, al_wrap((k + 1)), nworkers, id0, id_step, cmodw, tmpl, collect_bc_p, cons(task, acc))
    }
}

/// Lower raw runtime routines and compile them like `xa-air-par-compile-fns` (identical code, IDs and chunking),
/// preferring fast template-only workers when every routine hits the template table and falling back lazily otherwise.
/// `rforms` holds raw forms or, from the template-only selection, routine names (mapped back to forms before lowering).
/// Returns (cmod sst per-routine-bclo-lists-in-module-order); the lists are nil when `bclo-tbl` is nil.
pub fn xa_air_par_lower_compile_rt(rforms: Val, target_s: Val, sigs: Val, bclo_tbl: Val, mod_data: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, sst0: Val, tmpl: Val) -> Val {
    let n = xa_list_len(rforms);
    if ((n >= 1) && xa_cmod_sandbox_p(cmod).is_none()) {
        let cmodp = xa_air_preintern_data_loop(mod_data, cmod);
        let nworkers = (if (n >= 48) { 8 } else { 1 });
        let id0 = xa_cmod_xcmid(cmodp);
        let starts = xa_comp_rt_tmpl_starts(rforms, tmpl, cmodp, None);
        if (!starts.is_none()) {
            let tmpl1 = xa_comp_tmpl_materialize_pieces(tmpl, starts);
            let bmap = xa_air_rr_deal_loop(starts, 0, nworkers, HashMap::new());
            let pos0 = head(sst0);
            let pad0 = xa_align32_pad(pos0);
            let pos0a = al_wrap((pos0 + pad0));
            let acc0a = xa_push_nops(pad0, nth(2, sst0));
            let cmod_empty = xa_cmod_upd(
                cmodp,
                _code,
                None,
                _cold,
                None,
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
            let collect_bc_p = (!bclo_tbl.is_none());
            let sr = xa_comp_rt_stream_buckets(bmap, 0, nworkers, id0, cmodp, cmod_empty, tmpl1, 4194304, pos0a, nth(1, sst0), acc0a, xa_cmod_xcmcold(cmodp), xa_cmod_xcmsyms(cmodp), xa_cmod_xcmsymord(cmodp), xa_cmod_xcmstrs(cmodp), xa_cmod_xcmstrord(cmodp), xa_cmod_xcmbigs(cmodp), xa_cmod_xcmbigord(cmodp), xa_cmod_xcmquos(cmodp), xa_cmod_xcmdata(cmodp), collect_bc_p, None);
            vec![
                nth(0, sr),
                nth(1, sr),
                if al_truthy(&(collect_bc_p)) {
                    xa_air_rr_unchunk_loop(nth(2, sr), 0, n, nworkers, None)
                } else {
                    None
                }
            ]
        } else {
            let cmodw = xa_air_strip_cmod_worker(cmodp, xa_cmod_xcmprof(cmodp));
            let tmpl_full = (if tmpl.is_none() { None } else { xa_comp_tmpl_materialize_all(tmpl) });
            let full_forms = xa_air_rt_full_merged_forms();
            let sigs1 = if sigs.is_none() {
                xa_air_rt_scan_mod_sigs(full_forms, xa_air_rt_default_sigs())
            } else {
                sigs
            };
            let flm1 = if sigs.is_none() {
                xa_air_rt_add_tramp_lbls(xa_air_rt_hdr_lbl_loop(full_forms, HashMap::new()))
            } else {
                fn_lbl_map
            };
            let dm1 = if data_map.is_none() {
                xa_be_x64_build_data_map_loop(mod_data, HashMap::new())
            } else {
                data_map
            };
            let tasks = xa_air_split_chunks_rr(xa_air_rt_named_forms(rforms), nworkers, id0, 10000000, cmodw, flm1, dm1, sigs1, vec![target_s, bclo_tbl, tmpl_full, xa_air_rt_fpre_table()]);
            let res_vec = if (nworkers == 1) {
                vec![xa_air_par_rt_lower_compile_chunk(al_at(tasks, 0))]
            } else {
                pmap_vec(xa_air_par_rt_lower_compile_chunk, tasks)
            };
            let pos0 = head(sst0);
            let pad0 = xa_align32_pad(pos0);
            let pos0a = al_wrap((pos0 + pad0));
            let acc0a = xa_push_nops(pad0, nth(2, sst0));
            let mpr = xa_par_merge_chunks_opts(
                res_vec,
                0,
                cmodp,
                4194304,
                pos0a,
                nth(1, sst0),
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
            vec![
                head(mpr),
                tail(mpr),
                if bclo_tbl.is_none() {
                    None
                } else {
                    xa_air_rr_unchunk_loop(xa_air_rr_chunk_vecs_loop(res_vec, 0, None), 0, n, nworkers, None)
                }
            ]
        }
    } else {
        let full_forms = (if sigs.is_none() { xa_air_rt_full_merged_forms() } else { None });
        let sigs1 = if sigs.is_none() {
            xa_air_rt_scan_mod_sigs(full_forms, xa_air_rt_default_sigs())
        } else {
            sigs
        };
        let flm1 = if sigs.is_none() {
            xa_air_rt_add_tramp_lbls(xa_air_rt_hdr_lbl_loop(full_forms, HashMap::new()))
        } else {
            fn_lbl_map
        };
        let dm1 = if data_map.is_none() {
            xa_be_x64_build_data_map_loop(mod_data, HashMap::new())
        } else {
            data_map
        };
        let res = xa_air_par_rt_lower_compile_loop(xa_air_rt_named_forms(rforms), target_s, sigs1, bclo_tbl, flm1, dm1, cmod, sst0, None, xa_air_ra_target_x64(), None, None);
        vec![head(res), nth(1, res), nth(3, res)]
    }
}

/// Run AIR-H opt, optional AIR-H verification, H-to-L lowering, and AIR-L opt over one chunk of functions.
pub fn xa_air_par_vhl_list(fns: Val, data_kinds: Val, vctx: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else {
        let afn1 = xa_air_opt_h_fn_dk(head(fns), data_kinds);
        let _vr1 = if vctx.is_none() {
            None
        } else {
            {
                let vr = xa_air_v_verify_fn_opts(afn1, nth(0, vctx), nth(1, vctx), nth(2, vctx), None);
                if head(vr).is_none() {
                    panic!("{}", xa_air_drv_join_errs(nth(1, vr), ""));
                } else {
                    None
                }
            }
        };
        let afn2 = xa_air_h2l_fn_with_data(afn1, data_kinds);
        let afn3 = xa_air_opt_l_fn(afn2);
        xa_air_par_vhl_list(tail(fns), data_kinds, vctx, cons(afn3, acc))
    }
}

/// Partition `items` evenly across `nworkers` tasks with disjoint base IDs for `pmap-vec` execution.
pub fn xa_air_split_chunks_loop(items: Val, k: Val, nworkers: Val, q: Val, r: Val, id0: Val, id_step: Val, a1: Val, a2: Val, a3: Val, a4: Val, a5: Val, acc: Val) -> Val {
    if (k >= nworkers) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let ck = (q + (if (k < r) { 1 } else { 0 }));
        let pr = xa_take_drop(items, ck, None);
        let task = vec![(id0 + ((k + 1) * id_step)), head(pr), a1, a2, a3, a4, a5];
        xa_air_split_chunks_loop(tail(pr), (k + 1), nworkers, q, r, id0, id_step, a1, a2, a3, a4, a5, cons(task, acc))
    }
}

/// Parallel worker lowering one slice of scanned top-level definitions into AIR-H functions and module data.
pub fn xa_air_par_lower_chunk(task: Val) -> Val {
    let base_did = nth(0, task);
    let chunk_defs = nth(1, task);
    let fn_sigs = nth(2, task);
    let top_fn = nth(3, task);
    let pure_clo_p = nth(4, task);
    let st0 = xa_air_l_mk_st(fn_sigs, HashMap::new(), None, base_did);
    let st0a = xa_air_l_st_set_opts(st0, pure_clo_p, None, None, top_fn);
    xa_air_l_lower_defs_loop(chunk_defs, st0a, None)
}

/// Merge parallel lowering worker results into flat `(funcs . data)` lists, propagating any worker error.
pub fn xa_air_merge_lower_chunks(res_vec: Val, idx: Val, facc_rev: Val, dacc_rev: Val) -> Val {
    if (idx >= res_vec.len()) {
        cons(reverse(facc_rev), reverse(dacc_rev))
    } else {
        let cr = al_at(res_vec, idx);
        if al_truthy(&(xa_air_err_p(cr))) {
            panic!("{}", tail(cr));
        } else {
            let payload = tail(cr);
            xa_air_merge_lower_chunks(res_vec, al_wrap((idx + 1)), xa_rev_prepend(head(payload), facc_rev), xa_rev_prepend(tail(payload), dacc_rev))
        }
    }
}

/// Predicate recognizing the synthetic `top-fn` or its non-user-defined lifted lambdas so they emit after `xa_init_program`.
pub fn xa_air_top_fn_p(fname: Val, top_fn: Val, funs: Val) -> Val {
    if (fname == top_fn) {
        true
    } else {
        if (xa_sb_get(fname, funs)).is_none() {
            {
                let pfx = concat("__air_lam_", concat(top_fn, "_"));
                let pl = pfx.len();
                (
                    (fname.len() >= pl) &&
                    ((&fname[0..pl] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == pfx)
                )
            }
        } else {
            None
        }
    }
}

/// Partition lowered AIR functions into `(non-top . top)` lists so top-level init code sits past `xa_init_program`.
pub fn xa_air_split_top_fn(funcs: Val, top_fn: Val, funs: Val, non_acc: Val, top_acc: Val) -> Val {
    if funcs.is_none() {
        cons(reverse(non_acc), reverse(top_acc))
    } else {
        let afn = head(funcs);
        if (al_truthy(&(xa_air_top_fn_p(xa_air_fn_name(afn), top_fn, funs))) ||
            (xa_air_fn_bt_owner(afn, funs) == top_fn)) {
            xa_air_split_top_fn(tail(funcs), top_fn, funs, non_acc, cons(afn, top_acc))
        } else {
            xa_air_split_top_fn(tail(funcs), top_fn, funs, cons(afn, non_acc), top_acc)
        }
    }
}

/// Partition scanned user def records into `(non-top . top)` for fused parallel AIR compilation.
pub fn xa_air_split_top_defs(defs: Val, top_fn: Val, non_acc: Val, top_acc: Val) -> Val {
    if defs.is_none() {
        cons(reverse(non_acc), reverse(top_acc))
    } else {
        let d = head(defs);
        if (nth(0, d) == top_fn) {
            xa_air_split_top_defs(tail(defs), top_fn, non_acc, cons(d, top_acc))
        } else {
            xa_air_split_top_defs(tail(defs), top_fn, cons(d, non_acc), top_acc)
        }
    }
}

/// Compile separated top-init AIR functions to peepholed x86-64 IR while accumulating their interned constants in `cmod`.
pub fn xa_air_compile_top_irs(funcs: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, fast_ra_p: Val, acc: Val) -> Val {
    if funcs.is_none() {
        cons(cmod, reverse(acc))
    } else {
        let res = xa_be_x64_compile_fn_opts(
            head(funcs),
            fn_lbl_map,
            data_map,
            cmod,
            fast_ra_p,
            (!xa_cmod_sandbox_p(cmod).is_none())
        );
        if al_truthy(&(xa_air_err_p(res))) {
            panic!("{}", tail(res));
        } else {
            let payload = tail(res);
            let ir_list = nth(0, payload);
            let new_cmod = nth(1, payload);
            xa_air_compile_top_irs(tail(funcs), fn_lbl_map, data_map, xa_cmod_upd(new_cmod, _code, None), fast_ra_p, cons(xa_peephole_for_mod(ir_list, new_cmod), acc))
        }
    }
}

/// Stream a list of compiled x86-64 IR functions into the ELF stream state `sst`.
pub fn xa_air_stream_irs(irs: Val, sst: Val) -> Val {
    if irs.is_none() {
        sst
    } else {
        xa_air_stream_irs(tail(irs), xa_stream_add_fn_ir(head(irs), 4194304, sst))
    }
}

/// Merge a fused worker chunk's interned symbols, strings, bigints, quotes, and cold/data items into `mod`.
pub fn xa_air_merge_chunk_cmod(cres: Val, mod_: Val) -> Val {
    let csyms = nth(6, cres);
    let cstrs = nth(7, cres);
    let cbigs = nth(8, cres);
    xa_cmod_upd(
        mod_,
        _code,
        None,
        _cold,
        xa_append_fast(nth(5, cres), xa_cmod_xcmcold(mod_)),
        _id,
        (xa_cmod_xcmid(mod_) + 10000000),
        _syms,
        xa_par_merge_intern_map(csyms, xa_cmod_xcmsyms(mod_)),
        _symord,
        xa_append_fast(csyms, xa_cmod_xcmsymord(mod_)),
        _strs,
        xa_par_merge_intern_map(cstrs, xa_cmod_xcmstrs(mod_)),
        _strord,
        xa_append_fast(cstrs, xa_cmod_xcmstrord(mod_)),
        _bigs,
        xa_par_merge_intern_map(cbigs, xa_cmod_xcmbigs(mod_)),
        _bigord,
        xa_append_fast(cbigs, xa_cmod_xcmbigord(mod_)),
        _quos,
        xa_append_fast(nth(9, cres), xa_cmod_xcmquos(mod_)),
        _data,
        xa_append_fast(nth(10, cres), xa_cmod_xcmdata(mod_)),
        _dbg,
        xa_dws_merge_dbg(
            xa_cmod_xcmdbg(mod_),
            (if (xa_list_len(cres) > 11) { nth(11, cres) } else { None })
        )
    )
}

/// Append a compiled worker chunk's aligned machine bytes and shifted symbol definitions onto `sst`.
pub fn xa_air_append_chunk_code(cres: Val, vbase: Val, sst: Val) -> Val {
    let pos0 = head(sst);
    let pad0 = xa_align32_pad(pos0);
    let pos0a = al_wrap((pos0 + pad0));
    let acc0a = xa_push_nops(pad0, nth(2, sst));
    let cpos = nth(0, cres);
    let plen = nth(1, cres);
    let pvec = nth(2, cres);
    let rels = nth(3, cres);
    let sdefs = nth(4, cres);
    let cvbase = al_wrap((vbase + pos0a));
    let gtbl1 = xa_par_shift_defs(sdefs, cvbase, nth(1, sst));
    let acc1 = (if (plen == 0) { acc0a } else { cons(vec![pvec, plen, rels, cvbase], acc0a) });
    vec![al_wrap((pos0a + cpos)), gtbl1, acc1]
}

/// Compile forms through the AIR AArch64 backend with full flags plus `--profile`, `--check-contracts`, and `--trace`.
// !caps: (!jit !io !try)
pub fn xa_compile_air_a64_to_elf_full_prof(forms: Val, caps_str: Val, shk: Val, prof: Val, pure: Val, o2: Val, contracts: Val, trace_fn: Val) -> Val {
    xa_be_a64_build_elf_from_air_opts(forms, caps_str, shk, prof, pure, o2, contracts, trace_fn)
}

/// Compile forms through the AIR AArch64 backend into an AArch64 ELF64 binary with full option flags.
// !caps: (!jit !io !try)
pub fn xa_compile_air_a64_to_elf_full(forms: Val, caps_str: Val, shk: Val, pure: Val, o2: Val) -> Val {
    xa_be_a64_build_elf_from_air(forms, caps_str, shk, pure, o2)
}

/// Compile forms at `-O0` (fast dev compile: skips AIR-H/AIR-L optimization passes) into a packed AArch64 ELF64 binary.
// !caps: (!jit !io !try)
pub fn xa_compile_air_a64_to_elf_o0(forms: Val) -> Val {
    xa_be_a64_build_elf_from_cmod(
        xa_air_prep_cmod_opts(forms, "all", true, None, true, None, None, None, true),
        sym("o0")
    )
}

/// Compile forms through the AIR AArch64 backend into a packed AArch64 ELF64 binary.
// !caps: (!jit !io !try)
pub fn xa_compile_air_a64_to_elf_packed(forms: Val) -> Val {
    xa_be_a64_compile_elf_packed(forms)
}

/// Compile the trusted `tools/xa_eval_ext.aln` evaluator into a packed AArch64 ELF64 binary with actor stash ops admitted.
// !caps: (!jit !io !try)
pub fn xa_compile_air_a64_to_elf_eval(forms: Val) -> Val {
    xa_be_a64_compile_elf_eval(forms)
}

/// Compile forms at `-O2` through the AIR AArch64 backend into a packed shaken AArch64 ELF64 binary.
// !caps: (!jit !io !try)
pub fn xa_compile_air_a64_to_elf_o2(forms: Val) -> Val {
    xa_compile_air_a64_to_elf_full(forms, "all", true, true, true)
}

/// Compile forms through the AIR AArch64 backend and serialize the ELF64 binary to hex (string or chunk list).
// !caps: (!jit !io !try)
pub fn xa_compile_air_a64_to_elf(forms: Val) -> Val {
    let packed = xa_compile_air_a64_to_elf_packed(forms);
    xa_chunks_to_hex_safe(tail(packed))
}

/// Emit an 8-byte-aligned tagged static heap string object (header tag 16) for M4b runtime diagnostic messages.
pub fn xa_air_m4b_data_tstr(lbl: Val, sval: Val, acc: Val) -> Val {
    let slen = sval.len();
    let rawlen = (17 + slen);
    let pad8 = xa_align8_pad(rawlen);
    let aligned = (rawlen + pad8);
    let hdr = ((aligned * 256) + 16);
    let zpad = (1 + pad8);
    xa_asm(acc, align8(), label(lbl), quad_data(hdr), quad_data(slen), ascii(sval), zero_bytes(zpad))
}

/// Emit static builtin closure objects (`rt_clo_*`) referenced by the program or runtime in M4b `.data`.
pub fn xa_air_m4b_data_bclos(refs: Val, tbl: Val, acc: Val) -> Val {
    if refs.is_none() {
        acc
    } else {
        let clbl = head(refs);
        let hit = xa_sb_get(clbl, tbl);
        if hit.is_none() {
            xa_air_m4b_data_bclos(tail(refs), tbl, acc)
        } else {
            let spec = tail(hit);
            let flbl = nth(0, spec);
            let arity = nth(1, spec);
            xa_air_m4b_data_bclos(tail(refs), tbl, xa_rt_data_bclo(clbl, flbl, arity, acc))
        }
    }
}

/// Emit a labeled 128-byte statically initialized default ExtBytesRegistry (abi_version=1, va_cap=512 MiB).
// local
fn xa_air_m4b_data_eb_reg(acc: Val) -> Val {
    xa_asm(
        acc,
        align8(),
        label("rt_ext_bytes_default_reg"),
        ascii("TYBTXE2R"),
        quad_data(549755813889),
        quad_data(0),
        quad_data(1),
        quad_data(1),
        quad_data(536870912),
        quad_data(0),
        zero_bytes(24),
        quad_data(1),
        zero_bytes(40)
    )
}

/// Emit a labeled zero-initialized byte block of size `n` in M4b `.data`.
pub fn xa_air_m4b_data_z(lbl: Val, n: Val, acc: Val) -> Val {
    xa_asm(acc, label(lbl), zero_bytes(n))
}

/// True when the kept runtime routine set `rt-names` retains any SHA-256 routine that calls `rt_sha256_blocks_shani`.
pub fn xa_air_m4b_rt_shani_needed_p(rt_names: Val) -> Val {
    (
        (!((xa_sb_has_p("rt_w1d_sha256_block", rt_names)).is_none())) ||
        (
            (!((xa_sb_has_p("rt_w1d_sha_update", rt_names)).is_none())) ||
            (
                (!((xa_sb_has_p("rt_sha256_raw", rt_names)).is_none())) ||
                (
                    (!((xa_sb_has_p("rt_hmac_sha256_raw", rt_names)).is_none())) ||
                    (
                        (!((xa_sb_has_p("rt_w1d_hmac_sha256_init_raw", rt_names)).is_none())) ||
                        (
                            (!((xa_sb_has_p("rt_w1d_hmac_sha256_mac_raw", rt_names)).is_none())) ||
                            (
                                (!((xa_sb_has_p("rt_w1d_sha256_midstate_raw", rt_names)).is_none())) ||
                                (!((xa_sb_has_p("rt_w1d_sha256_from_mid_raw", rt_names)).is_none()))
                            )
                        )
                    )
                )
            )
        )
    )
}

/// Emit all mutable runtime global scalars, spinlocks, actor/pool/networking state, and CLI option slots for M4b.
pub fn xa_air_m4b_rt_data_scalars(acc: Val) -> Val {
    let __th_1 = acc;
    let __th_2 = xa_rt_data_q("rt_cli_argc", 0, __th_1);
    let __th_3 = xa_rt_data_q("rt_cli_argv", 0, __th_2);
    let __th_4 = xa_rt_data_q("rt_cli_envp", 0, __th_3);
    let __th_5 = xa_rt_data_q("rt_main_stk_limit", 0, __th_4);
    let __th_6 = xa_rt_data_q("rt_const_frozen", 0, __th_5);
    let __th_7 = xa_rt_data_q("rt_perm_lock", 0, __th_6);
    let __th_8 = xa_rt_data_q("rt_perm_ptr", 0, __th_7);
    let __th_9 = xa_rt_data_q("rt_perm_end", 0, __th_8);
    let __th_10 = xa_rt_data_q("rt_sym_lock", 0, __th_9);
    let __th_11 = xa_rt_data_q("rt_hash_seed", 0, __th_10);
    let __th_12 = xa_rt_data_q("rt_semi_size", 33554432, __th_11);
    let __th_13 = xa_rt_data_q("rt_multicore_active", 0, __th_12);
    let __th_14 = xa_rt_data_q("rt_weak_swept", 0, __th_13);
    let __th_15 = xa_rt_data_q("rt_node_id", 0, __th_14);
    let __th_16 = xa_rt_data_q("rt_next_local_id", 2, __th_15);
    let __th_17 = xa_rt_data_q("rt_ffi_handle_next_gen", 0, __th_16);
    let __th_18 = xa_rt_data_q("rt_actor_lock", 0, __th_17);
    let __th_19 = xa_rt_data_q("rt_mon_fl_lock", 0, __th_18);
    let __th_20 = xa_rt_data_q("rt_mon_freelist", 0, __th_19);
    let __th_21 = xa_rt_data_q("rt_msg_slab_lock", 0, __th_20);
    let __th_22 = xa_rt_data_q("rt_msg_slab_head", 0, __th_21);
    let __th_23 = xa_rt_data_q("rt_msg_slab_cnt", 0, __th_22);
    let __th_24 = xa_rt_data_q("rt_xf_blk_lock", 0, __th_23);
    let __th_25 = xa_air_m4b_data_z("rt_xf_blk_head", 40, __th_24);
    let __th_26 = xa_air_m4b_data_z("rt_xf_blk_cnt", 40, __th_25);
    let __th_27 = xa_rt_data_q("rt_dead_thr_lock", 0, __th_26);
    let __th_28 = xa_rt_data_q("rt_dead_thr_head", 0, __th_27);
    let __th_29 = xa_rt_data_q("rt_pool_lock", 0, __th_28);
    let __th_30 = xa_rt_data_q("rt_pool_inited", 0, __th_29);
    let __th_31 = xa_rt_data_q("rt_pool_nworkers", 0, __th_30);
    let __th_32 = xa_rt_data_q("rt_pool_wake_seq", 0, __th_31);
    let __th_33 = xa_rt_data_q("rt_pool_l0_lock", 0, __th_32);
    let __th_34 = xa_rt_data_q("rt_pool_l0_job", 0, __th_33);
    let __th_35 = xa_rt_data_q("rt_pool_l0_gen", 0, __th_34);
    let __th_36 = xa_rt_data_q("rt_pool_l0_done", 0, __th_35);
    let __th_37 = xa_rt_data_q("rt_pool_l0_scratch", 0, __th_36);
    let __th_38 = xa_rt_data_q("rt_pool_l1_lock", 0, __th_37);
    let __th_39 = xa_rt_data_q("rt_pool_l1_job", 0, __th_38);
    let __th_40 = xa_rt_data_q("rt_pool_l1_done", 0, __th_39);
    let __th_41 = xa_rt_data_q("rt_pool_l1_helpers", 0, __th_40);
    let __th_42 = xa_rt_data_q("rt_pool_fut_lock", 0, __th_41);
    let __th_43 = xa_rt_data_q("rt_pool_fut_ring", 0, __th_42);
    let __th_44 = xa_rt_data_q("rt_pool_fut_head", 0, __th_43);
    let __th_45 = xa_rt_data_q("rt_pool_fut_tail", 0, __th_44);
    let __th_46 = xa_rt_data_q("rt_peer_lock", 0, __th_45);
    let __th_47 = xa_rt_data_q("rt_listen_fd", -1, __th_46);
    let __th_48 = xa_air_m4b_data_eb_reg(__th_47);
    let __th_49 = xa_rt_data_q("rt_ext_bytes_reg_ptr", 0, __th_48);
    let __th_50 = xa_rt_data_q("rt_ext_bytes_state", 0, __th_49);
    let __th_51 = xa_rt_data_q("rt_mut_bytes_gen", 0, __th_50);
    let __th_52 = xa_rt_data_q("rt_listen_port", 0, __th_51);
    let __th_53 = xa_rt_data_q("rt_tcp_conn_cnt", 0, __th_52);
    let __th_54 = xa_rt_data_q("rt_remote_pend", 0, __th_53);
    let __th_55 = xa_rt_data_q("rt_cpend_next", 0, __th_54);
    let __th_56 = xa_rt_data_q("rt_hs_next", 0, __th_55);
    let __th_57 = xa_rt_data_q("rt_ux_fd_lock", 0, __th_56);
    let __th_58 = xa_rt_data_q("rt_ux_fd_generation", 0, __th_57);
    let __th_59 = xa_rt_data_q("rt_shm_generation", 0, __th_58);
    let __th_60 = xa_rt_data_q("rt_proc_lock", 0, __th_59);
    let __th_61 = xa_rt_data_q("rt_proc_generation", 0, __th_60);
    let __th_62 = xa_rt_data_q("rt_rl_stdin_poison", 0, __th_61);
    let __th_63 = xa_rt_data_q("rt_media_hw_flags", 0, __th_62);
    let __th_64 = xa_rt_data_q("rt_opt_sbworker", 0, __th_63);
    let __th_65 = xa_rt_data_q("m4b_opt_call_cstr", 0, __th_64);
    let __th_66 = xa_rt_data_q("m4b_opt_out_cstr", 0, __th_65);
    let __th_67 = xa_rt_data_q("m4b_opt_outelf_cstr", 0, __th_66);
    let __th_68 = xa_rt_data_q("m4b_opt_outelfhex_cstr", 0, __th_67);
    let __th_69 = xa_rt_data_q("m4b_opt_jit_cstr", 0, __th_68);
    let __th_70 = xa_rt_data_q("m4b_opt_bench", 0, __th_69);
    let __th_71 = xa_rt_data_q("m4b_opt_gcstats", 0, __th_70);
    let __th_72 = xa_rt_data_q("m4b_opt_raw", 0, __th_71);
    let __th_73 = xa_rt_data_q("m4b_opt_fmtprog", 0, __th_72);
    let __th_74 = xa_rt_data_q("m4b_opt_profile", 0, __th_73);
    let __th_75 = xa_rt_data_q("m4b_opt_profjson", 0, __th_74);
    let __th_76 = xa_rt_data_q("m4b_opt_compd", 0, __th_75);
    let __th_77 = xa_rt_data_q("m4b_opt_rinit", 0, __th_76);
    let __th_78 = xa_rt_data_q("m4b_opt_rstep", 0, __th_77);
    let __th_79 = xa_rt_data_q("m4b_opt_rreply", 0, __th_78);
    let __th_80 = xa_rt_data_q("m4b_opt_tsep", 0, __th_79);
    let __th_81 = xa_rt_data_q("m4b_opt_sfile", 0, __th_80);
    let __th_82 = xa_air_m4b_rt_data_fpx_flags(__th_81);
    let __th_83 = xa_rt_data_q("rt_has_sha_ni", 0, __th_82);
    let __th_84 = xa_rt_data_q("rt_has_sse42", 0, __th_83);
    let __th_85 = xa_rt_data_q("rt_nur_rsv_base", 0, __th_84);
    let __th_86 = xa_rt_data_q("rt_nur_rsv_end", 0, __th_85);
    xa_rt_data_q("rt_arena_epoch_gen", 0, __th_86)
}

/// Pack byte-addressed CLI C strings without inter-string padding; tagged diagnostics still self-align.
pub fn xa_air_m4b_rt_data_cstrs(acc: Val) -> Val {
    let __th_1 = acc;
    let __th_2 = xa_rt_data_packed_cstr("m4b_str_t_raw", "t", __th_1);
    let __th_3 = xa_rt_data_packed_cstr("m4b_str_ok_raw", "ok", __th_2);
    let __th_4 = xa_rt_data_packed_cstr("m4b_str_err_raw", "err", __th_3);
    let __th_5 = xa_rt_data_packed_cstr("m4b_cstr_xa_cli_main", "xa-cli-main", __th_4);
    let __th_6 = xa_rt_data_packed_cstr(
        "m4b_msg_init_oom",
        "Out of memory: cannot map the GC heap (try a smaller --gc-size)\n",
        __th_5
    );
    let __th_7 = xa_rt_data_packed_cstr("m4b_fl_dashdash", "--", __th_6);
    let __th_8 = xa_rt_data_packed_cstr("m4b_fl_gcsize", "--gc-size", __th_7);
    let __th_9 = xa_rt_data_packed_cstr("m4b_fl_gcthresh", "--gc-thresh", __th_8);
    let __th_10 = xa_rt_data_packed_cstr("m4b_fl_gcs", "-s", __th_9);
    let __th_11 = xa_rt_data_packed_cstr("m4b_fl_sbworker", "--sandbox-worker", __th_10);
    let __th_12 = xa_rt_data_packed_cstr("m4b_fl_call", "--call", __th_11);
    let __th_13 = xa_rt_data_packed_cstr("m4b_fl_arg", "--arg", __th_12);
    let __th_14 = xa_rt_data_packed_cstr("m4b_fl_intarg", "--int-arg", __th_13);
    let __th_15 = xa_rt_data_packed_cstr("m4b_fl_args", "--args", __th_14);
    let __th_16 = xa_rt_data_packed_cstr("m4b_fl_filearg", "--file-arg", __th_15);
    let __th_17 = xa_rt_data_packed_cstr("m4b_fl_filearg2", "--file-arg2", __th_16);
    let __th_18 = xa_rt_data_packed_cstr("m4b_fl_alnfilearg", "--aln-file-arg", __th_17);
    let __th_19 = xa_rt_data_packed_cstr("m4b_fl_alnmanifest", "--aln-manifest", __th_18);
    let __th_20 = xa_rt_data_packed_cstr("m4b_fl_out", "--out", __th_19);
    let __th_21 = xa_rt_data_packed_cstr("m4b_fl_outelf", "--out-elf", __th_20);
    let __th_22 = xa_rt_data_packed_cstr("m4b_fl_outelfhex", "--out-elf-hex", __th_21);
    let __th_23 = xa_rt_data_packed_cstr("m4b_fl_jitaln", "--jit-aln", __th_22);
    let __th_24 = xa_rt_data_packed_cstr("m4b_fl_bench", "--bench", __th_23);
    let __th_25 = xa_rt_data_packed_cstr("m4b_fl_gcstats", "--gc-stats", __th_24);
    let __th_26 = xa_rt_data_packed_cstr("m4b_fl_raw", "--raw", __th_25);
    let __th_27 = xa_rt_data_packed_cstr("m4b_fl_fmtprog", "--format-program", __th_26);
    let __th_28 = xa_rt_data_packed_cstr("m4b_fl_profile", "--profile", __th_27);
    let __th_29 = xa_rt_data_packed_cstr("m4b_fl_profjson", "--profile-json", __th_28);
    let __th_30 = xa_rt_data_packed_cstr("m4b_fl_compd", "--compile-daemon", __th_29);
    let __th_31 = xa_rt_data_packed_cstr("m4b_fl_rinit", "--repl-init", __th_30);
    let __th_32 = xa_rt_data_packed_cstr("m4b_fl_rstep", "--repl-step", __th_31);
    let __th_33 = xa_rt_data_packed_cstr("m4b_fl_rreply", "--repl-reply", __th_32);
    let __th_34 = xa_rt_data_packed_cstr("m4b_fl_tsep", "--turn-sep", __th_33);
    let __th_35 = xa_rt_data_packed_cstr("m4b_fl_sfile", "--script-file", __th_34);
    let __th_36 = xa_rt_data_packed_cstr("m4b_env_no_shani", "ALIEN_NO_SHA_NI=", __th_35);
    let __th_37 = xa_rt_data_packed_cstr("m4b_env_force_no_fma3", "ALIEN_FORCE_NO_FMA3=1", __th_36);
    let __th_38 = xa_rt_data_packed_cstr("m4b_env_force_no_f16c", "ALIEN_FORCE_NO_F16C=1", __th_37);
    let __th_39 = xa_rt_data_packed_cstr("m4b_env_no_avx2", "ALIEN_NO_AVX2=1", __th_38);
    let __th_40 = xa_rt_data_packed_cstr("m4b_env_no_sse41", "ALIEN_NO_SSE41=1", __th_39);
    let __th_41 = xa_rt_data_packed_cstr("m4b_env_no_avx512", "ALIEN_NO_AVX512=1", __th_40);
    let __th_42 = xa_air_m4b_data_tstr("m4b_msg_bad_try", "xa-try expects a 0-arg function\n", __th_41);
    let __th_43 = xa_air_m4b_data_tstr("m4b_msg_sb_try", "xa-try is not available inside a sandbox", __th_42);
    let __th_44 = xa_air_m4b_data_tstr("m4b_msg_bad_ret", "return-val outside catch-return\n", __th_43);
    let __th_45 = xa_air_m4b_data_tstr("m4b_msg_bad_call", "Unknown exported function\n", __th_44);
    let __th_46 = xa_air_m4b_data_tstr("m4b_msg_bad_cli", "Invalid CLI option\n", __th_45);
    let __th_47 = xa_air_m4b_data_tstr("m4b_msg_nl", "\n", __th_46);
    let __th_48 = xa_air_m4b_data_tstr("m4b_msg_dot", ".", __th_47);
    let __th_49 = xa_air_m4b_data_tstr("m4b_msg_bench_pfx", "BENCH_MS=", __th_48);
    let __th_50 = xa_air_m4b_data_tstr("m4b_msg_gc_pfx", "GC_COLLECTIONS=", __th_49);
    let __th_51 = xa_air_m4b_data_tstr("m4b_msg_gc_peak", " PEAK_LIVE=", __th_50);
    let __th_52 = xa_air_m4b_data_tstr("m4b_msg_gc_alloc", " ALLOC_BYTES=", __th_51);
    let __th_53 = xa_air_m4b_data_tstr("m4b_msg_gc_minor", " MINOR=", __th_52);
    let __th_54 = xa_air_m4b_data_tstr("m4b_msg_gc_major", " MAJOR=", __th_53);
    xa_air_m4b_data_tstr("m4b_msg_gc_wswept", " WEAK_SWEPT=", __th_54)
}

/// Reserve adjacent, independently addressable, file-backed feature flag words.
// local
fn xa_air_m4b_rt_data_fpx_flags(acc: Val) -> Val {
    let __th_1 = acc;
    let __th_2 = xa_rt_data_q("rt_has_avx2_fma", 0, __th_1);
    let __th_3 = xa_rt_data_q("rt_has_f16c", 0, __th_2);
    let __th_4 = xa_rt_data_q("rt_has_sse41", 0, __th_3);
    xa_rt_data_q("rt_has_avx512vl_dq", 0, __th_4)
}

/// Emit `m4b_detect_avx512vl_dq()`: sets `rt_has_avx512vl_dq` to 1 when `rt_has_avx2_fma != 0`, OSXSAVE+XGETBV(0)
/// enables XMM/YMM/opmask/ZMM state (`0xE6`), CPUID.7.0:EBX has AVX512F+DQ+VL, and `ALIEN_NO_AVX512=1` is absent.
pub fn xa_rt_detect_avx512_onto(acc: Val) -> Val {
    xa_asm(
        acc,
        label("m4b_detect_avx512vl_dq"),
        mov_rrip(0, "rt_has_avx2_fma"),
        cmp_ri(0, 0),
        jcc_s("e", ".Lm4b_a512_dn"),
        push(3),
        xor_rr(1, 1),
        xgetbv(),
        and_ri(0, 230),
        cmp_ri(0, 230),
        jcc_s("ne", ".Lm4b_a512_pop"),
        mov_ri(0, 7),
        xor_rr(1, 1),
        cpuid(),
        shr_ri(3, 16),
        and_ri(3, 32771),
        cmp_ri(3, 32771),
        jcc_s("ne", ".Lm4b_a512_pop"),
        pop(3),
        mov_rrip(8, "rt_cli_envp"),
        cmp_ri(8, 0),
        jcc_s("e", ".Lm4b_a512_ok"),
        label(".Lm4b_a512_lp"),
        mov_rm(7, 8, 0),
        cmp_ri(7, 0),
        jcc_s("e", ".Lm4b_a512_ok"),
        add_ri(8, 8),
        lea_rip(6, "m4b_env_no_avx512"),
        call("m4b_cstr_eq"),
        cmp_ri(0, 0),
        jcc_s("e", ".Lm4b_a512_lp"),
        ret(),
        label(".Lm4b_a512_pop"),
        pop(3),
        ret(),
        label(".Lm4b_a512_ok"),
        mov_ri(0, 1),
        mov_ripr("rt_has_avx512vl_dq", 0),
        label(".Lm4b_a512_dn"),
        ret()
    )
}

/// Emit optional startup feature-detector calls encoded in `det-m` (bit 0 = SSE4.1, bit 1 = AVX-512VL+DQ; `t` -> 3).
pub fn xa_rt_detect_calls_onto(det_m: Val, acc: Val) -> Val {
    let m = (if al_eq(det_m, true) { 3 } else { (if numberp(det_m) { det_m } else { 0 }) });
    let a1 = (if (!((m & 1) == 0)) { xa_asm(acc, call("m4b_detect_sse41")) } else { acc });
    if (!((m & 2) == 0)) {
        xa_asm(a1, call("m4b_detect_avx512vl_dq"))
    } else {
        a1
    }
}

/// Emit optional startup feature-detector helper bodies encoded in `det-m` (bit 0 = SSE4.1, bit 1 = AVX-512VL+DQ; `t` -> 3).
pub fn xa_rt_detect_defs_onto(det_m: Val, acc: Val) -> Val {
    let m = (if al_eq(det_m, true) { 3 } else { (if numberp(det_m) { det_m } else { 0 }) });
    let a1 = (if (!((m & 1) == 0)) { xa_rt_detect_sse41_onto(acc) } else { acc });
    if (!((m & 2) == 0)) {
        xa_rt_detect_avx512_onto(a1)
    } else {
        a1
    }
}

/// Emit `m4b_detect_sse41()`: sets `rt_has_sse41` to 1 when CPUID.1:ECX bit 19 (SSE4.1) is set and
/// `ALIEN_NO_SSE41=1` is absent from `rt_cli_envp`, else leaves 0 (SSE2 fallback). Preserves rbx.
pub fn xa_rt_detect_sse41_onto(acc: Val) -> Val {
    xa_asm(
        acc,
        label("m4b_detect_sse41"),
        push(3),
        mov_ri(0, 1),
        cpuid(),
        pop(3),
        test_ri(1, 524288),
        jcc_s("e", ".Lm4b_s41_dn"),
        mov_rrip(8, "rt_cli_envp"),
        cmp_ri(8, 0),
        jcc_s("e", ".Lm4b_s41_ok"),
        label(".Lm4b_s41_lp"),
        mov_rm(7, 8, 0),
        cmp_ri(7, 0),
        jcc_s("e", ".Lm4b_s41_ok"),
        add_ri(8, 8),
        lea_rip(6, "m4b_env_no_sse41"),
        call("m4b_cstr_eq"),
        cmp_ri(0, 0),
        jcc_s("e", ".Lm4b_s41_lp"),
        ret(),
        label(".Lm4b_s41_ok"),
        mov_ri(0, 1),
        mov_ripr("rt_has_sse41", 0),
        label(".Lm4b_s41_dn"),
        ret()
    )
}

/// Emit `rt_x64_detect_sse41()`: probe CPUID.1:ECX bit 19 (SSE4.1) for C-hosted `--out-obj`/`--lib` binaries, plus
/// `rt_x64_detect_sha_ni()`: store 1 into `rt_has_sha_ni` when SSSE3 + SSE4.1 (CPUID.1:ECX bits 9, 19) and SHA
/// (CPUID.7.0:EBX bit 29) are all set, the static-ELF `m4b_detect_cpu_features` test. Both preserve rbx.
pub fn xa_rt_x64_detect_sse41_onto(acc: Val) -> Val {
    xa_asm(
        acc,
        label("rt_x64_detect_sse41"),
        push(3),
        mov_ri(0, 0),
        cpuid(),
        cmp_ri(0, 1),
        jcc("b", ".Lrt_det_sse41_done"),
        mov_ri(0, 1),
        cpuid(),
        test_ri(1, 524288),
        jcc("e", ".Lrt_det_sse41_done"),
        mov_ri(0, 1),
        mov_ripr("rt_has_sse41", 0),
        label(".Lrt_det_sse41_done"),
        pop(3),
        ret(),
        label("rt_x64_detect_sha_ni"),
        push(3),
        mov_ri(0, 0),
        cpuid(),
        cmp_ri(0, 7),
        jcc("b", ".Lrt_det_shani_done"),
        mov_ri(0, 1),
        cpuid(),
        and_ri(1, 524800),
        cmp_ri(1, 524800),
        jcc("ne", ".Lrt_det_shani_done"),
        mov_ri(0, 7),
        xor_rr(1, 1),
        cpuid(),
        test_ri(3, 536870912),
        jcc("e", ".Lrt_det_shani_done"),
        mov_ri(0, 1),
        mov_ripr("rt_has_sha_ni", 0),
        label(".Lrt_det_shani_done"),
        pop(3),
        ret()
    )
}

/// Emit NUL-terminated symbol-name C-strings (`rt_js_<idx>`) for the M4b W^X JIT symbol table.
pub fn xa_air_m4b_rt_jsym_strs(syms: Val, idx: Val, acc: Val) -> Val {
    if syms.is_none() {
        acc
    } else {
        xa_air_m4b_rt_jsym_strs(tail(syms), (idx + 1), xa_rt_data_cstr(concat("rt_js_", idx.to_string()), head(syms), acc))
    }
}

/// Emit `(name-ptr, symbol-addr)` entries terminated by `(0, 0)` for `rt_jit_symtab`.
pub fn xa_air_m4b_rt_jsym_ents(syms: Val, idx: Val, acc: Val) -> Val {
    if syms.is_none() {
        xa_asm(acc, quad_data(0), quad_data(0))
    } else {
        let lbl = concat("rt_js_", idx.to_string());
        xa_asm(acc, quad_label(lbl), quad_label(head(syms)), xa_air_m4b_rt_jsym_ents(tail(syms), (idx + 1)))
    }
}

/// Emit the `rt_jit_symtab` lookup table: an `__xa_arch_x64_air` sentinel entry (routing `xa-jit-compile` to the
/// AIR x86-64 JIT) then `(name-ptr, addr)` entries for every linkable M4b runtime symbol.
pub fn xa_air_m4b_rt_symtab_onto(jit_syms: Val, acc: Val) -> Val {
    if jit_syms.is_none() {
        xa_asm(acc, align8(), label("rt_jit_symtab"), quad_data(0), quad_data(0))
    } else {
        let acc1 = xa_asm(acc, label("rt_js_arch"), ascii("__xa_arch_x64_air"), zero_bytes(1), align8());
        let __th_1 = acc1;
        let __th_2 = xa_air_m4b_rt_jsym_strs(jit_syms, 0, __th_1);
        let __th_3 = xa_asm_lbl("rt_jit_symtab", __th_2);
        let __th_4 = xa_op1("quad-label", "rt_js_arch", __th_3);
        let __th_5 = xa_op1("quad-data", 1, __th_4);
        xa_air_m4b_rt_jsym_ents(jit_syms, 0, __th_5)
    }
}

/// Emit a bare label pseudo-instruction `(0 nm)` onto an IR accumulator (pipeline helper).
pub fn xa_asm_lbl(nm: Val, acc: Val) -> Val {
    cons(vec![0, nm], acc)
}

/// Record all string-named label definitions from an IR data list into an assembler label table.
pub fn xa_air_m4b_collect_data_lbls(xs: Val, tbl: Val) -> Val {
    if xs.is_none() {
        tbl
    } else {
        let f = head(xs);
        if (pairp(f) && (head(f) == 0) && stringp(nth(1, f))) {
            xa_air_m4b_collect_data_lbls(tail(xs), xa_lbl_put(nth(1, f), true, tbl))
        } else {
            xa_air_m4b_collect_data_lbls(tail(xs), tbl)
        }
    }
}

/// Collect target label names from a packed chunk's deferred relocation list `rels` into map `m`.
// local
fn xa_air_m4b_collect_rels_lbls(rels: Val, m: Val) -> Val {
    if rels.is_none() {
        m
    } else {
        let lbl = head(tail(head(rels)));
        xa_air_m4b_collect_rels_lbls(tail(rels), (if stringp(lbl) { xa_sb_put(lbl, true, m) } else { m }))
    }
}

/// Collect all label names referenced by streaming x86-64 code accumulator `codeacc` into map `m`.
pub fn xa_air_m4b_collect_codeacc_lbls(codeacc: Val, m: Val) -> Val {
    if codeacc.is_none() {
        m
    } else {
        let el = head(codeacc);
        if pairp(el) {
            let lbl = head(el);
            xa_air_m4b_collect_codeacc_lbls(tail(codeacc), (if stringp(lbl) { xa_sb_put(lbl, true, m) } else { m }))
        } else if vecp(el) {
            xa_air_m4b_collect_codeacc_lbls(tail(codeacc), xa_air_m4b_collect_rels_lbls(al_at(el, 2), m))
        } else {
            xa_air_m4b_collect_codeacc_lbls(tail(codeacc), m)
        }
    }
}

/// Collect all label names referenced by user data quad-label entries in `udata` into map `m`.
pub fn xa_air_m4b_collect_udata_lbls(udata: Val, m: Val) -> Val {
    if udata.is_none() {
        m
    } else {
        let it = head(udata);
        if (pairp(it) && ((head(it) == 47) || (head(it) == "quad-label")) && stringp(nth(1, it))) {
            xa_air_m4b_collect_udata_lbls(tail(udata), xa_sb_put(nth(1, it), true, m))
        } else {
            xa_air_m4b_collect_udata_lbls(tail(udata), m)
        }
    }
}

/// True when runtime `.data` label `nm` must be retained for `live-lbls` (referenced, zero-file-byte BSS buffer,
/// `rt_clo_*`, or `rt_jit_symtab`).
// local
fn xa_air_m4b_rt_data_keep_lbl_p(nm: Val, live_lbls: Val) -> Val {
    al_or(
        xa_sb_has_p(nm, live_lbls),
        || al_or(
            xa_rt_bss_buffer_p(nm),
            || (
                (nm == "rt_jit_symtab") ||
                (
                    (nm.len() >= 7) &&
                    ((&nm[0..7] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "rt_clo_")
                )
            )
        )
    )
}

/// Merge an incoming alignment directive `it` onto `pend-align`, keeping the stricter alignment (`51` > `50`).
// local
fn xa_air_m4b_merge_align(pend_align: Val, it: Val) -> Val {
    if ((!pend_align.is_none()) && (head(pend_align) == 51)) {
        pend_align
    } else {
        it
    }
}

/// Shake canonical M4b runtime `.data` directives `xs` against referenced label map `live-lbls`, always preserving
/// the GC root range (`rt_static_roots_start..rt_static_roots_end`), the 416-byte `--gc-size` anchor block
/// (`rt_cli_argc..rt_peer_lock`), `rt_clo_*` closures, and `rt_jit_symtab`.
// local
fn xa_air_m4b_shake_rt_data_loop(xs: Val, live_lbls: Val, pin: Val, keep: Val, pend_align: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let it = head(xs);
        let op = (if pairp(it) { head(it) } else { None });
        if ((op == 50) || (op == 51)) {
            if (!pin.is_none()) {
                xa_air_m4b_shake_rt_data_loop(tail(xs), live_lbls, pin, keep, None, cons(it, acc))
            } else {
                xa_air_m4b_shake_rt_data_loop(tail(xs), live_lbls, None, keep, xa_air_m4b_merge_align(pend_align, it), acc)
            }
        } else if (op == 0) {
            let nm = nth(1, it);
            let acc_a = (if pend_align.is_none() { acc } else { cons(pend_align, acc) });
            if al_eq(pin, sym("roots")) {
                if (nm == "rt_static_roots_end") {
                    xa_air_m4b_shake_rt_data_loop(tail(xs), live_lbls, None, None, None, cons(it, acc_a))
                } else {
                    xa_air_m4b_shake_rt_data_loop(tail(xs), live_lbls, sym("roots"), true, None, cons(it, acc_a))
                }
            } else if al_eq(pin, sym("semi")) {
                if (nm == "rt_peer_lock") {
                    xa_air_m4b_shake_rt_data_loop(tail(xs), live_lbls, None, true, None, cons(it, acc_a))
                } else {
                    xa_air_m4b_shake_rt_data_loop(tail(xs), live_lbls, sym("semi"), true, None, cons(it, acc_a))
                }
            } else if (nm == "rt_static_roots_start") {
                xa_air_m4b_shake_rt_data_loop(tail(xs), live_lbls, sym("roots"), true, None, cons(it, acc_a))
            } else if (nm == "rt_cli_argc") {
                xa_air_m4b_shake_rt_data_loop(tail(xs), live_lbls, sym("semi"), true, None, cons(it, acc_a))
            } else if al_truthy(&(xa_air_m4b_rt_data_keep_lbl_p(nm, live_lbls))) {
                xa_air_m4b_shake_rt_data_loop(tail(xs), live_lbls, None, true, None, cons(it, acc_a))
            } else {
                xa_air_m4b_shake_rt_data_loop(tail(xs), live_lbls, None, None, None, acc)
            }
        } else if al_truthy(&(keep)) {
            xa_air_m4b_shake_rt_data_loop(tail(xs), live_lbls, pin, true, pend_align, cons(it, acc))
        } else {
            xa_air_m4b_shake_rt_data_loop(tail(xs), live_lbls, pin, None, pend_align, acc)
        }
    }
}

/// Assemble the complete M4b runtime `.data` section using a pre-built `bclo-tbl` (avoids rebuilding the closure table).
pub fn xa_air_m4b_rt_data_opts_tbl(bclo_refs: Val, jit_syms: Val, bclo_tbl: Val) -> Val {
    let __th_1 = xa_asm(
        None,
        align8(),
        label("rt_static_roots_start"),
        label("rt_val_t"),
        quad_data(7),
        label("rt_val_empty_str"),
        quad_data(7),
        label("rt_user_cli_list"),
        quad_data(7),
        label("rt_cli_call_args"),
        quad_data(7),
        label("rt_ffi_state_root"),
        quad_data(7),
        label("rt_static_roots_end"),
        label("rt_str_empty"),
        quad_data(6160),
        quad_data(0),
        quad_data(0),
        label("m4b_bench_ts0"),
        zero_bytes(16),
        label("m4b_bench_ts1"),
        zero_bytes(16),
        label("rt_sym_buckets"),
        zero_bytes(8),
        label("rt_actor_buckets"),
        zero_bytes(8192),
        label("rt_pool_l0_inline_job"),
        zero_bytes(2112),
        label("rt_pool_l1_inline_job"),
        zero_bytes(320),
        label("rt_peer_buckets"),
        zero_bytes(2048),
        label("rt_conn_pend"),
        zero_bytes(2048),
        label("rt_hs_slots"),
        zero_bytes(256),
        label("rt_unix_fd_tab"),
        zero_bytes(32768),
        label("rt_shm_tab"),
        zero_bytes(2048),
        label("rt_proc_tab"),
        zero_bytes(2048),
        label("rt_mmap_tab"),
        zero_bytes(8208),
        label("rt_uring_tab"),
        zero_bytes(8208),
        label("rt_slab_pool"),
        zero_bytes(536),
        align16(),
        label("m4b_shani_shuf"),
        xa_rt_act_emit_u32s_onto(vec![66051, 67438087, 134810123, 202182159]),
        align16(),
        label("m4b_shani_k32"),
        xa_rt_act_emit_u32s_onto(xa_rt_act_sha_k_list()),
        align8()
    );
    let __th_2 = xa_air_m4b_rt_data_scalars(__th_1);
    let __th_3 = xa_air_m4b_rt_data_cstrs(__th_2);
    let __th_4 = xa_air_m4b_data_bclos(bclo_refs, (if bclo_tbl.is_none() { xa_air_rt_bclo_table() } else { bclo_tbl }), __th_3);
    let __th_5 = xa_air_m4b_rt_symtab_onto(jit_syms, __th_4);
    reverse(__th_5)
}

/// Assemble the complete M4b runtime `.data` section: GC root ranges, hash buckets, scalars, strings, builtin closures, and JIT symtab.
pub fn xa_air_m4b_rt_data_opts(bclo_refs: Val, jit_syms: Val) -> Val {
    xa_air_m4b_rt_data_opts_tbl(bclo_refs, jit_syms, None)
}

/// Assemble M4b runtime `.data` shaken directly by `live-lbls` using a pre-built `bclo-tbl`.
pub fn xa_air_m4b_rt_data_shaken_tbl(bclo_refs: Val, jit_syms: Val, live_lbls: Val, bclo_tbl: Val) -> Val {
    let base = xa_air_m4b_rt_data_opts_tbl(bclo_refs, jit_syms, bclo_tbl);
    if ((!jit_syms.is_none()) || live_lbls.is_none()) {
        base
    } else {
        xa_air_m4b_shake_rt_data_loop(base, live_lbls, None, None, None, None)
    }
}

/// Assemble M4b runtime `.data` shaken directly by referenced label map `live-lbls` (full unshaken layout for JIT
/// hosts or when `live-lbls` is nil). Both the ELF linker and `xa-m4b-verify-grounding` feed identical label sets.
pub fn xa_air_m4b_rt_data_shaken(bclo_refs: Val, jit_syms: Val, live_lbls: Val) -> Val {
    xa_air_m4b_rt_data_shaken_tbl(bclo_refs, jit_syms, live_lbls, None)
}

/// Emit the PAL-only `.data` globals (tracked perm slabs, --lib lifecycle and library-thread state, pool worker
/// handle table, init error buffer) appended only to relocatable x86-64-linux objects: static zero-libc ELF binaries
/// never reference them, and the 8 KiB Darwin futex table is never needed on Linux.
pub fn xa_air_m4b_rt_data_pal() -> Val {
    reverse(
        {
            let __th_1 = xa_asm(None, align8());
            let __th_2 = xa_rt_data_q("rt_perm_chunk_head", 0, __th_1);
            let __th_3 = xa_rt_data_q("rt_lib_lifecycle_lock", 0, __th_2);
            let __th_4 = xa_rt_data_q("rt_lib_init_state", 0, __th_3);
            let __th_5 = xa_rt_data_q("rt_lib_err_active", 0, __th_4);
            let __th_6 = xa_rt_data_q("rt_lib_init_owner", 0, __th_5);
            let __th_7 = xa_rt_data_q("rt_lib_tc_count", 0, __th_6);
            let __th_8 = xa_rt_data_q("rt_lib_tc_key", 0, __th_7);
            let __th_9 = xa_rt_data_q("rt_lib_thr_live", 0, __th_8);
            let __th_10 = xa_rt_data_q("rt_lib_stopping", 0, __th_9);
            let __th_11 = xa_rt_data_q("rt_pool_stop", 0, __th_10);
            let __th_12 = xa_rt_data_q("rt_lib_orphan_msgs", 0, __th_11);
            let __th_13 = xa_rt_data_q("rt_has_fsgsbase", 0, __th_12);
            let __th_14 = xa_air_m4b_data_z("rt_lib_pool_thr", 128, __th_13);
            xa_air_m4b_data_z("rt_lib_init_errbuf", 256, __th_14)
        }
    )
}

/// PAL-only `.data` globals of a relocatable x86-64 object for target descriptor td: xa-air-m4b-rt-data-pal plus, on
/// Windows, the 8 KiB rt_pal_futex_table that holds all Win32 PAL state (SRW locks, condition variables, fd table).
pub fn xa_air_m4b_rt_data_pal_for(td: Val) -> Val {
    if ((!td.is_none()) && al_truthy(&(xa_air_rt_target_windows_p(td)))) {
        xa_append_fast(
            xa_air_m4b_rt_data_pal(),
            reverse(xa_air_m4b_data_z("rt_pal_futex_table", 8192, xa_asm(None, align8())))
        )
    } else {
        xa_air_m4b_rt_data_pal()
    }
}

/// Advance offset over one normalized data directive, returning the new byte offset.
// local
fn xa_m4b_data_dir_next(ins: Val, pos: Val) -> Val {
    let op = head(ins);
    match op {
        0 => {
            pos
        }
        46 | 47 => {
            al_wrap((pos + 8))
        }
        48 => {
            al_wrap((pos + head(tail(ins)).len()))
        }
        49 => {
            al_wrap((pos + head(tail(ins))))
        }
        50 => {
            al_wrap((pos + xa_align8_pad(pos)))
        }
        _ => {
            if numberp(op) {
                al_wrap((pos + xa_inst_size(ins, pos)))
            } else {
                pos
            }
        }
    }
}

/// Walk normalized file-backed data directives and collect (sym start-va size) entries in reverse order.
// local
fn xa_m4b_data_objs_walk(insts: Val, pos: Val, vaddr: Val, cur_sym: Val, cur_start: Val, acc: Val) -> Val {
    if insts.is_none() {
        if cur_sym.is_none() {
            acc
        } else {
            cons(vec![cur_sym, al_wrap((vaddr + cur_start)), al_wrap((pos - cur_start))], acc)
        }
    } else {
        let ins = head(insts);
        let op = head(ins);
        if al_eq(op, 0) {
            let acc1 = if cur_sym.is_none() {
                acc
            } else {
                cons(vec![cur_sym, al_wrap((vaddr + cur_start)), al_wrap((pos - cur_start))], acc)
            };
            xa_m4b_data_objs_walk(tail(insts), pos, vaddr, nth(1, ins), pos, acc1)
        } else {
            xa_m4b_data_objs_walk(tail(insts), xa_m4b_data_dir_next(ins, pos), vaddr, cur_sym, cur_start, acc)
        }
    }
}

/// Collect (sym base-va size) entries for relocated runtime BSS buffers from xa-rt-bss-split's (lbl . off) list.
// local
fn xa_m4b_rt_bss_objs(lbls: Val, base: Val, tot: Val, acc: Val) -> Val {
    if lbls.is_none() {
        acc
    } else {
        let e = head(lbls);
        let nxt = tail(lbls);
        let off = tail(e);
        let end = (if nxt.is_none() { tot } else { tail(head(nxt)) });
        xa_m4b_rt_bss_objs(nxt, base, tot, cons(vec![head(e), al_wrap((base + off)), al_wrap((end - off))], acc))
    }
}

/// Derive the complete static RW (data-objs ...) list in VA coordinates: file-backed runtime+user objects, user BSS
/// (`xa_bss_base`), and every relocated runtime and user BSS buffer (e.g. `rt_mmap_tab`, `xa_qs_cells`).
pub fn xa_m4b_data_objs_from_parts(rtdata: Val, udata: Val, bsssize: Val, datavaddr: Val) -> Val {
    let rt_split = xa_rt_bss_split(rtdata, 0, 49);
    let u_split = xa_rt_bss_split(udata, 0, 49);
    let prd = xa_pass1_data(head(rt_split), 0, datavaddr, HashMap::new());
    let rtdsz = head(tail(prd));
    let pud = xa_pass1_data(head(u_split), rtdsz, datavaddr, tail(tail(prd)));
    let datasz = head(tail(pud));
    let bssbase = al_wrap((datasz + xa_align8_pad(datasz)));
    let bssend = al_wrap((bssbase + bsssize));
    let rt_bss_size = head(tail(rt_split));
    let rt_bss_base = (if (rt_bss_size == 0) { bssend } else { al_wrap((bssend + xa_align16_pad(bssend))) });
    let u_bss_size = head(tail(u_split));
    let u_bss_base = {
        let e = al_wrap((rt_bss_base + rt_bss_size));
        if (u_bss_size == 0) {
            e
        } else {
            al_wrap((e + xa_align16_pad(e)))
        }
    };
    let __th_1 = xa_m4b_data_objs_walk(head(prd), 0, datavaddr, None, 0, None);
    let __th_2 = xa_m4b_data_objs_walk(head(pud), rtdsz, datavaddr, None, rtdsz, __th_1);
    let __th_3 = cons(vec!["xa_bss_base", al_wrap((datavaddr + bssbase)), bsssize], __th_2);
    let __th_4 = xa_m4b_rt_bss_objs(tail(tail(rt_split)), al_wrap((datavaddr + rt_bss_base)), rt_bss_size, __th_3);
    let __th_5 = xa_m4b_rt_bss_objs(tail(tail(u_split)), al_wrap((datavaddr + u_bss_base)), u_bss_size, __th_4);
    reverse(__th_5)
}

/// Read a little-endian 64-bit unsigned word from byte string `s` at `off`.
// local
fn xa_m4b_u64_at(s: Val, off: Val, i: Val, acc: Val) -> Val {
    if (i == 8) {
        acc
    } else {
        xa_m4b_u64_at(s, off, al_wrap((i + 1)), (acc + (al_at(s, al_wrap((off + i))) * al_wrap((1 << (al_wrap((8 * i)) & 63))))))
    }
}

/// Find the tiled code item `(name kind start end ...)` whose `[start, end)` contains `va`, or nil.
// local
fn xa_m4b_find_item_va(items_v: Val, lo: Val, hi: Val, va: Val) -> Val {
    if (lo >= hi) {
        None
    } else {
        let mid = (al_wrap((lo + hi)) >> 1);
        let it = al_vec_ref(items_v, mid);
        let st = nth(2, it);
        let en = nth(3, it);
        if (va < st) {
            xa_m4b_find_item_va(items_v, lo, mid, va)
        } else if (va >= en) {
            xa_m4b_find_item_va(items_v, al_wrap((mid + 1)), hi, va)
        } else {
            it
        }
    }
}

/// Scan every 8-byte-aligned file-backed RW data word for pointers into `[vbase + 192, vbase + code-end)`.
// local
fn xa_m4b_scan_drefs_loop(elf: Val, data_off: Val, data_vaddr: Val, j: Val, end: Val, items_v: Val, nitems: Val, vbase: Val, code_end: Val, acc: Val) -> Val {
    if (j >= end) {
        reverse(acc)
    } else {
        let w = xa_m4b_u64_at(elf, al_wrap((data_off + j)), 0, 0);
        if ((w >= al_wrap((vbase + 192))) && (w < al_wrap((vbase + code_end)))) {
            let it = xa_m4b_find_item_va(items_v, 0, nitems, w);
            xa_m4b_scan_drefs_loop(elf, data_off, data_vaddr, al_wrap((j + 8)), end, items_v, nitems, vbase, code_end, (if it.is_none() { acc } else { cons(vec![al_wrap((data_vaddr + j)), nth(0, it), w], acc) }))
        } else {
            xa_m4b_scan_drefs_loop(elf, data_off, data_vaddr, al_wrap((j + 8)), end, items_v, nitems, vbase, code_end, acc)
        }
    }
}

/// Collect top-level non-dot labels from an x86-64 IR list into a list of `(name . kind)` pairs.
pub fn xa_m4b_ir_top_labels(ir: Val, kind: Val, seen: Val, acc: Val) -> Val {
    if ir.is_none() {
        cons(seen, acc)
    } else {
        let ins = head(ir);
        let op = head(ins);
        if ((al_eq(op, 0) || al_eq(op, sym("label"))) &&
            pairp(tail(ins)) &&
            stringp(nth(1, ins)) &&
            ((nth(1, ins)).len() > 0) &&
            (!(al_at(nth(1, ins), 0) == 46)) &&
            (!(seen.contains_key(nth(1, ins))))) {
            xa_m4b_ir_top_labels(tail(ir), kind, map_put(seen, nth(1, ins), true), cons(cons(nth(1, ins), kind), acc))
        } else {
            xa_m4b_ir_top_labels(tail(ir), kind, seen, acc)
        }
    }
}

/// Tail-recursively insert `x` into ascending `start-va` list `sorted`, prepending reversed prefix `pre`.
// local
fn xa_m4b_ins_item(x: Val, sorted: Val, pre: Val) -> Val {
    if sorted.is_none() {
        xa_rev_prepend(pre, vec![x])
    } else if (nth(2, x) <= nth(2, head(sorted))) {
        xa_rev_prepend(pre, cons(x, sorted))
    } else {
        xa_m4b_ins_item(x, tail(sorted), cons(head(sorted), pre))
    }
}

/// Sort a list of `(name kind start-va extra)` entries by ascending `start-va`.
// local
fn xa_m4b_sort_items(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xa_m4b_sort_items(tail(xs), xa_m4b_ins_item(head(xs), acc, None))
    }
}

/// 32-bit unsigned right-rotate of `x` by `n` bits.
// local
fn xa_m4b_rotr32(x: Val, n: Val) -> Val {
    (((x >> (n & 63)) | al_wrap((x << (al_wrap((32 - n)) & 63)))) & 4294967295)
}

/// Read one byte of the FIPS 180-4 SHA-256 padded message `s` (length `n`, total padded length `tot`) at index `i`.
// local
fn xa_m4b_sha_pad_byte(s: Val, n: Val, tot: Val, i: Val) -> Val {
    if (i < n) {
        al_at(s, i)
    } else if (i == n) {
        128
    } else if (i < al_wrap((tot - 8))) {
        0
    } else {
        ((al_wrap((n * 8)) >> (al_wrap((al_wrap((al_wrap((tot - 1)) - i)) * 8)) & 63)) & 255)
    }
}

/// Read big-endian u32 word `j` (0..15) of the 64-byte block starting at `blk` in padded `s`.
// local
fn xa_m4b_sha_blk_w(s: Val, n: Val, tot: Val, blk: Val, j: Val) -> Val {
    let p = al_wrap((blk + al_wrap((j * 4))));
    (al_wrap((xa_m4b_sha_pad_byte(s, n, tot, p) << 24)) | (al_wrap((xa_m4b_sha_pad_byte(s, n, tot, al_wrap((p + 1))) << 16)) | (al_wrap((xa_m4b_sha_pad_byte(s, n, tot, al_wrap((p + 2))) << 8)) | xa_m4b_sha_pad_byte(s, n, tot, al_wrap((p + 3))))))
}

/// Expand the 64-word SHA-256 message schedule `w` (vector of 64 u32s) for block at `blk`.
// local
fn xa_m4b_sha_sched(s: Val, n: Val, tot: Val, blk: Val, w: Val, i: Val) -> Val {
    if (i >= 64) {
        w
    } else if (i < 16) {
        xa_m4b_sha_sched(s, n, tot, blk, vec_set(w, i, xa_m4b_sha_blk_w(s, n, tot, blk, i)), al_wrap((i + 1)))
    } else {
        let w15 = al_vec_ref(w, al_wrap((i - 15)));
        let w2 = al_vec_ref(w, al_wrap((i - 2)));
        let s0 = (xa_m4b_rotr32(w15, 7) ^ (xa_m4b_rotr32(w15, 18) ^ (w15 >> 3)));
        let s1 = (xa_m4b_rotr32(w2, 17) ^ (xa_m4b_rotr32(w2, 19) ^ (w2 >> 10)));
        let nv = (al_wrap((al_wrap((al_vec_ref(w, al_wrap((i - 16))) + s0)) + al_wrap((al_vec_ref(w, al_wrap((i - 7))) + s1)))) & 4294967295);
        xa_m4b_sha_sched(s, n, tot, blk, vec_set(w, i, nv), al_wrap((i + 1)))
    }
}

/// Run the 64 SHA-256 compression rounds on `(a b c d e f g h)` using schedule `w` and constants `kv`.
// local
fn xa_m4b_sha_rounds(i: Val, w: Val, kv: Val, a: Val, b: Val, c: Val, d: Val, e: Val, f: Val, g: Val, h: Val) -> Val {
    if (i >= 64) {
        vec![a, b, c, d, e, f, g, h]
    } else {
        let s1 = (xa_m4b_rotr32(e, 6) ^ (xa_m4b_rotr32(e, 11) ^ xa_m4b_rotr32(e, 25)));
        let ch = ((e & f) ^ (((e ^ 4294967295) & 4294967295) & g));
        let t1 = (al_wrap((al_wrap((al_wrap((h + s1)) + ch)) + al_wrap((al_vec_ref(kv, i) + al_vec_ref(w, i))))) & 4294967295);
        let s0 = (xa_m4b_rotr32(a, 2) ^ (xa_m4b_rotr32(a, 13) ^ xa_m4b_rotr32(a, 22)));
        let maj = ((a & b) ^ ((a & c) ^ (b & c)));
        let t2 = (al_wrap((s0 + maj)) & 4294967295);
        xa_m4b_sha_rounds(al_wrap((i + 1)), w, kv, (al_wrap((t1 + t2)) & 4294967295), a, b, c, (al_wrap((d + t1)) & 4294967295), e, f, g)
    }
}

/// Process all 64-byte padded blocks of `s` into the 8-word SHA-256 state `st`.
// local
fn xa_m4b_sha_blocks(s: Val, n: Val, tot: Val, blk: Val, kv: Val, w: Val, st: Val) -> Val {
    if (blk >= tot) {
        st
    } else {
        let w1 = xa_m4b_sha_sched(s, n, tot, blk, w, 0);
        let r = xa_m4b_sha_rounds(0, w1, kv, st[0], st[1], st[2], st[3], st[4], st[5], st[6], st[7]);
        let st1 = vec![
            (al_wrap((st[0] + r[0])) & 4294967295),
            (al_wrap((st[1] + r[1])) & 4294967295),
            (al_wrap((st[2] + r[2])) & 4294967295),
            (al_wrap((st[3] + r[3])) & 4294967295),
            (al_wrap((st[4] + r[4])) & 4294967295),
            (al_wrap((st[5] + r[5])) & 4294967295),
            (al_wrap((st[6] + r[6])) & 4294967295),
            (al_wrap((st[7] + r[7])) & 4294967295)
        ];
        xa_m4b_sha_blocks(s, n, tot, al_wrap((blk + 64)), kv, w1, st1)
    }
}

/// Format one 32-bit unsigned integer `u` as 8 lowercase hex digits.
// local
fn xa_m4b_u32_hex(u: Val, sh: Val, acc: Val) -> Val {
    if (sh < 0) {
        xa_join_rev(acc)
    } else {
        let nib = ((u >> (sh & 63)) & 15);
        let dig = "0123456789abcdef";
        xa_m4b_u32_hex(u, al_wrap((sh - 4)), cons(
            (&dig[nib..al_wrap((nib + 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
            acc
        ))
    }
}

/// Format the 8-word SHA-256 state vector `st` into a 64-character lowercase hex digest.
// local
fn xa_m4b_sha_st_hex(st: Val, i: Val, acc: Val) -> Val {
    if (i >= 8) {
        xa_join_rev(acc)
    } else {
        xa_m4b_sha_st_hex(st, al_wrap((i + 1)), cons(xa_m4b_u32_hex(al_vec_ref(st, i), 28, None), acc))
    }
}

/// Pure Stage-0 FIPS 180-4 SHA-256 lowercase 64-char hex digest of raw bytes `s` for MACH-SHA item binding.
pub fn xa_m4b_sha256_hex(s: Val) -> Val {
    let n = s.len();
    let rem = (al_wrap((n + 9)) & 63);
    let tot = (if (rem == 0) { al_wrap((n + 9)) } else { al_wrap((al_wrap((n + 9)) + al_wrap((64 - rem)))) });
    let kv = xa_air_list_to_vec(xa_rt_act_sha_k_list());
    let st0 = vec![1779033703, 3144134277, 1013904242, 2773480762, 1359893119, 2600822924, 528734635, 1541459225];
    let st1 = xa_m4b_sha_blocks(s, n, tot, 0, kv, xa_air_list_to_vec(xa_rt_act_sha_k_list()), st0);
    xa_m4b_sha_st_hex(st1, 0, None)
}

/// Assign `[start-va, end-va)` and SHA-256 byte digest to each sorted code item up to `code-end-va`.
// local
fn xa_m4b_finalize_items(xs: Val, elf: Val, vbase: Val, code_end_va: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let it = head(xs);
        let nxt = tail(xs);
        let st = nth(2, it);
        let en = (if nxt.is_none() { code_end_va } else { nth(2, head(nxt)) });
        let bs = if (en > st) {
            (&elf[al_wrap((st - vbase))..al_wrap((en - vbase))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else {
            ""
        };
        let sh = xa_m4b_sha256_hex(bs);
        xa_m4b_finalize_items(nxt, elf, vbase, code_end_va, cons(vec![nth(0, it), nth(1, it), st, en, nth(3, it), sh], acc))
    }
}

/// Classify one rel32 relocation `(lbl . next-va)` into `(kind callee)` and insert into `em` keyed by source item name.
// local
fn xa_m4b_add_rel_edge(lbl: Val, next_va: Val, elf: Val, vbase: Val, items_v: Val, nitems: Val, tbl: Val, em: Val) -> Val {
    let rel_va = al_wrap((next_va - 4));
    let src_it = xa_m4b_find_item_va(items_v, 0, nitems, rel_va);
    let tgt_va = (if src_it.is_none() { None } else { xa_lbl_get_val(lbl, tbl) });
    let tgt_it = (if numberp(tgt_va) { xa_m4b_find_item_va(items_v, 0, nitems, tgt_va) } else { None });
    if (src_it.is_none() || tgt_it.is_none()) {
        em
    } else {
        let fo = al_wrap((rel_va - vbase));
        let b1 = (if (fo >= 1) { al_at(elf, al_wrap((fo - 1))) } else { 0 });
        let b2 = (if (fo >= 2) { al_at(elf, al_wrap((fo - 2))) } else { 0 });
        let snm = nth(0, src_it);
        let tnm = nth(0, tgt_it);
        let same_p = (snm == tnm);
        let kd = (if (b1 == 232) { sym("call") } else { (if (b1 == 233) { (if al_truthy(&(same_p)) { None } else { sym("tail") }) } else { (if ((b2 == 15) && (b1 >= 128) && (b1 <= 143)) { (if al_truthy(&(same_p)) { None } else { sym("cjmp") }) } else { sym("addr") }) }) });
        if kd.is_none() {
            em
        } else {
            let cur = em.get(snm);
            let ek = cons(kd, tnm);
            if al_truthy(&(member(ek, cur))) {
                em
            } else {
                map_put(em, snm, cons(ek, cur))
            }
        }
    }
}

/// Walk a chunk vector's relocation list `(idx . (lbl . next-off))` and record code edges in `em`.
// local
fn xa_m4b_chunk_edges_loop(rels: Val, cvbase: Val, elf: Val, vbase: Val, items_v: Val, nitems: Val, tbl: Val, em: Val) -> Val {
    if rels.is_none() {
        em
    } else {
        let r = head(rels);
        let el = tail(r);
        let lbl = head(el);
        let nxt = al_wrap((cvbase + tail(el)));
        xa_m4b_chunk_edges_loop(tail(rels), cvbase, elf, vbase, items_v, nitems, tbl, xa_m4b_add_rel_edge(lbl, nxt, elf, vbase, items_v, nitems, tbl, em))
    }
}

/// Walk streaming `codeacc` (scalar `(lbl . next-va)` pairs and chunk vectors) to build `item-name -> ((kind . callee) ...)`.
// local
fn xa_m4b_collect_code_edges(codeacc: Val, elf: Val, vbase: Val, items_v: Val, nitems: Val, tbl: Val, em: Val) -> Val {
    if codeacc.is_none() {
        em
    } else {
        let el = head(codeacc);
        if pairp(el) {
            xa_m4b_collect_code_edges(tail(codeacc), elf, vbase, items_v, nitems, tbl, xa_m4b_add_rel_edge(head(el), tail(el), elf, vbase, items_v, nitems, tbl, em))
        } else if vecp(el) {
            xa_m4b_collect_code_edges(tail(codeacc), elf, vbase, items_v, nitems, tbl, xa_m4b_chunk_edges_loop(al_at(el, 2), al_at(el, 3), elf, vbase, items_v, nitems, tbl, em))
        } else {
            xa_m4b_collect_code_edges(tail(codeacc), elf, vbase, items_v, nitems, tbl, em)
        }
    }
}

/// Compute max GC slot count from `(142 5 -8 c)` running-count stores in `insts` (0 if none).
// local
fn xa_m4b_ir_max_gc_slots(insts: Val, mx: Val) -> Val {
    if insts.is_none() {
        mx
    } else {
        let ins = head(insts);
        if (pairp(ins) &&
            (head(ins) == 142) &&
            (nth(1, ins) == 5) &&
            (nth(2, ins) == -8) &&
            numberp(nth(3, ins))) {
            xa_m4b_ir_max_gc_slots(tail(insts), (if (nth(3, ins) > mx) { nth(3, ins) } else { mx }))
        } else {
            xa_m4b_ir_max_gc_slots(tail(insts), mx)
        }
    }
}

/// Index extracted jump-table entries `((jtbl-lbl tgt0 tgt1 ...) ...)` into a map keyed by `jtbl-lbl`.
pub fn xa_m4b_jtbls_to_map(jtbls: Val, m: Val) -> Val {
    if jtbls.is_none() {
        m
    } else {
        let jt = head(jtbls);
        xa_m4b_jtbls_to_map(tail(jtbls), map_put(m, head(jt), jt))
    }
}

/// Collect jump-table metadata entries referenced by `(15 _ jtbl-lbl)` in `insts` (deduplicated, in order).
// local
fn xa_m4b_fn_jtbls(insts: Val, jtbl_m: Val, seen: Val, acc: Val) -> Val {
    if insts.is_none() {
        reverse(acc)
    } else {
        let ins = head(insts);
        if (pairp(ins) &&
            (head(ins) == 15) &&
            stringp(nth(2, ins)) &&
            jtbl_m.contains_key(nth(2, ins)) &&
            (!(seen.contains_key(nth(2, ins))))) {
            let lbl = nth(2, ins);
            xa_m4b_fn_jtbls(tail(insts), jtbl_m, map_put(seen, lbl, true), cons(jtbl_m.get(lbl), acc))
        } else {
            xa_m4b_fn_jtbls(tail(insts), jtbl_m, seen, acc)
        }
    }
}

/// Build `fn-lbl -> normalized-insts` map across streamed `user-irs` for 1-to-1 `lfuncs`-ordered `--image` dumps.
// local
fn xa_m4b_irs_by_lbl(irs: Val, acc: Val) -> Val {
    if irs.is_none() {
        acc
    } else {
        let ninsts = xa_norm_insts(head(irs));
        let flbl = if (pairp(ninsts) &&
                pairp(head(ninsts)) &&
                (head(head(ninsts)) == 0) &&
                stringp(nth(1, head(ninsts)))) {
            nth(1, head(ninsts))
        } else {
            ""
        };
        xa_m4b_irs_by_lbl(tail(irs), (if (flbl == "") { acc } else { map_put(acc, flbl, ninsts) }))
    }
}

/// Tail loop formatting `lfuncs` in AIR-L order using `ir-m` (`fn-lbl -> ninsts`) and `jtbl-m` with `(ev 1 ...)` evidence.
// local
fn xa_m4b_fmt_lfuncs_mir(lfuncs: Val, fn_lbl_map: Val, ir_m: Val, jtbl_m: Val, mdata: Val, acc: Val) -> Val {
    if lfuncs.is_none() {
        xa_join_rev(cons(")\n", acc))
    } else {
        let afn = head(lfuncs);
        let flbl = xa_be_x64_fn_lbl(xa_air_fn_name(afn), fn_lbl_map);
        let ninsts = (if ir_m.contains_key(flbl) { ir_m.get(flbl) } else { None });
        xa_m4b_fmt_lfuncs_mir(tail(lfuncs), fn_lbl_map, ir_m, jtbl_m, mdata, if ninsts.is_none() {
            acc
        } else {
            {
                let ngc = xa_m4b_ir_max_gc_slots(ninsts, 0);
                let jts = xa_m4b_fn_jtbls(ninsts, jtbl_m, HashMap::new(), None);
                let ev_s = xa_be_x64_tier2_dump_ev_data(afn, ninsts, mdata);
                cons(
                    xa_cat5(
                        "(",
                        xa_ir_sexp_esc(flbl),
                        xa_cat3(" ", ngc.to_string(), " 0 nil\n"),
                        xa_ir_sexp_list(ninsts),
                        xa_cat4(" ", xa_dump_air_mir_jtbls_sexp(jts), ev_s, ")\n")
                    ),
                    acc
                )
            }
        })
    }
}

/// Format exact streamed user IR lists `user-irs` in `lfuncs` order as `USER-MIR` entries `(flbl meta-ngc 0 nil ninsts jtbls ev)`.
pub fn xa_m4b_fmt_user_mir_irs(irs: Val, lfuncs: Val, fn_lbl_map: Val, jtbl_m: Val, mdata: Val, acc: Val) -> Val {
    xa_m4b_fmt_lfuncs_mir(lfuncs, fn_lbl_map, xa_m4b_irs_by_lbl(irs, HashMap::new()), jtbl_m, mdata, acc)
}

/// Record one code edge `(kd . tnm)` from `snm` into `em` if `lbl` resolves to a tiled code item in `items-v`.
// local
fn xa_m4b_add_ir_edge(snm: Val, kd: Val, lbl: Val, items_v: Val, nitems: Val, tbl: Val, em: Val) -> Val {
    let va = (if stringp(lbl) { xa_lbl_get_val(lbl, tbl) } else { None });
    let tit = (if numberp(va) { xa_m4b_find_item_va(items_v, 0, nitems, va) } else { None });
    if tit.is_none() {
        em
    } else {
        let tnm = nth(0, tit);
        let same_p = (snm == tnm);
        let k1 = (if al_eq(kd, sym("call")) { sym("call") } else { (if al_eq(kd, sym("tail")) { (if al_truthy(&(same_p)) { None } else { sym("tail") }) } else { (if al_eq(kd, sym("cjmp")) { (if al_truthy(&(same_p)) { None } else { sym("cjmp") }) } else { sym("addr") }) }) });
        if k1.is_none() {
            em
        } else {
            let cur = em.get(snm);
            let ek = cons(k1, tnm);
            if al_truthy(&(member(ek, cur))) {
                em
            } else {
                map_put(em, snm, cons(ek, cur))
            }
        }
    }
}

/// Walk normalized MIR instructions of user item `snm` and record all code edges (including backward calls) in `em`.
// local
fn xa_m4b_user_ir_edges(snm: Val, insts: Val, items_v: Val, nitems: Val, tbl: Val, em: Val) -> Val {
    if insts.is_none() {
        em
    } else {
        let ins = head(insts);
        let op = head(ins);
        let em1 = (if (op == 9) { xa_m4b_add_ir_edge(snm, sym("call"), nth(1, ins), items_v, nitems, tbl, em) } else { (if ((op == 7) || (op == 8)) { xa_m4b_add_ir_edge(snm, sym("tail"), nth(1, ins), items_v, nitems, tbl, em) } else { (if ((op == 5) || (op == 6)) { xa_m4b_add_ir_edge(snm, sym("cjmp"), nth(2, ins), items_v, nitems, tbl, em) } else { (if (op == 15) { xa_m4b_add_ir_edge(snm, sym("addr"), nth(2, ins), items_v, nitems, tbl, em) } else { em }) }) }) });
        xa_m4b_user_ir_edges(snm, tail(insts), items_v, nitems, tbl, em1)
    }
}

/// Walk all streamed user IR lists and record every user item's code edges in `em`.
// local
fn xa_m4b_collect_user_edges(irs: Val, items_v: Val, nitems: Val, tbl: Val, em: Val) -> Val {
    if irs.is_none() {
        em
    } else {
        let ninsts = xa_norm_insts(head(irs));
        let flbl = if (pairp(ninsts) &&
                pairp(head(ninsts)) &&
                (head(head(ninsts)) == 0) &&
                stringp(nth(1, head(ninsts)))) {
            nth(1, head(ninsts))
        } else {
            ""
        };
        xa_m4b_collect_user_edges(tail(irs), items_v, nitems, tbl, (if (flbl == "") { em } else { xa_m4b_user_ir_edges(flbl, ninsts, items_v, nitems, tbl, em) }))
    }
}

/// Scan an `rt` item's bytes `[fo, fe)` for a pre-resolved template self-call `e8 <rel32>` targeting `fo`.
// local
fn xa_m4b_rt_has_self_call_p(elf: Val, fo: Val, p: Val, fe: Val) -> Val {
    if (al_wrap((p + 5)) > fe) {
        None
    } else if ((al_at(elf, p) == 232) &&
        al_truthy(&({
            let u = (al_at(elf, al_wrap((p + 1))) | (al_wrap((al_at(elf, al_wrap((p + 2))) << 8)) | (al_wrap((al_at(elf, al_wrap((p + 3))) << 16)) | al_wrap((al_at(elf, al_wrap((p + 4))) << 24)))));
            let rel = (if (u >= 2147483648) { al_wrap((u - 4294967296)) } else { u });
            (al_wrap((al_wrap((p + 5)) + rel)) == fo)
        }))) {
        true
    } else {
        xa_m4b_rt_has_self_call_p(elf, fo, al_wrap((p + 1)), fe)
    }
}

/// Record template-resolved self-call edges `(call . nm)` for every `rt` item in `items`.
// local
fn xa_m4b_collect_rt_self_calls(items: Val, elf: Val, vbase: Val, em: Val) -> Val {
    if items.is_none() {
        em
    } else {
        let it = head(items);
        let nm = nth(0, it);
        let kd = nth(1, it);
        let fo = al_wrap((nth(2, it) - vbase));
        let fe = al_wrap((nth(3, it) - vbase));
        xa_m4b_collect_rt_self_calls(tail(items), elf, vbase, if (al_eq(kd, sym("rt")) && al_truthy(&(xa_m4b_rt_has_self_call_p(elf, fo, fo, fe)))) {
            {
                let cur = em.get(nm);
                let ek = cons(sym("call"), nm);
                if al_truthy(&(member(ek, cur))) {
                    em
                } else {
                    map_put(em, nm, cons(ek, cur))
                }
            }
        } else {
            em
        })
    }
}

/// Format `(edges (kind "callee") ...)` for one item.
// local
fn xa_m4b_fmt_edges(es: Val, acc: Val) -> Val {
    if es.is_none() {
        xa_join_rev(cons(")", acc))
    } else {
        let e = head(es);
        xa_m4b_fmt_edges(tail(es), cons(xa_cat5(" (", head(e).to_string(), " \"", xa_json_esc_str(tail(e)), "\")"), acc))
    }
}

/// Format a list of strings as quoted S-expression atoms separated by spaces.
// local
fn xa_m4b_fmt_strs(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        xa_join_rev(acc)
    } else {
        xa_m4b_fmt_strs(tail(xs), cons(xa_cat3(" \"", xa_json_esc_str(head(xs)), "\""), acc))
    }
}

/// Format `(data-objs ("sym" base size) ...)` as S-expression text.
// local
fn xa_m4b_fmt_data_objs(objs: Val, acc: Val) -> Val {
    if objs.is_none() {
        xa_join_rev(cons(")\n", acc))
    } else {
        let o = head(objs);
        xa_m4b_fmt_data_objs(tail(objs), cons(
            xa_cat5(
                " (\"",
                xa_json_esc_str(nth(0, o)),
                "\" ",
                (nth(1, o)).to_string(),
                xa_cat3(" ", (nth(2, o)).to_string(), ")")
            ),
            acc
        ))
    }
}

/// Format `(drefs (data-va "item" target-va) ...)` as S-expression text.
// local
fn xa_m4b_fmt_drefs(ds: Val, acc: Val) -> Val {
    if ds.is_none() {
        xa_join_rev(cons(")\n", acc))
    } else {
        let d = head(ds);
        xa_m4b_fmt_drefs(tail(ds), cons(
            xa_cat5(
                " (",
                (nth(0, d)).to_string(),
                " \"",
                xa_json_esc_str(nth(1, d)),
                xa_cat3("\" ", (nth(2, d)).to_string(), ")")
            ),
            acc
        ))
    }
}

/// Format `(items ...)` entries for stubs, runtime routines, and user functions (with recorded edges for T3).
// local
fn xa_m4b_fmt_items(items: Val, edges_m: Val, acc: Val) -> Val {
    if items.is_none() {
        xa_join_rev(cons("  )\n", acc))
    } else {
        let it = head(items);
        let nm = nth(0, it);
        let kd = nth(1, it);
        let st = nth(2, it);
        let en = nth(3, it);
        let ex = nth(4, it);
        let sh = nth(5, it);
        let es = xa_m4b_fmt_edges(reverse(edges_m.get(nm)), vec![" (edges"]);
        let line = (if al_eq(kd, sym("stub")) { xa_cat5(
            "    (stub \"",
            xa_json_esc_str(nm),
            "\" tramp ",
            st.to_string(),
            xa_cat5(" ", en.to_string(), " \"", sh, "\")\n")
        ) } else { (if al_eq(kd, sym("rt")) { xa_cat5(
            "    (rt \"",
            xa_json_esc_str(nm),
            "\" tmpl ",
            st.to_string(),
            xa_cat5(
                " ",
                en.to_string(),
                (if al_truthy(&(ex)) { " t \"" } else { " nil \"" }),
                sh,
                xa_cat3("\"", es, ")\n")
            )
        ) } else { xa_cat5(
            "    (user \"",
            xa_json_esc_str(nm),
            "\" \"",
            xa_json_esc_str((if stringp(ex) { ex } else { nm })),
            xa_cat5("\" ", st.to_string(), " ", en.to_string(), xa_cat5(" \"", sh, "\"", es, ")\n"))
        ) }) });
        xa_m4b_fmt_items(tail(items), edges_m, cons(line, acc))
    }
}

/// Format the complete `(rt-air-v1 ...)` section from a linked-image context vector:
/// `#('rt-air-ctx elf tbl codeend dataoff datasz dmemsz bclo-refs jit-syms rtdata udata bsssize raw-items core-roots err-roots static-roots codeacc)`.
pub fn xa_m4b_build_rt_air_v1(ctx: Val) -> Val {
    let vbase = 4194304;
    let elf = al_at(ctx, 1);
    let tbl = al_at(ctx, 2);
    let codeend = al_at(ctx, 3);
    let dataoff = al_at(ctx, 4);
    let datasz = al_at(ctx, 5);
    let dmemsz = al_at(ctx, 6);
    let bclo_refs = al_at(ctx, 7);
    let jit_syms = al_at(ctx, 8);
    let rtdata = al_at(ctx, 9);
    let udata = al_at(ctx, 10);
    let bsssize = al_at(ctx, 11);
    let raw_items = al_at(ctx, 12);
    let core_roots = al_at(ctx, 13);
    let err_roots = al_at(ctx, 14);
    let static_roots = al_at(ctx, 15);
    let codeacc = (if (ctx.len() > 16) { al_at(ctx, 16) } else { None });
    let user_irs = (if (ctx.len() > 17) { al_at(ctx, 17) } else { None });
    let init_args = (if (ctx.len() > 18) { al_at(ctx, 18) } else { None });
    let datavaddr = al_wrap((vbase + dataoff));
    let entry = xa_lookup_label("_start", tbl);
    let sorted = xa_m4b_sort_items(raw_items, None);
    let items = xa_m4b_finalize_items(sorted, elf, vbase, al_wrap((vbase + codeend)), None);
    let items_v = xa_air_list_to_vec(items);
    let edges_m0 = xa_m4b_collect_code_edges(codeacc, elf, vbase, items_v, items_v.len(), tbl, HashMap::new());
    let edges_m1 = xa_m4b_collect_user_edges(user_irs, items_v, items_v.len(), tbl, edges_m0);
    let edges_m = xa_m4b_collect_rt_self_calls(items, elf, vbase, edges_m1);
    let dobjs = xa_m4b_data_objs_from_parts(rtdata, udata, bsssize, datavaddr);
    let drefs = xa_m4b_scan_drefs_loop(elf, dataoff, datavaddr, 0, (datasz & -8), items_v, items_v.len(), vbase, codeend, None);
    xa_cat5(
        xa_cat5(
            "\n(rt-air-v1\n  (vbase 4194304)\n  (code-end ",
            codeend.to_string(),
            ")\n  (data-off ",
            dataoff.to_string(),
            xa_cat5(
                ")\n  (data-filesz ",
                datasz.to_string(),
                ")\n  (data-memsz ",
                dmemsz.to_string(),
                xa_cat3(")\n  (entry ", entry.to_string(), ")\n")
            )
        ),
        xa_cat5(
            "  (data-args (",
            xa_m4b_fmt_strs(bclo_refs, None),
            ") (",
            xa_m4b_fmt_strs(jit_syms, None),
            xa_cat3("))\n  ", format_sexp(cons(sym("init-args"), init_args)), "\n")
        ),
        xa_cat3(
            "  (data-objs",
            xa_m4b_fmt_data_objs(dobjs, None),
            xa_cat5(
                "  (roots (core",
                xa_m4b_fmt_strs(core_roots, None),
                ") (err",
                xa_m4b_fmt_strs(err_roots, None),
                xa_cat3(") (static", xa_m4b_fmt_strs(static_roots, None), "))\n")
            )
        ),
        xa_cat3("  (drefs", xa_m4b_fmt_drefs(drefs, None), "  (items\n"),
        xa_cat3(xa_m4b_fmt_items(items, edges_m, None), ")\n", "")
    )
}

/// Add zero-byte label aliases `(orig -> alt-va)` to `tbl` for any compact alternative kept in place of `orig`.
pub fn xa_m4b_apply_zero_stub_lbls(alts: Val, tbl: Val) -> Val {
    if alts.is_none() {
        tbl
    } else {
        let edge = head(alts);
        let orig = head(edge);
        let alt = tail(edge);
        let va = (if numberp(xa_lbl_get_val(orig, tbl)) { None } else { xa_lbl_get_val(alt, tbl) });
        xa_m4b_apply_zero_stub_lbls(tail(alts), (if numberp(va) { xa_lbl_put(orig, va, tbl) } else { tbl }))
    }
}

/// Populate label table `tbl` from a list of `(name va)` pairs, rejecting duplicate names.
// local
fn xa_m4b_lbl_pairs_to_tbl(ps: Val, tbl: Val) -> Val {
    if ps.is_none() {
        xa_m4b_apply_zero_stub_lbls(xa_air_rt_zero_stub_alts(), tbl)
    } else {
        let p = head(ps);
        let nm = nth(0, p);
        if numberp(xa_lbl_get_val(nm, tbl)) {
            panic!("{}", concat("duplicate label in grounding table: ", nm));
        } else {
            xa_m4b_lbl_pairs_to_tbl(tail(ps), xa_lbl_put(nm, nth(1, p), tbl))
        }
    }
}

/// Reject raw-byte/data emission ops (`46..50`) or malformed alignment/instruction forms in USER-MIR before re-encoding.
/// Allows pure canonical NOP alignment ops `51` (`(51)`) and `191` (`(191)` or `(191 n)` with `0 <= n <= 31`).
// local
fn xa_m4b_user_ir_safe_p(insts: Val) -> Val {
    if insts.is_none() {
        true
    } else if (!pairp(insts)) {
        None
    } else {
        let ins = head(insts);
        if (!(pairp(ins) && numberp(head(ins)))) {
            None
        } else {
            let op = head(ins);
            if ((op >= 46) && (op <= 50)) {
                None
            } else if (op == 51) {
                if tail(ins).is_none() {
                    xa_m4b_user_ir_safe_p(tail(insts))
                } else {
                    None
                }
            } else if (op == 191) {
                if (tail(ins).is_none() ||
                    (pairp(tail(ins)) &&
                        tail(tail(ins)).is_none() &&
                        numberp(nth(1, ins)) &&
                        (!(f64p(nth(1, ins)))) &&
                        (nth(1, ins) >= 0) &&
                        (nth(1, ins) <= 31))) {
                    xa_m4b_user_ir_safe_p(tail(insts))
                } else {
                    None
                }
            } else {
                xa_m4b_user_ir_safe_p(tail(insts))
            }
        }
    }
}

/// Merge local/re-encoded label entries from `src` over `dst` without mutating `dst`.
// local
fn xa_m4b_merge_tbl_loop(ks: Val, src: Val, dst: Val) -> Val {
    if ks.is_none() {
        dst
    } else {
        let k = head(ks);
        xa_m4b_merge_tbl_loop(tail(ks), src, xa_lbl_put(k, src.get(k), dst))
    }
}

/// Merge all label bindings in `src` onto `dst`.
// local
fn xa_m4b_merge_tbl(src: Val, dst: Val) -> Val {
    xa_m4b_merge_tbl_loop(map_keys(src), src, dst)
}

/// Re-encode each `(flbl insts)` user function using the trusted encoder at its VA from `tbl`,
/// rejecting raw-emission ops and returning `((flbl start-va reenc-len reenc-sha256) ... . ref-m)`.
// local
fn xa_m4b_reencode_user_loop(ufns: Val, vbase: Val, tbl: Val, ref_m: Val, acc: Val) -> Val {
    if ufns.is_none() {
        cons(reverse(acc), ref_m)
    } else {
        let u = head(ufns);
        let flbl = nth(0, u);
        let insts = nth(1, u);
        let st = xa_lbl_get_val(flbl, tbl);
        if (!numberp(st)) {
            panic!("{}", concat("unknown user function label in re-encode: ", flbl));
        } else if (!al_truthy(&(xa_m4b_user_ir_safe_p(insts)))) {
            panic!("{}", concat("forbidden raw-byte/align op in USER-MIR: ", flbl));
        } else {
            let pos0 = al_wrap((st - vbase));
            let st1 = xa_stream_add_fn_ir(insts, vbase, vec![pos0, HashMap::new(), None]);
            let end_off = nth(0, st1);
            let tbl1 = xa_m4b_merge_tbl(nth(1, st1), tbl);
            let ref_m1 = xa_air_m4b_collect_codeacc_lbls(nth(2, st1), ref_m);
            let chunks = xa_stream_resolve_loop(nth(2, st1), tbl1, None);
            let bs = xa_chunks_to_bytes(chunks);
            let sh = xa_m4b_sha256_hex(bs);
            xa_m4b_reencode_user_loop(tail(ufns), vbase, tbl, ref_m1, cons(vec![flbl, st, al_wrap((end_off - pos0)), sh], acc))
        }
    }
}

/// Collect generator event label names (`$ID:STR` -> `xstr_ID`, `'ID:F64` -> `xq_ID`, `&ID:PFX` -> `PFX<id>`) into `ev`.
// local
fn xa_m4b_tmpl_scan_events(lut: Val, s: Val, i: Val, end: Val, dict_2: Val, ev: Val) -> Val {
    let c = (if (i < end) { al_at(s, i) } else { 0 });
    if (!((c == 36) || (c == 39) || (c == 38))) {
        cons(i, ev)
    } else {
        let j = xa_air_m4b_tmpl_tok_end(s, i, end);
        let colon = string_find(s, ":", i);
        let id_s = if ((colon > i) && (colon < j)) {
            (&s[al_wrap((i + 1))..colon] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else {
            ""
        };
        let pfx = (if (c == 36) { "xstr_" } else { (if (c == 39) { "xq_" } else { (if (al_wrap((j - colon)) == 3) { al_at(dict_2, xa_air_m4b_tmpl_idx(lut, s, al_wrap((colon + 1)))) } else { xa_air_m4b_tmpl_corrupt() }) }) });
        xa_m4b_tmpl_scan_events(lut, s, al_wrap((j + 1)), end, dict_2, map_put(ev, concat(pfx, id_s), true))
    }
}

/// Skip all consecutive space-delimited tokens starting with byte `ch` (used for `%` bclos and `.` static data).
// local
fn xa_m4b_tmpl_skip_kind(s: Val, i: Val, end: Val, ch: Val) -> Val {
    if ((i >= end) || (!(al_at(s, i) == ch))) {
        i
    } else {
        xa_m4b_tmpl_skip_kind(s, al_wrap((xa_air_m4b_tmpl_tok_end(s, i, end) + 1)), end, ch)
    }
}

/// Scan `!LBLOFF` routine-local label definitions into `ltbl` (`lbl -> st + off`).
// local
fn xa_m4b_tmpl_scan_defs(lut: Val, s: Val, i: Val, end: Val, dict_2: Val, st: Val, ltbl: Val) -> Val {
    if ((i >= end) || (!(al_at(s, i) == 33))) {
        cons(i, ltbl)
    } else {
        let j = xa_air_m4b_tmpl_tok_end(s, i, end);
        let lbl = al_at(dict_2, xa_air_m4b_tmpl_idx(lut, s, al_wrap((i + 1))));
        let off = xa_air_m4b_tmpl_num(s, al_wrap((i + 3)), j);
        xa_m4b_tmpl_scan_defs(lut, s, al_wrap((j + 1)), end, dict_2, st, map_put(ltbl, lbl, al_wrap((st + off))))
    }
}

/// Re-encode a template record's `CODE` tokens at `st`, resolving local and global `@LBL` rel32s against `ltbl`/`tbl`,
/// recording open 4-byte offsets (zeroed in the hash) for event-allocated data labels, and collecting global label refs.
// local
fn xa_m4b_tmpl_reenc_code(lut: Val, s: Val, i: Val, end: Val, sub: Val, st: Val, pos: Val, ltbl: Val, ev: Val, tbl: Val, ref_m: Val, acc: Val, opens: Val) -> Val {
    if (i >= end) {
        vec![pos, acc, opens, ref_m]
    } else {
        let j = xa_air_m4b_tmpl_tok_end(s, i, end);
        let c = al_at(s, i);
        if (c == 64) {
            if (!(al_wrap((j - i)) == 3)) {
                xa_air_m4b_tmpl_corrupt()
            } else {
                let lbl = al_at(al_at(sub, 1), xa_air_m4b_tmpl_idx(lut, s, al_wrap((i + 1))));
                let next = al_wrap((pos + 4));
                let lva = ltbl.get(lbl);
                if numberp(lva) {
                    let rel = al_wrap((lva - al_wrap((st + next))));
                    xa_m4b_tmpl_reenc_code(lut, s, al_wrap((j + 1)), end, sub, st, next, ltbl, ev, tbl, ref_m, cons((288230376151711744 | (rel & 4294967295)), acc), opens)
                } else if (!ev.contains_key(lbl)) {
                    let gva = xa_lbl_get_val(lbl, tbl);
                    if (!numberp(gva)) {
                        panic!("{}", concat("unknown label in rt template re-encode: ", lbl));
                    } else {
                        let rel = al_wrap((gva - al_wrap((st + next))));
                        xa_m4b_tmpl_reenc_code(lut, s, al_wrap((j + 1)), end, sub, st, next, ltbl, ev, tbl, xa_sb_put(lbl, true, ref_m), cons((288230376151711744 | (rel & 4294967295)), acc), opens)
                    }
                } else {
                    xa_m4b_tmpl_reenc_code(lut, s, al_wrap((j + 1)), end, sub, st, next, ltbl, ev, tbl, ref_m, cons(288230376151711744, acc), cons(pos, opens))
                }
            }
        } else if (c == 35) {
            if (!(al_wrap((j - i)) == 3)) {
                xa_air_m4b_tmpl_corrupt()
            } else {
                let piece = al_at(al_at(sub, 2), xa_air_m4b_tmpl_idx(lut, s, al_wrap((i + 1))));
                xa_m4b_tmpl_reenc_code(lut, s, al_wrap((j + 1)), end, sub, st, al_wrap((pos + head(piece))), ltbl, ev, tbl, ref_m, xa_rev_prepend(tail(piece), acc), opens)
            }
        } else {
            xa_m4b_tmpl_reenc_code(lut, s, al_wrap((j + 1)), end, sub, st, al_wrap((pos + xa_air_m4b_tmpl_run_len(i, j))), ltbl, ev, tbl, ref_m, xa_air_m4b_tmpl_run(lut, s, i, j, acc), opens)
        }
    }
}

/// Re-encode one `rt` item `(nm st)` from the trusted x86-64 template shards, returning `((nm len sha256 open-offs) . ref-m)`.
// local
fn xa_m4b_reencode_rt_one(index: Val, o2_p: Val, nm: Val, st: Val, tbl: Val, ref_m: Val) -> Val {
    let o1 = xa_sb_get_val(nm, al_at(index, 3));
    let o2 = (if al_truthy(&(o2_p)) { xa_sb_get_val(nm, al_at(index, 5)) } else { None });
    let start = (if o2.is_none() { o1 } else { o2 });
    if start.is_none() {
        panic!("{}", concat("rt item missing from trusted x86-64 template shards: ", nm));
    } else {
        let sub = al_at(al_at(index, 0), (start & 15));
        let s = al_at(sub, 0);
        let dict_2 = al_at(sub, 1);
        let lut = al_at(index, 4);
        let off = (start >> 4);
        let end = string_find(s, "\n", off);
        let hend = xa_air_m4b_tmpl_tok_end(s, al_wrap((off + 3)), end);
        let i1 = xa_air_m4b_tmpl_skip_deps(s, al_wrap((hend + 1)), end);
        let evr = xa_m4b_tmpl_scan_events(lut, s, i1, end, dict_2, HashMap::new());
        let i3 = xa_m4b_tmpl_skip_kind(s, head(evr), end, 37);
        let dfr = xa_m4b_tmpl_scan_defs(lut, s, i3, end, dict_2, st, HashMap::new());
        let i5 = xa_m4b_tmpl_skip_kind(s, head(dfr), end, 46);
        let cr = xa_m4b_tmpl_reenc_code(lut, s, i5, end, sub, st, 0, tail(dfr), tail(evr), tbl, ref_m, None, None);
        let bs = xa_chunks_to_bytes(reverse(nth(1, cr)));
        cons(vec![nm, nth(0, cr), xa_m4b_sha256_hex(bs), reverse(nth(2, cr))], nth(3, cr))
    }
}

/// Re-encode every `rt` item `(nm st)` from the trusted template shards, returning `(entries . ref-m)`.
// local
fn xa_m4b_reencode_rt_loop(rt_items: Val, index: Val, o2_p: Val, tbl: Val, ref_m: Val, acc: Val) -> Val {
    if rt_items.is_none() {
        cons(reverse(acc), ref_m)
    } else {
        let it = head(rt_items);
        let pr = xa_m4b_reencode_rt_one(index, o2_p, nth(0, it), nth(1, it), tbl, ref_m);
        xa_m4b_reencode_rt_loop(tail(rt_items), index, o2_p, tbl, tail(pr), cons(head(pr), acc))
    }
}

/// Build kept runtime routine name set map from `rt-items` (`((nm st) ...)`).
// local
fn xa_m4b_rt_kept_map(rt_items: Val, m: Val) -> Val {
    if rt_items.is_none() {
        m
    } else {
        xa_m4b_rt_kept_map(tail(rt_items), map_put(m, nth(0, head(rt_items)), true))
    }
}

/// Extract `(stub-name stub-va)` pairs for every top-level label in `ir` from `tbl1`.
// local
fn xa_m4b_collect_stub_vas(ir: Val, tbl1: Val, seen: Val, acc: Val) -> Val {
    if ir.is_none() {
        reverse(acc)
    } else {
        let ins = head(ir);
        if (pairp(ins) && (head(ins) == 0) && stringp(nth(1, ins))) {
            let nm = nth(1, ins);
            if (seen.contains_key(nm) || al_truthy(&(string_eq_at(nm, 0, ".")))) {
                xa_m4b_collect_stub_vas(tail(ir), tbl1, seen, acc)
            } else {
                let va = xa_lbl_get_val(nm, tbl1);
                xa_m4b_collect_stub_vas(tail(ir), tbl1, map_put(seen, nm, true), (if numberp(va) { cons(vec![nm, va], acc) } else { acc }))
            }
        } else {
            xa_m4b_collect_stub_vas(tail(ir), tbl1, seen, acc)
        }
    }
}

/// Reconstruct the shaken x86-64 trampoline bitmask directly from `cli-main-p` and defined stub labels in `tbl`.
// local
fn xa_m4b_pin_tramp_mask(cli_main_p: Val, tbl: Val) -> Val {
    let m0 = (if al_truthy(&(cli_main_p)) { 1 } else { 0 });
    let m1 = (if numberp(xa_lbl_get_val("rt_gc_entry", tbl)) { (m0 | 2) } else { m0 });
    let has_try = numberp(xa_lbl_get_val("rt_b_xa_try", tbl));
    let m2 = (if al_truthy(&(has_try)) { (m1 | 4) } else { (if numberp(xa_lbl_get_val("rt_catch_barrier", tbl)) { (m1 | 1024) } else { m1 }) });
    let m3 = (if numberp(xa_lbl_get_val("rt_clone_thread", tbl)) { (m2 | 8) } else { m2 });
    let m4 = (if numberp(xa_lbl_get_val("rt_sb_catch", tbl)) { (m3 | 16) } else { m3 });
    let m5 = (if numberp(xa_lbl_get_val("rt_tail_guard", tbl)) { (m4 | 32) } else { m4 });
    let m6 = (if numberp(xa_lbl_get_val("rt_call_clo_vec", tbl)) { (m5 | 64) } else { m5 });
    let m7 = (if numberp(xa_lbl_get_val("m4b_parse_cli_dashdash", tbl)) { (m6 | 128) } else { m6 });
    let m8 = (if numberp(xa_lbl_get_val("rt_sb_longjmp", tbl)) { (m7 | 256) } else { m7 });
    let m9 = (if numberp(xa_lbl_get_val("rt_crc32c_hw", tbl)) { (m8 | 512) } else { m8 });
    let m10 = (if numberp(xa_lbl_get_val("rt_x64_wr_slow", tbl)) { (m9 | 2048) } else { m9 });
    let m11 = (if numberp(xa_lbl_get_val("m4b_detect_sse41", tbl)) { (m10 | 4096) } else { m10 });
    if numberp(xa_lbl_get_val("m4b_detect_avx512vl_dq", tbl)) {
        (m11 | 8192)
    } else {
        m11
    }
}

/// Regenerate the contiguous trampoline + non-JIT stub prefix from `(xa-elf-code-off)` using the trusted generators
/// and resolve against `tbl`, returning `((tramp-len tramp-sha256 stub-vas) . ref-m)`.
// local
fn xa_m4b_pin_stubs(cli_main_p: Val, rt_items: Val, tbl: Val, vbase: Val, ref_m: Val) -> Val {
    let rt_kept = xa_m4b_rt_kept_map(rt_items, HashMap::new());
    let tramp_ir = xa_air_m4b_trampoline_ir_mask(xa_m4b_pin_tramp_mask(cli_main_p, tbl));
    let stub_ir = xa_air_m4b_nonjit_stubs_ir(rt_kept);
    let code0 = xa_elf_code_off();
    let sst0 = vec![code0, HashMap::new(), None];
    let sst1a = xa_stream_add_ir(tramp_ir, vbase, sst0);
    let sst1 = (if stub_ir.is_none() { sst1a } else { xa_stream_add_ir(stub_ir, vbase, sst1a) });
    let tbl1 = xa_m4b_merge_tbl(nth(1, sst1), tbl);
    let ref_m1 = xa_air_m4b_collect_codeacc_lbls(nth(2, sst1), ref_m);
    let chunks = xa_stream_resolve_loop(nth(2, sst1), tbl1, None);
    let bs = xa_chunks_to_bytes(chunks);
    let s0 = xa_m4b_collect_stub_vas(tramp_ir, tbl1, HashMap::new(), None);
    let s1 = xa_m4b_collect_stub_vas(stub_ir, tbl1, HashMap::new(), None);
    cons(vec![al_wrap((nth(0, sst1) - code0)), xa_m4b_sha256_hex(bs), xa_append_fast(s0, s1)], ref_m1)
}

/// Convert `(lbl . off)` pairs from `xa-rt-bss-split` into `(lbl off)` lists for S-expression serialization.
// local
fn xa_m4b_bss_pairs_to_lists(ps: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        xa_m4b_bss_pairs_to_lists(tail(ps), cons(vec![head(head(ps)), tail(head(ps))], acc))
    }
}

/// Validate that `ps` is a proper list of `(id . str)` pairs with non-negative integer ids and string values.
// local
fn xa_m4b_init_pairs_ok_p(ps: Val) -> Val {
    if ps.is_none() {
        true
    } else if (!pairp(ps)) {
        None
    } else if (pairp(head(ps)) && numberp(head(head(ps))) && (head(head(ps)) >= 0) && stringp(tail(head(ps)))) {
        xa_m4b_init_pairs_ok_p(tail(ps))
    } else {
        None
    }
}

/// Validate that `qs` is a proper list of `(qid . qval)` pairs with non-negative integer ids.
// local
fn xa_m4b_init_quos_ok_p(qs: Val) -> Val {
    if qs.is_none() {
        true
    } else if (!pairp(qs)) {
        None
    } else if (pairp(head(qs)) && numberp(head(head(qs))) && (head(head(qs)) >= 0)) {
        xa_m4b_init_quos_ok_p(tail(qs))
    } else {
        None
    }
}

/// Build a `str -> id` lookup map from validated `(id . str)` pairs.
// local
fn xa_m4b_init_pairs_to_map(ps: Val, m: Val) -> Val {
    if ps.is_none() {
        m
    } else {
        xa_m4b_init_pairs_to_map(tail(ps), map_put(m, tail(head(ps)), head(head(ps))))
    }
}

/// True when `ufns` contains a verified user function with label `flbl`.
// local
fn xa_m4b_ufn_has_p(ufns: Val, flbl: Val) -> Val {
    if ufns.is_none() {
        None
    } else if (nth(0, head(ufns)) == flbl) {
        true
    } else {
        xa_m4b_ufn_has_p(tail(ufns), flbl)
    }
}

/// Regenerate `xa_init_program` bytes from validated `init-args` using the trusted init generator and resolve against `tbl`.
/// Returns `((init-va init-len init-sha256) . ref-m)`.
// local
fn xa_m4b_pin_init(init_args: Val, ufns: Val, o2_p: Val, tbl: Val, vbase: Val, ref_m: Val) -> Val {
    if (!(pairp(init_args) && (xa_list_len(init_args) == 7))) {
        panic!("{}", "malformed init-args for xa_init_program regeneration");
    } else {
        let xcmid = nth(0, init_args);
        let top_fn = nth(1, init_args);
        let has_top = nth(2, init_args);
        let symord = nth(3, init_args);
        let bigord = nth(4, init_args);
        let strord = nth(5, init_args);
        let quos = nth(6, init_args);
        let init_va = xa_lbl_get_val("xa_init_program", tbl);
        if (!numberp(init_va)) {
            panic!("{}", "missing xa_init_program label in grounding table");
        } else if (!(numberp(xcmid) &&
            (xcmid >= 0) &&
            stringp(top_fn) &&
            (has_top.is_none() || al_eq(has_top, true)))) {
            panic!("{}", "invalid init-args header fields");
        } else if (al_truthy(&(has_top)) && (!(al_truthy(&(xa_m4b_ufn_has_p(ufns, concat("xfn_", top_fn))))))) {
            panic!("{}", concat("init-args top-fn is not a verified user function: ", top_fn));
        } else if (!(al_truthy(&(xa_m4b_init_pairs_ok_p(symord))) &&
            al_truthy(&(xa_m4b_init_pairs_ok_p(bigord))) &&
            al_truthy(&(xa_m4b_init_pairs_ok_p(strord))) &&
            al_truthy(&(xa_m4b_init_quos_ok_p(quos))))) {
            panic!("{}", "malformed init-args literal/quote tables");
        } else {
            let cmod_init = make_xa_cmod(
                None,
                None,
                xcmid,
                HashMap::new(),
                None,
                HashMap::new(),
                None,
                (if al_truthy(&(has_top)) { vec![true] } else { None }),
                HashMap::new(),
                xa_m4b_init_pairs_to_map(symord, HashMap::new()),
                reverse(symord),
                xa_m4b_init_pairs_to_map(strord, HashMap::new()),
                reverse(strord),
                xa_m4b_init_pairs_to_map(bigord, HashMap::new()),
                reverse(bigord),
                reverse(quos),
                None,
                HashMap::new(),
                HashMap::new(),
                None,
                HashMap::new(),
                None,
                "",
                None,
                o2_p,
                None,
                None
            );
            let pos0 = al_wrap((init_va - vbase));
            let res = xa_air_m4b_compile_init_program(cmod_init, top_fn, vec![pos0, HashMap::new(), None]);
            let sst1 = tail(res);
            let tbl1 = xa_m4b_merge_tbl(nth(1, sst1), tbl);
            let ref_m1 = xa_air_m4b_collect_codeacc_lbls(nth(2, sst1), ref_m);
            let chunks = xa_stream_resolve_loop(nth(2, sst1), tbl1, None);
            let bs = xa_chunks_to_bytes(chunks);
            cons(vec![init_va, al_wrap((nth(0, sst1) - pos0)), xa_m4b_sha256_hex(bs)], ref_m1)
        }
    }
}

/// Trusted verifier grounding entrypoint: independently rebuilds runtime `data-objs`, file-backed runtime data bytes,
/// relocated BSS, trampoline/stub prefix, `xa_init_program`, template-backed `rt` items, roots/fpre, and user `MACH-INSTS`.
pub fn xa_m4b_verify_grounding(req: Val) -> Val {
    let bclo_refs = nth(0, req);
    let jit_syms = nth(1, req);
    let datavaddr = nth(2, req);
    let vbase = nth(3, req);
    let lbl_pairs = nth(4, req);
    let ufns = nth(5, req);
    let rt_items = nth(6, req);
    let opts = nth(7, req);
    let init_args = nth(8, req);
    let o2_p = nth(0, opts);
    let cli_main_p = nth(1, opts);
    let core_roots = xa_air_rt_compact_core_roots();
    let err_roots = xa_air_m4b_tmpl_err_roots(core_roots, None);
    let fpre_names = map_keys(xa_be_x64_fpx_user_table());
    let tbl = xa_m4b_lbl_pairs_to_tbl(lbl_pairs, HashMap::new());
    let stub_pr = xa_m4b_pin_stubs(cli_main_p, rt_items, tbl, vbase, HashMap::new());
    let stub_pin = head(stub_pr);
    let index = xa_comp_tmpl_index(xa_air_m4b_tmpl_texts());
    let rt_pr = xa_m4b_reencode_rt_loop(rt_items, index, o2_p, tbl, tail(stub_pr), None);
    let rt_reenc = head(rt_pr);
    let u_pr = xa_m4b_reencode_user_loop(ufns, vbase, tbl, tail(rt_pr), None);
    let reenc = head(u_pr);
    let init_pr = xa_m4b_pin_init(init_args, ufns, o2_p, tbl, vbase, tail(u_pr));
    let init_pin = head(init_pr);
    let live_lbls = tail(init_pr);
    let rtdata = xa_air_m4b_rt_data_shaken(bclo_refs, jit_syms, live_lbls);
    let rt_split = xa_rt_bss_split(rtdata, 0, 49);
    let prd = xa_pass1_data(head(rt_split), 0, datavaddr, HashMap::new());
    let rtdsz = head(tail(prd));
    let rt_fb_objs = reverse(xa_m4b_data_objs_walk(head(prd), 0, datavaddr, None, 0, None));
    let rt_bss_size = head(tail(rt_split));
    let rt_bss_lbls = xa_m4b_bss_pairs_to_lists(tail(tail(rt_split)), None);
    let rt_fb_bytes = xa_chunks_to_bytes(reverse(xa_pass2_raw_loop(head(rt_split), 0, datavaddr, tbl, None)));
    let rt_fb_sha = xa_m4b_sha256_hex(rt_fb_bytes);
    vec![
        rt_fb_objs,
        rtdsz,
        rt_bss_size,
        rt_bss_lbls,
        core_roots,
        err_roots,
        fpre_names,
        reenc,
        rt_fb_sha,
        stub_pin,
        rt_reenc,
        init_pin
    ]
}

