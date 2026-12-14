# [Alien pure view (python) | 217 fns, 0 structs | 22 effectful]
from __future__ import annotations
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
class AlienError(RuntimeError): pass
def raise_err(message): raise AlienError(message)
def al_truthy(x): return x is not None and x is not False  # only nil is false (0, "", [] are true)
def al_bool(x): return True if x else None  # Alien predicates return True or None (nil)
def al_num_eq(a, b): return type(a) is type(b) and type(a) in (int, float) and a == b  # =: strict numeric equality (bool != int, int != float)
def al_or(a, b): return a if al_truthy(a) else b()  # Alien `or`: first non-nil operand
def al_eq(a, b):  # eq: identity (integers by value; bool != int, int != float); returns True or None
    if a is b: return True
    if (a is None or a is False) and (b is None or b is False): return True
    return True if (type(a) is int and type(b) is int and a == b) else None
def al_equal(a, b):  # equal: structural (bool != int, int != float, NaN != NaN, type-exact dict keys); returns True or None
    if (a is None or a is False) and (b is None or b is False): return True
    if type(a) is not type(b): return None
    if type(a) is float: return True if a == b else None
    if isinstance(a, (list, tuple)): return True if len(a) == len(b) and all(al_equal(x, y) is True for x, y in zip(a, b)) else None
    if isinstance(a, dict):
        if len(a) != len(b): return None
        bm = {(type(bk), bk): (bk, bv) for bk, bv in b.items()}
        for k, v in a.items():
            hit = bm.get((type(k), k))
            if hit is None or al_equal(k, hit[0]) is not True or al_equal(v, hit[1]) is not True: return None
        return True
    if hasattr(a, "__dataclass_fields__"): return True if all(al_equal(getattr(a, f), getattr(b, f)) is True for f in a.__dataclass_fields__) else None
    return True if (a is b or a == b) else None
def al_div(a, b):  # integers: floored division; floats: IEEE 754 division; mixing int and float is an error
    if type(a) is int and type(b) is int: return a // b
    if type(a) is float and type(b) is float:
        if b == 0.0:
            if a == 0.0 or a != a: return float("nan")
            return float("-inf") if ((a < 0.0) != (str(b) == "-0.0")) else float("inf")
        return a / b
    raise TypeError("Cannot mix integer and float operands")
def al_at(v, i):  # at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
    if v is None: return None
    return v.encode("utf-8", "surrogateescape")[i] if isinstance(v, str) else v[i]
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Convert total static quote image cell count `qs-cells` into exact `xa_qs_*` prefault helper roots.
# local
def xa_air_m4b_qs_roots(qs_cells):
    if (qs_cells <= 0):
        return None
    elif (qs_cells >= 65536):
        return ["rt_w2s_qs_prefault", "rt_w2s_qs_pf_kick"]
    else:
        return ["rt_w2s_qs_pf_kick"]

# Unpack parallel fused M4b worker results into chunks while merging JIT flags, static quote cell totals, and
# deduplicated runtime refs (including exact bigint/quote initializer roots discovered per chunk).
def xa_air_m4b_unpack_fused_loop(raw_vec, idx, n, chunks_rev, jit_p, bseen, bacc, rseen, racc, qs_cells):
    if (idx >= n):
        return [xa_air_list_to_vec(reverse(chunks_rev)), jit_p, reverse(bacc), racc, qs_cells]
    else:
        it = al_at(raw_vec, idx)
        pch = nth(0, it)
        cjit = nth(1, it)
        cbclos = nth(2, it)
        crefs = nth(3, it)
        njit = (jit_p if al_truthy(jit_p) else cjit)
        cquos = nth(9, pch)
        nqs = (qs_cells if al_truthy(njit) else xa_air_m4b_qs_cells_sum(cquos, qs_cells))
        qrefs0 = (None if (al_truthy(njit) or (nth(8, pch) is None)) else ["rt_cstr_to_num"])
        qrefs = (None if al_truthy(njit) else xa_air_rt_scan_quos_roots(cquos, None, qrefs0))
        crefs1 = (crefs if (qrefs is None) else xa_rev_prepend(qrefs, crefs))
        br = (cons(bseen, bacc) if al_truthy(njit) else xa_air_m4b_dedup_refs_loop(cbclos, bseen, bacc))
        rr = (cons(rseen, racc) if al_truthy(njit) else xa_air_m4b_dedup_refs_loop(crefs1, rseen, racc))
        return xa_air_m4b_unpack_fused_loop(raw_vec, al_wrap((idx + 1)), n, cons(pch, chunks_rev), njit, head(br), tail(br), head(rr), tail(rr), nqs)

# Select the raw (unlowered) portable runtime for an air-m4b x86-64 compile: (data rforms sigs lbl-map), the full
# runtime when the program can JIT (using single-pass fast loading when templates exist), else shaken routines plus kept-name set.
def xa_air_m4b_select_rt_raw(u_refs, cmod0b, uses_jit_p, bclo_refs0, has_quos_p, bclo_tbl):
    return xa_air_m4b_select_rt_raw_indexed(u_refs, cmod0b, uses_jit_p, bclo_refs0, has_quos_p, bclo_tbl, None)

# Use dependency prefixes from the same index used by the linker, falling back to the raw graph for missing records.
# With a complete index (every shard has its link line and every reached routine a record) a non-sandbox compile
# selects, orders and filters the runtime from the tables alone (`xa-air-m4b-select-rt-tmpl`).
def xa_air_m4b_select_rt_raw_indexed(u_refs, cmod0b, uses_jit_p, bclo_refs0, has_quos_p, bclo_tbl, index):
    return xa_air_m4b_select_rt_raw_prep(u_refs, cmod0b, uses_jit_p, bclo_refs0, has_quos_p, bclo_tbl, index, None, True)

# Select the runtime using the fused wave's preparation `prep` when available.
def xa_air_m4b_select_rt_raw_prep(u_refs, cmod0b, uses_jit_p, bclo_refs0, has_quos_p, bclo_tbl, index, prep, compact_p):
    if al_truthy(uses_jit_p):
        if al_truthy(xa_air_m4b_tmpl_have_p()):
            return xa_comp_rt_full_fast()
        else:
            return xa_air_rt_full_raw_and_lbl_map()
    else:
        cli_main_p = xa_air_m4b_main_export_p(cmod0b)
        dd_p = al_or(
            xa_air_rt_in_list_p("rt_b_cli_args", u_refs),
            lambda: xa_air_rt_in_list_p("rt_clo_cli_args", bclo_refs0)
        )
        bclo_fns = xa_air_m4b_bclo_target_fns(bclo_refs0, bclo_tbl, None)
        init_q = xa_air_rt_scan_quos_roots(
            xa_cmod_xcmquos(cmod0b),
            None,
            (None if (xa_cmod_xcmbigord(cmod0b) is None) else ["rt_cstr_to_num"])
        )
        q_extra = (has_quos_p if pairp(has_quos_p) else (None if (has_quos_p is None) else [
            "rt_w2s_qs_prefault",
            "rt_w2s_qs_pf_kick",
            "rt_w2p_alloc_vec_nil",
            "rt_b_cons",
            "rt_b_map_from_pairs",
            "rt_f64_box",
            "rt_cstr_to_num"
        ]))
        u_all = xa_append_fast(bclo_fns, xa_append_fast(init_q, q_extra))
        er0 = (
            (
                lambda sb:
                    (
                        lambda s1:
                            xa_rev_prepend(u_all, s1)
                    )((sb if al_truthy(cli_main_p) else xa_rev_prepend(xa_air_m4b_generic_cli_roots(), sb)))
            )(xa_air_m4b_static_rt_roots_compact(dd_p))
            if al_truthy(compact_p)
            else xa_rev_prepend(
                q_extra,
                cons(
                    "rt_cstr_to_num",
                    cons(
                        "rt_f64_box",
                        cons("rt_w2p_alloc_vec_nil", xa_air_m4b_extra_roots_opts(cmod0b, bclo_refs0, bclo_tbl, None))
                    )
                )
            )
        )
        roots = (
            er0
            if al_truthy(cli_main_p)
            else xa_air_m4b_unbacked_jit_roots(u_refs, bclo_refs0, er0, compact_p)
        )
        daemon_p = xa_air_m4b_daemon_export_p(cmod0b)
        all_zero_p = (xa_air_m4b_exports_all_zero_p(cmod0b) if (not al_truthy(cli_main_p)) else None)
        has_repl_p = (xa_air_m4b_exports_has_repl_step_p(cmod0b) if (not al_truthy(cli_main_p)) else None)
        alts = (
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
            if al_truthy(compact_p)
            else None
        )
        par_p = al_or(xa_air_rt_refs_use_par_p(u_refs), lambda: xa_air_rt_refs_use_par_p(roots))
        link_mode = (cons(sym("compact"), alts) if al_truthy(compact_p) else True)
        fast = (
            None
            if ((index is None) or al_truthy(xa_cmod_sandbox_p(cmod0b)))
            else xa_air_m4b_select_rt_tmpl_alts(index, u_refs, roots, bclo_tbl, prep, compact_p, alts, par_p)
        )
        if (not (fast is None)):
            return fast
        else:
            r1 = xa_air_rt_shaken_raw_from_refs_opts("x86-64", u_refs, roots, link_mode, index)
            v1 = nth(4, r1)
            if (al_truthy(xa_sb_has_p("rt_b_xa_jit_sandbox_isolated", v1)) and
                (not al_truthy(xa_sb_has_p("rt_sandbox_worker_main", v1)))):
                return xa_air_rt_shaken_raw_from_refs_opts(
                    "x86-64",
                    u_refs,
                    cons("rt_sandbox_worker_main", roots),
                    link_mode,
                    index
                )
            else:
                return r1

# Template-only runtime selection for a static x86-64 compile with explicit compact alias list `alts`.
# local
def xa_air_m4b_select_rt_tmpl_alts(index, u_refs, roots, bclo_tbl, prep, compact_p, alts, par_p):
    li = xa_air_m4b_tmpl_standalone_link_info_alts(index, alts)
    if (li is None):
        return None
    else:
        rnames = head(li)
        recs = nth(2, li)
        wl0 = (
            xa_rev_prepend(xa_air_rt_compact_core_roots(), xa_rev_prepend(roots, u_refs))
            if al_truthy(compact_p)
            else xa_air_m4b_tmpl_err_roots(
                rnames,
                xa_rev_prepend(xa_air_rt_shake_core_roots(), xa_rev_prepend(roots, u_refs))
            )
        )
        seed = (
            al_at(prep, 4)
            if ((not al_truthy(compact_p)) and
                (not (prep is None)) and
                (not (al_at(prep, 4) is None)) and
                al_eq(compact_p, al_at(prep, 7)) and
                (not al_truthy(par_p)))
            else {}
        )
        v0 = xa_air_m4b_tmpl_reach(wl0, seed, recs, head(tail(li)), bclo_tbl, index)
        v1 = (
            xa_air_m4b_tmpl_reach(["rt_sandbox_worker_main"], v0, recs, head(tail(li)), bclo_tbl, index)
            if ((not (v0 is None)) and
                al_truthy(xa_sb_has_p("rt_b_xa_jit_sandbox_isolated", v0)) and
                (not al_truthy(xa_sb_has_p("rt_sandbox_worker_main", v0))))
            else v0
        )
        kept = (None if (v1 is None) else xa_air_m4b_tmpl_kept(rnames, v1, recs, None))
        if (xa_list_len(kept) < 2):
            return None
        elif (prep is None):
            return [xa_comp_rt_live_data_select(v1), kept, None, None, v1]
        else:
            live = xa_air_rt_live_data_items(al_at(prep, 1), v1, None, None)
            return [head(live), kept, None, None, v1, [tail(live)]]

# Template-only runtime selection for a static x86-64 compile using the default standalone JIT alias set.
def xa_air_m4b_select_rt_tmpl(index, u_refs, roots, bclo_tbl, prep, compact_p):
    return xa_air_m4b_select_rt_tmpl_alts(index, u_refs, roots, bclo_tbl, prep, compact_p, (xa_air_rt_standalone_jit_alts() if al_truthy(compact_p) else None), True)

# M4b Stage 2 from pre-scanned user runtime refs: shake (or keep whole for JIT hosts) and lower-compile the runtime,
# stream trampolines + compat/stubs from offset 176 (or 272 when `jit-note-p` reserves the AIR JIT ELF note), and
# collect `rt_jit_symtab` entries; returns (cmod sst bclo-refs jit-syms cli-main-p rt-kept).
def xa_air_m4b_stage2_rt_from_refs(u_refs, cmod0b, uses_jit_p, bclo_refs0, has_quos_p, jit_note_p, compact_p):
    return xa_air_m4b_stage2_rt_prep_tbl(u_refs, cmod0b, uses_jit_p, bclo_refs0, has_quos_p, jit_note_p, None, compact_p, None)

# Link the selected runtime, reusing the fused wave's prepared index, trampolines, roots and data when available.
# A JIT ELF note moves the code offset, so its link must rebuild the trampoline stream.
def xa_air_m4b_stage2_rt_prep(u_refs, cmod0b, uses_jit_p, bclo_refs0, has_quos_p, jit_note_p, prep, compact_p):
    return xa_air_m4b_stage2_rt_prep_tbl(u_refs, cmod0b, uses_jit_p, bclo_refs0, has_quos_p, jit_note_p, prep, compact_p, None)

# `xa-air-m4b-stage2-rt-prep` reusing a hoisted `bclo-tbl0` and lazily indexing only the needed template variant/pieces.
# local
def xa_air_m4b_stage2_rt_prep_tbl(u_refs, cmod0b, uses_jit_p, bclo_refs0, has_quos_p, jit_note_p, prep, compact_p, bclo_tbl0):
    bclo_tbl = (xa_air_rt_bclo_table() if (bclo_tbl0 is None) else bclo_tbl0)
    index = (
        xa_comp_tmpl_index_fast(xa_air_m4b_tmpl_texts(), xa_cmod_o2_p(cmod0b))
        if (prep is None)
        else al_at(prep, 5)
    )
    raw = xa_air_m4b_select_rt_raw_prep(u_refs, cmod0b, uses_jit_p, bclo_refs0, has_quos_p, bclo_tbl, index, prep, compact_p)
    rt_data = nth(0, raw)
    rt_rforms = nth(1, raw)
    rt_fn_lbl_map = nth(3, raw)
    rt_kept = (None if al_truthy(uses_jit_p) else nth(4, raw))
    cli_main_p = (xa_air_m4b_main_export_p(cmod0b) if (not al_truthy(uses_jit_p)) else None)
    tramp_ir = (
        xa_air_m4b_trampoline_ir_mask((xa_air_m4b_tramp_mask_from_kept(cli_main_p, rt_kept, u_refs, bclo_refs0) | (8192 if al_truthy(xa_cmod_o2_p(cmod0b)) else 0)))
        if (al_truthy(compact_p) and (not al_truthy(uses_jit_p)))
        else xa_air_m4b_trampoline_ir_opts(cli_main_p)
    )
    sst1a = xa_stream_add_ir(
        tramp_ir,
        4194304,
        xa_stream_new((xa_elf_air_jit_code_off() if al_truthy(jit_note_p) else xa_elf_code_off()), None)
    )
    sst1 = (
        xa_stream_add_ir(xa_air_m4b_jit_compat_ir(), 4194304, sst1a)
        if al_truthy(uses_jit_p)
        else (
            lambda stubs:
                (sst1a if (stubs is None) else xa_stream_add_ir(stubs, 4194304, sst1a))
        )(xa_air_m4b_nonjit_stubs_ir(rt_kept))
    )
    rpr = xa_air_par_lower_compile_rt(
        rt_rforms,
        "x86-64",
        nth(2, raw),
        (None if al_truthy(uses_jit_p) else bclo_tbl),
        rt_data,
        rt_fn_lbl_map,
        None,
        cmod0b,
        sst1,
        index
    )
    cmod0d = nth(0, rpr)
    sst2a = nth(1, rpr)
    sst2 = (
        sst2a
        if al_truthy(uses_jit_p)
        else [head(sst2a), xa_m4b_apply_zero_stub_lbls(xa_air_rt_zero_stub_alts(), nth(1, sst2a)), nth(2, sst2a)]
    )
    bclo_refs = (map_keys(bclo_tbl) if al_truthy(uses_jit_p) else (xa_air_m4b_merge_bclos(bclo_refs0, xa_air_rt_bclo_refs_from_lists(nth(2, rpr), head(nth(5, raw)))) if pairp(nth(5, raw)) else xa_air_m4b_merge_bclos(
        bclo_refs0,
        xa_air_rt_bclo_refs_from_fn_lists(nth(2, rpr), rt_data, None, bclo_tbl)
    )))
    jit_syms = (
        (
            lambda rt_data0:
                (
                    lambda def_lbls:
                        xa_air_rt_filter_defined_syms(
                            xa_air_rt_jit_syms_x64(rt_fn_lbl_map, xa_be_x64_fpx_user_table()),
                            def_lbls,
                            None
                        )
                )(xa_air_m4b_collect_data_lbls(rt_data0, xa_lbl_put("xa_bss_base", True, nth(1, sst2))))
        )(xa_air_m4b_rt_data_opts_tbl(bclo_refs, None, bclo_tbl))
        if al_truthy(uses_jit_p)
        else None
    )
    return [cmod0d, sst2, bclo_refs, jit_syms, cli_main_p, rt_kept]

# Parallel worker lowering one slice of user defs to AIR-H and running H-opt -> H2L -> L-opt for M4b Stage 1.
def xa_air_m4b_par_vhl_chunk(task):
    base_did = nth(0, task)
    chunk_defs = nth(1, task)
    fn_sigs = nth(2, task)
    top_fn = nth(3, task)
    pure_clo = nth(4, task)
    st0 = xa_air_l_mk_st(fn_sigs, {}, None, base_did)
    st0a = xa_air_l_st_set_opts(st0, pure_clo, None, None, top_fn)
    lr = xa_air_l_lower_defs_loop(chunk_defs, st0a, None)
    if al_truthy(xa_air_err_p(lr)):
        return lr
    else:
        hfuncs = head(tail(lr))
        chunk_data = tail(tail(lr))
        data_kinds = xa_air_h2l_build_data_kinds(chunk_data, {})
        lfuncs = xa_air_par_vhl_list(hfuncs, data_kinds, None, None)
        return xa_air_ok(cons(lfuncs, chunk_data))

# M4b Stage 1: prepare user module, lower & optimize user functions to AIR-L (parallel when large), and detect JIT/bclo usage.
# !caps: (!jit !io !try)
def xa_air_m4b_stage1_user(forms, caps_str, shk, pure, o2):
    return xa_air_m4b_stage1_user_mt(forms, caps_str, shk, pure, o2, None)

# `xa-air-m4b-stage1-user` for a multi-target object build (`mt-opts` from xa-mt-opts-mk; nil = stock ELF64).
# !caps: (!jit !io !try)
def xa_air_m4b_stage1_user_mt(forms, caps_str, shk, pure, o2, mt_opts):
    return xa_air_m4b_stage1_user_mt_opts(forms, caps_str, shk, pure, o2, mt_opts, None)

# Prepare lowered user AIR for multi-target callers, checking it against unprivileged rules under sandboxing or a cap grant.
# !caps: (!jit !io !try)
def xa_air_m4b_stage1_user_mt_opts(forms, caps_str, shk, pure, o2, mt_opts, preempt_p):
    return xa_air_m4b_stage1_user_mt_fpc(forms, caps_str, shk, pure, o2, mt_opts, preempt_p, None)

# `xa-air-m4b-stage1-user-mt-opts` threading an explicit `--fp-contract` override (`"fast"`, `"off"`, or `nil` for CLI fallback).
# !caps: (!jit !io !try)
def xa_air_m4b_stage1_user_mt_fpc(forms, caps_str, shk, pure, o2, mt_opts, preempt_p, fp_contract):
    cmod00 = (
        xa_xao_cmod_fp_contract_mode(
            xa_air_prep_cmod_opts(forms, caps_str, shk, None, pure, o2, None, None, True),
            fp_contract
        )
        if (mt_opts is None)
        else xa_xao_cmod_fp_contract_mode(
            xa_air_prep_cmod_core(
                forms,
                caps_str,
                shk,
                None,
                pure,
                o2,
                None,
                None,
                True,
                xa_air_cli_tc_mode(),
                None,
                None,
                mt_opts
            ),
            fp_contract
        )
    )
    cmod0 = (xa_cmod_with_acr_preempt(cmod00) if al_truthy(preempt_p) else cmod00)
    top_fn = xa_air_pick_top_fn(xa_cmod_xcmfuns(cmod0), 0)
    n_f0 = al_wrap((xa_list_len(xa_cmod_xcmfunord(cmod0)) + xa_list_len(xa_cmod_xcmtops(cmod0))))
    fn_lbl_map0 = xa_air_build_fn_lbl_map(cmod0, top_fn)
    sb = xa_cmod_sandbox_p(cmod0)
    verify_p = (sb if al_truthy(sb) else al_bool((not (xa_cmod_caps(cmod0) is None))))
    par_p = (
        al_bool((sb is None)) and
        (
            al_bool((verify_p is None)) and
            (al_bool((n_f0 >= 160)) and al_bool((xa_air_wproof_module_proposals_p(cmod0) is None)))
        )
    )
    res_pr = (
        (
            lambda sr:
                (
                    raise_err(tail(sr))
                    if al_truthy(xa_air_err_p(sr))
                    else (
                        lambda fn_sigs:
                            (
                                lambda defs:
                                    (
                                        lambda pure_clo:
                                            (
                                                lambda n_defs:
                                                    (
                                                        lambda nworkers:
                                                            (
                                                                lambda qd:
                                                                    (
                                                                        lambda rd:
                                                                            (
                                                                                lambda tasks:
                                                                                    (
                                                                                        lambda res_vec:
                                                                                            (
                                                                                                lambda mpr:
                                                                                                    (
                                                                                                        lambda lfuncs:
                                                                                                            (
                                                                                                                lambda mod_data:
                                                                                                                    (
                                                                                                                        lambda fn_lbl_map:
                                                                                                                            (
                                                                                                                                lambda cmod0b:
                                                                                                                                    (
                                                                                                                                        lambda data_map:
                                                                                                                                            (
                                                                                                                                                lambda lmod:
                                                                                                                                                    [fn_lbl_map, cmod0b, data_map, lmod]
                                                                                                                                            )(xa_air_mk_mod("module", mod_data, lfuncs, ["target-independent"]))
                                                                                                                                    )(xa_air_build_data_map_loop(mod_data, {}))
                                                                                                                            )(xa_air_preintern_data_loop(mod_data, xa_air_emit_lam_clos(lfuncs, fn_lbl_map, top_fn, cmod0)))
                                                                                                                    )(xa_air_reg_lifted_lams_loop(lfuncs, fn_lbl_map0, 0))
                                                                                                            )(tail(mpr))
                                                                                                    )(head(mpr))
                                                                                            )(xa_air_merge_lower_chunks(res_vec, 0, None, None))
                                                                                    )(pmap_vec(xa_air_m4b_par_vhl_chunk, tasks))
                                                                            )(xa_air_split_chunks_loop(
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
                                                                                ))
                                                                    )((n_defs % nworkers))
                                                            )(al_div(n_defs, nworkers))
                                                    )(8)
                                            )(xa_list_len(defs))
                                    )(xa_air_l_cmod_pure_clo_p(cmod0, True))
                            )(nth(1, tail(sr)))
                    )(nth(0, tail(sr)))
                )
        )(xa_air_l_scan_cmod(cmod0, top_fn, None))
        if al_truthy(par_p)
        else (
            lambda lr:
                (
                    lambda hmod:
                        (
                            lambda mod_data:
                                (
                                    lambda data_map:
                                        (
                                            lambda lmod:
                                                (
                                                    lambda lfuncs:
                                                        (
                                                            lambda fn_lbl_map:
                                                                (
                                                                    lambda cmod0b:
                                                                        [fn_lbl_map, cmod0b, data_map, lmod]
                                                                )(xa_air_preintern_data_loop(mod_data, xa_air_emit_lam_clos(lfuncs, fn_lbl_map, top_fn, cmod0)))
                                                        )(xa_air_reg_lifted_lams_loop(lfuncs, fn_lbl_map0, 0))
                                                )(xa_air_mod_funcs(lmod))
                                        )(xa_air_opt_compile_hmod(None, hmod))
                                )(xa_air_build_data_map_loop(mod_data, {}))
                        )(xa_air_mod_data(hmod))
                )((raise_err(tail(lr)) if al_truthy(xa_air_err_p(lr)) else tail(lr)))
        )(xa_air_l_lower_mod_cmod_opts(cmod0, top_fn, ["module", True, None]))
    )
    fn_lbl_map = nth(0, res_pr)
    cmod0b = nth(1, res_pr)
    data_map = nth(2, res_pr)
    lmod0 = nth(3, res_pr)
    bclo_refs0 = xa_air_rt_collect_bclo_refs(lmod0, cmod0b)
    uses_jit_p = xa_air_m4b_mod_uses_jit_p(lmod0, bclo_refs0)
    lmod = (
        xa_air_opt_no_sb2_mod(lmod0)
        if ((not al_truthy(uses_jit_p)) and (xa_cmod_sandbox_p(cmod0b) is None))
        else lmod0
    )
    _verify = (xa_air_m4b_verify_user(lmod) if al_truthy(verify_p) else True)
    return [top_fn, fn_lbl_map, cmod0b, data_map, lmod, uses_jit_p, bclo_refs0]

# Abort before emission if user AIR violates the module verifier's unprivileged rules.
def xa_air_m4b_verify_user(lmod):
    return xa_air_m4b_require_verified(xa_air_verify_mod_opts(lmod, None))

# Convert a verifier failure into a compiler diagnostic before any user code emission.
def xa_air_m4b_require_verified(res):
    if al_truthy(head(res)):
        return True
    else:
        raise RuntimeError(xa_air_drv_join_errs(nth(1, res), ""))

# Collect exact x86-64 initializer runtime roots required by AIR functions `lfuncs` and module data `mod-data`.
# local
def xa_air_m4b_mod_init_roots(lfuncs, mod_data):
    return xa_air_rt_scan_mod_data_roots(
        mod_data,
        True,
        (["rt_b_f64"] if al_truthy(xa_air_rt_scan_fns_immf_p(lfuncs)) else None)
    )

# Build M4b runtime `.data` shaken directly by all labels referenced by `sst` and `udata` using a pre-built `bclo-tbl`.
# local
def xa_air_m4b_rt_data_for_live_tbl(bclo_refs, jit_syms, uses_jit_p, sst, udata, bclo_tbl):
    live = (
        None
        if al_truthy(uses_jit_p)
        else xa_air_m4b_collect_udata_lbls(udata, xa_air_m4b_collect_codeacc_lbls(nth(2, sst), {}))
    )
    return xa_air_m4b_rt_data_shaken_tbl(bclo_refs, jit_syms, live, bclo_tbl)

# Build M4b runtime `.data` shaken directly by all labels referenced by `sst` and `udata` (full layout for JIT hosts).
# local
def xa_air_m4b_rt_data_for_live(bclo_refs, jit_syms, uses_jit_p, sst, udata):
    return xa_air_m4b_rt_data_for_live_tbl(bclo_refs, jit_syms, uses_jit_p, sst, udata, None)

# M4b Stage 2 (`jit-note-p` reserves the AIR JIT ELF note) reusing a hoisted `bclo-tbl`.
# local
def xa_air_m4b_stage2_rt_opts_tbl(lmod, cmod0b, uses_jit_p, bclo_refs0, jit_note_p, bclo_tbl):
    lfuncs = (None if (al_truthy(uses_jit_p) or (lmod is None)) else xa_air_mod_funcs(lmod))
    u_refs = (None if (lfuncs is None) else xa_air_rt_shake_scan_mod_fns(lfuncs, None))
    q_roots = (
        None
        if (al_truthy(uses_jit_p) or (lmod is None))
        else xa_air_m4b_mod_init_roots(lfuncs, xa_air_mod_data(lmod))
    )
    return xa_air_m4b_stage2_rt_prep_tbl(u_refs, cmod0b, uses_jit_p, bclo_refs0, q_roots, jit_note_p, None, True, bclo_tbl)

# M4b Stage 2 (`jit-note-p` reserves the AIR JIT ELF note): select full or shaken AIR runtime, emit trampolines +
# compat/stubs, compile RT functions, and collect `rt_jit_symtab`.
def xa_air_m4b_stage2_rt_opts(lmod, cmod0b, uses_jit_p, bclo_refs0, jit_note_p):
    return xa_air_m4b_stage2_rt_opts_tbl(lmod, cmod0b, uses_jit_p, bclo_refs0, jit_note_p, None)

# True iff an M4b x86-64 binary is a JIT-capable compiler host (it links the JIT runtime and exports `xa-jit-compile`),
# so it carries the `M4B_X64_JIT_V01` ELF note that `alien --jit-aln` requires.
# Get the named export's membership without rebuilding the full ordered exports list.
def xa_air_m4b_jit_note_p(uses_jit_p, cmod):
    return (
        (
            (
                (
                    lambda exports:
                        (
                            al_bool((xa_sb_get_val("xa-jit-compile", xa_cmod_xcmlocals(cmod)) is None))
                            if (exports is None)
                            else xa_str_in_list_p("xa-jit-compile", exports)
                        )
                )(xa_cmod_xcmexports(cmod))
                if al_truthy(xa_str_in_list_p("xa-jit-compile", xa_cmod_xcmfunord(cmod)))
                else None
            )
            if al_truthy(xa_sb_has_p("xa-jit-compile", xa_cmod_xcmfuns(cmod)))
            else None
        )
        if al_truthy(uses_jit_p)
        else None
    )

# M4b Stage 3: compile user AIR-L functions in parallel and append `xa_init_program`.
def xa_air_m4b_stage3_compile(lfuncs, fn_lbl_map, data_map, cmod0d, top_fn, sst2):
    f_sp = xa_air_split_top_fn(lfuncs, top_fn, xa_cmod_xcmfuns(cmod0d), None, None)
    fpr = xa_air_par_compile_fns(head(f_sp), None, fn_lbl_map, data_map, cmod0d, None, sst2)
    cmod1 = xa_cmod_upd(head(fpr), _code, None)
    sst3 = tail(fpr)
    tpr = xa_air_compile_top_irs(tail(f_sp), fn_lbl_map, data_map, cmod1, None, None)
    ipr = xa_air_m4b_compile_init_program(head(tpr), top_fn, sst3)
    modf = head(ipr)
    sstf = xa_air_stream_irs(tail(tpr), tail(ipr))
    return cons(modf, sstf)

# Compile forms into a full-featured M4b x86-64 ELF64 binary backed completely by the AIR-compiled runtime, honoring
# `--profile` (per-function fids; the sequential path also disables inlining), `--check-contracts`, and `--trace`.
# It first tries the overlapped pipeline (`xa-air-m4b-overlap-elf`). If that raises anything, the canonical sequential
# pipeline runs instead, outside the trap, so every error (and which error wins) is exactly the canonical one.
# !caps: (!jit !io !try)
def xa_compile_air_m4b_elf_full_prof(forms, caps_str, shk, prof, pure, o2, contracts, trace_fn):
    hd = xa_air_prep_cmod_head(
        forms,
        caps_str,
        shk,
        prof,
        pure,
        o2,
        contracts,
        trace_fn,
        True,
        xa_air_cli_tc_mode(),
        None,
        None,
        None
    )
    return xa_air_m4b_elf_from_prep(al_at(hd, 0), al_at(hd, 1), o2, prof)

# Verified builds materialize a whole user module and never retry with the unchecked fused pipeline.
# !caps: (!jit !io !try)
def xa_air_m4b_elf_from_prep(mod1c, mres0, o2, prof):
    mod = xa_xao_cmod_fp_contract(mod1c)
    if al_truthy(xa_cli_verify_ir_p()):
        return xa_air_m4b_verified_cmod_elf(xa_air_prep_cmod_canon_tail(mod, mres0, o2), prof)
    else:
        r = xa_try((lambda : xa_air_m4b_overlap_elf(mod, mres0, o2, prof)))
        if al_equal(al_at(r, 0), sym("ok")):
            return al_at(r, 1)
        else:
            return xa_compile_air_m4b_cmod_elf(xa_air_prep_cmod_canon_tail(mod, mres0, o2), prof)

# Checked twin of `xa-compile-air-m4b-cmod-elf-chk`: the same `-O2` or `-O1` plan and optimization decisions, then one
# sequential finish that verifies the optimized user AIR and every function's backend IR before emission.
# !caps: (!jit !try)
def xa_air_m4b_verified_cmod_elf(cmod, prof):
    top_fn = xa_air_pick_top_fn(xa_cmod_xcmfuns(cmod), 0)
    o2 = xa_cmod_o2_p(cmod)
    no_inl = xa_air_m4b_no_inline_p(cmod, prof)
    can_opt = (al_bool((not al_truthy(xa_cmod_sandbox_p(cmod)))) and al_bool((no_inl is None)))
    inline_p = (can_opt if al_truthy(o2) else None)
    o1_opt_p = (
        (
            (
                al_bool((al_wrap((xa_list_len(xa_cmod_xcmfunord(cmod)) + xa_list_len(xa_cmod_xcmtops(cmod)))) <= 4096)) and
                al_bool((not al_truthy(xa_air_m4b_pre_jit_p(cmod))))
            )
            if al_truthy(can_opt)
            else None
        )
        if (not al_truthy(o2))
        else None
    )
    plan = (xa_air_m4b_inline_plan(cmod) if al_truthy(inline_p) else (xa_air_m4b_o1_inline_plan(cmod) if al_truthy(o1_opt_p) else {}))
    if (al_truthy(inline_p) and (al_len(plan) > 0)):
        pk = xa_air_m4b_o2_inline_pick(cmod, plan, top_fn)
        return xa_air_m4b_finish_hmod_ir(nth(0, pk), top_fn, None, None, True, xa_air_mk_mod("module", nth(2, pk), nth(1, pk), ["target-independent"]), True)
    elif (al_truthy(o1_opt_p) and ((al_len(plan) > 0) or al_truthy(xa_air_m4b_o1_has_rmv_p(cmod)))):
        pk = xa_air_m4b_o1_opt_pick(cmod, plan, top_fn)
        return xa_air_m4b_finish_hmod_ir(nth(0, pk), top_fn, None, None, True, xa_air_mk_mod("module", nth(2, pk), nth(1, pk), ["target-independent"]), True)
    else:
        lr = xa_air_l_lower_mod_cmod_opts(cmod, top_fn, ["module", True, None])
        hmod = (raise_err(tail(lr)) if al_truthy(xa_air_err_p(lr)) else tail(lr))
        return xa_air_m4b_finish_hmod_ir(cmod, top_fn, prof, inline_p, no_inl, hmod, True)

# Overlapped back half of `xa-compile-air-m4b-elf-full-prof`: the pure validating type check (the `-O2` declared-type
# precheck when it applies, else the final pass's generic checker) is deferred into the parallel codegen wave as one
# more task. Every path runs a pending check before returning, and deferring changes no module, so a returned ELF is
# byte-identical to the canonical one; on any raise the caller falls back to the canonical pipeline.
# !caps: (!jit !try)
def xa_air_m4b_overlap_elf(mod1c, mres0, o2, prof):
    chk0 = (
        [sym("o2pre"), mod1c, mres0]
        if (al_truthy(o2) and al_truthy(xa_o2_precheck_applies_p(mod1c)))
        else None
    )
    tl = xa_air_prep_cmod_tail(mod1c, mres0, o2, al_bool((not (chk0 is None))), al_bool((chk0 is None)))
    chk = (tail(tl) if (chk0 is None) else chk0)
    return xa_compile_air_m4b_cmod_elf_chk(head(tl), prof, chk)

# Test whether a lowercased symbol name is one of the four JIT/sandbox builtins requiring the full runtime.
def xa_air_m4b_jit_bi_name_p(nm):
    return (
        al_equal(nm, "xa-jit-call") or
        (
            al_equal(nm, "xa-jit-sandbox") or
            (al_equal(nm, "xa-jit-sandbox-stats") or al_equal(nm, "xa-jit-sandbox-isolated"))
        )
    )

# Check whether any symbol inside an S-expression binder/pattern tree matches a JIT builtin name.
def xa_air_m4b_sexp_has_jit_bi_p(stk):
    if (stk is None):
        return None
    else:
        x = head(stk)
        rem = tail(stk)
        if symbolp(x):
            if al_truthy(xa_air_m4b_jit_bi_name_p(str(x))):
                return True
            else:
                return xa_air_m4b_sexp_has_jit_bi_p(rem)
        elif pairp(x):
            return xa_air_m4b_sexp_has_jit_bi_p(cons(head(x), cons(tail(x), rem)))
        else:
            return xa_air_m4b_sexp_has_jit_bi_p(rem)

# Push each element of a proper or dotted expression list onto the scan worklist `stk`.
def xa_air_m4b_push_elems(xs, stk):
    if pairp(xs):
        return xa_air_m4b_push_elems(tail(xs), cons(head(xs), stk))
    else:
        return stk

# Check whether any binder LHS in a `let`/`let*`/`par-let` binding list shadows a JIT builtin name, pushing RHS expressions onto `stk`.
def xa_air_m4b_scan_let_bnds(bnds, stk):
    if (pairp(bnds) is None):
        return cons(None, stk)
    elif pairp(head(bnds)):
        b = head(bnds)
        if al_truthy(xa_air_m4b_sexp_has_jit_bi_p([head(b)])):
            return cons(True, None)
        else:
            return xa_air_m4b_scan_let_bnds(tail(bnds), xa_air_m4b_push_elems(tail(b), stk))
    else:
        return xa_air_m4b_scan_let_bnds(tail(bnds), stk)

# Check whether any `match` arm pattern shadows a JIT builtin name, pushing arm body expressions onto `stk`.
def xa_air_m4b_scan_match_arms(arms, stk):
    if (pairp(arms) is None):
        return cons(None, stk)
    elif pairp(head(arms)):
        arm = head(arms)
        if al_truthy(xa_air_m4b_sexp_has_jit_bi_p([head(arm)])):
            return cons(True, None)
        else:
            return xa_air_m4b_scan_match_arms(tail(arms), xa_air_m4b_push_elems(tail(arm), stk))
    else:
        return xa_air_m4b_scan_match_arms(tail(arms), stk)

# Push test and body expressions of every `cond` clause onto `stk` without treating clauses as call forms.
def xa_air_m4b_push_cond_cls(cls, stk):
    if (pairp(cls) is None):
        return stk
    elif pairp(head(cls)):
        return xa_air_m4b_push_cond_cls(tail(cls), xa_air_m4b_push_elems(head(cls), stk))
    else:
        return xa_air_m4b_push_cond_cls(tail(cls), stk)

# Push body expressions of every `case` clause onto `stk`, skipping quoted datum key heads.
def xa_air_m4b_push_case_cls(cls, stk):
    if (pairp(cls) is None):
        return stk
    elif pairp(head(cls)):
        return xa_air_m4b_push_case_cls(tail(cls), xa_air_m4b_push_elems(tail(head(cls)), stk))
    else:
        return xa_air_m4b_push_case_cls(tail(cls), stk)

# Scan an unquoted expression worklist for unshadowed `(xa-jit-call ...)` / `(xa-jit-sandbox* ...)` calls.
def xa_air_m4b_expr_jit_scan(stk, found):
    if (stk is None):
        return found
    else:
        x = head(stk)
        rem = tail(stk)
        if (not pairp(x)):
            return xa_air_m4b_expr_jit_scan(rem, found)
        else:
            hd = head(x)
            tl = tail(x)
            if (not symbolp(hd)):
                return xa_air_m4b_expr_jit_scan(cons(hd, xa_air_m4b_push_elems(tl, rem)), found)
            elif al_eq(hd, sym("quote")):
                return xa_air_m4b_expr_jit_scan(rem, found)
            elif ((al_eq(hd, sym("let")) or al_eq(hd, sym("let*")) or al_eq(hd, sym("par-let"))) and pairp(tl)):
                br = xa_air_m4b_scan_let_bnds(head(tl), xa_air_m4b_push_elems(tail(tl), rem))
                if al_truthy(head(br)):
                    return None
                else:
                    return xa_air_m4b_expr_jit_scan(tail(br), found)
            elif ((al_eq(hd, sym("lambda")) or al_eq(hd, sym("mv-let")) or al_eq(hd, sym("bind"))) and pairp(tl)):
                if al_truthy(xa_air_m4b_sexp_has_jit_bi_p([head(tl)])):
                    return None
                else:
                    return xa_air_m4b_expr_jit_scan(xa_air_m4b_push_elems(tail(tl), rem), found)
            elif (al_eq(hd, sym("match")) and pairp(tl)):
                mr = xa_air_m4b_scan_match_arms(tail(tl), cons(head(tl), rem))
                if al_truthy(head(mr)):
                    return None
                else:
                    return xa_air_m4b_expr_jit_scan(tail(mr), found)
            elif al_eq(hd, sym("cond")):
                return xa_air_m4b_expr_jit_scan(xa_air_m4b_push_cond_cls(tl, rem), found)
            elif (al_eq(hd, sym("case")) and pairp(tl)):
                return xa_air_m4b_expr_jit_scan(xa_air_m4b_push_case_cls(tail(tl), cons(head(tl), rem)), found)
            else:
                hn = str(hd)
                if al_equal(hn, "__xa_vec_lit"):
                    return xa_air_m4b_expr_jit_scan(rem, found)
                elif ((not al_equal(hn, "xa-jit-call")) and al_truthy(xa_air_m4b_jit_bi_name_p(hn))):
                    return xa_air_m4b_expr_jit_scan(xa_air_m4b_push_elems(tl, rem), True)
                else:
                    return xa_air_m4b_expr_jit_scan(xa_air_m4b_push_elems(tl, rem), found)

# Scan reachable module functions for any unshadowed call to a JIT builtin so full RT linking can overlap user codegen.
def xa_air_m4b_defuns_jit_call_p(names, funs):
    if (names is None):
        return None
    else:
        frec = tail(xa_sb_get(head(names), funs))
        pnames = xa_param_names_list(nth(2, frec), None)
        if ((not al_truthy(xa_air_m4b_sexp_has_jit_bi_p(pnames))) and
            al_truthy(xa_air_m4b_expr_jit_scan(nth(3, frec), None))):
            return True
        else:
            return xa_air_m4b_defuns_jit_call_p(tail(names), funs)

# Conservative zero-false-positive pre-JIT check on `cmod0`: true if a JIT host entrypoint is defined or an unshadowed JIT builtin call exists.
def xa_air_m4b_pre_jit_p(cmod0):
    funs0 = xa_cmod_xcmfuns(cmod0)
    if ((not (xa_sb_get("xa-jit-compile", funs0) is None)) or
        (not (xa_sb_get("xa-jit-compile-sandbox", funs0) is None)) or
        (not (xa_sb_get("xa_jit_compile", funs0) is None)) or
        (not (xa_sb_get("xa_jit_compile_sandbox", funs0) is None))):
        return True
    elif ((not (xa_sb_get("xa-jit-call", funs0) is None)) or
        (not (xa_sb_get("xa-jit-sandbox", funs0) is None)) or
        (not (xa_sb_get("xa-jit-sandbox-stats", funs0) is None)) or
        (not (xa_sb_get("xa-jit-sandbox-isolated", funs0) is None))):
        return None
    elif al_truthy(xa_air_m4b_expr_jit_scan(xa_cmod_xcmtops(cmod0), None)):
        return True
    else:
        return xa_air_m4b_defuns_jit_call_p(xa_cmod_xcmfunord(cmod0), funs0)

# Check whether an AIR operand list contains an `imm-sym` (including nested `blk-ref`/`sw-arm` args) referencing any
# JIT/sandbox runtime routine, closure, or AIR-H sandbox builtin name.
def xa_air_m4b_ops_jit_p(ops):
    if (ops is None):
        return None
    else:
        o = head(ops)
        tg = (head(o) if pairp(o) else None)
        if (al_eq(tg, sym("imm-sym")) and
            al_truthy((
                lambda s:
                    al_or(
                        xa_air_m4b_full_runtime_ref_p(s),
                        lambda: (
                            al_equal(s, "xa-jit-sandbox") or
                            (al_equal(s, "xa-jit-sandbox-stats") or al_equal(s, "xa-jit-sandbox-isolated"))
                        )
                    )
            )(str(nth(1, o))))):
            return True
        elif al_eq(tg, sym("blk-ref")):
            return xa_air_m4b_ops_jit_p(xa_append_fast(nth(2, o), tail(ops)))
        elif al_eq(tg, sym("sw-arm")):
            return xa_air_m4b_ops_jit_p(cons(nth(2, o), tail(ops)))
        else:
            return xa_air_m4b_ops_jit_p(tail(ops))

# Check whether any instruction in a block instruction vector references a JIT runtime symbol.
def xa_air_m4b_insts_jit_p(insts, i, n):
    if (i >= n):
        return None
    elif al_truthy(xa_air_m4b_ops_jit_p(xa_air_inst_args(al_at(insts, i)))):
        return True
    else:
        return xa_air_m4b_insts_jit_p(insts, al_wrap((i + 1)), n)

# Check whether any block of a lowered AIR function references a JIT runtime symbol.
def xa_air_m4b_blks_jit_p(blks, i, n):
    if (i >= n):
        return None
    else:
        b = al_at(blks, i)
        ins = xa_air_blk_insts(b)
        if (al_truthy(xa_air_m4b_insts_jit_p(ins, 0, al_len(ins))) or
            al_truthy(xa_air_m4b_ops_jit_p(xa_air_term_args(xa_air_blk_term(b))))):
            return True
        else:
            return xa_air_m4b_blks_jit_p(blks, al_wrap((i + 1)), n)

# Exact JIT-requirement check over already-lowered AIR-H functions (exits on first JIT reference).
def xa_air_m4b_hfuncs_jit_p(fns):
    if (fns is None):
        return None
    else:
        fn = head(fns)
        blks = xa_air_fn_blocks(fn)
        if (al_truthy(xa_air_rt_jit_fn_name_p(xa_air_fn_name(fn))) or
            al_truthy(xa_air_m4b_blks_jit_p(blks, 0, al_len(blks)))):
            return True
        else:
            return xa_air_m4b_hfuncs_jit_p(tail(fns))

# Parallel fused worker compiling a slice of already-lowered AIR-H functions (H-opt -> H2L -> L-opt -> BE -> stream).
# Supports `hoist-bclo = 'raw` (avoids cloning the 521-entry bclo HAMT across workers) and optional 7th `wopts` flag
# `want-meta` returning `(nm fn-params b0-params)` for post-wave `hrel` validation.
def xa_air_m4b_par_fused_hfunc_chunk(task):
    base_id = nth(0, task)
    chunk_hfuncs = nth(1, task)
    cmodw = nth(2, task)
    data_kinds = nth(3, task)
    flm_in = nth(4, task)
    fn_lbl_map = (
        flm_in
        if ((not (flm_in is None)) and (sym("xa-fpx-preconditions") in flm_in))
        else xa_be_x64_fpx_label_map(flm_in)
    )
    data_map = nth(5, task)
    top_fn = nth(6, task)
    wopts = nth(7, task)
    init_jit_p = nth(0, wopts)
    prof = nth(1, wopts)
    wt2 = tail(tail(wopts))
    hoist_bclo = (head(wt2) if pairp(wt2) else None)
    hoist_tgt = (head(tail(wt2)) if (pairp(wt2) and pairp(tail(wt2))) else None)
    kd_ctx = (
        head(tail(tail(wt2)))
        if (pairp(wt2) and pairp(tail(wt2)) and pairp(tail(tail(wt2))))
        else None
    )
    wt5 = (
        tail(tail(tail(wt2)))
        if (pairp(wt2) and pairp(tail(wt2)) and pairp(tail(tail(wt2))))
        else None
    )
    ptw_facts = (head(wt5) if pairp(wt5) else None)
    want_meta = ((head(tail(wt5)) if pairp(tail(wt5)) else None) if pairp(wt5) else None)
    m0 = xa_cmod_upd(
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
    )
    bclo_tbl = ({} if al_truthy(init_jit_p) else (hoist_bclo if (not (hoist_bclo is None)) else xa_air_rt_bclo_table()))
    target = (xa_air_ra_target_x64() if (hoist_tgt is None) else hoist_tgt)
    pctx = (None if (prof is None) else cons(xa_cmod_xcmfuns(m0), top_fn))
    res = xa_air_m4b_par_fused_chunk_loop_meta(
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
        {},
        None,
        {},
        None,
        pctx,
        kd_ctx,
        ptw_facts,
        want_meta
    )
    mf = nth(0, res)
    csst = nth(1, res)
    sdefs = nth(2, res)
    jit0 = nth(3, res)
    bseen0 = nth(4, res)
    bacc0 = nth(5, res)
    rt_refs = nth(6, res)
    hmeta = nth(7, res)
    mfd = xa_cmod_xcmdata(mf)
    mfq = xa_cmod_xcmquos(mf)
    b2 = (
        cons(bseen0, bacc0)
        if (al_truthy(jit0) or (mfd is None))
        else xa_air_m4b_scan_sexp_bclos(mfd, bclo_tbl, bseen0, bacc0)
    )
    b3 = (
        b2
        if (al_truthy(jit0) or (mfq is None))
        else xa_air_m4b_scan_sexp_bclos(mfq, bclo_tbl, head(b2), tail(b2))
    )
    bclos = (None if al_truthy(jit0) else reverse(tail(b3)))
    jit_f = (jit0 if al_truthy(jit0) else xa_air_m4b_any_full_runtime_ref_p(bclos))
    cpos0 = head(csst)
    cpad = (xa_align32_pad(cpos0) if al_truthy(xa_cmod_o2_p(mf)) else 0)
    cpos = al_wrap((cpos0 + cpad))
    cacc = xa_push_nops(cpad, nth(2, csst))
    packed = xa_par_pack_cacc(cacc, 0, None, None)
    pchunk = [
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
    ]
    if al_truthy(want_meta):
        return [pchunk, jit_f, bclos, (None if al_truthy(jit_f) else rt_refs), hmeta]
    else:
        return [pchunk, jit_f, bclos, (None if al_truthy(jit_f) else rt_refs)]

# Single-worker full-JIT RT compiler running inside the unified `pmap-vec` wave: loads raw RT forms, pre-interns
# RT data, parses the template table, links all routines (with live fallback), packs bytes, and builds JIT sym candidates.
def xa_comp_rt_par_full_worker(task):
    base_id = nth(0, task)
    mod1b = nth(1, task)
    rt_fast = xa_comp_rt_full_fast()
    rt_data = nth(0, rt_fast)
    rt_rforms = nth(1, rt_fast)
    rt_fn_lbl_map = nth(3, rt_fast)
    m0a = xa_cmod_upd(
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
    )
    m0 = xa_air_preintern_data_loop(rt_data, m0a)
    tmpl = xa_comp_tmpl_index(xa_air_m4b_tmpl_texts())
    starts = xa_comp_rt_tmpl_starts(rt_rforms, tmpl, m0, None)
    res = (
        xa_comp_rt_tmpl_chunk_loop(starts, xa_cmod_xcmid(m0), m0, 0, None, None, None, None, tmpl)
        if (not (starts is None))
        else (
            lambda full_forms:
                (
                    lambda sigs:
                        (
                            lambda full_lbl_map:
                                (
                                    lambda rt_dm:
                                        (
                                            lambda target:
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
                                        )(xa_air_ra_target_x64())
                                )(xa_be_x64_build_data_map_loop(rt_data, {}))
                        )(xa_air_rt_add_tramp_lbls(xa_air_rt_hdr_lbl_loop(full_forms, {})))
                )(xa_air_rt_scan_mod_sigs(full_forms, xa_air_rt_default_sigs()))
        )(xa_air_rt_full_merged_forms())
    )
    mf = nth(0, res)
    csst = nth(1, res)
    cpos0 = head(csst)
    cpad = xa_align32_pad(cpos0)
    cpos = al_wrap((cpos0 + cpad))
    cacc = xa_push_nops(cpad, nth(2, csst))
    packed = xa_par_pack_cacc(cacc, 0, None, None)
    return [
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

# Unified single-wave worker dispatching user def chunks, user AIR-H chunks, the full RT worker, and a deferred
# frontend type check (`tychk`, see `xa-air-run-deferred-chk`) in one `pmap-vec`.
def xa_air_m4b_unified_worker(task):
    tag = head(task)
    if al_eq(tag, sym("tychk")):
        return xa_air_run_deferred_chk(tail(task))
    elif al_eq(tag, sym("rt-full")):
        return xa_comp_rt_par_full_worker(tail(task))
    elif al_eq(tag, sym("rt")):
        return xa_comp_rt_par_tmpl_chunk(tail(task))
    elif al_eq(tag, sym("hfn")):
        return head(xa_air_m4b_par_fused_hfunc_chunk(tail(task)))
    else:
        return head(xa_air_m4b_par_fused_chunk(tail(task)))

# Pack LPT def chunks into a list of `xa-air-m4b-par-fused-chunk` tasks (tagged with `tag` when non-nil).
def xa_air_m4b_mk_def_tasks(chunks, k, id0, cmodw, fn_sigs, fn_lbl_map0, top_fn, wopts, tag, acc):
    if (chunks is None):
        return reverse(acc)
    else:
        raw = [
            k,
            (id0 + ((k + 1) * 10000000)),
            ((k + 1) * 1000000),
            head(chunks),
            cmodw,
            fn_sigs,
            fn_lbl_map0,
            top_fn,
            wopts
        ]
        item = (raw if (tag is None) else cons(tag, raw))
        return xa_air_m4b_mk_def_tasks(tail(chunks), al_wrap((k + 1)), id0, cmodw, fn_sigs, fn_lbl_map0, top_fn, wopts, tag, cons(item, acc))

# Pack LPT AIR-H function chunks into a list of `xa-air-m4b-par-fused-hfunc-chunk` tasks (tagged with `tag` when non-nil).
def xa_air_m4b_mk_hfn_tasks(chunks, k, id0, cmodw, data_kinds, fn_lbl_map, data_map, top_fn, wopts, tag, acc):
    if (chunks is None):
        return reverse(acc)
    else:
        raw = [(id0 + ((k + 1) * 10000000)), head(chunks), cmodw, data_kinds, fn_lbl_map, data_map, top_fn, wopts]
        item = (raw if (tag is None) else cons(tag, raw))
        return xa_air_m4b_mk_hfn_tasks(tail(chunks), al_wrap((k + 1)), id0, cmodw, data_kinds, fn_lbl_map, data_map, top_fn, wopts, tag, cons(item, acc))

# `pmap-vec` worker for a non-JIT fused wave: dispatches deferred type check (`tychk`), runtime prep (`rtprep`),
# `bclo-tbl` construction (`bclotbl`), `ipa-hrel`/`kd-seeds`, order-preserving small-module buckets, and fused chunks.
def xa_air_m4b_chk_wave_worker(task):
    tag = head(task)
    if al_eq(tag, sym("tychk")):
        return xa_air_run_deferred_chk(tail(task))
    elif al_eq(tag, sym("rtprep")):
        return xa_air_m4b_rt_prep(tail(task))
    elif al_eq(tag, sym("bclotbl")):
        return xa_air_rt_bclo_table()
    elif al_eq(tag, sym("hrel")):
        return xa_air_ipa_hrel_mod(head(tail(task)), tail(tail(task)))
    elif al_eq(tag, sym("kdseeds")):
        return xa_air_opt_kd_collect_seeds(head(tail(task)), tail(tail(task)))
    elif al_eq(tag, sym("kdscan")):
        return xa_air_m4b_kd_scan_only(head(tail(task)), tail(tail(task)))
    elif al_eq(tag, sym("h2l")):
        return xa_air_m4b_par_h2l_bucket(tail(task))
    elif al_eq(tag, sym("hl1")):
        return xa_air_m4b_par_hl1_bucket(tail(task))
    elif al_eq(tag, sym("lpre")):
        return xa_air_m4b_par_lpre_bucket(tail(task))
    elif al_eq(tag, sym("lpost")):
        return xa_air_m4b_par_lpost_bucket(tail(task))
    elif al_eq(tag, sym("r2post")):
        return xa_air_m4b_par_r2post_bucket(tail(task))
    elif al_eq(tag, sym("hfn")):
        return xa_air_m4b_par_fused_hfunc_chunk(tail(task))
    else:
        return xa_air_m4b_par_fused_chunk(tail(task))

# Runtime work a shaken static M4b compile needs from no user runtime reference, run as one more task of the fused user
# wave (a worker that finished its chunks takes it while the slowest chunk finishes) instead of on the critical path
# after the wave: the trampoline stream at the static code offset, the parsed non-PAL portable data records with their
# builtin closures, the builtin closures of a module's data and quotes and of AIR data, the template index and the
# template reachability closure of the roots every static ELF keeps (nil without complete templates). Transferring
# them back costs the main thread far less than building them. `task` is (cmodp-or-nil ir-data-or-nil cli-main-p o2-p).
# Returns #(trampoline-sst data-items cmod-bclos data-bclos visited index cli-main-p compact-p).
def xa_air_m4b_rt_prep(task):
    return xa_air_m4b_rt_prep_index(task, xa_comp_tmpl_index(xa_air_m4b_tmpl_texts()))

# `xa-air-m4b-rt-prep` over a given template index (the template generator checks freshly built tables with it).
def xa_air_m4b_rt_prep_index(task, index):
    cmodp = nth(0, task)
    md = nth(1, task)
    cli_main_p = nth(2, task)
    bclo_tbl = xa_air_rt_bclo_table()
    pal = xa_air_rt_pal_data()
    compact_p = True
    prep_alts = cons(cons("rt_sb_unlock_locks", "rt_sb_unlock_locks_nopar"), xa_air_rt_standalone_jit_alts())
    li = xa_air_m4b_tmpl_standalone_link_info_alts(index, prep_alts)
    return [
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
        (None if (cmodp is None) else xa_air_rt_collect_bclo_refs(None, cmodp)),
        (None if (md is None) else reverse(tail(xa_air_rt_scan_sexp_bclos(md, bclo_tbl, {}, None)))),
        (
            None
            if (li is None)
            else xa_air_m4b_tmpl_reach(
                xa_air_m4b_tmpl_err_roots(
                    head(li),
                    xa_rev_prepend(xa_air_rt_shake_core_roots(), xa_air_m4b_static_rt_roots())
                ),
                {},
                nth(2, li),
                head(tail(li)),
                bclo_tbl,
                index
            )
        ),
        index,
        cli_main_p,
        compact_p
    ]

# The PAL-only data labels a static x86-64 ELF drops unconditionally (keeping `rt_d_ffi_*` gated by `rt_ffi_trap_msg`).
def xa_air_m4b_static_pal_labels(pal):
    if al_truthy(xa_air_rt_static_target_p("x86-64")):
        return xa_air_rt_pal_nonffi_label_set(pal, {})
    else:
        return {}

# Collect `v[i..k)` into a fresh vector, walking `k` down (used to drop the deferred-check slot from wave results).
def xa_air_vec_from_loop(v, i, k, acc):
    if (k <= i):
        return xa_air_list_to_vec(acc)
    else:
        return xa_air_vec_from_loop(v, i, al_wrap((k - 1)), cons(al_at(v, al_wrap((k - 1))), acc))

# Scan a `cmod`'s data and quote lists for builtin-closure references using a pre-built `bclo-tbl`.
# local
def xa_air_m4b_cmod_bclos_tbl(cmod, bclo_tbl):
    d = xa_cmod_xcmdata(cmod)
    q = xa_cmod_xcmquos(cmod)
    if ((d is None) and (q is None)):
        return None
    else:
        r0 = (cons({}, None) if (d is None) else xa_air_rt_scan_sexp_bclos(d, bclo_tbl, {}, None))
        r1 = (r0 if (q is None) else xa_air_rt_scan_sexp_bclos(q, bclo_tbl, head(r0), tail(r0)))
        return reverse(tail(r1))

# Results of a fused wave `tasks` (`hfn` or `def` chunk tasks) plus optional runtime preparation task `prep`
# and deferred type check `chk`. Places `tychk` (and `rtprep` when present) at the head of the task vector so
# long validation runs overlap from t=0 instead of forming a wave-end straggler. Returns (chunk-results . preparation).
def xa_air_m4b_pmap_fused(tasks, tag, chk, prep):
    n = al_len(tasks)
    if ((prep is None) and (chk is None)):
        return cons(
            pmap_vec(
                (xa_air_m4b_par_fused_hfunc_chunk if al_eq(tag, sym("hfn")) else xa_air_m4b_par_fused_chunk),
                tasks
            ),
            None
        )
    elif (prep is None):
        tlist = cons(cons(sym("tychk"), chk), xa_air_m4b_tag_tasks_loop(tasks, tag, al_wrap((n - 1)), None))
        rv = pmap_vec(xa_air_m4b_chk_wave_worker, xa_air_list_to_vec(tlist))
        return cons(xa_air_vec_from_loop(rv, 1, al_wrap((n + 1)), None), None)
    elif (chk is None):
        tlist = cons(cons(sym("rtprep"), prep), xa_air_m4b_tag_tasks_loop(tasks, tag, al_wrap((n - 1)), None))
        rv = pmap_vec(xa_air_m4b_chk_wave_worker, xa_air_list_to_vec(tlist))
        return cons(xa_air_vec_from_loop(rv, 1, al_wrap((n + 1)), None), al_at(rv, 0))
    else:
        tlist = cons(
            cons(sym("tychk"), chk),
            cons(cons(sym("rtprep"), prep), xa_air_m4b_tag_tasks_loop(tasks, tag, al_wrap((n - 1)), None))
        )
        rv = pmap_vec(xa_air_m4b_chk_wave_worker, xa_air_list_to_vec(tlist))
        return cons(xa_air_vec_from_loop(rv, 2, al_wrap((n + 2)), None), al_at(rv, 1))

# Tag every task of `tasks[0..i]` with `tag`, preserving order.
def xa_air_m4b_tag_tasks_loop(tasks, tag, i, acc):
    if (i < 0):
        return acc
    else:
        return xa_air_m4b_tag_tasks_loop(tasks, tag, al_wrap((i - 1)), cons(cons(tag, al_at(tasks, i)), acc))

# Execute User chunks, optional Top chunk, and the single full RT worker in ONE `pmap-vec` wave for full-JIT builds,
# hiding all RT loading, template indexing, and linking completely behind user codegen, then emit the deterministic ELF64.
# A pending deferred type check `chk` runs at task index 0 so it never becomes a tail straggler after user chunks.
def xa_air_m4b_finish_unified_jit(cmodp, top_fn, user_tasks, top_task, k_user, id_base, chk):
    has_top = al_bool((not (top_task is None)))
    rt_off = (al_wrap((k_user + 1)) if al_truthy(has_top) else k_user)
    cmodw_rt = xa_air_strip_cmod_worker(cmodp, xa_cmod_xcmprof(cmodp))
    id_rt = (id_base + ((rt_off + 3) * 10000000))
    rt_task = cons(sym("rt-full"), [id_rt, cmodw_rt])
    tail_tasks = ([top_task, rt_task] if al_truthy(has_top) else [rt_task])
    all_list = xa_append_fast(user_tasks, tail_tasks)
    res_vec = (
        pmap_vec(xa_air_m4b_unified_worker, xa_air_list_to_vec(all_list))
        if (chk is None)
        else (
            lambda rv:
                xa_air_vec_from_loop(rv, 1, al_len(rv), None)
        )(pmap_vec(xa_air_m4b_unified_worker, xa_air_list_to_vec(cons(cons(sym("tychk"), chk), all_list))))
    )
    jit_note_p = xa_air_m4b_jit_note_p(True, cmodp)
    sst0 = xa_stream_new((xa_elf_air_jit_code_off() if al_truthy(jit_note_p) else xa_elf_code_off()), None)
    sst1a = xa_stream_add_ir(xa_air_m4b_trampoline_ir(), 4194304, sst0)
    sst1 = xa_stream_add_ir(xa_air_m4b_jit_compat_ir(), 4194304, sst1a)
    rpos0 = head(sst1)
    rpad0 = xa_align32_pad(rpos0)
    rpr = xa_par_merge_chunks_range(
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
        True
    )
    cmod0d = head(rpr)
    sst2 = tail(rpr)
    rt_jit_cands = nth(11, al_at(res_vec, rt_off))
    bclo_refs = map_keys(xa_air_rt_bclo_table())
    rt_data0 = xa_air_m4b_rt_data_opts(bclo_refs, None)
    def_lbls = xa_air_m4b_collect_data_lbls(rt_data0, xa_lbl_put("xa_bss_base", True, nth(1, sst2)))
    jit_syms = xa_air_rt_filter_defined_syms(rt_jit_cands, def_lbls, None)
    upos0 = head(sst2)
    upad0 = xa_align32_pad(upos0)
    fpr = xa_par_merge_chunks_range(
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
        True
    )
    top_cres = (al_at(res_vec, k_user) if al_truthy(has_top) else None)
    cmod1a = xa_cmod_upd(head(fpr), _code, None)
    cmod1b = (cmod1a if (top_cres is None) else xa_air_merge_chunk_cmod(top_cres, cmod1a))
    cmod1 = xa_cmod_upd(cmod1b, _id, (id_base + ((rt_off + 5) * 10000000)))
    sst3 = tail(fpr)
    iq = xa_air_m4b_compile_init_program_qs(cmod1, top_fn, sst3)
    ipr = head(iq)
    modf = head(ipr)
    sstf0 = tail(ipr)
    sstf = (sstf0 if (top_cres is None) else xa_air_append_chunk_code(top_cres, 4194304, sstf0))
    rtdata = xa_air_m4b_rt_data_opts(bclo_refs, jit_syms)
    udata = xa_air_m4b_user_data_qs(modf, tail(iq))
    return xa_dwarf_finish_elf(
        modf,
        sstf,
        rtdata,
        udata,
        (("M4B_X64_" + "JIT_V01") if al_truthy(jit_note_p) else None)
    )

# Compile already-lowered AIR-H functions in a parallel fused pipeline (LPT chunks + single-wave RT overlap when JIT),
# overlapping `bclo-tbl`, deferred `chk`, and (at `-O2`) `ipa-hrel` behind user codegen with exact hit recompilation.
def xa_air_m4b_finish_hmod_par(cmod0, top_fn, prof, hfuncs, mod_data, chk):
    fn_lbl_map0 = xa_air_build_fn_lbl_map(cmod0, top_fn)
    dk0 = xa_air_h2l_build_data_kinds(mod_data, {})
    hfuncs0 = (
        xa_air_w13b_promote_mod(hfuncs, dk0)
        if (al_truthy(xa_air_m4b_rmv_any_p(hfuncs)) and (not al_truthy(xa_air_m4b_any_raw_mv_p(hfuncs))))
        else hfuncs
    )
    wcr = xa_air_wproof_certify_fns_opt(hfuncs0, dk0)
    data_kinds = tail(wcr)
    o2_p = xa_cmod_o2_p(cmod0)
    hjit = xa_air_m4b_hfuncs_jit_p(hfuncs0)
    cmod_d_sc = (
        cons({}, None)
        if al_truthy(hjit)
        else xa_air_m4b_scan_sexp_bclos(xa_cmod_xcmdata(cmod0), sym("raw"), {}, None)
    )
    cmod_q_sc = (
        cmod_d_sc
        if al_truthy(hjit)
        else xa_air_m4b_scan_sexp_bclos(xa_cmod_xcmquos(cmod0), sym("raw"), head(cmod_d_sc), tail(cmod_d_sc))
    )
    md_raw_sc = (
        cmod_q_sc
        if (al_truthy(hjit) or (mod_data is None))
        else xa_air_m4b_scan_sexp_bclos(mod_data, sym("raw"), head(cmod_q_sc), tail(cmod_q_sc))
    )
    pre_jit_p = (hjit if al_truthy(hjit) else xa_air_m4b_any_full_runtime_ref_p(tail(md_raw_sc)))
    spec_hrel_p = None
    kd_ctx = (xa_air_m4b_kd_scan_only(head(wcr), mod_data) if al_truthy(spec_hrel_p) else (xa_air_opt_kd_collect_seeds(head(wcr), mod_data) if al_truthy(o2_p) else xa_air_m4b_kd_scan_only(head(wcr), mod_data)))
    ptw = (
        xa_air_pwf_ptw_par_prep(head(wcr), data_kinds, mod_data, fn_lbl_map0)
        if (al_truthy(o2_p) and (prof is None))
        else [head(wcr), None, None]
    )
    reg_fns = (hfuncs0 if (nth(2, ptw) is None) else xa_append_fast(hfuncs0, nth(2, ptw)))
    fn_lbl_map1 = xa_air_reg_lifted_lams_loop(reg_fns, fn_lbl_map0, 0)
    cmod0b = xa_air_emit_lam_clos(reg_fns, fn_lbl_map1, top_fn, cmod0)
    fn_lbl_map = xa_be_x64_fpx_label_map(fn_lbl_map1)
    data_map = xa_air_build_data_map_loop(mod_data, {})
    cmodp = xa_air_preintern_data_loop(mod_data, cmod0b)
    f_sp = xa_air_split_top_fn(nth(0, ptw), top_fn, xa_cmod_xcmfuns(cmodp), None, None)
    l_sp = (
        cons(None, None)
        if (nth(1, ptw) is None)
        else xa_air_split_top_fn(nth(1, ptw), top_fn, xa_cmod_xcmfuns(cmodp), None, None)
    )
    u_hfns = (
        head(f_sp)
        if (head(l_sp) is None)
        else xa_append_fast(head(f_sp), xa_air_pwf_ptw_tag(head(l_sp), None))
    )
    top_hfns = (
        tail(f_sp)
        if (tail(l_sp) is None)
        else xa_append_fast(tail(f_sp), xa_air_pwf_ptw_tag(tail(l_sp), None))
    )
    cmodw = xa_air_m4b_worker_cmod(cmodp, prof)
    id0 = xa_cmod_xcmid(cmodp)
    n_u = xa_list_len(u_hfns)
    nchunks = xa_air_choose_nchunks(n_u, pre_jit_p)
    u_weighted = (
        xa_air_weight_hfns_loop(u_hfns, None)
        if al_truthy(xa_sb_has_p(xa_air_wproof_tbl_key(), data_kinds))
        else xa_air_weight_hfns_orig_loop(u_hfns, xa_air_hfn_weight_map(hfuncs0, {}), None)
    )
    u_chunks = xa_air_lpt_partition(u_weighted, nchunks)
    k_user = xa_list_len(u_chunks)
    target = xa_air_ra_target_x64()
    ptw_facts = (
        None
        if (head(l_sp) is None)
        else cons(xa_be_x64_compute_nogc_fns(head(l_sp)), xa_be_x64_compute_nhr_fns(head(l_sp)))
    )
    wopts = (
        [pre_jit_p, prof, None, target, kd_ctx, ptw_facts]
        if al_truthy(pre_jit_p)
        else [pre_jit_p, prof, sym("raw"), target, kd_ctx, ptw_facts, spec_hrel_p]
    )
    if al_truthy(pre_jit_p):
        u_tasks = xa_air_m4b_mk_hfn_tasks(u_chunks, 0, id0, cmodw, data_kinds, fn_lbl_map, data_map, top_fn, wopts, sym("hfn"), None)
        top_task = (
            None
            if (top_hfns is None)
            else cons(
                sym("hfn"),
                [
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
        )
        return xa_air_m4b_finish_unified_jit(cmodp, top_fn, u_tasks, top_task, k_user, id0, chk)
    else:
        u_tasks = xa_air_m4b_mk_hfn_tasks(u_chunks, 0, id0, cmodw, data_kinds, fn_lbl_map, data_map, top_fn, wopts, None, None)
        has_top = al_bool((not (top_hfns is None)))
        all_tasks = xa_air_list_to_vec(
            (
                xa_append_fast(
                    u_tasks,
                    [
                        [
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
                if al_truthy(has_top)
                else u_tasks
            )
        )
        wr = xa_air_m4b_pmap_hfn_spec(all_tasks, chk, (cons(head(wcr), mod_data) if al_truthy(spec_hrel_p) else None), kd_ctx)
        raw_vec = nth(0, wr)
        bclo_tbl = nth(1, wr)
        top_raw = (al_at(raw_vec, k_user) if al_truthy(has_top) else None)
        unp0 = xa_air_m4b_unpack_fused_loop(raw_vec, 0, k_user, None, pre_jit_p, {}, None, {}, None, 0)
        unp = (
            unp0
            if (top_raw is None)
            else (
                lambda t_unp:
                    (
                        lambda tj:
                            (
                                lambda tb:
                                    (
                                        lambda tr:
                                            [nth(0, unp0), tj, tb, tr, nth(4, t_unp)]
                                    )((None if al_truthy(tj) else xa_append_fast(nth(3, t_unp), nth(3, unp0))))
                            )((None if al_truthy(tj) else xa_air_m4b_merge_bclos(nth(2, t_unp), nth(2, unp0))))
                    )(nth(1, t_unp))
            )(xa_air_m4b_unpack_fused_loop([top_raw], 0, 1, None, nth(1, unp0), {}, None, {}, None, nth(4, unp0)))
        )
        user_res_vec = nth(0, unp)
        top_cres = (None if (top_raw is None) else nth(0, top_raw))
        jit_chunks = nth(1, unp)
        chunk_bclos = (None if al_truthy(jit_chunks) else xa_air_m4b_filter_bclos(nth(2, unp), bclo_tbl, None))
        u_refs = nth(3, unp)
        qs_roots = xa_air_m4b_qs_roots(nth(4, unp))
        md_bclos = (
            None
            if (al_truthy(jit_chunks) or (mod_data is None))
            else reverse(tail(xa_air_rt_scan_sexp_bclos(mod_data, bclo_tbl, {}, None)))
        )
        cmod_bclos = (None if al_truthy(jit_chunks) else xa_air_m4b_cmod_bclos_tbl(cmodp, bclo_tbl))
        bclo_refs0 = (
            None
            if al_truthy(jit_chunks)
            else xa_air_m4b_merge_bclos(chunk_bclos, xa_air_m4b_merge_bclos(md_bclos, cmod_bclos))
        )
        uses_jit_p = (jit_chunks if al_truthy(jit_chunks) else xa_air_m4b_any_full_runtime_ref_p(bclo_refs0))
        if ((not al_truthy(pre_jit_p)) and al_truthy(uses_jit_p) and (xa_cmod_sandbox_p(cmodp) is None)):
            wopts_j = [True, prof, None, target, kd_ctx, ptw_facts]
            u_tasks_j = xa_air_m4b_mk_hfn_tasks(u_chunks, 0, id0, cmodw, data_kinds, fn_lbl_map, data_map, top_fn, wopts_j, sym("hfn"), None)
            top_task_j = (
                None
                if (top_hfns is None)
                else cons(
                    sym("hfn"),
                    [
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
            )
            return xa_air_m4b_finish_unified_jit(cmodp, top_fn, u_tasks_j, top_task_j, k_user, id0, None)
        else:
            jit_note_p = xa_air_m4b_jit_note_p(uses_jit_p, cmodp)
            cmod_rt0 = xa_cmod_upd(cmodp, _id, (id0 + ((k_user + 3) * 10000000)))
            s2 = xa_air_m4b_stage2_rt_prep_tbl(u_refs, cmod_rt0, uses_jit_p, bclo_refs0, qs_roots, jit_note_p, None, True, bclo_tbl)
            cmod0d = nth(0, s2)
            sst2 = nth(1, s2)
            bclo_refs = nth(2, s2)
            jit_syms = nth(3, s2)
            pos0 = head(sst2)
            pad0 = (xa_align32_pad(pos0) if al_truthy(xa_cmod_o2_p(cmod0d)) else 0)
            pos0a = al_wrap((pos0 + pad0))
            acc0a = xa_push_nops(pad0, nth(2, sst2))
            fpr = xa_par_merge_chunks_opts(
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
                True
            )
            cmod1a = xa_cmod_upd(head(fpr), _code, None)
            cmod1 = (cmod1a if (top_cres is None) else xa_air_merge_chunk_cmod(top_cres, cmod1a))
            sst3 = tail(fpr)
            iq = xa_air_m4b_compile_init_program_qs(cmod1, top_fn, sst3)
            ipr = head(iq)
            modf = head(ipr)
            sstf0 = tail(ipr)
            sstf = (sstf0 if (top_cres is None) else xa_air_append_chunk_code(top_cres, 4194304, sstf0))
            bclo_refs_f = (
                bclo_refs
                if al_truthy(uses_jit_p)
                else xa_air_m4b_merge_bclos(bclo_refs, xa_air_m4b_cmod_bclos_tbl(modf, bclo_tbl))
            )
            udata = xa_air_m4b_user_data_qs(modf, tail(iq))
            rtdata = xa_air_m4b_rt_data_for_live_tbl(bclo_refs_f, jit_syms, uses_jit_p, sstf, udata, bclo_tbl)
            return xa_dwarf_finish_elf(
                modf,
                sstf,
                rtdata,
                udata,
                (("M4B_X64_" + "JIT_V01") if al_truthy(jit_note_p) else None)
            )

# The candidates of `cands` the private screen picked (plan count >= 1).
# local
def xa_air_m4b_inline_private_cands(names, cands, plan, acc):
    if (names is None):
        return acc
    elif (plan.get(head(names)) > 0):
        return xa_air_m4b_inline_private_cands(tail(names), cands, plan, map_put(acc, head(names), cands.get(head(names))))
    else:
        return xa_air_m4b_inline_private_cands(tail(names), cands, plan, acc)

# The private names (plan entry >= 0) among `names`: only those may be dropped once nothing references them.
# local
def xa_air_m4b_inline_shakeable(names, plan, acc):
    if (names is None):
        return acc
    elif (plan.get(head(names)) >= 0):
        return xa_air_m4b_inline_shakeable(tail(names), plan, map_put(acc, head(names), True))
    else:
        return xa_air_m4b_inline_shakeable(tail(names), plan, acc)

# True when a block of `bs` from `i` on is a loop header.
# local
def xa_air_m4b_blks_loop_p(bs, i, n):
    if (i >= n):
        return None
    elif al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(bs, i)), "loop-header")):
        return True
    else:
        return xa_air_m4b_blks_loop_p(bs, al_wrap((i + 1)), n)

# AIR-H instruction count of `fn`, the thin budget's size measure (blocks cost nothing there: the straight-line blocks
# an inlined site leaves behind are merged or fall through after legalization).
# local
def xa_air_m4b_fn_insts(fn):
    bs = xa_air_fn_blocks(fn)
    return xa_air_opt_h_inline_count_insts_blks(bs, 0, al_len(bs), 0)

# Summed AIR-H instruction count of `fns`.
# local
def xa_air_m4b_fns_insts(fns, acc):
    if (fns is None):
        return acc
    else:
        return xa_air_m4b_fns_insts(tail(fns), al_wrap((acc + xa_air_m4b_fn_insts(head(fns)))))

# One thin pass over `fns`: rewrite each function whose loop-carrying status equals `loops` with the thin callees `tc`,
# keeping a rewrite only while the summed instruction growth fits `room`. Returns `(fns room changed)`.
# local
def xa_air_m4b_thin_pass(fns, tc, thin, loops, room, changed, acc):
    if (fns is None):
        return [reverse(acc), room, changed]
    else:
        fn = head(fns)
        bs = xa_air_fn_blocks(fn)
        take = (al_bool((room > 0)) and al_eq(loops, xa_air_m4b_blks_loop_p(bs, 0, al_len(bs))))
        nf = (head(xa_air_m4b_inline_air_fns([fn], tc, thin, None)) if al_truthy(take) else fn)
        d = (0 if al_eq(nf, fn) else al_wrap((xa_air_m4b_fn_insts(nf) - xa_air_m4b_fn_insts(fn))))
        ok = (al_bool((not al_eq(nf, fn))) and al_bool((d <= room)))
        return xa_air_m4b_thin_pass(tail(fns), tc, thin, loops, (al_wrap((room - d)) if al_truthy(ok) else room), (changed if al_truthy(changed) else ok), cons((nf if al_truthy(ok) else fn), acc))

# Index each function name to its declared AIR return-type list (mirrors `xa-air-opt-h-inline-build-rets-map`).
# local
# !unique: acc: !map, -> !map
def xa_air_m4b_inl_rets_map(fns, acc: dict[Any, Any]) -> dict[Any, Any]:
    if (fns is None):
        return acc
    else:
        fn = head(fns)
        return xa_air_m4b_inl_rets_map(tail(fns), map_put(acc, xa_air_fn_name(fn), xa_air_fn_rets(fn)))

# Post-inline fold + single-pred CFG simplification on one changed `-O2` `loop-opt` function.
# local
def xa_air_m4b_inl_fold_one(fn):
    f1 = xa_air_opt_h_fn_with_literals(fn, None)
    bs = xa_air_fn_blocks(f1)
    nb = al_len(bs)
    if ((nb <= 1) or al_truthy(xa_air_opt_has_handler_p(bs, 0, nb))):
        return f1
    else:
        sc = xa_air_opt_l_simp_cfg_core(bs, bs, xa_air_fn_blkidx(f1), xa_air_fn_valtbl(f1), None, None, True)
        if (nth(2, sc) is None):
            return f1
        else:
            return xa_air_opt_h_fn_with_literals(xa_air_opt_rebuild_fn_bi(f1, nth(0, sc), nth(1, sc)), None)

# Tag each function of `fns` as `(weight . (idx . fn))` for LPT-balanced parallel local inlining.
# local
def xa_air_m4b_inl_weight_idx(fns, idx: int, acc):
    if (fns is None):
        return reverse(acc)
    else:
        fn = head(fns)
        return xa_air_m4b_inl_weight_idx(tail(fns), al_wrap((idx + 1)), cons(cons(xa_air_hfn_weight(fn), cons(idx, fn)), acc))

# Pack LPT buckets of `(idx . fn)` pairs into `pmap-vec` tasks sharing `cand-map`, `fix-m`, and `fold-p`.
# local
def xa_air_m4b_inl_mk_tasks(buckets, cand_map, fix_m, fold_p, acc):
    if (buckets is None):
        return xa_air_list_to_vec(reverse(acc))
    else:
        return xa_air_m4b_inl_mk_tasks(tail(buckets), cand_map, fix_m, fold_p, cons([head(buckets), cand_map, fix_m, fold_p], acc))

# Worker inner loop running `xa-air-opt-h-inline-fn` and optional inter-pass `-O2` fold on one LPT bucket,
# returning only `(idx . new-fn)` entries for functions that actually changed (zero transfer for unchanged functions).
# local
def xa_air_m4b_inl_chunk_loop(items, cand_map, fix_m, fold_p, edits):
    if (items is None):
        return edits
    else:
        it = head(items)
        idx = head(it)
        fn = tail(it)
        f1 = xa_air_opt_h_inline_fn(fn, cand_map, fix_m)
        if al_eq(f1, fn):
            return xa_air_m4b_inl_chunk_loop(tail(items), cand_map, fix_m, fold_p, edits)
        else:
            f2 = (
                xa_air_m4b_inl_fold_one(f1)
                if (al_truthy(fold_p) and al_truthy(xa_air_ipa_loop_opt_p(f1)))
                else f1
            )
            return xa_air_m4b_inl_chunk_loop(tail(items), cand_map, fix_m, fold_p, cons(cons(idx, f2), edits))

# `pmap-vec` worker for one parallel AIR-H local-inlining LPT bucket.
# local
def xa_air_m4b_inl_chunk_worker(task):
    return xa_air_m4b_inl_chunk_loop(nth(0, task), nth(1, task), nth(2, task), nth(3, task), None)

# Insert one bucket's `(idx . new-fn)` edits into `!map` `emap`.
# local
# !unique: emap: !map, -> !map
def xa_air_m4b_inl_put_edits(edits, emap: dict[Any, Any]) -> dict[Any, Any]:
    if (edits is None):
        return emap
    else:
        e = head(edits)
        return xa_air_m4b_inl_put_edits(tail(edits), map_put(emap, head(e), tail(e)))

# Merge all parallel local-inlining worker edit lists in `rv[i..n)` into one `!map`.
# local
# !unique: emap: !map, -> !map
def xa_air_m4b_inl_collect_edits(rv, i: int, n: int, emap: dict[Any, Any]) -> dict[Any, Any]:
    if (i >= n):
        return emap
    else:
        return xa_air_m4b_inl_collect_edits(rv, al_wrap((i + 1)), n, xa_air_m4b_inl_put_edits(al_at(rv, i), emap))

# Splice changed functions from `emap` back into `fns` in exact module order, keeping `eq` identity on unchanged entries.
# local
def xa_air_m4b_inl_splice(fns, idx: int, emap, acc):
    if (fns is None):
        return reverse(acc)
    else:
        hit = emap.get(idx)
        return xa_air_m4b_inl_splice(tail(fns), al_wrap((idx + 1)), emap, cons((head(fns) if (hit is None) else hit), acc))

# Parallel bit-identical round of `xa-air-opt-h-inline-local-fns` (fusing `inline-fn` and inter-pass `-O2` fold).
# local
def xa_air_m4b_inl_pass_loop(funcs, data_kinds, rets_map, cand_map, rem: int):
    if ((rem <= 0) or al_num_eq(al_len(cand_map), 0)):
        return funcs
    else:
        devirt_fns = xa_air_opt_par_tc_devirt_fns(funcs, funcs, cand_map)
        cand_map2 = (
            cand_map
            if al_eq(devirt_fns, funcs)
            else xa_air_opt_h_inline_update_cands(funcs, devirt_fns, data_kinds, rets_map, cand_map)
        )
        fix_m = (
            xa_air_opt_h_fn_slot_fix_build(xa_air_opt_h_filter_mv_fns(devirt_fns, None))
            if al_truthy(xa_air_opt_h_mv_cands_p(map_keys(cand_map2), cand_map2))
            else {}
        )
        fold_p = al_bool((rem > 1))
        bks = xa_air_lpt_partition(xa_air_m4b_inl_weight_idx(devirt_fns, 0, None), 16)
        rv = pmap_vec(xa_air_m4b_inl_chunk_worker, xa_air_m4b_inl_mk_tasks(bks, cand_map2, fix_m, fold_p, None))
        emap = xa_air_m4b_inl_collect_edits(rv, 0, al_len(rv), {})
        if al_num_eq(al_len(emap), 0):
            return devirt_fns
        else:
            pass1b = xa_air_m4b_inl_splice(devirt_fns, 0, emap, None)
            if (not al_truthy(fold_p)):
                return pass1b
            else:
                cand_next = xa_air_opt_h_inline_update_cands(devirt_fns, pass1b, data_kinds, rets_map, cand_map2)
                return xa_air_m4b_inl_pass_loop(pass1b, data_kinds, rets_map, cand_next, al_wrap((rem - 1)))

# Split `funcs` into `k` contiguous chunks of size `q` (+1 for the first `r`) for parallel candidate screening.
# local
def xa_air_m4b_inl_cands_tasks(funcs, i: int, k: int, q: int, r: int, data_kinds, rets_map, acc):
    if (i >= k):
        return xa_air_list_to_vec(reverse(acc))
    else:
        sz = (al_wrap((q + 1)) if (i < r) else q)
        pr = xa_take_drop(funcs, sz, None)
        return xa_air_m4b_inl_cands_tasks(tail(pr), al_wrap((i + 1)), k, q, r, data_kinds, rets_map, cons([head(pr), data_kinds, rets_map], acc))

# `pmap-vec` worker returning only the eligible `(name . fn)` pairs for one candidate-screening slice.
# local
def xa_air_m4b_inl_cands_worker(task):
    cm = xa_air_opt_h_inline_build_cands_loop(nth(0, task), nth(1, task), nth(2, task), {})
    return xa_air_m4b_inl_map_to_pairs(map_keys(cm), cm, None)

# Convert a small map `m` into `(key . val)` pairs for lightweight `pmap-vec` return.
# local
def xa_air_m4b_inl_map_to_pairs(ks, m, acc):
    if (ks is None):
        return acc
    else:
        return xa_air_m4b_inl_map_to_pairs(tail(ks), m, cons(cons(head(ks), m.get(head(ks))), acc))

# Merge worker candidate pair lists `rv[i..n)` into one `!map`.
# local
# !unique: acc: !map, -> !map
def xa_air_m4b_inl_merge_cands(rv, i: int, n: int, acc: dict[Any, Any]) -> dict[Any, Any]:
    if (i >= n):
        return acc
    else:
        return xa_air_m4b_inl_merge_cands(rv, al_wrap((i + 1)), n, xa_air_m4b_inl_put_edits(al_at(rv, i), acc))

# Parallel bit-identical twin of `xa-air-opt-h-inline-local-fns` for large M4b modules (`>= 64` functions).
# local
def xa_air_m4b_inline_local_par(funcs, data_kinds):
    n = xa_list_len(funcs)
    if (n < 64):
        return xa_air_opt_h_inline_local_fns(funcs, data_kinds)
    else:
        rets_map = xa_air_m4b_inl_rets_map(funcs, {})
        cand_map = (
            xa_air_opt_h_inline_build_cands_loop(funcs, data_kinds, rets_map, {})
            if (n < 256)
            else (
                lambda k:
                    (
                        lambda q:
                            (
                                lambda r:
                                    (
                                        lambda rv:
                                            xa_air_m4b_inl_merge_cands(rv, 0, al_len(rv), {})
                                    )(pmap_vec(
                                            xa_air_m4b_inl_cands_worker,
                                            xa_air_m4b_inl_cands_tasks(funcs, 0, k, q, r, data_kinds, rets_map, None)
                                        ))
                            )(al_wrap((n - al_wrap((q * k)))))
                    )(al_wrap((n // k)))
            )(8)
        )
        return xa_air_m4b_inl_pass_loop(funcs, data_kinds, rets_map, cand_map, (4 if al_truthy(xa_air_opt_par_any_loop_opt_p(funcs)) else 2))

# Worker rewriting one bucket of `(idx . fn)` pairs with `xa-air-m4b-inline-air-one`, returning only changed entries.
# local
def xa_air_m4b_air_inl_chunk_loop(items, cands, thin, edits):
    if (items is None):
        return edits
    else:
        it = head(items)
        fn = tail(it)
        nf = xa_air_m4b_inline_air_one(fn, cands, thin)
        return xa_air_m4b_air_inl_chunk_loop(tail(items), cands, thin, (edits if al_eq(nf, fn) else cons(cons(head(it), nf), edits)))

# `pmap-vec` worker for parallel `xa-air-m4b-inline-air-fns`.
# local
def xa_air_m4b_air_inl_worker(task):
    return xa_air_m4b_air_inl_chunk_loop(nth(0, task), nth(1, task), nth(2, task), None)

# Pack LPT buckets for `xa-air-m4b-air-inl-worker`.
# local
def xa_air_m4b_air_inl_tasks(buckets, cands, thin, acc):
    if (buckets is None):
        return xa_air_list_to_vec(reverse(acc))
    else:
        return xa_air_m4b_air_inl_tasks(tail(buckets), cands, thin, cons([head(buckets), cands, thin], acc))

# Parallel bit-identical twin of `xa-air-m4b-inline-air-fns`, returning `fns` unchanged when no site matched.
# local
def xa_air_m4b_inline_air_fns_par(fns, cands, thin):
    if (xa_list_len(fns) < 64):
        return xa_air_m4b_inline_air_fns(fns, cands, thin, None)
    else:
        bks = xa_air_lpt_partition(xa_air_m4b_inl_weight_idx(fns, 0, None), 16)
        rv = pmap_vec(xa_air_m4b_air_inl_worker, xa_air_m4b_air_inl_tasks(bks, cands, thin, None))
        emap = xa_air_m4b_inl_collect_edits(rv, 0, al_len(rv), {})
        if al_num_eq(al_len(emap), 0):
            return fns
        else:
            return xa_air_m4b_inl_splice(fns, 0, emap, None)

# Deterministic greedy thin-phase selector over precomputed per-function rewrites `emap`, preserving exact `room` order.
# local
def xa_air_m4b_thin_pick(fns, idx: int, emap, loops, room: int, changed, acc):
    if (fns is None):
        return [reverse(acc), room, changed]
    else:
        fn = head(fns)
        nf = (emap.get(idx) if (room > 0) else None)
        bs = (None if (nf is None) else xa_air_fn_blocks(fn))
        take = (al_bool((not (nf is None))) and al_eq(loops, xa_air_m4b_blks_loop_p(bs, 0, al_len(bs))))
        d = (al_wrap((xa_air_m4b_fn_insts(nf) - xa_air_m4b_fn_insts(fn))) if al_truthy(take) else 0)
        ok = (al_bool((d <= room)) if al_truthy(take) else None)
        return xa_air_m4b_thin_pick(tail(fns), al_wrap((idx + 1)), emap, loops, (al_wrap((room - d)) if al_truthy(ok) else room), (changed if al_truthy(changed) else ok), cons((nf if al_truthy(ok) else fn), acc))

# Thin phase: inline the thin callees `tc` (thin set `thin`) outside cold blocks, loop-carrying functions first, while the
# summed AIR-H instruction growth stays within 6% of the module's instructions plus the runtime estimate (thin sites
# mostly fold away: each replaces a call, and with it the boxes of its `f64` arguments and result). Returns the
# rewritten functions, or nil when nothing changed.
# local
def xa_air_m4b_inline_thin_phase(fns, tc, thin, rt_est):
    if al_num_eq(al_len(tc), 0):
        return None
    else:
        room = al_wrap((al_wrap((6 * al_wrap((xa_air_m4b_fns_insts(fns, 0) + rt_est)))) // 100))
        if (room <= 0):
            return None
        elif (xa_list_len(fns) < 64):
            p1 = xa_air_m4b_thin_pass(fns, tc, thin, True, room, None, None)
            p2 = xa_air_m4b_thin_pass(nth(0, p1), tc, thin, None, nth(1, p1), nth(2, p1), None)
            if al_truthy(nth(2, p2)):
                return nth(0, p2)
            else:
                return None
        else:
            bks = xa_air_lpt_partition(xa_air_m4b_inl_weight_idx(fns, 0, None), 16)
            rv = pmap_vec(xa_air_m4b_air_inl_worker, xa_air_m4b_air_inl_tasks(bks, tc, thin, None))
            emap = xa_air_m4b_inl_collect_edits(rv, 0, al_len(rv), {})
            if al_num_eq(al_len(emap), 0):
                return None
            else:
                p1 = xa_air_m4b_thin_pick(fns, 0, emap, True, room, None, None)
                p2 = xa_air_m4b_thin_pick(nth(0, p1), 0, emap, None, nth(1, p1), nth(2, p1), None)
                if al_truthy(nth(2, p2)):
                    return nth(0, p2)
                else:
                    return None

# Pre-plist stages of `xa-air-opt-h-inline-m4b-fns` using parallel local inlining: everything through `mv-stamp`,
# stopping before `xa-air-ipa-plist-mod` (which only stamps `(kind list)` facts and never changes AIR instruction count).
# local
def xa_air_m4b_opt_h_pre_plist(funcs, data_kinds):
    pre = xa_air_ipa_spec_hof(
        xa_air_sroa_clo_fns(xa_air_opt_h_known_clo_local(funcs), data_kinds),
        data_kinds
    )
    loc = xa_air_m4b_inline_local_par(pre, data_kinds)
    return xa_air_opt_h_mv_stamp_fns_dk(
        xa_air_w13b_promote_mod(
            xa_air_ipa_ret_sroa(
                xa_air_opt_h_inline_leaf_loops_fns(xa_air_ipa_spec_fixnum(loc), data_kinds),
                data_kinds
            ),
            data_kinds
        ),
        data_kinds
    )

# Rewrite `fns` with the private candidates `pc` (at most 3 sites per caller), drop unreferenced `shk` names, and run
# the generic AIR-H inliner up through `mv-stamp` (deferring count-invariant `xa-air-ipa-plist-mod` to the winning branch).
# local
def xa_air_m4b_inline_apply_pre_plist(cmod, fns, pc, shk, kinds):
    rw = (fns if al_num_eq(al_len(pc), 0) else xa_air_m4b_inline_air_fns_par(fns, pc, {}))
    shaken = xa_air_m4b_inline_shake_fns(rw, shk, xa_air_m4b_inline_live_fns(rw, shk, {}), {}, None)
    return cons(
        xa_cmod_upd(cmod, _funord, xa_air_m4b_inline_keep_ord(xa_cmod_xcmfunord(cmod), tail(shaken), None)),
        xa_air_m4b_opt_h_pre_plist(head(shaken), kinds)
    )

# Inline the candidates of `ct` `(cands . thin)` into `fns`: budgeted thin phase first, then private picks under the
# exact 1% AIR-H size guard; `xa-air-ipa-plist-mod` (which only stamps `(kind list)` facts and never alters instruction
# counts) runs once on the winning branch instead of redundantly on a rejected private-pick attempt. Returns `(cmod . fns)`.
# local
def xa_air_m4b_inline_phases(cmod, fns, ct, plan, kinds):
    cands = head(ct)
    thin = tail(ct)
    rt_est = (18000 if al_truthy(xa_air_m4b_hfuncs_jit_p(fns)) else 6000)
    fns_t = xa_air_m4b_inline_thin_phase(fns, xa_air_m4b_inline_sub_map(map_keys(cands), cands, thin, {}), thin, rt_est)
    thin_ok = al_bool((not (fns_t is None)))
    fns1 = (fns_t if al_truthy(thin_ok) else fns)
    pc = xa_air_m4b_inline_private_cands(map_keys(cands), cands, plan, {})
    tshk = (xa_air_m4b_inline_shakeable(map_keys(thin), plan, {}) if al_truthy(thin_ok) else {})
    shk = xa_air_m4b_inline_shakeable(map_keys(pc), plan, tshk)
    base = xa_air_m4b_count_fns_insts(fns1, 0)
    r = (
        None
        if al_num_eq(al_len(pc), 0)
        else xa_air_m4b_inline_apply_pre_plist(cmod, fns1, pc, shk, kinds)
    )
    delta = (0 if (r is None) else al_wrap((xa_air_m4b_count_fns_insts(tail(r), 0) - base)))
    win = (r if ((not (r is None)) and ((delta <= 0) or ((delta * 100) <= al_wrap((base + rt_est))))) else (xa_air_m4b_inline_apply_pre_plist(cmod, fns_t, {}, tshk, kinds) if al_truthy(thin_ok) else cons(cmod, xa_air_m4b_opt_h_pre_plist(fns, kinds))))
    return cons(head(win), xa_air_ipa_plist_mod(tail(win), kinds))

# Single-pass `-O2` inlining driver: lowers once, applies AIR-H private inlining + 1% AIR-H size guard, and compiles once
# (a pending deferred type check `chk` rides zero-copy at index 0 of the parallel codegen wave, else runs before sequential codegen).
def xa_air_m4b_o2_inline_single_pass(cmod, plan0, chk):
    top_fn = xa_air_pick_top_fn(xa_cmod_xcmfuns(cmod), 0)
    pk = xa_air_m4b_o2_inline_pick(cmod, plan0, top_fn)
    final_cmod = nth(0, pk)
    final_fns = nth(1, pk)
    data = nth(2, pk)
    if (xa_list_len(final_fns) >= 64):
        return xa_air_m4b_finish_hmod_par(final_cmod, top_fn, None, final_fns, data, chk)
    else:
        return xa_air_m4b_finish_hmod_chk(final_cmod, top_fn, None, None, True, xa_air_mk_mod("module", data, final_fns, ["target-independent"]), None, chk)

# Lower once and apply the `-O2` inline plan, returning `(cmod fns data)`; shared by the stock and checked builds so
# both inline identically. The plan gains the raw worker of each dual-entry candidate (xa-air-m4b-inline-plan-duals).
def xa_air_m4b_o2_inline_pick(cmod, plan0, top_fn):
    sr = xa_air_l_scan_cmod(cmod, top_fn, None)
    sigs = (raise_err(tail(sr)) if al_truthy(xa_air_err_p(sr)) else nth(0, tail(sr)))
    plan = xa_air_m4b_inline_plan_duals(map_keys(plan0), sigs, plan0)
    defs = nth(1, tail(sr))
    pure_clo = xa_air_l_cmod_pure_clo_p(cmod, True)
    hd = xa_air_m4b_lower_defs_par(defs, sigs, top_fn, pure_clo)
    fns = xa_air_l_tag_mod_locals(head(hd), cmod, top_fn, None)
    data = tail(hd)
    kinds = xa_air_opt_h_inline_build_data_kinds(data, {})
    ct = xa_air_m4b_inline_final_cands(
        xa_air_m4b_inline_air_candidates(fns, plan, sigs, kinds, xa_air_l_build_fn_map(fns, {}), {}),
        plan
    )
    picked = (
        cons(cmod, xa_air_ipa_plist_mod(xa_air_m4b_opt_h_pre_plist(fns, kinds), kinds))
        if al_num_eq(al_len(head(ct)), 0)
        else xa_air_m4b_inline_phases(cmod, fns, ct, plan, kinds)
    )
    return [head(picked), tail(picked), data]

# Back end of `xa-compile-air-m4b-elf-full-prof` on an already prepared module `cmod0` (the warm compile daemon prepares
# it with a per-request `--no-typecheck`), returning the packed ELF64; `prof` enables per-function profiler fids.
# Uses single-pass AIR-H inlining + parallel fused codegen at `-O2` when private inline candidates exist.
# !caps: (!jit !try)
def xa_compile_air_m4b_cmod_elf(cmod, prof):
    return xa_compile_air_m4b_cmod_elf_chk(cmod, prof, None)

# Single-pass `-O1` optimizer driver: lowers once, applies bounded tiny leaf `def-` inlining and closed-world in-place
# `_rmv` unboxing + `raw-mv` promotion, and compiles once (parallel LPT codegen for >= 64 functions, overlapped small path below).
def xa_air_m4b_o1_opt_single_pass(cmod, plan0, chk):
    top_fn = xa_air_pick_top_fn(xa_cmod_xcmfuns(cmod), 0)
    pk = xa_air_m4b_o1_opt_pick(cmod, plan0, top_fn)
    final_cmod = nth(0, pk)
    final_fns = nth(1, pk)
    data = nth(2, pk)
    if (xa_list_len(final_fns) >= 64):
        return xa_air_m4b_finish_hmod_par(final_cmod, top_fn, None, final_fns, data, chk)
    else:
        return xa_air_m4b_finish_hmod_chk(final_cmod, top_fn, None, None, True, xa_air_mk_mod("module", data, final_fns, ["target-independent"]), None, chk)

# Lower once and apply `-O1` strictly trap-free tiny leaf inlining (without shaking helpers or cloning generic local
# wrappers) plus closed-world in-place `_rmv` `f64` slot unboxing and `raw-mv` promotion. Returns `(cmod fns data)`.
def xa_air_m4b_o1_opt_pick(cmod, plan0, top_fn):
    sr = xa_air_l_scan_cmod(cmod, top_fn, None)
    sigs = (raise_err(tail(sr)) if al_truthy(xa_air_err_p(sr)) else nth(0, tail(sr)))
    plan = (
        plan0
        if al_num_eq(al_len(plan0), 0)
        else xa_air_m4b_inline_plan_duals(map_keys(plan0), sigs, plan0)
    )
    defs = nth(1, tail(sr))
    pure_clo = xa_air_l_cmod_pure_clo_p(cmod, True)
    hd = xa_air_m4b_lower_defs_par(defs, sigs, top_fn, pure_clo)
    fns0 = xa_air_l_tag_mod_locals(head(hd), cmod, top_fn, None)
    data = tail(hd)
    kinds = xa_air_opt_h_inline_build_data_kinds(data, {})
    cands0 = (
        {}
        if al_num_eq(al_len(plan), 0)
        else xa_air_m4b_inline_air_candidates(fns0, plan, sigs, kinds, xa_air_l_build_fn_map(fns0, {}), {})
    )
    cp = (
        cons({}, {})
        if al_num_eq(al_len(cands0), 0)
        else xa_air_m4b_o1_leaf_cands(map_keys(cands0), cands0, plan, {}, {})
    )
    cands = head(cp)
    micro = tail(cp)
    fns1 = (
        fns0
        if al_num_eq(al_len(cands), 0)
        else (
            lambda thin:
                (
                    lambda room:
                        (
                            lambda p1:
                                (
                                    lambda p2:
                                        (xa_air_m4b_f64_clean_changed(fns0, nth(0, p2), kinds, None) if al_truthy(nth(2, p2)) else fns0)
                                )((
                                        p1
                                        if al_num_eq(al_len(micro), 0)
                                        else xa_air_m4b_thin_pass(nth(0, p1), micro, xa_air_m4b_name_set(map_keys(micro), {}), None, nth(1, p1), nth(2, p1), None)
                                    ))
                        )(xa_air_m4b_thin_pass(fns0, cands, thin, True, room, None, None))
                )(al_wrap((al_wrap((15 * al_wrap((xa_air_m4b_fns_insts(fns0, 0) + 200)))) // 1000)))
        )(xa_air_m4b_name_set(map_keys(cands), {}))
    )
    fns1b = (
        xa_air_opt_h_inline_local_fns(fns1, map_put(kinds, sym("keep-frames"), True))
        if (xa_list_len(fns1) < 64)
        else fns1
    )
    fns2 = xa_air_ipa_plist_mod(xa_air_m4b_o1_unbox_rmv_fns(fns1b, kinds), kinds)
    return [cmod, fns2, data]

# `xa-compile-air-m4b-cmod-elf` with a pending deferred frontend type check `chk` (or `nil`), which runs as a task of
# the parallel codegen wave, or before codegen on the sequential paths. A `--caps` build inlines like any other: the
# frontend has already checked the whole program against its grant, and every inlinee is capability-free
# (xa-air-m4b-inline-capfree-p); only the sandbox (whose step budget counts calls) keeps its calls.
# !caps: (!jit !try)
def xa_compile_air_m4b_cmod_elf_chk(cmod, prof, chk):
    o2 = xa_cmod_o2_p(cmod)
    can_opt = (
        al_bool((not al_truthy(xa_cmod_sandbox_p(cmod)))) and
        al_bool((not al_truthy(xa_air_m4b_no_inline_p(cmod, prof))))
    )
    n_f0 = al_wrap((xa_list_len(xa_cmod_xcmfunord(cmod)) + xa_list_len(xa_cmod_xcmtops(cmod))))
    o1_small_p = (
        (
            (al_bool((n_f0 < 64)) and al_bool((not al_truthy(xa_air_m4b_pre_jit_p(cmod)))))
            if al_truthy(can_opt)
            else None
        )
        if (not al_truthy(o2))
        else None
    )
    plan = (xa_air_m4b_inline_plan(cmod) if (al_truthy(o2) and al_truthy(can_opt)) else (xa_air_m4b_o1_inline_plan(cmod) if al_truthy(o1_small_p) else {}))
    if (al_truthy(o2) and (al_len(plan) > 0)):
        return xa_air_m4b_o2_inline_single_pass(cmod, plan, chk)
    elif (al_truthy(o1_small_p) and ((al_len(plan) > 0) or al_truthy(xa_air_m4b_o1_has_rmv_p(cmod)))):
        return xa_air_m4b_o1_opt_single_pass(cmod, plan, chk)
    else:
        return xa_compile_air_m4b_cmod_elf_plan(cmod, prof, chk)

# Emit the M4b pipeline using LPT-balanced parallel fused chunks and single-wave RT overlap when JIT is detected; a
# pending deferred type check `chk` rides at index 0 of the codegen wave, else runs before sequential codegen. Only
# the sandbox selects the sequential uninlined path; a `--caps` grant changes no code generation.
# !caps: (!jit !try)
def xa_compile_air_m4b_cmod_elf_plan(cmod0, prof, chk):
    top_fn = xa_air_pick_top_fn(xa_cmod_xcmfuns(cmod0), 0)
    n_f0 = al_wrap((xa_list_len(xa_cmod_xcmfunord(cmod0)) + xa_list_len(xa_cmod_xcmtops(cmod0))))
    sb = xa_cmod_sandbox_p(cmod0)
    no_inl = xa_air_m4b_no_inline_p(cmod0, prof)
    inline_p = (
        (al_bool((no_inl is None)) and al_bool((sb is None)))
        if al_truthy(xa_cmod_o2_p(cmod0))
        else None
    )
    wp_p = (
        (
            al_or(
                xa_air_wproof_module_proposals_p(cmod0),
                lambda: (
                    (
                        (xa_air_pwf_utbl_pvec_p(xa_cmod_utbl(cmod0)) if (n_f0 <= 2048) else None)
                        if (prof is None)
                        else None
                    )
                    if al_truthy(xa_cmod_o2_p(cmod0))
                    else None
                )
            )
            if (n_f0 >= 64)
            else None
        )
        if (sb is None)
        else None
    )
    par_fused_p = (al_bool((sb is None)) and (al_bool((n_f0 >= 64)) and al_bool((wp_p is None))))
    if al_truthy(par_fused_p):
        sr = xa_air_l_scan_cmod(cmod0, top_fn, None)
        fn_lbl_map0 = xa_be_x64_fpx_label_map(xa_air_add_scan_def_lbls(sr, xa_air_build_fn_lbl_map(cmod0, top_fn)))
        if al_truthy(xa_air_err_p(sr)):
            raise RuntimeError(tail(sr))
        else:
            fn_sigs = nth(0, tail(sr))
            d_sp = xa_air_split_top_defs(nth(1, tail(sr)), top_fn, None, None)
            defs = head(d_sp)
            top_defs = tail(d_sp)
            pre_jit_p = xa_air_m4b_pre_jit_p(cmod0)
            cmodp = xa_par_preintern_loop(
                xa_cmod_xcmtops(cmod0),
                xa_par_preintern_defuns(xa_cmod_xcmfunord(cmod0), cmod0)
            )
            cmodw = xa_air_m4b_worker_cmod(cmodp, prof)
            id0 = xa_cmod_xcmid(cmodp)
            bclo_arg = (None if al_truthy(pre_jit_p) else sym("raw"))
            target = xa_air_ra_target_x64()
            pure_clo = xa_air_l_cmod_pure_clo_p(cmod0, True)
            nchunks = xa_air_choose_nchunks(xa_list_len(defs), pre_jit_p)
            o1_par_p = (
                al_bool((not al_truthy(xa_cmod_o2_p(cmod0)))) and
                (al_bool((sb is None)) and (al_bool((no_inl is None)) and al_bool((not al_truthy(pre_jit_p)))))
            )
            o1_prep = (
                xa_air_m4b_o1_par_prep(cmod0, fn_sigs, defs, top_defs, top_fn, pure_clo, nchunks)
                if al_truthy(o1_par_p)
                else None
            )
            u_chunks = (
                xa_air_lpt_partition(xa_air_weight_defs_loop(defs, None), nchunks)
                if (o1_prep is None)
                else nth(0, o1_prep)
            )
            has_rc = (nth(1, o1_prep) if (not (o1_prep is None)) else None)
            o1_std_ctx = (
                [nth(2, o1_prep), nth(3, o1_prep), nth(4, o1_prep), None, None]
                if ((not (o1_prep is None)) and (al_len(nth(2, o1_prep)) > 0))
                else None
            )
            o1_rmv_ctx = (
                [nth(2, o1_prep), nth(3, o1_prep), nth(4, o1_prep), True, nth(5, o1_prep)]
                if al_truthy(has_rc)
                else None
            )
            wopts = (
                [pre_jit_p, prof, inline_p, pure_clo, bclo_arg, target]
                if (o1_std_ctx is None)
                else [pre_jit_p, prof, inline_p, pure_clo, bclo_arg, target, o1_std_ctx]
            )
            wopts_rc = (
                wopts
                if (o1_rmv_ctx is None)
                else [pre_jit_p, prof, inline_p, pure_clo, bclo_arg, target, o1_rmv_ctx]
            )
            k_user = xa_list_len(u_chunks)
            if al_truthy(pre_jit_p):
                u_tasks = xa_air_m4b_mk_def_tasks(u_chunks, 0, id0, cmodw, fn_sigs, fn_lbl_map0, top_fn, wopts, sym("def"), None)
                top_task = (
                    None
                    if (top_defs is None)
                    else cons(
                        sym("def"),
                        [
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
                )
                return xa_air_m4b_finish_unified_jit(cmodp, top_fn, u_tasks, top_task, k_user, id0, chk)
            else:
                u_tasks = (
                    cons(
                        [0, (id0 + 10000000), 1000000, head(u_chunks), cmodw, fn_sigs, fn_lbl_map0, top_fn, wopts_rc],
                        xa_air_m4b_mk_def_tasks(tail(u_chunks), 1, id0, cmodw, fn_sigs, fn_lbl_map0, top_fn, wopts, None, None)
                    )
                    if al_truthy(has_rc)
                    else xa_air_m4b_mk_def_tasks(u_chunks, 0, id0, cmodw, fn_sigs, fn_lbl_map0, top_fn, wopts, None, None)
                )
                has_top = al_bool((not (top_defs is None)))
                all_tasks = xa_air_list_to_vec(
                    (
                        xa_append_fast(
                            u_tasks,
                            [
                                [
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
                        if al_truthy(has_top)
                        else u_tasks
                    )
                )
                wave = xa_air_m4b_pmap_def_bclo(all_tasks, chk)
                raw_vec = head(wave)
                bclo_tbl = tail(wave)
                top_raw = (al_at(raw_vec, k_user) if al_truthy(has_top) else None)
                unp0 = xa_air_m4b_unpack_fused_loop(raw_vec, 0, k_user, None, pre_jit_p, {}, None, {}, None, 0)
                unp = (
                    unp0
                    if (top_raw is None)
                    else (
                        lambda t_unp:
                            (
                                lambda tj:
                                    (
                                        lambda tb:
                                            (
                                                lambda tr:
                                                    [nth(0, unp0), tj, tb, tr, nth(4, t_unp)]
                                            )((None if al_truthy(tj) else xa_append_fast(nth(3, t_unp), nth(3, unp0))))
                                    )((None if al_truthy(tj) else xa_air_m4b_merge_bclos(nth(2, t_unp), nth(2, unp0))))
                            )(nth(1, t_unp))
                    )(xa_air_m4b_unpack_fused_loop([top_raw], 0, 1, None, nth(1, unp0), {}, None, {}, None, nth(4, unp0)))
                )
                user_res_vec = nth(0, unp)
                top_cres = (None if (top_raw is None) else nth(0, top_raw))
                jit_chunks = nth(1, unp)
                chunk_bclos = (None if al_truthy(jit_chunks) else xa_air_m4b_filter_bclos(nth(2, unp), bclo_tbl, None))
                u_refs = nth(3, unp)
                qs_roots = xa_air_m4b_qs_roots(nth(4, unp))
                cmod_bclos = (None if al_truthy(jit_chunks) else xa_air_m4b_cmod_bclos_tbl(cmodp, bclo_tbl))
                bclo_refs0 = (None if al_truthy(jit_chunks) else xa_air_m4b_merge_bclos(chunk_bclos, cmod_bclos))
                uses_jit_p = (jit_chunks if al_truthy(jit_chunks) else xa_air_m4b_any_full_runtime_ref_p(bclo_refs0))
                jit_note_p = xa_air_m4b_jit_note_p(uses_jit_p, cmodp)
                cmod_rt0 = xa_cmod_upd(cmodp, _id, (id0 + ((k_user + 3) * 10000000)))
                s2 = xa_air_m4b_stage2_rt_prep_tbl(u_refs, cmod_rt0, uses_jit_p, bclo_refs0, qs_roots, jit_note_p, None, True, bclo_tbl)
                cmod0d = nth(0, s2)
                sst2 = nth(1, s2)
                bclo_refs = nth(2, s2)
                jit_syms = nth(3, s2)
                pos0 = head(sst2)
                pad0 = (xa_align32_pad(pos0) if al_truthy(xa_cmod_o2_p(cmod0d)) else 0)
                pos0a = al_wrap((pos0 + pad0))
                acc0a = xa_push_nops(pad0, nth(2, sst2))
                fpr = xa_par_merge_chunks_opts(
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
                    True
                )
                cmod1a = xa_cmod_upd(head(fpr), _code, None)
                cmod1 = (cmod1a if (top_cres is None) else xa_air_merge_chunk_cmod(top_cres, cmod1a))
                sst3 = tail(fpr)
                iq = xa_air_m4b_compile_init_program_qs(cmod1, top_fn, sst3)
                ipr = head(iq)
                modf = head(ipr)
                sstf0 = tail(ipr)
                sstf = (sstf0 if (top_cres is None) else xa_air_append_chunk_code(top_cres, 4194304, sstf0))
                bclo_refs_f = (
                    bclo_refs
                    if al_truthy(uses_jit_p)
                    else xa_air_m4b_merge_bclos(bclo_refs, xa_air_m4b_cmod_bclos_tbl(modf, bclo_tbl))
                )
                udata = xa_air_m4b_user_data_qs(modf, tail(iq))
                rtdata = xa_air_m4b_rt_data_for_live_tbl(bclo_refs_f, jit_syms, uses_jit_p, sstf, udata, bclo_tbl)
                return xa_dwarf_finish_elf(
                    modf,
                    sstf,
                    rtdata,
                    udata,
                    (("M4B_X64_" + "JIT_V01") if al_truthy(jit_note_p) else None)
                )
    elif al_truthy(wp_p):
        return xa_air_m4b_wproof_route(cmod0, top_fn, prof, chk)
    else:
        lr = xa_air_l_lower_mod_cmod_opts(cmod0, top_fn, ["module", True, None])
        hmod = (raise_err(tail(lr)) if al_truthy(xa_air_err_p(lr)) else tail(lr))
        return xa_air_m4b_finish_hmod_chk(cmod0, top_fn, prof, inline_p, no_inl, hmod, None, chk)

# Optimize the shared AIR-H module, then generate its runtime, user code, and ELF data.
def xa_air_m4b_finish_hmod(cmod0, top_fn, prof, inline_p, no_inl, hmod):
    return xa_air_m4b_finish_hmod_chk(cmod0, top_fn, prof, inline_p, no_inl, hmod, None, None)

# Verify the fully optimized module before emission and request post-RA checks for every user function.
def xa_air_m4b_finish_hmod_ir(cmod0, top_fn, prof, inline_p, no_inl, hmod, verify_ir):
    return xa_air_m4b_finish_hmod_chk(cmod0, top_fn, prof, inline_p, no_inl, hmod, verify_ir, None)

# Order-preserving small-module M4b backend overlapping `chk`, `bclo-tbl`, `kd-seeds`, and per-function AIR opt waves.
# local
def xa_air_m4b_finish_hmod_chk(cmod0, top_fn, prof, inline_p, no_inl, hmod, verify_ir, chk):
    fn_lbl_map0 = xa_air_build_fn_lbl_map(cmod0, top_fn)
    hfuncs0 = xa_air_mod_funcs(hmod)
    mod_data = xa_air_mod_data(hmod)
    data_map = xa_air_build_data_map_loop(mod_data, {})
    hfuncs1 = (
        xa_air_opt_h_inline_m4b_fns(hfuncs0, xa_air_opt_h_inline_build_data_kinds(mod_data, {}))
        if al_truthy(inline_p)
        else hfuncs0
    )
    hmod1 = (
        xa_air_mk_mod(xa_air_mod_name(hmod), mod_data, hfuncs1, xa_air_mod_attrs(hmod))
        if al_truthy(inline_p)
        else hmod
    )
    o0_p = al_eq(no_inl, sym("o0"))
    par_small = (
        al_bool((not al_truthy(o0_p))) and
        (
            al_bool((verify_ir is None)) and
            (al_bool((xa_cmod_sandbox_p(cmod0) is None)) and al_bool((xa_list_len(hfuncs1) >= 4)))
        )
    )
    opt_res = (
        xa_air_m4b_opt_hmod_par_small(hmod1, (inline_p if al_truthy(inline_p) else no_inl), xa_cmod_o2_p(cmod0), chk)
        if al_truthy(par_small)
        else (
            lambda _c:
                cons(xa_air_opt_compile_hmod_opts(o0_p, hmod1, (inline_p if al_truthy(inline_p) else no_inl)), None)
        )(xa_air_run_deferred_chk(chk))
    )
    lmod0 = head(opt_res)
    lfuncs0 = xa_air_mod_funcs(lmod0)
    fn_lbl_map = xa_air_reg_lifted_lams_loop(lfuncs0, fn_lbl_map0, 0)
    cmod0b = xa_air_preintern_data_loop(mod_data, xa_air_emit_lam_clos(lfuncs0, fn_lbl_map, top_fn, cmod0))
    lmod0b = (
        lmod0
        if (prof is None)
        else xa_air_mk_mod(
            xa_air_mod_name(lmod0),
            xa_air_mod_data(lmod0),
            xa_air_attach_prof_fids_loop(lfuncs0, xa_cmod_xcmfuns(cmod0b), top_fn, None),
            xa_air_mod_attrs(lmod0)
        )
    )
    bclo_tbl = (xa_air_rt_bclo_table() if (tail(opt_res) is None) else tail(opt_res))
    bclo_refs0 = xa_air_m4b_collect_bclo_refs_tbl(lmod0b, cmod0b, bclo_tbl)
    uses_jit_p = xa_air_m4b_mod_uses_jit_p(lmod0b, bclo_refs0)
    lmod = (
        xa_air_opt_no_sb2_mod(lmod0b)
        if ((not al_truthy(uses_jit_p)) and (xa_cmod_sandbox_p(cmod0b) is None))
        else lmod0b
    )
    _verify = (xa_air_m4b_verify_user(lmod) if al_truthy(verify_ir) else True)
    jit_note_p = xa_air_m4b_jit_note_p(uses_jit_p, cmod0b)
    s2 = xa_air_m4b_stage2_rt_opts_tbl(lmod, cmod0b, uses_jit_p, bclo_refs0, jit_note_p, bclo_tbl)
    cmod0d = nth(0, s2)
    sst2 = nth(1, s2)
    bclo_refs = nth(2, s2)
    jit_syms = nth(3, s2)
    ipr = (
        xa_air_m4b_stage3_verified(xa_air_mod_funcs(lmod), fn_lbl_map, data_map, cmod0d, top_fn, sst2)
        if al_truthy(verify_ir)
        else xa_air_m4b_stage3_compile(xa_air_mod_funcs(lmod), fn_lbl_map, data_map, cmod0d, top_fn, sst2)
    )
    modf = head(ipr)
    sstf = tail(ipr)
    bclo_refs_f = (
        bclo_refs
        if al_truthy(uses_jit_p)
        else xa_air_m4b_merge_bclos(bclo_refs, xa_air_m4b_cmod_bclos_tbl(modf, bclo_tbl))
    )
    udata = xa_build_user_data_pooled(modf)
    rtdata = xa_air_m4b_rt_data_for_live_tbl(bclo_refs_f, jit_syms, uses_jit_p, sstf, udata, bclo_tbl)
    return xa_dwarf_finish_elf(
        modf,
        sstf,
        rtdata,
        udata,
        (("M4B_X64_" + "JIT_V01") if al_truthy(jit_note_p) else None)
    )

# Emit checked functions and top-level initialization in the same order as the stock ELF path.
# Compile user AIR-L functions with the verified single-threaded IR pipeline, returning `(list modf sstf user-irs pre-init)`.
# local
def xa_air_m4b_stage3_verified_irs(funcs, fn_lbl_map, data_map, cmod, top_fn, sst):
    split = xa_air_split_top_fn(funcs, top_fn, xa_cmod_xcmfuns(cmod), None, None)
    tgt = xa_air_ra_target_x64()
    user = xa_obj_x64_compile_fns_td_ir(head(split), fn_lbl_map, data_map, cmod, tgt, None, True, None)
    top = xa_obj_x64_compile_fns_td_ir(tail(split), fn_lbl_map, data_map, head(user), tgt, None, True, None)
    init = xa_air_m4b_compile_init_program(head(top), top_fn, xa_air_stream_irs(tail(user), sst))
    return [
        head(init),
        xa_air_stream_irs(tail(top), tail(init)),
        xa_append_fast(tail(user), tail(top)),
        head(top)
    ]

# local
def xa_air_m4b_stage3_verified(funcs, fn_lbl_map, data_map, cmod, top_fn, sst):
    r = xa_air_m4b_stage3_verified_irs(funcs, fn_lbl_map, data_map, cmod, top_fn, sst)
    return cons(nth(0, r), nth(1, r))

# A distinct native ELF entry prevents older compilers from silently accepting a verified build request.
# !caps: (!jit !io !fs-ro !try)
def xa_compile_air_elf_verified(forms, caps_str, shk, prof, pure, o2, contracts, trace_fn, a64, dbg):
    if (xa_cli_verify_ir_p() is None):
        raise RuntimeError("Missing --verify-ir for the verified ELF entry")
    elif (al_truthy(a64) and al_truthy(dbg)):
        return xa_compile_air_a64_elf_dbg(forms, caps_str, shk, prof, pure, o2, contracts, trace_fn, dbg)
    elif al_truthy(a64):
        return xa_be_a64_build_elf_from_air_opts(forms, caps_str, shk, prof, pure, o2, contracts, trace_fn)
    elif al_truthy(dbg):
        return xa_compile_air_m4b_elf_dbg(forms, caps_str, shk, prof, pure, o2, contracts, trace_fn, dbg)
    else:
        return xa_compile_air_m4b_elf_full_prof(forms, caps_str, shk, prof, pure, o2, contracts, trace_fn)

# Default-option M4b build (no profiling, contracts, or tracing).
# !caps: (!jit !io !try)
def xa_compile_air_m4b_elf_full(forms, caps_str, shk, pure, o2):
    return xa_compile_air_m4b_elf_full_prof(forms, caps_str, shk, None, pure, o2, None, None)

# Compile forms at `-O0` (fast dev compile: skips AIR-H/AIR-L optimization passes) into a packed M4b ELF64 binary.
# !caps: (!jit !io !try)
def xa_compile_air_m4b_elf_o0(forms):
    cmod = xa_air_prep_cmod_opts(forms, "all", True, None, True, None, None, None, True)
    top_fn = xa_air_pick_top_fn(xa_cmod_xcmfuns(cmod), 0)
    lr = xa_air_l_lower_mod_cmod_opts(cmod, top_fn, ["module", True, None])
    hmod = (raise_err(tail(lr)) if al_truthy(xa_air_err_p(lr)) else tail(lr))
    return xa_air_m4b_finish_hmod_chk(cmod, top_fn, None, None, sym("o0"), hmod, xa_cli_verify_ir_p(), None)

# Compile forms into a packed shaken M4b AIR-runtime ELF64 binary.
# !caps: (!jit !io !try)
def xa_compile_air_m4b_elf_packed(forms):
    return xa_compile_air_m4b_elf_full(forms, "all", True, True, None)

# Compile forms at `-O2` into a packed shaken M4b AIR-runtime ELF64 binary (the `alien -O2` build).
# !caps: (!jit !io !try)
def xa_compile_air_m4b_elf_o2(forms):
    return xa_compile_air_m4b_elf_full(forms, "all", True, True, True)

# Compile forms into a packed shaken M4b AIR-runtime ELF64 binary with runtime `requires`/`ensures` checks enabled.
# !caps: (!jit !io !try)
def xa_compile_air_m4b_elf_contracts(forms):
    return xa_compile_air_m4b_elf_full_prof(forms, "all", True, None, True, None, True, None)

# `-O2` twin of `xa-compile-air-m4b-elf-contracts` (runtime contract checks on the `-O2` build).
# !caps: (!jit !io !try)
def xa_compile_air_m4b_elf_contracts_o2(forms):
    return xa_compile_air_m4b_elf_full_prof(forms, "all", True, None, True, True, True, None)

# Compile the trusted `tools/xa_eval_ext.aln` evaluator into a packed M4b ELF64 binary with the host actor stash ops
# (`__xa_recv_stash_take` / `__xa_recv_stash_put`) admitted; every other source keeps rejecting them.
# !caps: (!jit !io !try)
def xa_compile_air_m4b_elf_eval(forms):
    tc_mode = (True if al_truthy(xa_cli_no_typecheck_p()) else (sym("strict") if al_truthy(xa_cli_strict_types_p()) else None))
    return xa_compile_air_m4b_cmod_elf(xa_air_prep_cmod_core(
        forms,
        "all",
        True,
        None,
        True,
        None,
        None,
        None,
        True,
        tc_mode,
        None,
        True,
        None
    ), None)

# Compile forms into a hex-encoded M4b AIR-runtime ELF64 binary (string <= 32 MiB, or chunk list > 32 MiB).
# !caps: (!jit !io !try)
def xa_compile_air_m4b_elf(forms):
    packed = xa_compile_air_m4b_elf_packed(forms)
    return xa_chunks_to_hex_safe(tail(packed))

# Portable `--compile-daemon` prefix hook (looked up by name by `rt_cli_run_comp_daemon`): M4b builds need
# no prebuilt runtime prefix, so the cached per-daemon prefix is nil.
def xa_daemon_prefix():
    return None

# Portable `--compile-daemon` compile hook: build one packed, shaken M4b x86-64 ELF64 per request (the
# prefix is unused).
# !caps: (!jit !io !try)
def xa_daemon_compile(forms, _pfx):
    return xa_compile_air_m4b_elf_packed(forms)

# Resolve stub `(name . kind)` pairs against the final label table `tbl` into `(name kind start-va nil)`.
# local
def xa_m4b_img_stubs(pairs, tbl, acc):
    if (pairs is None):
        return acc
    else:
        nm = head(head(pairs))
        va = xa_lbl_get_val(nm, tbl)
        return xa_m4b_img_stubs(tail(pairs), tbl, (cons([nm, sym("stub"), va, None], acc) if numberp(va) else acc))

# Resolve linked runtime routine names in `[4194496, code-end-va)` against `tbl` and the whole-runtime `fpre` table.
# local
def xa_m4b_img_rts(rnames, fpre, tbl, code_end_va, seen, acc):
    if (rnames is None):
        return acc
    else:
        nm = head(rnames)
        va = xa_lbl_get_val(nm, tbl)
        if (numberp(va) and (va >= 4194496) and (va < code_end_va) and (not (nm in seen))):
            return xa_m4b_img_rts(tail(rnames), fpre, tbl, code_end_va, map_put(seen, nm, True), cons([nm, sym("rt"), va, al_bool((not (xa_sb_get_val(nm, fpre) is None)))], acc))
        else:
            return xa_m4b_img_rts(tail(rnames), fpre, tbl, code_end_va, seen, acc)

# Resolve user AIR-L functions against `fn-lbl-map` and `tbl` into `(lbl 'user start-va air-name)`.
# local
def xa_m4b_img_users(lfuncs, fn_lbl_map, tbl, seen, acc):
    if (lfuncs is None):
        return acc
    else:
        nm = xa_air_fn_name(head(lfuncs))
        ent = fn_lbl_map.get(nm)
        lbl = (head(ent) if pairp(ent) else None)
        va = (xa_lbl_get_val(lbl, tbl) if stringp(lbl) else None)
        if (numberp(va) and (not (lbl in seen))):
            return xa_m4b_img_users(tail(lfuncs), fn_lbl_map, tbl, map_put(seen, lbl, True), cons([lbl, sym("user"), va, nm], acc))
        else:
            return xa_m4b_img_users(tail(lfuncs), fn_lbl_map, tbl, seen, acc)

# Collect all top-level tiled items (stubs, runtime routines, user functions, `xa_init_program`) for `(rt-air-v1 ...)`.
# local
def xa_m4b_img_collect_items(tramp_ir, stub_ir, rt_kept_map, lfuncs, fn_lbl_map, fpre, tbl, code_end_va):
    s0 = xa_m4b_ir_top_labels(tramp_ir, sym("stub"), {}, None)
    s1 = xa_m4b_ir_top_labels(stub_ir, sym("stub"), head(s0), tail(s0))
    s2 = (
        cons(cons("xa_init_program", sym("stub")), tail(s1))
        if numberp(xa_lbl_get_val("xa_init_program", tbl))
        else tail(s1)
    )
    seen1 = map_put(head(s1), "xa_init_program", True)
    a0 = xa_m4b_img_stubs(s2, tbl, None)
    rnames = (None if (rt_kept_map is None) else map_keys(rt_kept_map))
    a1 = xa_m4b_img_rts(rnames, fpre, tbl, code_end_va, seen1, a0)
    return xa_m4b_img_users(lfuncs, fn_lbl_map, tbl, seen1, a1)

# Compile `forms` to a verified production M4b x86-64 ELF at `elf-path` and write its matching `(rt-air-v1 ...)`
# AIR-H/AIR-L/MIR verification dump to `dump-path` for offline `alien-ir-verify --image` verification.
# !caps: (!fs-rw !jit !io !try)
def xa_dump_air_m4b_image_to(forms, elf_path, dump_path, o2):
    cmod0 = xa_xao_cmod_fp_contract(xa_air_prep_cmod_opts(forms, "all", True, None, True, o2, None, None, True))
    top_fn = xa_air_pick_top_fn(xa_cmod_xcmfuns(cmod0), 0)
    fn_lbl_map0 = xa_air_build_fn_lbl_map(cmod0, top_fn)
    lr = xa_air_l_lower_mod_cmod_opts(cmod0, top_fn, ["module", True, None])
    hmod = (raise_err(tail(lr)) if al_truthy(xa_air_err_p(lr)) else tail(lr))
    mod_data = xa_air_mod_data(hmod)
    data_map = xa_air_build_data_map_loop(mod_data, {})
    lmod = xa_air_opt_compile_hmod(None, hmod)
    lfuncs = xa_air_mod_funcs(lmod)
    fn_lbl_map = xa_air_reg_lifted_lams_loop(lfuncs, fn_lbl_map0, 0)
    cmod0b = xa_air_preintern_data_loop(mod_data, xa_air_emit_lam_clos(lfuncs, fn_lbl_map, top_fn, cmod0))
    _verify = xa_air_m4b_verify_user(lmod)
    bclo_refs0 = xa_air_rt_collect_bclo_refs(lmod, cmod0b)
    bclo_tbl = xa_air_rt_bclo_table()
    index = xa_comp_tmpl_index(xa_air_m4b_tmpl_texts())
    u_refs = xa_air_rt_shake_scan_mod_fns(lfuncs, None)
    q_roots = xa_air_m4b_mod_init_roots(lfuncs, mod_data)
    raw = xa_air_m4b_select_rt_raw_prep(u_refs, cmod0b, None, bclo_refs0, q_roots, bclo_tbl, index, None, True)
    cli_main_p = xa_air_m4b_main_export_p(cmod0b)
    tramp_ir = xa_air_m4b_trampoline_ir_mask((xa_air_m4b_tramp_mask_from_kept(cli_main_p, nth(4, raw), u_refs, bclo_refs0) | (8192 if al_truthy(o2) else 0)))
    stub_ir = xa_air_m4b_nonjit_stubs_ir(nth(4, raw))
    sst1a = xa_stream_add_ir(tramp_ir, 4194304, xa_stream_new(xa_elf_code_off(), None))
    sst1 = (sst1a if (stub_ir is None) else xa_stream_add_ir(stub_ir, 4194304, sst1a))
    rpr = xa_air_par_lower_compile_rt(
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
    )
    sst2a = nth(1, rpr)
    sst2 = [head(sst2a), xa_m4b_apply_zero_stub_lbls(xa_air_rt_zero_stub_alts(), nth(1, sst2a)), nth(2, sst2a)]
    bclo_refs = (
        xa_air_m4b_merge_bclos(bclo_refs0, xa_air_rt_bclo_refs_from_lists(nth(2, rpr), head(nth(5, raw))))
        if pairp(nth(5, raw))
        else xa_air_m4b_merge_bclos(
            bclo_refs0,
            xa_air_rt_bclo_refs_from_fn_lists(nth(2, rpr), nth(0, raw), None, bclo_tbl)
        )
    )
    ipr3 = xa_air_m4b_stage3_verified_irs(lfuncs, fn_lbl_map, data_map, nth(0, rpr), top_fn, sst2)
    modf = nth(0, ipr3)
    sstf = nth(1, ipr3)
    user_irs = nth(2, ipr3)
    pre_init = nth(3, ipr3)
    init_quos = reverse(xa_cmod_xcmquos(pre_init))
    init_args = [
        xa_cmod_xcmid(pre_init),
        top_fn,
        al_bool((not (xa_cmod_xcmtops(pre_init) is None))),
        reverse(xa_cmod_xcmsymord(pre_init)),
        reverse(xa_cmod_xcmbigord(pre_init)),
        (None if (init_quos is None) else reverse(xa_cmod_xcmstrord(pre_init))),
        init_quos
    ]
    jtbl_m = xa_m4b_jtbls_to_map(xa_dump_air_mir_extract_jtbls(xa_cmod_xcmdata(modf), None, None, {}, None), {})
    bclo_refs_f = xa_air_m4b_merge_bclos(bclo_refs, xa_air_rt_collect_bclo_refs(None, modf))
    udata = xa_build_user_data_pooled(modf)
    rtdata = xa_air_m4b_rt_data_for_live(bclo_refs_f, None, None, sstf, udata)
    bsssize = 0
    parts = xa_stream_finish_elf_parts(sstf, rtdata, udata, bsssize, None)
    elf_bytes = xa_chunks_to_bytes(tail(al_at(parts, 0)))
    _welf = xa_obj_write_file(elf_path, elf_bytes)
    tbl3 = al_at(parts, 1)
    fpre = xa_be_x64_fpx_user_table()
    raw_items = xa_m4b_img_collect_items(tramp_ir, stub_ir, nth(4, raw), lfuncs, fn_lbl_map, fpre, tbl3, al_wrap((4194304 + al_at(parts, 2))))
    core_roots = xa_air_rt_compact_core_roots()
    err_roots = xa_air_m4b_tmpl_err_roots(core_roots, None)
    ctx = [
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
    ]
    smir = xa_m4b_fmt_user_mir_irs(
        user_irs,
        lfuncs,
        fn_lbl_map,
        jtbl_m,
        xa_cmod_xcmdata(modf),
        cons("(\n", None)
    )
    dump = xa_cat5(
        xa_cat5(
            "(",
            xa_be_x64_mir_dump_root(),
            (" \"air-m4b-o2\"" if al_truthy(o2) else " \"air-m4b\""),
            "\n",
            xa_air_print_mod(hmod)
        ),
        "\n",
        xa_air_print_mod(lmod),
        "\n",
        xa_cat3(smir, xa_be_x64_mir_dump_rt_air(ctx), ")\n")
    )
    write_file(dump_path, dump)
    return "OK"

# Match `(l.and (l.shl x 3) (i 8*m))` with `0 <= 8*m <= 0x7ffffff8` and `x : i64`, returning `(list 'and-shl3 x m)` or nil.
def xa_air_opt_l_match_and_shl3(a0, a1, ca, cb, def_m, valtbl):
    vop = (a0 if ((not (cb is None)) and al_eq(xa_air_v_op_tag(a0), sym("var"))) else (a1 if ((not (ca is None)) and al_eq(xa_air_v_op_tag(a1), sym("var"))) else None))
    kv = (tail(cb) if ((not (cb is None)) and al_eq(xa_air_v_op_tag(a0), sym("var"))) else (tail(ca) if ((not (ca is None)) and al_eq(xa_air_v_op_tag(a1), sym("var"))) else None))
    d = (None if (vop is None) else def_m.get(xa_air_v_op_arg1(vop)))
    if (pairp(d) and
        al_eq(head(d), sym("shl")) and
        al_num_eq(nth(2, d), 3) and
        numberp(kv) and
        (not f64p(kv)) and
        (kv >= 0) and
        (kv <= 2147483640) and
        al_num_eq((kv % 8), 0) and
        al_equal(str(xa_air_v_op_type(nth(1, d), valtbl)), "i64")):
        return [sym("and-shl3"), nth(1, d), (kv >> 3)]
    else:
        return None

# Match `(l.eq/l.ne v 0)` where `v` was defined by `(l.and (l.shl x 3) (i 8*m))`, returning `(list x m)` or nil.
def xa_air_opt_l_match_cmp_and_shl3(opstr, a0, a1, ca, cb, def_m):
    if (al_equal(opstr, "l.eq") or al_equal(opstr, "l.ne")):
        vop = (a0 if ((not (cb is None)) and al_num_eq(tail(cb), 0) and al_eq(xa_air_v_op_tag(a0), sym("var"))) else (a1 if ((not (ca is None)) and al_num_eq(tail(ca), 0) and al_eq(xa_air_v_op_tag(a1), sym("var"))) else None))
        d = (None if (vop is None) else def_m.get(xa_air_v_op_arg1(vop)))
        if (pairp(d) and al_eq(head(d), sym("and-shl3"))):
            return [nth(1, d), nth(2, d)]
        else:
            return None
    else:
        return None

# Resolves an AIR-L i64 operand to a known integer constant from `'imm-i`, intra-block `ci64-m`, or a cross-block
# SSA `(l.add (imm-i k) (imm-i 0))` constant definition (valid everywhere in SSA scope).
def xa_air_opt_l_op_const_i64_x(opnd, ci64_m, valtbl, blocks):
    c0 = xa_air_opt_l_op_const_i64(opnd, ci64_m)
    if (not (c0 is None)):
        return c0
    elif (al_eq(xa_air_v_op_tag(opnd), sym("var")) and (not (valtbl is None)) and (not (blocks is None))):
        site = xa_air_opt_licm_site(xa_air_v_op_arg1(opnd), valtbl, blocks)
        dins = (None if (site is None) else nth(1, site))
        if ((not (dins is None)) and al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(dins)), "l.add")):
            da = xa_air_inst_args(dins)
            if (pairp(da) and
                pairp(tail(da)) and
                (tail(tail(da)) is None) and
                al_eq(xa_air_v_op_tag(nth(0, da)), sym("imm-i")) and
                al_eq(xa_air_v_op_tag(nth(1, da)), sym("imm-i")) and
                al_num_eq(xa_air_v_op_arg1(nth(1, da)), 0)):
                return cons(True, xa_air_v_op_arg1(nth(0, da)))
            else:
                return None
        else:
            return None
    else:
        return None

# Folds trivial zero-operand `l.{add,sub,mul}.ovf` identities (never overflows) and propagates `tag0`.
def xa_air_opt_l_sr_overflow(insts: list[Any], i: int, n: int, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, ext1, tmp_id, acc, chg, acc_keep, nchg_keep, opstr, args, d0, dsts, ins, fit61_m, alloc_m, fstore1):
    a0 = nth(0, args)
    a1 = nth(1, args)
    ca = xa_air_opt_l_op_const_i64_x(a0, ci64_m, valtbl, blocks)
    cb = xa_air_opt_l_op_const_i64_x(a1, ci64_m, valtbl, blocks)
    d1 = (xa_air_v_dst_name(nth(1, dsts)) if (pairp(dsts) and pairp(tail(dsts))) else None)
    is_mul0 = (
        al_bool((not (d1 is None))) and
        (
            al_equal(opstr, "l.mul.ovf") and
            (
                (al_bool((not (ca is None))) and al_bool(al_num_eq(tail(ca), 0))) or
                (al_bool((not (cb is None))) and al_bool(al_num_eq(tail(cb), 0)))
            )
        )
    )
    add0_op = (None if (d1 is None) else (a1 if (al_equal(opstr, "l.add.ovf") and (not (ca is None)) and al_num_eq(tail(ca), 0)) else (a0 if ((al_equal(opstr, "l.add.ovf") or al_equal(opstr, "l.sub.ovf")) and
        (not (cb is None)) and
        al_num_eq(tail(cb), 0)) else None)))
    if al_truthy(is_mul0):
        return xa_air_opt_l_sr_insts(
            insts,
            al_wrap((i + 1)),
            n,
            valtbl,
            blocks,
            map_put(tag0_m, d0, True),
            map_put(ci64_m, d0, 0),
            map_put(cb1_m, d1, sym("false")),
            not_b1_m,
            def_m,
            map_put(subst, d0, [sym("imm-i"), 0]),
            [map_put(fit61_m, d0, True), alloc_m, fstore1],
            tmp_id,
            xa_air_opt_l_sr_acc(insts, i, ins, acc, chg, True),
            True
        )
    elif (not (add0_op is None)):
        cr = xa_air_opt_l_copy_to_op(d0, add0_op, "i64", valtbl, tag0_m, ci64_m, def_m, fit61_m, subst)
        return xa_air_opt_l_sr_insts(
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
            [nth(4, cr), alloc_m, fstore1],
            tmp_id,
            xa_air_opt_l_sr_acc(insts, i, ins, acc, chg, True),
            True
        )
    else:
        t0_a = xa_air_opt_l_op_tag0_p(a0, tag0_m)
        t0_b = xa_air_opt_l_op_tag0_p(a1, tag0_m)
        is_t0 = (
            (t0_a if al_truthy(t0_a) else t0_b)
            if al_equal(opstr, "l.mul.ovf")
            else (t0_b if al_truthy(t0_a) else None)
        )
        ntag0 = (map_put(tag0_m, d0, True) if al_truthy(is_t0) else tag0_m)
        return xa_air_opt_l_sr_insts(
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

# True when operand `opnd` is an immediate or a variable defined in a different block than `dst-nm` (LICM candidate).
def xa_air_opt_l_diff_blk_p(opnd, dst_nm, valtbl):
    tg = xa_air_v_op_tag(opnd)
    if al_eq(tg, sym("imm-i")):
        return True
    elif (not al_eq(tg, sym("var"))):
        return None
    else:
        de = (None if (valtbl is None) else valtbl.get(dst_nm))
        oe = (None if (valtbl is None) else valtbl.get(xa_air_v_op_arg1(opnd)))
        return (
            pairp(de) and
            (
                pairp(oe) and
                (
                    numberp(nth(3, de)) and
                    (numberp(nth(3, oe)) and al_bool((not al_num_eq(nth(3, de), nth(3, oe)))))
                )
            )
        )

# True when `opnd` is an `l.sar(l.select)` arm eligible for shift distribution (immediate, outer-block var, or
# `(l.val.bits x)` where `x` lives in an outer block, so CSE + LICM hoist the distributed shifts out of loops).
def xa_air_opt_l_sar_sel_arm_p(opnd, dst_nm, def_m, valtbl):
    if al_truthy(xa_air_opt_l_diff_blk_p(opnd, dst_nm, valtbl)):
        return True
    elif al_eq(xa_air_v_op_tag(opnd), sym("var")):
        d = def_m.get(xa_air_v_op_arg1(opnd))
        return (
            (
                xa_air_opt_l_diff_blk_p(nth(1, d), dst_nm, valtbl)
                if al_eq(head(d), sym("val-bits"))
                else None
            )
            if pairp(d)
            else None
        )
    else:
        return None

# Extracts the unwrapped tag0 `i64` operand `w` when `opnd` is a var defined by `(l.fix.word w)` with `w` tag0, else nil.
def xa_air_opt_l_fixword_tag0(opnd, def_m, tag0_m):
    if (not al_eq(xa_air_v_op_tag(opnd), sym("var"))):
        return None
    else:
        d = def_m.get(xa_air_v_op_arg1(opnd))
        if (pairp(d) and
            al_eq(head(d), sym("fix-word")) and
            al_truthy(xa_air_opt_l_op_tag0_p(nth(1, d), tag0_m))):
            return nth(1, d)
        else:
            return None

# Extracts exact singleton integer `(range k k)` from a fact list when `k` fits a 61-bit fixnum, else nil.
def xa_air_opt_l_range_singleton(fs):
    if (fs is None):
        return None
    elif (pairp(head(fs)) and
        al_equal(str(head(head(fs))), "range") and
        pairp(tail(head(fs))) and
        pairp(tail(tail(head(fs)))) and
        al_truthy((
            lambda lo, hi:
                (
                    (
                        (
                            ((xa_air_l_fixnum_fits(lo) if al_num_eq(lo, hi) else None) if (not f64p(hi)) else None)
                            if numberp(hi)
                            else None
                        )
                        if (not f64p(lo))
                        else None
                    )
                    if numberp(lo)
                    else None
                )
        )(nth(1, head(fs)), nth(2, head(fs))))):
        return nth(1, head(fs))
    else:
        return xa_air_opt_l_range_singleton(tail(fs))

# Extracts fixnum constant `k` when `opnd` is a `var` defined (possibly cross-block) by `(h.const (imm-i k))`, else nil.
def xa_air_opt_l_hconst_fix(opnd, valtbl, blocks):
    if (not (al_eq(xa_air_v_op_tag(opnd), sym("var")) and (not (valtbl is None)) and (not (blocks is None)))):
        return None
    else:
        site = xa_air_opt_licm_site(xa_air_v_op_arg1(opnd), valtbl, blocks)
        dins = (None if (site is None) else nth(1, site))
        if ((not (dins is None)) and al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(dins)), "h.const")):
            da = xa_air_inst_args(dins)
            if (pairp(da) and
                al_eq(xa_air_v_op_tag(head(da)), sym("imm-i")) and
                al_truthy(xa_air_l_fixnum_fits(xa_air_v_op_arg1(head(da))))):
                return xa_air_v_op_arg1(head(da))
            else:
                return None
        else:
            return None

# Entry IV value B0 at the dispatch block: constant preheader fixnum word when known, else raw bits of entry operand.
def xa_air_opt_loop_b0_lp(lp, iv, dk, ms, fx):
    a0 = dk[2].get(iv[1])
    if al_truthy(iv[2]):
        kw = xa_air_opt_loop_pre_b0_imm(lp, iv, fx)
        if (kw is None):
            return xa_air_opt_loop_emit(ms, "lv_b0", "i64", "l.val.bits", [a0], fx)
        else:
            return cons([sym("imm-i"), kw], ms)
    else:
        return cons(a0, ms)

# Return the 0-based index of parameter named `pnm` in `ps`, or -1 if absent.
# local
def xa_air_opt_loop_b0_pidx(ps, pnm, idx: int):
    if (ps is None):
        return -1
    elif al_equal(xa_air_v_param_name(head(ps)), pnm):
        return idx
    else:
        return xa_air_opt_loop_b0_pidx(tail(ps), pnm, al_wrap((idx + 1)))

# Resolve constant tagged fixnum word `(* k 8)` from the loop preheader's edge argument for a tagged IV, else nil.
def xa_air_opt_loop_pre_b0_imm(lp, iv, fx):
    hblk = al_vec_ref(fx[0], lp[0])
    pidx = xa_air_opt_loop_b0_pidx(xa_air_blk_params(hblk), iv[1], 0)
    pblk = al_vec_ref(fx[0], lp[4])
    term = xa_air_blk_term(pblk)
    targs = (None if (term is None) else xa_air_term_args(term))
    hnm = lp[5]
    eop = (None if (pidx < 0) else xa_air_opt_loop_find_edge_arg(targs, hnm, pidx))
    if (eop is None):
        return None
    else:
        kv0 = xa_air_opt_l_hconst_fix(eop, fx[2], fx[0])
        kv = (kv0 if (not (kv0 is None)) else (xa_air_opt_l_range_singleton(xa_air_v_val_facts(xa_air_v_op_arg1(eop), fx[2])) if (al_eq(xa_air_v_op_tag(eop), sym("var")) and
            al_truthy(xa_air_opt_l_val_has_fix_p(eop, fx[2], fx[0]))) else None))
        if (kv is None):
            return None
        else:
            return (kv * 8)

# Find the `idx`-th argument on the first `blk-ref` in `ops` targeting `hnm`, else nil.
# local
def xa_air_opt_loop_find_edge_arg(ops, hnm, idx: int):
    if (ops is None):
        return None
    elif (pairp(head(ops)) and
        al_eq(head(head(ops)), sym("blk-ref")) and
        al_equal(nth(1, head(ops)), hnm)):
        ea = nth(2, head(ops))
        if (idx < xa_list_len(ea)):
            return nth(idx, ea)
        else:
            return None
    elif (pairp(head(ops)) and al_eq(head(head(ops)), sym("sw-arm"))):
        return xa_air_opt_loop_find_edge_arg(cons(nth(2, head(ops)), tail(ops)), hnm, idx)
    else:
        return xa_air_opt_loop_find_edge_arg(tail(ops), hnm, idx)

# True when AIR-L instruction `ins` is strictly read-only and no-alloc/no-GC/no-call (eligible for PTW pure leaf).
# local
def xa_air_ptw_leaf_inst_ok_p(ins):
    op = xa_air_pwf_op(ins)
    if (al_equal(op, "l.store") or al_equal(op, "l.storex")):
        return None
    elif (al_truthy(xa_air_pwf_safe_inst_p(ins)) or al_truthy(xa_air_ptw_ovf_alu_p(op))):
        return True
    elif al_equal(op, "call.rt"):
        rtn = xa_air_v_callee_name(xa_air_inst_args(ins))
        return al_or(xa_air_ptw_trap_rt_p(rtn), lambda: xa_air_ptw_ro_rt_p(rtn))
    else:
        return None

# Scan AIR-L instructions `i..n-1` verifying every instruction satisfies `xa-air-ptw-leaf-inst-ok-p`.
# local
def xa_air_ptw_leaf_insts_ok_p(insts, i, n):
    if (i >= n):
        return True
    elif (not al_truthy(xa_air_ptw_leaf_inst_ok_p(xa_air_v_inst_at(insts, i)))):
        return None
    else:
        return xa_air_ptw_leaf_insts_ok_p(insts, al_wrap((i + 1)), n)

# Scan AIR-L blocks `b..nb-1` verifying zero handlers, zero calls/tailcalls, and strictly read-only leaf instructions.
# local
def xa_air_ptw_leaf_blks_ok_p(blocks, b, nb):
    if (b >= nb):
        return True
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        term = xa_air_blk_term(blk)
        top = ("" if (term is None) else str(xa_air_term_op(term)))
        if ((not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))) and
            (al_equal(top, "jump") or
                al_equal(top, "br") or
                al_equal(top, "switch") or
                al_equal(top, "ret") or
                al_equal(top, "trap") or
                al_equal(top, "unreachable")) and
            al_truthy(xa_air_ptw_leaf_insts_ok_p(insts, 0, xa_air_v_ninsts(insts)))):
            return xa_air_ptw_leaf_blks_ok_p(blocks, al_wrap((b + 1)), nb)
        else:
            return None

# Collect finalized AIR-L pure read-only `nogc` leaf functions that PTW candidates may call without losing writability.
def xa_air_ptw_collect_leafs(fns, acc):
    if (fns is None):
        return acc
    else:
        fn = head(fns)
        nm = xa_air_fn_name(fn)
        at = xa_air_fn_attrs(fn)
        blks = xa_air_fn_blocks(fn)
        nb = (al_len(blks) if vecp(blks) else 0)
        ok = (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        xa_air_ptw_leaf_blks_ok_p(blks, 0, nb)
                                        if (not al_truthy(xa_air_v_has_attr_p(at, "trace")))
                                        else None
                                    )
                                    if (not al_truthy(xa_air_v_has_attr_p(at, "prof-fid")))
                                    else None
                                )
                                if (not al_truthy(xa_air_v_has_attr_p(at, "prof-id")))
                                else None
                            )
                            if (not al_truthy(xa_air_v_has_attr_p(at, "wproof-calls")))
                            else None
                        )
                        if (not al_truthy(xa_air_v_has_attr_p(at, "ffi-export")))
                        else None
                    )
                    if (not al_truthy(xa_air_v_has_attr_p(at, "acr-preempt")))
                    else None
                )
                if (not al_truthy(xa_air_v_has_attr_p(at, "entry")))
                else None
            )
            if (nb >= 1)
            else None
        )
        return xa_air_ptw_collect_leafs(tail(fns), (map_put(acc, nm, True) if al_truthy(ok) else acc))

# Record constant-fixnum or `'vary` call arguments for non-self calls in AIR-H instructions `i..n-1`.
# local
def xa_air_pwf_ptw_ca_args(cn, args, idx, cfix, cam):
    if (args is None):
        return cam
    else:
        a = head(args)
        tg = xa_air_v_op_tag(a)
        kv = (cons(True, xa_air_v_op_arg1(a)) if (al_eq(tg, sym("imm-i")) and al_truthy(xa_air_l_fixnum_fits(xa_air_v_op_arg1(a)))) else (cfix.get(xa_air_v_op_arg1(a)) if al_eq(tg, sym("var")) else None))
        key = (cn + ("#" + str(idx)))
        prev = cam.get(key)
        nv = (sym("vary") if al_eq(prev, sym("vary")) else (sym("vary") if (kv is None) else (kv if (prev is None) else (prev if (pairp(prev) and al_num_eq(tail(prev), tail(kv))) else sym("vary")))))
        return xa_air_pwf_ptw_ca_args(cn, tail(args), al_wrap((idx + 1)), cfix, map_put(cam, key, nv))

# Mark any `imm-sym` appearing in operand list `ops` (including nested `blk-ref` / `sw-arm` operands) as escaped.
# local
def xa_air_pwf_ptw_esc_ops(ops, esc):
    if (ops is None):
        return esc
    else:
        a = head(ops)
        tg = xa_air_v_op_tag(a)
        if al_eq(tg, sym("imm-sym")):
            return xa_air_pwf_ptw_esc_ops(tail(ops), map_put(esc, str(xa_air_v_op_arg1(a)), True))
        elif al_eq(tg, sym("blk-ref")):
            return xa_air_pwf_ptw_esc_ops(xa_append_fast(nth(2, a), tail(ops)), esc)
        elif (pairp(a) and al_eq(head(a), sym("sw-arm"))):
            return xa_air_pwf_ptw_esc_ops(cons(nth(2, a), tail(ops)), esc)
        else:
            return xa_air_pwf_ptw_esc_ops(tail(ops), esc)

# Scan AIR-H instructions `i..n-1` of `caller`, tracking same-block `h.const` fixnums, escaping sym refs, and call args.
# local
def xa_air_pwf_ptw_ca_insts(insts, i, n, caller, cfix, esc, cam):
    if (i >= n):
        return [cfix, esc, cam]
    else:
        ins = xa_air_v_inst_at(insts, i)
        op = xa_air_pwf_op(ins)
        args = xa_air_inst_args(ins)
        dst = xa_air_pwf_dst(ins)
        if (al_equal(op, "h.const") and
            (not (dst is None)) and
            pairp(args) and
            al_eq(xa_air_v_op_tag(head(args)), sym("imm-i")) and
            al_truthy(xa_air_l_fixnum_fits(xa_air_v_op_arg1(head(args))))):
            return xa_air_pwf_ptw_ca_insts(insts, al_wrap((i + 1)), n, caller, map_put(cfix, dst, cons(True, xa_air_v_op_arg1(head(args)))), esc, cam)
        elif al_equal(op, "h.clo.new"):
            return xa_air_pwf_ptw_ca_insts(insts, al_wrap((i + 1)), n, caller, cfix, xa_air_pwf_ptw_esc_ops(args, esc), cam)
        elif al_truthy(xa_air_v_call_op_p(op)):
            cn = xa_air_v_callee_name(args)
            if stringp(cn):
                e1 = xa_air_pwf_ptw_esc_ops(tail(args), (map_put(esc, cn, True) if al_equal(cn, caller) else esc))
                c1 = xa_air_pwf_ptw_ca_args(cn, tail(args), 0, cfix, cam)
                return xa_air_pwf_ptw_ca_insts(insts, al_wrap((i + 1)), n, caller, cfix, e1, c1)
            else:
                return xa_air_pwf_ptw_ca_insts(insts, al_wrap((i + 1)), n, caller, cfix, xa_air_pwf_ptw_esc_ops(args, esc), cam)
        else:
            return xa_air_pwf_ptw_ca_insts(insts, al_wrap((i + 1)), n, caller, cfix, xa_air_pwf_ptw_esc_ops(args, esc), cam)

# Scan AIR-H blocks `b..nb-1` of `caller` for escaping refs and constant-fixnum call arguments (ignoring self-tailcalls).
# Threads SSA `cfix` across blocks so constant fixnums defined in dominating blocks resolve at downstream call sites.
# local
def xa_air_pwf_ptw_ca_blks(blks, b, nb, caller, cfix, esc, cam):
    if (b >= nb):
        return cons(esc, cam)
    else:
        blk = al_vec_ref(blks, b)
        ins = xa_air_blk_insts(blk)
        r = xa_air_pwf_ptw_ca_insts(ins, 0, xa_air_v_ninsts(ins), caller, cfix, esc, cam)
        term = xa_air_blk_term(blk)
        top = ("" if (term is None) else str(xa_air_term_op(term)))
        targs = (None if (term is None) else xa_air_term_args(term))
        is_tc = (al_equal(top, "tailcall") and pairp(targs))
        cn = (xa_air_v_callee_name(targs) if al_truthy(is_tc) else None)
        esc1 = xa_air_pwf_ptw_esc_ops((tail(targs) if (al_truthy(is_tc) and stringp(cn)) else targs), nth(1, r))
        cam1 = (
            xa_air_pwf_ptw_ca_args(cn, tail(targs), 0, nth(0, r), nth(2, r))
            if (stringp(cn) and (not al_equal(cn, caller)))
            else nth(2, r)
        )
        return xa_air_pwf_ptw_ca_blks(blks, al_wrap((b + 1)), nb, caller, nth(0, r), esc1, cam1)

# Pre-collect all `(h.const (imm-i k))` fixnum constants across all blocks of a function (SSA names are fn-unique).
# local
def xa_air_pwf_ptw_cfix_insts(insts, i, n, cfix):
    if (i >= n):
        return cfix
    else:
        ins = xa_air_v_inst_at(insts, i)
        dst = xa_air_pwf_dst(ins)
        args = xa_air_inst_args(ins)
        return xa_air_pwf_ptw_cfix_insts(insts, al_wrap((i + 1)), n, (
            map_put(cfix, dst, cons(True, xa_air_v_op_arg1(head(args))))
            if (al_equal(xa_air_pwf_op(ins), "h.const") and
                (not (dst is None)) and
                pairp(args) and
                al_eq(xa_air_v_op_tag(head(args)), sym("imm-i")) and
                al_truthy(xa_air_l_fixnum_fits(xa_air_v_op_arg1(head(args)))))
            else cfix
        ))

# Collect all `h.const` fixnum definitions across `blks[b..nb)`.
# local
def xa_air_pwf_ptw_cfix_blks(blks, b, nb, cfix):
    if (b >= nb):
        return cfix
    else:
        ins = xa_air_blk_insts(al_vec_ref(blks, b))
        return xa_air_pwf_ptw_cfix_blks(blks, al_wrap((b + 1)), nb, xa_air_pwf_ptw_cfix_insts(ins, 0, xa_air_v_ninsts(ins), cfix))

# Scan all module `hfuncs` building `(esc-map . const-arg-map)` for sound whole-module PTW entry `(range k k)` facts.
# Skips the redundant `cfix` pre-pass on single-block functions where forward SSA order already defines every `h.const` first.
def xa_air_pwf_ptw_scan_cargs(fns, esc, cam):
    if (fns is None):
        return cons(esc, cam)
    else:
        fn = head(fns)
        nm = xa_air_fn_name(fn)
        at = xa_air_fn_attrs(fn)
        bs = xa_air_fn_blocks(fn)
        nb = (al_len(bs) if vecp(bs) else 0)
        e0 = (
            map_put(esc, nm, True)
            if ((not al_truthy(xa_air_v_has_attr_p(at, "mod-local"))) or
                al_truthy(xa_air_v_has_attr_p(at, "entry")) or
                al_truthy(xa_air_v_has_attr_p(at, "ffi-export")))
            else esc
        )
        cf0 = ({} if (nb <= 1) else xa_air_pwf_ptw_cfix_blks(bs, 0, nb, {}))
        r = xa_air_pwf_ptw_ca_blks(bs, 0, nb, nm, cf0, e0, cam)
        return xa_air_pwf_ptw_scan_cargs(tail(fns), head(r), tail(r))

# True when no instruction or terminator in `blks` calls or tailcalls `nm` (self-tailcalls are loop jumps in AIR-L).
# local
def xa_air_pwf_ptw_no_self_call_p(blks, b, nb, nm):
    if (b >= nb):
        return True
    else:
        blk = al_vec_ref(blks, b)
        ins = xa_air_blk_insts(blk)
        term = xa_air_blk_term(blk)
        targs = (None if (term is None) else xa_air_term_args(term))
        top = ("" if (term is None) else str(xa_air_term_op(term)))
        if (al_truthy(xa_air_pwf_ptw_insts_call_p(ins, 0, xa_air_v_ninsts(ins), nm)) or
            (al_equal(top, "tailcall") and al_equal(xa_air_v_callee_name(targs), nm))):
            return None
        else:
            return xa_air_pwf_ptw_no_self_call_p(blks, al_wrap((b + 1)), nb, nm)

# True when any block in `blks` jumps to `b0n` (i.e., block 0 is a loop header needing a pre-entry block).
# local
def xa_air_pwf_ptw_b0_reentered_p(blks, b, nb, b0n):
    if (b >= nb):
        return None
    else:
        term = xa_air_blk_term(al_vec_ref(blks, b))
        targs = (None if (term is None) else xa_air_term_args(term))
        if al_truthy(xa_air_pwf_ptw_ops_hit_blk_p(targs, b0n)):
            return True
        else:
            return xa_air_pwf_ptw_b0_reentered_p(blks, al_wrap((b + 1)), nb, b0n)

# Build pre-entry params `ptwc_0..`, materialized `(h.const (i k))` insts for constant-fixnum entry args, and jump args.
# Returns `(list params insts vars changed)` so `ptwc_pre0` is non-empty and passes literal `h.const` into block 0.
# local
def xa_air_pwf_ptw_cpre_build(ps, idx, orig, cam, pacc, iacc, vacc, chg):
    if (ps is None):
        return [reverse(pacc), reverse(iacc), reverse(vacc), chg]
    else:
        p = head(ps)
        pt = xa_air_v_param_type(p)
        pf = xa_air_v_param_facts(p)
        nn = ("ptwc_" + str(idx))
        hit = (cam.get((orig + ("#" + str(idx)))) if al_equal(str(pt), "val") else None)
        if (pairp(hit) and al_eq(head(hit), True)):
            k = tail(hit)
            cn = ("ptwc_k" + str(idx))
            f1 = cons(["range", k, k], xa_air_opt_facts_add(pf, "fix"))
            ins = xa_air_mk_inst([[cn, "val"]], "h.const", [[sym("imm-i"), k]], f1, None, None)
            return xa_air_pwf_ptw_cpre_build(tail(ps), al_wrap((idx + 1)), orig, cam, cons([nn, pt, f1], pacc), cons(ins, iacc), cons([sym("var"), cn], vacc), True)
        else:
            return xa_air_pwf_ptw_cpre_build(tail(ps), al_wrap((idx + 1)), orig, cam, cons([nn, pt, pf], pacc), iacc, cons([sym("var"), nn], vacc), chg)

# Shift block IDs in `blks[i..nb)` by +1 onto `acc` (used when prepending a pre-entry block at index 0).
# local
def xa_air_pwf_ptw_shift1(blks, i, nb, acc):
    if (i >= nb):
        return reverse(acc)
    else:
        b = al_vec_ref(blks, i)
        return xa_air_pwf_ptw_shift1(blks, al_wrap((i + 1)), nb, cons(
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

# True when any key in `ks` starts with `"ptwc_"`.
# local
def xa_air_pwf_ptw_has_ptwc_p(ks):
    if (ks is None):
        return None
    elif ((al_len(head(ks)) >= 5) and al_truthy(string_eq_at(head(ks), 0, "ptwc_"))):
        return True
    else:
        return xa_air_pwf_ptw_has_ptwc_p(tail(ks))

# True when any instruction in `insts[i..n)` directly calls `nm`.
# local
def xa_air_pwf_ptw_insts_call_p(insts, i, n, nm):
    if (i >= n):
        return None
    elif al_truthy((
        lambda ins:
            (
                al_equal(xa_air_pwf_op(ins), "call") and
                al_equal(xa_air_v_callee_name(xa_air_inst_args(ins)), nm)
            )
    )(xa_air_v_inst_at(insts, i))):
        return True
    else:
        return xa_air_pwf_ptw_insts_call_p(insts, al_wrap((i + 1)), n, nm)

# True when any `blk-ref` in `ops` targets `b0n`.
# local
def xa_air_pwf_ptw_ops_hit_blk_p(ops, b0n):
    if (ops is None):
        return None
    elif (pairp(head(ops)) and
        al_eq(head(head(ops)), sym("blk-ref")) and
        al_equal(nth(1, head(ops)), b0n)):
        return True
    elif (pairp(head(ops)) and al_eq(head(head(ops)), sym("sw-arm"))):
        return xa_air_pwf_ptw_ops_hit_blk_p(cons(nth(2, head(ops)), tail(ops)), b0n)
    else:
        return xa_air_pwf_ptw_ops_hit_blk_p(tail(ops), b0n)

# Push vector elements `i..n-1` of a static `mod-data` payload onto worklist `wl`.
# local
def xa_air_pwf_ptw_esc_push_vec(v, i: int, n: int, wl):
    if (i >= n):
        return wl
    else:
        return xa_air_pwf_ptw_esc_push_vec(v, al_wrap((i + 1)), n, cons(al_vec_ref(v, i), wl))

# Tail-recursive worklist scan marking any symbol/string inside a static `mod-data` payload as escaped.
# Fails closed by returning `'overflow` if `fuel` runs out while `wl` is still non-empty (never returns a partial map).
# local
def xa_air_pwf_ptw_esc_wl(wl, esc, fuel: int):
    if (wl is None):
        return esc
    elif (fuel <= 0):
        return sym("overflow")
    else:
        v = head(wl)
        rest = tail(wl)
        if (v is None):
            return xa_air_pwf_ptw_esc_wl(rest, esc, al_wrap((fuel - 1)))
        elif symbolp(v):
            s = symbol_to_string(v)
            return xa_air_pwf_ptw_esc_wl(rest, map_put(map_put(esc, s, True), string_downcase(s), True), al_wrap((fuel - 1)))
        elif stringp(v):
            return xa_air_pwf_ptw_esc_wl(rest, map_put(esc, v, True), al_wrap((fuel - 1)))
        elif pairp(v):
            return xa_air_pwf_ptw_esc_wl(cons(head(v), cons(tail(v), rest)), esc, al_wrap((fuel - 1)))
        elif vecp(v):
            return xa_air_pwf_ptw_esc_wl(xa_air_pwf_ptw_esc_push_vec(v, 0, al_len(v), rest), esc, al_wrap((fuel - 1)))
        else:
            return xa_air_pwf_ptw_esc_wl(rest, esc, al_wrap((fuel - 1)))

# Mark any function symbol potentially referenced by module `data` entries (e.g., closures or raw/quoted tables) as escaped.
# Returns the populated escape map, or `'overflow` (fail-closed) if any non-scalar payload exceeds the traversal fuel.
def xa_air_pwf_ptw_esc_data(items, esc):
    if ((items is None) or al_eq(esc, sym("overflow"))):
        return esc
    else:
        it = head(items)
        kind = nth(1, it)
        pay = nth(2, it)
        if (al_equal(kind, "string") or
            al_equal(kind, "bytes") or
            al_equal(kind, "bigint") or
            al_equal(kind, "f64")):
            return xa_air_pwf_ptw_esc_data(tail(items), esc)
        else:
            return xa_air_pwf_ptw_esc_data(tail(items), xa_air_pwf_ptw_esc_wl([pay], esc, 4096))

# Annotate entry params `ps` of AIR-H function `orig` with `"fix"` + `(range k k)` from whole-module `cam`.
# local
def xa_air_pwf_ptw_tag_cparams(ps, idx, orig, cam, acc, chg):
    if (ps is None):
        return cons(reverse(acc), chg)
    else:
        p = head(ps)
        pn = xa_air_v_param_name(p)
        pt = xa_air_v_param_type(p)
        pf = xa_air_v_param_facts(p)
        hit = (cam.get((orig + ("#" + str(idx)))) if al_equal(str(pt), "val") else None)
        if (pairp(hit) and al_eq(head(hit), True)):
            k = tail(hit)
            f1 = xa_air_opt_facts_add(pf, "fix")
            f2 = cons(["range", k, k], f1)
            return xa_air_pwf_ptw_tag_cparams(tail(ps), al_wrap((idx + 1)), orig, cam, cons([pn, pt, f2], acc), True)
        else:
            return xa_air_pwf_ptw_tag_cparams(tail(ps), al_wrap((idx + 1)), orig, cam, cons(p, acc), chg)

# Apply sound whole-module constant-fixnum entry facts to non-escaping `mod-local` AIR-H functions in `pfns`
# BEFORE H-to-L + Loop BCE so `xa-air-opt-loop-b0-lp` folds `lv_b0` to `(imm-i (* k 8))` on the first pass.
# When block 0 is a loop header, prepends `ptwc_pre0` materializing `(h.const (i k))` so backedges stay un-narrowed.
def xa_air_pwf_ptw_apply_cargs(fns, esc, cam, wtbl, acc):
    if (fns is None):
        return reverse(acc)
    else:
        fn = head(fns)
        nm = xa_air_fn_name(fn)
        wp_pin = (
            (lambda we: (al_bool((not (we is None))) and stringp(we[1])))(xa_sb_get_val(nm, wtbl))
            if (not (wtbl is None))
            else None
        )
        blks = (None if ((nm in esc) or al_truthy(wp_pin)) else xa_air_fn_blocks(fn))
        nb = (al_len(blks) if vecp(blks) else 0)
        ok = (
            (
                (
                    (
                        al_bool((not ("ptwc_pre0" in xa_air_fn_blkidx(fn)))) and
                        al_bool((not al_truthy(xa_air_pwf_ptw_has_ptwc_p(map_keys(xa_air_fn_valtbl(fn))))))
                    )
                    if al_truthy(xa_air_pwf_ptw_no_self_call_p(blks, 0, nb, nm))
                    else None
                )
                if (not al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "h-final")))
                else None
            )
            if (nb >= 1)
            else None
        )
        if (not al_truthy(ok)):
            return xa_air_pwf_ptw_apply_cargs(tail(fns), esc, cam, wtbl, cons(fn, acc))
        else:
            b0 = blks[0]
            b0n = xa_air_blk_name(b0)
            if (not al_truthy(xa_air_pwf_ptw_b0_reentered_p(blks, 0, nb, b0n))):
                pr = xa_air_pwf_ptw_tag_cparams(xa_air_blk_params(b0), 0, nm, cam, None, None)
                if (not al_truthy(tail(pr))):
                    return xa_air_pwf_ptw_apply_cargs(tail(fns), esc, cam, wtbl, cons(fn, acc))
                else:
                    nb0 = xa_air_mk_blk(
                        xa_air_blk_id(b0),
                        b0n,
                        head(pr),
                        xa_air_blk_insts(b0),
                        xa_air_blk_term(b0),
                        xa_air_blk_attrs(b0)
                    )
                    nblks = vec_set(blks, 0, nb0)
                    fn1 = xa_air_mk_fn(
                        nm,
                        head(pr),
                        xa_air_fn_rets(fn),
                        xa_air_fn_effects(fn),
                        xa_air_fn_caps(fn),
                        nblks,
                        {},
                        None,
                        {},
                        xa_air_fn_attrs(fn)
                    )
                    return xa_air_pwf_ptw_apply_cargs(tail(fns), esc, cam, wtbl, cons(xa_air_opt_rebuild_fn(fn1, nblks), acc))
            else:
                cp = xa_air_pwf_ptw_cpre_build(xa_air_blk_params(b0), 0, nm, cam, None, None, None, None)
                if (not al_truthy(nth(3, cp))):
                    return xa_air_pwf_ptw_apply_cargs(tail(fns), esc, cam, wtbl, cons(fn, acc))
                else:
                    pre = xa_air_mk_blk(
                        0,
                        "ptwc_pre0",
                        nth(0, cp),
                        xa_air_list_to_vec(nth(1, cp)),
                        xa_air_mk_term("jump", [[sym("blk-ref"), b0n, nth(2, cp)]], None, None),
                        None
                    )
                    nblks = xa_air_list_to_vec(cons(pre, xa_air_pwf_ptw_shift1(blks, 0, nb, None)))
                    fn1 = xa_air_mk_fn(
                        nm,
                        nth(0, cp),
                        xa_air_fn_rets(fn),
                        xa_air_fn_effects(fn),
                        xa_air_fn_caps(fn),
                        nblks,
                        {},
                        None,
                        {},
                        xa_air_fn_attrs(fn)
                    )
                    return xa_air_pwf_ptw_apply_cargs(tail(fns), esc, cam, wtbl, cons(xa_air_opt_rebuild_fn(fn1, nblks), acc))

# Collect direct `call`/`tailcall` targets of AIR-H block instructions into list `acc`.
# local
def xa_air_pwf_ptw_h_cs_insts(insts, i, n, acc):
    if (i >= n):
        return acc
    else:
        ins = xa_air_v_inst_at(insts, i)
        op = xa_air_pwf_op(ins)
        args = xa_air_inst_args(ins)
        cn = (
            str(xa_air_v_op_arg1(head(args)))
            if (al_equal(op, "call") and pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")))
            else None
        )
        return xa_air_pwf_ptw_h_cs_insts(insts, al_wrap((i + 1)), n, (acc if (cn is None) else cons(cn, acc)))

# Collect direct `call`/`tailcall` targets across all blocks of AIR-H function `fn`.
# local
def xa_air_pwf_ptw_h_cs_blks(blks, b, nb, acc):
    if (b >= nb):
        return acc
    else:
        blk = al_vec_ref(blks, b)
        ins = xa_air_blk_insts(blk)
        a1 = xa_air_pwf_ptw_h_cs_insts(ins, 0, xa_air_v_ninsts(ins), acc)
        term = xa_air_blk_term(blk)
        top = ("" if (term is None) else str(xa_air_term_op(term)))
        targs = (None if (term is None) else xa_air_term_args(term))
        cn = (
            str(xa_air_v_op_arg1(head(targs)))
            if (al_equal(top, "tailcall") and
                pairp(targs) and
                al_eq(xa_air_v_op_tag(head(targs)), sym("imm-sym")))
            else None
        )
        return xa_air_pwf_ptw_h_cs_blks(blks, al_wrap((b + 1)), nb, (a1 if (cn is None) else cons(cn, a1)))

# True when AIR-H block instructions have no obvious allocation/mutation ops.
# local
def xa_air_pwf_ptw_h_ro_insts_p(insts, i, n):
    if (i >= n):
        return True
    else:
        op = xa_air_pwf_op(xa_air_v_inst_at(insts, i))
        if (al_equal(op, "h.alloc") or
            al_equal(op, "l.alloc") or
            al_equal(op, "l.store") or
            al_equal(op, "l.storex") or
            al_equal(op, "l.store.wb") or
            al_equal(op, "call.ind") or
            al_equal(op, "call.clo") or
            al_equal(op, "h.box") or
            al_equal(op, "h.cons") or
            al_equal(op, "h.make-vec")):
            return None
        else:
            return xa_air_pwf_ptw_h_ro_insts_p(insts, al_wrap((i + 1)), n)

# True when AIR-H function blocks have no handlers or obvious allocation/mutation ops.
# local
def xa_air_pwf_ptw_h_ro_blks_p(blks, b, nb):
    if (b >= nb):
        return True
    else:
        blk = al_vec_ref(blks, b)
        ins = xa_air_blk_insts(blk)
        if (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")) or
            (not al_truthy(xa_air_pwf_ptw_h_ro_insts_p(ins, 0, xa_air_v_ninsts(ins))))):
            return None
        else:
            return xa_air_pwf_ptw_h_ro_blks_p(blks, al_wrap((b + 1)), nb)

# Index AIR-H functions by name in map `acc`.
# local
def xa_air_pwf_ptw_h_map(fns, acc):
    if (fns is None):
        return acc
    else:
        return xa_air_pwf_ptw_h_map(tail(fns), map_put(acc, xa_air_fn_name(head(fns)), head(fns)))

# Forward BFS adding pure read-only AIR-H callees to `sel` so PTW `ro-fns` sees them.
# local
def xa_air_pwf_ptw_fwd_bfs(wl, fmap, sel, budget):
    if ((wl is None) or (budget <= 0)):
        return sel
    else:
        fn = fmap.get(head(wl))
        if (fn is None):
            return xa_air_pwf_ptw_fwd_bfs(tail(wl), fmap, sel, budget)
        else:
            blks = xa_air_fn_blocks(fn)
            cs = xa_air_pwf_ptw_h_cs_blks(blks, 0, al_len(blks), None)
            return xa_air_pwf_ptw_fwd_push(cs, tail(wl), fmap, sel, budget)

# Enqueue unseen read-only candidate callees from `cs` into `sel` and `wl`.
# local
def xa_air_pwf_ptw_fwd_push(cs, wl, fmap, sel, budget):
    if ((cs is None) or (budget <= 0)):
        return xa_air_pwf_ptw_fwd_bfs(wl, fmap, sel, budget)
    else:
        c = head(cs)
        cfn = (None if (c in sel) else fmap.get(c))
        ok = (
            (
                (
                    lambda bs:
                        (
                            (xa_air_pwf_ptw_h_ro_blks_p(bs, 0, al_len(bs)) if (al_len(bs) > 0) else None)
                            if vecp(bs)
                            else None
                        )
                )(xa_air_fn_blocks(cfn))
                if (not al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(cfn), "acr-preempt")))
                else None
            )
            if (not (cfn is None))
            else None
        )
        if al_truthy(ok):
            return xa_air_pwf_ptw_fwd_push(tail(cs), cons(c, wl), fmap, map_put(sel, c, True), al_wrap((budget - 1)))
        else:
            return xa_air_pwf_ptw_fwd_push(tail(cs), wl, fmap, sel, budget)

# Selective module-wide PTW pre-pass for parallel M4b `-O2` builds: pre-screens AIR-H functions in O(insts), tags
# closed-world constant-fixnum entry args before lowering, lowers only the packed-vector FBIP closure, runs
# `xa-air-ptw-mod-pass-safe`, promotes `sv-nomv`, and returns `(list hfuncs nil nil)` when zero twins remain.
def xa_air_pwf_ptw_par_prep(hfuncs, data_kinds, mod_data, flm0):
    sc = xa_air_pwf_ptw_scan_all(hfuncs, {}, {}, None)
    seeds = nth(2, sc)
    if (seeds is None):
        return [hfuncs, None, None]
    else:
        all_m = nth(0, sc)
        sel0 = xa_air_pwf_ptw_bfs(seeds, nth(1, sc), all_m, flm0, {})
        sel = (
            sel0
            if al_num_eq(al_len(sel0), 0)
            else xa_air_pwf_ptw_fwd_bfs(map_keys(sel0), xa_air_pwf_ptw_h_map(hfuncs, {}), sel0, 64)
        )
        if al_num_eq(al_len(sel), 0):
            return [hfuncs, None, None]
        else:
            pt = xa_air_pwf_ptw_part(hfuncs, sel, None, None)
            esc0 = xa_air_pwf_ptw_esc_data(mod_data, {})
            pfns = (
                head(pt)
                if al_eq(esc0, sym("overflow"))
                else (
                    lambda ca:
                        xa_air_pwf_ptw_apply_cargs(head(pt), head(ca), tail(ca), xa_air_wproof_tbl(data_kinds), None)
                )(xa_air_pwf_ptw_scan_cargs(hfuncs, esc0, {}))
            )
            tg = xa_air_opt_par_tag_all(pfns, 0, None, 0)
            pre = (
                xa_air_opt_hl_fns_loop(pfns, data_kinds, None, None)
                if ((nth(1, tg) < 16) or (nth(2, tg) < 200))
                else (
                    lambda n_bks:
                        (
                            lambda bks:
                                (
                                    lambda ts:
                                        (
                                            lambda m:
                                                xa_air_opt_par_strip_idx(tail(m), None)
                                        )(xa_air_opt_par_merge_res(pmap_vec(xa_air_opt_hl_par_chunk, ts)))
                                )(xa_air_opt_par_mk_tasks(bks, cons(data_kinds, None), None))
                        )(xa_air_opt_par_lpt_buckets(nth(0, tg), n_bks))
                )((32 if (nth(1, tg) >= 128) else xa_air_choose_nchunks(nth(1, tg), None)))
            )
            mid = xa_air_ptw_mod_pass_safe(pre, mod_data)
            if al_eq(mid, pre):
                return [hfuncs, None, None]
            else:
                keep = xa_air_pwf_ptw_chained(mid, xa_air_pwf_ptw_twin_set(mid, all_m, {}), {})
                if al_num_eq(al_len(keep), 0):
                    return [hfuncs, None, None]
                else:
                    mk = xa_air_pwf_ptw_filter_mark(mid, all_m, keep, xa_air_pwf_ptw_fn_map(pre, {}), None, None)
                    lfns1 = xa_air_ipa_svnm_promote_x64(head(mk))
                    return [tail(pt), lfns1, tail(mk)]

# Collect cloned `l.sar(_, 3)` index names from BCE checks `cks` whose preheader proved `>= 0` and no overflow.
# local
def xa_air_opt_l_cks_set(cks, vmap, fx, acc):
    if (cks is None):
        return acc
    else:
        ck = head(cks)
        cn = nth(1, ck)
        sp = nth(3, ck)
        ok = (
            (
                al_equal(xa_air_opt_loop_def_op([sym("var"), cn], fx), "l.ult")
                if al_truthy(nth(2, sp))
                else None
            )
            if al_eq(nth(1, sp), sym("x"))
            else None
        )
        ca = (xa_air_opt_loop_def_args([sym("var"), cn], fx) if al_truthy(ok) else None)
        mv = (
            vmap.get(xa_air_v_op_arg1(head(ca)))
            if (pairp(ca) and al_eq(xa_air_v_op_tag(head(ca)), sym("var")))
            else None
        )
        iv = (mv if stringp(mv) else (xa_air_v_op_arg1(mv) if (pairp(mv) and al_eq(xa_air_v_op_tag(mv), sym("var"))) else None))
        return xa_air_opt_l_cks_set(tail(cks), vmap, fx, (map_put(acc, iv, True) if stringp(iv) else acc))

# Record constant multiple-of-8 `l.add`/`l.sub` offsets across cloned instructions `insts[i..n)` into `am`.
# local
def xa_air_opt_l_cks_add_insts(insts: list[Any], i: int, n: int, am):
    if (i >= n):
        return am
    else:
        ins = al_vec_ref(insts, i)
        op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
        ds = xa_air_inst_dsts(ins)
        as_ = xa_air_inst_args(ins)
        ok = (
            (al_equal(op, "l.add") or al_equal(op, "l.sub")) and
            (
                pairp(ds) and
                (
                    al_bool((tail(ds) is None)) and
                    (
                        al_equal(str(xa_air_v_dst_type(head(ds))), "i64") and
                        (pairp(as_) and (pairp(tail(as_)) and al_bool((tail(tail(as_)) is None))))
                    )
                )
            )
        )
        pair = (
            None
            if (not al_truthy(ok))
            else (
                lambda a0, a1:
                    (cons(xa_air_v_op_arg1(a0), xa_air_v_op_arg1(a1)) if (al_equal(op, "l.add") and
                        al_eq(xa_air_v_op_tag(a0), sym("var")) and
                        al_eq(xa_air_v_op_tag(a1), sym("imm-i"))) else (cons(xa_air_v_op_arg1(a1), xa_air_v_op_arg1(a0)) if (al_equal(op, "l.add") and
                        al_eq(xa_air_v_op_tag(a0), sym("imm-i")) and
                        al_eq(xa_air_v_op_tag(a1), sym("var"))) else ((
                        lambda k:
                            (
                                cons(xa_air_v_op_arg1(a0), (0 - k))
                                if (numberp(k) and (not f64p(k)) and al_truthy(xa_air_l_fixnum_fits(k)))
                                else None
                            )
                    )(xa_air_v_op_arg1(a1)) if (al_equal(op, "l.sub") and
                        al_eq(xa_air_v_op_tag(a0), sym("var")) and
                        al_eq(xa_air_v_op_tag(a1), sym("imm-i"))) else None)))
            )(nth(0, as_), nth(1, as_))
        )
        return xa_air_opt_l_cks_add_insts(insts, al_wrap((i + 1)), n, (
            map_put(am, xa_air_v_dst_name(head(ds)), pair)
            if (pairp(pair) and
                numberp(tail(pair)) and
                (not f64p(tail(pair))) and
                al_truthy(xa_air_l_fixnum_fits(tail(pair))) and
                al_num_eq((tail(pair) % 8), 0) and
                (tail(pair) >= -32768) and
                (tail(pair) <= 32768))
            else am
        ))

# Build block-name map and cloned `l.add`/`l.sub` offset map across `cblks`.
# local
def xa_air_opt_l_cks_maps(cblks, bm, am):
    if (cblks is None):
        return cons(bm, am)
    else:
        blk = head(cblks)
        ins = xa_air_blk_insts(blk)
        return xa_air_opt_l_cks_maps(tail(cblks), map_put(bm, xa_air_blk_name(blk), blk), xa_air_opt_l_cks_add_insts(ins, 0, al_len(ins), am))

# Resolve SSA variable `vn` through `am` up to `fuel` hops, returning `(root . k)` with `|8*k| <= 32768`.
# local
def xa_air_opt_l_cks_resolve(vn, am, off: int, fuel: int):
    hit = (am.get(vn) if (fuel > 0) else None)
    if (hit is None):
        return cons(vn, al_div(off, 8))
    else:
        ns = (off + tail(hit))
        if ((ns >= -32768) and (ns <= 32768)):
            return xa_air_opt_l_cks_resolve(head(hit), am, ns, al_wrap((fuel - 1)))
        else:
            return cons(vn, al_div(off, 8))

# Collect proven `(k_lo . k_hi)` intervals per `root` across `ck-set` `l.sar(_, 3)` defs in `insts[i..n)`.
# local
def xa_air_opt_l_cks_bnds_insts(insts: list[Any], i: int, n: int, ck_set, am, bm):
    if (i >= n):
        return bm
    else:
        ins = al_vec_ref(insts, i)
        op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
        ds = xa_air_inst_dsts(ins)
        as_ = xa_air_inst_args(ins)
        ok = (
            al_equal(op, "l.sar") and
            (
                pairp(ds) and
                (
                    al_bool((tail(ds) is None)) and
                    (
                        al_equal(str(xa_air_v_dst_type(head(ds))), "i64") and
                        (
                            al_bool((xa_air_v_dst_name(head(ds)) in ck_set)) and
                            (
                                pairp(as_) and
                                (
                                    pairp(tail(as_)) and
                                    (
                                        al_bool((tail(tail(as_)) is None)) and
                                        (
                                            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                                            (
                                                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
                                                al_equal(xa_air_v_op_arg1(nth(1, as_)), 3)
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
        if (not al_truthy(ok)):
            return xa_air_opt_l_cks_bnds_insts(insts, al_wrap((i + 1)), n, ck_set, am, bm)
        else:
            rk = xa_air_opt_l_cks_resolve(xa_air_v_op_arg1(nth(0, as_)), am, 0, 8)
            rt = head(rk)
            k = tail(rk)
            prev = bm.get(rt)
            nb = (
                cons(k, k)
                if (prev is None)
                else cons((k if (k < head(prev)) else head(prev)), (k if (k > tail(prev)) else tail(prev)))
            )
            return xa_air_opt_l_cks_bnds_insts(insts, al_wrap((i + 1)), n, ck_set, am, map_put(bm, rt, nb))

# Collect proven `(k_lo . k_hi)` intervals per `root` across all blocks of `cblks`.
# local
def xa_air_opt_l_cks_bnds(cblks, ck_set, am, bm):
    if (cblks is None):
        return bm
    else:
        ins = xa_air_blk_insts(head(cblks))
        return xa_air_opt_l_cks_bnds(tail(cblks), ck_set, am, xa_air_opt_l_cks_bnds_insts(ins, 0, al_len(ins), ck_set, am, bm))

# Rewrite any `(l.sar (l.add root 8*k) 3)` in `insts[i..n)` whose `k` lies inside a proven `[k_lo, k_hi]` interval
# (`k_hi - k_lo <= 4096`) of `bnds` to `(l.add v0 (- k k0))`.
# Soundness: `d1` proved `s_lo, s_hi in [0, INT64_MAX]` with `s_hi = s_lo + 8*(k_hi - k_lo)`, so every `k in [k_lo, k_hi]`
# satisfies `0 <= s_lo <= root + 8*k <= s_hi <= INT64_MAX` with zero signed 64-bit wraparound possible.
# local
def xa_air_opt_l_cks_rw_insts(insts: list[Any], i: int, n: int, bnds, am, base_m, acc, chg):
    if (i >= n):
        return [(xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else insts), base_m, chg]
    else:
        ins = al_vec_ref(insts, i)
        op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
        ds = xa_air_inst_dsts(ins)
        as_ = xa_air_inst_args(ins)
        ok = (
            al_equal(op, "l.sar") and
            (
                pairp(ds) and
                (
                    al_bool((tail(ds) is None)) and
                    (
                        al_equal(str(xa_air_v_dst_type(head(ds))), "i64") and
                        (
                            pairp(as_) and
                            (
                                pairp(tail(as_)) and
                                (
                                    al_bool((tail(tail(as_)) is None)) and
                                    (
                                        al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                                        (
                                            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
                                            al_equal(xa_air_v_op_arg1(nth(1, as_)), 3)
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
        if (not al_truthy(ok)):
            return xa_air_opt_l_cks_rw_insts(insts, al_wrap((i + 1)), n, bnds, am, base_m, (cons(ins, acc) if al_truthy(chg) else acc), chg)
        else:
            dn = xa_air_v_dst_name(head(ds))
            rk = xa_air_opt_l_cks_resolve(xa_air_v_op_arg1(nth(0, as_)), am, 0, 8)
            rt = head(rk)
            k = tail(rk)
            iv = bnds.get(rt)
            in_iv = (
                pairp(iv) and
                (
                    al_bool((head(iv) < tail(iv))) and
                    (
                        al_bool(((tail(iv) - head(iv)) <= 4096)) and
                        (al_bool((k >= head(iv))) and al_bool((k <= tail(iv))))
                    )
                )
            )
            if (not al_truthy(in_iv)):
                return xa_air_opt_l_cks_rw_insts(insts, al_wrap((i + 1)), n, bnds, am, base_m, (cons(ins, acc) if al_truthy(chg) else acc), chg)
            else:
                prev = base_m.get(rt)
                if (prev is None):
                    return xa_air_opt_l_cks_rw_insts(insts, al_wrap((i + 1)), n, bnds, am, map_put(base_m, rt, cons(dn, k)), (cons(ins, acc) if al_truthy(chg) else acc), chg)
                else:
                    diff = (k - tail(prev))
                    nins = xa_air_mk_inst(
                        ds,
                        "l.add",
                        [[sym("var"), head(prev)], [sym("imm-i"), diff]],
                        xa_air_inst_facts(ins),
                        xa_air_inst_src(ins),
                        xa_air_inst_attrs(ins)
                    )
                    return xa_air_opt_l_cks_rw_insts(insts, al_wrap((i + 1)), n, bnds, am, base_m, cons(nins, (acc if al_truthy(chg) else xa_air_opt_gvn_prefix(insts, 0, i, None))), True)

# Partition `cblks` putting block named `fh` first so `xa-air-opt-blks-pri` roots dominators at `fh` (block 0).
# local
def xa_air_opt_l_cks_fh0(cblks, fh, fblk, rest):
    if (cblks is None):
        if (fblk is None):
            return None
        else:
            return cons(fblk, reverse(rest))
    elif al_equal(xa_air_blk_name(head(cblks)), fh):
        return xa_air_opt_l_cks_fh0(tail(cblks), fh, head(cblks), rest)
    else:
        return xa_air_opt_l_cks_fh0(tail(cblks), fh, fblk, cons(head(cblks), rest))

# Build block-index map `blk-name -> i` across vector `cvec[i..n)`.
# local
def xa_air_opt_l_cks_bidx(cvec: list[Any], i: int, n: int, m):
    if (i >= n):
        return m
    else:
        return xa_air_opt_l_cks_bidx(cvec, al_wrap((i + 1)), n, map_put(m, xa_air_blk_name(al_vec_ref(cvec, i)), i))

# Walk `rpo` inheriting dominating `base-m` from each block's immediate dominator (`idom`), rewriting ONLY blocks
# dominated by the loop guard's continuing arm `cg` (never pre-guard header blocks where `iv == limit`).
# local
def xa_air_opt_l_cks_rpo(rpo, cvec: list[Any], idom, cg: int, bnds, am, obm, rwm):
    if (rpo is None):
        return rwm
    else:
        b = head(rpo)
        blk = al_vec_ref(cvec, b)
        bn = xa_air_blk_name(blk)
        ins = xa_air_blk_insts(blk)
        par = (None if al_num_eq(b, 0) else xa_sb_get_val(b, idom))
        ibm0 = (None if (par is None) else obm.get(par))
        ibm = ({} if (ibm0 is None) else ibm0)
        if (not al_truthy(xa_air_v_dom_p(cg, b, idom))):
            return xa_air_opt_l_cks_rpo(tail(rpo), cvec, idom, cg, bnds, am, map_put(obm, b, ibm), rwm)
        else:
            r = xa_air_opt_l_cks_rw_insts(ins, 0, al_len(ins), bnds, am, ibm, None, None)
            rwm1 = (
                map_put(rwm, bn, xa_air_mk_blk(
                    xa_air_blk_id(blk),
                    bn,
                    xa_air_blk_params(blk),
                    nth(0, r),
                    xa_air_blk_term(blk),
                    xa_air_blk_attrs(blk)
                ))
                if al_truthy(nth(2, r))
                else rwm
            )
            return xa_air_opt_l_cks_rpo(tail(rpo), cvec, idom, cg, bnds, am, map_put(obm, b, nth(1, r)), rwm1)

# Replace rewritten blocks in `cblks` preserving original block order.
# local
def xa_air_opt_l_cks_apply(cblks, rwm, acc):
    if (cblks is None):
        return reverse(acc)
    else:
        blk = head(cblks)
        hit = rwm.get(xa_air_blk_name(blk))
        return xa_air_opt_l_cks_apply(tail(cblks), rwm, cons((blk if (hit is None) else hit), acc))

# Inside a loop-versioned fast clone `cblks`, fold `(l.sar (l.add root 8*k) 3)` onto `(l.add v0 diff)` for `k`
# inside proven `[k_lo, k_hi]` check intervals across blocks dominated by the guard's continuing arm `cgn`.
def xa_air_opt_loop_fold_cks_sar(cblks, fh, cgn, cks, vmap, fx):
    ck_set = xa_air_opt_l_cks_set(cks, vmap, fx, {})
    if ((al_len(ck_set) < 2) or (not stringp(cgn))):
        return cblks
    else:
        ms = xa_air_opt_l_cks_maps(cblks, {}, {})
        am = tail(ms)
        bnds = xa_air_opt_l_cks_bnds(cblks, ck_set, am, {})
        ord = (None if al_num_eq(al_len(bnds), 0) else xa_air_opt_l_cks_fh0(cblks, fh, None, None))
        if (ord is None):
            return cblks
        else:
            cvec = xa_air_list_to_vec(ord)
            cidx = xa_air_opt_l_cks_bidx(cvec, 0, al_len(cvec), {})
            cg = cidx.get(cgn)
            if (not numberp(cg)):
                return cblks
            else:
                pri = xa_air_opt_blks_pri(cvec, cidx)
                rwm = xa_air_opt_l_cks_rpo(nth(1, pri), cvec, nth(2, pri), cg, bnds, am, {}, {})
                if al_num_eq(al_len(rwm), 0):
                    return cblks
                else:
                    return xa_air_opt_l_cks_apply(cblks, rwm, None)

# True when fact list `fs` contains a `(range lo hi)` proving `|lo|, |hi| <= lim`.
# local
def xa_air_opt_l_range_within_p(fs, lim):
    if (fs is None):
        return None
    elif (pairp(head(fs)) and
        al_equal(str(head(head(fs))), "range") and
        pairp(tail(head(fs))) and
        pairp(tail(tail(head(fs))))):
        lo = nth(1, head(fs))
        hi = nth(2, head(fs))
        if (numberp(lo) and
            (not f64p(lo)) and
            numberp(hi) and
            (not f64p(hi)) and
            (lo >= (0 - lim)) and
            (hi <= lim)):
            return True
        else:
            return xa_air_opt_l_range_within_p(tail(fs), lim)
    else:
        return xa_air_opt_l_range_within_p(tail(fs), lim)

# Record `i64` destination `dn` in `safe-m` when `ins` provably produces a value in `[-2^60, 2^60]` so `root + 8*k`
# (`|8*k| <= 32768`) cannot overflow signed 64-bit `INT64_MAX`/`INT64_MIN`.
def xa_air_opt_l_idx_safe_track(op, args, dsts, safe_m, valtbl):
    if (not (pairp(dsts) and (tail(dsts) is None) and al_equal(xa_air_v_dst_type(head(dsts)), "i64"))):
        return safe_m
    else:
        dn = xa_air_v_dst_name(head(dsts))
        if (al_equal(op, "l.zext") or al_equal(op, "l.sext")):
            s = (
                nth(1, args)
                if (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
                else head(args)
            )
            sty = ("" if (s is None) else str(xa_air_v_op_type(s, valtbl)))
            if (al_equal(sty, "b1") or al_equal(sty, "i8") or al_equal(sty, "i16") or al_equal(sty, "i32")):
                return map_put(safe_m, dn, True)
            else:
                return safe_m
        elif ((al_equal(op, "l.sar") or al_equal(op, "l.shr")) and
            pairp(args) and
            pairp(tail(args)) and
            al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i"))):
            k = xa_air_v_op_arg1(nth(1, args))
            if (numberp(k) and (not f64p(k)) and (k >= 3) and (k <= 63)):
                return map_put(safe_m, dn, True)
            else:
                return safe_m
        elif (al_equal(op, "l.and") and pairp(args) and pairp(tail(args))):
            a0 = nth(0, args)
            a1 = nth(1, args)
            k = (xa_air_v_op_arg1(a1) if al_eq(xa_air_v_op_tag(a1), sym("imm-i")) else (xa_air_v_op_arg1(a0) if al_eq(xa_air_v_op_tag(a0), sym("imm-i")) else None))
            if (numberp(k) and (not f64p(k)) and (k >= 0) and (k <= 1125899906842624)):
                return map_put(safe_m, dn, True)
            else:
                return safe_m
        elif (al_equal(op, "l.val.bits") and pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("var"))):
            fs = xa_air_v_val_facts(xa_air_v_op_arg1(head(args)), valtbl)
            if (al_truthy(xa_air_opt_licm_tag_p(fs, "fix")) and
                al_truthy(xa_air_opt_l_range_within_p(fs, 1125899906842624))):
                return map_put(safe_m, dn, True)
            else:
                return safe_m
        else:
            return safe_m

# True when `root` is provably bounded away from `INT64_MAX`/`INT64_MIN` so `root + 8*k` (`|8*k| <= 32768`) cannot wrap.
# local
def xa_air_opt_l_sar3_safe_root_p(vn, safe_m, valtbl):
    return (
        True
        if (vn in safe_m)
        else xa_air_opt_l_range_within_p(xa_air_v_val_facts(vn, valtbl), 1125899906842624)
    )

# Extracts `(root-var . k)` when `ins` is `(= (d i64) (l.sar (var s) (imm-i 3)))` with `s` in `add-m` (k8 mod 8 == 0)
# or directly `(s . 0)`, enabling intra-block sibling `l.loadx`/`l.storex` index displacement folding.
def xa_air_opt_l_idx_sar3_entry(args, add_m, valtbl):
    if (not (pairp(args) and
        pairp(tail(args)) and
        (tail(tail(args)) is None) and
        al_eq(xa_air_v_op_tag(nth(0, args)), sym("var")) and
        al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")) and
        al_equal(xa_air_v_op_arg1(nth(1, args)), 3))):
        return None
    else:
        snm = xa_air_v_op_arg1(nth(0, args))
        hit = add_m.get(snm)
        if ((not (hit is None)) and
            (not al_eq(head(hit), sym("shl"))) and
            al_num_eq((tail(hit) % 8), 0) and
            (tail(hit) >= -32768) and
            (tail(hit) <= 32768)):
            return cons(head(hit), al_div(tail(hit), 8))
        elif al_truthy(xa_air_v_type_is_p(xa_air_v_val_type(snm, valtbl), "i64")):
            return cons(snm, 0)
        else:
            return None

# Folds a sibling `l.loadx`/`l.storex` whose index is `l.sar(l.add(root, 8*k), 3)` onto an earlier in-block
# access on `(base, root)` at `idx0 = l.sar(l.add(root, 8*k0), 3)` with `0 <= k - k0 <= 511` and `nd` in `0..4095`.
# Soundness: `sc == 8` is exact mod 2^64 unconditionally; `sc in {1, 2, 4}` requires `root` provably non-overflowing.
# Returns `(rewritten-or-nil . updated-bsar-m)`.
def xa_air_opt_l_idx_fold_sar3(ins, op, args, sar3_m, bsar_m, safe_m, valtbl):
    is_st = al_equal(op, "l.storex")
    n = xa_list_len(args)
    min_n = (5 if al_truthy(is_st) else 4)
    max_n = (6 if al_truthy(is_st) else 5)
    if ((n < min_n) or
        (n > max_n) or
        (not al_eq(xa_air_v_op_tag(nth(0, args)), sym("imm-type"))) or
        (not al_eq(xa_air_v_op_tag(nth(1, args)), sym("var"))) or
        (not al_eq(xa_air_v_op_tag(nth(2, args)), sym("var"))) or
        (not al_eq(xa_air_v_op_tag(nth(3, args)), sym("imm-i")))):
        return cons(None, bsar_m)
    else:
        idx_nm = xa_air_v_op_arg1(nth(2, args))
        sh = sar3_m.get(idx_nm)
        sc = xa_air_v_op_arg1(nth(3, args))
        d = (0 if al_num_eq(n, min_n) else (xa_air_v_op_arg1(nth(4, args)) if al_eq(xa_air_v_op_tag(nth(4, args)), sym("imm-i")) else None))
        if ((sh is None) or
            (d is None) or
            (not numberp(sc)) or
            f64p(sc) or
            (not al_truthy(xa_air_l_fixnum_fits(sc))) or
            (not numberp(d)) or
            f64p(d) or
            (not (al_num_eq(sc, 1) or al_num_eq(sc, 2) or al_num_eq(sc, 4) or al_num_eq(sc, 8))) or
            ((not al_num_eq(sc, 8)) and
                (not al_truthy(xa_air_opt_l_sar3_safe_root_p(head(sh), safe_m, valtbl))))):
            return cons(None, bsar_m)
        else:
            key = (xa_air_v_op_arg1(nth(1, args)) + (" " + head(sh)))
            prev = bsar_m.get(key)
            if (prev is None):
                return cons(None, map_put(bsar_m, key, cons(idx_nm, tail(sh))))
            else:
                diff = (tail(sh) - tail(prev))
                if ((diff < 0) or (diff > 511)):
                    return cons(None, bsar_m)
                else:
                    nd = (d + (diff * sc))
                    if ((nd >= 0) and (nd <= 4095)):
                        nargs = (
                            [
                                nth(0, args),
                                nth(1, args),
                                [sym("var"), head(prev)],
                                nth(3, args),
                                [sym("imm-i"), nd],
                                (nth(5, args) if al_num_eq(n, 6) else nth(4, args))
                            ]
                            if al_truthy(is_st)
                            else [nth(0, args), nth(1, args), [sym("var"), head(prev)], nth(3, args), [sym("imm-i"), nd]]
                        )
                        return cons(
                            xa_air_mk_inst(
                                (None if al_truthy(is_st) else xa_air_inst_dsts(ins)),
                                op,
                                nargs,
                                xa_air_inst_facts(ins),
                                xa_air_inst_src(ins),
                                xa_air_inst_attrs(ins)
                            ),
                            bsar_m
                        )
                    else:
                        return cons(None, bsar_m)

# True when `op` is a pure single-result integer comparison that sets CPU flags for `l.select` fusion.
# local
def xa_air_opt_l_scmp_op_p(op):
    return (
        al_equal(op, "l.eq") or
        (
            al_equal(op, "l.ne") or
            (
                al_equal(op, "l.lt") or
                (
                    al_equal(op, "l.le") or
                    (
                        al_equal(op, "l.gt") or
                        (
                            al_equal(op, "l.ge") or
                            (
                                al_equal(op, "l.ult") or
                                (al_equal(op, "l.ule") or (al_equal(op, "l.ugt") or al_equal(op, "l.uge")))
                            )
                        )
                    )
                )
            )
        )
    )

# True when `op` is a pure non-trapping `i64` ALU op safe to hoist above a preceding comparison without changing semantics.
# local
def xa_air_opt_l_pure_alu_p(op):
    return (
        al_equal(op, "l.sar") or
        (
            al_equal(op, "l.shr") or
            (
                al_equal(op, "l.shl") or
                (
                    al_equal(op, "l.add") or
                    (
                        al_equal(op, "l.sub") or
                        (al_equal(op, "l.val.bits") or (al_equal(op, "l.zext") or al_equal(op, "l.sext")))
                    )
                )
            )
        )
    )

# True when operand list `args` mentions SSA variable `vn`.
# local
def xa_air_opt_l_args_use_p(args, vn):
    if (args is None):
        return None
    elif (al_eq(xa_air_v_op_tag(head(args)), sym("var")) and al_equal(xa_air_v_op_arg1(head(args)), vn)):
        return True
    else:
        return xa_air_opt_l_args_use_p(tail(args), vn)

# True when `ins` is a single-result `l.select` reading boolean `cnm` as its condition.
# local
def xa_air_opt_l_sel_uses_p(ins, cnm):
    args = xa_air_inst_args(ins)
    return (
        al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "l.select") and
        (
            pairp(args) and
            (al_eq(xa_air_v_op_tag(head(args)), sym("var")) and al_equal(xa_air_v_op_arg1(head(args)), cnm))
        )
    )

# Sink a single-result comparison (plus its immediately preceding `l.and` when fused into `test`) across one
# intervening pure `i64` ALU instruction (`l.sar`/`l.add`/...) so x86-64/AArch64 fuses `test/cmp` + `cmov`.
def xa_air_opt_l_sink_cmp_sel(insts: list[Any], i: int, n: int, acc, chg):
    if (i >= n):
        return cons((xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else insts), chg)
    else:
        ins = al_vec_ref(insts, i)
        op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
        dsts = xa_air_inst_dsts(ins)
        can_swap = (
            (
                (
                    (
                        (
                            (
                                lambda cnm:
                                    (
                                        lambda i1:
                                            (
                                                lambda op1:
                                                    (
                                                        lambda d1:
                                                            (
                                                                lambda i2:
                                                                    (
                                                                        (
                                                                            (
                                                                                (
                                                                                    (
                                                                                        al_bool((not al_truthy(xa_air_opt_l_args_use_p(xa_air_inst_args(i1), cnm)))) and
                                                                                        al_bool((not al_truthy(xa_air_opt_l_args_use_p(xa_air_inst_args(ins), xa_air_v_dst_name(head(d1))))))
                                                                                    )
                                                                                    if al_truthy(xa_air_opt_l_sel_uses_p(i2, cnm))
                                                                                    else None
                                                                                )
                                                                                if (tail(d1) is None)
                                                                                else None
                                                                            )
                                                                            if pairp(d1)
                                                                            else None
                                                                        )
                                                                        if al_truthy(xa_air_opt_l_pure_alu_p(op1))
                                                                        else None
                                                                    )
                                                            )(al_vec_ref(insts, al_wrap((i + 2))))
                                                    )(xa_air_inst_dsts(i1))
                                            )(xa_air_opt_licm_opstr(xa_air_inst_op(i1)))
                                    )(al_vec_ref(insts, al_wrap((i + 1))))
                            )(xa_air_v_dst_name(head(dsts)))
                            if al_equal(xa_air_v_dst_type(head(dsts)), "b1")
                            else None
                        )
                        if (tail(dsts) is None)
                        else None
                    )
                    if pairp(dsts)
                    else None
                )
                if al_truthy(xa_air_opt_l_scmp_op_p(op))
                else None
            )
            if (al_wrap((i + 2)) < n)
            else None
        )
        if (not al_truthy(can_swap)):
            return xa_air_opt_l_sink_cmp_sel(insts, al_wrap((i + 1)), n, (cons(ins, acc) if al_truthy(chg) else acc), chg)
        else:
            i1 = al_vec_ref(insts, al_wrap((i + 1)))
            t1 = xa_air_v_dst_name(head(xa_air_inst_dsts(i1)))
            prev_acc = (acc if al_truthy(chg) else xa_air_opt_gvn_prefix(insts, 0, i, None))
            pull_and = (
                (
                    (
                        lambda ip:
                            (
                                lambda dp:
                                    (
                                        (
                                            (
                                                (
                                                    lambda vp:
                                                        (
                                                            (
                                                                al_bool((not al_truthy(xa_air_opt_l_args_use_p(xa_air_inst_args(i1), vp)))) and
                                                                al_bool((not al_truthy(xa_air_opt_l_args_use_p(xa_air_inst_args(ip), t1))))
                                                            )
                                                            if al_truthy(xa_air_opt_l_args_use_p(xa_air_inst_args(ins), vp))
                                                            else None
                                                        )
                                                )(xa_air_v_dst_name(head(dp)))
                                                if (tail(dp) is None)
                                                else None
                                            )
                                            if pairp(dp)
                                            else None
                                        )
                                        if al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ip)), "l.and")
                                        else None
                                    )
                            )(xa_air_inst_dsts(ip))
                    )(head(prev_acc))
                    if (al_equal(op, "l.eq") or al_equal(op, "l.ne"))
                    else None
                )
                if pairp(prev_acc)
                else None
            )
            if al_truthy(pull_and):
                return xa_air_opt_l_sink_cmp_sel(insts, al_wrap((i + 2)), n, cons(ins, cons(head(prev_acc), cons(i1, tail(prev_acc)))), True)
            else:
                return xa_air_opt_l_sink_cmp_sel(insts, al_wrap((i + 2)), n, cons(ins, cons(i1, prev_acc)), True)

# Direct AIR-L regression probe for `xa-air-opt-l-idx-fold-sar3` overflow soundness: parses `src`, runs
# `xa-air-opt-l-idx-disp-fn`, and returns the printed AIR-L of its first function.
def xa_air_opt_l_idx_sar3_probe(src):
    pr = xa_air_parse_str(src)
    if al_truthy(xa_air_err_p(pr)):
        return ("PARSE-ERR:" + tail(pr))
    else:
        __th_1 = pr
        __th_2 = tail(__th_1)
        __th_3 = xa_air_mod_funcs(__th_2)
        __th_4 = head(__th_3)
        __th_5 = xa_air_opt_l_idx_disp_fn(__th_4)
        return xa_air_print_fn(__th_5)

# Build a list of `n` zeros prepended to `tail` for `xa-air-pwf-ptw-esc-data-probe`.
# local
def xa_air_pwf_ptw_esc_mklist(n: int, tail_2):
    if (n <= 0):
        return tail_2
    else:
        return xa_air_pwf_ptw_esc_mklist(al_wrap((n - 1)), cons(0, tail_2))

# Direct regression probe for `xa-air-pwf-ptw-esc-data`: returns `'overflow` on a `n`-element quoted list or
# whether symbol `target` is marked escaped in a small quoted table.
def xa_air_pwf_ptw_esc_data_probe(n, target):
    xs = xa_air_pwf_ptw_esc_mklist(n, [target])
    r = xa_air_pwf_ptw_esc_data([["d0", "list", xs]], {})
    if al_eq(r, sym("overflow")):
        return sym("overflow")
    elif (target in r):
        return sym("escaped")
    else:
        return sym("missed")

# Collect deduplicated `rt_clo_*` references across `lmod` and `cmod` reusing an already-built `bclo-tbl`.
# local
def xa_air_m4b_collect_bclo_refs_tbl(lmod, cmod, tbl):
    r0 = (
        cons({}, None)
        if (lmod is None)
        else xa_air_rt_collect_fns_bclos(xa_air_mod_funcs(lmod), tbl, {}, None)
    )
    r1 = (
        r0
        if (lmod is None)
        else xa_air_rt_scan_sexp_bclos(xa_air_mod_data(lmod), tbl, head(r0), tail(r0))
    )
    r2 = (
        r1
        if (cmod is None)
        else xa_air_rt_scan_sexp_bclos(xa_cmod_xcmdata(cmod), tbl, head(r1), tail(r1))
    )
    r3 = (
        r2
        if (cmod is None)
        else xa_air_rt_scan_sexp_bclos(xa_cmod_xcmquos(cmod), tbl, head(r2), tail(r2))
    )
    return reverse(tail(r3))

# Mark any `imm-sym` (and its checked wproof fallback partner) in operand worklist `stk` as escaped in `esc-m`.
# local
def xa_air_m4b_kds_esc_ops(stk, esc_m):
    if (stk is None):
        return esc_m
    else:
        a = head(stk)
        r = tail(stk)
        tg = xa_air_v_op_tag(a)
        if al_eq(tg, sym("imm-sym")):
            s = str(xa_air_v_op_arg1(a))
            pt = xa_air_wproof_partner(s)
            e1 = map_put(esc_m, s, True)
            return xa_air_m4b_kds_esc_ops(r, (e1 if (pt is None) else map_put(e1, pt, True)))
        elif al_eq(tg, sym("blk-ref")):
            return xa_air_m4b_kds_esc_ops(xa_append_fast(xa_air_v_op_arg2(a), r), esc_m)
        elif al_eq(tg, sym("sw-arm")):
            return xa_air_m4b_kds_esc_ops(cons(nth(2, a), r), esc_m)
        else:
            return xa_air_m4b_kds_esc_ops(r, esc_m)

# Collect constant integer values defined locally in a caller block (exact mirror of `xa-air-opt-kd-caller-consts`).
# local
def xa_air_m4b_kds_consts(insts: list[Any], i: int, n: int, cm):
    if (i >= n):
        return cm
    else:
        ins = al_vec_ref(insts, i)
        dsts = xa_air_inst_dsts(ins)
        dn = (xa_air_v_dst_name(head(dsts)) if (pairp(dsts) and (tail(dsts) is None)) else None)
        dty = ("" if (dn is None) else str(xa_air_v_dst_type(head(dsts))))
        op = str(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        tag0_p = xa_air_opt_kd_attr_true_p(xa_air_inst_attrs(ins), "tag0")
        ncm = (cm if (dn is None) else ((lambda w: map_put(cm, dn, cons(w, w)))((8 * xa_air_v_op_arg1(head(args)))) if (al_equal(op, "h.const") and
            pairp(args) and
            al_eq(xa_air_v_op_tag(head(args)), sym("imm-i")) and
            al_truthy(xa_air_l_fixnum_fits(xa_air_v_op_arg1(head(args))))) else ((lambda w: map_put(cm, dn, cons(w, w)))(xa_air_opt_kb_wrap(xa_air_v_op_arg1(nth(0, args)))) if (al_equal(op, "l.add") and
            al_equal(dty, "i64") and
            pairp(args) and
            pairp(tail(args)) and
            al_eq(xa_air_v_op_tag(nth(0, args)), sym("imm-i")) and
            al_equal(nth(1, args), [sym("imm-i"), 0])) else ((
            lambda w0:
                (
                    lambda w:
                        map_put(cm, dn, cons(w, w))
                )((w0 if al_truthy(tag0_p) else xa_air_opt_kb_and(w0, -8)))
        )(xa_air_opt_kb_wrap(xa_air_v_op_arg1(head(args)))) if (al_equal(op, "l.fix.word") and
            pairp(args) and
            al_eq(xa_air_v_op_tag(head(args)), sym("imm-i"))) else ((
            lambda r:
                (map_put(cm, dn, r) if al_truthy(tag0_p) else ((lambda w: map_put(cm, dn, cons(w, w)))(xa_air_opt_kb_and(head(r), -8)) if (pairp(r) and al_num_eq(head(r), tail(r))) else cm))
        )(cm.get(xa_air_v_op_arg1(head(args)))) if (al_equal(op, "l.fix.word") and
            pairp(args) and
            al_eq(xa_air_v_op_tag(head(args)), sym("var")) and
            (xa_air_v_op_arg1(head(args)) in cm)) else (map_put(cm, dn, cm.get(xa_air_v_op_arg1(head(args)))) if ((al_equal(op, "l.val.bits") or al_equal(op, "h.refine")) and
            pairp(args) and
            al_eq(xa_air_v_op_tag(head(args)), sym("var")) and
            (xa_air_v_op_arg1(head(args)) in cm)) else (xa_word_kd_caller_u64_const(dn, args, cm) if al_equal(op, "call.rt") else cm)))))))
        return xa_air_m4b_kds_consts(insts, al_wrap((i + 1)), n, ncm)

# Resolve call argument operands under `cm` into interval tuples and join them into `seed-m`.
# local
def xa_air_m4b_kds_cargs(args, cm, acc):
    if (args is None):
        return reverse(acc)
    else:
        a = head(args)
        tg = xa_air_v_op_tag(a)
        r = (cm.get(xa_air_v_op_arg1(a)) if al_eq(tg, sym("var")) else ((lambda w: cons(w, w))(xa_air_opt_kb_wrap(xa_air_v_op_arg1(a))) if al_eq(tg, sym("imm-i")) else None))
        return xa_air_m4b_kds_cargs(tail(args), cm, cons(r, acc))

# Elementwise interval join of two call-site argument tuples `a` and `b`.
# local
def xa_air_m4b_kds_join(a, b, acc):
    if ((a is None) or (b is None)):
        return reverse(acc)
    else:
        x = head(a)
        y = head(b)
        j = (
            None
            if ((x is None) or (y is None))
            else cons((head(x) if (head(x) < head(y)) else head(y)), (tail(x) if (tail(x) > tail(y)) else tail(y)))
        )
        return xa_air_m4b_kds_join(tail(a), tail(b), cons(j, acc))

# Record one call-site argument interval tuple `tup` into `seed-m` under `tgt`.
# local
def xa_air_m4b_kds_add1(tgt, tup, seed_m):
    if (not (tgt in seed_m)):
        return map_put(seed_m, tgt, tup)
    else:
        old = seed_m.get(tgt)
        if ((not al_eq(old, sym("bad"))) and al_num_eq(xa_list_len(old), xa_list_len(tup))):
            return map_put(seed_m, tgt, xa_air_m4b_kds_join(old, tup, None))
        else:
            return map_put(seed_m, tgt, sym("bad"))

# Record `tup` for direct callee `tgt` and its checked wproof fallback partner when present.
# local
def xa_air_m4b_kds_add(tgt, tup, seed_m):
    sm1 = xa_air_m4b_kds_add1(tgt, tup, seed_m)
    pt = xa_air_wproof_partner(tgt)
    if (pt is None):
        return sm1
    else:
        return xa_air_m4b_kds_add1(pt, tup, sm1)

# Scan caller instructions `insts[i..n)` for escapes and call-site constant seeds without running `ipa-hrel`.
# local
def xa_air_m4b_kds_insts(insts: list[Any], i: int, n: int, cm, esc_m, seed_m):
    if (i >= n):
        return cons(esc_m, seed_m)
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        if (al_equal(op, "call") and pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))):
            return xa_air_m4b_kds_insts(insts, al_wrap((i + 1)), n, cm, xa_air_m4b_kds_esc_ops(tail(args), esc_m), xa_air_m4b_kds_add(str(xa_air_v_op_arg1(head(args))), xa_air_m4b_kds_cargs(tail(args), cm, None), seed_m))
        else:
            return xa_air_m4b_kds_insts(insts, al_wrap((i + 1)), n, cm, xa_air_m4b_kds_esc_ops(args, esc_m), seed_m)

# Scan caller blocks `blocks[b..nb)` accumulating escaped symbols and direct call-site constant seeds.
# local
def xa_air_m4b_kds_blks(blocks: list[Any], b: int, nb: int, cm, esc_m, seed_m):
    if (b >= nb):
        return cons(esc_m, seed_m)
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        cm1 = xa_air_m4b_kds_consts(insts, 0, al_len(insts), cm)
        ir = xa_air_m4b_kds_insts(insts, 0, al_len(insts), cm1, esc_m, seed_m)
        term = xa_air_blk_term(blk)
        top = ("" if (term is None) else str(xa_air_term_op(term)))
        targs = (None if (term is None) else xa_air_term_args(term))
        if (al_equal(top, "tailcall") and
            pairp(targs) and
            al_eq(xa_air_v_op_tag(head(targs)), sym("imm-sym"))):
            return xa_air_m4b_kds_blks(blocks, al_wrap((b + 1)), nb, cm1, xa_air_m4b_kds_esc_ops(tail(targs), head(ir)), xa_air_m4b_kds_add(str(xa_air_v_op_arg1(head(targs))), xa_air_m4b_kds_cargs(tail(targs), cm1, None), tail(ir)))
        else:
            return xa_air_m4b_kds_blks(blocks, al_wrap((b + 1)), nb, cm1, xa_air_m4b_kds_esc_ops(targs, head(ir)), tail(ir))

# Mark any `(sym ...)` or `(imm-sym ...)` inside module data `stk` as escaped in `esc-m`.
# local
def xa_air_m4b_kds_data(stk, esc_m):
    if (stk is None):
        return esc_m
    else:
        x = head(stk)
        r = tail(stk)
        if (not pairp(x)):
            return xa_air_m4b_kds_data(r, esc_m)
        elif ((al_eq(head(x), sym("sym")) or al_eq(head(x), sym("imm-sym"))) and pairp(tail(x))):
            return xa_air_m4b_kds_data(r, map_put(esc_m, str(head(tail(x))), True))
        else:
            return xa_air_m4b_kds_data(cons(head(x), cons(tail(x), r)), esc_m)

# Scan all module functions `fns` accumulating `(esc-m . seed-m)` without running `ipa-hrel`.
# local
def xa_air_m4b_kds_fns(fns, esc_m, seed_m):
    if (fns is None):
        return cons(esc_m, seed_m)
    else:
        blks = xa_air_fn_blocks(head(fns))
        r = xa_air_m4b_kds_blks(blks, 0, al_len(blks), {}, esc_m, seed_m)
        return xa_air_m4b_kds_fns(tail(fns), head(r), tail(r))

# Fast `(esc-m . seed-m)` collector mirroring `xa-air-opt-kd-collect-seeds` without `xa-air-ipa-hrel-mod`.
def xa_air_m4b_kd_scan_only(fns, data):
    return xa_air_m4b_kds_fns(fns, xa_air_m4b_kds_data(data, {}), {})

# Run fused `'def` tasks in parallel with `'bclotbl` and optional deferred type check `'tychk`, returning `(raw-vec . bclo-tbl)`.
# local
def xa_air_m4b_pmap_def_bclo(tasks, chk):
    n = al_len(tasks)
    tail_2 = cons(cons(sym("bclotbl"), None), (None if (chk is None) else [cons(sym("tychk"), chk)]))
    rv = pmap_vec(
        xa_air_m4b_chk_wave_worker,
        xa_air_list_to_vec(xa_air_m4b_tag_tasks_loop(tasks, sym("def"), al_wrap((n - 1)), tail_2))
    )
    return cons(xa_air_vec_from_loop(rv, 0, n, None), al_at(rv, n))

# True when `hrel = (prng . rel-m)` would stamp any function in chunk metadata list `meta` (exact `hrel-apply-one` test).
# local
def xa_air_m4b_meta_hrel_hit_p(meta, prng, rel_m):
    if ((meta is None) or al_eq(head(meta), sym("meta"))):
        return None
    elif al_truthy((
        lambda ent:
            (
                lambda knm:
                    (
                        lambda fp_r:
                            (
                                lambda bp_r:
                                    (
                                        lambda rseed:
                                            al_or(tail(fp_r), lambda: al_or(tail(bp_r), lambda: al_bool((al_len(rseed) > 0))))
                                    )(xa_air_ipa_lsub_seed_ps(knm, head(bp_r), 0, head(bp_r), rel_m, None, {}))
                            )(xa_air_ipa_lr_stamp_ps(nth(2, ent), knm, 0, {}, prng, None, None))
                    )(xa_air_ipa_lr_stamp_ps(nth(1, ent), knm, 0, {}, prng, None, None))
            )(xa_air_m4b_base_nm(nth(0, ent)))
    )(head(meta))):
        return True
    else:
        return xa_air_m4b_meta_hrel_hit_p(tail(meta), prng, rel_m)

# Collect chunk indices `i..n-1` whose speculative metadata in `rv` received at least one `hrel` stamp.
# local
def xa_air_m4b_find_hrel_hits(rv, i: int, n: int, prng, rel_m, acc):
    if (i >= n):
        return reverse(acc)
    else:
        res = al_at(rv, i)
        meta = nth(4, res)
        return xa_air_m4b_find_hrel_hits(rv, al_wrap((i + 1)), n, prng, rel_m, (cons(i, acc) if al_truthy(xa_air_m4b_meta_hrel_hit_p(meta, prng, rel_m)) else acc))

# Rebuild one `hfn` task `tk` with updated `kd-full` and `want-meta = nil` for exact hit-chunk recompilation.
# local
def xa_air_m4b_hfn_task_with_kd(tk, kd_full):
    w = nth(7, tk)
    return [
        nth(0, tk),
        nth(1, tk),
        nth(2, tk),
        nth(3, tk),
        nth(4, tk),
        nth(5, tk),
        nth(6, tk),
        [nth(0, w), nth(1, w), nth(2, w), nth(3, w), kd_full, nth(5, w), None]
    ]

# Build recompile task list for hit chunk indices `hits`.
# local
def xa_air_m4b_mk_recomp_tasks(hits, tasks, kd_full, acc):
    if (hits is None):
        return xa_air_list_to_vec(reverse(acc))
    else:
        return xa_air_m4b_mk_recomp_tasks(tail(hits), tasks, kd_full, cons(xa_air_m4b_hfn_task_with_kd(al_at(tasks, head(hits)), kd_full), acc))

# Splice recompiled hit chunk results `rvec` back into their exact slots in `out-v`.
# local
def xa_air_m4b_splice_hits(hits, rvec, j: int, out_v):
    if (hits is None):
        return out_v
    else:
        return xa_air_m4b_splice_hits(tail(hits), rvec, al_wrap((j + 1)), vec_set(out_v, head(hits), al_at(rvec, j)))

# Run fused `'hfn` tasks overlapped with `'bclotbl`, optional `'hrel` (`hrel-arg`), and optional `'tychk`;
# recompile only chunks whose metadata actually received an `hrel` stamp. Returns `(list raw-vec bclo-tbl)`.
# local
def xa_air_m4b_pmap_hfn_spec(tasks, chk, hrel_arg, kd_base):
    n = al_len(tasks)
    t0 = (None if (chk is None) else [cons(sym("tychk"), chk)])
    t1 = (t0 if (hrel_arg is None) else cons(cons(sym("hrel"), hrel_arg), t0))
    tail_2 = cons(cons(sym("bclotbl"), None), t1)
    rv = pmap_vec(
        xa_air_m4b_chk_wave_worker,
        xa_air_list_to_vec(xa_air_m4b_tag_tasks_loop(tasks, sym("hfn"), al_wrap((n - 1)), tail_2))
    )
    raw0 = xa_air_vec_from_loop(rv, 0, n, None)
    bclo_tbl = al_at(rv, n)
    hrel = (None if (hrel_arg is None) else al_at(rv, al_wrap((n + 1))))
    if (hrel is None):
        return [raw0, bclo_tbl]
    else:
        hits = xa_air_m4b_find_hrel_hits(raw0, 0, n, head(hrel), tail(hrel), None)
        if (hits is None):
            return [raw0, bclo_tbl]
        else:
            kd_full = cons(map_put(head(kd_base), sym("__hrel_ipa__"), hrel), tail(kd_base))
            rvec = (
                [xa_air_m4b_par_fused_hfunc_chunk(xa_air_m4b_hfn_task_with_kd(al_at(tasks, head(hits)), kd_full))]
                if (tail(hits) is None)
                else pmap_vec(xa_air_m4b_par_fused_hfunc_chunk, xa_air_m4b_mk_recomp_tasks(hits, tasks, kd_full, None))
            )
            return [xa_air_m4b_splice_hits(hits, rvec, 0, raw0), bclo_tbl]

# Lower one indexed AIR-H bucket through `xa-air-opt-h-fn-dk` and `xa-air-h2l-fn-with-data`.
# local
def xa_air_m4b_par_h2l_loop(items, dk, acc):
    if (items is None):
        return cons(True, reverse(acc))
    else:
        it = head(items)
        return xa_air_m4b_par_h2l_loop(tail(items), dk, cons(cons(head(it), xa_air_h2l_fn_with_data(xa_air_opt_h_fn_dk(tail(it), dk), dk)), acc))

# Bucket worker entry for order-preserving parallel AIR-H to AIR-L lowering.
# local
def xa_air_m4b_par_h2l_bucket(task):
    return xa_air_m4b_par_h2l_loop(head(task), tail(task), None)

# Fused `-O1` bucket loop running H-opt -> H2L -> KD apply -> `xa-air-m4b-opt-l-fn-pre` in one wave.
# local
def xa_air_m4b_par_hl1_loop(items, dk, kd_ctx, acc):
    if (items is None):
        return cons(True, reverse(acc))
    else:
        it = head(items)
        return xa_air_m4b_par_hl1_loop(tail(items), dk, kd_ctx, cons(
            cons(
                head(it),
                xa_air_m4b_opt_l_fn_pre(xa_air_opt_kd_apply_one(xa_air_h2l_fn_with_data(xa_air_opt_h_fn_dk(tail(it), dk), dk), kd_ctx))
            ),
            acc
        ))

# Bucket worker entry for fused `-O1` order-preserving small-module lowering and pre-optimization.
# local
def xa_air_m4b_par_hl1_bucket(task):
    sh = tail(task)
    return xa_air_m4b_par_hl1_loop(head(task), head(sh), tail(sh), None)

# Apply KD seeds and `xa-air-m4b-opt-l-fn-pre` over one indexed AIR-L bucket.
# local
def xa_air_m4b_par_lpre_loop(items, kd_ctx, acc):
    if (items is None):
        return cons(True, reverse(acc))
    else:
        it = head(items)
        return xa_air_m4b_par_lpre_loop(tail(items), kd_ctx, cons(cons(head(it), xa_air_m4b_opt_l_fn_pre(xa_air_opt_kd_apply_one(tail(it), kd_ctx))), acc))

# Bucket worker entry for order-preserving parallel AIR-L pre-optimization.
# local
def xa_air_m4b_par_lpre_bucket(task):
    return xa_air_m4b_par_lpre_loop(head(task), tail(task), None)

# Apply `xa-air-m4b-opt-l-fn-post-ro` over one indexed AIR-L bucket with shared `ro-fns`.
# local
def xa_air_m4b_par_lpost_loop(items, ro_fns, acc):
    if (items is None):
        return cons(True, reverse(acc))
    else:
        it = head(items)
        return xa_air_m4b_par_lpost_loop(tail(items), ro_fns, cons(cons(head(it), xa_air_m4b_opt_l_fn_post_ro(tail(it), ro_fns)), acc))

# Bucket worker entry for order-preserving parallel AIR-L post-optimization.
# local
def xa_air_m4b_par_lpost_bucket(task):
    return xa_air_m4b_par_lpost_loop(head(task), tail(task), None)

# Apply `xa-air-opt-r2-post-fn` over one indexed `-O2` AIR-L bucket.
# local
def xa_air_m4b_par_r2post_loop(items, acc):
    if (items is None):
        return cons(True, reverse(acc))
    else:
        it = head(items)
        return xa_air_m4b_par_r2post_loop(tail(items), cons(cons(head(it), xa_air_opt_r2_post_fn(tail(it))), acc))

# Bucket worker entry for order-preserving parallel `-O2` R2 post-optimization.
# local
def xa_air_m4b_par_r2post_bucket(task):
    return xa_air_m4b_par_r2post_loop(head(task), None)

# Sequential `xa-air-m4b-opt-l-fn-post-ro` over `fns` (avoids worker spawn overhead for tiny `-O1` post waves).
# local
def xa_air_m4b_seq_lpost_loop(fns, ro_fns, acc):
    if (fns is None):
        return reverse(acc)
    else:
        return xa_air_m4b_seq_lpost_loop(tail(fns), ro_fns, cons(xa_air_m4b_opt_l_fn_post_ro(head(fns), ro_fns), acc))

# Apply a pure bucket worker `tag` across `fns` in `k`-way LPT-balanced parallel buckets preserving exact order.
# local
def xa_air_m4b_par_map_ord(fns, tag, shared, max_k: int):
    tg = xa_air_opt_par_tag_all(fns, 0, None, 0)
    n = nth(1, tg)
    k = (n if (n < max_k) else max_k)
    bks = xa_air_opt_par_lpt_buckets(nth(0, tg), k)
    ts = xa_air_opt_par_mk_tasks(bks, shared, None)
    m = xa_air_opt_par_merge_res(
        pmap_vec(
            xa_air_m4b_chk_wave_worker,
            xa_air_list_to_vec(xa_air_m4b_tag_tasks_loop(ts, tag, al_wrap((al_len(ts) - 1)), None))
        )
    )
    return xa_air_opt_par_strip_idx(tail(m), None)

# Revalidate or demote W13-C `wproof` sites only on functions carrying `(wproof-calls ...)`.
# local
def xa_air_m4b_wproof_pre_ipa(fns, acc):
    if (fns is None):
        return reverse(acc)
    else:
        fn = head(fns)
        return xa_air_m4b_wproof_pre_ipa(tail(fns), cons((fn if (xa_air_wproof_calls_of(fn) is None) else xa_air_wproof_l_check(fn)), acc))

# Order-preserving parallel small-module optimizer replacing sequential `xa-air-opt-compile-hmod-opts` on `< 64`-fn
# builds (`bench/u64/u64_bench.aln` etc.): uses 1 fused wave at `-O1` (zero `ipa-hrel`, sequential `lpost`), and compact
# `k <= 4` waves at `-O2` while preserving 100% identical function order and ELF bytes. Returns `(lmod . bclo-tbl)`.
# local
def xa_air_m4b_opt_hmod_par_small(hmod, no_inline_p, o2_p, chk):
    hmod1 = (hmod if al_truthy(no_inline_p) else xa_air_opt_h_inline_mod(hmod))
    mod_data = xa_air_mod_data(hmod1)
    dk0 = xa_air_h2l_build_data_kinds(mod_data, {})
    wcr = xa_air_wproof_certify_fns_opt(xa_air_mod_funcs(hmod1), dk0)
    hfns = head(wcr)
    dk = tail(wcr)
    tg = xa_air_opt_par_tag_all(hfns, 0, None, 0)
    n = nth(1, tg)
    k_lim = (4 if (n <= 32) else 8)
    k = (n if (n < k_lim) else k_lim)
    bks = xa_air_opt_par_lpt_buckets(nth(0, tg), k)
    t0 = (None if (chk is None) else [cons(sym("tychk"), chk)])
    pre_pr = (
        (
            lambda kd1:
                (
                    lambda ts:
                        (
                            lambda nt:
                                (
                                    lambda tail_2:
                                        (
                                            lambda rv:
                                                cons(
                                                    xa_air_opt_par_strip_idx(
                                                        tail(xa_air_opt_par_merge_res(xa_air_vec_from_loop(rv, 0, nt, None))),
                                                        None
                                                    ),
                                                    al_at(rv, nt)
                                                )
                                        )(pmap_vec(
                                                xa_air_m4b_chk_wave_worker,
                                                xa_air_list_to_vec(xa_air_m4b_tag_tasks_loop(ts, sym("hl1"), al_wrap((nt - 1)), tail_2))
                                            ))
                                )(cons(cons(sym("bclotbl"), None), t0))
                        )(al_len(ts))
                )(xa_air_opt_par_mk_tasks(bks, cons(dk, kd1), None))
        )(xa_air_m4b_kd_scan_only(hfns, mod_data))
        if (not al_truthy(o2_p))
        else (
            lambda ts:
                (
                    lambda nt:
                        (
                            lambda tail_2:
                                (
                                    lambda rv:
                                        (
                                            lambda h2l_fns:
                                                cons(
                                                    xa_air_m4b_par_map_ord(h2l_fns, sym("lpre"), al_at(rv, nt), k_lim),
                                                    al_at(rv, al_wrap((nt + 1)))
                                                )
                                        )(xa_air_opt_par_strip_idx(
                                                tail(xa_air_opt_par_merge_res(xa_air_vec_from_loop(rv, 0, nt, None))),
                                                None
                                            ))
                                )(pmap_vec(
                                        xa_air_m4b_chk_wave_worker,
                                        xa_air_list_to_vec(xa_air_m4b_tag_tasks_loop(ts, sym("h2l"), al_wrap((nt - 1)), tail_2))
                                    ))
                        )(cons(cons(sym("kdseeds"), cons(hfns, mod_data)), cons(cons(sym("bclotbl"), None), t0)))
                )(al_len(ts))
        )(xa_air_opt_par_mk_tasks(bks, dk, None))
    )
    pre = head(pre_pr)
    bclo_tbl = tail(pre_pr)
    mid = xa_air_ptw_mod_pass_safe(pre, mod_data)
    f0 = xa_air_m4b_wproof_pre_ipa(mid, None)
    f1 = xa_air_ipa_len_range_l_mod(f0, mod_data)
    f1b = xa_air_opt_l_inline_ro_loop_fns(f1)
    f2 = (xa_air_ipa_svnm_promote_x64(f1b) if al_truthy(o2_p) else f1b)
    ro_fns = xa_air_pwf_ro_fns(f2, {})
    f2p = (
        xa_air_m4b_par_map_ord(f2, sym("lpost"), ro_fns, 16)
        if (al_truthy(o2_p) and (xa_list_len(f2) >= 8))
        else xa_air_m4b_seq_lpost_loop(f2, ro_fns, None)
    )
    f3 = xa_air_opt_l_inline_straight_mod(f2p)
    f4 = (f3 if ((not al_truthy(o2_p)) or (not al_truthy(xa_air_any_o2_non_size_p(f3)))) else ((
        lambda f3a:
            xa_air_opt_r4_post_mod_data(xa_air_m4b_par_map_ord(f3a, sym("r2post"), None, 16), mod_data)
    )(xa_air_opt_r3_prop_len_ret_fns_data(
            xa_air_opt_r3_ipa_i32_pwf_fns_data(xa_air_opt_r3_inl_pwf_fns(f3), mod_data),
            mod_data
        )) if (xa_list_len(f3) >= 8) else xa_air_opt_r2_post_mod_data(f3, mod_data)))
    f5 = xa_air_m4b_wproof_pre_ipa(f4, None)
    priv_p = xa_air_v_has_attr_p(xa_air_mod_attrs(hmod1), "privileged")
    lfns = xa_air_l_fix_effects_opts(f5, priv_p)
    return cons(xa_air_mk_mod(xa_air_mod_name(hmod1), mod_data, lfns, xa_air_mod_attrs(hmod1)), bclo_tbl)

