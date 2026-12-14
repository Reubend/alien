// [Alien pure view (rust) | 217 fns, 0 structs | 22 effectful]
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

/// Convert total static quote image cell count `qs-cells` into exact `xa_qs_*` prefault helper roots.
// local
fn xa_air_m4b_qs_roots(qs_cells: Val) -> Val {
    if (qs_cells <= 0) {
        None
    } else if (qs_cells >= 65536) {
        vec!["rt_w2s_qs_prefault", "rt_w2s_qs_pf_kick"]
    } else {
        vec!["rt_w2s_qs_pf_kick"]
    }
}

/// Unpack parallel fused M4b worker results into chunks while merging JIT flags, static quote cell totals, and
/// deduplicated runtime refs (including exact bigint/quote initializer roots discovered per chunk).
pub fn xa_air_m4b_unpack_fused_loop(raw_vec: Val, idx: Val, n: Val, chunks_rev: Val, jit_p: Val, bseen: Val, bacc: Val, rseen: Val, racc: Val, qs_cells: Val) -> Val {
    if (idx >= n) {
        vec![xa_air_list_to_vec(reverse(chunks_rev)), jit_p, reverse(bacc), racc, qs_cells]
    } else {
        let it = al_at(raw_vec, idx);
        let pch = nth(0, it);
        let cjit = nth(1, it);
        let cbclos = nth(2, it);
        let crefs = nth(3, it);
        let njit = (if al_truthy(&(jit_p)) { jit_p } else { cjit });
        let cquos = nth(9, pch);
        let nqs = (if al_truthy(&(njit)) { qs_cells } else { xa_air_m4b_qs_cells_sum(cquos, qs_cells) });
        let qrefs0 = (if (al_truthy(&(njit)) || (nth(8, pch)).is_none()) { None } else { vec!["rt_cstr_to_num"] });
        let qrefs = (if al_truthy(&(njit)) { None } else { xa_air_rt_scan_quos_roots(cquos, None, qrefs0) });
        let crefs1 = (if qrefs.is_none() { crefs } else { xa_rev_prepend(qrefs, crefs) });
        let br = if al_truthy(&(njit)) {
            cons(bseen, bacc)
        } else {
            xa_air_m4b_dedup_refs_loop(cbclos, bseen, bacc)
        };
        let rr = if al_truthy(&(njit)) {
            cons(rseen, racc)
        } else {
            xa_air_m4b_dedup_refs_loop(crefs1, rseen, racc)
        };
        xa_air_m4b_unpack_fused_loop(raw_vec, al_wrap((idx + 1)), n, cons(pch, chunks_rev), njit, head(br), tail(br), head(rr), tail(rr), nqs)
    }
}

/// Select the raw (unlowered) portable runtime for an air-m4b x86-64 compile: (data rforms sigs lbl-map), the full
/// runtime when the program can JIT (using single-pass fast loading when templates exist), else shaken routines plus kept-name set.
pub fn xa_air_m4b_select_rt_raw(u_refs: Val, cmod0b: Val, uses_jit_p: Val, bclo_refs0: Val, has_quos_p: Val, bclo_tbl: Val) -> Val {
    xa_air_m4b_select_rt_raw_indexed(u_refs, cmod0b, uses_jit_p, bclo_refs0, has_quos_p, bclo_tbl, None)
}

/// Use dependency prefixes from the same index used by the linker, falling back to the raw graph for missing records.
/// With a complete index (every shard has its link line and every reached routine a record) a non-sandbox compile
/// selects, orders and filters the runtime from the tables alone (`xa-air-m4b-select-rt-tmpl`).
pub fn xa_air_m4b_select_rt_raw_indexed(u_refs: Val, cmod0b: Val, uses_jit_p: Val, bclo_refs0: Val, has_quos_p: Val, bclo_tbl: Val, index: Val) -> Val {
    xa_air_m4b_select_rt_raw_prep(u_refs, cmod0b, uses_jit_p, bclo_refs0, has_quos_p, bclo_tbl, index, None, true)
}

/// Select the runtime using the fused wave's preparation `prep` when available.
pub fn xa_air_m4b_select_rt_raw_prep(u_refs: Val, cmod0b: Val, uses_jit_p: Val, bclo_refs0: Val, has_quos_p: Val, bclo_tbl: Val, index: Val, prep: Val, compact_p: Val) -> Val {
    if al_truthy(&(uses_jit_p)) {
        if al_truthy(&(xa_air_m4b_tmpl_have_p())) {
            xa_comp_rt_full_fast()
        } else {
            xa_air_rt_full_raw_and_lbl_map()
        }
    } else {
        let cli_main_p = xa_air_m4b_main_export_p(cmod0b);
        let dd_p = al_or(
            xa_air_rt_in_list_p("rt_b_cli_args", u_refs),
            || xa_air_rt_in_list_p("rt_clo_cli_args", bclo_refs0)
        );
        let bclo_fns = xa_air_m4b_bclo_target_fns(bclo_refs0, bclo_tbl, None);
        let init_q = xa_air_rt_scan_quos_roots(
            xa_cmod_xcmquos(cmod0b),
            None,
            (if xa_cmod_xcmbigord(cmod0b).is_none() { None } else { vec!["rt_cstr_to_num"] })
        );
        let q_extra = (if pairp(has_quos_p) { has_quos_p } else { (if has_quos_p.is_none() { None } else { vec![
            "rt_w2s_qs_prefault",
            "rt_w2s_qs_pf_kick",
            "rt_w2p_alloc_vec_nil",
            "rt_b_cons",
            "rt_b_map_from_pairs",
            "rt_f64_box",
            "rt_cstr_to_num"
        ] }) });
        let u_all = xa_append_fast(bclo_fns, xa_append_fast(init_q, q_extra));
        let er0 = if al_truthy(&(compact_p)) {
            {
                let sb = xa_air_m4b_static_rt_roots_compact(dd_p);
                let s1 = (if al_truthy(&(cli_main_p)) { sb } else { xa_rev_prepend(xa_air_m4b_generic_cli_roots(), sb) });
                xa_rev_prepend(u_all, s1)
            }
        } else {
            xa_rev_prepend(
                q_extra,
                cons(
                    "rt_cstr_to_num",
                    cons(
                        "rt_f64_box",
                        cons("rt_w2p_alloc_vec_nil", xa_air_m4b_extra_roots_opts(cmod0b, bclo_refs0, bclo_tbl, None))
                    )
                )
            )
        };
        let roots = if al_truthy(&(cli_main_p)) {
            er0
        } else {
            xa_air_m4b_unbacked_jit_roots(u_refs, bclo_refs0, er0, compact_p)
        };
        let daemon_p = xa_air_m4b_daemon_export_p(cmod0b);
        let all_zero_p = (if (!al_truthy(&(cli_main_p))) { xa_air_m4b_exports_all_zero_p(cmod0b) } else { None });
        let has_repl_p = (if (!al_truthy(&(cli_main_p))) { xa_air_m4b_exports_has_repl_step_p(cmod0b) } else { None });
        let alts = if al_truthy(&(compact_p)) {
            xa_air_rt_compact_elf_alts_ext(
                u_refs,
                u_all,
                roots,
                daemon_p,
                cmod0b,
                cli_main_p,
                all_zero_p,
                has_repl_p
            )
        } else {
            None
        };
        let par_p = al_or(xa_air_rt_refs_use_par_p(u_refs), || xa_air_rt_refs_use_par_p(roots));
        let link_mode = (if al_truthy(&(compact_p)) { cons(sym("compact"), alts) } else { true });
        let fast = if (index.is_none() || al_truthy(&(xa_cmod_sandbox_p(cmod0b)))) {
            None
        } else {
            xa_air_m4b_select_rt_tmpl_alts(index, u_refs, roots, bclo_tbl, prep, compact_p, alts, par_p)
        };
        if (!fast.is_none()) {
            fast
        } else {
            let r1 = xa_air_rt_shaken_raw_from_refs_opts("x86-64", u_refs, roots, link_mode, index);
            let v1 = nth(4, r1);
            if (al_truthy(&(xa_sb_has_p("rt_b_xa_jit_sandbox_isolated", v1))) &&
                (!(al_truthy(&(xa_sb_has_p("rt_sandbox_worker_main", v1)))))) {
                xa_air_rt_shaken_raw_from_refs_opts(
                    "x86-64",
                    u_refs,
                    cons("rt_sandbox_worker_main", roots),
                    link_mode,
                    index
                )
            } else {
                r1
            }
        }
    }
}

/// Template-only runtime selection for a static x86-64 compile with explicit compact alias list `alts`.
// local
fn xa_air_m4b_select_rt_tmpl_alts(index: Val, u_refs: Val, roots: Val, bclo_tbl: Val, prep: Val, compact_p: Val, alts: Val, par_p: Val) -> Val {
    let li = xa_air_m4b_tmpl_standalone_link_info_alts(index, alts);
    if li.is_none() {
        None
    } else {
        let rnames = head(li);
        let recs = nth(2, li);
        let wl0 = if al_truthy(&(compact_p)) {
            xa_rev_prepend(xa_air_rt_compact_core_roots(), xa_rev_prepend(roots, u_refs))
        } else {
            xa_air_m4b_tmpl_err_roots(
                rnames,
                xa_rev_prepend(xa_air_rt_shake_core_roots(), xa_rev_prepend(roots, u_refs))
            )
        };
        let seed = if ((!al_truthy(&(compact_p))) &&
                (!prep.is_none()) &&
                (!((al_at(prep, 4)).is_none())) &&
                al_eq(compact_p, al_at(prep, 7)) &&
                (!al_truthy(&(par_p)))) {
            al_at(prep, 4)
        } else {
            HashMap::new()
        };
        let v0 = xa_air_m4b_tmpl_reach(wl0, seed, recs, head(tail(li)), bclo_tbl, index);
        let v1 = if ((!v0.is_none()) &&
                al_truthy(&(xa_sb_has_p("rt_b_xa_jit_sandbox_isolated", v0))) &&
                (!(al_truthy(&(xa_sb_has_p("rt_sandbox_worker_main", v0)))))) {
            xa_air_m4b_tmpl_reach(vec!["rt_sandbox_worker_main"], v0, recs, head(tail(li)), bclo_tbl, index)
        } else {
            v0
        };
        let kept = (if v1.is_none() { None } else { xa_air_m4b_tmpl_kept(rnames, v1, recs, None) });
        if (xa_list_len(kept) < 2) {
            None
        } else if prep.is_none() {
            vec![xa_comp_rt_live_data_select(v1), kept, None, None, v1]
        } else {
            let live = xa_air_rt_live_data_items(al_at(prep, 1), v1, None, None);
            vec![head(live), kept, None, None, v1, vec![tail(live)]]
        }
    }
}

/// Template-only runtime selection for a static x86-64 compile using the default standalone JIT alias set.
pub fn xa_air_m4b_select_rt_tmpl(index: Val, u_refs: Val, roots: Val, bclo_tbl: Val, prep: Val, compact_p: Val) -> Val {
    xa_air_m4b_select_rt_tmpl_alts(index, u_refs, roots, bclo_tbl, prep, compact_p, (if al_truthy(&(compact_p)) { xa_air_rt_standalone_jit_alts() } else { None }), true)
}

/// M4b Stage 2 from pre-scanned user runtime refs: shake (or keep whole for JIT hosts) and lower-compile the runtime,
/// stream trampolines + compat/stubs from offset 176 (or 272 when `jit-note-p` reserves the AIR JIT ELF note), and
/// collect `rt_jit_symtab` entries; returns (cmod sst bclo-refs jit-syms cli-main-p rt-kept).
pub fn xa_air_m4b_stage2_rt_from_refs(u_refs: Val, cmod0b: Val, uses_jit_p: Val, bclo_refs0: Val, has_quos_p: Val, jit_note_p: Val, compact_p: Val) -> Val {
    xa_air_m4b_stage2_rt_prep_tbl(u_refs, cmod0b, uses_jit_p, bclo_refs0, has_quos_p, jit_note_p, None, compact_p, None)
}

/// Link the selected runtime, reusing the fused wave's prepared index, trampolines, roots and data when available.
/// A JIT ELF note moves the code offset, so its link must rebuild the trampoline stream.
pub fn xa_air_m4b_stage2_rt_prep(u_refs: Val, cmod0b: Val, uses_jit_p: Val, bclo_refs0: Val, has_quos_p: Val, jit_note_p: Val, prep: Val, compact_p: Val) -> Val {
    xa_air_m4b_stage2_rt_prep_tbl(u_refs, cmod0b, uses_jit_p, bclo_refs0, has_quos_p, jit_note_p, prep, compact_p, None)
}

/// `xa-air-m4b-stage2-rt-prep` reusing a hoisted `bclo-tbl0` and lazily indexing only the needed template variant/pieces.
// local
fn xa_air_m4b_stage2_rt_prep_tbl(u_refs: Val, cmod0b: Val, uses_jit_p: Val, bclo_refs0: Val, has_quos_p: Val, jit_note_p: Val, prep: Val, compact_p: Val, bclo_tbl0: Val) -> Val {
    let bclo_tbl = (if bclo_tbl0.is_none() { xa_air_rt_bclo_table() } else { bclo_tbl0 });
    let index = if prep.is_none() {
        xa_comp_tmpl_index_fast(xa_air_m4b_tmpl_texts(), xa_cmod_o2_p(cmod0b))
    } else {
        al_at(prep, 5)
    };
    let raw = xa_air_m4b_select_rt_raw_prep(u_refs, cmod0b, uses_jit_p, bclo_refs0, has_quos_p, bclo_tbl, index, prep, compact_p);
    let rt_data = nth(0, raw);
    let rt_rforms = nth(1, raw);
    let rt_fn_lbl_map = nth(3, raw);
    let rt_kept = (if al_truthy(&(uses_jit_p)) { None } else { nth(4, raw) });
    let cli_main_p = (if (!al_truthy(&(uses_jit_p))) { xa_air_m4b_main_export_p(cmod0b) } else { None });
    let tramp_ir = if (al_truthy(&(compact_p)) && (!al_truthy(&(uses_jit_p)))) {
        xa_air_m4b_trampoline_ir_mask((xa_air_m4b_tramp_mask_from_kept(cli_main_p, rt_kept, u_refs, bclo_refs0) | (if al_truthy(&(xa_cmod_o2_p(cmod0b))) { 8192 } else { 0 })))
    } else {
        xa_air_m4b_trampoline_ir_opts(cli_main_p)
    };
    let sst1a = xa_stream_add_ir(
        tramp_ir,
        4194304,
        xa_stream_new(
            (if al_truthy(&(jit_note_p)) { xa_elf_air_jit_code_off() } else { xa_elf_code_off() }),
            None
        )
    );
    let sst1 = if al_truthy(&(uses_jit_p)) {
        xa_stream_add_ir(xa_air_m4b_jit_compat_ir(), 4194304, sst1a)
    } else {
        {
            let stubs = xa_air_m4b_nonjit_stubs_ir(rt_kept);
            if stubs.is_none() {
                sst1a
            } else {
                xa_stream_add_ir(stubs, 4194304, sst1a)
            }
        }
    };
    let rpr = xa_air_par_lower_compile_rt(
        rt_rforms,
        "x86-64",
        nth(2, raw),
        (if al_truthy(&(uses_jit_p)) { None } else { bclo_tbl }),
        rt_data,
        rt_fn_lbl_map,
        None,
        cmod0b,
        sst1,
        index
    );
    let cmod0d = nth(0, rpr);
    let sst2a = nth(1, rpr);
    let sst2 = if al_truthy(&(uses_jit_p)) {
        sst2a
    } else {
        vec![
            head(sst2a),
            xa_m4b_apply_zero_stub_lbls(xa_air_rt_zero_stub_alts(), nth(1, sst2a)),
            nth(2, sst2a)
        ]
    };
    let bclo_refs = (if al_truthy(&(uses_jit_p)) { map_keys(bclo_tbl) } else { (if pairp(nth(5, raw)) { xa_air_m4b_merge_bclos(bclo_refs0, xa_air_rt_bclo_refs_from_lists(nth(2, rpr), head(nth(5, raw)))) } else { xa_air_m4b_merge_bclos(
        bclo_refs0,
        xa_air_rt_bclo_refs_from_fn_lists(nth(2, rpr), rt_data, None, bclo_tbl)
    ) }) });
    let jit_syms = if al_truthy(&(uses_jit_p)) {
        {
            let rt_data0 = xa_air_m4b_rt_data_opts_tbl(bclo_refs, None, bclo_tbl);
            let def_lbls = xa_air_m4b_collect_data_lbls(rt_data0, xa_lbl_put("xa_bss_base", true, nth(1, sst2)));
            xa_air_rt_filter_defined_syms(
                xa_air_rt_jit_syms_x64(rt_fn_lbl_map, xa_be_x64_fpx_user_table()),
                def_lbls,
                None
            )
        }
    } else {
        None
    };
    vec![cmod0d, sst2, bclo_refs, jit_syms, cli_main_p, rt_kept]
}

/// Parallel worker lowering one slice of user defs to AIR-H and running H-opt -> H2L -> L-opt for M4b Stage 1.
pub fn xa_air_m4b_par_vhl_chunk(task: Val) -> Val {
    let base_did = nth(0, task);
    let chunk_defs = nth(1, task);
    let fn_sigs = nth(2, task);
    let top_fn = nth(3, task);
    let pure_clo = nth(4, task);
    let st0 = xa_air_l_mk_st(fn_sigs, HashMap::new(), None, base_did);
    let st0a = xa_air_l_st_set_opts(st0, pure_clo, None, None, top_fn);
    let lr = xa_air_l_lower_defs_loop(chunk_defs, st0a, None);
    if al_truthy(&(xa_air_err_p(lr))) {
        lr
    } else {
        let hfuncs = head(tail(lr));
        let chunk_data = tail(tail(lr));
        let data_kinds = xa_air_h2l_build_data_kinds(chunk_data, HashMap::new());
        let lfuncs = xa_air_par_vhl_list(hfuncs, data_kinds, None, None);
        xa_air_ok(cons(lfuncs, chunk_data))
    }
}

/// M4b Stage 1: prepare user module, lower & optimize user functions to AIR-L (parallel when large), and detect JIT/bclo usage.
// !caps: (!jit !io !try)
pub fn xa_air_m4b_stage1_user(forms: Val, caps_str: Val, shk: Val, pure: Val, o2: Val) -> Val {
    xa_air_m4b_stage1_user_mt(forms, caps_str, shk, pure, o2, None)
}

/// `xa-air-m4b-stage1-user` for a multi-target object build (`mt-opts` from xa-mt-opts-mk; nil = stock ELF64).
// !caps: (!jit !io !try)
pub fn xa_air_m4b_stage1_user_mt(forms: Val, caps_str: Val, shk: Val, pure: Val, o2: Val, mt_opts: Val) -> Val {
    xa_air_m4b_stage1_user_mt_opts(forms, caps_str, shk, pure, o2, mt_opts, None)
}

/// Prepare lowered user AIR for multi-target callers, checking it against unprivileged rules under sandboxing or a cap grant.
// !caps: (!jit !io !try)
pub fn xa_air_m4b_stage1_user_mt_opts(forms: Val, caps_str: Val, shk: Val, pure: Val, o2: Val, mt_opts: Val, preempt_p: Val) -> Val {
    xa_air_m4b_stage1_user_mt_fpc(forms, caps_str, shk, pure, o2, mt_opts, preempt_p, None)
}

/// `xa-air-m4b-stage1-user-mt-opts` threading an explicit `--fp-contract` override (`"fast"`, `"off"`, or `nil` for CLI fallback).
// !caps: (!jit !io !try)
pub fn xa_air_m4b_stage1_user_mt_fpc(forms: Val, caps_str: Val, shk: Val, pure: Val, o2: Val, mt_opts: Val, preempt_p: Val, fp_contract: Val) -> Val {
    let cmod00 = if mt_opts.is_none() {
        xa_xao_cmod_fp_contract_mode(
            xa_air_prep_cmod_opts(forms, caps_str, shk, None, pure, o2, None, None, true),
            fp_contract
        )
    } else {
        xa_xao_cmod_fp_contract_mode(
            xa_air_prep_cmod_core(
                forms,
                caps_str,
                shk,
                None,
                pure,
                o2,
                None,
                None,
                true,
                xa_air_cli_tc_mode(),
                None,
                None,
                mt_opts
            ),
            fp_contract
        )
    };
    let cmod0 = (if al_truthy(&(preempt_p)) { xa_cmod_with_acr_preempt(cmod00) } else { cmod00 });
    let top_fn = xa_air_pick_top_fn(xa_cmod_xcmfuns(cmod0), 0);
    let n_f0 = al_wrap((xa_list_len(xa_cmod_xcmfunord(cmod0)) + xa_list_len(xa_cmod_xcmtops(cmod0))));
    let fn_lbl_map0 = xa_air_build_fn_lbl_map(cmod0, top_fn);
    let sb = xa_cmod_sandbox_p(cmod0);
    let verify_p = (if al_truthy(&(sb)) { sb } else { (!xa_cmod_caps(cmod0).is_none()) });
    let par_p = (
        sb.is_none() &&
        (verify_p.is_none() && ((n_f0 >= 160) && xa_air_wproof_module_proposals_p(cmod0).is_none()))
    );
    let res_pr = if al_truthy(&(par_p)) {
        {
            let sr = xa_air_l_scan_cmod(cmod0, top_fn, None);
            if al_truthy(&(xa_air_err_p(sr))) {
                panic!("{}", tail(sr));
            } else {
                let fn_sigs = nth(0, tail(sr));
                let defs = nth(1, tail(sr));
                let pure_clo = xa_air_l_cmod_pure_clo_p(cmod0, true);
                let n_defs = xa_list_len(defs);
                let nworkers = 8;
                let qd = al_div(n_defs, nworkers);
                let rd = al_mod(n_defs, nworkers);
                let tasks = xa_air_split_chunks_loop(
                    defs,
                    0,
                    nworkers,
                    qd,
                    rd,
                    0,
                    1000000,
                    fn_sigs,
                    top_fn,
                    pure_clo,
                    None,
                    None,
                    None
                );
                let res_vec = pmap_vec(xa_air_m4b_par_vhl_chunk, tasks);
                let mpr = xa_air_merge_lower_chunks(res_vec, 0, None, None);
                let lfuncs = head(mpr);
                let mod_data = tail(mpr);
                let fn_lbl_map = xa_air_reg_lifted_lams_loop(lfuncs, fn_lbl_map0, 0);
                let cmod0b = xa_air_preintern_data_loop(mod_data, xa_air_emit_lam_clos(lfuncs, fn_lbl_map, top_fn, cmod0));
                let data_map = xa_air_build_data_map_loop(mod_data, HashMap::new());
                let lmod = xa_air_mk_mod("module", mod_data, lfuncs, vec!["target-independent"]);
                vec![fn_lbl_map, cmod0b, data_map, lmod]
            }
        }
    } else {
        {
            let lr = xa_air_l_lower_mod_cmod_opts(cmod0, top_fn, vec!["module", true, None]);
            let hmod = (if al_truthy(&(xa_air_err_p(lr))) { panic!("{}", tail(lr)) } else { tail(lr) });
            let mod_data = xa_air_mod_data(hmod);
            let data_map = xa_air_build_data_map_loop(mod_data, HashMap::new());
            let lmod = xa_air_opt_compile_hmod(None, hmod);
            let lfuncs = xa_air_mod_funcs(lmod);
            let fn_lbl_map = xa_air_reg_lifted_lams_loop(lfuncs, fn_lbl_map0, 0);
            let cmod0b = xa_air_preintern_data_loop(mod_data, xa_air_emit_lam_clos(lfuncs, fn_lbl_map, top_fn, cmod0));
            vec![fn_lbl_map, cmod0b, data_map, lmod]
        }
    };
    let fn_lbl_map = nth(0, res_pr);
    let cmod0b = nth(1, res_pr);
    let data_map = nth(2, res_pr);
    let lmod0 = nth(3, res_pr);
    let bclo_refs0 = xa_air_rt_collect_bclo_refs(lmod0, cmod0b);
    let uses_jit_p = xa_air_m4b_mod_uses_jit_p(lmod0, bclo_refs0);
    let lmod = if ((!al_truthy(&(uses_jit_p))) && xa_cmod_sandbox_p(cmod0b).is_none()) {
        xa_air_opt_no_sb2_mod(lmod0)
    } else {
        lmod0
    };
    let _verify = (if al_truthy(&(verify_p)) { xa_air_m4b_verify_user(lmod) } else { true });
    vec![top_fn, fn_lbl_map, cmod0b, data_map, lmod, uses_jit_p, bclo_refs0]
}

/// Abort before emission if user AIR violates the module verifier's unprivileged rules.
pub fn xa_air_m4b_verify_user(lmod: Val) -> Val {
    xa_air_m4b_require_verified(xa_air_verify_mod_opts(lmod, None))
}

/// Convert a verifier failure into a compiler diagnostic before any user code emission.
pub fn xa_air_m4b_require_verified(res: Val) -> Val {
    if al_truthy(&(head(res))) {
        true
    } else {
        panic!("{}", xa_air_drv_join_errs(nth(1, res), ""));
    }
}

/// Collect exact x86-64 initializer runtime roots required by AIR functions `lfuncs` and module data `mod-data`.
// local
fn xa_air_m4b_mod_init_roots(lfuncs: Val, mod_data: Val) -> Val {
    xa_air_rt_scan_mod_data_roots(
        mod_data,
        true,
        (if al_truthy(&(xa_air_rt_scan_fns_immf_p(lfuncs))) { vec!["rt_b_f64"] } else { None })
    )
}

/// Build M4b runtime `.data` shaken directly by all labels referenced by `sst` and `udata` using a pre-built `bclo-tbl`.
// local
fn xa_air_m4b_rt_data_for_live_tbl(bclo_refs: Val, jit_syms: Val, uses_jit_p: Val, sst: Val, udata: Val, bclo_tbl: Val) -> Val {
    let live = if al_truthy(&(uses_jit_p)) {
        None
    } else {
        xa_air_m4b_collect_udata_lbls(udata, xa_air_m4b_collect_codeacc_lbls(nth(2, sst), HashMap::new()))
    };
    xa_air_m4b_rt_data_shaken_tbl(bclo_refs, jit_syms, live, bclo_tbl)
}

/// Build M4b runtime `.data` shaken directly by all labels referenced by `sst` and `udata` (full layout for JIT hosts).
// local
fn xa_air_m4b_rt_data_for_live(bclo_refs: Val, jit_syms: Val, uses_jit_p: Val, sst: Val, udata: Val) -> Val {
    xa_air_m4b_rt_data_for_live_tbl(bclo_refs, jit_syms, uses_jit_p, sst, udata, None)
}

/// M4b Stage 2 (`jit-note-p` reserves the AIR JIT ELF note) reusing a hoisted `bclo-tbl`.
// local
fn xa_air_m4b_stage2_rt_opts_tbl(lmod: Val, cmod0b: Val, uses_jit_p: Val, bclo_refs0: Val, jit_note_p: Val, bclo_tbl: Val) -> Val {
    let lfuncs = (if (al_truthy(&(uses_jit_p)) || lmod.is_none()) { None } else { xa_air_mod_funcs(lmod) });
    let u_refs = (if lfuncs.is_none() { None } else { xa_air_rt_shake_scan_mod_fns(lfuncs, None) });
    let q_roots = if (al_truthy(&(uses_jit_p)) || lmod.is_none()) {
        None
    } else {
        xa_air_m4b_mod_init_roots(lfuncs, xa_air_mod_data(lmod))
    };
    xa_air_m4b_stage2_rt_prep_tbl(u_refs, cmod0b, uses_jit_p, bclo_refs0, q_roots, jit_note_p, None, true, bclo_tbl)
}

/// M4b Stage 2 (`jit-note-p` reserves the AIR JIT ELF note): select full or shaken AIR runtime, emit trampolines +
/// compat/stubs, compile RT functions, and collect `rt_jit_symtab`.
pub fn xa_air_m4b_stage2_rt_opts(lmod: Val, cmod0b: Val, uses_jit_p: Val, bclo_refs0: Val, jit_note_p: Val) -> Val {
    xa_air_m4b_stage2_rt_opts_tbl(lmod, cmod0b, uses_jit_p, bclo_refs0, jit_note_p, None)
}

/// True iff an M4b x86-64 binary is a JIT-capable compiler host (it links the JIT runtime and exports `xa-jit-compile`),
/// so it carries the `M4B_X64_JIT_V01` ELF note that `alien --jit-aln` requires.
/// Get the named export's membership without rebuilding the full ordered exports list.
pub fn xa_air_m4b_jit_note_p(uses_jit_p: Val, cmod: Val) -> Val {
    if al_truthy(&(uses_jit_p)) {
        if al_truthy(&(xa_sb_has_p("xa-jit-compile", xa_cmod_xcmfuns(cmod)))) {
            if al_truthy(&(xa_str_in_list_p("xa-jit-compile", xa_cmod_xcmfunord(cmod)))) {
                {
                    let exports = xa_cmod_xcmexports(cmod);
                    if exports.is_none() {
                        (xa_sb_get_val("xa-jit-compile", xa_cmod_xcmlocals(cmod))).is_none()
                    } else {
                        xa_str_in_list_p("xa-jit-compile", exports)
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

/// M4b Stage 3: compile user AIR-L functions in parallel and append `xa_init_program`.
pub fn xa_air_m4b_stage3_compile(lfuncs: Val, fn_lbl_map: Val, data_map: Val, cmod0d: Val, top_fn: Val, sst2: Val) -> Val {
    let f_sp = xa_air_split_top_fn(lfuncs, top_fn, xa_cmod_xcmfuns(cmod0d), None, None);
    let fpr = xa_air_par_compile_fns(head(f_sp), None, fn_lbl_map, data_map, cmod0d, None, sst2);
    let cmod1 = xa_cmod_upd(head(fpr), _code, None);
    let sst3 = tail(fpr);
    let tpr = xa_air_compile_top_irs(tail(f_sp), fn_lbl_map, data_map, cmod1, None, None);
    let ipr = xa_air_m4b_compile_init_program(head(tpr), top_fn, sst3);
    let modf = head(ipr);
    let sstf = xa_air_stream_irs(tail(tpr), tail(ipr));
    cons(modf, sstf)
}

/// Compile forms into a full-featured M4b x86-64 ELF64 binary backed completely by the AIR-compiled runtime, honoring
/// `--profile` (per-function fids; the sequential path also disables inlining), `--check-contracts`, and `--trace`.
/// It first tries the overlapped pipeline (`xa-air-m4b-overlap-elf`). If that raises anything, the canonical sequential
/// pipeline runs instead, outside the trap, so every error (and which error wins) is exactly the canonical one.
// !caps: (!jit !io !try)
pub fn xa_compile_air_m4b_elf_full_prof(forms: Val, caps_str: Val, shk: Val, prof: Val, pure: Val, o2: Val, contracts: Val, trace_fn: Val) -> Val {
    let hd = xa_air_prep_cmod_head(
        forms,
        caps_str,
        shk,
        prof,
        pure,
        o2,
        contracts,
        trace_fn,
        true,
        xa_air_cli_tc_mode(),
        None,
        None,
        None
    );
    xa_air_m4b_elf_from_prep(al_at(hd, 0), al_at(hd, 1), o2, prof)
}

/// Verified builds materialize a whole user module and never retry with the unchecked fused pipeline.
// !caps: (!jit !io !try)
pub fn xa_air_m4b_elf_from_prep(mod1c: Val, mres0: Val, o2: Val, prof: Val) -> Val {
    let mod_ = xa_xao_cmod_fp_contract(mod1c);
    if al_truthy(&(xa_cli_verify_ir_p())) {
        xa_air_m4b_verified_cmod_elf(xa_air_prep_cmod_canon_tail(mod_, mres0, o2), prof)
    } else {
        let r = xa_try(
            (|| {
                xa_air_m4b_overlap_elf(mod_, mres0, o2, prof)
            })
        );
        if (al_at(r, 0) == sym("ok")) {
            al_at(r, 1)
        } else {
            xa_compile_air_m4b_cmod_elf(xa_air_prep_cmod_canon_tail(mod_, mres0, o2), prof)
        }
    }
}

/// Checked twin of `xa-compile-air-m4b-cmod-elf-chk`: the same `-O2` or `-O1` plan and optimization decisions, then one
/// sequential finish that verifies the optimized user AIR and every function's backend IR before emission.
// !caps: (!jit !try)
pub fn xa_air_m4b_verified_cmod_elf(cmod: Val, prof: Val) -> Val {
    let top_fn = xa_air_pick_top_fn(xa_cmod_xcmfuns(cmod), 0);
    let o2 = xa_cmod_o2_p(cmod);
    let no_inl = xa_air_m4b_no_inline_p(cmod, prof);
    let can_opt = ((!al_truthy(&(xa_cmod_sandbox_p(cmod)))) && no_inl.is_none());
    let inline_p = (if al_truthy(&(o2)) { can_opt } else { None });
    let o1_opt_p = if (!al_truthy(&(o2))) {
        if al_truthy(&(can_opt)) {
            (
                (al_wrap((xa_list_len(xa_cmod_xcmfunord(cmod)) + xa_list_len(xa_cmod_xcmtops(cmod)))) <= 4096) &&
                (!al_truthy(&(xa_air_m4b_pre_jit_p(cmod))))
            )
        } else {
            None
        }
    } else {
        None
    };
    let plan = (if al_truthy(&(inline_p)) { xa_air_m4b_inline_plan(cmod) } else { (if al_truthy(&(o1_opt_p)) { xa_air_m4b_o1_inline_plan(cmod) } else { HashMap::new() }) });
    if (al_truthy(&(inline_p)) && (plan.len() > 0)) {
        let pk = xa_air_m4b_o2_inline_pick(cmod, plan, top_fn);
        xa_air_m4b_finish_hmod_ir(nth(0, pk), top_fn, None, None, true, xa_air_mk_mod("module", nth(2, pk), nth(1, pk), vec!["target-independent"]), true)
    } else if (al_truthy(&(o1_opt_p)) && ((plan.len() > 0) || al_truthy(&(xa_air_m4b_o1_has_rmv_p(cmod))))) {
        let pk = xa_air_m4b_o1_opt_pick(cmod, plan, top_fn);
        xa_air_m4b_finish_hmod_ir(nth(0, pk), top_fn, None, None, true, xa_air_mk_mod("module", nth(2, pk), nth(1, pk), vec!["target-independent"]), true)
    } else {
        let lr = xa_air_l_lower_mod_cmod_opts(cmod, top_fn, vec!["module", true, None]);
        let hmod = (if al_truthy(&(xa_air_err_p(lr))) { panic!("{}", tail(lr)) } else { tail(lr) });
        xa_air_m4b_finish_hmod_ir(cmod, top_fn, prof, inline_p, no_inl, hmod, true)
    }
}

/// Overlapped back half of `xa-compile-air-m4b-elf-full-prof`: the pure validating type check (the `-O2` declared-type
/// precheck when it applies, else the final pass's generic checker) is deferred into the parallel codegen wave as one
/// more task. Every path runs a pending check before returning, and deferring changes no module, so a returned ELF is
/// byte-identical to the canonical one; on any raise the caller falls back to the canonical pipeline.
// !caps: (!jit !try)
pub fn xa_air_m4b_overlap_elf(mod1c: Val, mres0: Val, o2: Val, prof: Val) -> Val {
    let chk0 = if (al_truthy(&(o2)) && al_truthy(&(xa_o2_precheck_applies_p(mod1c)))) {
        vec![sym("o2pre"), mod1c, mres0]
    } else {
        None
    };
    let tl = xa_air_prep_cmod_tail(mod1c, mres0, o2, (!chk0.is_none()), chk0.is_none());
    let chk = (if chk0.is_none() { tail(tl) } else { chk0 });
    xa_compile_air_m4b_cmod_elf_chk(head(tl), prof, chk)
}

/// Test whether a lowercased symbol name is one of the four JIT/sandbox builtins requiring the full runtime.
pub fn xa_air_m4b_jit_bi_name_p(nm: Val) -> Val {
    (
        (nm == "xa-jit-call") ||
        (
            (nm == "xa-jit-sandbox") ||
            ((nm == "xa-jit-sandbox-stats") || (nm == "xa-jit-sandbox-isolated"))
        )
    )
}

/// Check whether any symbol inside an S-expression binder/pattern tree matches a JIT builtin name.
pub fn xa_air_m4b_sexp_has_jit_bi_p(stk: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if symbolp(x) {
            if al_truthy(&(xa_air_m4b_jit_bi_name_p(x.to_string()))) {
                true
            } else {
                xa_air_m4b_sexp_has_jit_bi_p(rem)
            }
        } else if pairp(x) {
            xa_air_m4b_sexp_has_jit_bi_p(cons(head(x), cons(tail(x), rem)))
        } else {
            xa_air_m4b_sexp_has_jit_bi_p(rem)
        }
    }
}

/// Push each element of a proper or dotted expression list onto the scan worklist `stk`.
pub fn xa_air_m4b_push_elems(xs: Val, stk: Val) -> Val {
    if pairp(xs) {
        xa_air_m4b_push_elems(tail(xs), cons(head(xs), stk))
    } else {
        stk
    }
}

/// Check whether any binder LHS in a `let`/`let*`/`par-let` binding list shadows a JIT builtin name, pushing RHS expressions onto `stk`.
pub fn xa_air_m4b_scan_let_bnds(bnds: Val, stk: Val) -> Val {
    if pairp(bnds).is_none() {
        cons(None, stk)
    } else if pairp(head(bnds)) {
        let b = head(bnds);
        if al_truthy(&(xa_air_m4b_sexp_has_jit_bi_p(vec![head(b)]))) {
            cons(true, None)
        } else {
            xa_air_m4b_scan_let_bnds(tail(bnds), xa_air_m4b_push_elems(tail(b), stk))
        }
    } else {
        xa_air_m4b_scan_let_bnds(tail(bnds), stk)
    }
}

/// Check whether any `match` arm pattern shadows a JIT builtin name, pushing arm body expressions onto `stk`.
pub fn xa_air_m4b_scan_match_arms(arms: Val, stk: Val) -> Val {
    if pairp(arms).is_none() {
        cons(None, stk)
    } else if pairp(head(arms)) {
        let arm = head(arms);
        if al_truthy(&(xa_air_m4b_sexp_has_jit_bi_p(vec![head(arm)]))) {
            cons(true, None)
        } else {
            xa_air_m4b_scan_match_arms(tail(arms), xa_air_m4b_push_elems(tail(arm), stk))
        }
    } else {
        xa_air_m4b_scan_match_arms(tail(arms), stk)
    }
}

/// Push test and body expressions of every `cond` clause onto `stk` without treating clauses as call forms.
pub fn xa_air_m4b_push_cond_cls(cls: Val, stk: Val) -> Val {
    if pairp(cls).is_none() {
        stk
    } else if pairp(head(cls)) {
        xa_air_m4b_push_cond_cls(tail(cls), xa_air_m4b_push_elems(head(cls), stk))
    } else {
        xa_air_m4b_push_cond_cls(tail(cls), stk)
    }
}

/// Push body expressions of every `case` clause onto `stk`, skipping quoted datum key heads.
pub fn xa_air_m4b_push_case_cls(cls: Val, stk: Val) -> Val {
    if pairp(cls).is_none() {
        stk
    } else if pairp(head(cls)) {
        xa_air_m4b_push_case_cls(tail(cls), xa_air_m4b_push_elems(tail(head(cls)), stk))
    } else {
        xa_air_m4b_push_case_cls(tail(cls), stk)
    }
}

/// Scan an unquoted expression worklist for unshadowed `(xa-jit-call ...)` / `(xa-jit-sandbox* ...)` calls.
pub fn xa_air_m4b_expr_jit_scan(stk: Val, found: Val) -> Val {
    if stk.is_none() {
        found
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if (!pairp(x)) {
            xa_air_m4b_expr_jit_scan(rem, found)
        } else {
            let hd = head(x);
            let tl = tail(x);
            if (!symbolp(hd)) {
                xa_air_m4b_expr_jit_scan(cons(hd, xa_air_m4b_push_elems(tl, rem)), found)
            } else if al_eq(hd, sym("quote")) {
                xa_air_m4b_expr_jit_scan(rem, found)
            } else if ((al_eq(hd, sym("let")) || al_eq(hd, sym("let*")) || al_eq(hd, sym("par-let"))) && pairp(tl)) {
                let br = xa_air_m4b_scan_let_bnds(head(tl), xa_air_m4b_push_elems(tail(tl), rem));
                if al_truthy(&(head(br))) {
                    None
                } else {
                    xa_air_m4b_expr_jit_scan(tail(br), found)
                }
            } else if ((al_eq(hd, sym("lambda")) || al_eq(hd, sym("mv-let")) || al_eq(hd, sym("bind"))) && pairp(tl)) {
                if al_truthy(&(xa_air_m4b_sexp_has_jit_bi_p(vec![head(tl)]))) {
                    None
                } else {
                    xa_air_m4b_expr_jit_scan(xa_air_m4b_push_elems(tail(tl), rem), found)
                }
            } else if (al_eq(hd, sym("match")) && pairp(tl)) {
                let mr = xa_air_m4b_scan_match_arms(tail(tl), cons(head(tl), rem));
                if al_truthy(&(head(mr))) {
                    None
                } else {
                    xa_air_m4b_expr_jit_scan(tail(mr), found)
                }
            } else if al_eq(hd, sym("cond")) {
                xa_air_m4b_expr_jit_scan(xa_air_m4b_push_cond_cls(tl, rem), found)
            } else if (al_eq(hd, sym("case")) && pairp(tl)) {
                xa_air_m4b_expr_jit_scan(xa_air_m4b_push_case_cls(tail(tl), cons(head(tl), rem)), found)
            } else {
                let hn = hd.to_string();
                if (hn == "__xa_vec_lit") {
                    xa_air_m4b_expr_jit_scan(rem, found)
                } else if ((!(hn == "xa-jit-call")) && al_truthy(&(xa_air_m4b_jit_bi_name_p(hn)))) {
                    xa_air_m4b_expr_jit_scan(xa_air_m4b_push_elems(tl, rem), true)
                } else {
                    xa_air_m4b_expr_jit_scan(xa_air_m4b_push_elems(tl, rem), found)
                }
            }
        }
    }
}

/// Scan reachable module functions for any unshadowed call to a JIT builtin so full RT linking can overlap user codegen.
pub fn xa_air_m4b_defuns_jit_call_p(names: Val, funs: Val) -> Val {
    if names.is_none() {
        None
    } else {
        let frec = tail(xa_sb_get(head(names), funs));
        let pnames = xa_param_names_list(nth(2, frec), None);
        if ((!al_truthy(&(xa_air_m4b_sexp_has_jit_bi_p(pnames)))) &&
            al_truthy(&(xa_air_m4b_expr_jit_scan(nth(3, frec), None)))) {
            true
        } else {
            xa_air_m4b_defuns_jit_call_p(tail(names), funs)
        }
    }
}

/// Conservative zero-false-positive pre-JIT check on `cmod0`: true if a JIT host entrypoint is defined or an unshadowed JIT builtin call exists.
pub fn xa_air_m4b_pre_jit_p(cmod0: Val) -> Val {
    let funs0 = xa_cmod_xcmfuns(cmod0);
    if ((!((xa_sb_get("xa-jit-compile", funs0)).is_none())) ||
        (!((xa_sb_get("xa-jit-compile-sandbox", funs0)).is_none())) ||
        (!((xa_sb_get("xa_jit_compile", funs0)).is_none())) ||
        (!((xa_sb_get("xa_jit_compile_sandbox", funs0)).is_none()))) {
        true
    } else if ((!((xa_sb_get("xa-jit-call", funs0)).is_none())) ||
        (!((xa_sb_get("xa-jit-sandbox", funs0)).is_none())) ||
        (!((xa_sb_get("xa-jit-sandbox-stats", funs0)).is_none())) ||
        (!((xa_sb_get("xa-jit-sandbox-isolated", funs0)).is_none()))) {
        None
    } else if al_truthy(&(xa_air_m4b_expr_jit_scan(xa_cmod_xcmtops(cmod0), None))) {
        true
    } else {
        xa_air_m4b_defuns_jit_call_p(xa_cmod_xcmfunord(cmod0), funs0)
    }
}

/// Check whether an AIR operand list contains an `imm-sym` (including nested `blk-ref`/`sw-arm` args) referencing any
/// JIT/sandbox runtime routine, closure, or AIR-H sandbox builtin name.
pub fn xa_air_m4b_ops_jit_p(ops: Val) -> Val {
    if ops.is_none() {
        None
    } else {
        let o = head(ops);
        let tg = (if pairp(o) { head(o) } else { None });
        if (al_eq(tg, sym("imm-sym")) &&
            al_truthy(&({
                let s = (nth(1, o)).to_string();
                al_or(
                    xa_air_m4b_full_runtime_ref_p(s),
                    || ((s == "xa-jit-sandbox") || ((s == "xa-jit-sandbox-stats") || (s == "xa-jit-sandbox-isolated")))
                )
            }))) {
            true
        } else if al_eq(tg, sym("blk-ref")) {
            xa_air_m4b_ops_jit_p(xa_append_fast(nth(2, o), tail(ops)))
        } else if al_eq(tg, sym("sw-arm")) {
            xa_air_m4b_ops_jit_p(cons(nth(2, o), tail(ops)))
        } else {
            xa_air_m4b_ops_jit_p(tail(ops))
        }
    }
}

/// Check whether any instruction in a block instruction vector references a JIT runtime symbol.
pub fn xa_air_m4b_insts_jit_p(insts: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        None
    } else if al_truthy(&(xa_air_m4b_ops_jit_p(xa_air_inst_args(al_at(insts, i))))) {
        true
    } else {
        xa_air_m4b_insts_jit_p(insts, al_wrap((i + 1)), n)
    }
}

/// Check whether any block of a lowered AIR function references a JIT runtime symbol.
pub fn xa_air_m4b_blks_jit_p(blks: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let b = al_at(blks, i);
        let ins = xa_air_blk_insts(b);
        if (al_truthy(&(xa_air_m4b_insts_jit_p(ins, 0, ins.len()))) ||
            al_truthy(&(xa_air_m4b_ops_jit_p(xa_air_term_args(xa_air_blk_term(b)))))) {
            true
        } else {
            xa_air_m4b_blks_jit_p(blks, al_wrap((i + 1)), n)
        }
    }
}

/// Exact JIT-requirement check over already-lowered AIR-H functions (exits on first JIT reference).
pub fn xa_air_m4b_hfuncs_jit_p(fns: Val) -> Val {
    if fns.is_none() {
        None
    } else {
        let fn_ = head(fns);
        let blks = xa_air_fn_blocks(fn_);
        if (al_truthy(&(xa_air_rt_jit_fn_name_p(xa_air_fn_name(fn_)))) ||
            al_truthy(&(xa_air_m4b_blks_jit_p(blks, 0, blks.len())))) {
            true
        } else {
            xa_air_m4b_hfuncs_jit_p(tail(fns))
        }
    }
}

/// Parallel fused worker compiling a slice of already-lowered AIR-H functions (H-opt -> H2L -> L-opt -> BE -> stream).
/// Supports `hoist-bclo = 'raw` (avoids cloning the 521-entry bclo HAMT across workers) and optional 7th `wopts` flag
/// `want-meta` returning `(nm fn-params b0-params)` for post-wave `hrel` validation.
pub fn xa_air_m4b_par_fused_hfunc_chunk(task: Val) -> Val {
    let base_id = nth(0, task);
    let chunk_hfuncs = nth(1, task);
    let cmodw = nth(2, task);
    let data_kinds = nth(3, task);
    let flm_in = nth(4, task);
    let fn_lbl_map = if ((!flm_in.is_none()) && flm_in.contains_key(sym("xa-fpx-preconditions"))) {
        flm_in
    } else {
        xa_be_x64_fpx_label_map(flm_in)
    };
    let data_map = nth(5, task);
    let top_fn = nth(6, task);
    let wopts = nth(7, task);
    let init_jit_p = nth(0, wopts);
    let prof = nth(1, wopts);
    let wt2 = tail(tail(wopts));
    let hoist_bclo = (if pairp(wt2) { head(wt2) } else { None });
    let hoist_tgt = (if (pairp(wt2) && pairp(tail(wt2))) { head(tail(wt2)) } else { None });
    let kd_ctx = if (pairp(wt2) && pairp(tail(wt2)) && pairp(tail(tail(wt2)))) {
        head(tail(tail(wt2)))
    } else {
        None
    };
    let wt5 = if (pairp(wt2) && pairp(tail(wt2)) && pairp(tail(tail(wt2)))) {
        tail(tail(tail(wt2)))
    } else {
        None
    };
    let ptw_facts = (if pairp(wt5) { head(wt5) } else { None });
    let want_meta = (if pairp(wt5) { (if pairp(tail(wt5)) { head(tail(wt5)) } else { None }) } else { None });
    let m0 = xa_cmod_upd(
        cmodw,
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
        xa_dws_dbg_worker(xa_cmod_xcmdbg(cmodw), base_id)
    );
    let bclo_tbl = (if al_truthy(&(init_jit_p)) { HashMap::new() } else { (if (!hoist_bclo.is_none()) { hoist_bclo } else { xa_air_rt_bclo_table() }) });
    let target = (if hoist_tgt.is_none() { xa_air_ra_target_x64() } else { hoist_tgt });
    let pctx = (if prof.is_none() { None } else { cons(xa_cmod_xcmfuns(m0), top_fn) });
    let res = xa_air_m4b_par_fused_chunk_loop_meta(
        chunk_hfuncs,
        data_kinds,
        fn_lbl_map,
        data_map,
        bclo_tbl,
        m0,
        xa_stream_new(0, None),
        None,
        target,
        init_jit_p,
        HashMap::new(),
        None,
        HashMap::new(),
        None,
        pctx,
        kd_ctx,
        ptw_facts,
        want_meta
    );
    let mf = nth(0, res);
    let csst = nth(1, res);
    let sdefs = nth(2, res);
    let jit0 = nth(3, res);
    let bseen0 = nth(4, res);
    let bacc0 = nth(5, res);
    let rt_refs = nth(6, res);
    let hmeta = nth(7, res);
    let mfd = xa_cmod_xcmdata(mf);
    let mfq = xa_cmod_xcmquos(mf);
    let b2 = if (al_truthy(&(jit0)) || mfd.is_none()) {
        cons(bseen0, bacc0)
    } else {
        xa_air_m4b_scan_sexp_bclos(mfd, bclo_tbl, bseen0, bacc0)
    };
    let b3 = if (al_truthy(&(jit0)) || mfq.is_none()) {
        b2
    } else {
        xa_air_m4b_scan_sexp_bclos(mfq, bclo_tbl, head(b2), tail(b2))
    };
    let bclos = (if al_truthy(&(jit0)) { None } else { reverse(tail(b3)) });
    let jit_f = (if al_truthy(&(jit0)) { jit0 } else { xa_air_m4b_any_full_runtime_ref_p(bclos) });
    let cpos0 = head(csst);
    let cpad = (if al_truthy(&(xa_cmod_o2_p(mf))) { xa_align32_pad(cpos0) } else { 0 });
    let cpos = al_wrap((cpos0 + cpad));
    let cacc = xa_push_nops(cpad, nth(2, csst));
    let packed = xa_par_pack_cacc(cacc, 0, None, None);
    let pchunk = vec![
        cpos,
        nth(0, packed),
        nth(1, packed),
        nth(2, packed),
        sdefs,
        xa_cmod_xcmcold(mf),
        xa_cmod_xcmsymord(mf),
        xa_cmod_xcmstrord(mf),
        xa_cmod_xcmbigord(mf),
        mfq,
        mfd,
        xa_cmod_xcmdbg(mf)
    ];
    if al_truthy(&(want_meta)) {
        vec![pchunk, jit_f, bclos, (if al_truthy(&(jit_f)) { None } else { rt_refs }), hmeta]
    } else {
        vec![pchunk, jit_f, bclos, (if al_truthy(&(jit_f)) { None } else { rt_refs })]
    }
}

/// Single-worker full-JIT RT compiler running inside the unified `pmap-vec` wave: loads raw RT forms, pre-interns
/// RT data, parses the template table, links all routines (with live fallback), packs bytes, and builds JIT sym candidates.
pub fn xa_comp_rt_par_full_worker(task: Val) -> Val {
    let base_id = nth(0, task);
    let mod1b = nth(1, task);
    let rt_fast = xa_comp_rt_full_fast();
    let rt_data = nth(0, rt_fast);
    let rt_rforms = nth(1, rt_fast);
    let rt_fn_lbl_map = nth(3, rt_fast);
    let m0a = xa_cmod_upd(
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
    let m0 = xa_air_preintern_data_loop(rt_data, m0a);
    let tmpl = xa_comp_tmpl_index(xa_air_m4b_tmpl_texts());
    let starts = xa_comp_rt_tmpl_starts(rt_rforms, tmpl, m0, None);
    let res = if (!starts.is_none()) {
        xa_comp_rt_tmpl_chunk_loop(starts, xa_cmod_xcmid(m0), m0, 0, None, None, None, None, tmpl)
    } else {
        {
            let full_forms = xa_air_rt_full_merged_forms();
            let sigs = xa_air_rt_scan_mod_sigs(full_forms, xa_air_rt_default_sigs());
            let full_lbl_map = xa_air_rt_add_tramp_lbls(xa_air_rt_hdr_lbl_loop(full_forms, HashMap::new()));
            let rt_dm = xa_be_x64_build_data_map_loop(rt_data, HashMap::new());
            let target = xa_air_ra_target_x64();
            xa_air_par_rt_lower_compile_loop(
                rt_rforms,
                "x86-64",
                sigs,
                None,
                full_lbl_map,
                rt_dm,
                m0,
                xa_stream_new(0, None),
                None,
                target,
                None,
                tmpl
            )
        }
    };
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
        xa_air_rt_jit_syms_x64(rt_fn_lbl_map, xa_be_x64_fpx_user_table())
    ]
}

/// Unified single-wave worker dispatching user def chunks, user AIR-H chunks, the full RT worker, and a deferred
/// frontend type check (`tychk`, see `xa-air-run-deferred-chk`) in one `pmap-vec`.
pub fn xa_air_m4b_unified_worker(task: Val) -> Val {
    let tag = head(task);
    if al_eq(tag, sym("tychk")) {
        xa_air_run_deferred_chk(tail(task))
    } else if al_eq(tag, sym("rt-full")) {
        xa_comp_rt_par_full_worker(tail(task))
    } else if al_eq(tag, sym("rt")) {
        xa_comp_rt_par_tmpl_chunk(tail(task))
    } else if al_eq(tag, sym("hfn")) {
        head(xa_air_m4b_par_fused_hfunc_chunk(tail(task)))
    } else {
        head(xa_air_m4b_par_fused_chunk(tail(task)))
    }
}

/// Pack LPT def chunks into a list of `xa-air-m4b-par-fused-chunk` tasks (tagged with `tag` when non-nil).
pub fn xa_air_m4b_mk_def_tasks(chunks: Val, k: Val, id0: Val, cmodw: Val, fn_sigs: Val, fn_lbl_map0: Val, top_fn: Val, wopts: Val, tag: Val, acc: Val) -> Val {
    if chunks.is_none() {
        reverse(acc)
    } else {
        let raw = vec![
            k,
            (id0 + ((k + 1) * 10000000)),
            ((k + 1) * 1000000),
            head(chunks),
            cmodw,
            fn_sigs,
            fn_lbl_map0,
            top_fn,
            wopts
        ];
        let item = (if tag.is_none() { raw } else { cons(tag, raw) });
        xa_air_m4b_mk_def_tasks(tail(chunks), al_wrap((k + 1)), id0, cmodw, fn_sigs, fn_lbl_map0, top_fn, wopts, tag, cons(item, acc))
    }
}

/// Pack LPT AIR-H function chunks into a list of `xa-air-m4b-par-fused-hfunc-chunk` tasks (tagged with `tag` when non-nil).
pub fn xa_air_m4b_mk_hfn_tasks(chunks: Val, k: Val, id0: Val, cmodw: Val, data_kinds: Val, fn_lbl_map: Val, data_map: Val, top_fn: Val, wopts: Val, tag: Val, acc: Val) -> Val {
    if chunks.is_none() {
        reverse(acc)
    } else {
        let raw = vec![
            (id0 + ((k + 1) * 10000000)),
            head(chunks),
            cmodw,
            data_kinds,
            fn_lbl_map,
            data_map,
            top_fn,
            wopts
        ];
        let item = (if tag.is_none() { raw } else { cons(tag, raw) });
        xa_air_m4b_mk_hfn_tasks(tail(chunks), al_wrap((k + 1)), id0, cmodw, data_kinds, fn_lbl_map, data_map, top_fn, wopts, tag, cons(item, acc))
    }
}

/// `pmap-vec` worker for a non-JIT fused wave: dispatches deferred type check (`tychk`), runtime prep (`rtprep`),
/// `bclo-tbl` construction (`bclotbl`), `ipa-hrel`/`kd-seeds`, order-preserving small-module buckets, and fused chunks.
pub fn xa_air_m4b_chk_wave_worker(task: Val) -> Val {
    let tag = head(task);
    if al_eq(tag, sym("tychk")) {
        xa_air_run_deferred_chk(tail(task))
    } else if al_eq(tag, sym("rtprep")) {
        xa_air_m4b_rt_prep(tail(task))
    } else if al_eq(tag, sym("bclotbl")) {
        xa_air_rt_bclo_table()
    } else if al_eq(tag, sym("hrel")) {
        xa_air_ipa_hrel_mod(head(tail(task)), tail(tail(task)))
    } else if al_eq(tag, sym("kdseeds")) {
        xa_air_opt_kd_collect_seeds(head(tail(task)), tail(tail(task)))
    } else if al_eq(tag, sym("kdscan")) {
        xa_air_m4b_kd_scan_only(head(tail(task)), tail(tail(task)))
    } else if al_eq(tag, sym("h2l")) {
        xa_air_m4b_par_h2l_bucket(tail(task))
    } else if al_eq(tag, sym("hl1")) {
        xa_air_m4b_par_hl1_bucket(tail(task))
    } else if al_eq(tag, sym("lpre")) {
        xa_air_m4b_par_lpre_bucket(tail(task))
    } else if al_eq(tag, sym("lpost")) {
        xa_air_m4b_par_lpost_bucket(tail(task))
    } else if al_eq(tag, sym("r2post")) {
        xa_air_m4b_par_r2post_bucket(tail(task))
    } else if al_eq(tag, sym("hfn")) {
        xa_air_m4b_par_fused_hfunc_chunk(tail(task))
    } else {
        xa_air_m4b_par_fused_chunk(tail(task))
    }
}

/// Runtime work a shaken static M4b compile needs from no user runtime reference, run as one more task of the fused user
/// wave (a worker that finished its chunks takes it while the slowest chunk finishes) instead of on the critical path
/// after the wave: the trampoline stream at the static code offset, the parsed non-PAL portable data records with their
/// builtin closures, the builtin closures of a module's data and quotes and of AIR data, the template index and the
/// template reachability closure of the roots every static ELF keeps (nil without complete templates). Transferring
/// them back costs the main thread far less than building them. `task` is (cmodp-or-nil ir-data-or-nil cli-main-p o2-p).
/// Returns #(trampoline-sst data-items cmod-bclos data-bclos visited index cli-main-p compact-p).
pub fn xa_air_m4b_rt_prep(task: Val) -> Val {
    xa_air_m4b_rt_prep_index(task, xa_comp_tmpl_index(xa_air_m4b_tmpl_texts()))
}

/// `xa-air-m4b-rt-prep` over a given template index (the template generator checks freshly built tables with it).
pub fn xa_air_m4b_rt_prep_index(task: Val, index: Val) -> Val {
    let cmodp = nth(0, task);
    let md = nth(1, task);
    let cli_main_p = nth(2, task);
    let bclo_tbl = xa_air_rt_bclo_table();
    let pal = xa_air_rt_pal_data();
    let compact_p = true;
    let prep_alts = cons(cons("rt_sb_unlock_locks", "rt_sb_unlock_locks_nopar"), xa_air_rt_standalone_jit_alts());
    let li = xa_air_m4b_tmpl_standalone_link_info_alts(index, prep_alts);
    vec![
        xa_stream_add_ir(
            xa_air_m4b_trampoline_ir_opts(cli_main_p),
            4194304,
            xa_stream_new(xa_elf_code_off(), None)
        ),
        xa_air_rt_static_data_items(
            xa_air_rt_full_data_forms_pal(pal),
            xa_air_m4b_static_pal_labels(pal),
            bclo_tbl,
            None
        ),
        (if cmodp.is_none() { None } else { xa_air_rt_collect_bclo_refs(None, cmodp) }),
        if md.is_none() {
            None
        } else {
            reverse(tail(xa_air_rt_scan_sexp_bclos(md, bclo_tbl, HashMap::new(), None)))
        },
        if li.is_none() {
            None
        } else {
            xa_air_m4b_tmpl_reach(
                xa_air_m4b_tmpl_err_roots(
                    head(li),
                    xa_rev_prepend(xa_air_rt_shake_core_roots(), xa_air_m4b_static_rt_roots())
                ),
                HashMap::new(),
                nth(2, li),
                head(tail(li)),
                bclo_tbl,
                index
            )
        },
        index,
        cli_main_p,
        compact_p
    ]
}

/// The PAL-only data labels a static x86-64 ELF drops unconditionally (keeping `rt_d_ffi_*` gated by `rt_ffi_trap_msg`).
pub fn xa_air_m4b_static_pal_labels(pal: Val) -> Val {
    if al_truthy(&(xa_air_rt_static_target_p("x86-64"))) {
        xa_air_rt_pal_nonffi_label_set(pal, HashMap::new())
    } else {
        HashMap::new()
    }
}

/// Collect `v[i..k)` into a fresh vector, walking `k` down (used to drop the deferred-check slot from wave results).
pub fn xa_air_vec_from_loop(v: Val, i: Val, k: Val, acc: Val) -> Val {
    if (k <= i) {
        xa_air_list_to_vec(acc)
    } else {
        xa_air_vec_from_loop(v, i, al_wrap((k - 1)), cons(al_at(v, al_wrap((k - 1))), acc))
    }
}

/// Scan a `cmod`'s data and quote lists for builtin-closure references using a pre-built `bclo-tbl`.
// local
fn xa_air_m4b_cmod_bclos_tbl(cmod: Val, bclo_tbl: Val) -> Val {
    let d = xa_cmod_xcmdata(cmod);
    let q = xa_cmod_xcmquos(cmod);
    if (d.is_none() && q.is_none()) {
        None
    } else {
        let r0 = if d.is_none() {
            cons(HashMap::new(), None)
        } else {
            xa_air_rt_scan_sexp_bclos(d, bclo_tbl, HashMap::new(), None)
        };
        let r1 = (if q.is_none() { r0 } else { xa_air_rt_scan_sexp_bclos(q, bclo_tbl, head(r0), tail(r0)) });
        reverse(tail(r1))
    }
}

/// Results of a fused wave `tasks` (`hfn` or `def` chunk tasks) plus optional runtime preparation task `prep`
/// and deferred type check `chk`. Places `tychk` (and `rtprep` when present) at the head of the task vector so
/// long validation runs overlap from t=0 instead of forming a wave-end straggler. Returns (chunk-results . preparation).
pub fn xa_air_m4b_pmap_fused(tasks: Val, tag: Val, chk: Val, prep: Val) -> Val {
    let n = tasks.len();
    if (prep.is_none() && chk.is_none()) {
        cons(
            pmap_vec(
                if al_eq(tag, sym("hfn")) {
                    xa_air_m4b_par_fused_hfunc_chunk
                } else {
                    xa_air_m4b_par_fused_chunk
                },
                tasks
            ),
            None
        )
    } else if prep.is_none() {
        let tlist = cons(cons(sym("tychk"), chk), xa_air_m4b_tag_tasks_loop(tasks, tag, al_wrap((n - 1)), None));
        let rv = pmap_vec(xa_air_m4b_chk_wave_worker, xa_air_list_to_vec(tlist));
        cons(xa_air_vec_from_loop(rv, 1, al_wrap((n + 1)), None), None)
    } else if chk.is_none() {
        let tlist = cons(cons(sym("rtprep"), prep), xa_air_m4b_tag_tasks_loop(tasks, tag, al_wrap((n - 1)), None));
        let rv = pmap_vec(xa_air_m4b_chk_wave_worker, xa_air_list_to_vec(tlist));
        cons(xa_air_vec_from_loop(rv, 1, al_wrap((n + 1)), None), al_at(rv, 0))
    } else {
        let tlist = cons(
            cons(sym("tychk"), chk),
            cons(cons(sym("rtprep"), prep), xa_air_m4b_tag_tasks_loop(tasks, tag, al_wrap((n - 1)), None))
        );
        let rv = pmap_vec(xa_air_m4b_chk_wave_worker, xa_air_list_to_vec(tlist));
        cons(xa_air_vec_from_loop(rv, 2, al_wrap((n + 2)), None), al_at(rv, 1))
    }
}

/// Tag every task of `tasks[0..i]` with `tag`, preserving order.
pub fn xa_air_m4b_tag_tasks_loop(tasks: Val, tag: Val, i: Val, acc: Val) -> Val {
    if (i < 0) {
        acc
    } else {
        xa_air_m4b_tag_tasks_loop(tasks, tag, al_wrap((i - 1)), cons(cons(tag, al_at(tasks, i)), acc))
    }
}

/// Execute User chunks, optional Top chunk, and the single full RT worker in ONE `pmap-vec` wave for full-JIT builds,
/// hiding all RT loading, template indexing, and linking completely behind user codegen, then emit the deterministic ELF64.
/// A pending deferred type check `chk` runs at task index 0 so it never becomes a tail straggler after user chunks.
pub fn xa_air_m4b_finish_unified_jit(cmodp: Val, top_fn: Val, user_tasks: Val, top_task: Val, k_user: Val, id_base: Val, chk: Val) -> Val {
    let has_top = (!top_task.is_none());
    let rt_off = (if al_truthy(&(has_top)) { al_wrap((k_user + 1)) } else { k_user });
    let cmodw_rt = xa_air_strip_cmod_worker(cmodp, xa_cmod_xcmprof(cmodp));
    let id_rt = (id_base + ((rt_off + 3) * 10000000));
    let rt_task = cons(sym("rt-full"), vec![id_rt, cmodw_rt]);
    let tail_tasks = (if al_truthy(&(has_top)) { vec![top_task, rt_task] } else { vec![rt_task] });
    let all_list = xa_append_fast(user_tasks, tail_tasks);
    let res_vec = if chk.is_none() {
        pmap_vec(xa_air_m4b_unified_worker, xa_air_list_to_vec(all_list))
    } else {
        {
            let rv = pmap_vec(xa_air_m4b_unified_worker, xa_air_list_to_vec(cons(cons(sym("tychk"), chk), all_list)));
            xa_air_vec_from_loop(rv, 1, rv.len(), None)
        }
    };
    let jit_note_p = xa_air_m4b_jit_note_p(true, cmodp);
    let sst0 = xa_stream_new(
        (if al_truthy(&(jit_note_p)) { xa_elf_air_jit_code_off() } else { xa_elf_code_off() }),
        None
    );
    let sst1a = xa_stream_add_ir(xa_air_m4b_trampoline_ir(), 4194304, sst0);
    let sst1 = xa_stream_add_ir(xa_air_m4b_jit_compat_ir(), 4194304, sst1a);
    let rpos0 = head(sst1);
    let rpad0 = xa_align32_pad(rpos0);
    let rpr = xa_par_merge_chunks_range(
        res_vec,
        rt_off,
        al_wrap((rt_off + 1)),
        cmodp,
        4194304,
        al_wrap((rpos0 + rpad0)),
        nth(1, sst1),
        xa_push_nops(rpad0, nth(2, sst1)),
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
    let cmod0d = head(rpr);
    let sst2 = tail(rpr);
    let rt_jit_cands = nth(11, al_at(res_vec, rt_off));
    let bclo_refs = map_keys(xa_air_rt_bclo_table());
    let rt_data0 = xa_air_m4b_rt_data_opts(bclo_refs, None);
    let def_lbls = xa_air_m4b_collect_data_lbls(rt_data0, xa_lbl_put("xa_bss_base", true, nth(1, sst2)));
    let jit_syms = xa_air_rt_filter_defined_syms(rt_jit_cands, def_lbls, None);
    let upos0 = head(sst2);
    let upad0 = xa_align32_pad(upos0);
    let fpr = xa_par_merge_chunks_range(
        res_vec,
        0,
        k_user,
        cmod0d,
        4194304,
        al_wrap((upos0 + upad0)),
        nth(1, sst2),
        xa_push_nops(upad0, nth(2, sst2)),
        xa_cmod_xcmcold(cmod0d),
        xa_cmod_xcmsyms(cmod0d),
        xa_cmod_xcmsymord(cmod0d),
        xa_cmod_xcmstrs(cmod0d),
        xa_cmod_xcmstrord(cmod0d),
        xa_cmod_xcmbigs(cmod0d),
        xa_cmod_xcmbigord(cmod0d),
        xa_cmod_xcmquos(cmod0d),
        xa_cmod_xcmdata(cmod0d),
        true
    );
    let top_cres = (if al_truthy(&(has_top)) { al_at(res_vec, k_user) } else { None });
    let cmod1a = xa_cmod_upd(head(fpr), _code, None);
    let cmod1b = (if top_cres.is_none() { cmod1a } else { xa_air_merge_chunk_cmod(top_cres, cmod1a) });
    let cmod1 = xa_cmod_upd(cmod1b, _id, (id_base + ((rt_off + 5) * 10000000)));
    let sst3 = tail(fpr);
    let iq = xa_air_m4b_compile_init_program_qs(cmod1, top_fn, sst3);
    let ipr = head(iq);
    let modf = head(ipr);
    let sstf0 = tail(ipr);
    let sstf = (if top_cres.is_none() { sstf0 } else { xa_air_append_chunk_code(top_cres, 4194304, sstf0) });
    let rtdata = xa_air_m4b_rt_data_opts(bclo_refs, jit_syms);
    let udata = xa_air_m4b_user_data_qs(modf, tail(iq));
    xa_dwarf_finish_elf(
        modf,
        sstf,
        rtdata,
        udata,
        (if al_truthy(&(jit_note_p)) { concat("M4B_X64_", "JIT_V01") } else { None })
    )
}

/// Compile already-lowered AIR-H functions in a parallel fused pipeline (LPT chunks + single-wave RT overlap when JIT),
/// overlapping `bclo-tbl`, deferred `chk`, and (at `-O2`) `ipa-hrel` behind user codegen with exact hit recompilation.
pub fn xa_air_m4b_finish_hmod_par(cmod0: Val, top_fn: Val, prof: Val, hfuncs: Val, mod_data: Val, chk: Val) -> Val {
    let fn_lbl_map0 = xa_air_build_fn_lbl_map(cmod0, top_fn);
    let dk0 = xa_air_h2l_build_data_kinds(mod_data, HashMap::new());
    let hfuncs0 = if (al_truthy(&(xa_air_m4b_rmv_any_p(hfuncs))) && (!al_truthy(&(xa_air_m4b_any_raw_mv_p(hfuncs))))) {
        xa_air_w13b_promote_mod(hfuncs, dk0)
    } else {
        hfuncs
    };
    let wcr = xa_air_wproof_certify_fns_opt(hfuncs0, dk0);
    let data_kinds = tail(wcr);
    let o2_p = xa_cmod_o2_p(cmod0);
    let hjit = xa_air_m4b_hfuncs_jit_p(hfuncs0);
    let cmod_d_sc = if al_truthy(&(hjit)) {
        cons(HashMap::new(), None)
    } else {
        xa_air_m4b_scan_sexp_bclos(xa_cmod_xcmdata(cmod0), sym("raw"), HashMap::new(), None)
    };
    let cmod_q_sc = if al_truthy(&(hjit)) {
        cmod_d_sc
    } else {
        xa_air_m4b_scan_sexp_bclos(xa_cmod_xcmquos(cmod0), sym("raw"), head(cmod_d_sc), tail(cmod_d_sc))
    };
    let md_raw_sc = if (al_truthy(&(hjit)) || mod_data.is_none()) {
        cmod_q_sc
    } else {
        xa_air_m4b_scan_sexp_bclos(mod_data, sym("raw"), head(cmod_q_sc), tail(cmod_q_sc))
    };
    let pre_jit_p = (if al_truthy(&(hjit)) { hjit } else { xa_air_m4b_any_full_runtime_ref_p(tail(md_raw_sc)) });
    let spec_hrel_p = None;
    let kd_ctx = (if al_truthy(&(spec_hrel_p)) { xa_air_m4b_kd_scan_only(head(wcr), mod_data) } else { (if al_truthy(&(o2_p)) { xa_air_opt_kd_collect_seeds(head(wcr), mod_data) } else { xa_air_m4b_kd_scan_only(head(wcr), mod_data) }) });
    let ptw = if (al_truthy(&(o2_p)) && prof.is_none()) {
        xa_air_pwf_ptw_par_prep(head(wcr), data_kinds, mod_data, fn_lbl_map0)
    } else {
        vec![head(wcr), None, None]
    };
    let reg_fns = (if (nth(2, ptw)).is_none() { hfuncs0 } else { xa_append_fast(hfuncs0, nth(2, ptw)) });
    let fn_lbl_map1 = xa_air_reg_lifted_lams_loop(reg_fns, fn_lbl_map0, 0);
    let cmod0b = xa_air_emit_lam_clos(reg_fns, fn_lbl_map1, top_fn, cmod0);
    let fn_lbl_map = xa_be_x64_fpx_label_map(fn_lbl_map1);
    let data_map = xa_air_build_data_map_loop(mod_data, HashMap::new());
    let cmodp = xa_air_preintern_data_loop(mod_data, cmod0b);
    let f_sp = xa_air_split_top_fn(nth(0, ptw), top_fn, xa_cmod_xcmfuns(cmodp), None, None);
    let l_sp = if (nth(1, ptw)).is_none() {
        cons(None, None)
    } else {
        xa_air_split_top_fn(nth(1, ptw), top_fn, xa_cmod_xcmfuns(cmodp), None, None)
    };
    let u_hfns = if head(l_sp).is_none() {
        head(f_sp)
    } else {
        xa_append_fast(head(f_sp), xa_air_pwf_ptw_tag(head(l_sp), None))
    };
    let top_hfns = if tail(l_sp).is_none() {
        tail(f_sp)
    } else {
        xa_append_fast(tail(f_sp), xa_air_pwf_ptw_tag(tail(l_sp), None))
    };
    let cmodw = xa_air_m4b_worker_cmod(cmodp, prof);
    let id0 = xa_cmod_xcmid(cmodp);
    let n_u = xa_list_len(u_hfns);
    let nchunks = xa_air_choose_nchunks(n_u, pre_jit_p);
    let u_weighted = if al_truthy(&(xa_sb_has_p(xa_air_wproof_tbl_key(), data_kinds))) {
        xa_air_weight_hfns_loop(u_hfns, None)
    } else {
        xa_air_weight_hfns_orig_loop(u_hfns, xa_air_hfn_weight_map(hfuncs0, HashMap::new()), None)
    };
    let u_chunks = xa_air_lpt_partition(u_weighted, nchunks);
    let k_user = xa_list_len(u_chunks);
    let target = xa_air_ra_target_x64();
    let ptw_facts = if head(l_sp).is_none() {
        None
    } else {
        cons(xa_be_x64_compute_nogc_fns(head(l_sp)), xa_be_x64_compute_nhr_fns(head(l_sp)))
    };
    let wopts = if al_truthy(&(pre_jit_p)) {
        vec![pre_jit_p, prof, None, target, kd_ctx, ptw_facts]
    } else {
        vec![pre_jit_p, prof, sym("raw"), target, kd_ctx, ptw_facts, spec_hrel_p]
    };
    if al_truthy(&(pre_jit_p)) {
        let u_tasks = xa_air_m4b_mk_hfn_tasks(u_chunks, 0, id0, cmodw, data_kinds, fn_lbl_map, data_map, top_fn, wopts, sym("hfn"), None);
        let top_task = if top_hfns.is_none() {
            None
        } else {
            cons(
                sym("hfn"),
                vec![
                    (id0 + ((k_user + 1) * 10000000)),
                    top_hfns,
                    cmodw,
                    data_kinds,
                    fn_lbl_map,
                    data_map,
                    top_fn,
                    wopts
                ]
            )
        };
        xa_air_m4b_finish_unified_jit(cmodp, top_fn, u_tasks, top_task, k_user, id0, chk)
    } else {
        let u_tasks = xa_air_m4b_mk_hfn_tasks(u_chunks, 0, id0, cmodw, data_kinds, fn_lbl_map, data_map, top_fn, wopts, None, None);
        let has_top = (!top_hfns.is_none());
        let all_tasks = xa_air_list_to_vec(
            if al_truthy(&(has_top)) {
                xa_append_fast(
                    u_tasks,
                    vec![
                        vec![
                            (id0 + ((k_user + 1) * 10000000)),
                            top_hfns,
                            cmodw,
                            data_kinds,
                            fn_lbl_map,
                            data_map,
                            top_fn,
                            wopts
                        ]
                    ]
                )
            } else {
                u_tasks
            }
        );
        let wr = xa_air_m4b_pmap_hfn_spec(all_tasks, chk, (if al_truthy(&(spec_hrel_p)) { cons(head(wcr), mod_data) } else { None }), kd_ctx);
        let raw_vec = nth(0, wr);
        let bclo_tbl = nth(1, wr);
        let top_raw = (if al_truthy(&(has_top)) { al_at(raw_vec, k_user) } else { None });
        let unp0 = xa_air_m4b_unpack_fused_loop(raw_vec, 0, k_user, None, pre_jit_p, HashMap::new(), None, HashMap::new(), None, 0);
        let unp = if top_raw.is_none() {
            unp0
        } else {
            {
                let t_unp = xa_air_m4b_unpack_fused_loop(vec![top_raw], 0, 1, None, nth(1, unp0), HashMap::new(), None, HashMap::new(), None, nth(4, unp0));
                let tj = nth(1, t_unp);
                let tb = (if al_truthy(&(tj)) { None } else { xa_air_m4b_merge_bclos(nth(2, t_unp), nth(2, unp0)) });
                let tr = (if al_truthy(&(tj)) { None } else { xa_append_fast(nth(3, t_unp), nth(3, unp0)) });
                vec![nth(0, unp0), tj, tb, tr, nth(4, t_unp)]
            }
        };
        let user_res_vec = nth(0, unp);
        let top_cres = (if top_raw.is_none() { None } else { nth(0, top_raw) });
        let jit_chunks = nth(1, unp);
        let chunk_bclos = if al_truthy(&(jit_chunks)) {
            None
        } else {
            xa_air_m4b_filter_bclos(nth(2, unp), bclo_tbl, None)
        };
        let u_refs = nth(3, unp);
        let qs_roots = xa_air_m4b_qs_roots(nth(4, unp));
        let md_bclos = if (al_truthy(&(jit_chunks)) || mod_data.is_none()) {
            None
        } else {
            reverse(tail(xa_air_rt_scan_sexp_bclos(mod_data, bclo_tbl, HashMap::new(), None)))
        };
        let cmod_bclos = (if al_truthy(&(jit_chunks)) { None } else { xa_air_m4b_cmod_bclos_tbl(cmodp, bclo_tbl) });
        let bclo_refs0 = if al_truthy(&(jit_chunks)) {
            None
        } else {
            xa_air_m4b_merge_bclos(chunk_bclos, xa_air_m4b_merge_bclos(md_bclos, cmod_bclos))
        };
        let uses_jit_p = if al_truthy(&(jit_chunks)) {
            jit_chunks
        } else {
            xa_air_m4b_any_full_runtime_ref_p(bclo_refs0)
        };
        if ((!al_truthy(&(pre_jit_p))) && al_truthy(&(uses_jit_p)) && xa_cmod_sandbox_p(cmodp).is_none()) {
            let wopts_j = vec![true, prof, None, target, kd_ctx, ptw_facts];
            let u_tasks_j = xa_air_m4b_mk_hfn_tasks(u_chunks, 0, id0, cmodw, data_kinds, fn_lbl_map, data_map, top_fn, wopts_j, sym("hfn"), None);
            let top_task_j = if top_hfns.is_none() {
                None
            } else {
                cons(
                    sym("hfn"),
                    vec![
                        (id0 + ((k_user + 1) * 10000000)),
                        top_hfns,
                        cmodw,
                        data_kinds,
                        fn_lbl_map,
                        data_map,
                        top_fn,
                        wopts_j
                    ]
                )
            };
            xa_air_m4b_finish_unified_jit(cmodp, top_fn, u_tasks_j, top_task_j, k_user, id0, None)
        } else {
            let jit_note_p = xa_air_m4b_jit_note_p(uses_jit_p, cmodp);
            let cmod_rt0 = xa_cmod_upd(cmodp, _id, (id0 + ((k_user + 3) * 10000000)));
            let s2 = xa_air_m4b_stage2_rt_prep_tbl(u_refs, cmod_rt0, uses_jit_p, bclo_refs0, qs_roots, jit_note_p, None, true, bclo_tbl);
            let cmod0d = nth(0, s2);
            let sst2 = nth(1, s2);
            let bclo_refs = nth(2, s2);
            let jit_syms = nth(3, s2);
            let pos0 = head(sst2);
            let pad0 = (if al_truthy(&(xa_cmod_o2_p(cmod0d))) { xa_align32_pad(pos0) } else { 0 });
            let pos0a = al_wrap((pos0 + pad0));
            let acc0a = xa_push_nops(pad0, nth(2, sst2));
            let fpr = xa_par_merge_chunks_opts(
                user_res_vec,
                0,
                cmod0d,
                4194304,
                pos0a,
                nth(1, sst2),
                acc0a,
                xa_cmod_xcmcold(cmod0d),
                xa_cmod_xcmsyms(cmod0d),
                xa_cmod_xcmsymord(cmod0d),
                xa_cmod_xcmstrs(cmod0d),
                xa_cmod_xcmstrord(cmod0d),
                xa_cmod_xcmbigs(cmod0d),
                xa_cmod_xcmbigord(cmod0d),
                xa_cmod_xcmquos(cmod0d),
                xa_cmod_xcmdata(cmod0d),
                true
            );
            let cmod1a = xa_cmod_upd(head(fpr), _code, None);
            let cmod1 = (if top_cres.is_none() { cmod1a } else { xa_air_merge_chunk_cmod(top_cres, cmod1a) });
            let sst3 = tail(fpr);
            let iq = xa_air_m4b_compile_init_program_qs(cmod1, top_fn, sst3);
            let ipr = head(iq);
            let modf = head(ipr);
            let sstf0 = tail(ipr);
            let sstf = (if top_cres.is_none() { sstf0 } else { xa_air_append_chunk_code(top_cres, 4194304, sstf0) });
            let bclo_refs_f = if al_truthy(&(uses_jit_p)) {
                bclo_refs
            } else {
                xa_air_m4b_merge_bclos(bclo_refs, xa_air_m4b_cmod_bclos_tbl(modf, bclo_tbl))
            };
            let udata = xa_air_m4b_user_data_qs(modf, tail(iq));
            let rtdata = xa_air_m4b_rt_data_for_live_tbl(bclo_refs_f, jit_syms, uses_jit_p, sstf, udata, bclo_tbl);
            xa_dwarf_finish_elf(
                modf,
                sstf,
                rtdata,
                udata,
                (if al_truthy(&(jit_note_p)) { concat("M4B_X64_", "JIT_V01") } else { None })
            )
        }
    }
}

/// The candidates of `cands` the private screen picked (plan count >= 1).
// local
fn xa_air_m4b_inline_private_cands(names: Val, cands: Val, plan: Val, acc: Val) -> Val {
    if names.is_none() {
        acc
    } else if (plan.get(head(names)) > 0) {
        xa_air_m4b_inline_private_cands(tail(names), cands, plan, map_put(acc, head(names), cands.get(head(names))))
    } else {
        xa_air_m4b_inline_private_cands(tail(names), cands, plan, acc)
    }
}

/// The private names (plan entry >= 0) among `names`: only those may be dropped once nothing references them.
// local
fn xa_air_m4b_inline_shakeable(names: Val, plan: Val, acc: Val) -> Val {
    if names.is_none() {
        acc
    } else if (plan.get(head(names)) >= 0) {
        xa_air_m4b_inline_shakeable(tail(names), plan, map_put(acc, head(names), true))
    } else {
        xa_air_m4b_inline_shakeable(tail(names), plan, acc)
    }
}

/// True when a block of `bs` from `i` on is a loop header.
// local
fn xa_air_m4b_blks_loop_p(bs: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        None
    } else if al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(bs, i)), "loop-header"))) {
        true
    } else {
        xa_air_m4b_blks_loop_p(bs, al_wrap((i + 1)), n)
    }
}

/// AIR-H instruction count of `fn`, the thin budget's size measure (blocks cost nothing there: the straight-line blocks
/// an inlined site leaves behind are merged or fall through after legalization).
// local
fn xa_air_m4b_fn_insts(fn_: Val) -> Val {
    let bs = xa_air_fn_blocks(fn_);
    xa_air_opt_h_inline_count_insts_blks(bs, 0, bs.len(), 0)
}

/// Summed AIR-H instruction count of `fns`.
// local
fn xa_air_m4b_fns_insts(fns: Val, acc: Val) -> Val {
    if fns.is_none() {
        acc
    } else {
        xa_air_m4b_fns_insts(tail(fns), al_wrap((acc + xa_air_m4b_fn_insts(head(fns)))))
    }
}

/// One thin pass over `fns`: rewrite each function whose loop-carrying status equals `loops` with the thin callees `tc`,
/// keeping a rewrite only while the summed instruction growth fits `room`. Returns `(fns room changed)`.
// local
fn xa_air_m4b_thin_pass(fns: Val, tc: Val, thin: Val, loops: Val, room: Val, changed: Val, acc: Val) -> Val {
    if fns.is_none() {
        vec![reverse(acc), room, changed]
    } else {
        let fn_ = head(fns);
        let bs = xa_air_fn_blocks(fn_);
        let take = ((room > 0) && al_eq(loops, xa_air_m4b_blks_loop_p(bs, 0, bs.len())));
        let nf = if al_truthy(&(take)) {
            head(xa_air_m4b_inline_air_fns(vec![fn_], tc, thin, None))
        } else {
            fn_
        };
        let d = (if al_eq(nf, fn_) { 0 } else { al_wrap((xa_air_m4b_fn_insts(nf) - xa_air_m4b_fn_insts(fn_))) });
        let ok = ((!(al_eq(nf, fn_))) && (d <= room));
        xa_air_m4b_thin_pass(tail(fns), tc, thin, loops, (if al_truthy(&(ok)) { al_wrap((room - d)) } else { room }), (if al_truthy(&(changed)) { changed } else { ok }), cons((if al_truthy(&(ok)) { nf } else { fn_ }), acc))
    }
}

/// Index each function name to its declared AIR return-type list (mirrors `xa-air-opt-h-inline-build-rets-map`).
// local
// !unique: acc: !map, -> !map
fn xa_air_m4b_inl_rets_map(fns: Val, acc: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if fns.is_none() {
        acc
    } else {
        let fn_ = head(fns);
        xa_air_m4b_inl_rets_map(tail(fns), map_put(acc, xa_air_fn_name(fn_), xa_air_fn_rets(fn_)))
    }
}

/// Post-inline fold + single-pred CFG simplification on one changed `-O2` `loop-opt` function.
// local
fn xa_air_m4b_inl_fold_one(fn_: Val) -> Val {
    let f1 = xa_air_opt_h_fn_with_literals(fn_, None);
    let bs = xa_air_fn_blocks(f1);
    let nb = bs.len();
    if ((nb <= 1) || al_truthy(&(xa_air_opt_has_handler_p(bs, 0, nb)))) {
        f1
    } else {
        let sc = xa_air_opt_l_simp_cfg_core(bs, bs, xa_air_fn_blkidx(f1), xa_air_fn_valtbl(f1), None, None, true);
        if (nth(2, sc)).is_none() {
            f1
        } else {
            xa_air_opt_h_fn_with_literals(xa_air_opt_rebuild_fn_bi(f1, nth(0, sc), nth(1, sc)), None)
        }
    }
}

/// Tag each function of `fns` as `(weight . (idx . fn))` for LPT-balanced parallel local inlining.
// local
fn xa_air_m4b_inl_weight_idx(fns: Val, idx: i64, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else {
        let fn_ = head(fns);
        xa_air_m4b_inl_weight_idx(tail(fns), al_wrap((idx + 1)), cons(cons(xa_air_hfn_weight(fn_), cons(idx, fn_)), acc))
    }
}

/// Pack LPT buckets of `(idx . fn)` pairs into `pmap-vec` tasks sharing `cand-map`, `fix-m`, and `fold-p`.
// local
fn xa_air_m4b_inl_mk_tasks(buckets: Val, cand_map: Val, fix_m: Val, fold_p: Val, acc: Val) -> Val {
    if buckets.is_none() {
        xa_air_list_to_vec(reverse(acc))
    } else {
        xa_air_m4b_inl_mk_tasks(tail(buckets), cand_map, fix_m, fold_p, cons(vec![head(buckets), cand_map, fix_m, fold_p], acc))
    }
}

/// Worker inner loop running `xa-air-opt-h-inline-fn` and optional inter-pass `-O2` fold on one LPT bucket,
/// returning only `(idx . new-fn)` entries for functions that actually changed (zero transfer for unchanged functions).
// local
fn xa_air_m4b_inl_chunk_loop(items: Val, cand_map: Val, fix_m: Val, fold_p: Val, edits: Val) -> Val {
    if items.is_none() {
        edits
    } else {
        let it = head(items);
        let idx = head(it);
        let fn_ = tail(it);
        let f1 = xa_air_opt_h_inline_fn(fn_, cand_map, fix_m);
        if al_eq(f1, fn_) {
            xa_air_m4b_inl_chunk_loop(tail(items), cand_map, fix_m, fold_p, edits)
        } else {
            let f2 = if (al_truthy(&(fold_p)) && al_truthy(&(xa_air_ipa_loop_opt_p(f1)))) {
                xa_air_m4b_inl_fold_one(f1)
            } else {
                f1
            };
            xa_air_m4b_inl_chunk_loop(tail(items), cand_map, fix_m, fold_p, cons(cons(idx, f2), edits))
        }
    }
}

/// `pmap-vec` worker for one parallel AIR-H local-inlining LPT bucket.
// local
fn xa_air_m4b_inl_chunk_worker(task: Val) -> Val {
    xa_air_m4b_inl_chunk_loop(nth(0, task), nth(1, task), nth(2, task), nth(3, task), None)
}

/// Insert one bucket's `(idx . new-fn)` edits into `!map` `emap`.
// local
// !unique: emap: !map, -> !map
fn xa_air_m4b_inl_put_edits(edits: Val, emap: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if edits.is_none() {
        emap
    } else {
        let e = head(edits);
        xa_air_m4b_inl_put_edits(tail(edits), map_put(emap, head(e), tail(e)))
    }
}

/// Merge all parallel local-inlining worker edit lists in `rv[i..n)` into one `!map`.
// local
// !unique: emap: !map, -> !map
fn xa_air_m4b_inl_collect_edits(rv: Val, i: i64, n: i64, emap: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if (i >= n) {
        emap
    } else {
        xa_air_m4b_inl_collect_edits(rv, al_wrap((i + 1)), n, xa_air_m4b_inl_put_edits(al_at(rv, i), emap))
    }
}

/// Splice changed functions from `emap` back into `fns` in exact module order, keeping `eq` identity on unchanged entries.
// local
fn xa_air_m4b_inl_splice(fns: Val, idx: i64, emap: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else {
        let hit = emap.get(idx);
        xa_air_m4b_inl_splice(tail(fns), al_wrap((idx + 1)), emap, cons((if hit.is_none() { head(fns) } else { hit }), acc))
    }
}

/// Parallel bit-identical round of `xa-air-opt-h-inline-local-fns` (fusing `inline-fn` and inter-pass `-O2` fold).
// local
fn xa_air_m4b_inl_pass_loop(funcs: Val, data_kinds: Val, rets_map: Val, cand_map: Val, rem: i64) -> Val {
    if ((rem <= 0) || (cand_map.len() == 0)) {
        funcs
    } else {
        let devirt_fns = xa_air_opt_par_tc_devirt_fns(funcs, funcs, cand_map);
        let cand_map2 = if al_eq(devirt_fns, funcs) {
            cand_map
        } else {
            xa_air_opt_h_inline_update_cands(funcs, devirt_fns, data_kinds, rets_map, cand_map)
        };
        let fix_m = if al_truthy(&(xa_air_opt_h_mv_cands_p(map_keys(cand_map2), cand_map2))) {
            xa_air_opt_h_fn_slot_fix_build(xa_air_opt_h_filter_mv_fns(devirt_fns, None))
        } else {
            HashMap::new()
        };
        let fold_p = (rem > 1);
        let bks = xa_air_lpt_partition(xa_air_m4b_inl_weight_idx(devirt_fns, 0, None), 16);
        let rv = pmap_vec(xa_air_m4b_inl_chunk_worker, xa_air_m4b_inl_mk_tasks(bks, cand_map2, fix_m, fold_p, None));
        let emap = xa_air_m4b_inl_collect_edits(rv, 0, rv.len(), HashMap::new());
        if (emap.len() == 0) {
            devirt_fns
        } else {
            let pass1b = xa_air_m4b_inl_splice(devirt_fns, 0, emap, None);
            if (!al_truthy(&(fold_p))) {
                pass1b
            } else {
                let cand_next = xa_air_opt_h_inline_update_cands(devirt_fns, pass1b, data_kinds, rets_map, cand_map2);
                xa_air_m4b_inl_pass_loop(pass1b, data_kinds, rets_map, cand_next, al_wrap((rem - 1)))
            }
        }
    }
}

/// Split `funcs` into `k` contiguous chunks of size `q` (+1 for the first `r`) for parallel candidate screening.
// local
fn xa_air_m4b_inl_cands_tasks(funcs: Val, i: i64, k: i64, q: i64, r: i64, data_kinds: Val, rets_map: Val, acc: Val) -> Val {
    if (i >= k) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let sz = (if (i < r) { al_wrap((q + 1)) } else { q });
        let pr = xa_take_drop(funcs, sz, None);
        xa_air_m4b_inl_cands_tasks(tail(pr), al_wrap((i + 1)), k, q, r, data_kinds, rets_map, cons(vec![head(pr), data_kinds, rets_map], acc))
    }
}

/// `pmap-vec` worker returning only the eligible `(name . fn)` pairs for one candidate-screening slice.
// local
fn xa_air_m4b_inl_cands_worker(task: Val) -> Val {
    let cm = xa_air_opt_h_inline_build_cands_loop(nth(0, task), nth(1, task), nth(2, task), HashMap::new());
    xa_air_m4b_inl_map_to_pairs(map_keys(cm), cm, None)
}

/// Convert a small map `m` into `(key . val)` pairs for lightweight `pmap-vec` return.
// local
fn xa_air_m4b_inl_map_to_pairs(ks: Val, m: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        xa_air_m4b_inl_map_to_pairs(tail(ks), m, cons(cons(head(ks), m.get(head(ks))), acc))
    }
}

/// Merge worker candidate pair lists `rv[i..n)` into one `!map`.
// local
// !unique: acc: !map, -> !map
fn xa_air_m4b_inl_merge_cands(rv: Val, i: i64, n: i64, acc: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if (i >= n) {
        acc
    } else {
        xa_air_m4b_inl_merge_cands(rv, al_wrap((i + 1)), n, xa_air_m4b_inl_put_edits(al_at(rv, i), acc))
    }
}

/// Parallel bit-identical twin of `xa-air-opt-h-inline-local-fns` for large M4b modules (`>= 64` functions).
// local
fn xa_air_m4b_inline_local_par(funcs: Val, data_kinds: Val) -> Val {
    let n = xa_list_len(funcs);
    if (n < 64) {
        xa_air_opt_h_inline_local_fns(funcs, data_kinds)
    } else {
        let rets_map = xa_air_m4b_inl_rets_map(funcs, HashMap::new());
        let cand_map = if (n < 256) {
            xa_air_opt_h_inline_build_cands_loop(funcs, data_kinds, rets_map, HashMap::new())
        } else {
            {
                let k = 8;
                let q = al_wrap(al_div(n, k));
                let r = al_wrap((n - al_wrap((q * k))));
                let rv = pmap_vec(
                    xa_air_m4b_inl_cands_worker,
                    xa_air_m4b_inl_cands_tasks(funcs, 0, k, q, r, data_kinds, rets_map, None)
                );
                xa_air_m4b_inl_merge_cands(rv, 0, rv.len(), HashMap::new())
            }
        };
        xa_air_m4b_inl_pass_loop(funcs, data_kinds, rets_map, cand_map, (if al_truthy(&(xa_air_opt_par_any_loop_opt_p(funcs))) { 4 } else { 2 }))
    }
}

/// Worker rewriting one bucket of `(idx . fn)` pairs with `xa-air-m4b-inline-air-one`, returning only changed entries.
// local
fn xa_air_m4b_air_inl_chunk_loop(items: Val, cands: Val, thin: Val, edits: Val) -> Val {
    if items.is_none() {
        edits
    } else {
        let it = head(items);
        let fn_ = tail(it);
        let nf = xa_air_m4b_inline_air_one(fn_, cands, thin);
        xa_air_m4b_air_inl_chunk_loop(tail(items), cands, thin, (if al_eq(nf, fn_) { edits } else { cons(cons(head(it), nf), edits) }))
    }
}

/// `pmap-vec` worker for parallel `xa-air-m4b-inline-air-fns`.
// local
fn xa_air_m4b_air_inl_worker(task: Val) -> Val {
    xa_air_m4b_air_inl_chunk_loop(nth(0, task), nth(1, task), nth(2, task), None)
}

/// Pack LPT buckets for `xa-air-m4b-air-inl-worker`.
// local
fn xa_air_m4b_air_inl_tasks(buckets: Val, cands: Val, thin: Val, acc: Val) -> Val {
    if buckets.is_none() {
        xa_air_list_to_vec(reverse(acc))
    } else {
        xa_air_m4b_air_inl_tasks(tail(buckets), cands, thin, cons(vec![head(buckets), cands, thin], acc))
    }
}

/// Parallel bit-identical twin of `xa-air-m4b-inline-air-fns`, returning `fns` unchanged when no site matched.
// local
fn xa_air_m4b_inline_air_fns_par(fns: Val, cands: Val, thin: Val) -> Val {
    if (xa_list_len(fns) < 64) {
        xa_air_m4b_inline_air_fns(fns, cands, thin, None)
    } else {
        let bks = xa_air_lpt_partition(xa_air_m4b_inl_weight_idx(fns, 0, None), 16);
        let rv = pmap_vec(xa_air_m4b_air_inl_worker, xa_air_m4b_air_inl_tasks(bks, cands, thin, None));
        let emap = xa_air_m4b_inl_collect_edits(rv, 0, rv.len(), HashMap::new());
        if (emap.len() == 0) {
            fns
        } else {
            xa_air_m4b_inl_splice(fns, 0, emap, None)
        }
    }
}

/// Deterministic greedy thin-phase selector over precomputed per-function rewrites `emap`, preserving exact `room` order.
// local
fn xa_air_m4b_thin_pick(fns: Val, idx: i64, emap: Val, loops: Val, room: i64, changed: Val, acc: Val) -> Val {
    if fns.is_none() {
        vec![reverse(acc), room, changed]
    } else {
        let fn_ = head(fns);
        let nf = (if (room > 0) { emap.get(idx) } else { None });
        let bs = (if nf.is_none() { None } else { xa_air_fn_blocks(fn_) });
        let take = ((!nf.is_none()) && al_eq(loops, xa_air_m4b_blks_loop_p(bs, 0, bs.len())));
        let d = if al_truthy(&(take)) {
            al_wrap((xa_air_m4b_fn_insts(nf) - xa_air_m4b_fn_insts(fn_)))
        } else {
            0
        };
        let ok = (if al_truthy(&(take)) { (d <= room) } else { None });
        xa_air_m4b_thin_pick(tail(fns), al_wrap((idx + 1)), emap, loops, (if al_truthy(&(ok)) { al_wrap((room - d)) } else { room }), (if al_truthy(&(changed)) { changed } else { ok }), cons((if al_truthy(&(ok)) { nf } else { fn_ }), acc))
    }
}

/// Thin phase: inline the thin callees `tc` (thin set `thin`) outside cold blocks, loop-carrying functions first, while the
/// summed AIR-H instruction growth stays within 6% of the module's instructions plus the runtime estimate (thin sites
/// mostly fold away: each replaces a call, and with it the boxes of its `f64` arguments and result). Returns the
/// rewritten functions, or nil when nothing changed.
// local
fn xa_air_m4b_inline_thin_phase(fns: Val, tc: Val, thin: Val, rt_est: Val) -> Val {
    if (tc.len() == 0) {
        None
    } else {
        let room = al_wrap(al_div(al_wrap((6 * al_wrap((xa_air_m4b_fns_insts(fns, 0) + rt_est)))), 100));
        if (room <= 0) {
            None
        } else if (xa_list_len(fns) < 64) {
            let p1 = xa_air_m4b_thin_pass(fns, tc, thin, true, room, None, None);
            let p2 = xa_air_m4b_thin_pass(nth(0, p1), tc, thin, None, nth(1, p1), nth(2, p1), None);
            if al_truthy(&(nth(2, p2))) {
                nth(0, p2)
            } else {
                None
            }
        } else {
            let bks = xa_air_lpt_partition(xa_air_m4b_inl_weight_idx(fns, 0, None), 16);
            let rv = pmap_vec(xa_air_m4b_air_inl_worker, xa_air_m4b_air_inl_tasks(bks, tc, thin, None));
            let emap = xa_air_m4b_inl_collect_edits(rv, 0, rv.len(), HashMap::new());
            if (emap.len() == 0) {
                None
            } else {
                let p1 = xa_air_m4b_thin_pick(fns, 0, emap, true, room, None, None);
                let p2 = xa_air_m4b_thin_pick(nth(0, p1), 0, emap, None, nth(1, p1), nth(2, p1), None);
                if al_truthy(&(nth(2, p2))) {
                    nth(0, p2)
                } else {
                    None
                }
            }
        }
    }
}

/// Pre-plist stages of `xa-air-opt-h-inline-m4b-fns` using parallel local inlining: everything through `mv-stamp`,
/// stopping before `xa-air-ipa-plist-mod` (which only stamps `(kind list)` facts and never changes AIR instruction count).
// local
fn xa_air_m4b_opt_h_pre_plist(funcs: Val, data_kinds: Val) -> Val {
    let pre = xa_air_ipa_spec_hof(
        xa_air_sroa_clo_fns(xa_air_opt_h_known_clo_local(funcs), data_kinds),
        data_kinds
    );
    let loc = xa_air_m4b_inline_local_par(pre, data_kinds);
    xa_air_opt_h_mv_stamp_fns_dk(
        xa_air_w13b_promote_mod(
            xa_air_ipa_ret_sroa(
                xa_air_opt_h_inline_leaf_loops_fns(xa_air_ipa_spec_fixnum(loc), data_kinds),
                data_kinds
            ),
            data_kinds
        ),
        data_kinds
    )
}

/// Rewrite `fns` with the private candidates `pc` (at most 3 sites per caller), drop unreferenced `shk` names, and run
/// the generic AIR-H inliner up through `mv-stamp` (deferring count-invariant `xa-air-ipa-plist-mod` to the winning branch).
// local
fn xa_air_m4b_inline_apply_pre_plist(cmod: Val, fns: Val, pc: Val, shk: Val, kinds: Val) -> Val {
    let rw = (if (pc.len() == 0) { fns } else { xa_air_m4b_inline_air_fns_par(fns, pc, HashMap::new()) });
    let shaken = xa_air_m4b_inline_shake_fns(
        rw,
        shk,
        xa_air_m4b_inline_live_fns(rw, shk, HashMap::new()),
        HashMap::new(),
        None
    );
    cons(
        xa_cmod_upd(cmod, _funord, xa_air_m4b_inline_keep_ord(xa_cmod_xcmfunord(cmod), tail(shaken), None)),
        xa_air_m4b_opt_h_pre_plist(head(shaken), kinds)
    )
}

/// Inline the candidates of `ct` `(cands . thin)` into `fns`: budgeted thin phase first, then private picks under the
/// exact 1% AIR-H size guard; `xa-air-ipa-plist-mod` (which only stamps `(kind list)` facts and never alters instruction
/// counts) runs once on the winning branch instead of redundantly on a rejected private-pick attempt. Returns `(cmod . fns)`.
// local
fn xa_air_m4b_inline_phases(cmod: Val, fns: Val, ct: Val, plan: Val, kinds: Val) -> Val {
    let cands = head(ct);
    let thin = tail(ct);
    let rt_est = (if al_truthy(&(xa_air_m4b_hfuncs_jit_p(fns))) { 18000 } else { 6000 });
    let fns_t = xa_air_m4b_inline_thin_phase(fns, xa_air_m4b_inline_sub_map(map_keys(cands), cands, thin, HashMap::new()), thin, rt_est);
    let thin_ok = (!fns_t.is_none());
    let fns1 = (if al_truthy(&(thin_ok)) { fns_t } else { fns });
    let pc = xa_air_m4b_inline_private_cands(map_keys(cands), cands, plan, HashMap::new());
    let tshk = if al_truthy(&(thin_ok)) {
        xa_air_m4b_inline_shakeable(map_keys(thin), plan, HashMap::new())
    } else {
        HashMap::new()
    };
    let shk = xa_air_m4b_inline_shakeable(map_keys(pc), plan, tshk);
    let base = xa_air_m4b_count_fns_insts(fns1, 0);
    let r = if (pc.len() == 0) {
        None
    } else {
        xa_air_m4b_inline_apply_pre_plist(cmod, fns1, pc, shk, kinds)
    };
    let delta = (if r.is_none() { 0 } else { al_wrap((xa_air_m4b_count_fns_insts(tail(r), 0) - base)) });
    let win = (if ((!r.is_none()) && ((delta <= 0) || ((delta * 100) <= al_wrap((base + rt_est))))) { r } else { (if al_truthy(&(thin_ok)) { xa_air_m4b_inline_apply_pre_plist(cmod, fns_t, HashMap::new(), tshk, kinds) } else { cons(cmod, xa_air_m4b_opt_h_pre_plist(fns, kinds)) }) });
    cons(head(win), xa_air_ipa_plist_mod(tail(win), kinds))
}

/// Single-pass `-O2` inlining driver: lowers once, applies AIR-H private inlining + 1% AIR-H size guard, and compiles once
/// (a pending deferred type check `chk` rides zero-copy at index 0 of the parallel codegen wave, else runs before sequential codegen).
pub fn xa_air_m4b_o2_inline_single_pass(cmod: Val, plan0: Val, chk: Val) -> Val {
    let top_fn = xa_air_pick_top_fn(xa_cmod_xcmfuns(cmod), 0);
    let pk = xa_air_m4b_o2_inline_pick(cmod, plan0, top_fn);
    let final_cmod = nth(0, pk);
    let final_fns = nth(1, pk);
    let data = nth(2, pk);
    if (xa_list_len(final_fns) >= 64) {
        xa_air_m4b_finish_hmod_par(final_cmod, top_fn, None, final_fns, data, chk)
    } else {
        xa_air_m4b_finish_hmod_chk(final_cmod, top_fn, None, None, true, xa_air_mk_mod("module", data, final_fns, vec!["target-independent"]), None, chk)
    }
}

/// Lower once and apply the `-O2` inline plan, returning `(cmod fns data)`; shared by the stock and checked builds so
/// both inline identically. The plan gains the raw worker of each dual-entry candidate (xa-air-m4b-inline-plan-duals).
pub fn xa_air_m4b_o2_inline_pick(cmod: Val, plan0: Val, top_fn: Val) -> Val {
    let sr = xa_air_l_scan_cmod(cmod, top_fn, None);
    let sigs = (if al_truthy(&(xa_air_err_p(sr))) { panic!("{}", tail(sr)) } else { nth(0, tail(sr)) });
    let plan = xa_air_m4b_inline_plan_duals(map_keys(plan0), sigs, plan0);
    let defs = nth(1, tail(sr));
    let pure_clo = xa_air_l_cmod_pure_clo_p(cmod, true);
    let hd = xa_air_m4b_lower_defs_par(defs, sigs, top_fn, pure_clo);
    let fns = xa_air_l_tag_mod_locals(head(hd), cmod, top_fn, None);
    let data = tail(hd);
    let kinds = xa_air_opt_h_inline_build_data_kinds(data, HashMap::new());
    let ct = xa_air_m4b_inline_final_cands(
        xa_air_m4b_inline_air_candidates(
            fns,
            plan,
            sigs,
            kinds,
            xa_air_l_build_fn_map(fns, HashMap::new()),
            HashMap::new()
        ),
        plan
    );
    let picked = if (head(ct).len() == 0) {
        cons(cmod, xa_air_ipa_plist_mod(xa_air_m4b_opt_h_pre_plist(fns, kinds), kinds))
    } else {
        xa_air_m4b_inline_phases(cmod, fns, ct, plan, kinds)
    };
    vec![head(picked), tail(picked), data]
}

/// Back end of `xa-compile-air-m4b-elf-full-prof` on an already prepared module `cmod0` (the warm compile daemon prepares
/// it with a per-request `--no-typecheck`), returning the packed ELF64; `prof` enables per-function profiler fids.
/// Uses single-pass AIR-H inlining + parallel fused codegen at `-O2` when private inline candidates exist.
// !caps: (!jit !try)
pub fn xa_compile_air_m4b_cmod_elf(cmod: Val, prof: Val) -> Val {
    xa_compile_air_m4b_cmod_elf_chk(cmod, prof, None)
}

/// Single-pass `-O1` optimizer driver: lowers once, applies bounded tiny leaf `def-` inlining and closed-world in-place
/// `_rmv` unboxing + `raw-mv` promotion, and compiles once (parallel LPT codegen for >= 64 functions, overlapped small path below).
pub fn xa_air_m4b_o1_opt_single_pass(cmod: Val, plan0: Val, chk: Val) -> Val {
    let top_fn = xa_air_pick_top_fn(xa_cmod_xcmfuns(cmod), 0);
    let pk = xa_air_m4b_o1_opt_pick(cmod, plan0, top_fn);
    let final_cmod = nth(0, pk);
    let final_fns = nth(1, pk);
    let data = nth(2, pk);
    if (xa_list_len(final_fns) >= 64) {
        xa_air_m4b_finish_hmod_par(final_cmod, top_fn, None, final_fns, data, chk)
    } else {
        xa_air_m4b_finish_hmod_chk(final_cmod, top_fn, None, None, true, xa_air_mk_mod("module", data, final_fns, vec!["target-independent"]), None, chk)
    }
}

/// Lower once and apply `-O1` strictly trap-free tiny leaf inlining (without shaking helpers or cloning generic local
/// wrappers) plus closed-world in-place `_rmv` `f64` slot unboxing and `raw-mv` promotion. Returns `(cmod fns data)`.
pub fn xa_air_m4b_o1_opt_pick(cmod: Val, plan0: Val, top_fn: Val) -> Val {
    let sr = xa_air_l_scan_cmod(cmod, top_fn, None);
    let sigs = (if al_truthy(&(xa_air_err_p(sr))) { panic!("{}", tail(sr)) } else { nth(0, tail(sr)) });
    let plan = if (plan0.len() == 0) {
        plan0
    } else {
        xa_air_m4b_inline_plan_duals(map_keys(plan0), sigs, plan0)
    };
    let defs = nth(1, tail(sr));
    let pure_clo = xa_air_l_cmod_pure_clo_p(cmod, true);
    let hd = xa_air_m4b_lower_defs_par(defs, sigs, top_fn, pure_clo);
    let fns0 = xa_air_l_tag_mod_locals(head(hd), cmod, top_fn, None);
    let data = tail(hd);
    let kinds = xa_air_opt_h_inline_build_data_kinds(data, HashMap::new());
    let cands0 = if (plan.len() == 0) {
        HashMap::new()
    } else {
        xa_air_m4b_inline_air_candidates(
            fns0,
            plan,
            sigs,
            kinds,
            xa_air_l_build_fn_map(fns0, HashMap::new()),
            HashMap::new()
        )
    };
    let cp = if (cands0.len() == 0) {
        cons(HashMap::new(), HashMap::new())
    } else {
        xa_air_m4b_o1_leaf_cands(map_keys(cands0), cands0, plan, HashMap::new(), HashMap::new())
    };
    let cands = head(cp);
    let micro = tail(cp);
    let fns1 = if (cands.len() == 0) {
        fns0
    } else {
        {
            let thin = xa_air_m4b_name_set(map_keys(cands), HashMap::new());
            let room = al_wrap(al_div(al_wrap((15 * al_wrap((xa_air_m4b_fns_insts(fns0, 0) + 200)))), 1000));
            let p1 = xa_air_m4b_thin_pass(fns0, cands, thin, true, room, None, None);
            let p2 = if (micro.len() == 0) {
                p1
            } else {
                xa_air_m4b_thin_pass(nth(0, p1), micro, xa_air_m4b_name_set(map_keys(micro), HashMap::new()), None, nth(1, p1), nth(2, p1), None)
            };
            if al_truthy(&(nth(2, p2))) {
                xa_air_m4b_f64_clean_changed(fns0, nth(0, p2), kinds, None)
            } else {
                fns0
            }
        }
    };
    let fns1b = if (xa_list_len(fns1) < 64) {
        xa_air_opt_h_inline_local_fns(fns1, map_put(kinds, sym("keep-frames"), true))
    } else {
        fns1
    };
    let fns2 = xa_air_ipa_plist_mod(xa_air_m4b_o1_unbox_rmv_fns(fns1b, kinds), kinds);
    vec![cmod, fns2, data]
}

/// `xa-compile-air-m4b-cmod-elf` with a pending deferred frontend type check `chk` (or `nil`), which runs as a task of
/// the parallel codegen wave, or before codegen on the sequential paths. A `--caps` build inlines like any other: the
/// frontend has already checked the whole program against its grant, and every inlinee is capability-free
/// (xa-air-m4b-inline-capfree-p); only the sandbox (whose step budget counts calls) keeps its calls.
// !caps: (!jit !try)
pub fn xa_compile_air_m4b_cmod_elf_chk(cmod: Val, prof: Val, chk: Val) -> Val {
    let o2 = xa_cmod_o2_p(cmod);
    let can_opt = (
        (!al_truthy(&(xa_cmod_sandbox_p(cmod)))) &&
        (!(al_truthy(&(xa_air_m4b_no_inline_p(cmod, prof)))))
    );
    let n_f0 = al_wrap((xa_list_len(xa_cmod_xcmfunord(cmod)) + xa_list_len(xa_cmod_xcmtops(cmod))));
    let o1_small_p = if (!al_truthy(&(o2))) {
        if al_truthy(&(can_opt)) {
            ((n_f0 < 64) && (!al_truthy(&(xa_air_m4b_pre_jit_p(cmod)))))
        } else {
            None
        }
    } else {
        None
    };
    let plan = (if (al_truthy(&(o2)) && al_truthy(&(can_opt))) { xa_air_m4b_inline_plan(cmod) } else { (if al_truthy(&(o1_small_p)) { xa_air_m4b_o1_inline_plan(cmod) } else { HashMap::new() }) });
    if (al_truthy(&(o2)) && (plan.len() > 0)) {
        xa_air_m4b_o2_inline_single_pass(cmod, plan, chk)
    } else if (al_truthy(&(o1_small_p)) && ((plan.len() > 0) || al_truthy(&(xa_air_m4b_o1_has_rmv_p(cmod))))) {
        xa_air_m4b_o1_opt_single_pass(cmod, plan, chk)
    } else {
        xa_compile_air_m4b_cmod_elf_plan(cmod, prof, chk)
    }
}

/// Emit the M4b pipeline using LPT-balanced parallel fused chunks and single-wave RT overlap when JIT is detected; a
/// pending deferred type check `chk` rides at index 0 of the codegen wave, else runs before sequential codegen. Only
/// the sandbox selects the sequential uninlined path; a `--caps` grant changes no code generation.
// !caps: (!jit !try)
pub fn xa_compile_air_m4b_cmod_elf_plan(cmod0: Val, prof: Val, chk: Val) -> Val {
    let top_fn = xa_air_pick_top_fn(xa_cmod_xcmfuns(cmod0), 0);
    let n_f0 = al_wrap((xa_list_len(xa_cmod_xcmfunord(cmod0)) + xa_list_len(xa_cmod_xcmtops(cmod0))));
    let sb = xa_cmod_sandbox_p(cmod0);
    let no_inl = xa_air_m4b_no_inline_p(cmod0, prof);
    let inline_p = (if al_truthy(&(xa_cmod_o2_p(cmod0))) { (no_inl.is_none() && sb.is_none()) } else { None });
    let wp_p = if sb.is_none() {
        if (n_f0 >= 64) {
            al_or(
                xa_air_wproof_module_proposals_p(cmod0),
                || if al_truthy(&(xa_cmod_o2_p(cmod0))) {
                    if prof.is_none() {
                        (if (n_f0 <= 2048) { xa_air_pwf_utbl_pvec_p(xa_cmod_utbl(cmod0)) } else { None })
                    } else {
                        None
                    }
                } else {
                    None
                }
            )
        } else {
            None
        }
    } else {
        None
    };
    let par_fused_p = (sb.is_none() && ((n_f0 >= 64) && wp_p.is_none()));
    if al_truthy(&(par_fused_p)) {
        let sr = xa_air_l_scan_cmod(cmod0, top_fn, None);
        let fn_lbl_map0 = xa_be_x64_fpx_label_map(xa_air_add_scan_def_lbls(sr, xa_air_build_fn_lbl_map(cmod0, top_fn)));
        if al_truthy(&(xa_air_err_p(sr))) {
            panic!("{}", tail(sr));
        } else {
            let fn_sigs = nth(0, tail(sr));
            let d_sp = xa_air_split_top_defs(nth(1, tail(sr)), top_fn, None, None);
            let defs = head(d_sp);
            let top_defs = tail(d_sp);
            let pre_jit_p = xa_air_m4b_pre_jit_p(cmod0);
            let cmodp = xa_par_preintern_loop(
                xa_cmod_xcmtops(cmod0),
                xa_par_preintern_defuns(xa_cmod_xcmfunord(cmod0), cmod0)
            );
            let cmodw = xa_air_m4b_worker_cmod(cmodp, prof);
            let id0 = xa_cmod_xcmid(cmodp);
            let bclo_arg = (if al_truthy(&(pre_jit_p)) { None } else { sym("raw") });
            let target = xa_air_ra_target_x64();
            let pure_clo = xa_air_l_cmod_pure_clo_p(cmod0, true);
            let nchunks = xa_air_choose_nchunks(xa_list_len(defs), pre_jit_p);
            let o1_par_p = (
                (!al_truthy(&(xa_cmod_o2_p(cmod0)))) &&
                (sb.is_none() && (no_inl.is_none() && (!al_truthy(&(pre_jit_p)))))
            );
            let o1_prep = if al_truthy(&(o1_par_p)) {
                xa_air_m4b_o1_par_prep(cmod0, fn_sigs, defs, top_defs, top_fn, pure_clo, nchunks)
            } else {
                None
            };
            let u_chunks = if o1_prep.is_none() {
                xa_air_lpt_partition(xa_air_weight_defs_loop(defs, None), nchunks)
            } else {
                nth(0, o1_prep)
            };
            let has_rc = (if (!o1_prep.is_none()) { nth(1, o1_prep) } else { None });
            let o1_std_ctx = if ((!o1_prep.is_none()) && ((nth(2, o1_prep)).len() > 0)) {
                vec![nth(2, o1_prep), nth(3, o1_prep), nth(4, o1_prep), None, None]
            } else {
                None
            };
            let o1_rmv_ctx = if al_truthy(&(has_rc)) {
                vec![nth(2, o1_prep), nth(3, o1_prep), nth(4, o1_prep), true, nth(5, o1_prep)]
            } else {
                None
            };
            let wopts = if o1_std_ctx.is_none() {
                vec![pre_jit_p, prof, inline_p, pure_clo, bclo_arg, target]
            } else {
                vec![pre_jit_p, prof, inline_p, pure_clo, bclo_arg, target, o1_std_ctx]
            };
            let wopts_rc = if o1_rmv_ctx.is_none() {
                wopts
            } else {
                vec![pre_jit_p, prof, inline_p, pure_clo, bclo_arg, target, o1_rmv_ctx]
            };
            let k_user = xa_list_len(u_chunks);
            if al_truthy(&(pre_jit_p)) {
                let u_tasks = xa_air_m4b_mk_def_tasks(u_chunks, 0, id0, cmodw, fn_sigs, fn_lbl_map0, top_fn, wopts, sym("def"), None);
                let top_task = if top_defs.is_none() {
                    None
                } else {
                    cons(
                        sym("def"),
                        vec![
                            k_user,
                            (id0 + ((k_user + 1) * 10000000)),
                            ((k_user + 1) * 1000000),
                            top_defs,
                            cmodw,
                            fn_sigs,
                            fn_lbl_map0,
                            top_fn,
                            wopts
                        ]
                    )
                };
                xa_air_m4b_finish_unified_jit(cmodp, top_fn, u_tasks, top_task, k_user, id0, chk)
            } else {
                let u_tasks = if al_truthy(&(has_rc)) {
                    cons(
                        vec![0, (id0 + 10000000), 1000000, head(u_chunks), cmodw, fn_sigs, fn_lbl_map0, top_fn, wopts_rc],
                        xa_air_m4b_mk_def_tasks(tail(u_chunks), 1, id0, cmodw, fn_sigs, fn_lbl_map0, top_fn, wopts, None, None)
                    )
                } else {
                    xa_air_m4b_mk_def_tasks(u_chunks, 0, id0, cmodw, fn_sigs, fn_lbl_map0, top_fn, wopts, None, None)
                };
                let has_top = (!top_defs.is_none());
                let all_tasks = xa_air_list_to_vec(
                    if al_truthy(&(has_top)) {
                        xa_append_fast(
                            u_tasks,
                            vec![
                                vec![
                                    k_user,
                                    (id0 + ((k_user + 1) * 10000000)),
                                    ((k_user + 1) * 1000000),
                                    top_defs,
                                    cmodw,
                                    fn_sigs,
                                    fn_lbl_map0,
                                    top_fn,
                                    wopts
                                ]
                            ]
                        )
                    } else {
                        u_tasks
                    }
                );
                let wave = xa_air_m4b_pmap_def_bclo(all_tasks, chk);
                let raw_vec = head(wave);
                let bclo_tbl = tail(wave);
                let top_raw = (if al_truthy(&(has_top)) { al_at(raw_vec, k_user) } else { None });
                let unp0 = xa_air_m4b_unpack_fused_loop(raw_vec, 0, k_user, None, pre_jit_p, HashMap::new(), None, HashMap::new(), None, 0);
                let unp = if top_raw.is_none() {
                    unp0
                } else {
                    {
                        let t_unp = xa_air_m4b_unpack_fused_loop(vec![top_raw], 0, 1, None, nth(1, unp0), HashMap::new(), None, HashMap::new(), None, nth(4, unp0));
                        let tj = nth(1, t_unp);
                        let tb = (if al_truthy(&(tj)) { None } else { xa_air_m4b_merge_bclos(nth(2, t_unp), nth(2, unp0)) });
                        let tr = (if al_truthy(&(tj)) { None } else { xa_append_fast(nth(3, t_unp), nth(3, unp0)) });
                        vec![nth(0, unp0), tj, tb, tr, nth(4, t_unp)]
                    }
                };
                let user_res_vec = nth(0, unp);
                let top_cres = (if top_raw.is_none() { None } else { nth(0, top_raw) });
                let jit_chunks = nth(1, unp);
                let chunk_bclos = if al_truthy(&(jit_chunks)) {
                    None
                } else {
                    xa_air_m4b_filter_bclos(nth(2, unp), bclo_tbl, None)
                };
                let u_refs = nth(3, unp);
                let qs_roots = xa_air_m4b_qs_roots(nth(4, unp));
                let cmod_bclos = (if al_truthy(&(jit_chunks)) { None } else { xa_air_m4b_cmod_bclos_tbl(cmodp, bclo_tbl) });
                let bclo_refs0 = (if al_truthy(&(jit_chunks)) { None } else { xa_air_m4b_merge_bclos(chunk_bclos, cmod_bclos) });
                let uses_jit_p = if al_truthy(&(jit_chunks)) {
                    jit_chunks
                } else {
                    xa_air_m4b_any_full_runtime_ref_p(bclo_refs0)
                };
                let jit_note_p = xa_air_m4b_jit_note_p(uses_jit_p, cmodp);
                let cmod_rt0 = xa_cmod_upd(cmodp, _id, (id0 + ((k_user + 3) * 10000000)));
                let s2 = xa_air_m4b_stage2_rt_prep_tbl(u_refs, cmod_rt0, uses_jit_p, bclo_refs0, qs_roots, jit_note_p, None, true, bclo_tbl);
                let cmod0d = nth(0, s2);
                let sst2 = nth(1, s2);
                let bclo_refs = nth(2, s2);
                let jit_syms = nth(3, s2);
                let pos0 = head(sst2);
                let pad0 = (if al_truthy(&(xa_cmod_o2_p(cmod0d))) { xa_align32_pad(pos0) } else { 0 });
                let pos0a = al_wrap((pos0 + pad0));
                let acc0a = xa_push_nops(pad0, nth(2, sst2));
                let fpr = xa_par_merge_chunks_opts(
                    user_res_vec,
                    0,
                    cmod0d,
                    4194304,
                    pos0a,
                    nth(1, sst2),
                    acc0a,
                    xa_cmod_xcmcold(cmod0d),
                    xa_cmod_xcmsyms(cmod0d),
                    xa_cmod_xcmsymord(cmod0d),
                    xa_cmod_xcmstrs(cmod0d),
                    xa_cmod_xcmstrord(cmod0d),
                    xa_cmod_xcmbigs(cmod0d),
                    xa_cmod_xcmbigord(cmod0d),
                    xa_cmod_xcmquos(cmod0d),
                    xa_cmod_xcmdata(cmod0d),
                    true
                );
                let cmod1a = xa_cmod_upd(head(fpr), _code, None);
                let cmod1 = (if top_cres.is_none() { cmod1a } else { xa_air_merge_chunk_cmod(top_cres, cmod1a) });
                let sst3 = tail(fpr);
                let iq = xa_air_m4b_compile_init_program_qs(cmod1, top_fn, sst3);
                let ipr = head(iq);
                let modf = head(ipr);
                let sstf0 = tail(ipr);
                let sstf = (if top_cres.is_none() { sstf0 } else { xa_air_append_chunk_code(top_cres, 4194304, sstf0) });
                let bclo_refs_f = if al_truthy(&(uses_jit_p)) {
                    bclo_refs
                } else {
                    xa_air_m4b_merge_bclos(bclo_refs, xa_air_m4b_cmod_bclos_tbl(modf, bclo_tbl))
                };
                let udata = xa_air_m4b_user_data_qs(modf, tail(iq));
                let rtdata = xa_air_m4b_rt_data_for_live_tbl(bclo_refs_f, jit_syms, uses_jit_p, sstf, udata, bclo_tbl);
                xa_dwarf_finish_elf(
                    modf,
                    sstf,
                    rtdata,
                    udata,
                    (if al_truthy(&(jit_note_p)) { concat("M4B_X64_", "JIT_V01") } else { None })
                )
            }
        }
    } else if al_truthy(&(wp_p)) {
        xa_air_m4b_wproof_route(cmod0, top_fn, prof, chk)
    } else {
        let lr = xa_air_l_lower_mod_cmod_opts(cmod0, top_fn, vec!["module", true, None]);
        let hmod = (if al_truthy(&(xa_air_err_p(lr))) { panic!("{}", tail(lr)) } else { tail(lr) });
        xa_air_m4b_finish_hmod_chk(cmod0, top_fn, prof, inline_p, no_inl, hmod, None, chk)
    }
}

/// Optimize the shared AIR-H module, then generate its runtime, user code, and ELF data.
pub fn xa_air_m4b_finish_hmod(cmod0: Val, top_fn: Val, prof: Val, inline_p: Val, no_inl: Val, hmod: Val) -> Val {
    xa_air_m4b_finish_hmod_chk(cmod0, top_fn, prof, inline_p, no_inl, hmod, None, None)
}

/// Verify the fully optimized module before emission and request post-RA checks for every user function.
pub fn xa_air_m4b_finish_hmod_ir(cmod0: Val, top_fn: Val, prof: Val, inline_p: Val, no_inl: Val, hmod: Val, verify_ir: Val) -> Val {
    xa_air_m4b_finish_hmod_chk(cmod0, top_fn, prof, inline_p, no_inl, hmod, verify_ir, None)
}

/// Order-preserving small-module M4b backend overlapping `chk`, `bclo-tbl`, `kd-seeds`, and per-function AIR opt waves.
// local
fn xa_air_m4b_finish_hmod_chk(cmod0: Val, top_fn: Val, prof: Val, inline_p: Val, no_inl: Val, hmod: Val, verify_ir: Val, chk: Val) -> Val {
    let fn_lbl_map0 = xa_air_build_fn_lbl_map(cmod0, top_fn);
    let hfuncs0 = xa_air_mod_funcs(hmod);
    let mod_data = xa_air_mod_data(hmod);
    let data_map = xa_air_build_data_map_loop(mod_data, HashMap::new());
    let hfuncs1 = if al_truthy(&(inline_p)) {
        xa_air_opt_h_inline_m4b_fns(hfuncs0, xa_air_opt_h_inline_build_data_kinds(mod_data, HashMap::new()))
    } else {
        hfuncs0
    };
    let hmod1 = if al_truthy(&(inline_p)) {
        xa_air_mk_mod(xa_air_mod_name(hmod), mod_data, hfuncs1, xa_air_mod_attrs(hmod))
    } else {
        hmod
    };
    let o0_p = al_eq(no_inl, sym("o0"));
    let par_small = (
        (!al_truthy(&(o0_p))) &&
        (verify_ir.is_none() && (xa_cmod_sandbox_p(cmod0).is_none() && (xa_list_len(hfuncs1) >= 4)))
    );
    let opt_res = if al_truthy(&(par_small)) {
        xa_air_m4b_opt_hmod_par_small(hmod1, (if al_truthy(&(inline_p)) { inline_p } else { no_inl }), xa_cmod_o2_p(cmod0), chk)
    } else {
        {
            let _c = xa_air_run_deferred_chk(chk);
            cons(
                xa_air_opt_compile_hmod_opts(o0_p, hmod1, (if al_truthy(&(inline_p)) { inline_p } else { no_inl })),
                None
            )
        }
    };
    let lmod0 = head(opt_res);
    let lfuncs0 = xa_air_mod_funcs(lmod0);
    let fn_lbl_map = xa_air_reg_lifted_lams_loop(lfuncs0, fn_lbl_map0, 0);
    let cmod0b = xa_air_preintern_data_loop(mod_data, xa_air_emit_lam_clos(lfuncs0, fn_lbl_map, top_fn, cmod0));
    let lmod0b = if prof.is_none() {
        lmod0
    } else {
        xa_air_mk_mod(
            xa_air_mod_name(lmod0),
            xa_air_mod_data(lmod0),
            xa_air_attach_prof_fids_loop(lfuncs0, xa_cmod_xcmfuns(cmod0b), top_fn, None),
            xa_air_mod_attrs(lmod0)
        )
    };
    let bclo_tbl = (if tail(opt_res).is_none() { xa_air_rt_bclo_table() } else { tail(opt_res) });
    let bclo_refs0 = xa_air_m4b_collect_bclo_refs_tbl(lmod0b, cmod0b, bclo_tbl);
    let uses_jit_p = xa_air_m4b_mod_uses_jit_p(lmod0b, bclo_refs0);
    let lmod = if ((!al_truthy(&(uses_jit_p))) && xa_cmod_sandbox_p(cmod0b).is_none()) {
        xa_air_opt_no_sb2_mod(lmod0b)
    } else {
        lmod0b
    };
    let _verify = (if al_truthy(&(verify_ir)) { xa_air_m4b_verify_user(lmod) } else { true });
    let jit_note_p = xa_air_m4b_jit_note_p(uses_jit_p, cmod0b);
    let s2 = xa_air_m4b_stage2_rt_opts_tbl(lmod, cmod0b, uses_jit_p, bclo_refs0, jit_note_p, bclo_tbl);
    let cmod0d = nth(0, s2);
    let sst2 = nth(1, s2);
    let bclo_refs = nth(2, s2);
    let jit_syms = nth(3, s2);
    let ipr = if al_truthy(&(verify_ir)) {
        xa_air_m4b_stage3_verified(xa_air_mod_funcs(lmod), fn_lbl_map, data_map, cmod0d, top_fn, sst2)
    } else {
        xa_air_m4b_stage3_compile(xa_air_mod_funcs(lmod), fn_lbl_map, data_map, cmod0d, top_fn, sst2)
    };
    let modf = head(ipr);
    let sstf = tail(ipr);
    let bclo_refs_f = if al_truthy(&(uses_jit_p)) {
        bclo_refs
    } else {
        xa_air_m4b_merge_bclos(bclo_refs, xa_air_m4b_cmod_bclos_tbl(modf, bclo_tbl))
    };
    let udata = xa_build_user_data_pooled(modf);
    let rtdata = xa_air_m4b_rt_data_for_live_tbl(bclo_refs_f, jit_syms, uses_jit_p, sstf, udata, bclo_tbl);
    xa_dwarf_finish_elf(
        modf,
        sstf,
        rtdata,
        udata,
        (if al_truthy(&(jit_note_p)) { concat("M4B_X64_", "JIT_V01") } else { None })
    )
}

/// Emit checked functions and top-level initialization in the same order as the stock ELF path.
/// Compile user AIR-L functions with the verified single-threaded IR pipeline, returning `(list modf sstf user-irs pre-init)`.
// local
fn xa_air_m4b_stage3_verified_irs(funcs: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, top_fn: Val, sst: Val) -> Val {
    let split = xa_air_split_top_fn(funcs, top_fn, xa_cmod_xcmfuns(cmod), None, None);
    let tgt = xa_air_ra_target_x64();
    let user = xa_obj_x64_compile_fns_td_ir(head(split), fn_lbl_map, data_map, cmod, tgt, None, true, None);
    let top = xa_obj_x64_compile_fns_td_ir(tail(split), fn_lbl_map, data_map, head(user), tgt, None, true, None);
    let init = xa_air_m4b_compile_init_program(head(top), top_fn, xa_air_stream_irs(tail(user), sst));
    vec![
        head(init),
        xa_air_stream_irs(tail(top), tail(init)),
        xa_append_fast(tail(user), tail(top)),
        head(top)
    ]
}

// local
fn xa_air_m4b_stage3_verified(funcs: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, top_fn: Val, sst: Val) -> Val {
    let r = xa_air_m4b_stage3_verified_irs(funcs, fn_lbl_map, data_map, cmod, top_fn, sst);
    cons(nth(0, r), nth(1, r))
}

/// A distinct native ELF entry prevents older compilers from silently accepting a verified build request.
// !caps: (!jit !io !fs-ro !try)
pub fn xa_compile_air_elf_verified(forms: Val, caps_str: Val, shk: Val, prof: Val, pure: Val, o2: Val, contracts: Val, trace_fn: Val, a64: Val, dbg: Val) -> Val {
    if xa_cli_verify_ir_p().is_none() {
        panic!("{}", "Missing --verify-ir for the verified ELF entry");
    } else if (al_truthy(&(a64)) && al_truthy(&(dbg))) {
        xa_compile_air_a64_elf_dbg(forms, caps_str, shk, prof, pure, o2, contracts, trace_fn, dbg)
    } else if al_truthy(&(a64)) {
        xa_be_a64_build_elf_from_air_opts(forms, caps_str, shk, prof, pure, o2, contracts, trace_fn)
    } else if al_truthy(&(dbg)) {
        xa_compile_air_m4b_elf_dbg(forms, caps_str, shk, prof, pure, o2, contracts, trace_fn, dbg)
    } else {
        xa_compile_air_m4b_elf_full_prof(forms, caps_str, shk, prof, pure, o2, contracts, trace_fn)
    }
}

/// Default-option M4b build (no profiling, contracts, or tracing).
// !caps: (!jit !io !try)
pub fn xa_compile_air_m4b_elf_full(forms: Val, caps_str: Val, shk: Val, pure: Val, o2: Val) -> Val {
    xa_compile_air_m4b_elf_full_prof(forms, caps_str, shk, None, pure, o2, None, None)
}

/// Compile forms at `-O0` (fast dev compile: skips AIR-H/AIR-L optimization passes) into a packed M4b ELF64 binary.
// !caps: (!jit !io !try)
pub fn xa_compile_air_m4b_elf_o0(forms: Val) -> Val {
    let cmod = xa_air_prep_cmod_opts(forms, "all", true, None, true, None, None, None, true);
    let top_fn = xa_air_pick_top_fn(xa_cmod_xcmfuns(cmod), 0);
    let lr = xa_air_l_lower_mod_cmod_opts(cmod, top_fn, vec!["module", true, None]);
    let hmod = (if al_truthy(&(xa_air_err_p(lr))) { panic!("{}", tail(lr)) } else { tail(lr) });
    xa_air_m4b_finish_hmod_chk(cmod, top_fn, None, None, sym("o0"), hmod, xa_cli_verify_ir_p(), None)
}

/// Compile forms into a packed shaken M4b AIR-runtime ELF64 binary.
// !caps: (!jit !io !try)
pub fn xa_compile_air_m4b_elf_packed(forms: Val) -> Val {
    xa_compile_air_m4b_elf_full(forms, "all", true, true, None)
}

/// Compile forms at `-O2` into a packed shaken M4b AIR-runtime ELF64 binary (the `alien -O2` build).
// !caps: (!jit !io !try)
pub fn xa_compile_air_m4b_elf_o2(forms: Val) -> Val {
    xa_compile_air_m4b_elf_full(forms, "all", true, true, true)
}

/// Compile forms into a packed shaken M4b AIR-runtime ELF64 binary with runtime `requires`/`ensures` checks enabled.
// !caps: (!jit !io !try)
pub fn xa_compile_air_m4b_elf_contracts(forms: Val) -> Val {
    xa_compile_air_m4b_elf_full_prof(forms, "all", true, None, true, None, true, None)
}

/// `-O2` twin of `xa-compile-air-m4b-elf-contracts` (runtime contract checks on the `-O2` build).
// !caps: (!jit !io !try)
pub fn xa_compile_air_m4b_elf_contracts_o2(forms: Val) -> Val {
    xa_compile_air_m4b_elf_full_prof(forms, "all", true, None, true, true, true, None)
}

/// Compile the trusted `tools/xa_eval_ext.aln` evaluator into a packed M4b ELF64 binary with the host actor stash ops
/// (`__xa_recv_stash_take` / `__xa_recv_stash_put`) admitted; every other source keeps rejecting them.
// !caps: (!jit !io !try)
pub fn xa_compile_air_m4b_elf_eval(forms: Val) -> Val {
    let tc_mode = (if al_truthy(&(xa_cli_no_typecheck_p())) { true } else { (if al_truthy(&(xa_cli_strict_types_p())) { sym("strict") } else { None }) });
    xa_compile_air_m4b_cmod_elf(xa_air_prep_cmod_core(
        forms,
        "all",
        true,
        None,
        true,
        None,
        None,
        None,
        true,
        tc_mode,
        None,
        true,
        None
    ), None)
}

/// Compile forms into a hex-encoded M4b AIR-runtime ELF64 binary (string <= 32 MiB, or chunk list > 32 MiB).
// !caps: (!jit !io !try)
pub fn xa_compile_air_m4b_elf(forms: Val) -> Val {
    let packed = xa_compile_air_m4b_elf_packed(forms);
    xa_chunks_to_hex_safe(tail(packed))
}

/// Portable `--compile-daemon` prefix hook (looked up by name by `rt_cli_run_comp_daemon`): M4b builds need
/// no prebuilt runtime prefix, so the cached per-daemon prefix is nil.
pub fn xa_daemon_prefix() -> Val {
    None
}

/// Portable `--compile-daemon` compile hook: build one packed, shaken M4b x86-64 ELF64 per request (the
/// prefix is unused).
// !caps: (!jit !io !try)
pub fn xa_daemon_compile(forms: Val, _pfx: Val) -> Val {
    xa_compile_air_m4b_elf_packed(forms)
}

/// Resolve stub `(name . kind)` pairs against the final label table `tbl` into `(name kind start-va nil)`.
// local
fn xa_m4b_img_stubs(pairs: Val, tbl: Val, acc: Val) -> Val {
    if pairs.is_none() {
        acc
    } else {
        let nm = head(head(pairs));
        let va = xa_lbl_get_val(nm, tbl);
        xa_m4b_img_stubs(tail(pairs), tbl, (if numberp(va) { cons(vec![nm, sym("stub"), va, None], acc) } else { acc }))
    }
}

/// Resolve linked runtime routine names in `[4194496, code-end-va)` against `tbl` and the whole-runtime `fpre` table.
// local
fn xa_m4b_img_rts(rnames: Val, fpre: Val, tbl: Val, code_end_va: Val, seen: Val, acc: Val) -> Val {
    if rnames.is_none() {
        acc
    } else {
        let nm = head(rnames);
        let va = xa_lbl_get_val(nm, tbl);
        if (numberp(va) && (va >= 4194496) && (va < code_end_va) && (!seen.contains_key(nm))) {
            xa_m4b_img_rts(tail(rnames), fpre, tbl, code_end_va, map_put(seen, nm, true), cons(vec![nm, sym("rt"), va, (!((xa_sb_get_val(nm, fpre)).is_none()))], acc))
        } else {
            xa_m4b_img_rts(tail(rnames), fpre, tbl, code_end_va, seen, acc)
        }
    }
}

/// Resolve user AIR-L functions against `fn-lbl-map` and `tbl` into `(lbl 'user start-va air-name)`.
// local
fn xa_m4b_img_users(lfuncs: Val, fn_lbl_map: Val, tbl: Val, seen: Val, acc: Val) -> Val {
    if lfuncs.is_none() {
        acc
    } else {
        let nm = xa_air_fn_name(head(lfuncs));
        let ent = fn_lbl_map.get(nm);
        let lbl = (if pairp(ent) { head(ent) } else { None });
        let va = (if stringp(lbl) { xa_lbl_get_val(lbl, tbl) } else { None });
        if (numberp(va) && (!seen.contains_key(lbl))) {
            xa_m4b_img_users(tail(lfuncs), fn_lbl_map, tbl, map_put(seen, lbl, true), cons(vec![lbl, sym("user"), va, nm], acc))
        } else {
            xa_m4b_img_users(tail(lfuncs), fn_lbl_map, tbl, seen, acc)
        }
    }
}

/// Collect all top-level tiled items (stubs, runtime routines, user functions, `xa_init_program`) for `(rt-air-v1 ...)`.
// local
fn xa_m4b_img_collect_items(tramp_ir: Val, stub_ir: Val, rt_kept_map: Val, lfuncs: Val, fn_lbl_map: Val, fpre: Val, tbl: Val, code_end_va: Val) -> Val {
    let s0 = xa_m4b_ir_top_labels(tramp_ir, sym("stub"), HashMap::new(), None);
    let s1 = xa_m4b_ir_top_labels(stub_ir, sym("stub"), head(s0), tail(s0));
    let s2 = if numberp(xa_lbl_get_val("xa_init_program", tbl)) {
        cons(cons("xa_init_program", sym("stub")), tail(s1))
    } else {
        tail(s1)
    };
    let seen1 = map_put(head(s1), "xa_init_program", true);
    let a0 = xa_m4b_img_stubs(s2, tbl, None);
    let rnames = (if rt_kept_map.is_none() { None } else { map_keys(rt_kept_map) });
    let a1 = xa_m4b_img_rts(rnames, fpre, tbl, code_end_va, seen1, a0);
    xa_m4b_img_users(lfuncs, fn_lbl_map, tbl, seen1, a1)
}

/// Compile `forms` to a verified production M4b x86-64 ELF at `elf-path` and write its matching `(rt-air-v1 ...)`
/// AIR-H/AIR-L/MIR verification dump to `dump-path` for offline `alien-ir-verify --image` verification.
// !caps: (!fs-rw !jit !io !try)
pub fn xa_dump_air_m4b_image_to(forms: Val, elf_path: Val, dump_path: Val, o2: Val) -> Val {
    let cmod0 = xa_xao_cmod_fp_contract(xa_air_prep_cmod_opts(forms, "all", true, None, true, o2, None, None, true));
    let top_fn = xa_air_pick_top_fn(xa_cmod_xcmfuns(cmod0), 0);
    let fn_lbl_map0 = xa_air_build_fn_lbl_map(cmod0, top_fn);
    let lr = xa_air_l_lower_mod_cmod_opts(cmod0, top_fn, vec!["module", true, None]);
    let hmod = (if al_truthy(&(xa_air_err_p(lr))) { panic!("{}", tail(lr)) } else { tail(lr) });
    let mod_data = xa_air_mod_data(hmod);
    let data_map = xa_air_build_data_map_loop(mod_data, HashMap::new());
    let lmod = xa_air_opt_compile_hmod(None, hmod);
    let lfuncs = xa_air_mod_funcs(lmod);
    let fn_lbl_map = xa_air_reg_lifted_lams_loop(lfuncs, fn_lbl_map0, 0);
    let cmod0b = xa_air_preintern_data_loop(mod_data, xa_air_emit_lam_clos(lfuncs, fn_lbl_map, top_fn, cmod0));
    let _verify = xa_air_m4b_verify_user(lmod);
    let bclo_refs0 = xa_air_rt_collect_bclo_refs(lmod, cmod0b);
    let bclo_tbl = xa_air_rt_bclo_table();
    let index = xa_comp_tmpl_index(xa_air_m4b_tmpl_texts());
    let u_refs = xa_air_rt_shake_scan_mod_fns(lfuncs, None);
    let q_roots = xa_air_m4b_mod_init_roots(lfuncs, mod_data);
    let raw = xa_air_m4b_select_rt_raw_prep(u_refs, cmod0b, None, bclo_refs0, q_roots, bclo_tbl, index, None, true);
    let cli_main_p = xa_air_m4b_main_export_p(cmod0b);
    let tramp_ir = xa_air_m4b_trampoline_ir_mask((xa_air_m4b_tramp_mask_from_kept(cli_main_p, nth(4, raw), u_refs, bclo_refs0) | (if al_truthy(&(o2)) { 8192 } else { 0 })));
    let stub_ir = xa_air_m4b_nonjit_stubs_ir(nth(4, raw));
    let sst1a = xa_stream_add_ir(tramp_ir, 4194304, xa_stream_new(xa_elf_code_off(), None));
    let sst1 = (if stub_ir.is_none() { sst1a } else { xa_stream_add_ir(stub_ir, 4194304, sst1a) });
    let rpr = xa_air_par_lower_compile_rt(
        nth(1, raw),
        "x86-64",
        nth(2, raw),
        bclo_tbl,
        nth(0, raw),
        nth(3, raw),
        None,
        cmod0b,
        sst1,
        index
    );
    let sst2a = nth(1, rpr);
    let sst2 = vec![
        head(sst2a),
        xa_m4b_apply_zero_stub_lbls(xa_air_rt_zero_stub_alts(), nth(1, sst2a)),
        nth(2, sst2a)
    ];
    let bclo_refs = if pairp(nth(5, raw)) {
        xa_air_m4b_merge_bclos(bclo_refs0, xa_air_rt_bclo_refs_from_lists(nth(2, rpr), head(nth(5, raw))))
    } else {
        xa_air_m4b_merge_bclos(
            bclo_refs0,
            xa_air_rt_bclo_refs_from_fn_lists(nth(2, rpr), nth(0, raw), None, bclo_tbl)
        )
    };
    let ipr3 = xa_air_m4b_stage3_verified_irs(lfuncs, fn_lbl_map, data_map, nth(0, rpr), top_fn, sst2);
    let modf = nth(0, ipr3);
    let sstf = nth(1, ipr3);
    let user_irs = nth(2, ipr3);
    let pre_init = nth(3, ipr3);
    let init_quos = reverse(xa_cmod_xcmquos(pre_init));
    let init_args = vec![
        xa_cmod_xcmid(pre_init),
        top_fn,
        (!xa_cmod_xcmtops(pre_init).is_none()),
        reverse(xa_cmod_xcmsymord(pre_init)),
        reverse(xa_cmod_xcmbigord(pre_init)),
        (if init_quos.is_none() { None } else { reverse(xa_cmod_xcmstrord(pre_init)) }),
        init_quos
    ];
    let jtbl_m = xa_m4b_jtbls_to_map(
        xa_dump_air_mir_extract_jtbls(xa_cmod_xcmdata(modf), None, None, HashMap::new(), None),
        HashMap::new()
    );
    let bclo_refs_f = xa_air_m4b_merge_bclos(bclo_refs, xa_air_rt_collect_bclo_refs(None, modf));
    let udata = xa_build_user_data_pooled(modf);
    let rtdata = xa_air_m4b_rt_data_for_live(bclo_refs_f, None, None, sstf, udata);
    let bsssize = 0;
    let parts = xa_stream_finish_elf_parts(sstf, rtdata, udata, bsssize, None);
    let elf_bytes = xa_chunks_to_bytes(tail(al_at(parts, 0)));
    let _welf = xa_obj_write_file(elf_path, elf_bytes);
    let tbl3 = al_at(parts, 1);
    let fpre = xa_be_x64_fpx_user_table();
    let raw_items = xa_m4b_img_collect_items(tramp_ir, stub_ir, nth(4, raw), lfuncs, fn_lbl_map, fpre, tbl3, al_wrap((4194304 + al_at(parts, 2))));
    let core_roots = xa_air_rt_compact_core_roots();
    let err_roots = xa_air_m4b_tmpl_err_roots(core_roots, None);
    let ctx = vec![
        sym("rt-air-ctx"),
        elf_bytes,
        tbl3,
        al_at(parts, 2),
        al_at(parts, 3),
        al_at(parts, 4),
        al_at(parts, 5),
        bclo_refs_f,
        None,
        rtdata,
        udata,
        bsssize,
        raw_items,
        core_roots,
        err_roots,
        None,
        nth(2, sstf),
        user_irs,
        init_args
    ];
    let smir = xa_m4b_fmt_user_mir_irs(
        user_irs,
        lfuncs,
        fn_lbl_map,
        jtbl_m,
        xa_cmod_xcmdata(modf),
        cons("(\n", None)
    );
    let dump = xa_cat5(
        xa_cat5(
            "(",
            xa_be_x64_mir_dump_root(),
            (if al_truthy(&(o2)) { " \"air-m4b-o2\"" } else { " \"air-m4b\"" }),
            "\n",
            xa_air_print_mod(hmod)
        ),
        "\n",
        xa_air_print_mod(lmod),
        "\n",
        xa_cat3(smir, xa_be_x64_mir_dump_rt_air(ctx), ")\n")
    );
    write_file(dump_path, dump);
    "OK"
}

/// Match `(l.and (l.shl x 3) (i 8*m))` with `0 <= 8*m <= 0x7ffffff8` and `x : i64`, returning `(list 'and-shl3 x m)` or nil.
pub fn xa_air_opt_l_match_and_shl3(a0: Val, a1: Val, ca: Val, cb: Val, def_m: Val, valtbl: Val) -> Val {
    let vop = (if ((!cb.is_none()) && al_eq(xa_air_v_op_tag(a0), sym("var"))) { a0 } else { (if ((!ca.is_none()) && al_eq(xa_air_v_op_tag(a1), sym("var"))) { a1 } else { None }) });
    let kv = (if ((!cb.is_none()) && al_eq(xa_air_v_op_tag(a0), sym("var"))) { tail(cb) } else { (if ((!ca.is_none()) && al_eq(xa_air_v_op_tag(a1), sym("var"))) { tail(ca) } else { None }) });
    let d = (if vop.is_none() { None } else { def_m.get(xa_air_v_op_arg1(vop)) });
    if (pairp(d) &&
        al_eq(head(d), sym("shl")) &&
        (nth(2, d) == 3) &&
        numberp(kv) &&
        (!f64p(kv)) &&
        (kv >= 0) &&
        (kv <= 2147483640) &&
        (al_mod(kv, 8) == 0) &&
        ((xa_air_v_op_type(nth(1, d), valtbl)).to_string() == "i64")) {
        vec![sym("and-shl3"), nth(1, d), (kv >> 3)]
    } else {
        None
    }
}

/// Match `(l.eq/l.ne v 0)` where `v` was defined by `(l.and (l.shl x 3) (i 8*m))`, returning `(list x m)` or nil.
pub fn xa_air_opt_l_match_cmp_and_shl3(opstr: Val, a0: Val, a1: Val, ca: Val, cb: Val, def_m: Val) -> Val {
    if ((opstr == "l.eq") || (opstr == "l.ne")) {
        let vop = (if ((!cb.is_none()) && (tail(cb) == 0) && al_eq(xa_air_v_op_tag(a0), sym("var"))) { a0 } else { (if ((!ca.is_none()) && (tail(ca) == 0) && al_eq(xa_air_v_op_tag(a1), sym("var"))) { a1 } else { None }) });
        let d = (if vop.is_none() { None } else { def_m.get(xa_air_v_op_arg1(vop)) });
        if (pairp(d) && al_eq(head(d), sym("and-shl3"))) {
            vec![nth(1, d), nth(2, d)]
        } else {
            None
        }
    } else {
        None
    }
}

/// Resolves an AIR-L i64 operand to a known integer constant from `'imm-i`, intra-block `ci64-m`, or a cross-block
/// SSA `(l.add (imm-i k) (imm-i 0))` constant definition (valid everywhere in SSA scope).
pub fn xa_air_opt_l_op_const_i64_x(opnd: Val, ci64_m: Val, valtbl: Val, blocks: Val) -> Val {
    let c0 = xa_air_opt_l_op_const_i64(opnd, ci64_m);
    if (!c0.is_none()) {
        c0
    } else if (al_eq(xa_air_v_op_tag(opnd), sym("var")) && (!valtbl.is_none()) && (!blocks.is_none())) {
        let site = xa_air_opt_licm_site(xa_air_v_op_arg1(opnd), valtbl, blocks);
        let dins = (if site.is_none() { None } else { nth(1, site) });
        if ((!dins.is_none()) && (xa_air_opt_licm_opstr(xa_air_inst_op(dins)) == "l.add")) {
            let da = xa_air_inst_args(dins);
            if (pairp(da) &&
                pairp(tail(da)) &&
                tail(tail(da)).is_none() &&
                al_eq(xa_air_v_op_tag(nth(0, da)), sym("imm-i")) &&
                al_eq(xa_air_v_op_tag(nth(1, da)), sym("imm-i")) &&
                (xa_air_v_op_arg1(nth(1, da)) == 0)) {
                cons(true, xa_air_v_op_arg1(nth(0, da)))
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

/// Folds trivial zero-operand `l.{add,sub,mul}.ovf` identities (never overflows) and propagates `tag0`.
pub fn xa_air_opt_l_sr_overflow(insts: Vec<Val>, i: i64, n: i64, valtbl: Val, blocks: Val, tag0_m: Val, ci64_m: Val, cb1_m: Val, not_b1_m: Val, def_m: Val, subst: Val, ext1: Val, tmp_id: Val, acc: Val, chg: Val, acc_keep: Val, nchg_keep: Val, opstr: Val, args: Val, d0: Val, dsts: Val, ins: Val, fit61_m: Val, alloc_m: Val, fstore1: Val) -> Val {
    let a0 = nth(0, args);
    let a1 = nth(1, args);
    let ca = xa_air_opt_l_op_const_i64_x(a0, ci64_m, valtbl, blocks);
    let cb = xa_air_opt_l_op_const_i64_x(a1, ci64_m, valtbl, blocks);
    let d1 = (if (pairp(dsts) && pairp(tail(dsts))) { xa_air_v_dst_name(nth(1, dsts)) } else { None });
    let is_mul0 = (
        (!d1.is_none()) &&
        (
            (opstr == "l.mul.ovf") &&
            (((!ca.is_none()) && (tail(ca) == 0)) || ((!cb.is_none()) && (tail(cb) == 0)))
        )
    );
    let add0_op = (if d1.is_none() { None } else { (if ((opstr == "l.add.ovf") && (!ca.is_none()) && (tail(ca) == 0)) { a1 } else { (if (((opstr == "l.add.ovf") || (opstr == "l.sub.ovf")) && (!cb.is_none()) && (tail(cb) == 0)) { a0 } else { None }) }) });
    if al_truthy(&(is_mul0)) {
        xa_air_opt_l_sr_insts(
            insts,
            al_wrap((i + 1)),
            n,
            valtbl,
            blocks,
            map_put(tag0_m, d0, true),
            map_put(ci64_m, d0, 0),
            map_put(cb1_m, d1, sym("false")),
            not_b1_m,
            def_m,
            map_put(subst, d0, vec![sym("imm-i"), 0]),
            vec![map_put(fit61_m, d0, true), alloc_m, fstore1],
            tmp_id,
            xa_air_opt_l_sr_acc(insts, i, ins, acc, chg, true),
            true
        )
    } else if (!add0_op.is_none()) {
        let cr = xa_air_opt_l_copy_to_op(d0, add0_op, "i64", valtbl, tag0_m, ci64_m, def_m, fit61_m, subst);
        xa_air_opt_l_sr_insts(
            insts,
            al_wrap((i + 1)),
            n,
            valtbl,
            blocks,
            nth(1, cr),
            nth(2, cr),
            map_put(cb1_m, d1, sym("false")),
            not_b1_m,
            nth(3, cr),
            nth(0, cr),
            vec![nth(4, cr), alloc_m, fstore1],
            tmp_id,
            xa_air_opt_l_sr_acc(insts, i, ins, acc, chg, true),
            true
        )
    } else {
        let t0_a = xa_air_opt_l_op_tag0_p(a0, tag0_m);
        let t0_b = xa_air_opt_l_op_tag0_p(a1, tag0_m);
        let is_t0 = if (opstr == "l.mul.ovf") {
            (if al_truthy(&(t0_a)) { t0_a } else { t0_b })
        } else {
            (if al_truthy(&(t0_a)) { t0_b } else { None })
        };
        let ntag0 = (if al_truthy(&(is_t0)) { map_put(tag0_m, d0, true) } else { tag0_m });
        xa_air_opt_l_sr_insts(
            insts,
            al_wrap((i + 1)),
            n,
            valtbl,
            blocks,
            ntag0,
            ci64_m,
            cb1_m,
            not_b1_m,
            def_m,
            subst,
            ext1,
            tmp_id,
            acc_keep,
            nchg_keep
        )
    }
}

/// True when operand `opnd` is an immediate or a variable defined in a different block than `dst-nm` (LICM candidate).
pub fn xa_air_opt_l_diff_blk_p(opnd: Val, dst_nm: Val, valtbl: Val) -> Val {
    let tg = xa_air_v_op_tag(opnd);
    if al_eq(tg, sym("imm-i")) {
        true
    } else if (!(al_eq(tg, sym("var")))) {
        None
    } else {
        let de = (if valtbl.is_none() { None } else { valtbl.get(dst_nm) });
        let oe = (if valtbl.is_none() { None } else { valtbl.get(xa_air_v_op_arg1(opnd)) });
        (
            pairp(de) &&
            (pairp(oe) && (numberp(nth(3, de)) && (numberp(nth(3, oe)) && (!(nth(3, de) == nth(3, oe))))))
        )
    }
}

/// True when `opnd` is an `l.sar(l.select)` arm eligible for shift distribution (immediate, outer-block var, or
/// `(l.val.bits x)` where `x` lives in an outer block, so CSE + LICM hoist the distributed shifts out of loops).
pub fn xa_air_opt_l_sar_sel_arm_p(opnd: Val, dst_nm: Val, def_m: Val, valtbl: Val) -> Val {
    if al_truthy(&(xa_air_opt_l_diff_blk_p(opnd, dst_nm, valtbl))) {
        true
    } else if al_eq(xa_air_v_op_tag(opnd), sym("var")) {
        let d = def_m.get(xa_air_v_op_arg1(opnd));
        if pairp(d) {
            if al_eq(head(d), sym("val-bits")) {
                xa_air_opt_l_diff_blk_p(nth(1, d), dst_nm, valtbl)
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

/// Extracts the unwrapped tag0 `i64` operand `w` when `opnd` is a var defined by `(l.fix.word w)` with `w` tag0, else nil.
pub fn xa_air_opt_l_fixword_tag0(opnd: Val, def_m: Val, tag0_m: Val) -> Val {
    if (!(al_eq(xa_air_v_op_tag(opnd), sym("var")))) {
        None
    } else {
        let d = def_m.get(xa_air_v_op_arg1(opnd));
        if (pairp(d) &&
            al_eq(head(d), sym("fix-word")) &&
            al_truthy(&(xa_air_opt_l_op_tag0_p(nth(1, d), tag0_m)))) {
            nth(1, d)
        } else {
            None
        }
    }
}

/// Extracts exact singleton integer `(range k k)` from a fact list when `k` fits a 61-bit fixnum, else nil.
pub fn xa_air_opt_l_range_singleton(fs: Val) -> Val {
    if fs.is_none() {
        None
    } else if (pairp(head(fs)) &&
        (head(head(fs)).to_string() == "range") &&
        pairp(tail(head(fs))) &&
        pairp(tail(tail(head(fs)))) &&
        al_truthy(&({
            let lo = nth(1, head(fs));
            let hi = nth(2, head(fs));
            if numberp(lo) {
                if (!f64p(lo)) {
                    if numberp(hi) {
                        (if (!f64p(hi)) { (if (lo == hi) { xa_air_l_fixnum_fits(lo) } else { None }) } else { None })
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
        nth(1, head(fs))
    } else {
        xa_air_opt_l_range_singleton(tail(fs))
    }
}

/// Extracts fixnum constant `k` when `opnd` is a `var` defined (possibly cross-block) by `(h.const (imm-i k))`, else nil.
pub fn xa_air_opt_l_hconst_fix(opnd: Val, valtbl: Val, blocks: Val) -> Val {
    if (!(al_eq(xa_air_v_op_tag(opnd), sym("var")) && (!valtbl.is_none()) && (!blocks.is_none()))) {
        None
    } else {
        let site = xa_air_opt_licm_site(xa_air_v_op_arg1(opnd), valtbl, blocks);
        let dins = (if site.is_none() { None } else { nth(1, site) });
        if ((!dins.is_none()) && (xa_air_opt_licm_opstr(xa_air_inst_op(dins)) == "h.const")) {
            let da = xa_air_inst_args(dins);
            if (pairp(da) &&
                al_eq(xa_air_v_op_tag(head(da)), sym("imm-i")) &&
                al_truthy(&(xa_air_l_fixnum_fits(xa_air_v_op_arg1(head(da)))))) {
                xa_air_v_op_arg1(head(da))
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Entry IV value B0 at the dispatch block: constant preheader fixnum word when known, else raw bits of entry operand.
pub fn xa_air_opt_loop_b0_lp(lp: Val, iv: Val, dk: Val, ms: Val, fx: Val) -> Val {
    let a0 = dk[2].get(iv[1]);
    if al_truthy(&(iv[2])) {
        let kw = xa_air_opt_loop_pre_b0_imm(lp, iv, fx);
        if kw.is_none() {
            xa_air_opt_loop_emit(ms, "lv_b0", "i64", "l.val.bits", vec![a0], fx)
        } else {
            cons(vec![sym("imm-i"), kw], ms)
        }
    } else {
        cons(a0, ms)
    }
}

/// Return the 0-based index of parameter named `pnm` in `ps`, or -1 if absent.
// local
fn xa_air_opt_loop_b0_pidx(ps: Val, pnm: Val, idx: i64) -> Val {
    if ps.is_none() {
        -1
    } else if (xa_air_v_param_name(head(ps)) == pnm) {
        idx
    } else {
        xa_air_opt_loop_b0_pidx(tail(ps), pnm, al_wrap((idx + 1)))
    }
}

/// Resolve constant tagged fixnum word `(* k 8)` from the loop preheader's edge argument for a tagged IV, else nil.
pub fn xa_air_opt_loop_pre_b0_imm(lp: Val, iv: Val, fx: Val) -> Val {
    let hblk = al_vec_ref(fx[0], lp[0]);
    let pidx = xa_air_opt_loop_b0_pidx(xa_air_blk_params(hblk), iv[1], 0);
    let pblk = al_vec_ref(fx[0], lp[4]);
    let term = xa_air_blk_term(pblk);
    let targs = (if term.is_none() { None } else { xa_air_term_args(term) });
    let hnm = lp[5];
    let eop = (if (pidx < 0) { None } else { xa_air_opt_loop_find_edge_arg(targs, hnm, pidx) });
    if eop.is_none() {
        None
    } else {
        let kv0 = xa_air_opt_l_hconst_fix(eop, fx[2], fx[0]);
        let kv = (if (!kv0.is_none()) { kv0 } else { (if (al_eq(xa_air_v_op_tag(eop), sym("var")) &&
            al_truthy(&(xa_air_opt_l_val_has_fix_p(eop, fx[2], fx[0])))) { xa_air_opt_l_range_singleton(xa_air_v_val_facts(xa_air_v_op_arg1(eop), fx[2])) } else { None }) });
        if kv.is_none() {
            None
        } else {
            (kv * 8)
        }
    }
}

/// Find the `idx`-th argument on the first `blk-ref` in `ops` targeting `hnm`, else nil.
// local
fn xa_air_opt_loop_find_edge_arg(ops: Val, hnm: Val, idx: i64) -> Val {
    if ops.is_none() {
        None
    } else if (pairp(head(ops)) && al_eq(head(head(ops)), sym("blk-ref")) && (nth(1, head(ops)) == hnm)) {
        let ea = nth(2, head(ops));
        if (idx < xa_list_len(ea)) {
            nth(idx, ea)
        } else {
            None
        }
    } else if (pairp(head(ops)) && al_eq(head(head(ops)), sym("sw-arm"))) {
        xa_air_opt_loop_find_edge_arg(cons(nth(2, head(ops)), tail(ops)), hnm, idx)
    } else {
        xa_air_opt_loop_find_edge_arg(tail(ops), hnm, idx)
    }
}

/// True when AIR-L instruction `ins` is strictly read-only and no-alloc/no-GC/no-call (eligible for PTW pure leaf).
// local
fn xa_air_ptw_leaf_inst_ok_p(ins: Val) -> Val {
    let op = xa_air_pwf_op(ins);
    if ((op == "l.store") || (op == "l.storex")) {
        None
    } else if (al_truthy(&(xa_air_pwf_safe_inst_p(ins))) || al_truthy(&(xa_air_ptw_ovf_alu_p(op)))) {
        true
    } else if (op == "call.rt") {
        let rtn = xa_air_v_callee_name(xa_air_inst_args(ins));
        al_or(xa_air_ptw_trap_rt_p(rtn), || xa_air_ptw_ro_rt_p(rtn))
    } else {
        None
    }
}

/// Scan AIR-L instructions `i..n-1` verifying every instruction satisfies `xa-air-ptw-leaf-inst-ok-p`.
// local
fn xa_air_ptw_leaf_insts_ok_p(insts: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        true
    } else if (!(al_truthy(&(xa_air_ptw_leaf_inst_ok_p(xa_air_v_inst_at(insts, i)))))) {
        None
    } else {
        xa_air_ptw_leaf_insts_ok_p(insts, al_wrap((i + 1)), n)
    }
}

/// Scan AIR-L blocks `b..nb-1` verifying zero handlers, zero calls/tailcalls, and strictly read-only leaf instructions.
// local
fn xa_air_ptw_leaf_blks_ok_p(blocks: Val, b: Val, nb: Val) -> Val {
    if (b >= nb) {
        true
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let term = xa_air_blk_term(blk);
        let top = (if term.is_none() { "" } else { xa_air_term_op(term).to_string() });
        if ((!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))))) &&
            ((top == "jump") ||
                (top == "br") ||
                (top == "switch") ||
                (top == "ret") ||
                (top == "trap") ||
                (top == "unreachable")) &&
            al_truthy(&(xa_air_ptw_leaf_insts_ok_p(insts, 0, xa_air_v_ninsts(insts))))) {
            xa_air_ptw_leaf_blks_ok_p(blocks, al_wrap((b + 1)), nb)
        } else {
            None
        }
    }
}

/// Collect finalized AIR-L pure read-only `nogc` leaf functions that PTW candidates may call without losing writability.
pub fn xa_air_ptw_collect_leafs(fns: Val, acc: Val) -> Val {
    if fns.is_none() {
        acc
    } else {
        let fn_ = head(fns);
        let nm = xa_air_fn_name(fn_);
        let at = xa_air_fn_attrs(fn_);
        let blks = xa_air_fn_blocks(fn_);
        let nb = (if vecp(blks) { blks.len() } else { 0 });
        let ok = if (nb >= 1) {
            if (!(al_truthy(&(xa_air_v_has_attr_p(at, "entry"))))) {
                if (!(al_truthy(&(xa_air_v_has_attr_p(at, "acr-preempt"))))) {
                    if (!(al_truthy(&(xa_air_v_has_attr_p(at, "ffi-export"))))) {
                        if (!(al_truthy(&(xa_air_v_has_attr_p(at, "wproof-calls"))))) {
                            if (!(al_truthy(&(xa_air_v_has_attr_p(at, "prof-id"))))) {
                                if (!(al_truthy(&(xa_air_v_has_attr_p(at, "prof-fid"))))) {
                                    if (!(al_truthy(&(xa_air_v_has_attr_p(at, "trace"))))) {
                                        xa_air_ptw_leaf_blks_ok_p(blks, 0, nb)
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
        xa_air_ptw_collect_leafs(tail(fns), (if al_truthy(&(ok)) { map_put(acc, nm, true) } else { acc }))
    }
}

/// Record constant-fixnum or `'vary` call arguments for non-self calls in AIR-H instructions `i..n-1`.
// local
fn xa_air_pwf_ptw_ca_args(cn: Val, args: Val, idx: Val, cfix: Val, cam: Val) -> Val {
    if args.is_none() {
        cam
    } else {
        let a = head(args);
        let tg = xa_air_v_op_tag(a);
        let kv = (if (al_eq(tg, sym("imm-i")) && al_truthy(&(xa_air_l_fixnum_fits(xa_air_v_op_arg1(a))))) { cons(true, xa_air_v_op_arg1(a)) } else { (if al_eq(tg, sym("var")) { cfix.get(xa_air_v_op_arg1(a)) } else { None }) });
        let key = concat(cn, concat("#", idx.to_string()));
        let prev = cam.get(key);
        let nv = (if al_eq(prev, sym("vary")) { sym("vary") } else { (if kv.is_none() { sym("vary") } else { (if prev.is_none() { kv } else { (if (pairp(prev) && (tail(prev) == tail(kv))) { prev } else { sym("vary") }) }) }) });
        xa_air_pwf_ptw_ca_args(cn, tail(args), al_wrap((idx + 1)), cfix, map_put(cam, key, nv))
    }
}

/// Mark any `imm-sym` appearing in operand list `ops` (including nested `blk-ref` / `sw-arm` operands) as escaped.
// local
fn xa_air_pwf_ptw_esc_ops(ops: Val, esc: Val) -> Val {
    if ops.is_none() {
        esc
    } else {
        let a = head(ops);
        let tg = xa_air_v_op_tag(a);
        if al_eq(tg, sym("imm-sym")) {
            xa_air_pwf_ptw_esc_ops(tail(ops), map_put(esc, xa_air_v_op_arg1(a).to_string(), true))
        } else if al_eq(tg, sym("blk-ref")) {
            xa_air_pwf_ptw_esc_ops(xa_append_fast(nth(2, a), tail(ops)), esc)
        } else if (pairp(a) && al_eq(head(a), sym("sw-arm"))) {
            xa_air_pwf_ptw_esc_ops(cons(nth(2, a), tail(ops)), esc)
        } else {
            xa_air_pwf_ptw_esc_ops(tail(ops), esc)
        }
    }
}

/// Scan AIR-H instructions `i..n-1` of `caller`, tracking same-block `h.const` fixnums, escaping sym refs, and call args.
// local
fn xa_air_pwf_ptw_ca_insts(insts: Val, i: Val, n: Val, caller: Val, cfix: Val, esc: Val, cam: Val) -> Val {
    if (i >= n) {
        vec![cfix, esc, cam]
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let op = xa_air_pwf_op(ins);
        let args = xa_air_inst_args(ins);
        let dst = xa_air_pwf_dst(ins);
        if ((op == "h.const") &&
            (!dst.is_none()) &&
            pairp(args) &&
            al_eq(xa_air_v_op_tag(head(args)), sym("imm-i")) &&
            al_truthy(&(xa_air_l_fixnum_fits(xa_air_v_op_arg1(head(args)))))) {
            xa_air_pwf_ptw_ca_insts(insts, al_wrap((i + 1)), n, caller, map_put(cfix, dst, cons(true, xa_air_v_op_arg1(head(args)))), esc, cam)
        } else if (op == "h.clo.new") {
            xa_air_pwf_ptw_ca_insts(insts, al_wrap((i + 1)), n, caller, cfix, xa_air_pwf_ptw_esc_ops(args, esc), cam)
        } else if al_truthy(&(xa_air_v_call_op_p(op))) {
            let cn = xa_air_v_callee_name(args);
            if stringp(cn) {
                let e1 = xa_air_pwf_ptw_esc_ops(tail(args), (if (cn == caller) { map_put(esc, cn, true) } else { esc }));
                let c1 = xa_air_pwf_ptw_ca_args(cn, tail(args), 0, cfix, cam);
                xa_air_pwf_ptw_ca_insts(insts, al_wrap((i + 1)), n, caller, cfix, e1, c1)
            } else {
                xa_air_pwf_ptw_ca_insts(insts, al_wrap((i + 1)), n, caller, cfix, xa_air_pwf_ptw_esc_ops(args, esc), cam)
            }
        } else {
            xa_air_pwf_ptw_ca_insts(insts, al_wrap((i + 1)), n, caller, cfix, xa_air_pwf_ptw_esc_ops(args, esc), cam)
        }
    }
}

/// Scan AIR-H blocks `b..nb-1` of `caller` for escaping refs and constant-fixnum call arguments (ignoring self-tailcalls).
/// Threads SSA `cfix` across blocks so constant fixnums defined in dominating blocks resolve at downstream call sites.
// local
fn xa_air_pwf_ptw_ca_blks(blks: Val, b: Val, nb: Val, caller: Val, cfix: Val, esc: Val, cam: Val) -> Val {
    if (b >= nb) {
        cons(esc, cam)
    } else {
        let blk = al_vec_ref(blks, b);
        let ins = xa_air_blk_insts(blk);
        let r = xa_air_pwf_ptw_ca_insts(ins, 0, xa_air_v_ninsts(ins), caller, cfix, esc, cam);
        let term = xa_air_blk_term(blk);
        let top = (if term.is_none() { "" } else { xa_air_term_op(term).to_string() });
        let targs = (if term.is_none() { None } else { xa_air_term_args(term) });
        let is_tc = ((top == "tailcall") && pairp(targs));
        let cn = (if al_truthy(&(is_tc)) { xa_air_v_callee_name(targs) } else { None });
        let esc1 = xa_air_pwf_ptw_esc_ops((if (al_truthy(&(is_tc)) && stringp(cn)) { tail(targs) } else { targs }), nth(1, r));
        let cam1 = if (stringp(cn) && (!(cn == caller))) {
            xa_air_pwf_ptw_ca_args(cn, tail(targs), 0, nth(0, r), nth(2, r))
        } else {
            nth(2, r)
        };
        xa_air_pwf_ptw_ca_blks(blks, al_wrap((b + 1)), nb, caller, nth(0, r), esc1, cam1)
    }
}

/// Pre-collect all `(h.const (imm-i k))` fixnum constants across all blocks of a function (SSA names are fn-unique).
// local
fn xa_air_pwf_ptw_cfix_insts(insts: Val, i: Val, n: Val, cfix: Val) -> Val {
    if (i >= n) {
        cfix
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let dst = xa_air_pwf_dst(ins);
        let args = xa_air_inst_args(ins);
        xa_air_pwf_ptw_cfix_insts(insts, al_wrap((i + 1)), n, if ((xa_air_pwf_op(ins) == "h.const") &&
                (!dst.is_none()) &&
                pairp(args) &&
                al_eq(xa_air_v_op_tag(head(args)), sym("imm-i")) &&
                al_truthy(&(xa_air_l_fixnum_fits(xa_air_v_op_arg1(head(args)))))) {
            map_put(cfix, dst, cons(true, xa_air_v_op_arg1(head(args))))
        } else {
            cfix
        })
    }
}

/// Collect all `h.const` fixnum definitions across `blks[b..nb)`.
// local
fn xa_air_pwf_ptw_cfix_blks(blks: Val, b: Val, nb: Val, cfix: Val) -> Val {
    if (b >= nb) {
        cfix
    } else {
        let ins = xa_air_blk_insts(al_vec_ref(blks, b));
        xa_air_pwf_ptw_cfix_blks(blks, al_wrap((b + 1)), nb, xa_air_pwf_ptw_cfix_insts(ins, 0, xa_air_v_ninsts(ins), cfix))
    }
}

/// Scan all module `hfuncs` building `(esc-map . const-arg-map)` for sound whole-module PTW entry `(range k k)` facts.
/// Skips the redundant `cfix` pre-pass on single-block functions where forward SSA order already defines every `h.const` first.
pub fn xa_air_pwf_ptw_scan_cargs(fns: Val, esc: Val, cam: Val) -> Val {
    if fns.is_none() {
        cons(esc, cam)
    } else {
        let fn_ = head(fns);
        let nm = xa_air_fn_name(fn_);
        let at = xa_air_fn_attrs(fn_);
        let bs = xa_air_fn_blocks(fn_);
        let nb = (if vecp(bs) { bs.len() } else { 0 });
        let e0 = if ((!(al_truthy(&(xa_air_v_has_attr_p(at, "mod-local"))))) ||
                al_truthy(&(xa_air_v_has_attr_p(at, "entry"))) ||
                al_truthy(&(xa_air_v_has_attr_p(at, "ffi-export")))) {
            map_put(esc, nm, true)
        } else {
            esc
        };
        let cf0 = (if (nb <= 1) { HashMap::new() } else { xa_air_pwf_ptw_cfix_blks(bs, 0, nb, HashMap::new()) });
        let r = xa_air_pwf_ptw_ca_blks(bs, 0, nb, nm, cf0, e0, cam);
        xa_air_pwf_ptw_scan_cargs(tail(fns), head(r), tail(r))
    }
}

/// True when no instruction or terminator in `blks` calls or tailcalls `nm` (self-tailcalls are loop jumps in AIR-L).
// local
fn xa_air_pwf_ptw_no_self_call_p(blks: Val, b: Val, nb: Val, nm: Val) -> Val {
    if (b >= nb) {
        true
    } else {
        let blk = al_vec_ref(blks, b);
        let ins = xa_air_blk_insts(blk);
        let term = xa_air_blk_term(blk);
        let targs = (if term.is_none() { None } else { xa_air_term_args(term) });
        let top = (if term.is_none() { "" } else { xa_air_term_op(term).to_string() });
        if (al_truthy(&(xa_air_pwf_ptw_insts_call_p(ins, 0, xa_air_v_ninsts(ins), nm))) ||
            ((top == "tailcall") && (xa_air_v_callee_name(targs) == nm))) {
            None
        } else {
            xa_air_pwf_ptw_no_self_call_p(blks, al_wrap((b + 1)), nb, nm)
        }
    }
}

/// True when any block in `blks` jumps to `b0n` (i.e., block 0 is a loop header needing a pre-entry block).
// local
fn xa_air_pwf_ptw_b0_reentered_p(blks: Val, b: Val, nb: Val, b0n: Val) -> Val {
    if (b >= nb) {
        None
    } else {
        let term = xa_air_blk_term(al_vec_ref(blks, b));
        let targs = (if term.is_none() { None } else { xa_air_term_args(term) });
        if al_truthy(&(xa_air_pwf_ptw_ops_hit_blk_p(targs, b0n))) {
            true
        } else {
            xa_air_pwf_ptw_b0_reentered_p(blks, al_wrap((b + 1)), nb, b0n)
        }
    }
}

/// Build pre-entry params `ptwc_0..`, materialized `(h.const (i k))` insts for constant-fixnum entry args, and jump args.
/// Returns `(list params insts vars changed)` so `ptwc_pre0` is non-empty and passes literal `h.const` into block 0.
// local
fn xa_air_pwf_ptw_cpre_build(ps: Val, idx: Val, orig: Val, cam: Val, pacc: Val, iacc: Val, vacc: Val, chg: Val) -> Val {
    if ps.is_none() {
        vec![reverse(pacc), reverse(iacc), reverse(vacc), chg]
    } else {
        let p = head(ps);
        let pt = xa_air_v_param_type(p);
        let pf = xa_air_v_param_facts(p);
        let nn = concat("ptwc_", idx.to_string());
        let hit = if (pt.to_string() == "val") {
            cam.get(concat(orig, concat("#", idx.to_string())))
        } else {
            None
        };
        if (pairp(hit) && al_eq(head(hit), true)) {
            let k = tail(hit);
            let cn = concat("ptwc_k", idx.to_string());
            let f1 = cons(vec!["range", k, k], xa_air_opt_facts_add(pf, "fix"));
            let ins = xa_air_mk_inst(vec![vec![cn, "val"]], "h.const", vec![vec![sym("imm-i"), k]], f1, None, None);
            xa_air_pwf_ptw_cpre_build(tail(ps), al_wrap((idx + 1)), orig, cam, cons(vec![nn, pt, f1], pacc), cons(ins, iacc), cons(vec![sym("var"), cn], vacc), true)
        } else {
            xa_air_pwf_ptw_cpre_build(tail(ps), al_wrap((idx + 1)), orig, cam, cons(vec![nn, pt, pf], pacc), iacc, cons(vec![sym("var"), nn], vacc), chg)
        }
    }
}

/// Shift block IDs in `blks[i..nb)` by +1 onto `acc` (used when prepending a pre-entry block at index 0).
// local
fn xa_air_pwf_ptw_shift1(blks: Val, i: Val, nb: Val, acc: Val) -> Val {
    if (i >= nb) {
        reverse(acc)
    } else {
        let b = al_vec_ref(blks, i);
        xa_air_pwf_ptw_shift1(blks, al_wrap((i + 1)), nb, cons(
            xa_air_mk_blk(
                al_wrap((i + 1)),
                xa_air_blk_name(b),
                xa_air_blk_params(b),
                xa_air_blk_insts(b),
                xa_air_blk_term(b),
                xa_air_blk_attrs(b)
            ),
            acc
        ))
    }
}

/// True when any key in `ks` starts with `"ptwc_"`.
// local
fn xa_air_pwf_ptw_has_ptwc_p(ks: Val) -> Val {
    if ks.is_none() {
        None
    } else if ((head(ks).len() >= 5) && al_truthy(&(string_eq_at(head(ks), 0, "ptwc_")))) {
        true
    } else {
        xa_air_pwf_ptw_has_ptwc_p(tail(ks))
    }
}

/// True when any instruction in `insts[i..n)` directly calls `nm`.
// local
fn xa_air_pwf_ptw_insts_call_p(insts: Val, i: Val, n: Val, nm: Val) -> Val {
    if (i >= n) {
        None
    } else if al_truthy(&({
        let ins = xa_air_v_inst_at(insts, i);
        ((xa_air_pwf_op(ins) == "call") && (xa_air_v_callee_name(xa_air_inst_args(ins)) == nm))
    })) {
        true
    } else {
        xa_air_pwf_ptw_insts_call_p(insts, al_wrap((i + 1)), n, nm)
    }
}

/// True when any `blk-ref` in `ops` targets `b0n`.
// local
fn xa_air_pwf_ptw_ops_hit_blk_p(ops: Val, b0n: Val) -> Val {
    if ops.is_none() {
        None
    } else if (pairp(head(ops)) && al_eq(head(head(ops)), sym("blk-ref")) && (nth(1, head(ops)) == b0n)) {
        true
    } else if (pairp(head(ops)) && al_eq(head(head(ops)), sym("sw-arm"))) {
        xa_air_pwf_ptw_ops_hit_blk_p(cons(nth(2, head(ops)), tail(ops)), b0n)
    } else {
        xa_air_pwf_ptw_ops_hit_blk_p(tail(ops), b0n)
    }
}

/// Push vector elements `i..n-1` of a static `mod-data` payload onto worklist `wl`.
// local
fn xa_air_pwf_ptw_esc_push_vec(v: Val, i: i64, n: i64, wl: Val) -> Val {
    if (i >= n) {
        wl
    } else {
        xa_air_pwf_ptw_esc_push_vec(v, al_wrap((i + 1)), n, cons(al_vec_ref(v, i), wl))
    }
}

/// Tail-recursive worklist scan marking any symbol/string inside a static `mod-data` payload as escaped.
/// Fails closed by returning `'overflow` if `fuel` runs out while `wl` is still non-empty (never returns a partial map).
// local
fn xa_air_pwf_ptw_esc_wl(wl: Val, esc: Val, fuel: i64) -> Val {
    if wl.is_none() {
        esc
    } else if (fuel <= 0) {
        sym("overflow")
    } else {
        let v = head(wl);
        let rest = tail(wl);
        if v.is_none() {
            xa_air_pwf_ptw_esc_wl(rest, esc, al_wrap((fuel - 1)))
        } else if symbolp(v) {
            let s = symbol_to_string(v);
            xa_air_pwf_ptw_esc_wl(rest, map_put(map_put(esc, s, true), string_downcase(s), true), al_wrap((fuel - 1)))
        } else if stringp(v) {
            xa_air_pwf_ptw_esc_wl(rest, map_put(esc, v, true), al_wrap((fuel - 1)))
        } else if pairp(v) {
            xa_air_pwf_ptw_esc_wl(cons(head(v), cons(tail(v), rest)), esc, al_wrap((fuel - 1)))
        } else if vecp(v) {
            xa_air_pwf_ptw_esc_wl(xa_air_pwf_ptw_esc_push_vec(v, 0, v.len(), rest), esc, al_wrap((fuel - 1)))
        } else {
            xa_air_pwf_ptw_esc_wl(rest, esc, al_wrap((fuel - 1)))
        }
    }
}

/// Mark any function symbol potentially referenced by module `data` entries (e.g., closures or raw/quoted tables) as escaped.
/// Returns the populated escape map, or `'overflow` (fail-closed) if any non-scalar payload exceeds the traversal fuel.
pub fn xa_air_pwf_ptw_esc_data(items: Val, esc: Val) -> Val {
    if (items.is_none() || al_eq(esc, sym("overflow"))) {
        esc
    } else {
        let it = head(items);
        let kind = nth(1, it);
        let pay = nth(2, it);
        if ((kind == "string") || (kind == "bytes") || (kind == "bigint") || (kind == "f64")) {
            xa_air_pwf_ptw_esc_data(tail(items), esc)
        } else {
            xa_air_pwf_ptw_esc_data(tail(items), xa_air_pwf_ptw_esc_wl(vec![pay], esc, 4096))
        }
    }
}

/// Annotate entry params `ps` of AIR-H function `orig` with `"fix"` + `(range k k)` from whole-module `cam`.
// local
fn xa_air_pwf_ptw_tag_cparams(ps: Val, idx: Val, orig: Val, cam: Val, acc: Val, chg: Val) -> Val {
    if ps.is_none() {
        cons(reverse(acc), chg)
    } else {
        let p = head(ps);
        let pn = xa_air_v_param_name(p);
        let pt = xa_air_v_param_type(p);
        let pf = xa_air_v_param_facts(p);
        let hit = if (pt.to_string() == "val") {
            cam.get(concat(orig, concat("#", idx.to_string())))
        } else {
            None
        };
        if (pairp(hit) && al_eq(head(hit), true)) {
            let k = tail(hit);
            let f1 = xa_air_opt_facts_add(pf, "fix");
            let f2 = cons(vec!["range", k, k], f1);
            xa_air_pwf_ptw_tag_cparams(tail(ps), al_wrap((idx + 1)), orig, cam, cons(vec![pn, pt, f2], acc), true)
        } else {
            xa_air_pwf_ptw_tag_cparams(tail(ps), al_wrap((idx + 1)), orig, cam, cons(p, acc), chg)
        }
    }
}

/// Apply sound whole-module constant-fixnum entry facts to non-escaping `mod-local` AIR-H functions in `pfns`
/// BEFORE H-to-L + Loop BCE so `xa-air-opt-loop-b0-lp` folds `lv_b0` to `(imm-i (* k 8))` on the first pass.
/// When block 0 is a loop header, prepends `ptwc_pre0` materializing `(h.const (i k))` so backedges stay un-narrowed.
pub fn xa_air_pwf_ptw_apply_cargs(fns: Val, esc: Val, cam: Val, wtbl: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else {
        let fn_ = head(fns);
        let nm = xa_air_fn_name(fn_);
        let wp_pin = if (!wtbl.is_none()) {
            {
                let we = xa_sb_get_val(nm, wtbl);
                ((!we.is_none()) && stringp(we[1]))
            }
        } else {
            None
        };
        let blks = (if (esc.contains_key(nm) || al_truthy(&(wp_pin))) { None } else { xa_air_fn_blocks(fn_) });
        let nb = (if vecp(blks) { blks.len() } else { 0 });
        let ok = if (nb >= 1) {
            if (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(fn_), "h-final"))))) {
                if al_truthy(&(xa_air_pwf_ptw_no_self_call_p(blks, 0, nb, nm))) {
                    (
                        (!xa_air_fn_blkidx(fn_).contains_key("ptwc_pre0")) &&
                        (!al_truthy(&(xa_air_pwf_ptw_has_ptwc_p(map_keys(xa_air_fn_valtbl(fn_))))))
                    )
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        };
        if (!al_truthy(&(ok))) {
            xa_air_pwf_ptw_apply_cargs(tail(fns), esc, cam, wtbl, cons(fn_, acc))
        } else {
            let b0 = blks[0];
            let b0n = xa_air_blk_name(b0);
            if (!(al_truthy(&(xa_air_pwf_ptw_b0_reentered_p(blks, 0, nb, b0n))))) {
                let pr = xa_air_pwf_ptw_tag_cparams(xa_air_blk_params(b0), 0, nm, cam, None, None);
                if (!al_truthy(&(tail(pr)))) {
                    xa_air_pwf_ptw_apply_cargs(tail(fns), esc, cam, wtbl, cons(fn_, acc))
                } else {
                    let nb0 = xa_air_mk_blk(
                        xa_air_blk_id(b0),
                        b0n,
                        head(pr),
                        xa_air_blk_insts(b0),
                        xa_air_blk_term(b0),
                        xa_air_blk_attrs(b0)
                    );
                    let nblks = vec_set(blks, 0, nb0);
                    let fn1 = xa_air_mk_fn(
                        nm,
                        head(pr),
                        xa_air_fn_rets(fn_),
                        xa_air_fn_effects(fn_),
                        xa_air_fn_caps(fn_),
                        nblks,
                        HashMap::new(),
                        None,
                        HashMap::new(),
                        xa_air_fn_attrs(fn_)
                    );
                    xa_air_pwf_ptw_apply_cargs(tail(fns), esc, cam, wtbl, cons(xa_air_opt_rebuild_fn(fn1, nblks), acc))
                }
            } else {
                let cp = xa_air_pwf_ptw_cpre_build(xa_air_blk_params(b0), 0, nm, cam, None, None, None, None);
                if (!(al_truthy(&(nth(3, cp))))) {
                    xa_air_pwf_ptw_apply_cargs(tail(fns), esc, cam, wtbl, cons(fn_, acc))
                } else {
                    let pre = xa_air_mk_blk(
                        0,
                        "ptwc_pre0",
                        nth(0, cp),
                        xa_air_list_to_vec(nth(1, cp)),
                        xa_air_mk_term("jump", vec![vec![sym("blk-ref"), b0n, nth(2, cp)]], None, None),
                        None
                    );
                    let nblks = xa_air_list_to_vec(cons(pre, xa_air_pwf_ptw_shift1(blks, 0, nb, None)));
                    let fn1 = xa_air_mk_fn(
                        nm,
                        nth(0, cp),
                        xa_air_fn_rets(fn_),
                        xa_air_fn_effects(fn_),
                        xa_air_fn_caps(fn_),
                        nblks,
                        HashMap::new(),
                        None,
                        HashMap::new(),
                        xa_air_fn_attrs(fn_)
                    );
                    xa_air_pwf_ptw_apply_cargs(tail(fns), esc, cam, wtbl, cons(xa_air_opt_rebuild_fn(fn1, nblks), acc))
                }
            }
        }
    }
}

/// Collect direct `call`/`tailcall` targets of AIR-H block instructions into list `acc`.
// local
fn xa_air_pwf_ptw_h_cs_insts(insts: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let op = xa_air_pwf_op(ins);
        let args = xa_air_inst_args(ins);
        let cn = if ((op == "call") && pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))) {
            xa_air_v_op_arg1(head(args)).to_string()
        } else {
            None
        };
        xa_air_pwf_ptw_h_cs_insts(insts, al_wrap((i + 1)), n, (if cn.is_none() { acc } else { cons(cn, acc) }))
    }
}

/// Collect direct `call`/`tailcall` targets across all blocks of AIR-H function `fn`.
// local
fn xa_air_pwf_ptw_h_cs_blks(blks: Val, b: Val, nb: Val, acc: Val) -> Val {
    if (b >= nb) {
        acc
    } else {
        let blk = al_vec_ref(blks, b);
        let ins = xa_air_blk_insts(blk);
        let a1 = xa_air_pwf_ptw_h_cs_insts(ins, 0, xa_air_v_ninsts(ins), acc);
        let term = xa_air_blk_term(blk);
        let top = (if term.is_none() { "" } else { xa_air_term_op(term).to_string() });
        let targs = (if term.is_none() { None } else { xa_air_term_args(term) });
        let cn = if ((top == "tailcall") && pairp(targs) && al_eq(xa_air_v_op_tag(head(targs)), sym("imm-sym"))) {
            xa_air_v_op_arg1(head(targs)).to_string()
        } else {
            None
        };
        xa_air_pwf_ptw_h_cs_blks(blks, al_wrap((b + 1)), nb, (if cn.is_none() { a1 } else { cons(cn, a1) }))
    }
}

/// True when AIR-H block instructions have no obvious allocation/mutation ops.
// local
fn xa_air_pwf_ptw_h_ro_insts_p(insts: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        true
    } else {
        let op = xa_air_pwf_op(xa_air_v_inst_at(insts, i));
        if ((op == "h.alloc") ||
            (op == "l.alloc") ||
            (op == "l.store") ||
            (op == "l.storex") ||
            (op == "l.store.wb") ||
            (op == "call.ind") ||
            (op == "call.clo") ||
            (op == "h.box") ||
            (op == "h.cons") ||
            (op == "h.make-vec")) {
            None
        } else {
            xa_air_pwf_ptw_h_ro_insts_p(insts, al_wrap((i + 1)), n)
        }
    }
}

/// True when AIR-H function blocks have no handlers or obvious allocation/mutation ops.
// local
fn xa_air_pwf_ptw_h_ro_blks_p(blks: Val, b: Val, nb: Val) -> Val {
    if (b >= nb) {
        true
    } else {
        let blk = al_vec_ref(blks, b);
        let ins = xa_air_blk_insts(blk);
        if (al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))) ||
            (!(al_truthy(&(xa_air_pwf_ptw_h_ro_insts_p(ins, 0, xa_air_v_ninsts(ins))))))) {
            None
        } else {
            xa_air_pwf_ptw_h_ro_blks_p(blks, al_wrap((b + 1)), nb)
        }
    }
}

/// Index AIR-H functions by name in map `acc`.
// local
fn xa_air_pwf_ptw_h_map(fns: Val, acc: Val) -> Val {
    if fns.is_none() {
        acc
    } else {
        xa_air_pwf_ptw_h_map(tail(fns), map_put(acc, xa_air_fn_name(head(fns)), head(fns)))
    }
}

/// Forward BFS adding pure read-only AIR-H callees to `sel` so PTW `ro-fns` sees them.
// local
fn xa_air_pwf_ptw_fwd_bfs(wl: Val, fmap: Val, sel: Val, budget: Val) -> Val {
    if (wl.is_none() || (budget <= 0)) {
        sel
    } else {
        let fn_ = fmap.get(head(wl));
        if fn_.is_none() {
            xa_air_pwf_ptw_fwd_bfs(tail(wl), fmap, sel, budget)
        } else {
            let blks = xa_air_fn_blocks(fn_);
            let cs = xa_air_pwf_ptw_h_cs_blks(blks, 0, blks.len(), None);
            xa_air_pwf_ptw_fwd_push(cs, tail(wl), fmap, sel, budget)
        }
    }
}

/// Enqueue unseen read-only candidate callees from `cs` into `sel` and `wl`.
// local
fn xa_air_pwf_ptw_fwd_push(cs: Val, wl: Val, fmap: Val, sel: Val, budget: Val) -> Val {
    if (cs.is_none() || (budget <= 0)) {
        xa_air_pwf_ptw_fwd_bfs(wl, fmap, sel, budget)
    } else {
        let c = head(cs);
        let cfn = (if sel.contains_key(c) { None } else { fmap.get(c) });
        let ok = if (!cfn.is_none()) {
            if (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(cfn), "acr-preempt"))))) {
                {
                    let bs = xa_air_fn_blocks(cfn);
                    if vecp(bs) {
                        (if (bs.len() > 0) { xa_air_pwf_ptw_h_ro_blks_p(bs, 0, bs.len()) } else { None })
                    } else {
                        None
                    }
                }
            } else {
                None
            }
        } else {
            None
        };
        if al_truthy(&(ok)) {
            xa_air_pwf_ptw_fwd_push(tail(cs), cons(c, wl), fmap, map_put(sel, c, true), al_wrap((budget - 1)))
        } else {
            xa_air_pwf_ptw_fwd_push(tail(cs), wl, fmap, sel, budget)
        }
    }
}

/// Selective module-wide PTW pre-pass for parallel M4b `-O2` builds: pre-screens AIR-H functions in O(insts), tags
/// closed-world constant-fixnum entry args before lowering, lowers only the packed-vector FBIP closure, runs
/// `xa-air-ptw-mod-pass-safe`, promotes `sv-nomv`, and returns `(list hfuncs nil nil)` when zero twins remain.
pub fn xa_air_pwf_ptw_par_prep(hfuncs: Val, data_kinds: Val, mod_data: Val, flm0: Val) -> Val {
    let sc = xa_air_pwf_ptw_scan_all(hfuncs, HashMap::new(), HashMap::new(), None);
    let seeds = nth(2, sc);
    if seeds.is_none() {
        vec![hfuncs, None, None]
    } else {
        let all_m = nth(0, sc);
        let sel0 = xa_air_pwf_ptw_bfs(seeds, nth(1, sc), all_m, flm0, HashMap::new());
        let sel = if (sel0.len() == 0) {
            sel0
        } else {
            xa_air_pwf_ptw_fwd_bfs(map_keys(sel0), xa_air_pwf_ptw_h_map(hfuncs, HashMap::new()), sel0, 64)
        };
        if (sel.len() == 0) {
            vec![hfuncs, None, None]
        } else {
            let pt = xa_air_pwf_ptw_part(hfuncs, sel, None, None);
            let esc0 = xa_air_pwf_ptw_esc_data(mod_data, HashMap::new());
            let pfns = if al_eq(esc0, sym("overflow")) {
                head(pt)
            } else {
                {
                    let ca = xa_air_pwf_ptw_scan_cargs(hfuncs, esc0, HashMap::new());
                    xa_air_pwf_ptw_apply_cargs(head(pt), head(ca), tail(ca), xa_air_wproof_tbl(data_kinds), None)
                }
            };
            let tg = xa_air_opt_par_tag_all(pfns, 0, None, 0);
            let pre = if ((nth(1, tg) < 16) || (nth(2, tg) < 200)) {
                xa_air_opt_hl_fns_loop(pfns, data_kinds, None, None)
            } else {
                {
                    let n_bks = (if (nth(1, tg) >= 128) { 32 } else { xa_air_choose_nchunks(nth(1, tg), None) });
                    let bks = xa_air_opt_par_lpt_buckets(nth(0, tg), n_bks);
                    let ts = xa_air_opt_par_mk_tasks(bks, cons(data_kinds, None), None);
                    let m = xa_air_opt_par_merge_res(pmap_vec(xa_air_opt_hl_par_chunk, ts));
                    xa_air_opt_par_strip_idx(tail(m), None)
                }
            };
            let mid = xa_air_ptw_mod_pass_safe(pre, mod_data);
            if al_eq(mid, pre) {
                vec![hfuncs, None, None]
            } else {
                let keep = xa_air_pwf_ptw_chained(mid, xa_air_pwf_ptw_twin_set(mid, all_m, HashMap::new()), HashMap::new());
                if (keep.len() == 0) {
                    vec![hfuncs, None, None]
                } else {
                    let mk = xa_air_pwf_ptw_filter_mark(mid, all_m, keep, xa_air_pwf_ptw_fn_map(pre, HashMap::new()), None, None);
                    let lfns1 = xa_air_ipa_svnm_promote_x64(head(mk));
                    vec![tail(pt), lfns1, tail(mk)]
                }
            }
        }
    }
}

/// Collect cloned `l.sar(_, 3)` index names from BCE checks `cks` whose preheader proved `>= 0` and no overflow.
// local
fn xa_air_opt_l_cks_set(cks: Val, vmap: Val, fx: Val, acc: Val) -> Val {
    if cks.is_none() {
        acc
    } else {
        let ck = head(cks);
        let cn = nth(1, ck);
        let sp = nth(3, ck);
        let ok = if al_eq(nth(1, sp), sym("x")) {
            if al_truthy(&(nth(2, sp))) {
                (xa_air_opt_loop_def_op(vec![sym("var"), cn], fx) == "l.ult")
            } else {
                None
            }
        } else {
            None
        };
        let ca = (if al_truthy(&(ok)) { xa_air_opt_loop_def_args(vec![sym("var"), cn], fx) } else { None });
        let mv = if (pairp(ca) && al_eq(xa_air_v_op_tag(head(ca)), sym("var"))) {
            vmap.get(xa_air_v_op_arg1(head(ca)))
        } else {
            None
        };
        let iv = (if stringp(mv) { mv } else { (if (pairp(mv) && al_eq(xa_air_v_op_tag(mv), sym("var"))) { xa_air_v_op_arg1(mv) } else { None }) });
        xa_air_opt_l_cks_set(tail(cks), vmap, fx, (if stringp(iv) { map_put(acc, iv, true) } else { acc }))
    }
}

/// Record constant multiple-of-8 `l.add`/`l.sub` offsets across cloned instructions `insts[i..n)` into `am`.
// local
fn xa_air_opt_l_cks_add_insts(insts: Vec<Val>, i: i64, n: i64, am: Val) -> Val {
    if (i >= n) {
        am
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
        let ds = xa_air_inst_dsts(ins);
        let as_ = xa_air_inst_args(ins);
        let ok = (
            ((op == "l.add") || (op == "l.sub")) &&
            (
                pairp(ds) &&
                (
                    tail(ds).is_none() &&
                    (
                        (xa_air_v_dst_type(head(ds)).to_string() == "i64") &&
                        (pairp(as_) && (pairp(tail(as_)) && tail(tail(as_)).is_none()))
                    )
                )
            )
        );
        let pair = if (!al_truthy(&(ok))) {
            None
        } else {
            {
                let a0 = nth(0, as_);
                let a1 = nth(1, as_);
                if ((op == "l.add") &&
                    al_eq(xa_air_v_op_tag(a0), sym("var")) &&
                    al_eq(xa_air_v_op_tag(a1), sym("imm-i"))) {
                    cons(xa_air_v_op_arg1(a0), xa_air_v_op_arg1(a1))
                } else if ((op == "l.add") &&
                    al_eq(xa_air_v_op_tag(a0), sym("imm-i")) &&
                    al_eq(xa_air_v_op_tag(a1), sym("var"))) {
                    cons(xa_air_v_op_arg1(a1), xa_air_v_op_arg1(a0))
                } else if ((op == "l.sub") &&
                    al_eq(xa_air_v_op_tag(a0), sym("var")) &&
                    al_eq(xa_air_v_op_tag(a1), sym("imm-i"))) {
                    let k = xa_air_v_op_arg1(a1);
                    if (numberp(k) && (!f64p(k)) && al_truthy(&(xa_air_l_fixnum_fits(k)))) {
                        cons(xa_air_v_op_arg1(a0), (0 - k))
                    } else {
                        None
                    }
                } else {
                    None
                }
            }
        };
        xa_air_opt_l_cks_add_insts(insts, al_wrap((i + 1)), n, if (pairp(pair) &&
                numberp(tail(pair)) &&
                (!f64p(tail(pair))) &&
                al_truthy(&(xa_air_l_fixnum_fits(tail(pair)))) &&
                (al_mod(tail(pair), 8) == 0) &&
                (tail(pair) >= -32768) &&
                (tail(pair) <= 32768)) {
            map_put(am, xa_air_v_dst_name(head(ds)), pair)
        } else {
            am
        })
    }
}

/// Build block-name map and cloned `l.add`/`l.sub` offset map across `cblks`.
// local
fn xa_air_opt_l_cks_maps(cblks: Val, bm: Val, am: Val) -> Val {
    if cblks.is_none() {
        cons(bm, am)
    } else {
        let blk = head(cblks);
        let ins = xa_air_blk_insts(blk);
        xa_air_opt_l_cks_maps(tail(cblks), map_put(bm, xa_air_blk_name(blk), blk), xa_air_opt_l_cks_add_insts(ins, 0, ins.len(), am))
    }
}

/// Resolve SSA variable `vn` through `am` up to `fuel` hops, returning `(root . k)` with `|8*k| <= 32768`.
// local
fn xa_air_opt_l_cks_resolve(vn: Val, am: Val, off: i64, fuel: i64) -> Val {
    let hit = (if (fuel > 0) { am.get(vn) } else { None });
    if hit.is_none() {
        cons(vn, al_div(off, 8))
    } else {
        let ns = (off + tail(hit));
        if ((ns >= -32768) && (ns <= 32768)) {
            xa_air_opt_l_cks_resolve(head(hit), am, ns, al_wrap((fuel - 1)))
        } else {
            cons(vn, al_div(off, 8))
        }
    }
}

/// Collect proven `(k_lo . k_hi)` intervals per `root` across `ck-set` `l.sar(_, 3)` defs in `insts[i..n)`.
// local
fn xa_air_opt_l_cks_bnds_insts(insts: Vec<Val>, i: i64, n: i64, ck_set: Val, am: Val, bm: Val) -> Val {
    if (i >= n) {
        bm
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
        let ds = xa_air_inst_dsts(ins);
        let as_ = xa_air_inst_args(ins);
        let ok = (
            (op == "l.sar") &&
            (
                pairp(ds) &&
                (
                    tail(ds).is_none() &&
                    (
                        (xa_air_v_dst_type(head(ds)).to_string() == "i64") &&
                        (
                            ck_set.contains_key(xa_air_v_dst_name(head(ds))) &&
                            (
                                pairp(as_) &&
                                (
                                    pairp(tail(as_)) &&
                                    (
                                        tail(tail(as_)).is_none() &&
                                        (
                                            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                                            (al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) && (xa_air_v_op_arg1(nth(1, as_)) == 3))
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        );
        if (!al_truthy(&(ok))) {
            xa_air_opt_l_cks_bnds_insts(insts, al_wrap((i + 1)), n, ck_set, am, bm)
        } else {
            let rk = xa_air_opt_l_cks_resolve(xa_air_v_op_arg1(nth(0, as_)), am, 0, 8);
            let rt = head(rk);
            let k = tail(rk);
            let prev = bm.get(rt);
            let nb = if prev.is_none() {
                cons(k, k)
            } else {
                cons(
                    (if (k < head(prev)) { k } else { head(prev) }),
                    (if (k > tail(prev)) { k } else { tail(prev) })
                )
            };
            xa_air_opt_l_cks_bnds_insts(insts, al_wrap((i + 1)), n, ck_set, am, map_put(bm, rt, nb))
        }
    }
}

/// Collect proven `(k_lo . k_hi)` intervals per `root` across all blocks of `cblks`.
// local
fn xa_air_opt_l_cks_bnds(cblks: Val, ck_set: Val, am: Val, bm: Val) -> Val {
    if cblks.is_none() {
        bm
    } else {
        let ins = xa_air_blk_insts(head(cblks));
        xa_air_opt_l_cks_bnds(tail(cblks), ck_set, am, xa_air_opt_l_cks_bnds_insts(ins, 0, ins.len(), ck_set, am, bm))
    }
}

/// Rewrite any `(l.sar (l.add root 8*k) 3)` in `insts[i..n)` whose `k` lies inside a proven `[k_lo, k_hi]` interval
/// (`k_hi - k_lo <= 4096`) of `bnds` to `(l.add v0 (- k k0))`.
/// Soundness: `d1` proved `s_lo, s_hi in [0, INT64_MAX]` with `s_hi = s_lo + 8*(k_hi - k_lo)`, so every `k in [k_lo, k_hi]`
/// satisfies `0 <= s_lo <= root + 8*k <= s_hi <= INT64_MAX` with zero signed 64-bit wraparound possible.
// local
fn xa_air_opt_l_cks_rw_insts(insts: Vec<Val>, i: i64, n: i64, bnds: Val, am: Val, base_m: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        vec![(if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { insts }), base_m, chg]
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
        let ds = xa_air_inst_dsts(ins);
        let as_ = xa_air_inst_args(ins);
        let ok = (
            (op == "l.sar") &&
            (
                pairp(ds) &&
                (
                    tail(ds).is_none() &&
                    (
                        (xa_air_v_dst_type(head(ds)).to_string() == "i64") &&
                        (
                            pairp(as_) &&
                            (
                                pairp(tail(as_)) &&
                                (
                                    tail(tail(as_)).is_none() &&
                                    (
                                        al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                                        (al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) && (xa_air_v_op_arg1(nth(1, as_)) == 3))
                                    )
                                )
                            )
                        )
                    )
                )
            )
        );
        if (!al_truthy(&(ok))) {
            xa_air_opt_l_cks_rw_insts(insts, al_wrap((i + 1)), n, bnds, am, base_m, (if al_truthy(&(chg)) { cons(ins, acc) } else { acc }), chg)
        } else {
            let dn = xa_air_v_dst_name(head(ds));
            let rk = xa_air_opt_l_cks_resolve(xa_air_v_op_arg1(nth(0, as_)), am, 0, 8);
            let rt = head(rk);
            let k = tail(rk);
            let iv = bnds.get(rt);
            let in_iv = (
                pairp(iv) &&
                (
                    (head(iv) < tail(iv)) &&
                    (((tail(iv) - head(iv)) <= 4096) && ((k >= head(iv)) && (k <= tail(iv))))
                )
            );
            if (!al_truthy(&(in_iv))) {
                xa_air_opt_l_cks_rw_insts(insts, al_wrap((i + 1)), n, bnds, am, base_m, (if al_truthy(&(chg)) { cons(ins, acc) } else { acc }), chg)
            } else {
                let prev = base_m.get(rt);
                if prev.is_none() {
                    xa_air_opt_l_cks_rw_insts(insts, al_wrap((i + 1)), n, bnds, am, map_put(base_m, rt, cons(dn, k)), (if al_truthy(&(chg)) { cons(ins, acc) } else { acc }), chg)
                } else {
                    let diff = (k - tail(prev));
                    let nins = xa_air_mk_inst(
                        ds,
                        "l.add",
                        vec![vec![sym("var"), head(prev)], vec![sym("imm-i"), diff]],
                        xa_air_inst_facts(ins),
                        xa_air_inst_src(ins),
                        xa_air_inst_attrs(ins)
                    );
                    xa_air_opt_l_cks_rw_insts(insts, al_wrap((i + 1)), n, bnds, am, base_m, cons(nins, (if al_truthy(&(chg)) { acc } else { xa_air_opt_gvn_prefix(insts, 0, i, None) })), true)
                }
            }
        }
    }
}

/// Partition `cblks` putting block named `fh` first so `xa-air-opt-blks-pri` roots dominators at `fh` (block 0).
// local
fn xa_air_opt_l_cks_fh0(cblks: Val, fh: Val, fblk: Val, rest: Val) -> Val {
    if cblks.is_none() {
        if fblk.is_none() {
            None
        } else {
            cons(fblk, reverse(rest))
        }
    } else if (xa_air_blk_name(head(cblks)) == fh) {
        xa_air_opt_l_cks_fh0(tail(cblks), fh, head(cblks), rest)
    } else {
        xa_air_opt_l_cks_fh0(tail(cblks), fh, fblk, cons(head(cblks), rest))
    }
}

/// Build block-index map `blk-name -> i` across vector `cvec[i..n)`.
// local
fn xa_air_opt_l_cks_bidx(cvec: Vec<Val>, i: i64, n: i64, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        xa_air_opt_l_cks_bidx(cvec, al_wrap((i + 1)), n, map_put(m, xa_air_blk_name(al_vec_ref(cvec, i)), i))
    }
}

/// Walk `rpo` inheriting dominating `base-m` from each block's immediate dominator (`idom`), rewriting ONLY blocks
/// dominated by the loop guard's continuing arm `cg` (never pre-guard header blocks where `iv == limit`).
// local
fn xa_air_opt_l_cks_rpo(rpo: Val, cvec: Vec<Val>, idom: Val, cg: i64, bnds: Val, am: Val, obm: Val, rwm: Val) -> Val {
    if rpo.is_none() {
        rwm
    } else {
        let b = head(rpo);
        let blk = al_vec_ref(cvec, b);
        let bn = xa_air_blk_name(blk);
        let ins = xa_air_blk_insts(blk);
        let par = (if (b == 0) { None } else { xa_sb_get_val(b, idom) });
        let ibm0 = (if par.is_none() { None } else { obm.get(par) });
        let ibm = (if ibm0.is_none() { HashMap::new() } else { ibm0 });
        if (!(al_truthy(&(xa_air_v_dom_p(cg, b, idom))))) {
            xa_air_opt_l_cks_rpo(tail(rpo), cvec, idom, cg, bnds, am, map_put(obm, b, ibm), rwm)
        } else {
            let r = xa_air_opt_l_cks_rw_insts(ins, 0, ins.len(), bnds, am, ibm, None, None);
            let rwm1 = if al_truthy(&(nth(2, r))) {
                map_put(rwm, bn, xa_air_mk_blk(
                    xa_air_blk_id(blk),
                    bn,
                    xa_air_blk_params(blk),
                    nth(0, r),
                    xa_air_blk_term(blk),
                    xa_air_blk_attrs(blk)
                ))
            } else {
                rwm
            };
            xa_air_opt_l_cks_rpo(tail(rpo), cvec, idom, cg, bnds, am, map_put(obm, b, nth(1, r)), rwm1)
        }
    }
}

/// Replace rewritten blocks in `cblks` preserving original block order.
// local
fn xa_air_opt_l_cks_apply(cblks: Val, rwm: Val, acc: Val) -> Val {
    if cblks.is_none() {
        reverse(acc)
    } else {
        let blk = head(cblks);
        let hit = rwm.get(xa_air_blk_name(blk));
        xa_air_opt_l_cks_apply(tail(cblks), rwm, cons((if hit.is_none() { blk } else { hit }), acc))
    }
}

/// Inside a loop-versioned fast clone `cblks`, fold `(l.sar (l.add root 8*k) 3)` onto `(l.add v0 diff)` for `k`
/// inside proven `[k_lo, k_hi]` check intervals across blocks dominated by the guard's continuing arm `cgn`.
pub fn xa_air_opt_loop_fold_cks_sar(cblks: Val, fh: Val, cgn: Val, cks: Val, vmap: Val, fx: Val) -> Val {
    let ck_set = xa_air_opt_l_cks_set(cks, vmap, fx, HashMap::new());
    if ((ck_set.len() < 2) || (!stringp(cgn))) {
        cblks
    } else {
        let ms = xa_air_opt_l_cks_maps(cblks, HashMap::new(), HashMap::new());
        let am = tail(ms);
        let bnds = xa_air_opt_l_cks_bnds(cblks, ck_set, am, HashMap::new());
        let ord = (if (bnds.len() == 0) { None } else { xa_air_opt_l_cks_fh0(cblks, fh, None, None) });
        if ord.is_none() {
            cblks
        } else {
            let cvec = xa_air_list_to_vec(ord);
            let cidx = xa_air_opt_l_cks_bidx(cvec, 0, cvec.len(), HashMap::new());
            let cg = cidx.get(cgn);
            if (!numberp(cg)) {
                cblks
            } else {
                let pri = xa_air_opt_blks_pri(cvec, cidx);
                let rwm = xa_air_opt_l_cks_rpo(nth(1, pri), cvec, nth(2, pri), cg, bnds, am, HashMap::new(), HashMap::new());
                if (rwm.len() == 0) {
                    cblks
                } else {
                    xa_air_opt_l_cks_apply(cblks, rwm, None)
                }
            }
        }
    }
}

/// True when fact list `fs` contains a `(range lo hi)` proving `|lo|, |hi| <= lim`.
// local
fn xa_air_opt_l_range_within_p(fs: Val, lim: Val) -> Val {
    if fs.is_none() {
        None
    } else if (pairp(head(fs)) &&
        (head(head(fs)).to_string() == "range") &&
        pairp(tail(head(fs))) &&
        pairp(tail(tail(head(fs))))) {
        let lo = nth(1, head(fs));
        let hi = nth(2, head(fs));
        if (numberp(lo) && (!f64p(lo)) && numberp(hi) && (!f64p(hi)) && (lo >= (0 - lim)) && (hi <= lim)) {
            true
        } else {
            xa_air_opt_l_range_within_p(tail(fs), lim)
        }
    } else {
        xa_air_opt_l_range_within_p(tail(fs), lim)
    }
}

/// Record `i64` destination `dn` in `safe-m` when `ins` provably produces a value in `[-2^60, 2^60]` so `root + 8*k`
/// (`|8*k| <= 32768`) cannot overflow signed 64-bit `INT64_MAX`/`INT64_MIN`.
pub fn xa_air_opt_l_idx_safe_track(op: Val, args: Val, dsts: Val, safe_m: Val, valtbl: Val) -> Val {
    if (!(pairp(dsts) && tail(dsts).is_none() && (xa_air_v_dst_type(head(dsts)) == "i64"))) {
        safe_m
    } else {
        let dn = xa_air_v_dst_name(head(dsts));
        if ((op == "l.zext") || (op == "l.sext")) {
            let s = if (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type"))) {
                nth(1, args)
            } else {
                head(args)
            };
            let sty = (if s.is_none() { "" } else { (xa_air_v_op_type(s, valtbl)).to_string() });
            if ((sty == "b1") || (sty == "i8") || (sty == "i16") || (sty == "i32")) {
                map_put(safe_m, dn, true)
            } else {
                safe_m
            }
        } else if (((op == "l.sar") || (op == "l.shr")) &&
            pairp(args) &&
            pairp(tail(args)) &&
            al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i"))) {
            let k = xa_air_v_op_arg1(nth(1, args));
            if (numberp(k) && (!f64p(k)) && (k >= 3) && (k <= 63)) {
                map_put(safe_m, dn, true)
            } else {
                safe_m
            }
        } else if ((op == "l.and") && pairp(args) && pairp(tail(args))) {
            let a0 = nth(0, args);
            let a1 = nth(1, args);
            let k = (if al_eq(xa_air_v_op_tag(a1), sym("imm-i")) { xa_air_v_op_arg1(a1) } else { (if al_eq(xa_air_v_op_tag(a0), sym("imm-i")) { xa_air_v_op_arg1(a0) } else { None }) });
            if (numberp(k) && (!f64p(k)) && (k >= 0) && (k <= 1125899906842624)) {
                map_put(safe_m, dn, true)
            } else {
                safe_m
            }
        } else if ((op == "l.val.bits") && pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("var"))) {
            let fs = xa_air_v_val_facts(xa_air_v_op_arg1(head(args)), valtbl);
            if (al_truthy(&(xa_air_opt_licm_tag_p(fs, "fix"))) &&
                al_truthy(&(xa_air_opt_l_range_within_p(fs, 1125899906842624)))) {
                map_put(safe_m, dn, true)
            } else {
                safe_m
            }
        } else {
            safe_m
        }
    }
}

/// True when `root` is provably bounded away from `INT64_MAX`/`INT64_MIN` so `root + 8*k` (`|8*k| <= 32768`) cannot wrap.
// local
fn xa_air_opt_l_sar3_safe_root_p(vn: Val, safe_m: Val, valtbl: Val) -> Val {
    if safe_m.contains_key(vn) {
        true
    } else {
        xa_air_opt_l_range_within_p(xa_air_v_val_facts(vn, valtbl), 1125899906842624)
    }
}

/// Extracts `(root-var . k)` when `ins` is `(= (d i64) (l.sar (var s) (imm-i 3)))` with `s` in `add-m` (k8 mod 8 == 0)
/// or directly `(s . 0)`, enabling intra-block sibling `l.loadx`/`l.storex` index displacement folding.
pub fn xa_air_opt_l_idx_sar3_entry(args: Val, add_m: Val, valtbl: Val) -> Val {
    if (!(pairp(args) &&
        pairp(tail(args)) &&
        tail(tail(args)).is_none() &&
        al_eq(xa_air_v_op_tag(nth(0, args)), sym("var")) &&
        al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")) &&
        (xa_air_v_op_arg1(nth(1, args)) == 3))) {
        None
    } else {
        let snm = xa_air_v_op_arg1(nth(0, args));
        let hit = add_m.get(snm);
        if ((!hit.is_none()) &&
            (!(al_eq(head(hit), sym("shl")))) &&
            (al_mod(tail(hit), 8) == 0) &&
            (tail(hit) >= -32768) &&
            (tail(hit) <= 32768)) {
            cons(head(hit), al_div(tail(hit), 8))
        } else if al_truthy(&(xa_air_v_type_is_p(xa_air_v_val_type(snm, valtbl), "i64"))) {
            cons(snm, 0)
        } else {
            None
        }
    }
}

/// Folds a sibling `l.loadx`/`l.storex` whose index is `l.sar(l.add(root, 8*k), 3)` onto an earlier in-block
/// access on `(base, root)` at `idx0 = l.sar(l.add(root, 8*k0), 3)` with `0 <= k - k0 <= 511` and `nd` in `0..4095`.
/// Soundness: `sc == 8` is exact mod 2^64 unconditionally; `sc in {1, 2, 4}` requires `root` provably non-overflowing.
/// Returns `(rewritten-or-nil . updated-bsar-m)`.
pub fn xa_air_opt_l_idx_fold_sar3(ins: Val, op: Val, args: Val, sar3_m: Val, bsar_m: Val, safe_m: Val, valtbl: Val) -> Val {
    let is_st = (op == "l.storex");
    let n = xa_list_len(args);
    let min_n = (if al_truthy(&(is_st)) { 5 } else { 4 });
    let max_n = (if al_truthy(&(is_st)) { 6 } else { 5 });
    if ((n < min_n) ||
        (n > max_n) ||
        (!(al_eq(xa_air_v_op_tag(nth(0, args)), sym("imm-type")))) ||
        (!(al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")))) ||
        (!(al_eq(xa_air_v_op_tag(nth(2, args)), sym("var")))) ||
        (!(al_eq(xa_air_v_op_tag(nth(3, args)), sym("imm-i"))))) {
        cons(None, bsar_m)
    } else {
        let idx_nm = xa_air_v_op_arg1(nth(2, args));
        let sh = sar3_m.get(idx_nm);
        let sc = xa_air_v_op_arg1(nth(3, args));
        let d = (if (n == min_n) { 0 } else { (if al_eq(xa_air_v_op_tag(nth(4, args)), sym("imm-i")) { xa_air_v_op_arg1(nth(4, args)) } else { None }) });
        if (sh.is_none() ||
            d.is_none() ||
            (!numberp(sc)) ||
            f64p(sc) ||
            (!al_truthy(&(xa_air_l_fixnum_fits(sc)))) ||
            (!numberp(d)) ||
            f64p(d) ||
            (!((sc == 1) || (sc == 2) || (sc == 4) || (sc == 8))) ||
            ((!(sc == 8)) && (!(al_truthy(&(xa_air_opt_l_sar3_safe_root_p(head(sh), safe_m, valtbl))))))) {
            cons(None, bsar_m)
        } else {
            let key = concat(xa_air_v_op_arg1(nth(1, args)), concat(" ", head(sh)));
            let prev = bsar_m.get(key);
            if prev.is_none() {
                cons(None, map_put(bsar_m, key, cons(idx_nm, tail(sh))))
            } else {
                let diff = (tail(sh) - tail(prev));
                if ((diff < 0) || (diff > 511)) {
                    cons(None, bsar_m)
                } else {
                    let nd = (d + (diff * sc));
                    if ((nd >= 0) && (nd <= 4095)) {
                        let nargs = if al_truthy(&(is_st)) {
                            vec![
                                nth(0, args),
                                nth(1, args),
                                vec![sym("var"), head(prev)],
                                nth(3, args),
                                vec![sym("imm-i"), nd],
                                (if (n == 6) { nth(5, args) } else { nth(4, args) })
                            ]
                        } else {
                            vec![nth(0, args), nth(1, args), vec![sym("var"), head(prev)], nth(3, args), vec![sym("imm-i"), nd]]
                        };
                        cons(
                            xa_air_mk_inst(
                                (if al_truthy(&(is_st)) { None } else { xa_air_inst_dsts(ins) }),
                                op,
                                nargs,
                                xa_air_inst_facts(ins),
                                xa_air_inst_src(ins),
                                xa_air_inst_attrs(ins)
                            ),
                            bsar_m
                        )
                    } else {
                        cons(None, bsar_m)
                    }
                }
            }
        }
    }
}

/// True when `op` is a pure single-result integer comparison that sets CPU flags for `l.select` fusion.
// local
fn xa_air_opt_l_scmp_op_p(op: Val) -> Val {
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
                            ((op == "l.ult") || ((op == "l.ule") || ((op == "l.ugt") || (op == "l.uge"))))
                        )
                    )
                )
            )
        )
    )
}

/// True when `op` is a pure non-trapping `i64` ALU op safe to hoist above a preceding comparison without changing semantics.
// local
fn xa_air_opt_l_pure_alu_p(op: Val) -> Val {
    (
        (op == "l.sar") ||
        (
            (op == "l.shr") ||
            (
                (op == "l.shl") ||
                (
                    (op == "l.add") ||
                    ((op == "l.sub") || ((op == "l.val.bits") || ((op == "l.zext") || (op == "l.sext"))))
                )
            )
        )
    )
}

/// True when operand list `args` mentions SSA variable `vn`.
// local
fn xa_air_opt_l_args_use_p(args: Val, vn: Val) -> Val {
    if args.is_none() {
        None
    } else if (al_eq(xa_air_v_op_tag(head(args)), sym("var")) && (xa_air_v_op_arg1(head(args)) == vn)) {
        true
    } else {
        xa_air_opt_l_args_use_p(tail(args), vn)
    }
}

/// True when `ins` is a single-result `l.select` reading boolean `cnm` as its condition.
// local
fn xa_air_opt_l_sel_uses_p(ins: Val, cnm: Val) -> Val {
    let args = xa_air_inst_args(ins);
    (
        (xa_air_opt_licm_opstr(xa_air_inst_op(ins)) == "l.select") &&
        (
            pairp(args) &&
            (al_eq(xa_air_v_op_tag(head(args)), sym("var")) && (xa_air_v_op_arg1(head(args)) == cnm))
        )
    )
}

/// Sink a single-result comparison (plus its immediately preceding `l.and` when fused into `test`) across one
/// intervening pure `i64` ALU instruction (`l.sar`/`l.add`/...) so x86-64/AArch64 fuses `test/cmp` + `cmov`.
pub fn xa_air_opt_l_sink_cmp_sel(insts: Vec<Val>, i: i64, n: i64, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        cons((if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { insts }), chg)
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
        let dsts = xa_air_inst_dsts(ins);
        let can_swap = if (al_wrap((i + 2)) < n) {
            if al_truthy(&(xa_air_opt_l_scmp_op_p(op))) {
                if pairp(dsts) {
                    if tail(dsts).is_none() {
                        if (xa_air_v_dst_type(head(dsts)) == "b1") {
                            {
                                let cnm = xa_air_v_dst_name(head(dsts));
                                let i1 = al_vec_ref(insts, al_wrap((i + 1)));
                                let op1 = xa_air_opt_licm_opstr(xa_air_inst_op(i1));
                                let d1 = xa_air_inst_dsts(i1);
                                let i2 = al_vec_ref(insts, al_wrap((i + 2)));
                                if al_truthy(&(xa_air_opt_l_pure_alu_p(op1))) {
                                    if pairp(d1) {
                                        if tail(d1).is_none() {
                                            if al_truthy(&(xa_air_opt_l_sel_uses_p(i2, cnm))) {
                                                (
                                                    (!(al_truthy(&(xa_air_opt_l_args_use_p(xa_air_inst_args(i1), cnm))))) &&
                                                    (!(al_truthy(&(xa_air_opt_l_args_use_p(xa_air_inst_args(ins), xa_air_v_dst_name(head(d1)))))))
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
        if (!al_truthy(&(can_swap))) {
            xa_air_opt_l_sink_cmp_sel(insts, al_wrap((i + 1)), n, (if al_truthy(&(chg)) { cons(ins, acc) } else { acc }), chg)
        } else {
            let i1 = al_vec_ref(insts, al_wrap((i + 1)));
            let t1 = xa_air_v_dst_name(head(xa_air_inst_dsts(i1)));
            let prev_acc = (if al_truthy(&(chg)) { acc } else { xa_air_opt_gvn_prefix(insts, 0, i, None) });
            let pull_and = if pairp(prev_acc) {
                if ((op == "l.eq") || (op == "l.ne")) {
                    {
                        let ip = head(prev_acc);
                        let dp = xa_air_inst_dsts(ip);
                        if (xa_air_opt_licm_opstr(xa_air_inst_op(ip)) == "l.and") {
                            if pairp(dp) {
                                if tail(dp).is_none() {
                                    {
                                        let vp = xa_air_v_dst_name(head(dp));
                                        if al_truthy(&(xa_air_opt_l_args_use_p(xa_air_inst_args(ins), vp))) {
                                            (
                                                (!(al_truthy(&(xa_air_opt_l_args_use_p(xa_air_inst_args(i1), vp))))) &&
                                                (!(al_truthy(&(xa_air_opt_l_args_use_p(xa_air_inst_args(ip), t1)))))
                                            )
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
                } else {
                    None
                }
            } else {
                None
            };
            if al_truthy(&(pull_and)) {
                xa_air_opt_l_sink_cmp_sel(insts, al_wrap((i + 2)), n, cons(ins, cons(head(prev_acc), cons(i1, tail(prev_acc)))), true)
            } else {
                xa_air_opt_l_sink_cmp_sel(insts, al_wrap((i + 2)), n, cons(ins, cons(i1, prev_acc)), true)
            }
        }
    }
}

/// Direct AIR-L regression probe for `xa-air-opt-l-idx-fold-sar3` overflow soundness: parses `src`, runs
/// `xa-air-opt-l-idx-disp-fn`, and returns the printed AIR-L of its first function.
pub fn xa_air_opt_l_idx_sar3_probe(src: Val) -> Val {
    let pr = xa_air_parse_str(src);
    if al_truthy(&(xa_air_err_p(pr))) {
        concat("PARSE-ERR:", tail(pr))
    } else {
        let __th_1 = pr;
        let __th_2 = tail(__th_1);
        let __th_3 = xa_air_mod_funcs(__th_2);
        let __th_4 = head(__th_3);
        let __th_5 = xa_air_opt_l_idx_disp_fn(__th_4);
        xa_air_print_fn(__th_5)
    }
}

/// Build a list of `n` zeros prepended to `tail` for `xa-air-pwf-ptw-esc-data-probe`.
// local
fn xa_air_pwf_ptw_esc_mklist(n: i64, tail_2: Val) -> Val {
    if (n <= 0) {
        tail_2
    } else {
        xa_air_pwf_ptw_esc_mklist(al_wrap((n - 1)), cons(0, tail_2))
    }
}

/// Direct regression probe for `xa-air-pwf-ptw-esc-data`: returns `'overflow` on a `n`-element quoted list or
/// whether symbol `target` is marked escaped in a small quoted table.
pub fn xa_air_pwf_ptw_esc_data_probe(n: Val, target: Val) -> Val {
    let xs = xa_air_pwf_ptw_esc_mklist(n, vec![target]);
    let r = xa_air_pwf_ptw_esc_data(vec![vec!["d0", "list", xs]], HashMap::new());
    if al_eq(r, sym("overflow")) {
        sym("overflow")
    } else if r.contains_key(target) {
        sym("escaped")
    } else {
        sym("missed")
    }
}

/// Collect deduplicated `rt_clo_*` references across `lmod` and `cmod` reusing an already-built `bclo-tbl`.
// local
fn xa_air_m4b_collect_bclo_refs_tbl(lmod: Val, cmod: Val, tbl: Val) -> Val {
    let r0 = if lmod.is_none() {
        cons(HashMap::new(), None)
    } else {
        xa_air_rt_collect_fns_bclos(xa_air_mod_funcs(lmod), tbl, HashMap::new(), None)
    };
    let r1 = if lmod.is_none() {
        r0
    } else {
        xa_air_rt_scan_sexp_bclos(xa_air_mod_data(lmod), tbl, head(r0), tail(r0))
    };
    let r2 = if cmod.is_none() {
        r1
    } else {
        xa_air_rt_scan_sexp_bclos(xa_cmod_xcmdata(cmod), tbl, head(r1), tail(r1))
    };
    let r3 = if cmod.is_none() {
        r2
    } else {
        xa_air_rt_scan_sexp_bclos(xa_cmod_xcmquos(cmod), tbl, head(r2), tail(r2))
    };
    reverse(tail(r3))
}

/// Mark any `imm-sym` (and its checked wproof fallback partner) in operand worklist `stk` as escaped in `esc-m`.
// local
fn xa_air_m4b_kds_esc_ops(stk: Val, esc_m: Val) -> Val {
    if stk.is_none() {
        esc_m
    } else {
        let a = head(stk);
        let r = tail(stk);
        let tg = xa_air_v_op_tag(a);
        if al_eq(tg, sym("imm-sym")) {
            let s = xa_air_v_op_arg1(a).to_string();
            let pt = xa_air_wproof_partner(s);
            let e1 = map_put(esc_m, s, true);
            xa_air_m4b_kds_esc_ops(r, (if pt.is_none() { e1 } else { map_put(e1, pt, true) }))
        } else if al_eq(tg, sym("blk-ref")) {
            xa_air_m4b_kds_esc_ops(xa_append_fast(xa_air_v_op_arg2(a), r), esc_m)
        } else if al_eq(tg, sym("sw-arm")) {
            xa_air_m4b_kds_esc_ops(cons(nth(2, a), r), esc_m)
        } else {
            xa_air_m4b_kds_esc_ops(r, esc_m)
        }
    }
}

/// Collect constant integer values defined locally in a caller block (exact mirror of `xa-air-opt-kd-caller-consts`).
// local
fn xa_air_m4b_kds_consts(insts: Vec<Val>, i: i64, n: i64, cm: Val) -> Val {
    if (i >= n) {
        cm
    } else {
        let ins = al_vec_ref(insts, i);
        let dsts = xa_air_inst_dsts(ins);
        let dn = (if (pairp(dsts) && tail(dsts).is_none()) { xa_air_v_dst_name(head(dsts)) } else { None });
        let dty = (if dn.is_none() { "" } else { xa_air_v_dst_type(head(dsts)).to_string() });
        let op = xa_air_inst_op(ins).to_string();
        let args = xa_air_inst_args(ins);
        let tag0_p = xa_air_opt_kd_attr_true_p(xa_air_inst_attrs(ins), "tag0");
        let ncm = (if dn.is_none() { cm } else { (if ((op == "h.const") &&
            pairp(args) &&
            al_eq(xa_air_v_op_tag(head(args)), sym("imm-i")) &&
            al_truthy(&(xa_air_l_fixnum_fits(xa_air_v_op_arg1(head(args)))))) { {
            let w = (8 * xa_air_v_op_arg1(head(args)));
            map_put(cm, dn, cons(w, w))
        } } else { (if ((op == "l.add") &&
            (dty == "i64") &&
            pairp(args) &&
            pairp(tail(args)) &&
            al_eq(xa_air_v_op_tag(nth(0, args)), sym("imm-i")) &&
            (nth(1, args) == vec![sym("imm-i"), 0])) { {
            let w = xa_air_opt_kb_wrap(xa_air_v_op_arg1(nth(0, args)));
            map_put(cm, dn, cons(w, w))
        } } else { (if ((op == "l.fix.word") && pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-i"))) { {
            let w0 = xa_air_opt_kb_wrap(xa_air_v_op_arg1(head(args)));
            let w = (if al_truthy(&(tag0_p)) { w0 } else { xa_air_opt_kb_and(w0, -8) });
            map_put(cm, dn, cons(w, w))
        } } else { (if ((op == "l.fix.word") &&
            pairp(args) &&
            al_eq(xa_air_v_op_tag(head(args)), sym("var")) &&
            cm.contains_key(xa_air_v_op_arg1(head(args)))) { {
            let r = cm.get(xa_air_v_op_arg1(head(args)));
            if al_truthy(&(tag0_p)) {
                map_put(cm, dn, r)
            } else if (pairp(r) && (head(r) == tail(r))) {
                let w = xa_air_opt_kb_and(head(r), -8);
                map_put(cm, dn, cons(w, w))
            } else {
                cm
            }
        } } else { (if (((op == "l.val.bits") || (op == "h.refine")) &&
            pairp(args) &&
            al_eq(xa_air_v_op_tag(head(args)), sym("var")) &&
            cm.contains_key(xa_air_v_op_arg1(head(args)))) { map_put(cm, dn, cm.get(xa_air_v_op_arg1(head(args)))) } else { (if (op == "call.rt") { xa_word_kd_caller_u64_const(dn, args, cm) } else { cm }) }) }) }) }) }) });
        xa_air_m4b_kds_consts(insts, al_wrap((i + 1)), n, ncm)
    }
}

/// Resolve call argument operands under `cm` into interval tuples and join them into `seed-m`.
// local
fn xa_air_m4b_kds_cargs(args: Val, cm: Val, acc: Val) -> Val {
    if args.is_none() {
        reverse(acc)
    } else {
        let a = head(args);
        let tg = xa_air_v_op_tag(a);
        let r = (if al_eq(tg, sym("var")) { cm.get(xa_air_v_op_arg1(a)) } else { (if al_eq(tg, sym("imm-i")) { {
            let w = xa_air_opt_kb_wrap(xa_air_v_op_arg1(a));
            cons(w, w)
        } } else { None }) });
        xa_air_m4b_kds_cargs(tail(args), cm, cons(r, acc))
    }
}

/// Elementwise interval join of two call-site argument tuples `a` and `b`.
// local
fn xa_air_m4b_kds_join(a: Val, b: Val, acc: Val) -> Val {
    if (a.is_none() || b.is_none()) {
        reverse(acc)
    } else {
        let x = head(a);
        let y = head(b);
        let j = if (x.is_none() || y.is_none()) {
            None
        } else {
            cons(
                (if (head(x) < head(y)) { head(x) } else { head(y) }),
                (if (tail(x) > tail(y)) { tail(x) } else { tail(y) })
            )
        };
        xa_air_m4b_kds_join(tail(a), tail(b), cons(j, acc))
    }
}

/// Record one call-site argument interval tuple `tup` into `seed-m` under `tgt`.
// local
fn xa_air_m4b_kds_add1(tgt: Val, tup: Val, seed_m: Val) -> Val {
    if (!seed_m.contains_key(tgt)) {
        map_put(seed_m, tgt, tup)
    } else {
        let old = seed_m.get(tgt);
        if ((!(al_eq(old, sym("bad")))) && (xa_list_len(old) == xa_list_len(tup))) {
            map_put(seed_m, tgt, xa_air_m4b_kds_join(old, tup, None))
        } else {
            map_put(seed_m, tgt, sym("bad"))
        }
    }
}

/// Record `tup` for direct callee `tgt` and its checked wproof fallback partner when present.
// local
fn xa_air_m4b_kds_add(tgt: Val, tup: Val, seed_m: Val) -> Val {
    let sm1 = xa_air_m4b_kds_add1(tgt, tup, seed_m);
    let pt = xa_air_wproof_partner(tgt);
    if pt.is_none() {
        sm1
    } else {
        xa_air_m4b_kds_add1(pt, tup, sm1)
    }
}

/// Scan caller instructions `insts[i..n)` for escapes and call-site constant seeds without running `ipa-hrel`.
// local
fn xa_air_m4b_kds_insts(insts: Vec<Val>, i: i64, n: i64, cm: Val, esc_m: Val, seed_m: Val) -> Val {
    if (i >= n) {
        cons(esc_m, seed_m)
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let args = xa_air_inst_args(ins);
        if ((op == "call") && pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))) {
            xa_air_m4b_kds_insts(insts, al_wrap((i + 1)), n, cm, xa_air_m4b_kds_esc_ops(tail(args), esc_m), xa_air_m4b_kds_add(xa_air_v_op_arg1(head(args)).to_string(), xa_air_m4b_kds_cargs(tail(args), cm, None), seed_m))
        } else {
            xa_air_m4b_kds_insts(insts, al_wrap((i + 1)), n, cm, xa_air_m4b_kds_esc_ops(args, esc_m), seed_m)
        }
    }
}

/// Scan caller blocks `blocks[b..nb)` accumulating escaped symbols and direct call-site constant seeds.
// local
fn xa_air_m4b_kds_blks(blocks: Vec<Val>, b: i64, nb: i64, cm: Val, esc_m: Val, seed_m: Val) -> Val {
    if (b >= nb) {
        cons(esc_m, seed_m)
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let cm1 = xa_air_m4b_kds_consts(insts, 0, insts.len(), cm);
        let ir = xa_air_m4b_kds_insts(insts, 0, insts.len(), cm1, esc_m, seed_m);
        let term = xa_air_blk_term(blk);
        let top = (if term.is_none() { "" } else { xa_air_term_op(term).to_string() });
        let targs = (if term.is_none() { None } else { xa_air_term_args(term) });
        if ((top == "tailcall") && pairp(targs) && al_eq(xa_air_v_op_tag(head(targs)), sym("imm-sym"))) {
            xa_air_m4b_kds_blks(blocks, al_wrap((b + 1)), nb, cm1, xa_air_m4b_kds_esc_ops(tail(targs), head(ir)), xa_air_m4b_kds_add(xa_air_v_op_arg1(head(targs)).to_string(), xa_air_m4b_kds_cargs(tail(targs), cm1, None), tail(ir)))
        } else {
            xa_air_m4b_kds_blks(blocks, al_wrap((b + 1)), nb, cm1, xa_air_m4b_kds_esc_ops(targs, head(ir)), tail(ir))
        }
    }
}

/// Mark any `(sym ...)` or `(imm-sym ...)` inside module data `stk` as escaped in `esc-m`.
// local
fn xa_air_m4b_kds_data(stk: Val, esc_m: Val) -> Val {
    if stk.is_none() {
        esc_m
    } else {
        let x = head(stk);
        let r = tail(stk);
        if (!pairp(x)) {
            xa_air_m4b_kds_data(r, esc_m)
        } else if ((al_eq(head(x), sym("sym")) || al_eq(head(x), sym("imm-sym"))) && pairp(tail(x))) {
            xa_air_m4b_kds_data(r, map_put(esc_m, head(tail(x)).to_string(), true))
        } else {
            xa_air_m4b_kds_data(cons(head(x), cons(tail(x), r)), esc_m)
        }
    }
}

/// Scan all module functions `fns` accumulating `(esc-m . seed-m)` without running `ipa-hrel`.
// local
fn xa_air_m4b_kds_fns(fns: Val, esc_m: Val, seed_m: Val) -> Val {
    if fns.is_none() {
        cons(esc_m, seed_m)
    } else {
        let blks = xa_air_fn_blocks(head(fns));
        let r = xa_air_m4b_kds_blks(blks, 0, blks.len(), HashMap::new(), esc_m, seed_m);
        xa_air_m4b_kds_fns(tail(fns), head(r), tail(r))
    }
}

/// Fast `(esc-m . seed-m)` collector mirroring `xa-air-opt-kd-collect-seeds` without `xa-air-ipa-hrel-mod`.
pub fn xa_air_m4b_kd_scan_only(fns: Val, data: Val) -> Val {
    xa_air_m4b_kds_fns(fns, xa_air_m4b_kds_data(data, HashMap::new()), HashMap::new())
}

/// Run fused `'def` tasks in parallel with `'bclotbl` and optional deferred type check `'tychk`, returning `(raw-vec . bclo-tbl)`.
// local
fn xa_air_m4b_pmap_def_bclo(tasks: Val, chk: Val) -> Val {
    let n = tasks.len();
    let tail_2 = cons(cons(sym("bclotbl"), None), (if chk.is_none() { None } else { vec![cons(sym("tychk"), chk)] }));
    let rv = pmap_vec(
        xa_air_m4b_chk_wave_worker,
        xa_air_list_to_vec(xa_air_m4b_tag_tasks_loop(tasks, sym("def"), al_wrap((n - 1)), tail_2))
    );
    cons(xa_air_vec_from_loop(rv, 0, n, None), al_at(rv, n))
}

/// True when `hrel = (prng . rel-m)` would stamp any function in chunk metadata list `meta` (exact `hrel-apply-one` test).
// local
fn xa_air_m4b_meta_hrel_hit_p(meta: Val, prng: Val, rel_m: Val) -> Val {
    if (meta.is_none() || al_eq(head(meta), sym("meta"))) {
        None
    } else if al_truthy(&({
        let ent = head(meta);
        let knm = xa_air_m4b_base_nm(nth(0, ent));
        let fp_r = xa_air_ipa_lr_stamp_ps(nth(1, ent), knm, 0, HashMap::new(), prng, None, None);
        let bp_r = xa_air_ipa_lr_stamp_ps(nth(2, ent), knm, 0, HashMap::new(), prng, None, None);
        let rseed = xa_air_ipa_lsub_seed_ps(knm, head(bp_r), 0, head(bp_r), rel_m, None, HashMap::new());
        al_or(tail(fp_r), || al_or(tail(bp_r), || (rseed.len() > 0)))
    })) {
        true
    } else {
        xa_air_m4b_meta_hrel_hit_p(tail(meta), prng, rel_m)
    }
}

/// Collect chunk indices `i..n-1` whose speculative metadata in `rv` received at least one `hrel` stamp.
// local
fn xa_air_m4b_find_hrel_hits(rv: Val, i: i64, n: i64, prng: Val, rel_m: Val, acc: Val) -> Val {
    if (i >= n) {
        reverse(acc)
    } else {
        let res = al_at(rv, i);
        let meta = nth(4, res);
        xa_air_m4b_find_hrel_hits(rv, al_wrap((i + 1)), n, prng, rel_m, (if al_truthy(&(xa_air_m4b_meta_hrel_hit_p(meta, prng, rel_m))) { cons(i, acc) } else { acc }))
    }
}

/// Rebuild one `hfn` task `tk` with updated `kd-full` and `want-meta = nil` for exact hit-chunk recompilation.
// local
fn xa_air_m4b_hfn_task_with_kd(tk: Val, kd_full: Val) -> Val {
    let w = nth(7, tk);
    vec![
        nth(0, tk),
        nth(1, tk),
        nth(2, tk),
        nth(3, tk),
        nth(4, tk),
        nth(5, tk),
        nth(6, tk),
        vec![nth(0, w), nth(1, w), nth(2, w), nth(3, w), kd_full, nth(5, w), None]
    ]
}

/// Build recompile task list for hit chunk indices `hits`.
// local
fn xa_air_m4b_mk_recomp_tasks(hits: Val, tasks: Val, kd_full: Val, acc: Val) -> Val {
    if hits.is_none() {
        xa_air_list_to_vec(reverse(acc))
    } else {
        xa_air_m4b_mk_recomp_tasks(tail(hits), tasks, kd_full, cons(xa_air_m4b_hfn_task_with_kd(al_at(tasks, head(hits)), kd_full), acc))
    }
}

/// Splice recompiled hit chunk results `rvec` back into their exact slots in `out-v`.
// local
fn xa_air_m4b_splice_hits(hits: Val, rvec: Val, j: i64, out_v: Val) -> Val {
    if hits.is_none() {
        out_v
    } else {
        xa_air_m4b_splice_hits(tail(hits), rvec, al_wrap((j + 1)), vec_set(out_v, head(hits), al_at(rvec, j)))
    }
}

/// Run fused `'hfn` tasks overlapped with `'bclotbl`, optional `'hrel` (`hrel-arg`), and optional `'tychk`;
/// recompile only chunks whose metadata actually received an `hrel` stamp. Returns `(list raw-vec bclo-tbl)`.
// local
fn xa_air_m4b_pmap_hfn_spec(tasks: Val, chk: Val, hrel_arg: Val, kd_base: Val) -> Val {
    let n = tasks.len();
    let t0 = (if chk.is_none() { None } else { vec![cons(sym("tychk"), chk)] });
    let t1 = (if hrel_arg.is_none() { t0 } else { cons(cons(sym("hrel"), hrel_arg), t0) });
    let tail_2 = cons(cons(sym("bclotbl"), None), t1);
    let rv = pmap_vec(
        xa_air_m4b_chk_wave_worker,
        xa_air_list_to_vec(xa_air_m4b_tag_tasks_loop(tasks, sym("hfn"), al_wrap((n - 1)), tail_2))
    );
    let raw0 = xa_air_vec_from_loop(rv, 0, n, None);
    let bclo_tbl = al_at(rv, n);
    let hrel = (if hrel_arg.is_none() { None } else { al_at(rv, al_wrap((n + 1))) });
    if hrel.is_none() {
        vec![raw0, bclo_tbl]
    } else {
        let hits = xa_air_m4b_find_hrel_hits(raw0, 0, n, head(hrel), tail(hrel), None);
        if hits.is_none() {
            vec![raw0, bclo_tbl]
        } else {
            let kd_full = cons(map_put(head(kd_base), sym("__hrel_ipa__"), hrel), tail(kd_base));
            let rvec = if tail(hits).is_none() {
                vec![xa_air_m4b_par_fused_hfunc_chunk(xa_air_m4b_hfn_task_with_kd(al_at(tasks, head(hits)), kd_full))]
            } else {
                pmap_vec(xa_air_m4b_par_fused_hfunc_chunk, xa_air_m4b_mk_recomp_tasks(hits, tasks, kd_full, None))
            };
            vec![xa_air_m4b_splice_hits(hits, rvec, 0, raw0), bclo_tbl]
        }
    }
}

/// Lower one indexed AIR-H bucket through `xa-air-opt-h-fn-dk` and `xa-air-h2l-fn-with-data`.
// local
fn xa_air_m4b_par_h2l_loop(items: Val, dk: Val, acc: Val) -> Val {
    if items.is_none() {
        cons(true, reverse(acc))
    } else {
        let it = head(items);
        xa_air_m4b_par_h2l_loop(tail(items), dk, cons(cons(head(it), xa_air_h2l_fn_with_data(xa_air_opt_h_fn_dk(tail(it), dk), dk)), acc))
    }
}

/// Bucket worker entry for order-preserving parallel AIR-H to AIR-L lowering.
// local
fn xa_air_m4b_par_h2l_bucket(task: Val) -> Val {
    xa_air_m4b_par_h2l_loop(head(task), tail(task), None)
}

/// Fused `-O1` bucket loop running H-opt -> H2L -> KD apply -> `xa-air-m4b-opt-l-fn-pre` in one wave.
// local
fn xa_air_m4b_par_hl1_loop(items: Val, dk: Val, kd_ctx: Val, acc: Val) -> Val {
    if items.is_none() {
        cons(true, reverse(acc))
    } else {
        let it = head(items);
        xa_air_m4b_par_hl1_loop(tail(items), dk, kd_ctx, cons(
            cons(
                head(it),
                xa_air_m4b_opt_l_fn_pre(xa_air_opt_kd_apply_one(xa_air_h2l_fn_with_data(xa_air_opt_h_fn_dk(tail(it), dk), dk), kd_ctx))
            ),
            acc
        ))
    }
}

/// Bucket worker entry for fused `-O1` order-preserving small-module lowering and pre-optimization.
// local
fn xa_air_m4b_par_hl1_bucket(task: Val) -> Val {
    let sh = tail(task);
    xa_air_m4b_par_hl1_loop(head(task), head(sh), tail(sh), None)
}

/// Apply KD seeds and `xa-air-m4b-opt-l-fn-pre` over one indexed AIR-L bucket.
// local
fn xa_air_m4b_par_lpre_loop(items: Val, kd_ctx: Val, acc: Val) -> Val {
    if items.is_none() {
        cons(true, reverse(acc))
    } else {
        let it = head(items);
        xa_air_m4b_par_lpre_loop(tail(items), kd_ctx, cons(cons(head(it), xa_air_m4b_opt_l_fn_pre(xa_air_opt_kd_apply_one(tail(it), kd_ctx))), acc))
    }
}

/// Bucket worker entry for order-preserving parallel AIR-L pre-optimization.
// local
fn xa_air_m4b_par_lpre_bucket(task: Val) -> Val {
    xa_air_m4b_par_lpre_loop(head(task), tail(task), None)
}

/// Apply `xa-air-m4b-opt-l-fn-post-ro` over one indexed AIR-L bucket with shared `ro-fns`.
// local
fn xa_air_m4b_par_lpost_loop(items: Val, ro_fns: Val, acc: Val) -> Val {
    if items.is_none() {
        cons(true, reverse(acc))
    } else {
        let it = head(items);
        xa_air_m4b_par_lpost_loop(tail(items), ro_fns, cons(cons(head(it), xa_air_m4b_opt_l_fn_post_ro(tail(it), ro_fns)), acc))
    }
}

/// Bucket worker entry for order-preserving parallel AIR-L post-optimization.
// local
fn xa_air_m4b_par_lpost_bucket(task: Val) -> Val {
    xa_air_m4b_par_lpost_loop(head(task), tail(task), None)
}

/// Apply `xa-air-opt-r2-post-fn` over one indexed `-O2` AIR-L bucket.
// local
fn xa_air_m4b_par_r2post_loop(items: Val, acc: Val) -> Val {
    if items.is_none() {
        cons(true, reverse(acc))
    } else {
        let it = head(items);
        xa_air_m4b_par_r2post_loop(tail(items), cons(cons(head(it), xa_air_opt_r2_post_fn(tail(it))), acc))
    }
}

/// Bucket worker entry for order-preserving parallel `-O2` R2 post-optimization.
// local
fn xa_air_m4b_par_r2post_bucket(task: Val) -> Val {
    xa_air_m4b_par_r2post_loop(head(task), None)
}

/// Sequential `xa-air-m4b-opt-l-fn-post-ro` over `fns` (avoids worker spawn overhead for tiny `-O1` post waves).
// local
fn xa_air_m4b_seq_lpost_loop(fns: Val, ro_fns: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else {
        xa_air_m4b_seq_lpost_loop(tail(fns), ro_fns, cons(xa_air_m4b_opt_l_fn_post_ro(head(fns), ro_fns), acc))
    }
}

/// Apply a pure bucket worker `tag` across `fns` in `k`-way LPT-balanced parallel buckets preserving exact order.
// local
fn xa_air_m4b_par_map_ord(fns: Val, tag: Val, shared: Val, max_k: i64) -> Val {
    let tg = xa_air_opt_par_tag_all(fns, 0, None, 0);
    let n = nth(1, tg);
    let k = (if (n < max_k) { n } else { max_k });
    let bks = xa_air_opt_par_lpt_buckets(nth(0, tg), k);
    let ts = xa_air_opt_par_mk_tasks(bks, shared, None);
    let m = xa_air_opt_par_merge_res(
        pmap_vec(
            xa_air_m4b_chk_wave_worker,
            xa_air_list_to_vec(xa_air_m4b_tag_tasks_loop(ts, tag, al_wrap((ts.len() - 1)), None))
        )
    );
    xa_air_opt_par_strip_idx(tail(m), None)
}

/// Revalidate or demote W13-C `wproof` sites only on functions carrying `(wproof-calls ...)`.
// local
fn xa_air_m4b_wproof_pre_ipa(fns: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else {
        let fn_ = head(fns);
        xa_air_m4b_wproof_pre_ipa(tail(fns), cons((if xa_air_wproof_calls_of(fn_).is_none() { fn_ } else { xa_air_wproof_l_check(fn_) }), acc))
    }
}

/// Order-preserving parallel small-module optimizer replacing sequential `xa-air-opt-compile-hmod-opts` on `< 64`-fn
/// builds (`bench/u64/u64_bench.aln` etc.): uses 1 fused wave at `-O1` (zero `ipa-hrel`, sequential `lpost`), and compact
/// `k <= 4` waves at `-O2` while preserving 100% identical function order and ELF bytes. Returns `(lmod . bclo-tbl)`.
// local
fn xa_air_m4b_opt_hmod_par_small(hmod: Val, no_inline_p: Val, o2_p: Val, chk: Val) -> Val {
    let hmod1 = (if al_truthy(&(no_inline_p)) { hmod } else { xa_air_opt_h_inline_mod(hmod) });
    let mod_data = xa_air_mod_data(hmod1);
    let dk0 = xa_air_h2l_build_data_kinds(mod_data, HashMap::new());
    let wcr = xa_air_wproof_certify_fns_opt(xa_air_mod_funcs(hmod1), dk0);
    let hfns = head(wcr);
    let dk = tail(wcr);
    let tg = xa_air_opt_par_tag_all(hfns, 0, None, 0);
    let n = nth(1, tg);
    let k_lim = (if (n <= 32) { 4 } else { 8 });
    let k = (if (n < k_lim) { n } else { k_lim });
    let bks = xa_air_opt_par_lpt_buckets(nth(0, tg), k);
    let t0 = (if chk.is_none() { None } else { vec![cons(sym("tychk"), chk)] });
    let pre_pr = if (!al_truthy(&(o2_p))) {
        {
            let kd1 = xa_air_m4b_kd_scan_only(hfns, mod_data);
            let ts = xa_air_opt_par_mk_tasks(bks, cons(dk, kd1), None);
            let nt = ts.len();
            let tail_2 = cons(cons(sym("bclotbl"), None), t0);
            let rv = pmap_vec(
                xa_air_m4b_chk_wave_worker,
                xa_air_list_to_vec(xa_air_m4b_tag_tasks_loop(ts, sym("hl1"), al_wrap((nt - 1)), tail_2))
            );
            cons(
                xa_air_opt_par_strip_idx(
                    tail(xa_air_opt_par_merge_res(xa_air_vec_from_loop(rv, 0, nt, None))),
                    None
                ),
                al_at(rv, nt)
            )
        }
    } else {
        {
            let ts = xa_air_opt_par_mk_tasks(bks, dk, None);
            let nt = ts.len();
            let tail_2 = cons(cons(sym("kdseeds"), cons(hfns, mod_data)), cons(cons(sym("bclotbl"), None), t0));
            let rv = pmap_vec(
                xa_air_m4b_chk_wave_worker,
                xa_air_list_to_vec(xa_air_m4b_tag_tasks_loop(ts, sym("h2l"), al_wrap((nt - 1)), tail_2))
            );
            let h2l_fns = xa_air_opt_par_strip_idx(
                tail(xa_air_opt_par_merge_res(xa_air_vec_from_loop(rv, 0, nt, None))),
                None
            );
            cons(
                xa_air_m4b_par_map_ord(h2l_fns, sym("lpre"), al_at(rv, nt), k_lim),
                al_at(rv, al_wrap((nt + 1)))
            )
        }
    };
    let pre = head(pre_pr);
    let bclo_tbl = tail(pre_pr);
    let mid = xa_air_ptw_mod_pass_safe(pre, mod_data);
    let f0 = xa_air_m4b_wproof_pre_ipa(mid, None);
    let f1 = xa_air_ipa_len_range_l_mod(f0, mod_data);
    let f1b = xa_air_opt_l_inline_ro_loop_fns(f1);
    let f2 = (if al_truthy(&(o2_p)) { xa_air_ipa_svnm_promote_x64(f1b) } else { f1b });
    let ro_fns = xa_air_pwf_ro_fns(f2, HashMap::new());
    let f2p = if (al_truthy(&(o2_p)) && (xa_list_len(f2) >= 8)) {
        xa_air_m4b_par_map_ord(f2, sym("lpost"), ro_fns, 16)
    } else {
        xa_air_m4b_seq_lpost_loop(f2, ro_fns, None)
    };
    let f3 = xa_air_opt_l_inline_straight_mod(f2p);
    let f4 = (if ((!al_truthy(&(o2_p))) || (!al_truthy(&(xa_air_any_o2_non_size_p(f3))))) { f3 } else { (if (xa_list_len(f3) >= 8) { {
        let f3a = xa_air_opt_r3_prop_len_ret_fns_data(
            xa_air_opt_r3_ipa_i32_pwf_fns_data(xa_air_opt_r3_inl_pwf_fns(f3), mod_data),
            mod_data
        );
        xa_air_opt_r4_post_mod_data(xa_air_m4b_par_map_ord(f3a, sym("r2post"), None, 16), mod_data)
    } } else { xa_air_opt_r2_post_mod_data(f3, mod_data) }) });
    let f5 = xa_air_m4b_wproof_pre_ipa(f4, None);
    let priv_p = xa_air_v_has_attr_p(xa_air_mod_attrs(hmod1), "privileged");
    let lfns = xa_air_l_fix_effects_opts(f5, priv_p);
    cons(xa_air_mk_mod(xa_air_mod_name(hmod1), mod_data, lfns, xa_air_mod_attrs(hmod1)), bclo_tbl)
}

